#include "Mapas.h"

#include "Formato.h"
#include "MapaVista.h"

#include <QBuffer>
#include <QDir>
#include <QFile>
#include <QImage>
#include <QPainter>
#include <QStorageInfo>
#include <QUuid>
#include <QtMath>

namespace {
constexpr int PIXELES = 256;                 // lado de una tesela
constexpr double BYTES_TESELA = 2500;        // lo que ocupa de media una del terreno de ejemplo
constexpr qint64 TESELAS_MAXIMAS = 6000;     // [EJEMPLO]
constexpr double METROS_GRADO = 111320;

// Reparto en teselas de los mapas web: en el nivel z el mundo mide 2^z teselas de lado.
double columna(double lon, int z) { return (lon + 180) / 360 * (1 << z); }
double fila(double lat, int z)
{
    const double r = qDegreesToRadians(lat);
    return (1 - std::asinh(std::tan(r)) / M_PI) / 2 * (1 << z);
}
Punto centroDe(int z, int x, int y)
{
    return {qRadiansToDegrees(std::atan(std::sinh(M_PI * (1 - 2 * (y + 0.5) / (1 << z))))), (x + 0.5) / (1 << z) * 360 - 180};
}

QString bytes(double b)
{
    if (b < 1e6)
        return Formato::numero(qMax(1.0, b / 1e3), 0) + " kB";
    return b < 1e9 ? Formato::numero(b / 1e6, 1) + " MB" : Formato::numero(b / 1e9, 0) + " GB";
}
}

Mapas::Mapas(BaseDatos &db, Sesion &sesion, Registro &registro, Planificador &planificador, const QString &carpeta,
             QObject *parent)
    : Gestor(db, sesion, registro, parent), m_planificador(planificador), m_carpeta(carpeta)
{
    QDir().mkpath(m_carpeta);        // sin la carpeta no se sabe cuánto espacio libre hay
    connect(&m_reloj, &QTimer::timeout, this, &Mapas::seguir);
}

void Mapas::preparar()
{
    if (m_estado == "descargando")
        return;
    const Rectangulo r = m_planificador.contornoRuta();
    const double alto = qMax((r.norte - r.sur) * 0.03, 0.0002), ancho = qMax((r.este - r.oeste) * 0.03, 0.0002);
    m_zona = {r.norte + alto, r.sur - alto, r.este + ancho, r.oeste - ancho};
    m_estado = "elegir";
    borrarError();
    emit cambiado();
}

void Mapas::ponerZona(double norte, double sur, double este, double oeste)
{
    if (m_estado != "elegir")
        return;
    m_zona = {qMax(norte, sur), qMin(norte, sur), qMax(este, oeste), qMin(este, oeste)};
    emit cambiado();
}

void Mapas::ponerNivel(int posicion)
{
    if (m_estado != "elegir")
        return;
    m_zoom = qBound(ZOOM_PRIMERO, ZOOM_PRIMERO + posicion, ZOOM_ULTIMO);
    emit cambiado();
}

// ── Textos ────────────────────────────────────────────────

QVariantMap Mapas::zona() const
{
    return {{"norte", m_zona.norte}, {"sur", m_zona.sur}, {"este", m_zona.este}, {"oeste", m_zona.oeste}};
}

QStringList Mapas::niveles() const
{
    QStringList lista;
    for (int z = ZOOM_PRIMERO; z <= ZOOM_ULTIMO; ++z)
        lista << QString("Hasta %1").arg(z);
    return lista;
}

QString Mapas::tamano() const
{
    const double alto = (m_zona.norte - m_zona.sur) * METROS_GRADO;
    const double ancho = (m_zona.este - m_zona.oeste) * METROS_GRADO * qCos(qDegreesToRadians(m_zona.norte));
    return Formato::numero(ancho / 1000, 1) + " × " + Formato::numero(alto / 1000, 1) + " km";
}

// Lo que se calcula antes de descargar. No cambia durante la descarga ni al terminar (F05-D, F05-T, fallo 21).
QString Mapas::espacio() const
{
    return bytes(contar() * BYTES_TESELA);
}

QString Mapas::libre() const
{
    return bytes(QStorageInfo(m_carpeta).bytesAvailable());
}

QString Mapas::motivo() const
{
    if (contar() > TESELAS_MAXIMAS)
        return "La zona es demasiado grande para ese nivel de zoom.";
    if (contar() * BYTES_TESELA > QStorageInfo(m_carpeta).bytesAvailable())
        return "No hay espacio libre suficiente.";
    return QString();
}

QString Mapas::aviso() const
{
    const Rectangulo r = m_planificador.contornoRuta();
    if (r.norte > m_zona.norte || r.sur < m_zona.sur || r.este > m_zona.este || r.oeste < m_zona.oeste)
        return "La zona no cubre toda la misión";
    return "Terreno de ejemplo: no usa Internet";
}

QString Mapas::porcentaje() const { return "Descargando… " + Formato::numero(parte() * 100, 0) + " %"; }

QString Mapas::guardado() const
{
    return "Guardado el " + QDate::currentDate().toString("dd-MM-yyyy") + ". Se puede volar sin Internet";
}

// La barra, el porcentaje y este texto salen de la misma parte hecha: dicen lo mismo (fallo 21).
QString Mapas::avance() const
{
    const double total = m_teselas.size() * BYTES_TESELA;
    return bytes(total * parte()) + " de " + bytes(total);
}

// ── Descarga ──────────────────────────────────────────────

qint64 Mapas::contar() const
{
    qint64 total = 0;
    for (int z = ZOOM_BASE; z <= m_zoom; ++z)
        total += qint64(qFloor(columna(m_zona.este, z)) - qFloor(columna(m_zona.oeste, z)) + 1)
                 * (qFloor(fila(m_zona.sur, z)) - qFloor(fila(m_zona.norte, z)) + 1);
    return total;
}

QList<Mapas::Tesela> Mapas::listar() const
{
    QList<Tesela> lista;
    for (int z = ZOOM_BASE; z <= m_zoom; ++z) {
        for (int x = qFloor(columna(m_zona.oeste, z)); x <= qFloor(columna(m_zona.este, z)); ++x) {
            for (int y = qFloor(fila(m_zona.norte, z)); y <= qFloor(fila(m_zona.sur, z)); ++y)
                lista.append({z, x, y});
        }
    }
    return lista;
}

bool Mapas::descargar(const QVariantList &tonos)
{
    if (!permitido(Permiso::Pilotar) || m_estado != "elegir")
        return false;
    if (!motivo().isEmpty())
        return fallo(motivo());
    m_destino = m_carpeta + "/" + QUuid::createUuid().toString(QUuid::WithoutBraces);
    if (!QDir().mkpath(m_destino))
        return fallo("No se ha podido guardar el mapa.");
    m_tonos = tonos;
    m_teselas = listar();
    m_hechas = 0;
    m_estado = "descargando";
    borrarError();
    // Unas pocas teselas cada vez: así la pantalla no se queda parada.
    m_reloj.start(20);
    emit cambiado();
    return true;
}

bool Mapas::guardarTesela(const Tesela &t)
{
    QImage imagen(PIXELES, PIXELES, QImage::Format_RGB32);
    QPainter p(&imagen);
    p.setRenderHint(QPainter::Antialiasing);
    const Punto centro = centroDe(t.z, t.x, t.y);
    const double metros = 360.0 / (1 << t.z) / PIXELES * METROS_GRADO * qCos(qDegreesToRadians(centro.lat));
    MapaVista::pintarTerreno(p, imagen.rect(), centro, metros, m_tonos);
    p.end();
    QByteArray datos;
    QBuffer memoria(&datos);
    if (!imagen.save(&memoria, "PNG"))
        return false;
    QFile archivo(QString("%1/%2_%3_%4.png").arg(m_destino).arg(t.z).arg(t.x).arg(t.y));
    if (!archivo.open(QIODevice::WriteOnly) || archivo.write(datos) != datos.size())
        return false;
    return true;
}

void Mapas::seguir()
{
    for (int i = 0; i < 4 && m_hechas < m_teselas.size(); ++i, ++m_hechas) {
        if (!guardarTesela(m_teselas[m_hechas])) {
            cancelar();
            fallo("No se ha podido guardar el mapa.");
            return;
        }
    }
    if (m_hechas == m_teselas.size()) {
        m_reloj.stop();
        const bool bien = m_db.ejecutar(
            "INSERT INTO mapas_offline (nombre, norte, sur, este, oeste, zoom, fecha) VALUES (?,?,?,?,?,?,?)",
            {m_planificador.nombre(), m_zona.norte, m_zona.sur, m_zona.este, m_zona.oeste, m_zoom,
             QDate::currentDate().toString(Qt::ISODate)});
        if (!bien) {
            cancelar();
            fallo("No se ha podido guardar el mapa.");
            return;
        }
        m_estado = "terminada";
        m_registro.anotar("Misión", "Información", "Mapa offline descargado: " + m_planificador.nombre(), tamano());
        m_planificador.avisar();
    }
    emit cambiado();
}

void Mapas::borrarCarpeta()
{
    // Solo la carpeta de esta descarga, que la ha creado esta clase.
    if (!m_destino.isEmpty() && m_destino.startsWith(m_carpeta + "/"))
        QDir(m_destino).removeRecursively();
    m_destino.clear();
}

void Mapas::cancelar()
{
    if (m_estado != "descargando")
        return;
    m_reloj.stop();
    borrarCarpeta();
    m_teselas.clear();
    m_estado = "elegir";
    emit cambiado();
}
