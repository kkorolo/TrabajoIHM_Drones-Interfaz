// Inspecciones.h · «Inspecciones» (pantalla 11) y «Nueva inspección» (pantalla 12). Son de la inspectora.
// Cada inspección lleva su misión. El piloto la ve cuando se le da acceso.
#ifndef INSPECCIONES_H
#define INSPECCIONES_H

#include "Gestor.h"

class Inspecciones : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(ListaDatos *lista READ lista CONSTANT)
    Q_PROPERTY(ListaDatos *pendientes READ pendientes CONSTANT)        // «Trabajo pendiente» de Inicio (F10)
    Q_PROPERTY(QString filtroEstado READ filtroEstado NOTIFY cambiado)
    Q_PROPERTY(QVariantMap vacio READ vacio NOTIFY cambiado)
    Q_PROPERTY(QStringList sectores READ sectores NOTIFY cambiado)

public:
    Inspecciones(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent = nullptr);

    Q_INVOKABLE void filtrar(const QString &estado);                   // "" = todas
    Q_INVOKABLE QString falta(const QString &nombre, const QString &sector, const QString &fecha, bool hayRuta) const;
    // Lo que está mal en cada casilla, para enseñar todos los errores a la vez, como en F03-NX (fallo 31).
    // id: la inspección que se está cambiando, o 0 si es nueva. Vacío = bien.
    Q_INVOKABLE QString errorNombre(int id, const QString &nombre) const;
    Q_INVOKABLE QString errorFecha(int id, const QString &fecha) const;
    // Lo mismo que se mira al guardar, menos la ruta. Se llama antes de tocar nada.
    bool comprobar(int id, const QString &nombre, const QString &sector, const QString &fecha);
    // rutaId: una plantilla o la ruta que se acaba de dibujar en el Planificador.
    int crear(const QString &nombre, const QString &sector, const QString &fecha,
                          const QString &elementos, int rutaId);       // id, o 0 si hay error
    bool editar(int id, const QString &nombre, const QString &sector, const QString &fecha,
                            const QString &elementos, int rutaId);
    Q_INVOKABLE bool cambiarEstado(int id, const QString &estado);     // En curso → Completada o Pendiente

    ListaDatos *lista() { return &m_lista; }
    ListaDatos *pendientes() { return &m_pendientes; }
    QVariantMap vacio() const { return m_vacio; }
    QVariantMap datos(int id) const;   // lo que va en el formulario al abrirla
    QString filtroEstado() const { return m_filtroEstado; }
    QStringList sectores() const;

signals:
    void cambiado();

private:
    void recargar();
    QString pilotosConAcceso(int id) const;
    QString pilotosQueVolaron(int id) const;
    bool validar(int id, const QString &nombre, const QString &sector, const QString &fecha, QDate &dia);
    int rutaPropia(int rutaId, const QString &nombre);

    ListaDatos m_lista;
    ListaDatos m_pendientes;
    QVariantMap m_vacio;
    QString m_filtroEstado;
};

#endif
