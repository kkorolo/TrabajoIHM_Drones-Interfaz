#include "Inspecciones.h"

#include "Formato.h"
#include "Rutas.h"

static const QStringList ROLES = {"id", "nombre", "estado", "fecha", "sector", "elementos", "rutaId", "rutaNombre",
                                  "pilotos", "motivoAcceso", "accionAcceso", "falta"};

Inspecciones::Inspecciones(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_lista(ROLES), m_pendientes(ROLES)
{
    connect(&m_db, &BaseDatos::cambio, this, &Inspecciones::recargar);
    connect(&m_sesion, &Sesion::entrada, this, [this] { filtrar(""); });
}

void Inspecciones::recargar()
{
    QList<QVariantMap> todas, pendientes;
    int total = 0;
    if (m_sesion.puede(Permiso::GestionarInspecciones)) {
        const auto filas = m_db.filas(
            "SELECT i.id, i.nombre, i.estado, i.fecha, i.sector, i.elementos, i.ruta_id AS rutaId,"
            " r.nombre AS rutaNombre,"
            " (SELECT COUNT(*) FROM informes WHERE inspeccion_id = i.id) AS informes"
            " FROM inspecciones i JOIN rutas r ON r.id = i.ruta_id ORDER BY i.id DESC");
        total = filas.size();
        for (QVariantMap f : filas) {
            const bool completada = f["estado"] == "Completada";
            f["fecha"] = Formato::fecha(f["fecha"].toString());
            const QString pilotos = completada ? pilotosQueVolaron(f["id"].toInt()) : pilotosConAcceso(f["id"].toInt());
            f["pilotos"] = pilotos.isEmpty() ? QString("—") : pilotos;
            f["motivoAcceso"] = completada ? QString("No se puede dar acceso: la inspección está completada") : QString();
            f["accionAcceso"] = completada ? QString("Dar acceso\n(completada)") : QString("Dar acceso");
            // [Por confirmar] El diseño solo da el texto de las completadas: «Hacer el informe».
            f["falta"] = completada ? "Hacer el informe"
                         : f["estado"] == "En curso" ? "Terminar el vuelo"
                         : pilotos.isEmpty() ? "Dar acceso a un piloto" : "Hacer el vuelo";
            if (m_filtroEstado.isEmpty() || f["estado"] == m_filtroEstado)
                todas.append(f);
            if (!completada || f["informes"].toInt() == 0)
                pendientes.append(f);
        }
    }
    m_lista.poner(todas);
    m_pendientes.poner(pendientes);
    m_vacio = Formato::listaVacia(todas.size(), total, "Todavía no hay inspecciones",
                                  "Cree la primera con «Nueva inspección».",
                                  m_filtroEstado == "Pendiente" ? "No hay inspecciones pendientes"
                                  : m_filtroEstado == "En curso" ? "No hay inspecciones en curso"
                                                                 : "No hay inspecciones completadas");
    emit cambiado();
}

// «Javier, hasta 18-12 10:00»
QString Inspecciones::pilotosConAcceso(int id) const
{
    QStringList lista;
    for (const auto &f : m_db.filas("SELECT u.nombre, a.caduca_en FROM accesos a JOIN usuarios u ON u.id = a.usuario_id"
                                    " JOIN misiones m ON m.id = a.mision_id WHERE m.inspeccion_id = ? AND a.rol = 'piloto'"
                                    " AND a.estado = 'activo' AND a.caduca_en > ? ORDER BY u.nombre", {id, Formato::ahora()}))
        lista << f["nombre"].toString() + ", hasta " + Formato::fechaCorta(f["caduca_en"].toString());
    return lista.join(" · ");
}

QString Inspecciones::pilotosQueVolaron(int id) const
{
    QStringList lista;
    for (const auto &f : m_db.filas("SELECT DISTINCT u.nombre FROM vuelos v JOIN usuarios u ON u.id = v.piloto_id"
                                    " JOIN misiones m ON m.id = v.mision_id WHERE m.inspeccion_id = ? ORDER BY u.nombre", {id}))
        lista << f["nombre"].toString();
    return lista.join(", ");
}

QVariantMap Inspecciones::datos(int id) const
{
    const auto filas = m_db.filas("SELECT nombre, sector, fecha, elementos FROM inspecciones WHERE id = ?", {id});
    if (filas.isEmpty() || !m_sesion.puede(Permiso::GestionarInspecciones))
        return {};
    QVariantMap f = filas.first();
    f["fecha"] = Formato::fecha(f["fecha"].toString());
    return f;
}

void Inspecciones::filtrar(const QString &estado)
{
    m_filtroEstado = estado;
    recargar();
}

QStringList Inspecciones::sectores() const
{
    QStringList resultado;
    for (const auto &f : m_db.filas("SELECT nombre AS sector FROM sectores ORDER BY nombre"))
        resultado.append(f["sector"].toString());
    return resultado;
}

QString Inspecciones::falta(const QString &nombre, const QString &sector, const QString &fecha, bool hayRuta) const
{
    QStringList partes;
    if (nombre.trimmed().isEmpty())
        partes << "nombre";
    if (sector.trimmed().isEmpty())
        partes << "sector";
    if (fecha.trimmed().isEmpty())
        partes << "fecha";
    if (!hayRuta)
        partes << "ruta";
    return Formato::lista(partes);
}

bool Inspecciones::validar(int id, const QString &nombre, const QString &sector, const QString &fecha,
                           QDate &dia)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    if (id > 0 && m_db.valor("SELECT estado FROM inspecciones WHERE id = ?", {id}) != "Pendiente")
        return fallo("Solo se puede cambiar una inspección pendiente.");
    const QString incompleto = falta(nombre, sector, fecha, true);
    if (!incompleto.isEmpty())
        return fallo(incompleto);
    const QString malNombre = errorNombre(id, nombre);
    if (!malNombre.isEmpty())
        return fallo(malNombre, "nombre");
    dia = Formato::leerFecha(fecha);
    const QString malFecha = errorFecha(id, fecha);
    return malFecha.isEmpty() ? true : fallo(malFecha, "fecha");
}

QString Inspecciones::errorNombre(int id, const QString &nombre) const
{
    if (m_db.valor("SELECT COUNT(*) FROM inspecciones WHERE nombre = ? COLLATE NOCASE AND id <> ?",
                   {nombre.trimmed(), id}).toInt() > 0)
        return "Ya hay una inspección con ese nombre.";
    // El nombre pasa a la misión, así que tampoco puede repetirse allí.
    if (m_db.valor("SELECT COUNT(*) FROM misiones WHERE nombre = ? COLLATE NOCASE"
                   " AND (inspeccion_id IS NULL OR inspeccion_id <> ?)", {nombre.trimmed(), id}).toInt() > 0)
        return "Ya hay una misión con ese nombre.";
    return QString();
}

QString Inspecciones::errorFecha(int id, const QString &fecha) const
{
    // Al editar se acepta la fecha que ya tenía, aunque haya pasado.
    if (id > 0 && Formato::fecha(m_db.valor("SELECT fecha FROM inspecciones WHERE id = ?", {id}).toString())
                      == fecha.trimmed())
        return QString();
    return Formato::errorFecha(fecha);
}

bool Inspecciones::comprobar(int id, const QString &nombre, const QString &sector, const QString &fecha)
{
    QDate dia;
    return validar(id, nombre, sector, fecha, dia);
}

// Cada inspección tiene su propia ruta. Si la elegida es una plantilla o la usa otra, se copia:
// así cambiar esta ruta no cambia las demás.
int Inspecciones::rutaPropia(int rutaId, const QString &nombre)
{
    if (Rutas::leer(m_db, rutaId).waypoints.isEmpty()) {
        fallo("Falta: ruta", "ruta");
        return 0;
    }
    const bool compartida = m_db.valor(
        "SELECT (SELECT plantilla FROM rutas WHERE id = ?) + (SELECT COUNT(*) FROM misiones WHERE ruta_id = ?)",
        {rutaId, rutaId}).toInt() > 0;
    return compartida ? Rutas::copiar(m_db, rutaId, nombre) : rutaId;
}

int Inspecciones::crear(const QString &nombre, const QString &sector, const QString &fecha,
                        const QString &elementos, int rutaId)
{
    QDate dia;
    if (!validar(0, nombre, sector, fecha, dia))
        return 0;
    const int ruta = rutaPropia(rutaId, nombre.trimmed());
    if (ruta == 0)
        return 0;
    // [Por confirmar] F12 no pide el dron. Se pone el primero.
    const int dron = m_db.valor("SELECT MIN(id) FROM drones").toInt();
    int id = 0;
    bool bien = ruta > 0 && m_db.empezar();
    if (bien) {
        bien = m_db.ejecutar("INSERT INTO inspecciones (nombre, estado, fecha, sector, elementos, ruta_id, creada_por)"
                             " VALUES (?, 'Pendiente', ?, ?, ?, ?, ?)",
                             {nombre.trimmed(), dia.toString(Qt::ISODate), sector.trimmed(),
                              elementos.trimmed().isNull() ? QString("") : elementos.trimmed(), ruta,
                              m_sesion.usuarioId()});
        id = m_db.ultimoId();
        bien = bien && m_db.ejecutar("INSERT INTO misiones (nombre, estado, fecha, dron_id, ruta_id, inspeccion_id,"
                                     " creada_por) VALUES (?, 'Planificada', ?, ?, ?, ?, ?)",
                                     {nombre.trimmed(), dia.toString(Qt::ISODate), dron, ruta, id,
                                      m_sesion.usuarioId()});
        bien = m_db.terminar(bien);
    }
    if (!bien) {
        fallo("No se ha podido guardar la inspección.");
        return 0;
    }
    m_registro.anotar("Inspección", "Información", "Inspección creada: " + nombre.trimmed(), "Pendiente");
    return id;
}

bool Inspecciones::editar(int id, const QString &nombre, const QString &sector, const QString &fecha,
                          const QString &elementos, int rutaId)
{
    QDate dia;
    if (!validar(id, nombre, sector, fecha, dia))
        return false;
    const int actual = m_db.valor("SELECT ruta_id FROM inspecciones WHERE id = ?", {id}).toInt();
    const int ruta = actual == rutaId ? rutaId : rutaPropia(rutaId, nombre.trimmed());
    if (ruta == 0)
        return false;
    bool bien = ruta > 0 && m_db.empezar();
    if (bien) {
        bien = m_db.ejecutar("UPDATE inspecciones SET nombre = ?, sector = ?, fecha = ?, elementos = ?, ruta_id = ?"
                             " WHERE id = ?",
                             {nombre.trimmed(), sector.trimmed(), dia.toString(Qt::ISODate),
                              elementos.trimmed().isNull() ? QString("") : elementos.trimmed(), ruta, id})
               && m_db.ejecutar("UPDATE misiones SET nombre = ?, fecha = ?, ruta_id = ? WHERE inspeccion_id = ?",
                                {nombre.trimmed(), dia.toString(Qt::ISODate), ruta, id});
        bien = m_db.terminar(bien);
    }
    if (!bien)
        return fallo("No se ha podido guardar la inspección.");
    m_registro.anotar("Inspección", "Información", "Inspección cambiada: " + nombre.trimmed());
    return true;
}

bool Inspecciones::cambiarEstado(int id, const QString &estado)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    const auto filas = m_db.filas("SELECT i.nombre, i.estado, m.estado AS mision FROM inspecciones i"
                                  " JOIN misiones m ON m.inspeccion_id = i.id WHERE i.id = ?", {id});
    if (filas.isEmpty())
        return fallo("Esa inspección no existe.");
    const QVariantMap f = filas.first();
    // A «En curso» se pasa al iniciar el vuelo. A mano solo se cierra o se repite una que se interrumpió.
    if (f["estado"] != "En curso" || (estado != "Completada" && estado != "Pendiente"))
        return fallo(QString("No se puede pasar de %1 a %2.").arg(f["estado"].toString(), estado));
    if (f["mision"] == "En curso")
        return fallo("La misión está en vuelo.");
    bool bien = m_db.empezar();
    bien = bien && m_db.ejecutar("UPDATE inspecciones SET estado = ? WHERE id = ?", {estado, id});
    bien = bien && m_db.ejecutar("UPDATE misiones SET estado = ? WHERE inspeccion_id = ?",
                                 {estado == "Completada" ? "Completada" : "Planificada", id});
    if (!m_db.terminar(bien))
        return fallo("No se ha podido guardar la inspección.");
    m_registro.anotar("Inspección", "Información", "Estado de la inspección: " + f["nombre"].toString(), estado);
    return true;
}
