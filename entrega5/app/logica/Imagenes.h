// Imagenes.h · comprueba y copia las imágenes que elige la persona (fotos y mapas).
// También lee de un JPG la posición y la hora que guarda la cámara (datos EXIF).
#ifndef IMAGENES_H
#define IMAGENES_H

#include <QDateTime>
#include <QString>

namespace Imagenes {

// Copia el archivo a la carpeta con un nombre nuevo. Devuelve ese nombre, o "" y el motivo en error.
QString importar(const QString &origen, const QString &carpeta, QString &error);

struct DatosCamara
{
    bool hayPosicion = false;
    double latitud = 0;
    double longitud = 0;
    QDateTime hora;   // no válida si la foto no la tiene
};
DatosCamara leerCamara(const QString &archivo);

} // namespace Imagenes

#endif
