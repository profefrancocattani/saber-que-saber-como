// ---------- arte: paleta, tablas de luz, cuadros, texturas e imagenes ----------
const PAG = 2048;
const Arte = {
  meta: null, pal: null, cm: null, lut: null, pags: [], capas: 0, tpix: null, pic: null, spr: {}, tex: {}, listo: false, faltan: new Set(),
  // leer(nombre) devuelve Promise<Uint8Array> ya descomprimido; paso(p) avisa el progreso 0..1
  async cargar(meta, leer, paso = () => {}) {
    this.meta = meta; this.pal = await leer('palette'); this.cm = await leer('colormap'); this.lut = await leer('lut'); paso(0.1);
    const img = meta.img, n = img.length / 5, px = await leer('spr'); paso(0.35); this.pags = Array.from({ length: meta.pag }, () => new Uint8Array(PAG * PAG)); let o = 0;
    for (let i = 0; i < n; i++) { const P = this.pags[img[i * 5]], x = img[i * 5 + 1], y = img[i * 5 + 2], w = img[i * 5 + 3], h = img[i * 5 + 4]; for (let j = 0; j < h; j++, o += w) P.set(px.subarray(o, o + w), (y + j) * PAG + x); }
    for (const k in meta.spr) { const s = meta.spr[k], f = {}; for (const fr in s.f) f[fr] = s.f[fr].map(r => { const i = r[0] * 5, q = { pag: img[i], x: img[i + 1], y: img[i + 2], w: img[i + 3], h: img[i + 4], ax: r[1], ay: r[2], weak: null }; if (r[3]) { q.weak = []; for (let a = 0; a < r[3].length; a += 5) q.weak.push({ id: s.w[r[3][a]], x: r[3][a + 1], y: r[3][a + 2], r: r[3][a + 3], vis: r[3][a + 4] }); } return q; }); this.spr[k] = { ppu: s.p, f }; }
    paso(0.5); const t = await leer('tex'); this.capas = meta.capas + 1; this.tpix = new Uint8Array(this.capas * 16384); this.tpix.set(t.subarray(0, meta.capas * 16384)); this.tex = { ...meta.tex };
    // capa de aviso para texturas que todavia no existen
    const b = meta.capas * 16384; for (let i = 0; i < 16384; i++) { const x = i & 127, y = i >> 7; this.tpix[b + i] = ((x >> 4) + (y >> 4)) & 1 ? 17 + ((x * y) % 3) : 60; if (x < 2 || y < 2) this.tpix[b + i] = 130; } this.falta = [meta.capas, 128, 128, 0]; paso(0.6);
    this.pic = await leer('pics'); paso(0.7); this.bancos(); this.listo = true; },
  t(nombre) { const t = this.tex[nombre]; if (t) return t; if (nombre && nombre !== 'CIELO') this.faltan.add(nombre); return this.falta; },
  // indice de paleta mas cercano a un color (tabla 5-5-5)
  cerca(r, g, b, brillo = false) { return this.lut[(brillo ? 32768 : 0) + ((r >> 3) << 10) + ((g >> 3) << 5) + (b >> 3)]; },
  rgb(i) { return [this.pal[i * 3], this.pal[i * 3 + 1], this.pal[i * 3 + 2]]; },
  // tablas de luz en RGBA: 0 comun, 1 lumbre (naranja), 2 luz mala (verde agua). 32 filas cada una
  bancos() {
    const N = 3, out = new Uint8Array(256 * 32 * N * 4), P = this.pal, C = this.cm; const tinte = [null, [1.16, 0.86, 0.60, 34, 10, 0], [0.70, 1.08, 1.02, 0, 22, 16]];
    for (let b = 0; b < N; b++) for (let f = 0; f < 32; f++) for (let i = 0; i < 256; i++) { const o = ((b * 32 + f) * 256 + i) * 4; let c = C[f * 256 + i]; if (b && i < 224 && i > 0) { const t = tinte[b], k = 1 - f / 40; c = this.cerca(clamp(P[c * 3] * t[0] + t[3] * k, 0, 255) | 0, clamp(P[c * 3 + 1] * t[1] + t[4] * k, 0, 255) | 0, clamp(P[c * 3 + 2] * t[2] + t[5] * k, 0, 255) | 0); } out[o] = P[c * 3]; out[o + 1] = P[c * 3 + 1]; out[o + 2] = P[c * 3 + 2]; out[o + 3] = i ? 255 : 0; }
    this.luz = out; this.nBancos = N; },
  // reduce a la mitad una imagen de indices promediando color y volviendo a la paleta
  mitad(src, w, h, rec = true) {
    const W = w >> 1, H = h >> 1, out = new Uint8Array(W * H), P = this.pal, L = this.lut;
    for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) { const i = (y * 2) * w + x * 2, a = src[i], b = src[i + 1], c = src[i + w], d = src[i + w + 1]; if (a === b && a === c && a === d) { out[y * W + x] = a; continue; } let n = 0, r = 0, g = 0, l = 0, br = 0; if (a) { n++; r += P[a * 3]; g += P[a * 3 + 1]; l += P[a * 3 + 2]; if (a > 223) br++; } if (b) { n++; r += P[b * 3]; g += P[b * 3 + 1]; l += P[b * 3 + 2]; if (b > 223) br++; } if (c) { n++; r += P[c * 3]; g += P[c * 3 + 1]; l += P[c * 3 + 2]; if (c > 223) br++; } if (d) { n++; r += P[d * 3]; g += P[d * 3 + 1]; l += P[d * 3 + 2]; if (d > 223) br++; }
      if (n < 2) continue; out[y * W + x] = L[(br * 2 >= n ? 32768 : 0) + ((r / n) >> 3 << 10) + ((g / n) >> 3 << 5) + ((l / n) >> 3)]; } return out; },
  // cuadro de un sprite segun la rotacion 0..7. Devuelve el cuadro y deja this.flip
  flip: false, vacio: { pag: 0, x: 0, y: 0, w: 1, h: 1, ax: 0, ay: 0, weak: null },
  cuadro(nombre, fr, rot = 0) { const s = this.spr[nombre]; this.flip = false; if (!s) { this.faltan.add('spr:' + nombre); return this.vacio; } const f = s.f[fr]; if (!f) { this.faltan.add('spr:' + nombre + '.' + fr); return this.vacio; } if (f.length === 1) return f[0]; rot &= 7; if (rot > 4) { rot = 8 - rot; this.flip = true; } return f[rot]; },
  // imagen completa a un lienzo comun (menus)
  lienzo(nombre, c) { const p = this.meta.pics[nombre]; c = c || document.createElement('canvas'); if (!p) { c.width = c.height = 1; return c; } const [o, w, h] = p; c.width = w; c.height = h; const g = c.getContext('2d'), d = g.createImageData(w, h), P = this.pal, S = this.pic; for (let i = 0; i < w * h; i++) { const q = S[o + i]; d.data[i * 4] = P[q * 3]; d.data[i * 4 + 1] = P[q * 3 + 1]; d.data[i * 4 + 2] = P[q * 3 + 2]; d.data[i * 4 + 3] = q ? 255 : 0; } g.putImageData(d, 0, 0); return c; },
  // cuadro de sprite a un lienzo comun
  lienzoSpr(nombre, fr, rot = 0, c, vari = 0) { const q = this.cuadro(nombre, fr, rot), fl = this.flip; c = c || document.createElement('canvas'); c.width = q.w; c.height = q.h; const g = c.getContext('2d'), d = g.createImageData(q.w, q.h), P = this.pal, S = this.pags[q.pag]; for (let y = 0; y < q.h; y++) for (let x = 0; x < q.w; x++) { const v0 = S[(q.y + y) * PAG + q.x + (fl ? q.w - 1 - x : x)], v = vari && v0 ? RAMPA_VAR[vari][v0 >> 4] * 16 + (v0 & 15) : v0, i = (y * q.w + x) * 4; d.data[i] = P[v * 3]; d.data[i + 1] = P[v * 3 + 1]; d.data[i + 2] = P[v * 3 + 2]; d.data[i + 3] = v ? 255 : 0; } g.putImageData(d, 0, 0); return c; },
};
// variantes de enemigos por cambio de rampa: fila = variante, columna = rampa de 16 tonos
const RAMPAS = ['hierro', 'hueso', 'bagazo', 'cuero', 'ladrillo', 'oxido', 'piel', 'sangre', 'melaza', 'bronce', 'verdin', 'canaveral', 'noche', 'ceniza', 'brasa', 'luzmala'];
const VARIANTES = { '': 0, quemado: 1, mayordomo: 2, ceniza: 3, luna: 4, t_oro: 8, t_rojo: 9, t_verde: 10, t_gris: 11, t_cobre: 12, t_brasa: 13, t_noche: 14, t_hierro: 15 };
const RAMPA_VAR = (() => { const v = Array.from({ length: 16 }, () => RAMPAS.map((_, i) => i)); const c = (n, o) => { for (const k in o) v[VARIANTES[n]][RAMPAS.indexOf(k)] = RAMPAS.indexOf(o[k]); };
  c('quemado', { bagazo: 'ceniza', hueso: 'cuero', cuero: 'melaza', canaveral: 'ceniza', luzmala: 'brasa' }); c('mayordomo', { noche: 'sangre', hierro: 'bronce', verdin: 'oxido', luzmala: 'brasa' }); c('ceniza', { cuero: 'ceniza', melaza: 'ceniza', sangre: 'ladrillo', luzmala: 'brasa', noche: 'ceniza' }); c('luna', { bagazo: 'noche', hueso: 'verdin', brasa: 'luzmala', cuero: 'noche' }); c('t_oro', { hueso: 'canaveral' }); c('t_rojo', { hueso: 'sangre' }); c('t_verde', { hueso: 'luzmala' }); c('t_gris', { hueso: 'cuero' }); c('t_cobre', { hueso: 'bronce' }); c('t_brasa', { hueso: 'brasa' }); c('t_noche', { hueso: 'noche' }); c('t_hierro', { hueso: 'hierro' }); return v; })();
