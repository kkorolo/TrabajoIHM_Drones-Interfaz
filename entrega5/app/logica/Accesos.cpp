#include "Accesos.h"

#include "Formato.h"
#include "Umbrales.h"

Accesos::Accesos(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_usuarios({"id", "nombre", "usuario"})
{
    connect(&m_db, &BaseDatos::cambio, this, &Accesos::recargar);
    connect(&m_sesion, &Sesion::entrada, this, [this] { m_rol = "piloto"; m_usuarioId = 0; cancelar(); recargar(); });
}

void Accesos::recargar()
{
    m_usuarios.poner(m_sesion.puede(Permiso::GestionarInspecciones)
                         ? m_db.filas("SELECT id, nombre, usuario FROM usuarios WHERE rol = ? ORDER BY nombre", {m_rol})
                         : QList<QVariantMap>());
    if (m_usuarios.posicionDe(m_usuarioId) < 0)
        m_usuarioId = 0;
    emit cambiado();
}

void Accesos::empezar()
{
    m_usuarioId = 0;
    cancelar();
    elegirRol("piloto");
    if (m_usuarios.cuenta() > 0)
        elegirUsuario(m_usuarios.fila(0)["id"].toInt());
}

bool Accesos::elegirUsuario(int usuarioId)
{
    if (m_usuarios.posicionDe(usuarioId) < 0)
        return fallo("No hay ningún usuario con ese rol.", "usuario");
    m_usuarioId = usuarioId;
    borrarError();
    emit cambiado();
    return true;
}

QString Accesos::usuario() const
{
    return m_usuarios.fila(m_usuarios.posicionDe(m_usuarioId))["nombre"].toString();
}

void Accesos::elegirRol(const QString &rol)
{
    if (rol != "piloto" && rol != "inspector")
        return;
    m_rol = rol;
    recargar();                    // el elegido se borra si no tiene este rol
    if (m_usuarios.cuenta() == 0)
        fallo("No hay ningún usuario con ese rol.", "usuario");
    else
        borrarError();
    emit cambiado();
}

QString Accesos::falta(int usuarioId, const QString &fecha, const QString &hora) const
{
    QStringList partes;
    if (usuarioId == 0)
        partes << "usuario";
    if (fecha.trimmed().isEmpty())
        partes << "fecha";
    if (hora.trimmed().isEmpty())
        partes << "hora";
    return Formato::lista(partes);
}

bool Accesos::preparar(int inspeccionId, int usuarioId, const QString &fecha, const QString &hora)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    const QString incompleto = falta(usuarioId, fecha, hora);
    if (!incompleto.isEmpty())
        return fallo(incompleto);
    const auto mision = m_db.filas("SELECT m.id, i.nombre, i.estado FROM misiones m"
                                   " JOIN inspecciones i ON i.id = m.inspeccion_id WHERE i.id = ?", {inspeccionId});
    if (mision.isEmpty())
        return fallo("Esa inspección no existe.");
    if (mision.first()["estado"] == "Completada")
        return fallo("La inspección está completada. Ya no hay vuelo que hacer.");
    const QString nombre = m_db.valor("SELECT nombre FROM usuarios WHERE id = ? AND rol = ?",
                                      {usuarioId, m_rol}).toString();
    if (nombre.isEmpty())
        return fallo("No hay ningún usuario con ese rol.", "usuario");
    const QDate dia = Formato::leerFecha(fecha);
    const QTime momento = QTime::fromString(hora.trimmed(), "HH:mm");
    if (!dia.isValid() || !momento.isValid())
        return fallo("Escriba la fecha como dd-mm-aaaa y la hora como hh:mm.", "caducidad");
    const QDateTime caduca(dia, momento);
    if (caduca <= QDateTime::currentDateTime())
        return fallo("La caducidad tiene que ser posterior a este momento.", "caducidad");

    const qint64 horas = qMax(1, qRound(QDateTime::currentDateTime().secsTo(caduca) / 3600.0));
    m_resumen = {{"misionId", mision.first()["id"]}, {"mision", mision.first()["nombre"]},
                 {"usuarioId", usuarioId}, {"usuario", nombre}, {"rol", m_rol},
                 {"caduca", Formato::aBase(caduca)}, {"caducaTexto", caduca.toString("dd-MM-yyyy HH:mm")},
                 {"horas", horas},
                 {"lineas", QStringList{(m_rol == "piloto" ? "Piloto: " : "Inspector: ") + nombre,
                                        "Misión: " + mision.first()["nombre"].toString(), "Rol: " + m_rol,
                                        QString("Caduca el %1 a las %2 (%3 h)")
                                            .arg(caduca.toString("dd-MM-yyyy"), caduca.toString("HH:mm")).arg(horas)}}};
    emit cambiado();
    return true;
}

bool Accesos::confirmar()
{
    if (m_resumen.isEmpty() || !permitido(Permiso::GestionarInspecciones))
        return false;
    // Se mira otra vez: entre los dos pasos ha podido pasar la hora.
    if (m_resumen["caduca"].toString() <= Formato::ahora())
        return fallo("La caducidad tiene que ser posterior a este momento.", "caducidad");
    const QVariant mision = m_resumen["misionId"], usuario = m_resumen["usuarioId"];
    bool bien = m_db.empezar();
    // Un acceso nuevo sustituye al que tuviera esa persona en la misma misión.
    bien = bien && m_db.ejecutar("UPDATE accesos SET estado = 'sustituido' WHERE mision_id = ? AND usuario_id = ?"
                                 " AND estado = 'activo'", {mision, usuario});
    bien = bien && m_db.ejecutar("INSERT INTO accesos (mision_id, usuario_id, rol, concedido_por, concedido_en,"
                                 " caduca_en, estado) VALUES (?,?,?,?,?,?,'activo')",
                                 {mision, usuario, m_resumen["rol"], m_sesion.usuarioId(), Formato::ahora(),
                                  m_resumen["caduca"]});
    if (!m_db.terminar(bien))
        return fallo("No se ha podido dar el acceso.");
    const QString texto = QString("Acceso a «%1» para %2 (%3) hasta el %4")
                              .arg(m_resumen["mision"].toString(), m_resumen["usuario"].toString(),
                                   m_resumen["rol"].toString(), m_resumen["caducaTexto"].toString());
    m_concedido = QString("Acceso concedido. %1 ya ve «%2» en sus misiones, hasta el %3")
                      .arg(m_resumen["usuario"].toString(), m_resumen["mision"].toString(),
                           Formato::fechaCorta(m_resumen["caduca"].toString()));
    cancelar();
    m_registro.anotar("Acceso", "Información", texto, "Concedido");
    return true;
}

QVariantMap Accesos::propuesta() const
{
    const QDateTime caduca = QDateTime::currentDateTime().addSecs(Umbrales::HORAS_ACCESO * 3600);
    return {{"fecha", caduca.toString("dd-MM-yyyy")}, {"hora", caduca.toString("HH:mm")}};
}

QString Accesos::plazo(const QString &fecha, const QString &hora) const
{
    const QDateTime caduca(Formato::leerFecha(fecha), QTime::fromString(hora.trimmed(), "HH:mm"));
    const double horas = QDateTime::currentDateTime().secsTo(caduca) / 3600.0;
    return caduca.isValid() && horas > 0 ? QString("Dentro de %1 h").arg(qMax(1, qRound(horas))) : QString();
}

void Accesos::cancelar()
{
    m_resumen.clear();
    borrarError();
    emit cambiado();
}

void Accesos::revisarCaducidad(const QDateTime &ahora)
{
    const auto caducados = m_db.filas(
        "SELECT a.id, u.nombre AS usuario, m.nombre AS mision FROM accesos a JOIN usuarios u ON u.id = a.usuario_id"
        " JOIN misiones m ON m.id = a.mision_id WHERE a.estado = 'activo' AND a.caduca_en <= ?",
        {Formato::aBase(ahora)});
    for (const auto &a : caducados) {
        if (m_db.ejecutar("UPDATE accesos SET estado = 'caducado' WHERE id = ?", {a["id"]}))
            m_registro.anotar("Acceso", "Información",
                              QString("Acceso de %1 a «%2» caducado").arg(a["usuario"].toString(), a["mision"].toString()),
                              "Quitado", true);
    }
}
