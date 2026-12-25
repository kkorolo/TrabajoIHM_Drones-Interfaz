// Formato.h · textos de fechas, posiciones y números, iguales en toda la aplicación.
// En la base las horas se guardan en UTC y en formato ISO: así se ordenan y se comparan como texto.
// En la pantalla salen en hora local.
#ifndef FORMATO_H
#define FORMATO_H

#include <QDateTime>
#include <QString>
#include <QVariantMap>

namespace Formato {

QString aBase(const QDateTime &hora);        // para guardar: 2026-12-18T09:00:00.000Z
QDateTime deBase(const QString &texto);      // leído de la base, en hora local
QString ahora();                             // la hora actual, lista para guardar

QString fechaHora(const QString &deLaBase);  // 18-12-2026 10:00
QString hora(const QString &deLaBase);       // 10:00
QString fechaCorta(const QString &deLaBase); // 18-12 10:00
QString fecha(const QString &iso);           // 2026-12-18 → 18-12-2026
QString errorFecha(const QString &texto);    // mal escrita o ya pasada. Vacío si está bien
QDate leerFecha(const QString &texto);       // 18-12-2026 → QDate (no válida si está mal escrita)

QString numero(double valor, int decimales); // con coma decimal
QString posicion(double lat, double lon);    // 39,48 N · 0,34 O
QString distancia(double metros);            // 150 m, 1,4 km
QString nombreArchivo(const QString &texto); // quita acentos y signos que no valen en un archivo
QString rutaLibre(const QString &ruta);      // añade _2, _3… para no pisar un archivo que ya existe
QString lista(const QStringList &partes);    // «Falta: nombre, fecha». Vacío si no falta nada
QString tresPrimeros(const QStringList &partes, const QString &separador);   // «1–3, 4–6, 7–9 y 2 más» (D51, D52)

// Lo que se lee cuando una lista no tiene filas. {vacia, titulo, texto, motivoFiltros}
// total: filas sin filtrar. Si es 0, los filtros no sirven de nada: motivoFiltros lo dice y salen deshabilitados.
QVariantMap listaVacia(int visibles, int total, const QString &tituloNada, const QString &textoNada,
                       const QString &tituloFiltro = QString(),
                       const QString &textoFiltro = "Quite el filtro con «Todas» para ver las demás.");

} // namespace Formato

#endif
