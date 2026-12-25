#include "Asistente.h"

#include "Formato.h"
#include "Umbrales.h"

Asistente::Asistente(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, Alarmas &alarmas,
                     QObject *parent)
    : Gestor(db, sesion, registro, parent), m_vuelo(vuelo), m_alarmas(alarmas),
      m_opciones({"tipo", "opcion", "titulo", "detalle", "viable", "motivo", "aviso", "recomendada", "fuerte"})
{
    connect(&m_alarmas, &Alarmas::revisadas, this, &Asistente::revisar);
    // Órdenes sin alarma: el panel enseña su confirmación y su maniobra.
    connect(&m_vuelo, &Vuelo::estadoCambiado, this, &Asistente::escribir);
    connect(&m_vuelo, &Vuelo::terminado, this, [this] { m_guardadas.clear(); m_codigo.clear(); m_maniobra = false; escribir(); });
}

// ── Qué asistente toca ────────────────────────────────────

void Asistente::revisar()
{
    if (!m_vuelo.enVuelo()) {
        m_guardadas.clear();
        cerrar();
        return;
    }
    m_guardadas.removeIf([this](const auto &g) { return !m_alarmas.activa(g.key()); });

    // La alta que enseña la banda (D35). Si ya está decidida, lo están todas y el panel no pide nada.
    const QStringList altas = m_alarmas.altas();
    const QString primera = altas.isEmpty() || m_alarmas.decidida(altas.first()) ? QString() : altas.first();

    if (abierto() && !m_alarmas.activa(m_codigo)) {
        if (!primera.isEmpty()) {
            // Queda otra. Si la cerrada es ALM-03, tampoco se enseña su paso 3: el piloto elige la salida de la que
            // sigue (D12). Así «Continuar el vuelo» no saca al dron del hover fuera de la zona (fallo 49).
            cerrar();
        } else if (m_codigo == "ALM-03" && !m_recuperado) {
            m_recuperado = true;             // paso 3: elegir qué hacer con el enlace recuperado
            m_paso = 3;
        } else if (!m_maniobra && !m_recuperado) {
            cerrar();                        // el problema se ha ido antes de decidir
        } else if (m_maniobra && m_codigo == "ALM-06") {
            cerrar();                        // ya está dentro de la zona
        }
    }

    // Enlace recuperado, pero ya no queda nada que elegir: el dron está aterrizando, o vuelve porque lo ha mandado
    // el piloto con los mandos. Entonces se enseña la maniobra (fallo 55).
    if (m_recuperado && (m_vuelo.estado() == EstadoDron::Aterrizando || m_vuelo.aterrizado()
                         || (m_vuelo.estado() == EstadoDron::Regreso && !m_vuelo.regresoAutomatico())))
        cerrar();

    // El panel enseña siempre la misma alarma que la banda: así cualquier alta se puede reconocer (fallo 56).
    if (!primera.isEmpty() && (primera != m_codigo || m_recuperado))
        abrir(primera);

    if (abierto() && m_codigo != "ALM-03") {
        const EstadoDron estado = m_vuelo.estado();
        const bool moviendose = estado == EstadoDron::Regreso || estado == EstadoDron::Aterrizando
                                || estado == EstadoDron::Aterrizado
                                || (estado == EstadoDron::VolviendoRuta && m_codigo == "ALM-06");   // no resuelve las demás
        if (m_paso == 1 && !m_repaso && m_alarmas.reconocida(m_codigo))
            m_paso = 2;                      // la han reconocido desde la lista de alarmas
        if (!m_maniobra && m_paso > 1 && moviendose)
            m_maniobra = true;               // el piloto ha usado los mandos en vez del asistente
        // Parado otra vez (con «Hover» o «Abortar»): se vuelve a elegir.
        if (m_maniobra && estado == EstadoDron::Hover && m_vuelo.ordenConfirmada()) {
            m_maniobra = false;
            m_paso = 2;
            m_enLista = true;
            m_elegida.clear();
            m_listaAbierta = false;          // otro sitio y otra batería: los destinos se ordenan de nuevo
        }
    }
    escribir();
}

void Asistente::abrir(const QString &codigo)
{
    if (abierto() && m_alarmas.activa(m_codigo))
        m_guardadas.insert(m_codigo, {m_paso, m_maniobra, m_enLista, m_repaso, m_elegida});
    m_vuelo.cancelarOrden();         // una confirmación a medias no pasa de una alarma a otra

    const Guardada g = m_guardadas.take(codigo);
    m_codigo = codigo;
    m_paso = !g.repaso && m_alarmas.reconocida(codigo) ? qMax(2, g.paso) : g.paso;
    m_maniobra = g.maniobra;
    m_enLista = g.enLista;
    m_repaso = g.repaso;
    m_elegida = g.elegida;
    m_recuperado = false;
    m_listaAbierta = false;
    // Vuelve a la confirmación de «Aterrizar aquí»: el mando dice otra vez «(por confirmar)». Hay que pulsar «Confirmar».
    if (m_paso == 3 && !m_maniobra && m_elegida == "aqui" && !m_vuelo.pedirAterrizaje()) {
        m_paso = 2;
        m_enLista = true;
    }
}

void Asistente::cerrar()
{
    if (!abierto())
        return;
    m_codigo.clear();
    m_paso = 1;
    m_maniobra = false;
    m_recuperado = false;
    m_elegida.clear();
    escribir();
}

// ── Lo que se enseña ──────────────────────────────────────

// Una fila de la lista. «tipo»: "opcion" (se elige), "mas" (enseña los demás destinos), "texto" (los no disponibles)
// o "vacio" (un hueco que no se usa, para que los de debajo no se muevan).
static QVariantMap hueco(const QString &tipo, const QString &id, const QString &titulo, const QString &detalle = QString(),
                         const QString &motivo = QString())
{
    return {{"tipo", tipo}, {"opcion", id}, {"titulo", titulo}, {"detalle", detalle}, {"viable", motivo.isEmpty()},
            {"motivo", motivo}, {"aviso", Vuelo::frase(titulo.section(" · ", 0, 0), motivo)}, {"recomendada", false}, {"fuerte", false}};
}

// «no llega» es corto para el mando. En una opción cabe la frase entera.
static QString motivoLargo(const QString &motivo)
{
    return motivo == "no llega" ? QString("la batería no alcanza") : motivo;
}

static QString nombreDestino(const QString &id) { return id == "casa" ? QString("Casa") : id; }

// Decide los huecos: primero los que alcanzan, del que llega con más batería al que llega con menos.
void Asistente::ordenarDestinos(const QList<Vuelo::Destino> &destinos)
{
    QList<Vuelo::Destino> viables;
    m_noDisponibles.clear();
    for (const Vuelo::Destino &d : destinos) {
        if (d.viable)
            viables.append(d);
        else
            m_noDisponibles << nombreDestino(d.id);
    }
    std::stable_sort(viables.begin(), viables.end(),
                     [](const Vuelo::Destino &a, const Vuelo::Destino &b) { return a.llegada > b.llegada; });
    m_destinos.clear();
    for (const Vuelo::Destino &d : std::as_const(viables))
        m_destinos << d.id;
    // Se ve el grupo donde está el elegido. Si no hay ninguno, el primero.
    m_grupo = qMax(0, int(m_destinos.indexOf(m_elegida))) / porGrupo();
}

// Hay cinco huecos: uno es «Aterrizar aquí» y otro, si hace falta, el texto de los no disponibles. Si los destinos
// no caben en los que quedan, el último es el botón que enseña los demás.
int Asistente::porGrupo() const
{
    const int sitio = m_noDisponibles.isEmpty() ? 4 : 3;
    return m_destinos.size() <= sitio ? sitio : sitio - 1;
}

// El que acaba de volver a alcanzar sigue en gris hasta que pasa la espera de ponerOpciones().
QString Asistente::motivoDestino(const Vuelo::Destino &d) const
{
    return m_listaAbierta && m_vuelven.contains(d.id) ? QString("no llega") : d.motivo;
}

QList<QVariantMap> Asistente::calcularDestinos() const
{
    QHash<QString, Vuelo::Destino> ahora;
    for (Vuelo::Destino d : m_vuelo.destinos()) {
        d.motivo = motivoDestino(d);
        d.viable = d.motivo.isEmpty();
        ahora.insert(d.id, d);
    }
    const auto alcanza = [&ahora](const QString &id) { return ahora.value(id).viable; };
    const auto primero = std::find_if(m_destinos.cbegin(), m_destinos.cend(), alcanza);

    QList<QVariantMap> lista;
    const int caben = porGrupo(), desde = m_grupo * caben, siguiente = desde + caben;
    for (int i = desde; i < qMin(siguiente, int(m_destinos.size())); ++i) {
        const Vuelo::Destino d = ahora.value(m_destinos[i]);
        const QString nombre = nombreDestino(d.id);
        if (!d.viable) {                     // alcanzaba al abrir la lista. Se queda en su hueco, en gris
            lista.append(hueco("opcion", d.id, d.motivo == "no llega" ? nombre + " · no llega" : nombre,
                               "No disponible: " + motivoLargo(d.motivo), d.motivo));
            continue;
        }
        QVariantMap fila = hueco("opcion", d.id, QString("%1 · llega con %2 %").arg(nombre, Formato::numero(d.llegada, 0)),
                                 "a " + Formato::distancia(d.metros));
        if (d.id == *primero) {
            fila["detalle"] = "RECOMENDADO · " + fila["detalle"].toString();
            fila["recomendada"] = fila["fuerte"] = true;
        }
        lista.append(fila);
    }
    if (m_destinos.size() > caben) {
        while (lista.size() < caben)         // en el último grupo puede haber menos: lo de debajo no se mueve
            lista.append(hueco("vacio", "", "", "", "vacío"));
        const int faltan = m_destinos.size() - siguiente;
        lista.append(hueco("mas", "mas", faltan <= 0   ? QString("Ver los primeros destinos")
                                         : faltan == 1 ? QString("Ver otro destino")
                                                       : QString("Ver otros %1 destinos").arg(faltan)));
    }

    const bool unica = primero == m_destinos.cend();
    lista.append(hueco("opcion", "aqui", "Aterrizar aquí", unica ? "Única opción · en la vertical del dron"
                                                                 : "En la vertical del dron"));
    lista.last()["fuerte"] = unica;

    if (!m_noDisponibles.isEmpty()) {
        QStringList nombres = m_noDisponibles;
        if (nombres.size() > 5)
            nombres = nombres.mid(0, 4) << QString("%1 más").arg(m_noDisponibles.size() - 4);
        const QString ultimo = nombres.takeLast();
        lista.append(hueco("texto", "", nombres.isEmpty() ? "No disponible: " + ultimo
                                                          : "No disponibles: " + nombres.join(", ") + " y " + ultimo,
                           m_vuelo.hayGps() ? "La batería no alcanza" : "Sin GPS", "no disponible"));
    }
    return lista;
}

QList<QVariantMap> Asistente::calcularOpciones() const
{
    QList<QVariantMap> lista;
    auto anadir = [&lista](const QString &id, const QString &titulo, const QString &detalle, const QString &motivo) {
        lista.append(hueco("opcion", id, titulo, detalle, motivo));
    };
    auto recomendar = [&lista] {
        if (lista.isEmpty() || !lista.first()["viable"].toBool())
            return;
        lista.first()["recomendada"] = lista.first()["fuerte"] = true;
        lista.first()["detalle"] = "RECOMENDADO · " + lista.first()["detalle"].toString();
    };
    auto largo = [](const QString &motivo) { return "No disponible: " + motivoLargo(motivo); };
    const QString casa = m_vuelo.mandoCasa()["motivo"].toString();

    if (m_codigo == "ALM-01") {
        return calcularDestinos();
    } else if (m_codigo == "ALM-03" && m_recuperado) {
        const bool volviendo = m_vuelo.estado() == EstadoDron::Regreso;
        // Si ya está volviendo, «casa» es seguir igual: no hace falta otra orden.
        anadir("casa", volviendo ? "Seguir volviendo a casa" : "Volver a casa", "", volviendo ? QString() : casa);
        anadir("manual", "Continuar el vuelo", "Pilota usted con la emisora", "");
        anadir("aqui", "Aterrizar aquí", "En la vertical del dron", "");
        lista.first()["recomendada"] = volviendo;
    } else if (m_codigo == "ALM-04") {
        anadir("aqui", "Aterrizar aquí", "En la vertical del dron", "");
        anadir("manual", "Pasar a manual", "Pilota usted con la emisora", "");
    } else if (m_codigo == "ALM-06") {
        // Cuatro salidas (D12). «Volver a la ruta» es la misma orden que en ALM-07.
        const QString ruta = m_vuelo.mandoRuta()["motivo"].toString();
        anadir("ruta", "Volver a la ruta", ruta.isEmpty() ? QString("al punto más cercano") : largo(ruta), ruta);
        recomendar();
        anadir("casa", "Volver a casa", casa.isEmpty() ? QString("La batería alcanza") : largo(casa), casa);
        anadir("aqui", "Aterrizar aquí", "Fuera de la zona permitida", "");
        anadir("manual", "Salir con la emisora", "Pasa a modo manual", "");
    }
    return lista;
}

// Al abrir la lista sale elegida la primera opción. Después el programa no cambia nunca la elección por otra:
// si la elegida ya no se puede hacer, no queda ninguna (fallo 66).
void Asistente::ponerOpciones()
{
    const bool nueva = !m_listaAbierta;
    m_listaAbierta = true;
    if (m_codigo == "ALM-01") {
        const auto destinos = m_vuelo.destinos();
        // Uno que no alcanzaba ahora sí: los huecos se ordenan otra vez. Tiene que seguir así un tiempo, como al
        // cerrar una alarma. Si está justo en el límite, el viento lo cambia a cada momento y la lista no pararía.
        // Al volver el GPS no se espera: no hay ningún límite.
        QStringList viables;
        bool otroMas = !nueva && !m_conGps && m_vuelo.hayGps();
        m_conGps = m_vuelo.hayGps();
        for (const Vuelo::Destino &d : destinos) {
            if (!d.viable) {
                m_vuelven.remove(d.id);
                m_viables.removeAll(d.id);
                continue;
            }
            viables << d.id;
            if (!nueva && !m_viables.contains(d.id)) {
                if (!m_vuelven.contains(d.id))
                    m_vuelven.insert(d.id, 0);
                otroMas = otroMas || m_vuelven[d.id] >= Umbrales::SEGUNDOS_PARA_RESOLVER;
            }
        }
        if (nueva || otroMas) {
            ordenarDestinos(destinos);
            m_viables = viables;
            m_vuelven.clear();
        }
        if (!nueva && otroMas)
            m_espera = Umbrales::SEGUNDOS_DOBLE_PULSACION;
    }
    m_opciones.poner(calcularOpciones());
    if (opcion(m_elegida)["viable"].toBool())
        return;
    m_elegida.clear();
    if (m_paso == 3 && m_codigo != "ALM-03") {       // se estaba confirmando: hay que elegir otra vez
        m_paso = 2;
        m_enLista = true;
        return;
    }
    if (!nueva)
        return;
    for (const QVariantMap &o : m_opciones.filas()) {
        if (o["viable"].toBool() && m_elegida.isEmpty())
            m_elegida = o["opcion"].toString();
    }
}

QVariantMap Asistente::opcion(const QString &id) const
{
    for (const QVariantMap &o : m_opciones.filas()) {
        if (o["opcion"] == id && !id.isEmpty())
            return o;
    }
    return {};
}

bool Asistente::puedeConfirmar() const
{
    return !m_maniobra && m_paso == 2 && m_codigo != "ALM-03" && opcion(m_elegida)["viable"].toBool();
}

QString Asistente::motivoNoConfirmar() const
{
    if (m_tipo != "opciones" || puedeConfirmar())
        return QString();
    return m_codigo == "ALM-01" ? "Elija antes un destino" : "Elija antes una opción";
}

// ── Qué se enseña ─────────────────────────────────────────

QString Asistente::ultimaPosicion() const
{
    return "Última posición válida: " + Formato::posicion(m_vuelo.latitud(), m_vuelo.longitud()) + " · "
           + m_vuelo.horaPosicion();
}

void Asistente::escribir()
{
    m_tipo.clear();
    m_cabecera.clear();
    m_titulo.clear();
    m_accion.clear();
    m_boton.clear();
    m_lineas.clear();
    m_fase = 0;
    if (abierto() && !m_maniobra && (m_paso == 3 || (m_paso == 2 && (m_enLista || m_codigo != "ALM-01")))) {
        ponerOpciones();
    } else {
        m_opciones.poner({});
        m_listaAbierta = false;
        if (!m_maniobra)
            m_elegida.clear();
    }

    const EstadoDron estado = m_vuelo.estado();
    const bool pendiente = !m_vuelo.ordenPendiente().isEmpty();
    if (!m_vuelo.enVuelo())
        m_tipo.clear();
    else if (abierto() && !m_maniobra)
        escribirPaso();
    else if (pendiente || estado == EstadoDron::Regreso || estado == EstadoDron::Aterrizando
             || estado == EstadoDron::Aterrizado || m_maniobra)
        escribirManiobra();
    emit cambiado();
}

// Sin batería el dron aterriza solo, y un regreso no se para: el panel dice lo que hace de verdad.
QString Asistente::tituloDron() const
{
    if (m_vuelo.estado() == EstadoDron::Hover)
        return "Dron parado en hover";
    if (m_vuelo.ordenEnviada().startsWith("hover"))
        return "Parando el dron";
    QString texto = m_vuelo.estadoTexto();
    texto[0] = texto[0].toUpper();
    return texto;
}

void Asistente::escribirPaso()
{
    const EstadoDron estado = m_vuelo.estado();
    const bool parado = estado == EstadoDron::Hover;
    m_cabecera = QString("Paso %1 de 3").arg(m_paso);
    if (m_codigo == "ALM-03") {
        if (m_recuperado) {
            m_tipo = "recuperado";
            m_titulo = "Enlace recuperado";
            linea(m_vuelo.estado() == EstadoDron::Regreso ? "El dron está volviendo solo a casa. Elija qué hacer."
                                                          : "Elija qué hacer.");
            return;
        }
        m_titulo = QString("Sin enlace: %1 s").arg(m_vuelo.segundosSinEnlace());
        if (m_paso == 1) {
            m_tipo = "reconocer";
            linea(ultimaPosicion(), true);
            linea("A los 10 s sin enlace, el dron vuelve solo a casa.");
        } else {
            m_tipo = "enlace";
            m_accion = "Recuperar el enlace";
            linea("1. Revise la antena", true);
            linea("2. Reduzca la distancia al dron", true);
            linea("3. Tome la emisora", true);
            linea(m_vuelo.segundosSinEnlace() < 10
                      ? "A los 10 s sin enlace, el dron vuelve solo a casa."
                      : "El dron ya debería volver solo a casa. Sin enlace no se puede confirmar.");
            linea(ultimaPosicion());
        }
        return;
    }

    if (m_paso == 1) {
        m_tipo = "reconocer";
        m_titulo = m_codigo == "ALM-04" ? "Posición no fiable" : tituloDron();
        if (m_vuelo.sinEnlace()) {
            m_titulo = QString("Sin enlace: %1 s").arg(m_vuelo.segundosSinEnlace());
        } else if (estado == EstadoDron::Regreso || estado == EstadoDron::Aterrizando || estado == EstadoDron::Aterrizado) {
            m_titulo = m_vuelo.estadoTexto();
            m_titulo[0] = m_titulo[0].toUpper();
        }
        if (m_codigo == "ALM-04" && estado != EstadoDron::Aterrizado) {
            linea("El dron puede derivar: mírelo.", true);
            linea("Sin GPS, «Volver a casa» no está disponible.");
        } else if (m_codigo == "ALM-06") {
            linea("El dron ha salido de la geovalla.", true);
            linea("Riesgo para otras personas e infracción.");
        }
        return;
    }
    if (m_paso == 2 && m_codigo == "ALM-01" && !m_enLista) {
        m_tipo = "accion";
        m_titulo = tituloDron();
        m_accion = "Elegir dónde aterrizar";
        linea(QString("Batería %1 % · para volver hacen falta %2 %")
                  .arg(Formato::numero(m_vuelo.bateria(), 0), Formato::numero(m_vuelo.bateriaNecesaria(), 0)), true);
        m_boton = "Elegir destino";
        return;
    }
    if (parado && m_codigo != "ALM-04" && (m_paso == 2 || m_codigo == "ALM-01"))
        m_cabecera += " · dron en hover";
    if (m_paso == 2) {
        m_tipo = "opciones";
        m_titulo = m_codigo == "ALM-01" ? "Elegir destino" : m_codigo == "ALM-04" ? "Elegir qué hacer" : "Elegir la salida";
        m_boton = m_codigo == "ALM-01" ? "Confirmar destino" : "Confirmar opción";
        if (m_elegida.isEmpty())
            m_boton += "\n(elija uno)";
        return;
    }

    m_tipo = "confirmar";
    m_titulo = "Confirmar aterrizaje";
    const QString bateria = QString("Batería actual: %1 %").arg(Formato::numero(m_vuelo.bateria(), 0));
    if (m_elegida == "aqui" && m_codigo == "ALM-06") {
        linea("Destino: aquí, fuera de la zona permitida", true);
        linea("Mire que no haya personas debajo.");
        linea("La misión queda interrumpida.");
    } else if (m_elegida == "aqui") {
        linea("Destino: aquí", true);
        linea("Distancia: 0 km, en la vertical");
        linea(bateria, true);
        if (m_codigo == "ALM-04")
            linea("Mire que no haya personas debajo.");
    } else if (m_elegida == "manual") {
        m_titulo = "Confirmar modo manual";
        linea("El mando pasa a la emisora.", true);
        linea(m_codigo == "ALM-06" ? "La alarma sigue hasta que el dron entre en la zona."
                                   : "La estación sigue mostrando los datos y las alarmas.");
    } else if (m_elegida == "ruta") {
        m_titulo = "Confirmar vuelta a la ruta";
        linea("Destino: el punto más cercano de la ruta", true);
        linea("Distancia: " + Formato::distancia(m_vuelo.distanciaVuelta()));
        linea("Al llegar, la misión sigue.");
    } else if (m_elegida == "casa" && m_codigo == "ALM-06") {
        m_titulo = "Confirmar vuelta a casa";
        linea("Destino: Casa", true);
        linea("La misión queda interrumpida.");
    } else {
        for (const Vuelo::Destino &d : m_vuelo.destinos()) {
            if (d.id != m_elegida)
                continue;
            linea("Destino: " + (d.id == "casa" ? QString("Casa") : d.id), true);
            linea("Distancia: " + Formato::distancia(d.metros));
            linea(QString("Batería a la llegada: %1 %").arg(Formato::numero(d.llegada, 0)), true);
        }
    }
}

void Asistente::escribirManiobra()
{
    const EstadoDron estado = m_vuelo.estado();
    const QString orden = m_vuelo.ordenTexto();
    if (!m_vuelo.ordenPendiente().isEmpty()) {       // «Aterrizar ya» sin alarma (F07d-S)
        m_tipo = "confirmar";
        m_cabecera = "Confirmación";
        m_titulo = "Confirmar aterrizaje";
        linea("Destino: aquí", true);
        linea("Distancia: 0 km, en la vertical");
        linea(QString("Batería actual: %1 %").arg(Formato::numero(m_vuelo.bateria(), 0)), true);
        return;
    }
    // Recién mandada, el dron todavía está parado: se enseña lo que se ha pedido.
    const QString pedida = abierto() && estado == EstadoDron::Hover ? m_elegida : QString();
    if (estado == EstadoDron::EnVuelo || pedida == "manual") {
        m_tipo = "manual";
        m_titulo = "Pilote con la emisora";
        linea("Lleve el dron dentro de la geovalla.", true);
        linea("La alarma se cierra al entrar en la zona.");
        return;
    }
    if (estado == EstadoDron::VolviendoRuta || pedida == "ruta") {
        m_tipo = "ruta";
        m_titulo = "Volviendo a la ruta";
        linea("Estado confirmado: " + m_vuelo.estadoTexto(), true);
        linea(orden);
        linea("La alarma se cierra al entrar en la zona.");
        m_boton = "Parar en hover";
        return;
    }
    const bool terminada = estado == EstadoDron::Aterrizado;
    m_tipo = terminada ? "terminada" : "maniobra";
    m_titulo = terminada ? "Maniobra terminada" : "Maniobra en curso";
    // Hasta que el dron empieza a moverse, sigue siendo la primera fase.
    m_fase = terminada ? 3 : estado == EstadoDron::Aterrizando ? 2 : 1;
    linea(orden);
    linea("Estado confirmado: " + m_vuelo.estadoTexto(), true);
    linea(ultimaPosicion());
    if (terminada)
        linea("Guardado en el registro de eventos");
    m_boton = terminada ? "Terminar e ir a Inicio"
              : m_codigo == "ALM-01" ? "Abortar y elegir otro destino" : "Abortar y quedar en hover";
}

bool Asistente::pulsarBoton()
{
    if (m_tipo == "opciones")
        return confirmarOpcion();
    if (m_tipo == "accion") {
        verOpciones();
        return true;
    }
    return m_tipo == "terminada" ? m_vuelo.terminar() : abortar();
}

// ── Órdenes ───────────────────────────────────────────────

bool Asistente::reconocer()
{
    if (!abierto() || m_paso != 1)
        return false;
    const QString codigo = m_codigo;
    if (!m_alarmas.reconocida(codigo) && !m_alarmas.reconocer(codigo))
        return fallo(m_alarmas.error());
    // Al reconocerla, la banda puede pasar a otra alarma alta y el panel con ella. Esa sigue en su paso.
    if (m_codigo == codigo) {
        m_repaso = false;
        m_paso = 2;
    }
    escribir();
    return true;
}

void Asistente::verOpciones()
{
    m_enLista = true;
    escribir();
}

bool Asistente::elegir(const QString &id)
{
    if (!permitido(Permiso::Pilotar))
        return false;
    const QVariantMap o = opcion(id);
    if (o.isEmpty() || m_espera > 0)
        return false;
    if (o["tipo"] == "mas") {
        // Se quita la elección si era un destino: nunca se confirma algo que no se ve.
        m_grupo = (m_grupo + 1) * porGrupo() < m_destinos.size() ? m_grupo + 1 : 0;
        if (m_elegida != "aqui")
            m_elegida.clear();
        escribir();
        return true;
    }
    if (!o["viable"].toBool())
        return fallo(QString("%1 no es viable (%2).").arg(o["titulo"].toString(), o["motivo"].toString()));
    if (m_codigo == "ALM-03") {
        // F07-03c: «Aterrizar aquí» pide confirmación en los mandos. Las otras dos salen ya.
        bool bien = true;
        if (id == "aqui")
            bien = m_vuelo.pedirAterrizaje();
        else if (id == "manual")
            bien = m_vuelo.pasarAManual();
        else if (m_vuelo.estado() != EstadoDron::Regreso)
            bien = m_vuelo.volverACasa();
        if (!bien)
            return fallo(m_vuelo.error());
        cerrar();
        return true;
    }
    if (m_paso != 2 || m_maniobra)
        return false;
    m_elegida = id;
    escribir();
    return true;
}

bool Asistente::confirmarOpcion()
{
    if (!puedeConfirmar() || m_espera > 0)
        return false;
    irAConfirmar(m_elegida);
    return true;
}

void Asistente::irAConfirmar(const QString &opcion)
{
    m_elegida = opcion;
    m_paso = 3;
    m_enLista = true;
    m_repaso = false;
    if (opcion == "aqui")
        m_vuelo.pedirAterrizaje();       // el mando pasa a «(por confirmar)»
    escribir();
}

void Asistente::volver()
{
    if (m_maniobra || !abierto()) {
        m_vuelo.cancelarOrden();         // confirmación de «Aterrizar ya» sin alarma
        return;
    }
    if (m_codigo == "ALM-03" || m_paso == 1 || (m_paso == 2 && m_espera > 0))
        return;
    if (m_paso == 3) {
        m_paso = 2;
        m_vuelo.cancelarOrden();
    } else if (m_codigo == "ALM-01") {
        m_enLista = false;
    } else {
        m_paso = 1;
        m_repaso = true;
    }
    escribir();
}

bool Asistente::mandoCasa()
{
    if (abierto() && !m_maniobra && m_codigo == "ALM-06" && m_vuelo.mandoCasa()["disponible"].toBool()) {
        if (!m_alarmas.reconocida(m_codigo))
            m_alarmas.reconocer(m_codigo);
        if (m_codigo == "ALM-06" && !m_maniobra) {       // al reconocer, el panel puede haber pasado a otra
            irAConfirmar("casa");
            return true;
        }
    }
    return m_vuelo.volverACasa() || fallo(m_vuelo.error());
}

bool Asistente::mandoAterrizar()
{
    if (abierto() && !m_maniobra && m_codigo != "ALM-03" && m_vuelo.mandoAterrizar()["disponible"].toBool()) {
        // Quien ya está mandando el dron ha visto la alarma.
        while (!m_alarmas.reconocida(m_codigo) && m_alarmas.reconocer(m_codigo)) { }    // puede haber más de una
        if (!m_maniobra) {
            irAConfirmar("aqui");
            return true;
        }
    }
    return m_vuelo.pedirAterrizaje() || fallo(m_vuelo.error());
}

bool Asistente::mandar(const QString &id)
{
    if (id == "aqui")
        return m_vuelo.aterrizarAqui();
    if (id == "manual")
        return m_vuelo.pasarAManual();
    if (id == "ruta")
        return m_vuelo.volverALaRuta();
    return m_vuelo.irYAterrizar(id);     // "casa", "P1", "P2"…
}

bool Asistente::confirmar()
{
    if (!abierto() || m_maniobra || m_codigo == "ALM-03")
        return m_vuelo.confirmarOrden() || fallo(m_vuelo.error());
    if (m_paso != 3)
        return false;
    const QString id = m_elegida;
    if (!mandar(id))
        return fallo(m_vuelo.error());
    if (m_codigo == "ALM-04" && id == "manual") {
        cerrar();
        m_alarmas.decidir("ALM-04");     // la alarma sigue en la banda, pero ya está decidido (F07-04M)
        return true;
    }
    m_maniobra = true;
    escribir();
    return true;
}

bool Asistente::abortar()
{
    if (m_tipo != "maniobra" && m_tipo != "ruta")
        return false;
    // Parar en hover. Al confirmarlo el dron, revisar() vuelve al paso 2.
    if (m_vuelo.estado() == EstadoDron::Hover || !m_vuelo.pulsarHover())
        return fallo(m_vuelo.error());
    return true;
}
