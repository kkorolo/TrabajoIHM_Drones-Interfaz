#include "Sonido.h"

Sonido::Sonido(Alarmas &alarmas, QObject *parent) : QObject(parent), m_alarmas(alarmas)
{
#ifdef CON_SONIDO
    // Se cargan al arrancar para que el aviso salga enseguida (R02: menos de 200 ms).
    m_alta.setSource(QUrl("qrc:/sonidos/alta.wav"));
    m_media.setSource(QUrl("qrc:/sonidos/media.wav"));
    for (QSoundEffect *efecto : {&m_alta, &m_media})
        efecto->setLoopCount(QSoundEffect::Infinite);
#else
    qWarning("Compilado sin Qt Multimedia: las alarmas no suenan.");
#endif
    connect(&m_alarmas, &Alarmas::cambiado, this, &Sonido::actualizar);
}

void Sonido::actualizar()
{
    const QString pedido = m_alarmas.sonido();
    if (pedido == m_sonando)
        return;          // Alarmas avisa a menudo. Si no cambia el sonido, no se corta ni empieza otra vez
    m_sonando = pedido;
#ifdef CON_SONIDO
    m_alta.stop();
    m_media.stop();
    if (pedido == "alta")
        m_alta.play();
    else if (pedido == "media")
        m_media.play();
#endif
}
