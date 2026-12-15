#ifndef CONTROLACCESO_H
#define CONTROLACCESO_H

#include <QObject>
#include <QString>

// Lógica del teclado de acceso. La interfaz QML solo llama a los
// métodos invocables y reacciona a las señales; la clave nunca sale de C++.
class ControlAcceso : public QObject
{
    Q_OBJECT
    Q_PROPERTY(int digitos READ digitos NOTIFY claveCambiada)
    Q_PROPERTY(int longitud READ longitud CONSTANT)

public:
    explicit ControlAcceso(QObject *parent = nullptr);

    int digitos() const;
    int longitud() const;

    Q_INVOKABLE void pulsar(int digito);
    Q_INVOKABLE void borrar();
    Q_INVOKABLE void limpiar();
    Q_INVOKABLE void terminar();

signals:
    void claveCambiada();
    void validada(bool correcta);

private:
    static constexpr int LONGITUD = 4;
    const QString m_claveCorrecta = QStringLiteral("1234");
    QString m_clave;
};

#endif // CONTROLACCESO_H
