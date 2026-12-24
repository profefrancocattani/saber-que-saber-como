// q: dither=0.03 contrast=1.12 sat=1.12 sharpen=0.35
// Revolver de cana largo: hierro pavonado gastado, tambor de bronce, cachas de hueso con un tallo de cania grabado.
#include "manos.hpp"
using namespace sc;
static void build(Model& m, const std::string& f, float) {
  // pose del arma: pixel del eje a la altura del tambor, distancia, giro, cabeceo, ladeo
  float px = 246, py = 232, dx = 38.2f, yaw = 4.5f, pit = 6, rol = 6, mart = 40; V3 codo(28, -24.2f, -24.4f); bool amart = false, fuego = false;
  if (f == "f0") { py = 222; dx = 38.2f; pit = 11; mart = 0; fuego = true; }
  if (f == "f1") { py = 201; dx = 36.4f; pit = 32; mart = 0; yaw = 7; rol = 10; codo = V3(26, -22, -24); }
  if (f == "f2") { py = 213; dx = 38.2f; pit = 18; mart = 0; yaw = 5.5f; rol = 8; codo = V3(27, -22, -25); }
  if (f == "c0") { py = 232; dx = 37.8f; pit = 8; mart = 14; rol = 11; amart = true; }
  Bone W; W.r = rotZ(yaw) * rotY(-pit) * rotX(rol); W.o = enPixel(px, py, dx); auto w = [&](float x, float y, float z) { return W(x, y, z); }; auto D = [&](float x, float y, float z) { return W.dir(V3(x, y, z)); };
  auto loc = [W](V3 q) { return W.r.inv(q - W.o); };

  int PAV = m.mat(mTaller(m, W, mtPavon())), HIE = m.mat(mTaller(m, W, mtHierro())), BRO = m.mat(mTaller(m, W, mtBronce()));
  int NEG = m.mat(mPlain(hex(0x0c0a10), 0.05f));

  // cachas: curva del mango en el plano x,z
  auto eje = [](float z, float& cx, float& hx, float& hy) { float t = sat((-1.6f - z) / 11.4f); cx = -1.7f - 4.6f * t + 1.5f * t * t * t; hx = 2.35f - 0.55f * std::sin(t * PI) + 0.35f * t; hy = 1.45f + 0.12f * std::sin(t * 5) + 0.30f * t * t; };
  auto mango = [=](V3 q, float ex, float ey) { V3 l = loc(q); float cx, hx, hy; eje(l.z, cx, hx, hy); hx += ex; hy += ey; float a = (l.x - cx) / hx, b = l.y / hy, k0 = std::sqrt(a * a + b * b), k1 = std::sqrt(a * a / (hx * hx) + b * b / (hy * hy)); float d = k1 > 1e-4f ? k0 * (k0 - 1) / k1 : -hy; return smaxf(d, std::fabs(l.z + 7.3f) - 5.7f, 0.9f); };
  // grabado: tallo con nudos y hojas
  auto cania = [=](V3 l) { float cx, hx, hy; eje(l.z, cx, hx, hy); float x = l.x - cx + 0.15f * std::sin(l.z * 0.8f), z = l.z + 13, d = 9; d = std::min(d, std::fabs(std::fabs(x) - 0.42f)); float nz = z / 1.9f, fz = (nz - std::floor(nz) - 0.5f) * 1.9f; if (std::fabs(x) < 0.5f) d = std::min(d, std::fabs(fz));
    int k = (int)std::floor(nz); for (int j = k - 1; j <= k; j++) { float z0 = (j + 0.5f) * 1.9f, sd = (j & 1) ? 1.f : -1.f, u = x * sd - 0.42f, v = z - z0; if (u > 0 && u < 1.7f) d = std::min(d, std::fabs(v - (1.5f * u - 0.55f * u * u)) * 0.7f); } return sstep(0.05f, 0.16f, d); };
  int HUE = m.mat([=, &m](const Ctx& c) { V3 l = loc(c.w); Surf s; float n = fbm(V3(l.x * 1.2f, l.y, l.z * 0.35f), 0.8f, 4) * 0.5f + 0.5f, g = cania(l), r = rincon(m, c.w, c.n, 0.7f), e = filo(m, c.w, c.n, 0.25f); s.col = mix(hex(0xa08860), hex(0xe6d6ae), sat(n * 1.5f - 0.2f + 0.3f * e)) * (1 - 0.55f * r); s.col = mix(hex(0x2c1a14), s.col, g); s.bump = 0.10f * g; s.spec = 0.45f; s.gloss = 28; return s; });

  // la mano
  Agarre g; g.centro = w(-3.8f, 0, -6.7f); g.eje = D(0.36f, 0, 0.93f); g.dorso = D(-0.34f, -0.94f, 0.13f); g.avance = 0.2f; g.fijo[0] = true; g.meta[0] = w(1.7f, -0.2f, -5.0f); g.codo = codo; g.abre[1] = 2; g.pulDir = V3(0.45f, -0.05f, -0.90f);
  g.pulPunta = w(0.5f, 4.1f, -0.9f); g.pulPolo = V3(-0.86f, 0.43f, -0.23f); V3 piv(-1.6f, 0, -1.4f); M3 HM = rotY(-mart); auto mh = [&](float x, float y, float z) { return W(piv + HM * V3(x, y, z)); };
  if (amart) { g.pulPunta = w(-3.4f, 0.1f, 3.4f); g.pulDir = V3(-0.42f, 0.84f, 0.36f); g.pulPolo = V3(-0.6f, 0.75f, 0.25f); }
  Mano h = agarrar(false, g, [&](V3 q) { return mango(q, 0, 0); }); Manga mg; mg.desde = 6.8f; esculpirMano(m, h, mg);

  // mango
  m.group(); m.use(BRO); m.custom(w(-4, 0, -7), 8.5f, [=](V3 q) { return std::max(mango(q, 0.05f, -0.06f), std::fabs(loc(q).y) - 0.55f) * 0.8f; });
  m.group(); m.use(HUE); m.custom(w(-4, 0, -7), 8.5f, [=](V3 q) { V3 l = loc(q); return smaxf(mango(q, -0.12f, 0.05f), 0.52f - std::fabs(l.y), 0.12f) * 0.8f; });
  m.group(); m.use(BRO); m.sph(w(-4.2f, 1.62f, -5.2f), 0.36f); m.tor(w(-4.9f, 0, -13.4f), D(0, 1, 0), 0.85f, 0.2f);
  // armazon: puente superior, escudo redondo, costados con tornillos
  m.group(); m.use(HIE); m.box(w(2.6f, 0, 2.05f), V3(5.0f, 0.95f, 0.46f), W.r, 0.22f); m.cyl(w(-2.1f, 0, -1.5f), w(-0.5f, 0, -1.5f), 2.25f, 2.65f, 0.4f).k(0.3f); m.box(w(-1.7f, 0, -2.6f), V3(1.4f, 1.15f, 2.2f), W.r, 0.5f).k(0.6f); m.box(w(2.6f, 0, -5.0f), V3(4.8f, 0.95f, 0.45f), W.r, 0.25f).k(0.5f); m.box(w(7.0f, 0, -1.5f), V3(0.7f, 1.3f, 3.6f), W.r, 0.4f).k(0.5f);
  m.box(w(-2.8f, 0, 0.6f), V3(1.7f, 0.42f, 2.5f), W.r).sub(0.05f);  // canal del martillo
  m.box(w(-2.2f, 0, 2.6f), V3(0.7f, 0.95f, 0.50f), W.r, 0.15f); m.box(w(-2.2f, 0, 3.15f), V3(1.2f, 0.22f, 0.5f), W.r).sub(0.03f);  // alza
  m.box(w(3.0f, 0, 2.62f), V3(3.6f, 0.30f, 0.22f), W.r, 0.1f);  // nervio del puente
  m.group(); m.use(BRO); for (int s = -1; s <= 1; s += 2) { m.cyl(w(-1.6f, s * 1.1f, -1.0f), w(-1.6f, s * 1.45f, -1.0f), 0.42f, 0.36f, 0.05f); m.cyl(w(-1.2f, s * 1.1f, -3.6f), w(-1.2f, s * 1.42f, -3.6f), 0.36f, 0.30f, 0.05f); }
  // tambor de cinco, de bronce, con una linea grabada
  m.group(); m.use(BRO); m.cyl(w(-0.2f, 0, -1.5f), w(6.0f, 0, -1.5f), 3.15f, 3.02f, 0.28f); for (int i = 0; i < 5; i++) { float a = rad(90 + 36 + i * 72); V3 c(0, std::cos(a) * 3.35f, std::sin(a) * 3.35f - 1.5f); m.cap(w(2.2f, c.y, c.z), w(7.2f, c.y, c.z), 0.72f).sub(0.12f).mat_(BRO); } m.tor(w(0.75f, 0, -1.5f), D(1, 0, 0), 3.2f, 0.11f).sub(0.03f).mat_(BRO);
  m.group(); m.use(HIE); for (int i = 0; i < 5; i++) { float a = rad(90 + i * 72); m.cyl(w(-0.5f, std::cos(a) * 2.0f, std::sin(a) * 2.0f - 1.5f), w(0.1f, std::cos(a) * 2.0f, std::sin(a) * 2.0f - 1.5f), 0.82f, 0.82f, 0.08f); }
  // cano octogonal largo con zunchos de bronce
  m.group(); m.use(PAV); m.custom(w(20.5f, 0, 0), 14.6f, [=](V3 q) { V3 l = loc(q); float a = std::max(std::fabs(l.y), std::fabs(l.z)), b = (std::fabs(l.y) + std::fabs(l.z)) * 0.70711f, ap = mixf(1.66f, 1.42f, sat((l.x - 7) / 27)); return std::max(std::max(a, b) - ap, std::fabs(l.x - 20.5f) - 13.6f) * 0.9f; });
  m.box(w(20, 0, 1.55f), V3(13, 0.34f, 0.18f), W.r, 0.08f);
  m.group(); m.use(BRO); m.cyl(w(31.8f, 0, 0), w(34.4f, 0, 0), 1.86f, 1.98f, 0.35f); m.cyl(w(7.6f, 0, 0), w(9.0f, 0, 0), 2.12f, 1.98f, 0.25f); m.cyl(w(19.6f, 0, 0), w(20.6f, 0, 0), 1.88f, 1.84f, 0.2f);
  m.box(w(31.4f, 0, 2.1f), V3(1.3f, 0.24f, 0.85f), W.r, 0.1f).k(0.2f); m.sph(w(30.6f, 0, 3.0f), 0.50f);
  m.group(); m.use(HIE); m.cap(w(8, 0, -2.6f), w(20.5f, 0, -2.4f), 0.62f); m.sph(w(21.2f, 0, -2.4f), 0.95f); m.box(w(20.3f, 0, -1.7f), V3(0.4f, 0.35f, 0.8f), W.r);
  // guardamonte y gatillo
  m.group(); m.use(BRO); m.bez(w(6.0f, 0, -5.2f), w(5.0f, 0, -9.4f), w(0.6f, 0, -8.0f), 0.36f, 0.36f); m.bez(w(0.6f, 0, -8.0f), w(-1.4f, 0, -7.2f), w(-1.9f, 0, -5.6f), 0.36f, 0.38f);
  m.group(); m.use(HIE); m.bez(w(1.8f, 0, -5.0f), w(2.6f, 0, -6.2f), w(1.5f, 0, -7.2f), 0.38f, 0.28f);
  // martillo de espuela, como un gancho de guinche
  m.group(); m.use(HIE); m.cone(mh(0, 0, 0), mh(0.15f, 0, 3.0f), 0.70f, 0.60f); m.box(mh(0.3f, 0, 3.0f), V3(0.75f, 0.36f, 0.85f), W.r * HM, 0.15f).k(0.3f); m.bez(mh(-0.2f, 0, 3.4f), mh(-1.7f, 0, 3.4f), mh(-2.7f, 0, 4.7f), 0.48f, 0.42f).k(0.3f); m.box(mh(-2.3f, 0, 4.4f), V3(0.85f, 0.66f, 0.20f), W.r * HM * rotY(48), 0.12f).k(0.2f);
  for (int i = -1; i <= 1; i++) { V3 e = V3(-2.3f, 0, 4.4f) + rotY(48) * V3(i * 0.45f, 0, 0.24f); m.cap(mh(e.x, -0.8f, e.z), mh(e.x, 0.8f, e.z), 0.09f).sub(0.02f).mat_(HIE); }  // moleteado
  if (fuego) {  // dos capas de fuego y chispas finas
    V3 b = w(35.5f, 0, 0); Fuego a; a.c = b + V3(5, 0, 0.5f); a.r = 13; a.semilla = 7; a.nucleo = 0.50f; a.ruido = 0.30f; a.fr = 0.30f; a.tibio = 0.42f; a.leng = {{92, 40, 1.05f}, {40, 34, 0.90f}, {146, 34, 0.95f}, {-6, 32, 0.92f}, {186, 32, 0.90f}, {-46, 30, 0.65f}, {228, 30, 0.65f}}; llamarada(m, a);
    a.c = b + V3(3, 0, 0); a.r = 11; a.semilla = 2; a.nucleo = 0.46f; a.ruido = 0.15f; a.fr = 0.5f; a.tibio = 0; a.leng = {{92, 24, 1.22f}, {48, 18, 0.92f}, {135, 20, 0.98f}, {8, 17, 1.05f}, {176, 17, 0.95f}, {-38, 20, 0.8f}, {215, 20, 0.85f}, {70, 12, 0.72f}, {113, 10, 0.78f}}; llamarada(m, a); chispas(m, b, 16, 10, 21, 1.3f, 0.22f);
    m.light(w(32, 1, 9), V3(1.0f, 0.60f, 0.22f), 55, 4.6f); m.light(w(10, 5, 17), V3(1.0f, 0.54f, 0.18f), 52, 2.6f);
  }
  if (f == "f1") { V3 b = w(36, 0, 1); humareda(m, {{b + V3(1, 0, 1.5f), 2.0f}, {b + V3(1, 1.0f, 4.0f), 1.9f}, {b + V3(1, -0.6f, 6.5f), 1.7f}, {b + V3(1, 0.9f, 9.0f), 1.4f}, {b + V3(1, -0.4f, 11.0f), 1.0f}}, 5.3f, 0xb0a69c, 0x544a54, 0.6f); }
}
int main(int c, char** v) { return runMain(c, v, camaraArma("v_revolver", {"i0", "f0", "f1", "f2", "c0"}), build); }
