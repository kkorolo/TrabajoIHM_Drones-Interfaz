// Cambios de la Entrega 4 en Figma (2026-12-18). Se puede ejecutar varias veces: borra los marcos nuevos y los vuelve a crear.
// 1. Corrige los marcos que ya existían (evaluación simulada).
// 2. Crea los estados que faltaban en «Vuelo» y en «Revisar inspección».
// 3. Crea «Registro de eventos» (F08), «Histórico de vuelos» (F09) e «Histórico de revisiones» (F16).
// 4. Pone las transiciones.
// Asistente: Claude Code (Kyrylo).
const LOCAL = 'http://localhost:8765/';
const g = v => ({ type: 'SOLID', color: { r: v, g: v, b: v } });
const G1 = 0.933, G3 = 0.6, G4 = 0.227, G5 = 0.067;
const avisos = [], nuevos = [];
let pg, pri, sec, dis, cx = 0, cy = 0;

const N = c => { const f = pg.children.find(n => n.type === 'FRAME' && n.name.startsWith(c + ' ')); if (!f) throw new Error('No existe ' + c); return f; };
const textos = F => F.findAll(n => n.type === 'TEXT');
function poner(F, ini, s) { const t = textos(F).find(x => x.characters.startsWith(ini)); if (!t) throw new Error('Falta «' + ini + '» en ' + F.name); t.characters = s; return t; }
function dato(F, n, v, nom) { const tt = textos(F.findOne(x => x.name === 'Dato ' + n)); tt[tt.length - 1].characters = v; if (nom) tt[0].characters = nom; }
function tipo(i, comp, s) { const w = i.width, h = i.height; i.swapComponent(comp); i.resize(w, h); i.strokeWeight = 2; if (s) i.setProperties({ 'Texto#13:0': s }); }
const mando = (F, n) => { const m = F.children.find(x => x.type === 'INSTANCE' && x.name === 'Mando ' + n); if (!m) throw new Error('Sin mando ' + n + ' en ' + F.name); return m; };
function apagar(F, n, s) { const m = mando(F, n); tipo(m, dis, s || n); m.name = 'Mando ' + n; }
function txt(p, s, x, y, size, bold, col) { const t = figma.createText(); t.fontName = { family: 'Inter', style: bold ? 'Semi Bold' : 'Regular' }; t.fontSize = size; t.characters = s; t.fills = [g(col === undefined ? G5 : col)]; p.appendChild(t); t.x = x; t.y = y; return t; }
function caja(p, name, x, y, w, h, fill, borde, gr) { const r = figma.createFrame(); r.name = name; p.appendChild(r); r.resize(w, h); r.x = x; r.y = y; r.fills = [g(fill)]; if (borde !== undefined) { r.strokes = [g(borde)]; r.strokeWeight = gr || 1; r.strokeAlign = 'INSIDE'; } return r; }
function bot(c, p, x, y, w, h, s, size) { const i = c.createInstance(); p.appendChild(i); i.resize(w, h); i.x = x; i.y = y; i.setProperties({ 'Texto#13:0': s }); i.name = 'Botón ' + s; if (size) textos(i)[0].fontSize = size; return i; }
function clon(de, nombre) { const F = N(de).clone(); pg.appendChild(F); F.name = nombre; F.x = cx; F.y = cy; cx += 2120; nuevos.push(nombre.split(' ')[0]); return F; }
function centrarY(t, h) { t.y = h / 2 - t.height / 2; }

// ── Navegador de la barra (igual que en code.js) ──
function navegador(F, activa) {
  const nav = F.findOne(n => n.name === 'Barra de estado').findOne(n => n.name === 'Navegador');
  for (const tab of nav.children) {
    const t = tab.findOne(n => n.type === 'TEXT'), on = t.characters === activa;
    if (t.characters === 'Inicio') {
      tab.fills = [g(on ? G5 : 1)]; t.fills = [g(on ? 1 : G5)];
      const c = tab.findOne(n => n.name === 'Icono casa'); if (c) c.fills = [g(on ? 1 : G5)];
    } else { t.fontName = { family: 'Inter', style: on ? 'Semi Bold' : 'Regular' }; t.textDecoration = on ? 'UNDERLINE' : 'NONE'; }
  }
}
function sinCerrarSesion(F) { const b = F.findOne(n => n.name === 'Barra de estado'); const i = b.findAll(n => n.type === 'INSTANCE').find(n => textos(n).some(t => t.characters === 'Cerrar sesión') && n.name !== 'Barra de estado'); if (i) i.visible = false; }
const banda = (F, e) => F.children.find(n => n.name === 'Banda de alarmas').setProperties({ Estado: e });

// ── 1. Marcos que ya existían ──
function corregir() {
  for (const n of pg.findAll(() => true)) for (const k of ['fills', 'strokes']) {
    if (!(k in n) || !Array.isArray(n[k])) continue;
    const es = q => q.type === 'SOLID' && Math.abs(q.color.r - 0.333) < 0.01 && Math.abs(q.color.b - 0.333) < 0.01;
    if (n[k].some(es)) n[k] = n[k].map(q => es(q) ? Object.assign({}, q, { color: { r: G4, g: G4, b: G4 } }) : q);
  }
  textos(dis).forEach(t => { t.fills = [g(G4)]; });
  for (const c of ['F07b', 'F07b2', 'F07c', 'F07d', 'F07h', 'F07i']) dato(N(c), 'Velocidad', '0,0 m/s');
  for (const c of ['F07h', 'F07i']) dato(N(c), 'Modo', 'GUIADO · hover');
  for (const c of ['F07b', 'F07b2', 'F07c', 'F07d', 'F07e']) {
    apagar(N(c), 'Volver a casa', 'Volver a casa\n(no llega)');
    const t = textos(N(c).findOne(n => n.name === 'Orden y estado'))[0];
    if (t.characters.startsWith('Orden: ')) t.characters = t.characters.replace('Orden: ', 'Orden enviada: ');
  }
  const C = N('F07c');
  poner(C, 'RECOMENDADO', 'RECOMENDADO · a 0,6 km'); poner(C, 'No viable', 'No viable · a 1,4 km');
  for (const q of [[1, 'a 0,9 km'], [3, 'En la vertical del dron']]) { const o = opciones(C)[q[0]], tt = textos(o); tt[0].y = 10; if (tt.length < 2) txt(o, q[1], 16, 44, 18); }
  poner(N('F07e'), 'Última posición', 'Última posición válida: 39,48 N · 0,34 O · 10:45');
  for (const c of ['F11a', 'F11b', 'F11c']) { const t = textos(N(c)).find(x => x.characters === '21-12-2026'); if (t) t.characters = '17-12-2026'; }
  for (const c of ['F15c', 'F15d']) { const t = textos(N(c)).find(x => x.characters.includes('10:12')); if (t) t.characters = t.characters.replace('10:12', '12:10'); }
  // «Casa · no llega» se tiene que leer (R05). Opciones con el mismo borde. «Estado» sin tocar el borde de abajo.
  opciones(C).forEach((o, k) => { o.strokeWeight = 2; if (k === 2) textos(o).forEach(t => { t.fills = [g(G4)]; }); });
  for (const F of pg.children.filter(n => n.type === 'FRAME' && /^F07/.test(n.name))) { const t = textos(F.findOne(n => n.name === 'Orden y estado')); t[0].y = 10; t[1].y = 44; }
  // F02 sin enlace, GPS ni batería: con el dron en tierra no valen (Kyrylo, 2026-12-17)
  N('F02').findOne(n => n.name === 'Barra de estado').setProperties({ 'Enlace#13:12': ' ', 'GPS#13:13': ' ', 'Batería#13:14': ' ' });
  // «Generar informe» visible sin abrir un hallazgo
  for (const c of ['F14a', 'F14b']) { const p = N(c).findOne(n => n.name === 'Panel de detalle'); if (!textos(p).some(t => t.characters === 'Generar informe')) bot(pri, p, 388, 808, 360, 72, 'Generar informe'); }
}
// ── Revisión Gestalt de los marcos que ya existían (decidido con Kyrylo, wireframes_figma.md, apartado 10) ──
const absX = n => n.absoluteTransform[0][2];
async function gestalt() {
  const vuelos = pg.children.filter(n => n.type === 'FRAME' && /^F07/.test(n.name));
  // «+1 alarma» solo informa: texto sin recuadro, en el componente de la banda
  const comp = await N('F07b').children.find(n => n.name === 'Banda de alarmas').getMainComponentAsync();
  for (const v of (comp.parent.type === 'COMPONENT_SET' ? comp.parent.children : [comp])) {
    const t = textos(v).find(x => x.characters === '+1 alarma'); if (!t) continue;
    const recuadros = v.findAll(n => n !== t && 'strokes' in n && Math.round(n.width) === 200 && Math.round(n.height) === 48);
    recuadros.forEach(n => { n.strokes = []; n.fills = []; });
    const fin = textos(v).some(x => x.characters.startsWith('RECONOCIDA') && x.visible) ? 1644 : 1888;
    const q = t.parent;
    if (q !== v && 'layoutMode' in q && q.layoutMode === 'HORIZONTAL') { q.primaryAxisAlignItems = 'MAX'; q.paddingRight = Math.round(absX(q) - absX(v) + q.width - fin); }
    else { t.textAutoResize = 'WIDTH_AND_HEIGHT'; t.x += fin - t.width - (absX(t) - absX(v)); }
    const der = Math.round(absX(t) - absX(v) + t.width); if (Math.abs(der - fin) > 1) avisos.push('+1 alarma termina en ' + der + ' (' + q.type + ' ' + q.layoutMode + ')');
  }
  // «Dron parado en hover»: título del panel, como los otros pasos. En el aviso (F07h, F07i), etiqueta sin borde
  for (const c of ['F07b', 'F07b2']) {
    const p = N(c).findOne(n => n.name === 'Panel de alarma'), t = textos(p).find(x => x.characters === 'Dron parado en hover'), box = t.parent;
    if (box !== p) { p.appendChild(t); box.remove(); }
    else p.children.filter(n => n !== t && n.type === 'RECTANGLE' && Math.round(n.height) === 54).forEach(n => n.remove());
    t.fontSize = 30; t.x = 16; t.y = 44;
  }
  for (const c of ['F07h', 'F07i']) N(c).children.find(n => n.name === 'Aviso').strokes = [];
  // «Salir de hover» en gris mientras la alarma no está resuelta
  for (const c of ['F07b', 'F07b2', 'F07c', 'F07d']) apagar(N(c), 'Salir de hover');
  elegir(N('F07c'), 0);
  fases(N('F07e'), 0);
  // Telemetría hasta el borde derecho (x 1888), como el mapa y la barra PNR
  for (const F of vuelos) {
    const m = F.findOne(n => n.name === 'Dato Modo'), q = m.parent, hud = q.parent;
    const falta = Math.round(1888 - (absX(q) - absX(F) + q.width));
    if (falta > 0) { if (hud !== F && hud.width < q.x + q.width + falta) hud.resize(q.x + q.width + falta, hud.height); q.resize(q.width + falta, q.height); m.resize(m.width + falta, m.height); }
    const der = Math.round(absX(m) - absX(F) + m.width); if (der !== 1882) avisos.push('Telemetría en ' + F.name + ': ' + der);
  }
  // F10: «Abrir» en cada fila, como en F11a
  const I = N('F10'), tt = textos(I).find(t => t.characters === 'Inspecciones pendientes y en curso'); if (tt) tt.characters = 'Trabajo pendiente';
  for (const ini of ['Peñaltar', 'Línea MT', 'Inspección de ejemplo 3', 'Inspección de ejemplo 4']) {
    const fila = textos(I).find(t => t.characters.startsWith(ini)).parent; fila.strokes = [];
    if (!fila.children.some(n => n.type === 'INSTANCE')) bot(sec, fila, 1636, 8, 140, 48, 'Abrir', 18);
  }
  // F14: el filtro del mapa y la prioridad del hallazgo no se llaman igual
  for (const c of ['F14a', 'F14b', 'F14c']) { const t = N(c).children.find(n => n.type === 'TEXT' && n.characters === 'Prioridad del hallazgo:'); if (t) t.characters = 'Filtrar por prioridad:'; }
}
// Fases de la maniobra: pasos con línea. No parecen botones. Hecha: ✓. Actual: negra y en negrita
function fases(F, fase) {
  const p = F.findOne(n => n.name === 'Panel de alarma');
  for (const n of p.children.filter(n => n.name === 'Fases' || /^Estado (Regreso|Aterrizando|Aterrizado)$/.test(n.name))) n.remove();
  const c = caja(p, 'Fases', 16, 86, 440, 60, 1); c.fills = [];
  const l = figma.createRectangle(); c.appendChild(l); l.name = 'Línea'; l.resize(300, 2); l.x = 69; l.y = 15; l.fills = [g(G5)];
  ['Regreso', 'Aterrizando', 'Aterrizado'].forEach((s, i) => {
    const cx0 = 69 + i * 150, on = i === fase, b = caja(c, 'Fase ' + s, cx0 - 16, 0, 32, 32, on ? G5 : 1, G5, 2); b.cornerRadius = 16;
    const t = txt(b, i < fase ? '✓' : String(i + 1), 0, 0, 18, true, on ? 1 : G5); t.x = 16 - t.width / 2; centrarY(t, 32);
    const e = txt(c, s, 0, 36, 18, on); e.x = cx0 - e.width / 2;
  });
}
// «Cerrar sesión» no desaparece: si está oculta, se enseña en gris (Tema 6: deshabilitar, no ocultar)
function cerrarEnGris() {
  for (const F of pg.children.filter(n => n.type === 'FRAME' && /^F\d/.test(n.name))) {
    const b = F.findOne(n => n.name === 'Barra de estado'); if (!b) continue;
    const t = textos(b).find(x => x.characters === 'Cerrar sesión'); let visto = !!t;
    for (let n = t; n && n !== F; n = n.parent) if (!n.visible) visto = false;
    if (visto || F.children.some(n => n.name === 'Cerrar sesión no disponible')) continue;
    const i = bot(dis, F, 1748, 12, 140, 48, 'Cerrar sesión', 16); i.name = 'Cerrar sesión no disponible'; i.strokeWeight = 2;
  }
}
// ── Vídeo: componente interactivo. El botón cambia de cámara y el título lo dice ──
// Dos componentes, «Vídeo grande» y «Vídeo pequeño». Con uno solo, Figma recordaba también el tamaño y tapaba el mapa.
// El nombre de cada copia es su vista (vuelo, panel o maniobra): cada vista recuerda su cámara.
function video() {
  const TAM = { Grande: 'Vídeo grande', 'Pequeño': 'Vídeo pequeño' };
  const conjunto = t => pg.children.find(n => n.type === 'COMPONENT_SET' && n.name === TAM[t]);
  const marcos = pg.children.filter(n => n.type === 'FRAME' && /^F07/.test(n.name));
  const bloque = F => { const b = F.children.find(n => n.name.startsWith('Vídeo')); if (!b) throw new Error('Sin bloque Vídeo en ' + F.name); return b; };
  marcos.forEach(bloque);
  const titulo = F => textos(F).find(t => t.characters.startsWith('Vídeo · '));
  const boton = F => F.findAll(n => n.type === 'INSTANCE').find(n => textos(n).length === 1 && textos(n)[0].characters.startsWith('Cambiar a cámara'));
  const viejo = pg.children.find(n => n.type === 'COMPONENT_SET' && n.name === 'Vídeo');
  for (const q of [['Grande', 'F07a'], ['Pequeño', 'F07b']]) {
    if (conjunto(q[0])) continue;
    let piezas = [], x, y;
    if (viejo) {
      x = viejo.x; y = viejo.y + (q[0] === 'Grande' ? 0 : 700);
      piezas = viejo.children.filter(c => c.name.startsWith('Tamaño=' + q[0]));
      for (const c of piezas) { pg.appendChild(c); c.name = c.name.replace(/^.*, /, ''); }
    } else {
      const t = titulo(N(q[1])), p = bloque(N(q[1])), otros = pg.children.filter(n => n.type === 'COMPONENT' || n.type === 'COMPONENT_SET');
      x = Math.max(...otros.map(n => n.x + n.width)) + 200; y = Math.min(...otros.map(n => n.y));
      for (const cam of ['Grabación', 'Fija']) {
        const c = figma.createComponent(); pg.appendChild(c); c.name = 'Cámara=' + cam;
        c.resize(p.width, p.height); c.fills = p.fills; c.strokes = p.strokes; c.strokeWeight = p.strokeWeight; c.strokeAlign = p.strokeAlign;
        const k = t.clone(); c.appendChild(k); k.x = 16; k.y = 14; k.characters = cam === 'Fija' ? 'Vídeo · Cámara fija' : 'Vídeo · Cámara de grabación'; k.constraints = { horizontal: 'MIN', vertical: 'MIN' };
        const b = bot(sec, c, p.width - 376, p.height - 80, 360, 64, cam === 'Fija' ? 'Cambiar a cámara de grabación' : 'Cambiar a cámara fija');
        b.name = 'Botón cámara'; b.strokeWeight = 2; b.constraints = { horizontal: 'MAX', vertical: 'MAX' };
        piezas.push(c);
      }
    }
    piezas.forEach((c, i) => { c.x = x + i * 1100; c.y = y; });
    const s = figma.combineAsVariants(piezas, pg); s.name = TAM[q[0]];
  }
  // Al sacar las variantes de un conjunto, Figma les cambia el nombre. Se ponen otra vez.
  for (const t in TAM) for (const c of conjunto(t).children) c.name = 'Cámara=' + (c.name.includes('Fija') ? 'Fija' : 'Grabación');
  const v = (tam, cam) => conjunto(tam).children.find(c => c.name === 'Cámara=' + cam);
  for (const F of marcos) {
    const p = bloque(F), grande = p.width > 700, nombre = /^F07e/.test(F.name) ? 'Vídeo maniobra' : grande ? 'Vídeo vuelo' : 'Vídeo panel';
    if (p.type === 'INSTANCE') { p.name = nombre; continue; }
    const t = titulo(F), b = boton(F);
    const i = v(grande ? 'Grande' : 'Pequeño', t.characters.includes('fija') ? 'Fija' : 'Grabación').createInstance();
    p.parent.insertChild(p.parent.children.indexOf(p), i); i.name = nombre; i.resize(p.width, p.height); i.x = p.x; i.y = p.y;
    if (b && b.parent === F) b.remove(); p.remove();
  }
  return v;
}
async function transicionesVideo(v) {
  for (const tam of ['Grande', 'Pequeño']) for (const q of [['Grabación', 'Fija'], ['Fija', 'Grabación']])
    await accion(v(tam, q[0]).findOne(n => n.name === 'Botón cámara'), { type: 'NODE', destinationId: v(tam, q[1]).id, navigation: 'CHANGE_TO', transition: null, preserveScrollPosition: false }, 'Vídeo ' + tam + ' ' + q[0]);
}
const opciones = F => F.findAll(n => n.type === 'FRAME' && n.name.startsWith('Opción '));

// ── 2. Estados de «Vuelo» ──
// El destino elegido: borde grueso y ✓. El negro queda para la acción principal
function elegir(F, i) {
  for (const j of [0, 1, 3]) {
    const o = opciones(F)[j], on = i === j;
    o.children.filter(n => n.name === 'Marca elegido').forEach(n => n.remove());
    o.fills = [g(1)]; o.strokes = [g(G5)]; o.strokeAlign = 'INSIDE'; o.strokeWeight = on ? 5 : 2;
    textos(o).forEach((t, k) => { t.fills = [g(k ? G4 : G5)]; if (k === 1) t.fontName = { family: 'Inter', style: on ? 'Semi Bold' : 'Regular' }; });
    if (on) { const m = txt(o, '✓', 392, 0, 30, true); m.name = 'Marca elegido'; centrarY(m, 80); }
  }
}
function sinAlarma(F) {
  banda(F, 'Sin alarmas'); dato(F, 'Batería', '64 %', 'Batería (14 min)');
  const p = F.children.find(n => n.name.startsWith('Barra PNR')), q = N('F07h').children.find(n => n.name.startsWith('Barra PNR')).clone();
  F.insertChild(F.children.indexOf(p), q); q.x = p.x; q.y = p.y; p.remove();
  for (const n of ['Volver a casa', 'Aterrizar ya', 'Salir de hover']) { const m = F.children.find(x => x.name === 'Mando ' + n); if (!m) continue; tipo(m, sec, n); m.name = 'Mando ' + n; }
  F.findAll(n => n.name.startsWith('Etiqueta ') && !n.name.includes('geovalla')).forEach(n => n.remove());
}
const D = {
  P2: { c: [1246, 690], pos: '39,47 N · 0,35 O', bat: '22 %', ord: 'ir a P2 y aterrizar', en: 'en P2' },
  P1: { c: [678, 498], pos: '39,47 N · 0,33 O', bat: '15 %', ord: 'ir a P1 y aterrizar', en: 'en P1' },
  C: { c: [950, 690], pos: '39,46 N · 0,34 O', bat: '26 %', ord: 'volver a casa', en: 'en casa' },
  A: { c: null, pos: '39,48 N · 0,34 O', bat: '30 %', ord: 'aterrizar aquí', en: 'aquí' },
  S: { c: null, pos: '39,48 N · 0,34 O', bat: '64 %', ord: 'aterrizar aquí', en: 'aquí' }
};
const codM = (k, f) => 'F07e' + (f ? f + 1 : '') + (k === 'P2' ? '' : '-' + k);
function maniobra(k, fase) {
  const d = D[k], libre = k === 'C' || k === 'S', est = ['Regreso', 'Aterrizando', 'Aterrizado'];
  const F = clon('F07e', codM(k, fase) + ' · Vuelo · ' + est[fase] + ' ' + (fase === 0 ? 'a ' + (k === 'C' ? 'casa' : k) : k === 'S' ? 'aquí, sin alarma' : d.en));
  if (libre) sinAlarma(F);
  const h = libre ? '10:30' : '10:44', h2 = libre ? '10:31' : '10:45';
  const mapa = F.findOne(n => n.name === 'Mapa'), tr = mapa.findOne(n => n.name === 'Trayecto a P2'), dron = mapa.findOne(n => n.name === 'Dron'), lab = textos(mapa).find(t => t.characters === 'DRN-01');
  if (k !== 'P2') {
    const i = mapa.children.indexOf(tr); tr.remove();
    if (d.c) { const v = figma.createVector(); mapa.insertChild(i, v); v.name = 'Trayecto'; v.vectorPaths = [{ windingRule: 'NONE', data: 'M 0 0 L ' + (d.c[0] - 950 + 1000) + ' ' + (d.c[1] - 330) }]; v.vectorPaths = [{ windingRule: 'NONE', data: d.c[0] < 950 ? 'M 272 0 L 0 ' + (d.c[1] - 330) : 'M 0 0 L 0 ' + (d.c[1] - 330) }]; v.x = Math.min(950, d.c[0]); v.y = 306; v.strokes = [g(G5)]; v.strokeWeight = 2; v.dashPattern = [8, 6]; v.fills = []; }
  }
  if (fase && d.c) { dron.x = d.c[0] - 20; dron.y = d.c[1] - 63; lab.x = k === 'P2' ? d.c[0] + 26 : d.c[0] - 96; lab.y = d.c[1] - 69; }
  fases(F, fase);
  const e2 = fase === 0 ? 'volando a ' + (k === 'C' ? 'casa' : k) : est[fase].toLowerCase() + ' ' + d.en;
  const p = F.findOne(n => n.name === 'Panel de alarma');
  poner(p, 'Orden enviada', 'Orden enviada: ' + d.ord + ' · ' + h);
  poner(p, 'Estado confirmado', 'Estado confirmado: ' + e2);
  poner(p, 'Última posición', 'Última posición válida: ' + (fase ? d.pos : '39,48 N · 0,34 O') + ' · ' + h2);
  const oe = textos(F.findOne(n => n.name === 'Orden y estado')); oe[0].characters = 'Orden enviada: ' + d.ord + ' · ' + h; oe[1].characters = 'Estado: ' + e2;
  const ab = p.children.find(n => n.type === 'INSTANCE');
  if (libre) { ab.setProperties({ 'Texto#13:0': 'Abortar y quedar en hover' }); apagar(F, 'Volver a casa'); }
  if (fase) { dato(F, 'Posición GPS', d.pos); dato(F, 'Batería', d.bat, 'Batería'); }
  if (fase === 2) {
    dato(F, 'Altitud', '0 m'); dato(F, 'Velocidad', '0,0 m/s'); poner(p, 'Maniobra en curso', 'Maniobra terminada');
    tipo(ab, pri, 'Terminar e ir a Inicio'); ab.name = 'Botón Terminar';
    txt(p, 'Guardado en el registro de eventos (ejemplo)', 16, 376, 20); apagar(F, 'Hover'); apagar(F, 'Aterrizar ya');
  }
}
function vuelo() {
  cx = 0; cy = 6400;
  elegir(clon('F07c', 'F07c-P1 · Vuelo · Elegir destino: P1'), 1);
  elegir(clon('F07c', 'F07c-A · Vuelo · Elegir destino: aquí'), 3);
  let F = clon('F07d', 'F07d-P1 · Vuelo · Confirmar aterrizaje en P1');
  poner(F, 'Destino:', 'Destino: P1'); poner(F, 'Distancia:', 'Distancia: 0,9 km'); poner(F, 'Batería a la', 'Batería a la llegada: 15 %');
  F = clon('F07d', 'F07d-A · Vuelo · Confirmar aterrizaje aquí');
  poner(F, 'Destino:', 'Destino: aquí'); poner(F, 'Distancia:', 'Distancia: 0 km, en la vertical'); poner(F, 'Batería a la', 'Batería actual: 30 %');
  for (const c of ['F07d-S', 'F07d-H']) {
    F = clon('F07d', c + ' · Vuelo · Confirmar aterrizaje aquí, sin alarma' + (c === 'F07d-H' ? ', desde hover' : '')); sinAlarma(F);
    poner(F, 'Paso 3', 'Confirmación'); poner(F, 'Destino:', 'Destino: aquí'); poner(F, 'Distancia:', 'Distancia: 0 km, en la vertical'); poner(F, 'Batería a la', 'Batería actual: 64 %');
    const t = textos(F.findOne(n => n.name === 'Orden y estado'));
    if (c === 'F07d-S') { const m = mando(F, 'Salir de hover'); m.setProperties({ 'Texto#13:0': 'Hover' }); m.name = 'Mando Hover'; dato(F, 'Velocidad', '8,4 m/s'); dato(F, 'Modo', 'MANUAL'); t[0].characters = 'Orden enviada: —'; t[1].characters = 'Estado: vuelo manual'; }
    else t[0].characters = 'Orden enviada: hover · 10:30';
  }
  clon('F07h', 'F07h2 · Vuelo · Hover tras abortar');
  cx = 0; cy = 7680;
  for (const q of [['P2', [1, 2]], ['P1', [0, 1, 2]], ['A', [1, 2]], ['C', [0, 1, 2]], ['S', [1, 2]]]) for (const f of q[1]) maniobra(q[0], f);
}

// ── Revisar inspección: filtros Media y Baja, y hallazgo abierto con «Todas» ──
function revisar() {
  cx = 0; cy = 11520;
  const filtrar = (F, f, nums) => {
    for (const s of ['Todas (12)', 'Alta (4)', 'Media (5)', 'Baja (3)']) { const i = F.children.find(n => n.name === 'Filtro ' + s); tipo(i, s === f ? pri : sec, s); i.name = 'Filtro ' + s; }
    for (let n = 1; n <= 12; n++) { const m = F.findOne(x => x.name === 'Marcador ' + n), on = !nums || nums.includes(n); m.fills = [g(on ? G5 : 1)]; m.strokes = [g(G5)]; m.strokeWeight = 2; m.strokeAlign = 'INSIDE'; textos(m)[0].fills = [g(on ? 1 : G5)]; }
  };
  filtrar(clon('F14b', 'F14b-M · Filtro «Media (5)»'), 'Media (5)', [1, 5, 8, 9, 12]);
  filtrar(clon('F14b', 'F14b-B · Filtro «Baja (3)»'), 'Baja (3)', [3, 6, 11]);
  filtrar(clon('F14c', 'F14c-T · Hallazgo del bloque 4, sin filtro'), 'Todas (12)', null);
}

// ── 3. Páginas nuevas ──
function desplegable(F, et, v, x, y, w) { txt(F, et, x, y - 28, 18, false, G4); const c = caja(F, 'Campo ' + et, x, y, w, 56, 1, G5, 2); centrarY(txt(c, v, 16, 0, 20), 56); centrarY(txt(c, '▼', w - 36, 0, 18, false), 56); }
function tabla(F, y, cols, heads, filas, acc) {
  const h = caja(F, 'Cabecera', 32, y, 1856, 56, G1); heads.forEach((s, i) => centrarY(txt(h, s, cols[i], 0, 20, true), 56));
  if (acc) centrarY(txt(h, 'Acciones', 1856 - acc.w + 16, 0, 20, true), 56);
  filas.forEach((r, i) => {
    const row = caja(F, 'Fila ' + r[0] + ' ' + r[1], 32, y + 56 + i * 64, 1856, 64, 1, G3, 1); row.strokeTopWeight = 0; row.strokeLeftWeight = 0; row.strokeRightWeight = 0;
    // Severidad «Alta» con recuadro, como en la banda (similitud): se encuentra sin leer la fila
    r.forEach((s, j) => { if (s === 'Alta') { const e = caja(row, 'Etiqueta Alta', cols[j], 14, 72, 36, 1, G5, 2), t = txt(e, s, 0, 0, 20, true); t.x = 36 - t.width / 2; centrarY(t, 36); } else centrarY(txt(row, s, cols[j], 0, 20, j === 0), 64); });
    if (acc) bot(acc.comp, row, 1856 - acc.w, 8, acc.w, 48, acc.s, 18);
  });
}
const EV = [
  ['10:06', 'Prevuelo', '—', '39,46 N · 0,34 O', 'Javier', 'Comprobación prevuelo superada (ejemplo)'],
  ['10:08', 'Vuelo', '—', '39,46 N · 0,34 O', 'Javier', 'Despegue desde casa (ejemplo)'],
  ['10:21', 'Foto', '—', '39,47 N · 0,34 O', 'Javier', 'Foto guardada en el WP 3 (ejemplo)'],
  ['10:42', 'Alarma', 'Alta', '39,48 N · 0,34 O', 'Sistema', 'La batería no alcanza para volver. Hover automático'],
  ['10:43', 'Alarma', 'Alta', '39,48 N · 0,34 O', 'Javier', 'Alarma reconocida'],
  ['10:44', 'Orden', '—', '39,48 N · 0,34 O', 'Javier', 'Ir a P2 y aterrizar'],
  ['10:47', 'Vuelo', '—', '39,47 N · 0,35 O', 'Sistema', 'Dron aterrizado en P2']];
function pagina(base, nombre, titulo, activa) {
  const F = clon(base, nombre);
  for (const n of F.children.slice()) if (n.name !== 'Barra de estado' && n.name !== 'Banda de alarmas') n.remove();
  navegador(F, activa);
  const y = F.children.some(n => n.name === 'Banda de alarmas') ? 168 : 96;
  txt(F, titulo, 32, y, 32, true);
  return [F, y];
}
function registro(base, nombre, n) {
  const r = pagina(base, nombre, 'Registro de eventos', 'Registro de eventos'), F = r[0], y = r[1] + 104;
  [['Fecha', '17-12-2026'], ['Tipo', 'Todos'], ['Severidad', 'Todas'], ['Misión', 'Peñaltar']].forEach((q, i) => desplegable(F, q[0], q[1], 32 + i * 316, y, 300));
  bot(sec, F, 1592, y, 296, 56, 'Exportar');
  tabla(F, y + 80, [16, 140, 320, 480, 740, 920], ['Hora', 'Tipo', 'Severidad', 'Posición', 'Usuario', 'Acción'], EV.slice(0, n).reverse());
}
function vuelos(base, nombre, alarma) {
  const r = pagina(base, nombre, 'Histórico de vuelos', 'Histórico de vuelos'), F = r[0], y = r[1] + 104;
  desplegable(F, 'Dron', 'DRN-01', 32, y, 300);
  // Mismo orden que en F11a: nombre (negrita), estado y fecha
  tabla(F, y + 80, [16, 796, 1264], ['Ruta', 'Estado', 'Fecha'], [['Inspección de ejemplo 11', 'Completado', '11-12-2026'], ['Inspección de ejemplo 8', 'Completado', '08-12-2026'], ['Inspección de ejemplo 5', 'Completado', '05-12-2026'], ['Inspección de ejemplo 3', 'Interrumpido', '03-12-2026']], { comp: alarma ? dis : sec, w: 200, s: 'Reutilizar ruta' });
}
function revisiones(nombre, exportado) {
  const r = pagina('F11a', nombre, 'Histórico de revisiones', 'Histórico de revisiones'), F = r[0];
  ['Todas', 'Pendiente', 'Completada'].forEach((s, i) => { bot(i ? sec : pri, F, 32 + i * 216, 160, 200, 56, s).name = 'Filtro ' + s; });
  // Las mismas columnas y en el mismo sitio que en F11a
  tabla(F, 240, [16, 484, 796, 1000, 1264], ['Inspección', 'Estado', 'Fecha', 'Sector', 'Informe'], [
    ['Línea MT tramo 3', 'Completada', '18-12-2026', 'Tramo 3', exportado ? 'Linea_MT_tramo3.pdf' : 'Sin informe'],
    ['Inspección de ejemplo 11', 'Completada', '11-12-2026', 'Sector 11', 'Informe_11.pdf (ejemplo)'],
    ['Inspección de ejemplo 10', 'Pendiente', '10-12-2026', 'Sector 10', 'Sin informe'],
    ['Inspección de ejemplo 8', 'Completada', '08-12-2026', 'Sector 8', 'Informe_8.pdf (ejemplo)'],
    ['Inspección de ejemplo 5', 'Completada', '05-12-2026', 'Sector 5', 'Informe_5.pdf (ejemplo)']], { comp: sec, w: 140, s: 'Abrir' });
}
function paginas() {
  cx = 0; cy = 8960;
  poner(clon('F02', 'F02-T · Inicio del piloto · dron en tierra'), 'Peñaltar', 'Peñaltar · Interrumpida · dron en tierra');
  for (const q of [['F02-A0', 'Alta', 'alarma activa'], ['F02-A', 'Reconocida', 'alarma reconocida']]) {
    const F = clon('F02', q[0] + ' · Inicio del piloto · ' + q[2]); banda(F, q[1]); sinCerrarSesion(F);
    const b = F.findOne(n => n.name === 'Botón Elegir misión'); tipo(b, dis, 'Elegir misión');
  }
  cx = 0; cy = 10240;
  registro('F02', 'F08 · Registro de eventos · piloto', 3);
  registro('F02-A0', 'F08-A0 · Registro de eventos · alarma activa', 4);
  registro('F02-A', 'F08-A · Registro de eventos · alarma reconocida', 5);
  registro('F02', 'F08-T · Registro de eventos · dron en tierra', 7);
  registro('F11a', 'F08-I · Registro de eventos · inspectora', 7);
  vuelos('F02', 'F09 · Histórico de vuelos', false);
  vuelos('F02-A0', 'F09-A0 · Histórico de vuelos · alarma activa', true);
  vuelos('F02-A', 'F09-A · Histórico de vuelos · alarma reconocida', true);
  revisiones('F16 · Histórico de revisiones', false);
  revisiones('F16-E · Histórico de revisiones · informe exportado', true);
}

// ── 4. Transiciones ──
const ACC = {
  ir: d => ({ type: 'NODE', destinationId: N(d).id, navigation: 'NAVIGATE', transition: null, preserveScrollPosition: false }),
  sobre: d => ({ type: 'NODE', destinationId: N(d).id, navigation: 'OVERLAY', transition: null, preserveScrollPosition: false }),
  cambia: d => ({ type: 'NODE', destinationId: N(d).id, navigation: 'SWAP', transition: null, preserveScrollPosition: false }),
  atras: () => ({ type: 'BACK' }), cierra: () => ({ type: 'CLOSE' })
};
let nTrans = 0;
async function accion(n, a, donde) { if (!n) { avisos.push('Sin elemento: ' + donde); return; } try { await n.setReactionsAsync([{ trigger: { type: 'ON_CLICK' }, actions: [a] }]); nTrans++; } catch (e) { avisos.push(donde + ': ' + e.message); } }
function pulsable(F, s) { for (const t of textos(F)) if (t.characters === s) { let p = t.parent; while (p && p !== F && p.type !== 'INSTANCE') p = p.parent; if (p && p !== F && p.visible) return p; } return null; }
const clic = (c, s, a) => accion(pulsable(N(c), s), a, c + ' «' + s + '»');
// La API de Figma pide la espera en segundos, no en milisegundos
async function espera(c, seg, d) { await N(c).setReactionsAsync(d ? [{ trigger: { type: 'AFTER_TIMEOUT', timeout: seg }, actions: [ACC.ir(d)] }] : []); if (d) nTrans++; }
async function transiciones() {
  const CASA = 'Volver a casa', YA = 'Aterrizar ya', RE = 'Registro de eventos', HV = 'Histórico de vuelos', HR = 'Histórico de revisiones', i = ACC.ir;
  const enlaces = async (c, l) => { for (const q of l) await clic(c, q[0], q[1]); };
  // Piloto sin alarma
  const libres = ['F07a', 'F07a2', 'F07h', 'F07h2', 'F07i', 'F07d-S', 'F07d-H', 'F07e-C', 'F07e2-C', 'F07e3-C', 'F07e2-S', 'F07e3-S'];
  for (const c of libres) await enlaces(c, [['Inicio', i('F02')], [RE, i('F08')], [HV, i('F09')]]);
  for (const c of ['F02', 'F08', 'F09']) { const l = [['Vuelo', i('F07a2')], ['Cerrar sesión', i('F01')]]; if (c !== 'F02') l.push(['Inicio', i('F02')]); if (c !== 'F08') l.push([RE, i('F08')]); if (c !== 'F09') l.push([HV, i('F09')]); await enlaces(c, l); }
  for (const c of ['F02-T', 'F08-T']) { const l = [['Vuelo', i('F07a')], ['Cerrar sesión', i('F01')], [HV, i('F09')]]; l.push(c === 'F02-T' ? [RE, i('F08-T')] : ['Inicio', i('F02-T')]); await enlaces(c, l); }
  await clic('F02-T', 'Volver al vuelo', i('F07a')); await clic('F02-T', 'Elegir misión', i('F00'));
  // Piloto con alarma: las otras pantallas se abren encima del vuelo y «Vuelo» las cierra. Así se vuelve al mismo paso.
  const reco = ['F07b2', 'F07c', 'F07c-P1', 'F07c-A', 'F07d', 'F07d-P1', 'F07d-A', 'F07e', 'F07e2', 'F07e3', 'F07e-P1', 'F07e2-P1', 'F07e3-P1', 'F07e2-A', 'F07e3-A'];
  for (const c of ['F07b'].concat(reco)) { const s = c === 'F07b' ? '-A0' : '-A'; await enlaces(c, [['Inicio', ACC.sobre('F02' + s)], [RE, ACC.sobre('F08' + s)], [HV, ACC.sobre('F09' + s)]]); }
  for (const s of ['-A0', '-A']) for (const p of ['F02', 'F08', 'F09']) { const l = [['Vuelo', ACC.cierra()]]; if (p === 'F02') l.push(['Volver al vuelo', ACC.cierra()]); if (p !== 'F02') l.push(['Inicio', ACC.cambia('F02' + s)]); if (p !== 'F08') l.push([RE, ACC.cambia('F08' + s)]); if (p !== 'F09') l.push([HV, ACC.cambia('F09' + s)]); await enlaces(p + s, l); }
  // Mandos
  for (const c of ['F07a', 'F07a2']) await enlaces(c, [[CASA, i('F07e-C')], [YA, i('F07d-S')]]);
  for (const c of ['F07h', 'F07h2', 'F07i']) await enlaces(c, [[CASA, i('F07e-C')], [YA, i('F07d-H')], ['Salir de hover', i('F07a')]]);
  await espera('F07h2', 0, null); await espera('F07a2', 5, 'F07b');
  for (const c of ['F07b', 'F07b2', 'F07c', 'F07c-P1', 'F07c-A', 'F07d', 'F07d-P1', 'F07e', 'F07e2', 'F07e-P1', 'F07e2-P1']) await clic(c, YA, i('F07d-A'));
  // Asistente
  const suf = ['', '-P1', '-A'];
  for (const s of suf) {
    const F = N('F07c' + s), o = opciones(F);
    for (const q of [[0, ''], [1, '-P1'], [3, '-A']]) if (q[1] !== s) await accion(o[q[0]], i('F07c' + q[1]), F.name);
    await enlaces('F07c' + s, [['Volver', i('F07b2')], ['Confirmar destino', i('F07d' + s)]]);
    await enlaces('F07d' + s, [['Confirmar', i(s === '-A' ? 'F07e2-A' : 'F07e' + s)], ['Cancelar', i('F07c' + s)]]);
  }
  for (const c of ['F07d-S', 'F07d-H']) await enlaces(c, [['Confirmar', i('F07e2-S')], ['Cancelar', ACC.atras()], [CASA, i('F07e-C')]]);
  await clic('F07d-S', 'Hover', i('F07h')); await clic('F07d-H', 'Salir de hover', i('F07a'));
  // Maniobra
  for (const k of ['P2', 'P1', 'A', 'C', 'S']) {
    const abortar = { P2: 'F07c', P1: 'F07c-P1', A: 'F07c-A', C: 'F07h2', S: 'F07h2' }[k], libre = k === 'C' || k === 'S';
    for (const f of k === 'A' || k === 'S' ? [1, 2] : [0, 1, 2]) {
      const c = codM(k, f);
      if (f === 2) { await espera(c, 0, null); await clic(c, 'Terminar e ir a Inicio', i('F02-T')); continue; }
      await espera(c, 2.5, codM(k, f + 1));
      await enlaces(c, [[libre ? 'Abortar y quedar en hover' : 'Abortar y elegir otro destino', i(abortar)], ['Hover', i(abortar)]]);
      if (k === 'C') await clic(c, YA, i('F07d-H'));
    }
  }
  // Inspectora
  for (const F of pg.children.filter(n => n.type === 'FRAME' && /^(F10|F11|F14|F15|F16|F08-I)/.test(n.name))) {
    const c = F.name.split(' ')[0], l = [];
    if (c !== 'F10') l.push(['Inicio', i('F10')]);
    if (c !== 'F11a') l.push(['Inspecciones', i('F11a')]);
    if (!/^F16/.test(c)) l.push([HR, i('F16')]);
    if (c !== 'F08-I') l.push([RE, i('F08-I')]);
    if (/^(F16|F08-I)/.test(c)) l.push(['Cerrar sesión', i('F01')]);
    await enlaces(c, l);
  }
  for (const c of ['F14a', 'F14b', 'F14b-M', 'F14b-B', 'F14c', 'F14c-T']) {
    const l = [['Todas (12)', 'F14a'], ['Alta (4)', 'F14b'], ['Media (5)', 'F14b-M'], ['Baja (3)', 'F14b-B'], ['Generar informe', 'F15a']].filter(q => q[1] !== c);
    await enlaces(c, l.map(q => [q[0], i(q[1])]));
    if (c === 'F14a') await accion(N(c).findOne(n => n.name === 'Marcador 4'), i('F14c-T'), c + ' marcador 4');
  }
  for (const c of ['F14b-M', 'F14b-B', 'F14c-T']) await N(c).findOne(n => n.name === 'Marcador 4').setReactionsAsync([]);
  await clic('F15d', 'Ir al histórico', i('F16-E'));
  const filaDe = (c, ini) => { const t = textos(N(c)).find(x => x.characters.startsWith(ini)); return t && t.parent; };
  for (const ini of ['Peñaltar', 'Línea MT tramo 3', 'Inspección de ejemplo 3', 'Inspección de ejemplo 4']) { const r = filaDe('F10', ini); await r.setReactionsAsync([]); await accion(r.children.find(n => n.type === 'INSTANCE'), i(ini.startsWith('Línea') ? 'F14a' : 'F00'), 'F10 Abrir ' + ini); }
  for (const c of ['F16', 'F16-E']) for (const r of N(c).children.filter(n => n.name.startsWith('Fila '))) await accion(r.children.find(n => n.type === 'INSTANCE'), i(r.name.includes('Línea MT') ? 'F14a' : 'F00'), c + ' Abrir');
  for (const r of N('F09').children.filter(n => n.name.startsWith('Fila '))) await accion(r.children.find(n => n.type === 'INSTANCE'), i('F00'), 'F09 Reutilizar');
}

// ── Envío de capturas al ordenador para comparar con el QML ──
async function enviar(nombre, cuerpo) { try { await fetch(LOCAL + nombre, { method: 'POST', body: cuerpo }); } catch (e) { avisos.push('Envío: ' + e.message); } }
(async () => {
  let fin = 'Hecho';
  try {
    pg = figma.root.children[0]; await figma.setCurrentPageAsync(pg);
    for (const s of ['Regular', 'Medium', 'Semi Bold', 'Bold']) await figma.loadFontAsync({ family: 'Inter', style: s });
    pri = await figma.getNodeByIdAsync('13:2'); sec = await figma.getNodeByIdAsync('13:4'); dis = await figma.getNodeByIdAsync('13:6');
    await figma.saveVersionHistoryAsync('Antes de los cambios del 2026-12-18');
    const NUEVO = /^(F07c-|F07d-|F07h2|F07e2|F07e3|F07e-|F14b-|F14c-|F02-|F08|F09|F16)/;
    for (const f of pg.children.filter(n => n.type === 'FRAME' && NUEVO.test(n.name))) f.remove();
    corregir(); await gestalt(); const v = video(); await transicionesVideo(v); vuelo(); revisar(); paginas(); cerrarEnGris(); await transiciones();
    figma.commitUndo();
  } catch (e) { fin = 'ERROR: ' + e.message + ' ' + (e.stack || ''); }
  const marcos = pg.children.filter(n => n.type === 'FRAME' && /^F\d/.test(n.name));
  await enviar('informe.json', JSON.stringify({ fin, nuevos, nTrans, avisos, marcos: marcos.map(m => m.name) }));
  // Textos de cada marco con su tamaño y su sitio, para comparar con el QML
  const visible = n => { for (let p = n; p && p.type !== 'PAGE'; p = p.parent) if (!p.visible) return false; return true; };
  const lista = {};
  for (const m of marcos) lista[m.name.split(' ')[0]] = textos(m).filter(t => visible(t) && t.characters.trim()).map(t => [t.characters, t.fontSize, Math.round(t.absoluteTransform[0][2] - m.absoluteTransform[0][2]), Math.round(t.absoluteTransform[1][2] - m.absoluteTransform[1][2]), Math.round(t.width), Math.round(t.height)]);
  await enviar('textos.json', JSON.stringify(lista));
  for (const m of marcos) { try { await enviar(m.name.split(' ')[0] + '.png', await m.exportAsync({ format: 'PNG' })); } catch (e) { avisos.push(m.name + ': ' + e.message); } }
  await enviar('fin.txt', avisos.join('\n') || 'ok');
  figma.closePlugin(fin.slice(0, 90) + ' · avisos: ' + avisos.length);
})();
