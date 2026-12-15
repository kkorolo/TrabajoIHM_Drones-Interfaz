# Plugin local de Figma · wireframes E4

Dibuja en la página «Wireframes» los marcos F11a–F11d, F14a–F14c y F15a–F15d (según `entrega4/wireframes_figma.md`) y crea las transiciones del prototipo y los puntos de inicio de los flujos CU1–CU4. No usa el MCP de Figma, así que no gasta su límite.

## Cómo usarlo
1. Abrir el archivo de Figma «Drones_Interfaz» en la **aplicación de escritorio** de Figma (en el navegador no se puede importar un plugin local).
2. Menú Plugins → Development → Import plugin from manifest… y elegir `entrega4/plugin_figma/manifest.json`. Solo la primera vez.
3. Ejecutarlo: Plugins → Development → «Wireframes E4 · F11, F14, F15 y transiciones». Para repetirlo: Cmd + Option + P.

Cada vez que se ejecuta borra los marcos que dibujó antes y los vuelve a dibujar. Los marcos hechos a mano con otros nombres no se tocan.

Al final deja en la página el texto «Informe del plugin» (debajo de los marcos) con los avisos: botones que no ha encontrado o transiciones que no ha podido crear.

## Nota sobre el flujo CU1
Figma no permite una espera que solo valga en un flujo. Por eso el plugin crea una copia de F07a, el marco «F07a2 · Vuelo · antes de la alarma (solo CU1)». Desde F02 «Volver al vuelo» lleva a F07a2, y a los 5 s salta a la alarma F07b. El flujo CU2 empieza en F07a, que no tiene espera.
