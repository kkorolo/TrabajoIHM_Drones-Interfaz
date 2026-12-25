#include "Misiones.h"

#include "Formato.h"
#include "Rutas.h"

Misiones::Misiones(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent)
    : Gestor(db, sesion, registro, parent),
      m_lista({"id", "nombre", "estado", "fecha", "dron", "accesoHasta", "caducado", "puedeAbrir", "motivo", "aviso",
               "accion", "descripcion", "accesoDe"}),
      m_drones({"id", "identificador"})
{
    connect(&m_db, &BaseDatos::cambio, this, &Misiones::recargar);
    connect(&m_sesion, &Sesion::entrada, this, [this] { filtrar("", 0); });
}

QList<QVariantMap> Misiones::consultar() const
{
    if (!m_sesion.puede(Permiso::Pilotar))
        return {};
    // El último acceso manda. Las completadas ya no se eligen: están en el histórico.
    const auto filas = m_db.filas(
        "SELECT m.id, m.nombre, m.estado, m.fecha, m.dron_id, m.creada_por, d.identificador AS dron,"
        " a.estado AS acceso, a.caduca_en, COALESCE(i.elementos, '') AS descripcion,"
        " COALESCE(u.nombre, '') AS accesoDe"
        " FROM misiones m JOIN drones d ON d.id = m.dron_id"
        " LEFT JOIN inspecciones i ON i.id = m.inspeccion_id"
        " LEFT JOIN accesos a ON a.id = (SELECT MAX(id) FROM accesos WHERE mision_id = m.id AND usuario_id = ?)"
        " LEFT JOIN usuarios u ON u.id = a.concedido_por"
        " WHERE m.estado <> 'Completada' AND (m.creada_por = ? OR a.id IS NOT NULL)"
        " ORDER BY m.fecha, m.id",
        {m_sesion.usuarioId(), m_sesion.usuarioId()});
    const QString ahora = Formato::ahora();
    QList<QVariantMap> resultado;
    for (QVariantMap f : filas) {
        const bool propia = f["creada_por"].toInt() == m_sesion.usuarioId();
        const QString caduca = f["caduca_en"].toString();
        const bool caducado = !propia && (f["acceso"].toString() != "activo" || caduca <= ahora);
        f["fecha"] = Formato::fecha(f["fecha"].toString());
        f["caduca"] = propia ? QString() : Formato::fechaCorta(caduca);
        f["accesoHasta"] = propia ? QString("—") : (caducado ? "Caducó el " : "") + Formato::fechaCorta(caduca);
        f["accion"] = caducado ? QString("Abrir\n(acceso caducado)") : QString("Abrir");
        f["caducado"] = caducado;
        f["puedeAbrir"] = !caducado;
        f["motivo"] = caducado ? QString("acceso caducado") : QString();
        f["aviso"] = caducado ? QString("No se puede abrir: su acceso ha caducado") : QString();
        resultado.append(f);
    }
    return resultado;
}

void Misiones::recargar()
{
    QList<QVariantMap> visibles;
    m_siguiente.clear();
    const QList<QVariantMap> todas = consultar();
    for (const QVariantMap &f : todas) {
        if ((m_filtroEstado.isEmpty() || f["estado"] == m_filtroEstado)
            && (m_filtroDron == 0 || f["dron_id"].toInt() == m_filtroDron))
            visibles.append(f);
        // Para «Inicio»: la primera por fecha a la que le han dado acceso y que no se ha volado (F02-M).
        if (m_siguiente.isEmpty() && f["puedeAbrir"].toBool() && f["estado"] == "Planificada"
            && !f["accesoDe"].toString().isEmpty())
            m_siguiente = f;
    }
    const bool porEstado = !m_filtroEstado.isEmpty();
    m_vacio = Formato::listaVacia(
        visibles.size(), todas.size(), "Todavía no hay misiones",
        "Cree una con «Nueva misión» o espere a que la inspectora le dé acceso.",
        m_filtroEstado == "Planificada" ? "No hay misiones planificadas"
                                        : porEstado ? "No hay misiones en curso" : "No hay misiones de ese dron",
        m_filtroDron > 0 ? "Quite los filtros con «Todas» y «Todos» para ver las demás."
                         : "Quite el filtro con «Todas» para ver las demás.");
    m_lista.poner(visibles);
    m_drones.poner(m_db.filas("SELECT id, identificador FROM drones ORDER BY identificador"));
    emit cambiado();
}

void Misiones::filtrar(const QString &estado, int dronId)
{
    m_filtroEstado = estado;
    m_filtroDron = dronId;
    recargar();
}

QVariantMap Misiones::ficha(int misionId) const
{
    for (const QVariantMap &f : consultar()) {
        if (f["id"].toInt() == misionId)
            return f;
    }
    return {};
}

QString Misiones::motivoNoAbrir(int misionId) const
{
    if (!m_sesion.puede(Permiso::Pilotar))
        return "Su rol no permite hacer esto.";
    const QVariantMap f = ficha(misionId);
    return f.isEmpty() ? QString("sin acceso") : f["motivo"].toString();
}

QString Misiones::falta(const QString &nombre, int dronId, const QString &fecha, bool hayRuta) const
{
    QStringList partes;
    if (nombre.trimmed().isEmpty())
        partes << "nombre";
    if (dronId == 0)
        partes << "dron";
    if (fecha.trimmed().isEmpty())
        partes << "fecha";
    if (!hayRuta)
        partes << "ruta";
    return Formato::lista(partes);
}

QString Misiones::errorNombre(const QString &nombre) const
{
    const bool repetido = m_db.valor("SELECT COUNT(*) FROM misiones WHERE nombre = ? COLLATE NOCASE", {nombre.trimmed()}).toInt() > 0;
    return repetido ? "Ya hay una misión con ese nombre." : QString();
}

QString Misiones::errorFecha(const QString &fecha) const { return Formato::errorFecha(fecha); }

bool Misiones::validar(int id, const QString &nombre, int dronId, const QString &fecha, QDate &dia)
{
    if (!permitido(Permiso::Pilotar))
        return false;
    const QString incompleto = falta(nombre, dronId, fecha);
    if (!incompleto.isEmpty())
        return fallo(incompleto);
    if (m_db.valor("SELECT COUNT(*) FROM misiones WHERE nombre = ? COLLATE NOCASE AND id <> ?",
                   {nombre.trimmed(), id}).toInt() > 0)
        return fallo("Ya hay una misión con ese nombre.", "nombre");
    if (m_db.valor("SELECT COUNT(*) FROM drones WHERE id = ?", {dronId}).toInt() == 0)
        return fallo("Falta: dron", "dron");
    return comprobarFecha(fecha, dia);
}

int Misiones::crear(const QString &nombre, int dronId, const QString &fecha)
{
    QDate dia;
    if (!validar(0, nombre, dronId, fecha, dia))
        return 0;
    // La misión nace con una ruta vacía. Se rellena en «Preparar misión».
    DatosRuta ruta;
    ruta.nombre = nombre.trimmed();
    const auto base = m_db.filas("SELECT latitud, longitud FROM drones WHERE id = ?", {dronId}).first();
    ruta.ponerCasa({base["latitud"].toDouble(), base["longitud"].toDouble()});
    if (!Rutas::guardar(m_db, ruta)
        || !m_db.ejecutar("INSERT INTO misiones (nombre, estado, fecha, dron_id, ruta_id, creada_por)"
                          " VALUES (?, 'Planificada', ?, ?, ?, ?)",
                          {nombre.trimmed(), dia.toString(Qt::ISODate), dronId, ruta.id, m_sesion.usuarioId()})) {
        fallo("No se ha podido guardar la misión.");
        return 0;
    }
    const int id = m_db.ultimoId();
    m_registro.anotar("Misión", "Información", "Misión creada: " + nombre.trimmed());
    return id;
}

bool Misiones::editar(int id, const QString &nombre, int dronId, const QString &fecha)
{
    QDate dia;
    if (!validar(id, nombre, dronId, fecha, dia))
        return false;
    const QString motivo = motivoNoAbrir(id);
    if (!motivo.isEmpty())
        return fallo("No se puede abrir la misión: " + motivo + ".");
    const auto filas = m_db.filas("SELECT estado, inspeccion_id FROM misiones WHERE id = ?", {id});
    if (filas.first()["estado"] == "En curso")
        return fallo("La misión está en curso.");
    if (!filas.first()["inspeccion_id"].isNull())
        return fallo("Los datos de una inspección los cambia la inspectora.");
    if (!m_db.ejecutar("UPDATE misiones SET nombre = ?, dron_id = ?, fecha = ? WHERE id = ?",
                       {nombre.trimmed(), dronId, dia.toString(Qt::ISODate), id}))
        return fallo("No se ha podido guardar la misión.");
    m_registro.anotar("Misión", "Información", "Misión cambiada: " + nombre.trimmed());
    return true;
}
