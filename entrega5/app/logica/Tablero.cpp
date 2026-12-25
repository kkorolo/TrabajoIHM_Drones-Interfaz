#include "Tablero.h"

#include "Formato.h"
#include "Hallazgos.h"
#include "Umbrales.h"

#include <QJsonDocument>
#include <QJsonObject>

Tablero::Tablero(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, Alarmas &alarmas,
                 Asistente &asistente, const QString &carpetaFotos, const QString &carpetaMapas, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_vuelo(vuelo), m_alarmas(alarmas), m_asistente(asistente),
      m_carpetaFotos(carpetaFotos), m_carpetaMapas(carpetaMapas)
{
    connect(&m_vuelo, &Vuelo::datosCambiados, this, &Tablero::escribir);
    connect(&m_vuelo, &Vuelo::estadoCambiado, this, &Tablero::escribir);
    connect(&m_alarmas, &Alarmas::cambiado, this, &Tablero::escribir);
    connect(&m_asistente, &Asistente::cambiado, this, &Tablero::escribir);
    connect(&m_vuelo, &Vuelo::trayectoriaCambiada, this, &Tablero::trayectoriaCambiada);
    connect(&m_vuelo, &Vuelo::terminado, this, [this] { m_db.ejecutar("DELETE FROM directo"); });
    connect(&m_sesion, &Sesion::entrada, this, &Tablero::dejarDeSeguir);
    escribir();
}

// ── Piloto ────────────────────────────────────────────────

void Tablero::escribir()
{
    if (m_siguiendo > 0)
        return;
    const Vuelo &v = m_vuelo;
    if (!v.enVuelo()) {
        m_datos.clear();
        m_vueloMapa = 0;
        emit cambiado();
        return;
    }
    if (m_vueloMapa != v.vueloId()) {
        m_vueloMapa = v.vueloId();
        m_mapa = v.datosRuta().aMapa(m_carpetaMapas, v.vueloId());
        emit mapaCambiado();
    }
    const bool viejo = v.sinEnlace(), gps = v.hayGps();
    const QString hace = viejo ? QString("hace %1 s").arg(qMax(1, v.segundosSinEnlace())) : QString();
    const bool noAlcanza = gps && v.margen() <= 0;

    // Margen para volver (PNR)
    QString pnr;
    if (!gps)
        pnr = "Margen no disponible sin GPS";
    else if (noAlcanza)
        pnr = QString("Faltan %1 % para volver").arg(Formato::numero(qMax(1.0, -v.margen()), 0));
    else
        pnr = QString("Margen para volver %1 %").arg(Formato::numero(v.margen(), 0));
    if (viejo)
        pnr += " · " + hace;
    else if (gps && !noAlcanza && v.viento() > Umbrales::VIENTO_MAXIMO)
        pnr += " · recalculado por el viento";

    QString modo = v.modo();
    if (v.estado() == EstadoDron::Hover)
        modo += " · hover";

    // Lo que se lee al lado del dron en el mapa.
    QString rotulo = v.identificador();
    if (viejo)
        rotulo += " · " + hace;
    else if (!gps)
        rotulo = "Última posición";

    // ALM-01, al elegir: con cuánto se llega a cada sitio.
    QVariantMap etiquetas;
    if (m_asistente.codigo() == "ALM-01" && m_asistente.paso() > 1 && !m_asistente.enManiobra()) {
        for (const Vuelo::Destino &d : v.destinos()) {
            const QString motivo = m_asistente.motivoDestino(d);
            etiquetas[d.id] = (d.id == "casa" ? QString("Casa") : d.id) + ": "
                              + (motivo.isEmpty() ? Formato::numero(d.llegada, 0) + " %" : motivo);
        }
    }

    QVariantMap alarmas;      // dato → prioridad
    const auto activas = m_alarmas.lista()->filas();
    for (const QVariantMap &a : activas) {
        const QString dato = a["dato"].toString();
        if (!dato.isEmpty() && !alarmas.contains(dato))    // van de más a menos grave
            alarmas[dato] = a["prioridad"].toString().toUpper();
    }
    const bool alta = !m_alarmas.altas().isEmpty();
    auto resaltar = [](QVariantMap mando, bool si) {     // el que conviene va en el color de acción principal
        mando["resaltado"] = si;
        return mando;
    };
    bool hayDestino = false;
    Punto destino = v.puntoDestino(hayDestino);
    // Fuera de la zona se ve a qué punto de la ruta volvería, también antes de elegir (F07-06a a F07-06M).
    if (m_asistente.codigo() == "ALM-06" && gps && !viejo
        && (v.estado() == EstadoDron::Hover || v.estado() == EstadoDron::EnVuelo)) {
        hayDestino = true;
        destino = v.puntoVuelta();
    }

    m_datos = {
        {"posicion", v.posicion()},
        {"altitud", Formato::numero(v.altitud(), 0) + " m"},
        {"velocidad", Formato::numero(v.velocidad(), 1) + " m/s"},
        {"rumbo", v.rumbo()},
        {"bateria", Formato::numero(v.bateria(), 0) + " %"},
        {"minutos", QString("Batería (%1 min)").arg(Formato::numero(v.autonomia(), 0))},
        {"enlace", Formato::numero(viejo ? 0 : v.enlace(), 0) + " %"},
        {"waypoint", QString("WP %1 de %2").arg(v.waypoint()).arg(v.totalWaypoints())},
        {"hechos", v.waypoint()},
        {"modo", modo},
        {"manual", v.modo() == "MANUAL"},
        {"hace", hace},
        {"alarmas", alarmas},
        {"pnr", pnr},
        {"pnrFalta", noAlcanza},
        {"pnrParte", gps ? qBound(0.0, v.margen() / 100, 1.0) : 0.0},
        {"dron", QVariantMap{{"latitud", v.latitud()}, {"longitud", v.longitud()}, {"rumbo", v.rumbo()}, {"rotulo", rotulo}}},
        {"destino", hayDestino ? Geo::aMapa(destino) : QVariantMap()},
        {"etiquetas", etiquetas},
        {"fotos", v.fotos()},
        {"fuera", m_alarmas.fueraDeZona()},
        {"camaraFija", v.camaraFija()},
        {"hayVideo", !viejo},
        {"aviso", v.aviso()},
        {"orden", v.ordenTexto()},
        {"estado", "Estado: " + v.estadoTexto()},
        {"hover", v.mandoHover()},
        {"casa", resaltar(v.mandoCasa(), !alta && (m_alarmas.activa("ALM-02") || m_alarmas.activa("ALM-05")))},
        {"aterrizar", resaltar(v.mandoAterrizar(), m_alarmas.activa("ALM-01"))},
        // «Volver a la ruta» solo sale cuando hace falta. Con ALM-06 se elige en el asistente.
        {"ruta", m_alarmas.fueraDeRuta() && !alta ? resaltar(v.mandoRuta(), true) : QVariantMap()},
        {"banda", m_alarmas.principal()},
        {"mision", v.mision()},
        {"piloto", m_sesion.nombre()},
    };
    emit cambiado();
}

void Tablero::guardar()
{
    const QVariant inspeccion = m_db.valor("SELECT inspeccion_id FROM misiones WHERE id = ?", {m_vuelo.misionId()});
    m_db.ejecutar("INSERT OR REPLACE INTO directo (id, vuelo_id, inspeccion_id, hora, datos) VALUES (1,?,?,?,?)",
                  {m_vuelo.vueloId(), inspeccion, Formato::ahora(),
                   QString::fromUtf8(QJsonDocument(QJsonObject::fromVariantMap(m_datos)).toJson(QJsonDocument::Compact))});
}

void Tablero::pasarTiempo(double segundos)
{
    if (!m_guardado.isEmpty() && (m_guardadoSegundos -= segundos) <= 0) {
        m_guardado.clear();
        emit fotoCambiada();
    }
    m_desdeUltima += segundos;
    if (m_desdeUltima < 1)
        return;
    m_desdeUltima = 0;
    if (m_siguiendo > 0)
        leer();
    else if (m_vuelo.enVuelo())
        guardar();
}

// ── Inspectora ────────────────────────────────────────────

bool Tablero::enDirecto(int inspeccionId) const
{
    const QString hora = m_db.valor("SELECT hora FROM directo WHERE inspeccion_id = ?", {inspeccionId}).toString();
    // Si la otra ventana se ha cerrado de golpe, la fila se queda pero ya no se actualiza.
    return !hora.isEmpty() && Formato::deBase(hora).secsTo(QDateTime::currentDateTime()) <= 5;
}

bool Tablero::seguir(int inspeccionId)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    if (!enDirecto(inspeccionId))
        return fallo("Ahora no hay ningún vuelo de esa inspección.");
    m_inspeccionId = inspeccionId;
    m_siguiendo = m_db.valor("SELECT vuelo_id FROM directo WHERE id = 1").toInt();
    m_vueloMapa = m_siguiendo;
    m_mapa = Rutas::leer(m_db, m_db.valor("SELECT ruta_id FROM vuelos WHERE id = ?", {m_siguiendo}).toInt())
                 .aMapa(m_carpetaMapas, m_siguiendo);
    emit mapaCambiado();
    leer();
    return true;
}

void Tablero::dejarDeSeguir()
{
    if (m_siguiendo == 0)
        return;
    m_siguiendo = 0;
    m_inspeccionId = 0;
    m_camino.clear();
    m_foto.clear();
    m_guardado.clear();
    escribir();
    emit fotoCambiada();
    emit trayectoriaCambiada();
}

void Tablero::leer()
{
    const auto filas = m_db.filas("SELECT d.datos, u.nombre AS piloto FROM directo d JOIN vuelos v ON v.id = d.vuelo_id"
                                  " JOIN usuarios u ON u.id = v.piloto_id WHERE d.vuelo_id = ?", {m_siguiendo});
    if (filas.isEmpty() || !enDirecto(m_inspeccionId)) {
        dejarDeSeguir();
        emit seguimientoTerminado();
        return;
    }
    m_datos = QJsonDocument::fromJson(filas.first()["datos"].toString().toUtf8()).object().toVariantMap();
    // La inspectora ve la alarma, pero no la reconoce ni manda.
    QVariantMap banda = m_datos["banda"].toMap();
    if (!banda.isEmpty() && banda["prioridad"] != "Alta")
        banda["banda"] = banda["bandaInspectora"];
    m_datos["banda"] = banda;
    m_datos["estado"] = "Solo lectura: el mando lo tiene " + filas.first()["piloto"].toString() + " · Piloto";
    m_camino = Rutas::leerTrayectoria(m_db, m_siguiendo);
    leerFoto();
    emit cambiado();
    emit trayectoriaCambiada();
}

void Tablero::leerFoto()
{
    const auto filas = m_db.filas("SELECT * FROM fotos_vuelo WHERE vuelo_id = ? AND vista = 0 ORDER BY id LIMIT 1", {m_siguiendo});
    if (filas.isEmpty() || !m_foto.isEmpty())
        return;
    m_foto = filas.first();
    m_foto["url"] = QUrl::fromLocalFile(m_carpetaFotos + "/" + m_foto["archivo"].toString());
    m_foto["pie"] = m_foto["rotulo"].toString() + " · " + Formato::hora(m_foto["hora"].toString()) + " · "
                    + Formato::posicion(m_foto["latitud"].toDouble(), m_foto["longitud"].toDouble());
    emit fotoCambiada();
}

QString Tablero::faltaFoto(const QString &elemento, const QString &prioridad) const
{
    QStringList partes;
    if (elemento.trimmed().isEmpty())
        partes << "elemento";
    if (!Hallazgos::prioridades().contains(prioridad))
        partes << "prioridad";
    return Formato::lista(partes);
}

bool Tablero::etiquetarFoto(const QString &elemento, const QString &descripcion, const QString &prioridad)
{
    if (!permitido(Permiso::GestionarInspecciones) || m_foto.isEmpty())
        return false;
    const QString falta = faltaFoto(elemento, prioridad);
    if (!falta.isEmpty())
        return fallo(falta);
    const int numero = Hallazgos::insertar(m_db, m_inspeccionId, elemento, descripcion, prioridad, m_foto);
    if (numero == 0 || !m_db.ejecutar("UPDATE fotos_vuelo SET vista = 1 WHERE id = ?", {m_foto["id"]}))
        return fallo("No se ha podido guardar el hallazgo.");
    m_foto.clear();
    m_guardado = "Hallazgo guardado · " + QTime::currentTime().toString("HH:mm");
    m_guardadoSegundos = Umbrales::SEGUNDOS_NOTA;
    borrarError();
    emit fotoCambiada();
    m_registro.anotar("Hallazgo", "Información", QString("Hallazgo %1 creado: %2").arg(numero).arg(elemento.trimmed()), prioridad);
    return true;
}

// La foto no se pierde: sigue en la base, sin hallazgo.
void Tablero::saltarFoto()
{
    if (m_foto.isEmpty())
        return;
    m_db.ejecutar("UPDATE fotos_vuelo SET vista = 1 WHERE id = ?", {m_foto["id"]});
    m_foto.clear();
    borrarError();
    emit fotoCambiada();
}
