// PantallaMisiones.qml · F03: elegir misión.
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

    Texto { x: 32; y: 184; tam: 32; fuerte: true; text: "Elegir misión" }
    AvisoLista { y: 176; texto: Navegacion.aviso }

    Row {
        x: 32; y: 248
        spacing: 16
        Repeater {
            model: [{ texto: "Todas", valor: "" }, { texto: "Planificada", valor: "Planificada" }, { texto: "En curso", valor: "En curso" }]
            Boton {
                required property var modelData
                objectName: "filtro_" + modelData.texto
                width: 200; height: 56
                motivo: Misiones.vacio.motivoFiltros ?? ""
                elegido: Misiones.filtroEstado === modelData.valor
                texto: modelData.texto
                onPulsado: Misiones.filtrar(modelData.valor, Misiones.filtroDron)
            }
        }
    }
    Texto { x: 1220; y: 264; text: "Dron" }
    Desplegable {
        objectName: "filtroDron"
        x: 1276; y: 248
        motivo: Misiones.vacio.motivoFiltros ?? ""
        opciones: ["Todos"].concat(Misiones.drones.columna("identificador"))
        actual: opciones[Misiones.filtroDron > 0 ? Misiones.drones.posicionDe(Misiones.filtroDron) + 1 : 0]
        onElegido: (posicion) => Misiones.filtrar(Misiones.filtroEstado, posicion > 0 ? Misiones.drones.fila(posicion - 1).id : 0)
    }
    Boton {
        objectName: "nuevaMision"
        x: 1592; y: 248
        width: 296; height: 56
        principal: true
        texto: "Nueva misión"
        onPulsado: Navegacion.nuevaMision()
    }
    Lista {
        id: tabla
        objectName: "tabla"
        y: 328
        alto: 720
        modelo: Misiones.lista
        columnas: [{ titulo: "Misión", x: 88, rol: "nombre" }, { titulo: "Estado", x: 516, rol: "estado" },
                   { titulo: "Fecha", x: 828, rol: "fecha" }, { titulo: "Dron", x: 1032, rol: "dron" },
                   { titulo: "Acceso hasta", x: 1296, rol: "accesoHasta" }]
        vacio: Misiones.vacio
        accionesX: 1696
        acciones: (fila) => [fila.puedeAbrir ? { x: 1728, texto: "Abrir", principal: true }
                                             : { x: 1696, ancho: 176, texto: fila.accion, principal: true, motivo: fila.aviso }]
        onAccion: (posicion, id) => Navegacion.abrirMision(id)
    }
}
