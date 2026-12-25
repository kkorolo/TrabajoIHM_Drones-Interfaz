#include "Aviso.h"

#include <QFont>
#include <QFontMetricsF>
#include <QKeyEvent>
#include <QMouseEvent>
#include <QtMath>

namespace {
constexpr double LADO = 16, ARRIBA = 11, LINEA = 22;       // márgenes del texto y alto de cada línea
const QRectF PERMITIDA(QPointF(32, 96), QPointF(1888, 1072));
constexpr double BANDA = 168;                              // con la banda a la vista, desde aquí
}

Aviso::Aviso(QObject *parent) : QObject(parent) {}

// Las líneas se deciden aquí y no en el QML: así lo que mide el recuadro es siempre lo que se ve.
QString Aviso::partir(const QString &texto, double ancho, QSizeF &tam)
{
    QFont letra("Inter");                    // la de Texto.qml, con tam 18
    letra.setPixelSize(18);
    const QFontMetricsF medida(letra);
    QStringList lineas;
    double mayor = 0;
    for (const QString &palabra : texto.split(' ')) {
        const QString junta = lineas.isEmpty() ? palabra : lineas.last() + " " + palabra;
        if (lineas.isEmpty() || medida.horizontalAdvance(junta) > ancho - 2 * LADO)
            lineas << palabra;
        else
            lineas.last() = junta;
    }
    for (const QString &l : std::as_const(lineas))
        mayor = qMax(mayor, medida.horizontalAdvance(l));
    tam = {qCeil(mayor) + 2 * LADO, lineas.size() * LINEA + 2 * ARRIBA};
    return lineas.join('\n');
}

Aviso::Sitio Aviso::colocar(const QRectF &boton, const QSizeF &tam, const QString &lugar, const QRectF &zona,
                            double xFalta, bool conBanda)
{
    const QPointF centro = boton.center();
    if (lugar == "barra")                    // a su izquierda, dentro de la barra
        return {{{boton.left() - HUECO - tam.width(), centro.y() - tam.height() / 2}, tam}, "derecha",
                {boton.left() - 2, centro.y()}};
    if (lugar == "panel" || lugar == "opcion") {      // debajo del último botón, centrado con el panel
        const QRectF caja({qMin(zona.center().x() - tam.width() / 2, PERMITIDA.right() - tam.width()), zona.bottom() - 14}, tam);
        return {caja, lugar == "panel" ? "arriba" : "", {centro.x(), caja.top() - 8}};
    }

    const double derecha = lugar == "mando" ? zona.right() : PERMITIDA.right();
    const double techo = conBanda ? BANDA : PERMITIDA.top();
    const double x = xFalta >= 0 ? xFalta - LADO : centro.x() - tam.width() / 2;
    double y = boton.top() - HUECO - tam.height();
    const bool encima = y >= techo;
    if (!encima)
        y = qMin(boton.bottom() + HUECO, PERMITIDA.bottom() - tam.height());
    const QRectF caja({qMax(PERMITIDA.left(), qMin(x, derecha - tam.width())), y}, tam);
    // El pico sigue en el botón, pero no se sale del recuadro ni cae en una esquina.
    const double punta = qBound(caja.left() + 16, centro.x(), caja.right() - 16);
    return {caja, encima ? "abajo" : "arriba", {punta, encima ? caja.bottom() + 8 : caja.top() - 8}};
}

void Aviso::mostrar(QObject *quien, const QString &motivo, const QRectF &boton, const QString &lugar,
                    const QRectF &zona, double xFalta)
{
    if (!quien || motivo.isEmpty() || m_repite)      // Intro mantenido solo lo saca una vez
        return;
    m_quien = quien;
    m_antes.clear();
    m_boton = boton;
    m_lugar = lugar;
    m_zona = zona;
    m_xFalta = xFalta;
    m_queda = SEGUNDOS;
    escribir(motivo);
}

void Aviso::escribir(const QString &motivo)
{
    QSizeF tam;
    m_texto = partir(motivo, m_lugar.isEmpty() ? ANCHO : ANCHO_EN_LINEA, tam);
    m_sitio = colocar(m_boton, tam, m_lugar, m_zona, m_xFalta, m_conBanda);
    emit cambiado();
}

void Aviso::cambiar(QObject *quien, const QString &motivo)
{
    if (!quien || m_quien != quien)
        return;
    if (motivo.isEmpty())
        quitar();
    else
        escribir(motivo);
}

void Aviso::quitar()
{
    m_antes.clear();
    if (!m_quien)
        return;
    m_quien.clear();
    emit cambiado();
}

void Aviso::pasarTiempo(double segundos)
{
    if (!m_quien)
        return;
    m_queda -= segundos;
    if (m_queda <= 0.001)
        quitar();
}

// Nuevo respecto a las prácticas: un filtro de eventos ve las pulsaciones y las teclas de la ventana antes que nadie.
// Aquí solo quita el aviso. Devuelve false para que la pulsación siga y haga además lo suyo.
void Aviso::vigilar(QQuickWindow *ventana, QQuickItem *lienzo)
{
    m_lienzo = lienzo;
    ventana->installEventFilter(this);
}

bool Aviso::eventFilter(QObject *, QEvent *evento)
{
    if (evento->type() == QEvent::KeyPress) {
        m_repite = static_cast<QKeyEvent *>(evento)->isAutoRepeat();
        if (m_repite)
            return false;
    } else if (evento->type() == QEvent::MouseButtonPress) {
        m_repite = false;
        // Encima del aviso, la pulsación es suya: lo quita él y no llega a lo que hay debajo (AvisoMotivo.qml).
        const QPointF punto = static_cast<QMouseEvent *>(evento)->position();
        if (m_quien && m_lienzo && m_sitio.caja.contains(m_lienzo->mapFromScene(punto)))
            return false;
    } else {
        return false;
    }
    const QPointer<QObject> antes = m_quien;
    quitar();
    m_antes = antes;
    return false;
}
