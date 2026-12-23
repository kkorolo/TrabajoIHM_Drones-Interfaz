# Simulador del plugin

Ejecuta `e5_final.js` con Node, sin abrir Figma, y dibuja los marcos para compararlos con el programa.

- `node dibujar.js`: ejecuta el plugin y enseña su informe.
- `node dibujar.js F07a F14c-T`: además dibuja esos marcos en `salida/marcos.png`. Usa Google Chrome y la letra de `entrega5/app/letra/`.
- La página de partida (`fixture.js`) está hecha a partir de los documentos de E4. **No es una copia exacta de Figma.** Por ejemplo, el orden de la telemetría sale distinto. Si algo no cuadra, manda la página real de Figma.
- No reproduce los límites de memoria de Figma.
