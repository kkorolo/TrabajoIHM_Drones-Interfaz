# Entrega 4 · Prototipos (15 %) · Plan de trabajo

Fecha límite: viernes 18-12-2026. Coordinadora: Alejandra Franco.

## Contenido mínimo (enunciado)
1. Prototipo de baja fidelidad **en Figma** (navegable), evaluado con al menos 3 usuarios.
2. Prototipo navegable en QML **sin lógica** (solo pantallas y transiciones, datos de ejemplo).
3. Cambios tras la evaluación. Si cambia un requisito, se actualiza en la especificación y se explica.

Tema B: portátil de 1920x1080 a pleno sol (alto contraste, objetivos grandes). Cuatro partes: planificación, vuelo y telemetría, alarmas y emergencias, revisión de la inspección. Dos roles (piloto, inspector). Modos manual y automático. No se copia QGroundControl.

## Pasos
Cada paso empieza solo con el permiso de la persona que trabaja. Tras cada paso: commit y push.

| Paso | Qué | Estado |
|---|---|---|
| 0 | Lectura de enunciado, E1–E3, Tema6–8 y prácticas. Resumen en `CLAUDE.md` | Hecho |
| 1 | Mapa de pantallas: `entrega4/mapa_pantallas.md` | Hecho |
| 2 | Wireframes: especificación (`entrega4/wireframes_figma.md`) y dibujo en Figma | Hecho: 24 marcos y transiciones (plugin `entrega4/plugin_figma/`). Verificación de las transiciones hecha. Revisión de F14 y recorrido de CU1–CU4 en Play (2026-12-16). Falta la revisión del grupo |
| 3 | Plan de evaluación: `entrega4/plan_evaluacion.md` | La prueba con usuarios no se ha hecho (corregido el 2026-12-18). En su lugar, evaluación simulada: `entrega4/evaluacion_simulada.md` |
| 4 | Prototipo QML: `prototipo_qml/` | Hecho (2026-12-17): 24 marcos de Figma y sus transiciones, color en las alarmas. Probado: compila y CU1–CU4 llegan. Falta la etiqueta `entrega4` |
| 5 | Cambios tras la evaluación | Hecho en Figma y en el QML (2026-12-18) con la evaluación simulada |
| 6 | Documento de la entrega (memoria) | Lo hace otra persona del grupo. Datos en `traspaso/2026-12-18_kyrylo.md` |

**Paso 2. Wireframes para Figma.** Archivo `entrega4/wireframes_figma.md`. Para cada pantalla, una especificación que se pueda dibujar rápido en Figma: marco de 1920x1080, rejilla, bloques con tamaño y posición, textos de ejemplo en español, solo grises (baja fidelidad). Aparte, la lista de transiciones del prototipo de Figma (qué elemento → a qué marco), para probar con usuarios sobre un prototipo navegable. Después **Claude Code dibuja en Figma** los 24 marcos y las transiciones según la especificación (decisión de Kyrylo, 2026-12-15). El grupo revisa el dibujo y lo corrige si hace falta. Se declara en el uso de IA.

**Paso 3. Plan de evaluación con ≥3 usuarios.** En español: tareas de la prueba (de los casos de uso de E2 y del escenario anómalo), métricas (éxito, tiempo, errores, comentarios), protocolo corto y cuestionario (por ejemplo SUS, Tema8). Plantilla de la tabla de resultados. **La prueba la hacen las personas del grupo. Los resultados no se inventan.**

**Paso 4. Prototipo QML navegable.** En `prototipo_qml/`. Qt 6 Quick con qmake (`.pro` + `.qrc`), como en las prácticas. Una ventana principal y una pantalla por cada pantalla del mapa, con navegación entre ellas. Datos falsos en QML (ListModel, constantes). Sin lógica C++ y sin simulador. Un `Theme.qml` singleton (colores de alto contraste, tamaños de letra). Los estados de alarma se ven. README con los pasos para compilar en el laboratorio. Etiqueta git `entrega4`. Nivel de Qt: el de las prácticas o un poco más, explicando lo nuevo.

**Paso 5. Cambios tras la evaluación.** Con los resultados reales: tabla «problema detectado → cambio → pantalla → requisito afectado», cambios en QML y lista de lo que hay que actualizar en la especificación.

**Paso 6. Documento de la entrega (PDF, en español).** Introducción. Cambios respecto a entregas anteriores. Prototipo de baja fidelidad en Figma (capturas y enlace). Evaluación (participantes, tareas, resultados). Cambios tras la evaluación. Prototipo QML (capturas y esquema de navegación). Registro de contribuciones. Declaración de uso de IA (herramienta y partes, sale de `LOG.md`).

## Reglas
- No inventar requisitos ni datos. Si falta algo: `[Por confirmar]` y preguntar.
- No salir de la entrega 4. Formatos compactos, sin jerga.
- Decir con claridad dónde un diseño es débil y por qué, con referencia a la teoría.
