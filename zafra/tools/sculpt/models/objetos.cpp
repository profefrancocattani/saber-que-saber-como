// Objetos que se levantan: curas, armaduras, municion, armas en el piso, fichas y mejoras.
// q: contrast=1.1 sat=1.15 sharpen=0.4 dither=0.03
#include "objcomun.hpp"
using namespace sc;
static const float EL = 16;  // camara un poco mas alta que la de los enemigos: deja ver bocas y contenidos
static const V3 CAM(std::cos(rad(EL)), 0, std::sin(rad(EL)));

// materiales de todos los objetos
static float sq(float v) { return v * v; }
struct Mats { int HIE, ACE, COB, BRO, LAT, PLO, CUE, CUEO, CUEC, ARP, PAP, SOG, HILO, HUE, OSC, BARRO, HOLL, COR, ROJO; };
static Mats mats(Model& m) {
  Mats M;
  M.HIE = m.mat(mBrunido(HIERRO, 10, OXIDO, 6.5f, 0.34f, 0.3f)); M.ACE = m.mat(mBrunido(HIERRO, 13.5f, HIERRO, 7, 0.25f, 0.5f, 60));
  M.COB = m.mat(mBrunido(OXIDO, 10.5f, VERDIN, 9, 0.2f, 0.35f)); M.BRO = m.mat(mBrunido(BRONCE, 9, BRONCE, 4, 0.3f, 0.45f)); M.LAT = m.mat(mBrunido(BRONCE, 10.3f, BRONCE, 6, 0.2f, 0.6f, 50)); M.PLO = m.mat(mBrunido(HIERRO, 9.5f, HIERRO, 5, 0.3f, 0.7f, 20));
  M.CUE = m.mat(mLeather(pal(CUERO, 13), pal(CUERO, 9))); M.CUEO = m.mat(mLeather(pal(CUERO, 9), pal(CUERO, 5))); M.CUEC = m.mat(mLeather(pal(CUERO, 15), pal(CUERO, 12)));
  M.ARP = m.mat(mCloth(pal(BAGAZO, 13), pal(BAGAZO, 7), 2.4f, 0.4f)); M.PAP = m.mat(mPapel()); M.SOG = m.mat(mSoga(BAGAZO, 6, 13)); M.HILO = m.mat(mSoga(HUESO, 8, 14, 4));
  M.HUE = m.mat(mBone(pal(HUESO, 15), pal(HUESO, 9))); M.OSC = m.mat(mPlain(pal(CUERO, 1.5f), 0)); M.COR = m.mat(mNoise(pal(BAGAZO, 13), pal(CUERO, 9), 1.6f, 0.2f)); M.ROJO = m.mat(mCloth(pal(SANGRE, 13), pal(SANGRE, 8), 2.6f, 0.4f));
  M.BARRO = m.mat([](const Ctx& c) { Surf s; float n = fbm(wl(c), 0.35f, 4) * 0.5f + 0.5f, a = std::sin(wl(c).z * 3.1f + 0.6f * noise(wl(c), 0.25f)); float t = 11.5f + (n - 0.5f) * 6 + a * 0.7f - 7.5f * sstep(6.5f, 0.5f, wl(c).z + 2.5f * (n - 0.5f)); s.col = pal(LADRILLO, t); s.bump = 0.1f * a + 0.2f * n; s.spec = 0.3f; s.gloss = 14; return s; });
  M.HOLL = m.mat(mTono(CENIZA, 1, 4, 0.5f)); return M;
}

// ---------- curas y bonos ----------
static float guarapo(Model& m, const Mats& M) {  // botella verde de jugo de cania
  VidrioP v; v.nivel = 13.2f; int VID = m.mat(mVidrio(CAM, v)); V3 o(0, -1.2f, 0);
  m.group(); m.use(VID); m.cyl(o + V3(0, 0, 0.1f), o + V3(0, 0, 11), 4.6f, 4.5f, 0.9f); m.cone(o + V3(0, 0, 10.2f), o + V3(0, 0, 15), 4.1f, 1.5f).k(1.6f); m.cyl(o + V3(0, 0, 14), o + V3(0, 0, 20), 1.75f, 1.6f, 0.2f).k(1.2f); m.tor(o + V3(0, 0, 19.4f), V3(0, 0, 1), 1.55f, 0.75f);
  m.group(); m.use(M.COR); m.cyl(o + V3(0, 0, 19.5f), o + V3(0, 0, 22.2f), 1.25f, 1.55f, 0.3f);
  m.group(); m.use(M.PAP); m.cyl(o + V3(0, 0, 3), o + V3(0, 0, 9.6f), 4.72f, 4.7f, 0.1f); int CV = m.mat(mTono(CANAVERAL, 7, 10)), NU = m.mat(mTono(SANGRE, 9, 11));
  m.box(o + V3(5, -0.9f, 6.3f), V3(2, 0.55f, 3.4f), rotX(6)).paint(CV, 0.1f); m.box(o + V3(5, 1.1f, 6.3f), V3(2, 0.55f, 3.4f), rotX(-8)).paint(CV, 0.1f); m.box(o + V3(5, 0, 3.6f), V3(2, 6, 0.32f)).paint(NU, 0.1f); m.box(o + V3(5, 0, 9), V3(2, 6, 0.32f)).paint(NU, 0.1f);
  m.group(); m.use(M.HILO); for (int i = 0; i < 3; i++) m.tor(o + V3(0, 0, 15.6f + i * 0.75f), V3(0.05f * i, 0.08f, 1), 1.95f, 0.45f);
  // trozo de cania cortada apoyado al pie
  int CA = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.l, 0.5f, 3); float nd = std::fabs(std::fmod(c.l.z + 0.4f, 4.4f) - 2.2f); s.col = pal(CANAVERAL, 12.5f + 1.5f * n - 5 * sstep(0.45f, 0.15f, nd)); s.bump = 0.35f * sstep(0.7f, 0.2f, nd); s.spec = 0.5f; s.gloss = 25; return s; }); int PU = m.mat(mTono(BAGAZO, 13, 15, 1.2f));
  V3 a(3.2f, 1.6f, 1.55f), b(0.4f, 8.8f, 6.6f); m.group(); m.use(CA); m.cyl(a, b, 1.5f, 1.5f, 0.15f); m.group(); m.use(PU); m.cyl(a - norm(b - a) * 0.25f, a + norm(b - a) * 0.3f, 1.3f); m.cyl(b - norm(b - a) * 0.3f, b + norm(b - a) * 0.3f, 1.3f);
  return 4.6f;
}
static float locro(Model& m, const Mats& M) {  // olla de barro con locro que humea
  m.group(); m.use(M.BARRO); m.ell(V3(0, 0, 8), V3(12, 12, 9.2f)); m.box(V3(0, 0, -5), V3(20, 20, 5.1f)).sub(0.6f).mat_(0); m.box(V3(0, 0, 20.6f), V3(20, 20, 6.2f)).sub(0.4f).mat_(0); m.cyl(V3(0, 0, 13), V3(0, 0, 16.2f), 9.4f, 10.4f, 0.6f).k(1.4f); m.cyl(V3(0, 0, 13.2f), V3(0, 0, 18), 8.3f, 9.2f).sub(0.3f).mat_(0);
  m.group(0.8f); m.use(M.BARRO); for (int s = -1; s <= 1; s += 2) m.bez(V3(0, s * 9.8f, 14.6f), V3(0, s * 17.2f, 13.6f), V3(0, s * 11.4f, 7.2f), 1.45f, 1.15f);
  // guarda pintada con cal
  int CAL = m.mat(mTono(HUESO, 11, 14, 0.8f)); for (int i = -4; i <= 4; i++) { float a = i * 0.24f; V3 n(std::cos(a), std::sin(a), 0); float s = (i & 1) ? 1.f : -1.f; m.box(n * 11.6f + V3(0, 0, 10.2f), V3(2, 0.42f, 1.9f), rotZ(a * 180 / PI) * rotX(s * 40)).paint(CAL, 0.12f); }
  // guiso: choclo, porotos, zapallo y grasita colorada
  int SOP = m.mat([](const Ctx& c) { Surf s; float n = fbm(wl(c), 0.35f, 3) * 0.5f + 0.5f, g = sstep(0.62f, 0.7f, n); s.col = mix(pal(BRONCE, 11.5f + 3 * n), pal(OXIDO, 12), g); s.bump = 0.2f * n; s.spec = 0.9f; s.gloss = 40; s.emit = 0.15f; return s; }); int CH = m.mat(mTono(BRONCE, 13, 15, 1)), PO = m.mat(mTono(HUESO, 13, 15, 1)), ZA = m.mat(mTono(OXIDO, 12, 15, 1)), VE = m.mat(mTono(CANAVERAL, 9, 13, 1));
  m.group(); m.use(SOP); m.ell(V3(0, 0, 15), V3(8.8f, 8.8f, 1.6f)).bumpy(0.3f, 0.5f); for (int i = 0; i < 30; i++) { float a = hash1(i) * 6.283f, r = std::sqrt(hash1(i + 40)) * 7.6f; V3 p(std::cos(a) * r, std::sin(a) * r, 16.7f - r * r * 0.018f); int k = i % 5; m.group(); m.use(k == 0 ? ZA : (k == 1 ? PO : (k == 4 ? VE : CH))); if (k == 0) m.box(p, V3(1.2f, 1.1f, 0.9f), rotZ(a * 60) * rotX(20), 0.35f); else m.ell(p, V3(0.95f, 0.7f, 0.65f), rotZ(a * 57)); }
  // cuchara de palo
  int CUC = m.mat(mMadera(2, 7, 13, 3)); m.group(); m.use(CUC); V3 a(-1, 3.5f, 15.5f), b(-4, 14.5f, 25); m.cone(a, b, 0.75f, 0.95f); m.sph(b, 1.25f).k(0.5f);
  // humo: cintas que se afinan y se abren
  int HU = m.mat([](const Ctx& c) { Surf s; s.col = pal(HUESO, 14.5f - 5.5f * c.t); s.emit = 0.45f; s.spec = 0; return s; });
  for (int i = 0; i < 3; i++) { float y = -5 + i * 4.3f, h = i == 1 ? 3.f : 0.f, d = i == 1 ? -1.f : 1.f; V3 p0(1, y, 16.8f), p1(1, y - 2.2f * d, 21.5f + h * 0.5f), p2(1, y + 1.8f * d, 26 + h); m.group(); m.use(HU); m.bez(p0, V3(1, y + 2.6f * d, 18.6f), p1, 0.5f, 1.0f); m.bez(p1, V3(1, y - 5 * d, 24.5f + h * 0.6f), p2, 1.0f, 0.25f).k(0.4f); }
  m.light(V3(4, -2, 20), V3(1, 0.7f, 0.3f), 12, 0.7f); return 9;
}
static float tableta(Model& m, const Mats& M) {  // tableta de miel de cania a medio envolver
  int MI = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.l, 0.5f, 3) * 0.5f + 0.5f, f = sat(dot(c.n, CAM)); s.col = pal(MELAZA, 10.4f + 3.2f * n) * V3(1.05f, 0.92f, 0.45f); s.bump = 0.1f * n; s.spec = 0.16f; s.gloss = 40; s.emit = 0.08f; return s; }); int AZ = m.mat(mTono(NOCHE, 9, 12, 0.6f)), RO = m.mat(mTono(SANGRE, 11, 13, 0.6f));
  // la de atras, envuelta entera con las puntas retorcidas
  Bone b{rotZ(-10), V3(-3.4f, 0.6f, 2.1f)}; m.group(); m.use(M.PAP); m.box(b.o, V3(3.4f, 5.2f, 2.0f), b.r, 0.7f).bumpy(0.12f, 0.6f); for (int s = -1; s <= 1; s += 2) { m.cone(b(0, s * 5.0f, 0), b(0, s * 6.4f, 0), 1.1f, 0.8f).k(0.7f); for (int i = -2; i <= 2; i++) m.cone(b(0.2f * i, s * 6.2f, 0.1f * i), b(0.3f * i, s * (8.6f - 0.25f * std::fabs((float)i)), i * 0.95f), 0.5f, 0.65f).k(0.3f); }
  m.box(b(0, 0, 0), V3(5, 1.2f, 3), b.r).paint(AZ, 0.12f); m.box(b(0, -2.2f, 0), V3(5, 0.35f, 3), b.r).paint(AZ, 0.12f); m.box(b(0, 2.2f, 0), V3(5, 0.35f, 3), b.r).paint(AZ, 0.12f);
  // la de adelante, abierta, recostada sobre la otra
  Bone t{rotZ(8) * rotY(-34), V3(1.2f, -0.4f, 4.6f)}; m.group(); m.use(MI); m.box(t(0, -0.6f, 0), V3(1.25f, 5.6f, 3.9f), t.r, 0.4f); for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) m.box(t(1.3f, -4.2f + j * 3.4f, -1.75f + i * 3.5f), V3(0.45f, 1.35f, 1.4f), t.r, 0.3f).k(0.25f); m.sph(t(0.6f, -6.4f, 3.6f), 1.7f).sub(0.2f).mat_(0); m.sph(t(0.6f, -6.9f, 1.4f), 1.5f).sub(0.2f).mat_(0);
  m.group(); m.use(M.PAP); m.custom(t(0, 3.4f, -0.4f), 6.5f, [=](V3 q) { V3 l = t.r.inv(q - t.o); float e = 0.35f * std::sin(l.z * 2.3f) + 0.55f * std::sin(l.z * 0.9f + 1); float d = std::max(std::max(std::fabs(l.x) - 1.85f, std::fabs(l.z) - 4.45f), std::max(1.0f + e - l.y, l.y - 5.6f)); return d * 0.85f; }).bumpy(0.12f, 0.7f); m.box(t(0, 3.2f, 0), V3(4, 0.55f, 6), t.r).paint(RO, 0.12f); m.box(t(0, 4.6f, 0), V3(4, 0.3f, 6), t.r).paint(RO, 0.12f);
  for (int i = 0; i < 4; i++) { float z = -3.4f + i * 2.3f; m.group(); m.use(M.PAP); m.cone(t(1.4f, 1.6f, z), t(2.9f + 0.4f * (i & 1), 0.0f - 0.5f * (i & 1), z + 0.3f), 0.75f, 0.3f); }
  return 4.4f;
}
// ---------- armaduras ----------
// distancia a un poligono 2D (negativa adentro)
static float poli(const std::vector<V3>& v, float y, float z) { float d = 1e9; bool in = false; size_t n = v.size(); for (size_t i = 0, j = n - 1; i < n; j = i++) { float ey = v[j].y - v[i].y, ez = v[j].z - v[i].z, wy = y - v[i].y, wz = z - v[i].z; float t = sat((wy * ey + wz * ez) / (ey * ey + ez * ez)); float by = wy - ey * t, bz = wz - ez * t; d = std::min(d, by * by + bz * bz); if ((v[i].z > z) != (v[j].z > z) && y < ey * (z - v[i].z) / ez + v[i].y) in = !in; } d = std::sqrt(d); return in ? -d : d; }
static float chapita(Model& m, const Mats& M) {  // escama de cobre batido: una chapa de armadura
  std::vector<V3> P = {{0, -5.2f, 11.6f}, {0, 5.2f, 11.6f}, {0, 6.4f, 10.2f}, {0, 6.1f, 5.6f}, {0, 3.6f, 1.6f}, {0, 0, -0.4f}, {0, -3.6f, 1.6f}, {0, -6.1f, 5.6f}, {0, -6.4f, 10.2f}};
  Bone t{rotZ(-16) * rotY(-24), V3(0, 0, 0.2f)}; auto prof = [](float y, float z) { return 2.2f - 0.085f * y * y - 0.022f * (z - 6) * (z - 6) + 0.85f * std::exp(-y * y * 0.9f); };
  int CO = m.mat([=](const Ctx& c) { Surf s; V3 l = t.r.inv(wl(c) - t.o); float d = -poli(P, l.y, l.z), n = fbm(l, 0.45f, 4) * 0.5f + 0.5f, g = noise(V3(l.y, l.z, 4), 0.55f); float ve = sstep(0.5f, 0.75f, n + 0.45f * sstep(2.6f, 0.6f, d) - 0.12f) * sstep(0.5f, 1.2f, d); V3 co = mix(pal(OXIDO, 9.2f + 2.4f * g + 1.6f * sstep(1.2f, 0.5f, d)), pal(PIEL, 11 + 2 * g), 0.35f); s.col = mix(co, pal(VERDIN, 8.5f + 4 * n), ve * 0.9f); s.metal = 1 - ve; s.spec = mixf(1.0f, 0.1f, ve); s.gloss = mixf(26, 6, ve); s.bump = 0.35f * g + 0.1f * n; return s; });
  m.group(); m.use(CO); m.custom(t.o + V3(0, 0, 6), 11, [=](V3 q) { V3 l = t.r.inv(q - t.o); float d2 = poli(P, l.y, l.z); float rib = 0.55f * sstep(-1.3f, -0.7f, d2); return std::max(d2, std::fabs(l.x - prof(l.y, l.z)) - 0.5f - rib) * 0.6f; });
  for (int s = -1; s <= 1; s += 2) remache(m, t(prof(3.4f, 9.4f) + 0.5f, s * 3.4f, 9.2f), t.dir(V3(1, s * 0.25f, 0.1f)), 1.25f, 0, M.LAT); m.group(); m.use(M.CUE); m.bez(t(1, -1.2f, 10.8f), t(1.4f, 0, 15.8f), t(1, 1.2f, 10.8f), 0.62f, 0.62f);
  return 1.6f;
}
static float guardamonte(Model& m, const Mats& M) {  // dos alas de cuero crudo, como las de los gauchos del monte
  std::vector<V3> P = {{0, 0.9f, 23}, {0, 4.7f, 25.2f}, {0, 10.3f, 25.8f}, {0, 15.4f, 23.4f}, {0, 16.9f, 17.5f}, {0, 15.6f, 10}, {0, 12.6f, 3.6f}, {0, 8.9f, 0.4f}, {0, 6.0f, 1.6f}, {0, 4.3f, 7}, {0, 3.0f, 13}, {0, 1.3f, 17}};
  auto prof = [](float y, float z) { float u = (y - 8.4f) / 8.4f, w = (z - 12) / 12; return 3.2f - 3.4f * u * u - 1.2f * w * w + 0.55f * std::sin(z * 0.55f + y * 0.35f); };
  for (int s = -1; s <= 1; s += 2) { float sd = (float)s;
    int CU = m.mat([=](const Ctx& c) { Surf o; float y = wl(c).y * sd, z = wl(c).z, d = -poli(P, y, z); float n = fbm(V3(y * sd, z, 3 * sd), 0.16f, 4) * 0.5f + 0.5f, f = fbm(V3(y * 1.6f, z * 0.6f, 2), 1, 3); float v = std::min(1.f, voronoi(V3(y, z, sd * 9), 0.55f) * 4);
      V3 pelo = mix(pal(CUERO, 9.5f + 2 * f), pal(HUESO, 13.5f + 1.5f * f), sstep(0.53f, 0.58f, n)); V3 borde = pal(CUERO, 13.2f + 1.5f * f); o.col = d < 2.3f ? borde * (0.8f + 0.2f * v) : pelo; float st = std::fabs(d - 2.3f); if (st < 0.42f) o.col = pal(CUERO, 4); else if (std::fabs(d - 1.2f) < 0.34f) { float a = std::atan2(z - 12, y - 9) * 14; if (std::sin(a * 1.6f) > -0.2f) o.col = pal(HUESO, 15); }
      o.bump = d < 2.3f ? 0.45f : 0.22f * f; o.spec = 0.25f; o.gloss = 14; return o; });
    m.group(); m.use(CU); m.custom(V3(1, sd * 9.5f, 13), 17, [=](V3 q) { float y = q.y * sd; float d2 = poli(P, y, q.z); return std::max(d2, std::fabs(q.x - prof(y, q.z)) - 0.6f) * 0.62f; });
    // tachas de bronce en la curva de arriba
    for (int i = 0; i < 4; i++) { static const float Y[4] = {4.3f, 8.6f, 12.6f, 15.0f}, Z[4] = {23.3f, 24, 22.8f, 18.6f}; float y = Y[i], z = Z[i]; remache(m, V3(prof(y, z) + 0.7f, sd * y, z), V3(1, 0, 0.1f), 0.95f, 0, M.LAT); }
    // tientos que cuelgan de la union
    for (int i = 0; i < 3; i++) { m.group(); m.use(M.CUEC); m.bez(V3(3.2f, sd * (0.5f + i * 0.4f), 18.5f), V3(4.6f, sd * (1.0f + i * 0.9f), 13), V3(4.0f, sd * (0.4f + i * 1.3f), 7.2f - i * 1.6f), 0.5f, 0.35f); } }
  // yugo y argolla del medio
  m.group(); m.use(M.CUEO); m.box(V3(2.2f, 0, 20.2f), V3(1.1f, 2.7f, 3.6f), rotY(-6), 0.8f).bumpy(0.2f, 0.5f); m.group(); m.use(M.LAT); m.tor(V3(3.8f, 0, 20.4f), V3(1, 0, 0.15f), 1.9f, 0.62f); m.sph(V3(3.6f, 0, 20.4f), 0.9f);
  return 4;
}
static float peto(Model& m, const Mats& M) {  // peto de chapas de caldera remachadas
  int CH = m.mat([](const Ctx& c) { Surf s; float n = fbm(wl(c), 0.28f, 4) * 0.5f + 0.5f, r = sstep(0.6f, 0.78f, n), l = noise(V3(wl(c).y * 2.4f, wl(c).z * 0.3f, 1), 1); s.col = mix(pal(HIERRO, 11 + 1.2f * l + (n - 0.5f) * 3), pal(OXIDO, 7 + 5 * n), r * 0.85f); s.metal = 1 - 0.8f * r; s.spec = mixf(1, 0.15f, r); s.gloss = mixf(38, 8, r); s.bump = 0.12f * r; return s; });
  Bone b{rotZ(-16), V3(0, 0, 0)}; auto L = [=](V3 q) { return b.r.inv(q); };
  auto torso = [=](V3 l) { float a = len(V3(l.x / 7.2f, l.y / 12.2f, (l.z - 18) / 11.5f)) - 1, e = len(V3((l.x + 0.5f) / 6.6f, l.y / 9.8f, (l.z - 6) / 12.5f)) - 1; return smin(a * 7.5f, e * 7, 2.5f); };
  auto corta = [=](V3 l, float d) { d = smaxf(d, -(len(V3(l.x * 0.8f, l.y, (l.z - 28.5f) * 0.9f)) - 6.2f), 0.6f); d = smaxf(d, -(len(V3(l.x * 0.5f, std::fabs(l.y) - 14.6f, (l.z - 16.5f) * 0.72f)) - 5.4f), 0.6f); d = smaxf(d, 0.4f - l.z, 0.3f); return smaxf(d, l.z - 26.5f, 0.4f); };
  // chapas superpuestas: cada una sale un poco mas que la de abajo
  m.group(); m.use(CH); m.custom(V3(0, 0, 13), 19, [=](V3 q) { V3 l = L(q); float sal = 0; float z = l.z + 0.02f * l.y * l.y; if (z > 11.2f) sal = 0.55f + 0.05f * (11.2f - z) * 0.4f; else if (z > 5.6f) sal = 0.25f; float d = torso(l) - sal; float hue = -(torso(l) + 1.3f); d = std::max(d, hue); return corta(l, d) * 0.75f; });
  // fondo oscuro para que se vea hueco
  m.group(); m.use(M.OSC); m.custom(V3(-2, 0, 13), 18, [=](V3 q) { V3 l = L(q); float d = torso(l) + 1.6f; d = std::max(d, l.x + 0.8f); return corta(l + V3(0, 0, 1.2f), d) * 0.75f; });
  // costilla central y ribete de cobre
  auto sup = [=](float y, float z, float ex) { V3 o(16, y, z), d(-1, 0, 0); float t = 0; for (int i = 0; i < 60; i++) { V3 l = o + d * t; float h = torso(l); if (h < 0.02f) break; t += h * 0.7f; } return b(V3(16 - t + ex, y, z)); };
  m.group(); m.use(M.COB); for (int i = 0; i < 9; i++) { float z0 = 1 + i * 2.45f, z1 = z0 + 2.45f; m.cap(sup(0, z0, 0.35f), sup(0, z1, 0.35f), 1.05f); } for (int i = -4; i < 4; i++) { auto P = [&](float k) { float y = k * 1.42f, z = 21.9f + 0.115f * y * y; return sup(y, std::min(z, 25.8f), 0.3f); }; m.cap(P((float)i), P(i + 1.f), 0.85f).k(0.2f); }
  // hileras de remaches
  for (int i = -4; i <= 4; i++) { if (!i) continue; float y = i * 2.35f; remache(m, sup(y, 12.4f - 0.02f * y * y, 0.75f), b.dir(V3(1, y * 0.06f, 0)), 0.82f, 0, M.ACE); if (std::abs(i) < 4) remache(m, sup(y, 6.7f - 0.02f * y * y, 0.45f), b.dir(V3(1, y * 0.06f, 0)), 0.78f, 0, M.ACE); } for (int i = 0; i < 5; i++) remache(m, sup(0, 2.4f + i * 4.6f, 1.25f), b.dir(V3(1, 0, 0.1f)), 0.8f, 0, M.LAT);
  // correas con hebilla en los hombros y al costado
  for (int s = -1; s <= 1; s += 2) { m.group(); m.use(M.CUE); V3 a = sup(s * 8.2f, 23.4f, 0.4f); m.bez(a, b(4.5f, s * 9.0f, 28.8f), b(-4, s * 8.6f, 26), 1.25f, 1.2f); m.group(); m.use(M.LAT); m.box(a + V3(0.9f, 0, 0.8f), V3(0.4f, 1.55f, 1.15f), b.r, 0.3f); m.box(a + V3(1.1f, 0, 0.8f), V3(0.8f, 0.8f, 0.45f), b.r).sub().mat_(M.OSC); }
  return 5.5f;
}

// ---------- municion ----------
// cobre de los remaches: claro al frente y oscuro en la orilla, asi cada cabeza se separa de la de al lado
static int remCobre(Model& m) { return m.mat([](const Ctx& c) { Surf s; float f = sat(dot(c.n, CAM)), n = noise(wl(c), 0.8f); s.col = pal(OXIDO, 3.5f + 8.2f * std::pow(f, 1.4f) + 0.8f * n); s.spec = 0.34f; s.gloss = 26; s.metal = 0.25f; return s; }); }
// cajon de tablas con cantoneras. b = centro de la base, W ancho, D fondo, H alto, n tablas por lado
static void cajon(Model& m, const Mats& M, Bone b, float W, float D, float H, int n, int r, float lo, float hi, bool luzAdentro = false) {
  float hp = H / n; for (int i = 0; i < n; i++) for (int l = 0; l < 4; l++) { float q = hash1(i * 4 + l + 7); int T = m.mat(mMadera(l < 2 ? 1 : 0, lo + q * 2, hi + q * 1.5f - 1, i * 1.7f + l, r)); m.group(); m.use(T); float z = hp * (i + 0.5f); M3 R = b.r * rotX((hash1(i * 9 + l) - 0.5f) * 2.2f);
      if (l < 2) m.box(b((l ? -1 : 1) * D * 0.5f, 0, z), V3(0.55f, W * 0.5f, hp * 0.5f - (luzAdentro ? 0.42f : 0.2f)), R, 0.18f); else m.box(b(0, (l == 2 ? 1 : -1) * W * 0.5f, z), V3(D * 0.5f, 0.55f, hp * 0.5f - (luzAdentro ? 0.42f : 0.2f)), b.r, 0.18f); }
  for (int i = 0; i < 4; i++) { float x = (i & 1) ? 1.f : -1.f, y = (i & 2) ? 1.f : -1.f; m.group(); m.use(M.HIE); m.box(b(x * (D * 0.5f + 0.25f), y * (W * 0.5f - 0.9f), H * 0.5f), V3(0.55f, 1.35f, H * 0.5f + 0.2f), b.r, 0.12f); m.box(b(x * (D * 0.5f - 0.9f), y * (W * 0.5f + 0.25f), H * 0.5f), V3(1.35f, 0.55f, H * 0.5f + 0.2f), b.r, 0.12f); for (int k = 0; k < 2; k++) m.sph(b(x * (D * 0.5f + 0.75f), y * (W * 0.5f - 0.9f), H * (0.2f + 0.6f * k)), 0.55f); }
  m.group(); m.use(M.OSC); m.box(b(0, 0, H * 0.3f), V3(D * 0.5f - 0.4f, W * 0.5f - 0.4f, H * 0.3f), b.r);
}
static float balas(Model& m, const Mats& M) {  // puniado de balas
  static const float X[3] = {-3.4f, -4.2f, -3.2f}, Y[3] = {-4.4f, 0.4f, 5.0f}, H[3] = {11, 12, 10.6f}, T[3] = {-0.10f, 0.03f, 0.14f}; for (int i = 0; i < 3; i++) bala(m, V3(X[i], Y[i], 0.1f), V3(0.02f, T[i], 1), H[i], 1.6f, M.LAT, M.PLO);
  bala(m, V3(3.4f, 0.2f, 1.9f), V3(0.35f, -1, 0.05f), 9.4f, 1.6f, M.LAT, M.PLO); bala(m, V3(2.0f, 3.0f, 1.9f), V3(0.75f, 1, 0.0f), 9.0f, 1.6f, M.LAT, M.PLO); return 7.6f;
}
static float balasC(Model& m, const Mats& M) {  // caja de carton rojo con dos filas de balas
  Bone b{rotZ(-24), V3(0, 0, 0.1f)}; const float W = 21, D = 10.5f, H = 9; int CA = m.mat(mTono(SANGRE, 8.5f, 11.5f, 0.35f, 0.1f, 0.12f, 10)), LI = m.mat(mTono(BRONCE, 12, 14.5f, 0.7f)), NE = m.mat(mTono(HIERRO, 3, 5));
  m.group(); m.use(CA); m.box(b(0, 0, H * 0.5f), V3(D * 0.5f, W * 0.5f, H * 0.5f), b.r, 0.35f); m.box(b(0, 0, H), V3(D * 0.5f - 0.7f, W * 0.5f - 0.7f, 2.6f), b.r).sub().mat_(M.OSC);
  // etiqueta con una bala dibujada
  m.box(b(D * 0.5f, 0, H * 0.46f), V3(1, 6.6f, 2.9f), b.r).paint(M.PAP, 0.1f); m.box(b(D * 0.5f, -0.9f, H * 0.46f), V3(1.4f, 3.1f, 1.15f), b.r).paint(NE, 0.1f); m.ell(b(D * 0.5f, 2.4f, H * 0.46f), V3(1.4f, 2.6f, 1.15f), b.r).paint(NE, 0.1f); m.box(b(D * 0.5f, 1.1f, H * 0.46f), V3(1.5f, 0.3f, 2), b.r).paint(M.PAP, 0.1f);
  m.box(b(0, 0, H - 0.7f), V3(9, 14, 0.42f), b.r).paint(LI, 0.1f); m.box(b(0, 0, 0.9f), V3(9, 14, 0.42f), b.r).paint(LI, 0.1f);
  // tapa abierta hacia atras
  Bone t{b.r * rotY(-22), b(-D * 0.5f, 0, H - 0.2f)}; m.group(); m.use(CA); m.box(t(-0.2f, 0, 3.6f), V3(0.4f, W * 0.5f, 3.8f), t.r, 0.2f); m.box(t(0.4f, 0, 3.7f), V3(0.3f, W * 0.5f - 1.1f, 2.8f), t.r).paint(M.PAP, 0.1f);
  for (int j = 0; j < 2; j++) for (int i = 0; i < 6; i++) { V3 p = b(-2.6f + j * 4.4f, (i - 2.5f) * 3.25f, H - 5.6f + (hash1(i + j * 6) - 0.5f) * 0.9f); bala(m, p, b.dir(V3(0, 0, 1)), 10, 1.36f, M.LAT, M.PLO); }
  return 9;
}
static float metralla(Model& m, const Mats& M) {  // bolsita de arpillera con clavos y tuercas
  V3 o(-1.5f, -1, 0); auto pli = [](V3 l) { float a = std::atan2(l.y, l.x); return std::sin(a * 9 + l.z * 0.35f) * sstep(-2, 4.5f, l.z) + 0.5f * std::sin(a * 4 + 1 + l.z * 0.5f); }; int AR = m.mat([](const Ctx& c) { Surf s; V3 q = wl(c); float tr = std::sin(q.y * 4.2f + q.x * 2) * 0.5f + std::sin(q.z * 4.2f) * 0.5f, n = fbm(q, 0.25f, 4) * 0.5f + 0.5f; s.col = pal(BAGAZO, 10.5f + 1.3f * tr + (n - 0.5f) * 7); s.bump = 0.12f * tr; s.spec = 0.02f; s.gloss = 4; return s; });
  m.group(); m.use(AR); m.ell(o + V3(0, 0, 5), V3(6.4f, 7.2f, 5.6f)).disp(0.55f, pli); m.box(o + V3(0, 0, -5), V3(12, 12, 5.05f)).sub(0.8f).mat_(0); m.cone(o + V3(0, 0, 8), o + V3(0, 0.4f, 12), 4.6f, 4.0f).k(2.2f).disp(0.6f, [](V3 l) { return std::sin(std::atan2(l.y, l.x) * 9); }); m.ell(o + V3(0, 0.4f, 14.6f), V3(4.9f, 5.2f, 3.4f)).sub(0.8f).mat_(M.OSC); m.tor(o + V3(0, 0.4f, 12.4f), V3(0.05f, 0.08f, 1), 4.9f, 0.95f).k(0.9f).bumpy(0.4f, 0.4f);
  m.group(); m.use(M.SOG); m.tor(o + V3(0, 0.2f, 9.7f), V3(0.06f, -0.06f, 1), 4.9f, 0.6f); m.bez(o + V3(4.6f, 1.6f, 9.6f), o + V3(6.6f, 2.4f, 8), o + V3(6.3f, 3.2f, 5), 0.5f, 0.42f); m.bez(o + V3(4.6f, 1.6f, 9.6f), o + V3(6.6f, 0.6f, 8.6f), o + V3(6.8f, 0, 6), 0.5f, 0.42f);
  for (int i = 0; i < 9; i++) { float a = -1.25f + i * 0.31f; V3 c = o + V3(-0.5f + 1.5f * std::sin(i * 2.3f), a * 2.6f, 11); V3 d = norm(V3(0.25f * std::sin(i * 1.7f), a * 0.85f, 1.05f)); float L = 7.5f + 2.2f * hash1(i + 3); if (i & 1) clavo(m, c + d * L, -d, L, 0.55f, M.ACE); else clavo(m, c, d, L, 0.6f, M.ACE); }
  tuerca(m, o + V3(6.8f, 6.0f, 1.0f), V3(0.35f, 0.2f, 1), 2.3f, 0.95f, M.HIE); tuerca(m, o + V3(5.4f, 8.6f, 2.0f), V3(1, 0.35f, 0.35f), 2.0f, 0.8f, M.ACE); clavo(m, o + V3(8.4f, -5.6f, 1.2f), V3(0.2f, 1, -0.06f), 7, 0.55f, M.ACE); clavo(m, o + V3(7.6f, -3.0f, 1.2f), V3(0.35f, -0.9f, -0.06f), 6, 0.55f, M.ACE); return 7.5f;
}
static float metrallaC(Model& m, const Mats& M) {  // cajon repleto de clavos
  Bone b{rotZ(-22), V3()}; const float W = 25, D = 13, H = 10.5f; cajon(m, M, b, W, D, H, 3, BAGAZO, 5, 11.5f); int NE = m.mat(mTono(CUERO, 1, 3)); lienzo(m, b(D * 0.5f, 0, H * 0.5f), 9); for (int k = -1; k <= 1; k += 2) { m.box(b(D * 0.5f, 0, H * 0.5f), V3(1.2f, 4.8f, 0.42f), b.r * rotX(k * 26)).paint(NE, 0.12f); m.box(b(D * 0.5f, 4.6f, H * 0.5f + k * 2.2f), V3(1.2f, 0.42f, 1.3f), b.r * rotX(k * 26)).paint(NE, 0.12f); }
  m.group(); m.use(M.OSC); m.ell(b(0, 0, H - 0.6f), V3(D * 0.42f, W * 0.44f, 3.2f), b.r).bumpy(0.8f, 0.4f);
  for (int i = 0; i < 40; i++) { float u = hash1(i + 1) * 2 - 1, v = hash1(i + 51) * 2 - 1; float z = H + 2.4f * (1 - u * u) * (1 - v * v) + 0.6f; V3 d = norm(V3((hash1(i + 9) - 0.5f) * 1.6f, (hash1(i + 19) - 0.5f) * 2.4f, (hash1(i + 29) - 0.35f) * 1.5f)); float L = 6 + 2.5f * hash1(i + 70); clavo(m, b(v * D * 0.32f, u * W * 0.38f, z) - b.dir(d) * (L * 0.5f), b.dir(d), L, 0.55f, i % 4 == 0 ? M.HIE : M.ACE); }
  return 10.5f;
}
static float remaches(Model& m, const Mats& M) {  // lata de remaches de cobre
  int LA = m.mat(mBrunido(HIERRO, 13, OXIDO, 7, 0.24f, 0.4f, 50)), AZ = m.mat(mTono(NOCHE, 8, 11, 0.5f, 0.1f, 0.15f, 12)), RE = remCobre(m); V3 o(-0.5f, -1, 0);
  m.group(); m.use(LA); m.cyl(o + V3(0, 0, 0.1f), o + V3(0, 0, 11), 5.6f, 5.6f, 0.2f); m.cyl(o + V3(0, 0, 8), o + V3(0, 0, 12), 5.0f).sub().mat_(M.OSC); m.tor(o + V3(0, 0, 0.6f), V3(0, 0, 1), 5.6f, 0.45f); m.tor(o + V3(0, 0, 11), V3(0, 0, 1), 5.4f, 0.5f); m.cyl(o + V3(0, 0, 1.9f), o + V3(0, 0, 9.5f), 5.9f).paint(AZ, 0.1f);
  // etiqueta: remache claro sobre azul
  m.ell(o + V3(5.6f, -0.5f, 6.9f), V3(3, 2.3f, 1.5f)).paint(M.PAP, 0.1f); m.box(o + V3(5.6f, -0.5f, 4.6f), V3(3, 0.95f, 2)).paint(M.PAP, 0.1f);
  static const float PX[9] = {2.9f, 3.3f, 2.8f, 0.6f, 0.9f, 0.4f, -1.6f, -1.4f, -3.0f}, PY[9] = {-3.3f, 0, 3.2f, -2.1f, 1.5f, 4.2f, -0.4f, 2.6f, -3.6f}, PZ[9] = {12.3f, 12.5f, 12.2f, 13.9f, 14.1f, 12.9f, 15.4f, 14.6f, 14.6f}; for (int i = 0; i < 9; i++) { bool cab = i != 8; remache(m, o + V3(PX[i], PY[i], PZ[i]), V3(0.45f, PY[i] * 0.16f + 0.3f * (hash1(i + 4) - 0.5f), cab ? 1.f : -0.8f), 2.0f, cab ? 2.f : 5.4f, RE); }
  remache(m, o + V3(6.6f, 8.6f, 1.9f), V3(0.3f, 1, 0.12f), 1.9f, 5.0f, RE); return 7.4f;
}
static float remachesC(Model& m, const Mats& M) {  // balde enlozado lleno de remaches
  int AZ = m.mat([](const Ctx& c) { Surf s; float n = fbm(wl(c), 0.32f, 4) * 0.5f + 0.5f, r = sstep(0.66f, 0.7f, n); s.col = mix(pal(NOCHE, 9 + 2.5f * n), pal(OXIDO, 5 + 5 * n), r); s.spec = mixf(1.0f, 0.1f, r); s.gloss = mixf(50, 6, r); s.bump = -0.2f * r; return s; }), RE = remCobre(m); int BL = m.mat(mTono(HUESO, 13, 15, 0.6f, 0.05f, 0.7f, 40));
  m.group(); m.use(AZ); m.cyl(V3(0, 0, 0.2f), V3(0, 0, 15), 7.4f, 10.4f, 0.3f); m.cyl(V3(0, 0, 11), V3(0, 0, 16), 9.0f, 9.8f).sub().mat_(M.OSC); m.group(); m.use(BL); m.tor(V3(0, 0, 15), V3(0, 0, 1), 10.3f, 0.75f); m.group(); m.use(AZ); m.tor(V3(0, 0, 0.8f), V3(0, 0, 1), 7.3f, 0.65f); m.tor(V3(0, 0, 5.2f), V3(0, 0, 1), 8.45f, 0.4f);
  m.group(); m.use(M.HIE); for (int s = -1; s <= 1; s += 2) { m.box(V3(0.5f, s * 10.2f, 13.2f), V3(1.6f, 0.6f, 1.9f), M3(), 0.3f); } m.bez(V3(0.5f, -10.9f, 13.4f), V3(9.6f, -11.5f, 9), V3(10.6f, 0.5f, 7.6f), 0.5f, 0.5f); m.bez(V3(0.5f, 10.9f, 13.4f), V3(9.6f, 11.5f, 9), V3(10.6f, -0.5f, 7.6f), 0.5f, 0.5f); m.group(); m.use(m.mat(mMadera(2, 7, 12, 2))); m.cap(V3(10.9f, -2.6f, 7.4f), V3(10.9f, 2.6f, 7.4f), 0.95f);
  m.group(); m.use(M.OSC); m.ell(V3(0, 0, 14.5f), V3(8.8f, 8.8f, 3.2f)); for (int i = 0; i < 30; i++) { float a = i * 2.4f + 0.4f, r = 1.5f * std::sqrt((float)i); bool cab = i % 3 != 1; V3 p(std::cos(a) * r, std::sin(a) * r, 18.6f - 0.05f * r * r + 1.0f * hash1(i)); V3 d(0.35f + (hash1(i + 3) - 0.5f) * 0.8f, std::sin(a) * 0.5f + (hash1(i + 5) - 0.5f) * 2.2f, cab ? 0.9f : -0.8f); remache(m, cab ? p : p - V3(0, 0, 0.3f), d, 2.1f, 5.2f, RE); }
  remache(m, V3(10.4f, 11.6f, 2.1f), V3(0.3f, 1, 0.1f), 2.1f, 5.4f, RE); remache(m, V3(11.6f, -9.6f, 2.1f), V3(0.35f, -1, 0.12f), 2.1f, 5.4f, RE); return 11.6f;
}
static float melaza(Model& m, const Mats& M) { tarro(m, CAM, {M3(), V3()}, 5.6f, 13, M.HIE, M.ARP, 1, true, 0.6f); return 5.6f; }
static float melazaC(Model& m, const Mats& M) {  // cajon con cuatro tarros encendidos
  Bone b{rotZ(-18), V3()}; const float W = 28, D = 10.5f, H = 5.6f; cajon(m, M, b, W, D, H, 2, CUERO, 7, 12.5f, true); for (int i = 0; i < 4; i++) tarro(m, CAM, {M3(), b((i & 1) ? -1.0f : 0.9f, (i - 1.5f) * 6.5f, 0.8f)}, 3.2f, 14, M.HIE, M.ARP, i + 3.f, false);
  for (int s = -1; s <= 1; s += 2) { m.group(); m.use(M.SOG); m.bez(b(1.5f, s * (W * 0.5f + 0.6f), 4.6f), b(3.4f, s * (W * 0.5f + 3.6f), 0), b(-1.5f, s * (W * 0.5f + 0.6f), 4.6f), 0.7f, 0.7f); } return 9;
}
static float centella(Model& m, const Mats& M) { ampolla(m, CAM, {rotX(0), V3(0, 0, 0)}, 5.6f, 18, M.BRO, 0.4f); return 4.5f; }
static float centellaC(Model& m, const Mats& M) {  // estuche con tres ampollas entre paja
  Bone b{rotZ(-18), V3()}; const float W = 27, D = 10, H = 8; cajon(m, M, b, W, D, H, 2, CENIZA, 5.5f, 9.5f); for (int i = 0; i < 3; i++) ampolla(m, CAM, {b.r * rotX((i - 1) * -5.f), b(0, (i - 1) * 8.2f, 2.2f)}, 3.7f, 15.5f, M.BRO, i * 2.1f + 0.4f);
  for (int i = 0; i < 26; i++) { V3 p = b((hash1(i) - 0.4f) * D * 0.8f, (hash1(i + 30) - 0.5f) * W * 0.9f, H - 0.6f); m.group(); m.use(M.ARP); V3 d((hash1(i + 60) - 0.3f) * 3, (hash1(i + 90) - 0.5f) * 7, 1.6f * hash1(i + 11)); m.bez(p, p + d * 0.5f + V3(0, 0, 1.4f), p + d, 0.42f, 0.3f); } return 8.5f;
}

// ---------- zurron ----------
static float zurron(Model& m, const Mats& M) {  // bolso de cuero del cosechero: agranda lo que se puede llevar
  Bone b{rotZ(-20), V3()}; int CU = m.mat(mLeather(pal(CUERO, 8.5f), pal(CUERO, 5.5f))), CT = m.mat(mLeather(pal(CUERO, 13), pal(CUERO, 10)));
  m.group(); m.use(CU); m.box(b(0, 0, 8), V3(4.6f, 10.4f, 7.9f), b.r, 2.6f).bumpy(0.5f, 0.2f); m.box(b(4.2f, -5.6f, 5.4f), V3(2.0f, 3.9f, 4.2f), b.r, 1.3f).k(0.6f); m.box(b(4.2f, 5.6f, 5.4f), V3(2.0f, 3.9f, 4.2f), b.r, 1.3f).k(0.6f);
  // lo que asoma: canias y mazorca de balas
  int CA = m.mat([](const Ctx& c) { Surf s; float nd = std::fabs(std::fmod(c.l.z + 0.4f, 4.0f) - 2.0f); s.col = pal(CANAVERAL, 12.5f - 5 * sstep(0.45f, 0.15f, nd)); s.spec = 0.4f; s.gloss = 25; return s; }); int PU = m.mat(mTono(BAGAZO, 13, 15, 1.2f)); for (int i = 0; i < 3; i++) { V3 a = b(-1.5f, 3.4f + i * 2.4f, 12), e = b(-2.2f, 4.6f + i * 3.4f, 21.5f - i * 1.7f); m.group(); m.use(CA); m.cyl(a, e, 1.15f, 1.15f, 0.1f); m.group(); m.use(PU); m.cyl(e - norm(e - a) * 0.2f, e + norm(e - a) * 0.35f, 0.95f); }
  for (int i = 0; i < 2; i++) bala(m, b(-0.6f, -7.4f + i * 3.4f, 11.5f), b.dir(V3(0, -0.12f + 0.1f * i, 1)), 9.5f, 1.35f, M.LAT, M.PLO);
  // solapa con costura y hebilla
  std::vector<V3> P = {{0, -10.6f, 16.6f}, {0, 10.6f, 16.6f}, {0, 10.9f, 10}, {0, 7.5f, 6.4f}, {0, 0, 4.4f}, {0, -7.5f, 6.4f}, {0, -10.9f, 10}}; auto prof = [](float y, float z) { return 6.4f - 0.02f * y * y - 0.11f * std::max(0.f, z - 11) * std::max(0.f, z - 11) + 0.3f * std::sin(y * 0.6f); };
  int SO = m.mat([=](const Ctx& c) { Surf s; V3 l = b.r.inv(wl(c)); float d = -poli(P, l.y, l.z), n = fbm(l, 0.35f, 4) * 0.5f + 0.5f, v = std::min(1.f, voronoi(l, 0.7f) * 4); s.col = pal(CUERO, 8.6f + 3.2f * n) * (0.78f + 0.22f * v) * V3(1.05f, 0.95f, 0.62f); if (std::fabs(d - 1.25f) < 0.33f && l.z < 15) { float a = std::atan2(l.z - 14, l.y); s.col = std::sin(a * 42) > -0.3f ? pal(HUESO, 14) : pal(CUERO, 4); } else if (d < 0.7f) s.col = pal(CUERO, 12.5f); s.bump = 0.25f * n + 0.08f * v; s.spec = 0.2f; s.gloss = 16; return s; });
  m.group(); m.use(SO); m.custom(b(2, 0, 11), 15, [=](V3 q) { V3 l = b.r.inv(q); return std::max(poli(P, l.y, l.z), std::fabs(l.x - prof(l.y, l.z)) - 0.65f) * 0.62f; }); m.cap(b(0.5f, -9.6f, 15.6f), b(0.5f, 9.6f, 15.6f), 1.25f).k(1);
  m.group(); m.use(CT); m.box(b(6.9f, 0, 6.4f), V3(0.5f, 1.5f, 4.4f), b.r, 0.4f); m.group(); m.use(M.LAT); m.box(b(7.5f, 0, 6.6f), V3(0.5f, 2.5f, 2.1f), b.r, 0.5f); m.box(b(7.9f, 0, 6.6f), V3(1, 1.35f, 1.0f), b.r).sub().mat_(M.OSC); m.cap(b(7.9f, 0, 5.4f), b(7.9f, 0, 7.8f), 0.4f);
  // correa que sube y cae al costado
  m.group(); m.use(CT); m.bez(b(-1, -10.2f, 12), b(-3, -12.5f, 28), b(-3, 1.5f, 25.2f), 0.85f, 0.85f); m.bez(b(-3, 1.5f, 25.2f), b(-2, 17.5f, 22.5f), b(1.5f, 12.4f, 1.2f), 0.85f, 0.85f); m.group(); m.use(M.LAT); m.tor(b(-1, -10.4f, 12.4f), b.dir(V3(1, 0.4f, 0)), 1.3f, 0.45f); m.tor(b(0.2f, 11.4f, 11.6f), b.dir(V3(1, -0.4f, 0)), 1.3f, 0.45f); return 7.5f;
}

// ---------- armas en el piso ----------
// marco del arma: u hacia la boca (izquierda de la imagen), v arriba, w hacia la camara. La boca queda girada hacia la camara para que se vea el hueco.
struct Arma { Bone b; V3 operator()(float u, float v, float w = 0) const { return b(w, -u, v); } V3 dir(float u, float v, float w = 0) const { return b.dir(V3(w, -u, v)); } V3 loc(V3 q) const { V3 l = b.r.inv(q - b.o); return V3(-l.y, l.z, l.x); } };
static Arma arma(float yaw, float tilt, float du = 0) { Arma a; a.b.r = rotZ(yaw) * rotX(tilt); a.b.o = a.b.r * V3(0, du, 0); return a; }
// tabla con perfil: contorno en (u, v), semiancho en w y canto redondeado
static void perfil(Model& m, Arma A, std::vector<V3> P, V3 c, float R, float an, float rd) { m.custom(A(c.y, c.z), R, [=](V3 q) { V3 l = A.loc(q); return smaxf(poli(P, l.x, l.y), std::fabs(l.z) - an, rd) * 0.8f; }); }
static float wRevolver(Model& m, const Mats& M) {
  Arma A = arma(13, -3, 6); int AC = m.mat(mBrunido(HIERRO, 8.5f, NOCHE, 8, 0.35f, 0.3f, 50)), CL = m.mat(mBrunido(HIERRO, 11.5f, HIERRO, 7, 0.2f, 0.5f, 60));
  // canio largo ochavado con guion y baqueta
  m.group(); m.use(AC); m.cyl(A(3, 15.2f), A(27, 15.2f), 1.95f, 1.75f, 0.2f); m.cyl(A(24, 15.2f), A(27.6f, 15.2f), 2.25f, 2.25f, 0.3f); m.cyl(A(25.5f, 15.2f), A(29, 15.2f), 1.1f).sub().mat_(M.OSC); m.box(A(25.4f, 17.6f), V3(0.45f, 1.3f, 1.0f), A.b.r, 0.2f); m.box(A(12, 17), V3(0.6f, 10, 0.45f), A.b.r, 0.1f); m.group(); m.use(CL); m.cap(A(4, 12.6f, 0.4f), A(18, 12.6f, 0.4f), 0.8f); m.sph(A(18.6f, 12.6f, 0.4f), 1.15f);
  m.group(); m.use(M.COB); for (int i = 0; i < 3; i++) m.tor(A(18.6f + i * 1.15f, 14.9f), A.dir(1, 0), 2.1f, 0.55f);
  // armazon y tambor acanalado
  m.group(); m.use(AC); m.box(A(-1, 18.2f), V3(1.3f, 6.2f, 0.95f), A.b.r, 0.5f); m.box(A(-1, 9.3f), V3(1.3f, 6.2f, 0.95f), A.b.r, 0.5f); m.box(A(-7, 14), V3(1.7f, 2.2f, 5), A.b.r, 0.8f).k(0.8f); m.box(A(4.4f, 13.8f), V3(1.5f, 1.2f, 5), A.b.r, 0.5f).k(0.5f);
  m.group(); m.use(CL); m.cyl(A(-4.6f, 13.8f), A(3.2f, 13.8f), 4.3f, 4.3f, 0.5f); for (int i = 0; i < 6; i++) { float a = i * PI / 3 + 0.35f; V3 e(0, 0, 0); (void)e; m.cyl(A(-2.0f, 13.8f + 4.7f * std::sin(a), 4.7f * std::cos(a)), A(4.5f, 13.8f + 4.7f * std::sin(a), 4.7f * std::cos(a)), 1.05f, 1.05f).sub(0.2f).mat_(M.OSC); } m.tor(A(-4.0f, 13.8f), A.dir(1, 0), 4.2f, 0.32f);
  // martillo, gatillo y guardamonte
  m.group(); m.use(CL); m.bez(A(-7.6f, 16), A(-9.6f, 19.6f), A(-12, 20.4f), 1.1f, 0.7f); m.bez(A(-3.4f, 8.6f), A(-2.4f, 6.4f), A(-4.2f, 5.0f), 0.6f, 0.45f); m.group(); m.use(M.LAT); m.bez(A(1.2f, 8.4f), A(0.6f, 1.8f), A(-6.0f, 4.0f), 0.6f, 0.6f); m.bez(A(-6.0f, 4.0f), A(-7.6f, 5), A(-8.0f, 8), 0.6f, 0.6f);
  // cachas de hueso talladas
  int HU = m.mat([=](const Ctx& c) { Surf s; V3 l = A.loc(wl(c)); float n = fbm(c.l, 0.4f, 4) * 0.5f + 0.5f; float r = std::sin((l.x + l.y) * 2.5f), q = std::sin((l.x - l.y * 0.7f) * 2.5f); bool z = l.y > 3.4f && l.y < 8.6f; s.col = pal(HUESO, 13.6f + 1.8f * n - (z && (r > 0.72f || q > 0.72f) ? 4.0f : 0.f)); s.bump = 0.15f * n; s.emit = 0.12f; s.spec = 0.45f; s.gloss = 25; return s; });
  std::vector<V3> G = {{0, -5.4f, 11.6f}, {0, -9.4f, 14.2f}, {0, -12.4f, 11.4f}, {0, -14.6f, 7}, {0, -17.2f, 2.6f}, {0, -16.6f, 0.4f}, {0, -12.2f, 0.2f}, {0, -10.4f, 2.4f}, {0, -8.4f, 6.8f}, {0, -6.4f, 8.6f}}; m.group(); m.use(HU); perfil(m, A, G, V3(0, -11, 7), 10, 2.0f, 1.4f); m.group(); m.use(M.LAT); m.sph(A(-10.2f, 9.6f, 1.9f), 0.85f); m.group(); m.use(AC); m.bez(A(-9.6f, 14.4f), A(-13.6f, 11.6f), A(-15.4f, 6), 0.95f, 0.9f); m.bez(A(-15.4f, 6), A(-16.8f, 3), A(-17.4f, 1.4f), 0.9f, 0.9f);
  // argolla y fiador colorado
  m.group(); m.use(M.LAT); m.tor(A(-14.6f, -0.2f), A.dir(0, 0, 1), 1.0f, 0.4f); m.group(); m.use(m.mat(mSoga(SANGRE, 8, 13, 3))); m.bez(A(-14.8f, 0.4f, 0.4f), A(-19, 0.4f, 1), A(-19.4f, 5.2f, 1), 0.6f, 0.6f); m.bez(A(-19.4f, 5.2f, 1), A(-19.8f, 10, 1), A(-22.6f, 0.8f, 1.6f), 0.6f, 0.6f); m.cone(A(-22.4f, 1.6f, 1.6f), A(-24, 0.6f, 1.6f), 0.7f, 1.0f); return 5;
}
static float wTrabuco(Model& m, const Mats& M) {
  Arma A = arma(17, -2, 1); int NOG = m.mat([=](const Ctx& c) { Surf s; V3 l = A.loc(wl(c)); float g = ridge(V3(l.y * 0.9f + noise(l * 0.2f), l.z * 0.9f, l.x * 0.1f), 1, 3) * 0.5f + 0.5f, n = fbm(l, 0.2f, 3) * 0.5f + 0.5f; s.col = mix(pal(CUERO, 7 + 5 * g), pal(LADRILLO, 6 + 5 * g), 0.45f) * (0.8f + 0.4f * n); s.bump = 0.15f * g; s.spec = 0.5f; s.gloss = 24; return s; });
  std::vector<V3> C = {{0, 15, 12.6f}, {0, 15.6f, 10.4f}, {0, 13, 9.2f}, {0, -4, 8.4f}, {0, -9, 6.6f}, {0, -14, 4.2f}, {0, -20, 0.9f}, {0, -26.4f, 0.2f}, {0, -27.4f, 1.6f}, {0, -27, 9.4f}, {0, -25.6f, 11}, {0, -19, 11.2f}, {0, -13.6f, 12.6f}, {0, -9.6f, 14.6f}, {0, -7, 14.8f}, {0, -5, 13.4f}};
  m.group(); m.use(NOG); perfil(m, A, C, V3(0, -6, 7.5f), 24, 2.5f, 1.8f);
  // canio de hierro y boca acampanada de bronce (hueca)
  int BR = m.mat(mBrunido(BRONCE, 9.6f, OXIDO, 7, 0.24f, 0.4f, 45)), CA = m.mat(mBrunido(HIERRO, 9, OXIDO, 6, 0.3f, 0.3f, 45)); m.group(); m.use(CA); m.cyl(A(-8, 14.4f), A(14, 14.4f), 2.6f, 2.5f, 0.3f); m.group(); m.use(BR); m.tor(A(-5.6f, 14.4f), A.dir(1, 0), 2.7f, 0.7f); m.tor(A(4.6f, 14), A.dir(1, 0), 2.9f, 0.7f);
  auto rad_ = [](float u) { float t = sat((u - 12) / 14.f); return 2.9f + 5.2f * t * t + 0.8f * t; }; int BO = m.mat([=](const Ctx& c) { V3 l = A.loc(wl(c)); float r = len(V3(l.y - 14.4f, l.z, 0)); if (l.x > 14 && r < rad_(l.x) - 0.25f && l.x < 25.6f) { Surf s; s.col = pal(MELAZA, 1.0f + 0.35f * std::max(0.f, l.x - 14)); s.spec = 0.1f; return s; } Surf s; float n = fbm(l, 0.45f, 4) * 0.5f + 0.5f, g = std::sin(l.x * 3.2f) * (l.x < 19 ? 1.f : 0.f); s.col = mix(pal(BRONCE, 9.4f + 2.2f * n + 0.7f * g), pal(OXIDO, 7), 0.5f * sstep(0.62f, 0.75f, n)); s.metal = 0.9f; s.spec = 0.9f; s.gloss = 40; s.bump = 0.12f * g; return s; });
  m.group(); m.use(BO); m.custom(A(19, 14.4f), 13, [=](V3 q) { V3 l = A.loc(q); float r = std::sqrt((l.y - 14.4f) * (l.y - 14.4f) + l.z * l.z), R = rad_(l.x); float d = std::max(std::fabs(r - R) - 0.55f, std::max(12 - l.x, l.x - 26)); if (l.x < 15) d = std::max(r - R - 0.4f, std::max(12 - l.x, l.x - 26)); return d * 0.6f; }); m.tor(A(26, 14.4f), A.dir(1, 0), rad_(26), 0.95f).k(0.3f); m.tor(A(12.6f, 14.4f), A.dir(1, 0), 3.0f, 0.75f);
  // baqueta, llave, martillo, gatillo
  m.group(); m.use(m.mat(mMadera(2, 8, 13, 4))); m.cap(A(-2, 9.0f, 0.6f), A(17.4f, 9.6f, 0.6f), 0.7f); m.group(); m.use(BR); m.sph(A(17.8f, 9.6f, 0.6f), 1.05f); m.box(A(-8.4f, 11.6f, 2.5f), V3(0.5f, 4.4f, 1.7f), A.b.r, 0.4f); m.group(); m.use(M.ACE); m.bez(A(-9.4f, 12.4f, 2.9f), A(-13, 16.6f, 2.9f), A(-9.4f, 18.6f, 2.6f), 0.95f, 0.75f); m.box(A(-8.4f, 18.6f, 2.5f), V3(0.8f, 1.1f, 0.8f), A.b.r, 0.2f); m.sph(A(-6.2f, 12, 3.1f), 0.8f); m.sph(A(-10.8f, 11.4f, 3.1f), 0.7f); m.bez(A(-8, 7.4f), A(-7.2f, 4.8f), A(-9.4f, 4.2f), 0.55f, 0.45f); m.group(); m.use(BR); m.bez(A(-3.6f, 8.2f), A(-4.4f, 1.6f), A(-10.6f, 3), 0.6f, 0.6f); m.bez(A(-10.6f, 3), A(-13, 3.8f), A(-13.4f, 5), 0.6f, 0.6f);
  // cantonera, tachas y cuero en la garganta
  m.group(); m.use(BR); perfil(m, A, {{0, -25.8f, 0}, {0, -28, 0.8f}, {0, -27.9f, 10}, {0, -25.6f, 11.6f}, {0, -24.8f, 10.6f}, {0, -26, 9}, {0, -26, 2}}, V3(0, -26.6f, 5.6f), 7, 2.7f, 0.8f); for (int i = 0; i < 6; i++) { float a = i * PI / 3; m.sph(A(-20.4f + 2.3f * std::cos(a), 6.2f + 2.3f * std::sin(a), 2.4f), 0.55f); } m.sph(A(-20.4f, 6.2f, 2.4f), 0.95f); m.group(); m.use(M.CUEC); for (int i = 0; i < 5; i++) m.tor(A(-12.4f - i * 0.95f, 8.9f - i * 0.45f), A.dir(1, 0.38f), 3.25f - 0.05f * i, 0.55f); return 6;
}
static float wRemachadora(Model& m, const Mats& M) {
  Arma A = arma(16, 0, -1); int BR = m.mat(mBrunido(BRONCE, 9.4f, OXIDO, 6, 0.26f, 0.35f, 45)), HI = m.mat(mBrunido(HIERRO, 9.5f, OXIDO, 7, 0.32f, 0.35f, 40));
  // caldera de bronce con zunchos y remaches
  m.group(); m.use(BR); m.cyl(A(-13, 13.4f), A(7, 13.4f), 5.9f, 5.9f, 1.2f); m.group(); m.use(HI); for (int i = 0; i < 3; i++) m.cyl(A(-11.6f + i * 8, 13.4f), A(-9.8f + i * 8, 13.4f), 6.35f, 6.35f, 0.25f); m.group(); m.use(M.ACE); for (int i = 0; i < 3; i++) for (int k = -2; k <= 2; k++) { float a = k * 0.55f; m.sph(A(-10.7f + i * 8, 13.4f + 6.3f * std::sin(a), 6.3f * std::cos(a)), 0.62f); }
  // tapa de atras y agarradera
  m.group(); m.use(HI); m.cyl(A(-16, 13.4f), A(-12.6f, 13.4f), 3.6f, 5.2f, 0.5f); m.bez(A(-15.4f, 16.6f), A(-24.6f, 16.2f), A(-23, 9), 1.0f, 1.0f); m.bez(A(-23, 9), A(-21.6f, 5.4f), A(-14.6f, 9.4f), 1.0f, 1.0f); m.group(); m.use(m.mat(mMadera(2, 7, 12, 1, CUERO))); m.cap(A(-22.9f, 13.4f), A(-22.6f, 9.4f), 1.55f);
  // canio, piston y remache listo en la boca
  m.group(); m.use(HI); m.cyl(A(6.4f, 13.4f), A(10, 13.4f), 4.9f, 3.4f, 0.4f); m.cyl(A(9.4f, 13.4f), A(20.4f, 13.4f), 2.9f, 2.9f, 0.3f); m.group(); m.use(BR); m.cyl(A(12, 13.4f), A(14, 13.4f), 3.6f, 3.6f, 0.4f); m.cyl(A(17.6f, 13.4f), A(20.8f, 13.4f), 3.7f, 3.7f, 0.5f); m.group(); m.use(M.ACE); m.cyl(A(20.4f, 13.4f), A(25, 13.4f), 1.9f, 1.7f, 0.2f); int CAL = m.mat([=](const Ctx& c) { V3 l = A.loc(wl(c)); return luz(BRASA, 7 + 6 * sat(dot(c.n, CAM)) + (l.x - 25)); }); m.group(); m.use(CAL); m.cyl(A(24.6f, 13.4f), A(26.2f, 13.4f), 1.25f); m.ell(A(26.4f, 13.4f), V3(1.7f, 1.2f, 1.7f), A.b.r); m.light(A(27, 14, 3), V3(1, 0.4f, 0.1f), 9, 1.2f);
  // manometro mirando al frente
  { V3 c = A(-1.6f, 23.4f, 1.0f); m.group(); m.use(BR); m.cyl(A(-1.6f, 18.4f), A(-1.6f, 21), 1.1f, 1.1f); m.cyl(c - CAM * 1.2f, c + CAM * 1.0f, 4.1f, 4.1f, 0.4f); m.cyl(c + CAM * 0.6f, c + CAM * 3, 3.25f).sub().mat_(m.mat(mTono(HUESO, 14, 15, 0.5f))); int NE = m.mat(mPlain(pal(HIERRO, 2), 0)), RO = m.mat(mPlain(pal(SANGRE, 12), 0)); V3 R(0, 1, 0), U = cross(CAM, R); U = U * (U.z < 0 ? -1.f : 1.f); for (int i = 0; i < 7; i++) { float a = rad(210 - i * 40.f); V3 d = R * std::cos(a) + U * std::sin(a); m.sph(c + CAM * 0.6f + d * 2.5f, 0.42f).paint(i > 4 ? RO : NE, 0.1f); } V3 g = norm(R * 0.62f + U * 0.78f); m.group(); m.use(RO); m.cap(c + CAM * 0.8f - g * 0.6f, c + CAM * 0.8f + g * 2.2f, 0.38f); m.sph(c + CAM * 0.8f, 0.6f); }
  // tolva de remaches y canio de cobre
  m.group(); m.use(HI); m.cyl(A(9.6f, 16), A(9.6f, 21.4f), 2.0f, 3.9f, 0.3f); m.cyl(A(9.6f, 19.4f), A(9.6f, 23), 2.9f, 3.6f).sub().mat_(M.OSC); int RE = remCobre(m); for (int i = 0; i < 6; i++) { float a = i * 2.4f, r = 0.95f * std::sqrt((float)i); remache(m, A(9.6f + std::cos(a) * r, 22.2f + 0.7f * hash1(i), std::sin(a) * r), A.dir(std::cos(a) * 0.5f, 1, 0.3f + std::sin(a) * 0.4f), 1.45f, 1.5f, RE); }
  m.group(); m.use(M.COB); m.bez(A(-14, 15.8f, 1), A(-16.6f, 24.6f, 1.6f), A(-8.4f, 22.6f, 1.6f), 0.95f, 0.95f); m.bez(A(-8.4f, 22.6f, 1.6f), A(-5.8f, 21.8f, 1.6f), A(-5.4f, 18.4f, 1), 0.95f, 0.95f); m.bez(A(4.6f, 8.6f, 2.4f), A(12, 4.6f, 3), A(16, 11, 1.6f), 0.95f, 0.95f);
  // empuniadura y gatillo
  m.group(); m.use(m.mat(mMadera(2, 10, 14.5f, 5, CUERO))); perfil(m, A, {{0, -1.6f, 8.4f}, {0, -7.8f, 8.4f}, {0, -10.4f, 1.0f}, {0, -9.8f, 0}, {0, -4.6f, 0}, {0, -3.8f, 1}}, V3(0, -6, 4), 7, 1.7f, 1.1f); m.group(); m.use(HI); m.bez(A(-0.4f, 7.8f), A(0.8f, 5), A(-1.6f, 3.6f), 0.65f, 0.5f); m.bez(A(3.6f, 8.2f), A(4, 0.8f), A(-3.8f, 2), 0.55f, 0.55f); return 6.5f;
}
static float wLanzamelaza(Model& m, const Mats& M) {
  Arma A = arma(18, 0, 2); int CO = m.mat([=](const Ctx& c) { Surf s; V3 l = A.loc(wl(c)); float n = fbm(l, 0.3f, 4) * 0.5f + 0.5f, g = noise(V3(l.x * 0.9f, l.y * 0.9f, l.z * 0.9f)); float ve = sstep(0.62f, 0.72f, n), r = std::sqrt((l.y - 12.6f) * (l.y - 12.6f) + l.z * l.z); if (l.x > 17 && r < 5.0f + 1.9f * sstep(16, 23, l.x) - 0.05f) { float h = sat((23.9f - l.x) / 4.5f); if (h > 0.16f) return luz(BRASA, 3 + 10 * h + 1.5f * g); s.col = pal(MELAZA, 6); s.spec = 0.05f; s.gloss = 8; return s; } s.col = mix(mix(pal(OXIDO, 8.8f + 0.9f * g + 1.6f * (n - 0.5f)), pal(PIEL, 10.5f + 1.2f * g), 0.4f), pal(VERDIN, 8 + 5 * n), ve * 0.85f); s.metal = 1 - ve; s.spec = mixf(0.95f, 0.1f, ve); s.gloss = mixf(28, 6, ve); s.bump = 0.16f * g; return s; }); int HI = m.mat(mBrunido(HIERRO, 8.5f, OXIDO, 6.5f, 0.34f, 0.35f, 40)); int VIVA = m.mat(mMelazaViva(0.4f, 0.16f, 14, V3(2.3f)));
  // tubo ancho y boca rebordeada, con el hondo encendido
  auto R = [](float u) { return 5.4f + 1.9f * sstep(16, 23, u); }; m.group(); m.use(CO); m.custom(A(2, 12.6f), 27, [=](V3 q) { V3 l = A.loc(q); float r = std::sqrt((l.y - 12.6f) * (l.y - 12.6f) + l.z * l.z), rr = R(l.x); float d = std::max(r - rr, std::max(-19 - l.x, l.x - 23.6f)); d = std::max(d, -std::max(r - rr + 1.0f, 17.5f - l.x)); return d * 0.75f; }); m.tor(A(23.6f, 12.6f), A.dir(1, 0), 7.1f, 0.95f).k(0.3f); m.group(); m.use(VIVA); m.cyl(A(15, 12.6f), A(19.4f, 12.6f), 5.2f, 5.2f); m.light(A(24, 12.6f, 2), V3(1, 0.45f, 0.1f), 9, 0.8f);
  // chorreado en el labio
  int ME = m.mat([](const Ctx& c) { Surf s; float n = noise(wl(c) * 0.9f); s.col = pal(MELAZA, 5 + 2 * n); s.spec = 1.6f; s.gloss = 60; return s; }); m.group(); m.use(ME); m.bez(A(23.8f, 6.0f, 3), A(24.4f, 3.4f, 3), A(24.2f, 1.6f, 3), 1.3f, 0.8f); m.sph(A(24.2f, 1.4f, 3), 1.15f).k(0.4f); m.bez(A(23.4f, 7, 5), A(23.8f, 5.2f, 5), A(23.6f, 4.4f, 5), 1.0f, 0.75f);
  m.group(); m.use(HI); for (int i = 0; i < 3; i++) { static const float U[3] = {-16.5f, -4, 10.5f}; m.cyl(A(U[i] - 1.1f, 12.6f), A(U[i] + 1.1f, 12.6f), 5.95f, 5.95f, 0.3f); } m.group(); m.use(M.LAT); for (int i = 0; i < 3; i++) { static const float U[3] = {-16.5f, -4, 10.5f}; for (int k = -2; k <= 2; k++) { float a = k * 0.6f; m.sph(A(U[i], 12.6f + 5.95f * std::sin(a), 5.95f * std::cos(a)), 0.68f); } }
  // culata de cuero y tapa
  m.group(); m.use(HI); m.cyl(A(-21.6f, 12.6f), A(-18.6f, 12.6f), 4.0f, 5.7f, 0.6f); m.group(); m.use(M.CUE); perfil(m, A, {{0, -20.6f, 15.2f}, {0, -21, 9.6f}, {0, -23.6f, 4}, {0, -26, 3.4f}, {0, -27, 5}, {0, -26.4f, 15.4f}, {0, -25, 17}, {0, -22.6f, 16.8f}}, V3(0, -23.8f, 10), 9, 3.2f, 1.6f);
  // tarro boca abajo arriba, con canilla
  tarro(m, CAM, {A.b.r * rotX(180), A(2.5f, 31.6f)}, 5.2f, 12, M.LAT, M.ARP, 5, false); m.group(); m.use(M.LAT); m.cyl(A(2.5f, 17.6f), A(2.5f, 20.4f), 3.0f, 3.8f, 0.4f); m.group(); m.use(M.ROJO); m.tor(A(-3.8f, 20.6f, 2.4f), V3(1, 0, 0.2f), 2.1f, 0.7f); m.cap(A(-5.9f, 20.6f, 2.4f), A(-1.7f, 20.6f, 2.4f), 0.5f); m.cap(A(-3.8f, 22.6f, 2.4f), A(-3.8f, 18.4f, 2.4f), 0.5f); m.group(); m.use(M.COB); m.bez(A(-3.8f, 20.6f, 1.2f), A(-4, 17.4f, 1), A(-0.6f, 18.8f, 0.6f), 0.9f, 0.9f);
  // agarres de madera
  m.group(); m.use(m.mat(mMadera(2, 10, 14.5f, 2, CUERO))); perfil(m, A, {{0, -7.4f, 7.6f}, {0, -12.6f, 7.6f}, {0, -15.4f, 1}, {0, -14.8f, 0}, {0, -10, 0}, {0, -9.2f, 1}}, V3(0, -11.4f, 3.8f), 6.6f, 1.6f, 1.0f); m.cyl(A(7.4f, 7.4f), A(7.4f, 0.2f), 1.6f, 1.9f, 0.5f); m.group(); m.use(HI); m.bez(A(-5.6f, 7.4f), A(-4.8f, 4.6f), A(-7, 3.6f), 0.6f, 0.45f); m.bez(A(-2.2f, 7.4f), A(-2.4f, 0.8f), A(-9.4f, 2.4f), 0.55f, 0.55f); return 8;
}
static float wFarol(Model& m, const Mats& M) {
  Arma A = arma(10, 0, -1); const float ej = 11.4f; int BR = m.mat(mBrunido(BRONCE, 9.4f, VERDIN, 8, 0.24f, 0.35f, 45));
  // luz mala adentro: llama que flota y sube
  llama(m, CAM, A(9.8f, 4.2f), V3(0, 0, 1), 16.4f, 4.2f, 0.9f, LUZMALA, 15.5f); { int CE = m.mat([](const Ctx& c) { return luz(LUZMALA, 12.5f + 3 * sat(dot(c.n, CAM))); }); m.group(); m.use(CE); for (int i = 0; i < 3; i++) m.sph(A(9.8f + (i - 1) * 4.6f, 14.6f + 2.2f * hash1(i + 4), 2.6f), 0.75f + 0.2f * i); } m.light(A(9.6f, 12, 4), V3(0.25f, 1, 0.75f), 26, 2.4f);
  // jaula: barras curvas y aros
  m.group(); m.use(BR); for (int i = 0; i < 8; i++) { float a = i * PI / 4 + 0.39f; float s = std::sin(a), c = std::cos(a); m.bez(A(-0.6f, ej + 5.2f * s, 5.2f * c), A(9.6f, ej + 14.6f * s, 14.6f * c), A(20, ej + 5.0f * s, 5.0f * c), 0.62f, 0.62f); } m.tor(A(3.9f, ej), A.dir(1, 0), 8.4f, 0.6f); m.tor(A(15.4f, ej), A.dir(1, 0), 8.3f, 0.6f); m.group(); m.use(BR); m.cyl(A(-3.4f, ej), A(0.4f, ej), 4.4f, 6.4f, 0.7f); m.tor(A(-0.2f, ej), A.dir(1, 0), 6.2f, 0.8f); m.cyl(A(19.4f, ej), A(22.6f, ej), 6.0f, 3.6f, 0.6f); m.tor(A(19.8f, ej), A.dir(1, 0), 5.9f, 0.75f); m.cone(A(22, ej), A(25.4f, ej), 2.0f, 0.9f); m.sph(A(26, ej), 1.35f);
  for (int i = -1; i <= 1; i++) m.box(A(-1.6f, ej + i * 2.7f, 5.2f - std::abs(i) * 0.7f), V3(0.6f, 0.9f, 0.7f), A.b.r).paint(M.OSC, 0.1f);
  // mango forrado en cuero, pomo y cadena
  m.group(); m.use(m.mat(mMadera(2, 6, 11, 4, CUERO))); m.cyl(A(-20, ej - 0.4f), A(-3, ej), 1.9f, 2.1f, 0.3f); m.group(); m.use(M.CUEC); for (int i = 0; i < 9; i++) m.tor(A(-7 - i * 1.25f, ej - 0.1f), A.dir(1, 0.22f), 1.95f, 0.72f); m.group(); m.use(BR); m.cyl(A(-5.4f, ej), A(-3, ej), 2.7f, 3.4f, 0.5f); m.cyl(A(-21.6f, ej - 0.4f), A(-19.4f, ej - 0.4f), 2.7f, 2.5f, 0.5f); m.sph(A(-22.4f, ej - 0.4f), 1.9f);
  m.group(); m.use(M.HIE); m.chain(A(-22.4f, ej - 2, 0.6f), A(-1.8f, ej - 6, 3.4f), 3.4f, 3.2f, 0.52f); return 6;
}

// ---------- fichas de ingenio (llaves del juego) ----------
// brillo que cruza la ficha en el cuadro 1
static void barrido(Model& m, V3 c, float R, int r, float t) { int B = m.mat([=](const Ctx&) { Surf s; s.col = pal(r, t) * 1.5f; s.emit = 0.45f; s.spec = 1; s.gloss = 30; return s; }); m.box(c, V3(6, 1.5f, R * 1.4f), rotX(32)).paint(B, 0.5f); m.box(c + V3(0, 3.4f, 0), V3(6, 0.5f, R * 1.4f), rotX(32)).paint(B, 0.3f); }
static float fichaCobre(Model& m, const Mats& M, int n) {  // redonda, con agujero y ocho hojas de cania
  Bone b{rotZ(-15), V3(0, 0, 9)}; auto L = [=](V3 q) { return b.r.inv(q - b.o); }; auto hoja = [](V3 l) { float a = std::atan2(l.z, l.y) - 0.22f, s = PI / 4; a = a - s * std::floor(a / s + 0.5f); float r = len(V3(0, l.y, l.z)), t = (r - 5.35f) / 1.95f; return std::fabs(r * std::sin(a)) - 0.95f * (1 - t * t) - (std::fabs(t) > 1 ? -2.f : 0.f); };
  int CO = m.mat([=](const Ctx& c) { Surf s; V3 l = L(wl(c)); float r = len(V3(0, l.y, l.z)), n2 = fbm(l, 0.4f, 4) * 0.5f + 0.5f, h = hoja(l); bool campo = r > 3.5f && r < 7.25f, fondo = campo && h > -0.1f && l.x > 0; float t = fondo ? 4.6f : 11.6f + 1.6f * (n2 - 0.5f); s.col = mix(pal(OXIDO, t), pal(PIEL, t + 1), 0.4f); if (fondo) s.col = mix(s.col, pal(VERDIN, 7.5f), 0.75f * sstep(0.5f, 0.64f, n2)); s.metal = fondo ? 0.1f : 1; s.spec = fondo ? 0.1f : 1.0f; s.gloss = 26; s.bump = 0.06f * n2; return s; });
  m.group(); m.use(CO); m.custom(b.o, 10.5f, [=](V3 q) { V3 l = L(q); float r = len(V3(0, l.y, l.z)); float h = 0.8f; if (r > 7.25f) h = 1.55f - 0.5f * sq((r - 8.1f) / 0.9f); else if (r < 3.5f) h = 1.4f; else h += 0.6f * sstep(0.25f, -0.35f, hoja(l)); float d = std::max(r - 9, std::fabs(l.x) - h); return smaxf(d, 2.3f - r, 0.3f) * 0.6f; });
  if (n) { barrido(m, b(0, -2.5f, 0), 9, OXIDO, 15); destello(m, b(2.4f, -5.6f, 5.8f), 5.2f, CAM, BRASA); } return 2.6f;
}
static float fichaHueso(Model& m, const Mats& M, int n) {  // cuadrada, con un ojo desvelado tallado
  Bone b{rotZ(-15), V3(0, 0, 8.7f)}; auto L = [=](V3 q) { return b.r.inv(q - b.o); }; auto surco = [](V3 l) { float ay = std::fabs(l.y), az = std::fabs(l.z), d = std::max(ay, az); float o = std::min(std::fabs(d - 7.0f) - 0.42f, 9.f); float R = 6.6f; float ojo = std::max(len(V3(0, l.y, l.z - 4.4f)), len(V3(0, l.y, l.z + 4.4f))) - R; o = std::min(o, std::fabs(ojo) - 0.5f); float r = len(V3(0, l.y, l.z)); o = std::min(o, r - 1.35f); for (int i = -2; i <= 2; i++) { V3 a(0, i * 1.7f, 3.4f - 0.28f * i * i), e(0, i * 2.1f, 5.6f - 0.3f * i * i); V3 p(0, l.y, l.z); float t = sat(dot(p - a, e - a) / dot(e - a, e - a)); o = std::min(o, len(p - a - (e - a) * t) - 0.42f); } return o; };
  int HU = m.mat([=](const Ctx& c) { Surf s; V3 l = L(wl(c)); float n2 = fbm(l, 0.3f, 4) * 0.5f + 0.5f, f = sstep(0.05f, 0, voronoi(l + V3(4, 1, 2), 0.16f)); float g = sstep(0.25f, -0.25f, surco(l)) * (l.x > 0 ? 1.f : 0.f); s.col = pal(HUESO, 12.6f + 2.4f * n2 - 8.5f * g - 4 * f); s.spec = 0.4f; s.gloss = 24; s.bump = 0.15f * n2; return s; });
  m.group(); m.use(HU); m.custom(b.o, 13.5f, [=](V3 q) { V3 l = L(q); V3 a = vabs(l) - V3(1.5f, 8.7f, 8.7f) + V3(1.1f); float d = len(vmax(a, V3(0))) + std::min(std::max(a.x, std::max(a.y, a.z)), 0.f) - 1.1f; d = std::max(d, -std::max(surco(l), 0.9f - l.x)); return d * 0.75f; });
  for (int i = 0; i < 4; i++) { V3 p = b(0, (i & 1 ? 1 : -1) * 6.0f, (i & 2 ? 1 : -1) * 6.0f); m.group(); m.use(M.LAT); m.sph(p + b.dir(V3(1.3f, 0, 0)), 0.8f); }
  if (n) { barrido(m, b(0, -2.5f, 0), 9, HUESO, 15); destello(m, b(2.4f, 5.6f, 6.4f), 5.2f, CAM, BRASA); } return 3.6f;
}
static float fichaVerdin(Model& m, const Mats& M, int n) {  // triangular, bronce comido por el verdin, con una gota
  Bone b{rotZ(-15), V3(0, 0, 0)}; auto L = [=](V3 q) { return b.r.inv(q - b.o); }; static const std::vector<V3> T = {{0, -9.2f, 1.2f}, {0, 9.2f, 1.2f}, {0, 0, 17.0f}}; auto tri = [](float y, float z) { return poli(T, y, z) - 1.2f; }; auto gota = [](float y, float z) { float r = len(V3(0, y, z - 5.6f)) - 2.7f; float t = sat((z - 5.6f) / 6.4f); float c = std::max(std::fabs(y) - 2.6f * (1 - t) * (1 - 0.35f * t), std::max(5.6f - z, z - 12)); return std::min(r, c); };
  int VE = m.mat([=](const Ctx& c) { Surf s; V3 l = L(wl(c)); float d = -tri(l.y, l.z), g = gota(l.y, l.z), n2 = fbm(l, 0.4f, 4) * 0.5f + 0.5f; bool alto = d < 2.1f || g < 0.2f; float br = g < -0.35f ? sstep(0.34f, 0.44f, n2) : (alto ? sstep(0.6f, 0.68f, n2) : 0); s.col = mix(pal(VERDIN, (alto ? 11.8f : 5.6f) + 3 * (n2 - 0.4f)), pal(BRONCE, 9.5f + 2 * n2), br * 0.9f); s.metal = 0.25f + 0.7f * br; s.spec = 0.35f + 0.5f * br; s.gloss = 22; s.bump = 0.25f * n2; return s; });
  m.group(); m.use(VE); m.custom(b(0, 0, 8), 12.5f, [=](V3 q) { V3 l = L(q); float d2 = tri(l.y, l.z); float h = 1.0f + 0.65f * sstep(-2.3f, -1.8f, d2) + 0.7f * sstep(0.3f, -0.3f, gota(l.y, l.z)); return std::max(d2, std::fabs(l.x) - h) * 0.65f; });
  for (int i = 0; i < 3; i++) { static const float Y[3] = {-6.6f, 6.6f, 0}, Z[3] = {3.0f, 3.0f, 14.0f}; m.cyl(b(-3, Y[i], Z[i]), b(3, Y[i], Z[i]), 0.85f).sub(0.1f).mat_(M.OSC); }
  if (n) { barrido(m, b(0, -2.5f, 8), 9, VERDIN, 15); destello(m, b(2.4f, -5.4f, 7.6f), 5.2f, CAM, LUZMALA); } return 2.4f;
}

// ---------- mejoras ----------
static float mate(Model& m, const Mats& M, int n) {  // mate de calabaza con bombilla
  int CA = m.mat([](const Ctx& c) { Surf s; V3 q = wl(c); float a = std::atan2(q.y, q.x), n2 = fbm(q, 0.3f, 4) * 0.5f + 0.5f; float z = q.z; float gu = std::fabs(z - 7.4f - 0.9f * (std::fabs(std::fmod(a * 3.82f + 40, 2.f) - 1) * 2 - 1)) - 0.36f, li = std::min(std::fabs(z - 9.6f), std::fabs(z - 5.2f)) - 0.28f; bool que = gu < 0 || li < 0; s.col = que ? pal(CUERO, 3.5f) : mix(pal(BAGAZO, 9.5f + 3 * n2), pal(CUERO, 11 + 2 * n2), 0.6f); s.spec = que ? 0.1f : 0.9f; s.gloss = 45; return s; });
  m.group(); m.use(CA); m.ell(V3(0, 0, 6.6f), V3(6.4f, 6.4f, 6.2f)); m.cone(V3(0, 0, 10), V3(0, 0, 13.4f), 4.6f, 4.2f).k(2); m.cyl(V3(0, 0, 12), V3(0, 0, 18), 3.7f).sub().mat_(M.OSC); m.group(); m.use(M.ACE); m.tor(V3(0, 0, 14.2f), V3(0, 0, 1), 4.3f, 0.95f); m.cyl(V3(0, 0, 11.6f), V3(0, 0, 14), 4.75f, 4.6f, 0.2f); m.cyl(V3(0, 0, 11), V3(0, 0, 18), 3.8f).sub().mat_(M.OSC); m.group(); m.use(M.ACE); m.cyl(V3(0, 0, 0), V3(0, 0, 1.3f), 4.3f, 3.6f, 0.3f); for (int i = 0; i < 7; i++) { float a = -1.35f + i * 0.45f; m.sph(V3(4.8f * std::cos(a), 4.8f * std::sin(a), 12.8f), 0.6f); }
  int YE = m.mat(mTono(CANAVERAL, 9, 14, 1.3f, 0.4f)), ES = m.mat(mTono(CANAVERAL, 14, 15, 1)); m.group(); m.use(YE); m.ell(V3(0, 0, 13.4f), V3(3.9f, 3.9f, 2.0f)).bumpy(0.35f, 0.9f); m.use(ES); for (int i = 0; i < 5; i++) m.sph(V3(1.6f * std::cos(i * 1.3f), -1 + 1.8f * std::sin(i * 1.3f), 15.1f), 0.6f);
  m.group(); m.use(M.ACE); V3 p0(-0.6f, 1.2f, 13), p1(-1.6f, 5.2f, 23.6f), p2(-1.2f, 9.6f, 26.2f); m.bez(p0, V3(-1.0f, 3.0f, 19.6f), p1, 0.75f, 0.7f); m.bez(p1, V3(-1.4f, 6.4f, 25.6f), p2, 0.7f, 0.85f).k(0.2f); m.group(); m.use(M.LAT); m.cyl(mix(p0, p1, 0.6f) - V3(0, 0.4f, 1.1f), mix(p0, p1, 0.6f) + V3(0, 0.4f, 1.1f), 1.25f, 1.25f, 0.3f); m.ell(p2, V3(0.9f, 1.7f, 1.0f), rotX(20));
  if (n) destello(m, V3(1.4f, 4.9f, 22.6f), 4.4f, CAM, BRASA); else destello(m, V3(6.4f, -3.6f, 13.4f), 2.6f, CAM, BRASA); return 4.4f;
}
static float poncho(Model& m, const Mats& M) {  // poncho de ceniza doblado, con el fleco todavia encendido
  Bone b{rotZ(-24), V3()}; auto tela = [&](float sem) { return m.mat([=](const Ctx& c) { Surf s; V3 q = b.r.inv(wl(c)); float n = fbm(q + V3(sem), 0.22f, 4) * 0.5f + 0.5f, tr = std::sin(q.y * 4.6f) * std::sin((q.x + q.z) * 4.6f), y = q.y; float t = 9.8f + 3.4f * (n - 0.5f) + 0.5f * tr; struct F { float a, b, t; }; static const F G[7] = {{-9.8f, -8.6f, 14.6f}, {-8.1f, -7.3f, 4}, {-1.9f, -0.6f, 4}, {-0.6f, 2.0f, 14.6f}, {2.0f, 3.3f, 4}, {7.3f, 8.1f, 4}, {8.6f, 9.8f, 14.6f}}; for (auto& g : G) if (y > g.a && y < g.b) t = g.t + 0.4f * tr; s.col = pal(CENIZA, t); s.bump = 0.1f * tr + 0.3f * n; s.spec = 0.03f; s.gloss = 4; return s; }); };
  // tres dobleces gruesos: el lomo redondo queda adelante
  for (int i = 0; i < 3; i++) { static const float W[3] = {11.6f, 11.2f, 10.8f}, X[3] = {0, -0.5f, 0.1f}, Y[3] = {0, 0.5f, -0.4f}; float z = 2.1f + i * 3.75f; int T = tela(i * 5.f); m.group(); m.use(T); V3 c = b(X[i], Y[i], z); float w = W[i]; m.custom(c, 14.5f, [=](V3 q) { V3 l = b.r.inv(q - c); float cu = 0.35f * std::sin(l.y * 0.42f + i * 1.3f) + 0.18f * std::sin(l.y * 1.2f + i * 2) - 0.012f * l.y * l.y * (i == 2 ? 1.2f : 0.4f), g = 1.95f - 0.25f * std::sin(l.y * 0.7f + i); float x = std::max(std::fabs(l.x) - 4.3f, 0.f); float d = std::sqrt(x * x + sq(l.z - cu)) - g; d = smaxf(d, std::fabs(l.y) - w, 0.8f); float ra = std::fabs(l.z - cu) - 0.22f; if (l.x < 5.2f) d = std::max(d, -std::max(ra, w - 1.0f - std::fabs(l.y))); return d * 0.7f; }); }
  // boca del poncho: tajo con ribete en la cara de arriba
  int RI = m.mat(mTono(SANGRE, 8, 11, 0.6f)); lienzo(m, b(0, 0, 11), 12); for (int k = -1; k <= 1; k += 2) m.box(b(k * 0.75f + 0.5f, 5.6f, 11.4f), V3(0.45f, 3.0f, 2.4f), b.r).paint(RI, 0.15f); m.box(b(0.5f, 5.6f, 11.4f), V3(0.32f, 2.8f, 2.4f), b.r).paint(M.OSC, 0.1f);
  // flecos en las puntas, con brasas prendidas
  int FL = m.mat([](const Ctx& c) { if (c.t > 0.62f + 0.2f * hash3((int)std::floor(wl(c).x * 2), (int)std::floor(wl(c).z), 5)) return luz(BRASA, 6 + 7 * hash3((int)std::floor(wl(c).x * 2.2f), (int)std::floor(wl(c).z * 1.5f), 9)); Surf s; s.col = pal(CENIZA, 12.5f); s.spec = 0; return s; }); for (int k = -1; k <= 1; k += 2) for (int i = 0; i < 3; i++) for (int j = 0; j < 7; j++) { float z = 1.6f + i * 3.75f, x = -4.4f + j * 1.55f; if (k < 0 && i == 1) x += 0.7f; m.group(); m.use(FL); V3 a = b(x, k * (11.0f - 0.3f * i), z), e = b(x + 0.5f * std::sin(j * 2.f + i), k * (13.6f - 0.3f * i + 0.6f * hash1(i * 7 + j)), std::max(0.5f, z - 1.8f)); m.cone(a, e, 0.5f, 0.42f); }
  // ceniza y chispas que se levantan
  int CE = m.mat(mTono(CENIZA, 12, 15, 1)), CH = m.mat([](const Ctx&) { return luz(BRASA, 11); }); for (int i = 0; i < 5; i++) { m.group(); m.use(i % 2 ? CH : CE); V3 p(4, -8 + i * 4.1f + hash1(i), 15.2f + 4.6f * hash1(i + 7)); m.ell(p, V3(0.3f, 0.8f, 0.55f), rotX(hash1(i + 3) * 120)); }
  m.light(b(0, -13, 3), V3(1, 0.45f, 0.1f), 9, 1.2f); m.light(b(0, 13, 3), V3(1, 0.45f, 0.1f), 9, 1.2f); return 8.8f;
}
static float botas(Model& m, const Mats& M) {  // botas de goma para pisar melaza
  int GO = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.l, 0.3f, 3) * 0.5f + 0.5f; s.col = pal(CANAVERAL, 5.6f + 2.2f * n); s.spec = 1.5f; s.gloss = 32; s.bump = 0.1f * n; return s; }), SU = m.mat(mTono(BRONCE, 9, 12.5f, 0.5f)), FO = m.mat(mTono(SANGRE, 9, 12, 0.6f));
  for (int k = 0; k < 2; k++) { Bone b{rotZ(k ? -28 : -52), k ? V3(-1.6f, 5.0f, 0) : V3(0, -5.2f, 0)}; m.group(); m.use(GO); m.cone(b(-1.4f, 0, 5), b(-2.2f, 0, 17), 3.5f, 4.1f); m.ell(b(3.6f, 0, 3.6f), V3(5.2f, 3.5f, 3.2f), b.r * rotY(8)).k(3); m.sph(b(-1.4f, 0, 3.6f), 3.6f).k(1.5f); m.box(b(0, 0, 21), V3(12, 12, 3.4f), b.r * rotY(-6)).sub(0.3f).mat_(0); m.cyl(b(-2.0f, 0, 14), b(-2.2f, 0, 20), 3.2f).sub().mat_(M.OSC); m.tor(b(-1.0f, 0, 6.6f), b.dir(V3(0.35f, 0, 1)), 3.7f, 0.4f).k(0.6f); m.tor(b(-1.3f, 0, 8.6f), b.dir(V3(0.2f, 0, 1)), 3.65f, 0.35f).k(0.6f);
    m.group(); m.use(SU); m.custom(b(1.2f, 0, 1.0f), 9, [=](V3 q) { V3 l = b.r.inv(q - b.o); float w = 3.75f - 0.35f * sstep(-1, 2.5f, l.x) * sstep(5, 2.5f, l.x), x = clampf(l.x, -1.4f, 4.6f); float r = len(V3(l.x - x, l.y, 0)) - w; float t = l.x > 0.6f ? 0.f : 0.f; return std::max(r, std::fabs(l.z - 0.95f + t) - 0.95f) * 0.85f; }); m.group(); m.use(FO); m.tor(b(-2.15f, 0, 16.6f), b.dir(V3(0.1f, 0, 1)), 3.75f, 0.85f); m.group(); m.use(GO); m.bez(b(-2.2f, 3.6f, 15.8f), b(-2.2f, 4.6f, 20), b(-2.2f, 3.2f, 17), 0.45f, 0.45f); }
  return 5.2f;
}
static float yunta(Model& m, const Mats& M, int n) {  // dos botellas de guarapo atadas: brillan
  float br = n ? 1.f : 0.f; auto VI = [&](float yc) { return m.mat([=](const Ctx& c) { V3 q = wl(c); float f = sat(dot(c.n, CAM)); float hl = sstep(0.13f, 0.05f, std::fabs(c.n.y + 0.52f)) * sstep(0.6f, 0.4f, std::fabs(c.n.z)); if (hl > 0.5f) return luz(BRASA, 15); float bur = 0; for (int i = 0; i < 9; i++) { V3 p(0, yc + (hash1(i + (int)(yc * 3)) - 0.5f) * 6, 2 + std::fmod(hash1(i + 9) * 13 + br * 2.2f, 13.f)); bur = std::max(bur, sstep(0.95f, 0.6f, len(V3(0, q.y - p.y, q.z - p.z)))); }
      if (q.z > 0.8f && q.z < 13.5f && f > 0.40f - 0.08f * br) { float t = 6.4f + 4.8f * sstep(0.40f, 0.98f, f) + 1.3f * br + 1.3f * noise(q, 0.4f) + 3.2f * bur; return luz(BRASA, t); } Surf s; s.col = pal(CANAVERAL, 5 + 6 * f + br); s.emit = 0.35f; s.spec = 1.2f; s.gloss = 60; return s; }); };
  for (int k = -1; k <= 1; k += 2) { V3 o(k < 0 ? 0.6f : -0.6f, k * 4.9f, 0); V3 e = norm(V3(0, -k * 0.055f, 1)); int V = VI(o.y); m.group(); m.use(V); m.cyl(o + e * 0.1f, o + e * 11.5f, 4.7f, 4.6f, 0.9f); m.cone(o + e * 10.6f, o + e * 15.8f, 4.2f, 1.6f).k(1.6f); m.cyl(o + e * 14.8f, o + e * 21, 1.85f, 1.7f, 0.2f).k(1.2f); m.tor(o + e * 20.4f, e, 1.65f, 0.8f); m.group(); m.use(M.COR); m.cyl(o + e * 20.5f, o + e * 23.2f, 1.3f, 1.65f, 0.3f); }
  // cinta colorada que las une, con monio
  m.group(); m.use(M.ROJO); m.custom(V3(0, 0, 8), 12.5f, [](V3 q) { float y = std::max(0.f, std::fabs(q.y) - 4.75f); float r = len(V3(q.x, y, 0)) - 5.0f; return std::max(std::fabs(r) - 0.5f, std::fabs(q.z - 8 - 0.25f * std::sin(q.y)) - 1.35f) * 0.85f; }); V3 c(5.6f, 0, 8); m.sph(c, 1.35f); for (int k = -1; k <= 1; k += 2) { m.bez(c, c + V3(0.6f, k * 4.6f, 5.2f), c + V3(0.2f, k * 4.8f, 0.6f), 0.7f, 0.85f); m.bez(c + V3(0.2f, k * 4.8f, 0.6f), c + V3(0.4f, k * 4.0f, -1.6f), c, 0.85f, 0.6f); m.bez(c, c + V3(0.6f, k * 1.4f, -3), c + V3(0.6f, k * 3.2f, -6.2f), 0.75f, 1.0f); }
  m.light(V3(8, 0, 9), V3(1, 0.75f, 0.2f), 13, 1.0f + 0.5f * br); if (n) { destello(m, V3(6.4f, -7.0f, 13.4f), 5.4f, CAM, BRASA); destello(m, V3(6.0f, 8.4f, 4.6f), 3.6f, CAM, BRASA); } else { destello(m, V3(6.0f, 7.4f, 14.4f), 3.8f, CAM, BRASA); } return 5.2f;
}
static float vale(Model& m, const Mats& M) {  // vale de pago del ingenio, doblado en carpa, con sello
  static const char* LET[7] = {"1100110011000110001111100", "1100110111100110001100000", "1100111100110110001100000", "1100111100110110001111000", "0111101111110110001100000", "0111101100110111111100000", "0011001100110111111111100"};
  Bone t{rotZ(-10) * rotY(-24), V3(0.4f, 0, 0.1f)}; auto ondas = [](float y, float z) { return 0.35f * std::sin(y * 0.45f + 0.6f) + 0.25f * std::sin(z * 0.8f); };
  int PA = m.mat([=](const Ctx& c) { Surf s; V3 l = t.r.inv(wl(c) - t.o); float n = fbm(l, 0.3f, 4) * 0.5f + 0.5f; float tono = 13.2f + 1.8f * n - 1.6f * sstep(0.62f, 0.75f, n); V3 col = pal(HUESO, tono); float y = l.y, z = l.z; int ti = 0;
    int pu, pv; pixel(c, t(0, -6.7f, 7.4f), CAM, pu, pv); if (pu >= 0 && pu < 25 && pv >= 0 && pv < 7 && LET[6 - pv][pu] == '1') ti = 1;
    float b = std::max(std::fabs(y) - 8.3f, std::fabs(z - 6.7f) - 5.9f); if (std::fabs(b) < 0.26f) ti = 2; if (y > -7 && y < 0.4f && (std::fabs(z - 6.0f) < 0.27f || std::fabs(z - 4.4f) < 0.27f || (std::fabs(z - 2.8f) < 0.27f && y < -2.4f)) && noise(V3(y * 1.4f, z, 1)) > -0.45f) ti = 3;
    if (ti == 1) col = pal(CUERO, 2); else if (ti == 2) col = pal(VERDIN, 7); else if (ti == 3) col = pal(CENIZA, 6);
    float r = len(V3(0, y - 4.4f, z - 4.0f)); float se = noise(V3(y * 1.6f, z * 1.6f, 3)); if ((std::fabs(r - 2.7f) < 0.45f || (r < 2.0f && (std::fabs(y - 4.4f) < 0.42f || std::fabs(z - 4.0f) < 0.42f))) && se > -0.55f) col = pal(SANGRE, 11.5f); s.col = col; s.bump = 0.12f * n; s.spec = 0.03f; s.gloss = 5; s.emit = 0.08f; return s; });
  m.group(); m.use(PA); m.custom(t(0, 0, 7), 13, [=](V3 q) { V3 l = t.r.inv(q - t.o); float bo = 0.3f * noise(V3(l.y * 0.8f, l.z * 0.8f, 7)); float d = std::max(std::fabs(l.y) - 9.3f - bo, std::fabs(l.z - 6.8f) - 6.8f - bo * (l.z > 10 ? 0 : 1)); if (l.y > 6.5f && l.z > 10) d = std::max(d, (l.y - 6.5f + l.z - 10) * 0.7071f - 2.2f); return std::max(d, std::fabs(l.x - ondas(l.y, l.z)) - 0.38f) * 0.7f; });
  // la otra mitad, atras
  Bone u{rotZ(-10) * rotY(30), t(-0.2f, 0, 13.4f)}; m.group(); m.use(M.PAP); m.custom(u(0, 0, -6), 12, [=](V3 q) { V3 l = u.r.inv(q - u.o); return std::max(std::max(std::fabs(l.y) - 9.2f, std::max(l.z, -12.4f - l.z)), std::fabs(l.x - ondas(l.y, l.z + 13.4f) * 0.6f) - 0.38f) * 0.7f; }); return 2;
}

// ajuste fino medido en pixeles: cuanto correr cada objeto a la izquierda y cuanto bajarlo para que quede centrado y apoyado
static V3 ajuste(const std::string& f) {
  static const std::map<std::string, V3> T = {{"i_guarapo", {0, 3, 1}}, {"i_locro", {0, 1, 2}}, {"i_tableta", {0, 1, 1}}, {"i_chapita", {0, 2.5f, 1}}, {"i_guardamonte", {0, 0, 2}}, {"i_balas", {0, 2, 2}}, {"i_balas_c", {0, 1.5f, 0}}, {"i_metralla", {0, 0, -1}}, {"i_metralla_c", {0, 0, -1}}, {"i_remaches", {0, 2, 1}}, {"i_remaches_c", {0, 2, 0}}, {"i_melaza_c", {0, 0, -1}}, {"i_centella_c", {0, 0, -1}}, {"i_zurron", {0, 1.5f, 1}},
    {"i_w_revolver", {0, 10, 0}}, {"i_w_trabuco", {0, 1.5f, 5}}, {"i_w_remachadora", {0, -5, 4}}, {"i_w_lanzamelaza", {0, 4.5f, -1}}, {"i_w_farol", {0, -5, 3}}, {"i_ficha_cobre0", {0, 0, 1}}, {"i_ficha_cobre1", {0, 0, 1}}, {"i_ficha_hueso0", {0, 0, 1}}, {"i_ficha_hueso1", {0, 0, 1}}, {"i_ficha_verdin0", {0, 0, -1}}, {"i_ficha_verdin1", {0, 0, -1}}, {"i_mate0", {0, 2, 0}}, {"i_mate1", {0, 2, 0}}, {"i_poncho", {0, 0, -1}}, {"i_botas", {0, -2, -1}}, {"i_vale", {0, 1.5f, 0}}};
  auto it = T.find(f); if (it == T.end()) return V3(); return V3(0, -it->second.y * 0.5f, -it->second.z * 0.5f / std::cos(rad(EL)));
}
static void build(Model& m, const std::string& f, float) {
  DESP() = V3(); Mats M = mats(m); float xf = 0; int n = f.back() == '1' ? 1 : 0; (void)n;
  if (f == "i_guarapo") xf = guarapo(m, M); else if (f == "i_locro") xf = locro(m, M); else if (f == "i_tableta") xf = tableta(m, M); else if (f == "i_chapita") xf = chapita(m, M);
  else if (f == "i_guardamonte") xf = guardamonte(m, M); else if (f == "i_peto") xf = peto(m, M);
  else if (f == "i_balas") xf = balas(m, M); else if (f == "i_balas_c") xf = balasC(m, M); else if (f == "i_metralla") xf = metralla(m, M); else if (f == "i_metralla_c") xf = metrallaC(m, M); else if (f == "i_remaches") xf = remaches(m, M); else if (f == "i_remaches_c") xf = remachesC(m, M);
  else if (f == "i_melaza") xf = melaza(m, M); else if (f == "i_melaza_c") xf = melazaC(m, M); else if (f == "i_centella") xf = centella(m, M); else if (f == "i_centella_c") xf = centellaC(m, M);
  else if (f == "i_zurron") xf = zurron(m, M); else if (f == "i_w_revolver") xf = wRevolver(m, M); else if (f == "i_w_trabuco") xf = wTrabuco(m, M); else if (f == "i_w_remachadora") xf = wRemachadora(m, M); else if (f == "i_w_lanzamelaza") xf = wLanzamelaza(m, M); else if (f == "i_w_farol") xf = wFarol(m, M);
  else if (f.find("ficha_cobre") != std::string::npos) xf = fichaCobre(m, M, n); else if (f.find("ficha_hueso") != std::string::npos) xf = fichaHueso(m, M, n); else if (f.find("verdin") != std::string::npos) xf = fichaVerdin(m, M, n);
  else if (f.find("mate") != std::string::npos) xf = mate(m, M, n); else if (f == "i_poncho") xf = poncho(m, M); else if (f == "i_botas") xf = botas(m, M); else if (f.find("yunta") != std::string::npos) xf = yunta(m, M, n); else if (f == "i_vale") xf = vale(m, M);
  correr(m, V3(-xf, 0, 0) + ajuste(f));  // el frente de la base queda justo en el origen
}
int main(int c, char** v) {
  Config cf; cf.name = "objetos"; cf.ppu = 2; cf.elev = EL;
  for (auto s : {"i_guarapo", "i_locro", "i_tableta", "i_chapita", "i_guardamonte", "i_peto", "i_balas", "i_balas_c", "i_metralla", "i_metralla_c", "i_remaches", "i_remaches_c", "i_melaza", "i_melaza_c", "i_centella", "i_centella_c", "i_zurron", "i_w_revolver", "i_w_trabuco", "i_w_remachadora", "i_w_lanzamelaza", "i_w_farol", "i_ficha_cobre0", "i_ficha_cobre1", "i_ficha_hueso0", "i_ficha_hueso1", "i_ficha_verdin0", "i_ficha_verdin1", "i_mate0", "i_mate1", "i_poncho", "i_botas", "i_yunta0", "i_yunta1", "i_vale"}) cf.frames.push_back({s, 1});
  return runMain(c, v, cf, build);
}
