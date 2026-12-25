// Sesion.h · inicio de sesión en tres pasos (D1), «Registrarse» en otros tres (D46) y permisos de cada rol.
// Los permisos se comprueban aquí, en C++. Ocultar un botón en el QML no es una protección.
#ifndef SESION_H
#define SESION_H

#include "BaseDatos.h"
#include "Registro.h"
#include "Umbrales.h"

enum class Permiso {
    Pilotar,                  // piloto: crear e iniciar misiones, mandar el dron, reconocer alarmas
    GestionarInspecciones,    // inspectora: crear inspecciones, dar acceso, hallazgos e informe
};

class Sesion : public QObject
{
    Q_OBJECT
    // Entrar: "rol", "usuario", "contrasena" y "dentro". Registrarse: "registroRol", "registroDatos" y "registroClave".
    Q_PROPERTY(QString paso READ paso NOTIFY cambiada)
    Q_PROPERTY(QString rol READ rol NOTIFY cambiada)         // "piloto", "inspector" o ""
    Q_PROPERTY(QString nombre READ nombre NOTIFY cambiada)   // vacío hasta que se entra
    Q_PROPERTY(QString error READ error NOTIFY cambiada)
    Q_PROPERTY(QString usuario READ usuario NOTIFY cambiada)         // el que se ha escrito en el paso anterior
    // «Registrarse»
    Q_PROPERTY(QString nombreNuevo READ nombreNuevo NOTIFY cambiada)
    Q_PROPERTY(QVariantMap errores READ errores NOTIFY cambiada)     // uno por campo: nombre, usuario, contrasena, repetida
    Q_PROPERTY(QString aviso READ aviso NOTIFY cambiada)             // «Usuario creado. Escriba la contraseña para entrar.»
    Q_PROPERTY(int largoNombre READ largoNombre CONSTANT)            // lo que deja escribir cada campo
    Q_PROPERTY(int largoUsuario READ largoUsuario CONSTANT)
    Q_PROPERTY(bool puedeCerrar READ puedeCerrar NOTIFY cambiada)
    Q_PROPERTY(QString motivoNoCerrar READ motivoNoCerrar NOTIFY cambiada)

public:
    Sesion(BaseDatos &db, Registro &registro, QObject *parent = nullptr);

    Q_INVOKABLE bool elegirRol(const QString &rol);
    Q_INVOKABLE bool comprobarUsuario(const QString &usuario);
    Q_INVOKABLE bool entrar(const QString &contrasena);
    Q_INVOKABLE void atras();
    // Regla común de los formularios: con el campo vacío, el botón principal sale deshabilitado (fallo 8).
    // En «Registrarse» hay dos campos: nombre y usuario, o contraseña y repetirla.
    Q_INVOKABLE QString falta(const QString &texto, const QString &segundo = QString()) const;
    Q_INVOKABLE bool cerrar();

    // «Registrarse» (D46). Cualquiera, sin sesión abierta. No se guarda nada hasta crearUsuario().
    Q_INVOKABLE bool empezarRegistro();                                                  // después, elegirRol()
    Q_INVOKABLE bool comprobarDatos(const QString &nombre, const QString &usuario);
    // Lo guarda y pasa al paso de la contraseña de la entrada, con el rol y el usuario puestos. No entra solo.
    Q_INVOKABLE bool crearUsuario(const QString &contrasena, const QString &repetida);
    Q_INVOKABLE void corregir(const QString &campo);     // la persona ha cambiado ese campo: su error se va

    QString paso() const { return m_paso; }
    QString rol() const { return m_rol; }
    QString nombre() const { return m_nombre; }
    QString error() const { return m_error; }
    QString usuario() const { return m_usuario; }
    QString nombreNuevo() const { return m_nombreNuevo; }
    QVariantMap errores() const { return m_errores; }
    QString aviso() const { return m_aviso; }
    int largoNombre() const { return Umbrales::LARGO_NOMBRE; }
    int largoUsuario() const { return Umbrales::LARGO_USUARIO; }
    bool puedeCerrar() const { return m_paso == "dentro" && m_motivoNoCerrar.isEmpty(); }
    QString motivoNoCerrar() const { return m_motivoNoCerrar; }

    int usuarioId() const { return m_paso == "dentro" ? m_usuarioId : 0; }
    bool puede(Permiso permiso) const;
    void bloquearCierre(const QString &motivo);   // lo llama Vuelo. Vacío = se puede cerrar

    // Guarda el usuario, sin comprobar nada. La usan crearUsuario(), los datos de ejemplo y las pruebas.
    static bool darDeAlta(BaseDatos &db, const QString &usuario, const QString &nombre,
                          const QString &rol, const QString &contrasena, int iteraciones);

signals:
    void cambiada();
    void entrada();   // se ha entrado o se ha salido: las listas cambian de dueño

private:
    bool fallo(const QString &mensaje);
    void ir(const QString &paso);                        // cambia de paso y quita los errores
    // Se compara en C++ y no en SQLite: su NOCASE no iguala «Íñigo» e «íñigo».
    int buscar(const QString &usuario, const QString &rol = QString()) const;      // su id, o 0
    bool hayNombre(const QString &nombre) const;
    QVariantMap erroresDe(const QString &nombre, const QString &usuario) const;

    BaseDatos &m_db;
    Registro &m_registro;
    QString m_paso = "rol";
    QString m_rol;
    QString m_nombre;
    QString m_error;
    QString m_usuario, m_nombreNuevo, m_aviso;
    QVariantMap m_errores;
    QString m_motivoNoCerrar;
    int m_usuarioId = 0;
};

#endif
