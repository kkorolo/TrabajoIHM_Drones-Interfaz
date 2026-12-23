#include "Geo.h"

#include <QPointF>
#include <QVariantMap>
#include <QtMath>

namespace {

constexpr double METROS_POR_GRADO = 111320.0;

// Pasa un punto a metros respecto a un origen: x = este, y = norte.
QPointF aMetros(const Punto &origen, const Punto &p)
{
    const double escalaLon = METROS_POR_GRADO * qCos(qDegreesToRadians(origen.lat));
    return QPointF((p.lon - origen.lon) * escalaLon, (p.lat - origen.lat) * METROS_POR_GRADO);
}

Punto masCercanoEnSegmento(const Punto &p, const Punto &a, const Punto &b)
{
    const QPointF A = aMetros(p, a), B = aMetros(p, b);   // p es el origen (0, 0)
    const QPointF AB = B - A;
    const double largo2 = QPointF::dotProduct(AB, AB);
    // t dice en qué parte del segmento cae el punto más cercano: 0 = a, 1 = b
    const double t = largo2 > 0 ? qBound(0.0, -QPointF::dotProduct(A, AB) / largo2, 1.0) : 0.0;
    return Punto{a.lat + (b.lat - a.lat) * t, a.lon + (b.lon - a.lon) * t, a.alt + (b.alt - a.alt) * t};
}

// Signo del giro a → b → c. Sirve para saber si dos segmentos se cortan.
double giro(const QPointF &a, const QPointF &b, const QPointF &c)
{
    return (b.x() - a.x()) * (c.y() - a.y()) - (b.y() - a.y()) * (c.x() - a.x());
}

bool seCortan(const QPointF &a, const QPointF &b, const QPointF &c, const QPointF &d)
{
    return giro(a, b, c) * giro(a, b, d) < 0 && giro(c, d, a) * giro(c, d, b) < 0;
}

} // namespace

namespace Geo {

bool valido(double lat, double lon)
{
    return qIsFinite(lat) && qIsFinite(lon) && qAbs(lat) <= 90 && qAbs(lon) <= 180;
}

double distancia(const Punto &a, const Punto &b)
{
    const QPointF d = aMetros(a, b);
    return qSqrt(QPointF::dotProduct(d, d));
}

double rumbo(const Punto &a, const Punto &b)
{
    const QPointF d = aMetros(a, b);
    const double grados = qRadiansToDegrees(qAtan2(d.x(), d.y()));
    return grados < 0 ? grados + 360 : grados;
}

Punto desplazar(const Punto &p, double metrosEste, double metrosNorte)
{
    Punto r = p;
    r.lat += metrosNorte / METROS_POR_GRADO;
    r.lon += metrosEste / (METROS_POR_GRADO * qCos(qDegreesToRadians(p.lat)));
    return r;
}

// Punto en polígono: se traza una línea horizontal desde el punto y se cuentan los lados que corta.
// Si el número es impar, el punto está dentro.
bool dentro(const Punto &p, const QList<Punto> &poligono)
{
    if (poligono.size() < 3)
        return false;
    bool resultado = false;
    for (int i = 0, j = poligono.size() - 1; i < poligono.size(); j = i++) {
        const Punto &a = poligono[i], &b = poligono[j];
        if ((a.lat > p.lat) != (b.lat > p.lat)
            && p.lon < (b.lon - a.lon) * (p.lat - a.lat) / (b.lat - a.lat) + a.lon)
            resultado = !resultado;
    }
    return resultado;
}

// Los dos extremos pueden estar dentro y el tramo salir por una esquina.
// Por eso también se mira si el tramo corta algún lado.
bool tramoSale(const Punto &a, const Punto &b, const QList<Punto> &poligono)
{
    if (!dentro(a, poligono) || !dentro(b, poligono))
        return true;
    const QPointF B = aMetros(a, b);
    for (int i = 0; i < poligono.size(); ++i) {
        const QPointF c = aMetros(a, poligono[i]);
        const QPointF d = aMetros(a, poligono[(i + 1) % poligono.size()]);
        if (seCortan(QPointF(0, 0), B, c, d))
            return true;
    }
    return false;
}

Punto masCercanoEnRuta(const Punto &p, const QList<Punto> &ruta)
{
    if (ruta.isEmpty())
        return p;
    Punto mejor = ruta.first();
    for (int i = 1; i < ruta.size(); ++i) {
        const Punto candidato = masCercanoEnSegmento(p, ruta[i - 1], ruta[i]);
        if (distancia(p, candidato) < distancia(p, mejor))
            mejor = candidato;
    }
    return mejor;
}

double distanciaARuta(const Punto &p, const QList<Punto> &ruta)
{
    return distancia(p, masCercanoEnRuta(p, ruta));
}

Punto vueltaALaRuta(const Punto &p, const QList<Punto> &ruta, const QList<Punto> &poligono)
{
    const Punto cercano = masCercanoEnRuta(p, ruta);
    if (poligono.size() < 3 || dentro(cercano, poligono))
        return cercano;
    // El más cercano está fuera: se recorre la ruta cada pocos metros y se elige entre los puntos de dentro.
    Punto mejor = cercano;
    double menor = -1;
    for (int i = 1; i < ruta.size(); ++i) {
        const Punto &a = ruta[i - 1], &b = ruta[i];
        const int pasos = qMax(1, int(distancia(a, b) / 5));
        for (int k = 0; k <= pasos; ++k) {
            const double t = double(k) / pasos;
            const Punto q{a.lat + (b.lat - a.lat) * t, a.lon + (b.lon - a.lon) * t, a.alt + (b.alt - a.alt) * t};
            if (dentro(q, poligono) && (menor < 0 || distancia(p, q) < menor)) {
                menor = distancia(p, q);
                mejor = q;
            }
        }
    }
    return mejor;
}

Punto masCercanoEnBorde(const Punto &p, const QList<Punto> &poligono)
{
    QList<Punto> cerrado = poligono;
    if (!poligono.isEmpty())
        cerrado.append(poligono.first());
    return masCercanoEnRuta(p, cerrado);
}

double longitud(const QList<Punto> &ruta)
{
    double total = 0;
    for (int i = 1; i < ruta.size(); ++i)
        total += distancia(ruta[i - 1], ruta[i]);
    return total;
}

QVariantMap aMapa(const Punto &p)
{
    return {{"latitud", p.lat}, {"longitud", p.lon}, {"altitud", p.alt}};
}

QVariantList aLista(const QList<Punto> &puntos)
{
    QVariantList lista;
    for (const Punto &p : puntos)
        lista.append(aMapa(p));
    return lista;
}

} // namespace Geo
