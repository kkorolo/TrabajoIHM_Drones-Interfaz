// Zona.qml · zona que se pulsa, para lo que no es un Boton: opciones, situaciones, desplegables y «Cerrar sesión».
// El segundo clic de un doble clic no cuenta (D34). Con motivo, no hace nada y dice por qué (fallo 81).
import QtQuick
import Estacion 1.0
import "."

MouseArea {
    id: raiz
    property alias motivo: suMotivo.motivo
    property alias lugar: suMotivo.lugar
    property alias zona: suMotivo.zona
    readonly property bool activa: motivo === ""
    property bool vale: false
    signal pulsada(var raton)

    anchors.fill: parent
    cursorShape: activa ? Qt.PointingHandCursor : Qt.ArrowCursor
    onPressed: (raton) => {
        const donde = mapToItem(null, raton.x, raton.y), segunda = Toque.repetida(donde)
        vale = activa && !segunda
        if (!activa && (!segunda || Aviso.eraDe(suMotivo)))
            suMotivo.decir()
        if (!segunda)
            Toque.apuntar(donde)
    }
    onClicked: (raton) => { if (vale && activa) pulsada(raton) }
    Motivo { id: suMotivo }
}
