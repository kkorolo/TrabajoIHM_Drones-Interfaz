# Comprobación de las correcciones · Partes 1 a 3 · Ronda 3

Probador. 2026-12-23. Copia probada: `prueba-ronda3` (instantánea, sin .git).

## Cómo se ha probado
- Compilado desde cero con el Qt 6.4 del sistema y ejecutado con Qt 6.12, sin pantalla. Pruebas de lógica: 102 correctas. Pruebas de interfaz: 17 de 17. Avisos de compilación: solo dos `-Wdangling-reference` en `Navegacion.cpp` (líneas 71 y 96). Ningún aviso de QML.
- La aplicación normal (`EstacionTierra --datos <carpeta de prueba>`) se ha abierto dos veces, 15 s y 8 s, sin avisos de QML.
- Pulsaciones con Qt Test sobre la ventana real, con guiones `guiones/r3_*.txt`. Los guiones usan una copia de la herramienta de guiones con órdenes de más (`ver`, `vigilar`, `doble`, `textos`, `activo`, `rect`, `sql`, `eco`). Está fuera del repositorio, en `/home/claude/r3-herramienta/tst_r3.cpp`. `doble` son dos clics con 0,2 s de vuelo entre ellos.
- Capturas en `capturas/r3_*.jpg`. En las dobles, a la izquierda el programa y a la derecha el marco dibujado con el simulador del plugin.

## (a) Fallos 1 a 17
| Fallo | ¿Corregido? | Cómo lo he comprobado | Captura |
|---|---|---|---|
| 1 | Sí | `r3_f01`. Sit. «Pérdida de enlace», 200 s sin tocar nada. El dron vuelve y aterriza. Sit. «Todo normal»: a los pocos segundos se cierra ALM-03, la banda pone «Sin alarmas activas» y sale «Terminar e ir a Inicio». Al pulsarlo va a Inicio | r3_01 |
| 2 | Sí | `r3_f02` y `r3_f02b`. Con ALM-06, «Volver a la ruta» y confirmar: no salta ALM-07 en la vuelta. ALM-06 se cierra al entrar en la zona y «de nuevo en la ruta» sale al llegar (13 s después). Con ALM-07 sola, la alarma se cierra cuando el dron ya está sobre la ruta en el mapa | r3_02 |
| 3 | Sí | `r3_f03`. ALM-06 reconocida y después «Pérdida de enlace»: la banda pasa a «Sin enlace con el dron», sin reconocer, con «Ver 2 alarmas». `r3_largo`: GPS y después enlace, las dos sin reconocer: va la más nueva (ALM-03). Ver N5 | r3_03 |
| 4 | Sí | `r3_f04`. «Ver 2 alarmas»: la alta pone «Se reconoce en el panel», sin botón. Nada tapa el texto. Igual que F07-2A | r3_04 |
| 5 | Sí | `r3_f05`, `r3_f03`, `r3_f02`. En ALM-01, 03, 04 y 06 no hay `reconocerBanda`. Solo el del panel. «Ver 2 alarmas» en x = 1656, igual que F07b | r3_05 |
| 6 | Sí | `r3_f04`. Lista abierta, reconocer las dos y sit. «Todo normal»: la lista se cierra sola y vuelve el vídeo | r3_06 |
| 7 | Sí | `r3_f04`. Tras la doble, solo «Viento fuerte y batería que no alcanza» lleva ✓ | r3_07 |
| 8 | Sí | `r3_f08`. Con el campo vacío, «Continuar» y «Entrar» deshabilitados y «Falta: usuario» o «Falta: contraseña» debajo. Intro no hace nada. Doble clic en «Continuar»: llega a la contraseña sin error rojo | r3_08 |
| 9 | Sí, con un detalle | `r3_f09`. Tras «Hover» sale «Foto guardada · 18:12» y la marca `foto_1` en el mapa, en la posición del dron. Mientras el dron sigue en hover, la marca queda debajo del símbolo y casi no se ve. Ver N8 | r3_09 |
| 10 | Sí | `r3_f09` y `r3_doble`. Doble clic en «Hover»: el dron queda en hover. También en «Volver a casa», «Aterrizar ya», «Reconocer», «Confirmar opción» y «Confirmar»: el segundo clic no hace nada | — |
| 11 | **No** | El rótulo DRN-01 ya lleva fondo blanco y va encima. Pero ahora tapa el rótulo rojo de la geovalla: se lee «Fuera d DRN-01 permitida» en F07-06a, b, c y d (`r3_f02`, `r3_f03`, `r3_f17`). Sin alarma también se montan: «DRN-01» tapa la parte de abajo de «Geovalla · zona permitida» (`r3_f16b`) | r3_11, r3_12, r3_N_dron_vuelve_solo |
| 12 | Sí | `r3_f02`. En F07-06a, antes de reconocer, ya sale la línea discontinua del dron al waypoint 5 | r3_12 |
| 13 | **No** | `r3_f02`. Al confirmar «Volver a la ruta» el botón pasa a «Simular situación» con ALM-06 activa y el dron todavía fuera. F07-06d pone «Simulando: fuera de la geovalla». En el menú, «Salida de la geovalla» queda sin ✓ y deshabilitada | r3_13 |
| 14 | Sí | `r3_f14`. ALM-01 sin tocar nada hasta el 0 %. El dron aterriza solo y el panel pone «Aterrizado aquí». Al reconocer sale «Terminar e ir a Inicio» | r3_14 |
| 15 | Sí | `r3_f01`. Pone «Estado: aterrizado en casa» | r3_01 |
| 16 | Sí | `r3_f16b`. ALM-06 y ALM-05 a la vez con la lista abierta. Al cerrarse ALM-06 queda la lista sin panel: leyenda en x 1498–1748 y rótulo de la geovalla en x 898–1129. No se tocan | r3_16 |
| 17 | Sí | `r3_f17`. «Mire que no haya personas debajo.» en letra normal, igual que F07-06cA | r3_17 |
| D29 | Sí | `r3_f09`. Al acabar la ruta el dron queda en hover sobre la casa, a 60 m, y sigue así 60 s después. No aterriza solo. Ver N6 | r3_D29 |
| D30 | Sí | `r3_f09`. Lo que expone el programa (`Alarmas::sonido`): ALM-07 (baja) "", ALM-02 y ALM-08 (media) "media", altas "alta". Tras «Reconocer», "" | — |

**Resumen:** 15 de 17 corregidos (con un detalle en el 9). Siguen abiertos el 11 y el 13.

## (b) Fallos nuevos
| N.º | Pantalla | Pasos | Qué debía pasar y de dónde sale | Qué pasa | Captura | Gravedad | Estado |
|---|---|---|---|---|---|---|---|
| N1 | Vuelo, ALM-06 (F07-06a, b) | Sit. «Salida de la geovalla». Esperar ALM-06 (dron en hover fuera). Sin elegir salida, sit. «Viento fuerte» o «Pérdida de enlace» (`r3_f16b`, `r3_inicio`) | El dron sigue en hover hasta que el piloto elige la salida (D12). El menú solo provoca el fallo (D8) | El dron sale solo del hover y vuelve a la ruta. Pone «Orden enviada: hover automático · Estado: volviendo a la ruta», sin orden de nadie. ALM-06 se cierra sin que el piloto elija nada, también sin reconocer. Con el enlace, el panel pide «Enlace recuperado · Elija qué hacer» con el dron ya volviendo. Misma causa que el 13: quitar la situación mueve el dron | r3_N_dron_vuelve_solo, r3_N_alm06_tras_alm03 | Media | Abierto |
| N2 | Vuelo, ALM-03 (F07-03c) | Pasos del fallo 1 | Al volver el enlace, el tramo sin datos va en línea discontinua (especificación, Movimiento del dron) | El tramo del waypoint 4 a la casa, volado sin enlace, sale en línea continua y gruesa, como lo volado | r3_N_tramo_sin_enlace | Leve | Abierto |
| N3 | Vuelo (F07-06a) | Sit. «Salida de la geovalla» (`r3_f02`) | La situación lleva a F07-06a (especificación, Diálogo «Simular una situación») | Durante unos 13 s sale antes ALM-07 «Fuera de la ruta» (baja). Después salta ALM-06 y ALM-07 desaparece. `[Por confirmar]` si se quiere así | — | Leve | Abierto |
| N4 | Vuelo, ALM-06 (F07-06a a d) | Sit. «Salida de la geovalla» | El dron y su trayectoria se ven fuera del borde rojo (especificación, Mapa y geovalla. F07-06a) | El dron para casi encima del borde, justo donde está el rótulo rojo. La trayectoria llega al borde y vuelve: no se ve ningún tramo fuera de la zona | r3_12, r3_16 | Leve | Abierto |
| N5 | Banda y panel (F07) | `r3_f03`: ALM-06 reconocida, después «Pérdida de enlace» y reconocer ALM-03 | Banda y panel hablan de la misma alarma | Con las dos reconocidas, la banda vuelve a «Fuera de la zona permitida» (la más antigua) y el panel sigue con «Sin enlace · Paso 2 de 3». `[Por confirmar]` el orden entre dos altas reconocidas | — | Leve | Abierto |
| N6 | Vuelo, fin de ruta (D29) | Volar la misión de ejemplo hasta el final de la ruta (`r3_f09`) | Se entiende por qué el dron se ha parado | Solo sale «Dron parado en hover». Abajo sigue la última orden del piloto, «Orden enviada: pasar a manual», y «Estado: en vuelo estacionario». Nada dice que la ruta ha terminado. `[Por confirmar]` texto, no hay marco | r3_D29 | Leve | Abierto |
| N7 | Lista de alarmas con una media | `r3_f16b`: ALM-06 y ALM-05 con la lista abierta. Se cierra ALM-06 | Un solo «Reconocer» por alarma (especificación, Decisiones). La lista sale con dos alarmas o más | Queda «Alarmas activas (1)» abierta, y ALM-05 lleva «Reconocer» en la banda y en la lista. `[Por confirmar]` no hay marco | r3_N_dron_vuelve_solo | Leve | Abierto |
| N8 | F07i | «Hover» y esperar la foto | La marca de la foto se ve al lado del dron (F07i) | La marca está debajo del símbolo del dron. Mientras sigue en hover casi no se ve. Se ve bien cuando el dron se va | r3_09 | Leve | Abierto |
| N9 | Vuelo, simulación | Sit. «Batería baja» (39 %) y después otra situación. O la doble (24 %) y «Todo normal» | La telemetría sale del movimiento (D11) | La batería vuelve de golpe al valor de antes: 39 % → 91 %, 24 % → 95 %. `[Por confirmar]` si se acepta en la demostración | — | Leve | Abierto |

Sin fallos graves nuevos.

## (c) Sin probar
- Ratón y teclado de una persona. Todo va con Qt Test, sin pantalla.
- Sonido real: no hay altavoces. Al abrir la aplicación, Qt dice «QSoundEffect: playback of this format is not supported on the selected audio device», que es del equipo sin audio. Solo se ha mirado `Alarmas::sonido`.
- Dos alarmas medias a la vez (ALM-05 y ALM-08) y ALM-07 con ALM-08: el menú quita la situación anterior y la primera alarma se cierra antes de que salte la segunda.
- F07-06bN (salida no viable): con el menú no se puede tener la batería baja y salir de la geovalla a la vez.
- Zoom con dos dedos.
- Programa abierto mucho rato en tiempo real. Se ha usado unos 25 min de tiempo del dron seguidos, con dos vuelos y todas las situaciones, sin fallos ni avisos, pero acelerado. No se ha medido la memoria.
- La inspectora (F13) durante las alarmas.
- El marco se compara con el simulador del plugin, no con la página real de Figma.
