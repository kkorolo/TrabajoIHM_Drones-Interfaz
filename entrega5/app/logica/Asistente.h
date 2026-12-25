// Asistente.h · el panel de la derecha de «Vuelo».
// Pasos guiados de las cuatro alarmas altas (E3, tabla 6): ALM-01, 03, 04 y 06. Paso 1: reconocer.
// Paso 2: elegir. Paso 3: confirmar. Después enseña la maniobra.
// También enseña la confirmación de «Aterrizar ya» y las maniobras que se piden sin alarma.
// Solo hay un panel abierto a la vez. Con dos alarmas altas es el de la que enseña la banda (D35). La otra guarda
// su paso y vuelve a él cuando le toca (fallo 56).
#ifndef ASISTENTE_H
#define ASISTENTE_H

#include "Alarmas.h"
#include "Gestor.h"
#include "Vuelo.h"

#include <QHash>

class Asistente : public Gestor
{
    Q_OBJECT
    // Qué panel se ve: "" (ninguno), "reconocer", "enlace", "accion", "opciones", "confirmar",
    // "recuperado", "maniobra", "terminada", "ruta" o "manual".
    Q_PROPERTY(QString tipo READ tipo NOTIFY cambiado)
    Q_PROPERTY(bool abierto READ abierto NOTIFY cambiado)         // hay una alarma en el asistente
    Q_PROPERTY(QString codigo READ codigo NOTIFY cambiado)
    Q_PROPERTY(int paso READ paso NOTIFY cambiado)                // 1 a 3
    Q_PROPERTY(bool enManiobra READ enManiobra NOTIFY cambiado)   // ya no hay pasos: el dron está en ello
    Q_PROPERTY(QString cabecera READ cabecera NOTIFY cambiado)    // «Paso 2 de 3 · dron en hover»
    Q_PROPERTY(QString titulo READ titulo NOTIFY cambiado)
    Q_PROPERTY(QString accion READ accion NOTIFY cambiado)        // lo que va debajo de «ACCIÓN»
    Q_PROPERTY(QVariantList lineas READ lineas NOTIFY cambiado)   // {texto, fuerte}
    Q_PROPERTY(QString boton READ boton NOTIFY cambiado)          // texto del botón de abortar o de confirmar opción
    Q_PROPERTY(int fase READ fase NOTIFY cambiado)                // 1 regreso, 2 aterrizando, 3 aterrizado
    Q_PROPERTY(ListaDatos *opciones READ opciones CONSTANT)
    Q_PROPERTY(QString elegida READ elegida NOTIFY cambiado)
    Q_PROPERTY(QString motivoNoConfirmar READ motivoNoConfirmar NOTIFY cambiado)   // de «boton», en la lista de opciones

public:
    Asistente(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, Alarmas &alarmas,
              QObject *parent = nullptr);

    Q_INVOKABLE bool reconocer();                    // paso 1 → 2
    Q_INVOKABLE void verOpciones();                  // ALM-01: de «Elegir dónde aterrizar» a la lista
    // En ALM-03 la orden sale ya, sin más pasos (F07-03c). «mas» no se elige: enseña los demás destinos (F07c-6).
    Q_INVOKABLE bool elegir(const QString &opcion);
    Q_INVOKABLE bool confirmarOpcion();              // paso 2 → 3
    Q_INVOKABLE bool confirmar();                    // paso 3 → maniobra
    Q_INVOKABLE void volver();                       // un paso atrás
    Q_INVOKABLE bool abortar();                      // para la maniobra. Con una alarma, vuelve al paso 2

    Q_INVOKABLE bool pulsarBoton();                  // el botón que dice «boton»: hace lo que pone en él

    // Los mandos «Volver a casa» y «Aterrizar ya». Con el asistente abierto llevan a su paso 3 (F07d-A, F07-06cC).
    Q_INVOKABLE bool mandoCasa();
    Q_INVOKABLE bool mandoAterrizar();

    // Por qué no se puede ir a un destino. Vacío: se puede. Lo dicen igual la lista y las etiquetas del mapa.
    QString motivoDestino(const Vuelo::Destino &d) const;

    void pasarTiempo(double segundos)
    {
        m_espera = qMax(0.0, m_espera - segundos);
        for (double &s : m_vuelven)
            s += segundos;
    }

    QString tipo() const { return m_tipo; }
    bool abierto() const { return !m_codigo.isEmpty(); }
    QString codigo() const { return m_codigo; }
    int paso() const { return m_paso; }
    bool enManiobra() const { return m_maniobra; }
    QString cabecera() const { return m_cabecera; }
    QString titulo() const { return m_titulo; }
    QString accion() const { return m_accion; }
    QVariantList lineas() const { return m_lineas; }
    QString boton() const { return m_boton; }
    int fase() const { return m_fase; }
    ListaDatos *opciones() { return &m_opciones; }
    QString elegida() const { return m_elegida; }
    bool puedeConfirmar() const;
    QString motivoNoConfirmar() const;

signals:
    void cambiado();

private:
    // Por dónde va una alarma alta que ahora no se ve en el panel.
    struct Guardada
    {
        int paso = 1;
        bool maniobra = false, enLista = false, repaso = false;
        QString elegida;
    };

    void revisar();
    void abrir(const QString &codigo);
    void cerrar();
    void escribir();                 // decide el panel y sus textos
    void escribirPaso();
    void escribirManiobra();
    void linea(const QString &texto, bool fuerte = false) { m_lineas.append(QVariantMap{{"texto", texto}, {"fuerte", fuerte}}); }
    void irAConfirmar(const QString &opcion);
    QString ultimaPosicion() const;
    QString tituloDron() const;      // qué hace el dron, para el título del paso 1 y de ALM-01
    void ponerOpciones();            // los huecos y la elegida
    QList<QVariantMap> calcularOpciones() const;
    void ordenarDestinos(const QList<Vuelo::Destino> &destinos);
    int porGrupo() const;            // cuántos destinos viables se ven a la vez
    QList<QVariantMap> calcularDestinos() const;
    QVariantMap opcion(const QString &id) const;
    bool mandar(const QString &opcion);

    Vuelo &m_vuelo;
    Alarmas &m_alarmas;
    QString m_codigo;
    int m_paso = 1;
    bool m_maniobra = false;
    bool m_recuperado = false;       // ALM-03: ya hay enlace y falta decidir
    bool m_enLista = false;          // ALM-01, paso 2: se ve la lista de destinos
    bool m_repaso = false;           // se ha vuelto al paso 1 con la alarma ya reconocida
    QString m_elegida;
    QHash<QString, Guardada> m_guardadas;
    QString m_tipo, m_cabecera, m_titulo, m_accion, m_boton;
    QVariantList m_lineas;
    int m_fase = 0;
    ListaDatos m_opciones;
    // Destinos de ALM-01 (fallo 66). El orden se decide al abrir la lista y no cambia mientras está abierta.
    bool m_listaAbierta = false;
    QStringList m_destinos;          // los que alcanzaban al ordenar: uno por hueco
    QStringList m_noDisponibles;     // los demás: van juntos en un texto
    QStringList m_viables;           // los que alcanzan, según la lista
    QHash<QString, double> m_vuelven;   // los que no alcanzaban y ahora sí: cuántos segundos seguidos llevan
    bool m_conGps = true;            // en la última revisión
    int m_grupo = 0;                 // qué parte de m_destinos se ve
    double m_espera = 0;             // s sin aceptar pulsaciones: los huecos se acaban de mover (D34)
};

#endif
