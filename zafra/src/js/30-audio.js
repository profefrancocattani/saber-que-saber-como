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
function* voz(b, t, d, f, env, niv, F, o) {
  o = o || NADA;
  const i0 = max(0, t * SR | 0), n = min(d * SR | 0, b.length - i0); if (n <= 0) return;
  const T = temp(n), nf = F.length, sop = o.sop || 0, ton = o.ton === undefined ? 1 : o.ton, asp = o.asp || 0, jit = o.jit || 0, vib = o.vib || 0, esc = o.k || 1, iS = 1 / SR;
  const s1 = new Float64Array(nf), s2 = new Float64Array(nf), c1 = new Float64Array(nf), c2 = new Float64Array(nf), c3 = new Float64Array(nf), kg = new Float64Array(nf);
  let ph = 0, f0 = cur(f, 0, 1), a0 = cur(env, 0), mul = 1, sig = 1, alt = 0, r = az() * 65536 | 0, fv = 0;
  for (let i = 0; i < n; i += BL) {
    if (i && !(i & 4095)) yield;                                  // las voces largas se calculan en tramos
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

// ---------------------------------------------- Quien juega
const porc = (c, k) => typeof c === 'number' ? c * k : c.map((x, i) => i & 1 ? x * k : x);      // escala los valores de una curva
fx('paso', .2, -21, function* (b, v) {
  const k = [1, .9, 1.08, .96][v];
  yield osc(b, 0, .06, [0, 180 * k, .03, 96], .7, { at: .0015, tau: .013 });
  yield ruido(b, 0, .07, 0, 1250 * k, .8, .75, { at: .001, tau: .012 });
  yield granos(b, .002, .08, 26, 1500, 6000, .0013, .6, { ses: 1.4 });                  // tierra y bagazo
  yield ruido(b, .05 + v * .006, .08, 1, 2300 * k, .9, .32, { at: .008, tau: .016 });     // arrastra la suela
}, { v: 4, r: .06 });
fx('paso_chapa', .34, -20, function* (b, v) {
  const k = [1, 1.09, .93, 1.04][v];
  yield osc(b, 0, .07, [0, 190 * k, .03, 105], .7, { at: .001, tau: .015 });
  yield modos(b, .001, .5, [296 * k, .055, 1, 512 * k, .048, .85, 843 * k, .038, .7, 1390 * k, .028, .55, 2280 * k, .018, .4, 3610 * k, .01, .3]);
  yield ruido(b, 0, .03, 1, 2600, .8, .4, { at: .0006, tau: .006 });
  yield modos(b, .038 + v * .005, .16, [1720 * k, .012, 1, 2950 * k, .008, .7]);          // juego de los remaches
  yield* sala(b, .22, .26, 2600);
}, { v: 4, r: .05 });
fx('salto', .3, -20, function* (b) {
  yield* voz(b, 0, .17, [0, 205, .05, 258, .16, 190], [0, 0, .014, 1, .07, .55, .16, 0], .34, [[520, 4, 1], [1150, 5, .55], [2550, 6, .3]], { sop: .9, jit: .04 });
  yield ruido(b, .02, .22, 1, [0, 700, .1, 1600, .2, 900], 1.2, [0, 0, .06, .3, .2, 0]);     // ropa
  yield granos(b, 0, .03, 9, 1500, 5000, .0015, .28);
});
fx('caida', .36, -16, function* (b) {
  yield osc(b, 0, .16, [0, 190, .03, 104, .15, 70], .85, { at: .001, tau: .03 });
  yield ruido(b, 0, .12, 0, [0, 2000, .06, 900], .8, 1, { at: .001, tau: .024 });
  yield satura(b, 1.8);
  yield granos(b, .003, .12, 34, 1400, 6000, .0015, .8, { ses: 1.5 });
  yield eslabones(b, .03, .12, 5, 2300, .014, .24);                                      // hebilla y machete
  yield* voz(b, .035, .18, [0, 190, .15, 140], [0, 0, .02, 1, .16, 0], .2, [[430, 4, 1], [1050, 5, .6], [2400, 6, .4]], { sop: 1.4 });
});
fx('dolor', .4, -12, function* (b, v) {
  const A = [[[0, 700, .3, 560], 5, 1], [[0, 1250, .3, 1050], 6, .7], [2650, 7, .4], [3700, 7, .2]], U = [[[0, 480, .3, 400], 5, 1], [[0, 1000, .3, 820], 6, .6], [2500, 7, .3]];
  if (v === 0) yield* voz(b, 0, .32, [0, 205, .035, 268, .12, 236, .3, 158], [0, 0, .008, 1, .07, .7, .16, .32, .31, 0], .5, A, { sop: .35, asp: .22, jit: .05, sat: 1.4 });
  if (v === 1) yield* voz(b, 0, .27, [0, 236, .03, 288, .26, 176], [0, 0, .008, 1, .06, .62, .14, .25, .26, 0], .5, U, { sop: .5, asp: .3, jit: .06, sat: 1.6 });
  if (v === 2) { yield* voz(b, 0, .36, [0, 180, .05, 222, .34, 150], [0, 0, .01, 1, .1, .8, .2, .35, .35, 0], .5, U, { sop: .45, asp: .45, jit: .09, sat: 2 }); yield ruido(b, .03, .3, 1, 5200, 2, [0, 0, .05, .14, .28, 0]); }
  yield (osc(b, 0, .08, [0, 190, .04, 95], .5, { at: .001, tau: .018 }), ruido(b, 0, .05, 0, 1500, .8, .45, { at: .001, tau: .01 }));   // el golpe
  yield* sala(b, .14, .2, 2800);
}, { v: 3 });
fx('muerte', 1.75, -11, function* (b) {
  yield* voz(b, 0, .95, [0, 230, .06, 290, .3, 236, .9, 96], [0, 0, .01, 1, .12, .85, .35, .5, .6, .42, .92, 0], .5, [[[0, 720, .9, 420], 5, 1], [[0, 1250, .9, 850], 6, .65], [2600, 7, .35]], { sop: .5, asp: .35, jit: .1, sat: 1.8 });
  yield ruido(b, .35, .8, 1, [0, 1700, .7, 700], 1.6, [0, 0, .2, .28, .75, 0]);                // se va el aire
  yield (osc(b, .74, .3, [0, 150, .04, 78, .25, 50], 1.1, { at: .002, tau: .06 }), ruido(b, .74, .2, 0, [0, 1300, .15, 500], .8, .8, { at: .001, tau: .035 }));
  yield granos(b, .745, .25, 26, 900, 4500, .002, .4, { ses: 1.6 });
  yield modos(b, .93, .4, [1480, .07, 1, 2390, .055, .8, 3810, .045, .65, 5630, .03, .45]);          // cae el machete
  yield modos(b, 1.06, .22, [1505, .05, 1, 2420, .04, .8, 3850, .03, .6]);
  yield modos(b, 1.13, .14, [1470, .05, 1, 2380, .04, .8, 3790, .03, .6]);
  yield* sala(b, .3, .7, 2600);
});
fx('uso_no', .3, -18, function* (b) {
  for (const [t, g] of [[0, 1], [.105, .75]]) {
    yield (osc(b, t, .08, [0, 210, .04, 132], .8 * g, { at: .001, tau: .02 }), modos(b, t, .5 * g, [330, .024, 1, 585, .018, .8, 960, .012, .6, 1680, .006, .4]));
    yield modos(b, t + .012, .1 * g, [2700, .008, 1, 4100, .006, .7]);
  }
  yield* sala(b, .12, .16, 2200);
}, { r: .02 });
fx('pulso', 2, -31, function* (b) {
  yield ruido(b, 0, .8, 1, [0, 1150, .7, 2300], 1.6, [0, 0, .12, .5, .55, .8, .78, 0], { am: .12, af: 9 });      // entra el aire
  yield ruido(b, .92, 1, 1, [0, 1500, .9, 620], 1.5, [0, 0, .1, .7, .4, .45, .98, 0]);                          // sale
  for (const t of [.1, 1.05]) { yield osc(b, t, .12, [0, 92, .05, 58], .8, { at: .004, tau: .03 }); yield osc(b, t + .2, .1, [0, 104, .05, 66], .5, { at: .004, tau: .024 }); }
}, { r: .03 });

// ---------------------------------------------- Objetos
fx('item', .36, -17, function* (b) {
  yield cuerda(b, 0, 587.3, .34, .8, { br: .85, rt: .5, du: 7000 });
  yield cuerda(b, .062, 880, .29, 1, { br: .9, rt: .5, du: 8000 });
  yield granos(b, 0, .04, 8, 2500, 7000, .0015, .14);
}, { r: .01 });
fx('arma', 1, -12, function* (b) {
  yield (modos(b, 0, .6, [1900, .014, 1, 3150, .011, .8, 5000, .007, .5, 760, .016, .7]), osc(b, 0, .16, [0, 170, .05, 82], .9, { at: .001, tau: .04 }));
  yield modos(b, .075, .5, [2500, .012, 1, 4100, .008, .6, 980, .014, .6]);
  let i = 0; for (const f of [110, 164.8, 220, 329.6, 440]) yield cuerda(b, .13 + .013 * i++, f, .85, .62, { br: .7, rt: 1.5, du: 4500 });
  yield satura(b, 1.7);
  yield* sala(b, .2, .4, 3200);
}, { r: 0 });
fx('ficha', .5, -17, function* (b) {
  // chapita de bronce que salta sobre la mano
  let t = 0, g = 1; for (const d of [.1, .07, .045, .028, 0]) { const k = en(.985, 1.02); yield modos(b, t, .7 * g, [2150 * k, .042, 1, 3480 * k, .038, .9, 5210 * k, .028, .7, 7030 * k, .016, .5, 1130 * k, .012, .5]); t += d; g *= .62; }
}, { r: .02 });
fx('poder', 1.5, -12, function* (b) {
  // llamado de erke que se infla y una escala de cuerda que sube encima
  yield* voz(b, 0, .95, [0, 104, .1, 110, .9, 110], [0, 0, .1, .5, .5, 1, .8, .8, .95, 0], .42, [[[0, 380, .6, 720], 3, 1], [[0, 800, .6, 1500], 4, .7], [2400, 5, .35]], { jit: .012, vib: .008, vf: 6, sat: 2.4 });
  yield* voz(b, .05, .9, [0, 160, .1, 164.8], [0, 0, .15, .4, .5, 1, .85, 0], .24, [[[0, 420, .6, 800], 3, 1], [1600, 4, .6]], { jit: .012, sat: 1.6 });
  let i = 0; for (const f of [220, 261.6, 311.1, 329.6, 440, 523.3, 622.3, 659.3, 880]) yield cuerda(b, .3 + .058 * i++, f, .7, .34 + i * .03, { br: .85, rt: .9, du: 7000 });
  yield* vidrio(b, .75, .72, 1318.5, [0, 0, .06, 1, .3, .5, .7, 0], .1);
  yield* sala(b, .3, .8, 4000);
}, { r: 0 });
fx('secreto', 1.55, -13, function* (b) {
  // la escala de vidala, con su cuarta filosa, y un eco
  const f = [659.3, 622.3, 493.9, 523.3, 440, 659.3];
  for (let i = 0; i < 6; i++) yield cuerda(b, i * .105 + (i > 4 ? .05 : 0), f[i], .75, .6, { br: .7, rt: 1.1, du: 5000 });
  yield* voz(b, .1, 1.2, [0, 220, 1.2, 220], [0, 0, .5, 1, 1.15, 0], .09, [[420, 5, 1], [820, 6, .5], [2500, 7, .15]], { vib: .008, vf: 5, sop: .3 });
  yield (() => { const D = .21 * SR | 0; for (let i = D; i < b.length; i++) b[i] += b[i - D] * .36; })();
  yield* sala(b, .3, .9, 3600);
}, { r: 0 });
fx('fogon', 1.7, -13, function* (b) {
  yield ruido(b, 0, .1, 1, 3600, 1.2, [0, 0, .01, .5, .05, .2, .1, 0]);                       // fósforo
  yield ruido(b, .06, 1.2, 0, [0, 500, .16, 2300, .5, 900, 1.2, 420], .8, [0, 0, .14, 1, .4, .5, 1.2, 0], { am: .35, af: 11 });
  yield granos(b, .12, 1.4, 60, 1400, 7000, .0013, .5, { env: [0, 1, 1, .3] });
  let i = 0; for (const f of [110, 164.8, 220, 277.2, 329.6, 440]) yield cuerda(b, .3 + .03 * i++, f, 1.3, .5, { br: .55, rt: 2, du: 3200 });
  yield* sala(b, .22, .7, 3000);
}, { r: 0 });
// ---------------------------------------------- Interfaz
fx('ui_mover', .07, -21, function* (b) { yield modos(b, .0005, .8, [1450, .006, 1, 2320, .005, .7, 760, .007, .6]); }, { r: 0 });
fx('ui_ok', .32, -17, function* (b) {
  yield modos(b, .0005, .5, [1450, .006, 1, 2320, .005, .7, 760, .007, .6]);
  yield (cuerda(b, .004, 440, .3, .6, { br: .8, rt: .5, du: 6000 }), cuerda(b, .05, 659.3, .26, .8, { br: .85, rt: .5, du: 7000 }));
}, { r: 0 });
fx('ui_no', .3, -18, function* (b) {
  yield (cuerda(b, 0, 155.6, .14, .9, { br: .2, rt: .16, du: 1600 }), modos(b, 0, .3, [420, .012, 1, 760, .008, .7]));
  yield (cuerda(b, .095, 146.8, .18, .9, { br: .2, rt: .2, du: 1600 }), modos(b, .095, .3, [390, .012, 1, 700, .008, .7]));
}, { r: 0 });
fx('conteo', .08, -22, function* (b) { yield modos(b, .0005, .8, [2150, .011, 1, 3480, .009, .8, 5210, .006, .5, 1075, .006, .5]); }, { r: .01 });

// ---------------------------------------------- Mundo
const TABLON = [96, .07, 1, 171, .055, .9, 268, .04, .8, 430, .025, .6, 760, .012, .5];
fx('puerta_abre', 1.15, -14, function* (b) {
  yield (modos(b, 0, .5, [1250, .012, 1, 2300, .009, .7, 3700, .006, .5]), osc(b, 0, .09, [0, 180, .04, 90], .6, { tau: .02 }));
  yield modos(b, .07, .4, [980, .014, 1, 1900, .01, .7, 3100, .006, .5]);
  yield chirrido(b, .12, .72, [0, 16, .3, 38, .7, 24], .34, [620, .009, 1, 1130, .008, .8, 1880, .006, .7, 2900, .004, .4], { env: [0, .5, .2, 1, .7, .3], f: [0, .9, .35, 1.2, .7, .95] });
  yield ruido(b, .1, .85, 0, [0, 260, .4, 420, .85, 240], .9, [0, 0, .1, .5, .7, .45, .85, 0], { am: .5, af: 14 });
  yield (modos(b, .93, .7, TABLON), ruido(b, .93, .08, 0, 900, .8, .4, { at: .001, tau: .015 }));
  yield* sala(b, .22, .4, 2200);
});
fx('puerta_cierra', 1.05, -12, function* (b) {
  yield chirrido(b, 0, .34, [0, 26, .34, 44], .26, [560, .009, 1, 1040, .008, .8, 1760, .006, .6], { env: [0, .4, .2, 1, .34, .4], f: [0, 1.1, .34, .85] });
  yield ruido(b, 0, .42, 0, [0, 240, .4, 460], .9, [0, 0, .1, .35, .38, .6, .42, 0], { am: .5, af: 15 });
  yield (osc(b, .4, .3, [0, 190, .03, 98, .2, 58], 1.2, { at: .001, tau: .06 }), ruido(b, .4, .2, 0, [0, 2200, .15, 600], .8, 1, { at: .0006, tau: .03 }));
  yield modos(b, .4, .7, TABLON);
  yield satura(b, 1.6);
  yield (metal(b, .405, 610, .035, .3, 6, 1.2), modos(b, .47, .3, [1250, .012, 1, 2300, .009, .7, 3700, .006, .5]));
  yield* sala(b, .32, .55, 2200);
});
fx('puerta_traba', .5, -15, function* (b) {
  for (const [t, g] of [[0, 1], [.095, .8], [.2, .95]]) { yield (modos(b, t, .55 * g, TABLON), ruido(b, t, .05, 0, 1100, .8, .5 * g, { at: .0008, tau: .01 })); yield eslabones(b, t + .008, .06, 5, 1900, .016, .3 * g); }
  yield* sala(b, .18, .24, 2600);
});
fx('montacargas', 1.7, -15, function* (b) {
  yield osc(b, .06, 1.6, [0, 41, .5, 72, 1.6, 76], [0, 0, .3, .5, 1.4, .5, 1.6, 0], { w: 1, jit: .03, sal: .1 });
  yield osc(b, .06, 1.6, [0, 83, .5, 145, 1.6, 153], [0, 0, .3, .4, 1.4, .4, 1.6, 0], { w: 2, an: .3, jit: .02, sal: .1 });
  yield (filtro(b, 'hp', 90, .7), filtro(b, 'lp', 1300, 1.1));
  yield (metal(b, 0, 260, .05, .6, 6, 1.15), osc(b, 0, .15, [0, 170, .05, 84], .8, { tau: .035 }));
  yield chirrido(b, .12, 1.45, [0, 7, .5, 13, 1.4, 13.5], .9, [890, .012, 1, 1530, .01, .8, 2650, .007, .7, 4100, .004, .4]);     // trinquete
  yield eslabones(b, .1, 1.45, 26, 1700, .02, .34);
  yield* sala(b, .22, .4, 2400);
});
fx('montacargas_fin', .75, -13, function* (b) {
  yield (osc(b, 0, .25, [0, 140, .04, 72, .2, 48], 1.1, { at: .001, tau: .06 }), ruido(b, 0, .1, 0, [0, 2400, .08, 700], .8, .8, { at: .0006, tau: .018 }));
  yield metal(b, 0, 235, .09, .55, 8, 1.15);
  yield satura(b, 1.7);
  yield eslabones(b, .04, .4, 12, 1700, .025, .28, { ses: 1.6 });
  yield ruido(b, .05, .3, 2, 3800, .8, .1, { at: .01, tau: .08 });
  yield* sala(b, .28, .5, 2200);
});
fx('palanca', .5, -15, function* (b) {
  for (let i = 0; i < 4; i++) yield modos(b, .002 + .055 * i - .006 * i * i, .3 + i * .06, [1150, .01, 1, 2080, .008, .8, 3400, .005, .5]);
  yield (metal(b, .2, 470, .045, .7, 7, 1.2), osc(b, .2, .12, [0, 220, .04, 105], .9, { at: .001, tau: .026 }));
  yield modos(b, .25, .16, [2600, .03, 1, 2720, .03, .9, 4300, .02, .5]);                             // resorte
  yield* sala(b, .22, .3, 2800);
});
fx('prensa', 1.35, -8, function* (b) {
  yield osc(b, .12, .6, [0, 200, .025, 104, .1, 66, .6, 44], 1, { at: .001, tau: .1 });
  yield ruido(b, .12, .5, 0, [0, 6500, .05, 2600, .4, 600], .8, 1.6, { at: .0006, tau: .065 });
  yield metal(b, .12, 168, .15, .7, 9, 1.1);
  yield satura(b, 2.4);
  yield metal(b, .121, 610, .08, .7, 8, 1.2);
  yield ruido(b, .121, .03, 2, 2400, .7, 1.3, { at: .0003, tau: .004 });
  yield ruido(b, 0, .13, 2, [0, 2200, .12, 4200], .8, [0, 0, .03, .1, .11, .2, .13, 0]);
  yield ruido(b, .3, .95, 2, [0, 2600, .9, 4600], .8, .3, { at: .06, tau: .24 });                     // suelta el vapor
  yield modos(b, .42, .3, [1250, .012, 1, 2300, .009, .7]);
  yield* sala(b, .4, .8, 2600, .012);
});
fx('portal', 1.7, -10, function* (b) {
  yield* vidrio(b, 0, .62, [0, 220, .6, 740], [0, 0, .3, .25, .6, 1, .62, .2], .3);                       // la luz se junta
  yield ruido(b, 0, .62, 1, [0, 500, .6, 4200], 2, [0, 0, .58, .7, .62, 0], { am: .5, af: [0, 8, .6, 30] });
  yield osc(b, .6, .8, [0, 200, .03, 104, .12, 58, .7, 40], 1.3, { at: .001, tau: .16 });
  yield ruido(b, .6, .6, 0, [0, 6000, .06, 2000, .5, 400], .8, 1.1, { at: .0006, tau: .08 });
  yield satura(b, 2.2);
  yield modos(b, .604, .2, [740, .26, 1, 1047, .24, .9, 1717, .2, .7, 2430, .15, .5, 4900, .08, .3]);
  yield granos(b, .62, .8, 46, 2400, 8800, .0012, .34, { ses: 1.7 });
  yield* sala(b, .4, .9, 3200, .01);
});

// ---------------------------------------------- Ataques
fx('fija', .8, -13, function* (b) {
  // cuerda frotada que se tensa: sube y tiembla cada vez más rápido
  const f = [0, 440, .35, 660, .72, 1244, .8, 1318], e = [0, 0, .06, .35, .7, 1, .76, 1, .8, 0];
  yield* voz(b, 0, .8, f, e, .32, [[1200, 1.4, 1], [2600, 2.5, .8], [4200, 3, .5]], { jit: .012, vib: [0, .004, .7, .02], vf: [0, 9, .7, 24] });
  yield osc(b, 0, .8, porc(f, 1.5), porc(e, .16), { w: 3 });
  yield modos(b, .755, .4, [2637, .012, 1, 3951, .009, .7]);
}, { r: 0 });
fx('lanza', .45, -16, function* (b) {
  yield granos(b, 0, .05, 14, 800, 3600, .0024, .7, { ses: 1.4 });
  yield ruido(b, 0, .42, 1, [0, 700, .1, 1900, .4, 800], 2, [0, 0, .05, 1, .2, .5, .42, 0], { am: .8, af: [0, 24, .4, 15] });    // gira en el aire
  yield ruido(b, 0, .3, 0, [0, 420, .3, 200], .9, [0, 0, .05, .5, .28, 0]);
});
fx('llamarada', 1.15, -11, function* (b) {
  yield ruido(b, 0, 1.1, 0, [0, 900, .08, 3400, .4, 1900, 1.1, 420], .8, [0, 0, .04, 1, .5, .75, 1.1, 0], { am: .3, af: 17 });
  yield ruido(b, 0, 1.1, 1, [0, 180, .1, 420, 1.1, 150], 1.1, [0, 0, .05, 1, .6, .6, 1.1, 0], { am: .4, af: 11 });
  yield osc(b, 0, .3, [0, 160, .1, 78, .3, 56], .8, { at: .003, tau: .08 });
  yield satura(b, 2.4);
  yield granos(b, .05, .95, 70, 1800, 8000, .0012, .5, { ses: 1.2 });
  yield* sala(b, .22, .5, 2400);
});
fx('embestida', .95, -12, function* (b) {
  // tropel que se acerca y corta el aire
  let t = 0; for (let i = 0; i < 8; i++) { const g = .35 + .65 * i / 7; yield (osc(b, t, .13, [0, 190, .03, 96, .12, 62], 1.1 * g, { at: .001, tau: .03 }), ruido(b, t, .07, 0, 1500, .8, .8 * g, { at: .001, tau: .014 })); t += i % 3 === 2 ? .135 : .085; }
  yield satura(b, 1.9);
  yield ruido(b, 0, .93, 1, [0, 350, .7, 1700, .93, 900], 1.4, [0, 0, .7, .75, .93, 0]);
  yield granos(b, .1, .8, 30, 1200, 5000, .0016, .3, { env: [0, .3, 1, 1] });
  yield* sala(b, .2, .35, 2200);
});
fx('mortero', .8, -9, function* (b) {
  yield (ruido(b, 0, .02, 2, 1800, .7, 1.3, { at: .0003, tau: .003 }), osc(b, 0, .4, [0, 260, .02, 150, .08, 92, .4, 60], 1.2, { at: .0008, tau: .08 }));
  yield ruido(b, 0, .4, 1, [0, 520, .1, 330, .4, 240], 3.2, 1.5, { at: .001, tau: .07 });                 // boca hueca
  yield ruido(b, 0, .3, 0, [0, 4500, .05, 1600, .3, 500], .8, 1, { at: .0005, tau: .04 });
  yield satura(b, 2.4);
  yield metal(b, .002, 395, .06, .35, 6, 1.1);
  yield ruido(b, .05, .5, 2, 3000, .8, .12, { at: .02, tau: .1 });
  yield* sala(b, .4, .6, 2400);
});
fx('silbido', 1.35, -15, function* (b) {
  const f = [0, 2150, .4, 1900, 1.32, 760], e = [0, 0, .25, .3, 1.2, 1, 1.35, 0];
  yield osc(b, 0, 1.35, f, porc(e, .5), { w: 3, vib: .006, vf: 9, sal: .02 });
  yield osc(b, 0, 1.35, porc(f, 1.012), porc(e, .3), { vib: .01, vf: 7, sal: .02 });
  yield ruido(b, 0, 1.35, 1, f, 9, porc(e, .55), { sal: .02 });
  yield ruido(b, 0, 1.35, 1, porc(f, .5), 1.2, porc(e, .3), { sal: .02, am: .4, af: 26 });
}, { r: .02 });
fx('escudo', .7, -13, function* (b) {
  yield ruido(b, 0, .012, 2, 2600, .7, 1, { at: .0002, tau: .002 });
  yield modos(b, 0, .75, [186, .11, 1, 331, .12, .9, 553, .1, .8, 842, .085, .7, 1290, .07, .6, 2010, .05, .45, 3120, .03, .3]);     // plancha de cobre
  yield osc(b, 0, .12, [0, 220, .04, 118], .7, { at: .001, tau: .025 });
  yield satura(b, 1.6);
  yield modos(b, .004, .14, [2790, .14, 1, 2830, .14, .9, 4460, .1, .6]);
  yield* sala(b, .25, .4, 3000);
});
// ---------------------------------------------- Enemigos
// Peón: caña seca que cruje y soplo dentro de un tubo hueco
const FIBRA = [780, .007, 1, 1340, .006, .9, 2150, .004, .7, 3300, .003, .5];
function* soplo(b, t, d, f, env, a) {                      // soplar una caña: ruido en los armónicos impares del tubo
  yield ruido(b, t, d, 1, f, 11, porc(env, a), { at: .004 });
  yield ruido(b, t, d, 1, porc(f, 3), 12, porc(env, a * .55), { at: .004 });
  yield ruido(b, t, d, 1, porc(f, 5), 10, porc(env, a * .3), { at: .004 });
  yield ruido(b, t, d, 1, 2600, .7, porc(env, a * .3), { at: .004, am: .4, af: 23 });
}
fx('peon_ve', .85, -11, function* (b) {
  yield* soplo(b, .02, .78, [0, 210, .22, 420, .5, 372, .78, 250], [0, 0, .06, .4, .24, 1, .4, .5, .78, 0], .8);
  yield chirrido(b, 0, .34, [0, 58, .34, 24], 1.1, FIBRA, { env: [0, .6, .1, 1, .34, .7], f: [0, .85, .3, 1.25] });
  yield granos(b, 0, .3, 36, 900, 5000, .0026, 1.5, { ses: 1.3 });
  yield granos(b, .35, .4, 9, 800, 3600, .003, .7);
  yield* sala(b, .22, .4, 3000);
});
fx('peon_ataca', .7, -11, function* (b) {
  yield granos(b, 0, .12, 36, 900, 4600, .0026, 1.6, { ses: 1.3 });
  yield* soplo(b, .03, .5, [0, 560, .1, 430, .45, 215], [0, 0, .03, 1, .14, .7, .48, 0], .8);
  yield ruido(b, .02, .26, 1, [0, 800, .1, 2100, .25, 900], 1.8, [0, 0, .08, .6, .24, 0]);
  yield granos(b, .2, .3, 12, 700, 3000, .003, .6);
  yield* sala(b, .2, .35, 2800);
});
fx('peon_dolor', .42, -14, function* (b, v) {
  const k = [1, 1.14, .88][v];
  yield granos(b, 0, .035, 24, 1000, 5200, .0028, 1.8, { ses: 1.4 });
  yield modos(b, .001, .8, porc(FIBRA, 1).map((x, i) => i % 3 ? x * 1.4 : x * k));
  yield* soplo(b, .012, .3, [0, 610 * k, .28, 290 * k], [0, 0, .015, 1, .1, .5, .3, 0], .8);
  yield granos(b, .07, .22, 10, 800, 3200, .003, .8);
  yield* sala(b, .16, .25, 3000);
}, { v: 3 });
fx('peon_muere', 1.5, -12, function* (b, v) {
  const k = v ? .9 : 1;
  yield* soplo(b, 0, 1.1, [0, 470 * k, .3, 400 * k, 1.1, 128 * k], [0, 0, .03, 1, .4, .6, 1.1, 0], .9);
  yield granos(b, 0, .95, 80, 800, 4800, .0028, 1.4, { ses: 1.5 });
  yield chirrido(b, .1, .5, [0, 48, .5, 15], .45, FIBRA, { f: [0, 1.15, .5, .7] });
  yield (osc(b, .66, .25, [0, 165, .04, 86, .2, 56], .9, { at: .002, tau: .05 }), granos(b, .64, .16, 56, 900, 5000, .0026, 1.5, { ses: 1.3 }));   // se desarma el atado
  yield ruido(b, .66, .5, 1, [0, 3400, .4, 1800], .8, .4, { at: .006, tau: .1 });
  yield granos(b, .85, .5, 16, 900, 4000, .0024, .3, { ses: 1.5 });
  yield* sala(b, .22, .5, 2800);
}, { v: 2 });
fx('peon_idle', 1, -18, function* (b, v) {
  yield chirrido(b, .02, .5, v ? [0, 34, .5, 13] : [0, 11, .5, 30], .7, FIBRA, { env: [0, .6, .3, 1, .5, .5], f: v ? [0, 1.1, .5, .8] : [0, .75, .5, 1.05] });
  yield* soplo(b, .3, .65, [0, 190, .3, 236, .65, 176], [0, 0, .25, 1, .65, 0], .5);
  yield granos(b, .55, .4, 9, 800, 3200, .0026, .4);
}, { v: 2 });

// Capataz: silbido de labios y órdenes masticadas entre dientes
function* silba(b, t, d, f, env, a) {
  yield osc(b, t, d, f, porc(env, a), { at: .012, sal: .02, vib: .006, vf: 6.5 });
  yield osc(b, t, d, porc(f, 2), porc(env, a * .1), { at: .012, sal: .02, vib: .006, vf: 6.5 });
  yield ruido(b, t, d, 1, f, 9, porc(env, a * .5), { at: .01, sal: .02 });
}
// cada sílaba: [inicio, duración, altura, primer formante]. La boca casi cerrada: poco agudo y mucha ese
function* masca(b, t, sil, a, k) {
  for (const [u, d, f, g] of sil) {
    yield* voz(b, t + u, d, [0, f * 1.06, d * .3, f * 1.12, d, f * .88], [0, 0, .014, 1, d * .6, .8, d, 0], a, [[[0, g, d, g * .82], 5, 1], [[0, 1420 * k, d, 1250 * k], 8, .34], [2500 * k, 8, .3], [3400, 9, .16]], { asp: .28, jit: .045, sat: 1.8, sop: .12 });
    yield ruido(b, t + u + d * .72, .085, 1, enl(5200, 6400), 3.2, [0, 0, .03, a * .75, .085, 0]);
  }
}
fx('capataz_ve', 1, -11, function* (b) {
  yield* silba(b, 0, .27, [0, 1350, .07, 2250, .2, 2400, .27, 1900], [0, 0, .03, 1, .22, .8, .27, 0], .8);
  yield* silba(b, .31, .34, [0, 1700, .08, 2650, .26, 2560, .34, 1500], [0, 0, .03, 1, .26, .9, .34, 0], .9);
  yield* masca(b, .62, [[0, .12, 128, 330], [.13, .2, 146, 420]], .4, 1);
  yield* sala(b, .28, .5, 4200);
});
fx('capataz_ataca', .75, -11, function* (b) {
  yield* masca(b, 0, [[0, .1, 122, 340], [.11, .1, 134, 400], [.22, .19, 152, 450]], .5, 1);
  yield* silba(b, .4, .17, [0, 1500, .05, 2500, .17, 3050], [0, 0, .02, 1, .12, .9, .17, 0], .75);
  yield modos(b, .4, .2, [1900, .01, 1, 3150, .008, .7]);
  yield* sala(b, .24, .4, 4000);
});
fx('capataz_dolor', .46, -14, function* (b, v) {
  const k = v ? 1.12 : 1;
  yield* voz(b, 0, .32, [0, 168 * k, .04, 206 * k, .3, 112 * k], [0, 0, .008, 1, .12, .7, .32, 0], .5, [[[0, 420, .3, 300], 5, 1], [[0, 1500, .3, 1250], 8, .4], [2600, 8, .3]], { asp: .4, jit: .08, sat: 2.2, sop: .15 });
  yield ruido(b, .06, .32, 1, [0, 6000, .3, 5000], 3, [0, 0, .06, .34, .3, 0]);
  yield ruido(b, 0, .05, 0, 1400, .8, .4, { at: .001, tau: .01 });
  yield* sala(b, .18, .25, 3600);
}, { v: 2 });
fx('capataz_muere', 1.6, -12, function* (b) {
  yield* voz(b, 0, .85, [0, 188, .08, 206, .4, 128, .85, 62], [0, 0, .01, 1, .3, .75, .85, 0], .5, [[[0, 480, .8, 290], 5, 1], [[0, 1500, .8, 1050], 8, .4], [2500, 8, .25]], { asp: .5, jit: .1, sat: 2.2, sop: .18 });
  yield* silba(b, .5, .95, [0, 2350, .15, 2500, .5, 1500, .95, 560], [0, 0, .06, .9, .5, .6, .95, 0], .5);      // el silbido se le cae
  yield ruido(b, .25, 1.1, 1, [0, 6000, 1, 3600], 2.4, [0, 0, .15, .26, 1.05, 0], { am: .4, af: 9 });
  yield (osc(b, .98, .25, [0, 150, .04, 80, .2, 52], .8, { at: .002, tau: .05 }), eslabones(b, 1, .2, 6, 2100, .015, .2));
  yield* sala(b, .3, .6, 3600);
});
fx('capataz_idle', 1.35, -18, function* (b, v) {
  if (v) { yield* silba(b, 0, .3, [0, 1480, .1, 1560, .3, 1480], [0, 0, .06, 1, .3, 0], .45); yield* silba(b, .34, .22, [0, 1760, .2, 1720], [0, 0, .05, 1, .22, 0], .4); yield* silba(b, .6, .55, [0, 1320, .3, 1390, .55, 1240], [0, 0, .08, 1, .55, 0], .42); }
  else yield* masca(b, 0, [[0, .13, 104, 320], [.16, .1, 112, 380], [.29, .16, 98, 300], [.55, .11, 116, 400], [.69, .24, 92, 310]], .5, 1);
  yield* sala(b, .2, .35, 3200);
}, { v: 2 });

// Perro: gruñido y ladrido con la cadena siempre encima
function* ladra(b, t, k, a) {
  yield* voz(b, t, .2, [0, 150 * k, .025, 330 * k, .08, 250 * k, .19, 120 * k], [0, 0, .008, 1, .07, .8, .2, 0], a, [[[0, 480, .04, 800, .19, 440], 3.5, 1], [[0, 1150, .04, 1500, .19, 1000], 4.5, .8], [2700, 5, .45], [3900, 5, .25]], { sop: .6, asp: .4, jit: .08, sat: 2.6, k });
  yield ruido(b, t, .03, 0, 2200, .8, a * .7, { at: .0006, tau: .007 });
}
fx('perro_ve', .85, -10, function* (b) {
  yield* ladra(b, .01, 1, .6);
  yield* ladra(b, .27, 1.1, .7);
  yield eslabones(b, .04, .7, 18, 2500, .022, .34);
  yield* sala(b, .26, .4, 3000);
});
fx('perro_ataca', .7, -11, function* (b) {
  yield* voz(b, 0, .42, [0, 82, .2, 118, .4, 190], [0, 0, .05, .6, .3, 1, .42, 0], .55, [[[0, 380, .38, 820], 3, 1], [[0, 1000, .38, 1700], 4, .8], [2700, 5, .5]], { asp: .75, jit: .16, sop: .7, sat: 3 });
  yield (modos(b, .43, .9, [1700, .007, 1, 2600, .006, .8, 4100, .004, .6, 900, .008, .7]), osc(b, .43, .1, [0, 190, .04, 95], .8, { at: .001, tau: .022 }));    // dentellada
  yield eslabones(b, .08, .5, 14, 2500, .02, .3);
  yield* sala(b, .2, .3, 3000);
});
fx('perro_dolor', .45, -14, function* (b, v) {
  const k = v ? 1.15 : 1;
  yield* voz(b, 0, .32, [0, 430 * k, .04, 930 * k, .12, 800 * k, .3, 360 * k], [0, 0, .008, 1, .12, .8, .32, 0], .5, [[[0, 900, .3, 700], 3, 1], [1850, 4, .6], [3100, 5, .4]], { asp: .12, jit: .03, sop: .2, sat: 1.4, vib: .02, vf: 14 });
  yield eslabones(b, .01, .3, 7, 2600, .022, .34);
  yield* sala(b, .2, .3, 3200);
}, { v: 2 });
fx('perro_muere', 1.45, -12, function* (b) {
  yield* voz(b, 0, .75, [0, 520, .08, 860, .35, 700, .75, 230], [0, 0, .01, 1, .35, .6, .75, 0], .42, [[[0, 950, .7, 600], 3, 1], [1800, 4, .55], [3000, 5, .35]], { asp: .15, jit: .04, sop: .25, sat: 1.5, vib: [0, .015, .7, .06], vf: 11 });
  yield* voz(b, .5, .75, [0, 105, .7, 48], [0, 0, .12, 1, .75, 0], .4, [[[0, 480, .7, 280], 3, 1], [1050, 4, .6], [2500, 5, .35]], { asp: .7, jit: .15, sop: .8, sat: 2.4 });
  yield eslabones(b, .55, .75, 34, 2200, .03, .5, { ses: 1.5 });                                                        // la cadena se desparrama
  yield (osc(b, .62, .25, [0, 160, .04, 82, .2, 54], .9, { at: .002, tau: .05 }), ruido(b, .62, .1, 0, 1200, .8, .5, { at: .001, tau: .02 }));
  yield* sala(b, .24, .5, 3000);
});
fx('perro_idle', 1.2, -18, function* (b, v) {
  if (v) yield* voz(b, 0, .9, [0, 58, .4, 74, .9, 54], [0, 0, .25, 1, .6, .8, .9, 0], .5, [[420, 3, 1], [1000, 4, .6], [2400, 5, .4]], { asp: .8, jit: .14, sop: .5, sat: 2.4 });
  else for (let i = 0; i < 5; i++) yield ruido(b, .02 + i * .2, .15, 1, i & 1 ? [0, 1000, .14, 700] : [0, 1300, .14, 1900], 1.7, [0, 0, .04, i & 1 ? .8 : .55, .15, 0]);     // jadeo
  yield eslabones(b, v ? .3 : .1, .8, 7, 2500, .024, .5);
}, { v: 2 });

// Luz mala: canta como el borde de una copa. Parciales de vidrio que laten entre sí
function* vidrio(b, t, d, f, env, a) {
  const P = [1, 1, 2.32, .46, 4.25, .24, 6.63, .12];
  for (let i = 0; i < 8; i += 2) for (const z of [1, 1.0045]) yield osc(b, t, d, porc(f, P[i] * z), porc(env, a * P[i + 1]), { at: .012, sal: .03, vib: .005, vf: 4.6 + i * .5, fa: az() });
}
fx('luzmala_ve', 1.2, -12, function* (b) {
  yield* vidrio(b, 0, 1.05, [0, 587, .32, 1175, .7, 1109, 1.05, 1175], [0, 0, .28, 1, .7, .5, 1.05, 0], .42);
  yield* vidrio(b, .16, .9, [0, 830, .3, 1661, .9, 1568], [0, 0, .25, 1, .55, .5, .9, 0], .26);
  yield modos(b, .3, .3, [2349, .2, 1, 5450, .12, .6, 3322, .16, .6]);
  yield* sala(b, .4, .8, 5000);
});
fx('luzmala_ataca', .8, -12, function* (b) {
  yield* vidrio(b, 0, .36, [0, 990, .34, 2350], [0, 0, .3, 1, .36, .2], .5);
  yield ruido(b, 0, .34, 1, [0, 2600, .32, 8000], 3, [0, 0, .3, .5, .34, 0]);
  yield modos(b, .34, .5, [1865, .13, 1, 2794, .13, .8, 4330, .1, .7, 7920, .05, .4]);
  yield (ruido(b, .34, .12, 1, [0, 6500, .1, 2600], 1.2, .8, { at: .0005, tau: .02 }), osc(b, .34, .16, [0, 620, .05, 200, .15, 110], .6, { at: .0008, tau: .035 }));
  yield* sala(b, .35, .6, 5000);
});
fx('luzmala_dolor', .55, -14, function* (b, v) {
  const k = v ? 1.12 : 1;
  yield granos(b, 0, .02, 12, 3000, 9000, .0018, .7);
  yield modos(b, 0, .4, [1900 * k, .06, 1, 3130 * k, .05, .9, 4720 * k, .04, .7, 6950 * k, .025, .5]);
  yield osc(b, .01, .42, [0, 1720 * k, .4, 900 * k], [0, .5, .4, 0], { vib: .07, vf: 27 });
  yield osc(b, .01, .42, [0, 2510 * k, .4, 1290 * k], [0, .25, .4, 0], { vib: .07, vf: 31 });
  yield* sala(b, .3, .5, 5000);
}, { v: 2 });
fx('luzmala_muere', 1.7, -12, function* (b) {
  yield* vidrio(b, 0, 1.3, [0, 1480, .3, 1320, 1.3, 311], [0, 0, .02, 1, .5, .6, 1.3, 0], .4);
  yield ruido(b, .12, .04, 2, 3200, .8, .9, { at: .0004, tau: .007 });
  for (let i = 0; i < 4; i++) yield eslabones(b, .12 + i * .05, 1.05, 12, 3300 - i * 300, .05, .3, { ses: 1.9 });                 // se astilla y cae
  yield granos(b, .12, 1, 40, 4000, 9500, .003, .3, { ses: 1.6 });
  yield* sala(b, .36, .8, 5200);
});
fx('luzmala_idle', 1.7, -20, function* (b) {
  yield* vidrio(b, 0, 1.65, [0, 523, .8, 540, 1.65, 519], [0, 0, .6, 1, 1.1, .8, 1.65, 0], .4);
  yield* vidrio(b, .3, 1.2, [0, 740, 1.2, 733], [0, 0, .5, 1, 1.2, 0], .2);
}, { r: .06 });

// Almamula: relincho con hierro en la boca
const HIERRO = (b, t, f, a) => { modos(b, t, a, [f, .12, 1, f * 1.71, .1, .85, f * 2.63, .075, .7, f * 3.9, .05, .5, f * 5.6, .03, .35]); ruido(b, t, .012, 2, 3000, .7, a * .7, { at: .0003, tau: .002 }); };
const RELINCHO = [[1050, 2.6, 1], [1950, 3.5, .85], [3300, 5, .55], [4600, 5, .25]];
function* resopla(b, t, d, a) {                                     // aire por los belfos
  yield ruido(b, t, d, 1, [0, 1000, d, 620], 1, [0, 0, .03, a, d * .6, a * .7, d, 0], { am: .9, af: [0, 29, d, 20] });
  yield* voz(b, t, d, [0, 74, d, 52], [0, 0, .03, 1, d, 0], a * .4, [[330, 3, 1], [900, 4, .5]], { asp: .6, jit: .2, sop: .4, sat: 2 });
}
fx('almamula_ve', 1.35, -10, function* (b) {
  yield HIERRO(b, .005, 620, .35);
  yield* voz(b, .02, 1.12, [0, 520, .12, 1020, .3, 1110, .7, 860, 1.12, 430], [0, 0, .02, .8, .15, 1, .6, .75, 1.12, 0], .55, RELINCHO, { vib: [0, .03, .2, .11, 1, .13], vf: [0, 15, 1.1, 11], sop: .3, asp: .14, jit: .05, sat: 1.9 });
  yield HIERRO(b, .56, 700, .4);
  yield HIERRO(b, .98, 590, .3);
  yield* sala(b, .3, .55, 3600);
});
fx('almamula_ataca', .85, -11, function* (b) {
  yield* resopla(b, 0, .32, 1);
  yield (osc(b, .33, .25, [0, 210, .03, 100, .2, 58], 1.2, { at: .001, tau: .05 }), ruido(b, .33, .1, 0, 2200, .8, .8, { at: .0006, tau: .02 }));     // patada de hierro
  yield HIERRO(b, .331, 540, .8);
  yield satura(b, 1.6);
  yield* voz(b, .36, .3, [0, 900, .06, 1180, .3, 640], [0, 0, .02, 1, .3, 0], .28, RELINCHO, { vib: .1, vf: 14, sop: .3, sat: 1.6 });
  yield* sala(b, .28, .4, 3400);
});
fx('almamula_dolor', .5, -14, function* (b, v) {
  const k = v ? 1.12 : 1;
  yield* voz(b, 0, .36, [0, 900 * k, .05, 1400 * k, .15, 1150 * k, .36, 640 * k], [0, 0, .01, 1, .15, .7, .36, 0], .5, RELINCHO, { vib: .09, vf: 17, sop: .25, asp: .2, jit: .05, sat: 1.8 });
  yield HIERRO(b, .012, 760 * k, .4);
  yield* sala(b, .24, .35, 3600);
}, { v: 2 });
fx('almamula_muere', 1.9, -11, function* (b) {
  yield* voz(b, 0, 1.25, [0, 700, .1, 1180, .4, 980, .8, 520, 1.25, 170], [0, 0, .02, 1, .5, .75, 1.25, 0], .5, RELINCHO.map(([f, q, g]) => [[0, f, 1.2, f * .55], q, g]), { vib: [0, .08, 1.2, .16], vf: [0, 15, 1.2, 5.5], sop: .35, asp: .25, jit: .07, sat: 2 });
  yield (osc(b, .92, .35, [0, 170, .04, 84, .3, 48], 1.2, { at: .001, tau: .08 }), ruido(b, .92, .15, 0, 1700, .8, .8, { at: .001, tau: .03 }));
  yield HIERRO(b, .925, 430, .7);
  yield eslabones(b, .95, .7, 16, 1500, .05, .45, { ses: 1.6 });
  yield HIERRO(b, 1.17, 610, .35);
  yield* sala(b, .3, .7, 3200);
});
fx('almamula_idle', 1.25, -17, function* (b, v) {
  if (v) { yield* voz(b, .02, .55, [0, 420, .2, 560, .55, 380], [0, 0, .1, 1, .55, 0], .3, RELINCHO, { vib: .08, vf: 12, sop: .5, sat: 1.4 }); yield* resopla(b, .6, .45, .6); }
  else yield* resopla(b, .1, .6, .9);
  for (const t of v ? [.3, .72] : [.02, .5, .78, .97]) yield HIERRO(b, t, en(900, 1250), .16);                                            // muerde el freno
  yield* sala(b, .16, .3, 3200);
}, { v: 2 });

// Calderero: presión de vapor, pito de caldera y un tanque que retumba
const TANQUE = [92, .16, 1, 151, .14, .9, 236, .1, .8, 377, .08, .6, 612, .05, .45, 1040, .03, .3];
function* pito(b, t, d, f, env, a) {
  for (const [k, g] of [[1, 1], [1.26, .8], [1.58, .7]]) yield osc(b, t, d, porc(f, k), porc(env, a * g), { w: 3, at: .02, sal: .05, vib: .006, vf: 7 + k, jit: .012 });
  yield ruido(b, t, d, 1, porc(f, 2.4), 2, porc(env, a * 1.1), { at: .02, sal: .05 });
}
fx('calderero_ve', 1.5, -10, function* (b) {
  yield (modos(b, 0, .8, TANQUE), osc(b, 0, .4, [0, 130, .06, 64, .4, 46], 1, { at: .002, tau: .1 }));
  yield* pito(b, .1, 1.05, [0, 260, .16, 466, .75, 478, 1.05, 300], [0, 0, .14, 1, .75, .9, 1.05, 0], .38);
  yield ruido(b, .02, 1.3, 2, [0, 3400, 1.2, 4800], .8, [0, 0, .1, .45, .8, .3, 1.3, 0]);
  yield ruido(b, 0, 1.3, 1, [0, 96, 1.3, 70], 1.4, [0, 0, .2, 1, .9, .7, 1.3, 0], { am: .7, af: 11 });
  yield satura(b, 1.7);
  yield* sala(b, .3, .7, 3000);
});
fx('calderero_ataca', .95, -10, function* (b) {
  yield (osc(b, .05, .35, [0, 210, .03, 112, .12, 72, .35, 54], 1, { at: .001, tau: .075 }), modos(b, .05, .7, TANQUE));
  yield ruido(b, .05, .3, 0, [0, 4800, .05, 2200, .3, 600], .8, 1.2, { at: .0006, tau: .05 });
  yield satura(b, 2);
  yield modos(b, 0, .3, [1250, .01, 1, 2300, .008, .7]);
  yield ruido(b, .05, .8, 2, [0, 2400, .1, 4000, .8, 5200], .8, .85, { at: .004, tau: .16 });                      // válvula
  yield ruido(b, .06, .4, 1, [0, 1700, .4, 800], 1.6, .7, { at: .006, tau: .08 });
  yield* sala(b, .3, .55, 3000);
});
fx('calderero_dolor', .65, -13, function* (b, v) {
  const k = v ? 1.13 : 1;
  yield modos(b, 0, .7, [214 * k, .1, 1, 377 * k, .09, .9, 640 * k, .08, .8, 1015 * k, .065, .65, 1720 * k, .045, .5, 2830 * k, .03, .35]);
  yield (ruido(b, 0, .012, 2, 2600, .7, .8, { at: .0003, tau: .002 }), osc(b, 0, .12, [0, 170, .04, 88], .7, { at: .001, tau: .03 }));
  yield ruido(b, .02, .5, 2, [0, 3000, .4, 5200], .8, .55, { at: .012, tau: .1 });
  yield* voz(b, .02, .4, [0, 96, .1, 110, .4, 70], [0, 0, .04, 1, .4, 0], .3, [[210, 3, 1], [520, 4, .6], [1100, 5, .3]], { asp: .5, jit: .1, sat: 2.2 });
  yield* sala(b, .26, .4, 3000);
}, { v: 2 });
fx('calderero_muere', 2.3, -9, function* (b) {
  yield* pito(b, 0, 1, [0, 520, .15, 640, .5, 410, 1, 130], [0, 0, .05, 1, .5, .8, 1, 0], .4);
  yield chirrido(b, .1, .75, [0, 34, .75, 11], .4, [430, .02, 1, 790, .016, .8, 1480, .01, .6], {});                         // remaches que saltan
  yield (osc(b, .82, .8, [0, 190, .03, 96, .15, 54, .7, 34], 1.5, { at: .001, tau: .18 }), modos(b, .82, .8, TANQUE));
  yield ruido(b, .82, .8, 0, [0, 6500, .06, 2300, .6, 380], .8, 1.4, { at: .0006, tau: .11 });
  yield satura(b, 2.6);
  yield ruido(b, .84, 1.4, 2, [0, 2300, 1.3, 5200], .8, .5, { at: .02, tau: .36 });
  yield metal(b, 1.12, 240, .08, .4, 7, 1.12);
  yield (metal(b, 1.36, 310, .07, .28, 7, 1.12), metal(b, 1.5, 290, .06, .18, 7, 1.12));
  yield* sala(b, .32, .9, 2600);
});
fx('calderero_idle', 1.45, -16, function* (b, v) {
  const T = v ? [0, .42, .84] : [0, .62];
  yield ruido(b, 0, 1.4, 1, 82, 1.4, [0, 0, .3, .9, 1, .8, 1.4, 0], { am: .8, af: 9 });
  for (const t of T) { yield (osc(b, t, .2, [0, 120, .05, 62], .7, { at: .003, tau: .045 }), modos(b, t, .25, TANQUE)); yield ruido(b, t + .02, .36, 1, [0, 1500, .3, 3200], 1, [0, 0, .04, .8, .34, 0]); }
  yield* sala(b, .2, .4, 2600);
}, { v: 2 });

// Viuda: susurro dado vuelta. Se arma al derecho, con su sala, y se invierte
function* susurro(b, t, n, a, k) {
  for (let i = 0; i < n; i++) {
    const d = en(.1, .19), f1 = enl(340, 820) * k, f2 = enl(1000, 2400) * k;
    yield* voz(b, t, d, 100, [0, 0, .012, 1, d * .5, .6, d, 0], a * en(.6, 1), [[[0, f1, d, f1 * en(.7, 1.4)], 7, 1], [[0, f2, d, f2 * en(.75, 1.3)], 9, 1], [3300 * k, 8, .6]], { ton: 0, sop: 1 });
    if (az() < .65) yield ruido(b, t + d * .7, .08, 1, enl(5200, 7800), 3, [0, 0, .015, a * 1.1, .08, 0]);
    t += d * en(.75, 1.1);
  }
}
fx('viuda_ve', 1.1, -11, function* (b) {
  yield* susurro(b, .01, 5, .5, 1);
  yield* voz(b, .01, .75, [0, 466, .4, 440, .75, 392], [0, 0, .01, 1, .3, .6, .75, 0], .24, [[620, 6, 1], [1250, 7, .5], [2800, 8, .4]], { sop: .8, vib: .012, vf: 6, jit: .02 });
  yield* sala(b, .6, .75, 4200);
  yield b.reverse();
});
fx('viuda_ataca', .72, -11, function* (b) {
  yield* voz(b, .005, .5, [0, 1050, .1, 880, .5, 420], [0, 0, .006, 1, .15, .65, .5, 0], .5, [[[0, 1000, .5, 620], 4, 1], [[0, 2000, .5, 1400], 5, .7], [3400, 6, .5]], { sop: .9, asp: .3, jit: .07, sat: 2 });
  yield* susurro(b, .01, 3, .45, 1.15);
  yield* sala(b, .55, .55, 4600);
  yield b.reverse();
});
fx('viuda_dolor', .42, -14, function* (b, v) {
  const k = v ? 1.16 : 1;
  yield* voz(b, .01, .28, [0, 720 * k, .27, 410 * k], [0, 0, .008, 1, .27, 0], .4, [[900 * k, 5, 1], [1700 * k, 6, .7], [3200, 7, .5]], { sop: 1.2, asp: .3, jit: .08, sat: 1.6 });
  yield ruido(b, .01, .16, 1, [0, 7000, .15, 4800], 2.4, .8, { at: .004, tau: .04 });
  yield* sala(b, .5, .34, 4600);
  yield b.reverse();
}, { v: 2 });
fx('viuda_muere', 1.9, -12, function* (b) {
  yield* susurro(b, 0, 7, .42, .95);
  yield* voz(b, .02, 1.4, [0, 640, .4, 520, 1.4, 175], [0, 0, .06, 1, .6, .7, 1.4, 0], .35, [[[0, 800, 1.3, 420], 5, 1], [[0, 1500, 1.3, 900], 6, .6], [3000, 7, .4]], { sop: .8, asp: .2, jit: .06, vib: [0, .01, 1.4, .06], vf: 5.5, sat: 1.4 });
  yield* sala(b, .6, 1, 4000);
  // empieza al derecho y termina dada vuelta: se la traga su propio eco
  yield (() => { const n = b.length, c = b.slice().reverse(); for (let i = 0; i < n; i++) { const u = min(1, max(0, (i / n - .3) / .42)); b[i] = b[i] * cos(u * 1.571) + c[i] * sin(u * 1.571); } })();
});
fx('viuda_idle', 1.25, -18, function* (b, v) {
  yield* susurro(b, .02, v ? 7 : 5, .5, v ? 1.12 : .95);
  yield* sala(b, .45, .55, 4200);
  yield b.reverse();
}, { v: 2 });

// El Familiar: rugido enorme, con garganta que late, y cadenas de ancla por encima
const FAUCES = [[[0, 170, .5, 260], 2.6, 1], [[0, 400, .5, 610], 3.2, .95], [[0, 860, .5, 1150], 4.5, .55], [2100, 5, .22]];
function* ruge(b, t, d, f, env, a, k) {
  yield* voz(b, t, d, f, env, a, FAUCES, { asp: .5, jit: .09, sop: .28, sat: 2.8, k });
  yield* voz(b, t, d, porc(f, 1.51), env, a * .5, FAUCES, { asp: .65, jit: .14, sop: .12, sat: 2.4, k: k * 1.12 });
  yield osc(b, t, d, porc(f, 1.01), porc(env, a * .7), { at: .01, sal: .05, jit: .04 });
}
const ANCLA = (b, t, d, n, a, o) => eslabones(b, t, d, n, 760, .085, a, o);
const GOLPE = (b, t, a) => { modos(b, t, a, [312, .13, 1, 548, .12, .9, 905, .1, .85, 1490, .075, .7, 2430, .05, .55, 3900, .03, .4]); ruido(b, t, .015, 2, 2400, .7, a, { at: .0003, tau: .002 }); };
fx('familiar_ve', 2.35, -6, function* (b) {
  yield* ruge(b, .02, 2, [0, 46, .22, 88, .8, 80, 1, 97, 1.4, 78, 2, 40], [0, 0, .1, .7, .3, 1, .72, .5, 1, 1, 1.4, .6, 2, 0], .5, 1);
  yield satura(b, 1.6);
  yield (GOLPE(b, 0, .8), ANCLA(b, .02, .22, 5, .7)); yield (GOLPE(b, .74, .75), ANCLA(b, .76, .3, 6, .65)); yield (GOLPE(b, 1.5, .7), ANCLA(b, 1.52, .55, 8, .6));
  yield osc(b, 0, .4, [0, 140, .06, 70, .4, 46], .9, { at: .002, tau: .1 });
  yield* sala(b, .36, 1.1, 2600, .014);
});
fx('familiar_ataca', 1.25, -7, function* (b) {
  yield* ruge(b, 0, .62, [0, 74, .15, 128, .45, 108, .62, 66], [0, 0, .03, 1, .2, .7, .42, 1, .62, 0], .5, 1.1);
  yield (osc(b, .46, .4, [0, 190, .03, 94, .15, 58, .4, 42], 1.1, { at: .001, tau: .1 }), ruido(b, .46, .3, 0, [0, 4600, .05, 1800, .3, 520], .8, 1.1, { at: .0006, tau: .05 }));
  yield satura(b, 1.9);
  yield (GOLPE(b, .46, 1), ANCLA(b, .47, .14, 6, 1));                                    // latigazo de cadena
  yield ANCLA(b, .64, .45, 7, .6, { ses: 1.4 });
  yield* sala(b, .34, .8, 2800, .012);
});
fx('familiar_dolor', .85, -11, function* (b, v) {
  const k = v ? 1.14 : 1;
  yield* ruge(b, 0, .48, [0, 100 * k, .06, 156 * k, .25, 108 * k, .48, 64 * k], [0, 0, .01, 1, .14, .7, .3, .35, .48, 0], .5, 1.15 * k);
  yield satura(b, 1.6);
  yield (GOLPE(b, .01, .6), ANCLA(b, .03, .4, 7, .7));
  yield* sala(b, .3, .6, 2800);
}, { v: 2 });
fx('familiar_muere', 3.3, -7, function* (b) {
  yield* ruge(b, 0, 1.15, [0, 90, .12, 146, .6, 112, 1.15, 60], [0, 0, .02, 1, .4, .65, .7, .95, 1.15, 0], .5, 1.1);
  yield* ruge(b, 1.05, 1.35, [0, 72, .3, 78, 1.35, 27], [0, 0, .12, .9, .7, .6, 1.35, 0], .4, .85);
  yield (osc(b, 1.86, .9, [0, 170, .04, 78, .3, 48, .9, 34], 1.2, { at: .002, tau: .2 }), ruido(b, 1.86, .7, 0, [0, 3800, .08, 1500, .6, 380], .8, 1.2, { at: .001, tau: .1 }));       // cae
  yield satura(b, 1.9);
  yield (GOLPE(b, .1, .6), ANCLA(b, .15, .7, 7, .6)); yield ANCLA(b, 1, .75, 8, .6);
  yield (GOLPE(b, 1.87, 1), ANCLA(b, 1.88, .4, 9, 1)); yield ANCLA(b, 2.3, .7, 9, .6, { ses: 1.5 });
  yield* sala(b, .36, 1.2, 2500, .015);
});
fx('familiar_idle', 2, -14, function* (b) {
  yield ruido(b, 0, .85, 1, [0, 240, .8, 480], 1.8, [0, 0, .45, .8, .85, 0], { am: .5, af: 21 });                    // respira
  yield* voz(b, .85, 1.05, [0, 54, .3, 48, 1.05, 34], [0, 0, .12, 1, .6, .7, 1.05, 0], .55, FAUCES, { asp: .7, jit: .15, sop: .6, sat: 2.4, k: .85 });
  yield (GOLPE(b, .3, .35), ANCLA(b, .34, .5, 4, .5)); yield ANCLA(b, 1.1, .7, 5, .45);
  yield* sala(b, .3, .8, 2400);
});

// ---------------------------------------------- Continuos (l: segundos de costura)
fx('fuego', 2.8, -25, function* (b) {
  yield ruido(b, 0, 9, 0, 300, .8, .4, { am: .35, af: 3.3, at: 0, sal: 0 });
  yield ruido(b, 0, 9, 1, 820, .8, .36, { am: .5, af: 5.1, at: 0, sal: 0 });
  yield ruido(b, 0, 9, 2, 5200, .8, .05, { at: 0, sal: 0 });
  const s = costura(b, 2.8 * SR | 0);
  yield enrolla(s, 0, 2.85, e => granos(e, 0, 2.8, 130, 1500, 7500, .0014, 2.4));       // chispas
  yield enrolla(s, 0, 2.9, e => granos(e, 0, 2.8, 18, 420, 1300, .007, 2.2));            // leña que revienta
  return s;
}, { l: .5, r: .03 });
fx('vapor', 2.2, -25, function* (b) {
  yield ruido(b, 0, 9, 1, 4300, .8, .6, { am: .22, af: 7.3, at: 0, sal: 0 });
  yield ruido(b, 0, 9, 2, 6500, .8, .35, { at: 0, sal: 0 });
  yield ruido(b, 0, 9, 1, 1300, 1, .25, { am: .5, af: 11, at: 0, sal: 0 });
  yield ruido(b, 0, 9, 1, 2650, 12, .16, { am: .3, af: 5, at: 0, sal: 0 });
  return costura(b, 2.2 * SR | 0);
}, { l: .4, r: .02 });
fx('melaza', 3.2, -25, function* (b) {
  yield ruido(b, 0, 9, 0, 260, .8, .2, { am: .4, af: 2.6, at: 0, sal: 0 });
  yield ruido(b, 0, 9, 1, 620, 1.4, .07, { am: .7, af: 6.2, at: 0, sal: 0 });
  const s = costura(b, 3.2 * SR | 0);
  for (let i = 0; i < 32; i++) { const g = en(.25, 1), f = enl(105, 480), dos = az() < .35; yield enrolla(s, i * .1 + en(0, .1), .25, e => { burbuja(e, 0, f, en(.05, .16), g, en(.5, 1.5)); if (dos) burbuja(e, en(.03, .07), f * 1.6, .05, g * .5, 1.4); }); }
  return s;
}, { l: .5, r: .04 });
fx('viento', 4.2, -27, function* (b) {
  // dos vientos que se cruzan, con rachas que cierran el lazo
  const c = (f, h, u) => { const p = []; for (let i = 0; i <= 24; i++) { const t = i / 24 * 5.4; p.push(t, f * (1 + h * sin(PI2 * t / 4.2 + u) + h * .5 * sin(PI2 * 2 * t / 4.2 + u * 2.3))); } return p; };
  yield ruido(b, 0, 9, 1, c(430, .42, 0), 3.4, c(.6, .45, .4), { at: 0, sal: 0 });
  yield ruido(b, 0, 9, 1, c(760, .35, 2.1), 6, c(.24, .6, 2.4), { at: 0, sal: 0 });
  yield ruido(b, 0, 9, 0, 190, .8, c(.3, .3, 1), { at: 0, sal: 0 });
  yield ruido(b, 0, 9, 1, c(2300, .2, 1), 1, c(.08, .6, .4), { at: 0, sal: 0 });
  return costura(b, 4.2 * SR | 0);
}, { l: 1.2, r: .02 });
fx('maquina', 2.4, -22, function* (b) {
  // trapiche: cuatro vueltas de biela por lazo, engranaje y escape de vapor
  yield ruido(b, 0, 9, 1, 260, .8, .13, { at: 0, sal: 0 });
  const s = costura(b, 2.4 * SR | 0);
  yield osc(s, 0, 9, 50, .1, { w: 3, at: 0, sal: 0 }); yield osc(s, 0, 9, 150, .1, { w: 3, at: 0, sal: 0 }); yield osc(s, 0, 9, 302.5, .035, { w: 3, at: 0, sal: 0 });
  for (let i = 0; i < 4; i++) {
    const t = i * .6, g = i % 2 ? .8 : 1;
    yield enrolla(s, t, .5, e => { osc(e, 0, .25, [0, 170, .04, 88, .2, 62], .9 * g, { at: .003, tau: .05 }); metal(e, 0, 230, .05, .45 * g, 7, 1.15); });       // biela
    yield enrolla(s, t + .06, .28, e => ruido(e, 0, .26, 1, [0, 1500, .2, 3000], .9, [0, 0, .03, .5 * g, .24, 0]));                                   // escape
    yield enrolla(s, t + .3, .3, e => { modos(e, 0, .6 * g, [640, .03, 1, 1130, .025, .8, 1890, .016, .6]); osc(e, 0, .1, [0, 190, .04, 110], .35 * g, { tau: .025 }); });   // contragolpe
    yield enrolla(s, t, .7, e => { for (let k = 0; k < 8; k++) modos(e, k * .075, .2 * en(.7, 1), [1450, .008, 1, 2380, .006, .8, 3900, .004, .5]); });            // dientes
  }
  return s;
}, { l: .3, r: .01 });
fx('grillos', 4, -30, function* (b) {
  // tres grillos con distinto apuro; cada canto son tres o cuatro golpes de ala
  for (const [f, cada, n, a, u] of [[4180, .5, 3, .8, 0], [4720, .8, 4, .45, .21], [3860, 1, 3, .3, .37]])
    for (let t = u; t < u + 3.99; t += cada) yield enrolla(b, t, .12, e => { for (let k = 0; k < n; k++) { osc(e, k * .024, .017, [0, f * 1.01, .017, f * .985], a, { at: .004, sal: .006 }); osc(e, k * .024, .017, f * 1.93, a * .12, { at: .004, sal: .006 }); } });
}, { lz: 1, r: .02 });
fx('cinta', 2, -25, function* (b) {
  yield ruido(b, 0, 9, 1, 420, .8, .16, { am: .4, af: 8, at: 0, sal: 0 });
  yield ruido(b, 0, 9, 1, 1700, 1, .09, { am: .6, af: 16, at: 0, sal: 0 });
  const s = costura(b, 2 * SR);
  yield osc(s, 0, 9, 98, .1, { w: 3, at: 0, sal: 0 }); yield osc(s, 0, 9, 196.5, .06, { w: 3, at: 0, sal: 0 });
  for (let i = 0; i < 16; i++) yield enrolla(s, i * .125, .16, e => { const g = en(.6, 1) * (i % 4 ? .7 : 1); modos(e, 0, .5 * g, [540, .02, 1, 980, .016, .8, 1760, .011, .7, 2900, .007, .5]); osc(e, 0, .05, [0, 210, .03, 130], .25 * g, { tau: .014 }); });   // rodillos
  yield enrolla(s, .7, .6, e => chirrido(e, 0, .5, [0, 30, .5, 44], .16, [1500, .008, 1, 2600, .006, .7]));
  return s;
}, { l: .4, r: .02 });
fx('cadena', 3, -25, function* (b) {
  // cadena colgada que se mece: dos vaivenes por lazo
  for (const t of [0, 1.5]) {
    yield enrolla(b, t + .1, 1.1, e => eslabones(e, 0, .7, 8, 1650, .05, .6, { env: [0, .2, .5, 1, 1, .2] }));
    yield enrolla(b, t + .9, .9, e => eslabones(e, 0, .5, 5, 1500, .05, .4, { env: [0, .3, .5, 1, 1, .2] }));
    yield enrolla(b, t + .3, .7, e => chirrido(e, 0, .5, [0, 18, .5, 28], .16, [720, .014, 1, 1280, .01, .8, 2300, .007, .5], { env: [0, .2, .25, 1, .5, .1] }));
  }
}, { lz: 1, r: .03 });

// ============================================================ 3. Instrumentos de la música
// ins(nombre, duración, nivel, generador, extras). b: nota base (MIDI), bu: [desde, hasta] tramo que se repite
const INS = {};
const ins = (nom, dur, niv, gen, o) => { INS[nom] = Object.assign({ dur, niv, gen, v: 1, b: 60 }, o); };
const midi = f => 69 + 12 * Math.log2(f / 440);
// Deja listo un tramo que se repite: funde el final del tramo con lo que venía antes de su principio
function bucle(b, a, z, x, junto) {
  const A = a * SR | 0, Z = z * SR | 0, X = x * SR | 0;
  for (let i = 0; i < X; i++) { const u = (i + 1) / X, p = Z - X + i, q = A - X + i; b[p] = junto ? b[p] * (1 - u) + b[q] * u : b[p] * cos(u * Math.PI / 2) + b[q] * sin(u * Math.PI / 2); }
}

// ---------------------------------------------- Percusión
ins('bombo', .75, -10, function* (b) {
  yield osc(b, 0, .6, [0, 146, .018, 102, .07, 76, .6, 63], .85, { at: .0012, tau: .13 });               // parche de oveja, grande y flojo
  yield osc(b, 0, .35, [0, 244, .03, 176, .3, 152], .62, { at: .001, tau: .055 });
  yield ruido(b, 0, .1, 0, [0, 2800, .05, 900], .8, 1.15, { at: .0006, tau: .017 });                   // maza de cuero
  yield satura(b, 2);
  yield modos(b, 0, .5, [232, .045, 1, 410, .036, .95, 668, .025, .85, 1090, .015, .6]);                  // tronco de ceibo
  yield ruido(b, 0, .04, 1, 1700, .9, .6, { at: .0004, tau: .006 });
  yield* sala(b, .2, .35, 1800);
});
ins('bombito', .24, -11, function* (b) {
  yield osc(b, 0, .2, [0, 210, .015, 118, .06, 82, .2, 64], .95, { at: .0008, tau: .042 });
  yield ruido(b, 0, .06, 0, [0, 2600, .05, 800], .8, .9, { at: .0005, tau: .014 });
  yield satura(b, 2.2);
  yield ruido(b, 0, .05, 1, [0, 3400, .04, 1600], .8, .9, { at: .0004, tau: .006 });
  yield modos(b, 0, .4, [330, .02, 1, 610, .014, .8, 1200, .008, .6]);
});
ins('repique', .56, -11, function* (b) {                         // seis golpes parejos: el doble bombo del jefe, a su tempo justo
  for (let i = 0; i < 6; i++) { const t = i * .0625, g = i % 3 ? .6 : 1; yield osc(b, t, .13, [0, 210, .012, 118, .05, 82, .13, 70], .95 * g, { at: .0008, tau: .026 }); ruido(b, t, .05, 1, [0, 3200, .03, 1400], .8, .9 * g, { at: .0004, tau: .006 }); }
  yield satura(b, 2.2);
});
ins('aro', .13, -17, function* (b) {
  yield modos(b, 0, .8, [905, .013, 1, 1630, .01, .9, 2470, .008, .75, 3920, .005, .5]);
  yield ruido(b, 0, .012, 2, 2600, .8, .5, { at: .0003, tau: .002 });
  yield* sala(b, .16, .12, 3000);
});
ins('caja', .34, -13, function* (b) {
  // caja chayera: parche tenso y chirlera de crin que zumba
  yield osc(b, 0, .3, [0, 262, .02, 214, .3, 196], .8, { at: .0008, tau: .07 });
  yield osc(b, 0, .2, [0, 415, .02, 352], .35, { at: .0008, tau: .04 });
  yield ruido(b, 0, .3, 1, 3000, .7, .7, { at: .0008, tau: .065, am: .5, af: 196 });
  yield ruido(b, 0, .02, 2, 2500, .8, .6, { at: .0003, tau: .003 });
  yield satura(b, 1.5);
  yield* sala(b, .18, .28, 3000);
});
ins('redoble', .3, -11, function* (b) {
  yield osc(b, 0, .16, [0, 300, .02, 196, .15, 168], .9, { at: .0006, tau: .04 });
  yield ruido(b, 0, .28, 1, [0, 3400, .2, 2100], .6, 1, { at: .0005, tau: .055 });
  yield ruido(b, 0, .02, 2, 2500, .8, 1, { at: .0003, tau: .003 });
  yield satura(b, 2.4);
  yield* sala(b, .25, .28, 3400);
});
ins('palmas', .24, -15, function* (b) {
  for (const [t, g] of [[0, .6], [.009, .7], [.019, .8], [.027, 1]]) yield ruido(b, t, .12, 1, 1350, 1.1, g, { at: .0004, tau: t > .02 ? .03 : .005 });
  yield* sala(b, .3, .22, 3200);
});
ins('hierro', .7, -14, function* (b) {
  yield ruido(b, 0, .012, 2, 2600, .7, .8, { at: .0002, tau: .002 });
  yield modos(b, 0, .6, [523, .13, 1, 1109, .12, .9, 1760, .09, .8, 2637, .07, .65, 3951, .045, .5, 5920, .025, .4]);
  yield satura(b, 1.6);
  yield* sala(b, .22, .4, 3600);
});
ins('chapa', 1.35, -16, function* (b) {
  const m = []; for (let i = 0; i < 26; i++) m.push(enl(700, 9000), en(.1, .3), en(.3, 1)); yield modos(b, 0, .22, m.slice(0, 39)); yield modos(b, 0, .22, m.slice(39));
  yield ruido(b, 0, 1.3, 2, [0, 2600, .4, 4600], .8, .55, { at: .0008, tau: .2 });
  yield ruido(b, 0, .3, 1, 1800, .8, .5, { at: .0004, tau: .03 });
});
ins('cadenas', .5, -18, function* (b) { yield eslabones(b, 0, .28, 16, 2200, .022, .6, { ses: 1.3 }); yield* sala(b, .2, .3, 4000); });
ins('unas', .13, -20, function* (b) { yield granos(b, 0, .05, 34, 2400, 7000, .0022, .8, { ses: 1.4 }); yield ruido(b, 0, .06, 1, 4600, 1, .25, { at: .003, tau: .014 }); });   // chajchas: pezuñas de cabra
ins('vaporazo', .36, -16, function* (b) { yield ruido(b, 0, .34, 2, [0, 2300, .3, 4800], .8, 1, { at: .003, tau: .07 }); yield ruido(b, 0, .1, 1, 1100, 1, .5, { at: .001, tau: .02 }); });
ins('burbujon', .42, -14, function* (b) {
  yield (burbuja(b, 0, 122, .2, .8, 1.2), burbuja(b, .07, 188, .14, .75, 1.3)); yield (burbuja(b, .13, 300, .09, .6, 1.4), burbuja(b, .19, 440, .06, .35, 1.2), ruido(b, 0, .2, 0, 700, .8, .4, { at: .004, tau: .05 }));
  yield satura(b, 1.8); yield* sala(b, .2, .3, 1800);
});
// ---------------------------------------------- Cuerdas
ins('bajo', 1.6, -11, function* (b) {
  // sucio a propósito: los armónicos de 200 a 1000 Hz son los que se oyen en un teléfono
  yield cuerda(b, 0, 55, 1.6, .9, { br: .74, rt: 3.6, du: 3600, pos: .13 });
  yield osc(b, 0, 1.6, 55, .32, { at: .003, tau: .7 }); yield osc(b, 0, 1.6, 55, .3, { w: 1, at: .002, tau: .55 });
  yield satura(b, 4.2, .15);
  yield (filtro(b, 'hp', 42, .7), filtro(b, 'pk', 130, .9, -3)); yield (filtro(b, 'pk', 750, .8, 6), filtro(b, 'lp', 2700, .8));
}, { b: 33 });
// Equipo de guitarra: apretar, romper y pasar por un parlante de caja
function equipo(b, g) { filtro(b, 'hp', 115, .7); filtro(b, 'pk', 900, .8, 5); satura(b, g, .12); filtro(b, 'hp', 85, .7); filtro(b, 'pk', 400, 1, -4); filtro(b, 'pk', 2700, .8, 7); filtro(b, 'lp', 5600, .8); filtro(b, 'lp', 7000, .7); }
function* quinta(b, f, d, o, g) {                              // tónica, quinta y octava, dos tomas apenas desafinadas
  for (const z of [1, 1.0022]) {
    const c = new Float32Array(b.length);
    for (const k of [1, 1.4983, 2]) cuerda(c, 0, f * k * z, d, k > 1 ? .42 : .55, o);
    yield equipo(c, g); for (let i = 0; i < b.length; i++) b[i] += c[i] * .6; yield;
  }
}
ins('guitarra', 2.3, -12, function* (b) { yield* quinta(b, 82.41, 2.3, { br: .78, rt: 6, du: 5200, pos: .13 }, 11); }, { b: 40 });
ins('tapada', .34, -11, function* (b) {
  yield* quinta(b, 82.41, .34, { br: .3, rt: .5, du: 3800, pos: .1 }, 8);
  yield osc(b, 0, .2, [0, 128, .05, 96], .35, { at: .001, tau: .04 });
  yield (() => { for (let i = 0; i < b.length; i++) b[i] *= exp(-max(0, i / SR - .07) / .06); })();
}, { b: 40 });
ins('filosa', 1.5, -14, function* (b) {                          // una sola nota rota, para frases agudas
  for (const z of [1, 1.003]) { const c = new Float32Array(b.length); cuerda(c, 0, 220 * z, 1.5, .8, { br: .85, rt: 5, du: 6000, pos: .15 }); yield equipo(c, 13); for (let i = 0; i < b.length; i++) b[i] += c[i] * .6; yield; }
}, { b: 57 });
const madera = b => { filtro(b, 'pk', 112, 1.6, 5); filtro(b, 'pk', 225, 1.4, 4); filtro(b, 'pk', 430, 1.2, 2); };
ins('punteo', 1.6, -14, function* (b) {
  yield cuerda(b, 0, 220, 1.6, .9, { br: .72, rt: 2.4, du: 4600, pos: .2 });
  yield ruido(b, 0, .02, 1, 2600, 1, .16, { at: .001, tau: .004 });
  yield madera(b);
}, { b: 57, gr: 'bordona' });
ins('bordona', 1.8, -13, function* (b) {                          // la misma guitarra en las cuerdas entorchadas
  yield cuerda(b, 0, 110, 1.8, .9, { br: .74, rt: 2.8, du: 3600, pos: .16 });
  yield ruido(b, 0, .02, 1, 1900, 1, .16, { at: .001, tau: .005 });
  yield madera(b);
}, { b: 45 });
ins('charango', .95, -14, function* (b) {
  yield cuerda(b, 0, 440, .95, .7, { br: .86, rt: 1.3, du: 7500, pos: .18 }); yield cuerda(b, .004, 441.3, .94, .6, { br: .86, rt: 1.3, du: 7500, pos: .2 }); yield cuerda(b, .007, 880, .9, .22, { br: .86, rt: .9, du: 8000 });
  yield (filtro(b, 'hp', 260, .7), filtro(b, 'pk', 950, 1.2, 4));
}, { b: 69 });
const rasgueo = (f, v) => function* (b) {
  let i = 0; for (const x of f) yield cuerda(b, .011 * i++, x, 1.4, .5, { br: .6, rt: 1.7, du: 3800, pos: .2 });
  yield ruido(b, 0, .07, 1, 2600, .9, [0, .16, .05, .1, .07, 0]); yield madera(b);
};
ins('rasgMay', 1.45, -13, rasgueo([110, 164.81, 220, 277.18, 329.63]), { b: 45 });
ins('rasgMen', 1.45, -13, rasgueo([110, 164.81, 220, 261.63, 329.63]), { b: 45 });
ins('chasquido', .16, -16, function* (b) {                       // rasguido apagado con la palma
  let i = 0; for (const x of [110, 164.8, 220, 277, 329.6]) yield cuerda(b, .004 * i++, x, .14, .5, { br: .5, rt: .09, du: 5000 });
  yield ruido(b, 0, .09, 1, 2900, .8, .6, { at: .0008, tau: .014 });
});
ins('pianola', 1.5, -14, function* (b) {
  // piano vertical con dos cuerdas por nota, una de ellas floja
  for (const z of [1, 1.0055]) for (let k = 0; k < 3; k++) { const m = []; for (let n = 1 + k; n < 12; n += 3) m.push(441 * z * n * sqrt(1 + .0006 * n * n), .5 / (1 + n * .2), 1 / pow(n, .95) * (n % 7 ? 1 : .3)); yield modos(b, 0, .42, m); }
  yield (ruido(b, 0, .05, 0, 1300, .8, .3, { at: .001, tau: .008 }), modos(b, 0, .14, [430, .016, 1, 1850, .007, .6]));
}, { b: midi(441) });
// ---------------------------------------------- Vientos y voces (tramo repetido). 441 Hz = 50 muestras justas por ciclo; vibrato de 4000 muestras
const VB = SR / 4000, TR = [.32 * SR, .32 * SR + 8000].map(x => (x / 32 | 0) * 32 / SR);
function* viento_(b, arm, f0, sop, vib) {
  let k = 1; for (const a of arm) { yield osc(b, 0, 9, [0, 441 * k * f0, .06, 441 * k], [0, 0, .045, a * 1.1, .14, a * .85, .3, a], { at: .004, sal: 0, vib: [0, 0, .28, vib], vf: VB }); k++; }
  const r = new Float32Array(b.length);
  yield ruido(r, 0, 9, 1, 460, 5, [0, 0, .02, sop * 2.4, .1, sop, 9, sop], { sal: 0 }); yield ruido(r, 0, 9, 1, 2100, .8, [0, 0, .015, sop * 2, .08, sop * .7, 9, sop * .7], { sal: 0 });
  yield (bucle(r, TR[0], TR[1], .16), (() => { for (let i = 0; i < b.length; i++) b[i] += r[i]; })());
}
ins('quena', TR[1] + .02, -15, function* (b) { yield* viento_(b, [.8, .28, .17, .07, .04], .94, .14, .0055); }, { b: midi(441), bu: TR });
ins('quenaRota', TR[1] + .02, -14, function* (b) {
  yield* viento_(b, [.8, .3, .2, .06, .04], .93, .07, .009);
  yield (satura(b, 6, .25), filtro(b, 'hp', 200, .7), filtro(b, 'pk', 1300, .9, 4), filtro(b, 'lp', 3600, .8));
}, { b: midi(441), bu: TR });
ins('violin', TR[1] + .02, -15, function* (b) {
  yield osc(b, 0, 9, [0, 434, .05, 441], [0, 0, .06, .8, .12, .7, .3, .75], { w: 1, at: .01, sal: 0, vib: [0, 0, .28, .0065], vf: VB });
  yield (filtro(b, 'pk', 480, 1.4, 5), filtro(b, 'pk', 1150, 1.3, 3), filtro(b, 'pk', 2900, 1, 5), filtro(b, 'lp', 5600, .7));
  const r = new Float32Array(b.length); yield ruido(r, 0, 9, 1, 3300, 1, [0, .12, .05, .05, 9, .035], { sal: 0 });
  yield (bucle(r, TR[0], TR[1], .16), (() => { for (let i = 0; i < b.length; i++) b[i] += r[i]; })());
}, { b: midi(441), bu: TR });
ins('coro', 2, -15, function* (b) {
  // cinco gargantas graves, cada una con su deriva
  const O = [[430, 5, 1], [800, 6, .55], [2450, 8, .16], [3100, 9, .08]];
  for (const [z, k, g] of [[1, 1, .3], [1.0045, .94, .26], [.9958, 1.07, .26], [1.0018, .88, .22], [.5, .9, .2]]) yield* voz(b, 0, 9, [0, 107 * z, .18, 110 * z], [0, 0, .22, 1], g, O, { k, jit: .006, vib: .004, vf: en(4.2, 5.8), sop: .22 });
  yield (filtro(b, 'hp', 60, .7), bucle(b, .75, 1.98, .5));
}, { b: 45, bu: [.75, 1.98] });
ins('erke', 1.5, -13, function* (b) {
  // caña de cuatro metros con bocina de cuero: solo armónicos naturales, labio que raspa
  yield* voz(b, 0, 9, [0, 100, .05, 107, .13, 110.25], [0, 0, .05, .8, .12, 1, .3, .85], .5, [[[0, 260, .12, 460], 2.4, 1], [[0, 600, .12, 980], 3, .75], [1850, 4, .35], [2900, 5, .15]], { jit: .012, asp: .16, sop: .12, sat: 2 });
  yield bucle(b, .6, 1.48, .3);
}, { b: midi(110.25), bu: [.6, 1.48] });


// ============================================================ 4. Fábrica: cálculo por tandas
const BANCO = {}, TIEMPO = {}, PASO = {};         // nombre -> sonidos terminados; ms de cálculo; ms del paso más largo
const cola = [];                                  // [tabla, nombre, variante]
let actual = null, hecho = 0, total = 0, listo = false, costo = .2;
const hayAB = (() => { try { return typeof AudioBuffer === 'function' && !!new AudioBuffer({ length: 1, numberOfChannels: 1, sampleRate: SR }); } catch (e) { return false; } })();
// En el navegador cada sonido pasa enseguida a AudioBuffer y se suelta la copia de trabajo.
// Sin constructor ni contexto (Node, navegadores viejos) queda como Float32Array hasta init()
function guarda(x) {
  if (x.getChannelData || !hayAB && !cx) return x;
  const b = hayAB ? new AudioBuffer({ length: x.length, numberOfChannels: 1, sampleRate: SR }) : cx.createBuffer(1, x.length, SR);
  if (b.copyToChannel) b.copyToChannel(x, 0); else b.getChannelData(0).set(x);
  return b;
}
const muestras = s => s.getChannelData ? s.getChannelData(0) : s;
function* fabrica(T, nom, v) {
  const d = T[nom]; sem = semilla(nom + v);
  let b = new Float32Array((d.dur + (d.l || 0)) * SR | 0);
  const r = yield* d.gen(b, v, d); if (r) b = r;
  yield;
  b = cierra(b, d.niv, d.bu ? 2 : d.l || d.lz ? 1 : 0);
  (BANCO[nom] = BANCO[nom] || [])[v] = guarda(b);
}
function encola(T, noms) { for (const nom of noms) for (let v = 0; v < T[nom].v; v++) { cola.push([T, nom, v]); total += T[nom].dur; } }
// Si el juego pide algo que todavía no está, pasa al frente de la fila
function apura(nom) { const p = [], r = []; for (const c of cola) (c[1] === nom ? p : r).push(c); if (p.length) { cola.length = 0; cola.push(...p, ...r); } }
function prepare(ms) {
  if (listo) return 1;
  const t0 = ahora(), lim = ms === undefined ? 8 : ms; let t = t0;
  do {
    if (!actual) {
      const c = cola.shift(); if (!c) { listo = true; TM = TS = null; return 1; }
      actual = { it: fabrica(...c), nom: c[1], d: c[0][c[1]].dur };
    }
    let fin; try { fin = actual.it.next().done; } catch (e) { fin = true; if (typeof console !== 'undefined') console.warn('Snd: falló ' + actual.nom, e); }
    const u = ahora(), p = u - t; t = u; TIEMPO[actual.nom] = (TIEMPO[actual.nom] || 0) + p; PASO[actual.nom] = max(PASO[actual.nom] || 0, p);
    costo = max(p, costo * .96);                 // el paso más caro reciente decide si entra otro
    if (fin) { hecho += actual.d; actual = null; }
  } while (t - t0 + costo * .7 < lim);
  return cola.length || actual ? min(.999, hecho / total) : prepare(ms);
}

// ============================================================ 5. Motor de música
// Un tema es una lista de secciones; cada sección tiene un patrón por canal. Doce pasos por compás: sirve para 6/8 y 3/4.
// Percusión: X fuerte, x medio, o suave, `,` apenas, R y r segundo sonido del canal, . silencio.
// Notas: `mi2:4!` = e2:4! (nota, octava, pasos, acento). La duración queda puesta para las que siguen. Marcas:
//   ! acento   , suave   ' corta   _ segundo sonido del canal   >x se desliza hasta x   . silencio   | adorno visual
// Canal: [sonido o [sonido, segundo], volumen, lado -1/0/1, marcas, transporte]. Marcas de canal:
//   i capa de intensidad   d manda a la distorsión   e manda al eco   p nunca se saltea   s deja sonar la cola
// Los continuos del juego (viento, grillos...) sirven de ambiente: se ligan de una sección a otra sin cortarse.
// Sección: c compases o n pasos, v volumen (o [desde, hasta]), `de` hereda de otra.
const PISTAS = {};
const SEMI = { c: 0, d: 2, e: 4, f: 5, g: 7, a: 9, b: 11 }, FUERZA = { X: 1, x: .7, o: .42, ',': .24, R: 1, r: .6 };
const nota = s => { let n = SEMI[s[0]], i = 1; if (s[i] === '#') { n++; i++; } else if (s[i] === 'b') { n--; i++; } return n + 12 * (+s[i] + 1); };
function leer(s, largo, c, ev) {
  const e0 = ev.length; let p = 0;
  if (/^[XxoRr,.|\s]+$/.test(s)) {
    s = s.replace(/[|\s]/g, '');
    for (; p < largo; p++) { const q = s[p % s.length], v = FUERZA[q]; if (v) ev.push({ p, c, m: null, d: 1, v, g: null, k: 0, z: q === 'R' || q === 'r' ? 1 : 0 }); }
  } else {
    const T = s.split(/[\s|]+/).filter(Boolean); let d = 2, i = 0;
    while (p < largo && T.length) {
      const m = /^([a-g][#b]?\d|\.)(?::(\d+))?(?:>([a-g][#b]?\d))?([!,'_]*)$/.exec(T[i++ % T.length]); if (!m) throw Error('nota: ' + T[(i - 1) % T.length]);
      if (m[2]) d = +m[2];
      if (m[1] !== '.') { const f = m[4]; ev.push({ p, c, m: nota(m[1]), d: min(d, largo - p), v: f.includes('!') ? 1 : f.includes(',') ? .52 : .78, g: m[3] ? nota(m[3]) : null, k: f.includes("'") ? 1 : 0, z: f.includes('_') ? 1 : 0 }); }
      p += d;
    }
  }
  for (let i = e0; i < ev.length; i++) ev[i].h = (i + 1 < ev.length ? ev[i + 1].p : largo) - ev[i].p;      // lugar libre hasta la próxima
}
const hechas = {};
function compila(nom) {
  if (hechas[nom]) return hechas[nom];
  const P = PISTAS[nom], cs = Object.keys(P.can), sec = {};
  for (const k in P.sec) {
    const D = P.sec[k], S = D.de ? Object.assign({}, P.sec[D.de], D) : D, n = S.n || S.c * 12, ev = [];
    cs.forEach((c, i) => { if (S[c]) leer(S[c], n, i, ev); });
    ev.sort((a, b) => a.p - b.p || a.c - b.c); if (S.v) for (const e of ev) e.v *= S.v.length ? S.v[0] + (S.v[1] - S.v[0]) * e.p / n : S.v;
    sec[k] = { n, ev, k };
  }
  const can = cs.map(k => { const [s, v, l, f, t] = P.can[k]; return { k, s: Array.isArray(s) ? s : [s, s], v, l: l || 0, t: t || 0, a: !!FX[s], i: /i/.test(f), d: /d/.test(f), e: /e/.test(f), pr: /p/.test(f), s2: /s/.test(f) }; });
  const orden = P.orden.split(' ').map(k => sec[k]);
  return hechas[nom] = { nom, P, can, orden, dp: 60 / (P.ppm * P.div), vuelta: P.vuelta || 0 };
}

const VENTANA = .245, CADA = 25, TOPE = 40;           // segundos de adelanto (aguanta una traba de 200 ms), ms entre revisiones, nodos vivos
// Distorsión con algo de rectificado: agrega la octava de arriba sin gastar notas
const DIST = (() => { const c = new Float32Array(1025); for (let i = 0; i < 1025; i++) { const x = i / 512 - 1; c[i] = .8 * (Math.tanh(9 * x + .25) - Math.tanh(.25)) + .4 * Math.tanh(5 * abs(x)); } return c; })();
function Musica(cx, salida) {
  const R = { fijos: 0, vivos: [], maximo: 0, notas: 0, salteadas: 0, falta: {}, tarde: 0, margen: 9, atraso: 0 };       // medidores para las pruebas
  const viejas = []; let can = null, intT = 0, intS = 0, disP = -1;
  const fijo = n => { R.fijos++; return n; }, gan = v => { const g = fijo(cx.createGain()); g.gain.value = v; return g; };
  const sal = salida, lado = p => { const e = panear(cx, p); R.fijos += e.n; e.sal.connect(sal); return e.ent; };
  const izq = lado(-.45), der = lado(.45);
  const dis = fijo(cx.createWaveShaper()), cab = fijo(cx.createBiquadFilter()), dg = gan(0);           // distorsión en paralelo
  dis.curve = DIST; cab.type = 'bandpass'; cab.frequency.value = 1500; cab.Q.value = .55; dis.connect(cab); cab.connect(dg); dg.connect(der);      // vuelve por la derecha, como una segunda guitarra
  const eco = fijo(cx.createDelay(2)), ef = fijo(cx.createBiquadFilter()), er = gan(.34);              // eco que se oscurece
  ef.type = 'lowpass'; ef.frequency.value = 2300; ef.Q.value = .5; eco.connect(ef); ef.connect(er); er.connect(eco); er.connect(sal);

  const total = () => R.fijos + R.vivos.length;
  function purga(t) {
    for (let i = R.vivos.length - 1; i >= 0; i--) if (R.vivos[i].fin < t) { R.vivos[i].s.disconnect(); R.vivos.splice(i, 1); }
    for (let i = viejas.length - 1; i >= 0; i--) if (viejas[i].fin < t) { for (const k in viejas[i].ch) suelta(viejas[i].ch, k); viejas.splice(i, 1); }
    if (can) for (const k in can.ch) if (can.ch[k].fin < t - .8) suelta(can.ch, k);                // canal callado: devuelve su nodo
  }
  const suelta = (ch, k) => { ch[k].g.disconnect(); R.fijos--; delete ch[k]; };
  function tocar(nom, espera) {
    const t = cx.currentTime, habia = !!can;
    if (can) {                                                                                      // fundido de 0,6 s
      for (const k in can.ch) { const g = can.ch[k].g.gain; g.cancelScheduledValues(t); g.setTargetAtTime(0, t, .15); }
      for (const v of R.vivos) if (v.fin > t + .62) { v.fin = t + .62; try { v.s.stop(v.fin); } catch (e) { /* ya cortada */ } }
      can.fin = t + .64; viejas.push(can); can = null;
    }
    if (!nom || !PISTAS[nom]) return;
    const p = compila(nom); can = { p, i: 0, k: 0, t: t + (espera === undefined ? habia ? .4 : .1 : espera), ch: {} };
    eco.delayTime.setValueAtTime(min(1.9, (p.P.eco || 3) * p.dp), t + (habia ? .3 : 0)); disP = -1;
  }
  function suena(e, t) {
    const d = can.p.can[e.c]; let nom = d.s[e.z]; if (e.m !== null && INS[nom] && INS[nom].gr && e.m + d.t < 52) nom = INS[nom].gr;      // notas graves: su propia muestra
    const bs = BANCO[nom]; if (!bs) return;
    let v = e.v * d.v * (can.p.P.vol || 1); if (d.i) { if (intS < .05) return; v *= sqrt(intS); }
    let ch = can.ch[e.c]; if (total() + (ch ? 1 : 2) > TOPE - (d.pr ? 0 : 1)) { R.salteadas++; R.falta[d.k] = (R.falta[d.k] || 0) + 1; return; }      // tope de nodos: primero el bombo y el bajo
    if (!ch) {
      ch = can.ch[e.c] = { g: gan(0), ult: null, fin: 0 };
      ch.g.connect(d.l < 0 ? izq : d.l > 0 ? der : sal); if (d.d) ch.g.connect(dis); if (d.e) ch.g.connect(eco);
    }
    const I = INS[nom] || { b: 60 }, g = ch.g.gain, dp = can.p.dp, a = ch.ult;
    if (d.a) {                                                                                       // ambiente: una sola fuente que cambia de volumen
      const dur = e.d * dp, tau = min(.35, dur / 6), sig = a && a.fin > t; let n = a;
      if (sig) { g.cancelScheduledValues(max(cx.currentTime, min(t, a.baja) - .012)); g.setTargetAtTime(v, t, tau); }
      else {
        const s = cx.createBufferSource(); s.buffer = bs[0]; s.loop = true; s.connect(ch.g); s.start(t); g.setValueAtTime(0, t); g.setTargetAtTime(v, t, tau);
        n = { s, fin: 0 }; R.vivos.push(n); ch.ult = n; R.maximo = max(R.maximo, total());
      }
      n.baja = t + dur; g.setTargetAtTime(0, n.baja, .3); n.fin = ch.fin = n.baja + 1.4; n.s.stop(n.fin); return;
    }
    const s = cx.createBufferSource();
    const r = pow(2, ((e.m === null ? I.b : e.m) - I.b + d.t) / 12), lar = bs[0].duration / r; s.buffer = bs[0];
    s.playbackRate.setValueAtTime(r, t); if (e.g !== null) { s.playbackRate.setValueAtTime(r, t + e.d * dp * .35); s.playbackRate.exponentialRampToValueAtTime(r * pow(2, (e.g - e.m) / 12), t + e.d * dp * .9); }
    if (a && a.fin > t && !d.s2) { g.setTargetAtTime(0, max(cx.currentTime, t - .006), .0018); a.fin = t + .002; try { a.s.stop(a.fin); } catch (x) { /* ya cortada */ } }
    g.setValueAtTime(v, t); let fin;
    if (e.m === null) fin = t + lar;                                                                 // golpe: suena hasta que se apaga solo
    else {
      const dur = e.d * dp * (e.k ? .5 : .97), rel = min(d.rel || (I.bu ? .12 : .07), max(.02, e.h * dp - dur + .02));
      if (I.bu) { s.loop = true; s.loopStart = I.bu[0]; s.loopEnd = I.bu[1]; }
      fin = t + dur + rel; if (!I.bu) fin = min(fin, t + lar);
      g.setTargetAtTime(0, t + dur, rel / 3.5);
    }
    s.connect(ch.g); s.start(t); s.stop(fin + .01); const n = { s, fin: fin + .01 }; ch.ult = n; ch.fin = n.fin;
    R.vivos.push(n); R.notas++; R.maximo = max(R.maximo, total()); R.margen = min(R.margen, t - cx.currentTime);
  }
  function tick() {
    const t = cx.currentTime; purga(t); intS += (intT - intS) * (intT > intS ? .09 : .02);
    if (!can) return;
    const q = can.p.P.dis || [0, .4], w = q[0] + q[1] * intS; if (abs(w - disP) > .008) { disP = w; dg.gain.setTargetAtTime(w, t, .08); }
    for (let i = 0; i < 4000; i++) {
      const S = can.p.orden[can.i], e = S.ev[can.k], u = can.t + (e ? e.p : S.n) * can.p.dp;
      if (u > t + VENTANA) break;
      if (!e) { can.t = u; can.k = 0; if (++can.i >= can.p.orden.length) can.i = can.p.vuelta; continue; }
      can.k++;
      if (u < t - .03) {                                                                            // se trabó de más: sigue en tempo, sin amontonar notas viejas
        const q = (t - u) / can.p.dp; if (e.m !== null && (e.d - q) * can.p.dp > .5) suena(Object.assign({}, e, { d: e.d - q, h: e.h - q }), t + .004); else R.tarde++;      // una nota larga entra con lo que le queda
        continue;
      }
      R.atraso = max(R.atraso, t + .003 - u); suena(e, max(u + (Math.random() - .5) * .006, t + .003));                                     // mano humana: ±3 ms
    }
  }
  return { tocar, tick, R, total, intensidad(v) { intT = min(1, max(0, v || 0)); }, get nombre() { return can && can.p.nom; }, get lugar() { return can && can.p.orden[can.i].k; }, ya(v) { intS = intT = v; } };
}

// ============================================================ 6. Las nueve pistas
// En 6/8 el pulso cae cada 6 pasos; en 3/4, cada 4. Ese choque es el corazón del malambo y la chacarera.
const PAR = ['tapada', 'guitarra'], RAS = ['rasgMen', 'rasgMay'];

// ---------------------------------------------- Título: vidala en la, con la cuarta subida (re#) y la sexta mayor (fa#)
PISTAS.menu = {
  ppm: 58, div: 4, eco: 3, dis: [.03, .3], vuelta: 1, vol: 1.15,
  can: {
    viento: ['viento', 1.20, 0, ''], bombo: ['bombo', 1.13, 0, 'pes'], caja: ['caja', 1.1, 1, 'i'], hierro: ['hierro', 1, -1, 'ie'],
    bajo: ['bajo', .71, 0, 'pd'], quena: ['quena', 1.56, -1, 'e'], quenb: ['quena', .92, 1, 'e'], punteo: ['punteo', 1.24, 1, 'e'],
    coro: ['coro', .85, 0, ''], erke: ['erke', 1.03, -1, 'e'], guita: ['guitarra', .75, 1, 'd'],
  },
  sec: {
    I: { c: 2, viento: 'c4:24', bombo: 'X...........|........o.x.', erke: '.:12 a2:6, e3:6,' },
    A: { c: 4, viento: 'c4:48,', bombo: 'X.......o.x.', caja: 'x...o...o...', bajo: 'a1:12 | a1:12 | b1:12 | e2:6 a1:6',
      quena: 'e5:6 d#5:2 e5:4 | c5:8 .:4 | b4:4 c5 d#5 | b4:6 a4:6',
      punteo: 'a2:4 e3 c4 | a2:4 e3 a3:2 b3 | b2:4 f#3 b3 | e3:2 g3 b3 a2:6' },
    B: { c: 4, viento: 'c4:48,', bombo: 'X.......o.x.|X.......o.x.|X...o...o.x.|X...........', caja: 'x...o...o.o.', bajo: 'a1:12 | b1:4 a1:8 | b1:4 a1 e2 | a1:12',
      quena: 'e5:6 f#5:2 g5:4 | f#5:4 e5:8 | d#5:4 c5 b4 | a4:12', quenb: 'c5:6 d#5:2 e5:4 | d#5:4 c5:8 | b4:4 a4 g4 | e4:12',
      punteo: 'a2:4 e3 c4 | b2:4 a2 e3 | b2:4 a2 e3 | a2:4 e3 a3', coro: 'a2:48' },
    C: { c: 8, viento: 'c4:96,', bombo: 'X...o...o...|X...o...o...|X...o...o...|X...o...o.o.|X...o...o...|X...o...o...|X...x...x...|X.o.x.x.X.X.', caja: '....x...x...', hierro: '............|........o...',
      bajo: 'f1:12 | f1:8 c2:4 | g1:12 | g1:8 d2:4 | f1:12 | f1:8 a1:4 | e1:12 | e1:4 g#1 b1',
      quena: 'a4:6 g4:2 a4:4 | c5:8 b4:4 | b4:6 a4:2 g4:4 | d5:8 .:4 | a4:4 b4 c5 | b4:4 a4:8 | g#4:6 f#4:2 e4:4 | b4:12',
      quenb: 'f4:6 e4:2 f4:4 | a4:8 g4:4 | g4:6 f#4:2 d4:4 | b4:8 .:4 | f4:4 g4 a4 | g4:4 f4:8 | e4:6 d#4:2 b3:4 | g#4:12',
      punteo: 'f2:2 c3 a3 c4 a3 c3 | f2:2 c3 a3 c4 a3 c3 | g2:2 d3 b3 d4 b3 d3 | g2:2 d3 b3 d4 b3 d3 | f2:2 c3 a3 c4 a3 c3 | f2:2 c3 a3 c4 a3 c3 | e2:2 b2 g#3 b3 g#3 b2 | e2:2 b2 g#3 b3 e4 g#4',
      coro: 'f2:24 | g2:24 | f2:24 | e2:24' },
    D: { c: 4, viento: 'c4:48,', bombo: 'X...o.x.o.x.|X...o.x.o.x.|X...o.x.o.x.|X...x.x.X.x.', caja: 'x...x.o.x...', hierro: '........x...', bajo: 'a1:6 a2:2 a1:4 | a1:8 g1:4 | b1:12 | e2:6 a1:6',
      quena: 'e5:6 d#5:2 e5:4 | c5:8 .:4 | b4:4 c5 d#5 | b4:6 a4:6', quenb: 'c5:6 b4:2 c5:4 | a4:8 .:4 | f#4:4 a4 b4 | g4:6 e4:6',
      erke: '.:12 | .:8 a3:4 | .:12 | .:6 a2:2 e3:4', guita: 'a2:12 | a2:12 | b2:12 | e2:6 a2:6' },
    // bajo que cae por la escala (la sol fa# fa mi) con todo encima
    E: { c: 8, viento: 'c4:96', bombo: 'X...x.x.X.x.|X...x.x.X.x.|X...x.x.X.x.|X...x.x.X.X.|X...x.x.X.x.|X.x.x.x.X.X.|X...x.x.X.x.|X...........', caja: 'x.o.x.o.x.o.', hierro: 'x.......o...',
      bajo: 'a1:12 | g1:12 | f#1:12 | f1:12 | e1:12 | e1:6 e2:6 | a1:12 | a1:12',
      quena: 'a5:4 g5:2 f#5 e5:4 | g5:6 e5:6 | f#5:4 e5:2 d#5 c5:4 | e5:6 c5:6 | b4:4 c5:2 d#5 e5:4 | g#4:6 b4:6 | c5:4 b4:2 a4:6 | a4:12',
      quenb: 'f#5:4 e5:2 d#5 c5:4 | e5:6 c5:6 | d#5:4 c5:2 b4 a4:4 | c5:6 a4:6 | g#4:4 a4:2 b4 b4:4 | e4:6 g#4:6 | a4:4 g4:2 e4:6 | e4:12',
      coro: 'a2:12 g2 f#2 f2 e2:24 a2:24', guita: 'a2:12 | g2:12 | .:12 | f2:12 | e2:12 | e2:12 | a2:12 | a2:12', erke: '.:72 a2:4 e3 a3 | c#4:12' },
    Z: { c: 4, viento: 'c4:48', bombo: 'X...........|............|X.......o.x.|............', bajo: 'a1:24, .:24', punteo: 'a2:4 e3 a3 | b3:12 | .:12 | e4:4, d#4, b3,', erke: '.:12 a2:12, .:24' },
  },
  orden: 'I A B C D E Z',
};

// ---------------------------------------------- El cañaveral: malambo en mi menor
const M6 = 'X...x.X...x.|', M3 = 'X...X...X.x.|', RI = 'e2:2! e2 e2 g2:4!_ e2:2 | a2:4!_ g2_ b2_ | ', RB = 'e1:2! e1 e1 g1:4! e1:2 | a1:4! g1 b1 | ';
PISTAS.l1 = {
  ppm: 138, div: 6, eco: 4, dis: [.25, .3], vuelta: 1,
  can: {
    grillos: ['grillos', 1.26, 0, ''], bombo: ['bombo', .95, 0, 'p'], aro: ['aro', 1.70, 1, ''], palmas: ['palmas', 1.70, 1, ''], redoble: ['redoble', 1.06, 0, 'i'], hierro: ['hierro', 1.18, 1, 'i'],
    bajo: ['bajo', .41, 0, 'pd'], guita: [PAR, .8, -1, 'd'], filosa: ['filosa', 1.80, 0, 'e'], charango: ['charango', 2.25, 1, 'e'],
  },
  sec: {
    I: { c: 4, grillos: 'c4:48', aro: '..x...x.x...|..x...x...x.', palmas: '............|............|X...X...X...|X...X...X...', bombo: '............|............|........x.x.|X...X...X.X.', bajo: '.:36 a1:4! bb1 b1', guita: '.:36 a2:4!_ bb2_ b2_' },
    A: { c: 8, grillos: 'c4:84, c4:12!', bombo: M6 + M3 + M6 + M3 + M6 + M3 + M6 + 'X...........', aro: '..x.....x...|..x...x.....|..x.....x...|..x...x.....|..x.....x...|..x...x.....|..x.....x...|....x...x.x.',
      redoble: '......X.....|....X...X...|......X.....|....X...X...|......X.....|....X...X...|......X.....|............', hierro: 'x.....x.....|x...x...x...|x.....x.....|x...x...x...|x.....x.....|x...x...x...|x.....x.....|............',
      bajo: RB + 'e1:2! e1 e1 g1:4! e1:2 | bb1:4! a1 g1 | ' + RB + "e1:2! e1 e1 d2:4! e1:2 | e1:2!' .:10",
      guita: RI + 'e2:2! e2 e2 g2:4!_ e2:2 | bb2:4!_ a2_ g2_ | ' + RI + "e2:2! e2 e2 d2:4!_ e2:2 | e2:2!_' .:10" },
    // vuelta con charango y palmas; en vez de cortar, sube hacia do
    B: { de: 'A', bombo: M6 + M3 + M6 + M3 + M6 + M3 + M6 + 'X.x.X.x.X.X.', aro: '..x.....x...|..x...x.....', palmas: '............|....X...X...', grillos: 'c4:96,',
      redoble: '......X.....|....X...X...|......X.....|....X...X...|......X.....|....X...X...|......X.....|X.x.X.x.X.X.', hierro: 'x.....x.....|x...x...x...',
      charango: 'e4:2 g4 b4 e5 b4 g4 | a4:2 e4 g4 d4 b4 f#4 | e4:2 g4 b4 e5 b4 g4 | bb4:2 f4 a4 e4 g4 d4',
      bajo: RB + 'e1:2! e1 e1 g1:4! e1:2 | bb1:4! a1 g1 | ' + RB + 'e1:2! e1 e1 d2:4! e1:2 | g1:4! a1 b1',
      guita: RI + 'e2:2! e2 e2 g2:4!_ e2:2 | bb2:4!_ a2_ g2_ | ' + RI + 'e2:2! e2 e2 d2:4!_ e2:2 | g2:4!_ a2_ b2_' },
    // copla de guitarra: do, re, mi, y cierre en si mayor
    C: { c: 8, grillos: 'c4:96,', bombo: 'X.....x...x.|X...x...x...|X.....x...x.|X...x...x.x.|X.....x...x.|X...x...x...|X.....x...x.|X.x.X.x.X.X.', palmas: '....x...X...', aro: '..x.....x...',
      redoble: '......X.....|....X...X...|......X.....|....X...X...|......X.....|....X...X...|......X.....|X.x.X.x.X.X.', hierro: 'x...........|x...x...x...',
      bajo: 'c2:6! c2:4 c2:2 | d2:4! d2 d2 | e2:6! e2:4 e2:2 | e1:4! g1 b1 | c2:6! c2:4 c2:2 | d2:4! a1 d2 | b1:6! b1:4 b1:2 | b1:2! b1 b1 b1 b1 b1',
      guita: 'c3:6!_ c3:4_ c3:2 | d3:4!_ d3_ d3_ | e2:6!_ e2:4_ e2:2 | e2:4!_ g2_ b2_ | c3:6!_ c3:4_ c3:2 | d3:4!_ a2_ d3_ | b2:6!_ b2:4_ b2:2 | b2:2! b2 b2 b2 b2 b2',
      filosa: 'e4:6! g4:4 e4:2 | f#4:4 a4 d4 | g4:6! f#4:4 e4:2 | b3:12 | e4:6! g4:4 e4:2 | a4:4 f#4 d4 | d#4:6! f#4:4 d#4:2 | b3:8 .:4',
      charango: 'g4:2, c5, e5, c5, g4, e4, | f#4:2, a4, d5, a4, f#4, d4, | g4:2, b4, e5, b4, g4, e4, | .:12 | g4:2, c5, e5, c5, g4, e4, | f#4:2, a4, d5, a4, f#4, d4, | f#4:2, b4, d#5, b4, f#4, d#4, | .:12' },
    // zapateo: preguntas y respuestas de percusión
    D: { c: 8, grillos: 'c4:96', bombo: 'X.x.x.X.x.x.|............|X.x.X.x.X.x.|............|X.xxx.X.xxx.|X...X...X...|X.xxX.xxX.xx|X...X.......',
      aro: '............|X.x.x.X.x.x.|............|X.x.X.x.X.x.|..x...x...x.|..x...x...x.|............|............', palmas: '............|......X.....|............|X...X...X...|............|X...X...X...|X...X...X...|X...X.......',
      redoble: '............|X.x.x.X.x.x.|............|X.x.X.x.X.x.|......X.....|....X...X...|X.xxX.xxX.xx|X...X.......', bajo: "e1:2!' .:10 | .:12 | e1:2!' .:10 | .:12 | e1:6! e1:6 | e1:4! g1 a1 | bb1:4! a1 g1 | b1:4! bb1 .:4", guita: '.:72 bb2:4!_ a2_ g2_ | b2:4!_ bb2_ .:4' },
    // la copla vuelve más arriba y con charango repicado
    F: { de: 'C', hierro: 'x...........|............', palmas: '....x.......', aro: '............|..x...x.....', filosa: 'g4:6! e4:4 g4:2 | a4:4 f#4 a4 | b4:6! a4:4 g4:2 | e4:8 f#4:2 g4 | g4:6! e5:4 c5:2 | a4:4 d5 a4 | b4:6! a4:4 f#4:2 | d#4:4 f#4 b4',
      charango: 'c5:1, e5, g4:2, c5:1, e5, g4:2, c5, e5, | d5:1, f#5, a4:2, d5:1, f#5, a4:2, d5, f#5, | b4:1, e5, g4:2, b4:1, e5, g4:2, b4, e5, | b4:1, e5, g4:2, b4:1, e5, g4:2, b4, e5, | c5:1, e5, g4:2, c5:1, e5, g4:2, c5, e5, | d5:1, f#5, a4:2, d5:1, f#5, a4:2, d5, f#5, | b4:1, d#5, f#4:2, b4:1, d#5, f#4:2, b4, d#5, | f#4:2, b4, d#5, b4, d#5, f#5,' },
    // lo más bravo: el riff se corre medio tono (fa) y trepa
    G: { c: 8, bombo: 'X.x.X.x.X.x.|X...X...X.x.', aro: '..x...x...x.', palmas: '............|X...X...X...', redoble: '....X...X...|X...X...X...', hierro: 'x...x...x...',
      bajo: 'e1:2! e1 f1:4! e1:2 e1 | g1:4! f1 e1 | e1:2! e1 f1:4! e1:2 e1 | a1:4! bb1 b1 | e1:2! e1 f1:4! e1:2 e1 | g1:4! f1 e1 | c2:6! b1:6 | bb1:6! b1:6',
      guita: 'e2:2! e2 f2:4!_ e2:2 e2 | g2:4!_ f2_ e2_ | e2:2! e2 f2:4!_ e2:2 e2 | a2:4!_ bb2_ b2_ | e2:2! e2 f2:4!_ e2:2 e2 | g2:4!_ f2_ e2_ | c3:6!_ b2:6_ | bb2:6!_ b2:6_',
      filosa: 'b4:4! c5 b4 | bb4:4 a4 g4 | b4:4! c5 b4 | e5:12 | b4:4! c5 b4 | bb4:4 a4 g4 | e5:6! d#5:6 | d5:6 d#5:6' },
    // respiro: grillos, aro y un bajo que se asoma
    Z: { c: 8, grillos: 'c4:96!', aro: '..o.....o...|..o...o.....', palmas: '............|............|............|....x...x...|............|............|X...X...X...|X...X...X...', bombo: 'X...........|............|X...........|........o.x.|X...........|............|X...........|X.x.X.x.X.X.',
      hierro: 'o.....o.....|o...o...o...', redoble: '............|............|............|....o...o...|............|............|......x.....|X.x.X.x.X.X.',
      bajo: 'e1:2! e1 e1 g1:4 e1:2 | .:12 | e1:2! e1 e1 g1:4 e1:2 | a1:4 g1 .:4 | e1:2! e1 e1 g1:4 e1:2 | .:12 | e1:2! e1 e1 g1:4 e1:2 | a1:4! bb1 b1', charango: '.:12 | e5:2, .:2 b4:2, g4:6, | .:12 | .:12 | .:12 | e5:2, .:2 bb4:2, g4:6, | .:24', guita: '.:84 a2:4!_ bb2_ b2_' },
  },
  orden: 'I A B C B D F G B Z',
};

// ---------------------------------------------- El trapiche: máquina en 6/8, re frigio
const TB = 'd2:2! .:2 d2:2 d2:4! c2:2 | d2:2! .:2 d2:2 eb2:4! d2:2 | d2:2! .:2 d2:2 d2:4! c2:2 | ', TG = 'd2:2! d2 .:2 d2:2! .:2 d2:2 | d2:2! d2 .:2 eb2:4!_ d2:2 | d2:2! d2 .:2 d2:2! .:2 d2:2 | ';
PISTAS.l2 = {
  ppm: 112, div: 6, eco: 4, dis: [.2, .32], vuelta: 1,
  can: {
    maquina: ['maquina', .50, 0, ''], bombito: ['bombito', 1.13, 0, 'p'], hierro: ['hierro', 2.03, 1, 'p'], vapor: ['vaporazo', 2.01, -1, ''], chapa: ['chapa', 1.41, 1, ''], redoble: ['redoble', 1.19, 0, 'i'], unas: ['unas', 1.78, -1, 'i'],
    bajo: ['bajo', .45, 0, 'pd'], guita: [PAR, .76, -1, 'd'], erke: ['erke', 1.06, 0, 'e'], coro: ['coro', 1.20, 0, ''],
  },
  sec: {
    I: { c: 4, maquina: 'c4:48!', hierro: 'X...........|X.....x.....|X.....x...x.|X...x...x...', vapor: '............|............|......x.....|......X...x.', bombito: '............|............|X...........|X.....X.x.X.', bajo: '.:36 a1:4! bb1 c2', guita: '.:36 a2:4!_ bb2_ c3_' },
    A: { c: 8, maquina: 'c4:96,', bombito: 'X.....X...x.|X...x.X.....', hierro: 'X.....x.....|X.....x...o.', vapor: '......X.....', redoble: '......X.....|......X...o.', unas: 'x.o.x.o.x.o.',
      bajo: TB + 'f2:4! eb2 c2 | ' + TB + 'bb1:4! c2 eb2', guita: TG + 'f2:4!_ eb2_ c2_ | ' + TG + 'bb1:4!_ c2_ eb2_' },
    // la sirena del ingenio contesta; al final, válvula y silencio
    B: { de: 'A', chapa: 'X...........|............|............|............|x...........|............|............|............', bombito: 'X.....X...x.|X...x.X.....|X.....X...x.|X...X...X...|X.....X...x.|X...x.X.....|X.....X...x.|X...........',
      hierro: 'X.....x.....|X...x...x...|X.....x.....|X...x...x...|X.....x.....|X...x...x...|X.....x.....|X...........', vapor: '......X.....|......X.....|......X.....|......X.....|......X.....|......X.....|......X.....|....X.......',
      redoble: '......X.....|......X...o.|......X.....|X...X...X...|......X.....|......X...o.|......X.....|X...........', unas: 'x.o.x.o.x.o.|x.o.x.o.x.o.|x.o.x.o.x.o.|x.o.x.o.x.o.|x.o.x.o.x.o.|x.o.x.o.x.o.|x.o.x.o.x.o.|............',
      erke: '.:12 | .:6 d3:2 eb3 d3 | a3:12 | .:12 | .:12 | .:6 d3:2 eb3 d3 | f3:6 d3:6 | .:12', bajo: TB + 'f2:4! eb2 c2 | ' + TB + "a1:2!' .:10", guita: TG + 'f2:4!_ eb2_ c2_ | ' + TG + "a2:2!_' .:10" },
    // cadencia que baja: re menor, do, si bemol, la
    C: { c: 8, maquina: 'c4:96,', bombito: 'X.....X...x.', hierro: 'X...x...x...', vapor: '......X.....', chapa: 'x...........|............|............|............', redoble: '......X.....|......X...o.', unas: 'x...x...x...',
      bajo: 'd2:4! d2:2 d2:4 d2:2 | c2:4! c2:2 c2:4 c2:2 | bb1:4! bb1:2 bb1:4 bb1:2 | a1:4! a1:2 c#2:4 e2:2 | d2:4! d2:2 d2:4 d2:2 | c2:4! c2:2 c2:4 c2:2 | bb1:4! bb1:2 bb1:4 bb1:2 | a1:4! a1 a1',
      guita: 'd3:6!_ d3:4_ d3:2 | c3:6!_ c3:4_ c3:2 | bb2:6!_ bb2:4_ bb2:2 | a2:6!_ a2:4_ a2:2 | d3:6!_ d3:4_ d3:2 | c3:6!_ c3:4_ c3:2 | bb2:6!_ bb2:4_ bb2:2 | a2:4!_ a2_ a2_', erke: 'a3:10! g3:2 | .:4 g3:2 a3 g3:4 | f3:10! e3:2 | .:4 e3:2 f3 e3:4 | a3:4! bb3:2 a3:6 | g3:4 a3:2 g3:6 | f3:4 g3:2 f3:6 | e3:6! c#3:6',
      coro: 'f3:12 e3 d3 c#3 f3:12 e3 d3 c#3' },
    // la prensa: medio tempo, el bajo se desliza medio tono
    D: { c: 8, maquina: 'c4:96!', bombito: 'X...........|............|X...........|........x.x.|X...........|............|X.x.X.x.X.x.|X.xxX.xxXxXx', hierro: 'x...o...o...', chapa: 'X...........|............', vapor: '............|......X.....', redoble: '............|............|............|............|o...o...o...|o.o.o.o.o.o.|x.x.x.x.x.x.|X.x.X.x.X.X.', unas: '............|x...x...x...',
      bajo: 'd2:12>eb2! | eb2:12>d2 | d2:12>c2! | c2:12>d2 | d2:12>eb2! | eb2:12>f2 | f2:6! f2:6 | a1:4! bb1 c#2', coro: 'd3:12 eb3 d3 c3 d3 eb3 f3 | e3:4 f3 e3', guita: '.:72 f2:6!_ f2:6_ | a2:4!_ bb2_ c#3_' },
    // tres contra dos: guitarras y sirenas en 3/4 sobre la máquina en 6/8
    F: { c: 8, bombito: 'X.....X.....|X...x.X...x.', hierro: 'X.x.x.X.x.x.', vapor: '......X.....', chapa: 'X...........|............|............|............', redoble: 'X...X...X...|x...X...X.X.', unas: 'x...x...x...',
      bajo: 'd2:4! eb2 d2 | f2:4! eb2 d2 | d2:4! eb2 d2 | ab2:4! g2 f2 | d2:4! eb2 d2 | f2:4! eb2 d2 | bb1:4! a1 ab1 | g1:4! f1 eb2',
      guita: 'd2:4!_ eb2_ d2_ | f2:4!_ eb2_ d2_ | d2:4!_ eb2_ d2_ | ab2:4!_ g2_ f2_ | d2:4!_ eb2_ d2_ | f2:4!_ eb2_ d2_ | bb2:4!_ a2_ ab2_ | g2:4!_ f2_ eb2_',
      erke: 'f3:4! g3 f3 | a3:4 g3 f3 | f3:4! g3 f3 | c4:4! bb3 a3 | f3:4! g3 f3 | a3:4 g3 f3 | d4:4! c#4 c4 | bb3:4 a3 g3' },
  },
  orden: 'I A B C A D F C B',
};

// ---------------------------------------------- Los tachos: do menor, pesado, con quena rota
PISTAS.l3 = {
  ppm: 76, div: 6, eco: 4, dis: [.16, .34], vuelta: 1,
  can: {
    melaza: ['melaza', .76, 0, ''], bombo: ['bombo', 1.27, 0, 'p'], redoble: ['redoble', 1.34, 0, 'p'], burbuja: ['burbujon', 1.43, 1, ''], hierro: ['hierro', 1.41, -1, 'ie'], chapa: ['chapa', 1.26, 1, ''],
    bajo: ['bajo', .54, 0, 'pd'], guita: [PAR, .68, -1, 'd'], guitb: [PAR, .79, 1, 'i', 12], quena: ['quenaRota', 1.27, 0, 'e'], punteo: ['punteo', 1.69, 1, 'e'], coro: ['coro', 1.11, 0, ''],
  },
  sec: {
    I: { c: 2, melaza: 'c4:24', burbuja: 'x.....o...o.|..x...o.x.o.', bombo: 'X...........|X.......x.x.', bajo: 'c2:12 | c2:6 g1:6' },
    A: { c: 8, melaza: 'c4:96,', bombo: 'X.......x.x.|X.........x.|X.......x.x.|X...x.....x.', redoble: '......X.....', burbuja: '....o.....x.|..x.....o...', hierro: 'x.....o.....|x...o...o...',
      bajo: 'c2:6! c2:4 g1:2 | c2:6! bb1:4 g1:2 | ab1:6! ab1:4 g1:2 | g1:6! b1:4 d2:2 | c2:6! c2:4 g1:2 | ab1:6! c2:4 ab1:2 | f1:6! ab1:4 f1:2 | g1:6! g1:4 b1:2',
      guita: 'c3:12!_ | c3:12_ | ab2:12!_ | g2:12_ | c3:12!_ | ab2:12_ | f2:12!_ | g2:6_ g2:6_', guitb: 'c2:6!_ c2:4 c2:2 | c2:6!_ c2:4 c2:2 | ab1:6!_ ab1:4 ab1:2 | g1:6!_ g1:4 g1:2 | c2:6!_ c2:4 c2:2 | ab1:6!_ ab1:4 ab1:2 | f1:6!_ f1:4 f1:2 | g1:6!_ g1:4 g1:2',
      quena: 'c5:8! b4:2 c5 | g4:12 | ab4:6 c5:4 ab4:2 | g4:8 f4:2 g4 | eb5:8! d5:2 c5 | c5:4 bb4 ab4 | ab4:6 f4:4 ab4:2 | g4:6 b4:6' },
    B: { de: 'A', chapa: 'X...........|............|............|............|x...........|............|............|............', bombo: 'X.......x.x.|X.........x.|X.......x.x.|X...x.....x.|X.......x.x.|X.........x.|X.......x.x.|X.x.X.x.X.X.', redoble: '......X.....|......X.....|......X.....|......X...o.|......X.....|......X.....|......X.....|X...X...X.X.',
      quena: 'c5:8! b4:2 c5 | g4:6 c5:6 | eb5:6 c5:4 ab4:2 | d5:8 c5:2 b4 | eb5:6! f5:4 eb5:2 | c5:4 eb5 ab5 | f5:6 ab5:4 f5:2 | g5:6 d5:4 b4:2', coro: 'c3:36 b2:12 c3:36 b2:12' },
    // el hervor baja: cuerda sola y coro, con re bemol de paso
    C: { c: 8, melaza: 'c4:96!', burbuja: 'x...o...x.o.|..o...x.o...', bombo: 'X...........|......o.....|X...........|......o.....|X...........|......o.....|X.....x.....|X...x.x.X.X.', hierro: 'o.....o.....', redoble: '............|............|............|............|............|............|............|....o.o.x.X.',
      bajo: 'f1:4! c2 f2 | c2:4! g1 c2 | db2:4! ab1 db2 | ab1:4! eb2 ab1 | f1:4! c2 f2 | c2:4! g1 c2 | db2:4! ab1 f1 | g1:4! d2 g1',
      punteo: 'f3:2 c4 ab4 c5 ab4 c4 | c3:2 g3 eb4 g4 eb4 g3 | db3:2 ab3 f4 ab4 f4 ab3 | ab2:2 eb3 c4 eb4 c4 eb3 | f3:2 c4 ab4 c5 ab4 c4 | c3:2 g3 eb4 g4 eb4 g3 | db3:2 ab3 f4 ab4 f4 ab3 | g2:2 d3 b3 d4 f4 d4', coro: 'c3:12 eb3 f3 eb3 c3 eb3 f3 d3' },
    // riff al unísono, ancho y cromático
    F: { c: 8, bombo: 'X...x.X...x.|X...X...X...', redoble: '....X.....X.|....X...X...', chapa: 'X...........|............', burbuja: '............|..........x.', hierro: 'x...x...x...',
      bajo: 'c2:4! eb2:2 c2:4! f#2:2 | f2:4! eb2 c2 | c2:4! eb2:2 c2:4! f#2:2 | ab2:4! g2 f#2 | c2:4! eb2:2 c2:4! f#2:2 | f2:4! eb2 c2 | bb1:4! b1:2 c2:4! eb2:2 | db2:6! g1:6',
      guita: 'c2:4!_ eb2:2 c2:4!_ f#2:2 | f2:4!_ eb2_ c2_ | c2:4!_ eb2:2 c2:4!_ f#2:2 | ab2:4!_ g2_ f#2_ | c2:4!_ eb2:2 c2:4!_ f#2:2 | f2:4!_ eb2_ c2_ | bb1:4!_ b1:2_ c2:4!_ eb2:2_ | db2:6!_ g2:6_',
      guitb: 'c2:4!_ eb2:2 c2:4!_ f#2:2 | f2:4!_ eb2_ c2_ | c2:4!_ eb2:2 c2:4!_ f#2:2 | ab2:4!_ g2_ f#2_ | c2:4!_ eb2:2 c2:4!_ f#2:2 | f2:4!_ eb2_ c2_ | bb1:4!_ b1:2_ c2:4!_ eb2:2_ | db2:6!_ g2:6_',
      quena: '.:12 | .:4 bb4 g4 | .:12 | c5:4 d5 c#5 | .:12 | .:4 bb4 g4 | .:12 | f5:6! d5:6' },
    Z: { c: 4, melaza: 'c4:48!', burbuja: 'x.....o.x.o.|..x...o.....|x...o.....o.|..x.o.x.x.o.', bombo: 'X...........|............|X...........|X...x.x.X.X.', bajo: 'c2:12! | .:12 | c2:12! | g1:6 b1:6', coro: 'c3:24, .:24', punteo: '.:12 | g4:4, eb4, c4, | .:12 | .:12', redoble: '............|............|............|......o.x.X.' },
  },
  orden: 'I A B C B F Z',
};

// ---------------------------------------------- La casa del patrón: vals criollo en sol menor que pierde un tiempo y se rompe
const VM = r => `.:4 ${r}:4' ${r}:4' | `, VJ = r => `.:4 ${r}:4'_ ${r}:4'_ | `, BA = (...n) => n.map(x => x + ':4! .:8 | ').join('');
const VA = "d5:4! g4:2 a4 bb4 d5 | c5:4 bb4 g4 | a4:4! d4:2 e4 f#4 a4 | c5:8 a4:4 | eb5:4! c5:2 a4 f#4 a4 | c5:4 a4 f#4 | g4:4! bb4:2 a4 g4 f#4 | g4:8 .:4 | ";
const VC = "f5:4! b4:2 c5 d5 f5 | eb5:4 d5 b4 | c5:4! eb5:2 d5 c5 b4 | c5:8 .:4 | d5:4! bb4:2 g4 d4 g4 | c5:4 ab4 f#4 | a4:4! f#4:2 d4 eb4 f#4 | ";
const VR = VM('g2') + VM('g2') + VJ('d3') + VJ('d3') + VJ('d3') + VJ('d3') + VM('g2') + VM('g2'), VS = VJ('g2') + VJ('g2') + VM('c3') + VM('c3') + VM('g2') + VJ('ab2') + VJ('d3');
const VG = 'g2:4!_ g2:2 g2 bb2:4_ db3:4!_ c3:4_ ', VF = VG + VG + 'g2:4!_ g2:2 g2 bb2:4_ e3:4!_ eb3:4_ ab2:4!_ ab2:2 ab2 g2:4_ f#2:4!_ f#2:2 f#2 ';
PISTAS.l4 = {
  ppm: 152, div: 4, eco: 6, dis: [.08, .4], vuelta: 1,
  can: {
    viento: ['viento', .79, 0, ''], bombo: ['bombo', 1.07, 0, 'p'], aro: ['aro', 1.58, 1, ''], caja: ['caja', 1.38, -1, 'i'], hierro: ['hierro', 1.80, 1, 'i'],
    bajo: ['bajo', .56, 0, 'pd'], rasg: [RAS, 1.39, -1, ''], piano: ['pianola', 2.69, 1, 'e'], pianb: ['pianola', .98, 0, 'e'], violin: ['violin', 1.74, -1, 'e'], guita: [PAR, .56, 0, 'd'], guitb: [PAR, .71, 1, 'i', 12],
  },
  sec: {
    I: { c: 4, viento: 'c4:48', rasg: VM('g2') + VM('g2') + VJ('d3') + VJ('d3'), bajo: 'g1:4! .:8 | d2:4! .:8 | d2:4! .:8 | a1:4! bb1 c2', aro: '....o...o...' },
    A: { c: 16, viento: 'c4:192,', bombo: 'X...........|X.......o...', aro: '....x...x...', caja: '....x...x.o.', hierro: 'x...........|............', rasg: VR + VS + VM('g2'), piano: VA + VC + 'g4:4! .:8',
      bajo: BA('g1', 'd2', 'd2', 'a1', 'd2', 'f#1', 'g1') + 'g1:4! a1 bb1 | ' + BA('b1', 'g1', 'c2') + 'c2:4! bb1 a1 | ' + BA('g1', 'ab1', 'd2') + 'g1:4! .:8' },
    // con violín, y el último compás cojea: le falta un tiempo
    B: { n: 188, bombo: 'X.......x...', aro: '....x...x.x.', caja: 'x...x...x.x.', hierro: 'x...........|....o...o...', rasg: VR + VS + ".:4 g2:4'", piano: VA + VC + 'g4:4! .:4',
      pianb: '.:84 | .:6 d4:2 bb3 g3 | .:36 | .:6 eb4:2 c4 g3 | .:44', violin: 'g5:12 | bb5:8 g5:4 | f#5:12 | a5:8 f#5:4 | a5:12 | f#5:8 .:4 | g5:12 | d5:8 .:4 | d5:12 | b5:8 g5:4 | g5:12 | eb5:8 .:4 | g5:12 | ab5:8 f#5:4 | f#5:6 a5:6 | g5:4 .:4',
      bajo: BA('g1', 'd2', 'd2', 'a1', 'd2', 'f#1', 'g1') + 'g1:4! a1 bb1 | ' + BA('b1', 'g1', 'c2') + 'c2:4! bb1 a1 | ' + BA('g1', 'ab1', 'd2') + 'g1:4! .:4' },
    // salón iluminado: mi bemol, canta el violín
    C: { c: 16, viento: 'c4:192,', bombo: 'X...........|X.......o...', aro: '....x...x...', caja: '....x...x...', rasg: VJ('eb3') + VJ('eb3') + VJ('bb2') + VJ('bb2') + VJ('d3') + VJ('d3') + VM('g2') + VJ('g2') + VM('c3') + VM('c3') + VM('g2') + VM('g2') + VJ('ab2') + VJ('ab2') + VJ('d3') + '.:12',
      violin: 'g5:12 | bb5:8 g5:4 | f5:12 | d5:8 .:4 | f#5:12 | a5:8 f#5:4 | g5:12 | f5:12 | eb5:12 | c5:4 d5 eb5 | d5:12 | bb4:8 .:4 | c5:12 | eb5:8 c5:4 | d5:6 c5:2 a4:4 | f#4:4! .:8',
      pianb: 'eb4:2 g4 bb4 eb5 bb4 g4 | eb4 g4 bb4 eb5 bb4 g4 | d4 f4 bb4 d5 bb4 f4 | d4 f4 bb4 d5 bb4 f4 | d4 f#4 c5 d5 c5 f#4 | d4 f#4 c5 d5 c5 f#4 | d4 g4 bb4 d5 bb4 g4 | d4 f4 b4 d5 b4 f4 | eb4 g4 c5 eb5 c5 g4 | eb4 g4 c5 eb5 c5 g4 | d4 g4 bb4 d5 bb4 g4 | d4 g4 bb4 d5 bb4 g4 | eb4 ab4 c5 eb5 c5 ab4 | eb4 ab4 c5 eb5 c5 ab4 | d4 f#4 c5 d5 c5 f#4 | d4:4 .:8',
      bajo: BA('eb2', 'bb1', 'bb1', 'f1', 'd2', 'a1', 'g1') + 'g1:4! a1 b1 | ' + BA('c2', 'g1', 'g1', 'd2', 'ab1', 'eb2') + 'd2:4! c2 a1 | d2:4! .:8' },
    // el tema otra vez, con la guitarra encima
    D: { c: 8, bombo: 'X...x...x...', aro: '....x...x.x.', caja: 'x.x.X...X...', hierro: 'x...........', piano: VA, guita: "g2:4!_' g2:4' g2' | g2:4!_' g2' g2' | d2:4!_' d2' d2' | d2:4!_' d2' d2' | d2:4!_' d2' d2' | d2:4!_' d2' d2' | g2:4!_' g2' g2' | g2:4!_ a2_ bb2_",
      guitb: 'g2:12_ | g2:12_ | d2:12_ | d2:12_ | d2:12_ | d2:12_ | g2:12_ | g2:4!_ a2_ bb2_', bajo: 'g1:4! g1 g1 | g1:4! g1 g1 | d2:4! d2 d2 | d2:4! d2 d2 | d2:4! d2 d2 | f#1:4! f#1 f#1 | g1:4! g1 g1 | g1:4! a1 bb1' },
    // roto: compases de doce y de ocho pasos, sol contra re bemol; el vals asoma en pedazos
    F: { n: 160, viento: 'c4:160,', bombo: 'X...x.x.X...X...X...', aro: '..x...x...x...x...x.', caja: '....X...X...X...X...', hierro: 'X...........X.......', guita: VF, guitb: VF.replace(/3:/g, '2:'), bajo: VF.replace(/2:/g, '1:').replace(/3:/g, '2:').replace(/ g2/g, ' g1').replace(/ ab2/g, ' ab1').replace(/ f#2/g, ' f#1'),
      piano: '.:12 g5:2! f#5 g5:4 .:20 .:12 bb5:2! a5 bb5:4 .:20 d5:4! g4:2 a4 bb4 d5 c#5:4 c5 .:20 d5:4! g4:2 a4 bb4 d5 e5:4 eb5 c5:4 ab4 .:4 f#4:8', violin: '.:100 .:12 c#5:4 c5 .:20 .:12 f#5:8' },
    // quedan el viento y una pianola a la que le faltan notas
    Z: { c: 8, viento: 'c4:96!', piano: 'd5:4, .:4 bb4:4, | c5:4, .:8 | a4:4, .:4 f#4:4, | c5:4, .:8 | eb5:4, .:4 a4:4, | f#4:4, .:8 | g4:4, .:8 | .:12', bombo: 'X...........|............|............|............|X...........|............|............|........o...', bajo: 'g1:12, | .:36 | d2:12, | .:12 | g1:12, | .:12', aro: '............|............|............|............|............|............|............|....o...o...' },
  },
  orden: 'I A B C D F Z',
};

// ---------------------------------------------- El sótano: baguala de tres notas (si, re#, fa#), latido y cadenas
PISTAS.l5 = {
  ppm: 50, div: 4, eco: 3, dis: [0, .25], vuelta: 1, vol: 1.2,
  can: {
    viento: ['viento', 1.27, 0, ''], cadena: ['cadena', .95, 1, ''], bombo: ['bombo', 1.01, 0, 'ps'], bombb: ['bombo', .76, 0, 'is'], caja: ['caja', 1.41, -1, 'e'], cadenas: ['cadenas', 1.90, 1, 'e'], hierro: ['hierro', 1.61, -1, 'e', -12],
    bajo: ['bajo', .53, 0, 'pd'], coro: ['coro', 1.01, 0, 'e'], corb: ['coro', 1.35, 1, 'e'], erke: ['erke', .89, -1, 'e'], quena: ['quenaRota', .67, 1, 'ie'],
  },
  sec: {
    I: { c: 2, viento: 'c4:24', bombo: 'Xo..........|Xo....Xo....', cadenas: '............|..........o.', bombb: '...Xo....Xo.' },
    A: { c: 4, viento: 'c4:48', cadena: 'c4:48,', bombo: 'Xo....Xo....', bombb: '...Xo....Xo.', cadenas: '............|........x...|............|......o.....', bajo: 'b1:12, | .:12 | f#1:12, | b1:12,', coro: 'f#3:8! d#3:4>b2 | b2:8 .:4 | d#3:4 f#3 d#3:4>b2 | b2:12' },
    // el eco se vuelve canon: otra garganta entra medio compás tarde
    B: { c: 4, viento: 'c4:48', cadena: 'c4:48,', bombo: 'Xo....Xo....', bombb: '...Xo....Xo.', cadenas: '..........o.|............|....x.......|............', hierro: '............|............|x...........|............', bajo: 'b1:12, | .:12 | f#1:12, | b1:12,',
      coro: 'f#3:8! d#3:4>b2 | b2:8 .:4 | d#3:4 f#3 d#3:4>b2 | b2:12', corb: '.:6 f#3:8 d#3:4>b2 b2:8 .:4 d#3:4 f#3 d#3:4>b2 b2:6' },
    // el piso se mueve medio tono
    C: { c: 4, viento: 'c4:48!', cadena: 'c4:48!', bombo: 'X...........|X.....o.....', bombb: '...Xo....Xo.', caja: 'o...,...,...', cadenas: '............|......X.....|............|..x...x...x.', hierro: 'x...........|......o.....|x...........|..........o.', bajo: 'b1:12>c2 | c2:12>b1 | b1:12>bb1 | bb1:6 b1:6', erke: 'f#2:12 | .:12 | f2:12 | .:12', coro: '.:24 b2:24', corb: '.:24 c3:12>b2 b2:12', quena: '.:24 | f#5:12>f5 | .:12' },
    // baguala con caja, a dos voces
    D: { c: 4, viento: 'c4:48', bombo: 'Xo....Xo....', bombb: '...Xo....Xo.', caja: 'X...x...x...', cadenas: '............|............|............|......x.....', bajo: 'b1:12 | b1:12 | f#1:12 | b1:12', coro: 'b3:6! f#3 | d#3:6 f#3:4 d#3:2 | b3:4! f#3 d#3:4>b2 | b2:12', corb: 'f#3:6 d#3 | b2:6 d#3:4 b2:2 | f#3:4 d#3 b2 | f#2:12', erke: 'b2:12 | .:12 | f#3:6 b2 | .:12' },
    E: { c: 4, viento: 'c4:48!', cadena: 'c4:48!', bombo: 'Xo.xX.Xo.xX.|Xo.xX.Xo.xX.|Xo.xX.Xo.xX.|X...........', bombb: '..o..o..o..o', caja: 'X.x.X.x.X.x.|X.x.X.x.X.x.|X.x.X.x.X.x.|X...........', cadenas: 'X.....x.....', hierro: 'X...........|....x.......|X...........|........x...', bajo: 'b1:4! b1 b1 | b1:4! b1 b1 | b1:4! b1 b1 | b1:12>f#1!',
      coro: 'b3:12! | d#4:8>b3! f#3:4 | b3:6! d#4:6>f#3 | f#3:12>b2!', corb: 'f#3:12 | b3:8>f#3 d#3:4 | f#3:6 b3 | b2:12', erke: 'b2:12! | .:12 | f#3:6 b2 | b2:12', quena: '.:12 | f#5:12>d#5 | .:12 | b4:6 .:6' },
    Z: { c: 4, viento: 'c4:48!', cadena: 'c4:48,', bombo: 'Xo..........|Xo..........|Xo..........|Xo....o.....', bombb: '...Xo....Xo.', cadenas: '........o...|............|....x.....o.|............', hierro: '............|........o...|............|............', bajo: 'b1:24, .:24', corb: '.:36 b2:12,' },
  },
  orden: 'I A B C D E Z',
};

// ---------------------------------------------- El Familiar: el riff del cañaveral, pero cromático, más rápido y con doble bombo
const sube = (s, n) => s.replace(/[a-g][#b]?\d/g, x => { const m = nota(x) + n; return 'c c# d d# e f f# g g# a a# b'.split(' ')[m % 12] + ((m / 12 | 0) - 1); });
const J1 = 'd2:2! d2 d2 eb2:4!_ d2:2 | f2:4!_ e2_ eb2_ | d2:2! d2 d2 eb2:4!_ d2:2 | ab2:4!_ g2_ f#2_ | ', J2 = "d2:2! d2 d2 eb2:4!_ d2:2 | f2:4!_ e2_ eb2_ | d2:2! d2 d2 c#2:4!_ d2:2 | d2:2!_' .:4 a2:2!_' ab2:4!_ | ";
const GAL = r => `${r}:2! .:2 ${r}:2 ${r}:2! .:2 ${r}:2 | `.repeat(2), CHO = r => `${r}:2! ${r} ${r} ${r}! ${r} ${r} | `.repeat(2), JL = 'a4:12! | ab4:12 | a4:12! | ab4:4! g4 f#4 | ', JM = 'a4:6! a4 | ab4:6 ab4 | a4:6! a4 | ab4:4! g4 f#4 | ';
const JG = ['d2', 'bb2', 'g2', 'a2'].map(GAL).join('').repeat(2), JB = ['d2', 'bb1', 'g1', 'a1'].map(CHO).join('').repeat(2);
const JS = "d2:2!_' .:10 | .:12 | eb2:2!_' .:4 d2:2!_' .:4 | .:12 | d2:2!_' .:10 | ab2:4!_ g2_ f#2_ | f2:4!_ e2_ eb2_ | d2:2!_' .:2 d2:2!_' .:2 d2:2!_' .:2";
PISTAS.jefe = {
  ppm: 160, div: 6, eco: 4, dis: [.28, .3], vuelta: 1,
  can: {
    bombo: ['bombo', .95, 0, 'p'], bombito: [['bombito', 'repique'], .74, 0, 'p'], redoble: ['redoble', 1.24, 0, ''], hierro: ['hierro', 1.26, 1, 'i'], chapa: ['chapa', 1.38, -1, ''], cadenas: ['cadenas', 1.43, 1, 'i'],
    bajo: ['bajo', .40, 0, 'pd'], guita: [PAR, .8, -1, 'd'], erke: ['erke', 1.20, 0, 'e'], coro: ['coro', 1.08, 0, ''], filosa: ['filosa', 2.53, 1, 'e'],
  },
  sec: {
    I: { c: 4, chapa: 'X...........|............', cadenas: 'X...........|......x.....|X...x...x...|X.x.X.x.X.X.', erke: 'd2:24>eb2! .:24', bombo: 'X...........|............|X.....X.....|X...X...X.X.', bombito: '............|............|......r.....|R.....R.....', bajo: '.:36 bb1:4! c2 c#2', guita: '.:36 bb2:4!_ c3_ c#3_' },
    A: { c: 8, bombo: 'X.....X.....|X...X...X...|X.....X.....|X...X...X...|X.....X.....|X...X...X...|X.....X.....|X.....X.X...', bombito: '..x.x...x.x.|..x...x...x.', redoble: '......X.....|....X...X...', hierro: 'x.....x.....|x...x...x...', cadenas: '............|........x...', chapa: 'X...........|............|............|............|............|............|............|............', bajo: J1 + J2, guita: J1 + J2 },
    // las sirenas doblan la caída cromática; el segundo bombo ya redobla
    B: { de: 'A', bombito: 'r.....R.....|R.....r.....', chapa: 'X...........|............', hierro: 'X...x...x...', erke: '.:12 | f3:4! e3 eb3 | .:12 | ab3:4! g3 f#3 | .:12 | f3:4! e3 eb3 | .:24' },
    // galope con el canto del Familiar
    C: { c: 16, bombo: 'X...x.X...x.', bombito: '..x...R.....|..x...x...x.', redoble: '......X.....', hierro: 'x...x...x...', chapa: 'X...........|............|............|............', cadenas: '............|......x.....', bajo: JB, guita: JG,
      erke: 'd3:12! | f3:6 e3 | d3:12 | bb2:12 | d3:12! | g3:6 f3 | e3:12 | c#3:12 | d3:12! | f3:6 a3 | bb3:12 | f3:12 | g3:6! bb3 | d4:6 bb3 | a3:12 | e3:6 c#3', coro: 'a2:24 bb2 bb2 a2' },
    // duelo de bombos
    D: { c: 8, bombo: 'X.x.x.X.x.x.|............|X.x.X.x.X.x.|............|X.xxX.xxX.xx|X...X...X...|X.xxxxX.xxxx|X...........', bombito: '............|R.....R.....|............|X.xxX.xxX.xx|r.....r.....|R.....R.....|R.....R.....|............', redoble: '............|......X.....|............|....X...X...|......X.....|X...X...X...|x.x.x.X.X.X.|X...........', chapa: 'X...........|............|............|............|X...........|............|............|X...........', cadenas: '............|x.x.x.x.x.x.',
      hierro: 'X...........|............|X...........|............|X...X...X...|X...X...X...|X...X...X...|X...........', bajo: "d2:2!' .:10 | .:12 | d2:2!' .:10 | .:12 | d2:4! eb2 d2 | f2:4! e2 eb2 | d2:4! eb2 d2 | ab1:2!' .:10", guita: "d2:2!_' .:10 | .:12 | d2:2!_' .:10 | .:12 | d2:4!_ eb2_ d2_ | f2:4!_ e2_ eb2_ | d2:4!_ eb2_ d2_ | ab2:2!_' .:10" },
    // el riff trepa de a tercera menor: re, fa, la bemol, si
    F: { c: 16, bombo: 'X.x.x.X.x.x.|X.x.X.x.X.x.', bombito: 'R.....r.....|r.....R.....', redoble: '......X.....|....X...X...|......X.....|X...X...X...', hierro: 'X...x...x...', chapa: 'X...........|............|............|............', cadenas: 'x.....x.....', bajo: J1 + sube(J1, 3) + sube(J1, -6) + sube(J1, -3), guita: J1 + sube(J1, 3) + sube(J1, 6) + sube(J1, 9), filosa: JL + sube(JL, 3) + sube(JM, 6) + sube(JM, 9) },
    // golpes y silencio: en los huecos ruge
    G: { c: 8, bombo: 'X...........|............|X.....X.....|............|X...........|X...X...X...|X...X...X...|X...X...X...', bombito: '............|............|............|......r.....|r.....R.....|R.....R.....|R.....R.....|............', redoble: '............|............|............|............|............|X...X...X...|X...X...X...|X...X...X...', chapa: 'X...........|............|............|............|X...........|............|............|............', cadenas: '............|x.x.x.x.x...|............|X...x...X...|............|............|............|............',
      erke: '.:12 | d2:12>ab2! | .:12 | eb2:12>d2! | .:48', bajo: JS, guita: JS },
  },
  orden: 'I A B C B D F G C',
};

// ---------------------------------------------- Planilla: chacarera breve y tensa en la menor
// El bombo y el bajo callan en el primer tiempo y pegan en el segundo y el tercero
const CH = (r, m) => `${r}:2${m || ''}, .:4 ${r}:4${m || ''} ${r}:2${m || ''}, | `, CA = CH('a2') + CH('a2') + CH('d3') + CH('a2') + CH('e2', '_') + CH('e2', '_') + 'a2:2, .:4 e2:4_ e2:2_, | ';
PISTAS.conteo = {
  ppm: 110, div: 6, eco: 4, dis: [.06, .34], vuelta: 1, vol: 1.05,
  can: {
    bombo: ['bombo', 1.07, 0, 'p'], aro: ['aro', 1.96, 1, ''], palmas: ['palmas', 1.99, -1, 'i'], redoble: ['redoble', .89, 0, 'i'], hierro: ['hierro', 1.14, 1, 'i'], chasq: ['chasquido', 1.76, -1, ''], rasg: [RAS, 1.39, -1, ''],
    bajo: ['bajo', .57, 0, 'pd'], punteo: ['punteo', 1.43, 1, 'e'], violin: ['violin', 1.42, 0, 'e'],
  },
  sec: {
    I: { c: 4, bombo: '....X...x...|....X...x...|....X...x...|X...X...X.x.', aro: 'x.x...x.....', chasq: '....x...x...', punteo: 'a3:2 c4 e4 a4 e4 c4 | a3:2 c4 e4 a4 e4 c4 | g#3:2 b3 e4 g#4 e4 b3 | g#3:2 b3 d4 e4:4! .:2', bajo: '.:4 a1 e2 | .:4 a1 e2 | .:4 e2 b1 | .:4 e1 g#1' },
    A: { c: 8, bombo: '....X...x...|....X...x...|....X...x...|....X...x.x.|....X...x...|....X...x...|X.....X.....|X...........', aro: 'x.x...x.....|x.x...x.....|x.x...x.....|x.x...x.....|x.x...x.....|x.x...x.....|x.x...x...x.|....x.x.x...', chasq: '....x...x...|....x...x...|....x...x...|....x...x...|....x...x...|....x...x...|....x.......|............',
      palmas: '....x...x...|....x...x...|....x...x...|....x...x...|....x...x...|....x...x...|............|............', redoble: '......o.....|....X...X...|......o.....|....X...X...|......o.....|....X...X...|......X.....|............', hierro: 'x...........|............',
      rasg: CA + 'a2:4! .:8', bajo: '.:4 a1! e1 | .:4 a1! c2 | .:4 d2! a1 | .:4 a1! e1 | .:4 e1! g#1 | .:4 b1! e1 | a1:6! e1:6 | a1:4! .:8',
      violin: 'e5:2! e5 d5 c5:4 a4:2 | c5:4 b4 a4 | d5:2! d5 e5 f5:4 d5:2 | e5:8 .:4 | e5:2! d5 b4 g#4:4 b4:2 | d5:4 b4 g#4 | a4:2! b4 c5 b4:4 g#4:2 | a4:4! .:8' },
    B: { de: 'A', violin: 'a5:2! a5 g5 e5:4 c5:2 | e5:4 d5 c5 | f5:2! e5 d5 a4:4 d5:2 | c5:8 .:4 | b4:2! d5 e5 g#5:4 e5:2 | f5:4 e5 d5 | c5:2! b4 a4 b4:4 g#4:2 | a4:4! .:4 c5',
      punteo: 'a2:2 e3 a3 c4 a3 e3 | a2:2 e3 a3 c4 a3 e3 | d3:2 a3 d4 f4 d4 a3 | a2:2 e3 a3 c4 a3 e3 | e3:2 b3 d4 g#4 d4 b3 | e3:2 b3 d4 g#4 d4 b3 | a3:6 g#3:6 | a3:4! .:8', hierro: 'x.....o.....|x...o...o...' },
    // abre a mayor y frena en seco sobre la dominante
    C: { c: 8, bombo: '....X...x...|....X...x...|....X...x...|....X...x.x.|....X...x...|....X...x...|X...X...X...|X...........', aro: 'x.x...x.....', chasq: '....x...x...|....x...x...|....x...x...|....x...x...|....x...x...|....x...x...|x...x...x...|............', palmas: 'x...x...x...|x...x...x...|x...x...x...|x...x...x...|x...x...x...|x...x...x...|x...x...x...|............',
      redoble: '......x.....|....X...X...|......x.....|....X...X...|......x.....|....X...X...|X...X...X...|............', hierro: 'x.....x.....', rasg: CH('f2', '_') + CH('g2', '_') + CH('c3', '_') + CH('e2', '_') + CH('f2', '_') + CH('g2', '_') + 'e2:4!_ e2_ e2_ | e2:4!_ .:8',
      bajo: 'f1:4! c2 f2 | g1:4! d2 b1 | c2:4! g1 c2 | e1:4! b1 g#1 | f1:4! c2 f2 | g1:4! d2 b1 | e1:4! e1 g#1 | b1:4! .:8', violin: 'a4:2 c5 f5 a5:4! f5:2 | g5:4 d5 b4 | g4:2 c5 e5 g5:4! e5:2 | g#5:4 e5 d5 | a5:2! g5 f5 c5:4 a4:2 | b4:2 d5 g5 f5:4 d5:2 | e5:4! d5 b4 | g#4:4! .:8' },
    // zapateo: el bajo camina la sol fa# fa mi
    D: { c: 8, bombo: 'X.x.X.x.X.x.|....X...x...|X.x.x.X.x.x.|....X...x...|X.x.X.x.X.x.|X.x.x.X.x.x.|X...X...X...|X...........', aro: '............|x.x...x...x.|............|x.x...x...x.|..x...x...x.|..x...x...x.|............|............', chasq: '....x...x...|....x...x...|....x...x...|....x...x...|....x...x...|....x...x...|X...X...X...|X...........', palmas: 'X...X...X...|X...X...X...|X...X...X...|X...X...X...|X...X...X...|X...X...X...|X...X...X...|X...........',
      redoble: '............|............|............|............|x.x.x.x.x.x.|x.x.x.x.x.x.|X...X...X...|............', hierro: 'x...x...x...|x...x...x...|x...x...x...|x...x...x...|x...x...x...|x...x...x...|x...x...x...|............', bajo: 'a1:4! .:4 a1 | g1:4! .:4 g1 | f#1:4! .:4 f#1 | f1:4! .:4 f1 | e1:4! .:4 e1 | e1:4! g#1 b1 | e1:4! f1 e1 | e1:4! .:8',
      punteo: 'a3:2! c4 e4 a4 e4 c4 | g3:2! c4 e4 g4 e4 c4 | f#3:2! c4 d4 a4 d4 c4 | f3:2! c4 f4 a4 f4 c4 | e3:2! g#3 d4 e4 d4 g#3 | e3:2! b3 d4 g#4 d4 b3 | e4:4! f4 e4 | e3:4! .:8', violin: '.:48 | e5:12 | d5:12 | b4:4! c5 b4 | g#4:4! .:8' },
    F: { de: 'C', punteo: 'f3:2 a3 c4 f4 c4 a3 | g3:2 b3 d4 g4 d4 b3 | c3:2 g3 c4 e4 c4 g3 | e3:2 g#3 b3 e4 b3 g#3 | f3:2 a3 c4 f4 c4 a3 | g3:2 b3 d4 g4 d4 b3 | e3:4! g#3 b3 | e3:4! .:8', violin: 'a4:2 c5 f5 a5:4! f5:2 | b5:4 g5 d5 | g4:2 c5 e5 g5:4! e5:2 | b5:4 g#5 e5 | c6:2! b5 a5 f5:4 c5:2 | b4:2 d5 g5 b5:4 g5:2 | g#5:4! e5 d5 | b4:4! .:8' },
  },
  orden: 'I A B C A D F B',
};

// ---------------------------------------------- Amanecer: zamba en re mayor
const ZR = (r, m) => `${r}:6${m || ''}, ${r}:2${m || ''}, ${r}:4${m || ''}, | `, ZA = ZR('d3', '_') + ZR('b2') + ZR('e2') + ZR('a2', '_');
const ZM = 'f#4:6! a4:2 b4:4 | a4:2 f#4:6 d4:4 | e4:6! g4:2 b4:4 | c#5:2 b4:6 a4:4 | ', Z2 = ZM + 'b4:6! d5:2 g5:4 | f#5:2 d5:6 a4:4 | g4:4 b4:2 a4:4 c#5:2 | d5:12', ZB = 'd3:8 a2:4 | b2:8 f#2:4 | e2:8 b2:4 | a2:8 e2:4 | ';
PISTAS.final = {
  ppm: 54, div: 6, eco: 4, dis: [0, .1], vuelta: 1, vol: 1.25,
  can: {
    viento: ['viento', .63, 0, ''], grillos: ['grillos', 1.00, 0, ''], bombo: ['bombo', .69, 0, 'ps'], aro: ['aro', 1.00, 1, ''], caja: ['caja', 2.2, -1, 'i'], bordona: ['punteo', 1.13, 0, 'p'], rasg: [RAS, 1.26, -1, ''],
    punteo: ['punteo', 2.54, 1, 'e'], puntb: ['punteo', 1.56, -1, 'e'], quena: ['quena', .89, 0, 'e'], violin: ['violin', .60, -1, 'e'], charango: ['charango', 3, 1, 'ie'],
  },
  sec: {
    I: { c: 2, v: [.45, .75], viento: 'c4:24', grillos: 'c4:24', punteo: 'd3:2 a3 d4 f#4 d4 a3 | a2:2 e3 a3 c#4 e4:4,', bombo: '............|........o...' },
    A: { c: 8, viento: 'c4:96,', grillos: 'c4:96,', bombo: 'X.....x.x...|X.....x.x...|X.....x.x...|X.....x...x.', aro: '....x.....x.', caja: '....o.....o.', bordona: ZB + 'd3:8 a2:4 | f#2:8 c#3:4 | b2:8 f#2:4 | e2:6 a2:6', rasg: ZA + ZR('d3', '_') + ZR('f#2', '_') + ZR('b2') + 'e2:6, a2:2_, a2:4_,',
      punteo: ZM + 'f#4:6! a4:2 d5:4 | c#5:2 a#4:6 f#4:4 | b4:6! d5:2 b4:4 | g4:4 e4:2 c#4:6' },
    B: { c: 8, viento: 'c4:96,', bombo: 'X.....x.x...|X.....x.x...|X.....x.x...|X.....x...x.|X.....x.x...|X.....x.x...|X.....x.....|X...........', aro: '....x.....x.', caja: '....o.....o.', bordona: ZB + 'g2:8 b2:4 | f#2:8 a2:4 | e2:6 a2:6 | d3:12', rasg: ZA + ZR('g2', '_') + ZR('d3', '_') + 'e2:6, a2:2_, a2:4_, | d3:12_,',
      punteo: Z2, puntb: 'd4:6 f#4:2 d4:4 | f#4:2 d4:6 b3:4 | b3:6 e4:2 g4:4 | a4:2 g4:6 e4:4 | g4:6 b4:2 d5:4 | a4:2 f#4:6 f#4:4 | e4:4 g4:2 e4:4 g4:2 | f#4:12', charango: '.:84 | d5:2, f#5, a5, f#5, d5, a4,' },
    // se nubla: si menor, canta la quena
    C: { c: 8, viento: 'c4:96', bombo: 'X.....x.x...|X.........x.', aro: '....x.....x.', caja: '....o...o...', bordona: 'b2:8 f#2:4 | b2:8 f#2:4 | e2:8 b2:4 | e2:8 b2:4 | f#2:8 c#3:4 | f#2:8 a#2:4 | b2:8 f#2:4 | a2:4 b2 c#3', rasg: ZR('b2') + ZR('b2') + ZR('e2') + ZR('e2') + ZR('f#2', '_') + ZR('f#2', '_') + ZR('b2') + ZR('a2', '_'),
      quena: 'f#5:8! e5:2 d5 | d5:2 b4:10 | g5:8! f#5:2 e5 | e5:2 b4:10 | c#5:6! e5:2 a#4:4 | c#5:2 f#4:10 | d5:6! c#5:2 b4:4 | a4:4 b4 c#5', violin: 'd5:24, b4:24, a#4:24, b4:12, a4:12,', punteo: '.:12 | .:4 f#4:2, b4, d5, b4, | .:12 | .:4 g4:2, b4, e5, b4, | .:12 | .:4 a#4:2, c#5, f#5, c#5, | .:12 | .:12' },
    D: { de: 'B', quena: Z2, violin: 'd5:12, d5:12, b4:12, c#5:12, b4:12, a4:12, b4:6, a4:6, a4:12,', punteo: 'd4:6 f#4:2 d4:4 | f#4:2 d4:6 b3:4 | b3:6 e4:2 g4:4 | a4:2 g4:6 e4:4 | g4:6 b4:2 d5:4 | a4:2 f#4:6 f#4:4 | e4:4 g4:2 e4:4 g4:2 | f#4:12', puntb: '.:96', charango: 'f#4:2, a4, d5, a4, f#4, a4, | f#4:2, b4, d5, b4, f#4, b4, | g4:2, b4, e5, b4, g4, b4, | e4:2, a4, c#5, a4, e4, a4, | g4:2, b4, d5, b4, g4, b4, | f#4:2, a4, d5, a4, f#4, a4, | g4:2, b4, e5, c#5, a4, e4, | d5:2, f#5, a5, f#5, d5, a4,' },
    // sale el sol: sube hasta la quinta y se queda en re
    E: { c: 8, viento: 'c4:96', grillos: '.:72 c4:24,', bombo: 'X.....x.x...|X.....x.x...|X.....x.x...|X.....x.x...|X.....x.x...|X.....X.....|X...........|............', aro: '....x.....x.|....x.....x.|....x.....x.|....x.....x.|....x.....x.|....x.......|............|............', caja: '....o.....o.', bordona: 'g2:8 d3:4 | a2:8 e2:4 | f#2:8 c#3:4 | b2:8 f#2:4 | g2:8 b2:4 | a2:8 c#3:4 | d3:12 | .:12',
      rasg: ZR('g2', '_') + ZR('a2', '_') + ZR('f#2') + ZR('b2') + ZR('g2', '_') + ZR('a2', '_') + 'd3:12_, | .:12', quena: 'b4:6! d5:2 g5:4 | a5:2 e5:6 c#5:4 | a4:6! c#5:2 f#5:4 | f#5:2 d5:6 b4:4 | b4:4! d5 g5 | f#5:2 e5:6 c#5:4 | d5:12 | .:12', punteo: 'g4:6! b4:2 d5:4 | e5:2 c#5:6 a4:4 | f#4:6! a4:2 c#5:4 | d5:2 b4:6 f#4:4 | g4:4! b4 d5 | d5:2 c#5:6 a4:4 | d3:2 a3 d4 f#4 a4 d5 | .:12',
      violin: 'g4:12 e4 f#4 f#4 g4 g4 f#4:24', charango: 'g4:2, b4, d5, b4, g4, b4, | e4:2, a4, c#5, a4, e4, a4, | f#4:2, a4, c#5, a4, f#4, a4, | f#4:2, b4, d5, b4, f#4, b4, | g4:2, b4, d5, b4, g4, b4, | e4:2, a4, c#5, a4, e4, a4, | .:24' },
  },
  orden: 'I A B C D E',
};

// ============================================================ 7. Reproductor
// Paneo: StereoPannerNode o, si el navegador no lo trae, dos ganancias
function panear(cx, p) {
  if (cx.createStereoPanner) { const n = cx.createStereoPanner(); n.pan.value = p; return { ent: n, sal: n, n: 1, fija(v, t) { n.pan.setTargetAtTime(v, t, .03); }, suelta() { n.disconnect(); } }; }
  const e = cx.createGain(), a = cx.createGain(), b = cx.createGain(), m = cx.createChannelMerger(2), G = v => (v + 1) * Math.PI / 4;
  a.gain.value = cos(G(p)); b.gain.value = sin(G(p)); e.connect(a); e.connect(b); a.connect(m, 0, 0); b.connect(m, 0, 1);
  return { ent: e, sal: m, n: 4, fija(v, t) { a.gain.setTargetAtTime(cos(G(v)), t, .03); b.gain.setTargetAtTime(sin(G(v)), t, .03); }, suelta() { e.disconnect(); a.disconnect(); b.disconnect(); m.disconnect(); } };
}
const MAXV = 26, MAXL = 9, NIVFX = .82, NIVMU = .44;
let cx = null, busFx = null, busMu = null, mus = null, reloj = 0, vuelta = 0;
let volFx = 1, volMu = 1, pista = null, fuerza = 0, quiere = false, pausado = false, oculto = false, roto = false;
let tRes = -1e9, relojAnt = -1, relojMs = 0, trabas = 0, oyentes = false, sigId = 1;
let lx = 0, ly = 0, la = 0;                                       // quien escucha
const voces = [], lazos = {}, ultimo = {}, turno = {}, avisados = {};
const avisa = nom => { if (!avisados[nom]) { avisados[nom] = 1; if (typeof console !== 'undefined') console.warn('Snd: no existe el sonido "' + nom + '"'); } };

// Salida: efectos + música -> compresor suave -> tope redondeado (nunca pasa de 0,97)
const TOPEC = (() => { const c = new Float32Array(4097); for (let i = 0; i < 4097; i++) { const x = (i / 2048 - 1) * 2, m = abs(x); c[i] = m < .72 ? x : (x < 0 ? -1 : 1) * (.72 + .25 * Math.tanh((m - .72) / .25)); } return c; })();
function mesa(c, destino) {
  const fx = c.createGain(), mu = c.createGain(), k = c.createDynamicsCompressor(), g = c.createGain(), w = c.createWaveShaper();
  k.threshold.value = -14; k.knee.value = 10; k.ratio.value = 4; k.attack.value = .003; k.release.value = .16;
  g.gain.value = .5 / 1.627; w.curve = TOPEC;                       // 1,627: lo que el compresor levanta solo
  fx.gain.value = volFx * volFx * NIVFX; mu.gain.value = volMu * volMu * NIVMU;
  fx.connect(k); mu.connect(k); k.connect(g); g.connect(w); w.connect(destino); return { fx, mu };
}
function armar() {
  const AC = typeof window !== 'undefined' && (window.AudioContext || window.webkitAudioContext); if (!AC) return;
  try { cx = new AC({ latencyHint: 'interactive' }); } catch (e) { try { cx = new AC(); } catch (e2) { cx = null; return; } }
  const m = mesa(cx, cx.destination); busFx = m.fx; busMu = m.mu; mus = Musica(cx, busMu); mus.intensidad(fuerza); roto = false; trabas = 0; relojAnt = -1;
  if (!hayAB) for (const k in BANCO) BANCO[k] = BANCO[k].map(guarda);
  cx.onstatechange = () => { if (cx && cx.state !== 'running' && cx.state !== 'closed') despierta(); };
  try { const s = cx.createBufferSource(); s.buffer = cx.createBuffer(1, 1, SR); s.connect(cx.destination); s.start(0); } catch (e) { /* solo destraba iOS */ }
  if (!oyentes && typeof document !== 'undefined') {
    oyentes = true; const toque = () => { if (!quiere) return; if (roto) rehacer(); else if (cx && cx.state !== 'running') despierta(); };
    for (const ev of ['touchend', 'pointerup', 'mousedown', 'keydown']) document.addEventListener(ev, toque, { passive: true, capture: true });
    const ver = () => { oculto = !!document.hidden; if (!cx) return; if (oculto) duerme(); else despierta(); };
    document.addEventListener('visibilitychange', ver);
    window.addEventListener('pagehide', () => { oculto = true; duerme(); }); window.addEventListener('pageshow', ver); window.addEventListener('focus', ver);
  }
  if (!reloj) reloj = setInterval(pulsar, CADA);
}
// iOS puede dejar el contexto en "interrupted" (una llamada, Siri): se reintenta al volver y en cada toque
function despierta() {
  if (!cx || !quiere || pausado || oculto || cx.state === 'running' || cx.state === 'closed') return;
  if (ahora() - tRes < 60) return; tRes = ahora();
  try { const p = cx.resume(); if (p && p.catch) p.catch(() => {}); } catch (e) { /* se reintenta en el próximo toque */ }
}
function duerme() { if (cx && cx.state === 'running') try { const p = cx.suspend(); if (p && p.catch) p.catch(() => {}); } catch (e) { /* nada */ } }
// Contexto muerto (dice que corre y el tiempo no avanza): se arma uno nuevo y se retoma todo
function rehacer() {
  const viejo = cx; for (const v of voces) v.fin = 0; voces.length = 0; for (const k in lazos) lazos[k].v = null;
  try { viejo.onstatechange = null; viejo.close(); } catch (e) { /* nada */ }
  cx = null; mus = null; armar(); despierta();
}
const corre = () => cx && (cx.state === 'running' || ahora() - tRes < 700 && !pausado && !oculto);

// Volumen, lado y agudos según dónde está el sonido respecto de quien escucha
const ES = { g: 1, p: 0, f: 10500 };
function espacio(x, y) {
  const dx = x - lx, dy = y - ly, d = hypot(dx, dy), u = min(1, max(0, (d - 160) / 1340)), cerca = min(1, d / 120);
  ES.g = (1 - u) * (1 - u) * 1.2; ES.p = 0; ES.f = 10500 * pow(.24, u);
  if (d > 1) { const r = atan2(dy, dx) - la, c = cos(r); ES.p = -sin(r) * .85 * cerca; if (c < 0) ES.f *= 1 + .72 * c * cerca; }
  return ES;
}
function saca(v) { const i = voces.indexOf(v); if (i >= 0) voces.splice(i, 1); try { v.s.disconnect(); v.g.disconnect(); if (v.f) v.f.disconnect(); if (v.p) v.p.suelta(); } catch (e) { /* ya estaba suelta */ } }
function corta(v, seg) {
  if (v.muere) return; v.muere = true; const t = cx.currentTime; v.g.gain.cancelScheduledValues(t); v.g.gain.setTargetAtTime(0, t, seg / 4);
  try { v.s.stop(t + seg * 1.25); } catch (e) { /* ya terminó */ } v.fin = t + seg * 1.25;
}
const vivas = () => { let n = 0; for (const v of voces) if (!v.muere) n++; return n; };
function enciende(nom, x, y, esp, vol, rate, lazo, ui) {
  const d = FX[nom], bs = BANCO[nom], t = cx.currentTime, E = esp ? espacio(x, y) : null, gan = vol * (E ? E.g : 1);
  if (vivas() >= MAXV) {                                          // lleno: sale la más vieja y más baja
    let peor = null, m = 1e9; for (const v of voces) if (!v.muere) { const resta = v.lazo ? 1 : max(0, 1 - (t - v.t0) / v.dur), q = v.gan * (.25 + .75 * resta) + (v.ui ? 1 : 0); if (q < m) { m = q; peor = v; } }
    if (!peor || m > gan * 1.5) return null; corta(peor, .01);
  }
  const n = bs.length; let i = 0; if (n > 1) { i = ((turno[nom] || 0) + 1 + (Math.random() * (n - 1) | 0)) % n; turno[nom] = i; }     // nunca dos veces la misma variante
  const s = cx.createBufferSource(), g = cx.createGain(), r = rate * (ui ? 1 : 1 + (Math.random() * 2 - 1) * d.r); s.buffer = bs[i]; s.playbackRate.value = r;
  const v = { id: sigId++, nom, s, g, f: null, p: null, x, y, esp, vol, gan, t0: t, dur: bs[i].duration / r, fin: lazo ? 1e9 : t + bs[i].duration / r, lazo, ui, muere: false, fc: 0, pan: 0 };
  if (E) { v.f = cx.createBiquadFilter(); v.f.type = 'lowpass'; v.f.Q.value = .5; v.f.frequency.value = v.fc = E.f; v.p = panear(cx, v.pan = E.p); s.connect(v.f); v.f.connect(g); g.connect(v.p.ent); v.p.sal.connect(busFx); }
  else { s.connect(g); g.connect(busFx); }
  if (lazo) { s.loop = true; g.gain.setValueAtTime(0, t); g.gain.setTargetAtTime(gan, t, .09); s.start(t, Math.random() * bs[i].duration * .98); }
  else if (d.l || d.lz) { g.gain.setValueAtTime(0, t); g.gain.linearRampToValueAtTime(gan, t + .012); g.gain.setTargetAtTime(0, v.fin - .3, .07); s.start(t); }      // un continuo tocado suelto entra y sale suave
  else { g.gain.value = gan; s.start(t); }
  s.onended = () => saca(v); voces.push(v); return v;
}
function play(nom, o) {
  o = o || NADA; if (!FX[nom]) { avisa(nom); return 0; }
  if (!BANCO[nom]) { apura(nom); return 0; }
  if (!corre()) return 0;
  const h = ahora(), vol = o.vol === undefined ? 1 : +o.vol || 0, esp = o.x !== undefined && o.y !== undefined && !o.ui; if (h - (ultimo[nom] || -1e9) < 25) return 0;
  const gan = vol * (esp ? espacio(o.x, o.y).g : 1); if (!(gan > .004)) return 0;
  let n = 0, vieja = null; for (const v of voces) if (v.nom === nom && !v.muere && !v.lazo) { n++; if (!vieja || v.t0 < vieja.t0) vieja = v; }
  if (n >= 4) { if (vieja.gan > gan * 2.5) return 0; corta(vieja, .012); }
  const v = enciende(nom, o.x, o.y, esp, vol, +o.rate || 1, false, !!o.ui); if (!v) return 0;
  ultimo[nom] = h; return v.id;
}
function stop(id) { if (!id || !cx) return; for (const v of voces) if (v.id === id) { corta(v, .03); return; } }

function loop(clave, nom, x, y, vol) {
  if (!FX[nom]) { avisa(nom); return; }
  let l = lazos[clave]; if (!l) l = lazos[clave] = { v: null };
  if (l.nom !== nom && l.v) { corta(l.v, .15); l.v = null; }
  l.nom = nom; l.x = x; l.y = y; l.esp = x !== undefined && x !== null && y !== undefined && y !== null; l.vol = vol === undefined ? 1 : +vol || 0;
}
function unloop(clave) { const l = lazos[clave]; if (!l) return; if (l.v && cx) corta(l.v, .3); delete lazos[clave]; }
function unloopAll() { for (const k in lazos) unloop(k); }
// Suenan los lazos más fuertes (hasta 9, tres por sonido); los lejanos no gastan voces
function atiende() {
  const t = cx.currentTime, L = [];
  for (const k in lazos) { const l = lazos[k]; l.q = l.vol * (l.esp ? espacio(l.x, l.y).g : 1); if (l.v && l.v.muere) l.v = null; if (l.q > .006 && BANCO[l.nom]) L.push(l); else if (l.v) { corta(l.v, .3); l.v = null; } }
  L.sort((a, b) => b.q * (b.v ? 1.25 : 1) - a.q * (a.v ? 1.25 : 1)); const cuenta = {}; let n = 0;
  for (const l of L) {
    const c = cuenta[l.nom] = (cuenta[l.nom] || 0) + 1;
    if (n >= MAXL || c > 3) { if (l.v) { corta(l.v, .3); l.v = null; } continue; }
    n++; if (!l.v) l.v = enciende(l.nom, l.x, l.y, l.esp, l.vol, 1, true, false); else { l.v.x = l.x; l.v.y = l.y; l.v.vol = l.vol; }
  }
  for (const v of voces) {
    if (v.muere || !v.lazo && (!v.esp || v.fin - t < .08)) continue;
    let q = v.vol; if (v.esp) { const E = espacio(v.x, v.y); q *= E.g; if (abs(E.p - v.pan) > .015) v.p.fija(v.pan = E.p, t); if (abs(E.f - v.fc) > v.fc * .04) { v.fc = E.f; v.f.frequency.setTargetAtTime(E.f, t, .04); } }
    if (abs(q - v.gan) > .004 + v.gan * .02) { v.gan = q; v.g.gain.setTargetAtTime(q, t, v.lazo ? .07 : .03); }
  }
}
// Cada 25 ms: música por adelantado, lazos, y vigilancia del contexto
function pulsar() {
  if (!cx || pausado || oculto) return;
  if (!listo) prepare(6);                                         // si la carga quedó por la mitad, se termina acá
  const h = ahora();
  if (cx.state !== 'running') { if (quiere && h - tRes > 1500) despierta(); return; }
  if (cx.currentTime !== relojAnt) { relojAnt = cx.currentTime; relojMs = h; trabas = 0; }
  else if (h - relojMs > 1200) { relojMs = h; if (++trabas > 2) roto = true; else { try { const p = cx.suspend(); if (p && p.then) p.then(() => { tRes = -1e9; despierta(); }, () => {}); } catch (e) { roto = true; } } return; }
  const quiero = volMu > 0 && listo ? pista : null;
  if (mus.nombre !== quiero && (mus.nombre || quiero)) mus.tocar(quiero);
  mus.tick(); if (++vuelta & 1) atiende();
}

function init() { quiere = true; if (typeof document !== 'undefined') oculto = !!document.hidden; if (roto && cx) rehacer(); if (!cx) armar(); tRes = -1e9; despierta(); }
function music(p) { p = p || null; if (p && !PISTAS[p]) { avisa(p); return; } pista = p; }
function setVol(o) {
  o = o || NADA; if (o.sfx !== undefined) volFx = min(1, max(0, +o.sfx || 0)); if (o.music !== undefined) volMu = min(1, max(0, +o.music || 0));
  if (cx) { const t = cx.currentTime; busFx.gain.setTargetAtTime(volFx * volFx * NIVFX, t, .02); busMu.gain.setTargetAtTime(volMu * volMu * NIVMU, t, .03); }
}

encola(FX, ['ui_ok', 'ui_mover', 'ui_no'].concat(Object.keys(FX).filter(n => !/^ui_/.test(n)))); encola(INS, Object.keys(INS));
return {
  prepare, init, play, stop, loop, unloop, unloopAll, music, setVol,
  listener(x, y, ang) { lx = +x || 0; ly = +y || 0; la = +ang || 0; },
  intensity(v) { fuerza = min(1, max(0, +v || 0)); if (mus) mus.intensidad(fuerza); },
  suspend() { pausado = true; duerme(); },
  resume() { pausado = false; tRes = -1e9; despierta(); },
  names: Object.keys(FX), get ready() { return listo; },
  _int: { FX, INS, PISTAS, BANCO, TIEMPO, PASO, SR, muestras, compila, leer, nota, Musica, mesa, voces, lazos, vivas, espacio, get cx() { return cx; }, get mus() { return mus; }, get roto() { return roto; } },     // solo para las pruebas
};

})();
