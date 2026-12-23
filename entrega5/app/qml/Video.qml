// Video.qml · imagen de la cámara elegida. No hay vídeo real: es una foto, y lo dice («Imagen de ejemplo»).
import QtQuick
import "."

Rectangle {
    id: raiz
    property bool haySenal: true
    property bool camaraFija: false
    readonly property bool pequeno: width < 600
    signal cambiarCamara()

    color: haySenal ? Paleta.panel : Paleta.relleno
    clip: true

    Image {
        visible: raiz.haySenal
        anchors.fill: parent
        fillMode: Image.PreserveAspectCrop
        source: "qrc:/fotos/video_" + (raiz.camaraFija ? "fija" : "grabacion") + (raiz.pequeno ? "_p" : "") + ".jpg"
    }
    Texto { visible: !raiz.haySenal; anchors.centerIn: parent; tam: 24; fuerte: true; text: "Sin señal de vídeo" }
    Rectangle {
        visible: raiz.haySenal
        width: titulo.width + 32; height: 48
        color: Paleta.barra
        Texto {
            id: titulo
            objectName: "tituloVideo"
            x: 16; y: 14
            tam: raiz.pequeno ? 20 : 24
            fuerte: true
            color: Paleta.fondo
            text: "Vídeo · " + (raiz.camaraFija ? "Cámara fija" : "Cámara de grabación")
        }
    }
    Rectangle {
        visible: raiz.haySenal
        y: 48
        width: 168; height: 30
        color: Paleta.fondo
        Texto { x: 16; y: 6; tam: 16; text: "Imagen de ejemplo" }
    }
    Rectangle { anchors.fill: parent; color: "transparent"; border.width: 2; border.color: Paleta.borde }
    Boton {
        objectName: "camara"
        visible: raiz.haySenal
        x: parent.width - 376; y: parent.height - 80
        width: 360; height: 64
        texto: raiz.camaraFija ? "Cambiar a cámara de grabación" : "Cambiar a cámara fija"
        onPulsado: raiz.cambiarCamara()
    }
}
