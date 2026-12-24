// q: dither=0.03 contrast=1.12 sat=1.12 sharpen=0.35
// Machete caniero: hoja corta y ancha con gancho en el lomo, oxido, filo recien pasado por la piedra, mango de madera atado con alambre.
#include "manos.hpp"
using namespace sc;
// perfil de la hoja en el plano x (largo), z (lomo arriba). Los tramos HF0..HF1 son el filo
static const float HOJA[][2] = {{0.6f, 2.0f}, {8, 2.25f}, {16, 2.5f}, {24, 2.7f}, {27.2f, 3.0f}, {28.9f, 3.9f}, {29.3f, 5.2f}, {28.4f, 6.4f}, {26.2f, 7.1f}, {28.8f, 8.0f}, {31.2f, 7.5f}, {32.9f, 6.0f}, {33.8f, 3.8f}, {34.2f, 1.2f}, {34.1f, -1.6f}, {33.4f, -4.0f}, {31.9f, -5.7f}, {29.6f, -6.6f}, {26.5f, -6.8f}, {22, -6.3f}, {16, -5.2f}, {10, -3.9f}, {5, -2.9f}, {2.2f, -2.4f}, {0.6f, -2.3f}};
static const int NH = 25, HF0 = 13, HF1 = 22;
static float hoja2d(float x, float z, float* filo = nullptr) {
  float d = 1e9f, df = 1e9f, s = 1; for (int i = 0, j = NH - 1; i < NH; j = i++) { float ex = HOJA[j][0] - HOJA[i][0], ez = HOJA[j][1] - HOJA[i][1], wx = x - HOJA[i][0], wz = z - HOJA[i][1], t = sat((wx * ex + wz * ez) / (ex * ex + ez * ez)), bx = wx - ex * t, bz = wz - ez * t, dd = bx * bx + bz * bz; d = std::min(d, dd); if (j >= HF0 && j < HF1) df = std::min(df, dd);
    bool c1 = z >= HOJA[i][1], c2 = z < HOJA[j][1], c3 = ex * wz > ez * wx; if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) s = -s; }
  if (filo) *filo = std::sqrt(df); return s * std::sqrt(d); }
static void build(Model& m, const std::string& f, float) {
  // pose: pixel y distancia del puno, direccion de la hoja, hacia donde mira el filo, codo
  V3 G = enPixel(285, 277, 47), d(0.76f, -0.07f, 0.65f), eh(0.35f, 0.93f, 0), codo(39, -25, -35.5f); float estela = 0;
  if (f == "a0") { G = enPixel(316, 216, 58); d = V3(0.22f, -0.38f, 0.89f); eh = V3(0.60f, 0.78f, 0.2f); codo = V3(44, -23.5f, -33); }
  if (f == "a1") { G = enPixel(262, 228, 52); d = V3(0.46f, 0.76f, 0.46f); eh = V3(0.2f, 0.45f, -0.9f); codo = V3(38, -20, -31); estela = 1; }
  if (f == "a2") { G = enPixel(196, 262, 49); d = V3(0.60f, 0.76f, -0.04f); eh = V3(-0.25f, 0.30f, -0.92f); codo = V3(37, -11, -33); estela = 0.5f; }
  if (f == "a3") { G = enPixel(240, 288, 46); d = V3(0.70f, 0.36f, 0.62f); eh = V3(0.3f, 0.85f, -0.4f); codo = V3(36, -18, -35); }
  d = norm(d); V3 e = norm(eh - d * dot(eh, d)), c = cross(e, d); Bone W; W.r = M3{d, -c, -e}; W.o = G + d * 6.2f;
  auto w = [&](float x, float y, float z) { return W(x, y, z); }; auto D = [&](float x, float y, float z) { return W.dir(V3(x, y, z)); }; auto loc = [W](V3 q) { return W.r.inv(q - W.o); };
  int HIE = m.mat(mTaller(m, W, mtHierro())), BRO = m.mat(mTaller(m, W, mtBronce())), QUE = m.mat(mMadera(m, W, hex(0x2e160c), hex(0x8a5530), 1.7f, 0.15f)), CUE = m.mat(mCuero(m, W, hex(0x2c1612), hex(0x7a4a2c)));
  // acero: lomo negro de fragua, picado de oxido, canaleta, sello del ingenio y bisel brillante
  int ACE = m.mat([=](const Ctx& x) { V3 l = loc(x.w); Surf s; float df, d2 = hoja2d(l.x, l.z, &df); float n = fbm(V3(l.x, l.z, 3), 0.28f, 4) * 0.5f + 0.5f, g = fbm(V3(l.x, l.z, 8), 1.5f, 3) * 0.5f + 0.5f, ra = noise(V3(l.x * 0.5f - l.z * 0.25f, l.z * 5 + l.x * 0.8f, 1), 1);
    float bis = sstep(1.35f, 1.10f, df + 0.10f * (g - 0.5f)), fil = sstep(0.34f, 0.16f, df), lom = sat((l.z + 1.5f) / 4.5f);
    s.col = mix(hex(0x545864), hex(0x80848c), sat(n * 1.3f - 0.15f + 0.16f * ra)); s.col = mix(s.col, hex(0x2a2a34), 0.80f * lom * lom * sat(0.35f + n)); s.col = s.col * (1 + 0.30f * sstep(0.55f, 0.75f, noise(V3(l.x * 0.35f + l.z * 1.9f, 2, 7), 1)) * (1 - lom)); 
    float ox = sstep(0.52f, 0.74f, n * 0.55f + g * 0.40f + 0.20f * lom * lom + 0.12f * sat(1 - l.x / 7)) * (1 - bis), pic = sstep(0.64f, 0.74f, fbm(V3(l.x, l.z, 5), 1.35f, 2) * 0.5f + 0.5f) * sat(0.3f + 0.9f * lom); s.col = mix(s.col, mix(hex(0x34150e), hex(0x8e4a20), sat(g * 1.7f - 0.45f)), 0.88f * ox); s.col = s.col * (1 - 0.45f * pic * (1 - bis));
    float can = std::fabs(l.z - 1.35f - 0.018f * l.x) < 0.24f && l.x > 6.5f && l.x < 25 ? 1.f : 0.f; s.col = s.col * (1 - 0.6f * can); if (std::fabs(l.z - 1.02f - 0.018f * l.x) < 0.10f && l.x > 6.5f && l.x < 25) s.col = s.col * 1.5f;
    float sx = l.x - 3.9f, sz = l.z + 0.1f, sr = std::sqrt(sx * sx + sz * sz), se = std::min(std::fabs(sr - 1.45f), std::min(std::fabs(std::fabs(sx) - 0.22f) + (std::fabs(sz) > 1.2f ? 1.f : 0.f), std::fabs(std::fabs(sx) - 0.85f + 0.55f * std::fabs(sz)) + (std::fabs(sz) > 0.75f ? 1.f : 0.f))); if (se < 0.13f && sr < 1.65f) s.col = s.col * 0.35f;  // sello
    s.col = mix(s.col, mix(hex(0x868c96), hex(0xc4c8cc), sat(0.5f + 0.6f * noise(V3(l.x * 2.6f, l.z * 0.8f, 2), 1))), bis); s.col = mix(s.col, hex(0xffffff), fil); if (df > 1.25f && df < 1.45f) s.col = s.col * 0.62f; if (d2 > -0.14f && df > 0.5f) s.col = mix(s.col, hex(0xb8bcc4), 0.7f);
    s.metal = 0.75f * (1 - ox) * (1 - 0.5f * lom); s.spec = mixf(0.34f, 0.06f, ox) + 0.14f * bis; s.gloss = mixf(20, 50, bis); s.bump = 0.05f * g * ox - 0.06f * can; return s; });

  auto mango = [=](V3 q, float ex) { V3 l = loc(q); float t = sat(-l.x / 12.6f), hz = 1.62f + 0.28f * std::sin(t * PI) + 0.75f * sstep(0.80f, 1.0f, t) + ex, hy = 1.22f + 0.16f * std::sin(t * PI) + 0.30f * sstep(0.80f, 1.0f, t) + ex, cz = -0.10f - 0.55f * sstep(0.55f, 1.0f, t); float a = (l.z - cz) / hz, b = l.y / hy, k0 = std::sqrt(a * a + b * b), k1 = std::sqrt(a * a / (hz * hz) + b * b / (hy * hy)); return k1 > 1e-4f ? k0 * (k0 - 1) / k1 : -hy; };
  auto tramo = [=](float x0, float x1, float ex, float red) { return [=](V3 q) { V3 l = loc(q); return smaxf(mango(q, ex), std::fabs(l.x - (x0 + x1) * 0.5f) - (x1 - x0) * 0.5f, red) * 0.85f; }; };
  // mano
  Agarre g; g.centro = G; g.eje = D(0.93f, 0, 0.37f); g.dorso = D(0, -1, 0.10f); g.codo = codo; g.abre[0] = 3; g.pulDir = V3(0.55f, 0.30f, -0.78f); g.pulPunta = w(-2.6f, 2.35f, -0.9f); g.pulPolo = V3(-0.55f, 0.75f, 0.1f);
  Mano h = agarrar(false, g, tramo(-12.6f, 0, 0, 0.3f)); Manga mg; mg.desde = 9; mg.largo = 30; esculpirMano(m, h, mg);
  // hoja
  m.group(); m.use(ACE); m.custom(w(17.5f, 0, 0.6f), 19.2f, [=](V3 q) { V3 l = loc(q); if (std::fabs(l.y) > 2.5f) return std::fabs(l.y) - 0.6f; float df, d2 = hoja2d(l.x, l.z, &df); for (V3 k : {V3(20.5f, 0, -6.25f), V3(27.4f, 0, -7.05f), V3(13.2f, 0, -4.85f), V3(34.4f, 0, -2.6f)}) d2 = std::max(d2, 0.42f - std::sqrt((l.x - k.x) * (l.x - k.x) + (l.z - k.z) * (l.z - k.z))); float th = 0.05f + 0.21f * sat(df / 1.3f); return std::max(d2, std::fabs(l.y) - th) * 0.9f; });
  // virola, mango, alambre y remaches
  m.group(); m.use(HIE); m.custom(w(0.4f, 0, 0), 3.2f, tramo(-0.7f, 1.5f, 0.32f, 0.25f)); m.group(); m.use(QUE); m.custom(w(-6.3f, 0, 0), 7.6f, tramo(-12.6f, 0, 0, 0.5f));
  m.group(); m.use(BRO); auto alambre = [=](float x0, float x1) { return [=](V3 q) { V3 l = loc(q); float a = std::atan2(l.z, l.y) / (2 * PI), u = l.x / 0.42f - a; float fx = std::fabs(u - std::round(u)) * 0.42f; return smaxf(mango(q, 0.05f + 0.17f * (1 - fx / 0.21f)), std::fabs(l.x - (x0 + x1) * 0.5f) - (x1 - x0) * 0.5f, 0.1f) * 0.6f; }; }; m.custom(w(-1.7f, 0, 0), 2.7f, alambre(-2.7f, -0.7f)); m.custom(w(-10.4f, 0, 0), 2.8f, alambre(-11.3f, -9.7f));
  for (float x : {-4.4f, -8.4f}) { m.group(); m.cyl(w(x, 1.55f, 0), w(x, -1.55f, 0), 0.42f, 0.42f, 0.1f); }
  // tiento de cuero en la punta del mango
  m.group(); m.use(CUE); { V3 p = w(-12.4f, 0, -0.6f), dn = V3(0, 0, -1) + h.u * h.u.z, r = h.p.o + h.u * 2.4f + norm(dn) * 2.0f, md = mix(p, r, 0.5f) + V3(-0.8f, 0, -4.6f); m.tor(p, D(0, 0.2f, 1), 0.85f, 0.26f); m.bez(p - d * 0.7f, md, r, 0.30f, 0.27f); m.bez(p - d * 0.7f, md + V3(0.5f, 0.9f, 0.8f), r, 0.27f, 0.25f); }
  // estela del tajo: rayas en arco pegadas al lomo que se afinan hacia atras, mas largas hacia la punta
  if (estela > 0) { const float A0 = 3.6f, AR = 7 + 31 * estela; auto polar = [=](V3 l, float& R, float& fr) { float X = l.x + 14; R = std::sqrt(X * X + l.z * l.z); fr = (std::atan2(l.z, X) * 180 / PI - A0) / AR; };
    m.group(); m.use(m.mat([=](const Ctx& x) { float R, fr; polar(loc(x.w), R, fr); fr = sat(fr); Surf s; float h = hash1((int)std::floor(R / 1.05f) * 5 + 1); s.col = mix(mix(hex(0x9aa2b4), hex(0xe6e8e8), h), hex(0x4a5070), sat(fr * 1.5f - 0.05f)); s.emit = 0.45f; s.spec = 0; return s; }));
    m.custom(w(14, 0, 12), 36, [=](V3 q) { V3 l = loc(q); float R, fr; polar(l, R, fr); float dy = std::fabs(l.y) - 0.04f; if (fr < 0 || fr > 1 || R < 21 || R > 48.1f) return std::max(dy, 0.3f); float b = R / 1.05f; int i = (int)std::floor(b); float u = std::fabs(b - i - 0.5f), L = (0.66f + 0.34f * hash1(i * 7 + 3)) * std::pow(sat((R - 21) / 25), 1.25f); return fr < L && u < 0.52f * std::pow(1 - fr / L, 0.55f) ? dy : std::max(dy, 0.f) + 0.22f; }); }
}
int main(int c, char** v) { return runMain(c, v, camaraArma("v_machete", {"i0", "a0", "a1", "a2", "a3"}), build); }
