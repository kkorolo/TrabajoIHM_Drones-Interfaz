// Pnr.qml · margen de batería para volver a casa (punto de no retorno). La cuenta la hace la lógica.
import QtQuick
import "."

Rectangle {
    property var datos: ({})
    readonly property bool falta: datos.pnrFalta === true

    height: 48
    color: Paleta.fondo
    Rectangle { x: 80; width: (parent.width - 80) * (parent.datos.pnrParte ?? 0); height: 48; color: Paleta.relleno }
    Rectangle { anchors.fill: parent; color: "transparent"; border.width: parent.falta ? 5 : 3; border.color: parent.falta ? Paleta.alta : Paleta.barra }
    Rectangle {
        width: 80; height: 48
        color: parent.falta ? Paleta.alta : Paleta.barra
        Texto { x: 18; y: 11; tam: 22; fuerte: true; color: Paleta.fondo; text: "PNR" }
    }
    Texto {
        x: 100; y: 11
        objectName: "pnr"
        tam: 22
        fuerte: true
        color: parent.falta ? Paleta.alta : (parent.datos.hace ?? "") !== "" ? Paleta.textoSecundario : Paleta.texto
        text: parent.datos.pnr ?? ""
    }
}
