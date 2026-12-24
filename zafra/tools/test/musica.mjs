// Banco de prueba de la música y de la API en un navegador real.
//   node tools/test/musica.mjs teoria [pistas]        compases, escalas, choques entre voces y registros (sin navegador)
//   node tools/test/musica.mjs pistas l1 l2 [--calma] exporta WAV a build/audio/ y mide secciones, pico, bombo y silencios
//   node tools/test/musica.mjs api 1                  contrato, polifonía, espacial, volumen, lazos, navegador viejo, sin AudioContext
//   node tools/test/musica.mjs api 2                  trabas de 200 ms, cambios de pista, pico con tiroteo, iOS, pestaña oculta, carga a medias
import fs from 'node:fs';
import path from 'node:path';
import { createRequire } from 'node:module';
import { pathToFileURL } from 'node:url';
import { SALIDA, FUENTE, cargar, Lienzo, fft, dB, wav, dibujarEspectro } from './audio.mjs';

const PISTAS = ['menu', 'l1', 'l2', 'l3', 'l4', 'l5', 'jefe', 'conteo', 'final'];
const problemas = [];
const mal = t => { problemas.push(t); console.log('  FALLA  ' + t); };
const bien = t => console.log('  bien   ' + t);
const revisa = (cond, t, extra = '') => cond ? bien(t + (extra ? ': ' + extra : '')) : mal(t + (extra ? ': ' + extra : ''));

// ============================================================ Teoría
const NOM = 'do do# re re# mi fa fa# sol sol# la la# si'.split(' ');
const escala = s => new Set(s.split(' ').map(x => NOM.indexOf(x)));
// Notas permitidas por pista: la escala y los cromatismos buscados
const ESCALAS = {
  menu: 'la si do re re# mi fa fa# sol sol# do#', l1: 'mi fa fa# sol la la# si do re re#', l2: 're re# mi fa sol sol# la la# do do#', l3: 'do do# re re# fa fa# sol sol# la# si mi',
  l4: 'sol sol# la la# si do do# re re# mi fa fa#', l5: 'si re# fa# do fa la#', jefe: 're re# mi fa fa# sol sol# la la# si do do#', conteo: 'la si do re mi fa fa# sol sol#', final: 're mi fa# sol la si do# la# do',
};
const ACORDE = { tapada: [0, 7, 12], guitarra: [0, 7, 12], rasgMay: [0, 7, 12, 16, 19], rasgMen: [0, 7, 12, 15, 19] };
function teoria(Snd, lista) {
  const I = Snd._int; let total = 0;
  for (const nom of lista) {
    const P = I.PISTAS[nom], C = I.compila(nom), S = escala(ESCALAS[nom]); console.log('\n' + nom + '  ' + P.orden + '  ' + P.ppm + ' pulsos/min, ' + (C.orden.slice(C.vuelta).reduce((a, s) => a + s.n, 0) * C.dp).toFixed(1) + ' s por vuelta');
    const usos = {}, regs = {}; let peor = [];
    for (const k in P.sec) {
      const D = P.sec[k], S0 = D.de ? { ...P.sec[D.de], ...D } : D, n = S0.n || S0.c * 12;
      // 1. Cada patrón cierra justo y las barras caen en compás
      for (const c in P.can) {
        const s = S0[c]; if (!s) continue; total++; const perc = /^[XxoRr,.|\s]+$/.test(s); let p = 0, d = 2;
        for (const t of s.replace(/\|/g, ' | ').split(/\s+/).filter(Boolean)) { if (t === '|') { if (p % 12 && n % 12 === 0) mal(`${nom}.${k}.${c}: barra corrida en el paso ${p}`); } else if (perc) p += t.length; else { const m = /^[a-g.][#b]?\d?(?::(\d+))?/.exec(t); if (m[1]) d = +m[1]; p += d; } }
        if (p > n || n % p && !(perc && n % 12)) mal(`${nom}.${k}.${c}: suma ${p} pasos y la sección tiene ${n}`);
      }
      for (const c in S0) if (!P.can[c] && !['c', 'n', 'v', 'de'].includes(c)) mal(`${nom}.${k}: canal desconocido ${c}`);
      // 2. Escala, registro y choques
      const ev = I.compila(nom).orden.find(x => x.k === k)?.ev; if (!ev) { mal(`${nom}.${k}: sección sin usar`); continue; }
      const voces = [];
      for (const e of ev) {
        if (e.m === null) continue; const can = C.can[e.c], ins = can.s[e.z]; if (can.a) continue; const D0 = I.INS[ins], m = e.m + can.t;
        for (const x of [e.m, e.g]) if (x !== null) { if (!S.has(((x % 12) + 12) % 12)) mal(`${nom}.${k}.${can.k}: ${NOM[x % 12]} fuera de la escala (paso ${e.p})`); usos[NOM[x % 12]] = (usos[NOM[x % 12]] || 0) + 1; }
        const r = 2 ** ((m - D0.b) / 12), g = regs[ins] = regs[ins] || [9, 0]; g[0] = Math.min(g[0], r); g[1] = Math.max(g[1], r);
        for (const h of ACORDE[ins] || [0]) voces.push({ m: m + h, a: e.p, z: e.p + e.d * (e.k ? .5 : 1), can: can.k, i: can.i, base: h === 0, corto: e.k || ins === 'tapada' });
      }
      // choque: dos voces a un semitono (o séptima mayor, o novena menor) durante 3 pasos o más
      let malos = 0; const vistos = {};
      for (let i = 0; i < voces.length; i++) for (let j = i + 1; j < voces.length; j++) {
        const a = voces[i], b = voces[j]; if (a.can === b.can) continue; const d = Math.abs(a.m - b.m), ov = Math.min(a.z, b.z) - Math.max(a.a, b.a); if (ov < 3 || d % 12 !== 1 && d % 12 !== 11 || d > 26) continue;
        const cl = [a.can, b.can].sort().join('+') + ' ' + Math.floor(Math.max(a.a, b.a) / 12 + 1); if (vistos[cl]) { vistos[cl].ov = Math.max(vistos[cl].ov, ov); continue; } vistos[cl] = { ov, t: `${k}${Math.floor(Math.max(a.a, b.a) / 12) + 1} paso ${Math.max(a.a, b.a) % 12}: ${a.can} ${NOM[a.m % 12]}${Math.floor(a.m / 12) - 1} con ${b.can} ${NOM[b.m % 12]}${Math.floor(b.m / 12) - 1}, ${ov} pasos (${(ov * C.dp).toFixed(2)} s)` }; malos += ov;
      }
      const L = Object.values(vistos).sort((a, b) => b.ov - a.ov); peor.push(...L.map(x => ({ ...x, s: x.ov * C.dp })));
      // barro: dos fundamentales graves a menos de una tercera
      for (let i = 0; i < voces.length; i++) for (let j = i + 1; j < voces.length; j++) { const a = voces[i], b = voces[j]; if (a.can !== b.can && a.base && b.base && a.m < 45 && b.m < 45 && a.m !== b.m && Math.abs(a.m - b.m) < 4 && Math.min(a.z, b.z) - Math.max(a.a, b.a) >= 3) mal(`${nom}.${k}: graves encimados ${a.can}/${b.can} paso ${Math.max(a.a, b.a)}`); }
    }
    peor.sort((a, b) => b.s - a.s); console.log('  choques de semitono de más de 0,3 s: ' + peor.filter(x => x.s > .3).length); for (const x of peor.filter(x => x.s > .3).slice(0, 14)) console.log('    ' + x.t);
    console.log('  notas: ' + Object.entries(usos).sort((a, b) => b[1] - a[1]).map(([n, c]) => n + ' ' + c).join(', '));
    console.log('  velocidades de lectura: ' + Object.entries(regs).map(([n, g]) => `${n} ${g[0].toFixed(2)}-${g[1].toFixed(2)}`).join(', '));
    for (const n in regs) if (regs[n][0] < .3 || regs[n][1] > 3.6) mal(`${nom}: ${n} estirado de más (${regs[n].map(x => x.toFixed(2))})`);
  }
  console.log(`\n${total} patrones revisados`);
}

// ============================================================ Render en el navegador
const requiere = createRequire(import.meta.url);
async function abrir(antes) {
  const { chromium } = requiere('playwright'), nav = await chromium.launch(), pag = await nav.newPage();
  const consola = []; pag.on('console', m => consola.push(m.type() + ': ' + m.text())); pag.on('pageerror', e => consola.push('error: ' + e.message));
  if (antes) { await pag.addInitScript(antes); await pag.goto('about:blank'); }
  await pag.setContent('<!doctype html><title>prueba</title><button id=b style="width:200px;height:200px">tocar</button>');
  await pag.addScriptTag({ content: fs.readFileSync(FUENTE, 'utf8') });
  await pag.evaluate(() => { window.w = ms => new Promise(r => setTimeout(r, ms)); document.getElementById('b').onclick = () => Snd.init(); });
  return { nav, pag, consola };
}
// Toca la pista con el motor y la mesa reales dentro de un OfflineAudioContext, latiendo cada 25 ms como en el juego
const renderiza = (pag, nom, inten, seg, sr) => pag.evaluate(async ([nom, inten, seg, sr]) => {
  while (!Snd.ready) Snd.prepare(1e4);
  const I = Snd._int, cx = new OfflineAudioContext(2, seg * sr | 0, sr), M = I.Musica(cx, I.mesa(cx, cx.destination).mu); M.ya(inten); M.tocar(nom, .05);
  for (let k = 0; k * .025 < seg - .05; k++) cx.suspend(k * .025).then(() => { M.tick(); cx.resume(); });
  const t0 = performance.now(), b = await cx.startRendering(), ms = performance.now() - t0, a = b.getChannelData(0), z = b.getChannelData(1), o = new Int16Array(a.length * 2);
  for (let i = 0; i < a.length; i++) { o[2 * i] = Math.max(-1, Math.min(1, a[i])) * 32767; o[2 * i + 1] = Math.max(-1, Math.min(1, z[i])) * 32767; }
  const u = new Uint8Array(o.buffer); let s = ''; for (let i = 0; i < u.length; i += 32768) s += String.fromCharCode.apply(null, u.subarray(i, i + 32768));
  return { s: btoa(s), ms, R: { maximo: M.R.maximo, notas: M.R.notas, salteadas: M.R.salteadas, falta: M.R.falta, tarde: M.R.tarde, fijos: M.R.fijos } };
}, [nom, inten, seg, sr]);
const separa = s => { const b = Buffer.from(s, 'base64'), n = b.length / 4, a = new Float32Array(n), z = new Float32Array(n); for (let i = 0; i < n; i++) { a[i] = b.readInt16LE(i * 4) / 32767; z[i] = b.readInt16LE(i * 4 + 2) / 32767; } return [a, z]; };
const mitad = b => { const o = new Float32Array(b.length >> 1); for (let i = 1; i < o.length - 1; i++) o[i] = (b[2 * i - 1] + 2 * b[2 * i] + b[2 * i + 1]) / 4; return o; };

// Bandas en tercios de octava y golpes por segundo de un tramo
const N = 4096, VEN = Float64Array.from({ length: N }, (_, i) => .5 - .5 * Math.cos(2 * Math.PI * i / N));
function perfil(b, sr, a, z) {
  const banda = new Float64Array(28); let peso = 0, suma = 0;
  for (let i = a; i + N < z; i += N >> 1) {
    const re = new Float64Array(N), im = new Float64Array(N); for (let j = 0; j < N; j++) re[j] = b[i + j] * VEN[j]; fft(re, im);
    for (let k = 2; k < N / 2; k++) { const p = re[k] ** 2 + im[k] ** 2, f = k * sr / N, q = Math.round(3 * Math.log2(f / 31)); if (q >= 0 && q < 28) banda[q] += p; suma += p * f; peso += p; }
  }
  // golpes: subidas del espectro en 20 bandas, cada 12 ms
  const flu = [], M = 1024, H = 512; let prev = null;
  for (let i = a; i + M < z; i += H) {
    const re = new Float64Array(M), im = new Float64Array(M), L = new Float64Array(20); for (let j = 0; j < M; j++) re[j] = b[i + j] * VEN[j * 4]; fft(re, im);
    for (let k = 1; k < M / 2; k++) L[Math.min(19, Math.max(0, Math.round(2.4 * Math.log2(k * sr / M / 43))))] += re[k] ** 2 + im[k] ** 2;
    const l = L.map(x => Math.log10(x + 1e-3)); if (prev) { let s = 0; for (let k = 0; k < 20; k++) s += Math.max(0, l[k] - prev[k]); flu.push(s); } prev = l;
  }
  let gol = 0; for (let i = 3; i < flu.length - 3; i++) { let m = 0, n = 0; for (let j = Math.max(0, i - 20); j < Math.min(flu.length, i + 20); j++) { m += flu[j]; n++; } if (flu[i] > m / n * 1.7 + .5 && flu[i] >= Math.max(flu[i - 1], flu[i - 2], flu[i - 3], flu[i + 1], flu[i + 2], flu[i + 3])) gol++; }
  let r = 0, pico = 0; for (let i = a; i < z; i++) { r += b[i] ** 2; pico = Math.max(pico, Math.abs(b[i])); }
  const T = banda.reduce((x, y) => x + y, 1e-12); return { rms: Math.sqrt(r / (z - a)), pico, cen: suma / Math.max(1e-12, peso), gol: gol / ((z - a) / sr), banda: banda.map(x => 10 * Math.log10(x / T + 1e-6)), grave: 10 * Math.log10(banda.slice(1, 7).reduce((x, y) => x + y, 0) / T) };
}
const distancia = (p, q) => { let s = 0; for (let i = 0; i < 24; i++) s += (p.banda[i] - q.banda[i]) ** 2; return Math.sqrt(s / 24) + Math.abs(p.gol - q.gol) * .8 + Math.abs(dB(p.rms) - dB(q.rms)) * .5; };
// Bombo: golpes en 45-115 Hz (pasabajos de un polo por dos y comparación con la media)
function bombos(b, sr, a, z) { let x = 0, y = 0, h = 0, n = 0, m = 0, lento = 0, alto = false; const k = 1 - Math.exp(-2 * Math.PI * 105 / sr), kh = 1 - Math.exp(-2 * Math.PI * 40 / sr); for (let i = a; i < z; i++) { x += (b[i] - x) * k; y += (x - y) * k; h += (y - h) * kh; const e = Math.abs(y - h); m += (e - m) * (e > m ? .02 : .0006); lento += (m - lento) * .00012; if (!alto && m > lento * 1.45 && m > .012) { n++; alto = true; } else if (m < lento * 1.05) alto = false; } return n / ((z - a) / sr); }
// Silencios: tramos de más de 0,45 s por debajo de -46 dB
function huecos(b, sr) { const W = sr * .05 | 0, L = []; let ini = -1; for (let i = 0; i + W < b.length; i += W) { let e = 0; for (let j = 0; j < W; j++) e += b[i + j] ** 2; const q = Math.sqrt(e / W) < .005; if (q && ini < 0) ini = i; if (!q && ini >= 0) { if (i - ini > .45 * sr) L.push([ini / sr, i / sr]); ini = -1; } } return L; }

async function pistas(lista, sinTension) {
  const Snd = cargar(), I = Snd._int, { nav, pag, consola } = await abrir(), SRR = 44100, res = [];
  try {
    for (const nom of lista) {
      const C = I.compila(nom), pasos = C.orden.reduce((a, s) => a + s.n, 0), intro = C.orden.slice(0, C.vuelta).reduce((a, s) => a + s.n, 0), largo = pasos * C.dp, seg = Math.min(110, largo + 3);
      const hoja = new Lienzo(1330, sinTension ? 250 : 470); let calma = null;
      for (const inten of sinTension ? [0] : [0, 1]) {
        const t0 = performance.now(), q = await renderiza(pag, nom, inten, seg, SRR), [a, z] = separa(q.s), mono = a.map((x, i) => (x + z[i]) / 2);
        let pico = 0; for (let i = 0; i < a.length; i++) pico = Math.max(pico, Math.abs(a[i]), Math.abs(z[i]));
        wav(path.join(SALIDA, nom + (inten ? '_tension' : '') + '.wav'), inten ? [mitad(mono)] : [mitad(a), mitad(z)], SRR / 2);
        console.log(`\n${nom} intensidad ${inten}: ${largo.toFixed(1)} s (vuelta ${((pasos - intro) * C.dp).toFixed(1)}), pico ${pico.toFixed(3)}, ${q.R.notas} notas, nodos vivos máx ${q.R.maximo}, salteadas ${q.R.salteadas}, tarde ${q.R.tarde}, render ${((performance.now() - t0) / 1000).toFixed(1)} s`);
        if (pico >= .98) mal(`${nom}: pico ${pico.toFixed(3)}`); if (q.R.maximo > 40) mal(`${nom}: ${q.R.maximo} nodos`); if (q.R.salteadas) mal(`${nom}: ${q.R.salteadas} notas salteadas por falta de nodos ${JSON.stringify(q.R.falta)}`); if (q.R.tarde) mal(`${nom}: ${q.R.tarde} notas tarde`);
        let t = .05; const P = {}, marcas = []; let antes = null;
        for (const s of C.orden) {
          const i0 = t * SRR | 0, i1 = Math.min(mono.length, (t + s.n * C.dp) * SRR | 0), p = perfil(mono, SRR, i0, i1), bo = bombos(mono, SRR, i0, i1); marcas.push([t, s.k]);
          console.log(`   ${s.k}  ${t.toFixed(1).padStart(5)} s  RMS ${dB(p.rms).toFixed(1).padStart(6)}  pico ${p.pico.toFixed(2)}  centro ${p.cen.toFixed(0).padStart(5)} Hz  golpes/s ${p.gol.toFixed(1).padStart(4)}  graves ${p.grave.toFixed(1).padStart(5)} dB  bombo/s ${bo.toFixed(2)}` + (antes ? `  cambio ${distancia(antes, p).toFixed(1)}` : ''));
          const Q = I.PISTAS[nom].sec, var_ = antes && (Q[s.k].de === antes.k || Q[antes.k].de === s.k); if (!inten && antes && antes.k !== s.k && distancia(antes, p) < (var_ ? .7 : 1.5)) mal(`${nom}: ${antes.k} y ${s.k} casi no se distinguen`);
          p.k = s.k; p.bo = bo; antes = p; P[s.k] = P[s.k] || p; t += s.n * C.dp;
        }
        const S = huecos(mono, SRR); if (S.length) console.log('   silencios: ' + S.map(([x, y]) => `${x.toFixed(1)}-${y.toFixed(1)}`).join(', ')); for (const [x, y] of S) if (y - x > 2.2 && x < largo - .1) mal(`${nom}: silencio de ${(y - x).toFixed(1)} s en ${x.toFixed(1)}`);
        const T = perfil(mono, SRR, 0, largo * SRR | 0); console.log(`   total RMS ${dB(T.rms).toFixed(1)}  centro ${T.cen.toFixed(0)} Hz  golpes/s ${T.gol.toFixed(1)}`); if (!Object.values(P).some(p => p.bo > .25)) mal(`${nom}: no aparece el bombo`);
        if (!inten) calma = T; else { const d = dB(T.rms) - dB(calma.rms), g = T.gol - calma.gol; console.log(`   tensión: ${d >= 0 ? '+' : ''}${d.toFixed(1)} dB, ${g >= 0 ? '+' : ''}${g.toFixed(1)} golpes/s, distancia ${distancia(calma, T).toFixed(1)}`); if (distancia(calma, T) < .8) mal(`${nom}: la capa de intensidad casi no se nota`); }
        const y = 14 + inten * 220; hoja.texto(8, y, `${nom} ${inten ? 'TENSION' : 'CALMA'}`, [255, 214, 120]); dibujarEspectro(hoja, mitad(mono), SRR / 2, 8, y + 14, 1310, 180, { fmin: 40, fmax: 10000 });
        for (const [x, k] of marcas) { const px = 8 + x / (mono.length / SRR) * 1310 | 0; for (let j = 0; j < 190; j++) if (j % 3) hoja.px(px, y + 10 + j, [90, 200, 220]); hoja.texto(px + 3, y + 198, k, [90, 200, 220]); }
        res.push({ nom, inten, rms: dB(T.rms), pico, nodos: q.R.maximo });
      }
      hoja.guardar(path.join(SALIDA, `pista_${nom}.png`));
    }
  } finally { await nav.close(); }
  if (consola.length) mal('consola: ' + consola.slice(0, 5).join(' | '));
  console.log('\nresumen'); for (const r of res) console.log(`  ${r.nom.padEnd(7)} int ${r.inten}  RMS ${r.rms.toFixed(1)}  pico ${r.pico.toFixed(3)}  nodos ${r.nodos}`);
}

// ============================================================ API en vivo
// Escucha lo que llega a la salida: dos analizadores colgados de la última conexión
const ESPIA = () => {
  const con = AudioNode.prototype.connect; window.__oido = null;
  AudioNode.prototype.connect = function (d, ...r) {
    if (d === this.context.destination && this.context instanceof AudioContext && this instanceof WaveShaperNode) { const s = this.context.createChannelSplitter(2), L = [0, 1].map(() => { const a = this.context.createAnalyser(); a.fftSize = 32768; a.smoothingTimeConstant = 0; return a; }); con.call(this, s); con.call(s, L[0], 0); con.call(s, L[1], 1); window.__oido = L; }
    return con.call(this, d, ...r);
  };
  window.oye = seg => window.__oido.map(a => { const b = new Float32Array(a.fftSize); a.getFloatTimeDomainData(b); const n = Math.min(b.length, seg * a.context.sampleRate | 0); let p = 0, e = 0; for (let i = b.length - n; i < b.length; i++) { p = Math.max(p, Math.abs(b[i])); e += b[i] ** 2; } return { p, e: Math.sqrt(e / n), b: Array.from(b.subarray(b.length - n)) }; });
  window.traba = ms => { const t = performance.now(); while (performance.now() - t < ms); };
};
// Parte de la energía por encima de unos 4 kHz
const agudos = b => { let e = 0, h = 0, y = 0, z = 0; for (const x of b) { y += (x - y) * .44; const u = x - y; z += (u - z) * .44; h += (u - z) ** 2; e += x * x; } return h / Math.max(1e-12, e); };
async function escena(titulo, antes, f) { console.log('\n' + titulo); const a = await abrir(antes); try { await f(a.pag, a.consola); } finally { await a.nav.close(); } const err = a.consola.filter(x => /error/i.test(x)); if (err.length) mal('errores en consola: ' + err.slice(0, 3).join(' | ')); }
const toca = pag => pag.click('#b');

async function api(parte) {
  const { GRUPOS } = await import('./audio.mjs'), pedidos = Object.values(GRUPOS).flat(), una = parte !== '2', dos = parte !== '1';
  if (una) await escena('Contrato y polifonía', ESPIA, async (pag, consola) => {
    const pre = await pag.evaluate(async () => { const T = [], P = [], antes = Snd.play('revolver'); let p = 0; while (p < 1) { const t = performance.now(); p = Snd.prepare(8); T.push(performance.now() - t); P.push(p); await new Promise(r => { const c = new MessageChannel(); c.port1.onmessage = r; c.port2.postMessage(0); }); } T.sort((a, b) => a - b); return { antes, n: T.length, med: T[T.length >> 1], p95: T[T.length * .95 | 0], max: T[T.length - 1], sube: P.every((x, i) => !i || x >= P[i - 1]), fin: P[P.length - 1], listo: Snd.ready, total: T.reduce((a, b) => a + b, 0) }; });
    revisa(pre.antes === 0, 'play antes de init devuelve 0'); revisa(pre.sube && pre.fin === 1 && pre.listo, 'prepare avanza de 0 a 1 y queda ready');
    revisa(pre.p95 < 16, 'prepare(8) respeta la tanda', `${pre.n} tandas, mediana ${pre.med.toFixed(1)}, 95 % ${pre.p95.toFixed(1)}, peor ${pre.max.toFixed(1)} ms; cálculo total ${(pre.total / 1000).toFixed(2)} s en Chromium`);
    const mem = await pag.evaluate(() => { let n = 0, m = 0; const I = Snd._int; for (const k in I.BANCO) for (const b of I.BANCO[k]) { if (I.FX[k]) n += b.length * 4; else m += b.length * 4; } return [n / 1048576, m / 1048576]; });
    revisa(mem[0] + mem[1] < 14, 'memoria menor a 14 MB', `efectos ${mem[0].toFixed(2)} + instrumentos ${mem[1].toFixed(2)} MB`);
    await toca(pag); await pag.waitForTimeout(250); revisa(await pag.evaluate(() => Snd._int.cx && Snd._int.cx.state === 'running'), 'init dentro del toque deja el contexto corriendo');
    const falta = await pag.evaluate(p => p.filter(n => !Snd.names.includes(n)), pedidos); revisa(!falta.length, `los ${pedidos.length} efectos del contrato existen`, falta.join(', '));
    const ceros = await pag.evaluate(async () => { const z = []; for (const n of Snd.names) { if (!(Snd.play(n, { vol: .3 }) > 0)) z.push(n); await w(12); } await w(300); return z; }); revisa(!ceros.length, 'todos suenan', ceros.join(', '));
    await pag.evaluate(() => { Snd.play('no_existe'); Snd.play('no_existe'); Snd.loop('q', 'tampoco', 0, 0, 1); Snd.music('ninguna'); }); revisa(consola.filter(x => x.includes('no_existe')).length === 1, 'nombre desconocido avisa una sola vez');
    const pol = await pag.evaluate(async () => {
      const I = Snd._int; await w(900); const a = Snd.play('rebote'), b = Snd.play('rebote'); let igual = 0; for (let i = 0; i < 9; i++) { Snd.play('explosion', { x: 300, y: i * 9 }); await w(32); igual = Math.max(igual, I.voces.filter(v => v.nom === 'explosion' && !v.muere).length); }
      let tope = 0; const L = Snd.names.filter(n => I.BANCO[n][0].duration > .8); for (let k = 0; k < 60; k++) { Snd.play(L[k % L.length], { x: 200 + k, y: 0 }); tope = Math.max(tope, I.vivas()); if (k % 6 === 5) await w(27); } return { a, b, igual, tope };
    }); revisa(pol.a > 0 && pol.b === 0, 'el mismo efecto no se repite dentro de los 25 ms'); revisa(pol.igual === 4, 'el mismo efecto, 4 a la vez', `máximo ${pol.igual}`); revisa(pol.tope === 26, '26 voces como máximo', `máximo ${pol.tope}`);
  });
  if (una) await escena('Espacial y volumen', ESPIA, async pag => {
    await pag.evaluate(() => { while (!Snd.ready) Snd.prepare(1e4); }); await toca(pag); await pag.waitForTimeout(200);
    const g = await pag.evaluate(() => { const e = Snd._int.espacio; Snd.listener(0, 0, 0); const q = d => { const r = e(d, 0); return +(r.g / 1.2).toFixed(3); }; return [60, 160, 500, 900, 1300, 1500, 2000].map(q); }); revisa(g[0] === 1 && g[1] === 1 && g[5] === 0 && g[6] === 0 && g[2] > g[3] && g[3] > g[4], 'volumen por distancia (60, 160, 500, 900, 1300, 1500, 2000)', g.join('  '));
    const lado = async (x, y, ang, nom = 'remachadora') => pag.evaluate(async ([x, y, ang, nom]) => { await w(500); Snd.listener(1000, 1000, ang); Snd.play(nom, { x: 1000 + x, y: 1000 + y, rate: 1 }); await w(330); return oye(.33).map(o => ({ e: o.e, p: o.p, b: o.b })); }, [x, y, ang, nom]);
    const i = await lado(0, 200, 0), d = await lado(0, -200, 0), gi = await lado(200, 0, Math.PI / 2), f = await lado(200, 0, 0, 'remachadora_vapor'), t = await lado(-200, 0, 0, 'remachadora_vapor'), l = await lado(1100, 0, 0, 'remachadora_vapor');
    revisa(i[0].e > i[1].e * 2.5, 'a la izquierda suena la izquierda', `${dB(i[0].e / i[1].e).toFixed(1)} dB`); revisa(d[1].e > d[0].e * 2.5, 'a la derecha suena la derecha', `${dB(d[1].e / d[0].e).toFixed(1)} dB`); revisa(gi[1].e > gi[0].e * 2.5, 'al girar a la izquierda, lo de adelante pasa a la derecha');
    revisa(Math.abs(dB(f[0].e / f[1].e)) < .5, 'de frente queda al centro'); revisa(agudos(t[0].b) < agudos(f[0].b) * .8, 'lo que suena atrás pierde agudos', `${(agudos(f[0].b) * 100).toFixed(0)} % -> ${(agudos(t[0].b) * 100).toFixed(0)} %`); revisa(l[0].e < f[0].e * .2, 'lejos baja', `${dB(l[0].e / f[0].e).toFixed(1)} dB a 1100`);
    const vol = await pag.evaluate(async () => { const m = async v => { Snd.setVol({ sfx: v }); await w(450); Snd.play('trabuco', { ui: true }); await w(300); return oye(.3)[0].e; }; const r = [await m(1), await m(.5), await m(0)]; Snd.setVol({ sfx: 1 }); return r; }); revisa(vol[2] < 1e-3 && vol[1] < vol[0] * .6 && vol[1] > vol[0] * .12, 'setVol con curva perceptual', vol.map(x => dB(x).toFixed(1)).join(' / ') + ' dB para 1, 0,5 y 0');
    const cor = await pag.evaluate(async () => { await w(1200); const id = Snd.play('muerte', { ui: true }); await w(300); Snd.stop(id); await w(120); const v = Snd._int.voces.length, e = oye(.05)[0].e; return { id, v, e }; }); revisa(cor.id > 0 && cor.v === 0 && cor.e < 2e-3, 'stop corta en 30 ms y suelta la voz');
    const lz = await pag.evaluate(async () => {
      const I = Snd._int, V = () => I.voces.filter(v => v.lazo && !v.muere).length; Snd.listener(0, 0, 0); for (let k = 0; k < 12; k++) { Snd.loop('a', 'fuego', 100 + k * 20, 0, 1); await w(25); } const uno = V(), e1 = oye(.2)[0].e; Snd.loop('a', 'fuego', 3000, 0, 1); await w(700); const lejos = V(); Snd.loop('a', 'fuego', 100, 0, 1); await w(150); const vuelve = V();
      const L = ['fuego', 'vapor', 'melaza', 'viento', 'maquina', 'grillos', 'cinta', 'cadena']; for (let k = 0; k < 32; k++) Snd.loop('z' + k, L[k % 8], 100 + k * 10, 0, 1); await w(200); const muchos = V(); Snd.unloop('a'); Snd.unloopAll(); await w(800); return { uno, e1, lejos, vuelve, muchos, fin: I.voces.length, claves: Object.keys(I.lazos).length };
    }); revisa(lz.uno === 1 && lz.e1 > 1e-3, 'loop con la misma clave usa una sola voz'); revisa(lz.lejos === 0 && lz.vuelve === 1, 'el lazo lejano suelta la voz y vuelve al acercarse'); revisa(lz.muchos <= 9, 'hasta 9 lazos a la vez', `con 32 claves suenan ${lz.muchos}`); revisa(lz.fin === 0 && lz.claves === 0, 'unloopAll apaga todo');
  });
  if (dos) await escena('Música en vivo: trabas, cambios de pista y tiroteo', ESPIA, async pag => {
    await pag.evaluate(() => { while (!Snd.ready) Snd.prepare(1e4); Snd.music('l1'); Snd.intensity(1); }); await toca(pag); await pag.waitForTimeout(600);
    revisa(await pag.evaluate(() => Snd._int.mus.nombre === 'l1'), 'la pista pedida antes de init arranca con el toque');
    const tr = await pag.evaluate(async () => { const R = Snd._int.mus.R; await w(1200); R.margen = 9; R.atraso = 0; R.tarde = 0; const n0 = R.notas; for (let i = 0; i < 24; i++) { traba(200); await w(60 + Math.random() * 60); } return { m: R.margen, a: R.atraso, t: R.tarde, n: R.notas - n0, max: R.maximo }; });
    revisa(tr.t === 0 && tr.a < .012, '24 trabas de 200 ms: nada fuera de tiempo', `${tr.n} notas, tarde ${tr.t}, corrimiento máximo ${(Math.max(0, tr.a) * 1000).toFixed(1)} ms, margen mínimo ${(tr.m * 1000).toFixed(0)} ms`); revisa(tr.max <= 40, 'nodos vivos de música', `máximo ${tr.max}`);
    const gr = await pag.evaluate(async () => { const M = Snd._int.mus, R = M.R; R.tarde = 0; traba(700); await w(400); return { t: R.tarde, nom: M.nombre, viv: R.vivos.length }; }); revisa(gr.nom === 'l1' && gr.viv > 2, 'tras una traba de 700 ms sigue en tempo', `${gr.t} notas viejas descartadas`);
    const cam = await pag.evaluate(async () => { const M = Snd._int.mus; let max = 0; const L = ['l2', 'jefe', 'l3', 'l4', 'menu', 'l5', 'conteo', 'final', 'l1']; for (const p of L) { Snd.music(p); for (let k = 0; k < 18; k++) { await w(45); max = Math.max(max, M.total()); } if (M.nombre !== p) return { mal: p }; } const i = M.R.maximo; Snd.music('l1'); await w(100); const n = M.R.notas; Snd.music('l1'); await w(80); Snd.music(null); await w(1100); return { max, i, sil: oye(.2)[0].e, nom: M.nombre, viv: M.total(), fijos: M.R.fijos }; });
    revisa(!cam.mal && cam.i <= 40, 'nueve cambios de pista seguidos', cam.mal ? 'no cambió a ' + cam.mal : `nodos máximos ${cam.i}`); revisa(cam.sil < 1e-3 && !cam.nom, 'music(null) apaga con fundido', `quedan ${cam.viv} nodos fijos`);
    const ti = await pag.evaluate(async () => { Snd.music('jefe'); Snd.intensity(1); await w(700); let p = 0, e = 0, n = 0; const L = ['revolver', 'trabuco', 'remachadora', 'explosion', 'critico', 'familiar_ve', 'farol_rayo', 'capataz_dolor', 'peon_muere', 'rebote', 'chispazo', 'llamarada']; for (let k = 0; k < 90; k++) { for (let j = 0; j < 3; j++) Snd.play(L[(k * 3 + j) % L.length], { x: 80, y: 20 }); await w(35); if (k % 8 === 7) { const o = oye(.28); p = Math.max(p, o[0].p, o[1].p); e += o[0].e; n++; } } return { p, e: e / n }; });
    revisa(ti.p < .98, 'tiroteo con la pista del jefe no satura', `pico ${ti.p.toFixed(3)}, RMS ${dB(ti.e).toFixed(1)} dB`);
  });
  if (dos) await escena('Pestaña oculta, interrupción de iOS y reloj congelado', ESPIA, async pag => {
    await pag.evaluate(() => { while (!Snd.ready) Snd.prepare(1e4); Snd.music('l3'); }); await toca(pag); await pag.waitForTimeout(500);
    const oc = await pag.evaluate(async () => { const cx = Snd._int.cx, ver = h => { Object.defineProperty(document, 'hidden', { value: h, configurable: true }); document.dispatchEvent(new Event('visibilitychange')); }; ver(true); await w(300); const a = cx.state, t = cx.currentTime, p = Snd.play('revolver'); await w(300); const quieto = cx.currentTime === t; ver(false); await w(350); return { a, quieto, p, b: cx.state, avanza: cx.currentTime > t, tarde: Snd._int.mus.R.tarde }; });
    revisa(oc.a === 'suspended' && oc.quieto && oc.p === 0, 'al ocultar la pestaña se suspende'); revisa(oc.b === 'running' && oc.avanza && oc.tarde === 0, 'al volver sigue donde estaba, sin notas perdidas');
    const pa = await pag.evaluate(async () => { const cx = Snd._int.cx; Snd.suspend(); await w(250); const a = cx.state; document.dispatchEvent(new Event('touchend')); await w(200); const b = cx.state; Snd.resume(); await w(250); return [a, b, cx.state]; }); revisa(pa.join() === 'suspended,suspended,running', 'suspend y resume del juego mandan sobre los toques', pa.join(' > '));
    const io = await pag.evaluate(async () => { const cx = Snd._int.cx, real = AudioContext.prototype.resume; let n = 0, est = 'interrupted'; Object.defineProperty(cx, 'state', { get: () => est, configurable: true }); cx.resume = function () { n++; return Promise.reject(new Error('sin gesto')); }; cx.onstatechange && cx.onstatechange(); await w(200); const solo = n; cx.resume = function () { n++; est = 'running'; return real.call(cx); }; document.dispatchEvent(new Event('touchend')); await w(150); const r = { solo, n, est }; delete cx.state; delete cx.resume; const id = Snd.play('revolver'); return { ...r, id }; });
    revisa(io.solo >= 1 && io.est === 'running' && io.id > 0, 'estado "interrupted": reintenta solo y se recupera con el toque', `${io.n} intentos`);
    const co = await pag.evaluate(async () => { const viejo = Snd._int.cx, t = viejo.currentTime; Object.defineProperty(viejo, 'currentTime', { get: () => t, configurable: true }); let k = 0; while (!Snd._int.roto && k++ < 90) await w(100); const roto = Snd._int.roto; document.dispatchEvent(new Event('pointerup')); await w(500); const cx = Snd._int.cx; return { roto, seg: k / 10, nuevo: cx !== viejo, est: cx.state, nom: Snd._int.mus.nombre, id: Snd.play('trabuco') }; });
    revisa(co.roto && co.nuevo && co.est === 'running' && co.nom === 'l3' && co.id > 0, 'contexto congelado: arma otro con el próximo toque y retoma la pista', `detectado en ${co.seg} s`);
  });
  if (dos) await escena('Carga a medias: el juego arranca antes de que termine', ESPIA, async pag => {
    const q = await pag.evaluate(() => { let p = 0; while (p < .35) p = Snd.prepare(8); return p; }); await toca(pag);
    const r = await pag.evaluate(async () => { await w(120); const falta = Snd.names.filter(n => !Snd._int.BANCO[n]), n = falta[falta.length - 1], t = performance.now(); let id = Snd.play(n), k = 0; while (!id && k++ < 200) { await w(26); id = Snd.play(n); } const ms = performance.now() - t; Snd.music('l1'); while (!Snd.ready && performance.now() - t < 2e4) await w(50); const fin = performance.now() - t; await w(500); return { faltaban: falta.length, n, ms, fin, listo: Snd.ready, nom: Snd._int.mus.nombre }; });
    revisa(r.listo && r.nom === 'l1', 'la carga se completa sola en segundo plano y entra la música', `con ${(q * 100).toFixed(0)} % listo faltaban ${r.faltaban} efectos; terminó en ${(r.fin / 1000).toFixed(1)} s`); revisa(r.ms < 1500, 'lo que se pide pasa al frente de la fila', `${r.n} sonó a los ${r.ms.toFixed(0)} ms`);
  });
  if (una) await escena('Navegador viejo: sin StereoPanner ni constructor de AudioBuffer', () => { delete BaseAudioContext.prototype.createStereoPanner; window.AudioBuffer = undefined; }, async pag => {
    const v = await pag.evaluate(() => { while (!Snd.ready) Snd.prepare(1e4); return typeof Snd._int.BANCO.revolver[0].getChannelData; }); await toca(pag);
    const r = await pag.evaluate(async () => { await w(200); const id = Snd.play('trabuco', { x: 0, y: 200 }); Snd.loop('a', 'fuego', 50, 50, 1); Snd.music('jefe'); Snd.intensity(1); let m = 0; for (let k = 0; k < 130; k++) { await w(50); m = Math.max(m, Snd._int.mus.total()); } return { id, tipo: typeof Snd._int.BANCO.revolver[0].getChannelData, m: Snd._int.mus.R.maximo, s: Snd._int.mus.R.salteadas, f: Snd._int.mus.R.falta, n: Snd._int.mus.R.notas, e: Snd._int.cx.state }; });
    revisa(v === 'undefined' && r.tipo === 'function' && r.id > 0 && r.e === 'running', 'convierte las muestras al arrancar y suena'); revisa(r.m <= 40 && r.n > 60, 'música con paneo de dos ganancias', `nodos máximos ${r.m}, ${r.n} notas, ${r.s} salteadas`);
  });
  if (una) await escena('Sin AudioContext', () => { delete window.AudioContext; delete window.webkitAudioContext; }, async pag => {
    const e = await pag.evaluate(() => { try { Snd.init(); while (!Snd.ready) Snd.prepare(1e4); const r = [Snd.play('revolver', { x: 1, y: 2 }), Snd.play('zzz')]; Snd.stop(1); Snd.loop('a', 'fuego', 1, 1, 1); Snd.unloop('a'); Snd.unloopAll(); Snd.listener(1, 2, 3); Snd.music('l1'); Snd.intensity(1); Snd.music(null); Snd.setVol({ sfx: .5, music: .5 }); Snd.suspend(); Snd.resume(); Snd.init(); return r.join(); } catch (x) { return x.stack; } }); revisa(e === '0,0', 'toda la API pasa sin errores', e === '0,0' ? '' : e);
  });
}

// ============================================================ Programa
const [modo, ...resto] = process.argv.slice(2), lista = resto.filter(x => PISTAS.includes(x)), elegidas = lista.length ? lista : PISTAS;
if (import.meta.url === pathToFileURL(process.argv[1]).href) {
  fs.mkdirSync(SALIDA, { recursive: true });
  if (modo === 'teoria') teoria(cargar(), elegidas);
  else if (modo === 'pistas') await pistas(elegidas, resto.includes('--calma'));
  else if (modo === 'api') await api(resto[0]);
  else console.log('uso: teoria | pistas | api');
  console.log(problemas.length ? `\n${problemas.length} FALLAS` : '\nTodo en orden'); process.exitCode = problemas.length ? 1 : 0;
}
