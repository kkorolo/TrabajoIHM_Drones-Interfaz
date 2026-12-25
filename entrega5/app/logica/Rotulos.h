// Rotulos.h · dónde va cada rótulo que se mueve con el mapa: «DRN-01», «P2: 22 %», «Tramo 8–10 fuera de la zona»
// y los de las alarmas de F09-V. Una sola regla para todos (fallo 65).
//
// Cada rótulo prueba ocho sitios alrededor de su símbolo y se queda en el primero que cabe en el terreno y no pisa
// ningún obstáculo. Mientras ese sitio siga libre no lo cambia: así no salta de lado con cada posición nueva.
// Si no cabe en ninguno, no se enseña. El símbolo no se quita nunca.
// Aquí todo son píxeles del terreno. La usa Mapa.qml.
#ifndef ROTULOS_H
#define ROTULOS_H

#include <QHash>
#include <QObject>
#include <QRectF>
#include <QVariantMap>

class Rotulos : public QObject
{
    Q_OBJECT
    Q_PROPERTY(double ancho MEMBER m_ancho WRITE ponerAncho NOTIFY datosCambiados)      // del terreno
    Q_PROPERTY(double alto MEMBER m_alto WRITE ponerAlto NOTIFY datosCambiados)
    Q_PROPERTY(QVariantList obstaculos MEMBER m_obstaculos WRITE ponerObstaculos NOTIFY datosCambiados)   // rectángulos
    // Por orden: el primero elige antes. {id, x, y, medio, texto, alto, debajo}
    // x, y: centro de su símbolo. medio: la mitad de lo que mide. debajo: true si empieza por ese sitio.
    Q_PROPERTY(QVariantList lista MEMBER m_lista WRITE ponerLista NOTIFY datosCambiados)
    // id → {dx, dy, ancho, alto}, desde el centro del símbolo. El que no está, no se enseña.
    Q_PROPERTY(QVariantMap sitios READ sitios NOTIFY sitiosCambiados)

public:
    enum Sitio { ArribaIzquierda, ArribaDerecha, AbajoIzquierda, AbajoDerecha, Debajo, Encima, Izquierda, Derecha, Cuantos };
    static constexpr double HUECO = 8;       // px entre el símbolo y su rótulo

    using QObject::QObject;

    void ponerAncho(double v) { m_ancho = v; cambiar(); }
    void ponerAlto(double v) { m_alto = v; cambiar(); }
    void ponerObstaculos(const QVariantList &v) { m_obstaculos = v; cambiar(); }
    void ponerLista(const QVariantList &v) { m_lista = v; cambiar(); }
    QVariantMap sitios() const { return m_sitios; }

    void colocar();                          // se llama sola cuando cambia algo
    static double anchoDe(const QString &texto);                                  // con sus márgenes
    static QRectF rectangulo(Sitio sitio, const QPointF &centro, double medio, const QSizeF &tam);

signals:
    void datosCambiados();
    void sitiosCambiados();

private:
    void cambiar();

    double m_ancho = 0, m_alto = 0;
    QVariantList m_obstaculos, m_lista;
    QVariantMap m_sitios;
    QHash<QString, Sitio> m_puestos;         // dónde está ahora cada uno
    bool m_pendiente = false;
};

#endif
