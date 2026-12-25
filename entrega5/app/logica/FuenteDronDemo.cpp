#include "FuenteDronDemo.h"

#include "Umbrales.h"

#include <QtMath>

namespace {
// Valores del dron de mentira. Son de ejemplo.
constexpr double AUTONOMIA_MIN = 22;      // la misma que tiene el dron de ejemplo en la base
constexpr double CRUCERO = 15;            // m/s, también la misma
constexpr double ACELERACION = 3;         // m/s²
constexpr double SUBIDA = 4, BAJADA = 3;  // m/s
constexpr double VIENTO_NORMAL = 2, VIENTO_FUERTE = 11;   // m/s
constexpr double SEGUNDOS_FOTO = 2;       // desde que el dron se para hasta que hace la foto
constexpr double METROS_FUERA = 50;       // cuánto se aparta de la zona o de la ruta
constexpr double METROS_SIN_ENLACE = 10000; // a esta distancia el enlace llegaría a 0
}

FuenteDronDemo::FuenteDronDemo(QObject *parent)
    : FuenteDron(parent), m_azar(2026)
{
    connect(&m_reloj, &QTimer::timeout, this, [this] {
        // Tiempo real transcurrido. Como mucho 0,5 s, por si el portátil ha estado suspendido.
        avanzar(qMin(m_cronometro.restart() / 1000.0, 0.5));
    });
}

void FuenteDronDemo::ponerEnMarcha()
{
    m_cronometro.start();
    m_reloj.start(100);
}

bool FuenteDronDemo::volando() const
{
    return m_estado != EstadoDron::EnTierra && m_estado != EstadoDron::Aterrizado;
}

double FuenteDronDemo::viento() const
{
    return tiene(Fallo::Viento) ? VIENTO_FUERTE : VIENTO_NORMAL;
}

// ── Órdenes. Sin enlace no llega ninguna ──────────────────

void FuenteDronDemo::iniciarMision(const PlanVuelo &plan)
{
    if (volando() || plan.ruta.isEmpty() || tiene(Fallo::Enlace))
        return;
    m_fallos.clear();
    m_plan = plan;
    m_posicion = plan.casa;
    m_posicion.alt = 0;
    m_siguiente = 0;
    m_esperando = false;
    m_velocidad = 0;
    m_estado = EstadoDron::EnVuelo;
}

void FuenteDronDemo::prepararOtroVuelo()
{
    if (volando())
        return;
    m_fallos.clear();
    m_bateria = 100;
    m_estado = EstadoDron::EnTierra;
}

void FuenteDronDemo::nuevaOrden(EstadoDron estado, const Punto &destino)
{
    if (!volando() || tiene(Fallo::Enlace))
        return;
    // Con una orden nueva el dron deja de alejarse. La situación acaba cuando está otra vez en su sitio.
    m_corrigiendo = true;
    m_destino = destino;
    m_estado = estado;
}

void FuenteDronDemo::hover()
{
    // Parar no quita el fallo: el dron se queda parado donde está mal.
    if (!volando() || tiene(Fallo::Enlace))
        return;
    // El piloto para el dron delante de un elemento y la cámara hace la foto (F07h y F07i). Con un fallo, no.
    if (m_estado == EstadoDron::EnVuelo && m_fallos.isEmpty())
        m_paraFoto = SEGUNDOS_FOTO;
    m_estado = EstadoDron::Hover;
}

void FuenteDronDemo::quitarCorregidos()
{
    if (!m_corrigiendo)
        return;
    if (m_plan.geovalla.size() < 3 || Geo::dentro(m_posicion, m_plan.geovalla))
        m_fallos.remove(Fallo::Geovalla);
    if (m_estado != EstadoDron::VolviendoRuta)
        m_fallos.remove(Fallo::Ruta);
    if (m_posicion.alt <= Umbrales::ALTITUD_MAXIMA)
        m_fallos.remove(Fallo::Altitud);
}

// Fotos de Kyrylo. Son de aviones, no de una línea eléctrica: en pantalla llevan «Foto de ejemplo».
void FuenteDronDemo::hacerFoto()
{
    static const QStringList archivos = {"h1", "h2", "h3", "h5"};
    const QImage imagen(":/fotos/" + archivos[m_fotos++ % archivos.size()] + ".jpg");
    if (!imagen.isNull())
        emit foto(imagen, "Foto de ejemplo");
}

void FuenteDronDemo::pasarAManual() { nuevaOrden(EstadoDron::EnVuelo, m_posicion); }
void FuenteDronDemo::irYAterrizar(const Punto &destino) { nuevaOrden(EstadoDron::Regreso, destino); }
void FuenteDronDemo::aterrizarAqui() { nuevaOrden(EstadoDron::Aterrizando, m_posicion); }
void FuenteDronDemo::volverARuta(const Punto &destino) { nuevaOrden(EstadoDron::VolviendoRuta, destino); }

void FuenteDronDemo::volverACasa()
{
    if (!tiene(Fallo::Gps) && !m_plan.ruta.isEmpty())   // sin GPS no sabe dónde está la casa
        nuevaOrden(EstadoDron::Regreso, m_plan.casa);
}

// ── Fallos ────────────────────────────────────────────────

QList<Fallo> FuenteDronDemo::fallosPosibles() const
{
    return {Fallo::BateriaBaja, Fallo::BateriaNoAlcanza, Fallo::Enlace, Fallo::Gps,
            Fallo::Viento, Fallo::Geovalla, Fallo::Ruta, Fallo::Altitud};
}

QList<Punto> FuenteDronDemo::camino() const
{
    return QList<Punto>{m_plan.casa} + m_plan.ruta + QList<Punto>{m_plan.casa};
}

double FuenteDronDemo::consumoHastaCasa() const
{
    const double metros = m_plan.ruta.isEmpty() ? 0 : Geo::distancia(m_posicion, m_plan.casa);
    const double velocidad = qMax(CRUCERO - viento(), Umbrales::VELOCIDAD_MINIMA);
    return metros / velocidad / 60 / AUTONOMIA_MIN * 100;
}

// Sigue recto desde el dron, a través del punto más cercano de la geovalla, hasta salir.
Punto FuenteDronDemo::puntoFueraDeZona() const
{
    if (m_plan.geovalla.size() < 3)
        return m_posicion;
    const Punto borde = Geo::masCercanoEnBorde(m_posicion, m_plan.geovalla);
    const double r = qDegreesToRadians(Geo::rumbo(m_posicion, borde));
    return Geo::desplazar(borde, METROS_FUERA * qSin(r), METROS_FUERA * qCos(r));
}

// De ocho direcciones, la que más se aparta de la ruta sin salir de la zona.
Punto FuenteDronDemo::puntoFueraDeRuta() const
{
    Punto mejor = m_posicion;
    for (int grados = 0; grados < 360; grados += 45) {
        const double r = qDegreesToRadians(double(grados));
        const Punto p = Geo::desplazar(m_posicion, METROS_FUERA * qSin(r), METROS_FUERA * qCos(r));
        const bool sirve = m_plan.geovalla.size() < 3 || Geo::dentro(p, m_plan.geovalla);
        if (sirve && Geo::distanciaARuta(p, camino()) > Geo::distanciaARuta(mejor, camino()))
            mejor = p;
    }
    return mejor;
}

void FuenteDronDemo::provocar(Fallo fallo, bool activo)
{
    if (activo == tiene(fallo))
        return;
    const bool deBateria = fallo == Fallo::BateriaBaja || fallo == Fallo::BateriaNoAlcanza;
    const bool mueve = fallo == Fallo::Geovalla || fallo == Fallo::Ruta || fallo == Fallo::Altitud;
    // Estas tres apartan al dron mientras sigue la ruta. Un regreso o un aterrizaje no se desvían (fallo 57).
    if (activo && mueve && volando() && m_estado != EstadoDron::EnVuelo)
        return;
    // La batería no sube en vuelo (D45, fallo 67): si ya no alcanza, no pasa a ser solo «baja».
    if (activo && fallo == Fallo::BateriaBaja && tiene(Fallo::BateriaNoAlcanza) && volando())
        return;
    if (activo) {
        if (deBateria) {
            if (!tiene(Fallo::BateriaBaja) && !tiene(Fallo::BateriaNoAlcanza))
                m_bateriaAntes = m_bateria;
            m_fallos -= {Fallo::BateriaBaja, Fallo::BateriaNoAlcanza};   // solo uno de los dos a la vez
            // «No alcanza» depende de dónde está el dron: algo menos de lo que hace falta para volver.
            const double nueva = fallo == Fallo::BateriaBaja
                                     ? Umbrales::BATERIA_BAJA - 1
                                     : Umbrales::RESERVA_BATERIA + consumoHastaCasa() * 0.6 - 1;
            m_bateria = qMin(m_bateria, nueva);
        }
        if (fallo == Fallo::Geovalla || fallo == Fallo::Ruta) {
            m_fallos -= {Fallo::Geovalla, Fallo::Ruta};                  // el dron solo va a un sitio
            m_destino = fallo == Fallo::Geovalla ? puntoFueraDeZona() : puntoFueraDeRuta();
        }
        if (mueve)
            m_corrigiendo = false;
        m_fallos.insert(fallo);
        return;
    }
    // Quitar la situación del menú no mueve el dron (D8, D12, fallos 13 y 40). Si se ha apartado de la zona o de la
    // ruta, sigue allí hasta que el piloto lo trae: la situación acaba sola al volver (quitarCorregidos).
    if ((fallo == Fallo::Geovalla || fallo == Fallo::Ruta) && volando())
        return;
    // Lo mismo con la altitud si está parado: no sale solo del hover. Baja cuando el piloto lo saca de él.
    if (fallo == Fallo::Altitud && m_estado == EstadoDron::Hover)
        return;
    // La batería gastada no vuelve al cambiar de situación. Solo la devuelve «Todo normal» (D45, fallo 67).
    if (deBateria && volando())
        return;
    m_fallos.remove(fallo);
    if (deBateria)
        m_bateria = m_bateriaAntes;
}

void FuenteDronDemo::todoNormal()
{
    if (tiene(Fallo::BateriaBaja) || tiene(Fallo::BateriaNoAlcanza)) {
        m_fallos -= {Fallo::BateriaBaja, Fallo::BateriaNoAlcanza};
        m_bateria = m_bateriaAntes;
    }
    FuenteDron::todoNormal();
}

// ── Movimiento ────────────────────────────────────────────

bool FuenteDronDemo::irHacia(const Punto &destino, double segundos, double velocidadMaxima)
{
    const double falta = Geo::distancia(m_posicion, destino);
    // Acelera hasta la velocidad máxima y frena a tiempo para pararse en el destino.
    const double frenando = qMax(qSqrt(2 * ACELERACION * falta), 0.5);
    m_velocidad = qMin(qMin(m_velocidad + ACELERACION * segundos, velocidadMaxima), frenando);
    const double paso = m_velocidad * segundos;
    if (falta <= qMax(paso, 0.3)) {
        m_posicion.lat = destino.lat;
        m_posicion.lon = destino.lon;
        return true;
    }
    m_rumbo = Geo::rumbo(m_posicion, destino);
    const double r = qDegreesToRadians(m_rumbo);
    m_posicion = Geo::desplazar(m_posicion, paso * qSin(r), paso * qCos(r));   // conserva la altitud
    return false;
}

void FuenteDronDemo::cambiarAltitud(double objetivo, double segundos)
{
    if (m_posicion.alt < objetivo)
        m_posicion.alt = qMin(objetivo, m_posicion.alt + SUBIDA * segundos);
    else
        m_posicion.alt = qMax(objetivo, m_posicion.alt - BAJADA * segundos);
}

void FuenteDronDemo::avanzar(double segundos)
{
    // Protección a bordo: tras 10 s sin enlace el dron vuelve solo a casa (E3, tabla 4).
    m_sinEnlace = tiene(Fallo::Enlace) ? m_sinEnlace + segundos : 0;
    if (m_sinEnlace >= Umbrales::SEGUNDOS_REGRESO_SIN_ENLACE && !tiene(Fallo::Gps)
        && (m_estado == EstadoDron::EnVuelo || m_estado == EstadoDron::Hover)) {
        m_destino = m_plan.casa;
        m_estado = EstadoDron::Regreso;
    }

    const double maxima = CRUCERO - 0.3 * viento();   // el viento frena
    switch (m_estado) {
    case EstadoDron::EnTierra:
    case EstadoDron::Aterrizado:
    case EstadoDron::Hover:
        m_velocidad = 0;
        break;
    case EstadoDron::EnVuelo: {
        double altitud = m_posicion.alt;
        if (!m_corrigiendo && (tiene(Fallo::Geovalla) || tiene(Fallo::Ruta))) {
            if (irHacia(m_destino, segundos, maxima))
                m_velocidad = 0;
        } else if (m_siguiente < m_plan.ruta.size()) {
            altitud = m_plan.ruta[m_siguiente].alt;
            if (irHacia(m_plan.ruta[m_siguiente], segundos, maxima))
                ++m_siguiente;
        } else if (irHacia(m_plan.casa, segundos, maxima)) {
            // Ruta terminada y el dron encima de la casa. Espera al piloto en hover (Isaac): aterriza cuando él lo pide.
            // Solo una vez: si el piloto sale de hover, el dron es suyo.
            m_velocidad = 0;
            if (!m_esperando) {
                m_esperando = true;
                m_estado = EstadoDron::Hover;
            }
        }
        cambiarAltitud(!m_corrigiendo && tiene(Fallo::Altitud) ? Umbrales::ALTITUD_MAXIMA + 6 : altitud, segundos);
        break;
    }
    case EstadoDron::Regreso:
        if (irHacia(m_destino, segundos, maxima))
            m_estado = EstadoDron::Aterrizando;
        break;
    case EstadoDron::Aterrizando:
        m_velocidad = 0;
        cambiarAltitud(0, segundos);
        if (m_posicion.alt <= 0)
            m_estado = EstadoDron::Aterrizado;
        break;
    case EstadoDron::VolviendoRuta:
        if (irHacia(m_destino, segundos, maxima))
            m_estado = EstadoDron::EnVuelo;
        break;
    }

    quitarCorregidos();
    if (m_estado != EstadoDron::Hover || !m_fallos.isEmpty())
        m_paraFoto = -1;
    if (m_paraFoto >= 0) {
        m_paraFoto -= segundos;
        if (m_paraFoto < 0)
            hacerFoto();
    }

    if (volando()) {
        // Moverse gasta algo más que estar parado, y el viento también.
        const double esfuerzo = 0.9 + 0.1 * m_velocidad / CRUCERO + 0.01 * viento();
        m_bateria = qMax(0.0, m_bateria - segundos / 60 / AUTONOMIA_MIN * 100 * esfuerzo);
        if (m_bateria <= 0)
            m_estado = EstadoDron::Aterrizando;
    }
    emitir();
}

void FuenteDronDemo::emitir()
{
    if (tiene(Fallo::Enlace)) {
        // Sin enlace no llega nada nuevo: solo se sabe que se ha perdido.
        m_ultima.enlace = 0;
        emit datos(m_ultima);
        return;
    }
    auto variar = [this](double maximo) { return (m_azar.generateDouble() * 2 - 1) * maximo; };

    Telemetria t;
    t.latitud = m_posicion.lat;
    t.longitud = m_posicion.lon;
    t.altitud = volando() ? qMax(0.0, m_posicion.alt + variar(0.2)) : 0;
    t.velocidad = m_velocidad;
    t.rumbo = m_rumbo;
    t.autonomia = m_bateria / 100 * AUTONOMIA_MIN;
    t.tension = 19.8 + 5.4 * m_bateria / 100;             // batería de 6 celdas (ejemplo)
    const double aCasa = m_plan.ruta.isEmpty() ? 0 : Geo::distancia(m_posicion, m_plan.casa);
    t.enlace = qBound(1.0, 99 - aCasa / METROS_SIN_ENLACE * 100 + variar(1), 100.0);
    t.satelites = tiene(Fallo::Gps) ? 3 : 14;
    t.viento = viento() + variar(0.3);
    t.estado = m_estado;
    m_ultima = t;
    emit datos(t);
}
