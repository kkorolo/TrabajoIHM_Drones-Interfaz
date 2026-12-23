// SelectorPrioridad.qml · Alta, Media o Baja. Una sola elegida.
import QtQuick
import "."

Row {
    id: raiz
    property string elegida
    signal elegir(string prioridad)
    spacing: 16
    Repeater {
        model: ["Alta", "Media", "Baja"]
        Boton {
            required property string modelData
            objectName: "prioridad_" + modelData
            width: 136; height: 48
            tam: 20
            principal: raiz.elegida === modelData
            texto: modelData
            onPulsado: raiz.elegir(modelData)
        }
    }
}
