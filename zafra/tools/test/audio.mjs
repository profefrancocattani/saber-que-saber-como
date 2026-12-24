// Banco de prueba de los efectos de sonido (Node, sin navegador).
//   node tools/test/audio.mjs                 todo: tabla, controles y hojas en build/audio/
//   node tools/test/audio.mjs armas peon      solo esos grupos (o nombres de efectos)
//   node tools/test/audio.mjs --wav armas     además exporta WAV
//   node tools/test/audio.mjs --sin-hoja      solo números
import fs from 'fs';
import path from 'path';
import zlib from 'zlib';
import { fileURLToPath, pathToFileURL } from 'url';

const RAIZ = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..');
export const SALIDA = path.join(RAIZ, 'build/audio');
export const FUENTE = process.env.ZAFRA_AUDIO || path.join(RAIZ, 'src/js/30-audio.js');
export const cargar = () => new Function(fs.readFileSync(FUENTE, 'utf8') + '\nreturn Snd;')();

// ============================================================ PNG y letras
const CRC = new Int32Array(256).map((_, n) => { for (let k = 0; k < 8; k++) n = n & 1 ? 0xEDB88320 ^ (n >>> 1) : n >>> 1; return n; });
const crc = b => { let c = -1; for (const x of b) c = CRC[(c ^ x) & 255] ^ (c >>> 8); return (c ^ -1) >>> 0; };
export class Lienzo {
  constructor(w, h, c = [14, 14, 20]) { this.w = w; this.h = h; this.d = new Uint8Array(w * h * 3); for (let i = 0; i < w * h; i++) this.d.set(c, i * 3); }
  px(x, y, c) { if (x >= 0 && y >= 0 && x < this.w && y < this.h) this.d.set(c, ((y | 0) * this.w + (x | 0)) * 3); }
  caja(x, y, w, h, c) { for (let j = 0; j < h; j++) for (let i = 0; i < w; i++) this.px(x + i, y + j, c); }
  texto(x, y, t, c = [220, 220, 225], e = 1) {
    for (const ch of String(t).toUpperCase()) { const g = LETRAS[ch] || LETRAS['?']; for (let r = 0; r < 7; r++) for (let k = 0; k < 5; k++) if (g[r] >> (4 - k) & 1) this.caja(x + k * e, y + r * e, e, e, c); x += 6 * e; }
    return x;
  }
  guardar(f) {
    const w = this.w, h = this.h, raw = Buffer.alloc((w * 3 + 1) * h); for (let y = 0; y < h; y++) Buffer.from(this.d.buffer, y * w * 3, w * 3).copy(raw, y * (w * 3 + 1) + 1);
    const tr = (t, b) => { const o = Buffer.alloc(b.length + 12); o.writeUInt32BE(b.length, 0); o.write(t, 4, 'latin1'); b.copy(o, 8); o.writeUInt32BE(crc(o.subarray(4, 8 + b.length)), 8 + b.length); return o; };
    const ih = Buffer.alloc(13); ih.writeUInt32BE(w, 0); ih.writeUInt32BE(h, 4); ih[8] = 8; ih[9] = 2;
    fs.mkdirSync(path.dirname(f), { recursive: true });
    fs.writeFileSync(f, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), tr('IHDR', ih), tr('IDAT', zlib.deflateSync(raw, { level: 6 })), tr('IEND', Buffer.alloc(0))]));
  }
}
const LETRAS = {}; // letras de 5x7 dibujadas a mano: 7 filas en base 32
for (const [c, f] of Object.entries({
  A: 'ehhvhhh', B: 'uhhuhhu', C: 'ehggghe', D: 'uhhhhhu', E: 'vgguggv', F: 'vgguggg', G: 'ehgnhhe', H: 'hhhvhhh', I: 'e44444e', J: '72222ic', K: 'hikokih', L: 'ggggggv', M: 'hrlhhhh', N: 'hhpljhh', O: 'ehhhhhe',
  P: 'uhhuggg', Q: 'ehhhlid', R: 'uhhukih', S: 'fgge11u', T: 'v444444', U: 'hhhhhhe', V: 'hhhhha4', W: 'hhhllla', X: 'hha4ahh', Y: 'hha4444', Z: 'v1248gv', 0: 'ehjlphe', 1: '4c4444e', 2: 'eh1248v', 3: 'v2421he', 4: '26aiv22', 5: 'vgu11he', 6: '68guhhe',
  7: 'v124888', 8: 'ehhehhe', 9: 'ehhf12c', '_': '000000v', '-': '000v000', '.': '00000cc', ':': '0cc0cc0', '%': 'op248j3', '/': '01248g0', '+': '044v440', ',': '0000c48', '(': '2488842', ')': '8422248', '=': '00v0v00', '#': 'aavavaa', '?': 'eh12404', ' ': '0000000', '|': '4444444', '<': '248g842', '>': '8421248',
})) LETRAS[c] = [...f].map(x => parseInt(x, 32));
const PASOS = [[0, 4, 4, 14], [.2, 40, 14, 86], [.42, 120, 30, 108], [.62, 203, 66, 72], [.8, 246, 140, 32], [1, 252, 246, 180]];
export const calor = v => { v = Math.max(0, Math.min(1, v)); let i = 1; while (PASOS[i][0] < v) i++; const a = PASOS[i - 1], b = PASOS[i], u = (v - a[0]) / (b[0] - a[0]); return [1, 2, 3].map(k => a[k] + (b[k] - a[k]) * u); };

// ============================================================ Análisis
export function fft(re, im) {
  const n = re.length; for (let i = 1, j = 0; i < n; i++) { let b = n >> 1; for (; j & b; b >>= 1) j ^= b; j ^= b; if (i < j) { [re[i], re[j]] = [re[j], re[i]]; [im[i], im[j]] = [im[j], im[i]]; } }
  for (let l = 2; l <= n; l <<= 1) { const h = l >> 1, a = -2 * Math.PI / l; for (let k = 0; k < h; k++) { const c = Math.cos(a * k), s = Math.sin(a * k); for (let i = k; i < n; i += l) { const j = i + h, x = re[j] * c - im[j] * s, y = re[j] * s + im[j] * c; re[j] = re[i] - x; im[j] = im[i] - y; re[i] += x; im[i] += y; } } }
}
const VENTANAS = {};
export function espectro(b, centro, N) { // potencia por banda, ventana de Hann
  const w = VENTANAS[N] ||= Float64Array.from({ length: N }, (_, i) => .5 - .5 * Math.cos(2 * Math.PI * (i + .5) / N)), re = new Float64Array(N), im = new Float64Array(N), o = Math.round(centro - N / 2);
  for (let i = 0; i < N; i++) { const k = o + i; if (k >= 0 && k < b.length) re[i] = b[k] * w[i]; }
  fft(re, im); const p = new Float64Array(N / 2); for (let i = 0; i < N / 2; i++) p[i] = (re[i] * re[i] + im[i] * im[i]) * 16 / (N * N) / 2; return p;
}
// Espectrograma con eje de alturas logarítmico: ventana larga para graves, corta para agudos
export function dibujarEspectro(L, b, sr, x0, y0, w, h, { fmin = 40, fmax = 11000, piso = -84, techo = -14, corte = 700 } = {}) {
  const dt = b.length / w;
  for (let x = 0; x < w; x++) {
    const c = (x + .5) * dt, A = espectro(b, c, 1024), B = espectro(b, c, 256);
    for (let y = 0; y < h; y++) {
      const f = fmin * Math.pow(fmax / fmin, 1 - (y + .5) / h), g = f < corte, P = g ? A : B, N = g ? 1024 : 256, k = f * N / sr, i = Math.min(P.length - 2, k | 0), u = k - i, p = P[i] * (1 - u) + P[i + 1] * u;
      L.px(x0 + x, y0 + y, calor((10 * Math.log10(p + 1e-12) - piso + (g ? 0 : -5)) / (techo - piso)));
    }
  }
}
export const dB = x => 20 * Math.log10(Math.max(1e-9, x));
export function medir(b, sr) {
  let pico = 0, e = 0, dc = 0; for (const x of b) { pico = Math.max(pico, Math.abs(x)); e += x * x; dc += x; }
  const n = b.length, V = Math.round(sr * .05); let max50 = 0, s = 0; for (let i = 0; i < n; i++) { s += b[i] * b[i]; if (i >= V) s -= b[i - V] * b[i - V]; max50 = Math.max(max50, s); }
  // reparto del espectro sobre todo el sonido
  let tot = 0, cen = 0, gr = 0, md = 0, ag = 0, lg = 0, pl = 0, cu = 0; const N = 1024;
  for (let c = 0; c < n + 512; c += 512) { const P = espectro(b, c, N); for (let i = 1; i < P.length; i++) { const f = i * sr / N; tot += P[i]; cen += P[i] * f; if (f < 160) gr += P[i]; else if (f < 2000) md += P[i]; else ag += P[i]; lg += Math.log(P[i] + 1e-14); pl += P[i]; cu++; } }
  // duración útil: hasta 40 dB debajo del máximo local
  let ult = 0; const h = Math.round(sr * .01); let mx = 0; const env = []; for (let i = 0; i < n; i += h) { let q = 0; const m = Math.min(n, i + h); for (let j = i; j < m; j++) q += b[j] * b[j]; q = Math.sqrt(q / h); env.push(q); mx = Math.max(mx, q); } env.forEach((q, i) => { if (q > mx * .01) ult = i; });
  return { dur: n / sr, pico, rms: Math.sqrt(e / n), max50: Math.sqrt(max50 / Math.min(V, n)), cen: cen / tot, grave: gr / tot, medio: md / tot, agudo: ag / tot, plano: Math.exp(lg / cu) / (pl / cu), util: (ult + 1) * .01, ini: Math.abs(b[0]), fin: Math.abs(b[n - 1]), dc: dc / n, env };
}
export function wav(f, canales, sr) {
  const n = canales[0].length, c = canales.length, o = Buffer.alloc(44 + n * c * 2); o.write('RIFF', 0); o.writeUInt32LE(36 + n * c * 2, 4); o.write('WAVEfmt ', 8); o.writeUInt32LE(16, 16); o.writeUInt16LE(1, 20); o.writeUInt16LE(c, 22); o.writeUInt32LE(sr, 24); o.writeUInt32LE(sr * c * 2, 28); o.writeUInt16LE(c * 2, 32); o.writeUInt16LE(16, 34); o.write('data', 36); o.writeUInt32LE(n * c * 2, 40);
  for (let i = 0; i < n; i++) for (let k = 0; k < c; k++) o.writeInt16LE(Math.max(-32768, Math.min(32767, Math.round(canales[k][i] * 32767))), 44 + (i * c + k) * 2); fs.mkdirSync(path.dirname(f), { recursive: true }); fs.writeFileSync(f, o);
}

// ============================================================ Grupos
const ESP = ['peon', 'capataz', 'perro', 'luzmala', 'almamula', 'calderero', 'viuda', 'familiar'], ACC = ['ve', 'ataca', 'dolor', 'muere', 'idle'];
export const GRUPOS = {
  armas: 'machete machete_hit machete_pared revolver gatillo trabuco trabuco_carga remachadora remachadora_vapor lanzamelaza farol_carga farol_rayo cambio',
  impactos: 'rebote impacto impacto_fibra critico explosion melaza_splash chispazo',
  jugador: 'paso paso_chapa salto caida dolor muerte uso_no pulso',
  objetos: 'item arma ficha poder secreto fogon ui_mover ui_ok ui_no conteo',
  mundo: 'puerta_abre puerta_cierra puerta_traba montacargas montacargas_fin palanca prensa portal',
  lazos: 'fuego vapor melaza viento maquina grillos cinta cadena',
  ataques: 'fija lanza llamarada embestida mortero silbido escudo',
};
for (const e of ESP) GRUPOS[e] = ACC.map(a => e + '_' + a).join(' ');
for (const k in GRUPOS) GRUPOS[k] = GRUPOS[k].split(' ');

// Terminan de golpe a propósito: la carga y la cuerda se cortan con el disparo, la viuda muerde las sílabas, los otros son chasquidos
const CORTE = /^(farol_carga|fija|viuda_|ui_mover|chispazo|cambio)/;

// ¿Se distinguen las especies con los ojos cerrados? Huella de cada voz: 14 bandas, forma en el tiempo, aspereza y temblor
function huella(b, sr) {
  const N = 1024, B = new Float64Array(14), env = []; let lg = 0, pl = 0, cu = 0;
  for (let c = 0; c < b.length; c += 256) { const P = espectro(b, c, N); let e = 0; for (let i = 2; i < P.length; i++) { const f = i * sr / N, k = Math.floor(14 * Math.log(f / 60) / Math.log(11000 / 60)); if (k >= 0 && k < 14) B[k] += P[i]; e += P[i]; lg += Math.log(P[i] + 1e-14); pl += P[i]; cu++; } env.push(Math.sqrt(e)); }
  const mB = Math.max(...B), v = [...B].map(x => Math.max(-40, 10 * Math.log10(x / mB + 1e-9)) / 8), mE = Math.max(...env);
  for (let k = 0; k < 8; k++) { const a = env.slice(k * env.length / 8 | 0, Math.max(1, (k + 1) * env.length / 8 | 0)); v.push(Math.max(-30, dB(a.reduce((x, y) => x + y, 0) / a.length / mE)) / 10); }
  const med = env.reduce((x, y) => x + y, 0) / env.length, fr = sr / 256;      // temblor de volumen entre 3 y 40 vibraciones por segundo
  for (const f of [3, 5, 8, 13, 21, 34]) { let c = 0, z = 0; env.forEach((x, i) => { const w = (x - med) * (.5 - .5 * Math.cos(2 * Math.PI * i / env.length)); c += w * Math.cos(2 * Math.PI * f * i / fr); z += w * Math.sin(2 * Math.PI * f * i / fr); }); v.push(Math.min(2.5, Math.hypot(c, z) / env.length / med * 12)); }
  v.push(Math.log10(Math.exp(lg / cu) / (pl / cu) + 1e-8) / 1.2, b.length / sr); return v;
}
function especies(I, sr, fallas) {
  console.log('\nespecies: par más parecido en cada acción (la referencia es la distancia entre variantes de una misma especie)');
  const H = {}, D = (a, b) => Math.sqrt(a.reduce((t, x, i) => t + (x - b[i]) ** 2, 0)); let igual = [];
  for (const e of ESP) for (const a of ACC) H[e + '_' + a] = I.BANCO[e + '_' + a].map(s => huella(I.muestras(s), sr));
  for (const e of ESP) for (const a of ['dolor', 'muere']) { const h = H[e + '_' + a]; for (let i = 1; i < h.length; i++) igual.push(D(h[0], h[i])); }
  const ref = igual.reduce((a, b) => a + b, 0) / igual.length; console.log(`  referencia ${ref.toFixed(2)} (máxima ${Math.max(...igual).toFixed(2)})`);
  for (const a of ACC) { let p = [1e9]; for (let i = 0; i < 8; i++) for (let j = i + 1; j < 8; j++) for (const x of H[ESP[i] + '_' + a]) for (const y of H[ESP[j] + '_' + a]) { const d = D(x, y); if (d < p[0]) p = [d, ESP[i], ESP[j]]; } console.log(`  ${a.padEnd(6)} ${p[1]} / ${p[2]}: ${p[0].toFixed(2)}, ${(p[0] / ref).toFixed(1)} veces la referencia`); if (p[0] < ref * 1.3) fallas.push(`${a}: ${p[1]} y ${p[2]} se confunden`); }
}

function hoja(nombre, items, sr) { // items: [{t, b, m}]
  const CW = 300, CH = 216, COL = Math.min(4, items.length), FIL = Math.ceil(items.length / COL), L = new Lienzo(COL * CW + 8, FIL * CH + 8);
  items.forEach(({ t, b, m }, i) => {
    const x = 8 + (i % COL) * CW, y = 8 + (i / COL | 0) * CH, w = CW - 40, hE = 140, hO = 34;
    L.texto(x, y, t, [255, 214, 120]); L.texto(x, y + 10, `${(m.dur * 1000).toFixed(0)}MS P${m.pico.toFixed(2)} M50 ${dB(m.max50).toFixed(0)}DB C${m.cen.toFixed(0)} G${(m.grave * 100).toFixed(0)}%`, [150, 155, 170]);
    L.caja(x, y + 20, w, hO, [24, 26, 36]); // onda
    for (let k = 0; k < w; k++) { let a = 0, z = 0; for (let j = k * b.length / w | 0; j < (k + 1) * b.length / w; j++) { a = Math.max(a, b[j]); z = Math.min(z, b[j]); } const y1 = y + 20 + hO / 2 - a * hO / 2, y2 = y + 20 + hO / 2 - z * hO / 2; for (let q = y1 | 0; q <= y2; q++) L.px(x + k, q, [120, 200, 170]); }
    dibujarEspectro(L, b, sr, x, y + 56, w, hE);
    for (const f of [100, 1000, 10000]) { const yy = y + 56 + hE * (1 - Math.log(f / 40) / Math.log(11000 / 40)); L.caja(x + w, yy | 0, 3, 1, [200, 200, 200]); L.texto(x + w + 5, (yy | 0) - 3, f >= 1000 ? f / 1000 + 'K' : f, [130, 135, 150]); }
    const paso = b.length / sr > 1.2 ? .5 : b.length / sr > .5 ? .2 : .1; for (let s = paso; s < b.length / sr; s += paso) L.caja(x + s * sr / b.length * w | 0, y + 56 + hE, 1, 4, [200, 200, 200]);
  });
  const f = path.join(SALIDA, `hoja_${nombre}.png`); L.guardar(f); return f;
}

// ============================================================ Corrida
export function preparar(Snd, ms = 1e9) { let n = 0, peor = 0, t = 0; while (!Snd.ready && n++ < 1e6) { const a = performance.now(); Snd.prepare(ms); const d = performance.now() - a; t += d; peor = Math.max(peor, d); } return { n, peor, t }; }
function principal() {
  const arg = process.argv.slice(2), ops = arg.filter(a => a.startsWith('--')), sel = arg.filter(a => !a.startsWith('--')), fallas = [], aviso = [];
  const calienta = cargar(); preparar(calienta); // primera pasada: compila; se informan las dos
  const frio = Object.values(calienta._int.TIEMPO).reduce((a, b) => a + b, 0);
  const Snd = cargar(), I = Snd._int, tot = preparar(Snd), sr = I.SR;
  const grupos = sel.length ? sel.map(s => GRUPOS[s] ? [s, GRUPOS[s]] : [s, [s]]) : Object.entries(GRUPOS);
  const pedidos = new Set(Object.values(GRUPOS).flat());
  if (!sel.length) { for (const n of pedidos) if (!Snd.names.includes(n)) fallas.push('falta el efecto ' + n); for (const n of Snd.names) if (!pedidos.has(n)) aviso.push('efecto fuera de contrato: ' + n); }
  let bytes = 0; for (const n in I.BANCO) for (const s of I.BANCO[n]) bytes += I.muestras(s).length * 4;
  for (const [g, noms] of grupos) {
    const items = []; console.log(`\n== ${g}\n${'efecto'.padEnd(20)} var   dur  útil  pico  RMS  max50 centro grave medio agudo  plano   ms`);
    for (const n of noms) {
      if (!I.BANCO[n]) continue;
      I.BANCO[n].forEach((s, v) => {
        const b = I.muestras(s), m = medir(b, sr), lz = !!(I.FX[n]?.l || I.FX[n]?.lz);
        console.log(`${n.padEnd(20)} ${v + 1}/${I.BANCO[n].length} ${m.dur.toFixed(2).padStart(6)} ${m.util.toFixed(2).padStart(5)} ${m.pico.toFixed(2).padStart(5)} ${dB(m.rms).toFixed(1).padStart(5)} ${dB(m.max50).toFixed(1).padStart(5)} ${m.cen.toFixed(0).padStart(5)} ${(m.grave * 100).toFixed(0).padStart(4)}% ${(m.medio * 100).toFixed(0).padStart(4)}% ${(m.agudo * 100).toFixed(0).padStart(4)}% ${m.plano.toExponential(0).padStart(7)} ${(I.TIEMPO[n] / I.BANCO[n].length).toFixed(1).padStart(5)}`);
        if (!(m.pico > .01) || !isFinite(m.rms)) fallas.push(`${n}: mudo o roto`);
        if (m.pico > .98) fallas.push(`${n}: pico ${m.pico.toFixed(3)}`);
        if (Math.abs(m.dc) > .01) fallas.push(`${n}: continua ${m.dc.toFixed(3)}`);
        if (!lz) { if (m.ini > .02) fallas.push(`${n}: clic al inicio ${m.ini.toFixed(3)}`); if (m.fin > .004) fallas.push(`${n}: clic al final ${m.fin.toFixed(3)}`); const q = m.env.slice(-4, -1); if (Math.max(...q) > Math.max(...m.env) * .1 && !CORTE.test(n)) aviso.push(`${n}: cola cortada (${dB(Math.max(...q) / Math.max(...m.env)).toFixed(0)} dB al final)`); }
        else { let salto = 0, tipico = 0; for (let i = 1; i < b.length; i++) tipico = Math.max(tipico, Math.abs(b[i] - b[i - 1])); salto = Math.abs(b[0] - b[b.length - 1]); if (salto > tipico) fallas.push(`${n}: salto en la costura`); }
        if (v === 0 || sel.length) items.push({ t: n + (I.BANCO[n].length > 1 ? ` ${v + 1}/${I.BANCO[n].length}` : ''), b, m });
        if (ops.includes('--wav')) wav(path.join(SALIDA, `fx_${n}_${v + 1}.wav`), [b], sr);
      });
    }
    if (items.length && !ops.includes('--sin-hoja')) console.log('hoja', hoja(g, items, sr));
  }
  if (!sel.length) especies(I, sr, fallas);
  const fxMs = Object.entries(I.TIEMPO).filter(([n]) => I.FX[n]).reduce((a, [, t]) => a + t, 0), seg = Object.entries(I.BANCO).filter(([n]) => I.FX[n]).reduce((a, [, l]) => a + l.reduce((x, s) => x + I.muestras(s).length, 0), 0) / sr;
  console.log(`\nefectos: ${Object.keys(I.FX).length}, ${seg.toFixed(1)} s de sonido en ${fxMs.toFixed(0)} ms (primera pasada en frío: ${frio.toFixed(0)} ms con instrumentos). Memoria total ${(bytes / 1048576).toFixed(2)} MB`);
  if (bytes > 14 * 1048576) fallas.push('más de 14 MB'); if (frio > 2500) fallas.push('más de 2,5 s de cálculo');
  console.log('pasos más largos (ms): ' + Object.entries(I.PASO).sort((a, b) => b[1] - a[1]).slice(0, 6).map(([n, t]) => `${n} ${t.toFixed(1)}`).join(', '));
  // tandas cortas: ¿prepare(ms) respeta el límite?
  for (const ms of [4, 8, 16]) { const S = cargar(), ds = []; let ant = 0; while (!S.ready) { const a = performance.now(), p = S.prepare(ms); ds.push(performance.now() - a); if (p < ant - 1e-9) fallas.push('el progreso retrocede'); ant = p; } ds.sort((a, b) => a - b); console.log(`prepare(${ms}): ${ds.length} llamadas, mediana ${ds[ds.length >> 1].toFixed(1)} ms, p95 ${ds[ds.length * .95 | 0].toFixed(1)}, peor ${ds[ds.length - 1].toFixed(1)}`); }
  for (const a of aviso) console.log('aviso:', a);
  for (const f of new Set(fallas)) console.log('FALLA:', f);
  console.log(fallas.length ? `\n${fallas.length} fallas` : '\nTodo en orden'); process.exitCode = fallas.length ? 1 : 0;
}
if (process.argv[1] && import.meta.url === pathToFileURL(process.argv[1]).href) principal();
