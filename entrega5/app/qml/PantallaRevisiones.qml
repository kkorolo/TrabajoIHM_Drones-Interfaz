// PantallaRevisiones.qml · F16: histórico de revisiones. «Abrir informe» abre el PDF con el visor del sistema (fallo 71).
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
    Component.onDestruction: Informes.cerrarProblema()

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
                motivo: Historicos.vacioRevisiones.motivoFiltros ?? ""
                elegido: Historicos.filtroEstado === (index > 0 ? modelData : "")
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
        accionesX: 1688
        acciones: (fila) => [{ x: 1688, ancho: 184, principal: true, motivo: fila.aviso,
                               texto: fila.tieneInforme ? "Abrir informe" : "Abrir informe\n(sin informe)" }]
        rolMotivo: "motivo"
        pista: "Pulse una fila para abrir su informe"
        onAccion: (posicion, id) => Informes.abrirInforme(id)
    }

    Loader {
        anchors.fill: parent
        z: 200
        active: Informes.problema.titulo !== undefined
        sourceComponent: Dialogo {                               // F16-F
            id: dialogo
            readonly property var problema: Informes.problema
            readonly property bool conRemedio: (problema.remedio ?? "") !== ""
            objectName: "problemaInforme"
            alto: 360
            titulo: problema.titulo ?? ""
            onCerrado: Informes.cerrarProblema()
            Texto {
                x: 32; y: 92
                width: 696
                wrapMode: Text.Wrap                              // una ruta larga pasa a la línea siguiente
                text: (dialogo.problema.texto ?? "") + (dialogo.conRemedio ? "\n" + dialogo.problema.remedio : "")
            }
            Boton {
                objectName: "cerrarDialogo"
                x: dialogo.conRemedio ? 32 : 516; y: 264
                width: 212; height: 64
                texto: "Cerrar"
                principal: !dialogo.conRemedio
                onPulsado: Informes.cerrarProblema()
            }
            Boton {
                objectName: "irInspeccion"
                visible: dialogo.conRemedio
                x: 432; y: 264
                width: 296; height: 64
                principal: true
                texto: "Ir a la inspección"
                onPulsado: Navegacion.abrirInspeccion(dialogo.problema.inspeccion)
            }
        }
    }
}
