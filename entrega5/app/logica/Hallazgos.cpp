#include "Hallazgos.h"

#include "Formato.h"
#include "Geo.h"
#include "Imagenes.h"
#include "Rutas.h"
#include "Umbrales.h"

#include <QFile>

static const QStringList PRIORIDADES = {"Alta", "Media", "Baja"};

QStringList Hallazgos::prioridades() { return PRIORIDADES; }

Hallazgos::Hallazgos(BaseDatos &db, Sesion &sesion, Registro &registro, const QString &carpetaFotos, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_carpetaFotos(carpetaFotos),
      m_lista({"id", "numero", "elemento", "descripcion", "prioridad", "comentario", "latitud", "longitud",
               "posicion", "hora", "horaCorta", "foto", "fotos", "pies", "fotoAnterior", "pieAnterior", "entra"})
{
    connect(&m_db, &BaseDatos::cambio, this, &Hallazgos::recargar);
    connect(&m_sesion, &Sesion::entrada, this, [this] {
        m_inspeccionId = 0;
        m_elegido = 0;
        m_filtro.clear();
        m_nuevo.clear();
        recargar();
    });
}

// ── Lectura ───────────────────────────────────────────────

QList<QVariantMap> Hallazgos::leer(BaseDatos &db, int inspeccionId, const QString &carpetaFotos, const QString &orden)
{
    // Fotos de inspecciones anteriores, para comparar el mismo punto (E3, tabla 4).
    const auto anteriores = db.filas(
        "SELECT h.latitud, h.longitud, f.archivo, i.fecha FROM fotos f JOIN hallazgos h ON h.id = f.hallazgo_id"
        " JOIN inspecciones i ON i.id = h.inspeccion_id"
        " WHERE i.id <> ? AND f.anterior = 0 AND i.fecha <= (SELECT fecha FROM inspecciones WHERE id = ?)"
        " ORDER BY i.fecha DESC, f.id DESC", {inspeccionId, inspeccionId});

    QList<QVariantMap> resultado;
    // «orden» solo puede ser uno de estos dos nombres de columna: no viene de fuera.
    const QString columna = orden == "orden" ? "h.orden" : "h.numero";
    for (QVariantMap f : db.filas("SELECT h.*, i.fecha AS fechaInspeccion FROM hallazgos h"
                                  " JOIN inspecciones i ON i.id = h.inspeccion_id"
                                  " WHERE h.inspeccion_id = ? ORDER BY " + columna, {inspeccionId})) {
        const Punto aqui{f["latitud"].toDouble(), f["longitud"].toDouble()};
        // La foto del hallazgo es de su hora, no de la fecha prevista de la inspección (fallo 35).
        const QString fecha = Formato::deBase(f["hora"].toString()).toString("dd-MM-yyyy");
        QVariantList fotos;
        QStringList pies;         // lo que se lee debajo de cada foto
        const auto propias = db.filas("SELECT archivo, original, ejemplo FROM fotos WHERE hallazgo_id = ? AND anterior = 0"
                                      " ORDER BY id DESC", {f["id"]});
        for (int i = 0; i < propias.size(); ++i) {
            const QVariantMap &foto = propias[i];
            const bool ejemplo = foto["ejemplo"].toBool();
            const QString numero = QString("Foto %1 de %2 · ").arg(propias.size() - i).arg(propias.size());
            fotos.append(QUrl::fromLocalFile(carpetaFotos + "/" + foto["archivo"].toString()));
            pies.append(ejemplo ? (propias.size() > 1 ? numero : QString()) + foto["original"].toString() + " · " + fecha
                                : numero + foto["original"].toString());
        }
        f["fotos"] = fotos;
        f["pies"] = pies;
        f["foto"] = fotos.isEmpty() ? QUrl() : fotos.first().toUrl();
        f["fotoAnterior"] = QUrl();
        f["pieAnterior"] = QString("Sin foto anterior");
        for (const auto &a : anteriores) {
            if (Geo::distancia(aqui, {a["latitud"].toDouble(), a["longitud"].toDouble()}) <= Umbrales::METROS_MISMO_PUNTO) {
                f["fotoAnterior"] = QUrl::fromLocalFile(carpetaFotos + "/" + a["archivo"].toString());
                f["pieAnterior"] = "Revisión anterior · " + Formato::fecha(a["fecha"].toString());
                break;     // van de la más nueva a la más vieja
            }
        }
        // Los datos de ejemplo traen la foto anterior guardada: no hay otra inspección de donde sacarla.
        const auto guardada = db.filas("SELECT archivo, original FROM fotos WHERE hallazgo_id = ? AND anterior = 1 LIMIT 1",
                                       {f["id"]});
        if (f["fotoAnterior"].toUrl().isEmpty() && !guardada.isEmpty()) {
            f["fotoAnterior"] = QUrl::fromLocalFile(carpetaFotos + "/" + guardada.first()["archivo"].toString());
            f["pieAnterior"] = guardada.first()["original"].toString() + " · revisión anterior";
        }
        f["posicion"] = Formato::posicion(aqui.lat, aqui.lon);
        f["horaCorta"] = Formato::hora(f["hora"].toString());
        f["hora"] = Formato::fechaHora(f["hora"].toString());
        resultado.append(f);
    }
    return resultado;
}

// El camino volado entero, hasta la casa, igual que en el histórico (F09-V, fallo 37).
QVariantList Hallazgos::leerRutaVolada(BaseDatos &db, int inspeccionId)
{
    const QVariant vuelo = db.valor("SELECT v.id FROM vuelos v JOIN misiones m ON m.id = v.mision_id"
                                    " WHERE m.inspeccion_id = ? ORDER BY v.id DESC LIMIT 1", {inspeccionId});
    return vuelo.isNull() ? QVariantList() : Rutas::leerTrayectoria(db, vuelo.toInt());
}

QVariantList Hallazgos::leerRutaPrevista(BaseDatos &db, int inspeccionId)
{
    const QVariant ruta = db.valor("SELECT ruta_id FROM misiones WHERE inspeccion_id = ?", {inspeccionId});
    const DatosRuta r = ruta.isNull() ? DatosRuta() : Rutas::leer(db, ruta.toInt());
    return r.waypoints.isEmpty() ? QVariantList() : Geo::aLista(r.waypoints) + QVariantList{Geo::aMapa(r.casa())};
}

void Hallazgos::recargar()
{
    QList<QVariantMap> filas;
    m_titulo.clear();
    m_posiciones.clear();
    m_totales = {{"todas", 0}, {"Alta", 0}, {"Media", 0}, {"Baja", 0}};
    if (m_inspeccionId > 0) {
        const auto i = m_db.filas("SELECT nombre, estado FROM inspecciones WHERE id = ?", {m_inspeccionId});
        if (!i.isEmpty())
            m_titulo = i.first()["nombre"].toString() + " · " + i.first()["estado"].toString();
        filas = leer(m_db, m_inspeccionId, m_carpetaFotos, "numero");
        if (m_rutaVolada.isEmpty())
            m_posiciones = leerRutaPrevista(m_db, m_inspeccionId);
        for (QVariantMap &f : filas) {
            const QString p = f["prioridad"].toString();
            f["entra"] = m_filtro.isEmpty() || p == m_filtro;
            m_totales["todas"] = m_totales["todas"].toInt() + 1;
            m_totales[p] = m_totales[p].toInt() + 1;
            m_posiciones.append(QVariantMap{{"latitud", f["latitud"]}, {"longitud", f["longitud"]}});
        }
    }
    m_lista.poner(filas);
    emit cambiado();
}

bool Hallazgos::abrir(int inspeccionId)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    const QString estado = m_db.valor("SELECT estado FROM inspecciones WHERE id = ?", {inspeccionId}).toString();
    if (estado.isEmpty())
        return fallo("Esa inspección no existe.");
    if (estado == "Pendiente")
        return fallo("La inspección todavía no se ha volado.");
    m_inspeccionId = inspeccionId;
    m_elegido = 0;
    m_filtro.clear();
    m_nuevo.clear();
    m_rutaVolada = leerRutaVolada(m_db, inspeccionId);
    recargar();
    return true;
}

void Hallazgos::filtrar(const QString &prioridad)
{
    m_filtro = PRIORIDADES.contains(prioridad) ? prioridad : QString();
    recargar();
}

bool Hallazgos::existe(int hallazgoId) const
{
    return m_inspeccionId > 0 && m_lista.posicionDe(hallazgoId) >= 0;
}

bool Hallazgos::elegir(int hallazgoId)
{
    if (!existe(hallazgoId))
        return false;
    m_elegido = hallazgoId;
    emit cambiado();
    return true;
}

QVariantMap Hallazgos::elegido() const
{
    return m_lista.fila(m_lista.posicionDe(m_elegido));
}

QVariantList Hallazgos::posiciones() const
{
    QVariantList todas = m_posiciones;
    if (m_nuevo["hayPosicion"].toBool())
        todas.append(QVariantMap{{"latitud", m_nuevo["latitud"]}, {"longitud", m_nuevo["longitud"]}});
    return todas;
}

QString Hallazgos::claveMapa() const
{
    const QString clave = QString("%1·%2").arg(m_inspeccionId).arg(m_lista.cuenta());
    return m_nuevo["posicionDeFoto"].toBool() ? clave + "·" + m_nuevo["archivo"].toString() : clave;
}

QVariantMap Hallazgos::vacio() const
{
    if (m_totales["todas"].toInt() == 0)
        return {{"titulo", "Todavía no hay hallazgos."}, {"texto", "Cree uno con «Nuevo hallazgo desde foto»."}};
    if (!m_filtro.isEmpty() && m_totales[m_filtro].toInt() == 0)
        return {{"titulo", "No hay hallazgos de prioridad " + m_filtro.toLower() + "."},
                {"texto", "Quite el filtro con «Todas» para ver los demás."}};
    return {};
}

// ── Cambios ───────────────────────────────────────────────

bool Hallazgos::cambiarPrioridad(int hallazgoId, const QString &prioridad)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    if (!existe(hallazgoId) || !PRIORIDADES.contains(prioridad))
        return fallo("Falta: prioridad", "prioridad");
    if (m_lista.fila(m_lista.posicionDe(hallazgoId))["prioridad"] == prioridad)
        return true;                         // pulsar la que ya está elegida no cambia nada (fallo 73)
    if (!m_db.ejecutar("UPDATE hallazgos SET prioridad = ? WHERE id = ?", {prioridad, hallazgoId}))
        return fallo("No se ha podido guardar el hallazgo.");
    emit contenidoCambiado(m_inspeccionId);
    m_registro.anotar("Hallazgo", "Información",
                      QString("Prioridad del hallazgo %1 de «%2»")
                          .arg(m_lista.fila(m_lista.posicionDe(hallazgoId))["numero"].toString(), m_titulo),
                      prioridad);
    return true;
}

bool Hallazgos::guardarComentario(int hallazgoId, const QString &texto)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    if (!existe(hallazgoId))
        return fallo("Ese hallazgo no existe.");
    if (!m_db.ejecutar("UPDATE hallazgos SET comentario = ? WHERE id = ?",
                       {texto.isNull() ? QString("") : texto, hallazgoId}))
        return fallo("No se ha podido guardar el comentario.");
    emit contenidoCambiado(m_inspeccionId);
    m_registro.anotar("Hallazgo", "Información",
                      QString("Comentario del hallazgo %1 de «%2»")
                          .arg(m_lista.fila(m_lista.posicionDe(hallazgoId))["numero"].toString(), m_titulo),
                      "Guardado");
    return true;
}

bool Hallazgos::importarFoto(int hallazgoId, const QUrl &archivo)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    if (!existe(hallazgoId))
        return fallo("Ese hallazgo no existe.");
    QString motivo;
    const QString nombre = Imagenes::importar(archivo.toLocalFile(), m_carpetaFotos, motivo);
    if (nombre.isEmpty())
        return fallo(motivo, "foto");
    if (!m_db.ejecutar("INSERT INTO fotos (hallazgo_id, archivo, original, importada_en) VALUES (?,?,?,?)",
                       {hallazgoId, nombre, archivo.fileName(), Formato::ahora()})) {
        borrarFoto(nombre);
        return fallo("No se ha podido guardar la foto.");
    }
    emit contenidoCambiado(m_inspeccionId);
    m_registro.anotar("Hallazgo", "Información", "Foto añadida: " + archivo.fileName(), m_titulo);
    return true;
}

// ── Hallazgo nuevo ────────────────────────────────────────

void Hallazgos::borrarFoto(const QString &nombre)
{
    if (!nombre.isEmpty())
        QFile::remove(m_carpetaFotos + "/" + nombre);
}

bool Hallazgos::elegirFotoNueva(const QUrl &archivo)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    if (m_inspeccionId == 0)
        return fallo("No hay ninguna inspección abierta.");
    QString motivo;
    const QString nombre = Imagenes::importar(archivo.toLocalFile(), m_carpetaFotos, motivo);
    if (nombre.isEmpty())
        return fallo(motivo, "foto");
    borrarFoto(m_nuevo["archivo"].toString());      // por si antes se había elegido otra
    const Imagenes::DatosCamara camara = Imagenes::leerCamara(m_carpetaFotos + "/" + nombre);
    m_nuevo = {{"archivo", nombre}, {"original", archivo.fileName()},
               {"foto", QUrl::fromLocalFile(m_carpetaFotos + "/" + nombre)}, {"hayPosicion", camara.hayPosicion},
               {"posicionDeFoto", camara.hayPosicion},      // no cambia aunque después se ponga otra en el mapa
               {"posicion", camara.hayPosicion ? Formato::posicion(camara.latitud, camara.longitud) + " (de la foto)" : QString()},
               {"latitud", camara.latitud}, {"longitud", camara.longitud},
               {"hora", Formato::aBase(camara.hora.isValid() ? camara.hora : QDateTime::currentDateTime())}};
    if (!camara.hayPosicion)
        fallo("Esta foto no tiene posición. Pulse en el mapa para ponerla.", "posicion");
    emit cambiado();
    return true;
}

bool Hallazgos::ponerPosicionNueva(double latitud, double longitud)
{
    if (m_nuevo.isEmpty() || !Geo::valido(latitud, longitud))
        return false;
    m_nuevo["hayPosicion"] = true;
    m_nuevo["latitud"] = latitud;
    m_nuevo["longitud"] = longitud;
    m_nuevo["posicion"] = Formato::posicion(latitud, longitud);
    borrarError();
    emit cambiado();
    return true;
}

// La lista de fotos va de la más reciente a la más antigua. paso: 1 es la anterior en el tiempo y -1 la siguiente.
QString Hallazgos::motivoNoFoto(int foto, int paso, int cuantas) const
{
    if (paso > 0)
        return foto + 1 < cuantas ? QString() : "No hay fotos más antiguas";
    return foto > 0 ? QString() : "No hay fotos más recientes";
}

QString Hallazgos::faltaNuevo(const QString &elemento, const QString &prioridad) const
{
    QStringList partes;
    if (m_nuevo.isEmpty())
        partes << "foto";
    else if (!m_nuevo["hayPosicion"].toBool())
        partes << "posición";
    if (elemento.trimmed().isEmpty())
        partes << "elemento";
    if (!PRIORIDADES.contains(prioridad))
        partes << "prioridad";
    return Formato::lista(partes);
}

int Hallazgos::insertar(BaseDatos &db, int inspeccionId, const QString &elemento, const QString &descripcion,
                        const QString &prioridad, const QVariantMap &foto)
{
    const int numero = db.valor("SELECT COALESCE(MAX(numero), 0) + 1 FROM hallazgos WHERE inspeccion_id = ?",
                                {inspeccionId}).toInt();
    const int orden = db.valor("SELECT COALESCE(MAX(orden), 0) + 1 FROM hallazgos WHERE inspeccion_id = ?",
                               {inspeccionId}).toInt();
    const bool ejemplo = !foto["rotulo"].toString().isEmpty();
    bool bien = db.empezar();
    bien = bien && db.ejecutar("INSERT INTO hallazgos (inspeccion_id, numero, elemento, descripcion, prioridad,"
                               " latitud, longitud, hora, orden) VALUES (?,?,?,?,?,?,?,?,?)",
                               {inspeccionId, numero, elemento.trimmed(),
                                descripcion.trimmed().isNull() ? QString("") : descripcion.trimmed(), prioridad,
                                foto["latitud"], foto["longitud"], foto["hora"], orden});
    bien = bien && db.ejecutar("INSERT INTO fotos (hallazgo_id, archivo, original, ejemplo, importada_en) VALUES (?,?,?,?,?)",
                               {db.ultimoId(), foto["archivo"], ejemplo ? foto["rotulo"] : foto["original"], ejemplo,
                                Formato::ahora()});
    return db.terminar(bien) ? numero : 0;
}

bool Hallazgos::guardarNuevo(const QString &elemento, const QString &descripcion, const QString &prioridad)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    const QString incompleto = faltaNuevo(elemento, prioridad);
    if (!incompleto.isEmpty())
        return fallo(incompleto);
    const int numero = insertar(m_db, m_inspeccionId, elemento, descripcion, prioridad, m_nuevo);
    if (numero == 0)
        return fallo("No se ha podido guardar el hallazgo.");
    const int id = m_db.valor("SELECT id FROM hallazgos WHERE inspeccion_id = ? AND numero = ?",
                              {m_inspeccionId, numero}).toInt();
    m_nuevo.clear();
    m_elegido = id;
    emit contenidoCambiado(m_inspeccionId);
    m_registro.anotar("Hallazgo", "Información", QString("Hallazgo %1 creado: %2").arg(numero).arg(elemento.trimmed()),
                      prioridad);
    return true;
}

void Hallazgos::cancelarNuevo()
{
    borrarFoto(m_nuevo["archivo"].toString());
    m_nuevo.clear();
    borrarError();
    emit cambiado();
}
