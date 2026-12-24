// q: dither=0.03 contrast=1.1
// Calcos de pared con volumen: palanca, boton, volante y retrato del patron. Pared en x = 0, relieve hacia +X, origen en el centro.
#include "../escena_util.hpp"
using namespace sc;
using VP = std::vector<P2>;
static const M3 I3;
// marco cuyo eje z sale de la pared: sirve para tornear piezas de frente. En la imagen, y del mundo = derecha
static const M3 OUT = rotY(90);

static MatFn mHierro(float k = .36f) { return mIron(hex(0x565864), hex(0x9a4418), k, 34, .55f); }
static MatFn mBronce(float v = .2f) { return mCopper(hex(0xd8a43c), hex(0x64400f), hex(0x4a9a86), v, 46); }
static void tornillo(Model& m, V3 p, float r, int mt, float ang) { V3 e = V(1, 0, 0); m.group(); m.use(mt); m.ell(p, V(r * .7f, r, r)); m.box(p + e * (r * .7f), V(r * .30f, r * 1.1f, r * .20f), rotX(ang)).sub().mat_(0); }
// vidrio de lamparita: naranja o verde azulado, con el centro claro
static MatFn mFoco(bool on) { return [=](const Ctx& c) { Surf s; float f = sat(dot(c.n, norm(V(1, -.18f, .25f)))); float t = .30f + .66f * std::pow(f, 2.2f); s.col = on ? ghost(t) : fire(t); s.emit = 1.12f; s.spec = 0; return s; }; }
static V3 luzde(bool on) { return on ? V(.16f, 1.0f, .74f) : V(1, .50f, .14f); }

// ---------- palanca de cuchilla en caja de hierro ----------
static void palanca(Model& m, bool on) {
  int IR = m.mat(mHierro(.40f)), IC = m.mat(mIron(hex(0x7a7c88), hex(0xa85020), .30f, 40, .6f)), DK = m.mat(mPlain(hex(0x0c0910), .1f)), CU = m.mat(mCopper(hex(0xe08a4c), hex(0x7a3418), hex(0x5ab09a), .16f, 44)), BZ = m.mat(mBronce(.16f)), RD = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.w, .6f, 4) * .5f + .5f, g = ridge(V(c.w.x * 1.6f, c.w.y * .16f, c.w.z * 1.6f), 1, 2) * .5f + .5f; s.col = mix(hex(0x8a1216), hex(0xe24238), sat(n * .6f + g * .5f)); float ch = sstep(.64f, .70f, n + .10f * g); s.col = mix(s.col, hex(0xa87848), ch); s.spec = .5f * (1 - ch * .8f); s.gloss = 26; s.bump = .05f * g; return s; }), GL = m.mat(mFoco(on));
  // chapa de fondo, caja y reborde
  m.group(); m.use(IR); m.box(V(.4f, 0, -1.0f), V(.7f, 11.6f, 14.0f), I3, .5f).bumpy(.10f, .5f); m.group(); m.box(V(1.6f, 0, -1.6f), V(1.4f, 9.8f, 11.6f), I3, .7f).bumpy(.12f, .5f); m.box(V(3.4f, 0, -1.6f), V(1.4f, 7.6f, 9.6f), I3, .5f).sub().mat_(0);
  m.group(); m.use(DK); m.box(V(1.5f, 0, -1.6f), V(.6f, 7.7f, 9.7f), I3);
  for (float y : {-1.f, 1.f}) for (float z : {-1.f, 1.f}) tornillo(m, V(1.1f, y * 10.4f, -1.0f + z * 12.6f), 1.05f, IC, y * z * 35 + 10);
  // cania de los cables, arriba y abajo
  m.group(); m.use(IR); m.cyl(V(.9f, 0, -14), V(.9f, 0, -16.0f), 1.7f, 1.7f, .1f); m.cyl(V(.9f, 0, -14.2f), V(.9f, 0, -15.0f), 2.3f, 2.3f, .2f);
  // bornes de cobre: dos arriba y dos abajo
  for (float z : {5.2f, -8.4f}) for (float y : {-4.4f, 4.4f}) { m.group(); m.use(CU); m.box(V(2.6f, y - .75f, z), V(1.3f, .32f, 1.5f), I3, .12f); m.box(V(2.6f, y + .75f, z), V(1.3f, .32f, 1.5f), I3, .12f); m.box(V(1.9f, y, z), V(.5f, 1.5f, 1.9f), I3, .15f); }
  // sello del ingenio en una chapita, entre los brazos
  { V3 c(2.1f, 0, -1.6f); int PL = m.mat([=](const Ctx& k) { Surf s = mBronce(.12f)(k); float e = emblem(k.w.y / 2.3f, (k.w.z - c.z) / 2.3f, .12f); s.col = mix(s.col * .55f, hex(0xffe39a), e); s.bump += .25f * e; return s; }); m.group(); m.use(PL); m.cyl(c, c + V(.55f, 0, 0), 3.1f, 3.1f, .15f); }
  // brazos: del eje al mango. Arriba o abajo, un poco separados de la pared
  float a = rad(on ? -57.f : 57.f); V3 P(3.4f, 0, -1.6f), D(std::cos(a) * .62f, 0, std::sin(a)); D = norm(D); float L = 10.6f; V3 H = P + D * L;
  m.group(); m.use(IC); m.cap(P + V(0, -5.8f, 0), P + V(0, 5.8f, 0), .95f); for (float y : {-5.9f, 5.9f}) m.ell(P + V(0, y, 0), V(1.7f, .75f, 1.7f));
  M3 B; B.c = D; B.b = V(0, 1, 0); B.a = cross(B.b, B.c); for (float y : {-4.4f, 4.4f}) { m.group(.2f); m.use(IC); m.box(P + D * (L * .5f) + V(0, y, 0), V(1.0f, .55f, L * .5f + .5f), B, .2f); }
  m.group(); m.use(IC); m.cap(H + V(0, -6.4f, 0), H + V(0, 6.4f, 0), .8f); m.group(); m.use(RD); m.custom(H, 6.2f, [=](V3 q) { V3 l = q - H; float R = 1.75f + .32f * std::cos(l.y * .62f); return std::max(hyp(l.x, l.z) - R, std::fabs(l.y) - 5.3f) * .85f; }); m.group(); m.use(BZ); for (float y : {-5.6f, 5.6f}) m.cyl(H + V(0, y - .4f, 0), H + V(0, y + .4f, 0), 1.75f, 1.75f, .2f);
  // lamparita con jaula de alambre, arriba de la caja
  { V3 c(1.8f, 0, 12.6f); m.group(); m.use(BZ); ringp(m, {OUT, V(0, c.y, c.z)}, VP{{2.5f, .4f}, {3.6f, .4f}, {3.6f, 1.5f}, {2.9f, 2.0f}, {2.5f, 1.8f}}, .12f); m.group(); m.use(GL); m.ell(c + V(.2f, 0, 0), V(2.7f, 2.45f, 2.45f)); float I = 1.7f; m.light(c + V(3.2f, 0, -1.5f), luzde(on), 13, I); m.light(c + V(2.2f, 0, -4.5f), luzde(on), 9, I * .7f); m.light(c + V(1.6f, -4.2f, 0), luzde(on), 7, I * .6f); m.light(c + V(1.6f, 4.2f, 0), luzde(on), 7, I * .6f); }
}

// ---------- boton de bronce ----------
static void boton(Model& m, bool on) {
  int BZ = m.mat(mBronce(.22f)), B2 = m.mat(mCopper(hex(0xf0c258), hex(0x8a6018), hex(0x4a9a86), .08f, 60)), IR = m.mat(mIron(hex(0x6a6c78), hex(0xa85020), .32f, 40, .7f)), DK = m.mat(mPlain(hex(0x0c0910), 0)); Bone o = {OUT, V()};
  // chapa de ocho lados con reborde torneado
  m.group(); m.use(BZ); m.custom(V(.6f, 0, 0), 7.6f, [](V3 q) { float a = std::atan2(q.z, q.y), st = PI / 4; a -= st * std::round(a / st); float r = hyp(q.y, q.z) * std::cos(a); return std::max(r - 6.75f, std::fabs(q.x - .55f) - .55f) * .9f; }); for (int i = 0; i < 4; i++) { float a = rad(45 + i * 90.f); tornillo(m, V(1.2f, std::cos(a) * 5.75f, std::sin(a) * 5.75f), .72f, IR, i * 40.f + 20); }
  m.group(); m.use(BZ); ringp(m, o, VP{{4.05f, .8f}, {5.0f, .8f}, {4.95f, 1.7f}, {4.5f, 2.3f}, {4.05f, 2.2f}}, .14f);
  // canal encendido alrededor del boton
  m.group(); m.use(DK); m.cyl(V(.5f, 0, 0), V(1.15f, 0, 0), 4.2f, 4.2f); { int GL = m.mat([=](const Ctx& c) { Surf s; float n = noise(c.w, .8f) * .08f; s.col = on ? ghost(.62f + n) : fire(.50f + n); s.emit = 1.1f; s.spec = 0; return s; }); m.group(); m.use(GL); ringp(m, o, VP{{3.25f, 1.1f}, {4.1f, 1.1f}, {4.1f, 1.35f}, {3.25f, 1.35f}}, .05f); }
  // cabeza: salida o hundida
  float h = on ? -1.35f : 0; m.group(); m.use(B2); lathe(m, {OUT, V(h, 0, 0)}, VP{{3.2f, .4f}, {3.25f, 2.6f}, {3.0f, 3.2f}, {2.2f, 3.65f}, {1.2f, 3.85f}, {.2f, 3.9f}}, .15f); m.tor(V(h + 3.62f, 0, 0), V(1, 0, 0), 2.35f, .16f).sub(.1f).mat_(0);
  for (float y : {-3.f, 3.f}) m.light(V(3.6f, y, on ? 1.0f : -1.0f), luzde(on), 6, .8f); m.light(V(3.2f, 0, -4.2f), luzde(on), 5, .8f);
}

// ---------- volante de pared ----------
static void volante(Model& m, bool on) {
  int IR = m.mat(mHierro(.42f)), IC = m.mat(mIron(hex(0x7a7c88), hex(0xa85020), .30f, 40, .6f)), BZ = m.mat(mBronce(.18f)), RD = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.w, .55f, 4) * .5f + .5f; s.col = mix(hex(0x8e1418), hex(0xe03c34), n); float ch = sstep(.63f, .68f, n + .12f * fbm(c.w, 1.9f, 2)); s.col = mix(s.col, hex(0x54403c), ch); s.spec = .55f * (1 - ch); s.gloss = 28; return s; }); Bone o = {OUT, V()};
  // brida en la pared, con bulones y prensaestopas
  m.group(); m.use(IR); lathe(m, o, VP{{6.2f, 0}, {6.4f, .4f}, {6.4f, 1.6f}, {6.0f, 2.0f}, {3.4f, 2.1f}, {3.2f, 3.4f}, {2.4f, 3.8f}}, .15f).bumpy(.08f, .6f); m.group(); m.use(IC); for (int i = 0; i < 6; i++) { float a = i * PI / 3 + .26f; V3 p(2.0f, std::cos(a) * 4.9f, std::sin(a) * 4.9f); m.cyl(p, p + V(.9f, 0, 0), .95f, .85f, .15f); m.cyl(p, p + V(1.4f, 0, 0), .5f, .45f, .1f); }
  m.group(); m.use(BZ); m.cyl(V(3, 0, 0), V(7.4f, 0, 0), 1.3f, 1.1f, .15f);
  // volante: aro con muescas para la mano y cinco rayos curvos
  float t0 = rad(on ? 54.f : 18.f), X = 6.0f; m.group(.5f); m.use(RD); m.custom(V(X, 0, 0), 13.2f, [=](V3 q) { float a = std::atan2(q.z, q.y) - t0, r = hyp(q.y, q.z); return hyp(r - 11.5f - .28f * std::cos(a * 20), q.x - X) - 1.22f; });
  for (int i = 0; i < 5; i++) { float a = t0 + i * 2 * PI / 5; auto Q = [&](float r, float da, float x) { return V(x, std::cos(a + da) * r, std::sin(a + da) * r); }; tube(m, {Q(1.6f, -.25f, X - .4f), Q(5.0f, .16f, X - 1.2f), Q(8.2f, .10f, X - .9f), Q(11.2f, 0, X)}, 1.15f, .82f); }
  m.cyl(V(X - 1.4f, 0, 0), V(X + .9f, 0, 0), 2.7f, 2.3f, .4f); m.group(); m.use(BZ); m.custom(V(X + 1.3f, 0, 0), 2.2f, [=](V3 q) { float a = std::atan2(q.z, q.y) - t0, st = PI / 3; a -= st * std::round(a / st); float r = hyp(q.y, q.z) * std::cos(a); return std::max(r - 1.35f, std::fabs(q.x - X - 1.2f) - .7f) * .9f; }); m.group(); m.use(IC); m.sph(V(X + 1.7f, 0, 0), .75f);
  // marca pintada en el aro: delata cuanto giro
  { float a = t0 + PI / 5; m.group(); m.use(m.mat(mPlain(hex(0xf0e2bc), .3f, 20))); m.ell(V(X + .95f, std::cos(a) * 11.5f, std::sin(a) * 11.5f), V(.55f, .85f, .85f)); }
}

// ---------- retrato oval del patron, con la sombra del perro detras ----------
static float ovalo(float y, float z, float A, float B) { float e = hyp(y / A, z / B), g = hyp(y / (A * A), z / (B * B)); return g > 1e-6f ? e * (e - 1) / g : -std::min(A, B); }
static void retrato(Model& m) {
  const float Z0 = -.8f; int GO = m.mat([](const Ctx& c) { Surf s = mCopper(hex(0xe0aa40), hex(0x5e3a0e), hex(0x3a2418), .14f, 50)(c); return s; });
  // marco: media cania con cordon de perlas y filete interior
  m.group(); m.use(GO); m.custom(V(1.1f, 0, Z0), 17.6f, [=](V3 q) { float d = ovalo(q.y, q.z - Z0, 12.35f, 15.3f); return std::max(hyp(d, (q.x - .8f) * .9f) - 1.25f, -q.x) * .7f; });
  m.custom(V(1.9f, 0, Z0), 17.6f, [=](V3 q) { float d = ovalo(q.y, q.z - Z0, 12.3f, 15.25f), a = std::atan2((q.z - Z0) / 15.25f, q.y / 12.3f), st = 2 * PI / 40, u = (a - st * std::round(a / st)) * 13.7f; return (len(V(q.x - 2.05f, u, d)) - .66f) * .7f; }).k(.15f);
  m.group(); m.custom(V(1.2f, 0, Z0), 15.8f, [=](V3 q) { float d = ovalo(q.y, q.z - Z0, 10.85f, 13.8f); return std::max(hyp(d, q.x - 1.2f) - .42f, -q.x) * .7f; });
  // copete: la luna del ingenio entre dos hojas de cania
  { V3 c(2.2f, 0, 15.6f); m.group(); m.use(GO); m.custom(c, 3.2f, [=](V3 q) { V3 l = q - c; float u = l.y / 2.4f, v = l.z / 2.4f; return std::max(std::max(hyp(u, v) - 1, .64f - hyp(u - .44f, v - .10f)) * 2.4f, std::fabs(l.x) - .8f) * .85f; }); for (float s : {-1.f, 1.f}) for (int i = 0; i < 2; i++) { Leaf L; L.a = V(1.8f, s * 1.6f, 14.2f - i * .4f); L.b = V(2.4f, s * (4.2f + i), 17.2f - i * 1.7f); L.c = V(1.6f, s * (7.4f + i * 1.6f), 14.0f - i * 2.2f); L.w = 1.0f; L.th = .4f; L.fold = .2f; L.up = V(1, 0, 0); m.group(); leaf(m, L); } }
  // tela: pared iluminada por una vela, y sobre ella la sombra del perro de perfil, con la boca abierta
  int BG = m.mat([=](const Ctx& c) { Surf s; float y = c.w.y, z = c.w.z, n = fbm(c.w, .30f, 4) * .5f + .5f, w = .30f * noise(c.w, .7f); s.col = mix(hex(0x7a5a2c), hex(0xf0cf86), sat(1.15f - hyp(y - 2.5f, z - 3) * .070f + (n - .5f) * .6f)); auto S = [&](float ax, float az, float bx, float bz, float w0, float w1) { return segT(y, z, ax, az, bx, bz, w0, w1); };
    float d = S(-2.6f, 6.0f, -1.0f, 5.8f, 3.5f, 3.2f); d = smin(d, S(.6f, 5.7f, 7.4f, 4.4f, 2.1f, 1.25f), 1.0f); d = std::min(d, S(8.1f, 5.0f, 8.2f, 4.6f, .7f, .6f)); d = smin(d, S(-.8f, 2.6f, 5.0f, .5f, 1.5f, .65f), .6f);
    d = std::min(d, S(-3.9f, 8.0f, -4.9f, 10.9f, 1.5f, .12f)); d = std::min(d, S(-1.3f, 8.4f, -1.2f, 12.2f, 1.45f, .12f)); d = smin(d, S(-4.6f, 3.4f, -9.0f, -7.0f, 4.2f, 6.4f), 1.6f); for (int i = 0; i < 3; i++) d = std::min(d, S(3.6f + i * 1.5f, 3.4f - i * .3f, 3.7f + i * 1.5f, 2.2f - i * .3f, .5f, .08f));
    s.col = mix(s.col, hex(0x170c14), sstep(.40f, -.30f, d + w)); float ck = sstep(.90f, .97f, ridge(c.w, .34f, 2) * .5f + .5f); s.col = s.col * (1 - .45f * ck); s.spec = .25f; s.gloss = 30; return s; });
  m.group(); m.use(BG); m.custom(V(.6f, 0, Z0), 14.4f, [=](V3 q) { return std::max(ovalo(q.y, q.z - Z0, 11.0f, 13.95f), std::fabs(q.x - .55f) - .5f) * .7f; });
  { int EY = m.mat(mPlain(hex(0xd8602c), .2f, 20)); m.group(); m.use(EY); m.ell(V(1.05f, -.2f, 6.9f), V(.2f, .72f, .42f), rotX(-16)); }
  // busto del patron, aplastado contra la tela y recortado por el ovalo
  int SK = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.w, .9f, 3) * .5f + .5f; s.col = mix(hex(0x8a5236), hex(0xe2b488), n); s.spec = .12f; s.gloss = 10; return s; }), SU = m.mat(mNoise(hex(0x1c1a30), hex(0x3a3a5c), .5f, .1f)), WH = m.mat(mNoise(hex(0xb8a888), hex(0xfff2d8), .8f, .1f)), HR = m.mat(mFiber(hex(0x140c12), hex(0x4a3c40), 2.6f, .2f, .12f, .3f)), TI = m.mat(mPlain(hex(0x8a1a22), .2f, 12)), DK = m.mat(mPlain(hex(0x0e0608), 0)), CH = m.mat(mCopper(hex(0xf0c050), hex(0x8a5c14), hex(0x3a2418), .02f, 50));
  const float K = .40f, E = .80f, OY = -.2f, OZ = -5.6f; auto P = [=](float x, float y, float z) { return V(1.0f + x * K * E, OY + y * E, OZ + z * E); }; auto R = [=](float x, float y, float z) { return V(std::max(.22f, x * K * E), y * E, z * E); };
  m.group(); m.use(SU); m.custom(V(1.4f, 0, -11), 10.5f, [=](V3 q) { float y = (q.y - OY) / E, z = (q.z - OZ) / E, sh = std::sqrt(std::max(0.f, 1 - sq(y / 11.8f))), top = -4.6f - 4.0f * (1 - sh) - .010f * y * y; float d = std::max((z - top) * E, ovalo(q.y, q.z - Z0, 10.6f, 13.5f)); return std::max(d, q.x - 1.1f - 1.5f * sat((top - z) * .4f + .15f)) * .6f; });
  m.group(); m.use(WH); m.custom(P(2.6f, 0, -7.4f), 3.6f, [=](V3 q) { float y = std::fabs(q.y - OY) / E, z = (q.z - OZ) / E + 4.6f; return std::max(std::max(y - .40f * (z + 6.0f), z - .2f) * E, q.x - 2.75f) * .7f; }); m.group(); m.use(TI); m.cone(P(5.6f, 0, -5.8f), P(5.6f, .1f, -9.6f), .60f, .95f); m.ell(P(5.8f, 0, -5.5f), R(1.8f, 1.1f, .9f)); m.group(); m.use(WH); for (float s : {-1.f, 1.f}) m.box(P(5.2f, s * 2.0f, -4.7f), V(.4f, 1.35f, .55f), rotX(s * -26), .12f); m.group(); m.use(CH); chainPath(m, [=](float u) { return P(6.4f, 1.6f + u * 5.4f, -9.6f + 1.8f * u - 4.0f * u * (1 - u)); }, .36f, .36f, .20f, 20);
  // cabeza: papada, pelo aplastado con raya, bigote ancho, cejas bajas
  m.group(.7f); m.use(SK); m.ell(P(1.5f, 0, .9f), R(4.6f, 4.0f, 5.0f)); m.ell(P(2.2f, 0, -2.2f), R(4.4f, 4.3f, 2.9f)).k(1.2f); m.cyl(P(.4f, 0, -6), P(.4f, 0, -2), 2.2f, 2.4f, .2f); for (float s : {-1.f, 1.f}) { m.ell(P(.6f, s * 4.1f, .3f), R(1.4f, .8f, 1.3f)).k(.25f); m.ell(P(4.6f, s * 2.3f, -1.2f), R(2.2f, 1.5f, 1.4f)).k(.9f); } m.cone(P(5.4f, 0, 1.8f), P(7.4f, .1f, -.5f), .50f, .85f).k(.6f); for (float s : {-1.f, 1.f}) m.ell(P(6.0f, s * 1.75f, 1.2f), R(2.0f, 1.25f, .72f)).sub(.3f).mat_(0);
  m.group(); m.use(DK); for (float s : {-1.f, 1.f}) m.ell(P(5.2f, s * 1.75f, 1.1f), R(1.6f, 1.0f, .55f)); m.group(); m.use(WH); for (float s : {-1.f, 1.f}) m.sph(P(6.9f, s * 1.75f - .35f, 1.15f), .22f);
  m.group(.2f); m.use(HR); m.ell(P(.9f, .2f, 4.2f), R(4.6f, 4.3f, 2.6f)); m.ell(P(1.6f, -2.6f, 4.7f), R(4.4f, 2.5f, 1.5f), rotX(24)); for (float s : {-1.f, 1.f}) m.ell(P(1.6f, s * 3.8f, 1.9f), R(2.4f, .8f, 2.4f)); m.group(); for (float s : {-1.f, 1.f}) { m.cap(P(7.2f, s * .8f, 1.95f), P(6.2f, s * 3.0f, 2.75f), .42f); m.bez(P(8.2f, s * .2f, -1.7f), P(8.0f, s * 2.6f, -2.9f), P(6.4f, s * 4.6f, -.9f), .78f, .22f); } m.group(); m.use(DK); m.cap(P(6.6f, -.9f, -3.1f), P(6.6f, .9f, -3.1f), .24f);
}

static void build(Model& m, const std::string& f, float) {
  bool on = f.back() == '1'; auto is = [&](const char* k) { return f.rfind(k, 0) == 0; };
  if (is("d_palanca")) palanca(m, on); else if (is("d_boton")) boton(m, on); else if (is("d_valvula")) volante(m, on); else retrato(m);
}
int main(int c, char** v) { Config cf; cf.name = "palancas"; cf.ppu = 2; cf.elev = 0; cf.key = V3(-.40f, .72f, .58f); for (auto s : {"d_palanca0", "d_palanca1", "d_boton0", "d_boton1", "d_valvula0", "d_valvula1", "d_retrato"}) cf.frames.push_back({s, 1}); return runMain(c, v, cf, build); }
