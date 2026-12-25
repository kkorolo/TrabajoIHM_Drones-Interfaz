#include "Planificador.h"

#include "Formato.h"
#include "Imagenes.h"

#include <QDir>
#include <algorithm>

// Altitud de un waypoint nuevo si no hay ninguno antes. [EJEMPLO]
static constexpr double ALTITUD_INICIAL = 60;

Planificador::Planificador(BaseDatos &db, Sesion &sesion, Registro &registro, Misiones &misiones,
                           const QString &carpetaMapas, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_misiones(misiones), m_carpetaMapas(carpetaMapas),
      m_waypoints({"numero", "latitud", "longitud", "altitud", "posicion"}),
      m_puntos({"nombre", "latitud", "longitud", "aRuta"}),
      m_plantillas({"id", "nombre", "detalle"})
{
    connect(&m_db, &BaseDatos::cambio, this, &Planificador::recargarPlantillas);
    connect(&m_sesion, &Sesion::entrada, this, [this] {
        empezar(DatosRuta(), 0, 0);
        m_abierto = false;
        recargarPlantillas();
    });
}

void Planificador::empezar(const DatosRuta &ruta, int misionId, int dronId)
{
    m_ruta = ruta;
    m_antes = ruta;
    m_misionId = misionId;
    m_dron = Bateria::leerDron(m_db, dronId);
    m_origen = "dibujar";
    m_archivo.clear();
    m_cargada.clear();
    m_imagenNombre.clear();
    m_nota.clear();
    m_abierto = true;
    ++m_clave;
    borrarError();
    actualizar();
}

bool Planificador::abrirMision(int misionId)
{
    if (!permitido(Permiso::Pilotar))
        return false;
    const QString motivo = m_misiones.motivoNoAbrir(misionId);
    if (!motivo.isEmpty())
        return fallo("No se puede abrir la misión: " + motivo + ".");
    const auto m = m_db.filas("SELECT m.ruta_id, m.dron_id, m.inspeccion_id, u.nombre FROM misiones m"
                              " JOIN usuarios u ON u.id = m.creada_por WHERE m.id = ?", {misionId}).first();
    empezar(Rutas::leer(m_db, m["ruta_id"].toInt()), misionId, m["dron_id"].toInt());
    if (!m["inspeccion_id"].isNull()) {
        m_nota = "Ruta creada por " + m["nombre"].toString() + " · Inspectora";
        emit cambiado();
    } else if (m_notas.contains(misionId)) {
        m_nota = m_notas.value(misionId);
        emit cambiado();
    }
    return true;
}

// Los dos roles dibujan rutas (E3): el piloto para su misión y la inspectora para su inspección.
bool Planificador::nuevaRuta()
{
    if (!m_sesion.puede(Permiso::Pilotar) && !permitido(Permiso::GestionarInspecciones))
        return false;
    // La casa es la base del dron. [Por confirmar] La especificación no dice de dónde sale.
    const auto dron = m_db.filas("SELECT id, latitud, longitud FROM drones ORDER BY id LIMIT 1");
    if (dron.isEmpty())
        return fallo("Falta: dron", "dron");
    DatosRuta r;
    r.ponerCasa({dron.first()["latitud"].toDouble(), dron.first()["longitud"].toDouble()});
    empezar(r, 0, dron.first()["id"].toInt());
    return true;
}

bool Planificador::abrirInspeccion(int inspeccionId)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    const auto filas = m_db.filas("SELECT i.estado, m.ruta_id, m.dron_id FROM inspecciones i"
                                  " JOIN misiones m ON m.inspeccion_id = i.id WHERE i.id = ?", {inspeccionId});
    if (filas.isEmpty() || filas.first()["estado"] != "Pendiente")
        return fallo("Solo se puede cambiar una inspección pendiente.");
    empezar(Rutas::leer(m_db, filas.first()["ruta_id"].toInt()), 0, filas.first()["dron_id"].toInt());
    return true;
}

// Se mira en cada cambio: el acceso puede caducar mientras se dibuja.
bool Planificador::puedeCambiar()
{
    if (!m_abierto)
        return fallo("No hay ninguna ruta abierta.");
    if (m_misionId == 0)
        return m_sesion.puede(Permiso::Pilotar) || permitido(Permiso::GestionarInspecciones);
    if (!permitido(Permiso::Pilotar))
        return false;
    const QString motivo = m_misiones.motivoNoAbrir(m_misionId);
    if (!motivo.isEmpty())
        return fallo("No se puede abrir la misión: " + motivo + ".");
    if (m_db.valor("SELECT estado FROM misiones WHERE id = ?", {m_misionId}) == "En curso")
        return fallo("La misión está en curso.");
    return true;
}

bool Planificador::aplicar(const DatosRuta &nueva)
{
    DatosRuta r = nueva;
    if (m_misionId > 0 && !Rutas::guardar(m_db, r))
        return fallo("No se ha podido guardar la ruta.");
    m_ruta = r;
    actualizar();
    return true;
}

void Planificador::actualizar()
{
    QList<QVariantMap> filas;
    for (int i = 0; i < m_ruta.waypoints.size(); ++i) {
        const Punto &p = m_ruta.waypoints[i];
        filas.append({{"numero", i + 1}, {"latitud", p.lat}, {"longitud", p.lon}, {"altitud", p.alt},
                      {"posicion", Formato::posicion(p.lat, p.lon)}});
    }
    m_waypoints.poner(filas);
    filas.clear();
    for (const PuntoEmergencia &e : m_ruta.emergencias) {
        filas.append({{"nombre", e.nombre}, {"latitud", e.punto.lat}, {"longitud", e.punto.lon},
                      {"aRuta", m_ruta.waypoints.isEmpty()
                                    ? QString("—")
                                    : Formato::distancia(Geo::distanciaARuta(e.punto, m_ruta.camino()))}});
    }
    m_puntos.poner(filas);
    emit cambiado();
}

void Planificador::recargarPlantillas()
{
    QList<QVariantMap> filas;
    if (m_sesion.usuarioId() > 0) {
        for (const auto &f : m_db.filas("SELECT id FROM rutas WHERE plantilla = 1 ORDER BY nombre")) {
            const DatosRuta r = Rutas::leer(m_db, f["id"].toInt());
            filas.append({{"id", r.id}, {"nombre", r.nombre},
                          {"detalle", resumenDe(r)}});
        }
    }
    m_plantillas.poner(filas);
}

// ── Waypoints ─────────────────────────────────────────────

bool Planificador::ponerWaypoint(double latitud, double longitud)
{
    if (!puedeCambiar())
        return false;
    if (!Geo::valido(latitud, longitud))
        return fallo("Esa posición no existe.");
    DatosRuta r = m_ruta;
    r.waypoints.append({latitud, longitud, r.waypoints.isEmpty() ? ALTITUD_INICIAL : r.waypoints.last().alt});
    return aplicar(r);
}

bool Planificador::moverWaypoint(int numero, double latitud, double longitud)
{
    if (!puedeCambiar())
        return false;
    if (numero < 1 || numero > m_ruta.waypoints.size() || !Geo::valido(latitud, longitud))
        return fallo("Esa posición no existe.");
    DatosRuta r = m_ruta;
    r.waypoints[numero - 1].lat = latitud;
    r.waypoints[numero - 1].lon = longitud;
    return aplicar(r);
}

bool Planificador::cambiarAltitud(int numero, const QString &metros)
{
    if (!puedeCambiar())
        return false;
    bool esNumero = false;
    const double valor = QString(metros).replace(',', '.').toDouble(&esNumero);
    if (!esNumero || !qIsFinite(valor) || valor <= 0)
        return fallo("Escriba la altitud en metros.", "altitud");
    if (numero < 1 || numero > m_ruta.waypoints.size())
        return fallo("Ese waypoint no existe.");
    DatosRuta r = m_ruta;
    r.waypoints[numero - 1].alt = valor;
    return aplicar(r);
}

bool Planificador::borrarWaypoint(int numero)
{
    if (!puedeCambiar())
        return false;
    if (numero < 1 || numero > m_ruta.waypoints.size())
        return fallo("Ese waypoint no existe.");
    DatosRuta r = m_ruta;
    r.waypoints.removeAt(numero - 1);
    return aplicar(r);
}

// ── Geovalla y puntos de emergencia ───────────────────────

bool Planificador::ponerVertice(double latitud, double longitud)
{
    if (!puedeCambiar())
        return false;
    if (!Geo::valido(latitud, longitud))
        return fallo("Esa posición no existe.");
    DatosRuta r = m_ruta;
    const Punto nuevo{latitud, longitud};
    // Con tres vértices ya hay un recinto. Los siguientes entran por el lado más cercano: así los lados no se cruzan.
    int donde = r.geovalla.size();
    double cerca = -1;
    for (int i = 0; r.geovalla.size() >= 3 && i < r.geovalla.size(); ++i) {
        const double metros = Geo::distanciaARuta(nuevo, {r.geovalla[i], r.geovalla[(i + 1) % r.geovalla.size()]});
        if (cerca < 0 || metros < cerca) {
            cerca = metros;
            donde = i + 1;
        }
    }
    r.geovalla.insert(donde, nuevo);
    return aplicar(r);
}

bool Planificador::moverVertice(int numero, double latitud, double longitud)
{
    if (!puedeCambiar())
        return false;
    if (numero < 1 || numero > m_ruta.geovalla.size() || !Geo::valido(latitud, longitud))
        return fallo("Esa posición no existe.");
    DatosRuta r = m_ruta;
    r.geovalla[numero - 1] = {latitud, longitud};
    return aplicar(r);
}

bool Planificador::borrarGeovalla()
{
    if (!puedeCambiar())
        return false;
    DatosRuta r = m_ruta;
    r.geovalla.clear();
    return aplicar(r);
}

bool Planificador::ponerPuntoEmergencia(double latitud, double longitud)
{
    if (!puedeCambiar())
        return false;
    if (!Geo::valido(latitud, longitud))
        return fallo("Esa posición no existe.");
    DatosRuta r = m_ruta;
    r.emergencias.append({r.nombreLibre(), {latitud, longitud}});
    return aplicar(r);
}

bool Planificador::borrarPuntoEmergencia(const QString &nombre)
{
    if (!puedeCambiar())
        return false;
    DatosRuta r = m_ruta;
    for (int i = 0; i < r.emergencias.size(); ++i) {
        if (r.emergencias[i].nombre == nombre) {
            r.emergencias.removeAt(i);
            return aplicar(r);
        }
    }
    return fallo("Ese punto no existe.");
}

// ── Cargar y guardar ──────────────────────────────────────

bool Planificador::cargarRuta(int rutaId)
{
    if (!puedeCambiar())
        return false;
    DatosRuta r = Rutas::leer(m_db, rutaId);
    if (r.id == 0)
        return fallo("Esa ruta no existe.");
    // Se copia el contenido. La ruta de origen no cambia.
    const QString origen = r.nombre;
    r.id = m_ruta.id;
    r.nombre = m_ruta.nombre;
    r.plantilla = false;
    if (!aplicar(r))
        return false;
    m_origen = "plantilla";
    m_archivo.clear();
    m_imagenNombre.clear();
    m_cargada = origen;
    m_nota = "Ruta cargada: " + origen;
    if (m_misionId > 0)
        m_notas.insert(m_misionId, m_nota);
    ++m_clave;
    borrarError();
    emit cambiado();
    return true;
}

void Planificador::dibujar()
{
    if (!m_abierto || m_misionId > 0 || m_origen == "dibujar")
        return;
    nuevaRuta();
}

void Planificador::descartarEdicion()
{
    m_ruta = m_antes;
    actualizar();
}

bool Planificador::guardarPlantilla(const QString &nombre)
{
    if (!puedeCambiar())
        return false;
    if (nombre.trimmed().isEmpty())
        return fallo("Falta: nombre", "nombre");
    if (m_ruta.waypoints.isEmpty())
        return fallo("Falta: ruta");
    if (m_db.valor("SELECT COUNT(*) FROM rutas WHERE plantilla = 1 AND nombre = ? COLLATE NOCASE",
                   {nombre.trimmed()}).toInt() > 0)
        return fallo("Ya hay una plantilla con ese nombre.", "nombre");
    DatosRuta copia = m_ruta;
    copia.id = 0;
    copia.nombre = nombre.trimmed();
    copia.plantilla = true;
    if (!Rutas::guardar(m_db, copia))
        return fallo("No se ha podido guardar la ruta.");
    m_nota = "Plantilla guardada: " + copia.nombre;
    borrarError();
    emit cambiado();
    m_registro.anotar("Misión", "Información", "Plantilla de ruta guardada: " + copia.nombre);
    return true;
}

bool Planificador::guardar(const QString &nombre)
{
    if (!puedeCambiar())
        return false;
    if (m_ruta.waypoints.isEmpty())
        return fallo("Falta: ruta");
    DatosRuta r = m_ruta;
    if (!nombre.trimmed().isEmpty())
        r.nombre = nombre.trimmed();
    if (!Rutas::guardar(m_db, r))
        return fallo("No se ha podido guardar la ruta.");
    m_ruta = r;
    actualizar();
    m_registro.anotar("Misión", "Información", "Ruta guardada: " + r.nombre);
    return true;
}

bool Planificador::importar(const QUrl &archivo)
{
    if (!puedeCambiar())
        return false;
    DatosRuta r;
    QString motivo;
    if (!Rutas::importar(archivo.toLocalFile(), m_carpetaMapas, r, motivo)) {
        // En una misión nueva se queda elegido «Cargar archivo» y sin ruta, para que se vea qué falta (F03-NFX).
        if (m_misionId == 0 && m_origen != "archivo") {
            nuevaRuta();
            m_origen = "archivo";
            emit cambiado();
        }
        return fallo(motivo, "archivo");
    }
    r.id = m_ruta.id;
    if (r.mapaImagen.isEmpty())          // el archivo no trae imagen: se queda la que hubiera
        r.ponerMapa(m_ruta);
    if (!m_ruta.nombre.isEmpty())
        r.nombre = m_ruta.nombre;
    if (!r.hayBase && m_ruta.hayBase && r.waypoints.isEmpty())
        r.ponerCasa(m_ruta.base);
    if (!aplicar(r))
        return false;
    m_origen = "archivo";
    m_archivo = archivo.fileName();
    m_nota = "Ruta cargada: " + m_archivo;
    if (m_misionId > 0)
        m_notas.insert(m_misionId, m_nota);
    ++m_clave;
    borrarError();
    emit cambiado();
    m_registro.anotar("Misión", "Información", "Misión cargada del archivo " + archivo.fileName());
    return true;
}

int Planificador::crearMision(const QString &nombre, int dronId, const QString &fecha)
{
    if (!permitido(Permiso::Pilotar))
        return 0;
    // Con «Dibujar en el mapa» la ruta se hace después, en «Preparar misión».
    const QString incompleto = m_misiones.falta(nombre, dronId, fecha, m_origen == "dibujar" || hayRuta());
    if (!incompleto.isEmpty()) {
        fallo(incompleto);
        return 0;
    }
    DatosRuta r = m_ruta;
    const int id = m_misiones.crear(nombre, dronId, fecha);
    if (id == 0) {
        fallo(m_misiones.error(), m_misiones.campoError());
        return 0;
    }
    r.id = m_db.valor("SELECT ruta_id FROM misiones WHERE id = ?", {id}).toInt();
    r.nombre = nombre.trimmed();
    r.plantilla = false;
    if (!Rutas::guardar(m_db, r)) {
        fallo("La misión se ha creado, pero su ruta no se ha podido guardar.");
        return 0;
    }
    const QString nota = m_nota;
    m_db.avisar();
    if (nota.startsWith("Ruta cargada: "))
        m_notas.insert(id, nota);
    abrirMision(id);
    m_nota = nota;
    emit cambiado();
    return id;
}

bool Planificador::ponerImagen(const QUrl &archivo)
{
    if (!puedeCambiar())
        return false;
    QString motivo;
    const QString nombre = Imagenes::importar(archivo.toLocalFile(), m_carpetaMapas, motivo);
    if (nombre.isEmpty())
        return fallo("Ese archivo no es una imagen. Elija un JPG o un PNG.", "imagen");
    DatosRuta r = m_ruta;
    r.ponerMapa(DatosRuta());            // sin esquinas: se ajusta a la geovalla
    r.mapaImagen = nombre;
    if (!aplicar(r))
        return false;
    m_imagenNombre = archivo.fileName();
    borrarError();
    emit cambiado();
    return true;
}

bool Planificador::quitarImagen()
{
    if (!puedeCambiar())
        return false;
    DatosRuta r = m_ruta;
    r.ponerMapa(DatosRuta());
    return aplicar(r);
}

bool Planificador::exportar(const QUrl &archivo)
{
    if (!puedeCambiar())
        return false;
    if (m_ruta.waypoints.isEmpty())
        return fallo("Falta: ruta");
    QString motivo;
    if (!Rutas::exportar(archivo.toLocalFile(), m_carpetaMapas, m_ruta, motivo))
        return fallo(motivo, "archivo");
    m_registro.anotar("Misión", "Información", "Misión guardada en el archivo " + archivo.fileName());
    return true;
}

// ── Estimación ────────────────────────────────────────────
// Antes de volar no se conoce el viento. El prevuelo repite el cálculo con el viento real.

QString Planificador::longitud() const
{
    return m_ruta.waypoints.isEmpty() ? QString("—") : Formato::distancia(m_ruta.longitudConVuelta());
}

QString Planificador::duracion() const
{
    return m_ruta.waypoints.isEmpty()
               ? QString("—")
               : Formato::numero(Bateria::minutos(m_ruta.longitudConVuelta(), 0, m_dron), 0) + " min";
}

QString Planificador::consumo() const
{
    return m_ruta.waypoints.isEmpty()
               ? QString("—")
               : Formato::numero(Bateria::consumo(m_ruta.longitudConVuelta(), 0, m_dron), 0) + " %";
}

// ── Textos ────────────────────────────────────────────────

QString Planificador::resumenDe(const DatosRuta &ruta)
{
    return QString("%1 · %2 waypoints").arg(Formato::distancia(ruta.longitudConVuelta())).arg(ruta.waypoints.size());
}

QString Planificador::origenTexto() const
{
    if (m_origen == "archivo")
        return m_archivo.isEmpty() ? QString() : "Archivo: " + m_archivo;
    return m_origen == "plantilla" ? "Ruta: " + m_cargada + " · " + resumen() : QString("La dibuja en el paso siguiente");
}

QString Planificador::contenido() const
{
    if (m_origen != "archivo" || !hayRuta())
        return QString();
    QStringList partes = {QString("%1 waypoints").arg(m_ruta.waypoints.size())};
    if (m_ruta.geovalla.size() >= 3)
        partes << "geovalla";
    QStringList nombres;
    for (const PuntoEmergencia &e : m_ruta.emergencias)
        nombres << e.nombre;
    if (nombres.size() == 1)
        partes << "punto de emergencia " + nombres.first();
    else if (!nombres.isEmpty())
        partes << "puntos de emergencia " + nombres.mid(0, nombres.size() - 1).join(", ") + " y " + nombres.last();
    return partes.join(" · ");
}

// Los tres primeros tramos que salen de la zona y cuántos faltan (D51).
QString Planificador::geovallaTexto() const
{
    if (m_ruta.geovalla.size() < 3)
        return "Sin dibujar";
    if (tramosFuera().isEmpty())
        return "Ruta dentro de la zona";
    const QStringList tramos = tramosFuera().split(", ");
    QString texto = "La ruta sale en el tramo " + tramos.mid(0, 3).join(", ");
    if (tramos.size() > 3)
        texto += " " + QString("y %1 más").arg(tramos.size() - 3).replace(' ', QChar::Nbsp);
    return texto;
}

// Hasta tres puntos se dicen todos. Si hay más, los tres más cercanos a la ruta y cuántos faltan (fallo 84, D51).
QString Planificador::emergenciaTexto() const
{
    struct Cercano { double metros; QString texto; };
    QList<Cercano> puntos;
    for (int i = 0; i < m_ruta.emergencias.size(); ++i) {
        const QVariantMap p = m_puntos.fila(i);
        // Con espacios que no se parten, el nombre y su distancia van siempre en la misma línea.
        puntos.append({m_ruta.waypoints.isEmpty() ? 0 : Geo::distanciaARuta(m_ruta.emergencias[i].punto, m_ruta.camino()),
                       (p["nombre"].toString() + " a " + p["aRuta"].toString()).replace(' ', QChar::Nbsp)});
    }
    const int sobran = puntos.size() - 3;
    if (sobran > 0)
        std::stable_sort(puntos.begin(), puntos.end(), [](const Cercano &a, const Cercano &b) { return a.metros < b.metros; });
    QStringList partes;
    for (const Cercano &p : puntos.mid(0, 3))
        partes << p.texto;
    if (sobran > 0)
        partes.last() += " " + QString("y %1 más").arg(sobran).replace(' ', QChar::Nbsp);
    return partes.isEmpty() ? QString("Falta 1 como mínimo") : partes.join(" · ");
}

QString Planificador::mapaTexto() const
{
    const QString fecha = mapaOffline();
    return fecha.isEmpty() ? QString("La zona no está descargada") : "Descargado · " + fecha;
}

Rectangulo Planificador::contornoRuta() const { return m_ruta.contorno(); }

QString Planificador::nota() const
{
    if (m_nota.isEmpty() && !hayRuta())
        return "Pulse en el mapa para poner el primer waypoint";      // F04
    return m_nota;
}

QString Planificador::falta() const
{
    // A la inspectora solo le hace falta la ruta. Lo demás lo pone el piloto (D50).
    if (m_sesion.rol() == "inspector")
        return faltaRuta();
    return Formato::lista(m_ruta.falta());
}
