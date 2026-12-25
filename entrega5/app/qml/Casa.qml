// Casa.qml · la casa en los mapas de la inspectora: un círculo con una H, como en los del piloto (fallo 76).
import QtQuick
import "."

Rectangle {
    id: raiz
    property point sitio                     // su centro, en el mapa
    property int diametro: 48
    property int tam: 22
    x: sitio.x - diametro / 2
    y: sitio.y - diametro / 2
    width: diametro; height: diametro; radius: diametro / 2
    color: Paleta.fondo
    border.width: 3
    border.color: Paleta.texto
    Texto { anchors.centerIn: parent; tam: raiz.tam; fuerte: true; text: "H" }
}
