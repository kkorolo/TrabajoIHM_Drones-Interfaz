# Plugin local de Figma · wireframes E4

**Desde el 2026-12-18 el plugin ejecuta `cambios_2026-12-18.js`** (línea `main` de `manifest.json`). Corrige los marcos que había, crea las pantallas nuevas (F08, F09, F16) y los estados que faltaban, y pone sus transiciones. Antes guarda una versión del archivo en el historial de Figma. Se puede repetir. Borra y vuelve a crear solo los marcos que crea él.

No hay que volver a ejecutar `code.js`: dibuja otra vez F11, F14 y F15 como estaban el 2026-12-16 y quita los cambios. Lo que sigue describe `code.js`.

El script también envía capturas y textos a `localhost:8765` para compararlos con el QML. Si no hay nadie escuchando, no pasa nada: solo cuenta avisos.

Dibuja en la página «Wireframes» los marcos F11a–F11d, F14a–F14c y F15a–F15d (según `entrega4/wireframes_figma.md`) y crea las transiciones del prototipo y los puntos de inicio de los flujos CU1–CU4. No usa el MCP de Figma, así que no gasta su límite.

## Cómo usarlo
1. Abrir el archivo de Figma «Drones_Interfaz» en la **aplicación de escritorio** de Figma (en el navegador no se puede importar un plugin local).
2. Menú Plugins → Development → Import plugin from manifest… y elegir `entrega4/plugin_figma/manifest.json`. Solo la primera vez.
3. Ejecutarlo: Plugins → Development → «Wireframes E4 · F11, F14, F15 y transiciones». Para repetirlo: Cmd + Option + P (con Figma delante). Al terminar se cierra solo y muestra «Hecho: …».

Cada vez que se ejecuta borra los marcos que dibujó antes y los vuelve a dibujar. Los marcos hechos a mano con otros nombres no se tocan.

Al final deja en la página el texto «Informe del plugin» (debajo de los marcos) con los avisos: botones que no ha encontrado o transiciones que no ha podido crear.

## Nota sobre el flujo CU1
Figma no permite una espera que solo valga en un flujo. Por eso el plugin crea una copia de F07a, el marco «F07a2 · Vuelo · antes de la alarma (solo CU1)». Desde F02 «Volver al vuelo» lleva a F07a2, y a los 5 s salta a la alarma F07b. El flujo CU2 empieza en F07a, que no tiene espera.

## Qué más hace en cada ejecución
- Ajusta marcos que ya existían:
  - componente «Barra de estado»: «Inicio» y «Cerrar sesión» a 16 px;
  - F07c: la opción P2 elegida con fondo oscuro;
  - F07b–F07e: batería 30 % y barra PNR con la marca en el 41 %.
- Revisión de Kyrylo como usuario (2026-12-15):
  - «Vuelo»: telemetría en tres grupos (vuelo, dron, misión), vídeo de 898 × 568 (524 × 568 con el panel de alarma) y el margen de la barra PNR escrito entre la marca PNR y el final de la batería;
  - componente «Barra de estado»: «Inicio» a la izquierda, con auto layout. La barra del inspector sin datos de vuelo. F02 sin la caja del modo;
  - F01 y F01-I: selector «Piloto» / «Inspector»;
  - F02: sin «En vuelo · modo manual», descripción de la misión, «Elegir misión» en la tarjeta de la misión y recuadro «Consultar»;
  - F10: filas sin negrita. F11: columna «Sector» en x 1000. F11d: periodo de acceso en «Fecha», sin aviso arriba.
  Estos ajustes comprueban si ya están hechos, así que se pueden repetir sin duplicar nada.
- F07h pasa a F07i tras 5 s, porque la foto se hace con la emisora y no hay botón «Foto».
- Un marco solo puede iniciar un flujo. Por eso CU3 y CU4 son un solo flujo, «CU3 y CU4 · Inspectora», que empieza en F01-I.
- Al final escribe en el informe una «Verificación de las transiciones» con tres partes:
  - las transiciones de la tabla de `wireframes_figma.md` (apartado 5) que faltan en Figma (FALTA) o que van a otro marco (DISTINTO);
  - si cada flujo llega desde su inicio a todos sus marcos;
  - los puntos de inicio.
