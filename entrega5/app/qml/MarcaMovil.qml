// MarcaMovil.qml · marca del mapa que se puede pulsar y arrastrar. Mientras se arrastra solo se mueve el dibujo:
// el punto cambia de verdad al soltarla, cuando la pantalla se lo dice a la lógica.
import QtQuick
import "."

Rectangle {
    id: raiz
    property point sitio
    signal pulsada()
    signal soltada(real x, real y)

    x: sitio.x - width / 2 + zona.dx
    y: sitio.y - height / 2 + zona.dy
    MouseArea {
        id: zona
        property real dx: 0
        property real dy: 0
        property point antes
        property bool movida: false
        property bool vale: true
        anchors.fill: parent
        anchors.margins: -8                  // más fácil de acertar
        preventStealing: true
        cursorShape: Qt.PointingHandCursor
        onPressed: (raton) => { antes = mapToItem(raiz.parent, raton.x, raton.y); movida = false; vale = !Toque.repetida(mapToItem(null, raton.x, raton.y)) }
        onPositionChanged: (raton) => {
            const p = mapToItem(raiz.parent, raton.x, raton.y)
            if (!movida && Math.abs(p.x - antes.x) + Math.abs(p.y - antes.y) < 6)
                return
            movida = true
            dx = p.x - antes.x
            dy = p.y - antes.y
        }
        onReleased: {
            const x = raiz.sitio.x + dx, y = raiz.sitio.y + dy
            dx = 0
            dy = 0
            if (movida)
                raiz.soltada(x, y)
        }
        onCanceled: { dx = 0; dy = 0 }
        onClicked: if (!movida && vale) raiz.pulsada()
    }
}
