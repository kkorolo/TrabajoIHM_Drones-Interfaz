// Mapas.h · «Mapa offline» (F05): elegir la zona, descargarla y saber qué ocupa.
//
// [Por confirmar] No hay fuente de mapas y no está Qt Location. De momento cada tesela se pinta aquí con el terreno
// de ejemplo y se guarda en el disco como si llegara de un servidor. Todo lo demás es real: las teselas que hacen
// falta, lo que ocupan, el espacio libre, el avance y la cancelación.
// Para usar un servidor de verdad se cambia solo guardarTesela().
#ifndef MAPAS_H
#define MAPAS_H

#include "Gestor.h"
#include "Planificador.h"

#include <QTimer>

class Mapas : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(QString estado READ estado NOTIFY cambiado)          // "elegir", "descargando" o "terminada"
    Q_PROPERTY(QVariantMap zona READ zona NOTIFY cambiado)          // norte, sur, este y oeste
    Q_PROPERTY(QStringList niveles READ niveles CONSTANT)           // «Hasta 17»
    Q_PROPERTY(int nivel READ nivel NOTIFY cambiado)                // posición en niveles
    Q_PROPERTY(QString tamano READ tamano NOTIFY cambiado)          // «2,4 × 1,8 km»
    Q_PROPERTY(QString espacio READ espacio NOTIFY cambiado)
    Q_PROPERTY(QString libre READ libre NOTIFY cambiado)
    Q_PROPERTY(QString motivo READ motivo NOTIFY cambiado)          // por qué no se puede descargar. Vacío = se puede
    Q_PROPERTY(QString aviso READ aviso NOTIFY cambiado)
    Q_PROPERTY(double parte READ parte NOTIFY cambiado)             // 0 a 1
    Q_PROPERTY(QString porcentaje READ porcentaje NOTIFY cambiado) // «Descargando… 45 %»
    Q_PROPERTY(QString guardado READ guardado NOTIFY cambiado)     // «Guardado el 17-12-2026. …»
    Q_PROPERTY(QString avance READ avance NOTIFY cambiado)          // «81 de 180 MB»

public:
    Mapas(BaseDatos &db, Sesion &sesion, Registro &registro, Planificador &planificador, const QString &carpeta,
          QObject *parent = nullptr);

    Q_INVOKABLE void preparar();                    // zona inicial: la de la misión, con un margen
    Q_INVOKABLE void ponerZona(double norte, double sur, double este, double oeste);
    Q_INVOKABLE void ponerNivel(int posicion);
    Q_INVOKABLE bool descargar(const QVariantList &tonos);   // tonos: los colores del terreno, de Paleta.qml
    Q_INVOKABLE void cancelar();

    QString estado() const { return m_estado; }
    QVariantMap zona() const;
    QStringList niveles() const;
    int nivel() const { return m_zoom - ZOOM_PRIMERO; }
    QString tamano() const;
    QString espacio() const;
    QString libre() const;
    QString motivo() const;
    QString aviso() const;
    double parte() const { return m_teselas.isEmpty() ? 0 : double(m_hechas) / m_teselas.size(); }
    QString porcentaje() const;
    QString guardado() const;
    QString avance() const;

signals:
    void cambiado();

private:
    struct Tesela { int z, x, y; };
    static constexpr int ZOOM_BASE = 14, ZOOM_PRIMERO = 17, ZOOM_ULTIMO = 19;

    qint64 contar() const;                          // teselas de la zona, en todos los niveles
    QList<Tesela> listar() const;
    bool guardarTesela(const Tesela &t);
    void seguir();
    void borrarCarpeta();

    Planificador &m_planificador;
    QString m_carpeta;
    QString m_estado = "elegir";
    Rectangulo m_zona;
    int m_zoom = 17;
    QTimer m_reloj;
    QList<Tesela> m_teselas;
    QVariantList m_tonos;
    QString m_destino;                              // carpeta de esta descarga
    int m_hechas = 0;
    qint64 m_bytes = 0;
};

#endif
