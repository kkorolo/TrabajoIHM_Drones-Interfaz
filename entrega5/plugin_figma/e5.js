// Entrega 5 · Diseño de alta fidelidad en la página «E5 · Alta fidelidad».
// Duplica la página «Wireframes» (entregada en E4, no se toca) y trabaja solo sobre la copia. Va por partes: se ejecuta «Continuar» hasta que pone «Hecho». Si Figma se cierra, sigue desde la última fase terminada.
// Este archivo no se abre en Figma. python3 generar.py le pone delante las fotos y escribe e5_final.js, que es el del manifest.
// 1. Página nueva, componentes propios y transiciones que apuntan a la página nueva.
// 2. Color con variables (entrega5/paleta.md), icono de salida, ilustraciones y desplegables.
// 3. Pantallas y estados que faltaban. 4. Transiciones. 5. Comprobación e informe.
// Las ayudas de dibujo (txt, caja, bot, tipo, dato, clon, tabla, elegir…) vienen del plugin de la entrega 4.
// Asistente: Claude Code (Kyrylo).
const VERSION = '3.1 (2026-12-23)';
const ORIGEN = 'Wireframes', DESTINO = 'E5 · Alta fidelidad', ANTERIOR = 'E5 · anterior';
const PAL = {
  'Fondo de pantalla': '#CBD7E3', 'Fondo': '#FFFFFF', 'Panel': '#EAF1F8', 'Relleno': '#C9D6E2', 'Borde': '#7C8FA1', 'Texto secundario': '#33475B', 'Texto': '#0E1B2A',
  'Acento': '#0B4A82', 'Barra': '#0A2A4A',
  'Alarma/Alta': '#B00020', 'Alarma/Media': '#FF8C00', 'Alarma/Baja': '#FFD400', 'Alarma/Texto oscuro': '#111111',
  'Mapa/Terreno': '#EAF0E4', 'Mapa/Campo': '#E0E9D8', 'Mapa/Arboleda': '#D2E0CB', 'Mapa/Agua': '#D3E4F0', 'Mapa/Camino': '#FAFBF8',
  'Dibujo/Cielo': '#DCE8F2', 'Dibujo/Suelo': '#D3DFCB', 'Dibujo/Loma': '#BFCFB8', 'Dibujo/Hormigón': '#D9DEE3', 'Dibujo/Hormigón claro': '#E6EAED', 'Dibujo/Humedad': '#5B7486', 'Dibujo/Aislador': '#6F8DA6'
};
const AL = { Alta: ['Alarma/Alta', 'Fondo'], Media: ['Alarma/Media', 'Alarma/Texto oscuro'], Baja: ['Alarma/Baja', 'Alarma/Texto oscuro'] };
const VAR = {}, avisos = [], errores = [], nuevos = [];
let wire, pg, pri, sec, dis, salir, noSalir, terreno, centrarMapa, verAlarmas, botSim, cx = 0, cy = 0;

// ───────── Ayudas ─────────
const rgb = h => ({ r: parseInt(h.slice(1, 3), 16) / 255, g: parseInt(h.slice(3, 5), 16) / 255, b: parseInt(h.slice(5, 7), 16) / 255 });
const PINT = {}; // cada color se prepara una sola vez
function pinta(c, op) {
  if (!PAL[c]) throw new Error('Color sin definir: ' + c);
  let q = PINT[c]; if (!q) { const p = { type: 'SOLID', color: rgb(PAL[c]) }; q = PINT[c] = VAR[c] ? figma.variables.setBoundVariableForPaint(p, 'color', VAR[c]) : p; }
  return op === undefined ? q : Object.assign({}, q, { opacity: op }); // al enlazar la variable, Figma pierde la opacidad: se pone después
}
const motivo = e => (e && e.message) || String(e);
// Figma rechaza una transición de un marco a sí mismo (visto el 2026-12-23). Ese botón ya está en su pantalla: se deja sin transición
let nRx = 0;
const PROPIOS = new Set(), marcoDe = n => { while (n && n.parent && n.parent.type !== 'PAGE') n = n.parent; return n; };
async function reaccion(n, l) { const F = marcoDe(n), q = l.filter(x => !(x.actions || []).some(a => a && a.type === 'NODE' && a.navigation !== 'CHANGE_TO' && a.destinationId === F.id)); if (q.length < l.length) PROPIOS.add(n.id); else PROPIOS.delete(n.id); await n.setReactionsAsync(q); if (++nRx % 25 === 0) await respiro(cod(F)); }
const paginaDe = n => { while (n && n.type !== 'PAGE') n = n.parent; return n; };
// Segunda salvaguarda: no se escribe en un nodo que no esté en la página nueva
function mio(n) { if (paginaDe(n) !== pg) throw new Error('Nodo fuera de la página nueva: ' + n.name); return n; }
const marcos = () => pg.children.filter(n => n.type === 'FRAME' && /^F\d/.test(n.name));
const cod = F => F.name.split(' ')[0];
const VISTOS = {}; // código → marco. Sin esto se recorre la página entera miles de veces
const busca = c => { let f = VISTOS[c]; if (f && !f.removed && f.name.startsWith(c + ' ')) return f; f = pg.children.find(n => n.type === 'FRAME' && n.name.startsWith(c + ' ')); if (f) VISTOS[c] = f; return f; };
// Si falta un marco, se avisa, se pone uno vacío en su sitio y se sigue
const N = c => { let f = busca(c); if (!f) { errores.push('Falta el marco ' + c + '. Se pone uno vacío'); f = figma.createFrame(); pg.appendChild(f); f.name = c + ' · FALTA'; f.resize(1920, 1080); f.x = -6000; f.y = 0; f.setPluginData('e5', '1'); f.setPluginData('fase', String(nFase)); } return f; };
const deTipo = (F, t) => F.findAllWithCriteria({ types: [t] }), textos = F => deTipo(F, 'TEXT');
// Las capas ocultas de las instancias se saltan al leer. Quien las necesita, las pide con esto
function conOcultas(f) { const a = figma.skipInvisibleInstanceChildren; figma.skipInvisibleInstanceChildren = false; try { return f(); } finally { figma.skipInvisibleInstanceChildren = a; } }
const barra = F => F.findOne(n => n.name === 'Barra de estado');
const hijo = (F, nom) => F.children.find(n => n.name === nom);
function P(i, o) { // propiedades por su nombre, sin el sufijo interno (#13:0), que cambia al duplicar un componente
  const cp = i.componentProperties, r = {};
  for (const k in o) { const c = Object.keys(cp).find(q => q === k || q.startsWith(k + '#')); if (c) r[c] = o[k]; else avisos.push('Sin propiedad «' + k + '» en ' + i.name); }
  i.setProperties(r);
}
function poner(F, ini, s) { const t = textos(F).find(x => x.characters.startsWith(ini)); if (!t) { avisos.push('Falta «' + ini + '» en ' + F.name); return null; } t.characters = s; return t; }
function dato(F, n, v, nom) { const d = F.findOne(x => x.name === 'Dato ' + n); if (!d) { avisos.push('Sin dato ' + n + ' en ' + F.name); return; } const tt = textos(d); if (v !== null) tt[1].characters = v; if (nom) tt[0].characters = nom; }
function txt(p, s, x, y, size, bold, col, w) {
  const t = figma.createText(); t.fontName = { family: 'Inter', style: bold ? 'Semi Bold' : 'Regular' }; t.fontSize = size; t.characters = s; t.fills = [pinta(col || 'Texto')];
  p.appendChild(t); t.x = x; t.y = y; if (w) { t.resize(w, t.height); t.textAutoResize = 'HEIGHT'; } return t;
}
function caja(p, name, x, y, w, h, fill, borde, gr) {
  const r = figma.createFrame(); r.name = name; p.appendChild(r); r.resize(w, h); r.x = x; r.y = y; r.fills = fill ? [pinta(fill)] : [];
  if (borde) { r.strokes = [pinta(borde)]; r.strokeWeight = gr || 1; r.strokeAlign = 'INSIDE'; } return r;
}
function bot(c, p, x, y, w, h, s, size) { const i = c.createInstance(); p.appendChild(i); i.resize(w, h); i.x = x; i.y = y; P(i, { Texto: s }); i.name = 'Botón ' + s; if (size) textos(i)[0].fontSize = size; return i; }
function trazo(p, name, data, col, gr, relleno) {
  const v = figma.createVector(); p.appendChild(v); v.name = name; v.x = 0; v.y = 0; v.vectorPaths = [{ windingRule: relleno ? 'NONZERO' : 'NONE', data: data }];
  v.fills = relleno ? [pinta(relleno)] : []; v.strokes = col ? [pinta(col)] : []; if (col) { v.strokeWeight = gr; v.strokeCap = 'ROUND'; v.strokeJoin = 'ROUND'; } return v;
}
// Mueve y escala un trazado: orden y números separados por espacios
function escala(d, k, dx, dy) { let i = 0; return d.split(' ').map(q => { if (/^[MLCQZ]$/.test(q)) { i = 0; return q; } const r = Math.round((Number(q) * k + (i % 2 ? dy : dx)) * 10) / 10; i++; return String(r); }).join(' '); }
function centrarY(t, h) { t.y = h / 2 - t.height / 2; }
function centrar(t, w) { t.x = w / 2 - t.width / 2; }
function borrar(n) { if (n) mio(n).remove(); }
const TIPOS = { pri: ['Acento', null, 'Fondo'], sec: ['Fondo', 'Acento', 'Acento'], dis: ['Panel', 'Borde', 'Texto secundario'] };
const esTipo = c => c === pri ? 'pri' : c === dis ? 'dis' : 'sec';
function tipo(i, comp, s) { // cambia el tipo de un botón sin perder tamaño ni texto
  mio(i); const w = i.width, h = i.height, z = textos(i)[0].fontSize, T = TIPOS[esTipo(comp)], nom = i.name, tx = s || textos(i)[0].characters;
  i.swapComponent(comp); i.resize(w, h); P(i, { Texto: tx }); i.name = nom; const t = textos(i)[0]; t.fontSize = z;
  i.fills = [pinta(T[0])]; i.strokes = T[1] ? [pinta(T[1])] : []; if (T[1]) i.strokeWeight = 2; t.fills = [pinta(T[2])]; return i;
}
function mando(F, ini, comp, s, nuevo) { const m = F.children.find(x => x.type === 'INSTANCE' && x.name.startsWith('Mando ' + ini)); if (!m) { avisos.push('Sin mando ' + ini + ' en ' + F.name); return; } tipo(m, comp, s); m.name = 'Mando ' + (nuevo || ini); }
async function clon(de, nombre) {
  await respiro(nombre.split(' ')[0]); const F = N(de).clone(); pg.appendChild(F); F.name = nombre; F.x = cx; F.y = cy; cx += 2120; F.setPluginData('e5', '1'); F.setPluginData('fase', String(nFase)); nuevos.push(cod(F)); VISTOS[cod(F)] = F; return F;
}
function orden(F, a, b) { const t = textos(F.findOne(n => n.name === 'Orden y estado')); t[0].characters = a; t[1].characters = b; }

// ───────── Pausas y avance ─────────
// Sin pausas, Figma no puede pintar, guardar ni soltar memoria. setTimeout devuelve el control de verdad. Un await sobre algo ya resuelto, no
const LIMITE = 150, T0 = Date.now(); // ms seguidos de trabajo como máximo entre pausas
let nFase = 0, faseAhora = 'inicio', punto = '', tPausa = Date.now(), tAviso = 0, cartel = null, cabecera = 'E5';
const seg = () => Math.round((Date.now() - T0) / 1000);
function quitaCartel() { try { if (cartel) cartel.cancel(); } catch (e) { /* ya no estaba */ } cartel = null; }
function anuncia() {
  quitaCartel(); tAviso = Date.now(); cartel = figma.notify(cabecera + ' · ' + faseAhora + (punto ? ' · ' + punto : '') + ' · ' + seg() + ' s', { timeout: Infinity });
  if (pg && !pg.removed) pg.setPluginData('ultima', JSON.stringify({ n: nFase, fase: faseAhora, punto: punto, seg: seg(), cerrada: false }));
}
async function pausa(ms) { await new Promise(f => setTimeout(f, ms)); tPausa = Date.now(); }
async function respiro(p) { if (p) punto = p; if (Date.now() - tPausa <= LIMITE) return; if (Date.now() - tAviso > 5000) anuncia(); await pausa(25); }
function lejos() { try { figma.viewport.zoom = 1; figma.viewport.center = { x: -90000, y: -90000 }; } catch (e) { /* solo es para que Figma no pinte mientras tanto */ } }

// ───────── 1. Página nueva ─────────
// Huella de una página: si cambia algo de «Wireframes», cambia la huella
function huella(p) { return conOcultas(() => calculaHuella(p)); }
function calculaHuella(p) {
  let h = 5381, n = 0; const s = q => { for (let i = 0; i < q.length; i++) h = ((h * 33) ^ q.charCodeAt(i)) >>> 0; };
  const col = l => Array.isArray(l) ? l.map(q => q.type + (q.color ? [q.color.r, q.color.g, q.color.b].map(v => v.toFixed(3)).join() : '') + (q.boundVariables ? 'v' : '')).join('|') : 'mixto';
  for (const x of p.findAll(() => true)) {
    n++; s([x.id, x.type, x.name, x.visible, Math.round(x.x), Math.round(x.y), Math.round(x.width), Math.round(x.height), 'fills' in x ? col(x.fills) : '', 'strokes' in x ? col(x.strokes) : '', x.type === 'TEXT' ? x.characters : '',
      'reactions' in x ? x.reactions.map(r => (r.actions || []).map(a => a ? a.type + (a.destinationId || '') : '').join()).join() : ''].join('~'));
  }
  return n + ' nodos · ' + h.toString(16);
}
async function pagina() {
  wire = figma.root.children.find(p => p.name === ORIGEN); if (!wire) throw new Error('No encuentro la página «' + ORIGEN + '»');
  await wire.loadAsync();
  const h0 = huella(wire); await pausa(50); let creada = false; pg = figma.root.children.find(p => p.name === DESTINO);
  if (pg) { // siempre se parte de una copia limpia: la recolocación final cambia las medidas
    await pg.loadAsync(); await figma.setCurrentPageAsync(wire);
    if (pg.getPluginData('v3') === '1') { pg.remove(); await pausa(500); } // la hizo este plugin, a medias o entera. Antes se ha guardado en el historial
    else { if (figma.root.children.some(p => p.name === ANTERIOR)) { pg = null; throw new Error('Ya hay una página «' + ANTERIOR + '». Cámbiele el nombre o quítela y repita'); } pg.name = ANTERIOR; avisosPagina = 'La página que había ahora se llama «' + ANTERIOR + '». '; }
    pg = null;
  }
  if (!pg) { pg = wire.clone(); pg.name = DESTINO; pg.setPluginData('v3', '1'); creada = true; }
  await pg.loadAsync(); await figma.setCurrentPageAsync(pg); lejos(); await pausa(500);
  return { h0: h0, creada: creada };
}
let avisosPagina = '';
const idNuevo = {}; // id en «Wireframes» → nodo de la página nueva (marcos, componentes y variantes)
async function enlazar() {
  const esComp = n => n.type === 'COMPONENT' || n.type === 'COMPONENT_SET';
  let clonados = 0, cambiadas = 0, rx = 0;
  for (const v of wire.children.filter(esComp)) {
    let c = pg.children.find(n => n.type === v.type && n.name === v.name);
    if (!c) { // page.clone() deja una instancia (o un marco) en el sitio del componente: se cambia por un componente de verdad
      const resto = pg.children.filter(n => n.name === v.name && !/^F\d/.test(n.name) && (n.type === 'INSTANCE' || n.type === 'FRAME'));
      c = v.clone(); pg.appendChild(c); c.name = v.name; c.x = v.x; c.y = v.y; resto.forEach(borrar); clonados++;
    }
    idNuevo[v.id] = c;
    if (v.type === 'COMPONENT_SET') for (const k of v.children) { const q = c.children.find(z => z.name === k.name); if (q) idNuevo[k.id] = q; else avisos.push('Falta la variante ' + k.name + ' de ' + v.name); }
  }
  const vistos = {};
  for (const v of wire.children.filter(n => n.type === 'FRAME')) { const k = vistos[v.name] = (vistos[v.name] || 0) + 1; const f = pg.children.filter(n => n.type === 'FRAME' && n.name === v.name)[k - 1]; if (f) idNuevo[v.id] = f; }
  // Primero los componentes (tienen botones dentro) y después los marcos
  const raices = pg.children.filter(esComp).concat(pg.children.filter(n => n.type === 'FRAME'));
  const cambiar = async i => { const m = await i.getMainComponentAsync(); if (m && paginaDe(m) === wire) { const q = idNuevo[m.id]; if (!q) { errores.push('Sin componente nuevo para ' + m.name); return; } const w = i.width, h = i.height, propia = !dentroDeInstancia(i); i.swapComponent(q); if (propia) i.resize(w, h); cambiadas++; } };
  for (const r of raices) { await respiro(r.name); for (const i of deTipo(r, 'INSTANCE').filter(n => !dentroDeInstancia(n))) await cambiar(i); }
  for (const r of raices) { await respiro(r.name); for (const i of deTipo(r, 'INSTANCE').filter(dentroDeInstancia)) if (!i.removed) await cambiar(i); }
  // Lo que haya cambiado al enlazar se vuelve a poner mirando el original, nodo a nodo. Después, las transiciones
  const pares = wire.children.filter(v => idNuevo[v.id]).map(v => [v, idNuevo[v.id]]);
  for (const ronda of [0, 1]) for (const q of pares) { await respiro(q[1].name); rx += await igualar(q[0], q[1], ronda, cod(q[1])); }
  return 'componentes nuevos ' + clonados + ', instancias cambiadas ' + cambiadas + ', transiciones vueltas a apuntar ' + rx;
}
function dentroDeInstancia(n) { for (let p = n.parent; p; p = p.parent) if (p.type === 'INSTANCE') return true; return false; }
function destinos(rs) { // transiciones con el destino en la página nueva
  return rs.map(r => ({ trigger: r.trigger, actions: (r.actions || []).filter(a => a).map(a => a.destinationId && idNuevo[a.destinationId] ? Object.assign({}, a, { destinationId: idNuevo[a.destinationId].id }) : a) }));
}
async function igualar(v, n, ronda, donde) {
  let c = 0;
  if (ronda === 0) {
    for (const k of ['visible', 'fontName', 'fontSize', 'textDecoration', 'characters', 'fills', 'strokes', 'strokeWeight', 'name']) {
      if (!(k in v) || !(k in n) || v[k] === undefined || v[k] === figma.mixed || (k === 'name' && v.parent === wire)) continue;
      if (/^(font|text|char)/.test(k) && v.type !== 'TEXT') continue;
      if (JSON.stringify(v[k]) !== JSON.stringify(n[k])) { try { n[k] = v[k]; } catch (e) { avisos.push(donde + ' ' + v.name + '.' + k + ': ' + motivo(e)); } }
    }
  } else if ('reactions' in v && (v.reactions.length || n.reactions.length)) {
    const d = destinos(v.reactions), a = destinos(n.reactions).map(r => JSON.stringify(r)).join(), mal = n.reactions.some(r => (r.actions || []).some(q => q && q.destinationId && idNuevo[q.destinationId]));
    if (mal || a !== d.map(r => JSON.stringify(r)).join()) { try { await reaccion(mio(n), d); c++; } catch (e) { avisos.push(donde + ' ' + v.name + ': ' + motivo(e)); } }
  }
  const vc = v.children || [], nc = n.children || [];
  if (vc.length !== nc.length) { avisos.push(donde + ': «' + v.name + '» no tiene las mismas capas (' + vc.length + ' y ' + nc.length + ')'); return c; }
  for (let i = 0; i < vc.length; i++) c += await igualar(vc[i], nc[i], ronda, donde);
  return c;
}
async function buscarComponentes() {
  const todos = pg.findAll(n => n.type === 'COMPONENT'), nom = n => (n.parent.type === 'COMPONENT_SET' ? n.parent.name + ' ' : '') + n.name;
  const uno = async (re, id) => { const o = await figma.getNodeByIdAsync(id); if (o && idNuevo[o.id]) return idNuevo[o.id]; const g = todos.find(n => /bot[oó]n/i.test(nom(n)) && re.test(nom(n))); if (g) return g; throw new Error('No encuentro el componente ' + re); };
  pri = await uno(/princ|prim/i, '13:2'); sec = await uno(/secund/i, '13:4'); dis = await uno(/deshab|disab/i, '13:6');
}

// ───────── 2. Color ─────────
async function variables() {
  try {
    const cols = await figma.variables.getLocalVariableCollectionsAsync(); let c = cols.find(q => q.name === 'Paleta E5'); if (!c) c = figma.variables.createVariableCollection('Paleta E5');
    const hay = (await figma.variables.getLocalVariablesAsync('COLOR')).filter(v => v.variableCollectionId === c.id);
    for (const k in PAL) { let v = hay.find(q => q.name === k); if (!v) v = figma.variables.createVariable(k, c, 'COLOR'); v.setValueForMode(c.defaultModeId || c.modes[0].modeId, rgb(PAL[k])); VAR[k] = v; }
  } catch (e) { avisos.push('Variables de color: ' + motivo(e) + '. Los colores se ponen sin variable'); }
}
// Los grises de la baja fidelidad pasan a color según su función, no solo según su valor.
// Lo que ya tiene variable no se vuelve a tocar: por eso se puede repetir.
const nivel = q => { if (q.type !== 'SOLID' || (q.boundVariables && q.boundVariables.color)) return null; const c = q.color; if (Math.abs(c.r - c.g) > 0.012 || Math.abs(c.g - c.b) > 0.012) return null; const v = c.r; return v > 0.965 ? 'blanco' : v > 0.87 ? 'g1' : v > 0.72 ? 'g2' : v > 0.45 ? 'g3' : v > 0.15 ? 'g4' : 'negro'; };
function rolRelleno(n, v, c) {
  if (n.type === 'TEXT') {
    if (c.boton) return TIPOS[c.boton][2];
    if (c.barra) return 'Fondo';
    if (v === 'blanco') return 'Fondo';
    if (/^(Marca elegido)$/.test(n.name) || /^(Marcador|Fase \S+$|WP)/.test(n.parent.name)) return 'Acento';
    return v === 'negro' ? 'Texto' : 'Texto secundario';
  }
  if (c.boton && c.raizBoton) return TIPOS[c.boton][0];
  if (c.barra) return v === 'blanco' ? 'Fondo' : v === 'g3' ? 'Borde' : 'Barra';
  if (c.banda) return v === 'blanco' ? 'Fondo' : v === 'negro' ? 'Alarma/Alta' : 'Borde';
  if (n.name === 'Batería restante') return 'Relleno';
  if (v === 'blanco') return 'Fondo'; if (v === 'g1') return 'Panel';
  if (v === 'g2') return /^Mapa/.test(n.name) ? 'Mapa/Terreno' : 'Relleno';
  if (v === 'g3') return 'Borde'; if (v === 'g4') return 'Texto secundario';
  return c.brujula || n.name === 'Marca PNR' ? 'Texto' : 'Acento';
}
function rolBorde(n, v, c) {
  if (c.boton && c.raizBoton) return TIPOS[c.boton][1] || 'Acento';
  if (v === 'blanco') return 'Fondo';
  if (n.name === 'Trazo de firma') return 'Texto';
  if (/^(Opción|Marcador|Fase|Anillo)/.test(n.name)) return v === 'negro' ? 'Acento' : 'Borde';
  if (c.mapa) return v === 'g4' ? 'Texto secundario' : n.type === 'VECTOR' || n.width < 30 ? 'Acento' : 'Texto';
  return n.type === 'VECTOR' && v === 'negro' ? 'Acento' : 'Borde';
}
async function colorear(raiz) {
  mio(raiz); const tipos = {};
  for (const i of [raiz].concat(deTipo(raiz, 'INSTANCE'))) { const m = i.type === 'INSTANCE' ? await i.getMainComponentAsync() : i; if (m === pri || m === sec || m === dis) tipos[i.id] = m === pri ? 'pri' : m === sec ? 'sec' : 'dis'; }
  const ver = (n, c) => {
    const d = Object.assign({}, c, { raizBoton: false });
    if (tipos[n.id]) { d.boton = tipos[n.id]; d.raizBoton = true; }
    if (n.name === 'Barra de estado') d.barra = true;
    if (n.name === 'Banda de alarmas') d.banda = true;
    if (n.name === 'Mapa') d.mapa = true;
    if (/^Brújula/.test(n.name)) d.brujula = true;
    if (/^(Terreno|Ilustración|Desplegable|Selector de prioridad)/.test(n.name)) return;
    if (n.name === 'Capa oscura') { n.fills = [pinta('Barra', 0.6)]; return; }
    for (const k of ['fills', 'strokes']) {
      if (!(k in n) || !Array.isArray(n[k]) || !n[k].some(nivel)) continue;
      n[k] = n[k].map(q => { const v = nivel(q); if (!v) return q; return pinta((k === 'fills' ? rolRelleno : rolBorde)(n, v, k === 'strokes' && n === raiz ? d : d), q.opacity); });
    }
    for (const h of n.children || []) ver(h, d);
  };
  ver(raiz, {});
}
// Navegador: sobre la barra oscura. Página actual en blanco (Inicio) o en negrita y subrayada (enlaces)
function navegador(F, activa) {
  const b = barra(F), nav = b && b.findOne(n => n.name === 'Navegador'); if (!nav) return;
  for (const tab of nav.children) {
    const t = tab.findOne(n => n.type === 'TEXT'), on = t.characters === activa;
    if (t.characters === 'Inicio') {
      tab.fills = on ? [pinta('Fondo')] : []; tab.strokes = [pinta('Fondo')]; tab.strokeWeight = 2; t.fills = [pinta(on ? 'Barra' : 'Fondo')];
      const c = tab.findOne(n => n.name === 'Icono casa'); if (c) c.fills = [pinta(on ? 'Barra' : 'Fondo')];
    } else { t.fills = [pinta('Fondo')]; t.fontName = { family: 'Inter', style: on ? 'Semi Bold' : 'Regular' }; t.textDecoration = on ? 'UNDERLINE' : 'NONE'; }
  }
}
function pestana(c) {
  if (/^F07/.test(c)) return 'Vuelo'; if (/^(F02|F10)/.test(c)) return 'Inicio'; if (/^F08/.test(c)) return 'Registro de eventos';
  if (/^F09/.test(c)) return 'Histórico de vuelos'; if (/^F16/.test(c)) return 'Histórico de revisiones'; if (/^(F1[12345]|F04-I)/.test(c)) return 'Inspecciones'; return '';
}

// ───────── Icono de salida (petición del profesor en la presentación de E4) ─────────
function componente(nom, w, h) { const v = pg.children.find(n => (n.type === 'COMPONENT' || n.type === 'COMPONENT_SET') && n.name === nom); if (v) return { c: v, nuevo: false }; const c = figma.createComponent(); pg.appendChild(c); c.name = nom; c.resize(w, h); c.x = -3000; c.y = filaComp; filaComp += h + 80; c.fills = []; c.setPluginData('e5', 'componente'); return { c: c, nuevo: true }; }
let filaComp = 0;
function puerta(c, col) { // marco de la puerta, hoja abierta y flecha hacia fuera
  trazo(c, 'Marco de la puerta', 'M 27 16 L 27 11 L 12 11 L 12 37 L 27 37 L 27 32', col, 2.5);
  trazo(c, 'Hoja de la puerta', 'M 12 11 L 20 15 L 20 41 L 12 37 Z', null, 0, col);
  trazo(c, 'Flecha', 'M 25 24 L 38 24 M 32 18 L 38 24 L 32 30', col, 2.5);
}
async function iconoSalir() {
  let r = componente('Botón salir', 48, 48); salir = r.c;
  if (r.nuevo) { salir.description = 'Cerrar sesión. Texto accesible y ayuda al pasar el ratón: «Cerrar sesión»'; salir.cornerRadius = 4; salir.strokes = [pinta('Fondo')]; salir.strokeWeight = 2; puerta(salir, 'Fondo'); }
  r = componente('Botón salir no disponible', 48, 48); noSalir = r.c;
  if (r.nuevo) { noSalir.description = 'Cerrar sesión no disponible en vuelo ni con una alarma. Ayuda al pasar el ratón: «No disponible durante el vuelo»'; noSalir.cornerRadius = 4; noSalir.fills = [pinta('Panel')]; noSalir.strokes = [pinta('Borde')]; noSalir.strokeWeight = 2; puerta(noSalir, 'Texto secundario'); trazo(noSalir, 'Tachado', 'M 8 42 L 40 6', 'Texto secundario', 3); }
  // En el componente de la barra: fuera el botón con texto, dentro el icono
  const bc = pg.children.find(n => n.type === 'COMPONENT' && n.name === 'Barra de estado'); if (!bc) throw new Error('Sin el componente «Barra de estado»');
  if (!bc.findOne(n => n.name === 'Salir')) {
    const v = deTipo(bc, 'INSTANCE').find(n => textos(n).some(t => t.characters === 'Cerrar sesión')); if (v) borrar(v); else avisos.push('No encuentro «Cerrar sesión» en la barra');
    const i = salir.createInstance(); bc.appendChild(i); i.name = 'Salir'; i.x = 1840; i.y = 12;
    const gd = bc.findOne(n => n.name === 'Grupo derecha'); if (gd) gd.x = 1816 - gd.width; else avisos.push('Barra sin «Grupo derecha»');
  }
  for (const F of marcos()) { await respiro(cod(F)); sinSalir(F, !!hijo(F, 'Cerrar sesión no disponible')); }
}
function sinSalir(F, no) { conOcultas(() => ponSalir(F, no)); }
function ponSalir(F, no) { // no: el icono sale deshabilitado (en vuelo o con una alarma)
  const b = barra(F), s = b && b.findOne(n => n.name === 'Salir'); if (!s) return;
  const v = hijo(F, 'Cerrar sesión no disponible'); if (s.visible === no) s.visible = !no;
  if (!no) { if (v) borrar(v); return; }
  if (v && Math.round(v.width) === 48) return; if (v) borrar(v);
  const i = noSalir.createInstance(); F.appendChild(i); i.name = 'Cerrar sesión no disponible'; i.x = 1840; i.y = 12;
}

// ───────── Banda de alarmas: icono, prioridad y botón «+1 alarma» ─────────
const ICONO = { Alta: 'M 12 2 L 23 22 L 1 22 Z', Media: 'M 12 1 L 23 12 L 12 23 L 1 12 Z', Baja: 'M 1 4 L 23 4 L 12 22 Z' };
function iconosBanda() {
  const set = pg.children.find(n => /^COMPONENT/.test(n.type) && n.name === 'Banda de alarmas'); if (!set) { avisos.push('Sin el componente «Banda de alarmas»'); return; }
  for (const v of set.children) {
    const mas = textos(v).find(q => /^\+\d/.test(q.characters)); if (mas && mas.parent !== v) mas.parent.clipsContent = false; // el texto acaba en x 1888, fuera de su caja
    const t = textos(v).find(q => q.characters === 'ALTA'); if (!t || v.findOne(n => n.name === 'Icono Alta')) continue;
    const enCaja = t.parent !== v, c = enCaja ? t.parent : v.children.find(n => n !== t && n.type !== 'TEXT' && Math.round(n.width) === 120 && Math.round(n.height) === 48);
    if (!c) { avisos.push('Banda ' + v.name + ': sin recuadro de prioridad'); continue; }
    if (c.layoutMode && c.layoutMode !== 'NONE') { c.layoutMode = 'NONE'; }
    c.resize(148, 48); const x0 = enCaja ? 0 : c.x, y0 = enCaja ? 0 : c.y; t.textAutoResize = 'WIDTH_AND_HEIGHT'; t.x = x0 + 48; t.y = y0 + 24 - t.height / 2;
    for (const p in ICONO) { const k = trazo(enCaja ? c : v, 'Icono ' + p, escala(ICONO[p], 1, x0 + 14, y0 + 12), null, 0, p === 'Alta' ? 'Fondo' : 'Alarma/Texto oscuro'); k.visible = p === 'Alta'; }
    const m = textos(v).find(q => q.characters.startsWith('La batería no alcanza')); if (m && m.parent === v) m.x = 196; else avisos.push('Banda ' + v.name + ': el mensaje no se mueve');
  }
}
function bandaAl(F, o) { conOcultas(() => ponBanda(F, o)); }
function ponBanda(F, o) { // o: {p: prioridad, s: mensaje, h: hora, rec: hora de reconocimiento}
  const b = hijo(F, 'Banda de alarmas'); if (!b) { avisos.push('Sin banda en ' + F.name); return; } borrar(hijo(F, 'Ver alarmas')); borrar(hijo(F, 'Botón Reconocer'));
  if (!o) { b.setProperties({ Estado: 'Sin alarmas' }); b.fills = [pinta('Fondo')]; textos(b).forEach(t => { t.fills = [pinta('Texto secundario')]; }); return; }
  b.setProperties({ Estado: o.rec ? 'Reconocida' : 'Alta' }); const c = AL[o.p]; b.fills = [pinta(c[0])];
  const tt = textos(b), eti = tt.find(t => /^(ALTA|MEDIA|BAJA)$/.test(t.characters)), mas = tt.find(t => /^\+\d/.test(t.characters)), rec = tt.find(t => t.characters.startsWith('RECONOCIDA')), men = tt.find(t => t !== eti && t !== mas && t !== rec);
  tt.forEach(t => { t.fills = [pinta(c[1])]; }); eti.characters = o.p.toUpperCase(); men.characters = o.s + ' · ' + o.h; if (rec) rec.characters = 'RECONOCIDA ' + o.rec; if (mas) mas.visible = !!o.mas;
  if (eti.parent !== b) eti.parent.strokes = [pinta(c[1])]; for (const p in ICONO) { const k = b.findOne(n => n.name === 'Icono ' + p); if (k) k.visible = p === o.p; }
}
function marcar(F, n, p) { // el dato que causa la alarma, con el color y la palabra de su prioridad
  const d = F.findOne(x => x.name === 'Dato ' + n); if (!d) { avisos.push('Sin dato ' + n + ' en ' + F.name); return; } d.fills = [pinta(AL[p][0])]; const tt = textos(d); tt.forEach(t => { t.fills = [pinta(AL[p][1])]; });
  const base = tt[0].characters.split(' · ')[0].replace(/ \(.*/, '').replace('Posición GPS', 'Posición'); tt[0].characters = base + ' · ' + p.toUpperCase(); if (tt[0].width > d.width - 16) tt[0].fontSize = 16;
}
const conBateria = c => /^F07(b|c|d|e)/.test(c) && !/-(S|H|C)$/.test(c) && !/^F07\d/.test(c);
// D3: «+1 alarma» se leía como texto. Ahora es un botón blanco con icono, verbo y flecha
function hacerVerAlarmas() {
  const r = componente('Botón ver alarmas', 232, 48), c = r.c; verAlarmas = c; if (!r.nuevo) return;
  c.description = 'Abre la lista de alarmas activas. El número es el total'; c.fills = [pinta('Fondo')]; c.strokes = [pinta('Texto')]; c.strokeWeight = 3; c.cornerRadius = 4;
  trazo(c, 'Icono lista', 'M 16 15 L 18 15 M 16 24 L 18 24 M 16 33 L 18 33 M 25 15 L 40 15 M 25 24 L 40 24 M 25 33 L 40 33', 'Texto', 3); centrarY(txt(c, 'Ver 2 alarmas', 52, 0, 20, true), 48); trazo(c, 'Flecha', 'M 207 16 L 215 24 L 207 32', 'Texto', 3);
}
async function alarmasE4() {
  hacerVerAlarmas();
  for (const F of marcos()) { await respiro(cod(F));
    const c = cod(F), fuera = /^F0[289]-A0?$/.test(c);
    if (conBateria(c) || fuera) {
      if (!fuera) marcar(F, 'Batería', 'Alta'); const b = hijo(F, 'Banda de alarmas'), m = b && textos(b).find(t => /^\+1/.test(t.characters)); if (m) m.visible = false;
      if (!hijo(F, 'Ver alarmas')) { const i = verAlarmas.createInstance(); F.appendChild(i); i.name = 'Ver alarmas'; i.x = c === 'F07b' || /-A0$/.test(c) ? 1656 : 1420; i.y = 84; }
    }
    for (const e of F.findAll(n => n.name === 'Etiqueta Alta')) { e.fills = [pinta('Alarma/Alta')]; e.strokes = []; textos(e).forEach(t => { t.fills = [pinta('Fondo')]; }); }
  }
}

// ───────── Ilustraciones propias (sin material de terceros) ─────────
const TORRE = 'M 0 260 L 34 60 L 40 0 L 46 60 L 80 260 M 10 200 L 70 200 M 20 140 L 60 140 M 10 200 L 60 140 M 70 200 L 20 140 M 20 140 L 54 100 M 60 140 L 26 100 M -34 60 L 114 60 M -34 60 L 38 40 M 114 60 L 42 40 M -22 100 L 102 100 M -22 100 L 34 82 M 102 100 L 46 82';
function hacerTerreno() {
  const r = componente('Terreno', 1920, 900), T = r.c; terreno = T; if (!r.nuevo) return; T.fills = [pinta('Mapa/Terreno')]; T.clipsContent = true;
  for (const d of ['M 0 420 L 330 360 L 460 620 L 180 900 L 0 900 Z', 'M 560 0 L 900 0 L 860 180 L 600 230 Z', 'M 1180 120 L 1500 60 L 1580 330 L 1290 400 Z', 'M 1300 560 L 1620 500 L 1700 900 L 1340 900 Z', 'M 640 380 L 880 350 L 900 560 L 700 600 Z']) trazo(T, 'Campo', d, null, 0, 'Mapa/Campo');
  for (const d of ['M 60 90 C 150 20 300 60 320 150 C 330 250 190 290 100 240 C 20 200 10 140 60 90 Z', 'M 1000 640 C 1070 590 1190 620 1200 700 C 1200 780 1080 800 1020 760 C 970 730 960 680 1000 640 Z', 'M 1690 120 C 1770 60 1900 110 1910 210 C 1910 320 1770 340 1700 280 C 1650 240 1640 160 1690 120 Z']) trazo(T, 'Arboleda', d, null, 0, 'Mapa/Arboleda');
  trazo(T, 'Río', 'M -20 330 C 200 300 330 420 520 330 C 720 240 900 330 1090 250 C 1300 160 1460 470 1940 430', 'Mapa/Agua', 30);
  trazo(T, 'Camino', 'M 430 -20 C 470 250 560 420 540 920', 'Mapa/Camino', 14); trazo(T, 'Camino', 'M 540 700 C 900 640 1400 480 1940 640', 'Mapa/Camino', 10);
}
function ponTerreno(m, dx) { if (hijo(m, 'Terreno (ilustración)')) return; const i = terreno.createInstance(); m.insertChild(0, i); i.name = 'Terreno (ilustración)'; i.x = dx || 0; i.y = 0; m.clipsContent = true; }
function marcoDibujo(p, w, h, fondo) { borrar(hijo(p, 'Ilustración')); const r = caja(p, 'Ilustración', 0, 0, w, h, fondo); r.clipsContent = true; p.insertChild(0, r); return r; }
function dibujoLinea(p, w, h, fija) { // línea eléctrica: vista general (cámara fija) o aislador de cerca (grabación)
  const kf = 'video_' + (fija ? 'fija' : 'grabacion') + (w < 600 ? '_p' : ''); if (hayFoto(kf)) { const e = caja(foto(p, w, h, kf), 'Rótulo', 0, 48, 168, 30, 'Fondo'); centrarY(txt(e, 'Imagen de ejemplo', 16, 0, 16), 30); return; }
  const r = marcoDibujo(p, w, h, 'Dibujo/Cielo'), k = h / 568;
  trazo(r, 'Loma', 'M 0 ' + h * 0.68 + ' C ' + w * 0.25 + ' ' + h * 0.5 + ' ' + w * 0.45 + ' ' + h * 0.74 + ' ' + w * 0.62 + ' ' + h * 0.6 + ' C ' + w * 0.8 + ' ' + h * 0.5 + ' ' + w * 0.9 + ' ' + h * 0.62 + ' ' + w + ' ' + h * 0.58 + ' L ' + w + ' ' + h + ' L 0 ' + h + ' Z', null, 0, 'Dibujo/Loma');
  trazo(r, 'Suelo', 'M 0 ' + h * 0.8 + ' C ' + w * 0.3 + ' ' + h * 0.72 + ' ' + w * 0.7 + ' ' + h * 0.86 + ' ' + w + ' ' + h * 0.76 + ' L ' + w + ' ' + h + ' L 0 ' + h + ' Z', null, 0, 'Dibujo/Suelo');
  const cable = (x1, y1, x2, y2, c) => trazo(r, 'Cable', 'M ' + x1 + ' ' + y1 + ' Q ' + (x1 + x2) / 2 + ' ' + (Math.max(y1, y2) + c) + ' ' + x2 + ' ' + y2, 'Texto secundario', Math.max(1, 2 * k));
  if (fija) {
    const torres = [[w * 0.1, h * 0.27, 1.35 * k], [w * 0.5, h * 0.36, 0.95 * k], [w * 0.8, h * 0.42, 0.65 * k]];
    torres.forEach(t => trazo(r, 'Torre', escala(TORRE, t[2], t[0], t[1]), 'Texto secundario', Math.max(1, 3 * t[2])));
    for (let i = 0; i < 2; i++) for (const q of [[-34, 60], [114, 60]]) cable(torres[i][0] + q[0] * torres[i][2], torres[i][1] + q[1] * torres[i][2], torres[i + 1][0] + q[0] * torres[i + 1][2], torres[i + 1][1] + q[1] * torres[i + 1][2], 20 * k);
  } else aislador(r, w * 0.5, h * 0.13, k);
}
function aislador(r, x, y, k) { // brazo de la torre, cadena de aisladores y conductor
  trazo(r, 'Brazo', escala('M -300 0 L 150 40 L -300 90 M -250 5 L -200 78 L -140 16 L -80 66 L -20 27 L 40 52', k, x, y), 'Texto secundario', 9 * k);
  for (let i = 0; i < 6; i++) trazo(r, 'Aislador', escala('M -34 14 C -30 0 30 0 34 14 C 20 22 -20 22 -34 14 Z', k, x + 140 * k, y + (62 + i * 28) * k), 'Texto secundario', 2 * k, 'Dibujo/Aislador');
  trazo(r, 'Conductor', escala('M -620 250 Q -200 262 140 240 Q 420 250 700 220', k, x, y), 'Texto secundario', 8 * k);
}
function dibujoBloque(p, w, h, mancha) { // bloques 4 y 5 con la junta en el centro. Es un dibujo: ninguna foto enseña este defecto
  const r = marcoDibujo(p, w, h, 'Dibujo/Hormigón'), k = h / 202;
  caja(r, 'Bloque 5', w * 0.52, 0, w * 0.48, h, 'Dibujo/Hormigón claro');
  trazo(r, 'Juntas', 'M 0 ' + h * 0.33 + ' L ' + w + ' ' + h * 0.33 + ' M 0 ' + h * 0.78 + ' L ' + w + ' ' + h * 0.78, 'Borde', 1.5 * k); trazo(r, 'Junta 4-5', 'M ' + w * 0.52 + ' 0 L ' + w * 0.52 + ' ' + h, 'Texto secundario', 4 * k);
  if (mancha) { trazo(r, 'Filtración', escala('M -6 20 C 14 26 26 50 22 76 C 36 100 30 130 18 158 C 10 170 4 140 -4 150 C -16 164 -26 130 -20 104 C -34 80 -22 44 -6 20 Z', k, w * 0.52, 0), null, 0, 'Dibujo/Humedad'); trazo(r, 'Goteo', escala('M -30 120 L -30 146 M 38 110 L 38 140', k, w * 0.52, 0), 'Dibujo/Humedad', 4 * k); }
  if (h > 100) { txt(r, '4', w * 0.52 - 40 * k, 8, 18, true); txt(r, '5', w * 0.52 + 26 * k, 8, 18, true); }
}
function pie(f, s) { // pie de foto con fondo blanco, para que se lea siempre
  borrar(hijo(f, 'Pie')); const c = caja(f, 'Pie', 0, f.height - 30, f.width, 30, 'Fondo'); const t = txt(c, s, 8, 0, 16, false, 'Texto'); centrarY(t, 30);
}
// D22: fotos de Kyrylo (Xtra Challenge). Van dentro del archivo, sin red. Sin fotos se quedan los dibujos
// Mientras se dibuja solo se deja la marca. Las imágenes se crean en la fase «fotos», casi al final y de una en una
const hayFoto = k => typeof FOTOS64 !== 'undefined' && !!FOTOS64[k];
function foto(p, w, h, k) { const r = marcoDibujo(p, w, h, 'Relleno'); r.setPluginData('foto', k); return r; }
async function ponFotos() {
  if (typeof FOTOS64 === 'undefined') { avisos.push('Sin fotos: ejecute generar.py y use e5_final.js. Se quedan los dibujos'); return 0; }
  const M = {}; let c = 0; for (const n of pg.children) { await respiro(n.name.split(' ')[0]); if (!n.findAllWithCriteria) continue; for (const f of n.findAllWithCriteria({ types: ['FRAME'], pluginData: { keys: ['foto'] } })) if (!dentroDeInstancia(f)) { const k = f.getPluginData('foto'); (M[k] = M[k] || []).push(f); } }
  for (const k of Object.keys(M)) { await respiro('foto ' + k); const h = figma.createImage(figma.base64Decode(FOTOS64[k])).hash; for (const f of M[k]) { f.fills = [{ type: 'IMAGE', scaleMode: 'FILL', imageHash: h }]; c++; } await pausa(300); }
  return c;
}
const RUTA14 = [[80, 720], [200, 600], [300, 650], [420, 520], [540, 570], [640, 430], [760, 470], [860, 330], [950, 380], [1000, 230], [900, 140], [770, 100]];
async function imagenes() {
  for (const q of [['Vídeo grande', 1012, 568], ['Vídeo pequeño', 488, 568]]) {
    const s = pg.children.find(n => n.type === 'COMPONENT_SET' && n.name === q[0]); if (!s) { avisos.push('Sin el componente ' + q[0]); continue; }
    for (const v of s.children) {
      dibujoLinea(v, v.width, v.height, v.name.includes('Fija')); const t = textos(v).find(x => x.characters.startsWith('Vídeo · ')); if (!t) continue;
      if (!hijo(v, 'Fondo del título')) { const c = caja(v, 'Fondo del título', 0, 0, t.width + 32, 48, 'Barra'); v.insertChild(v.children.indexOf(t), c); t.fills = [pinta('Fondo')]; }
    }
  }
  for (const F of marcos()) { await respiro(cod(F));
    const c = cod(F), m = hijo(F, 'Mapa');
    if (m) { ponTerreno(m, /^F14/.test(c) ? -500 : 0); const t = textos(m).find(x => x.characters === 'Mapa (ruta volada)'); if (t) borrar(t); }
    for (const q of [['Foto actual', true], ['Foto anterior', false]]) { const f = F.findOne(n => n.name === q[0] && n.type === 'FRAME'); if (f) { textos(f).filter(t => t.parent === f).forEach(borrar); dibujoBloque(f, f.width, f.height, q[1]); pie(f, q[1] ? 'Dibujo de ejemplo · 18-12-2026' : 'Dibujo de ejemplo · revisión anterior'); } }
    if (/^F15/.test(c) && !hijo(F, 'Informe con orden')) {
      textos(F).filter(t => t.characters === 'Coordenadas (ejemplo) · Prioridad alta').forEach(t => { t.characters += t.parent.children.some(z => z.type === 'TEXT' && z !== t && /Bloque 4/.test(z.characters) && Math.abs(z.y - t.y) < 60) ? ' · Dibujo de ejemplo' : ' · Foto de ejemplo'; });
      const mp = F.findOne(n => n.name === 'Mapa pequeño');
      if (mp && !hijo(mp, 'Terreno (ilustración)')) { textos(mp).forEach(borrar); ponTerreno(mp, -300); const pt = p => (p[0] * 0.72 + 50) + ' ' + (p[1] * 0.22 + 14); trazo(mp, 'Ruta volada', 'M ' + RUTA14.map(pt).join(' L '), 'Acento', 3); RUTA14.forEach((p, i) => { const o = caja(mp, 'Hallazgo ' + (i + 1), p[0] * 0.72 + 43, p[1] * 0.22 + 7, 14, 14, 'Acento', 'Fondo', 2); o.cornerRadius = 7; }); }
      for (const i of [1, 2, 3]) { const f = F.findOne(n => n.name === 'Foto ' + i); if (!f) continue; textos(f).filter(t => t.parent === f).forEach(borrar); if (i === 1) dibujoBloque(f, f.width, f.height, true); else dibujoAislador(f, i); }
    }
  }
}
function dibujoAislador(f, i) { const kf = 'h' + [1, 2, 3, 5][i % 4] + (f.name === 'Foto anterior' ? 'b' : ''); if (hayFoto(kf)) { foto(f, f.width, f.height, kf); return; } const r = marcoDibujo(f, f.width, f.height, i % 2 ? 'Dibujo/Cielo' : 'Dibujo/Suelo'); aislador(r, f.width * (0.35 + (i % 3) * 0.1), f.height * 0.06, f.height / 300); }

// ───────── Componentes interactivos: desplegables, prioridad y comentario ─────────
async function interactivo(nom, estados, dibuja, propiedad) { // estados: nombres. dibuja(c, estado) devuelve [[nodo, estado destino]…]
  let s = pg.children.find(n => n.type === 'COMPONENT_SET' && n.name === nom); if (s && s.getPluginData('listo')) return s; if (s) s.remove();
  const cs = [], en = []; let x = -3000, y = filaComp, alto = 0, bajo = 0, k = 0; for (const e of estados) { await respiro(nom + ' ' + e); const c = figma.createComponent(); pg.appendChild(c); c.name = propiedad + '=' + e; c.fills = []; en.push(dibuja(c, e)); if (k === 4) { k = 0; x = -3000; y += alto + 40; alto = 0; } c.x = x; c.y = y; x += c.width + 40; k++; alto = Math.max(alto, c.height); bajo = Math.max(bajo, y + c.height); cs.push(c); }
  filaComp = bajo + 80; s = figma.combineAsVariants(cs, pg); s.name = nom; s.setPluginData('e5', 'componente');
  for (let i = 0; i < cs.length; i++) for (const q of en[i]) await accion(q[0], { type: 'NODE', destinationId: cs[estados.indexOf(q[1])].id, navigation: 'CHANGE_TO', transition: null, preserveScrollPosition: false }, nom);
  s.setPluginData('listo', '1'); return s;
}
const variante = (s, e) => s.children.find(c => c.name.endsWith('=' + e));
const DESP = {
  Fecha: [['17-12-2026', '16-12-2026', 'Últimos 7 días'], 300, 56, 20], Tipo: [['Todos', 'Alarma', 'Orden', 'Vuelo', 'Foto', 'Prevuelo'], 300, 56, 20], Severidad: [['Todas', 'Alta', 'Media', 'Baja'], 300, 56, 20], 'Misión': [['Peñaltar', 'Todas'], 300, 56, 20],
  Dron: [['Todos', 'DRN-01'], 300, 56, 20], 'Dron de la misión': [['DRN-01'], 696, 64, 22], Usuario: [['Javier'], 696, 64, 22], Rol: [['Piloto', 'Inspector'], 696, 64, 22],
  'Nivel de zoom': [['Hasta 17 (ejemplo)', 'Hasta 18 (ejemplo)', 'Hasta 19 (ejemplo)'], 560, 64, 22], Sector: [['Sector 1 (ejemplo)', 'Tramo 3'], 696, 64, 22]
};
async function desplegable(nom) {
  const d = DESP[nom], ops = d[0], w = d[1], h = d[2], z = d[3];
  return interactivo('Desplegable ' + nom, ops.concat(['Abierto']), (c, e) => {
    const ab = e === 'Abierto'; c.resize(w, ab ? h + 4 + ops.length * 52 : h); const k = caja(c, 'Campo', 0, 0, w, h, 'Fondo', ab ? 'Acento' : 'Borde', ab ? 3 : 2);
    centrarY(txt(k, ab ? 'Elija una opción' : e, 16, 0, z), h); trazo(k, 'Flecha', ab ? 'M ' + (w - 36) + ' ' + (h / 2 + 5) + ' L ' + (w - 26) + ' ' + (h / 2 - 6) + ' L ' + (w - 16) + ' ' + (h / 2 + 5) + ' Z' : 'M ' + (w - 36) + ' ' + (h / 2 - 5) + ' L ' + (w - 16) + ' ' + (h / 2 - 5) + ' L ' + (w - 26) + ' ' + (h / 2 + 6) + ' Z', null, 0, 'Acento');
    if (!ab) return [[k, 'Abierto']];
    const l = caja(c, 'Lista', 0, h + 4, w, ops.length * 52, 'Fondo', 'Acento', 2), r = [[k, ops[0]]]; ops.forEach((s, i) => { const o = caja(l, 'Opción de lista ' + s, 2, i * 52 + 2, w - 4, 48, i % 2 ? 'Panel' : 'Fondo'); centrarY(txt(o, s, 14, 0, z), 48); r.push([o, s]); }); return r;
  }, 'Estado');
}
async function ponDesplegable(p, nom, x, y, conEtiqueta, valor) { const s = await desplegable(nom); if (conEtiqueta) txt(p, nom, x, y - 28, 18, false, 'Texto secundario'); const i = variante(s, valor || DESP[nom][0][0]).createInstance(); p.appendChild(i); i.name = 'Desplegable ' + nom; i.x = x; i.y = y; return i; }
async function selectorPrioridad(p, x, y, elegida) {
  const L = ['Alta', 'Media', 'Baja'];
  const s = await interactivo('Selector de prioridad', L, (c, e) => { c.resize(440, 48); return L.map((q, i) => [bot(q === e ? pri : sec, c, i * 152, 0, 136, 48, q, 20), q]).filter(q => q[1] !== e); }, 'Prioridad');
  const i = variante(s, elegida).createInstance(); p.appendChild(i); i.name = 'Selector de prioridad'; i.x = x; i.y = y; return i;
}
async function botonComentario(p, x, y) {
  const s = await interactivo('Guardar comentario', ['Sin guardar', 'Guardado'], (c, e) => { c.resize(732, 56); const g = e === 'Guardado', b = bot(sec, c, 0, 0, 296, 56, 'Guardar comentario'); if (g) centrarY(txt(c, 'Comentario guardado ✓', 316, 0, 20, true), 56); return [[b, g ? 'Sin guardar' : 'Guardado']]; }, 'Estado');
  const i = variante(s, 'Sin guardar').createInstance(); p.appendChild(i); i.name = 'Guardar comentario'; i.x = x; i.y = y; return i;
}
async function botonFoto(p, x, y) { // en los hallazgos de ejemplo, la foto se añade sin abrir el diálogo
  const s = await interactivo('Añadir foto', ['Sin añadir', 'Añadida'], (c, e) => { c.resize(732, 56); const g = e === 'Añadida', b = bot(sec, c, 0, 0, 296, 56, 'Añadir foto'); if (g) centrarY(txt(c, 'Foto añadida ✓', 316, 0, 20, true), 56); return [[b, g ? 'Sin añadir' : 'Añadida']]; }, 'Estado');
  const i = variante(s, 'Sin añadir').createInstance(); p.appendChild(i); i.name = 'Añadir foto'; i.x = x; i.y = y; return i;
}
async function interactivos() {
  for (const F of marcos()) { await respiro(cod(F));
    const c = cod(F);
    if (/^(F08|F11b)/.test(c)) for (const nom of ['Rol', 'Usuario', 'Misión', 'Severidad', 'Tipo', 'Fecha', 'Dron']) { const v = F.findOne(n => n.type === 'FRAME' && n.name === 'Campo ' + nom); if (!v) continue; const p = v.parent, x = v.x, y = v.y; borrar(v); await ponDesplegable(p, nom, x, y); }
    if (/^F14c/.test(c)) { const p = hijo(F, 'Panel de detalle'); if (p && !hijo(p, 'Selector de prioridad')) { p.children.filter(n => /^Prioridad (Alta|Media|Baja)$/.test(n.name) || n.name === 'Botón Guardar comentario').forEach(borrar); await selectorPrioridad(p, 284, 344, 'Alta'); await botonComentario(p, 16, 660); } if (p && !hijo(p, 'Botón Añadir foto')) bot(sec, p, 16, 732, 296, 56, 'Añadir foto'); }
    if (/^F14(a|b)/.test(c)) { const p = hijo(F, 'Panel de detalle'); textos(p).filter(t => t.characters === 'Elige un hallazgo en el mapa').forEach(t => { t.characters = 'Elija un hallazgo en el mapa'; }); if (p && !hijo(p, 'Botón Nuevo hallazgo desde foto')) bot(sec, p, 16, 808, 356, 72, 'Nuevo hallazgo desde foto', 20); }
    if (/^F15a/.test(c)) for (const q of [['Hallazgo 1', 'Subir'], ['Hallazgo 4', 'Bajar']]) { const r = hijo(F, q[0]), b = r && hijo(r, q[1]); if (b) tipo(b, dis); }
  }
}

// ───────── 3. Pantallas nuevas ─────────
function misionBarra(F) { P(barra(F), { 'Misión': 'Misión: ' + MISION }); }
async function pagNueva(base, nombre, titulo) {
  const F = (await clon(base, nombre)); for (const n of F.children.slice()) if (n.name !== 'Barra de estado' && n.name !== 'Banda de alarmas') n.remove();
  navegador(F, pestana(cod(F))); sinSalir(F, false); const y = hijo(F, 'Banda de alarmas') ? 168 : 96; if (/^F0[456]/.test(cod(F)) && y === 168) misionBarra(F); txt(F, titulo, 32, y, 32, true); return [F, y];
}
// Destinos que se apuntan al dibujar y se ponen al final, cuando ya existen todos los marcos
let DEST = [];
const va = (n, d, intro) => { DEST.push([n, d, intro]); return n; };
const sobre = d => ({ type: 'NODE', destinationId: N(d).id, navigation: 'OVERLAY', transition: null, preserveScrollPosition: false }), cambia = d => ({ type: 'NODE', destinationId: N(d).id, navigation: 'SWAP', transition: null, preserveScrollPosition: false });
const barraMision = (F, s) => P(barra(F), { 'Misión': s });
// Marco de la entrega 4 que se vuelve a dibujar en su sitio, o marco nuevo copiado de otro. Se queda con la barra, la banda y el diálogo
async function hoja(c, nombre, base) {
  let F = busca(c); if (!F) F = (await clon(base, c + ' · ' + nombre)); else F.name = c + ' · ' + nombre; const deja = /^(Barra de estado|Banda de alarmas|Cerrar sesión no disponible|Ver alarmas|Capa oscura|Diálogo)$/;
  for (const n of F.children.slice()) if (!deja.test(n.name)) n.remove(); if (barra(F)) navegador(F, pestana(c)); return F;
}
function marca(p, x, y, si) { const c = caja(p, si ? 'Elegida' : 'Sin elegir', x, y, 24, 24, si ? 'Acento' : 'Fondo', 'Acento', 2); c.cornerRadius = 12; if (si) trazo(c, 'Señal', 'M 6 12 L 10 17 L 18 7', 'Fondo', 3); return c; }
function vacia(F, y, a, b) { const v = caja(F, 'Lista vacía', 32, y, 1856, 240, 'Fondo', 'Borde', 1), t = txt(v, a, 0, 72, 28, true), u = txt(v, b, 0, 124, 22, false, 'Texto secundario'); centrar(t, 1856); centrar(u, 1856); return v; }
// D2: las filas no llevan botones. Al elegir una se marca y salen los suyos, en la misma fila
// o: { titulo, filtros: [[texto, destino]], activo, boton: [texto, destino], dron, cols, heads, filas: [{ c: celdas, sel, ir, acc: [[texto, destino, motivo]] }], w, vacia: [a, b] }
async function lista(F, o) {
  const y = (hijo(F, 'Banda de alarmas') ? 168 : 96) + (o.baja || 0); txt(F, o.titulo, 32, hijo(F, 'Banda de alarmas') ? 168 : 96, 32, true);
  (o.filtros || []).forEach((q, i) => { const on = q[0] === o.activo, b = bot(o.apagados ? dis : on ? pri : sec, F, 32 + i * 216, y + 64, 200, 56, q[0]); b.name = 'Filtro ' + q[0]; if (!on && !o.apagados) va(b, q[1]); });
  if (o.boton) va(bot(pri, F, 1592, y + 64, 296, 56, o.boton[0]), o.boton[1]);
  const yc = y + 144, h = caja(F, 'Cabecera', 32, yc, 1856, 56, 'Panel'), w = o.w || 144, sel = o.filas.find(f => f.sel); o.heads.forEach((s, i) => centrarY(txt(h, s, o.cols[i], 0, 20, true), 56));
  if (sel) centrarY(txt(h, 'Acciones', 1840 - sel.acc.length * w - (sel.acc.length - 1) * 16, 0, 20, true), 56);
  o.filas.forEach((f, i) => {
    const row = caja(F, 'Fila ' + f.c[0], 32, yc + 56 + i * 64, 1856, 64, f.sel ? 'Panel' : 'Fondo', f.sel ? 'Acento' : 'Borde', f.sel ? 3 : 1); if (!f.sel) { row.strokeTopWeight = 0; row.strokeLeftWeight = 0; row.strokeRightWeight = 0; }
    marca(row, 16, 20, f.sel); f.c.forEach((s, j) => centrarY(txt(row, s, o.cols[j], 0, 20, j === 0 || f.sel), 64)); if (f.ir) va(row, f.ir);
    if (f.sel) f.acc.forEach((q, j) => { const b = bot(q[2] ? dis : j === f.acc.length - 1 ? pri : sec, row, 1840 - (f.acc.length - j) * w - (f.acc.length - 1 - j) * 16, 8, w, 48, q[0] + (q[2] ? '\n(' + q[2] + ')' : ''), q[2] ? 16 : 18); if (!q[2]) va(b, q[1]); });
  });
  if (!o.filas.length) vacia(F, yc + 72, o.vacia[0], o.vacia[1]); else if (!sel) txt(F, 'Pulse una fila para ver lo que puede hacer', 32, yc + 76 + o.filas.length * 64, 20, false, 'Texto secundario').name = 'Ayuda';
  if (o.dron) { const x = o.boton ? 1276 : 1588; centrarY(txt(F, 'Dron', x - 56, 0, 20, false, 'Texto secundario'), 2 * (y + 64) + 56); await ponDesplegable(F, 'Dron', x, y + 64); }
  for (const n of ['Capa oscura', 'Diálogo']) { const d = hijo(F, n); if (d) F.appendChild(d); } return F;
}
function error(p, campo, s, w) { campo.strokes = [pinta(ROJO)]; campo.strokeWeight = 4; return mensajeError(p, s, campo.x, campo.y + campo.height + 6, w || campo.width, 24); }
// D21: los errores van en rojo, con icono y texto para no depender solo del color
const ROJO = 'Alarma/Alta';
function mensajeError(p, s, x, y, w, h) { const e = caja(p, 'Error', x, y, w, h, null), i = caja(e, 'No válido', 0, 1, 22, 22, ROJO); i.cornerRadius = 11; trazo(i, 'Señal', 'M 7 7 L 15 15 M 15 7 L 7 15', 'Fondo', 3); const t = txt(e, s, 30, 1, 18, true, ROJO, h > 30 ? w - 30 : undefined); return e; }
function campo(p, e, v, x, y, w, h, tenue) { txt(p, e, x, y - 28, 18, false, 'Texto secundario'); const f = caja(p, 'Campo ' + e.replace(' *', ''), x, y, w, h || 64, 'Fondo', 'Borde', 2); if (v) txt(f, v, 16, 18, 22, false, tenue ? 'Texto secundario' : 'Texto'); return f; }
// D1: inicio de sesión en tres pasos. pre: prefijo de los marcos, rol, usuario y marco al que entra
const COD = { F01: ['F01-U', 'F01-UX', 'F01-P', 'F01-PX'], 'F01-I': ['F01-I', 'F01-IX', 'F01-IP', 'F01-IPX'], 'F01-A': ['F01-AU', '', 'F01-AP', ''] };
function enMedio(t, w) { centrar(t, w); return t; }
function tarjeta(F, paso, h) { h = h || 528; const t = caja(F, 'Tarjeta', 580, (1080 - h) / 2, 760, h, 'Fondo', 'Borde', 2); enMedio(txt(t, 'Estación de tierra · Dron de inspección', 0, 40, 28, true), 760); enMedio(txt(t, 'Paso ' + paso + ' de 3', 0, 84, 20, false, 'Texto secundario'), 760); return t; }
async function elegirRol(c, nombre, dPiloto) { // D23: todo centrado y botones de tamaño normal
  const F = (await hoja(c, nombre, 'F01')), t = tarjeta(F, 1, 376); enMedio(txt(t, '¿Cómo quiere entrar?', 0, 144, 24, true), 760);
  [['Piloto', 'Planifica y vuela misiones', dPiloto], ['Inspector', 'Crea inspecciones y revisa hallazgos', 'F01-I']].forEach((q, i) => { const x = 48 + i * 344; va(bot(pri, t, x + 40, 200, 240, 64, q[0]), q[2]); const d = txt(t, q[1], 0, 280, 18, false, 'Texto'); d.x = x + 160 - d.width / 2; }); return F;
}
async function entrar(clave, rol, usuario, destino, rolMarco) {
  const K = COD[clave], art = rol === 'Piloto' ? 'piloto' : 'inspector';
  // El rol elegido es un texto, no un campo: se cambia con «Atrás»
  const base = async (c, nombre, paso, atras, quien) => { const F = (await hoja(c, nombre, 'F01')), t = tarjeta(F, paso); enMedio(txt(t, 'Entra como ' + art + (quien ? ': ' + quien : ''), 0, 132, 24, true), 760).name = 'Rol elegido'; va(bot(sec, t, 48, 416, 212, 64, 'Atrás'), atras); return t; };
  const boton = (t, s, d) => { const b = bot(pri, t, 416, 416, 296, 64, s); va(b, d, true); };
  const u = async (c, nombre, v, mal) => { const t = (await base(c, nombre, 2, rolMarco)), f = campo(t, 'Usuario *', v, 48, 228, 664); if (mal) { error(t, f, 'No hay ningún ' + art + ' con ese usuario.', 664); txt(t, 'Revíselo o vuelva atrás para cambiar de rol.', 78, 326, 18, true, ROJO).name = 'Error, segunda línea'; } boton(t, 'Continuar', mal ? c : K[2]); if (K[1]) va(f, mal ? K[0] : K[1]); };
  const p = async (c, nombre, mal) => { const t = (await base(c, nombre, 3, K[0], usuario)), f = campo(t, 'Contraseña *', mal ? '' : '••••••••', 48, 228, 664); if (mal) error(t, f, 'La contraseña no es correcta. Escríbala otra vez.', 664); boton(t, 'Entrar', mal ? c : destino); if (K[3]) va(f, mal ? K[2] : K[3]); };
  const de = clave === 'F01-A' ? ', tras recibir acceso' : ''; (await u(K[0], 'Iniciar sesión · usuario, ' + art + de, usuario, false)); if (K[1]) (await u(K[1], 'Iniciar sesión · usuario que no existe, ' + art, usuario.slice(0, 4), true)); (await p(K[2], 'Iniciar sesión · contraseña, ' + art + de, false)); if (K[3]) (await p(K[3], 'Iniciar sesión · contraseña incorrecta, ' + art, true));
}
async function sesion() {
  cx = 0; cy = 12800; (await elegirRol('F01', 'Iniciar sesión · rol', 'F01-U')); (await entrar('F01', 'Piloto', 'javier', 'F02', 'F01')); (await entrar('F01-I', 'Inspector', 'elena', 'F10', 'F01'));
  (await elegirRol('F01-A', 'Iniciar sesión · rol, tras recibir acceso', 'F01-AU')); (await entrar('F01-A', 'Piloto', 'javier', 'F02-M', 'F01-A'));
}
function dialogo(F, w, h, titulo) { const o = caja(F, 'Capa oscura', 0, 0, 1920, 1080, 'Barra'); o.fills = [pinta('Barra', 0.6)]; const d = caja(F, 'Diálogo', (1920 - w) / 2, (1080 - h) / 2, w, h, 'Fondo', 'Borde', 2); txt(d, titulo, 32, 32, 28, true); return d; }
function aviso(F, s, x, y, w) { const a = caja(F, 'Aviso', x, y, w, 56, 'Fondo', 'Borde', 1); centrarY(txt(a, s, 16, 0, 20, true), 56); return a; }
function icono(p, x, y, bien) { const c = caja(p, bien ? 'Superada' : 'No superada', x, y, 40, 40, bien ? 'Acento' : 'Fondo', bien ? null : 'Texto', 3); c.cornerRadius = 20; trazo(c, 'Señal', bien ? 'M 11 21 L 18 28 L 30 13' : 'M 13 13 L 27 27 M 27 13 L 13 27', bien ? 'Fondo' : 'Texto', 4); return c; }

// Mapa de planificación: la misma ruta de ejemplo que en «Vuelo», ampliada
const MISION = 'Peñaltar';
const GEO = 'penaltar.geojson (ejemplo)', LMT = 'Línea MT tramo 3', META = '2,0 km · 12 waypoints (ejemplo)';
const RUTA = [[998, 626], [934, 546], [854, 482], [806, 402], [886, 322], [1014, 290], [1142, 330], [1222, 410], [1270, 506], [1206, 594], [1110, 642], [1046, 674]], CASA = [950, 690], P1 = [678, 498], P2 = [1246, 690];
function mapaPlan(F, x, y, w, h, o) {
  const m = caja(F, 'Mapa', x, y, w, h, 'Mapa/Terreno', 'Borde', 1); ponTerreno(m, -200); const k = Math.min(w / 950, h / 630), X = p => Math.round((p[0] - 965) * k + w / 2), Y = p => Math.round((p[1] - 490) * k + h / 2 + (o.baja || 0));
  const R = RUTA.map(p => p.slice()); if (o.cruce) R[8] = [1430, 506]; const pt = p => X(p) + ' ' + Y(p), gx = X([600, 0]), gy = Y([0, 235]), gw = X([1350, 0]) - gx, gh = Y([0, 760]) - gy;
  if (o.zona) { const z = caja(m, 'Zona de descarga', gx - 24, gy - 20, gw + 48, gh + 40, null, 'Acento', 4), e = caja(m, 'Etiqueta de la zona', gx + (o.zona === 'elegir' ? 0 : -24), gy - 52, 176, 32, 'Acento'); centrarY(txt(e, 'Zona de la misión', 10, 0, 18, true, 'Fondo'), 32); z.fills = [pinta('Acento', 0.1)]; if (o.zona === 'elegir') { // tiradores en las esquinas y en los lados, y una frase de ayuda
      const zx = gx - 24, zy = gy - 20, zw = gw + 48, zh = gh + 40; for (const i of [0, 1, 2]) for (const j of [0, 1, 2]) if (i !== 1 || j !== 1) caja(m, 'Tirador', zx + zw * i / 2 - 12, zy + zh * j / 2 - 12, 24, 24, 'Fondo', 'Acento', 4);
      const a = caja(m, 'Ayuda de la zona', 0, zy - 50, 100, 34, 'Fondo', 'Acento', 2), t = txt(a, 'Arrastre las esquinas para elegir la zona que se descarga', 16, 0, 20, true); centrarY(t, 34); a.resize(t.width + 32, 34); a.x = gx + 200; } }
  if (o.geo) { const g = caja(m, 'Geovalla', gx, gy, gw, gh, null, 'Texto secundario', 4); g.dashPattern = [12, 8]; if (!o.zona) { const e = caja(m, 'Etiqueta geovalla', gx + 8, gy + 8, 240, 28, 'Fondo'); centrarY(txt(e, 'Geovalla · zona permitida', 6, 0, 18, true, 'Texto secundario'), 28); } if (o.vertices) for (const v of [[gx, gy], [gx + gw, gy], [gx, gy + gh], [gx + gw, gy + gh]]) caja(m, 'Vértice', v[0] - 10, v[1] - 10, 20, 20, 'Fondo', 'Acento', 4); }
  if (o.ruta) {
    trazo(m, 'Ruta', 'M ' + pt(CASA) + ' ' + R.map(p => 'L ' + pt(p)).join(' ') + ' Z', 'Acento', 4);
    if (o.volada) { hijo(m, 'Ruta').strokeWeight = 3; const V = R.map((p, i) => [p[0] + (i % 3 - 1) * 9, p[1] + (i % 2 ? 8 : -8)]); trazo(m, 'Trayectoria volada', 'M ' + pt(CASA) + ' ' + V.map(p => 'L ' + pt(p)).join(' ') + ' L ' + pt(CASA), 'Texto', 8); const l = caja(m, 'Leyenda', 16, h - 48, 250, 32, 'Fondo'); trazo(l, 'Muestra de la ruta', 'M 8 16 L 34 16', 'Acento', 3); txt(l, 'Prevista', 42, 5, 18); trazo(l, 'Muestra del camino', 'M 134 16 L 160 16', 'Texto', 8); txt(l, 'Volada', 168, 5, 18);
      const q = medio(V[7], V[8], 0.5), a = trazo(m, 'Icono de alarma', escala(ICONO.Media, 1.6, X(q) - 19, Y(q) - 19), 'Texto', 3, 'Alarma/Media'), e = caja(m, 'Etiqueta de alarma', X(q) + 30, Y(q) - 14, 190, 28, 'Fondo'); centrarY(txt(e, 'Viento fuerte · 10:35', 6, 0, 18, true), 28); }
    if (o.cruce) { trazo(m, 'Tramo fuera de la zona', 'M ' + pt(R[7]) + ' L ' + pt(R[8]) + ' L ' + pt(R[9]), 'Texto', 9); const e = caja(m, 'Etiqueta del cruce', X(R[8]) - 250, Y(R[8]) + 26, 262, 30, 'Fondo', 'Texto', 2); centrarY(txt(e, 'Tramo 8–10 fuera de la zona', 8, 0, 18, true), 30); }
    R.forEach((p, i) => { const s = o.elegido === i + 1, d = s ? 20 : 15, c = caja(m, 'WP ' + (i + 1), X(p) - d, Y(p) - d, d * 2, d * 2, s ? 'Acento' : 'Fondo', 'Acento', 3); c.cornerRadius = d; const t = txt(c, String(i + 1), 0, 0, 16, true, s ? 'Fondo' : 'Acento'); centrar(t, d * 2); centrarY(t, d * 2); });
  }
  const c = caja(m, 'Casa', X(CASA) - 24, Y(CASA) - 24, 48, 48, 'Fondo', 'Texto', 3); c.cornerRadius = 24; let t = txt(c, 'H', 0, 0, 22, true); centrar(t, 48); centrarY(t, 48);
  if (o.pae) for (const q of [['P1', P1], ['P2', P2]]) { const s = caja(m, q[0], X(q[1]) - 24, Y(q[1]) - 24, 48, 48, 'Fondo', 'Texto', 3); t = txt(s, q[0], 0, 0, 20, true); centrar(t, 48); centrarY(t, 48); }
  ['+', '−'].forEach((s, i) => { const b = bot(sec, m, w - 68, 16 + i * 68, 52, 52, s); b.name = 'Zoom ' + s; }); return m;
}
function herramientas(m, activa) { ['Waypoint', 'Geovalla', 'Punto de emergencia'].forEach((s, i) => { bot(s === activa ? pri : sec, m, 16 + i * 216, 16, i === 2 ? 280 : 200, 56, s).name = 'Herramienta ' + s; }); }
async function preparar(c, nombre, o) {
  const r = (await pagNueva(o.inspector ? 'F11a' : 'F02', c + ' · Preparar misión · ' + nombre, o.inspector ? 'Ruta de la inspección' : 'Preparar misión · ' + MISION)), F = r[0], y = r[1] + 64, h = 1048 - y;
  const m = mapaPlan(F, 32, y, 1232, h, Object.assign({ baja: 30 }, o)); herramientas(m, o.herr);
  const p = caja(F, 'Datos de la misión', 1280, y, 608, h, 'Panel'); let q = 24; const li = (a, b) => { txt(p, a, 24, q, 20, false, 'Texto secundario'); txt(p, b, 312, q, 20, true); q += 36; }, tit = s => { txt(p, s, 24, q, 24, true); q += 44; };
  if (o.elegido) {
    tit('Waypoint ' + o.elegido + ' de 12'); li('Coordenadas', '39,47 N · 0,35 O'); q += 24; txt(p, 'Altitud (m)', 24, q, 18, false, 'Texto secundario'); const f = caja(p, 'Campo Altitud', 24, q + 28, 560, 64, 'Fondo', 'Borde', 2); centrarY(txt(f, '62', 16, 0, 22), 64); q += 116;
    txt(p, 'Arrastre el punto en el mapa para moverlo', 24, q, 20, false, 'Texto', 560); q += 52; bot(sec, p, 24, q, 272, 64, 'Borrar waypoint'); bot(pri, p, 312, q, 272, 64, 'Aceptar');
  } else {
    tit('Ruta'); bot(sec, p, 24, q, 272, 56, 'Cargar ruta', 20); if (!o.inspector) bot(o.ruta ? sec : dis, p, 312, q, 272, 56, 'Guardar como plantilla', 20); q += 72; if (o.guardada) { txt(p, 'Plantilla guardada: ' + MISION, 24, q, 18, true); } else if (o.nota) txt(p, o.nota, 24, q, 18, true); else if (o.cargada) txt(p, 'Ruta cargada: ' + LMT, 24, q, 18, true); else if (!o.ruta) txt(p, 'Pulse en el mapa para poner el primer waypoint', 24, q, 18, false); q += 40;
    tit('Estimación (ejemplo)'); li('Longitud', o.ruta ? (o.cruce ? '2,3 km' : '2,0 km') : '—'); li('Duración', o.ruta ? (o.cruce ? '10 min' : '9 min') : '—'); li('Consumo', o.ruta ? (o.cruce ? '44 %' : '38 %') : '—'); q += 16;
    tit('Seguridad'); li('Geovalla', o.geo ? (o.cruce ? 'La ruta sale en el tramo 8–10' : 'Ruta dentro de la zona') : 'Sin dibujar'); li('Puntos de emergencia', o.pae ? 'P1 a 150 m · P2 a 90 m' : 'Falta 1 como mínimo'); q += 16;
    if (!o.inspector) { tit('Mapa offline'); if (o.mapa) { txt(p, 'Descargado · 17-12-2026', 24, q, 20, true); q += 40; } else { txt(p, 'La zona no está descargada', 24, q + 14, 20, true); bot(sec, p, 356, q, 228, 56, 'Descargar mapa', 20); q += 64; } }
  }
  const yb = h - 88, listo = o.ruta && o.geo && o.pae; if (o.elegido) return F;
  if (o.inspector) { bot(sec, p, 24, yb, 200, 64, 'Volver al plan', 20); bot(pri, p, 240, yb, 344, 64, 'Guardar ruta'); }
  else { bot(sec, p, 24, yb, 200, 64, 'Volver'); bot(listo ? pri : dis, p, 240, yb, 344, 64, 'Comprobación prevuelo'); if (!listo) { const t = txt(p, 'Falta: ' + [o.ruta ? '' : 'ruta', o.geo ? '' : 'geovalla', o.pae ? '' : 'punto de emergencia'].filter(s => s).join(', '), 24, yb - 32, 18, false, 'Texto secundario'); t.name = 'Motivo'; } }
  return F;
}
// Formulario de misión nueva (piloto). o: { n, f, ruta: 'mapa' | 'guardada' | 'lista', mal, falta }
async function formMision(c, nombre, o) {
  const F = (await pagNueva('F02', c + ' · Nueva misión · ' + nombre, 'Nueva misión'))[0], p = caja(F, 'Datos de la misión', 32, 232, 760, 816, 'Panel'); barraMision(F, 'Sin misión activa');
  mapaPlan(F, 808, 232, 1080, 816, o.ruta !== 'mapa' && !o.malo ? { ruta: 1, geo: 1, pae: 1 } : {});
  const n = campo(p, 'Nombre *', o.n, 32, 56, 696), f = campo(p, 'Fecha *', o.f || 'dd-mm-aaaa', 32, 320, 696, 64, !o.f); txt(p, 'Dron *', 32, 160, 18, false, 'Texto secundario'); if (o.mal) { error(p, n, 'Ya hay una misión con ese nombre.'); error(p, f, 'La fecha ya ha pasado.'); }
  txt(p, 'Ruta *', 32, 428, 18, false, 'Texto secundario'); const R = {}; ['Cargar archivo', 'Usar plantilla', 'Dibujar en el mapa'].forEach((t, i) => { const b = bot(o.ruta === ['archivo', 'lista', 'mapa'][i] ? pri : sec, p, 32 + i * 238, 456, 220, 64, t, 20); b.name = 'Filtro ' + t; R[t] = b; });
  if (o.malo) { mensajeError(p, 'sin_ruta.geojson: el archivo no tiene ninguna ruta. Elija otro o dibújela en el mapa.', 32, 532, 696, 60); }
  else txt(p, o.ruta === 'lista' ? 'Ruta: ' + LMT + ' · ' + META : o.ruta === 'archivo' ? 'Archivo: ' + GEO : 'La dibuja en el paso siguiente', 32, 538, 20, o.ruta !== 'mapa');
  let im = null; if (o.ruta === 'archivo' && !o.malo) { txt(p, '12 waypoints · geovalla · puntos de emergencia P1 y P2', 32, 568, 20); im = bot(sec, p, 32, 608, 340, 56, o.imagen ? 'Cambiar imagen del mapa' : 'Añadir imagen del mapa', 20); centrarY(txt(p, o.imagen ? 'zona.png (ejemplo) ✓' : 'Opcional', 388, 0, 20, !!o.imagen), 1272); if (o.imagen) { const e = caja(hijo(F, 'Mapa'), 'Etiqueta de la imagen', 16, 16, 250, 32, 'Fondo'); centrarY(txt(e, 'Con la imagen cargada', 10, 0, 18, true), 32); } }
  const falta = o.falta ? 'Falta: nombre, fecha' : o.malo ? 'Falta: ruta' : ''; if (falta) txt(p, falta, 440, 692, 18, false, 'Texto secundario'); const z = bot(sec, p, 32, 728, 160, 64, 'Cancelar', 20), hay = o.ruta !== 'mapa' && !falta, y = hay ? bot(sec, p, 208, 728, 216, 64, 'Guardar y salir', 20) : null, g = bot(falta ? dis : pri, p, 440, 728, 288, 64, 'Guardar y preparar', 20); await ponDesplegable(p, 'Dron de la misión', 32, 188);
  va(z, o.falta ? ATRAS : 'F03-0'); va(R['Cargar archivo'], 'F03-NA'); va(R['Usar plantilla'], 'F03-NP'); if (o.ruta !== 'mapa') va(R['Dibujar en el mapa'], 'F03-NR'); if (im) va(im, 'F03-NI'); if (y) va(y, 'F03-AG'); if (!falta) va(g, o.mal ? c : hay ? 'F04-L' : 'F04', true); return { n: n, f: f };
}
// Diálogo con las rutas guardadas: también una sola acción, en la fila elegida
async function rutas(c, nombre, base, titulo, verbo, sel, otro, destino, vuelta) {
  const F = (await clon(base, c + ' · ' + nombre)), d = dialogo(F, 960, 328, titulo), r = caja(d, 'Fila ' + LMT, 32, 100, 896, 80, sel ? 'Panel' : 'Fondo', sel ? 'Acento' : 'Borde', sel ? 3 : 1); marca(r, 16, 28, sel); txt(r, LMT, 56, 12, 22, true); txt(r, META, 56, 44, 18, false, 'Texto secundario'); va(r, otro);
  if (sel) va(bot(pri, r, 736, 12, 144, 56, verbo, 20), destino); else txt(d, 'Pulse una ruta para elegirla', 32, 196, 20, false, 'Texto secundario'); va(bot(sec, d, 32, 232, 212, 64, 'Cancelar'), vuelta); return F;
}
async function misiones() {
  cx = 0; cy = 14080;
  const L = { titulo: 'Elegir misión', cols: [56, 484, 796, 1000, 1264], heads: ['Misión', 'Estado', 'Fecha', 'Dron', 'Acceso hasta'], dron: true, boton: ['Nueva misión', 'F03-N'] };
  const hacer = async (c, nombre, activo, o) => { const F = (await hoja(c, 'Elegir misión · ' + nombre, 'F02')); if (!o.curso) barraMision(F, 'Sin misión activa'); return lista(F, Object.assign({ activo: activo }, L, o)); };
  const fila = (e, c, otro, d, motivo) => ({ c: [MISION, e, '17-12-2026', 'DRN-01', motivo ? 'Caducó el 18-12 10:00' : '18-12 10:00'], sel: c, ir: otro, acc: [['Abrir', d, motivo]] });
  const fA = [['Todas', 'F03'], ['Planificada', 'F03-P'], ['En curso', 'F03-E']], fB = [['Todas', 'F03-A'], ['Planificada', 'F03-AP'], ['En curso', 'F03-AE']], nada = s => ['No hay misiones ' + s, 'Quite el filtro con «Todas» para ver las demás.'];
  await hacer('F03-0', 'lista vacía', 'Todas', { filtros: fA, apagados: true, filas: [], vacia: ['Todavía no hay misiones', 'Cree una con «Nueva misión» o espere a que la inspectora le dé acceso.'] });
  await hacer('F03', 'todas', 'Todas', { curso: 1, filtros: fA, filas: [fila('En curso', false, 'F03-S')] }); await hacer('F03-S', 'misión elegida', 'Todas', { curso: 1, filtros: fA, filas: [fila('En curso', true, 'F03-S', 'F07a')] });
  await hacer('F03-P', 'filtro Planificada, vacío', 'Planificada', { curso: 1, filtros: fA, filas: [], vacia: nada('planificadas') }); await hacer('F03-E', 'filtro En curso', 'En curso', { curso: 1, filtros: fA, filas: [fila('En curso', false, 'F03-ES')] }); await hacer('F03-ES', 'filtro En curso, misión elegida', 'En curso', { curso: 1, filtros: fA, filas: [fila('En curso', true, 'F03-ES', 'F07a')] });
  await hacer('F03-A', 'misión planificada', 'Todas', { filtros: fB, filas: [fila('Planificada', false, 'F03-AS')] }); await hacer('F03-AS', 'misión planificada, elegida', 'Todas', { filtros: fB, filas: [fila('Planificada', true, 'F03-AS', 'F04-A')] });
  await hacer('F03-AP', 'filtro Planificada', 'Planificada', { filtros: fB, filas: [fila('Planificada', false, 'F03-APS')] }); await hacer('F03-APS', 'filtro Planificada, misión elegida', 'Planificada', { filtros: fB, filas: [fila('Planificada', true, 'F03-APS', 'F04-A')] }); await hacer('F03-AE', 'filtro En curso, vacío', 'En curso', { filtros: fB, filas: [], vacia: nada('en curso') });
  await hacer('F03-C', 'acceso caducado', 'Todas', { filtros: fB, filas: [fila('Planificada', true, 'F03-C', '', 'acceso caducado')], w: 176 });
  const lleno = { n: MISION, f: '17-12-2026' }, form = (c, nom, o) => formMision(c, nom, Object.assign({}, lleno, o));
  let m = await form('F03-N', 'vacía', { n: '', f: '', ruta: 'mapa', falta: 1 }); va(m.n, 'F03-NR'); va(m.f, 'F03-NR');
  m = await form('F03-NR', 'rellena, ruta en el mapa', { ruta: 'mapa' }); va(m.n, 'F03-NX'); va(m.f, 'F03-NX'); m = await form('F03-NX', 'con errores', { ruta: 'mapa', mal: 1, n: LMT, f: '17-11-2026' }); va(m.n, 'F03-NR'); va(m.f, 'F03-NR');
  await form('F03-NF', 'archivo cargado', { ruta: 'archivo' }); await form('F03-NFI', 'archivo e imagen cargados', { ruta: 'archivo', imagen: 1 }); await form('F03-NFX', 'archivo no válido', { ruta: 'archivo', malo: 1 }); await form('F03-NH', 'con plantilla o ruta de un vuelo anterior', { ruta: 'lista' });
  (await rutas('F03-NP', 'Nueva misión · usar plantilla', 'F03-NR', 'Usar plantilla', 'Usar', false, 'F03-NPS', '', 'F03-NR')); (await rutas('F03-NPS', 'Nueva misión · usar plantilla, elegida', 'F03-NR', 'Usar plantilla', 'Usar', true, 'F03-NPS', 'F03-NH', 'F03-NR'));
  (await elegirArchivo('F03-NR', 'F03-NA', 'Nueva misión · cargar archivo', 'F03-NF', 'F03-NFX', 'F03-NR', [GEO, 'sin_ruta.geojson (ejemplo)', 'Cargar misión desde un archivo', 'archivo'])); (await elegirArchivo('F03-NF', 'F03-NI', 'Nueva misión · imagen del mapa', 'F03-NFI', '', 'F03-NF', ['zona.png (ejemplo)', '', 'Elegir imagen del mapa', 'imagen']));
  { const f = fila('Planificada', true, 'F03-AG', 'F04-L'); f.c[4] = '—'; await hacer('F03-AG', 'misión guardada', 'Todas', { filtros: fB, filas: [f] }); aviso(N('F03-AG'), 'Misión guardada. Ábrala para prepararla', 640, 160, 1248); }
  // Sin misión activa, misión recién recibida y vuelo sin misión
  
  for (const q of [['F02-V', 'sin misión activa', 'Misión activa', 'No tiene ninguna misión activa', 'Elija una misión o cree una nueva.', 'F03-0'], ['F02-M', 'misión nueva', 'Misión nueva', MISION + ' · Planificada', 'Elena · Inspectora le ha dado acceso hasta el 18-12 10:00.', 'F03-A']]) {
    const F = (await clon('F02', q[0] + ' · Inicio del piloto · ' + q[1])), k = hijo(F, 'Misión activa'); barraMision(F, 'Sin misión activa'); k.children.slice().forEach(n => n.remove()); txt(k, q[2], 32, 24, 24, true); txt(k, q[3], 32, 80, 30, true); txt(k, q[4], 32, 136, 22, false, 'Texto secundario'); va(bot(pri, k, 32, 256, 400, 72, 'Elegir misión'), q[5]);
  }
  botonNueva();
  for (const q of [['F07-0', 'sin misión en vuelo', 'F03-0'], ['F07-0A', 'sin misión en vuelo, con una planificada', 'F03-A']]) { const F = (await pagNueva('F02', q[0] + ' · Vuelo · ' + q[1], 'Vuelo'))[0]; barraMision(F, 'Sin misión activa'); vacia(F, 232, 'No hay ninguna misión en vuelo', 'Elija una misión y pase la comprobación prevuelo para empezar.'); va(bot(pri, F, 760, 504, 400, 72, 'Elegir misión'), q[2]); }
  // Histórico de vuelos
  const V = { titulo: 'Histórico de vuelos', cols: [56, 796, 1264], heads: ['Ruta', 'Estado', 'Fecha'], dron: true, w: 200 }, v = (sel, otro, motivo) => ({ c: [LMT, 'Completado', '18-12-2026'], sel: sel, ir: otro, acc: [['Reutilizar ruta', 'F03-NH', motivo], ['Abrir', 'F09-V', motivo]] });
  await lista((await hoja('F09', 'Histórico de vuelos', 'F02')), Object.assign({ filas: [v(false, 'F09-S')] }, V)); await lista((await hoja('F09-S', 'Histórico de vuelos · vuelo elegido', 'F09')), Object.assign({ filas: [v(true, 'F09-S')] }, V));
  const F0 = await lista((await hoja('F09-0', 'Histórico de vuelos · lista vacía', 'F09')), Object.assign({ filas: [], vacia: ['Todavía no hay vuelos', 'Cada vuelo se guarda aquí solo, al aterrizar.'] }, V)); barraMision(F0, 'Sin misión activa');
  { const F = (await pagNueva('F09', 'F09-V · Histórico de vuelos · vuelo abierto', LMT + ' · 18-12-2026 · Completado'))[0], p = caja(F, 'Datos del vuelo', 1280, 232, 608, 816, 'Panel'); barraMision(F, 'Sin misión activa'); mapaPlan(F, 32, 232, 1232, 816, { ruta: 1, geo: 1, pae: 1, volada: 1 }); let q = 24;
    txt(p, 'Vuelo', 24, q, 24, true); q += 44; for (const z of [['Piloto', 'Javier'], ['Dron', 'DRN-01'], ['Duración', '9 min (ejemplo)'], ['Distancia', '2,1 km (ejemplo)'], ['Waypoints', '12 de 12']]) { txt(p, z[0], 24, q, 20, false, 'Texto secundario'); txt(p, z[1], 264, q, 20, true); q += 36; }
    q += 24; txt(p, 'Alarmas del vuelo (1)', 24, q, 24, true); q += 44; const b = caja(p, 'Alarma del vuelo', 24, q, 560, 148, 'Fondo', 'Borde', 1), e = caja(b, 'Prioridad', 0, 0, 560, 44, 'Alarma/Media'); trazo(e, 'Icono', escala(ICONO.Media, 1, 14, 10), null, 0, 'Alarma/Texto oscuro'); centrarY(txt(e, 'MEDIA · 10:35 (ejemplo)', 48, 0, 20, true, 'Alarma/Texto oscuro'), 44); txt(b, 'Viento fuerte', 16, 58, 24, true); txt(b, 'Reconocida 10:36 · cerrada 10:38', 16, 104, 20);
    va(bot(sec, p, 24, 728, 200, 64, 'Volver'), ATRAS); va(bot(pri, p, 240, 728, 344, 64, 'Reutilizar ruta'), 'F03-NH'); }
  for (const a of ['A0', 'A']) { const c = 'F09-' + a, t = 'Histórico de vuelos · alarma ' + (a === 'A' ? 'reconocida' : 'activa'); await lista((await hoja(c, t, c)), Object.assign({ filas: [v(false, () => cambia(c + 'S'))] }, V)); await lista((await hoja(c + 'S', t + ', vuelo elegido', c)), Object.assign({ filas: [v(true, () => cambia(c + 'S'), 'dron en vuelo')] }, V)); }
  for (const q of [['F08', 'F08-0', 'piloto'], ['F08-I', 'F08-I0', 'inspectora']]) { const F = (await clon(q[0], q[1] + ' · Registro de eventos · lista vacía, ' + q[2])); F.children.filter(n => n.name.startsWith('Fila ')).forEach(borrar); const h = hijo(F, 'Cabecera'); vacia(F, h.y + 72, 'Todavía no hay eventos', 'Las alarmas, las órdenes y los vuelos se guardan aquí solos.'); tipo(hijo(F, 'Botón Exportar'), dis); if (q[2] === 'piloto') barraMision(F, 'Sin misión activa'); }
}
async function planificar() {
  const C = { ruta: 1, geo: 1, pae: 1 }, con = o => Object.assign({}, C, o);
  cx = 0; cy = 15360;
  (await preparar('F04', 'sin ruta', { herr: 'Waypoint' })); (await preparar('F04-R', 'ruta creada', { ruta: 1, herr: 'Waypoint' })); (await preparar('F04-G', 'geovalla', { ruta: 1, geo: 1, vertices: 1, herr: 'Geovalla' })); (await preparar('F04-E', 'puntos de emergencia', con({ herr: 'Punto de emergencia' })));
  (await preparar('F04-L', 'ruta cargada', con({ cargada: 1 }))); (await preparar('F04-A', 'ruta de la inspectora', con({ nota: 'Ruta creada por Elena · Inspectora' }))); (await preparar('F04-S', 'plantilla guardada', con({ guardada: 1 }))); (await preparar('F04-M', 'lista para la comprobación', con({ mapa: 1 }))); (await preparar('F04-W', 'waypoint 9 elegido', con({ elegido: 9, herr: 'Waypoint' }))); for (let n = 1; n <= 12; n++) if (n !== 9) (await preparar('F04-W' + n, 'waypoint ' + n + ' elegido', con({ elegido: n, herr: 'Waypoint' }))); (await preparar('F04-X', 'la ruta sale de la geovalla', con({ cruce: 1, mapa: 1 }))); (await preparar('F04-I', 'inspectora, ruta nueva', con({ inspector: 1 }))); (await preparar('F04-IE', 'inspectora, editar ruta', con({ inspector: 1 })));
  (await rutas('F04-C', 'Preparar misión · cargar ruta', 'F04', 'Cargar ruta guardada', 'Cargar', false, 'F04-CS', '', 'F04')); (await rutas('F04-CS', 'Preparar misión · cargar ruta, elegida', 'F04', 'Cargar ruta guardada', 'Cargar', true, 'F04-CS', 'F04-L', 'F04')); let F, d;
  F = (await clon('F04-E', 'F04-P · Preparar misión · guardar como plantilla')); d = dialogo(F, 760, 360, 'Guardar como plantilla'); txt(d, 'Nombre de la plantilla', 32, 100, 18, false, 'Texto secundario'); const f = caja(d, 'Campo Nombre', 32, 128, 696, 64, 'Fondo', 'Borde', 2); centrarY(txt(f, MISION, 16, 0, 22), 64); bot(sec, d, 32, 264, 212, 64, 'Cancelar'); bot(pri, d, 516, 264, 212, 64, 'Guardar');
  cx = 0; cy = 16640;
  for (const q of [['F05', 'antes de descargar', 0], ['F05-D', 'descargando', 45], ['F05-T', 'terminado', 100]]) {
    const r = (await pagNueva('F02', q[0] + ' · Mapas offline · ' + q[1], 'Mapa offline · ' + MISION)), G = r[0]; mapaPlan(G, 32, 232, 1232, 816, { ruta: 1, geo: 1, pae: 1, zona: q[2] ? 'si' : 'elegir' }); const p = caja(G, 'Descarga', 1280, 232, 608, 816, 'Panel');
    txt(p, 'Zona de la misión', 24, 24, 24, true); txt(p, q[2] ? 'Para cambiarla, haga otra descarga' : 'Es el recuadro azul del mapa', 24, 64, 18, false, 'Texto secundario');
    [['Tamaño', '2,4 × 1,8 km (ejemplo)'], ['Espacio necesario', '180 MB (ejemplo)'], ['Espacio libre', '24 GB (ejemplo)']].forEach((s, i) => { txt(p, s[0], 24, 228 + i * 36, 20, false, 'Texto secundario'); txt(p, s[1], 264, 228 + i * 36, 20, true); });
    if (q[2]) { txt(p, q[2] === 100 ? 'Descarga terminada ✓' : 'Descargando… ' + q[2] + ' %', 24, 380, 24, true); const b = caja(p, 'Progreso', 24, 424, 560, 32, 'Fondo', 'Borde', 2); caja(b, 'Hecho', 0, 0, 560 * q[2] / 100, 32, 'Acento'); txt(p, q[2] === 100 ? 'Guardado el 17-12-2026. Se puede volar sin Internet' : '81 de 180 MB (ejemplo)', 24, 472, 20); }
    else txt(p, 'Necesita conexión a Internet', 24, 380, 20, true);
    if (q[2] === 0) { bot(sec, p, 24, 728, 200, 64, 'Volver'); bot(pri, p, 240, 728, 344, 64, 'Descargar'); } else if (q[2] === 45) bot(sec, p, 24, 728, 560, 64, 'Cancelar descarga'); else bot(pri, p, 24, 728, 560, 64, 'Volver a la misión');
    if (q[2] === 0) await ponDesplegable(p, 'Nivel de zoom', 24, 132, true); else { txt(p, 'Nivel de zoom', 24, 132, 18, false, 'Texto secundario'); txt(p, 'Hasta 17 (ejemplo)', 24, 160, 22, true); }
  }
  cx = 0; cy = 17920;
  const prevuelo = async (c, nom, fallos, motivo) => {
    const G = (await pagNueva('F02', c + ' · Comprobación prevuelo · ' + nom, 'Comprobación prevuelo · ' + MISION))[0];
    [['Geovalla', 'La ruta está dentro de la zona permitida', 'La ruta sale de la zona permitida en el tramo 8–10'], ['Batería', 'Alcanza para la ruta y para volver, con la reserva del 20 %', 'Cargada al 54 %. No alcanza para la ruta y para volver, con la reserva del 20 %'], ['Satélites', 'Suficientes para la posición', ''], ['Enlace', 'Conectado · 98 %', ''], ['Mapa offline', 'Descargado · 17-12-2026', 'La zona no está descargada']].forEach((q, i) => {
      const mal = fallos.includes(q[0]), r = caja(G, 'Comprobación ' + q[0], 32, 232 + i * 112, 1232, 96, 'Fondo', mal ? 'Texto' : 'Borde', mal ? 4 : 1); icono(r, 24, 28, !mal); txt(r, q[0] + (mal ? ' · No superada' : ' · Superada'), 88, 18, 24, true); txt(r, mal ? q[2] : q[1], 88, 54, 20); if (mal && q[0] === 'Mapa offline') bot(sec, r, 976, 20, 232, 56, 'Descargar mapa', 20);
    });
    const ok = !fallos.length, p = caja(G, 'Resultado', 1280, 232, 608, 544, 'Panel'); txt(p, ok ? 'Todo superado' : fallos.length === 1 ? 'Falta 1 comprobación' : 'Faltan ' + fallos.length + ' comprobaciones', 24, 24, 30, true);
    txt(p, 'Batería estimada al volver', 24, 96, 20, false, 'Texto secundario'); txt(p, fallos.includes('Batería') ? '10 % (ejemplo)' : '62 % (ejemplo)', 24, 124, 32, true); txt(p, ok ? 'El dron sale en modo MANUAL: lo pilota usted con la emisora.' : motivo, 24, 192, 22, false, 'Texto', 560);
    bot(ok ? pri : dis, p, 24, 352, 560, 64, 'Iniciar misión'); bot(ok ? sec : pri, p, 24, 440, 560, 64, 'Volver a editar la ruta'); return G;
  };
  (await prevuelo('F06', 'todo superado', [])); (await prevuelo('F06-F', 'falta el mapa', ['Mapa offline'], '«Iniciar misión» no está disponible hasta que descargue el mapa.')); (await prevuelo('F06-X', 'geovalla y batería', ['Geovalla', 'Batería'], '«Iniciar misión» no está disponible. Mueva el waypoint 9 dentro de la geovalla y cambie la batería.'));
  F = (await clon('F06', 'F06-C · Comprobación prevuelo · confirmar inicio')); d = dialogo(F, 760, 400, '¿Iniciar la misión?'); ['Misión: ' + MISION + ' · DRN-01', 'Ruta: 2,0 km · 12 waypoints (ejemplo)', 'Batería estimada al volver: 62 % (ejemplo)'].forEach((s, i) => txt(d, s, 32, 100 + i * 48, 24, i === 2)); bot(sec, d, 32, 304, 212, 64, 'Cancelar'); bot(pri, d, 448, 304, 280, 64, 'Iniciar misión');
}

// ── Vuelo ──
async function juntarWaypoints() {
  for (const F of marcos()) { await respiro(cod(F));
    for (const v of F.children.filter(n => n.name === 'Frame 1' && n.type === 'FRAME' && !n.children.length)) v.remove(); // marco vacío que quedó de la entrega 4
    const m = hijo(F, 'Mapa'); if (!m) continue;
    for (const o of m.children.filter(n => n.type === 'ELLIPSE' && /^WP ?\d+$/.test(n.name))) {
      const num = o.name.replace(/\D/g, ''), t = m.children.find(n => n.type === 'TEXT' && n.characters === num && Math.hypot(n.x + n.width / 2 - o.x - o.width / 2, n.y + n.height / 2 - o.y - o.height / 2) < 14);
      const c = figma.createFrame(); c.name = 'WP ' + num; m.insertChild(m.children.indexOf(o), c); c.resize(o.width, o.height); c.x = o.x; c.y = o.y; c.cornerRadius = o.width / 2; c.clipsContent = false; c.fills = o.fills; c.strokes = o.strokes; c.strokeWeight = o.strokeWeight; c.strokeAlign = 'INSIDE';
      if (t) { const x = t.x - o.x, y = t.y - o.y; c.appendChild(t); t.x = x; t.y = y; } else avisos.push('Waypoint sin número en ' + F.name + ': ' + o.name); o.remove();
    }
  }
}
function ponPNR(F, de) { const p = F.children.find(n => n.name.startsWith('Barra PNR')), q = N(de).children.find(n => n.name.startsWith('Barra PNR')).clone(); F.insertChild(F.children.indexOf(p), q); q.x = p.x; q.y = p.y; p.remove(); return q; }
function margen(F, m, nota) { const p = F.children.find(n => n.name.startsWith('Barra PNR')); hijo(p, 'Batería restante').resize(Math.round(1856 * m / 100), 40); poner(p, 'Margen', 'Margen para volver ' + m + ' %' + (nota || '')); }
async function conPanel(c, nombre, al) { // copia de F07b (mapa en el centro y panel a la derecha) sin la alarma de batería
  const F = (await clon('F07b', c + ' · Vuelo · ' + nombre)), d = F.findOne(n => n.name === 'Dato Batería'); d.fills = [pinta('Fondo')]; textos(d).forEach((t, i) => { t.fills = [pinta(i ? 'Texto' : 'Texto secundario')]; t.fontSize = i ? t.fontSize : 18; }); dato(F, 'Batería', '64 %', 'Batería (14 min)');
  ponPNR(F, 'F07a'); bandaAl(F, al); const p = hijo(F, 'Panel de alarma'); p.children.slice().forEach(n => n.remove()); mando(F, 'Salir de hover', dis); mando(F, 'Volver a casa', sec, 'Volver a casa'); mando(F, 'Aterrizar ya', sec); return [F, p];
}
function paso(p, n, titulo) { txt(p, n, 16, 16, 18, false, 'Texto secundario'); txt(p, titulo, 16, 44, 30, true); }
function lineas(p, y, l) { for (const s of l) { const b = s[0] === '*'; y += txt(p, b ? s.slice(1) : s, 16, y, 22, b, 'Texto', 440).height + 16; } return y; }
function opciones(p, l, k) { l.forEach((q, i) => { const on = i === k, o = caja(p, 'Opción ' + q[0], 16, 96 + i * 92, 440, 80, q[2] ? 'Panel' : 'Fondo', q[2] ? 'Borde' : 'Acento', on ? 5 : 2); if (q[2]) { txt(o, q[0], 16, 10, 22, true, 'Texto secundario'); txt(o, q[2], 16, 44, 18, false, 'Texto secundario'); return; } txt(o, q[0], 16, 10, 22, true); txt(o, q[1], 16, 44, 18, on, 'Texto secundario'); if (on) { const m = txt(o, '✓', 392, 0, 30, true, 'Acento'); m.name = 'Marca elegido'; centrarY(m, 80); } }); bot(sec, p, 16, 488, 152, 64, 'Volver'); bot(pri, p, 184, 488, 272, 64, 'Confirmar opción'); }
function confirmar(p, t, l) { paso(p, 'Paso 3 de 3', t); lineas(p, 116, l); bot(pri, p, 16, 360, 440, 72, 'Confirmar'); bot(sec, p, 16, 488, 212, 64, 'Cancelar'); }
function moverDron(F, x, y, lado) { // x, y: punto del mapa. Mueve el triángulo y su nombre
  const m = hijo(F, 'Mapa'), d = m.findOne(n => n.name === 'Dron'), t = textos(m).find(q => q.characters.startsWith('DRN-01')); if (!d || !t) { avisos.push('Sin dron en ' + F.name); return; } d.setPluginData('c', ''); d.x = x - d.width / 2; d.y = y - d.height / 2; t.x = x - t.width / 2; t.y = y - d.height / 2 - 28; if (lado) { t.x = x - t.width - 34; t.y = y - t.height / 2 - 4; }
}
// D10: ruta prevista (línea fina) y camino volado (línea gruesa y oscura). Los waypoints pasados van rellenos y el dron gira con el rumbo
const centro = n => [n.x + n.width / 2, n.y + n.height / 2], WPn = (F, i) => centro(hijo(hijo(F, 'Mapa'), 'WP ' + i)), medio = (a, b, k) => [a[0] + (b[0] - a[0]) * k, a[1] + (b[1] - a[1]) * k];
const rumboDe = (a, b) => (Math.round(Math.atan2(b[0] - a[0], a[1] - b[1]) * 180 / Math.PI) + 360) % 360;
function enTramo(F, i, k) { const p = medio(WPn(F, i), WPn(F, i + 1), k); moverDron(F, p[0], p[1], true); dato(F, 'Misión', 'WP ' + i + ' de 12'); }
function brujula(F, g) {
  const b = F.findOne(n => /^Brújula/.test(n.name)); if (!b) return; const tt = textos(b).filter(t => t.name !== 'Dato obsoleto'), c = tt.find(t => /°$/.test(t.characters)); c.characters = g + '°'; centrar(c, b.width);
  const a0 = Math.ceil((g - 65) / 30) * 30, L = { 0: 'N', 90: 'E', 180: 'S', 270: 'O' }; tt.filter(t => t !== c).forEach((t, i) => { const a = a0 + i * 30, x = b.width / 2 + (a - g) * 2.8, m = (a + 360) % 360; t.visible = x > 16 && x < b.width - 16; t.characters = L[m] || String(m); t.x = x - t.width / 2; const k = b.children.filter(n => /^marca/.test(n.name))[i]; if (k) { k.visible = t.visible; k.x = x - k.width / 2; } });
}
function trayectoria(F) {
  const m = hijo(F, 'Mapa'), d = m && hijo(m, 'Dron'), c = cod(F); if (!d || !hijo(m, 'WP 12')) return; borrar(hijo(m, 'Trayectoria volada')); borrar(hijo(m, 'Leyenda')); borrar(hijo(m, 'Punto de salida'));
  const g = d.getPluginData('c'), p = g ? g.split(',').map(Number) : centro(d), md = F.findOne(n => n.name === 'Dato Misión'), n = Number(textos(md)[1].characters.replace(/\D+(\d+) de.*/, '$1')), L = [centro(hijo(m, 'Casa'))]; for (let i = 1; i <= n; i++) L.push(WPn(F, i));
  let q = medio(WPn(F, 5), WPn(F, 6), 0.5), rumbo; const lejos = Math.hypot(p[0] - q[0], p[1] - q[1]) > 24;
  if (n === 5 && lejos) { L.push(q); if (c === 'F07-07v') L.push(medio(q, p, 0.3), [p[0] + 14, p[1] + 60]); if (c === 'F07-06f') L.push([centro(hijo(m, 'P1'))[0] - 130, 420], WPn(F, 4)); if (c === 'F07-07f') L.push([q[0] + 34, q[1] + 116], [p[0] + 8, p[1] + 60]); } L.push(p); rumbo = rumboDe(L[L.length - 2], p);
  if (n === 5 && !lejos) { const D = /^F07e-P1/.test(c) ? 'P1' : /^F07e-C/.test(c) ? 'Casa' : c === 'F07e' ? 'P2' : ''; rumbo = D ? rumboDe(p, centro(hijo(m, D))) : 76; } if (/^F07-07f/.test(c)) rumbo = 76; if (/^F07-06d/.test(c)) rumbo = rumboDe(p, WPn(F, 4)); if (c === 'F07-06f') rumbo = rumboDe(WPn(F, 4), WPn(F, 5));
  const v = trazo(m, 'Trayectoria volada', 'M ' + L.map(z => Math.round(z[0]) + ' ' + Math.round(z[1])).join(' L '), 'Texto', 8); m.insertChild(m.children.indexOf(hijo(m, 'Ruta')) + 1, v); hijo(m, 'Ruta').strokeWeight = 3;
  for (let i = 1; i <= 12; i++) { const w = hijo(m, 'WP ' + i); w.fills = [pinta(i <= n ? 'Texto' : 'Fondo')]; textos(w).forEach(t => { t.fills = [pinta(i <= n ? 'Fondo' : 'Texto')]; }); }
  const a = rumbo * Math.PI / 180, pt = z => (p[0] + z[0] * Math.cos(a) - z[1] * Math.sin(a)).toFixed(1) + ' ' + (p[1] + z[0] * Math.sin(a) + z[1] * Math.cos(a)).toFixed(1), k = m.children.indexOf(d); borrar(d);
  const e = trazo(m, 'Dron', 'M ' + [[0, -24], [17, 18], [0, 9], [-17, 18]].map(pt).join(' L ') + ' Z', 'Fondo', 3, 'Acento'); m.insertChild(k, e); e.setPluginData('c', p[0] + ',' + p[1]); brujula(F, rumbo);
  const eg = hijo(m, 'Etiqueta geovalla'), l = caja(m, 'Leyenda', eg.x + eg.width + 8, eg.y, 250, 26, 'Fondo'); trazo(l, 'Muestra de la ruta', 'M 8 13 L 34 13', 'Acento', 3); txt(l, 'Prevista', 42, 2, 18); trazo(l, 'Muestra del camino', 'M 134 13 L 160 13', 'Texto', 8); txt(l, 'Volada', 168, 2, 18);
}
async function trayectorias() { for (const F of marcos()) if (/^F(07|13)/.test(cod(F))) { await respiro(cod(F)); trayectoria(F); } }
// D8: menú de demostración. Botón encima del vídeo, lejos de los mandos y sin colores de alarma. El menú ocupa el sitio del vídeo
const SITU = [['Todo normal', 'F07a'], ['Batería baja', 'F07-02'], ['La batería no alcanza para volver', 'F07-01'], ['Pérdida de enlace y recuperación', 'F07-03a'], ['Pérdida de GPS y recuperación', 'F07-04a'], ['Viento fuerte', 'F07-05'], ['Salida de la geovalla', 'F07-06a'], ['Fuera de la ruta', 'F07-07'], ['Altitud máxima superada', 'F07-08'], ['Viento fuerte y batería que no alcanza', 'F07b']];
const CORTO = ['', 'batería baja', 'batería insuficiente', 'sin enlace', 'sin GPS', 'viento fuerte', 'fuera de la geovalla', 'fuera de la ruta', 'altitud máxima', 'viento y batería'];
const EFECTO = ['Quita la alarma simulada', 'Alarma de prioridad media', 'Alarma de prioridad alta', 'Alarma de prioridad alta', 'Alarma de prioridad alta', 'Alarma de prioridad media', 'Alarma de prioridad alta', 'Alarma de prioridad baja', 'Alarma de prioridad media', 'Dos alarmas a la vez'];
const situacion = c => { const m = /^F07-0([1-8])/.exec(c); return c === 'F07-07f' || c === 'F07-06f' || c === 'F07-03c' ? 0 : m ? [0, 2, 1, 3, 4, 5, 6, 7, 8][Number(m[1])] : conBateria(c) || /^F07-2/.test(c) ? 9 : 0; };
// Vídeo, geovalla y panel: misma y y mismo alto en todos los marcos. Debajo del botón «Simulación» y del aviso
const ARRIBA = 376, ALTO = 568, ALINEA = /^(Vídeo|Sin señal|Panel|Alarmas activas|Diálogo de simulación)/;
function alinear(F) {
  const m = hijo(F, 'Mapa'), g = m.children.find(n => n.name.startsWith('Geovalla')), y = 378 - m.y, d = g.y === 218 ? 16 : -3; // con aviso, la entrega 4 baja los puntos 19 px
  for (const n of m.children) if (n.name === 'Etiqueta geovalla') n.y = y + 8; else if (n.name === 'Botones del mapa') n.y = y + 16; else if (n !== g && n.name !== 'Terreno (ilustración)') n.y += d;
  g.y = y; g.resize(g.width, ALTO); for (const n of F.children) if (ALINEA.test(n.name)) { n.y = 378; n.resize(n.width, ALTO); }
}
async function botonSimulacion() {
  const q = componente('Botón simulación', 392, 48), c = q.c; botSim = c;
  if (q.nuevo) { c.description = 'Solo para la demostración con el simulador. En un vuelo real no aparece'; c.fills = [pinta('Fondo')]; c.strokes = [pinta('Texto')]; c.strokeWeight = 2; c.dashPattern = [8, 6]; c.cornerRadius = 4; trazo(c, 'Icono simulación', 'M 18 13 L 34 24 L 18 35 Z', 'Texto', 3); centrarY(txt(c, 'Simular situación', 48, 0, 20, true), 48); }
  for (const F of marcos()) { await respiro(cod(F)); if (!/^F07/.test(cod(F)) || !hijo(F, 'Mapa') || hijo(F, 'Simulación')) continue; alinear(F); const a = hijo(F, 'Aviso'); if (a) { a.x = 280; a.y = 316; } const i = c.createInstance(); F.appendChild(i); i.name = 'Simulación'; i.x = 32; i.y = 320; }
}
function sinSimulacion(F) { if (!hijo(F, 'Simulación')) return; borrar(hijo(F, 'Simulación')); const a = hijo(F, 'Aviso'); if (a) a.x = 32; }
const COPIAS = []; // [copia, marco de origen]: la copia responde igual que su origen
async function menus() {
  cx = 0; cy = 33280; for (const q of [['F07b', 'F07-01', 'paso 1'], ['F07b2', 'F07-01r', 'reconocida']]) { const F = (await clon(q[0], q[1] + ' · Vuelo · ALM-01 La batería no alcanza, sola, ' + q[2])); borrar(hijo(F, 'Ver alarmas')); COPIAS.push([q[1], q[0]]); }
  for (const [i, q] of SITU.entries()) {
    const F = (await clon(q[1], 'F07-D' + i + ' · Vuelo · Simular situación · ' + (i ? 'en curso: ' + q[0] : 'todo normal'))); COPIAS.push(['F07-D' + i, q[1]]);
    // Diálogo centrado. El vídeo y el mapa siguen detrás. No tapa la banda, los datos ni los mandos: por eso no hay capa oscura
    const m = caja(F, 'Diálogo de simulación', 440, 376, 1040, 568, 'Fondo', 'Texto', 4); txt(m, 'Simular una situación', 32, 24, 28, true); txt(m, 'Sirve para probar las alarmas sin que ocurran de verdad. En un vuelo real no aparece.', 32, 66, 18, false, 'Texto secundario'); va(bot(sec, m, 868, 24, 140, 48, 'Cerrar'), ATRAS);
    SITU.map((z, k) => k).slice(1).concat([0]).forEach((k, j) => { const on = k === i, f = caja(m, 'Situación ' + SITU[k][0], 32 + (j % 2) * 496, 112 + Math.floor(j / 2) * 86, 480, 74, on ? 'Panel' : 'Fondo', on ? 'Acento' : 'Borde', on ? 3 : 1); marca(f, 16, 25, on); txt(f, SITU[k][0], 56, 12, 20, true); txt(f, EFECTO[k], 56, 42, 18, false, 'Texto secundario'); va(f, on ? ATRAS : SITU[k][1]); });
  }
  for (const F of marcos()) { const b = hijo(F, 'Simulación'); if (!b) continue; const k = situacion(cod(F)), k0 = Number(cod(F).slice(5)) || 0; if (/^F07-D/.test(cod(F))) { if (k0) textos(b)[0].characters = 'Simulando: ' + CORTO[k0]; va(b, ATRAS); } else { if (k) textos(b)[0].characters = 'Simulando: ' + CORTO[k]; va(b, 'F07-D' + k); } }
}
// La copia recibe las transiciones de los mismos elementos de su origen
async function copiarTransiciones() {
  for (const q of COPIAS) { const A = N(q[1]), B = N(q[0]);
    for (const n of A.findAll(z => z.reactions && z.reactions.length && !dentroDeInstancia(z))) { const ruta = []; for (let k = n; k !== A; k = k.parent) ruta.unshift([k.name, k.parent.children.filter(z => z.name === k.name).indexOf(k)]); if (/^(Vídeo|Simulación)/.test(ruta[0][0])) continue; let d = B; for (const z of ruta) d = d && d.children.filter(w => w.name === z[0])[z[1]]; if (d) await reaccion(d, n.reactions); } }
  await clic('F07-01', 'Reconocer', 'F07-01r');
}
function obsoleto(F, seg) {
  const h = F.findOne(n => n.name === 'Telemetría (sobre el mapa)');
  for (const d of h.findAll(n => n.name.startsWith('Dato ') || /^Brújula/.test(n.name))) { if (d.name === 'Dato Enlace') continue; d.fills = [pinta('Panel')]; textos(d).forEach(t => { t.fills = [pinta('Texto secundario')]; }); const o = txt(d, 'hace ' + seg + ' s', 12, 69, 16, true, 'Texto secundario'); o.name = 'Dato obsoleto'; }
  dato(F, 'Enlace', '0 %'); marcar(F, 'Enlace', 'Alta'); poner(F.children.find(n => n.name.startsWith('Barra PNR')), 'Margen', 'Margen para volver 26 % · hace ' + seg + ' s');
  const v = F.children.find(n => n.name.startsWith('Vídeo')), c = caja(F, 'Sin señal de vídeo', v.x, v.y, v.width, v.height, 'Relleno', 'Borde', 2), t = txt(c, 'Sin señal de vídeo', 0, 0, 24, true); centrar(t, v.width); centrarY(t, v.height); borrar(v);
  const e = textos(hijo(F, 'Mapa')).find(q => q.characters === 'DRN-01'); if (e) { const der = e.x + e.width; e.characters = 'DRN-01 · hace ' + seg + ' s'; e.x = der - e.width; }
  for (const m of ['Salir de hover', 'Volver a casa', 'Aterrizar ya']) mando(F, m, dis, (m === 'Salir de hover' ? 'Hover' : m) + '\n(sin enlace)');
}
// D13: la orden sale al lado de los mandos, que no cambian de sitio
function botonNueva() { // D14: «Nueva misión», también en Inicio
  for (const c of ['F02', 'F02-T', 'F02-A0', 'F02-A', 'F02-V', 'F02-M']) { const k = hijo(N(c), 'Misión activa'); if (hijo(k, 'Botón Nueva misión')) continue; const no = /-A0?$/.test(c), b = bot(no ? dis : sec, k, /-[VM]$/.test(c) ? 448 : 864, 256, 400, 72, 'Nueva misión' + (no ? '\n(dron en vuelo)' : '')); b.name = 'Botón Nueva misión'; if (!no && /-[VM]$/.test(c)) va(b, 'F03-N'); }
}
function volverRuta(F, comp, s) { const o = hijo(F, 'Orden y estado'); o.x = 1280; o.resize(608, 80); const b = bot(comp, F, 968, 976, 296, 80, s); b.name = 'Botón Volver a la ruta'; return b; }
async function vuelo() {
  cx = 0; cy = 19200; let r, F, p;
  F = (await clon('F07h', 'F07m · Vuelo · Modo manual al iniciar')); borrar(hijo(F, 'Aviso')); /* D19: lo dice el dato «Modo», destacado */ dato(F, 'Modo', 'MANUAL'); dato(F, 'Velocidad', '8,4 m/s'); enTramo(F, 1, 0.5); dato(F, 'Batería', '74 %', 'Batería (16 min)'); margen(F, 36); mando(F, 'Salir de hover', sec, 'Hover', 'Hover'); orden(F, 'Orden enviada: iniciar misión · 10:08', 'Estado: vuelo manual');
  // D10: el dron avanza por la ruta. En Figma son marcos seguidos
  for (const q of [[2, '72 %', 34, '8,1 m/s'], [3, '70 %', 32, '8,4 m/s'], [4, '67 %', 29, '8,2 m/s']]) { const G = (await clon('F07a', 'F07-R' + q[0] + ' · Vuelo · En movimiento, waypoint ' + q[0])); enTramo(G, q[0], 0.5); dato(G, 'Batería', q[1], 'Batería (15 min)'); margen(G, q[2]); dato(G, 'Velocidad', q[3]); }
  // Media y baja: sin panel. «Reconocer» va en la banda. Se resalta el mando que responde a la alarma
  const leve = async (n, pr, s, h, hr, d, val, responde, extra) => { for (const rec of [false, true]) {
    const G = (await clon('F07a', 'F07-' + n + (rec ? 'r' : '') + ' · Vuelo · ALM-' + n + ' ' + s.split(' · ')[0] + (rec ? ', reconocida' : ''))); bandaAl(G, { p: pr, s: s, h: h, rec: rec ? hr : null }); if (d) { dato(G, d, val); marcar(G, d, pr); } if (responde) mando(G, responde, pri); if (extra) extra(G); if (!rec) bot(sec, G, 1688, 80, 200, 56, 'Reconocer'); } };
  (await leve('02', 'Media', 'Batería baja · Valore terminar o volver', '10:36', '10:37', 'Batería', '48 %', 'Volver a casa', G => margen(G, 10)));
  (await leve('05', 'Media', 'Viento fuerte · Valore volver', '10:35', '10:36', null, '', 'Volver a casa', G => margen(G, 18, ' · recalculado por el viento')));
  (await leve('07', 'Baja', 'Fuera de la ruta · Vuelva a la ruta', '10:33', '10:34', 'Posición GPS', '39,47 N · 0,34 O', null, G => { moverDron(G, 1490, 436, true); volverRuta(G, pri, 'Volver a la ruta'); }));
  { const G = (await clon('F07-07r', 'F07-07v · Vuelo · ALM-07 Fuera de la ruta, volviendo')); moverDron(G, 1486, 372, true); tipo(hijo(G, 'Botón Volver a la ruta'), dis, 'Volver a la ruta\n(en curso)'); dato(G, 'Modo', 'GUIADO'); dato(G, 'Velocidad', '3,0 m/s'); orden(G, 'Orden enviada: volver a la ruta · 10:34', 'Estado: volviendo a la ruta');
    const H = (await clon('F07a', 'F07-07f · Vuelo · De nuevo en la ruta')); const p = medio(WPn(H, 5), WPn(H, 6), 0.69); moverDron(H, p[0], p[1], true); orden(H, 'Orden enviada: volver a la ruta · 10:34', 'Estado: de nuevo en la ruta · alarma cerrada 10:35'); }
  (await leve('08', 'Media', 'Altitud máxima superada · Descienda', '10:34', '10:35', 'Altitud', '124 m', null));
  // ALM-03 Sin enlace
  cx = 0; cy = 20480; const e3 = rec => ({ p: 'Alta', s: 'Sin enlace con el dron', h: '10:42', rec: rec ? '10:42' : null });
  r = (await conPanel('F07-03a', 'ALM-03 Sin enlace, paso 1', e3(0))); F = r[0]; p = r[1]; obsoleto(F, 4); dato(F, 'Modo', 'MANUAL'); dato(F, 'Velocidad', '8,4 m/s'); orden(F, 'Sin órdenes enviadas', 'Estado: sin confirmar'); paso(p, 'Paso 1 de 3', 'Sin enlace: 4 s'); bot(pri, p, 16, 136, 440, 96, 'Reconocer'); lineas(p, 256, ['*Última posición válida: 39,48 N · 0,34 O · 10:42', 'A los 10 s sin enlace, el dron vuelve solo a casa.']);
  r = (await conPanel('F07-03b', 'ALM-03 Sin enlace, paso 2', e3(1))); F = r[0]; p = r[1]; obsoleto(F, 12); dato(F, 'Modo', 'MANUAL'); dato(F, 'Velocidad', '8,4 m/s'); orden(F, 'Sin órdenes enviadas', 'Estado: sin confirmar · regreso a casa previsto'); paso(p, 'Paso 2 de 3', 'Sin enlace: 12 s'); const a = caja(p, 'Acción', 16, 96, 440, 104, 'Acento'); txt(a, 'ACCIÓN', 16, 14, 18, false, 'Fondo'); txt(a, 'Recuperar el enlace', 16, 44, 30, true, 'Fondo'); lineas(p, 224, ['*1. Revise la antena', '*2. Reduzca la distancia al dron', '*3. Tome la emisora', 'El dron ya debería volver solo a casa. Sin enlace no se puede confirmar.', 'Última posición válida: 39,48 N · 0,34 O · 10:42']);
  r = (await conPanel('F07-03c', 'ALM-03 Enlace recuperado, paso 3', null)); F = r[0]; p = r[1]; dato(F, 'Modo', 'GUIADO'); dato(F, 'Velocidad', '8,4 m/s'); mando(F, 'Salir de hover', sec, 'Hover', 'Hover'); orden(F, 'El dron vuelve solo por la protección a bordo', 'Estado: volviendo a casa'); paso(p, 'Paso 3 de 3', 'Enlace recuperado'); lineas(p, 100, ['El dron está volviendo solo a casa. Elija qué hacer.']); bot(pri, p, 16, 184, 440, 80, 'Seguir volviendo a casa'); bot(sec, p, 16, 280, 440, 80, 'Continuar el vuelo'); bot(sec, p, 16, 376, 440, 80, 'Aterrizar aquí');
  // ALM-04 Sin GPS
  cx = 0; cy = 21760; const e4 = rec => ({ p: 'Alta', s: 'Sin posición GPS', h: '10:42', rec: rec ? '10:43' : null });
  // Sin posición no se sabe la distancia a casa: tampoco el margen para volver
  const sinGPS = G => { const b = G.children.find(n => n.name.startsWith('Barra PNR')); hijo(b, 'Batería restante').visible = false; poner(b, 'Margen', 'Margen no disponible sin GPS'); dato(G, 'Posición GPS', 'Sin señal'); marcar(G, 'Posición GPS', 'Alta'); mando(G, 'Volver a casa', dis, 'Volver a casa\n(sin GPS)'); const e = textos(hijo(G, 'Mapa')).find(q => q.characters === 'DRN-01'); if (e) { const der = e.x + e.width; e.characters = 'Última posición'; e.x = der - e.width; } };
  const gps = async (c, nom, rec) => { const q = (await conPanel(c, 'ALM-04 Sin GPS, ' + nom, e4(rec))); sinGPS(q[0]); orden(q[0], 'Orden enviada: hover automático · 10:42', 'Estado: en hover, puede derivar'); return q[1]; };
  p = (await gps('F07-04a', 'paso 1', 0)); paso(p, 'Paso 1 de 3', 'Posición no fiable'); bot(pri, p, 16, 136, 440, 96, 'Reconocer'); lineas(p, 256, ['*El dron puede derivar: mírelo.', 'Sin GPS, «Volver a casa» no está disponible.']);
  const o4 = [['Aterrizar aquí', 'En la vertical del dron'], ['Pasar a manual', 'Pilota usted con la emisora']]; for (const k of [0, 1]) { p = (await gps('F07-04b' + (k ? 'M' : ''), 'paso 2' + (k ? ', manual' : ', aterrizar'), 1)); paso(p, 'Paso 2 de 3', 'Elegir qué hacer'); opciones(p, o4, k); }
  p = (await gps('F07-04c', 'confirmar aterrizaje', 1)); mando(N('F07-04c'), 'Aterrizar ya', dis, POR_CONFIRMAR); confirmar(p, 'Confirmar aterrizaje', ['*Destino: aquí', 'Distancia: 0 km, en la vertical', '*Batería actual: 64 %', 'Mire que no haya personas debajo.']); p = (await gps('F07-04cM', 'confirmar manual', 1)); confirmar(p, 'Confirmar modo manual', ['*El mando pasa a la emisora.', 'La estación sigue mostrando los datos y las alarmas.']);
  for (const q of [['F07-04d', 'F07e2-S', 'aterrizando'], ['F07-04e', 'F07e3-S', 'aterrizado']]) { F = (await clon(q[1], q[0] + ' · Vuelo · ALM-04 Sin GPS, ' + q[2])); bandaAl(F, e4(1)); sinGPS(F); poner(hijo(F, 'Panel de alarma'), 'Última posición', 'Última posición válida: 39,48 N · 0,34 O · 10:42'); poner(hijo(F, 'Panel de alarma'), 'Orden enviada', 'Orden enviada: aterrizar aquí · 10:44'); poner(hijo(F, 'Orden y estado'), 'Orden enviada', 'Orden enviada: aterrizar aquí · 10:44'); }
  F = (await clon('F07a', 'F07-04M · Vuelo · ALM-04 Sin GPS, modo manual')); bandaAl(F, e4(1)); sinGPS(F); orden(F, 'Orden enviada: pasar a manual · 10:44', 'Estado: vuelo manual');
  // ALM-06 Fuera de la zona permitida (en E3, «Dentro de zona prohibida»)
  cx = 0; cy = 23040; const e6 = rec => ({ p: 'Alta', s: 'Fuera de la zona permitida', h: '10:42', rec: rec ? '10:43' : null });
  const fuera = (G, lado) => { const m = hijo(G, 'Mapa'), g = m.children.find(n => n.name.startsWith('Geovalla')), e = hijo(m, 'Etiqueta geovalla'); if (!g) { avisos.push('Sin geovalla en ' + G.name); return; } if (e) { e.resize(300, 26); e.fills = [pinta('Alarma/Alta')]; const t = textos(e)[0]; t.characters = 'Fuera de la zona permitida'; t.fills = [pinta('Fondo')]; centrarY(t, 26); } g.strokes = [pinta('Alarma/Alta')]; g.strokeWeight = 8; g.dashPattern = [];
    const x = centro(hijo(m, 'P1'))[0] - 130; moverDron(G, x, 420); dato(G, 'Posición GPS', '39,48 N · 0,35 O'); marcar(G, 'Posición GPS', 'Alta'); const r = WPn(G, 4), v = trazo(m, 'Salida', 'M ' + (x + 22) + ' 420 L ' + r[0] + ' ' + r[1], 'Acento', 3); v.dashPattern = [8, 6]; };
  const zona = async (c, nom, rec) => { const q = (await conPanel(c, 'ALM-06 Fuera de la zona, ' + nom, e6(rec))); fuera(q[0]); return q; };
  p = (await zona('F07-06a', 'paso 1', 0))[1]; paso(p, 'Paso 1 de 3', 'Dron parado en hover'); bot(pri, p, 16, 136, 440, 96, 'Reconocer'); lineas(p, 256, ['*El dron ha salido de la geovalla.', 'Riesgo para otras personas e infracción.']);
  const o6 = [['Volver a la ruta', 'RECOMENDADO · al punto más cercano'], ['Volver a casa', 'La batería alcanza'], ['Aterrizar aquí', 'Fuera de la zona permitida'], ['Salir con la emisora', 'Pasa a modo manual']], S6 = ['', 'C', 'A', 'M'], n6 = ['volver a la ruta', 'volver a casa', 'aterrizar', 'manual'];
  for (const [k] of o6.entries()) { p = (await zona('F07-06b' + S6[k], 'paso 2, ' + n6[k], 1))[1]; paso(p, 'Paso 2 de 3 · dron en hover', 'Elegir la salida'); opciones(p, o6, k); }
  p = (await zona('F07-06bN', 'paso 2, una opción no viable', 1))[1]; paso(p, 'Paso 2 de 3 · dron en hover', 'Elegir la salida'); opciones(p, o6.map((q, i) => i === 1 ? [q[0], q[1], 'No disponible: la batería no alcanza'] : q), 0); mando(N('F07-06bN'), 'Volver a casa', dis, 'Volver a casa\n(no llega)');
  for (const [k, q] of [['Confirmar vuelta a la ruta', ['*Destino: el punto más cercano de la ruta', 'Distancia: 230 m (ejemplo)', 'Al llegar, la misión sigue.']], ['Confirmar vuelta a casa', ['*Destino: Casa', 'La misión queda interrumpida.']], ['Confirmar aterrizaje', ['*Destino: aquí, fuera de la zona permitida', 'Mire que no haya personas debajo.', 'La misión queda interrumpida.']], ['Confirmar modo manual', ['*El mando pasa a la emisora.', 'La alarma sigue hasta que el dron entre en la zona.']]].entries()) { p = (await zona('F07-06c' + S6[k], 'confirmar, ' + n6[k], 1))[1]; confirmar(p, q[0], q[1]); if (k === 2) mando(N('F07-06cA'), 'Aterrizar ya', dis, POR_CONFIRMAR); }
  for (const q of [['F07-06e', 'F07e2-S', 'aterrizando'], ['F07-06g', 'F07e3-S', 'aterrizado']]) { F = (await clon(q[1], q[0] + ' · Vuelo · ALM-06 Fuera de la zona, ' + q[2])); bandaAl(F, e6(1)); fuera(F); const w = hijo(F, 'Panel de alarma'); poner(w, 'Última posición', 'Última posición válida: 39,48 N · 0,35 O · 10:44'); poner(w, 'Orden enviada', 'Orden enviada: aterrizar aquí · 10:44'); poner(hijo(F, 'Orden y estado'), 'Orden enviada', 'Orden enviada: aterrizar aquí · 10:44'); }
  F = (await clon('F07-07f', 'F07-06f · Vuelo · Dentro de la zona y de nuevo en la ruta')); { const z = medio(WPn(F, 4), WPn(F, 5), 0.3); moverDron(F, z[0], z[1], true); const t = textos(hijo(F, 'Mapa')).find(q => q.characters === 'DRN-01'); t.x = z[0] + 30; t.y = z[1] + 4; } orden(F, 'Orden enviada: volver a la ruta · 10:44', 'Estado: de nuevo en la ruta · alarma cerrada 10:45');
  r = (await zona('F07-06d', 'volviendo', 1)); dato(r[0], 'Modo', 'GUIADO'); dato(r[0], 'Velocidad', '3,0 m/s'); orden(r[0], 'Orden enviada: volver a la ruta · 10:44', 'Estado: volviendo a la ruta'); mando(r[0], 'Salir de hover', sec, 'Hover', 'Hover'); txt(r[1], 'Volviendo a la ruta', 16, 24, 30, true); lineas(r[1], 96, ['*Estado confirmado: volviendo a la ruta', 'Orden enviada: volver a la ruta · 10:44', 'La alarma se cierra al entrar en la zona.']); bot(sec, r[1], 16, 472, 440, 72, 'Parar en hover');
  r = (await conPanel('F07-06M', 'ALM-06 Fuera de la zona, modo manual', e6(1))); F = r[0]; fuera(F); dato(F, 'Modo', 'MANUAL'); dato(F, 'Velocidad', '8,4 m/s'); orden(F, 'Orden enviada: pasar a manual · 10:44', 'Estado: vuelo manual'); mando(F, 'Salir de hover', sec, 'Hover', 'Hover'); txt(r[1], 'Pilote con la emisora', 16, 24, 30, true); lineas(r[1], 96, ['*Lleve el dron dentro de la geovalla.', 'La alarma se cierra al entrar en la zona.']);
  // Dos alarmas a la vez: «+1 alarma» abre la lista, sobre el vídeo. No tapa el mapa, el panel ni los mandos
  cx = 0; cy = 24320;
  for (const q of [['F07-2A', 'F07b', 'sin reconocer', 0], ['F07-2B', 'F07b2', 'una reconocida', 1], ['F07-2C', 'F07b2', 'las dos reconocidas', 2]]) {
    F = (await clon(q[1], q[0] + ' · Vuelo · Dos alarmas, ' + q[2])); borrar(hijo(F, 'Ver alarmas')); const v = F.children.find(n => n.name.startsWith('Vídeo')), l = caja(F, 'Alarmas activas', v.x, v.y, v.width, v.height, 'Fondo', 'Borde', 2); borrar(v); txt(l, 'Alarmas activas (2)', 16, 20, 30, true);
    [['Alta', 'La batería no alcanza para volver', '10:42', q[3] > 0 ? 'Reconocida 10:43' : 'Se reconoce en el panel'], ['Media', 'Viento fuerte', '10:41', q[3] === 2 ? 'Reconocida 10:44' : q[3] ? '' : 'Primero, la de prioridad alta']].forEach((z, i) => {
      const c = AL[z[0]], b = caja(l, 'Alarma ' + z[0], 16, 80 + i * 196, 456, 180, 'Panel'), e = caja(b, 'Prioridad', 0, 0, 456, 44, c[0]); trazo(e, 'Icono', escala(ICONO[z[0]], 1, 14, 10), null, 0, c[1]); centrarY(txt(e, z[0].toUpperCase() + ' · ' + z[2], 48, 0, 22, true, c[1]), 44); const t = txt(b, z[1], 16, 54, 30, true, 'Texto', 424); if (z[3]) txt(b, z[3], 16, 146, 20, false, 'Texto secundario'); else bot(pri, b, 16, 112, 212, 56, 'Reconocer'); });
    bot(sec, l, 16, 488, 212, 64, 'Cerrar');
  }
}

// ── Inspectora ──
async function inspectora() {
  let F, d;
  cx = 0; cy = 25600; // Planificar inspección
  const plan = async (c, nom, titulo, ruta) => {
    const G = (await pagNueva('F11a', c + ' · Planificar inspección · ' + nom, titulo))[0], p = caja(G, 'Plan', 32, 160, 760, 888, 'Panel'); mapaPlan(G, 808, 160, 1080, 888, ruta ? { ruta: 1, geo: 1, pae: 1 } : {});
    campo(p, 'Nombre *', MISION, 32, 48, 696); campo(p, 'Fecha *', '17-12-2026', 32, 256, 696); campo(p, 'Elementos a revisar', 'Línea de media tensión, 2 km', 32, 360, 696, 96); txt(p, 'Sector *', 32, 124, 18, false, 'Texto secundario');
    txt(p, 'Ruta *', 32, 484, 24, true); txt(p, ruta ? 'Con ruta · ' + META : 'Sin ruta. Vincule una o cree una nueva', 32, 520, 20, !!ruta); bot(sec, p, 32, 560, 340, 64, 'Vincular ruta'); bot(sec, p, 388, 560, 340, 64, ruta ? 'Editar ruta' : 'Crear ruta');
    txt(p, ruta ? 'Queda Pendiente. El piloto la ve como misión cuando le dé acceso' : 'Falta: ruta', 32, 756, 20, false, 'Texto secundario'); bot(sec, p, 32, 800, 212, 64, 'Cancelar'); bot(ruta ? pri : dis, p, 388, 800, 340, 64, 'Guardar'); await ponDesplegable(p, 'Sector', 32, 152); return G;
  };
  await plan('F12', 'nueva', 'Nueva inspección', 0); await plan('F12-R', 'con ruta', 'Nueva inspección', 1); await plan('F12-PE', 'abrir Peñaltar', 'Peñaltar · Pendiente', 1); await plan('F12-PA', 'abrir Peñaltar, con acceso dado', 'Peñaltar · Pendiente', 1);
  (await rutas('F12-V', 'Planificar inspección · vincular ruta', 'F12', 'Vincular ruta', 'Vincular', false, 'F12-VS', '', 'F12')); (await rutas('F12-VS', 'Planificar inspección · vincular ruta, elegida', 'F12', 'Vincular ruta', 'Vincular', true, 'F12-VS', 'F12-R', 'F12'));
  (await rutas('F12-PV', 'Planificar inspección · cambiar ruta', 'F12-PE', 'Vincular ruta', 'Vincular', false, 'F12-PVS', '', 'F12-PE')); (await rutas('F12-PVS', 'Planificar inspección · cambiar ruta, elegida', 'F12-PE', 'Vincular ruta', 'Vincular', true, 'F12-PVS', 'F12-PE', 'F12-PE'));
  cx = 0; cy = 26880; // Seguir vuelo: solo lectura
  const seguir = async (base, c, nom) => {
    const G = (await clon(base, c + ' · Seguir vuelo · ' + nom)), b = N('F11a').children.find(n => n.name === 'Barra de estado').clone(); borrar(barra(G)); G.appendChild(b); b.x = 0; b.y = 0; b.name = 'Barra de estado'; P(b, { 'Misión': 'Misión: ' + MISION }); navegador(G, 'Inspecciones'); sinSalir(G, false); borrar(hijo(G, 'Ver alarmas')); sinSimulacion(G);
    G.children.filter(n => n.name.startsWith('Mando ')).forEach(borrar); const o = hijo(G, 'Orden y estado'); o.x = 32; o.resize(1540, 80); textos(o)[1].characters = 'Solo lectura: el mando lo tiene Javier · Piloto'; bot(sec, G, 1588, 976, 300, 80, 'Volver a inspecciones', 20); return G;
  };
  (await seguir('F07-R3', 'F13-R3', 'en directo, waypoint 3')); (await seguir('F07-R4', 'F13-R4', 'en directo, waypoint 4')); (await seguir('F07a', 'F13', 'en directo'));
  F = (await seguir('F07b', 'F13-F', 'etiquetar hallazgo')); bandaAl(F, null); ponPNR(F, 'F07a'); d = F.findOne(n => n.name === 'Dato Batería'); d.fills = [pinta('Fondo')]; textos(d).forEach((t, i) => { t.fills = [pinta(i ? 'Texto' : 'Texto secundario')]; if (!i) t.fontSize = 18; }); dato(F, 'Batería', '64 %', 'Batería (14 min)'); orden(F, 'Orden enviada: hover · 10:30', 'Solo lectura: el mando lo tiene Javier · Piloto');
  const p = hijo(F, 'Panel de alarma'); p.name = 'Panel etiquetar'; p.children.slice().forEach(n => n.remove()); txt(p, 'Etiquetar hallazgo', 16, 14, 30, true); const f = caja(p, 'Foto', 16, 60, 440, 130, 'Relleno'); dibujoBloque(f, 440, 130, true); pie(f, 'Dibujo de ejemplo · 10:31 · 39,48 N · 0,34 O');
  [['Elemento', 'Bloque 4 · junta 4-5', 224], ['Descripción', 'Filtración nueva', 306]].forEach(q => { txt(p, q[0], 16, q[2] - 24, 18, false, 'Texto secundario'); const k = caja(p, 'Campo ' + q[0], 16, q[2], 440, 48, 'Fondo', 'Borde', 2); centrarY(txt(k, q[1], 16, 0, 20), 48); }); txt(p, 'Prioridad del hallazgo', 16, 366, 18, false, 'Texto secundario'); await selectorPrioridad(p, 16, 392, 'Alta'); bot(sec, p, 16, 488, 152, 64, 'Ahora no'); bot(pri, p, 184, 488, 272, 64, 'Guardar');
  F = (await seguir('F07i', 'F13-G', 'hallazgo guardado')); textos(hijo(F, 'Aviso'))[0].characters = 'Hallazgo guardado · 10:32'; F = (await seguir('F07-02', 'F13-A', 'con una alarma')); bandaAl(F, { p: 'Media', s: 'Batería baja · La atiende el piloto', h: '10:36' });
}
async function listasInspectora() {
  cx = 0; cy = 28160; // Inspecciones, trabajo pendiente e histórico de revisiones
  const L = { titulo: 'Inspecciones', cols: [56, 484, 796, 1000, 1264], heads: ['Inspección', 'Estado', 'Fecha', 'Sector', 'Pilotos con acceso'], boton: ['Nueva inspección', 'F12'] };
  const linea = (sel, otro) => ({ c: [LMT, 'Completada', '18-12-2026', 'Tramo 3', 'Javier'], sel: sel, ir: otro, acc: [['Dar acceso', '', 'completada'], ['Abrir', 'F14a']] }), nada = s => ['No hay inspecciones ' + s, 'Quite el filtro con «Todas» para ver las demás.'];
  // Cuatro momentos de la misma lista: solo el ejemplo, inspección guardada (N), acceso dado (d) y en vuelo (V)
  for (const M of [['F11a', 'F11-', '', 0], ['F11-N', 'F11-N', 'Pendiente', 'F12-PE', 'inspección guardada'], ['F11d', 'F11d-', 'Pendiente', 'F12-PA', 'acceso concedido'], ['F11-V', 'F11-V', 'En curso', 'F13-R3', 'misión en vuelo']]) {
    const T = M[0], q = M[1], cs = k => q + k, ley = M[4] ? M[4] + ', ' : '', fil = [['Todas', T], ['Pendiente', cs('P')], ['En curso', cs('E')], ['Completada', cs('C')]], elegida = M[3] ? cs('L') : 'F11a-S';
    const pen = (sel, otro) => ({ c: [MISION, M[2], '17-12-2026', 'Sector 1 (ejemplo)', T === 'F11-N' ? '—' : 'Javier, hasta 18-12 10:00'], sel: sel, ir: otro, acc: [['Dar acceso', 'F11b'], ['Abrir', M[3]]] });
    const uno = async (c, nombre, activo, filas, vac) => { const F = (await hoja(c, 'Inspecciones' + (nombre ? ' · ' + nombre : ''), 'F11a')); return lista(F, Object.assign({ activo: activo, filtros: fil, filas: filas, vacia: vac }, L)); };
    const F1 = await uno(T, M[4] || '', 'Todas', M[3] ? [pen(true, T), linea(false, elegida)] : [linea(false, elegida)]); if (T === 'F11-N') aviso(F1, 'Inspección guardada. Dé acceso a un piloto para que la vea como misión', 640, 88, 1248); if (T === 'F11d') aviso(F1, 'Acceso concedido. Javier ya ve «Peñaltar» en sus misiones, hasta el 18-12 10:00', 640, 88, 1248);
    await uno(elegida, ley + 'Línea MT elegida', 'Todas', M[3] ? [pen(false, T), linea(true, elegida)] : [linea(true, elegida)]);
    await uno(cs('P'), ley + 'filtro Pendiente', 'Pendiente', M[2] === 'Pendiente' ? [pen(true, cs('P'))] : [], nada('pendientes')); await uno(cs('E'), ley + 'filtro En curso', 'En curso', M[2] === 'En curso' ? [pen(true, cs('E'))] : [], nada('en curso'));
    await uno(cs('C'), ley + 'filtro Completada', 'Completada', [linea(false, cs('CS'))]); await uno(cs('CS'), ley + 'filtro Completada, elegida', 'Completada', [linea(true, cs('CS'))]);
  }
  await lista((await hoja('F11-0', 'Inspecciones · lista vacía', 'F11a')), Object.assign({ activo: 'Todas', apagados: true, filtros: [['Todas'], ['Pendiente'], ['En curso'], ['Completada']], filas: [], vacia: ['Todavía no hay inspecciones', 'Cree la primera con «Nueva inspección».'] }, L));
  // Detrás de «Dar acceso» está la inspección recién guardada
  for (const c of ['F11b', 'F11c']) await lista((await hoja(c, 'Dar acceso, paso ' + (c === 'F11b' ? 1 : 2), c)), Object.assign({ activo: 'Todas', filtros: [['Todas', 'F11-N'], ['Pendiente', 'F11-NP'], ['En curso', 'F11-NE'], ['Completada', 'F11-NC']], filas: [{ c: [MISION, 'Pendiente', '17-12-2026', 'Sector 1 (ejemplo)', '—'], sel: true, acc: [['Dar acceso', 'F11b'], ['Abrir', 'F12-PE']] }, linea(false)] }, L));
  const T10 = { titulo: 'Inicio', baja: -8, cols: [56, 796, 1264], heads: ['Trabajo pendiente', 'Estado', 'Qué falta'] }, f10 = sel => ({ c: [LMT, 'Completada', 'Hacer el informe'], sel: sel, ir: 'F10-S', acc: [['Abrir', 'F14a']] });
  T10.baja = -64; await lista((await hoja('F10', 'Inicio del inspector', 'F10')), Object.assign({ filas: [f10(false)] }, T10)); await lista((await hoja('F10-S', 'Inicio del inspector · trabajo elegido', 'F10')), Object.assign({ filas: [f10(true)] }, T10)); await lista((await hoja('F10-0', 'Inicio del inspector · sin trabajo pendiente', 'F10')), Object.assign({ filas: [], vacia: ['No tiene trabajo pendiente', 'Cree una inspección en «Inspecciones».'] }, T10));
  const R = { titulo: 'Histórico de revisiones', cols: [56, 484, 796, 1000, 1264], heads: ['Inspección', 'Estado', 'Fecha', 'Sector', 'Informe'] };
  for (const M of [['F16', 'F16-', 'Sin informe', ''], ['F16-E', 'F16-E', 'Linea_MT_tramo3.pdf', 'informe exportado, ']]) {
    const q = M[1], fil = [['Todas', M[0]], ['Pendiente', q + 'P'], ['Completada', q + 'C']], fr = (sel, otro) => ({ c: [LMT, 'Completada', '18-12-2026', 'Tramo 3', M[2]], sel: sel, ir: otro, acc: [['Abrir', 'F14a']] }), uno = async (c, nombre, activo, filas, vac) => lista((await hoja(c, 'Histórico de revisiones' + (nombre ? ' · ' + nombre.replace(/, $/, '') : ''), 'F16')), Object.assign({ activo: activo, filtros: fil, filas: filas, vacia: vac }, R));
    await uno(M[0], M[3], 'Todas', [fr(false, q + 'S')]); await uno(q + 'S', M[3] + 'elegida', 'Todas', [fr(true, q + 'S')]); await uno(q + 'P', M[3] + 'filtro Pendiente, vacío', 'Pendiente', [], ['No hay revisiones pendientes', 'Quite el filtro con «Todas» para ver las demás.']); await uno(q + 'C', M[3] + 'filtro Completada', 'Completada', [fr(false, q + 'CS')]); await uno(q + 'CS', M[3] + 'filtro Completada, elegida', 'Completada', [fr(true, q + 'CS')]);
  }
  await lista((await hoja('F16-0', 'Histórico de revisiones · lista vacía', 'F16')), Object.assign({ activo: 'Todas', apagados: true, filtros: [['Todas'], ['Pendiente'], ['Completada']], filas: [], vacia: ['Todavía no hay revisiones', 'Las inspecciones completadas salen aquí solas.'] }, R));
}
async function hallazgos() {
  let F;
  cx = 0; cy = 29440; // Los otros 11 hallazgos
  for (let n = 1; n <= 12; n++) { if (n === 4) continue;
    F = (await clon('F14c-T', 'F14c-' + n + ' · Hallazgo ' + n + ' (ejemplo)')); const an = F.findOne(q => q.name === 'Anillo de selección'), q = RUTA14[n - 1]; if (an) { an.x = q[0] - 30; an.y = q[1] - 30; } const w = hijo(F, 'Panel de detalle'); poner(w, 'Bloque 4', 'Hallazgo ' + n + ' (ejemplo)'); poner(w, 'Filtración nueva', 'Descripción de ejemplo'); poner(w, 'Hora:', 'Hora: 10:' + (20 + n * 2) + ' (ejemplo)');
    for (const z of ['Foto actual', 'Foto anterior']) { const g = hijo(w, z); if (g) { dibujoAislador(g, n); pie(g, z === 'Foto actual' ? 'Foto de ejemplo · 18-12-2026' : 'Foto de ejemplo · revisión anterior'); } } borrar(hijo(w, 'Selector de prioridad')); await selectorPrioridad(w, 284, 344, pr(n)); borrar(hijo(w, 'Botón Añadir foto')); if (n !== 12) await botonFoto(w, 16, 732); else { sinFoto(hijo(w, 'Foto actual')); va(bot(sec, w, 16, 732, 296, 56, 'Añadir foto'), 'F14g'); } }
  // D9: el mismo hallazgo abierto con un filtro puesto. El filtro no se pierde
  for (let n = 1; n <= 12; n++) { if (n === 4) continue; const q = pr(n); F = (await clon('F14c-' + n, 'F14p-' + n + ' · Hallazgo ' + n + ' (ejemplo), filtro ' + q)); const a = hijo(hijo(F, 'Mapa'), 'Anillo de selección'), m = hijo(N(MF[q]), 'Mapa').clone(), k = F.children.indexOf(hijo(F, 'Mapa')); m.appendChild(a); borrar(hijo(F, 'Mapa')); F.insertChild(k, m); F.children.filter(z => z.name.startsWith('Filtro ')).forEach(b => tipo(b, b.name.startsWith('Filtro ' + q) ? pri : sec)); if (n === 12) va(hijo(hijo(F, 'Panel de detalle'), 'Botón Añadir foto'), 'F14g'); }
}
async function informeYRegistro() {
  let F, d;
  cx = 0; cy = 30720; // Informe y diálogos
  for (const b of ['F15b', 'F15c']) { F = (await clon(b, b + '-K · Informe · elegir carpeta')); d = dialogo(F, 760, 440, 'Elegir carpeta'); ['/Informes', '/Informes/2026 (ejemplo)', '/Documentos (ejemplo)'].forEach((s, i) => { const r = caja(d, 'Carpeta ' + s, 32, 96 + i * 72, 696, 56, i ? 'Fondo' : 'Panel', i ? 'Borde' : 'Acento', i ? 2 : 4); centrarY(txt(r, s, 16, 0, 20, !i), 56); if (!i) centrarY(txt(r, '✓', 652, 0, 24, true, 'Acento'), 56); }); bot(sec, d, 32, 344, 212, 64, 'Cancelar'); bot(pri, d, 516, 344, 212, 64, 'Elegir'); }
  for (const q of [['F08', 'F08-X', 'piloto'], ['F08-I', 'F08-IX', 'inspectora']]) { F = (await clon(q[0], q[1] + ' · Registro exportado · ' + q[2])); d = dialogo(F, 760, 280, 'Registro exportado'); txt(d, '/Registros/Registro_17-12-2026.csv (ejemplo)', 32, 100, 22); bot(pri, d, 516, 184, 212, 64, 'Cerrar'); }
}
const pr = n => [2, 4, 7, 10].includes(n) ? 'Alta' : [1, 5, 8, 9, 12].includes(n) ? 'Media' : 'Baja', MF = { Alta: 'F14b', Media: 'F14b-M', Baja: 'F14b-B' };
// D5: fotos del disco. El diálogo es el del sistema: aquí solo se representa
function sinFoto(f) { f.children.slice().forEach(n => n.remove()); f.fills = [pinta('Relleno')]; const a = txt(f, 'Sin foto', 0, 66, 24, true), b = txt(f, 'Añada una del disco', 0, 104, 18); centrar(a, f.width); centrar(b, f.width); }
const FOTO = 'IMG_0412.jpg (ejemplo)', NOTA = 'notas.txt (ejemplo)';
// D9: las flechas del informe funcionan. Un componente con los 24 órdenes: lista y vista previa cambian a la vez
const HALL = ['Bloque 4 · junta 4-5 · filtración nueva', 'Hallazgo de prioridad alta 2 (ejemplo)', 'Hallazgo de prioridad alta 3 (ejemplo)', 'Hallazgo de prioridad alta 4 (ejemplo)'];
const ORD = []; for (let a = 1; a < 5; a++) for (let b = 1; b < 5; b++) for (let c = 1; c < 5; c++) if (a !== b && b !== c && a !== c) ORD.push('' + a + b + c + (10 - a - b - c));
// La cabecera del informe, con su mapa, es igual en los 24 órdenes: se queda en el marco y no se repite 24 veces
async function ponInforme(F, dos) {
  const nom = 'Informe con orden' + (dos ? ', dos fotos' : ''); if (hijo(F, nom)) return; const v0 = hijo(F, 'Vista previa del PDF'), ancho = v0.width;
  const s = await interactivo(nom, ORD, (c, e) => {
    c.resize(1856, 896); c.clipsContent = false; txt(c, 'Orden de los hallazgos', 936, 0, 24, true); const v = caja(c, 'Vista previa, hallazgos', 16, 328, ancho - 32, 540, 'Fondo'), en = [];
    for (let i = 0; i < 4; i++) {
      const h = Number(e[i]), r = caja(c, 'Hallazgo ' + (i + 1), 936, 56 + i * 96, 920, 80, 'Fondo', 'Borde', 1); centrarY(txt(r, (i + 1) + '. ' + HALL[h - 1], 24, 0, 20, true), 80);
      [['Subir', '▲', 776, i - 1], ['Bajar', '▼', 848, i]].forEach(q => { const no = q[3] < 0 || q[3] > 2, b = bot(no ? dis : sec, r, q[2], 12, 56, 56, q[1]); b.name = q[0]; if (!no) { const o = e.split(''), t = o[q[3]]; o[q[3]] = o[q[3] + 1]; o[q[3] + 1] = t; en.push([b, o.join('')]); } });
      if (i > 2) continue; const y = 8 + i * 176, par = dos && h === 1, f = caja(v, 'Foto ' + (i + 1), 16, y, par ? 116 : 240, 152, 'Relleno'); if (h === 1) dibujoBloque(f, f.width, 152, true); else dibujoAislador(f, h); if (par) dibujoBloque(caja(v, 'Foto ' + (i + 1) + ', segunda', 140, y, 116, 152, 'Relleno'), 174, 228, true);
      txt(v, HALL[h - 1], 280, y + 8, 20, true); txt(v, 'Coordenadas (ejemplo) · Prioridad alta · ' + (par ? '2 dibujos' : h === 1 ? 'Dibujo' : 'Foto') + ' de ejemplo', 280, y + 48, 18);
    } return en;
  }, 'Orden');
  v0.children.slice().forEach(n => { if (n.y > 320) n.remove(); });
  F.children.filter(n => (n.type === 'TEXT' && n.characters === 'Orden de los hallazgos') || /^(Hallazgo \d|Informe con orden)/.test(n.name)).forEach(borrar); const i = variante(s, '1234').createInstance(); F.appendChild(i); i.name = nom; i.x = 32; i.y = 160;
}
async function elegirArchivo(base, c, nombre, bien, mal, vuelta, A) {
  A = A || [FOTO, NOTA, 'Elegir foto', 'foto'];
  for (const k of mal ? ['', '-S', '-T'] : ['', '-S']) {
    const F = (await clon(base, c + k + ' · ' + nombre + (k === '-S' ? ', archivo elegido' : k ? ', archivo no válido elegido' : ''))), d = dialogo(F, 760, 400, A[2]);
    (mal ? [[A[0], '-S'], [A[1], '-T']] : [[A[0], '-S']]).forEach((q, i) => { const on = q[1] === k, r = caja(d, 'Archivo ' + q[0], 32, 100 + i * 80, 696, 64, on ? 'Panel' : 'Fondo', on ? 'Acento' : 'Borde', on ? 3 : 1); marca(r, 16, 20, on); centrarY(txt(r, q[0], 56, 0, 20, on), 64); va(r, c + q[1]); });
    va(bot(sec, d, 32, 304, 212, 64, 'Cancelar'), vuelta); const b = bot(k ? pri : dis, d, 516, 304, 212, 64, 'Abrir'); if (k) va(b, k === '-S' ? bien : mal, true); else txt(d, 'Falta: ' + A[3], 516, 276, 18, false, 'Texto secundario');
  }
}
function errorFoto(p, x, y) { mensajeError(p, 'Ese archivo no es una foto. Elija un JPG o un PNG.', x, y, 420, 52); }
async function fotos() {
  cx = 0; cy = 32000; const panel = F => hijo(F, 'Panel de detalle'); let F, w, f;
  for (const c of ['F14c', 'F14c-T']) va(hijo(panel(N(c)), 'Botón Añadir foto'), 'F14f'); for (const c of ['F14a', 'F14b', 'F14b-M', 'F14b-B']) va(hijo(panel(N(c)), 'Botón Nuevo hallazgo desde foto'), 'F14h');
  (await elegirArchivo('F14c-T', 'F14f', 'Añadir foto al bloque 4', 'F14c-F', 'F14c-X', 'F14c-T')); (await elegirArchivo('F14c-12', 'F14g', 'Añadir foto a un hallazgo sin foto', 'F14c-12F', '', 'F14c-12')); (await elegirArchivo('F14a', 'F14h', 'Nuevo hallazgo', 'F14n', 'F14a-X', 'F14a'));
  for (const k of [['F14c-F', 'foto añadida', 'Foto 2 de 2 · ' + FOTO], ['F14c-F1', 'foto anterior de las dos', 'Foto 1 de 2 · 18-12-2026']]) {
    F = (await clon('F14c-T', k[0] + ' · Hallazgo del bloque 4, ' + k[1])); w = panel(F); f = hijo(w, 'Foto actual'); const dos = k[0] === 'F14c-F'; if (dos) dibujoBloque(f, f.width * 1.5, f.height * 1.5, true, 1); pie(f, k[2]); va(hijo(w, 'Botón Añadir foto'), 'F14f');
    const a = bot(dos ? sec : dis, w, 24, 134, 48, 48, '‹'), b = bot(dos ? dis : sec, w, 318, 134, 48, 48, '›'); a.name = 'Foto anterior de la lista'; b.name = 'Foto siguiente de la lista'; va(dos ? a : b, dos ? 'F14c-F1' : 'F14c-F');
  }
  F = (await clon('F14c-T', 'F14c-X · Hallazgo del bloque 4, archivo no válido')); w = panel(F); va(hijo(w, 'Botón Añadir foto'), 'F14f'); errorFoto(w, 328, 734);
  F = (await clon('F14c-12', 'F14c-12F · Hallazgo 12 (ejemplo), foto añadida')); w = panel(F); dibujoAislador(hijo(w, 'Foto actual'), 12); hijo(w, 'Foto actual').children.filter(n => n.type === 'TEXT').forEach(borrar); pie(hijo(w, 'Foto actual'), 'Foto 1 de 1 · ' + FOTO); va(hijo(w, 'Botón Añadir foto'), 'F14g');
  F = (await clon('F14a', 'F14a-X · Revisar inspección, archivo no válido')); w = panel(F); errorFoto(w, 16, 744); va(hijo(w, 'Botón Nuevo hallazgo desde foto'), 'F14h');
  F = (await clon('F14a', 'F14n · Nuevo hallazgo desde foto')); F.children.filter(n => /^(Filtro |Subtítulo del filtro)/.test(n.name)).forEach(borrar); txt(F, 'Guarde o cancele el hallazgo nuevo para volver a los filtros', 32, 176, 20, false, 'Texto secundario'); w = panel(F); w.children.slice().forEach(n => n.remove()); txt(w, 'Nuevo hallazgo', 16, 16, 28, true); f = caja(w, 'Foto actual', 16, 64, 358, 202, 'Relleno'); dibujoAislador(f, 3); pie(f, FOTO);
  campo(w, 'Elemento *', 'Aislador 14 (ejemplo)', 16, 316, 732); campo(w, 'Descripción', 'Descripción de ejemplo', 16, 424, 732, 96); txt(w, 'Posición: 39,48 N · 0,34 O (de la foto)', 16, 548, 20, true); txt(w, 'Para cambiarla, pulse en el mapa', 16, 580, 18, false, 'Texto secundario'); txt(w, 'Prioridad del hallazgo *', 16, 632, 18, false, 'Texto secundario'); await selectorPrioridad(w, 16, 660, 'Baja'); va(bot(sec, w, 16, 808, 212, 72, 'Cancelar'), 'F14a'); va(bot(pri, w, 388, 808, 360, 72, 'Guardar'), 'F14n-G', true);
  F = (await clon('F14c-3', 'F14n-G · Hallazgo nuevo guardado')); w = panel(F); poner(w, 'Hallazgo 3', 'Aislador 14 (ejemplo)'); poner(w, 'Hora:', 'Hora: 10:33 (ejemplo)'); pie(hijo(w, 'Foto actual'), 'Foto 1 de 1 · ' + FOTO); sinFoto(hijo(w, 'Foto anterior')); { const g = hijo(w, 'Foto anterior'), t = textos(g); t[0].characters = 'Sin foto anterior'; centrar(t[0], g.width); t[1].remove(); }
  const m = hijo(F, 'Mapa'), k = m.findOne(n => n.name === 'Marcador 3').clone(), an = m.findOne(n => n.name === 'Anillo de selección'); m.appendChild(k); k.name = 'Marcador 13'; k.x = 700 - k.width / 2; k.y = 600 - k.height / 2; const t = textos(k)[0]; t.characters = '13'; centrar(t, k.width); if (an) { an.x = 700 - an.width / 2; an.y = 600 - an.height / 2; }
  for (const q of [['Filtro Todas (12)', 'Todas (13)'], ['Filtro Baja (3)', 'Baja (4)']]) P(hijo(F, q[0]), { Texto: q[1] });
  F = (await clon('F15a', 'F15a-F · Informe, paso 1: hallazgo con dos fotos')); await ponInforme(F, true);
}
// El signo ⌖ no está en Inter: sale con otra letra, muy fina. Se cambia por un icono con el peso de + y −
async function iconoCentrar() {
  const r = componente('Botón centrar mapa', 52, 52), c = r.c; centrarMapa = c;
  if (r.nuevo) {
    c.description = 'Centrar el mapa en el dron. Solo funciona en la aplicación'; c.fills = [pinta('Fondo')]; c.strokes = [pinta('Acento')]; c.strokeWeight = 2; c.cornerRadius = pri.cornerRadius === figma.mixed ? 4 : pri.cornerRadius;
    trazo(c, 'Icono centrar', 'M 35 26 C 35 31 31 35 26 35 C 21 35 17 31 17 26 C 17 21 21 17 26 17 C 31 17 35 21 35 26 Z M 26 12 L 26 20 M 26 32 L 26 40 M 12 26 L 20 26 M 32 26 L 40 26', 'Acento', 3);
  }
  for (const F of marcos()) if (await respiro(cod(F)) || true) for (const t of textos(F).filter(q => q.characters === '⌖')) {
    let b = t.parent; while (b !== F && b.type !== 'INSTANCE') b = b.parent; if (b === F) { avisos.push('⌖ sin botón en ' + F.name); continue; }
    const p = b.parent, i = c.createInstance(), k = p.children.indexOf(b); p.insertChild(k, i); i.x = b.x; i.y = b.y; i.name = 'Centrar mapa'; borrar(b);
  }
}
const POR_CONFIRMAR = 'Aterrizar ya\n(por confirmar)';
function ajustesE4() {
  // Mientras se confirma o se hace el aterrizaje, el mando se deshabilita y dice por qué
  for (const F of marcos()) if (/^F07(d-|e2-[AS])/.test(cod(F)) && F.children.some(n => n.name === 'Mando Aterrizar ya')) mando(F, 'Aterrizar ya', dis, /^F07d-/.test(cod(F)) ? POR_CONFIRMAR : 'Aterrizar ya\n(en curso)');
  for (const c of ['F08-A0', 'F08-A']) { const b = busca(c) && busca(c).findOne(n => n.name === 'Botón Exportar'); if (b) tipo(b, dis); }
}

// ───────── 4. Transiciones ─────────
const ir = d => ({ type: 'NODE', destinationId: N(d).id, navigation: 'NAVIGATE', transition: null, preserveScrollPosition: false }), ATRAS = { type: 'BACK' };
async function accion(n, a, donde) { if (!n) { avisos.push('Sin elemento: ' + donde); return; } try { await reaccion(mio(n), [{ trigger: { type: 'ON_CLICK' }, actions: [a] }]); } catch (e) { errores.push(donde + ': ' + motivo(e)); } }
function pulsables(F, s) { const r = []; for (const t of textos(F)) if (t.characters === s) { let p = t.parent; while (p && p !== F && p.type !== 'INSTANCE') p = p.parent; if (p && p !== F && p.visible) r.push(p); } return r; }
// Si hay un diálogo, sus botones ganan a los de la pantalla de debajo
async function clic(c, s, a) { try { await clicar(c, s, a); } catch (e) { errores.push(c + ' «' + s + '»: ' + motivo(e)); } }
async function clicar(c, s, a) { const F = N(c), D = hijo(F, 'Diálogo'), l = D && pulsables(D, s).length ? pulsables(D, s) : pulsables(F, s); if (!l.length) avisos.push('Sin elemento: ' + c + ' «' + s + '»'); for (const n of l) await accion(n, typeof a === 'string' ? ir(a) : a, c + ' «' + s + '»'); }
const enlaces = async (c, l) => { for (const q of l) await clic(c, q[0], q[1]); };
// Clic y, en los formularios, también la tecla Intro
async function conIntro(n, a) { const c = { trigger: { type: 'ON_CLICK' }, actions: [a] }; try { await reaccion(mio(n), [c, { trigger: { type: 'ON_KEY_DOWN', device: 'KEYBOARD', keyCodes: [13] }, actions: [a] }]); } catch (e) { avisos.push('Sin tecla Intro en ' + n.name + ': ' + motivo(e)); await accion(n, a, n.name); } }
async function espera(c, seg, d) { await reaccion(mio(N(c)), d ? [{ trigger: { type: 'AFTER_TIMEOUT', timeout: seg }, actions: [ir(d)] }] : []); }
async function limpiar(F) { // las copias no heredan transiciones: se ponen todas aquí. El vídeo y los desplegables conservan las suyas
  if (F.reactions.length) await reaccion(F, []); const ver = async n => { for (const h of n.children || []) { if (/^(Vídeo|Desplegable|Selector de prioridad|Guardar comentario|Añadir foto|Informe con orden)/.test(h.name)) continue; if (h.reactions && h.reactions.length) await reaccion(h, []); await ver(h); } }; await ver(F);
}
async function salidas(F, d) { const s = barra(F) && barra(F).findOne(n => n.name === 'Salir'); if (s && s.visible) await accion(s, ir(d), cod(F) + ' salir'); }
async function transiciones() {
  const RE = 'Registro de eventos', HV = 'Histórico de vuelos', HR = 'Histórico de revisiones', CA = 'Volver a casa', YA = 'Aterrizar ya';
  for (const c of nuevos) await limpiar(N(c));
  for (const F of marcos()) await salidas(F, 'F01');
  // Navegador de los marcos nuevos. «Primer uso» no tiene datos. La página actual vuelve a sí misma
  const alarma = /^F09-A0?S$/;
  for (const F of marcos()) {
    const c = cod(F), b = barra(F); if (!b || hijo(F, 'Diálogo') || alarma.test(c) || (!nuevos.includes(c) && !/^(F11d|F16-E)$/.test(c))) continue; const insp = textos(b).some(t => t.characters === 'Elena · Inspectora');
    const cero = insp ? /^(F10-0|F11-0|F16-0|F08-I0)/.test(c) : /^(F02-V|F03-0|F03-N|F07-0$|F08-0|F09-0)/.test(c), plan = /^(F02-M|F03-A|F03-C|F04|F05|F06|F07-0A)/.test(c);
    const ins = cero ? 'F11-0' : /^(F11-V|F13)/.test(c) ? 'F11-V' : /^(F11d|F12-PA)/.test(c) ? 'F11d' : /^(F11-N|F12-P)/.test(c) ? 'F11-N' : 'F11a', l = insp ? [['Inicio', cero ? 'F10-0' : 'F10'], ['Inspecciones', ins], [HR, cero ? 'F16-0' : /^F16-E/.test(c) ? 'F16-E' : 'F16'], [RE, cero ? 'F08-I0' : 'F08-I']] : [['Inicio', cero ? 'F02-V' : plan ? 'F02-M' : 'F02'], ['Vuelo', cero ? 'F07-0' : plan ? 'F07-0A' : 'F07a'], [RE, cero || plan ? 'F08-0' : 'F08'], [HV, cero || plan ? 'F09-0' : 'F09']];
    await enlaces(c, l.filter(q => !(q[0] === 'Vuelo' && /^F07(m|-\d\d|-2|-R|-D)/.test(c))));
  }
  for (const a of ['A0', 'A']) await enlaces('F09-' + a + 'S', [['Vuelo', { type: 'CLOSE' }], ['Inicio', cambia('F02-' + a)], [RE, cambia('F08-' + a)], [HV, cambia('F09-' + a)]]);
  for (const F of marcos()) if (/^F11d|^F12-PA/.test(cod(F))) await salidas(F, 'F01-A');
  // Destinos apuntados al dibujar
  for (const q of DEST) { const a = typeof q[1] === 'string' ? ir(q[1]) : typeof q[1] === 'function' ? q[1]() : q[1]; if (q[2]) await conIntro(q[0], a); else await accion(q[0], a, q[0].name); }
  for (const c of ['F02', 'F02-T']) await enlaces(c, [['Elegir misión', 'F03'], ['Nueva misión', 'F03-N']]);
  const herr = async (c, s, d) => accion(N(c).findOne(n => n.name === 'Herramienta ' + s), ir(d), c + ' ' + s), zonaMapa = async (c, d) => accion(hijo(hijo(N(c), 'Mapa'), 'Terreno (ilustración)'), ir(d), c + ' mapa');
  const E4 = ['F04', 'F04-R', 'F04-G', 'F04-E', 'F04-L', 'F04-A', 'F04-S', 'F04-M', 'F04-X'];
  for (const c of E4) { await enlaces(c, [['Cargar ruta', 'F04-C'], ['Volver', 'F03-A']]); if (c !== 'F04') await clic(c, 'Guardar como plantilla', 'F04-P'); if (!/-(M|X)$/.test(c)) await clic(c, 'Descargar mapa', 'F05'); if (/-(E|L|S|A)$/.test(c)) await clic(c, 'Comprobación prevuelo', 'F06-F'); }
  await zonaMapa('F04', 'F04-R'); await zonaMapa('F04-R', 'F04-R'); await zonaMapa('F04-G', 'F04-G'); await clic('F04-M', 'Comprobación prevuelo', 'F06'); await clic('F04-X', 'Comprobación prevuelo', 'F06-X');
  for (const c of E4.concat(['F04-W'])) { const lis = /-(E|L|S|A|M|X|W)$/.test(c); if (c !== 'F04-W') await herr(c, 'Waypoint', lis ? 'F04-W' : c === 'F04' ? 'F04-R' : 'F04-R'); await herr(c, 'Geovalla', 'F04-G'); await herr(c, 'Punto de emergencia', 'F04-E'); }
  const WPS = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12], fW = n => n === 9 ? 'F04-W' : 'F04-W' + n; for (const c of ['F04-R', 'F04-G', 'F04-E', 'F04-L', 'F04-A', 'F04-S', 'F04-M', 'F04-X'].concat(WPS.map(fW))) for (const n of WPS) if (fW(n) !== c) await accion(N(c).findOne(q => q.name === 'WP ' + n), ir(fW(n)), c + ' WP ' + n); for (const n of WPS) if (n !== 9) { await enlaces(fW(n), [['Aceptar', 'F04-M'], ['Borrar waypoint', 'F04-M']]); await herr(fW(n), 'Geovalla', 'F04-G'); await herr(fW(n), 'Punto de emergencia', 'F04-E'); }
  await enlaces('F04-W', [['Aceptar', 'F04-M'], ['Borrar waypoint', 'F04-M']]); await zonaMapa('F04-W', 'F04-X');
  await enlaces('F04-P', [['Guardar', 'F04-S'], ['Cancelar', ATRAS]]); for (const q of [['F04-I', 'F12-V', 'F12-R', 'F12'], ['F04-IE', 'F12-PV', 'F12-PE', 'F12-PE']]) { await enlaces(q[0], [['Cargar ruta', q[1]], ['Guardar ruta', q[2]], ['Volver al plan', q[3]]]); for (const s of ['Waypoint', 'Geovalla', 'Punto de emergencia']) await herr(q[0], s, q[0]); }
  await enlaces('F05', [['Descargar', 'F05-D'], ['Volver', 'F04-E']]); await clic('F05-D', 'Cancelar descarga', 'F05'); await espera('F05-D', 4, 'F05-T'); await clic('F05-T', 'Volver a la misión', 'F04-M');
  await enlaces('F06', [['Iniciar misión', 'F06-C'], ['Volver a editar la ruta', 'F04-M']]); await enlaces('F06-F', [['Descargar mapa', 'F05'], ['Volver a editar la ruta', 'F04-E']]); await clic('F06-X', 'Volver a editar la ruta', 'F04-X'); await enlaces('F06-C', [['Iniciar misión', 'F07m'], ['Cancelar', 'F06']]);
  // Vuelo
  for (const q of [['F07m', 'F07-R2'], ['F07-R2', 'F07-R3'], ['F07-R3', 'F07-R4'], ['F07-R4', 'F07a']]) { await espera(q[0], q[0] === 'F07m' ? 3 : 1.5, q[1]); if (q[0] !== 'F07m') await enlaces(q[0], [['Hover', 'F07h'], [CA, 'F07e-C'], [YA, 'F07d-S']]); } await enlaces('F07m', [['Hover', 'F07h'], [CA, 'F07e-C'], [YA, 'F07d-S']]);
  for (const n of ['02', '05', '07', '08']) for (const s of ['', 'r']) { const c = 'F07-' + n + s; await enlaces(c, [['Hover', 'F07h'], [CA, 'F07e-C'], [YA, 'F07d-S']]); if (!s) await clic(c, 'Reconocer', c + 'r'); }
  for (const c of ['F07-07', 'F07-07r']) await clic(c, 'Volver a la ruta', 'F07-07v'); for (const c of ['F07-07v', 'F07-07f']) await enlaces(c, [['Hover', 'F07h'], [CA, 'F07e-C'], [YA, 'F07d-S']]); await espera('F07-07v', 3, 'F07-07f'); await espera('F07-07f', 4, 'F07a');
  await clic('F07-03a', 'Reconocer', 'F07-03b'); await espera('F07-03b', 6, 'F07-03c'); await enlaces('F07-03c', [['Seguir volviendo a casa', 'F07e-C'], ['Continuar el vuelo', 'F07a'], ['Aterrizar aquí', 'F07d-S'], ['Hover', 'F07h2'], [CA, 'F07e-C'], [YA, 'F07d-S']]);
  for (const q of [['04', 'F07-04d']]) { const b = 'F07-' + q[0]; await clic(b + 'a', 'Reconocer', b + 'b'); for (const s of ['', 'M']) { const o = N(b + 'b' + s).findAll(n => n.type === 'FRAME' && n.name.startsWith('Opción ')); await accion(o[s ? 0 : 1], ir(b + 'b' + (s ? '' : 'M')), b + ' opción'); await enlaces(b + 'b' + s, [['Volver', b + 'a'], ['Confirmar opción', b + 'c' + s]]); await enlaces(b + 'c' + s, [['Confirmar', s ? b + 'M' : q[1]], ['Cancelar', b + 'b' + s]]); } }
  for (const c of ['F07-04a', 'F07-04b', 'F07-04bM', 'F07-04cM']) await clic(c, YA, 'F07-04c'); await clic('F07-06a', 'Reconocer', 'F07-06b');
  for (const s of ['', 'C', 'A', 'M', 'N']) { const o = N('F07-06b' + s).findAll(n => n.type === 'FRAME' && n.name.startsWith('Opción ')), k0 = s === 'N' ? '' : s; for (const z of [['Volver a la ruta', ''], ['Volver a casa', 'C'], ['Aterrizar aquí', 'A'], ['Salir con la emisora', 'M']]) if (z[1] !== k0 && !(s === 'N' && z[1] === 'C')) await accion(o.find(n => n.name === 'Opción ' + z[0]), ir('F07-06b' + z[1]), 'F07-06b' + s + ' opción'); await enlaces('F07-06b' + s, [['Volver', 'F07-06a'], ['Confirmar opción', 'F07-06c' + k0]]); }
  for (const z of [['', 'F07-06d'], ['C', 'F07e-C'], ['A', 'F07-06e'], ['M', 'F07-06M']]) await enlaces('F07-06c' + z[0], [['Confirmar', z[1]], ['Cancelar', 'F07-06b' + z[0]]]);
  await espera('F07-06e', 2.5, 'F07-06g'); await enlaces('F07-06e', [['Abortar y quedar en hover', 'F07-06b'], ['Hover', 'F07-06b']]); await clic('F07-06g', 'Terminar e ir a Inicio', 'F02-T'); await espera('F07-06f', 4, 'F07a'); await enlaces('F07-06f', [['Hover', 'F07h'], [CA, 'F07e-C'], [YA, 'F07d-S']]); await clic('F07-06bN', YA, 'F07-06cA'); await clic('F07-06cA', CA, 'F07-06cC');
  for (const c of ['F07-06a', 'F07-06b', 'F07-06bC', 'F07-06bA', 'F07-06bM', 'F07-06c', 'F07-06cC', 'F07-06cM', 'F07-06d', 'F07-06M']) await enlaces(c, [[CA, 'F07-06cC'], [YA, 'F07-06cA']]);
  await espera('F07-04d', 2.5, 'F07-04e'); await enlaces('F07-04d', [['Abortar y quedar en hover', 'F07-04b'], ['Hover', 'F07-04b']]); await clic('F07-04e', 'Terminar e ir a Inicio', 'F02-T'); await enlaces('F07-04M', [['Hover', 'F07-04b'], [YA, 'F07-04c']]);
  await espera('F07-06d', 4, 'F07-06f'); await enlaces('F07-06d', [['Parar en hover', 'F07-06b'], ['Hover', 'F07-06b']]); await espera('F07-06M', 5, 'F07a'); await clic('F07-06M', 'Hover', 'F07-06b');
  for (const F of marcos()) if (hijo(F, 'Ver alarmas')) await accion(hijo(F, 'Ver alarmas'), ir(/^F07b$|-A0S?$/.test(cod(F)) ? 'F07-2A' : 'F07-2B'), cod(F) + ' ver alarmas');
  await enlaces('F07-2A', [['Reconocer', 'F07b2'], ['Cerrar', ATRAS], [YA, 'F07d-A']]); await enlaces('F07-2B', [['Reconocer', 'F07-2C'], ['Cerrar', ATRAS], ['Elegir destino', 'F07c'], [YA, 'F07d-A']]); await enlaces('F07-2C', [['Cerrar', 'F07b2'], ['Elegir destino', 'F07c'], [YA, 'F07d-A']]);
  // Lo que en la entrega 4 llevaba a F00: la página actual vuelve a sí misma y un botón deshabilitado no hace nada
  const f0 = busca('F00'); if (f0) for (const F of marcos()) for (const n of F.findAll(q => q.reactions && q.reactions.some(r => (r.actions || []).some(a => a && a.destinationId === f0.id)))) { if (n.type === 'INSTANCE' && await n.getMainComponentAsync() === dis) await reaccion(n, []); else if (n.name.startsWith('Pestaña')) await reaccion(n, [{ trigger: { type: 'ON_CLICK' }, actions: [ir(cod(F))] }]); }
  // Inspectora
  await clic('F11b', 'Cancelar', 'F11-N');
  await enlaces('F12', [['Vincular ruta', 'F12-V'], ['Crear ruta', 'F04-I'], ['Cancelar', 'F11a']]); await enlaces('F12-R', [['Vincular ruta', 'F12-V'], ['Editar ruta', 'F04-I'], ['Cancelar', 'F11a'], ['Guardar', 'F11-N']]);
  for (const q of [['F12-PE', 'F11-N'], ['F12-PA', 'F11d']]) await enlaces(q[0], [['Vincular ruta', 'F12-PV'], ['Editar ruta', 'F04-IE'], ['Cancelar', q[1]], ['Guardar', q[1]]]);
  await espera('F13-R3', 1.5, 'F13-R4'); await espera('F13-R4', 1.5, 'F13'); await espera('F13', 5, 'F13-F'); for (const c of ['F13-R3', 'F13-R4', 'F13', 'F13-F', 'F13-G', 'F13-A']) await clic(c, 'Volver a inspecciones', 'F11-V'); await enlaces('F13-F', [['Guardar', 'F13-G'], ['Ahora no', 'F13-G']]); { const F = N('F13-F'), b = pulsables(F, 'Ahora no')[0]; if (b) await accion(b, ir('F13-A'), 'F13-F Ahora no'); } await espera('F13-A', 0, null);
  const F14 = [['Todas (12)', 'F14a'], ['Alta (4)', 'F14b'], ['Media (5)', 'F14b-M'], ['Baja (3)', 'F14b-B']];
  const NF = { Alta: 'Alta (4)', Media: 'Media (5)', Baja: 'Baja (3)' };
  for (const F of marcos().filter(n => /^F14/.test(n.name) && cod(n) !== 'F14n' && !hijo(n, 'Diálogo'))) {
    const c = cod(F), con = /^F14p/.test(c) ? pr(Number(c.slice(5))) : c === 'F14c' || c === 'F14b' ? 'Alta' : c === 'F14b-M' ? 'Media' : c === 'F14b-B' ? 'Baja' : '';
    for (let n = 1; n <= 12; n++) { const d = con ? (n === 4 ? 'F14c' : 'F14p-' + n) : n === 4 ? 'F14c-T' : 'F14c-' + n, k = F.findOne(q => q.name === 'Marcador ' + n); if (con && pr(n) !== con) { if (k.reactions.length) await reaccion(k, []); } else if (d !== c) await accion(k, ir(d), c + ' marcador ' + n); }
    if (/^F14(c-\d|c-F|c-X|n-G|a-X|p)/.test(c)) { for (const q of F14) if (NF[con] !== q[0]) await accion(hijo(F, 'Filtro ' + q[0]), ir(q[1]), c + ' ' + q[0]); await clic(c, 'Generar informe', /^F14c-F/.test(c) ? 'F15a-F' : 'F15a'); }
  }
  await enlaces('F15a-F', [['Pasar a firmar', 'F15b'], ['Volver a la revisión', 'F14c-F']]);
  for (const b of ['F15b', 'F15c']) { await clic(b, 'Cambiar', b + '-K'); await enlaces(b + '-K', [['Elegir', b], ['Cancelar', b]]); }
  // Registro e histórico
  await clic('F08', 'Exportar', 'F08-X'); await clic('F08-T', 'Exportar', 'F08-X'); await clic('F08-I', 'Exportar', 'F08-IX'); for (const c of ['F08-X', 'F08-IX']) await clic(c, 'Cerrar', ATRAS);
  await copiarTransiciones();
  const ini = [['CU1 · La batería no alcanza', 'F01'], ['CU2 · Hallazgo en vuelo, piloto', 'F07a'], ['CU2 · Hallazgo en vuelo, inspectora', 'F11-V'], ['CU3 y CU4 · Inspectora', 'F01-I'], ['Planificar una misión · primer uso', 'F02-V'], ['Inspectora · primer uso', 'F10-0'], ['Acceso caducado', 'F03-C'], ['El dron se mueve', 'F07m'], ['Simulación', 'F07-D0'], ['Abrir un vuelo del histórico', 'F09-S'], ['ALM-02 · Batería baja', 'F07-02'], ['ALM-03 · Sin enlace', 'F07-03a'], ['ALM-04 · Sin GPS', 'F07-04a'], ['ALM-05 · Viento fuerte', 'F07-05'], ['ALM-06 · Fuera de la zona', 'F07-06a'], ['ALM-06 · Una opción no viable', 'F07-06bN'], ['ALM-07 · Fuera de la ruta', 'F07-07'], ['ALM-08 · Altitud', 'F07-08']];
  pg.flowStartingPoints = ini.map(q => ({ nodeId: N(q[1]).id, name: q[0] }));
}

// ───────── 5. Comprobación ─────────
const lum = c => { const f = v => v <= 0.03928 ? v / 12.92 : Math.pow((v + 0.055) / 1.055, 2.4); return 0.2126 * f(c.r) + 0.7152 * f(c.g) + 0.0722 * f(c.b); };
const contraste = (a, b) => { const x = lum(a), y = lum(b); return (Math.max(x, y) + 0.05) / (Math.min(x, y) + 0.05); };
const visible = n => { for (let p = n; p && p.type !== 'PAGE'; p = p.parent) if (!p.visible) return false; return true; };
const solido = n => { if (!('fills' in n) || n.type === 'TEXT' || !Array.isArray(n.fills)) return null; const f = n.fills.filter(q => q.type === 'SOLID' && q.visible !== false && (q.opacity === undefined || q.opacity > 0.9)).pop(); return f ? f.color : null; };
const cajaDe = n => ({ x: n.absoluteTransform[0][2], y: n.absoluteTransform[1][2], w: n.width, h: n.height });
function fondoDe(t) { // color que hay detrás del centro del texto
  const c = cajaDe(t), px = c.x + c.w / 2, py = c.y + c.h / 2, arriba = (n) => { if (!n.visible) return null; const b = cajaDe(n); if (n.type === 'VECTOR' || px < b.x || px > b.x + b.w || py < b.y || py > b.y + b.h) return null; const hs = n.children || []; for (let i = hs.length - 1; i >= 0; i--) { const r = arriba(hs[i]); if (r) return r; } return solido(n); };
  for (let n = t; n.parent && n.parent.type !== 'PAGE'; n = n.parent) { const hs = n.parent.children; for (let i = hs.indexOf(n) - 1; i >= 0; i--) { const r = hs[i].type === 'TEXT' ? null : arriba(hs[i]); if (r) return r; } const s = solido(n.parent); if (s) return s; }
  return { r: 1, g: 1, b: 1 };
}
const ICONOS = /^(Icono|Flecha|Marco de la puerta|Hoja de la puerta|Tachado|Señal)/;
async function comprobar(h0) { let ya = 0;
  const L = [], ms = marcos(), porId = {}; ms.forEach(f => { porId[f.id] = f; }); const mudos = {}, figmaNo = {}, malos = [], aristas = {}; let trans = 0, ajenas = 0, aF00 = [];
  for (const F of ms) { await respiro(cod(F));
    const c = cod(F), enDialogo = hijo(F, 'Diálogo'); aristas[c] = [];
    for (const n of [F].concat(F.findAll(q => q.reactions && q.reactions.length))) for (const r of n.reactions) for (const a of r.actions || []) { if (!a) continue; trans++; if (a.type === 'NODE' && a.navigation !== 'CHANGE_TO') { const d = porId[a.destinationId]; if (!d) errores.push(c + ': transición a un marco que no está en esta página (' + n.name + ')'); else { aristas[c].push(cod(d)); if (cod(d) === 'F00') aF00.push(c); } } else if (a.type === 'NODE') { const d = await figma.getNodeByIdAsync(a.destinationId); if (!d || paginaDe(d) !== pg) errores.push(c + ': el componente ' + n.name + ' cambia a otra página'); } }
    for (const i of deTipo(F, 'INSTANCE')) {
      const m = await i.getMainComponentAsync(); if (!m || paginaDe(m) !== pg) { ajenas++; if (ajenas < 6) errores.push(c + ': «' + i.name + '» usa un componente de otra página'); continue; }
      if (!visible(i) || (m !== pri && m !== sec && m !== salir && m !== centrarMapa && m !== verAlarmas && m !== botSim) || (enDialogo && !dentro(i, enDialogo))) continue;
      let ok = i.reactions.length > 0 || i.findAll(n => n.reactions && n.reactions.length).length > 0; for (let p = i.parent; p && p !== F; p = p.parent) if (p.reactions && p.reactions.length) ok = true; if (ok) continue; let yo = false; for (let p = i; p && p !== F; p = p.parent) if (PROPIOS.has(p.id)) yo = true; if (yo) { ya++; continue; }
      const s = m === salir ? 'Salir' : m === centrarMapa ? 'Centrar mapa' : m === verAlarmas ? 'Ver alarmas' : m === botSim ? 'Simulación' : textos(i)[0].characters, k = /^([+−]|Centrar mapa|✓ .*)$/.test(s) || /^(Filtro|Herramienta|Zoom)/.test(i.name) && m === pri ? figmaNo : m === pri && /^(Piloto|Inspector|Alta|Media|Baja)$|\(\d+\)$/.test(s) ? figmaNo : mudos; (k[s] = k[s] || []).push(c);
    }
    // Iconos: contraste y grosor del trazo. El control del texto solo mira el color, no el grosor ni si la letra tiene el signo
    for (const n of F.findAll(q => ICONOS.test(q.name) && q.type !== 'TEXT' && visible(q))) {
      const pt = [].concat(n.strokes || [], n.fills || []).find(q => q.type === 'SOLID' && q.visible !== false), hay = n.strokes && n.strokes.length; let f = null; for (let p = n.parent; p && p !== pg && !f; p = p.parent) f = solido(p);
      if (pt) { const k = contraste(pt.color, f || { r: 1, g: 1, b: 1 }); if (k < 6.95) malos.push('Contraste ' + k.toFixed(1) + ': icono «' + n.name + '» en ' + c); } if (hay && n.strokeWeight < 2.5) malos.push('Trazo de ' + n.strokeWeight + ' px: icono «' + n.name + '» en ' + c);
    }
    for (const t of textos(F)) if (visible(t) && /[⌖▾✕]/.test(t.characters)) malos.push('Signo que no está en Inter: «' + t.characters + '» en ' + c);
    const ts = textos(F).filter(t => visible(t) && t.characters.trim());
    for (const t of ts) {
      const b = cajaDe(t), f = cajaDe(F), q = '«' + t.characters.slice(0, 32).replace(/\n/g, ' ') + '» en ' + c; let mapa = false; for (let p = t.parent; p && p !== F; p = p.parent) if (/^(Mapa|Vista previa)/.test(p.name)) mapa = true;
      if (b.x < f.x - 1 || b.y < f.y - 1 || b.x + b.w > f.x + 1921 || b.y + b.h > f.y + 1081) malos.push('Se sale del marco: ' + q); else if (t.parent !== F && t.parent.clipsContent !== false) { const p = cajaDe(t.parent); if (b.x < p.x - 1 || b.y < p.y - 1 || b.x + b.w > p.x + p.w + 1 || b.y + b.h > p.y + p.h + 1) malos.push('Se sale de su caja: ' + q); }
      if (typeof t.fontSize === 'number' && t.fontSize < 16 && !mapa) malos.push('Letra de ' + t.fontSize + ' px: ' + q);
      const tf = t.fills[0]; if (tf && tf.type === 'SOLID') { const k = contraste(tf.color, fondoDe(t)); if (k < 6.95) malos.push('Contraste ' + k.toFixed(1) + ': ' + q); }
      for (const u of t.parent.children) if (u !== t && visible(u) && (u.type === 'TEXT' && u.characters.trim() ? u.id > t.id : u.type === 'INSTANCE')) { const d = cajaDe(u); if (b.x < d.x + d.w - 2 && d.x < b.x + b.w - 2 && b.y < d.y + d.h - 3 && d.y < b.y + b.h - 3 && u.name !== 'Terreno (ilustración)') malos.push('Se solapan: ' + q + ' y «' + (u.type === 'TEXT' ? u.characters.slice(0, 24) : u.name) + '»'); }
    }
  }
  // En vuelo: vídeo, mapa y panel a la misma altura. La geovalla y el dron, dentro del mapa
  let nal = 0; const torcidos = []; for (const F of ms) { const m = hijo(F, 'Mapa'), g = /^F(07|13)/.test(cod(F)) && m && m.children.find(n => n.name.startsWith('Geovalla')); if (!g) continue; nal++;
    for (const n of F.children) if ((n === m || ALINEA.test(n.name)) && visible(n) && (Math.abs(n.y - ARRIBA) > 0.5 || Math.abs(n.height - ALTO) > 0.5)) torcidos.push(cod(F) + ' «' + n.name + '»');
    for (const n of m.children.filter(q => q !== g && /^(Dron|WP \d|Casa|P1|P2|Trayectoria)/.test(q.name)).concat([g])) if (n.x < 0 || n.y < 0 || n.x + n.width > m.width || n.y + n.height > m.height) torcidos.push(cod(F) + ' «' + n.name + '» sale del mapa');
    for (const n of m.children) if (/^(WP \d|Casa|P1|P2)/.test(n.name) && (n.x < g.x || n.y < g.y || n.x + n.width > g.x + g.width || n.y + n.height > g.y + g.height)) torcidos.push(cod(F) + ' «' + n.name + '» sale de la geovalla');
    for (const n of F.children) if (n !== m && /^(Vídeo|Sin señal|Panel|Alarmas activas)/.test(n.name) && n.x < m.x + m.width && m.x < n.x + n.width) torcidos.push(cod(F) + ' «' + n.name + '» encima del mapa'); }
  if (torcidos.length) errores.push('Vuelo mal colocado: ' + torcidos.join(', ')); L.push('Vídeo, mapa y panel alineados, y geovalla y dron dentro del mapa: ' + (torcidos.length ? 'NO, ' + torcidos.length + ' fallos' : 'sí, en los ' + nal + ' marcos de F07 y F13'));
  const sol = solapes(); if (sol.length) errores.push('Nodos de primer nivel que se tocan: ' + sol.length + '. ' + sol.slice(0, 12).join(', ')); else L.push('Primer nivel de la página: ' + pg.children.length + ' nodos, ninguno se toca con otro');
  const vis = {}, cola = pg.flowStartingPoints.map(q => cod(porId[q.nodeId])); cola.forEach(c => { vis[c] = 1; }); while (cola.length) for (const d of aristas[cola.shift()]) if (!vis[d]) { vis[d] = 1; cola.push(d); }
  const solos = ms.map(cod).filter(c => !vis[c]), h1 = huella(wire); if (h1 !== h0) errores.push('«Wireframes» HA CAMBIADO: antes ' + h0 + ', ahora ' + h1); else L.push('«Wireframes» no ha cambiado: ' + h1);
  const lista = o => Object.keys(o).map(k => '  «' + k + '»: ' + o[k].length + ' (' + o[k].slice(0, 6).join(', ') + (o[k].length > 6 ? '…' : '') + ')'), unicos = malos.filter((s, i) => malos.indexOf(s) === i);
  L.push('Marcos: ' + ms.length + ' (nuevos: ' + nuevos.length + ') · transiciones: ' + trans + ' · instancias de otra página: ' + ajenas); L.push('Llevan a F00: ' + (aF00.length ? aF00.join(', ') : 'ninguno')); L.push('Marcos a los que no se llega desde ningún inicio: ' + (solos.length ? solos.join(', ') : 'ninguno'));
  L.push('Botones que ya están en su pantalla (Figma no admite volver a la misma): ' + ya); L.push('Botones sin destino: ' + (Object.keys(mudos).length ? '' : 'ninguno')); L.push.apply(L, lista(mudos)); L.push('Sin destino a propósito (opción ya elegida y zoom, que solo funciona en la aplicación):'); L.push.apply(L, lista(figmaNo)); L.push('Texto, tamaño y contraste: ' + (unicos.length ? unicos.length + ' problemas' : 'sin problemas')); L.push.apply(L, unicos.slice(0, 60).map(s => '  ' + s)); return L;
}
const dentro = (n, p) => { for (; n; n = n.parent) if (n === p) return true; return false; };
// ───────── Fondo, márgenes y mapa (D18 y D19). Va al final, cuando ya están todos los marcos ─────────
const ALTO_BARRA = 88, esColor = (n, c) => { const f = Array.isArray(n.fills) && n.fills.length === 1 && n.fills[0]; if (!f || f.type !== 'SOLID') return false; const q = rgb(PAL[c]); return Math.abs(f.color.r - q.r) + Math.abs(f.color.g - q.g) + Math.abs(f.color.b - q.b) < 0.01; };
const abajo = n => n.y + n.height;
async function recolocar() {
  const bc = pg.children.find(n => n.type === 'COMPONENT' && n.name === 'Barra de estado'), ys = bc.children.map(n => [n, n.y]); if (bc.getPluginData('rec') !== '1') { bc.resize(1920, ALTO_BARRA); ys.forEach(q => { q[0].y = q[0].name === 'Línea' ? ALTO_BARRA - 1 : q[1] + 8; }); bc.setPluginData('rec', '1'); }
  for (const F of marcos()) {
    await respiro(cod(F)); const rec = F.getPluginData('rec'); if (rec === '1') continue; if (rec === 'a medias') { errores.push(cod(F) + ' se quedó a medias al cortarse Figma. Use «Empezar de nuevo»'); continue; } F.setPluginData('rec', 'a medias');
    F.fills = [pinta('Fondo de pantalla')]; const b = barra(F); if (b) { b.resize(1920, ALTO_BARRA); b.y = 0; }
    const banda = hijo(F, 'Banda de alarmas');
    for (const n of F.children) { // todo lo de la cabecera y la banda baja con ellas
      if (n === b || /^(Capa oscura|Diálogo)/.test(n.name)) continue; if (b && n.y < 72) n.y += 8; else if (banda && n.y < 144 && n.name !== 'Mapa') n.y += 16;
    }
    const m = hijo(F, 'Mapa');
    try { if (/^F(07|13)/.test(cod(F)) && m && m.children.some(n => n.name.startsWith('Geovalla'))) recVuelo(F, m); else if (b) recNormal(F, m, banda); } catch (e) { errores.push('Recolocar ' + cod(F) + ': ' + motivo(e)); }
    for (const n of F.children) { // tarjetas blancas sobre el fondo. La cabecera de las listas y la fila elegida se quedan en «Panel»
      if (n.type === 'FRAME' && esColor(n, 'Panel') && !/^(Cabecera|Fila|Capa|Diálogo)/.test(n.name)) { n.fills = [pinta('Fondo')]; if (!n.strokes.length) { n.strokes = [pinta('Borde')]; n.strokeWeight = 1; n.strokeAlign = 'INSIDE'; } }
      if (n.type === 'TEXT' && esColor(n, 'Texto secundario')) n.fills = [pinta('Texto')];
    }
    F.setPluginData('rec', '1');
  }
}
function recNormal(F, m, banda) {
  const ini = banda ? 160 : 72, L = F.children.filter(n => !/^(Barra de estado|Banda de alarmas|Capa oscura|Diálogo|Ver alarmas|Botón Reconocer|Cerrar sesión no disponible)/.test(n.name) && n.y >= (banda ? 144 : 72)); if (!L.length) return;
  const fin = Math.max.apply(null, L.map(abajo)); if (fin + 16 <= 1048) L.forEach(n => { n.y += 16; }); else L.filter(n => n.y < ini + 40).forEach(n => { n.y += 8; });
  // 24 px entre el mapa y el panel
  if (!m) return; const dx = m.x > 700 ? 8 : 0, der = F.children.some(n => n !== m && n.type !== 'TEXT' && n.x > m.x && Math.abs(n.x - m.x - m.width - 16) < 1 && n.y < abajo(m)), izq = m.x > 700; if (!der && !izq) return;
  const w = m.width - 8; m.children.filter(n => n.x > m.width - 90 && /^(Zoom|Botones|Centrar)/.test(n.name)).forEach(n => { n.x -= 8; }); m.resize(w, m.height); m.x += dx;
}
function recVuelo(F, m) {
  const c = cod(F), panel = F.children.find(n => /^Panel/.test(n.name)), sim = hijo(F, 'Simulación');
  // Telemetría: tarjetas sueltas, 12 px dentro del grupo y 42 entre grupos
  const T = hijo(F, 'Telemetría (sobre el mapa)'); T.y = 184; T.fills = []; T.strokes = []; T.clipsContent = false; let x = 0;
  for (const g of T.children) {
    g.fills = []; g.strokes = []; g.x = x; let q = 0;
    for (const d of g.children) { const ys = d.children.map(n => [n, n.y]); if (d.name === 'Dato Modo') d.resize(270, 100); else d.resize(d.width, 100); ys.forEach(z => { z[0].y = z[1] + 6; }); d.x = q; d.y = 0; q += d.width + 12; if (esColor(d, 'Fondo') || esColor(d, 'Panel')) { d.strokes = [pinta('Borde')]; d.strokeWeight = 2; } }
    g.resize(q - 12, 100); x += q - 12 + 42;
  }
  const md = F.findOne(n => n.name === 'Dato Modo'), tm = textos(md); if (tm[1].characters === 'MANUAL' && !textos(md).some(t => t.name === 'Dato obsoleto')) { md.fills = [pinta('Acento')]; md.strokes = []; tm.forEach(t => { t.fills = [pinta('Fondo')]; }); }
  // PNR: recuadro blanco con borde grueso y la palabra en un bloque oscuro. Sin batería para volver, en rojo
  const p = F.children.find(n => n.name.startsWith('Barra PNR')), W = sim ? 1440 : 1856, bt = hijo(p, 'Batería restante'), mk = hijo(p, 'Marca PNR'), tp = textos(p), t0 = tp.find(t => t.characters === 'PNR'), t1 = tp.find(t => t !== t0), falta = /^Faltan/.test(t1.characters), col = falta ? 'Alarma/Alta' : 'Barra', fr = bt.width / 1856;
  p.x = 32; p.y = 304; p.resize(W, 48); p.fills = [pinta('Fondo')]; p.strokes = [pinta(col)]; p.strokeWeight = falta ? 5 : 3; p.strokeAlign = 'INSIDE'; mk.x = 0; mk.y = 0; mk.resize(80, 48); mk.fills = [pinta(col)]; bt.x = 80; bt.y = 0; bt.resize(Math.max(1, (W - 80) * fr), 48); if (falta) bt.visible = false;
  t0.fontSize = 22; t0.fontName = { family: 'Inter', style: 'Semi Bold' }; t0.fills = [pinta('Fondo')]; t0.x = 40 - t0.width / 2; centrarY(t0, 48); const viejo = /hace \d+ s$/.test(t1.characters); t1.fontSize = 22; t1.fontName = { family: 'Inter', style: 'Semi Bold' }; t1.fills = [pinta(falta ? 'Alarma/Alta' : viejo ? 'Texto secundario' : 'Texto')]; t1.x = 100; centrarY(t1, 48); if (viejo) { p.fills = [pinta('Panel')]; bt.visible = false; }
  if (sim) { sim.x = 1496; sim.y = 304; }
  // Vídeo, mapa y panel
  for (const n of F.children) if (ALINEA.test(n.name)) { n.y = ARRIBA; n.resize(n.width, ALTO); }
  if (panel) { const ns = panel.children.map(n => [n, n.y]); panel.x = 1400; panel.resize(488, ALTO); ns.forEach(q => { q[0].x += 8; q[0].y = q[1] + (q[1] >= 470 ? -8 : 8); }); }
  recMapa(F, m, panel ? 832 : 820);
  const v = F.children.find(n => /^(Vídeo|Sin señal|Alarmas activas)/.test(n.name)), a = hijo(F, 'Aviso'); if (a && v) { a.x = v.x + 16; a.y = ARRIBA + 96; }
  // Mandos y estado
  for (const n of F.children) if (n.y === 976) n.y = 968;
  const o = hijo(F, 'Orden y estado'), to = textos(o); o.fills = [pinta('Fondo')]; o.strokes = [pinta('Borde')]; o.strokeWeight = 1; to.forEach((t, i) => { if (/^Orden( enviada)?: —/.test(t.characters)) t.characters = 'Sin órdenes enviadas'; t.textAutoResize = 'WIDTH_AND_HEIGHT'; t.x = 20; t.y = i ? 44 : 12; if (t.width > o.width - 32) t.fontSize = 18; });
}
// D18: el mapa llena su recuadro. La geovalla es más pequeña, rodea ruta, casa, P1 y P2, y deja sitio para ver el dron si sale
const GX = 120, GY = 60, KM = 0.86, HOLGURA = 52;
function recMapa(F, m, W) {
  const g = m.children.find(n => n.name.startsWith('Geovalla')), X = m.x + g.x, pts = ['Casa', 'P1', 'P2'].map(s => centro(hijo(m, s))); for (let i = 1; i <= 12; i++) pts.push(WPn(F, i));
  const mx = Math.min.apply(null, pts.map(q => q[0])), my = Math.min.apply(null, pts.map(q => q[1])), Mx = Math.max.apply(null, pts.map(q => q[0])), My = Math.max.apply(null, pts.map(q => q[1])), T = q => [GX + HOLGURA + (q[0] - mx) * KM, GY + HOLGURA + (q[1] - my) * KM];
  const d = hijo(m, 'Dron'), cd = d ? (d.getPluginData('c') ? d.getPluginData('c').split(',').map(Number) : centro(d)) : null, L = m.children.map(n => ({ n: n, x: n.x, y: n.y, w: n.width, h: n.height, c: centro(n) })), anclas = pts.slice(0, 3).concat(cd ? [cd] : []);
  m.x = X; m.y = ARRIBA; m.resize(W, ALTO); m.fills = [pinta('Mapa/Terreno')]; m.strokes = [pinta('Borde')]; m.strokeWeight = 2; m.strokeAlign = 'INSIDE'; m.clipsContent = true;
  for (const q of L) { const n = q.n;
    if (n === g) { g.x = GX; g.y = GY; g.resize((Mx - mx) * KM + 2 * HOLGURA, (My - my) * KM + 2 * HOLGURA + 26); }
    else if (/^Terreno/.test(n.name)) { n.x = -620; n.y = -140; }
    else if (n.name === 'Etiqueta geovalla') { n.x = GX; n.y = GY - 34; const t = textos(n)[0]; n.resize(t.width + 14, 26); } else if (n.name === 'Leyenda') { n.x = GX + 310; n.y = GY - 34; }
    else if (/^(Botones del mapa|Centrar mapa)/.test(n.name)) { n.x = W - 68; n.y = 16; }
    else if (n === d) { const z = T(cd); n.x = q.x + z[0] - cd[0]; n.y = q.y + z[1] - cd[1]; n.setPluginData('c', z.join(',')); }
    else if (/^Trayecto( |$)/.test(n.name) && /^F07e[23]/.test(cod(F))) n.remove(); // ya lo ha volado
    else if (n.type === 'VECTOR') { const z = T([q.x, q.y]); n.resize(Math.max(0.01, q.w * KM), Math.max(0.01, q.h * KM)); n.x = z[0]; n.y = z[1]; }
    else if (/^(WP \d+|Casa|P1|P2)$/.test(n.name)) { const z = T(q.c); n.x = z[0] - q.w / 2; n.y = z[1] - q.h / 2; }
    else { // etiqueta: se mueve con el punto al que acompaña. La del dron, siempre con el dron
      let k = anclas[0]; for (const e of anclas) if (Math.hypot(e[0] - q.c[0], e[1] - q.c[1]) < Math.hypot(k[0] - q.c[0], k[1] - q.c[1])) k = e; if (cd && n.type === 'TEXT' && /^(DRN|Última posición)/.test(n.characters)) k = cd; const z = T(k); n.x = Math.max(8, q.x + z[0] - k[0]); n.y = q.y + z[1] - k[1];
      if (k === cd && z[0] > GX + 500) { n.x = z[0] - 34 - q.w; n.y = z[1] + 2; } if (k === cd && cod(F) === 'F07-07v') n.x = z[0] + 26;
    }
  }
}
// ───────── Orden de la página: componentes a la izquierda, filas de marcos a la derecha y rótulos por encima ─────────
const ROTULOS = [[0, 'Índice e inicio'], [1280, 'Vuelo: recorrido principal'], [2560, 'Inspecciones y dar acceso'], [3840, 'Revisión e informe'], [6400, 'Vuelo: elegir y confirmar destino'], [7680, 'Vuelo: aterrizaje y final'], [8960, 'Inicio del piloto: otros estados'], [10240, 'Registro de eventos e históricos'], [11520, 'Revisión: filtros y hallazgo elegido'],
  [12800, 'Iniciar sesión e inicio del piloto'], [14080, 'Elegir y crear misión, vuelos y registro'], [15360, 'Preparar misión'], [16640, 'Mapas offline'], [17920, 'Comprobación prevuelo'], [19200, 'Vuelo: modo manual y alarmas de prioridad media y baja'], [20480, 'Vuelo: ALM-03 Sin enlace'], [21760, 'Vuelo: ALM-04 Sin GPS'], [23040, 'Vuelo: ALM-06 Fuera de la zona permitida'], [24320, 'Vuelo: dos alarmas a la vez'], [25600, 'Planificar inspección'], [26880, 'Seguir vuelo'], [28160, 'Inspecciones e histórico: filtros y acceso'], [29440, 'Hallazgos'], [30720, 'Informe y registro'], [32000, 'Fotos y hallazgo nuevo'], [33280, 'Simular situación']];
function ordenar() { // no se puede repetir: usa las filas de antes de ordenar
  if (pg.children.some(n => n.name === 'E5 rótulo')) return;
  for (const n of pg.children.filter(q => q.type === 'TEXT' && /^(Informe del plugin|Sin avisos)/.test(q.characters))) n.remove(); // informe de la entrega 4, copiado con la página
  const filas = {}; for (const F of marcos()) { const k = Math.round(F.y); (filas[k] = filas[k] || []).push(F); } let y = 0;
  for (const k of Object.keys(filas).map(Number).sort((a, b) => a - b)) {
    filas[k].sort((a, b) => a.x - b.x).forEach((F, i) => { F.x = i * 2120; F.y = y; }); const r = ROTULOS.find(q => q[0] === k); txt(pg, 'E5 · ' + (r ? r[1] : 'Otros marcos'), 0, y - 340, 96, true).name = 'E5 rótulo'; y += 1080 + 560;
  }
  y = 0; for (const n of pg.children.filter(q => !/^F\d/.test(q.name) && q.name !== 'E5 rótulo')) { n.x = -1200 - n.width; n.y = y; y += n.height + 160; }
}
// Cada nodo con 60 px de aire arriba: ahí escribe Figma el nombre del marco
function solapes() {
  const r = [], L = pg.children.filter(n => n.visible); for (let i = 0; i < L.length; i++) for (let j = i + 1; j < L.length; j++) { const a = L[i], b = L[j]; if (a.x < b.x + b.width && b.x < a.x + a.width && a.y - 60 < b.y + b.height && b.y - 60 < a.y + a.height) r.push('«' + a.name.slice(0, 30) + '» y «' + b.name.slice(0, 30) + '»'); } return r;
}

// ───────── Cambios del 2026-12-25 (fallos 65, 66, 68, 69, 70, 71 y 72) ─────────
// Van en una fase añadida al final: en una página ya terminada, «Continuar» hace solo esto. No rehace nada y no quita capas de los marcos que ya estaban: las mueve o les cambia el texto.
// Se puede repetir: cada cambio mira antes si ya está hecho
const FRANJA = 36;
function mueveA(p, n, x, y) { p.appendChild(n); n.x = x; n.y = y; return n; }
// Los nombres de las capas de la entrega 4 pueden no coincidir con su texto (F07c: el botón «Confirmar destino» conserva su nombre de antes). Se busca por el nombre y, si no, por el texto
const rotulo = n => { const t = textos(n)[0]; return t ? t.characters.replace(/^✓ /, '').split('\n')[0] : ''; };
const boton = (p, s) => p ? hijo(p, 'Botón ' + s) || p.children.find(n => n.type === 'INSTANCE' && rotulo(n) === s) : undefined;
// Un elemento que falla se apunta como aviso y no para la fase
async function intenta(donde, f) { try { return await f(); } catch (e) { avisos.push(donde + ': ' + motivo(e)); return null; } }
async function intentaTodo(F, l) { await respiro(cod(F)); for (const f of l) await intenta(cod(F) + ', ' + f.name, () => f(F)); }
// 65: la leyenda y el nombre de la geovalla, en una franja al pie del mapa
function franja(F) {
  const m = hijo(F, 'Mapa'); if (!m || hijo(m, 'Franja de leyenda')) return; const c = cod(F), g = m.children.find(n => n.name.startsWith('Geovalla')), plan = /^(F03-N|F04|F05|F12)/.test(c), vuela = /^(F07|F13|F09-V)/.test(c); if (!plan && !vuela) return;
  const H = m.height, sube = /^F(07|13)/.test(c) ? 26 : /^F0[45]/.test(c) ? 20 : 0, eg = hijo(m, 'Etiqueta geovalla'), ley = hijo(m, 'Leyenda'), ez = hijo(m, 'Etiqueta de la zona'), ay = hijo(m, 'Ayuda de la zona');
  if (sube) for (const n of m.children) if (!/^(Terreno|Botones del mapa|Zoom|Centrar|Herramienta|Botón|Etiqueta geovalla|Leyenda|Etiqueta de la zona|Ayuda)/.test(n.name)) { n.y -= sube; const p = n.getPluginData('c'); if (p) n.setPluginData('c', p.split(',').map((v, i) => Number(v) - (i ? sube : 0)).join(',')); }
  const f = caja(m, 'Franja de leyenda', 0, H - FRANJA, m.width, FRANJA, 'Fondo', 'Borde', 1); let x = 16;
  const texto = (s, col) => { const t = txt(f, s, x, 0, 18, false, col || 'Texto'); centrarY(t, FRANJA); x += t.width + 32; return t; };
  if (eg) { const t = textos(eg)[0], roja = esColor(eg, 'Alarma/Alta') || /^Fuera/.test(t.characters); mueveA(f, eg, roja ? 16 : 44, 5);
    if (roja) { eg.resize(t.width + 48, 26); t.x = 42; trazo(eg, 'Muestra de la geovalla', 'M 8 13 L 34 13', 'Fondo', 6); x = 16 + eg.width + 32; } else { eg.resize(t.width + 12, 26); const l = trazo(f, 'Muestra de la geovalla', 'M 16 18 L 42 18', 'Texto secundario', 4); l.dashPattern = [8, 5]; l.strokeCap = 'NONE'; x = 44 + eg.width + 26; } centrarY(t, 26);
  } else if (g) { const l = trazo(f, 'Muestra de la geovalla', 'M 16 18 L 42 18', 'Texto secundario', 4); l.dashPattern = [8, 5]; l.strokeCap = 'NONE'; x = 50; texto('Geovalla · zona permitida', 'Texto secundario'); } else texto('Sin geovalla', 'Texto secundario');
  if (ley) { mueveA(f, ley, x - 8, 5); ley.resize(250, 26); ley.children.forEach(n => { if (n.type === 'TEXT') centrarY(n, 26); else n.y = 13; }); x += 250 + 24; }
  if (ez) { mueveA(f, ez, x + 26, 2); ez.fills = []; ez.strokes = []; const t = textos(ez)[0]; t.characters = 'Zona que se descarga'; t.fills = [pinta('Texto')]; t.fontName = { family: 'Inter', style: 'Regular' }; t.x = 8; ez.resize(t.width + 16, 32); centrarY(t, 32); trazo(f, 'Muestra de la zona', 'M ' + x + ' 18 L ' + (x + 26) + ' 18', 'Acento', 4); }
  if (ay) { const t = textos(ay)[0]; t.characters = 'Arrastre las esquinas para cambiarla'; ay.fills = []; ay.strokes = []; t.fontSize = 18; t.x = 0; ay.resize(t.width, 32); centrarY(t, 32); mueveA(f, ay, m.width - 16 - t.width, 2); }
  const et = hijo(m, 'Etiqueta del cruce'); if (et && et.x + et.width > m.width - 8) et.x = m.width - 8 - et.width; // el rótulo cabe entero
}
// 69: un recuadro por grupo, con borde oscuro, como en la entrega 4
function telemetria(F) {
  const T = hijo(F, 'Telemetría (sobre el mapa)'); if (!T || T.y === 176) return; T.y = 176; T.resize(1856, 116); let x = 0;
  for (const g of T.children) {
    let q = 8; const L = g.children.slice(); g.fills = [pinta('Fondo')]; g.strokes = [pinta('Texto')]; g.strokeWeight = 2; g.strokeAlign = 'INSIDE'; g.clipsContent = false;
    L.forEach((d, i) => { if (/^Brújula/.test(d.name)) { const xs = d.children.map(n => [n, n.x]); d.resize(388, 100); xs.forEach(z => { if (z[0].name !== 'Dato obsoleto') z[0].x = z[1] - 6; }); textos(d).forEach(t => { if (t.x + t.width > 384 || t.x < 4) t.visible = false; }); /* una cifra cortada no se enseña */ }
      if (esColor(d, 'Fondo') || esColor(d, 'Panel')) d.strokes = []; d.x = q; d.y = 8; q += d.width + 12; if (i < L.length - 1) caja(g, 'Separador', q - 7, 20, 1, 76, 'Borde'); });
    g.resize(q - 4, 116); g.x = x; x += q - 4 + 24;
  }
}
// 66: huecos de 76 (hasta cuatro) o de 60 (cinco), con 16 entre ellos
function hueco(o, i, n) { const h = n > 4 ? 60 : 76, t = textos(o).filter(z => z.name !== 'Marca elegido'), v = textos(o).find(z => z.name === 'Marca elegido'); o.x = 24; o.y = 104 + i * (h + 16); o.resize(440, h); if (t.length > 1) { t[0].y = n > 4 ? 5 : 10; t[1].y = n > 4 ? 32 : 42; } else if (t.length) centrarY(t[0], h); if (v) centrarY(v, h); }
function noDisponibles(o, quien, porque) { const t = textos(o); o.name = 'No disponibles'; o.fills = []; o.strokes = []; t.forEach(z => { z.x = 0; z.fontSize = 18; z.fontName = { family: 'Inter', style: 'Regular' }; z.fills = [pinta('Texto secundario')]; }); t[0].characters = quien; t[1].characters = porque; }
function botonesOpciones(p) { for (const b of p.children.filter(n => n.type === 'INSTANCE' && /^(Volver|Confirmar (opción|destino))$/.test(rotulo(n)))) { b.y = 488; b.resize(b.width, 56); } }
function opcionesDe(F) {
  const p = hijo(F, 'Panel de alarma'), L = p ? p.children.filter(n => n.name.startsWith('Opción ')).sort((a, b) => a.y - b.y) : []; if (L.length) botonesOpciones(p); if (!L.length || hijo(p, 'No disponibles') || (L.length < 4 && Math.round(L[0].height) === 76)) return;
  if (/^F07c/.test(cod(F))) { const i = L.findIndex(o => /^Opción Casa/.test(o.name)), z = i < 0 ? null : L.splice(i, 1)[0]; if (z) { noDisponibles(z, 'No disponible: Casa', 'La batería no alcanza'); L.push(z); } else avisos.push('Sin la opción Casa en ' + F.name); }
  L.forEach((o, i) => hueco(o, i, L.length));
}
// l: [título, detalle, tipo]. tipo: '', 'rec', 'mas' (ver los demás), 'no' (texto) o 'gris' (ha dejado de ser viable). k: la elegida, o -1
function ponOpciones(F, l, k) {
  const p = hijo(F, 'Panel de alarma'); p.children.filter(n => /^(Opción |No disponibles)/.test(n.name)).forEach(borrar); // p es de una copia hecha en esta fase
  l.forEach((q, i) => { const on = i === k, z = q[2] || '', gris = z === 'gris', o = caja(p, 'Opción ' + q[0], 24, 0, 440, 76, gris ? 'Panel' : 'Fondo', gris ? 'Borde' : 'Acento', on ? 5 : 2);
    const a = txt(o, q[0], 16, 0, 22, true, gris ? 'Texto secundario' : z === 'mas' ? 'Acento' : 'Texto'); if (z === 'mas') centrar(a, 440); else txt(o, q[1], 16, 0, 18, z === 'rec', 'Texto secundario'); if (on) txt(o, '✓', 392, 0, 30, true, 'Acento').name = 'Marca elegido'; if (z === 'no') noDisponibles(o, q[0], q[1]); hueco(o, i, l.length); });
  if (k < 0) { const b = boton(p, 'Confirmar destino'); if (b) { tipo(b, dis, 'Confirmar destino\n(elija uno)'); textos(b)[0].fontSize = 18; } else avisos.push('Sin «Confirmar destino» en ' + F.name); } return p;
}
function etiquetaMapa(m, junto, s, y) { const w = hijo(m, junto), e = caja(m, 'Etiqueta ' + s, 0, 0, 10, 26, 'Fondo', 'Texto', 1), t = txt(e, s, 6, 2, 18, true); e.resize(t.width + 12, 26); e.x = w.x + 24 - e.width / 2; e.y = w.y + 56; return e; }
function puntoMapa(F, nom, x, y, s) { const m = hijo(F, 'Mapa'), q = hijo(m, 'P1').clone(); m.insertChild(m.children.indexOf(hijo(m, 'P2')) + 1, q); q.name = nom; q.x = x; q.y = y; const t = textos(q)[0]; t.characters = nom; t.x = 24 - t.width / 2; if (s) etiquetaMapa(m, nom, nom + ': ' + s); }
// 68: la banda dice qué botón pulsar. «Reconocer» es opcional si hay un mando para resolverla
const PIDE = [['Fuera de la ruta', 'Vuelva a la ruta', 'Pulse «Volver a la ruta»'], ['Batería baja', 'Valore terminar o volver', 'Termine pronto o pulse «Volver a casa»'], ['Viento fuerte', 'Valore volver', 'Valore «Volver a casa»'], ['Altitud máxima superada', 'Descienda', 'Descienda con la emisora']];
function bandaClara(F) {
  const b = hijo(F, 'Banda de alarmas'); if (!b || /^F13/.test(cod(F))) return; conOcultas(() => { for (const t of textos(b)) for (const q of PIDE) if (t.characters.startsWith(q[0] + ' · ' + q[1] + ' · ')) {
    t.characters = t.characters.replace(q[1], cod(F) === 'F07-07v' ? 'Volviendo a la ruta' : q[2]); const r = boton(F, 'Reconocer'); if (!r || q[0].startsWith('Altitud')) continue; const z = textos(r)[0]; P(r, { Texto: 'Reconocer\nopcional' }); r.name = 'Botón Reconocer'; z.fontSize = 18; if (z.setRangeFontSize) { z.setRangeFontSize(0, 9, 20); z.setRangeFontSize(10, 18, 16); } } });
}
// 70: las filas de alarma se pueden elegir
function filasAlarma(F) {
  const h = hijo(F, 'Cabecera'), L = F.children.filter(n => n.name.startsWith('Fila ')); if (!h || !L.length || textos(h)[0].x === 56) return 0; let n = 0, fin = 0;
  for (const r of [h].concat(L)) { const t = r.children.filter(z => z.type === 'TEXT'); t[0].x = 56; t[1].x = 180; if (r !== h) { fin = Math.max(fin, r.y + r.height); if (t[1].characters === 'Alarma') { marca(r, 16, 20, false); n++; } } }
  if (n) txt(F, 'Pulse una alarma para ver su detalle', 32, fin + 20, 20).name = 'Ayuda'; return n;
}
const FILA = 'Fila 10:42 Alarma';
function eligeAlarma(F) { const r = hijo(F, FILA); borrar(hijo(F, 'Ayuda')); borrar(hijo(r, 'Sin elegir')); r.fills = [pinta('Panel')]; r.strokes = [pinta('Acento')]; r.strokeWeight = 3; marca(r, 16, 20, true); r.children.filter(z => z.type === 'TEXT').forEach(z => { z.fontName = { family: 'Inter', style: 'Semi Bold' }; }); centrarY(txt(hijo(F, 'Cabecera'), 'Acciones', 1696, 0, 20, true), 56); return bot(pri, r, 1696, 8, 144, 48, 'Abrir', 18); }
function detalleAlarma(F, y0, y) { // la capa oscura no tapa la banda (E3, P08)
  const o = caja(F, 'Capa oscura', 0, y0, 1920, 1080 - y0, 'Barra'); o.fills = [pinta('Barra', 0.6)]; const d = caja(F, 'Diálogo', 480, y, 960, 672, 'Fondo', 'Borde', 2);
  const e = caja(d, 'Prioridad', 32, 32, 148, 48, 'Alarma/Alta'); trazo(e, 'Icono Alta', escala(ICONO.Alta, 1, 14, 12), null, 0, 'Fondo'); centrarY(txt(e, 'ALTA', 48, 0, 24, true, 'Fondo'), 48); txt(d, 'La batería no alcanza para volver', 196, 39, 28, true);
  [['Misión', MISION], ['Dron y piloto', 'DRN-01 · Javier'], ['Fecha y hora', '17-12-2026 · 10:42'], ['Posición', '39,48 N · 0,34 O'], ['Reconocida', '10:43 · Javier'], ['Resuelta', '10:47']].forEach((q, i) => { txt(d, q[0], 32, 112 + i * 36, 20, false, 'Texto secundario'); txt(d, q[1], 272, 112 + i * 36, 20, true); });
  caja(d, 'Línea', 32, 340, 896, 1, 'Borde'); txt(d, 'Qué significa', 32, 360, 22, true);
  [['Causa', 'Batería restante menor que la necesaria para volver'], ['Consecuencia', 'Aterrizaje lejos del piloto'], ['Qué hacer', 'Elija dónde aterrizar']].forEach((q, i) => { txt(d, q[0], 32, 400 + i * 56, 20, false, 'Texto secundario'); txt(d, q[1], 272, 400 + i * 56, 20, true, 'Texto', 656); }); return bot(pri, d, 716, 584, 212, 64, 'Cerrar');
}
// 71: «Abrir informe»
function abrirInforme(F, hay) {
  const r = F.children.find(n => n.name.startsWith('Fila ')), b = r && boton(r, 'Abrir'); if (!b) return; const h = textos(hijo(F, 'Cabecera')).find(t => t.characters === 'Acciones'); if (h) h.x = 1656;
  b.name = 'Botón Abrir informe'; b.resize(184, 48); b.x = 1656; if (hay) P(b, { Texto: 'Abrir informe' }); else { tipo(b, dis, 'Abrir informe\n(sin informe)'); textos(b)[0].fontSize = 16; txt(F, 'Esta inspección todavía no tiene informe. Se hace en «Inspecciones».', 32, r.y + 84, 20).name = 'Ayuda'; } return b;
}
// 72: registrarse, con la misma tarjeta que la entrada
function invitar(F) { const t = hijo(F, 'Tarjeta'); if (!t || boton(t, 'Registrarse')) return; t.resize(760, 472); t.y = 304; caja(t, 'Línea', 48, 336, 664, 1, 'Borde'); txt(t, '¿Todavía no tiene usuario?', 88, 380, 20); bot(sec, t, 432, 360, 240, 64, 'Registrarse'); }
async function registro(c, nombre, n, rol, usuario) {
  const F = await clon('F01', c + ' · ' + nombre); F.children.slice().forEach(borrar); const h = n === 1 ? 456 : 624, t = caja(F, 'Tarjeta', 580, (1080 - h) / 2, 760, h, 'Fondo', 'Borde', 2);
  enMedio(txt(t, 'Estación de tierra · Dron de inspección', 0, 40, 28, true), 760); enMedio(txt(t, 'Registrarse · paso ' + n + ' de 3', 0, 84, 20, false, 'Texto secundario'), 760); enMedio(txt(t, n === 1 ? '¿Qué rol va a tener?' : 'Se registra como ' + rol + (usuario ? ': ' + usuario : ''), 0, n === 1 ? 144 : 132, 24, true), 760); return t;
}
async function pasosRegistro() {
  let t = await registro('F01-R1', 'Registrarse · rol', 1), b; [['Piloto', 'Planifica y vuela misiones', 'F01-R2'], ['Inspector', 'Crea inspecciones y revisa hallazgos', 'F01-RI2']].forEach((q, i) => { bot(pri, t, 88 + i * 344, 200, 240, 64, q[0]); const d = txt(t, q[1], 0, 280, 18); d.x = 208 + i * 344 - d.width / 2; }); bot(sec, t, 48, 344, 212, 64, 'Atrás');
  const dos = async (c, nom, rol, v, mal) => { const u = await registro(c, nom, 2, rol), a = campo(u, 'Nombre *', v[0], 48, 228, 664), f = campo(u, 'Usuario * · sin espacios', v[1], 48, 364, 664); if (mal) { error(u, a, 'Ya hay alguien con ese nombre. Añada un apellido.'); error(u, f, 'Ese usuario ya existe. Elija otro.'); } bot(sec, u, 48, 500, 212, 64, 'Atrás'); bot(pri, u, 416, 500, 296, 64, 'Continuar'); return [a, f]; };
  const tres = async (c, nom, rol, v, mal) => { const u = await registro(c, nom, 3, rol, v), a = campo(u, 'Contraseña * · 8 caracteres como mínimo', mal ? '' : '••••••••', 48, 228, 664), f = campo(u, 'Repita la contraseña *', mal ? '' : '••••••••', 48, 364, 664); if (mal) { error(u, f, 'Las dos contraseñas no son iguales. Escríbalas otra vez.'); const w = txt(u, 'Falta: contraseña, repetir la contraseña', 0, 576, 18, false, 'Texto secundario'); w.x = 712 - w.width; } bot(sec, u, 48, 500, 212, 64, 'Atrás'); bot(mal ? dis : pri, u, 416, 500, 296, 64, 'Crear usuario'); return [a, f]; };
  const fin = async (c, base, nom, rol, v) => { const F = await clon(base, c + ' · ' + nom), u = textos(hijo(F, 'Tarjeta')).find(q => q.characters.startsWith('Entra como')); u.characters = 'Entra como ' + rol + ': ' + v; centrar(u, 760); aviso(F, 'Usuario creado. Escriba la contraseña para entrar.', 580, 204, 760); };
  const f1 = await dos('F01-R2', 'Registrarse · nombre y usuario, piloto', 'piloto', ['Marta', 'marta']), f2 = await dos('F01-R2X', 'Registrarse · nombre y usuario repetidos', 'piloto', ['Javier', 'javier'], true), g1 = await tres('F01-R3', 'Registrarse · contraseña, piloto', 'piloto', 'marta'), g2 = await tres('F01-R3X', 'Registrarse · contraseñas distintas', 'piloto', 'marta', true); await fin('F01-RF', 'F01-P', 'Usuario creado, piloto', 'piloto', 'marta');
  await dos('F01-RI2', 'Registrarse · nombre y usuario, inspector', 'inspector', ['Nuria', 'nuria']); await tres('F01-RI3', 'Registrarse · contraseña, inspector', 'inspector', 'nuria'); await fin('F01-RIF', 'F01-IP', 'Usuario creado, inspector', 'inspector', 'nuria');
  for (const c of ['F01-R1', 'F01-R2', 'F01-R2X', 'F01-R3', 'F01-R3X', 'F01-RF', 'F01-RI2', 'F01-RI3', 'F01-RIF']) await limpiar(N(c));
  for (const c of ['F01', 'F01-A']) await clic(c, 'Registrarse', 'F01-R1'); await enlaces('F01-R1', [['Piloto', 'F01-R2'], ['Inspector', 'F01-RI2'], ['Atrás', 'F01']]);
  await enlaces('F01-R2', [['Continuar', 'F01-R3'], ['Atrás', 'F01-R1']]); await enlaces('F01-R2X', [['Continuar', 'F01-R2X'], ['Atrás', 'F01-R1']]); await enlaces('F01-R3', [['Crear usuario', 'F01-RF'], ['Atrás', 'F01-R2']]); await enlaces('F01-R3X', [['Atrás', 'F01-R2']]); await enlaces('F01-RF', [['Entrar', 'F02-V'], ['Atrás', 'F01-U']]);
  await enlaces('F01-RI2', [['Continuar', 'F01-RI3'], ['Atrás', 'F01-R1']]); await enlaces('F01-RI3', [['Crear usuario', 'F01-RIF'], ['Atrás', 'F01-RI2']]); await enlaces('F01-RIF', [['Entrar', 'F10-0'], ['Atrás', 'F01-I']]);
  await accion(f1[1], ir('F01-R2X'), 'F01-R2 campo'); await accion(f2[1], ir('F01-R2'), 'F01-R2X campo'); await accion(g1[1], ir('F01-R3X'), 'F01-R3 campo'); await accion(g2[1], ir('F01-R3'), 'F01-R3X campo');
}
async function destinosNuevos() {
  const AQ = ['Aterrizar aquí', 'En la vertical del dron'], NO = ['No disponible: Casa', 'La batería no alcanza', 'no'], P2 = ['P2 · llega con 22 %', 'RECOMENDADO · a 0,6 km', 'rec'], P3 = ['P3 · llega con 18 %', 'a 0,8 km'], P1 = ['P1 · llega con 15 %', 'a 0,9 km'], P4 = ['P4 · llega con 9 %', 'a 1,1 km'];
  const copia = async (c, nom) => { const F = await clon('F07c', c + ' · Vuelo · Elegir destino: ' + nom); await limpiar(F); await enlaces(c, [['Volver', 'F07b2'], ['Volver a casa\n(no llega)', ATRAS]].slice(0, 1)); await clic(c, 'Aterrizar ya', 'F07d-A'); return F; }, op = (F, i) => hijo(F, 'Panel de alarma').children.filter(n => n.name.startsWith('Opción '))[i];
  let F; await intenta('F07c-5', async () => { F = await copia('F07c-5', 'cinco opciones'); puntoMapa(F, 'P3', 300, 330, '18 %'); ponOpciones(F, [P2, P3, P1, AQ, NO], 0); await clic('F07c-5', 'Confirmar destino', 'F07d'); });
  await intenta('F07c-6', async () => { F = await copia('F07c-6', 'seis opciones'); puntoMapa(F, 'P3', 300, 330, '18 %'); puntoMapa(F, 'P4', 520, 200, '9 %'); ponOpciones(F, [P2, P3, ['Ver otros 2 destinos', '', 'mas'], AQ, NO], 0); await clic('F07c-6', 'Confirmar destino', 'F07d'); });
  await intenta('F07c-6b', async () => { F = await copia('F07c-6b', 'seis opciones, segundo grupo'); puntoMapa(F, 'P3', 300, 330, '18 %'); puntoMapa(F, 'P4', 520, 200, '9 %'); ponOpciones(F, [P1, P4, ['Ver los primeros destinos', '', 'mas'], AQ, NO], -1); await accion(op(F, 2), ir('F07c-6'), 'F07c-6b'); await accion(op(N('F07c-6'), 2), ir('F07c-6b'), 'F07c-6'); });
  await intenta('F07c-G', async () => { F = await copia('F07c-G', 'sin GPS, solo aquí'); ponOpciones(F, [['Aterrizar aquí', 'Única opción · en la vertical del dron', 'rec'], ['No disponibles: P1, P2, P3 y Casa', 'Sin GPS', 'no']], 0); { const m = hijo(F, 'Mapa'); m.children.filter(n => /^Etiqueta (P\d|Casa)/.test(n.name)).forEach(borrar); puntoMapa(F, 'P3', 300, 330); } marcar(F, 'Posición GPS', 'Alta'); { const p = ponPNR(F, 'F07-04b'); p.y = 304; } mando(F, 'Volver a casa', dis, 'Volver a casa\n(sin GPS)'); textos(hijo(F, 'Simulación'))[0].characters = 'Simulando: sin GPS'; await clic('F07c-G', 'Confirmar destino', 'F07d-A'); });
  await intenta('F07c-N', async () => { F = await copia('F07c-N', 'la elegida deja de ser viable'); ponOpciones(F, [['P2 · no llega', 'No disponible: la batería no alcanza', 'gris'], P1, AQ, NO], -1); { const m = hijo(F, 'Mapa'); m.children.filter(n => /^Etiqueta P2/.test(n.name)).forEach(borrar); etiquetaMapa(m, 'P2', 'P2: no llega'); } await accion(op(F, 1), ir('F07c-P1'), 'F07c-N P1'); await accion(op(F, 2), ir('F07c-A'), 'F07c-N aquí'); });
  for (const c of ['F07c-5', 'F07c-6', 'F07c-6b', 'F07c-G', 'F07c-N']) await intenta(c, async () => { await conBarra(c, 'F02-A', 'F08-A', 'F09-A'); await accion(hijo(N(c), 'Ver alarmas'), ir('F07-2B'), c + ' ver alarmas'); const k = situacion('F07c'); await accion(hijo(N(c), 'Simulación'), ir('F07-D' + (k || '')), c + ' simulación'); });
}
async function conBarra(c, ini, reg, his) { const b = barra(N(c)); for (const q of [['Inicio', ini], ['Registro de eventos', reg], ['Histórico de vuelos', his]]) if (pulsables(N(c), q[0]).length) await clic(c, q[0], q[1]); }
async function cambios() {
  L = []; for (const F of marcos()) await intentaTodo(F, [franja, telemetria, opcionesDe, bandaClara].concat(/^F08/.test(cod(F)) ? [filasAlarma] : []));
  // «Batería baja» no se puede simular si la batería ya no alcanza
  for (const c of ['F07-D2', 'F07-D9']) await intenta(c, async () => { const f = hijo(hijo(N(c), 'Diálogo de simulación'), 'Situación Batería baja'), t = textos(f), k = hijo(f, 'Sin elegir'); f.fills = [pinta('Panel')]; t[0].fills = [pinta('Texto secundario')]; t[1].characters = 'No disponible: ya no alcanza para volver'; if (k) { k.fills = [pinta('Panel')]; k.strokes = [pinta('Borde')]; } await reaccion(f, []); });
  // Filas nuevas, debajo de la última
  const fila = s => { cx = 0; cy = Math.max.apply(null, marcos().map(abajo)) + 560; txt(pg, 'E5 · ' + s, 0, cy - 340, 96, true).name = 'E5 rótulo'; const r = pg.children[pg.children.length - 1]; r.setPluginData('e5', '1'); r.setPluginData('fase', String(nFase)); };
  fila('Registrarse'); for (const c of ['F01', 'F01-A']) await intenta(c, () => invitar(N(c))); await intenta('Registrarse', pasosRegistro);
  fila('Vuelo: elegir destino con más o menos opciones'); await destinosNuevos();
  fila('Detalle de una alarma e informe');
  for (const q of [['F08-T', 'F08-S', 'F08-D', 'piloto', 160, 284], ['F08-I', 'F08-IS', 'F08-ID', 'inspectora', 88, 248]]) await intenta(q[1], async () => {
    const S = await clon(q[0], q[1] + ' · Registro de eventos · alarma elegida, ' + q[3]); await limpiar(S); const b = eligeAlarma(S), D = await clon(q[1], q[2] + ' · Registro de eventos · detalle de la alarma, ' + q[3]); const c = detalleAlarma(D, q[4], q[5]); await accion(b, ir(q[2]), q[1]); await accion(c, ir(q[1]), q[2]);
    for (const n of marcos().filter(z => cod(z) === q[0] || (q[0] === 'F08-T' && /^F08-A0?$/.test(cod(z))))) { for (const h of [FILA, 'Fila 10:43 Alarma']) { const r = hijo(n, h); if (r) await accion(r, ir(q[1]), cod(n)); } } for (const n of ['F08-S', 'F08-IS'].filter(z => z === q[1])) await clic(n, 'Exportar', q[3] === 'piloto' ? 'F08-X' : 'F08-IX');
    const B = q[3] === 'piloto' ? [['Inicio', 'F02-T'], ['Histórico de vuelos', 'F09']] : [['Inicio', 'F10'], ['Inspecciones', 'F11a'], ['Histórico de revisiones', 'F16']]; await enlaces(q[1], B); await salidas(S, 'F01');
  });
  for (const c of ['F16-S', 'F16-CS']) await intenta(c, async () => { const b = abrirInforme(N(c), false); if (b) await reaccion(b, []); });
  const bs = []; for (const c of ['F16-ES', 'F16-ECS']) bs.push([c, await intenta(c, () => abrirInforme(N(c), true) || pulsables(N(c), 'Abrir informe')[0])]);
  await intenta('F16-V', async () => { const V = await clon('F16-ES', 'F16-V · Histórico de revisiones · informe en el visor del sistema (representación)'); await limpiar(V); const d = dialogo(V, 760, 280, 'Linea_MT_tramo3.pdf (ejemplo)'); txt(d, 'Se abre con el visor de PDF del sistema. La aplicación no cambia de pantalla. Este recuadro solo existe en Figma.', 32, 92, 20, false, 'Texto', 696); bot(pri, d, 516, 184, 212, 64, 'Cerrar'); await clic('F16-V', 'Cerrar', ATRAS); });
  await intenta('F16-F', async () => { const X = await clon('F16-ES', 'F16-F · Histórico de revisiones · el informe ya no está'); await limpiar(X); const d = dialogo(X, 760, 360, 'No se encuentra el informe'), a = txt(d, 'El archivo no está en /Informes/Linea_MT_tramo3.pdf. Puede que se haya movido o borrado.', 32, 92, 20, false, 'Texto', 696); txt(d, 'Para hacerlo otra vez, vaya a la inspección y pulse «Generar informe».', 32, 92 + a.height + 12, 20, false, 'Texto', 696); bot(sec, d, 32, 264, 212, 64, 'Cerrar'); bot(pri, d, 432, 264, 296, 64, 'Ir a la inspección'); await enlaces('F16-F', [['Cerrar', 'F16-ES'], ['Ir a la inspección', 'F14a']]); });
  for (const q of bs) await accion(q[1], ir('F16-V'), q[0]);
  // Inicios para poder ver los estados que en la aplicación dependen de los datos
  const ya = pg.flowStartingPoints.slice(); for (const q of [['Destino · cinco opciones', 'F07c-5'], ['Destino · seis opciones', 'F07c-6'], ['Destino · sin GPS', 'F07c-G'], ['Destino · la elegida deja de ser viable', 'F07c-N'], ['Informe que ya no está', 'F16-F']]) { const id = N(q[1]).id; if (!ya.some(z => z.nodeId === id)) ya.push({ nodeId: id, name: q[0] }); } pg.flowStartingPoints = ya.filter(z => pg.children.some(n => n.id === z.nodeId));
  L.push('Cambios del 25-12-2026 hechos: fallos 65, 66, 68, 69, 70, 71 y 72');
}

// ───────── Repaso con la Gestalt, 2026-12-25 (fallos 73 a 76) ─────────
// Otra fase al final. Igual que la anterior, se puede repetir sin duplicar nada
// 73: lo elegido lleva borde grueso y ✓. El relleno Acento queda para la acción principal
function elegir(b, apagado) { const t = textos(b)[0].characters; if (/^✓ /.test(t)) return; tipo(b, apagado ? dis : sec, '✓ ' + t); if (!apagado) b.strokeWeight = 5; }
async function elegidos(F) {
  const l = F.children.concat.apply(F.children, F.children.filter(n => /^(Mapa|Datos de la misión)$/.test(n.name)).map(n => n.children)).filter(n => n.type === 'INSTANCE' && /^(Filtro|Herramienta) /.test(n.name)); if (!l.length) return;
  const apagada = []; for (const b of l) { const m = await b.getMainComponentAsync(); if (m === pri) elegir(b); else if (m === dis) apagada.push(b); }
  if (apagada.length === l.length) elegir(apagada[0], true); // lista vacía: sigue elegido «Todas»
  for (const b of l) if (b.name === 'Herramienta Punto de emergencia') b.resize(296, 56);
  const o = ['Cargar archivo', 'Usar plantilla', 'Dibujar en el mapa'].map(q => l.find(b => b.name === 'Filtro ' + q)); if (o[0]) o.forEach((b, i) => { b.resize([216, 208, 240][i], 64); b.x = [32, 264, 488][i]; });
}
function anilloWaypoint(F) { // el waypoint elegido, con anillo como el hallazgo elegido
  const m = hijo(F, 'Mapa'), w = m && !hijo(m, 'Anillo de waypoint') && m.children.find(n => /^WP \d+$/.test(n.name) && n.width === 40); if (!w) return;
  const c = centro(w), t = textos(w)[0], a = caja(m, 'Anillo de waypoint', c[0] - 25, c[1] - 25, 50, 50, null, 'Acento', 4); a.cornerRadius = 25; w.resize(30, 30); w.x = c[0] - 15; w.y = c[1] - 15; w.cornerRadius = 15; w.fills = [pinta('Fondo')]; t.fills = [pinta('Acento')]; centrar(t, 30); centrarY(t, 30);
}
// 74: «Añadir foto» debajo de la foto actual
function fotoCerca(F) {
  const w = hijo(F, 'Panel de detalle'), b = w && (boton(w, 'Añadir foto') || hijo(w, 'Añadir foto')); if (!b || b.y === 286) return;
  const Y = { 296: 364, 344: 408, 356: 420, 416: 480, 448: 512, 496: 556, 524: 584, 660: 720 }; for (const n of w.children) if (Y[Math.round(n.y)]) n.y = Y[Math.round(n.y)];
  b.y = 286; if (b.name === 'Botón Añadir foto' && b.width < 400) b.resize(358, 56);
  const e = hijo(w, 'Error'); if (e) { e.x = 390; e.y = 286; const t = textos(e)[0]; t.resize(328, t.height); e.resize(358, 56); }
}
// 75: 40 entre un campo y el nombre del siguiente, como en F03-N
function aire(F) {
  const p = hijo(F, 'Plan'); if (!p || hijo(p, 'Campo Fecha').y === 312) return; const nom = s => textos(p).find(t => t.parent === p && t.characters === s), pon = (n, y) => { n.y = y; };
  pon(nom('Sector *'), 152); pon(hijo(p, 'Desplegable Sector'), 180); pon(nom('Fecha *'), 284); pon(hijo(p, 'Campo Fecha'), 312); pon(nom('Elementos a revisar'), 416); pon(hijo(p, 'Campo Elementos a revisar'), 444);
  const r = nom('Ruta *'); r.fontName = { family: 'Inter', style: 'Regular' }; r.fontSize = 18; r.fills = [pinta('Texto secundario')]; pon(r, 580); for (const t of textos(p)) if (t.parent === p && /^(Sin ruta|Con ruta)/.test(t.characters)) pon(t, 608); else if (t.parent === p && /^(Falta:|Queda Pendiente)/.test(t.characters)) pon(t, 764);
  for (const b of p.children) if (/^Botón (Vincular|Editar|Crear) ruta$/.test(b.name)) pon(b, 644);
}
// 76: la casa es un círculo con una H, encima de la ruta y debajo de los hallazgos
function casaH(m, c, d, gr, z) { const k = caja(m, 'Casa', c[0] - d / 2, c[1] - d / 2, d, d, 'Fondo', 'Texto', gr), t = txt(k, 'H', 0, 0, z, true), r = m.children.findIndex(n => /^Ruta/.test(n.name)); k.cornerRadius = d / 2; centrar(t, d); centrarY(t, d); m.insertChild(r + 1, k); return k; }
function casa(F) {
  if (!/^F1[45]/.test(cod(F))) return; const m = hijo(F, 'Mapa'), v = hijo(F, 'Vista previa del PDF'), q = v && hijo(v, 'Mapa pequeño');
  if (m) { const k = hijo(m, 'Casa'), t = m.children.find(n => n.type === 'TEXT' && n.characters === 'Casa'); if (k && k.width !== 48) { const c = centro(k); borrar(k); casaH(m, c, 48, 3, 22); } borrar(t); }
  if (q && !hijo(q, 'Casa')) { const r = q.children.find(n => /^Ruta/.test(n.name)); if (r) { const p = [r.x - 20, r.y + r.height + 12]; casaH(q, p, 24, 2, 16); const l = trazo(q, 'Salida de la casa', 'M ' + p[0] + ' ' + p[1] + ' L ' + r.x + ' ' + (r.y + r.height), 'Acento', r.strokeWeight); q.insertChild(q.children.indexOf(r), l); } else avisos.push('Sin ruta en el mapa del informe: ' + cod(F)); }
}
async function repaso() {
  L = []; const S = porNombre('Selector de prioridad'); if (S) for (const c of S.children) for (const b of c.children) if (b.type === 'INSTANCE' && (await b.getMainComponentAsync()) === pri) elegir(b);
  await intenta('Añadir foto', () => { const A = porNombre('Añadir foto'); if (A) for (const c of A.children) { const b = c.children.find(n => n.type === 'INSTANCE'), t = c.children.find(n => n.type === 'TEXT'); b.resize(358, 56); if (t) t.x = 374; } });
  for (const F of marcos()) await intentaTodo(F, [elegidos, anilloWaypoint, fotoCerca, aire, casa]);
  cx = 0; cy = Math.max.apply(null, marcos().map(abajo)) + 560; txt(pg, 'E5 · Nueva inspección: errores', 0, cy - 340, 96, true).name = 'E5 rótulo'; { const r = pg.children[pg.children.length - 1]; r.setPluginData('e5', '1'); r.setPluginData('fase', String(nFase)); }
  await intenta('F12-X', async () => { const X = await clon('F12-R', 'F12-X · Planificar inspección · errores'), p = hijo(X, 'Plan'), n = hijo(p, 'Campo Nombre'), f = hijo(p, 'Campo Fecha'); textos(n)[0].characters = LMT; textos(f)[0].characters = '32-13-2026'; error(p, n, 'Ya hay una inspección con ese nombre.'); error(p, f, 'Escriba la fecha como dd-mm-aaaa.');
  await reaccion(boton(p, 'Guardar'), []); PROPIOS.add(boton(p, 'Guardar').id); for (const k of ['Campo Nombre', 'Campo Fecha']) { await accion(hijo(p, k), ir('F12-R'), 'F12-X ' + k); await accion(hijo(hijo(N('F12-R'), 'Plan'), k), ir('F12-X'), 'F12-R ' + k); } });
  L.push('Repaso con la Gestalt del 25-12-2026 hecho: fallos 73, 74, 75 y 76');
}

// ───────── Cambios del 25-12, segundo repaso: fallos 77 a 82 ─────────
const textoDe = (p, re) => textos(p).find(t => t.parent === p && re.test(t.characters));
function sinRelleno(F) { // 77: «ACCIÓN» deja de parecer un botón
  const a = hijo(F, 'Panel de alarma') && hijo(hijo(F, 'Panel de alarma'), 'Acción'); if (!a) return;
  a.fills = []; const t = textos(a); t[0].x = t[1].x = 0; t[0].fills = [pinta('Texto secundario')]; t[1].fills = [pinta('Texto')];
}
function faltaEn(p, b) { // 79: encima del botón deshabilitado. Si no cabe, acaba donde acaba el botón
  const t = p && textoDe(p, /^Falta:/), n = p && boton(p, b); if (!t || !n) return; t.fontSize = 18; t.x = t.width > n.width ? n.x + n.width - t.width : n.x; t.y = n.y - 32;
}
function dialogoAcceso(F) { // 78, 79 y 82
  const d = hijo(F, 'Diálogo'); if (!/^F11[bc]$/.test(cod(F)) || d.height === 624) return; d.resize(760, 624); d.y = 228;
  for (const b of ['Cancelar', 'Siguiente', 'Atrás', 'Confirmar']) { const n = boton(d, b); if (n) n.y = 520; } if (cod(F) === 'F11c') return;
  [[/^Usuario$/, 92], [/^Rol$/, 224], [/^Caduca el$/, 356]].forEach(q => { const t = textoDe(d, q[0]); t.y = q[1]; t.characters += ' *'; }); textoDe(d, /^Dentro de/).y = 456;
  [['Desplegable Rol', 252], ['Campo Caduca el', 384], ['Campo hora', 384]].forEach(q => { hijo(d, q[0]).y = q[1]; });
}
function superada(F) { for (const n of F.findAll(q => q.type === 'FRAME' && q.name === 'Superada')) { n.fills = []; const v = hijo(n, 'Señal'); v.strokes = [pinta('Acento')]; v.strokeWeight = 5; } } // 80
function etiquetar(F) { const p = hijo(F, 'Panel etiquetar'); if (p) for (const re of [/^Elemento$/, /^Prioridad del hallazgo$/]) { const t = textoDe(p, re); if (t) t.characters += ' *'; } } // 82
// 81: b es la caja del botón. lado: 'arriba', 'izquierda' o 'pie' (al pie del panel y sin pico). x2 es el borde derecho que no se pasa
function avisoMotivo(F, b, s, lado, ancho, x2) {
  const a = caja(F, 'Aviso del motivo', 0, 0, 100, 44, 'Barra', 'Fondo', 2), t = txt(a, s, 16, 11, 18, false, 'Fondo'); a.cornerRadius = 8; if (t.width > ancho - 32) { borrar(t); txt(a, s, 16, 11, 18, false, 'Fondo', ancho - 32); }
  const u = textos(a)[0], f = /^Falta:/.test(s) && F.findOne(n => n.type === 'TEXT' && n !== u && n.characters === s); a.resize(Math.ceil(u.width) + 32, Math.ceil(u.height) + 22); const mx = b.x + b.w / 2, my = b.y + b.h / 2;
  a.x = lado === 'izquierda' ? b.x - 10 - a.width : Math.max(32, Math.min((x2 || 1888) - a.width, mx - a.width / 2)); if (f) a.x = cajaDe(f).x - cajaDe(F).x - 16; a.y = lado === 'izquierda' ? my - a.height / 2 : lado === 'pie' ? 930 : b.y - 10 - a.height;
  if (lado === 'pie') return; const c = lado === 'izquierda' ? [[-10, -8], [-2, 0], [-10, 8]].map(q => [b.x + q[0], my + q[1]]) : [[-8, -10], [8, -10], [0, -2]].map(q => [mx + q[0], b.y + q[1]]);
  trazo(F, 'Pico del aviso', 'M ' + c[0].join(' ') + ' L ' + c[1].join(' ') + ' L ' + c[2].join(' ') + ' Z', null, 0, 'Barra');
}
async function conAviso(base, titulo, buscar, s, lado, ancho, x2) { // copia del marco con el aviso a la vista
  const F = await clon(base, base + '-Av · ' + titulo + ' · aviso del motivo'), n = await intenta(base, () => buscar(N(base))); if (!n) { avisos.push('Sin botón para el aviso de ' + base); return; }
  const o = cajaDe(N(base)), c = cajaDe(n), b = { x: c.x - o.x, y: c.y - o.y, w: c.w, h: c.h }; if (lado === 'pie') { b.x = 1400; b.w = 488; }
  avisoMotivo(F, b, s, lado, ancho, x2); await limpiar(F); for (const q of F.children) PROPIOS.add(q.id); // cualquier pulsación lo quita
  await reaccion(F, [{ trigger: { type: 'ON_CLICK' }, actions: [ir(base)] }, { trigger: { type: 'AFTER_TIMEOUT', timeout: 5 }, actions: [ir(base)] }]); await accion(n, ir(base + '-Av'), base + ' aviso');
}
// D49 a D51: textos que el programa ya tiene
function alDia(F) {
  const c = cod(F), m = hijo(F, 'Misión activa'), e = m && boton(m, 'Elegir misión'), nueva = m && boton(m, 'Nueva misión');
  if (/^F02-A0?$/.test(c)) for (const b of [e, nueva]) P(b, { Texto: textos(b)[0].characters.split('\n')[0] + '\n(alarma alta)' });
  if (/^F09/.test(c)) for (const f of F.children.filter(n => n.name.startsWith('Fila '))) for (const b of f.children.filter(n => n.type === 'INSTANCE')) { const t = textos(b)[0]; if (/\(dron en vuelo\)/.test(t.characters)) { P(b, { Texto: t.characters.replace('(dron en vuelo)', '(alarma alta)') }); b.name = b.name.replace('(dron en vuelo)', '(alarma alta)'); } }
  if (/^F16/.test(c)) { const t = hijo(F, 'Ayuda'); if (t && /^Pulse una fila/.test(t.characters)) t.characters = 'Pulse una fila para abrir su informe'; }
  if (c === 'F04-P') textoDe(hijo(F, 'Diálogo'), /^Nombre de la plantilla$/).characters += ' *';
  const d = /^F04/.test(c) && hijo(F, 'Datos de la misión'), a = d && textoDe(d, /^Altitud \(m\)$/); if (a) a.characters += ' *';
  if (c === 'F07-2B') { const l = hijo(F, 'Alarmas activas'); hijo(l, 'Alarma Media').y = 80; hijo(l, 'Alarma Alta').y = 276; } // la que falta por reconocer, primero
}
async function ejemplo(base, c, nombre, inicio) { // marco de ejemplo: una pulsación vuelve al de partida
  const F = await clon(base, c + ' · ' + nombre); await limpiar(F); await reaccion(F, [{ trigger: { type: 'ON_CLICK' }, actions: [ir(base)] }]);
  pg.flowStartingPoints = pg.flowStartingPoints.filter(z => pg.children.some(n => n.id === z.nodeId)).concat([{ nodeId: F.id, name: inicio }]); return F;
}
const suyos = F => { for (const q of F.children) PROPIOS.add(q.id); };
async function ejemplos() {
  let F, p, m; const val = (d, n, s) => { const t = textoDe(d, n), v = textos(d).find(q => q.parent === d && q.x === 312 && Math.abs(q.y - t.y) < 1); v.characters = s; return v; };
  await intenta('F04-I0', async () => { F = await ejemplo('F04-I', 'F04-I0', 'Preparar misión · inspectora, sin ruta', 'Inspectora · sin ruta'); p = hijo(F, 'Datos de la misión'); m = hijo(F, 'Mapa');
  for (const n of m.children.slice()) if (/^(Geovalla|Ruta|WP \d+|P\d)$/.test(n.name)) borrar(n); const l = hijo(m, 'Franja de leyenda'); l.children.slice().forEach(borrar); txt(l, 'Sin geovalla', 16, 7, 18, false, 'Texto secundario');
  for (const q of [[/^Longitud$/, '—'], [/^Duración$/, '—'], [/^Consumo$/, '—'], [/^Geovalla$/, 'Sin dibujar'], [/^Puntos de emergencia$/, 'Falta 1 como mínimo']]) val(p, q[0], q[1]); txt(p, 'Pulse en el mapa para poner el primer waypoint', 24, 140, 18, false);
  tipo(boton(p, 'Guardar ruta'), dis); txt(p, 'Falta: ruta', 240, 768, 18, false, 'Texto secundario').name = 'Motivo'; faltaEn(p, 'Guardar ruta'); suyos(F); });
  // 84: cinco puntos de emergencia, en dos líneas. Lo de debajo baja
  await intenta('F04-5', async () => { F = await ejemplo('F04-M', 'F04-5', 'Preparar misión · cinco puntos de emergencia', 'Preparar · cinco puntos de emergencia'); p = hijo(F, 'Datos de la misión'); m = hijo(F, 'Mapa'); [['P3', 420, 600], ['P4', 760, 330], ['P5', 300, 160]].forEach(q => { const k = hijo(m, 'P1').clone(); m.insertChild(m.children.indexOf(hijo(m, 'P1')) + 1, k); k.name = q[0]; k.x = q[1]; k.y = q[2]; textos(k)[0].characters = q[0]; });
  { const v = val(p, /^Puntos de emergencia$/, ''), n = txt(p, 'P2 a 90 m · P4 a 110 m · P3 a 120 m y 2 más'.replace(/(P\d) a (\d+) m/g, '$1\u00a0a\u00a0$2\u00a0m').replace(' y 2 más', '\u00a0y\u00a02\u00a0más'), 312, v.y, 20, true, 'Texto', 272); borrar(v); for (const k of p.children) if (k !== n && k.y > 440 && k.y < 700) k.y += n.height - 24; } suyos(F); });
  // 85: tres alarmas. Se ven dos y el texto dice que hay otra
  await intenta('F07-2D', async () => { F = await ejemplo('F07-2B', 'F07-2D', 'Vuelo · Tres alarmas, una más abajo', 'Tres alarmas'); m = hijo(F, 'Alarmas activas'); textoDe(m, /^Alarmas activas/).characters = 'Alarmas activas (3)'; dato(F, 'Altitud', '124 m'); marcar(F, 'Altitud', 'Media');
  { const a = hijo(m, 'Alarma Alta'), v = hijo(m, 'Alarma Media'), n = v.clone(); m.insertChild(m.children.indexOf(v), n); borrar(a); v.y = 276; n.y = 80; n.name = 'Alarma Media 2'; textos(hijo(n, 'Prioridad'))[0].characters = 'MEDIA · 10:44'; textoDe(n, /^Viento/).characters = 'Altitud máxima superada'; n.resize(456, 180); } txt(m, 'Hay 1 alarma más abajo', 244, 509, 18, true, 'Texto'); suyos(F); });
  // 89: la lista arrastrada hasta abajo. Queda una sin reconocer por encima
  await intenta('F07-2E', async () => { F = await ejemplo('F07-2D', 'F07-2E', 'Vuelo · Tres alarmas, una más arriba', 'Tres alarmas, lista arrastrada'); m = hijo(F, 'Alarmas activas'); borrar(hijo(m, 'Alarma Media 2')); { const v = hijo(m, 'Alarma Media'), a = hijo(hijo(N('F07-2B'), 'Alarmas activas'), 'Alarma Alta').clone(); m.insertChild(m.children.indexOf(v) + 1, a); a.x = 16; a.y = 292; v.y = 96; } textoDe(m, /^Hay 1/).characters = 'Hay 1 alarma más arriba'; suyos(F); });
  // 64 y 91: lo que no ha salido bien, en un recuadro blanco y sin rojo
  for (const q of [['F06', 'F06-O', 'Comprobación prevuelo · la misión no empieza', 'La misión no empieza', 1280, 808, 'El dron lo lleva otra ventana de la estación. Inicie la misión allí.'], ['F08', 'F08-G', 'Registro de eventos · no se puede exportar', 'Error al exportar el registro', 1280, 176, 'No se puede guardar en esa carpeta. Elija otra.'],
    ['F09', 'F09-G', 'Histórico de vuelos · la ruta no se puede reutilizar', 'Error al reutilizar una ruta', 640, 176, 'Esa ruta no existe.'], ['F15b', 'F15b-G', 'Informe · carpeta no válida', 'Error de la carpeta del informe', 968, 512, 'No se puede guardar en esa carpeta. Elija otra.']]) await intenta(q[1], async () => {
    F = await ejemplo(q[0], q[1], q[2], q[3]); m = caja(F, 'Aviso de pantalla', q[4], q[5], 608, 96, 'Fondo', 'Texto', 4); icono(m, 24, 28, false); const t = txt(m, q[6], 88, 24, 20, true, 'Texto', 496); if (t.height < 40) t.y = 36; suyos(F);
  });
}
const faltas = F => { faltaEn(hijo(F, 'Datos de la misión'), 'Comprobación prevuelo'); faltaEn(hijo(F, 'Plan'), 'Guardar'); };
async function motivos() {
  L = []; for (const F of marcos()) await intentaTodo(F, [alDia, sinRelleno, dialogoAcceso, superada, etiquetar, faltas]);
  cx = 0; cy = Math.max.apply(null, marcos().map(abajo)) + 560; { const r = txt(pg, 'E5 · Botones deshabilitados: aviso con el motivo', 0, cy - 340, 96, true); r.name = 'E5 rótulo'; r.setPluginData('e5', '1'); r.setPluginData('fase', String(nFase)); }
  const en = (caja, nom) => F => { const p = F.findOne(n => n.name === caja); return p.children.find(n => n.name.startsWith(nom)) || (/^Botón /.test(nom) ? boton(p, nom.slice(6)) : undefined); }, de = nom => F => F.children.find(n => n.name.startsWith(nom));
  await intenta('F02-A0-Av', () => conAviso('F02-A0', 'Inicio del piloto', en('Misión activa', 'Botón Elegir misión'), 'No se puede elegir otra misión: hay una alarma de prioridad alta', 'arriba', 392));
  await intenta('F04-Av', () => conAviso('F04', 'Preparar misión', en('Datos de la misión', 'Botón Comprobación prevuelo'), 'Falta: ruta, geovalla, punto de emergencia', 'arriba', 392));
  await intenta('F07a-Av', () => conAviso('F07a', 'Vuelo, cerrar sesión', de('Cerrar sesión no disponible'), 'No se puede cerrar la sesión: hay una misión en curso', 'izquierda', 832));
  await intenta('F07-2C-Av', () => conAviso('F07-2C', 'Vuelo, mando', de('Mando Salir de hover'), 'Salir de hover: con una alarma alta, la salida se elige en el panel', 'arriba', 832, 1376));
  await intenta('F07c-N-Av', () => conAviso('F07c-N', 'Vuelo, opción del asistente', en('Panel de alarma', 'Opción P2'), 'P2: la batería no alcanza', 'pie', 488));
  await intenta('F11-CS-Av', () => conAviso('F11-CS', 'Inspecciones', en('Fila Línea MT tramo 3', 'Botón Dar acceso'), 'No se puede dar acceso: la inspección está completada', 'arriba', 392));
  await intenta('F11b-F', async () => { const B = await clon('F11b', 'F11b-F · Dar acceso, falta la fecha'), d = hijo(B, 'Diálogo'), k = hijo(d, 'Campo Caduca el'); await limpiar(B); borrar(textos(k)[0]); borrar(textoDe(d, /^Dentro de/)); tipo(boton(d, 'Siguiente'), dis); txt(d, 'Falta: fecha', 528, 488, 18, false, 'Texto secundario'); faltaEn(d, 'Siguiente');
  await accion(k, ir('F11b'), 'F11b-F fecha'); await accion(boton(d, 'Cancelar'), ir('F11-N'), 'F11b-F cancelar'); await accion(hijo(hijo(N('F11b'), 'Diálogo'), 'Campo Caduca el'), ir('F11b-F'), 'F11b fecha'); });
  await intenta('F11b-F-Av', () => conAviso('F11b-F', 'Dar acceso', en('Diálogo', 'Botón Siguiente'), 'Falta: fecha', 'arriba', 392));
  await intenta('F15a-Av', () => conAviso('F15a', 'Informe', F => hijo(F, 'Informe con orden').children.find(n => n.name === 'Hallazgo 1').children.find(n => n.type === 'INSTANCE' && textos(n)[0].characters === '▲'), 'Ya es el primero', 'arriba', 392));
  cx = 0; cy = Math.max.apply(null, marcos().map(abajo)) + 560; { const r = txt(pg, 'E5 · Datos largos, tres alarmas y misión que no empieza', 0, cy - 340, 96, true); r.name = 'E5 rótulo'; r.setPluginData('e5', '1'); r.setPluginData('fase', String(nFase)); }
  await ejemplos(); L.push('Segundo repaso del 25-12-2026 hecho: fallos 64 y 77 a 91, y D49 a D52');
}

// ───────── Motor: fases, partes y vuelta después de una caída ─────────
// Lo que una fase deja para las siguientes se guarda en la página al terminarla. Figma admite 100 KB por dato: va en trozos
const TROZO = 30000;
function guarda(p, k, o) { const s = JSON.stringify(o).replace(/[\u0080-\uffff]/g, c => '\\u' + c.charCodeAt(0).toString(16).padStart(4, '0')), n = Math.ceil(s.length / TROZO), n0 = Number(p.getPluginData(k + '.n')) || 0; for (let i = 0; i < Math.max(n, n0); i++) p.setPluginData(k + '.' + i, s.slice(i * TROZO, (i + 1) * TROZO)); p.setPluginData(k + '.n', String(n)); }
function lee(p, k) { const n = Number(p.getPluginData(k + '.n')) || 0; if (!n) return null; let s = ''; for (let i = 0; i < n; i++) s += p.getPluginData(k + '.' + i); try { return JSON.parse(s); } catch (e) { return null; } }
let L = [], h0 = '', tiempos = [], fallos = {}, previos = {}; // fallos: veces que se ha parado cada fase. previos: avisos y errores que había antes de cada una
const DESDE = 28, FALLO = /^Fase «(.+)» sin terminar/; // desde «cambios del 25-12», una fase que ha fallado se puede repetir
function repite(e) { // la primera fase que falló y se puede repetir, o -1. Como mucho dos veces, para que «Continuar» siempre llegue al final
  return e ? FASES.findIndex((f, i) => i >= DESDE && i < e.hecha && ((e.fallos || {})[f[0]] || 1) < 3 && e.errores.some(x => (x.match(FALLO) || [])[1] === f[0])) : -1;
}
function rebobina(e, n) { // el estado de antes de esa fase. Se llama después de quitar sus marcos
  const hay = new Set(marcos().map(cod)), k = e.errores.findIndex(x => (x.match(FALLO) || [])[1] === FASES[n][0]), fs = FASES.slice(n).map(f => '«' + f[0] + '»:'), p = (e.previos || {})[n] || [e.avisos.length, k];
  e.hecha = n; e.avisos = e.avisos.slice(0, p[0]); e.errores = e.errores.slice(0, Math.min(p[1], k)); // los avisos y errores de después salen otra vez si siguen
  e.nuevos = e.nuevos.filter(c => hay.has(c)); e.copias = e.copias.filter(q => hay.has(q[0])); e.tiempos = e.tiempos.filter(t => !fs.some(q => t.startsWith(q)));
}
function guardaEstado(hecha) {
  DEST.forEach(q => { if (typeof q[1] === 'function') q[1] = q[1](); });
  guarda(pg, 'estado', { version: VERSION, hecha: hecha, h0: h0, L: L, avisos: avisos, errores: errores, fallos: fallos, previos: previos, nuevos: nuevos, copias: COPIAS, propios: Array.from(PROPIOS), dest: DEST.map(q => [q[0] ? q[0].id : '', q[1], q[2] ? 1 : 0]), tipos: [pri.id, sec.id, dis.id], tiempos: tiempos });
}
const porNombre = n => pg.children.find(q => /^COMPONENT/.test(q.type) && q.name === n);
async function recupera(e, repetida) { // repetida: se han quitado marcos a propósito
  fallos = e.fallos || {}; previos = e.previos || {}; h0 = e.h0; L = e.L; tiempos = e.tiempos; avisos.push.apply(avisos, e.avisos); errores.push.apply(errores, e.errores); nuevos.push.apply(nuevos, e.nuevos); COPIAS.push.apply(COPIAS, e.copias); e.propios.forEach(q => PROPIOS.add(q));
  const t = []; for (const id of e.tipos) t.push(await figma.getNodeByIdAsync(id)); if (t.some(q => !q)) throw new Error('No encuentro los botones de la página. Use «Empezar de nuevo»'); pri = t[0]; sec = t[1]; dis = t[2];
  salir = porNombre('Botón salir'); noSalir = porNombre('Botón salir no disponible'); terreno = porNombre('Terreno'); centrarMapa = porNombre('Botón centrar mapa'); verAlarmas = porNombre('Botón ver alarmas'); botSim = porNombre('Botón simulación');
  for (const q of e.dest) { const n = q[0] ? await figma.getNodeByIdAsync(q[0]) : null; if (q[0] && !n) { if (!repetida) errores.push('Se ha perdido un botón al retomar (' + q[0] + ')'); } else DEST.push([n, q[1], !!q[2]]); }
}
function limpiaFase(n) { // lo que dejó a medias la fase cortada. Los cambios en marcos de la entrega 4 se pueden repetir
  let c = 0; for (const q of pg.children.slice()) if ((q.getPluginData('e5') === '1' && Number(q.getPluginData('fase')) >= n) || (q.type === 'COMPONENT' && /^(Estado|Prioridad|Orden)=/.test(q.name)) || (q.type === 'COMPONENT_SET' && q.getPluginData('e5') === 'componente' && !q.getPluginData('listo')) || q.name === 'E5 Informe del plugin') { q.remove(); c++; } return c;
}
// [nombre, función, ¿se cierra el plugin al terminarla?]
const FASES = [
  ['página y enlaces', async () => { L.push(avisosPagina + 'Página creada. Enlaces: ' + await enlazar()); await buscarComponentes(); }],
  ['color de los componentes', async () => { for (const c of [pri, sec, dis]) await colorear(c); for (const c of pg.children.filter(n => /^COMPONENT/.test(n.type) && !n.getPluginData('e5'))) { await respiro(c.name); await colorear(c); } iconosBanda(); }],
  ['icono de salida', iconoSalir], ['color de los marcos', async () => { for (const F of marcos()) { await respiro(cod(F)); await colorear(F); navegador(F, pestana(cod(F))); } }],
  ['terreno', hacerTerreno], ['dibujos', imagenes], ['icono de centrar', iconoCentrar], ['alarmas', async () => { await alarmasE4(); ajustesE4(); }, true],
  ['desplegables', interactivos], ['waypoints', juntarWaypoints], ['inicio de sesión', sesion], ['misiones e históricos', misiones], ['planificación', planificar, true],
  ['botón de simulación', botonSimulacion], ['vuelo', vuelo], ['informe con orden', () => ponInforme(N('F15a'), false)], ['inspectora', inspectora], ['listas de la inspectora', listasInspectora, true],
  ['hallazgos', hallazgos], ['fotos del disco', fotos], ['informe y registro', informeYRegistro], ['menú de simulación', menus], ['trayectorias', trayectorias], ['fondo, márgenes y mapa', recolocar, true],
  ['transiciones', transiciones], ['orden de la página', ordenar], ['fotos', async () => { L.push('Fotos puestas: ' + await ponFotos()); }, true],
  ['comprobación', async () => { await wire.loadAsync(); L = L.concat(await comprobar(h0)); }, true],
  ['cambios del 25-12', cambios, true], ['comprobación de los cambios', async () => { await wire.loadAsync(); L = L.concat(await comprobar(h0)); }, true],
  ['repaso con la Gestalt', repaso, true], ['comprobación del repaso', async () => { await wire.loadAsync(); L = L.concat(await comprobar(h0)); }, true],
  ['avisos con el motivo', motivos, true], ['comprobación de los avisos', async () => { await wire.loadAsync(); L = L.concat(await comprobar(h0)); }, true]
];
const PARTES = FASES.filter(f => f[2]).length, parteDe = n => 1 + FASES.slice(0, n).filter(f => f[2]).length, OCULTAS_HASTA = 8; // para colorear hacen falta también las capas ocultas
const ver = u => u ? '«' + u.fase + '»' + (u.punto ? ', en ' + u.punto : '') + ', a los ' + u.seg + ' s' : 'sin datos';

(async () => {
  let msj = '', paso = 'inicio';
  try {
    const ord = figma.command || 'seguir'; wire = figma.root.children.find(p => p.name === ORIGEN); const vieja = figma.root.children.find(p => p.name === DESTINO); if (vieja) try { vieja.getPluginData('v3'); } catch (x) { await vieja.loadAsync(); }
    const v3 = vieja && vieja.getPluginData('v3') === '1';
    let e = v3 ? lee(vieja, 'estado') : null, u = null; try { u = v3 ? JSON.parse(vieja.getPluginData('ultima') || 'null') : null; } catch (x) { u = null; }
    if (e && e.version !== VERSION) e = null; const total = FASES.length, cortada = u && !u.cerrada, otra = repite(e);
    if (ord === 'estado') { const t = !vieja ? 'No hay página E5' : !v3 ? 'La página E5 es de una versión anterior' : (e ? 'Fases terminadas: ' + e.hecha + ' de ' + total : 'Página a medias, sin ninguna fase terminada') + (cortada ? '. Se cortó en ' + ver(u) : ''); const err = e && e.errores.length ? '. Errores: ' + e.errores.join(' | ') + (otra < 0 ? '' : '. «Continuar» repite esa fase') : ''; console.log(t + err + (e ? '\n' + e.tiempos.join('\n') : '')); figma.closePlugin((t + err).slice(0, 400)); return; }
    if (!e && ord === 'fotos') { figma.closePlugin('Todavía no hay una página de esta versión. Use «Continuar»'); return; }
    if (e && ord === 'seguir' && e.hecha >= total && otra < 0) { figma.closePlugin('La página ya está terminada. Para rehacerla, use «Empezar de nuevo»'); return; }
    for (const s of ['Regular', 'Medium', 'Semi Bold', 'Bold']) await figma.loadFontAsync({ family: 'Inter', style: s });
    let n = 0; cabecera = 'E5 · parte 1 de ' + PARTES;
    if (e && ord !== 'nuevo') {
      pg = vieja; await pg.loadAsync(); await figma.setCurrentPageAsync(pg);
      if (ord === 'fotos') { faseAhora = 'fotos'; const c = await ponFotos(); pg.setPluginData('ultima', JSON.stringify({ cerrada: true })); quitaCartel(); figma.commitUndo(); figma.closePlugin('Fotos puestas: ' + c); return; }
      lejos(); let q = 0; if (otra >= 0) { q = limpiaFase(otra); rebobina(e, otra); console.log('Se repite «' + FASES[otra][0] + '»: quitados ' + q + ' nodos'); } await recupera(e, otra >= 0); n = e.hecha; await variables(); nFase = n; q += limpiaFase(n); if (cortada) { const t = 'La ejecución anterior se cortó en ' + ver(u) + '. Se retoma en «' + FASES[n][0] + '»' + (q ? ' (quitados ' + q + ' nodos a medias)' : ''); tiempos.push(t); console.log(t); }
      filaComp = Math.max.apply(null, [0].concat(pg.children.filter(z => z.getPluginData('e5') === 'componente').map(z => z.y + z.height + 80)));
    } else {
      paso = 'versión'; faseAhora = 'copia de la página'; anuncia(); try { await figma.saveVersionHistoryAsync('Antes del plugin de la entrega 5'); } catch (x) { avisos.push('No se ha guardado la versión: ' + motivo(x)); }
      paso = 'página'; if (cortada && !e) console.log('La ejecución anterior se cortó en ' + ver(u) + '. Se empieza de nuevo'); h0 = (await pagina()).h0; await variables();
    }
    const parte = parteDe(n); cabecera = 'E5 · parte ' + parte + ' de ' + PARTES;
    for (; n < total; n++) { // cada fase va aparte: si una falla, se apunta el error y se sigue con las demás
      const f = FASES[n], t = Date.now(); paso = faseAhora = f[0]; nFase = n; punto = ''; figma.skipInvisibleInstanceChildren = n >= OCULTAS_HASTA; anuncia(); console.log('E5 · empieza ' + (n + 1) + '/' + total + ' «' + f[0] + '» · ' + seg() + ' s'); await pausa(200);
      previos[n] = [avisos.length, errores.length]; const antes = new Set(avisos), base = avisos.length;
      try { await f[1](); } catch (x) { if (n === 0) throw x; fallos[f[0]] = (fallos[f[0]] || 0) + 1; errores.push('Fase «' + f[0] + '» sin terminar: ' + motivo(x)); }
      if (n === otra) { const l = avisos.splice(base).filter(a => !antes.has(a)); avisos.push.apply(avisos, l); }
      tiempos.push('«' + f[0] + '»: ' + Math.round((Date.now() - t) / 1000) + ' s'); guardaEstado(n + 1); figma.commitUndo(); await pausa(300);
      if (f[2]) { n++; break; }
    }
    const fin = n < total ? 'Parte ' + parte + ' de ' + PARTES + ' terminada en ' + seg() + ' s. Ejecute otra vez «Continuar»' : errores.some(x => /^Fase «/.test(x)) ? 'Hecho con errores' : 'Hecho';
    msj = fin + ' · versión ' + VERSION + ' · errores: ' + errores.length + ' · avisos: ' + avisos.length;
    if (n >= total) {
      const texto = 'Informe del plugin de la entrega 5 · versión ' + VERSION + ' · ' + fin + '\n\nErrores: ' + (errores.length ? '\n  ' + errores.join('\n  ') : 'ninguno') + '\nAvisos: ' + (avisos.length ? '\n  ' + avisos.join('\n  ') : 'ninguno') + '\n\n' + L.join('\n') + '\n\nTiempos:\n  ' + tiempos.join('\n  ');
      console.log(texto); const t = txt(pg, texto, -3600, 0, 24, false, 'Texto', 2400); t.name = 'E5 Informe del plugin'; t.y = -600 - t.height; try { figma.viewport.scrollAndZoomIntoView([N('F01')]); } catch (x) { /* solo mueve la vista */ }
      msj += ' · informe en la página, arriba a la izquierda';
    }
  } catch (x) { msj = 'ERROR en «' + paso + '»: ' + motivo(x); console.log(msj + '\n' + (x && x.stack || '')); }
  try { if (pg && !pg.removed) pg.setPluginData('ultima', JSON.stringify({ n: nFase, fase: faseAhora, punto: punto, seg: seg(), cerrada: true })); figma.commitUndo(); } catch (x) { console.log(motivo(x)); }
  quitaCartel(); figma.closePlugin(msj.slice(0, 200));
})();
