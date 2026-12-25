// Historicos.h · «Histórico de vuelos» (pantalla 9) e «Histórico de revisiones» (pantalla 16).
#ifndef HISTORICOS_H
#define HISTORICOS_H

#include "Gestor.h"

class Historicos : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(ListaDatos *vuelos READ vuelos CONSTANT)
    Q_PROPERTY(int filtroDron READ filtroDron NOTIFY cambiado)
    Q_PROPERTY(ListaDatos *revisiones READ revisiones CONSTANT)
    Q_PROPERTY(QString filtroEstado READ filtroEstado NOTIFY cambiado)
    Q_PROPERTY(QVariantMap vacioVuelos READ vacioVuelos NOTIFY cambiado)
    Q_PROPERTY(QVariantMap vacioRevisiones READ vacioRevisiones NOTIFY cambiado)
    Q_PROPERTY(QString filtroSector READ filtroSector NOTIFY cambiado)

public:
    Historicos(BaseDatos &db, Sesion &sesion, Registro &registro, QObject *parent = nullptr);

    Q_INVOKABLE void filtrarVuelos(int dronId);                                    // 0 = todos
    Q_INVOKABLE void filtrarRevisiones(const QString &estado, const QString &sector = QString());   // "" = todas
    Q_INVOKABLE QVariantList trayectoria(int vueloId) const;                       // camino volado
    Q_INVOKABLE QVariantList telemetria(int vueloId) const;                        // una muestra por segundo
    Q_INVOKABLE QVariantList alarmas(int vueloId) const;
    // Detalle de una alarma, para abrirla desde el registro (fallo 70). Vacío si no existe o no hay sesión.
    // codigo, prioridad, mensaje, causa, consecuencia, accion, fechaHora, hora, posicion, latitud, longitud,
    // reconocida_en, reconocida_por, resuelta_en, seguimiento, estado («Activa» o «Cerrada»), mision, dron, piloto y vuelo_id.
    // Ya escritos como se leen en F08-D: cuando, aparato, donde, reconocida y resuelta.
    Q_INVOKABLE QVariantMap alarma(int alarmaId) const;
    Q_INVOKABLE QVariantMap vuelo(int vueloId) const;                              // todo lo de F09-V

    ListaDatos *vuelos() { return &m_vuelos; }
    QVariantMap vacioVuelos() const { return m_vacioVuelos; }
    QVariantMap vacioRevisiones() const { return m_vacioRevisiones; }
    int filtroDron() const { return m_filtroDron; }
    ListaDatos *revisiones() { return &m_revisiones; }
    QString filtroEstado() const { return m_filtroEstado; }
    QString filtroSector() const { return m_filtroSector; }

signals:
    void cambiado();

private:
    void recargar();

    ListaDatos m_vuelos;
    ListaDatos m_revisiones;
    QVariantMap m_vacioVuelos, m_vacioRevisiones;
    int m_filtroDron = 0;
    QString m_filtroEstado;
    QString m_filtroSector;
};

#endif
