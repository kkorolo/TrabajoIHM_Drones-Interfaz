#include "BaseDatos.h"

#include <QSqlError>
#include <QSqlQuery>
#include <QSqlRecord>
#include <QUuid>

BaseDatos::BaseDatos(QObject *parent)
    : QObject(parent), m_conexion(QUuid::createUuid().toString())
{
}

BaseDatos::~BaseDatos()
{
    m_db.close();
    m_db = QSqlDatabase();                       // hay que soltarla antes de quitar la conexión
    QSqlDatabase::removeDatabase(m_conexion);
}

bool BaseDatos::abrir(const QString &archivo)
{
    m_db = QSqlDatabase::addDatabase("QSQLITE", m_conexion);
    m_db.setDatabaseName(archivo);
    if (!m_db.open()) {
        m_error = "No se puede abrir la base de datos: " + m_db.lastError().text();
        return false;
    }
    // WAL y FULL: si el programa se cierra de golpe, lo ya guardado no se pierde ni se estropea (E1).
    if (!ejecutar("PRAGMA foreign_keys = ON") || !ejecutar("PRAGMA journal_mode = WAL")
        || !ejecutar("PRAGMA synchronous = FULL"))
        return false;

    const int version = valor("PRAGMA user_version").toInt();
    if (version > VERSION) {
        m_error = "La base de datos es de una versión más nueva del programa";
        return false;
    }
    if (version < 1) {
        if (!empezar())
            return false;
        if (!terminar(crearVersion1() && ejecutar("PRAGMA user_version = 1")))
            return false;
    }
    return true;
}

bool BaseDatos::ejecutar(const QString &sql, const QVariantList &valores)
{
    QSqlQuery consulta(m_db);
    bool bien = consulta.prepare(sql);
    for (const QVariant &v : valores)
        consulta.addBindValue(v);
    bien = bien && consulta.exec();
    if (!bien) {
        m_error = consulta.lastError().text();
        qWarning("SQL: %s · %s", qPrintable(m_error), qPrintable(sql.simplified().left(120)));
        return false;
    }
    m_ultimoId = consulta.lastInsertId().toInt();
    return true;
}

QList<QVariantMap> BaseDatos::filas(const QString &sql, const QVariantList &valores)
{
    QList<QVariantMap> resultado;
    QSqlQuery consulta(m_db);
    bool bien = consulta.prepare(sql);
    for (const QVariant &v : valores)
        consulta.addBindValue(v);
    bien = bien && consulta.exec();
    if (!bien) {
        m_error = consulta.lastError().text();
        qWarning("SQL: %s · %s", qPrintable(m_error), qPrintable(sql.simplified().left(120)));
        return resultado;
    }
    while (consulta.next()) {
        const QSqlRecord registro = consulta.record();
        QVariantMap fila;
        for (int i = 0; i < registro.count(); ++i)
            fila.insert(registro.fieldName(i), registro.value(i));
        resultado.append(fila);
    }
    return resultado;
}

QVariant BaseDatos::valor(const QString &sql, const QVariantList &valores)
{
    const auto resultado = filas(sql, valores);
    return resultado.isEmpty() || resultado.first().isEmpty() ? QVariant() : resultado.first().first();
}

bool BaseDatos::empezar()
{
    if (m_db.transaction())
        return true;
    m_error = m_db.lastError().text();
    return false;
}

bool BaseDatos::terminar(bool bien)
{
    if (bien && m_db.commit())
        return true;
    if (bien)
        m_error = m_db.lastError().text();
    m_db.rollback();
    return false;
}

bool BaseDatos::crearVersion1()
{
    // Las horas son texto ISO en UTC. Los CHECK impiden guardar un estado que no existe.
    const QStringList tablas = {
        "CREATE TABLE usuarios (id INTEGER PRIMARY KEY, usuario TEXT NOT NULL UNIQUE COLLATE NOCASE,"
        " nombre TEXT NOT NULL, rol TEXT NOT NULL CHECK (rol IN ('piloto','inspector')),"
        " sal BLOB NOT NULL, hash BLOB NOT NULL, iteraciones INTEGER NOT NULL)",

        "CREATE TABLE drones (id INTEGER PRIMARY KEY, identificador TEXT NOT NULL UNIQUE,"
        " autonomia_min REAL NOT NULL, velocidad REAL NOT NULL,"
        " latitud REAL NOT NULL, longitud REAL NOT NULL)",

        // La geovalla, los puntos de emergencia y la imagen del mapa van con la ruta:
        // al reutilizarla se cargan juntos (F04-L).
        "CREATE TABLE rutas (id INTEGER PRIMARY KEY, nombre TEXT NOT NULL,"
        " plantilla INTEGER NOT NULL DEFAULT 0, mapa_imagen TEXT NOT NULL DEFAULT '',"
        " mapa_norte REAL, mapa_sur REAL, mapa_este REAL, mapa_oeste REAL,"
        " casa_latitud REAL, casa_longitud REAL)",

        "CREATE TABLE waypoints (ruta_id INTEGER NOT NULL REFERENCES rutas(id) ON DELETE CASCADE,"
        " orden INTEGER NOT NULL, latitud REAL NOT NULL, longitud REAL NOT NULL, altitud REAL NOT NULL,"
        " PRIMARY KEY (ruta_id, orden))",

        // Una fila por vértice de la zona permitida.
        "CREATE TABLE geovallas (ruta_id INTEGER NOT NULL REFERENCES rutas(id) ON DELETE CASCADE,"
        " orden INTEGER NOT NULL, latitud REAL NOT NULL, longitud REAL NOT NULL,"
        " PRIMARY KEY (ruta_id, orden))",

        "CREATE TABLE puntos_emergencia (ruta_id INTEGER NOT NULL REFERENCES rutas(id) ON DELETE CASCADE,"
        " nombre TEXT NOT NULL, latitud REAL NOT NULL, longitud REAL NOT NULL,"
        " PRIMARY KEY (ruta_id, nombre))",

        // Sectores para elegir en «Nueva inspección». [Por confirmar] No hay pantalla para añadir uno.
        "CREATE TABLE sectores (nombre TEXT PRIMARY KEY)",

        "CREATE TABLE inspecciones (id INTEGER PRIMARY KEY, nombre TEXT NOT NULL,"
        " estado TEXT NOT NULL CHECK (estado IN ('Pendiente','En curso','Completada')),"
        " fecha TEXT NOT NULL, sector TEXT NOT NULL, elementos TEXT NOT NULL,"
        " ruta_id INTEGER NOT NULL REFERENCES rutas(id), creada_por INTEGER NOT NULL REFERENCES usuarios(id))",

        // inspeccion_id vacío: misión planificada por un piloto, sin inspección.
        "CREATE TABLE misiones (id INTEGER PRIMARY KEY, nombre TEXT NOT NULL,"
        " estado TEXT NOT NULL CHECK (estado IN ('Planificada','En curso','Interrumpida','Completada')),"
        " fecha TEXT NOT NULL, dron_id INTEGER NOT NULL REFERENCES drones(id),"
        " ruta_id INTEGER NOT NULL REFERENCES rutas(id),"
        " inspeccion_id INTEGER UNIQUE REFERENCES inspecciones(id),"
        " creada_por INTEGER NOT NULL REFERENCES usuarios(id))",

        "CREATE TABLE accesos (id INTEGER PRIMARY KEY, mision_id INTEGER NOT NULL REFERENCES misiones(id),"
        " usuario_id INTEGER NOT NULL REFERENCES usuarios(id), rol TEXT NOT NULL,"
        " concedido_por INTEGER NOT NULL REFERENCES usuarios(id), concedido_en TEXT NOT NULL,"
        " caduca_en TEXT NOT NULL,"
        " estado TEXT NOT NULL CHECK (estado IN ('activo','caducado','sustituido')))",

        "CREATE TABLE vuelos (id INTEGER PRIMARY KEY, mision_id INTEGER NOT NULL REFERENCES misiones(id),"
        " dron_id INTEGER NOT NULL REFERENCES drones(id), piloto_id INTEGER NOT NULL REFERENCES usuarios(id),"
        " ruta_id INTEGER NOT NULL REFERENCES rutas(id), inicio TEXT NOT NULL, fin TEXT,"
        " estado TEXT NOT NULL CHECK (estado IN ('En curso','Interrumpido','Completado')))",

        // Una muestra por segundo. La trayectoria volada sale de aquí.
        "CREATE TABLE telemetria (vuelo_id INTEGER NOT NULL REFERENCES vuelos(id), hora TEXT NOT NULL,"
        " latitud REAL, longitud REAL, altitud REAL, velocidad REAL, rumbo REAL, tension REAL,"
        " bateria REAL, enlace REAL, satelites INTEGER, waypoint INTEGER, modo TEXT)",

        "CREATE TABLE alarmas (id INTEGER PRIMARY KEY, vuelo_id INTEGER NOT NULL REFERENCES vuelos(id),"
        " codigo TEXT NOT NULL, prioridad TEXT NOT NULL, mensaje TEXT NOT NULL, hora TEXT NOT NULL,"
        " latitud REAL, longitud REAL, reconocida_en TEXT, reconocida_por TEXT, resuelta_en TEXT)",

        "CREATE TABLE eventos (id INTEGER PRIMARY KEY, hora TEXT NOT NULL, tipo TEXT NOT NULL,"
        " severidad TEXT NOT NULL, usuario TEXT NOT NULL, accion TEXT NOT NULL, resultado TEXT NOT NULL,"
        " mision_id INTEGER, latitud REAL, longitud REAL)",

        "CREATE TABLE hallazgos (id INTEGER PRIMARY KEY,"
        " inspeccion_id INTEGER NOT NULL REFERENCES inspecciones(id), numero INTEGER NOT NULL,"
        " elemento TEXT NOT NULL, descripcion TEXT NOT NULL,"
        " prioridad TEXT NOT NULL CHECK (prioridad IN ('Alta','Media','Baja')),"
        " comentario TEXT NOT NULL DEFAULT '', latitud REAL NOT NULL, longitud REAL NOT NULL,"
        " hora TEXT NOT NULL, orden INTEGER NOT NULL, UNIQUE (inspeccion_id, numero))",

        "CREATE TABLE fotos (id INTEGER PRIMARY KEY,"
        " hallazgo_id INTEGER NOT NULL REFERENCES hallazgos(id) ON DELETE CASCADE,"
        " archivo TEXT NOT NULL, original TEXT NOT NULL, importada_en TEXT NOT NULL,"
        " ejemplo INTEGER NOT NULL DEFAULT 0, anterior INTEGER NOT NULL DEFAULT 0)",

        "CREATE TABLE informes (id INTEGER PRIMARY KEY,"
        " inspeccion_id INTEGER NOT NULL REFERENCES inspecciones(id), firmado_por TEXT NOT NULL,"
        " firmado_en TEXT NOT NULL, exportado_en TEXT NOT NULL, pdf TEXT NOT NULL, json TEXT NOT NULL)",

        "CREATE TABLE mapas_offline (id INTEGER PRIMARY KEY, nombre TEXT NOT NULL, norte REAL NOT NULL,"
        " sur REAL NOT NULL, este REAL NOT NULL, oeste REAL NOT NULL, zoom INTEGER NOT NULL,"
        " fecha TEXT NOT NULL)",

        // Fotos que hace el dron en vuelo. La inspectora las etiqueta y pasan a ser hallazgos (F13-F).
        "CREATE TABLE fotos_vuelo (id INTEGER PRIMARY KEY, vuelo_id INTEGER NOT NULL REFERENCES vuelos(id),"
        " archivo TEXT NOT NULL, rotulo TEXT NOT NULL, latitud REAL NOT NULL, longitud REAL NOT NULL,"
        " hora TEXT NOT NULL, vista INTEGER NOT NULL DEFAULT 0)",

        // Lo que se ve ahora en «Vuelo». Una fila. La lee la ventana de la inspectora (F13).
        "CREATE TABLE directo (id INTEGER PRIMARY KEY CHECK (id = 1), vuelo_id INTEGER NOT NULL,"
        " inspeccion_id INTEGER, hora TEXT NOT NULL, datos TEXT NOT NULL)",

        "CREATE INDEX eventos_hora ON eventos(hora)",
        "CREATE INDEX telemetria_vuelo ON telemetria(vuelo_id)",
        "CREATE INDEX accesos_mision ON accesos(mision_id, usuario_id)",

        // El registro no se puede modificar (E3, P14). Lo impide la propia base, no solo la interfaz.
        "CREATE TRIGGER eventos_sin_cambios BEFORE UPDATE ON eventos"
        " BEGIN SELECT RAISE(ABORT, 'El registro no se puede modificar'); END",
        "CREATE TRIGGER eventos_sin_borrar BEFORE DELETE ON eventos"
        " BEGIN SELECT RAISE(ABORT, 'El registro no se puede borrar'); END",
    };
    for (const QString &sql : tablas) {
        if (!ejecutar(sql))
            return false;
    }
    return true;
}
