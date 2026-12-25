#include "Prevuelo.h"

#include "Formato.h"
#include "Rutas.h"
#include "Umbrales.h"

Prevuelo::Prevuelo(BaseDatos &db, Sesion &sesion, Registro &registro, Misiones &misiones, Vuelo &vuelo,
                   QObject *parent)
    : Gestor(db, sesion, registro, parent), m_misiones(misiones), m_vuelo(vuelo),
      m_comprobaciones({"nombre", "superada", "detalle", "descargar"})
{
}

bool Prevuelo::comprobar(int misionId)
{
    borrarError();
    if (!evaluar(misionId))
        return false;
    QStringList resultados;
    for (const QVariantMap &f : m_comprobaciones.filas())
        resultados << f["nombre"].toString() + (f["superada"].toBool() ? ": bien" : ": falla");
    m_registro.anotar("Prevuelo", "Información",
                      "Comprobación prevuelo: "
                          + m_db.valor("SELECT nombre FROM misiones WHERE id = ?", {misionId}).toString(),
                      resultados.join(", "));
    return true;
}

bool Prevuelo::evaluar(int misionId)
{
    m_misionId = 0;
    m_resumen.clear();
    // Se llama cada segundo. Con permiso no se toca el error: permitido() lo borraría, y el aviso de por qué no se ha
    // iniciado se queda hasta pulsar otra vez «Iniciar misión» o salir de la pantalla (fallo 64, D51).
    if (!m_sesion.puede(Permiso::Pilotar))
        return permitido(Permiso::Pilotar);
    const QString motivo = m_misiones.motivoNoAbrir(misionId);
    if (!motivo.isEmpty())
        return fallo("No se puede abrir la misión: " + motivo + ".");
    const QVariantMap m = m_db.filas("SELECT dron_id, ruta_id FROM misiones WHERE id = ?", {misionId}).first();
    const DatosRuta ruta = Rutas::leer(m_db, m["ruta_id"].toInt());
    if (!ruta.falta().isEmpty())
        return fallo(Formato::lista(ruta.falta()));

    const Dron dron = Bateria::leerDron(m_db, m["dron_id"].toInt());
    const double carga = Bateria::porcentaje(m_vuelo.autonomia(), dron);
    m_bateriaAlVolver = qMax(0.0, carga - Bateria::consumo(ruta.longitudConVuelta(), m_vuelo.viento(), dron));

    const QString fuera = ruta.tramosFuera();
    const bool hayBateria = !m_vuelo.sinEnlace() && m_bateriaAlVolver >= Umbrales::RESERVA_BATERIA;
    const QString reserva = Formato::numero(Umbrales::RESERVA_BATERIA, 0) + " %";
    const bool hayEnlace = !m_vuelo.sinEnlace() && m_vuelo.enlace() >= Umbrales::ENLACE_MINIMO_PREVUELO;
    const bool haySatelites = !m_vuelo.sinEnlace() && m_vuelo.hayGps();
    const QString mapa = Rutas::mapaOffline(m_db, ruta);

    auto fila = [](const QString &nombre, bool superada, const QString &bien, const QString &mal) {
        return QVariantMap{{"nombre", nombre}, {"superada", superada}, {"detalle", superada ? bien : mal},
                           {"descargar", false}};
    };
    QList<QVariantMap> filas = {
        fila("Geovalla", fuera.isEmpty(), "La ruta está dentro de la zona permitida",
             "La ruta sale de la zona permitida en el tramo " + fuera),
        fila("Batería", hayBateria, "Alcanza para la ruta y para volver, con la reserva del " + reserva,
             QString("Cargada al %1 %. No alcanza para la ruta y para volver, con la reserva del %2")
                 .arg(Formato::numero(carga, 0), reserva)),
        fila("Satélites", haySatelites, "Suficientes para la posición", "No hay suficientes para la posición"),
        fila("Enlace", hayEnlace, QString("Conectado · %1 %").arg(Formato::numero(m_vuelo.enlace(), 0)),
             m_vuelo.sinEnlace() ? QString("Sin enlace con el dron")
                                 : QString("Débil · %1 %").arg(Formato::numero(m_vuelo.enlace(), 0))),
        fila("Mapa offline", !mapa.isEmpty(), "Descargado · " + mapa, "La zona no está descargada"),
    };
    filas.last()["descargar"] = mapa.isEmpty();
    QStringList arreglos;
    if (!fuera.isEmpty()) {
        QStringList malos;
        for (int i = 0; i < ruta.waypoints.size(); ++i) {
            if (!Geo::dentro(ruta.waypoints[i], ruta.geovalla))
                malos << QString::number(i + 1);
        }
        arreglos << (malos.isEmpty() ? "cambie el tramo " + fuera + " para que no salga de la geovalla"
                     : malos.size() == 1 ? "mueva el waypoint " + malos.first() + " dentro de la geovalla"
                                         : "mueva los waypoints " + Formato::tresPrimeros(malos, ", ") + " dentro de la geovalla");
    }
    if (!hayBateria)
        arreglos << "cambie la batería";
    if (!haySatelites)
        arreglos << "espere a tener más satélites";
    if (!hayEnlace)
        arreglos << "revise el enlace con el dron";
    if (mapa.isEmpty())
        arreglos << "descargue el mapa";
    m_fallidas = arreglos.size();
    if (m_vuelo.enVuelo()) {
        m_consejo = "«Iniciar misión» no está disponible. Ya hay un vuelo en curso: «" + m_vuelo.mision()
                    + "». Termínelo antes de iniciar otro.";
    } else if (arreglos.isEmpty()) {
        m_consejo = "El dron sale en modo MANUAL: lo pilota usted con la emisora.";
    } else if (m_fallidas == 1 && mapa.isEmpty()) {
        m_consejo = "«Iniciar misión» no está disponible hasta que descargue el mapa.";
    } else {
        QString frase = arreglos.takeLast();
        if (!arreglos.isEmpty())
            frase = arreglos.join(", ") + " y " + frase;
        frase[0] = frase[0].toUpper();
        m_consejo = "«Iniciar misión» no está disponible. " + frase + ".";
    }
    m_comprobaciones.poner(filas);
    m_misionId = misionId;
    emit cambiado();
    return true;
}

void Prevuelo::revisar()
{
    // Con el diálogo de confirmar abierto no se toca nada: confirmarInicio lo comprueba otra vez.
    if (m_misionId > 0 && m_resumen.isEmpty())
        evaluar(m_misionId);
}

QString Prevuelo::titulo() const
{
    if (m_vuelo.enVuelo())
        return "Hay un vuelo en curso";
    return m_fallidas == 0 ? QString("Todo superado")
           : m_fallidas == 1 ? QString("Falta 1 comprobación") : QString("Faltan %1 comprobaciones").arg(m_fallidas);
}

QString Prevuelo::motivoNoIniciar() const
{
    if (m_vuelo.enVuelo())
        return "No se puede iniciar: hay un vuelo en curso";
    if (m_misionId == 0)
        return "No se puede iniciar: no hay ninguna misión preparada";
    return m_fallidas == 0   ? QString()
           : m_fallidas == 1 ? QString("No se puede iniciar: falta 1 comprobación")
                             : QString("No se puede iniciar: faltan %1 comprobaciones").arg(m_fallidas);
}

QString Prevuelo::bateriaTexto() const { return Formato::numero(m_bateriaAlVolver, 0) + " %"; }

bool Prevuelo::pedirInicio()
{
    if (!puedeIniciar())
        return fallo("«Iniciar misión» no está disponible.");
    borrarError();
    const QVariantMap m = m_db.filas("SELECT m.nombre, m.ruta_id, d.identificador FROM misiones m"
                                     " JOIN drones d ON d.id = m.dron_id WHERE m.id = ?", {m_misionId}).first();
    const DatosRuta ruta = Rutas::leer(m_db, m["ruta_id"].toInt());
    m_resumen = {{"mision", m["nombre"]}, {"dron", m["identificador"]},
                 {"longitud", Formato::distancia(ruta.longitudConVuelta())}, {"waypoints", ruta.waypoints.size()},
                 {"bateriaAlVolver", m_bateriaAlVolver},
                 {"lineaMision", "Misión: " + m["nombre"].toString() + " · " + m["identificador"].toString()},
                 {"lineaRuta", QString("Ruta: %1 · %2 waypoints").arg(Formato::distancia(ruta.longitudConVuelta()))
                                   .arg(ruta.waypoints.size())},
                 {"lineaBateria", "Batería estimada al volver: " + bateriaTexto()}};
    emit cambiado();
    return true;
}

bool Prevuelo::confirmarInicio()
{
    if (m_resumen.isEmpty())
        return false;
    // Entre los dos pasos ha podido cambiar algo: la batería, el enlace o el acceso.
    if (!evaluar(m_misionId))
        return false;
    if (!puedeIniciar()) {
        m_registro.anotar("Prevuelo", "Media", "Inicio de misión rechazado por la comprobación prevuelo", "Rechazado", true);
        return fallo("«Iniciar misión» no está disponible.");
    }
    if (!m_vuelo.iniciar(m_misionId))
        return fallo(m_vuelo.error());
    m_misionId = 0;
    emit cambiado();
    return true;
}

void Prevuelo::cancelar()
{
    m_resumen.clear();
    emit cambiado();
}
