// Navegacion.h · qué pantalla se ve y a cuáles se puede ir. Sustituye a Nav.qml del prototipo de la entrega 4.
// El QML solo carga la pantalla que diga «pagina».
#ifndef NAVEGACION_H
#define NAVEGACION_H

#include "Alarmas.h"
#include "Hallazgos.h"
#include "Informes.h"
#include "Inspecciones.h"
#include "Mapas.h"
#include "Misiones.h"
#include "Planificador.h"
#include "Prevuelo.h"
#include "Tablero.h"
#include "Umbrales.h"

class Navegacion : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(QString pagina READ pagina NOTIFY cambiada)
    Q_PROPERTY(int elegida READ elegida NOTIFY cambiada)               // id de lo que enseña la pantalla o de la fila marcada
    Q_PROPERTY(QString aviso READ aviso NOTIFY cambiada)               // «Misión guardada. Ábrala para prepararla»
    Q_PROPERTY(QVariantList pestanas READ pestanas NOTIFY cambiada)    // {titulo, pagina, actual}
    Q_PROPERTY(QString usuario READ usuario NOTIFY cambiada)           // «Javier · Piloto»
    Q_PROPERTY(QString mision READ mision NOTIFY cambiada)             // «Misión: Peñaltar» o «Sin misión activa»
    Q_PROPERTY(QVariantMap inicio READ inicio NOTIFY cambiada)         // tarjeta de «Inicio» del piloto (F02)
    // Por qué no se puede usar un botón. Vacío: se puede (fallo 81)
    Q_PROPERTY(QString motivoNoExportar READ motivoNoExportar NOTIFY cambiada)         // el registro (F08-A y F08-0)
    Q_PROPERTY(QString motivoNoReutilizar READ motivoNoReutilizar NOTIFY cambiada)     // F09, con una alarma alta (D50)
    Q_PROPERTY(QString motivoNoVerVuelo READ motivoNoVerVuelo NOTIFY cambiada)
    Q_PROPERTY(QString porAlarma READ porAlarma NOTIFY cambiada)       // «(alarma alta)», en la segunda línea de esos botones
    Q_PROPERTY(QString titulo READ titulo NOTIFY cambiada)             // F12: «Nueva inspección» o «Peñaltar · Pendiente»
    Q_PROPERTY(QVariantMap borrador READ borrador NOTIFY cambiada)     // formulario a medias, al ir a dibujar la ruta
    // Doble clic (D27, fallos 22, 33 y 36): un botón que sale donde se acaba de pulsar otro no acepta la
    // pulsación que llega antes de este tiempo. Es el mismo de los mandos del vuelo.
    Q_PROPERTY(double esperaDobleClic READ esperaDobleClic CONSTANT)  // s

public:
    Navegacion(BaseDatos &db, Sesion &sesion, Registro &registro, Misiones &misiones, Inspecciones &inspecciones,
               Planificador &planificador, Mapas &mapas, Prevuelo &prevuelo, Vuelo &vuelo, Alarmas &alarmas,
               Tablero &tablero, Hallazgos &hallazgos, Informes &informes, QObject *parent = nullptr);

    // Segundos de la estación. Avanza con pasarTiempo, igual que el vuelo. Las pruebas lo adelantan a mano.
    Q_INVOKABLE double reloj() const { return m_reloj; }
    void pasarTiempo(double segundos) { m_reloj += segundos; }
    double esperaDobleClic() const { return Umbrales::SEGUNDOS_DOBLE_PULSACION; }

    Q_INVOKABLE void ir(const QString &pagina);
    Q_INVOKABLE void volver();

    // Piloto
    Q_INVOKABLE bool nuevaMision();
    Q_INVOKABLE bool abrirMision(int id);
    Q_INVOKABLE void misionGuardada(int id, bool preparar);
    Q_INVOKABLE bool reutilizarRuta(int rutaId);
    Q_INVOKABLE void verVuelo(int id);
    Q_INVOKABLE void abrirMapaOffline();
    Q_INVOKABLE bool comprobarPrevuelo();

    // Inspectora
    Q_INVOKABLE bool nuevaInspeccion();
    Q_INVOKABLE bool abrirInspeccion(int id);        // el formulario, el vuelo en directo o los hallazgos, según su estado
    Q_INVOKABLE bool guardarInspeccion(const QVariantMap &datos);   // {nombre, sector, fecha, elementos}
    Q_INVOKABLE void editarRuta(const QVariantMap &borrador);
    Q_INVOKABLE void rutaEditada(bool guardar);
    Q_INVOKABLE void accesoDado(const QString &aviso, int inspeccionId);
    Q_INVOKABLE bool generarInforme(int inspeccionId);

    QString pagina() const { return m_pagina; }
    int elegida() const { return m_elegida; }
    QString aviso() const { return m_aviso; }
    QVariantList pestanas() const;
    QString usuario() const;
    QString mision() const;
    QVariantMap inicio() const;
    QString titulo() const;
    QString motivoNoExportar() const;
    QString motivoNoReutilizar() const { return conAlarma("No se puede reutilizar la ruta"); }
    QString motivoNoVerVuelo() const { return conAlarma("No se puede abrir"); }
    QString porAlarma() const;
    QVariantMap borrador() const { return m_borrador; }

signals:
    void cambiada();

private:
    // «No se puede…: hay una alarma de prioridad alta». Vacío si no la hay. Solo para el piloto.
    QString conAlarma(const QString &principio) const;
    void poner(const QString &pagina, int elegida = 0, const QString &aviso = QString());

    Misiones &m_misiones;
    Inspecciones &m_inspecciones;
    Planificador &m_planificador;
    Mapas &m_mapas;
    Prevuelo &m_prevuelo;
    Vuelo &m_vuelo;
    Alarmas &m_alarmas;
    Tablero &m_tablero;
    Hallazgos &m_hallazgos;
    Informes &m_informes;
    QString m_pagina = "acceso";
    QString m_antes;          // de dónde se ha llegado, para «Cancelar»
    int m_elegida = 0;
    QString m_aviso;
    QVariantMap m_borrador;
    bool m_volando = false;
    double m_reloj = 0;
};

#endif
