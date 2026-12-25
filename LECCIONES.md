# LECCIONES — lecciones de las sesiones

## Lecciones por agente
Cada agente lee «Para todos» y su lista antes de empezar. El coordinador las actualiza después de cada prueba. Solo entra lo que se puede repetir en otra pantalla. Una línea por lección, con sus fallos (`entrega5/revision/fallos.md`). Si dos dicen lo mismo, se juntan.

### Para todos
- Se arregla un fallo y se mira lo de al lado. Quitar un rótulo de encima de la ruta lo puso encima del de la geovalla (11).
- Si un fallo sale en una pantalla, se busca en las demás que usan lo mismo. El punto fuera del mapa salió en cuatro sitios (20, 39, 50 y 52).
- Dos vistas que enseñan lo mismo leen el mismo dato. Si cada una elige por su cuenta, acaban distintas (3, 44, 49 y 56).
- Una lista se prueba y se diseña con una opción, con cinco y con más de las que caben (66).

### Desarrollador
- Todo punto nuevo que se pinta en un mapa entra también en el encuadre (20, 39, 50 y 52).
- El mapa no se mueve mientras la persona pulsa en él para poner algo (50).
- Un botón que sale donde estaba otro recibe el segundo clic de un doble clic. Lleva la protección de D34 (10, 22, 33 y 36). También el mapa, las filas, las opciones, el teclado y el botón que sigue igual pero actúa sobre otra cosa (60 y 63).
- Un texto que cambia el programa no cuenta como escrito por la persona (60).
- Un mapa sin encuadrar no acepta clics: daría una posición falsa (62). El límite del zoom no corta el encuadre automático (54 y 58).
- Si la lógica rechaza una orden, la pantalla enseña el motivo (64).
- Intro y Escape se prueban en cada formulario, lista y desplegable (19, 27, 30 y 34).
- El dron no cambia de estado sin una orden o una protección de a bordo (40 y 49).
- Una prueba no toca el mapa antes de que se dibuje por primera vez. En un ordenador pasa y en otro falla (`crearUnaMisionDibujadaYVolarla`).
- Cada corrección lleva una prueba que falla sin ella.
- Quitar una situación simulada no deshace lo que ya ha pasado en el vuelo. Solo «Todo normal» empieza de nuevo (67).
- El registro anota lo que ha pasado, no lo que se ha pulsado (67).
- Antes de cambiar la base de datos se mira si el dato se puede sacar de lo que ya guarda (70).
- El `NOCASE` de SQLite no iguala las letras con tilde. Los usuarios se comparan en C++ (72).
- Un valor con ruido justo en el límite necesita la misma espera que las alarmas. Si no, la lista salta (66).
- Una colocación que recuerda su sitio se calcula una vez, cuando han llegado todos los datos (65).
- Un binding que llama a `modelo.fila()` no se entera si cambian los datos. Se relee con las señales del modelo (70).
- En QML, un elemento con `enabled: false` deja pasar el clic a lo que hay debajo. Mejor un estado propio, y que el botón se quede con la pulsación (81).
- El motivo y el «deshabilitado» salen del mismo dato de C++. Motivo vacío quiere decir botón activo (81).
- Si un recuadro se mide en C++, los cortes de línea también se deciden en C++ (81).
- Una función que corre con un temporizador no llama a `permitido()`, porque borra el error que se está enseñando (64).
- Un texto no se encoge para caber. Se parte en líneas o se resume (84 y 86).
- `layer.enabled` sin tarjeta gráfica no es transparente. La lista con capa necesita su propio fondo (90).
- `QTest::mouseClick` dos veces no hace un doble clic. Se usa `mouseDClick` (70).

### Probador
- Se prueba con la base vacía, también en los diálogos (51).
- Se prueban datos lejanos o fuera de sitio: una foto en otra ciudad, un punto fuera de la geovalla (24, 39, 50, 52, 54 y 58).
- Se cruzan situaciones: todas las parejas de alarmas, en los dos órdenes y en cada paso del asistente (3, 40, 44, 49, 56 y 63).
- Doble clic en cada botón de paso (10, 22, 33 y 36).
- Cada fallo se apunta cuando se ve, no al final.
- Si el programa y un marco no coinciden, se mira también E4 antes de decir cuál está mal (53).
- Se mira la captura entera: qué hay debajo de cada rótulo y de cada botón. Cinco rondas no vieron el 65 ni el 66, y una persona los vio en su primera prueba.
- Se comprueba que el número de la tarjeta y la alarma dicen lo mismo (67).
- Un aviso se mira también unos segundos después de salir, no solo al pulsar (64).
- Una lista que se arrastra se prueba también arrastrada, y con un elemento más de los que caben (85, 89 y 90).

### Diseñador
- Cada lista y cada diálogo con lista lleva su estado vacío, con un texto que dice qué hacer (51).
- El texto no manda a un botón que ese rol no tiene (51).
- Al copiar un marco se revisa lo que no cambia solo: la cámara, el modo y la última orden (53).
- Cada situación necesita su final dibujado: qué se ve al acabar la ruta o al recuperar el enlace (45 y 53).
- Un rótulo fijo del mapa va en una franja fuera del terreno, no encima (65).
- El texto de una alarma nombra el botón exacto que hay que pulsar. Si no hay orden, no la promete (68).
- Dos botones que hacen cosas distintas no se llaman igual (71).
- Cada pantalla se repasa con los seis principios de Gestalt del Tema 6. Un mismo aspecto no puede significar dos cosas: elegido y acción principal (73).
- Al pasar de baja a alta fidelidad se comprueba que no se pierde lo decidido. Los recuadros de la telemetría estaban en E4 (69).
- El relleno del color principal es solo para la acción. Un texto o un estado con ese relleno parece un botón (73 y 77).
- El hueco entre campos se calcula con el error dentro. Así nada se mueve cuando sale (75).
- Un símbolo del mapa se comprueba también en la vista previa y en el PDF (76).
- Un texto de error en rojo solo cumple el contraste dentro de una tarjeta blanca, no sobre el fondo gris (91).
- En Figma los botones se buscan por su texto, no por el nombre de la capa. El simulador, con nombres inventados, no detecta ese error.
- El plugin enseña el texto del error en «Ver estado». No se pulsa otra orden mientras trabaja, porque la corta.
- El plugin de Figma se amplía con fases al final y sin cambiar `VERSION`. Así «Continuar» solo añade.

## 2026-11-27
- **Se evalúa el proceso, no solo el código.** Entregas 1–4 (documentos y prototipos) = 60 %, aplicación = 30 %, defensa = 10 %. No se empieza por el QML: primero usuarios, requisitos y escenarios.
- **Cada decisión de la interfaz se apoya** en un requisito, un escenario o una prueba con usuarios. Sin eso no se puede contestar en la defensa «de dónde sale esta pantalla».
- **El encargo está incompleto a propósito.** Lo que falta se obtiene en la entrevista con el «cliente» (el profesor) y con pilotos de drones, no se inventa.
- **QGroundControl solo sirve para el análisis de la competencia.** Copiar su código o sus pantallas está prohibido (suspenso del proyecto).
- **Cada miembro es responsable de una parte**, coordina al menos una entrega y sube su parte a git. No quitar trabajo a los compañeros, porque afecta a la evaluación entre compañeros.
- **Se puede usar IA, pero hay que declararlo**: herramienta y partes del código.

## 2026-11-27 — tabla de entrevistas
- La entrevista recoge la práctica actual y el problema real, no el uso imaginado del sistema futuro. Lo imaginado se marca como «Expectativa», no como hecho.
- La persona se construye con datos reales del entrevistado (Xtra2 UPV, vuelo manual), no con un escenario inventado. Un avión de ala fija no hace vuelo estacionario, así que Hover no encaja ahí.
- Si un autor es también entrevistado, se dice claramente en la metodología.

## 2026-11-27 — requisitos
- «Volere reducida» = tabla con descripción, criterio y fuente. No hacen falta las fichas completas (snow card).
- El criterio de aceptación debe ser un número o una prueba que se pueda hacer (no «cero errores», no «cumple la normativa»).
- No se puede exigir al simulador algo que no controlamos (frecuencia de 10 Hz).
- En los documentos no se usa punto y coma: frases cortas con punto.

## 2026-12-09 — objetos de tarea (E3)
- Una acción en la tabla de objetos = lo que hace el **usuario**. Lo que hace el sistema solo (revocar el acceso a las 72 h, comprobar la geovalla, calcular la ruta) va en la asignación de funciones, no en las acciones.
- Un atributo sin acciones propias y con datos de otros objetos (batería) se queda como atributo. Objeto = lo que el usuario busca, ve o cambia.
- Origen honesto: si un atributo solo está en los datos del simulador o en un RF, es D, aunque una palabra parecida salga en un escenario.
- Un concepto, un nombre y un sitio: el estado «pausa» no puede estar a la vez en el modo del dron y en el estado de la misión.
- El PDF final de E1 no tiene ID de requisitos (RF-01…). El profesor no puede comprobar «RF07» en otras entregas hasta que se añadan los ID.
- La columna Origen debe ser clara: un solo conjunto de códigos para atributos y acciones, con leyenda.
- Comprobar una fuente = citarla. Si no hay cita, es «Dominio», y hay que saberlo antes de la defensa.
- «Enséñame de dónde lo has sacado» = explicarlo en el chat o en una nota, NO cambiar el formato del documento de la entrega.
- Un objeto hijo tiene su propia fila con atributos y aparece como atributo en el padre: Misión → Ruta → Waypoint. El padre se ve en el nombre: «Ruta (en Misión)».
- «Histórico de X» no suele ser un atributo, sino una lista de objetos padre con filtro (histórico de vuelos = misiones con «Dron asignado»).
- Los valores actuales (telemetría ahora) son del Dron. El registro de todo el vuelo (traza) es de la Misión. Un concepto, un sitio, sin duplicados.
- El tipo de alarma es un atributo de Alarma, así que entran todas las alarmas de nuestros documentos, aunque no estén en E1. Eso se explica en «Cambios».
- Acción crítica según el Tema 5 = confirmación O condición previa. Los números RF/R no se entienden en el texto de la tabla: nombrar las acciones igual que en la tabla.
- No mezclar tablas de otros con la propia sin que se pida.

## 2026-12-15
- Pasar trabajo a Claude Code: el contexto permanente va en CLAUDE.md, la tarea puntual en el master prompt. No mezclarlos.
- Antes de trabajar, comprobar que los archivos existen de verdad y que están descargados de iCloud.
- Claude Code hace push con los permisos de git de quien lo usa. No hace falta gh. `git ls-remote origin` dice si hay acceso y si el repositorio está vacío.
- En un grupo que trabaja por turnos, el aviso en el chat al empezar y al terminar sustituye al plan por días. `git pull` antes de empezar y `git push` al terminar evitan conflictos.
- Un contenedor del diagrama de contenidos no es siempre una pantalla. Los contenedores en paralelo (») van en la misma pantalla. Los pasos cortos van en un panel lateral o un diálogo. Si no, un asistente de emergencia taparía los mandos.
- El diagrama de contenidos no dice cómo se vuelve al inicio ni dónde se ve el modo. Hace falta una barra de estado común. El modo activo siempre visible (Tema8, confusión de modos).
- Un prototipo de interfaz de supervisión enseña también los estados anómalos (modo manual, sin enlace, alarma), no solo el vuelo normal (Tema7).
- Con varios asistentes de IA en el grupo, las reglas viven en un solo archivo (`CLAUDE.md`) y `AGENTS.md` solo remite a él. Dos copias de las reglas acaban siendo distintas.
- Una guía para personas no lleva comandos. Lo técnico (git) lo hace el asistente. La persona decide y revisa.
- Los nombres de archivo también en el idioma del equipo: `LECCIONES.md`, no `UROKY.md`.

## 2026-12-15 — wireframes y Figma
- Un plan escrito por el asistente puede decir cosas que la persona no ha leído («el grupo dibuja en Figma»). Antes de un paso, decir en una frase qué se va a entregar y dónde se verá: un texto o un dibujo.
- Una especificación en px no es un diseño. La persona entiende el diseño cuando lo ve. Enseñar pronto una pantalla dibujada ahorra rondas de cambios.
- En Figma, un marco es una imagen fija. Cada estado que el usuario debe ver en la prueba necesita su propio marco. Por eso salen más marcos que pantallas.
- El usuario de la estación no es un usuario de web. Nada de botones que no sirven en vuelo: sin «Inicio» ni «Cerrar sesión» con el dron en el aire, un solo «Reconocer», nombres de botón que dicen lo que hacen («Elegir destino», no «Abrir asistente»).
- Una alarma va por pasos. Primero se reconoce con poca información y texto grande. Después se muestran la acción, la batería y el destino recomendado. No repetir la causa si ya está en el título.
- Lo que se hace con la emisora (pitch, zoom, foto) no se pone en la pantalla. Pulsar botones en el portátil con el dron en vuelo no es realista.
- El mapa es lo principal en vuelo. La telemetría, la brújula, la barra PNR y el vídeo van encima del mapa, sin tapar la ruta ni el dron.
- La geovalla puede ser la zona permitida (se vuela dentro), no solo la prohibida. Cambia el texto de la alarma ALM-06. Hay que explicarlo en «Cambios».
- Cada cambio de diseño que contradice E2 o E3 se apunta en el momento (tabla «antes, ahora, motivo»). Así el apartado «Cambios» de la entrega sale solo.
- El MCP de Figma en el plan Starter tiene un límite de llamadas. Para un prototipo grande hay que agrupar el trabajo en pocas llamadas o tener un plan de reserva (el grupo dibuja con la especificación).

## 2026-12-15 — plugin de Figma
- Cuando una herramienta tiene un límite (el MCP de Figma en el plan Starter), se busca otra vía con lo que ya hay. El código que se mandaba al MCP sirve casi igual como plugin local de Figma. Sin límite y se repite con una tecla.
- Un plugin que se ejecuta muchas veces tiene que borrar primero lo que dibujó antes. Si no, cada ejecución deja copias.
- El plugin escribe su informe en la propia página de Figma. Así los avisos se leen en una captura, sin abrir la consola.
- Figma no deja que una espera («After delay») valga solo en un flujo, ni que un marco inicie dos flujos. Se resuelve con una copia del marco (F07a2) y con un flujo común para la inspectora.
- Los datos de ejemplo tienen que ser coherentes en todo el marco. Si la alarma dice 30 %, la barra de estado, la telemetría y la barra PNR también. Un número que no cuadra confunde en la prueba.
- Lo elegido se marca igual en todas las pantallas: fondo oscuro y texto blanco (filtros, opción de destino).
- Comprobar en la captura el estado real, no el que se espera. Una edición que «no dio error» puede no haberse aplicado (un `cd` que falló, un plugin que no se volvió a ejecutar).
- El asistente no puede pulsar en el modo Play de Figma desde segundo plano. Para comprobar un prototipo sin tomar la pantalla, se comprueban las transiciones con código: lo que existe en Figma contra la tabla de la especificación, y el recorrido de cada flujo.
- Preguntar a la persona cómo quiere trabajar con git. Kyrylo quiere push solo cuando lo pide.

## 2026-12-15 — revisión de un usuario real
- Un usuario real ve en minutos lo que el diseñador no ve. Kyrylo, piloto, leyó «Inicio» junto a «Cerrar sesión» como «Iniciar sesión». Dos botones juntos se leen como una pareja: lo que no va junto, se separa.
- La proximidad y la continuidad (Gestalt) agrupan aunque no se quiera. Tres botones iguales en una fila parecen una sola función. Una acción distinta va en otro sitio, junto a lo que hace (elegir misión, en la tarjeta de la misión).
- Un dato se escribe junto a lo que mide. El margen de batería, entre la marca PNR y el final de la batería. El periodo de acceso, en la fila de la misión, no en un aviso suelto.
- Una pantalla muestra solo los datos que valen en ese momento. En «Inicio» el dron está en tierra: sin modo de vuelo. La inspectora no vuela: sin datos de vuelo.
- La negrita, un color o un recuadro tienen que querer decir algo. Si no, el usuario busca un significado que no existe.
- Agrupar la telemetría por lo que el piloto busca (vuelo, dron, misión). Se mira una fracción de segundo, a veces de reojo.
- Se apunta el motivo de cada cambio en el momento, en la tabla «antes, ahora, motivo». Es material directo para «Cambios» y para la defensa.
- En un componente compartido, un botón que se oculta en unas pantallas deja hueco. Con auto layout el hueco desaparece.
- Una idea técnica que no funciona (hot reload) se quita enseguida y se apunta. Si no, deja efectos raros («Running…» sin fin) que confunden a la persona.


## 2026-12-16 — etiquetas y significado del color
- Un grupo de botones sin subtítulo obliga a adivinar. «Alta (4)» no dice qué es alto. Si las mismas palabras (alta, media, baja) se usan para alarmas y para hallazgos, hay que decir cuál es cuál.
- Antes de quitar algo que confunde, mirar de dónde viene. El filtro era un paso de CU4 (E2). Quitarlo rompía la tarea de la prueba. La solución fue explicarlo, no borrarlo.
- Un color tiene que significar lo mismo en todos los estados de la pantalla. Negro = entra en el filtro. Así no hace falta leyenda.
- Resaltar en vez de ocultar deja el contexto (los demás hallazgos siguen en la ruta). Si se aparta del caso de uso, se apunta en «Cambios».
- Al empezar, preguntar en qué punto está la persona, aunque el traspaso diga otra cosa. El traspaso daba el paso 2 por cerrado y Kyrylo quería seguir con él.


## 2026-12-16 (noche) — revisión con la teoría y ajustes de Kyrylo como piloto
- Colocar un panel no es solo ver que no tapa nada. Hay que recorrer la tarea: dónde mira el piloto y dónde pulsa en cada paso. El asistente estaba a 1000 px del mapa donde se elige el destino.
- Un dato se muestra una sola vez y en su grupo. La batería salía en la barra, en la telemetría y en la barra PNR. Repetir datos no da seguridad, da ruido.
- Lo que no se entiende se quita. «Satélites» no le decía nada al piloto, y la pérdida de GPS ya es una alarma.
- Los controles que pertenecen a algo van dentro de ese algo. Los botones del zoom fuera del mapa no se leían como parte del mapa (Gestalt, región común).
- Dos controles con el mismo nombre y distinto efecto confunden (H4). La opción y el botón de F07c se llamaban igual: «Aterrizar aquí».
- En una alarma no se separa ni se mueve un mando: se resalta. La posición fija ayuda a la memoria del piloto (ISA-101).
- Un navegador se hace como en una web: enlaces de texto y la página actual marcada. Un botón oscuro con solo «Inicio» parecía «Iniciar sesión». La casa con texto lo deja claro (H6).
- Después de un cambio global (la barra), mirar un marco de cada tipo: inicio, vuelo e inspección. En vuelo «Cerrar sesión» está oculto y la caja del modo se montaba sobre el nombre.
- El orden de los pasos del plugin importa. Alinear el mapa antes de bajar todo 8 px dejó el mapa desalineado con el vídeo. Lo que alinea va al final.
- Texto que cambia de largo junto a un borde: grupo con auto layout y restricción a la derecha, para que crezca hacia dentro.


## 2026-12-17 — del Figma al QML
- «Igual que en Figma» quiere decir igual en todo: textos, datos de ejemplo, negritas y posiciones. Hacer el QML desde la especificación escrita dejó muchas diferencias pequeñas que el usuario vio enseguida. Hay que mirar cada marco de Figma, no la descripción.
- Si la herramienta de Figma no responde (límite de llamadas del plan), se puede recorrer el archivo con la tecla N (siguiente marco) y ampliar las zonas con detalle.
- Lo que el usuario pide explícitamente gana a Figma, pero se apunta como diferencia (barra de F02 sin batería).
- Una ventana de 1920 × 1080 no cabe en un portátil. El lienzo se escala y la ventana se abre maximizada.
- Una prueba automática de clics por los casos de uso encuentra enseguida un botón movido. Si cambia la posición de un botón, primero se corrige la prueba y después se mira si el fallo es del programa.
- Un paso de asistente no pone el botón de confirmar donde estaba el del paso anterior. Así un doble clic no confirma dos pasos.

## 2026-12-18
- Probar solo el camino previsto no encuentra los errores graves. Los seis problemas de seguridad salieron al pulsar fuera de él.
- El estado que debe durar entre pantallas (alarma, destino) va en un singleton, no en la pantalla.
- El diseño va primero en Figma y después en el QML. Si se cambia antes el QML, hay que hacer el trabajo dos veces.
- Comparar los textos, tamaños y posiciones de Figma y QML con un programa encuentra diferencias que a ojo no se ven.
- Una evaluación simulada encuentra errores de la interfaz, pero no sustituye a los usuarios.
- Figma también se prueba con clics. Las transiciones estaban creadas sin avisos, pero las esperas no saltaban y el vídeo tapaba el mapa.
- Una tabla nueva copia el orden y el sitio de las columnas de la tabla parecida que ya existe (Gestalt, similitud).
- La API de Figma pide las esperas («After delay») en segundos. Con milisegundos, 5 s son más de una hora y nadie lo avisa.
- Un componente interactivo de Figma recuerda su variante entre marcos que usan el mismo nombre de capa. Si el tamaño también es una variante, se lo lleva al marco siguiente. Un componente por tamaño y un nombre por vista.
- Lo que no se pulsa no lleva recuadro de botón (Gestalt, similitud). Fases, avisos y contadores van como texto o como pasos.
- Un botón que no se puede usar va en gris. No desaparece ni se queda con aspecto activo (Tema 6).
- Un color, un significado. Si el negro es «acción principal», lo elegido se marca de otra forma (borde grueso y ✓).
- Dos textos iguales con dos funciones distintas confunden. Cada uno dice lo que hace («Filtrar por prioridad»).
- La teoría se comprueba en todas las pantallas a la vez, puestas una al lado de la otra. Así se ven las diferencias entre pantallas parecidas.
- Lo que funciona y lo que no se escribe en la memoria. Quien evalúa va a pulsar en todas partes.
- Antes de decir que algo es nuevo en GitHub, se mira `origin/main`. El enlace de Figma ya estaba.
- E4. Comprobar la selección del destino con P1 y P2. Aceptar solo la opción inicial puede ocultar un error de confirmación.
- En las revisiones de la memoria, comprobar que el Word y el PDF conservan los mismos apartados y la numeración de las tablas.

## 2026-12-23 — Entrega 5: diseño y aplicación
- El coordinador reparte y revisa. No hace el trabajo de los agentes (corrección de Kyrylo).
- Quien programa no encuentra sus propios fallos. 65 pruebas correctas no vieron que un vuelo no se podía terminar. Lo encontró el probador usando el programa.
- Se programa y se prueba por partes pequeñas. Al final, una prueba completa desde cero.
- Los avisos a un agente llegan tarde. Si el encargo es grande, puede acabarlo entero antes de leer el cambio. El tamaño de la parte se decide al principio.
- El probador apunta cada fallo cuando lo ve, no al final. Al cortar la sesión se perdió lo de la segunda ronda.
- Un simulador de Figma no reproduce la memoria de Figma. «0 errores» en el simulador no quiere decir que termine en Figma.
- Un plugin largo de Figma necesita pausas de verdad (`setTimeout`), trabajar por partes y poder seguir donde se cortó.
- `setBoundVariableForPaint` pierde la opacidad en Figma. Hay que volver a ponerla.
- Antes de decir que el programa no es igual que el diseño, se mira también E4. El orden de la telemetría estaba bien en el programa y al revés en la página nueva de Figma.
- Una captura puede salir después de mover el mapa. Antes de apuntar un fallo se repite desde el principio.
- El fondo de la pantalla necesita más contraste que las tarjetas. Con todo en blanco, los bloques se leen como uno solo.
- El mapa y la geovalla son dos cosas. El mapa llena su caja y el dron nunca sale de él.

## 2026-12-23 (tarde) — Entrega 5: correcciones con agentes (Isaac)
- Antes de corregir se comprueba el punto de partida en la máquina donde se trabaja. Una prueba que pasaba en macOS fallaba en Linux por una mayúscula en el nombre de una carpeta.
- El QML puede usar funciones de una versión de Qt más nueva que la del laboratorio. Hay que saber pronto qué Qt hay allí.
- Dos probadores a la vez solo si escriben en archivos distintos. El coordinador junta los resultados después.
- Cada corrección lleva una prueba que falla sin ella. Así se ve que la prueba mira lo que tiene que mirar.
- Arreglar un fallo puede crear otro cerca (el rótulo DRN-01 dejó de tapar la ruta y pasó a tapar el de la geovalla). Por eso se vuelve a probar lo de alrededor.
- Un botón que aparece en el mismo sitio que el anterior recibe el segundo clic de un doble clic. La protección vale para todos los botones de paso, no solo para los mandos.
- La prueba completa encuentra lo que las pruebas por partes no ven: dos alarmas que se cruzan (fallo 49).

## 2026-12-25 — Entrega 5: lecciones para los agentes (Kyrylo)
- Los agentes no aprenden solos. Aprenden de lo que leen al empezar. Por eso las lecciones están en un apartado para ellos.
- Un repaso con las lecciones encontró más que la lista de fallos: de 4 fallos leves se pasó a 1 grave que estaba desde el principio (56).
- Corregir trae fallos nuevos (54 y 63). Lo corregido se vuelve a probar antes de darlo por bueno.
- Antes de empezar se dice cuándo se para. Si no, siempre queda otro fallo leve.
- Una persona ve en media hora lo que las pruebas automáticas no miran: lo que se tapa, lo que confunde y lo que falta. La prueba a mano va antes, no al final.
- Se repasan los requisitos de E2 y E3 contra el programa. «Registrarse» estaba escrito y no se había hecho (72).
- El desarrollador puede empezar por la lógica mientras el diseñador dibuja. No tocan los mismos archivos.
- El conector de Figma tiene un límite en el plan gratuito. La especificación no puede depender de él.
- Al parar a mitad, primero se paran los agentes, después se compila y se pasan las pruebas, y solo entonces se guarda.

## 2026-12-25 (tarde y noche) — Entrega 5: trabajo con agentes (Kyrylo)
- Se hace push a `main` en cada etapa comprobada: compila y pasan todas las pruebas. Ni por tiempo ni con algo a medias.
- Antes del push se compila una copia limpia de lo que se va a subir, no la carpeta donde trabaja el agente. La copia lleva también `entrega5/fotos`.
- Volver atrás en la conversación (rewind) o cerrar el programa corta a los agentes y se pierde lo que no han guardado.
- Las pruebas se parten en grupos que corren a la vez. Se pasan todas y se tarda alrededor de un minuto.
- Si el coordinador y la especificación dicen cosas distintas, el agente lo avisa y no elige solo. Así salió D52.
- Un mensaje de error solo pide lo que se puede hacer en esa pantalla (93).
- Un botón deshabilitado que dice el motivo ayuda más que uno que no responde (D48, idea de Kyrylo).
- Para probar a mano se da una lista con pasos numerados, por partes, con lo que tiene que pasar en cada uno. Se abre siempre la última versión y se cierran las antiguas.
- Las horas prometidas se quedaron cortas. Se cuenta también la prueba y la segunda vuelta de correcciones.
- Con poco tiempo, a cada agente se le pide solo lo que hace falta para entregar. Lo demás se deja para después.
- Antes de escribir un documento se pregunta quién lo hace. La memoria y el manual ya los llevaba Alejandra.
- El guion de una demostración se pasa entero en el programa antes de escribirlo. Así salió el fallo 94 y se cambió el orden.
- Las instrucciones para una persona dicen también cuándo hay que esperar y qué mensaje significa «terminado».
