#include "ListaDatos.h"

ListaDatos::ListaDatos(const QStringList &roles, QObject *parent)
    : QAbstractListModel(parent), m_roles(roles)
{
}

int ListaDatos::rowCount(const QModelIndex &padre) const
{
    return padre.isValid() ? 0 : m_filas.size();
}

QVariant ListaDatos::data(const QModelIndex &indice, int rol) const
{
    const int columna = rol - Qt::UserRole - 1;
    if (!indice.isValid() || indice.row() >= m_filas.size() || columna < 0 || columna >= m_roles.size())
        return QVariant();
    return m_filas[indice.row()].value(m_roles[columna]);
}

QHash<int, QByteArray> ListaDatos::roleNames() const
{
    QHash<int, QByteArray> nombres;
    for (int i = 0; i < m_roles.size(); ++i)
        nombres.insert(Qt::UserRole + 1 + i, m_roles[i].toUtf8());
    return nombres;
}

void ListaDatos::poner(const QList<QVariantMap> &filas)
{
    if (filas.size() == m_filas.size()) {
        // Mismo número de filas: solo se avisa de las que cambian. La lista no parpadea ni pierde su sitio.
        for (int i = 0; i < filas.size(); ++i) {
            if (filas[i] != m_filas[i]) {
                m_filas[i] = filas[i];
                emit dataChanged(index(i), index(i));
            }
        }
        return;
    }
    beginResetModel();
    m_filas = filas;
    endResetModel();
    emit cuentaCambiada();
}

QVariantMap ListaDatos::fila(int posicion) const
{
    return posicion >= 0 && posicion < m_filas.size() ? m_filas[posicion] : QVariantMap();
}

QStringList ListaDatos::columna(const QString &rol) const
{
    QStringList textos;
    for (const QVariantMap &f : m_filas)
        textos << f.value(rol).toString();
    return textos;
}

int ListaDatos::posicionDe(int id) const
{
    for (int i = 0; i < m_filas.size(); ++i) {
        if (m_filas[i].value("id").toInt() == id)
            return i;
    }
    return -1;
}
