// Plugin local de Figma para la Entrega 4 (paso 2).
// Dibuja los marcos F11a–F11d, F14a–F14c y F15a–F15d según entrega4/wireframes_figma.md
// y crea las transiciones del prototipo (apartado 5 de la especificación).
// Se puede ejecutar varias veces: primero borra los marcos que creó antes.
// Asistente: Claude Code (Kyrylo).

const g = v => ({ type: 'SOLID', color: { r: v, g: v, b: v } });
const G0 = 1, G1 = 0.933, G2 = 0.8, G3 = 0.6, G4 = 0.333, G5 = 0.067;
const informe = []; // avisos que se muestran al final

let barC, pri, sec, dis;

// ---------- Ayudas de dibujo ----------
function txt(p, s, x, y, size, col, bold, w) {
  const t = figma.createText();
  t.fontName = { family: 'Inter', style: bold ? 'Semi Bold' : 'Regular' };
  t.fontSize = size;
  t.characters = s;
  t.fills = [g(col)];
  p.appendChild(t);
  t.x = x; t.y = y;
  if (w) { t.resize(w, t.height); t.textAutoResize = 'HEIGHT'; }
  return t;
}
function rect(p, name, x, y, w, h, fill, stroke, sw) {
  const r = figma.createFrame();
  r.name = name;
  p.appendChild(r);
  r.resize(w, h); r.x = x; r.y = y;
  r.fills = fill == null ? [] : [g(fill)];
  if (stroke != null) { r.strokes = [g(stroke)]; r.strokeWeight = sw || 1; r.strokeAlign = 'INSIDE'; }
  return r;
}
function inst(c, p, x, y, w, h, label) {
  const i = c.createInstance();
  p.appendChild(i);
  i.resize(w, h); i.x = x; i.y = y;
  if (label) i.setProperties({ 'Texto#13:0': label });
  i.name = 'Botón ' + label;
  return i;
}
function frame(name, x, y) {
  const f = figma.createFrame();
  f.name = name;
  f.resize(1920, 1080); f.x = x; f.y = y;
  f.fills = [g(G0)];
  figma.currentPage.appendChild(f);
  return f;
}
function field(p, label, value, x, y, w, drop) {
  txt(p, label, x, y - 28, 18, G4, false);
  const f = rect(p, 'Campo ' + label, x, y, w, 64, G0, G3, 2);
  const t = txt(f, value, 16, 0, 22, G5, false);
  t.y = 32 - t.height / 2;
  if (drop) { const a = txt(f, '▾', w - 36, 0, 22, G5, true); a.y = 32 - a.height / 2; }
  return f;
}
function centerText(box, s, size, col, bold) {
  const t = txt(box, s, 0, 0, size, col, bold);
  t.x = box.width / 2 - t.width / 2; t.y = box.height / 2 - t.height / 2;
  return t;
}
function inspBar(F) {
  const b = barC.createInstance();
  F.appendChild(b);
  b.name = 'Barra de estado';
  b.setProperties({
    'Usuario#13:10': 'Elena · Inspectora', 'Misión#13:11': ' ',
    'Modo#13:15': ' ', 'Enlace#13:12': ' ', 'GPS#13:13': ' ', 'Batería#13:14': ' '
  });
  barraInspector(b);
  return b;
}
// La inspectora no vuela: sin «Sin vuelo activo» ni la caja «Sin vuelo» (revisión de Kyrylo).
function barraInspector(b) {
  b.setProperties({ 'Misión#13:11': ' ', 'Modo#13:15': ' ' });
  const caja = b.findOne(n => n.name === 'Caja del modo');
  if (caja) caja.visible = false;
}
function smallText(btn) {
  const t = btn.findOne(x => x.type === 'TEXT');
  if (t) t.fontSize = 18;
}
function overlay(F) {
  const ov = rect(F, 'Capa oscura', 0, 0, 1920, 1080, 0);
  ov.fills = [{ type: 'SOLID', color: { r: 0, g: 0, b: 0 }, opacity: 0.4 }];
  return ov;
}
function vector(p, name, data, col, w) {
  const v = figma.createVector();
  p.appendChild(v);
  v.name = name;
  v.x = 0; v.y = 0;
  v.vectorPaths = [{ windingRule: 'NONE', data: data }];
  v.strokes = [g(col)];
  v.strokeWeight = w;
  v.strokeCap = 'ROUND';
  v.strokeJoin = 'ROUND';
  v.fills = [];
  return v;
}

// ---------- F11 · Inspecciones ----------
function dibujarF11() {
  const ids = {};
  const A = frame('F11a · Inspecciones', 2120, 2560); ids.F11a = A;
  inspBar(A);
  txt(A, 'Inspecciones', 32, 88, 32, G5, true);
  ['Todas', 'Pendiente', 'En curso', 'Completada'].forEach((s, i) =>
    inst(i === 0 ? pri : sec, A, 32 + i * 216, 152, 200, 56, s).name = 'Filtro ' + s);
  inst(pri, A, 1592, 152, 296, 56, 'Nueva inspección');

  const head = rect(A, 'Cabecera', 32, 232, 1856, 56, G1);
  const colsHead = [16, 484, 796, 1000, 1264, 1576]; // «Sector» en 1000: aire tras la fecha (revisión de Kyrylo)
  ['Inspección', 'Estado', 'Fecha', 'Sector', 'Pilotos con acceso', 'Acciones'].forEach((s, i) => {
    const t = txt(head, s, colsHead[i], 0, 20, G5, true); t.y = 28 - t.height / 2;
  });

  // Fechas y sectores: valores de ejemplo del dibujo.
  const estados = ['En curso', 'Pendiente', 'Completada'];
  const filas = [
    ['Peñaltar', 'Pendiente', '21-12-2026', 'Sector 1 (ejemplo)', '—'],
    ['Línea MT tramo 3', 'Completada', '18-12-2026', 'Tramo 3', 'Javier']
  ];
  for (let n = 3; n <= 11; n++)
    filas.push(['Inspección de ejemplo ' + n, estados[n % 3], String(n).padStart(2, '0') + '-12-2026', 'Sector ' + n, '—']);
  const cols = [16, 484, 796, 1000, 1264];
  filas.forEach((r, i) => {
    const row = rect(A, 'Fila ' + r[0], 32, 288 + i * 64, 1856, 64, G0);
    row.strokes = [g(G3)]; row.strokeAlign = 'INSIDE';
    row.strokeTopWeight = 0; row.strokeLeftWeight = 0; row.strokeRightWeight = 0; row.strokeBottomWeight = 1;
    r.forEach((s, j) => {
      const t = txt(row, s, cols[j], 0, 20, G5, j === 0);
      t.y = 32 - t.height / 2;
      t.name = ['Inspección', 'Estado', 'Fecha', 'Sector', 'Pilotos'][j];
    });
    smallText(inst(sec, row, 1560, 8, 140, 48, 'Dar acceso'));
    smallText(inst(sec, row, 1716, 8, 140, 48, 'Abrir'));
  });

  function dialogo(name, x) {
    const F = A.clone();
    F.name = name; F.x = x; F.y = 2560;
    overlay(F);
    const d = rect(F, 'Diálogo', 580, 260, 760, 560, G0, G5, 2);
    return [F, d];
  }
  function cabecera(d, paso) {
    txt(d, 'Dar acceso · Peñaltar', 32, 32, 28, G5, true);
    const p = txt(d, paso, 0, 40, 18, G4, false);
    p.x = 728 - p.width;
  }

  // F11b · paso 1
  let [B, d] = dialogo('F11b · Dar acceso, paso 1', 4240); ids.F11b = B;
  cabecera(d, 'Paso 1 de 2');
  field(d, 'Usuario', 'Javier', 32, 120, 696, true);
  field(d, 'Rol', 'Piloto', 32, 224, 696, true);
  field(d, 'Caduca el', '18-12-2026', 32, 328, 400, false);
  const h = rect(d, 'Campo hora', 448, 328, 280, 64, G0, G3, 2);
  const ht = txt(h, '10:00', 16, 0, 22, G5, false); ht.y = 32 - ht.height / 2;
  txt(d, 'Dentro de 72 h', 32, 400, 18, G4, false);
  inst(sec, d, 32, 448, 200, 64, 'Cancelar');
  inst(pri, d, 528, 448, 200, 64, 'Siguiente');

  // F11c · paso 2
  let C; [C, d] = dialogo('F11c · Dar acceso, paso 2', 6360); ids.F11c = C;
  cabecera(d, 'Paso 2 de 2');
  txt(d, 'Revise el acceso antes de concederlo', 32, 96, 20, G4, false);
  ['Piloto: Javier', 'Misión: Peñaltar', 'Rol: piloto', 'Caduca el 18-12-2026 a las 10:00 (72 h)']
    .forEach((s, i) => txt(d, s, 32, 144 + i * 56, 24, G5, false, 696));
  inst(sec, d, 32, 448, 200, 64, 'Atrás');
  inst(pri, d, 528, 448, 200, 64, 'Confirmar');

  // F11d · acceso concedido
  const D = A.clone();
  D.name = 'F11d · Acceso concedido'; D.x = 8480; D.y = 2560; ids.F11d = D;
  // El periodo de acceso va en la fila, en «Fecha» (desde y hasta, con hora), no en un aviso suelto arriba (revisión de Kyrylo).
  const fila = D.findOne(n => n.name === 'Fila Peñaltar');
  fila.findOne(n => n.name === 'Pilotos').characters = 'Javier';
  const fe = fila.findOne(n => n.name === 'Fecha');
  fe.fontSize = 16; fe.lineHeight = { value: 20, unit: 'PIXELS' };
  fe.characters = 'Acceso 15-12 10:00\nhasta 18-12 10:00';
  fe.y = 32 - fe.height / 2;
  return ids;
}

// ---------- F14 · Revisar inspección ----------
// Puntos de la ruta volada dentro del mapa (valores de ejemplo del dibujo).
const RUTA = [[80, 720], [200, 600], [300, 650], [420, 520], [540, 570], [640, 430],
  [760, 470], [860, 330], [950, 380], [1000, 230], [900, 140], [770, 100]];
const ALTA = [2, 4, 7, 10]; // marcadores de prioridad alta (ejemplo). El 4 es «Bloque 4 · junta 4-5»

function dibujarF14() {
  const ids = {};
  const A = frame('F14a · Revisar inspección', 0, 3840); ids.F14a = A;
  inspBar(A);
  txt(A, 'Línea MT tramo 3 · Completada', 32, 88, 32, G5, true);
  // Subtítulo delante del filtro: sin él no se sabe qué es «Alta» (revisión de Kyrylo, 2026-12-16).
  txt(A, 'Prioridad del hallazgo:', 32, 167, 20, G5, true).name = 'Subtítulo del filtro';
  ['Todas (12)', 'Alta (4)', 'Media (5)', 'Baja (3)'].forEach((s, i) =>
    inst(i === 0 ? pri : sec, A, 288 + i * 192, 152, 180, 56, s).name = 'Filtro ' + s);

  const mapa = rect(A, 'Mapa', 32, 224, 1076, 824, G2);
  mapa.clipsContent = true;
  txt(mapa, 'Mapa (ruta volada)', 16, 16, 18, G4, false);
  vector(mapa, 'Ruta volada', 'M 40 770 ' + RUTA.map(p => 'L ' + p[0] + ' ' + p[1]).join(' '), G5, 4);
  const casa = rect(mapa, 'Casa', 24, 754, 32, 32, G0, G5, 2);
  txt(mapa, 'Casa', 64, 756, 18, G5, true);
  // Marcador negro = entra en el filtro elegido. Con «Todas» todos son negros (revisión de Kyrylo, 2026-12-16).
  RUTA.forEach((p, i) => {
    const m = rect(mapa, 'Marcador ' + (i + 1), p[0] - 20, p[1] - 20, 40, 40, G5, G5, 2);
    m.cornerRadius = 20;
    centerText(m, String(i + 1), 18, G0, true);
  });

  const panel = rect(A, 'Panel de detalle', 1124, 152, 764, 896, G1);
  centerText(panel, 'Elige un hallazgo en el mapa', 22, G4, false);

  // F14b · filtro «Alta (4)»
  const B = A.clone();
  B.name = 'F14b · Filtro «Alta (4)»'; B.x = 2120; B.y = 3840; ids.F14b = B;
  B.findOne(n => n.name === 'Filtro Todas (12)').swapComponent(sec);
  B.findOne(n => n.name === 'Filtro Alta (4)').swapComponent(pri);
  // Los que no son de prioridad alta se quedan en el mapa, pero en blanco.
  B.findAll(n => n.name.startsWith('Marcador ') && !ALTA.includes(Number(n.name.slice(9))))
    .forEach(n => { n.fills = [g(G0)]; n.children[0].fills = [g(G5)]; });

  // F14c · hallazgo del bloque 4
  const C = B.clone();
  C.name = 'F14c · Hallazgo del bloque 4'; C.x = 4240; C.y = 3840; ids.F14c = C;
  const mapaC = C.findOne(n => n.name === 'Mapa');
  const p4 = RUTA[3];
  const anillo = figma.createEllipse();
  mapaC.appendChild(anillo);
  anillo.name = 'Anillo de selección';
  anillo.resize(60, 60); anillo.x = p4[0] - 30; anillo.y = p4[1] - 30;
  anillo.fills = []; anillo.strokes = [g(G5)]; anillo.strokeWeight = 4; anillo.strokeAlign = 'INSIDE';

  const pc = C.findOne(n => n.name === 'Panel de detalle');
  pc.children.forEach(n => n.remove());
  // Posiciones relativas al panel (x 1124, y 152).
  txt(pc, 'Bloque 4 · junta 4-5', 16, 16, 28, G5, true);
  const f1 = rect(pc, 'Foto actual', 16, 72, 358, 202, G2);
  centerText(f1, 'Foto actual · 18-12-2026', 18, G4, false);
  const f2 = rect(pc, 'Foto anterior', 390, 72, 358, 202, G2);
  centerText(f2, 'Revisión anterior', 18, G4, false);
  txt(pc, 'Filtración nueva', 16, 296, 20, G5, true);
  txt(pc, 'Prioridad del hallazgo:', 16, 356, 20, G5, true).name = 'Subtítulo de la prioridad';
  ['Alta', 'Media', 'Baja'].forEach((s, i) => inst(i === 0 ? pri : sec, pc, 272 + i * 156, 344, 140, 48, s).name = 'Prioridad ' + s);
  txt(pc, 'Coordenadas: 39,48 N · 0,34 O (ejemplo)', 16, 416, 20, G5, false);
  txt(pc, 'Hora: 10:31 (ejemplo)', 16, 448, 20, G5, false);
  txt(pc, 'Comentario', 16, 496, 18, G4, false);
  rect(pc, 'Campo comentario', 16, 524, 732, 120, G0, G3, 2);
  inst(sec, pc, 16, 660, 296, 56, 'Guardar comentario');
  inst(pri, pc, 388, 808, 360, 72, 'Generar informe');
  return ids;
}

// ---------- F15 · Informe ----------
function vistaPrevia(F) {
  const v = rect(F, 'Vista previa del PDF', 32, 152, 920, 896, G0, G3, 2);
  txt(v, 'Informe de inspección · Línea MT tramo 3', 32, 32, 24, G5, true);
  txt(v, 'Fecha: 18-12-2026 · Inspectora: Elena', 32, 72, 18, G4, false);
  const m = rect(v, 'Mapa pequeño', 32, 112, 856, 200, G2);
  centerText(m, 'Mapa con la ruta y los hallazgos', 18, G4, false);
  ['Bloque 4 · junta 4-5 · filtración nueva', 'Hallazgo de prioridad alta 2 (ejemplo)', 'Hallazgo de prioridad alta 3 (ejemplo)']
    .forEach((s, i) => {
      const y = 336 + i * 176;
      const foto = rect(v, 'Foto ' + (i + 1), 32, y, 240, 152, G2);
      centerText(foto, 'Foto', 18, G4, false);
      txt(v, s, 296, y + 8, 20, G5, true, 592);
      txt(v, 'Coordenadas (ejemplo) · Prioridad alta', 296, y + 48, 18, G4, false);
    });
  return v;
}
function titulo(F, paso) {
  txt(F, 'Informe · Línea MT tramo 3', 32, 88, 32, G5, true);
  const p = txt(F, paso, 0, 100, 18, G4, false);
  p.x = 1888 - p.width;
}

function dibujarF15() {
  const ids = {};
  // F15a · paso 1
  const A = frame('F15a · Informe, paso 1: revisar', 6360, 3840); ids.F15a = A;
  inspBar(A);
  titulo(A, 'Paso 1 de 2: revisar');
  vistaPrevia(A);
  txt(A, 'Orden de los hallazgos', 968, 152, 24, G5, true);
  ['Bloque 4 · junta 4-5 · filtración nueva', 'Hallazgo de prioridad alta 2 (ejemplo)',
    'Hallazgo de prioridad alta 3 (ejemplo)', 'Hallazgo de prioridad alta 4 (ejemplo)'].forEach((s, i) => {
    const r = rect(A, 'Hallazgo ' + (i + 1), 968, 208 + i * 96, 920, 80, G1);
    const t = txt(r, (i + 1) + '. ' + s, 24, 0, 20, G5, i === 0); t.y = 40 - t.height / 2;
    inst(sec, r, 776, 12, 56, 56, '▲').name = 'Subir';
    inst(sec, r, 848, 12, 56, 56, '▼').name = 'Bajar';
  });
  inst(sec, A, 968, 960, 296, 72, 'Volver a la revisión');
  inst(pri, A, 1592, 960, 296, 72, 'Pasar a firmar');

  // F15b · paso 2 sin firma
  const B = frame('F15b · Informe, paso 2: sin firma', 8480, 3840); ids.F15b = B;
  inspBar(B);
  titulo(B, 'Paso 2 de 2: firmar y exportar');
  vistaPrevia(B);
  txt(B, 'Firma', 968, 120, 18, G4, false);
  const firma = rect(B, 'Caja de firma', 968, 152, 920, 240, G0, G3, 2);
  firma.dashPattern = [12, 8];
  centerText(firma, 'Pulse aquí para firmar', 20, G4, false).name = 'Indicación';
  const arch = rect(B, 'Archivo', 968, 424, 920, 64, G1);
  const ta = txt(arch, 'Guardar en: /Informes/Linea_MT_tramo3.pdf (ejemplo)', 16, 0, 20, G5, false);
  ta.y = 32 - ta.height / 2;
  smallText(inst(sec, arch, 764, 8, 140, 48, 'Cambiar'));
  inst(sec, B, 968, 960, 296, 72, 'Atrás');
  txt(B, 'Firme el informe para exportarlo', 1488, 920, 18, G4, false).name = 'Aviso firma';
  inst(dis, B, 1488, 960, 400, 72, 'Exportar PDF y JSON');

  // F15c · firmado
  const C = B.clone();
  C.name = 'F15c · Informe, paso 2: firmado'; C.x = 10600; C.y = 3840; ids.F15c = C;
  const fc = C.findOne(n => n.name === 'Caja de firma');
  fc.findOne(n => n.name === 'Indicación').remove();
  vector(fc, 'Trazo de firma',
    'M 260 150 C 300 60 340 60 330 140 C 320 200 380 90 420 120 C 450 140 470 80 520 110 C 560 135 600 100 660 120', G5, 4);
  txt(fc, 'Firmado por Elena · 10:12', 24, 196, 18, G4, false);
  C.findOne(n => n.name === 'Aviso firma').remove();
  C.findOne(n => n.name === 'Botón Exportar PDF y JSON').swapComponent(pri);

  // F15d · exportado
  const D = C.clone();
  D.name = 'F15d · Exportado'; D.x = 12720; D.y = 3840; ids.F15d = D;
  overlay(D);
  const d = rect(D, 'Diálogo', 580, 380, 760, 320, G0, G5, 2);
  txt(d, 'Informe exportado', 32, 32, 28, G5, true);
  txt(d, '/Informes/Linea_MT_tramo3.pdf', 32, 96, 20, G5, false);
  txt(d, '/Informes/Linea_MT_tramo3.json', 32, 132, 20, G5, false);
  inst(sec, d, 32, 216, 296, 72, 'Cerrar');
  inst(pri, d, 432, 216, 296, 72, 'Ir al histórico');
  return ids;
}

// ---------- Transiciones ----------
function marco(codigo) {
  const f = figma.currentPage.children.find(n => n.type === 'FRAME' && n.name.startsWith(codigo + ' '));
  if (!f) informe.push('No encuentro el marco ' + codigo);
  return f;
}
// Busca el elemento pulsable que contiene el texto exacto «etiqueta».
function boton(dentro, etiqueta) {
  if (!dentro) return [];
  const textos = dentro.findAll(n => n.type === 'TEXT' && n.characters === etiqueta);
  const res = [];
  for (const t of textos) {
    let p = t.parent;
    while (p && p !== dentro && p.type !== 'INSTANCE') p = p.parent;
    if (p && p !== dentro) res.push(p);
  }
  return res;
}
async function ir(nodos, destino, origen, etiqueta) {
  if (!destino) return;
  if (!nodos || nodos.length === 0) {
    informe.push('Sin «' + etiqueta + '» en ' + (origen ? origen.name.split(' ')[0] : '?'));
    return;
  }
  const accion = destino === 'BACK'
    ? { type: 'BACK' }
    : { type: 'NODE', destinationId: destino.id, navigation: 'NAVIGATE', transition: null, preserveScrollPosition: false };
  for (const n of nodos) {
    try {
      await n.setReactionsAsync([{ trigger: { type: 'ON_CLICK' }, actions: [accion] }]);
    } catch (e) {
      informe.push('No puedo poner la transición en «' + etiqueta + '»: ' + e.message);
    }
  }
}
async function clic(desde, etiqueta, hacia) {
  const f = typeof desde === 'string' ? marco(desde) : desde;
  const h = hacia === 'BACK' ? 'BACK' : (typeof hacia === 'string' ? marco(hacia) : hacia);
  await ir(boton(f, etiqueta), h, f, etiqueta);
}
async function trasEspera(desde, segundos, hacia) {
  const f = marco(desde), h = marco(hacia);
  if (!f || !h) return;
  await f.setReactionsAsync([{
    trigger: { type: 'AFTER_TIMEOUT', timeout: segundos * 1000 },
    actions: [{ type: 'NODE', destinationId: h.id, navigation: 'NAVIGATE', transition: null, preserveScrollPosition: false }]
  }]);
}

async function transiciones() {
  // Copia de F07a solo para el flujo CU1: espera 5 s y salta a la alarma.
  // Así el flujo CU2 (que empieza en F07a) no salta a la alarma.
  const f07a = marco('F07a');
  if (f07a) {
    const copia = f07a.clone();
    copia.name = 'F07a2 · Vuelo · antes de la alarma (solo CU1)';
    copia.x = 16960; copia.y = 1280;
  }

  // Inicio de sesión e inicio
  await clic('F01', 'Entrar', 'F02');
  await clic('F01-I', 'Entrar', 'F10');
  await clic('F01', 'Inspector', 'F01-I');
  await clic('F01-I', 'Piloto', 'F01');
  await clic('F02', 'Volver al vuelo', 'F07a2');
  for (const s of ['Elegir misión', 'Registro de eventos', 'Histórico de vuelos']) await clic('F02', s, 'F00');
  await clic('F00', 'Volver', 'BACK');
  await clic('F10', 'Inspecciones', 'F11a');
  for (const s of ['Histórico de revisiones', 'Registro de eventos']) await clic('F10', s, 'F00');

  // Barra de estado: «Inicio» y «Cerrar sesión»
  const piloto = ['F02', 'F07a', 'F07a2', 'F07b', 'F07b2', 'F07c', 'F07d', 'F07e', 'F07h', 'F07i'];
  const inspectora = ['F10', 'F11a', 'F11b', 'F11c', 'F11d', 'F14a', 'F14b', 'F14c', 'F15a', 'F15b', 'F15c', 'F15d'];
  const silencio = informe.length;
  for (const c of piloto) { await clic(c, 'Inicio', 'F02'); await clic(c, 'Cerrar sesión', 'F01'); }
  for (const c of inspectora) { await clic(c, 'Inicio', 'F10'); await clic(c, 'Cerrar sesión', 'F01'); }
  informe.length = silencio; // en vuelo estos botones están ocultos: no es un error
  // Pestañas del navegador. Las pantallas que no están en la prueba llevan a F00.
  for (const c of piloto) {
    if (!c.startsWith('F07')) await clic(c, 'Vuelo', 'F07a2');
    for (const s of ['Registro de eventos', 'Histórico de vuelos']) await clic(c, s, 'F00');
  }
  for (const c of inspectora) {
    if (c !== 'F11a') await clic(c, 'Inspecciones', 'F11a');
    for (const s of ['Histórico de revisiones', 'Registro de eventos']) await clic(c, s, 'F00');
  }

  // Vuelo (CU1 y CU2)
  await trasEspera('F07a2', 5, 'F07b');
  for (const c of ['F07a', 'F07a2']) {
    await clic(c, 'Hover', 'F07h');
    await clic(c, 'Aterrizar ya', 'F07d');
    await clic(c, 'Volver a casa', 'F07e');
  }
  await clic('F07b', 'Reconocer', 'F07b2');
  await clic('F07b2', 'Elegir destino', 'F07c');
  await clic('F07c', 'Confirmar destino', 'F07d');
  await clic('F07c', 'Volver', 'F07b2');
  await clic('F07d', 'Confirmar', 'F07e');
  await clic('F07d', 'Cancelar', 'F07c');
  await trasEspera('F07e', 5, 'F02');
  await clic('F07e', 'Abortar y elegir otro destino', 'F07c');
  // La foto se hace con la emisora (no hay botón «Foto»). A los 5 s en hover se simula la foto guardada.
  await trasEspera('F07h', 5, 'F07i');
  await clic('F07h', 'Salir de hover', 'F07a');
  await clic('F07i', 'Salir de hover', 'F07a');

  // Inspecciones (CU3)
  const f11a = marco('F11a'), f11d = marco('F11d');
  for (const f of [f11a, f11d]) {
    if (!f) continue;
    await ir(boton(f.findOne(n => n.name === 'Fila Línea MT tramo 3'), 'Abrir'), marco('F14a'), f, 'Abrir (Línea MT)');
  }
  if (f11a) {
    await ir(boton(f11a.findOne(n => n.name === 'Fila Peñaltar'), 'Dar acceso'), marco('F11b'), f11a, 'Dar acceso (Peñaltar)');
    await clic(f11a, 'Nueva inspección', 'F00');
  }
  await clic('F11b', 'Siguiente', 'F11c');
  await clic('F11b', 'Cancelar', 'F11a');
  await clic('F11c', 'Confirmar', 'F11d');
  await clic('F11c', 'Atrás', 'F11b');

  // Revisión e informe (CU4)
  await clic('F14a', 'Alta (4)', 'F14b');
  const f14b = marco('F14b');
  if (f14b) await ir([f14b.findOne(n => n.name === 'Marcador 4')], marco('F14c'), f14b, 'Marcador 4');
  await clic('F14b', 'Todas (12)', 'F14a');
  await clic('F14c', 'Todas (12)', 'F14a');
  await clic('F14c', 'Generar informe', 'F15a');
  await clic('F15a', 'Pasar a firmar', 'F15b');
  await clic('F15a', 'Volver a la revisión', 'F14c');
  const f15b = marco('F15b');
  if (f15b) await ir([f15b.findOne(n => n.name === 'Caja de firma')], marco('F15c'), f15b, 'Caja de firma');
  await clic('F15b', 'Atrás', 'F15a');
  await clic('F15c', 'Atrás', 'F15a');
  await clic('F15c', 'Exportar PDF y JSON', 'F15d');
  await clic('F15d', 'Ir al histórico', 'F00');
  await clic('F15d', 'Cerrar', 'F11a');

  // Puntos de inicio de los flujos
  const inicios = [['CU1 · La batería no alcanza', 'F01'], ['CU2 · Hallazgo en vuelo', 'F07a'],
    ['CU3 y CU4 · Inspectora (dar acceso, revisión e informe)', 'F01-I']]; // un marco solo puede iniciar un flujo
  const lista = [];
  for (const [nombre, c] of inicios) { const f = marco(c); if (f) lista.push({ nodeId: f.id, name: nombre }); }
  try { figma.currentPage.flowStartingPoints = lista; }
  catch (e) { informe.push('No puedo crear los puntos de inicio: ' + e.message); }
}


// ---------- Verificación de las transiciones ----------
// Lee las transiciones que hay de verdad en Figma (no las que el plugin cree haber puesto),
// las compara con la tabla del apartado 5 de wireframes_figma.md y recorre cada flujo.
const ESPERADAS = [
  ['F01', 'Entrar', 'F02'], ['F01-I', 'Entrar', 'F10'], ['F01', 'Inspector', 'F01-I'], ['F01-I', 'Piloto', 'F01'],
  ['F02', 'Volver al vuelo', 'F07a2'], ['F02', 'Elegir misión', 'F00'], ['F02', 'Registro de eventos', 'F00'],
  ['F02', 'Histórico de vuelos', 'F00'], ['F00', 'Volver', 'ATRÁS'],
  ['F10', 'Inspecciones', 'F11a'], ['F10', 'Histórico de revisiones', 'F00'], ['F10', 'Registro de eventos', 'F00'],
  ['F07a2', '(espera)', 'F07b'],
  ['F07a', 'Hover', 'F07h'], ['F07a', 'Aterrizar ya', 'F07d'], ['F07a', 'Volver a casa', 'F07e'],
  ['F07b', 'Reconocer', 'F07b2'], ['F07b2', 'Elegir destino', 'F07c'],
  ['F07c', 'Confirmar destino', 'F07d'], ['F07c', 'Volver', 'F07b2'],
  ['F07d', 'Confirmar', 'F07e'], ['F07d', 'Cancelar', 'F07c'],
  ['F07e', '(espera)', 'F02'], ['F07e', 'Abortar y elegir otro destino', 'F07c'],
  ['F07h', '(espera)', 'F07i'], ['F07h', 'Salir de hover', 'F07a'], ['F07i', 'Salir de hover', 'F07a'],
  ['F11a', 'Dar acceso', 'F11b'], ['F11a', 'Abrir', 'F14a'], ['F11a', 'Nueva inspección', 'F00'], ['F11d', 'Abrir', 'F14a'],
  ['F11b', 'Siguiente', 'F11c'], ['F11b', 'Cancelar', 'F11a'], ['F11c', 'Confirmar', 'F11d'], ['F11c', 'Atrás', 'F11b'],
  ['F14a', 'Alta (4)', 'F14b'], ['F14b', 'Marcador 4', 'F14c'], ['F14b', 'Todas (12)', 'F14a'], ['F14c', 'Todas (12)', 'F14a'],
  ['F14c', 'Generar informe', 'F15a'], ['F15a', 'Pasar a firmar', 'F15b'], ['F15a', 'Volver a la revisión', 'F14c'],
  ['F15b', 'Caja de firma', 'F15c'], ['F15b', 'Atrás', 'F15a'], ['F15c', 'Atrás', 'F15a'],
  ['F15c', 'Exportar PDF y JSON', 'F15d'], ['F15d', 'Ir al histórico', 'F00'], ['F15d', 'Cerrar', 'F11a']
];
const FLUJOS = [
  ['CU1', 'F01', ['F02', 'F07a2', 'F07b', 'F07b2', 'F07c', 'F07d', 'F07e']],
  ['CU2', 'F07a', ['F07h', 'F07i']],
  ['CU3 y CU4', 'F01-I', ['F10', 'F11a', 'F11b', 'F11c', 'F11d', 'F14a', 'F14b', 'F14c', 'F15a', 'F15b', 'F15c', 'F15d']]
];

function codigo(n) { return n ? n.name.split(' ')[0] : '?'; }
function etiqueta(n, F) {
  if (n === F) return '(espera)';
  const t = n.type === 'TEXT' ? n : (n.findOne ? n.findOne(x => x.type === 'TEXT') : null);
  return t ? t.characters : n.name;
}
function verificar(pagina) {
  const lineas = [];
  const marcos = pagina.children.filter(n => n.type === 'FRAME' && /^F\d/.test(n.name));
  const porId = {}; marcos.forEach(f => porId[f.id] = f);
  const reales = []; // [desde, etiqueta, hacia, nombreDelNodo]
  for (const F of marcos) {
    const nodos = [F].concat(F.findAll(n => n.reactions && n.reactions.length > 0));
    for (const n of nodos) {
      for (const r of (n.reactions || [])) {
        for (const a of (r.actions || (r.action ? [r.action] : []))) {
          if (!a) continue;
          let hacia = null;
          if (a.type === 'BACK') hacia = 'ATRÁS';
          else if (a.type === 'NODE' && a.destinationId) hacia = codigo(porId[a.destinationId]) || '?';
          if (hacia) reales.push([codigo(F), etiqueta(n, F), hacia, n.name]);
        }
      }
    }
  }
  // 1) Transiciones de la tabla que faltan en Figma
  const faltan = ESPERADAS.filter(([d, e, h]) =>
    !reales.some(r => r[0] === d && r[2] === h && (r[1] === e || r[3] === e || r[3] === 'Botón ' + e)));
  lineas.push('Transiciones en Figma: ' + reales.length + ' · de la tabla: ' + ESPERADAS.length + ' · faltan: ' + faltan.length);
  faltan.forEach(([d, e, h]) => lineas.push('  FALTA ' + d + ' «' + e + '» → ' + h));
  // 2) Transiciones que van a un sitio distinto del de la tabla
  for (const r of reales) {
    const mismo = ESPERADAS.filter(([d, e]) => d === r[0] && (r[1] === e || r[3] === 'Botón ' + e));
    if (mismo.length && !mismo.some(x => x[2] === r[2]))
      lineas.push('  DISTINTO ' + r[0] + ' «' + r[1] + '» → ' + r[2] + ' (tabla: ' + mismo.map(x => x[2]).join(', ') + ')');
  }
  // 3) Recorrido de cada flujo desde su inicio
  const aristas = {};
  reales.forEach(([d, , h]) => { if (h !== 'ATRÁS') (aristas[d] = aristas[d] || new Set()).add(h); });
  for (const [nombre, inicio, necesarios] of FLUJOS) {
    const vistos = new Set([inicio]), cola = [inicio];
    while (cola.length) { const x = cola.shift(); for (const y of (aristas[x] || [])) if (!vistos.has(y)) { vistos.add(y); cola.push(y); } }
    const noLlega = necesarios.filter(m => !vistos.has(m));
    lineas.push('Flujo ' + nombre + ' desde ' + inicio + ': ' + (noLlega.length ? 'NO llega a ' + noLlega.join(', ') : 'llega a todos sus marcos (' + necesarios.length + ')'));
  }
  // 4) Puntos de inicio
  const fsp = pagina.flowStartingPoints || [];
  lineas.push('Puntos de inicio: ' + fsp.map(p => p.name + ' → ' + codigo(porId[p.nodeId])).join(' · '));
  return lineas;
}

// ---------- «Vuelo»: grupos de telemetría y vídeo ----------
// Tres grupos: vuelo (posición, altitud, velocidad, rumbo), dron (batería, enlace, satélites) y misión.
// Cada grupo es un recuadro G1 con borde G5. Entre grupos hay 24 px. Se puede ejecutar varias veces.
function agruparTelemetria(F) {
  const hud = F.findOne(n => n.name === 'Telemetría (sobre el mapa)');
  if (!hud) { informe.push('Sin telemetría en ' + codigo(F)); return; }
  if (hud.findOne(n => n.name === 'Grupo vuelo')) return; // ya agrupada
  const dato = p => hud.findOne(n => n.name.startsWith(p));
  const grupos = [
    ['Grupo vuelo', [[dato('Dato Posición'), 192], [dato('Dato Altitud'), 150], [dato('Dato Velocidad'), 150], [dato('Brújula'), 400]]],
    ['Grupo dron', [[dato('Dato Bater'), 180], [dato('Dato Enlace'), 180], [dato('Dato Satélites'), 180]]],
    ['Grupo misión', [[dato('Dato Misión'), 310]]]
  ];
  const PAD = 6, HUECO = 6, ENTRE = 24;
  hud.resize(hud.width, 88 + 2 * PAD);
  let x = 0;
  for (const [nombre, datos] of grupos) {
    const faltan = datos.filter(d => !d[0]);
    if (faltan.length) { informe.push('Faltan datos de ' + nombre + ' en ' + codigo(F)); continue; }
    const ancho = datos.reduce((s, d) => s + d[1], 0) + HUECO * (datos.length - 1) + 2 * PAD;
    const gr = rect(hud, nombre, x, 0, ancho, 88 + 2 * PAD, G1, G5, 2);
    let xi = PAD;
    for (const [n, w] of datos) {
      gr.appendChild(n);
      n.resize(w, n.height); n.x = xi; n.y = PAD;
      const tag = n.findOne(c => c.name === 'ALTA');
      if (tag) tag.x = w - tag.width - 8;
      xi += w + HUECO;
    }
    x += ancho + ENTRE;
  }
  // La barra PNR baja para no tocar los grupos.
  const pnr = F.findOne(n => n.name === 'Barra PNR (sobre el mapa)');
  if (pnr) pnr.y = hud.y + hud.height + 12;
}

// Vídeo como el que dejó Kyrylo en F07a: 70, 354, 898 × 568.
// Con el panel de la izquierda, el vídeo empieza a su derecha y llega hasta x 1044, antes de la geovalla.
function videoGrande(F) {
  const v = F.findOne(n => n.name === 'Vídeo' && n.parent === F);
  if (!v) { informe.push('Sin vídeo en ' + codigo(F)); return; }
  // Panel del asistente a la derecha del mapa (revisión de Kyrylo): se elige el destino en el mapa
  // y se confirma justo al lado (Gestalt, proximidad, y ley de Fitts). Con el panel, el mapa pasa al centro.
  const panel = F.children.find(n => n.type === 'FRAME' && n !== v &&
    (n.getPluginData('panelJuntoMapa') === '1' || (n.x <= 40 && n.y >= 300 && n.width < 600 && n.height > 300)));
  const aviso = F.children.find(n => n.name === 'Aviso');
  // Sin panel: el vídeo empieza en x 32, como la telemetría, la barra PNR y el aviso (revisión de Kyrylo).
  let x = 32, w = 1044 - 32, y = 354;
  if (aviso) aviso.x = 32;
  if (panel) {
    panel.x = 1888 - panel.width;
    panel.setPluginData('panelJuntoMapa', '1');
    x = 32; w = 520 - x;
  }
  if (aviso && !panel) y = aviso.y + aviso.height + 16;
  const abajo = 922; // 46 px por encima de los mandos (y 968)
  v.resize(w, abajo - y); v.x = x; v.y = y;
}

// Barra PNR (revisión de Kyrylo): el margen ya no va a la derecha del todo.
// Se escribe en el tramo entre la marca PNR y el final de la batería, que es justo lo que mide.
// Con margen: «Margen para volver 26 %». Sin margen (alarma): «Faltan 11 %» en el tramo que falta.
async function etiquetaPNR(F) {
  const pnr = F.findOne(n => n.name === 'Barra PNR (sobre el mapa)');
  if (!pnr) return;
  const W = pnr.width;
  const resto = pnr.findOne(n => n.name === 'Batería restante');
  const marca = pnr.findOne(n => n.name === 'Marca PNR');
  const t = pnr.findOne(n => n.type === 'TEXT' && /^(Margen|Faltan)/.test(n.characters));
  if (!resto || !marca || !t) { informe.push('Barra PNR incompleta en ' + codigo(F)); return; }
  const fin = resto.width, pnrX = marca.x + marca.width / 2;
  const pct = Math.round(Math.abs(fin - pnrX) / W * 100);
  await figma.loadFontAsync(t.fontName);
  t.fontSize = 18;
  t.characters = fin >= pnrX ? 'Margen para volver ' + pct + ' %' : 'Faltan ' + pct + ' %';
  t.x = Math.round((Math.min(fin, pnrX) + Math.max(fin, pnrX)) / 2 - t.width / 2);
  t.y = Math.round((pnr.height - t.height) / 2);
}

// ---------- Revisión de Kyrylo de las pantallas de inicio ----------
// Pone el nodo n directamente en el marco F, en x, y.
function poner(F, n, x, y) { if (n.parent !== F) F.appendChild(n); n.x = x; n.y = y; }
function unBoton(F, etiqueta) { return boton(F, etiqueta)[0]; }

// «Inicio» junto a «Cerrar sesión» se leía como «Iniciar sesión». Pasa al lado izquierdo de la barra.
// Botón con esa etiqueta que no está dentro de la barra de estado.
function botonFuera(F, etiqueta) {
  return boton(F, etiqueta).find(b => { for (let p = b.parent; p && p !== F; p = p.parent) if (p.name === 'Barra de estado') return false; return true; });
}

// ---------- Navegador en la barra (revisión de Kyrylo, 2026-12-16) ----------
// Pestañas arriba a la izquierda en todas las pantallas del piloto y de la inspectora.
// «Inicio» lleva una casa: el botón oscuro con solo texto parecía «Iniciar sesión».
// La pestaña de la pantalla actual va en oscuro, como los filtros elegidos (H1: dónde estoy. Consistencia).
const PESTANAS = ['Inicio', 'Vuelo', 'Inspecciones', 'Histórico de revisiones', 'Registro de eventos', 'Histórico de vuelos'];
const PEST_PILOTO = ['Inicio', 'Vuelo', 'Registro de eventos', 'Histórico de vuelos'];
const PEST_INSPECTORA = ['Inicio', 'Inspecciones', 'Histórico de revisiones', 'Registro de eventos'];

async function navegador() {
  let comp = figma.currentPage.children.find(n => n.type === 'COMPONENT' && n.name === 'Pestaña');
  if (!comp) {
    comp = figma.createComponent();
    comp.name = 'Pestaña';
    comp.x = barC.x + barC.width + 80; comp.y = barC.y;
    comp.layoutMode = 'HORIZONTAL';
    comp.primaryAxisSizingMode = 'AUTO'; comp.counterAxisSizingMode = 'FIXED';
    comp.primaryAxisAlignItems = 'CENTER'; comp.counterAxisAlignItems = 'CENTER';
    comp.paddingLeft = 16; comp.paddingRight = 16; comp.itemSpacing = 8;
    comp.resize(120, 48);
    comp.fills = [g(G0)]; comp.strokes = [g(G5)]; comp.strokeWeight = 2; comp.strokeAlign = 'INSIDE';
    comp.cornerRadius = typeof sec.cornerRadius === 'number' ? sec.cornerRadius : 4;
    const casa = figma.createVector();
    casa.name = 'Icono casa';
    casa.vectorPaths = [{ windingRule: 'NONZERO', data: 'M 10 1 L 19 9 L 16 9 L 16 18 L 12 18 L 12 12 L 8 12 L 8 18 L 4 18 L 4 9 L 1 9 Z' }];
    casa.fills = [g(G5)]; casa.strokes = [];
    comp.appendChild(casa);
    casa.visible = false;
    const t = figma.createText();
    t.fontName = { family: 'Inter', style: 'Semi Bold' };
    t.characters = 'Pestaña'; t.fontSize = 16; t.fills = [g(G5)];
    t.name = 'Texto';
    comp.appendChild(t);
  }
  // resize() deja el ancho fijo: la pestaña se ajusta al texto.
  comp.primaryAxisSizingMode = 'AUTO';
  // Enlaces de texto, como en una web (revisión de Kyrylo): sin borde ni fondo. Solo «Inicio» es botón.
  comp.fills = []; comp.strokes = [];
  const tc = comp.findOne(n => n.type === 'TEXT');
  if (tc) { tc.textAutoResize = 'WIDTH_AND_HEIGHT'; tc.fontSize = 18; } // 18 px: se leía pequeño (revisión de Kyrylo)
  if (barC.findOne(n => n.name === 'Navegador')) return;
  const viejo = barC.findAll(n => n.type === 'INSTANCE').find(n => n.findOne(t => t.type === 'TEXT' && t.characters === 'Inicio'));
  const grupo = viejo ? viejo.parent : barC.findOne(n => n.name === 'Grupo izquierda');
  if (!grupo) { informe.push('No encuentro dónde poner el navegador en la barra'); return; }
  const nav = figma.createFrame();
  nav.name = 'Navegador';
  nav.fills = [];
  nav.layoutMode = 'HORIZONTAL';
  nav.primaryAxisSizingMode = 'AUTO'; nav.counterAxisSizingMode = 'AUTO';
  nav.counterAxisAlignItems = 'CENTER'; nav.itemSpacing = 8;
  grupo.insertChild(viejo ? grupo.children.indexOf(viejo) : 0, nav);
  if (!grupo.layoutMode || grupo.layoutMode === 'NONE') { nav.x = 32; nav.y = 12; }
  for (const et of PESTANAS) {
    const i = comp.createInstance();
    nav.appendChild(i);
    i.name = 'Pestaña ' + et;
    const t = i.findOne(n => n.type === 'TEXT');
    await figma.loadFontAsync(t.fontName);
    t.characters = et;
    if (et === 'Inicio') i.findOne(n => n.name === 'Icono casa').visible = true;
  }
  if (viejo) viejo.remove();
}

// Qué pestañas ve cada pantalla y cuál está activa. En las pantallas sin rol (F00, F01) no hay navegador.
async function configurarNavegador(F, lista, activa) {
  const barra = F && F.findOne(n => n.type === 'INSTANCE' && n.name === 'Barra de estado');
  const nav = barra && barra.findOne(n => n.name === 'Navegador');
  if (!nav) return;
  nav.visible = !!lista;
  if (!lista) return;
  for (const tab of nav.children) {
    const t = tab.findOne(n => n.type === 'TEXT');
    tab.visible = lista.includes(t.characters);
    const on = t.characters === activa;
    await figma.loadFontAsync(t.fontName);
    if (t.characters === 'Inicio') {
      // «Inicio»: botón con casa. Oscuro en la pantalla de inicio, claro con borde en las demás.
      tab.strokes = [g(G5)]; tab.strokeWeight = 2; tab.strokeAlign = 'INSIDE';
      tab.fills = [g(on ? G5 : G0)];
      t.fills = [g(on ? G0 : G5)];
      const casa = tab.findOne(n => n.name === 'Icono casa');
      if (casa) casa.fills = [g(on ? G0 : G5)];
    } else {
      // Enlace: la página actual en negrita y subrayada (H1: dónde estoy). Las demás, texto normal.
      tab.strokes = []; tab.fills = [];
      const f = { family: 'Inter', style: on ? 'Semi Bold' : 'Regular' };
      await figma.loadFontAsync(f);
      t.fontName = f;
      t.fills = [g(G5)];
      t.textDecoration = on ? 'UNDERLINE' : 'NONE';
    }
  }
}

async function navegadorEnPantallas(pagina) {
  for (const F of pagina.children.filter(n => n.type === 'FRAME' && /^F\d/.test(n.name))) {
    const c = codigo(F);
    if (c === 'F02') await configurarNavegador(F, PEST_PILOTO, 'Inicio');
    else if (/^F07/.test(c)) { await configurarNavegador(F, PEST_PILOTO, 'Vuelo'); await modoEnTelemetria(F); }
    else if (c === 'F10') await configurarNavegador(F, PEST_INSPECTORA, 'Inicio');
    else if (/^F1[145]/.test(c)) await configurarNavegador(F, PEST_INSPECTORA, 'Inspecciones');
    else await configurarNavegador(F, null);
  }
  // F10: los botones grandes repetían las pestañas (H8).
  const f10 = pagina.children.find(n => n.type === 'FRAME' && n.name.startsWith('F10 '));
  if (f10) for (const s of ['Inspecciones', 'Histórico de revisiones', 'Registro de eventos']) { const b = botonFuera(f10, s); if (b) b.remove(); }
}

// Nombre del usuario junto a «Cerrar sesión» (revisión de Kyrylo, 2026-12-16).
// Proximidad (Gestalt): quién está dentro y cómo salir van juntos. El navegador queda solo a la izquierda.
// Texto de ancho fijo alineado a la derecha: así el nombre toca el botón sea cual sea su largo.
async function nombreALaDerecha() {
  const us = barC.findOne(n => n.name === 'Usuario'), mi = barC.findOne(n => n.name === 'Misión');
  const cs = barC.findAll(n => n.type === 'INSTANCE').find(n => n.findOne(t => t.type === 'TEXT' && t.characters === 'Cerrar sesión'));
  if (!us || !cs) { informe.push('No encuentro el nombre o «Cerrar sesión» en la barra'); return; }
  const csX = cs.absoluteTransform[0][2] - barC.absoluteTransform[0][2];
  // Misión y nombre juntos, como antes, en un grupo con auto layout pegado a la derecha (restricción MAX):
  // si el texto cambia de largo, el grupo crece hacia la izquierda y no pisa «Cerrar sesión».
  let gd = barC.findOne(n => n.name === 'Grupo derecha');
  if (!gd) {
    gd = figma.createFrame();
    gd.name = 'Grupo derecha';
    barC.appendChild(gd);
    gd.fills = [];
    gd.layoutMode = 'HORIZONTAL';
    gd.primaryAxisSizingMode = 'AUTO'; gd.counterAxisSizingMode = 'AUTO';
    gd.counterAxisAlignItems = 'CENTER'; gd.itemSpacing = 32;
  }
  // Enlace, GPS y batería (solo se ven en «Inicio») van delante, en el mismo grupo: así no se pisan con la misión.
  const estado = ['Enlace', 'GPS', 'Batería'].map(k => barC.findOne(n => n.type === 'TEXT' && !!n.componentPropertyReferences &&
    String(n.componentPropertyReferences.characters || '').startsWith(k + '#')));
  for (const t of [...estado, mi, us]) {
    if (!t) continue;
    if (t.type === 'TEXT') {
      await figma.loadFontAsync(t.fontName);
      t.textAlignHorizontal = 'LEFT';
      t.textAutoResize = 'WIDTH_AND_HEIGHT';
    }
    gd.appendChild(t); // en este orden: estado, misión y nombre (junto a «Cerrar sesión»)
  }
  gd.x = csX - 24 - gd.width;
  gd.y = (barC.height - gd.height) / 2;
  gd.constraints = { horizontal: 'MAX', vertical: 'CENTER' };
  // El modo de vuelo sale de la barra: ahora es una ficha de la telemetría (ver modoEnTelemetria).
  const caja = barC.findOne(n => n.name === 'Caja del modo');
  if (caja) caja.visible = false;
}

// Modo de vuelo como ficha de la telemetría, junto a «Misión» (revisión de Kyrylo, 2026-12-16).
// Es un dato del vuelo: va con los otros datos (Gestalt, proximidad). La ficha de misión se estrecha.
async function modoEnTelemetria(F) {
  const barra = F.findOne(n => n.type === 'INSTANCE' && n.name === 'Barra de estado');
  const hud = F.findOne(n => n.name === 'Telemetría (sobre el mapa)');
  const grupo = hud && hud.findOne(n => n.name === 'Grupo misión');
  const mision = grupo && grupo.findOne(n => n.name.startsWith('Dato Misión'));
  if (!barra || !mision) { informe.push('No puedo poner el modo en la telemetría de ' + codigo(F)); return; }
  let modo = String((barra.componentProperties['Modo#13:15'] || {}).value || '').replace(/^Modo:\s*/, '').trim();
  const caja = barra.findOne(n => n.name === 'Caja del modo');
  if (caja) caja.visible = false;
  let ficha = grupo.findOne(n => n.name === 'Dato Modo');
  if (!modo) modo = ficha ? (ficha.getPluginData('modo') || '') : '';
  if (!modo) { informe.push('Sin modo de vuelo en ' + codigo(F)); return; }
  const PAD = 6, HUECO = 6, WM = 190, WD = 250;
  if (!ficha) {
    ficha = mision.clone();
    grupo.appendChild(ficha);
    ficha.name = 'Dato Modo';
  }
  ficha.setPluginData('modo', modo);
  mision.resize(WM, mision.height); mision.x = PAD;
  ficha.resize(WD, mision.height); ficha.x = PAD + WM + HUECO; ficha.y = mision.y;
  const ts = ficha.findAll(n => n.type === 'TEXT').sort((a, b) => a.y - b.y);
  if (ts[0]) await ponerTexto(ts[0], 'Modo');
  if (ts[1]) { await ponerTexto(ts[1], modo); ts[1].textAutoResize = 'WIDTH_AND_HEIGHT'; }
  grupo.resize(PAD + WM + HUECO + WD + PAD, grupo.height);
  if (grupo.x + grupo.width > hud.width) hud.resize(grupo.x + grupo.width, hud.height);
}

function inicioALaIzquierda() {
  if (barC.findOne(n => n.name === 'Navegador')) return; // el navegador ya sustituye a «Inicio»
  if (barC.layoutMode && barC.layoutMode !== 'NONE') { informe.push('La barra de estado usa auto layout: no muevo «Inicio»'); return; }
  const bIni = barC.findAll(n => n.type === 'INSTANCE').find(n => n.findOne(t => t.type === 'TEXT' && t.characters === 'Inicio'));
  if (!bIni) { informe.push('No encuentro «Inicio» en la barra'); return; }
  if (bIni.parent.name === 'Grupo izquierda') return; // ya está hecho
  const us = barC.findOne(n => n.name === 'Usuario'), mi = barC.findOne(n => n.name === 'Misión');
  // Auto layout: si «Inicio» está oculto (pantallas de vuelo), el nombre se pega a la izquierda sin hueco.
  const gi = figma.createFrame();
  gi.name = 'Grupo izquierda';
  barC.appendChild(gi);
  gi.fills = [];
  gi.layoutMode = 'HORIZONTAL';
  gi.primaryAxisSizingMode = 'AUTO';
  gi.counterAxisSizingMode = 'FIXED';
  gi.counterAxisAlignItems = 'CENTER';
  gi.itemSpacing = 32;
  gi.resize(100, 64);
  gi.x = 32; gi.y = 0;
  for (const n of [bIni, us, mi]) if (n) gi.appendChild(n);
}

// ---------- Revisión con la teoría (2026-12-16) ----------
// Gestalt, Norman, Nielsen y Wickens (Tema2, Tema6). Cada cambio se puede ejecutar varias veces.
function hijoDirecto(n, padre) { while (n && n.parent !== padre) n = n.parent; return n; }
function dentroDe(n, nombres) { for (let p = n.parent; p; p = p.parent) if (nombres.includes(p.name)) return true; return false; }
async function ponerTexto(t, s) { await figma.loadFontAsync(t.fontName); t.characters = s; }

// Grupo «Dron» de la telemetría: batería, enlace y satélites. Se crea si falta (lo había quitado una revisión anterior).
async function grupoDron(F, alarma) {
  const hud = F.findOne(n => n.name === 'Telemetría (sobre el mapa)');
  if (!hud) { informe.push('Sin telemetría en ' + codigo(F)); return; }
  const vuelo = hud.findOne(n => n.name === 'Grupo vuelo'), mision = hud.findOne(n => n.name === 'Grupo misión');
  let dron = hud.findOne(n => n.name === 'Grupo dron');
  // Las tarjetas nuevas son copias de la tarjeta «Altitud»: mismo estilo que el resto.
  const tarjeta = vuelo && vuelo.findOne(n => n.name.startsWith('Dato Altitud'));
  if (!dron) {
    if (!vuelo || !tarjeta) { informe.push('No puedo crear el grupo Dron en ' + codigo(F)); return; }
    const PAD = 6, HUECO = 6, W = 180, H = vuelo.height;
    dron = rect(hud, 'Grupo dron', 0, 0, 3 * W + 2 * HUECO + 2 * PAD, H, G1, G5, 2);
    const datos = [[alarma ? 'Batería' : 'Batería (14 min)', alarma ? '30 %' : '64 %', 'Dato Batería'],
      ['Enlace', '98 %', 'Dato Enlace']];
    for (const [i, [et, val, nombre]] of datos.entries()) {
      const c = tarjeta.clone();
      dron.appendChild(c);
      c.name = nombre;
      c.resize(W, H - 2 * PAD); c.x = PAD + i * (W + HUECO); c.y = PAD;
      const ts = c.findAll(n => n.type === 'TEXT').sort((a, b) => a.y - b.y);
      if (ts[0]) await ponerTexto(ts[0], et);
      if (ts[1]) await ponerTexto(ts[1], val);
    }
  }
  // Sin «Satélites» (revisión de Kyrylo): el piloto no sabe qué significa. La pérdida de GPS ya es una alarma.
  const sat = dron.findOne(n => n.name === 'Dato Satélites');
  if (sat) {
    sat.remove();
    const der = Math.max(...dron.children.map(n => n.x + n.width));
    dron.resize(der + 6, dron.height);
  }
  if (vuelo) dron.x = vuelo.x + vuelo.width + 24;
  if (mision) mision.x = dron.x + dron.width + 24;
}

// Barra PNR desde la marca (revisión de Kyrylo): a la izquierda de la marca no había nada útil.
// El borde izquierdo es el PNR. La zona gris es el margen para volver. Sin margen, la barra va vacía
// y el texto dice cuánto falta. El ancho no cambia. Se guarda el margen en pluginData para poder repetir.
async function barraDesdePNR(F) {
  const pnr = F.findOne(n => n.name === 'Barra PNR (sobre el mapa)');
  if (!pnr) return;
  const W = pnr.width;
  const resto = pnr.findOne(n => n.name === 'Batería restante');
  const marca = pnr.findOne(n => n.name === 'Marca PNR');
  const etq = pnr.findOne(n => n.type === 'TEXT' && n.characters === 'PNR');
  const t = pnr.findOne(n => n.type === 'TEXT' && /^(Margen|Faltan)/.test(n.characters));
  if (!resto || !marca || !etq || !t) { informe.push('Barra PNR incompleta en ' + codigo(F)); return; }
  let margen; // en tanto por ciento, negativo si falta batería
  if (marca.x > 4) {
    margen = Math.round((resto.x + resto.width - (marca.x + marca.width / 2)) / W * 100);
    pnr.setPluginData('margenPNR', String(margen));
  } else margen = Number(pnr.getPluginData('margenPNR'));
  marca.x = 0;
  etq.x = marca.width + 8;
  await figma.loadFontAsync(t.fontName);
  if (margen > 0) {
    resto.visible = true;
    resto.x = 0;
    resto.resize(Math.max(1, Math.round(W * margen / 100)), resto.height);
    t.characters = 'Margen para volver ' + margen + ' %';
  } else {
    resto.visible = false;
    t.characters = 'Faltan ' + (-margen) + ' % para volver';
  }
  const bold = { family: t.fontName.family, style: 'Semi Bold' };
  try { await figma.loadFontAsync(bold); t.fontName = bold; } catch (e) { /* se queda la fuente que tenía */ }
  t.x = etq.x + etq.width + 16;
  t.y = Math.round((pnr.height - t.height) / 2);
  etq.y = Math.round((pnr.height - etq.height) / 2);
}

// Mapa alineado (revisión de Kyrylo): la geovalla va de arriba abajo igual que el vídeo
// y los botones del zoom empiezan a su misma altura. El contenido del mapa se mueve con la geovalla.
// Gestalt, continuidad: bordes alineados se leen como una sola rejilla.
// Después de bajar 8 px: el panel del asistente con el mismo arriba y abajo que el vídeo y el mapa
// (más aire bajo la barra PNR), y los mandos de 80 px de alto (más aire hasta el borde de abajo). Revisión de Kyrylo.
function panelYMandos(F) {
  const v = F.findOne(n => n.name === 'Vídeo' && n.parent === F);
  const panel = F.children.find(n => n.getPluginData('panelJuntoMapa') === '1');
  if (v && panel && (panel.y !== v.y || panel.height !== v.height)) {
    const viejo = panel.height, dyArriba = v.y - panel.y, menos = viejo - v.height;
    // Lo pegado abajo (botones) conserva su distancia al borde de abajo. Lo de arriba se mueve con el panel.
    for (const n of panel.children) if (n.y + n.height > viejo - 100) n.y -= menos;
    panel.resize(panel.width, v.height);
    panel.y = v.y;
    panel.setPluginData('yBarra72', String(panel.y));
    if (dyArriba < 0) informe.push('Panel por encima del vídeo en ' + codigo(F));
  }
  for (const n of F.children) {
    if ((n.type === 'INSTANCE' && n.name.startsWith('Mando ')) || n.name === 'Orden y estado') {
      if (n.height !== 80) n.resize(n.width, 80);
    }
  }
}

function mapaAlineado(F) {
  const mapa = F.findOne(n => n.name === 'Mapa' && n.parent === F);
  if (!mapa) return;
  const geo = mapa.findOne(n => n.name.startsWith('Geovalla') && n.parent === mapa);
  const bot = mapa.findOne(n => n.name === 'Botones del mapa');
  if (!geo || !bot) { informe.push('Mapa incompleto en ' + codigo(F)); return; }
  const v = F.findOne(n => n.name === 'Vídeo' && n.parent === F);
  // Con el panel del asistente a la derecha, el mapa va entre el vídeo y los botones del zoom.
  const conPanel = F.children.some(n => n.getPluginData('panelJuntoMapa') === '1');
  const ARR = v ? v.y : 362, ABA = v ? v.y + v.height : 930; // coordenadas del marco
  // Los botones del zoom van dentro del mapa, arriba a la derecha (Gestalt, región común: Kyrylo no veía que eran del mapa).
  const IZQ = conPanel ? 544 : 1068, DER = conPanel ? 1392 : 1888;
  const nx = IZQ - mapa.x, ny = ARR - mapa.y, nw = DER - IZQ, nh = ABA - ARR;
  if (geo.x !== nx || geo.y !== ny || geo.width !== nw || geo.height !== nh) {
    const dx = Math.round(nx + nw / 2 - (geo.x + geo.width / 2));
    const dy = Math.round(ny + nh / 2 - (geo.y + geo.height / 2));
    for (const n of mapa.children) if (n !== geo && n !== bot) { n.x += dx; n.y += dy; }
    geo.resize(nw, nh); geo.x = nx; geo.y = ny;
  }
  mapa.appendChild(bot); // encima de la geovalla y la ruta
  bot.x = nx + nw - bot.width - 16; bot.y = ny + 16;
  const etq = mapa.findOne(n => n.name === 'Etiqueta geovalla');
  if (etq) { etq.x = nx + 8; etq.y = ny + 8; } // el rótulo pasa arriba a la izquierda
}

// «Paso N de 3» arriba del panel de alarma, con el mismo estilo que en F07c (revisión de Kyrylo).
// Reconocer es el paso 1. Elegir destino es el paso 2 (F07b2 y F07c).
function pasoEnPanel(F, texto, plantilla) {
  const panel = F && F.findOne(n => n.name === 'Panel de alarma' && n.parent === F);
  if (!panel || !plantilla) { informe.push('No puedo poner «' + texto + '» en ' + (F ? codigo(F) : '?')); return; }
  if (panel.findOne(n => n.type === 'TEXT' && n.characters.startsWith('Paso '))) return;
  const t = plantilla.clone();
  panel.appendChild(t);
  t.characters = texto;
  const arriba = Math.min(...panel.children.filter(n => n !== t).map(n => n.y));
  t.x = plantilla.x; t.y = plantilla.y;
  const dy = t.y + t.height + 8 - arriba;
  if (dy > 0) for (const n of panel.children) if (n !== t) n.y += dy;
}

async function revisionTeoria(pagina) {
  const vuelo = pagina.children.filter(n => n.type === 'FRAME' && /^F07[a-i]2? /.test(n.name) && !n.name.startsWith('F07a2 '));
  for (const F of vuelo) {
    // 1 y 2. Un dato, un sitio (H8, Wickens P3). Revisión de Kyrylo: los datos del dron van en la telemetría,
    // tercer grupo «Dron» (batería, enlace, satélites). En «Vuelo» la barra de estado ya no los repite.
    const alarma = /^F07[b-e]2? /.test(F.name);
    await grupoDron(F, alarma);
    const barra = F.findOne(n => n.type === 'INSTANCE' && n.name === 'Barra de estado');
    if (barra) for (const t of barra.findAll(n => n.type === 'TEXT' && /^(Enlace|GPS|Batería)/.test(n.characters))) t.visible = false;
    // La barra PNR solo dice el punto de no retorno y el margen. La batería está en la telemetría.
    const pnr = F.findOne(n => n.name === 'Barra PNR (sobre el mapa)');
    if (pnr) for (const t of pnr.findAll(n => n.type === 'TEXT' && n.characters.startsWith('Batería'))) t.remove();
    await barraDesdePNR(F);

    // 3. La banda dice qué pasa. El panel dice qué hacer: sin repetir el título, la prioridad ni la hora.
    const panel = F.findOne(n => n.name === 'Panel de alarma' && n.parent === F);
    if (panel) {
      const sobra = t => t.type === 'TEXT' && (t.characters === 'ALTA' || /^\d\d:\d\d$/.test(t.characters) ||
        t.characters.replace(/\s+/g, ' ') === 'La batería no alcanza para volver');
      const quitar = new Set();
      for (const t of panel.findAll(sobra)) {
        const h = hijoDirecto(t, panel);
        const otros = h.type === 'TEXT' ? [] : h.findAll(n => n.type === 'TEXT' && !sobra(n));
        quitar.add(otros.length ? t : h);
      }
      if (quitar.size) {
        const arriba = Math.min(...[...quitar].map(n => hijoDirecto(n, panel).y));
        for (const n of quitar) n.remove();
        const resto = panel.children;
        if (resto.length) {
          const d = Math.min(...resto.map(n => n.y)) - arriba;
          if (d > 0) for (const n of resto) n.y -= d;
        }
      }
    }
    // F07b2: la recomendación se ve al elegir destino (F07c), no antes (revisión de Kyrylo). Lo de debajo sube.
    if (panel && F.name.startsWith('F07b2 ')) {
      const rec = panel.findOne(n => n.type === 'TEXT' && n.characters.startsWith('Recomendado:'));
      if (rec) {
        let h = hijoDirecto(rec, panel);
        if (h.type !== 'TEXT' && h.findAll(n => n.type === 'TEXT').length > 1) h = rec; // no borrar un grupo con más cosas
        const y0 = h.y;
        const debajo = h.parent === panel ? panel.children.filter(n => n !== h && n.y > y0) : [];
        const dy = debajo.length ? Math.min(...debajo.map(n => n.y)) - y0 : 0;
        h.remove();
        for (const n of debajo) n.y -= dy;
      }
    }
    // Opción del asistente: «Aterrizar aquí», sin «en la vertical» (revisión de Kyrylo).
    for (const t of F.findAll(n => n.type === 'TEXT' && n.characters === 'Aterrizar aquí, en la vertical')) await ponerTexto(t, 'Aterrizar aquí');
    // El botón que confirma el destino elegido pasa a «Confirmar destino»: no puede llamarse igual que la opción (H4).
    if (F.name.startsWith('F07c ')) for (const b of boton(F, 'Aterrizar aquí')) {
      if ((await b.getMainComponentAsync()) !== pri) continue; // solo el botón principal, no la opción
      for (const t of b.findAll(n => n.type === 'TEXT' && n.characters === 'Aterrizar aquí')) await ponerTexto(t, 'Confirmar destino');
    }
    // «Confirmar destino» en una línea: «Volver» más estrecho y el botón principal más ancho.
    if (F.name.startsWith('F07c ')) {
      const conf = boton(F, 'Confirmar destino')[0], vol = boton(F, 'Volver')[0];
      if (conf && vol && conf.parent === vol.parent) {
        const der = conf.x + conf.width;
        vol.resize(152, vol.height);
        conf.x = vol.x + 152 + 16;
        conf.resize(der - conf.x, conf.height);
      } else informe.push('No encuentro «Volver» y «Confirmar destino» en F07c');
    }
    // El modo ya dice «hover»: en el mapa basta el nombre del dron.
    for (const t of F.findAll(n => n.type === 'TEXT' && /^DRN-01 · /.test(n.characters))) await ponerTexto(t, 'DRN-01');

    // 4. Mapping (Norman): el botón de la cámara va sobre el vídeo, no entre los mandos de vuelo (proximidad).
    const v = F.findOne(n => n.name === 'Vídeo' && n.parent === F);
    const cam = F.findOne(n => n.name === 'Cámara' && n.parent === F);
    if (v && cam) { cam.resize(360, 64); cam.x = v.x + v.width - 16 - 360; cam.y = v.y + v.height - 16 - 64; }
    else informe.push('Sin vídeo o cámara en ' + codigo(F));

    // 5 y 6. Mandos con borde, iguales y a la misma distancia (revisión de Kyrylo).
    // Con la alarma de batería, «Aterrizar ya» se resalta en negro: es el mando que responde a esa alarma (Wickens P3).
    const mandos = F.children.filter(n => n.type === 'INSTANCE' && n.name.startsWith('Mando ')).sort((a, b) => a.x - b.x);
    const xs = [32, 344, 656];
    for (const [i, m] of mandos.entries()) {
      const comp = alarma && m.name === 'Mando Aterrizar ya' ? pri : sec;
      if ((await m.getMainComponentAsync()) !== comp) m.swapComponent(comp);
      if (i < 3) m.x = xs[i];
      if (comp === sec) m.strokeWeight = 3;
    }
    const oe = F.findOne(n => n.name === 'Orden y estado' && n.parent === F);
    if (oe) { oe.x = 1000; oe.resize(1888 - 1000, oe.height); }
  }

  // Pasos del asistente de batería
  {
    const f07c = pagina.children.find(n => n.type === 'FRAME' && n.name.startsWith('F07c '));
    const pl = f07c && f07c.findOne(n => n.type === 'TEXT' && n.characters.startsWith('Paso 2 de 3'));
    if (pl) {
      await figma.loadFontAsync(pl.fontName);
      pasoEnPanel(pagina.children.find(n => n.type === 'FRAME' && n.name.startsWith('F07b ')), 'Paso 1 de 3', pl);
      pasoEnPanel(pagina.children.find(n => n.type === 'FRAME' && n.name.startsWith('F07b2 ')), 'Paso 2 de 3', pl);
    } else informe.push('No encuentro «Paso 2 de 3» en F07c');
  }

  // 2. F02: la barra de estado ya da batería, GPS y enlace. Fuera la tarjeta «Estado del dron».
  const f02 = marco('F02');
  const tEst = f02 && f02.findOne(n => n.type === 'TEXT' && n.characters === 'Estado del dron');
  if (tEst) {
    hijoDirecto(tEst, f02).remove();
    const vv = unBoton(f02, 'Volver al vuelo');
    const tarjeta = vv && hijoDirecto(vv, f02);
    if (tarjeta) { tarjeta.x = 32; tarjeta.resize(1856, tarjeta.height); }
  }

  // 7. Texto de 16 px como mínimo (Tema2). No se tocan los mapas ni la vista previa del PDF (simulan otra escala).
  const fuera = ['Mapa', 'Mapa pequeño', 'Vista previa del PDF'];
  const raices = pagina.children.filter(n => (n.type === 'FRAME' && /^F\d/.test(n.name)) || n.type === 'COMPONENT' || n.type === 'COMPONENT_SET');
  for (const r of raices) {
    for (const t of r.findAll(n => n.type === 'TEXT' && typeof n.fontSize === 'number' && n.fontSize < 16 && !dentroDe(n, fuera))) {
      if (t.fontName === figma.mixed) continue;
      await figma.loadFontAsync(t.fontName);
      t.fontSize = 16;
    }
  }
}

// Barra de estado de 72 px (antes 64, revisión de Kyrylo del 2026-12-16). 72 y no 74 para seguir la rejilla de 8 px.
// El componente crece 8 px y su contenido baja 4 px para seguir centrado.
function barra72() {
  if (Math.round(barC.height) !== 64) return; // ya hecho
  for (const n of barC.children) {
    if (n.name === 'Grupo izquierda') { n.resize(n.width, 72); n.y = 0; }
    else if (n.height <= 2) n.y = 72 - n.height; // línea inferior
    else n.y += 4;
  }
  barC.resize(barC.width, 72);
}
// Todo lo que está debajo de la barra baja 8 px. Cada nodo movido guarda su y nueva.
// Si un ajuste anterior del plugin lo vuelve a poner en su y vieja, se vuelve a bajar. Así se puede ejecutar varias veces.
function bajarBajoLaBarra(F) {
  const tieneBarra = F.children.some(n => n.type === 'INSTANCE' && n.name === 'Barra de estado' && n.y === 0);
  if (!tieneBarra) return;
  for (const n of F.children) {
    if (n.name === 'Barra de estado') continue;
    if (n.getPluginData('yBarra72') === String(n.y)) continue; // ya bajado
    if (n.y < 64) continue; // capas a pantalla completa
    n.y += 8;
    n.setPluginData('yBarra72', String(n.y));
  }
}

// F01 y F01-I: elegir el rol al entrar. «Piloto» o «Inspector», como los filtros (el elegido en oscuro).
function selectorRol(F, piloto) {
  if (!F) return;
  const viejo = F.findOne(n => n.name === 'Selector de rol');
  if (viejo) viejo.remove();
  const ent = unBoton(F, 'Entrar');
  if (!ent) { informe.push('Sin «Entrar» en ' + codigo(F)); return; }
  const bx = ent.absoluteTransform[0][2] - F.absoluteTransform[0][2];
  const by = ent.absoluteTransform[1][2] - F.absoluteTransform[1][2];
  const w = (ent.width - 16) / 2;
  const sel = rect(F, 'Selector de rol', bx, by - 104, ent.width, 84, null);
  txt(sel, 'Entrar como', 0, 0, 18, G4, false);
  inst(piloto ? pri : sec, sel, 0, 28, w, 56, 'Piloto');
  inst(piloto ? sec : pri, sel, w + 16, 28, w, 56, 'Inspector');
}

// F02 (revisión de Kyrylo):
// - El piloto no va a «Inicio» con el dron en vuelo: fuera «En vuelo · modo manual».
// - La misión activa lleva una descripción corta (datos de E2: 2 km de línea de media tensión, P1 y P2).
// - «Elegir misión» va dentro de la tarjeta de la misión, junto a «Volver al vuelo». En la fila de abajo
//   parecía del mismo grupo que los registros. Abajo queda solo el recuadro «Consultar».
async function inicioPiloto(F) {
  if (!F) return;
  // En «Inicio» el dron está en tierra: la barra no muestra el modo de vuelo (revisión de Kyrylo).
  const barra = F.findOne(n => n.type === 'INSTANCE' && n.name === 'Barra de estado');
  const caja = barra && barra.findOne(n => n.name === 'Caja del modo');
  if (caja) caja.visible = false;
  // En «Inicio» el piloto puede cerrar sesión: «Inicio» y «Cerrar sesión» se ven (estaban ocultos, revisión de Kyrylo 2026-12-16).
  if (barra) {
    const esBoton = t => t.type === 'TEXT' && (t.characters === 'Inicio' || t.characters === 'Cerrar sesión');
    for (const b of barra.findAll(n => n.type === 'INSTANCE' && n.findOne(esBoton))) {
      b.visible = true;
      for (const t of b.findAll(esBoton)) t.visible = true;
    }
  }
  const vuelo = F.findOne(n => n.type === 'TEXT' && n.characters === 'En vuelo · modo manual');
  if (vuelo) {
    const p = vuelo.parent, y0 = vuelo.y;
    const debajo = p.children.filter(n => n.type === 'TEXT' && n.y > y0 + 1).sort((a, b) => a.y - b.y);
    const salto = debajo.length ? debajo[0].y - y0 : 0;
    vuelo.remove();
    for (const n of debajo) n.y -= salto;
  }
  const acceso = F.findOne(n => n.type === 'TEXT' && n.characters.startsWith('Acceso hasta'));
  if (acceso && !F.findOne(n => n.name === 'Descripción de la misión')) {
    const p = acceso.parent;
    await figma.loadFontAsync({ family: 'Inter', style: 'Regular' });
    const d = txt(p, 'Inspección de 2 km de línea de media tensión. 12 waypoints. Puntos de emergencia P1 y P2.',
      acceso.x, acceso.y, 20, G5, false, 840);
    d.name = 'Descripción de la misión';
    acceso.y = d.y + d.height + 12;
  }
  const t1 = F.findOne(n => n.name === 'Título Nueva misión');
  if (t1) t1.remove();
  const em = botonFuera(F, 'Elegir misión'), vv = botonFuera(F, 'Volver al vuelo');
  if (!em || !vv) { informe.push('Faltan botones en F02'); return; }
  const tarjeta = vv.parent;
  const xEm = vv.x + vv.width + 16;
  poner(tarjeta, em, xEm, vv.y);
  em.resize(Math.min(400, tarjeta.width - xEm - 32), vv.height);
  // «Registro de eventos» e «Histórico de vuelos» están en el navegador de la barra: fuera el grupo «Consultar» (H8).
  const box = F.findOne(n => n.name === 'Grupo Consultar');
  if (box) box.remove();
  for (const s of ['Registro de eventos', 'Histórico de vuelos']) { const b = botonFuera(F, s); if (b) b.remove(); }
}

// F10: todas las filas con el mismo peso de letra (la negrita no quería decir nada).
async function inicioInspector(F) {
  if (!F) return;
  for (const t of F.findAll(n => n.type === 'TEXT' && / · /.test(n.characters) && !n.characters.includes('Inspectora'))) {
    let p = t.parent, enInstancia = false;
    while (p && p !== F) { if (p.type === 'INSTANCE') enInstancia = true; p = p.parent; }
    if (enInstancia) continue;
    await figma.loadFontAsync({ family: 'Inter', style: 'Regular' });
    t.fontName = { family: 'Inter', style: 'Regular' };
  }
}

// ---------- Programa principal ----------
async function main() {
  const pagina = figma.root.children.find(p => p.name === 'Wireframes');
  if (!pagina) throw new Error('No encuentro la página «Wireframes»');
  await figma.setCurrentPageAsync(pagina);

  await figma.loadFontAsync({ family: 'Inter', style: 'Regular' });
  await figma.loadFontAsync({ family: 'Inter', style: 'Semi Bold' });
  [barC, pri, sec, dis] = await Promise.all(['13:18', '13:2', '13:4', '13:6'].map(i => figma.getNodeByIdAsync(i)));
  if (!barC || !pri || !sec || !dis) throw new Error('Faltan los componentes (barra 13:18, botones 13:2, 13:4, 13:6)');

  // Barra de estado: «Cerrar sesión» no cabe en una línea en el botón de 140 px.
  // Se bajan los dos botones («Inicio» y «Cerrar sesión») a 16 px en el componente, sin salto de línea, y se centran.
  for (const t of barC.findAll(n => n.type === 'TEXT' && (n.characters === 'Cerrar sesión' || n.characters === 'Inicio'))) {
    await figma.loadFontAsync(t.fontName);
    t.fontSize = 16;
    t.textAutoResize = 'WIDTH_AND_HEIGHT';
    const p = t.parent;
    if (p && p.layoutMode === 'NONE') { t.x = (p.width - t.width) / 2; t.y = (p.height - t.height) / 2; }
  }

  // F07c «Elegir destino»: la opción elegida (P2) se marca con fondo oscuro y texto blanco,
  // igual que los filtros elegidos, para que se vea mejor (revisión de Kyrylo).
  const f07c = pagina.children.find(n => n.name.startsWith('F07c '));
  const elegida = f07c && f07c.findOne(n => n.name === 'Opción P2 · llega con 22 %');
  if (elegida) {
    elegida.fills = [g(G5)];
    for (const t of elegida.findAll(n => n.type === 'TEXT')) {
      await figma.loadFontAsync(t.fontName);
      t.fills = [g(G0)];
    }
  } else informe.push('No encuentro la opción P2 en F07c');

  // Marcos con la alarma de batería (F07b–F07e): la batería es 30 % y para volver hacen falta 41 %.
  // Antes la barra de estado, la telemetría y la barra PNR decían 64 % (revisión de Kyrylo).
  for (const c of ['F07b', 'F07b2', 'F07c', 'F07d', 'F07e']) {
    const F = pagina.children.find(n => n.type === 'FRAME' && n.name.startsWith(c + ' '));
    if (!F) { informe.push('No encuentro ' + c + ' para la batería'); continue; }
    const barra = F.findOne(n => n.type === 'INSTANCE' && n.name === 'Barra de estado');
    if (barra) barra.setProperties({ 'Batería#13:14': 'Batería 30 %' });
    for (const t of F.findAll(n => n.type === 'TEXT' && (n.characters === '64 %' || n.characters === '64 % · 14 min'))) {
      await figma.loadFontAsync(t.fontName);
      t.characters = '30 %';
    }
    const pnr = F.findOne(n => n.name === 'Barra PNR (sobre el mapa)');
    if (pnr) {
      const W = pnr.width;
      const resto = pnr.findOne(n => n.name === 'Batería restante');
      if (resto) resto.resize(Math.round(W * 0.30), resto.height);
      const marca = pnr.findOne(n => n.name === 'Marca PNR');
      if (marca) marca.x = Math.round(W * 0.41) - 2;
      for (const t of pnr.findAll(n => n.type === 'TEXT')) {
        await figma.loadFontAsync(t.fontName);
        if (t.characters === 'Batería 64 %') t.characters = 'Batería 30 %';
        else if (t.characters === 'PNR') t.x = Math.round(W * 0.41) + 8;
        else if (t.characters.startsWith('Margen para volver')) t.characters = 'Faltan 11 % para volver';
      }
    } else informe.push('Sin barra PNR en ' + c);
  }

  // «Vuelo» (revisión de Kyrylo, piloto y usuario de E1): la telemetría en tres grupos,
  // para encontrar un dato de un vistazo, y el vídeo grande como el que dejó Kyrylo en F07a.
  for (const F of pagina.children.filter(n => n.type === 'FRAME' && /^F07[a-i]2? /.test(n.name) && !n.name.startsWith('F07a2 '))) {
    agruparTelemetria(F);
    videoGrande(F);
    await etiquetaPNR(F);
  }

  // Pantallas de inicio y barra (revisión de Kyrylo)
  inicioALaIzquierda();
  await navegador();
  await nombreALaDerecha();
  for (const F of pagina.children.filter(n => n.type === 'FRAME' && /^F1[0145]/.test(n.name))) {
    const b = F.findOne(n => n.type === 'INSTANCE' && n.name === 'Barra de estado');
    if (b) barraInspector(b);
  }
  selectorRol(marco('F01'), true);
  selectorRol(marco('F01-I'), false);
  await inicioPiloto(marco('F02'));
  await inicioInspector(marco('F10'));
  await revisionTeoria(pagina);
  // Borrar lo que dibujó este plugin antes (también restos a medias de F11 hechos con el MCP).
  for (const n of [...pagina.children]) {
    if (/^(F11|F14|F15|F07a2) /.test(n.name) || n.name === 'F15z Informe del plugin' || /^F1[145][a-d]/.test(n.name)) n.remove();
  }

  const nuevos = Object.assign({}, dibujarF11(), dibujarF14(), dibujarF15());
  // Barra de 72 px. Antes de las transiciones: F07a2 se copia de F07a ya bajado.
  barra72();
  await navegadorEnPantallas(pagina); // después de dibujar F11, F14 y F15
  for (const F of pagina.children.filter(n => n.type === 'FRAME' && /^F\d/.test(n.name))) bajarBajoLaBarra(F);
  // El mapa se alinea con el vídeo cuando el vídeo ya está en su sitio final (después de bajar 8 px).
  for (const F of pagina.children.filter(n => n.type === 'FRAME' && /^F07[a-i]2? /.test(n.name) && !n.name.startsWith('F07a2 '))) { mapaAlineado(F); panelYMandos(F); }
  await transiciones();

  // Informe en la página, para ver los avisos sin abrir la consola.
  const ver = verificar(pagina);
  const rep = txt(pagina, 'Informe del plugin · ' + new Date().toLocaleString('es-ES') + '\n' +
    (informe.length ? informe.join('\n') : 'Sin avisos') + '\n\nVerificación de las transiciones\n' + ver.join('\n'),
    0, 5120, 24, G5, false, 1920);
  rep.name = 'F15z Informe del plugin';
  figma.viewport.scrollAndZoomIntoView(Object.values(nuevos));
  return Object.keys(nuevos).length;
}

main()
  .then(n => {
    console.log('Avisos del plugin:', informe);
    const extra = informe.length ? ' · Avisos: ' + informe.length + ' (ver informe)' : '';
    figma.closePlugin('Hecho: ' + n + ' marcos y transiciones' + extra);
  })
  .catch(e => figma.closePlugin('Error: ' + e.message));
