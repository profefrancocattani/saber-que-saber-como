// Peon hueco: cortador hecho de bagazo de cania, atado con alambre, con una brasa en el pecho vacio.
#include "../rig.hpp"
using namespace sc;
static HumanSpec S;
static void build(Model& m, const std::string& f, float) {
  int BAG = m.mat(mFiber(hex(0x4a2c16), hex(0xdcb464), 1.1f, 0.07f, 0.35f));
  int BAG2 = m.mat(mFiber(hex(0x3a2114), hex(0xa87a3a), 1.4f, 0.09f, 0.3f));
  int SACK = m.mat(mCloth(hex(0x93815e), hex(0x2c1e1c), 2.6f, 0.62f));
  int WIRE = m.mat(mMetal(hex(0x7a7f88), hex(0x9a3c12), 0.6f, 0.8f));
  int STEEL = m.mat(mMetal(hex(0x9aa2ac), hex(0x7a3010), 0.33f, 0.3f, 50));
  int WOOD = m.mat(mFiber(hex(0x2a1510), hex(0x7a4a28), 1.6f, 0.1f, 0.15f));
  int DARK = m.mat(mPlain(hex(0x120808), 0));
  int EMB = m.mat(mEmber(hex(0xd03008), hex(0xffd050), 0.45f, 1.5f));
  int EYE = m.mat(mEmber(hex(0xff8a18), hex(0xfff0a0), 0.9f, 1.8f));
  int HAT = m.mat([](const Ctx& c) { Surf s; float a = std::atan2(c.l.y, c.l.x), r = std::sqrt(c.l.x * c.l.x + c.l.y * c.l.y); float w = std::sin(a * 34) * 0.5f + std::sin(r * 5.5f) * 0.5f; float n = fbm(c.l, 0.3f, 4) * 0.5f + 0.5f; s.col = mix(hex(0x5a3c1c), hex(0xe6c678), sat(0.5f + 0.32f * w + (n - 0.5f) * 1.1f)); s.bump = 0.12f * w + 0.1f * n; s.spec = 0.06f; return s; });

  Pose p; p.lean = 16; p.hPitch = 6; p.handL = V3(8, 13, 23); p.handR = V3(8, -13, 24); float ember = 1, open = 0; bool cane = false; float fall = 0; int gib = -1;
  V3 mDir = norm(V3(0.75f, -0.1f, 0.65f));
  char c0 = f[0]; int n = f.size() > 1 ? f[1] - '0' : 0;
  if (c0 == 'w') { walkPose(p, n, 8.5f, 4.5f, 5); p.hRoll = (n & 1) ? 5 : -5; }
  if (c0 == 'a') { p.footL = V3(6, 5.5f, 2); p.footR = V3(-6, -5.5f, 2); cane = n < 1; open = n == 0 ? 1 : 0.6f;
    if (n == 0) { p.lean = -6; p.twist = 26; p.handL = V3(-9, 13, 50); p.poleL = V3(-0.4f, 1, 0.2f); p.handR = V3(11, -10, 31); }
    if (n == 1) { p.lean = 26; p.twist = -24; p.handL = V3(20, 6, 38); p.poleL = V3(-0.2f, 1, 0.1f); p.handR = V3(-6, -13, 27); }
    if (n == 2) { p.lean = 24; p.twist = -12; p.handL = V3(14, 7, 22); p.handR = V3(0, -13, 25); } }
  if (c0 == 'p') { p.lean = -14; p.side = 10; p.twist = 14; p.hPitch = -16; p.hRoll = 14; p.handL = V3(3, 17, 34); p.handR = V3(2, -17, 33); p.footL = V3(5, 6, 2); p.footR = V3(-7, -6, 2); open = 0.7f; }
  if (c0 == 'd') { fall = n; }
  if (c0 == 'd') {  // se desarma: cae de rodillas y se vuelca hacia adelante
    static const float L[6] = {-20, 6, 40, 70, 84, 88}, Z[6] = {-1, -9, -15, -20, -23, -24}; p.lean = L[n]; p.root.z = Z[n]; p.root.x = n * 1.2f; p.footL = V3(-4 - n * 2, 5.5f, 2); p.footR = V3(-7 - n * 2, -5.5f, 2); p.kneeL = V3(1, 0.5f, 0); p.kneeR = V3(1, -0.5f, 0);
    float hz[6] = {36, 30, 18, 8, 3, 2.5f}; p.handL = V3(6 + n * 3, 15 + n, hz[n]); p.handR = V3(5 + n * 3, -15 - n, hz[n]); p.hRoll = n * 9; p.hPitch = n > 2 ? -30 : 10; ember = n < 3 ? 1 : (n == 3 ? 0.5f : 0); open = 0.8f; }
  Human h = solve(S, p);
  auto G = [&](V3 a) { a.z = std::max(a.z, 1.2f); return a; };

  // piernas: arpillera hasta media pierna y manojos de fibra abajo
  for (int s = 0; s < 2; s++) { V3 hi = s ? h.hiR : h.hiL, kn = G(s ? h.knR : h.knL), an = G(s ? h.anR : h.anL), to = G(s ? h.toR : h.toL);
    m.group(1.2f); m.use(SACK); m.cone(hi, kn, 5.0f, 4.3f).bumpy(0.5f, 0.35f); V3 mid = mix(kn, an, 0.42f); m.cone(kn, mid, 4.2f, 4.7f).k(1.5f).bumpy(0.6f, 0.5f);
    m.group(); m.use(BAG); m.cone(mid, an, 2.6f, 2.0f).fiber(0.45f, 1.3f); for (int i = 0; i < 5; i++) { float a = (i - 2) * 0.32f; V3 d = norm(to - an); V3 sd = norm(cross(d, V3(0, 0, 1))); m.cone(an, an + d * (6.5f - std::fabs(i - 2.f)) + sd * (a * 6) - V3(0, 0, 1), 1.5f, 0.45f).k(0.8f); }
    m.use(WIRE); m.tor(mix(kn, an, 0.5f), an - kn, 3.0f, 0.35f); }
  // cadera
  m.group(1.5f); m.use(SACK); m.ell(h.pelvis(0, 0, 0.5f), V3(5.6f, 7.2f, 5), h.pelvis.r).bumpy(0.5f, 0.3f);
  m.group(); m.use(WOOD); m.tor(h.pelvis(0, 0, 4), h.pelvis.dir(V3(0.1f, 0, 1)), 6.0f, 0.75f).fiber(0.2f, 2, 0.5f); m.cone(h.pelvis(5.8f, 2, 4), h.pelvis(7.5f, 3, -3), 0.7f, 0.5f);
  // pecho: jaula de fibras hueca
  Bone& ch = h.chest; m.group(0.8f); m.use(BAG); m.cone(h.pelvis(0, 0, 3), ch(0, 0, -5), 4.2f, 5.5f).fiber(0.6f, 1.0f, 0.05f); m.ell(ch(0, 0, -2), V3(6.4f, 8.4f, 9), ch.r).k(3).fiber(0.7f, 0.9f, 0.06f); m.cone(ch(0, 5, 2.5f), ch(-1, 8, 0.5f), 4, 3.6f).k(2.5f).fiber(0.5f, 1.1f); m.cone(ch(0, -5, 2.5f), ch(-1, -8, 0.5f), 4, 3.6f).k(2.5f).fiber(0.5f, 1.1f);
  m.use(DARK); float o = 1 + open * 0.35f; m.ell(ch(5.4f, 0, -2.2f), V3(4.6f, 4.0f * o, 5.4f * o), ch.r).sub(0.8f).mat_(DARK);
  if (ember > 0) { m.group(); m.use(EMB); m.sph(ch(2.6f, 0, -2.2f), 2.7f * ember * (1 + 0.15f * open)).bumpy(0.5f, 0.6f); m.light(ch(6.5f, 0, -2), V3(1.0f, 0.42f, 0.10f), 15, 2.6f * ember); }
  m.group(); m.use(BAG2); for (int i = -1; i <= 1; i++) { float z = -2.2f + i * 3.1f * o; m.bez(ch(4.2f, 4.6f * o, z + 0.6f), ch(8.4f, 0, z - 0.4f), ch(4.2f, -4.6f * o, z + 0.6f), 0.75f, 0.65f).fiber(0.2f, 2.5f); }
  m.group(); m.use(WIRE); for (int i = 0; i < 3; i++) m.tor(ch(0, 0, 4.0f - i * 5.8f), ch.dir(V3(0.12f, 0.05f * i, 1)), i == 0 ? 6.6f : (i == 1 ? 7.6f : 5.6f), 0.32f);
  // canias que asoman por la espalda y los hombros
  m.group(); m.use(BAG); for (int i = 0; i < 9; i++) { float a = -1 + i / 4.f; float hh = hash1(i + 3); m.cone(ch(-3.5f, a * 6.5f, 1), ch(-7.5f - hh * 4, a * (9 + hh * 3), 10 + hh * 9 - std::fabs(a) * 3), 0.85f, 0.3f); }
  // brazos
  for (int s = 0; s < 2; s++) { V3 sh = s ? h.shR : h.shL, el = G(s ? h.elR : h.elL), ha = G(s ? h.haR : h.haL); m.group(0.8f); m.use(BAG); m.cone(sh, el, 3.1f, 2.1f).fiber(0.5f, 1.2f); m.cone(el, ha, 2.3f, 1.7f).k(0.8f).fiber(0.45f, 1.3f); m.sph(sh, 3.7f).k(1.5f).fiber(0.4f, 1.0f);
    V3 d = norm(ha - el), sd = norm(cross(d, V3(0.2f, 0, 1))); for (int i = 0; i < 4; i++) m.cone(ha, ha + d * 3.6f + sd * ((i - 1.5f) * 1.5f) + V3(0, 0, -1.2f), 1.1f, 0.4f).k(0.6f);
    m.group(); m.use(WIRE); m.tor(mix(el, ha, 0.72f), ha - el, 2.15f, 0.34f); m.tor(mix(sh, el, 0.6f), el - sh, 2.7f, 0.32f);
    m.group(); m.use(BAG); for (int i = 0; i < 4; i++) { float q = hash1(i * 7 + s); m.cone(mix(sh, el, 0.8f), mix(sh, el, 0.8f) + V3(-3 - q * 2, (s ? -1 : 1) * (1 + q * 3), -2 + 4 * hash1(i + 20)), 0.6f, 0.2f); } }
  // machete en la derecha
  { V3 ha = h.haR; V3 d = c0 == 'd' && n > 2 ? norm(V3(1, -0.5f, 0.02f)) : (c0 == 'p' ? norm(V3(0.3f, -0.6f, 0.8f)) : mDir); V3 sd = norm(cross(d, V3(0, 1, 0.1f))); M3 R; R.c = d; R.a = sd; R.b = cross(d, sd); m.group(); m.use(WOOD); m.cap(ha - d * 2.5f, ha + d * 2.5f, 1.05f); m.group(); m.use(STEEL); m.box(ha + d * 12 + sd * 0.4f, V3(1.9f, 0.28f, 9.5f), R, 0.2f); m.box(ha + d * 20 + sd * 1.5f, V3(2.2f, 0.28f, 3.0f), R * rotY(20), 0.2f).k(1); }
  // cania encendida en la izquierda
  if (cane) { V3 ha = h.haL; V3 d = norm(V3(1, -0.12f, 0.18f)); m.group(); m.use(BAG); m.cone(ha - d * 11, ha + d * 11, 0.95f, 1.1f).fiber(0.2f, 1.5f); m.group(); m.use(EYE); m.ell(ha + d * 13.5f, V3(2, 2, 4), frameZ(d)).bumpy(0.9f, 0.5f); m.light(ha + d * 14, V3(1, 0.5f, 0.12f), 26, 2.2f); }
  // cabeza: atado de fibras con cara hueca
  Bone& hd = h.head; if (c0 == 'd' && n >= 4) { hd.o = V3(hd.o.x + 5, hd.o.y + 4, 5); }
  m.group(0.5f); m.use(BAG); m.cone(h.neck - ch.dir(V3(0, 0, 3)), hd(0, 0, -2), 2.6f, 2.8f).fiber(0.4f, 1.4f); m.ell(hd(0, 0, 1), V3(5.2f, 4.7f, 6.2f), hd.r).k(1.5f).fiber(0.45f, 1.1f, 0.09f); m.ell(hd(3.0f, 0, -3.2f), V3(3, 3, 3), hd.r).k(1.5f).fiber(0.4f, 1.3f);
  m.use(DARK); m.ell(hd(5.0f, 2.1f, 1.4f), V3(2.0f, 1.45f, 1.7f), hd.r * rotX(-18)).sub(0.3f).mat_(DARK); m.ell(hd(5.0f, -2.1f, 1.4f), V3(2.0f, 1.45f, 1.7f), hd.r * rotX(18)).sub(0.3f).mat_(DARK); m.ell(hd(5.6f, 0, -3.4f), V3(2.0f, 2.3f, 0.95f + open * 0.8f), hd.r).sub(0.3f).mat_(DARK);
  if (!(c0 == 'd' && n > 3)) { m.group(); m.use(EYE); m.sph(hd(3.9f, 2.0f, 1.3f), 0.95f); m.sph(hd(3.9f, -2.0f, 1.3f), 0.95f); m.light(hd(6.5f, 0, 0), V3(1, 0.5f, 0.12f), 6, 0.9f); }
  m.group(); m.use(BAG2); for (int i = -1; i <= 1; i++) m.cone(hd(5.2f, i * 1.3f, -2.2f), hd(5.3f, i * 1.5f, -4.8f), 0.26f, 0.2f);  // costura de la boca
  for (int i = 0; i < 6; i++) m.cone(hd(1, (i - 2.5f) * 1.6f, -4), hd(2 + hash1(i) * 2, (i - 2.5f) * 2.1f, -9 - hash1(i + 9) * 3), 0.7f, 0.2f);  // barba de hebras
  // sombrero de paja roto
  Bone ht = hd.at(V3(-0.6f, 0, 5.0f)).rot(rotY(-7)); m.group(); m.use(HAT); m.custom(ht(0, 0, 0), 14.5f, [=](V3 q) { V3 l = ht.r.inv(q - ht.o); float r = std::sqrt(l.x * l.x + l.y * l.y), a = std::atan2(l.y, l.x); float zc = -0.012f * r * r + 0.55f * std::cos(2 * a) * (r / 12) * (r / 12) * 2.0f; float R = 12.2f + 1.1f * std::sin(a * 5 + 1) + 0.7f * std::sin(a * 13); if (a > 0.7f && a < 1.25f) R -= 4.5f; float d = std::max(std::fabs(l.z - zc) - 0.42f, r - R); return d * 0.8f; });
  m.cyl(ht(0, 0, -0.5f), ht(-0.3f, 0, 5.2f), 5.7f, 4.3f, 1.2f).k(1.2f).bumpy(0.3f, 0.4f); m.group(); m.use(SACK); m.tor(ht(0, 0, 1.0f), ht.dir(V3(0, 0, 1)), 5.4f, 0.7f);
  m.weakPoint("brasa", ch(3.5f, 0, -2.2f), 4.2f); m.weakPoint("cabeza", hd(0, 0, 1), 6.0f);
}
int main(int c, char** v) { Config cf; cf.name = "peon"; cf.ppu = 2; for (auto s : {"w0", "w1", "w2", "w3", "a0", "a1", "a2", "p"}) cf.frames.push_back({s, 5}); for (auto s : {"d0", "d1", "d2", "d3", "d4", "d5"}) cf.frames.push_back({s, 1}); return runMain(c, v, cf, build); }
