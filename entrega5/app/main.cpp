// Estación de tierra del dron. Arranca la lógica en C++ y carga la interfaz QML.
// Opciones:  --sin-demo         apaga el menú «Simulación»
//            --datos <carpeta>  usa otra carpeta de datos (para probar sin tocar la de siempre)
#include "Estacion.h"
#include "FuenteDronDemo.h"
#include "Sonido.h"

#include <QCommandLineParser>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QStandardPaths>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    app.setApplicationName("EstacionTierra");

    QCommandLineParser opciones;
    opciones.addHelpOption();
    opciones.addOption({"sin-demo", "Apaga el menú de simulación."});
    opciones.addOption({"datos", "Carpeta de datos.", "carpeta"});
    opciones.process(app);

    const QString datos = opciones.isSet("datos")
                              ? opciones.value("datos")
                              : QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    const QString salida = opciones.isSet("datos")
                               ? datos + "/salida"
                               : QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation) + "/EstacionTierra";

    // PROVISIONAL. Cuando llegue el simulador del profesor, se cambia solo esta línea por su adaptador.
    FuenteDronDemo fuente;

    QString error;
    const auto estacion = Estacion::crear(datos, salida, fuente, !opciones.isSet("sin-demo"), error);
    if (!estacion) {
        qCritical("%s", qPrintable(error));
        return 1;
    }
    estacion->registrarEnQml();
    Sonido sonido(estacion->alarmas);

    QQmlApplicationEngine motor;
    motor.load(QUrl("qrc:/Main.qml"));
    if (motor.rootObjects().isEmpty())
        return 1;

    fuente.ponerEnMarcha();
    estacion->ponerEnMarcha();
    return app.exec();
}
