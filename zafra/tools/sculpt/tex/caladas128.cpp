// Texturas caladas de 64x128: CANA_R (cortina de cania rala) y CADENAS_M (cortina de cadenas).
// q: dither=0.018 contrast=1.03 sat=0.98 sharpen=0.35
#include "caladas.inc"

// ---------- CANA_R: tallos con nudos, cogollo y hojas arqueadas; abajo, maloja seca ----------
struct Tallo { float y, x, r, alto, incl, amp, ph; int tipo; float sd, lejos; };
static float ty(const Tallo& t, float z) { return t.y + t.incl * z / 90 + t.amp * std::sin(z * 0.045f + t.ph); }
static float tx(const Tallo& t, float z) { return t.x + 0.6f * t.amp * std::cos(z * 0.04f + t.ph * 1.7f); }
static float largo(const Tallo& t) { return 7.4f + 2.2f * t.sd; }   // entrenudo
static float radio(const Tallo& t, float z) { float s = largo(t), a = md(z + t.sd * 5, s), d = std::min(a, s - a); float r = t.r * (1 - 0.07f * std::sin(PI * a / s)) + 0.32f * std::exp(-d * d * 3.0f); r *= 1 - 0.10f * sat(z / t.alto); float u = z - t.alto; if (u > -9) r = mixf(r, t.r * 1.22f, sstep(-9, -3, u)); if (u > 2) r *= std::max(0.f, 1 - 0.75f * (u - 2) / 14); return r; }
static float dTallos(const std::vector<Tallo>& v, V3 q, int* cual = nullptr) { float b = 1e9f; for (int i = 0; i < (int)v.size(); i++) { const Tallo& t = v[i]; float a = dy(q.y - ty(t, q.z)); if (std::fabs(a) - t.r - 1.2f > b) continue; float d = (std::hypot(a, q.x - tx(t, q.z)) - std::max(0.05f, radio(t, q.z))) * 0.80f; d = std::max(d, (q.z - t.alto - 15) * 0.8f); if (d < b) { b = d; if (cual) *cual = i; } } return b; }
static V3 colTallo(const Tallo& t, V3 w) {
  float s = largo(t), zz = w.z + t.sd * 5, a = md(zz, s), ar = s - a; int k = (int)std::floor(zz / s) + (int)(t.sd * 977); float g = dy(w.y - ty(t, w.z)) / t.r, ra = gn(g * 4.5f + t.sd * 31, w.z * 0.10f, 0, 0, 7001), gr = gn(g * 2.2f + t.sd * 17, w.z * 0.6f, 0, 0, 7002), id = h1(k, 7003);
  static const uint32_t C[6][3] = {{0x34491f, 0x5c7230, 0x8a9448}, {0x414b20, 0x737830, 0xa09a4c}, {0x52442a, 0x7a663c, 0x9e8758}, {0x3c2532, 0x663c48, 0x8c625e}, {0x28442e, 0x476a3a, 0x728c4e}, {0x4c4026, 0x74622f, 0x9a8648}}; const uint32_t* q = C[t.tipo];
  V3 col = rampa(0.48f + 0.16f * ra + 0.12f * gr + 0.22f * (id - 0.5f) + 0.22f * (a / s - 0.45f), {hex(q[0]), hex(q[1]), hex(q[2])});
  if (id < 0.32f && a < 0.66f * s) col = mix(col, rampa(0.45f + 0.4f * ra + 0.2f * gr, {hex(0x54482c), hex(0x7c6a42), hex(0x9f8c5e)}), sstep(0.66f, 0.60f, a / s));   // vaina seca pegada
  col = mix(col, hex(0xa9ac84), sstep(2.0f, 1.0f, ar) * sstep(0.30f, 0.6f, ar) * 0.45f); col = mix(col, hex(0x2c1a18), sstep(0.50f, 0.20f, std::min(a, ar)) * 0.65f);   // cera y cicatriz del nudo
  float u = w.z - t.alto; if (u > -9) { V3 co = rampa(0.45f + 0.35f * ra + 0.15f * gr + 0.02f * u, {hex(0x3c5426), hex(0x6a7e38), hex(0x9ca45a)}); col = mix(col, co, sstep(-9, -4, u)); }   // cogollo
  col = col * (0.55f + 0.45f * sstep(-1, 14, w.z)); return mix(col, hex(0x2a4256), t.lejos);
}
static Surf pielHoja(const Hoja& h, Cerca c, V3) {
  Surf s; float an = std::max(0.25f, h.w * perfil(c.t)), as = std::fabs(c.s) / an; float v = gn(c.s * 2.3f + h.sd * 50, c.t * 3.0f, 0, 0, 7011), v2 = gn(c.s * 0.7f + h.sd * 20, c.t * 7.0f, 0, 0, 7012), se = gn(h.sd * 90 + c.s * 0.5f, c.t * 4.0f, 0, 0, 7013);
  static const uint32_t C[7][3] = {{0x27421e, 0x4a6a2a, 0x7e943e}, {0x304d20, 0x5c7c30, 0x96a84a}, {0x223c24, 0x426432, 0x708a48}, {0x4e3c24, 0x7a5e38, 0xa28452}, {0x42301f, 0x67492b, 0x8f6e44}, {0x424a20, 0x72762f, 0xa09c4a}, {0x57432c, 0x826848, 0xad9068}}; const uint32_t* k = C[h.tipo]; bool seca = h.tipo == 3 || h.tipo == 4 || h.tipo == 6;
  V3 col = rampa(0.48f + 0.20f * v + 0.16f * v2 + (c.s > 0 ? 0.10f : -0.07f) + 0.12f * (h.sd - 0.5f), {hex(k[0]), hex(k[1]), hex(k[2])}); if (!seca) { col = mix(col, hex(0x84683c), sstep(0.62f, 0.98f, c.t + 0.22f * se + 0.12f * (h.sd - 0.5f)) * 0.8f); col = mix(col, hex(0x7c7434), sstep(0.72f, 0.95f, as) * 0.3f); } else col = mix(col, col * V3(0.55f, 0.48f, 0.48f), sstep(0.15f, 0.6f, v2 + 0.4f * se) * 0.7f);
  col = mix(col, seca ? hex(0xa58a60) : hex(0x98a864), sstep(0.40f, 0.20f, std::fabs(c.s)) * (1 - 0.7f * c.t) * 0.65f); s.col = mix(col, hex(0x2a4256), h.lejos); s.spec = seca ? 0.05f : 0.20f; s.gloss = 14; s.bump = 0.05f * v; return s;
}
static void cana_r(Model& m, const std::string&, float) {
  std::vector<Tallo> v; static const float Y[9] = {3.5f, 9.5f, 18.5f, 25, 31.5f, 40.5f, 46, 53, 60.5f}; static const int K[9] = {0, 4, 1, 3, 4, 2, 0, 1, 5}; static const float X[9] = {1.5f, -6, 2.5f, -5, 0.5f, 3, -6.5f, 1, -4}; static const float A[9] = {82, 70, 90, 76, 68, 86, 74, 79, 88};
  for (int i = 0; i < 9; i++) { bool l = X[i] < -3; v.push_back({Y[i], X[i], (l ? 1.15f : 1.42f) + 0.22f * h1(i, 7101), A[i], 5.0f * hs(i, 7102), 0.9f + 0.8f * h1(i, 7103), 6.28f * h1(i, 7104), K[i], h1(i, 7105), l ? 0.20f : 0.0f}); }
  int MT = m.mat([v](const Ctx& c) { int i = 0; dTallos(v, c.w, &i); Surf s; s.col = colTallo(v[i], c.w); s.spec = 0.16f; s.gloss = 16; s.bump = 0.05f * gn(dy(c.w.y - ty(v[i], c.w.z)) * 3.2f, c.w.z * 0.12f, 0, 0, 7110); return s; }); grupoFijo(m); m.use(MT); m.custom(V3(0, 32, 50), 70, [v](V3 q) { return dTallos(v, q); });
  int id = 0; auto sal = [&](V3 a, V3 b, V3 c, float w, int tipo, float lejos) { Hoja h; h.a = a; h.b = b; h.c = c; h.w = w; h.tipo = tipo; h.sd = h1(id, 7120); h.pli = 0.6f; h.lejos = lejos; ponHoja(m, h, pielHoja); };
  auto verde = [&](int i) { float q = h1(i, 7121); return q < 0.34f ? 0 : q < 0.54f ? 2 : q < 0.80f ? 1 : q < 0.93f ? 5 : 3; };
  for (int i = 0; i < 9; i++) { const Tallo& t = v[i]; float le = t.lejos * 1.2f, xx = le > 0 ? 2.0f : 4.0f; auto P = [&](float z) { return V3(tx(t, z), ty(t, z), z); };
    // lanza del cogollo
    { id++; float d = hs(id, 7130); V3 a = P(t.alto + 8); float up = std::min(27.f + 9 * h1(id, 7131), 126 - a.z); sal(a, a + V3(0.6f, d * 1.5f, up * 0.55f), a + V3(1.5f, d * 6, up), 1.20f, verde(id), le); }
    // hojas arqueadas a un lado y al otro
    int n = le > 0 ? 3 : 4; for (int k = 0; k < n; k++) { id++; float s = ((k + i) & 1) ? 1.f : -1.f, h = h1(id, 7132), g = h1(id, 7133); V3 a = P(t.alto + 9 - 7.0f * k); float up = std::min(13 + 13 * g, 124 - a.z); sal(a, a + V3(xx, s * (6 + 5 * h), up * 1.25f), a + V3(xx * 0.7f, s * (17 + 11 * g), up * 0.55f - 10 - 13 * h), 1.25f + 0.40f * h1(id, 7134), verde(id), le); }
    // hojas secas colgadas del tallo
    for (int k = 0; k < (le > 0 ? 1 : 2); k++) { id++; float s = hs(id, 7135) > 0 ? 1.f : -1.f, h = h1(id, 7136); V3 a = P(26 + 38 * h1(id, 7137) + 6 * k); a.x += t.r * 0.8f; sal(a, a + V3(2.2f, s * (4 + 5 * h), 4 - 5 * h), a + V3(1.4f, s * (3 + 6 * h), -15 - 12 * h1(id, 7138)), 1.05f + 0.35f * h, h1(id, 7139) < 0.5f ? 3 : h1(id, 7139) < 0.8f ? 4 : 6, le); } }
  // media altura: pocas hojas verdes que cruzan
  for (int i = 0; i < 5; i++) { id++; const Tallo& t = v[(i * 4 + 2) % 9]; float z = 34 + 7 * i, s = (i & 1) ? 1.f : -1.f, h = h1(id, 7140); V3 a(tx(t, z) + t.r, ty(t, z), z); sal(a, a + V3(3, s * (8 + 4 * h), 14 + 6 * h), a + V3(2, s * (17 + 7 * h), 2 - 10 * h), 1.30f, verde(id), t.lejos); }
  // maloja y brotes al pie
  for (int i = 0; i < 22; i++) { id++; float y = 64 * (i + h1(id, 7150)) / 22, s = hs(id, 7151), l = 5 + 8 * h1(id, 7152), h = h1(id, 7153); bool br = i % 5 == 0; V3 a(-3 + 8 * h, y, -1); sal(a, a + V3(0.5f, s * 3, l * 1.3f), a + V3(1, s * (7 + 6 * h), br ? l * 1.7f : l * 0.35f), 0.95f + 0.4f * h, br ? verde(id) : (i % 3 == 0 ? 4 : i % 3 == 1 ? 3 : 6), 0); }
}

// ---------- CADENAS_M: ocho cadenas de tres tamanios; el paso entra justo en 128 ----------
struct Cad { float y, x; int n; float r, R, giro, amp, ph; };
static float cy(const Cad& c, float z) { return c.y + c.amp * std::sin(2 * PI * z / 128 + c.ph); }
static float dCad(const Cad& c, V3 q) {
  float p = 128.f / c.n, y = dy(q.y - cy(c, q.z)), x = q.x - c.x; float od = std::hypot(y, x) - c.R - 2 * c.r; if (od > 1.5f) return od * 0.9f; float cg = std::cos(c.giro), sg = std::sin(c.giro), u = y * cg + x * sg, w = -y * sg + x * cg, L = p / 2 + c.r - c.R, b = 1e9f; int k = (int)std::floor(q.z / p);
  for (int i = -1; i <= 2; i++) { int j = k + i; float a = q.z - j * p; if (wrapi(j, 2)) b = std::min(b, eslabon(a, u, w, L, c.R, c.r)); else b = std::min(b, eslabon(a, w, u, L, c.R, c.r)); } return b * 0.94f;
}
static void cadenas_m(Model& m, const std::string&, float) {
  static const std::vector<Cad> v = {{7.0f, 1.5f, 16, 1.28f, 2.75f, 0.42f, 0.9f, 0.4f}, {40.5f, 0.5f, 16, 1.28f, 2.75f, -0.38f, 0.8f, 2.6f}, {18.5f, 3.0f, 20, 0.98f, 2.10f, -0.55f, 1.2f, 1.2f}, {52.0f, 2.5f, 20, 0.98f, 2.10f, 0.60f, 1.3f, 5.3f}, {26.5f, -4, 28, 0.68f, 1.45f, 0.5f, 1.4f, 2.0f}, {33.0f, 3.5f, 28, 0.68f, 1.45f, 0.3f, 1.2f, 3.7f}, {59.5f, -4.5f, 28, 0.68f, 1.45f, -0.6f, 1.2f, 1.7f}, {13.0f, -5, 28, 0.68f, 1.45f, -0.45f, 0.9f, 4.4f}};
  static const uint32_t B[3] = {0x5d6373, 0x6a7080, 0x7a808d}; int i = 0;
  for (auto& c : v) { i++; int g = c.r > 1.2f ? 0 : c.r > 0.8f ? 1 : 2; float le = c.x < -4 ? 0.62f : c.x < -1 ? 0.80f : 1.f; MatFn h = hierro(hop(B[g], 0.30f + 0.14f * h1(i, 7201), 540 + i)); int M = m.mat([h, c, le](const Ctx& k) { Surf s = h(k); s.col = s.col * le; float y = dy(k.w.y - cy(c, k.w.z)), x = k.w.x - c.x; float ro = sstep(c.R + 0.2f, c.R - c.r * 0.7f, std::hypot(y, x)); s.col = mix(s.col, hex(0x54301f) * le, ro * 0.35f); return s; });   // oxido donde los eslabones se tocan
    grupoFijo(m); m.use(M); Cad d = c; m.custom(V3(c.x, 32, 64), 80, [d](V3 q) { return dCad(d, q); }); }
}

int main(int c, char** v) { return calada(c, v, muro("CALADAS128", 64, 128), {{"CANA_R", cana_r, false, 34}, {"CADENAS_M", cadenas_m}}); }
