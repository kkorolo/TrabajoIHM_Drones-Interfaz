// PanelAsistente.qml · panel de la derecha de «Vuelo». Qué se ve y qué textos lleva lo decide Asistente (C++).
// Aquí solo se coloca cada tipo de panel en su sitio.
import QtQuick
import Estacion 1.0
import "."

Rectangle {
    id: raiz
    readonly property string tipo: Asistente.tipo
    readonly property bool conPasos: Asistente.cabecera !== ""
    readonly property bool letraGrande: tipo === "accion" || (tipo === "confirmar" && (Asistente.codigo === "ALM-01" || !Asistente.abierto))
    readonly property bool conFases: tipo === "maniobra" || tipo === "terminada"

    width: 488
    height: 568
    color: Paleta.fondo
    border.width: 2
    border.color: Paleta.borde

    Texto { objectName: "cabeceraAsistente"; x: 24; y: 24; tam: 18; color: Paleta.textoSecundario; text: Asistente.cabecera }
    Texto { objectName: "tituloAsistente"; x: 24; y: raiz.conPasos ? 52 : 32; tam: 30; fuerte: true; text: Asistente.titulo }

    Boton {
        objectName: "reconocer"
        visible: raiz.tipo === "reconocer"
        x: 24; y: 144
        width: 440; height: 96
        principal: true
        texto: "Reconocer"
        asunto: Asistente.codigo
        onPulsado: Asistente.reconocer()
    }

    // Recuadro «ACCIÓN»
    Rectangle {
        visible: Asistente.accion !== ""
        x: 24; y: raiz.tipo === "accion" ? 130 : 104
        width: 440; height: 104
        color: Paleta.acento
        Texto { x: 16; y: 14; tam: 18; color: Paleta.fondo; text: "ACCIÓN" }
        Texto { objectName: "accionAsistente"; x: 16; y: 44; width: 408; elide: Text.ElideRight; tam: 30; fuerte: true; color: Paleta.fondo; text: Asistente.accion }
    }

    // Fases de la maniobra
    Item {
        visible: raiz.conFases
        x: 24; y: 94
        Rectangle { x: 69; y: 15; width: 300; height: 2; color: Paleta.acento }
        Repeater {
            model: ["Regreso", "Aterrizando", "Aterrizado"]
            Item {
                id: fase
                required property int index
                required property string modelData
                readonly property bool actual: Asistente.fase === index + 1
                x: 69 + 150 * index
                Rectangle {
                    x: -16
                    width: 32; height: 32; radius: 16
                    color: fase.actual ? Paleta.acento : Paleta.fondo
                    border.width: 2
                    border.color: Paleta.acento
                    Texto {
                        anchors.centerIn: parent
                        tam: 18
                        fuerte: true
                        color: fase.actual ? Paleta.fondo : Paleta.acento
                        text: Asistente.fase > fase.index + 1 ? "✓" : fase.index + 1
                    }
                }
                Texto { x: -width / 2; y: 36; tam: 18; fuerte: fase.actual; text: fase.modelData }
            }
        }
    }

    Column {
        x: 24
        width: 440
        y: ({ reconocer: 264, enlace: 232, accion: 250, recuperado: 108, maniobra: 178, terminada: 178,
              confirmar: raiz.letraGrande ? 138 : 124 })[raiz.tipo] ?? 104
        spacing: raiz.conFases ? 32 : raiz.letraGrande ? 19 : 16
        Repeater {
            model: Asistente.lineas
            Texto {
                required property var modelData
                width: 440
                wrapMode: Text.WordWrap
                tam: raiz.conFases ? 20 : raiz.letraGrande ? 24 : 22
                fuerte: modelData.fuerte
                text: modelData.texto
            }
        }
    }

    // Opciones para elegir. Hay cinco huecos como mucho, siempre por encima de los botones (fallo 66).
    // Qué va en cada uno y en qué orden lo decide Asistente. Aquí solo se elige el alto: con cinco son más bajos.
    Column {
        id: huecos
        readonly property bool bajos: Asistente.opciones.cuenta > 4
        visible: raiz.tipo === "opciones"
        x: 24; y: 104
        spacing: 16
        Repeater {
            model: Asistente.opciones
            Rectangle {
                id: opcion
                required property var model
                readonly property var datos: model
                readonly property bool recuadro: datos.tipo === "opcion" || datos.tipo === "mas"
                readonly property bool marcada: recuadro && Asistente.elegida === datos.opcion
                objectName: recuadro ? "opcion_" + datos.opcion : datos.tipo === "texto" ? "noDisponibles" : ""
                width: 440; height: huecos.bajos ? 60 : 76
                color: !recuadro ? "transparent" : datos.viable ? Paleta.fondo : Paleta.panel
                border.width: !recuadro ? 0 : marcada ? 5 : 2
                border.color: datos.viable ? Paleta.acento : Paleta.borde
                Texto {
                    visible: opcion.datos.tipo === "opcion"
                    x: 16; y: huecos.bajos ? 5 : 10
                    tam: 22
                    fuerte: true
                    color: opcion.datos.viable ? Paleta.texto : Paleta.textoSecundario
                    text: opcion.datos.titulo
                }
                Texto {
                    visible: opcion.datos.tipo === "opcion"
                    x: 16; y: huecos.bajos ? 32 : 42
                    width: 370
                    elide: Text.ElideRight
                    tam: 18
                    fuerte: opcion.datos.fuerte
                    color: Paleta.textoSecundario
                    text: opcion.datos.detalle
                }
                Texto { visible: opcion.marcada; x: 392; anchors.verticalCenter: parent.verticalCenter; tam: 30; fuerte: true; color: Paleta.acento; text: "✓" }
                Texto { visible: opcion.datos.tipo === "mas"; anchors.centerIn: parent; tam: 22; fuerte: true; color: Paleta.acento; text: opcion.datos.titulo }
                // Los no disponibles: un texto, para que no parezca algo que se pulsa
                Texto {
                    visible: opcion.datos.tipo === "texto"
                    y: huecos.bajos ? 5 : 10
                    width: 440
                    elide: Text.ElideRight
                    tam: 18
                    color: Paleta.textoSecundario
                    text: opcion.datos.titulo + "\n" + opcion.datos.detalle
                }
                MouseArea {
                    anchors.fill: parent
                    enabled: opcion.recuadro && opcion.datos.viable
                    cursorShape: Qt.PointingHandCursor
                    property bool vale: true
                    // D34: sale donde estaba «Reconocer». Y dos clics en «Ver otros destinos» no pasan dos grupos.
                    onPressed: (raton) => {
                        const donde = mapToItem(null, raton.x, raton.y)
                        vale = !Toque.repetida(donde)
                        if (vale)
                            Toque.apuntar(donde)
                    }
                    onClicked: if (vale) Asistente.elegir(opcion.datos.opcion)
                }
            }
        }
    }
    // Enlace recuperado: las opciones son botones y la orden sale al pulsar
    Column {
        visible: raiz.tipo === "recuperado"
        x: 24; y: 192
        spacing: 16
        Repeater {
            model: Asistente.opciones
            Boton {
                required property var model
                objectName: "opcion_" + model.opcion
                width: 440; height: 80
                principal: model.recomendada
                enabled: model.viable
                texto: model.titulo
                onPulsado: Asistente.elegir(model.opcion)
            }
        }
    }

    Boton {
        objectName: "confirmar"
        visible: raiz.tipo === "confirmar"
        x: 24; y: 368
        width: 440
        principal: true
        texto: "Confirmar"
        onPulsado: Asistente.confirmar()
    }
    Boton {
        objectName: "volverAsistente"
        visible: raiz.tipo === "confirmar" || raiz.tipo === "opciones"
        x: 24; y: raiz.tipo === "confirmar" ? 480 : 488
        width: raiz.tipo === "confirmar" ? 212 : 152; height: raiz.tipo === "confirmar" ? 64 : 56
        texto: raiz.tipo === "confirmar" ? "Cancelar" : "Volver"
        onPulsado: Asistente.volver()
    }
    // El botón cuyo texto llega de la lógica
    Boton {
        objectName: "botonAsistente"
        readonly property bool enOpciones: raiz.tipo === "opciones"
        visible: Asistente.boton !== ""
        x: enOpciones ? 192 : 24
        y: enOpciones ? 488 : raiz.tipo === "accion" ? 326 : 464
        width: enOpciones ? 272 : 440
        height: enOpciones ? 56 : raiz.tipo === "accion" ? 80 : 72
        principal: enOpciones || raiz.tipo === "accion" || raiz.tipo === "terminada"
        enabled: !enOpciones || Asistente.puedeConfirmar
        tam: enOpciones && !enabled ? 18 : 22    // con «(elija uno)» son dos líneas
        texto: Asistente.boton
        onPulsado: Asistente.pulsarBoton()
    }
}
