#include "Imagenes.h"

#include "Geo.h"
#include "Umbrales.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QImageReader>
#include <QUuid>

namespace {

// Lector mínimo de los datos EXIF de un JPG. Qt no los da en su interfaz pública.
// Los datos son tablas («IFD») de entradas de 12 bytes: etiqueta (2), tipo (2), cantidad (4), valor o posición (4).
class Exif
{
public:
    explicit Exif(const QByteArray &tiff) : m(tiff) { m_grande = m.startsWith("MM"); }

    // Todas las lecturas miran antes si caben: un archivo estropeado no puede leer fuera del bloque.
    quint32 numero(qint64 pos, int bytes) const
    {
        if (pos < 0 || pos + bytes > m.size())
            return 0;
        quint32 v = 0;
        for (int i = 0; i < bytes; ++i)
            v = (v << 8) | quint8(m[pos + (m_grande ? i : bytes - 1 - i)]);
        return v;
    }

    // Posición de la entrada con esa etiqueta, o -1.
    qint64 buscar(quint32 tabla, quint32 etiqueta) const
    {
        if (tabla == 0)
            return -1;
        const quint32 cantidad = numero(tabla, 2);
        for (quint32 i = 0; i < cantidad; ++i) {
            const qint64 entrada = qint64(tabla) + 2 + 12 * i;
            if (entrada + 12 > m.size())
                return -1;
            if (numero(entrada, 2) == etiqueta)
                return entrada;
        }
        return -1;
    }

    quint32 subtabla(quint32 tabla, quint32 etiqueta) const
    {
        const qint64 e = buscar(tabla, etiqueta);
        return e < 0 ? 0 : numero(e + 8, 4);
    }

    // Grados, minutos y segundos: tres fracciones de 4 + 4 bytes.
    bool grados(quint32 tabla, quint32 etiqueta, double &resultado) const
    {
        const qint64 e = buscar(tabla, etiqueta);
        if (e < 0 || numero(e + 2, 2) != 5 || numero(e + 4, 4) != 3)
            return false;
        const qint64 datos = numero(e + 8, 4);
        if (datos + 24 > m.size())
            return false;
        double suma = 0, divisor = 1;
        for (int i = 0; i < 3; ++i, divisor *= 60) {
            const quint32 abajo = numero(datos + i * 8 + 4, 4);
            if (abajo == 0)
                return false;
            suma += double(numero(datos + i * 8, 4)) / abajo / divisor;
        }
        resultado = suma;
        return true;
    }

    char letra(quint32 tabla, quint32 etiqueta) const
    {
        const qint64 e = buscar(tabla, etiqueta);
        return e < 0 ? 0 : m[e + 8];
    }

    QString texto(quint32 tabla, quint32 etiqueta, int largo) const
    {
        const qint64 e = buscar(tabla, etiqueta);
        return e < 0 ? QString() : QString::fromLatin1(m.mid(numero(e + 8, 4), largo));
    }

    quint32 primeraTabla() const { return numero(4, 4); }

private:
    QByteArray m;
    bool m_grande = false;
};

// Los datos EXIF van en un bloque del principio del JPG, el APP1 (marca FF E1).
QByteArray bloqueExif(const QString &archivo)
{
    QFile f(archivo);
    if (!f.open(QIODevice::ReadOnly) || f.read(2) != QByteArray("\xFF\xD8", 2))
        return QByteArray();
    while (!f.atEnd()) {
        const QByteArray cabecera = f.read(4);
        if (cabecera.size() < 4 || quint8(cabecera[0]) != 0xFF || quint8(cabecera[1]) == 0xDA)
            break;
        const int largo = (quint8(cabecera[2]) << 8 | quint8(cabecera[3])) - 2;
        if (largo < 0)
            break;
        const QByteArray bloque = f.read(largo);
        if (quint8(cabecera[1]) == 0xE1 && bloque.startsWith(QByteArray("Exif\0\0", 6)))
            return bloque.mid(6);
    }
    return QByteArray();
}

} // namespace

namespace Imagenes {

QString importar(const QString &origen, const QString &carpeta, QString &error)
{
    const QFileInfo info(origen);
    if (!info.isFile() || !info.isReadable()) {
        error = "No se puede abrir ese archivo.";
        return QString();
    }
    if (info.size() > Umbrales::BYTES_MAXIMOS_FOTO) {
        error = "La foto ocupa demasiado.";
        return QString();
    }
    // Se mira el contenido, no la extensión, y se abre de verdad: un texto llamado foto.jpg no pasa.
    QImageReader lector(origen);
    lector.setDecideFormatFromContent(true);
    const QByteArray formato = lector.format();
    if ((formato != "jpeg" && formato != "png") || lector.read().isNull()) {
        error = "Ese archivo no es una foto. Elija un JPG o un PNG.";
        return QString();
    }
    const QString nombre = QUuid::createUuid().toString(QUuid::WithoutBraces) + (formato == "png" ? ".png" : ".jpg");
    if (!QDir().mkpath(carpeta) || !QFile::copy(origen, carpeta + "/" + nombre)) {
        error = "No se ha podido copiar la foto.";
        return QString();
    }
    return nombre;
}

DatosCamara leerCamara(const QString &archivo)
{
    DatosCamara datos;
    const QByteArray bloque = bloqueExif(archivo);
    if (bloque.size() < 8)
        return datos;
    const Exif exif(bloque);
    const quint32 gps = exif.subtabla(exif.primeraTabla(), 0x8825);      // tabla con los datos del GPS
    double lat = 0, lon = 0;
    if (exif.grados(gps, 2, lat) && exif.grados(gps, 4, lon)) {
        datos.latitud = exif.letra(gps, 1) == 'S' ? -lat : lat;
        datos.longitud = exif.letra(gps, 3) == 'W' ? -lon : lon;
        datos.hayPosicion = Geo::valido(datos.latitud, datos.longitud);
    }
    const quint32 detalles = exif.subtabla(exif.primeraTabla(), 0x8769); // tabla con los datos de la toma
    datos.hora = QDateTime::fromString(exif.texto(detalles, 0x9003, 19), "yyyy:MM:dd HH:mm:ss");
    return datos;
}

} // namespace Imagenes
