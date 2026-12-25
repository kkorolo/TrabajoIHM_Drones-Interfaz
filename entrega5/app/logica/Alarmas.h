// Alarmas.h · detecta las ocho alarmas de la entrega 3 (tabla 5), las ordena y las guarda.
// Mira siempre los datos del vuelo. No sabe si el fallo es real o provocado en la demostración.
#ifndef ALARMAS_H
#define ALARMAS_H

#include "Gestor.h"
#include "Vuelo.h"

class Alarmas : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(ListaDatos *lista READ lista CONSTANT)              // activas: primero, las que faltan por reconocer (D51)
    Q_PROPERTY(int cuenta READ cuenta NOTIFY cambiado)
    Q_PROPERTY(int sinReconocer READ sinReconocer NOTIFY cambiado)
    Q_PROPERTY(int otras READ otras NOTIFY cambiado)               // el número de «+1 alarma»
    Q_PROPERTY(QVariantMap principal READ principal NOTIFY cambiado)   // la de la banda. Vacía = sin alarmas
    // Lo que suena hasta «Reconocer» (D28): "alta", "media" o "". Las bajas no suenan (Isaac, 2026-12-23).
    Q_PROPERTY(QString sonido READ sonido NOTIFY cambiado)
    Q_PROPERTY(bool fueraDeZona READ fueraDeZona NOTIFY cambiado)  // la geovalla se pinta en rojo (D12)
    Q_PROPERTY(bool fueraDeRuta READ fueraDeRuta NOTIFY cambiado)

public:
    Alarmas(BaseDatos &db, Sesion &sesion, Registro &registro, Vuelo &vuelo, QObject *parent = nullptr);

    Q_INVOKABLE bool reconocer(const QString &codigo);
    static QVariantMap ficha(const QString &codigo);   // causa, consecuencia y acción de la tabla 5
    void decidir(const QString &codigo);          // lo dice Asistente: esta alarma ya no pide nada más al piloto

    ListaDatos *lista() { return &m_lista; }
    int cuenta() const { return m_activas.size(); }
    int sinReconocer() const { return m_lista.columna("reconocida").count("false"); }
    int otras() const { return qMax(0, cuenta() - 1); }
    QVariantMap principal() const { return m_principal; }
    QString sonido() const;
    bool fueraDeZona() const { return activa("ALM-06"); }
    bool fueraDeRuta() const { return activa("ALM-07"); }

    bool activa(const QString &codigo) const;
    bool reconocida(const QString &codigo) const;
    bool decidida(const QString &codigo) const;
    QStringList altas() const;      // códigos de las activas de prioridad alta, en orden

signals:
    void cambiado();
    void revisadas();               // después de cada revisión. La usa Asistente

private:
    // Lo que no cambia de cada alarma (tabla 5 de E3).
    struct Ficha
    {
        QString codigo, prioridad, mensaje, causa, consecuencia, accion;
    };
    struct Activa
    {
        Ficha ficha;
        int id = 0;                     // fila en la base
        QString hora, reconocida;       // en formato de la base
        double sinCondicion = 0;        // segundos seguidos sin el problema
        bool decidida = false;          // el piloto ya ha elegido qué hacer, aunque el problema siga (F07-04M)
    };
    enum class Condicion { Si, No, NoSeSabe };   // NoSeSabe: faltan datos y la alarma se queda como está

    static const QList<Ficha> &catalogo();
    static QString datoDe(const QString &codigo);
    static QStringList ordenesDe(const QString &codigo);
    Condicion mirar(const QString &codigo) const;
    void revisar(double segundos);
    void abrir(const Ficha &ficha);
    void cerrar(int posicion);
    void ordenMandada(const QString &orden);
    void apuntarReconocida(Activa &alarma);
    QString motivoNoReconocer(const Activa &alarma) const;
    void cerrarTodas();
    void ordenar();
    void escribir();                // las filas de la lista. Avisa solo si cambia algo
    QVariantMap mandoDe(const QString &codigo) const;   // el que responde a la alarma. Vacío: no hay
    QString consejo(const QString &codigo) const;       // lo que la banda dice que hay que hacer

    Vuelo &m_vuelo;
    QList<Activa> m_activas;
    EstadoDron m_anterior = EstadoDron::EnTierra;   // el de la revisión anterior
    QString m_cierre;               // hora a la que se cerró ALM-06, volviendo todavía a la ruta
    ListaDatos m_lista;
    QVariantMap m_principal;        // la más importante. En la lista puede no ser la primera
};

#endif
