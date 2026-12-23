// Pruebas de la lógica. Cada prueba usa una carpeta y una base nuevas, que se borran al terminar.
// El tiempo se adelanta a mano: un vuelo de varios minutos se prueba en un momento.
#include "Bateria.h"
#include "Estacion.h"
#include "Formato.h"
#include "FuenteDronDemo.h"
#include "Imagenes.h"
#include "Sonido.h"

#include <QImage>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QTemporaryDir>
#include <QtTest>

// Fuente quieta: devuelve lo que la prueba escriba en «t». No obedece órdenes ni sabe provocar fallos.
class FuenteFija : public FuenteDron
{
public:
    Telemetria t;
    void enviar() { emit datos(t); }
    void iniciarMision(const PlanVuelo &) override { t.estado = EstadoDron::EnVuelo; }
    void hover() override {}
    void pasarAManual() override {}
    void volverACasa() override {}
    void irYAterrizar(const Punto &) override {}
    void aterrizarAqui() override {}
    void volverARuta(const Punto &) override {}
};

// Una estación completa con el dron de demostración.
struct Banco
{
    QTemporaryDir carpeta;
    FuenteDronDemo dron;
    std::unique_ptr<Estacion> e;
    QString error;

    explicit Banco(bool demo = true) { abrir(demo); }
    void abrir(bool demo = true)
    {
        e.reset();
        e = Estacion::crear(carpeta.path() + "/datos", carpeta.path() + "/salida", dron, demo, error, 1000);
        if (!e)
            qFatal("No se abre la base: %s", qPrintable(error));
        // Mapa de la zona ya descargado. La descarga tiene su propia prueba.
        if (e->db.valor("SELECT COUNT(*) FROM mapas_offline").toInt() == 0)
            e->db.ejecutar("INSERT INTO mapas_offline (nombre, norte, sur, este, oeste, zoom, fecha)"
                           " VALUES ('Zona', 39.50, 39.42, -0.30, -0.39, 17, '2026-12-17')");
        pasar(0.2);
    }
    void pasar(double segundos)
    {
        for (int i = 0; i < qRound(segundos * 10); ++i) {
            dron.avanzar(0.1);
            e->pasarTiempo(0.1);
        }
    }
    // Avanza hasta que se cumpla la condición. false si no llega a tiempo.
    template <typename F> bool hasta(F condicion, double maximo = 900)
    {
        for (double t = 0; t < maximo; t += 0.1) {
            if (condicion())
                return true;
            pasar(0.1);
        }
        return condicion();
    }
    void entrar(const QString &rol, const QString &usuario, const QString &contrasena)
    {
        if (e->sesion.paso() == "dentro")
            e->sesion.cerrar();
        e->sesion.elegirRol(rol);
        e->sesion.comprobarUsuario(usuario);
        e->sesion.entrar(contrasena);
        if (e->sesion.paso() != "dentro")
            qFatal("No se puede entrar");
    }
    void piloto() { entrar("piloto", "javier", "piloto-2026"); }
    void inspectora() { entrar("inspector", "elena", "inspectora-2026"); }
    int misionEjemplo() { return e->db.valor("SELECT id FROM misiones WHERE nombre = 'Misión de ejemplo'").toInt(); }
    void despegar(double segundos = 60)
    {
        if (e->sesion.rol() != "piloto")
            piloto();
        if (!e->prevuelo.comprobar(misionEjemplo()) || !e->prevuelo.pedirInicio() || !e->prevuelo.confirmarInicio())
            qFatal("No despega: %s", qPrintable(e->prevuelo.error()));
        pasar(segundos);
    }
    QStringList alarmas()
    {
        QStringList codigos;
        for (const auto &a : e->alarmas.lista()->filas())
            codigos << a["codigo"].toString();
        return codigos;
    }
    int eventos(const QString &texto)
    {
        return e->db.valor("SELECT COUNT(*) FROM eventos WHERE accion LIKE ? OR resultado LIKE ?",
                           {"%" + texto + "%", "%" + texto + "%"}).toInt();
    }
    QString escribir(const QString &nombre, const QByteArray &datos)
    {
        QFile f(carpeta.path() + "/" + nombre);
        if (!f.open(QIODevice::WriteOnly) || f.write(datos) != datos.size())
            qFatal("No se puede escribir %s", qPrintable(nombre));
        return f.fileName();
    }
    QString foto(const QString &nombre, const char *formato = "JPG")
    {
        QImage imagen(640, 480, QImage::Format_RGB32);
        imagen.fill(QColor(120, 140, 160));
        const QString ruta = carpeta.path() + "/" + nombre;
        if (!imagen.save(ruta, formato))
            qFatal("No se puede crear la foto");
        return ruta;
    }
};

// JSON escrito con comillas simples, para leerlo mejor.
static QByteArray json(const char *texto) { return QByteArray(texto).replace('\'', '"'); }

static QString dentroDe(int dias) { return QDate::currentDate().addDays(dias).toString("dd-MM-yyyy"); }
static const QVariantList TRAZO = {QVariant(QVariantList{QVariantMap{{"x", 0.1}, {"y", 0.5}}, QVariantMap{{"x", 0.9}, {"y", 0.4}}})};

class PruebasLogica : public QObject
{
    Q_OBJECT

private slots:
    // ── Sesión y permisos ─────────────────────────────────

    void sesionEnTresPasos()
    {
        Banco b;
        Sesion &s = b.e->sesion;
        QCOMPARE(s.paso(), "rol");
        QVERIFY(!s.comprobarUsuario("javier"));            // no se puede saltar un paso
        QVERIFY(!s.entrar("piloto-2026"));
        QVERIFY(s.elegirRol("piloto"));
        QVERIFY(!s.comprobarUsuario("elena"));             // existe, pero es inspectora
        QCOMPARE(s.error(), "No hay ningún piloto con ese usuario.\nRevíselo o vuelva atrás para cambiar de rol.");
        QCOMPARE(s.paso(), "usuario");
        QVERIFY(s.comprobarUsuario("Javier"));             // las mayúsculas dan igual
        QCOMPARE(s.paso(), "contrasena");
        QVERIFY(!s.entrar("mala"));
        QCOMPARE(s.error(), "La contraseña no es correcta. Escríbala otra vez.");
        s.atras();
        QCOMPARE(s.paso(), "usuario");
        s.atras();
        QCOMPARE(s.paso(), "rol");
        b.piloto();
        QCOMPARE(s.nombre(), "Javier");
        QVERIFY(s.cerrar());
        QCOMPARE(s.usuarioId(), 0);
        QCOMPARE(b.e->registro.lista()->cuenta(), 0);      // sin sesión no se ve el registro
    }

    void contrasenaNuncaEnClaro()
    {
        Banco b;
        b.e->sesion.elegirRol("piloto");
        b.e->sesion.comprobarUsuario("piloto-2026");       // la contraseña escrita en el campo del usuario
        b.e->sesion.atras();
        b.piloto();
        const auto u = b.e->db.filas("SELECT sal, hash FROM usuarios");
        QCOMPARE(u.size(), 2);
        QVERIFY(u[0]["sal"] != u[1]["sal"]);
        QCOMPARE(u[0]["hash"].toByteArray().size(), 32);
        b.e->db.ejecutar("PRAGMA wal_checkpoint(TRUNCATE)");
        QFile f(b.carpeta.path() + "/datos/estacion.sqlite");
        QVERIFY(f.open(QIODevice::ReadOnly));
        const QByteArray todo = f.readAll();
        QVERIFY(!todo.contains("piloto-2026"));
        QVERIFY(!todo.contains("inspectora-2026"));
    }

    void permisosDeCadaRol()
    {
        Banco b;
        Estacion &e = *b.e;
        const int dron = e.db.valor("SELECT id FROM drones").toInt();
        const int plantilla = e.db.valor("SELECT id FROM rutas WHERE plantilla = 1").toInt();
        QCOMPARE(e.misiones.crear("Nadie", dron, dentroDe(1)), 0);      // sin sesión
        b.inspectora();
        QCOMPARE(e.misiones.crear("De Elena", dron, dentroDe(1)), 0);   // D14
        QVERIFY(!e.prevuelo.comprobar(b.misionEjemplo()));
        QVERIFY(!e.vuelo.iniciar(b.misionEjemplo()));
        QVERIFY(!e.planificador.abrirMision(b.misionEjemplo()));
        b.piloto();
        QCOMPARE(e.inspecciones.crear("De Javier", "Tramo 3", dentroDe(1), "", plantilla), 0);
        QVERIFY(!e.accesos.preparar(1, 1, dentroDe(1), "10:00"));
        QVERIFY(!e.hallazgos.abrir(1));
        QVERIFY(!e.informes.preparar(1));
        QCOMPARE(e.accesos.usuarios()->cuenta(), 0);
        QVERIFY(b.eventos("sin permiso") >= 6);
        QCOMPARE(e.db.valor("SELECT COUNT(*) FROM misiones").toInt(), 2);   // solo las de ejemplo
    }

    void inspectoraNoMandaElDron()
    {
        Banco b;
        b.inspectora();
        QVERIFY(!b.e->vuelo.pulsarHover());
        QVERIFY(!b.e->vuelo.volverACasa());
        QVERIFY(!b.e->vuelo.aterrizarAqui());
        QVERIFY(!b.e->vuelo.pasarAManual());
        QVERIFY(!b.e->alarmas.reconocer("ALM-01"));
        QCOMPARE(b.e->vuelo.error(), "Su rol no permite hacer esto.");
    }

    // ── Misiones, inspecciones y accesos ──────────────────

    void unEjemploPorLista()
    {
        Banco b;
        b.piloto();
        QCOMPARE(b.e->misiones.lista()->cuenta(), 1);
        QCOMPARE(b.e->historicos.vuelos()->cuenta(), 1);
        QCOMPARE(b.e->planificador.plantillas()->cuenta(), 1);
        b.inspectora();
        QCOMPARE(b.e->inspecciones.lista()->cuenta(), 1);
        QCOMPARE(b.e->historicos.revisiones()->cuenta(), 1);
        QVERIFY(b.e->hallazgos.abrir(b.e->inspecciones.lista()->fila(0)["id"].toInt()));
        QCOMPARE(b.e->hallazgos.lista()->cuenta(), 12);
    }

    void misionValidaYFiltros()
    {
        Banco b;
        b.piloto();
        Misiones &m = b.e->misiones;
        const int dron = m.drones()->fila(0)["id"].toInt();
        QCOMPARE(m.falta("", 0, ""), "Falta: nombre, dron, fecha");
        QCOMPARE(m.crear("misión DE ejemplo", dron, dentroDe(1)), 0);
        QCOMPARE(m.error(), "Ya hay una misión con ese nombre.");
        QCOMPARE(m.campoError(), "nombre");
        QCOMPARE(m.crear("Nueva", dron, "31-02-2027"), 0);
        QCOMPARE(m.error(), "Escriba la fecha como dd-mm-aaaa.");
        QCOMPARE(m.crear("Nueva", dron, dentroDe(-1)), 0);
        QCOMPARE(m.error(), "La fecha ya ha pasado.");
        const int id = m.crear("Nueva", dron, dentroDe(1));
        QVERIFY(id > 0);
        QCOMPARE(m.lista()->cuenta(), 2);                  // la lista se actualiza sola
        m.filtrar("En curso", 0);
        QCOMPARE(m.lista()->cuenta(), 0);
        m.filtrar("Planificada", dron);
        QCOMPARE(m.lista()->cuenta(), 2);
        m.filtrar("", dron + 100);
        QCOMPARE(m.lista()->cuenta(), 0);
        QVERIFY(m.editar(id, "Otra", dron, dentroDe(2)));
        QVERIFY(b.eventos("Misión creada: Nueva") == 1);
    }

    void accesoDaLaMisionYCaduca()
    {
        Banco b;
        Estacion &e = *b.e;
        const int plantilla = e.db.valor("SELECT id FROM rutas WHERE plantilla = 1").toInt();
        b.inspectora();
        QCOMPARE(e.inspecciones.falta("", "", "", 0), "Falta: nombre, sector, fecha, ruta");
        const int id = e.inspecciones.crear("Peñaltar", "Sector 1", dentroDe(3), "", plantilla);
        QVERIFY2(id > 0, qPrintable(e.inspecciones.error()));
        QCOMPARE(e.inspecciones.crear("Peñaltar", "Sector 1", dentroDe(3), "", plantilla), 0);
        QCOMPARE(e.inspecciones.error(), "Ya hay una inspección con ese nombre.");
        const int mision = e.db.valor("SELECT id FROM misiones WHERE nombre = 'Peñaltar'").toInt();

        b.piloto();                                        // sin acceso, el piloto no la ve
        QCOMPARE(e.misiones.lista()->cuenta(), 1);
        QCOMPARE(e.misiones.motivoNoAbrir(mision), "sin acceso");

        b.inspectora();
        const int javier = e.accesos.usuarios()->fila(0)["id"].toInt();
        QVERIFY(!e.accesos.preparar(id, javier, "mañana", "10:00"));
        QCOMPARE(e.accesos.error(), "Escriba la fecha como dd-mm-aaaa y la hora como hh:mm.");
        QVERIFY(!e.accesos.preparar(id, javier, dentroDe(-1), "10:00"));
        QCOMPARE(e.accesos.error(), "La caducidad tiene que ser posterior a este momento.");
        QVERIFY(!e.accesos.confirmar());                   // no hay nada preparado
        QVERIFY(e.accesos.preparar(id, javier, dentroDe(3), "10:00"));
        QCOMPARE(e.accesos.resumen()["usuario"].toString(), "Javier");
        QVERIFY(e.accesos.confirmar());
        QCOMPARE(e.inspecciones.lista()->fila(0)["pilotos"].toString().section(' ', 0, 2),
                 "Javier, hasta " + dentroDe(3).left(5));

        b.piloto();
        QCOMPARE(e.misiones.lista()->cuenta(), 2);
        QCOMPARE(e.misiones.motivoNoAbrir(mision), "");
        QVERIFY(e.planificador.abrirMision(mision));

        e.accesos.revisarCaducidad(QDateTime::currentDateTime().addDays(4));   // pasan los días
        QCOMPARE(e.misiones.motivoNoAbrir(mision), "acceso caducado");
        QVERIFY(!e.planificador.ponerWaypoint(39.46, -0.34));                  // tampoco con ella abierta
        QVERIFY(!e.prevuelo.comprobar(mision));
        QVERIFY(!e.vuelo.iniciar(mision));
        const QVariantMap fila = e.misiones.lista()->fila(e.misiones.lista()->posicionDe(mision));
        QVERIFY(!fila["puedeAbrir"].toBool());
        QCOMPARE(b.eventos("caducado"), 1);
        QCOMPARE(e.db.valor("SELECT usuario FROM eventos WHERE accion LIKE '%caducado%'").toString(), "Sistema");
    }

    void accesoVencidoAntesDeLaRevision()
    {
        // La hora manda aunque el temporizador todavía no haya pasado.
        Banco b;
        const int mision = b.misionEjemplo();
        b.e->db.ejecutar("UPDATE misiones SET creada_por = (SELECT id FROM usuarios WHERE usuario = 'elena') WHERE id = ?", {mision});
        b.e->db.ejecutar("INSERT INTO accesos (mision_id, usuario_id, rol, concedido_por, concedido_en, caduca_en, estado)"
                         " SELECT ?, id, 'piloto', id, '', ?, 'activo' FROM usuarios WHERE usuario = 'javier'",
                         {mision, Formato::aBase(QDateTime::currentDateTime().addSecs(-1))});
        b.piloto();
        QCOMPARE(b.e->misiones.motivoNoAbrir(mision), "acceso caducado");
    }

    void inspeccionFiltrosYEstados()
    {
        Banco b;
        b.inspectora();
        Inspecciones &i = b.e->inspecciones;
        const int plantilla = b.e->db.valor("SELECT id FROM rutas WHERE plantilla = 1").toInt();
        const int id = i.crear("Bloque 7", "Tramo 4", dentroDe(1), "Apoyos", plantilla);
        i.filtrar("Pendiente");
        QCOMPARE(i.lista()->cuenta(), 1);
        i.filtrar("Completada");
        QCOMPARE(i.lista()->cuenta(), 1);
        i.filtrar("En curso");
        QCOMPARE(i.lista()->cuenta(), 0);
        QCOMPARE(i.pendientes()->cuenta(), 2);                // la nueva y el informe que falta
        QCOMPARE(i.pendientes()->fila(0)["falta"].toString(), "Dar acceso a un piloto");
        QCOMPARE(i.pendientes()->fila(1)["falta"].toString(), "Hacer el informe");
        QVERIFY(!i.cambiarEstado(id, "Completada"));       // todavía no se ha volado
        QVERIFY(i.editar(id, "Bloque 7 bis", "Tramo 4", dentroDe(2), "", b.e->db.valor("SELECT ruta_id FROM inspecciones WHERE id = ?", {id}).toInt()));
        QCOMPARE(b.e->db.valor("SELECT nombre FROM misiones WHERE inspeccion_id = ?", {id}).toString(), "Bloque 7 bis");
        // La ruta es una copia: la plantilla no se toca.
        QVERIFY(b.e->db.valor("SELECT ruta_id FROM inspecciones WHERE id = ?", {id}).toInt() != plantilla);
        b.e->historicos.filtrarRevisiones("", "Tramo 4");
        QCOMPARE(b.e->historicos.revisiones()->cuenta(), 1);
        b.e->historicos.filtrarRevisiones("Completada", "Tramo 4");
        QCOMPARE(b.e->historicos.revisiones()->cuenta(), 0);
    }

    // ── Planificación y prevuelo ──────────────────────────

    void dibujarUnaMision()
    {
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        const int id = b.e->misiones.crear("Dibujada", 1, dentroDe(1));
        QVERIFY(p.abrirMision(id));
        QCOMPARE(p.falta(), "Falta: ruta, geovalla, punto de emergencia");
        QVERIFY(!b.e->prevuelo.comprobar(id));
        const Punto casa{39.46, -0.345};
        for (const auto &q : {QPointF(0, 0), QPointF(200, 0), QPointF(200, 200), QPointF(0, 200)}) {
            const Punto w = Geo::desplazar(casa, q.x(), q.y());
            QVERIFY(p.ponerWaypoint(w.lat, w.lon));
        }
        for (const auto &q : {QPointF(-100, -100), QPointF(300, -100), QPointF(300, 300), QPointF(-100, 300)}) {
            const Punto v = Geo::desplazar(casa, q.x(), q.y());
            QVERIFY(p.ponerVertice(v.lat, v.lon));
        }
        QVERIFY(p.ponerPuntoEmergencia(39.4605, -0.3445));
        QVERIFY(p.ponerPuntoEmergencia(39.4606, -0.3446));
        QVERIFY(p.borrarPuntoEmergencia("P1"));
        QVERIFY(p.ponerPuntoEmergencia(39.4607, -0.3447));   // vuelve a usar el nombre libre
        QCOMPARE(p.puntosEmergencia()->cuenta(), 2);
        QCOMPARE(p.falta(), "");
        QCOMPARE(p.longitud(), "800 m");                     // 200 × 3 y la vuelta
        QVERIFY(!p.cambiarAltitud(2, "alta"));
        QCOMPARE(p.error(), "Escriba la altitud en metros.");
        QVERIFY(!p.cambiarAltitud(2, "0"));
        QVERIFY(p.cambiarAltitud(2, "62,5"));
        QCOMPARE(p.waypoints()->fila(1)["altitud"].toDouble(), 62.5);

        const Punto fuera = Geo::desplazar(casa, 200, 500);
        QVERIFY(p.moverWaypoint(3, fuera.lat, fuera.lon));
        QCOMPARE(p.tramosFuera(), "2–4");
        QVERIFY(b.e->prevuelo.comprobar(id));
        QVERIFY(!b.e->prevuelo.puedeIniciar());
        QCOMPARE(b.e->prevuelo.comprobaciones()->fila(0)["detalle"].toString(),
                 "La ruta sale de la zona permitida en el tramo 2–4");
        QVERIFY(!b.e->prevuelo.pedirInicio());
        QVERIFY(p.borrarWaypoint(3));
        QCOMPARE(p.tramosFuera(), "");
        QVERIFY(p.guardarPlantilla("Cuadrado"));
        QVERIFY(!p.guardarPlantilla("cuadrado"));
        QCOMPARE(p.error(), "Ya hay una plantilla con ese nombre.");
        QVERIFY(b.e->prevuelo.comprobar(id));
        QVERIFY(b.e->prevuelo.puedeIniciar());
    }

    void inspectoraDibujaYVinculaLaRuta()
    {
        Banco b;
        b.inspectora();
        Planificador &p = b.e->planificador;
        QVERIFY(p.nuevaRuta());
        QVERIFY(!p.guardar("Vacía"));
        QCOMPARE(p.error(), "Falta: ruta");
        QVERIFY(p.ponerWaypoint(39.46, -0.345) && p.ponerWaypoint(39.461, -0.345));
        QCOMPARE(p.rutaId(), 0);                             // hasta «Guardar ruta» no se guarda nada
        QVERIFY(p.guardar("Ruta de Elena"));
        const int id = b.e->inspecciones.crear("Con ruta propia", "Tramo 3", dentroDe(1), "", p.rutaId());
        QVERIFY(id > 0);
        QVERIFY(p.abrirInspeccion(id));
        QCOMPARE(p.waypoints()->cuenta(), 2);
    }

    void prevueloSinMapaNiBateria()
    {
        QTemporaryDir carpeta;
        FuenteFija fuente;
        QString error;
        auto e = Estacion::crear(carpeta.path(), carpeta.path(), fuente, true, error, 1000);
        QVERIFY(e);
        e->sesion.elegirRol("piloto");
        e->sesion.comprobarUsuario("javier");
        e->sesion.entrar("piloto-2026");
        const int id = e->misiones.lista()->fila(0)["id"].toInt();
        QVERIFY(e->prevuelo.comprobar(id));
        QCOMPARE(e->prevuelo.fallidas(), 4);                 // sin datos: batería, satélites y enlace. Y sin mapa
        fuente.t.enlace = 98;
        fuente.t.satelites = 14;
        fuente.t.autonomia = 22 * 0.25;                      // 25 %
        fuente.enviar();
        QVERIFY(e->prevuelo.comprobar(id));
        QCOMPARE(e->prevuelo.fallidas(), 2);                 // batería y mapa
        QCOMPARE(e->prevuelo.consejo(), "«Iniciar misión» no está disponible. Cambie la batería y descargue el mapa.");
        QVERIFY(!e->prevuelo.comprobaciones()->fila(1)["superada"].toBool());
        QVERIFY(!e->prevuelo.comprobaciones()->fila(4)["superada"].toBool());
        // Ninguna fuente está obligada a saber provocar fallos (D8).
        for (int i = 0; i < 9; ++i)
            QCOMPARE(e->simulacion.situaciones()->fila(i)["motivo"].toString(), "este simulador no lo puede provocar");
    }

    // ── Vuelo ─────────────────────────────────────────────

    void vueloEnteroAcabaEnElHistorico()
    {
        Banco b;
        Estacion &e = *b.e;
        const int plantilla = e.db.valor("SELECT id FROM rutas WHERE plantilla = 1").toInt();
        b.inspectora();
        const int inspeccion = e.inspecciones.crear("Vuelo entero", "Tramo 3", dentroDe(0), "", plantilla);
        QVERIFY(e.accesos.preparar(inspeccion, e.accesos.usuarios()->fila(0)["id"].toInt(), dentroDe(1), "10:00"));
        QVERIFY(e.accesos.confirmar());
        b.piloto();
        const int mision = e.db.valor("SELECT id FROM misiones WHERE nombre = 'Vuelo entero'").toInt();
        QVERIFY(e.prevuelo.comprobar(mision));
        QVERIFY2(e.prevuelo.puedeIniciar(), qPrintable(e.prevuelo.comprobaciones()->fila(1)["detalle"].toString()));
        QVERIFY(!e.prevuelo.confirmarInicio());              // hay que pedirlo antes
        QVERIFY(e.prevuelo.pedirInicio());
        QVERIFY(e.prevuelo.confirmarInicio());
        b.pasar(1);
        QCOMPARE(e.vuelo.modo(), "MANUAL");                  // D4
        QVERIFY(e.vuelo.ordenConfirmada());
        QVERIFY(!e.sesion.cerrar());                         // en vuelo no se puede salir
        QCOMPARE(e.db.valor("SELECT estado FROM inspecciones WHERE id = ?", {inspeccion}).toString(), "En curso");
        QCOMPARE(e.historicos.vuelos()->cuenta(), 1);        // el que está en el aire no sale

        const double bateria = e.vuelo.bateria();
        QVERIFY(b.hasta([&] { return e.vuelo.waypoint() >= 6; }));
        QVERIFY(e.vuelo.bateria() < bateria);
        QVERIFY(e.vuelo.enlace() < 98);                      // más lejos, menos enlace
        QVERIFY(qAbs(e.vuelo.altitud() - 60) < 1);
        QVERIFY(e.vuelo.velocidad() > 5);
        QVERIFY(b.hasta([&] { return e.vuelo.rutaTerminada(); }));
        QCOMPARE(b.alarmas(), QStringList());                // un vuelo normal no da alarmas
        QVERIFY(!e.vuelo.terminar());                        // todavía está en el aire
        QVERIFY(e.vuelo.volverACasa());
        QVERIFY(b.hasta([&] { return e.vuelo.aterrizado(); }));
        QVERIFY(e.vuelo.distanciaCasa() < 1);
        const int puntos = e.vuelo.trayectoria().size();
        QVERIFY(puntos > 100);
        QVERIFY(e.vuelo.terminar());

        QCOMPARE(e.historicos.vuelos()->cuenta(), 2);
        const QVariantMap vuelo = e.historicos.vuelos()->fila(0);
        QCOMPARE(vuelo["estado"].toString(), "Completado");
        QVERIFY(e.historicos.trayectoria(vuelo["id"].toInt()).size() >= puntos);
        QCOMPARE(e.historicos.telemetria(vuelo["id"].toInt()).size(), e.historicos.trayectoria(vuelo["id"].toInt()).size());
        const QVariantMap detalle = e.historicos.vuelo(vuelo["id"].toInt());
        QCOMPARE(detalle["piloto"].toString(), "Javier");
        QCOMPARE(detalle["waypoint"].toInt(), 12);
        QCOMPARE(detalle["totalWaypoints"].toInt(), 12);
        QCOMPARE(detalle["trayectoria"].toList().size(), e.historicos.trayectoria(vuelo["id"].toInt()).size());
        QVERIFY(detalle["distancia"].toString().endsWith(" km"));
        e.historicos.filtrarVuelos(999);
        QCOMPARE(e.historicos.vuelos()->cuenta(), 0);
        QCOMPARE(e.misiones.lista()->cuenta(), 1);           // completada: ya no se elige
        b.inspectora();
        QCOMPARE(e.db.valor("SELECT estado FROM inspecciones WHERE id = ?", {inspeccion}).toString(), "Completada");
        QVERIFY(e.hallazgos.abrir(inspeccion));
        QCOMPARE(e.hallazgos.lista()->cuenta(), 0);
        // En la revisión va el camino entero, con la vuelta a casa, igual que en el histórico (F14, fallo 37).
        QCOMPARE(e.hallazgos.rutaVolada(), e.historicos.trayectoria(vuelo["id"].toInt()));
    }

    void vueloSinTerminarLaRuta()
    {
        Banco b;
        b.despegar(30);
        QVERIFY(b.e->vuelo.volverACasa());
        QVERIFY(b.hasta([&] { return b.e->vuelo.aterrizado(); }));
        QVERIFY(b.e->vuelo.terminar());
        QCOMPARE(b.e->historicos.vuelos()->fila(0)["estado"].toString(), "Interrumpido");
        QCOMPARE(b.e->misiones.lista()->fila(0)["estado"].toString(), "Interrumpida");
        b.despegar(5);                                       // se puede volver a volar
        QVERIFY(b.e->vuelo.enVuelo());
    }

    void cadaOrdenMueveElDron()
    {
        Banco b;
        Vuelo &v = b.e->vuelo;
        b.despegar(60);
        QVERIFY(v.pulsarHover());
        QCOMPARE(v.ordenEnviada(), "hover");
        QVERIFY(!v.ordenConfirmada());                       // enviada, pero el dron aún no ha contestado
        b.pasar(1);
        QVERIFY(v.ordenConfirmada());
        QCOMPARE(v.modo(), "GUIADO");
        const Punto parado = v.punto();
        b.pasar(10);
        QVERIFY(Geo::distancia(parado, v.punto()) < 0.1);
        QCOMPARE(v.mandoHover()["texto"].toString(), "Salir de hover");
        QVERIFY(v.pulsarHover());
        b.pasar(5);
        QCOMPARE(v.modo(), "MANUAL");
        QVERIFY(Geo::distancia(parado, v.punto()) > 10);
        QVERIFY(!v.mandoRuta()["disponible"].toBool());      // ya está en la ruta

        // A P2, que está donde dice la ruta.
        const Punto p2 = Rutas::leer(b.e->db, b.e->db.valor("SELECT ruta_id FROM misiones WHERE id = ?", {b.misionEjemplo()}).toInt()).emergencias[1].punto;
        QVERIFY(v.irYAterrizar("P2"));
        QVERIFY(!v.irYAterrizar("P9"));
        b.pasar(1);
        QCOMPARE(v.estadoTexto(), "volando a P2");
        QVERIFY(b.hasta([&] { return v.aterrizado(); }));
        QVERIFY(Geo::distancia(v.punto(), p2) < 1);
        QVERIFY(v.altitud() < 0.5);
        QVERIFY(v.terminar());

        // Aterrizar aquí: dos pasos y en la vertical.
        b.despegar(40);
        QVERIFY(!v.confirmarOrden());
        QVERIFY(v.pedirAterrizaje());
        QCOMPARE(v.mandoAterrizar()["motivo"].toString(), "por confirmar");
        v.cancelarOrden();
        QVERIFY(!v.confirmarOrden());
        QVERIFY(v.pedirAterrizaje());
        const Punto aqui = v.punto();
        QVERIFY(v.confirmarOrden());
        QVERIFY(b.hasta([&] { return v.aterrizado(); }));
        QVERIFY(Geo::distancia(v.punto(), aqui) < 3);
    }

    void margenYPuntoDeNoRetorno()
    {
        const Dron dron{20, 10};                             // 20 minutos, 10 m/s
        QCOMPARE(Bateria::consumo(6000, 0, dron), 50.0);     // 600 s = 10 min = la mitad
        QCOMPARE(Bateria::consumo(6000, 5, dron), 100.0);    // con viento de cara va a la mitad
        QCOMPARE(Bateria::necesariaParaVolver(6000, 0, dron), 70.0);   // más la reserva del 20 %
        QVERIFY(Bateria::consumo(100, 50, dron) > 0);        // más viento que velocidad: no divide por cero

        Banco b;
        b.despegar(100);
        const Vuelo &v = b.e->vuelo;
        QVERIFY(v.distanciaCasa() > 300);
        QVERIFY(qAbs(v.margen() - (v.bateria() - v.bateriaNecesaria())) < 0.001);
        const double antes = v.margen();
        QVERIFY(b.e->simulacion.pulsar("viento"));
        b.pasar(1);
        QVERIFY(v.margen() < antes - 5);                     // el viento adelanta el punto de no retorno
    }

    void ordenSinRespuesta()
    {
        QTemporaryDir carpeta;
        FuenteFija fuente;
        QString error;
        auto e = Estacion::crear(carpeta.path(), carpeta.path(), fuente, true, error, 1000);
        e->sesion.elegirRol("piloto");
        e->sesion.comprobarUsuario("javier");
        e->sesion.entrar("piloto-2026");
        fuente.t = {39.46, -0.345, 0, 0, 0, 25, 22, 98, 14, EstadoDron::EnTierra, 0};
        fuente.enviar();
        QVERIFY(e->vuelo.iniciar(e->misiones.lista()->fila(0)["id"].toInt()));
        fuente.t.altitud = 60;
        fuente.enviar();
        QVERIFY(e->vuelo.pulsarHover());
        for (int i = 0; i < 60; ++i) {
            fuente.enviar();
            e->pasarTiempo(0.1);
        }
        QVERIFY(!e->vuelo.ordenConfirmada());
        QCOMPARE(e->db.valor("SELECT COUNT(*) FROM eventos WHERE accion LIKE '%no confirma%'").toInt(), 1);
        // Si dejan de llegar datos, a los 2 s son obsoletos (E3).
        e->pasarTiempo(1.8);
        QVERIFY(!e->vuelo.sinEnlace());
        e->pasarTiempo(0.2);
        QVERIFY(e->vuelo.sinEnlace());
        QCOMPARE(e->alarmas.principal()["codigo"].toString(), "ALM-03");
    }

    // ── Alarmas y simulación ──────────────────────────────

    void cadaSituacionDaSuAlarma_data()
    {
        QTest::addColumn<QString>("situacion");
        QTest::addColumn<QStringList>("esperadas");
        QTest::newRow("batería baja") << "bateria" << QStringList{"ALM-02"};
        QTest::newRow("no alcanza") << "noAlcanza" << QStringList{"ALM-01"};
        QTest::newRow("enlace") << "enlace" << QStringList{"ALM-03"};
        QTest::newRow("GPS") << "gps" << QStringList{"ALM-04"};
        QTest::newRow("viento") << "viento" << QStringList{"ALM-05"};
        QTest::newRow("geovalla") << "geovalla" << QStringList{"ALM-06"};
        QTest::newRow("ruta") << "ruta" << QStringList{"ALM-07"};
        QTest::newRow("altitud") << "altitud" << QStringList{"ALM-08"};
        QTest::newRow("doble") << "doble" << QStringList{"ALM-01", "ALM-05"};   // la alta, primero
    }
    void cadaSituacionDaSuAlarma()
    {
        QFETCH(QString, situacion);
        QFETCH(QStringList, esperadas);
        Banco b;
        b.despegar(60);
        QCOMPARE(b.alarmas(), QStringList());
        QVERIFY(b.e->simulacion.pulsar(situacion));
        QCOMPARE(b.alarmas(), QStringList());                // no se crea a mano: la detecta la lógica
        QVERIFY2(b.hasta([&] { return b.alarmas() == esperadas; }, 60), qPrintable(b.alarmas().join(",")));
        b.pasar(3);
        QCOMPARE(b.alarmas(), esperadas);
        QCOMPARE(b.eventos("Fallo provocado en la demostración"), 1);
        QCOMPARE(b.e->alarmas.otras(), esperadas.size() - 1);
        QCOMPARE(b.e->db.valor("SELECT COUNT(*) FROM alarmas WHERE codigo = ? AND vuelo_id = ?",
                                 {esperadas[0], b.e->vuelo.vueloId()}).toInt(), 1);

        QVERIFY(b.e->simulacion.todoNormal());
        if (situacion == "geovalla" || situacion == "ruta") {
            // El menú no mueve el dron: sigue apartado, con su alarma, hasta que el piloto lo trae (fallos 13 y 40).
            b.pasar(10);                                     // acaba de apartarse
            const QPointF antes(b.e->vuelo.latitud(), b.e->vuelo.longitud());
            b.pasar(10);
            QCOMPARE(b.alarmas(), esperadas);
            QVERIFY(QLineF(antes, QPointF(b.e->vuelo.latitud(), b.e->vuelo.longitud())).length() < 1e-6);
            QVERIFY(b.e->simulacion.texto().startsWith("Simulando: fuera de la"));
            if (situacion == "geovalla")
                QVERIFY(b.e->asistente.reconocer() && b.e->asistente.confirmarOpcion() && b.e->asistente.confirmar());
            else
                QVERIFY(b.e->vuelo.volverALaRuta());
        }
        QVERIFY2(b.hasta([&] { return b.alarmas().isEmpty(); }, 60), qPrintable(b.alarmas().join(",")));
        QCOMPARE(b.e->db.valor("SELECT COUNT(*) FROM alarmas WHERE resuelta_en IS NULL").toInt(), 0);
        for (const auto &s : b.e->simulacion.situaciones()->filas())
            QCOMPARE(s["activa"].toBool(), s["codigo"] == "normal");     // sin fallos, la marcada es «Todo normal»
    }

    void dosAlarmasSeReconocenPorPrioridad()
    {
        Banco b;
        Alarmas &a = b.e->alarmas;
        b.despegar(60);
        b.dron.provocar(Fallo::Viento, true);
        b.pasar(1);
        QCOMPARE(a.sonido(), "media");
        b.dron.provocar(Fallo::BateriaNoAlcanza, true);
        b.pasar(1);
        QCOMPARE(b.alarmas(), QStringList({"ALM-01", "ALM-05"}));
        QCOMPARE(a.otras(), 1);
        QCOMPARE(a.sonido(), "alta");
        QVERIFY(!a.reconocer("ALM-05"));
        QCOMPARE(a.error(), "Primero, la de prioridad alta");
        QVERIFY(a.reconocer("ALM-01"));
        QCOMPARE(a.sonido(), "media");                       // la otra sigue sin reconocer
        QCOMPARE(b.alarmas().size(), 2);                     // reconocer no es resolver
        QVERIFY(a.reconocer("ALM-05"));
        QVERIFY(!a.reconocer("ALM-05"));
        QCOMPARE(b.e->db.valor("SELECT reconocida_por FROM alarmas WHERE codigo = 'ALM-01'").toString(), "Javier");
        QCOMPARE(b.eventos("Reconocida"), 2);
    }

    void bateriaNoAlcanzaHastaP2()
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(110);
        QVERIFY(e.simulacion.pulsar("noAlcanza"));
        b.pasar(1);
        QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);       // hover automático
        QVERIFY(e.asistente.abierto());
        QCOMPARE(e.asistente.paso(), 1);
        QCOMPARE(e.vuelo.mandoCasa()["motivo"].toString(), "no llega");
        QVERIFY(!e.vuelo.volverACasa());
        QCOMPARE(e.vuelo.mandoHover()["motivo"].toString(), "alarma activa");
        QVERIFY(e.asistente.reconocer());
        QCOMPARE(e.asistente.paso(), 2);
        QCOMPARE(e.asistente.opciones()->cuenta(), 4);       // P1, P2, casa y aquí
        QVERIFY(e.asistente.opciones()->fila(0)["recomendada"].toBool());
        QVERIFY(!e.asistente.elegir("casa"));                // no viable
        QVERIFY(e.asistente.elegida() != "casa");
        QVERIFY(e.asistente.elegir("P2"));
        QVERIFY(e.asistente.confirmarOpcion());
        e.asistente.volver();
        QCOMPARE(e.asistente.paso(), 2);
        QVERIFY(e.asistente.confirmarOpcion());
        QVERIFY(e.asistente.confirmar());
        b.pasar(2);
        QVERIFY(e.asistente.enManiobra());
        QCOMPARE(e.vuelo.estadoTexto(), "volando a P2");
        QVERIFY(e.asistente.abortar());                      // para y vuelve a elegir
        b.pasar(1);
        QCOMPARE(e.asistente.paso(), 2);
        QVERIFY(!e.asistente.enManiobra());
        QVERIFY(e.asistente.elegir("P2") && e.asistente.confirmarOpcion() && e.asistente.confirmar());
        QVERIFY(b.hasta([&] { return e.vuelo.aterrizado(); }));
        QVERIFY(e.vuelo.terminar());
        QVERIFY(!e.asistente.abierto());
        QCOMPARE(b.alarmas(), QStringList());
        QVERIFY(b.eventos("ir a P2 y aterrizar") >= 1);
    }

    void enlacePerdidoYRecuperado()
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("enlace"));
        b.pasar(0.2);                                        // E1: «dato obsoleto» en menos de 200 ms
        QVERIFY(e.vuelo.sinEnlace());
        QCOMPARE(e.vuelo.mandoHover()["motivo"].toString(), "sin enlace");
        QVERIFY(!e.vuelo.pulsarHover());
        const Punto ultima = e.vuelo.punto();
        QVERIFY(e.asistente.reconocer());
        b.pasar(12);
        QCOMPARE(e.vuelo.segundosSinEnlace(), 12);
        QCOMPARE(Geo::distancia(ultima, e.vuelo.punto()), 0.0);   // se queda la última posición válida
        QVERIFY(e.simulacion.pulsar("enlace"));              // recuperar
        b.pasar(3);
        QCOMPARE(b.alarmas(), QStringList());
        QCOMPARE(e.asistente.paso(), 3);
        QCOMPARE(e.vuelo.estadoTexto(), "volviendo a casa"); // protección a bordo
        int saltos = 0;                                      // el tramo sin datos queda marcado
        for (const QVariant &p : e.vuelo.trayectoria())
            saltos += p.toMap()["salto"].toBool();
        QCOMPARE(saltos, 1);
        QVERIFY(e.asistente.elegir("manual"));
        b.pasar(1);
        QCOMPARE(e.vuelo.modo(), "MANUAL");
        QVERIFY(!e.asistente.abierto());
    }

    // Fallo 1 del probador: el dron aterriza mientras hay una alarma. El vuelo siempre tiene que poder terminarse.
    void enTierraSiempreSePuedeTerminar_data()
    {
        QTest::addColumn<QString>("situacion");
        QTest::addColumn<bool>("aterrizando");      // el enlace se corta con «Aterrizar ya» en curso
        for (const char *s : {"bateria", "noAlcanza", "enlace", "gps", "viento", "geovalla", "ruta", "altitud", "doble"}) {
            QTest::newRow(qPrintable(QString("%1, y después sin enlace").arg(s))) << s << false;
            QTest::newRow(qPrintable(QString("%1, aterrizando sin enlace").arg(s))) << s << true;
        }
    }
    void enTierraSiempreSePuedeTerminar()
    {
        QFETCH(QString, situacion);
        QFETCH(bool, aterrizando);
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar(situacion));
        QVERIFY(b.hasta([&] { return !b.alarmas().isEmpty(); }, 60));
        b.pasar(1);
        if (aterrizando && situacion != "enlace") {
            QVERIFY(e.vuelo.aterrizarAqui());
            b.pasar(1);
        }
        b.dron.provocar(Fallo::Enlace, true);
        b.pasar(300);                                        // nadie toca nada: el dron ya está en tierra
        QVERIFY(e.vuelo.sinEnlace());
        // Vuelve el enlace. Los demás fallos siguen: tampoco pueden dejar el vuelo abierto.
        b.dron.provocar(Fallo::Enlace, false);
        b.pasar(3);
        if (!e.vuelo.aterrizado())                           // sin GPS no puede volver solo a casa
            QVERIFY(e.vuelo.aterrizarAqui());
        QVERIFY(b.hasta([&] { return e.vuelo.aterrizado(); }, 120));
        b.pasar(3);
        QVERIFY2(!b.alarmas().contains("ALM-03"), "ALM-03 sigue abierta con enlace");
        // Las que quedan de verdad se reconocen y sale el botón de terminar.
        for (int i = 0; i < 4 && e.asistente.tipo() == "reconocer"; ++i) {
            QVERIFY(e.asistente.reconocer());
            b.pasar(0.2);
        }
        QCOMPARE(e.asistente.tipo(), "terminada");
        QCOMPARE(e.asistente.boton(), "Terminar e ir a Inicio");
        QVERIFY(e.asistente.pulsarBoton());
        QVERIFY(!e.vuelo.enVuelo());
        QCOMPARE(b.alarmas(), QStringList());
        QCOMPARE(e.db.valor("SELECT COUNT(*) FROM alarmas WHERE resuelta_en IS NULL").toInt(), 0);
    }

    void aterrizadoEnCasaSinHaberVistoElRegreso()
    {
        Banco b;
        b.despegar(60);
        QVERIFY(b.e->simulacion.pulsar("enlace"));
        b.pasar(200);
        QVERIFY(b.e->simulacion.todoNormal());
        b.pasar(1);
        QVERIFY(b.e->vuelo.aterrizado());
        QVERIFY(b.e->vuelo.distanciaCasa() < 5);
        QCOMPARE(b.e->vuelo.estadoTexto(), "aterrizado en casa");
    }

    void sinGps()
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("gps"));
        b.pasar(1);
        QCOMPARE(e.vuelo.posicion(), "Sin señal");
        QVERIFY(!e.vuelo.hayMargen());
        QCOMPARE(e.vuelo.mandoCasa()["motivo"].toString(), "sin GPS");
        QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);
        QVERIFY(e.asistente.reconocer() && e.asistente.elegir("aqui") && e.asistente.confirmarOpcion() && e.asistente.confirmar());
        QVERIFY(b.hasta([&] { return e.vuelo.aterrizado(); }));
        QVERIFY(e.vuelo.terminar());
    }

    void salirYEntrarEnLaGeovalla_data()
    {
        QTest::addColumn<QString>("salida");
        QTest::newRow("volver a la ruta") << "ruta";
        QTest::newRow("volver a casa") << "casa";
        QTest::newRow("salir con la emisora") << "manual";
        QTest::newRow("aterrizar aquí") << "aqui";
    }
    void salirYEntrarEnLaGeovalla()
    {
        QFETCH(QString, salida);
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.vuelo.dentroDeZona());
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        QVERIFY(!e.vuelo.dentroDeZona());                    // ha volado fuera de verdad
        b.pasar(1);
        QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);
        QVERIFY(e.asistente.reconocer());
        QCOMPARE(e.asistente.opciones()->cuenta(), 4);
        QCOMPARE(e.asistente.opciones()->fila(0)["opcion"].toString(), "ruta");
        QVERIFY(e.asistente.opciones()->fila(0)["recomendada"].toBool());
        for (const auto &o : e.asistente.opciones()->filas())
            QVERIFY2(o["viable"].toBool(), qPrintable(o["motivo"].toString()));
        QVERIFY(e.asistente.elegir(salida) && e.asistente.confirmarOpcion() && e.asistente.confirmar());

        if (salida == "aqui") {
            QVERIFY(b.hasta([&] { return e.vuelo.aterrizado(); }));
            QVERIFY(e.alarmas.fueraDeZona());                // aterriza fuera: el problema sigue
            return;
        }
        QVERIFY(b.hasta([&] { return e.vuelo.dentroDeZona(); }, 60));
        QVERIFY(b.hasta([&] { return !e.alarmas.fueraDeZona(); }, 5));
        QVERIFY(!e.asistente.abierto());
        if (salida == "casa") {
            QCOMPARE(e.vuelo.estadoTexto(), "volando a casa");
        } else {
            QVERIFY(b.hasta([&] { return b.alarmas().isEmpty() && e.vuelo.modo() == "MANUAL"; }, 60));
            QVERIFY(b.hasta([&] { return e.vuelo.rutaTerminada(); }));     // sigue y acaba la ruta
        }
    }

    void salidaSinBateriaNoOfreceCasa()
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        QVERIFY(e.asistente.reconocer());
        b.dron.provocar(Fallo::BateriaNoAlcanza, true);
        b.pasar(1);
        QCOMPARE(e.asistente.codigo(), "ALM-06");            // uno abierto a la vez
        QCOMPARE(e.asistente.opciones()->fila(1)["motivo"].toString(), "no llega");
        QVERIFY(!e.asistente.elegir("casa"));
        QVERIFY(e.asistente.elegir("ruta"));
    }

    void volverALaRuta()
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(!e.vuelo.volverALaRuta());                   // ya está en ella
        QVERIFY(e.simulacion.pulsar("ruta"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeRuta(); }, 60));
        QCOMPARE(e.alarmas.principal()["prioridad"].toString(), "Baja");
        QVERIFY(!e.asistente.abierto());                     // baja: sin asistente
        QCOMPARE(e.vuelo.modo(), "MANUAL");                  // y sin hover automático
        b.pasar(3);
        QVERIFY(e.vuelo.distanciaRuta() > Umbrales::DESVIACION_RUTA);
        QVERIFY(e.vuelo.volverALaRuta());
        b.pasar(1);
        QCOMPARE(e.vuelo.estadoTexto(), "volviendo a la ruta");
        QVERIFY(b.hasta([&] { return e.vuelo.modo() == "MANUAL"; }, 30));
        QVERIFY(e.vuelo.distanciaRuta() < 2);
        QVERIFY(b.hasta([&] { return b.alarmas().isEmpty(); }, 5));
        QVERIFY(b.hasta([&] { return e.vuelo.rutaTerminada(); }));
    }

    void unaSituacionALaVez()
    {
        Banco b;
        b.despegar(60);
        QVERIFY(b.e->simulacion.pulsar("viento"));
        b.pasar(1);
        QCOMPARE(b.alarmas(), QStringList{"ALM-05"});
        QVERIFY(b.e->simulacion.pulsar("altitud"));          // la anterior se quita sola
        QVERIFY(b.hasta([&] { return b.alarmas() == QStringList{"ALM-08"}; }, 60));
        int activas = 0;
        for (const auto &s : b.e->simulacion.situaciones()->filas())
            activas += s["activa"].toBool();
        QCOMPARE(activas, 1);
    }

    void bateriaNuevaEntreDosVuelos()
    {
        Banco b;
        b.despegar(60);
        QVERIFY(b.e->simulacion.pulsar("bateria"));
        b.pasar(1);
        QVERIFY(b.e->vuelo.volverACasa());
        QVERIFY(b.hasta([&] { return b.e->vuelo.aterrizado(); }));
        QVERIFY(b.e->vuelo.bateria() < 40);
        QVERIFY(b.e->vuelo.terminar());
        b.pasar(0.2);
        QVERIFY(b.e->prevuelo.comprobar(b.misionEjemplo()));
        QVERIFY(b.e->prevuelo.puedeIniciar());
    }

    void demostracionApagada()
    {
        Banco b(false);
        b.despegar(30);
        QVERIFY(!b.e->simulacion.encendida());
        QCOMPARE(b.e->simulacion.situaciones()->cuenta(), 0);
        QVERIFY(!b.e->simulacion.pulsar("bateria"));
        QVERIFY(!b.e->simulacion.todoNormal());
        b.pasar(3);
        QCOMPARE(b.alarmas(), QStringList());
    }

    void demostracionRepetible()
    {
        Banco a, b;
        a.despegar(50);
        b.despegar(50);
        QCOMPARE(a.e->vuelo.latitud(), b.e->vuelo.latitud());
        QCOMPARE(a.e->vuelo.enlace(), b.e->vuelo.enlace());
        QCOMPARE(a.e->vuelo.altitud(), b.e->vuelo.altitud());
    }

    // ── Fallos de la ronda 1 del probador ─────────────────

    void alVolverALaRutaNoSaltaOtraAlarma()                  // fallo 2, con ALM-06
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        b.pasar(1);
        // Al salir ya había saltado ALM-07, y ALM-06 la ha sustituido. Desde aquí no puede haber otra.
        const QString cuenta = "SELECT COUNT(*) FROM alarmas WHERE codigo = 'ALM-07' AND vuelo_id = ?";
        const int antes = e.db.valor(cuenta, {e.vuelo.vueloId()}).toInt();
        QVERIFY(e.asistente.reconocer() && e.asistente.confirmarOpcion() && e.asistente.confirmar());
        QVERIFY(b.hasta([&] {
            if (b.alarmas().contains("ALM-07"))
                qFatal("ALM-07 salta mientras el dron vuelve a la ruta");
            return e.vuelo.estado() == EstadoDron::VolviendoRuta && !e.alarmas.fueraDeZona();
        }, 60));
        QCOMPARE(b.alarmas(), QStringList());
        QCOMPARE(e.vuelo.estadoTexto(), "volviendo a la ruta");          // todavía no ha llegado
        QVERIFY(b.hasta([&] { return e.vuelo.modo() == "MANUAL"; }, 60));
        QVERIFY(e.vuelo.estadoTexto().startsWith("de nuevo en la ruta · alarma cerrada "));
        QCOMPARE(b.alarmas(), QStringList());
        b.pasar(12);
        QCOMPARE(e.vuelo.estadoTexto(), "vuelo manual");
        QCOMPARE(e.db.valor(cuenta, {e.vuelo.vueloId()}).toInt(), antes);
    }

    void fueraDeLaRutaSeCierraAlLlegar()                     // fallo 2, con ALM-07 sola
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("ruta"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeRuta(); }, 60));
        b.pasar(3);
        QVERIFY(e.vuelo.volverALaRuta());
        b.pasar(0.2);
        while (e.vuelo.estado() == EstadoDron::VolviendoRuta) {
            QVERIFY(e.alarmas.fueraDeRuta());
            QCOMPARE(e.vuelo.estadoTexto(), "volviendo a la ruta");
            QCOMPARE(e.simulacion.texto(), "Simulando: fuera de la ruta");
            b.pasar(0.1);
        }
        QCOMPARE(b.alarmas(), QStringList());                // las tres cosas cambian a la vez
        QVERIFY(e.vuelo.estadoTexto().startsWith("de nuevo en la ruta · alarma cerrada "));
        QCOMPARE(e.simulacion.texto(), "Simular situación");
    }

    void laBandaEnsenaLaAltaSinReconocer()                   // fallo 3 (D26)
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        b.pasar(1);
        QVERIFY(e.asistente.reconocer());
        b.dron.provocar(Fallo::Enlace, true);
        b.pasar(1);
        QCOMPARE(b.alarmas(), QStringList({"ALM-03", "ALM-06"}));
        QCOMPARE(e.alarmas.principal()["codigo"].toString(), "ALM-03");
        QCOMPARE(e.alarmas.sonido(), "alta");
        QVERIFY(e.asistente.reconocer());
        // Ya reconocidas las dos: banda y panel con la misma, ALM-03, porque sin enlace no se manda nada (fallo 44)
        QCOMPARE(e.alarmas.principal()["codigo"].toString(), "ALM-03");
        QCOMPARE(e.alarmas.sonido(), "");
        QCOMPARE(e.asistente.codigo(), "ALM-03");
        b.pasar(3);
        QCOMPARE(e.alarmas.principal()["codigo"].toString(), e.asistente.codigo());
    }

    void elSonidoSigueALasAlarmas()                          // D28
    {
        Banco b;
        Estacion &e = *b.e;
        Sonido sonido(e.alarmas);
        b.despegar(60);
        QCOMPARE(sonido.sonando(), "");                      // sin alarmas, silencio

        b.dron.provocar(Fallo::Viento, true);
        QVERIFY(b.hasta([&] { return e.alarmas.activa("ALM-05"); }, 60));
        QCOMPARE(sonido.sonando(), "media");
        b.dron.provocar(Fallo::Enlace, true);                // salta otra más grave: manda la alta
        QVERIFY(b.hasta([&] { return e.alarmas.activa("ALM-03"); }, 60));
        QCOMPARE(sonido.sonando(), "alta");

        QVERIFY(e.asistente.reconocer());                    // calla la alta y queda la media
        QCOMPARE(sonido.sonando(), "media");
        QVERIFY(e.alarmas.reconocer("ALM-05"));
        QCOMPARE(sonido.sonando(), "");
        QVERIFY(e.alarmas.activa("ALM-03"));                 // reconocer no es resolver: siguen a la vista
        QVERIFY(e.alarmas.activa("ALM-05"));
    }

    void lasBajasNoSuenanYLaInspectoraNoOye()                // D28 y decisión de Isaac
    {
        Banco b;
        Estacion &e = *b.e;
        Sonido sonido(e.alarmas);
        b.inspectora();
        const int plantilla = e.db.valor("SELECT id FROM rutas WHERE plantilla = 1").toInt();
        const int inspeccion = e.inspecciones.crear("Peñaltar", "Tramo 3", dentroDe(0), "", plantilla);
        QVERIFY(e.accesos.preparar(inspeccion, e.accesos.usuarios()->fila(0)["id"].toInt(), dentroDe(1), "10:00"));
        QVERIFY(e.accesos.confirmar());
        b.piloto();
        const int mision = e.db.valor("SELECT id FROM misiones WHERE nombre = 'Peñaltar'").toInt();
        QVERIFY(e.prevuelo.comprobar(mision) && e.prevuelo.pedirInicio() && e.prevuelo.confirmarInicio());
        b.pasar(60);

        // ALM-07 es de prioridad baja: sale en la banda, pero no suena.
        QVERIFY(e.simulacion.pulsar("ruta"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeRuta(); }, 60));
        QCOMPARE(e.alarmas.principal()["prioridad"].toString(), "Baja");
        QCOMPARE(e.alarmas.sonido(), "");
        QCOMPARE(sonido.sonando(), "");

        // La inspectora sigue el vuelo en otra ventana, con una alarma media sin reconocer. Ella no la oye.
        QVERIFY(e.simulacion.pulsar("viento"));
        QVERIFY(b.hasta([&] { return e.alarmas.activa("ALM-05"); }, 60));
        QCOMPARE(sonido.sonando(), "media");
        FuenteDronDemo otroDron;
        QString error;
        auto otra = Estacion::crear(b.carpeta.path() + "/datos", b.carpeta.path() + "/salida", otroDron, true, error, 1000);
        QVERIFY2(otra, qPrintable(error));
        Sonido suyo(otra->alarmas);
        otra->sesion.elegirRol("inspector");
        otra->sesion.comprobarUsuario("elena");
        otra->sesion.entrar("inspectora-2026");
        b.pasar(1);
        QVERIFY(otra->navegacion.abrirInspeccion(inspeccion));
        otra->pasarTiempo(1);
        QCOMPARE(otra->tablero.datos()["banda"].toMap()["codigo"].toString(), "ALM-05");   // la ve…
        QCOMPARE(otra->alarmas.sonido(), "");                                              // …pero no suena
        QCOMPARE(suyo.sonando(), "");
        QCOMPARE(sonido.sonando(), "media");
    }

    void laMasNuevaSinReconocerVaEnLaBanda()                 // fallo 3 (decisión de Isaac)
    {
        // Las dos altas sin reconocer: la banda enseña la que acaba de saltar, que es la que el piloto no ha visto.
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        b.pasar(1);
        QCOMPARE(e.alarmas.principal()["codigo"].toString(), "ALM-06");
        b.dron.provocar(Fallo::Enlace, true);
        b.pasar(1);
        QCOMPARE(b.alarmas(), QStringList({"ALM-03", "ALM-06"}));
        QCOMPARE(e.alarmas.principal()["codigo"].toString(), "ALM-03");
        QCOMPARE(e.asistente.codigo(), "ALM-03");            // la banda y el panel enseñan la misma
    }

    void alAcabarLaRutaEsperaEnHover()                       // decisión de Isaac
    {
        Banco b;
        Vuelo &v = b.e->vuelo;
        b.despegar(1);
        QVERIFY(b.hasta([&] { return v.rutaTerminada(); }));
        QCOMPARE(v.estado(), EstadoDron::EnVuelo);           // todavía vuelve a la casa
        QVERIFY(b.hasta([&] { return v.estado() == EstadoDron::Hover; }, 300));
        QVERIFY(v.distanciaCasa() < 1);
        QCOMPARE(v.estadoTexto(), "en vuelo estacionario");
        b.pasar(30);
        QCOMPARE(v.estado(), EstadoDron::Hover);             // espera: no aterriza solo
        QVERIFY(!v.aterrizado());
        QVERIFY(v.pedirAterrizaje() && v.confirmarOrden());  // aterriza cuando lo pide el piloto
        QVERIFY(b.hasta([&] { return v.aterrizado(); }));
        QVERIFY(v.terminar());
        QCOMPARE(b.e->historicos.vuelos()->fila(0)["estado"].toString(), "Completado");
    }

    void dosAltasSinReconocerSePuedenCallar()
    {
        // El enlace se pierde antes de reconocer la primera: las dos se reconocen, una detrás de otra, en el panel.
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        b.pasar(1);
        b.dron.provocar(Fallo::Enlace, true);
        b.pasar(1);
        QCOMPARE(e.asistente.codigo(), "ALM-03");
        QVERIFY(e.asistente.reconocer());
        b.pasar(0.2);
        QCOMPARE(e.alarmas.sonido(), "alta");
        QCOMPARE(e.asistente.codigo(), "ALM-06");
        QCOMPARE(e.asistente.tipo(), "reconocer");
        QVERIFY(e.asistente.reconocer());
        b.pasar(0.2);
        QCOMPARE(e.alarmas.sonido(), "");
        QCOMPARE(e.asistente.codigo(), "ALM-03");            // y vuelve lo urgente
        QCOMPARE(e.asistente.tipo(), "enlace");
    }

    void lasAltasSoloSeReconocenEnElPanel()                  // fallos 4 y 5
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("doble"));
        b.pasar(1);
        const QVariantMap alta = e.alarmas.lista()->fila(0), media = e.alarmas.lista()->fila(1);
        QCOMPARE(alta["puedeReconocer"].toBool(), false);
        QCOMPARE(alta["motivo"].toString(), "Se reconoce en el panel");
        QCOMPARE(media["motivo"].toString(), "Primero, la de prioridad alta");
        QCOMPARE(e.asistente.tipo(), "reconocer");
        QVERIFY(e.asistente.reconocer());
        QVERIFY(e.alarmas.lista()->fila(1)["puedeReconocer"].toBool());
    }

    void soloUnaSituacionMarcada()                           // fallo 7
    {
        Banco b;
        Simulacion &s = b.e->simulacion;
        b.despegar(60);
        auto marcadas = [&] {
            QStringList codigos;
            for (const auto &f : s.situaciones()->filas()) {
                if (f["activa"].toBool())
                    codigos << f["codigo"].toString();
            }
            return codigos;
        };
        QCOMPARE(marcadas(), QStringList{"normal"});
        QVERIFY(s.pulsar("doble"));
        QCOMPARE(marcadas(), QStringList{"doble"});
        QVERIFY(s.pulsar("viento"));                         // cambia a la simple, no la quita
        QCOMPARE(marcadas(), QStringList{"viento"});
        QVERIFY(s.pulsar("viento"));
        QCOMPARE(marcadas(), QStringList{"normal"});
    }

    void laFotoDejaMarcaEnElMapa()                           // fallo 9
    {
        Banco b;
        b.despegar(60);
        QCOMPARE(b.e->tablero.datos()["fotos"].toList().size(), 0);
        QVERIFY(b.e->vuelo.pulsarHover());
        b.pasar(4);
        const QVariantList fotos = b.e->tablero.datos()["fotos"].toList();
        QCOMPARE(fotos.size(), 1);
        const Punto p{fotos[0].toMap()["latitud"].toDouble(), fotos[0].toMap()["longitud"].toDouble()};
        QVERIFY(Geo::distancia(p, b.e->vuelo.punto()) < 1);
        QVERIFY(b.e->vuelo.pulsarHover());
        b.pasar(5);
        QCOMPARE(b.e->tablero.datos()["fotos"].toList().size(), 1);      // sigue ahí cuando el dron se va
    }

    void dobleClicEnUnMando()                                // fallo 10 (D27)
    {
        Banco b;
        Vuelo &v = b.e->vuelo;
        b.despegar(60);
        QVERIFY(v.pulsarHover());
        QVERIFY(!v.pulsarHover());                           // sin confirmar
        b.pasar(0.2);
        QVERIFY(v.ordenConfirmada());                        // el dron ya ha contestado…
        QCOMPARE(v.mandoHover()["texto"].toString(), "Hover");
        QCOMPARE(v.mandoHover()["motivo"].toString(), "en curso");
        QVERIFY(!v.pulsarHover());                           // …y aun así el segundo clic no lo suelta
        b.pasar(0.5);
        QCOMPARE(v.estado(), EstadoDron::Hover);
        QCOMPARE(v.mandoHover()["texto"].toString(), "Salir de hover");
        QVERIFY(v.pulsarHover());
        QVERIFY(!v.pulsarHover());
        QVERIFY(v.volverACasa());                            // otro mando sí: puede ser una urgencia
        QVERIFY(!v.volverACasa());
    }

    void unMandoSinRespuestaSePuedeRepetir()
    {
        QTemporaryDir carpeta;
        FuenteFija fuente;
        QString error;
        auto e = Estacion::crear(carpeta.path(), carpeta.path(), fuente, true, error, 1000);
        e->sesion.elegirRol("piloto");
        e->sesion.comprobarUsuario("javier");
        e->sesion.entrar("piloto-2026");
        fuente.t = {39.46, -0.345, 0, 0, 0, 25, 22, 98, 14, EstadoDron::EnTierra, 0};
        fuente.enviar();
        QVERIFY(e->vuelo.iniciar(e->misiones.lista()->fila(0)["id"].toInt()));
        fuente.enviar();
        QVERIFY(e->vuelo.pulsarHover());
        for (int i = 0; i < 45; ++i) {
            fuente.enviar();
            e->pasarTiempo(0.1);
        }
        QVERIFY(!e->vuelo.pulsarHover());
        for (int i = 0; i < 10; ++i) {
            fuente.enviar();
            e->pasarTiempo(0.1);
        }
        QVERIFY(e->vuelo.pulsarHover());                     // a los 5 s sin respuesta se puede mandar otra vez
    }

    void fueraDeLaZonaSeVeADondeVuelve()                     // fallos 12 y 13
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.tablero.datos()["destino"].toMap().isEmpty());
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        b.pasar(1);
        QVERIFY(!e.tablero.datos()["destino"].toMap().isEmpty());        // antes de reconocer y de elegir
        QVERIFY(e.asistente.reconocer() && e.asistente.confirmarOpcion() && e.asistente.confirmar());
        while (!e.vuelo.dentroDeZona()) {
            QCOMPARE(e.simulacion.texto(), "Simulando: fuera de la geovalla");
            b.pasar(0.1);
        }
        b.pasar(0.2);
        QCOMPARE(e.simulacion.texto(), "Simular situación");
    }

    void sinBateriaElPanelDiceQueAterriza()                  // fallo 14
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("noAlcanza"));
        b.pasar(1);
        QCOMPARE(e.asistente.titulo(), "Dron parado en hover");
        QVERIFY(b.hasta([&] { return e.vuelo.estado() == EstadoDron::Aterrizando; }));
        b.pasar(0.2);
        QCOMPARE(e.asistente.titulo(), "Aterrizando aquí");
        QVERIFY(b.hasta([&] { return e.vuelo.aterrizado(); }));
        b.pasar(0.2);
        QCOMPARE(e.asistente.titulo(), "Aterrizado aquí");
        QVERIFY(e.asistente.reconocer());
        QCOMPARE(e.asistente.boton(), "Terminar e ir a Inicio");
    }

    void lineasDeAterrizarFuera()                            // fallo 17
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        QVERIFY(e.asistente.reconocer() && e.asistente.elegir("aqui") && e.asistente.confirmarOpcion());
        const QVariantMap linea = e.asistente.lineas()[1].toMap();
        QCOMPARE(linea["texto"].toString(), "Mire que no haya personas debajo.");
        QVERIFY(!linea["fuerte"].toBool());
    }

    void soloLasAlarmasTienenSeveridad()                     // F08
    {
        Banco b;
        b.despegar(60);
        QVERIFY(b.e->simulacion.pulsar("viento"));
        b.pasar(1);
        int alarmas = 0;
        for (const auto &f : b.e->registro.lista()->filas()) {
            const bool alarma = f["tipo"] == "Alarma";
            alarmas += alarma;
            QCOMPARE(f["severidad"].toString(), alarma ? "Media" : "—");
        }
        QCOMPARE(alarmas, 1);
        b.e->registro.elegir("severidad", "Media");
        QCOMPARE(b.e->registro.lista()->cuenta(), 1);
    }

    void laRutaVoladaVuelveACasa()                           // fallo 37: F14 y F15 como F09-V
    {
        Banco b;
        b.inspectora();
        const int id = b.e->inspecciones.lista()->fila(0)["id"].toInt();
        QVERIFY(b.e->hallazgos.abrir(id));
        const QVariantList ruta = b.e->hallazgos.rutaVolada();
        QVERIFY(ruta.size() > 12);
        const auto p = [&](int i) { return Punto{ruta[i].toMap()["latitud"].toDouble(), ruta[i].toMap()["longitud"].toDouble()}; };
        QVERIFY(Geo::distancia(p(0), p(ruta.size() - 1)) < 1);            // sale de casa y vuelve a ella
        const int vuelo = b.e->db.valor("SELECT v.id FROM vuelos v JOIN misiones m ON m.id = v.mision_id"
                                        " WHERE m.inspeccion_id = ?", {id}).toInt();
        QCOMPARE(ruta, b.e->historicos.trayectoria(vuelo));                 // la misma que en el histórico
        QVERIFY(b.e->informes.preparar(id));
        QCOMPARE(b.e->informes.datos()["ruta"].toList(), ruta);
        QVERIFY(b.e->informes.hallazgos()->fila(0)["latitud"].toDouble() > 39);
    }

    // ── Fallos de la ronda 3 del probador ─────────────────

    void elMenuNoMueveElDron()                               // fallos 13 y 40 (D8, D12)
    {
        for (const char *otra : {"viento", "enlace", "normal"}) {
            Banco b;
            Estacion &e = *b.e;
            b.despegar(60);
            QVERIFY(e.simulacion.pulsar("geovalla"));
            QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
            b.pasar(1);
            QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);
            const QPointF antes(e.vuelo.latitud(), e.vuelo.longitud());
            QVERIFY(e.simulacion.pulsar(otra));               // otra situación o «Todo normal», sin elegir salida
            // Sin enlace, a los 10 s el dron vuelve solo a casa (E3, protección a bordo). Aquí vuelve antes.
            b.pasar(QString(otra) == "enlace" ? 5 : 20);
            if (QString(otra) == "enlace") {
                QVERIFY(e.simulacion.pulsar("normal"));       // vuelve el enlace
                b.pasar(5);
            }
            QVERIFY2(e.alarmas.activa("ALM-06"), otra);       // la alarma no se cierra sola
            QVERIFY(!e.vuelo.dentroDeZona());
            QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);    // sigue parado fuera
            QVERIFY(QLineF(antes, QPointF(e.vuelo.latitud(), e.vuelo.longitud())).length() < 1e-6);
            if (QString(otra) != "viento")
                QCOMPARE(e.simulacion.texto(), "Simulando: fuera de la geovalla");
            // El piloto elige «Volver a la ruta»: el botón sigue así mientras el dron está fuera (F07-06d).
            // Con el enlace, el panel pasa antes por «Enlace recuperado · Elija qué hacer».
            for (int i = 0; i < 3 && e.vuelo.estado() == EstadoDron::Hover; ++i) {
                e.asistente.reconocer();
                if (e.asistente.opciones()->cuenta() > 0)
                    e.asistente.elegir(e.asistente.opciones()->fila(0)["opcion"].toString());   // la recomendada
                e.asistente.confirmarOpcion();
                e.asistente.confirmar();
                b.pasar(0.5);
            }
            QVERIFY2(e.vuelo.estado() != EstadoDron::Hover, otra);
            while (!e.vuelo.dentroDeZona()) {
                QVERIFY(e.alarmas.activa("ALM-06"));
                if (QString(otra) != "viento")
                    QCOMPARE(e.simulacion.texto(), "Simulando: fuera de la geovalla");
                b.pasar(0.1);
            }
            QVERIFY(b.hasta([&] { return !e.alarmas.activa("ALM-06"); }, 10));
        }
    }

    void elTramoSinEnlaceVaDiscontinuo()                     // fallo 41
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("enlace"));
        b.pasar(200);                                        // vuelve solo a casa y aterriza sin enlace
        QVERIFY(e.simulacion.pulsar("normal"));
        b.pasar(5);
        const QVariantList t = e.tablero.trayectoria();
        int saltos = 0;
        for (const QVariant &v : t)
            saltos += v.toMap()["salto"].toBool();
        QCOMPARE(saltos, 1);                                 // el tramo sin datos, uno solo
        const QVariantMap ultimo = t.last().toMap();
        QVERIFY(ultimo["salto"].toBool());                   // acaba donde ha aterrizado, en discontinua
        QVERIFY(Geo::distancia({ultimo["latitud"].toDouble(), ultimo["longitud"].toDouble()},
                               {e.vuelo.latitud(), e.vuelo.longitud()}) < 1);
        b.pasar(5);
        QCOMPARE(e.tablero.trayectoria().size(), t.size());  // en tierra no se añade nada más
    }

    // ── Fallos de la ronda 4 del probador ─────────────────

    void conAlm06ElEnlaceRecuperadoNoMandaElDron()           // fallo 49 (D12, D35)
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        b.pasar(2);                                          // ALM-06 sin reconocer, dron en hover fuera
        const QPointF antes(e.vuelo.latitud(), e.vuelo.longitud());
        QVERIFY(e.simulacion.pulsar("enlace"));
        b.pasar(8);                                          // menos de 10 s: no vuelve solo
        QCOMPARE(e.alarmas.principal()["codigo"].toString(), e.asistente.codigo());
        QVERIFY(e.simulacion.pulsar("normal"));              // vuelve el enlace y se cierra ALM-03
        b.pasar(5);
        QCOMPARE(b.alarmas(), QStringList{"ALM-06"});
        // La banda y el panel enseñan la misma: ALM-06, no el paso 3 de la ALM-03 ya cerrada.
        QCOMPARE(e.asistente.codigo(), "ALM-06");
        QCOMPARE(e.alarmas.principal()["codigo"].toString(), "ALM-06");
        QCOMPARE(e.asistente.tipo(), "reconocer");
        QCOMPARE(e.asistente.opciones()->cuenta(), 0);
        QVERIFY(!e.asistente.elegir("manual"));              // «Continuar el vuelo» ya no está
        QCOMPARE(e.simulacion.texto(), "Simulando: fuera de la geovalla");
        b.pasar(10);                                         // nadie elige: sigue parado fuera, con la alarma
        QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);
        QVERIFY(QLineF(antes, QPointF(e.vuelo.latitud(), e.vuelo.longitud())).length() < 1e-6);
        QVERIFY(e.alarmas.activa("ALM-06") && !e.alarmas.reconocida("ALM-06"));
        // El piloto reconoce y elige una de las cuatro salidas de ALM-06.
        QVERIFY(e.asistente.reconocer());
        QStringList salidas;
        for (const auto &o : e.asistente.opciones()->filas())
            salidas << o["opcion"].toString();
        QCOMPARE(salidas, QStringList({"ruta", "casa", "aqui", "manual"}));
        QVERIFY(e.asistente.elegir("manual") && e.asistente.confirmarOpcion() && e.asistente.confirmar());
        QVERIFY(b.hasta([&] { return !e.alarmas.activa("ALM-06"); }, 30));
        QVERIFY(e.vuelo.dentroDeZona());
    }

    void sinElegirSalidaAlm06NoSeCierra()                    // fallo 49: ninguna otra orden saca al dron
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        b.pasar(1);
        QVERIFY(!e.vuelo.pulsarHover());                     // «Salir de hover» deshabilitado con la alarma
        QVERIFY(e.asistente.mandoCasa());                    // el mando lleva al paso 3 de ALM-06…
        QVERIFY(e.alarmas.reconocida("ALM-06"));             // …y quien manda el dron ya ha visto la alarma
        QCOMPARE(e.asistente.codigo(), "ALM-06");
        QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);       // hasta confirmar no se mueve
        e.asistente.volver();
        b.pasar(5);
        QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);
        QVERIFY(e.alarmas.activa("ALM-06"));
    }

    void elBotonSigueFueraMientrasDuraLaAlarma()             // fallo 13 (F07-06d)
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        b.pasar(1);
        QVERIFY(e.asistente.reconocer() && e.asistente.elegir("ruta") && e.asistente.confirmarOpcion()
                && e.asistente.confirmar());
        // El botón, la geovalla en rojo y el dron fuera cambian a la vez: ni una décima antes ni después.
        int fuera = 0;
        for (int i = 0; i < 300 && e.vuelo.estado() != EstadoDron::EnVuelo; ++i) {
            b.pasar(0.1);
            const bool simulando = e.simulacion.texto() == "Simulando: fuera de la geovalla";
            QCOMPARE(simulando, e.alarmas.fueraDeZona());
            QCOMPARE(e.alarmas.fueraDeZona(), !e.vuelo.dentroDeZona());
            fuera += simulando;
        }
        QVERIFY(fuera > 0);
        QCOMPARE(e.simulacion.texto(), "Simular situación");
        QCOMPARE(b.alarmas(), QStringList());
    }

    // ── Fallos de la ronda 2 del probador ─────────────────

    void elEspacioNoCambiaYElAvanceCuadra()                  // fallo 21
    {
        Banco b;
        Estacion &e = *b.e;
        b.piloto();
        e.db.ejecutar("DELETE FROM mapas_offline");
        QVERIFY(e.navegacion.abrirMision(b.misionEjemplo()));
        e.navegacion.abrirMapaOffline();
        e.mapas.ponerNivel(1);
        const QString antes = e.mapas.espacio();
        // «336 kB» o «1,5 MB» en bytes
        const auto bytes = [](const QString &t) {
            const double n = QString(t.section(' ', 0, 0)).replace(',', '.').toDouble();
            return t.endsWith("MB") ? n * 1e6 : t.endsWith("GB") ? n * 1e9 : n * 1e3;
        };
        QVERIFY(e.mapas.descargar({"#EAF0E4", "#E0E9D8", "#D2E0CB", "#D3E4F0", "#FAFBF8"}));
        QTRY_VERIFY_WITH_TIMEOUT(e.mapas.parte() > 0.2, 20000);
        QCOMPARE(e.mapas.espacio(), antes);                  // durante
        const QString avance = e.mapas.avance();
        const double hecho = bytes(avance.section(" de ", 0, 0)), total = bytes(avance.section(" de ", 1));
        const double porcentaje = e.mapas.porcentaje().section(' ', 1, 1).toDouble();
        QVERIFY2(qAbs(hecho / total * 100 - porcentaje) < 3, qPrintable(avance + " · " + e.mapas.porcentaje()));
        QCOMPARE(total, bytes(antes));                       // el total es el espacio necesario
        QTRY_COMPARE_WITH_TIMEOUT(e.mapas.estado(), "terminada", 20000);
        QCOMPARE(e.mapas.espacio(), antes);                  // y al terminar (F05-T)
        QCOMPARE(e.mapas.parte(), 1.0);
    }

    void losTextosDeAyudaDePrepararMision()                  // fallo 23
    {
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        const int sinRuta = b.e->misiones.crear("Sin ruta", 1, dentroDe(1));
        QVERIFY(p.abrirMision(sinRuta));
        QCOMPARE(p.nota(), "Pulse en el mapa para poner el primer waypoint");      // F04
        QVERIFY(p.nuevaRuta());
        QVERIFY(p.importar(QUrl::fromLocalFile(EJEMPLOS "/mision_ejemplo.geojson")));
        const int id = p.crearMision("Con archivo", 1, dentroDe(1));                 // «Guardar y salir»
        QVERIFY(id > 0);
        QVERIFY(p.abrirMision(b.misionEjemplo()));
        QCOMPARE(p.nota(), "");
        QVERIFY(p.abrirMision(id));                          // se vuelve a abrir desde la lista
        QCOMPARE(p.nota(), "Ruta cargada: mision_ejemplo.geojson");                  // F04-L
    }

    void conUnVueloEnCursoNoSeIniciaOtro()                   // fallo 28
    {
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        const int id = b.e->misiones.crear("Otra", 1, dentroDe(1));
        QVERIFY(p.abrirMision(id));
        QVERIFY(p.cargarRuta(b.e->db.valor("SELECT ruta_id FROM misiones WHERE id = ?", {b.misionEjemplo()}).toInt()));
        QVERIFY(b.e->prevuelo.comprobar(id));
        QVERIFY(b.e->prevuelo.puedeIniciar());               // sin vuelo, sí
        b.despegar(30);
        QVERIFY(b.e->prevuelo.comprobar(id));
        QCOMPARE(b.e->prevuelo.fallidas(), 0);
        QVERIFY(!b.e->prevuelo.puedeIniciar());
        QCOMPARE(b.e->prevuelo.titulo(), "Hay un vuelo en curso");
        QCOMPARE(b.e->prevuelo.consejo(), "«Iniciar misión» no está disponible. Ya hay un vuelo en curso: "
                                          "«Misión de ejemplo». Termínelo antes de iniciar otro.");
        QVERIFY(!b.e->prevuelo.pedirInicio());
        QCOMPARE(b.e->vuelo.mision(), "Misión de ejemplo");
    }

    void nuevaInspeccionConLosDosErrores()                   // fallos 29 y 31
    {
        Banco b;
        b.inspectora();
        Inspecciones &i = b.e->inspecciones;
        QCOMPARE(i.errorNombre(0, "Línea MT tramo 3"), "Ya hay una inspección con ese nombre.");
        QCOMPARE(i.errorNombre(0, "misión de ejemplo"), "Ya hay una misión con ese nombre.");
        QCOMPARE(i.errorNombre(0, "Peñaltar"), "");
        QCOMPARE(i.errorFecha(0, "32-13-2026"), "Escriba la fecha como dd-mm-aaaa.");
        QCOMPARE(i.errorFecha(0, dentroDe(-3)), "La fecha ya ha pasado.");
        QCOMPARE(i.errorFecha(0, dentroDe(1)), "");
        // Al editar, el nombre propio y la fecha que ya tenía valen.
        const int id = i.lista()->fila(0)["id"].toInt();
        QCOMPARE(i.errorNombre(id, "Línea MT tramo 3"), "");
        QCOMPARE(i.errorFecha(id, "18-12-2026"), "");
    }

    void elUsuarioElegidoTieneElRol()                        // fallo 32
    {
        Banco b;
        b.inspectora();
        Accesos &a = b.e->accesos;
        a.empezar();
        QCOMPARE(a.rol(), "piloto");
        QCOMPARE(a.usuario(), "Javier");
        QCOMPARE(a.nombres(), QStringList{"Javier"});
        const int javier = a.usuarioId();
        a.elegirRol("inspector");
        QCOMPARE(a.nombres(), QStringList{"Elena"});         // la lista cambia con el rol
        QCOMPARE(a.usuarioId(), 0);                          // Javier no es inspector: se borra
        QCOMPARE(a.usuario(), "");
        QVERIFY(!a.elegirUsuario(javier));                   // y no se puede elegir
        const int id = b.e->inspecciones.lista()->fila(0)["id"].toInt();
        QVERIFY(!a.preparar(id, a.usuarioId(), dentroDe(2), "10:00"));
        QCOMPARE(a.error(), "Falta: usuario");
        QVERIFY(a.elegirUsuario(a.usuarios()->fila(0)["id"].toInt()));
        a.elegirRol("inspector");                            // el mismo rol: no se borra
        QCOMPARE(a.usuario(), "Elena");
        b.e->db.ejecutar("UPDATE inspecciones SET estado = 'Pendiente' WHERE id = ?", {id});
        QVERIFY2(a.preparar(id, a.usuarioId(), dentroDe(2), "10:00"), qPrintable(a.error()));
        QCOMPARE(a.resumen()["lineas"].toStringList().first(), "Inspector: Elena");   // lo elegido y el resumen
    }

    void elPieDiceLaFechaDeLaFoto()                          // fallo 35
    {
        Banco b;
        b.inspectora();
        const int id = b.e->inspecciones.lista()->fila(0)["id"].toInt();     // fecha prevista 18-12-2026
        const QDateTime hecha(QDate(2026, 12, 23), QTime(17, 52));
        QVERIFY(Hallazgos::insertar(b.e->db, id, "Apoyo", "", "Media",
                                    {{"archivo", "dron.jpg"}, {"rotulo", "Foto de ejemplo"}, {"latitud", 39.46},
                                     {"longitud", -0.345}, {"hora", Formato::aBase(hecha)}}) > 0);
        QVERIFY(b.e->hallazgos.abrir(id));
        const QVariantMap nuevo = b.e->hallazgos.lista()->fila(b.e->hallazgos.lista()->cuenta() - 1);
        QCOMPARE(nuevo["pies"].toStringList().first(), "Foto de ejemplo · 23-12-2026");
        QCOMPARE(b.e->hallazgos.lista()->fila(0)["pies"].toStringList().first(), "Foto de ejemplo · 18-12-2026");
    }

    void elMapaDeLaRevisionTieneTodosLosHallazgos()           // fallo 39
    {
        Banco b;
        b.inspectora();
        const int id = b.e->inspecciones.lista()->fila(0)["id"].toInt();
        QVERIFY(b.e->hallazgos.abrir(id));
        QCOMPARE(b.e->hallazgos.posiciones().size(), 12);
        QVERIFY(Hallazgos::insertar(b.e->db, id, "Lejos", "", "Media",
                                    {{"archivo", "x.jpg"}, {"original", "x.jpg"}, {"latitud", 39.46},
                                     {"longitud", -0.35}, {"hora", Formato::ahora()}}) > 0);
        b.e->db.avisar();
        QCOMPARE(b.e->hallazgos.posiciones().size(), 13);
        QCOMPARE(b.e->hallazgos.posiciones().last().toMap()["longitud"].toDouble(), -0.35);
    }

    // ── Mapa offline ──────────────────────────────────────

    void descargarElMapaDejaVolar()
    {
        Banco b;
        Estacion &e = *b.e;
        b.piloto();
        e.db.ejecutar("DELETE FROM mapas_offline");
        QVERIFY(e.navegacion.abrirMision(b.misionEjemplo()));
        QVERIFY(e.navegacion.comprobarPrevuelo());
        QCOMPARE(e.prevuelo.titulo(), "Falta 1 comprobación");
        QCOMPARE(e.prevuelo.consejo(), "«Iniciar misión» no está disponible hasta que descargue el mapa.");
        e.navegacion.abrirMapaOffline();
        const QVariantList tonos = {"#EAF0E4", "#E0E9D8", "#D2E0CB", "#D3E4F0", "#FAFBF8"};
        QVERIFY2(e.mapas.descargar(tonos), qPrintable(e.mapas.error() + e.mapas.estado() + e.mapas.tamano()));
        QCOMPARE(e.mapas.estado(), "descargando");
        e.mapas.cancelar();                                  // cancelar no deja nada en el disco
        QCOMPARE(e.mapas.estado(), "elegir");
        const QDir teselas(b.carpeta.path() + "/datos/teselas");
        QCOMPARE(teselas.entryList(QDir::Dirs | QDir::NoDotAndDotDot).size(), 0);
        QVERIFY(e.mapas.descargar(tonos));
        QTRY_COMPARE_WITH_TIMEOUT(e.mapas.estado(), "terminada", 20000);
        QCOMPARE(teselas.entryList(QDir::Dirs | QDir::NoDotAndDotDot).size(), 1);
        QVERIFY(e.navegacion.comprobarPrevuelo());
        QVERIFY(e.prevuelo.puedeIniciar());
    }

    // ── Dos ventanas ──────────────────────────────────────

    void laInspectoraSigueElVueloDesdeOtraVentana()
    {
        Banco b;
        Estacion &piloto = *b.e;
        b.inspectora();
        const int plantilla = piloto.db.valor("SELECT id FROM rutas WHERE plantilla = 1").toInt();
        const int inspeccion = piloto.inspecciones.crear("Peñaltar", "Tramo 3", dentroDe(0), "", plantilla);
        QVERIFY(piloto.accesos.preparar(inspeccion, piloto.accesos.usuarios()->fila(0)["id"].toInt(), dentroDe(1), "10:00"));
        QVERIFY(piloto.accesos.confirmar());
        QVERIFY(piloto.accesos.concedido().startsWith("Acceso concedido. Javier ya ve «Peñaltar»"));
        b.piloto();
        QCOMPARE(piloto.navegacion.inicio()["titulo"].toString(), "Peñaltar · Planificada");

        // Segunda ventana, con los mismos datos.
        FuenteDronDemo otroDron;
        QString error;
        auto otra = Estacion::crear(b.carpeta.path() + "/datos", b.carpeta.path() + "/salida", otroDron, true, error, 1000);
        QVERIFY2(otra, qPrintable(error));
        QVERIFY(!piloto.soloLectura());
        QVERIFY(otra->soloLectura());
        otra->sesion.elegirRol("inspector");
        otra->sesion.comprobarUsuario("elena");
        otra->sesion.entrar("inspectora-2026");
        QVERIFY(otra->navegacion.abrirInspeccion(inspeccion));
        QCOMPARE(otra->navegacion.pagina(), "inspeccion");   // todavía está pendiente
        const int mision = piloto.db.valor("SELECT id FROM misiones WHERE nombre = 'Peñaltar'").toInt();
        QVERIFY(piloto.prevuelo.comprobar(mision) && piloto.prevuelo.pedirInicio() && piloto.prevuelo.confirmarInicio());
        QCOMPARE(piloto.navegacion.pagina(), "vuelo");
        b.pasar(40);
        otra->pasarTiempo(1);
        QVERIFY(otra->navegacion.abrirInspeccion(inspeccion));
        QCOMPARE(otra->navegacion.pagina(), "seguir");
        QCOMPARE(otra->tablero.datos()["posicion"].toString(), piloto.tablero.datos()["posicion"].toString());
        QVERIFY(otra->tablero.trayectoria().size() > 10);
        QVERIFY(!otra->vuelo.pulsarHover());                 // solo mira

        // El piloto para, el dron hace una foto y la inspectora la etiqueta.
        QVERIFY(piloto.vuelo.pulsarHover());
        b.pasar(4);
        otra->pasarTiempo(1);
        QVERIFY(!otra->tablero.foto().isEmpty());
        QCOMPARE(otra->tablero.faltaFoto("", ""), "Falta: elemento, prioridad");
        QVERIFY(otra->tablero.etiquetarFoto("Aislador 14", "", "Media"));
        QVERIFY(otra->tablero.foto().isEmpty());
        QVERIFY(piloto.vuelo.volverACasa());
        QVERIFY(b.hasta([&] { return piloto.vuelo.aterrizado(); }));
        QVERIFY(piloto.vuelo.terminar());
        otra->pasarTiempo(1);
        QCOMPARE(otra->navegacion.pagina(), "inspecciones");
        QVERIFY(otra->navegacion.abrirInspeccion(inspeccion));
        QCOMPARE(otra->hallazgos.lista()->cuenta(), 1);
    }

    void guardarUnaInspeccionDesdeElFormulario()
    {
        Banco b;
        Estacion &e = *b.e;
        b.inspectora();
        QVERIFY(e.navegacion.nuevaInspeccion());
        QCOMPARE(e.inspecciones.falta("A", "Tramo 3", dentroDe(1), e.planificador.hayRuta()), "Falta: ruta");
        QVERIFY(e.planificador.cargarRuta(e.planificador.plantillas()->fila(0)["id"].toInt()));
        QVariantMap datos = {{"nombre", "Línea MT tramo 3"}, {"sector", "Tramo 3"}, {"fecha", dentroDe(1)}, {"elementos", ""}};
        const int rutas = e.db.valor("SELECT COUNT(*) FROM rutas").toInt();
        QVERIFY(!e.navegacion.guardarInspeccion(datos));
        QCOMPARE(e.navegacion.campoError(), "nombre");
        QCOMPARE(e.db.valor("SELECT COUNT(*) FROM rutas").toInt(), rutas);     // no se ha guardado nada a medias
        datos["nombre"] = "Peñaltar";
        QVERIFY(e.navegacion.guardarInspeccion(datos));
        QCOMPARE(e.navegacion.pagina(), "inspecciones");
        QVERIFY(e.navegacion.abrirInspeccion(e.navegacion.elegida()));
        QCOMPARE(e.navegacion.borrador()["nombre"].toString(), "Peñaltar");
        // «Editar ruta» y volver sin guardar la deja como estaba.
        e.navegacion.editarRuta(datos);
        QVERIFY(e.planificador.borrarWaypoint(1));
        e.navegacion.rutaEditada(false);
        QCOMPARE(e.planificador.waypoints()->cuenta(), 12);
    }

    // ── Registro ──────────────────────────────────────────

    void registroFiltrosYExportar()
    {
        Banco b;
        b.piloto();
        Registro &r = b.e->registro;
        const int todos = r.lista()->cuenta();
        QVERIFY(todos >= 2);
        r.elegir("tipo", "Sesión");
        const int sesion = r.lista()->cuenta();
        QVERIFY(sesion >= 1 && sesion < todos);
        r.elegir("fecha", dentroDe(1));
        QCOMPARE(r.lista()->cuenta(), 0);
        QVERIFY(r.vacio()["vacia"].toBool());
        r.quitarFiltros();
        r.elegir("fecha", r.fechas().last());                // «Últimos 7 días»
        QCOMPARE(r.lista()->cuenta(), todos);
        r.elegir("severidad", "Alta");
        QCOMPARE(r.lista()->cuenta(), 0);
        r.quitarFiltros();
        r.anotar("Sistema", "Información", "Con \"comillas\"; y punto y coma");
        r.anotar("Sistema", "Información", "=1+1");
        const QString ruta = r.exportar();
        QVERIFY(QFile::exists(ruta));
        QFile f(ruta);
        QVERIFY(f.open(QIODevice::ReadOnly));
        const QString csv = QString::fromUtf8(f.readAll());
        QVERIFY(csv.contains("Hora;Tipo;Severidad"));
        QVERIFY(csv.contains("\"Con \"\"comillas\"\"; y punto y coma\""));
        QVERIFY(csv.contains("\"'=1+1\""));
        QVERIFY(r.exportar() != ruta);                       // no pisa el anterior
        // El registro no se puede cambiar ni borrar.
        QTest::ignoreMessage(QtWarningMsg, QRegularExpression("no se puede modificar"));
        QVERIFY(!b.e->db.ejecutar("UPDATE eventos SET accion = 'otra'"));
        QTest::ignoreMessage(QtWarningMsg, QRegularExpression("no se puede borrar"));
        QVERIFY(!b.e->db.ejecutar("DELETE FROM eventos"));
        // Con un vuelo, los eventos llevan misión y posición, y se puede filtrar por ella.
        b.despegar(5);
        r.elegir("mision", "Misión de ejemplo");
        QVERIFY(r.lista()->cuenta() > 0);
        QVERIFY(r.lista()->fila(0)["posicion"].toString() != "—");
    }

    void cerrarYAbrirSinPerderNada()
    {
        Banco b;
        b.piloto();
        QVERIFY(b.e->misiones.crear("Persistente", 1, dentroDe(1)) > 0);
        b.despegar(20);
        QVERIFY(b.e->simulacion.pulsar("viento"));
        b.pasar(2);
        const int eventos = b.e->db.valor("SELECT COUNT(*) FROM eventos").toInt();
        const int muestras = b.e->db.valor("SELECT COUNT(*) FROM telemetria").toInt();
        b.abrir();                                           // el programa se cierra en pleno vuelo
        b.piloto();
        QCOMPARE(b.e->db.valor("PRAGMA user_version").toInt(), BaseDatos::VERSION);
        QCOMPARE(b.e->db.valor("PRAGMA integrity_check").toString(), "ok");
        QVERIFY(b.e->db.valor("SELECT COUNT(*) FROM eventos").toInt() >= eventos);
        QCOMPARE(b.e->db.valor("SELECT COUNT(*) FROM telemetria").toInt(), muestras);
        QCOMPARE(b.e->db.valor("SELECT COUNT(*) FROM usuarios").toInt(), 2);   // los ejemplos no se repiten
        QCOMPARE(b.e->misiones.lista()->cuenta(), 2);
        QCOMPARE(b.e->historicos.vuelos()->fila(0)["estado"].toString(), "Interrumpido");
        QCOMPARE(b.e->db.valor("SELECT COUNT(*) FROM alarmas WHERE resuelta_en IS NULL").toInt(), 0);
        QVERIFY(b.eventos("El programa se cerró durante el vuelo") == 1);
    }

    // ── GeoJSON ───────────────────────────────────────────

    void geojsonExportarEImportar()
    {
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        QVERIFY(p.abrirMision(b.e->misiones.crear("Del archivo", 1, dentroDe(1))));
        QVERIFY2(p.importar(QUrl::fromLocalFile(EJEMPLOS "/mision_ejemplo.geojson")), qPrintable(p.error()));
        QCOMPARE(p.falta(), "");
        QCOMPARE(p.tramosFuera(), "");
        QCOMPARE(p.nombre(), "Del archivo");
        QVERIFY(QFile::exists(p.imagenMapa()["archivo"].toUrl().toLocalFile()));
        QCOMPARE(p.mapaOffline(), "imagen de la misión");
        const DatosRuta antes = Rutas::leer(b.e->db, p.rutaId());

        const QUrl copia = QUrl::fromLocalFile(b.carpeta.path() + "/copia.geojson");
        QVERIFY(p.exportar(copia));
        QVERIFY(p.abrirMision(b.e->misiones.crear("De la copia", 1, dentroDe(1))));
        QVERIFY2(p.importar(copia), qPrintable(p.error()));
        const DatosRuta despues = Rutas::leer(b.e->db, p.rutaId());
        QCOMPARE(Geo::aLista(despues.waypoints), Geo::aLista(antes.waypoints));   // posición y altitud exactas
        QCOMPARE(Geo::aLista(despues.geovalla), Geo::aLista(antes.geovalla));
        QCOMPARE(despues.emergencias.size(), antes.emergencias.size());
        for (int i = 0; i < antes.emergencias.size(); ++i) {
            QCOMPARE(despues.emergencias[i].nombre, antes.emergencias[i].nombre);
            QCOMPARE(Geo::distancia(despues.emergencias[i].punto, antes.emergencias[i].punto), 0.0);
        }
        QCOMPARE(despues.mapa.norte, antes.mapa.norte);
        QCOMPARE(despues.mapa.oeste, antes.mapa.oeste);
    }

    void geojsonSinAltitudNiGeovalla()
    {
        // Se carga igual, y «Preparar misión» dice qué falta.
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        QVERIFY(p.nuevaRuta());
        QVERIFY(p.importar(QUrl::fromLocalFile(b.escribir("ruta.geojson",
            json("{'type':'Feature','geometry':{'type':'LineString','coordinates':[[-0.345,39.46],[-0.344,39.46]]}}")))));
        QCOMPARE(p.falta(), "Falta: altitud, geovalla, punto de emergencia");
        QVERIFY(p.cambiarAltitud(1, "50") && p.cambiarAltitud(2, "50"));
        QCOMPARE(p.falta(), "Falta: geovalla, punto de emergencia");
    }

    void misionNuevaConRutaYConImagen()
    {
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        QVERIFY(p.nuevaRuta());
        QVERIFY(!p.importar(QUrl::fromLocalFile(b.escribir("mala.geojson", "no"))));
        QCOMPARE(p.origen(), "archivo");                     // se queda en «Cargar archivo», sin ruta (F03-NFX)
        QCOMPARE(p.crearMision("Con archivo", 1, dentroDe(1)), 0);
        QCOMPARE(p.error(), "Falta: ruta");
        QVERIFY(p.importar(QUrl::fromLocalFile(EJEMPLOS "/mision_ejemplo.geojson")));
        QCOMPARE(b.e->misiones.lista()->cuenta(), 1);        // vista previa: todavía no se ha guardado
        QCOMPARE(p.crearMision("Misión de ejemplo", 1, dentroDe(1)), 0);
        QCOMPARE(p.error(), "Ya hay una misión con ese nombre.");
        QCOMPARE(p.campoError(), "nombre");
        QVERIFY(!p.ponerImagen(QUrl::fromLocalFile(b.escribir("mapa.png", "no"))));
        QCOMPARE(p.error(), "Ese archivo no es una imagen. Elija un JPG o un PNG.");
        QVERIFY(p.ponerImagen(QUrl::fromLocalFile(b.foto("mapa.jpg"))));
        const int id = p.crearMision("Con archivo", 1, dentroDe(1));
        QVERIFY(id > 0);
        QCOMPARE(p.misionId(), id);
        QCOMPARE(b.e->misiones.lista()->cuenta(), 2);
        QCOMPARE(p.waypoints()->cuenta(), 6);
        // La imagen va ajustada al rectángulo de la geovalla.
        double norte = -90;
        for (const QVariant &v : p.geovalla())
            norte = qMax(norte, v.toMap()["latitud"].toDouble());
        QCOMPARE(p.imagenMapa()["norte"].toDouble(), norte);
        QVERIFY(b.e->prevuelo.comprobar(id));
        QCOMPARE(b.e->prevuelo.fallidas(), 0);
        QCOMPARE(b.eventos("Comprobación prevuelo"), 1);

        // «Reutilizar ruta» del histórico y «Usar plantilla» son la misma orden.
        QVERIFY(p.nuevaRuta());
        QVERIFY(p.cargarRuta(b.e->historicos.vuelos()->fila(0)["rutaId"].toInt()));
        QVERIFY(p.crearMision("Reutilizada", 1, dentroDe(1)) > 0);
        QCOMPARE(p.waypoints()->cuenta(), 12);
    }

    void geojsonNoValido_data()
    {
        QTest::addColumn<QByteArray>("texto");
        QTest::addColumn<QString>("motivo");
        auto coleccion = [](const QByteArray &elementos) {
            return json("{'type':'FeatureCollection','features':[") + elementos + "]}";
        };
        auto elemento = [](const QByteArray &tipo, const QByteArray &coordenadas) {
            return json("{'type':'Feature','properties':{},'geometry':{'type':'") + tipo + json("','coordinates':") + coordenadas + "}}";
        };
        const QByteArray ruta = elemento("LineString", "[[-0.34,39.46,60],[-0.35,39.46,60]]");
        const QByteArray zona = elemento("Polygon", "[[[0,0],[1,0],[1,1],[0,0]]]");
        const QString noEs = "mala.geojson: el archivo no es GeoJSON. Elija otro.";
        const QString repetida = "mala.geojson: el archivo tiene más de una ruta o geovalla. Deje solo una.";
        const QString imposibles = "mala.geojson: el archivo tiene coordenadas que no existen. Revíselo.";
        QTest::newRow("roto") << QByteArray("{\"type\": ") << noEs;
        QTest::newRow("otro JSON") << QByteArray("{\"a\":1}") << noEs;
        QTest::newRow("sin ruta") << coleccion(zona)
                                  << "mala.geojson: el archivo no tiene ninguna ruta. Elija otro o dibújela en el mapa.";
        QTest::newRow("dos rutas") << coleccion(ruta + "," + ruta) << repetida;
        QTest::newRow("dos geovallas") << coleccion(ruta + "," + zona + "," + zona) << repetida;
        QTest::newRow("coordenadas al revés") << coleccion(elemento("LineString", "[[-0.34,39.46],[39.46,-100.3]]")) << imposibles;
        QTest::newRow("coordenadas con texto") << coleccion(elemento("LineString", "[[\"a\",\"b\"],[1,1]]")) << imposibles;
        QTest::newRow("elemento desconocido") << coleccion(elemento("MultiPolygon", "[]"))
                                              << "mala.geojson: el archivo tiene un elemento que no se puede usar: «MultiPolygon». Quítelo.";
        QTest::newRow("imagen de otra carpeta")
            << (json("{'type':'FeatureCollection','mapa':{'imagen':'../secreto.png'},'features':[")) + ruta + "]}"
            << "mala.geojson: la imagen del mapa no es un JPG o un PNG de la misma carpeta que el archivo.";
    }
    void geojsonNoValido()
    {
        QFETCH(QByteArray, texto);
        QFETCH(QString, motivo);
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        QVERIFY(p.abrirMision(b.misionEjemplo()));
        const int waypoints = p.waypoints()->cuenta();
        QVERIFY(!p.importar(QUrl::fromLocalFile(b.escribir("mala.geojson", texto))));
        QCOMPARE(p.error(), motivo);
        QCOMPARE(p.waypoints()->cuenta(), waypoints);        // la misión que había no se toca
    }

    // ── Hallazgos, fotos e informe ────────────────────────

    void hallazgosFiltrarElegirYCambiar()
    {
        Banco b;
        b.inspectora();
        Hallazgos &h = b.e->hallazgos;
        QVERIFY(h.abrir(b.e->inspecciones.lista()->fila(0)["id"].toInt()));
        QCOMPARE(h.totales()["Alta"].toInt(), 4);
        QCOMPARE(h.totales()["Media"].toInt(), 5);
        QCOMPARE(h.totales()["Baja"].toInt(), 3);
        h.filtrar("Alta");
        int entran = 0;
        for (const auto &f : h.lista()->filas())
            entran += f["entra"].toBool();
        QCOMPARE(entran, 4);
        QCOMPARE(h.lista()->cuenta(), 12);                   // los demás siguen en el mapa
        for (int i = 0; i < 12; ++i) {                       // D9: se pueden abrir los 12
            QVERIFY(h.elegir(h.lista()->fila(i)["id"].toInt()));
            QCOMPARE(h.elegido()["numero"].toInt(), i + 1);
        }
        const int id = h.lista()->fila(3)["id"].toInt();
        QVERIFY(h.elegir(id));
        QCOMPARE(h.elegido()["elemento"].toString(), "Bloque 4 · junta 4-5");
        QVERIFY(h.guardarComentario(id, "Revisar en un mes"));
        QVERIFY(h.cambiarPrioridad(id, "Baja"));
        QVERIFY(!h.cambiarPrioridad(id, "Urgente"));
        QCOMPARE(h.elegido()["comentario"].toString(), "Revisar en un mes");
        QCOMPARE(h.totales()["Alta"].toInt(), 3);
        QVERIFY(!h.elegir(9999));
    }

    void fotosNoValidas()
    {
        Banco b;
        b.inspectora();
        Hallazgos &h = b.e->hallazgos;
        QVERIFY(h.abrir(b.e->inspecciones.lista()->fila(0)["id"].toInt()));
        const int id = h.lista()->fila(0)["id"].toInt();
        const int fotos = b.e->db.valor("SELECT COUNT(*) FROM fotos").toInt();
        const QDir carpeta(b.carpeta.path() + "/datos/fotos");
        const int archivos = carpeta.entryList(QDir::Files).size();
        const QString texto = b.escribir("texto.jpg", "esto no es una foto");
        QByteArray cortada;
        {
            QFile f(b.foto("buena.png", "PNG"));
            QVERIFY(f.open(QIODevice::ReadOnly));
            cortada = f.read(60);
        }
        const QString rota = b.escribir("rota.png", cortada);
        const QString bmp = b.foto("otra.bmp", "BMP");
        for (const QString &mala : {texto, rota, bmp}) {
            QVERIFY(!h.importarFoto(id, QUrl::fromLocalFile(mala)));
            QCOMPARE(h.error(), "Ese archivo no es una foto. Elija un JPG o un PNG.");
        }
        QVERIFY(!h.importarFoto(id, QUrl::fromLocalFile(b.carpeta.path() + "/no_existe.jpg")));
        QVERIFY(!h.importarFoto(id, QUrl::fromLocalFile(b.carpeta.path())));
        QCOMPARE(b.e->db.valor("SELECT COUNT(*) FROM fotos").toInt(), fotos);
        QCOMPARE(carpeta.entryList(QDir::Files).size(), archivos);
    }

    void fotoImportadaYHallazgoNuevo()
    {
        Banco b;
        b.inspectora();
        Hallazgos &h = b.e->hallazgos;
        QVERIFY(h.abrir(b.e->inspecciones.lista()->fila(0)["id"].toInt()));
        const QString original = b.foto("foto.jpg");
        const int id = h.lista()->fila(0)["id"].toInt();
        QVERIFY(h.importarFoto(id, QUrl::fromLocalFile(original)));
        h.elegir(id);
        const QString copia = h.elegido()["foto"].toUrl().toLocalFile();
        QVERIFY(QFile::remove(original));                    // se borra la original
        QVERIFY(!QImage(copia).isNull());                    // la copia sigue

        QCOMPARE(h.faltaNuevo("", ""), "Falta: foto, elemento, prioridad");
        QVERIFY(h.elegirFotoNueva(QUrl::fromLocalFile(b.foto("sin_gps.png", "PNG"))));
        QCOMPARE(h.error(), "Esta foto no tiene posición. Pulse en el mapa para ponerla.");
        QVERIFY(!h.guardarNuevo("Apoyo 13", "", "Alta"));
        QVERIFY(h.ponerPosicionNueva(39.465, -0.34));
        QVERIFY(h.guardarNuevo("Apoyo 13", "", "Alta"));
        QCOMPARE(h.lista()->cuenta(), 13);
        QCOMPARE(h.elegido()["numero"].toInt(), 13);
        QVERIFY(h.elegirFotoNueva(QUrl::fromLocalFile(b.foto("otra.jpg"))));
        const QString suelta = h.nuevo()["foto"].toUrl().toLocalFile();
        h.cancelarNuevo();
        QVERIFY(!QFile::exists(suelta));                     // cancelar no deja archivos sueltos
    }

    void posicionDeLaCamara()
    {
        // JPG con los datos EXIF mínimos: 39° 27' 36" N, 0° 20' 42" O.
        auto n = [](quint32 v, int bytes) {
            QByteArray r;
            for (int i = 0; i < bytes; ++i)
                r.append(char(v >> (8 * i)));
            return r;
        };
        auto entrada = [&](int etiqueta, int tipo, int cantidad, const QByteArray &valor) {
            return n(etiqueta, 2) + n(tipo, 2) + n(cantidad, 4) + valor.leftJustified(4, '\0');
        };
        auto grados = [&](int g, int m, int s) { return n(g, 4) + n(1, 4) + n(m, 4) + n(1, 4) + n(s, 4) + n(1, 4); };
        QByteArray tiff = QByteArray("II*\0", 4) + n(8, 4);
        tiff += n(1, 2) + entrada(0x8825, 4, 1, n(26, 4)) + n(0, 4);            // tabla principal, en 8
        tiff += n(4, 2) + entrada(1, 2, 2, "N") + entrada(2, 5, 3, n(80, 4))    // tabla del GPS, en 26
                + entrada(3, 2, 2, "W") + entrada(4, 5, 3, n(104, 4)) + n(0, 4);
        tiff += grados(39, 27, 36) + grados(0, 20, 42);                         // en 80 y en 104
        const QByteArray cuerpo = QByteArray("Exif\0\0", 6) + tiff;
        const int largo = cuerpo.size() + 2;

        Banco b;
        QFile f(b.foto("base.jpg"));
        QVERIFY(f.open(QIODevice::ReadOnly));
        QByteArray jpg = f.readAll();
        jpg.insert(2, QByteArray("\xFF\xE1", 2) + char(largo >> 8) + char(largo & 0xFF) + cuerpo);
        const QString ruta = b.escribir("con_gps.jpg", jpg);
        const Imagenes::DatosCamara d = Imagenes::leerCamara(ruta);
        QVERIFY(d.hayPosicion);
        QCOMPARE(d.latitud, 39.46);
        QCOMPARE(d.longitud, -0.345);
        // Un EXIF cortado en cualquier punto no puede hacer fallar el programa.
        for (int corte = 2; corte < 180; corte += 3)
            Imagenes::leerCamara(b.escribir("cortada.jpg", jpg.left(corte)));

        b.inspectora();
        QVERIFY(b.e->hallazgos.abrir(b.e->inspecciones.lista()->fila(0)["id"].toInt()));
        QVERIFY(b.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(ruta)));
        QVERIFY(b.e->hallazgos.guardarNuevo("Con GPS", "", "Media"));
    }

    void fotoDeLaRevisionAnterior()
    {
        Banco b;
        b.inspectora();
        const int vieja = b.e->inspecciones.lista()->fila(0)["id"].toInt();
        QVERIFY(b.e->hallazgos.abrir(vieja));
        const QVariantMap bloque4 = b.e->hallazgos.lista()->fila(3);
        QVERIFY(b.e->hallazgos.importarFoto(bloque4["id"].toInt(), QUrl::fromLocalFile(b.foto("antes.jpg"))));
        const int nueva = b.e->inspecciones.crear("Segunda", "Tramo 3", dentroDe(30), "",
                                                  b.e->db.valor("SELECT id FROM rutas WHERE plantilla = 1").toInt());
        b.e->db.ejecutar("UPDATE inspecciones SET estado = 'Completada' WHERE id = ?", {nueva});
        QVERIFY(b.e->hallazgos.abrir(nueva));
        QVERIFY(b.e->hallazgos.elegirFotoNueva(QUrl::fromLocalFile(b.foto("ahora.jpg"))));
        const Punto cerca = Geo::desplazar({bloque4["latitud"].toDouble(), bloque4["longitud"].toDouble()}, 4, 0);
        QVERIFY(b.e->hallazgos.ponerPosicionNueva(cerca.lat, cerca.lon));
        QVERIFY(b.e->hallazgos.guardarNuevo("Bloque 4", "", "Alta"));
        QVERIFY(!b.e->hallazgos.elegido()["fotoAnterior"].toUrl().isEmpty());
        QCOMPARE(b.e->hallazgos.elegido()["pieAnterior"].toString(), "Revisión anterior · 18-12-2026");
    }

    void informeOrdenFirmaYExportar()
    {
        Banco b;
        b.inspectora();
        Informes &i = b.e->informes;
        const int id = b.e->inspecciones.lista()->fila(0)["id"].toInt();
        QVERIFY(b.e->hallazgos.abrir(id));
        const int primero = b.e->hallazgos.lista()->fila(0)["id"].toInt();
        QVERIFY(b.e->hallazgos.importarFoto(primero, QUrl::fromLocalFile(b.foto("foto.jpg"))));
        for (int k = 0; k < 4; ++k)
            QVERIFY(b.e->hallazgos.importarFoto(primero, QUrl::fromLocalFile(b.foto(QString("otra%1.png").arg(k), "PNG"))));
        QCOMPARE(b.e->hallazgos.lista()->fila(0)["fotos"].toList().size(), 6);          // con la de ejemplo
        QVERIFY(b.e->hallazgos.guardarComentario(primero, "Comentario con acentos: revisión"));
        QVERIFY(i.preparar(id));
        QVERIFY(!i.subir(primero));                          // ya es el primero
        QVERIFY(i.bajar(primero));
        QCOMPARE(i.hallazgos()->fila(1)["id"].toInt(), primero);
        QVERIFY(!i.exportar());
        QCOMPARE(i.error(), "Firme el informe para exportarlo");
        QVERIFY(!i.firmar({}));
        QVERIFY(i.firmar(TRAZO));
        QVERIFY(i.subir(primero));
        QVERIFY(!i.puedeExportar());                         // al cambiar el contenido, la firma se quita
        QVERIFY(i.firmar(TRAZO));
        QVERIFY(!i.elegirCarpeta(QUrl::fromLocalFile("/no/existe")));
        QCOMPARE(i.error(), "No se puede guardar en esa carpeta. Elija otra.");
        QCOMPARE(b.e->historicos.revisiones()->fila(0)["informe"].toString(), "Sin informe");
        QVERIFY2(i.exportar(), qPrintable(i.error()));

        QFile pdf(i.pdf());
        QVERIFY(pdf.open(QIODevice::ReadOnly));
        const QByteArray contenido = pdf.readAll();
        QVERIFY(contenido.startsWith("%PDF-"));
        QVERIFY(contenido.contains("/Subtype /Image"));      // lleva la foto
        QFile json(i.json());
        QVERIFY(json.open(QIODevice::ReadOnly));
        QJsonParseError fallo;
        const QJsonObject o = QJsonDocument::fromJson(json.readAll(), &fallo).object();
        QCOMPARE(fallo.error, QJsonParseError::NoError);
        QCOMPARE(o["hallazgos"].toArray().size(), 12);
        QCOMPARE(o["firmadoPor"].toString(), "Elena");
        QVERIFY(b.e->historicos.revisiones()->fila(0)["tieneInforme"].toBool());   // el histórico se actualiza solo
        QCOMPARE(b.eventos("Informe exportado"), 1);
        const QString anterior = i.pdf();
        QVERIFY(i.exportar());
        QVERIFY(i.pdf() != anterior);                        // no pisa el informe anterior
    }
};

int main(int argc, char *argv[])
{
    qputenv("QT_QPA_PLATFORM", "offscreen");                 // sin ventanas
    QGuiApplication app(argc, argv);
    PruebasLogica pruebas;
    return QTest::qExec(&pruebas, argc, argv);
}

#include "tst_logica.moc"
