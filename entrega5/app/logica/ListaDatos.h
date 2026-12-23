// ListaDatos.h · modelo de lista para los ListView y Repeater del QML.
// Es el QAbstractListModel de las prácticas. Cada fila es un QVariantMap y los roles se dan al crearlo.
// Así hay una sola clase de lista en vez de una casi igual por pantalla.
#ifndef LISTADATOS_H
#define LISTADATOS_H

#include <QAbstractListModel>
#include <QVariantMap>

class ListaDatos : public QAbstractListModel
{
    Q_OBJECT
    Q_PROPERTY(int cuenta READ cuenta NOTIFY cuentaCambiada)   // 0 = pantalla de «lista vacía»

public:
    explicit ListaDatos(const QStringList &roles, QObject *parent = nullptr);

    int rowCount(const QModelIndex &padre = QModelIndex()) const override;
    QVariant data(const QModelIndex &indice, int rol) const override;
    QHash<int, QByteArray> roleNames() const override;

    int cuenta() const { return m_filas.size(); }
    const QList<QVariantMap> &filas() const { return m_filas; }
    void poner(const QList<QVariantMap> &filas);

    Q_INVOKABLE QVariantMap fila(int posicion) const;
    Q_INVOKABLE QStringList columna(const QString &rol) const;      // para un desplegable
    // La fila elegida se recuerda por su id: si la lista se actualiza, la elección no salta a otra.
    Q_INVOKABLE int posicionDe(int id) const;

signals:
    void cuentaCambiada();

private:
    QStringList m_roles;
    QList<QVariantMap> m_filas;
};

#endif
