// Accesos.h · «Dar acceso» (F11b y F11c). La inspectora elige a quién, con qué rol y hasta cuándo.
// Al llegar la hora, el sistema quita el acceso y lo anota.
#ifndef ACCESOS_H
#define ACCESOS_H

#include "Gestor.h"

#include <QDateTime>

class Accesos : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(ListaDatos *usuarios READ usuarios CONSTANT)            // los del rol elegido
    Q_PROPERTY(QString rol READ rol NOTIFY cambiado)
    // El usuario elegido. Siempre es uno de «usuarios», o 0. Así lo elegido y el resumen coinciden (fallo 32).
    Q_PROPERTY(int usuarioId READ usuarioId NOTIFY cambiado)
    Q_PROPERTY(QString usuario READ usuario NOTIFY cambiado)           // su nombre. Vacío = ninguno
    Q_PROPERTY(QStringList nombres READ nombres NOTIFY cambiado)       // los de «usuarios», para el desplegable
    Q_PROPERTY(QString concedido READ concedido NOTIFY cambiado)
    Q_PROPERTY(QVariantMap resumen READ resumen NOTIFY cambiado)       // paso 2. Vacío = nada que confirmar

public:
    Accesos(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent = nullptr);

    Q_INVOKABLE void empezar();                                        // al abrir el diálogo: piloto y el primero
    Q_INVOKABLE void elegirRol(const QString &rol);                    // "piloto" o "inspector"
    // Si el elegido no tiene el rol nuevo, se borra.
    Q_INVOKABLE bool elegirUsuario(int usuarioId);                     // solo uno de «usuarios»
    Q_INVOKABLE QString falta(int usuarioId, const QString &fecha, const QString &hora) const;
    // Paso 1: comprueba los datos y deja el resumen. Paso 2: confirmar o cancelar.
    Q_INVOKABLE bool preparar(int inspeccionId, int usuarioId, const QString &fecha, const QString &hora);
    Q_INVOKABLE bool confirmar();
    Q_INVOKABLE void cancelar();
    Q_INVOKABLE QVariantMap propuesta() const;                         // {fecha, hora} al abrir el diálogo
    Q_INVOKABLE QString plazo(const QString &fecha, const QString &hora) const;   // «Dentro de 72 h»

    // Quita los accesos que han llegado a su hora. Se llama cada segundo. Las pruebas adelantan la hora.
    void revisarCaducidad(const QDateTime &ahora = QDateTime::currentDateTime());

    ListaDatos *usuarios() { return &m_usuarios; }
    QString concedido() const { return m_concedido; }   // aviso para «Inspecciones» (F11d)
    QString rol() const { return m_rol; }
    int usuarioId() const { return m_usuarioId; }
    QString usuario() const;
    QStringList nombres() const { return m_usuarios.columna("nombre"); }
    QVariantMap resumen() const { return m_resumen; }

signals:
    void cambiado();

private:
    void recargar();

    ListaDatos m_usuarios;
    QString m_rol = "piloto";
    int m_usuarioId = 0;
    QVariantMap m_resumen;
    QString m_concedido;
};

#endif
