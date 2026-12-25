# Entrega 5 · Coordinación

Tablero del coordinador. El diseñador y el desarrollador lo leen antes de empezar.

## Orden
Diseño en Figma → la persona lo aprueba → código QML y C++ → el probador lo compara con el diseño y prueba cada botón → correcciones → la persona lo revisa.

## Diseño
| Pantalla | Marcos | Estado |
|---|---|---|
| Color en todos los marcos de E4 | todos | Hecho en Figma (plugin 3.1) |
| Icono de puerta en lugar de «Cerrar sesión» (profesor, presentación de E4) | todos con barra | Hecho en Figma (plugin 3.1) |
| 3 Seleccionar misión | F03 | Hecho en Figma (plugin 3.1) |
| 4 Preparar misión | F04 | Hecho en Figma (plugin 3.1) |
| 5 Mapas offline | F05 | Hecho en Figma (plugin 3.1) |
| 6 Comprobación prevuelo | F06 | Hecho en Figma (plugin 3.1) |
| 12 Planificar inspección | F12 | Hecho en Figma (plugin 3.1) |
| 13 Seguir vuelo (inspectora) | F13 | Hecho en Figma (plugin 3.1) |
| 7 Vuelo: modo manual, sin enlace, sin GPS, viento, geovalla, batería baja y dos alarmas | F07 | Hecho en Figma (plugin 3.1) |

## Decisiones de Kyrylo (2026-12-23)
| N.º | Decisión |
|---|---|
| D1 | **Inicio de sesión en tres pasos.** 1: solo «Piloto» o «Inspector». 2: solo el usuario. 3: la contraseña, si el usuario existe en ese rol. Si no existe, sale un error y el campo de la contraseña no aparece. Siempre se puede volver atrás |
| D2 | **Las acciones no se repiten en cada fila.** Se pulsa una fila, queda elegida y entonces salen sus botones («Dar acceso», «Abrir»). Igual en todas las listas con botones |
| D3 | **«+1 alarma» tiene que parecer un botón.** Ahora se lee como texto |
| D4 | El vuelo empieza en modo MANUAL |
| D5 | **Todo funciona de verdad:** crear misiones e inspecciones, dar acceso a pilotos, filtros, históricos y registro que se actualizan solos, y fotos reales cargadas del disco en los hallazgos y en el informe |
| D6 | **Un solo dato de ejemplo por lista.** Lo demás lo crean los usuarios. Hacen falta los estados «lista vacía» |
| D7 | La lógica va en C++. El QML solo es interfaz |
| D8 | **Botón «Simulación»** con un menú para provocar situaciones de emergencia en la demostración. Lista abajo |
| D9 | **Ningún botón de adorno.** Todo lo que parece pulsable hace algo de verdad: los 12 puntos de F14, los filtros, las flechas del informe, el mapa y los desplegables. Si algo no se puede usar, sale deshabilitado con el motivo |
| D10 | **El dron se mueve por el mapa** y deja su trayectoria. La ruta prevista y el camino volado se distinguen sin depender solo del color |
| D11 | **La telemetría sale del movimiento:** posición, altitud, velocidad, rumbo, batería, enlace, waypoint y PNR cambian según dónde está el dron. Nada de números sueltos al azar. Como mucho, una variación pequeña con semilla fija, para que la demostración se pueda repetir |
| D12 | **Fuera de la zona permitida (ALM-06):** la geovalla se pone en rojo, con trazo más grueso y texto. Es una alarma alta, así que el rojo cumple E3. El dron para en hover y el piloto elige la salida (E3): **volver a la ruta** (recomendada), volver a casa, aterrizar aquí o salir con la emisora |
| D13 | **Fuera de la ruta (ALM-07):** orden «Volver a la ruta». El dron vuelve al punto más cercano y sigue. La manda el piloto, no va sola, porque se vuela en MANUAL. La alarma se cierra al llegar |
| D14 | **«Nueva misión» es del piloto** (F03 e Inicio). La inspectora crea inspecciones con su ruta y da acceso. Las dos cosas acaban en la misma lista de misiones del piloto |
| D15 | **Cargar la misión desde un archivo:** ruta, geovalla y puntos de emergencia en GeoJSON, y si se quiere, una imagen del mapa de la zona. También se puede dibujar todo a mano. Un archivo no válido dice qué le pasa |
| D16 | **Todo se guarda en SQLite** y sale en las demás pantallas sin reiniciar: misiones, vuelos con su trayectoria y telemetría, alarmas, eventos, fotos e informes |
| D17 | **En «Vuelo», el mapa solo se ve dentro de la geovalla.** El resto del fondo es liso. Antes el mapa del fondo se confundía con el vídeo (Kyrylo, 2026-12-23) |
| D18 | **Hay mapa y hay geovalla, y no son lo mismo.** La geovalla rodea la ruta y los puntos de aterrizaje con un margen, y no cambia. El mapa es más grande y se puede mover y ampliar. El dron nunca sale del mapa: si sale de la geovalla se ve fuera de ella, pero dentro del mapa, y el mapa se mueve para seguirlo. Sustituye a D17: el mapa se ve en todo su recuadro, no detrás del vídeo (Kyrylo, 2026-12-23) |
| D19 | **Más aire y más contraste.** Cabecera algo más alta. Fondo de la pantalla distinto del blanco de las tarjetas, la banda de alarmas, la telemetría, el PNR y el vídeo. Márgenes mayores entre bloques que no son del mismo grupo (Gestalt, proximidad) (Kyrylo, 2026-12-23) |
| D20 | **«Simulación» se tiene que entender sola.** El menú no ocupa el sitio del vídeo ni deja un hueco. El botón dice qué se está simulando (Kyrylo, 2026-12-23) |
| D21 | **Los errores de los formularios van en rojo**, con icono y texto (Kyrylo, 2026-12-23) |
| D22 | **Fotos reales de Kyrylo** (Xtra Challenge) en lugar de los dibujos. Sin caras y sin datos de ubicación (Kyrylo, 2026-12-23) |
| D23 | **Inicio de sesión centrado y con botones más pequeños** (Kyrylo, 2026-12-23) |
| D24 | **«Dato obsoleto» se sustituye por palabras claras**, por ejemplo «hace 4 s» (Kyrylo, 2026-12-23) |
| D25 | **Orden de la telemetría:** vuelo, dron (Batería, Enlace) y misión (Misión, Modo), como en E4. En la página de Figma de E5 los dos últimos grupos salen al revés y hay que corregirlo (confirmado por Isaac, 2026-12-23) |
| D26 | **Banda con varias alarmas:** una alarma sin reconocer va antes que otra ya reconocida de la misma prioridad (coordinador) |
| D27 | **Doble pulsación en un mando:** el mando no acepta otra orden hasta que se confirma la primera (coordinador) |
| D28 | **Sonido de las alarmas:** quedó pendiente en la evaluación de E4 (R02). Suena hasta «Reconocer». La inspectora no lo oye (E3) |
| D29 | **Al acabar la ruta, el dron espera al piloto en hover.** No vuelve solo (Isaac, 2026-12-23) |
| D30 | **Las alarmas de prioridad baja no suenan.** Solo se ven en la banda (Isaac, 2026-12-23) |
| D31 | **«Añadir imagen del mapa» sin foto aérea de ejemplo por ahora.** Si se añade, una foto del PNOA (IGN) citando la fuente (Isaac, 2026-12-23) |
| D32 | **Botones que faltan en el diseño** (borrar la firma, la geovalla o un punto, crear un sector, aviso de comentario sin guardar): no se programan todavía (Kyrylo, 2026-12-23) |
| D33 | **Simulador:** el del profesor no existe (Kyrylo). Se usa el dron de demostración propio (`FuenteDronDemo`). No se presenta como el simulador del profesor (Kyrylo, 2026-12-23) |
| D34 | **Doble pulsación en cualquier botón de paso.** D27 se amplía: un botón que aparece donde se acaba de pulsar otro no acepta la pulsación durante 0,5 s (fallos 22, 33 y 36) (Isaac como coordinador, 2026-12-23) |
| D35 | **Orden en la banda.** Entre dos alarmas de la misma prioridad sin reconocer, va la más nueva. Entre dos altas reconocidas, va antes «Sin enlace» (ALM-03), porque sin enlace no se puede mandar nada. La banda y el panel enseñan siempre la misma. `[Por confirmar]` con el diseño (fallos 3 y 44) |
| D36 | **Detalles sin marco en el diseño**, hechos así hasta que el diseño diga otra cosa: «Falta: …» va debajo del botón principal (fallo 8). El rótulo DRN-01 lleva fondo blanco como los demás rótulos (fallo 11). Con un vuelo en curso, el prevuelo dice «Hay un vuelo en curso» y deja «Iniciar misión» deshabilitado (fallo 28). `[Por confirmar]` |
| D37 | **Sin cambiar por ahora:** punto de emergencia fuera de la geovalla (fallo 24), ALM-07 que salta antes de salir de la geovalla (fallo 42, hay que cambiar una regla), aviso de fin de ruta (fallo 45, no está en el diseño) y la batería al quitar una situación (fallo 48). Doble clic en una fila no abre nada (fallo 26, D2). `[Por confirmar]` por el grupo |
| D38 | **Cámara fija al volver a casa o aterrizar**, también si el dron vuelve solo por perder el enlace. El programa está bien. Se corrige el marco F07-03c en Figma (diseñador, fallo 53, 2026-12-25) |
| D39 | **El panel enseña siempre la alarma de la banda.** Cada alarma alta guarda su paso y vuelve a él. Al cambiar de alarma se cancela la orden sin confirmar (fallo 56, sigue D35, coordinador, 2026-12-25) |
| D40 | **D34 vale para todo lo que se pulsa:** mapa, marcas, filas, opciones y teclado, no solo los botones (fallos 60 y 63, coordinador, 2026-12-25) |
| D41 | **Diálogos de rutas, F14 y F15a vacíos:** textos en la especificación. El QML va por delante de Figma hasta que se dibujen sus marcos (fallos 51 y 59, coordinador, 2026-12-25) |
| D42 | **Actuar también reconoce.** En las alarmas media y baja, mandar la orden que las resuelve las reconoce a la vez. «Reconocer» queda para quien solo quiere darse por enterado. Las altas siguen con su asistente, y las medias y bajas siguen sin panel (E3) (fallo 68, coordinador, aprobado por Kyrylo, 2026-12-25) |
| D43 | **Telemetría con un recuadro por grupo:** vuelo, dron y misión. Vuelve lo de E4 (Gestalt, región común) (Kyrylo, 2026-12-25) |
| D44 | **Inspecciones es para trabajar. El histórico de revisiones es para abrir informes** (E3, I11) (fallo 71, coordinador, aprobado por Kyrylo, 2026-12-25) |
| D45 | **La batería no sube en vuelo.** Al cambiar de situación se queda como está. Solo «Todo normal» la devuelve. Cambia la parte de la batería de D37 (fallo 67, coordinador) |
| D46 | **«Registrarse» en el acceso:** nombre, usuario, contraseña y rol (E2, 2.1. E3, objeto Usuario). Cualquiera puede registrarse como piloto o como inspector. La contraseña tiene 8 caracteres como mínimo (Kyrylo, 2026-12-25) |
| D47 | **Lo elegido lleva borde más grueso y ✓, sin relleno.** El relleno Acento queda para la acción principal. Cambia la decisión del 2026-12-18. Se hacen los fallos 73 a 82 (Kyrylo, 2026-12-25) |
| D48 | **Un botón deshabilitado dice el motivo al pulsarlo.** Sigue sin hacer nada, pero sale un aviso corto, por ejemplo «No se puede cerrar la sesión: hay una misión en curso». Vale para todos los botones deshabilitados. Los mandos de vuelo conservan además su motivo escrito, porque el piloto lo ve sin pulsar (fallo 81. Idea de Kyrylo, 2026-12-25. Kyrylo aprueba también conservar los motivos escritos) |
| D49 | **Dudas del desarrollador (65 a 72).** Se queda como está: espera de 2 s en gris antes de reordenar un destino que vuelve a alcanzar, distancia en metros por debajo de 1 km, y solo mensaje y hora en la banda con el dron en tierra. Cambia: «Qué hacer» del detalle de una alarma nombra el mismo botón que la banda («Valore «Volver a casa»»), y el pie de F16 dice «Pulse una fila para abrir su informe» (coordinador, 2026-12-25) |
| D50 | **Dudas del diseñador (73 a 82).** F09 con una alarma alta: vale Figma, «Reutilizar ruta» y «Abrir» se deshabilitan con «(alarma alta)» (D51) y dicen el motivo al pulsarlos. F04-I: a la inspectora solo se le dice «Falta: ruta», porque lo demás no le impide guardar. F04-P y F04-W: el nombre de la plantilla y la altitud llevan «*» (coordinador, 2026-12-25) |
| D51 | **Ronda 6 (fallos 64 y 83 a 88).** 64: el aviso se queda hasta que se pulsa otra vez «Iniciar misión» o se sale de la pantalla. 83: el botón dice «(alarma alta)», el mismo dato que el aviso, también en F09. 84 y 86: la letra no baja de 18 px, el texto se parte en líneas y, si hay más de tres puntos, se dicen los tres más cercanos y «y N más». 85: la lista dice cuántas alarmas quedan más abajo, y una sin reconocer nunca queda escondida: las que faltan por reconocer van antes, sin cambiar el orden por prioridad entre ellas. 87: un segundo clic a menos de 0,5 s no abre el PDF otra vez. 88: se deja, solo pasa con puntos casi pegados. El nombre con y sin tilde cuenta como distinto (coordinador, 2026-12-25) |
| D52 | **Tramos fuera de la geovalla en F06:** vale la especificación, los tres primeros «y N más», igual que en F04. Desde 8 tramos la fila se cortaba, y al corregir los tres primeros salen los siguientes (coordinador, 2026-12-25) |

### Menú «Simulación» (D8)
Es una herramienta de la demostración, no un mando del dron. No va junto a los mandos ni usa los colores de alarma. Solo provoca el fallo. La alarma la detecta la lógica normal, igual que en un vuelo real.

| Situación | Alarma | Origen |
|---|---|---|
| Batería baja | ALM-02 | Enunciado |
| La batería no alcanza para volver | ALM-01 | Encargo del cliente |
| Pérdida de enlace y recuperación | ALM-03 | Enunciado |
| Pérdida de GPS y recuperación | ALM-04 | Enunciado |
| Viento fuerte | ALM-05 | Enunciado |
| Salida de la geovalla | ALM-06 | Enunciado |
| Fuera de la ruta | ALM-07 | E3 |
| Altitud máxima superada | ALM-08 | E3 |
| Viento fuerte y batería que no alcanza | ALM-05 y ALM-01 | Dos alarmas a la vez |
| Todo normal | — | Quita los fallos provocados |

`[Por confirmar]` ALM-07 y ALM-08 no están entre los fallos del simulador del profesor. Con él quizá no se puedan provocar.

Quién crea qué (E3): el piloto planifica e inicia misiones. La inspectora crea inspecciones y puede crear o editar su ruta, pero no iniciar la misión.

## Reparto de archivos
| Agente | Escribe en |
|---|---|
| Diseñador | `entrega5/plugin_figma/`, `entrega5/especificacion_diseno.md` |
| Desarrollador | `entrega5/app/` |
| Probador | `entrega5/revision/` |
| Coordinador | `entrega5/coordinacion.md` y los .md de la raíz |

## Desarrollo
| Parte | Estado |
|---|---|
| Lógica y base de datos en C++, con pruebas | Hecha. 239 pruebas de lógica y 93 de interfaz (2026-12-25, Kyrylo) |
| Pantallas en QML | Primera versión de todas hecha (2026-12-23) |
| Prueba de las pantallas contra el diseño | Rondas 1 a 6 hechas (2026-12-25). Abiertos a propósito: 24, 26, 42, 43, 45 y 48 (D37) y 88 (D51). Falta comprobar 89 a 92. El 53 es de Figma. Falta la prueba a mano |
| Conexión con el simulador del profesor | No se hace. Kyrylo dice que no existe (2026-12-23). Se usa el dron de demostración propio |

## Partes de la interfaz
Cada parte: el desarrollador la termina → el probador prueba solo esa parte → correcciones. Al final, prueba completa de todo el programa.

| Parte | Qué incluye | Programada | Probada |
|---|---|---|---|
| 1 | Ventana, componentes comunes y acceso por pasos | Sí | Corregida y comprobada (ronda 3) |
| 2 | Vuelo normal: telemetría, PNR, vídeo, mapa y mandos | Sí | Corregida y comprobada (ronda 3) |
| 3 | Alarmas, asistentes de emergencia y simulación | Sí | Corregida y comprobada (ronda 3) |
| 4 | Piloto: inicio, elegir y crear misión | Sí | Corregida y comprobada (ronda 4) |
| 5 | Mapas offline y comprobación prevuelo | Sí | Corregida y comprobada (ronda 4) |
| 6 | Inspectora: inicio, inspecciones, dar acceso y seguir vuelo | Sí | Corregida y comprobada (ronda 4) |
| 7 | Hallazgos, informe en PDF, históricos y registro | Sí | Corregida y comprobada (ronda 4) |
| Final | Prueba completa de todo el programa | — | Hecha con Qt Test, sin pantalla (ronda 4). Falta con ratón, teclado y sonido en un ordenador de verdad |

## Avance del plugin 3.1 (diseñador, 2026-12-23)
- La 3.0 cerraba la pestaña de Figma. La causa no está confirmada. La 3.1 hace pausas, trabaja en 6 partes y guarda el avance en la página.
- Se ejecuta «Continuar» 6 veces, hasta que pone «Hecho». Si Figma se cierra, se recarga y se ejecuta «Continuar» otra vez. «Ver estado» dice dónde se cortó.
- «Empezar de nuevo» rehace la página E5 desde «Wireframes» y borra lo que se haya cambiado a mano en ella. La página «E5 · anterior» ya no existe: se borró tras revisar la nueva.
- Probada en el simulador, también cortándola a medias. Ejecutada en Figma el 2026-12-23: 6 partes, «Hecho», 0 errores y 0 avisos.
- Figma abre `e5_final.js`, que se genera con `python3 plugin_figma/generar.py` (añade las fotos). Solo se edita `e5.js`.
