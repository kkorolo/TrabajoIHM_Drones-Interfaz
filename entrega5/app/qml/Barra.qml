// Barra.qml · barra de arriba: pestañas del rol, misión, persona y botón de salir.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    width: 1920
    height: 88
    color: Paleta.barra

    Rectangle { y: 87; width: parent.width; height: 1; color: Paleta.borde }
    Row {
        x: 32; y: 20
        spacing: 8
        Repeater {
            model: Navegacion.pestanas.length       // el número, para no rehacer las pestañas cada vez que cambia algo
            Rectangle {
                id: pestana
                required property int index
                readonly property var modelData: Navegacion.pestanas[index] ?? {}
                readonly property bool esInicio: modelData.pagina === "inicio"
                objectName: "pestana_" + (modelData.pagina ?? "")
                width: esInicio ? 105 : Math.round(titulo.implicitWidth) + 34
                height: 48
                radius: 4
                color: esInicio && modelData.actual ? Paleta.fondo : "transparent"
                border.width: esInicio ? 2 : 0
                border.color: Paleta.fondo
                Dibujo {
                    x: 18; y: 15
                    visible: pestana.esInicio
                    relleno: titulo.color
                    trazo: "M 10 1 L 19 9 L 16 9 L 16 18 L 12 18 L 12 12 L 8 12 L 8 18 L 4 18 L 4 9 L 1 9 Z"
                }
                Texto {
                    id: titulo
                    x: pestana.esInicio ? 45 : 17
                    anchors.verticalCenter: parent.verticalCenter
                    text: pestana.modelData.titulo
                    tam: pestana.esInicio ? 16 : 18
                    font.underline: !pestana.esInicio && pestana.modelData.actual
                    fuerte: pestana.esInicio || pestana.modelData.actual
                    color: pestana.esInicio && pestana.modelData.actual ? Paleta.barra : Paleta.fondo
                }
                MouseArea {
                    anchors.fill: parent
                    cursorShape: Qt.PointingHandCursor
                    onClicked: Navegacion.ir(pestana.modelData.pagina)
                }
            }
        }
    }
    Texto {
        id: persona
        x: 1816 - width; y: 31
        fuerte: true
        color: Paleta.fondo
        objectName: "barraUsuario"
        text: Navegacion.usuario
    }
    Texto {
        x: persona.x - 32 - width; y: 31
        width: Math.min(implicitWidth, 560)
        elide: Text.ElideRight
        color: Paleta.fondo
        objectName: "barraMision"
        text: Navegacion.mision
    }

    // Salir. Con el dron en el aire no se puede: la puerta sale tachada.
    Rectangle {
        objectName: "salir"
        x: 1840; y: 20
        width: 48; height: 48; radius: 4
        color: Sesion.puedeCerrar ? "transparent" : Paleta.panel
        border.width: 2
        border.color: Sesion.puedeCerrar ? Paleta.fondo : Paleta.borde
        readonly property color tinta: Sesion.puedeCerrar ? Paleta.fondo : Paleta.textoSecundario
        id: salir
        Dibujo { trazo: "M 27 16 L 27 11 L 12 11 L 12 37 L 27 37 L 27 32"; linea: salir.tinta; grosor: 2.5 }
        Dibujo { trazo: "M 12 11 L 20 15 L 20 41 L 12 37 Z"; relleno: salir.tinta }
        Dibujo { trazo: "M 25 24 L 38 24 M 32 18 L 38 24 L 32 30"; linea: salir.tinta; grosor: 2.5 }
        Dibujo { visible: !Sesion.puedeCerrar; trazo: "M 8 42 L 40 6"; linea: salir.tinta }
        MouseArea {
            anchors.fill: parent
            enabled: Sesion.puedeCerrar
            cursorShape: Qt.PointingHandCursor
            onClicked: Sesion.cerrar()
        }
    }
}
