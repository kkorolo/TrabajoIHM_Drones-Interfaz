#include "Registro.h"

#include "Formato.h"

#include <QDir>
#include <QSaveFile>

Registro::Registro(BaseDatos &db, const QString &carpeta, QObject *parent)
    : QObject(parent), m_db(db), m_carpeta(carpeta),
      m_lista({"id", "hora", "tipo", "severidad", "posicion", "usuario", "accion", "resultado", "mision", "texto", "alarmaId", "esAlarma", "motivo"})
{
    connect(&m_db, &BaseDatos::cambio, this, &Registro::recargar);
}

void Registro::anotar(const QString &tipo, const QString &severidad, const QString &accion,
                      const QString &resultado, bool automatico)
{
    const bool conPosicion = m_misionId > 0;
    const bool bien = m_db.ejecutar(
        "INSERT INTO eventos (hora, tipo, severidad, usuario, accion, resultado, mision_id, latitud, longitud)"
        " VALUES (?,?,?,?,?,?,?,?,?)",
        {Formato::ahora(), tipo, severidad,
         automatico || m_usuario.isEmpty() ? QString("Sistema") : m_usuario,
         accion, resultado.isNull() ? QString("") : resultado,
         conPosicion ? QVariant(m_misionId) : QVariant(),
         conPosicion ? QVariant(m_posicion.lat) : QVariant(),
         conPosicion ? QVariant(m_posicion.lon) : QVariant()});
    m_falloGuardado = !bien;
    m_db.avisar();   // el registro es lo último que se escribe: aquí se actualizan todas las listas
}

void Registro::ponerUsuario(const QString &nombre)
{
    m_usuario = nombre;
    quitarFiltros();
}

void Registro::ponerVuelo(int misionId, const Punto &posicion)
{
    m_misionId = misionId;
    m_posicion = posicion;
}

void Registro::elegir(const QString &campo, const QString &valor)
{
    if (!m_filtro.contains(campo))
        return;
    m_filtro[campo] = valor;
    recargar();
}

void Registro::quitarFiltros()
{
    // De entrada se ve hoy. Lo demás, sin filtrar.
    m_filtro = {{"fecha", QDate::currentDate().toString("dd-MM-yyyy")}, {"tipo", TODOS}, {"severidad", TODAS}, {"mision", TODAS}};
    recargar();
}

QStringList Registro::fechas() const
{
    QStringList dias = {QDate::currentDate().toString("dd-MM-yyyy")};
    // La hora está en UTC. El día se saca en hora local.
    for (const auto &f : m_db.filas("SELECT DISTINCT date(hora, 'localtime') AS dia FROM eventos ORDER BY dia DESC LIMIT 7")) {
        const QString dia = Formato::fecha(f["dia"].toString());
        if (!dias.contains(dia))
            dias << dia;
    }
    return dias << SEMANA;
}

QStringList Registro::tipos() const
{
    QStringList resultado = {TODOS};
    for (const auto &f : m_db.filas("SELECT DISTINCT tipo FROM eventos ORDER BY tipo"))
        resultado.append(f["tipo"].toString());
    return resultado;
}

QStringList Registro::misiones() const
{
    QStringList resultado = {TODAS};
    for (const auto &f : m_db.filas("SELECT DISTINCT m.nombre FROM eventos e"
                                    " JOIN misiones m ON m.id = e.mision_id ORDER BY m.nombre"))
        resultado.append(f["nombre"].toString());
    return resultado;
}

QList<QVariantMap> Registro::consultar(int maximo) const
{
    // El evento no guarda el id de su alarma, pero se sabe cuál es: la última con ese mensaje, en esa misión, que ya
    // había saltado. No puede haber dos iguales activas a la vez. Así también se abren las alarmas ya guardadas y la
    // base de datos no cambia (fallo 70).
    QString sql = "SELECT e.*, COALESCE(m.nombre, '') AS mision,"
                  " CASE WHEN e.tipo = 'Alarma' THEN COALESCE((SELECT a.id FROM alarmas a JOIN vuelos v ON v.id = a.vuelo_id"
                  " WHERE a.mensaje = e.accion AND a.hora <= e.hora AND (e.mision_id IS NULL OR v.mision_id = e.mision_id)"
                  " ORDER BY a.id DESC LIMIT 1), 0) ELSE 0 END AS alarmaId FROM eventos e"
                  " LEFT JOIN misiones m ON m.id = e.mision_id WHERE 1 = 1";
    QVariantList valores;
    // El día se elige en hora local y la base guarda UTC: se convierten los dos límites.
    const bool semana = m_filtro["fecha"] == SEMANA;
    const QDate hasta = semana ? QDate::currentDate() : Formato::leerFecha(m_filtro["fecha"].toString());
    const QDate desde = semana ? hasta.addDays(-6) : hasta;
    sql += " AND e.hora >= ? AND e.hora < ?";
    valores << Formato::aBase(desde.startOfDay()) << Formato::aBase(hasta.addDays(1).startOfDay());
    if (m_filtro["tipo"] != TODOS) {
        sql += " AND e.tipo = ?";
        valores << m_filtro["tipo"];
    }
    if (m_filtro["severidad"] != TODAS) {
        sql += " AND e.tipo = 'Alarma' AND e.severidad = ?";
        valores << m_filtro["severidad"];
    }
    if (m_filtro["mision"] != TODAS) {
        sql += " AND m.nombre = ?";
        valores << m_filtro["mision"];
    }
    sql += " ORDER BY e.id DESC LIMIT ?";
    valores << maximo;

    QList<QVariantMap> filas;
    for (QVariantMap f : m_db.filas(sql, valores)) {
        const QString hora = f["hora"].toString();
        f["fechaHora"] = Formato::fechaHora(hora);
        f["hora"] = semana ? Formato::fechaCorta(hora) : Formato::hora(hora);
        f["esAlarma"] = f["tipo"] == "Alarma";   // solo estas filas se abren (fallo 70)
        if (!f["esAlarma"].toBool())
            f["severidad"] = "—";                // solo las alarmas tienen severidad (F08)
        if (f["esAlarma"].toBool() && f["alarmaId"].toInt() == 0)
            f["motivo"] = "No se encuentra el detalle de esta alarma";
        const QString resultado = f["resultado"].toString();
        f["texto"] = f["accion"].toString() + (resultado.isEmpty() ? "" : " · " + resultado);
        f["posicion"] = f["latitud"].isNull()
                            ? QString("—")
                            : Formato::posicion(f["latitud"].toDouble(), f["longitud"].toDouble());
        filas.append(f);
    }
    return filas;
}

void Registro::recargar()
{
    // Sin sesión no se enseña nada. En pantalla caben los 500 últimos. El CSV los lleva todos.
    m_lista.poner(m_usuario.isEmpty() ? QList<QVariantMap>() : consultar(500));
    m_vacio = Formato::listaVacia(m_lista.cuenta(), m_db.valor("SELECT COUNT(*) FROM eventos").toInt(),
                                  "Todavía no hay eventos",
                                  "Las alarmas, las órdenes y los vuelos se guardan aquí solos.",
                                  "No hay eventos con esos filtros", "Cambie los filtros para ver los demás.");
    m_vacio["conAlarmas"] = m_lista.columna("esAlarma").contains("true");
    emit cambiado();
}

QString Registro::exportar()
{
    m_error.clear();
    if (m_usuario.isEmpty()) {
        m_error = "Inicie sesión para exportar el registro.";
        emit cambiado();
        return QString();
    }
    // Punto y coma y BOM: así Excel en español separa bien las columnas y enseña los acentos.
    QString texto = QString(QChar(0xFEFF)) + "Hora;Tipo;Severidad;Posición;Usuario;Acción;Resultado;Misión\r\n";
    for (const auto &f : consultar(-1)) {
        QStringList celdas;
        for (const char *campo : {"fechaHora", "tipo", "severidad", "posicion", "usuario", "accion", "resultado", "mision"}) {
            QString celda = f[campo].toString();
            // Un texto que empieza por = + - @ sería una fórmula en Excel. El apóstrofo lo evita.
            if (!celda.isEmpty() && QString("=+-@").contains(celda[0]))
                celda.prepend('\'');
            celdas << '"' + celda.replace('"', "\"\"") + '"';
        }
        texto += celdas.join(';') + "\r\n";
    }
    QDir().mkpath(m_carpeta);
    const QString ruta = Formato::rutaLibre(m_carpeta + "/Registro_"
                                            + QDate::currentDate().toString("dd-MM-yyyy") + ".csv");
    QSaveFile archivo(ruta);   // escribe aparte y cambia el nombre al final: nunca queda a medias
    const QByteArray datos = texto.toUtf8();
    if (!archivo.open(QIODevice::WriteOnly) || archivo.write(datos) != datos.size() || !archivo.commit()) {
        m_error = "No se puede guardar en esa carpeta. Elija otra.";
        emit cambiado();
        return QString();
    }
    anotar("Sistema", "Información", "Registro exportado", ruta);
    return ruta;
}
