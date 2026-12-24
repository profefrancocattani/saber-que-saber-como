// Escenografia del ingenio y del monte: tambor, barril, bolsas, faroles, fogon, carro, hierros, huesos.
// Cada cuadro es un sprite con su nombre completo. La segunda parte esta en escena2.cpp.
#include "../escena_util.hpp"
using namespace sc;
using VV = std::vector<V3>;
using VP = std::vector<P2>;

// ---------- tambor de melaza hirviendo ----------
// grieta: puntos (arco horizontal, altura, medio ancho) sobre la chapa
static float crackD(const VV& p, float s, float z) { float d = 1e9; for (size_t i = 0; i + 1 < p.size(); i++) { float ex = p[i + 1].x - p[i].x, ey = p[i + 1].y - p[i].y, t = sat(((s - p[i].x) * ex + (z - p[i].y) * ey) / (ex * ex + ey * ey)); d = std::min(d, hyp(s - p[i].x - ex * t, z - p[i].y - ey * t) - mixf(p[i].z, p[i + 1].z, t)); } return d; }
static void tambor(Model& m, int f) {
  float hot = f ? 1.f : 0.f, wk = f ? 1.75f : 1.15f;
  static const std::vector<VV> CR = {
    {V(-4.4f, 14.6f, .06f), V(-3.0f, 16.0f, .5f), V(-4.4f, 17.8f, .85f), V(-1.8f, 19.2f, 1.05f), V(-3.0f, 21.0f, .7f), V(-1.6f, 22.4f, .08f)}, {V(-1.8f, 19.2f, .6f), V(.8f, 18.1f, .4f), V(2.8f, 19.2f, .05f)},
    {V(5.0f, 33.4f, .3f), V(4.0f, 31.6f, .9f), V(5.6f, 29.7f, .8f), V(4.2f, 27.8f, .5f), V(5.0f, 26.2f, .06f)}, {V(4.0f, 31.6f, .5f), V(1.8f, 30.4f, .06f)},
    {V(3.4f, 3.6f, .08f), V(2.0f, 5.4f, .65f), V(3.8f, 7.2f, .9f), V(2.2f, 9.0f, .55f), V(3.2f, 10.6f, .06f)}, {V(-9.6f, 26.6f, .06f), V(-8.4f, 28.8f, .7f), V(-9.8f, 31.0f, .55f), V(-8.8f, 33.0f, .06f)}, {V(-8.0f, 3.8f, .06f), V(-9.0f, 6.0f, .55f), V(-8.0f, 8.8f, .06f)}, {V(10.2f, 14.8f, .06f), V(9.0f, 17.4f, .6f), V(10.4f, 20.4f, .06f)}};
  auto crk = [=](V3 q) { float s = std::atan2(q.y, q.x) * 11.4f, d = 1e9; for (auto& c : CR) d = std::min(d, crackD(c, s, q.z)); return d; };
  MatFn iron = mIron(hex(0x4a4c58), hex(0x9a4216), .40f), dark = mIron(hex(0x34353f), hex(0x7a3010), .45f);
  auto heat = [=](MatFn g) { return MatFn([=](const Ctx& c) { Surf s = g(c); float d = crk(c.w), ch = sstep(1.9f, .5f, d), k = sstep(.9f, .1f, d) * (.35f + .35f * hot); s.col = mix(s.col, hex(0x2a0c08), ch * .88f); s.col = mix(s.col, hex(0xa02408), k); s.metal *= 1 - ch; s.spec *= 1 - .9f * ch; return s; }); };
  int IRON = m.mat(mGround(heat(iron), 8, .6f));
  // franja de minio con rayas color hueso, saltada por el calor
  int BAND = m.mat(heat([=](const Ctx& c) { float s = std::atan2(c.w.y, c.w.x) * 11.4f, u = fractf((s + c.w.z * .95f) / 7.6f), n = fbm(c.w, .55f, 4) * .5f + .5f, w = fbm(c.w + V3(8), 1.5f, 2) * .5f + .5f; Surf o; o.col = mix(hex(0xb4242a), hex(0xe2d2ac), sstep(.47f, .53f, u) * sstep(1.f, .96f, u)) * (.72f + .4f * n); o.spec = .22f; o.gloss = 14; o.bump = .16f;
    float chip = sstep(.60f, .64f, n * .7f + w * .3f + .10f * sstep(3.f, 0.f, std::min(c.w.z - 13, 23 - c.w.z))); Surf i = iron(c); o.col = mix(o.col, i.col * .8f, chip); o.spec = mixf(o.spec, i.spec, chip); o.gloss = mixf(o.gloss, i.gloss, chip); o.metal = i.metal * chip; o.bump *= 1 - chip; return o; }));
  int HOOP = m.mat(heat(dark)), LAVA = m.mat([=](const Ctx& c) { Surf s; float n = fbm(c.w, .5f, 3); s.col = fire(.50f + .22f * hot - .16f * sstep(-1.2f, 0, crk(c.w) - (wk - 1) * .55f) + .26f * n); s.emit = 1.12f; s.spec = 0; return s; });
  int SKIN = m.mat([=](const Ctx& c) { Surf s; float r = ridge(c.w + V3(0, 0, hot * 2), .30f, 3) * .5f + .5f, n = fbm(c.w, .5f, 3); if (r > .66f - .10f * hot) { s.col = fire(.35f + (r - .60f) * 2.4f + .14f * n + .1f * hot); s.emit = 1.12f; s.spec = 0; } else { s.col = mix(hex(0x240c08), hex(0x7a340c), sat(.5f + n)); s.spec = 1; s.gloss = 40; s.metal = .35f; } return s; });
  int MEL = m.mat(mMelaza(.15f + .2f * hot));
  auto R = [](float z) { float p = sat((z - .8f) / 34.4f) * 3; return 10.9f + 1.0f * std::sqrt(std::max(0.f, std::sin(PI * fractf(std::min(p, 2.999f))))); };
  m.group(); m.use(IRON);
  m.custom(V(0, 0, 18), 22.5f, [=](V3 q) { float r = hyp(q.x, q.y), a = std::atan2(q.y, q.x); float d2 = r - (R(q.z) + .42f * noise(V(std::cos(a) * 1.6f, std::sin(a) * 1.6f, q.z * .1f), 1) + .55f * sat(1 - std::fabs(crk(q)) / 1.5f)); return std::max(d2, std::fabs(q.z - 18) - 17.4f) * .8f; });
  m.use(BAND); m.custom(V(0, 0, 18.2f), 13, [=](V3 q) { return std::max(std::fabs(hyp(q.x, q.y) - 6) - 6.05f - (R(q.z) - 11.6f) - .5f * sat(1 - std::fabs(crk(q)) / 1.5f) - .3f * noise(V(q.x * .14f, q.y * .14f, q.z * .1f), 1), std::fabs(q.z - 18.2f) - 4.6f) * .7f; });
  m.custom(V(0, 0, 18), 24, [=](V3 q) { return std::max(crk(q) - (wk - 1) * .55f, 8.6f - hyp(q.x, q.y)) * .7f; }).sub().mat_(0);
  m.group(); m.use(LAVA); m.cyl(V(0, 0, 2), V(0, 0, 34), 9.9f);
  // aros, reborde y remaches
  for (float z : {1.4f, 12.6f, 24.2f, 35.4f}) { bool rim = z < 2 || z > 35; m.group(); m.use(HOOP); float h = rim ? 1.3f : 1.1f, r = rim ? 12.3f : 12.4f; ringp(m, {M3(), V3()}, VP{{9.6f, z - h}, {r - .5f, z - h}, {r, z - h * .4f}, {r, z + h * .4f}, {r - .5f, z + h}, {9.6f, z + h}}, .2f);
    m.group(); m.use(HOOP); rivets(m, {M3(), V3()}, r + .15f, z, 14, .62f, .22f + z); }
  // melaza que sube y levanta la tapa
  m.group(1.0f); m.use(SKIN); m.ell(V(0, 0, 35.4f), V(10.4f, 10.4f, 3.6f + hot)); static const float B[7][4] = {{7, 5.6f, 37.4f, 2.6f}, {8.6f, .5f, 37.0f, 2.2f}, {5, 8.6f, 38.0f, 2.2f}, {8, -4.6f, 36.4f, 1.9f}, {3, 3, 38.6f, 2.8f}, {9.4f, 3.4f, 36.4f, 1.6f}, {1, 9.8f, 37.4f, 1.7f}};
  for (int i = 0; i < 7; i++) { float g = ((i + f) & 1) ? 1.18f : .82f; m.sph(V(B[i][0], B[i][1], B[i][2] + (g - 1) * 1.4f), B[i][3] * g).k(.7f); }
  { Bone L = {rotX(15 + 4 * hot) * rotY(-5), V(-.6f, -1.6f, 39.4f + .9f * hot)}; m.group(); m.use(HOOP); lathe(m, L, VP{{11.2f, -1.4f}, {12.1f, -1.4f}, {12.3f, .2f}, {11.2f, .8f}, {10.2f, .6f}, {9.4f, 1.5f}, {4, 2.0f}}, .2f); m.use(IRON); rivets(m, L, 11.2f, .6f, 12, .55f, .2f); m.group(); m.use(HOOP); m.tor(L(1.0f, 0, 2.6f), L.dir(V(1, .3f, 0)), 2.1f, .55f); }
  // chorreaduras
  m.group(.6f); m.use(MEL); auto drip = [&](float ang, float z0, float ln, float r) { V3 a = cyli(ang, 12.5f, z0), b = cyli(ang + 2, 12.0f, z0 - ln * .5f), c = cyli(ang + 1, 12.3f, z0 - ln); m.bez(a, b, c, r * 1.15f, r * .7f); m.sph(c - V(-.15f, 0, .2f), r * 1.08f).k(.8f); };
  drip(50, 36.6f, 15 + 1.5f * hot, 1.25f); drip(62, 36.8f, 9, 1.0f); drip(38, 36.4f, 5 + hot, .9f); drip(74, 36.6f, 20 + hot, 1.0f); drip(-18, 36, 7 + hot, 1.0f); drip(-30, 36, 3.5f, .8f); drip(6, 36.2f, 4.5f, .85f);
  m.tor(V(0, 0, 36.3f), V(.1f, .25f, 1), 11.3f, .9f).k(.6f);
  float I = 1.0f + 1.0f * hot; m.light(V(14.5f, -3, 18.5f), V(1, .38f, .08f), 10, I); m.light(V(13.5f, 6.5f, 31), V(1, .38f, .08f), 10, I); m.light(V(14.5f, 4, 6.5f), V(1, .38f, .08f), 9, I); m.light(V(9, 10.5f, 41), V(1, .5f, .12f), 13, I * 1.2f); m.light(V(9.5f, -11.5f, 30), V(1, .38f, .08f), 8, I);
  place(m, .92f);
}

// ---------- barril de madera ----------
static void barril(Model& m) {
  const int N = 17; auto R = [](float z) { float t = (z - 17.5f) / 17.5f; return 9.9f + 3.0f * (1 - t * t); };
  auto stave = [=](const V3& q, float& fr) { float sa = (std::atan2(q.y, q.x) / (2 * PI) + .5f) * N + .3f; fr = std::fabs(fractf(sa) - .5f); return (int)std::floor(sa); };
  auto wood = [=](V3 a, V3 b) { return MatFn([=](const Ctx& c) { float fr; int k = stave(c.w, fr); float h = hash1(k + 40), an = std::atan2(c.w.y, c.w.x) * 11; V3 q(an + k * 9.f, k * 3.7f, c.w.z); float fine = ridge(V(q.x * 1.1f, q.y, q.z * .06f), 1, 3) * .5f + .5f, big = fbm(V(q.x * .1f, q.y, q.z * .05f), 1, 3), kn = sstep(.86f, .95f, ridge(V(q.x * .5f, q.y + 5, q.z * .035f), 1, 2) * .5f + .5f); Surf s;
    s.col = mix(a, b, sat(.75f * fine + .45f * big + (h - .5f) * .5f)) * (.8f + .35f * h) * (1 - .6f * kn); s.col = s.col * (1 - .75f * sstep(.43f, .5f, fr)); s.bump = .22f * fine - .3f * kn; s.spec = .09f; s.gloss = 14; float wet = sstep(3.2f, .4f, std::fabs(an - 2.2f + noise(V(0, 0, c.w.z), .25f)) + .02f * (c.w.z - 4)) * sstep(25, 21, c.w.z); s.col = mix(s.col, hex(0x2a1009), .75f * wet); s.spec += .5f * wet; s.gloss += 24 * wet; return s; }); };
  int W = m.mat(mGround(wood(hex(0x4a2816), hex(0xc08a4c)), 7, .6f)), WD = m.mat(mWood(hex(0x2a1510), hex(0x7c5230), 1, 1.1f, 3)), IR = m.mat(mGround(mIron(hex(0x62656e), hex(0xa0481a), .42f), 7, .5f)), BZ = m.mat(mCopper(hex(0xc89830), hex(0x5a3c10), hex(0x3f8a78), .3f)), MEL = m.mat(mMelaza());
  m.group(); m.use(W); m.custom(V(0, 0, 17.5f), 22, [=](V3 q) { float fr; int k = stave(q, fr); float r = hyp(q.x, q.y), h = hash1(k + 7) - .5f; float d = r - (R(q.z) + h * .5f - .75f * sstep(.40f, .5f, fr)); return std::max(d, std::fabs(q.z - 17.5f) - 17.1f - h * .9f) * .8f; });
  m.use(WD); m.cyl(V(0, 0, 32.4f), V(0, 0, 40), 9.0f).sub(.2f); m.group(); m.box(V(0, 0, 31.6f), V(6.9f, 6.9f, .8f));
  for (float z : {3.6f, 10.6f, 24.4f, 31.4f}) { m.group(); m.use(IR); float a = R(z - 1.25f), b = R(z + 1.25f); ringp(m, {M3(), V3()}, VP{{a - 1.4f, z - 1.25f}, {a + .35f, z - 1.25f}, {b + .35f, z + 1.25f}, {b - 1.4f, z + 1.25f}}, .2f); for (int i = 0; i < 2; i++) m.ell(cyli(-22 + i * 9, R(z) + .7f, z + (i ? .35f : -.35f)), V(.7f, .7f, .7f)); }
  // tapon con melaza y canilla de bronce
  m.group(.5f); m.use(MEL); m.bez(cyli(10, 12.9f, 20.6f), cyli(11, 13.5f, 15), cyli(9, 12.6f, 8.5f), 1.2f, .7f); m.sph(cyli(9, 12.7f, 8.2f), 1.05f).k(.8f); m.bez(cyli(15, 12.8f, 20), cyli(16, 13.2f, 17), cyli(15, 12.9f, 14.5f), .8f, .6f).k(.6f); m.group(); m.use(WD); m.cyl(cyli(10, 11.5f, 21.4f), cyli(10, 14.6f, 21.4f), 1.7f, 1.4f, .3f);
  { V3 p = cyli(-30, 11.4f, 6.8f), d = cyli(-30, 1, 0); m.group(.3f); m.use(BZ); m.cyl(p, p + d * 5.6f, 1.0f, .9f, .2f); m.cyl(p + d * .9f, p + d * 1.8f, 1.7f, 1.7f, .2f); m.cyl(p + d * 4.2f - V(0, 0, 2.4f), p + d * 4.2f + V(0, 0, 1.9f), .95f, 1.05f, .2f); m.cap(p + d * 4.2f + V(0, 0, 3.0f) - V(d.y, -d.x, 0) * 1.9f, p + d * 4.2f + V(0, 0, 3.0f) + V(d.y, -d.x, 0) * 1.9f, .6f); m.cap(p + d * 4.2f + V(0, 0, 1.5f), p + d * 4.2f + V(0, 0, 3), .55f); m.group(); m.use(MEL); m.ell(p + d * 4.2f - V(0, 0, 3.2f), V(.6f, .6f, 1.1f)); }
}

// ---------- pila de bolsas de azucar ----------
static void sack(Model& m, Bone b, V3 h, float seed, bool logo, V3 tint) {
  MatFn base = mGround(mBurlap(tint, hex(0x4a3020), b, 2.3f, .45f, seed), 6, .55f);
  int MT = m.mat([=](const Ctx& c) { Surf s = base(c); V3 l = b.r.inv(c.w - b.o); float ed = std::max(std::fabs(l.x) / h.x, std::fabs(l.y) / h.y); if (std::fabs(l.z) < .55f && ed > .8f) s.col = s.col * (.55f + .5f * sstep(-.2f, .3f, std::sin((l.x + l.y) * 3.2f)));  // costura
    if (logo && l.z > 0) { float k = emblem(l.y / 6.4f, (-l.x - .6f) / 6.4f, .05f) * .9f * sstep(.30f, .46f, fbm(c.w, .8f, 3) * .5f + .60f); s.col = mix(s.col, hex(0x25388a), k); } return s; });
  m.group(.4f); m.use(MT); float hz = h.z, w = std::min(h.x, h.y) * .92f, S = std::min(hz, w);
  m.custom(b.o, len(h) + .8f, [=](V3 q) { V3 l = b.r.inv(q - b.o); l.z += .06f * hz * noise(V(l.x * .16f + seed, l.y * .16f, seed), 1) * 4; float rr = 3.4f, ax = std::fabs(l.x) - h.x + rr, ay = std::fabs(l.y) - h.y + rr, d2 = hyp(std::max(ax, 0.f), std::max(ay, 0.f)) + std::min(std::max(ax, ay), 0.f) - rr; float e = std::max(0.f, 1 + d2 / w);
    float d = (hyp(e, l.z / hz) - 1) * S; float wr = ridge(V(l.x * .28f + seed * 3, l.y * .28f, l.z * .12f), 1, 2); return (d - .38f * wr * e * e - .25f * noise(l + V3(seed * 5), .3f)) * .72f; });
  Rng R((int)(seed * 100) + 5); for (int i = 0; i < 4; i++) { float sx = (i & 1) ? 1.f : -1.f, sy = (i & 2) ? 1.f : -1.f; V3 p = b(sx * (h.x - 1.5f), sy * (h.y - 1.5f), 0); m.cone(p, p + b.dir(V(sx * R.r(1.2f, 2.0f), sy * R.r(1.6f, 2.4f), R.r(-.4f, .9f))), 1.15f, .55f).k(1.0f); }
}
static void bolsas(Model& m) {
  V3 T1 = hex(0xc2a878), T2 = hex(0xae9062), T3 = hex(0xd2bc90), T4 = hex(0x9c8054); auto bn = [](V3 o, float z, float x, float y) { return Bone{rotZ(z) * rotX(x) * rotY(y), o}; };
  sack(m, bn(V(-2, -12.6f, 4.6f), 4, 0, 2), V(8.5f, 12.2f, 5.0f), .1f, false, T2); sack(m, bn(V(-2, 11.6f, 4.7f), -6, 0, 0), V(8.5f, 12.4f, 5.0f), .2f, false, T1);
  sack(m, bn(V(-3, -8.4f, 13.2f), -5, 3, 4), V(8, 12, 4.8f), .3f, false, T3); sack(m, bn(V(-3, 13.6f, 13.4f), 12, -2, 2), V(8, 11, 4.7f), .4f, false, T4); sack(m, bn(V(-4, 2.4f, 21.6f), 8, -5, 5), V(7.6f, 12, 4.7f), .5f, false, T2);
  sack(m, bn(V(9.0f, 12.6f, 10.4f), 6, 7, 72), V(10.2f, 8.4f, 4.4f), .6f, true, T3);  // parada adelante, con el sello del ingenio
  // bolsa rota: azucar derramada
  int SUG = m.mat(mGround([](const Ctx& c) { Surf s; float n = fbm(c.w, 1.5f, 2) * .5f + .5f, g = fbm(c.w, .28f, 3) * .5f + .5f; s.col = mix(hex(0x9a8878), hex(0xf0e2c0), sat(n * .75f + g * .55f - .1f)); s.bump = .30f * n; s.spec = .2f; s.gloss = 30; return s; }, 3, .3f, hex(0x4a3a40)));
  int HOLE = m.mat(mPlain(hex(0x1c0e0c), 0));
  m.group(.3f); m.use(HOLE); m.ell(V(6.4f, -12.6f, 5.6f), V(.9f, 3.0f, 1.9f), rotX(12)); m.group(1.0f); m.use(SUG); m.ell(V(6.6f, -13.2f, 1.2f), V(4.4f, 6.2f, 4.0f), rotY(24)).bumpy(.5f, .35f); m.ell(V(9.2f, -13.8f, .2f), V(5.4f, 8.6f, 2.0f)).k(2.4f).bumpy(.5f, .4f); m.ell(V(6, -9.6f, 5.0f), V(1.4f, 1.2f, 1.5f)).k(1.5f); Rng R(4); for (int i = 0; i < 9; i++) m.sph(V(R.r(9, 14), R.r(-25, -3), .3f), R.r(.35f, .7f));
  place(m, 1, V(-3, 1, 0));
}

// ---------- canias ----------
static MatFn mCane(V3 a, V3 b, float L, float off) { return [=](const Ctx& c) { float z = c.l.z + off, u = fractf(z / L), k = std::floor(z / L), n = fbm(V(c.l.x * .8f + off, c.l.y * .8f, c.l.z * .12f), 1, 3) * .5f + .5f, h = hash3((int)k, (int)(off * 10), 3); Surf s; s.col = mix(a, b, sat(n * 1.2f - .25f + (u - .4f) * .5f + (h - .5f) * .4f)); float d = std::min(u, 1 - u) * L; s.col = mix(s.col, hex(0x3a2018), sstep(.42f, .18f, d) * .9f); s.col = mix(s.col, hex(0xd8d6b4), sstep(.9f, .5f, std::fabs(u * L - .95f) + .3f) * .32f); s.spec = .16f; s.gloss = 20; s.bump = .05f * n; return s; }; }
static void cane(Model& m, V3 a, V3 b, float r, float L, float off, int mt) { m.use(mt); m.cone(a, b, r, r * .92f).disp(.22f, [=](V3 l) { float u = fractf((l.z + off) / L), d = std::min(u, 1 - u) * L; return d < .5f ? 1 - d * 2 : -.25f * std::sin(PI * u); }); }
static void atado(Model& m) {
  V3 C[5][2] = {{hex(0x5c6a24), hex(0xc4c254)}, {hex(0x8a6a28), hex(0xe2bc62)}, {hex(0x5a3044), hex(0xb07a72)}, {hex(0x6c7a2a), hex(0xd6d07a)}, {hex(0x7a4a26), hex(0xcf9a50)}}; Rng R(11);
  int CUT = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.w, 2.0f, 2) * .5f + .5f; s.col = mix(hex(0xb88a44), hex(0xffe4a4), n); s.bump = .2f * n; s.spec = .15f; return s; }), ROPE = m.mat([](const Ctx& c) { Surf s; float a = std::atan2(c.l.y, c.l.x), n = std::sin(a * 2 + c.w.z * 3.2f + c.w.x * 2.4f); s.col = mix(hex(0x4a3018), hex(0xc09a58), n * .5f + .5f); s.bump = .2f * n; return s; });
  Bone B = {rotZ(50) * rotY(1.5f), V(0, 0, 7.6f)}; int k = 0;  // eje del atado = x local
  for (int row = -3; row <= 3; row++) for (int col = -3; col <= 3; col++) { float y = (col + (row & 1) * .5f) * 2.9f, z = row * 2.5f; if (hyp(y, z) > 8.2f || z < -6.4f) continue; k++; float o1 = R.r(-3.5f, 3.5f), o2 = R.r(-4, 4), j = R.r(-.6f, .6f), j2 = R.r(-1.2f, 1.2f), sp = 1.12f; V3 a = B(-26 + o1, y * sp + j2, z * sp + j), c = B(0, y * .9f, z * .92f), b = B(25 + o2, y * sp + j, z * sp + j2 * .6f); a.z = std::max(a.z, 1.4f); b.z = std::max(b.z, 1.4f); int q = R.i(5); float L = R.r(5.6f, 7.4f), off = R.r(0, 6); int M1 = m.mat(mGround(mCane(C[q][0], C[q][1], L, off), 6, .6f)); float r = R.r(1.25f, 1.55f); m.group(); cane(m, a, c, r, L, off, M1); cane(m, c, b, r, L, off + len(c - a), M1); m.group(); m.use(CUT); V3 e = norm(b - c), e0 = norm(a - c); m.cyl(b + e * (r * .55f), b + e * (r * 1.15f), r * .9f, r * .86f, .1f); m.cyl(a + e0 * (r * .55f), a + e0 * (r * 1.15f), r * .9f, r * .86f, .1f); }
  // ataduras de hoja torcida
  for (float x : {-10.5f, 9.5f}) { m.group(); m.use(ROPE); Bone t = B.at(V(x, 0, 0)); VV p; for (int i = 0; i < 12; i++) { float a = i / 12.f * 2 * PI; p.push_back(t(std::sin(a * 2) * .3f, std::cos(a) * 9.3f, std::max(std::sin(a) * 8.9f, -7.0f))); } tube(m, p, .95f, .95f, 0, true); tube(m, {t(1.5f, -8.0f, 3.5f), t(3.5f, -9.6f, 6.2f), t(4.5f, -11.0f, 3.0f), t(5.0f, -11.5f, -2.0f)}, .75f, .4f); tube(m, {t(1.5f, -8.0f, 3.5f), t(-.5f, -10.2f, 5.8f), t(-2, -11.6f, 2.4f)}, .7f, .4f); m.ell(t(.4f, -8.6f, 3.6f), V(1.5f, 1.4f, 1.5f)); }
  // hojas secas
  for (int i = 0; i < 9; i++) { float x = R.r(-24, 24), s = R.u() < .5f ? -1.f : 1.f, a0 = R.r(-.3f, 1.2f); Leaf L; L.a = B(x, std::cos(a0) * -8.5f, std::sin(a0) * 8.0f); L.b = L.a + B.dir(V(s * R.r(4, 7), R.r(-3.5f, -1), R.r(1, 5))); L.c = L.a + B.dir(V(s * R.r(9, 15), R.r(-7, -2), R.r(-6, 0))); L.c.z = std::max(L.c.z, .4f); L.w = R.r(1.0f, 1.6f); int M1 = m.mat(mLeaf(L, hex(0x5a4420), hex(0xc8b060), hex(0x8f6630), .5f, i)); m.group(); m.use(M1); leaf(m, L); }
}

// ---------- faroles ----------
// farol de querosen colgado del punto b (z hacia abajo). fl = 0..1 potencia del cuadro
static void farol(Model& m, Bone b, float fl, bool hat) {
  int BZ = m.mat(mCopper(hex(0xc08c34), hex(0x57340f), hex(0x3f8a78), .26f, 46)), IR = m.mat(mIron(hex(0x5a5c66), hex(0x9a4418), .35f)), W = m.mat(mPlain(hex(0x241a18), .3f, 20)), WG = m.mat([](const Ctx&) { Surf s; s.col = hex(0x8a1c08); s.emit = 1; s.spec = 0; return s; });
  V3 g = b(0, 0, -11.0f); float hh = 4.4f + 1.6f * fl; int GL = m.mat(mGlow(b(0, 0, -13.2f), .95f + .2f * fl, hh, fl, fl > .5f ? .3f : -.5f));
  m.group(); m.use(IR); m.bez(b(0, -4.7f, -8), b(0, -5.2f, -.4f), b(0, 0, -.1f), .42f, .42f); m.bez(b(0, 4.7f, -8), b(0, 5.2f, -.4f), b(0, 0, -.1f), .42f, .42f);
  m.group(.2f); m.use(BZ); lathe(m, b, VP{{4.3f, -7.0f}, {4.4f, -6.5f}, {2.5f, -5.3f}, {2.5f, -4.4f}, {3.1f, -4.2f}, {1.2f, -2.8f}, {.5f, -2.5f}}, .15f); m.use(W); rivets(m, b, 2.55f, -4.85f, 8, .42f);
  if (hat) { int EN = m.mat([=](const Ctx& c) { Surf s; V3 l = b.r.inv(c.w - b.o); float n = fbm(c.w, .5f, 4) * .5f + .5f, r = hyp(l.x, l.y); bool under = dot(c.n, b.dir(V(0, 0, 1))) < -.05f; s.col = under ? hex(0xf0dcb0) : mix(hex(0x1e5a56), hex(0x3f9488), n); float chip = sstep(.62f, .68f, n + .22f * sstep(8.4f, 9.6f, r)); s.col = mix(s.col, hex(0x3a1c14), chip); s.spec = .7f * (1 - chip); s.gloss = 40; return s; }); m.group(); m.use(EN); ringp(m, b, VP{{2.0f, -5.4f}, {2.0f, -4.9f}, {9.6f, -8.2f}, {9.8f, -8.9f}, {9.2f, -8.8f}}, .2f); }
  m.group(); m.use(GL); m.ell(g, V(3.35f, 3.35f, 4.3f), b.r);
  m.group(); m.use(WG); m.tor(b(0, 0, -11.0f), b.dir(V(0, 0, 1)), 3.5f, .26f); for (float a : {-52.f, 52.f, 0.f}) { if (a == 0) continue; V3 d = cyli(a, 1, 0); m.bez(b(d * 2.5f + V(0, 0, -6.8f)), b(d * 5.2f + V(0, 0, -11)), b(d * 2.5f + V(0, 0, -15.2f)), .24f, .24f); }
  m.group(); m.use(BZ); for (float s : {-1.f, 1.f}) { m.cap(b(0, s * 4.7f, -6.6f), b(0, s * 4.7f, -16), .62f); m.sph(b(0, s * 4.7f, -7.6f), .85f); }
  m.group(.2f); lathe(m, b, VP{{3.4f, -19.0f}, {4.6f, -18.7f}, {5.0f, -17.8f}, {4.7f, -16.4f}, {3.4f, -15.7f}, {2.7f, -15.5f}, {2.6f, -14.7f}, {3.0f, -14.5f}, {2.4f, -14.2f}}, .15f); m.cyl(b(3.2f, 2.0f, -16.2f), b(3.6f, 2.3f, -14.9f), .8f, .7f, .1f);
  float I = 1.5f + .9f * fl; m.light(b(0, 0, -11), V(1, .55f, .16f), 17, I); m.light(b(6, 0, -14), V(1, .55f, .16f), 9, .5f * I); m.light(b(5, 0, -6), V(1, .55f, .16f), 8, .6f * I);
}
static void farolPie(Model& m, int f) {
  float fl = f ? 0.25f : 1.f; int IR = m.mat(mGround(mIron(hex(0x565864), hex(0x9a4418), .38f), 8, .5f)), ST = m.mat(mGround(mStone(hex(0x3c3844), hex(0x8a8486), hex(0x18121a)), 5, .5f)), RAG = m.mat(mCloth(hex(0x8a2a2c), hex(0x2a1012), 2.4f, .5f));
  // muela vieja de base
  m.group(); m.use(ST); lathe(m, {rotZ(20), V()}, VP{{8.2f, 0}, {8.6f, 1.0f}, {8.4f, 3.0f}, {7.6f, 3.8f}, {2.6f, 4.2f}}, .3f).bumpy(.35f, .5f); m.group(.4f); m.use(IR); m.cyl(V(0, 0, 3.6f), V(0, 0, 6.2f), 2.3f, 1.6f, .3f); m.cone(V(0, 0, 4), V(0, -.6f, 46), 1.15f, .95f).bumpy(.12f, .5f); m.tor(V(0, -.2f, 17), V(0, 0, 1), 1.2f, .55f); m.tor(V(0, -.4f, 33), V(0, 0, 1), 1.1f, .5f);
  tube(m, {V(0, -.6f, 45), V(0, -1.0f, 55), V(0, 3.4f, 57.8f), V(0, 8.6f, 56), V(0, 9.2f, 50.5f), V(0, 6.6f, 50.6f)}, .95f, .6f, .3f); tube(m, {V(0, -.6f, 40), V(0, 4.6f, 41.5f), V(0, 5.2f, 47.0f), V(0, 1.6f, 49.4f), V(0, 1.4f, 46.4f), V(0, 3.0f, 45.8f)}, .7f, .42f, .2f);
  m.group(.5f); m.use(RAG); m.tor(V(0, -.4f, 37.4f), V(.2f, .1f, 1), 1.1f, .75f); m.bez(V(1.2f, -1, 37), V(2, -3.6f, 35), V(1.6f, -4.0f, 29.5f), .9f, .5f).bumpy(.2f, .7f); m.bez(V(1.2f, -.6f, 37), V(2.2f, -1.6f, 34), V(2, -2.6f, 31), .8f, .4f).bumpy(.2f, .7f);
  Bone b = {rotX(f ? 3.f : -2.f), V(0, 8.0f, 50.2f)}; farol(m, b, fl, false); place(m, .955f, V(0, -2, 0));
}
static void farolColg(Model& m, int f) {
  float fl = f ? 0.25f : 1.f, sw = f ? 2.2f : -1.6f; int IR = m.mat(mIron(hex(0x62646e), hex(0x9a4418), .38f)); Bone t = {rotX(sw), V()};
  m.group(); m.use(IR); m.cyl(V(0, 0, 0), V(0, 0, -1.0f), 2.8f, 2.4f, .2f); m.tor(V(0, 0, -2.0f), V(1, .3f, 0), 1.1f, .42f); chainPath(m, [=](float u) { return t(0, 0, -2.6f - u * 12.2f); }, 1.0f, .82f, .33f, 20);
  farol(m, t.at(V(0, 0, -14.9f)), fl, true);
}

// ---------- antorcha clavada ----------
static void antorcha(Model& m, int f) {
  float ph = f * PI / 2, k = .85f + .15f * std::sin(ph + 1); int WD = m.mat(mGround(mWood(hex(0x2e1812), hex(0x9a6a3c), 2, 1.3f, 2), 6, .5f)), ST = m.mat(mGround(mStone(hex(0x4a4248), hex(0x9a8c88), hex(0x1c1418)), 4, .5f)), TAR = m.mat(mCoal(hex(0x1c1210), .5f, .34f, .75f)), RAG = m.mat(mCloth(hex(0x6a4a30), hex(0x160c0c), 2.2f, .8f)), WR = m.mat(mIron(hex(0x7a7c86), hex(0xa04a18), .3f));
  m.group(.3f); m.use(WD); tube(m, {V(0, .8f, -1), V(0, -.9f, 12), V(0, .5f, 24), V(0, 0, 35)}, 1.55f, 1.25f, .2f); m.cone(V(.4f, -.2f, 14), V(1.4f, 2.6f, 16.4f), .7f, .45f).k(.5f); m.cone(V(0, .3f, 24), V(.6f, -2.1f, 25.6f), .6f, .4f).k(.4f);
  { int LF = m.mat(mFiber(hex(0x5a3c1c), hex(0xd0a858), 1.6f, .1f, .2f)); m.group(.3f); m.use(LF); for (int i = 0; i < 3; i++) m.tor(V(0, .3f, 19.2f + i * 1.1f), V(.1f, .15f * (i - 1), 1), 1.5f, .55f); m.bez(V(1.2f, .8f, 19.6f), V(2.0f, 3.0f, 18.6f), V(1.8f, 3.6f, 13.4f), .7f, .2f); m.bez(V(1.2f, .4f, 19.4f), V(2.4f, 1.6f, 17), V(2.0f, 1.4f, 12.4f), .6f, .2f); m.bez(V(1.2f, -.4f, 20.6f), V(2.0f, -2.6f, 20.4f), V(1.6f, -3.0f, 16.4f), .6f, .2f); }
  Rng R(3); for (int i = 0; i < 7; i++) { float a = i * 52.f + R.r(-10, 10), rr = R.r(1.5f, 2.5f); m.group(); m.use(ST); V3 p = cyli(a, 3.4f, rr * .4f); p.x *= .8f; rock(m, p, V(rr, rr * 1.15f, rr * .85f), i + 1); }
  m.group(.5f); m.use(RAG); m.ell(V(0, 0, 33.2f), V(2.5f, 2.6f, 3.0f)).bumpy(.35f, .5f); m.use(TAR); m.ell(V(0, 0, 36.8f), V(3.0f, 3.2f, 3.2f)).k(1).bumpy(.6f, .45f); m.group(); m.use(WR); for (int i = 0; i < 3; i++) m.tor(V(0, 0, 31.6f + i * 1.7f), V(.1f, .22f * (i - 1), 1), 2.2f + .28f * i, .34f); m.bez(V(1.2f, 2.2f, 32), V(1.8f, 4.0f, 31), V(1.6f, 3.6f, 28.6f), .3f, .2f);
  flame(m, V(.8f, 0, 35.6f), 8.6f, 16.5f, ph, 6, 21, 1.0f, 2); m.light(V(5, 0, 38), V(1, .48f, .12f), 24, 2.0f * k); m.light(V(6, 0, 26), V(1, .42f, .10f), 20, .8f * k); place(m, .94f);
}

// ---------- fogon con pava ----------
static void fogon(Model& m, int f, bool on) {
  float ph = f * PI / 2, k = on ? .88f + .12f * std::sin(ph + .8f) : 0; int ST = m.mat(mGround(mStone(hex(0x443c44), hex(0xa09490), hex(0x1a1218)), 3, .5f)), WD = m.mat(mWood(hex(0x2e1812), hex(0x94643a), 2, 1.2f, 5)), LOG = m.mat(mWood(hex(0x24120e), hex(0x7a4e2c), 2, 1.1f, 9)), ASH = m.mat(mNoise(hex(0x4a4248), hex(0xb0a49c), .6f, .3f, .03f)), IR = m.mat(mIron(hex(0x50525c), hex(0x8a3c16), .35f));
  int CO = m.mat(on ? mCoal(hex(0x1a0e0c), .42f, .55f, .8f) : mCoal(hex(0x231a1c), .42f, .0f, 0)), END = m.mat(mNoise(hex(0x8a5c30), hex(0xe0b070), 1.4f, .2f));
  Rng R(12); m.group(1); m.use(ASH); m.ell(V(0, 0, 0), V(9, 10.5f, 1.5f)).bumpy(.5f, .4f);
  for (int i = 0; i < 11; i++) { float a = i * 360.f / 11 + R.r(-7, 7); float rr = R.r(2.2f, 3.1f); m.group(); m.use(ST); V3 p = cyli(a, 1, rr * .55f); p.x *= 9.8f; p.y *= 12.4f; rock(m, p, V(rr, rr * 1.2f, rr * .92f), i + 3); }
  // lenios cruzados con la punta quemada
  static const float L[5][5] = {{-66, 15.2f, 2.6f, 4.8f, 1.95f}, {60, 14.6f, 2.8f, 5.0f, 1.85f}, {-14, 11.0f, 2.6f, 5.0f, 1.7f}, {118, 13.5f, 2.6f, 5.4f, 1.7f}, {-122, 13.6f, 2.8f, 5.8f, 1.7f}}; for (auto& l : L) { V3 a = cyli(l[0], l[1], l[2] + .6f), b = cyli(l[0] + 180, 1.6f, l[3]), c = mix(a, b, .56f); m.group(.4f); m.use(LOG); m.cone(a, c, l[4], l[4] * .95f).bumpy(.3f, .5f); m.use(CO); m.cone(c, b, l[4], l[4] * .6f).k(.4f).bumpy(.5f, .5f); m.group(); m.use(END); V3 d = norm(a - c); m.cyl(a + d * (l[4] * .5f), a + d * (l[4] * 1.12f), l[4] * .86f, l[4] * .8f, .15f); }
  m.group(1); m.use(CO); for (int i = 0; i < 9; i++) { V3 p = cyli(R.r(0, 360), R.r(1, 5.4f), 1.5f); m.sph(p, R.r(.9f, 1.7f)).bumpy(.4f, .6f); }
  // horquetas y travesanio
  for (float s : {-1.f, 1.f}) { m.group(.4f); m.use(WD); tube(m, {V(-1, s * 16.6f, -1), V(-.6f, s * 15.6f, 9), V(-1, s * 16.0f, 17), V(-1, s * 15.6f, 21.8f)}, 1.25f, 1.05f); m.bez(V(-1, s * 15.8f, 20.4f), V(-1, s * 16.8f, 23), V(-1, s * 18.4f, 26.6f), .95f, .65f).k(.6f); m.bez(V(-1, s * 15.8f, 20.4f), V(-1, s * 14.6f, 23), V(-1, s * 14.2f, 26.8f), .9f, .65f).k(.6f); }
  m.group(); m.use(WD); tube(m, {V(-1, -20.0f, 24.2f), V(-1, -7, 23.4f), V(-1, 7, 24.4f), V(-1, 19.6f, 23.8f)}, 1.0f, .85f); m.group(); m.use(IR); m.tor(V(-1, .4f, 23.9f), V(0, 1, .1f), 1.35f, .36f); m.tor(V(-1, 1.4f, 23.9f), V(0, 1, -.1f), 1.35f, .32f); m.cap(V(.3f, .6f, 23.2f), V(.3f, .3f, 20.6f), .34f);
  // pava enlozada, ahumada abajo
  { V3 o(.6f, .2f, 10.2f); int EN = m.mat([=](const Ctx& c) { Surf s; float z = c.w.z - o.z, n = fbm(c.w, .55f, 4) * .5f + .5f; s.col = mix(hex(0x2b4a8a), hex(0x5c80c4), n); s.col = mix(s.col, hex(0xe8dcc0), sstep(.42f, .28f, std::fabs(z - 3.3f)) * .7f); float so = sstep(4.0f, .2f, z + 1.6f * (n - .5f)); s.col = mix(s.col, hex(0x120c10), so * .92f); float ch = sstep(.70f, .74f, n); s.col = mix(s.col, hex(0x241210), ch); s.spec = .85f * (1 - so) * (1 - ch) + .1f; s.gloss = 40; return s; });
    m.group(.35f); m.use(EN); lathe(m, {M3(), o}, VP{{4.6f, 0}, {5.6f, .8f}, {5.7f, 2.4f}, {4.6f, 5.0f}, {3.0f, 6.3f}, {2.7f, 6.6f}, {2.9f, 6.9f}, {1.4f, 7.8f}, {.5f, 8.0f}}, .15f); m.sph(o + V(0, 0, 8.5f), .75f); tube(m, {o + V(.5f, -4.6f, 2.0f), o + V(.8f, -7.4f, 2.8f), o + V(1, -7.4f, 6.0f), o + V(1.1f, -9.2f, 7.4f)}, 1.25f, .62f, .5f); m.group(); m.use(IR); tube(m, {o + V(0, -3.6f, 5.6f), o + V(0, -4.4f, 9.4f), o + V(0, 0, 11.6f), o + V(0, 4.4f, 9.4f), o + V(0, 3.6f, 5.6f)}, .42f, .42f); }
  // mate y bombilla sobre una piedra chata
  { V3 p(9.6f, 9.4f, 3.0f); int MA = m.mat([=](const Ctx& c) { Surf s; float n = fbm(c.w, .8f, 3) * .5f + .5f; s.col = mix(hex(0x5a2a14), hex(0xb8743a), n); s.spec = .5f; s.gloss = 30; s.bump = .1f * n; return s; }), AL = m.mat(mPlain(hex(0xc8ccd0), 1.0f, 40)), YE = m.mat(mNoise(hex(0x40501c), hex(0x9aa040), 1.8f, .2f)); m.group(); m.use(ST); m.ell(p - V(0, 0, 1.6f), V(3.6f, 4.2f, 1.7f)).bumpy(.4f, .35f); m.group(); m.use(MA); m.ell(p + V(0, 0, 1.9f), V(1.95f, 2.05f, 2.1f)); m.group(); m.use(AL); m.tor(p + V(0, 0, 3.6f), V(0, 0, 1), 1.25f, .36f); m.use(YE); m.group(); m.ell(p + V(0, 0, 3.7f), V(1.1f, 1.1f, .4f)); m.group(); m.use(AL); tube(m, {p + V(0, .3f, 3.4f), p + V(.2f, 1.2f, 6.2f), p + V(.3f, 2.8f, 7.4f)}, .38f, .34f); }
  if (on) { flame(m, V(-2.4f, .4f, 2.4f), 16, 18.8f, ph, 7, 5, .92f, 0, 2.0f); flame(m, V(3.4f, -3.4f, 3.0f), 6.4f, 8.6f, ph + 1.8f, 4, 8, 1.05f, 0); flame(m, V(3.6f, 3.6f, 2.8f), 6.0f, 7.4f, ph + 3.6f, 4, 15, 1.05f, 0);
    m.light(V(6, 0, 6), V(1, .46f, .12f), 24, 2.1f * k); m.light(V(0, 0, 9), V(1, .46f, .12f), 26, 1.6f * k); m.light(V(7, 0, 17), V(1, .5f, .15f), 16, .6f * k); }
  place(m, .92f, V(-1, 0, 0));
}

// ---------- poste con alambre de puas ----------
static void poste(Model& m) {
  int WD = m.mat(mGround(mStain(mWood(hex(0x3a2820), hex(0xa88a68), 2, .9f, 4), hex(0x4a4a3c), .13f, .5f), 9, .6f)), CUT = m.mat(mNoise(hex(0x7a5a3c), hex(0xd2b080), 1.2f, .25f)), WR = m.mat(mIron(hex(0x8a8e98), hex(0xb0521c), .42f, 40, .7f)), DI = m.mat(mGround(mStone(hex(0x3a2820), hex(0x7a5c44), hex(0x1c100c)), 3, .4f)), RAG = m.mat(mCloth(hex(0xb8a888), hex(0x3a2420), 2.4f, .55f));
  auto cx = [](float z) { return V(0, 1.1f * std::sin(z * .06f) - .02f * z + .6f, z); };
  m.group(.5f); m.use(WD); m.custom(V(0, 0, 35), 39, [=](V3 q) { V3 c = cx(q.z); float a = std::atan2(q.y - c.y, q.x), r = hyp(q.x, q.y - c.y); float R = 4.0f - .016f * q.z + .55f * std::sin(a * 3 + q.z * .035f) + .35f * std::sin(a * 7 - q.z * .05f + 1) + .9f * sstep(6, 0, q.z); R -= .7f * sstep(.72f, .95f, ridge(V(std::cos(a) * 1.7f, std::sin(a) * 1.7f, q.z * .045f), 1, 2) * .5f + .5f); float top = 70 + .55f * (q.y - c.y) - .3f * q.x; return std::max(std::max(r - R, q.z - top), -1 - q.z) * .72f; });
  m.cone(cx(47) + V(1.5f, 2, 0), cx(50) + V(3.2f, 5.4f, 2.4f), 1.7f, 1.3f).k(1.6f); m.use(CUT); m.group(); m.cyl(cx(50) + V(3.2f, 5.4f, 2.4f), cx(50) + V(3.5f, 6.3f, 3.0f), 1.45f, 1.35f, .1f);
  m.group(1); m.use(DI); m.ell(V(0, 0, -.2f), V(8, 8.6f, 2.2f)).bumpy(.6f, .4f); Rng R(5); for (int i = 0; i < 6; i++) { m.group(); rock(m, cyli(R.r(-90, 90), R.r(5, 7.4f), .8f), V(R.r(.8f, 1.5f), R.r(.9f, 1.7f), R.r(.7f, 1.1f)), i); }
  // vueltas de alambre con puas
  auto coil = [&](float z, float dz, float turns, float r, float gr) { m.group(); m.use(WR); VV p; int n = (int)(turns * 8); for (int i = 0; i <= n; i++) { float a = i / 8.f * 2 * PI; V3 c = cx(z + dz * i / n); p.push_back(c + V(std::cos(a) * r, std::sin(a) * r, .5f * std::sin(a * 2.3f + z))); } tube(m, p, gr, gr); m.group(); for (int i = 1; i < n; i += 3) { V3 q = p[i], d = norm(p[i + 1] - p[i - 1]), o = norm(q - cx(q.z)); if (o.x < -.3f) continue; V3 u = norm(o + V(0, 0, .8f)), v = norm(o - V(0, 0, .9f)); m.cone(q - u * .3f, q + u * 1.5f, .3f, .14f); m.cone(q - v * .3f, q + v * 1.5f, .3f, .14f); m.tor(q, d, .42f, .22f); } return p; };
  coil(59, -3.4f, 3, 4.3f, .36f); coil(37, 2.6f, 2, 4.6f, .36f); coil(17.5f, 1.6f, 2, 4.9f, .36f);
  // puntas sueltas que se abren a los costados
  auto loose = [&](VV p, float r) { m.group(); m.use(WR); tube(m, p, r, r * .8f); m.group(); for (size_t i = 1; i + 1 < p.size(); i++) { V3 q = mix(mix(p[i - 1], p[i], .5f), p[i], .5f); q = p[i] * .5f + (p[i - 1] + p[i + 1]) * .25f; V3 d = norm(p[i + 1] - p[i - 1]), u = norm(cross(d, V(1, 0, 0))), v = norm(u + V(.6f, 0, 0) + d * .5f), w2 = norm(V(.6f, 0, 0) - u + d * .4f); m.cone(q - v * 1.2f, q + v * 1.3f, .2f, .2f); m.cone(q - w2 * 1.2f, q + w2 * 1.3f, .2f, .2f); m.tor(q, d, .42f, .24f); } };
  loose({cx(58) + V(1, 4.2f, 0), cx(58) + V(2, 10, 1.5f), cx(58) + V(3, 13.5f, -3.5f), cx(58) + V(3, 10.6f, -8), cx(58) + V(2.4f, 7.2f, -5.4f), cx(58) + V(2.4f, 8.4f, -2.8f)}, .36f);
  loose({cx(38) + V(1, -4.4f, 0), cx(38) + V(2, -9.6f, .8f), cx(38) + V(2.4f, -13.4f, -3), cx(38) + V(3, -13.0f, -9), cx(38) + V(3, -9.4f, -10.6f)}, .36f);
  loose({cx(18) + V(1, 4.8f, 0), cx(18) + V(2, 9.4f, -.6f), cx(18) + V(2.4f, 12.8f, -5.4f), cx(18) + V(2.6f, 12.0f, -11.6f)}, .36f);
  // jiron de camisa enganchado
  V3 h = cx(38) + V(2.2f, -9.6f, .3f); m.group(.3f); m.use(RAG); m.custom(h + V(0, .4f, -5), 8.5f, [=](V3 q) { V3 l = q - h; float z = -l.z, w = 3.0f - .10f * z + .5f * std::sin(z * .9f), c0 = .35f * z * .25f, y = l.y - c0; float end = 9.0f + 2.2f * std::sin(l.y * 2.1f + 1) + 1.2f * std::sin(l.y * 4.7f); float x = l.x - .8f * std::sin(l.y * 1.7f + z * .35f) - .10f * z; return std::max(std::max(std::fabs(y) - w, std::fabs(x) - .32f), std::max(z - end, -z - .3f)) * .55f; });
  place(m, 1, V(-1, 0, 0));
}

// ---------- poste con lampara ----------
static void posteLuz(Model& m, int f) {
  float fl = f ? 0.2f : 1.f; int WD = m.mat(mGround(mStain(mWood(hex(0x2e1e18), hex(0x8e6c4c), 2, .8f, 7), hex(0x2a2224), .1f, .5f), 12, .6f)), IR = m.mat(mIron(hex(0x565864), hex(0x9a4418), .36f)), CE = m.mat(mPlain(hex(0xd8d2c0), .9f, 40)), WR = m.mat(mPlain(hex(0x1c1a22), .3f, 20)), ST = m.mat(mGround(mStone(hex(0x3c3844), hex(0x8a8486), hex(0x18121a)), 5, .5f));
  auto cx = [](float z) { return V(0, -5 + .45f * std::sin(z * .05f), z); };
  m.group(.4f); m.use(WD); m.custom(V(0, -5, 58), 61, [=](V3 q) { V3 c = cx(q.z); float a = std::atan2(q.y - c.y, q.x), r = hyp(q.x, q.y - c.y); float R = 3.5f - .012f * q.z + .22f * std::sin(a * 5 + q.z * .02f) + .5f * sstep(8, 0, q.z); R -= .55f * sstep(.76f, .95f, ridge(V(std::cos(a) * 1.5f, std::sin(a) * 1.5f, q.z * .03f + 4), 1, 2) * .5f + .5f); return std::max(std::max(r - R, q.z - 116.5f + .8f * std::fabs(q.y - c.y)), -1 - q.z) * .75f; });
  Rng R(8); for (int i = 0; i < 8; i++) { m.group(); m.use(ST); float rr = R.r(1.4f, 2.4f); V3 p = cx(0) + cyli(i * 45.f + R.r(-9, 9), 4.8f, rr * .35f); rock(m, p, V(rr, rr * 1.2f, rr * .8f), i); }
  // zunchos, peldanios y cruceta con aisladores
  m.group(); m.use(IR); for (float z : {86.f, 97.5f, 24.f}) { V3 c = cx(z); ringp(m, {M3(), V(c.x, c.y, 0)}, VP{{1.8f, z - 1}, {3.2f, z - 1}, {3.2f, z + 1}, {1.8f, z + 1}}, .25f); } for (int i = 0; i < 5; i++) { float z = 40 + i * 8.6f, s = (i & 1) ? 1.f : -1.f; V3 c = cx(z); m.group(); m.cap(c + V(1.6f, s * 2, 0), c + V(2.4f, s * 6.0f, 0), .5f); m.cap(c + V(2.4f, s * 6.0f, 0), c + V(2.4f, s * 6.0f, 1.4f), .5f); }
  m.group(); m.use(WD); m.box(cx(110) + V(1.8f, 0, 0), V(1.0f, 11.5f, 1.3f), rotX(-2), .25f).bumpy(.2f, .5f); for (float y : {-9.5f, 9.5f}) { V3 p = cx(110) + V(1.8f, y, 1.2f); m.group(); m.use(IR); m.cap(p, p + V(0, 0, 2.6f), .45f); m.group(); m.use(CE); lathe(m, {M3(), p + V(0, 0, 1.8f)}, VP{{1.5f, 0}, {1.6f, .5f}, {1.0f, .9f}, {1.4f, 1.5f}, {1.3f, 2.1f}, {.8f, 2.6f}, {.9f, 3.0f}, {.4f, 3.4f}}, .15f); }
  m.group(); m.use(WR); tube(m, {cx(110) + V(1.8f, 9.5f, 4.0f), cx(110) + V(2, 11.5f, -1), cx(106) + V(3, 6, -4), cx(100) + V(2.8f, 2, -1)}, .36f, .36f); tube(m, {cx(110) + V(1.8f, -9.5f, 4.0f), cx(110) + V(2, -8, -4), cx(104) + V(3, -2.4f, -4), cx(98) + V(3, -.6f, 0)}, .36f, .36f); tube(m, {cx(98) + V(3, 0, 0), cx(80) + V(3.2f, .8f, 0), cx(60) + V(3.2f, -.4f, 0), cx(30) + V(3.5f, .3f, 0)}, .34f, .34f);
  // brazo de hierro con voluta y pantalla enlozada
  m.group(.3f); m.use(IR); V3 A = cx(97.5f), L(1.5f, 11.0f, 96.0f); tube(m, {A + V(1, 1, 0), A + V(1.2f, 6, 7.5f), V(1.5f, 10.8f, 106.5f), L + V(0, 0, 3)}, .95f, .75f); tube(m, {cx(86) + V(1, 1, 0), cx(86) + V(1.4f, 8, 1), cx(92) + V(1.4f, 10.0f, 4), cx(96) + V(1.4f, 6.4f, 5.6f), cx(94) + V(1.4f, 5.0f, 3.4f), cx(93) + V(1.4f, 7.2f, 2.2f)}, .75f, .42f);
  Bone b = {rotY(-38) * rotX(-3), L}; int EN = m.mat([=](const Ctx& c) { Surf s; V3 l = b.r.inv(c.w - b.o); float n = fbm(c.w, .4f, 4) * .5f + .5f, r = hyp(l.x, l.y); bool under = dot(c.n, b.dir(V(0, 0, 1))) < .02f && r < 9.6f; if (under) { s.col = fire(.40f + .34f * fl - .030f * r + .05f * n); s.emit = 1.1f; s.spec = 0; return s; } s.col = mix(hex(0x1c3a34), hex(0x3f8274), n); float chip = sstep(.62f, .68f, n + .25f * sstep(8.6f, 10.4f, r)); s.col = mix(s.col, hex(0x4a2014), chip); s.spec = .8f * (1 - chip); s.gloss = 44; return s; });
  m.group(.2f); m.use(IR); lathe(m, b, VP{{2.2f, 0}, {2.2f, 2.4f}, {1.3f, 3.4f}, {1.0f, 4.2f}}, .2f); m.group(); m.use(EN); ringp(m, b, VP{{1.9f, .2f}, {2.0f, .9f}, {5.4f, -.8f}, {10.2f, -3.6f}, {10.4f, -4.4f}, {9.8f, -4.3f}, {5.0f, -1.6f}}, .22f);
  int BU = m.mat([=](const Ctx& c) { Surf s; float f = sat(dot(c.n, V(.985f, 0, .17f))); s.col = fire(.62f + .4f * fl * f + .1f * f); s.emit = 1.15f; s.spec = 0; return s; }); m.group(); m.use(BU); m.ell(b(0, 0, -3.4f), V(2.5f, 2.5f, 3.2f));
  // polilla que ronda la luz
  { int MO = m.mat(mPlain(hex(0x2a0f0c), 0)); V3 p = b(8, f ? 6.0f : -5.4f, f ? -8.8f : -7.4f); m.group(); m.use(MO); float w = f ? -34.f : 32.f; for (float s : {-1.f, 1.f}) { m.ell(p + V(0, s * 1.15f, f ? -.35f : .5f), V(.35f, 1.25f, .62f), rotX(s * w)); } m.cap(p + V(.1f, 0, -.7f), p + V(.1f, 0, .5f), .42f); }
  float I = .7f + 1.6f * fl; m.light(b(4, 0, -7), V(1, .72f, .34f), 26, I); m.light(b(4, -9, -8), V(1, .72f, .34f), 20, .9f * I); m.light(cx(80) + V(9, 5, 0), V(1, .7f, .3f), 26, .7f * I);
}

// ---------- hierros que cuelgan ----------
static void gancho(Model& m) {
  int IR = m.mat(mIron(hex(0x5e606a), hex(0xa04a1a), .42f)), WO = m.mat(mIron(hex(0x8e929c), hex(0x9a4a1e), .2f, 50)), DK = m.mat(mIron(hex(0x3c3d48), hex(0x7e3414), .4f)), MEL = m.mat(mMelaza()), RD = m.mat(mStain([](const Ctx& c) { Surf s; float n = fbm(c.w, .6f, 4) * .5f + .5f; s.col = mix(hex(0x7a1a1c), hex(0xc03a34), n); float ch = sstep(.60f, .66f, n); s.col = mix(s.col, hex(0x3a2422), ch); s.spec = .3f; s.gloss = 18; return s; }, hex(0x2a1414), .2f, .6f));
  m.group(); m.use(DK); m.cyl(V(0, 0, 0), V(0, 0, -1.4f), 3.6f, 3.2f, .3f); m.tor(V(0, 0, -2.8f), V(.4f, 1, 0), 1.8f, .62f); m.use(IR); int n = chainPath(m, [](float u) { return V(0, .5f * std::sin(u * 3), -4.0f - u * 25.5f); }, 1.75f, 1.45f, .62f, 25); (void)n;
  // motoncito de hierro pintado de rojo, con roldana
  Bone b = {rotZ(-24), V(0, 0, -34.4f)}; m.group(.4f); m.use(RD); for (float s : {-1.f, 1.f}) m.cyl(b(s * 1.5f, 0, 0), b(s * 2.5f, 0, 0), 4.6f, 4.3f, .3f); m.box(b(0, 0, 4.2f), V(2.3f, 1.8f, 1.6f), b.r, .5f).k(.6f); m.box(b(0, 0, -4.2f), V(2.3f, 2.0f, 1.6f), b.r, .5f).k(.6f); m.group(); m.use(WO); m.cyl(b(-1.2f, 0, 0), b(1.2f, 0, 0), 3.9f, 3.9f, .3f); m.cyl(b(-3.1f, 0, 0), b(3.1f, 0, 0), 1.25f, 1.25f, .25f); m.group(); m.use(DK); for (int i = 0; i < 4; i++) m.sph(b(2.6f, std::cos(i * PI / 2 + .8f) * 3.0f, std::sin(i * PI / 2 + .8f) * 3.0f), .62f);
  // gancho forjado
  m.group(.5f); m.use(IR); m.cyl(V(0, 0, -39.4f), V(0, 0, -41.8f), 2.1f, 1.7f, .4f); m.cone(V(0, 0, -41), V(0, -.4f, -45.5f), 1.45f, 1.7f); VV p = {V(0, -.4f, -45), V(0, -3.6f, -47.5f), V(0, -6.6f, -51.8f), V(0, -4.4f, -57.6f), V(0, 1.6f, -58.8f), V(0, 6.6f, -55.0f), V(0, 6.8f, -50.0f)}; for (int i = 0; i + 2 < (int)p.size(); i++) { V3 a = i ? mix(p[i], p[i + 1], .5f) : p[0], c = i + 3 == (int)p.size() ? p.back() : mix(p[i + 1], p[i + 2], .5f); static const float r[6] = {1.7f, 2.0f, 2.5f, 2.3f, 1.4f, .35f}; if (i == 2 || i == 3) m.use(WO); else m.use(IR); m.bez(a, p[i + 1], c, r[i], r[i + 1]).k(.4f); }
  m.group(.4f); m.use(MEL); m.bez(V(1.8f, -4.0f, -55), V(2.4f, -1.4f, -57.5f), V(2.0f, 1.0f, -59.6f), .7f, 1.2f); m.cone(V(1.0f, .2f, -59.6f), V(.8f, .3f, -62.4f), 1.1f, .35f).k(.7f); m.sph(V(.8f, .3f, -62.8f), .62f).k(.4f); m.bez(V(1.6f, 3.4f, -57.6f), V(1.8f, 3.8f, -58.6f), V(1.2f, 3.8f, -60.2f), .7f, .35f).k(.5f);
  place(m, .95f);
}
static void cadena(Model& m) {
  int IR = m.mat(mIron(hex(0x666874), hex(0xa04a1a), .44f)), WO = m.mat(mIron(hex(0x9a9ea8), hex(0x9a4a1e), .22f, 50)), DK = m.mat(mIron(hex(0x3c3d48), hex(0x7e3414), .4f)), FUR = m.mat(mFiber(hex(0x07060a), hex(0x2c2834), 1.4f, .1f, .2f));
  m.group(); m.use(DK); m.cyl(V(0, 0, 0), V(0, 0, -1.4f), 3.4f, 3.0f, .3f); m.tor(V(0, .2f, -2.6f), V(1, .5f, 0), 1.8f, .6f); m.use(IR); chainPath(m, [](float u) { return V(0, .9f * std::sin(u * 4.2f), -3.6f - u * 51.5f); }, 1.75f, 1.45f, .62f, 30);
  m.use(DK); chainPath(m, [](float u) { return V(-1.4f, 1.6f + 3.6f * std::sin(u * 2.6f), -3.4f - u * 32); }, 1.35f, 1.1f, .46f, 60); m.group(); m.use(WO); m.tor(V(-1.4f, 3.6f, -37.4f), V(1, .4f, 0), 2.0f, .55f);
  // collar abierto a la fuerza: de aca se solto algo grande
  Bone b = {rotZ(14) * rotY(76) * rotX(4), V(0, -.7f, -63.0f)}; m.group(); m.use(IR); m.custom(b.o, 9.4f, [=](V3 q) { V3 l = b.r.inv(q - b.o); float a = std::atan2(l.y, l.x), r = hyp(l.x, l.y); float open = std::fabs(a + .35f); float R = 7.0f + .9f * sstep(1.2f, .3f, open); float d = std::max(std::fabs(r - R) - .62f, std::fabs(l.z) - 1.75f); return std::max(d, (.34f - open) * 6.0f) * .85f; });
  m.use(DK); for (int i = 0; i < 7; i++) { float a = .60f + i * .73f; m.group(); m.sph(b(std::cos(a) * 7.75f, std::sin(a) * 7.75f, 0), .72f); }  // remaches lejos del corte
  for (int i = 0; i < 6; i++) { float a = .96f + i * .73f; m.group(); m.use(WO); m.cone(b(std::cos(a) * 7.4f, std::sin(a) * 7.4f, 0), b(std::cos(a) * 10.0f, std::sin(a) * 10.0f, 0), .85f, .16f); }
  m.group(.3f); m.use(FUR); Rng R(6); for (int i = 0; i < 8; i++) { float a = R.r(2.4f, 4.4f); V3 p = b(std::cos(a) * 6.6f, std::sin(a) * 6.6f, R.r(-1, 1)); m.cone(p, p + V(R.r(.2f, 1), R.r(-.8f, .8f), R.r(-3.4f, -1.6f)), .5f, .1f); }
  m.group(); m.use(IR); m.tor(V(0, -.6f, -55.2f), V(1, 0, .1f), 1.7f, .62f); place(m, .98f);
}

// ---------- engranajes apilados ----------
static void engranajes(Model& m) {
  int IR = m.mat(mGround(mIron(hex(0x5c5e6a), hex(0xa04a1a), .40f), 7, .5f)), DK = m.mat(mGround(mIron(hex(0x40424e), hex(0x86381a), .46f), 7, .5f)), BZ = m.mat(mGround(mCopper(hex(0xc89434), hex(0x5a3a10), hex(0x3f8a78), .34f), 6, .4f)), WO = m.mat(mIron(hex(0x9296a0), hex(0x9a4a1e), .22f, 50)), GR = m.mat(mPlain(hex(0x0c0a10), .9f, 40));
  // acostado abajo, otro encima
  Bone a = {rotX(-2), V(-4, .5f, 3.0f)}; m.group(); m.use(DK); gear(m, a, 17.0f, 28, 2.0f, 2.4f, 3.0f, 6.0f, 3.2f, 5, 1.8f); m.group(); rivets(m, a, 14.6f, 2.5f, 10, .7f);
  Bone b = {rotZ(12) * rotX(3) * rotY(-2), V(-6, -5.0f, 8.0f)}; m.group(); m.use(IR); gear(m, b, 10.6f, 18, 2.0f, 2.2f, 2.0f, 4.4f, 2.4f, 0, 0); m.group(.3f); m.use(DK); m.cyl(b(0, 0, 1), b(0, 0, 4.6f), 4.2f, 3.8f, .3f);
  // el grande, parado y apoyado
  Bone c = {rotZ(16) * rotY(74), V(3.4f, 3.6f, 16.2f)}; m.group(); m.use(IR); gear(m, c, 13.8f, 22, 2.3f, 2.0f, 2.4f, 5.0f, 2.8f, 5, 1.5f); m.group(); m.use(DK); rivets(m, c, 12.4f, 2.1f, 10, .65f, .3f); m.use(WO); m.cyl(c(0, 0, -7), c(0, 0, 4.6f), 2.2f, 2.2f, .3f); m.group(); m.use(DK); m.box(c(0, 2.2f, 3.6f), V(.7f, .7f, 1.4f), c.r, .1f);
  // pinion de bronce adelante y corona chica arriba
  Bone d = {rotZ(-34) * rotY(58), V(10.6f, -11.2f, 6.2f)}; m.group(); m.use(BZ); gear(m, d, 5.0f, 12, 1.7f, 1.7f, 1.5f, 2.8f, 1.4f, 0, 0); m.group(); m.use(WO); m.tor(d(0, 0, 2.0f), d.dir(V(0, 0, 1)), 2.4f, .34f);
  Bone e = {rotZ(30) * rotX(12) * rotY(16), V(-5, -9.0f, 15.4f)}; m.group(); m.use(DK); gear(m, e, 6.4f, 14, 1.7f, 1.6f, 1.7f, 3.4f, 1.8f, 0, 0); m.group(); m.use(BZ); m.cyl(e(0, 0, .5f), e(0, 0, 3.4f), 2.6f, 2.3f, .3f);
  // grasa que chorrea
  m.group(.5f); m.use(GR); m.bez(c(2, 3.4f, 2.1f), c(6, 3.8f, 2.6f), c(10, 3.0f, 2.2f), .8f, .45f); m.bez(c(3, -2, 2.1f), c(7, -2.4f, 2.6f), c(9, -2.2f, 2.2f), .7f, .4f);
  place(m, .98f, V(-4, 0, 0));
}

// ---------- huesos de animal ----------
static void huesos(Model& m) {
  int BO = m.mat(mGround(mStain(mBone(hex(0xe6d8b4), hex(0x7a5c44)), hex(0x6a4a34), .16f, .55f), 4, .55f)), DK = m.mat(mPlain(hex(0x180c0c), 0)), HO = m.mat([](const Ctx& c) { Surf s; float n = ridge(V(c.l.x, c.l.y, c.l.z * 1.4f), 1, 2) * .5f + .5f; s.col = mix(mix(hex(0x8a7458), hex(0x2c2222), sat(c.t * 1.25f)), hex(0xb8a078), .25f * n); s.bump = .2f * n; s.spec = .35f; s.gloss = 24; return s; }), DI = m.mat(mGround(mStone(hex(0x3a2820), hex(0x6e523c), hex(0x1c100c)), 3, .4f));
  m.group(1); m.use(DI); m.ell(V(-2, 1, -.4f), V(9.5f, 16, 1.7f)).bumpy(.6f, .35f);
  // craneo de vaca, tres cuartos, hocico al piso
  Bone s = {rotZ(-20) * rotX(-7) * rotY(38), V(3.0f, -7.0f, 8.2f)}; m.group(.8f); m.use(BO); m.ell(s(-3.0f, 0, .4f), V(4.6f, 4.4f, 3.9f), s.r); m.cone(s(-1, 0, .3f), s(9.6f, 0, -1.0f), 3.6f, 2.0f).k(2.2f); m.ell(s(10.0f, 0, -1.0f), V(2.2f, 2.5f, 1.7f), s.r).k(1.2f); for (float y : {-1.f, 1.f}) { m.ell(s(-.4f, y * 3.9f, 1.0f), V(2.3f, 1.3f, 2.0f), s.r).k(1.0f); m.cone(s(1.6f, y * 3.2f, -.6f), s(6, y * 2.3f, -1.4f), 1.1f, .7f).k(1); m.cone(s(-5.0f, y * 2.8f, 2.4f), s(-5.4f, y * 5.4f, 2.6f), 1.7f, 1.4f).k(1); }
  for (float y : {-1.f, 1.f}) { m.ell(s(.9f, y * 4.3f, .9f), V(2.15f, 1.9f, 1.9f), s.r).sub(.3f).mat_(0); m.ell(s(9.9f, y * 1.1f, .4f), V(1.9f, .7f, 1.0f), s.r).sub(.2f).mat_(0); } 
  m.group(); m.use(DK); for (float y : {-1.f, 1.f}) { m.ell(s(.8f, y * 3.0f, .6f), V(1.8f, 1.3f, 1.6f), s.r); m.ell(s(9.8f, y * 1.0f, -.4f), V(1.5f, .5f, .8f), s.r); }
  m.group(.3f); m.use(HO); for (float y : {-1.f, 1.f}) tube(m, {s(-5.3f, y * 5.0f, 2.6f), s(-6.4f, y * 9.4f, 3.0f), s(-4.6f, y * 12.6f, 5.6f), s(-1.6f, y * 12.8f, 9.6f)}, 1.5f, .3f);
  m.group(); m.use(BO); for (int i = 0; i < 4; i++) for (float y : {-1.f, 1.f}) m.box(s(4.0f + i * 1.3f, y * (2.5f - i * .22f), -3.0f + i * .1f), V(.55f, .45f, .7f), s.r, .2f);
  // costillar sobre el lomo: arcos que suben a los dos lados
  { Bone r = {rotZ(38), V(-3.5f, 9.0f, .8f)}; for (int i = 0; i < 6; i++) { float x = -8.5f + i * 3.4f, h = 13.4f - .42f * sq(i - 2.4f), w = 6.6f - .30f * sq(i - 2.4f); for (float y : {-1.f, 1.f}) { if (i == 4 && y > 0) h *= .55f; m.group(); m.use(BO); tube(m, {r(x, 0, .6f), r(x - .2f, y * w * 1.05f, .8f), r(x - .8f, y * w * 1.25f, h * .55f), r(x - 1.6f, y * w * .80f, h * .92f), r(x - 2.2f, y * w * .22f, h)}, 1.05f, .5f); } } m.group(.4f); for (int i = 0; i < 9; i++) { V3 p = r(-11 + i * 2.7f, 0, .9f); m.ell(p, V(1.35f, 1.5f, 1.3f), r.r); m.cone(p, p + V(0, 0, 1.9f), .7f, .4f).k(.4f); } }
  // huesos largos cruzados y sueltos
  auto lb = [&](V3 a, V3 b, float r) { V3 d = norm(b - a), q = norm(cross(d, V(0, 0, 1))); m.group(.6f); m.use(BO); m.cone(a, b, r, r * .9f); for (int i = 0; i < 2; i++) { V3 e = i ? b : a; m.sph(e + q * r * .95f, r * 1.35f).k(.7f); m.sph(e - q * r * .95f, r * 1.3f).k(.7f); } };
  lb(V(9.5f, 4.6f, 1.5f), V(6.4f, 17.6f, 1.6f), 1.05f); lb(V(11.0f, 14.0f, 1.4f), V(8.0f, 7.0f, 3.2f), .95f); lb(V(9.6f, -14.0f, 1.1f), V(6.8f, -18.4f, 1.2f), .8f); m.group(.4f); m.use(BO); m.ell(V(9.4f, 1.0f, 1.0f), V(1.5f, 1.4f, 1.1f)); m.cone(V(9.4f, 1, 1), V(10.0f, 2.9f, 2.2f), .6f, .4f).k(.4f); m.cone(V(9.4f, 1, 1), V(10.2f, -.8f, 2.0f), .6f, .4f).k(.4f);
  place(m, .92f, V(-3, 0, 0));
}

// ---------- carro caniero volcado ----------
static void rueda(Model& m, Bone b, float R, int WD, int IR, bool rota) {
  m.group(); m.use(WD); auto gap = [=](V3 q) { V3 l = b.r.inv(q - b.o); float a = std::atan2(l.y, l.x); return (std::fabs(a - 2.2f) - .42f) * R * .7f; };
  Prim& a = ringp(m, b, VP{{R - 2.7f, -1.25f}, {R - .6f, -1.25f}, {R - .6f, 1.25f}, {R - 2.7f, 1.25f}}, .15f); (void)a; if (rota) m.custom(b.o, R + 2, gap).sub().mat_(0);
  m.group(); m.use(IR); ringp(m, b, VP{{R - .7f, -1.5f}, {R, -1.5f}, {R, 1.5f}, {R - .7f, 1.5f}}, .12f); rivets(m, b, R, 0, 12, .5f, .2f); if (rota) m.custom(b.o, R + 2, gap).sub().mat_(0);
  for (int i = 0; i < 12; i++) { float t = i * 2 * PI / 12 + .1f; V3 d(std::cos(t), std::sin(t), 0); bool br = rota && (i == 4 || i == 5); if (rota && i == 3) continue; m.group(); m.use(WD); m.cone(b(d * 2.2f), b(d * (br ? R * .52f : R - 2.0f) + V(0, 0, br ? .8f : 0)), 1.0f, br ? .45f : .8f); }
  m.group(.2f); m.use(WD); lathe(m, b, VP{{2.2f, -4.2f}, {2.9f, -2.4f}, {3.3f, 0}, {2.9f, 2.4f}, {2.2f, 4.2f}}, .2f); m.group(); m.use(IR); for (float z : {-3.0f, 3.0f}) m.tor(b(0, 0, z), b.dir(V(0, 0, 1)), 2.6f, .5f); m.cyl(b(0, 0, 3.6f), b(0, 0, 5.0f), 1.5f, 1.2f, .2f);
}
static void carro(Model& m) {
  int WA = m.mat(mGround(mStain(mWood(hex(0x3a2418), hex(0xa87a4c), 0, 1.0f, 1), hex(0x4a3a30), .1f, .5f), 6, .5f)), WB = m.mat(mGround(mStain(mWood(hex(0x33201a), hex(0x8e6844), 0, 1.0f, 5), hex(0x3c3030), .1f, .5f), 6, .5f)), WZ = m.mat(mGround(mWood(hex(0x33201a), hex(0x9a7248), 2, 1.0f, 2), 6, .5f)), WR = m.mat(mGround(mStain(mWood(hex(0x3c1a14), hex(0x9a4a34), 2, 1.1f, 3), hex(0x4a2c22), .16f, .6f), 6, .5f)), IR = m.mat(mGround(mIron(hex(0x5a5c66), hex(0x9a4418), .45f), 6, .4f)), LE = m.mat(mLeather(hex(0x4a2a1a), hex(0x241410)));
  const float PH = 64, cs = std::cos(rad(PH)), sn = std::sin(rad(PH)); (void)cs; (void)sn; Bone b = {rotZ(0) * rotX(PH) * rotY(-3), V(-8, 18.5f, 3.6f)};
  Rng R(9); auto T = [&]() { return R.u() < .5f ? WA : WB; };
  // piso de tablas, largueros y eje
  for (int i = 0; i < 6; i++) { float y = -8.6f + i * 3.45f; if (i == 2) { m.group(); m.use(T()); m.box(b(-9, y, 17), V(13, 1.6f, .6f), b.r, .15f).bumpy(.15f, .3f); continue; } m.group(); m.use(T()); m.box(b(R.r(-.8f, .8f), y, 17 + R.r(-.15f, .15f)), V(22.5f, 1.62f, .6f), b.r * rotX(R.r(-2, 2)), .15f).bumpy(.15f, .3f); }
  m.group(); m.use(WB); for (float y : {-6.4f, 6.4f}) m.box(b(2, y, 15.2f), V(25, 1.15f, 1.3f), b.r, .2f); for (float x : {-16.f, 0.f, 15.f}) m.box(b(x, 0, 15.4f), V(1.3f, 9.6f, 1.1f), b.r, .2f); m.box(b(0, 0, 13.6f), V(1.6f, 10.6f, 1.5f), b.r, .25f); m.group(); m.use(IR); m.cyl(b(0, -13, 13.6f), b(0, 16, 13.6f), 1.15f, 1.15f, .2f); for (float y : {-6.4f, 6.4f}) m.box(b(0, y, 14.0f), V(2.3f, 1.5f, 2.3f), b.r, .2f);
  // barandas con estacas altas
  for (float y : {-10.6f, 10.6f}) { for (int i = 0; i < 3; i++) { m.group(); m.use(T()); float z = 20 + i * 4.6f; if (i == 1 && y > 0) { m.box(b(-8, y, z), V(13.5f, .55f, 1.7f), b.r * rotY(3), .15f).bumpy(.15f, .3f); continue; } m.box(b(R.r(-1, 1), y, z), V(22, .55f, 1.7f), b.r * rotY(R.r(-1.2f, 1.2f)), .15f).bumpy(.15f, .3f); } for (int i = 0; i < 5; i++) { if (i == 3 && y > 0) continue; m.group(); m.use(WZ); float x = -19 + i * 9.5f, h = R.r(38, 42); m.cone(b(x, y * 1.09f, 14.5f), b(x + R.r(-1, 1), y * 1.13f, h), 1.05f, .8f).bumpy(.15f, .4f); } }
  for (float x : {-22.f, 22.f}) for (int i = 0; i < 2; i++) { m.group(); m.use(m.mat(mGround(mWood(hex(0x33201a), hex(0x96704a), 1, 1.0f, 8 + i + x), 6, .5f))); m.box(b(x, 0, 20 + i * 4.6f), V(.55f, 10.4f, 1.7f), b.r, .15f).bumpy(.15f, .3f); }
  // varas con herrajes y un tiro de cuero
  for (float y : {-7.f, 7.f}) { m.group(); m.use(WZ); bool q = y < 0; tube(m, {b(18, y, 15.6f), b(28, y, 15.8f), b(q ? 34 : 40, y * .92f, 17.4f), b(q ? 39 : 50, y * .8f, 19.0f)}, 1.35f, q ? .8f : .95f); m.group(); m.use(IR); m.tor(b(24, y, 15.7f), b.dir(V(1, 0, 0)), 1.5f, .45f); if (!q) { m.tor(b(44, y * .85f, 18.2f), b.dir(V(1, 0, 0)), 1.4f, .45f); m.group(); m.use(LE); V3 p = b(43.4f, y * .85f, 18.2f); tube(m, {p, p + V(1.5f, 2.8f, -4), V(p.x - 2, p.y + 4, .8f), V(p.x - 9, p.y + 5.4f, .7f), V(p.x - 13, p.y + 3, .7f)}, .62f, .5f); } }
  rueda(m, Bone{b.r * rotX(-90), b(0, 15.2f, 13.6f)}, 14.2f, WR, IR, false);
  { V3 n = norm(V(-.16f, .93f, .34f)); rueda(m, Bone{frameZ(n), V(-24.5f, 21.5f, 13.4f)}, 14.2f, WR, IR, true); }
  // canias: unas quedan adentro, el resto se desparrama
  static const uint32_t CC[4][2] = {{0x5c6a24, 0xc4c254}, {0x8a6a28, 0xe2bc62}, {0x5a3044, 0xb07a72}, {0x7a4a26, 0xcf9a50}};
  auto cn = [&](V3 p, V3 q) { int k = R.i(4); float L = R.r(5.6f, 7.4f), of = R.r(0, 6); int mt = m.mat(mGround(mCane(hex(CC[k][0]), hex(CC[k][1]), L, of), 4, .5f)); m.group(); cane(m, p, q, R.r(1.1f, 1.4f), L, of, mt); };
  for (int i = 0; i < 12; i++) { float y = R.r(-9, -1), z = R.r(19.5f, 30), x0 = -22 - R.r(-2, 7), x1 = 22 + R.r(-3, 8); cn(b(x0, y + R.r(-1, 1), z), b(x1, y + R.r(-1, 1), z + R.r(-2, 2))); }
  for (int i = 0; i < 17; i++) { float cx = R.r(-14, 12), cy = -14 - R.r(0, 15), a = R.r(-32, 32), l = R.r(12, 21), lv = (i % 4) * 1.3f; V3 d(std::cos(rad(a)) * l, std::sin(rad(a)) * l, R.r(-.6f, .6f)); V3 c(cx, cy + 8, 1.4f + lv); cn(c - d, c + d); }
  for (int i = 0; i < 10; i++) { Leaf L; float x = R.r(-26, 24), y = R.r(-24, 2), s = R.u() < .5f ? -1.f : 1.f; L.a = V(x, y, 1.2f); L.b = L.a + V(s * 6, R.r(-4, 4), R.r(2, 7)); L.c = L.a + V(s * R.r(10, 16), R.r(-6, 6), .2f); L.w = R.r(.9f, 1.4f); int mt = m.mat(mLeaf(L, hex(0x5a4420), hex(0xc8b060), hex(0x8f6630), .5f, i)); m.group(); m.use(mt); leaf(m, L); }
  place(m, .96f, V(0, 0, 0));
}

static void build(Model& m, const std::string& f, float) {
  int n = f.back() >= '0' && f.back() <= '9' ? f.back() - '0' : 0; auto is = [&](const char* k) { return f.rfind(k, 0) == 0; };
  if (is("o_tambor")) tambor(m, n);
  else if (is("o_barril")) barril(m);
  else if (is("o_bolsas")) bolsas(m);
  else if (is("o_atado")) atado(m);
  else if (is("o_farol_pie")) farolPie(m, n);
  else if (is("o_farol_colg")) farolColg(m, n);
  else if (is("o_antorcha")) antorcha(m, n);
  else if (is("o_fogon_ap")) fogon(m, 0, false);
  else if (is("o_fogon")) fogon(m, n, true);
  else if (is("o_poste_luz")) posteLuz(m, n);
  else if (is("o_poste")) poste(m);
  else if (is("o_gancho")) gancho(m);
  else if (is("o_cadena")) cadena(m);
  else if (is("o_engranajes")) engranajes(m);
  else if (is("o_huesos")) huesos(m);
  else if (is("o_carro")) carro(m);
}
int main(int c, char** v) { Config cf; cf.name = "escena"; cf.ppu = 2; for (auto s : {"o_tambor0", "o_tambor1", "o_barril", "o_bolsas", "o_atado", "o_farol_pie0", "o_farol_pie1", "o_farol_colg0", "o_farol_colg1", "o_antorcha0", "o_antorcha1", "o_antorcha2", "o_antorcha3", "o_fogon0", "o_fogon1", "o_fogon2", "o_fogon3", "o_fogon_ap", "o_poste", "o_poste_luz0", "o_poste_luz1", "o_gancho", "o_cadena", "o_engranajes", "o_huesos"}) cf.frames.push_back({s, 1}); cf.frames.push_back({"o_carro", 5}); return runMain(c, v, cf, build); }
