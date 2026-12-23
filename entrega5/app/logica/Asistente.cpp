#include "Asistente.h"

#include "Formato.h"

Asistente::Asistente(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, Alarmas &alarmas,
                     QObject *parent)
    : Gestor(db, sesion, registro, parent), m_vuelo(vuelo), m_alarmas(alarmas),
      m_opciones({"opcion", "titulo", "detalle", "viable", "motivo", "recomendada"})
{
    connect(&m_alarmas, &Alarmas::revisadas, this, &Asistente::revisar);
    // Órdenes sin alarma: el panel enseña su confirmación y su maniobra.
    connect(&m_vuelo, &Vuelo::estadoCambiado, this, &Asistente::escribir);
    connect(&m_vuelo, &Vuelo::terminado, this, [this] { m_atendidas.clear(); m_codigo.clear(); m_maniobra = false; escribir(); });
}

// ── Qué asistente toca ────────────────────────────────────

void Asistente::revisar()
{
    if (!m_vuelo.enVuelo()) {
        m_atendidas.clear();
        cerrar();
        return;
    }
    for (const QString &codigo : QSet<QString>(m_atendidas)) {
        if (!m_alarmas.activa(codigo))
            m_atendidas.remove(codigo);
    }

    const QStringList altas = m_alarmas.altas();
    // Otra alta activa que todavía no se ha decidido. Si la hay, al volver el enlace manda ella (fallo 49).
    QString otraAlta;
    for (const QString &codigo : altas) {
        if (codigo != "ALM-03" && !m_atendidas.contains(codigo) && otraAlta.isEmpty())
            otraAlta = codigo;
    }

    if (abierto() && !m_alarmas.activa(m_codigo)) {
        if (m_codigo == "ALM-03" && !otraAlta.isEmpty()) {
            // Enlace recuperado con ALM-06 (u otra alta) activa: el panel no enseña el paso 3 de una alarma ya
            // cerrada. Enseña la que sigue, como la banda (D35), y el piloto elige su salida (D12).
            // Así «Continuar el vuelo» no saca al dron del hover fuera de la zona.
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

    // Enlace recuperado, pero el dron ya está aterrizando: no queda nada que elegir.
    if (m_recuperado && (m_vuelo.estado() == EstadoDron::Aterrizando || m_vuelo.aterrizado()))
        cerrar();

    // Sin enlace no se puede mandar nada, así que ALM-03 pasa por delante de las demás.
    // Durante una maniobra ya decidida, una alarma alta nueva también se atiende.
    // Si ALM-03 ya está reconocida y salta o queda otra alta sin reconocer, se enseña un momento para reconocerla (D26).
    // Al reconocerla vuelve ALM-03. Si no, sonaría sin poder pararla.
    const bool otraPrimero = !altas.isEmpty() && altas.contains("ALM-03") && m_alarmas.reconocida("ALM-03")
                             && altas.first() != "ALM-03" && !m_alarmas.reconocida(altas.first());
    if (otraPrimero) {
        if (m_codigo != altas.first() || m_paso != 1)
            abrir(altas.first());
    } else if (altas.contains("ALM-03") && (m_codigo != "ALM-03" || m_recuperado)) {
        abrir("ALM-03");
    } else if (!abierto() || m_maniobra) {
        for (const QString &codigo : altas) {
            if (codigo != m_codigo && !m_atendidas.contains(codigo)) {
                if (m_maniobra)
                    m_atendidas.insert(m_codigo);
                abrir(codigo);
                break;
            }
        }
    }

    if (abierto() && m_codigo != "ALM-03") {
        const EstadoDron estado = m_vuelo.estado();
        const bool moviendose = estado == EstadoDron::Regreso || estado == EstadoDron::Aterrizando
                                || estado == EstadoDron::Aterrizado || estado == EstadoDron::VolviendoRuta;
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
        }
    }
    escribir();
}

void Asistente::abrir(const QString &codigo)
{
    m_codigo = codigo;
    m_paso = m_alarmas.reconocida(codigo) ? 2 : 1;
    m_maniobra = false;
    m_recuperado = false;
    m_enLista = false;
    m_repaso = false;
    m_elegida.clear();
    m_vuelo.cancelarOrden();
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

QList<QVariantMap> Asistente::calcularOpciones() const
{
    QList<QVariantMap> lista;
    auto anadir = [&lista](const QString &id, const QString &titulo, const QString &detalle, const QString &motivo) {
        lista.append({{"opcion", id}, {"titulo", titulo}, {"detalle", detalle}, {"viable", motivo.isEmpty()},
                      {"motivo", motivo}, {"recomendada", false}});
    };
    auto recomendar = [&lista] {
        if (lista.isEmpty() || !lista.first()["viable"].toBool())
            return;
        lista.first()["recomendada"] = true;
        lista.first()["detalle"] = "RECOMENDADO · " + lista.first()["detalle"].toString();
    };
    // «no llega» es corto para el mando. En una opción cabe la frase entera.
    auto largo = [](const QString &motivo) {
        return motivo.isEmpty() ? QString() : "No disponible: " + (motivo == "no llega" ? "la batería no alcanza" : motivo);
    };
    const QString casa = m_vuelo.mandoCasa()["motivo"].toString();

    if (m_codigo == "ALM-01") {
        // Primero los puntos de emergencia, por batería de llegada. Se recomienda el que llega con más.
        auto destinos = m_vuelo.destinos();
        std::stable_sort(destinos.begin(), destinos.end(), [](const Vuelo::Destino &a, const Vuelo::Destino &b) {
            return a.viable != b.viable ? a.viable : a.llegada > b.llegada;
        });
        for (const Vuelo::Destino &d : destinos) {
            const QString nombre = d.id == "casa" ? QString("Casa") : d.id;
            const QString lejos = "a " + Formato::distancia(d.metros);
            if (d.viable)
                anadir(d.id, QString("%1 · llega con %2 %").arg(nombre, Formato::numero(d.llegada, 0)), lejos, "");
            else
                anadir(d.id, nombre + " · " + d.motivo, "No viable · " + lejos, d.motivo);
        }
        recomendar();
        anadir("aqui", "Aterrizar aquí", "En la vertical del dron", "");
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

QVariantMap Asistente::opcion(const QString &id) const
{
    for (const QVariantMap &o : m_opciones.filas()) {
        if (o["opcion"] == id)
            return o;
    }
    return {};
}

bool Asistente::puedeConfirmar() const
{
    return !m_maniobra && m_paso == 2 && m_codigo != "ALM-03" && opcion(m_elegida)["viable"].toBool();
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
    // Con una opción que ya no se puede hacer, se vuelve a elegir. La recomendada sale ya elegida.
    if (abierto() && !m_maniobra && m_paso > 1) {
        m_opciones.poner(calcularOpciones());
        if (!opcion(m_elegida)["viable"].toBool()) {
            const bool perdida = m_paso == 3 && m_codigo != "ALM-03";
            m_elegida.clear();
            for (const QVariantMap &o : m_opciones.filas()) {
                if (o["viable"].toBool() && m_elegida.isEmpty())
                    m_elegida = o["opcion"].toString();
            }
            if (perdida) {
                m_paso = 2;
                m_enLista = true;
            }
        }
    } else {
        m_opciones.poner({});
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

void Asistente::escribirPaso()
{
    const bool parado = m_vuelo.estado() == EstadoDron::Hover;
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
        const EstadoDron estado = m_vuelo.estado();
        m_titulo = m_codigo == "ALM-04" ? "Posición no fiable" : parado ? "Dron parado en hover" : "Parando el dron";
        // Sin batería el dron aterriza solo, y un regreso no se para: el panel dice lo que hace de verdad.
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
        m_titulo = parado ? "Dron parado en hover" : "Parando el dron";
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
    if (!m_alarmas.reconocida(m_codigo) && !m_alarmas.reconocer(m_codigo))
        return fallo(m_alarmas.error());
    m_repaso = false;
    m_paso = 2;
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
    if (o.isEmpty())
        return false;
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
    if (!puedeConfirmar())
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
    if (m_codigo == "ALM-03" || m_paso == 1)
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
        m_opciones.poner(calcularOpciones());
        irAConfirmar("casa");
        return true;
    }
    return m_vuelo.volverACasa() || fallo(m_vuelo.error());
}

bool Asistente::mandoAterrizar()
{
    if (abierto() && !m_maniobra && m_codigo != "ALM-03" && m_vuelo.mandoAterrizar()["disponible"].toBool()) {
        // Quien ya está mandando el dron ha visto la alarma.
        if (!m_alarmas.reconocida(m_codigo))
            m_alarmas.reconocer(m_codigo);
        m_opciones.poner(calcularOpciones());
        irAConfirmar("aqui");
        return true;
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
        m_atendidas.insert(m_codigo);    // la alarma sigue en la banda, pero ya está decidido (F07-04M)
        cerrar();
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
