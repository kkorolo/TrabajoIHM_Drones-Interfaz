// Campo.qml · casilla para escribir, con su nombre encima y el error debajo.
import QtQuick
import "."

Item {
    id: raiz
    property string nombre
    property string ayuda                    // en gris, mientras está vacía
    property string error                    // si no está vacío, el borde se pone rojo
    property bool oculto: false              // contraseña
    property bool variasLineas: false
    property int maximo: 200                 // no deja escribir más
    property int tam: 22
    property alias texto: linea.text
    // Botón principal del formulario. Intro hace lo mismo que él (Formularios, regla común).
    property Item boton: null
    readonly property real altoError: aviso.visible ? aviso.height + 6 : 0   // lo que baja lo de debajo
    signal aceptado()
    signal editado()                         // ha escrito la persona, no el programa

    function escribir() { (variasLineas ? parrafo : linea).forceActiveFocus() }

    width: 664
    height: 64

    // La casilla de varias líneas usa otro tipo de QML. Aquí se mantienen iguales los dos textos.
    onVariasLineasChanged: parrafo.text = linea.text

    Texto { y: -28; text: raiz.nombre; tam: 18; color: Paleta.textoSecundario }
    Rectangle {
        anchors.fill: parent
        color: raiz.enabled ? Paleta.fondo : Paleta.panel
        border.width: raiz.error !== "" ? 4 : escribiendo ? 3 : 2
        border.color: raiz.error !== "" ? Paleta.alta : escribiendo ? Paleta.acento : Paleta.borde
        readonly property bool escribiendo: linea.activeFocus || parrafo.activeFocus
    }
    TextInput {
        id: linea
        visible: !raiz.variasLineas
        anchors.fill: parent
        anchors.leftMargin: 16
        anchors.rightMargin: 16
        verticalAlignment: TextInput.AlignVCenter
        clip: true
        activeFocusOnTab: !raiz.variasLineas
        selectByMouse: true
        selectionColor: Paleta.acento
        color: Paleta.texto
        font.family: "Inter"
        font.pixelSize: raiz.tam
        echoMode: raiz.oculto ? TextInput.Password : TextInput.Normal
        maximumLength: raiz.maximo
        onTextChanged: {
            if (parrafo.text !== text)
                parrafo.text = text
        }
        onTextEdited: {                      // solo lo que escribe la persona, no lo que pone el programa (fallo 60)
            Toque.olvidar()
            raiz.editado()
        }
        onAccepted: {
            if (!raiz.visible)
                return                       // la casilla ya no se ve, pero sigue con el foco
            raiz.aceptado()
            if (raiz.boton && raiz.boton.visible)
                raiz.boton.intro()          // deshabilitado, dice por qué (fallo 81)
        }
    }
    Flickable {
        id: hueco
        visible: raiz.variasLineas
        anchors.fill: parent
        anchors.margins: 12
        anchors.leftMargin: 16
        clip: true
        contentHeight: parrafo.height
        boundsBehavior: Flickable.StopAtBounds
        TextEdit {
            id: parrafo
            width: hueco.width
            height: Math.max(implicitHeight, hueco.height)
            activeFocusOnTab: raiz.variasLineas
            wrapMode: TextEdit.Wrap
            textFormat: TextEdit.PlainText
            selectByMouse: true
            selectionColor: Paleta.acento
            color: Paleta.texto
            font.family: "Inter"
            font.pixelSize: raiz.tam
            onTextChanged: {
                // Lo que pone el programa pasa antes por «linea». Si aquí es distinto, lo ha escrito la persona.
                if (linea.text !== text && raiz.variasLineas) {
                    linea.text = text
                    Toque.olvidar()
                }
            }
            // Que se vea siempre la línea en la que se escribe
            onCursorRectangleChanged: {
                if (cursorRectangle.y < hueco.contentY)
                    hueco.contentY = cursorRectangle.y
                else if (cursorRectangle.y + cursorRectangle.height > hueco.contentY + hueco.height)
                    hueco.contentY = cursorRectangle.y + cursorRectangle.height - hueco.height
            }
        }
    }
    Texto {
        x: 16
        y: raiz.variasLineas ? 12 : (raiz.height - height) / 2
        visible: raiz.texto === ""
        text: raiz.ayuda
        tam: raiz.tam
        color: Paleta.textoSecundario
    }
    AvisoError { id: aviso; y: raiz.height + 6; width: raiz.width; texto: raiz.error }
}
