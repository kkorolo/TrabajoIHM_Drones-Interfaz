#include "Historicos.h"

#include "Alarmas.h"
#include "Formato.h"
#include "Rutas.h"

#include <QFileInfo>

Historicos::Historicos(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent)
    : Gestor(db, sesion, registro, parent),
      m_vuelos({"id", "mision", "dron", "piloto", "fecha", "estado", "rutaId"}),
      m_revisiones({"id", "nombre", "estado", "fecha", "sector", "informe", "tieneInforme", "motivo", "aviso"})
{
    connect(&m_db, &BaseDatos::cambio, this, &Historicos::recargar);
    connect(&m_sesion, &Sesion::entrada, this, [this] {
        m_filtroDron = 0;
        m_filtroEstado.clear();
        m_filtroSector.clear();
        recargar();
    });
}

void Historicos::recargar()
{
    QList<QVariantMap> vuelos, revisiones;
    if (m_sesion.usuarioId() > 0) {
        // El vuelo que está en el aire todavía no es historia.
        for (QVariantMap f : m_db.filas(
                 "SELECT v.id, m.nombre AS mision, d.identificador AS dron, u.nombre AS piloto, v.inicio, v.estado,"
                 " v.ruta_id AS rutaId FROM vuelos v JOIN misiones m ON m.id = v.mision_id"
                 " JOIN drones d ON d.id = v.dron_id JOIN usuarios u ON u.id = v.piloto_id"
                 " WHERE v.estado <> 'En curso' AND (? = 0 OR v.dron_id = ?) ORDER BY v.inicio DESC, v.id DESC",
                 {m_filtroDron, m_filtroDron})) {
            f["fecha"] = Formato::fechaHora(f["inicio"].toString()).left(10);     // solo el día
            vuelos.append(f);
        }
    }
    if (m_sesion.puede(Permiso::GestionarInspecciones)) {
        // Un QString nulo llega a SQLite como NULL y no como texto vacío.
        const QString estado = m_filtroEstado.isNull() ? QString("") : m_filtroEstado;
        const QString sector = m_filtroSector.isNull() ? QString("") : m_filtroSector;
        for (QVariantMap f : m_db.filas(
                 "SELECT i.id, i.nombre, i.estado, i.fecha, i.sector, (SELECT pdf FROM informes"
                 " WHERE inspeccion_id = i.id ORDER BY id DESC LIMIT 1) AS informe FROM inspecciones i"
                 " WHERE (? = '' OR i.estado = ?) AND (? = '' OR i.sector = ?) ORDER BY i.fecha DESC, i.id DESC",
                 {estado, estado, sector, sector})) {
            const QString pdf = f["informe"].toString();
            f["fecha"] = Formato::fecha(f["fecha"].toString());
            f["tieneInforme"] = !pdf.isEmpty();
            f["motivo"] = pdf.isEmpty() ? QString("Esta inspección todavía no tiene informe. Se hace en «Inspecciones».")
                                        : QString();
            f["aviso"] = pdf.isEmpty() ? QString("Esta inspección todavía no tiene informe") : QString();
            f["informe"] = pdf.isEmpty() ? QString("Sin informe") : QFileInfo(pdf).fileName();
            revisiones.append(f);
        }
    }
    m_vuelos.poner(vuelos);
    m_revisiones.poner(revisiones);
    m_vacioVuelos = Formato::listaVacia(vuelos.size(), m_db.valor("SELECT COUNT(*) FROM vuelos WHERE estado <> 'En curso'").toInt(),
                                        "Todavía no hay vuelos", "Cada vuelo se guarda aquí solo, al aterrizar.",
                                        "No hay vuelos de ese dron", "Quite el filtro con «Todos» para ver los demás.");
    m_vacioRevisiones = Formato::listaVacia(revisiones.size(), m_db.valor("SELECT COUNT(*) FROM inspecciones").toInt(),
                                            "Todavía no hay revisiones", "Las inspecciones completadas salen aquí solas.",
                                            m_filtroEstado == "Pendiente" ? "No hay revisiones pendientes"
                                                                          : "No hay revisiones completadas");
    emit cambiado();
}

void Historicos::filtrarVuelos(int dronId)
{
    m_filtroDron = dronId;
    recargar();
}

void Historicos::filtrarRevisiones(const QString &estado, const QString &sector)
{
    m_filtroEstado = estado;
    m_filtroSector = sector;
    recargar();
}

QVariantList Historicos::trayectoria(int vueloId) const
{
    return m_sesion.usuarioId() == 0 ? QVariantList() : Rutas::leerTrayectoria(m_db, vueloId);
}

QVariantList Historicos::telemetria(int vueloId) const
{
    QVariantList muestras;
    if (m_sesion.usuarioId() == 0)
        return muestras;
    for (const auto &f : m_db.filas("SELECT * FROM telemetria WHERE vuelo_id = ? ORDER BY rowid", {vueloId}))
        muestras.append(f);
    return muestras;
}

// Una fila de la tabla «alarmas» con sus textos. La usan F09-V y el detalle que se abre desde el registro.
static QVariantMap conTextos(QVariantMap f)
{
    f["fechaHora"] = Formato::fechaHora(f["hora"].toString());
    f["conPosicion"] = !f["latitud"].isNull();
    f["posicion"] = f["latitud"].isNull() ? QString("—")
                                           : Formato::posicion(f["latitud"].toDouble(), f["longitud"].toDouble());
    for (const char *campo : {"hora", "reconocida_en", "resuelta_en"})
        f[campo] = f[campo].toString().isEmpty() ? QString("—") : Formato::hora(f[campo].toString());
    f["rotulo"] = f["mensaje"].toString() + " · " + f["hora"].toString();          // en el mapa
    f["cabecera"] = f["prioridad"].toString().toUpper() + " · " + f["hora"].toString();
    f["seguimiento"] = (f["reconocida_en"] == "—" ? QString("Sin reconocer") : "Reconocida " + f["reconocida_en"].toString())
                       + " · cerrada " + f["resuelta_en"].toString();
    return f;
}

QVariantMap Historicos::alarma(int alarmaId) const
{
    if (m_sesion.usuarioId() == 0)
        return {};
    const auto filas = m_db.filas("SELECT a.*, m.nombre AS mision, d.identificador AS dron, u.nombre AS piloto"
                                  " FROM alarmas a JOIN vuelos v ON v.id = a.vuelo_id JOIN misiones m ON m.id = v.mision_id"
                                  " JOIN drones d ON d.id = v.dron_id JOIN usuarios u ON u.id = v.piloto_id WHERE a.id = ?",
                                  {alarmaId});
    if (filas.isEmpty())
        return {};
    QVariantMap f = conTextos(filas.first());
    const bool activa = f["resuelta_en"] == "—";
    f["estado"] = activa ? "Activa" : "Cerrada";
    // Lo que se lee en F08-D
    f["cuando"] = f["fechaHora"].toString().replace(' ', " · ");
    f["aparato"] = f["dron"].toString() + " · " + f["piloto"].toString();
    f["donde"] = f["conPosicion"].toBool() ? f["posicion"].toString() : QString("Sin posición GPS");
    f["reconocida"] = f["reconocida_en"] != "—" ? f["reconocida_en"].toString() + " · " + f["reconocida_por"].toString()
                                                : activa ? QString("Todavía no") : QString("No se reconoció");
    f["resuelta"] = activa ? QString("Todavía no. La alarma sigue activa") : f["resuelta_en"].toString();
    f.insert(Alarmas::ficha(f["codigo"].toString()));
    return f;
}

QVariantList Historicos::alarmas(int vueloId) const
{
    QVariantList lista;
    if (m_sesion.usuarioId() == 0)
        return lista;
    for (const QVariantMap &f : m_db.filas("SELECT * FROM alarmas WHERE vuelo_id = ? ORDER BY id", {vueloId}))
        lista.append(conTextos(f));
    return lista;
}

QVariantMap Historicos::vuelo(int vueloId) const
{
    const auto filas = m_db.filas("SELECT v.id, v.ruta_id, v.inicio, v.fin, v.estado, m.nombre AS mision,"
                                  " d.identificador AS dron, u.nombre AS piloto FROM vuelos v"
                                  " JOIN misiones m ON m.id = v.mision_id JOIN drones d ON d.id = v.dron_id"
                                  " JOIN usuarios u ON u.id = v.piloto_id WHERE v.id = ?", {vueloId});
    if (filas.isEmpty() || m_sesion.usuarioId() == 0)
        return {};
    QVariantMap v = filas.first();
    const DatosRuta ruta = Rutas::leer(m_db, v["ruta_id"].toInt());
    const QVariantList camino = trayectoria(vueloId);
    QList<Punto> puntos;
    for (const QVariant &p : camino)
        puntos.append({p.toMap()["latitud"].toDouble(), p.toMap()["longitud"].toDouble()});
    v["fecha"] = Formato::fechaHora(v["inicio"].toString());
    v["duracion"] = QString("%1 min").arg(
        qRound(Formato::deBase(v["inicio"].toString()).secsTo(Formato::deBase(v["fin"].toString())) / 60.0));
    v["distancia"] = Formato::distancia(Geo::longitud(puntos));
    v["waypoint"] = m_db.valor("SELECT COALESCE(MAX(waypoint), 0) FROM telemetria WHERE vuelo_id = ?", {vueloId});
    v["totalWaypoints"] = ruta.waypoints.size();
    v["titulo"] = v["mision"].toString() + " · " + v["fecha"].toString().left(10) + " · " + v["estado"].toString();
    v["waypoints"] = QString("%1 de %2").arg(v["waypoint"].toInt()).arg(ruta.waypoints.size());
    v["mapa"] = ruta.aMapa(QString(), vueloId);
    v["trayectoria"] = camino;
    v["alarmas"] = alarmas(vueloId);
    return v;
}
