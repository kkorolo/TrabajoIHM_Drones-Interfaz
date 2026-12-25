// MapaVista.h · dibuja el mapa: terreno, imagen de la misión, geovalla, ruta prevista y camino volado.
// Los puntos que se pulsan (waypoints, casa, dron…) los pone el QML encima, con aPantalla().
//
// Nuevo respecto a las prácticas: QQuickPaintedItem es un elemento de QML que se pinta en C++ con QPainter.
// Aquí está lo que en un mapa normal haría Qt Location, que no está instalado:
// pasar de latitud y longitud a píxeles, ampliar, arrastrar y seguir al dron.
//
// [Por confirmar] No hay fuente de mapas. El terreno es una ilustración, la misma del diseño.
#ifndef MAPAVISTA_H
#define MAPAVISTA_H

#include "Geo.h"

#include <QColor>
#include <QImage>
#include <QQuickPaintedItem>
#include <QUrl>

class QPainter;

class MapaVista : public QQuickPaintedItem
{
    Q_OBJECT
    // Contenido. Listas de {latitud, longitud}
    Q_PROPERTY(QVariantList ruta READ ruta WRITE ponerRuta NOTIFY contenidoCambiado)
    Q_PROPERTY(QVariantMap casa READ casa WRITE ponerCasa NOTIFY contenidoCambiado)   // la ruta empieza y acaba en ella
    Q_PROPERTY(QVariantList geovalla READ geovalla WRITE ponerGeovalla NOTIFY contenidoCambiado)
    Q_PROPERTY(QVariantList trayectoria READ trayectoria WRITE ponerTrayectoria NOTIFY contenidoCambiado)
    Q_PROPERTY(QVariantMap dron READ dron WRITE ponerDron NOTIFY contenidoCambiado)   // {} = no hay dron
    Q_PROPERTY(QVariantMap destino READ destino WRITE ponerDestino NOTIFY contenidoCambiado)   // línea a donde va
    Q_PROPERTY(QVariantMap imagen READ imagen WRITE ponerImagen NOTIFY contenidoCambiado)
    Q_PROPERTY(double margenArriba MEMBER m_margenArriba)            // sitio para los botones de arriba, en píxeles
    // Puntos que se pintan en el QML (puntos de emergencia, hallazgos) y que también tienen que verse al encuadrar
    Q_PROPERTY(QVariantList otros READ otros WRITE ponerOtros NOTIFY contenidoCambiado)
    Q_PROPERTY(QVariantMap centro READ centro WRITE ponerCentro NOTIFY contenidoCambiado)   // si no hay nada que enseñar
    Q_PROPERTY(QVariantList resaltados READ resaltados WRITE ponerResaltados NOTIFY contenidoCambiado)   // [[punto, punto], …]
    Q_PROPERTY(bool fuera READ fuera WRITE ponerFuera NOTIFY contenidoCambiado)       // ALM-06
    Q_PROPERTY(QVariant clave READ clave WRITE ponerClave NOTIFY contenidoCambiado)   // al cambiar, se encuadra otra vez

    // Colores: llegan de Paleta.qml
    Q_PROPERTY(QVariantList tonos READ tonos WRITE ponerTonos NOTIFY contenidoCambiado)
    Q_PROPERTY(QVariantMap colores READ colores WRITE ponerColores NOTIFY contenidoCambiado)
    Q_PROPERTY(qreal grosorRuta MEMBER m_grosorRuta NOTIFY contenidoCambiado)
    Q_PROPERTY(qreal grosorVolada MEMBER m_grosorVolada NOTIFY contenidoCambiado)

    Q_PROPERTY(int vista READ vista NOTIFY vistaCambiada)          // sube cada vez que el mapa se mueve o se amplía
    // false: todavía no hay nada que enseñar y no se sabe dónde está el mapa. No se puede pulsar en él (fallo 62).
    Q_PROPERTY(bool encuadrado READ encuadrado NOTIFY vistaCambiada)
    Q_PROPERTY(bool siguiendo READ siguiendo NOTIFY vistaCambiada)
    Q_PROPERTY(bool puedeAcercar READ puedeAcercar NOTIFY vistaCambiada)
    Q_PROPERTY(bool puedeAlejar READ puedeAlejar NOTIFY vistaCambiada)

public:
    explicit MapaVista(QQuickItem *parent = nullptr);
    void paint(QPainter *p) override;

    // El último argumento no se usa: al pasar «vista», el binding del QML se repite cuando el mapa se mueve.
    Q_INVOKABLE QPointF aPantalla(double latitud, double longitud, int vista = 0) const;
    Q_INVOKABLE QPointF esquinaGeovalla(int vista = 0) const;       // arriba a la izquierda, para su rótulo
    Q_INVOKABLE QVariantMap aTierra(double x, double y) const;      // {latitud, longitud}

    Q_INVOKABLE void ampliar(double factor);                        // desde el centro
    Q_INVOKABLE void ampliarEn(double factor, double x, double y);  // desde el ratón
    Q_INVOKABLE void arrastrar(double dx, double dy);               // deja de seguir al dron
    Q_INVOKABLE void centrar();                                     // en el dron o, si no hay, en todo el contenido
    Q_INVOKABLE void encuadrar();                                   // todo el contenido

    QVariantList ruta() const { return m_ruta; }
    QVariantMap casa() const { return m_casa; }
    QVariantList geovalla() const { return m_geovalla; }
    QVariantList trayectoria() const { return m_trayectoria; }
    QVariantMap dron() const { return m_dron; }
    QVariantMap destino() const { return m_destino; }
    QVariantMap imagen() const { return m_imagen; }
    QVariantMap centro() const { return m_centroInicial; }
    QVariantList otros() const { return m_otros; }
    bool fuera() const { return m_fuera; }
    QVariant clave() const { return m_clave; }
    QVariantList tonos() const { return m_tonos; }
    QVariantMap colores() const { return m_colores; }
    int vista() const { return m_vista; }
    bool encuadrado() const { return m_encuadrado; }
    bool siguiendo() const { return m_siguiendo; }
    bool puedeAcercar() const;
    bool puedeAlejar() const;

    void ponerRuta(const QVariantList &v);
    void ponerCasa(const QVariantMap &v);
    void ponerGeovalla(const QVariantList &v);
    void ponerTrayectoria(const QVariantList &v);
    void ponerDron(const QVariantMap &v);
    void ponerDestino(const QVariantMap &v);
    void ponerImagen(const QVariantMap &v);
    QVariantList resaltados() const { return m_resaltados; }
    void ponerResaltados(const QVariantList &v);
    void ponerCentro(const QVariantMap &v);
    void ponerOtros(const QVariantList &v);
    void ponerFuera(bool v);
    void ponerClave(const QVariant &v);
    void ponerTonos(const QVariantList &v);
    void ponerColores(const QVariantMap &v);

    // Terreno de ejemplo. También lo usa la descarga de mapas.
    // centro: punto del terreno que queda en el centro del rectángulo. metros: los que mide un píxel.
    static void pintarTerreno(QPainter &p, const QRectF &zona, const Punto &centro, double metros,
                              const QVariantList &tonos);

signals:
    void contenidoCambiado();
    void vistaCambiada();

protected:
    void geometryChange(const QRectF &nueva, const QRectF &vieja) override;
    void updatePolish() override;

private:
    void contenido();                 // algo ha cambiado: avisa y repinta
    void mover(const Punto &centro, double metros);
    double limiteLejos() const;       // metros por píxel hasta los que se puede alejar
    void seguirDron();
    QPolygonF linea(const QVariantList &puntos) const;

    QVariantList m_ruta, m_geovalla, m_trayectoria, m_resaltados, m_tonos, m_otros;
    QVariantMap m_casa, m_dron, m_destino, m_imagen, m_centroInicial, m_colores;
    QVariant m_clave;
    QImage m_foto;                    // la imagen de la misión, ya leída
    bool m_fuera = false;
    qreal m_grosorRuta = 3, m_grosorVolada = 8;

    Punto m_centro;                   // lo que se ve en el centro
    double m_metros = 1.7;            // metros por píxel
    double m_metrosEncuadre = 0;      // los del último encuadre automático
    double m_margenArriba = 60;
    bool m_encuadrado = false;
    bool m_siguiendo = true;
    int m_vista = 0;
};

#endif
