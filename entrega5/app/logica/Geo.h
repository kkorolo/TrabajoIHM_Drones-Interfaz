// Geo.h · geometría sobre el mapa: distancias, zona permitida y ruta.
// Las zonas miden pocos kilómetros, así que se trabaja en un plano local en metros.
#ifndef GEO_H
#define GEO_H

#include <QList>
#include <QVariantList>

struct Punto
{
    double lat = 0;
    double lon = 0;
    double alt = 0;   // metros sobre el despegue
};

namespace Geo {

bool valido(double lat, double lon);
double distancia(const Punto &a, const Punto &b);              // metros
double rumbo(const Punto &a, const Punto &b);                  // grados, 0 = norte
Punto desplazar(const Punto &p, double metrosEste, double metrosNorte);

bool dentro(const Punto &p, const QList<Punto> &poligono);     // zona permitida (ALM-06)
bool tramoSale(const Punto &a, const Punto &b, const QList<Punto> &poligono);

Punto masCercanoEnRuta(const Punto &p, const QList<Punto> &ruta);
double distanciaARuta(const Punto &p, const QList<Punto> &ruta);   // ALM-07
// Punto más cercano de la ruta que está dentro de la zona. Es a donde va «Volver a la ruta».
Punto vueltaALaRuta(const Punto &p, const QList<Punto> &ruta, const QList<Punto> &poligono);
Punto masCercanoEnBorde(const Punto &p, const QList<Punto> &poligono);
double longitud(const QList<Punto> &ruta);

QVariantMap aMapa(const Punto &p);                             // para el QML
QVariantList aLista(const QList<Punto> &puntos);

} // namespace Geo

#endif
