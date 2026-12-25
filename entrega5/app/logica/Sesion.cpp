#include "Sesion.h"

#include <QCryptographicHash>
#include <QPasswordDigestor>
#include <QRandomGenerator>

#include <algorithm>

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

void Sesion::ir(const QString &paso)
{
    m_paso = paso;
    m_error.clear();
    m_errores.clear();
    m_aviso.clear();
    emit cambiada();
}

int Sesion::buscar(const QString &usuario, const QString &rol) const
{
    for (const auto &f : m_db.filas("SELECT id, usuario, rol FROM usuarios")) {
        if (f["usuario"].toString().compare(usuario, Qt::CaseInsensitive) == 0 && (rol.isEmpty() || f["rol"] == rol))
            return f["id"].toInt();
    }
    return 0;
}

bool Sesion::elegirRol(const QString &rol)
{
    if ((m_paso != "rol" && m_paso != "registroRol") || (rol != "piloto" && rol != "inspector"))
        return false;
    m_rol = rol;
    ir(m_paso == "rol" ? "usuario" : "registroDatos");
    return true;
}

bool Sesion::comprobarUsuario(const QString &usuario)
{
    if (m_paso != "usuario")
        return false;
    if (usuario.trimmed().isEmpty())
        return fallo("Falta: usuario");
    const int id = buscar(usuario.trimmed(), m_rol);
    if (id == 0) {
        // No se guarda lo escrito: a veces se teclea la contraseña en este campo.
        m_registro.anotar("Sesión", "Media", "Intento de entrar con un usuario que no existe", "Rechazado");
        return fallo(QString("No hay ningún %1 con ese usuario.\nRevíselo o vuelva atrás para cambiar de rol.")
                         .arg(m_rol));
    }
    m_usuarioId = id;
    m_usuario = usuario.trimmed();
    ir("contrasena");
    return true;
}

QString Sesion::falta(const QString &texto, const QString &segundo) const
{
    QStringList faltan;
    if (m_paso == "usuario" && texto.trimmed().isEmpty())
        faltan << "usuario";
    if (m_paso == "contrasena" && texto.isEmpty())
        faltan << "contraseña";
    if (m_paso == "registroDatos") {
        if (texto.trimmed().isEmpty())
            faltan << "nombre";
        if (segundo.trimmed().isEmpty())
            faltan << "usuario";
    }
    if (m_paso == "registroClave") {
        if (texto.trimmed().isEmpty())       // solo espacios es como no poner ninguna
            faltan << "contraseña";
        if (segundo.isEmpty())
            faltan << "repetir la contraseña";
    }
    return faltan.isEmpty() ? QString() : "Falta: " + faltan.join(", ");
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
    m_registro.ponerUsuario(m_nombre);
    ir("dentro");
    emit entrada();
    m_registro.anotar("Sesión", "Información", "Sesión iniciada como " + m_rol);
    return true;
}

// ── Registrarse (D46, fallo 72) ───────────────────────────

bool Sesion::empezarRegistro()
{
    if (m_paso != "rol")
        return false;
    ir("registroRol");
    return true;
}

// El registro de eventos y «Dar acceso» enseñan el nombre: dos personas con el mismo no se distinguirían.
bool Sesion::hayNombre(const QString &nombre) const
{
    for (const auto &f : m_db.filas("SELECT nombre FROM usuarios")) {
        if (f["nombre"].toString().compare(nombre, Qt::CaseInsensitive) == 0)
            return true;
    }
    return false;
}

QVariantMap Sesion::erroresDe(const QString &nombre, const QString &usuario) const
{
    QVariantMap errores;
    if (hayNombre(nombre))
        errores["nombre"] = "Ya hay alguien con ese nombre. Añada un apellido.";
    if (std::any_of(usuario.begin(), usuario.end(), [](QChar c) { return c.isSpace(); }))
        errores["usuario"] = "El usuario no puede llevar espacios.";
    else if (buscar(usuario) > 0)
        errores["usuario"] = "Ese usuario ya existe. Elija otro.";
    return errores;
}

bool Sesion::comprobarDatos(const QString &nombre, const QString &usuario)
{
    if (m_paso != "registroDatos" || !falta(nombre, usuario).isEmpty())
        return false;
    // Los espacios de los lados sobran, como al entrar. El campo ya no deja escribir más letras de las que caben.
    m_nombreNuevo = nombre.simplified().left(Umbrales::LARGO_NOMBRE);
    m_usuario = usuario.trimmed().left(Umbrales::LARGO_USUARIO);
    m_errores = erroresDe(m_nombreNuevo, m_usuario);
    if (!m_errores.isEmpty()) {
        emit cambiada();
        return false;
    }
    ir("registroClave");
    return true;
}

bool Sesion::crearUsuario(const QString &contrasena, const QString &repetida)
{
    if (m_paso != "registroClave" || !falta(contrasena, repetida).isEmpty())
        return false;
    // Mientras tanto, otra ventana ha podido crear el mismo. El error es del paso 2, y allí se arregla.
    if (const QVariantMap repetidos = erroresDe(m_nombreNuevo, m_usuario); !repetidos.isEmpty()) {
        ir("registroDatos");
        m_errores = repetidos;
        emit cambiada();
        return false;
    }
    // Los espacios de la contraseña cuentan: se guarda como se escribe.
    m_errores.clear();
    if (contrasena.size() < Umbrales::LARGO_CONTRASENA)
        m_errores["contrasena"] = QString("Escriba %1 caracteres como mínimo.").arg(Umbrales::LARGO_CONTRASENA);
    if (contrasena != repetida)
        m_errores["repetida"] = "Las dos contraseñas no son iguales. Escríbalas otra vez.";
    if (m_errores.isEmpty() && !darDeAlta(m_db, m_usuario, m_nombreNuevo, m_rol, contrasena, Umbrales::ITERACIONES_PBKDF2))
        m_errores["repetida"] = "No se ha podido guardar el usuario. Inténtelo otra vez.";
    if (!m_errores.isEmpty()) {
        emit cambiada();
        return false;
    }
    // La contraseña no se escribe en ningún sitio, ni aquí ni en los avisos.
    m_registro.anotar("Sesión", "Información", "Usuario nuevo: " + m_usuario + ", " + m_rol);
    m_usuarioId = buscar(m_usuario, m_rol);
    m_nombreNuevo.clear();
    ir("contrasena");
    m_aviso = "Usuario creado. Escriba la contraseña para entrar.";
    emit cambiada();
    return true;
}

void Sesion::corregir(const QString &campo)
{
    if (m_errores.remove(campo) > 0)
        emit cambiada();
}

void Sesion::atras()
{
    static const QHash<QString, QString> anterior = {{"contrasena", "usuario"}, {"usuario", "rol"}, {"registroRol", "rol"},
                                                     {"registroDatos", "registroRol"}, {"registroClave", "registroDatos"}};
    if (!anterior.contains(m_paso))
        return;
    ir(anterior[m_paso]);
    if (m_paso == "rol") {                   // no queda nada de lo escrito
        m_rol.clear();
        m_usuario.clear();
        m_nombreNuevo.clear();
        emit cambiada();
    }
}

bool Sesion::cerrar()
{
    if (!puedeCerrar())
        return false;
    m_registro.anotar("Sesión", "Información", "Sesión cerrada");
    m_rol.clear();
    m_nombre.clear();
    m_usuario.clear();
    m_usuarioId = 0;
    m_registro.ponerUsuario("");
    ir("rol");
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
