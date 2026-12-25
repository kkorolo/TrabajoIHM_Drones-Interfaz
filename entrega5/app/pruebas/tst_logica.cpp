// Pruebas de la lógica. Cada prueba usa una carpeta y una base nuevas, que se borran al terminar.
// El tiempo se adelanta a mano: un vuelo de varios minutos se prueba en un momento.
#include "Aviso.h"
#include "Bateria.h"
#include "Estacion.h"
#include "MapaVista.h"
#include "Rotulos.h"
#include "Formato.h"
#include "FuenteDronDemo.h"
#include "Imagenes.h"
#include "Sonido.h"

#include <QDesktopServices>
#include <QImage>
#include <QPainter>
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

// Fuente que obedece en el acto y cuenta los aterrizajes. Los fallos los pone la prueba en «t», en cualquier estado.
class FuenteObediente : public FuenteFija
{
public:
    int aterrizajes = 0;
    void hover() override { t.estado = EstadoDron::Hover; }
    void pasarAManual() override { t.estado = EstadoDron::EnVuelo; }
    void volverACasa() override { t.estado = EstadoDron::Regreso; }
    void irYAterrizar(const Punto &) override { t.estado = EstadoDron::Regreso; }
    void aterrizarAqui() override { t.estado = EstadoDron::Aterrizando; ++aterrizajes; }
    void volverARuta(const Punto &) override { t.estado = EstadoDron::VolviendoRuta; }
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

// Hace de visor de PDF: apunta lo que se abre y no abre nada de verdad.
class Visor : public QObject
{
    Q_OBJECT
public:
    QList<QUrl> abiertos;
public slots:
    void abrir(const QUrl &url) { abiertos << url; }
};

// ALM-01 con la lista de destinos abierta. Los puntos están al este del dron, cada 40 m: el último es el más cercano.
struct Destinos
{
    QTemporaryDir carpeta;
    FuenteObediente fuente;
    std::unique_ptr<Estacion> e;
    double porMinuto = 0, porMetro = 0;      // % de batería

    explicit Destinos(int puntos, int alcanzan)
    {
        QString error;
        e = Estacion::crear(carpeta.path(), carpeta.path(), fuente, true, error, 1000);
        e->sesion.elegirRol("piloto");
        e->sesion.comprobarUsuario("javier");
        e->sesion.entrar("piloto-2026");
        const int mision = e->misiones.lista()->fila(0)["id"].toInt();
        const int ruta = e->db.valor("SELECT ruta_id FROM misiones WHERE id = ?", {mision}).toInt();
        const Punto dron = Rutas::leer(e->db, ruta).waypoints.at(2);
        e->db.ejecutar("DELETE FROM puntos_emergencia");
        for (int i = 1; i <= puntos; ++i) {
            const Punto p = Geo::desplazar(dron, 40 * (puntos - i + 1), 0);
            e->db.ejecutar("INSERT INTO puntos_emergencia VALUES (?,?,?,?)", {ruta, QString("P%1").arg(i), p.lat, p.lon});
        }
        fuente.t = {39.46, -0.345, 0, 0, 0, 25, 22, 98, 14, EstadoDron::EnTierra, 0};
        fuente.enviar();
        if (!e->vuelo.iniciar(mision))
            qFatal("No despega");
        fuente.t.latitud = dron.lat;
        fuente.t.longitud = dron.lon;
        fuente.t.altitud = 60;
        fuente.t.viento = 30;                // mucho viento de cara: cada metro gasta batería
        pasar(0.2);
        porMinuto = e->vuelo.bateria() / 22;
        const Vuelo::Destino d = e->vuelo.destinos().last();
        porMetro = (e->vuelo.bateria() - d.llegada) / d.metros;
        bateria(alcanzan);
        pasar(1);
        abrir();
    }
    void bateria(int alcanzan) { fuente.t.autonomia = porMetro * (40 * alcanzan + 20) / porMinuto; }
    void pasar(double segundos)
    {
        for (int i = 0; i < qRound(segundos * 10); ++i) {
            fuente.enviar();
            e->pasarTiempo(0.1);
        }
    }
    // Reconoce lo que haya y llega a la lista de destinos
    void abrir()
    {
        for (int i = 0; i < 4 && e->asistente.tipo() == "reconocer"; ++i)
            e->asistente.reconocer();
        e->asistente.verOpciones();
    }
    QStringList filas() const
    {
        QStringList lista;
        for (const auto &f : e->asistente.opciones()->filas())
            lista << (f["tipo"] == "opcion" ? f["opcion"].toString() + (f["viable"].toBool() ? "" : " no")
                      : f["tipo"] == "vacio" ? QString("-") : f["titulo"].toString());
        return lista;
    }
};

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
        QCOMPARE(e.asistente.opciones()->cuenta(), 0);       // todavía no se han pedido los destinos
        e.asistente.verOpciones();
        QCOMPARE(e.asistente.opciones()->cuenta(), 4);       // P2, P1, aquí y el texto de los no disponibles
        QVERIFY(e.asistente.opciones()->fila(0)["recomendada"].toBool());
        QCOMPARE(e.asistente.elegida(), "P2");               // la primera sale ya elegida
        QCOMPARE(e.asistente.opciones()->fila(3)["titulo"].toString(), "No disponible: Casa");
        QCOMPARE(e.asistente.opciones()->fila(3)["detalle"].toString(), "La batería no alcanza");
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

    // Fallo 66: cinco huecos como mucho, con cualquier número de puntos. Lo que sirve va arriba.
    void huecosDeLosDestinos_data()
    {
        QTest::addColumn<int>("puntos");
        QTest::addColumn<int>("alcanzan");
        QTest::addColumn<QList<QStringList>>("grupos");
        const QString casa = "No disponible: Casa";
        using G = QList<QStringList>;
        QTest::newRow("1") << 1 << 1 << G{{"P1", "aqui", casa}};
        QTest::newRow("1, no alcanza") << 1 << 0 << G{{"aqui", "No disponibles: P1 y Casa"}};
        QTest::newRow("3") << 3 << 3 << G{{"P3", "P2", "P1", "aqui", casa}};
        QTest::newRow("3, uno alcanza") << 3 << 1 << G{{"P3", "aqui", "No disponibles: P1, P2 y Casa"}};
        QTest::newRow("4") << 4 << 4 << G{{"P4", "P3", "Ver otros 2 destinos", "aqui", casa},
                                          {"P2", "P1", "Ver los primeros destinos", "aqui", casa}};
        QTest::newRow("5") << 5 << 5 << G{{"P5", "P4", "Ver otros 3 destinos", "aqui", casa},
                                          {"P3", "P2", "Ver otro destino", "aqui", casa},
                                          {"P1", "-", "Ver los primeros destinos", "aqui", casa}};
        QTest::newRow("5, ninguno") << 5 << 0 << G{{"aqui", "No disponibles: P1, P2, P3, P4 y 2 más"}};
        QTest::newRow("6, tres") << 6 << 3 << G{{"P6", "P5", "P4", "aqui", "No disponibles: P1, P2, P3 y Casa"}};
        QTest::newRow("9") << 9 << 9 << G{{"P9", "P8", "Ver otros 7 destinos", "aqui", casa},
                                          {"P7", "P6", "Ver otros 5 destinos", "aqui", casa},
                                          {"P5", "P4", "Ver otros 3 destinos", "aqui", casa},
                                          {"P3", "P2", "Ver otro destino", "aqui", casa},
                                          {"P1", "-", "Ver los primeros destinos", "aqui", casa}};
        QTest::newRow("9, dos") << 9 << 2 << G{{"P9", "P8", "aqui", "No disponibles: P1, P2, P3, P4 y 4 más"}};
    }
    void huecosDeLosDestinos()
    {
        QFETCH(int, puntos);
        QFETCH(int, alcanzan);
        QFETCH(QList<QStringList>, grupos);
        Destinos d(puntos, alcanzan);
        Asistente &a = d.e->asistente;
        QCOMPARE(a.tipo(), "opciones");
        for (int i = 0; i < grupos.size(); ++i) {
            QCOMPARE(d.filas(), grupos[i]);
            // Al abrir sale elegida la primera. Al cambiar de grupo no queda ninguna.
            QCOMPARE(a.elegida(), i == 0 ? grupos[0].first() : QString());
            QCOMPARE(a.puedeConfirmar(), i == 0);
            QCOMPARE(a.boton(), i == 0 ? "Confirmar destino" : "Confirmar destino\n(elija uno)");
            if (grupos.size() > 1)
                QVERIFY(a.elegir("mas"));
        }
        QCOMPARE(d.filas(), grupos[0]);                      // del último se vuelve al primero
        QVERIFY(!a.elegir("casa"));
        QVERIFY(!a.elegir(""));                              // ni el texto ni un hueco vacío se eligen
        const auto aqui = a.opciones()->fila(grupos[0].indexOf("aqui"));
        QCOMPARE(aqui["detalle"].toString(), alcanzan > 0 ? "En la vertical del dron" : "Única opción · en la vertical del dron");
        QCOMPARE(aqui["fuerte"].toBool(), alcanzan == 0);
        if (alcanzan > 0) {
            const auto primera = a.opciones()->fila(0);
            QVERIFY(primera["detalle"].toString().startsWith("RECOMENDADO · a "));
            QVERIFY(!a.opciones()->fila(1)["detalle"].toString().contains("RECOMENDADO"));
        } else {
            QCOMPARE(a.elegida(), "aqui");                   // la única también pide confirmar
            QVERIFY(a.confirmarOpcion());
            QCOMPARE(a.tipo(), "confirmar");
            QCOMPARE(d.fuente.aterrizajes, 0);
        }
    }

    // ── Rótulos del mapa (fallo 65) ───────────────────────

    // Los ocho sitios, por orden: se van tapando de uno en uno y el rótulo pasa al siguiente. Con todos tapados no sale.
    void rotulosProbandoLosOchoSitios()
    {
        const QPointF centro(400, 300);
        const QSizeF tam(Rotulos::anchoDe("DRN-01"), 26);
        QVERIFY(tam.width() > 60 && tam.width() < 100);
        QVariantList obstaculos;
        for (int i = 0; i <= Rotulos::Cuantos; ++i) {
            Rotulos r;                                       // nuevo cada vez: no recuerda el sitio de antes
            r.ponerAncho(800);
            r.ponerAlto(600);
            r.ponerLista({QVariantMap{{"id", "dron"}, {"x", 400}, {"y", 300}, {"medio", 22}, {"texto", "DRN-01"}}});
            r.ponerObstaculos(obstaculos);
            r.colocar();
            if (i == Rotulos::Cuantos) {
                QVERIFY(r.sitios().isEmpty());
                break;
            }
            const QRectF sitio = Rotulos::rectangulo(Rotulos::Sitio(i), centro, 22, tam);
            const QVariantMap s = r.sitios()["dron"].toMap();
            QCOMPARE(QPointF(s["dx"].toDouble(), s["dy"].toDouble()) + centro, sitio.topLeft());
            // A 8 px del símbolo, ni encima ni más lejos
            const QRectF simbolo(centro.x() - 22, centro.y() - 22, 44, 44);
            QVERIFY(!sitio.intersects(simbolo.adjusted(-7.9, 0, 7.9, 0)) || !sitio.intersects(simbolo.adjusted(0, -7.9, 0, 7.9)));
            QVERIFY(sitio.intersects(simbolo.adjusted(-8.1, -8.1, 8.1, 8.1)));
            // Un punto dentro de ese sitio que no toque los siguientes: su esquina más lejana del símbolo
            QPointF lejos = sitio.center() + (i >= Rotulos::Debajo ? QPointF() : (sitio.center() - centro) * 0.3);
            obstaculos << QRectF(lejos - QPointF(1, 1), QSizeF(2, 2));
        }
    }

    void rotulosOrdenYBordes()
    {
        Rotulos r;
        r.ponerAncho(800);
        r.ponerAlto(532);
        auto fila = [](const QString &id, double x, double y, bool debajo) {
            return QVariantMap{{"id", id}, {"x", x}, {"y", y}, {"medio", 24}, {"texto", id + ": 22 %"}, {"debajo", debajo}};
        };
        auto zona = [&r](const QString &id, double x, double y) {
            const QVariantMap s = r.sitios()[id].toMap();
            return QRectF(x + s["dx"].toDouble(), y + s["dy"].toDouble(), s["ancho"].toDouble(), s["alto"].toDouble());
        };
        // Los de los puntos de aterrizaje empiezan por «debajo». Dos en el mismo sitio no se pisan.
        r.ponerLista({fila("P1", 300, 300, true), fila("P2", 300, 300, true)});
        r.colocar();
        QCOMPARE(zona("P1", 300, 300).top(), 332.0);
        QVERIFY(r.sitios().contains("P2") && !zona("P1", 300, 300).intersects(zona("P2", 300, 300)));
        // En una esquina solo queda un lado. Con el símbolo fuera del terreno no se enseña.
        r.ponerLista({fila("P1", 10, 526, true), fila("P2", -5, 100, true)});
        r.colocar();
        QCOMPARE(r.sitios().keys(), QStringList("P1"));
        QVERIFY(QRectF(0, 0, 800, 532).contains(zona("P1", 10, 526)));
        // Sin texto no hay rótulo
        r.ponerLista({QVariantMap{{"id", "dron"}, {"x", 100}, {"y", 100}, {"medio", 22}, {"texto", ""}}});
        r.colocar();
        QVERIFY(r.sitios().isEmpty());
    }

    // Mientras su sitio siga libre no cambia, aunque se libere otro que va antes.
    void rotuloNoSaltaDeLado()
    {
        Rotulos r;
        r.ponerAncho(800);
        r.ponerAlto(600);
        auto dron = [](double x) {
            return QVariantList{QVariantMap{{"id", "dron"}, {"x", x}, {"y", 300}, {"medio", 22}, {"texto", "DRN-01"}}};
        };
        r.ponerLista(dron(60));                              // a la izquierda no cabe
        r.colocar();
        QVERIFY(r.sitios()["dron"].toMap()["dx"].toDouble() > 0);
        for (double x = 60; x < 600; x += 10) {              // ya cabría a la izquierda: se queda donde está
            r.ponerLista(dron(x));
            r.colocar();
            QVERIFY(r.sitios()["dron"].toMap()["dx"].toDouble() > 0);
        }
        r.ponerObstaculos({QRectF(630, 250, 200, 100)});     // le tapan su sitio: pasa al primero libre
        r.colocar();
        QVERIFY(r.sitios()["dron"].toMap()["dx"].toDouble() < 0);
        r.ponerObstaculos({QRectF(0, 0, 800, 600)});         // y si no hay ninguno, no sale
        r.colocar();
        QVERIFY(r.sitios().isEmpty());
        r.ponerObstaculos({});
        r.colocar();
        QVERIFY(r.sitios().contains("dron"));
    }

    // Al seguir al dron, el margen de la derecha es mayor: ahí van los botones.
    void elDronNoPasaPorDebajoDeLosBotones()
    {
        MapaVista mapa;
        mapa.setSize({820, 532});
        mapa.ponerClave(1);
        mapa.ponerRuta(Geo::aLista({{39.46, -0.345}, {39.47, -0.335}}));
        mapa.encuadrar();
        Punto dron{39.465, -0.34};
        for (int i = 0; i < 60; ++i) {
            dron = Geo::desplazar(dron, 40, 10);
            mapa.ponerDron(Geo::aMapa(dron));
            const QPointF q = mapa.aPantalla(dron.lat, dron.lon);
            QVERIFY2(q.x() <= 820 - 95.9 && q.y() >= 79.9, qPrintable(QString("%1, %2").arg(q.x()).arg(q.y())));
        }
        for (int i = 0; i < 90; ++i) {
            dron = Geo::desplazar(dron, -40, -10);
            mapa.ponerDron(Geo::aMapa(dron));
        }
        QVERIFY(qAbs(mapa.aPantalla(dron.lat, dron.lon).x() - 80) < 0.1);
    }

    // Fallo 66: con la lista abierta nada se mueve debajo del dedo.
    void destinoQueDejaDeAlcanzar()
    {
        Destinos d(3, 3);
        Asistente &a = d.e->asistente;
        QVERIFY(a.elegir("P1"));                             // el más lejano
        d.bateria(2);
        d.pasar(0.3);
        QCOMPARE(d.filas(), QStringList({"P3", "P2", "P1 no", "aqui", "No disponible: Casa"}));
        QCOMPARE(a.opciones()->fila(2)["titulo"].toString(), "P1 · no llega");
        QCOMPARE(a.opciones()->fila(2)["detalle"].toString(), "No disponible: la batería no alcanza");
        QCOMPARE(d.e->tablero.datos()["etiquetas"].toMap()["P1"].toString(), "P1: no llega");
        QCOMPARE(a.elegida(), "");                           // no elige otra por la persona
        QVERIFY(!a.puedeConfirmar() && !a.confirmarOpcion());
        QCOMPARE(a.boton(), "Confirmar destino\n(elija uno)");
        QVERIFY(!a.elegir("P1"));
        QVERIFY(a.elegir("P2"));

        // Se estaba confirmando y deja de alcanzar: vuelve a la lista, sin nada elegido.
        QVERIFY(a.confirmarOpcion());
        d.bateria(1);
        d.pasar(0.3);
        QCOMPARE(a.tipo(), "opciones");
        QCOMPARE(a.elegida(), "");
        QCOMPARE(d.filas(), QStringList({"P3", "P2 no", "P1 no", "aqui", "No disponible: Casa"}));

        d.bateria(0);                                        // ya ninguno: aterrizar aquí es la única
        d.pasar(0.3);
        QCOMPARE(a.opciones()->fila(3)["detalle"].toString(), "Única opción · en la vertical del dron");
        a.volver();                                          // al abrirla otra vez, el orden es el de ahora
        a.verOpciones();
        QCOMPARE(d.filas(), QStringList({"aqui", "No disponibles: P1, P2, P3 y Casa"}));
        QCOMPARE(a.elegida(), "aqui");
    }

    void destinoQueVuelveAAlcanzar()
    {
        Destinos d(3, 1);
        int rachas = 0;
        Asistente &a = d.e->asistente;
        QCOMPARE(d.filas(), QStringList({"P3", "aqui", "No disponibles: P1, P2 y Casa"}));
        QVERIFY(a.elegir("aqui"));
        d.fuente.t.viento = 0;                               // amaina: ahora llegan todos
        d.pasar(1);
        QCOMPARE(d.filas().size(), 3);                       // todavía no: puede ser una racha
        while (d.filas().size() == 3 && ++rachas < 30)
            d.pasar(0.1);
        QVERIFY(rachas >= 9 && rachas <= 13);                // a los 2 s, como al cerrar una alarma
        QCOMPARE(d.filas(), QStringList({"P3", "P2", "P1", "aqui", "No disponible: Casa"}));
        QCOMPARE(a.elegida(), "aqui");                       // la elección se conserva
        QVERIFY(!a.elegir("P2"));                            // los huecos se acaban de mover (D34)
        QVERIFY(!a.confirmarOpcion());
        d.pasar(0.6);
        QVERIFY(a.elegir("P2") && a.confirmarOpcion());
    }

    // Justo en el límite, el viento hace que alcance y no alcance a cada momento. La lista no se ordena cada vez.
    void destinoEnElLimiteNoMueveLaLista()
    {
        Destinos d(6, 6);
        Asistente &a = d.e->asistente;
        QVERIFY(a.elegir("mas") && a.elegir("P3"));
        const QStringList ids = a.opciones()->columna("opcion");
        for (int i = 0; i < 40; ++i) {
            d.bateria(i % 2 ? 6 : 5);                        // P1, el más lejano, va y viene
            d.pasar(0.2);
            QCOMPARE(a.opciones()->columna("opcion"), ids);
            QCOMPARE(a.elegida(), "P3");
        }
        QVERIFY(a.elegir("mas"));                            // en su hueco tampoco parpadea: sigue en gris
        for (int i = 0; i < 20; ++i) {
            d.bateria(i % 2 ? 5 : 6);
            d.pasar(0.2);
            QVERIFY(d.filas().contains("P1 no"));
            QCOMPARE(d.e->tablero.datos()["etiquetas"].toMap()["P1"].toString(), "P1: no llega");
        }
    }

    // Sin GPS no hay ningún destino. Al volver se ordenan enseguida.
    void destinosAlVolverElGps()
    {
        Destinos d(3, 3);
        d.fuente.t.satelites = 3;
        d.pasar(1);
        d.abrir();                                           // reconoce también «Sin posición GPS»
        d.fuente.t.satelites = 14;
        d.pasar(3);
        d.abrir();
        QCOMPARE(d.filas().mid(0, 4), QStringList({"P3", "P2", "P1", "aqui"}));
    }

    void laVueltaEnsenaElGrupoElegido()
    {
        Destinos d(6, 6);
        Asistente &a = d.e->asistente;
        QVERIFY(a.elegir("aqui") && a.elegir("mas"));
        QCOMPARE(a.elegida(), "aqui");                       // esa se sigue viendo: no se quita
        QVERIFY(a.elegir("P3") && a.confirmarOpcion());
        a.volver();
        QCOMPARE(d.filas().first(), "P4");
        QCOMPARE(a.elegida(), "P3");
        QVERIFY(a.confirmarOpcion() && a.confirmar());
        QCOMPARE(d.e->vuelo.estadoTexto().isEmpty(), false);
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
        QCOMPARE(e.asistente.codigo(), "ALM-01");            // sin reconocer: es la de la banda (D35)
        QVERIFY(e.asistente.reconocer());
        QCOMPARE(e.asistente.codigo(), "ALM-06");            // y vuelve a la que saltó antes, en su paso 2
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
        QCOMPARE(e.alarmas.lista()->fila(0)["codigo"], media["codigo"]);      // en la lista, antes que la reconocida (D51)
        QVERIFY(e.alarmas.lista()->fila(0)["puedeReconocer"].toBool());
        QCOMPARE(e.alarmas.principal()["codigo"], alta["codigo"]);            // la banda sigue con la alta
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
        QCOMPARE(marcadas(), QStringList{"noAlcanza"});      // la batería gastada sigue gastada (D45)
        QVERIFY(s.pulsar("normal"));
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

    // Dos alarmas altas: todas las parejas, en los dos órdenes y con la primera en cada paso (fallo 56).
    void dosAltasBandaYPanelIguales_data()
    {
        QTest::addColumn<QString>("primera");
        QTest::addColumn<QString>("segunda");
        QTest::addColumn<QString>("paso");
        const QStringList altas = {"ALM-01", "ALM-03", "ALM-04", "ALM-06"};
        for (const QString &a : altas) {
            for (const QString &b : altas) {
                for (const char *paso : {"reconocer", "elegir", "confirmar", "maniobra"}) {
                    if (a == b || (a == "ALM-03" && (QString(paso) == "confirmar" || QString(paso) == "maniobra")))
                        continue;                            // sin enlace no se puede mandar nada
                    if (b == "ALM-01" && QString(paso) == "maniobra")
                        continue;                            // aterrizando no se mira si alcanza la batería
                    QTest::newRow(qPrintable(a + " y " + b + ", " + paso)) << a << b << paso;
                }
            }
        }
    }
    void dosAltasBandaYPanelIguales()
    {
        QFETCH(QString, primera);
        QFETCH(QString, segunda);
        QFETCH(QString, paso);
        QTemporaryDir carpeta;
        FuenteObediente fuente;
        QString error;
        auto e = Estacion::crear(carpeta.path(), carpeta.path(), fuente, true, error, 1000);
        e->sesion.elegirRol("piloto");
        e->sesion.comprobarUsuario("javier");
        e->sesion.entrar("piloto-2026");
        fuente.t = {39.46, -0.345, 0, 0, 0, 25, 22, 98, 14, EstadoDron::EnTierra, 0};
        fuente.enviar();
        QVERIFY(e->vuelo.iniciar(e->misiones.lista()->fila(0)["id"].toInt()));
        const Punto dentro = e->vuelo.datosRuta().waypoints.at(2);
        double norte = -90;
        for (const Punto &g : e->vuelo.datosRuta().geovalla)
            norte = qMax(norte, g.lat);
        fuente.t.latitud = dentro.lat;
        fuente.t.longitud = dentro.lon;
        fuente.t.altitud = 60;
        QString distinta;                                    // si alguna vez la banda enseña una y el panel, otra
        auto pasar = [&](double segundos) {
            for (int i = 0; i < qRound(segundos * 10); ++i) {
                fuente.enviar();
                e->pasarTiempo(0.1);
                const QString banda = e->alarmas.principal()["codigo"].toString();
                if (!e->alarmas.altas().isEmpty() && e->asistente.codigo() != banda)
                    distinta = banda + " / " + e->asistente.codigo();
                if (!e->vuelo.ordenPendiente().isEmpty() && e->asistente.tipo() != "confirmar")
                    distinta = "queda una orden pendiente sin panel";
            }
        };
        auto poner = [&](const QString &codigo) {
            if (codigo == "ALM-01")
                fuente.t.autonomia = 22 * 0.12;
            else if (codigo == "ALM-04")
                fuente.t.satelites = 0;
            else if (codigo == "ALM-06")
                fuente.t.latitud = norte + 0.0005;
            // Sin enlace o sin GPS no se detecta la otra: salta cuando vuelve, y las dos están abiertas 2 s.
            fuente.t.enlace = codigo == "ALM-03" ? 0 : 98;
            if (codigo != "ALM-03" && codigo != "ALM-04")
                fuente.t.satelites = 14;
        };
        pasar(1);
        poner(primera);
        pasar(1);
        Asistente &a = e->asistente;
        QCOMPARE(a.codigo(), primera);
        if (paso != "reconocer")
            QVERIFY(a.reconocer());
        if (paso == "confirmar" || paso == "maniobra") {
            a.verOpciones();
            QVERIFY(a.elegir("aqui") && a.confirmarOpcion());
            QCOMPARE(a.tipo(), "confirmar");
            if (paso == "maniobra")
                QVERIFY(a.confirmar());
        }
        pasar(0.5);
        const int antes = fuente.aterrizajes;
        const QString tipo = a.tipo();

        poner(segunda);
        pasar(0.3);
        QCOMPARE(e->alarmas.principal()["codigo"].toString(), segunda);
        QCOMPARE(a.codigo(), segunda);                       // el panel cambia a la nueva, que se puede reconocer
        QCOMPARE(a.tipo(), "reconocer");
        QVERIFY(e->vuelo.ordenPendiente().isEmpty());
        QVERIFY(!a.confirmar());                             // la confirmación de la otra ya no vale aquí
        QCOMPARE(fuente.aterrizajes, antes);

        QVERIFY(a.reconocer());
        QVERIFY(e->alarmas.reconocida(segunda));
        if (paso == "reconocer" && e->alarmas.activa(primera)) {
            QCOMPARE(a.codigo(), primera);                   // falta reconocer la primera
            QCOMPARE(a.tipo(), "reconocer");
            QVERIFY(a.reconocer());
            QCOMPARE(e->alarmas.sonido(), "");
        } else if (a.codigo() == primera && primera != "ALM-03") {
            QCOMPARE(a.tipo(), tipo);                        // sigue en el paso en que estaba
        }
        pasar(5);
        QCOMPARE(fuente.aterrizajes, antes);                 // nada se manda solo
        QCOMPARE(distinta, "");
        QVERIFY(a.codigo().isEmpty() || e->alarmas.activa(a.codigo()) || a.enManiobra() || a.tipo() == "recuperado");
    }

    void volverALaRutaNoResuelveLaBateria()                  // al entrar, el panel de ALM-01 no dice «Pilote con la emisora»
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("geovalla"));
        QVERIFY(b.hasta([&] { return e.alarmas.fueraDeZona(); }, 60));
        QVERIFY(e.asistente.reconocer());
        b.dron.provocar(Fallo::BateriaNoAlcanza, true);
        b.pasar(1);
        QVERIFY(e.asistente.reconocer());
        QVERIFY(e.asistente.elegir("ruta") && e.asistente.confirmarOpcion() && e.asistente.confirmar());
        QVERIFY(b.hasta([&] { return !e.alarmas.activa("ALM-06"); }, 60));
        for (int i = 0; i < 20; ++i) {
            b.pasar(1);
            QCOMPARE(e.asistente.codigo(), "ALM-01");
            QCOMPARE(e.asistente.tipo(), "accion");          // sigue pidiendo elegir dónde aterrizar
            QVERIFY(e.asistente.titulo() != "Parando el dron");
        }
    }

    void sinEnlaceNingunaSituacionDesviaElRegreso()          // fallo 57
    {
        for (const QString s : {"ruta", "geovalla", "altitud"}) {
            Banco b;
            Estacion &e = *b.e;
            b.despegar(60);
            QVERIFY(e.simulacion.pulsar("enlace"));
            b.pasar(14);                                     // a los 10 s ya vuelve solo
            for (const auto &f : e.simulacion.situaciones()->filas()) {
                if (f["codigo"] == s) {
                    QVERIFY(!f["disponible"].toBool());
                    QCOMPARE(f["motivo"].toString(), "el dron no está en vuelo manual");
                }
            }
            QVERIFY(!e.simulacion.pulsar(s));
            b.dron.provocar(s == "ruta" ? Fallo::Ruta : s == "geovalla" ? Fallo::Geovalla : Fallo::Altitud, true);
            b.pasar(5);
            QVERIFY(e.simulacion.pulsar("normal"));
            QVERIFY(b.hasta([&] { return e.vuelo.aterrizado(); }));
            QVERIFY(e.vuelo.distanciaCasa() < 5);            // en casa, no donde estaba
        }
    }

    void quitarLaAltitudNoSueltaElHover()                    // el mismo caso que el fallo 40
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("altitud"));
        QVERIFY(b.hasta([&] { return e.alarmas.activa("ALM-08"); }, 60));
        QVERIFY(e.vuelo.pulsarHover());
        b.pasar(5);
        QVERIFY(e.simulacion.pulsar("normal"));
        b.pasar(10);
        QCOMPARE(e.vuelo.estado(), EstadoDron::Hover);       // nadie lo ha mandado mover
        QVERIFY(e.vuelo.pulsarHover());                      // el piloto lo saca: baja y la situación acaba
        QVERIFY(b.hasta([&] { return !e.alarmas.activa("ALM-08"); }, 120));
        QCOMPARE(e.simulacion.texto(), "Simular situación");
    }

    void elPanelNoDiceSoloSiLoMandaElPiloto()                // fallo 55
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("enlace"));
        b.pasar(3);
        QVERIFY(e.simulacion.pulsar("normal"));
        b.pasar(3);
        QCOMPARE(e.asistente.tipo(), "recuperado");
        QVERIFY(e.asistente.mandoCasa());
        b.pasar(2);
        QCOMPARE(e.asistente.tipo(), "maniobra");
        QCOMPARE(e.asistente.titulo(), "Maniobra en curso");

        // Si ha vuelto él solo, sí lo dice y sigue pidiendo elegir.
        Banco c;
        c.despegar(60);
        QVERIFY(c.e->simulacion.pulsar("enlace"));
        c.pasar(13);
        QVERIFY(c.e->simulacion.pulsar("normal"));
        c.pasar(3);
        QCOMPARE(c.e->asistente.tipo(), "recuperado");
        QCOMPARE(c.e->asistente.lineas().first().toMap()["texto"].toString(),
                 "El dron está volviendo solo a casa. Elija qué hacer.");
    }

    // ── Prueba a mano de Kyrylo ───────────────────────────

    void laBateriaNoSubeAlCambiarDeSituacion_data()          // fallo 67 (D45)
    {
        QTest::addColumn<QString>("primera");
        QTest::addColumn<QString>("segunda");
        for (const char *a : {"bateria", "noAlcanza", "doble"}) {
            for (const char *b : {"bateria", "noAlcanza", "enlace", "gps", "viento", "geovalla", "ruta", "altitud", "doble"})
                QTest::newRow(qPrintable(QString("%1 y %2").arg(a, b))) << a << b;   // también la misma dos veces
        }
    }
    void laBateriaNoSubeAlCambiarDeSituacion()
    {
        QFETCH(QString, primera);
        QFETCH(QString, segunda);
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        const double llena = e.vuelo.bateria();
        QVERIFY(e.simulacion.pulsar(primera));
        b.pasar(3);
        double anterior = e.vuelo.bateria();
        QVERIFY(anterior < llena - 30);
        // El dato y las alarmas dicen lo mismo. Sin GPS o sin enlace no se puede calcular y la alarma se queda.
        auto iguales = [&] {
            if (e.vuelo.sinEnlace() || !e.vuelo.hayGps())
                return true;
            return e.alarmas.activa("ALM-01") == (e.vuelo.margen() <= 0)
                   && e.alarmas.activa("ALM-02") == (e.vuelo.margen() > 0 && e.vuelo.bateria() < Umbrales::BATERIA_BAJA);
        };
        QVERIFY(iguales());
        auto vigilar = [&](double segundos) {
            for (int i = 0; i < segundos * 10; ++i) {
                b.pasar(0.1);
                QVERIFY2(e.vuelo.bateria() <= anterior + 1e-6, qPrintable(QString("Sube a %1").arg(e.vuelo.bateria())));
                anterior = e.vuelo.bateria();
            }
        };
        e.simulacion.pulsar(segunda);                        // las que mueven el dron pueden no estar disponibles
        vigilar(6);
        if (QTest::currentTestFailed())
            return;
        QVERIFY(iguales());
        // La misma otra vez la quita. Vuelve el GPS o el enlace, pero no la batería.
        e.simulacion.pulsar(segunda);
        vigilar(6);
        if (QTest::currentTestFailed())
            return;
        QVERIFY(iguales());
        QVERIFY(e.simulacion.texto() != "Simular situación");    // el botón dice que sigue
        // «Todo normal» la devuelve y las alarmas de batería se van.
        QVERIFY(e.simulacion.pulsar("normal"));
        b.pasar(4);
        QVERIFY(e.vuelo.bateria() > anterior + 30);
        QVERIFY(!e.alarmas.activa("ALM-01") && !e.alarmas.activa("ALM-02"));
    }

    void elRegistroNoDiceQueSeHaQuitadoLaBateria()           // fallo 67: se anota lo que pasa
    {
        Banco b;
        b.despegar(60);
        QVERIFY(b.e->simulacion.pulsar("noAlcanza"));
        b.pasar(1);
        QVERIFY(b.e->simulacion.pulsar("noAlcanza"));
        QCOMPARE(b.eventos("Fallo de la demostración quitado"), 0);
        QVERIFY(!b.e->simulacion.pulsar("bateria"));         // no puede pasar a ser solo «baja», y el menú dice por qué
        auto baja = [&b] {
            for (const auto &f : b.e->simulacion.situaciones()->filas()) {
                if (f["codigo"] == "bateria")
                    return f["motivo"].toString();
            }
            return QString("no está");
        };
        QCOMPARE(baja(), "ya no alcanza para volver");
        QCOMPARE(b.eventos("Fallo provocado en la demostración"), 1);
        QCOMPARE(b.e->simulacion.texto(), "Simulando: batería insuficiente");
        QVERIFY(b.e->simulacion.pulsar("normal"));
        b.pasar(1);
        QCOMPARE(baja(), "");                                // la batería ha vuelto a subir
        QVERIFY(b.e->simulacion.pulsar("bateria"));
        // Y si se gasta volando, sin pedir la situación, tampoco se puede.
        QVERIFY(b.hasta([&] { return b.e->vuelo.margen() <= 0; }, 1500));
        QCOMPARE(baja(), "ya no alcanza para volver");
    }

    void mandarLaOrdenReconoceLaAlarma_data()                // fallo 68 (D42)
    {
        QTest::addColumn<QString>("situacion");
        QTest::addColumn<QString>("codigo");
        QTest::addColumn<QString>("orden");
        QTest::addColumn<bool>("reconoce");
        QTest::newRow("batería baja, casa") << "bateria" << "ALM-02" << "casa" << true;
        QTest::newRow("batería baja, aterrizar") << "bateria" << "ALM-02" << "aterrizar" << true;
        QTest::newRow("batería baja, hover") << "bateria" << "ALM-02" << "hover" << false;
        QTest::newRow("viento, casa") << "viento" << "ALM-05" << "casa" << true;
        QTest::newRow("viento, aterrizar") << "viento" << "ALM-05" << "aterrizar" << false;
        QTest::newRow("fuera de la ruta, ruta") << "ruta" << "ALM-07" << "ruta" << true;
        QTest::newRow("fuera de la ruta, casa") << "ruta" << "ALM-07" << "casa" << false;
        QTest::newRow("altitud, casa") << "altitud" << "ALM-08" << "casa" << false;
    }
    void mandarLaOrdenReconoceLaAlarma()
    {
        QFETCH(QString, situacion);
        QFETCH(QString, codigo);
        QFETCH(QString, orden);
        QFETCH(bool, reconoce);
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar(situacion));
        QVERIFY(b.hasta([&] { return e.alarmas.activa(codigo); }, 60));
        QVERIFY(!e.alarmas.reconocida(codigo));
        if (orden == "aterrizar") {
            QVERIFY(e.asistente.mandoAterrizar());
            QVERIFY(!e.alarmas.reconocida(codigo));          // pedirlo no es mandarlo
            QVERIFY(e.asistente.confirmar());
        } else {
            QVERIFY(orden == "casa" ? e.asistente.mandoCasa() : orden == "ruta" ? e.vuelo.volverALaRuta() : e.vuelo.pulsarHover());
        }
        QCOMPARE(e.alarmas.reconocida(codigo), reconoce);
        QVERIFY(e.alarmas.activa(codigo));                   // reconocer no es resolver
        QCOMPARE(b.eventos("Reconocida"), reconoce ? 1 : 0);
        if (reconoce) {
            QCOMPARE(e.alarmas.sonido(), "");
            const auto f = e.db.filas("SELECT * FROM alarmas WHERE codigo = ? ORDER BY id DESC LIMIT 1", {codigo}).first();
            QCOMPARE(f["reconocida_por"].toString(), "Javier");
            QVERIFY(!f["reconocida_en"].toString().isEmpty());
            const auto ev = e.db.filas("SELECT * FROM eventos WHERE resultado = 'Reconocida'").first();
            QCOMPARE(ev["usuario"].toString(), "Javier");
            QVERIFY(!ev["hora"].toString().isEmpty());
        }
    }

    // Fallo 68: la banda nombra el botón que se puede pulsar y, cuando el dron ya está en ello, lo dice.
    void laBandaDiceQueHayQuePulsar_data()
    {
        QTest::addColumn<QString>("situacion");
        QTest::addColumn<QString>("codigo");
        QTest::addColumn<QString>("mando");      // el resaltado
        QTest::addColumn<QString>("puede");      // si el mando se puede usar
        QTest::addColumn<QString>("enEllo");     // mientras lo hace
        QTest::newRow("ruta") << "ruta" << "ALM-07" << "ruta" << "Fuera de la ruta · Pulse «Volver a la ruta»"
                              << "Fuera de la ruta · Volviendo a la ruta";
        QTest::newRow("batería") << "bateria" << "ALM-02" << "casa" << "Batería baja · Termine pronto o pulse «Volver a casa»"
                                 << "Batería baja · Volviendo a casa";
        QTest::newRow("viento") << "viento" << "ALM-05" << "casa" << "Viento fuerte · Valore «Volver a casa»"
                                << "Viento fuerte · Volviendo a casa";
        QTest::newRow("altitud") << "altitud" << "ALM-08" << "" << "Altitud máxima superada · Descienda con la emisora" << "";
    }
    void laBandaDiceQueHayQuePulsar()
    {
        QFETCH(QString, situacion);
        QFETCH(QString, codigo);
        QFETCH(QString, mando);
        QFETCH(QString, puede);
        QFETCH(QString, enEllo);
        Banco b;
        Estacion &e = *b.e;
        auto banda = [&e] { return e.alarmas.principal()["banda"].toString(); };
        auto opcional = [&e] { return e.alarmas.principal()["opcional"].toBool(); };
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar(situacion));
        QVERIFY(b.hasta([&] { return e.alarmas.activa(codigo); }, 60));
        const QString hora = " · " + e.alarmas.principal()["hora"].toString();
        QCOMPARE(banda(), puede + hora);
        QCOMPARE(opcional(), !mando.isEmpty());              // en ALM-08 no sale nunca
        for (const char *m : {"casa", "ruta"}) {
            const QVariantMap datos = e.tablero.datos()[m].toMap();
            QCOMPARE(datos["resaltado"].toBool() && datos["disponible"].toBool(), mando == m);
        }
        if (mando.isEmpty())
            return;

        // Se manda la orden y al momento la banda dice lo que hace el dron.
        QVERIFY(mando == "casa" ? e.asistente.mandoCasa() : e.vuelo.volverALaRuta());
        QCOMPARE(banda(), enEllo + hora);
        QVERIFY(e.alarmas.principal()["reconocida"].toBool() && !opcional());
        b.pasar(1);
        QCOMPARE(banda(), enEllo + hora);
        if (codigo != "ALM-02")
            return;
        QVERIFY(e.vuelo.pulsarHover());                      // parado otra vez, vuelve la petición
        b.pasar(1);
        QCOMPARE(banda(), puede + hora);
        QVERIFY(e.vuelo.aterrizarAqui());
        b.pasar(1);
        QCOMPARE(banda(), "Batería baja · Aterrizando" + hora);
        QVERIFY(b.hasta([&] { return e.vuelo.aterrizado(); }));
        b.pasar(1);
        QCOMPARE(banda(), "Batería baja" + hora);
    }

    // El mando deja de estar disponible con la alarma ya en la banda: cambia el texto y se quita «opcional».
    void laBandaNoPideLoQueNoSePuede()
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("viento"));
        QVERIFY(b.hasta([&] { return e.alarmas.activa("ALM-05"); }, 60));
        auto viento = [&e] {
            for (const auto &a : e.alarmas.lista()->filas()) {
                if (a["codigo"] == "ALM-05")
                    return a;
            }
            return QVariantMap();
        };
        QVERIFY(viento()["opcional"].toBool());
        b.dron.provocar(Fallo::Gps, true);
        b.pasar(0.3);
        QCOMPARE(viento()["banda"].toString(), "Viento fuerte · Valore aterrizar · " + viento()["hora"].toString());
        QVERIFY(!viento()["opcional"].toBool());
        QVERIFY(e.asistente.reconocer());                    // con una alta reconocida, la media se puede reconocer…
        QVERIFY(viento()["puedeReconocer"].toBool());
        QVERIFY(!viento()["opcional"].toBool());             // …pero no hay ningún mando resaltado para ella
    }

    void soloReconoceUnaOrdenDelPiloto()                     // fallo 68: ni las automáticas ni las rechazadas
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(60);
        QVERIFY(e.simulacion.pulsar("viento"));
        b.pasar(1);
        QVERIFY(e.alarmas.activa("ALM-05"));
        QVERIFY(e.simulacion.pulsar("enlace"));
        b.pasar(1);
        QVERIFY(!e.vuelo.volverACasa());                     // sin enlace no sale
        b.pasar(14);                                         // vuelve solo
        QVERIFY(!e.alarmas.reconocida("ALM-05"));

        // Una alta sin reconocer va primero, y la orden no la reconoce a ella.
        Banco c;
        c.despegar(60);
        c.dron.provocar(Fallo::BateriaBaja, true);
        c.pasar(1);
        QVERIFY(c.e->alarmas.activa("ALM-02"));
        c.dron.provocar(Fallo::Gps, true);
        c.pasar(1);
        QVERIFY(c.e->vuelo.aterrizarAqui());
        QVERIFY(!c.e->alarmas.reconocida("ALM-04"));
        QVERIFY(!c.e->alarmas.reconocida("ALM-02"));
    }

    void unaAlarmaSeAbreDesdeSuEvento()                      // fallo 70
    {
        Banco b;
        Estacion &e = *b.e;
        b.despegar(30);
        for (int vez = 0; vez < 2; ++vez) {                  // la misma alarma dos veces: cada evento abre la suya
            QVERIFY(e.simulacion.pulsar("viento"));
            QVERIFY(b.hasta([&] { return e.alarmas.activa("ALM-05"); }, 10));
            if (vez == 0)
                QVERIFY(e.alarmas.reconocer("ALM-05"));
            QTest::qWait(5);                                 // la hora se guarda con milisegundos
            QVERIFY(e.simulacion.pulsar("normal"));
            QVERIFY(b.hasta([&] { return !e.alarmas.activa("ALM-05"); }, 10));
            QTest::qWait(5);
        }
        const auto ids = e.db.filas("SELECT id FROM alarmas WHERE codigo = 'ALM-05' ORDER BY id DESC LIMIT 2");
        const int segunda = ids[0]["id"].toInt(), primera = ids[1]["id"].toInt();
        QList<int> abiertas;                                 // de la más nueva a la más vieja
        for (const auto &f : e.registro.lista()->filas()) {
            if (f["tipo"] == "Alarma")
                abiertas << f["alarmaId"].toInt();
            else
                QCOMPARE(f["alarmaId"].toInt(), 0);
        }
        QCOMPARE(abiertas, QList<int>({segunda, segunda, primera, primera, primera}));

        const QVariantMap a = e.historicos.alarma(primera);
        QCOMPARE(a["codigo"].toString(), "ALM-05");
        QCOMPARE(a["mensaje"].toString(), "Viento fuerte");
        QCOMPARE(a["accion"].toString(), "Valore «Volver a casa»");
        QVERIFY(!a["causa"].toString().isEmpty() && !a["consecuencia"].toString().isEmpty());
        QCOMPARE(a["reconocida_por"].toString(), "Javier");
        QCOMPARE(a["estado"].toString(), "Cerrada");
        QCOMPARE(a["mision"].toString(), "Misión de ejemplo");
        QCOMPARE(e.historicos.alarma(segunda)["reconocida_en"].toString(), "—");
        // Los textos de F08-D
        QCOMPARE(a["cuando"].toString(), QDate::currentDate().toString("dd-MM-yyyy") + " · " + a["hora"].toString());
        QCOMPARE(a["aparato"].toString(), "DRN-01 · Javier");
        QCOMPARE(a["reconocida"].toString(), a["reconocida_en"].toString() + " · Javier");
        QCOMPARE(e.historicos.alarma(segunda)["reconocida"].toString(), "No se reconoció");
        QVERIFY(e.registro.vacio()["conAlarmas"].toBool());
        e.registro.elegir("tipo", "Sesión");
        QVERIFY(!e.registro.vacio()["conAlarmas"].toBool());
        e.registro.quitarFiltros();
        b.dron.provocar(Fallo::Gps, true);
        QVERIFY(b.hasta([&] { return e.alarmas.activa("ALM-04"); }, 20));
        const QVariantMap g = e.historicos.alarma(e.db.valor("SELECT MAX(id) FROM alarmas").toInt());
        QCOMPARE(g["donde"].toString(), "Sin posición GPS");
        QCOMPARE(g["reconocida"].toString(), "Todavía no");
        QCOMPARE(g["resuelta"].toString(), "Todavía no. La alarma sigue activa");
        QVERIFY(e.historicos.alarma(0).isEmpty());

        // Todos los eventos de alarma tienen la suya, también tras cerrar y abrir el programa con la misma base.
        b.abrir();
        QVERIFY(b.e->historicos.alarma(primera).isEmpty());  // sin sesión no se ve
        b.piloto();
        int cuantas = 0;
        for (const auto &f : b.e->registro.lista()->filas()) {
            if (f["tipo"] == "Alarma") {
                ++cuantas;
                QCOMPARE(b.e->historicos.alarma(f["alarmaId"].toInt())["mensaje"].toString(), f["accion"].toString());
            }
        }
        QVERIFY(cuantas >= 6);
    }

    void abrirElInformeExportado()                           // fallo 71 (D44)
    {
        Banco b;
        b.inspectora();
        Visor visor;
        QDesktopServices::setUrlHandler("file", &visor, "abrir");
        Informes &i = b.e->informes;
        const int id = b.e->db.valor("SELECT id FROM inspecciones WHERE nombre = 'Línea MT tramo 3'").toInt();
        QVERIFY(!i.abrirInforme(id));
        QCOMPARE(i.error(), "Esa inspección todavía no tiene informe.");
        QCOMPARE(b.e->historicos.revisiones()->fila(0)["tieneInforme"].toBool(), false);

        QVERIFY(i.preparar(id) && i.firmar(TRAZO) && i.exportar());
        QVERIFY(i.exportar());                               // dos informes: se abre el último
        const QString pdf = i.pdf();
        QVERIFY(i.abrirInforme(id));
        QCOMPARE(i.error(), "");
        QVERIFY(i.abrirInforme(id));                         // el segundo clic de un doble clic (fallo 87, D34)
        QCOMPARE(visor.abiertos, QList<QUrl>{QUrl::fromLocalFile(pdf)});
        b.pasar(0.6);

        QVERIFY(QFile::rename(pdf, pdf + ".movido"));
        QVERIFY(!i.abrirInforme(id));
        QCOMPARE(i.problema()["titulo"].toString(), "No se encuentra el informe");
        QCOMPARE(i.problema()["texto"].toString(), "El archivo no está en " + pdf + ". Puede que se haya movido o borrado.");
        QCOMPARE(i.problema()["inspeccion"].toInt(), id);
        i.cerrarProblema();
        QVERIFY(i.problema().isEmpty());
        QVERIFY(QDir().mkdir(pdf));                          // una carpeta con ese nombre no es el informe
        QVERIFY(!i.abrirInforme(id));
        QCOMPARE(visor.abiertos.size(), 1);
        QVERIFY(QDir().rmdir(pdf) && QFile::rename(pdf + ".movido", pdf));
        QVERIFY(i.abrirInforme(id));                         // vuelve a estar: el problema se va solo
        QVERIFY(i.problema().isEmpty());

        b.piloto();
        QVERIFY(!i.abrirInforme(id));                        // solo la inspectora
        QDesktopServices::unsetUrlHandler("file");
    }

    void registrarse()                                       // fallo 72 (D46)
    {
        Banco b;
        Sesion &s = b.e->sesion;
        const QString clave = " Clave ñ secreta ";
        const int antes = b.e->db.valor("SELECT COUNT(*) FROM usuarios").toInt();
        auto cuantos = [&b] { return b.e->db.valor("SELECT COUNT(*) FROM usuarios").toInt(); };

        // Paso 1
        QVERIFY(!s.comprobarDatos("Ana", "ana") && !s.crearUsuario(clave, clave));   // cada orden, en su paso
        QVERIFY(s.empezarRegistro() && !s.empezarRegistro());
        QCOMPARE(s.paso(), "registroRol");
        QVERIFY(!s.elegirRol("jefe"));
        QVERIFY(s.elegirRol("inspector"));
        QCOMPARE(s.paso(), "registroDatos");

        // Paso 2
        QCOMPARE(s.falta("", " "), "Falta: nombre, usuario");
        QCOMPARE(s.falta("Ana", ""), "Falta: usuario");
        QCOMPARE(s.falta("Ana", "ana"), "");
        QVERIFY(!s.comprobarDatos(" ", "ana"));
        QVERIFY(!s.comprobarDatos("Ana", "ana maría"));
        QCOMPARE(s.errores(), (QVariantMap{{"usuario", "El usuario no puede llevar espacios."}}));
        for (const char *repetido : {"javier", " JAVIER ", "Elena"}) {               // en ningún rol
            QVERIFY(!s.comprobarDatos("Otro", repetido));
            QCOMPARE(s.errores(), (QVariantMap{{"usuario", "Ese usuario ya existe. Elija otro."}}));
        }
        QVERIFY(!s.comprobarDatos(" jAVIER ", "javier"));    // fallan los dos: salen los dos
        QCOMPARE(s.errores().size(), 2);
        QCOMPARE(s.errores()["nombre"].toString(), "Ya hay alguien con ese nombre. Añada un apellido.");
        s.corregir("nombre");                                // al escribir se va el suyo y queda el otro
        QCOMPARE(s.errores().keys(), QStringList{"usuario"});
        QVERIFY(s.comprobarDatos("  Íñigo   Ruiz ", " íñigo "));
        QCOMPARE(s.paso(), "registroClave");
        QVERIFY(s.errores().isEmpty());

        // Paso 3
        QCOMPARE(s.falta("", ""), "Falta: contraseña, repetir la contraseña");
        QCOMPARE(s.falta(clave, ""), "Falta: repetir la contraseña");
        QVERIFY(!s.crearUsuario("1234567", "123456"));
        QCOMPARE(s.errores()["contrasena"].toString(), "Escriba 8 caracteres como mínimo.");
        QCOMPARE(s.errores()["repetida"].toString(), "Las dos contraseñas no son iguales. Escríbalas otra vez.");
        QVERIFY(!s.crearUsuario(clave, clave.trimmed()));    // los espacios de la contraseña cuentan
        QCOMPARE(s.errores().keys(), QStringList{"repetida"});
        s.atras();                                           // conserva el nombre y el usuario
        QCOMPARE(s.paso(), "registroDatos");
        QCOMPARE(s.nombreNuevo(), "Íñigo Ruiz");
        QCOMPARE(s.usuario(), "íñigo");
        QVERIFY(s.comprobarDatos(s.nombreNuevo(), s.usuario()));
        QCOMPARE(cuantos(), antes);                          // hasta «Crear usuario» no se guarda nada
        QVERIFY(s.crearUsuario(clave, clave));

        // Queda en la contraseña de la entrada, con el rol y el usuario puestos y el aviso
        QCOMPARE(cuantos(), antes + 1);
        QCOMPARE(s.paso(), "contrasena");
        QCOMPARE(s.rol(), "inspector");
        QCOMPARE(s.usuario(), "íñigo");
        QCOMPARE(s.aviso(), "Usuario creado. Escriba la contraseña para entrar.");
        const auto u = b.e->db.filas("SELECT * FROM usuarios WHERE usuario = 'íñigo'").first();
        QCOMPARE(u["nombre"].toString(), "Íñigo Ruiz");
        QCOMPARE(u["iteraciones"].toInt(), Umbrales::ITERACIONES_PBKDF2);
        QCOMPARE(u["sal"].toByteArray().size(), 16);
        QCOMPARE(u["hash"].toByteArray().size(), 32);

        // El evento, sin la contraseña en ninguna tabla ni en los archivos de la base
        QCOMPARE(b.eventos("Usuario nuevo: íñigo, inspector"), 1);
        for (const char *archivo : {"/datos/estacion.sqlite", "/datos/estacion.sqlite-wal"}) {
            QFile f(b.carpeta.path() + archivo);
            if (f.open(QIODevice::ReadOnly))
                QVERIFY(!f.readAll().contains(clave.trimmed().toUtf8()));
        }
        s.atras();
        QCOMPARE(s.aviso(), "");                             // el aviso se va con «Atrás»
        s.atras();
        QCOMPARE(s.usuario(), "");                           // y en el paso 1 no queda nada
        QVERIFY(s.empezarRegistro() && s.elegirRol("piloto"));
        QVERIFY(!s.comprobarDatos("ÍÑIGO RUIZ", "ÍÑIGO"));   // mayúsculas con acento, que SQLite no iguala
        QCOMPARE(s.errores().size(), 2);

        // Entra con su rol, su contraseña tal cual y sus permisos. También después de reiniciar.
        b.abrir();
        Sesion &t = b.e->sesion;
        QVERIFY(t.elegirRol("piloto") && !t.comprobarUsuario("íñigo"));
        t.atras();
        QVERIFY(t.elegirRol("inspector") && t.comprobarUsuario("Íñigo"));
        QVERIFY(!t.entrar(clave.trimmed()));
        QVERIFY(t.entrar(clave));
        QCOMPARE(t.nombre(), "Íñigo Ruiz");
        QVERIFY(t.puede(Permiso::GestionarInspecciones) && !t.puede(Permiso::Pilotar));
        QVERIFY(!t.empezarRegistro());                       // con la sesión abierta, no
    }

    void alCrearElUsuarioSeCompruebaOtraVez()                // fallo 72: otra ventana, o la base no deja escribir
    {
        Banco b;
        Sesion &s = b.e->sesion;
        const QString clave = "clave-secreta";
        QVERIFY(s.empezarRegistro() && s.elegirRol("piloto") && s.comprobarDatos("Marta", "marta"));
        QVERIFY(b.e->db.ejecutar("CREATE TRIGGER sin_sitio BEFORE INSERT ON usuarios BEGIN SELECT RAISE(ABORT, 'lleno'); END"));
        QVERIFY(!s.crearUsuario(clave, clave));
        QCOMPARE(s.paso(), "registroClave");
        QCOMPARE(s.errores(), (QVariantMap{{"repetida", "No se ha podido guardar el usuario. Inténtelo otra vez."}}));
        QCOMPARE(b.eventos("Usuario nuevo: marta, piloto"), 0);
        QVERIFY(b.e->db.ejecutar("DROP TRIGGER sin_sitio"));

        QVERIFY(Sesion::darDeAlta(b.e->db, "marta", "Marta Gil", "inspector", clave, 1000));
        QVERIFY(!s.crearUsuario(clave, clave));
        QCOMPARE(s.paso(), "registroDatos");                 // el error es de ese paso y allí se arregla
        QCOMPARE(s.errores().keys(), QStringList{"usuario"});
        QCOMPARE(s.nombreNuevo(), "Marta");
        QVERIFY(s.comprobarDatos("Marta", "marta2") && s.crearUsuario(clave, clave) && s.entrar(clave));
        QVERIFY(s.puede(Permiso::Pilotar));
        QCOMPARE(s.aviso(), "");
    }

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

    // ── Fallos 73 a 82, D49 y D50 ─────────────────────────

    void dondeSaleElAvisoDeUnBoton()                         // fallo 81
    {
        QSizeF una, dos;
        QCOMPARE(Aviso::partir("Ya es el primero", Aviso::ANCHO, una), "Ya es el primero");
        QCOMPARE(una.height(), 44.0);
        const QString largo = "Salir de hover: con una alarma alta, la salida se elige en el panel";
        QCOMPARE(Aviso::partir(largo, Aviso::ANCHO, dos).count('\n'), 1);
        QCOMPARE(dos.height(), 66.0);
        QVERIFY(dos.width() <= Aviso::ANCHO);
        QSizeF linea;
        QCOMPARE(Aviso::partir(largo, Aviso::ANCHO_EN_LINEA, linea), largo);
        QCOMPARE(linea.height(), 44.0);

        // Regla general: encima y centrado, a 10 del botón. El pico llega hasta 2 px del botón.
        const QRectF boton(800, 500, 300, 64);
        Aviso::Sitio s = Aviso::colocar(boton, una, "", {}, -1, true);
        QCOMPARE(s.caja.bottom(), 490.0);
        QCOMPARE(s.caja.center().x(), 950.0);
        QCOMPARE(s.pico, "abajo");
        QCOMPARE(s.punta, QPointF(950, 498));
        // Si no cabe encima, debajo. Con la banda empieza más abajo.
        const QRectF alto(800, 200, 300, 64);
        QCOMPARE(Aviso::colocar(alto, una, "", {}, -1, false).caja.bottom(), 190.0);
        s = Aviso::colocar(alto, una, "", {}, -1, true);
        QCOMPARE(s.caja.top(), 274.0);
        QCOMPARE(s.pico, "arriba");
        QCOMPARE(s.punta.y(), 266.0);
        // Con «Falta: …» encima, los dos textos empiezan en el mismo x
        QCOMPARE(Aviso::colocar(boton, una, "", {}, 780, true).caja.left() + 16, 780.0);
        // Los mandos no pasan del borde del panel. «Cerrar sesión», a su izquierda.
        s = Aviso::colocar({968, 968, 296, 80}, linea, "mando", QRectF(32, 0, 1344, 1080), -1, true);
        QCOMPARE(s.caja.right(), 1376.0);
        QCOMPARE(s.caja.top(), 914.0);
        s = Aviso::colocar({1840, 20, 48, 48}, una, "barra", {}, -1, true);
        QCOMPARE(s.caja.right(), 1830.0);
        QCOMPARE(s.caja.top(), 22.0);
        // El panel tiene un solo sitio
        const QRectF panel(1400, 376, 488, 568);
        for (const QString &lugar : {"panel", "opcion"}) {
            s = Aviso::colocar({1424, 480, 440, 76}, una, lugar, panel, -1, true);
            QCOMPARE(s.caja.top(), 930.0);
            QCOMPARE(s.caja.center().x(), panel.center().x());
            QCOMPARE(s.pico.isEmpty(), lugar == "opcion");
        }
        // Siempre dentro de la zona permitida, tape lo que tape y esté donde esté el botón
        for (double x = 0; x <= 1870; x += 55) {
            for (double y = 90; y <= 1030; y += 47) {
                for (const QSizeF &tam : {una, dos}) {
                    const QRectF b(x, y, 50, 48);
                    s = Aviso::colocar(b, tam, "", {}, -1, true);
                    QVERIFY(QRectF(QPointF(32, 0), QPointF(1888, 1072)).contains(s.caja));
                    QVERIFY(!s.caja.intersects(b));
                    QVERIFY(s.punta.x() >= s.caja.left() + 16 && s.punta.x() <= s.caja.right() - 16);
                }
            }
        }
    }

    void cuantoDuraElAviso()                                 // fallo 81
    {
        Aviso a;
        QObject uno, otro;
        const QRectF b(800, 500, 300, 64);
        a.mostrar(&uno, "", b, "", {}, -1);
        QVERIFY(!a.visible());                               // sin motivo no hay aviso
        a.mostrar(&uno, "Ya es el primero", b, "", {}, -1);
        a.pasarTiempo(4.9);
        QVERIFY(a.visible());
        a.cambiar(&uno, "Ya es el último");                  // cambia el texto y no el tiempo
        QCOMPARE(a.texto(), "Ya es el último");
        a.pasarTiempo(0.2);
        QVERIFY(!a.visible());
        a.mostrar(&uno, "Ya es el primero", b, "", {}, -1);
        a.cambiar(&otro, "");                                // no es el suyo
        QVERIFY(a.visible());
        a.mostrar(&otro, "Ya es el último", b, "", {}, -1);  // hay uno como mucho
        QCOMPARE(a.texto(), "Ya es el último");
        a.cambiar(&otro, "");
        QVERIFY(!a.visible());
        {
            QObject seVa;
            a.mostrar(&seVa, "Ya es el primero", b, "", {}, -1);
            QVERIFY(a.visible());
        }
        QVERIFY(!a.visible());
    }

    void lasFrasesDeLosMandos()                              // fallo 81
    {
        const QList<QPair<QString, QString>> tabla = {
            {"sin vuelo", "no hay ningún vuelo en curso"}, {"sin enlace", "no hay enlace con el dron"},
            {"en tierra", "el dron está en tierra"}, {"alarma activa", "con una alarma alta, la salida se elige en el panel"},
            {"sin GPS", "el dron no tiene señal GPS"}, {"no llega", "la batería no alcanza"},
            {"por confirmar", "falta confirmarlo en el panel"}, {"en curso", "la orden ya está en curso"},
            {"ya está en la ruta", "el dron ya está en la ruta"}};
        for (const auto &f : tabla)
            QCOMPARE(Vuelo::frase("Hover", f.first), "Hover: " + f.second);
        QCOMPARE(Vuelo::frase("Hover", ""), "");
        // El aviso está vacío solo si el mando se puede usar, en todos los momentos de un vuelo
        Banco b;
        Vuelo &v = b.e->vuelo;
        const auto bien = [&v] {
            for (const QVariantMap &m : {v.mandoHover(), v.mandoCasa(), v.mandoAterrizar(), v.mandoRuta()}) {
                if (m["disponible"].toBool() != m["aviso"].toString().isEmpty())
                    return false;
            }
            return true;
        };
        QVERIFY(bien());
        QCOMPARE(v.mandoHover()["aviso"].toString(), "Hover: no hay ningún vuelo en curso");
        b.despegar(60);
        QCOMPARE(v.mandoRuta()["aviso"].toString(), "Volver a la ruta: el dron ya está en la ruta");
        for (Fallo f : {Fallo::Gps, Fallo::Enlace, Fallo::BateriaNoAlcanza}) {
            b.dron.provocar(f, true);
            for (int i = 0; i < 40; ++i) {
                b.pasar(0.5);
                QVERIFY(bien());
            }
            b.dron.provocar(f, false);
            b.pasar(3);
        }
    }

    void siempreHayMotivoSiNoSePuede()                       // fallo 81: motivo vacío quiere decir botón activo
    {
        Banco b;
        QCOMPARE(b.e->sesion.motivoNoCerrar(), "");
        b.piloto();
        QCOMPARE(b.e->prevuelo.motivoNoIniciar(), "No se puede iniciar: no hay ninguna misión preparada");
        b.despegar(30);
        QCOMPARE(b.e->sesion.motivoNoCerrar(), "No se puede cerrar la sesión: hay una misión en curso");
        QVERIFY(!b.e->sesion.cerrar());
        const auto aviso = [&b](const QString &codigo) {
            for (const auto &s : b.e->simulacion.situaciones()->filas()) {
                if (s["codigo"] == codigo)
                    return s["aviso"].toString();
            }
            return QString("no está");
        };
        QCOMPARE(aviso("viento"), "");
        QVERIFY(b.e->vuelo.pulsarHover());
        b.pasar(2);
        QCOMPARE(aviso("geovalla"), "Salida de la geovalla: el dron no está en vuelo manual");
        QCOMPARE(b.e->navegacion.motivoNoVerVuelo(), "");
        b.dron.provocar(Fallo::Gps, true);
        QVERIFY(b.hasta([&] { return !b.e->alarmas.altas().isEmpty(); }, 20));
        QCOMPARE(b.e->navegacion.motivoNoVerVuelo(), "No se puede abrir: hay una alarma de prioridad alta");
        QCOMPARE(b.e->navegacion.motivoNoReutilizar(), "No se puede reutilizar la ruta: hay una alarma de prioridad alta");
        QCOMPARE(b.e->navegacion.motivoNoExportar(), "No se puede exportar: hay una alarma de prioridad alta");
        b.e->navegacion.ir("vuelos");
        b.e->navegacion.verVuelo(1);                         // no se abre aunque llegue la orden
        QCOMPARE(b.e->navegacion.pagina(), "vuelos");
    }

    void lasSalidasDicenPorQueNo()                          // fallo 81
    {
        FuenteObediente fuente;
        QTemporaryDir carpeta;
        QString error;
        auto e = Estacion::crear(carpeta.path(), carpeta.path(), fuente, true, error, 1000);
        e->sesion.elegirRol("piloto");
        e->sesion.comprobarUsuario("javier");
        e->sesion.entrar("piloto-2026");
        const auto pasar = [&](double s) {
            for (int i = 0; i < qRound(s * 10); ++i) { fuente.enviar(); e->pasarTiempo(0.1); }
        };
        fuente.t = {39.46, -0.345, 0, 0, 0, 25, 22, 98, 14, EstadoDron::EnTierra, 0};
        fuente.enviar();
        QVERIFY(e->vuelo.iniciar(e->misiones.lista()->fila(0)["id"].toInt()));
        fuente.t.latitud = 39.60;                            // muy lejos de la zona permitida
        fuente.t.altitud = 60;
        pasar(3);
        QVERIFY(e->alarmas.activa("ALM-06"));
        while (e->asistente.tipo() == "reconocer" && e->asistente.reconocer())
            pasar(1);
        QCOMPARE(e->asistente.motivoNoConfirmar().isEmpty(), e->asistente.puedeConfirmar() || e->asistente.tipo() != "opciones");
        for (const auto &o : e->asistente.opciones()->filas()) {
            if (o["tipo"] == "opcion")
                QCOMPARE(o["viable"].toBool(), o["aviso"].toString().isEmpty());
        }
    }

    void queHacerNombraElBotonDeLaBanda()                    // D49
    {
        Banco b;
        b.despegar(60);
        const QList<QPair<Fallo, QString>> medias = {{Fallo::Viento, "ALM-05"}, {Fallo::BateriaBaja, "ALM-02"}};
        for (const auto &m : medias) {
            b.dron.provocar(m.first, true);
            QVERIFY2(b.hasta([&] { return b.e->alarmas.activa(m.second); }, 60), qPrintable(m.second));
            const QString hacer = b.e->historicos.alarma(b.e->db.valor("SELECT MAX(id) FROM alarmas").toInt())["accion"].toString();
            QVERIFY2(hacer.contains("«Volver a casa»"), qPrintable(hacer));
            const QVariantMap principal = b.e->alarmas.principal();
            QVERIFY2(principal["banda"].toString().contains(hacer), qPrintable(principal["banda"].toString()));
            b.dron.provocar(m.first, false);
            b.hasta([&] { return !b.e->alarmas.activa(m.second); }, 30);
        }
    }

    void elMapaDelPdfLlevaLaCasa()                           // fallo 76
    {
        const QVariantList ruta = {QVariantMap{{"latitud", 39.46}, {"longitud", -0.345}}, QVariantMap{{"latitud", 39.464}, {"longitud", -0.335}}};
        const QList<QVariantMap> hallazgos = {{{"numero", 1}, {"latitud", 39.463}, {"longitud", -0.342}}};
        const auto pintar = [&hallazgos](const QVariantList &volada) {
            QImage imagen(800, 420, QImage::Format_RGB32);
            imagen.fill(Qt::white);
            QPainter p(&imagen);
            Informes::dibujarMapa(p, QRectF(0, 0, 800, 420), volada, hallazgos);
            p.end();
            return imagen;
        };
        const auto negros = [](const QImage &i) {
            int n = 0;
            for (int y = 0; y < i.height(); ++y)
                for (int x = 0; x < i.width(); ++x)
                    n += qGray(i.pixel(x, y)) < 40;
            return n;
        };
        // El borde de la casa es de 40 px con línea de 3: unos 370 píxeles negros más que con la ruta sola
        const int conCasa = negros(pintar(ruta)), sinRuta = negros(pintar({}));
        QVERIFY2(conCasa > sinRuta + 300 && conCasa < sinRuta + 700, qPrintable(QString("%1 %2").arg(conCasa).arg(sinRuta)));
    }

    // Fallo 84 (D51): hasta tres puntos, todos. Con más, los tres más cercanos a la ruta y cuántos faltan.
    void soloSeDicenLosTresPuntosMasCercanos()
    {
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        QVERIFY(b.e->navegacion.abrirMision(b.misionEjemplo()));
        for (const QString &n : p.puntosEmergencia()->columna("nombre"))
            QVERIFY(p.borrarPuntoEmergencia(n));
        QCOMPARE(p.emergenciaTexto(), "Falta 1 como mínimo");
        const Punto casa = Rutas::leer(b.e->db, b.e->db.valor("SELECT ruta_id FROM misiones WHERE id = ?", {b.misionEjemplo()}).toInt()).casa();
        auto poner = [&](double metros) {                    // al sur de la casa, donde no hay ruta
            const Punto q = Geo::desplazar(casa, 0, -metros);
            QVERIFY(p.ponerPuntoEmergencia(q.lat, q.lon));
        };
        auto texto = [&p] { return p.emergenciaTexto().replace(QChar::Nbsp, ' '); };
        for (const double m : {500, 400, 300})
            poner(m);
        QCOMPARE(texto(), "P1 a 500 m · P2 a 400 m · P3 a 300 m");
        poner(200);
        QCOMPARE(texto(), "P4 a 200 m · P3 a 300 m · P2 a 400 m y 1 más");
        poner(100);
        QCOMPARE(texto(), "P5 a 100 m · P4 a 200 m · P3 a 300 m y 2 más");
    }

    // Lo mismo con los tramos fuera de la geovalla: los tres primeros y cuántos faltan (D51).
    void soloSeDicenLosTresPrimerosTramosFuera()
    {
        Banco b;
        b.piloto();
        Planificador &p = b.e->planificador;
        QVERIFY(b.e->navegacion.abrirMision(b.misionEjemplo()));
        auto texto = [&p] { return p.geovallaTexto().replace(QChar::Nbsp, ' '); };
        for (int w : {2, 5, 8})
            QVERIFY(p.moverWaypoint(w, 39.475, -0.34));
        QCOMPARE(texto(), "La ruta sale en el tramo 1–3, 4–6, 7–9");
        QVERIFY(p.moverWaypoint(11, 39.475, -0.34));
        QCOMPARE(texto(), "La ruta sale en el tramo 1–3, 4–6, 7–9 y 1 más");
        QCOMPARE(p.tramosFuera().replace(QChar::Nbsp, ' '), "1–3, 4–6, 7–9 y 1 más");      // el rótulo del mapa (fallo 92)
        QVERIFY(b.e->prevuelo.comprobar(b.misionEjemplo()));                   // F06, igual (D52)
        QCOMPARE(b.e->prevuelo.comprobaciones()->fila(0)["detalle"].toString().replace(QChar::Nbsp, ' '),
                 "La ruta sale de la zona permitida en el tramo 1–3, 4–6, 7–9 y 1 más");
        QCOMPARE(b.e->prevuelo.consejo().replace(QChar::Nbsp, ' '),
                 "«Iniciar misión» no está disponible. Mueva los waypoints 2, 5, 8 y 1 más dentro de la geovalla.");
    }

    void aLaInspectoraSoloLeFaltaLaRuta()                    // D50
    {
        Banco b;
        b.inspectora();
        QVERIFY(b.e->navegacion.nuevaInspeccion());
        QCOMPARE(b.e->planificador.falta(), "Falta: ruta");
        b.e->planificador.cargarRuta(b.e->planificador.plantillas()->fila(0)["id"].toInt());
        QCOMPARE(b.e->planificador.falta(), "");
        // Pulsar la prioridad que ya tiene no se anota (fallo 73)
        QVERIFY(b.e->hallazgos.abrir(b.e->db.valor("SELECT id FROM inspecciones").toInt()));
        const QVariantMap h = b.e->hallazgos.lista()->fila(0);
        const int eventos = b.eventos("");
        QVERIFY(b.e->hallazgos.cambiarPrioridad(h["id"].toInt(), h["prioridad"].toString()));
        QCOMPARE(b.eventos(""), eventos);
        QVERIFY(b.e->hallazgos.cambiarPrioridad(h["id"].toInt(), h["prioridad"] == "Alta" ? "Baja" : "Alta"));
        QCOMPARE(b.eventos(""), eventos + 1);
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
