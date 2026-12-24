// ZAFRA: todo el sonido. Se sintetiza por código, sin archivos. Contrato en docs/AUDIO.md
const Snd = (() => {
'use strict';

// ============================================================ 1. Herramientas de síntesis
const SR = 22050, PI2 = Math.PI * 2, BL = 32;
const { sin, cos, tan, exp, pow, abs, min, max, sqrt, atan2, hypot } = Math;
const ahora = () => (typeof performance !== 'undefined' && performance.now ? performance.now() : Date.now());

// Azar repetible: cada efecto arranca de su propia semilla y sale siempre igual
let sem = 1;
const az = () => { sem = Math.imul(sem, 1664525) + 1013904223 | 0; return (sem >>> 0) / 4294967296; };
const en = (a, b) => a + (b - a) * az();
const enl = (a, b) => a * pow(b / a, az());
const semilla = t => { let h = 2166136261; for (let i = 0; i < t.length; i++) h = Math.imul(h ^ t.charCodeAt(i), 16777619); return h | 0; };

// Tabla de ruido blanco compartida (3 s)
const RU = new Float32Array(65536);
{ let s = 0x2545F491; for (let i = 0; i < 65536; i++) { s ^= s << 13; s ^= s >>> 17; s ^= s << 5; RU[i] = s / 2147483648; } }
let TM = null;                                   // memoria de trabajo, se suelta al terminar prepare()
const temp = n => { if (!TM || TM.length < n) TM = new Float32Array(max(n, SR * 4)); return TM; };

// Curva [t0,v0,t1,v1,...] en el momento t. Con x interpola en proporción (alturas); sin x, en línea recta
function cur(p, t, x) {
  if (typeof p === 'number') return p;
  const n = p.length;
  if (t <= p[0]) return p[1];
  if (t >= p[n - 2]) return p[n - 1];
  let i = 2; while (p[i] < t) i += 2;
  const u = (t - p[i - 2]) / (p[i] - p[i - 2]), a = p[i - 1], c = p[i + 1];
  return x ? a * pow(c / a, u) : a + (c - a) * u;
}
const NADA = {};

// Oscilador. o.w: 0 seno, 1 sierra, 2 pulso, 3 triángulo. f y a: número o curva.
// o.at ataque, o.tau caída, o.sal salida, o.vib/o.vf vibrato, o.jit temblor al azar, o.an ancho del pulso, o.fa fase
function osc(b, t, d, f, a, o) {
  o = o || NADA;
  const w = o.w | 0, i0 = max(0, t * SR | 0), n = min(d * SR | 0, b.length - i0);
  if (n <= 0) return;
  const at = max(1, (o.at === undefined ? .002 : o.at) * SR), sa = max(1, (o.sal === undefined ? .004 : o.sal) * SR),
    ke = o.tau ? exp(-1 / (o.tau * SR)) : 1, vib = o.vib || 0, jit = o.jit || 0, an = o.an || .5, iS = 1 / SR;
  let ph = o.fa || 0, e = 1, f0 = cur(f, 0, 1), a0 = cur(a, 0), j = 0;
  for (let i = 0; i < n; i += BL) {
    const m = min(BL, n - i), t1 = (i + BL) * iS;
    let f1 = cur(f, t1, 1); const a1 = cur(a, t1);
    if (vib) f1 *= 1 + (typeof vib === 'number' ? vib : cur(vib, t1)) * sin(PI2 * (typeof o.vf === 'number' ? o.vf * t1 : o.vf ? cur(o.vf, t1) * t1 : 5 * t1));
    if (jit) { j = j * .8 + (az() - .5) * jit; f1 *= 1 + j; }
    let q = f0 * iS, g = a0; const dq = (f1 - f0) * iS / BL, dg = (a1 - a0) / BL;
    for (let k = 0; k < m; k++) {
      const p = i + k; let x;
      ph += q; if (ph >= 1) ph -= 1; q += dq; g += dg;
      if (w === 0) x = sin(ph * PI2);
      else if (w === 3) x = 4 * abs(ph - .5) - 1;
      else {
        x = 2 * ph - 1;
        if (ph < q) { const u = ph / q; x -= u + u - u * u - 1; } else if (ph > 1 - q) { const u = (ph - 1) / q; x -= u * u + u + u + 1; }
        if (w === 2) {
          let h = ph + an; if (h >= 1) h -= 1; let y = 2 * h - 1;
          if (h < q) { const u = h / q; y -= u + u - u * u - 1; } else if (h > 1 - q) { const u = (h - 1) / q; y -= u * u + u + u + 1; }
          x = (x - y) * .7;
        }
      }
      let s = g * e; e *= ke;
      if (p < at) s *= p / at;
      if (p > n - sa) s *= (n - p) / sa;
      b[i0 + p] += x * s;
    }
    f0 = f1; a0 = a1;
  }
}

// Ruido por filtro de estado variable. tipo 0 grave, 1 banda, 2 agudo. f: corte (número o curva).
// Nivelado: `a` es la amplitud eficaz (x0,58) sea cual sea el ancho del filtro
function ruido(b, t, d, tipo, f, q, a, o) {
  o = o || NADA;
  const i0 = max(0, t * SR | 0), n = min(d * SR | 0, b.length - i0);
  if (n <= 0) return;
  const at = max(1, (o.at === undefined ? .001 : o.at) * SR), sa = max(1, (o.sal === undefined ? .006 : o.sal) * SR),
    ke = o.tau ? exp(-1 / (o.tau * SR)) : 1, am = o.am || 0, iS = 1 / SR;
  let e = 1, r = az() * 65536 | 0, s1 = 0, s2 = 0, a0 = cur(a, 0), am0 = 1;
  for (let i = 0; i < n; i += BL) {
    const m = min(BL, n - i), t1 = (i + BL) * iS, fc = min(10400, max(20, cur(f, t1, 1))), qq = typeof q === 'number' ? q : cur(q, t1);
    const g = tan(Math.PI * fc * iS), k = 1 / qq, c1 = 1 / (1 + g * (g + k)), c2 = g * c1, c3 = g * c2;
    const bw = tipo === 0 ? fc * 1.15 : tipo === 1 ? fc * 1.57 * k : 11025 - fc * .9, niv = min(14, sqrt(11025 / max(30, bw)));
    let a1 = cur(a, t1) * niv; if (i === 0) a0 *= niv;
    let am1 = 1; if (am) am1 = 1 - am * (.5 + .5 * sin(PI2 * cur(o.af || 20, t1) * t1));   // temblor de volumen
    let h = a0 * am0; const dh = (a1 * am1 - h) / m;
    for (let j = 0; j < m; j++) {
      const p = i + j, v0 = RU[r + p & 65535], v3 = v0 - s2, v1 = c1 * s1 + c2 * v3, v2 = s2 + c2 * s1 + c3 * v3;
      s1 = v1 + v1 - s1; s2 = v2 + v2 - s2; h += dh;
      let s = h * e; e *= ke;
      if (p < at) s *= p / at;
      if (p > n - sa) s *= (n - p) / sa;
      b[i0 + p] += (tipo === 0 ? v2 : tipo === 1 ? k * v1 : v0 - k * v1 - v2) * s;
    }
    a0 = a1; am0 = am1;
  }
}

// Golpe sobre algo que resuena. m: [frecuencia, caída, amplitud, ...]
function modos(b, t, g, m) {
  const i0 = max(0, t * SR | 0);
  for (let j = 0; j < m.length; j += 3) {
    const f = m[j], tau = m[j + 1]; if (f > 10600 || f < 20) continue;
    const w = PI2 * f / SR, r = exp(-1 / (tau * SR)), c = 2 * r * cos(w), r2 = r * r, n = min(b.length - i0, tau * SR * 7 | 0);
    let y2 = 0, y1 = g * m[j + 2] * r * sin(w);
    for (let i = 1; i < n; i++) { b[i0 + i] += y1; const y = c * y1 - r2 * y2; y2 = y1; y1 = y; }
  }
}
// Hierro o chapa: n modos desparejos desde f. es: estiramiento (1.5 barra, .9 chapa grande)
function metal(b, t, f, tau, g, n, es) {
  const m = [];
  for (let i = 0; i < n; i++) m.push(f * pow(i + 1, es) * (i ? en(.93, 1.07) : 1), tau * en(.8, 1.2) / (1 + i * .3), (i ? en(.45, 1) : 1) / (1 + i * .22));
  modos(b, t, g, m);
}
// Crujidos: n chasquidos sueltos entre t y t+d, de fa a fb Hz. o.ses > 1 los junta al principio, o.env da forma
function granos(b, t, d, n, fa, fb, tau, a, o) {
  o = o || NADA; const ses = o.ses || 1;
  for (let i = 0; i < n; i++) {
    const u = pow(az(), ses), f = enl(fa, fb), v = a * (.12 + .88 * pow(az(), 2.2)) * (o.env ? cur(o.env, u) : 1), c = tau * en(.6, 1.6);
    modos(b, t + u * d, az() < .5 ? v : -v, [f, c, 1, f * en(1.5, 2.3), c * .6, .5]);
  }
}
// Eslabones de cadena: golpecitos de hierro sueltos alrededor de f
function eslabones(b, t, d, n, f, tau, a, o) {
  o = o || NADA; const ses = o.ses || 1;
  for (let i = 0; i < n; i++) {
    const u = pow((i + az()) / n, ses), g = f * en(.72, 1.4), v = a * en(.3, 1) * (o.env ? cur(o.env, u) : 1), c = tau * en(.6, 1.3);
    modos(b, t + u * d, az() < .5 ? v : -v, [g, c, 1, g * 1.83 * en(.97, 1.03), c * .75, .75, g * 2.76 * en(.97, 1.03), c * .5, .55, g * 4.1, c * .32, .4]);
  }
}
// Burbuja: seno amortiguado que sube de tono
const burbuja = (b, t, f, d, a, sube) => osc(b, t, d, [0, f, d, f * (1 + (sube || .8))], a, { at: .0015, tau: d * .33, sal: d * .3 });
// Tirones de madera o hierro que se traba y se suelta. r: tirones por segundo (curva); m: resonancias
function chirrido(b, t, d, r, g, m, o) {
  o = o || NADA; let u = 0;
  while (u < d) {
    const k = en(.94, 1.07), c = []; for (let j = 0; j < m.length; j += 3) c.push(m[j] * k * (o.f ? cur(o.f, u, 1) : 1), m[j + 1], m[j + 2]);
    modos(b, t + u, g * en(.55, 1) * (o.env ? cur(o.env, u) : 1), c); u += en(.8, 1.2) / cur(r, u);
  }
}

// Voz de criatura: pulso de garganta con aspereza y soplo, por formantes que se mueven.
// f altura; env forma 0..1; niv nivel eficaz máximo; F [[frecuencia, q, ganancia], ...]
// o.sop soplo, o.ton voz (1), o.asp aspereza, o.jit temblor, o.vib/o.vf, o.sat, o.k escala los formantes
function voz(b, t, d, f, env, niv, F, o) {
  o = o || NADA;
  const i0 = max(0, t * SR | 0), n = min(d * SR | 0, b.length - i0); if (n <= 0) return;
  const T = temp(n), nf = F.length, sop = o.sop || 0, ton = o.ton === undefined ? 1 : o.ton, asp = o.asp || 0, jit = o.jit || 0, vib = o.vib || 0, esc = o.k || 1, iS = 1 / SR;
  const s1 = new Float64Array(nf), s2 = new Float64Array(nf), c1 = new Float64Array(nf), c2 = new Float64Array(nf), c3 = new Float64Array(nf), kg = new Float64Array(nf);
  let ph = 0, f0 = cur(f, 0, 1), a0 = cur(env, 0), mul = 1, sig = 1, alt = 0, r = az() * 65536 | 0, fv = 0;
  for (let i = 0; i < n; i += BL) {
    const m = min(BL, n - i), t1 = (i + BL) * iS, a1 = cur(env, t1); let f1 = cur(f, t1, 1);
    if (vib) { fv += PI2 * cur(o.vf || 5.5, t1) * BL * iS; f1 *= 1 + cur(vib, t1) * sin(fv); }
    for (let k = 0; k < nf; k++) {
      const z = F[k], fc = min(10000, cur(z[0], t1, 1) * esc), q = z[1], g = tan(Math.PI * fc * iS), ki = 1 / q;
      c1[k] = 1 / (1 + g * (g + ki)); c2[k] = g * c1[k]; c3[k] = g * c2[k]; kg[k] = ki * cur(z[2], t1);
    }
    let q = f0 * iS, g = a0; const dq = (f1 - f0) * iS / BL, dg = (a1 - a0) / BL;
    for (let j = 0; j < m; j++) {
      const inc = q * mul; ph += inc; q += dq; g += dg;
      if (ph >= 1) { ph -= 1; alt ^= 1; mul = 1 + jit * (az() * 2 - 1); sig = (alt ? 1 - asp : 1) * (1 - asp * .5 * az()); }
      let x = 2 * ph - 1;
      if (ph < inc) { const u = ph / inc; x -= u + u - u * u - 1; } else if (ph > 1 - inc) { const u = (ph - 1) / inc; x -= u * u + u + u + 1; }
      x = x * sig * ton; if (sop) x += RU[r + i + j & 65535] * sop * (.45 + .9 * (1 - ph));
      let y = 0;
      for (let k = 0; k < nf; k++) {
        const v3 = x - s2[k], v1 = c1[k] * s1[k] + c2[k] * v3, v2 = s2[k] + c2[k] * s1[k] + c3[k] * v3;
        s1[k] = v1 + v1 - s1[k]; s2[k] = v2 + v2 - s2[k]; y += kg[k] * v1;
      }
      T[i + j] = y * g;
    }
    f0 = f1; a0 = a1;
  }
  mezcla(b, i0, T, n, niv, o.sat || 0);
}
// Suma la memoria de trabajo a b con nivel eficaz máximo `niv` (ventanas de 23 ms), saturando si se pide
function mezcla(b, i0, T, n, niv, s) {
  let mx = 1e-9;
  for (let i = 0; i < n; i += 256) { let e = 0; const m = min(n, i + 512); for (let j = i; j < m; j++) e += T[j] * T[j]; e /= 512; if (e > mx) mx = e; }
  const k = 1 / sqrt(mx), sa = min(110, n), g = s ? s * k : niv * k, c = s ? niv / sat1(s) / .8 : 1;
  for (let i = 0; i < n; i++) { let x = T[i] * g; if (s) x = sat1(x) * c; if (i > n - sa) x *= (n - i) / sa; b[i0 + i] += x; }
}
const sat1 = x => x > 3 ? 1 : x < -3 ? -1 : x * (27 + x * x) / (27 + 9 * x * x);
// Saturación de todo el sonido: engorda el cuerpo y agrega armónicos que un parlante chico sí puede dar
function satura(b, g, as) {
  const c = 1 / sat1(g), d = as || 0, z = sat1(d);
  for (let i = 0; i < b.length; i++) b[i] = (sat1(b[i] * g + d) - z) * c;
}
// Filtro fijo de dos polos sobre todo el sonido: 'lp', 'hp', 'pk'
function filtro(b, tipo, f, q, db) {
  const w = PI2 * min(f, 10600) / SR, c = cos(w), al = sin(w) / (2 * q), A = pow(10, (db || 0) / 40);
  let b0, b1, b2, a0 = 1 + al, a2 = 1 - al; const a1 = -2 * c;
  if (tipo === 'lp') { b1 = 1 - c; b0 = b2 = b1 / 2; } else if (tipo === 'hp') { b1 = -1 - c; b0 = b2 = -b1 / 2; }
  else { b0 = 1 + al * A; b1 = a1; b2 = 1 - al * A; a0 = 1 + al / A; a2 = 1 - al / A; }
  const z0 = b0 / a0, z1 = b1 / a0, z2 = b2 / a0, y_1 = a1 / a0, y_2 = a2 / a0; let x1 = 0, x2 = 0, y1 = 0, y2 = 0;
  for (let i = 0; i < b.length; i++) { const x = b[i], y = z0 * x + z1 * x1 + z2 * x2 - y_1 * y1 - y_2 * y2; x2 = x1; x1 = x; y2 = y1; y1 = y; b[i] = y; }
}
// Sala corta: ecos dispersos con signo al azar sobre la señal difundida. No silba como un peine.
// mez nivel, rt segundos hasta -60 dB, lp corte de agudos, pre retardo inicial
let TS = null;
function* sala(b, mez, rt, lp, pre) {
  const n = b.length, lar = min(rt * .8, n / SR), p0 = pre || .006, Z = ((p0 + lar) * SR | 0) + 2;
  if (!TS || TS.length < n + Z) TS = new Float32Array(max(n + Z, SR * 5));
  const s = TS, kl = 1 - exp(-PI2 * lp / SR), kh = 1 - exp(-PI2 * 140 / SR); let y = 0, z = 0;
  s.fill(0, 0, Z); for (let i = 0; i < n; i++) { y += kl * (b[i] - y); z += kh * (y - z); s[Z + i] = y - z; }
  for (const [ms, g] of [[4.7, .62], [11.3, .55]]) {            // difusores
    const D = ms * .001 * SR | 0, l = new Float32Array(D); let p = 0;
    for (let i = Z, m = n + Z; i < m; i++) { const v = l[p], u = s[i] + g * v; s[i] = v - g * u; l[p] = u; if (++p === D) p = 0; }
  }
  yield;
  const K = 48, g0 = mez * sqrt(13.8 * lar / rt / K) * 1.1, d = [0, 0, 0, 0], g = [0, 0, 0, 0];
  for (let j = 0; j < K; j += 4) {                                // de a cuatro ecos por vuelta: el doble de rápido
    for (let q = 0; q < 4; q++) { const u = (j + q + az()) / K * lar; d[q] = Z - ((p0 + u) * SR | 0); g[q] = g0 * exp(-6.9 * u / rt) * (az() < .5 ? -1 : 1); }
    const a = d[0], c = d[1], e = d[2], f = d[3], g1 = g[0], g2 = g[1], g3 = g[2], g4 = g[3];
    for (let i = max(0, Z - a); i < n; i++) b[i] += g1 * s[i + a] + g2 * s[i + c] + g3 * s[i + e] + g4 * s[i + f];
    if ((j & 15) === 12) yield;
  }
}

// Volumen percibido: valor eficaz por ventanas de 46 ms, con menos peso a los graves que un teléfono no da
function volumen(b, lazo) {
  const kh = 1 - exp(-PI2 * 150 / SR), ks = 1 - exp(-PI2 * 1500 / SR), W = 512; let y = 0, z = 0, e = 0, m = 0, tot = 0, e1 = 0;
  for (let i = 0; i < b.length; i++) {
    y += kh * (b[i] - y); const x = b[i] - y * .85; z += ks * (x - z); const v = x + (x - z) * .4; e += v * v;
    if ((i & 511) === 511) { m = max(m, e + e1); tot += e; e1 = e; e = 0; }
  }
  m = max(m, e + e1); tot += e;
  return sqrt(lazo ? tot / b.length : m / (2 * W));
}
const db = x => pow(10, x / 20);
// Terminación: nivela al volumen pedido, limita suave, recorta silencio y redondea las puntas.
// modo: 0 suelto, 1 lazo sin costura, 2 instrumento con tramo repetido (no se recorta)
function cierra(b, niv, modo) {
  const lazo = modo > 0;
  if (modo !== 1) { let y = 0; const k = 1 - exp(-PI2 * 24 / SR); for (let i = 0; i < b.length; i++) { y += k * (b[i] - y); b[i] -= y; } }   // sin continua
  const g = db(niv) / max(1e-6, volumen(b, modo === 1)); let ini = -1, fin = 0;
  for (let i = 0; i < b.length; i++) {
    let x = b[i] * g; const m = abs(x);
    if (m > .7) x = (x < 0 ? -1 : 1) * (.7 + .26 * sat1((m - .7) / .26));
    if (m > .0018) { fin = i; if (ini < 0 && m > .006) ini = i; } b[i] = x;
  }
  if (lazo) return b;
  const i0 = max(0, ini - 24), n = min(b.length, fin + 200) - i0, s = b.slice(i0, i0 + n), sa = min(260, n >> 2), en0 = i0 ? 24 : 5;
  for (let i = 0; i < en0 && i < n; i++) s[i] *= i / en0;
  for (let i = 0; i < sa; i++) s[n - 1 - i] *= i / sa;
  return s;
}
// Costura de un sonido continuo: el sobrante del final se funde con el principio (potencia constante)
function costura(b, N) {
  const X = b.length - N, s = b.slice(0, N);
  for (let i = 0; i < X; i++) { const u = i / X * Math.PI / 2; s[i] = b[i] * sin(u) + b[N + i] * cos(u); }
  return s;
}
// Dibuja un sonido de d segundos dentro de un lazo, a partir de t, dando la vuelta por el final
function enrolla(s, t, d, dibuja) {
  const N = s.length, e = new Float32Array(d * SR | 0), o = t * SR | 0; dibuja(e);
  for (let i = 0; i < e.length; i++) s[(o + i) % N] += e[i];
}
// Cuerda pulsada (Karplus-Strong). o.br brillo, o.rt segundos de caída, o.du dureza de la púa, o.pos lugar del toque
function cuerda(b, t, f, d, a, o) {
  o = o || NADA;
  const i0 = max(0, t * SR | 0), n = min(d * SR | 0, b.length - i0); if (n <= 0) return;
  const s = .5 - .45 * (o.br === undefined ? .5 : o.br), P = SR / f, N = (P - s - .25) | 0, fr = P - s - N, c = (1 - fr) / (1 + fr), rt = o.rt || 1.6, g = pow(10, -3 / (f * rt));
  const l = new Float32Array(N), kd = 1 - exp(-PI2 * (o.du || 3500) / SR), pp = max(1, N * (o.pos || .17) | 0); let y = 0, m = 0;
  for (let i = 0; i < N; i++) { y += kd * ((az() * 2 - 1) * .75 + (i < pp ? 1 : -.25) - y); l[i] = y; m += y; }
  m /= N; let e = 0; for (let i = 0; i < N; i++) l[i] -= m;
  const l2 = l.slice(); for (let i = 0; i < N; i++) { l[i] = l2[i] - l2[(i + pp) % N] * .8; e += l[i] * l[i]; }
  const k = a / sqrt(e / N) * .6; let p = 0, x1 = 0, ax = 0, ay = 0; const sa = min(n >> 2, 500);
  for (let i = 0; i < n; i++) {
    const x = l[p], v = ((1 - s) * x + s * x1) * g; x1 = x; const w = c * v + ax - c * ay; ax = v; ay = w; l[p] = w; if (++p === N) p = 0;
    b[i0 + i] += (i > n - sa ? x * (n - i) / sa : x) * k;
  }
}

// ============================================================ 2. Efectos
// fx(nombre, duración, nivel en dB, generador, extras). Cada `yield` es un punto donde prepare() puede pausar.
// Extras: v variantes, l lazo sin costura, r variación de altura (por omisión 4 %)
const FX = {};
const fx = (nom, dur, niv, gen, o) => { FX[nom] = Object.assign({ dur, niv, gen, v: 1, r: .04 }, o); };

// ---------------------------------------------- Armas
fx('machete', .3, -17, function* (b, v) {
  const k = [1, 1.16, .88][v], p = .085 + v * .008;
  yield ruido(b, 0, .28, 1, [0, 420 * k, p, 2300 * k, .24, 600 * k], 1.5, [0, 0, .03, .12, p, 1, .15, .4, .26, 0], { at: .004 });
  yield ruido(b, .02, .2, 1, [0, 3000 * k, p - .02, 6200 * k, .2, 3200 * k], 3, [0, 0, p - .02, .35, .12, .08, .18, 0]);
  yield ruido(b, 0, .26, 0, [0, 160, p, 480 * k, .24, 140], .9, [0, 0, p, .5, .2, 0]);
}, { v: 3 });
fx('machete_hit', .34, -11, function* (b, v) {
  const k = [1, .92, 1.1][v];
  yield osc(b, 0, .16, [0, 240 * k, .025, 130 * k, .1, 78], .95, { at: .001, tau: .032 });
  yield ruido(b, .001, .14, 0, [0, 2400, .05, 1000, .14, 500], .8, 1, { tau: .026 });
  yield satura(b, 2);
  yield ruido(b, 0, .04, 2, 3200, .8, .8, { at: .0003, tau: .007 });                 // filo que entra
  yield granos(b, .001, .09, 40, 900, 4600, .0024, .8, { ses: 2 });                   // fibra que se corta
  yield granos(b, .06, .2, 14, 500, 2400, .003, .2, { ses: 1.5 });
  yield burbuja(b, .035, 230 * k, .05, .2, .9);
  yield* sala(b, .16, .2, 2600);
}, { v: 3 });
fx('machete_pared', .5, -13, function* (b, v) {
  const k = v ? 1.09 : 1;
  yield ruido(b, 0, .02, 2, 3000, .8, 1, { at: .0002, tau: .003 });
  yield modos(b, 0, .6, [1480 * k, .075, 1, 2390 * k, .06, .8, 3810 * k, .05, .7, 5630 * k, .036, .5, 7350 * k, .025, .4, 640 * k, .03, .7]);
  yield osc(b, 0, .1, [0, 260, .04, 120], .7, { at: .001, tau: .02 });
  yield ruido(b, .012, .16, 1, [0, 5200 * k, .15, 3000 * k], 2, .3, { at: .01, tau: .045 });
  yield granos(b, .02, .25, 18, 1800, 6000, .0018, .22, { ses: 1.7 });
  yield* sala(b, .22, .3, 3600);
}, { v: 2 });
fx('revolver', .62, -8, function* (b, v) {
  const k = v ? 1.06 : 1;
  // cuerpo: golpe grave que cae de tono, engordado con saturación
  yield osc(b, 0, .3, [0, 360 * k, .012, 220 * k, .04, 118 * k, .1, 80, .3, 60], 1.05, { at: .0006, tau: .046 });
  yield osc(b, .001, .3, [0, 170, .03, 96, .15, 56], .4, { at: .002, tau: .07 });
  yield ruido(b, 0, .3, 0, [0, 3000, .05, 1500, .3, 450], .8, 1.35, { at: .0005, tau: .055 });
  yield satura(b, 2.4);
  // pólvora y chasquido por encima, para que el grave no los tape
  yield ruido(b, 0, .24, 1, [0, 3900 * k, .02, 2500, .08, 1300, .24, 700], .6, 1.05, { at: .0003, tau: .03 });
  yield ruido(b, 0, .02, 2, 2600, .7, 1.6, { at: .0002, tau: .0022 });
  yield osc(b, 0, .005, [0, 1700 * k, .004, 500], 1.2, { at: .0002, tau: .002 });
  yield satura(b, 1.3);
  yield* sala(b, .55, .46, 3000);
  yield ruido(b, .05, .55, 0, [0, 1900, .5, 420], .7, .1, { at: .03, tau: .15 });
  // tambor que gira y traba
  yield modos(b, .15, .26, [2350, .009, 1, 3720, .007, .7, 5400, .005, .5, 880, .014, .6]);
  yield modos(b, .19, .18, [1900, .01, 1, 3300, .007, .7, 6100, .004, .4]);
}, { v: 2 });
fx('gatillo', .14, -21, function* (b) {
  yield modos(b, .001, .8, [2700, .005, 1, 4300, .0035, .8, 1250, .008, .7, 6900, .002, .4]);
  yield ruido(b, 0, .01, 2, 4000, .8, .4, { at: .0003, tau: .0015 });
  yield modos(b, .034, .35, [2100, .006, 1, 3500, .004, .6, 5600, .003, .4]);
  yield modos(b, .06, .12, [3900, .01, 1, 5200, .008, .6]);
});
fx('trabuco', 1.15, -6, function* (b) {
  yield osc(b, 0, .6, [0, 230, .02, 140, .07, 82, .2, 54, .6, 40], 1.15, { at: .0008, tau: .1 });
  yield osc(b, .002, .7, [0, 118, .06, 66, .3, 40], .45, { at: .003, tau: .16 });
  yield ruido(b, 0, .7, 0, [0, 5200, .06, 2400, .2, 1000, .6, 380], .8, 1.7, { at: .0006, tau: .105 });
  yield ruido(b, .004, .6, 1, [0, 1300, .1, 720, .5, 300], .8, 1, { at: .002, tau: .12 });
  yield satura(b, 3);
  yield ruido(b, 0, .35, 1, [0, 4200, .04, 2300, .15, 1200, .35, 700], .6, 1.05, { at: .0004, tau: .055 });
  yield ruido(b, 0, .03, 2, 2000, .7, 1.5, { at: .0002, tau: .004 });
  yield granos(b, .001, .018, 8, 1500, 5000, .0011, 1);                               // perdigones y clavos salen desparejos
  yield osc(b, 0, .007, [0, 1100, .006, 320], 1.1, { at: .0003, tau: .003 });
  yield satura(b, 1.4);
  yield* sala(b, .6, .9, 2600, .012);
  yield ruido(b, .1, 1.05, 0, [0, 1100, .9, 240], .7, .16, { at: .06, tau: .27 });
  yield metal(b, .26, 540, .035, .12, 6, 1.1);                                        // la boca de hierro vibra
});
fx('trabuco_carga', .9, -15, function* (b) {
  yield modos(b, .004, .5, [1500, .008, 1, 2600, .006, .8, 4200, .004, .5]);
  yield (osc(b, .11, .12, [0, 210, .05, 110], .8, { tau: .025 }), metal(b, .112, 720, .03, .4, 6, 1.2));
  yield ruido(b, .13, .1, 1, [0, 1800, .1, 900], 1.4, .16, { at: .01, tau: .04 });
  yield (osc(b, .31, .09, [0, 170, .04, 95], .6, { tau: .02 }), granos(b, .3, .05, 8, 900, 3000, .003, .22));   // entra la carga
  yield (osc(b, .42, .08, [0, 200, .04, 120], .4, { tau: .018 }), granos(b, .415, .04, 6, 1100, 3500, .003, .16));
  yield ruido(b, .5, .16, 1, [0, 900, .13, 2600], 2, [0, 0, .06, .3, .14, .4, .16, 0]);                          // corre el fierro
  yield (metal(b, .672, 980, .035, .8, 7, 1.25), osc(b, .67, .1, [0, 260, .04, 130], .9, { at: .001, tau: .022 }));
  yield modos(b, .705, .35, [2900, .01, 1, 4700, .007, .6]);
  yield* sala(b, .16, .22, 3000);
});
fx('remachadora', .26, -10, function* (b, v) {
  const k = [1, 1.05, .95][v];
  yield osc(b, 0, .1, [0, 320 * k, .01, 190 * k, .035, 104, .1, 78], 1, { at: .0005, tau: .024 });
  yield ruido(b, 0, .09, 0, [0, 2600, .04, 1100, .09, 600], .8, .9, { at: .0005, tau: .018 });
  yield satura(b, 2.2);
  yield ruido(b, 0, .12, 1, [0, 3400 * k, .03, 1900, .1, 1100], .7, .95, { at: .0003, tau: .017 });
  yield ruido(b, 0, .01, 2, 3200, .7, 1.4, { at: .0002, tau: .0015 });
  yield modos(b, .001, .5, [1830 * k, .022, 1, 2960 * k, .017, .8, 4720 * k, .012, .6, 910, .018, .9]);   // el remache suena
  yield satura(b, 1.3);
  yield (modos(b, .046, .26, [1250, .01, 1, 2380 * k, .009, .8, 3900, .006, .5]), osc(b, .045, .04, [0, 170, .03, 100], .25, { tau: .012 }));
  yield ruido(b, .02, .18, 2, [0, 5200, .15, 3400], .8, .16, { at: .01, tau: .04 });   // escape de aire
  yield* sala(b, .24, .2, 3200);
}, { v: 3 });
fx('remachadora_vapor', 1, -15, function* (b) {
  yield (modos(b, .002, .5, [1700, .012, 1, 2900, .009, .7, 780, .02, .7]), osc(b, 0, .08, [0, 190, .05, 90], .6, { tau: .02 }));
  yield ruido(b, .01, .95, 2, [0, 2400, .2, 3600, .95, 5200], .8, .75, { at: .02, tau: .24 });
  yield ruido(b, .01, .9, 1, [0, 2900, .15, 3900, .9, 2300], 5, .38, { at: .03, tau: .2, am: .4, af: 31 });
  yield ruido(b, .01, .5, 1, [0, 700, .4, 380], 1, .22, { at: .01, tau: .12 });
  yield modos(b, .78, .07, [2200, .01, 1, 3600, .008, .7]);
  yield* sala(b, .15, .3, 4000);
});
fx('lanzamelaza', .72, -10, function* (b) {
  yield osc(b, .004, .3, [0, 84, .03, 215, .09, 138, .3, 66], 1.1, { at: .004, tau: .07 });             // empujón del pistón
  yield ruido(b, .004, .3, 1, [0, 320, .05, 760, .25, 300], 2.2, 1.25, { at: .004, tau: .065 });         // caño
  yield ruido(b, .008, .4, 0, [0, 2800, .1, 1200, .4, 450], .8, .8, { at: .003, tau: .075, am: .6, af: 38 });
  yield satura(b, 2);
  yield (metal(b, 0, 610, .026, .5, 5, 1.2), ruido(b, 0, .016, 2, 2200, .7, .9, { at: .0003, tau: .0025 }));
  for (let i = 0; i < 12; i++) burbuja(b, .05 + i * .038 + en(0, .02), enl(190, 760), en(.03, .085), .42 * pow(.87, i), en(.6, 1.6));
  yield ruido(b, .06, .5, 1, [0, 1700, .12, 620, .4, 1100], 2, .24, { at: .02, tau: .14, am: .8, af: 17 });   // pegote
  yield* sala(b, .22, .3, 2200);
});
fx('farol_carga', .95, -16, function* (b) {
  yield osc(b, 0, .95, [0, 96, .9, 262], [0, 0, .2, .35, .9, 1], { w: 1, sal: .03 });
  yield osc(b, 0, .95, [0, 97.3, .9, 264.6], [0, 0, .2, .35, .9, 1], { w: 1, sal: .03 });
  yield filtro(b, 'lp', 1100, .9);
  yield osc(b, .05, .9, [0, 740, .85, 2220], [0, 0, .3, .12, .85, .5], { vib: .012, vf: [0, 7, .85, 17], sal: .03 });
  yield osc(b, .05, .9, [0, 1046, .85, 3140], [0, 0, .4, .06, .85, .3], { vib: .014, vf: [0, 9, .85, 21], sal: .03 });
  yield ruido(b, .1, .85, 1, [0, 2400, .8, 7200], 3, [0, 0, .75, .4], { am: .7, af: [0, 9, .85, 34], sal: .03 });
  yield granos(b, .2, .73, 30, 3000, 8500, .0009, .5, { ses: .6, env: [0, .2, 1, 1] });
});
fx('farol_rayo', 1, -7, function* (b) {
  yield ruido(b, 0, .03, 2, 2600, .7, 1.7, { at: .0003, tau: .006 });
  yield osc(b, 0, .6, [0, 420, .03, 180, .1, 82, .5, 40], 1.5, { at: .0008, tau: .12 });
  yield osc(b, .002, .75, [0, 990, .1, 742, .7, 590], .7, { w: 1, tau: .16, jit: .05, at: .002 });
  yield osc(b, .002, .75, [0, 1010, .1, 731, .7, 560], .7, { w: 2, an: .3, tau: .15, jit: .06, at: .002 });
  yield ruido(b, .002, .6, 1, [0, 6000, .1, 3600, .6, 1500], 1.4, 1, { at: .001, tau: .1, am: .75, af: 73 });   // descarga
  yield satura(b, 2.8);
  yield modos(b, .004, .17, [1480, .22, 1, 2217, .2, .8, 3322, .15, .6, 4978, .1, .45, 6645, .06, .3]);              // vidrio del farol
  yield granos(b, .05, .5, 34, 2500, 8500, .001, .3, { ses: 1.8 });
  yield* sala(b, .42, .8, 3800, .01);
});
fx('cambio', .3, -19, function* (b) {
  yield ruido(b, 0, .24, 1, [0, 900, .08, 1700, .2, 1000], 1, [0, 0, .04, .4, .08, .1, .12, .3, .22, 0]);
  yield modos(b, .13, .5, [1900, .012, 1, 3150, .01, .8, 5000, .006, .5, 760, .014, .5]);
  yield (modos(b, .172, .22, [2500, .009, 1, 4100, .006, .6]), osc(b, .128, .07, [0, 180, .05, 100], .3, { tau: .02 }));
});

// ---------------------------------------------- Impactos
fx('rebote', .46, -13, function* (b, v) {
  const k = [1, 1.13, .9][v];
  // chapa que devuelve el tiro: golpe seco y apagado, y el plomo que sale silbando
  yield ruido(b, 0, .012, 2, 3000, .7, 1, { at: .0002, tau: .0018 });
  yield modos(b, 0, .8, [430 * k, .034, 1, 790 * k, .03, .9, 1270 * k, .03, .8, 2050 * k, .024, .7, 3340 * k, .016, .5]);
  yield osc(b, .012, .36, [0, 3400 * k, .06, 2700 * k, .34, 1150 * k], [0, 0, .015, .34, .12, .2, .35, 0], { vib: .035, vf: 41 });
  yield ruido(b, .012, .32, 1, [0, 3400 * k, .3, 1200 * k], 7, [0, 0, .02, .16, .3, 0]);
  yield* sala(b, .2, .28, 3200);
}, { v: 3 });
fx('impacto', .26, -17, function* (b, v) {
  const k = [1, .88, 1.14][v];
  yield ruido(b, 0, .01, 2, 2400, .7, .9, { at: .0002, tau: .0016 });
  yield osc(b, 0, .09, [0, 280 * k, .02, 130 * k, .08, 84], 1, { at: .0006, tau: .018 });
  yield ruido(b, 0, .09, 1, [0, 2300 * k, .06, 900], .8, .8, { at: .0005, tau: .015 });
  yield satura(b, 1.6);
  yield granos(b, .018, .2, 18, 1600, 6000, .0014, .2, { ses: 1.6 });          // revoque que cae
  yield* sala(b, .16, .16, 2600);
}, { v: 3 });
fx('impacto_fibra', .22, -14, function* (b, v) {
  const k = [1, 1.12, .9][v];
  yield osc(b, 0, .1, [0, 230 * k, .025, 125 * k, .1, 80], .85, { at: .001, tau: .022 });
  yield ruido(b, 0, .1, 0, [0, 2000 * k, .05, 900, .1, 500], .8, 1.1, { at: .0008, tau: .02 });
  yield satura(b, 1.8);
  yield granos(b, .001, .05, 24, 800, 3600, .0026, .75, { ses: 1.6 });
  yield burbuja(b, .022, enl(220, 360), .045, .25, 1.1);
  yield granos(b, .05, .11, 8, 500, 2000, .003, .18);
}, { v: 3 });
fx('critico', .62, -9, function* (b, v) {
  const k = [1, 1.06, .94][v];
  // doble quebradura de cáscara y, por encima, azúcar que se parte
  yield osc(b, 0, .16, [0, 280 * k, .025, 140, .1, 76], 1.05, { at: .0008, tau: .034 });
  yield ruido(b, 0, .06, 0, 2600, .8, .7, { at: .0004, tau: .012 });
  yield satura(b, 2);
  yield ruido(b, 0, .014, 2, 2800, .7, 1.4, { at: .0002, tau: .002 });
  yield granos(b, 0, .03, 24, 1300, 5600, .0024, 1.2, { ses: 1.3 });
  yield granos(b, .034, .03, 24, 1700, 7000, .002, 1.2, { ses: 1.3 });
  yield ruido(b, .034, .06, 1, 3800, .9, .9, { at: .0004, tau: .008 });
  yield modos(b, .036, .55, [1760 * k, .11, 1, 2637 * k, .11, 1, 3520 * k, .09, .8, 5274 * k, .065, .6, 7040 * k, .04, .4]);
  yield satura(b, 1.3);
  yield granos(b, .06, .36, 34, 3000, 8800, .0045, .34, { ses: 1.7 });
  yield* sala(b, .22, .35, 5000);
}, { v: 3 });
fx('explosion', 1.6, -6, function* (b, v) {
  const k = v ? .9 : 1;
  yield osc(b, 0, 1, [0, 200 * k, .03, 108 * k, .12, 60, .5, 40, 1, 32], 1.25, { at: .001, tau: .22 });
  yield ruido(b, 0, 1.3, 0, [0, 7500, .06, 3200 * k, .25, 1100, .8, 420, 1.3, 220], .7, 1.9, { at: .0006, tau: .2 });
  yield ruido(b, .01, 1.4, 1, [0, 520, .4, 210, 1.4, 100], .8, 1.1, { at: .01, tau: .32, am: .5, af: 13 });
  yield satura(b, 3.2);
  yield ruido(b, 0, .5, 1, [0, 3600, .05, 2000, .5, 700], .6, 1, { at: .0005, tau: .07 });
  yield ruido(b, 0, .03, 2, 1500, .7, 1.5, { at: .0003, tau: .006 });
  yield satura(b, 1.4);
  yield granos(b, .12, 1.1, 60, 500, 4500, .0035, .34, { ses: 1.5 });                 // cascotes
  yield metal(b, .3, 340, .05, .1, 7, 1.05);
  yield* sala(b, .45, 1.1, 2100, .015);
}, { v: 2 });
fx('melaza_splash', .6, -14, function* (b, v) {
  const k = v ? .86 : 1;
  yield ruido(b, 0, .12, 0, [0, 2400 * k, .05, 900, .12, 420], .9, 1, { at: .0015, tau: .026 });
  yield osc(b, 0, .14, [0, 170 * k, .05, 90], .9, { at: .002, tau: .035 });
  yield satura(b, 1.8);
  for (let i = 0; i < 14; i++) burbuja(b, .02 + pow(az(), 1.4) * .42, enl(160, 850) * k, en(.03, .08), en(.1, .34), en(.5, 1.7));
  yield ruido(b, .04, .4, 1, [0, 700, .1, 1500, .38, 500], 2.6, .22, { at: .02, tau: .1, am: .75, af: 23 });
}, { v: 2 });
fx('chispazo', .36, -16, function* (b, v) {
  const k = [1, 1.12, .9][v];
  yield granos(b, 0, .3, 60, 2600, 9000, .0008, 1, { ses: 1.8 });
  yield ruido(b, 0, .2, 1, [0, 5200 * k, .2, 3000], 1.2, [0, .9, .03, .3, .05, .7, .09, .1, .11, .4, .2, 0], { at: .0004 });
  yield osc(b, 0, .16, 118 * k, [0, .5, .03, .1, .05, .4, .1, 0], { w: 2, an: .12, jit: .1 });
  yield filtro(b, 'hp', 420, .7);
}, { v: 3 });

//@@EFECTOS@@

//@@RESTO@@
})();
