// Prevuelo.h · «Comprobación prevuelo» (pantalla 6): cinco comprobaciones y el inicio de la misión.
#ifndef PREVUELO_H
#define PREVUELO_H

#include "Gestor.h"
#include "Misiones.h"
#include "Vuelo.h"

class Prevuelo : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(ListaDatos *comprobaciones READ comprobaciones CONSTANT)
    Q_PROPERTY(int fallidas READ fallidas NOTIFY cambiado)
    Q_PROPERTY(QString motivoNoIniciar READ motivoNoIniciar NOTIFY cambiado)   // vacío: se puede
    Q_PROPERTY(QString titulo READ titulo NOTIFY cambiado)                    // «Faltan 2 comprobaciones»
    Q_PROPERTY(QString bateriaTexto READ bateriaTexto NOTIFY cambiado)        // «62 %»
    Q_PROPERTY(QString consejo READ consejo NOTIFY cambiado)                  // qué hay que hacer para poder iniciar
    Q_PROPERTY(double bateriaAlVolver READ bateriaAlVolver NOTIFY cambiado)   // %
    Q_PROPERTY(QVariantMap resumen READ resumen NOTIFY cambiado)              // diálogo F06-C. Vacío = cerrado

public:
    Prevuelo(BaseDatos &db, Sesion &sesion, Registro &registro, Misiones &misiones, Vuelo &vuelo,
             QObject *parent = nullptr);

    Q_INVOKABLE bool comprobar(int misionId);   // true si se han podido hacer (aunque alguna falle)
    Q_INVOKABLE bool pedirInicio();             // paso 1: abre el resumen
    Q_INVOKABLE bool confirmarInicio();         // paso 2: comprueba otra vez y despega
    Q_INVOKABLE void cancelar();

    void revisar();                             // cada segundo con la pantalla abierta: la batería y el enlace cambian
    QString titulo() const;
    QString bateriaTexto() const;
    QString consejo() const { return m_consejo; }
    ListaDatos *comprobaciones() { return &m_comprobaciones; }
    int fallidas() const { return m_fallidas; }
    // Con un vuelo en curso no se inicia otro, aunque se superen las cinco comprobaciones (fallo 28, D9).
    QString motivoNoIniciar() const;
    bool puedeIniciar() const { return motivoNoIniciar().isEmpty(); }
    double bateriaAlVolver() const { return m_bateriaAlVolver; }
    QVariantMap resumen() const { return m_resumen; }

signals:
    void cambiado();

private:
    bool evaluar(int misionId);

    Misiones &m_misiones;
    Vuelo &m_vuelo;
    ListaDatos m_comprobaciones;
    int m_misionId = 0;
    int m_fallidas = 0;
    double m_bateriaAlVolver = 0;
    QVariantMap m_resumen;
    QString m_consejo;
};

#endif
