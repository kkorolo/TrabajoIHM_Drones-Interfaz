#include "Alarmas.h"

#include "Formato.h"
#include "Umbrales.h"

#include <algorithm>

const QList<Alarmas::Ficha> &Alarmas::catalogo()
{
    static const QList<Ficha> fichas = {
        {"ALM-01", "Alta", "La batería no alcanza para volver", "Batería restante menor que la necesaria para volver",
         "Aterrizaje lejos del piloto", "Elija dónde aterrizar"},
        {"ALM-03", "Alta", "Sin enlace con el dron", "Pérdida de la comunicación",
         "No se puede mandar. Los datos son obsoletos", "Recupere el enlace. El dron vuelve solo a casa"},
        {"ALM-04", "Alta", "Sin posición GPS", "Pocos satélites o sin señal",
         "El dron puede derivar. «Volver a casa» no está disponible", "Aterrice en la vertical o pase a manual"},
        // En E3, «Dentro de zona prohibida». Desde E4 la geovalla es la zona permitida.
        {"ALM-06", "Alta", "Fuera de la zona permitida", "El dron ha salido de la geovalla",
         "Infracción y riesgo para otras personas", "Elija cómo salir de esta situación"},
        {"ALM-02", "Media", "Batería baja", "Batería por debajo del umbral de seguridad",
         "Poco margen", "Termine pronto o pulse «Volver a casa»"},
        {"ALM-05", "Media", "Viento fuerte", "Viento por encima del límite",
         "El punto de no retorno se adelanta", "Valore «Volver a casa»"},
        {"ALM-08", "Media", "Altitud máxima superada", "Altitud por encima del límite legal",
         "Infracción", "Descienda con la emisora"},
        {"ALM-07", "Baja", "Fuera de la ruta", "Desviación de la ruta planificada",
         "Fotos fuera de posición", "Pulse «Volver a la ruta»"},
    };
    return fichas;
}

Alarmas::Alarmas(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_vuelo(vuelo),
      m_lista({"codigo", "prioridad", "mensaje", "causa", "consecuencia", "accion", "hora", "reconocida",
               "horaReconocida", "puedeReconocer", "motivo", "opcional", "banda", "bandaInspectora", "dato"})
{
    connect(&m_vuelo, &Vuelo::revisado, this, &Alarmas::revisar);
    connect(&m_vuelo, &Vuelo::estadoCambiado, this, &Alarmas::escribir);    // el texto depende de lo que hace el dron
    connect(&m_vuelo, &Vuelo::ordenMandada, this, &Alarmas::ordenMandada);
    connect(&m_vuelo, &Vuelo::terminado, this, &Alarmas::cerrarTodas);
}

QVariantMap Alarmas::ficha(const QString &codigo)
{
    for (const Ficha &f : catalogo()) {
        if (f.codigo == codigo)
            return {{"causa", f.causa}, {"consecuencia", f.consecuencia}, {"accion", f.accion}};
    }
    return {};
}

bool Alarmas::activa(const QString &codigo) const
{
    return std::any_of(m_activas.begin(), m_activas.end(),
                       [&](const Activa &a) { return a.ficha.codigo == codigo; });
}

bool Alarmas::reconocida(const QString &codigo) const
{
    return std::any_of(m_activas.begin(), m_activas.end(),
                       [&](const Activa &a) { return a.ficha.codigo == codigo && !a.reconocida.isEmpty(); });
}

bool Alarmas::decidida(const QString &codigo) const
{
    return std::any_of(m_activas.begin(), m_activas.end(),
                       [&](const Activa &a) { return a.ficha.codigo == codigo && a.decidida; });
}

void Alarmas::decidir(const QString &codigo)
{
    for (Activa &a : m_activas) {
        if (a.ficha.codigo == codigo)
            a.decidida = true;
    }
    ordenar();
}

QStringList Alarmas::altas() const
{
    QStringList codigos;
    for (const Activa &a : m_activas) {
        if (a.ficha.prioridad == "Alta")
            codigos << a.ficha.codigo;
    }
    return codigos;
}

QString Alarmas::sonido() const
{
    // La inspectora ve las alarmas sin sonido (E3, apartado 5).
    if (!m_sesion.puede(Permiso::Pilotar))
        return QString();
    for (const Activa &a : m_activas) {       // van de más a menos grave
        if (a.reconocida.isEmpty() && a.ficha.prioridad != "Baja")
            return a.ficha.prioridad.toLower();
    }
    return QString();
}

// El dato de la telemetría que causa la alarma. Se pinta con el color de su prioridad.
QString Alarmas::datoDe(const QString &codigo)
{
    static const QHash<QString, QString> datos = {
        {"ALM-01", "bateria"}, {"ALM-02", "bateria"}, {"ALM-03", "enlace"}, {"ALM-04", "posicion"},
        {"ALM-06", "posicion"}, {"ALM-07", "posicion"}, {"ALM-08", "altitud"}};
    return datos.value(codigo);      // el viento no tiene tarjeta: se ve en el margen
}

// ── Detección ─────────────────────────────────────────────

Alarmas::Condicion Alarmas::mirar(const QString &codigo) const
{
    auto si = [](bool hay) { return hay ? Condicion::Si : Condicion::No; };
    const EstadoDron estado = m_vuelo.estado();

    if (codigo == "ALM-03")
        return si(m_vuelo.sinEnlace());
    if (m_vuelo.sinEnlace())
        return Condicion::NoSeSabe;           // datos viejos: no se decide con ellos

    if (codigo == "ALM-04")
        return si(!m_vuelo.hayGps());
    if (codigo == "ALM-05")
        return si(m_vuelo.viento() > Umbrales::VIENTO_MAXIMO);
    if (codigo == "ALM-08")
        return si(m_vuelo.altitud() > Umbrales::ALTITUD_MAXIMA);

    // Las dos de batería tienen la misma causa. Se deja solo la más grave (E3: «sin exceso de alarmas»).
    if (codigo == "ALM-02")
        return si(m_vuelo.bateria() < Umbrales::BATERIA_BAJA && !activa("ALM-01"));

    // Desde aquí hace falta la posición.
    if (!m_vuelo.hayGps())
        return Condicion::NoSeSabe;
    if (codigo == "ALM-01")
        return estado == EstadoDron::Aterrizando ? Condicion::NoSeSabe : si(m_vuelo.margen() <= 0);
    if (codigo == "ALM-06")
        return si(!m_vuelo.dentroDeZona());
    if (codigo == "ALM-07") {
        // Volviendo a la ruta, ni salta ni se cierra: se cierra al llegar (D13).
        if (estado == EstadoDron::VolviendoRuta && !activa("ALM-06"))
            return Condicion::NoSeSabe;
        // Volviendo a casa o a un punto de emergencia, el dron deja la ruta a propósito.
        const bool enRuta = estado == EstadoDron::EnVuelo || estado == EstadoDron::Hover;
        // Fuera de la zona también se está fuera de la ruta: se deja solo la más grave.
        return si(enRuta && !activa("ALM-06") && m_vuelo.distanciaRuta() > Umbrales::DESVIACION_RUTA);
    }
    return Condicion::NoSeSabe;
}

void Alarmas::revisar(double segundos)
{
    // En tierra no se abre ninguna alarma nueva, pero las abiertas se siguen mirando y se cierran si el problema
    // acaba. Si el enlace vuelve con el dron ya en tierra, ALM-03 tiene que cerrarse para poder terminar el vuelo.
    const bool enTierra = m_vuelo.aterrizado() || m_vuelo.estado() == EstadoDron::EnTierra;
    const bool haLlegado = m_anterior == EstadoDron::VolviendoRuta && m_vuelo.estado() == EstadoDron::EnVuelo;
    m_anterior = m_vuelo.estado();
    bool cambios = false;
    // El catálogo va de más a menos grave. Así ALM-02 y ALM-07 ya saben si está la que las sustituye.
    for (const Ficha &ficha : catalogo()) {
        const Condicion condicion = mirar(ficha.codigo);
        int posicion = -1;
        for (int i = 0; i < m_activas.size(); ++i) {
            if (m_activas[i].ficha.codigo == ficha.codigo)
                posicion = i;
        }
        if (condicion == Condicion::Si && posicion < 0) {
            if (enTierra)
                continue;
            abrir(ficha);
            cambios = true;
        } else if (condicion == Condicion::Si) {
            m_activas[posicion].sinCondicion = 0;
        } else if (condicion == Condicion::No && posicion >= 0) {
            m_activas[posicion].sinCondicion += segundos;
            const bool sustituida = (ficha.codigo == "ALM-02" && activa("ALM-01"))
                                    || (ficha.codigo == "ALM-07" && activa("ALM-06"));
            // De vuelta en la ruta, ALM-07 se cierra en el momento de llegar (D13).
            const bool enLaRuta = ficha.codigo == "ALM-07" && haLlegado;
            // ALM-06 se cierra en el momento de entrar en la zona, como dice el panel. Así la geovalla roja,
            // la alarma y el botón «Simulando: fuera de la geovalla» cambian a la vez (fallo 13).
            const bool alEntrar = ficha.codigo == "ALM-06";
            if (sustituida || enLaRuta || alEntrar
                || m_activas[posicion].sinCondicion >= Umbrales::SEGUNDOS_PARA_RESOLVER) {
                cerrar(posicion);
                cambios = true;
            }
        }
    }
    // F07-06f y F07-07f: el texto sale al llegar a la ruta, no al entrar en la zona.
    if (haLlegado && !m_cierre.isEmpty() && m_vuelo.ordenEnviada() == "volver a la ruta")
        m_vuelo.ponerNota("de nuevo en la ruta · alarma cerrada " + m_cierre);
    if (m_vuelo.estado() != EstadoDron::VolviendoRuta)
        m_cierre.clear();
    if (cambios)
        ordenar();
    else
        escribir();                          // un mando ha podido dejar de estar disponible
    emit revisadas();
}

void Alarmas::abrir(const Ficha &ficha)
{
    Activa a;
    a.ficha = ficha;
    a.hora = Formato::ahora();
    const bool gps = m_vuelo.hayGps();
    if (m_db.ejecutar("INSERT INTO alarmas (vuelo_id, codigo, prioridad, mensaje, hora, latitud, longitud)"
                      " VALUES (?,?,?,?,?,?,?)",
                      {m_vuelo.vueloId(), ficha.codigo, ficha.prioridad, ficha.mensaje, a.hora,
                       gps ? QVariant(m_vuelo.latitud()) : QVariant(), gps ? QVariant(m_vuelo.longitud()) : QVariant()}))
        a.id = m_db.ultimoId();
    m_activas.append(a);
    m_registro.anotar("Alarma", ficha.prioridad, ficha.mensaje, "Activa", true);
    // Con una alarma alta el dron se para mientras el piloto decide (Kyrylo, E4). Sin enlace no se puede mandar.
    if (ficha.prioridad == "Alta" && ficha.codigo != "ALM-03")
        m_vuelo.hoverAutomatico(ficha.mensaje);
}

void Alarmas::cerrar(int posicion)
{
    const Activa a = m_activas.takeAt(posicion);
    m_db.ejecutar("UPDATE alarmas SET resuelta_en = ? WHERE id = ?", {Formato::ahora(), a.id});
    m_registro.anotar("Alarma", a.ficha.prioridad, a.ficha.mensaje, "Resuelta", true);
    if (a.ficha.codigo == "ALM-06" || a.ficha.codigo == "ALM-07")
        m_cierre = QTime::currentTime().toString("HH:mm");
}

void Alarmas::cerrarTodas()
{
    m_activas.clear();   // Vuelo ya las ha cerrado en la base, junto con el vuelo
    ordenar();
    emit revisadas();
}

// Una alarma se reconoce en un solo sitio. Las altas, en el paso 1 del asistente. Las demás, en la banda o en la lista.
QString Alarmas::motivoNoReconocer(const Activa &alarma) const
{
    if (!alarma.reconocida.isEmpty())
        return "Reconocida " + Formato::hora(alarma.reconocida);
    if (alarma.ficha.prioridad == "Alta")
        return "Se reconoce en el panel";
    const bool altaSinReconocer = std::any_of(m_activas.begin(), m_activas.end(), [](const Activa &a) {
        return a.ficha.prioridad == "Alta" && a.reconocida.isEmpty();
    });
    return altaSinReconocer ? "Primero, la de prioridad alta" : QString();
}

// Primero la prioridad. Si es la misma, la que está sin reconocer (D26).
// Entre dos sin reconocer, la más nueva: es la que todavía no se ha visto (Isaac, fallo 3).
// Entre dos ya reconocidas, la que saltó antes. Si son altas, primero ALM-03 (fallo 44).
void Alarmas::ordenar()
{
    static const QStringList orden = {"Alta", "Media", "Baja"};
    std::stable_sort(m_activas.begin(), m_activas.end(), [](const Activa &a, const Activa &b) {
        const int pa = orden.indexOf(a.ficha.prioridad), pb = orden.indexOf(b.ficha.prioridad);
        const bool ra = !a.reconocida.isEmpty(), rb = !b.reconocida.isEmpty();
        if (pa != pb)
            return pa < pb;
        if (ra != rb)
            return rb;
        // Dos altas ya reconocidas: sin enlace no se puede mandar nada, así que ALM-03 va delante, igual que en
        // el panel del asistente. Así la banda y el panel enseñan la misma alarma (fallo 44).
        if (ra && pa == 0 && (a.ficha.codigo == "ALM-03") != (b.ficha.codigo == "ALM-03"))
            return a.ficha.codigo == "ALM-03";
        // La que ya está decidida va detrás: el panel pide decidir la otra (fallo 56).
        if (ra && a.decidida != b.decidida)
            return b.decidida;
        return ra ? a.id < b.id : a.id > b.id;
    });
    escribir();
    m_vuelo.ponerAlarmaAlta(!altas().isEmpty());
}

// La orden que resuelve una alarma media o baja tiene su mando. ALM-08 no: se baja con la emisora (fallo 68).
QVariantMap Alarmas::mandoDe(const QString &codigo) const
{
    if (codigo == "ALM-07")
        return m_vuelo.mandoRuta();
    return codigo == "ALM-02" || codigo == "ALM-05" ? m_vuelo.mandoCasa() : QVariantMap();
}

// La banda nombra el botón que hay que pulsar. Si no se puede usar, dice otra cosa. Y si el dron ya está en ello,
// lo dice en vez de repetir la petición (fallo 68).
QString Alarmas::consejo(const QString &codigo) const
{
    const QVariantMap mando = mandoDe(codigo);
    if (!mando.isEmpty()) {
        if (m_vuelo.aterrizado())
            return QString();
        if (m_vuelo.mandoAterrizar()["motivo"] == "en curso")
            return "Aterrizando";
        if (mando["motivo"] == "en curso")
            return codigo == "ALM-07" ? "Volviendo a la ruta" : "Volviendo a casa";
    }
    if (mando.isEmpty() || mando["disponible"].toBool())     // las altas no llevan consejo: tienen su panel
        return codigo == "ALM-08" || !mando.isEmpty() ? ficha(codigo)["accion"].toString() : QString();
    return codigo == "ALM-07" ? "Vuelva con la emisora" : codigo == "ALM-02" ? "Valore «Aterrizar ya»" : "Valore aterrizar";
}

void Alarmas::escribir()
{
    const bool alta = !altas().isEmpty();
    QList<QVariantMap> filas;
    for (const Activa &a : m_activas) {
        const QString motivo = motivoNoReconocer(a);
        const QString hora = " · " + Formato::hora(a.hora);
        const QString que = consejo(a.ficha.codigo);
        const QString banda = a.ficha.mensaje + (que.isEmpty() ? QString() : " · " + que) + hora;
        // Reconocer es opcional si hay un mando resaltado que se puede usar: la orden también reconoce (D42).
        const bool opcional = motivo.isEmpty() && !alta && mandoDe(a.ficha.codigo)["disponible"].toBool();
        filas.append({{"codigo", a.ficha.codigo}, {"prioridad", a.ficha.prioridad}, {"mensaje", a.ficha.mensaje},
                      {"causa", a.ficha.causa}, {"consecuencia", a.ficha.consecuencia}, {"accion", a.ficha.accion},
                      {"hora", Formato::hora(a.hora)}, {"reconocida", !a.reconocida.isEmpty()},
                      {"horaReconocida", Formato::hora(a.reconocida)}, {"puedeReconocer", motivo.isEmpty()},
                      {"motivo", motivo}, {"opcional", opcional}, {"banda", banda},
                      {"bandaInspectora", a.ficha.mensaje + " · La atiende el piloto" + hora},
                      {"dato", datoDe(a.ficha.codigo)}});
    }
    const QVariantMap principal = filas.value(0);
    // En la lista caben dos. Las que faltan por reconocer van antes, sin cambiar el orden entre ellas (fallo 85, D51).
    // La banda sigue con la más importante.
    std::stable_partition(filas.begin(), filas.end(), [](const QVariantMap &f) { return !f["reconocida"].toBool(); });
    if (filas == m_lista.filas() && principal == m_principal)
        return;
    m_principal = principal;
    m_lista.poner(filas);
    emit cambiado();
}

// ── Reconocer ─────────────────────────────────────────────
// Reconocer no es resolver (E3): quita el sonido, pero la alarma sigue hasta que acaba el problema.

void Alarmas::apuntarReconocida(Activa &alarma)
{
    alarma.reconocida = Formato::ahora();
    m_db.ejecutar("UPDATE alarmas SET reconocida_en = ?, reconocida_por = ? WHERE id = ?",
                  {alarma.reconocida, m_sesion.nombre(), alarma.id});
    m_registro.anotar("Alarma", alarma.ficha.prioridad, alarma.ficha.mensaje, "Reconocida");
}

// Órdenes que hacen lo que pide la acción de cada alarma media o baja (E3, tabla 5).
// ALM-08 no tiene ninguna: se baja con la emisora.
QStringList Alarmas::ordenesDe(const QString &codigo)
{
    static const QHash<QString, QStringList> ordenes = {
        {"ALM-02", {"volver a casa", "aterrizar aquí"}},     // «Valorar terminar o volver»
        {"ALM-05", {"volver a casa"}},                       // «Valorar volver»
        {"ALM-07", {"volver a la ruta"}}};
    return ordenes.value(codigo);
}

// Quien manda la orden que resuelve la alarma ya la ha visto: se reconoce a la vez (D42, fallo 68).
void Alarmas::ordenMandada(const QString &orden)
{
    bool cambios = false;
    for (Activa &a : m_activas) {
        // Con una alta sin reconocer no se reconoce ninguna otra, igual que con el botón.
        if (!ordenesDe(a.ficha.codigo).contains(orden) || !motivoNoReconocer(a).isEmpty())
            continue;
        apuntarReconocida(a);
        cambios = true;
    }
    if (cambios)
        ordenar();
}

bool Alarmas::reconocer(const QString &codigo)
{
    if (!permitido(Permiso::Pilotar))
        return false;
    for (int i = 0; i < m_activas.size(); ++i) {
        if (m_activas[i].ficha.codigo != codigo)
            continue;
        const QString motivo = motivoNoReconocer(m_activas[i]);
        // Las altas llegan aquí desde el panel (Asistente).
        if (!motivo.isEmpty() && (m_activas[i].ficha.prioridad != "Alta" || !m_activas[i].reconocida.isEmpty()))
            return fallo(motivo);
        apuntarReconocida(m_activas[i]);
        ordenar();
        emit revisadas();
        return true;
    }
    return fallo("Esa alarma ya no está activa.");
}
