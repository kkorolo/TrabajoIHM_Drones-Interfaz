#include "Bateria.h"

#include "BaseDatos.h"
#include "Umbrales.h"

namespace Bateria {

Dron leerDron(BaseDatos &db, int dronId)
{
    Dron dron;
    const auto filas = db.filas("SELECT autonomia_min, velocidad FROM drones WHERE id = ?", {dronId});
    if (!filas.isEmpty()) {
        dron.autonomiaMin = filas.first()["autonomia_min"].toDouble();
        dron.velocidad = filas.first()["velocidad"].toDouble();
    }
    return dron;
}

double porcentaje(double autonomiaMin, const Dron &dron)
{
    if (dron.autonomiaMin <= 0)
        return 0;
    return qBound(0.0, autonomiaMin / dron.autonomiaMin * 100.0, 100.0);
}

double minutos(double metros, double viento, const Dron &dron)
{
    // No se conoce la dirección del viento. Se supone el peor caso: viento de cara.
    const double velocidad = qMax(dron.velocidad - viento, Umbrales::VELOCIDAD_MINIMA);
    return metros / velocidad / 60.0;
}

double consumo(double metros, double viento, const Dron &dron)
{
    if (dron.autonomiaMin <= 0)
        return 100;
    return minutos(metros, viento, dron) / dron.autonomiaMin * 100.0;
}

double necesariaParaVolver(double metros, double viento, const Dron &dron)
{
    return consumo(metros, viento, dron) + Umbrales::RESERVA_BATERIA;
}

} // namespace Bateria
