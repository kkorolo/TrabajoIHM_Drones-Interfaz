// Informes.h · «Generar informe» y «Firmar y exportar» (pantalla 15). PDF con las fotos y JSON.
#ifndef INFORMES_H
#define INFORMES_H

#include "Gestor.h"

#include <QRectF>
#include <QUrl>

class QPainter;

class Informes : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(QVariantMap datos READ datos NOTIFY cambiado)            // nombre, fecha, sector, elementos, ruta, posiciones, clave, vacio
    Q_PROPERTY(ListaDatos *hallazgos READ hallazgos CONSTANT)           // en el orden del informe
    Q_PROPERTY(QVariantList firma READ firma NOTIFY cambiado)
    Q_PROPERTY(QString firmado READ firmado NOTIFY cambiado)            // «Elena · 18-12-2026 10:00». Vacío = sin firmar
    Q_PROPERTY(QString firmadoTexto READ firmadoTexto NOTIFY cambiado)  // «Firmado por Elena · 12:10»
    Q_PROPERTY(QString destino READ destino NOTIFY cambiado)            // dónde se guardará el PDF
    Q_PROPERTY(QString carpeta READ carpeta NOTIFY cambiado)
    Q_PROPERTY(QString motivoNoExportar READ motivoNoExportar NOTIFY cambiado)
    Q_PROPERTY(QString pdf READ pdf NOTIFY cambiado)                    // último exportado
    Q_PROPERTY(QString json READ json NOTIFY cambiado)
    // Por qué no se ha abierto el PDF: titulo, texto, remedio (vacío si no lo hay) e inspeccion. Vacío = sin problema.
    Q_PROPERTY(QVariantMap problema READ problema NOTIFY cambiado)

public:
    Informes(BaseDatos &db, Sesion &sesion, Registro &registro, const QString &carpetaFotos,
             const QString &carpeta, QObject *parent = nullptr);

    Q_INVOKABLE bool preparar(int inspeccionId);
    Q_INVOKABLE bool subir(int hallazgoId);
    Q_INVOKABLE bool bajar(int hallazgoId);
    // Trazos de la caja de firma: lista de trazos y cada uno, lista de puntos {x, y} entre 0 y 1.
    Q_INVOKABLE bool firmar(const QVariantList &trazos);
    Q_INVOKABLE void borrarFirma();
    Q_INVOKABLE bool elegirCarpeta(const QUrl &carpeta);
    Q_INVOKABLE bool exportar();
    Q_INVOKABLE bool abrirInforme(int inspeccionId);   // abre el último PDF con el visor del sistema
    Q_INVOKABLE void cerrarProblema();

    void pasarTiempo(double segundos) { m_desdeAbierto += segundos; }
    void contenidoCambiado(int inspeccionId);          // la firma vale para lo que se firmó, no para lo que cambie

    QVariantMap datos() const { return m_datos; }
    ListaDatos *hallazgos() { return &m_hallazgos; }
    QVariantList firma() const { return m_firma; }
    QString firmado() const;
    QString firmadoTexto() const;
    QString destino() const;
    QString carpeta() const { return m_carpeta; }
    bool puedeExportar() const { return motivoNoExportar().isEmpty(); }
    QString motivoNoExportar() const;
    QString pdf() const { return m_pdf; }
    QString json() const { return m_json; }
    QVariantMap problema() const { return m_problema; }

    // El mapa del PDF: la ruta volada, la casa y los hallazgos.
    static void dibujarMapa(QPainter &p, const QRectF &zona, const QVariantList &ruta, const QList<QVariantMap> &hallazgos);

signals:
    void cambiado();

private:
    void recargar();
    bool mover(int hallazgoId, int pasos);
    bool escribirPdf(const QString &archivo);
    bool escribirJson(const QString &archivo, const QString &pdf);

    QString m_carpetaFotos;
    QString m_carpeta;
    int m_inspeccionId = 0;
    QVariantMap m_datos;
    ListaDatos m_hallazgos;
    int m_abierto = 0;                                 // inspección del último PDF abierto
    double m_desdeAbierto = 0;                         // s desde que se abrió
    QVariantList m_firma;
    QString m_firmadoEn;      // formato de la base
    QString m_pdf;
    QString m_json;
    QVariantMap m_problema;
};

#endif
