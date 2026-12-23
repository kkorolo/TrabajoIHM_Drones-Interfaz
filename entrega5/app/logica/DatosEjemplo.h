// DatosEjemplo.h · lo que hay en la base la primera vez: un registro por lista (D6),
// los dos usuarios de prueba y los 12 hallazgos de «Línea MT tramo 3» con sus fotos de ejemplo.
#ifndef DATOSEJEMPLO_H
#define DATOSEJEMPLO_H

#include <QString>

class BaseDatos;

namespace DatosEjemplo {
bool crear(BaseDatos &db, const QString &carpetaFotos, int iteracionesContrasena);   // no hace nada si ya hay usuarios
}

#endif
