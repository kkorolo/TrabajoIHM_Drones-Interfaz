// Sesion.h · inicio de sesión en tres pasos (D1) y permisos de cada rol.
// Los permisos se comprueban aquí, en C++. Ocultar un botón en el QML no es una protección.
#ifndef SESION_H
#define SESION_H

#include "BaseDatos.h"
#include "Registro.h"

enum class Permiso {
    Pilotar,                  // piloto: crear e iniciar misiones, mandar el dron, reconocer alarmas
    GestionarInspecciones,    // inspectora: crear inspecciones, dar acceso, hallazgos e informe
};

class Sesion : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString paso READ paso NOTIFY cambiada)       // "rol", "usuario", "contrasena" o "dentro"
    Q_PROPERTY(QString rol READ rol NOTIFY cambiada)         // "piloto", "inspector" o ""
    Q_PROPERTY(QString nombre READ nombre NOTIFY cambiada)   // vacío hasta que se entra
    Q_PROPERTY(QString error READ error NOTIFY cambiada)
    Q_PROPERTY(bool puedeCerrar READ puedeCerrar NOTIFY cambiada)
    Q_PROPERTY(QString motivoNoCerrar READ motivoNoCerrar NOTIFY cambiada)

public:
    Sesion(BaseDatos &db, Registro &registro, QObject *parent = nullptr);

    Q_INVOKABLE bool elegirRol(const QString &rol);
    Q_INVOKABLE bool comprobarUsuario(const QString &usuario);
    Q_INVOKABLE bool entrar(const QString &contrasena);
    Q_INVOKABLE void atras();
    // Regla común de los formularios: con el campo vacío, el botón principal sale deshabilitado (fallo 8).
    Q_INVOKABLE QString falta(const QString &texto) const;
    Q_INVOKABLE bool cerrar();

    QString paso() const { return m_paso; }
    QString rol() const { return m_rol; }
    QString nombre() const { return m_nombre; }
    QString error() const { return m_error; }
    bool puedeCerrar() const { return m_paso == "dentro" && m_motivoNoCerrar.isEmpty(); }
    QString motivoNoCerrar() const { return m_motivoNoCerrar; }

    int usuarioId() const { return m_paso == "dentro" ? m_usuarioId : 0; }
    bool puede(Permiso permiso) const;
    void bloquearCierre(const QString &motivo);   // lo llama Vuelo. Vacío = se puede cerrar

    // Alta de un usuario. La usan los datos de ejemplo y las pruebas. No hay pantalla diseñada.
    static bool darDeAlta(BaseDatos &db, const QString &usuario, const QString &nombre,
                          const QString &rol, const QString &contrasena, int iteraciones);

signals:
    void cambiada();
    void entrada();   // se ha entrado o se ha salido: las listas cambian de dueño

private:
    bool fallo(const QString &mensaje);

    BaseDatos &m_db;
    Registro &m_registro;
    QString m_paso = "rol";
    QString m_rol;
    QString m_nombre;
    QString m_error;
    QString m_motivoNoCerrar;
    int m_usuarioId = 0;
};

#endif
