// Hallazgos.h · «Revisar inspección» (pantalla 14): puntos del mapa, fotos, prioridad y comentario.
#ifndef HALLAZGOS_H
#define HALLAZGOS_H

#include "Gestor.h"

#include <QUrl>

class Hallazgos : public Gestor
{
    Q_OBJECT
    Q_PROPERTY(int inspeccionId READ inspeccionId NOTIFY cambiado)
    Q_PROPERTY(QString titulo READ titulo NOTIFY cambiado)
    Q_PROPERTY(ListaDatos *lista READ lista CONSTANT)       // todos. El rol «entra» dice si pasan el filtro
    Q_PROPERTY(QString filtro READ filtro NOTIFY cambiado)  // "", "Alta", "Media" o "Baja"
    Q_PROPERTY(QVariantMap totales READ totales NOTIFY cambiado)     // {todas, Alta, Media, Baja}
    Q_PROPERTY(QVariantMap elegido READ elegido NOTIFY cambiado)     // vacío = «Elige un hallazgo en el mapa»
    Q_PROPERTY(QVariantList rutaVolada READ rutaVolada NOTIFY cambiado)
    // Dónde está cada hallazgo, y el nuevo si ya tiene posición. Sin ruta volada, también la prevista (fallo 62). El mapa encuadra la ruta volada y todos ellos:
    // todos se ven y se pulsan (fallos 39 y 50).
    Q_PROPERTY(QVariantList posiciones READ posiciones NOTIFY cambiado)
    // Al cambiar, el mapa se encuadra otra vez: con otra inspección, con un hallazgo más o menos, y con una foto nueva
    // que trae su posición. Al poner la posición con el ratón no cambia, para no mover el mapa debajo (fallo 50).
    Q_PROPERTY(QString claveMapa READ claveMapa NOTIFY cambiado)
    // Qué se lee si no hay hallazgos que elegir: {titulo, texto}. Vacío = sí los hay (fallo 59).
    Q_PROPERTY(QVariantMap vacio READ vacio NOTIFY cambiado)
    Q_PROPERTY(QVariantMap nuevo READ nuevo NOTIFY cambiado)         // hallazgo que se está creando

public:
    Hallazgos(BaseDatos &db, Sesion &sesion, Registro &registro, const QString &carpetaFotos,
              QObject *parent = nullptr);

    Q_INVOKABLE bool abrir(int inspeccionId);
    Q_INVOKABLE void filtrar(const QString &prioridad);
    Q_INVOKABLE bool elegir(int hallazgoId);
    Q_INVOKABLE bool cambiarPrioridad(int hallazgoId, const QString &prioridad);
    Q_INVOKABLE bool guardarComentario(int hallazgoId, const QString &texto);
    Q_INVOKABLE bool importarFoto(int hallazgoId, const QUrl &archivo);   // foto de un hallazgo que ya existe

    // Hallazgo nuevo: primero la foto, después la posición (si la foto no la trae) y al final los datos.
    Q_INVOKABLE bool elegirFotoNueva(const QUrl &archivo);
    Q_INVOKABLE bool ponerPosicionNueva(double latitud, double longitud);
    Q_INVOKABLE QString motivoNoFoto(int foto, int paso, int cuantas) const;      // de ‹ y ›. Vacío: se puede
    Q_INVOKABLE QString faltaNuevo(const QString &elemento, const QString &prioridad) const;
    Q_INVOKABLE bool guardarNuevo(const QString &elemento, const QString &descripcion, const QString &prioridad);
    Q_INVOKABLE void cancelarNuevo();

    int inspeccionId() const { return m_inspeccionId; }
    QString titulo() const { return m_titulo; }
    ListaDatos *lista() { return &m_lista; }
    QString filtro() const { return m_filtro; }
    QVariantMap totales() const { return m_totales; }
    QVariantMap elegido() const;
    QVariantList rutaVolada() const { return m_rutaVolada; }
    QVariantList posiciones() const;
    QString claveMapa() const;
    QVariantMap vacio() const;
    QVariantMap nuevo() const { return m_nuevo; }

    // Filas de una inspección con todas sus fotos («fotos», la más nueva primero). También las usa el informe.
    static QList<QVariantMap> leer(BaseDatos &db, int inspeccionId, const QString &carpetaFotos, const QString &orden);
    static QStringList prioridades();
    // Hallazgo con su foto {archivo, original o rotulo, latitud, longitud, hora}. Devuelve su número, o 0 si falla.
    static int insertar(BaseDatos &db, int inspeccionId, const QString &elemento, const QString &descripcion,
                        const QString &prioridad, const QVariantMap &foto);
    static QVariantList leerRutaVolada(BaseDatos &db, int inspeccionId);
    static QVariantList leerRutaPrevista(BaseDatos &db, int inspeccionId);   // la de su misión, con la casa

signals:
    void cambiado();
    void contenidoCambiado(int inspeccionId);   // el informe firmado deja de valer

private:
    void recargar();
    bool existe(int hallazgoId) const;
    void borrarFoto(const QString &nombre);

    QString m_carpetaFotos;
    int m_inspeccionId = 0;
    int m_elegido = 0;
    QString m_titulo;
    QString m_filtro;
    QVariantMap m_totales;
    QVariantList m_rutaVolada;
    QVariantList m_posiciones;
    QVariantMap m_nuevo;
    ListaDatos m_lista;
};

#endif
