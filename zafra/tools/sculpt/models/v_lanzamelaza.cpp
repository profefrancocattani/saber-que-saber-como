// q: dither=0.03 contrast=1.12 sat=1.12 sharpen=0.35
// Lanzamelaza: tubo de cobre hecho con cano de alambique, serpentin, zunchos de hierro y un tarro de vidrio con melaza hirviendo en la recamara.
#include "manos.hpp"
using namespace sc;
// vidrio con melaza hirviendo. vida: 1 = lleno, 2 = al disparar, 0 = vacio con restos. B: hueso del tarro, x a lo largo, -x el fondo
static MatFn mTarro(Bone B, float vida, float sem) {
  return [=](const Ctx& c) {
    V3 l = B.r.inv(c.w - B.o); Surf s; V3 v = norm(c.w); float fa = sat(-dot(c.n, v)), ro = std::sqrt(l.y * l.y + l.z * l.z); bool fondo = l.x < -4.6f && ro < 3.7f; V3 hv = norm(V3(-0.58f, 0.28f, 0.80f) - v); float br = sat(dot(c.n, hv));
    float id, vo = voronoi(l + V3(sem * 3, 0, sem), 0.62f, &id), n = fbm(l + V3(sem, 2, 5), 0.35f, 3), k = 0.50f + 0.45f * n + 0.30f * (sat(vo * 2.6f) - 0.55f) + 0.16f * (id - 0.5f);
    if (fondo) k += 0.30f * (1 - ro / 3.7f) - (std::fabs(ro - 2.9f) < 0.16f ? 0.35f : 0); else k += 0.45f * (fa - 0.55f) + 0.05f * l.z;
    if (vida < 0.5f) { s.col = mix(hex(0x1c0c0a), hex(0x6a3414), sat(0.25f + 0.8f * n + 0.4f * (1 - fa))); s.spec = 0.9f; s.gloss = 60; if (n < -0.12f) s.col = hex(0x8a4a18); return s; }
    k += (vida - 1) * 0.55f; s.emit = 1; s.spec = 0; static const uint32_t C[6] = {0x7a1408, 0xb8280a, 0xe8560c, 0xff941c, 0xffd050, 0xfff6c8}; float q = sat(k) * 4.99f; int i = std::min(4, (int)q); s.col = mix(hex(C[i]), hex(C[i + 1]), q - i);
    if (fa < 0.30f || (fondo && ro > 3.35f)) { s.emit = 0; s.col = mix(hex(0x5a2810), hex(0xc87830), sat(0.4f + n)); s.spec = 0.9f; s.gloss = 50; }  // canto del vidrio
    if (br > 0.985f) { s.emit = 1; s.col = hex(0xfffbdc); } return s; };
}
static void build(Model& m, const std::string& f, float) {
  float px = 226, py = 238, dx = 56, yaw = 1, pit = 9, rol = -7, vida = 1; V3 codoD(32, -15.2f, -31), codoI(37, 13.0f, -33); bool fuego = false, humo = false, carga = false;
  if (f == "f0") { py = 235; dx = 52; pit = 12; vida = 1.5f; fuego = true; }
  if (f == "f1") { py = 222; dx = 49; pit = 25; yaw = 3; rol = -3; vida = 0; humo = true; codoD = V3(30, -16, -29); codoI = V3(35, 15, -31); }
  if (f == "r0") { px = 246; py = 262; dx = 53; pit = 10; yaw = 9; rol = 14; vida = 0; carga = true; codoI = V3(30, 14, -27); }
  Bone W; W.r = rotZ(yaw) * rotY(-pit) * rotX(rol); W.o = enPixel(px, py, dx);
  auto w = [&](float x, float y, float z) { return W(x, y, z); }; auto D = [&](float x, float y, float z) { return W.dir(V3(x, y, z)); }; auto loc = [W](V3 q) { return W.r.inv(q - W.o); };
  // cobre martillado: abolladuras chicas
  auto mart = [](V3 l) { float id, v = voronoi(V3(l.x, l.y, l.z), 0.62f, &id); return 0.55f + 0.45f * sat(v * 2.2f); };
  int COB = m.mat(mTaller(m, W, mtCobre(), mart)), COL = m.mat(mTaller(m, W, mtCobre())), HIE = m.mat(mTaller(m, W, mtHierro())), BRO = m.mat(mTaller(m, W, mtBronce())), QUE = m.mat(mMadera(m, W, hex(0x2e140c), hex(0x7a4424), 1.6f, 0.15f)), CUE = m.mat(mCuero(m, W, hex(0x2c1612), hex(0x7a4a2c)));
  int MEL = m.mat([=](const Ctx& c) { Surf s; float n = fbm(c.w - W.o, 0.6f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x1c0a08), hex(0x6a2e0c), n); s.spec = 1.1f; s.gloss = 60; return s; });

  // manos: derecha en la empunadura inclinada, izquierda bajo el tubo (o trayendo otro tarro)
  V3 a0 = w(-5.4f, -10.4f, -11.3f), a1 = w(-2.8f, -6.7f, -1.6f); auto pal = [=](V3 q) { V3 ba = a1 - a0; float t = sat(dot(q - a0, ba) / dot(ba, ba)); return len(q - a0 - ba * t) - mixf(1.75f, 1.5f, t); };
  Agarre g; g.centro = mix(a0, a1, 0.56f); g.eje = norm(a1 - a0); g.dorso = D(-0.55f, -0.80f, 0.20f); g.codo = codoD; g.pulDir = V3(0.46f, 0.12f, -0.88f); g.pulPunta = w(-0.6f, -5.4f, -4.6f); g.pulPolo = V3(-0.85f, 0.45f, -0.2f); g.fijo[0] = true; g.meta[0] = w(1.6f, -6.6f, -3.4f); if (carga) { g.pulPunta = w(0.6f, -6.6f, -5.6f); g.pulPolo = V3(-0.80f, -0.25f, -0.55f); }  // al cargar el pulgar pasa por debajo de la recamara
  Mano der = agarrar(false, g, pal); Manga mg; mg.desde = 7; esculpirMano(m, der, mg); mg.desde = 8;
  auto tubo = [=](V3 q) { V3 l = loc(q); return std::sqrt(l.y * l.y + l.z * l.z) - 4.35f; };
  V3 ct; M3 TR; if (carga) { ct = enPixel(172, 196, 47); TR = rotZ(-24) * rotY(6) * rotX(10); }
  Bone TJ{TR, ct}, TA{W.r, w(0, 0, 0.4f)};
  if (!carga) { Agarre z; z.centro = w(15.5f, 0, 0); z.eje = D(0.72f, 0.52f, 0.46f); z.dorso = D(-0.16f, 0.72f, -0.67f); z.codo = codoI; z.pulDir = V3(0.62f, 0.55f, -0.55f); z.pulPunta = w(20.5f, 4.4f, 2.6f); z.pulPolo = V3(-0.2f, 0.8f, 0.5f); Mano izq = agarrar(true, z, tubo); esculpirMano(m, izq, mg); }
  else { auto vid = [=](V3 q) { V3 l = TJ.r.inv(q - TJ.o); return std::max(std::sqrt(l.y * l.y + l.z * l.z) - 4.1f, std::fabs(l.x) - 5); }; Agarre z; z.centro = TJ(-0.6f, 0, 0); z.eje = TJ.dir(V3(0.35f, 0.25f, 0.90f)); z.dorso = TJ.dir(V3(-0.25f, 0.90f, -0.35f)); z.codo = codoI; z.pulDir = V3(0.55f, 0.45f, -0.70f); z.pulPunta = TJ(0.2f, -2.6f, 4.05f); z.pulPolo = V3(-0.1f, 0.9f, 0.3f); Mano izq = agarrar(true, z, vid); esculpirMano(m, izq, mg); }

  // empunadura de madera y su brazo
  m.group(); m.use(QUE); m.cone(mix(a0, a1, -0.02f), mix(a0, a1, 0.86f), 1.75f, 1.5f); m.group(); m.use(HIE); m.sph(a0, 1.9f); m.bez(mix(a0, a1, 0.84f), w(-2.2f, -6.6f, 0.4f), w(-0.3f, -5.95f, 0.0f), 1.25f, 1.0f);
  // recamara: cuna de cobre abierta arriba
  m.group(); m.use(COB); m.cyl(w(-5.6f, 0, 0), w(6, 0, 0), 5.0f, 5.0f, 0.3f); m.cyl(w(-7, 0, 0.4f), w(4.6f, 0, 0.4f), 4.45f).sub(0.1f).mat_(COL); m.box(w(-0.9f, 0, 5.2f), V3(5.6f, 6, 4.2f), W.r).sub(0.15f).mat_(COL);
  m.group(); m.use(HIE); m.tor(w(-5.7f, 0, 0), D(1, 0, 0), 4.85f, 0.62f); for (int i = 0; i < 6; i++) { float a = rad(200 + i * 28); m.sph(w(-6.2f, std::cos(a) * 4.85f, std::sin(a) * 4.85f), 0.42f); } m.cyl(w(4.6f, 0, 0), w(6.6f, 0, 0), 5.45f, 5.45f, 0.35f); for (int i = 0; i < 10; i++) { float a = rad(i * 36 + 18); m.sph(w(5.6f, std::cos(a) * 5.45f, std::sin(a) * 5.45f), 0.48f); }
  // tubo, serpentin, zunchos y boca
  m.group(); m.use(COB); m.cyl(w(6, 0, 0), w(33, 0, 0), 4.1f, 3.8f); m.cone(w(29.5f, 0, 0), w(34, 0, 0), 3.8f, 4.9f).k(0.8f); m.cyl(w(33.6f, 0, 0), w(39, 0, 0), 5.8f).sub(0.05f).mat_(COL); m.cyl(w(26, 0, 0), w(39, 0, 0), 3.3f).sub(0.1f).mat_(COL); m.tor(w(33.6f, 0, 0), D(1, 0, 0), 4.75f, 0.55f);
  m.group(); m.use(COL); m.custom(w(11.6f, 0, 0), 8.0f, [=](V3 q) { V3 l = loc(q); float r = std::sqrt(l.y * l.y + l.z * l.z), a = std::atan2(l.z, l.y) / (2 * PI), ps = 1.75f, u = (l.x - 7.6f) / ps - a; float fx = (u - std::round(u)) * ps; float d = std::sqrt((r - 4.75f) * (r - 4.75f) + fx * fx) - 0.62f; return std::max(d, std::fabs(l.x - 11.5f) - 3.9f) * 0.75f; });
  m.bez(w(3.0f, 4.6f, 1.6f), w(4.6f, 7.8f, 3.0f), w(8.0f, 5.0f, 1.2f), 0.72f, 0.62f);
  m.group(); m.use(HIE); for (float x : {16.2f, 26.5f}) { m.cyl(w(x, 0, 0), w(x + 1.6f, 0, 0), 4.65f, 4.6f, 0.25f); m.box(w(x + 0.8f, 0, 4.9f), V3(0.8f, 0.9f, 0.75f), W.r, 0.15f); m.cyl(w(x + 0.8f, -1.6f, 5.0f), w(x + 0.8f, 1.6f, 5.0f), 0.38f); }
  m.group(); m.use(CUE); m.cyl(w(18.2f, 0, 0), w(26.2f, 0, 0), 4.35f, 4.3f, 0.2f).bumpy(0.12f, 0.6f);
  m.group(); m.use(MEL); for (int i = 0; i < 6; i++) { float a = rad(232 + i * 16), h = 1.0f + 2.4f * hash1(i * 5 + 4); V3 p = w(33.7f, std::cos(a) * 4.9f, std::sin(a) * 4.9f); m.cone(p, p - V3(0, 0, h), 0.55f, 0.30f).k(0.5f); m.sph(p - V3(0, 0, h), 0.48f).k(0.4f); }  // chorreado
  // tarro
  auto tarro = [&](Bone B, float vi, float sem) { m.group(); m.use(m.mat(mTarro(B, vi, sem))); m.cyl(B(-5.1f, 0, 0), B(2.8f, 0, 0), 4.05f, 4.05f, 0.75f); m.cone(B(2.2f, 0, 0), B(4.0f, 0, 0), 3.3f, 2.5f).k(0.8f); m.group(); m.use(HIE); m.tor(B(3.6f, 0, 0), B.dir(V3(1, 0, 0)), 2.8f, 0.42f); m.use(CUE); m.cyl(B(3.8f, 0, 0), B(5.0f, 0, 0), 2.75f, 2.6f, 0.4f); };
  if (vida > 0) tarro(TA, vida, 0.7f); else if (!carga) tarro(TA, 0, 0.7f); if (carga) tarro(TJ, 1, 2.3f);
  // grapa de hierro que traba el tarro
  if (!carga) { m.group(); m.use(HIE); m.custom(w(0.4f, 0, 0.4f), 6.2f, [=](V3 q) { V3 l = loc(q); float r = std::sqrt(l.y * l.y + (l.z - 0.4f) * (l.z - 0.4f)); return std::max(std::max(std::fabs(r - 4.55f) - 0.30f, std::fabs(l.x - 0.4f) - 0.75f), -l.z - 0.6f) * 0.85f; }); m.sph(w(0.4f, 0, 5.3f), 0.55f); }
  if (vida > 0) { m.light(w(-3.5f, 0, 6.5f), V3(1.0f, 0.42f, 0.10f), vida > 1 ? 28.f : 17.f, vida > 1 ? 3.2f : 2.4f); m.light(w(-7.5f, 0, 0.5f), V3(1.0f, 0.40f, 0.10f), 15, 1.8f); }
  if (carga) { m.light(TJ(-1, -3, 6), V3(1.0f, 0.42f, 0.10f), 17, 2.4f); m.light(TJ(-1, -7, -2), V3(1.0f, 0.42f, 0.10f), 16, 2.0f); }
  if (fuego) {
    V3 b = w(35, 0, 0); Fuego a; a.c = b + V3(7, 0, 1); a.r = 19; a.semilla = 6; a.nucleo = 0.62f; a.ruido = 0.42f; a.fr = 0.20f; a.tibio = 0.45f; a.leng = {{88, 50, 0.95f}, {38, 40, 0.92f}, {146, 42, 0.95f}, {-10, 36, 0.80f}, {190, 38, 0.85f}, {-48, 30, 0.65f}, {228, 30, 0.65f}}; llamarada(m, a);
    a.c = b + V3(4, 0, 0); a.r = 14; a.semilla = 9; a.nucleo = 0.66f; a.ruido = 0.30f; a.fr = 0.30f; a.tibio = 0; a.leng = {{80, 40, 1.05f}, {128, 34, 0.95f}, {30, 34, 1.0f}, {170, 30, 0.9f}, {-15, 28, 0.85f}, {212, 28, 0.8f}}; llamarada(m, a);
    m.group(); int GOT = m.mat([](const Ctx& c) { Surf s; float fa = sat(-dot(c.n, norm(c.w))); s.col = fa > 0.72f ? hex(0xffb030) : (fa > 0.42f ? hex(0xe8560c) : hex(0x8a1608)); s.emit = 1; s.spec = 0; return s; });
    for (int i = 0; i < 16; i++) { float an = rad(-35 + 250 * (i + 0.7f * hash1(i * 3)) / 16), r = 13 + 15 * hash1(i * 7 + 1), t = 0.5f + 1.0f * hash1(i * 5 + 2); V3 d(0, -std::cos(an), std::sin(an)); V3 p = b + V3(-1 + 3 * hash1(i), 0, 0) + d * r; m.use(i % 5 < 3 ? GOT : MEL); m.cone(p, p - d * (t * 2.2f), t, t * 0.35f); }
    m.light(w(33, 0, 13), V3(1.0f, 0.52f, 0.16f), 58, 5.0f); m.light(w(12, 3, 20), V3(1.0f, 0.48f, 0.14f), 54, 2.2f);
  }
  if (humo) { V3 b = w(35, 0, 1); humareda(m, {{b + V3(3, 0, 3), 4.4f}, {b + V3(4, 3.4f, 5.5f), 3.6f}, {b + V3(4, -3.0f, 7), 3.8f}, {b + V3(4, 1.4f, 10.5f), 3.4f}, {b + V3(4, -1.8f, 14), 2.6f}, {b + V3(4, 1.6f, 17), 1.9f}}, 2.9f, 0xb89c88, 0x4e3a40, 0.42f); }
}
int main(int c, char** v) { return runMain(c, v, camaraArma("v_lanzamelaza", {"i0", "f0", "f1", "r0"}), build); }
