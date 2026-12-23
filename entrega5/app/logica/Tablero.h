// Tablero.h · todo lo que se lee en «Vuelo» (F07) y en «Seguir vuelo» (F13), ya escrito con sus unidades.
// Las dos pantallas usan los mismos componentes de QML y este mismo objeto.
//   Piloto: los datos salen de Vuelo y de Alarmas.
//   Inspectora: el dron lo lleva otra ventana de la estación. Cada segundo esa ventana guarda en la base lo que
//   enseña, y esta lo lee. Nunca manda nada al dron.
#ifndef TABLERO_H
#define TABLERO_H

#include "Alarmas.h"
#include "Asistente.h"
#include "Gestor.h"
#include "Vuelo.h"

#include <QUrl>

class Tablero : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(bool hayVuelo READ hayVuelo NOTIFY cambiado)
    Q_PROPERTY(bool siguiendo READ siguiendo NOTIFY cambiado)            // solo lectura (F13)
    Q_PROPERTY(QVariantMap datos READ datos NOTIFY cambiado)             // cambia con cada dato del dron
    Q_PROPERTY(QVariantMap mapa READ mapa NOTIFY mapaCambiado)           // ruta, geovalla, casa… No cambia en vuelo
    Q_PROPERTY(QVariantList trayectoria READ trayectoria NOTIFY trayectoriaCambiada)
    Q_PROPERTY(QVariantMap foto READ foto NOTIFY fotoCambiada)           // F13-F. Vacía = nada que etiquetar
    Q_PROPERTY(QString guardado READ guardado NOTIFY fotoCambiada)       // «Hallazgo guardado · 10:32»

public:
    Tablero(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, Alarmas &alarmas, Asistente &asistente,
            const QString &carpetaFotos, const QString &carpetaMapas, QObject *parent = nullptr);

    Q_INVOKABLE bool seguir(int inspeccionId);      // inspectora
    Q_INVOKABLE void dejarDeSeguir();
    Q_INVOKABLE QString faltaFoto(const QString &elemento, const QString &prioridad) const;
    Q_INVOKABLE bool etiquetarFoto(const QString &elemento, const QString &descripcion, const QString &prioridad);
    Q_INVOKABLE void saltarFoto();                  // «Ahora no»

    // Hay un vuelo de esa inspección en el aire y sus datos son de ahora mismo.
    bool enDirecto(int inspeccionId) const;
    void pasarTiempo(double segundos);

    bool hayVuelo() const { return m_siguiendo > 0 || m_vuelo.enVuelo(); }
    bool siguiendo() const { return m_siguiendo > 0; }
    QVariantMap datos() const { return m_datos; }
    QVariantMap mapa() const { return m_mapa; }
    QVariantList trayectoria() const { return m_siguiendo > 0 ? m_camino : m_vuelo.trayectoria(); }
    QVariantMap foto() const { return m_foto; }
    QString guardado() const { return m_guardado; }

signals:
    void cambiado();
    void mapaCambiado();
    void trayectoriaCambiada();
    void fotoCambiada();
    void seguimientoTerminado();      // el dron ha aterrizado: la inspectora vuelve a la lista

private:
    void escribir();                  // piloto: de Vuelo a m_datos
    void guardar();                   // piloto: de m_datos a la base
    void leer();                      // inspectora: de la base a m_datos
    void leerFoto();

    Vuelo &m_vuelo;
    Alarmas &m_alarmas;
    Asistente &m_asistente;
    QString m_carpetaFotos, m_carpetaMapas;
    QVariantMap m_datos, m_mapa, m_foto;
    QVariantList m_camino;
    QString m_guardado;
    double m_guardadoSegundos = 0;
    int m_vueloMapa = 0;              // de qué vuelo es m_mapa
    int m_siguiendo = 0;              // vuelo que se sigue
    int m_inspeccionId = 0;
    double m_desdeUltima = 0;
};

#endif
