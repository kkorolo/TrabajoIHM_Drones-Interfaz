// PantallaInspecciones.qml · F11: las inspecciones y quién puede volarlas.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    property var conAcceso: null             // la inspección a la que se da acceso

    // La fila que llega elegida (la nueva, tras guardar) tiene el foco: Intro la abre (fallo 27).
    Component.onCompleted: {
        tabla.elegida = Navegacion.elegida
        if (tabla.hayElegida)
            tabla.forceActiveFocus()
    }

    Texto { x: 32; y: 112; tam: 32; fuerte: true; text: "Inspecciones" }
    AvisoLista { y: 104; texto: Navegacion.aviso }
    Row {
        x: 32; y: 176
        spacing: 16
        Repeater {
            model: ["Todas", "Pendiente", "En curso", "Completada"]
            Boton {
                required property int index
                required property string modelData
                objectName: "filtro_" + modelData
                width: 200; height: 56
                enabled: Inspecciones.vacio.filtros === true
                principal: Inspecciones.filtroEstado === (index > 0 ? modelData : "")
                texto: modelData
                onPulsado: Inspecciones.filtrar(index > 0 ? modelData : "")
            }
        }
    }
    Boton {
        objectName: "nuevaInspeccion"
        x: 1592; y: 176
        width: 296; height: 56
        principal: true
        texto: "Nueva inspección"
        onPulsado: Navegacion.nuevaInspeccion()
    }
    Lista {
        id: tabla
        y: 256
        alto: 792
        modelo: Inspecciones.lista
        columnas: [{ titulo: "Inspección", x: 88, rol: "nombre" }, { titulo: "Estado", x: 516, rol: "estado" },
                   { titulo: "Fecha", x: 828, rol: "fecha" }, { titulo: "Sector", x: 1032, rol: "sector" },
                   { titulo: "Pilotos con acceso", x: 1296, rol: "pilotos" }]
        vacio: Inspecciones.vacio
        accionesX: 1568
        acciones: (fila) => [{ x: 1568, texto: fila.accionAcceso, activa: fila.puedeDarAcceso },
                             { x: 1728, texto: "Abrir", principal: true }]
        onAccion: (posicion, id) => {
            if (posicion === 0)
                raiz.conAcceso = modelo.fila(modelo.posicionDe(id))
            else
                Navegacion.abrirInspeccion(id)
        }
    }
    Loader {
        anchors.fill: parent
        active: raiz.conAcceso !== null
        sourceComponent: DialogoAcceso {
            inspeccion: raiz.conAcceso
            onCerrado: raiz.conAcceso = null
        }
    }
}
