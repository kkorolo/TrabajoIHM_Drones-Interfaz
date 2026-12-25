// Estacion.h · crea la base y todas las clases de la lógica, las conecta y se las enseña al QML.
// main.cpp y las pruebas usan esta misma clase: lo que se prueba es lo que se ejecuta.
#ifndef ESTACION_H
#define ESTACION_H

#include "Accesos.h"
#include "Alarmas.h"
#include "Asistente.h"
#include "Aviso.h"
#include "BaseDatos.h"
#include "FuenteDron.h"
#include "Hallazgos.h"
#include "Historicos.h"
#include "Informes.h"
#include "Inspecciones.h"
#include "Mapas.h"
#include "Misiones.h"
#include "Navegacion.h"
#include "Planificador.h"
#include "Prevuelo.h"
#include "Registro.h"
#include "Sesion.h"
#include "Simulacion.h"
#include "Tablero.h"
#include "Umbrales.h"
#include "Vuelo.h"

#include <QElapsedTimer>
#include <QLockFile>
#include <QTimer>

#include <memory>

class Estacion : public QObject
{
    Q_OBJECT
    std::unique_ptr<BaseDatos> m_base;   // la primera: se destruye la última, cuando ya nadie la usa

public:
    // Devuelve nullptr si la base no se puede abrir, y el motivo en error.
    // carpetaDatos: base, fotos y mapas. carpetaSalida: informes y registros que se lleva la persona.
    static std::unique_ptr<Estacion> crear(const QString &carpetaDatos, const QString &carpetaSalida,
                                           FuenteDron &fuente, bool demostracion, QString &error,
                                           int iteraciones = Umbrales::ITERACIONES_PBKDF2);

    void registrarEnQml();      // import Estacion 1.0
    void ponerEnMarcha();       // relojes de verdad. Las pruebas no lo llaman
    void pasarTiempo(double segundos);
    void mirarOtrasVentanas();

    BaseDatos &db;
    Registro registro;
    Sesion sesion;
    Misiones misiones;
    Accesos accesos;
    Inspecciones inspecciones;
    Planificador planificador;
    Vuelo vuelo;
    Alarmas alarmas;
    Asistente asistente;
    Prevuelo prevuelo;
    Simulacion simulacion;
    Hallazgos hallazgos;
    Informes informes;
    Historicos historicos;
    Tablero tablero;
    Mapas mapas;
    Navegacion navegacion;
    Aviso aviso;

    // true: el dron lo lleva otra ventana de la estación (la del piloto). Aquí solo se puede mirar.
    bool soloLectura() const { return !m_cerrojo.isLocked(); }

private:
    Estacion(std::unique_ptr<BaseDatos> base, const QString &carpetaDatos, const QString &carpetaSalida,
             FuenteDron &fuente, bool demostracion);

    QTimer m_reloj;
    QElapsedTimer m_cronometro;
    double m_desdeCaducidad = 0;
    void revisarAviso();
    QStringList m_visto;                // pantalla, panel y alarmas la última vez: si cambian, el aviso se quita
    int m_ultimoEvento = 0;             // para ver si otra ventana ha escrito algo
    QLockFile m_cerrojo;                // una sola ventana lleva el dron
};

#endif
