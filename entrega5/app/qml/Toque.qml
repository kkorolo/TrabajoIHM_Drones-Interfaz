// Toque.qml · la última pulsación en un botón: cuándo y dónde. Lo usa Boton.qml (D27, fallos 22, 33 y 36).
// Es un singleton, como Paleta: un solo objeto para todos los botones.
// La hora es la de la estación (Navegacion.reloj) y el tiempo de espera lo pone la lógica (Navegacion.esperaDobleClic).
pragma Singleton
import QtQuick

QtObject {
    property int numero: 0                   // cuántas pulsaciones van. Un botón apunta el número cuando sale o cambia
    property double hora: -1000              // segundos de la estación. Muy atrás: no hay pulsación reciente
    property point sitio: Qt.point(-1, -1)   // en la ventana
    function olvidar() { hora = -1000 }      // ha escrito algo: el clic siguiente no es la mitad de un doble clic
}
