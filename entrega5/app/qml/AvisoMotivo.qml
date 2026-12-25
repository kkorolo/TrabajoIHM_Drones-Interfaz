// AvisoMotivo.qml · el recuadro que dice por qué no se puede usar un botón (fallo 81). Hay uno, en Main.qml.
// Qué dice, dónde sale y cuándo se quita lo decide Aviso (C++). Aquí solo se dibuja.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    visible: Aviso.visible
    x: Aviso.caja.x; y: Aviso.caja.y
    width: Aviso.caja.width; height: Aviso.caja.height
    radius: 8
    color: Paleta.barra
    border.width: 2
    border.color: Paleta.fondo

    Dibujo {
        // El pico, de 16 x 8. Empieza 2 px dentro del recuadro para que el borde no lo separe.
        visible: Aviso.pico !== ""
        x: Aviso.punta.x - raiz.x; y: Aviso.punta.y - raiz.y
        rotation: ({ abajo: 0, arriba: 180, derecha: -90 })[Aviso.pico] ?? 0
        transformOrigin: Item.TopLeft
        relleno: Paleta.barra
        trazo: "M 0 0 L -8 -8 L -8 -10 L 8 -10 L 8 -8 Z"
    }
    Texto {
        objectName: "textoAviso"
        x: 16; y: 11
        tam: 18
        lineHeightMode: Text.FixedHeight
        lineHeight: 22
        color: Paleta.fondo
        text: Aviso.texto
    }
    MouseArea {
        anchors.fill: parent
        onPressed: (raton) => {
            Toque.apuntar(mapToItem(null, raton.x, raton.y))
            Toque.destapar()                 // el segundo clic de un doble clic no pulsa lo que había debajo (D34)
            Aviso.quitar()
        }
    }
}
