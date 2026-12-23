// Misiones.h · «Elegir misión» (pantalla 3) y «Nueva misión». Son del piloto.
// La lista junta las misiones que ha creado él y las inspecciones a las que le han dado acceso (D14).
#ifndef MISIONES_H
#define MISIONES_H

#include "Gestor.h"

class Misiones : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(ListaDatos *lista READ lista CONSTANT)
    Q_PROPERTY(ListaDatos *drones READ drones CONSTANT)
    Q_PROPERTY(QString filtroEstado READ filtroEstado NOTIFY cambiado)
    Q_PROPERTY(int filtroDron READ filtroDron NOTIFY cambiado)
    Q_PROPERTY(QVariantMap vacio READ vacio NOTIFY cambiado)           // qué se lee si no hay filas
    Q_PROPERTY(QVariantMap siguiente READ siguiente NOTIFY cambiado)   // tarjeta de «Inicio». Vacía si no hay

public:
    Misiones(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent = nullptr);

    Q_INVOKABLE void filtrar(const QString &estado, int dronId);       // "" y 0 = todas
    Q_INVOKABLE QString falta(const QString &nombre, int dronId, const QString &fecha,
                              bool hayRuta = true) const;
    // Lo que está mal en cada casilla, para enseñar los dos errores a la vez (F03-NX). Vacío = bien.
    Q_INVOKABLE QString errorNombre(const QString &nombre) const;
    Q_INVOKABLE QString errorFecha(const QString &fecha) const;
    // Nace sin ruta, para «Dibujar en el mapa». Con ruta ya elegida se usa Planificador::crearMision.
    Q_INVOKABLE int crear(const QString &nombre, int dronId, const QString &fecha);   // id, o 0 si hay error
    Q_INVOKABLE bool editar(int id, const QString &nombre, int dronId, const QString &fecha);

    // "" si el piloto que ha entrado puede abrir la misión. Si no, el motivo.
    QString motivoNoAbrir(int misionId) const;

    ListaDatos *lista() { return &m_lista; }
    ListaDatos *drones() { return &m_drones; }
    QString filtroEstado() const { return m_filtroEstado; }
    QVariantMap vacio() const { return m_vacio; }
    QVariantMap ficha(int misionId) const;   // la fila de una misión, aunque no se vea en la lista
    int filtroDron() const { return m_filtroDron; }
    QVariantMap siguiente() const { return m_siguiente; }

signals:
    void cambiado();

private:
    void recargar();
    QList<QVariantMap> consultar() const;
    bool validar(int id, const QString &nombre, int dronId, const QString &fecha, QDate &dia);

    ListaDatos m_lista;
    ListaDatos m_drones;
    QVariantMap m_siguiente;
    QVariantMap m_vacio;
    QString m_filtroEstado;
    int m_filtroDron = 0;
};

#endif
