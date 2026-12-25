# Contexto del proyecto IHM (para el asistente de IA: Claude Code o Codex)

Este archivo vale para cualquier asistente. Codex llega aquí desde `AGENTS.md`.

## Quién y qué
- Grupo de 4 personas de la UPV, Grado en Informática Industrial y Robótica: Isaac Garrido, Kyrylo Korolov, Alejandra Franco Vicente y Luisa Fernanda Arango Torres.
- Asignatura IHM: proyecto «interfaz de supervisión de un sistema automatizado». Vale el 40 % de la nota.
- Tema del grupo: **B, estación de tierra para un dron de inspección** (Qt 6, Qt Quick/QML + C++). Portátil de 1920x1080 usado a pleno sol. No se copia QGroundControl.
- Cuatro partes: planificación de la misión, vuelo y telemetría, alarmas y emergencias, revisión de la inspección.

## Reglas de trabajo
- Los documentos de la asignatura se escriben **en español**.
- **Todos los textos de los diseños (Figma) y del programa (QML) van en español.** Los comentarios del código también.
- Todos los archivos .md del proyecto van solo en español.
- Responde en el idioma de quien escribe. Con Kyrylo, en ucraniano. Con el resto del equipo, en español.
- El avance se apunta en archivos .md: `LOG.md` (hechos y decisiones), `LECCIONES.md` (lecciones de cada sesión), `BACKLOG.md` (tareas abiertas). Al final de cada sesión se actualizan los tres.
- En los documentos de la asignatura no se usa punto y coma. Frases cortas con punto, para que el texto se lea como escrito por una persona.
- Formatos compactos y simples. Sin formatos pesados (fichas Volere completas) ni jerga si no se piden.
- Cuando alguien manda un borrador: corregir poco y mantener su estructura.
- Hacer solo lo que se pide. No mezclar tablas de compañeros sin que lo pidan. No inventar sistemas de códigos de fuentes nuevos.
- No inventar requisitos ni datos. Si algo no está en los archivos, se marca `[Por confirmar]` y se pregunta.

## Forma de trabajar del grupo
- Trabaja una persona cada vez.
- Antes de empezar: avisa en el chat del grupo de que empieza y hace `git pull`.
- Al terminar: hace commit y `git push`, y escribe en el chat que ha terminado y qué ha hecho.
- Mientras alguien trabaja, nadie toca su parte.
- No hay reparto fijo de roles ni plan por días.
- Cada persona usa su asistente: Kyrylo, Isaac y Luisa usan Claude Code. Alejandra usa Codex (ChatGPT Plus).

## Prompt de traspaso (al final de cada sesión)
- Las personas no usan git a mano. El asistente hace `git pull` al empezar y commit + `git push` tras cada paso.
- Cuando la persona dice «cierra la sesión», el asistente actualiza `LOG.md`, `LECCIONES.md` y `BACKLOG.md`, escribe el prompt de traspaso, hace push y le da el prompt.
- El asistente escribe `traspaso/AAAA-MM-DD_nombre.md` en español y se lo da a quien ha trabajado. Esa persona lo manda al chat del grupo. La siguiente persona lo pega en su asistente (Claude Code o Codex) y empieza a trabajar sin más.
- El prompt no depende de ninguna herramienta concreta. No cita herramientas propias de un asistente (por ejemplo, conectores de Figma).
- El prompt se basta solo. Incluye:
  1. Cómo conseguir el repositorio si no está: `git clone https://github.com/kkorolo/TrabajoIHM_Drones-Interfaz.git`, y si ya está, `git pull`.
  2. Qué leer: `CLAUDE.md`, `BACKLOG.md`, `LOG.md` (solo la última fecha) y los archivos de la tarea.
  3. Qué no hace falta leer: la teoría y las prácticas de `docs/`, porque `CLAUDE.md` ya las resume.
  4. Qué se ha hecho en la sesión y en qué estado queda.
  5. La siguiente tarea concreta y qué hay que preguntar a la persona antes de empezar.
  6. Recordatorio: avisar en el chat al empezar y al terminar, y apuntar el asistente usado en `LOG.md`.
  7. «Si tu asistente no puede leer el repositorio, pega también el contenido de `CLAUDE.md`.»

## Declaración de uso de IA
- Se puede usar IA, pero hay que declararlo en cada entrega: herramienta y partes.
- Cada persona apunta en su entrada de `LOG.md` qué asistente ha usado y para qué (por ejemplo: «Asistente: Claude Code. Mapa de pantallas y código QML de Vuelo»). La tabla de la declaración se saca de ahí.

## Git y GitHub
- Repositorio: https://github.com/kkorolo/TrabajoIHM_Drones-Interfaz (rama `main`).
- Tras cada paso terminado: commit con un mensaje corto y claro, y `git push`. Antes del commit se enseña `git status`.
- No se suben carpetas de build (`build*/`, `*.user`) ni secretos.
- Etiquetas en las entregas con código: `entrega4`, `entrega5`.

## Entregas (peso)
1. Especificación de requisitos, 15 % (entrevistas, ≥2 personas, Volere reducida, competencia). **Entregada.**
2. Escenarios y tareas, 15 % (≥4 escenarios, 1 anómalo, HTA + tabla de errores, casos de uso concretos). **Entregada.**
3. Diseño conceptual, 15 % (objetos de tarea, diagrama de contenidos según Stone et al. 2005, asignación de funciones, diseño de alarmas). **Entregada.**
4. Prototipos, 15 %. **Entregada.** Prototipo de baja fidelidad evaluado con ≥3 usuarios, prototipo navegable en QML sin lógica, cambios tras la evaluación. Fecha límite: viernes 2026-12-18. Coordinadora: Alejandra Franco. No hay plantilla ni rúbrica. Referencia: Tema7 y Tema8. Un solo archivo de Figma para todo el grupo.
5. Aplicación Qt Quick + C++ con el simulador, 30 %. **En curso.** (el simulador no se modifica, histórico de alarmas en fichero o SQLite, manual, demo con fallos, etiqueta git).
- Defensa individual, 10 %.
- Se puede usar IA, pero hay que declararlo (herramienta y partes del código).

## Entrega 3 (entregada, referencia)
- Tabla de objetos de tarea final (16 objetos, con objetos hijo: Misión → Ruta → Waypoint, Geovalla). Columna Origen: solo C1–C4 (casos de uso de E2) y D (dominio).
- Contenedores del piloto: C00, P00–P15. Del inspector: I00–I11. La banda de alarmas (P08) está en todas las pantallas del piloto. Los mandos (P07) siempre visibles en vuelo.
- Catálogo de alarmas ALM-01…ALM-08 y 4 asistentes de emergencia (3 pasos como máximo, nunca tapan los mandos).
- Cuestiones abiertas: no hay caso de uso de planificación de la misión en E2. El PDF final de E1 no tiene ID de requisitos (RF-01…). Las alarmas de altitud y desviación de la ruta se citan en «Cambios».

## Archivos
- Raíz: `CLAUDE.md`, `LOG.md`, `LECCIONES.md`, `BACKLOG.md`, `README.md`.
- `entrega4/`: documentos de E4. `plan_E4.md` (pasos 0–6 y su estado), `mapa_pantallas.md` (paso 1).
- `entrega5/`: `coordinacion.md` (tablero), `paleta.md` (colores), `especificacion_diseno.md` (marcos y órdenes de cada botón).
- `entrega5/app/`: aplicación (C++ y QML). Su `README.md` dice cómo compilar y probar.
- `entrega5/revision/`: fallos encontrados, capturas y guiones de prueba.
- `entrega5/plugin_figma/`: plugin que dibuja la página de E5. En `simulador/` se prueba sin abrir Figma.
- `.claude/agents/`: agentes `disenador`, `desarrollador`, `probador` y `coordinador`. Claude Code los carga solo. En Codex se pueden leer como instrucciones.
- `traspaso/`: prompts de traspaso entre sesiones.
- `docs/`: enunciado del proyecto, PDF de E1–E3, `practicas/sesi_n_1`…`sesi_n_9` (prácticas de Qt: PDF y código). `docs/teoria/` (Tema4–Tema8) y `docs/practicas/` no se suben a GitHub.
- `prototipo_qml/`: código del prototipo QML de E4 (entregado).
- Figma baja fidelidad: https://www.figma.com/design/6ByJg2DvFKEdYnrBuQ6hVm/Drones_Interfaz (marco `mainScreen` 1920x1080).

## Qt
- **Entrega 5: la lógica va en C++ y el QML solo es interfaz** (Kyrylo, 2026-12-23. El enunciado pide «la interfaz en Qt Quick (QML) y la lógica en C++»). El QML enseña datos con bindings y manda órdenes. No calcula ni decide.
- Equipo de Kyrylo: Qt 6.12.0 (macOS arm64), Qt Creator 20.0.2, Qt Design Studio. Faltan Qt Location y Qt Positioning (hacen falta para E5).
- Compilación como en las prácticas: qmake (`.pro` + `.qrc`).
- Versión de Qt del laboratorio: `[Por confirmar]`. No usar nada más nuevo que esa versión.
- Nivel de Qt de las prácticas: layouts, bindings, Q_PROPERTY, Q_INVOKABLE, señales, QAbstractListModel + ListView, componentes propios. StackView, Loader y Dialog se vieron en S7 pero sin código propio. El prototipo se escribe a ese nivel o un poco más, explicando lo nuevo.
