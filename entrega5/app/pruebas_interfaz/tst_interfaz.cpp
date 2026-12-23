// Recorridos completos por la interfaz, con pulsaciones reales sobre la ventana.
// Si existe la variable de entorno CAPTURAS, guarda en esa carpeta una imagen de cada pantalla.
#include "Estacion.h"
#include "Formato.h"
#include "FuenteDronDemo.h"

#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQuickItem>
#include <QQuickWindow>
#include <QTemporaryDir>
#include <QtTest>

static QStringList avisosQml;      // cualquier aviso del QML hace fallar la prueba
static QtMessageHandler anterior = nullptr;
static void apuntar(QtMsgType tipo, const QMessageLogContext &contexto, const QString &texto)
{
    if (tipo != QtDebugMsg && tipo != QtInfoMsg && texto.contains(".qml"))
        avisosQml << texto;
    anterior(tipo, contexto, texto);
}

static QString dentroDe(int dias) { return QDate::currentDate().addDays(dias).toString("dd-MM-yyyy"); }

// La aplicación entera, con su base de datos en una carpeta temporal.
struct Programa
{
    QTemporaryDir carpeta;
    FuenteDronDemo dron;
    std::unique_ptr<Estacion> e;
    std::unique_ptr<QQmlApplicationEngine> motor;
    QQuickWindow *ventana = nullptr;

    Programa()
    {
        QString error;
        const QString datos = qEnvironmentVariable("DATOS", carpeta.path() + "/datos");   // DATOS: otra carpeta
        e = Estacion::crear(datos, carpeta.path() + "/salida", dron, true, error, 1000);
        if (!e)
            qFatal("%s", qPrintable(error));
        e->registrarEnQml();
        motor = std::make_unique<QQmlApplicationEngine>();
        motor->load(QUrl("qrc:/Main.qml"));
        if (motor->rootObjects().isEmpty())
            qFatal("No se carga Main.qml");
        ventana = qobject_cast<QQuickWindow *>(motor->rootObjects().first());
        ventana->requestActivate();
        (void)QTest::qWaitForWindowExposed(ventana);
        pasar(0.2);
    }
    ~Programa() { motor.reset(); }

    // Hace pasar el tiempo del dron y de la lógica sin esperar.
    void pasar(double segundos)
    {
        for (int i = 0; i < qRound(segundos * 10); ++i) {
            dron.avanzar(0.1);
            e->pasarTiempo(0.1);
        }
        QCoreApplication::processEvents();
    }
    template <typename F> bool hasta(F condicion, double maximo = 400)
    {
        for (double t = 0; t < maximo && !condicion(); t += 0.5)
            pasar(0.5);
        return condicion();
    }

    static QQuickItem *buscarEn(QQuickItem *raiz, const QString &nombre)
    {
        if (!raiz->isVisible())
            return nullptr;
        if (raiz->objectName() == nombre)
            return raiz;
        for (QQuickItem *hijo : raiz->childItems()) {
            if (QQuickItem *encontrado = buscarEn(hijo, nombre))
                return encontrado;
        }
        return nullptr;
    }
    // Todo lo que se ve ahora y tiene nombre
    static void nombres(QQuickItem *raiz, QStringList &lista)
    {
        if (!raiz->isVisible())
            return;
        if (!raiz->objectName().isEmpty())
            lista << raiz->objectName();
        for (QQuickItem *hijo : raiz->childItems())
            nombres(hijo, lista);
    }
    QQuickItem *buscar(const QString &nombre) const { return buscarEn(ventana->contentItem(), nombre); }

    static QQuickItem *porTexto(QQuickItem *raiz, const QString &texto)
    {
        if (!raiz->isVisible())
            return nullptr;
        const auto hijos = raiz->childItems();
        for (auto it = hijos.crbegin(); it != hijos.crend(); ++it) {      // primero lo que está encima
            if (QQuickItem *encontrado = porTexto(*it, texto))
                return encontrado;
        }
        return raiz->property("text").toString() == texto ? raiz : nullptr;
    }
    bool seLee(const QString &texto) const { return porTexto(ventana->contentItem(), texto) != nullptr; }

    void pulsarEn(QQuickItem *item, QPointF punto)
    {
        QTest::mouseClick(ventana, Qt::LeftButton, {}, item->mapToScene(punto).toPoint());
        QCoreApplication::processEvents();
    }
    // Pulsa el elemento con ese objectName o, si no hay, el texto que se lee.
    bool pulsar(const QString &nombre)
    {
        QTest::qWait(20);           // las filas y las listas se colocan justo antes de dibujarse
        QQuickItem *item = buscar(nombre);
        if (!item)
            item = porTexto(ventana->contentItem(), nombre);
        if (!item) {
            qWarning("No se ve «%s»", qPrintable(nombre));
            return false;
        }
        pulsarEn(item, {item->width() / 2, item->height() / 2});
        return true;
    }
    void arrastrar(const QString &nombre, QPoint cuanto)
    {
        QQuickItem *item = buscar(nombre);
        if (!item)
            qFatal("No se ve «%s»", qPrintable(nombre));
        const QPoint desde = item->mapToScene({item->width() / 2, item->height() / 2}).toPoint();
        QTest::mousePress(ventana, Qt::LeftButton, {}, desde);
        QTest::mouseMove(ventana, desde + cuanto / 2);
        QTest::mouseMove(ventana, desde + cuanto);
        QTest::mouseRelease(ventana, Qt::LeftButton, {}, desde + cuanto);
        QCoreApplication::processEvents();
    }
    void teclear(const QString &texto)
    {
        for (const QChar c : texto)
            QTest::sendKeyEvent(QTest::Click, ventana, Qt::Key_unknown, QString(c), Qt::NoModifier);
        QCoreApplication::processEvents();
    }
    bool escribir(const QString &campo, const QString &texto)
    {
        if (!pulsar(campo))
            return false;
        QTest::keyClick(ventana, Qt::Key_A, Qt::ControlModifier);
        teclear(texto);
        return true;
    }
    void entrar(const QString &rol, const QString &usuario, const QString &clave)
    {
        pulsar("rol_" + rol);
        teclear(usuario);
        pulsar("continuar");
        teclear(clave);
        pulsar("continuar");
    }
    void piloto() { entrar("piloto", "javier", "piloto-2026"); }
    void inspectora() { entrar("inspector", "elena", "inspectora-2026"); }

    // Empieza la misión de ejemplo sin pasar por sus pantallas, que tienen su propia prueba.
    void despegar(double segundos, const QString &mision = "Misión de ejemplo")
    {
        e->db.ejecutar("INSERT INTO mapas_offline (nombre, norte, sur, este, oeste, zoom, fecha)"
                       " VALUES ('Zona', 39.50, 39.42, -0.30, -0.39, 17, '2026-12-17')");
        const int id = e->db.valor("SELECT id FROM misiones WHERE nombre = ?", {mision}).toInt();
        QVERIFY2(e->prevuelo.comprobar(id) && e->prevuelo.pedirInicio() && e->prevuelo.confirmarInicio(),
                 qPrintable(e->prevuelo.consejo()));
        pasar(segundos);
    }

    // Rectángulo de un elemento en la ventana
    static QRectF enVentana(QQuickItem *item) { return item->mapRectToScene(item->boundingRect()); }
    QRectF deTexto(const QString &texto) const
    {
        QQuickItem *item = porTexto(ventana->contentItem(), texto);
        if (!item)
            qWarning("No se lee «%s»", qPrintable(texto));
        return item ? enVentana(item) : QRectF();
    }
    // Una inspección pendiente, «Peñaltar», con la ruta de la plantilla. Para la inspectora.
    int inspeccionPendiente()
    {
        e->navegacion.nuevaInspeccion();
        e->planificador.cargarRuta(e->planificador.plantillas()->fila(0)["id"].toInt());
        e->navegacion.guardarInspeccion({{"nombre", "Peñaltar"}, {"sector", "Tramo 3"},
                                         {"fecha", dentroDe(1)}, {"elementos", ""}});
        return e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Peñaltar'").toInt();
    }

    void captura(const QString &nombre)
    {
        const QString destino = qEnvironmentVariable("CAPTURAS");
        if (destino.isEmpty())
            return;
        QDir().mkpath(destino);
        QTest::qWait(60);
        ventana->grabWindow().save(destino + "/" + nombre + ".png");
    }
};

class PruebasInterfaz : public QObject
{
    Q_OBJECT
private slots:
    void init() { avisosQml.clear(); }
    void cleanup() { QCOMPARE(avisosQml, QStringList()); }

    // ── Acceso ────────────────────────────────────────────

    void accesoCorrectoYErroneo()
    {
        Programa p;
        p.captura("F01");
        QVERIFY(!p.buscar("campoAcceso"));                   // primero, solo el rol
        QVERIFY(p.pulsar("rol_piloto"));
        QVERIFY(p.seLee("Usuario *"));
        QVERIFY(!p.seLee("Contraseña *"));
        p.captura("F01-U");
        p.teclear("javi");
        QVERIFY(p.pulsar("continuar"));
        QVERIFY(p.seLee("No hay ningún piloto con ese usuario.\nRevíselo o vuelva atrás para cambiar de rol."));
        QVERIFY(!p.seLee("Contraseña *"));
        p.captura("F01-UX");
        QVERIFY(p.escribir("campoAcceso", "javier"));
        QTest::keyClick(p.ventana, Qt::Key_Return);          // Intro hace lo mismo que «Continuar»
        QVERIFY(p.seLee("Entra como piloto: javier"));
        p.teclear("mala");
        QVERIFY(p.pulsar("continuar"));
        QVERIFY(p.seLee("La contraseña no es correcta. Escríbala otra vez."));
        p.captura("F01-PX");
        p.teclear("piloto-2026");
        QVERIFY(!p.seLee("La contraseña no es correcta. Escríbala otra vez."));     // al escribir, el error se va
        p.captura("F01-P");
        QVERIFY(p.pulsar("continuar"));
        QCOMPARE(p.e->navegacion.pagina(), "inicio");
        QVERIFY(p.seLee("Javier · Piloto"));
        p.captura("F02-V");
        QVERIFY(p.pulsar("salir"));
        QCOMPARE(p.e->navegacion.pagina(), "acceso");
        p.inspectora();
        QVERIFY(p.seLee("Elena · Inspectora"));
        QVERIFY(p.pulsar("Línea MT tramo 3"));
        p.captura("F10-S");
    }

    // ── Vuelo ─────────────────────────────────────────────

    void salirDeLaGeovallaYVolverALaRuta()
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("Vuelo"));
        QVERIFY(p.seLee("No hay ninguna misión en vuelo"));
        p.captura("F07-0");
        p.despegar(150);
        QCOMPARE(p.e->navegacion.pagina(), "vuelo");
        QVERIFY(p.seLee("Sin alarmas activas"));
        p.captura("F07a2");

        // El mapa se amplía, se arrastra y se centra.
        QQuickItem *mapa = p.buscar("mapaVuelo");
        const QPointF antes = p.buscar("waypoint_7")->position();
        QVERIFY(p.pulsar("acercar"));
        QVERIFY(p.buscar("waypoint_7")->position() != antes);
        QTest::mousePress(p.ventana, Qt::LeftButton, {}, mapa->mapToScene({300, 300}).toPoint());
        QTest::mouseMove(p.ventana, mapa->mapToScene({340, 320}).toPoint());
        QTest::mouseMove(p.ventana, mapa->mapToScene({400, 350}).toPoint());
        QTest::mouseRelease(p.ventana, Qt::LeftButton, {}, mapa->mapToScene({400, 350}).toPoint());
        QVERIFY(p.pulsar("centrar"));
        QVERIFY(p.pulsar("alejar"));

        QVERIFY(p.pulsar("simular"));
        p.captura("F07-D0");
        QVERIFY(p.pulsar("situacion_geovalla"));
        QVERIFY(!p.buscar("situacion_geovalla"));            // el menú se cierra solo
        QVERIFY(p.hasta([&] { return p.e->alarmas.fueraDeZona(); }, 60));
        p.pasar(1.5);
        QVERIFY(p.seLee("Fuera de la zona permitida"));      // la geovalla se pone roja
        QQuickItem *dron = p.buscar("dron");
        QVERIFY(dron->x() > 0 && dron->x() < p.buscar("mapaVuelo")->width());   // y el dron no se sale del mapa
        p.captura("F07-06a");
        QVERIFY(p.pulsar("reconocer"));
        p.captura("F07-06b");
        QVERIFY(p.pulsar("opcion_ruta"));
        QVERIFY(p.pulsar("botonAsistente"));
        QVERIFY(p.seLee("Confirmar vuelta a la ruta"));
        p.captura("F07-06c");
        QVERIFY(p.pulsar("confirmar"));
        p.pasar(2);
        QCOMPARE(p.e->vuelo.estado(), EstadoDron::VolviendoRuta);
        p.captura("F07-06d");
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 0 && p.e->vuelo.modo() == "MANUAL"; }, 120));
        QVERIFY(!p.buscar("botonAsistente"));
        p.captura("F07-06f");
        // La misión sigue por donde iba y termina la ruta.
        const int waypoint = p.e->vuelo.waypoint();
        QVERIFY(p.hasta([&] { return p.e->vuelo.waypoint() > waypoint; }));
        QVERIFY(p.hasta([&] { return p.e->vuelo.rutaTerminada(); }));
    }

    void bateriaQueNoAlcanza()
    {
        Programa p;
        p.piloto();
        p.despegar(150);
        QVERIFY(p.pulsar("simular"));
        QVERIFY(p.pulsar("situacion_doble"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 2 && p.e->vuelo.estado() == EstadoDron::Hover; }, 60));
        QVERIFY(!p.e->sesion.puedeCerrar());
        QVERIFY(p.pulsar("salir"));                          // tachada: no hace nada
        QCOMPARE(p.e->navegacion.pagina(), "vuelo");
        p.captura("F07b");
        QVERIFY(p.pulsar("verAlarmas"));
        QVERIFY(p.seLee("Alarmas activas (2)"));
        p.captura("F07-2A");
        QVERIFY(p.pulsar("Inicio"));
        p.captura("F02-A0");
        QVERIFY(!p.buscar("nuevaMision")->isEnabled());
        QVERIFY(p.pulsar("volverAlVuelo"));
        QVERIFY(p.pulsar("reconocer"));
        p.captura("F07b2");
        QVERIFY(p.pulsar("verAlarmas"));
        QVERIFY(p.pulsar("reconocer_ALM-05"));
        p.captura("F07-2C");
        QVERIFY(p.pulsar("cerrarAlarmas"));
        QVERIFY(p.pulsar("botonAsistente"));
        p.captura("F07c");
        QVERIFY(p.pulsar("opcion_P2"));
        QVERIFY(p.pulsar("botonAsistente"));
        p.captura("F07d");
        QVERIFY(p.pulsar("confirmar"));
        p.pasar(3);
        p.captura("F07e");
        QVERIFY(p.hasta([&] { return p.e->vuelo.estado() == EstadoDron::Aterrizando; }));
        p.pasar(1);
        p.captura("F07e2");
        QVERIFY(p.hasta([&] { return p.e->vuelo.aterrizado(); }));
        p.captura("F07e3");
        QVERIFY(p.seLee("Terminar e ir a Inicio"));
        QVERIFY(p.pulsar("botonAsistente"));
        QCOMPARE(p.e->navegacion.pagina(), "inicio");
        QCOMPARE(p.e->historicos.vuelos()->fila(0)["estado"].toString(), "Interrumpido");
    }

    void lasDemasSituaciones()
    {
        Programa p;
        p.piloto();
        p.despegar(20);
        auto simular = [&](const QString &codigo, const QString &alarma) {
            return p.pulsar("simular") && p.pulsar("situacion_" + codigo)
                   && p.hasta([&] { return alarma.isEmpty() ? p.e->alarmas.cuenta() == 0 : p.e->alarmas.activa(alarma); }, 90);
        };
        QVERIFY(simular("ruta", "ALM-07"));
        p.captura("F07-07");
        QVERIFY(p.pulsar("reconocerBanda"));
        QVERIFY(p.pulsar("mando_ruta"));
        p.pasar(1);
        p.captura("F07-07v");
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 0 && p.e->vuelo.modo() == "MANUAL"; }, 120));
        QVERIFY(simular("viento", "ALM-05"));
        p.captura("F07-05");
        QVERIFY(simular("altitud", "ALM-08"));
        p.captura("F07-08");
        QVERIFY(simular("normal", ""));
        QVERIFY(simular("enlace", "ALM-03"));
        p.pasar(3);
        QVERIFY(p.seLee("Sin señal de vídeo"));
        p.captura("F07-03a");
        QVERIFY(p.pulsar("reconocer"));
        p.pasar(8);
        p.captura("F07-03b");
        QVERIFY(simular("enlace", ""));                      // otra vez el mismo: se recupera
        p.captura("F07-03c");
        QVERIFY(p.pulsar("opcion_manual"));
        p.pasar(2);
        QVERIFY(simular("gps", "ALM-04"));
        p.pasar(1);
        QVERIFY(p.pulsar("reconocer"));
        p.captura("F07-04b");
        QVERIFY(simular("gps", ""));
        p.pasar(1);

        // Mandos sin alarma
        if (p.e->vuelo.estado() == EstadoDron::Hover)
            QVERIFY(p.pulsar("mando_hover"));
        p.pasar(2);
        QVERIFY(p.pulsar("mando_hover"));
        p.pasar(1);
        p.captura("F07h");
        QVERIFY(p.seLee("Vídeo · Cámara fija"));             // se puso sola al volver a casa sin enlace
        QVERIFY(p.pulsar("camara"));
        QVERIFY(p.seLee("Vídeo · Cámara de grabación"));
        QVERIFY(p.pulsar("mando_aterrizar"));
        p.captura("F07d-S");
        QVERIFY(p.pulsar("volverAsistente"));                // «Cancelar»
        QVERIFY(p.pulsar("mando_casa"));
        p.pasar(2);
        p.captura("F07e-C");
        QVERIFY(p.hasta([&] { return p.e->vuelo.aterrizado(); }));
        QVERIFY(p.pulsar("botonAsistente"));
        QCOMPARE(p.e->navegacion.pagina(), "inicio");
    }

    // ── Fallos de la ronda 1 del probador (entrega5/revision/fallos.md) ──

    void terminarTrasPerderElEnlace()                        // fallo 1
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_enlace"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-03"); }, 10));
        // Nadie toca nada: el dron vuelve solo a casa y aterriza sin enlace.
        p.pasar(200);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_normal"));
        QVERIFY(p.hasta([&] { return p.e->vuelo.aterrizado() && !p.e->alarmas.activa("ALM-03"); }, 30));
        p.pasar(1);
        QVERIFY(p.seLee("Sin alarmas activas"));
        QVERIFY(p.seLee("Estado: aterrizado en casa"));      // fallo 15
        QVERIFY(p.seLee("Terminar e ir a Inicio"));
        QVERIFY(p.pulsar("botonAsistente"));
        QCOMPARE(p.e->navegacion.pagina(), "inicio");
        QVERIFY(!p.e->vuelo.enVuelo());
    }

    void soloUnReconocerEnLasAltas()                         // fallos 4 y 5
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_doble"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 2; }, 60));
        p.pasar(1);
        QVERIFY(p.buscar("reconocer"));                      // el del panel
        QVERIFY(!p.buscar("reconocerBanda"));                // la banda no lleva botón con una alta
        const qreal antes = p.buscar("verAlarmas")->x();
        QCOMPARE(antes, 1656.0);                             // F07b
        QVERIFY(p.pulsar("verAlarmas"));
        QVERIFY(!p.buscar("reconocer_ALM-01"));              // en la lista, la alta tampoco
        QVERIFY(!p.buscar("reconocer_ALM-05"));              // y la media espera a la alta
        QVERIFY(p.seLee("Se reconoce en el panel"));
        QVERIFY(p.seLee("Primero, la de prioridad alta"));
        QVERIFY(p.pulsar("reconocer"));
        QVERIFY(p.buscar("reconocer_ALM-05"));
        QVERIFY(!p.buscar("reconocerBanda"));
    }

    void laListaSeCierraSinAlarmas()                         // fallos 6 y 16
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_doble"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 2; }, 60));
        QVERIFY(p.pulsar("verAlarmas"));
        QVERIFY(p.seLee("Alarmas activas (2)"));
        QVERIFY(!p.buscar("tituloVideo"));
        QVERIFY(p.pulsar("reconocer"));
        QVERIFY(p.pulsar("reconocer_ALM-05"));
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_normal"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 0; }, 60));
        p.pasar(1);
        QVERIFY(!p.buscar("tituloAlarmas"));                 // se ha cerrado sola
        QVERIFY(p.buscar("tituloVideo"));                    // y vuelve el vídeo
        QVERIFY(p.seLee("Sin alarmas activas"));

        // Fallo 16: con la lista abierta y sin panel, la leyenda no tapa el rótulo de la geovalla.
        // Con una sola alarma no sale «Ver alarmas»: se abre la lista como lo haría el botón.
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_viento"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-05"); }, 60));
        p.buscar("pantalla")->property("item").value<QObject *>()->setProperty("listaAbierta", true);
        p.pasar(0.2);
        QVERIFY(p.buscar("tituloAlarmas"));
        QQuickItem *leyenda = p.buscar("leyendaMapa"), *geovalla = p.buscar("rotuloGeovalla");
        QVERIFY(leyenda && geovalla);
        QCOMPARE(p.buscar("mapaVuelo")->width(), 1344.0);
        const QRectF a = leyenda->mapRectToScene(leyenda->boundingRect());
        const QRectF b = geovalla->mapRectToScene(geovalla->boundingRect());
        QVERIFY2(!a.intersects(b), "La leyenda tapa el rótulo de la geovalla");
        p.captura("F07-lista-sin-panel");
    }

    void accesoConElCampoVacio()                             // fallo 8
    {
        Programa p;
        QVERIFY(p.pulsar("rol_piloto"));
        QVERIFY(!p.buscar("continuar")->isEnabled());        // sin usuario
        QVERIFY(p.seLee("Falta: usuario"));
        QTest::keyClick(p.ventana, Qt::Key_Return);          // Intro tampoco hace nada
        QCOMPARE(p.e->sesion.paso(), "usuario");
        QCOMPARE(p.e->sesion.error(), "");
        p.teclear("javier");
        QVERIFY(p.buscar("continuar")->isEnabled());
        QVERIFY(!p.buscar("faltaAcceso"));
        // Doble clic en «Continuar»: el segundo cae en «Entrar», que está deshabilitado sin contraseña.
        QVERIFY(p.pulsar("continuar"));
        QVERIFY(p.pulsar("continuar"));
        QCOMPARE(p.e->sesion.paso(), "contrasena");
        QCOMPARE(p.e->sesion.error(), "");                   // sin «Falta: contraseña» en rojo
        QVERIFY(!p.buscar("continuar")->isEnabled());
        QVERIFY(p.seLee("Falta: contraseña"));
        p.teclear("piloto-2026");
        QVERIFY(p.pulsar("continuar"));
        QCOMPARE(p.e->sesion.paso(), "dentro");
    }

    void laFotoSeVeEnElMapa()                                // fallo 9
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(!p.buscar("foto_1"));
        QVERIFY(p.pulsar("mando_hover"));
        p.pasar(4);
        QVERIFY(p.e->tablero.datos()["aviso"].toString().startsWith("Foto guardada · "));
        QQuickItem *foto = p.buscar("foto_1"), *dron = p.buscar("dron");
        QVERIFY(foto);
        const QPointF centro = foto->mapToScene({foto->width() / 2, foto->height() / 2});
        // Con el dron todavía encima, la marca va a su lado y no debajo, como en F07i (fallo 47)
        const QPointF d = dron->mapToScene({0, 0});
        QVERIFY(QLineF(centro, d).length() < 60);
        QVERIFY(!QRectF(d - QPointF(22, 22), QSizeF(44, 44)).intersects(Programa::enVentana(foto)));
        p.captura("F07i");
        QVERIFY(p.pulsar("mando_hover"));                    // el dron se va y la marca se queda
        p.pasar(5);
        QVERIFY(p.buscar("foto_1"));
        QVERIFY(QLineF(foto->mapToScene({12, 12}), dron->mapToScene({0, 0})).length() > 20);
    }

    void dobleClicEnHover()                                  // fallo 10 (D27)
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("mando_hover"));
        p.pasar(0.2);                                        // el dron contesta entre un clic y otro
        QVERIFY(p.pulsar("mando_hover"));
        p.pasar(1);
        QCOMPARE(p.e->vuelo.estado(), EstadoDron::Hover);    // el segundo clic no lo suelta
        QVERIFY(p.seLee("Salir de hover"));
    }

    // ── Fallos de la ronda 3 del probador ─────────────────

    void elRotuloDelDronNoTapaElDeLaGeovalla()               // fallo 11
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_geovalla"));
        int mirados = 0;
        for (int i = 0; i < 300 && !p.e->alarmas.activa("ALM-06"); ++i) {
            p.pasar(0.1);
            QQuickItem *dron = p.buscar("rotuloDron"), *geovalla = p.buscar("rotuloGeovalla");
            if (dron && geovalla) {
                ++mirados;
                QVERIFY2(!Programa::enVentana(dron).intersects(Programa::enVentana(geovalla)), "DRN-01 tapa la geovalla");
            }
        }
        p.pasar(2);
        QVERIFY(p.seLee("Fuera de la zona permitida"));
        QVERIFY(mirados > 10);
        QVERIFY(!Programa::enVentana(p.buscar("rotuloDron")).intersects(Programa::enVentana(p.buscar("rotuloGeovalla"))));
        p.captura("F07-06a-rotulos");
    }

    // ── Fallos de la ronda 4 del probador ─────────────────

    void elDronNoPisaElRotuloRojo()                          // fallo 11, F07-06a
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_geovalla"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.fueraDeZona(); }, 60));
        for (int i = 0; i < 20; ++i) {                       // parado fuera, en hover
            p.pasar(0.5);
            QQuickItem *dron = p.buscar("dron"), *geovalla = p.buscar("rotuloGeovalla");
            QVERIFY(dron && geovalla);
            const QPointF centro = dron->mapToScene({0, 0});
            const QRectF icono(centro.x() - 20, centro.y() - 20, 40, 40);
            QVERIFY2(!icono.intersects(Programa::enVentana(geovalla)), "el icono del dron pisa «Fuera de la zona permitida»");
            QVERIFY(!Programa::enVentana(p.buscar("rotuloDron")).intersects(Programa::enVentana(geovalla)));
        }
        QVERIFY(p.seLee("Fuera de la zona permitida"));
        p.captura("F07-06a-icono");
    }

    void elRotuloDelDronNoTapaUnWaypoint()                   // fallo 11, F07-03a
    {
        Programa p;
        p.piloto();
        p.despegar(40);
        auto mirar = [&](const char *cuando) {
            QQuickItem *rotulo = p.buscar("rotuloDron");
            QVERIFY(rotulo);
            for (int n = 1; n <= p.e->vuelo.totalWaypoints(); ++n) {
                QQuickItem *wp = p.buscar("waypoint_" + QString::number(n));
                QVERIFY(wp);
                QVERIFY2(!Programa::enVentana(rotulo).intersects(Programa::enVentana(wp)),
                         qPrintable(QString("%1: el rótulo del dron tapa el waypoint %2").arg(cuando).arg(n)));
            }
        };
        for (int i = 0; i < 120; ++i) {                      // vuelo normal por la mitad de la ruta: «DRN-01»
            mirar("en vuelo");
            p.pasar(0.5);
        }
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_enlace"));
        p.pasar(3);
        p.captura("F07-03a-rotulo");
        for (int i = 0; i < 12; ++i) {                       // «DRN-01 · hace 3 s» y siguientes
            mirar("sin enlace");
            p.pasar(0.5);
        }
    }

    void conUnaAlarmaNoQuedaLaLista()                        // fallo 46
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_doble"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 2; }, 60));
        QVERIFY(p.pulsar("verAlarmas"));
        QVERIFY(p.buscar("tituloAlarmas"));
        p.dron.provocar(Fallo::BateriaNoAlcanza, false);  // se va la alta y queda la media
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 1; }, 60));
        p.pasar(0.5);
        QVERIFY(!p.buscar("tituloAlarmas"));                 // la lista se cierra: vuelve el vídeo
        QVERIFY(p.buscar("tituloVideo"));
        QVERIFY(!p.buscar("reconocer_ALM-05"));              // un solo «Reconocer», el de la banda
        QVERIFY(p.buscar("reconocerBanda"));
    }

    // ── Fallos de la ronda 2 del probador ─────────────────

    void alFiltrarSeQuitaLaFilaElegida()                      // fallo 18
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("elegirMision"));
        QVERIFY(p.pulsar("Misión de ejemplo"));
        QVERIFY(p.buscar("accion_0"));
        QVERIFY(p.pulsar("filtro_En curso"));                // la lista se queda vacía
        QVERIFY(p.pulsar("filtro_Todas"));
        QVERIFY(!p.buscar("accion_0"));                      // ya no está elegida
        QVERIFY(!p.seLee("Acciones"));
        QVERIFY(p.seLee("Pulse una fila para ver lo que puede hacer"));
        QVERIFY(p.pulsar("salir"));
        p.inspectora();
        QVERIFY(p.pulsar("Inspecciones"));
        QVERIFY(p.pulsar("Línea MT tramo 3"));
        QVERIFY(p.buscar("accion_1"));
        QVERIFY(p.pulsar("filtro_Pendiente"));
        QVERIFY(p.pulsar("filtro_Todas"));
        QVERIFY(!p.buscar("accion_1"));
        QVERIFY(p.seLee("Pulse una fila para ver lo que puede hacer"));
    }

    void introHaceLoQueElBotonPrincipal()                     // fallos 19 y 30
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QTest::keyClick(p.ventana, Qt::Key_Return);          // con el botón deshabilitado no hace nada
        QCOMPARE(p.e->navegacion.pagina(), "misionNueva");
        QVERIFY(p.escribir("campoNombre", "Vuelta corta"));
        QVERIFY(p.escribir("campoFecha", dentroDe(1)));
        QTest::keyClick(p.ventana, Qt::Key_Return);          // en «Fecha»: «Guardar y preparar»
        QCOMPARE(p.e->navegacion.pagina(), "preparar");
        QVERIFY(p.pulsar("salir"));

        p.inspectora();
        const int id = p.inspeccionPendiente();
        QVERIFY(id > 0);
        QVERIFY(p.e->navegacion.abrirInspeccion(id));        // F12-PE
        QVERIFY(p.escribir("campoNombre", "Peñaltar 2"));
        QTest::keyClick(p.ventana, Qt::Key_Return);          // en «Nombre»: «Guardar»
        QCOMPARE(p.e->navegacion.pagina(), "inspecciones");
        QCOMPARE(p.e->db.valor("SELECT nombre FROM inspecciones WHERE id = ?", {id}).toString(), "Peñaltar 2");

        // Dar acceso: Intro en la hora pasa al paso 2. Otro Intro no concede el acceso sin pulsar «Confirmar».
        QVERIFY(p.pulsar("Peñaltar 2"));
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.escribir("horaAcceso", "10:00"));
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QVERIFY(p.seLee("Piloto: Javier"));
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QVERIFY(p.buscar("seguirAcceso"));
        QCOMPARE(p.e->db.valor("SELECT COUNT(*) FROM accesos WHERE estado = 'activo'").toInt(), 0);
    }

    void prepararEncuadraLosPuntosDeEmergencia()              // fallo 20
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(p.escribir("campoNombre", "Peñaltar"));
        QVERIFY(p.escribir("campoFecha", dentroDe(1)));
        QVERIFY(p.pulsar("guardarYPreparar"));
        QQuickItem *mapa = p.buscar("mapa");
        QVERIFY(p.pulsar("herramienta_waypoint"));
        for (const QPointF &punto : {QPointF(600, 400), QPointF(700, 400), QPointF(700, 500)})
            p.pulsarEn(mapa, punto);
        QVERIFY(p.pulsar("herramienta_geovalla"));
        for (const QPointF &punto : {QPointF(560, 360), QPointF(760, 360), QPointF(760, 560), QPointF(560, 560)})
            p.pulsarEn(mapa, punto);
        QVERIFY(p.pulsar("herramienta_emergencia"));
        p.pulsarEn(mapa, {80, 790});                         // P1 abajo a la izquierda, lejos de la geovalla
        QVERIFY(p.pulsar("volver"));
        QVERIFY(p.pulsar("Peñaltar"));
        QVERIFY(p.pulsar("accion_0"));
        QTest::qWait(60);                                    // el mapa se encuadra al dibujarse
        QQuickItem *p1 = p.buscar("lugar_P1");
        QVERIFY(p1);
        QVERIFY2(Programa::enVentana(p.buscar("mapa")).contains(Programa::enVentana(p1)), "P1 queda cortado");
        p.captura("F04-E-encuadre");
    }

    void unDobleClicNoPasaDosPasos()                          // fallos 22, 33 y 36 (D27)
    {
        Programa p;
        p.piloto();
        // 22: «Descargar» deja en su sitio «Cancelar descarga»
        QVERIFY(p.e->navegacion.abrirMision(p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt()));
        p.e->navegacion.abrirMapaOffline();
        QVERIFY(p.pulsar("nivel") && p.pulsar("Hasta 18"));
        QVERIFY(p.pulsar("descargar"));
        QVERIFY(p.pulsar("cancelarDescarga"));               // el segundo clic, en el mismo sitio
        QVERIFY(p.e->mapas.estado() != "elegir");            // no se ha cancelado
        QTRY_COMPARE_WITH_TIMEOUT(p.e->mapas.estado(), QString("terminada"), 60000);
        QVERIFY(p.pulsar("salir"));

        // 33: «Siguiente» deja en su sitio «Confirmar»
        p.inspectora();
        QVERIFY(p.inspeccionPendiente() > 0);
        QVERIFY(p.pulsar("Peñaltar"));
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.pulsar("seguirAcceso"));
        QVERIFY(p.pulsar("seguirAcceso"));
        QVERIFY(p.seLee("Revise el acceso antes de concederlo"));     // sigue en el paso 2
        QCOMPARE(p.e->db.valor("SELECT COUNT(*) FROM accesos WHERE estado = 'activo'").toInt(), 0);
        p.pasar(1);                                          // una pulsación aparte sí confirma
        QVERIFY(p.pulsar("seguirAcceso"));
        QCOMPARE(p.e->db.valor("SELECT COUNT(*) FROM accesos WHERE estado = 'activo'").toInt(), 1);

        // 36: «Guardar» del hallazgo nuevo deja en su sitio «Generar informe»
        QVERIFY(p.e->navegacion.abrirInspeccion(p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt()));
        QObject *pagina = p.buscar("pantalla")->property("item").value<QObject *>();
        const QString foto = p.carpeta.path() + "/IMG_0412.jpg";
        QVERIFY(QFile::copy(":/fotos/h2.jpg", foto));
        QVERIFY(QMetaObject::invokeMethod(pagina, "ponerFoto", Q_ARG(QVariant, QVariant(QUrl::fromLocalFile(foto)))));
        p.pulsarEn(p.buscar("mapa"), {690, 600});
        QVERIFY(p.escribir("campoElemento", "Aislador 14"));
        QVERIFY(p.pulsar("prioridad_Baja"));
        QVERIFY(p.pulsar("guardarHallazgo"));
        QVERIFY(p.pulsar("generarInforme"));                 // el segundo clic
        QCOMPARE(p.e->navegacion.pagina(), "hallazgos");     // no se abre el informe
        QVERIFY(p.seLee("Todas (13)"));                      // y se ha guardado una vez
    }

    void losErroresSeLeenEnteros()                            // fallos 25, 29 y 31
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(p.e->planificador.importar(QUrl::fromLocalFile(EJEMPLOS "/mision_ejemplo.geojson")));
        const QString dos = p.carpeta.path() + "/dos_rutas.geojson";
        QFile f(dos);
        QVERIFY(f.open(QFile::WriteOnly));
        f.write("{\"type\":\"FeatureCollection\",\"features\":["
                "{\"type\":\"Feature\",\"geometry\":{\"type\":\"LineString\",\"coordinates\":[[-0.345,39.46],[-0.344,39.46]]}},"
                "{\"type\":\"Feature\",\"geometry\":{\"type\":\"LineString\",\"coordinates\":[[-0.345,39.46],[-0.344,39.46]]}}]}");
        f.close();
        QVERIFY(!p.e->planificador.importar(QUrl::fromLocalFile(dos)));
        QVERIFY(p.seLee("Archivo: mision_ejemplo.geojson"));            // la misión que había no cambia
        const QRectF error = Programa::enVentana(p.buscar("errorArchivo"));
        QVERIFY(error.height() > 30);                                    // dos líneas
        for (const char *otro : {"origenRuta", "contenidoRuta", "ponerImagen"})
            QVERIFY2(!error.intersects(Programa::enVentana(p.buscar(otro))), otro);
        p.captura("F03-NFX-2");
        QVERIFY(p.pulsar("cancelar"));
        QVERIFY(p.pulsar("salir"));

        p.inspectora();
        QVERIFY(p.pulsar("Inspecciones"));
        QVERIFY(p.pulsar("nuevaInspeccion"));
        QVERIFY(p.escribir("campoNombre", "Línea MT tramo 3"));
        QVERIFY(p.escribir("campoFecha", "32-13-2026"));
        QVERIFY(p.pulsar("campoSector"));
        QVERIFY(p.pulsar(p.e->inspecciones.sectores().first()));
        QVERIFY(p.pulsar("vincularRuta"));
        QVERIFY(p.pulsar("ruta_0"));
        QVERIFY(p.pulsar("usarRuta"));
        QVERIFY(p.pulsar("guardar"));
        // Los dos errores a la vez (31), cada uno sin tapar nada (29)
        const QRectF nombre = p.deTexto("Ya hay una inspección con ese nombre.");
        const QRectF fecha = p.deTexto("Escriba la fecha como dd-mm-aaaa.");
        QVERIFY(!nombre.isEmpty() && !fecha.isEmpty());
        QVERIFY(!nombre.intersects(p.deTexto("Sector *")));
        QVERIFY(!nombre.intersects(Programa::enVentana(p.buscar("campoSector"))));
        QVERIFY(!fecha.intersects(p.deTexto("Elementos a revisar")));
        QVERIFY(!fecha.intersects(Programa::enVentana(p.buscar("campoElementos"))));
        QVERIFY(!Programa::enVentana(p.buscar("editarRuta")).intersects(p.deTexto("Queda Pendiente. El piloto la ve como misión cuando le dé acceso")));
        p.captura("F12-X");
    }

    void elPrevueloDiceQueHayUnVuelo()                        // fallo 28
    {
        Programa p;
        p.piloto();
        p.despegar(30);
        const int id = p.e->misiones.crear("Otra", 1, dentroDe(1));
        QVERIFY(p.e->planificador.abrirMision(id));
        QVERIFY(p.e->planificador.cargarRuta(p.e->planificador.plantillas()->fila(0)["id"].toInt()));
        QVERIFY(p.e->navegacion.abrirMision(id));
        QVERIFY(p.e->navegacion.comprobarPrevuelo());
        p.pasar(0.2);
        QVERIFY(p.seLee("Hay un vuelo en curso"));
        QVERIFY(!p.buscar("iniciarMision")->isEnabled());
        QVERIFY(p.seLee("«Iniciar misión» no está disponible. Ya hay un vuelo en curso: «Misión de ejemplo». "
                        "Termínelo antes de iniciar otro."));
        p.captura("F06-V");
    }

    void darAccesoSegunElRolYEscape()                         // fallos 32 y 34
    {
        Programa p;
        p.inspectora();
        QVERIFY(p.inspeccionPendiente() > 0);
        QVERIFY(p.pulsar("Peñaltar"));
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.pulsar("usuarioAcceso"));
        QVERIFY(p.buscar("opcion_Javier"));
        QTest::keyClick(p.ventana, Qt::Key_Escape);          // 34: se cierra la lista, no el diálogo
        QVERIFY(!p.buscar("opcion_Javier"));
        QVERIFY(p.buscar("seguirAcceso"));
        QVERIFY(p.pulsar("rolAcceso"));
        QVERIFY(p.pulsar("opcion_Inspector"));
        QVERIFY(p.seLee("Falta: usuario"));                  // Javier no es inspector: se borra
        QVERIFY(p.pulsar("usuarioAcceso"));
        QVERIFY(!p.buscar("opcion_Javier"));                 // 32: solo los de ese rol
        QVERIFY(p.pulsar("opcion_Elena"));
        QVERIFY(p.pulsar("seguirAcceso"));
        QVERIFY(p.seLee("Inspector: Elena"));                // lo elegido y el resumen coinciden
        p.captura("F11c-inspector");
        QTest::keyClick(p.ventana, Qt::Key_Escape);          // sin lista abierta, Escape cierra el diálogo
        QVERIFY(!p.buscar("seguirAcceso"));

        // Un desplegable fuera de un diálogo
        QVERIFY(p.pulsar("salir"));
        p.piloto();
        QVERIFY(p.pulsar("elegirMision"));
        QVERIFY(p.pulsar("filtroDron"));
        QVERIFY(p.buscar("opcion_DRN-01"));
        QTest::keyClick(p.ventana, Qt::Key_Escape);
        QVERIFY(!p.buscar("opcion_DRN-01"));
    }

    void todosLosHallazgosSeVenEnElMapa()                     // fallo 39
    {
        Programa p;
        p.inspectora();
        const int id = p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
        QVERIFY(QFile::copy(":/fotos/h2.jpg", p.carpeta.path() + "/datos/fotos/x.jpg"));
        QVERIFY(Hallazgos::insertar(p.e->db, id, "Lejos", "", "Media",
                                    {{"archivo", "x.jpg"}, {"original", "x.jpg"}, {"latitud", 39.46},
                                     {"longitud", -0.35}, {"hora", Formato::ahora()}}) == 13);
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QTest::qWait(60);
        const QRectF mapa = Programa::enVentana(p.buscar("mapa"));
        for (int i = 1; i <= 13; ++i) {
            QQuickItem *punto = p.buscar(QString("hallazgo_%1").arg(i));
            QVERIFY(punto);
            QVERIFY2(mapa.contains(Programa::enVentana(punto)), qPrintable(QString("El %1 queda fuera").arg(i)));
        }
        QVERIFY(p.pulsar("hallazgo_13"));
        QCOMPARE(p.e->hallazgos.elegido()["numero"].toInt(), 13);
        QVERIFY(p.pulsar("filtro_Media"));
        QVERIFY(p.pulsar("hallazgo_13"));
        QCOMPARE(p.e->hallazgos.elegido()["numero"].toInt(), 13);
        p.captura("F14-lejos");
    }

    // ── Piloto ────────────────────────────────────────────

    void crearUnaMisionDibujadaYVolarla()
    {
        Programa p;
        p.piloto();
        p.captura("F02");
        QVERIFY(p.pulsar("elegirMision"));
        p.captura("F03");
        QVERIFY(p.seLee("Pulse una fila para ver lo que puede hacer"));
        QVERIFY(!p.buscar("accion_0"));
        QVERIFY(p.pulsar("Misión de ejemplo"));
        QVERIFY(p.buscar("accion_0"));
        p.captura("F03-S");
        QVERIFY(p.pulsar("filtro_En curso"));
        QVERIFY(p.seLee("Quite el filtro con «Todas» para ver las demás."));
        p.captura("F03-E");
        QVERIFY(p.pulsar("filtro_Todas"));
        QVERIFY(p.pulsar("filtroDron"));
        QVERIFY(p.pulsar("DRN-01"));

        // Los datos
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(!p.buscar("guardarYPreparar")->isEnabled());
        QVERIFY(p.seLee("Falta: nombre, fecha"));
        p.captura("F03-N");
        QVERIFY(p.escribir("campoNombre", "Misión de ejemplo"));
        QVERIFY(p.escribir("campoFecha", dentroDe(-3)));
        QVERIFY(p.pulsar("guardarYPreparar"));
        QVERIFY(p.seLee("Ya hay una misión con ese nombre."));
        QVERIFY(p.seLee("La fecha ya ha pasado."));
        p.captura("F03-NX");
        QVERIFY(p.escribir("campoNombre", "Peñaltar"));
        QVERIFY(p.escribir("campoFecha", dentroDe(1)));
        p.captura("F03-NR");
        QVERIFY(p.pulsar("guardarYPreparar"));
        QCOMPARE(p.e->navegacion.pagina(), "preparar");
        QVERIFY(p.seLee("Preparar misión · Peñaltar"));
        QVERIFY(p.seLee("Falta: ruta, geovalla, punto de emergencia"));
        QVERIFY(!p.buscar("seguir")->isEnabled());
        p.captura("F04");

        // La ruta, a golpe de clic
        QQuickItem *mapa = p.buscar("mapa");
        QVERIFY(p.pulsar("herramienta_waypoint"));
        for (const QPointF &punto : {QPointF(500, 560), QPointF(420, 380), QPointF(700, 300), QPointF(860, 480)})
            p.pulsarEn(mapa, punto);
        QCOMPARE(p.e->planificador.waypoints()->cuenta(), 4);
        p.captura("F04-R");
        QVERIFY(p.pulsar("herramienta_geovalla"));
        for (const QPointF &punto : {QPointF(250, 150), QPointF(1050, 150), QPointF(1050, 760), QPointF(250, 760)})
            p.pulsarEn(mapa, punto);
        QCOMPARE(p.e->planificador.geovalla().size(), 4);
        p.captura("F04-G");
        QVERIFY(p.pulsar("herramienta_emergencia"));
        p.pulsarEn(mapa, {340, 640});
        QVERIFY(p.seLee("P1"));
        QVERIFY(p.buscar("seguir")->isEnabled());
        p.captura("F04-E");

        // Un waypoint: altitud, arrastrarlo y borrarlo
        QVERIFY(p.pulsar("waypoint_3"));
        QVERIFY(p.seLee("Waypoint 3 de 4"));
        QVERIFY(p.escribir("campoAltitud", "alta"));
        QVERIFY(p.pulsar("aceptarWaypoint"));
        QVERIFY(p.seLee("Escriba la altitud en metros."));
        QVERIFY(p.escribir("campoAltitud", "70"));
        p.captura("F04-W9");
        QVERIFY(p.pulsar("aceptarWaypoint"));
        QCOMPARE(p.e->planificador.waypoints()->fila(2)["altitud"].toString(), "70");
        p.arrastrar("waypoint_4", {290, 0});
        QVERIFY(p.seLee("Tramo 3–Casa fuera de la zona"));
        p.captura("F04-X");
        QVERIFY(p.pulsar("seguir"));
        QVERIFY(!p.buscar("iniciarMision")->isEnabled());
        p.captura("F06-X");
        QVERIFY(p.pulsar("volverAEditar"));
        QTest::qWait(60);                                    // el mapa se encuadra al dibujarse por primera vez
        p.arrastrar("waypoint_4", (p.buscar("waypoint_3")->position() - p.buscar("waypoint_4")->position()).toPoint() + QPoint(30, 90));
        QVERIFY(!p.e->planificador.mapa()["fuera"].toList().size());
        QVERIFY(p.pulsar("waypoint_2"));
        QVERIFY(p.pulsar("borrarWaypoint"));
        QCOMPARE(p.e->planificador.waypoints()->cuenta(), 3);

        // La plantilla
        QVERIFY(p.pulsar("guardarPlantilla"));
        p.captura("F04-P");
        QVERIFY(p.escribir("nombrePlantilla", "Línea MT tramo 3"));
        QVERIFY(p.pulsar("guardarDialogo"));
        QVERIFY(p.seLee("Ya hay una plantilla con ese nombre."));
        QVERIFY(p.escribir("nombrePlantilla", "Vuelta corta"));
        QVERIFY(p.pulsar("guardarDialogo"));
        QVERIFY(p.seLee("Plantilla guardada: Vuelta corta"));
        QVERIFY(p.pulsar("cargarRuta"));
        p.captura("F04-C");
        QTest::keyClick(p.ventana, Qt::Key_Escape);
        QVERIFY(!p.buscar("cancelarDialogo"));

        // Sin mapa no se puede iniciar. Se descarga.
        QVERIFY(p.pulsar("seguir"));
        QVERIFY(p.seLee("Falta 1 comprobación"));
        p.captura("F06-F");
        QVERIFY(p.pulsar("descargarMapa"));
        p.captura("F05");
        const QString tamano = p.e->mapas.tamano();
        p.arrastrar("tirador_7", {-60, -40});
        QVERIFY(p.e->mapas.tamano() != tamano);
        p.arrastrar("tirador_7", {90, 60});
        QVERIFY(p.pulsar("nivel"));
        QVERIFY(p.pulsar("Hasta 18"));
        QCOMPARE(p.e->mapas.nivel(), 1);
        QVERIFY(p.pulsar("descargar"));
        QTRY_VERIFY(p.e->mapas.estado() != "elegir");
        p.captura("F05-D");
        QTRY_COMPARE_WITH_TIMEOUT(p.e->mapas.estado(), QString("terminada"), 60000);
        p.captura("F05-T");
        p.pasar(1);                                          // la descarga ha durado: no es un doble clic
        QVERIFY(p.pulsar("volverALaMision"));
        p.captura("F04-M");
        p.pasar(1);                                          // «seguir» está donde «Volver a la misión»
        QVERIFY(p.pulsar("seguir"));
        QVERIFY(p.seLee("Todo superado"));
        p.captura("F06");
        QVERIFY(p.pulsar("iniciarMision"));
        p.captura("F06-C");
        QVERIFY(p.pulsar("confirmarInicio"));
        QCOMPARE(p.e->navegacion.pagina(), "vuelo");
        QVERIFY(p.seLee("Misión: Peñaltar"));
        p.captura("F07m");

        // Al terminar la ruta espera sobre la casa. Aterriza cuando el piloto lo pide, y queda en el histórico.
        QVERIFY(p.hasta([&] { return p.e->vuelo.rutaTerminada(); }));
        p.pasar(20);
        QVERIFY(p.pulsar("mando_casa"));
        QVERIFY(p.hasta([&] { return p.e->vuelo.aterrizado(); }));
        p.captura("F07m-fin");
        QVERIFY(p.pulsar("botonAsistente"));
        p.captura("F02-T");
        QCOMPARE(p.e->historicos.vuelos()->fila(0)["mision"].toString(), "Peñaltar");
        QCOMPARE(p.e->historicos.vuelos()->fila(0)["estado"].toString(), "Completado");
    }

    void crearUnaMisionDesdeUnArchivo()
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(p.escribir("campoNombre", "Peñaltar"));
        QVERIFY(p.escribir("campoFecha", dentroDe(0)));
        // El diálogo del sistema no se puede pulsar desde aquí. Se le da a la lógica el archivo que devolvería.
        const QString mal = p.carpeta.path() + "/sin_ruta.geojson";
        QFile f(mal);
        QVERIFY(f.open(QFile::WriteOnly));
        f.write("{\"type\":\"FeatureCollection\",\"features\":[]}");
        f.close();
        QVERIFY(!p.e->planificador.importar(QUrl::fromLocalFile(mal)));
        QVERIFY(p.seLee("sin_ruta.geojson: el archivo no tiene ninguna ruta. Elija otro o dibújela en el mapa."));
        QVERIFY(!p.buscar("guardarYPreparar")->isEnabled());
        p.captura("F03-NFX");
        QVERIFY(p.e->planificador.importar(QUrl::fromLocalFile(EJEMPLOS "/mision_ejemplo.geojson")));
        QVERIFY(p.seLee("Archivo: mision_ejemplo.geojson"));
        p.captura("F03-NF");
        QVERIFY(!p.e->planificador.ponerImagen(QUrl::fromLocalFile(mal)));
        QVERIFY(p.seLee("Ese archivo no es una imagen. Elija un JPG o un PNG."));
        QImage imagen(640, 480, QImage::Format_RGB32);
        imagen.fill(QColor("#b9c9a4"));
        QVERIFY(imagen.save(p.carpeta.path() + "/zona.png"));
        QVERIFY(p.e->planificador.ponerImagen(QUrl::fromLocalFile(p.carpeta.path() + "/zona.png")));
        QVERIFY(p.seLee("zona.png ✓"));
        p.captura("F03-NFI");
        QVERIFY(p.pulsar("guardarYSalir"));
        QVERIFY(p.seLee("Misión guardada. Ábrala para prepararla"));
        p.captura("F03-AG");
        QTest::keyClick(p.ventana, Qt::Key_Return);          // Intro abre la fila elegida (fallo 27)
        QCOMPARE(p.e->navegacion.pagina(), "preparar");
        QVERIFY(p.seLee("Preparar misión · Peñaltar"));
        p.captura("F04-L");

        // Y otra desde una plantilla
        QVERIFY(p.pulsar("volver"));
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(p.pulsar("usarPlantilla"));
        p.captura("F03-NP");
        QVERIFY(p.pulsar("ruta_0"));
        p.captura("F03-NPS");
        QVERIFY(p.pulsar("usarRuta"));
        QVERIFY(p.seLee("Ruta: Línea MT tramo 3 · " + p.e->planificador.resumen()));
        p.captura("F03-NH");
        QVERIFY(p.pulsar("cancelar"));
        QCOMPARE(p.e->navegacion.pagina(), "misiones");
    }

    void historicoYRegistroDelPiloto()
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("Histórico de vuelos"));
        QVERIFY(p.pulsar("Línea MT tramo 3"));
        p.captura("F09-S");
        QVERIFY(p.pulsar("accion_1"));
        QVERIFY(p.seLee("Alarmas del vuelo (1)"));
        p.captura("F09-V");
        QVERIFY(p.pulsar("volver"));
        QVERIFY(p.pulsar("Línea MT tramo 3"));
        QVERIFY(p.pulsar("accion_0"));
        QCOMPARE(p.e->navegacion.pagina(), "misionNueva");
        QVERIFY(p.seLee("Ruta: Línea MT tramo 3 · " + p.e->planificador.resumen()));
        QVERIFY(p.pulsar("cancelar"));

        QVERIFY(p.pulsar("Registro de eventos"));
        p.captura("F08");
        QVERIFY(p.pulsar("filtro_tipo"));
        p.captura("F08-T");
        QVERIFY(p.pulsar("opcion_Sesión"));
        QVERIFY(p.e->registro.lista()->cuenta() > 0);
        QCOMPARE(p.e->registro.filtro()["tipo"].toString(), "Sesión");
        QVERIFY(p.pulsar("exportar"));
        QVERIFY(p.seLee("Registro exportado"));
        p.captura("F08-X");
        QVERIFY(p.pulsar("cerrarDialogo"));
        QCOMPARE(QDir(p.carpeta.path() + "/salida").entryList({"*.csv"}).size()
                 + QDir(p.carpeta.path() + "/salida/Registros").entryList({"*.csv"}).size(), 1);

        // Con una alarma alta no se exporta (F08-A)
        p.despegar(60);
        QVERIFY(p.e->simulacion.pulsar("noAlcanza"));
        QVERIFY(p.hasta([&] { return !p.e->alarmas.altas().isEmpty(); }, 60));
        QVERIFY(p.pulsar("Registro de eventos"));
        QVERIFY(!p.buscar("exportar")->isEnabled());
        p.captura("F08-A");
    }

    // ── Inspectora ────────────────────────────────────────

    void deLaInspeccionALaMisionDelPiloto()
    {
        Programa p;
        p.inspectora();
        QVERIFY(p.pulsar("Inspecciones"));
        p.captura("F11a");
        QVERIFY(p.pulsar("Línea MT tramo 3"));
        QVERIFY(!p.buscar("accion_0")->isEnabled());         // una completada no se vuelve a dar
        p.captura("F11a-S");
        QVERIFY(p.pulsar("nuevaInspeccion"));
        QVERIFY(!p.buscar("guardar")->isEnabled());
        p.captura("F12");
        QVERIFY(p.escribir("campoNombre", "Línea MT tramo 3"));
        QVERIFY(p.escribir("campoFecha", dentroDe(1)));
        QVERIFY(p.escribir("campoElementos", "Línea de media tensión, 2 km"));
        QVERIFY(p.pulsar("campoSector"));
        QVERIFY(p.pulsar(p.e->inspecciones.sectores().first()));
        QVERIFY(p.seLee("Falta: ruta"));

        // «Crear ruta» se abre aparte y vuelve con lo escrito
        QVERIFY(p.pulsar("editarRuta"));
        QCOMPARE(p.e->navegacion.pagina(), "ruta");
        QVERIFY(p.pulsar("cargarRuta"));
        QVERIFY(p.pulsar("ruta_0"));
        QVERIFY(p.pulsar("usarRuta"));
        p.captura("F04-I");
        QVERIFY(p.pulsar("volver"));                         // «Volver al plan» no la guarda
        QVERIFY(p.seLee("Falta: ruta"));
        QVERIFY(p.pulsar("vincularRuta"));
        p.captura("F12-V");
        QVERIFY(p.pulsar("ruta_0"));
        QVERIFY(p.pulsar("usarRuta"));
        QVERIFY(p.pulsar("guardar"));
        QVERIFY(p.seLee("Ya hay una inspección con ese nombre."));
        QVERIFY(p.escribir("campoNombre", "Peñaltar"));
        p.captura("F12-R");
        QVERIFY(p.pulsar("guardar"));
        QCOMPARE(p.e->navegacion.pagina(), "inspecciones");
        p.captura("F11-N");

        // Dar acceso, en dos pasos
        QVERIFY(p.pulsar("accion_0"));
        p.captura("F11b");
        QVERIFY(p.escribir("horaAcceso", "nada"));
        QVERIFY(p.pulsar("seguirAcceso"));
        QVERIFY(p.seLee("Escriba la fecha como dd-mm-aaaa y la hora como hh:mm."));
        p.captura("F11b-X");
        QVERIFY(p.escribir("horaAcceso", "10:00"));
        QVERIFY(p.pulsar("seguirAcceso"));
        QVERIFY(p.seLee("Piloto: Javier"));
        p.captura("F11c");
        QVERIFY(p.pulsar("atrasAcceso"));
        QVERIFY(p.pulsar("seguirAcceso"));
        p.pasar(1);                                          // lee el resumen antes de confirmar
        QVERIFY(p.pulsar("seguirAcceso"));
        QVERIFY(!p.buscar("seguirAcceso"));
        QVERIFY(p.e->navegacion.aviso().startsWith("Acceso concedido. Javier ya ve «Peñaltar»"));
        p.captura("F11d");
        for (const char *filtro : {"filtro_Pendiente", "filtro_En curso", "filtro_Completada", "filtro_Todas"})
            QVERIFY(p.pulsar(filtro));

        // El piloto ya la ve
        QVERIFY(p.pulsar("salir"));
        p.piloto();
        QVERIFY(p.seLee("Peñaltar · Planificada"));
        p.captura("F02-M");
        QVERIFY(p.pulsar("elegirMision"));
        QVERIFY(p.pulsar("Peñaltar"));
        p.captura("F03-AS");
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.seLee("Ruta creada por Elena · Inspectora"));
        p.captura("F04-A");
    }

    void delHallazgoAlInformeEnPdf()
    {
        Programa p;
        p.inspectora();
        QVERIFY(p.pulsar("Línea MT tramo 3"));
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.seLee("Elija un hallazgo en el mapa"));
        p.captura("F14a");
        for (int i = 1; i <= 12; ++i) {                      // los doce se pueden pulsar
            QVERIFY(p.pulsar(QString("hallazgo_%1").arg(i)));
            QCOMPARE(p.e->hallazgos.elegido()["numero"].toInt(), i);
        }
        QVERIFY(p.seLee("Sin foto"));
        p.captura("F14c-12");
        QVERIFY(p.pulsar("filtro_Alta"));
        QVERIFY(p.pulsar("hallazgo_4"));
        QVERIFY(p.pulsar("hallazgo_5"));                     // no pasa el filtro: no responde
        QCOMPARE(p.e->hallazgos.elegido()["numero"].toInt(), 4);
        QVERIFY(p.seLee("Filtración nueva"));
        p.captura("F14c");
        QVERIFY(p.pulsar("filtro_Todas"));

        QVERIFY(p.escribir("campoComentario", "Hay que sellar la junta."));
        QVERIFY(p.pulsar("guardarComentario"));
        QVERIFY(p.seLee("Comentario guardado ✓"));
        QVERIFY(p.pulsar("hallazgo_5"));
        QVERIFY(p.pulsar("prioridad_Alta"));
        QVERIFY(p.seLee("Alta (5)"));
        QVERIFY(p.pulsar("prioridad_Media"));
        QVERIFY(p.pulsar("hallazgo_4"));
        QCOMPARE(p.buscar("campoComentario")->property("texto").toString(), "Hay que sellar la junta.");

        // Fotos. El diálogo del sistema no se puede pulsar: se le da a la pantalla el archivo que devolvería.
        QObject *pagina = p.buscar("pantalla")->property("item").value<QObject *>();
        const QString foto = p.carpeta.path() + "/IMG_0412.jpg", notas = p.carpeta.path() + "/notas.txt";
        QVERIFY(QFile::copy(":/fotos/h2.jpg", foto));
        QFile f(notas);
        QVERIFY(f.open(QFile::WriteOnly) && f.write("texto") > 0);
        f.close();
        auto elegir = [&pagina](const QString &archivo) {
            return QMetaObject::invokeMethod(pagina, "ponerFoto",
                                             Q_ARG(QVariant, QVariant(QUrl::fromLocalFile(archivo))));
        };
        QVERIFY(elegir(notas));
        QVERIFY(p.seLee("Ese archivo no es una foto. Elija un JPG o un PNG."));
        p.captura("F14c-X");
        QVERIFY(elegir(foto));
        QVERIFY(p.seLee("Foto añadida ✓"));
        QVERIFY(p.seLee("Foto 2 de 2 · IMG_0412.jpg"));
        p.captura("F14c-F");
        QVERIFY(p.pulsar("fotoVieja"));
        QVERIFY(!p.buscar("fotoVieja")->isEnabled());
        QVERIFY(p.pulsar("fotoNueva"));

        // Hallazgo nuevo desde una foto sin posición
        QVERIFY(p.pulsar("Inspecciones"));
        QVERIFY(p.pulsar("Línea MT tramo 3"));
        QVERIFY(p.pulsar("accion_1"));
        pagina = p.buscar("pantalla")->property("item").value<QObject *>();
        QVERIFY(elegir(foto));
        QVERIFY(p.seLee("Esta foto no tiene posición. Pulse en el mapa para ponerla."));
        QVERIFY(p.escribir("campoElemento", "Aislador 14"));
        QVERIFY(p.pulsar("prioridad_Baja"));
        QVERIFY(!p.buscar("guardarHallazgo")->isEnabled());
        p.captura("F14n-sin");
        p.pulsarEn(p.buscar("mapa"), {690, 600});
        QVERIFY(p.buscar("guardarHallazgo")->isEnabled());
        p.captura("F14n");
        QVERIFY(p.pulsar("guardarHallazgo"));
        QVERIFY(p.seLee("Todas (13)"));
        QVERIFY(p.seLee("Aislador 14"));
        p.captura("F14n-G");

        // El informe
        p.pasar(1);                                          // no es la segunda mitad de un doble clic en «Guardar»
        QVERIFY(p.pulsar("generarInforme"));
        QCOMPARE(p.e->navegacion.pagina(), "informe");
        p.captura("F15a");
        // F15a: en el mapa pequeño están todos los hallazgos, dentro del recuadro (BACKLOG).
        {
            QQuickItem *uno = p.buscar("puntoInforme_1");
            QVERIFY(uno);
            QQuickItem *capa = uno->parentItem();             // la capa de marcas, del tamaño del mapa
            const QRectF recuadro = capa->mapRectToScene(capa->boundingRect());
            for (int i = 1; i <= p.e->informes.hallazgos()->cuenta(); ++i) {
                QQuickItem *punto = p.buscar("puntoInforme_" + QString::number(i));
                QVERIFY2(punto, qPrintable(QString("Falta el hallazgo %1 en el mapa").arg(i)));
                QVERIFY(recuadro.contains(punto->mapToScene({7, 7})));
            }
        }
        const QString primero = p.e->informes.hallazgos()->fila(0)["titulo"].toString();
        QVERIFY(!p.buscar("subir_0")->isEnabled());
        QVERIFY(p.pulsar("bajar_0"));
        QCOMPARE(p.e->informes.hallazgos()->fila(1)["titulo"].toString(), primero);
        QVERIFY(p.pulsar("subir_1"));
        QVERIFY(p.pulsar("pasarAFirmar"));
        QVERIFY(!p.buscar("exportar")->isEnabled());
        p.captura("F15b");
        QVERIFY(!p.e->informes.elegirCarpeta(QUrl::fromLocalFile("/no/existe")));
        QVERIFY(p.seLee("No se puede guardar en esa carpeta. Elija otra."));
        QVERIFY(p.e->informes.elegirCarpeta(QUrl::fromLocalFile(p.carpeta.path())));
        p.arrastrar("cajaFirma", {120, -40});
        QVERIFY(p.buscar("exportar")->isEnabled());
        p.captura("F15c");
        QVERIFY(p.pulsar("cajaFirma"));                      // un toque borra la firma
        QVERIFY(!p.buscar("exportar")->isEnabled());
        p.arrastrar("cajaFirma", {120, -40});
        p.pasar(1);                                          // firmar lleva su tiempo
        QVERIFY(p.pulsar("exportar"));
        QVERIFY(p.seLee("Informe exportado"));
        p.captura("F15d");
        QFile pdf(p.e->informes.pdf());
        QVERIFY(pdf.open(QFile::ReadOnly));
        QVERIFY(pdf.read(5) == "%PDF-" && pdf.size() > 20000);
        QVERIFY(QFile::exists(p.e->informes.json()));
        if (const QString destino = qEnvironmentVariable("CAPTURAS"); !destino.isEmpty()) {
            QFile::remove(destino + "/informe.pdf");
            QFile::copy(pdf.fileName(), destino + "/informe.pdf");
        }
        QVERIFY(p.pulsar("irAlHistorico"));
        QVERIFY(p.seLee(QFileInfo(pdf).fileName()));
        QVERIFY(p.pulsar("Línea MT tramo 3"));
        p.captura("F16-ES");
        QVERIFY(p.pulsar("filtro_Pendiente"));
        p.captura("F16-EP");
        QVERIFY(p.pulsar("filtro_Completada"));
        QVERIFY(p.pulsar("Registro de eventos"));
        p.captura("F08-I");
    }
};

// Ejecuta un guion de texto, una orden por línea. Sirve para llegar a una pantalla concreta y sacar su captura.
// Las órdenes están en el README. Devuelve cuántas líneas han fallado.
static int guion(const QString &archivo)
{
    QFile f(archivo);
    if (!f.open(QFile::ReadOnly | QFile::Text)) {
        qWarning("No se puede leer %s", qPrintable(archivo));
        return 1;
    }
    Programa p;
    int fallos = 0;
    while (!f.atEnd()) {
        const QString linea = QString::fromUtf8(f.readLine()).trimmed();
        if (linea.isEmpty() || linea.startsWith('#'))
            continue;
        const QString orden = linea.section(' ', 0, 0), resto = linea.section(' ', 1);
        const QString uno = resto.section(' ', 0, 0), dos = resto.section(' ', 1);
        const auto punto = [](const QString &t) { return QPoint(t.section(' ', 0, 0).toInt(), t.section(' ', 1, 1).toInt()); };
        bool bien = true;
        if (orden == "entrar")
            uno == "piloto" ? p.piloto() : p.inspectora();
        else if (orden == "pulsar")
            bien = p.pulsar(resto);
        else if (orden == "pulsarEn" && (bien = p.buscar(uno)))
            p.pulsarEn(p.buscar(uno), punto(dos));
        else if (orden == "arrastrar" && (bien = p.buscar(uno)))
            p.arrastrar(uno, punto(dos));
        else if (orden == "escribir")
            bien = p.escribir(uno, dos);
        else if (orden == "tecla")
            QTest::keyClick(p.ventana, Qt::Key(QKeySequence(resto)[0].key()));
        else if (orden == "despegar")
            p.despegar(uno.toDouble(), dos.isEmpty() ? QString("Misión de ejemplo") : dos);
        else if (orden == "pasar")
            p.pasar(resto.toDouble());
        else if (orden == "esperar")
            for (int i = 0; i < resto.toInt() * 10; ++i) {        // a la velocidad de verdad, para usar dos ventanas a la vez
                QTest::qWait(100);
                p.pasar(0.1);
            }
        else if (orden == "ventana")
            p.ventana->resize(punto(resto).x(), punto(resto).y());
        else if (orden == "captura")
            p.captura(resto);
        else if (orden == "leer") {
            QQuickItem *item = p.buscar(resto);
            bien = item;
            if (item)
                qInfo("%s = %s", qPrintable(resto), qPrintable((item->property("text").isValid() ? item->property("text")
                                                                                                    : item->property("texto")).toString()));
        } else if (orden == "nombres") {
            QStringList nombres;
            p.nombres(p.ventana->contentItem(), nombres);
            qInfo("%s", qPrintable(nombres.join("\n")));
        } else
            bien = false;
        QTest::qWait(20);
        if (!bien) {
            qWarning("Ha fallado: %s", qPrintable(linea));
            ++fallos;
        }
    }
    return fallos + avisosQml.size();
}

int main(int argc, char *argv[])
{
    QGuiApplication app(argc, argv);
    anterior = qInstallMessageHandler(apuntar);
    if (const QString archivo = qEnvironmentVariable("GUION"); !archivo.isEmpty())
        return guion(archivo);
    PruebasInterfaz pruebas;
    return QTest::qExec(&pruebas, argc, argv);
}

#include "tst_interfaz.moc"
