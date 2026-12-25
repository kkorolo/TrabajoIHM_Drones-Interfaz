#include "Formato.h"

#include <QFileInfo>
#include <QLocale>
#include <QRegularExpression>

namespace Formato {

QString aBase(const QDateTime &hora)
{
    return hora.toUTC().toString(Qt::ISODateWithMs);
}

QDateTime deBase(const QString &texto)
{
    return QDateTime::fromString(texto, Qt::ISODateWithMs).toLocalTime();
}

QString ahora()
{
    return aBase(QDateTime::currentDateTimeUtc());
}

QString fechaHora(const QString &deLaBase)
{
    return deLaBase.isEmpty() ? QString() : deBase(deLaBase).toString("dd-MM-yyyy HH:mm");
}

QString hora(const QString &deLaBase)
{
    return deLaBase.isEmpty() ? QString() : deBase(deLaBase).toString("HH:mm");
}

QString fechaCorta(const QString &deLaBase)
{
    return deLaBase.isEmpty() ? QString() : deBase(deLaBase).toString("dd-MM HH:mm");
}

QString fecha(const QString &iso)
{
    return QDate::fromString(iso, Qt::ISODate).toString("dd-MM-yyyy");
}

QString errorFecha(const QString &texto)
{
    const QDate fecha = leerFecha(texto);
    if (!fecha.isValid())
        return "Escriba la fecha como dd-mm-aaaa.";
    return fecha < QDate::currentDate() ? "La fecha ya ha pasado." : QString();
}

QDate leerFecha(const QString &texto)
{
    return QDate::fromString(texto.trimmed(), "dd-MM-yyyy");
}

QString numero(double valor, int decimales)
{
    return QLocale(QLocale::Spanish, QLocale::Spain).toString(valor, 'f', decimales);
}

QString posicion(double lat, double lon)
{
    return numero(qAbs(lat), 2) + (lat >= 0 ? " N · " : " S · ")
         + numero(qAbs(lon), 2) + (lon >= 0 ? " E" : " O");
}

QString distancia(double metros)
{
    return metros < 1000 ? numero(metros, 0) + " m" : numero(metros / 1000, 1) + " km";
}

QString nombreArchivo(const QString &texto)
{
    // NormalizationForm_D separa la letra del acento. Después se quita todo lo que no es ASCII sencillo.
    QString limpio = texto.normalized(QString::NormalizationForm_D);
    limpio.remove(QRegularExpression("\\p{Mn}"));
    limpio.replace(QRegularExpression("[^A-Za-z0-9-]+"), "_");
    limpio = limpio.left(80);
    return limpio.isEmpty() ? QString("sin_nombre") : limpio;
}

QString rutaLibre(const QString &ruta)
{
    const QFileInfo info(ruta);
    QString libre = ruta;
    for (int i = 2; QFileInfo::exists(libre); ++i)
        libre = info.path() + "/" + info.completeBaseName() + "_" + QString::number(i) + "." + info.suffix();
    return libre;
}

QString lista(const QStringList &partes)
{
    return partes.isEmpty() ? QString() : "Falta: " + partes.join(", ");
}

// Con espacios que no se parten, «y 2 más» va siempre en la misma línea.
QString tresPrimeros(const QStringList &partes, const QString &separador)
{
    const int sobran = partes.size() - 3;
    return partes.mid(0, 3).join(separador)
           + (sobran > 0 ? " " + QString("y %1 más").arg(sobran).replace(' ', QChar::Nbsp) : QString());
}

QVariantMap listaVacia(int visibles, int total, const QString &tituloNada, const QString &textoNada,
                       const QString &tituloFiltro, const QString &textoFiltro)
{
    return {{"vacia", visibles == 0}, {"motivoFiltros", total > 0 ? QString() : QString("No hay nada que filtrar: la lista está vacía")},
            {"titulo", total == 0 ? tituloNada : tituloFiltro}, {"texto", total == 0 ? textoNada : textoFiltro}};
}

} // namespace Formato
