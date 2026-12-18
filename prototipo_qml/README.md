# Prototipo navegable en QML (entrega 4)

Prototipo **sin lógica** de la estación de tierra del dron. Tiene las mismas pantallas, textos y transiciones que el prototipo de Figma, con los cambios de la evaluación simulada del 2026-12-18 (`entrega4/evaluacion_simulada.md`). **Qué se puede pulsar y qué no: `entrega4/funciones_prototipo.md`.** Los datos son de ejemplo. No hay C++ propio ni simulador.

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
- **CU1 · La batería no alcanza** (piloto): Entrar → Volver al vuelo → a los 5 s salta la alarma → Reconocer → Elegir destino → Confirmar destino → Confirmar → Regreso, Aterrizando, Aterrizado → Terminar e ir a Inicio. En «Elegir destino» se puede elegir P2, P1 o «Aterrizar aquí».
- **CU2 · Hallazgo en vuelo** (piloto): desde «Vuelo» sin alarma → Hover → a los 5 s «Foto guardada» → Salir de hover.
- **CU3 y CU4** (inspectora): elegir «Inspector» → Entrar → Inspecciones → Dar acceso (Peñaltar) → Siguiente → Confirmar → Abrir (Línea MT tramo 3) → Alta (4) → marcador 4 → Generar informe → Pasar a firmar → caja de firma → Exportar PDF y JSON → Ir al histórico.

La alarma de CU1 sale una sola vez por sesión. Si el piloto sale de «Vuelo» con la alarma, la banda sigue visible y al volver el vuelo sigue donde estaba. Después de aterrizar, «Volver al vuelo» lleva al vuelo sin alarma (CU2). «Cerrar sesión» lo deja todo como al principio.

Los botones que no están en ningún flujo no hacen nada, como en Figma. Las pantallas que no forman parte de la prueba llevan a «Esta pantalla no forma parte de la prueba» (F00), con un botón «Volver».

## Archivos
| Archivo | Qué hace |
|---|---|
| `main.cpp` | Arranca QML y registra los singletons `Theme` y `Nav` |
| `Main.qml` | Ventana. Un `Loader` carga la pantalla que dice `Nav.pantalla` |
| `Theme.qml` | Singleton con los grises, los colores de las alarmas y los tamaños de letra |
| `Nav.qml` | Singleton con la pantalla actual, el estado de ejemplo (alarma, destino, fase y filtro) y las funciones de navegación |
| `componentes/` | Barra de estado, banda de alarmas, botón, campo, tabla, telemetría, barra PNR, mapa, panel de la alarma… |
| `pantallas/` | Una pantalla por archivo. Los marcos de Figma de una misma pantalla son estados del mismo archivo |

| Pantalla (archivo) | Marcos de Figma |
|---|---|
| `IniciarSesion.qml` | F01, F01-I |
| `InicioPiloto.qml` | F02, F02-T, F02-A0, F02-A |
| `Vuelo.qml` | F07a, F07a2, F07b, F07b2, F07c, F07d, F07e, F07h, F07i y sus variantes (-P1, -A, -C, -S, -H, e2, e3, h2) |
| `RegistroEventos.qml` | F08, F08-A0, F08-A, F08-T, F08-I |
| `HistoricoVuelos.qml` | F09, F09-A0, F09-A |
| `InicioInspector.qml` | F10 |
| `Inspecciones.qml` | F11a, F11b, F11c, F11d |
| `RevisarInspeccion.qml` | F14a, F14b, F14b-M, F14b-B, F14c, F14c-T |
| `Informe.qml` | F15a, F15b, F15c, F15d |
| `HistoricoRevisiones.qml` | F16, F16-E |
| `Relleno.qml` | F00 |

## Diferencias con Figma
Figma manda: primero se cambia Figma y después el QML. El 2026-12-18 se compararon los textos, los tamaños de letra y las posiciones de los marcos con el programa. Un estado que en Figma son varios marcos aquí es un solo marco con propiedades en `Nav.qml`. Quedan estas diferencias:
- **Color de las alarmas.** Figma es todo gris. Aquí la banda con una alarma alta va en rojo con texto blanco (activa y reconocida, igual que en Figma va en negro). E3 reserva el color para las alarmas. Las etiquetas de prioridad (`EtiquetaPrioridad.qml`) tienen rojo, naranja y amarillo para E5.
- **Sin color de acento.** Los botones principales siguen en gris oscuro, como en Figma. Si el grupo quiere un acento, se cambia solo `acento` en `Theme.qml`.
- **Letra.** Figma usa Inter. Aquí se usa la letra del sistema, un poco más estrecha, con los mismos tamaños.
- **Memoria.** Figma no guarda lo que se ha elegido. Aquí sí: el registro de eventos enseña el destino de verdad.
- **Ventana.** Se abre maximizada y el lienzo de 1920 × 1080 se escala para caber en pantallas más pequeñas.

## Qué hay de nuevo respecto a las prácticas
Todo lo demás (Item, Rectangle, Text, Row, Column, Repeater, ListModel, ListView, MouseArea, Timer, componentes propios, singleton de estilos) se vio en las prácticas.
- **`Loader`** (visto en S7 sin código): carga el archivo de la pantalla actual. Al cambiar entre estados de la misma pantalla (por ejemplo F07a → F07b) el archivo no se vuelve a cargar: solo cambian los bindings.
- **Singleton registrado desde C++** con `qmlRegisterSingletonType`. Así no hace falta un archivo `qmldir`. Se importa con `import Prototipo 1.0`.
- **`Canvas`**: dibuja la ruta, la geovalla discontinua, la casa y la firma.
- **`component Nombre: …`** dentro de `PanelAlarma.qml`: un componente pequeño que solo se usa en ese archivo (opciones de destino y cajas).
- **`required property`** en los delegados de `Repeater` y `ListView`: la forma de Qt 6 de leer los datos del modelo.

Asistente: Claude Code (Kyrylo).
