// ---------- constructor y compilador de mapas ----------
// Los niveles se dibujan por capas: cada forma tapa a las anteriores. El compilador corta todos los bordes,
// arma las caras, les asigna el sector de la forma mas nueva que las cubre y deja lineas y triangulos.
const NIVELES = [];
function NIVEL(def) { NIVELES.push(def); return def; }

class Mapa {
  constructor() { this.formas = []; this.bordes = []; this.cosas = []; this.calcos = []; this.zonas = []; this.palancas = []; this.sonidos = []; this.alMorirs = []; this.def = { f: 0, c: 128, ft: 'CEMENTO', ct: 'TECHO_H', w: 'LADRILLO', l: 144 }; this.ini = { x: 0, y: 0, ang: 0 }; this.avisos = []; }
  // figuras
  rect(x, y, w, h) { return [[x, y], [x + w, y], [x + w, y + h], [x, y + h]]; }
  ngon(cx, cy, r, n = 8, giro = 0, ry = r) { const p = []; for (let i = 0; i < n; i++) { const a = rad(giro) + i * TAU / n; p.push([Math.round(cx + Math.cos(a) * r), Math.round(cy + Math.sin(a) * ry)]); } return p; }
  base(p) { this.def = { ...this.def, ...p }; return this; }
  // sectores
  sec(id, pts, p = {}) { const s = { id, pts: pts.map(q => [q[0], q[1]]), ...this.def, ...p }; this.formas.push(s); return s; }
  hueco(pts) { this.formas.push({ id: '#', pts, vacio: true }); }
  puerta(id, pts, p = {}) { const s = this.sec(id, pts, { ...p, f: p.f ?? this.def.f, ft: p.ft || this.def.ft, ct: p.ct || 'HIERRO', wu: p.tex || 'PUERTA_M', w: p.jamba || 'JAMBA' }); s.c = s.f; s.puerta = { llave: p.llave || '', vel: p.vel || 170, espera: p.espera ?? 4, alto: p.alto || 0, modo: p.modo || 'uso' }; return s; }
  montacargas(id, pts, p = {}) { const a = p.abajo ?? 0, b = p.arriba ?? 128; const s = this.sec(id, pts, { ft: 'TRAMPILLA', ...p, f: p.inicia === 'arriba' ? b : a }); s.monta = { abajo: a, arriba: b, vel: p.vel || 140, espera: p.espera ?? 2.5, modo: p.modo || 'piso' }; s.wl = p.wl || 'HIERRO'; return s; }
  prensa(id, pts, p = {}) { const s = this.sec(id, pts, { ct: 'HIERRO_R', wu: 'HIERRO_R', ...p, dmg: 0, c: p.arriba ?? 128 }); s.prensa = { abajo: p.abajo ?? s.f + 8, arriba: p.arriba ?? 128, vel: p.vel || 90, dmg: p.dmg || 20, modo: p.modo || 'ciclo', pausa: p.pausa ?? 0.8 }; return s; }
  // losa elevada sobre lo que haya abajo: puente, pasarela, mesa, repisa
  puente(id, pts, p = {}) { const s = { id, pts, puente: true, alto: p.alto ?? 64, grosor: p.grosor ?? 8, ft: p.ft || 'REJILLA', ct: p.ct || 'HIERRO', tex: p.tex || 'HIERRO', l: p.l }; this.formas.push(s); return s; }
  // n escalones desde (x,y) hacia dir ('e','o','n','s'); ancho transversal, huella y alzada
  escalera(id, x, y, dir, n, p = {}) { const w = p.ancho || 128, h = p.huella || 32, z0 = p.z0 ?? this.def.f, dz = p.dz ?? 16; for (let i = 0; i < n; i++) { const o = i * h; const r = dir === 'e' ? this.rect(x + o, y, h, w) : dir === 'o' ? this.rect(x - o - h, y, h, w) : dir === 'n' ? this.rect(x, y + o, w, h) : this.rect(x, y - o - h, w, h); this.sec(id + i, r, { wl: 'ESCALON_P', ...p, f: z0 + dz * (i + 1) }); } }
  linea(a, b, p = {}) { this.bordes.push({ a, b, malla: { tex: p.tex || 'REJA', alto: p.alto || 64, z: p.z || 0, pasa: !!p.pasa, bala: p.bala !== false, ve: p.ve !== false } }); }
  pared(a, b, p) { this.bordes.push({ a, b, tex: p.tex, fit: p.fit }); }
  // objetos
  inicio(x, y, ang = 0) { this.ini = { x, y, ang: rad(ang) }; }
  cosa(tipo, x, y, p = {}) { this.cosas.push({ tipo, x, y, ...p, ang: rad(p.ang || 0) }); }
  calco(tex, x, y, ang, p = {}) { this.calcos.push({ tex, x, y, ang: rad(ang), z: p.z ?? 48, piso: false, esc: p.esc || 1 }); }
  mancha(tex, x, y, p = {}) { this.calcos.push({ tex, x, y, ang: rad(p.ang || 0), z: 0, piso: true, esc: p.esc || 1 }); }
  palanca(id, x, y, ang, p = {}) { this.palancas.push({ id, x, y, ang: rad(ang), z: p.z ?? 40, tex: p.tex || 'd_palanca', accion: p.accion || [], llave: p.llave || '', unaVez: p.unaVez !== false, tiro: !!p.tiro, vuelve: p.vuelve || 0 }); }
  zona(pts, p = {}) { this.zonas.push({ pts, accion: p.accion || [], unaVez: p.unaVez !== false, si: p.si || '' }); }
  // cuando caen todos los enemigos de un grupo
  alMorir(grupo, accion) { this.alMorirs.push({ grupo, accion }); }
  sonido(nombre, x, y, vol = 1) { this.sonidos.push({ nombre, x, y, vol }); }
}

const enPoli = (pts, x, y) => { let c = false; for (let i = 0, j = pts.length - 1; i < pts.length; j = i++) { const a = pts[i], b = pts[j]; if ((a[1] > y) !== (b[1] > y) && x < (b[0] - a[0]) * (y - a[1]) / (b[1] - a[1]) + a[0]) c = !c; } return c; };

// triangula un contorno (antihorario) con huecos (horarios). V: vertices [x,y]. Devuelve indices.
function triangular(V, outer, holes) {
  let ring = outer.slice();
  const area2 = (a, b, c) => (V[b][0] - V[a][0]) * (V[c][1] - V[a][1]) - (V[b][1] - V[a][1]) * (V[c][0] - V[a][0]);
  const cruza = (a, b, c, d) => { if (a === c || a === d || b === c || b === d) return false; const o1 = area2(a, b, c), o2 = area2(a, b, d), o3 = area2(c, d, a), o4 = area2(c, d, b); return ((o1 > 1e-7 && o2 < -1e-7) || (o1 < -1e-7 && o2 > 1e-7)) && ((o3 > 1e-7 && o4 < -1e-7) || (o3 < -1e-7 && o4 > 1e-7)); };
  const sobre = (a, b, p) => { if (p === a || p === b) return false; if (Math.abs(area2(a, b, p)) > 1e-6) return false; const dx = V[b][0] - V[a][0], dy = V[b][1] - V[a][1], t = ((V[p][0] - V[a][0]) * dx + (V[p][1] - V[a][1]) * dy) / (dx * dx + dy * dy); return t > 1e-9 && t < 1 - 1e-9; };
  // une cada hueco con un puente visible
  const hs = holes.slice().sort((a, b) => Math.max(...b.map(i => V[i][0])) - Math.max(...a.map(i => V[i][0])));
  for (const h of hs) {
    let best = null, bd = Infinity; const todos = [ring, ...hs.filter(q => q !== h)];
    for (let i = 0; i < h.length; i++) for (let j = 0; j < ring.length; j++) { const d = (V[h[i]][0] - V[ring[j]][0]) ** 2 + (V[h[i]][1] - V[ring[j]][1]) ** 2; if (d >= bd) continue; let ok = true;
      for (const r of [ring, ...hs]) { for (let k = 0; k < r.length && ok; k++) { const c = r[k], e = r[(k + 1) % r.length]; if (cruza(h[i], ring[j], c, e) || sobre(h[i], ring[j], c)) ok = false; } if (!ok) break; }
      // el puente tiene que salir hacia adentro del contorno
      if (ok) { const n = ring.length, p = ring[(j + n - 1) % n], q = ring[j], s = ring[(j + 1) % n], t = h[i]; const conv = area2(p, q, s) >= 0; const a = area2(p, q, t) > 0, b = area2(q, s, t) > 0; if (conv ? !(a && b) : !(a || b)) ok = false; }
      if (ok) { bd = d; best = [i, j]; } }
    if (!best) { best = [0, 0]; }
    const [i, j] = best; ring = [...ring.slice(0, j + 1), ...h.slice(i), ...h.slice(0, i + 1), ...ring.slice(j)];
  }
  const out = []; const R = ring.slice(); let guard = R.length * R.length + 10;
  while (R.length > 3 && guard-- > 0) {
    let hecho = false, mejor = -1, mq = -1;
    for (let i = 0; i < R.length; i++) {
      const n = R.length, a = R[(i + n - 1) % n], b = R[i], c = R[(i + 1) % n], A = area2(a, b, c); if (a === c) { mejor = i; mq = 9; break; } if (A <= 1e-7) continue; let ok = true;
      for (let k = 0; k < n && ok; k++) { const p = R[k]; if (p === a || p === b || p === c) continue; const u = area2(a, b, p), v = area2(b, c, p), w = area2(c, a, p); if (u >= -1e-7 && v >= -1e-7 && w >= -1e-7) ok = false; }
      if (!ok) continue; const l = Math.max((V[a][0] - V[c][0]) ** 2 + (V[a][1] - V[c][1]) ** 2, (V[a][0] - V[b][0]) ** 2 + (V[a][1] - V[b][1]) ** 2, (V[c][0] - V[b][0]) ** 2 + (V[c][1] - V[b][1]) ** 2), q = A / l; if (q > mq) { mq = q; mejor = i; }
    }
    if (mejor < 0) { for (let i = 0; i < R.length; i++) { const n = R.length; if (Math.abs(area2(R[(i + n - 1) % n], R[i], R[(i + 1) % n])) <= 1e-7) { mejor = i; break; } } if (mejor < 0) break; }
    const n = R.length, a = R[(mejor + n - 1) % n], b = R[mejor], c = R[(mejor + 1) % n]; if (area2(a, b, c) > 1e-7) out.push(a, b, c); R.splice(mejor, 1); hecho = true; if (!hecho) break;
  }
  if (R.length === 3 && area2(R[0], R[1], R[2]) > 1e-7) out.push(R[0], R[1], R[2]);
  return out;
}

function compilarMapa(M) {
  const Q = 8, sn = v => Math.round(v * Q) / Q, avisos = M.avisos;
  // 1. segmentos
  let S = [];
  const add = (a, b, ov) => { const x1 = sn(a[0]), y1 = sn(a[1]), x2 = sn(b[0]), y2 = sn(b[1]); if (x1 !== x2 || y1 !== y2) S.push([x1, y1, x2, y2, ov]); };
  for (const f of M.formas) for (let i = 0; i < f.pts.length; i++) add(f.pts[i], f.pts[(i + 1) % f.pts.length], -1);
  M.bordes.forEach((b, i) => { if (b.malla) add(b.a, b.b, i); });
  // 2. cortes
  for (let pasada = 0; pasada < 3; pasada++) {
    const n = S.length, cor = S.map(() => null); let hubo = false;
    const pon = (i, x, y) => { const s = S[i]; if ((x === s[0] && y === s[1]) || (x === s[2] && y === s[3])) return; (cor[i] || (cor[i] = [])).push([x, y]); hubo = true; };
    const enSeg = (s, x, y) => { const dx = s[2] - s[0], dy = s[3] - s[1], L2 = dx * dx + dy * dy, t = ((x - s[0]) * dx + (y - s[1]) * dy) / L2; if (t <= 0 || t >= 1) return false; const ex = s[0] + dx * t - x, ey = s[1] + dy * t - y; return ex * ex + ey * ey < 0.012; };
    const bb = S.map(s => [Math.min(s[0], s[2]), Math.min(s[1], s[3]), Math.max(s[0], s[2]), Math.max(s[1], s[3])]);
    const ord = S.map((_, i) => i).sort((a, b) => bb[a][0] - bb[b][0]);
    for (let u = 0; u < n; u++) { const i = ord[u], a = S[i], A = bb[i]; for (let v = u + 1; v < n; v++) { const j = ord[v], B = bb[j]; if (B[0] > A[2] + 0.2) break; if (B[1] > A[3] + 0.2 || B[3] < A[1] - 0.2) continue; const b = S[j]; let toca = false;
      if (enSeg(a, b[0], b[1])) { pon(i, b[0], b[1]); toca = true; } if (enSeg(a, b[2], b[3])) { pon(i, b[2], b[3]); toca = true; } if (enSeg(b, a[0], a[1])) { pon(j, a[0], a[1]); toca = true; } if (enSeg(b, a[2], a[3])) { pon(j, a[2], a[3]); toca = true; }
      if (toca) continue; const dx1 = a[2] - a[0], dy1 = a[3] - a[1], dx2 = b[2] - b[0], dy2 = b[3] - b[1], D = dx1 * dy2 - dy1 * dx2; if (Math.abs(D) < 1e-9) continue; const t = ((b[0] - a[0]) * dy2 - (b[1] - a[1]) * dx2) / D, w = ((b[0] - a[0]) * dy1 - (b[1] - a[1]) * dx1) / D;
      if (t > 1e-9 && t < 1 - 1e-9 && w > 1e-9 && w < 1 - 1e-9) { const x = sn(a[0] + dx1 * t), y = sn(a[1] + dy1 * t); pon(i, x, y); pon(j, x, y); } } }
    if (!hubo) break;
    const N = []; for (let i = 0; i < n; i++) { const s = S[i], c = cor[i]; if (!c) { N.push(s); continue; } const dx = s[2] - s[0], dy = s[3] - s[1]; c.sort((p, q) => (p[0] * dx + p[1] * dy) - (q[0] * dx + q[1] * dy)); let px = s[0], py = s[1]; for (const [x, y] of [...c, [s[2], s[3]]]) { if (x !== px || y !== py) N.push([px, py, x, y, s[4]]); px = x; py = y; } } S = N;
  }
  // 3. vertices y aristas unicas
  const V = [], vk = new Map(), vid = (x, y) => { const k = x + ',' + y; let i = vk.get(k); if (i === undefined) { i = V.length; V.push([x, y]); vk.set(k, i); } return i; };
  const E = [], ek = new Map(); for (const s of S) { const a = vid(s[0], s[1]), b = vid(s[2], s[3]); if (a === b) continue; const k = a < b ? a + '_' + b : b + '_' + a; let e = ek.get(k); if (!e) { e = { a: Math.min(a, b), b: Math.max(a, b), ov: -1 }; ek.set(k, e); E.push(e); } if (s[4] >= 0) e.ov = s[4]; }
  // 4. medias aristas y caras
  const H = []; E.forEach((e, i) => { H.push({ a: e.a, b: e.b, e: i }); H.push({ a: e.b, b: e.a, e: i }); });
  const sal = V.map(() => []); H.forEach((h, i) => { h.an = Math.atan2(V[h.b][1] - V[h.a][1], V[h.b][0] - V[h.a][0]); sal[h.a].push(i); }); for (const l of sal) l.sort((p, q) => H[p].an - H[q].an);
  const posEn = new Int32Array(H.length); for (const l of sal) l.forEach((h, i) => { posEn[h] = i; });
  const sig = i => { const t = i ^ 1, l = sal[H[t].a]; return l[(posEn[t] + l.length - 1) % l.length]; };
  const uf = V.map((_, i) => i), raiz = i => { while (uf[i] !== i) i = uf[i] = uf[uf[i]]; return i; }; for (const e of E) uf[raiz(e.a)] = raiz(e.b);
  const vis = new Uint8Array(H.length), lazos = [];
  for (let i = 0; i < H.length; i++) { if (vis[i]) continue; const vs = [], hs = []; let j = i, ar = 0; do { vis[j] = 1; vs.push(H[j].a); hs.push(j); const p = V[H[j].a], q = V[H[j].b]; ar += p[0] * q[1] - q[0] * p[1]; j = sig(j); } while (j !== i); lazos.push({ vs, hs, ar: ar / 2, comp: raiz(vs[0]), holes: [] }); }
  const pos = lazos.filter(l => l.ar > 1e-6), neg = lazos.filter(l => l.ar <= 1e-6); pos.forEach(l => { l.p = l.vs.map(i => V[i]); l.bx = [Math.min(...l.p.map(q => q[0])), Math.min(...l.p.map(q => q[1])), Math.max(...l.p.map(q => q[0])), Math.max(...l.p.map(q => q[1]))]; });
  for (const l of neg) { const p = V[l.vs[0]]; let m = null; for (const o of pos) { if (o.comp === l.comp || (m && o.ar >= m.ar)) continue; if (p[0] < o.bx[0] || p[0] > o.bx[2] || p[1] < o.bx[1] || p[1] > o.bx[3]) continue; if (enPoli(o.p, p[0], p[1])) m = o; } l.padre = m; if (m) m.holes.push(l.vs); }
  // 5. sector de cada cara
  const sectores = [], sk = new Map(), formas = M.formas; formas.forEach(f => { f.bb = [Math.min(...f.pts.map(q => q[0])), Math.min(...f.pts.map(q => q[1])), Math.max(...f.pts.map(q => q[0])), Math.max(...f.pts.map(q => q[1]))]; });
  const tris = []; const secDe = new Int32Array(H.length).fill(-1);
  for (const l of pos) {
    const t = triangular(V, l.vs, l.holes); if (!t.length) continue; let ba = 0, cx = 0, cy = 0; for (let i = 0; i < t.length; i += 3) { const a = V[t[i]], b = V[t[i + 1]], c = V[t[i + 2]], A = Math.abs((b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])); if (A > ba) { ba = A; cx = (a[0] + b[0] + c[0]) / 3; cy = (a[1] + b[1] + c[1]) / 3; } }
    let base = -1; const pu = []; for (let i = formas.length - 1; i >= 0; i--) { const f = formas[i]; if (cx < f.bb[0] || cx > f.bb[2] || cy < f.bb[1] || cy > f.bb[3] || !enPoli(f.pts, cx, cy)) continue; if (f.puente) { pu.push(i); continue; } base = i; break; }
    if (base < 0 || formas[base].vacio) continue; const k = base + '|' + pu.join('|'); let s = sk.get(k);
    if (s === undefined) { s = sectores.length; sk.set(k, s); const f = formas[base]; sectores.push({ ...f, forma: base, losas: pu.map(i => { const p = formas[i]; return { b: p.alto - p.grosor, t: p.alto, ft: p.ft, ct: p.ct, tex: p.tex }; }).sort((a, b) => a.b - b.b) }); if (pu.length && formas[pu[0]].l !== undefined) sectores[s].l = formas[pu[0]].l; }
    for (let i = 0; i < t.length; i += 3) tris.push({ s, a: t[i], b: t[i + 1], c: t[i + 2] }); for (const h of l.hs) secDe[h] = s; l.sec = s;
  }
  for (const l of neg) if (l.padre && l.padre.sec !== undefined) for (const h of l.hs) secDe[h] = l.padre.sec;
  // 6. lineas. El frente es el lado izquierdo de 1->2
  const lineas = []; const pars = M.bordes.filter(b => !b.malla);
  E.forEach((e, i) => { let f = secDe[i * 2], b = secDe[i * 2 + 1], a1 = e.a, a2 = e.b; if (f < 0 && b < 0) return; const ov = e.ov >= 0 ? M.bordes[e.ov] : null; if (f === b && !ov) return; if (f < 0) { f = b; b = -1; a1 = e.b; a2 = e.a; }
    const p = V[a1], q = V[a2], dx = q[0] - p[0], dy = q[1] - p[1], len = Math.sqrt(dx * dx + dy * dy); const L = { i: lineas.length, a: a1, b2: a2, x1: p[0], y1: p[1], x2: q[0], y2: q[1], dx, dy, len, nx: -dy / len, ny: dx / len, f, b, malla: ov ? ov.malla : null, tex: null };
    for (const r of pars) { const X = r.b[0] - r.a[0], Y = r.b[1] - r.a[1], l2 = X * X + Y * Y; const on = (x, y) => { const t = ((x - r.a[0]) * X + (y - r.a[1]) * Y) / l2; if (t < -0.001 || t > 1.001) return false; return Math.abs((x - r.a[0]) * Y - (y - r.a[1]) * X) / Math.sqrt(l2) < 0.6; }; if (on(p[0], p[1]) && on(q[0], q[1])) { L.tex = r.tex; L.fit = r.fit ? r : null; } }
    lineas.push(L); });
  if (!sectores.length) avisos.push('mapa vacio');
  return { V, tris, lineas, sectores, M };
}
