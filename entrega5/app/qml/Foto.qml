// Foto.qml · una foto con su pie. Sin foto, un recuadro gris con el motivo.
import QtQuick
import "."

Rectangle {
    id: raiz
    property alias archivo: imagen.source
    property string pie
    property string vacia: "Sin foto"
    property string consejo
    readonly property bool hay: archivo.toString() !== ""

    width: 358; height: 202
    color: Paleta.relleno
    clip: true
    Image {
        id: imagen
        anchors.fill: parent
        asynchronous: false
        sourceSize.width: 1074               // las fotos de la cámara son enormes: se cargan reducidas
        fillMode: Image.PreserveAspectCrop
    }
    Column {
        visible: !raiz.hay
        anchors.centerIn: parent
        spacing: 8
        Texto { anchors.horizontalCenter: parent.horizontalCenter; tam: 24; fuerte: true; text: raiz.vacia }
        Texto { anchors.horizontalCenter: parent.horizontalCenter; visible: text !== ""; color: Paleta.textoSecundario; text: raiz.consejo }
    }
    Rectangle {
        visible: raiz.hay && raiz.pie !== ""
        y: parent.height - 30
        width: parent.width; height: 30
        color: Paleta.fondo
        Texto { x: 8; y: 6; width: parent.width - 16; elide: Text.ElideMiddle; tam: 16; text: raiz.pie }
    }
}
