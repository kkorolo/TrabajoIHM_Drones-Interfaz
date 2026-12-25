#include "Rutas.h"

#include "BaseDatos.h"
#include "Formato.h"
#include "Imagenes.h"
#include "Umbrales.h"

#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSaveFile>
#include <QUrl>

// ── DatosRuta ─────────────────────────────────────────────

QList<Punto> DatosRuta::camino() const
{
    return waypoints.isEmpty() ? waypoints : QList<Punto>{casa()} + waypoints + QList<Punto>{casa()};
}

double DatosRuta::longitudConVuelta() const
{
    return Geo::longitud(camino());
}

// El rectángulo más pequeño que contiene todos los puntos.
static Rectangulo contorno(const QList<Punto> &puntos)
{
    if (puntos.isEmpty())
        return {};
    Rectangulo r{puntos[0].lat, puntos[0].lat, puntos[0].lon, puntos[0].lon};
    for (const Punto &p : puntos) {
        r.norte = qMax(r.norte, p.lat);
        r.sur = qMin(r.sur, p.lat);
        r.este = qMax(r.este, p.lon);
        r.oeste = qMin(r.oeste, p.lon);
    }
    return r;
}

Rectangulo DatosRuta::contorno() const
{
    QList<Punto> puntos = waypoints + geovalla;
    if (hayBase || !waypoints.isEmpty())
        puntos.append(casa());
    for (const PuntoEmergencia &e : emergencias)
        puntos.append(e.punto);
    return ::contorno(puntos);
}

Rectangulo DatosRuta::zonaMapa() const
{
    if (mapa.norte > mapa.sur)
        return mapa;
    return ::contorno(geovalla.size() >= 3 ? geovalla : waypoints);
}

QVariantMap DatosRuta::imagen(const QString &carpetaMapas) const
{
    if (mapaImagen.isEmpty())
        return {};
    const Rectangulo r = zonaMapa();
    return {{"archivo", QUrl::fromLocalFile(carpetaMapas + "/" + mapaImagen)},
            {"norte", r.norte}, {"sur", r.sur}, {"este", r.este}, {"oeste", r.oeste}};
}

QStringList DatosRuta::falta() const
{
    QStringList partes;
    if (waypoints.isEmpty())
        partes << "ruta";
    // Un archivo puede no traer la altitud. Se pide en «Preparar misión».
    for (const Punto &p : waypoints) {
        if (p.alt <= 0) {
            partes << "altitud";
            break;
        }
    }
    if (geovalla.size() < 3)
        partes << "geovalla";
    if (emergencias.isEmpty())
        partes << "punto de emergencia";
    return partes;
}

// P1, P2… El primer número libre, por si se ha borrado alguno. Si el nombre propuesto está libre, vale.
QString DatosRuta::nombreLibre(const QString &propuesto) const
{
    QStringList usados;
    for (const PuntoEmergencia &e : emergencias)
        usados << e.nombre;
    if (!propuesto.isEmpty() && !usados.contains(propuesto))
        return propuesto;
    int n = 1;
    while (usados.contains(QString("P%1").arg(n)))
        ++n;
    return QString("P%1").arg(n);
}

QVariantMap DatosRuta::aMapa(const QString &carpetaMapas, int clave) const
{
    QVariantList puntos;
    for (const PuntoEmergencia &e : emergencias)
        puntos.append(QVariantMap{{"nombre", e.nombre}, {"latitud", e.punto.lat}, {"longitud", e.punto.lon}});
    return {{"clave", clave}, {"ruta", Geo::aLista(waypoints)}, {"geovalla", Geo::aLista(geovalla)},
            {"casa", Geo::aMapa(casa())}, {"puntos", puntos}, {"imagen", imagen(carpetaMapas)},
            {"fuera", segmentosFuera()}};
}

QVariantList DatosRuta::segmentosFuera() const
{
    QVariantList lista;
    const QList<Punto> puntos = camino();
    for (int i = 0; geovalla.size() >= 3 && i + 1 < puntos.size(); ++i) {
        if (Geo::tramoSale(puntos[i], puntos[i + 1], geovalla))
            lista.append(QVariant(QVariantList{Geo::aMapa(puntos[i]), Geo::aMapa(puntos[i + 1])}));
    }
    return lista;
}

QString DatosRuta::tramosFuera() const
{
    if (geovalla.size() < 3 || waypoints.isEmpty())
        return QString();
    const QList<Punto> puntos = camino();
    auto nombre = [&puntos](int i) {
        return i == 0 || i + 1 == puntos.size() ? QString("Casa") : QString::number(i);
    };
    QStringList tramos;
    int inicio = -1;   // donde empieza el tramo malo que se está mirando
    for (int i = 0; i + 1 < puntos.size(); ++i) {
        const bool sale = Geo::tramoSale(puntos[i], puntos[i + 1], geovalla);
        if (sale && inicio < 0)
            inicio = i;
        const bool ultimo = i + 2 == puntos.size();
        if (inicio >= 0 && (!sale || ultimo)) {
            tramos << nombre(inicio) + "–" + nombre(sale ? i + 1 : i);
            inicio = -1;
        }
    }
    return Formato::tresPrimeros(tramos, ", ");
}

// ── Base de datos ─────────────────────────────────────────

namespace Rutas {

DatosRuta leer(BaseDatos &db, int rutaId)
{
    DatosRuta r;
    const auto cabecera = db.filas("SELECT * FROM rutas WHERE id = ?", {rutaId});
    if (cabecera.isEmpty())
        return r;
    const QVariantMap c = cabecera.first();
    r.id = rutaId;
    r.nombre = c["nombre"].toString();
    r.plantilla = c["plantilla"].toBool();
    r.mapaImagen = c["mapa_imagen"].toString();
    r.mapa.norte = c["mapa_norte"].toDouble();
    r.mapa.sur = c["mapa_sur"].toDouble();
    r.mapa.este = c["mapa_este"].toDouble();
    r.mapa.oeste = c["mapa_oeste"].toDouble();
    if (!c["casa_latitud"].isNull())
        r.ponerCasa({c["casa_latitud"].toDouble(), c["casa_longitud"].toDouble()});
    for (const auto &f : db.filas("SELECT * FROM waypoints WHERE ruta_id = ? ORDER BY orden", {rutaId}))
        r.waypoints.append({f["latitud"].toDouble(), f["longitud"].toDouble(), f["altitud"].toDouble()});
    for (const auto &f : db.filas("SELECT * FROM geovallas WHERE ruta_id = ? ORDER BY orden", {rutaId}))
        r.geovalla.append({f["latitud"].toDouble(), f["longitud"].toDouble()});
    for (const auto &f : db.filas("SELECT * FROM puntos_emergencia WHERE ruta_id = ? ORDER BY nombre", {rutaId}))
        r.emergencias.append({f["nombre"].toString(), {f["latitud"].toDouble(), f["longitud"].toDouble()}});
    return r;
}

static bool escribir(BaseDatos &db, DatosRuta &r)
{
    const QVariantList cabecera = {r.nombre, r.plantilla, r.mapaImagen.isNull() ? QString("") : r.mapaImagen,
                                   r.mapa.norte, r.mapa.sur, r.mapa.este, r.mapa.oeste,
                                   r.hayBase ? QVariant(r.base.lat) : QVariant(),
                                   r.hayBase ? QVariant(r.base.lon) : QVariant()};
    if (r.id == 0) {
        if (!db.ejecutar("INSERT INTO rutas (nombre, plantilla, mapa_imagen, mapa_norte, mapa_sur, mapa_este,"
                         " mapa_oeste, casa_latitud, casa_longitud) VALUES (?,?,?,?,?,?,?,?,?)", cabecera))
            return false;
        r.id = db.ultimoId();
    } else if (!db.ejecutar("UPDATE rutas SET nombre = ?, plantilla = ?, mapa_imagen = ?, mapa_norte = ?,"
                            " mapa_sur = ?, mapa_este = ?, mapa_oeste = ?, casa_latitud = ?, casa_longitud = ? WHERE id = ?",
                            cabecera + QVariantList{r.id})
               || !db.ejecutar("DELETE FROM waypoints WHERE ruta_id = ?", {r.id})
               || !db.ejecutar("DELETE FROM geovallas WHERE ruta_id = ?", {r.id})
               || !db.ejecutar("DELETE FROM puntos_emergencia WHERE ruta_id = ?", {r.id})) {
        return false;
    }
    for (int i = 0; i < r.waypoints.size(); ++i) {
        const Punto &p = r.waypoints[i];
        if (!db.ejecutar("INSERT INTO waypoints VALUES (?,?,?,?,?)", {r.id, i + 1, p.lat, p.lon, p.alt}))
            return false;
    }
    for (int i = 0; i < r.geovalla.size(); ++i) {
        if (!db.ejecutar("INSERT INTO geovallas VALUES (?,?,?,?)", {r.id, i + 1, r.geovalla[i].lat, r.geovalla[i].lon}))
            return false;
    }
    for (const PuntoEmergencia &e : r.emergencias) {
        if (!db.ejecutar("INSERT INTO puntos_emergencia VALUES (?,?,?,?)", {r.id, e.nombre, e.punto.lat, e.punto.lon}))
            return false;
    }
    return true;
}

bool guardar(BaseDatos &db, DatosRuta &ruta)
{
    const int idAnterior = ruta.id;
    if (db.empezar() && db.terminar(escribir(db, ruta)))
        return true;
    ruta.id = idAnterior;
    return false;
}

int copiar(BaseDatos &db, int rutaId, const QString &nombre, bool plantilla)
{
    DatosRuta r = leer(db, rutaId);
    if (r.id == 0)
        return 0;
    r.id = 0;
    r.nombre = nombre;
    r.plantilla = plantilla;
    return guardar(db, r) ? r.id : 0;
}

QVariantList leerTrayectoria(BaseDatos &db, int vueloId)
{
    QVariantList puntos;
    bool hueco = false;
    for (QVariantMap f : db.filas("SELECT latitud, longitud, altitud, waypoint, modo FROM telemetria WHERE vuelo_id = ?"
                                  " ORDER BY rowid", {vueloId})) {
        if (!f["latitud"].isNull()) {
            f["salto"] = hueco;
            puntos.append(f);
        }
        hueco = f["latitud"].isNull();
    }
    return puntos;
}

QString mapaOffline(BaseDatos &db, const DatosRuta &ruta)
{
    const Rectangulo zona = ruta.contorno(), imagen = ruta.zonaMapa();
    if (zona.norte == 0 && zona.sur == 0)      // ni ruta ni casa
        return QString();
    // La imagen cargada con la misión también vale para volar sin conexión.
    if (!ruta.mapaImagen.isEmpty() && imagen.norte >= zona.norte && imagen.sur <= zona.sur
        && imagen.este >= zona.este && imagen.oeste <= zona.oeste)
        return "imagen de la misión";
    return Formato::fecha(db.valor("SELECT fecha FROM mapas_offline WHERE norte >= ? AND sur <= ? AND este >= ?"
                                   " AND oeste <= ? ORDER BY fecha DESC LIMIT 1", {zona.norte, zona.sur, zona.este, zona.oeste}).toString());
}

// ── GeoJSON ───────────────────────────────────────────────
// En GeoJSON (RFC 7946) las coordenadas van al revés que al hablar: [longitud, latitud, altitud].

// El tipo de geometría dice qué es cada cosa: línea = ruta, polígono = geovalla, punto = emergencia.
// Así vale el archivo de cualquier programa de mapas, sin añadirle nada.

static bool leerPunto(const QJsonValue &valor, Punto &p, QString &error)
{
    const QJsonArray c = valor.toArray();
    // Sin números, los valores por defecto (999) tampoco son una posición.
    p.lon = c.at(0).toDouble(999);
    p.lat = c.at(1).toDouble(999);
    p.alt = qMax(0.0, c.at(2).toDouble(0));    // 0 = no la trae
    if (Geo::valido(p.lat, p.lon))
        return true;
    error = "el archivo tiene coordenadas que no existen. Revíselo.";
    return false;
}

static bool leerPuntos(const QJsonArray &lista, QList<Punto> &puntos, QString &error)
{
    for (const QJsonValue &v : lista) {
        Punto p;
        if (!leerPunto(v, p, error))
            return false;
        puntos.append(p);
    }
    return true;
}

static bool leerElemento(const QJsonObject &elemento, DatosRuta &r, QString &error)
{
    const QJsonObject geometria = elemento["geometry"].toObject();
    const QString tipo = geometria["type"].toString();
    const QJsonArray coordenadas = geometria["coordinates"].toArray();
    const QString repetida = "el archivo tiene más de una ruta o geovalla. Deje solo una.";

    if (tipo == "LineString") {
        if (!r.waypoints.isEmpty()) {
            error = repetida;
            return false;
        }
        return leerPuntos(coordenadas, r.waypoints, error);
    }
    if (tipo == "Polygon") {
        if (!r.geovalla.isEmpty() || coordenadas.size() > 1) {   // más de un anillo es un polígono con huecos
            error = repetida;
            return false;
        }
        if (!leerPuntos(coordenadas.at(0).toArray(), r.geovalla, error))
            return false;
        for (Punto &p : r.geovalla)
            p.alt = 0;                      // la geovalla no tiene altitud
        // GeoJSON repite el primer vértice al final para cerrar. Aquí se guarda una sola vez.
        if (r.geovalla.size() > 1 && Geo::distancia(r.geovalla.first(), r.geovalla.last()) == 0)
            r.geovalla.removeLast();
        if (r.geovalla.size() >= 3)
            return true;
        error = "la geovalla del archivo tiene menos de 3 vértices. Revíselo.";
        return false;
    }
    if (tipo == "Point") {
        Punto p;
        if (!leerPunto(geometria["coordinates"], p, error))
            return false;
        p.alt = 0;
        const QString nombre = elemento["properties"]["nombre"].toString().trimmed();
        // [Por confirmar] La especificación no dice cómo viene la casa. Aquí es un punto llamado «Casa».
        // Sin él, el dron despega desde el primer waypoint.
        if (nombre.compare("casa", Qt::CaseInsensitive) == 0)
            r.ponerCasa(p);
        else
            r.emergencias.append({r.nombreLibre(nombre), p});
        return true;
    }
    error = QString("el archivo tiene un elemento que no se puede usar: «%1». Quítelo.").arg(tipo);
    return false;
}

static bool leerMapa(const QJsonObject &mapa, const QString &carpetaArchivo, const QString &carpetaMapas,
                     DatosRuta &r, QString &error)
{
    // Las esquinas son opcionales. Sin ellas, la imagen se ajusta a la geovalla.
    if (mapa.contains("norte") || mapa.contains("sur") || mapa.contains("este") || mapa.contains("oeste")) {
        r.mapa = {mapa["norte"].toDouble(999), mapa["sur"].toDouble(999),
                  mapa["este"].toDouble(999), mapa["oeste"].toDouble(999)};
        if (!Geo::valido(r.mapa.norte, r.mapa.este) || !Geo::valido(r.mapa.sur, r.mapa.oeste)
            || r.mapa.norte <= r.mapa.sur || r.mapa.este <= r.mapa.oeste) {
            error = "las esquinas de la imagen del mapa no son correctas. Revíselas.";
            return false;
        }
    }
    // Solo se admite un archivo de la misma carpeta. Un GeoJSON ajeno no puede señalar otros archivos del disco.
    const QString nombre = mapa["imagen"].toString();
    QString motivo;
    if (!nombre.isEmpty() && QFileInfo(nombre).fileName() == nombre)
        r.mapaImagen = Imagenes::importar(carpetaArchivo + "/" + nombre, carpetaMapas, motivo);
    if (!r.mapaImagen.isEmpty())
        return true;
    error = "la imagen del mapa no es un JPG o un PNG de la misma carpeta que el archivo.";
    return false;
}

bool importar(const QString &archivo, const QString &carpetaMapas, DatosRuta &ruta, QString &error)
{
    // El error empieza siempre por el nombre del archivo.
    auto fallo = [&](const QString &motivo) {
        error = QFileInfo(archivo).fileName() + ": " + motivo;
        return false;
    };
    const QString noEs = "el archivo no es GeoJSON. Elija otro.";
    QFile f(archivo);
    if (!f.open(QIODevice::ReadOnly) || f.size() > Umbrales::BYTES_MAXIMOS_GEOJSON)
        return fallo(noEs);
    const QJsonObject raiz = QJsonDocument::fromJson(f.readAll()).object();
    QJsonArray elementos;
    if (raiz["type"].toString() == "FeatureCollection")
        elementos = raiz["features"].toArray();
    else if (raiz["type"].toString() == "Feature")
        elementos.append(raiz);
    else
        return fallo(noEs);

    DatosRuta r;
    QString motivo;
    r.nombre = raiz["nombre"].toString();
    for (const QJsonValue &v : std::as_const(elementos)) {
        if (!leerElemento(v.toObject(), r, motivo))
            return fallo(motivo);
    }
    if (r.waypoints.size() < 2)
        return fallo("el archivo no tiene ninguna ruta. Elija otro o dibújela en el mapa.");
    // La imagen se copia al final: si algo está mal, no queda un archivo suelto.
    if (raiz.contains("mapa")
        && !leerMapa(raiz["mapa"].toObject(), QFileInfo(archivo).path(), carpetaMapas, r, motivo))
        return fallo(motivo);
    ruta = r;
    return true;
}

bool exportar(const QString &archivo, const QString &carpetaMapas, const DatosRuta &ruta, QString &error)
{
    auto elemento = [](const QString &nombre, const QString &geometria, const QJsonArray &c) {
        const QJsonObject propiedades{{"nombre", nombre}};
        return QJsonObject{{"type", "Feature"}, {"properties", propiedades},
                           {"geometry", QJsonObject{{"type", geometria}, {"coordinates", c}}}};
    };
    QJsonArray elementos, linea, anillo;
    for (const Punto &p : ruta.waypoints)
        linea.append(QJsonArray{p.lon, p.lat, p.alt});
    elementos.append(elemento("Ruta", "LineString", linea));
    elementos.append(elemento("Casa", "Point", QJsonArray{ruta.casa().lon, ruta.casa().lat}));
    if (ruta.geovalla.size() >= 3) {
        for (const Punto &p : ruta.geovalla)
            anillo.append(QJsonArray{p.lon, p.lat});
        anillo.append(anillo.first());   // GeoJSON pide repetir el primer vértice al final
        QJsonArray anillos;
        anillos.append(anillo);
        elementos.append(elemento("Geovalla", "Polygon", anillos));
    }
    for (const PuntoEmergencia &e : ruta.emergencias)
        elementos.append(elemento(e.nombre, "Point", QJsonArray{e.punto.lon, e.punto.lat}));

    QJsonObject raiz{{"type", "FeatureCollection"}, {"nombre", ruta.nombre}, {"features", elementos}};
    if (!ruta.mapaImagen.isEmpty()) {
        const QFileInfo destino(archivo);
        const QString copia = Formato::rutaLibre(destino.path() + "/" + destino.completeBaseName() + "_mapa."
                                                 + QFileInfo(ruta.mapaImagen).suffix());
        if (!QFile::copy(carpetaMapas + "/" + ruta.mapaImagen, copia)) {
            error = "No se puede guardar en esa carpeta. Elija otra.";
            return false;
        }
        QJsonObject mapa{{"imagen", QFileInfo(copia).fileName()}};
        if (ruta.mapa.norte > ruta.mapa.sur) {
            mapa["norte"] = ruta.mapa.norte;
            mapa["sur"] = ruta.mapa.sur;
            mapa["este"] = ruta.mapa.este;
            mapa["oeste"] = ruta.mapa.oeste;
        }
        raiz["mapa"] = mapa;
    }
    QSaveFile f(archivo);
    const QByteArray datos = QJsonDocument(raiz).toJson();
    if (!f.open(QIODevice::WriteOnly) || f.write(datos) != datos.size() || !f.commit()) {
        error = "No se puede guardar en esa carpeta. Elija otra.";
        return false;
    }
    return true;
}

} // namespace Rutas
