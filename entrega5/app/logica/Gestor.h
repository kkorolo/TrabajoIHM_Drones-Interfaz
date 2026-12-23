// Gestor.h · lo que comparten las clases que reciben órdenes del QML:
// la base, la sesión, el registro, el último error y la comprobación de permisos.
#ifndef GESTOR_H
#define GESTOR_H

#include "BaseDatos.h"
#include "Registro.h"
#include "Sesion.h"

class Gestor : public QObject
{
    Q_OBJECT
    Q_PROPERTY(QString error READ error NOTIFY errorCambiado)             // texto para la persona
    Q_PROPERTY(QString campoError READ campoError NOTIFY errorCambiado)   // campo donde se pinta. "" = general

public:
    Gestor(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent = nullptr);

    QString error() const { return m_error; }
    QString campoError() const { return m_campoError; }
    Q_INVOKABLE void borrarError();

signals:
    void errorCambiado();

protected:
    bool fallo(const QString &mensaje, const QString &campo = QString());   // guarda el error y devuelve false
    bool permitido(Permiso permiso);   // si no lo está, deja el error y lo anota en el registro

    // Fecha de un formulario: formato dd-mm-aaaa y no pasada. Deja el error en el campo «fecha».
    bool comprobarFecha(const QString &texto, QDate &fecha);

    BaseDatos &m_db;
    Sesion &m_sesion;
    Registro &m_registro;

private:
    QString m_error;
    QString m_campoError;
};

#endif
