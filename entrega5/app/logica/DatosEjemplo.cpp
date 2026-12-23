#include "DatosEjemplo.h"

#include "BaseDatos.h"
#include "Formato.h"
#include "Rutas.h"
#include "Sesion.h"

#include <QDir>
#include <QFile>
#include <QFileInfo>

namespace {

// Contraseñas de prueba. Son las únicas del programa y solo están aquí y en el README.
const char *const CONTRASENA_JAVIER = "piloto-2026";
const char *const CONTRASENA_ELENA = "inspectora-2026";

const Punto CASA{39.4600, -0.3450, 60};   // posición de ejemplo

struct Metros { double este, norte; };       // desde la casa

struct HallazgoEjemplo { double este, norte; const char *prioridad; };
// Los mismos puntos que en el mapa de F14. Altas: 2, 4, 7 y 10.
const HallazgoEjemplo HALLAZGOS[] = {
    {41, 49, "Media"}, {161, 167, "Alta"}, {260, 118, "Baja"}, {381, 247, "Alta"},
    {499, 198, "Media"}, {600, 336, "Baja"}, {721, 296, "Alta"}, {818, 436, "Media"},
    {911, 388, "Media"}, {959, 536, "Alta"}, {862, 625, "Baja"}, {731, 665, "Media"},
};

// La ruta de los marcos de F04 y F07: 12 waypoints y unos 2 km.
const Metros RECORRIDO[] = {{70, 94}, {-24, 212}, {-142, 306}, {-212, 423}, {-94, 539}, {94, 587},
                            {282, 529}, {399, 411}, {469, 270}, {376, 142}, {236, 70}, {140, 24}};

DatosRuta rutaNueva(const QString &nombre, const Metros &esquina1, const Metros &esquina2, const Metros &p1, const Metros &p2)
{
    DatosRuta r;
    r.nombre = nombre;
    r.ponerCasa({CASA.lat, CASA.lon});
    for (const Metros &m : {esquina1, Metros{esquina2.este, esquina1.norte}, esquina2, Metros{esquina1.este, esquina2.norte}})
        r.geovalla.append(Geo::desplazar({CASA.lat, CASA.lon}, m.este, m.norte));
    r.emergencias = {{"P1", Geo::desplazar({CASA.lat, CASA.lon}, p1.este, p1.norte)},
                     {"P2", Geo::desplazar({CASA.lat, CASA.lon}, p2.este, p2.norte)}};
    return r;
}

DatosRuta rutaRecorrido(const QString &nombre)
{
    DatosRuta r = rutaNueva(nombre, {-488, -133}, {558, 676}, {-399, 282}, {434, 0});
    for (const Metros &m : RECORRIDO)
        r.waypoints.append(Geo::desplazar(CASA, m.este, m.norte));
    return r;
}

DatosRuta rutaInspeccion(const QString &nombre)
{
    DatosRuta r = rutaNueva(nombre, {-130, -130}, {1090, 800}, {250, 380}, {800, 150});
    for (const HallazgoEjemplo &h : HALLAZGOS)
        r.waypoints.append(Geo::desplazar(CASA, h.este, h.norte));
    return r;
}

// Las fotos van dentro del programa (imagenes.qrc). Se copian a la carpeta de datos, como una foto importada.
bool copiarFoto(const QString &recurso, const QString &carpeta, QString &nombre)
{
    nombre = "ejemplo_" + QFileInfo(recurso).fileName();
    const QString destino = carpeta + "/" + nombre;
    if (QFile::exists(destino))
        return true;
    return QFile::copy(recurso, destino)
           && QFile::setPermissions(destino, QFile::ReadOwner | QFile::WriteOwner);
}

bool ponerFoto(BaseDatos &db, int hallazgo, const QString &recurso, const QString &carpeta, const QString &rotulo,
               bool anterior)
{
    QString nombre;
    return copiarFoto(recurso, carpeta, nombre)
           && db.ejecutar("INSERT INTO fotos (hallazgo_id, archivo, original, importada_en, ejemplo, anterior)"
                          " VALUES (?,?,?,?,1,?)", {hallazgo, nombre, rotulo, Formato::ahora(), anterior});
}

} // namespace

bool DatosEjemplo::crear(BaseDatos &db, const QString &carpetaFotos, int iteraciones)
{
    if (db.valor("SELECT COUNT(*) FROM usuarios").toInt() > 0)
        return true;
    if (!QDir().mkpath(carpetaFotos))
        return false;

    // Rutas::guardar abre su propia transacción, así que las rutas van primero.
    // Los usuarios van al final: si algo falla antes, la próxima vez se intenta de nuevo.
    DatosRuta plantilla = rutaRecorrido("Línea MT tramo 3");
    plantilla.plantilla = true;
    DatosRuta deInspeccion = rutaInspeccion("Línea MT tramo 3");
    DatosRuta deMision = rutaRecorrido("Misión de ejemplo");
    if (!Rutas::guardar(db, plantilla) || !Rutas::guardar(db, deInspeccion) || !Rutas::guardar(db, deMision))
        return false;

    // El vuelo de ejemplo: casa, los 12 puntos y vuelta a casa.
    const QList<Punto> camino = deInspeccion.camino();
    const QDateTime vuelo(QDate(2026, 12, 18), QTime(10, 30));
    const QString inicio = Formato::aBase(vuelo), fin = Formato::aBase(vuelo.addSecs((camino.size() - 1) * 45));
    const QString caduca = Formato::aBase(vuelo.addDays(1));

    if (!db.empezar())
        return false;
    bool bien = Sesion::darDeAlta(db, "javier", "Javier", "piloto", CONTRASENA_JAVIER, iteraciones);
    const int javier = db.ultimoId();
    bien = bien && Sesion::darDeAlta(db, "elena", "Elena", "inspector", CONTRASENA_ELENA, iteraciones);
    const int elena = db.ultimoId();
    for (const char *sector : {"Sector 1", "Tramo 3"})
        bien = bien && db.ejecutar("INSERT INTO sectores VALUES (?)", {sector});

    // Autonomía, velocidad y base de ejemplo.
    bien = bien && db.ejecutar("INSERT INTO drones (identificador, autonomia_min, velocidad, latitud, longitud)"
                               " VALUES ('DRN-01', 22, 15, ?, ?)", {CASA.lat, CASA.lon});
    const int dron = db.ultimoId();

    // Inspección completada, con su misión, su acceso ya caducado y su vuelo.
    bien = bien && db.ejecutar("INSERT INTO inspecciones (nombre, estado, fecha, sector, elementos, ruta_id, creada_por)"
                               " VALUES ('Línea MT tramo 3', 'Completada', '2026-12-18', 'Tramo 3', 'Bloques 1 a 12', ?, ?)",
                               {deInspeccion.id, elena});
    const int inspeccion = db.ultimoId();
    bien = bien && db.ejecutar("INSERT INTO misiones (nombre, estado, fecha, dron_id, ruta_id, inspeccion_id, creada_por)"
                               " VALUES ('Línea MT tramo 3', 'Completada', '2026-12-18', ?, ?, ?, ?)",
                               {dron, deInspeccion.id, inspeccion, elena});
    const int misionInspeccion = db.ultimoId();
    bien = bien && db.ejecutar("INSERT INTO accesos (mision_id, usuario_id, rol, concedido_por, concedido_en, caduca_en, estado)"
                               " VALUES (?, ?, 'piloto', ?, ?, ?, 'caducado')", {misionInspeccion, javier, elena, inicio, caduca});
    bien = bien && db.ejecutar("INSERT INTO vuelos (mision_id, dron_id, piloto_id, ruta_id, inicio, fin, estado)"
                               " VALUES (?, ?, ?, ?, ?, ?, 'Completado')",
                               {misionInspeccion, dron, javier, deInspeccion.id, inicio, fin});
    const int vueloId = db.ultimoId();
    for (int i = 0; i < camino.size(); ++i) {
        // El camino volado no cae justo encima de la ruta prevista: unos metros de diferencia.
        const Punto p = Geo::desplazar(camino[i], i % 2 ? 9 : -9, i % 2 ? -7 : 7);
        const bool enCasa = i == 0 || i + 1 == camino.size();
        const Punto real = enCasa ? camino[i] : p;
        bien = bien && db.ejecutar("INSERT INTO telemetria VALUES (?,?,?,?,?,?,?,?,?,?,?,?,?)",
                                   {vueloId, Formato::aBase(vuelo.addSecs(i * 45)), real.lat, real.lon,
                                    enCasa ? 0.0 : 60.0, enCasa ? 0.0 : 8.4,
                                    i + 1 < camino.size() ? Geo::rumbo(camino[i], camino[i + 1]) : 0.0,
                                    25.2 - i * 0.1, 100 - i * 3, 98, 14, qMin(i, 12), "MANUAL"});
    }
    const Punto alarma = deInspeccion.waypoints[7];
    bien = bien && db.ejecutar("INSERT INTO alarmas (vuelo_id, codigo, prioridad, mensaje, hora, latitud, longitud,"
                               " reconocida_en, reconocida_por, resuelta_en)"
                               " VALUES (?, 'ALM-05', 'Media', 'Viento fuerte', ?, ?, ?, ?, 'Javier', ?)",
                               {vueloId, Formato::aBase(vuelo.addSecs(5 * 60)), alarma.lat, alarma.lon,
                                Formato::aBase(vuelo.addSecs(6 * 60)), Formato::aBase(vuelo.addSecs(8 * 60))});

    const char *const FOTOS[] = {"h1", "h2", "h3", "h5"};
    for (int i = 0; i < 12; ++i) {
        const Punto p = deInspeccion.waypoints[i];
        const bool bloque4 = i == 3;       // el único hallazgo con texto en E2. Lleva un dibujo, no una foto
        bien = bien && db.ejecutar("INSERT INTO hallazgos (inspeccion_id, numero, elemento, descripcion, prioridad,"
                                   " latitud, longitud, hora, orden) VALUES (?,?,?,?,?,?,?,?,?)",
                                   {inspeccion, i + 1,
                                    bloque4 ? QString("Bloque 4 · junta 4-5") : QString("Hallazgo %1 (ejemplo)").arg(i + 1),
                                    bloque4 ? QString("Filtración nueva") : QString("Descripción de ejemplo"),
                                    HALLAZGOS[i].prioridad, p.lat, p.lon, Formato::aBase(vuelo.addSecs((i + 1) * 45)), i + 1});
        const int hallazgo = db.ultimoId();
        const QString foto = QString(":/fotos/") + FOTOS[i % 4];
        if (bloque4) {
            bien = bien && ponerFoto(db, hallazgo, ":/imagenes/bloque4.png", carpetaFotos, "Dibujo de ejemplo", false)
                   && ponerFoto(db, hallazgo, ":/imagenes/bloque4_anterior.png", carpetaFotos, "Dibujo de ejemplo", true);
        } else {
            // El último no tiene foto todavía: se añade con «Añadir foto» (F14c-12).
            bien = bien && (i == 11 || ponerFoto(db, hallazgo, foto + ".jpg", carpetaFotos, "Foto de ejemplo", false))
                   && ponerFoto(db, hallazgo, foto + "b.jpg", carpetaFotos, "Foto de ejemplo", true);
        }
    }

    // Misión del piloto, lista para preparar.
    bien = bien && db.ejecutar("INSERT INTO misiones (nombre, estado, fecha, dron_id, ruta_id, creada_por)"
                               " VALUES ('Misión de ejemplo', 'Planificada', ?, ?, ?, ?)",
                               {QDate::currentDate().toString(Qt::ISODate), dron, deMision.id, javier});
    return db.terminar(bien);
}
