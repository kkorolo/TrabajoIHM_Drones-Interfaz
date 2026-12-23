// Bateria.h · cuánta batería gasta un trayecto. Lo usan la planificación, el prevuelo y el vuelo,
// así que los tres dan siempre el mismo resultado.
#ifndef BATERIA_H
#define BATERIA_H

class BaseDatos;

struct Dron
{
    double autonomiaMin = 0;   // minutos de vuelo con la batería al 100 %
    double velocidad = 0;      // m/s de crucero
};

namespace Bateria {

Dron leerDron(BaseDatos &db, int dronId);

// El simulador da la autonomía en minutos, no el porcentaje (enunciado). Se calcula aquí.
double porcentaje(double autonomiaMin, const Dron &dron);

double minutos(double metros, double viento, const Dron &dron);
double consumo(double metros, double viento, const Dron &dron);             // %
double necesariaParaVolver(double metros, double viento, const Dron &dron); // %, con la reserva

} // namespace Bateria

#endif
