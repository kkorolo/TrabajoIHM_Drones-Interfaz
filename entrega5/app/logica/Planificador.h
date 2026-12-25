// Planificador.h · «Preparar misión» (pantalla 4): waypoints, geovalla, puntos de emergencia y plantillas.
// El piloto abre su misión y cada cambio se guarda solo.
// Para una misión nueva, el piloto prepara la ruta en un borrador (nuevaRuta) y la guarda con crearMision.
// La inspectora dibuja una ruta y la guarda con «Guardar ruta». No puede iniciar la misión.
#ifndef PLANIFICADOR_H
#define PLANIFICADOR_H

#include "Bateria.h"
#include "Gestor.h"
#include "Misiones.h"
#include "Rutas.h"

#include <QUrl>

class Planificador : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(int misionId READ misionId NOTIFY cambiado)              // 0 = ruta sin misión todavía
    Q_PROPERTY(int rutaId READ rutaId NOTIFY cambiado)                  // 0 = sin guardar
    Q_PROPERTY(QString nombre READ nombre NOTIFY cambiado)
    Q_PROPERTY(ListaDatos *waypoints READ waypoints CONSTANT)
    Q_PROPERTY(ListaDatos *puntosEmergencia READ puntosEmergencia CONSTANT)
    Q_PROPERTY(ListaDatos *plantillas READ plantillas CONSTANT)
    Q_PROPERTY(QVariantMap mapa READ mapa NOTIFY cambiado)              // para dibujarla: ruta, geovalla, casa…
    Q_PROPERTY(QVariantList geovalla READ geovalla NOTIFY cambiado)
    Q_PROPERTY(QString longitud READ longitud NOTIFY cambiado)          // «2,0 km». «—» sin ruta
    Q_PROPERTY(QString duracion READ duracion NOTIFY cambiado)
    Q_PROPERTY(QString consumo READ consumo NOTIFY cambiado)
    Q_PROPERTY(QString tramosFuera READ tramosFuera NOTIFY cambiado)    // «8–10». Con más de tres: «1–3, 4–6, 7–9 y 2 más»
    Q_PROPERTY(QString falta READ falta NOTIFY cambiado)                // «Falta: geovalla». Vacío = lista
    Q_PROPERTY(QString mapaOffline READ mapaOffline NOTIFY cambiado)    // fecha. Vacío = no está
    Q_PROPERTY(QVariantMap imagenMapa READ imagenMapa NOTIFY cambiado)  // archivo y esquinas
    Q_PROPERTY(QVariantMap casa READ casa NOTIFY cambiado)
    Q_PROPERTY(int clave READ clave NOTIFY cambiado)                    // cambia al abrir otra ruta: el mapa se encuadra
    // De dónde sale la ruta de una misión nueva: "archivo", "plantilla" o "dibujar"
    Q_PROPERTY(QString origen READ origen NOTIFY cambiado)
    Q_PROPERTY(QString origenTexto READ origenTexto NOTIFY cambiado)    // «Archivo: penaltar.geojson»
    Q_PROPERTY(QString contenido READ contenido NOTIFY cambiado)        // «12 waypoints · geovalla · …»
    Q_PROPERTY(QString imagenNombre READ imagenNombre NOTIFY cambiado)  // «zona.png»
    // Textos de F04 y F12
    Q_PROPERTY(bool hayRuta READ hayRuta NOTIFY cambiado)
    Q_PROPERTY(QString faltaRuta READ faltaRuta NOTIFY cambiado)        // «Falta: ruta» o vacío
    Q_PROPERTY(QString nota READ nota NOTIFY cambiado)                  // «Ruta cargada: Línea MT tramo 3»
    Q_PROPERTY(QString resumen READ resumen NOTIFY cambiado)            // «2,0 km · 12 waypoints»
    Q_PROPERTY(QString geovallaTexto READ geovallaTexto NOTIFY cambiado)
    Q_PROPERTY(QString emergenciaTexto READ emergenciaTexto NOTIFY cambiado)
    Q_PROPERTY(QString mapaTexto READ mapaTexto NOTIFY cambiado)

public:
    Planificador(BaseDatos &db, Sesion &sesion, Registro &registro, Misiones &misiones,
                 const QString &carpetaMapas, QObject *parent = nullptr);

    Q_INVOKABLE bool abrirMision(int misionId);          // piloto
    Q_INVOKABLE bool nuevaRuta();                        // borrador para una misión o una inspección nueva
    Q_INVOKABLE bool abrirInspeccion(int inspeccionId);  // inspectora, solo si está pendiente

    Q_INVOKABLE bool ponerWaypoint(double latitud, double longitud);
    Q_INVOKABLE bool moverWaypoint(int numero, double latitud, double longitud);   // numero empieza en 1
    Q_INVOKABLE bool cambiarAltitud(int numero, const QString &metros);
    Q_INVOKABLE bool borrarWaypoint(int numero);
    Q_INVOKABLE bool ponerVertice(double latitud, double longitud);
    Q_INVOKABLE bool moverVertice(int numero, double latitud, double longitud);
    Q_INVOKABLE bool borrarGeovalla();
    Q_INVOKABLE bool ponerPuntoEmergencia(double latitud, double longitud);
    Q_INVOKABLE bool borrarPuntoEmergencia(const QString &nombre);

    Q_INVOKABLE void dibujar();                          // misión nueva: la ruta se dibuja en F04
    // «Editar ruta» (F04-I): la inspectora trabaja sobre la ruta y puede dejarla como estaba.
    void empezarEdicion() { m_antes = m_ruta; }
    void descartarEdicion();
    void avisar() { emit cambiado(); }                   // se ha descargado un mapa

    Q_INVOKABLE bool cargarRuta(int rutaId);             // de una plantilla o de un vuelo del histórico
    Q_INVOKABLE bool guardarPlantilla(const QString &nombre);
    bool guardar(const QString &nombre);                 // la de una inspección, al guardarla
    Q_INVOKABLE int crearMision(const QString &nombre, int dronId, const QString &fecha);
                                                         // piloto. Devuelve el id, o 0 si algo está mal
    Q_INVOKABLE bool importar(const QUrl &archivo);      // GeoJSON (D15)
    Q_INVOKABLE bool ponerImagen(const QUrl &archivo);   // JPG o PNG ajustado al rectángulo de la geovalla
    Q_INVOKABLE bool quitarImagen();
    Q_INVOKABLE bool exportar(const QUrl &archivo);

    int misionId() const { return m_misionId; }
    int rutaId() const { return m_ruta.id; }
    QString nombre() const { return m_ruta.nombre; }
    ListaDatos *waypoints() { return &m_waypoints; }
    ListaDatos *puntosEmergencia() { return &m_puntos; }
    ListaDatos *plantillas() { return &m_plantillas; }
    QVariantMap mapa() const { return m_ruta.aMapa(m_carpetaMapas, m_clave); }
    QVariantList geovalla() const { return Geo::aLista(m_ruta.geovalla); }
    QString longitud() const;
    QString duracion() const;
    QString consumo() const;
    QString tramosFuera() const { return m_ruta.tramosFuera(); }
    QString falta() const;
    QString mapaOffline() const { return Rutas::mapaOffline(m_db, m_ruta); }
    QVariantMap imagenMapa() const { return m_ruta.imagen(m_carpetaMapas); }

    QVariantMap casa() const { return Geo::aMapa(m_ruta.casa()); }
    int clave() const { return m_clave; }
    QString origen() const { return m_origen; }
    QString origenTexto() const;
    QString contenido() const;
    QString imagenNombre() const { return m_imagenNombre; }
    QString faltaRuta() const { return hayRuta() ? QString() : "Falta: ruta"; }
    bool hayRuta() const { return !m_ruta.waypoints.isEmpty(); }
    QString nota() const;
    QString resumen() const { return resumenDe(m_ruta); }
    QString geovallaTexto() const;
    QString emergenciaTexto() const;
    QString mapaTexto() const;
    Rectangulo contornoRuta() const;                     // lo que tiene que cubrir un mapa offline

    static QString resumenDe(const DatosRuta &ruta);

signals:
    void cambiado();

private:
    bool puedeCambiar();
    bool aplicar(const DatosRuta &nueva);   // guarda (piloto) o deja en memoria (inspectora) y avisa
    void actualizar();
    void empezar(const DatosRuta &ruta, int misionId, int dronId);
    void recargarPlantillas();

    Misiones &m_misiones;
    QString m_carpetaMapas;
    DatosRuta m_ruta;
    DatosRuta m_antes;                      // la ruta antes de «Editar ruta»
    QString m_origen = "dibujar";
    QString m_archivo, m_cargada, m_imagenNombre, m_nota;
    // «Ruta cargada: …» de cada misión, para que siga al volver a abrirla (F04-L, fallo 23).
    // Solo mientras el programa está abierto: la base no guarda de dónde salió la ruta.
    QHash<int, QString> m_notas;
    int m_clave = 0;
    Dron m_dron;
    bool m_abierto = false;
    int m_misionId = 0;
    ListaDatos m_waypoints;
    ListaDatos m_puntos;
    ListaDatos m_plantillas;
};

#endif
