// BaseDatos.h · abre el archivo SQLite, crea las tablas y ejecuta las consultas.
// Las demás clases no usan QSqlQuery: piden aquí las filas y así las consultas se escriben igual en todas.
#ifndef BASEDATOS_H
#define BASEDATOS_H

#include <QList>
#include <QObject>
#include <QSqlDatabase>
#include <QVariantMap>

class BaseDatos : public QObject
{
    Q_OBJECT
public:
    // Versión del esquema. Si se cambia una tabla, se sube el número y se añade un paso en abrir().
    static constexpr int VERSION = 1;

    explicit BaseDatos(QObject *parent = nullptr);
    ~BaseDatos() override;

    bool abrir(const QString &archivo);
    QString error() const { return m_error; }

    // Los valores van siempre con «?». Nunca se pegan en el texto SQL (evita la inyección de SQL).
    bool ejecutar(const QString &sql, const QVariantList &valores = {});
    QList<QVariantMap> filas(const QString &sql, const QVariantList &valores = {});
    QVariant valor(const QString &sql, const QVariantList &valores = {});   // para consultas de un solo dato
    int ultimoId() const { return m_ultimoId; }

    // Transacción: o se guardan todos los cambios o ninguno.
    bool empezar();
    bool terminar(bool bien);   // true: guarda. false: deshace. Devuelve si se ha guardado

    // Quien escribe avisa de que hay datos nuevos. Las listas que los enseñan se vuelven a cargar solas.
    void avisar() { emit cambio(); }

signals:
    void cambio();

private:
    bool crearVersion1();

    QSqlDatabase m_db;
    QString m_conexion;
    QString m_error;
    int m_ultimoId = 0;
};

#endif
