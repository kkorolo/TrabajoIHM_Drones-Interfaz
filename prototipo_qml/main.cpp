// Prototipo navegable de la entrega 4. No tiene lógica en C++.
// Solo arranca QML y registra dos singletons:
//   Theme: colores y tamaños de letra.
//   Nav: la pantalla actual y la navegación entre pantallas.
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QtQml>

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);

    // Los singletons se registran desde C++ para no necesitar un archivo qmldir.
    qmlRegisterSingletonType(QUrl(QStringLiteral("qrc:/Theme.qml")), "Prototipo", 1, 0, "Theme");
    qmlRegisterSingletonType(QUrl(QStringLiteral("qrc:/Nav.qml")), "Prototipo", 1, 0, "Nav");

    QQmlApplicationEngine engine;
    engine.load(QUrl(QStringLiteral("qrc:/Main.qml")));
    if (engine.rootObjects().isEmpty())
        return -1;

    return app.exec();
}
