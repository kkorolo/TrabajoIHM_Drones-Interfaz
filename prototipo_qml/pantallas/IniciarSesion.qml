// F01 y F01-I · Iniciar sesión. Sin barra de estado ni banda.
// F01: piloto («javier»). F01-I: inspectora («elena»). «Entrar» no comprueba la contraseña.
import QtQuick
import Prototipo 1.0
import "../componentes"

Item {
    id: pantalla
    width: 1920; height: 1080
    readonly property bool piloto: Nav.pantalla === "F01"

    Rectangle {
        x: 656; y: 264
        width: 608; height: 552
        color: Theme.g1
        radius: 4
    }

    Text {
        x: 688; y: 296
        width: 544
        text: "Estación de tierra · Dron de inspección"
        // Una sola línea: si no cabe a 32 px, la letra baja hasta 24 px.
        fontSizeMode: Text.HorizontalFit
        minimumPixelSize: 24
        font.pixelSize: Theme.tTitulo
        font.weight: Font.DemiBold
        color: Theme.g5
    }

    // Se recrea al cambiar de rol para que el usuario cambie de «javier» a «elena».
    Campo {
        x: 688; y: 400
        etiqueta: "Usuario"
        valor: pantalla.piloto ? "javier" : "elena"
    }

    Campo {
        x: 688; y: 512
        etiqueta: "Contraseña"
        valor: "contraseña"
        contrasena: true
    }

    Text {
        x: 688; y: 600
        text: "Entrar como"
        font.pixelSize: Theme.tEtiqueta
        color: Theme.g4
    }

    // Selector de rol: el elegido en oscuro.
    Boton {
        x: 688; y: 632
        width: 264; height: 56
        texto: "Piloto"
        tipo: pantalla.piloto ? "principal" : "secundario"
        onPulsado: if (!pantalla.piloto) Nav.ir("F01")
    }
    Boton {
        x: 968; y: 632
        width: 264; height: 56
        texto: "Inspector"
        tipo: pantalla.piloto ? "secundario" : "principal"
        onPulsado: if (pantalla.piloto) Nav.ir("F01-I")
    }

    Boton {
        x: 688; y: 712
        width: 544; height: 72
        texto: "Entrar"
        tipo: "principal"
        onPulsado: Nav.ir(pantalla.piloto ? "F02" : "F10")
    }
}
