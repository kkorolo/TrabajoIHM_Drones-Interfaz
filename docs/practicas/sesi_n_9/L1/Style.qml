// Fichero de estilo para el examen. No hay que modificarlo:
// basta con importar la carpeta (import "estilo") y usar Style.<propiedad>.
pragma Singleton
import QtQuick

QtObject {
    // Colores
    readonly property color fondo:        "#1E2A30"   // fondo de la ventana
    readonly property color panel:        "#2B3A42"   // fondo del teclado y del diálogo
    readonly property color tecla:        "#3C4F59"   // tecla en reposo
    readonly property color teclaPulsada: "#5C7380"   // tecla mientras se pulsa
    readonly property color texto:        "#ECEFF1"   // texto de teclas y diálogo
    readonly property color acento:       "#F2A900"   // punto de dígito introducido
    readonly property color puntoVacio:   "#5C7380"   // punto de dígito pendiente
    readonly property color correcto:     "#2E9E5B"   // contraseña correcta
    readonly property color error:        "#D64545"   // contraseña incorrecta

    // Medidas (px)
    readonly property int tamTecla:    72    // ancho y alto de cada tecla
    readonly property int separacion:  12    // espacio entre teclas
    readonly property int margen:      24    // margen interior del panel
    readonly property int radio:       10    // radio de las esquinas
    readonly property int tamPunto:    18    // diámetro de los puntos del visor

    // Tipografía
    readonly property string fuente:   "Sans Serif"
    readonly property int tamFuente:   26
    readonly property int tamFuenteDialogo: 18
}
