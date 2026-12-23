#include "Sesion.h"

#include <QCryptographicHash>
#include <QPasswordDigestor>
#include <QRandomGenerator>

// PBKDF2 repite el hash muchas veces: probar contraseñas robadas se hace muy lento.
// La sal es distinta en cada usuario: dos contraseñas iguales no dan el mismo hash.
static QByteArray calcularHash(const QString &contrasena, const QByteArray &sal, int iteraciones)
{
    return QPasswordDigestor::deriveKeyPbkdf2(QCryptographicHash::Sha256, contrasena.toUtf8(),
                                              sal, iteraciones, 32);
}

Sesion::Sesion(BaseDatos &db, Registro &registro, QObject *parent)
    : QObject(parent), m_db(db), m_registro(registro)
{
}

bool Sesion::darDeAlta(BaseDatos &db, const QString &usuario, const QString &nombre,
                       const QString &rol, const QString &contrasena, int iteraciones)
{
    quint32 azar[4];
    QRandomGenerator::system()->fillRange(azar);
    const QByteArray sal(reinterpret_cast<const char *>(azar), sizeof azar);
    return db.ejecutar("INSERT INTO usuarios (usuario, nombre, rol, sal, hash, iteraciones) VALUES (?,?,?,?,?,?)",
                       {usuario, nombre, rol, sal, calcularHash(contrasena, sal, iteraciones), iteraciones});
}

bool Sesion::fallo(const QString &mensaje)
{
    m_error = mensaje;
    emit cambiada();
    return false;
}

bool Sesion::elegirRol(const QString &rol)
{
    if (m_paso != "rol" || (rol != "piloto" && rol != "inspector"))
        return false;
    m_rol = rol;
    m_paso = "usuario";
    m_error.clear();
    emit cambiada();
    return true;
}

bool Sesion::comprobarUsuario(const QString &usuario)
{
    if (m_paso != "usuario")
        return false;
    if (usuario.trimmed().isEmpty())
        return fallo("Falta: usuario");
    const int id = m_db.valor("SELECT id FROM usuarios WHERE usuario = ? AND rol = ?",
                              {usuario.trimmed(), m_rol}).toInt();
    if (id == 0) {
        // No se guarda lo escrito: a veces se teclea la contraseña en este campo.
        m_registro.anotar("Sesión", "Media", "Intento de entrar con un usuario que no existe", "Rechazado");
        return fallo(QString("No hay ningún %1 con ese usuario.\nRevíselo o vuelva atrás para cambiar de rol.")
                         .arg(m_rol));
    }
    m_usuarioId = id;
    m_paso = "contrasena";
    m_error.clear();
    emit cambiada();
    return true;
}

QString Sesion::falta(const QString &texto) const
{
    if (m_paso == "usuario" && texto.trimmed().isEmpty())
        return "Falta: usuario";
    if (m_paso == "contrasena" && texto.isEmpty())
        return "Falta: contraseña";
    return QString();
}

bool Sesion::entrar(const QString &contrasena)
{
    if (m_paso != "contrasena")
        return false;
    if (contrasena.isEmpty())
        return fallo("Falta: contraseña");
    const auto filas = m_db.filas("SELECT * FROM usuarios WHERE id = ? AND rol = ?", {m_usuarioId, m_rol});
    if (filas.isEmpty())
        return fallo("La contraseña no es correcta. Escríbala otra vez.");
    const QVariantMap u = filas.first();
    if (calcularHash(contrasena, u["sal"].toByteArray(), u["iteraciones"].toInt()) != u["hash"].toByteArray()) {
        m_registro.anotar("Sesión", "Media", "Contraseña incorrecta del usuario " + u["usuario"].toString(),
                          "Rechazado");
        return fallo("La contraseña no es correcta. Escríbala otra vez.");
    }
    m_nombre = u["nombre"].toString();
    m_paso = "dentro";
    m_error.clear();
    m_registro.ponerUsuario(m_nombre);
    emit cambiada();
    emit entrada();
    m_registro.anotar("Sesión", "Información", "Sesión iniciada como " + m_rol);
    return true;
}

void Sesion::atras()
{
    if (m_paso == "contrasena")
        m_paso = "usuario";
    else if (m_paso == "usuario")
        m_paso = "rol";
    m_error.clear();
    emit cambiada();
}

bool Sesion::cerrar()
{
    if (!puedeCerrar())
        return false;
    m_registro.anotar("Sesión", "Información", "Sesión cerrada");
    m_paso = "rol";
    m_rol.clear();
    m_nombre.clear();
    m_error.clear();
    m_usuarioId = 0;
    m_registro.ponerUsuario("");
    emit cambiada();
    emit entrada();
    return true;
}

bool Sesion::puede(Permiso permiso) const
{
    if (m_paso != "dentro")
        return false;
    return m_rol == (permiso == Permiso::Pilotar ? "piloto" : "inspector");
}

void Sesion::bloquearCierre(const QString &motivo)
{
    m_motivoNoCerrar = motivo;
    emit cambiada();
}
