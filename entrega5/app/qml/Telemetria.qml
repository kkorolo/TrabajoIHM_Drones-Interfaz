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
    height: 116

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
        y: 8
        height: 100
        // Sin borde propio: el borde es el del grupo. Solo se rellena si pasa algo.
        color: alarma !== "" ? Paleta.deAlarma(prioridad) : viejo ? Paleta.panel : destacado ? Paleta.acento : Paleta.fondo
        Texto {
            x: 12; y: 14
            tam: 18
            color: dato.alarma !== "" || (dato.destacado && !dato.viejo) ? dato.tinta : Paleta.textoSecundario
            text: dato.alarma !== "" ? dato.nombreAlarma + " · " + dato.alarma : dato.titulo
        }
        Texto { objectName: "valor_" + dato.clave; x: 12; y: 40; tam: dato.tamValor; fuerte: true; color: dato.tinta; text: dato.valor }
        Texto { x: 12; y: 75; visible: dato.viejo; tam: 16; fuerte: true; color: Paleta.textoSecundario; text: raiz.hace }
    }

    // Un recuadro por grupo: vuelo, dron y misión (Gestalt, región común. Fallo 69)
    component Grupo: Rectangle {
        id: grupo
        property var rayas: []               // x de las líneas que separan los datos
        height: 116
        color: Paleta.fondo
        border.width: 2
        border.color: Paleta.texto
        Repeater {
            model: grupo.rayas
            Rectangle { required property var modelData; x: modelData; y: 20; width: 1; height: 76; color: Paleta.borde }
        }
    }

    Grupo {
        objectName: "grupoVuelo"
        width: 932
        rayas: [206, 368, 530]
        Dato { x: 8; width: 192; clave: "posicion"; titulo: "Posición GPS"; nombreAlarma: "Posición"; valor: raiz.datos.posicion ?? ""; tamValor: 20 }
        Dato { x: 212; width: 150; clave: "altitud"; titulo: "Altitud"; valor: raiz.datos.altitud ?? "" }
        Dato { x: 374; width: 150; clave: "velocidad"; titulo: "Velocidad"; valor: raiz.datos.velocidad ?? "" }

        // Brújula: la escala se mueve y el puntero se queda quieto en el centro.
        Dato {
            id: brujula
            readonly property real rumbo: raiz.datos.rumbo ?? 0
            x: 536; width: 388
            Repeater {
                model: 12
                Item {
                    id: marca
                    required property int index
                    readonly property int grados: index * 30
                    // Diferencia con el rumbo, entre -180 y 180
                    readonly property real giro: ((grados - brujula.rumbo) % 360 + 540) % 360 - 180
                    readonly property string letra: ({ 0: "N", 90: "E", 180: "S", 270: "O" })[grados] ?? ""
                    // Una cifra que no cabe entera no se enseña, y su raya tampoco
                    visible: x - cifra.width / 2 >= 4 && x + cifra.width / 2 <= brujula.width - 4
                    x: 194 + giro * 2.8
                    Rectangle { x: -1; y: 34; width: 2; height: 8; color: Paleta.texto }
                    Texto {
                        id: cifra
                        objectName: "cifra_" + marca.grados
                        x: -width / 2; y: 12
                        tam: 18
                        fuerte: marca.letra !== ""
                        color: brujula.viejo ? Paleta.textoSecundario : Paleta.texto
                        text: marca.letra || marca.grados
                    }
                }
            }
            Dibujo { x: 187; y: 42; relleno: Paleta.texto; trazo: "M 0 0 L 14 0 L 7 10 Z" }
            Texto { objectName: "valor_rumbo"; x: 194 - width / 2; y: 54; tam: 26; fuerte: true; color: brujula.tinta; text: Math.round(brujula.rumbo) % 360 + "°" }
        }
    }
    Grupo {
        objectName: "grupoDron"
        x: 956; width: 388
        rayas: [194]
        Dato { x: 8; width: 180; clave: "bateria"; titulo: raiz.datos.minutos ?? ""; nombreAlarma: "Batería"; valor: raiz.datos.bateria ?? "" }
        Dato { x: 200; width: 180; clave: "enlace"; titulo: "Enlace"; valor: raiz.datos.enlace ?? "" }
    }
    Grupo {
        objectName: "grupoMision"
        x: 1368; width: 488
        rayas: [204]
        Dato { x: 8; width: 190; clave: "mision"; titulo: "Misión"; valor: raiz.datos.waypoint ?? "" }
        Dato { x: 210; width: 270; clave: "modo"; titulo: "Modo"; valor: raiz.datos.modo ?? ""; destacado: raiz.datos.manual === true }
    }
}
