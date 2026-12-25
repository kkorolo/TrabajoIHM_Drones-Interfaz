#include "Informes.h"

#include "Formato.h"
#include "Hallazgos.h"
#include "Umbrales.h"

#include <QDesktopServices>
#include <QDir>
#include <QFileInfo>
#include <QImageReader>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QPageSize>
#include <QPainter>
#include <QPdfWriter>
#include <QSaveFile>
#include <QtMath>

Informes::Informes(BaseDatos &db, Sesion &sesion, Registro &registro, const QString &carpetaFotos,
                   const QString &carpeta, QObject *parent)
    : Gestor(db, sesion, registro, parent), m_carpetaFotos(carpetaFotos), m_carpeta(carpeta),
      m_hallazgos({"id", "numero", "elemento", "descripcion", "prioridad", "comentario", "posicion", "hora", "foto", "fotos",
                   "titulo", "detalle", "pies", "latitud", "longitud", "motivoNoSubir", "motivoNoBajar"})
{
    connect(&m_db, &BaseDatos::cambio, this, &Informes::recargar);
    connect(&m_sesion, &Sesion::entrada, this, [this] {
        m_inspeccionId = 0;
        m_firma.clear();
        m_firmadoEn.clear();
        m_pdf.clear();
        m_json.clear();
        recargar();
    });
}

void Informes::recargar()
{
    QList<QVariantMap> filas;
    m_datos.clear();
    if (m_inspeccionId > 0) {
        const auto i = m_db.filas("SELECT nombre, fecha, sector, elementos FROM inspecciones WHERE id = ?", {m_inspeccionId});
        if (!i.isEmpty()) {
            m_datos = i.first();
            m_datos["fecha"] = Formato::fecha(m_datos["fecha"].toString());
            m_datos["cabecera"] = "Fecha: " + m_datos["fecha"].toString() + " · Inspectora: " + m_sesion.nombre();
            m_datos["ruta"] = Hallazgos::leerRutaVolada(m_db, m_inspeccionId);
        }
        filas = Hallazgos::leer(m_db, m_inspeccionId, m_carpetaFotos, "orden");
        QVariantList posiciones;       // el mapa de la vista previa las encuadra todas (fallo 52)
        for (int k = 0; k < filas.size(); ++k) {
            QVariantMap &h = filas[k];
            posiciones.append(QVariantMap{{"latitud", h["latitud"]}, {"longitud", h["longitud"]}});
            const QString descripcion = h["descripcion"].toString();
            h["titulo"] = h["elemento"].toString() + (descripcion.isEmpty() ? "" : " · " + descripcion);
            QStringList partes = {h["posicion"].toString(), "Prioridad " + h["prioridad"].toString().toLower()};
            const QStringList pies = h["pies"].toStringList();
            if (!pies.isEmpty())
                partes << pies.first();
            h["detalle"] = partes.join(" · ");
            filas[k]["motivoNoSubir"] = k > 0 ? QString() : QString("Ya es el primero");
            filas[k]["motivoNoBajar"] = k + 1 < filas.size() ? QString() : QString("Ya es el último");
        }
        if (m_datos["ruta"].toList().isEmpty())
            posiciones += Hallazgos::leerRutaPrevista(m_db, m_inspeccionId);
        m_datos["posiciones"] = posiciones;
        // Al cambiar, el mapa se encuadra otra vez: ha entrado un hallazgo, quizá desde otra ventana (fallo 61).
        m_datos["clave"] = QString("%1·%2").arg(m_inspeccionId).arg(filas.size());
        if (filas.isEmpty())
            m_datos["vacio"] = "Este informe no tiene hallazgos. Para añadirlos, pulse «Volver a la revisión».";
    }
    m_hallazgos.poner(filas);
    emit cambiado();
}

bool Informes::preparar(int inspeccionId)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    const QString estado = m_db.valor("SELECT estado FROM inspecciones WHERE id = ?", {inspeccionId}).toString();
    if (estado.isEmpty())
        return fallo("Esa inspección no existe.");
    if (estado == "Pendiente")
        return fallo("La inspección todavía no se ha volado.");
    m_inspeccionId = inspeccionId;
    m_firma.clear();
    m_firmadoEn.clear();
    m_pdf.clear();
    m_json.clear();
    recargar();
    return true;
}

// ── Orden ─────────────────────────────────────────────────

bool Informes::subir(int hallazgoId) { return mover(hallazgoId, -1); }
bool Informes::bajar(int hallazgoId) { return mover(hallazgoId, 1); }

bool Informes::mover(int hallazgoId, int pasos)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    const int aqui = m_hallazgos.posicionDe(hallazgoId), otro = aqui + pasos;
    if (aqui < 0 || otro < 0 || otro >= m_hallazgos.cuenta())
        return false;
    const QVariantMap a = m_hallazgos.fila(aqui), b = m_hallazgos.fila(otro);
    bool bien = m_db.empezar();
    bien = bien && m_db.ejecutar("UPDATE hallazgos SET orden = ? WHERE id = ?", {b["orden"], a["id"]});
    bien = bien && m_db.ejecutar("UPDATE hallazgos SET orden = ? WHERE id = ?", {a["orden"], b["id"]});
    if (!m_db.terminar(bien))
        return fallo("No se ha podido cambiar el orden.");
    contenidoCambiado(m_inspeccionId);
    recargar();
    return true;
}

// ── Firma y carpeta ───────────────────────────────────────

void Informes::contenidoCambiado(int inspeccionId)
{
    if (inspeccionId == m_inspeccionId)
        borrarFirma();
}

bool Informes::firmar(const QVariantList &trazos)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    if (m_inspeccionId == 0)
        return fallo("No hay ningún informe preparado.");
    QVariantList buenos;
    for (const QVariant &trazo : trazos) {
        QVariantList puntos;
        for (const QVariant &p : trazo.toList()) {
            const QVariantMap m = p.toMap();
            puntos.append(QVariantMap{{"x", qBound(0.0, m["x"].toDouble(), 1.0)}, {"y", qBound(0.0, m["y"].toDouble(), 1.0)}});
        }
        if (puntos.size() >= 2)      // un punto suelto es un toque, no un trazo
            buenos.append(QVariant(puntos));
    }
    if (buenos.isEmpty())
        return fallo("Firme el informe para exportarlo", "firma");
    m_firma = buenos;
    m_firmadoEn = Formato::ahora();
    emit cambiado();
    return true;
}

void Informes::borrarFirma()
{
    m_firma.clear();
    m_firmadoEn.clear();
    emit cambiado();
}

QString Informes::firmado() const
{
    return m_firma.isEmpty() ? QString() : m_sesion.nombre() + " · " + Formato::fechaHora(m_firmadoEn);
}

QString Informes::firmadoTexto() const
{
    return m_firma.isEmpty() ? QString() : "Firmado por " + m_sesion.nombre() + " · " + Formato::hora(m_firmadoEn);
}

QString Informes::destino() const
{
    return m_inspeccionId == 0 ? QString() : Formato::rutaLibre(m_carpeta + "/" + Formato::nombreArchivo(m_datos["nombre"].toString()) + ".pdf");
}

QString Informes::motivoNoExportar() const
{
    if (m_inspeccionId == 0)
        return "No hay ningún informe preparado";
    return m_firma.isEmpty() ? "Firme el informe para exportarlo" : "";
}

bool Informes::elegirCarpeta(const QUrl &carpeta)
{
    const QFileInfo info(carpeta.toLocalFile());
    if (!info.isDir() || !info.isWritable())
        return fallo("No se puede guardar en esa carpeta. Elija otra.", "carpeta");
    m_carpeta = info.absoluteFilePath();
    borrarError();
    emit cambiado();
    return true;
}

// ── Exportar ──────────────────────────────────────────────

bool Informes::exportar()
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    if (!puedeExportar())
        return fallo(motivoNoExportar(), "firma");
    QDir().mkpath(m_carpeta);
    const QString pdf = destino();
    // El JSON se llama igual que el PDF. Si ya hubiera uno con ese nombre, no se pisa.
    const QString json = Formato::rutaLibre(QFileInfo(pdf).path() + "/" + QFileInfo(pdf).completeBaseName() + ".json");
    const bool bien = escribirPdf(pdf) && escribirJson(json, pdf)
                      && m_db.ejecutar("INSERT INTO informes (inspeccion_id, firmado_por, firmado_en, exportado_en,"
                                       " pdf, json) VALUES (?,?,?,?,?,?)",
                                       {m_inspeccionId, m_sesion.nombre(), m_firmadoEn, Formato::ahora(), pdf, json});
    if (!bien) {
        // O salen los dos archivos y el apunte en la base, o no queda ninguno.
        QFile::remove(pdf);
        QFile::remove(json);
        return fallo("No se puede guardar en esa carpeta. Elija otra.", "carpeta");
    }
    m_pdf = pdf;
    m_json = json;
    m_registro.anotar("Informe", "Información", "Informe exportado: " + m_datos["nombre"].toString(), pdf);
    return true;
}

bool Informes::escribirJson(const QString &archivo, const QString &pdf)
{
    QJsonArray lista;
    for (const QVariantMap &h : m_hallazgos.filas()) {
        QJsonArray fotos;
        for (const QVariant &foto : h["fotos"].toList())
            fotos.append(foto.toUrl().toLocalFile());
        lista.append(QJsonObject{{"numero", h["numero"].toInt()}, {"elemento", h["elemento"].toString()},
                                 {"descripcion", h["descripcion"].toString()}, {"prioridad", h["prioridad"].toString()},
                                 {"comentario", h["comentario"].toString()}, {"latitud", h["latitud"].toDouble()},
                                 {"longitud", h["longitud"].toDouble()}, {"hora", h["hora"].toString()},
                                 {"fotos", fotos}});
    }
    const QJsonObject raiz{{"inspeccion", m_datos["nombre"].toString()}, {"fecha", m_datos["fecha"].toString()},
                           {"sector", m_datos["sector"].toString()}, {"elementos", m_datos["elementos"].toString()},
                           {"firmadoPor", m_sesion.nombre()}, {"firmadoEn", m_firmadoEn},
                           {"pdf", QFileInfo(pdf).fileName()}, {"hallazgos", lista}};
    QSaveFile f(archivo);
    const QByteArray datos = QJsonDocument(raiz).toJson();
    return f.open(QIODevice::WriteOnly) && f.write(datos) == datos.size() && f.commit();
}

// Dibuja la ruta volada y los hallazgos dentro del rectángulo, sin deformar.
void Informes::dibujarMapa(QPainter &p, const QRectF &zona, const QVariantList &ruta, const QList<QVariantMap> &hallazgos)
{
    p.setPen(QPen(Qt::black, 2));
    p.drawRect(zona);
    QList<QPointF> puntos;
    for (const QVariant &v : ruta)
        puntos.append({v.toMap()["longitud"].toDouble(), v.toMap()["latitud"].toDouble()});
    const int deRuta = puntos.size();
    for (const QVariantMap &h : hallazgos)
        puntos.append({h["longitud"].toDouble(), h["latitud"].toDouble()});
    if (puntos.isEmpty())
        return;
    double oeste = puntos[0].x(), este = oeste, sur = puntos[0].y(), norte = sur;
    for (const QPointF &q : std::as_const(puntos)) {
        oeste = qMin(oeste, q.x());
        este = qMax(este, q.x());
        sur = qMin(sur, q.y());
        norte = qMax(norte, q.y());
    }
    const double achatar = qCos(qDegreesToRadians((norte + sur) / 2));   // un grado de longitud mide menos
    const QRectF dentro = zona.adjusted(40, 40, -40, -40);
    const double escala = qMin(dentro.width() / qMax((este - oeste) * achatar, 1e-6),
                               dentro.height() / qMax(norte - sur, 1e-6));
    auto pasar = [&](const QPointF &q) {
        return QPointF(dentro.center().x() + (q.x() - (este + oeste) / 2) * achatar * escala,
                       dentro.center().y() - (q.y() - (norte + sur) / 2) * escala);
    };
    p.setPen(QPen(Qt::darkGray, 4));
    for (int i = 1; i < deRuta; ++i)
        p.drawLine(pasar(puntos[i - 1]), pasar(puntos[i]));
    if (deRuta > 0) {                        // la casa: el primer punto de lo volado (fallo 76)
        p.save();
        QFont letra = p.font();
        letra.setPixelSize(20);
        letra.setWeight(QFont::DemiBold);
        p.setFont(letra);
        p.setPen(QPen(Qt::black, 3));
        p.setBrush(Qt::white);
        const QRectF circulo(pasar(puntos[0]) - QPointF(20, 20), QSizeF(40, 40));
        p.drawEllipse(circulo);
        p.drawText(circulo, Qt::AlignCenter, "H");
        p.restore();
    }
    p.setPen(QPen(Qt::black, 2));
    for (int i = 0; i < hallazgos.size(); ++i) {
        const QRectF circulo(pasar(puntos[deRuta + i]) - QPointF(17, 17), QSizeF(34, 34));
        p.setBrush(Qt::white);
        p.drawEllipse(circulo);
        p.drawText(circulo, Qt::AlignCenter, hallazgos[i]["numero"].toString());
    }
    p.setBrush(Qt::NoBrush);
}

static void dibujarFoto(QPainter &p, const QRectF &marco, const QString &archivo)
{
    QImageReader lector(archivo);
    lector.setAutoTransform(true);      // respeta el giro que guarda la cámara
    const QImage foto = archivo.isEmpty() ? QImage() : lector.read();
    if (foto.isNull()) {
        p.setPen(QPen(Qt::darkGray, 1));
        p.drawRect(marco);
        p.setPen(Qt::black);
        p.drawText(marco, Qt::AlignCenter, "Sin foto");
        return;
    }
    // Se reduce al doble del tamaño en el papel: se ve bien y el PDF no pesa de más.
    const QImage reducida = foto.scaled((marco.size() * 2).toSize(), Qt::KeepAspectRatio, Qt::SmoothTransformation);
    const QSizeF t = QSizeF(reducida.size()) / 2;
    p.drawImage(QRectF(marco.center() - QPointF(t.width() / 2, t.height() / 2), t), reducida);
}

bool Informes::escribirPdf(const QString &archivo)
{
    QPdfWriter escritor(archivo);
    escritor.setPageSize(QPageSize(QPageSize::A4));
    escritor.setPageMargins(QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter);
    escritor.setResolution(150);            // puntos por pulgada: 1 mm son unos 6 puntos
    escritor.setTitle("Informe · " + m_datos["nombre"].toString());
    QPainter p;
    if (!p.begin(&escritor))
        return false;
    const double ancho = escritor.width(), alto = escritor.height();
    double y = 0;
    bool bien = true;

    // Escribe un texto que puede ocupar varias líneas y baja la «y» lo que ocupe.
    auto escribir = [&](const QString &texto, double x, double anchoTexto, int puntos, bool negrita = false) {
        QFont letra("Helvetica", puntos);
        letra.setBold(negrita);
        p.setFont(letra);
        QRectF ocupado;
        p.drawText(QRectF(x, y, anchoTexto, alto), Qt::TextWordWrap, texto, &ocupado);
        y += ocupado.height() + 6;
    };
    auto pasarPagina = [&](double hace) {   // página nueva si no cabe lo siguiente
        if (y + hace > alto) {
            bien = escritor.newPage() && bien;
            y = 0;
        }
    };

    p.setPen(Qt::black);
    escribir("Informe de inspección", 0, ancho, 20, true);
    escribir(m_datos["nombre"].toString(), 0, ancho, 16, true);
    escribir("Fecha: " + m_datos["fecha"].toString() + " · Sector: " + m_datos["sector"].toString(), 0, ancho, 11);
    if (!m_datos["elementos"].toString().isEmpty())
        escribir("Elementos revisados: " + m_datos["elementos"].toString(), 0, ancho, 11);
    escribir("Hallazgos: " + QString::number(m_hallazgos.cuenta()), 0, ancho, 11);
    y += 10;
    QFont pequena("Helvetica", 8);
    p.setFont(pequena);
    dibujarMapa(p, QRectF(0, y, ancho, 560), Hallazgos::leerRutaVolada(m_db, m_inspeccionId), m_hallazgos.filas());
    y += 580;

    for (int i = 0; i < m_hallazgos.cuenta(); ++i) {
        const QVariantMap h = m_hallazgos.fila(i);
        constexpr double LADO = 300;
        // Se mide el comentario antes de dibujar, para no cortar un hallazgo entre dos páginas.
        p.setFont(QFont("Helvetica", 10));
        const double altoComentario = p.boundingRect(QRectF(0, 0, ancho - LADO - 20, alto), Qt::TextWordWrap,
                                                     h["comentario"].toString()).height();
        // Las demás fotos van debajo, de tres en tres. Se cuentan también: una foto no pasa sola a la página
        // siguiente, sin su hallazgo (fallo 38). Si el hallazgo entero no cabe en una página, se corta entre filas.
        const QVariantList fotos = h["fotos"].toList();
        const double lado = (ancho - 40) / 3;
        const int filas = (qMax(0, int(fotos.size()) - 1) + 2) / 3;
        pasarPagina(qMin(qMax(LADO, 200 + altoComentario) + 20 + filas * (lado * 0.75 + 20), alto));
        const double arriba = y;
        const QRectF marco(0, arriba, LADO, LADO * 0.75);
        dibujarFoto(p, marco, fotos.isEmpty() ? QString() : fotos.first().toUrl().toLocalFile());
        const double x = LADO + 20, w = ancho - x;
        escribir(QString("%1. %2").arg(i + 1).arg(h["elemento"].toString()), x, w, 13, true);
        escribir(QString("Hallazgo %1 · Prioridad: %2").arg(h["numero"].toString(), h["prioridad"].toString()), x, w, 10);
        if (!h["descripcion"].toString().isEmpty())
            escribir(h["descripcion"].toString(), x, w, 10);
        escribir("Coordenadas: " + QString::number(h["latitud"].toDouble(), 'f', 6) + ", "
                     + QString::number(h["longitud"].toDouble(), 'f', 6) + " · " + h["hora"].toString(), x, w, 10);
        if (!h["comentario"].toString().isEmpty())
            escribir(h["comentario"].toString(), x, w, 10);
        y = qMax(y, arriba + marco.height()) + 20;
        for (int k = 1; k < fotos.size(); ++k) {
            const int columna = (k - 1) % 3;
            if (columna == 0)
                pasarPagina(lado * 0.75 + 20);
            dibujarFoto(p, QRectF(columna * (lado + 20), y, lado, lado * 0.75), fotos[k].toUrl().toLocalFile());
            if (columna == 2 || k + 1 == fotos.size())
                y += lado * 0.75 + 20;
        }
    }

    pasarPagina(260);
    escribir("Firmado por " + firmado(), 0, ancho, 11, true);
    const QRectF caja(0, y, 420, 180);
    p.setPen(QPen(Qt::darkGray, 1));
    p.drawRect(caja);
    p.setPen(QPen(Qt::black, 3));
    for (const QVariant &trazo : std::as_const(m_firma)) {
        QPolygonF linea;
        for (const QVariant &v : trazo.toList())
            linea << caja.topLeft() + QPointF(v.toMap()["x"].toDouble() * caja.width(), v.toMap()["y"].toDouble() * caja.height());
        p.drawPolyline(linea);
    }
    return p.end() && bien && QFileInfo(archivo).size() > 0;
}

bool Informes::abrirInforme(int inspeccionId)
{
    if (!permitido(Permiso::GestionarInspecciones))
        return false;
    // El segundo clic de un doble clic no lo abre otra vez (fallo 87, D34).
    if (inspeccionId == m_abierto && m_desdeAbierto < Umbrales::SEGUNDOS_DOBLE_PULSACION)
        return true;
    const QString pdf = m_db.valor("SELECT pdf FROM informes WHERE inspeccion_id = ? ORDER BY id DESC LIMIT 1",
                                   {inspeccionId}).toString();
    if (pdf.isEmpty())
        return fallo("Esa inspección todavía no tiene informe.");
    if (!QFileInfo(pdf).isFile()) {                          // borrado, movido o en un disco que ya no está
        m_problema = {{"titulo", "No se encuentra el informe"},
                      {"texto", "El archivo no está en " + pdf + ". Puede que se haya movido o borrado."},
                      {"remedio", "Para hacerlo otra vez, vaya a la inspección y pulse «Generar informe»."},
                      {"inspeccion", inspeccionId}};
    } else if (!QDesktopServices::openUrl(QUrl::fromLocalFile(pdf))) {
        m_problema = {{"titulo", "No se puede abrir el informe"},
                      {"texto", "Este ordenador no tiene ningún programa para abrir el PDF. El archivo está en " + pdf + "."},
                      {"remedio", ""}, {"inspeccion", inspeccionId}};
    } else {
        m_abierto = inspeccionId;
        m_desdeAbierto = 0;
        cerrarProblema();
        return true;
    }
    emit cambiado();
    return false;
}

void Informes::cerrarProblema()
{
    if (m_problema.isEmpty())
        return;
    m_problema.clear();
    emit cambiado();
}
