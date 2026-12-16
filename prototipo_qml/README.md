# Prototipo navegable en QML (entrega 4)

Prototipo **sin lógica** de la estación de tierra del dron. Repite las 24 pantallas del prototipo de baja fidelidad de Figma y sus transiciones (`entrega4/wireframes_figma.md`, apartados 4 y 5). Los datos son de ejemplo. No hay C++ propio ni simulador.

## Cómo compilar y ejecutar
Igual que en las prácticas, con qmake.

1. Abrir `PrototipoDron.pro` en Qt Creator.
2. Elegir un kit de Qt 6 (Desktop) y pulsar Ejecutar.

Desde la terminal:

```bash
mkdir build && cd build
qmake ../PrototipoDron.pro
make
```

Solo usa el módulo `quick` (Qt Quick). Probado con Qt 6.12.0 en macOS. Versión de Qt del laboratorio: [Por confirmar].

La ventana se abre maximizada. Las pantallas están dibujadas a 1920 × 1080. Si la pantalla es más pequeña, todo se escala para que se vea entero.

## Cómo probar los flujos
- **CU1 · La batería no alcanza** (piloto): Entrar → Volver al vuelo → a los 5 s salta la alarma → Reconocer → Elegir destino → Confirmar destino → Confirmar → a los 5 s vuelve a «Inicio».
- **CU2 · Hallazgo en vuelo** (piloto): desde «Vuelo» sin alarma → Hover → a los 5 s «Foto guardada» → Salir de hover.
- **CU3 y CU4** (inspectora): elegir «Inspector» → Entrar → Inspecciones → Dar acceso (Peñaltar) → Siguiente → Confirmar → Abrir (Línea MT tramo 3) → Alta (4) → marcador 4 → Generar informe → Pasar a firmar → caja de firma → Exportar PDF y JSON → Cerrar.

La alarma de CU1 sale una sola vez por sesión. Después, «Vuelo» lleva al vuelo sin alarma (CU2). «Cerrar sesión» lo deja todo como al principio.

Los botones que no están en ningún flujo no hacen nada, como en Figma. Las pantallas que no forman parte de la prueba llevan a «Esta pantalla no forma parte de la prueba» (F00), con un botón «Volver».

## Archivos
| Archivo | Qué hace |
|---|---|
| `main.cpp` | Arranca QML y registra los singletons `Theme` y `Nav` |
| `Main.qml` | Ventana. Un `Loader` carga la pantalla que dice `Nav.pantalla` |
| `Theme.qml` | Singleton con los grises, los colores de las alarmas y los tamaños de letra |
| `Nav.qml` | Singleton con la pantalla actual y las funciones `ir()`, `atras()` y `cerrarSesion()` |
| `componentes/` | Barra de estado, banda de alarmas, botón, campo, telemetría, barra PNR, mapa, panel de la alarma… |
| `pantallas/` | Una pantalla por archivo. Los marcos de Figma de una misma pantalla son estados del mismo archivo |

| Pantalla (archivo) | Marcos de Figma |
|---|---|
| `IniciarSesion.qml` | F01, F01-I |
| `InicioPiloto.qml` | F02 |
| `Vuelo.qml` | F07a, F07a2, F07b, F07b2, F07c, F07d, F07e, F07h, F07i |
| `InicioInspector.qml` | F10 |
| `Inspecciones.qml` | F11a, F11b, F11c, F11d |
| `RevisarInspeccion.qml` | F14a, F14b, F14c |
| `Informe.qml` | F15a, F15b, F15c, F15d |
| `Relleno.qml` | F00 |

## Diferencias con Figma
El 2026-12-17 se recorrieron todos los marcos de Figma y el QML se ajustó a ellos (textos, datos de ejemplo, tamaños y posiciones). Solo quedan estas diferencias:
- **Color de las alarmas.** Figma es todo gris. Aquí la banda con una alarma alta va en rojo con texto blanco (activa y reconocida, igual que en Figma va en negro). E3 reserva el color para las alarmas. Las etiquetas de prioridad (`EtiquetaPrioridad.qml`) tienen rojo, naranja y amarillo para E5.
- **Sin color de acento.** Los botones principales siguen en gris oscuro, como en Figma. Si el grupo quiere un acento, se cambia solo `acento` en `Theme.qml`.
- **Barra de F02 sin enlace, GPS ni batería.** En Figma la barra de F02 los enseña. Kyrylo pidió quitarlos (2026-12-17): con el dron en tierra son datos que no valen en ese momento y ya están en la telemetría de «Vuelo».
- **Ventana.** Se abre maximizada y el lienzo de 1920 × 1080 se escala para caber en pantallas más pequeñas.

## Qué hay de nuevo respecto a las prácticas
Todo lo demás (Item, Rectangle, Text, Row, Column, Repeater, ListModel, ListView, MouseArea, Timer, componentes propios, singleton de estilos) se vio en las prácticas.
- **`Loader`** (visto en S7 sin código): carga el archivo de la pantalla actual. Al cambiar entre estados de la misma pantalla (por ejemplo F07a → F07b) el archivo no se vuelve a cargar: solo cambian los bindings.
- **Singleton registrado desde C++** con `qmlRegisterSingletonType`. Así no hace falta un archivo `qmldir`. Se importa con `import Prototipo 1.0`.
- **`Canvas`**: dibuja la ruta, la geovalla discontinua, la casa y la firma.
- **`component Nombre: …`** dentro de `PanelAlarma.qml`: un componente pequeño que solo se usa en ese archivo (opciones de destino y cajas).
- **`required property`** en los delegados de `Repeater` y `ListView`: la forma de Qt 6 de leer los datos del modelo.

Asistente: Claude Code (Kyrylo).
