// IconoPrioridad.qml · cada prioridad tiene su forma: triángulo, rombo o triángulo hacia abajo.
// Así se distinguen sin depender del color.
import QtQuick

Dibujo {
    property string prioridad
    property color tinta
    relleno: tinta
    trazo: prioridad === "Alta" ? "M 26 14 L 37 34 L 15 34 Z"
         : prioridad === "Media" ? "M 26 13 L 37 24 L 26 35 L 15 24 Z" : "M 15 16 L 37 16 L 26 34 Z"
}
