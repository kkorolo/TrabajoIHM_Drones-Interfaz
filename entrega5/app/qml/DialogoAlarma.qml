// DialogoAlarma.qml · F08-D: el detalle de una alarma del registro (fallo 70). Solo se lee: se atiende en la banda o en
// el panel del asistente. Los textos vienen escritos de Historicos.alarma() (C++).
import QtQuick
import Estacion 1.0
import "."

Dialogo {
    id: raiz
    property int alarma: 0
    property var datos: Historicos.alarma(alarma)
    readonly property string prioridad: datos.prioridad ?? ""

    ancho: 960
    alto: 672
    arriba: techo + (1080 - techo - alto) / 2

    // Si cambia con el detalle abierto (se reconoce o se resuelve), el registro lo anota y aquí se vuelve a leer.
    Connections {
        target: Registro
        function onCambiado() { raiz.datos = Historicos.alarma(raiz.alarma) }
    }

    component Fila: Item {
        id: fila
        property string nombre
        property string valor
        Texto { x: 32; color: Paleta.textoSecundario; text: fila.nombre }
        Texto { objectName: "detalle_" + fila.nombre; x: 272; width: 656; wrapMode: Text.WordWrap; maximumLineCount: 2; elide: Text.ElideRight; text: fila.valor }
    }

    Rectangle {
        x: 32; y: 32
        width: 148; height: 48
        color: Paleta.deAlarma(raiz.prioridad)
        border.width: 2
        border.color: Paleta.sobreAlarma(raiz.prioridad)
        IconoPrioridad { prioridad: raiz.prioridad; tinta: Paleta.sobreAlarma(raiz.prioridad) }
        Texto { x: 48; y: 10; tam: 24; fuerte: true; color: Paleta.sobreAlarma(raiz.prioridad); text: raiz.prioridad.toUpperCase() }
    }
    Texto { objectName: "detalle_mensaje"; x: 196; y: 39; tam: 28; fuerte: true; text: raiz.datos.mensaje ?? "" }
    Repeater {
        model: [["Misión", raiz.datos.mision], ["Dron y piloto", raiz.datos.aparato], ["Fecha y hora", raiz.datos.cuando],
                ["Posición", raiz.datos.donde], ["Reconocida", raiz.datos.reconocida], ["Resuelta", raiz.datos.resuelta]]
        Fila { required property int index; required property var modelData; y: 112 + 36 * index; nombre: modelData[0]; valor: modelData[1] ?? "" }
    }
    Rectangle { x: 32; y: 340; width: 896; height: 1; color: Paleta.borde }
    Texto { x: 32; y: 360; tam: 22; fuerte: true; text: "Qué significa" }
    Repeater {
        model: [["Causa", raiz.datos.causa], ["Consecuencia", raiz.datos.consecuencia], ["Qué hacer", raiz.datos.accion]]
        Fila { required property int index; required property var modelData; y: 400 + 56 * index; nombre: modelData[0]; valor: modelData[1] ?? "" }
    }
    Boton { objectName: "cerrarDialogo"; x: 716; y: 584; width: 212; height: 64; principal: true; texto: "Cerrar"; onPulsado: raiz.cerrado() }
}
