# Entrega 5 · Especificación del diseño

Página de Figma: «E5 · Alta fidelidad», en el mismo archivo que la entrega 4. La crea el plugin de `plugin_figma/`. La página «Wireframes» no se cambia.
Hay 324 marcos de 1920x1080: 60 vienen de la entrega 4 y 264 son nuevos. Los componentes están a la izquierda y cada fila de marcos lleva su rótulo.
El código está en `e5.js`. `python3 generar.py` le añade las fotos y escribe `e5_final.js`, que es el que abre Figma. Trabaja en 12 partes. Las seis últimas son los cambios del 2026-12-25: los fallos 65 a 72 y su comprobación, los fallos 73 a 76 y la suya, y los fallos 77 a 91 y la suya. En una página ya terminada, «Continuar» solo hace las que faltan y no rehace nada. No se usa «Empezar de nuevo», porque borra la página y lo que se haya cambiado a mano. Se ejecuta «Continuar» hasta que pone «Hecho». Si Figma se cierra, se recarga el archivo y se ejecuta «Continuar» otra vez. Los números que se ven son de ejemplo.

La lógica va en C++. El QML solo enseña datos y manda órdenes. Por eso cada pantalla indica sus **datos** (lo que C++ expone) y sus **órdenes** (lo que QML pide a C++).

## Cambios del 2026-12-25 (fallos 64 a 66 y 68 a 91)
Los fallos 65 a 72 salen de la prueba a mano de Kyrylo. Los fallos 73 a 82, de los dos repasos con la Gestalt. El 64 y los fallos 83 a 91, de la ronda 6 de pruebas. Este apartado manda sobre los marcos anteriores. Las medidas van en px y los números de ejemplo son de ejemplo.

### 65 · Rótulos del mapa: franja de leyenda
**Decisión.** El rótulo de la geovalla y la leyenda salen del terreno. Van en una franja fija al pie del mapa, donde no se dibuja nada más. Así no pueden tapar nada, con ninguna ruta, zoom ni arrastre.

**Medidas.** La franja está dentro del recuadro del mapa, abajo, a todo el ancho y con 36 de alto. Fondo blanco y una línea de 1 px (Borde) arriba. El terreno, y todo lo que va encima, ocupa el alto del mapa menos 36. Vale también para encuadrar, arrastrar, ampliar y seguir al dron. El recuadro del mapa no cambia de tamaño. En «Vuelo» son 568: 532 de terreno y 36 de franja.

| Elemento de la franja | Muestra | Texto, 18 px |
|---|---|---|
| Geovalla | Línea discontinua de 26 x 4, Texto secundario | «Geovalla · zona permitida» |
| Geovalla con ALM-06 | Recuadro rojo de 26 de alto, con una línea blanca continua de 26 x 6 | «Fuera de la zona permitida», blanco y en negrita, dentro del recuadro |
| Sin geovalla todavía | Ninguna | «Sin geovalla», Texto secundario |
| Ruta prevista | Línea de 26 x 3, Acento | «Prevista» |
| Camino volado | Línea de 26 x 8, Texto | «Volada» |
| Zona del mapa offline | Línea de 26 x 4, Acento | «Zona que se descarga» |

El primer elemento empieza en x 16. Entre muestra y texto hay 8. Entre un elemento y el siguiente, 32. El orden es el de la tabla.

| Mapa | Qué lleva la franja |
|---|---|
| F07, F13 y F09-V | Geovalla, Prevista y Volada |
| F03-N, F04, F04-I y F12 | Geovalla |
| F05 | Geovalla y «Zona que se descarga». A la derecha, a 16 del borde, «Arrastre las esquinas para cambiarla» mientras se puede cambiar |
| F14 y F15 | Sin franja. No tienen geovalla y el mapa ocupa todo el recuadro |

Desaparecen el rótulo de la geovalla y la leyenda de encima del mapa, los dos rótulos de F05 y las opciones para ponerlos dentro o fuera.

**Encuadre automático.** Márgenes dentro del terreno: izquierda 60, derecha 96, abajo 34 y arriba 34. En F04 y F04-I, arriba 108, por las herramientas. Al seguir al dron, el margen es de 80 y a la derecha de 96. Así el dron no pasa por debajo de los botones + y −.

**Rótulos que se mueven con el mapa.** Son «DRN-01», «P2: 22 %», «Tramo 8–10 fuera de la zona» y los de las alarmas de F09-V. Una sola regla para todos:

1. Se colocan en este orden: dron, puntos de aterrizaje, tramo fuera y alarmas.
2. Obstáculos: botones y herramientas, waypoints (con 4 de margen), casa y puntos de emergencia, fotos, el símbolo del dron y los rótulos ya colocados. La línea de la ruta no cuenta.
3. Cada rótulo prueba ocho sitios alrededor de su punto, a 8 de su símbolo: arriba izquierda, arriba derecha, abajo izquierda, abajo derecha, debajo, encima, izquierda y derecha. Los de los puntos de aterrizaje empiezan por «debajo».
4. Se queda en el primero que cabe entero en el terreno y no pisa ningún obstáculo.
5. Mientras su sitio siga libre, no se cambia. Así no salta de lado con cada posición nueva.
6. **Si no cabe en ninguno, el rótulo no se enseña.** Vuelve a salir cuando hay sitio. El símbolo no se quita nunca. No se pierde ningún dato: el del dron está en la telemetría, el de los destinos en el panel, el del tramo en el panel de F04 y el de la alarma en la lista de F09-V.

Los botones y las herramientas van siempre por encima. Si la persona arrastra el mapa y un waypoint queda debajo de un botón, se mueve el mapa otra vez. El encuadre automático no lo deja nunca ahí.

**Motivo.** Nielsen 8 y Wickens (menos elementos encima de lo que se vigila). E3: nada tapa el dron ni los mandos.

### 66 · Elegir destino, con cualquier número de puntos
**Decisión.** Lo que se puede pulsar va junto y arriba. Los destinos no viables dejan de ser recuadros y se juntan en un texto gris al final, con el motivo. «Aterrizar aquí» sale siempre, debajo de los destinos viables. No hay que desplazar nada.

**Medidas del panel (488 x 568).**

| Parte | x | y | Ancho | Alto |
|---|---|---|---|---|
| «Paso 2 de 3 · dron en hover», 18 px | 24 | 24 | 440 | 22 |
| «Elegir destino», 30 px | 24 | 52 | 440 | 36 |
| Huecos | 24 | 104 | 440 | 364 como máximo |
| «Volver» | 24 | 488 | 152 | 56 |
| «Confirmar destino» | 192 | 488 | 272 | 56 |

Hay cinco huecos como mucho, con 16 entre ellos.

| Huecos usados | Alto de cada uno | y de cada hueco | Título, 22 px | Detalle, 18 px |
|---|---|---|---|---|
| Hasta 4 | 76 | 104, 196, 288 y 380 | y 10 | y 42 |
| 5 | 60 | 104, 180, 256, 332 y 408 | y 5 | y 32 |

**Qué va en cada hueco, en este orden.**
1. Destinos viables, del que llega con más batería al que llega con menos. Entre ellos está Casa, si alcanza.
2. Si no caben todos, un botón para ver los demás.
3. «Aterrizar aquí».
4. El texto de los no disponibles, si hay alguno.

Regla para programarlo. V son los destinos viables y N los no viables. Sitio para destinos: S = 4 si N es 0, y S = 3 si N es mayor que 0. Si V cabe en S, salen todos. Si no cabe, salen S − 1 y el botón de ver los demás.

Con ALM-01, Casa sale siempre como no disponible: la alarma salta porque la batería no alcanza para volver.

| Caso | Huecos |
|---|---|
| 3 opciones: P1, Casa y aquí | P1, Aterrizar aquí, texto «No disponibles» |
| 4 opciones (F07c) | P2, P1, Aterrizar aquí, texto «No disponibles» |
| 5 opciones, tres puntos viables (F07c-5) | P2, P3, P1, Aterrizar aquí, texto «No disponibles» |
| 5 opciones, sin GPS, caso de Kyrylo (F07c-G) | Aterrizar aquí, texto «No disponibles» |
| 6 opciones, cuatro puntos viables (F07c-6) | P2, P3, «Ver otros 2 destinos», Aterrizar aquí, texto «No disponibles» |
| 6 opciones, segundo grupo (F07c-6b) | P1, P4, «Ver los primeros destinos», Aterrizar aquí, texto «No disponibles» |

Con más puntos, el botón pasa de grupo en grupo y en el último vuelve al primero.

**Textos exactos.**

| Elemento | Título | Detalle |
|---|---|---|
| Primer destino viable | «P2 · llega con 22 %» | «RECOMENDADO · a 0,6 km», en negrita |
| Otro destino viable | «P1 · llega con 15 %» | «a 0,9 km» |
| «Aterrizar aquí» | «Aterrizar aquí» | «En la vertical del dron» |
| «Aterrizar aquí», sin ningún destino viable | «Aterrizar aquí» | «Única opción · en la vertical del dron», en negrita |
| Ver los demás | «Ver otros 3 destinos». Con uno, «Ver otro destino» | Sin detalle. Texto en Acento, centrado |
| Último grupo de destinos | «Ver los primeros destinos» | Sin detalle |
| No disponibles, 18 px, Texto secundario, sin borde ni fondo | «No disponibles: P1, P3 y Casa». Con uno, «No disponible: Casa» | El motivo: «Sin GPS» o «La batería no alcanza» |

Con más de cinco no disponibles, el texto es «No disponibles: P1, P3, P4, P5 y 2 más».

**Comportamiento.**
- Al abrir sale elegida la primera opción. La elegida lleva borde de 5 en Acento y ✓ a la derecha.
- El orden se decide al abrir el panel y no cambia mientras está abierto. Los números sí se actualizan. Si la batería baja, ninguna opción se mueve debajo del dedo.
- Si un destino deja de ser viable con el panel abierto, se queda en su hueco, gris y sin poder pulsarse. Su título pasa a «P2 · no llega» y la etiqueta del mapa a «P2: no llega». Sin GPS, el título es solo «P2». Su detalle dice «No disponible: la batería no alcanza» o «No disponible: sin GPS». Si era el elegido, no queda ninguno elegido.
- El programa nunca cambia la elección por otra. Sin elección, el botón sale deshabilitado con «Confirmar destino» y, debajo, «(elija uno)».
- Si un destino pasa a ser viable, los huecos se ordenan otra vez. La elección se conserva y no se acepta ninguna pulsación durante 0,5 s (D34).
- «Ver otros N destinos» cambia solo los huecos de destinos. Al cambiar de grupo se quita la elección, si era un destino. Nunca se confirma algo que no se ve.
- Al volver de la confirmación, sale el grupo donde está la opción elegida.
- Si «Aterrizar aquí» es la única, sale elegida, pero también pide confirmar.

**Los demás asistentes** usan las mismas medidas de huecos y botones. En ALM-04 y ALM-06 las opciones son órdenes fijas: cada una se queda en su sitio y la que no se puede usar sale en gris con su motivo, como hasta ahora (F07-06bN). ALM-03 con el enlace recuperado no cambia.

**Motivo.** Es una emergencia: lo que sirve se ve sin buscarlo (E3, P10: ordenar, recomendar y mostrar los no viables. R05). Fitts: huecos más altos si hay pocos. Norman: no se confunde un botón con otro que se ha movido.

Marcos: F07c, F07c-P1 y F07c-A cambian. Nuevos: F07c-5 (cinco opciones), F07c-G (sin GPS), F07c-6 y F07c-6b (seis opciones, primer y segundo grupo) y F07c-N (la elegida deja de ser viable).

### 68 · Alarmas media y baja: qué hay que pulsar
**Decisión.** La banda dice el nombre del botón que responde a la alarma, entre comillas, y ese botón va resaltado en los mandos. «Reconocer» lleva debajo «opcional». Mandar la orden también reconoce (D42). No hay panel nuevo: el asistente es solo para las altas (E3).

| Alarma | Texto de la banda | Si el mando no se puede usar | Mando resaltado | Órdenes que también la reconocen |
|---|---|---|---|---|
| ALM-07 Fuera de la ruta | «Fuera de la ruta · Pulse «Volver a la ruta» · 10:33» | «Fuera de la ruta · Vuelva con la emisora · 10:33» | Volver a la ruta | Volver a la ruta |
| ALM-02 Batería baja | «Batería baja · Termine pronto o pulse «Volver a casa» · 10:36» | «Batería baja · Valore «Aterrizar ya» · 10:36» | Volver a casa | Volver a casa, y Aterrizar ya al confirmarla |
| ALM-05 Viento fuerte | «Viento fuerte · Valore «Volver a casa» · 10:38» | «Viento fuerte · Valore aterrizar · 10:38» | Volver a casa | Volver a casa |
| ALM-08 Altitud máxima superada | «Altitud máxima superada · Descienda con la emisora · 10:40» | No cambia | Ninguno | Ninguna. No hay orden para bajar |

Mientras el dron hace lo que se le ha pedido, la banda lo dice en vez de repetir la petición: «Fuera de la ruta · Volviendo a la ruta · 10:33», «Batería baja · Volviendo a casa · 10:36», «Viento fuerte · Volviendo a casa · 10:38». Si está aterrizando, «… · Aterrizando · 10:36».

**Botón de la banda.** 200 x 56, en x 1688, igual que ahora. Dos líneas: «Reconocer», 20 px en negrita, y «opcional», 16 px. «Opcional» solo sale si hay un mando resaltado que se puede usar. Si no lo hay, pone solo «Reconocer». Por eso en ALM-08 nunca sale. La lista de alarmas («Ver N alarmas») sigue la misma regla. En las altas no sale nunca: ahí reconocer es el paso 1 y es obligatorio.

**Cuándo reconoce la orden.**
- Al aceptarse la orden, no al pulsar. «Aterrizar ya» reconoce ALM-02 al pulsar «Confirmar». Si se cancela, no reconoce nada.
- Las mismas reglas que el botón: si hay una alta sin reconocer, la media o la baja sigue sin reconocer.
- La banda pasa a «RECONOCIDA 10:34», con la hora de la orden, y se quita el sonido. La alarma sigue hasta que acaba el problema: reconocer no es resolver (E3).
- En el registro salen las dos filas: la orden y «Fuera de la ruta · Reconocida», con el nombre del piloto.
- «Hover» no reconoce ninguna alarma.

**ALM-08 es distinta.** La estación no tiene orden para bajar. La banda manda a la emisora, no se resalta ningún mando y el único botón es «Reconocer». La alarma se cierra sola al bajar del límite.

**Motivo.** Norman, visibilidad: el texto y el botón se llaman igual. Un solo paso para resolver. E3: solo las altas abren panel.

### 69 · Telemetría en tres recuadros
**Decisión.** Un recuadro blanco por grupo, con borde oscuro, como en la entrega 4. Dentro, los datos van sin borde propio y se separan con una línea fina. No llevan título: en la entrega 4 no lo llevaban, cada dato ya tiene su nombre y «Misión» saldría dos veces.

**Medidas.** El bloque pasa de y 184 y alto 100 a **y 176 y alto 116**. Queda a 16 de la banda y a 12 del PNR. No se mueve nada más.

| Recuadro | x en la pantalla | Ancho | Datos: x dentro del recuadro y ancho |
|---|---|---|---|
| Vuelo | 32 | 932 | Posición GPS 8 y 192. Altitud 212 y 150. Velocidad 374 y 150. Brújula 536 y 388 |
| Dron | 988 | 388 | Batería 8 y 180. Enlace 200 y 180 |
| Misión | 1400 | 488 | Misión 8 y 190. Modo 210 y 270 |

- Entre recuadros hay 24. Borde de 2 px, color Texto. Fondo blanco.
- Cada dato mide 100 de alto y va en y 8. Lo de dentro no cambia de sitio.
- La brújula pasa de 400 a 388. Su centro está en 194.
- En la brújula, una cifra de la escala que no cabe entera no se enseña.
- Entre dos datos del mismo recuadro hay una línea de 1 px, color Borde, en el medio del hueco de 12. Va de y 20 a y 96.

| Estado | Cómo se ve |
|---|---|
| Normal | Dato sin fondo ni borde |
| Con alarma | El dato entero se rellena con el color de su prioridad y pone «Batería · ALTA». El recuadro del grupo no cambia de color |
| Dato viejo | El dato se rellena con Panel, texto en Texto secundario y «hace 4 s». El recuadro sigue blanco |
| MANUAL | El dato «Modo» se rellena con Acento y texto blanco |
| Sin GPS | «Posición» con su alarma. Los demás datos, igual que ahora |

Igual en F07 y en F13.

**Motivo.** Gestalt, región común. El piloto mira la telemetría de reojo y tiene que saber en qué grupo está el dato (Kyrylo, entrega 1).

### 70 · Registro de eventos: abrir una alarma
**Decisión.** Solo se abren las filas de tipo «Alarma». Las demás ya enseñan todo lo que se guarda de ellas. Se usa el patrón de siempre: se pulsa la fila, queda elegida y sale «Abrir».

**Lista (F08).**
- Las filas de alarma llevan el círculo a la izquierda. Las demás no lo llevan, no se pueden pulsar y el cursor no cambia.
- Columnas en x: Hora 88, Tipo 212. Severidad 352, Posición 512, Usuario 772 y Acción 952 no cambian.
- Fila elegida: fondo Panel, borde Acento, ✓ y «Abrir» en x 1728, de 144 x 48. El texto de «Acción» se corta con «…» antes del botón.
- Las flechas pasan de una alarma a otra y se saltan las demás filas. Intro y doble clic abren.
- Debajo de la lista: «Pulse una alarma para ver su detalle». No sale si no hay ninguna alarma en la lista.
- Las filas «Activa», «Reconocida» y «Resuelta» de una alarma abren el mismo detalle.
- Cada evento de tipo «Alarma» guarda desde ahora qué alarma es. En los eventos antiguos se busca por misión, mensaje y hora. Si no se encuentra, «Abrir» sale deshabilitado con «(sin detalle)».

**Detalle (F08-D).** Diálogo de 960 x 672 centrado en x. En el piloto va en y 284 y en la inspectora en y 248. La capa oscura empieza debajo de la banda (y 160) y, en la inspectora, debajo de la barra (y 88). Así la banda se ve y se puede usar con el detalle abierto (E3, P08).

| Parte | x | y | Contenido |
|---|---|---|---|
| Prioridad | 32 | 32 | Recuadro de 148 x 48 con el color, el icono y «ALTA», «MEDIA» o «BAJA», como en la banda |
| Mensaje, 28 px en negrita | 196 | 39 | «La batería no alcanza para volver» |
| Datos, 20 px. Nombre en x 32 y valor en x 272. Una fila cada 36 | 32 | 112 | Los seis de abajo |
| Línea | 32 | 340 | 896 x 1, Borde |
| «Qué significa», 22 px en negrita | 32 | 360 | |
| Causa, Consecuencia y Qué hacer. Nombre en x 32 y valor en x 272, ancho 656. Una fila cada 56, dos líneas como mucho | 32 | 400 | Del catálogo, por el código de la alarma |
| «Cerrar», principal, 212 x 64 | 716 | 584 | Cierra y vuelve a la lista con la fila elegida |

| Dato | Sale de | Si falta |
|---|---|---|
| Misión | El vuelo de la alarma | — |
| Dron y piloto | El vuelo de la alarma: «DRN-01 · Javier» | — |
| Fecha y hora | `hora`: «25-12-2026 · 11:17» | — |
| Posición | `latitud` y `longitud` | «Sin posición GPS» |
| Reconocida | `reconocida_en` y `reconocida_por`: «11:17 · Javier» | Si sigue activa, «Todavía no». Si ya está resuelta, «No se reconoció» |
| Resuelta | `resuelta_en`: «11:19» | «Todavía no. La alarma sigue activa» |

- Es solo lectura: no lleva «Reconocer» ni ningún campo (E3, P14). Una alarma activa se atiende en la banda o en el panel.
- El estado («Activa» o «Cerrada») no lleva fila propia. Ya lo dice «Resuelta» (un dato, un sitio).
- El código ALM-01 no se enseña. E3 pide alarmas sin códigos.
- Si la alarma cambia con el detalle abierto, los datos cambian solos.
- Se cierra con «Cerrar», con Escape y al cambiar de página.
- La inspectora ve el mismo detalle.

Marcos: F08 y sus estados cambian. Nuevos: F08-S y F08-D (piloto), F08-IS y F08-ID (inspectora). En Figma las dos filas de alarma llevan al marco con la de las 10:42 elegida. En la aplicación queda elegida la que se pulsa.

### 71 · Histórico de revisiones: abrir el informe
**Decisión.** En «Inspecciones», «Abrir» lleva a trabajar en la inspección y no cambia. En el histórico, el botón se llama **«Abrir informe»** y abre el PDF (E3, I11. D44). Con nombres distintos se ve que hacen cosas distintas.

| Caso | Botón de la fila elegida | Qué pasa |
|---|---|---|
| Hay informe | «Abrir informe», principal, 184 x 48 en x 1688 | Se abre el último PDF exportado, con el visor del sistema. La aplicación no cambia de pantalla |
| No hay informe | «Abrir informe» con «(sin informe)» debajo, deshabilitado, 16 px | Debajo de la lista: «Esta inspección todavía no tiene informe. Se hace en «Inspecciones».» |
| El archivo ya no existe | «Abrir informe», principal | Diálogo F16-F. Se comprueba al pulsar |
| El sistema no puede abrirlo | «Abrir informe», principal | El mismo diálogo, con otro título y otro texto |

Doble clic e Intro hacen lo mismo que el botón. Si está deshabilitado, sacan el aviso del fallo 81.

**Diálogo F16-F, 760 x 360.** Título 28 px en (32, 32). Texto 20 px en (32, 92), ancho 696. Botones de 64 de alto en y 264: «Cerrar» en x 32, de 212, y el principal «Ir a la inspección» en x 432, de 296.

| Título | Texto |
|---|---|
| «No se encuentra el informe» | «El archivo no está en /Informes/Linea_MT_tramo3.pdf. Puede que se haya movido o borrado.» En otra línea: «Para hacerlo otra vez, vaya a la inspección y pulse «Generar informe».» |
| «No se puede abrir el informe» | «Este ordenador no tiene ningún programa para abrir el PDF. El archivo está en /Informes/Linea_MT_tramo3.pdf.» Solo lleva «Cerrar», en x 516 |

«Ir a la inspección» abre F14 de esa inspección. Una ruta larga pasa a la línea siguiente. No se usa el rojo: no es una alarma ni un error de formulario.

Las misiones que crea el piloto no salen en estas listas. No son inspecciones (D14). Por eso «Misión de ejemplo» no aparece.

Marcos: F16-S, F16-CS, F16-ES y F16-ECS cambian. Nuevos: F16-F y F16-V. F16-V solo existe en Figma: representa el visor del sistema y no se programa.

### 72 · Registrarse
**Decisión.** Registro en tres pasos, con la misma tarjeta que la entrada: rol, nombre y usuario, y contraseña. Al terminar sale el paso de la contraseña de la entrada, con el rol y el usuario ya puestos. Origen: entrega 2 (2.1) y entrega 3 (objeto Usuario). Cualquiera puede registrarse como piloto o como inspector (D46).

**F01, paso 1 de la entrada.** La tarjeta pasa de 760 x 376 a **760 x 472**, centrada (y 304). Lo de dentro no se mueve. Se añade, dentro de la tarjeta: una línea de 664 x 1 en (48, 336), el texto «¿Todavía no tiene usuario?», 20 px, en (88, 380) y el botón secundario «Registrarse», 240 x 64, en (432, 360). Solo sale en este paso.

| Marco | Paso | Tarjeta | Contenido |
|---|---|---|---|
| F01-R1 | «Registrarse · paso 1 de 3» | 760 x 456, y 312 | «¿Qué rol va a tener?». Botones «Piloto» e «Inspector» y sus textos, donde están en F01. «Atrás», 212 x 64, en (48, 344) |
| F01-R2 | «Registrarse · paso 2 de 3» | 760 x 624, y 228 | «Se registra como piloto» o «Se registra como inspector». «Nombre *» en y 228 y «Usuario *» en y 364, los dos de 664 x 64 en x 48. Botones en y 500: «Atrás» y «Continuar» |
| F01-R3 | «Registrarse · paso 3 de 3» | 760 x 624, y 228 | «Se registra como piloto: marta». «Contraseña *» en y 228 y «Repita la contraseña *» en y 364. Botones en y 500: «Atrás» y «Crear usuario» |

El título, el paso, la pregunta y los botones llevan los tamaños de la entrada. «Falta: …» va debajo del botón principal, en y 576. Nombre de campo con ayuda, en la misma línea: «Usuario * · sin espacios» y «Contraseña * · 8 caracteres como mínimo».

| Campo | Regla | Error, debajo del campo |
|---|---|---|
| Nombre | Obligatorio | Botón deshabilitado y «Falta: nombre» |
| Nombre | 40 caracteres como máximo | El campo no deja escribir más |
| Nombre | No se repite. El registro de eventos y «Dar acceso» enseñan el nombre | «Ya hay alguien con ese nombre. Añada un apellido.» |
| Usuario | Obligatorio | «Falta: usuario» |
| Usuario | 20 caracteres como máximo | El campo no deja escribir más |
| Usuario | Sin espacios en medio | «El usuario no puede llevar espacios.» |
| Usuario | No se repite en ningún rol. Mayúsculas y minúsculas son iguales | «Ese usuario ya existe. Elija otro.» |
| Contraseña | Obligatoria | «Falta: contraseña» |
| Contraseña | 8 caracteres como mínimo (D46) | «Escriba 8 caracteres como mínimo.» |
| Repita la contraseña | Obligatoria | «Falta: repetir la contraseña» |
| Repita la contraseña | Igual que la anterior | «Las dos contraseñas no son iguales. Escríbalas otra vez.» |
| Guardar | La base de datos lo guarda | «No se ha podido guardar el usuario. Inténtelo otra vez.» Debajo de «Repita la contraseña» |

- Si faltan dos campos, se dicen los dos: «Falta: nombre, usuario» en F01-R2 y «Falta: contraseña, repetir la contraseña» en F01-R3. El rol se elige en F01-R1, así que «Falta: usuario, rol» no llega a salir en pantalla.
- El nombre y el usuario se comprueban al pulsar «Continuar» en F01-R2, no al final. Así el error sale en su paso. Se vuelven a comprobar al crear.
- Los espacios del principio y del final del nombre y del usuario se quitan.
- Las reglas se miran en C++ al pulsar el botón. Si fallan dos campos, salen los dos errores y el foco va al primero.
- Si falla el paso 3, se vacían las dos contraseñas y el foco va a la primera.
- «Atrás» vuelve al paso anterior y conserva el nombre y el usuario. Nunca conserva la contraseña. Desde F01-R1 vuelve a F01. Si se vuelve hasta F01, se borra todo.
- Cada campo sale con el foco puesto en el primero. Intro hace lo mismo que el botón principal, si está activo.
- La doble pulsación no pasa dos pasos (D34).
- No se piden más datos. No se guarda nada hasta «Crear usuario».
- Repetir la contraseña no es un dato nuevo. Evita que un error al teclear deje a la persona sin entrar, porque no hay forma de recuperarla.

**Al terminar.** El usuario se guarda, con la contraseña cifrada como las demás. Registrarse no inicia la sesión. Se abre el paso 3 de la entrada, con el rol y el usuario ya elegidos: «Entra como piloto: marta», el foco en la contraseña y «Entrar». Encima de la tarjeta, en (580, 204) y de 760 x 56, sale el aviso «Usuario creado. Escriba la contraseña para entrar.» Se va al entrar o al pulsar «Atrás». Después se entra como siempre: el piloto a F02-V y la inspectora a F10-0. En el registro se anota «Usuario nuevo: marta, piloto», tipo «Sesión». La contraseña no se anota nunca. El usuario nuevo sale ya en «Dar acceso».

Se pide la contraseña otra vez a propósito: comprueba que la persona la sabe justo después de crearla.

**Órdenes.** Empezar registro, elegir rol, comprobar nombre y usuario, crear usuario y volver atrás. **Datos.** Paso, rol, nombre, usuario, error de cada campo y qué falta.

Marcos nuevos: F01-R1, F01-R2, F01-R2X (con errores), F01-R3, F01-R3X (no son iguales), los del inspector F01-RI2 y F01-RI3, y el final F01-RF y F01-RIF.

**Motivo.** Mismo patrón de pasos que la entrada (coherencia, Nielsen 4). Cada error dice cómo arreglarlo (Nielsen 9).

### 73 · Una sola forma de «elegido»
**Decisión.** En los botones, el relleno Acento queda para la acción principal. Lo elegido lleva siempre dos señales: **borde Acento más grueso y ✓**. Es la forma que ya usan las filas y el asistente. Vale para toda la aplicación.

**Botón que se elige** (filtros, herramientas, prioridad y origen de la ruta). Mismo tamaño y mismo sitio en todos los estados.

| Estado | Fondo | Borde | Texto |
|---|---|---|---|
| Sin elegir | Fondo | 2, Acento | Acento. Igual que un botón secundario |
| Elegido | Fondo | 5, Acento | «✓ Alta», en Acento. ✓ del tamaño del texto, a 8 del texto y a su izquierda. Los dos juntos van centrados |
| Deshabilitado | Panel | 2, Borde | Texto secundario |
| Elegido y deshabilitado (lista vacía) | Panel | 2, Borde | «✓ Todas», en Texto secundario |

- El fondo es blanco y no Panel, porque un botón en Panel es un botón deshabilitado.
- En un grupo hay un elegido como mucho. Si la persona todavía no ha elegido, como en la prioridad de un hallazgo nuevo, ninguno lleva ✓.
- Pulsar lo ya elegido no cambia nada.

**Dónde sale.**

| Sitio | Marcos | Qué cambia |
|---|---|---|
| Filtro de estado | F03, F11 y F16, con sus estados | Botón elegido |
| «Filtrar por prioridad» | F14 | Botón elegido |
| Prioridad del hallazgo | F14c, F14n y F13-F | Botón elegido |
| Herramientas del mapa | F04 y F04-I | Botón elegido. «Punto de emergencia» pasa de 280 a 296 de ancho, para que quepa el ✓ |
| Origen de la ruta | F03-N | Botón elegido. Los tres botones pasan a x 32, 264 y 488, con anchos 216, 208 y 240. Entre ellos hay 16 |
| Lista abierta de un desplegable | F03, F03-N, F05, F08, F09, F11b y F12 | La opción actual lleva borde de 3, texto en seminegrita y ✓ a la derecha, a 16 del borde. Si no hay ninguna, no hay ✓ |
| Waypoint elegido en el mapa | F04-W | Anillo como el del hallazgo: 50 de diámetro y 4 de borde, Acento. El círculo se queda en 30, blanco y con su número. Un ✓ taparía el número |
| Fila elegida | F03, F08, F09, F10, F11, F16 y los diálogos de rutas | Ya está bien: borde de 3 y ✓ en el círculo |
| Opción del asistente | F07c, F07-04b y F07-06b | Ya está bien: borde de 5 y ✓ a la derecha |
| Situación simulada | F07-D0 a F07-D9 | Ya está bien: borde de 3 y ✓ en el círculo |
| Hallazgo elegido en el mapa | F14 | Ya está bien: anillo de 60 y 4 de borde |

**No son «elegido» y no cambian.**
- «Piloto» e «Inspector» en F01: son dos acciones. Al pulsar se pasa de paso.
- El mando resaltado en «Vuelo»: es la acción que se recomienda (fallo 68).
- La página actual en la barra: dice dónde está la persona.
- El dato «Modo» en MANUAL: sigue relleno en Acento (fallo 69). No es un botón.
- El relleno de los hallazgos en F14: dice cuáles entran en el filtro.
- El ✓ detrás de un texto y sin borde: quiere decir «hecho». Por ejemplo, «Comentario guardado ✓».

**Motivo.** Gestalt, similitud: dos cosas distintas no pueden verse iguales. En F14n, «Baja» y «Guardar» se leían como dos botones principales. Con el ✓ la elección tampoco depende del color ni del sol.

Marcos: F03, F03-N, F04, F11, F13-F, F14 y F16, con todos sus estados. Cambia la decisión del 2026-12-18 de dejar rellenos los filtros y la prioridad (entrega 4, apartado 10).

### 74 · «Añadir foto», junto a las fotos
**Decisión.** El botón sale justo debajo de la foto actual y con su mismo ancho. «Guardar comentario» se queda solo con su campo.

**Medidas del panel de detalle de F14 (764 x 896).**

| Parte | x | y | Ancho | Alto |
|---|---|---|---|---|
| Título | 16 | 16 | 732 | — |
| Foto actual y foto anterior | 16 y 390 | 72 | 358 | 202 |
| «Añadir foto», secundario | 16 | 286 | 358 | 56 |
| «Foto añadida ✓», 20 px en seminegrita | 390 | 302 | 358 | — |
| Error de la foto, dos líneas como mucho | 390 | 286 | 358 | 56 |
| Descripción | 16 | 364 | 732 | — |
| «Prioridad del hallazgo:» | 16 | 420 | — | — |
| Selector de prioridad | 284 | 408 | 440 | 48 |
| Coordenadas | 16 | 480 | — | — |
| Hora | 16 | 512 | — | — |
| «Comentario», nombre del campo | 16 | 556 | — | — |
| Comentario | 16 | 584 | 732 | 120 |
| «Guardar comentario» | 16 | 720 | 296 | 56 |
| «Comentario guardado ✓» | 332 | 736 | — | — |
| «Generar informe» | 388 | 808 | 360 | 72 |

**Estados.** Son los de antes: sin añadir, «Foto añadida ✓» y archivo no válido («Ese archivo no es una foto. Elija un JPG o un PNG.»). El mensaje sale siempre a la derecha del botón. Si el hallazgo no tiene foto, el botón queda debajo de «Sin foto · Añada una del disco». Las flechas ‹ y › siguen dentro de la foto actual.

**Motivo.** Gestalt, proximidad: cada botón va al lado de lo que cambia.

Marcos: todos los de un hallazgo abierto. F14c, F14c-T, F14c-1 a F14c-12, F14c-12F, F14c-F, F14c-F1, F14c-X, F14p-1 a F14p-12 y F14n-G, y los diálogos F14f y F14g, que tienen el panel detrás. F14a y F14n no cambian.

### 75 · F12: más aire entre campos
**Decisión.** La misma separación que en F03-N: 40 entre un campo y el nombre del siguiente, y 6 entre un nombre y su campo. La ruta pasa a ser un campo más, con su nombre a 18 px, como en F03-N.

**Medidas de la tarjeta (760 x 888, en y 160).** Todo en x 32 y con 696 de ancho, si no se dice otra cosa.

| Parte | y | Alto | y del error |
|---|---|---|---|
| «Nombre *» | 20 | — | — |
| Nombre | 48 | 64 | 118 |
| «Sector *» | 152 | — | — |
| Sector | 180 | 64 | — |
| «Fecha *» | 284 | — | — |
| Fecha | 312 | 64 | 382 |
| «Elementos a revisar» | 416 | — | — |
| Elementos a revisar | 444 | 96 | — |
| «Ruta *», 18 px, Texto secundario | 580 | — | — |
| «Sin ruta. Vincule una o cree una nueva» o «Con ruta · …», 20 px | 608 | — | — |
| «Vincular ruta» en x 32 y «Crear ruta» o «Editar ruta» en x 388, de 340 | 644 | 64 | 716 |
| «Queda Pendiente. …», 20 px, en x 32 | 764 | — | — |
| «Falta: …», 18 px, en x 388 (fallo 79) | 768 | — | — |
| «Cancelar» en x 32, de 212, y «Guardar» en x 388, de 340 | 800 | 64 | — |

**Estados.** Los errores ocupan una línea de 24 y caben en el hueco de 40. Quedan 10 hasta el nombre siguiente. Por eso, cuando sale un error ya no se mueve nada. Antes los campos bajaban. El error que no es de un campo va debajo de los botones de la ruta y puede tener una línea.

**Comprobado en 1080 de alto.** Con los errores del nombre y de la fecha a la vista, los botones acaban en y 1024 y la tarjeta en y 1048. Quedan 32 hasta el borde.

**Motivo.** Gestalt, proximidad: el nombre de un campo se tiene que ver más cerca de su campo que del anterior. Antes había 12 por arriba y 6 por abajo. Coherencia con F03-N (Nielsen 4).

Marcos: F12, F12-R, F12-PE, F12-PA y los diálogos F12-V, F12-VS, F12-PV y F12-PVS, que tienen el formulario detrás. Nuevo: F12-X, con los errores del nombre y de la fecha.

### 76 · La casa, con el mismo símbolo en todos los mapas
**Decisión.** La casa es siempre un círculo blanco con borde Texto y una **H**. Desaparece el cuadrado con el rótulo «Casa» de la inspectora. Los cuadrados quedan para los puntos de emergencia (P1, P2…).

| Mapa | Diámetro | Borde | «H» en seminegrita |
|---|---|---|---|
| F03-N, F04, F05, F07, F09-V, F12 y F13. Ya están bien | 48 | 3 | 22 px |
| F14, todos | 48 | 3 | 22 px |
| F15, mapa de la vista previa | 24 | 2 | 16 px |
| Mapa del PDF. Los hallazgos miden 34 | 40 | 3 | 20 |

- El centro del círculo es el punto de la casa. En F14, en F15 y en el PDF es el primer punto de la ruta volada, como hasta ahora en F14.
- Hoy la vista previa y el PDF no dibujan la casa. Se añade en los dos, para que sigan siendo iguales.
- La casa se dibuja encima de la ruta y debajo de los hallazgos. Así nunca tapa un número ni impide pulsarlo.
- Sin ruta volada no hay casa.
- No se puede pulsar y el cursor no cambia.
- En los textos se sigue diciendo «Casa»: «Casa: no llega», «Volver a casa».

**Motivo.** Gestalt, similitud: lo que es igual se ve igual. La inspectora ve la H en «Seguir vuelo» y luego en la revisión del mismo vuelo.

Marcos: F14 y F15, con todos sus estados, y el PDF.

### 77 · «ACCIÓN» del asistente, sin relleno
**Decisión.** Lo que hay que hacer es un texto, no un bloque azul. El relleno Acento queda para los botones principales (fallo 73).

| Parte | x del panel | y con «Elegir dónde aterrizar» | y con «Recuperar el enlace» | Letra |
|---|---|---|---|---|
| «ACCIÓN» | 24 | 144 | 118 | 18 px, Texto secundario |
| La acción | 24 | 174 | 148 | 30 px en negrita, Texto. Ancho 440 |

Sin recuadro, sin borde y sin fondo. No se puede pulsar y el cursor no cambia. Lo demás del panel no se mueve. Los textos no cambian.

**Motivo.** Gestalt, similitud. El único azul relleno del panel pasa a ser «Elegir destino», que sí se pulsa (Norman, affordance).

Marcos: F07b2, F07-2B, F07-2C, F07-01r y F07-03b.

### 78 · F11b: más aire entre campos
**Decisión.** Como en F12 (fallo 75): 40 entre un campo y el nombre del siguiente, y 6 entre un nombre y su campo. El diálogo pasa de 760 x 560 a **760 x 624** y va en y 228, centrado.

| Parte | x | y | Ancho | Alto |
|---|---|---|---|---|
| «Usuario *» | 32 | 92 | — | — |
| Usuario | 32 | 120 | 696 | 64 |
| «Rol *» | 32 | 196 → **224** | — | — |
| Rol | 32 | 224 → **252** | 696 | 64 |
| «Caduca el *» | 32 | 300 → **356** | — | — |
| Fecha y hora | 32 y 448 | 328 → **384** | 400 y 280 | 64 |
| «Dentro de 72 h», 18 px, o el error, una línea | 32 | 400 → **456** | 696 | 24 |
| «Falta: …», 18 px (fallo 79) | 528, o acabado en 728 | **488** | — | — |
| «Cancelar» y «Siguiente» | 32 y 528 | 448 → **520** | 200 | 64 |

El paso 2 (F11c) tiene el mismo tamaño y los mismos sitios para «Atrás» y «Confirmar». Su texto no se mueve. Así la ventana no salta al cambiar de paso. Si falta algo, «Dentro de 72 h» no sale.

**Motivo.** Gestalt, proximidad, y coherencia con F12 y F03-N (Nielsen 4).

Marcos: F11b y F11c. Nuevo: F11b-F, sin fecha.

### 79 · «Falta: …», junto al botón principal
**Decisión.** Una sola regla para toda la aplicación. Cierra lo que D36 dejaba abierto.
- «Falta: …» va **encima del botón que está deshabilitado** y empieza en su mismo x. 18 px, Texto secundario, una línea.
- Si es más ancho que el botón, acaba donde acaba el botón y crece hacia la izquierda.
- Entre el texto y el botón quedan unos 10.
- En F01 va debajo del botón, porque encima están los errores de los campos. No cambia (fallo 72).

| Pantalla | Botón | Antes, x | Ahora |
|---|---|---|---|
| F04 | «Comprobación prevuelo», x 240, ancho 344 | 24 | x 240, y alto − 120. «Falta: ruta, geovalla, punto de emergencia» no cabe y acaba en x 584 |
| F12 | «Guardar», x 388, ancho 340 | 32, y 764, 20 px | x 388, y 768, 18 px |
| F11b | «Siguiente», x 528, ancho 200 | 32, y 400 | x 528, y 488. Si no cabe, acaba en x 728 |
| F13-F | «Guardar», x 192, ancho 272 | 24 | x 192, y 454 |
| F03-N, F14n, F15b y los diálogos de archivo | — | — | Ya están bien |

En F12, «Queda Pendiente. El piloto la ve como misión cuando le dé acceso» no es un «Falta»: explica qué pasa después. Se queda en x 32, y 764, a 20 px. Mide 625 y no cabe sobre «Guardar». Nunca salen los dos a la vez.

**Motivo.** Gestalt, proximidad: encima de «Volver» o «Cancelar» parecía que hablaba de ese botón.

Marcos: F04, F04-R, F04-G, F04-C, F04-CS, F12, F12-V y F12-VS.

### 80 · «Superada» en F06, sin círculo relleno
**Decisión.** El círculo Acento con ✓ quiere decir «elegido» (fallo 73). Una comprobación superada no se elige.

| Estado | Icono, en el mismo recuadro de 40 x 40 (x 24, y 28) |
|---|---|
| Superada | Solo el ✓, Acento, trazo de 5. Sin círculo |
| No superada | Como ahora: círculo blanco con borde Texto de 3 y ✗. La tarjeta lleva borde de 4 |

El texto «· Superada» o «· No superada» no cambia. Lo que falla se ve más que lo que va bien, y eso es lo que hay que mirar.

**Motivo.** Gestalt, similitud. El ✓ sin borde ya quiere decir «hecho» en toda la aplicación.

Marcos: F06, F06-F, F06-X y F06-C.

### 81 · Un botón deshabilitado dice el motivo al pulsarlo
**Decisión (D48).** El botón deshabilitado se ve igual y sigue sin hacer nada. Al pulsarlo sale un aviso corto con el motivo. Los motivos que ya están escritos se quedan: «(sin enlace)», «(no llega)», «Falta: …», «(sin informe)» y los demás.

**Forma.**

| Parte | Medida |
|---|---|
| Recuadro | Fondo Barra (#0A2A4A), borde Fondo de 2 y esquinas de 8. El borde blanco lo separa de la barra, que es del mismo color |
| Texto | 18 px, normal, blanco. Contraste 14,6:1. Márgenes de 16 a los lados y 11 arriba y abajo. Sin icono y sin punto final |
| Ancho | El del texto. Como mucho 392. En «Vuelo» y en la barra, hasta 832, para que quepa en una línea |
| Alto | 44 con una línea, 66 con dos y 88 con tres. No hay ninguno con más |
| Pico | Triángulo de 16 x 8 del mismo color, que apunta al centro del botón |

No usa ningún color de alarma. No parece un botón: tiene pico, letra normal y otro azul.

**Sitio.** Entre el botón y el recuadro hay 10.

| Dónde está el botón | Dónde sale el aviso | Qué tapa |
|---|---|---|
| Regla general, también en diálogos | Encima y centrado con el botón. Si no cabe, debajo. Si se sale por un lado, se mueve hasta que cabe y el pico sigue en el botón. Zona permitida: x de 32 a 1888, y desde 168 con banda o desde 96 sin ella, hasta 1072. En un diálogo puede salirse de su recuadro | Lo de encima, durante 5 s. Si encima está escrito «Falta: …», el aviso lo tapa entero: su texto empieza en el mismo x. Dice lo mismo, así que no se pierde nada |
| Mandos del vuelo (F07) | Encima, en una línea: y 914 a 958. Con panel, sin pasar de x 1376 | El pie del vídeo o de la lista de alarmas y la franja de leyenda del mapa. Nunca el terreno, así que nunca el dron |
| Panel del asistente y panel de la foto (F13-F) | Un solo sitio, debajo del botón de abajo: y 930 a 974, centrado con el panel. Para una opción de la lista sale ahí mismo y sin pico, y empieza con el nombre de la opción | El margen vacío del pie del panel y 6 px del recuadro «Orden y estado», donde no hay texto |
| «Cerrar sesión» | A su izquierda, dentro de la barra, en una línea: y 22 a 66, acabado en x 1830 | La misión y el usuario de la barra. Nunca la banda ni la telemetría |

Con esto el aviso nunca tapa el dron, los mandos, la banda, el modo ni el contenido del panel de emergencia.

**Comportamiento.**
- Dura **5 s**. Sale y se quita sin animación.
- Se quita antes con cualquier pulsación o cualquier tecla. Esa pulsación hace además lo suyo: no hay que pulsar dos veces. Si se pulsa encima del aviso, solo se quita.
- Escape quita el aviso y, si hay un diálogo, también lo cierra, como siempre.
- También se quita al cambiar de pantalla, al abrir o cerrar un diálogo o el panel, y al saltar o cerrarse una alarma.
- Hay un aviso como mucho. Otro botón deshabilitado quita el que había y pone el suyo.
- El mismo botón otra vez: el aviso sigue y los 5 s empiezan de nuevo.
- Si el botón se activa con el aviso a la vista, el aviso se quita. El botón no hace nada hasta que se pulsa otra vez.
- Si el motivo cambia con el aviso a la vista, cambia el texto y no se alarga el tiempo.
- No suena, no se guarda en el registro y no es una alarma.

**Doble pulsación (D34).**
- Si la primera pulsación vale y el botón queda deshabilitado, como «Volver a casa» o ▲, la segunda a menos de 0,5 s no saca el aviso. Es la mitad de un doble clic.
- La pulsación en un botón deshabilitado se apunta igual que las demás. Si el botón se activa justo después, la segunda pulsación a menos de 0,5 s tampoco manda la orden.

**Teclado y cursor.**
- Intro en un formulario incompleto saca el aviso del botón principal, en el sitio del botón. El foco sigue en el campo. Intro mantenido solo lo saca una vez.
- Intro o doble clic en una fila con el botón deshabilitado sacan el aviso de ese botón.
- El tabulador se salta los botones deshabilitados, como ahora.
- Encima de un botón deshabilitado el cursor es la flecha normal, no la mano. Al pasar por encima no sale nada.

**Quién lo decide.** El motivo completo lo da C++ con el mismo dato que deshabilita el botón. El QML solo lo enseña. Motivo vacío quiere decir botón activo: así nunca hay un botón deshabilitado sin motivo.

**Textos exactos.** Las condiciones son las que ya tiene el código. «Falta: …» es el mismo texto que ya sale escrito.

| Botón | Marco | Condición y de dónde sale | Aviso |
|---|---|---|---|
| Cerrar sesión | Piloto, todos | `Sesion.puedeCerrar` es falso. Lo pone `Vuelo` desde que empieza la misión hasta «Terminar» | «No se puede cerrar la sesión: hay una misión en curso» |
| «Continuar», «Entrar» y «Crear usuario» | F01, también al registrarse | `Sesion.falta` | «Falta: usuario», «Falta: contraseña», «Falta: nombre, usuario»… |
| «Elegir misión (alarma alta)» | F02-A0, F02-A | `Navegacion.inicio.puedeElegir`: hay una alarma alta activa | «No se puede elegir otra misión: hay una alarma de prioridad alta» |
| «Nueva misión (alarma alta)» | F02-A0, F02-A | `Navegacion.inicio.puedeCrear`: lo mismo | «No se puede crear una misión: hay una alarma de prioridad alta» |
| «Abrir (acceso caducado)» | F03-C | `Misiones`, `puedeAbrir` de la fila | «No se puede abrir: su acceso ha caducado» |
| Filtros y desplegables de una lista | F03-0, F08-0, F09-0, F11-0, F16-0 | `vacio.filtros` es falso: la lista no tiene ningún dato | «No hay nada que filtrar: la lista está vacía» |
| «Guardar y preparar» y «Guardar y salir» | F03-N | `Misiones.falta` | «Falta: nombre, dron, fecha, ruta», lo que falte |
| «Guardar como plantilla» | F04 | `Planificador.hayRuta` es falso | «Falta: ruta» |
| «Comprobación prevuelo» | F04 | `Planificador.falta` | «Falta: ruta, altitud, geovalla, punto de emergencia», lo que falte |
| «Guardar ruta» | F04-I | `Planificador.hayRuta` es falso | «Falta: ruta» |
| «Descargar» | F05 | `Mapas.motivo` | «La zona es demasiado grande para ese nivel de zoom» o «No hay espacio libre suficiente» |
| «Iniciar misión» | F06-F, F06-X | `Prevuelo.puedeIniciar`. Falla alguna comprobación (`m_fallidas`) | «No se puede iniciar: falta 1 comprobación» o «No se puede iniciar: faltan 2 comprobaciones» |
| «Iniciar misión» | F06 | `Prevuelo.puedeIniciar`. `Vuelo.enVuelo` | «No se puede iniciar: hay un vuelo en curso» |
| «Reutilizar ruta (alarma alta)» | F09-A0S, F09-AS | `Navegacion.motivoNoReutilizar`: piloto con una alarma alta | «No se puede reutilizar la ruta: hay una alarma de prioridad alta» |
| «Abrir (alarma alta)» | F09-A0S, F09-AS | `Navegacion.motivoNoVerVuelo`: lo mismo | «No se puede abrir: hay una alarma de prioridad alta» |
| Exportar el registro | F08-A0, F08-A | `Navegacion.puedeExportar`: piloto con una alarma alta. Si además la lista está vacía, sale este | «No se puede exportar: hay una alarma de prioridad alta» |
| Exportar el registro | F08-0, F08-I0 | `Registro.vacio.vacia`: no se ve ninguna fila | «No se puede exportar: la lista está vacía» |
| «Dar acceso (completada)» | F11 | `Inspecciones`, `puedeDarAcceso` de la fila | «No se puede dar acceso: la inspección está completada» |
| «Siguiente» | F11b | `Accesos.falta` | «Falta: usuario, fecha, hora», lo que falte |
| «Guardar» | F12 | `Inspecciones.falta` | «Falta: nombre, sector, fecha, ruta», lo que falte |
| «Guardar» | F13-F | `Tablero.faltaFoto` | «Falta: elemento, prioridad», lo que falte |
| «Guardar» | F14n | `Hallazgos.faltaNuevo` | «Falta: foto, posición, elemento, prioridad», lo que falte |
| ‹ | F14c-F1 | No hay más fotos después de la que se ve en la lista de fotos | «No hay fotos más antiguas» |
| › | F14c-F | Se ve la primera foto de la lista | «No hay fotos más recientes» |
| ▲ | F15a | Primer hallazgo de `Informes.hallazgos` | «Ya es el primero» |
| ▼ | F15a | Último hallazgo de `Informes.hallazgos` | «Ya es el último» |
| «Exportar PDF y JSON» | F15b | `Informes.motivoNoExportar` | «Firme el informe para exportarlo» o «No hay ningún informe preparado» |
| Situación de «Simular situación» | F07-D | `Simulacion`, `motivo` de la fila | «Viento fuerte: solo en vuelo», «…: el dron no está en vuelo manual» o «…: este simulador no lo puede provocar» |

**Mandos del vuelo.** Salen de `mandoHover`, `mandoCasa`, `mandoAterrizar` y `mandoRuta`, de `Vuelo`. El aviso empieza con el nombre del mando y sigue con la frase del motivo. La columna del botón es lo que ya pone hoy.

| Motivo en C++ | En el botón | Mandos | Aviso, con el mando que toque |
|---|---|---|---|
| «sin vuelo» | «(sin vuelo)» | Todos | «Hover: no hay ningún vuelo en curso» |
| «sin enlace» | «(sin enlace)» | Todos | «Hover: no hay enlace con el dron» |
| «en tierra» | Nada | Todos | «Hover: el dron está en tierra» |
| «alarma activa» | Nada | Salir de hover | «Salir de hover: con una alarma alta, la salida se elige en el panel» |
| «sin GPS» | «(sin GPS)» | Volver a casa, Volver a la ruta | «Volver a casa: el dron no tiene señal GPS» |
| «no llega» | «(no llega)» | Volver a casa | «Volver a casa: la batería no alcanza» |
| «por confirmar» | «(por confirmar)» | Aterrizar ya | «Aterrizar ya: falta confirmarlo en el panel» |
| «en curso» | «(en curso)» | Todos | «Volver a casa: la orden ya está en curso» |
| «ya está en la ruta» | «(ya está en la ruta)» | Volver a la ruta | «Volver a la ruta: el dron ya está en la ruta» |

**Panel del asistente.**

| Botón | Condición | Aviso |
|---|---|---|
| Opción que no se puede usar, en su hueco (F07c-N, F07-06bN) | `viable` es falso. El motivo es el del destino o el del mando | «P2: la batería no alcanza», «Volver a casa: el dron no tiene señal GPS». Las frases de la tabla anterior |
| Botón de enlace recuperado (F07-03c) | Lo mismo | Lo mismo |
| «Confirmar destino (elija uno)» | `Asistente.puedeConfirmar` es falso en ALM-01 | «Elija antes un destino» |
| «Confirmar opción (elija uno)» | `Asistente.puedeConfirmar` es falso en las demás | «Elija antes una opción» |

**Diseñados y sin programar todavía.**

| Botón | Marco | Aviso |
|---|---|---|
| «Abrir informe (sin informe)» | F16-S, F16-CS (fallo 71) | «Esta inspección todavía no tiene informe» |
| «Abrir (sin detalle)» | F08 (fallo 70) | «No se encuentra el detalle de esta alarma» |

**Qué no lo lleva.**
- **+ y − del mapa**, al llegar al límite. Se pulsan muchas veces seguidas y el propio mapa enseña que no se mueve más. En «Vuelo» el aviso saldría encima del terreno y podría tapar el dron.
- **Hallazgos que no entran en el filtro** (F14). Son marcas del mapa y no botones. El motivo es el filtro, que está a la vista con su ✓.
- **«No disponibles: P1 y Casa»** (F07c). Es un texto y ya lleva el motivo.
- **Lo que no se puede pulsar nunca**: filas del registro que no son alarmas, campos que solo se leen y la alarma que no se puede reconocer en la lista, que enseña un texto en vez del botón.

**Motivo.** Nielsen 1 y 9: la aplicación responde a cada pulsación y dice por qué no. Norman: sin respuesta, la persona cree que no ha pulsado bien. En una emergencia el piloto sigue viendo el motivo sin pulsar (Wickens).

Marcos: los de los botones no cambian. Nuevos, con el aviso a la vista: F02-A0-Av, F04-Av, F07a-Av, F07-2C-Av, F07c-N-Av, F11-CS-Av, F11b-F-Av y F15a-Av. En Figma se llega pulsando el botón deshabilitado y se vuelve al pulsar el aviso o a los 5 s. En los demás marcos, el botón deshabilitado no responde.

### 82 · «*» en los campos obligatorios
**Decisión.** La misma marca que en F01, F03-N y F12, con un espacio delante.

| Marco | Con «*» | Sin «*» |
|---|---|---|
| F11b | «Usuario *», «Rol *» y «Caduca el *». Este vale para la fecha y la hora | — |
| F13-F | «Elemento *» y «Prioridad del hallazgo *» | «Descripción» |
| F04-P (D50) | «Nombre de la plantilla *» | — |
| F04-W y los demás waypoints (D50) | «Altitud (m) *» | — |

En los errores y en «Falta: …» el nombre va sin «*».

**Motivo.** Coherencia (Nielsen 4) y prevención de errores (Nielsen 5).

Marcos: F11b, F13-F, F04-P y F04-W.

### 64 y 83 a 91 · Textos y datos que cierran D49 a D52
**83 · «(alarma alta)».** Con una alarma alta activa, el botón lleva escrito el mismo motivo que dice su aviso. Antes ponía «(dron en vuelo)», y en vuelo sin alarma alta el botón está activo.

| Marco | Botones | Texto |
|---|---|---|
| F02-A0 y F02-A | «Elegir misión» y «Nueva misión» | Segunda línea «(alarma alta)» |
| F09-A0S y F09-AS | «Reutilizar ruta» y «Abrir» | Segunda línea «(alarma alta)» |

**84 y 86 · Datos largos (F04, F04-I y F09-V).** La letra no se encoge nunca. El nombre del dato y su valor van a 20 px.
- El valor sigue en otra línea de 24 y empuja hacia abajo lo que tiene debajo. En F04 el valor empieza en x 312 y tiene 272 de ancho. En F09-V, x 264 y 320 de ancho.
- Entre un dato y el siguiente siguen quedando 12. En F09-V la lista de alarmas empieza más abajo y pierde ese alto. Los botones no se mueven.
- **Puntos de emergencia.** Hasta tres se dicen todos. Con más, los tres más cercanos a la ruta, del más cercano al más lejano, y cuántos quedan: «P2 a 90 m · P4 a 110 m · P3 a 120 m y 2 más». El nombre y su distancia no se separan en dos líneas.
- **Tramos fuera de la geovalla.** El mismo límite: los tres primeros, en el orden de la ruta, y cuántos quedan. «La ruta sale en el tramo Casa–1, 2–3, 5–6 y 2 más». Vale en F04 y F04-I, en la fila «Geovalla» de F06 y en su consejo. En el mapa se ven todos.

**D50 · F04-I.** A la inspectora solo se le dice «Falta: ruta». La geovalla y los puntos de emergencia no le impiden guardar. En su panel siguen saliendo «Sin dibujar» y «Falta 1 como mínimo». Al piloto se le sigue diciendo todo.

**85, 89 y 90 · Lista de alarmas (F07-2A a F07-2E).**
- Primero van las que faltan por reconocer. Después, las reconocidas. Dentro de cada grupo, el orden de siempre: por prioridad. La banda no cambia: enseña la más importante.
- Caben dos tarjetas. Las demás se ven arrastrando la lista. Si queda alguna por debajo, a la derecha de «Cerrar» pone «Hay 1 alarma más abajo» o «Hay 2 alarmas más abajo». Va en x 244, y 488, con 228 de ancho, centrado en los 64 de alto. 18 px en negrita, Texto. Al llegar abajo desaparece. No se puede pulsar.
- **89.** Al arrastrar, el mismo texto dice también si queda por encima alguna **sin reconocer**: «Hay 1 alarma más arriba» o «Hay 2 alarmas más arriba». Las ya reconocidas que quedan por encima no se cuentan. Cuenta también la que se ve a medias.
- Si las hay a los dos lados, van dos líneas en el mismo sitio: «Hay 1 alarma más arriba» y debajo «y 1 más abajo».
- **90.** Las tarjetas se recortan en el borde de la lista, con su icono. Nada sale por encima del título ni por debajo.

**D49 · «Qué hacer» en el detalle de una alarma (F08-D).** Nombra el botón entre comillas, igual que la banda.

| Alarma | «Qué hacer» |
|---|---|
| ALM-01 La batería no alcanza para volver | «Elija dónde aterrizar» |
| ALM-02 Batería baja | «Termine pronto o pulse «Volver a casa»» |
| ALM-03 Sin enlace con el dron | «Recupere el enlace. El dron vuelve solo a casa» |
| ALM-04 Sin posición GPS | «Aterrice en la vertical o pase a manual» |
| ALM-05 Viento fuerte | «Valore «Volver a casa»» |
| ALM-06 Fuera de la zona permitida | «Elija cómo salir de esta situación» |
| ALM-07 Fuera de la ruta | «Pulse «Volver a la ruta»» |
| ALM-08 Altitud máxima superada | «Descienda con la emisora» |

**D49 · Pie de F16.** «Pulse una fila para abrir su informe». Las demás listas no cambian.

**87 · Doble clic en «Abrir informe».** El segundo clic a menos de 0,5 s no abre el PDF otra vez (D34).

**64 · La misión no empieza (F06).** Si se confirma «Iniciar misión» y la misión no empieza, debajo del panel sale el motivo y **se queda**. Se quita al pulsar otra vez «Iniciar misión» o al salir de la pantalla. El repaso de cada segundo no lo borra.
- Texto: «El dron lo lleva otra ventana de la estación. Inicie la misión allí.»
- Va en el recuadro del fallo 91.

**91 · Aviso de pantalla (F06, F08, F09 y F15).** Para lo que no ha salido bien y se dice sobre el fondo de la pantalla. Es el mismo recuadro en los cuatro sitios.
- 608 de ancho y 96 de alto. Fondo blanco y borde Texto de 4. El icono de «No superada», 40 x 40, en x 24, y 28.
- Texto en x 88, con 496 de ancho, 20 px en negrita, color Texto. Con una línea va en y 36 y con dos o más en y 24. Si tiene más de dos líneas, el recuadro crece hacia abajo.
- Sin rojo: el rojo sobre el fondo de la pantalla se queda en 5:1. El texto sobre blanco tiene 17:1, y el borde sobre el fondo, 11,9:1. Dentro de una tarjeta blanca, los errores de los campos siguen en rojo.

| Pantalla | x | y | Cuándo sale | Texto |
|---|---|---|---|---|
| F06 | 1280 | 808 | La misión no empieza | «El dron lo lleva otra ventana de la estación. Inicie la misión allí.» |
| F08 | 1280 | 176. En la inspectora, 104 | No se ha podido exportar | «No se puede guardar en esa carpeta. Elija otra.» |
| F09 | 640 | 176 | No se ha podido abrir el vuelo o reutilizar su ruta | El motivo que da C++. Por ejemplo, «Esa ruta no existe.» |
| F15, paso 2 | 968 | 512 | La carpeta no vale | «No se puede guardar en esa carpeta. Elija otra.» |

No tapa nada con una o dos líneas. En F08 acaba 16 por encima de «Exportar» y por eso sus textos no pueden pasar de dos líneas. En F09 queda a la izquierda del filtro y 56 por encima de la lista. En F15 queda entre la carpeta y los botones.

**Motivo.** Nielsen 1 y 4: el botón, el aviso y la banda dicen lo mismo. A pleno sol no se lee una letra encogida. Wickens: lo que falta por atender va primero y nada queda escondido sin decirlo.

Marcos: cambian F02-A0, F02-A, F09-A0S, F09-AS, F16 y sus estados sin fila elegida, F04-P, F04-W y F07-2B. Nuevos: F04-I0 (inspectora sin ruta), F04-5 (cinco puntos de emergencia), F07-2D (tres alarmas), F07-2E (la lista arrastrada), F06-O (la misión no empieza), F08-G, F09-G y F15b-G (aviso de pantalla). Los nuevos son marcos de ejemplo: se abren desde su propio inicio y una pulsación lleva al marco de partida.

## Formularios: campos, validación y errores
Este apartado manda sobre los dibujos. Los textos se copian tal cual.

**Regla común.** Si falta un campo obligatorio, el botón principal está deshabilitado y encima de él pone «Falta: …» con los nombres de los campos (fallo 79). Al pulsarlo sale el aviso del fallo 81. Lo demás se valida en C++ al pulsar el botón. El error sale debajo de su campo, con borde, icono y texto en rojo (Alarma/Alta). El icono y el texto hacen falta para no depender solo del color. No se borra lo escrito, menos la contraseña. Intro hace lo mismo que el botón principal, también si está deshabilitado. Los obligatorios llevan «*».

### Inicio de sesión (F01)
| Paso | Campo | Obligatorio | Validación | Error |
|---|---|---|---|---|
| 1 | Rol: Piloto o Inspector | Sí | Se elige con un botón | — |
| 2 | Usuario | Sí | Existe un usuario con ese nombre y ese rol | «No hay ningún piloto con ese usuario. Revíselo o vuelva atrás para cambiar de rol.» Con el otro rol: «No hay ningún inspector con ese usuario. Revíselo o vuelva atrás para cambiar de rol.» |
| 3 | Contraseña | Sí | Es la de ese usuario | «La contraseña no es correcta. Escríbala otra vez.» |

El campo de la contraseña no aparece hasta que el usuario existe. «Atrás» vuelve al paso anterior. La tarjeta va en el centro de la pantalla y su contenido centrado. El rol elegido es un texto («Entra como piloto»), no un campo. Los botones «Piloto» e «Inspector» miden 240x64. «Registrarse» sale en el paso 1. Sus campos y errores están en «72 · Registrarse». `[Por confirmar]` Qué pasa tras muchos fallos seguidos. No hay bloqueo diseñado.

### Nueva misión, piloto (F03-N)
Se abre con «Nueva misión», desde Inicio y desde «Elegir misión».

| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Nombre | Sí | No se repite | «Ya hay una misión con ese nombre.» |
| Dron | Sí | Se elige de la lista | — |
| Fecha | Sí | Fecha real, con formato dd-mm-aaaa | «Escriba la fecha como dd-mm-aaaa.» |
| Fecha | Sí | Hoy o después | «La fecha ya ha pasado.» |
| Ruta | Sí | «Cargar archivo», «Usar plantilla» o «Dibujar en el mapa» | «Falta: ruta» |
| Imagen del mapa | No | JPG o PNG que se puede abrir | «Ese archivo no es una imagen. Elija un JPG o un PNG.» |

**Archivo de la misión (GeoJSON).** La línea (`LineString`) es la ruta. El polígono (`Polygon`) es la geovalla. Cada punto (`Point`) es un punto de emergencia. Al cargarlo se ve en el mapa antes de guardar.

| Qué le pasa al archivo | Error. Delante va el nombre del archivo |
|---|---|
| No se puede leer o no es GeoJSON | «el archivo no es GeoJSON. Elija otro.» |
| No hay línea | «el archivo no tiene ninguna ruta. Elija otro o dibújela en el mapa.» |
| Hay más de una línea o de un polígono | «el archivo tiene más de una ruta o geovalla. Deje solo una.» |
| Coordenadas imposibles | «el archivo tiene coordenadas que no existen. Revíselo.» |

Si falta la geovalla o el punto de emergencia, el archivo se carga. F04 dice qué falta y se dibuja allí. `[Por confirmar]` De dónde sale la altitud de cada waypoint. La propuesta es la tercera coordenada. Si no está, se pide en F04. `[Por confirmar]` Cómo se coloca la imagen del mapa. La propuesta es ajustarla al rectángulo de la geovalla.

**Botones.** «Guardar y preparar» guarda la misión como Planificada y abre F04. «Guardar y salir» la guarda y vuelve a la lista, con la fila elegida. Con «Dibujar en el mapa» solo sale «Guardar y preparar», porque la ruta aún no existe.

### Preparar misión (F04)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Ruta | Sí | Tiene waypoints | «Falta: ruta» |
| Geovalla | Sí | Está dibujada | «Falta: geovalla» |
| Punto de emergencia | Sí | Hay 1 como mínimo | «Falta: punto de emergencia» |
| Ruta dentro de la geovalla | — | Ningún tramo sale. Se comprueba en F06 | «La ruta sale de la zona permitida en el tramo 8–10» |
| Altitud del waypoint | Sí | Número mayor que 0 | «Escriba la altitud en metros.» |
| Nombre de la plantilla | Sí | No se repite | «Ya hay una plantilla con ese nombre.» |

### Nueva inspección, inspectora (F12)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Nombre | Sí | No se repite | «Ya hay una inspección con ese nombre.» |
| Sector | Sí | Se elige de la lista | — |
| Fecha | Sí | Igual que en Nueva misión | Los mismos textos |
| Elementos a revisar | No | Texto libre | — |
| Ruta | Sí | Vinculada o creada | «Falta: ruta» |

### Dar acceso (F11b)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Usuario | Sí | Se elige de la lista de usuarios con ese rol | Si no hay: «No hay ningún usuario con ese rol.» |
| Rol | Sí | Piloto o Inspector | — |
| Caduca el, fecha y hora | Sí | Fecha y hora reales | «Escriba la fecha como dd-mm-aaaa y la hora como hh:mm.» |
| Caduca el, fecha y hora | Sí | Después de ahora | «La caducidad tiene que ser posterior a este momento.» |

### Hallazgos y fotos (F13-F, F14)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Foto del disco | Sí para crear un hallazgo en F14 | Es una imagen JPG o PNG que se puede abrir | «Ese archivo no es una foto. Elija un JPG o un PNG.» |
| Elemento | Sí | Texto | «Falta: elemento» |
| Descripción | No | Texto libre | — |
| Prioridad | Sí | Alta, Media o Baja | «Falta: prioridad» |
| Posición | Sí | Sale de la foto. Si no la tiene, se pulsa en el mapa | «Esta foto no tiene posición. Pulse en el mapa para ponerla.» |
| Comentario | No | Texto libre | — |

La foto se copia junto a los datos de la aplicación. Si luego se borra la original, el hallazgo no la pierde. `[Por confirmar]` Formatos de foto y tamaño máximo.

### Informe (F15)
| Campo | Obligatorio | Validación | Error |
|---|---|---|---|
| Firma | Sí | Hay un trazo | «Firme el informe para exportarlo» |
| Carpeta | Sí | Se puede escribir en ella | «No se puede guardar en esa carpeta. Elija otra.» |

### Estados y cómo una inspección pasa a ser misión
| Objeto | Estados |
|---|---|
| Inspección | Pendiente, En curso, Completada |
| Misión | Planificada, En curso, Interrumpida, Completada |
| Vuelo | Completado, Interrumpido |

1. La inspectora crea la inspección. Queda Pendiente y ningún piloto la ve.
2. La inspectora pulsa «Dar acceso» y elige un piloto. La misma inspección le sale al piloto en «Elegir misión», como Planificada.
3. El piloto la prepara y la inicia. La misión y la inspección pasan a En curso.
4. Al aterrizar con la ruta terminada, la misión y la inspección pasan a Completada. Se añade un vuelo Completado. Si no se terminó la ruta, la misión queda Interrumpida y el vuelo también. La inspección sigue En curso.
5. Cuando el acceso caduca, la misión sigue en la lista del piloto con «Abrir» deshabilitado y el motivo «(acceso caducado)». No es un estado de la misión.

`[Por confirmar]` El paso 4, si la ruta no se terminó.

## Recorrido completo de una misión y qué se guarda
Todo se guarda en la base de datos en el momento. Las demás pantallas cambian sin reiniciar.

| Paso | Marcos | Qué se guarda |
|---|---|---|
| 1. Crear | Piloto: F02 → F03-N → F03-AG. Inspectora: F11a → F12 → F11-N → F11b → F11d | Misión: nombre, dron, fecha, estado Planificada, quién la crea. Ruta, geovalla, puntos de emergencia e imagen. Si es de la inspectora, la inspección Pendiente y el acceso con su caducidad |
| 2. Preparar | F04 y F05 | Cambios de la ruta, plantilla, zona descargada y su fecha |
| 3. Comprobar | F06 | Evento «Prevuelo» con el resultado de cada comprobación |
| 4. Volar | F07 | Vuelo nuevo. La misión pasa a En curso. Cada segundo, una muestra: posición, altitud, velocidad, rumbo, batería, enlace, waypoint y modo. Órdenes, alarmas (inicio, reconocida, cerrada) y fotos |
| 5. Aterrizar | F07e3 y F02 | Fin del vuelo, duración, distancia y estado. Estado nuevo de la misión y de la inspección |
| 6. Histórico | F09 → F09-S → F09-V, F08 | Nada nuevo. Lee la trayectoria, las alarmas y los eventos |
| 7. Revisar | F10 o F11a → F14 | Hallazgos, prioridad, comentarios y fotos añadidas |
| 8. Informe | F15 → F16 | Orden de los hallazgos, firma, archivo PDF y JSON, fecha. Evento en el registro |

`[Por confirmar]` Una muestra por segundo es una propuesta.

## 1. Normas comunes
- Letra Inter. Texto de 16 px como mínimo y mensaje de alarma de 30 px. Contraste de 7:1 como mínimo. Botones de 48x48 como mínimo.
- Dentro del mapa los números de los waypoints son de 14 px, como en la entrega 4.
- Colores en la colección de variables «Paleta E5». Los valores están en `paleta.md`. El plugin añade tonos suaves para el mapa y los dibujos.

| Elemento | Color |
|---|---|
| Acción principal, ruta y dron | Acento |
| Elegido | Borde Acento más grueso y ✓. Nunca relleno Acento (fallo 73) |
| Botón secundario | Fondo blanco, borde y texto Acento |
| Botón deshabilitado | Panel, con borde Borde y texto secundario. El motivo va en el botón o al lado |
| Barra de estado | Barra, con texto blanco. La página actual va en blanco o subrayada |
| Ruta prevista | Línea fina en Acento |
| Trayectoria volada | Línea gruesa en Texto. Los waypoints pasados van rellenos |
| Geovalla | Línea discontinua en Texto secundario. Con ALM-06, línea continua y gruesa en Alarma/Alta. En la franja de leyenda pone «Fuera de la zona permitida» |
| Casa | Círculo blanco con borde Texto y una H, igual en todos los mapas (fallo 76) |
| P1 y P2 | Cuadrado blanco con borde Texto |
| Fondo de la pantalla | Fondo de pantalla. Encima van las tarjetas blancas con borde |
| Rojo, naranja y amarillo | Solo alarmas, con una excepción: los errores de los formularios van en rojo. La prioridad también va con palabra e icono (triángulo, rombo, triángulo hacia abajo) |

### Componentes
| Componente | Estados |
|---|---|
| Botón | Principal, Secundario, Deshabilitado, Elegido, Elegido y deshabilitado |
| Aviso del motivo | Con el pico abajo, arriba o a la derecha, y sin pico (fallo 81). En Figma cada uno se dibuja a la medida de su texto |
| Botón salir | Activo y no disponible (gris y tachado). 48x48, a la derecha de la barra |
| Banda de alarmas | Sin alarmas, Alta, Reconocida. En media y baja cambian color, icono y texto |
| Desplegable | Un estado por valor y otro abierto |
| Selector de prioridad | Alta, Media, Baja |
| Guardar comentario | Sin guardar, Guardado |
| Vídeo grande y Vídeo pequeño | Cámara de grabación, Cámara fija |
| Botón centrar mapa | Uno solo. 52x52, con icono propio |
| Botón ver alarmas | Fondo blanco, borde oscuro, icono de lista, «Ver 2 alarmas» y flecha. El número es el total de activas. Sale con dos o más |
| Botón simulación | 392x48, borde discontinuo. «Simular situación» o, con una activa, «Simulando: viento fuerte» |
| Añadir foto | Sin añadir, Añadida |
| Informe con orden | Los 24 órdenes de los cuatro hallazgos |
| Terreno | Fondo de todos los mapas |

### Datos y órdenes comunes
| Parte | Datos | Órdenes |
|---|---|---|
| Barra | Página actual, misión, usuario, rol, si se puede cerrar la sesión | Cambiar de página, cerrar sesión |
| Banda | Alarma más importante: prioridad, mensaje, hora, hora de reconocimiento. Número de alarmas activas | Reconocer (media y baja), abrir la lista con «Ver N alarmas» |

### Listas
Vale para F03, F08, F09, F10, F11 y F16, y para los diálogos de rutas. En F08 solo se eligen las filas de alarma (fallo 70).
- Ninguna fila lleva botones hasta que se elige. Antes del clic, cada fila enseña un círculo vacío. Debajo de la lista pone «Pulse una fila para ver lo que puede hacer». En F16 pone «Pulse una fila para abrir su informe».
- La fila elegida lleva fondo Panel, borde Acento y ✓. Sus botones salen en la misma fila, a la derecha.
- Teclado: las flechas mueven la fila elegida. Intro hace lo mismo que el botón principal, que es el de la derecha.
- Doble clic: igual que Intro.
- Una acción que no se puede hacer sale deshabilitada, con el motivo entre paréntesis.
- Al cambiar de filtro se quita la fila elegida, si ya no está en la lista.
- Lista vacía: el texto dice qué hacer. Si está vacía por un filtro, dice «Quite el filtro con «Todas» para ver las demás.» En el filtro de dron dice «Quite el filtro con «Todos» para ver los demás.» En el registro de eventos (F08) dice «Cambie los filtros para ver los demás.» Sin ningún registro, los filtros salen deshabilitados.

| Lista vacía | Texto |
|---|---|
| Misiones (F03-0) | «Todavía no hay misiones. Cree una con «Nueva misión» o espere a que la inspectora le dé acceso.» |
| Vuelos (F09-0) | «Todavía no hay vuelos. Cada vuelo se guarda aquí solo, al aterrizar.» |
| Trabajo pendiente (F10-0) | «No tiene trabajo pendiente. Cree una inspección en «Inspecciones».» |
| Inspecciones (F11-0) | «Todavía no hay inspecciones. Cree la primera con «Nueva inspección».» |
| Revisiones (F16-0) | «Todavía no hay revisiones. Las inspecciones completadas salen aquí solas.» |
| Eventos (F08-0, F08-I0) | «Todavía no hay eventos. Las alarmas, las órdenes y los vuelos se guardan aquí solos.» |
| «Usar plantilla» (F03-N) | «Todavía no hay plantillas. Use «Cargar archivo» o «Dibujar en el mapa».» |
| «Cargar ruta» del piloto (F04) | «Todavía no hay rutas guardadas. Dibuje una en el mapa y pulse «Guardar como plantilla».» |
| «Cargar ruta» de la inspectora (F04-I) | «Todavía no hay rutas guardadas. Dibuje la ruta en el mapa.» |
| «Vincular ruta» (F12), sin ruta | «Todavía no hay rutas guardadas. Cree una con «Crear ruta».» |
| «Vincular ruta» (F12), con ruta | «Todavía no hay rutas guardadas. Cambie la que tiene con «Editar ruta».» |
| Hallazgos (F14), sin ninguno | «Todavía no hay hallazgos. Cree uno con «Nuevo hallazgo desde foto».» |
| Hallazgos (F14), filtro sin ninguno | «No hay hallazgos de prioridad baja. Quite el filtro con «Todas» para ver los demás.» Con «alta» o «media» según el filtro |
| Informe (F15a), sin hallazgos | «Este informe no tiene hallazgos. Para añadirlos, pulse «Volver a la revisión».» |

En los diálogos de rutas, el texto va en el sitio de las filas, en dos líneas: la primera frase a 22 px en negrita y la segunda a 20 px. El diálogo mide lo mismo que con una fila. No sale «Pulse una ruta para elegirla» y solo queda «Cancelar». La inspectora no tiene «Guardar como plantilla», por eso su texto no lo nombra.

En F14, el texto sustituye a «Elija un hallazgo en el mapa» en el panel de detalle, con el mismo tamaño y color: 22 px, Texto secundario, centrado. Son dos líneas, una por frase, en y 435 y 467 del panel, con x 16 y ancho 732. Si no hay ningún hallazgo, sale siempre el primer texto, aunque haya un filtro puesto.

En F15a, el texto va debajo de «Orden de los hallazgos», en el sitio de las filas: x 968, y 216, ancho 920, 20 px, color Texto. Va sobre el fondo de la pantalla, y ahí Texto secundario no llega a 7:1. `[Por confirmar]` Si se puede firmar un informe sin hallazgos. Ahora se puede.

**Datos de ejemplo.** Al instalar solo hay un registro por lista: «Línea MT tramo 3», con su vuelo, su revisión y sus 12 hallazgos. «Peñaltar» es la misión que se crea en el recorrido.

### Medidas de «Vuelo» (F07 y F13)
| Bloque | x | y | Ancho | Alto |
|---|---|---|---|---|
| Barra de estado | 0 | 0 | 1920 | 88 |
| Banda de alarmas | 0 | 88 | 1920 | 72 |
| Telemetría, tres recuadros | 32, 988 y 1400 | 176 | 932, 388 y 488 | 116 |
| PNR | 32 | 304 | 1440. En F13, 1856 | 48 |
| Simular situación | 1496 | 304 | 392 | 48 |
| Vídeo sin panel | 32 | 376 | 1012 | 568 |
| Mapa sin panel | 1068 | 376 | 820 | 568 |
| Vídeo con panel | 32 | 376 | 488 | 568 |
| Mapa con panel | 544 | 376 | 832 | 568 |
| Panel de alarma | 1400 | 376 | 488 | 568 |
| Mandos | 32, 344 y 656 | 968 | 296 | 80 |
| Orden y estado | 1000 | 968 | 888 | 80 |

- Entre bloques distintos hay 24 px. Entre la banda y la telemetría, 16 px. Entre la telemetría y el PNR, 12 px. Entre los datos de un mismo recuadro de telemetría, 12 px. Entre recuadros, 24 px. Dentro de los paneles, 24 px.
- En las demás pantallas hay 24 px entre el mapa y el panel.
- **PNR.** Recuadro blanco de borde oscuro, con la palabra «PNR» en un bloque oscuro. Si la batería no alcanza («Faltan 11 % para volver»), el borde, el bloque y el texto van en rojo.
- **Modo.** Con MANUAL, el dato «Modo» va en Acento con texto blanco. Por eso no hay otro aviso de modo manual.
- **Orden y estado.** Dos líneas que no se cortan. Si no se ha mandado nada, pone «Sin órdenes enviadas».
- **Cámara.** Al empezar un regreso o un aterrizaje, el vídeo pasa solo a «Cámara fija», también si el dron vuelve solo por perder el enlace (F07-03c). Es la cámara de pilotaje, y con ella se supervisa el aterrizaje (entrega 2, CU1). Sin enlace no cambia (F07-03b), porque el regreso no está confirmado. El piloto puede cambiarla con el botón del vídeo.
- Los avisos cortos, como «Foto guardada · 10:31», salen encima del vídeo.

### Mapa y geovalla
- El mapa llena su recuadro, menos la franja de leyenda de 36 px que va al pie. Los rótulos siguen la regla del fallo 65. La geovalla es otra cosa: rodea la ruta, la casa, P1 y P2 con un margen. Está fija al terreno y no cambia durante el vuelo.
- El mapa se arrastra y se amplía con + y −, con la rueda y con dos dedos. La geovalla se mueve con él.
- Cuando el dron se acerca al borde del recuadro, el mapa se mueve para seguirlo. El dron nunca sale del mapa. `[Por confirmar]` La distancia al borde. La propuesta es 80 px, y 96 px a la derecha, por los botones.
- Si el piloto arrastra el mapa, deja de seguir al dron hasta que pulsa «Centrar mapa». Si el dron va a salir del recuadro, vuelve a seguirlo.
- Fuera de la geovalla (ALM-06), el dron y su trayectoria se ven fuera del borde rojo, dentro del mapa. Nunca encima del vídeo.

### Datos sin enlace
- Los datos se quedan en el último valor, atenuados (fondo Panel y texto secundario), y debajo pone «hace 4 s». El número sube cada segundo. Cuenta desde el último dato recibido.
- El PNR igual: «Margen para volver 26 % · hace 4 s». El dron del mapa también lo dice.

### Movimiento del dron (F07 y F13)
- El símbolo está en la posición recibida y gira con el rumbo. La brújula enseña el mismo rumbo.
- La trayectoria volada se alarga con cada posición. La ruta prevista no cambia.
- Un waypoint se rellena al pasar por él. «WP 5 de 12» es el último pasado.
- Posición, altitud, velocidad, rumbo, batería, enlace y margen para volver salen del movimiento, no de números al azar.
- Sin enlace, el símbolo y la trayectoria se quedan en la última posición válida. Al volver el enlace, el tramo que falta va en línea discontinua.
- «Centrar mapa» pone el dron en el centro. El zoom no cambia la posición de los paneles.
- F13 enseña lo mismo, sin mandos y sin «Simular situación».

### Diálogo «Simular una situación» (F07-D0 a F07-D9)
- **En un vuelo real no aparece.** Solo sale con el simulador.
- El botón va al lado del PNR, lejos de los mandos y sin colores de alarma.
- Abre un diálogo de 1040x568 en el centro, con una frase que dice para qué sirve. El vídeo, el mapa y el panel siguen detrás. No tapa la banda, la telemetría, el PNR ni los mandos, que siguen activos. Por eso no hay capa oscura.
- Mientras está abierto puede tapar el dron y el panel de alarma. Se admite porque es solo de la demostración y se cierra al elegir.
- Solo hay una situación a la vez. Al elegir otra se quita la anterior. La activa lleva ✓ y el botón dice cuál es, por ejemplo «Simulando: viento fuerte».
- El menú solo provoca el fallo. La alarma la detecta la lógica normal, así que puede tardar un poco.
- **«Batería baja» no se puede elegir si la batería ya no alcanza para volver.** Sale en gris, sin círculo activo ni cursor de mano, y en el sitio de «Alarma de prioridad media» pone «No disponible: ya no alcanza para volver». La batería no sube en vuelo (D45), así que la alarma más grave no deja sitio a la otra. Vuelve a estar disponible con «Todo normal». Marcos F07-D2 y F07-D9.
- «Todo normal» quita el fallo. La alarma se cierra cuando la lógica ve que ya no hay causa.
- El menú se cierra al elegir, con «Cerrar» y con Escape.

| Situación | Marco al que lleva |
|---|---|
| Batería baja | F07-02 |
| La batería no alcanza para volver | F07-01 |
| Pérdida de enlace y recuperación | F07-03a |
| Pérdida de GPS y recuperación | F07-04a |
| Viento fuerte | F07-05 |
| Salida de la geovalla | F07-06a |
| Fuera de la ruta | F07-07 |
| Altitud máxima superada | F07-08 |
| Viento fuerte y batería que no alcanza | F07b |
| Todo normal | F07a |

## 2. Pantallas: datos y órdenes
| Marcos | Datos | Órdenes |
|---|---|---|
| F01-R1, -R2, -R2X, -R3, -R3X, F01-RI2, F01-RI3, F01-RF, F01-RIF | Paso, rol, nombre, usuario, error de cada campo, qué falta, aviso | Empezar registro, elegir rol, comprobar nombre y usuario, crear usuario, volver atrás |
| F01, F01-U, -UX, -P, -PX y los mismos del inspector: F01-I, -IX, -IP, -IPX | Paso, rol elegido, usuario, error | Elegir rol, comprobar usuario, entrar, volver atrás |
| F02, F02-V, F02-M, F02-T, F02-A0, F02-A | Misión activa, estado, descripción, acceso hasta, quién ha dado el acceso | Volver al vuelo, elegir misión, nueva misión |
| F03-N y estados | Datos del formulario, vista previa del archivo, errores, qué falta | Cargar archivo, usar plantilla, dibujar, añadir imagen, guardar y salir, guardar y preparar |
| F03 y estados | Lista de misiones: nombre, estado, fecha, dron, acceso hasta, si ha caducado | Filtrar por estado y por dron, abrir misión |
| F04 y estados | Ruta, waypoints (posición y altitud), geovalla, puntos de emergencia, longitud, duración, consumo, tramo fuera de la zona, si hay mapa offline, qué falta | Añadir, mover, cambiar y borrar waypoint. Dibujar geovalla. Poner punto de emergencia. Cargar ruta. Guardar plantilla. Pedir la comprobación prevuelo |
| F05, F05-D, F05-T | Zona, nivel de zoom, tamaño, espacio necesario y libre, avance de la descarga, fecha del mapa | Cambiar zona y zoom, descargar, cancelar descarga |
| F06, F06-F, F06-X, F06-C | Cinco comprobaciones con resultado y motivo, batería estimada al volver, si se puede iniciar | Iniciar misión (con confirmación), volver a editar |
| F07, todos | Posición, altitud, velocidad, rumbo, batería, minutos, enlace, waypoint actual, modo, margen para volver, ruta, geovalla, casa, puntos de emergencia, cámara, última orden, estado confirmado, mandos disponibles y motivo si no lo están | Hover, salir de hover, volver a casa, aterrizar ya, volver a la ruta (con ALM-06 y ALM-07), abortar, cambiar de cámara, zoom y centrar el mapa |
| F07 con panel de alarma | Alarma, paso, opciones con distancia y batería de llegada, opción recomendada | Reconocer, elegir opción, confirmar, cancelar |
| F07-2A a F07-2E | Lista de alarmas activas, primero las que faltan por reconocer, con hora y reconocimiento. Cuántas quedan más abajo y cuántas sin reconocer más arriba | Reconocer cada alarma, cerrar la lista |
| F08 y estados | Eventos: hora, tipo, severidad, posición, usuario, acción. De una alarma: misión, prioridad, mensaje, hora, posición, quién y cuándo la reconoció, cuándo se resolvió, causa, consecuencia y qué hacer | Filtrar por fecha, tipo, severidad y misión. Exportar. Abrir el detalle de una alarma |
| F09 y estados | Vuelos: ruta, estado, fecha | Filtrar por dron, abrir vuelo, reutilizar ruta (abre F03-NH) |
| F09-V | Vuelo: piloto, dron, duración, distancia, waypoints, ruta prevista, trayectoria volada, alarmas con hora, posición y reconocimiento | Volver, reutilizar ruta |
| F10 | Trabajo pendiente: inspección y estado | Abrir inspección |
| F11 y estados | Inspecciones: nombre, estado, fecha, sector, pilotos con acceso | Filtrar, nueva inspección, abrir, dar acceso |
| F11b, F11c, F11d | Usuarios, roles, caducidad | Dar acceso (usuario, rol, caducidad) |
| F12 y estados | Sector, fecha, elementos, ruta, si se puede guardar | Vincular ruta, crear o editar ruta (F04-I), guardar |
| F13, F13-F, F13-G, F13-A | Los mismos datos que F07, solo lectura. Foto nueva con hora y posición | Etiquetar hallazgo (elemento, descripción, prioridad). Ninguna orden al dron |
| F14 y estados | Ruta volada, hallazgos: posición, prioridad, fotos, hora, comentario | Filtrar por prioridad, elegir hallazgo, cambiar prioridad, guardar comentario, añadir foto, pasar de foto, crear hallazgo desde una foto |
| F15a a F15d, F15a-F, F15b-K, F15c-K | Hallazgos con todas sus fotos del informe y su orden, firma, carpeta, si se puede exportar | Subir, bajar, firmar, borrar firma, cambiar carpeta, exportar PDF y JSON |
| F16 y estados | Revisiones: nombre, estado, fecha, sector, informe, si hay informe | Filtrar, abrir el informe, ir a la inspección si el archivo ya no está |

**Mapa de F14.** Los 12 puntos se pueden pulsar, también con un hallazgo ya abierto. Con un filtro puesto solo responden los puntos rellenos y el filtro no se pierde al abrir uno. Los puntos vacíos no responden y el cursor no cambia.

## 3. Alarmas
Textos y prioridades del catálogo de la entrega 3. El mensaje lleva la hora. El dato que causa la alarma se pinta con el color de su prioridad.

| Alarma | Prioridad | Marcos | Qué hace la interfaz |
|---|---|---|---|
| ALM-01 La batería no alcanza para volver | Alta | F07-01, F07-01r y F07b a F07e3 | Hover automático y tres pasos |
| ALM-02 Batería baja | Media | F07-02, F07-02r | Banda con «Reconocer · opcional». Se resalta «Volver a casa», que también la reconoce |
| ALM-03 Sin enlace | Alta | F07-03a, b, c | Datos atenuados, con «hace 4 s». Mandos deshabilitados «(sin enlace)». A los 10 s se avisa del regreso automático. Al recuperar el enlace se elige qué hacer |
| ALM-04 Sin posición GPS | Alta | F07-04a a F07-04e, F07-04M | «Volver a casa» deshabilitado «(sin GPS)». Margen para volver vacío, con «Margen no disponible sin GPS». Aterrizar en la vertical o pasar a manual |
| ALM-05 Viento fuerte | Media | F07-05, F07-05r | Se recalcula el margen para volver. Se resalta «Volver a casa», que también la reconoce |
| ALM-06 Fuera de la zona permitida | Alta | F07-06a a F07-06g, F07-06M | Hover automático. Geovalla en rojo hasta que el dron entra. Cuatro salidas: «Volver a la ruta» (recomendada y elegida al abrir), «Volver a casa», «Aterrizar aquí» y «Salir con la emisora». Una salida no viable va en gris con el motivo, por ejemplo «No disponible: la batería no alcanza» (F07-06bN) |
| ALM-07 Fuera de la ruta | Baja | F07-07, F07-07r, F07-07v, F07-07f | Se resalta la orden «Volver a la ruta», al lado de los mandos de siempre. Es el único paso: también la reconoce. La manda el piloto. El dron va al punto más cercano y la alarma se cierra al llegar |
| ALM-08 Altitud máxima superada | Media | F07-08, F07-08r | Pide descender. Se hace con la emisora. No hay orden, solo «Reconocer» |

**Dos alarmas a la vez.** La banda enseña la más importante. «Ver 2 alarmas» abre la lista en el sitio del vídeo, sin tapar el mapa, el panel ni los mandos. La de prioridad alta se reconoce primero.

## 4. Transiciones
Las transiciones de la entrega 4 se conservan. Estos son los recorridos nuevos.

| Recorrido | Marcos |
|---|---|
| Entrar | F01 → F01-U → F01-P → F02. Usuario que no existe: F01-UX. Contraseña incorrecta: F01-PX |
| Misión nueva | F02 → F03-N → F03-NR → F04 → F04-R → F04-G → F04-E → F05 → F05-D → (4 s) → F05-T → F04-M → F06 → F06-C → F07m |
| Misión desde un archivo | F03-NR → F03-NA → F03-NF → F03-NFI → F03-AG → F04-L. No válido: F03-NA-T → F03-NFX |
| De inspección a misión | F11a → F12 → F12-R → F11-N → F11b → F11c → F11d → salir → F01-A → F02-M → F03-A → F03-AS → F04-A |
| Errores en Nueva inspección | F12-R → pulsar el nombre o la fecha → F12-X |
| Dar acceso sin fecha | F11b → pulsar la fecha → F11b-F → pulsar la fecha → F11b |
| Motivo de un botón deshabilitado | F11b-F → «Siguiente» → F11b-F-Av → (5 s o una pulsación) → F11b-F. Igual en los otros siete marcos «-Av» |
| Falta el mapa | F04-E → F06-F → F05 |
| Ruta fuera de la geovalla | F04-W → F04-X → F06-X → F04-X → F04-W → F04-M |
| Reutilizar ruta | F09 → F09-S → F03-NH → F04-L |
| Abrir un vuelo | F09 → F09-S → F09-V |
| El dron se mueve | F07m → F07-R2 → F07-R3 → F07-R4 → F07a. Inspectora: F13-R3 → F13-R4 → F13 |
| Batería baja, viento y altitud | F07-0x → «Volver a casa» → F07e-C. Con «Reconocer» → F07-0xr |
| Sin enlace | F07-03a → F07-03b → (6 s) → F07-03c → F07e-C, F07a o F07d-S |
| Sin GPS | F07-04a → F07-04b → F07-04c → F07-04d → (2,5 s) → F07-04e → F02-T. Manual: F07-04bM → F07-04cM → F07-04M |
| Fuera de la zona | F07-06a → F07-06b → F07-06c → F07-06d → (4 s) → F07-06f → F07a. Casa: F07-06bC → F07-06cC → F07e-C. Aterrizar: F07-06bA → F07-06cA → F07-06e → F07-06g. Manual: F07-06bM → F07-06cM → F07-06M |
| Fuera de la ruta | F07-07 → F07-07v → (3 s) → F07-07f → F07a. Sin pulsar antes «Reconocer» |
| Registrarse | F01 → F01-R1 → F01-R2 → F01-R3 → F01-RF → F02-V. Inspector: F01-R1 → F01-RI2 → F01-RI3 → F01-RIF → F10-0 |
| Ver una alarma del registro | F08 → F08-S → F08-D → «Cerrar» → F08-S |
| Informe que ya no está | F16-ES → F16-F → «Ir a la inspección» → F14a |
| Dos alarmas | F07b → F07-2A → F07b2 → F07-2B → F07-2C |
| Fotos | F14c-T → F14f → F14c-F → F15a-F. Hallazgo nuevo: F14a → F14h → F14n → F14n-G |
| Seguir vuelo | F11-V → F13-R3 → F13-R4 → F13 → (5 s) → F13-F → F13-G. «Ahora no» lleva a F13-A |

- Si el enlace vuelve antes de 10 s, el dron no ha empezado a volver. El panel de F07-03c dice solo «Elija qué hacer.» y la primera opción es «Volver a casa», en vez de «Seguir volviendo a casa».
- Cuando el vuelo termina, la inspectora sale sola de F13 a «Inspecciones», con el aviso «El vuelo ha terminado».
- El icono de salida lleva a F01. No está disponible en vuelo ni con una alarma.
- Los tiempos son del prototipo. En la aplicación manda el estado real.
- En F04, pulsar el mapa pone el waypoint. En Figma aparece la ruta entera de una vez.
- Puntos de inicio: CU1, CU2, CU3 y CU4, planificación, primer uso sin datos, acceso caducado, movimiento del dron, «Simular situación», abrir un vuelo y una por alarma de ALM-02 a ALM-08.
- F00 se conserva, pero ya no lleva a él ningún botón.

## 5. Decisiones y motivo
| Decisión | Motivo |
|---|---|
| Icono de puerta en vez de «Cerrar sesión» | Lo pidió el profesor en la presentación de la entrega 4. En la aplicación lleva una ayuda con el texto |
| Barra oscura y contenido claro | Separa la navegación del trabajo. El fondo claro se lee mejor a pleno sol |
| El rojo, el naranja y el amarillo no se usan en hallazgos ni en el prevuelo | Si el color de alarma sale en otros sitios, deja de avisar. Un fallo de prevuelo lleva icono, texto y borde grueso |
| Las alarmas media y baja no abren panel | Entrega 3: solo las altas tienen asistente. Así no se tapa nada |
| «Reconocer» opcional en las medias y bajas | Kyrylo no sabía si había que pulsarlo antes de «Volver a la ruta». Actuar ya reconoce (D42) |
| Leyenda en una franja al pie del mapa | Encima del terreno siempre acababa tapando algo: un botón, un waypoint o el dron |
| Los destinos no viables, en un texto | Con cinco opciones tapaban la única que servía |
| Lo elegido lleva borde grueso y ✓, sin relleno | Con relleno se confundía con la acción principal (fallo 73) |
| El motivo de un botón deshabilitado, en un aviso al pulsarlo | Idea de Kyrylo (D48). Escribir todos los motivos dentro llenaba los botones |
| Un solo «Reconocer» por alarma | Un dato y una acción, en un solo sitio |
| «Ver 2 alarmas» en vez de «+1 alarma» | El usuario no veía que era un botón. El verbo, el borde, el icono y la flecha lo dicen. «Reconocer» no lleva icono ni flecha |
| Inicio de sesión en tres pasos | Primero se elige lo más importante, el rol. El error de usuario sale antes de escribir la contraseña |
| Botones solo en la fila elegida | Repetirlos en cada fila llenaba la lista y no decía sobre qué se actuaba |
| Geovalla en rojo con ALM-06 | Es una alarma alta. El color va con trazo más grueso y texto |
| «Volver a la ruta» la manda el piloto | Se vuela en MANUAL. El dron no cambia de rumbo solo |
| «Simular situación» en un diálogo centrado | Kyrylo no entendía el menú anterior, que quitaba el vídeo y dejaba un hueco |
| Fondo de pantalla más oscuro que las tarjetas | Con todo en blanco, la banda, la telemetría, el PNR y el vídeo se leían como un solo grupo |
| Geovalla más pequeña que el mapa | Así se ve el dron cuando sale de ella |
| Errores de formulario en rojo | Es lo que se espera de un error. El prevuelo no es un formulario y sigue sin rojo |
| «hace 4 s» en vez de «Dato obsoleto» | Dice lo mismo con palabras claras y además cuánto hace |
| El vuelo empieza en MANUAL | Decisión del equipo |
| La inspectora crea la ruta, pero no inicia la misión | Asignación de funciones de la entrega 3 |
| «Aterrizar ya» se deshabilita al confirmar y al aterrizar | La orden ya está pedida. El botón dice «(por confirmar)» o «(en curso)» |
| «Dar acceso» deshabilitado en inspecciones completadas | Ya no hay vuelo que hacer |
| Geovalla como zona permitida | Se mantiene lo decidido en la entrega 4. Por eso ALM-06 dice «Fuera de la zona permitida» |
| La inspectora ve la alarma, pero no la reconoce | El mando y la responsabilidad son del piloto |
| Fotos de Kyrylo (Xtra Challenge) | Son propias, sin personas ni datos de ubicación. Son aviones, no una línea eléctrica: llevan «Imagen de ejemplo» o «Foto de ejemplo». El hallazgo «Bloque 4 · junta 4-5 · filtración nueva» no lleva foto. Lleva el dibujo del bloque con la mancha y «Dibujo de ejemplo», porque una foto de un avión contradice el texto. Copias en `fotos/` |

## 6. Por confirmar
- `[Por confirmar]` Umbrales de batería baja, viento, altitud y desviación de la ruta. Los valores del diseño son ejemplos.
- `[Por confirmar]` Qué datos y órdenes da el simulador del profesor: viento, satélites, vídeo, enlace y salida de la geovalla. No está en el repositorio.
- `[Por confirmar]` Formato de exportación del registro. El diseño pone CSV como ejemplo.
- `[Por confirmar]` Modo después de «Volver a la ruta». El diseño vuelve a MANUAL.
- `[Por confirmar]` Si ALM-07 y ALM-08 se pueden provocar con el simulador del profesor.
- `[Por confirmar]` Lo marcado en el apartado de formularios: fallos seguidos al entrar, formato del archivo de la misión, imagen del mapa, fotos y ruta sin terminar.
- `[Por confirmar]` Lista final de comprobaciones prevuelo.
- `[Por confirmar]` Reserva de batería del 20 % (F06). Sale de la entrega 3, asignación de funciones, «Calcular viabilidad y PNR». Sigue pendiente de respuesta del profesor.
- `[Por confirmar]` Velocidad y altitud sin GPS (ALM-04). El diseño las sigue enseñando. Si el simulador las calcula con el GPS, pasan a «Sin señal». El waypoint es el último conocido.
- `[Por confirmar]` Cuánto se acerca el dron al borde antes de que se mueva el mapa.
- `[Por confirmar]` Fuente de los mapas offline y niveles de zoom.

## 7. Lo que Figma no hace
En la aplicación tiene que funcionar todo esto.

| Elemento | Qué hace en la aplicación |
|---|---|
| Botones deshabilitados | Todos sacan el aviso con su motivo (fallo 81). En Figma, solo ocho de ejemplo |
| Campos de texto | Se escribe en ellos. En Figma, pulsar el campo enseña el error |
| Ficheros | Se abre el diálogo del sistema. El de Figma es solo una representación |
| Waypoints y geovalla | Se arrastran al preparar la misión. Los datos y los avisos cambian al soltar |
| Zona offline (F05) | Se arrastran las esquinas, los lados o el recuadro entero. Debajo se ve el mapa. El tamaño y el espacio cambian al soltar |
| Mover el mapa | Se arrastra con el ratón. En Figma está quieto |
| Zoom + y − | Acercan y alejan el mapa. También la rueda del ratón |
| Centrar mapa | Centra el mapa en el dron |
| Mapa de F04 | Cada clic añade un waypoint. En Figma sale la ruta entera |
| Pulsar un waypoint en F04-I y F04-IE | Lo elige, igual que en F04 |
| Desplegables de filtros | Filtran la lista al momento. Se suman a los demás filtros |
| Movimiento del dron | Continuo. En Figma son marcos seguidos |
| F07-01r | En Figma, al elegir destino sale además la alarma de viento. En la aplicación solo salen las alarmas activas |
| Opción o filtro ya elegido | Pulsarlo no cambia nada |
| Lista abierta de un desplegable | La opción actual lleva borde y ✓ (fallo 73). En Figma la lista abierta es un solo dibujo y no sabe cuál es la actual |
