// Falta.qml · «Falta: nombre, fecha», encima del botón que está deshabilitado (fallo 79).
// Empieza donde el botón. Si es más ancho que él, acaba donde acaba el botón y crece hacia la izquierda.
import QtQuick
import "."

Texto {
    property Item boton
    x: boton.x + Math.min(0, boton.width - implicitWidth)
    tam: 18
    color: Paleta.textoSecundario
}
