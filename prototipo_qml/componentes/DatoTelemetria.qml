// DatoTelemetria.qml · un dato de la telemetría sobre el mapa (nombre pequeño y valor grande).
import QtQuick
import Prototipo 1.0

Rectangle {
    id: dato
    property string nombre: ""
    property string valor: ""
    property int tamValor: 28

    width: 180
    height: 88
    color: Theme.g0
    border.width: 1
    border.color: Theme.g5

    Text {
        x: 12; y: 8
        text: dato.nombre
        font.pixelSize: Theme.tEtiqueta
        color: Theme.g4
    }
    Text {
        x: 12
        y: 34 + (28 - dato.tamValor) / 2
        width: parent.width - 20
        text: dato.valor
        elide: Text.ElideRight
        font.pixelSize: dato.tamValor
        font.weight: Font.DemiBold
        color: Theme.g5
    }
}
