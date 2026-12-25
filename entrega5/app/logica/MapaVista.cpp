#include "MapaVista.h"

#include <QImageReader>
#include <QPainter>
#include <QPainterPath>
#include <QtMath>

namespace {
constexpr double METROS_INICIO = 1.7;     // metros por píxel cuando solo hay un punto o ninguno
constexpr double METROS_CERCA = 0.05, METROS_LEJOS = 20;   // límites del zoom, en metros por píxel
constexpr double ANCHO_MINIMO = 160;      // px. El dibujo del terreno no se repite más pequeño: serían miles de copias
constexpr double BORDE_DRON = 80;    // px. [Por confirmar] a esta distancia del borde el mapa sigue al dron
constexpr double METROS_GRADO = 111320;

// El terreno de ejemplo se dibujó con esta casa y a esta escala. Así cae donde en el diseño.
const Punto CASA_TERRENO{39.4600, -0.3450, 0};
constexpr double ANCHO = 1920, ALTO = 900, CASA_X = 1026, CASA_Y = 596, METROS_TERRENO = 1.7072;

struct Mancha { int tono; double grosor; const char *camino; };   // grosor 0 = rellena
const Mancha TERRENO[] = {
    {1, 0, "M 0 420 L 330 360 L 460 620 L 180 900 L 0 900 Z"},
    {1, 0, "M 560 0 L 900 0 L 860 180 L 600 230 Z"},
    {1, 0, "M 1180 120 L 1500 60 L 1580 330 L 1290 400 Z"},
    {1, 0, "M 1300 560 L 1620 500 L 1700 900 L 1340 900 Z"},
    {1, 0, "M 640 380 L 880 350 L 900 560 L 700 600 Z"},
    {2, 0, "M 60 90 C 150 20 300 60 320 150 C 330 250 190 290 100 240 C 20 200 10 140 60 90 Z"},
    {2, 0, "M 1000 640 C 1070 590 1190 620 1200 700 C 1200 780 1080 800 1020 760 C 970 730 960 680 1000 640 Z"},
    {2, 0, "M 1690 120 C 1770 60 1900 110 1910 210 C 1910 320 1770 340 1700 280 C 1650 240 1640 160 1690 120 Z"},
    {3, 30, "M -20 330 C 200 300 330 420 520 330 C 720 240 900 330 1090 250 C 1300 160 1460 470 1940 430"},
    {4, 14, "M 430 -20 C 470 250 560 420 540 920"},
    {4, 10, "M 540 700 C 900 640 1400 480 1940 640"},
};

// Lee un camino escrito como en SVG. Solo con las letras M, L, C y Z.
QPainterPath leerCamino(const QString &texto)
{
    QPainterPath camino;
    const QStringList t = texto.split(' ');
    for (int i = 0; i < t.size();) {
        auto punto = [&t, i](int k) { return QPointF(t[i + 1 + 2 * k].toDouble(), t[i + 2 + 2 * k].toDouble()); };
        if (t[i] == "M") { camino.moveTo(punto(0)); i += 3; }
        else if (t[i] == "L") { camino.lineTo(punto(0)); i += 3; }
        else if (t[i] == "C") { camino.cubicTo(punto(0), punto(1), punto(2)); i += 7; }
        else { camino.closeSubpath(); ++i; }
    }
    return camino;
}

Punto aPunto(const QVariant &v)
{
    const QVariantMap m = v.toMap();
    return {m["latitud"].toDouble(), m["longitud"].toDouble()};
}

double achatar(double latitud) { return qCos(qDegreesToRadians(latitud)); }   // un grado de longitud mide menos
}

MapaVista::MapaVista(QQuickItem *parent) : QQuickPaintedItem(parent)
{
    setAntialiasing(true);
}

// ── Contenido ─────────────────────────────────────────────

void MapaVista::contenido()
{
    emit contenidoCambiado();
    if (!m_encuadrado)
        polish();
    update();
}

// Qt la llama una vez antes de dibujar, cuando ya han llegado todos los datos nuevos (la ruta, la geovalla…).
void MapaVista::updatePolish()
{
    if (!m_encuadrado)
        encuadrar();
}

void MapaVista::ponerRuta(const QVariantList &v) { m_ruta = v; contenido(); }
void MapaVista::ponerCasa(const QVariantMap &v) { m_casa = v; contenido(); }
void MapaVista::ponerGeovalla(const QVariantList &v) { m_geovalla = v; contenido(); }
void MapaVista::ponerTrayectoria(const QVariantList &v) { m_trayectoria = v; contenido(); }
void MapaVista::ponerDestino(const QVariantMap &v) { m_destino = v; contenido(); }
void MapaVista::ponerResaltados(const QVariantList &v) { m_resaltados = v; contenido(); }
void MapaVista::ponerCentro(const QVariantMap &v) { m_centroInicial = v; contenido(); }
void MapaVista::ponerOtros(const QVariantList &v) { m_otros = v; contenido(); }
void MapaVista::ponerTonos(const QVariantList &v) { m_tonos = v; contenido(); }
void MapaVista::ponerColores(const QVariantMap &v) { m_colores = v; contenido(); }

void MapaVista::ponerFuera(bool v)
{
    if (v != m_fuera) {
        m_fuera = v;
        contenido();
    }
}

void MapaVista::ponerDron(const QVariantMap &v)
{
    m_dron = v;
    seguirDron();
    contenido();
}

void MapaVista::ponerImagen(const QVariantMap &v)
{
    if (v["archivo"] != m_imagen["archivo"]) {
        QImageReader lector(v["archivo"].toUrl().toLocalFile());
        lector.setAutoTransform(true);
        m_foto = v.isEmpty() ? QImage() : lector.read();
    }
    m_imagen = v;
    contenido();
}

void MapaVista::ponerClave(const QVariant &v)
{
    if (v == m_clave)
        return;
    m_clave = v;
    m_encuadrado = false;
    m_siguiendo = true;
    emit vistaCambiada();
    contenido();
}

// ── Vista ─────────────────────────────────────────────────

QPointF MapaVista::aPantalla(double latitud, double longitud, int) const
{
    return {width() / 2 + (longitud - m_centro.lon) * METROS_GRADO * achatar(m_centro.lat) / m_metros,
            height() / 2 - (latitud - m_centro.lat) * METROS_GRADO / m_metros};
}

QVariantMap MapaVista::aTierra(double x, double y) const
{
    return {{"latitud", m_centro.lat - (y - height() / 2) * m_metros / METROS_GRADO},
            {"longitud", m_centro.lon + (x - width() / 2) * m_metros / (METROS_GRADO * achatar(m_centro.lat))}};
}

void MapaVista::mover(const Punto &centro, double metros)
{
    m_centro = {qBound(-85.0, centro.lat, 85.0), qBound(-180.0, centro.lon, 180.0)};
    m_metros = qBound(METROS_CERCA, metros, limiteLejos());
    ++m_vista;
    emit vistaCambiada();
    update();
}

// Un punto a cientos de kilómetros también tiene que caber: el encuadre automático puede pasar del límite del zoom,
// y se puede volver a alejar hasta él (fallos 54 y 58).
double MapaVista::limiteLejos() const { return qMax(METROS_LEJOS, m_metrosEncuadre); }

bool MapaVista::puedeAcercar() const { return m_metros > METROS_CERCA; }
bool MapaVista::puedeAlejar() const { return m_metros < limiteLejos(); }

void MapaVista::encuadrar()
{
    if (width() < 1 || height() < 1)
        return;
    // Todo lo que se dibuja: ruta, geovalla, casa, puntos de emergencia y hallazgos (fallos 20 y 39).
    QVariantList puntos = m_ruta + m_geovalla + m_otros;
    if (!m_casa.isEmpty())
        puntos.append(m_casa);
    if (puntos.isEmpty()) {
        m_encuadrado = !m_centroInicial.isEmpty();
        m_metrosEncuadre = METROS_INICIO;
        if (m_encuadrado)
            mover(aPunto(m_centroInicial), METROS_INICIO);
        return;                      // sin nada que enseñar, se hará cuando llegue el contenido
    }
    double norte = -90, sur = 90, este = -180, oeste = 180;
    for (const QVariant &v : std::as_const(puntos)) {
        const Punto q = aPunto(v);
        norte = qMax(norte, q.lat);
        sur = qMin(sur, q.lat);
        este = qMax(este, q.lon);
        oeste = qMin(oeste, q.lon);
    }
    // Arriba van las etiquetas y a la derecha, los botones.
    const double izquierda = 60, derecha = 84, arriba = m_margenArriba, abajo = 34;
    const double medio = (norte + sur) / 2;
    const double metros = puntos.size() == 1 ? METROS_INICIO : qMax(qMax((este - oeste) * METROS_GRADO * achatar(medio) / qMax(width() - izquierda - derecha, 50.0),
                                    (norte - sur) * METROS_GRADO / qMax(height() - arriba - abajo, 50.0)), 0.3);
    m_encuadrado = true;
    m_metrosEncuadre = metros;
    mover({medio + (arriba - abajo) / 2 * metros / METROS_GRADO,
           (este + oeste) / 2 + (derecha - izquierda) / 2 * metros / (METROS_GRADO * achatar(medio))}, metros);
    seguirDron();
}

void MapaVista::ampliar(double factor) { ampliarEn(factor, width() / 2, height() / 2); }

void MapaVista::ampliarEn(double factor, double x, double y)
{
    // El punto que está bajo el ratón no se mueve.
    const Punto fijo = aPunto(aTierra(x, y));
    const double metros = qBound(METROS_CERCA, m_metros / factor, limiteLejos());
    mover({fijo.lat + (y - height() / 2) * metros / METROS_GRADO,
           fijo.lon - (x - width() / 2) * metros / (METROS_GRADO * achatar(m_centro.lat))}, metros);
    seguirDron();
}

void MapaVista::arrastrar(double dx, double dy)
{
    m_encuadrado = true;
    m_siguiendo = false;
    mover(aPunto(aTierra(width() / 2 - dx, height() / 2 - dy)), m_metros);
    seguirDron();      // si con esto el dron se queda fuera, se le vuelve a seguir
}

void MapaVista::centrar()
{
    m_siguiendo = true;
    if (m_dron.isEmpty())
        encuadrar();
    else
        mover(aPunto(m_dron), m_metros);
}

// El mapa se mueve lo justo para que el dron no llegue al borde. El dron nunca sale del mapa (D18).
void MapaVista::seguirDron()
{
    if (m_dron.isEmpty() || width() < 1)
        return;
    const QPointF q = aPantalla(m_dron["latitud"].toDouble(), m_dron["longitud"].toDouble());
    if (!m_siguiendo && QRectF(24, 24, width() - 48, height() - 48).contains(q))
        return;
    m_siguiendo = true;
    const double bordeX = qMin(BORDE_DRON, width() / 3), bordeY = qMin(BORDE_DRON, height() / 3);
    const double dx = q.x() - qBound(bordeX, q.x(), width() - bordeX);
    const double dy = q.y() - qBound(bordeY, q.y(), height() - bordeY);
    if (qAbs(dx) > 0.01 || qAbs(dy) > 0.01)
        mover(aPunto(aTierra(width() / 2 + dx, height() / 2 + dy)), m_metros);
}

void MapaVista::geometryChange(const QRectF &nueva, const QRectF &vieja)
{
    QQuickPaintedItem::geometryChange(nueva, vieja);
    if (nueva.size() == vieja.size())
        return;
    if (!m_encuadrado || vieja.width() < 1) {
        m_encuadrado = false;
        polish();
    } else {
        ++m_vista;
        emit vistaCambiada();
        seguirDron();
    }
    update();
}

// ── Pintar ────────────────────────────────────────────────

void MapaVista::pintarTerreno(QPainter &p, const QRectF &zona, const Punto &centro, double metros,
                              const QVariantList &tonos)
{
    if (tonos.size() < 5)
        return;
    static QList<QPainterPath> caminos;
    if (caminos.isEmpty()) {
        for (const Mancha &m : TERRENO)
            caminos.append(leerCamino(m.camino));
    }
    auto color = [&tonos](int i) { return tonos[i].value<QColor>(); };
    p.save();
    p.setClipRect(zona, Qt::IntersectClip);
    p.fillRect(zona, color(0));
    // Píxel (0, 0) del dibujo del terreno, en píxeles de aquí.
    double escala = METROS_TERRENO / metros;
    while (ANCHO * escala < ANCHO_MINIMO)
        escala *= 2;                 // desde muy lejos es solo un fondo, y así se dibuja rápido
    const double x0 = zona.center().x() + (CASA_TERRENO.lon - centro.lon) * METROS_GRADO * achatar(CASA_TERRENO.lat) / metros
                      - CASA_X * escala;
    const double y0 = zona.center().y() - (CASA_TERRENO.lat - centro.lat) * METROS_GRADO / metros - CASA_Y * escala;
    const double ancho = ANCHO * escala, alto = ALTO * escala;
    // El dibujo se repite en espejo, para que el río y los caminos no se corten.
    for (int i = qFloor((zona.left() - x0) / ancho); x0 + i * ancho < zona.right(); ++i) {
        for (int j = qFloor((zona.top() - y0) / alto); y0 + j * alto < zona.bottom(); ++j) {
            p.save();
            p.translate(x0 + i * ancho + (i % 2 ? ancho : 0), y0 + j * alto + (j % 2 ? alto : 0));
            p.scale(i % 2 ? -escala : escala, j % 2 ? -escala : escala);
            p.setClipRect(QRectF(0, 0, ANCHO, ALTO), Qt::IntersectClip);
            for (int k = 0; k < caminos.size(); ++k) {
                if (TERRENO[k].grosor > 0)
                    p.strokePath(caminos[k], QPen(color(TERRENO[k].tono), TERRENO[k].grosor));
                else
                    p.fillPath(caminos[k], color(TERRENO[k].tono));
            }
            p.restore();
        }
    }
    p.restore();
}

QPolygonF MapaVista::linea(const QVariantList &puntos) const
{
    QPolygonF resultado;
    for (const QVariant &v : puntos)
        resultado << aPantalla(v.toMap()["latitud"].toDouble(), v.toMap()["longitud"].toDouble());
    return resultado;
}

QPointF MapaVista::esquinaGeovalla(int) const { return linea(m_geovalla).boundingRect().topLeft(); }

void MapaVista::paint(QPainter *p)
{
    auto color = [this](const char *nombre) { return m_colores[nombre].value<QColor>(); };
    p->setRenderHint(QPainter::Antialiasing);
    p->setRenderHint(QPainter::SmoothPixmapTransform);
    pintarTerreno(*p, boundingRect(), m_centro, m_metros, m_tonos);

    if (!m_foto.isNull())
        p->drawImage(QRectF(aPantalla(m_imagen["norte"].toDouble(), m_imagen["oeste"].toDouble()),
                            aPantalla(m_imagen["sur"].toDouble(), m_imagen["este"].toDouble())), m_foto);

    // Geovalla: discontinua. Con el dron fuera, roja, continua y más gruesa.
    if (m_geovalla.size() >= 2) {
        QPen lapiz(color(m_fuera ? "alarma" : "geovalla"), m_fuera ? 8 : 4, Qt::SolidLine, Qt::FlatCap);
        lapiz.setJoinStyle(Qt::MiterJoin);
        if (!m_fuera)
            lapiz.setDashPattern({3, 2});        // se cuenta en grosores: 12 y 8 px
        p->setPen(lapiz);
        p->drawPolygon(linea(m_geovalla));
    }

    if (!m_ruta.isEmpty()) {
        QVariantList puntos = m_ruta;
        if (!m_casa.isEmpty()) {
            puntos.prepend(m_casa);
            puntos.append(m_casa);
        }
        p->setPen(QPen(color("ruta"), m_grosorRuta, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin));
        p->drawPolyline(linea(puntos));
    }

    p->setPen(QPen(color("volada"), 9, Qt::SolidLine, Qt::FlatCap));
    for (const QVariant &trozo : std::as_const(m_resaltados))
        p->drawPolyline(linea(trozo.toList()));

    // Camino volado, a trozos: donde se perdió la señal va en línea discontinua.
    QVariantList camino = m_trayectoria;
    if (!camino.isEmpty() && !m_dron.isEmpty())
        camino.append(m_dron);
    const QPolygonF puntos = linea(camino);
    const QPen seguida(color("volada"), m_grosorVolada, Qt::SolidLine, Qt::RoundCap, Qt::RoundJoin);
    QPen discontinua(color("volada"), 3, Qt::SolidLine, Qt::FlatCap);
    discontinua.setDashPattern({4, 3});
    int desde = 0;
    for (int i = 1; i <= puntos.size(); ++i) {
        const bool salto = i < puntos.size() && camino[i].toMap()["salto"].toBool();
        if (i < puntos.size() && !salto)
            continue;
        p->setPen(seguida);
        p->drawPolyline(puntos.mid(desde, i - desde));
        if (salto) {
            p->setPen(discontinua);
            p->drawLine(puntos[i - 1], puntos[i]);
        }
        desde = i;
    }

    if (!m_destino.isEmpty() && !m_dron.isEmpty()) {
        QPen guia(color("ruta"), 3, Qt::SolidLine, Qt::FlatCap);
        guia.setDashPattern({4, 3});
        p->setPen(guia);
        p->drawPolyline(linea({m_dron, m_destino}));
    }
}
