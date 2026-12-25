// FuenteDron.h · de dónde salen los datos del dron y a dónde van las órdenes.
// Es la única puerta entre la aplicación y el simulador. Para usar el simulador del profesor se escribe
// una clase hija que traduzca su interfaz a esta y se cambia una línea en main.cpp.
//
// Los datos son los del enunciado: posición, altitud, velocidad, rumbo, batería (tensión y autonomía),
// enlace, satélites y estado de la misión.
#ifndef FUENTEDRON_H
#define FUENTEDRON_H

#include "Geo.h"

#include <QImage>
#include <QObject>

enum class EstadoDron {
    EnTierra,          // antes de despegar
    EnVuelo,           // lo lleva el piloto con la emisora (modo MANUAL)
    Hover,
    Regreso,           // va a casa o a un punto de emergencia y aterriza al llegar
    Aterrizando,
    Aterrizado,
    VolviendoRuta,     // vuelve al punto más cercano de la ruta y sigue
};

struct Telemetria
{
    double latitud = 0;
    double longitud = 0;
    double altitud = 0;       // m
    double velocidad = 0;     // m/s
    double rumbo = 0;         // grados
    double tension = 0;       // V
    double autonomia = 0;     // minutos que quedan
    double enlace = 0;        // %. 0 = enlace perdido
    int satelites = 0;
    EstadoDron estado = EstadoDron::EnTierra;
    // [Por confirmar] El enunciado nombra el fallo «viento fuerte», pero no un dato de viento.
    double viento = 0;        // m/s
};

struct PlanVuelo
{
    Punto casa;               // donde despega y a donde vuelve
    QList<Punto> ruta;        // waypoints
    QList<Punto> geovalla;
};

// Situaciones que se pueden provocar en la demostración (D8).
enum class Fallo { BateriaBaja, BateriaNoAlcanza, Enlace, Gps, Viento, Geovalla, Ruta, Altitud };

class FuenteDron : public QObject
{
    Q_OBJECT
public:
    explicit FuenteDron(QObject *parent = nullptr) : QObject(parent) {}

    // Órdenes. No devuelven nada: el resultado se ve en el estado de la telemetría siguiente.
    // [Por confirmar] El enunciado no dice qué órdenes acepta el simulador.
    virtual void iniciarMision(const PlanVuelo &plan) = 0;
    virtual void hover() = 0;
    virtual void pasarAManual() = 0;                    // sigue la ruta con la emisora
    virtual void volverACasa() = 0;
    virtual void irYAterrizar(const Punto &destino) = 0;
    virtual void aterrizarAqui() = 0;
    virtual void volverARuta(const Punto &destino) = 0;

    // Vuelo cerrado: se deja el dron listo para el siguiente (batería cargada). Si no se puede, no hace nada.
    virtual void prepararOtroVuelo() {}

    // Fallos. Cada fuente dice cuáles sabe provocar. El menú deshabilita los demás.
    virtual QList<Fallo> fallosPosibles() const { return {}; }
    virtual QList<Fallo> fallosActivos() const { return {}; }
    virtual void provocar(Fallo fallo, bool activo) { Q_UNUSED(fallo) Q_UNUSED(activo) }
    // «Todo normal»: quita los fallos y devuelve la batería. Quitar uno solo no la devuelve en vuelo (D45).
    virtual void todoNormal()
    {
        const auto activos = fallosActivos();
        for (Fallo f : activos)
            provocar(f, false);
    }

signals:
    void datos(const Telemetria &telemetria);
    // Foto que acaba de hacer la cámara. [Por confirmar] No se sabe si el simulador del profesor da fotos.
    // rotulo: lo que se lee debajo de la foto.
    void foto(const QImage &imagen, const QString &rotulo);
};

#endif
