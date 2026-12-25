// Recorridos completos por la interfaz, con pulsaciones reales sobre la ventana.
// Si existe la variable de entorno CAPTURAS, guarda en esa carpeta una imagen de cada pantalla.
#include "Estacion.h"
#include "Formato.h"
#include "FuenteDronDemo.h"
#include "MapaVista.h"

#include <QDesktopServices>
#include <QDir>
#include <QGuiApplication>
#include <QQmlApplicationEngine>
#include <QQmlComponent>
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

// Copia de un JPG con la posición de la cámara (EXIF mínimo). Si no se dice otra: 39° 27' 18" N, 0° 21' 43" O,
// lejos de la ruta de ejemplo. Los números son grados, minutos y segundos.
static bool fotoConPosicion(const QString &origen, const QString &destino,
                            QList<quint32> norte = {39, 27, 18}, QList<quint32> oeste = {0, 21, 43})
{
    QByteArray tiff;
    QDataStream d(&tiff, QIODevice::WriteOnly);
    d.setByteOrder(QDataStream::LittleEndian);
    auto entrada = [&d](quint16 etiqueta, quint16 tipo, quint32 cantidad, quint32 valor) { d << etiqueta << tipo << cantidad << valor; };
    auto grados = [&d](quint32 g, quint32 m, quint32 s) { d << g << quint32(1) << m << quint32(1) << s << quint32(1); };
    d << quint16(0x4949) << quint16(42) << quint32(8);
    d << quint16(1);                                         // tabla principal, en 8
    entrada(0x8825, 4, 1, 26);
    d << quint32(0) << quint16(4);                           // tabla del GPS, en 26
    entrada(1, 2, 2, 'N');
    entrada(2, 5, 3, 80);
    entrada(3, 2, 2, 'W');
    entrada(4, 5, 3, 104);
    d << quint32(0);
    grados(norte[0], norte[1], norte[2]);                                      // en 80
    grados(oeste[0], oeste[1], oeste[2]);                                       // en 104
    const QByteArray cuerpo = QByteArray("Exif\0\0", 6) + tiff;
    const int largo = cuerpo.size() + 2;

    QFile f(origen), g(destino);
    if (!f.open(QFile::ReadOnly) || !g.open(QFile::WriteOnly))
        return false;
    QByteArray jpg = f.readAll();
    jpg.insert(2, QByteArray("\xFF\xE1", 2) + char(largo >> 8) + char(largo & 0xFF) + cuerpo);
    return g.write(jpg) == jpg.size();
}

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

    // Un botón que se puede usar. Los deshabilitados reciben la pulsación para decir por qué (fallo 81).
    bool activo(const QString &nombre) const { return buscar(nombre)->property("activo").toBool(); }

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
    // Dos clics seguidos en el mismo sitio de la ventana, como los de una persona. No pasa el tiempo de la estación.
    void dobleClic(const char *nombre) { dobleClic(enVentana(buscar(nombre)).center()); }
    void dobleClic(QPointF donde)
    {
        for (int i = 0; i < 2; ++i) {
            QTest::mouseClick(ventana, Qt::LeftButton, {}, donde.toPoint());
            QTest::qWait(40);
        }
    }
    QString avisoLeido() const
    {
        QQuickItem *a = buscar("textoAviso");
        return a ? a->property("text").toString().replace('\n', ' ') : QString();
    }
    // Pulsa un botón deshabilitado y devuelve el aviso. Comprueba que no ha hecho nada y que el aviso no tapa el
    // dron, los mandos, la banda, la telemetría ni los botones del panel (fallo 81). Vacío: algo va mal.
    QString motivo(const QString &nombre)
    {
        if (buscar("aviso"))
            pulsar("aviso");                                 // quita el anterior
        if (!buscar(nombre))
            return "No se ve " + nombre;
        const auto estado = [this] {
            return QStringList{navegacionYOrden(), db().valor("SELECT total_changes()").toString()};
        };
        pasar(0.6);
        const QStringList antes = estado();
        if (!pulsar(nombre))
            return "No se ve " + nombre;
        if (estado() != antes)
            return "Ha hecho algo: " + estado().join(' ') + " antes " + antes.join(' ');
        QTest::qWait(20);
        if (!buscar("aviso"))
            return "Sin aviso";
        const QRectF caja = enVentana(buscar("aviso"));
        if (!QRectF(0, 0, 1920, 1080).contains(caja))
            return "Se sale";
        if (caja.intersects(enVentana(buscar(nombre))))
            return "Tapa su botón";
        QStringList nombres;
        Programa::nombres(ventana->contentItem(), nombres);
        static const QRegularExpression intocable("^(banda|telemetria|mando_.*|reconocer|confirmar|botonAsistente|volverAsistente|opcion_.*|dron)$");
        for (const QString &n : std::as_const(nombres)) {
            if (intocable.match(n).hasMatch() && enVentana(buscar(n)).intersects(caja))
                return "Tapa " + n;
        }
        if (QQuickItem *mapa = buscar("mapaVuelo"); mapa && !buscar("cerrarSimulacion") && enVentana(buscarEn(mapa, "terreno")).intersects(caja))
            return "Tapa el terreno";
        return avisoLeido();
    }
    BaseDatos &db() { return e->db; }
    QString navegacionYOrden() const { return e->navegacion.pagina() + e->vuelo.ordenEnviada()
                                              + e->db.valor("SELECT COUNT(*) FROM eventos").toString(); }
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

    // Lo que se puede pulsar dentro de «raiz» y tiene otra cosa encima. Se mira en el centro y cerca de las esquinas.
    // «fondo»: lo que está debajo a propósito, como el arrastre del mapa.
    static void pisables(QQuickItem *item, QList<QQuickItem *> &lista)
    {
        if (!item->isVisible() || !item->isEnabled())
            return;
        if (item->acceptedMouseButtons() != Qt::NoButton && item->width() > 0 && item->height() > 0)
            lista << item;
        auto hijos = item->childItems();
        std::stable_sort(hijos.begin(), hijos.end(), [](QQuickItem *a, QQuickItem *b) { return a->z() < b->z(); });
        for (QQuickItem *hijo : std::as_const(hijos))
            pisables(hijo, lista);
    }
    static QString nombreDe(QQuickItem *item)
    {
        while (item && item->objectName().isEmpty())
            item = item->parentItem();
        return item ? item->objectName() : QString("?");
    }
    QStringList tapados(const QString &raiz, const QStringList &fondo = {}) const
    {
        QStringList malos;
        QList<QQuickItem *> todos, dentro;
        pisables(ventana->contentItem(), todos);
        QQuickItem *sitio = buscar(raiz);
        if (!sitio)
            return {"No se ve " + raiz};
        pisables(sitio, dentro);
        for (QQuickItem *item : std::as_const(dentro)) {
            if (fondo.contains(nombreDe(item)))
                continue;
            const QRectF zona = enVentana(item);
            const double dx = zona.width() / 2 - 4, dy = zona.height() / 2 - 4;
            for (const QPointF &p : {QPointF(0, 0), QPointF(-dx, -dy), QPointF(dx, -dy), QPointF(-dx, dy), QPointF(dx, dy)}) {
                const QPointF punto = zona.center() + p;
                QQuickItem *encima = nullptr;
                for (QQuickItem *otro : std::as_const(todos)) {
                    if (enVentana(otro).contains(punto))
                        encima = otro;               // van de abajo arriba
                }
                if (encima && encima != item && encima->parentItem() != item) {
                    malos << nombreDe(item) + " debajo de " + nombreDe(encima);
                    break;
                }
            }
        }
        return malos;
    }

    // Los textos que se leen dentro de un elemento, en orden
    static void textos(QQuickItem *raiz, QStringList &lista)
    {
        if (!raiz->isVisible())
            return;
        if (const QString t = raiz->property("text").toString(); !t.isEmpty())
            lista << t;
        for (QQuickItem *hijo : raiz->childItems())
            textos(hijo, lista);
    }
    // Rótulos de un mapa que se salen del terreno o que pisan un botón, una marca, el dron u otro rótulo (fallo 65)
    QStringList rotulosMal(const QString &mapa) const
    {
        QStringList nombres, malos;
        QQuickItem *raiz = buscar(mapa);
        Programa::nombres(raiz, nombres);
        static const QRegularExpression marca("^(waypoint|lugar|foto|vertice|herramienta|alarma|rotulo)_|^(acercar|alejar|centrar|dron)$");
        const QRectF terreno = enVentana(buscarEn(raiz, "terreno"));
        for (const QString &n : std::as_const(nombres)) {
            if (!n.startsWith("rotulo_"))
                continue;
            const QRectF rotulo = enVentana(buscarEn(raiz, n));
            if (!terreno.contains(rotulo))
                malos << n + " se sale";
            for (const QString &otro : std::as_const(nombres)) {
                if (otro == n || !marca.match(otro).hasMatch())
                    continue;
                QQuickItem *item = buscarEn(raiz, otro);
                QRectF zona = enVentana(item);
                if (otro == "dron" || otro.startsWith("alarma_"))       // no tienen tamaño: el dibujo va alrededor
                    zona = QRectF(zona.topLeft() - QPointF(17, 17), QSizeF(34, 34));
                if (zona.intersects(rotulo))
                    malos << n + " pisa " + otro;
            }
        }
        return malos;
    }

    // Cambia los puntos de emergencia de la ruta de ejemplo: «cuantos» puntos, cada uno un poco más lejos de la casa.
    void ponerPuntos(int cuantos, double metros = 40)
    {
        const int ruta = e->db.valor("SELECT ruta_id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt();
        e->db.ejecutar("DELETE FROM puntos_emergencia WHERE ruta_id = ?", {ruta});
        const Punto casa = Rutas::leer(e->db, ruta).casa();
        for (int i = 1; i <= cuantos; ++i) {
            const Punto p = Geo::desplazar(casa, -metros * i, 60 * (i % 3));
            e->db.ejecutar("INSERT INTO puntos_emergencia VALUES (?,?,?,?)", {ruta, QString("P%1").arg(i), p.lat, p.lon});
        }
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

// Hace de visor de PDF: apunta lo que se abre y no abre nada de verdad.
class Visor : public QObject
{
    Q_OBJECT
public:
    QList<QUrl> abiertos;
public slots:
    void abrir(const QUrl &url) { abiertos << url; }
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
        QVERIFY(!p.activo("nuevaMision"));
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

    // Fallo 66: con cualquier número de puntos se puede pulsar todo lo que se ve en «Elegir destino».
    void destinosSinTapar_data()
    {
        QTest::addColumn<int>("puntos");
        QTest::addColumn<bool>("gps");
        for (int n : {1, 3, 4, 5, 6, 9}) {
            QTest::addRow("%d con GPS", n) << n << true;
            QTest::addRow("%d sin GPS", n) << n << false;
        }
    }
    void destinosSinTapar()
    {
        QFETCH(int, puntos);
        QFETCH(bool, gps);
        Programa p;
        p.piloto();
        p.ponerPuntos(puntos);
        p.despegar(110);
        p.dron.provocar(Fallo::BateriaNoAlcanza, true);
        p.pasar(1.5);
        if (!gps)
            p.dron.provocar(Fallo::Gps, true);
        p.pasar(1.5);
        for (int i = 0; i < 3 && p.e->asistente.tipo() == "reconocer"; ++i) {
            QVERIFY(p.pulsar("reconocer"));
            p.pasar(1);
        }
        QCOMPARE(p.e->asistente.codigo(), "ALM-01");
        QVERIFY(p.pulsar("botonAsistente"));
        QCOMPARE(p.seLee("Elegir destino"), true);
        p.captura(QString("F07c-%1%2").arg(puntos).arg(gps ? "" : "-G"));

        QSet<QString> vistos;
        const int grupos = !gps || puntos <= 3 ? 1 : (puntos + 1) / 2;
        for (int grupo = 0; grupo < grupos; ++grupo) {
            QTest::qWait(20);
            QCOMPARE(p.tapados("volverAsistente") + p.tapados("botonAsistente"), QStringList());
            QStringList nombres;
            Programa::nombres(p.ventana->contentItem(), nombres);
            const double tope = Programa::enVentana(p.buscar("volverAsistente")).top();
            for (const QString &n : std::as_const(nombres)) {
                if (!n.startsWith("opcion_") && n != "noDisponibles")
                    continue;
                QVERIFY2(Programa::enVentana(p.buscar(n)).bottom() <= tope - 16, qPrintable(n));
                if (n == "noDisponibles" || n == "opcion_mas")
                    continue;
                QCOMPARE(p.tapados(n), QStringList());
                p.pasar(0.6);
                QVERIFY(p.pulsar(n));                        // con el ratón, no con la orden
                QCOMPARE("opcion_" + p.e->asistente.elegida(), n);
                vistos << n;
            }
            if (grupos > 1) {
                p.pasar(0.6);
                QVERIFY(p.pulsar("opcion_mas"));
            }
        }
        QCOMPARE(vistos.size(), (gps ? puntos : 0) + 1);     // todos los destinos y «Aterrizar aquí»
        p.pasar(0.6);
        QVERIFY(p.pulsar("opcion_aqui"));
        QVERIFY(p.pulsar("botonAsistente"));
        QVERIFY(p.seLee("Confirmar aterrizaje"));
        QVERIFY(p.pulsar("volverAsistente"));                // «Cancelar»
        QCOMPARE(p.e->asistente.elegida(), "aqui");
    }

    // Fallo 66 y D34: un doble clic en «Ver otros destinos» no pasa dos grupos.
    void otrosDestinosConDobleClic()
    {
        Programa p;
        p.piloto();
        p.ponerPuntos(6);
        p.despegar(110);
        p.dron.provocar(Fallo::BateriaNoAlcanza, true);
        p.pasar(1);
        QVERIFY(p.pulsar("reconocer"));
        p.pasar(1);
        QVERIFY(p.pulsar("botonAsistente"));
        p.pasar(1);
        p.dobleClic(Programa::enVentana(p.buscar("opcion_mas")).center());
        QVERIFY(p.seLee("Ver otros 2 destinos"));
        QVERIFY(!p.activo("botonAsistente"));
        QVERIFY(p.seLee("Confirmar destino\n(elija uno)"));
        p.captura("F07c-6b");

        // La batería baja con la lista abierta y el elegido deja de alcanzar: sigue en su hueco, en gris y sin elegir.
        const QStringList antes = p.e->asistente.opciones()->columna("opcion");
        const QString elegido = antes.first();
        QVERIFY(p.pulsar("opcion_" + elegido));
        QCOMPARE(p.e->asistente.elegida(), elegido);
        p.dron.provocar(Fallo::Viento, true);
        QVERIFY(p.hasta([&] { return p.e->asistente.elegida().isEmpty(); }));
        QCOMPARE(p.e->asistente.opciones()->columna("opcion"), antes);
        QVERIFY(p.seLee(elegido + " · no llega"));
        QVERIFY(p.seLee("No disponible: la batería no alcanza"));
        QVERIFY(!p.activo("botonAsistente"));
        p.captura("F07c-N");
        p.pasar(1);
        QVERIFY(p.pulsar("opcion_" + elegido));              // gris: no se puede pulsar
        QCOMPARE(p.e->asistente.elegida(), "");
        QVERIFY(p.pulsar("opcion_aqui"));
        QVERIFY(p.activo("botonAsistente"));
    }

    // Fallo 70: una alarma del registro se abre y se lee entera. Las demás filas no se eligen.
    void unaAlarmaSeAbreDesdeElRegistro()
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("Registro de eventos"));
        QVERIFY(!p.seLee("Pulse una alarma para ver su detalle"));                     // todavía no hay ninguna
        p.e->registro.anotar("Alarma", "Media", "Una que ya no está en la base");      // evento sin su alarma
        QVERIFY(p.pulsar("Inicio"));
        p.despegar(40);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_viento"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-05"); }, 60));
        QVERIFY(p.pulsar("Registro de eventos"));
        QVERIFY(p.seLee("Pulse una alarma para ver su detalle"));
        p.captura("F08");
        ListaDatos *lista = p.e->registro.lista();
        auto posicion = [&](const QString &accion, bool alarma) {
            for (int i = 0; i < lista->cuenta(); ++i) {
                if (lista->fila(i)["esAlarma"].toBool() == alarma && (accion.isEmpty() || lista->fila(i)["accion"] == accion))
                    return i;
            }
            return -1;
        };
        const int viento = posicion("Viento fuerte", true), rara = posicion("Una que ya no está en la base", true);
        QVERIFY(viento >= 0 && rara > viento + 1);
        p.pulsar(qPrintable("fila_" + QString::number(posicion("", false))));
        QVERIFY(!p.buscar("accion_0"));                      // un evento que no es alarma no se elige
        QVERIFY(p.pulsar(qPrintable("fila_" + QString::number(viento))));
        QCOMPARE(Programa::enVentana(p.buscar("accion_0")).left(), 1728.0);
        p.captura("F08-S");
        QTest::keyClick(p.ventana, Qt::Key_Down);            // se salta las filas de en medio
        QVERIFY(p.seLee("Abrir\n(sin detalle)"));
        QVERIFY(!p.activo("accion_0"));
        p.captura("F08-sin-detalle");
        QCOMPARE(p.motivo("accion_0"), "No se encuentra el detalle de esta alarma");
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QVERIFY(!p.buscar("detalle_mensaje"));
        QTest::keyClick(p.ventana, Qt::Key_Down);            // no hay más: se queda
        QVERIFY(!p.activo("accion_0"));
        QTest::keyClick(p.ventana, Qt::Key_Up);
        QVERIFY(p.activo("accion_0"));
        QTest::keyClick(p.ventana, Qt::Key_Return);

        auto lee = [&p](const char *dato) { return p.buscar(QString("detalle_") + dato)->property("text").toString(); };
        QVERIFY(p.buscar("detalle_mensaje"));
        QCOMPARE(lee("mensaje"), "Viento fuerte");
        QCOMPARE(lee("Dron y piloto"), "DRN-01 · Javier");
        QCOMPARE(lee("Reconocida"), "Todavía no");
        QCOMPARE(lee("Causa"), "Viento por encima del límite");
        QVERIFY(!p.seLee("ALM-05"));
        QCOMPARE(Programa::enVentana(p.buscar("velo")).top(), 160.0);
        QCOMPARE(Programa::enVentana(p.buscar("cerrarDialogo")), QRectF(480 + 716, 284 + 584, 212, 64));
        p.captura("F08-D");
        p.pasar(1);
        QVERIFY(p.pulsar("reconocerBanda"));                 // la banda se sigue usando, y el detalle cambia solo
        QVERIFY(lee("Reconocida").endsWith(" · Javier"));
        QCOMPARE(lee("Resuelta"), "Todavía no. La alarma sigue activa");
        p.dron.provocar(Fallo::Viento, false);
        QVERIFY(p.hasta([&] { return !p.e->alarmas.activa("ALM-05"); }, 30));
        QVERIFY(!lee("Resuelta").startsWith("Todavía"));
        p.captura("F08-D-resuelta");
        QTest::keyClick(p.ventana, Qt::Key_Escape);          // también después de pulsar en la banda
        QVERIFY(!p.buscar("detalle_mensaje"));
        QVERIFY(p.buscar("accion_0"));                       // vuelve con la fila elegida
        p.pasar(1);
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.buscar("detalle_mensaje"));
        QVERIFY(p.pulsar("Inicio") && p.pulsar("Registro de eventos"));
        QVERIFY(!p.buscar("detalle_mensaje"));               // se cierra al cambiar de página
    }

    void laInspectoraTambienAbreLaAlarma()                   // fallo 70
    {
        Programa p;
        p.piloto();
        p.despegar(30);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_viento"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-05"); }, 60));
        QVERIFY(p.pulsar("mando_aterrizar"));
        QVERIFY(p.e->vuelo.confirmarOrden());
        QVERIFY(p.hasta([&] { return p.e->vuelo.aterrizado(); }, 120));
        QVERIFY(p.e->vuelo.terminar());
        p.pasar(1);
        QVERIFY(p.pulsar("salir"));
        p.inspectora();
        QVERIFY(p.pulsar("Registro de eventos"));
        p.captura("F08-I");
        QVERIFY(p.pulsar("filtro_tipo") && p.pulsar("opcion_Alarma"));
        p.pasar(1);
        QTest::qWait(20);
        QTest::mouseDClick(p.ventana, Qt::LeftButton, {}, Programa::enVentana(p.buscar("fila_0")).center().toPoint());
        QVERIFY(p.buscar("detalle_mensaje"));
        QCOMPARE(Programa::enVentana(p.buscar("velo")).top(), 88.0);
        QCOMPARE(Programa::enVentana(p.buscar("cerrarDialogo")).top(), 248.0 + 584);
        p.captura("F08-ID");
        p.pasar(1);
        QVERIFY(p.pulsar("cerrarDialogo"));
        p.captura("F08-IS");
    }

    // Con la batería que ya no alcanza, «Batería baja» sale en gris y dice por qué (F07-D2).
    void bateriaBajaDicePorQueNoSePuede()
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("simular"));
        QVERIFY(!p.seLee("No disponible: ya no alcanza para volver"));
        QVERIFY(p.pulsar("situacion_noAlcanza"));
        p.pasar(1);
        QVERIFY(p.pulsar("simular"));
        QVERIFY(p.seLee("No disponible: ya no alcanza para volver"));
        p.captura("F07-D2");
        QVERIFY(p.pulsar("situacion_bateria"));              // no hace nada y el menú sigue abierto
        QVERIFY(p.buscar("situacion_bateria"));
        QCOMPARE(p.e->simulacion.texto(), "Simulando: batería insuficiente");
        p.pasar(1);
        QVERIFY(p.pulsar("situacion_normal"));
        p.pasar(1);
        QVERIFY(p.pulsar("simular"));
        QVERIFY(!p.seLee("No disponible: ya no alcanza para volver"));
        p.captura("F07-D9-normal");
    }

    // Fallo 71: «Abrir informe» abre el PDF. Sin informe no se puede, y si el archivo falla se dice qué hacer.
    void elHistoricoAbreElInforme()
    {
        Programa p;
        Visor visor;
        QDesktopServices::setUrlHandler("file", &visor, "abrir");      // ninguna prueba abre el visor de verdad
        p.inspectora();
        const int id = p.e->db.valor("SELECT id FROM inspecciones WHERE estado = 'Completada'").toInt();
        QVERIFY(id > 0);
        QVERIFY(p.pulsar("Histórico de revisiones"));
        QCOMPARE(p.buscar("pieLista")->property("text").toString(), "Pulse una fila para abrir su informe");
        auto fila = [&p](int id) { return "fila_" + QString::number(p.e->historicos.revisiones()->posicionDe(id)); };
        QVERIFY(p.pulsar(fila(id)));
        QVERIFY(p.seLee("Abrir informe\n(sin informe)"));
        QVERIFY(!p.activo("accion_0"));
        QVERIFY(p.seLee("Esta inspección todavía no tiene informe. Se hace en «Inspecciones»."));
        p.captura("F16-CS");
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QCOMPARE(p.e->navegacion.pagina(), "revisiones");
        QVERIFY(visor.abiertos.isEmpty() && !p.buscar("problemaInforme"));

        // Con informe
        Informes &i = p.e->informes;
        const QString lejos = p.carpeta.path() + "/Una carpeta con un nombre muy largo para el informe/Inspecciones de la linea de media tension";
        QVERIFY(QDir().mkpath(lejos));
        QVERIFY(i.elegirCarpeta(QUrl::fromLocalFile(lejos)) && i.preparar(id));
        QVERIFY(i.firmar({QVariant(QVariantList{QVariantMap{{"x", 0.1}, {"y", 0.5}}, QVariantMap{{"x", 0.9}, {"y", 0.4}}})}));
        QVERIFY(i.exportar());
        QVERIFY(!p.seLee("Esta inspección todavía no tiene informe. Se hace en «Inspecciones»."));
        QCOMPARE(Programa::enVentana(p.buscar("accion_0")).left(), 1688.0);
        QCOMPARE(p.buscar("accion_0")->width(), 184.0);
        p.captura("F16-ECS");
        p.dobleClic("accion_0");
        QCOMPARE(visor.abiertos, QList<QUrl>{QUrl::fromLocalFile(i.pdf())});       // una sola vez (fallo 87)
        QCOMPARE(p.e->navegacion.pagina(), "revisiones");
        QTest::keyClick(p.ventana, Qt::Key_Down);
        QTest::keyClick(p.ventana, Qt::Key_Up);
        p.pasar(1);
        QVERIFY(p.pulsar(fila(id)));
        QTest::keyClick(p.ventana, Qt::Key_Return);          // Intro, lo mismo
        QCOMPARE(visor.abiertos.size(), 2);

        // El archivo ya no está
        const QString pdf = i.pdf();
        QVERIFY(QFile::rename(pdf, pdf + ".movido"));
        p.pasar(1);
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.seLee("No se encuentra el informe"));
        QCOMPARE(visor.abiertos.size(), 2);
        p.captura("F16-F");
        QTest::keyClick(p.ventana, Qt::Key_Escape);
        QVERIFY(!p.buscar("problemaInforme"));
        p.pasar(1);
        QVERIFY(p.pulsar("accion_0"));
        p.pasar(1);
        QVERIFY(p.pulsar("irInspeccion"));
        QCOMPARE(p.e->navegacion.pagina(), "hallazgos");     // F14, donde se hace otra vez
        QVERIFY(p.pulsar("Histórico de revisiones"));
        QVERIFY(!p.buscar("problemaInforme"));

        // El sistema no puede abrirlo. Solo sin pantalla: en un escritorio de verdad se abriría el visor.
        QDesktopServices::unsetUrlHandler("file");
        if (QGuiApplication::platformName() != "offscreen")
            return;
        QVERIFY(QFile::rename(pdf + ".movido", pdf));
        QVERIFY(p.pulsar(fila(id)));
        p.pasar(1);
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.seLee("No se puede abrir el informe"));
        QVERIFY(!p.buscar("irInspeccion"));
        p.captura("F16-F-sin-programa");
        QVERIFY(p.pulsar("cerrarDialogo"));
        QVERIFY(!p.buscar("problemaInforme"));
    }

    // Fallo 72: registrarse y entrar, con el ratón, el teclado y todos los errores.
    void registrarseYEntrar()
    {
        Programa p;
        auto texto = [&p](const char *n) { return p.buscar(n)->property("text").toString(); };
        auto error = [&p](const char *n) { return p.buscar(n)->property("error").toString(); };
        auto dentro = [&p](const char *n) { return p.buscar(n)->property("texto").toString(); };
        auto tarjeta = [&p] { return Programa::enVentana(p.buscar("tarjetaAcceso")); };
        QCOMPARE(tarjeta(), QRectF(580, 304, 760, 472));
        QVERIFY(p.seLee("¿Todavía no tiene usuario?"));
        p.captura("F01");
        QVERIFY(p.pulsar("registrarse"));
        QCOMPARE(tarjeta(), QRectF(580, 312, 760, 456));
        QCOMPARE(texto("pasoAcceso"), "Registrarse · paso 1 de 3");
        QCOMPARE(texto("textoAcceso"), "¿Qué rol va a tener?");
        QVERIFY(!p.buscar("registrarse"));
        p.captura("F01-R1");
        QVERIFY(p.pulsar("atras"));
        QVERIFY(p.buscar("registrarse"));
        QVERIFY(p.pulsar("registrarse") && p.pulsar("rol_piloto"));

        QCOMPARE(tarjeta(), QRectF(580, 228, 760, 624));
        QCOMPARE(texto("pasoAcceso"), "Registrarse · paso 2 de 3");
        QCOMPARE(texto("textoAcceso"), "Se registra como piloto");
        QCOMPARE(texto("faltaAcceso"), "Falta: nombre, usuario");
        QVERIFY(!p.activo("continuar"));
        p.captura("F01-R2");
        p.teclear(QString(45, 'x'));                         // el foco ya está en el primero
        QCOMPARE(dentro("campoAcceso").size(), 40);
        QVERIFY(p.escribir("campoSegundo", QString(25, 'y')));
        QCOMPARE(dentro("campoSegundo").size(), 20);
        QVERIFY(p.escribir("campoAcceso", "Javier") && p.escribir("campoSegundo", "elena"));
        QTest::keyClick(p.ventana, Qt::Key_Return);          // Intro, como el botón
        QCOMPARE(error("campoAcceso"), "Ya hay alguien con ese nombre. Añada un apellido.");
        QCOMPARE(error("campoSegundo"), "Ese usuario ya existe. Elija otro.");
        p.captura("F01-R2X");
        QTest::keyClick(p.ventana, Qt::Key_A, Qt::ControlModifier);
        p.teclear("Marta");                                  // el foco ha ido al primero
        QCOMPARE(dentro("campoAcceso"), "Marta");
        QCOMPARE(error("campoAcceso"), "");
        QVERIFY(error("campoSegundo") != "");
        QVERIFY(p.escribir("campoSegundo", "marta gil") && p.pulsar("continuar"));
        QCOMPARE(error("campoSegundo"), "El usuario no puede llevar espacios.");
        QVERIFY(p.escribir("campoSegundo", "marta") && p.pulsar("continuar"));

        QCOMPARE(texto("pasoAcceso"), "Registrarse · paso 3 de 3");
        QCOMPARE(texto("textoAcceso"), "Se registra como piloto: marta");
        QCOMPARE(texto("faltaAcceso"), "Falta: contraseña, repetir la contraseña");
        QCOMPARE(dentro("campoAcceso") + dentro("campoSegundo"), "");
        p.captura("F01-R3");
        p.teclear("clave-secreta");
        QVERIFY(p.escribir("campoSegundo", "clave-secrets") && p.pulsar("continuar"));
        QCOMPARE(error("campoSegundo"), "Las dos contraseñas no son iguales. Escríbalas otra vez.");
        QCOMPARE(dentro("campoAcceso") + dentro("campoSegundo"), "");
        p.captura("F01-R3X");
        p.teclear("corta");                                  // el foco ha vuelto a la primera
        QCOMPARE(dentro("campoAcceso"), "corta");
        QVERIFY(p.escribir("campoSegundo", "corta") && p.pulsar("continuar"));
        QCOMPARE(error("campoAcceso"), "Escriba 8 caracteres como mínimo.");
        QCOMPARE(error("campoSegundo"), "");
        p.teclear("clave-secreta");
        QVERIFY(p.pulsar("atras"));                          // conserva los datos, no la contraseña
        QCOMPARE(dentro("campoAcceso"), "Marta");
        QCOMPARE(dentro("campoSegundo"), "marta");
        QVERIFY(p.pulsar("continuar"));
        QCOMPARE(dentro("campoAcceso") + dentro("campoSegundo"), "");
        p.teclear("clave-secreta");
        QVERIFY(p.escribir("campoSegundo", "clave-secreta") && p.pulsar("continuar"));

        QCOMPARE(tarjeta(), QRectF(580, 276, 760, 528));
        QCOMPARE(texto("pasoAcceso"), "Paso 3 de 3");
        QCOMPARE(texto("textoAcceso"), "Entra como piloto: marta");
        QCOMPARE(Programa::enVentana(p.buscar("avisoAcceso")), QRectF(580, 204, 760, 56));
        QVERIFY(p.seLee("Usuario creado. Escriba la contraseña para entrar."));
        QVERIFY(!p.buscar("campoSegundo"));
        p.captura("F01-RF");
        p.teclear("clave-secreta");
        QVERIFY(p.pulsar("continuar"));
        QCOMPARE(p.e->sesion.paso(), "dentro");
        QCOMPARE(p.e->sesion.nombre(), "Marta");
        QVERIFY(!p.buscar("avisoAcceso"));
    }

    // Fallo 72: la doble pulsación no pasa dos pasos (D34), y una inspectora nueva también puede registrarse.
    void registrarseSinSaltarPasos()
    {
        Programa p;
        p.dobleClic("registrarse");
        QCOMPARE(p.e->sesion.paso(), "registroRol");
        p.pasar(1);
        p.dobleClic("rol_inspector");
        QCOMPARE(p.e->sesion.paso(), "registroDatos");
        p.captura("F01-RI2");
        p.teclear("Ana Gil");
        QVERIFY(p.escribir("campoSegundo", "ana"));
        p.dobleClic("continuar");
        QCOMPARE(p.e->sesion.paso(), "registroClave");
        p.captura("F01-RI3");
        p.pasar(1);
        p.dobleClic("atras");
        QCOMPARE(p.e->sesion.paso(), "registroDatos");
        p.pasar(1);
        QVERIFY(p.pulsar("continuar"));
        p.teclear("clave-secreta");
        QVERIFY(p.escribir("campoSegundo", "clave-secreta"));
        p.dobleClic("continuar");
        QCOMPARE(p.e->sesion.paso(), "contrasena");
        QCOMPARE(p.e->sesion.error(), "");
        p.captura("F01-RIF");
        p.pasar(1);
        p.teclear("clave-secreta");
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QCOMPARE(p.e->sesion.paso(), "dentro");
    }

    // Fallo 68: un solo paso. Se pulsa el mando que nombra la banda y la alarma queda reconocida.
    void conElMandoBastaParaReconocer()
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        auto banda = [&p] { return p.buscar("bandaTexto")->property("text").toString(); };
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_ruta"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-07"); }, 60));
        QVERIFY(banda().startsWith("Fuera de la ruta · Pulse «Volver a la ruta» · "));
        QCOMPARE(Programa::enVentana(p.buscar("reconocerBanda")), QRectF(1688, 96, 200, 56));
        QVERIFY(p.seLee("opcional"));
        QVERIFY(p.buscar("mando_ruta")->property("principal").toBool());
        p.captura("F07-07");
        QVERIFY(p.pulsar("mando_ruta"));
        QVERIFY(!p.buscar("reconocerBanda"));
        QVERIFY(p.buscar("bandaReconocida"));
        QVERIFY(banda().startsWith("Fuera de la ruta · Volviendo a la ruta · "));
        p.pasar(1);
        p.captura("F07-07v");
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 0; }, 120));
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_altitud"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-08"); }, 60));
        QVERIFY(banda().startsWith("Altitud máxima superada · Descienda con la emisora · "));
        QVERIFY(p.buscar("reconocerBanda") && !p.seLee("opcional"));
        p.captura("F07-08");
        QVERIFY(p.pulsar("reconocerBanda"));
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_normal"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 0; }, 60));
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_bateria"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-02"); }, 60));
        p.dron.provocar(Fallo::Viento, true);                // dos a la vez: la lista sigue la misma regla
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 2; }, 60));
        QVERIFY(!p.buscar("bandaTexto")->property("truncated").toBool());
        p.captura("F07-02-dos");
        QVERIFY(p.pulsar("verAlarmas"));
        QVERIFY(p.buscar("reconocer_ALM-02") && p.buscar("reconocer_ALM-05"));
        QCOMPARE(p.buscar("reconocer_ALM-02")->property("nota").toString(), "opcional");
        p.captura("F07-2-lista");
        QVERIFY(p.pulsar("mando_casa"));                     // resuelve las dos: reconoce las dos
        QVERIFY(!p.buscar("reconocer_ALM-02") && !p.buscar("reconocer_ALM-05"));
        p.pasar(1);
        p.captura("F07-02-casa");
    }

    // Fallo 69: un recuadro por grupo, con sus datos dentro. En la brújula no se corta ninguna cifra.
    void laTelemetriaVaEnTresRecuadros()
    {
        Programa p;
        p.piloto();
        p.despegar(20);
        const QHash<QString, QStringList> grupos = {{"grupoVuelo", {"dato_posicion", "dato_altitud", "dato_velocidad", "dato_rumbo"}},
                                                    {"grupoDron", {"dato_bateria", "dato_enlace"}},
                                                    {"grupoMision", {"dato_mision", "dato_modo"}}};
        auto mirar = [&] {
            for (auto g = grupos.begin(); g != grupos.end(); ++g) {
                QQuickItem *grupo = p.buscar(g.key());
                QVERIFY(grupo);
                const QRectF zona = Programa::enVentana(grupo);
                QCOMPARE(zona.top(), 176.0);
                QCOMPARE(zona.bottom(), 292.0);                      // a 12 del PNR
                QCOMPARE(grupo->property("color").value<QColor>(), QColor("white"));    // también con alarma o dato viejo
                for (const QString &d : g.value()) {
                    QQuickItem *dato = Programa::buscarEn(grupo, d);
                    QVERIFY2(dato, qPrintable(d));
                    QVERIFY(zona.adjusted(8, 8, -8, -8).contains(Programa::enVentana(dato)));
                }
            }
            const QRectF brujula = Programa::enVentana(p.buscar("dato_rumbo"));
            int cifras = 0;
            for (int g = 0; g < 360; g += 30) {
                if (QQuickItem *c = p.buscar("cifra_" + QString::number(g))) {
                    ++cifras;
                    QVERIFY(brujula.contains(Programa::enVentana(c)));
                }
            }
            QVERIFY(cifras >= 3);
        };
        QCOMPARE(Programa::enVentana(p.buscar("grupoVuelo")).left(), 32.0);
        QCOMPARE(Programa::enVentana(p.buscar("grupoDron")).left(), 988.0);
        QCOMPARE(Programa::enVentana(p.buscar("grupoMision")).left(), 1400.0);
        QCOMPARE(Programa::enVentana(p.buscar("grupoMision")).right(), 1888.0);
        for (int i = 0; i < 60; ++i) {                       // la brújula da casi toda la vuelta
            mirar();
            p.pasar(2);
        }
        p.captura("F07-telemetria");
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_gps"));
        p.pasar(2);
        mirar();
        QVERIFY(p.seLee("Posición · ALTA"));
        p.captura("F07-telemetria-gps");
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_enlace"));
        p.pasar(5);
        mirar();
        QVERIFY(p.seLee("Enlace · ALTA"));
        p.captura("F07-telemetria-enlace");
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

        // Fallo 16: con la lista abierta y sin panel, el mapa ocupa el resto y su leyenda sigue al pie.
        // Con una sola alarma no sale «Ver alarmas»: se abre la lista como lo haría el botón.
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_viento"));
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-05"); }, 60));
        p.buscar("pantalla")->property("item").value<QObject *>()->setProperty("listaAbierta", true);
        p.pasar(0.2);
        QVERIFY(p.buscar("tituloAlarmas"));
        QCOMPARE(p.buscar("mapaVuelo")->width(), 1344.0);
        QCOMPARE(p.rotulosMal("mapaVuelo"), QStringList());
        p.captura("F07-lista-sin-panel");
    }

    void accesoConElCampoVacio()                             // fallo 8
    {
        Programa p;
        QVERIFY(p.pulsar("rol_piloto"));
        QVERIFY(!p.activo("continuar"));        // sin usuario
        QVERIFY(p.seLee("Falta: usuario"));
        QTest::keyClick(p.ventana, Qt::Key_Return);          // Intro tampoco hace nada
        QCOMPARE(p.e->sesion.paso(), "usuario");
        QCOMPARE(p.e->sesion.error(), "");
        p.teclear("javier");
        QVERIFY(p.activo("continuar"));
        QVERIFY(!p.buscar("faltaAcceso"));
        // Doble clic en «Continuar»: el segundo cae en «Entrar», que está deshabilitado sin contraseña.
        QVERIFY(p.pulsar("continuar"));
        QVERIFY(p.pulsar("continuar"));
        QCOMPARE(p.e->sesion.paso(), "contrasena");
        QCOMPARE(p.e->sesion.error(), "");                   // sin «Falta: contraseña» en rojo
        QVERIFY(!p.activo("continuar"));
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

    // Los fallos 11 y 65 juntos: durante un vuelo entero ningún rótulo pisa nada, y el dron no pasa por los botones.
    void losRotulosNoTapanNadaEnVuelo()
    {
        Programa p;
        p.piloto();
        p.despegar(10);
        QTest::qWait(60);
        int mirados = 0, vistos = 0;
        auto mirar = [&](double segundos) {
            for (double t = 0; t < segundos; t += 0.5) {
                p.pasar(0.5);
                const QStringList mal = p.rotulosMal("mapaVuelo");
                QVERIFY2(mal.isEmpty(), qPrintable(QString("%1 s: %2").arg(mirados / 2).arg(mal.join(", "))));
                ++mirados;
                vistos += p.buscar("rotulo_dron") != nullptr;
            }
        };
        mirar(100);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_enlace"));
        mirar(6);                                            // «DRN-01 · hace 3 s», más largo
        p.captura("F07-03a-rotulo");
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_normal"));
        QVERIFY(p.hasta([&] { return p.e->asistente.tipo() == "recuperado"; }, 20));
        QVERIFY(p.pulsar("opcion_manual"));
        p.pasar(3);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_geovalla"));
        mirar(20);                                           // sale de la zona y se queda fuera, en hover
        QVERIFY(p.e->alarmas.fueraDeZona());
        QVERIFY(p.seLee("Fuera de la zona permitida"));
        QVERIFY(p.buscar("franjaFuera"));
        p.captura("F07-06a-rotulos");
        QVERIFY2(vistos > mirados * 0.9, qPrintable(QString("Se ve %1 de %2 veces").arg(vistos).arg(mirados)));
    }

    // Fallo 65: con muchos puntos juntos, el que no cabe no se enseña. Los que se ven, se leen.
    void losRotulosDeLosDestinosNoSePisan()
    {
        Programa p;
        p.piloto();
        p.ponerPuntos(9);
        p.despegar(110);
        p.dron.provocar(Fallo::BateriaNoAlcanza, true);
        p.pasar(1);
        QVERIFY(p.pulsar("reconocer"));
        p.pasar(1);
        QVERIFY(p.pulsar("botonAsistente"));
        p.pasar(1);
        QCOMPARE(p.rotulosMal("mapaVuelo"), QStringList());
        QStringList nombres;
        Programa::nombres(p.buscar("mapaVuelo"), nombres);
        QVERIFY(nombres.filter("rotulo_").size() >= 3);      // el dron y alguno más
        QCOMPARE(nombres.filter("lugar_").size(), 10);       // los símbolos siguen todos
        p.captura("F07c-9-mapa");
        for (int i = 0; i < 3; ++i) {                        // al ampliar hay sitio para más
            QVERIFY(p.pulsar("acercar"));
            p.pasar(1);
            QCOMPARE(p.rotulosMal("mapaVuelo"), QStringList());
        }
    }

    // Fallo 84: los datos de «Seguridad» se parten en líneas con su letra y empujan lo de debajo.
    void losDatosLargosNoSeEncogen()
    {
        auto mirar = [](Programa &p, const QStringList &debajo) {
            QTest::qWait(60);
            QRectF anterior;
            for (const QString &n : debajo) {
                QQuickItem *t = p.buscar(n);
                const QRectF zona = t ? Programa::enVentana(t) : p.deTexto(n);
                QVERIFY2(zona.top() >= anterior.bottom() && zona.right() <= 1888 - 24, qPrintable(n));
                if (n.startsWith("valor_")) {
                    QVERIFY2(t->property("fontSizeMode").toInt() == 0 && t->property("font").value<QFont>().pixelSize() >= 18, qPrintable(n));
                    QVERIFY2(t->property("contentWidth").toDouble() <= t->width() && t->property("contentHeight").toDouble() <= t->height(), qPrintable(n));
                }
                anterior = zona;
            }
        };
        for (const int puntos : {1, 3, 4, 9}) {
            Programa p;
            p.piloto();
            p.ponerPuntos(puntos, 100);
            QVERIFY(p.e->navegacion.abrirMision(p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt()));
            if (puntos == 9) {                               // y la ruta sale de la zona en cuatro tramos
                for (int w : {2, 5, 8, 11})
                    p.e->planificador.moverWaypoint(w, 39.475, -0.34);
                QCOMPARE(p.e->planificador.tramosFuera().count(","), 2);
            }
            mirar(p, {"valor_Consumo", "Seguridad", "valor_Geovalla", "valor_Puntos de emergencia", "Mapa offline", "descargarMapa", "seguir"});
            QCOMPARE(p.buscar("valor_Puntos de emergencia")->property("lineCount").toInt(), puntos == 1 ? 1 : 2);
            QCOMPARE(p.tapados("descargarMapa"), QStringList());
            p.captura(QString("F04-%1-puntos").arg(puntos));
            if (puntos < 9)
                continue;
            QStringList leido;                               // el rótulo del mapa lleva el mismo límite (fallo 92)
            Programa::textos(p.buscar("rotulo_tramo"), leido);
            QCOMPARE(leido.join("").replace(QChar::Nbsp, ' '), "Tramo 1–3, 4–6, 7–9 y 1 más fuera de la zona");
            QCOMPARE(p.rotulosMal("mapa"), QStringList());
            for (int k = 0; k < 10; ++k) {                   // con muchos más, F06 lleva el mismo límite y cabe (D52)
                p.e->planificador.ponerWaypoint(39.4605, -0.3455);
                p.e->planificador.ponerWaypoint(39.4605, -0.3450);
                p.e->planificador.ponerWaypoint(39.475, -0.34);
            }
            p.pasar(1);
            QVERIFY(p.pulsar("seguir"));
            QTest::qWait(40);
            for (const QString &t : {p.e->prevuelo.comprobaciones()->fila(0)["detalle"].toString(), p.e->prevuelo.consejo()}) {
                QQuickItem *escrito = Programa::porTexto(p.ventana->contentItem(), t);
                QVERIFY2(escrito && !escrito->property("truncated").toBool(), qPrintable(t));
                QVERIFY2(QString(t).replace(QChar::Nbsp, ' ').contains(QRegularExpression("(4–6, 7–9|2, 5, 8) y \\d+ más")), qPrintable(t));
            }
            p.captura("F06-muchos-tramos");
        }
        Programa p;                                          // F09-V, con el nombre más largo que se puede escribir
        p.e->db.ejecutar("UPDATE usuarios SET nombre = ? WHERE usuario = 'javier'", {QString(40, 'W')});
        p.piloto();
        QVERIFY(p.pulsar("Histórico de vuelos") && p.pulsar("fila_0"));
        p.pasar(1);
        QVERIFY(p.pulsar("accion_1"));
        QVERIFY(p.buscar("valor_Piloto"));
        mirar(p, {"valor_Piloto", "valor_Dron", "valor_Duración", "valor_Distancia", "valor_Waypoints", "tituloAlarmasVuelo", "volver"});
        QCOMPARE(p.buscar("valor_Piloto")->property("text").toString().size(), 40);
        p.captura("F09-V-40-letras");
    }

    // Fallo 85: la tercera alarma no cabe. La lista lo dice y las que faltan por reconocer van antes.
    void laListaDiceCuantasAlarmasQuedan()
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        auto provocar = [&p](Fallo f, const char *codigo) {
            p.dron.provocar(f, true);
            QVERIFY(p.hasta([&] { return p.e->alarmas.activa(codigo); }, 60));
        };
        provocar(Fallo::BateriaBaja, "ALM-02");
        provocar(Fallo::Viento, "ALM-05");
        p.pasar(1);
        QVERIFY(p.pulsar("verAlarmas"));
        QTest::qWait(60);
        QVERIFY(!p.buscar("masAlarmas"));                      // caben las dos
        const QRect aqui(32 + 16, 376 + 488, 60, 20);        // sobre «Cerrar», donde salía el rombo
        const QImage limpia = p.ventana->grabWindow().copy(aqui);
        provocar(Fallo::Enlace, "ALM-03");
        QTest::qWait(60);
        QCOMPARE(p.buscar("masAlarmas")->property("text").toString(), "Hay 1 alarma más abajo");
        QVERIFY(p.buscar("masAlarmas")->property("lineCount").toInt() == 1 && Programa::enVentana(p.buscar("masAlarmas")).right() <= 504);
        QCOMPARE(p.ventana->grabWindow().copy(aqui), limpia);
        QVERIFY(p.pulsar("reconocer"));                      // la alta ya está vista: pasa detrás
        p.pasar(1);
        QTest::qWait(60);
        QCOMPARE(p.e->alarmas.lista()->columna("codigo").last(), "ALM-03");
        QCOMPARE(p.e->alarmas.principal()["codigo"].toString(), "ALM-03");            // la banda no cambia
        const QRectF lista(48, 456, 456, 392);
        for (const char *b : {"reconocer_ALM-02", "reconocer_ALM-05"})
            QVERIFY2(p.buscar(b) && lista.contains(Programa::enVentana(p.buscar(b))), b);
        QCOMPARE(p.ventana->grabWindow().copy(aqui), limpia);
        p.captura("F07-2C-3-alarmas");
        p.arrastrar("tituloAlarmas", {0, 0});
        // Al arrastrarla dice las que faltan por reconocer y quedan por encima (fallo 89), y ningún icono se sale (fallo 90)
        QQuickItem *tarjetas = p.buscar("tarjetasAlarmas");
        auto arrastrada = [&](double y) {
            tarjetas->setProperty("contentY", y);
            QTest::qWait(60);
            QQuickItem *t = p.buscar("masAlarmas");
            return t ? t->property("text").toString().replace('\n', ' ') + (t->property("contentWidth").toDouble() <= 228
                       && t->property("lineCount").toInt() <= 2 ? "" : " no cabe") : QString();
        };
        const QRect titulo(34, 378, 484, 78), indicadores(32, 160, 488, 214);
        const QImage t0 = p.ventana->grabWindow().copy(titulo), i0 = p.ventana->grabWindow().copy(indicadores);
        for (const double y : {30, 60, 90, 120, 150}) {
            QCOMPARE(arrastrada(y), "Hay 1 alarma más arriba y 1 más abajo");
            QCOMPARE(p.ventana->grabWindow().copy(titulo), t0);
            QCOMPARE(p.ventana->grabWindow().copy(indicadores), i0);
            QCOMPARE(p.ventana->grabWindow().copy(aqui), limpia);
            const int hueco = 456 + 180 + 196 * (y < 98 ? 1 : 0) - int(y) + 4;       // entre dos tarjetas, blanco
            if (hueco > 456 && hueco < 840)
                QCOMPARE(p.ventana->grabWindow().pixelColor(200, hueco), QColor("#FFFFFF"));
        }
        p.captura("F07-2C-3-alarmas-medio");
        QCOMPARE(arrastrada(tarjetas->property("contentHeight").toDouble() - tarjetas->height()), "Hay 1 alarma más arriba");
        p.captura("F07-2C-3-alarmas-final");
        QVERIFY(p.e->alarmas.reconocer("ALM-05"));           // las dos vistas: por encima ya no falta ninguna
        QVERIFY(p.e->alarmas.reconocer("ALM-02"));
        QCOMPARE(arrastrada(tarjetas->property("contentHeight").toDouble() - tarjetas->height()), "");
    }

    // Fallo 90: lo mismo en las alarmas de un vuelo terminado (F09-V).
    void losIconosNoSalenDeLaListaDelVuelo()
    {
        Programa p;
        p.piloto();
        const int vuelo = p.e->db.valor("SELECT id FROM vuelos LIMIT 1").toInt();
        for (int i = 0; i < 4; ++i)
            p.e->db.ejecutar("INSERT INTO alarmas (vuelo_id, codigo, prioridad, mensaje, hora) VALUES (?,'ALM-05','Media','Viento fuerte',"
                             "'2026-12-18 10:4" + QString::number(i) + ":00')", {vuelo});
        p.e->navegacion.verVuelo(vuelo);
        QTest::qWait(60);
        QQuickItem *lista = p.buscar("alarmasVuelo");
        const QRect arriba(1282, 460, 604, 86), abajo(1282, 938, 604, 108);
        const QImage a0 = p.ventana->grabWindow().copy(arriba), b0 = p.ventana->grabWindow().copy(abajo);
        for (double y = 0; y <= lista->property("contentHeight").toDouble() - lista->height(); y += 20) {
            lista->setProperty("contentY", y);
            QTest::qWait(30);
            QCOMPARE(p.ventana->grabWindow().copy(arriba), a0);
            QCOMPARE(p.ventana->grabWindow().copy(abajo), b0);
            if (y == 60)
                p.captura("F09-V-arrastrada");
        }
    }

    // Fallo 91: lo que no ha salido bien, sobre el fondo de la pantalla, va en su recuadro y sin rojo.
    void losAvisosSobreElFondoVanEnUnRecuadro()
    {
        Programa p;
        p.piloto();
        auto mirar = [&p](const char *captura) {
            QTest::qWait(60);
            QQuickItem *a = p.buscar("avisoPantalla");
            QVERIFY2(a, captura);
            p.captura(captura);
            QCOMPARE(a->property("color").value<QColor>(), QColor("#FFFFFF"));
            QVERIFY2(!p.buscar("error"), captura);
            const QRectF caja = Programa::enVentana(a);
            QCOMPARE(caja.size(), QSizeF(608, 96));
            QStringList nombres;
            Programa::nombres(p.ventana->contentItem(), nombres);
            for (const QString &n : std::as_const(nombres)) {
                if (QRegularExpression("^(filtro_.*|filtroDron|exportar|fila_.*|cambiarCarpeta|cajaFirma|atras|banda.*|volverAEditar)$").match(n).hasMatch())
                    QVERIFY2(!Programa::enVentana(p.buscar(n)).intersects(caja), qPrintable(captura + (" tapa " + n)));
            }
        };
        QVERIFY(p.pulsar("Registro de eventos"));
        const QString salida = QFileInfo(p.e->registro.exportar()).path();
        QVERIFY(salida.startsWith(p.carpeta.path() + "/") && QDir(salida).removeRecursively());
        QFile estorbo(salida);                               // un archivo donde tendría que ir la carpeta
        QVERIFY(estorbo.open(QIODevice::WriteOnly));
        p.pasar(1);
        QVERIFY(p.pulsar("exportar"));
        mirar("F08-error");
        p.despegar(30);
        p.dron.provocar(Fallo::Enlace, true);
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-03"); }, 20));
        QVERIFY(p.pulsar("Histórico de vuelos"));
        QVERIFY(!p.e->navegacion.reutilizarRuta(1));         // con el botón deshabilitado solo se llega así
        mirar("F09-error");
    }

    // Fallo 65: la franja está en todos los mapas con geovalla y nada del terreno la pisa.
    void laFranjaDeLeyendaEnCadaMapa()
    {
        Programa p;
        auto franja = [&p](const QStringList &textos) {
            QTest::qWait(60);
            QQuickItem *pie = p.buscar("franjaMapa");
            QQuickItem *terreno = p.buscar("terreno");
            if (!pie || !terreno)
                return false;
            QStringList leidos;
            Programa::textos(pie, leidos);
            const QRectF a = Programa::enVentana(pie), b = Programa::enVentana(terreno);
            if (leidos != textos || a.height() != 36 || b.bottom() != a.top() || a.width() != b.width()) {
                qWarning() << leidos << a << b;
                return false;
            }
            return true;
        };
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(franja({"Sin geovalla"}));                   // F03-N
        p.captura("F03-N-franja");
        QVERIFY(p.pulsar("usarPlantilla") && p.pulsar("ruta_0") && p.pulsar("usarRuta"));
        QVERIFY(franja({"Geovalla · zona permitida"}));
        p.captura("F03-NP-franja");
        const int mision = p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt();
        QVERIFY(p.e->navegacion.abrirMision(mision));
        QVERIFY(franja({"Geovalla · zona permitida"}));      // F04
        p.captura("F04-franja");
        // Ningún waypoint debajo de las herramientas ni de los botones, y todo dentro del terreno
        const QRectF terreno = Programa::enVentana(p.buscar("terreno"));
        for (int i = 1; i <= p.e->planificador.waypoints()->cuenta(); ++i) {
            const QString nombre = QString("waypoint_%1").arg(i);
            QVERIFY(terreno.contains(Programa::enVentana(p.buscar(nombre))));
            QCOMPARE(p.tapados(nombre), QStringList());
        }
        // Un tramo fuera, con su rótulo
        p.arrastrar("waypoint_9", {150, 20});
        p.pasar(0.2);
        QVERIFY(!p.e->planificador.mapa()["fuera"].toList().isEmpty());
        QVERIFY(p.buscar("rotulo_tramo"));
        QCOMPARE(p.rotulosMal("mapa"), QStringList());
        p.captura("F04-X-rotulo");
        p.arrastrar("waypoint_9", {-150, -20});
        QVERIFY(p.e->planificador.mapa()["fuera"].toList().isEmpty());
        p.e->navegacion.abrirMapaOffline();
        QVERIFY(franja({"Geovalla · zona permitida", "Zona que se descarga", "Arrastre las esquinas para cambiarla"}));   // F05
        p.captura("F05-franja");
        QVERIFY(p.pulsar("Histórico de vuelos") && p.pulsar("Línea MT tramo 3") && p.pulsar("accion_1"));
        QVERIFY(franja({"Geovalla · zona permitida", "Prevista", "Volada"}));       // F09-V
        QCOMPARE(p.rotulosMal("mapa"), QStringList());
        p.captura("F09-V-franja");
        p.pasar(1);
        p.despegar(60);
        QVERIFY(franja({"Geovalla · zona permitida", "Prevista", "Volada"}));       // F07
        QCOMPARE(p.buscar("terreno")->height(), 532.0);
        QVERIFY(p.pulsar("mando_aterrizar") && p.pulsar("confirmar"));
        QVERIFY(p.hasta([&] { return p.e->vuelo.aterrizado(); }));
        p.pasar(1);
        QVERIFY(p.pulsar("botonAsistente"));
        p.pasar(1);
        QVERIFY(p.pulsar("salir"));
        p.inspectora();
        const int pendiente = p.inspeccionPendiente();
        QVERIFY(p.e->navegacion.abrirInspeccion(pendiente));
        QVERIFY(franja({"Geovalla · zona permitida"}));      // F12
        p.captura("F12-franja");
        p.e->navegacion.editarRuta({});
        QVERIFY(franja({"Geovalla · zona permitida"}));      // F04-I
        p.captura("F04-I-franja");
        const int hecha = p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
        QVERIFY(p.e->navegacion.abrirInspeccion(hecha));
        QTest::qWait(60);
        QVERIFY(!p.buscar("franjaMapa"));                    // F14: sin geovalla, el mapa ocupa todo
        QCOMPARE(p.buscar("terreno")->height(), p.buscar("mapa")->height());
        p.captura("F14-sin-franja");
        QVERIFY(p.e->navegacion.generarInforme(hecha));
        QTest::qWait(60);
        QVERIFY(!p.buscar("franjaMapa"));                    // F15
        QCOMPARE(p.buscar("terreno")->height(), 200.0);
        p.captura("F15-sin-franja");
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
        p.dron.todoNormal();                                 // la batería solo vuelve así (D45)
        p.dron.provocar(Fallo::Viento, true);                // se va la alta y queda la media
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
        p.pulsarEn(mapa, {80, 770});                         // P1 abajo a la izquierda, lejos de la geovalla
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
        QTest::qWait(60);              // el mapa se encuadra al dibujarse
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
        QVERIFY(!p.activo("iniciarMision"));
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

    void elHallazgoNuevoSeVeEnElMapa()                        // fallo 50
    {
        Programa p;
        p.inspectora();
        const int id = p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
        const QString conPosicion = p.carpeta.path() + "/con.jpg", sinPosicion = p.carpeta.path() + "/sin.jpg";
        QVERIFY(QFile::copy(":/fotos/h2.jpg", sinPosicion));
        QVERIFY(fotoConPosicion(sinPosicion, conPosicion));
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QTest::qWait(60);
        QQuickItem *mapa = p.buscar("mapa");
        const QRectF recuadro = Programa::enVentana(mapa);
        MapaVista *vista = mapa->property("vista").value<MapaVista *>();
        QVERIFY(vista);
        auto sitio = [&p](const QString &nombre) { return Programa::enVentana(p.buscar(nombre)); };
        const QRectF normal = sitio("hallazgo_1");

        // La posición viene de la foto: se ven la marca nueva, los demás hallazgos y la ruta entera
        QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(conPosicion)));
        QTest::qWait(60);
        QVERIFY(p.buscar("marcaNueva"));
        QVERIFY2(recuadro.contains(sitio("marcaNueva")), "La marca nueva queda fuera del mapa");
        for (int i = 1; i <= 12; ++i)
            QVERIFY2(recuadro.contains(sitio(QString("hallazgo_%1").arg(i))), qPrintable(QString("El %1 queda fuera").arg(i)));
        QVERIFY(!p.e->hallazgos.rutaVolada().isEmpty());
        for (const QVariant &v : p.e->hallazgos.rutaVolada())
            QVERIFY(vista->boundingRect().contains(vista->aPantalla(v.toMap()["latitud"].toDouble(), v.toMap()["longitud"].toDouble())));
        p.captura("F14n-lejos");

        // Al cambiarla con el ratón, el mapa no se mueve
        const QRectF lejos = sitio("hallazgo_1");
        p.pulsarEn(mapa, {500, 200});
        QTest::qWait(60);
        QCOMPARE(sitio("hallazgo_1"), lejos);
        QVERIFY((sitio("marcaNueva").center() - mapa->mapToScene({500, 200})).manhattanLength() < 2);

        // Al cancelar vuelve al encuadre de antes
        QVERIFY(p.pulsar("cancelarHallazgo"));
        QTest::qWait(60);
        QCOMPARE(sitio("hallazgo_1"), normal);

        // Con una foto sin posición tampoco se mueve, ni al elegirla ni al pulsar
        QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(sinPosicion)));
        QTest::qWait(60);
        QCOMPARE(sitio("hallazgo_1"), normal);
        p.pulsarEn(mapa, {40, 780});
        QTest::qWait(60);
        QCOMPARE(sitio("hallazgo_1"), normal);
        QVERIFY((sitio("marcaNueva").center() - mapa->mapToScene({40, 780})).manhattanLength() < 2);
        QVERIFY(p.pulsar("cancelarHallazgo"));

        // Guardado, se sigue viendo
        QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(conPosicion)));
        QVERIFY(p.escribir("campoElemento", "Lejos"));
        QVERIFY(p.pulsar("prioridad_Media"));
        QVERIFY(p.pulsar("guardarHallazgo"));
        QTest::qWait(60);
        QVERIFY(p.buscar("hallazgo_13"));
        QVERIFY(recuadro.contains(sitio("hallazgo_13")));
    }

    void todosLosHallazgosSeVenEnElInforme()                  // fallo 52
    {
        Programa p;
        p.inspectora();
        const int id = p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
        QVERIFY(QFile::copy(":/fotos/h2.jpg", p.carpeta.path() + "/datos/fotos/x.jpg"));
        QVERIFY(Hallazgos::insertar(p.e->db, id, "Lejos", "", "Media",
                                    {{"archivo", "x.jpg"}, {"original", "x.jpg"}, {"latitud", 39.455},
                                     {"longitud", -0.362}, {"hora", Formato::ahora()}}) == 13);
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QVERIFY(p.e->navegacion.generarInforme(id));
        QTest::qWait(60);
        auto sitio = [&p](int i) { return Programa::enVentana(p.buscar(QString("puntoInforme_%1").arg(i))); };
        QVERIFY(p.buscar("puntoInforme_1"));
        const QRectF mapa = Programa::enVentana(p.buscar("puntoInforme_1")->parentItem());
        QList<QRectF> antes;
        for (int i = 1; i <= 13; ++i) {
            QVERIFY(p.buscar(QString("puntoInforme_%1").arg(i)));
            antes << sitio(i);
            QVERIFY2(mapa.contains(antes.last()), qPrintable(QString("El %1 queda fuera").arg(i)));
        }
        p.captura("F15a-lejos");

        // Cambiar el orden no mueve el mapa: el primero y el segundo se cambian el sitio y los demás siguen igual
        for (const char *boton : {"bajar_0", "subir_1"}) {
            QVERIFY(p.pulsar(boton));
            QTest::qWait(60);
            antes.swapItemsAt(0, 1);
            for (int i = 1; i <= 13; ++i)
                QCOMPARE(sitio(i), antes[i - 1]);
            p.pasar(1);                                      // el siguiente no es la segunda mitad de un doble clic
        }
    }

    // ── Fallos de la ronda 5 y del repaso ─────────────────

    void laAltaNuevaSiempreSePuedeReconocer()                 // fallo 56
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_noAlcanza"));
        p.pasar(4);
        QVERIFY(p.pulsar("reconocer"));
        p.pasar(1);
        QVERIFY(p.pulsar("simular") && p.pulsar("situacion_gps"));
        p.pasar(2);
        QVERIFY(p.buscar("bandaTexto")->property("text").toString().startsWith("Sin posición GPS"));
        QVERIFY(p.seLee("Posición no fiable"));              // el panel, la misma que la banda
        p.captura("F07-01y04");
        QVERIFY(p.pulsar("reconocer"));
        p.pasar(1);
        QCOMPARE(p.e->alarmas.sonido(), "");
        QCOMPARE(p.e->asistente.codigo(), p.e->alarmas.principal()["codigo"].toString());
    }

    void unHallazgoDeOtraCiudadCabeEnElMapa()                 // fallo 54
    {
        Programa p;
        p.inspectora();
        const int id = p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
        const QString foto = p.carpeta.path() + "/a.jpg", madrid = p.carpeta.path() + "/madrid.jpg";
        QVERIFY(QFile::copy(":/fotos/h2.jpg", foto));
        QVERIFY(fotoConPosicion(foto, madrid, {40, 25, 0}, {3, 42, 0}));
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QTest::qWait(60);
        QQuickItem *mapa = p.buscar("mapa");
        MapaVista *vista = mapa->property("vista").value<MapaVista *>();
        auto dentro = [&](const QString &nombre) { return Programa::enVentana(mapa).contains(Programa::enVentana(p.buscar(nombre))); };

        QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(madrid)));
        QTest::qWait(60);
        QVERIFY(dentro("marcaNueva"));
        QVERIFY(dentro("hallazgo_1"));
        QVERIFY(!vista->puedeAlejar());
        QVERIFY(vista->puedeAcercar());
        QElapsedTimer reloj;                                 // el terreno se dibuja rápido a cualquier escala
        reloj.start();
        p.ventana->grabWindow();
        QVERIFY2(reloj.elapsed() < 1500, qPrintable(QString("Tarda %1 ms").arg(reloj.elapsed())));
        p.captura("F14n-madrid");

        // Con la rueda se vuelve a acercar a la ruta y se corrige la posición
        for (int i = 0; i < 60; ++i) {
            const QPointF q = Programa::enVentana(p.buscar("hallazgo_1")).center();
            QWheelEvent rueda(q, q, {}, {0, 120}, Qt::NoButton, Qt::NoModifier, Qt::NoScrollPhase, false);
            QCoreApplication::sendEvent(p.ventana, &rueda);
            QCoreApplication::processEvents();
            const QVariantMap a = vista->aTierra(0, 0), b = vista->aTierra(100, 0);
            if (b["longitud"].toDouble() - a["longitud"].toDouble() < 0.002)     // unos 2 m por píxel
                break;
        }
        p.pulsarEn(mapa, mapa->mapFromScene(Programa::enVentana(p.buscar("hallazgo_1")).center()) + QPointF(60, 60));
        const QVariantMap nuevo = p.e->hallazgos.nuevo(), uno = p.e->hallazgos.lista()->fila(0);
        QVERIFY(qAbs(nuevo["latitud"].toDouble() - uno["latitud"].toDouble()) < 0.005);
        QVERIFY(qAbs(nuevo["longitud"].toDouble() - uno["longitud"].toDouble()) < 0.005);

        // Aunque se guarde lejos, se ven los trece: al guardar, al abrir otra vez y en el informe
        p.e->hallazgos.ponerPosicionNueva(40.4167, -3.7);
        QVERIFY(p.escribir("campoElemento", "Apoyo"));
        QVERIFY(p.pulsar("prioridad_Media"));
        QVERIFY(p.pulsar("guardarHallazgo"));
        for (int vez = 0; vez < 2; ++vez) {
            QTest::qWait(60);
            for (int i = 1; i <= 13; ++i)
                QVERIFY2(dentro(QString("hallazgo_%1").arg(i)), qPrintable(QString("El %1 queda fuera").arg(i)));
            p.e->navegacion.ir("inspecciones");
            QVERIFY(p.e->navegacion.abrirInspeccion(id));
            QTest::qWait(60);
            mapa = p.buscar("mapa");
        }
        QVERIFY(p.e->navegacion.generarInforme(id));
        QTest::qWait(60);
        QQuickItem *capa = p.buscar("puntoInforme_1")->parentItem();
        for (int i = 1; i <= 13; ++i)
            QVERIFY(Programa::enVentana(capa).contains(Programa::enVentana(p.buscar(QString("puntoInforme_%1").arg(i))).center()));
    }

    void unPuntoDeEmergenciaLejanoNoVaciaElMapa()             // fallo 58
    {
        Programa p;
        p.piloto();
        QVERIFY(p.e->navegacion.abrirMision(p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt()));
        QVERIFY(p.e->planificador.ponerPuntoEmergencia(42.1, -0.34));      // casi 300 km al norte
        p.e->navegacion.ir("inicio");
        QVERIFY(p.e->navegacion.abrirMision(p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt()));
        QTest::qWait(60);
        QQuickItem *mapa = p.buscar("mapa");
        for (const char *n : {"waypoint_1", "waypoint_12", "lugar_casa"}) {
            QQuickItem *marca = p.buscar(n);
            QVERIFY2(marca, n);
            QVERIFY2(Programa::enVentana(mapa).contains(Programa::enVentana(marca).center()), n);
        }
        p.captura("F04-lejos");
    }

    void elSegundoClicNoPoneUnWaypoint()                      // fallo 60 (D34)
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(p.escribir("campoNombre", "Doble") && p.escribir("campoFecha", dentroDe(1)));
        QVERIFY(p.pulsar("usarPlantilla") && p.pulsar("ruta_0") && p.pulsar("usarRuta"));
        p.pasar(1);
        QTest::qWait(20);
        p.dobleClic(Programa::enVentana(p.buscar("guardarYPreparar")).center());
        QCOMPARE(p.e->navegacion.pagina(), "preparar");
        QCOMPARE(p.e->planificador.waypoints()->cuenta(), 12);
        // Ni al cerrarse un diálogo encima
        p.pasar(1);
        QVERIFY(p.pulsar("cargarRuta"));
        p.pasar(1);
        QTest::qWait(40);
        p.dobleClic(Programa::enVentana(p.buscar("cancelarDialogo")).center());
        QVERIFY(!p.buscar("cancelarDialogo"));
        QCOMPARE(p.e->planificador.waypoints()->cuenta(), 12);
        QCOMPARE(p.e->navegacion.pagina(), "preparar");
        // Poner waypoints seguidos funciona, sin esperar entre uno y otro
        p.pasar(1);
        QQuickItem *mapa = p.buscar("mapa");
        p.pulsarEn(mapa, {120, 640});
        p.pulsarEn(mapa, {180, 660});
        p.pulsarEn(mapa, {240, 640});
        QCOMPARE(p.e->planificador.waypoints()->cuenta(), 15);
    }

    void sinRutaVoladaElMapaEnsenaLaPrevista()                // fallo 62
    {
        Programa p;
        p.inspectora();
        const int id = p.inspeccionPendiente();
        QVERIFY(p.e->db.ejecutar("UPDATE inspecciones SET estado = 'Completada' WHERE id = ?", {id}));
        p.e->db.avisar();
        const QString foto = p.carpeta.path() + "/sin.jpg";
        QVERIFY(QFile::copy(":/fotos/h2.jpg", foto));
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QTest::qWait(60);
        QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(foto)));
        QTest::qWait(60);
        QQuickItem *mapa = p.buscar("mapa");
        for (const QPointF q : {QPointF(200, 200), QPointF(800, 600)}) {     // el mapa no salta con el clic
            p.pulsarEn(mapa, q);
            QTest::qWait(60);
            QVERIFY((Programa::enVentana(p.buscar("marcaNueva")).center() - mapa->mapToScene(q)).manhattanLength() < 2);
        }
        QVERIFY(qAbs(p.e->hallazgos.nuevo()["latitud"].toDouble() - 39.46) < 0.05);
        QVERIFY(qAbs(p.e->hallazgos.nuevo()["longitud"].toDouble() + 0.34) < 0.05);

    }

    void sinNingunaRutaNoSeGuardaUnaPosicionFalsa()           // fallo 62
    {
        Programa p;
        p.inspectora();
        const int id = p.inspeccionPendiente();
        QVERIFY(p.e->db.ejecutar("UPDATE inspecciones SET estado = 'Completada' WHERE id = ?", {id}));
        QVERIFY(p.e->db.ejecutar("UPDATE misiones SET inspeccion_id = NULL WHERE inspeccion_id = ?", {id}));
        p.e->db.avisar();
        const QString foto = p.carpeta.path() + "/sin.jpg";
        QVERIFY(QFile::copy(":/fotos/h2.jpg", foto));
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QTest::qWait(60);
        QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(foto)));
        QTest::qWait(60);
        p.pulsarEn(p.buscar("mapa"), {200, 200});
        QVERIFY(!p.e->hallazgos.nuevo()["hayPosicion"].toBool());
    }

    void elMapaDelInformeSigueALosHallazgos()                 // fallo 61
    {
        Programa p;
        p.inspectora();
        const int id = p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
        QVERIFY(p.e->navegacion.abrirInspeccion(id) && p.e->navegacion.generarInforme(id));
        QTest::qWait(60);
        auto sitio = [&p](int n) { return Programa::enVentana(p.buscar(QString("puntoInforme_%1").arg(n))); };
        const int primero = p.e->informes.hallazgos()->fila(0)["numero"].toInt();
        const QPointF antes = sitio(5).center();             // los puntos van por orden: el quinto no cambia
        QVERIFY(p.pulsar("bajar_0"));                        // cambiar el orden no mueve el mapa
        QTest::qWait(60);
        QVERIFY(p.e->informes.hallazgos()->fila(0)["numero"].toInt() != primero);
        QCOMPARE(sitio(5).center(), antes);
        // Otra ventana añade uno lejano
        QVERIFY(QFile::copy(":/fotos/h2.jpg", p.carpeta.path() + "/datos/fotos/lejos.jpg"));
        QCOMPARE(Hallazgos::insertar(p.e->db, id, "Lejos", "", "Media",
                 {{"archivo", "lejos.jpg"}, {"original", "lejos.jpg"}, {"latitud", 39.44}, {"longitud", -0.37},
                  {"hora", Formato::ahora()}}), 13);
        p.e->db.avisar();
        QTest::qWait(60);
        const QRectF capa = Programa::enVentana(p.buscar("puntoInforme_1")->parentItem());
        for (int i = 1; i <= 13; ++i)
            QVERIFY2(capa.contains(sitio(i).center()), qPrintable(QString("El %1 queda fuera").arg(i)));
    }

    void sinHallazgosDiceQueHacer()                           // fallo 59
    {
        Programa p;
        p.inspectora();
        const int id = p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
        QVERIFY(p.e->db.ejecutar("UPDATE hallazgos SET prioridad = 'Media' WHERE inspeccion_id = ? AND prioridad = 'Baja'", {id}));
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QVERIFY(p.seLee("Elija un hallazgo en el mapa"));
        QVERIFY(p.pulsar("filtro_Baja"));
        QVERIFY(p.seLee("No hay hallazgos de prioridad baja."));
        QVERIFY(p.seLee("Quite el filtro con «Todas» para ver los demás."));
        QVERIFY(!p.seLee("Elija un hallazgo en el mapa"));
        p.captura("F14-filtro-vacio");
        QVERIFY(p.e->db.ejecutar("DELETE FROM hallazgos WHERE inspeccion_id = ?", {id}));
        p.e->db.avisar();
        QTest::qWait(30);
        QVERIFY(p.seLee("Todavía no hay hallazgos."));       // aunque haya un filtro puesto
        QVERIFY(p.seLee("Cree uno con «Nuevo hallazgo desde foto»."));
        p.captura("F14-vacio");
        QVERIFY(p.e->navegacion.generarInforme(id));
        QTest::qWait(30);
        const QString texto = "Este informe no tiene hallazgos. Para añadirlos, pulse «Volver a la revisión».";
        QVERIFY(p.seLee(texto));
        QCOMPARE(p.deTexto(texto).topLeft(), QPointF(968, 216 + p.buscar("pantalla")->mapToScene({0, 0}).y()));
        p.captura("F15a-vacio");
    }

    void introGuardaElHallazgo()                              // como los fallos 19 y 30
    {
        Programa p;
        p.inspectora();
        const QString foto = p.carpeta.path() + "/a.jpg", con = p.carpeta.path() + "/con.jpg";
        QVERIFY(QFile::copy(":/fotos/h2.jpg", foto) && fotoConPosicion(foto, con));
        QVERIFY(p.e->navegacion.abrirInspeccion(p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt()));
        QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(con)));
        QVERIFY(p.pulsar("prioridad_Media") && p.escribir("campoElemento", "Uno"));
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QCOMPARE(p.e->hallazgos.lista()->cuenta(), 13);
    }

    void introGuardaLaFotoDelVuelo()                          // F13-F, lo mismo en el vuelo seguido
    {
        Programa p;
        p.inspectora();
        const int id = p.inspeccionPendiente();
        BaseDatos &db = p.e->db;
        // El vuelo lo lleva otra ventana: aquí se escribe en la base lo que ella guardaría.
        QVERIFY(db.ejecutar("UPDATE inspecciones SET estado = 'En curso' WHERE id = ?", {id}));
        const QVariantMap v = db.filas("SELECT * FROM vuelos LIMIT 1").first();
        QVERIFY(db.ejecutar("INSERT INTO vuelos (mision_id, dron_id, piloto_id, ruta_id, inicio, estado)"
                            " VALUES (?,?,?,?,?,'En curso')",
                            {v["mision_id"], v["dron_id"], v["piloto_id"], v["ruta_id"], Formato::ahora()}));
        const int vuelo = db.valor("SELECT MAX(id) FROM vuelos").toInt();
        QVERIFY(QFile::copy(":/fotos/h2.jpg", p.carpeta.path() + "/datos/fotos/z.jpg"));
        QVERIFY(db.ejecutar("INSERT INTO fotos_vuelo (vuelo_id, archivo, rotulo, latitud, longitud, hora)"
                            " VALUES (?,'z.jpg','Foto de ejemplo',39.461,-0.344,?)", {vuelo, Formato::ahora()}));
        QVERIFY(db.ejecutar("INSERT OR REPLACE INTO directo (id, vuelo_id, inspeccion_id, hora, datos)"
                            " VALUES (1,?,?,?,'{}')", {vuelo, id, Formato::ahora()}));
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QTest::qWait(60);
        p.pasar(1);
        QVERIFY(p.seLee("Elemento *") && p.seLee("Prioridad del hallazgo *") && p.seLee("Descripción"));
        QCOMPARE(p.motivo("guardarEtiqueta"), "Falta: elemento, prioridad");
        QCOMPARE(Programa::enVentana(p.buscar("aviso")).top(), 930.0);
        p.captura("F13-F-Av");
        QVERIFY(p.pulsar("aviso"));
        p.captura("F13-F");
        p.pasar(1);
        QVERIFY(p.pulsar("prioridad_Alta") && p.escribir("etiquetaElemento", "Apoyo"));
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QCOMPARE(db.valor("SELECT COUNT(*) FROM hallazgos WHERE inspeccion_id = ?", {id}).toInt(), 1);
    }

    // D34 en lo que no es un botón (opciones, situaciones y filas) y con el teclado

    void dobleClicEnReconocerNoEligeOpcion()
    {
        // «Reconocer» deja en su sitio las opciones
        Programa p;
        p.piloto();
        p.despegar(60);
        QVERIFY(p.e->simulacion.pulsar("geovalla"));
        QVERIFY(p.hasta([&] { return !p.e->alarmas.altas().isEmpty(); }, 100));
        p.pasar(4);
        QTest::qWait(40);
        const QRectF r = Programa::enVentana(p.buscar("reconocer"));
        p.dobleClic({r.center().x(), r.y() + r.height() * 0.9});
        QCOMPARE(p.e->asistente.tipo(), "opciones");
        QCOMPARE(p.e->asistente.elegida(), "ruta");      // la recomendada, no la que ha quedado debajo
        p.pasar(1);
        QVERIFY(p.pulsar("opcion_casa"));                // una pulsación aparte sí elige
        QCOMPARE(p.e->asistente.elegida(), "casa");
    }

    void dobleClicEnUnaSituacionNoCambiaLaCamara()
    {
        // «Todo normal» está encima de «Cambiar cámara»
        Programa p;
        p.piloto();
        p.despegar(30);
        QVERIFY(p.pulsar("simular"));
        QTest::qWait(40);
        const QRectF comun = Programa::enVentana(p.buscar("situacion_normal")).intersected(Programa::enVentana(p.buscar("camara")));
        QVERIFY(!comun.isEmpty());
        const QString antes = p.e->vuelo.camara();
        p.pasar(1);
        p.dobleClic(comun.center());
        QVERIFY(!p.buscar("situacion_normal"));
        QCOMPARE(p.e->vuelo.camara(), antes);
    }

    void dobleClicEnUnaFilaNoPulsaSuBoton()
    {
        // La fila enseña sus botones debajo del ratón
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("elegirMision"));
        QTest::qWait(30);
        p.pasar(1);
        p.dobleClic({1790, Programa::enVentana(p.buscar("fila_0")).center().y()});
        QCOMPARE(p.e->navegacion.pagina(), "misiones");
        p.pasar(1);
        QVERIFY(p.pulsar("accion_0"));
        QCOMPARE(p.e->navegacion.pagina(), "preparar");
    }

    void dosIntroNoPasanDosPasos()
    {
        // Dos Intro seguidos en «Siguiente» no conceden el acceso
        Programa p;
        p.inspectora();
        QVERIFY(p.inspeccionPendiente() > 0);
        QVERIFY(p.pulsar("Peñaltar") && p.pulsar("accion_0"));
        p.pasar(1);
        p.buscar("seguirAcceso")->forceActiveFocus(Qt::TabFocusReason);
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QVERIFY(p.seLee("Revise el acceso antes de concederlo"));
        QCOMPARE(p.e->db.valor("SELECT COUNT(*) FROM accesos WHERE estado = 'activo'").toInt(), 0);
        p.pasar(1);
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QCOMPARE(p.e->db.valor("SELECT COUNT(*) FROM accesos WHERE estado = 'activo'").toInt(), 1);
    }

    void elFocoVuelveAlCerrarElDialogo()                      // como el fallo 27
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(p.escribir("campoFecha", dentroDe(1)) && p.escribir("campoNombre", "Foco"));
        QVERIFY(p.pulsar("usarPlantilla"));
        QTest::keyClick(p.ventana, Qt::Key_Down);
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QTest::qWait(30);
        QVERIFY(!p.buscar("cancelarDialogo"));
        p.pasar(1);
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QCOMPARE(p.e->navegacion.pagina(), "preparar");
    }

    void elIntroNumericoEligeLaRuta()
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision") && p.pulsar("usarPlantilla"));
        QTest::keyClick(p.ventana, Qt::Key_Down);
        QTest::keyClick(p.ventana, Qt::Key_Enter, Qt::KeypadModifier);
        QTest::qWait(30);
        QVERIFY(!p.buscar("cancelarDialogo"));
    }

    void dosIntroEnLaAltitudNoDanError()                      // el segundo iba a una casilla que ya no se ve
    {
        Programa p;
        p.piloto();
        QVERIFY(p.e->navegacion.abrirMision(p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt()));
        QTest::qWait(60);
        QVERIFY(p.pulsar("waypoint_3") && p.escribir("campoAltitud", "70"));
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QCOMPARE(p.e->planificador.error(), "");
        QCOMPARE(p.e->planificador.waypoints()->fila(2)["altitud"].toString(), "70");
    }

    void cadaAlarmaSeReconoceConSuPulsacion()                 // fallo 63: el botón es el mismo, la alarma no
    {
        for (const bool intro : {false, true}) {             // en el panel, con dos clics y con dos Intro
            Programa p;
            p.piloto();
            p.despegar(60);
            QVERIFY(p.e->simulacion.pulsar("geovalla"));
            QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-06"); }, 100));
            p.pasar(2);
            QVERIFY(p.e->simulacion.pulsar("gps"));
            p.pasar(2);
            QTest::qWait(40);
            QCOMPARE(p.e->asistente.codigo(), "ALM-04");
            if (intro) {
                p.buscar("reconocer")->forceActiveFocus(Qt::TabFocusReason);
                QTest::keyClick(p.ventana, Qt::Key_Return);
                QTest::keyClick(p.ventana, Qt::Key_Return);
            } else {
                p.dobleClic(Programa::enVentana(p.buscar("reconocer")).center());
            }
            QVERIFY(p.e->alarmas.reconocida("ALM-04"));
            QVERIFY(!p.e->alarmas.reconocida("ALM-06"));
            QCOMPARE(p.e->asistente.tipo(), "reconocer");
            p.pasar(1);
            QVERIFY(p.pulsar("reconocer"));                  // una pulsación aparte sí
            QVERIFY(p.e->alarmas.reconocida("ALM-06"));
        }
    }

    void cadaAlarmaSeReconoceConSuPulsacionEnBandaYLista_data()
    {
        QTest::addColumn<bool>("lista");
        QTest::newRow("banda") << false;
        QTest::newRow("lista") << true;
    }
    void cadaAlarmaSeReconoceConSuPulsacionEnBandaYLista()    // fallo 63
    {
        QFETCH(bool, lista);
        Programa p;
        p.piloto();
        p.despegar(60);
        p.dron.provocar(Fallo::Viento, true);
        p.dron.provocar(Fallo::BateriaBaja, true);
        QVERIFY(p.hasta([&] { return p.e->alarmas.cuenta() == 2; }, 60));
        const QString primera = p.e->alarmas.principal()["codigo"].toString();
        const QString segunda = p.e->alarmas.lista()->fila(1)["codigo"].toString();
        if (lista)
            QVERIFY(p.pulsar("verAlarmas"));
        p.pasar(1);
        QTest::qWait(40);
        p.dobleClic(Programa::enVentana(p.buscar(lista ? "reconocer_" + primera : QString("reconocerBanda"))).center());
        QVERIFY(p.e->alarmas.reconocida(primera));
        QVERIFY(!p.e->alarmas.reconocida(segunda));
        p.pasar(1);
        QVERIFY(p.pulsar(lista ? "reconocer_" + segunda : QString("reconocerBanda")));
        QVERIFY(p.e->alarmas.reconocida(segunda));
    }

    void dobleClicAlGuardarLaPlantillaNoPoneUnWaypoint()      // fallo 60, con el nombre escrito
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(p.escribir("campoNombre", "Doble") && p.escribir("campoFecha", dentroDe(1)));
        QVERIFY(p.pulsar("usarPlantilla") && p.pulsar("ruta_0") && p.pulsar("usarRuta"));
        p.pasar(1);
        QVERIFY(p.pulsar("guardarYPreparar"));
        p.pasar(1);
        QVERIFY(p.pulsar("guardarPlantilla") && p.escribir("nombrePlantilla", "Dos"));
        p.pasar(1);
        p.dobleClic(Programa::enVentana(p.buscar("guardarDialogo")).center());
        QVERIFY(p.seLee("Plantilla guardada: Dos"));
        QCOMPARE(p.e->planificador.waypoints()->cuenta(), 12);
    }

    void soloLoQueEscribeLaPersonaOlvidaLaPulsacion()         // fallo 60, en los dos tipos de casilla
    {
        Programa p;
        p.inspectora();
        const QString foto = p.carpeta.path() + "/a.jpg", con = p.carpeta.path() + "/con.jpg";
        QVERIFY(QFile::copy(":/fotos/h2.jpg", foto) && fotoConPosicion(foto, con));
        QVERIFY(p.e->navegacion.abrirInspeccion(p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt()));
        QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(con)));
        QQmlComponent pieza(p.motor.get());                  // Toque es del QML: se llega a él con un objeto que lo guarda
        pieza.setData("import QtQuick\nimport \".\"\nQtObject { property var toque: Toque }", QUrl("qrc:/qml/Prueba.qml"));
        std::unique_ptr<QObject> guarda(pieza.create());
        QVERIFY2(guarda, qPrintable(pieza.errorString()));
        QObject *toque = guarda->property("toque").value<QObject *>();
        QVERIFY(toque);
        for (const char *campo : {"campoElemento", "campoDescripcion"}) {
            QVERIFY(p.pulsar(campo));                        // tiene el foco
            toque->setProperty("hora", p.e->navegacion.reloj());
            p.buscar(campo)->setProperty("texto", "puesto por el programa");
            QVERIFY2(toque->property("hora").toDouble() >= 0, campo);
            p.teclear("a");
            QVERIFY2(toque->property("hora").toDouble() < 0, campo);
        }
    }

    void siNoSePuedeIniciarSeDicePorQue()                     // fallo 64
    {
        Programa p;
        p.piloto();
        p.e->db.ejecutar("INSERT INTO mapas_offline (nombre, norte, sur, este, oeste, zoom, fecha)"
                         " VALUES ('Zona', 39.50, 39.42, -0.30, -0.39, 17, '2026-12-17')");
        p.e->vuelo.ponerSoloLectura(true);                   // el dron lo lleva otra ventana
        QVERIFY(p.e->navegacion.abrirMision(p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt()));
        QVERIFY(p.e->navegacion.comprobarPrevuelo());
        QTest::qWait(40);
        const QString texto = "El dron lo lleva otra ventana de la estación. Inicie la misión allí.";
        QVERIFY(!p.seLee(texto));
        QVERIFY(p.pulsar("iniciarMision"));
        p.pasar(1);
        QVERIFY(p.pulsar("confirmarInicio"));
        QVERIFY(!p.buscar("confirmarInicio"));
        QVERIFY(p.seLee(texto));
        const QRectF aviso = p.deTexto(texto);
        QVERIFY(aviso.top() > Programa::enVentana(p.buscar("volverAEditar")).bottom() && aviso.bottom() < 1080);
        p.pasar(5);                                          // la pantalla se revisa cada segundo y no lo borra
        QVERIFY(p.seLee(texto));
        QVERIFY(p.buscar("avisoPantalla"));
        QCOMPARE(Programa::enVentana(p.buscar("avisoPantalla")), QRectF(1280, 808, 608, 96));   // fallo 91
        QVERIFY(!p.buscar("error"));
        p.captura("F06-otra-ventana");
        QVERIFY(p.pulsar("iniciarMision"));                  // al volver a pedirlo, el aviso se va
        QVERIFY(!p.seLee(texto));
        p.pasar(1);
        QVERIFY(p.pulsar("confirmarInicio"));
        p.pasar(3);
        QVERIFY(p.seLee(texto));
        QVERIFY(p.pulsar("volverAEditar") && p.e->navegacion.comprobarPrevuelo());
        QTest::qWait(40);
        QVERIFY(p.buscar("iniciarMision") && !p.seLee(texto));       // y al salir de la pantalla
    }

    void sinRutasGuardadasElDialogoDiceQueHacer()             // fallo 51
    {
        Programa p;
        const int ruta = p.e->db.valor("SELECT id FROM rutas WHERE plantilla = 1").toInt();
        QVERIFY(p.e->db.ejecutar("UPDATE rutas SET plantilla = 0"));
        auto comprobar = [&p](const QString &boton, const QString &titulo, const QString &texto, const char *captura) {
            QVERIFY(p.pulsar(boton));
            QCOMPARE(p.e->planificador.plantillas()->cuenta(), 0);
            QVERIFY2(p.seLee(titulo), captura);
            QVERIFY2(p.seLee(texto), captura);
            QVERIFY(!p.seLee("Pulse una ruta para elegirla"));
            const QQuickItem *caja = p.buscar("cancelarDialogo")->parentItem();
            QCOMPARE(caja->size(), QSizeF(960, 328));        // como con una fila
            p.captura(captura);
            QTest::keyClick(p.ventana, Qt::Key_Down);        // sin filas, las flechas e Intro no hacen nada
            QTest::keyClick(p.ventana, Qt::Key_Return);
            QVERIFY(p.pulsar("cancelarDialogo"));
            QVERIFY(!p.buscar("cancelarDialogo"));
        };
        #define COMPROBAR(...) comprobar(__VA_ARGS__); if (QTest::currentTestFailed()) return
        const QString sinRutas = "Todavía no hay rutas guardadas.";

        p.piloto();
        QVERIFY(p.pulsar("elegirMision"));
        QVERIFY(p.pulsar("nuevaMision"));
        COMPROBAR("usarPlantilla", "Todavía no hay plantillas.", "Use «Cargar archivo» o «Dibujar en el mapa».", "F03-N-vacia");
        QVERIFY(p.escribir("campoNombre", "Peñaltar"));
        QVERIFY(p.escribir("campoFecha", dentroDe(1)));
        QVERIFY(p.pulsar("guardarYPreparar"));
        COMPROBAR("cargarRuta", sinRutas, "Dibuje una en el mapa y pulse «Guardar como plantilla».", "F04-vacia");

        QVERIFY(p.pulsar("salir"));
        p.inspectora();
        QVERIFY(p.pulsar("Inspecciones"));
        QVERIFY(p.pulsar("nuevaInspeccion"));
        COMPROBAR("vincularRuta", sinRutas, "Cree una con «Crear ruta».", "F12-vacia");
        QVERIFY(p.pulsar("editarRuta"));
        COMPROBAR("cargarRuta", sinRutas, "Dibuje la ruta en el mapa.", "F04-I-vacia");
        p.pasar(1);
        QVERIFY(p.pulsar("volver"));
        QVERIFY(p.e->planificador.cargarRuta(ruta));
        COMPROBAR("vincularRuta", sinRutas, "Cambie la que tiene con «Editar ruta».", "F12-vacia-con-ruta");
        #undef COMPROBAR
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
        QVERIFY(!p.activo("guardarYPreparar"));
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
        QVERIFY(!p.activo("seguir"));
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
        QVERIFY(p.activo("seguir"));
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
        QVERIFY(!p.activo("iniciarMision"));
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
        QTest::qWait(60);                                    // el mapa se encuadra al dibujarse por primera vez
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
        QVERIFY(!p.activo("guardarYPreparar"));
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
        QVERIFY(!p.activo("exportar"));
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
        QVERIFY(!p.activo("accion_0"));         // una completada no se vuelve a dar
        p.captura("F11a-S");
        QVERIFY(p.pulsar("nuevaInspeccion"));
        QVERIFY(!p.activo("guardar"));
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
        QVERIFY(!p.activo("fotoVieja"));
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
        QVERIFY(!p.activo("guardarHallazgo"));
        p.captura("F14n-sin");
        p.pulsarEn(p.buscar("mapa"), {690, 600});
        QVERIFY(p.activo("guardarHallazgo"));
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
        QVERIFY(!p.activo("subir_0"));
        QVERIFY(p.pulsar("bajar_0"));
        QCOMPARE(p.e->informes.hallazgos()->fila(1)["titulo"].toString(), primero);
        QVERIFY(p.pulsar("subir_1"));
        QVERIFY(p.pulsar("pasarAFirmar"));
        QVERIFY(!p.activo("exportar"));
        p.captura("F15b");
        QVERIFY(!p.e->informes.elegirCarpeta(QUrl::fromLocalFile("/no/existe")));
        QVERIFY(p.seLee("No se puede guardar en esa carpeta. Elija otra."));
        QVERIFY(p.buscar("avisoPantalla") && !p.buscar("error"));              // fallo 91
        QVERIFY(Programa::enVentana(p.buscar("avisoPantalla")).top() >= 432 + 64);
        p.captura("F15b-error");
        QVERIFY(p.e->informes.elegirCarpeta(QUrl::fromLocalFile(p.carpeta.path())));
        p.arrastrar("cajaFirma", {120, -40});
        QVERIFY(p.activo("exportar"));
        p.captura("F15c");
        QVERIFY(p.pulsar("cajaFirma"));                      // un toque borra la firma
        QVERIFY(!p.activo("exportar"));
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

    // ── Lo elegido, los formularios y la casa (fallos 73 a 80, 82, D49 y D50) ─────────

    void loElegidoNoLlevaRelleno()                            // fallos 73, 77 y 80
    {
        Programa p;
        p.piloto();
        const auto marcado = [&p](const QString &nombre) {
            QQuickItem *b = p.buscar(nombre);
            return Programa::buscarEn(b, "marcaElegido") && b->property("color") == QColor("#FFFFFF");
        };
        QVERIFY(p.pulsar("elegirMision"));
        QVERIFY(marcado("filtro_Todas") && !marcado("filtro_Planificada"));
        QVERIFY(p.pulsar("filtro_Planificada"));
        QVERIFY(!marcado("filtro_Todas") && marcado("filtro_Planificada"));
        const QRectF ancho = Programa::enVentana(p.buscar("filtro_Planificada"));
        QCOMPARE(ancho.width(), 200.0);                      // elegido mide lo mismo: nada se mueve
        QVERIFY(p.pulsar("filtroDron"));
        p.captura("F03-D");
        QTest::keyClick(p.ventana, Qt::Key_Escape);
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(marcado("dibujarRuta"));

        QVERIFY(p.e->navegacion.abrirMision(p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt()));
        QTest::qWait(60);
        QVERIFY(marcado("herramienta_waypoint"));
        QVERIFY(!Programa::buscarEn(p.buscar("waypoint_3"), "anillo"));
        QVERIFY(p.pulsar("waypoint_3"));
        QVERIFY(Programa::buscarEn(p.buscar("waypoint_3"), "anillo"));
        QVERIFY(p.pulsar("waypoint_3"));
        p.captura("F04-W");
        QVERIFY(p.pulsar("aceptarWaypoint"));
        p.pasar(1);
        QVERIFY(p.pulsar("seguir"));
        QVERIFY(p.buscar("superada") && p.buscar("noSuperada"));
        QCOMPARE(p.tapados("volverAEditar"), QStringList());
        p.captura("F06-F2");
        QVERIFY(p.pulsar("salir"));

        // Pulsar la prioridad que ya está elegida no cambia nada
        p.inspectora();
        QVERIFY(p.e->navegacion.abrirInspeccion(p.e->db.valor("SELECT id FROM inspecciones").toInt()));
        QVERIFY(p.pulsar("hallazgo_4"));
        const QString cual = "prioridad_" + p.e->hallazgos.elegido()["prioridad"].toString();
        QVERIFY(marcado(cual));
        const int eventos = p.e->db.valor("SELECT COUNT(*) FROM eventos").toInt();
        QVERIFY(p.pulsar(cual));
        QVERIFY(marcado(cual));
        QCOMPARE(p.e->db.valor("SELECT COUNT(*) FROM eventos").toInt(), eventos);
    }

    // Un error no mueve nada, «Falta» va encima de su botón y los obligatorios llevan «*».
    void losFormulariosNoSeMueven()                           // fallos 74, 75, 78, 79 y 82
    {
        Programa p;
        p.piloto();
        const auto faltaEnSuSitio = [&p](const QString &boton) {
            const QRectF f = Programa::enVentana(p.buscar("falta")), b = Programa::enVentana(p.buscar(boton));
            const bool cabe = f.width() <= b.width();
            return f.bottom() <= b.top() && f.bottom() >= b.top() - 20 && (cabe ? qAbs(f.left() - b.left()) < 1 : qAbs(f.right() - b.right()) < 1);
        };
        QVERIFY(p.pulsar("nuevaMision"));
        QVERIFY(faltaEnSuSitio("guardarYPreparar"));
        QVERIFY(p.escribir("campoNombre", "Peñaltar") && p.escribir("campoFecha", dentroDe(1)) && p.pulsar("guardarYPreparar"));
        QCOMPARE(p.buscar("falta")->property("text").toString(), "Falta: ruta, geovalla, punto de emergencia");
        QVERIFY(faltaEnSuSitio("seguir"));                   // más ancho que el botón: acaba donde él
        QVERIFY(p.pulsar("salir"));

        p.inspectora();
        const int hecha = p.e->db.valor("SELECT id FROM inspecciones").toInt();
        QVERIFY(p.pulsar("Inspecciones") && p.pulsar("nuevaInspeccion"));
        QVERIFY(faltaEnSuSitio("guardar"));
        const QStringList campos = {"campoSector", "campoElementos", "vincularRuta", "editarRuta", "guardar"};
        QList<QRectF> antes, despues;
        for (const QString &c : campos)
            antes << Programa::enVentana(p.buscar(c));
        QVERIFY(p.pulsar("editarRuta"));                     // F04-I: a la inspectora solo le falta la ruta (D50)
        QCOMPARE(p.buscar("falta")->property("text").toString(), "Falta: ruta");
        QVERIFY(faltaEnSuSitio("seguir"));
        p.captura("F04-I-0");
        QVERIFY(p.pulsar("volver"));
        QVERIFY(p.escribir("campoNombre", "Línea MT tramo 3") && p.escribir("campoFecha", "32-13-2026"));
        QVERIFY(p.pulsar("campoSector") && p.pulsar(p.e->inspecciones.sectores().first()));
        QVERIFY(p.pulsar("vincularRuta") && p.pulsar("ruta_0") && p.pulsar("usarRuta"));
        p.pasar(1);
        QVERIFY(p.pulsar("guardar"));
        QVERIFY(p.seLee("Ya hay una inspección con ese nombre."));
        for (const QString &c : campos)
            despues << Programa::enVentana(p.buscar(c));
        QCOMPARE(despues, antes);
        QVERIFY(p.escribir("campoNombre", "Balsa norte") && p.escribir("campoFecha", dentroDe(1)) && p.pulsar("guardar"));

        // Dar acceso
        QCOMPARE(p.e->navegacion.pagina(), "inspecciones");
        p.pasar(1);
        QVERIFY(p.pulsar("accion_0"));
        QVERIFY(p.seLee("Usuario *") && p.seLee("Rol *") && p.seLee("Caduca el *") && p.seLee("Dentro de 72 h"));
        QVERIFY(p.escribir("fechaAcceso", "") && p.pulsar("horaAcceso"));
        QTest::keyClick(p.ventana, Qt::Key_A, Qt::ControlModifier);
        QTest::keyClick(p.ventana, Qt::Key_Backspace);
        QVERIFY(p.pulsar("fechaAcceso"));
        QTest::keyClick(p.ventana, Qt::Key_A, Qt::ControlModifier);
        QTest::keyClick(p.ventana, Qt::Key_Backspace);
        QCOMPARE(p.buscar("falta")->property("text").toString(), "Falta: fecha, hora");
        QVERIFY(!p.seLee("Dentro de 72 h") && faltaEnSuSitio("seguirAcceso"));
        p.captura("F11b-F");
        QTest::keyClick(p.ventana, Qt::Key_Escape);

        // F14: añadir una foto no mueve el selector ni el comentario
        QVERIFY(p.e->navegacion.abrirInspeccion(hecha) && p.pulsar("hallazgo_4"));
        const QRectF foto = Programa::enVentana(p.buscar("anadirFoto")), actual = Programa::enVentana(p.buscar("fotoActual"));
        QVERIFY(foto.top() > actual.bottom() - 40 && foto.bottom() < Programa::enVentana(p.buscar("prioridad_Alta")).top());
        QCOMPARE(foto.width(), 358.0);
        QVERIFY(Programa::enVentana(p.buscar("campoComentario")).bottom() < Programa::enVentana(p.buscar("guardarComentario")).top());
        QVERIFY(Programa::enVentana(p.buscar("guardarComentario")).bottom() < Programa::enVentana(p.buscar("generarInforme")).top());
    }

    void laCasaEsUnCirculoConH()                              // fallo 76
    {
        Programa p;
        p.inspectora();
        const int id = p.e->db.valor("SELECT id FROM inspecciones").toInt();
        QVERIFY(p.e->navegacion.abrirInspeccion(id));
        QTest::qWait(60);
        QCOMPARE(Programa::enVentana(p.buscar("casa")).size(), QSizeF(48, 48));
        QStringList textos;
        Programa::textos(p.buscar("casa"), textos);
        QCOMPARE(textos, QStringList("H"));
        QVERIFY(!p.seLee("Casa"));
        QCOMPARE(p.tapados("hallazgo_1"), QStringList());
        QVERIFY(p.e->navegacion.generarInforme(id));
        QTest::qWait(60);
        QCOMPARE(Programa::enVentana(p.buscar("casaInforme")).size(), QSizeF(24, 24));
        // Sin ruta volada no se sabe de dónde salió
        QVERIFY(p.pulsar("salir"));
        p.inspectora();
        const int otra = p.inspeccionPendiente();
        p.e->db.ejecutar("UPDATE inspecciones SET estado = 'Completada' WHERE id = ?", {otra});
        QVERIFY(p.e->navegacion.abrirInspeccion(otra));
        QTest::qWait(60);
        QVERIFY(!p.buscar("casa"));
    }

    // ── El aviso de un botón deshabilitado (fallo 81, D48) ─────────

    // Toda la tabla de textos de la especificación: se lee el motivo, no se manda nada y no se tapa lo que importa.
    void cadaBotonDeshabilitadoDicePorQue()
    {
        const QString alta = ": hay una alarma de prioridad alta";
        {
            Programa p;
            QVERIFY(p.pulsar("rol_piloto"));
            QCOMPARE(p.motivo("continuar"), "Falta: usuario");
            p.captura("F01-U-Av");
            p.teclear("javier");
            QVERIFY(p.pulsar("continuar"));
            QCOMPARE(p.motivo("continuar"), "Falta: contraseña");
            p.teclear("piloto-2026");
            QVERIFY(p.pulsar("continuar"));

            QVERIFY(p.pulsar("nuevaMision"));
            QCOMPARE(p.motivo("guardarYPreparar"), "Falta: nombre, fecha");
            p.captura("F03-N-Av");
            QVERIFY(p.e->planificador.importar(QUrl::fromLocalFile(EJEMPLOS "/mision_ejemplo.geojson")));
            QCOMPARE(p.motivo("guardarYSalir"), "Falta: nombre, fecha");
            QVERIFY(p.pulsar("cancelar"));
            p.pasar(1);
            QVERIFY(p.pulsar("nuevaMision"));
            QVERIFY(p.escribir("campoNombre", "Peñaltar") && p.escribir("campoFecha", dentroDe(1)) && p.pulsar("guardarYPreparar"));
            QTest::qWait(60);
            QCOMPARE(p.motivo("guardarPlantilla"), "Falta: ruta");
            QCOMPARE(p.motivo("seguir"), "Falta: ruta, geovalla, punto de emergencia");
            p.captura("F04-Av");
            QVERIFY(p.e->navegacion.abrirMision(p.e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt()));
            p.pasar(1);
            QVERIFY(p.pulsar("seguir"));
            QCOMPARE(p.motivo("iniciarMision"), "No se puede iniciar: falta 1 comprobación");
            p.captura("F06-F-Av");
            p.dron.provocar(Fallo::Enlace, true);
            p.pasar(4);
            QCOMPARE(p.motivo("iniciarMision"), "No se puede iniciar: faltan 4 comprobaciones");
            p.dron.provocar(Fallo::Enlace, false);
            p.pasar(1);
            QVERIFY(p.pulsar("descargarMapa"));
            QTest::qWait(60);
            for (int i = 0; i < 10 && p.e->mapas.motivo().isEmpty(); ++i)
                p.e->mapas.ponerZona(40, 38, 1, -2);
            p.e->mapas.ponerNivel(p.e->mapas.niveles().size() - 1);
            QCOMPARE(p.motivo("descargar"), "La zona es demasiado grande para ese nivel de zoom");
            p.captura("F05-Av");
        }
        {
            Programa p;                                      // en vuelo, con una alarma alta
            p.piloto();
            p.despegar(60);
            QCOMPARE(p.motivo("salir"), "No se puede cerrar la sesión: hay una misión en curso");
            p.captura("F07a-Av");
            QVERIFY(p.e->prevuelo.comprobar(p.e->vuelo.misionId()));
            QCOMPARE(p.e->prevuelo.motivoNoIniciar(), "No se puede iniciar: hay un vuelo en curso");
            p.dron.provocar(Fallo::BateriaNoAlcanza, true);
            QVERIFY(p.hasta([&] { return !p.e->alarmas.altas().isEmpty() && p.e->vuelo.estado() == EstadoDron::Hover; }, 30));
            p.pasar(1);
            QVERIFY(p.pulsar("reconocer"));
            p.pasar(1);
            QCOMPARE(p.motivo("mando_hover"), "Salir de hover: con una alarma alta, la salida se elige en el panel");
            QVERIFY(Programa::enVentana(p.buscar("aviso")).right() <= 1376);
            QCOMPARE(Programa::enVentana(p.buscar("aviso")).top(), 914.0);
            p.captura("F07-2C-Av");
            QCOMPARE(p.motivo("mando_casa"), "Volver a casa: la batería no alcanza");
            p.captura("F07-casa-Av");
            QVERIFY(p.pulsar("Inicio"));
            QCOMPARE(p.motivo("elegirMision"), "No se puede elegir otra misión" + alta);
            QVERIFY(p.seLee("Elegir misión\n(alarma alta)") && p.seLee("Nueva misión\n(alarma alta)"));   // fallo 83
            p.captura("F02-A0-Av");
            QCOMPARE(p.motivo("nuevaMision"), "No se puede crear una misión" + alta);
            QVERIFY(p.pulsar("Registro de eventos"));
            QCOMPARE(p.motivo("exportar"), "No se puede exportar" + alta);
            p.captura("F08-A-Av");
            QVERIFY(p.pulsar("Histórico de vuelos") && p.pulsar("Línea MT tramo 3"));
            p.pasar(1);
            QVERIFY(p.seLee("Reutilizar ruta\n(alarma alta)") && p.seLee("Abrir\n(alarma alta)"));     // fallo 83
            QCOMPARE(p.motivo("accion_0"), "No se puede reutilizar la ruta" + alta);
            QCOMPARE(p.motivo("accion_1"), "No se puede abrir" + alta);
            p.captura("F09-A-Av");
            QTest::keyClick(p.ventana, Qt::Key_Escape);
            QVERIFY(!p.buscar("aviso"));
            QTest::keyClick(p.ventana, Qt::Key_Return);      // Intro en la fila: el aviso del mismo botón
            QCOMPARE(p.avisoLeido(), "No se puede abrir" + alta);
            QCOMPARE(p.e->navegacion.pagina(), "vuelos");
        }
        {
            Programa p;                                      // mandos sin enlace, sin GPS y en tierra
            p.piloto();
            p.despegar(60);
            p.dron.provocar(Fallo::Gps, true);
            QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-04"); }, 20));
            QCOMPARE(p.motivo("mando_casa"), "Volver a casa: el dron no tiene señal GPS");
            p.dron.provocar(Fallo::Gps, false);
            QVERIFY(p.hasta([&] { return !p.e->alarmas.activa("ALM-04"); }, 30));
            p.dron.provocar(Fallo::Enlace, true);
            QVERIFY(p.hasta([&] { return p.e->vuelo.sinEnlace(); }, 20));
            QCOMPARE(p.motivo("mando_casa"), "Volver a casa: no hay enlace con el dron");
            QCOMPARE(p.motivo("mando_aterrizar"), "Aterrizar ya: no hay enlace con el dron");
            p.captura("F07-03-Av");
        }
        {
            Programa p;                                      // aterrizar: por confirmar, en curso y en tierra
            p.piloto();
            p.despegar(60);
            QVERIFY(p.pulsar("mando_aterrizar"));
            p.pasar(1);
            QCOMPARE(p.motivo("mando_aterrizar"), "Aterrizar ya: falta confirmarlo en el panel");
            QVERIFY(p.pulsar("confirmar"));
            p.pasar(1);
            QCOMPARE(p.motivo("mando_aterrizar"), "Aterrizar ya: la orden ya está en curso");
            QVERIFY(p.hasta([&] { return p.e->vuelo.aterrizado(); }));
            p.pasar(1);
            QCOMPARE(p.motivo("mando_hover"), "Hover: el dron está en tierra");
            QVERIFY(p.pulsar("simular"));
            QCOMPARE(p.motivo("situacion_viento"), "Viento fuerte: solo en vuelo");
            QVERIFY(p.buscar("cerrarSimulacion"));
            p.captura("F07-D-Av");
        }
        {
            Programa p;                                      // el panel: destinos y salidas
            p.piloto();
            p.ponerPuntos(6);
            p.despegar(110);
            p.dron.provocar(Fallo::BateriaNoAlcanza, true);
            p.pasar(1);
            QVERIFY(p.pulsar("reconocer"));
            p.pasar(1);
            QVERIFY(p.pulsar("botonAsistente"));
            p.pasar(1);
            QVERIFY(p.pulsar("opcion_mas"));
            p.pasar(1);
            QCOMPARE(p.motivo("botonAsistente"), "Elija antes un destino");
            QCOMPARE(Programa::enVentana(p.buscar("aviso")).top(), 930.0);
            p.captura("F07c-6b-Av");
            const QString primero = p.e->asistente.opciones()->columna("opcion").first();
            QVERIFY(p.pulsar("opcion_" + primero));
            p.dron.provocar(Fallo::Viento, true);
            QVERIFY(p.hasta([&] { return p.e->asistente.elegida().isEmpty(); }));
            p.pasar(1);
            QCOMPARE(p.motivo("opcion_" + primero), primero + ": la batería no alcanza");
            QCOMPARE(Programa::enVentana(p.buscar("aviso")).top(), 930.0);
            p.captura("F07c-N-Av");
        }
        {
            Programa p;                                      // fuera de la zona
            p.piloto();
            p.despegar(150);
            p.dron.provocar(Fallo::Geovalla, true);
            QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-06"); }, 60));
            p.pasar(1);
            QVERIFY(p.pulsar("reconocer"));
            p.pasar(1);
            QCOMPARE(p.motivo("mando_hover"), "Salir de hover: con una alarma alta, la salida se elige en el panel");
            p.captura("F07-06b-Av");
        }
        {
            Programa p;                                      // la inspectora
            p.inspectora();
            QVERIFY(p.pulsar("Inspecciones") && p.pulsar("Línea MT tramo 3"));
            p.pasar(1);
            QCOMPARE(p.motivo("accion_0"), "No se puede dar acceso: la inspección está completada");
            p.captura("F11-CS-Av");
            QVERIFY(p.pulsar("nuevaInspeccion"));
            QCOMPARE(p.motivo("guardar"), "Falta: nombre, sector, fecha, ruta");
            p.captura("F12-Av");
            QVERIFY(p.pulsar("editarRuta"));
            QCOMPARE(p.motivo("seguir"), "Falta: ruta");
            const int id = p.inspeccionPendiente();
            QVERIFY(id > 0 && p.pulsar("Peñaltar"));
            p.pasar(1);
            QVERIFY(p.pulsar("accion_0"));
            QVERIFY(p.pulsar("fechaAcceso"));
            QTest::keyClick(p.ventana, Qt::Key_A, Qt::ControlModifier);
            QTest::keyClick(p.ventana, Qt::Key_Backspace);
            QCOMPARE(p.motivo("seguirAcceso"), "Falta: fecha");
            p.captura("F11b-F-Av");
            QTest::keyClick(p.ventana, Qt::Key_Escape);      // quita el aviso y además cierra el diálogo
            QTest::qWait(20);
            QVERIFY(!p.buscar("aviso") && !p.buscar("seguirAcceso"));

            QVERIFY(p.pulsar("Histórico de revisiones") && p.pulsar("Línea MT tramo 3"));
            p.pasar(1);
            QCOMPARE(p.motivo("accion_0"), "Esta inspección todavía no tiene informe");
            p.captura("F16-CS-Av");

            const int hecha = p.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
            QVERIFY(p.e->navegacion.abrirInspeccion(hecha) && p.pulsar("hallazgo_4"));
            QObject *pagina = p.buscar("pantalla")->property("item").value<QObject *>();
            const QString foto = p.carpeta.path() + "/IMG_0412.jpg";
            QVERIFY(QFile::copy(":/fotos/h2.jpg", foto));
            QVERIFY(QMetaObject::invokeMethod(pagina, "ponerFoto", Q_ARG(QVariant, QVariant(QUrl::fromLocalFile(foto)))));
            QCOMPARE(p.motivo("fotoNueva"), "No hay fotos más recientes");
            QVERIFY(p.pulsar("fotoVieja"));
            p.pasar(1);
            QCOMPARE(p.motivo("fotoVieja"), "No hay fotos más antiguas");
            QVERIFY(p.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(foto)));
            QCOMPARE(p.motivo("guardarHallazgo"), "Falta: posición, elemento, prioridad");
            p.captura("F14n-Av");
            QVERIFY(p.pulsar("cancelarHallazgo"));
            QVERIFY(p.e->navegacion.generarInforme(hecha));
            QTest::qWait(60);
            QCOMPARE(p.motivo("subir_0"), "Ya es el primero");
            p.captura("F15a-Av");
            QQuickItem *lista = p.buscar("subir_0")->parentItem()->parentItem()->parentItem();
            lista->setProperty("contentY", lista->property("contentHeight").toDouble() - lista->height());
            QTest::qWait(60);
            QCOMPARE(p.motivo("bajar_11"), "Ya es el último");
            QVERIFY(p.pulsar("pasarAFirmar"));
            p.pasar(1);
            QCOMPARE(p.motivo("exportar"), "Firme el informe para exportarlo");
            p.captura("F15b-Av");
        }
        {
            Programa p;                                      // acceso caducado y listas vacías
            p.inspectora();
            const int id = p.inspeccionPendiente();
            const int javier = p.e->db.valor("SELECT id FROM usuarios WHERE usuario = 'javier'").toInt();
            QVERIFY(p.e->accesos.preparar(id, javier, dentroDe(1), "10:00") && p.e->accesos.confirmar());
            QVERIFY(p.pulsar("salir"));
            p.piloto();
            QVERIFY(p.pulsar("elegirMision"));
            QVERIFY(p.e->db.ejecutar("UPDATE accesos SET caduca_en = '2020-01-01T00:00:00.000Z'"));
            p.e->db.avisar();
            p.pasar(1);
            QVERIFY(p.pulsar("Peñaltar"));
            p.pasar(1);
            QCOMPARE(p.motivo("accion_0"), "No se puede abrir: su acceso ha caducado");
            p.captura("F03-CS-Av");
            QTest::mouseDClick(p.ventana, Qt::LeftButton, {}, Programa::enVentana(p.buscar("accion_0")).center().toPoint() - QPoint(600, 0));
            QCOMPARE(p.avisoLeido(), "No se puede abrir: su acceso ha caducado");

            p.e->db.ejecutar("PRAGMA foreign_keys = OFF");
            for (const char *tabla : {"accesos", "alarmas", "telemetria", "vuelos", "misiones", "informes", "fotos", "hallazgos", "inspecciones"})
                QVERIFY2(p.e->db.ejecutar(QString("DELETE FROM %1").arg(tabla)), tabla);
            p.e->db.avisar();
            p.pasar(1);
            const QString vacia = "No hay nada que filtrar: la lista está vacía";
            QCOMPARE(p.motivo("filtro_Planificada"), vacia);
            QCOMPARE(p.motivo("filtroDron"), vacia);
            p.captura("F03-0-Av");
            QVERIFY(p.pulsar("Histórico de vuelos"));
            QCOMPARE(p.motivo("filtroDron"), vacia);
            QVERIFY(p.pulsar("Registro de eventos"));
            p.e->registro.elegir("tipo", "Sesión");          // el registro no se puede vaciar: dos filtros que no casan
            p.e->registro.elegir("severidad", "Alta");
            QCOMPARE(p.motivo("exportar"), "No se puede exportar: la lista está vacía");
            QVERIFY(p.pulsar("salir"));
            p.inspectora();
            QVERIFY(p.pulsar("Inspecciones"));
            QCOMPARE(p.motivo("filtro_Pendiente"), vacia);
            QVERIFY(p.pulsar("Histórico de revisiones"));
            QCOMPARE(p.motivo("filtro_Completada"), vacia);
        }
    }

    void cuantoDuraElAvisoYQueLoQuita()
    {
        Programa p;
        p.piloto();
        QVERIFY(p.pulsar("nuevaMision"));
        QCOMPARE(p.motivo("guardarYPreparar"), "Falta: nombre, fecha");
        p.pasar(4);
        QVERIFY(p.buscar("aviso"));
        QCOMPARE(p.motivo("guardarYPreparar"), "Falta: nombre, fecha");      // el mismo botón: otros 5 s
        p.pasar(4);
        QVERIFY(p.buscar("aviso"));
        p.pasar(1.2);
        QVERIFY(!p.buscar("aviso"));

        // Una pulsación lo quita y hace lo suyo. Una tecla, también. Encima del aviso, solo se quita.
        QVERIFY(p.pulsar("guardarYPreparar") && p.buscar("aviso"));
        QVERIFY(p.pulsar("usarPlantilla"));
        QVERIFY(!p.buscar("aviso") && p.buscar("cancelarDialogo"));
        QVERIFY(p.pulsar("cancelarDialogo"));
        p.pasar(1);
        QVERIFY(p.pulsar("campoNombre") && p.pulsar("guardarYPreparar") && p.buscar("aviso"));
        p.teclear("P");
        QVERIFY(!p.buscar("aviso"));
        QCOMPARE(p.buscar("campoNombre")->property("texto").toString(), "P");
        QVERIFY(p.pulsar("guardarYPreparar"));
        QCOMPARE(p.avisoLeido(), "Falta: fecha");
        QVERIFY(p.pulsar("aviso"));
        QVERIFY(!p.buscar("aviso"));
        QCOMPARE(p.e->navegacion.pagina(), "misionNueva");

        // Intro lo saca en el sitio del botón, sin quitar el foco. Mantenido, una sola vez.
        QVERIFY(p.pulsar("campoNombre"));
        QTest::keyClick(p.ventana, Qt::Key_Return);
        QCOMPARE(p.avisoLeido(), "Falta: fecha");
        const QRectF conIntro = Programa::enVentana(p.buscar("aviso"));
        p.teclear("e");                                      // el foco sigue en el campo
        QCOMPARE(p.buscar("campoNombre")->property("texto").toString(), "Pe");
        QVERIFY(p.pulsar("guardarYPreparar"));
        QCOMPARE(Programa::enVentana(p.buscar("aviso")), conIntro);
        QVERIFY(p.pulsar("campoNombre"));
        QTest::keyClick(p.ventana, Qt::Key_Return);
        for (int i = 0; i < 60; ++i) {
            QKeyEvent otra(QEvent::KeyPress, Qt::Key_Return, {}, "\r", true);
            QCoreApplication::sendEvent(p.ventana, &otra);
            p.pasar(0.1);
        }
        QVERIFY(!p.buscar("aviso"));

        // Si el botón se activa, se quita y no manda nada. Si cambia el motivo, cambia el texto sin alargarlo.
        QVERIFY(p.pulsar("guardarYPreparar") && p.buscar("aviso"));
        p.pasar(3);
        p.buscar("campoNombre")->setProperty("texto", "");
        QCOMPARE(p.avisoLeido(), "Falta: nombre, fecha");
        p.pasar(2.1);
        QVERIFY(!p.buscar("aviso"));
        QVERIFY(p.pulsar("guardarYPreparar") && p.buscar("aviso"));
        p.buscar("campoNombre")->setProperty("texto", "Peñaltar");
        p.buscar("campoFecha")->setProperty("texto", dentroDe(1));
        QVERIFY(!p.buscar("aviso"));
        QCOMPARE(p.e->navegacion.pagina(), "misionNueva");

        // El tabulador se salta los deshabilitados
        p.buscar("campoNombre")->setProperty("texto", "");
        p.pasar(1);
        QVERIFY(p.pulsar("campoNombre"));
        for (int i = 0; i < 20; ++i) {
            QTest::keyClick(p.ventana, Qt::Key_Tab);
            QVERIFY(!p.buscar("guardarYPreparar")->hasActiveFocus());
        }
        // Al cambiar de pantalla se quita
        QVERIFY(p.pulsar("guardarYPreparar") && p.buscar("aviso"));
        p.e->navegacion.ir("inicio");
        QVERIFY(!p.buscar("aviso"));
    }

    // D34 con los mandos: un botón deshabilitado nunca manda la orden, tampoco si se activa entre los dos clics.
    void dosClicsEnUnMandoDeshabilitado()
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        // La primera vale y el mando queda en curso: la segunda no saca el aviso
        p.dobleClic("mando_casa");
        QCOMPARE(p.e->db.valor("SELECT COUNT(*) FROM eventos WHERE accion = 'Orden enviada: volver a casa'").toInt(), 1);
        QVERIFY(!p.activo("mando_casa") && !p.buscar("aviso"));
        p.pasar(1);
        QCOMPARE(p.motivo("mando_casa"), "Volver a casa: la orden ya está en curso");
        // Dos clics seguidos en un deshabilitado: el aviso sigue
        p.pasar(1);
        p.dobleClic("mando_casa");
        QVERIFY(p.buscar("aviso"));

        // Sin GPS «Volver a casa» no se puede. Vuelve la señal entre los dos clics: el segundo no manda.
        QVERIFY(p.pulsar("mando_hover"));
        QVERIFY(p.hasta([&] { return p.e->vuelo.estado() == EstadoDron::Hover; }, 20));
        p.dron.provocar(Fallo::Enlace, true);
        QVERIFY(p.hasta([&] { return p.e->vuelo.sinEnlace(); }, 20));
        p.pasar(1);
        const int ordenes = p.e->db.valor("SELECT COUNT(*) FROM eventos WHERE tipo = 'Orden'").toInt();
        QVERIFY(!p.activo("mando_aterrizar"));
        QVERIFY(p.pulsar("mando_aterrizar") && p.buscar("aviso"));
        p.dron.provocar(Fallo::Enlace, false);
        QVERIFY(p.hasta([&] { return p.activo("mando_aterrizar"); }, 0.4));
        QVERIFY(!p.buscar("aviso"));                         // se ha activado
        QVERIFY(p.pulsar("mando_aterrizar"));
        QVERIFY(p.e->vuelo.ordenPendiente().isEmpty());
        QCOMPARE(p.e->db.valor("SELECT COUNT(*) FROM eventos WHERE tipo = 'Orden'").toInt(), ordenes);
        p.pasar(1);
        QVERIFY(p.pulsar("mando_aterrizar"));                // ya no es la mitad de un doble clic
        QVERIFY(!p.e->vuelo.ordenPendiente().isEmpty() || p.e->asistente.tipo() == "confirmar");
    }

    void elAvisoSeQuitaConUnaAlarma()
    {
        Programa p;
        p.piloto();
        p.despegar(60);
        QCOMPARE(p.motivo("salir"), "No se puede cerrar la sesión: hay una misión en curso");
        p.dron.provocar(Fallo::Viento, true);
        QVERIFY(p.hasta([&] { return p.e->alarmas.activa("ALM-05"); }, 4));
        QVERIFY(!p.buscar("aviso"));
        QVERIFY(!p.motivo("salir").isEmpty());
        p.dron.provocar(Fallo::Viento, false);
        QVERIFY(p.hasta([&] { return !p.e->alarmas.activa("ALM-05"); }, 4.5));
        QVERIFY(!p.buscar("aviso"));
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
