// escena_util.hpp: piezas y materiales propios de la escenografia de ZAFRA (escena, escena2, palancas).
// Camara de los objetos de una sola vista: mira desde +X. En la imagen, +Y es la derecha y +Z es arriba.
#pragma once
#include "sculpt.hpp"
namespace sc {
// azar repetible
struct Rng {
  uint32_t s; explicit Rng(uint32_t seed) : s(seed * 2654435761u + 1234567u) { if (!s) s = 1; for (int i = 0; i < 4; i++) u(); }
  float u() { s ^= s << 13; s ^= s >> 17; s ^= s << 5; return (s & 0xffffff) / float(0x1000000); }
  float r(float a, float b) { return a + (b - a) * u(); }
  int i(int n) { return std::min(n - 1, (int)(u() * n)); }
};
inline float sq(float x) { return x * x; }
inline float fractf(float x) { return x - std::floor(x); }
inline float hyp(float a, float b) { return std::sqrt(a * a + b * b); }
inline V3 V(float x = 0, float y = 0, float z = 0) { return V3(x, y, z); }
// punto en cilindro: angulo en grados (0 = hacia camara, + hacia la derecha de la imagen)
inline V3 cyli(float ang, float r, float z) { return V3(std::cos(rad(ang)) * r, std::sin(rad(ang)) * r, z); }

// ---------- materiales ----------
// mugre que sube desde el piso: apoya la figura
inline MatFn mGround(MatFn f, float h = 7, float k = 0.55f, V3 dirt = hex(0x1a0f10)) {
  return [=](const Ctx& c) { Surf s = f(c); float g = sstep(h, -0.5f, c.w.z + 1.6f * noise(c.w, 0.33f)) * k; s.col = mix(s.col, dirt, g); s.spec *= 1 - g; return s; }; }
// tinte por ruido grande: rompe la uniformidad
inline MatFn mStain(MatFn f, V3 tint, float fr = 0.12f, float k = 0.6f, V3 off = V3()) {
  return [=](const Ctx& c) { Surf s = f(c); float n = fbm(c.w + off, fr, 4) * 0.5f + 0.5f; s.col = mix(s.col, tint, sstep(0.48f, 0.72f, n) * k); return s; }; }
// madera: eje = direccion local de la veta (0=x, 1=y, 2=z)
inline MatFn mWood(V3 dark, V3 light, int axis = 2, float fr = 1.f, float seed = 0, float spec = 0.07f) {
  return [=](const Ctx& c) {
    V3 l = c.l, q = axis == 2 ? l : (axis == 0 ? V3(l.z, l.y, l.x) : V3(l.x, l.z, l.y)); q += V3(seed * 7.1f, seed * 3.7f, seed * 11.3f);
    float warp = fbm(V3(q.x * 0.22f, q.y * 0.22f, q.z * 0.045f), 1, 3), ring = std::sin((q.x + q.y * 0.8f + warp * 5) * 1.9f * fr) * 0.5f + 0.5f;
    float fine = ridge(V3(q.x * 1.25f * fr, q.y * 1.25f * fr, q.z * 0.07f * fr), 1, 3) * 0.5f + 0.5f, big = fbm(V3(q.x * 0.12f, q.y * 0.12f, q.z * 0.04f), 1, 3);
    float ck = sstep(0.80f, 0.94f, ridge(V3(q.x * 0.55f * fr, q.y * 0.55f * fr, q.z * 0.03f), 1, 2) * 0.5f + 0.5f);
    Surf s; float t = sat(0.22f * ring + 0.72f * fine + big * 0.55f); s.col = mix(dark, light, t) * (1 - 0.62f * ck); s.bump = 0.2f * fine + 0.08f * ring - 0.3f * ck; s.spec = spec; s.gloss = 14; return s; }; }
// hierro con oxido que chorrea hacia abajo
inline MatFn mIron(V3 base, V3 rust, float k = 0.4f, float gloss = 34, float fr = 0.4f) {
  return [=](const Ctx& c) { Surf s; float n = fbm(c.w, fr, 4) * 0.5f + 0.5f, st = fbm(V3(c.w.x * 0.9f, c.w.y * 0.9f, c.w.z * 0.10f), 1, 3) * 0.5f + 0.5f, pit = fbm(c.w + V3(9), 1.7f, 2) * 0.5f + 0.5f;
    float r = sstep(1 - k - 0.10f, 1 - k + 0.13f, 0.55f * n + 0.45f * st + 0.10f * (pit - 0.5f)); s.col = mix(base * (0.68f + 0.6f * n), rust * (0.5f + 0.85f * pit), r); s.metal = 0.9f * (1 - r); s.spec = mixf(0.8f, 0.07f, r); s.gloss = mixf(gloss, 6, r); s.bump = 0.05f * pit + 0.10f * pit * r; return s; }; }
// cobre o bronce con verdin en chorreadas
inline MatFn mCopper(V3 base, V3 dark, V3 verd, float k = 0.4f, float gloss = 40) {
  return [=](const Ctx& c) { Surf s; float n = fbm(c.w, 0.33f, 4) * 0.5f + 0.5f, st = fbm(V3(c.w.x * 0.7f, c.w.y * 0.7f, c.w.z * 0.09f) + V3(31), 1, 4) * 0.5f + 0.5f, m = fbm(c.w + V3(5), 1.4f, 2) * 0.5f + 0.5f;
    float v = sstep(1 - k - 0.08f, 1 - k + 0.10f, 0.4f * n + 0.6f * st + 0.12f * (m - 0.5f)); V3 b = mix(dark, base, sat(n * 1.8f - 0.3f)); s.col = mix(b, verd * (0.55f + 0.75f * m), v); s.metal = 1 - v; s.spec = mixf(0.95f, 0.06f, v); s.gloss = mixf(gloss, 5, v); s.bump = 0.07f * m * v + 0.03f * n; return s; }; }
// piedra con grietas
inline MatFn mStone(V3 a, V3 b, V3 crack, float fr = 0.25f, float ck = 0.8f) {
  return [=](const Ctx& c) { Surf s; float n = fbm(c.w, fr, 5) * 0.5f + 0.5f, g = fbm(c.w + V3(17), 1.9f, 2) * 0.5f + 0.5f, r = sstep(0.86f, 0.97f, ridge(c.w + V3(3), fr * 0.55f, 3) * 0.5f + 0.5f) * ck;
    s.col = mix(mix(a, b, sat(n * 1.9f - 0.45f)) * (0.78f + 0.4f * g), crack, r); s.bump = 0.2f * n + 0.12f * g - 0.35f * r; s.spec = 0.06f; s.gloss = 8; return s; }; }
// melaza: oscura y muy brillante
inline MatFn mMelaza(float hot = 0) {
  return [=](const Ctx& c) { Surf s; float n = fbm(c.w, 0.5f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x1c0a08), hex(0x7a3a0e), sat(n * 1.5f - 0.35f)); s.col = mix(s.col, hex(0xb4500e), hot * 0.6f); s.spec = 1.0f; s.gloss = 46; s.metal = 0.35f; s.bump = 0.10f * n; return s; }; }
// arpillera; b = marco de la bolsa para que la trama la acompanie
inline MatFn mBurlap(V3 a, V3 dirt, Bone b, float weave = 2.5f, float dirtK = 0.5f, float seed = 0) {
  return [=](const Ctx& c) { V3 l = b.r.inv(c.w - b.o); V3 n = b.r.inv(c.n); float u, v; if (std::fabs(n.z) > 0.6f) { u = l.x; v = l.y; } else if (std::fabs(n.x) > std::fabs(n.y)) { u = l.y; v = l.z; } else { u = l.x; v = l.z; }
    float w = std::sin(u * weave * 2) * std::sin(v * weave * 2), g = fbm(l + V3(seed * 9), 0.16f, 4) * 0.5f + 0.5f, thr = ridge(V3(u * 0.9f, v * 0.12f, seed), 1, 2) * 0.5f + 0.5f; Surf s;
    s.col = mix(a, dirt, sat((g - (1 - dirtK)) * 3)) * (0.86f + 0.16f * w + 0.12f * thr); s.bump = 0.07f * w + 0.2f * g; s.spec = 0.03f; s.gloss = 4; return s; }; }

// ---------- fuego ----------
// 0 = borde rojo, 1 = centro casi blanco
inline V3 fire(float t) { static const V3 k[7] = {hex(0x7a150b), hex(0xb82c0b), hex(0xee560c), hex(0xff8c18), hex(0xffbc38), hex(0xffe070), hex(0xfff2b4)}; t = sat(t) * 6; int i = std::min(5, (int)t); return mix(k[i], k[i + 1], t - i); }
inline V3 ghost(float t) { static const V3 k[5] = {hex(0x064a4a), hex(0x0c8c7c), hex(0x2cd0a0), hex(0x98f8c8), hex(0xf6fff4)}; t = sat(t) * 4; int i = std::min(3, (int)t); return mix(k[i], k[i + 1], t - i); }
// llama vista desde +X: donde la llama mira a camara es gruesa y clara; el filo es rojo
inline MatFn mFlame(V3 base, float h, float heat = 1) {
  return [=](const Ctx& c) { Surf s; float f = sat(dot(c.n, V3(0.985f, 0, 0.17f))), z = sat((c.w.z - base.z) / h); float t = std::pow(f, 1.25f) * (1.18f - 0.62f * z) * heat + 0.10f * noise(c.w, 0.6f) - 0.05f; s.col = fire(std::max(t, 0.12f)); s.emit = 1.12f; s.spec = 0; s.gloss = 1; return s; }; }
// brasa entre carbones: vetas encendidas sobre negro
inline MatFn mCoal(V3 dark, float fr = 0.45f, float k = 0.5f, float heat = 0.7f) {
  return [=](const Ctx& c) { Surf s; float r = ridge(c.w, fr, 3) * 0.5f + 0.5f, n = fbm(c.w + V3(4), 0.3f, 3) * 0.5f + 0.5f, h = r * 0.75f + n * 0.35f; if (h > 1 - k) { s.col = fire(heat * sat((h - (1 - k)) / k + 0.25f)); s.emit = 1.1f; s.spec = 0; } else { s.col = dark * (0.6f + 0.9f * n); s.spec = 0.05f; s.gloss = 5; } s.bump = 0.35f * n - 0.2f * r; return s; }; }
// llama de lenguas en ciclo de 4 cuadros. c = base, w = ancho, h = alto, ph = fase en radianes. Tres capas en profundidad: los filos rojos de adelante dibujan sobre el amarillo de atras
inline void flame(Model& m, V3 c, float w, float h, float ph, int n, uint32_t seed, float heat = 1, int sparks = 2, float spread = 0) {
  Rng R(seed); auto tongue = [&](V3 a, float hh, float sw, float r, float k) { V3 e = a + V3(0, sw, hh), b = a + V3(0, -sw * 0.55f, hh * 0.42f), q = a + V3(0, sw * 0.35f, hh * 0.66f); m.bez(a, b, q, r, r * 0.62f).k(k); m.bez(q, q + V3(0, sw * 0.7f, hh * 0.12f), e, r * 0.62f, 0.05f).k(k * 0.5f); };
  int F = m.mat(mFlame(c, h, heat)); m.use(F); m.group(); m.ell(c + V3(0, 0, w * 0.22f), V3(w * 0.36f, w * 0.46f, w * 0.40f));
  tongue(c + V3(0, 0, w * 0.16f), h * (0.90f + 0.10f * std::sin(ph)) - w * 0.16f, w * 0.20f * std::sin(ph + 0.6f), w * 0.30f, w * 0.12f);
  for (int i = 0; i < n; i++) { float u = (n > 1 ? i / float(n - 1) * 2 - 1 : 0) + R.r(-0.1f, 0.1f), p1 = R.r(0, 2 * PI), p2 = R.r(0, 2 * PI), al = R.r(0.50f, 0.86f) * (1 - 0.30f * u * u); tongue(c + V3(R.r(-0.2f, 0.1f) * w, u * w * 0.38f, w * 0.14f), h * al * (0.78f + 0.22f * std::sin(ph + p1)), w * 0.14f * std::sin(ph + p2) + u * (w * 0.10f + spread), w * R.r(0.13f, 0.18f), w * 0.07f); }
  int G = m.mat(mFlame(c, h * 0.8f, heat * 1.12f)); m.use(G); for (int i = 0; i < 2 + n / 3; i++) { m.group(); float u = R.r(-0.5f, 0.5f), p1 = R.r(0, 2 * PI), p2 = R.r(0, 2 * PI); m.ell(c + V3(w * 0.34f, u * w * 0.6f, w * 0.20f), V3(w * 0.12f, w * 0.17f, w * 0.18f)); tongue(c + V3(w * 0.34f, u * w * 0.6f, w * 0.16f), h * R.r(0.30f, 0.46f) * (0.75f + 0.25f * std::sin(ph + p1)), w * 0.12f * std::sin(ph + p2), w * 0.13f, w * 0.06f); }
  if (sparks) { m.use(F); m.group(); for (int i = 0; i < sparks; i++) { float f = fractf(ph / (2 * PI) + i / float(sparks)), y = (R.u() - 0.5f) * w * 0.9f + std::sin(ph + i * 2) * w * 0.1f; float s = std::max(0.34f, w * 0.08f * (1 - f * 0.7f)); m.ell(c + V3(0, y, h * (0.90f + 0.28f * f)), V3(s, s, s * 1.7f)); } }
}
// llama chica de vela o farol: gota que se inclina
inline void candleFlame(Model& m, V3 c, float w, float h, float bend) {
  int F = m.mat([=](const Ctx& k) { Surf s; float f = sat(dot(k.n, V3(0.985f, 0, 0.17f))), z = sat((k.w.z - c.z) / h); s.col = fire(0.42f + 0.62f * std::pow(f, 1.1f) - 0.25f * z * z + (z < 0.12f ? -0.25f : 0.f)); s.emit = 1.15f; s.spec = 0; return s; });
  m.group(); m.use(F); m.ell(c + V3(0, 0, h * 0.30f), V3(w * 0.5f, w * 0.5f, h * 0.32f)); m.bez(c + V3(0, 0, h * 0.30f), c + V3(0, bend * 0.2f, h * 0.7f), c + V3(0, bend, h), w * 0.42f, 0.05f).k(w * 0.4f);
}

// vidrio encendido: halo ambar con la llama dibujada adentro. c = pie de la llama, h = alto, w = medio ancho, k = potencia
inline MatFn mGlow(V3 c, float w, float h, float k, float bend = 0) {
  return [=](const Ctx& x) { Surf s; float f = sat(dot(x.n, V3(0.985f, 0, 0.17f))), z = (x.w.z - c.z) / h, y = x.w.y - c.y - bend * sat(z), ww = w * (z < 0.25f ? 0.55f + 1.8f * z : 1.0f) * std::sqrt(std::max(0.f, 1 - sat((z - 0.25f) / 0.8f))); float in = (z > -0.05f && z < 1.05f) ? sstep(0.5f, -0.4f, std::fabs(y) - ww) : 0;
    float halo = 0.18f + 0.40f * std::pow(f, 1.5f) * k + 0.10f * sstep(2.4f * h, 0, hyp(y, x.w.z - c.z - h * 0.4f)); s.col = fire(std::max(halo, in * (0.80f + 0.2f * k))); s.emit = 1.12f; s.spec = 0; return s; }; }

// ---------- piezas ----------
// tubo que pasa por una lista de puntos
inline void tube(Model& m, const std::vector<V3>& p, float r1, float r2, float k = 0, bool closed = false) {
  int n = (int)p.size(); if (n == 2) { m.cone(p[0], p[1], r1, r2).k(k); return; } int g = closed ? n : n - 2;
  for (int i = 0; i < g; i++) { V3 c = p[(i + 1) % n], a = closed ? mix(p[i], p[(i + 1) % n], 0.5f) : (i == 0 ? p[0] : mix(p[i], p[i + 1], 0.5f)), b = closed ? mix(p[(i + 1) % n], p[(i + 2) % n], 0.5f) : (i == g - 1 ? p[n - 1] : mix(p[i + 1], p[i + 2], 0.5f)); m.bez(a, c, b, mixf(r1, r2, i / float(g)), mixf(r1, r2, (i + 1) / float(g))).k(k); }
}
struct P2 { float r, z; };
inline float polyDist(const std::vector<P2>& v, float x, float y) {
  size_t n = v.size(); float d = sq(x - v[0].r) + sq(y - v[0].z), s = 1;
  for (size_t i = 0, j = n - 1; i < n; j = i, i++) { float ex = v[j].r - v[i].r, ey = v[j].z - v[i].z, wx = x - v[i].r, wy = y - v[i].z, t = clampf((wx * ex + wy * ey) / std::max(1e-9f, ex * ex + ey * ey), 0, 1), bx = wx - ex * t, by = wy - ey * t; d = std::min(d, bx * bx + by * by);
    bool c1 = y >= v[i].z, c2 = y < v[j].z, c3 = ex * wy > ey * wx; if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) s = -s; }
  return s * std::sqrt(d);
}
// pieza torneada: perfil abierto (radio, altura) de abajo hacia arriba, cerrado por el eje. b = marco, gira sobre su z
inline Prim& lathe(Model& m, Bone b, std::vector<P2> v, float round = 0.15f, float squash = 1) {
  float z0 = 1e9, z1 = -1e9, rm = 0; for (auto& p : v) { z0 = std::min(z0, p.z); z1 = std::max(z1, p.z); rm = std::max(rm, p.r); }
  std::vector<P2> w = v; w.push_back({-2, v.back().z}); w.push_back({-2, v.front().z}); for (auto& p : w) if (p.r > round) p.r -= round;
  float zc = (z0 + z1) * 0.5f; V3 c = b(0, 0, zc);
  return m.custom(c, hyp(rm * std::max(1.f, squash), (z1 - z0) * 0.5f) + 0.2f, [=](V3 q) { V3 l = b.r.inv(q - b.o); return (polyDist(w, hyp(l.x, l.y / squash), l.z) - round) * std::min(1.f, squash); });
}
// anillo de seccion cualquiera (perfil cerrado que no toca el eje)
inline Prim& ringp(Model& m, Bone b, std::vector<P2> v, float round = 0.1f) {
  float z0 = 1e9, z1 = -1e9, rm = 0; for (auto& p : v) { z0 = std::min(z0, p.z); z1 = std::max(z1, p.z); rm = std::max(rm, p.r); } V3 c = b(0, 0, (z0 + z1) * 0.5f);
  return m.custom(c, hyp(rm, (z1 - z0) * 0.5f) + 0.2f + round, [=](V3 q) { V3 l = b.r.inv(q - b.o); return polyDist(v, hyp(l.x, l.y), l.z) - round; });
}
// corona de n remaches de radio r sobre un cilindro de radio R a la altura z del marco b
inline Prim& rivets(Model& m, Bone b, float R, float z, int n, float r, float off = 0) {
  return m.custom(b(0, 0, z), R + r + 0.1f, [=](V3 q) { V3 l = b.r.inv(q - b.o); float st = 2 * PI / n, a = std::atan2(l.y, l.x) - off; a -= st * std::round(a / st); float h = hyp(l.x, l.y); return len(V3(h * std::cos(a) - R, h * std::sin(a), l.z - z)) - r; });
}
// eslabon ovalado: d = a lo largo, s = hacia los costados anchos
inline Prim& link(Model& m, V3 c, V3 d, V3 s, float le, float r1, float r2) {
  d = norm(d); s = norm(s - d * dot(s, d)); V3 n = cross(d, s);
  return m.custom(c, le + r1 + r2 + 0.05f, [=](V3 q) { V3 e = q - c; float y = std::max(std::fabs(dot(e, d)) - le, 0.f); return hyp(hyp(y, dot(e, s)) - r1, dot(e, n)) - r2; });
}
// cadena por una curva: pos(t) en 0..1. le,r1 = medidas del eslabon; r2 = grosor
inline int chainPath(Model& m, std::function<V3(float)> pos, float le, float r1, float r2, float twist = 45) {
  const int N = 200; std::vector<V3> p(N + 1); std::vector<float> L(N + 1, 0); for (int i = 0; i <= N; i++) { p[i] = pos(i / float(N)); if (i) L[i] = L[i - 1] + len(p[i] - p[i - 1]); }
  float pitch = 2 * (le + r1 - r2); int n = std::max(1, (int)std::lround(L[N] / pitch)); pitch = L[N] / n; int j = 0;
  auto at = [&](float s) { while (j < N - 1 && L[j + 1] < s) j++; while (j > 0 && L[j] > s) j--; return mix(p[j], p[j + 1], sat((s - L[j]) / std::max(1e-5f, L[j + 1] - L[j]))); };
  for (int i = 0; i < n; i++) { V3 a = at(i * pitch), b = at((i + 1) * pitch), d = norm(b - a); V3 u = norm(cross(d, std::fabs(d.x) < 0.9f ? V3(1, 0, 0) : V3(0, 1, 0))), w = cross(d, u); float g = rad(twist + (i & 1) * 90.f); if (i % 4 == 0) m.group(); link(m, (a + b) * 0.5f, d, u * std::cos(g) + w * std::sin(g), le, r1, r2); }
  return n;
}
// engranaje: eje = z de b. R = radio en la raiz, td = alto del diente, e = medio espesor, web = alma hundida, spokes = rayos
inline Prim& gear(Model& m, Bone b, float R, int n, float td, float e, float bore, float hub, float rimW, int spokes, float sw, float web = 0) {
  return m.custom(b.o, hyp(R + td, e * 1.5f) + 0.2f, [=](V3 q) { V3 l = b.r.inv(q - b.o); float r = hyp(l.x, l.y), a = std::atan2(l.y, l.x), st = 2 * PI / n, a2 = a - st * std::round(a / st), px = r * std::cos(a2), py = std::fabs(r * std::sin(a2)), w0 = R * st * 0.30f;
    float tooth = std::max(py - (w0 - (px - R) * 0.28f), px - (R + td)); float d2 = std::min(r - R, tooth); float az = std::fabs(l.z);
    if (r < R - rimW + 1 && r > hub - 1) { float in = std::max(hub - r, r - (R - rimW)); float cut = 1e9; if (spokes) { float ss = 2 * PI / spokes, b2 = a - ss * std::round(a / ss); cut = sw - std::fabs(r * std::sin(b2)); float hole = std::max(in, cut); d2 = std::max(d2, -hole); } if (web > 0) { float g = std::max(in, web - az); d2 = std::max(d2, -std::max(in, -g > 0 ? in : in)); az = in < 0 ? std::max(az, az + e - web) : az; } }
    d2 = std::max(d2, bore - r); float hz = r < hub ? e * 1.45f : e; float dz = az - hz; return ((d2 > 0 && dz > 0) ? hyp(d2, dz) : std::max(d2, dz)) * 0.9f; });
}

// hoja: cinta que sigue una curva. teeth > 0 la parte en foliolos inclinados (helecho, palma)
struct Leaf { V3 a, b, c; float w = 1.2f, th = 0.16f, fold = 0.35f, tipK = 2.2f, base = 0.5f; float gap = 0, duty = 0.6f, slant = 1.0f; V3 up{0, 0, 1}; };
inline void leafLocal(const Leaf& L, V3 q, float& t, float& s, float& n, float& tt) {
  float bt = 0, bd = 1e9; const int N = 9; for (int i = 0; i <= N; i++) { float u = i / (float)N; V3 e = q - bezp(L.a, L.b, L.c, u); float d = dot(e, e); if (d < bd) { bd = d; bt = u; } }
  float st = 0.5f / N; for (int i = 0; i < 5; i++) { float t1 = sat(bt - st), t2 = sat(bt + st); V3 e1 = q - bezp(L.a, L.b, L.c, t1), e2 = q - bezp(L.a, L.b, L.c, t2); float d1 = dot(e1, e1), d2 = dot(e2, e2); if (d1 < bd) { bd = d1; bt = t1; } if (d2 < bd) { bd = d2; bt = t2; } st *= 0.5f; }
  V3 T = norm((L.b - L.a) * (1 - bt) + (L.c - L.b) * bt), S = cross(T, L.up); S = len(S) < 0.05f ? norm(cross(T, V3(0, 1, 0))) : norm(S); V3 K = cross(S, T), e = q - bezp(L.a, L.b, L.c, bt); t = bt; s = dot(e, S); n = dot(e, K); tt = dot(e, T);
}
inline float leafWidth(const Leaf& L, float t) { return L.w * (L.base + (1 - L.base) * sat(t * 4)) * std::max(0.f, 1 - std::pow(t, L.tipK)); }
inline Prim& leaf(Model& m, Leaf L) {
  float LL = (len(L.b - L.a) + len(L.c - L.b) + len(L.c - L.a)) * 0.5f; V3 bc = (L.a + L.c) * 0.25f + L.b * 0.5f; float br = std::max(len(bc - L.a), std::max(len(bc - L.b), len(bc - L.c))) * 0.98f + L.w + 0.3f;
  return m.custom(bc, br, [=](V3 q) { float t, s, n, tt; leafLocal(L, q, t, s, n, tt); float as = std::fabs(s), W = std::max(leafWidth(L, t), t < 0.97f ? 0.36f : 0.24f), ds = as - W; n += L.fold * as; float dn = std::fabs(n) - std::max(L.th, mixf(0.22f, 0.33f, sstep(0.45f, 0.85f, t)));  // punta mas gruesa: de canto no se corta
    if (L.gap > 0 && as > 0.28f && t < 0.90f) { float u = (t * LL + as * L.slant) / L.gap; float g = (std::fabs(fractf(u) - 0.5f) - L.duty * 0.5f) * L.gap * 0.75f; ds = std::max(ds, std::min(g, as - 0.28f)); }
    float o = V3(std::max(ds, 0.f), std::max(dn, 0.f), std::fabs(tt)).x; float d = (ds > 0 || dn > 0 || std::fabs(tt) > 0.02f) ? len(V3(o, std::max(dn, 0.f), tt)) : std::max(ds, dn);
    float nervio = len(V3(s, n - L.fold * as, tt)) - mixf(0.31f, 0.22f, sstep(0.90f, 1.0f, t));  // nervio redondo: une la hoja donde gira de canto
    return std::min(d * 0.72f, nervio); });
}
// material de hoja con nervadura clara y punta seca
inline MatFn mLeaf(Leaf L, V3 dark, V3 light, V3 dry, float dryK = 0.3f, float seed = 0) {
  return [=](const Ctx& c) { float t, s, n, tt; leafLocal(L, c.w, t, s, n, tt); float W = std::max(0.2f, leafWidth(L, t)), u = std::fabs(s) / W, v = ridge(V3(s * 1.6f + seed * 5, t * 2, seed), 1, 2) * 0.5f + 0.5f, g = fbm(c.w + V3(seed * 13), 0.22f, 3) * 0.5f + 0.5f; Surf o;
    o.col = mix(dark, light, sat(v * 0.7f + (g - 0.35f) * 0.8f)); o.col = mix(o.col, light * 1.25f, sstep(0.24f, 0.10f, std::fabs(s)) * 0.7f); o.col = mix(o.col, dry * (0.7f + 0.5f * v), sat(sstep(1 - dryK, 1.05f, t + 0.35f * (g - 0.5f)) + sstep(0.8f, 1.05f, u + 0.3f * (g - 0.5f)) * dryK * 1.2f)); o.bump = 0.08f * v; o.spec = 0.16f; o.gloss = 16; return o; }; }
// sello del Ingenio El Desvelo: luna creciente cruzada por una cania. u a la derecha, v arriba, radio 1. Devuelve 0..1
inline float segT(float x, float y, float ax, float ay, float bx, float by, float w0, float w1) { float ex = bx - ax, ey = by - ay, t = sat(((x - ax) * ex + (y - ay) * ey) / (ex * ex + ey * ey)); return hyp(x - ax - ex * t, y - ay - ey * t) - mixf(w0, w1, t); }
inline float emblem(float u, float v, float soft) {
  float x = 0.36f, d = std::max(hyp(u, v) - 1, 0.70f - hyp(u - 0.40f, v - 0.06f)); float st = std::max(std::fabs(u - x) - 0.13f, std::fabs(v + 0.05f) - 0.92f); if (st < 0 && std::fabs(fractf(v * 1.7f + 0.25f) - 0.5f) > 0.44f) st = 0.05f; d = std::min(d, st);
  for (int i = 0; i < 2; i++) { float g = i ? 1.f : -1.f; d = std::min(d, segT(u, v, x, 0.42f, x + g * 0.36f, 0.86f, 0.10f, 0.09f)); d = std::min(d, segT(u, v, x + g * 0.36f, 0.86f, x + g * 0.62f, 0.56f, 0.09f, 0.03f)); }
  return sstep(soft, -soft, d);
}
// escala uniforme y corrimiento de todo el modelo (piezas, relieve, materiales y luces)
inline void place(Model& m, float k, V3 o = V3()) {
  for (auto& p : m.pr) { bool half = p.kind == BOX || p.kind == ELL; p.a = p.a * k + o; p.b = half ? p.b * k : p.b * k + o; p.c = p.c * k + o; p.bc = p.bc * k + o; p.r1 *= k; p.r2 *= k; p.rnd *= k; p.kk *= k; p.br *= k; p.da *= k; p.soft *= k; p.df /= k; p.dz /= k; if (p.fn) { auto g = p.fn; p.fn = [g, k, o](V3 q) { return g((q - o) / k) * k; }; } if (p.dfn) { auto g = p.dfn; p.dfn = [g, k](V3 l) { return g(l / k); }; } }
  for (auto& mt : m.mats) { auto g = mt.fn; mt.fn = [g, k, o](const Ctx& c) { Ctx d = c; d.l = c.l / k; d.w = (c.w - o) / k; Surf s = g(d); s.bump *= k; return s; }; }
  for (auto& l : m.lights) { l.p = l.p * k + o; l.rad *= k; } for (auto& w : m.weak) { w.p = w.p * k + o; w.r *= k; }
}
// canto rodado o cascote
inline Prim& rock(Model& m, V3 c, V3 r, float seed) { M3 R = rotZ(seed * 77) * rotX(seed * 31); return m.ell(c, r, R).bumpy(0.7f * std::min(r.x, std::min(r.y, r.z)) * 0.35f, 0.32f); }
}  // namespace sc
