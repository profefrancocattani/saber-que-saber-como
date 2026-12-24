// ---------- utilidades ----------
const TAU = Math.PI * 2, PI = Math.PI;
const clamp = (x, a, b) => x < a ? a : x > b ? b : x;
const sat = x => x < 0 ? 0 : x > 1 ? 1 : x;
const lerp = (a, b, t) => a + (b - a) * t;
const dist2 = (dx, dy) => Math.sqrt(dx * dx + dy * dy);
const rad = d => d * PI / 180;
const smooth = (a, b, x) => { const t = sat((x - a) / (b - a)); return t * t * (3 - 2 * t); };
// diferencia de angulos a-b en (-PI, PI]
const angDiff = (a, b) => { let d = (a - b) % TAU; if (d > PI) d -= TAU; else if (d <= -PI) d += TAU; return d; };
const turnTo = (a, b, m) => { const d = angDiff(b, a); return Math.abs(d) <= m ? b : a + Math.sign(d) * m; };

// azar con semilla: lo usa la simulacion, asi una partida se puede repetir igual en las pruebas
const Rng = {
  s: 12345,
  f() { let t = (this.s = (this.s + 0x6D2B79F5) | 0); t = Math.imul(t ^ (t >>> 15), t | 1); t ^= t + Math.imul(t ^ (t >>> 7), t | 61); return ((t ^ (t >>> 14)) >>> 0) / 4294967296; },
  r(a, b) { return a + (b - a) * this.f(); },
  int(n) { return (this.f() * n) | 0; },
  chance(p) { return this.f() < p; },
  // campana suave en (-1,1)
  g() { return (this.f() + this.f() + this.f()) / 1.5 - 1; },
};
const rnd = (a = 1, b) => b === undefined ? Math.random() * a : a + Math.random() * (b - a);  // azar de adorno

function b64bytes(s) { const b = atob(s), n = b.length, o = new Uint8Array(n); for (let i = 0; i < n; i++) o[i] = b.charCodeAt(i); return o; }

// inflate propio (zlib) para navegadores sin DecompressionStream
function inflateSync(src, outLen) {
  let pos = 2, bit = 0, buf = 0, op = 0; let out = new Uint8Array(outLen || src.length * 4);
  const bits = n => { while (bit < n) { buf |= src[pos++] << bit; bit += 8; } const v = buf & ((1 << n) - 1); buf >>>= n; bit -= n; return v; };
  const grow = n => { if (op + n <= out.length) return; const o = new Uint8Array(Math.max(out.length * 2, op + n)); o.set(out.subarray(0, op)); out = o; };
  const tree = (lens) => { const cnt = new Uint16Array(16), off = new Uint16Array(16), sym = new Uint16Array(lens.length); for (const l of lens) cnt[l]++; cnt[0] = 0; for (let i = 1; i < 16; i++) off[i] = off[i - 1] + cnt[i - 1]; for (let i = 0; i < lens.length; i++) if (lens[i]) sym[off[lens[i]]++] = i; return { cnt, sym }; };
  const dec = t => { let code = 0, first = 0, idx = 0; for (let l = 1; l < 16; l++) { if (!bit) { buf = src[pos++]; bit = 8; } code |= buf & 1; buf >>>= 1; bit--; const c = t.cnt[l]; if (code - c < first) return t.sym[idx + (code - first)]; idx += c; first = (first + c) << 1; code <<= 1; } throw new Error('inflate'); };
  const LB = [3,4,5,6,7,8,9,10,11,13,15,17,19,23,27,31,35,43,51,59,67,83,99,115,131,163,195,227,258], LE = [0,0,0,0,0,0,0,0,1,1,1,1,2,2,2,2,3,3,3,3,4,4,4,4,5,5,5,5,0];
  const DB = [1,2,3,4,5,7,9,13,17,25,33,49,65,97,129,193,257,385,513,769,1025,1537,2049,3073,4097,6145,8193,12289,16385,24577], DE = [0,0,0,0,1,1,2,2,3,3,4,4,5,5,6,6,7,7,8,8,9,9,10,10,11,11,12,12,13,13];
  let fl, fd; const fixed = () => { if (fl) return; const l = new Uint8Array(288); l.fill(8, 0, 144); l.fill(9, 144, 256); l.fill(7, 256, 280); l.fill(8, 280); fl = tree(l); fd = tree(new Uint8Array(30).fill(5)); };
  for (let last = 0; !last;) {
    last = bits(1); const type = bits(2);
    if (type === 0) { bit = 0; buf = 0; const n = src[pos] | src[pos + 1] << 8; pos += 4; grow(n); out.set(src.subarray(pos, pos + n), op); pos += n; op += n; continue; }
    let lt, dt;
    if (type === 1) { fixed(); lt = fl; dt = fd; } else {
      const nl = bits(5) + 257, nd = bits(5) + 1, nc = bits(4) + 4, cl = new Uint8Array(19), ord = [16,17,18,0,8,7,9,6,10,5,11,4,12,3,13,2,14,1,15]; for (let i = 0; i < nc; i++) cl[ord[i]] = bits(3);
      const ct = tree(cl), l = new Uint8Array(nl + nd); for (let i = 0; i < nl + nd;) { const s = dec(ct); if (s < 16) l[i++] = s; else { let p = 0, r; if (s === 16) { p = l[i - 1]; r = 3 + bits(2); } else if (s === 17) r = 3 + bits(3); else r = 11 + bits(7); while (r--) l[i++] = p; } }
      lt = tree(l.subarray(0, nl)); dt = tree(l.subarray(nl)); }
    for (;;) { const s = dec(lt); if (s < 256) { if (op >= out.length) grow(1); out[op++] = s; } else if (s === 256) break; else { const len = LB[s - 257] + bits(LE[s - 257]), ds = dec(dt), d = DB[ds] + bits(DE[ds]); grow(len); for (let i = 0; i < len; i++, op++) out[op] = out[op - d]; } }
  }
  return out.subarray(0, op);
}
async function inflate(src, outLen) {
  if (typeof DecompressionStream === 'function') { try { const r = new Response(new Blob([src]).stream().pipeThrough(new DecompressionStream('deflate'))); return new Uint8Array(await r.arrayBuffer()); } catch (e) { /* sigue con la version propia */ } }
  return inflateSync(src, outLen);
}
