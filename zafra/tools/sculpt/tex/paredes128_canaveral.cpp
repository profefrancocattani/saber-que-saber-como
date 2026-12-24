// CANAVERAL (64x128): pared cerrada de cania de azucar en pie. Textura principal del primer nivel.
// q: dither=0.018 contrast=1.03 sat=0.98 sharpen=0.40
#include "materiales.hpp"
using namespace pw;
// ---------- tallos: curva suave que se repite en alto, nudos y vainas ----------
struct Tallo { float y, x, r; int n; float fase, amp, ph; int tipo; float sd; };
static float ty(const Tallo& t, float z) { return t.y + t.amp * std::sin(2 * PI * z / 128 + t.ph) + 0.25f * t.amp * std::sin(4 * PI * z / 128 + t.sd * 9); }
static float tx(const Tallo& t, float z) { return t.x + 0.5f * t.amp * std::cos(2 * PI * z / 128 + t.ph * 1.7f); }
struct Cana { int i; float zl, u; int nudo; };   // zl = distancia al nudo de abajo, u = 0..1 dentro del entrenudo
static Cana entre(const Tallo& t, float z) { float s = 128.f / t.n, a = wz(z) / s - t.fase; float f = std::floor(a); Cana c; c.i = 0; c.nudo = wrapi((int)f, t.n); c.u = a - f; c.zl = c.u * s; return c; }
static float radio(const Tallo& t, float z) { Cana c = entre(t, z); float s = 128.f / t.n, d = std::min(c.zl, s - c.zl); float vaina = h1((int)(t.sd * 977) + c.nudo, 71) < 0.30f ? 0.32f * sstep(0.2f, 0.9f, c.zl) * sstep(0.72f, 0.60f, c.u) : 0.f; return t.r * (1 - 0.07f * std::sin(PI * c.u)) + 0.30f * std::exp(-d * d * 3.0f) + vaina; }
static float dTallos(const std::vector<Tallo>& v, V3 q, int* cual = nullptr) {
  float b = 1e9; for (int i = 0; i < (int)v.size(); i++) { const Tallo& t = v[i]; float a = dy(q.y - ty(t, q.z)); if (std::fabs(a) - t.r - 0.9f > b) continue; float x = q.x - tx(t, q.z); float r0 = std::hypot(a, x); float d = r0 - t.r - 0.8f; if (d < 1.2f) d = (r0 - radio(t, q.z)) * 0.85f; if (d < b) { b = d; if (cual) *cual = i; } } return b;
}
static V3 colTallo(const Tallo& t, V3 w, float lejos) {
  Cana c = entre(t, w.z); int k = (int)(t.sd * 977) + c.nudo; float a = dy(w.y - ty(t, w.z)) / t.r; float s = 128.f / t.n; float ra = gn(a * 5.0f + t.sd * 31, w.z * 0.10f, 0, 0, 1601), gr = gn(a * 2.4f + t.sd * 17, w.z * 0.55f, 0, 0, 1602), id = h1(k, 72);
  static const uint32_t C[6][3] = {{0x34491f, 0x5c7230, 0x8a9448}, {0x414b20, 0x737830, 0xa09a4c}, {0x52442a, 0x7a663c, 0x9e8758}, {0x3c2532, 0x663c48, 0x8c625e}, {0x28442e, 0x476a3a, 0x728c4e}, {0x4c4026, 0x74622f, 0x9a8648}};
  const uint32_t* q = C[t.tipo]; float l = 0.46f + 0.16f * ra + 0.12f * gr + 0.22f * (id - 0.5f) + 0.24f * (c.u - 0.45f); V3 col = rampa(l, {hex(q[0]), hex(q[1]), hex(q[2])});
  bool vaina = h1(k, 71) < 0.30f && c.u < 0.66f; if (vaina) { V3 vs = rampa(0.45f + 0.4f * ra + 0.2f * gr, {hex(0x54482c), hex(0x7c6a42), hex(0x9f8c5e)}); col = mix(col, vs, sstep(0.66f, 0.60f, c.u) * sstep(0.2f, 0.8f, c.zl)); }
  float ar = s - c.zl; col = mix(col, hex(0xa9ac84), sstep(2.0f, 1.0f, ar) * sstep(0.30f, 0.6f, ar) * 0.45f);      // cera clara bajo el nudo
  col = mix(col, hex(0x2c1a18), sstep(0.50f, 0.20f, std::min(c.zl, ar)) * 0.65f);                                  // cicatriz del nudo
  col = mix(col, hex(0x8f8a4c), sstep(0.7f, 0.9f, c.zl) * sstep(1.7f, 1.3f, c.zl) * (std::sin(a * 9 + id * 6) > 0.1f ? 0.55f : 0.f));  // yemas de raiz
  col = mix(col, col * V3(0.50f, 0.42f, 0.42f), sstep(0.35f, 0.7f, gn(a * 1.4f + t.sd * 7, w.z * 0.22f + t.sd * 50, 0, 0, 1603)) * 0.6f);  // manchas
  return mix(col, hex(0x2a4256), lejos);
}
// ---------- hojas: lamina plegada en V con nervio ----------
struct Hoja { V3 a, b, c; float w; int tipo; float sd, pli, lejos; V3 p[13]; float y0, y1, z0, z1, x0, x1; V3 ce; float ra; };
static const int NH = 12;
static float anchoHoja(float t) { return std::min(1.f, 0.42f + 2.6f * t) * std::pow(std::max(0.f, 1 - t), 0.62f) * 1.12f; }
static void prep(Hoja& h) {
  h.y0 = h.z0 = h.x0 = 1e9; h.y1 = h.z1 = h.x1 = -1e9; for (int i = 0; i <= NH; i++) { V3 p = bezp(h.a, h.b, h.c, i / (float)NH); p.y += 0.7f * std::sin(i * 0.9f + h.sd * 20) * (i / (float)NH); h.p[i] = p; h.y0 = std::min(h.y0, p.y); h.y1 = std::max(h.y1, p.y); h.z0 = std::min(h.z0, p.z); h.z1 = std::max(h.z1, p.z); h.x0 = std::min(h.x0, p.x); h.x1 = std::max(h.x1, p.x); }
  h.ce = V3((h.x0 + h.x1) / 2, (h.y0 + h.y1) / 2, (h.z0 + h.z1) / 2); h.ra = len(V3(h.x1 - h.x0, h.y1 - h.y0, h.z1 - h.z0)) / 2 + h.w + 2.2f;
}
struct Cerca { float s, t, x; };
static Cerca cerca(const Hoja& h, V3 q) {  // punto mas cercano del nervio, en el plano de la pared
  float bd = 1e9; Cerca c{0, 0, 0}; for (int i = 0; i < NH; i++) { float ay = h.p[i].y, az = h.p[i].z, by = h.p[i + 1].y - ay, bz = h.p[i + 1].z - az, py = q.y - ay, pz = q.z - az; float l2 = by * by + bz * bz, k = sat((py * by + pz * bz) / l2), ey = py - by * k, ez = pz - bz * k, d = ey * ey + ez * ez; if (d < bd) { bd = d; c.t = (i + k) / NH; c.s = (by * ez - bz * ey) > 0 ? 1.f : -1.f; c.x = mixf(h.p[i].x, h.p[i + 1].x, k); } } c.s *= std::sqrt(bd); return c;
}
static float dHoja(const Hoja& h, V3 q) {
  float m = h.w + 0.3f, oy = std::max(std::max(h.y0 - m - q.y, q.y - h.y1 - m), 0.f), oz = std::max(std::max(h.z0 - m - q.z, q.z - h.z1 - m), 0.f), ox = std::max(std::max(h.x0 - 1.8f - q.x, q.x - h.x1 - 1.8f - h.w), 0.f); if (oy + oz + ox > 1.2f) return std::sqrt(oy * oy + oz * oz + ox * ox) * 0.95f;
  Cerca c = cerca(h, q); float an = h.w * anchoHoja(c.t), as = std::fabs(c.s); float xs = c.x + h.pli * (as - 0.4f * h.w) - 0.35f * sstep(0.55f, 0.15f, as); return std::max(std::fabs(q.x - xs) - 0.30f, as - an) * 0.66f;
}
static Surf matHoja(const Hoja& h, V3 q) {
  Surf s; Cerca c = cerca(h, q); float an = std::max(0.2f, h.w * anchoHoja(c.t)), as = std::fabs(c.s) / an; float v = gn(c.s * 2.3f + h.sd * 50, c.t * 3.0f, 0, 0, 1611), v2 = gn(c.s * 0.7f + h.sd * 20, c.t * 7.0f, 0, 0, 1612), se = gn(h.sd * 90 + c.s * 0.5f, c.t * 4.0f, 0, 0, 1613);
  static const uint32_t C[7][3] = {{0x27421e, 0x4a6a2a, 0x7e943e}, {0x304d20, 0x5c7c30, 0x96a84a}, {0x223c24, 0x426432, 0x708a48}, {0x4e3c24, 0x7a5e38, 0xa28452}, {0x42301f, 0x67492b, 0x8f6e44}, {0x424a20, 0x72762f, 0xa09c4a}, {0x57432c, 0x826848, 0xad9068}};
  const uint32_t* k = C[h.tipo]; float l = 0.46f + 0.20f * v + 0.16f * v2 + (c.s > 0 ? 0.10f : -0.06f) + 0.10f * (h.sd - 0.5f); V3 col = rampa(l, {hex(k[0]), hex(k[1]), hex(k[2])});
  bool seca = h.tipo == 3 || h.tipo == 4 || h.tipo == 6; if (!seca) { float pu = sstep(0.62f, 0.98f, c.t + 0.22f * se + 0.12f * (h.sd - 0.5f)); col = mix(col, hex(0x84683c), pu * 0.8f); col = mix(col, hex(0x7c7434), sstep(0.72f, 0.95f, as) * 0.3f); } else col = mix(col, col * V3(0.55f, 0.48f, 0.48f), sstep(0.15f, 0.6f, v2 + 0.4f * se) * 0.7f);
  col = mix(col, seca ? hex(0xa58a60) : hex(0x98a864), sstep(0.42f, 0.22f, std::fabs(c.s)) * (1 - 0.7f * c.t) * 0.70f);  // nervio
  s.col = mix(col, hex(0x2a4256), h.lejos); s.spec = seca ? 0.05f : 0.20f; s.gloss = 14; s.bump = 0.06f * v; return s;
}
static void ponHoja(Model& m, Hoja h) { prep(h); int M = m.mat([h](const Ctx& c) { return matHoja(h, c.l + h.ce); }); m.group(); m.use(M); m.custom(h.ce, h.ra, [h](V3 q) { return dHoja(h, q); }); }

static void canaveral(Model& m, const std::string&, float) {
  // fondo: noche entre los tallos, con cania lejana apenas marcada
  int FO = m.mat([](const Ctx& c) { Surf s; V3 w = c.w; float a = N(w, 0.42f, 1 / 64.f, 1621), b = F(w, 0.20f, 1 / 22.f, 1622, 3); s.col = mix(rampa(0.42f + 0.42f * a + 0.25f * b, {hex(0x2a3568), hex(0x324c6c), hex(0x3f6c5c), hex(0x587e50)}), hex(0x2a3872), 0.25f); s.spec = 0; return s; });
  grupoFijo(m); m.use(FO); relieve(m, [](V3 q) { return -13.0f + 1.3f * N(q, 0.42f, 1 / 64.f, 1621) + 0.6f * F(q, 0.2f, 1 / 22.f, 1622, 2); }, -11.0f, 1.0f);
  // tallos finos en tres profundidades
  std::vector<Tallo> T0, T1, T2; for (int i = 0; i < 12; i++) T0.push_back({(i + 0.5f) * 5.33f + 1.6f * hs(i, 80), -8.4f + 1.4f * hs(i, 81), 1.05f + 0.25f * h1(i, 82), 13 + (int)(h1(i, 83) * 4), h1(i, 84), 1.6f + 1.4f * h1(i, 85), 6.28f * h1(i, 86), (int)(h1(i, 87) * 5.99f), h1(i, 88)});
  static const int K1[9] = {4, 2, 0, 3, 1, 4, 5, 0, 2}; for (int i = 0; i < 9; i++) T1.push_back({(i + 0.5f) * 7.11f + 2.0f * hs(i, 90), -3.6f + 1.2f * hs(i, 91), 1.35f + 0.25f * h1(i, 92), 12 + (int)(h1(i, 93) * 4), h1(i, 94), 1.5f + 1.3f * h1(i, 95), 6.28f * h1(i, 96), K1[i], h1(i, 98)});
  static const float Y2[6] = {5.5f, 17, 29.5f, 39.5f, 48, 59.5f}; static const int K2[6] = {1, 4, 3, 0, 5, 1}; for (int i = 0; i < 6; i++) T2.push_back({Y2[i], 1.4f + 1.0f * hs(i, 101), 1.62f + 0.25f * h1(i, 102), 11 + (int)(h1(i, 103) * 3), h1(i, 104), 1.3f + 1.2f * h1(i, 105), 6.28f * h1(i, 106), K2[i], h1(i, 108)});
  auto capa = [&](std::vector<Tallo> v, float lejos) { int M = m.mat([v, lejos](const Ctx& c) { int i = 0; dTallos(v, c.w, &i); Surf s; s.col = colTallo(v[i], c.w, lejos); s.spec = 0.16f * (1 - lejos); s.gloss = 16; s.bump = 0.05f * gn(dy(c.w.y - ty(v[i], c.w.z)) * 3.2f, c.w.z * 0.12f, 0, 0, 1631); return s; }); grupoFijo(m); m.use(M); m.custom(V3(0, 32, 64), 95, [v](V3 q) { return dTallos(v, q); }); };
  capa(T0, 0.45f); capa(T1, 0.14f); capa(T2, 0.0f);
  auto enAlto = [&](const Tallo& t, float z) { float s = 128.f / t.n; z = (std::round(z / s - t.fase) + t.fase) * s; return V3(tx(t, z) + t.r * 0.8f, ty(t, z), z); };   // nudo mas cercano a esa altura
  int id = 0; auto sal = [&](V3 a, V3 b, V3 c, float w, int tipo, float pli, float lejos) { Hoja h; h.a = a; h.b = b; h.c = c; h.w = w; h.tipo = tipo; h.sd = h1(id, 120); h.pli = pli; h.lejos = lejos; ponHoja(m, h); };
  // forma: 0 = lanza que sube, 1 = arco largo, 2 = quebrada, 3 = arco corto y caido
  auto verde = [&](const Tallo& t, float z, float dir, int forma, float w, int tipo, float x, float lejos) { id++; float h = h1(id, 130), k = h1(id, 131); V3 a = enAlto(t, z), b, c;
    if (forma == 0) { b = a + V3(x * 0.5f, dir * (2 + 3 * h), 14 + 5 * k); c = a + V3(x * 0.8f, dir * (8 + 9 * k), 29 + 11 * h); }
    if (forma == 1) { b = a + V3(x, dir * (7 + 5 * h), 23 + 8 * k); c = a + V3(x * 0.7f, dir * (24 + 9 * k), 9 - 12 * h); }
    if (forma == 2) { b = a + V3(x * 1.2f, dir * (10 + 4 * h), 30 + 6 * k); c = a + V3(x * 0.6f, dir * (13 + 5 * k), 2 - 12 * h); }
    if (forma == 3) { b = a + V3(x, dir * (9 + 5 * h), 12 + 7 * k); c = a + V3(x * 0.5f, dir * (17 + 7 * k), -6 - 12 * h); }
    sal(a, b, c, w, tipo, 0.6f, lejos); };
  auto tono = [&](int i) { float q = h1(i, 137); return q < 0.34f ? 0 : q < 0.56f ? 2 : q < 0.80f ? 1 : q < 0.92f ? 5 : 3; };
  // copete: abanico denso de hojas arriba
  for (int i = 0; i < 20; i++) verde(T0[(i * 5) % 12], 72 + 54 * h1(i, 201), (i & 1) ? 1.f : -1.f, (i % 5) == 0 ? 0 : (i % 5) == 1 ? 2 : 1, 1.05f + 0.35f * h1(i, 202), h1(i, 203) < 0.75f ? 2 : 0, 3.0f, 0.36f);
  for (int i = 0; i < 20; i++) verde(T1[(i * 4) % 9], 62 + 60 * (i + h1(i, 211)) / 20, ((i / 2) & 1) ? 1.f : -1.f, (int)(h1(i, 212) * 3.4f), 1.25f + 0.40f * h1(i, 213), tono(i + 300), 4.0f, 0.10f);
  for (int i = 0; i < 17; i++) verde(T2[(i * 5) % 6], 58 + 62 * (i + h1(i, 221)) / 17, (i & 1) ? 1.f : -1.f, (int)(h1(i, 222) * 3.7f), 1.40f + 0.50f * h1(i, 223), tono(i + 340), 5.0f, 0);
  // media altura: hojas sueltas entre los tallos
  for (int i = 0; i < 12; i++) verde(T1[(i * 7 + 2) % 9], 12 + 48 * h1(i, 231), (i & 1) ? 1.f : -1.f, i % 4 == 0 ? 0 : 3, 1.1f + 0.35f * h1(i, 232), h1(i, 233) < 0.5f ? 2 : tono(i + 380), 3.4f, 0.12f);
  for (int i = 0; i < 6; i++) verde(T2[(i * 5 + 1) % 6], 10 + 44 * (i + h1(i, 241)) / 6, (i & 1) ? 1.f : -1.f, i % 3 == 0 ? 2 : 3, 1.35f + 0.35f * h1(i, 242), tono(i + 420), 4.6f, 0);
  // hojas secas colgadas contra el tallo
  for (int i = 0; i < 20; i++) { id++; bool ad = i % 5 < 2; const Tallo& t = ad ? T2[(i * 5) % 6] : T1[(i * 4 + 1) % 9]; V3 a = enAlto(t, 24 + 62 * h1(id, 151)); float d = hs(id, 152) > 0 ? 1.f : -1.f, l = 15 + 17 * h1(id, 153); sal(a, V3(a.x + 2.2f, a.y + d * (3 + 5 * h1(id, 154)), a.z + 4 - 7 * h1(id, 155)), V3(a.x + 1.2f, a.y + d * (1 + 6 * h1(id, 156)), a.z - l), 1.0f + 0.4f * h1(id, 157), h1(id, 158) < 0.45f ? 3 : h1(id, 158) < 0.80f ? 4 : 6, 0.7f, ad ? 0.f : 0.12f); }
  // rastrojo al pie
  for (int i = 0; i < 20; i++) { id++; float y = 64 * (i + h1(id, 161)) / 20, d = hs(id, 162) > 0 ? 1.f : -1.f, l = 11 + 13 * h1(id, 163), z = 0.5f + 10 * h1(id, 164) * h1(id, 165); sal(V3(0.5f + 3 * h1(id, 166), y, z), V3(4 + 3 * h1(id, 167), y + d * l * 0.45f, z + 6 * h1(id, 168)), V3(2 + 3 * h1(id, 169), y + d * l, z - 2 + 3 * hs(id, 170)), 1.0f + 0.4f * h1(id, 171), h1(id, 172) < 0.45f ? 4 : h1(id, 172) < 0.8f ? 3 : 6, 0.6f, 0); }
}
int main(int c, char** v) { Config cf = muro("CANAVERAL_", 64, 128); cf.exposure = 1.16f; return correr(c, v, cf, {{"CANAVERAL", canaveral, true, 12}}); }
