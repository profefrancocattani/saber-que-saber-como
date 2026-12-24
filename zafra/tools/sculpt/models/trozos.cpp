// Trozos: pedazos chicos que saltan cuando revienta un enemigo. Cuatro cuadros de giro por pieza.
// q: dither=0.018 contrast=1.14 sat=1.14 sharpen=0.45
// Cada pieza se arma en su propio marco (centro en el origen) y se gira 90 grados por cuadro sobre un eje oblicuo.
#include "../rig.hpp"
using namespace sc;

// giro de g grados alrededor de un eje cualquiera
static M3 giro(V3 e, float g) { e = norm(e); float c = std::cos(rad(g)), s = std::sin(rad(g)); auto f = [&](V3 v) { return v * c + cross(e, v) * s + e * (dot(e, v) * (1 - c)); }; M3 R; R.a = f(V3(1, 0, 0)); R.b = f(V3(0, 1, 0)); R.c = f(V3(0, 0, 1)); return R; }
static inline float cajad(V3 p, V3 h, float r) { V3 l = vabs(p) - (h - V3(r)); V3 m = vmax(l, V3(0.f)); return len(m) + std::min(std::max(l.x, std::max(l.y, l.z)), 0.f) - r; }
static inline float eslabd(V3 p, float le, float r1, float r2) { float z = std::max(std::fabs(p.z) - le, 0.f), a = std::sqrt(p.x * p.x + z * z) - r1; return std::sqrt(a * a + p.y * p.y) - r2; }
// contorno roto de una lamina: >0 afuera. rx, ry = medias medidas
static inline float jiron(float x, float y, float rx, float ry, float sd) { float a = std::atan2(y / ry, x / rx), r = std::sqrt(x * x / (rx * rx) + y * y / (ry * ry)), R = 0.92f + 0.10f * std::sin(3 * a + sd) + 0.09f * std::sin(5 * a + sd * 2.3f) + 0.07f * std::sin(11 * a + sd * 1.7f); return (r - R) * std::min(rx, ry); }

static void build(Model& m, const std::string& f, float) {
  int k = f.back() - '0'; std::string t = f.substr(2, f.size() - 3); auto es = [&](const char* s) { return t == s; };
  auto marco = [&](V3 eje, M3 base) { Bone b; b.r = giro(eje, 90.f * k) * base; return b; };

  if (es("fibra")) {   // manojo de bagazo atado por el medio, puntas abiertas
    Bone B = marco(V3(0.9f, 0.45f, 0.35f), rotX(24) * rotY(12)); static const uint32_t O[3] = {0x4a3014, 0x6e4c1e, 0x3a2612}, C[3] = {0xe6c47a, 0xf6e2ae, 0xb08a48};
    int M[3]; for (int i = 0; i < 3; i++) M[i] = m.mat(mFiber(hex(O[i]), hex(C[i]), 2.2f, 0.12f, 0.3f));
    for (int i = 0; i < 13; i++) { float a = i * 2.4f, h = hash1(i + 3), g = hash1(i + 21), r0 = i == 0 ? 0 : 1.0f + 0.5f * (i % 3), r1 = 2.2f + 2.6f * h, L = 4.3f + 1.5f * g; V3 u(std::cos(a), std::sin(a), 0), w(std::cos(a + 0.9f), std::sin(a + 0.9f), 0); m.group(i % 4 ? 0.25f : 0); m.use(M[i % 3]);
      m.bez(B(V3(u.x * r1, u.y * r1, L)), B(V3(u.x * r0 * 0.7f, u.y * r0 * 0.7f, 0)), B(V3(-w.x * r1 * 0.2f + u.x * r1 * 0.8f, -w.y * r1 * 0.2f + u.y * r1 * 0.8f, -L * (0.85f + 0.3f * h))), 0.85f, 0.4f).fiber(0.25f, 1.6f); }
    int AT = m.mat(mFiber(hex(0x2a160a), hex(0x8a5a2c), 1.8f)); m.group(0.2f); m.use(AT); m.tor(B(0, 0, 0.7f), B.r * V3(0.12f, 0, 1), 2.1f, 0.75f); m.tor(B(0, 0, -0.6f), B.r * V3(-0.15f, 0.1f, 1), 2.1f, 0.75f);
  }
  if (es("tela")) {   // jiron de lienzo: panio ondulado con una punta rasgada, una franja y sangre seca
    Bone B = marco(V3(0.7f, 0.6f, 0.5f), rotY(62) * rotZ(24)); auto onda = [](float x, float y) { return 1.7f * std::sin(x * 0.62f + 0.22f * y) + 0.5f * std::sin(y * 0.8f - 0.3f * x + 1) + 0.03f * x * x - 0.5f; };
    auto borde = [](float x, float y) { float w = 4.5f + 0.4f * std::sin(x * 1.3f + 0.5f) + 0.25f * std::sin(x * 2.9f + 1) - 0.12f * std::max(0.f, x), d = std::max(std::fabs(y + 0.3f * std::sin(x * 0.6f)) - w, std::fabs(x) - 5.9f + 0.55f * std::sin(y * 1.9f)); return std::max(d, 0.30f * (x - 1.8f) - std::fabs(y - 0.7f) * 0.9f); };   // >0 afuera; tajo en una punta
    m.use(m.mat([=](const Ctx& c) { V3 l = B.r.inv(c.w); Surf s; float n = fbm(l, 0.22f, 4) * 0.5f + 0.5f, b = borde(l.x, l.y); s.col = mix(hex(0xa09070), hex(0xf4e8c8), sat(n * 1.6f - 0.1f)); if (std::fabs(l.y + 2.3f) < 0.75f) s.col = mix(hex(0x2c4a68), hex(0x5a86a4), n);
      s.col = mix(s.col, hex(0x5a120c), 0.95f * sstep(0.10f, 0.20f, fbm(l + V3(7, 0, 0), 0.17f, 2))); s.col = mix(s.col, hex(0x4a3c2a), 0.5f * sstep(-0.7f, 0.0f, b)); s.spec = 0.02f; return s; }));
    m.custom(V3(), 8.0f, [=](V3 q) { V3 l = B.r.inv(q); return std::max(borde(l.x, l.y) * 0.8f, std::fabs(l.z - onda(l.x, l.y)) * 0.66f - 0.36f) * 0.8f; });
  }
  if (es("hueso")) {   // costilla partida: cabeza de dos lobulos, canto afilado y punta astillada con tuetano
    Bone B = marco(V3(0.8f, 0.3f, 0.5f), rotX(-20) * rotZ(18)); int H = m.mat([=](const Ctx& c) { V3 l = B.r.inv(c.w); Surf s; float n = fbm(l, 0.42f, 4) * 0.5f + 0.5f, r = ridge(l, 0.5f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x7a5834), hex(0xf6ecd0), sat(n * 1.9f - 0.2f)) * (0.82f + 0.18f * r); s.col = mix(s.col, hex(0x5a1812), 0.75f * sstep(0.12f, 0.30f, fbm(l + V3(3, 9, 1), 0.3f, 3)) + 0.5f * sstep(3.2f, 5.0f, l.y)); s.spec = 0.3f; s.gloss = 20; return s; });
    m.group(); m.use(H); m.bez(B(0, -4.6f, -2.0f), B(0, -1.2f, 6.2f), B(0, 5.0f, -1.6f), 1.45f, 1.15f); m.sph(B(0.2f, -5.0f, -1.5f), 1.65f).k(0.7f); m.sph(B(0, -4.0f, -3.2f), 1.45f).k(0.7f); m.sph(B(0.5f, -2.9f, 1.7f), 0.85f).k(0.9f);
    m.bez(B(1.35f, -3.4f, -0.6f), B(1.35f, -0.9f, 4.3f), B(1.2f, 4.0f, -0.6f), 0.55f, 0.45f).sub(0.5f);   // surco a lo largo
    m.group(); m.use(m.mat(mPlain(hex(0x7a1a12), 0.4f))); m.sph(B(0, 5.1f, -1.9f), 0.85f); m.group(0.3f); m.use(H); m.cone(B(0.5f, 4.9f, -1.2f), B(0.8f, 6.1f, -3.9f), 0.62f, 0.12f); m.cone(B(-0.5f, 4.7f, -1.5f), B(-0.9f, 5.0f, -3.4f), 0.55f, 0.12f); m.cone(B(0, 5.6f, -1.0f), B(0.1f, 6.8f, -2.4f), 0.5f, 0.12f);
  }
  if (es("chapa")) {   // chapa de cobre retorcida: torsion, esquina doblada, agujero y remaches
    Bone B = marco(V3(0.65f, 0.6f, 0.45f), rotY(58) * rotZ(-25)); auto pl = [](V3 l) { float a = 0.085f * l.x; float y = l.y * std::cos(a) + l.z * std::sin(a), z = -l.y * std::sin(a) + l.z * std::cos(a); z -= 0.055f * std::max(0.f, l.x - 1) * std::max(0.f, l.x - 1) + 0.25f * std::sin(l.x * 0.9f); return V3(l.x, y, z); };
    m.use(m.mat([=](const Ctx& c) { V3 l = pl(B.r.inv(c.w)); Surf s; float n = fbm(l, 0.35f, 4) * 0.5f + 0.5f, v = sstep(0.60f, 0.72f, fbm(l + V3(4, 2, 0), 0.24f, 4) * 0.5f + 0.5f); s.col = mix(hex(0x5a2410), hex(0xe08a4a), sat(n * 1.7f - 0.2f)); s.col = mix(s.col, hex(0x4a9a86), 0.8f * v); float b = std::max(std::fabs(l.x) - 5.0f, std::fabs(l.y) - 3.3f); if (b > 0) s.col = s.col * 1.25f; s.metal = 0.8f * (1 - v); s.spec = 0.9f * (1 - 0.7f * v); s.gloss = 28; return s; }));
    m.custom(V3(), 8.2f, [=](V3 q) { V3 l = pl(B.r.inv(q)); float d = cajad(l, V3(5.9f, 4.1f, 0.48f), 0.2f); d = std::max(d, -(std::sqrt((l.x + 1.2f) * (l.x + 1.2f) + (l.y - 0.4f) * (l.y - 0.4f)) - 1.35f)); d = std::max(d, (l.x * 0.7f + l.y * 0.72f) - 5.6f - 0.5f * std::sin(l.x * 2.6f)); return d * 0.68f; });
    int RE = m.mat(mMetal(hex(0xb8b4a8), hex(0x7a3414), 0.35f, 0.5f, 30)); m.use(RE); static const float rx[5] = {-4.6f, -4.6f, 0.2f, 4.4f, 0.4f}, ry[5] = {2.9f, -2.9f, -3.0f, -2.9f, 3.1f}; for (int i = 0; i < 5; i++) { float x = rx[i], a = 0.085f * x, z = 0.055f * std::max(0.f, x - 1) * std::max(0.f, x - 1) + 0.25f * std::sin(x * 0.9f), y = ry[i]; m.sph(B(x, y * std::cos(a) - z * std::sin(a), y * std::sin(a) + z * std::cos(a)), 0.92f); }
  }
  if (es("cadena")) {   // tres eslabones; el de la punta, abierto
    Bone B = marco(V3(0.7f, 0.5f, 0.5f), rotX(32)); m.use(m.mat(mMetal(hex(0x8a92a2), hex(0x8a3a14), 0.40f, 0.42f, 36)));
    static const V3 c[3] = {{0, -0.9f, 4.2f}, {0, 0.5f, 0.1f}, {0, -0.7f, -4.05f}}; static const float in[3] = {14, -4, -16}, gi[3] = {12, 98, 20};
    for (int i = 0; i < 3; i++) { m.group(); M3 E = B.r * rotX(in[i]) * rotZ(gi[i]); V3 o = B(c[i]); bool roto = i == 0; m.custom(o, 4.2f, [=](V3 q) { V3 l = E.inv(q - o); float d = eslabd(l, 1.25f, 1.80f, 0.94f); if (roto) d = std::max(d, -cajad(l - V3(1.0f, 0, 2.9f), V3(0.75f, 2, 1.6f), 0)); return d * 0.95f; }); }
  }
  if (es("brasa")) {   // carbon partido: costra negra, grietas y una cara al rojo
    Bone B = marco(V3(0.6f, 0.7f, 0.4f), rotZ(15)); auto gr = [](V3 l) { return voronoi(l + V3(9, 4, 2), 0.36f); };
    m.use(m.mat([=](const Ctx& c) { V3 l = B.r.inv(c.w); Surf s; float g = gr(l), n = fbm(l, 0.5f, 3) * 0.5f + 0.5f, cara = dot(norm(l), norm(V3(0.7f, 0.5f, 0.3f))); float cal = 0.10f + 0.17f * sat(cara * 1.5f - 0.1f) - g; if (cal > 0) { float t = sat(cal * 4.2f + 0.25f * n); static const V3 a = hex(0xc42c08), b = hex(0xff8a1a), d = hex(0xffe88a); s.col = t < 0.5f ? mix(a, b, t * 2) : mix(b, d, t * 2 - 1); s.emit = 1.15f; } else { s.col = mix(hex(0x181216), hex(0x6a5e60), n * n * 1.3f); s.spec = 0.25f; s.gloss = 14; } return s; }));
    m.custom(V3(), 6.6f, [=](V3 q) { V3 l = B.r.inv(q); float d = cajad(giro(V3(1, 1, 0), 38).inv(l), V3(3.9f, 3.3f, 3.0f), 1.2f); d = std::max(d, dot(l, norm(V3(1, 0.8f, 0.9f))) - 3.6f); d = std::max(d, dot(l, norm(V3(-0.9f, 0.5f, -1))) - 3.5f); if (d < 1.2f) d += 0.55f * sstep(0.20f, 0.02f, gr(l)) - 0.25f * noise(l, 0.8f); return d * 0.6f; });
    m.light(V3(6, 2, 2), V3(1, 0.4f, 0.1f), 12, 0.6f);
  }
  if (es("brea")) {   // gota gruesa de melaza con cola y dos gotas sueltas
    Bone B = marco(V3(0.92f, 0.3f, 0.25f), rotX(28)); m.use(m.mat([=](const Ctx& c) { Surf s; float b = 1 - std::fabs(c.n.x), n = fbm(B.r.inv(c.w), 0.25f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x1e0a06), hex(0x5a240c), sat(n * 1.2f)); s.col = mix(s.col, hex(0xd08422), 0.85f * sstep(0.45f, 0.95f, b)); s.spec = 1.5f; s.gloss = 60; return s; }));
    m.group(); m.ell(B(0, 0, -1.9f), V3(3.5f, 3.6f, 3.7f), B.r).bumpy(0.35f, 0.3f); m.bez(B(0, 0, 0.2f), B(0, 0.9f, 3.6f), B(0, -0.9f, 6.2f), 2.1f, 0.55f).k(2.4f); m.group(1.6f); m.bez(B(0, 2.0f, -3.4f), B(0, 4.4f, -4.0f), B(0.5f, 5.0f, -2.2f), 1.3f, 0.85f); m.group(); m.sph(B(0, -3.8f, 3.6f), 1.0f); m.sph(B(0.6f, 2.8f, 4.6f), 0.75f);
  }
  if (es("cuero")) {   // cuero curtido: dos retazos encimados, cosidos en cruz con tiento claro
    Bone B = marco(V3(0.7f, 0.55f, 0.45f), rotY(60) * rotZ(-32)); auto on = [](float x, float y) { return 0.055f * x * x - 0.9f + 0.55f * std::sin(y * 0.6f + 0.5f) + 0.35f * std::sin(x * 0.8f); };
    auto borde = [](float x, float y) { float a = std::max(std::max(std::fabs(y - 0.5f) - 3.9f - 0.3f * std::sin(x * 1.3f), -x - 6.0f + 0.35f * std::sin(y * 2.1f)), x - 1.0f), b = std::max(std::max(std::fabs(y + 0.9f) - 3.4f - 0.35f * std::sin(x * 1.6f + 2), x - 6.2f - 0.7f * std::sin(y * 1.1f + 1)), -x - 0.2f); return std::min(a, b); };   // dos rectangulos corridos
    m.use(m.mat([=](const Ctx& c) { V3 l = B.r.inv(c.w); Surf s; float v = std::min(1.f, voronoi(l, 0.75f) * 4), n = fbm(l, 0.3f, 4) * 0.5f + 0.5f, z = l.z - on(l.x, l.y), b = borde(l.x, l.y); bool dos = l.x > 0.2f; V3 a = dos ? hex(0x34170d) : hex(0x5e2f12), d = dos ? hex(0x7e4022) : hex(0xc48240); s.col = mix(a, d, sat(n * 1.5f - 0.2f)) * (0.75f + 0.25f * v); if (z < -0.35f) s.col = mix(s.col, hex(0xc8a070), 0.6f);
      s.col = s.col * (1 - 0.65f * sstep(0.45f, 0.10f, std::fabs(l.x - 0.2f))); s.col = mix(s.col, hex(0xe0b47c), 0.55f * sstep(-0.6f, 0.0f, b)); s.spec = 0.35f; s.gloss = 18; return s; }));
    m.custom(V3(), 8.4f, [=](V3 q) { V3 l = B.r.inv(q); float h = 0.55f + (l.x < 0.2f ? 0.22f : 0) - 0.2f * sstep(0.3f, 0.0f, std::fabs(l.x - 0.2f)); return std::max(borde(l.x, l.y) * 0.8f, std::fabs(l.z - on(l.x, l.y)) * 0.74f - h) * 0.75f; });
    m.use(m.mat(mFiber(hex(0x9a7a48), hex(0xfaeac0), 2))); for (int i = 0; i < 3; i++) for (int s = -1; s <= 1; s += 2) for (int lado = -1; lado <= 1; lado += 2) { float y = -2.2f + i * 2.3f; auto P = [&](float dx, float dy) { float X = 0.2f + dx, Y = y + dy; return B(X, Y, on(X, Y) + lado * 1.15f); }; m.cone(P(-1.25f, -0.8f * s), P(1.25f, 0.8f * s), 0.40f, 0.40f); }
  }
}
int main(int c, char** v) { Config cf; cf.name = "trozos"; cf.ppu = 2; cf.rim = 0.9f; for (auto s : {"g_fibra", "g_tela", "g_hueso", "g_chapa", "g_cadena", "g_brasa", "g_brea", "g_cuero"}) for (int k = 0; k < 4; k++) cf.frames.push_back({std::string(s) + std::to_string(k), 1}); return runMain(c, v, cf, build); }
