// Sonido.h · hace sonar las alarmas hasta «Reconocer» (D28).
// No decide nada: qué suena lo dice Alarmas::sonido(). Aquí solo se pone en marcha y se para.
#ifndef SONIDO_H
#define SONIDO_H

#include "Alarmas.h"

#ifdef CON_SONIDO
#include <QSoundEffect>
#endif

class Sonido : public QObject
{
    Q_OBJECT

public:
    explicit Sonido(Alarmas &alarmas, QObject *parent = nullptr);

    QString sonando() const { return m_sonando; }    // "alta", "media" o ""

private:
    void actualizar();

    Alarmas &m_alarmas;
    QString m_sonando;
#ifdef CON_SONIDO
    // Nuevo respecto a las prácticas: QSoundEffect (Qt Multimedia) reproduce un WAV corto casi sin retraso.
    QSoundEffect m_alta, m_media;
#endif
};

#endif
