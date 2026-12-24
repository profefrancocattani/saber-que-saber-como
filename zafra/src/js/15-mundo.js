// ---------- mundo: sectores vivos, choques, rayos, puertas y montacargas ----------
class Mundo {
  constructor(C) {
    this.V = C.V; this.tris = C.tris; this.lineas = C.lineas; this.M = C.M; this.marca = 1; this.t = 0;
    this.sec = C.sectores.map((s, i) => ({ i, id: s.id, tag: s.tag || s.id, f: s.f, c: s.c, f0: s.f, c0: s.c, l: s.l, l0: s.l, fx: s.fx || '', ft: s.ft, ct: s.ct, w: s.w, wl: s.wl || '', wu: s.wu || '', losas: s.losas, cielo: s.ct === 'CIELO', muro: s.muro || 0, techo: s.techo || 0, dmg: s.dmg || 0, liq: !!s.liq, sx: s.sx || 0, sy: s.sy || 0, secreto: !!s.secreto, visto: false, puerta: s.puerta || null, monta: s.monta || null, prensa: s.prensa || null, ext: s.ext || 'LADRILLO', vec: [], lin: [], est: null, fase: i * 0.73 }));
    let x0 = 1e9, y0 = 1e9, x1 = -1e9, y1 = -1e9; for (const [x, y] of this.V) { if (x < x0) x0 = x; if (y < y0) y0 = y; if (x > x1) x1 = x; if (y > y1) y1 = y; }
    this.x0 = x0 - 64; this.y0 = y0 - 64; this.x1 = x1 + 64; this.y1 = y1 + 64;
    // rejilla de lineas (128) y de triangulos (64)
    this.gw = Math.ceil((this.x1 - this.x0) / 128); this.gh = Math.ceil((this.y1 - this.y0) / 128); this.gl = Array.from({ length: this.gw * this.gh }, () => []);
    for (const L of this.lineas) { L.m = 0; const a = this.cel(Math.min(L.x1, L.x2) - 0.5), b = this.cel(Math.max(L.x1, L.x2) + 0.5), c = this.fil(Math.min(L.y1, L.y2) - 0.5), d = this.fil(Math.max(L.y1, L.y2) + 0.5); for (let j = c; j <= d; j++) for (let i = a; i <= b; i++) { if (a !== b && c !== d && !this.segEnCaja(L, this.x0 + i * 128 - 1, this.y0 + j * 128 - 1, 130)) continue; this.gl[j * this.gw + i].push(L); }
      this.sec[L.f].lin.push(L); if (L.b >= 0) { if (L.b !== L.f) { this.sec[L.b].lin.push(L); this.sec[L.f].vec.push(L); this.sec[L.b].vec.push(L); } } }
    this.tw = Math.ceil((this.x1 - this.x0) / 64); this.th = Math.ceil((this.y1 - this.y0) / 64); this.gt = Array.from({ length: this.tw * this.th }, () => []);
    for (const t of this.tris) { const a = this.V[t.a], b = this.V[t.b], c = this.V[t.c]; t.ax = a[0]; t.ay = a[1]; t.bx = b[0]; t.by = b[1]; t.cx = c[0]; t.cy = c[1]; const mx = Math.min(a[0], b[0], c[0]), Mx = Math.max(a[0], b[0], c[0]), my = Math.min(a[1], b[1], c[1]), My = Math.max(a[1], b[1], c[1]);
      for (let j = Math.floor((my - this.y0) / 64); j <= Math.floor((My - this.y0) / 64); j++) for (let i = Math.floor((mx - this.x0) / 64); i <= Math.floor((Mx - this.x0) / 64); i++) if (this.triEnCaja(t, this.x0 + i * 64, this.y0 + j * 64, 64)) this.gt[j * this.tw + i].push(t); }
    for (const s of this.sec) { s.cx = s.cy = s.area = 0; } for (const t of this.tris) { const A = Math.abs((t.bx - t.ax) * (t.cy - t.ay) - (t.by - t.ay) * (t.cx - t.ax)) / 2, s = this.sec[t.s]; s.area += A; s.cx += (t.ax + t.bx + t.cx) / 3 * A; s.cy += (t.ay + t.by + t.cy) / 3 * A; } for (const s of this.sec) if (s.area) { s.cx /= s.area; s.cy /= s.area; }
    this.gf = 0; this.gc = 0; this.hit = { t: 0, tipo: 0, L: null, s: -1, x: 0, y: 0, z: 0, nx: 0, ny: 0, nz: 0 }; this.moviles = []; this.sucios = new Set(); this.cambios = 0; this.hash = new Map(); this.solidos = [];
    // alturas de puertas abiertas y puesta en marcha de prensas y montacargas de ciclo
    for (const s of this.sec) {
      if (s.puerta) { let m = Infinity; for (const L of s.vec) { const o = this.sec[L.f === s.i ? L.b : L.f]; if (o.puerta) continue; m = Math.min(m, o.cielo ? s.f + 128 : o.c - 4); } s.puerta.arriba = Math.min(m === Infinity ? s.f + 120 : m, s.f + (s.puerta.alto || 128)); s.est = { k: 'cerrada', t: 0 }; }
      if (s.monta) { s.est = { k: s.f === s.monta.arriba ? 'arriba' : 'abajo', t: 0 }; if (s.monta.modo === 'ciclo') this.activa(s); }
      if (s.prensa) { s.est = { k: 'arriba', t: 0 }; if (s.prensa.modo === 'ciclo') this.activa(s); }
    }
  }
  cel(x) { return clamp(((x - this.x0) / 128) | 0, 0, this.gw - 1); }
  fil(y) { return clamp(((y - this.y0) / 128) | 0, 0, this.gh - 1); }
  segEnCaja(L, x, y, w) { const s = (px, py) => (L.x2 - L.x1) * (py - L.y1) - (L.y2 - L.y1) * (px - L.x1); const a = s(x, y), b = s(x + w, y), c = s(x, y + w), d = s(x + w, y + w); return !((a > 0 && b > 0 && c > 0 && d > 0) || (a < 0 && b < 0 && c < 0 && d < 0)); }
  triEnCaja(t, x, y, w) { const lado = (ax, ay, bx, by) => { const s = (px, py) => (bx - ax) * (py - ay) - (by - ay) * (px - ax); return s(x, y) < 0 && s(x + w, y) < 0 && s(x, y + w) < 0 && s(x + w, y + w) < 0; }; return !(lado(t.ax, t.ay, t.bx, t.by) || lado(t.bx, t.by, t.cx, t.cy) || lado(t.cx, t.cy, t.ax, t.ay)); }
  sectorEn(x, y) {
    const i = ((x - this.x0) / 64) | 0, j = ((y - this.y0) / 64) | 0; if (i < 0 || j < 0 || i >= this.tw || j >= this.th) return -1; const l = this.gt[j * this.tw + i];
    for (let k = 0; k < l.length; k++) { const t = l[k]; if ((t.bx - t.ax) * (y - t.ay) - (t.by - t.ay) * (x - t.ax) >= -1e-3 && (t.cx - t.bx) * (y - t.by) - (t.cy - t.by) * (x - t.bx) >= -1e-3 && (t.ax - t.cx) * (y - t.cy) - (t.ay - t.cy) * (x - t.cx) >= -1e-3) return t.s; } return -1; }
  // busca en el sector el hueco vertical mas alto donde entra un cuerpo de alto h con los pies en z, pudiendo subir `paso`.
  // una losa que quedo por debajo del piso (una pileta llena, por ejemplo) no cuenta
  hueco(s, z, h, paso) {
    const n = s.losas.length; if (!n) { this.gf = s.f; this.gc = s.c; return s.f - z <= paso && s.c - (z > s.f ? z : s.f) >= h; }
    let lo = s.f, ok = false; for (let i = 0; i <= n; i++) { const hi = i < n ? s.losas[i].b : s.c; if (lo - z <= paso && hi - (z > lo ? z : lo) >= h) { this.gf = lo; this.gc = hi; ok = true; } if (i < n && s.losas[i].t > lo) lo = s.losas[i].t; } if (!ok) { this.gf = s.f; this.gc = s.c; } return ok; }
  // quema el piso del sector s a quien pisa a la altura z? (una losa por encima salva)
  quema(s, z) { return s.dmg > 0 && z <= s.f + 1; }
  // la linea L frena al cuerpo e?
  traba(e, L) {
    if (L.b < 0) return true; const a = this.sec[L.f], b = this.sec[L.b], paso = e.paso; if (!this.hueco(a, e.z, e.h, paso)) return true; let lo = this.gf, hi = this.gc; if (!this.hueco(b, e.z, e.h, paso)) return true; const l2 = this.gf; if (l2 > lo) lo = l2; if (this.gc < hi) hi = this.gc;
    if (hi - (e.z > lo ? e.z : lo) < e.h) return true;
    if (L.malla && !L.malla.pasa) { const b0 = Math.max(a.f, b.f) + L.malla.z; if (e.z < b0 + L.malla.alto - 2 && e.z + e.h > b0) return true; }
    // miedo a caer y a quemarse. Con el centro ya afuera del borde puede volver: si no, quedaba colgado al lado de la repisa
    if (e.cae !== undefined && e.piso) { this.hueco(a, e.z, e.h, paso); const f1 = this.gf; this.hueco(b, e.z, e.h, paso); const f2 = this.gf, cae = e.z - Math.min(f1, f2) > e.cae, arde = !e.sinMiedo && (this.quema(a, f1) || this.quema(b, f2)); if (cae || arde) { const c = this.sec[e.sec] || a; this.hueco(c, e.z, e.h, paso); if ((cae && e.z - this.gf <= e.cae) || (arde && !this.quema(c, this.gf))) return true; } }
    return false; }
  // recorre las lineas que tocan el circulo; f devuelve true para cortar
  lineasCerca(x, y, r, f) { const a = this.cel(x - r), b = this.cel(x + r), c = this.fil(y - r), d = this.fil(y + r), m = ++this.marca; for (let j = c; j <= d; j++) for (let i = a; i <= b; i++) { const l = this.gl[j * this.gw + i]; for (let k = 0; k < l.length; k++) { const L = l[k]; if (L.m === m) continue; L.m = m; let t = ((x - L.x1) * L.dx + (y - L.y1) * L.dy) / (L.len * L.len); t = t < 0 ? 0 : t > 1 ? 1 : t; const px = x - L.x1 - L.dx * t, py = y - L.y1 - L.dy * t, d2 = px * px + py * py; if (d2 < r * r && f(L, px, py, Math.sqrt(d2))) return true; } } return false; }
  // mueve un cuerpo con choque y deslizamiento. Deja en e.cnx, e.cny la normal del ultimo choque y en e.contra lo que toco
  mover(e, dx, dy) {
    const d = Math.sqrt(dx * dx + dy * dy); e.contra = null; if (d < 1e-6) return false; const n = Math.ceil(d / (e.r * 0.45)); dx /= n; dy /= n; let toco = false;
    for (let q = 0; q < n; q++) {
      const ox = e.x, oy = e.y; let x = ox + dx, y = oy + dy;
      if (!e.fantasma) for (const o of this.cercanos(x, y, e.r + 48)) { if (o === e || !o.solido || (e.cuela > 0 && o.cl === 'esc') || o.z >= e.z + e.h || o.z + o.h <= e.z) continue; if (e.atraviesa && e.atraviesa(o)) continue; const R = e.r + o.r, ex = x - o.x, ey = y - o.y, d2 = ex * ex + ey * ey; if (d2 >= R * R) continue; const ax = ox - o.x, ay = oy - o.y; if (d2 >= ax * ax + ay * ay - 1e-6) continue; const dd = Math.sqrt(d2) || 1; x = o.x + ex / dd * R; y = o.y + ey / dd * R; toco = true; e.cnx = ex / dd; e.cny = ey / dd; e.contra = o; }
      let mal = false;
      for (let it = 0; it < 5; it++) { let bp = 0.002, bx = 0, by = 0, bl = null; this.lineasCerca(x, y, e.r, (L, px, py, dd) => { const pen = e.r - dd; if (pen <= bp || !this.traba(e, L)) return false; bp = pen; bl = L; if (dd > 1e-4) { bx = px / dd; by = py / dd; } else { const s = (ox - L.x1) * L.nx + (oy - L.y1) * L.ny >= 0 ? 1 : -1; bx = L.nx * s; by = L.ny * s; } return false; }); mal = !!bl; if (!bl) break; x += bx * (bp + 0.002); y += by * (bp + 0.002); toco = true; e.cnx = bx; e.cny = by; e.contra = bl; }
      if (mal && this.lineasCerca(x, y, e.r - 0.6, L => this.traba(e, L))) { toco = true; break; }
      if (this.sectorEn(x, y) < 0) { toco = true; break; }
      e.x = x; e.y = y; this.apoyo(e);
    }
    return toco; }
  // piso y techo bajo el circulo del cuerpo
  apoyo(e) {
    const s = this.sectorEn(e.x, e.y); if (s >= 0) e.sec = s; const S = this.sec[e.sec]; if (!S) return; this.hueco(S, e.z, e.h, e.paso); let lo = this.gf, hi = this.gc;
    this.lineasCerca(e.x, e.y, e.r - 0.05, L => { if (L.b < 0 || L.b === L.f || this.traba(e, L)) return false; if (this.hueco(this.sec[L.f], e.z, e.h, e.paso)) { if (this.gf > lo) lo = this.gf; if (this.gc < hi) hi = this.gc; } if (this.hueco(this.sec[L.b], e.z, e.h, e.paso)) { if (this.gf > lo) lo = this.gf; if (this.gc < hi) hi = this.gc; } return false; });
    e.fz = lo; e.cz = hi; }
  cabeEn(e, x, y) { if (this.sectorEn(x, y) < 0) return false; return !this.lineasCerca(x, y, e.r - 0.1, L => this.traba(e, L)); }
  // ---- cuerpos solidos por celda ----
  rehash(lista) { this.hash.clear(); for (const o of lista) { if (o.muerto || !o.r) continue; const k = (((o.x - this.x0) / 128) | 0) * 4096 + (((o.y - this.y0) / 128) | 0); const l = this.hash.get(k); if (l) l.push(o); else this.hash.set(k, [o]); } }
  cercanos(x, y, r) { const out = this._c || (this._c = []); out.length = 0; const a = ((x - r - this.x0) / 128) | 0, b = ((x + r - this.x0) / 128) | 0, c = ((y - r - this.y0) / 128) | 0, d = ((y + r - this.y0) / 128) | 0; for (let i = a; i <= b; i++) for (let j = c; j <= d; j++) { const l = this.hash.get(i * 4096 + j); if (l) for (let k = 0; k < l.length; k++) out.push(l[k]); } return out; }
  // ---- rayos ----
  // (dx,dy,dz) unitario. modo: 1 bala, 2 vista, 3 cuerpo. Una malla frena al cuerpo salvo pasa, a la bala si m.bala y a la vista salvo m.ve. Devuelve this.hit (copiar si se guarda)
  rayo(x, y, z, dx, dy, dz, max, modo = 1, s0 = -1) {
    const H = this.hit; H.tipo = 0; H.L = null; H.t = max; H.nx = H.ny = H.nz = 0; let s = s0 >= 0 ? s0 : this.sectorEn(x, y);
    const T = this._t || (this._t = []); T.length = 0; const dh = Math.sqrt(dx * dx + dy * dy);
    if (dh > 1e-6) { const m = ++this.marca; let ci = Math.floor((x - this.x0) / 128), cj = Math.floor((y - this.y0) / 128); const si = dx > 0 ? 1 : -1, sj = dy > 0 ? 1 : -1; const tdx = dx ? 128 / Math.abs(dx) : 1e30, tdy = dy ? 128 / Math.abs(dy) : 1e30; let tx = dx ? ((this.x0 + (ci + (dx > 0 ? 1 : 0)) * 128) - x) / dx : 1e30, ty = dy ? ((this.y0 + (cj + (dy > 0 ? 1 : 0)) * 128) - y) / dy : 1e30, te = 0, tope = max;
      while (te <= tope && ci >= 0 && cj >= 0 && ci < this.gw && cj < this.gh) { const l = this.gl[cj * this.gw + ci]; for (let k = 0; k < l.length; k++) { const L = l[k]; if (L.m === m) continue; L.m = m; const D = dx * L.dy - dy * L.dx; if (D > -1e-9 && D < 1e-9) continue; const ax = L.x1 - x, ay = L.y1 - y, t = (ax * L.dy - ay * L.dx) / D, u = (ax * dy - ay * dx) / D; if (t < 0 || t > tope || u < -1e-6 || u > 1 + 1e-6) continue; T.push(t, L); if (L.b < 0 && t < tope) tope = t; }
        if (tx < ty) { te = tx; tx += tdx; ci += si; } else { te = ty; ty += tdy; cj += sj; } } }
    const n = T.length >> 1; const O = this._o || (this._o = []); O.length = 0; for (let i = 0; i < n; i++) O.push(i); if (n > 1) O.sort((a, b) => T[a * 2] - T[b * 2]);
    let tp = 0; const fin = (t, tipo, nx, ny, nz, L) => { H.t = t; H.tipo = tipo; H.nx = nx; H.ny = ny; H.nz = nz; H.L = L; H.s = s; H.x = x + dx * t; H.y = y + dy * t; H.z = z + dz * t; return H; };
    const planos = t => { const S = this.sec[s]; if (!S || !dz) return false; const a = z + dz * tp, b = z + dz * t; let bt = 1e30, tipo = 0; if (dz < 0) { if (b < S.f && a >= S.f - 0.01) { bt = (S.f - z) / dz; tipo = 2; } for (const l of S.losas) if (a >= l.t - 0.01 && b < l.t) { const q = (l.t - z) / dz; if (q < bt) { bt = q; tipo = 2; } } } else { if (b > S.c && a <= S.c + 0.01) { bt = (S.c - z) / dz; tipo = S.cielo ? 4 : 3; } for (const l of S.losas) if (a <= l.b + 0.01 && b > l.b) { const q = (l.b - z) / dz; if (q < bt) { bt = q; tipo = 3; } } } if (!tipo) return false; fin(Math.max(bt, 0), tipo, 0, 0, dz < 0 ? 1 : -1, null); return true; };
    for (let i = 0; i < n; i++) { const t = T[O[i] * 2], L = T[O[i] * 2 + 1]; if (planos(t)) return H; const fr = dx * L.nx + dy * L.ny < 0, k = fr ? 1 : -1; if (L.b < 0) { if (!fr) { tp = t; continue; } const S = this.sec[s]; return fin(t, S && S.cielo && S.muro && z + dz * t > S.muro ? 4 : 1, L.nx, L.ny, 0, L); }
      const zc = z + dz * t, A = this.sec[L.f], B = this.sec[L.b]; if (L.malla) { const m = L.malla, b0 = Math.max(A.f, B.f) + m.z; if (zc > b0 && zc < b0 + m.alto && ((modo === 1 && m.bala) || (modo === 2 && !m.ve) || (modo === 3 && !m.pasa))) return fin(t, 5, L.nx * k, L.ny * k, 0, L); }
      const s2 = fr ? L.b : L.f, S2 = this.sec[s2]; if (s2 !== s || L.f !== L.b) { if (zc < S2.f) return fin(t, 1, L.nx * k, L.ny * k, 0, L); if (zc > S2.c) return fin(t, this.sec[s] && this.sec[s].cielo && (S2.cielo || (this.sec[s].muro && zc > Math.max(this.sec[s].muro, S2.c0 + 8))) ? 4 : 1, L.nx * k, L.ny * k, 0, L); for (const l of S2.losas) if (zc > l.b && zc < l.t) return fin(t, 1, L.nx * k, L.ny * k, 0, L); }
      s = s2; tp = t; }
    if (planos(max)) return H; H.t = max; H.s = s; H.x = x + dx * max; H.y = y + dy * max; H.z = z + dz * max; return H; }
  ve(x1, y1, z1, x2, y2, z2, s0 = -1, modo = 2) { const dx = x2 - x1, dy = y2 - y1, dz = z2 - z1, d = Math.sqrt(dx * dx + dy * dy + dz * dz); if (d < 1) return true; return this.rayo(x1, y1, z1, dx / d, dy / d, dz / d, d - 0.5, modo, s0).tipo === 0; }
  // cuanto se puede adelantar un punto hacia el angulo a sin cruzar una pared: de ahi sale lo que tira quien esta pegado a ella
  hasta(x, y, z, a, d) { const H = this.rayo(x, y, z, Math.cos(a), Math.sin(a), 0, d + 5, 1); return H.tipo ? clamp(H.t - 5, 0, d) : d; }
  // ---- sectores que se mueven ----
  activa(s) { if (!this.moviles.includes(s)) this.moviles.push(s); }
  porTag(tag) { return this.sec.filter(s => s.tag === tag || s.id === tag); }
  fija(s, f, c) { if (f !== null) s.f = f; if (c !== null) s.c = c; this.sucios.add(s.i); this.cambios++; }
  abrir(s) { if (!s.puerta) return false; const e = s.est; if (e.k === 'abierta') { e.t = 0; return true; } if (e.k !== 'abriendo') { e.k = 'abriendo'; this.suena && this.suena('puerta_abre', s); this.activa(s); } return true; }
  subir(s) { if (s.monta && (s.est.k === 'abajo' || s.est.k === 'arriba')) { s.est.k = s.est.k === 'abajo' ? 'sube' : 'baja'; s.est.t = 0; this.suena && this.suena('montacargas', s); this.activa(s); } }
  // piso o techo que va a una altura y se queda
  llevar(s, que, z, vel) { s.ir = { que, z, vel: vel || 60 }; this.suena && this.suena('montacargas', s); this.activa(s); }
  // cuerpos: lista de todo lo que pisa; aplasta(e, s) avisa si algo queda apretado
  tic(dt, cuerpos, aplasta) {
    this.t += dt; for (let i = this.moviles.length - 1; i >= 0; i--) { const s = this.moviles[i], e = s.est; let vivo = true;
      if (s.ir) { const q = s.ir, z = q.que === 'f' ? s.f : s.c, d = q.z - z, m = q.vel * dt; if (Math.abs(d) <= m) { this.fija(s, q.que === 'f' ? q.z : null, q.que === 'c' ? q.z : null); s.ir = null; this.llego = 1; vivo = !!(s.puerta || s.prensa || s.monta) && e.k !== 'cerrada'; this.suena && this.suena('montacargas_fin', s); } else this.fija(s, q.que === 'f' ? z + Math.sign(d) * m : null, q.que === 'c' ? z + Math.sign(d) * m : null); this.empuja(s, cuerpos, aplasta, dt); if (!vivo) this.moviles.splice(i, 1); continue; }
      if (s.puerta) { const p = s.puerta; if (e.k === 'abriendo') { const c = Math.min(p.arriba, s.c + p.vel * dt); this.fija(s, null, c); if (c >= p.arriba) { e.k = 'abierta'; e.t = 0; } } else if (e.k === 'abierta') { if (p.espera <= 0) vivo = false; else { e.t += dt; if (e.t > p.espera) { if (this.ocupado(s, cuerpos)) e.t = p.espera - 0.6; else { e.k = 'cerrando'; this.suena && this.suena('puerta_cierra', s); } } } } else if (e.k === 'cerrando') { this.fija(s, null, Math.max(s.f, s.c - p.vel * dt)); if (this.ocupado(s, cuerpos)) e.k = 'abriendo'; else if (s.c <= s.f) { e.k = 'cerrada'; vivo = false; } } else vivo = false; }
      else if (s.monta) { const m = s.monta; if (e.k === 'sube') { this.fija(s, Math.min(m.arriba, s.f + m.vel * dt), null); if (s.f >= m.arriba) { e.k = 'arriba'; e.t = 0; this.suena && this.suena('montacargas_fin', s); } } else if (e.k === 'baja') { this.fija(s, Math.max(m.abajo, s.f - m.vel * dt), null); if (s.f <= m.abajo) { e.k = 'abajo'; e.t = 0; this.suena && this.suena('montacargas_fin', s); } } else { e.t += dt; if (m.modo === 'ciclo') { if (e.t > m.espera) { e.k = e.k === 'arriba' ? 'baja' : 'sube'; } } else { const casa = s.f0 === m.arriba ? 'arriba' : 'abajo'; if (e.k === casa || m.espera <= 0) vivo = false; else if (e.t > m.espera) { e.k = casa === 'abajo' ? 'baja' : 'sube'; this.suena && this.suena('montacargas', s); } } } this.empuja(s, cuerpos, aplasta, dt); }
      else if (s.prensa) { const p = s.prensa; if (e.k === 'arriba') { e.t += dt; if (e.t > p.pausa) { if (p.modo === 'ciclo' || e.golpes > 0) { e.k = 'cae'; if (e.golpes) e.golpes--; } else vivo = false; } } else if (e.k === 'cae') { this.fija(s, null, Math.max(p.abajo, s.c - p.vel * 3 * dt)); if (s.c <= p.abajo) { e.k = 'sube'; this.suena && this.suena('prensa', s); } } else { this.fija(s, null, Math.min(p.arriba, s.c + p.vel * dt)); if (s.c >= p.arriba) { e.k = 'arriba'; e.t = 0; } } this.empuja(s, cuerpos, aplasta, dt); }
      else vivo = false;
      if (!vivo) this.moviles.splice(i, 1); } }
  toca(s, o) { if (o.sec === s.i) return true; for (const L of s.lin) { if (L.b < 0) continue; let t = ((o.x - L.x1) * L.dx + (o.y - L.y1) * L.dy) / (L.len * L.len); t = t < 0 ? 0 : t > 1 ? 1 : t; const px = o.x - L.x1 - L.dx * t, py = o.y - L.y1 - L.dy * t; if (px * px + py * py < o.r * o.r) return true; } return false; }
  ocupado(s, cuerpos) { for (const o of cuerpos) if (!o.muerto && o.solido && o.z < s.c + 2 && this.toca(s, o) && s.c < o.z + o.h) return true; return false; }
  empuja(s, cuerpos, aplasta, dt) { for (const o of cuerpos) { if (!this.toca(s, o)) continue; const pegado = o.piso || o.fz === undefined || o.z <= o.fz + 1; /* lo recien soltado no tiene fz: tambien viaja */ const z0 = o.z, S = this.sec[o.sec]; o.z += 2; const p = o.paso; o.paso = Math.max(p || 0, 26); this.apoyo(o); o.paso = p; o.z = z0; if (o.fz > o.z) o.z = o.fz; else if (pegado && z0 - o.fz < 12 && !o.vuela) o.z = o.fz; if (o.h && Math.min(o.cz, S.c) - Math.max(o.fz, S.f) < o.h && aplasta && !o.muerto) aplasta(o, s, dt); } }
  // de que lado de una puerta esta un cuerpo: 1 o -1, medido contra su vano mas ancho
  lado(s, o) { let m = null; for (const L of s.vec) if (!this.sec[L.f === s.i ? L.b : L.f].puerta && (!m || L.len > m.len)) m = L; return m && (o.x - s.cx) * m.nx + (o.y - s.cy) * m.ny < 0 ? -1 : 1; }
  // sectores alcanzados por un ruido (las puertas cerradas lo frenan)
  ruido(x, y, radio) { const s0 = this.sectorEn(x, y), out = new Set(); if (s0 < 0) return out; out.add(s0); const cola = [s0]; while (cola.length) { const s = this.sec[cola.pop()]; for (const L of s.vec) { const o = L.f === s.i ? L.b : L.f; if (out.has(o)) continue; const O = this.sec[o]; if (Math.min(s.c, O.c) - Math.max(s.f, O.f) < 4) continue; if (dist2((L.x1 + L.x2) / 2 - x, (L.y1 + L.y2) / 2 - y) - L.len / 2 > radio) continue; out.add(o); cola.push(o); } } return out; }
  luz(s, t) { const S = this.sec[s]; if (!S) return 128; let l = S.l; switch (S.fx) { case 'parpadeo': { const k = Math.sin(t * 7 + S.fase * 9) + Math.sin(t * 13.7 + S.fase * 5) + Math.sin(t * 31 + S.fase); l = k > 1.35 ? l * 0.45 : l; break; } case 'pulso': l *= 0.72 + 0.28 * Math.sin(t * 2.2 + S.fase); break; case 'fuego': l *= 0.86 + 0.09 * Math.sin(t * 9 + S.fase * 3) + 0.05 * Math.sin(t * 23 + S.fase); break; case 'estrobo': l = (t * 1.6 + S.fase) % 1 < 0.12 ? l : l * 0.35; break; } return l; }
}
