// PantallaRegistro.qml · F08: todo lo que ha pasado, con cuatro filtros que se suman. Las alarmas se abren (F08-D).
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    property string exportado
    property bool conError: false
    property int alarma: 0                   // la del detalle abierto

    y: Sesion.rol === "piloto" ? 0 : -72     // la inspectora no tiene banda de alarmas y todo sube
    Texto { x: 32; y: 184; tam: 32; fuerte: true; text: "Registro de eventos" }
    AvisoError { x: 640; y: 190; width: 1248; texto: raiz.conError ? Registro.error : "" }
    Row {
        z: 10
        x: 32; y: 288
        spacing: 16
        Repeater {
            model: [{ nombre: "Fecha", campo: "fecha" }, { nombre: "Tipo", campo: "tipo" },
                    { nombre: "Severidad", campo: "severidad" }, { nombre: "Misión", campo: "mision" }]
            Desplegable {
                required property var modelData
                objectName: "filtro_" + modelData.campo
                enabled: Registro.vacio.filtros === true
                nombre: modelData.nombre
                opciones: ({ fecha: Registro.fechas, tipo: Registro.tipos, severidad: Registro.severidades,
                             mision: Registro.misiones })[modelData.campo]
                actual: Registro.filtro[modelData.campo] ?? ""
                onElegido: (posicion) => Registro.elegir(modelData.campo, opciones[posicion])
            }
        }
    }
    Boton {
        objectName: "exportar"
        x: 1592; y: 288
        width: 296; height: 56
        enabled: Navegacion.puedeExportar && Registro.vacio.vacia !== true
        texto: "Exportar"
        onPulsado: {
            raiz.exportado = Registro.exportar()
            raiz.conError = raiz.exportado === ""
        }
    }
    Lista {
        y: 368
        alto: 1080 - raiz.y - y - 32
        rolElegible: "esAlarma"
        pista: "Pulse una alarma para ver su detalle"
        conPista: Registro.vacio.conAlarmas === true
        acciones: (fila) => [fila.alarmaId > 0 ? { x: 1728, texto: "Abrir", principal: true }
                                               : { x: 1728, texto: "Abrir\n(sin detalle)", principal: true, activa: false }]
        onAccion: (posicion, id) => raiz.alarma = modelo.fila(modelo.posicionDe(id)).alarmaId
        modelo: Registro.lista
        columnas: [{ titulo: "Hora", x: 88, rol: "hora", fuerte: true }, { titulo: "Tipo", x: 212, rol: "tipo" },
                   { titulo: "Severidad", x: 352, rol: "severidad", etiqueta: true }, { titulo: "Posición", x: 512, rol: "posicion" },
                   { titulo: "Usuario", x: 772, rol: "usuario" }, { titulo: "Acción", x: 952, rol: "texto" }]
        vacio: Registro.vacio
    }
    Loader {
        z: 200
        y: -raiz.y
        width: 1920; height: 1080
        active: raiz.exportado !== ""
        sourceComponent: Dialogo {
            titulo: "Registro exportado"
            alto: 280
            onCerrado: raiz.exportado = ""
            Texto { x: 32; y: 100; width: 696; elide: Text.ElideMiddle; tam: 22; text: raiz.exportado }
            Boton { objectName: "cerrarDialogo"; x: 516; y: 184; width: 212; height: 64; principal: true; texto: "Cerrar"; onPulsado: raiz.exportado = "" }
        }
    }
    Loader {
        z: 200
        y: -raiz.y
        width: 1920; height: 1080
        active: raiz.alarma > 0
        sourceComponent: DialogoAlarma {
            alarma: raiz.alarma
            // La banda del piloto se ve y se puede usar con el detalle abierto (E3, P08)
            techo: raiz.y === 0 ? 160 : 88
            onCerrado: raiz.alarma = 0
        }
    }
}
