// ---------- dibujo con WebGL2: indices de paleta + tabla de luz por bandas ----------
const GLSL_LUZ = `
uniform highp sampler2D uCM; uniform vec4 uL[10]; uniform vec4 uLk[10]; uniform int uNL; uniform float uExtra; uniform vec2 uNiebla;
float bayer(vec2 p){ ivec2 q = ivec2(p) & 3; int i = q.x + q.y * 4; int m[16] = int[16](0,8,2,10,12,4,14,6,3,11,1,9,15,7,13,5); return float(m[i]) / 16.0; }
vec2 luces(vec3 w){ vec2 r = vec2(0.0); for (int i = 0; i < uNL; i++){ vec3 d = w - uL[i].xyz; float k = 1.0 - dot(d, d) * uLk[i].x; if (k > 0.0){ k = k * k * uLk[i].y; if (uLk[i].z > 0.5) r.y += k; else r.x += k; } } return r; }
vec4 tono(int idx, float L, float z, vec2 d, float ob){
  float s = uNiebla.x - L * uNiebla.y - min(0.72, 84.0 / (z + 36.0)) - uExtra - (d.x + d.y);
  vec3 c = texelFetch(uCM, ivec2(idx, int(clamp(s * 31.0, 0.0, 31.0))), 0).rgb; if (idx > 223) return vec4(c, 1.0);
  // la lumbre tira al naranja y la luz mala al verde agua, de a poco segun cuanta llega
  vec2 w = min(d * vec2(1.25, 1.1), vec2(0.8)); c = mix(c, c * vec3(1.26, 0.90, 0.58) + vec3(0.045, 0.012, 0.0), w.x); c = mix(c, c * vec3(0.66, 1.06, 1.02) + vec3(0.0, 0.030, 0.026), w.y); return vec4(c, 1.0); }`;
const Render = {
  gl: null, cv: null, w: 0, h: 0, prog: {}, err: '', quads: 0, f32: new Float32Array(4 * 13 * 6000), nq: 0, tris: 0, faltan: false, fovV: 62, cam: { x: 0, y: 0, z: 46, a: 0, p: 0 }, vp: new Float32Array(16), extra: 0, tinte: [0, 0, 0, 0], calcos: [], niebla: [1.55, 1 / 160],
  init(cv) {
    this.cv = cv; const gl = cv.getContext('webgl2', { alpha: false, antialias: false, depth: true, stencil: false, powerPreference: 'high-performance', preserveDrawingBuffer: false }); if (!gl) { this.err = 'webgl2'; return false; } this.gl = gl; this.recursos(); return true; },
  sh(tipo, src) { const gl = this.gl, s = gl.createShader(tipo); gl.shaderSource(s, src); gl.compileShader(s); if (!gl.getShaderParameter(s, gl.COMPILE_STATUS) && !gl.isContextLost()) throw new Error('shader: ' + gl.getShaderInfoLog(s) + '\n' + src.split('\n').map((l, i) => (i + 1) + ': ' + l).join('\n')); return s; },
  pr(vs, fs) { const gl = this.gl, H = '#version 300 es\nprecision highp float; precision highp int; precision highp sampler2D; precision highp sampler2DArray;\n', p = gl.createProgram(); gl.attachShader(p, this.sh(gl.VERTEX_SHADER, H + vs)); gl.attachShader(p, this.sh(gl.FRAGMENT_SHADER, H + fs)); gl.linkProgram(p); if (!gl.getProgramParameter(p, gl.LINK_STATUS) && !gl.isContextLost()) throw new Error('link: ' + gl.getProgramInfoLog(p)); const u = {}, n = gl.getProgramParameter(p, gl.ACTIVE_UNIFORMS) || 0; for (let i = 0; i < n; i++) { const a = gl.getActiveUniform(p, i), k = a.name.replace('[0]', ''); u[k] = gl.getUniformLocation(p, a.name); } return { p, u }; },
  recursos() {
    const gl = this.gl; const MVS = `
layout(location=0) in vec2 aP; layout(location=1) in vec4 aZ; layout(location=2) in vec4 aT; layout(location=3) in vec4 aX;
uniform mat4 uVP; uniform highp sampler2D uSec; uniform vec4 uCam; uniform vec2 uFw;
out vec2 vUV; out vec3 vW; out float vD; flat out ivec4 vI; flat out float vL;
vec4 S(int i){ return texelFetch(uSec, ivec2(i & 255, i >> 8), 0); }
float H(float r){ int i = int(r + 0.5); vec4 s = S((i >> 2) * 2); int k = i & 3; return k == 0 ? s.x : s.y; }
void main(){
  float z = aZ.w; if (aZ.x >= 0.0){ float a = H(aZ.x); if (aZ.z > 0.5){ float b = H(aZ.y); a = aZ.z > 1.5 ? min(a, b) : max(a, b); } z += a; }
  int fl = int(aX.x + 0.5); int si = int(aX.y + 0.5); vec4 s0 = S(si * 2); vec4 s1 = S(si * 2 + 1);
  if ((fl & 1) != 0) vUV = vec2(aP.x, -aP.y) * 2.0 + ((fl & 8) != 0 ? s1.xy : vec2(0.0)); else { float an = aT.z; if (aT.y >= 0.0) an += H(aT.y); vUV = vec2(aT.x, (an - z) * 2.0); }
  vW = vec3(aP, z); vec2 d = aP - uCam.xy; vD = max(dot(d, uFw), 1.0); vL = s0.z + aX.z; vI = ivec4(int(aT.w + 0.5), int(aX.w + 0.5) & 1023, int(aX.w + 0.5) >> 10, fl); gl_Position = uVP * vec4(vW, 1.0); }`;
    const MFS = `
in vec2 vUV; in vec3 vW; in float vD; flat in ivec4 vI; flat in float vL; uniform highp sampler2DArray uTex; uniform float uT; uniform float uLod; out vec4 o;` + GLSL_LUZ + `
void main(){
  vec2 uv = vUV; if ((vI.w & 2) != 0) uv += floor(vec2(sin(vUV.y * 0.049 + uT * 1.7) * 5.0 + sin(vUV.y * 0.098 - uT * 1.1) * 3.0, sin(vUV.x * 0.049 + uT * 1.3) * 5.0));
  vec2 a = dFdx(vUV), b = dFdy(vUV); float m = max(min(dot(a, a), dot(b, b)), max(dot(a, a), dot(b, b)) * 0.09); int l = clamp(int(0.5 * log2(max(m, 1e-6)) + uLod), 0, 4);
  ivec2 p = ivec2(floor(uv)) & vI.yz; int c = vI.x + (p.y >> 7) * ((vI.y + 1) >> 7) + (p.x >> 7);
  int i = int(texelFetch(uTex, ivec3((p & 127) >> l, c), l).r * 255.0 + 0.5);
#ifdef MASCARA
  if (i == 0) discard;
#endif
  float ob = bayer(gl_FragCoord.xy); o = vec4(tono(i, vL, vD, luces(vW), ob).rgb, 1.0); }`;
    const QVS = `
layout(location=0) in vec3 aP; layout(location=1) in vec2 aUV; layout(location=2) in vec4 aA; layout(location=3) in vec4 aC;
uniform mat4 uVP; uniform vec4 uCam; uniform vec2 uFw; uniform float u2D; uniform vec4 uL[10]; uniform vec4 uLk[10]; uniform int uNL;
out vec2 vUV; flat out vec4 vA; flat out vec3 vE;
void main(){ vUV = aUV; vA = aA; gl_Position = uVP * vec4(aP, 1.0); vec2 r = vec2(0.0); float D = 30.0;
  if (u2D < 0.5){ D = max(dot(aC.xy - uCam.xy, uFw), 1.0); vec3 v = aP - uCam.xyz; float n = length(v); vec4 q = uVP * vec4(aP - v / max(n, 1.0) * min(aC.w, n * 0.5), 1.0); gl_Position.z = q.z / q.w * gl_Position.w; }
  vec3 w = u2D < 0.5 ? aC.xyz : uCam.xyz; for (int i = 0; i < uNL; i++){ vec3 d = w - uL[i].xyz; float k = 1.0 - dot(d, d) * uLk[i].x; if (k > 0.0){ k = k * k * uLk[i].y; if (uLk[i].z > 0.5) r.y += k; else r.x += k; } }
  vE = vec3(D, r * (u2D < 0.5 ? 0.62 : 0.8)); }`;
    const QFS = `
in vec2 vUV; flat in vec4 vA; flat in vec3 vE; uniform highp sampler2DArray uAt; uniform highp sampler2D uRam; uniform float uLodS; out vec4 o;` + GLSL_LUZ + `
void main(){ int i; float ob = bayer(gl_FragCoord.xy); if (vA.w < 0.999 && ob >= vA.w) discard;
  if (vA.x < -0.5) i = int(vUV.x + 0.5); else { vec2 a = dFdx(vUV), b = dFdy(vUV); int l = clamp(int(0.5 * log2(max(max(dot(a, a), dot(b, b)), 1e-6)) + uLodS), 0, 2); i = int(texelFetch(uAt, ivec3(ivec2(floor(vUV)) >> l, int(vA.x + 0.5)), l).r * 255.0 + 0.5); }
  if (i == 0) discard; int v = int(vA.z + 0.5); if (v > 0) i = int(texelFetch(uRam, ivec2(i, v), 0).r * 255.0 + 0.5);
  if (vA.y > 900.0) { o = vec4(texelFetch(uCM, ivec2(i, clamp(int(vA.y) - 1000, 0, 31)), 0).rgb, 1.0); return; } o = vec4(tono(i, vA.y, vE.x, vE.yz, ob).rgb, 1.0); }`;
    const FVS = `out vec2 vP; void main(){ vec2 p = vec2((gl_VertexID << 1) & 2, gl_VertexID & 2); vP = p * 2.0 - 1.0; gl_Position = vec4(vP, 1.0, 1.0); }`;
    const CFS = `in vec2 vP; uniform highp sampler2D uCie; uniform highp sampler2D uCM; uniform vec4 uR; uniform vec4 uDir; uniform float uBri; out vec4 o;
void main(){ vec3 d = vec3(uDir.x * uDir.z, uDir.y * uDir.z, uDir.w) + vec3(uDir.y, -uDir.x, 0.0) * vP.x * uR.x + vec3(-uDir.x * uDir.w, -uDir.y * uDir.w, uDir.z) * vP.y * uR.y;
  float u = fract(-atan(d.y, d.x) / 6.28318530718) * 1024.0; float v = 213.0 - d.z / max(length(d.xy), 1e-3) * 162.97; int i = int(texelFetch(uCie, ivec2(int(u) & 1023, int(clamp(v, 0.0, 255.0))), 0).r * 255.0 + 0.5); o = vec4(texelFetch(uCM, ivec2(i, int(uBri)), 0).rgb, 1.0); }`;
    const TFS = `in vec2 vP; uniform vec4 uC; out vec4 o; void main(){ o = uC; }`;
    this.prog = { m: this.pr(MVS, MFS), k: this.pr(MVS, '#define MASCARA\n' + MFS), q: this.pr(QVS, QFS), c: this.pr(FVS, CFS), t: this.pr(FVS, TFS) };
    this.vacio = gl.createVertexArray(); this.vaoM = gl.createVertexArray(); this.vboM = gl.createBuffer(); this.vaoQ = gl.createVertexArray(); this.vboQ = gl.createBuffer(); this.iboQ = gl.createBuffer();
    gl.bindVertexArray(this.vaoM); gl.bindBuffer(gl.ARRAY_BUFFER, this.vboM); [[0, 2, 0], [1, 4, 8], [2, 4, 24], [3, 4, 40]].forEach(([l, n, o]) => { gl.enableVertexAttribArray(l); gl.vertexAttribPointer(l, n, gl.FLOAT, false, 56, o); });
    gl.bindVertexArray(this.vaoQ); gl.bindBuffer(gl.ARRAY_BUFFER, this.vboQ); gl.bufferData(gl.ARRAY_BUFFER, this.f32.byteLength, gl.DYNAMIC_DRAW); [[0, 3, 0], [1, 2, 12], [2, 4, 20], [3, 4, 36]].forEach(([l, n, o]) => { gl.enableVertexAttribArray(l); gl.vertexAttribPointer(l, n, gl.FLOAT, false, 52, o); });
    const ix = new Uint16Array(6 * 6000); for (let i = 0; i < 6000; i++) { const v = i * 4; ix.set([v, v + 1, v + 2, v, v + 2, v + 3], i * 6); } gl.bindBuffer(gl.ELEMENT_ARRAY_BUFFER, this.iboQ); gl.bufferData(gl.ELEMENT_ARRAY_BUFFER, ix, gl.STATIC_DRAW); gl.bindVertexArray(null);
    this.texturas(); },
  texturas() {
    const gl = this.gl; gl.pixelStorei(gl.UNPACK_ALIGNMENT, 1); const tx = (t, min = gl.NEAREST, wrap = gl.CLAMP_TO_EDGE) => { const x = gl.createTexture(); gl.bindTexture(t, x); gl.texParameteri(t, gl.TEXTURE_MIN_FILTER, min); gl.texParameteri(t, gl.TEXTURE_MAG_FILTER, gl.NEAREST); gl.texParameteri(t, gl.TEXTURE_WRAP_S, wrap); gl.texParameteri(t, gl.TEXTURE_WRAP_T, wrap); return x; };
    const A2 = gl.TEXTURE_2D_ARRAY, T2 = gl.TEXTURE_2D; gl.activeTexture(gl.TEXTURE0);
    this.tTex = tx(A2, gl.NEAREST_MIPMAP_NEAREST); gl.texStorage3D(A2, 5, gl.R8, 128, 128, Arte.capas); for (let c = 0; c < Arte.capas; c++) { let p = Arte.tpix.subarray(c * 16384, (c + 1) * 16384), w = 128; for (let l = 0; l < 5; l++) { gl.texSubImage3D(A2, l, 0, 0, c, w, w, 1, gl.RED, gl.UNSIGNED_BYTE, p); if (l < 4) p = Arte.mitad(p, w, w); w >>= 1; } }
    this.tAt = tx(A2, gl.NEAREST_MIPMAP_NEAREST); gl.texStorage3D(A2, 3, gl.R8, PAG, PAG, Math.max(1, Arte.pags.length)); Arte.pags.forEach((P, c) => { let p = P, w = PAG; for (let l = 0; l < 3; l++) { gl.texSubImage3D(A2, l, 0, 0, c, w, w, 1, gl.RED, gl.UNSIGNED_BYTE, p); if (l < 2) p = Arte.mitad(p, w, w); w >>= 1; } });
    this.tCM = tx(T2); gl.texImage2D(T2, 0, gl.RGBA8, 256, 32 * Arte.nBancos, 0, gl.RGBA, gl.UNSIGNED_BYTE, Arte.luz);
    this.tRam = tx(T2); gl.texImage2D(T2, 0, gl.R8, 256, 16, 0, gl.RED, gl.UNSIGNED_BYTE, REMAPA);
    this.tSec = tx(T2); this.secD = new Float32Array(256 * 8 * 4); gl.texImage2D(T2, 0, gl.RGBA32F, 256, 8, 0, gl.RGBA, gl.FLOAT, this.secD); this.tCie = tx(T2); this.cieloN = ''; },
  cielo(nombre) { const gl = this.gl, p = Arte.meta.pics[nombre]; if (this.cieloN === nombre) return; this.cieloN = nombre; gl.activeTexture(gl.TEXTURE0); gl.bindTexture(gl.TEXTURE_2D, this.tCie); let d; if (p) d = Arte.pic.subarray(p[0], p[0] + p[1] * p[2]); else { d = new Uint8Array(1024 * 256); for (let y = 0; y < 256; y++) for (let x = 0; x < 1024; x++) d[y * 1024 + x] = y > 212 ? 193 : 193 + clamp((y / 26 + ((x ^ y) & 1) * 0.5) | 0, 0, 7); } gl.texImage2D(gl.TEXTURE_2D, 0, gl.R8, 1024, 256, 0, gl.RED, gl.UNSIGNED_BYTE, d); },
  // ---- geometria fija del nivel ----
  nivel(W, cielo) {
    this.W = W; const op = [], ma = []; const F = s => s * 4, C = s => s * 4 + 1; const dim = t => (t[1] - 1) + ((t[2] - 1) << 10);
    const quad = (L, R, zb, zt, uL, uR, an, t, sec, sh, fl = 0) => { const v = t[3] ? ma : op, m = dim(t); const P = (p, z, u) => v.push(p[0], p[1], z[0], z[1], z[2], z[3], u * 2, an[0], an[1], t[0], fl, sec, sh, m); P(L, zb, uL); P(R, zb, uR); P(R, zt, uR); P(L, zb, uL); P(R, zt, uR); P(L, zt, uL); };
    const K = z => [-1, 0, 0, z];
    // tramo recto comun: centra los pedazos de textura contra las esquinas
    const tramos = new Map(); const clave = (L, s) => { const tx = L.dx / L.len, ty = L.dy / L.len, k = (tx > 1e-6 || (Math.abs(tx) <= 1e-6 && ty > 0)) ? 1 : -1, ux = tx * k, uy = ty * k; return [s + '|' + Math.round(ux * 500) + '|' + Math.round(uy * 500) + '|' + Math.round((-uy * L.x1 + ux * L.y1) * 2), L.x1 * ux + L.y1 * uy, L.x2 * ux + L.y2 * uy]; };
    for (const L of W.lineas) for (const s of L.b >= 0 && L.b !== L.f ? [L.f, L.b] : [L.f]) { const [k, a, b] = clave(L, s); const r = tramos.get(k); const lo = Math.min(a, b), hi = Math.max(a, b); if (!r) tramos.set(k, [lo, hi]); else { r[0] = Math.min(r[0], lo); r[1] = Math.max(r[1], hi); } }
    const corre = (L, s, ancho) => { const [k, a, b] = clave(L, s), r = tramos.get(k), m = (r[1] - r[0]) % ancho; const o = r[0] + (m > 0.01 && ancho - m > 0.01 ? m / 2 : 0); return { o, a: a - o, b: b - o }; };
    for (const L of W.lineas) {
      const A = W.sec[L.f], B = L.b >= 0 ? W.sec[L.b] : null, p1 = [L.x1, L.y1], p2 = [L.x2, L.y2]; const cont = Math.abs(L.dx) > Math.abs(L.dy) * 3 ? -14 : Math.abs(L.dy) > Math.abs(L.dx) * 3 ? 10 : 0;
      const lados = B && B !== A ? [[A, B, p2, p1, -1], [B, A, p1, p2, 1]] : [[A, B, p2, p1, -1]];
      for (const [X, Y, Lp, Rp, dir] of lados) {
        const cara = (tex, zb, zt, an, ajusta, sec = X.i) => { const t = Arte.t(tex), w = t[1] / 2; let uL, uR; if (ajusta) { const n = Math.max(1, Math.round(L.len / w)); uL = 0; uR = n * w; } else { const c = corre(L, X.i, w); const s1 = c.a, s2 = c.b; const inv = dir < 0 ? (s2 > s1) : (s1 > s2); const i = dir < 0 ? s2 : s1, d = dir < 0 ? s1 : s2; uL = inv ? -i : i; uR = inv ? -d : d; } quad(Lp, Rp, zb, zt, uL, uR, an(t[2] / 2), t, sec, cont); };
        const cimaX = X.cielo && X.muro ? X.muro : null;
        const tapa = Y && Y.cielo && X.cielo; const texM = L.tex && !L.fit ? L.tex : X.w;
        if (!Y) { const zt = cimaX !== null ? K(cimaX) : [C(X.i), 0, 0, 0]; const an = L.fit ? (h => [-1, X.f0 + h + (L.fit.z || 0)]) : (h => [-1, X.f0 + h]); cara(L.fit ? L.fit.tex : texM, [F(X.i), 0, 0, 0], zt, an, !!L.fit);
          // cara de afuera del edificio
          const te = X.cielo ? X.w : X.ext, zc = X.cielo ? (cimaX !== null ? K(cimaX) : [C(X.i), 0, 0, 0]) : K(X.c0 + 8); const t = Arte.t(te), c = corre(L, X.i, t[1] / 2); const fw = [Rp, Lp]; quad(fw[0], fw[1], K(X.f0 - 16), zc, c.a, c.a + L.len, [-1, X.f0 + t[2] / 2], t, X.i, cont - 10); }
        else if (Y !== X) {
          // escalon de abajo
          cara(Y.wl || X.wl || texM, [F(X.i), 0, 0, 0], [F(X.i), F(Y.i), 1, 0], h => [F(Y.i), 0], !!Y.monta && false);
          if (!tapa) { const pu = Y.puerta; const alto = cimaX !== null ? K(Math.max(cimaX, Y.cielo ? 0 : Y.c0 + 8)) : [C(X.i), 0, 0, 0]; cara(Y.wu || X.wu || texM, cimaX !== null ? [C(Y.i), C(X.i), 2, 0] : [C(X.i), C(Y.i), 2, 0], alto, pu || Y.prensa ? h => [C(Y.i), h] : h => [-1, X.f0 + h], !!pu); }
          for (const l of Y.losas) if (!X.losas.some(m => m.b === l.b && m.t === l.t)) cara(l.tex, K(l.b), K(l.t), h => [-1, l.t], false); }
      }
      if (L.malla) { const m = L.malla, t = Arte.t(m.tex), a = [F(A.i), F((B || A).i), 1, m.z], b = [F(A.i), F((B || A).i), 1, m.z + m.alto], ref = [F(A.i), m.z + Math.max(m.alto, 0)]; const c = corre(L, A.i, t[1] / 2); const T = [t[0], t[1], t[2], 1]; quad(p2, p1, a, b, c.b, c.a, ref, T, A.i, cont); quad(p1, p2, a, b, c.a, c.b, ref, T, (B || A).i, cont); }
    }
    // pisos, techos, losas y tejados
    const tri = (t, z, tex, sec, arriba, fl = 0, sh = 0) => { const T = Arte.t(tex), v = T[3] ? ma : op, m = dim(T); const p = arriba ? [[t.ax, t.ay], [t.bx, t.by], [t.cx, t.cy]] : [[t.ax, t.ay], [t.cx, t.cy], [t.bx, t.by]]; for (const q of p) v.push(q[0], q[1], z[0], z[1], z[2], z[3], 0, 0, 0, T[0], 1 | fl, sec, sh, m); };
    for (const t of W.tris) { const s = W.sec[t.s]; tri(t, [F(s.i), 0, 0, 0], s.ft, s.i, true, (s.liq ? 2 : 0) | (s.sx || s.sy ? 8 : 0)); if (!s.cielo) { tri(t, [C(s.i), 0, 0, 0], s.ct, s.i, false); tri(t, K(s.c0 + 8), 'TECHO_C', s.i, true, 0, -30); } for (const l of s.losas) { tri(t, K(l.t), l.ft, s.i, true); tri(t, K(l.b), l.ct, s.i, false); } }
    const gl = this.gl; this.nOp = op.length / 14; this.nMa = ma.length / 14; this.tris = (this.nOp + this.nMa) / 3; const f = new Float32Array(op.length + ma.length); f.set(op); f.set(ma, op.length); this.geo = f; gl.bindBuffer(gl.ARRAY_BUFFER, this.vboM); gl.bufferData(gl.ARRAY_BUFFER, f, gl.STATIC_DRAW); this.cielo(cielo || 'CIELO_QUEMA'); this.calcos.length = 0; },
  tam(w, h) { if (this.cv.width !== w || this.cv.height !== h) { this.cv.width = w; this.cv.height = h; } this.w = w; this.h = h; },
  // ---- cuadro ----
  camara(x, y, z, a, p, fov = this.fovV, rol = 0) {
    const c = this.cam; c.x = x; c.y = y; c.z = z; c.a = a; c.p = p; const ty = Math.tan(rad(fov) / 2), tx = ty * this.w / this.h; c.tx = tx; c.ty = ty; const ca = Math.cos(a), sa = Math.sin(a), cp = Math.cos(p), sp = Math.sin(p); c.ca = ca; c.sa = sa; let R = [sa, -ca, 0]; const F = [ca * cp, sa * cp, sp]; let U = [-ca * sp, -sa * sp, cp]; if (rol) { const cr = Math.cos(rol), sr = Math.sin(rol); const r2 = R.map((v, i) => v * cr + U[i] * sr), u2 = U.map((v, i) => v * cr - R[i] * sr); R = r2; U = u2; }
    const n = 3, f = 9000, A = (f + n) / (n - f), B = 2 * f * n / (n - f), t = v => -(v[0] * x + v[1] * y + v[2] * z), m = this.vp; const row = (v, k) => [v[0] * k, v[1] * k, v[2] * k, t(v) * k]; const X = row(R, 1 / tx), Y = row(U, 1 / ty), W = row(F, 1), Z = [-A * F[0], -A * F[1], -A * F[2], -A * t(F) + B]; for (let i = 0; i < 4; i++) { m[i * 4] = X[i]; m[i * 4 + 1] = Y[i]; m[i * 4 + 2] = Z[i]; m[i * 4 + 3] = W[i]; } c.F = F; c.R = R; c.U = U; this.nq = 0; this.nq0 = 0; },
  // agrega un cuadrilatero. esquinas: abajo-izq, abajo-der, arriba-der, arriba-izq
  _q(p, u0, v0, u1, v1, pag, L, vari, alfa, cx, cy, cz, sesgo) { if (this.nq >= 6000) return; const f = this.f32; let o = this.nq++ * 52; const U = [u0, u1, u1, u0], V = [v1, v1, v0, v0]; for (let i = 0; i < 4; i++) { f[o] = p[i * 3]; f[o + 1] = p[i * 3 + 1]; f[o + 2] = p[i * 3 + 2]; f[o + 3] = U[i]; f[o + 4] = V[i]; f[o + 5] = pag; f[o + 6] = L; f[o + 7] = vari; f[o + 8] = alfa; f[o + 9] = cx; f[o + 10] = cy; f[o + 11] = cz; f[o + 12] = sesgo; o += 13; } },
  // sprite parado en el mundo. L: luz del sector (o 1000+fila para luz fija)
  sprite(nombre, fr, rot, x, y, z, L, o = {}) {
    const s = Arte.spr[nombre], q = Arte.cuadro(nombre, fr, rot); if (!s) return; const fl = o.espejo ? !Arte.flip : Arte.flip, k = (o.esc || 1) / s.ppu, c = this.cam; let l = (fl ? -(q.w - q.ax) : -q.ax) * k, r = l + q.w * k; let zt = z + q.ay * k, zb = zt - q.h * k; if (o.piso !== undefined && zb < o.piso) { const s2 = Math.min(4, o.piso - zb); zb += s2; zt += s2; } const sa = c.sa, ca = c.ca; const p = this._p || (this._p = new Float64Array(12)); p[0] = x + sa * l; p[1] = y - ca * l; p[2] = zb; p[3] = x + sa * r; p[4] = y - ca * r; p[5] = zb; p[6] = p[3]; p[7] = p[4]; p[8] = zt; p[9] = p[0]; p[10] = p[1]; p[11] = zt;
    this._q(p, fl ? q.x + q.w : q.x, q.y, fl ? q.x : q.x + q.w, q.y + q.h, q.pag, L, o.vari || 0, o.alfa ?? 1, x, y, z + (o.zl ?? 28), o.sesgo ?? 10); },
  // particula de un solo color, siempre de frente
  punto(x, y, z, t, idx, L) { const c = this.cam, h = t / 2, p = this._p || (this._p = new Float64Array(12)); const a = c.sa * h, b = -c.ca * h; p[0] = x - a; p[1] = y - b; p[2] = z - h; p[3] = x + a; p[4] = y + b; p[5] = z - h; p[6] = x + a; p[7] = y + b; p[8] = z + h; p[9] = x - a; p[10] = y - b; p[11] = z + h; this._q(p, idx, 0, idx, 0, -1, L, 0, 1, x, y, z, 1); },
  // calco pegado a una pared (normal nx,ny) o al piso
  calco(d) { const s = Arte.spr[d.spr]; if (!s) return; const q = Arte.cuadro(d.spr, d.fr, 0), k = (d.esc || 1) / s.ppu, p = this._p || (this._p = new Float64Array(12)); const l = -q.ax * k, r = l + q.w * k, t = q.ay * k, b = t - q.h * k;
    if (d.piso) { const ca = Math.cos(d.ang), sa = Math.sin(d.ang), P = (i, u, v) => { p[i * 3] = d.x + ca * u - sa * v; p[i * 3 + 1] = d.y + sa * u + ca * v; p[i * 3 + 2] = d.z + 0.15; }; P(0, l, b); P(1, r, b); P(2, r, t); P(3, l, t); }
    else { const ux = -d.ny, uy = d.nx, P = (i, u, v) => { p[i * 3] = d.x + ux * u + d.nx * 0.4; p[i * 3 + 1] = d.y + uy * u + d.ny * 0.4; p[i * 3 + 2] = d.z + v; }; P(0, l, b); P(1, r, b); P(2, r, t); P(3, l, t); }
    this._q(p, q.x, q.y, q.x + q.w, q.y + q.h, q.pag, d.L, 0, d.alfa ?? 1, d.x, d.y, d.z, 1.5); },
  // separa lo que va con profundidad de lo que se dibuja encima
  capa2D() { this.nq0 = this.nq; },
  // cuadro 2D en pixeles virtuales: x,y = esquina superior izquierda en el lienzo de alto `h`
  img(nombre, fr, x, y, o = {}) { const q = Arte.cuadro(nombre, fr, 0), e = o.esc || 1, p = this._p || (this._p = new Float64Array(12)); if (o.ancla) { x -= q.ax * e; y -= q.ay * e; } const x1 = x + q.w * e, y1 = y + q.h * e; const w = this.w, h = this.h; const X = v => v / w * 2 - 1, Y = v => 1 - v / h * 2; p[0] = X(x); p[1] = Y(y1); p[2] = 0; p[3] = X(x1); p[4] = Y(y1); p[5] = 0; p[6] = X(x1); p[7] = Y(y); p[8] = 0; p[9] = X(x); p[10] = Y(y); p[11] = 0; const fl = !!o.espejo; this._q(p, fl ? q.x + q.w : q.x, q.y, fl ? q.x : q.x + q.w, q.y + q.h, q.pag, o.L ?? 1000, o.vari || 0, o.alfa ?? 1, 0, 0, 0, 0); },
  // recorte directo de una pagina del atlas (letras) o rectangulo liso
  reg(pag, sx, sy, sw, sh, x, y, w, h, o = {}) { const p = this._p || (this._p = new Float64Array(12)), W = this.w, H = this.h, X = v => v / W * 2 - 1, Y = v => 1 - v / H * 2; p[0] = X(x); p[1] = Y(y + h); p[2] = 0; p[3] = X(x + w); p[4] = Y(y + h); p[5] = 0; p[6] = X(x + w); p[7] = Y(y); p[8] = 0; p[9] = X(x); p[10] = Y(y); p[11] = 0; this._q(p, sx, sy, sx + sw, sy + sh, pag, o.L ?? 1000, o.vari || 0, o.alfa ?? 1, 0, 0, 0, 0); },
  caja(x, y, w, h, idx, alfa = 1) { this.reg(-1, idx, 0, 0, 0, x, y, w, h, { alfa }); },
  luces: [],  // {x,y,z,r,i,fria}
  uniLuz(P) { const gl = this.gl, n = Math.min(10, this.luces.length), a = this._la || (this._la = new Float32Array(40)), b = this._lb || (this._lb = new Float32Array(40)); for (let i = 0; i < n; i++) { const l = this.luces[i]; a[i * 4] = l.x; a[i * 4 + 1] = l.y; a[i * 4 + 2] = l.z; b[i * 4] = 1 / (l.r * l.r); b[i * 4 + 1] = l.i; b[i * 4 + 2] = l.fria ? 1 : 0; } gl.uniform1i(P.u.uNL, n); if (n) { gl.uniform4fv(P.u.uL, a); gl.uniform4fv(P.u.uLk, b); } gl.uniform1f(P.u.uExtra, this.extra); gl.uniform2f(P.u.uNiebla, this.niebla[0], this.niebla[1]); },
  dibujar(t) {
    const gl = this.gl, c = this.cam, W = this.W; if (gl.isContextLost()) return; const U = (i, tipo, x) => { gl.activeTexture(gl.TEXTURE0 + i); gl.bindTexture(tipo, x); };
    // alturas, luces y corrimiento de cada sector
    const D = this.secD; for (const s of W.sec) { const o = s.i * 8; D[o] = s.f; D[o + 1] = s.c; D[o + 2] = W.luz(s.i, t); D[o + 3] = 0; if (s.sx || s.sy) { D[o + 4] = Math.floor(-s.sx * t * 2) % 256; D[o + 5] = Math.floor(s.sy * t * 2) % 256; } else if (s.liq) { D[o + 4] = 0; D[o + 5] = 0; } }
    const filas = Math.min(8, Math.ceil(W.sec.length * 2 / 256)); U(0, gl.TEXTURE_2D, this.tSec); gl.texSubImage2D(gl.TEXTURE_2D, 0, 0, 0, 256, filas, gl.RGBA, gl.FLOAT, D.subarray(0, filas * 1024));
    U(1, gl.TEXTURE_2D_ARRAY, this.tTex); U(2, gl.TEXTURE_2D, this.tCM); U(3, gl.TEXTURE_2D_ARRAY, this.tAt); U(4, gl.TEXTURE_2D, this.tRam); U(5, gl.TEXTURE_2D, this.tCie);
    gl.viewport(0, 0, this.w, this.h); gl.disable(gl.BLEND); gl.depthMask(true); gl.clear(gl.DEPTH_BUFFER_BIT);
    // cielo
    let P = this.prog.c; gl.useProgram(P.p); gl.bindVertexArray(this.vacio); gl.disable(gl.DEPTH_TEST); gl.disable(gl.CULL_FACE); gl.uniform1i(P.u.uCie, 5); gl.uniform1i(P.u.uCM, 2); gl.uniform4f(P.u.uR, c.tx, c.ty, 0, 0); gl.uniform4f(P.u.uDir, c.ca, c.sa, Math.cos(c.p), Math.sin(c.p)); gl.uniform1f(P.u.uBri, this.briCielo || 0); gl.drawArrays(gl.TRIANGLES, 0, 3);
    // mundo
    gl.enable(gl.DEPTH_TEST); gl.depthFunc(gl.LEQUAL); gl.enable(gl.CULL_FACE); gl.cullFace(gl.BACK); gl.bindVertexArray(this.vaoM);
    for (const [k, ini, n] of [['m', 0, this.nOp], ['k', this.nOp, this.nMa]]) { if (!n) continue; P = this.prog[k]; gl.useProgram(P.p); gl.uniformMatrix4fv(P.u.uVP, false, this.vp); gl.uniform1i(P.u.uSec, 0); gl.uniform1i(P.u.uTex, 1); gl.uniform1i(P.u.uCM, 2); gl.uniform4f(P.u.uCam, c.x, c.y, c.z, 0); gl.uniform2f(P.u.uFw, c.ca, c.sa); gl.uniform1f(P.u.uT, t % 1000); gl.uniform1f(P.u.uLod, 0.1); this.uniLuz(P); gl.drawArrays(gl.TRIANGLES, ini, n); }
    // sprites, calcos y particulas; despues, el arma y los carteles
    if (this.nq) { P = this.prog.q; gl.useProgram(P.p); gl.disable(gl.CULL_FACE); gl.bindVertexArray(this.vaoQ); gl.bindBuffer(gl.ARRAY_BUFFER, this.vboQ); gl.bufferSubData(gl.ARRAY_BUFFER, 0, this.f32.subarray(0, this.nq * 52)); gl.uniform1i(P.u.uAt, 3); gl.uniform1i(P.u.uCM, 2); gl.uniform1i(P.u.uRam, 4); gl.uniform4f(P.u.uCam, c.x, c.y, c.z, 0); gl.uniform2f(P.u.uFw, c.ca, c.sa); gl.uniform1f(P.u.uLodS, 0.0); this.uniLuz(P);
      if (this.nq0) { gl.uniform1f(P.u.u2D, 0); gl.uniformMatrix4fv(P.u.uVP, false, this.vp); gl.drawElements(gl.TRIANGLES, this.nq0 * 6, gl.UNSIGNED_SHORT, 0); }
      if (this.tinte[3] > 0.004) { this.lavado(); gl.useProgram(P.p); gl.bindVertexArray(this.vaoQ); }
      if (this.nq > this.nq0) { gl.disable(gl.DEPTH_TEST); gl.uniform1f(P.u.u2D, 1); gl.uniformMatrix4fv(P.u.uVP, false, this.ID); gl.drawElements(gl.TRIANGLES, (this.nq - this.nq0) * 6, gl.UNSIGNED_SHORT, this.nq0 * 12); } }
    gl.bindVertexArray(null); },
  // manda a la placa lo que juntaron la vista y el tablero
  dibujar2D() { this.dibujar(Vista.t); },
  ID: new Float32Array([1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1, 0, 0, 0, 0, 1]),
  lavado() { const gl = this.gl, P = this.prog.t, c = this.tinte; gl.disable(gl.DEPTH_TEST); gl.enable(gl.BLEND); gl.blendFunc(gl.SRC_ALPHA, gl.ONE_MINUS_SRC_ALPHA); gl.useProgram(P.p); gl.bindVertexArray(this.vacio); gl.uniform4f(P.u.uC, c[0], c[1], c[2], c[3]); gl.drawArrays(gl.TRIANGLES, 0, 3); gl.disable(gl.BLEND); },
};
