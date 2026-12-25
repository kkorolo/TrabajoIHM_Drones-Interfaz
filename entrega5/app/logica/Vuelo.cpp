#include "Vuelo.h"

#include "Formato.h"
#include "Umbrales.h"

#include <QDir>
#include <QUuid>

Vuelo::Vuelo(BaseDatos &db, Sesion &sesion, Registro &registro, Misiones &misiones, FuenteDron &fuente,
             const QString &carpetaFotos, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_misiones(misiones), m_fuente(fuente), m_carpetaFotos(carpetaFotos)
{
    connect(&m_fuente, &FuenteDron::datos, this, &Vuelo::recibir);
    connect(&m_fuente, &FuenteDron::foto, this, &Vuelo::guardarFoto);
    // Antes de volar también hay telemetría (la usa el prevuelo). El porcentaje se calcula con el primer dron.
    m_dron = Bateria::leerDron(m_db, m_db.valor("SELECT MIN(id) FROM drones").toInt());
}

// Si el programa se cerró en pleno vuelo, ese vuelo queda como interrumpido. No se pierde.
void Vuelo::cerrarVuelosSinTerminar()
{
    const QString ahora = Formato::ahora();
    for (const auto &v : m_db.filas("SELECT id, mision_id FROM vuelos WHERE fin IS NULL")) {
        const bool bien = m_db.empezar()
                          && m_db.ejecutar("UPDATE vuelos SET fin = ?, estado = 'Interrumpido' WHERE id = ?", {ahora, v["id"]})
                          && m_db.ejecutar("UPDATE misiones SET estado = 'Interrumpida' WHERE id = ?", {v["mision_id"]})
                          && m_db.ejecutar("UPDATE alarmas SET resuelta_en = ? WHERE vuelo_id = ? AND resuelta_en IS NULL",
                                           {ahora, v["id"]});
        if (m_db.terminar(bien))
            m_registro.anotar("Vuelo", "Media", "El programa se cerró durante el vuelo", "Vuelo interrumpido", true);
    }
}

// ── Inicio y final ────────────────────────────────────────

bool Vuelo::iniciar(int misionId)
{
    if (!permitido(Permiso::Pilotar))
        return false;
    if (enVuelo())
        return fallo("Ya hay una misión en vuelo.");
    if (m_soloLectura)
        return fallo("El dron lo lleva otra ventana de la estación. Inicie la misión allí.");
    const QString motivo = m_misiones.motivoNoAbrir(misionId);
    if (!motivo.isEmpty())
        return fallo("No se puede abrir la misión: " + motivo + ".");
    const QVariantMap m = m_db.filas("SELECT * FROM misiones WHERE id = ?", {misionId}).first();
    const DatosRuta ruta = Rutas::leer(m_db, m["ruta_id"].toInt());
    if (!ruta.falta().isEmpty())
        return fallo(Formato::lista(ruta.falta()));

    bool bien = m_db.empezar();
    bien = bien && m_db.ejecutar("INSERT INTO vuelos (mision_id, dron_id, piloto_id, ruta_id, inicio, estado)"
                                 " VALUES (?,?,?,?,?,'En curso')",
                                 {misionId, m["dron_id"], m_sesion.usuarioId(), m["ruta_id"], Formato::ahora()});
    const int vueloId = m_db.ultimoId();
    bien = bien && m_db.ejecutar("UPDATE misiones SET estado = 'En curso' WHERE id = ?", {misionId});
    bien = bien && m_db.ejecutar("UPDATE inspecciones SET estado = 'En curso' WHERE id = ?", {m["inspeccion_id"]});
    if (!m_db.terminar(bien))
        return fallo("No se ha podido guardar el inicio del vuelo.");

    m_vueloId = vueloId;
    m_misionId = misionId;
    m_mision = m["nombre"].toString();
    m_ruta = ruta;
    m_dron = Bateria::leerDron(m_db, m["dron_id"].toInt());
    m_hechos = 0;
    m_desdeMuestra = 0;
    m_trayectoria.clear();
    m_fotos.clear();
    m_hueco = false;
    m_pendiente.clear();
    m_destino.clear();
    m_alarmaAlta = false;
    m_camaraFija = false;
    m_protegido = false;
    m_foto.clear();
    m_nota.clear();
    m_identificador = m_db.valor("SELECT identificador FROM drones WHERE id = ?", {m["dron_id"]}).toString();
    // Hasta que llegue el primer dato del vuelo, el dron está en casa.
    m_datos.latitud = ruta.casa().lat;
    m_datos.longitud = ruta.casa().lon;
    m_datos.estado = EstadoDron::EnTierra;
    m_registro.ponerVuelo(misionId, ruta.casa());
    m_sesion.bloquearCierre("No se puede cerrar la sesión: hay una misión en curso");
    m_registro.anotar("Vuelo", "Información", "Misión iniciada: " + m_mision, "Modo MANUAL");
    anotarOrden("iniciar misión", EstadoDron::EnVuelo);
    m_fuente.iniciarMision({ruta.casa(), ruta.waypoints, ruta.geovalla});
    emit trayectoriaCambiada();
    return true;
}

bool Vuelo::terminar()
{
    if (!permitido(Permiso::Pilotar))
        return false;
    if (!aterrizado())
        return fallo("El dron todavía no ha aterrizado.");
    guardarMuestra();
    const bool completa = rutaTerminada();
    const QString ahora = Formato::ahora();
    bool bien = m_db.empezar();
    bien = bien && m_db.ejecutar("UPDATE vuelos SET fin = ?, estado = ? WHERE id = ?",
                                 {ahora, completa ? "Completado" : "Interrumpido", m_vueloId});
    bien = bien && m_db.ejecutar("UPDATE alarmas SET resuelta_en = ? WHERE vuelo_id = ? AND resuelta_en IS NULL",
                                 {ahora, m_vueloId});
    bien = bien && m_db.ejecutar("UPDATE misiones SET estado = ? WHERE id = ?",
                                 {completa ? "Completada" : "Interrumpida", m_misionId});
    // Si no se terminó la ruta, la inspección sigue «En curso».
    if (completa)
        bien = bien && m_db.ejecutar("UPDATE inspecciones SET estado = 'Completada' WHERE id ="
                                     " (SELECT inspeccion_id FROM misiones WHERE id = ?)", {m_misionId});
    if (!m_db.terminar(bien))
        return fallo("No se ha podido guardar el final del vuelo. Inténtelo otra vez.");

    m_registro.anotar("Vuelo", "Información", "Vuelo terminado: " + m_mision, completa ? "Completado" : "Interrumpido");
    m_vueloId = 0;
    m_misionId = 0;
    m_mision.clear();
    m_destino.clear();
    m_protegido = false;
    m_nota.clear();
    m_foto.clear();
    m_ruta = DatosRuta();
    m_orden.clear();
    m_ordenHora.clear();
    m_ordenConfirmada = true;
    m_pendiente.clear();
    m_trayectoria.clear();
    m_fotos.clear();
    m_hueco = false;
    m_registro.ponerVuelo(0, Punto());
    m_sesion.bloquearCierre("");
    m_fuente.prepararOtroVuelo();
    emit terminado();
    emit trayectoriaCambiada();
    emit estadoCambiado();
    emit datosCambiados();
    return true;
}

// ── Datos que llegan ──────────────────────────────────────

bool Vuelo::sinEnlace() const
{
    return !m_hayDatos || m_datos.enlace <= 0 || m_sinDatos >= Umbrales::SEGUNDOS_DATO_OBSOLETO;
}

bool Vuelo::hayGps() const
{
    return m_hayDatos && m_datos.satelites >= Umbrales::SATELITES_MINIMOS;
}

void Vuelo::recibir(const Telemetria &t)
{
    const EstadoDron anterior = m_datos.estado;
    m_hayDatos = true;
    m_sinDatos = 0;
    if (t.enlace <= 0) {
        m_datos.enlace = 0;            // lo demás se queda como estaba: es «DATO OBSOLETO»
    } else {
        const Punto ultima = punto();
        m_datos = t;
        if (hayGps()) {
            m_horaPosicion = QTime::currentTime().toString("HH:mm");
        } else if (enVuelo()) {
            m_datos.latitud = ultima.lat;   // sin GPS se enseña la última posición válida
            m_datos.longitud = ultima.lon;
        }
    }
    if (enVuelo()) {
        if (!sinEnlace() && hayGps()) {
            m_registro.ponerVuelo(m_misionId, punto());
            while (!rutaTerminada()
                   && Geo::distancia(punto(), m_ruta.waypoints[m_hechos]) <= Umbrales::RADIO_WAYPOINT)
                ++m_hechos;
        }
        if (m_datos.estado != anterior) {
            // Regreso que nadie ha pedido: es la protección a bordo, que va siempre a casa.
            if (m_datos.estado == EstadoDron::Regreso && m_ordenEsperada != EstadoDron::Regreso) {
                m_destino = "casa";
                m_protegido = true;
            }
            if (m_datos.estado == EstadoDron::Aterrizando || m_datos.estado == EstadoDron::Aterrizado)
                situarAterrizaje();
            if (m_datos.estado != EstadoDron::Hover)
                m_foto.clear();
            if (m_datos.estado == EstadoDron::Regreso || m_datos.estado == EstadoDron::Aterrizando)
                m_camaraFija = true;        // la cámara fija es la de pilotaje: con ella se supervisa el aterrizaje (E2, CU1)
            m_registro.anotar("Vuelo", "Información", "Estado del dron: " + estadoTexto(), "", true);
        }
        if (!sinEnlace())
            comprobarOrden();
        emit revisado(0);
    }
    if (m_datos.estado != anterior)
        emit estadoCambiado();
    emit datosCambiados();
}

// Dónde aterriza de verdad. Sin enlace, o sin batería, el dron puede acabar en otro sitio que el de la última orden.
void Vuelo::situarAterrizaje()
{
    if (!hayGps() || (m_ordenEsperada == EstadoDron::Aterrizando && m_destino == "aquí"))
        return;
    if (distanciaCasa() <= Umbrales::METROS_MISMO_PUNTO) {
        m_protegido = m_protegido || m_ordenEsperada != EstadoDron::Regreso;   // nadie lo ha pedido
        m_destino = "casa";
        return;
    }
    for (const PuntoEmergencia &e : m_ruta.emergencias) {
        if (e.nombre == m_destino && Geo::distancia(punto(), e.punto) <= Umbrales::METROS_MISMO_PUNTO)
            return;
    }
    m_destino = "aquí";
}

void Vuelo::pasarTiempo(double segundos)
{
    m_sinDatos += segundos;
    m_notaSegundos -= segundos;
    if (!m_nota.isEmpty() && m_notaSegundos <= 0) {
        m_nota.clear();
        emit estadoCambiado();
    }
    m_sinEnlace = sinEnlace() ? m_sinEnlace + segundos : 0;
    if (!enVuelo())
        return;
    m_ordenSegundos += segundos;
    if (!m_ordenConfirmada && !m_ordenAvisada) {
        if (m_ordenSegundos >= Umbrales::SEGUNDOS_CONFIRMAR_ORDEN) {
            m_ordenAvisada = true;
            m_registro.anotar("Orden", "Media", "El dron no confirma la orden: " + m_orden, "Sin confirmar", true);
        }
    }
    m_desdeMuestra += segundos;
    // En tierra ya no se guarda nada, salvo el primer punto tras recuperar el enlace: el tramo que no se vio
    // llega hasta donde ha aterrizado y va en línea discontinua (fallo 41).
    if (m_desdeMuestra >= Umbrales::SEGUNDOS_ENTRE_MUESTRAS && (!aterrizado() || m_hueco)) {
        m_desdeMuestra = 0;
        guardarMuestra();
    }
    emit revisado(segundos);
    emit datosCambiados();
}

// Una muestra por segundo: posición para la trayectoria y el resto para el análisis posterior.
void Vuelo::guardarMuestra()
{
    const bool gps = !sinEnlace() && hayGps();
    QVariantList datos = {m_datos.altitud, m_datos.velocidad, m_datos.rumbo, m_datos.tension, bateria(),
                          m_datos.enlace, m_datos.satelites};
    if (sinEnlace())
        datos.fill(QVariant());      // no se guarda como nuevo un dato que ya es viejo
    m_db.ejecutar("INSERT INTO telemetria VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                  QVariantList{m_vueloId, Formato::ahora(), gps ? QVariant(m_datos.latitud) : QVariant(),
                               gps ? QVariant(m_datos.longitud) : QVariant()}
                      + datos + QVariantList{waypoint(), modo()});
    if (gps) {
        QVariantMap p = Geo::aMapa(punto());
        p["salto"] = m_hueco;        // el tramo hasta aquí no se ha visto: va en línea discontinua
        m_trayectoria.append(p);
        emit trayectoriaCambiada();
    }
    m_hueco = !gps;
}

// ── Textos y cálculos ─────────────────────────────────────

QString Vuelo::estadoTexto() const
{
    if (sinEnlace() && enVuelo())
        return m_sinEnlace >= Umbrales::SEGUNDOS_REGRESO_SIN_ENLACE ? "sin confirmar · regreso a casa previsto"
                                                                    : "sin confirmar";
    if (!m_nota.isEmpty())
        return m_nota;
    const bool aqui = m_destino == "aquí";
    switch (m_datos.estado) {
    case EstadoDron::EnTierra: return "en tierra";
    case EstadoDron::EnVuelo: return "vuelo manual";
    case EstadoDron::Hover: return hayGps() ? "en vuelo estacionario" : "en hover, puede derivar";
    case EstadoDron::Regreso: return (m_protegido ? "volviendo a " : "volando a ") + m_destino;
    case EstadoDron::Aterrizando: return aqui || m_destino.isEmpty() ? QString("aterrizando aquí") : "aterrizando en " + m_destino;
    case EstadoDron::Aterrizado: return aqui || m_destino.isEmpty() ? QString("aterrizado aquí") : "aterrizado en " + m_destino;
    case EstadoDron::VolviendoRuta: return "volviendo a la ruta";
    }
    return QString();
}

QString Vuelo::ordenTexto() const
{
    if (m_protegido)
        return "El dron vuelve solo por la protección a bordo";
    return m_orden.isEmpty() ? QString("Sin órdenes enviadas") : "Orden enviada: " + m_orden + " · " + m_ordenHora;
}

QString Vuelo::aviso() const
{
    if (!enVuelo() || estado() != EstadoDron::Hover || m_alarmaAlta || sinEnlace())
        return QString();
    return m_foto.isEmpty() ? QString("Dron parado en hover") : "Foto guardada · " + m_foto;
}

void Vuelo::ponerNota(const QString &nota)
{
    m_nota = nota;
    m_notaSegundos = Umbrales::SEGUNDOS_NOTA;
    emit estadoCambiado();
}

Punto Vuelo::puntoDestino(bool &hay) const
{
    hay = true;
    if (estado() == EstadoDron::VolviendoRuta)
        return puntoVuelta();
    if (estado() == EstadoDron::Regreso) {
        if (m_destino == "casa")
            return m_ruta.casa();
        for (const PuntoEmergencia &e : m_ruta.emergencias) {
            if (e.nombre == m_destino)
                return e.punto;
        }
    }
    hay = false;
    return Punto();
}

void Vuelo::guardarFoto(const QImage &imagen, const QString &rotulo)
{
    if (!enVuelo() || sinEnlace() || !hayGps())
        return;
    const QString nombre = QUuid::createUuid().toString(QUuid::WithoutBraces) + ".jpg";
    if (!QDir().mkpath(m_carpetaFotos) || !imagen.save(m_carpetaFotos + "/" + nombre)
        || !m_db.ejecutar("INSERT INTO fotos_vuelo (vuelo_id, archivo, rotulo, latitud, longitud, hora) VALUES (?,?,?,?,?,?)",
                          {m_vueloId, nombre, rotulo, m_datos.latitud, m_datos.longitud, Formato::ahora()})) {
        m_registro.anotar("Foto", "Media", "No se ha podido guardar una foto", "", true);
        return;
    }
    m_foto = QTime::currentTime().toString("HH:mm");
    m_fotos.append(Geo::aMapa(punto()));
    m_registro.anotar("Foto", "Información", QString("Foto guardada · WP %1 de %2").arg(waypoint()).arg(totalWaypoints()));
    emit estadoCambiado();
}

QString Vuelo::modo() const
{
    switch (m_datos.estado) {
    case EstadoDron::EnTierra:
    case EstadoDron::Aterrizado: return "—";
    case EstadoDron::EnVuelo: return "MANUAL";     // el piloto lleva el dron con la emisora (D4)
    default: return "GUIADO";                      // el dron hace una maniobra ordenada
    }
}

QString Vuelo::posicion() const
{
    return hayGps() ? Formato::posicion(m_datos.latitud, m_datos.longitud) : QString("Sin señal");
}

double Vuelo::bateriaNecesaria() const
{
    return Bateria::necesariaParaVolver(distanciaCasa(), m_datos.viento, m_dron);
}

double Vuelo::distanciaVuelta() const
{
    return Geo::distancia(punto(), puntoVuelta());
}

QList<Vuelo::Destino> Vuelo::destinos() const
{
    QList<Destino> lista;
    auto calcular = [this](const QString &id, const Punto &p) {
        Destino d;
        d.id = id;
        d.punto = p;
        d.metros = Geo::distancia(punto(), p);
        d.llegada = bateria() - Bateria::consumo(d.metros, m_datos.viento, m_dron);
        // La casa cuenta con la reserva, igual que la alarma ALM-01. Un punto de emergencia, no:
        // está para usarlo cuando falta batería.
        d.viable = id == "casa" ? margen() > 0 : d.llegada > 0;
        if (!hayGps()) {
            d.viable = false;
            d.motivo = "sin GPS";
        } else if (!d.viable) {
            d.motivo = "no llega";
        }
        return d;
    };
    for (const PuntoEmergencia &e : m_ruta.emergencias)
        lista.append(calcular(e.nombre, e.punto));
    lista.append(calcular("casa", m_ruta.casa()));
    return lista;
}

QVariantList Vuelo::puntosEmergencia() const
{
    QVariantList lista;
    if (!enVuelo())
        return lista;
    for (const Destino &d : destinos()) {
        if (d.id != "casa")
            lista.append(QVariantMap{{"nombre", d.id}, {"latitud", d.punto.lat}, {"longitud", d.punto.lon},
                                     {"distancia", Formato::distancia(d.metros)}, {"llegada", qMax(0.0, d.llegada)},
                                     {"viable", d.viable}});
    }
    return lista;
}

// ── Mandos ────────────────────────────────────────────────

// La frase entera del aviso (fallo 81). La usan los mandos y las opciones del asistente.
QString Vuelo::frase(const QString &nombre, const QString &motivo)
{
    static const QHash<QString, QString> frases = {
        {"sin vuelo", "no hay ningún vuelo en curso"}, {"sin enlace", "no hay enlace con el dron"},
        {"en tierra", "el dron está en tierra"}, {"alarma activa", "con una alarma alta, la salida se elige en el panel"},
        {"sin GPS", "el dron no tiene señal GPS"}, {"no llega", "la batería no alcanza"},
        {"por confirmar", "falta confirmarlo en el panel"}, {"en curso", "la orden ya está en curso"},
        {"ya está en la ruta", "el dron ya está en la ruta"}};
    return motivo.isEmpty() ? QString() : nombre + ": " + frases.value(motivo, motivo);
}

static QVariantMap mando(const QString &texto, const QString &motivo)
{
    // En el botón va el motivo entre paréntesis, menos cuando la pantalla ya lo dice por sí sola.
    const bool seVe = motivo == "alarma activa" || motivo == "en tierra";
    return {{"texto", texto}, {"disponible", motivo.isEmpty()}, {"motivo", motivo},
            {"aviso", Vuelo::frase(texto, motivo)},
            {"rotulo", motivo.isEmpty() || seVe ? texto : texto + "\n(" + motivo + ")"}};
}

QString Vuelo::motivoComun() const
{
    if (!enVuelo())
        return "sin vuelo";
    if (sinEnlace())
        return "sin enlace";
    if (estado() == EstadoDron::Aterrizado || estado() == EstadoDron::EnTierra)
        return "en tierra";
    return QString();
}

// D27: un mando no acepta otra orden hasta que el dron confirma la suya. Tampoco la segunda pulsación de un doble clic,
// porque la confirmación puede llegar antes que ella. Si el dron no contesta, a los 5 s se puede repetir la orden.
bool Vuelo::ocupado(const QStringList &ordenes) const
{
    return ordenes.contains(m_orden)
           && ((!m_ordenConfirmada && !m_ordenAvisada) || m_ordenSegundos < Umbrales::SEGUNDOS_DOBLE_PULSACION);
}

QVariantMap Vuelo::mandoHover() const
{
    QString motivo = motivoComun();
    if (motivo.isEmpty() && ocupado({"hover", "pasar a manual"}))    // mientras tanto no cambia de nombre
        return mando(m_orden == "hover" ? "Hover" : "Salir de hover", "en curso");
    const bool parado = estado() == EstadoDron::Hover;
    // Con una alarma alta, la salida se elige en el asistente (Kyrylo, 2026-12-18).
    if (motivo.isEmpty() && parado && m_alarmaAlta)
        motivo = "alarma activa";
    return mando(parado ? "Salir de hover" : "Hover", motivo);
}

QVariantMap Vuelo::mandoCasa() const
{
    QString motivo = motivoComun();
    if (motivo.isEmpty() && !hayGps())
        motivo = "sin GPS";
    if (motivo.isEmpty() && ocupado({"volver a casa"}))
        motivo = "en curso";
    if (motivo.isEmpty() && estado() == EstadoDron::Regreso && (m_destino.isEmpty() || m_destino == "casa"))
        motivo = "en curso";
    if (motivo.isEmpty() && margen() <= 0)
        motivo = "no llega";
    return mando("Volver a casa", motivo);
}

QVariantMap Vuelo::mandoAterrizar() const
{
    QString motivo = motivoComun();
    if (motivo.isEmpty() && !m_pendiente.isEmpty())
        motivo = "por confirmar";
    if (motivo.isEmpty() && (estado() == EstadoDron::Aterrizando || ocupado({"aterrizar aquí"})))
        motivo = "en curso";
    return mando("Aterrizar ya", motivo);
}

QVariantMap Vuelo::mandoRuta() const
{
    QString motivo = motivoComun();
    if (motivo.isEmpty() && !hayGps())
        motivo = "sin GPS";
    if (motivo.isEmpty() && (estado() == EstadoDron::VolviendoRuta || ocupado({"volver a la ruta"})))
        motivo = "en curso";
    if (motivo.isEmpty() && dentroDeZona() && distanciaRuta() <= Umbrales::DESVIACION_RUTA)
        motivo = "ya está en la ruta";
    return mando("Volver a la ruta", motivo);
}

// ── Órdenes ───────────────────────────────────────────────

bool Vuelo::puedeMandar(const QVariantMap &m)
{
    if (!permitido(Permiso::Pilotar))
        return false;
    if (!m["disponible"].toBool())
        return fallo(QString("%1 no está disponible (%2).").arg(m["texto"].toString(), m["motivo"].toString()));
    return true;
}

void Vuelo::anotarOrden(const QString &texto, EstadoDron esperado, bool automatica, const QString &causa)
{
    m_orden = texto;
    m_ordenHora = QTime::currentTime().toString("HH:mm");
    m_ordenEsperada = esperado;
    m_ordenConfirmada = false;
    m_ordenAvisada = false;
    m_ordenSegundos = 0;
    m_pendiente.clear();
    m_protegido = false;
    m_nota.clear();
    m_registro.anotar("Orden", "Información", "Orden enviada: " + texto,
                      causa.isEmpty() ? "Enviada" : "Enviada · " + causa, automatica);
    emit estadoCambiado();
}

void Vuelo::comprobarOrden()
{
    if (m_ordenConfirmada)
        return;
    // Un regreso muy corto puede llegar ya como «aterrizando».
    const bool yaAterriza = m_ordenEsperada == EstadoDron::Regreso
                            && (estado() == EstadoDron::Aterrizando || estado() == EstadoDron::Aterrizado);
    const bool yaEnRuta = m_ordenEsperada == EstadoDron::VolviendoRuta && estado() == EstadoDron::EnVuelo;
    if (estado() != m_ordenEsperada && !yaAterriza && !yaEnRuta)
        return;
    m_ordenConfirmada = true;
    emit estadoCambiado();
}

bool Vuelo::pulsarHover()
{
    if (!puedeMandar(mandoHover()))
        return false;
    if (estado() == EstadoDron::Hover)
        return pasarAManual();
    anotarOrden("hover", EstadoDron::Hover);
    m_fuente.hover();
    return true;
}

bool Vuelo::pasarAManual()
{
    if (!permitido(Permiso::Pilotar))
        return false;
    if (!motivoComun().isEmpty())
        return fallo("Pasar a manual no está disponible (" + motivoComun() + ").");
    anotarOrden("pasar a manual", EstadoDron::EnVuelo);
    m_fuente.pasarAManual();
    return true;
}

bool Vuelo::volverACasa()
{
    if (!puedeMandar(mandoCasa()))
        return false;
    m_destino = "casa";
    anotarOrden("volver a casa", EstadoDron::Regreso);
    m_fuente.volverACasa();
    emit ordenMandada("volver a casa");
    return true;
}

bool Vuelo::volverALaRuta()
{
    if (!puedeMandar(mandoRuta()))
        return false;
    anotarOrden("volver a la ruta", EstadoDron::VolviendoRuta);
    m_fuente.volverARuta(puntoVuelta());
    emit ordenMandada("volver a la ruta");
    return true;
}

bool Vuelo::irYAterrizar(const QString &nombre)
{
    if (nombre == "casa")
        return volverACasa();
    if (!permitido(Permiso::Pilotar))
        return false;
    if (!motivoComun().isEmpty())
        return fallo("La orden no está disponible (" + motivoComun() + ").");
    for (const Destino &d : destinos()) {
        if (d.id != nombre)
            continue;
        if (!d.viable)
            return fallo(nombre + " no es viable (" + d.motivo + ").");
        m_destino = nombre;
        anotarOrden("ir a " + nombre + " y aterrizar", EstadoDron::Regreso);
        m_fuente.irYAterrizar(d.punto);
        return true;
    }
    return fallo("Ese punto no existe.");
}

bool Vuelo::pedirAterrizaje()
{
    if (!puedeMandar(mandoAterrizar()))
        return false;
    m_pendiente = {{"orden", "Aterrizar ya"}, {"destino", "aquí"}, {"distancia", "0 km, en la vertical"},
                   {"bateria", bateria()}};
    emit estadoCambiado();
    emit datosCambiados();
    return true;
}

bool Vuelo::confirmarOrden()
{
    if (m_pendiente.isEmpty())
        return false;
    return aterrizarAqui();
}

void Vuelo::cancelarOrden()
{
    if (m_pendiente.isEmpty())
        return;
    m_pendiente.clear();
    emit estadoCambiado();
    emit datosCambiados();
}

bool Vuelo::aterrizarAqui()
{
    if (!permitido(Permiso::Pilotar))
        return false;
    if (!motivoComun().isEmpty())
        return fallo("Aterrizar no está disponible (" + motivoComun() + ").");
    m_destino = "aquí";
    anotarOrden("aterrizar aquí", EstadoDron::Aterrizando);
    m_fuente.aterrizarAqui();
    emit ordenMandada("aterrizar aquí");
    return true;
}

void Vuelo::hoverAutomatico(const QString &causa)
{
    // Solo si lo lleva el piloto o vuelve a la ruta. Parar un regreso o un aterrizaje sería peor.
    // Excepción: sin GPS no se puede seguir volviendo.
    const bool regresando = estado() == EstadoDron::Regreso && !hayGps();
    if (sinEnlace() || (estado() != EstadoDron::EnVuelo && estado() != EstadoDron::VolviendoRuta && !regresando))
        return;
    anotarOrden("hover automático", EstadoDron::Hover, true, causa);
    m_fuente.hover();
}

void Vuelo::cambiarCamara()
{
    m_camaraFija = !m_camaraFija;
    emit estadoCambiado();
}
