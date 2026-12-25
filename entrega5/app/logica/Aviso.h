// Aviso.h · el aviso que dice por qué no se puede usar un botón deshabilitado, al pulsarlo (D48, fallo 81).
// Hay uno para toda la aplicación. Aquí se decide su texto, sus líneas, dónde sale, cuánto dura y cuándo se quita.
// Lo dibuja AvisoMotivo.qml. El motivo no se decide aquí: llega de la clase que deshabilita el botón.
#ifndef AVISO_H
#define AVISO_H

#include <QObject>
#include <QPointF>
#include <QPointer>
#include <QQuickItem>
#include <QQuickWindow>
#include <QRectF>
#include <QSizeF>

class Aviso : public QObject
{
    Q_OBJECT
    Q_PROPERTY(bool visible READ visible NOTIFY cambiado)
    Q_PROPERTY(QString texto READ texto NOTIFY cambiado)       // ya partido en líneas
    Q_PROPERTY(QRectF caja READ caja NOTIFY cambiado)          // en el diseño de 1920x1080
    Q_PROPERTY(QString pico READ pico NOTIFY cambiado)         // hacia dónde apunta: "abajo", "arriba", "derecha" o "" (sin pico)
    Q_PROPERTY(QPointF punta READ punta NOTIFY cambiado)       // dónde acaba el pico
    Q_PROPERTY(bool conBanda MEMBER m_conBanda NOTIFY cambiado)   // la banda de alarmas se ve: el aviso no la tapa

public:
    static constexpr double SEGUNDOS = 5;
    static constexpr double HUECO = 10;        // px entre el botón y el recuadro
    static constexpr double ANCHO = 392, ANCHO_EN_LINEA = 832;    // máximos. El segundo, en «Vuelo» y en la barra

    // Dónde queda el recuadro. Todo en píxeles del diseño.
    struct Sitio
    {
        QRectF caja;
        QString pico;
        QPointF punta;
    };
    // lugar: "" (regla general), "mando", "panel", "opcion" o "barra".
    // zona: de «mando», hasta dónde puede llegar. De «panel» y «opcion», el panel entero.
    // xFalta: dónde empieza el «Falta: …» que está encima del botón, o -1. El aviso lo tapa entero.
    static Sitio colocar(const QRectF &boton, const QSizeF &tam, const QString &lugar, const QRectF &zona,
                         double xFalta, bool conBanda);
    static QString partir(const QString &texto, double ancho, QSizeF &tam);     // en líneas. Deja en tam el recuadro

    explicit Aviso(QObject *parent = nullptr);

    Q_INVOKABLE void vigilar(QQuickWindow *ventana, QQuickItem *lienzo);
    Q_INVOKABLE void mostrar(QObject *quien, const QString &motivo, const QRectF &boton, const QString &lugar,
                             const QRectF &zona, double xFalta);
    // Ha cambiado el motivo de un botón. Si es el del aviso, cambia el texto y no el tiempo. Vacío: se quita.
    Q_INVOKABLE void cambiar(QObject *quien, const QString &motivo);
    Q_INVOKABLE void quitar();
    // El aviso que ha quitado esta misma pulsación era de «quien». Sirve para que dos clics seguidos no lo quiten.
    Q_INVOKABLE bool eraDe(QObject *quien) const { return m_antes == quien && m_antes; }

    void pasarTiempo(double segundos);

    bool visible() const { return m_quien; }
    QString texto() const { return m_texto; }
    QRectF caja() const { return m_sitio.caja; }
    QString pico() const { return m_sitio.pico; }
    QPointF punta() const { return m_sitio.punta; }

signals:
    void cambiado();

protected:
    bool eventFilter(QObject *objeto, QEvent *evento) override;

private:
    void escribir(const QString &motivo);

    QPointer<QObject> m_quien, m_antes;
    QPointer<QQuickItem> m_lienzo;
    QString m_texto, m_lugar;
    QRectF m_boton, m_zona;
    double m_xFalta = -1;
    Sitio m_sitio;
    bool m_conBanda = false;
    bool m_repite = false;             // la última tecla es una que se mantiene pulsada
    double m_queda = 0;                // s
};

#endif
