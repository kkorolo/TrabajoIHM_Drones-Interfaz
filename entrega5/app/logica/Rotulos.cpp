#include "Rotulos.h"

#include <QFont>
#include <QFontMetricsF>
#include <QtMath>

// Con cada posición del dron cambian varios datos seguidos: el mapa, la lista y los obstáculos. Se espera a tenerlos
// todos (llamada en cola) y se coloca una sola vez. Con datos a medias, un rótulo cambiaría de lado sin motivo.
void Rotulos::cambiar()
{
    emit datosCambiados();
    if (m_pendiente)
        return;
    m_pendiente = true;
    QMetaObject::invokeMethod(this, &Rotulos::colocar, Qt::QueuedConnection);
}

double Rotulos::anchoDe(const QString &texto)
{
    QFont letra("Inter");                    // la de Texto.qml, con tam 18 y fuerte
    letra.setPixelSize(18);
    letra.setWeight(QFont::DemiBold);
    return qCeil(QFontMetricsF(letra).horizontalAdvance(texto)) + 12;
}

QRectF Rotulos::rectangulo(Sitio sitio, const QPointF &centro, double medio, const QSizeF &tam)
{
    const double lejos = medio + HUECO, a = tam.width(), h = tam.height();
    double dx = -a / 2, dy = -h / 2;         // centrado
    switch (sitio) {
    case ArribaIzquierda: dx = -lejos - a; dy = -medio - h; break;
    case ArribaDerecha: dx = lejos; dy = -medio - h; break;
    case AbajoIzquierda: dx = -lejos - a; dy = medio; break;
    case AbajoDerecha: dx = lejos; dy = medio; break;
    case Debajo: dy = lejos; break;
    case Encima: dy = -lejos - h; break;
    case Izquierda: dx = -lejos - a; break;
    case Derecha: dx = lejos; break;
    case Cuantos: break;
    }
    return {centro + QPointF(dx, dy), tam};
}

void Rotulos::colocar()
{
    m_pendiente = false;
    const QRectF terreno(0, 0, m_ancho, m_alto);
    QList<QRectF> ocupado;
    for (const QVariant &v : std::as_const(m_obstaculos))
        ocupado << v.toRectF();

    QVariantMap sitios;
    QHash<QString, Sitio> puestos;
    for (const QVariant &v : std::as_const(m_lista)) {
        const QVariantMap r = v.toMap();
        const QString id = r["id"].toString(), texto = r["texto"].toString();
        const QPointF centro(r["x"].toDouble(), r["y"].toDouble());
        if (texto.isEmpty() || !terreno.contains(centro))      // sin su símbolo a la vista, un rótulo no dice nada
            continue;
        const QSizeF tam(anchoDe(texto), r.value("alto", 26).toDouble());
        const double medio = r["medio"].toDouble();

        QList<Sitio> orden;
        if (m_puestos.contains(id))
            orden << m_puestos[id];          // donde ya está
        if (r["debajo"].toBool())
            orden << Debajo;
        for (int i = 0; i < Cuantos; ++i)
            orden << Sitio(i);
        for (Sitio sitio : std::as_const(orden)) {
            const QRectF aqui = rectangulo(sitio, centro, medio, tam);
            const auto pisa = [&aqui](const QRectF &otro) { return otro.intersects(aqui); };
            if (!terreno.contains(aqui) || std::any_of(ocupado.cbegin(), ocupado.cend(), pisa))
                continue;
            puestos.insert(id, sitio);
            sitios[id] = QVariantMap{{"dx", aqui.x() - centro.x()}, {"dy", aqui.y() - centro.y()},
                                     {"ancho", tam.width()}, {"alto", tam.height()}};
            ocupado << aqui;
            break;
        }
    }
    m_puestos = puestos;
    if (sitios != m_sitios) {
        m_sitios = sitios;
        emit sitiosCambiados();
    }
}
