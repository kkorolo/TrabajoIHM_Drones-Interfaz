// PantallaAcceso.qml · F01. Entrada en tres pasos: rol, usuario y contraseña. «Registrarse», en otros tres:
// rol, nombre y usuario, y contraseña (F01-R1 a F01-R3). El paso, las reglas y los errores son de Sesion (C++).
import QtQuick
import Estacion 1.0
import "."

Item {
    id: raiz
    readonly property string paso: Sesion.paso
    readonly property bool registro: paso.startsWith("registro")
    readonly property bool conRoles: paso === "rol" || paso === "registroRol"
    readonly property bool conClave: paso === "contrasena" || paso === "registroClave"
    readonly property bool dosCampos: paso === "registroDatos" || paso === "registroClave"
    property string escritoMal               // lo que había al fallar la entrada. Al escribir otra cosa, el error se va
    // Con un campo vacío, el botón principal no se puede pulsar. Se lee «paso» para repetir la pregunta al cambiar.
    readonly property string falta: paso !== "" ? Sesion.falta(campo.texto, segundo.texto) : ""

    // Cada paso empieza con lo que recuerda la lógica (nunca la contraseña) y el foco en el primer campo
    onPasoChanged: rellenar()
    function rellenar() {
        campo.texto = paso === "usuario" ? Sesion.usuario : paso === "registroDatos" ? Sesion.nombreNuevo : ""
        segundo.texto = paso === "registroDatos" ? Sesion.usuario : ""
        escritoMal = ""
        if (!conRoles)
            campo.escribir()
    }
    function continuar() {
        if (falta !== "")
            return                           // Intro hace lo mismo que el botón, y el botón está deshabilitado
        const uno = campo.texto, dos = segundo.texto
        if (paso === "registroDatos") {
            if (!Sesion.comprobarDatos(uno, dos))
                enfocarError()
        } else if (paso === "registroClave") {
            if (!Sesion.crearUsuario(uno, dos) && paso === "registroClave")
                rellenar()                   // se vacían las dos
        } else {
            const bien = conClave ? Sesion.entrar(uno) : Sesion.comprobarUsuario(uno)
            if (bien)
                return
            if (conClave)
                campo.texto = ""
            escritoMal = campo.texto
            campo.escribir()
        }
    }
    function enfocarError() { (Sesion.errores.nombre === undefined && Sesion.errores.usuario !== undefined ? segundo : campo).escribir() }

    Rectangle {
        // «Usuario creado…», al terminar el registro (F01-RF)
        objectName: "avisoAcceso"
        visible: Sesion.aviso !== ""
        x: 580; y: 204
        width: 760; height: 56
        color: Paleta.fondo
        border.width: 2
        border.color: Paleta.acento
        Texto { anchors.centerIn: parent; fuerte: true; text: Sesion.aviso }
    }

    Rectangle {
        id: tarjeta
        objectName: "tarjetaAcceso"
        x: 580
        y: (1080 - height) / 2
        width: 760
        height: ({ rol: 472, registroRol: 456, registroDatos: 624, registroClave: 624 })[raiz.paso] ?? 528
        color: Paleta.fondo
        border.width: 2
        border.color: Paleta.borde

        Texto { y: 40; width: 760; horizontalAlignment: Text.AlignHCenter; tam: 28; fuerte: true; text: "Estación de tierra · Dron de inspección" }
        Texto {
            y: 84; width: 760; horizontalAlignment: Text.AlignHCenter
            color: Paleta.textoSecundario
            objectName: "pasoAcceso"
            text: (raiz.registro ? "Registrarse · paso " : "Paso ") + (raiz.conRoles ? 1 : raiz.conClave ? 3 : 2) + " de 3"
        }
        Texto {
            y: raiz.conRoles ? 144 : 132
            width: 760; horizontalAlignment: Text.AlignHCenter
            tam: 24; fuerte: true
            objectName: "textoAcceso"
            text: raiz.paso === "rol" ? "¿Cómo quiere entrar?" : raiz.paso === "registroRol" ? "¿Qué rol va a tener?"
                  : (raiz.registro ? "Se registra como " : "Entra como ") + Sesion.rol + (raiz.conClave ? ": " + Sesion.usuario : "")
        }

        // ── Paso 1: el rol ──
        Repeater {
            model: [
                { rol: "piloto", titulo: "Piloto", texto: "Planifica y vuela misiones", x: 88 },
                { rol: "inspector", titulo: "Inspector", texto: "Crea inspecciones y revisa hallazgos", x: 432 }
            ]
            Item {
                id: opcion
                required property var modelData
                visible: raiz.conRoles
                x: modelData.x; y: 200
                Boton {
                    objectName: "rol_" + opcion.modelData.rol
                    width: 240; height: 64
                    principal: true
                    asunto: raiz.paso        // en «Registrarse» es otro botón, aunque se llame igual (D34)
                    texto: opcion.modelData.titulo
                    onPulsado: Sesion.elegirRol(opcion.modelData.rol)
                }
                Texto { y: 80; width: 240; horizontalAlignment: Text.AlignHCenter; tam: 18; text: opcion.modelData.texto }
            }
        }
        Item {
            visible: raiz.paso === "rol"
            Rectangle { x: 48; y: 336; width: 664; height: 1; color: Paleta.borde }
            Texto { x: 88; y: 380; text: "¿Todavía no tiene usuario?" }
            Boton {
                objectName: "registrarse"
                x: 432; y: 360
                width: 240; height: 64
                texto: "Registrarse"
                onPulsado: Sesion.empezarRegistro()
            }
        }

        // ── Pasos 2 y 3: uno o dos campos ──
        Campo {
            id: campo
            objectName: "campoAcceso"
            visible: !raiz.conRoles
            x: 48; y: 228
            nombre: ({ usuario: "Usuario *", registroDatos: "Nombre *", contrasena: "Contraseña *" })[raiz.paso]
                    ?? "Contraseña * · 8 caracteres como mínimo"
            oculto: raiz.conClave
            maximo: raiz.paso === "registroDatos" ? Sesion.largoNombre : 200
            error: raiz.registro ? Sesion.errores[raiz.conClave ? "contrasena" : "nombre"] ?? ""
                                 : texto === raiz.escritoMal ? Sesion.error : ""
            onEditado: Sesion.corregir(raiz.conClave ? "contrasena" : "nombre")
            onAceptado: raiz.continuar()
        }
        Campo {
            id: segundo
            objectName: "campoSegundo"
            visible: raiz.dosCampos
            x: 48; y: 364
            nombre: raiz.conClave ? "Repita la contraseña *" : "Usuario * · sin espacios"
            oculto: raiz.conClave
            maximo: raiz.paso === "registroDatos" ? Sesion.largoUsuario : 200
            error: Sesion.errores[raiz.conClave ? "repetida" : "usuario"] ?? ""
            onEditado: Sesion.corregir(raiz.conClave ? "repetida" : "usuario")
            onAceptado: raiz.continuar()
        }
        Boton {
            objectName: "atras"
            visible: raiz.paso !== "rol"
            x: 48; y: raiz.conRoles ? 344 : raiz.dosCampos ? 500 : 416
            width: 212; height: 64
            texto: "Atrás"
            asunto: raiz.paso
            onPulsado: Sesion.atras()
        }
        Boton {
            objectName: "continuar"
            visible: !raiz.conRoles
            x: 416; y: raiz.dosCampos ? 500 : 416
            width: 296; height: 64
            principal: true
            enabled: raiz.falta === ""
            texto: raiz.paso === "contrasena" ? "Entrar" : raiz.paso === "registroClave" ? "Crear usuario" : "Continuar"
            onPulsado: raiz.continuar()
        }
        Texto {
            objectName: "faltaAcceso"
            visible: !raiz.conRoles && raiz.falta !== ""
            x: 48; y: raiz.dosCampos ? 576 : 492
            width: 664
            horizontalAlignment: Text.AlignRight
            tam: 18
            color: Paleta.textoSecundario
            text: raiz.falta
        }
    }
}
