// EtiquetaPrioridad.qml · prioridad de una alarma con color, icono y texto (codificación redundante, E3 apartado 5).
import QtQuick
import Prototipo 1.0

Rectangle {
    id: etiqueta
    property string prioridad: "alta"   // "alta", "media" o "baja"
    property string texto: prioridad === "alta" ? "ALTA" : prioridad === "media" ? "MEDIA" : "BAJA"
    property bool bordeBlanco: false     // sobre la banda roja

    width: fila.width + 24
    height: 48
    radius: 4
    color: prioridad === "alta" ? Theme.alta : prioridad === "media" ? Theme.media : Theme.baja
    border.width: bordeBlanco ? 2 : 0
    border.color: Theme.g0

    Row {
        id: fila
        anchors.centerIn: parent
        spacing: 8
        // Icono distinto por prioridad: triángulo, rombo y círculo.
        Text {
            text: etiqueta.prioridad === "alta" ? "▲" : etiqueta.prioridad === "media" ? "◆" : "●"
            font.pixelSize: 20
            color: etiqueta.prioridad === "alta" ? Theme.textoAlta : Theme.textoMedia
            anchors.verticalCenter: parent.verticalCenter
        }
        Text {
            text: etiqueta.texto
            font.pixelSize: Theme.tBoton
            font.weight: Font.Bold
            color: etiqueta.prioridad === "alta" ? Theme.textoAlta : Theme.textoMedia
            anchors.verticalCenter: parent.verticalCenter
        }
    }
}
