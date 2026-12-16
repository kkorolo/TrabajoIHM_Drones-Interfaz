// BandaAlarmas.qml · banda de 72 px debajo de la barra, en todas las pantallas del piloto.
// estado: "ninguna", "activa" o "reconocida". Sin botón: «Reconocer» está en el panel de la alarma.
// Igual que en Figma, pero la alarma alta va en rojo (E3: el color se reserva para las alarmas).
import QtQuick
import Prototipo 1.0

Rectangle {
    id: banda
    property string estado: "ninguna"
    readonly property bool hayAlarma: estado !== "ninguna"

    x: 0; y: 72
    width: 1920
    height: 72
    color: hayAlarma ? Theme.alta : Theme.g0

    Rectangle {
        visible: !banda.hayAlarma
        anchors.bottom: parent.bottom; width: parent.width; height: 1; color: Theme.g3
    }

    Text {
        visible: !banda.hayAlarma
        x: 32
        anchors.verticalCenter: parent.verticalCenter
        text: "Sin alarmas activas"
        font.pixelSize: Theme.tAlarma
        color: Theme.g4
    }

    // ── Con alarma (ALM-01) ────────────────────────────────
    Rectangle {
        visible: banda.hayAlarma
        x: 32; y: 12
        width: 120; height: 48
        color: "transparent"
        border.width: 2
        border.color: Theme.textoAlta
        Text {
            anchors.centerIn: parent
            text: "ALTA"
            font.pixelSize: Theme.tBoton
            font.weight: Font.DemiBold
            color: Theme.textoAlta
        }
    }

    Text {
        visible: banda.hayAlarma
        x: 176
        anchors.verticalCenter: parent.verticalCenter
        text: "La batería no alcanza para volver · 10:42"
        font.pixelSize: Theme.tAlarma
        font.weight: Font.DemiBold
        color: Theme.textoAlta
    }

    // Cuántas alarmas activas más hay. Con la alarma reconocida deja sitio a «RECONOCIDA».
    Rectangle {
        visible: banda.hayAlarma
        x: banda.estado === "reconocida" ? 1476 : 1688
        y: 12
        width: 200; height: 48
        color: "transparent"
        border.width: 2
        border.color: Theme.textoAlta
        Text {
            anchors.centerIn: parent
            text: "+1 alarma"
            font.pixelSize: Theme.tEtiqueta
            color: Theme.textoAlta
        }
    }

    Text {
        visible: banda.estado === "reconocida"
        anchors.right: parent.right
        anchors.rightMargin: 32
        anchors.verticalCenter: parent.verticalCenter
        text: "RECONOCIDA 10:43"
        font.pixelSize: Theme.tBoton
        font.weight: Font.Bold
        color: Theme.textoAlta
    }
}
