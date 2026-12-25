// Simulacion.h · menú «Simulación» (D8). Herramienta de la demostración, no es un mando del dron.
// Solo cambia los datos de la fuente. La alarma la detecta la clase Alarmas, igual que en un vuelo real.
#ifndef SIMULACION_H
#define SIMULACION_H

#include "FuenteDron.h"
#include "Gestor.h"
#include "Vuelo.h"

class Simulacion : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(bool encendida READ encendida CONSTANT)          // false: el menú no existe
    Q_PROPERTY(ListaDatos *situaciones READ situaciones CONSTANT)
    Q_PROPERTY(QString texto READ texto NOTIFY textoCambiado)   // el del botón: «Simulando: viento fuerte»

public:
    Simulacion(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, FuenteDron &fuente,
               bool encendida, QObject *parent = nullptr);

    Q_INVOKABLE bool pulsar(const QString &situacion);          // la provoca y quita la anterior. Si ya está, la quita
    Q_INVOKABLE bool todoNormal();

    bool encendida() const { return m_encendida; }
    ListaDatos *situaciones() { return &m_situaciones; }

    QString texto() const { return m_texto; }

signals:
    void textoCambiado();

private:
    void actualizar();
    void quitarFallos();
    bool enManual() const;            // el dron está siguiendo la ruta, que se sepa
    bool alcanza() const;             // la batería da para volver a casa
    QString motivoNo(const QList<Fallo> &fallos) const;
    QString actual() const;           // código de la situación que se está simulando

    Vuelo &m_vuelo;
    FuenteDron &m_fuente;
    const bool m_encendida;
    ListaDatos m_situaciones;
    QList<Fallo> m_fallosVistos;
    bool m_manualVisto = false;
    bool m_alcanzaVisto = true;
    QString m_elegida;                // la última que se ha pedido en el menú
    QString m_texto = "Simular situación";
};

#endif
