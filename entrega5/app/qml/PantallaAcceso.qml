// Acceso.qml · F01. Entrada en tres pasos: rol, usuario y contraseña. Los decide y comprueba Sesion.
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    readonly property bool primero: Sesion.paso === "rol"
    readonly property bool conClave: Sesion.paso === "contrasena"
    property string usuario
    property string escritoMal               // lo que había al fallar. Al escribir otra cosa, el error se va
    // Con el campo vacío, «Continuar» no se puede pulsar. Se lee «paso» para repetir la pregunta al cambiar de paso.
    readonly property string falta: Sesion.paso !== "" ? Sesion.falta(campo.texto) : ""

    function continuar() {
        if (falta !== "")
            return                           // Intro hace lo mismo que el botón, y el botón está deshabilitado
        if (conClave) {
            if (!Sesion.entrar(campo.texto)) {
                campo.texto = ""
                campo.escribir()
            }
        } else {
            usuario = campo.texto
            if (Sesion.comprobarUsuario(campo.texto))
                campo.texto = ""
            campo.escribir()
        }
        escritoMal = campo.texto
    }

    Rectangle {
        x: 580; y: raiz.primero ? 352 : 276
        width: 760; height: raiz.primero ? 376 : 528
        color: Paleta.fondo
        border.width: 2
        border.color: Paleta.borde

        Texto { y: 40; width: 760; horizontalAlignment: Text.AlignHCenter; tam: 28; fuerte: true; text: "Estación de tierra · Dron de inspección" }
        Texto {
            y: 84; width: 760; horizontalAlignment: Text.AlignHCenter
            color: Paleta.textoSecundario
            objectName: "pasoAcceso"
            text: "Paso " + (raiz.primero ? 1 : raiz.conClave ? 3 : 2) + " de 3"
        }
        Texto {
            y: raiz.primero ? 144 : 132
            width: 760; horizontalAlignment: Text.AlignHCenter
            tam: 24; fuerte: true
            objectName: "textoAcceso"
            text: raiz.primero ? "¿Cómo quiere entrar?" : "Entra como " + Sesion.rol + (raiz.conClave ? ": " + raiz.usuario : "")
        }
    }

    Repeater {
        model: [
            { rol: "piloto", titulo: "Piloto", texto: "Planifica y vuela misiones", x: 668 },
            { rol: "inspector", titulo: "Inspector", texto: "Crea inspecciones y revisa hallazgos", x: 1012 }
        ]
        Item {
            id: opcion
            required property var modelData
            visible: raiz.primero
            x: modelData.x; y: 552
            Boton {
                objectName: "rol_" + opcion.modelData.rol
                width: 240; height: 64
                principal: true
                texto: opcion.modelData.titulo
                onPulsado: {
                    campo.texto = ""
                    Sesion.elegirRol(opcion.modelData.rol)
                    campo.escribir()
                }
            }
            Texto { y: 80; width: 240; horizontalAlignment: Text.AlignHCenter; tam: 18; text: opcion.modelData.texto }
        }
    }

    Campo {
        id: campo
        objectName: "campoAcceso"
        visible: !raiz.primero
        x: 628; y: 504
        nombre: raiz.conClave ? "Contraseña *" : "Usuario *"
        oculto: raiz.conClave
        error: texto === raiz.escritoMal ? Sesion.error : ""
        onAceptado: raiz.continuar()
    }
    Boton {
        objectName: "atras"
        visible: !raiz.primero
        x: 628; y: 692
        width: 212; height: 64
        texto: "Atrás"
        onPulsado: {
            Sesion.atras()
            campo.texto = raiz.primero ? "" : raiz.usuario
            campo.escribir()
        }
    }
    Boton {
        objectName: "continuar"
        visible: !raiz.primero
        x: 996; y: 692
        width: 296; height: 64
        principal: true
        enabled: raiz.falta === ""
        texto: raiz.conClave ? "Entrar" : "Continuar"
        onPulsado: raiz.continuar()
    }
    Texto {
        objectName: "faltaAcceso"
        visible: !raiz.primero && raiz.falta !== ""
        x: 996; y: 768
        width: 296
        horizontalAlignment: Text.AlignRight
        tam: 18
        color: Paleta.textoSecundario
        text: raiz.falta
    }
}
