// Vuelo.h · «Vuelo» (pantalla 7): datos del dron, modo, margen para volver y mandos.
// Recibe los datos de FuenteDron, los comprueba y los enseña. También manda las órdenes del piloto.
// La orden enviada y el estado confirmado por el dron van siempre por separado (E3, P07).
#ifndef VUELO_H
#define VUELO_H

#include "Bateria.h"
#include "FuenteDron.h"
#include "Gestor.h"
#include "Misiones.h"
#include "Rutas.h"

class Vuelo : public Gestor
{
    Q_OBJECT
    // Misión
    Q_PROPERTY(bool enVuelo READ enVuelo NOTIFY estadoCambiado)               // hay una misión empezada
    Q_PROPERTY(QString mision READ mision NOTIFY estadoCambiado)
    Q_PROPERTY(QString modo READ modo NOTIFY estadoCambiado)                  // MANUAL o GUIADO
    Q_PROPERTY(QString estado READ estadoTexto NOTIFY estadoCambiado)         // estado confirmado por el dron
    Q_PROPERTY(bool aterrizado READ aterrizado NOTIFY estadoCambiado)
    Q_PROPERTY(QVariantList ruta READ ruta NOTIFY estadoCambiado)
    Q_PROPERTY(QVariantList geovalla READ geovalla NOTIFY estadoCambiado)
    Q_PROPERTY(QVariantMap casa READ casa NOTIFY estadoCambiado)
    Q_PROPERTY(QVariantMap ordenPendiente READ ordenPendiente NOTIFY estadoCambiado)  // resumen por confirmar
    // Orden enviada
    Q_PROPERTY(QString ordenEnviada READ ordenEnviada NOTIFY estadoCambiado)
    Q_PROPERTY(QString ordenHora READ ordenHora NOTIFY estadoCambiado)
    Q_PROPERTY(bool ordenConfirmada READ ordenConfirmada NOTIFY estadoCambiado)
    // Mandos: {texto, disponible, motivo}
    Q_PROPERTY(QVariantMap mandoHover READ mandoHover NOTIFY datosCambiados)
    Q_PROPERTY(QVariantMap mandoCasa READ mandoCasa NOTIFY datosCambiados)
    Q_PROPERTY(QVariantMap mandoAterrizar READ mandoAterrizar NOTIFY datosCambiados)
    Q_PROPERTY(QVariantMap mandoRuta READ mandoRuta NOTIFY datosCambiados)
    // Telemetría
    Q_PROPERTY(double latitud READ latitud NOTIFY datosCambiados)
    Q_PROPERTY(double longitud READ longitud NOTIFY datosCambiados)
    Q_PROPERTY(QString posicion READ posicion NOTIFY datosCambiados)
    Q_PROPERTY(QString horaPosicion READ horaPosicion NOTIFY datosCambiados)  // última posición válida
    Q_PROPERTY(double altitud READ altitud NOTIFY datosCambiados)
    Q_PROPERTY(double velocidad READ velocidad NOTIFY datosCambiados)
    Q_PROPERTY(double rumbo READ rumbo NOTIFY datosCambiados)
    Q_PROPERTY(double tension READ tension NOTIFY datosCambiados)
    Q_PROPERTY(double bateria READ bateria NOTIFY datosCambiados)             // %
    Q_PROPERTY(double autonomia READ autonomia NOTIFY datosCambiados)         // minutos
    Q_PROPERTY(double enlace READ enlace NOTIFY datosCambiados)
    Q_PROPERTY(int satelites READ satelites NOTIFY datosCambiados)
    Q_PROPERTY(double viento READ viento NOTIFY datosCambiados)
    Q_PROPERTY(bool datoObsoleto READ sinEnlace NOTIFY datosCambiados)
    Q_PROPERTY(int segundosSinEnlace READ segundosSinEnlace NOTIFY datosCambiados)
    Q_PROPERTY(bool hayGps READ hayGps NOTIFY datosCambiados)
    // Punto de no retorno
    Q_PROPERTY(bool hayMargen READ hayMargen NOTIFY datosCambiados)           // sin GPS no se puede calcular
    Q_PROPERTY(double margen READ margen NOTIFY datosCambiados)               // % que sobra. Negativo = falta
    Q_PROPERTY(double bateriaNecesaria READ bateriaNecesaria NOTIFY datosCambiados)
    Q_PROPERTY(double distanciaCasa READ distanciaCasa NOTIFY datosCambiados)
    Q_PROPERTY(int waypoint READ waypoint NOTIFY datosCambiados)
    Q_PROPERTY(int totalWaypoints READ totalWaypoints NOTIFY estadoCambiado)
    Q_PROPERTY(QVariantList puntosEmergencia READ puntosEmergencia NOTIFY datosCambiados) // distancia y llegada
    Q_PROPERTY(QVariantList trayectoria READ trayectoria NOTIFY trayectoriaCambiada)      // camino volado
    Q_PROPERTY(QString camara READ camara NOTIFY estadoCambiado)

public:
    // Un sitio al que se puede llevar el dron, con lo que costaría llegar.
    struct Destino
    {
        QString id;        // "casa", "P1"…
        Punto punto;
        double metros = 0;
        double llegada = 0;    // % de batería al llegar
        bool viable = false;
        QString motivo;        // por qué no es viable
    };

    Vuelo(BaseDatos &db, Sesion &sesion, Registro &registro, Misiones &misiones, FuenteDron &fuente,
          const QString &carpetaFotos, QObject *parent = nullptr);

    // ── Órdenes del piloto ──
    Q_INVOKABLE bool pulsarHover();          // para el dron o, si ya está parado, devuelve el mando a la emisora
    Q_INVOKABLE bool volverACasa();          // un clic (E3)
    Q_INVOKABLE bool volverALaRuta();        // ALM-07 y ALM-06
    Q_INVOKABLE bool pedirAterrizaje();      // paso 1: deja el resumen en ordenPendiente
    Q_INVOKABLE bool confirmarOrden();       // paso 2
    Q_INVOKABLE void cancelarOrden();
    Q_INVOKABLE void cambiarCamara();
    Q_INVOKABLE bool terminar();             // ya en tierra: cierra el vuelo y vuelve a «Inicio»

    // Las usan Prevuelo, Alarmas y Asistente. El QML pasa por ellas para llegar aquí.
    bool iniciar(int misionId);
    bool aterrizarAqui();
    bool irYAterrizar(const QString &punto);   // "casa", "P1"…
    bool pasarAManual();
    void hoverAutomatico(const QString &causa);
    void ponerAlarmaAlta(bool hay) { m_alarmaAlta = hay; }
    QList<Destino> destinos() const;

    void recibir(const Telemetria &t);         // datos nuevos de la fuente
    void pasarTiempo(double segundos);         // lo llama un temporizador. Las pruebas, a mano

    // ── Lectura ──
    bool enVuelo() const { return m_vueloId > 0; }
    int vueloId() const { return m_vueloId; }
    int misionId() const { return m_misionId; }
    QString mision() const { return m_mision; }
    EstadoDron estado() const { return m_datos.estado; }
    QString estadoTexto() const;
    QString modo() const;
    bool aterrizado() const { return enVuelo() && estado() == EstadoDron::Aterrizado; }
    QVariantList ruta() const { return Geo::aLista(m_ruta.waypoints); }
    QVariantList geovalla() const { return Geo::aLista(m_ruta.geovalla); }
    QVariantMap casa() const { return Geo::aMapa(m_ruta.casa()); }
    QVariantMap ordenPendiente() const { return m_pendiente; }
    QString ordenEnviada() const { return m_orden; }
    QString ordenHora() const { return m_ordenHora; }
    bool ordenConfirmada() const { return m_ordenConfirmada; }
    QVariantMap mandoHover() const;
    QVariantMap mandoCasa() const;
    static QString frase(const QString &nombre, const QString &motivo);   // «Volver a casa: la batería no alcanza»
    QVariantMap mandoAterrizar() const;
    QVariantMap mandoRuta() const;

    Punto punto() const { return {m_datos.latitud, m_datos.longitud, m_datos.altitud}; }
    double latitud() const { return m_datos.latitud; }
    double longitud() const { return m_datos.longitud; }
    QString posicion() const;
    QString horaPosicion() const { return m_horaPosicion; }
    double altitud() const { return m_datos.altitud; }
    double velocidad() const { return m_datos.velocidad; }
    double rumbo() const { return m_datos.rumbo; }
    double tension() const { return m_datos.tension; }
    double bateria() const { return Bateria::porcentaje(m_datos.autonomia, m_dron); }
    double autonomia() const { return m_datos.autonomia; }
    double enlace() const { return m_datos.enlace; }
    int satelites() const { return m_datos.satelites; }
    double viento() const { return m_datos.viento; }
    bool sinEnlace() const;
    int segundosSinEnlace() const { return int(m_sinEnlace); }
    bool hayGps() const;

    bool hayMargen() const { return enVuelo() && hayGps(); }
    double distanciaCasa() const { return Geo::distancia(punto(), m_ruta.casa()); }
    double bateriaNecesaria() const;
    double margen() const { return bateria() - bateriaNecesaria(); }
    int waypoint() const { return m_hechos; }   // el último por el que ha pasado
    int totalWaypoints() const { return m_ruta.waypoints.size(); }
    bool rutaTerminada() const { return m_hechos >= totalWaypoints(); }
    QVariantList puntosEmergencia() const;
    QVariantList trayectoria() const { return m_trayectoria; }
    QVariantList fotos() const { return m_fotos; }
    QString camara() const { return m_camaraFija ? "Cámara fija" : "Cámara de grabación"; }
    bool camaraFija() const { return m_camaraFija; }
    QString ordenTexto() const;       // «Orden enviada: hover · 10:30» o «Sin órdenes enviadas»
    QString aviso() const;            // sobre el vídeo: «Foto guardada · 10:31»
    QString destino() const { return m_destino; }
    Punto puntoDestino(bool &hay) const;
    const DatosRuta &datosRuta() const { return m_ruta; }
    QString identificador() const { return m_identificador; }
    bool regresoAutomatico() const { return m_protegido; }   // lo ha decidido el dron, no el piloto
    void ponerNota(const QString &nota);                     // aviso corto en la línea del estado
    void cerrarVuelosSinTerminar();                          // solo la ventana que lleva el dron
    void ponerSoloLectura(bool si) { m_soloLectura = si; }   // el dron lo lleva otra ventana

    double distanciaRuta() const { return Geo::distanciaARuta(punto(), m_ruta.camino()); }
    bool dentroDeZona() const { return m_ruta.geovalla.size() < 3 || Geo::dentro(punto(), m_ruta.geovalla); }
    double distanciaLimite() const { return Geo::distancia(punto(), Geo::masCercanoEnBorde(punto(), m_ruta.geovalla)); }
    Punto puntoVuelta() const { return Geo::vueltaALaRuta(punto(), m_ruta.camino(), m_ruta.geovalla); }
    double distanciaVuelta() const;   // hasta el punto al que lleva «Volver a la ruta»

signals:
    void datosCambiados();
    void estadoCambiado();
    void trayectoriaCambiada();
    void revisado(double segundos);   // Alarmas mira los datos en cada paso
    void terminado();
    void ordenMandada(const QString &orden);   // una orden del piloto ya ha salido. Las automáticas no avisan

private:
    bool puedeMandar(const QVariantMap &mando);
    void anotarOrden(const QString &texto, EstadoDron esperado, bool automatica = false,
                     const QString &causa = QString());
    void comprobarOrden();
    void situarAterrizaje();
    bool ocupado(const QStringList &ordenes) const;
    void guardarMuestra();
    void guardarFoto(const QImage &imagen, const QString &rotulo);
    QString motivoComun() const;

    Misiones &m_misiones;
    FuenteDron &m_fuente;

    int m_vueloId = 0;
    int m_misionId = 0;
    QString m_mision;
    DatosRuta m_ruta;
    Dron m_dron;

    Telemetria m_datos;           // últimos datos válidos
    QString m_horaPosicion;
    bool m_hayDatos = false;
    double m_sinDatos = 0;        // segundos desde el último dato
    double m_sinEnlace = 0;
    double m_desdeMuestra = 0;
    int m_hechos = 0;             // waypoints por los que ya ha pasado
    QVariantList m_trayectoria;
    QVariantList m_fotos;         // dónde se ha hecho cada foto de este vuelo
    bool m_hueco = false;           // la última muestra no tenía posición

    QString m_orden;
    QString m_ordenHora;
    EstadoDron m_ordenEsperada = EstadoDron::EnTierra;
    bool m_ordenConfirmada = true;
    bool m_ordenAvisada = false;
    double m_ordenSegundos = 0;   // desde que se mandó
    QString m_destino;            // a dónde va: "casa", "P2"…
    QVariantMap m_pendiente;
    bool m_alarmaAlta = false;
    bool m_camaraFija = false;
    bool m_protegido = false;
    bool m_soloLectura = false;
    QString m_carpetaFotos;
    QString m_identificador;
    QString m_foto;               // hora de la última foto. Vacío = todavía no hay en esta parada
    QString m_nota;
    double m_notaSegundos = 0;
};

#endif
