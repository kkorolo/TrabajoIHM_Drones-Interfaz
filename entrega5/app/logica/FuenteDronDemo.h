// FuenteDronDemo.h · PROVISIONAL. Dron de mentira, hecho por el grupo, para poder probar la aplicación.
// NO es el simulador del profesor ni imita su interfaz. Se quita cuando llegue el de verdad.
//
// El dron se mueve por la ruta y todos los datos salen de ese movimiento (D11).
// La única parte al azar es una variación pequeña con semilla fija: la demostración sale siempre igual.
#ifndef FUENTEDRONDEMO_H
#define FUENTEDRONDEMO_H

#include "FuenteDron.h"

#include <QElapsedTimer>
#include <QRandomGenerator>
#include <QSet>
#include <QTimer>

class FuenteDronDemo : public FuenteDron
{
    Q_OBJECT
public:
    explicit FuenteDronDemo(QObject *parent = nullptr);

    void ponerEnMarcha();              // mueve el dron 10 veces por segundo con el tiempo real
    void avanzar(double segundos);     // un paso. Las pruebas lo llaman a mano, sin esperar

    void iniciarMision(const PlanVuelo &plan) override;
    void hover() override;
    void pasarAManual() override;
    void volverACasa() override;
    void irYAterrizar(const Punto &destino) override;
    void aterrizarAqui() override;
    void volverARuta(const Punto &destino) override;

    void prepararOtroVuelo() override;

    QList<Fallo> fallosPosibles() const override;
    QList<Fallo> fallosActivos() const override { return m_fallos.values(); }
    void provocar(Fallo fallo, bool activo) override;
    void todoNormal() override;

private:
    bool tiene(Fallo f) const { return m_fallos.contains(f); }
    bool volando() const;
    double viento() const;
    double consumoHastaCasa() const;
    QList<Punto> camino() const;       // casa, waypoints y casa
    void nuevaOrden(EstadoDron estado, const Punto &destino);
    Punto puntoFueraDeZona() const;
    Punto puntoFueraDeRuta() const;
    bool irHacia(const Punto &destino, double segundos, double velocidadMaxima);   // true al llegar
    void cambiarAltitud(double objetivo, double segundos);
    void emitir();
    void hacerFoto();
    void quitarCorregidos();

    QTimer m_reloj;
    QElapsedTimer m_cronometro;
    QRandomGenerator m_azar;
    PlanVuelo m_plan;
    QSet<Fallo> m_fallos;
    bool m_corrigiendo = false;  // el dron ya obedece una orden, pero la situación sigue hasta que llega

    EstadoDron m_estado = EstadoDron::EnTierra;
    Punto m_posicion;            // alt = altitud actual
    Punto m_destino;             // de la orden o del fallo que lo saca de su sitio
    int m_siguiente = 0;         // waypoint al que va
    bool m_esperando = false;    // ruta terminada y el dron ya en casa, parado en hover hasta que mande el piloto
    double m_velocidad = 0;
    double m_rumbo = 0;
    double m_bateria = 100;      // %
    double m_bateriaAntes = 100; // la de antes del fallo, para «Todo normal»
    double m_sinEnlace = 0;      // segundos
    double m_paraFoto = -1;      // segundos hasta la foto. Negativo = no hay ninguna pendiente
    int m_fotos = 0;
    Telemetria m_ultima;         // lo último enviado
};

#endif
