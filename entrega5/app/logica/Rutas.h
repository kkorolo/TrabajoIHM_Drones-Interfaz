// Rutas.h · una ruta con todo lo que va con ella: waypoints, geovalla, puntos de emergencia e imagen del mapa.
// Aquí se lee y se guarda en la base y en archivos GeoJSON.
#ifndef RUTAS_H
#define RUTAS_H

#include "Geo.h"

#include <QString>
#include <QStringList>
#include <QVariantMap>

class BaseDatos;

struct PuntoEmergencia
{
    QString nombre;   // P1, P2…
    Punto punto;
};

struct Rectangulo
{
    double norte = 0, sur = 0, este = 0, oeste = 0;
};

struct DatosRuta
{
    int id = 0;
    QString nombre;
    bool plantilla = false;
    bool hayBase = false;        // la casa está guardada. Si no, es el primer waypoint
    Punto base;                  // punto de despegue
    QList<Punto> waypoints;
    QList<Punto> geovalla;       // zona permitida, sin repetir el primer vértice al final
    QList<PuntoEmergencia> emergencias;
    QString mapaImagen;          // nombre del archivo en la carpeta de mapas. Vacío = sin imagen
    Rectangulo mapa;             // esquinas de la imagen. Todo 0 = ajustada a la geovalla

    Punto casa() const { return hayBase || waypoints.isEmpty() ? base : waypoints.first(); }
    void ponerCasa(const Punto &p) { base = p; hayBase = true; }
    QList<Punto> camino() const;        // casa, waypoints y casa. Vacío si no hay ruta
    double longitudConVuelta() const;   // metros: toda la ruta y volver a casa
    QStringList falta() const;          // «ruta», «altitud», «geovalla», «punto de emergencia»
    Rectangulo zonaMapa() const;        // dónde va la imagen
    QString nombreLibre(const QString &propuesto = QString()) const;   // para un punto de emergencia
    Rectangulo contorno() const;        // todo lo que hay en la ruta, con la geovalla y los puntos de emergencia
    QVariantMap imagen(const QString &carpetaMapas) const;   // archivo y esquinas, para el QML. {} = sin imagen
    void ponerMapa(const DatosRuta &otra) { mapaImagen = otra.mapaImagen; mapa = otra.mapa; }
    // Todo lo que se dibuja en un mapa. Al cambiar la clave, el mapa se encuadra otra vez.
    QVariantMap aMapa(const QString &carpetaMapas, int clave) const;
    QVariantList segmentosFuera() const;    // los trozos de ruta que salen de la geovalla: [[punto, punto], …]
    QString tramosFuera() const;        // «8–10» o «1–3, 4–6, 7–9 y 2 más». Vacío si todo está dentro (D51, D52)
};

namespace Rutas {

DatosRuta leer(BaseDatos &db, int rutaId);
bool guardar(BaseDatos &db, DatosRuta &ruta);          // id 0: crea una nueva y le pone el id
int copiar(BaseDatos &db, int rutaId, const QString &nombre, bool plantilla = false);   // 0 si falla

// Camino volado: {latitud, longitud, altitud, salto}. salto = no se sabe por dónde pasó hasta ese punto.
QVariantList leerTrayectoria(BaseDatos &db, int vueloId);

// Fecha del mapa que cubre toda la ruta sin Internet, o "" si no hay ninguno.
QString mapaOffline(BaseDatos &db, const DatosRuta &ruta);

// GeoJSON (el formato está en el README). carpetaMapas: donde la aplicación guarda las imágenes.
bool importar(const QString &archivo, const QString &carpetaMapas, DatosRuta &ruta, QString &error);
bool exportar(const QString &archivo, const QString &carpetaMapas, const DatosRuta &ruta, QString &error);

} // namespace Rutas

#endif
