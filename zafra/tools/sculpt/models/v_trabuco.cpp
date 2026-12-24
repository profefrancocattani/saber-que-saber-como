// q: dither=0.03 contrast=1.12 sat=1.12 sharpen=0.35
// Trabuco naranjero: boca acampanada de bronce con hojas de cania grabadas, culata de quebracho, llave de percusion.
#include "manos.hpp"
using namespace sc;
static void build(Model& m, const std::string& f, float) {
  float px = 226, py = 238, dx = 53, yaw = 1.5f, pit = 4.5f, rol = 2, mart = -46; V3 codoD(30, -21, -27), codoI(37, 20, -31); bool fuego = false, humo = false; int carga = 0;
  if (f == "f0") { py = 232; dx = 50; pit = 9; mart = 0; fuego = true; }
  if (f == "f1") { py = 212; dx = 46; pit = 27; yaw = 4; rol = 5; mart = 0; humo = true; codoD = V3(28, -20, -25); codoI = V3(34, 20, -29); }
  if (f == "r2") { py = 246; dx = 51; pit = 1; yaw = 5; rol = 8; mart = -30; }
  if (f == "r0" || f == "r1") { carga = f == "r0" ? 1 : 2; pit = 108; yaw = 0; rol = 0; mart = 0; codoD = V3(38, -22, -36); }
  Bone W; W.r = rotZ(yaw) * rotY(-pit) * rotX(rol); W.o = enPixel(px, py, dx);
  if (carga) { W.r = rotX(-7) * rotY(-pit); V3 boca = carga == 1 ? enPixel(226, 226, 52) : enPixel(228, 238, 52); W.o = boca - W.r * V3(27, 0, 0); }
  auto w = [&](float x, float y, float z) { return W(x, y, z); }; auto D = [&](float x, float y, float z) { return W.dir(V3(x, y, z)); }; auto loc = [W](V3 q) { return W.r.inv(q - W.o); };

  // grabado de la campana: hojas de cania en corona y dos filetes junto al labio
  auto hojas = [](V3 l) { float ro = std::sqrt(l.y * l.y + l.z * l.z), d = 9; for (float x : {25.9f, 24.9f, 16.6f, 9.6f, 9.0f}) d = std::min(d, std::fabs(l.x - x)); if (l.x > 17 && l.x < 24.6f) { const int N = 11; float a = std::atan2(l.z, l.y) / (2 * PI) * N, k = a - std::floor(a) - 0.5f, esc = 2 * PI * ro / N, u = (l.x - 17) / 7.4f, an = 0.40f * std::pow(std::sin(PI * std::pow(u, 0.75f)), 0.8f); d = std::min(d, std::fabs(std::fabs(k) - an) * esc); if (u < 0.85f) d = std::min(d, std::fabs(k) * esc + 0.05f); } return sstep(0.10f, 0.26f, d); };
  int BRO = m.mat(mTaller(m, W, mtBronce(), hojas)), HIE = m.mat(mTaller(m, W, mtHierro())), COB = m.mat(mTaller(m, W, mtCobre())), QUE = m.mat(mMadera(m, W, hex(0x3a120c), hex(0x8e4224), 1.4f, 0.12f)), NEG = m.mat(mPlain(hex(0x0c0808), 0.02f));

  auto madera = [&](Model& q) {  // culata curva y fuste
    q.cone(w(18.5f, 0, -2.3f), w(2, 0, -2.6f), 1.85f, 2.35f); q.box(w(0.5f, 0, -2.3f), V3(4.6f, 2.75f, 2.0f), W.r, 1.2f).k(1.2f); q.cone(w(-2.5f, 0, -2.9f), w(-8.5f, 0, -7.2f), 2.45f, 2.05f).k(1.6f); q.cone(w(-8.5f, 0, -7.2f), w(-22, 0, -16.5f), 2.05f, 4.2f).k(1.2f); };
  auto campana = [=](V3 q) { V3 l = loc(q); float ro = std::sqrt(l.y * l.y + l.z * l.z), t = sat((l.x - 14) / 13), R = 2.25f + 5.6f * std::pow(t, 2.2f), dR = 5.6f * 2.2f * std::pow(t, 1.2f) / 13, k = 1 / std::sqrt(1 + dR * dR); float d = std::max((ro - R) * k, std::max(l.x - 27, 7 - l.x)); return std::max(d, -std::max((ro - R + 0.65f) * k, 12 - l.x)) * 0.9f; };

  // manos: la derecha en la garganta de la culata, la izquierda bajo el fuste
  auto gm = std::make_shared<Model>(); madera(*gm); gm->cyl(w(0, 0, 0), w(20, 0, 0), 2.6f); gm->finish(); auto obj = [gm](V3 q) { return gm->dist(q); };
  Agarre g; g.centro = w(-6.6f, 0, -6.0f); g.eje = D(0.42f, 0, 0.91f); g.dorso = D(-0.34f, -0.94f, 0.10f); g.fijo[0] = true; g.meta[0] = w(-1.0f, -0.6f, -6.6f); g.codo = codoD; g.pulDir = V3(0.45f, 0.10f, -0.88f); g.pulPunta = w(-1.8f, 3.4f, -2.4f); g.pulPolo = V3(-0.80f, 0.5f, -0.2f);
  auto mh = [&](float x, float y, float z) { return W(V3(-0.6f, -3.35f, -0.9f) + rotY(mart) * V3(x, y, z)); };
  if (f == "r2") { g.pulPunta = mh(-2.1f, 0.3f, 5.1f); g.pulDir = V3(-0.30f, 0.90f, 0.32f); g.pulPolo = V3(-0.55f, 0.80f, 0.25f); }
  if (carga) { g = Agarre(); g.centro = w(10.5f, 0, -1.0f); g.eje = D(0.97f, 0, 0.1f); g.dorso = D(-0.05f, -0.92f, 0.40f); g.codo = codoD; g.pulDir = V3(0.55f, 0.45f, -0.70f); g.pulPunta = w(14.5f, 2.6f, 2.2f); g.pulPolo = V3(-0.4f, 0.6f, 0.4f); }
  Mano der = agarrar(false, g, obj); Manga mg; mg.desde = 7; esculpirMano(m, der, mg);
  Agarre z; z.centro = w(12.5f, 0, -2.0f); z.eje = D(0.60f, 0.78f, 0.17f); z.dorso = D(-0.05f, 0.25f, -0.967f); z.codo = codoI; z.pulDir = V3(0.62f, 0.55f, -0.55f); z.pulPunta = w(17.0f, 3.6f, -0.2f); z.pulPolo = V3(-0.2f, 0.8f, 0.5f);
  mg.desde = 8.5f;
  if (carga == 1) {  // zurron de cuero que vuelca metralla en la boca
    V3 bo = enPixel(200, 176, 46), fo = enPixel(163, 160, 49); V3 e = norm(bo - fo); M3 E = frameZ(e, V3(0, 0, 1)); auto zz = std::make_shared<Model>();
    auto bolsa = [&](Model& q) { q.ell(fo + e * 1.2f - V3(0, 0, 0.6f), V3(4.1f, 4.1f, 4.9f), E).bumpy(0.55f, 0.28f); q.cone(fo + e * 3.0f, bo - e * 1.6f, 3.2f, 1.6f).k(1.6f).bumpy(0.3f, 0.5f); q.cone(bo - e * 1.7f, bo + e * 1.0f, 1.6f, 3.3f).k(0.5f).bumpy(0.25f, 0.7f); }; bolsa(*zz); zz->finish();
    Agarre a; a.centro = fo + e * 1.0f; a.dorso = V3(-0.45f, 0.80f, -0.35f); a.eje = V3(0.15f, 0.35f, 0.9f); a.codo = V3(31, 13, -27); a.pulDir = V3(0.55f, 0.45f, -0.70f); a.pulPunta = fo + e * 2.6f + V3(-4.1f, 0.2f, 1.6f); a.pulPolo = V3(0.1f, 0.9f, 0.3f);
    Mano izq = agarrar(true, a, [zz](V3 q) { return zz->dist(q); }); esculpirMano(m, izq, mg);
    Bone BZ{E, fo}; m.group(); m.use(m.mat(mCuero(m, BZ, hex(0x3c1c12), hex(0x9a6238), 0.05f))); bolsa(m); m.use(NEG); m.ell(bo + e * 1.9f, V3(2.7f, 2.7f, 2.4f), E).sub(0.15f).mat_(NEG);
    m.group(); m.use(m.mat(mFiber(hex(0x5a3c20), hex(0xc8a060), 3, 0.5f))); m.tor(bo - e * 1.35f, e, 2.15f, 0.40f); m.tor(bo - e * 2.05f, e, 2.25f, 0.40f); V3 cu = bo - e * 1.7f + V3(-2.3f, 0, -0.6f); m.bez(cu, cu + V3(-0.6f, 0.8f, -2.4f), cu + V3(-0.3f, 2.2f, -3.6f), 0.36f, 0.30f); m.bez(cu, cu + V3(-0.4f, -0.6f, -2.0f), cu + V3(0, 0.2f, -4.4f), 0.36f, 0.28f);  // cordon
    int FI = m.mat(mPlain(hex(0xaab2bc), 0.9f, 30)), FO = m.mat(mPlain(hex(0x9a5426), 0.3f, 12)); V3 bb = w(26.0f, 0, 0); m.group();  // clavos, tuercas y dientes de engranaje
    for (int i = 0; i < 26; i++) { float t = (i + 0.3f) / 26, h1 = hash1(i * 3 + 1), h2 = hash1(i * 5 + 2), h3 = hash1(i * 7 + 3); V3 c = bezp(bo + e * 0.8f, bo + e * 4.6f + V3(0, 0, 0.3f), bb, t) + V3(h1 - 0.5f, h2 - 0.5f, h3 - 0.5f) * (1.4f + 2.4f * t); V3 d = norm(V3(0.3f * (h2 - 0.5f), h3 - 0.5f, h1 - 0.5f)); m.use(i % 3 ? FI : FO);
      if (i % 4 == 0) m.box(c, V3(0.55f, 0.55f, 0.4f), frameZ(d), 0.08f); else if (i % 4 == 1) m.tor(c, V3(1, 0.3f * h1, h2 - 0.5f), 0.58f, 0.24f); else { m.cone(c - d * 1.3f, c + d * 1.2f, 0.26f, 0.10f); m.cyl(c - d * 1.4f, c - d * 1.15f, 0.5f); } }
  } else if (carga == 2) {  // baqueta: el puno empuja hacia el fondo
    V3 ej = D(1, 0, 0), bb = w(27, 0, 0), pu = bb + ej * 8.0f; auto vara = [=](V3 q) { V3 d = q - bb; float t = dot(d, ej); return len(d - ej * t) - 0.85f; };
    Agarre a; a.centro = pu; a.eje = ej; a.dorso = V3(-0.62f, 0.72f, -0.2f); a.codo = V3(31, 14, -26); a.pulDir = V3(0.55f, 0.35f, -0.75f); a.pulPunta = pu + ej * 2.6f + V3(-1.3f, -1.2f, 0); a.pulPolo = V3(-0.5f, 0.7f, 0.2f);
    Mano izq = agarrar(true, a, vara); esculpirMano(m, izq, mg);
    m.group(); m.use(QUE); m.cap(bb - ej * 9, bb + ej * 16.5f, 0.78f); m.group(); m.use(BRO); m.cyl(bb + ej * 15.8f, bb + ej * 17.6f, 1.05f, 1.35f, 0.25f); m.sph(bb + ej * 18.2f, 1.25f); m.tor(bb + ej * 15.6f, ej, 0.95f, 0.22f);
  } else { Mano izq = agarrar(true, z, obj); esculpirMano(m, izq, mg); }

  // madera, con alambre de cobre que ata una rajadura
  m.group(); m.use(QUE); madera(m); m.group(); m.use(COB); for (int i = 0; i < 4; i++) { float t = 0.05f + i * 0.13f; m.tor(mix(w(-2.5f, 0, -2.9f), w(-8.5f, 0, -7.2f), t), W.dir(V3(-6, 0, -4.3f)), mixf(2.5f, 2.35f, t), 0.17f); }
  // cano: recamara ochavada, molduras y campana
  m.group(); m.use(BRO); m.custom(w(3.6f, 0, 0), 5.4f, [=](V3 q) { V3 l = loc(q); float a = std::max(std::fabs(l.y), std::fabs(l.z)), b = (std::fabs(l.y) + std::fabs(l.z)) * 0.70711f; return std::max(std::max(a, b) - 2.62f, std::fabs(l.x - 3.6f) - 4.0f) * 0.9f; });
  m.group(); m.custom(w(18, 0, 0), 13.5f, campana); m.tor(w(27, 0, 0), D(1, 0, 0), 7.5f, 0.48f); m.tor(w(8.0f, 0, 0), D(1, 0, 0), 2.45f, 0.42f); m.tor(w(15.4f, 0, 0), D(1, 0, 0), 2.35f, 0.32f); m.sph(w(14.6f, 0, 2.75f), 0.42f);
  // zunchos de hierro y rabera
  m.group(); m.use(HIE); for (float x : {4.6f, 11.2f}) m.custom(w(x, 0, -1.2f), 5.2f, [=](V3 q) { V3 l = loc(q); V3 e((l.x - x), l.y / 2.95f, (l.z + 1.25f) / 4.15f); float r = std::sqrt(e.y * e.y + e.z * e.z); return std::max((r - 1) * 2.9f, std::fabs(e.x) - 0.55f) * 0.85f; });
  m.box(w(-2.3f, 0, 0.35f), V3(2.8f, 0.75f, 0.30f), W.r * rotY(-14), 0.15f); m.sph(w(-3.5f, 0, 0.45f), 0.42f);
  // llave: platina, chimenea con fulminante y pie de gato
  m.box(w(0.8f, -2.75f, -1.7f), V3(3.9f, 0.38f, 1.25f), W.r, 0.3f); m.sph(w(3.8f, -3.05f, -1.7f), 0.40f); m.cyl(w(2.6f, -2.5f, 1.0f), w(2.6f, -3.2f, 2.0f), 0.75f, 0.62f, 0.1f);
  m.cyl(mh(0, 0.35f, 0), mh(0, -0.45f, 0), 0.95f, 0.85f, 0.15f); m.cone(mh(0, 0, 0), mh(0.2f, 0, 2.5f), 0.72f, 0.60f).k(0.3f); m.cone(mh(0.2f, 0, 2.5f), mh(2.7f, 0, 3.3f), 0.62f, 0.78f).k(0.4f); m.bez(mh(0.1f, 0, 2.6f), mh(-1.3f, 0, 3.0f), mh(-2.2f, 0, 4.4f), 0.55f, 0.46f).k(0.3f); m.box(mh(-2.1f, 0, 4.5f), V3(1.0f, 0.78f, 0.24f), W.r * rotY(mart) * rotY(52), 0.14f).k(0.2f); for (int i = -1; i <= 1; i++) { V3 e = V3(-2.1f, 0, 4.5f) + rotY(52) * V3(i * 0.5f, 0, 0.28f); m.cap(mh(e.x, -0.9f, e.z), mh(e.x, 0.9f, e.z), 0.10f).sub(0.02f).mat_(HIE); }
  m.group(); m.use(COB); m.cyl(w(2.6f, -3.1f, 1.9f), w(2.6f, -3.6f, 2.7f), 0.52f, 0.48f, 0.08f);
  if (fuego) {
    V3 b = w(29, 0, 0); Fuego a; a.c = b + V3(9, 0, 1); a.r = 25; a.semilla = 5; a.nucleo = 0.55f; a.ruido = 0.34f; a.fr = 0.22f; a.tibio = 0.42f; a.leng = {{96, 44, 1.02f}, {52, 34, 0.92f}, {142, 36, 1.0f}, {14, 34, 1.02f}, {180, 32, 0.95f}, {-28, 30, 0.80f}, {214, 34, 0.85f}, {-62, 30, 0.6f}, {246, 30, 0.6f}}; llamarada(m, a);
    a.c = b + V3(5, 0, 0); a.r = 21; a.semilla = 8; a.nucleo = 0.50f; a.ruido = 0.18f; a.fr = 0.4f; a.tibio = 0; a.leng = {{88, 26, 1.12f}, {61, 17, 0.85f}, {122, 22, 1.0f}, {33, 20, 1.08f}, {155, 18, 0.88f}, {6, 16, 0.78f}, {184, 20, 1.02f}, {-20, 20, 0.92f}, {210, 16, 0.75f}, {-50, 18, 0.72f}, {236, 22, 0.80f}}; llamarada(m, a); chispas(m, b, 34, 19, 36, 2.1f, 0.26f);
    m.light(w(27, 0, 12), V3(1.0f, 0.58f, 0.20f), 62, 5.5f); m.light(w(10, 4, 22), V3(1.0f, 0.52f, 0.16f), 60, 2.6f);
  }
  if (humo) { V3 b = w(29, 0, 2); humareda(m, {{b + V3(4, 0, 3), 6.0f}, {b + V3(5, 5.5f, 5), 4.6f}, {b + V3(5, -5, 6), 4.8f}, {b + V3(6, 1.5f, 10), 5.0f}, {b + V3(6, -3, 14), 3.6f}, {b + V3(6, 4.5f, 14), 3.0f}, {b + V3(6, 1, 18.5f), 2.4f}}, 1.7f); }
}
int main(int c, char** v) { return runMain(c, v, camaraArma("v_trabuco", {"i0", "f0", "f1", "r0", "r1", "r2"}), build); }
