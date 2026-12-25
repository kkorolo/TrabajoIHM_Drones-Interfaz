// RotuloMapa.qml · un rótulo que se mueve con su símbolo. Dónde va, o que no se enseña, lo dice Rotulos (C++).
import QtQuick
import "."

Rectangle {
    id: raiz
    property var rotulo: ({})                // el de la lista: {id, x, y, texto, borde}
    property var sitio                       // el de Rotulos.sitios. Sin él, no cabe en ningún lado
    visible: sitio !== undefined
    x: (rotulo.x ?? 0) + (sitio?.dx ?? 0)
    y: (rotulo.y ?? 0) + (sitio?.dy ?? 0)
    width: sitio?.ancho ?? 0
    height: sitio?.alto ?? 0
    color: Paleta.fondo
    border.width: rotulo.borde ?? 0
    border.color: Paleta.texto
    Texto { anchors.centerIn: parent; tam: 18; fuerte: true; text: raiz.rotulo.texto ?? "" }
}
