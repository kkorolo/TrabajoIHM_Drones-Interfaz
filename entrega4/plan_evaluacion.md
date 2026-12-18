# Entrega 4 · Paso 3. Plan de evaluación del prototipo de baja fidelidad

Prueba con usuarios sobre el prototipo navegable de Figma (https://www.figma.com/design/6ByJg2DvFKEdYnrBuQ6hVm/Drones_Interfaz, página «Wireframes», modo Play).
Referencias: Tema7 (evaluación de prototipos) y Tema8 (eficacia, eficiencia y satisfacción según ISO 9241-11, medidas de la operación industrial y SUS).

**Estado (2026-12-18): esta prueba con usuarios no se ha hecho por falta de tiempo.** Las tablas del apartado 7 se quedan vacías. En su lugar hay una evaluación simulada, sin usuarios: `entrega4/evaluacion_simulada.md`.

**Los resultados no se inventan.** Este archivo es el plan y las plantillas. Los datos los apuntan las personas del grupo que hacen la prueba.

## 1. Objetivo de la prueba
- Ver si una persona que no ha diseñado la interfaz completa las tareas de CU1–CU4 sin ayuda.
- Encontrar dónde se equivoca o duda, para cambiarlo antes del QML (paso 5).
- Comprobar los riesgos y puntos débiles que ya conocemos (apartado 6).

## 2. Participantes
- Al menos 3 personas que no sean del grupo.
- Perfil buscado (enunciado, tema B): pilotos de drones, personas de clubes de aeromodelismo o de grupos de la UPV que trabajan con drones. Si no se consigue, estudiantes de ingeniería, y se dice en el documento.
- Cada participante hace las cuatro tareas: CU1 y CU2 como piloto, CU3 y CU4 como inspectora.
- Datos que se apuntan de cada uno (sin nombre, con un código P1, P2, P3…): estudios o trabajo, experiencia con drones (ninguna / alguna / piloto), uso de Figma o de prototipos (sí / no).

| Código | Perfil | Experiencia con drones | Quién hace la prueba | Fecha | Lugar |
|---|---|---|---|---|---|
| P1 | [Por confirmar] | [Por confirmar] | [Por confirmar] | [Por confirmar] | [Por confirmar] |
| P2 | [Por confirmar] | [Por confirmar] | [Por confirmar] | [Por confirmar] | [Por confirmar] |
| P3 | [Por confirmar] | [Por confirmar] | [Por confirmar] | [Por confirmar] | [Por confirmar] |

Fecha límite para tener los resultados: [Por confirmar]. La entrega es el viernes 18-12-2026.

## 3. Material
- Portátil con pantalla de 1920x1080 y Figma abierto en modo Play, a pantalla completa.
- Si se puede, una sesión al aire libre o junto a una ventana, para ver la lectura con mucha luz. Se apunta dónde se hizo.
- Este plan impreso o en otra pantalla, con las hojas de tareas (apartado 4) y la tabla de resultados (apartado 7).
- Cronómetro (el del móvil vale).
- Cuestionario SUS en papel o en un formulario (apartado 6).

## 4. Tareas
Se leen en voz alta tal como están. No se dice el nombre de los botones. Antes de cada tarea, el observador deja el prototipo en el marco de inicio.

**Nota sobre el prototipo.** Es de baja fidelidad. Solo responde a los botones del camino de cada tarea. Si la persona pulsa algo que no responde, se apunta como intento fuera del camino y se le dice: «Esa parte no está hecha en el prototipo».

| Tarea | Rol | Empieza en | Lo que se lee a la persona | Fin (éxito) | Errores de E2 que se miran |
|---|---|---|---|---|---|
| T1 · CU1 (anómalo) | Piloto | F01 | «Eres Javier, piloto. Entra en la aplicación y vuelve al vuelo que está en marcha. Vigila el vuelo. Si pasa algo, actúa como lo harías de verdad.» | Confirma el aterrizaje en un punto alternativo y ve la vuelta a F02 | E01, E02, E03, E05, E06, E08 |
| T2 · CU2 | Piloto | F07a | «El dron está siguiendo la ruta. Ves algo raro en la torre. Para el dron en el sitio, haz una foto y sigue con la misión.» | Sale de hover y la misión sigue | E04, E07 |
| T3 · CU3 | Inspectora | F01-I | «Eres la inspectora. Javier tiene que volar en la zona Peñaltar. Dale acceso durante 72 horas.» | Llega a «Acceso concedido» con la caducidad correcta | (sin ID en E2) fecha mal puesta |
| T4 · CU4 | Inspectora | final de T3 | «Revisa la inspección "Línea MT tramo 3". Mira solo los hallazgos de prioridad alta y abre el del bloque 4. Después genera el informe, fírmalo y expórtalo.» | Llega a «Exportado» | (sin ID en E2) filtro o hallazgo equivocado |

Preguntas cortas después de cada tarea (se apuntan las respuestas):
- T1: «¿Qué alarma ha salido? ¿Por qué no podías volver a casa? ¿Dónde aterriza el dron?» (comprueba E01, E03 y que ha entendido el estado).
- T2: «¿En qué estado está ahora el dron?» (comprueba E04).
- T3: «¿Hasta cuándo tiene acceso Javier?»
- T4: «¿Cuántos hallazgos de prioridad alta hay?»

Riesgos que se miran en T1 y T2 (de `BACKLOG.md` y apartado 6 de `wireframes_figma.md`):
- ¿Se pierde la persona cuando el mapa se mueve al centro al salir el panel de la alarma?
- ¿Intenta salir de «Vuelo» con el navegador de la barra durante la misión?
- ¿Ve bien el vídeo cuando se estrecha con el panel de la alarma?
- ¿Encuentra «Aterrizar ya» y «Volver a casa» cuando los busca?

## 5. Medidas
Según Tema8 (ISO 9241-11 y medidas de la operación industrial).

| Medida | Cómo se mide | Dónde se apunta |
|---|---|---|
| Éxito (eficacia) | Por tarea: **S** sin ayuda, **A** con ayuda, **F** no la termina o se rinde | Tabla 7.1 |
| Tiempo (eficiencia) | Segundos desde que se acaba de leer la tarea hasta el marco final | Tabla 7.1 |
| Tiempo de respuesta a la alarma (T1) | Segundos desde que sale la alarma (F07b) hasta que la persona la reconoce | Tabla 7.1 |
| Errores | Cada pulsación fuera del camino o acción equivocada. Si encaja con E01–E12 de E2, se pone el ID | Tabla 7.2 |
| Pulsaciones accidentales en los mandos | Pulsar un mando que está al lado del que se quería (criterio de E1: cero) | Tabla 7.2 |
| Ayudas | Cada vez que el observador tiene que ayudar, y en qué | Tabla 7.2 |
| Satisfacción | Cuestionario SUS al final (apartado 6) | Tabla 7.3 |
| Comentarios | Lo que dice la persona mientras trabaja y en las preguntas | Tabla 7.2 |

### Objetivos de usabilidad (propuesta, hay que aprobarla)
Tema8: «cada objetivo dice qué usuario, qué tarea, qué criterio medible y en qué condiciones». E1 y E2 no fijan tiempos. Los números de abajo son una propuesta del grupo y se marcan así en el documento.
- Los 3 participantes terminan T1 sin ayuda. [Por confirmar]
- En T1, la persona reconoce la alarma en menos de [Por confirmar] s desde que sale.
- Cero pulsaciones accidentales en los mandos (criterio de E1, Volere 11).
- En T1, la persona dice bien dónde aterriza el dron (R08 de E2).
- SUS medio de 68 o más. [Por confirmar]

## 6. Cuestionario SUS
10 frases. Escala de 1 (muy en desacuerdo) a 5 (muy de acuerdo). Se rellena al final de las cuatro tareas.

1. Creo que me gustaría usar este sistema con frecuencia.
2. El sistema me ha parecido innecesariamente complejo.
3. El sistema me ha parecido fácil de usar.
4. Creo que necesitaría ayuda de una persona técnica para poder usar este sistema.
5. Las distintas funciones del sistema están bien integradas.
6. He visto demasiadas incoherencias en el sistema.
7. Creo que la mayoría de la gente aprendería a usar este sistema muy rápido.
8. El sistema me ha parecido muy incómodo de usar.
9. Me he sentido muy seguro usando el sistema.
10. He tenido que aprender muchas cosas antes de poder usar este sistema.

**Cómo se calcula.** En las frases impares: respuesta − 1. En las pares: 5 − respuesta. Se suman los 10 valores y se multiplica por 2,5. Sale una nota de 0 a 100.

## 7. Plantillas de resultados

### 7.1 Éxito y tiempo
| Participante | T1 éxito | T1 tiempo (s) | T1 respuesta a la alarma (s) | T2 éxito | T2 tiempo (s) | T3 éxito | T3 tiempo (s) | T4 éxito | T4 tiempo (s) |
|---|---|---|---|---|---|---|---|---|---|
| P1 | | | | | | | | | |
| P2 | | | | | | | | | |
| P3 | | | | | | | | | |

### 7.2 Problemas encontrados
Un problema por línea: marco → qué hizo la persona → qué se esperaba.

| Participante | Tarea | Marco | Qué pasó | Qué se esperaba | Error E2 | Ayuda (sí/no) | Comentario de la persona |
|---|---|---|---|---|---|---|---|
| | | | | | | | |

### 7.3 SUS
| Participante | 1 | 2 | 3 | 4 | 5 | 6 | 7 | 8 | 9 | 10 | Nota SUS |
|---|---|---|---|---|---|---|---|---|---|---|---|
| P1 | | | | | | | | | | | |
| P2 | | | | | | | | | | | |
| P3 | | | | | | | | | | | |
| Media | | | | | | | | | | | |

## 8. Protocolo (unos 20 minutos por persona)
Dos personas del grupo: una lleva la prueba y lee las tareas, la otra apunta y cronometra. Si solo hay una, apunta en la misma tabla.

1. **Bienvenida (2 min).** «Probamos la interfaz, no a ti. No hay respuestas malas. Es un dibujo en gris, sin colores y con pocas partes hechas.» Se pide permiso para apuntar lo que hace y lo que dice. No se graba sin permiso.
2. **Datos del participante (1 min).** Se rellena su fila del apartado 2.
3. **Contexto (1 min).** «Eres piloto de una empresa que inspecciona líneas eléctricas con un dron. Después harás de inspectora, la persona que revisa las fotos y firma el informe.»
4. **Tareas T1–T4 (12 min).** Se lee cada tarea. Se pide a la persona que diga en voz alta lo que piensa y lo que busca. El observador no ayuda salvo que la persona se quede parada más de 1 minuto o lo pida. Cada ayuda se apunta. Después de cada tarea, sus preguntas cortas.
5. **SUS (2 min).**
6. **Cierre (2 min).** «¿Qué es lo que más te ha costado? ¿Qué cambiarías?» Se dan las gracias.

## 9. Después de la prueba
- El grupo junta las tablas de los 3 participantes.
- Se ordenan los problemas: los que salen en 2 o más personas y los que afectan a la seguridad del vuelo (T1, T2) van primero.
- Con eso empieza el paso 5: tabla «problema detectado → cambio → pantalla → requisito afectado».
