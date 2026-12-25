#include "Navegacion.h"

namespace {
struct Pestana { QString titulo, pagina; QStringList dentro; };   // dentro: pantallas que se abren desde ella

const QList<Pestana> &pestanasDe(const QString &rol)
{
    static const QList<Pestana> piloto = {
        {"Inicio", "inicio", {"misiones", "misionNueva", "preparar", "mapaOffline", "prevuelo"}},
        {"Vuelo", "vuelo", {}},
        {"Registro de eventos", "registro", {}},
        {"Histórico de vuelos", "vuelos", {"vueloDetalle"}},
    };
    static const QList<Pestana> inspectora = {
        {"Inicio", "inicio", {}},
        {"Inspecciones", "inspecciones", {"inspeccion", "ruta", "seguir", "hallazgos", "informe"}},
        {"Histórico de revisiones", "revisiones", {}},
        {"Registro de eventos", "registro", {}},
    };
    static const QList<Pestana> nadie;
    return rol == "piloto" ? piloto : rol == "inspector" ? inspectora : nadie;
}
}

Navegacion::Navegacion(BaseDatos &db, Sesion &sesion, Registro &registro, Misiones &misiones,
                       Inspecciones &inspecciones, Planificador &planificador, Mapas &mapas, Prevuelo &prevuelo,
                       Vuelo &vuelo, Alarmas &alarmas, Tablero &tablero, Hallazgos &hallazgos, Informes &informes, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_misiones(misiones), m_inspecciones(inspecciones),
      m_planificador(planificador), m_mapas(mapas), m_prevuelo(prevuelo), m_vuelo(vuelo), m_alarmas(alarmas), m_tablero(tablero),
      m_hallazgos(hallazgos), m_informes(informes)
{
    connect(&m_sesion, &Sesion::entrada, this, [this] { poner(m_sesion.usuarioId() > 0 ? "inicio" : "acceso"); });
    connect(&m_vuelo, &Vuelo::terminado, this, [this] { poner("inicio"); });
    connect(&m_vuelo, &Vuelo::estadoCambiado, this, [this] {
        // Al empezar un vuelo se abre «Vuelo» sola.
        const bool empieza = m_vuelo.enVuelo() && !m_volando;
        m_volando = m_vuelo.enVuelo();
        if (empieza && m_sesion.rol() == "piloto")
            poner("vuelo");
        else
            emit cambiada();
    });
    connect(&m_alarmas, &Alarmas::cambiado, this, &Navegacion::cambiada);
    connect(&m_misiones, &Misiones::cambiado, this, &Navegacion::cambiada);
    connect(&m_registro, &Registro::cambiado, this, &Navegacion::cambiada);
    connect(&m_tablero, &Tablero::seguimientoTerminado, this, [this] {
        if (m_pagina == "seguir")
            poner("inspecciones", m_elegida, "El vuelo ha terminado");
    });
}

void Navegacion::poner(const QString &pagina, int elegida, const QString &aviso)
{
    if (m_pagina == "seguir" && pagina != "seguir")
        m_tablero.dejarDeSeguir();
    if (m_pagina == "hallazgos" && pagina != "hallazgos")
        m_hallazgos.cancelarNuevo();
    if (pagina != m_pagina)
        m_antes = m_pagina;
    m_pagina = pagina;
    m_elegida = elegida;
    m_aviso = aviso;
    borrarError();
    emit cambiada();
}

void Navegacion::ir(const QString &pagina)
{
    if (m_sesion.usuarioId() == 0)
        return;
    // Solo a pantallas de su rol. Las que necesitan un dato tienen su propia función.
    for (const Pestana &p : pestanasDe(m_sesion.rol())) {
        if (p.pagina == pagina || (pagina == "misiones" && p.dentro.contains(pagina))) {
            poner(pagina);
            return;
        }
    }
}

void Navegacion::volver()
{
    static const QHash<QString, QString> padres = {
        {"misiones", "inicio"}, {"preparar", "misiones"}, {"mapaOffline", "preparar"}, {"prevuelo", "preparar"},
        {"vueloDetalle", "vuelos"}, {"inspeccion", "inspecciones"}, {"ruta", "inspeccion"}, {"seguir", "inspecciones"},
        {"hallazgos", "inspecciones"}, {"informe", "hallazgos"}};
    if (m_pagina == "misionNueva")
        poner(m_antes == "vuelos" || m_antes == "vueloDetalle" ? "vuelos" : m_antes == "inicio" ? "inicio" : "misiones");
    else if (padres.contains(m_pagina))
        poner(padres[m_pagina], m_elegida);
}

// ── Lo que se lee en la barra ─────────────────────────────

QVariantList Navegacion::pestanas() const
{
    QVariantList lista;
    for (const Pestana &p : pestanasDe(m_sesion.rol())) {
        // «Inicio» solo se marca en su propia pantalla. En las que cuelgan de ella sirve para volver.
        const bool actual = p.pagina == m_pagina || (p.pagina != "inicio" && p.dentro.contains(m_pagina));
        lista.append(QVariantMap{{"titulo", p.titulo}, {"pagina", p.pagina}, {"actual", actual}});
    }
    return lista;
}

QString Navegacion::usuario() const
{
    if (m_sesion.usuarioId() == 0)
        return QString();
    return m_sesion.nombre() + (m_sesion.rol() == "piloto" ? " · Piloto" : " · Inspectora");
}

QString Navegacion::mision() const
{
    if (m_sesion.rol() != "piloto")
        return m_pagina == "seguir" ? "Misión: " + m_tablero.datos()["mision"].toString() : QString();
    if (m_vuelo.enVuelo())
        return "Misión: " + m_vuelo.mision();
    const bool preparando = QStringList{"preparar", "mapaOffline", "prevuelo"}.contains(m_pagina);
    return preparando ? "Misión: " + m_planificador.nombre() : QString("Sin misión activa");
}

QString Navegacion::conAlarma(const QString &principio) const
{
    return m_sesion.rol() != "piloto" || m_alarmas.altas().isEmpty() ? QString()
                                                                    : principio + ": hay una alarma de prioridad alta";
}

// Lo que lleva escrito el botón. Sale del mismo dato que el aviso, para que digan lo mismo (fallo 83).
QString Navegacion::porAlarma() const { return conAlarma("").isEmpty() ? QString() : QString("\n(alarma alta)"); }

QString Navegacion::motivoNoExportar() const
{
    const QString alarma = conAlarma("No se puede exportar");
    return alarma.isEmpty() && m_registro.vacio()["vacia"].toBool() ? "No se puede exportar: la lista está vacía" : alarma;
}

QVariantMap Navegacion::inicio() const
{
    if (m_sesion.rol() != "piloto")
        return {};
    QVariantMap r = {{"cabecera", "Misión activa"}, {"enVuelo", m_vuelo.enVuelo()},
                     {"motivoElegir", conAlarma("No se puede elegir otra misión")},
                     {"motivoCrear", conAlarma("No se puede crear una misión")}};
    if (m_vuelo.enVuelo()) {
        const QVariantMap mision = m_misiones.ficha(m_vuelo.misionId());
        const DatosRuta &ruta = m_vuelo.datosRuta();
        const bool enTierra = m_vuelo.aterrizado();
        r["titulo"] = m_vuelo.mision() + (!enTierra ? " · En curso"
                                          : m_vuelo.rutaTerminada() ? " · Completada · dron en tierra"
                                                                    : " · Interrumpida · dron en tierra");
        QStringList partes;
        if (!mision["descripcion"].toString().isEmpty())
            partes << mision["descripcion"].toString();
        partes << QString("%1 waypoints").arg(ruta.waypoints.size());
        QStringList nombres;
        for (const PuntoEmergencia &e : ruta.emergencias)
            nombres << e.nombre;
        partes << (nombres.size() == 1 ? "Punto de emergencia " + nombres.first()
                                       : "Puntos de emergencia " + nombres.mid(0, nombres.size() - 1).join(", ")
                                             + " y " + nombres.last());
        r["descripcion"] = partes.join(". ") + ".";
        const QString caduca = mision["caduca"].toString();
        r["nota"] = caduca.isEmpty() ? QString() : "Acceso hasta el " + caduca;
        return r;
    }
    const QVariantMap nueva = m_misiones.siguiente();
    if (nueva.isEmpty()) {
        r["titulo"] = "No tiene ninguna misión activa";
        r["nota"] = "Elija una misión o cree una nueva.";
        return r;
    }
    r["cabecera"] = "Misión nueva";
    r["titulo"] = nueva["nombre"].toString() + " · " + nueva["estado"].toString();
    r["nota"] = nueva["accesoDe"].toString() + " · Inspectora le ha dado acceso hasta el " + nueva["caduca"].toString() + ".";
    return r;
}

// ── Piloto ────────────────────────────────────────────────

bool Navegacion::nuevaMision()
{
    // En vuelo se puede planificar otra misión, pero no con una alarma alta sin resolver (F02-A).
    if (!m_alarmas.altas().isEmpty())
        return fallo("El dron está en vuelo con una alarma.");
    if (!permitido(Permiso::Pilotar) || !m_planificador.nuevaRuta())
        return false;
    poner("misionNueva");
    return true;
}

bool Navegacion::abrirMision(int id)
{
    if (m_vuelo.enVuelo() && m_vuelo.misionId() == id) {
        poner("vuelo");
        return true;
    }
    if (!m_planificador.abrirMision(id))
        return fallo(m_planificador.error());
    poner("preparar", id);
    return true;
}

void Navegacion::misionGuardada(int id, bool preparar)
{
    if (preparar)
        abrirMision(id);
    else
        poner("misiones", id, "Misión guardada. Ábrala para prepararla");
}

bool Navegacion::reutilizarRuta(int rutaId)
{
    if (!nuevaMision())
        return false;
    if (!m_planificador.cargarRuta(rutaId))
        return fallo(m_planificador.error());
    return true;
}

void Navegacion::verVuelo(int id)
{
    if (motivoNoVerVuelo().isEmpty())
        poner("vueloDetalle", id);
}

void Navegacion::abrirMapaOffline()
{
    if (m_planificador.misionId() == 0)
        return;
    m_mapas.preparar();
    poner("mapaOffline", m_elegida);
}

bool Navegacion::comprobarPrevuelo()
{
    if (!m_prevuelo.comprobar(m_planificador.misionId()))
        return fallo(m_prevuelo.error());
    poner("prevuelo", m_elegida);
    return true;
}

// ── Inspectora ────────────────────────────────────────────

QString Navegacion::titulo() const
{
    return m_elegida > 0 ? m_inspecciones.datos(m_elegida)["nombre"].toString() + " · Pendiente" : QString("Nueva inspección");
}

bool Navegacion::nuevaInspeccion()
{
    if (!permitido(Permiso::GestionarInspecciones) || !m_planificador.nuevaRuta())
        return false;
    m_borrador.clear();
    poner("inspeccion");
    return true;
}

bool Navegacion::abrirInspeccion(int id)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    const auto filas = m_db.filas("SELECT nombre, estado, fecha, sector, elementos FROM inspecciones WHERE id = ?", {id});
    if (filas.isEmpty())
        return fallo("Esa inspección no existe.");
    if (filas.first()["estado"] == "Pendiente") {
        if (!m_planificador.abrirInspeccion(id))
            return fallo(m_planificador.error());
        m_borrador = m_inspecciones.datos(id);
        poner("inspeccion", id);
        return true;
    }
    if (m_tablero.enDirecto(id) && m_tablero.seguir(id)) {
        poner("seguir", id);
        return true;
    }
    if (!m_hallazgos.abrir(id))
        return fallo(m_hallazgos.error());
    poner("hallazgos", id);
    return true;
}

bool Navegacion::guardarInspeccion(const QVariantMap &datos)
{
    const QString nombre = datos["nombre"].toString(), sector = datos["sector"].toString(),
                  fecha = datos["fecha"].toString(), elementos = datos["elementos"].toString();
    // Primero se miran los datos. Si algo está mal, no se guarda ni la ruta.
    if (!m_inspecciones.comprobar(m_elegida, nombre, sector, fecha))
        return fallo(m_inspecciones.error(), m_inspecciones.campoError());
    if (!m_planificador.guardar(nombre))
        return fallo(m_planificador.error(), "ruta");
    const int ruta = m_planificador.rutaId();
    const int id = m_elegida == 0 ? m_inspecciones.crear(nombre, sector, fecha, elementos, ruta)
                   : m_inspecciones.editar(m_elegida, nombre, sector, fecha, elementos, ruta) ? m_elegida : 0;
    if (id == 0)
        return fallo(m_inspecciones.error(), m_inspecciones.campoError());
    // [Por confirmar] El diseño no enseña ningún aviso al guardar: vuelve a la lista con la fila elegida (F11-N).
    poner("inspecciones", id);
    return true;
}

void Navegacion::editarRuta(const QVariantMap &borrador)
{
    m_borrador = borrador;
    m_planificador.empezarEdicion();
    poner("ruta", m_elegida);
}

void Navegacion::rutaEditada(bool guardar)
{
    if (!guardar)
        m_planificador.descartarEdicion();
    poner("inspeccion", m_elegida);
}

void Navegacion::accesoDado(const QString &aviso, int inspeccionId) { poner("inspecciones", inspeccionId, aviso); }

bool Navegacion::generarInforme(int inspeccionId)
{
    if (!m_informes.preparar(inspeccionId))
        return fallo(m_informes.error());
    poner("informe", inspeccionId);
    return true;
}
