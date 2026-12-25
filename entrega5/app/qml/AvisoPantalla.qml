// AvisoPantalla.qml · algo no ha salido bien, dicho sobre el fondo de la pantalla (F06, F08, F09 y F15).
// Va en su recuadro blanco y sin rojo: el rojo sobre el fondo gris no llega a 7:1 (fallo 91).
// Dentro de una tarjeta blanca se usa AvisoError.
import QtQuick
import "."

Rectangle {
    objectName: "avisoPantalla"
    property alias texto: escrito.text
    visible: texto !== ""
    width: 608; height: Math.max(96, escrito.height + 46)
    color: Paleta.fondo
    border.width: 4
    border.color: Paleta.texto
    Rectangle {
        x: 24; y: 28
        width: 40; height: 40; radius: 20
        color: Paleta.fondo
        border.width: 3
        border.color: Paleta.texto
        Dibujo { grosor: 4; linea: Paleta.texto; trazo: "M 13 13 L 27 27 M 27 13 L 13 27" }
    }
    Texto {
        id: escrito
        x: 88; y: lineCount > 1 ? 24 : 36
        width: 496
        fuerte: true
        wrapMode: Text.Wrap
    }
}
