// Telemetria.qml · los datos del dron, siempre en el mismo orden y en el mismo sitio.
// Un dato con alarma toma el color de su prioridad. Sin enlace, todos van atenuados y dicen su edad.
import QtQuick
import "."

Item {
    id: raiz
    property var datos: ({})                 // Tablero.datos
    readonly property string hace: datos.hace ?? ""
    readonly property var alarmas: datos.alarmas ?? {}

    width: 1856
    height: 100

    component Dato: Rectangle {
        id: dato
        property string titulo
        property string nombreAlarma: titulo
        property string clave
        property string valor
        property int tamValor: 28
        property bool destacado: false       // modo MANUAL
        readonly property string alarma: raiz.alarmas[clave] ?? ""
        readonly property string prioridad: alarma === "" ? "" : alarma.charAt(0) + alarma.slice(1).toLowerCase()
        readonly property bool viejo: raiz.hace !== "" && alarma === ""
        readonly property color tinta: alarma !== "" ? Paleta.sobreAlarma(prioridad)
                                       : destacado && !viejo ? Paleta.fondo : viejo ? Paleta.textoSecundario : Paleta.texto
        objectName: "dato_" + (clave === "" ? "rumbo" : clave)
        height: 100
        color: alarma !== "" ? Paleta.deAlarma(prioridad) : viejo ? Paleta.panel : destacado ? Paleta.acento : Paleta.fondo
        border.width: alarma !== "" ? 1 : destacado && !viejo ? 0 : 2
        border.color: Paleta.borde
        Texto {
            x: 12; y: 14
            tam: 18
            color: dato.alarma !== "" || (dato.destacado && !dato.viejo) ? dato.tinta : Paleta.textoSecundario
            text: dato.alarma !== "" ? dato.nombreAlarma + " · " + dato.alarma : dato.titulo
        }
        Texto { objectName: "valor_" + dato.clave; x: 12; y: 40; tam: dato.tamValor; fuerte: true; color: dato.tinta; text: dato.valor }
        Texto { x: 12; y: 75; visible: dato.viejo; tam: 16; fuerte: true; color: Paleta.textoSecundario; text: raiz.hace }
    }

    Dato { width: 192; clave: "posicion"; titulo: "Posición GPS"; nombreAlarma: "Posición"; valor: raiz.datos.posicion ?? ""; tamValor: 20 }
    Dato { x: 204; width: 150; clave: "altitud"; titulo: "Altitud"; valor: raiz.datos.altitud ?? "" }
    Dato { x: 366; width: 150; clave: "velocidad"; titulo: "Velocidad"; valor: raiz.datos.velocidad ?? "" }

    // Brújula: la escala se mueve y el puntero se queda quieto en el centro.
    Dato {
        id: brujula
        readonly property real rumbo: raiz.datos.rumbo ?? 0
        x: 528; width: 400
        clip: true
        Repeater {
            model: 12
            Item {
                id: marca
                required property int index
                readonly property int grados: index * 30
                // Diferencia con el rumbo, entre -180 y 180
                readonly property real giro: ((grados - brujula.rumbo) % 360 + 540) % 360 - 180
                readonly property string letra: ({ 0: "N", 90: "E", 180: "S", 270: "O" })[grados] ?? ""
                visible: Math.abs(giro) < 70
                x: 200 + giro * 2.8
                Rectangle { x: -1; y: 34; width: 2; height: 8; color: Paleta.texto }
                Texto {
                    visible: Math.abs(marca.giro) < 58
                    x: -width / 2; y: 12
                    tam: 18
                    fuerte: marca.letra !== ""
                    color: brujula.viejo ? Paleta.textoSecundario : Paleta.texto
                    text: marca.letra || marca.grados
                }
            }
        }
        Dibujo { x: 193; y: 42; relleno: Paleta.texto; trazo: "M 0 0 L 14 0 L 7 10 Z" }
        Texto { objectName: "valor_rumbo"; x: 200 - width / 2; y: 54; tam: 26; fuerte: true; color: brujula.tinta; text: Math.round(brujula.rumbo) % 360 + "°" }
    }
    Dato { x: 970; width: 180; clave: "bateria"; titulo: raiz.datos.minutos ?? ""; nombreAlarma: "Batería"; valor: raiz.datos.bateria ?? "" }
    Dato { x: 1162; width: 180; clave: "enlace"; titulo: "Enlace"; valor: raiz.datos.enlace ?? "" }
    Dato { x: 1384; width: 190; clave: "mision"; titulo: "Misión"; valor: raiz.datos.waypoint ?? "" }
    Dato { x: 1586; width: 270; clave: "modo"; titulo: "Modo"; valor: raiz.datos.modo ?? ""; destacado: raiz.datos.manual === true }
}
