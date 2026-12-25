#include "Estacion.h"

#include "DatosEjemplo.h"
#include "MapaVista.h"
#include "Rotulos.h"

#include <QFontDatabase>

#include <QDir>
#include <QtQml>

std::unique_ptr<Estacion> Estacion::crear(const QString &carpetaDatos, const QString &carpetaSalida,
                                          FuenteDron &fuente, bool demostracion, QString &error, int iteraciones)
{
    QDir().mkpath(carpetaDatos);
    auto base = std::make_unique<BaseDatos>();
    if (!base->abrir(carpetaDatos + "/estacion.sqlite") || !DatosEjemplo::crear(*base, carpetaDatos + "/fotos", iteraciones)) {
        error = base->error().isEmpty() ? "No se han podido crear los datos de ejemplo." : base->error();
        return nullptr;
    }
    // El constructor es privado, por eso no se puede usar make_unique.
    return std::unique_ptr<Estacion>(new Estacion(std::move(base), carpetaDatos, carpetaSalida, fuente, demostracion));
}

Estacion::Estacion(std::unique_ptr<BaseDatos> base, const QString &carpetaDatos, const QString &carpetaSalida,
                   FuenteDron &fuente, bool demostracion)
    : m_base(std::move(base)),
      db(*m_base),
      registro(db, carpetaSalida + "/Registros"),
      sesion(db, registro),
      misiones(db, sesion, registro),
      accesos(db, sesion, registro),
      inspecciones(db, sesion, registro),
      planificador(db, sesion, registro, misiones, carpetaDatos + "/mapas"),
      vuelo(db, sesion, registro, misiones, fuente, carpetaDatos + "/fotos"),
      alarmas(db, sesion, registro, vuelo),
      asistente(db, sesion, registro, vuelo, alarmas),
      prevuelo(db, sesion, registro, misiones, vuelo),
      simulacion(db, sesion, registro, vuelo, fuente, demostracion),
      hallazgos(db, sesion, registro, carpetaDatos + "/fotos"),
      informes(db, sesion, registro, carpetaDatos + "/fotos", carpetaSalida + "/Informes"),
      historicos(db, sesion, registro),
      tablero(db, sesion, registro, vuelo, alarmas, asistente, carpetaDatos + "/fotos", carpetaDatos + "/mapas"),
      mapas(db, sesion, registro, planificador, carpetaDatos + "/teselas"),
      navegacion(db, sesion, registro, misiones, inspecciones, planificador, mapas, prevuelo, vuelo, alarmas, tablero,
                 hallazgos, informes),
      m_cerrojo(carpetaDatos + "/estacion.lock")
{
    // Dos ventanas con los mismos datos: la primera lleva el dron. La segunda sirve para que la inspectora
    // siga el vuelo (F13). Nuevo respecto a las prácticas: QLockFile es un archivo que solo puede tener un programa.
    m_cerrojo.setStaleLockTime(0);
    if (m_cerrojo.tryLock(0))
        vuelo.cerrarVuelosSinTerminar();
    else
        vuelo.ponerSoloLectura(true);
    connect(&hallazgos, &Hallazgos::contenidoCambiado, &informes, &Informes::contenidoCambiado);
    connect(&m_reloj, &QTimer::timeout, this, [this] { pasarTiempo(m_cronometro.restart() / 1000.0); });
    connect(&navegacion, &Navegacion::cambiada, this, &Estacion::revisarAviso);
    connect(&asistente, &Asistente::cambiado, this, &Estacion::revisarAviso);
    // Accesos que caducaron con el programa cerrado.
    accesos.revisarCaducidad();
    if (db.valor("SELECT COUNT(*) FROM eventos").toInt() == 0)
        registro.anotar("Sistema", "Información", "Base de datos creada", "", true);
}

// El aviso de un botón deshabilitado se quita al cambiar de pantalla, al abrir o cerrar el panel y al saltar o
// cerrarse una alarma (fallo 81).
void Estacion::revisarAviso()
{
    QStringList ahora = {navegacion.pagina(), asistente.tipo().isEmpty() ? "" : "panel"};
    QStringList codigos = alarmas.lista()->columna("codigo");
    codigos.sort();                          // reconocerlas cambia el orden, pero no cuáles hay
    ahora << codigos;
    if (ahora == m_visto)
        return;
    m_visto = ahora;
    aviso.quitar();
}

void Estacion::ponerEnMarcha()
{
    m_cronometro.start();
    m_reloj.start(100);
}

void Estacion::pasarTiempo(double segundos)
{
    vuelo.pasarTiempo(segundos);
    tablero.pasarTiempo(segundos);
    asistente.pasarTiempo(segundos);
    navegacion.pasarTiempo(segundos);
    informes.pasarTiempo(segundos);
    aviso.pasarTiempo(segundos);
    m_desdeCaducidad += segundos;
    if (m_desdeCaducidad >= 1) {
        m_desdeCaducidad = 0;
        accesos.revisarCaducidad();
        mirarOtrasVentanas();
        if (navegacion.pagina() == "prevuelo")
            prevuelo.revisar();
    }
}

// Lo que hace la otra ventana se ve en esta sin reiniciar (D16).
void Estacion::mirarOtrasVentanas()
{
    const int ultimo = db.valor("SELECT MAX(id) FROM eventos").toInt();
    if (ultimo == m_ultimoEvento)
        return;
    m_ultimoEvento = ultimo;
    db.avisar();
}

void Estacion::registrarEnQml()
{
    // Nuevo respecto a las prácticas: qmlRegisterSingletonInstance da al QML un objeto que ya existe en C++.
    const char *modulo = "Estacion";
    // La letra del diseño va dentro del programa: se ve igual en un equipo que no la tenga instalada.
    for (const char *peso : {"Regular", "Medium", "SemiBold", "Bold"})
        QFontDatabase::addApplicationFont(QString(":/letra/Inter-%1.ttf").arg(peso));
    qmlRegisterAnonymousType<ListaDatos>(modulo, 1);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Registro", &registro);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Sesion", &sesion);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Misiones", &misiones);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Accesos", &accesos);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Inspecciones", &inspecciones);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Planificador", &planificador);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Prevuelo", &prevuelo);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Vuelo", &vuelo);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Alarmas", &alarmas);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Asistente", &asistente);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Simulacion", &simulacion);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Hallazgos", &hallazgos);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Informes", &informes);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Historicos", &historicos);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Tablero", &tablero);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Mapas", &mapas);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Navegacion", &navegacion);
    qmlRegisterSingletonInstance(modulo, 1, 0, "Aviso", &aviso);
    // El mapa no es un objeto que ya exista, sino un elemento que se usa en el QML como Rectangle o Text.
    qmlRegisterType<MapaVista>(modulo, 1, 0, "MapaVista");
    qmlRegisterType<Rotulos>(modulo, 1, 0, "Rotulos");
}
