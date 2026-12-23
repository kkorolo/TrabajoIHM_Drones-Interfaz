// PantallaRevisiones.qml · F16: histórico de revisiones y sus informes.
import QtQuick
import Estacion 1.0
import "."

Item {
    // La fila que llega elegida (la nueva, tras guardar) tiene el foco: Intro la abre (fallo 27).
    Component.onCompleted: {
        tabla.elegida = Navegacion.elegida
        if (tabla.hayElegida)
            tabla.forceActiveFocus()
    }

    Texto { x: 32; y: 112; tam: 32; fuerte: true; text: "Histórico de revisiones" }
    Row {
        x: 32; y: 176
        spacing: 16
        Repeater {
            model: ["Todas", "Pendiente", "Completada"]
            Boton {
                required property int index
                required property string modelData
                objectName: "filtro_" + modelData
                width: 200; height: 56
                enabled: Historicos.vacioRevisiones.filtros === true
                principal: Historicos.filtroEstado === (index > 0 ? modelData : "")
                texto: modelData
                onPulsado: Historicos.filtrarRevisiones(index > 0 ? modelData : "")
            }
        }
    }
    Lista {
        id: tabla
        y: 256
        alto: 792
        modelo: Historicos.revisiones
        columnas: [{ titulo: "Inspección", x: 88, rol: "nombre" }, { titulo: "Estado", x: 516, rol: "estado" },
                   { titulo: "Fecha", x: 828, rol: "fecha" }, { titulo: "Sector", x: 1032, rol: "sector" },
                   { titulo: "Informe", x: 1296, rol: "informe" }]
        vacio: Historicos.vacioRevisiones
        acciones: [{ x: 1728, texto: "Abrir", principal: true }]
        onAccion: (posicion, id) => Navegacion.abrirInspeccion(id)
    }
}
