// ---------- efectos de adorno: no cambian la partida, usan azar libre ----------
const Fx = {
  l: [], p: [], ray: [], cal: [], calN: 0, max: 420,
  limpia() { this.l.length = this.p.length = this.ray.length = this.cal.length = 0; this.calN = 0; },
  // animacion de cuadros en un punto
  anim(base, n, x, y, z, o = {}) { if (this.l.length > 160) this.l.shift(); this.l.push({ base, n, x, y, z, px: x, py: y, pz: z, vx: o.vx || 0, vy: o.vy || 0, vz: o.vz || 0, t: 0, fps: o.fps || 16, esc: o.esc || 1, luz: o.luz || null, L: o.L ?? 255, alfa: o.alfa || 1, giro: 0, espejo: rnd() < 0.5, frena: o.frena || 0, retardo: o.retardo || 0 }); },
  // chispas y gotas: puntos de un color
  puntos(n, x, y, z, col, o = {}) { const v = o.v || 120, up = o.up ?? 60; for (let i = 0; i < n; i++) { if (this.p.length >= this.max) this.p.shift(); const a = rnd(TAU), e = rnd(-0.6, 1), k = v * rnd(0.3, 1); this.p.push({ x, y, z, px: x, py: y, pz: z, vx: Math.cos(a) * k + (o.dx || 0) * v, vy: Math.sin(a) * k + (o.dy || 0) * v, vz: e * v * 0.6 + up * rnd(0.4, 1.2), c: col[(rnd(col.length)) | 0], t: rnd(0.5, 1) * (o.dura || 0.7), g: o.g ?? 520, tam: o.tam || 1.2, L: o.L ?? 255, pega: o.pega || 0 }); } },
  // pedazos que saltan y rebotan
  trozo(base, x, y, z, vx, vy, vz) { if (this.l.length > 160) this.l.shift(); this.l.push({ trozo: base, x, y, z, px: x, py: y, pz: z, vx, vy, vz, t: 0, gir: rnd(4) | 0, vg: rnd(6, 16), dura: rnd(7, 11), quieto: false, L: 144, alfa: 1, esc: 1 }); },
  // trazo: linea de puntos entre dos lugares que se apaga
  linea(x0, y0, z0, x1, y1, z1, col, dura = 0.08, tam = 1.4, paso = 10, nervio = 0) { this.ray.push({ x0, y0, z0, x1, y1, z1, col, t: dura, d: dura, tam, paso, nervio, s: rnd(1000) }); if (this.ray.length > 60) this.ray.shift(); },
  // piso o losa que hay debajo de un punto
  suelo(W, s, z) { const S = W.sec[s]; let f = S.f; for (const l of S.losas) if (l.t <= z + 8 && l.t > f) f = l.t; return f; },
  // marca que queda en la pared o en el piso (la del piso viaja con el: df es cuanto lo separa)
  calco(fr, x, y, z, nx, ny, piso, ang = 0, esc = 1) { const c = { spr: Donde.de(fr), fr, x, y, z, nx, ny, piso, ang, esc, L: 140 }; if (!c.spr) return; if (piso) { const s = J.W.sectorEn(x, y); if (s >= 0 && Math.abs(z - J.W.sec[s].f) < 4) { c.s = s; c.df = z - J.W.sec[s].f; } } if (this.cal.length < 90) this.cal.push(c); else this.cal[this.calN++ % 90] = c; },
  tic(dt, W) {
    for (let i = this.l.length - 1; i >= 0; i--) { const e = this.l[i]; e.px = e.x; e.py = e.y; e.pz = e.z; if (e.retardo > 0) { e.retardo -= dt; continue; } e.t += dt;
      if (e.trozo) { if (e.t > e.dura) { this.l.splice(i, 1); continue; } if (e.quieto) { if (e.pe) e.z = W.sec[e.s].f + 3; continue; } e.vz -= 900 * dt; const nx = e.x + e.vx * dt, ny = e.y + e.vy * dt, s = W.sectorEn(nx, ny); if (s < 0 || W.sec[s].f > e.z + 8) { e.vx *= -0.4; e.vy *= -0.4; } else { e.x = nx; e.y = ny; e.s = s; } e.z += e.vz * dt; if (e.s === undefined) e.s = W.sectorEn(e.x, e.y); const S = W.sec[e.s], f = S ? this.suelo(W, e.s, e.pz) : 0; e.gir += e.vg * dt; if (S && e.vz > 0) for (const l of S.losas) if (e.pz < l.b && e.z >= l.b) { e.z = l.b - 1; e.vz *= -0.3; } if (S && e.z < f + 3) { e.z = f + 3; if (Math.abs(e.vz) < 90) { e.quieto = true; e.pe = f === S.f; e.gir = Math.floor(e.gir); } else { e.vz *= -0.35; e.vx *= 0.55; e.vy *= 0.55; e.vg *= 0.5; } } continue; }
      if (e.t * e.fps >= e.n) { this.l.splice(i, 1); continue; } const f = e.frena ? Math.exp(-e.frena * dt) : 1; e.vx *= f; e.vy *= f; e.x += e.vx * dt; e.y += e.vy * dt; e.z += e.vz * dt; }
    for (let i = this.p.length - 1; i >= 0; i--) { const q = this.p[i]; q.t -= dt; if (q.t <= 0) { this.p[i] = this.p[this.p.length - 1]; this.p.pop(); continue; } q.px = q.x; q.py = q.y; q.pz = q.z; q.vz -= q.g * dt; q.x += q.vx * dt; q.y += q.vy * dt; q.z += q.vz * dt; if (q.g > 0 && q.vz < 0) { const s = W.sectorEn(q.x, q.y), f = s < 0 ? 0 : this.suelo(W, s, q.pz); if (s < 0 || q.z < f) { if (s >= 0) q.z = f + 0.4; q.vx = q.vy = q.vz = 0; q.g = 0; } } }
    for (let i = this.ray.length - 1; i >= 0; i--) if ((this.ray[i].t -= dt) <= 0) this.ray.splice(i, 1); for (const c of this.cal) if (c.df !== undefined) c.z = W.sec[c.s].f + c.df; },
  // ---- combinaciones ----
  impacto(h, fuerte) { const x = h.x + h.nx * 2, y = h.y + h.ny * 2, z = h.z + h.nz * 2; this.anim('x_imp', 4, x, y, z, { fps: 20, L: 200 }); this.puntos(fuerte ? 5 : 3, x, y, z, [230, 233, 60, 72], { v: 90, dx: h.nx * 0.8, dy: h.ny * 0.8, dura: 0.4 }); if (h.tipo === 1 && h.L && !(h.L.b >= 0)) this.calco('d_agujero' + (rnd(2) | 0), h.x, h.y, h.z, h.nx, h.ny, false); },
  sangra(x, y, z, dx, dy, n, tipo) { if (tipo === 'luz') { this.puntos(n, x, y, z, [246, 249, 252], { v: 130, dx, dy }); return; } this.anim('x_mel', 4, x, y, z, { fps: 15, L: 150, vz: -20 }); this.puntos(n, x, y, z, [130, 132, 134, 136, 234], { v: 120, dx: dx * 0.7, dy: dy * 0.7, L: 170, dura: 0.9 }); },
  explosion(x, y, z, r) { this.anim('x_expl', 7, x, y, z, { fps: 15, esc: r / 105, luz: [r * 2.2, 0.95] }); for (let i = 0; i < 4; i++) this.anim('x_humo', 4, x + rnd(-30, 30), y + rnd(-30, 30), z + rnd(0, 30), { fps: 5, vz: 40, retardo: 0.15 + i * 0.05, L: 140, esc: 1.3 }); this.puntos(22, x, y, z, [228, 231, 235, 238], { v: 330, dura: 0.9, tam: 1.8 }); },
};
