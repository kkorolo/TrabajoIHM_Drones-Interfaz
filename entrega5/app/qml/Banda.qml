// Banda.qml · banda de alarmas. Enseña la más importante, siempre en el mismo sitio (E3, P08).
import QtQuick
import "."

Rectangle {
    id: raiz
    property var alarma: ({})                // vacía = sin alarmas
    property int cuenta: 0
    property bool soloLectura: false         // la inspectora la ve, pero no la atiende
    signal verAlarmas()
    signal reconocer()

    readonly property string prioridad: alarma.prioridad ?? ""
    readonly property bool activa: prioridad !== ""
    readonly property color tinta: Paleta.sobreAlarma(prioridad)
    readonly property bool conReconocer: activa && !soloLectura && alarma.puedeReconocer === true

    width: 1920
    height: 72
    color: Paleta.deAlarma(prioridad)

    Rectangle { visible: !raiz.activa; y: 71; width: parent.width; height: 1; color: Paleta.borde }
    Texto {
        visible: !raiz.activa
        x: 32; y: 18
        tam: 30
        color: Paleta.textoSecundario
        objectName: "bandaVacia"
        text: "Sin alarmas activas"
    }

    Rectangle {
        visible: raiz.activa
        x: 32; y: 12
        width: 148; height: 48
        color: "transparent"
        border.width: 2
        border.color: raiz.tinta
        IconoPrioridad { x: 0; prioridad: raiz.prioridad; tinta: raiz.tinta }
        Texto { objectName: "bandaPrioridad"; x: 48; y: 10; tam: 24; fuerte: true; color: raiz.tinta; text: raiz.prioridad.toUpperCase() }
    }
    Texto {
        visible: raiz.activa
        objectName: "bandaTexto"
        x: 196; y: 18
        width: (ver.visible ? ver.x : 1656) - 220
        elide: Text.ElideRight
        tam: 30
        fuerte: true
        color: raiz.tinta
        text: raiz.alarma.banda ?? ""
    }

    Rectangle {
        id: ver
        objectName: "verAlarmas"
        visible: raiz.cuenta > 1 && !raiz.soloLectura
        x: raiz.conReconocer || reconocida.visible ? 1420 : 1656
        y: 12
        width: 232; height: 48; radius: 4
        color: Paleta.fondo
        border.width: 3
        border.color: Paleta.texto
        Dibujo {
            linea: Paleta.texto
            trazo: "M 16 15 L 18 15 M 16 24 L 18 24 M 16 33 L 18 33 M 25 15 L 40 15 M 25 24 L 40 24 M 25 33 L 40 33"
        }
        Texto { x: 52; y: 12; fuerte: true; text: "Ver " + raiz.cuenta + " alarmas" }
        Dibujo { trazo: "M 207 16 L 215 24 L 207 32"; linea: Paleta.texto }
        MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: raiz.verAlarmas() }
    }
    Texto {
        id: reconocida
        visible: raiz.activa && !raiz.soloLectura && raiz.alarma.reconocida === true
        x: 1888 - width; y: 22
        tam: 22
        fuerte: true
        color: raiz.tinta
        objectName: "bandaReconocida"
        text: "RECONOCIDA " + (raiz.alarma.horaReconocida ?? "")
    }
    Boton {
        objectName: "reconocerBanda"
        visible: raiz.conReconocer
        x: 1688; y: 8
        width: 200; height: 56
        tam: 20
        texto: "Reconocer"
        nota: raiz.alarma.opcional === true ? "opcional" : ""      // la orden del mando también la reconoce (D42)
        asunto: raiz.alarma.codigo ?? ""
        onPulsado: raiz.reconocer()
    }
}
