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
    'Usuario#13:10': 'Elena · Inspectora', 'Misión#13:11': 'Sin vuelo activo',
    'Modo#13:15': 'Sin vuelo', 'Enlace#13:12': ' ', 'GPS#13:13': ' ', 'Batería#13:14': ' '
  });
  return b;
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
  const colsHead = [16, 484, 796, 952, 1264, 1576];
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
  const cols = [16, 484, 796, 952, 1264];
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
  D.findOne(n => n.name === 'Fila Peñaltar').findOne(n => n.name === 'Pilotos').characters = 'Javier (72 h)';
  const av = rect(D, 'Aviso', 1280, 88, 608, 56, G1, G5, 2);
  const at = txt(av, 'Acceso concedido a Javier hasta el 18-12 10:00', 16, 0, 20, G5, true);
  at.y = 28 - at.height / 2;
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
  ['Todas (12)', 'Alta (4)', 'Media (5)', 'Baja (3)'].forEach((s, i) =>
    inst(i === 0 ? pri : sec, A, 32 + i * 216, 152, 200, 56, s).name = 'Filtro ' + s);

  const mapa = rect(A, 'Mapa', 32, 224, 1076, 824, G2);
  mapa.clipsContent = true;
  txt(mapa, 'Mapa (ruta volada)', 16, 16, 18, G4, false);
  vector(mapa, 'Ruta volada', 'M 40 770 ' + RUTA.map(p => 'L ' + p[0] + ' ' + p[1]).join(' '), G5, 4);
  const casa = rect(mapa, 'Casa', 24, 754, 32, 32, G0, G5, 2);
  txt(mapa, 'Casa', 64, 756, 18, G5, true);
  RUTA.forEach((p, i) => {
    const n = i + 1, alta = ALTA.includes(n);
    const m = rect(mapa, 'Marcador ' + n, p[0] - 20, p[1] - 20, 40, 40, alta ? G5 : G0, G5, 2);
    m.cornerRadius = 20;
    centerText(m, String(n), 18, alta ? G0 : G5, true);
  });

  const panel = rect(A, 'Panel de detalle', 1124, 152, 764, 896, G1);
  centerText(panel, 'Elige un hallazgo en el mapa', 22, G4, false);

  // F14b · filtro «Alta (4)»
  const B = A.clone();
  B.name = 'F14b · Filtro «Alta (4)»'; B.x = 2120; B.y = 3840; ids.F14b = B;
  B.findOne(n => n.name === 'Filtro Todas (12)').swapComponent(sec);
  B.findOne(n => n.name === 'Filtro Alta (4)').swapComponent(pri);
  B.findAll(n => n.name.startsWith('Marcador ') && !ALTA.includes(Number(n.name.slice(9))))
    .forEach(n => n.remove());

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
  ['Alta', 'Media', 'Baja'].forEach((s, i) => inst(i === 0 ? pri : sec, pc, 16 + i * 156, 344, 140, 48, s).name = 'Prioridad ' + s);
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

  // Vuelo (CU1 y CU2)
  await trasEspera('F07a2', 5, 'F07b');
  for (const c of ['F07a', 'F07a2']) {
    await clic(c, 'Hover', 'F07h');
    await clic(c, 'Aterrizar ya', 'F07d');
    await clic(c, 'Volver a casa', 'F07e');
  }
  await clic('F07b', 'Reconocer', 'F07b2');
  await clic('F07b2', 'Elegir destino', 'F07c');
  await clic('F07c', 'Aterrizar aquí', 'F07d');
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
  ['F01', 'Entrar', 'F02'], ['F01-I', 'Entrar', 'F10'],
  ['F02', 'Volver al vuelo', 'F07a2'], ['F02', 'Elegir misión', 'F00'], ['F02', 'Registro de eventos', 'F00'],
  ['F02', 'Histórico de vuelos', 'F00'], ['F00', 'Volver', 'ATRÁS'],
  ['F10', 'Inspecciones', 'F11a'], ['F10', 'Histórico de revisiones', 'F00'], ['F10', 'Registro de eventos', 'F00'],
  ['F07a2', '(espera)', 'F07b'],
  ['F07a', 'Hover', 'F07h'], ['F07a', 'Aterrizar ya', 'F07d'], ['F07a', 'Volver a casa', 'F07e'],
  ['F07b', 'Reconocer', 'F07b2'], ['F07b2', 'Elegir destino', 'F07c'],
  ['F07c', 'Aterrizar aquí', 'F07d'], ['F07c', 'Volver', 'F07b2'],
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

  // Borrar lo que dibujó este plugin antes (también restos a medias de F11 hechos con el MCP).
  for (const n of [...pagina.children]) {
    if (/^(F11|F14|F15|F07a2) /.test(n.name) || n.name === 'F15z Informe del plugin' || /^F1[145][a-d]/.test(n.name)) n.remove();
  }

  const nuevos = Object.assign({}, dibujarF11(), dibujarF14(), dibujarF15());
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
    const extra = informe.length ? ' · Avisos: ' + informe.length + ' (ver consola)' : '';
    figma.closePlugin('Hecho: ' + n + ' marcos y transiciones' + extra);
  })
  .catch(e => figma.closePlugin('Error: ' + e.message));
