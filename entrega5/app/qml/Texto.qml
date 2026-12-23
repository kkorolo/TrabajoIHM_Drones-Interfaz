// Texto.qml · un texto con la letra del diseño. «fuerte» es la seminegrita.
import QtQuick
import "."

Text {
    property int tam: 20
    property bool fuerte: false

    font.family: "Inter"
    font.pixelSize: tam
    font.weight: fuerte ? Font.DemiBold : Font.Normal
    color: Paleta.texto
    textFormat: Text.PlainText      // lo que escribe la persona no se interpreta como HTML
}
