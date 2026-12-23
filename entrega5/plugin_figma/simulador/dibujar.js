// Ejecuta el plugin sin abrir Figma y dibuja los marcos que se piden. Uso: node dibujar.js F07a F14c-T
const X = require('./motor.js'), dibuja = require('./render.js');
(async () => {
  await X.crear(); const L = await X.hasta(), fin = L.pop(); console.log(fin.msj); if (!process.argv[2]) console.log(fin.out);
  const p = X.nueva(), F = process.argv.slice(2).map(c => p.children.find(n => n.name.startsWith(c + ' '))).filter(Boolean);
  if (F.length) console.log(dibuja(F, __dirname + '/salida', 2, 0.5)('marcos'));
})();
