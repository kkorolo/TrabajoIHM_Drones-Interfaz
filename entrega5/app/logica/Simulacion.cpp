#include "Simulacion.h"

#include "Umbrales.h"

#include <algorithm>

namespace {
struct Situacion
{
    QString codigo, nombre, corto, detalle;
    QList<Fallo> fallos;      // vacío: «Todo normal»
};

const QList<Situacion> &tabla()
{
    static const QList<Situacion> filas = {
        {"bateria", "Batería baja", "batería baja", "Alarma de prioridad media", {Fallo::BateriaBaja}},
        {"noAlcanza", "La batería no alcanza para volver", "batería insuficiente", "Alarma de prioridad alta", {Fallo::BateriaNoAlcanza}},
        {"enlace", "Pérdida de enlace y recuperación", "sin enlace", "Alarma de prioridad alta", {Fallo::Enlace}},
        {"gps", "Pérdida de GPS y recuperación", "sin GPS", "Alarma de prioridad alta", {Fallo::Gps}},
        {"viento", "Viento fuerte", "viento fuerte", "Alarma de prioridad media", {Fallo::Viento}},
        {"geovalla", "Salida de la geovalla", "fuera de la geovalla", "Alarma de prioridad alta", {Fallo::Geovalla}},
        {"ruta", "Fuera de la ruta", "fuera de la ruta", "Alarma de prioridad baja", {Fallo::Ruta}},
        {"altitud", "Altitud máxima superada", "altitud máxima", "Alarma de prioridad media", {Fallo::Altitud}},
        // El viento va primero: la batería que falta depende de él.
        {"doble", "Viento fuerte y batería que no alcanza", "viento y batería", "Dos alarmas a la vez", {Fallo::Viento, Fallo::BateriaNoAlcanza}},
        {"normal", "Todo normal", "", "Quita la alarma simulada", {}},
    };
    return filas;
}
}

Simulacion::Simulacion(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, FuenteDron &fuente,
                       bool encendida, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_vuelo(vuelo), m_fuente(fuente), m_encendida(encendida),
      m_situaciones({"codigo", "nombre", "detalle", "activa", "disponible", "motivo", "aviso"})
{
    connect(&m_vuelo, &Vuelo::estadoCambiado, this, &Simulacion::actualizar);
    // La situación también puede acabar sola: el dron vuelve a entrar en la zona o llega a la ruta.
    connect(&m_vuelo, &Vuelo::datosCambiados, this, [this] {
        if (m_fuente.fallosActivos() != m_fallosVistos || enManual() != m_manualVisto || alcanza() != m_alcanzaVisto)
            actualizar();
    });
    connect(&m_vuelo, &Vuelo::terminado, this, [this] {
        quitarFallos();
        m_elegida.clear();
        actualizar();
    });
    actualizar();
}

void Simulacion::quitarFallos()
{
    const auto activos = m_fuente.fallosActivos();
    for (Fallo f : activos)
        m_fuente.provocar(f, false);
}

// Solo hay una situación a la vez. La doble va al final de la tabla y sustituye a las dos simples que la forman.
QString Simulacion::actual() const
{
    const auto activos = m_fuente.fallosActivos();
    // La que se ha pedido, mientras siga. Si no, la que quede: el dron puede seguir fuera de la zona aunque se haya
    // pedido otra, porque el menú no lo mueve (fallos 13 y 40).
    for (const Situacion &s : tabla()) {
        if (s.codigo == m_elegida && !s.fallos.isEmpty()
            && std::all_of(s.fallos.begin(), s.fallos.end(), [&](Fallo f) { return activos.contains(f); }))
            return s.codigo;
    }
    QString codigo = "normal";
    for (const Situacion &s : tabla()) {
        const bool todos = std::all_of(s.fallos.begin(), s.fallos.end(), [&](Fallo f) { return activos.contains(f); });
        if (!s.fallos.isEmpty() && todos)
            codigo = s.codigo;
    }
    return codigo;
}

// Sin enlace el estado que se ve es el último recibido. A los 10 s el dron ya vuelve solo a casa (fallo 57).
bool Simulacion::enManual() const
{
    return m_vuelo.estado() == EstadoDron::EnVuelo
           && !(m_vuelo.sinEnlace() && m_vuelo.segundosSinEnlace() >= Umbrales::SEGUNDOS_REGRESO_SIN_ENLACE);
}

bool Simulacion::alcanza() const
{
    // Sin GPS el margen no se puede calcular. Entonces solo se sabe si se ha pedido esa situación.
    return !m_fuente.fallosActivos().contains(Fallo::BateriaNoAlcanza)
           && !(m_vuelo.enVuelo() && m_vuelo.hayGps() && m_vuelo.margen() <= 0);
}

QString Simulacion::motivoNo(const QList<Fallo> &fallos) const
{
    for (Fallo f : fallos) {
        if (!m_fuente.fallosPosibles().contains(f))
            return "este simulador no lo puede provocar";
    }
    if (!m_vuelo.enVuelo() || m_vuelo.aterrizado())
        return "solo en vuelo";
    // La batería no sube en vuelo (D45): con la alarma más grave no hay sitio para la otra.
    if (fallos.contains(Fallo::BateriaBaja) && !alcanza())
        return "ya no alcanza para volver";
    // Estas tres mueven el dron: solo tienen sentido si está siguiendo la ruta.
    const auto activos = m_fuente.fallosActivos();
    const bool mueve = fallos.contains(Fallo::Geovalla) || fallos.contains(Fallo::Ruta) || fallos.contains(Fallo::Altitud);
    if (mueve && !activos.contains(fallos.first()) && !enManual())
        return "el dron no está en vuelo manual";
    return QString();
}

void Simulacion::actualizar()
{
    if (!m_encendida)
        return;
    m_fallosVistos = m_fuente.fallosActivos();
    m_manualVisto = enManual();
    m_alcanzaVisto = alcanza();
    const QString codigo = actual();
    QList<QVariantMap> filas;
    for (const Situacion &s : tabla()) {
        const QString motivo = motivoNo(s.fallos);
        filas.append({{"codigo", s.codigo}, {"nombre", s.nombre}, {"detalle", s.detalle}, {"activa", s.codigo == codigo},
                      {"disponible", motivo.isEmpty()}, {"motivo", motivo},
                      {"aviso", motivo.isEmpty() ? QString() : s.nombre + ": " + motivo}});
    }
    m_situaciones.poner(filas);
    QString texto = "Simular situación";
    for (const Situacion &s : tabla()) {
        if (s.codigo == codigo && !s.corto.isEmpty())
            texto = "Simulando: " + s.corto;
    }
    if (texto != m_texto) {
        m_texto = texto;
        emit textoCambiado();
    }
}

bool Simulacion::pulsar(const QString &codigo)
{
    if (!m_encendida)
        return fallo("El modo de demostración está apagado.");
    if (codigo == "normal")
        return todoNormal();
    for (const Situacion &s : tabla()) {
        if (s.codigo != codigo)
            continue;
        const QString motivo = motivoNo(s.fallos);
        if (!motivo.isEmpty())
            return fallo("No disponible (" + motivo + ").");
        borrarError();
        const bool provocar = actual() != s.codigo;
        quitarFallos();                 // solo hay una situación a la vez
        m_elegida = provocar ? s.codigo : QString();
        if (provocar) {
            for (Fallo f : s.fallos)
                m_fuente.provocar(f, true);
        }
        // Se anota lo que ha pasado, no lo que se ha pulsado. La batería gastada, por ejemplo, no se quita (D45).
        if (provocar == (actual() == s.codigo))
            m_registro.anotar("Simulación", "Información",
                              (provocar ? "Fallo provocado en la demostración: " : "Fallo de la demostración quitado: ") + s.nombre);
        actualizar();
        return true;
    }
    return false;
}

bool Simulacion::todoNormal()
{
    if (!m_encendida)
        return fallo("El modo de demostración está apagado.");
    m_fuente.todoNormal();
    m_elegida.clear();
    m_registro.anotar("Simulación", "Información", "Demostración: todo normal");
    actualizar();
    return true;
}
