// Banco de prueba de la música y de la API en un navegador real.
//   node tools/test/musica.mjs teoria [pistas]        compases, escalas, choques entre voces y registros (sin navegador)
//   node tools/test/musica.mjs pistas l1 l2 [--seg]   exporta WAV a build/audio/ y mide secciones, pico, bombo y silencios
//   node tools/test/musica.mjs api                    contrato, polifonía, trabas de 200 ms, iOS, pestaña oculta, sin AudioContext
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
  if (antes) await pag.addInitScript(antes);
  await pag.setContent('<!doctype html><title>prueba</title><button id=b style="width:200px;height:200px">tocar</button>');
  await pag.addScriptTag({ content: fs.readFileSync(FUENTE, 'utf8') });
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

// ============================================================ Programa
const [modo, ...resto] = process.argv.slice(2), lista = resto.filter(x => PISTAS.includes(x)), elegidas = lista.length ? lista : PISTAS;
if (import.meta.url === pathToFileURL(process.argv[1]).href) {
  fs.mkdirSync(SALIDA, { recursive: true });
  if (modo === 'teoria') teoria(cargar(), elegidas);
  else if (modo === 'pistas') await pistas(elegidas, resto.includes('--calma'));
  else console.log('uso: teoria | pistas | api');
  console.log(problemas.length ? `\n${problemas.length} FALLAS` : '\nTodo en orden'); process.exitCode = problemas.length ? 1 : 0;
}
