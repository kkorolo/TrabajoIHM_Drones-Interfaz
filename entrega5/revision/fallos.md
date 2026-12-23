# Fallos de la aplicación

Los apunta el probador. Solo hay fallos vistos en el programa y que se pueden repetir. Las capturas están en `capturas/`. En las dobles, a la izquierda está el programa y a la derecha el diseño.

## Ronda 1 · 2026-12-23 · Partes 1, 2 y 3
Copia probada: `entregas/parte1`. «Sit.» es una situación del menú «Simular situación».

| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| 1 | Vuelo, ALM-03 (F07-03a, b) | En vuelo, sit. «Pérdida de enlace». Esperar a que el dron vuelva solo y aterrice (unos 100 s). Sit. «Todo normal». Reconocer. También pasa si el enlace se corta con «Aterrizar ya» en curso | Al volver el enlace se cierra la alarma. En tierra sale «Terminar e ir a Inicio» (F07e3-C) | La alarma no se cierra nunca. Enlace 96 % en rojo, «Sin enlace: 0 s» y «Recuperar el enlace», con el dron en tierra. No sale «Terminar e ir a Inicio». Los mandos y la salida están deshabilitados. El vuelo no se puede terminar. Hay que cerrar el programa, y entonces queda Interrumpido | 01 | Grave | Abierto |
| 2 | Vuelo, ALM-06 y ALM-07 (F07-06f, F07-07f) | Sit. «Salida de la geovalla». Reconocer, «Volver a la ruta», confirmar | Al entrar en la zona se cierra la alarma y no queda ninguna (F07-06f). ALM-07 se cierra al llegar a la ruta (D13) | Al entrar salta otra alarma, «Fuera de la ruta», con el piloto ya volviendo. Dura entre 2 y 10 s. A la vez, abajo pone «de nuevo en la ruta · alarma cerrada», y todavía no ha llegado. Con ALM-07 sola, la alarma y ese texto cambian unos 2 s antes de llegar | 02 | Media | Abierto |
| 3 | Banda (F07) | Sit. «Salida de la geovalla» y reconocer. Sin resolverla, sit. «Pérdida de enlace» | La banda enseña la alarma más importante. La nueva, alta y sin reconocer, tiene que verse | La banda sigue con «Fuera de la zona permitida · RECONOCIDA». «Sin enlace» solo sale en el panel. Entre dos altas gana la más antigua, aunque ya esté reconocida. `[Por confirmar]` el orden entre dos altas | 03 | Media | Abierto |
| 4 | F07-2A | Sit. «Viento fuerte y batería que no alcanza». «Ver 2 alarmas» | En la alarma alta pone «Se reconoce en el panel», sin botón | Hay un botón «Reconocer» que tapa la segunda línea de «La batería no alcanza para volver» | 04 | Media | Abierto |
| 5 | F07-01, 03a, 04a, 06a, F07b | Provocar cualquier alarma alta | Un solo «Reconocer», el del panel. La banda no lleva botón (especificación, apartados 1 y 5) | Hay dos: en la banda y en el panel. Pasa con las cuatro alarmas altas. Con dos alarmas, además, «Ver 2 alarmas» cambia de sitio. Misma causa que el 4 | 05 | Media | Abierto |
| 6 | Lista de alarmas (F07-2C) | Abrir la lista y sit. «Todo normal» | Sin alarmas, vuelve el vídeo. No hay marco con la lista vacía | Se queda «Alarmas activas (0)» en el sitio del vídeo hasta pulsar «Cerrar» | 06 | Media | Abierto |
| 7 | Simular una situación (F07-D9) | Sit. «Viento fuerte y batería que no alcanza». Abrir otra vez el menú | Solo hay una situación a la vez y solo ella lleva ✓ | Salen tres con ✓: la doble, «Viento fuerte» y «La batería no alcanza» | 07 | Media | Abierto |
| 8 | Acceso (F01-U, F01-P) | Elegir rol y no escribir nada | Si falta un campo obligatorio, el botón principal está deshabilitado (Formularios, regla común) | «Continuar» y «Entrar» están activos con el campo vacío. Al pulsar sale «Falta: contraseña» en rojo. Con doble clic en «Continuar», la contraseña aparece ya con ese error. `[Por confirmar]` F01 está dibujado solo con el campo lleno | 09 | Media | Abierto |
| 9 | F07i | «Hover» y esperar 2 s a la foto | En el mapa sale una marca donde se hizo la foto | Sale el aviso «Foto guardada», pero el mapa no tiene la marca | 11 | Media | Abierto |
| 10 | Mandos (F07) | Doble clic en «Hover», con 0,2 s entre los dos | El dron se para | Entre un clic y otro, el botón pasa a «Salir de hover». El segundo clic lo suelta y el dron sigue. `[Por confirmar]` si se quiere proteger | — | Media | Abierto |
| 11 | Mapa (F07) | Volar o provocar ALM-04, 06 o 07 cerca de un waypoint o del borde | Los rótulos se leen | El rótulo «DRN-01» o «Última posición» queda encima de la ruta, de un waypoint o de la geovalla. El rótulo de la geovalla tapa «DRN-01 · hace 14 s» | 08 | Leve | Abierto |
| 12 | F07-06a a F07-06c | Sit. «Salida de la geovalla» | Una línea discontinua une el dron con el punto de la ruta al que volvería | No sale antes de confirmar | 05 | Leve | Abierto |
| 13 | F07-06d | Tras confirmar «Volver a la ruta» | El botón sigue en «Simulando: fuera de la geovalla» mientras el dron está fuera | Pasa a «Simular situación» en cuanto se confirma, con la alarma activa | 12 | Leve | Abierto |
| 14 | ALM-01, paso 1 | Sit. «La batería no alcanza» y no tocar nada hasta el 0 % (unos 5 min) | El panel dice lo que hace el dron | El dron aterriza solo y el panel sigue con «Parando el dron», también en tierra. Al reconocer ya sale «Terminar e ir a Inicio» | 10 | Leve | Abierto |
| 15 | ALM-03 | Los pasos del 1 | «Estado: aterrizado en casa» | Pone «aterrizado aquí», y el dron está en casa (0 m). Pasa si no llega ningún dato durante el regreso | — | Leve | Abierto |
| 16 | Mapa con la lista abierta y sin panel | Los pasos del 6 | Se lee «Geovalla · zona permitida» | La leyenda «Prevista / Volada» tapa ese rótulo | 06 | Leve | Abierto |
| 17 | F07-06cA | ALM-06, «Aterrizar aquí» | «Mire que no haya personas debajo.» en letra normal | Sale en negrita | — | Leve | Abierto |

## Lo que vio el coordinador
| Aviso | Resultado |
|---|---|
| 1. Orden de la telemetría | **No confirmado.** En los marcos dibujados con el plugin actual el orden es Batería, Enlace, Misión y Modo, igual que en el programa. Falta mirar si la página de Figma se cambió a mano |
| 2. «Reconocer» tapa el texto | Confirmado. Fallo 4 |
| 3. Dos botones «Reconocer» | Confirmado en las cuatro alarmas altas. Fallo 5 |
| 4. Rótulo y mapa cortado | El rótulo, confirmado. Fallo 11. El corte, no: en esa captura la prueba del desarrollador había arrastrado, centrado y ampliado el mapa antes. Sin tocar el mapa, la geovalla se ve entera (captura 05) |

## Sin probar
- Ratón y teclado de una persona. Las pulsaciones se mandan con Qt Test, sin pantalla. La aplicación normal se ha abierto 8 s y se ha cerrado sin errores, pero no se ha mirado su ventana.
- F07-06bN (salida no viable) y dos alarmas altas a la vez que no sean ALM-06 y ALM-03. El menú no deja provocarlas juntas.
- ALM-05 y ALM-08 a la vez, o dos medias.
- Zoom con dos dedos.
- El programa abierto mucho rato y dos ventanas a la vez. Van en la prueba completa.
- Sonido de las alarmas: el programa no suena. La especificación de E5 no lo pide. `[Por confirmar]`

## Estado al cortar la sesión (2026-12-23)
- La lógica de `entrega5/app/` ya tiene parte de las correcciones, con pruebas nuevas (98 pasan). El fallo 1 se reprodujo antes con una prueba. Falta que el probador lo compruebe.
- Los archivos QML no han cambiado desde la ronda 1. Los fallos de pantalla siguen ahí. Por eso todos los estados de la tabla siguen en «Abierto».
- La ronda 2 (partes 4 a 7) se empezó y no dejó resultados. Se repite. Los guiones de las dos rondas están en `guiones/`. Algunos usan rutas del ordenador de Kyrylo y hay que cambiarlas.
