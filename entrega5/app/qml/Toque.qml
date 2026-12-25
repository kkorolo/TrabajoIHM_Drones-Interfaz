// Toque.qml · la última pulsación en un botón: cuándo y dónde. Lo usan Boton.qml y lo que puede salir debajo de
// un botón: el mapa y las opciones del asistente (D27, D34, fallos 22, 33, 36 y 60).
// Es un singleton, como Paleta: un solo objeto para todos los botones.
// La hora es la de la estación (Navegacion.reloj) y el tiempo de espera lo pone la lógica (Navegacion.esperaDobleClic).
pragma Singleton
import QtQuick
import Estacion 1.0

QtObject {
    property Item lienzo                     // donde está el diseño de 1920x1080. Lo pone Main.qml
    property int numero: 0                   // cuántas pulsaciones van. Un botón apunta el número cuando sale o cambia
    property double hora: -1000              // segundos de la estación. Muy atrás: no hay pulsación reciente
    property point sitio: Qt.point(-1, -1)   // en la ventana
    property int cerrado: -1                 // «numero» cuando se cerró el último diálogo: lo de debajo ya estaba ahí
    function apuntar(donde) {
        numero = numero + 1
        hora = Navegacion.reloj()
        sitio = donde
    }
    function reciente() { return Navegacion.reloj() - hora < Navegacion.esperaDobleClic }
    // Es la segunda mitad de un doble clic: hace muy poco se ha pulsado un botón en ese mismo sitio.
    function repetida(donde) {
        return reciente() && Math.abs(donde.x - sitio.x) < 30 && Math.abs(donde.y - sitio.y) < 30
    }
    function destapar() { cerrado = numero }
    function olvidar() { hora = -1000 }      // ha escrito algo: el clic siguiente no es la mitad de un doble clic
}
