// Registro.h · registro de eventos (pantalla 8). Todo lo que pasa se guarda con hora, posición y usuario.
// Solo se puede añadir. La base impide cambiar o borrar.
#ifndef REGISTRO_H
#define REGISTRO_H

#include "BaseDatos.h"
#include "Geo.h"
#include "ListaDatos.h"

class Registro : public QObject
{
    Q_OBJECT
    Q_PROPERTY(ListaDatos *lista READ lista CONSTANT)
    Q_PROPERTY(QStringList tipos READ tipos NOTIFY cambiado)             // valores de los desplegables
    Q_PROPERTY(QStringList severidades READ severidades CONSTANT)
    Q_PROPERTY(QStringList fechas READ fechas NOTIFY cambiado)           // días con eventos y «Últimos 7 días»
    Q_PROPERTY(QStringList misiones READ misiones NOTIFY cambiado)
    Q_PROPERTY(QVariantMap vacio READ vacio NOTIFY cambiado)
    Q_PROPERTY(QVariantMap filtro READ filtro NOTIFY cambiado)
    Q_PROPERTY(QString error READ error NOTIFY cambiado)
    Q_PROPERTY(bool falloGuardado READ falloGuardado NOTIFY cambiado)    // E2, R12: aviso sin sonido

public:
    Registro(BaseDatos &db, const QString &carpeta, QObject *parent = nullptr);

    // severidad: "Información", "Baja", "Media" o "Alta".
    // automatico = true: lo hace el sistema, no la persona que tiene la sesión abierta.
    void anotar(const QString &tipo, const QString &severidad, const QString &accion,
                const QString &resultado = QString(), bool automatico = false);

    void ponerUsuario(const QString &nombre);                 // lo llama Sesion. Vacío = nadie
    void ponerVuelo(int misionId, const Punto &posicion);     // lo llama Vuelo. 0 = sin vuelo

    // «vacio» lleva también «conAlarmas»: hay alguna fila que se puede abrir.
    // En la lista, «alarmaId» es la alarma de la que habla el evento (0 = ninguna). Se abre con Historicos.alarma().
    // campo: "fecha", "tipo", "severidad" o "mision". valor: el texto elegido en su desplegable.
    Q_INVOKABLE void elegir(const QString &campo, const QString &valor);
    void quitarFiltros();
    Q_INVOKABLE QString exportar();                           // CSV con el filtro puesto. Devuelve la ruta

    ListaDatos *lista() { return &m_lista; }
    QStringList tipos() const;
    QStringList severidades() const { return {TODAS, "Alta", "Media", "Baja"}; }
    QStringList fechas() const;
    QStringList misiones() const;
    QVariantMap vacio() const { return m_vacio; }
    QVariantMap filtro() const { return m_filtro; }
    QString error() const { return m_error; }
    bool falloGuardado() const { return m_falloGuardado; }

signals:
    void cambiado();

private:
    static inline const QString TODOS = "Todos", TODAS = "Todas", SEMANA = "Últimos 7 días";

    void recargar();
    QList<QVariantMap> consultar(int maximo) const;

    BaseDatos &m_db;
    QString m_carpeta;
    ListaDatos m_lista;
    QVariantMap m_filtro;
    QVariantMap m_vacio;
    QString m_usuario;
    QString m_error;
    bool m_falloGuardado = false;
    int m_misionId = 0;
    Punto m_posicion;
};

#endif
