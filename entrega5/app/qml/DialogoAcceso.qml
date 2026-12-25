// DialogoAcceso.qml · F11b y F11c: a quién se da acceso y hasta cuándo. En dos pasos: datos y confirmación.
import QtQuick
import Estacion 1.0
import "."

Dialogo {
    id: raiz
    property var inspeccion: ({})
    property bool revisado: false
    readonly property bool confirmando: Accesos.resumen.lineas !== undefined
    readonly property string falta: Accesos.falta(Accesos.usuarioId, fecha.texto, hora.texto)

    titulo: "Dar acceso · " + (inspeccion?.nombre ?? "")
    alto: 624
    Component.onCompleted: {
        Accesos.empezar()
        const propuesta = Accesos.propuesta()
        fecha.texto = propuesta.fecha
        hora.texto = propuesta.hora
    }
    Component.onDestruction: Accesos.cancelar()

    Texto {
        x: raiz.ancho - 32 - width; y: 40
        tam: 18
        color: Paleta.textoSecundario
        text: raiz.confirmando ? "Paso 2 de 2" : "Paso 1 de 2"
    }
    Item {
        visible: !raiz.confirmando
        enabled: !raiz.confirmando           // sin él, la casilla oculta sigue con el foco y un segundo Intro confirmaría
        Campo {
            id: fecha
            objectName: "fechaAcceso"
            x: 32; y: 384
            width: 400
            nombre: "Caduca el *"
            ayuda: "dd-mm-aaaa"
            boton: seguir
            onTextoChanged: raiz.revisado = false
        }
        Campo {
            id: hora
            objectName: "horaAcceso"
            x: 448; y: 384
            width: 280
            ayuda: "hh:mm"
            boton: seguir
            onTextoChanged: raiz.revisado = false
        }
        Texto {
            visible: !aviso.visible && raiz.falta === ""
            x: 32; y: 456
            tam: 18
            color: Paleta.textoSecundario
            text: Accesos.plazo(fecha.texto, hora.texto)
        }
        Falta { id: suFalta; objectName: "falta"; boton: seguir; y: 488; text: raiz.falta }
        AvisoError { id: aviso; x: 32; y: 456; width: 696; texto: raiz.revisado ? Accesos.error : "" }
        Desplegable {
            objectName: "rolAcceso"
            x: 32; y: 252
            width: 696; height: 64
            tam: 22
            nombre: "Rol *"
            opciones: ["Piloto", "Inspector"]
            actual: opciones[Accesos.rol === "piloto" ? 0 : 1]
            onElegido: (posicion) => { raiz.revisado = false; Accesos.elegirRol(posicion === 0 ? "piloto" : "inspector") }
        }
        Desplegable {
            objectName: "usuarioAcceso"
            x: 32; y: 120
            width: 696; height: 64
            tam: 22
            nombre: "Usuario *"
            opciones: Accesos.nombres
            actual: Accesos.usuario
            onElegido: (posicion) => { raiz.revisado = false; Accesos.elegirUsuario(Accesos.usuarios.fila(posicion).id) }
        }
    }
    Item {
        visible: raiz.confirmando
        Texto { x: 32; y: 96; color: Paleta.textoSecundario; text: "Revise el acceso antes de concederlo" }
        Repeater {
            model: Accesos.resumen.lineas ?? []
            Texto { required property int index; required property string modelData; x: 32; y: 144 + index * 56; width: 696; elide: Text.ElideRight; tam: 24; text: modelData }
        }
    }
    Boton {
        objectName: "atrasAcceso"
        x: 32; y: 520
        width: 200; height: 64
        texto: raiz.confirmando ? "Atrás" : "Cancelar"
        onPulsado: raiz.confirmando ? Accesos.cancelar() : raiz.cerrado()
    }
    Boton {
        id: seguir
        objectName: "seguirAcceso"
        x: 528; y: 520
        width: 200; height: 64
        principal: true
        motivo: raiz.falta
        falta: suFalta
        texto: raiz.confirmando ? "Confirmar" : "Siguiente"
        onPulsado: {
            if (!raiz.confirmando) {
                raiz.revisado = true
                Accesos.preparar(raiz.inspeccion.id, Accesos.usuarioId, fecha.texto, hora.texto)
            } else if (Accesos.confirmar()) {
                const id = raiz.inspeccion.id
                Navegacion.accesoDado(Accesos.concedido, id)
                raiz.cerrado()
            }
        }
    }
}
