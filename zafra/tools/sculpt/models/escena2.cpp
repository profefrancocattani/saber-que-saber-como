// Escenografia, segunda parte: monte (arbol, cania en pie) y casa del patron (macetas, estatua, reloj, escritorio, velas).
#include "../escena_util.hpp"
using namespace sc;
using VV = std::vector<V3>;
using VP = std::vector<P2>;
static const M3 I3;

// ---------- arbol seco retorcido ----------
static void rama(Model& m, Rng& R, V3 p, V3 d, float L, float r, int dep, int mt) {
  V3 sd = norm(cross(d, V(R.r(-.6f, .6f), R.r(-1, 1), R.r(-1, 1)))); sd.x *= .5f; float bend = R.r(.14f, .34f); V3 e = p + d * L + sd * (L * bend), c = p + d * (L * .5f) - sd * (L * bend); float r2 = dep ? r * R.r(.60f, .72f) : .12f;
  if (dep >= 2) m.group(r * .5f); m.use(mt); m.bez(p, c, e, r, r2).k(r * .55f); if (r > 1.2f) m.pr.back().fiber(.35f, 1.0f, .08f); if (!dep) return;
  V3 td = norm(e - c); int n = dep > 2 ? 2 : 2 + (R.u() < .45f); for (int i = 0; i < n; i++) { V3 q(R.r(-.5f, .5f), R.r(-1, 1) + (i & 1 ? .55f : -.55f), R.r(-.35f, .8f)); rama(m, R, e, norm(td * .75f + q * .75f), L * R.r(.58f, .80f), r2 * R.r(.8f, 1.0f), dep - 1, mt); }
  if (R.u() < .8f) { V3 q(R.r(-.4f, .5f), R.r(-1, 1), R.r(-.2f, .8f)); V3 s = bezp(p, c, e, R.r(.4f, .7f)); m.cone(s, s + norm(d * .4f + q) * (L * R.r(.22f, .42f)), std::max(.4f, r * .34f), .12f).k(.4f); }
}
static void arbol(Model& m) {
  MatFn bark = [](const Ctx& c) { Surf s; float a = std::atan2(c.w.y, c.w.x + 3) * 5; float n = ridge(V(c.l.x * .9f, c.l.y * .9f, c.l.z * .10f), 1, 3) * .5f + .5f, g = fbm(c.w, .13f, 4) * .5f + .5f, li = sstep(.60f, .72f, fbm(c.w + V3(7), .20f, 4) * .5f + .5f); (void)a; s.col = mix(hex(0x241820), hex(0x8f7a72), sat(n * .85f + (g - .5f) * .9f)); s.col = mix(s.col, hex(0x5a6a50), li * .35f); s.bump = .32f * n; s.spec = .05f; s.gloss = 8; return s; };
  int BK = m.mat(mGround(bark, 12, .55f)), DK = m.mat(mPlain(hex(0x0e080c), 0)), DI = m.mat(mGround(mStone(hex(0x33241f), hex(0x64503f), hex(0x1a0f0c)), 2, .3f));
  auto cx = [](float z) { float t = z / 52; return V(1.6f * std::sin(t * 4), 7.5f * std::sin(t * 4.6f) * t - 1.5f * t, z); };
  m.group(1.2f); m.use(BK); m.custom(V(0, 1, 25), 36, [=](V3 q) { V3 c = cx(clampf(q.z, -2, 54)); float a = std::atan2(q.y - c.y, q.x - c.x), r = hyp(q.x - c.x, q.y - c.y), z = q.z; float R = 7.0f - .055f * z + 6.0f * std::pow(sat(1 - z / 15), 2.2f) * (.75f + .5f * std::sin(a * 5 + 1)); R += .95f * std::sin(a * 4 + z * .16f) + .55f * std::sin(a * 9 + z * .22f) + .5f * ridge(V(std::cos(a) * 2.2f, std::sin(a) * 2.2f, z * .07f), 1, 2); return std::max(std::max(r - R, -1.5f - z), z - 53) * .62f; });
  // raices
  Rng Q(3); for (int i = 0; i < 8; i++) { float a = i * 45.f + Q.r(-14, 14), l = Q.r(13, 20); V3 p = cyli(a, 6, 5), c = cyli(a + 8, l * .62f, 2.6f), e = cyli(a + Q.r(-12, 18), l, -.6f); p.x *= .7f; c.x *= .7f; e.x *= .6f; m.bez(p, c, e, 2.6f, .8f).k(2.2f).fiber(.35f, 1.0f, .08f); }
  // hueco del tronco
  m.ell(cx(27) + V(7.6f, -.4f, 0), V(3.6f, 2.3f, 5.6f), rotX(14)).sub(1.4f).mat_(0); m.group(); m.use(DK); m.ell(cx(27) + V(4.0f, -.4f, 0), V(2.0f, 2.6f, 6.0f), rotX(14));
  // brazos principales
  Rng R(41); V3 T = cx(50); rama(m, R, T - V(0, 0, 3), norm(V(.05f, -.56f, .84f)), 27, 4.6f, 4, BK); rama(m, R, T - V(0, 0, 2), norm(V(-.1f, .06f, 1)), 27, 4.3f, 4, BK); rama(m, R, T - V(0, -1, 4), norm(V(.12f, .66f, .76f)), 26, 4.4f, 4, BK); rama(m, R, cx(37) + V(0, -4, 0), norm(V(.2f, -.95f, .32f)), 15, 2.5f, 2, BK); rama(m, R, cx(42) + V(0, 5, 0), norm(V(.3f, .9f, .1f)), 11, 1.9f, 1, BK);
  m.group(1); m.use(DI); m.ell(V(0, 0, -.6f), V(12, 17, 2.0f)).bumpy(.7f, .3f);
  place(m, 1.13f, V(0, 3, 0));
}

// ---------- mata de cania en pie ----------
static MatFn mCane2(V3 a, V3 b, float L, float off) { return [=](const Ctx& c) { float z = c.w.z + off, u = fractf(z / L), k = std::floor(z / L), n = fbm(V(c.w.x * .8f + off, c.w.y * .8f, c.w.z * .12f), 1, 3) * .5f + .5f, h = hash3((int)k, (int)(off * 10), 3); Surf s; s.col = mix(a, b, sat(n * 1.2f - .2f + (u - .4f) * .5f + (h - .5f) * .4f)); float d = std::min(u, 1 - u) * L; s.col = mix(s.col, hex(0x34201a), sstep(.55f, .22f, d) * .9f); s.col = mix(s.col, hex(0xd8d6b4), sstep(.9f, .5f, std::fabs(u * L - 1.1f) + .3f) * .35f); s.spec = .18f; s.gloss = 20; s.bump = .05f * n; return s; }; }
static void cania(Model& m, int f) {
  float sw = f ? 3.4f : -1.6f; auto W = [=](V3 p) { float t = std::max(0.f, p.z) / 90; return V(p.x, p.y + sw * t * t, p.z - .2f * std::fabs(sw) * t * t); }; Rng R(17);
  static const uint32_t C[5][2] = {{0x5c6a24, 0xb8bc4c}, {0x8a6a28, 0xd8b058}, {0x52304a, 0xa87288}, {0x66762a, 0xc8c868}, {0x74482a, 0xc08a48}}; int DI = m.mat(mGround(mStone(hex(0x33241f), hex(0x6a5240), hex(0x1a0f0c)), 2, .3f)), TASS = m.mat(mFiber(hex(0x8a7a78), hex(0xe8d8c8), 1.8f, .2f, .3f));
  m.group(1); m.use(DI); m.ell(V(0, 0, -.8f), V(10, 15, 2.6f)).bumpy(.7f, .35f);
  auto lf = [&](V3 a, V3 b, V3 c, float w, float dry, float seed, bool seca) { Leaf L; L.a = W(a); L.b = W(b); L.c = W(c); L.w = w; L.fold = .45f; L.base = .75f; L.tipK = 1.7f; V3 T = L.c - L.a; L.up = std::fabs(norm(T).x) > .8f ? V(0, 0, 1) : V(.55f, 0, 1); int mt = seca ? m.mat(mLeaf(L, hex(0x54401e), hex(0xc4a85c), hex(0x8f6630), .5f, seed)) : m.mat(mLeaf(L, hex(0x1f3a1c), hex(0x86a038), hex(0xb09848), dry, seed)); m.group(); m.use(mt); leaf(m, L); };
  for (int i = 0; i < 13; i++) { float a = i * 137.5f, rr = 2.2f + 1.75f * std::sqrt((float)i) * 1.5f; V3 p = cyli(a, rr, 0); p.x *= .75f; float H = R.r(56, 78) - rr * .8f, lean = R.r(.6f, 1.5f); V3 q = V(p.x * (1 + lean * .5f), p.y * (1 + lean) + R.r(-3, 3), H), md = mix(p, q, .5f) + V(R.r(-1, 1), R.r(-2, 2) - p.y * .18f, 0); int k = R.i(5); float L = R.r(6.4f, 8.6f), of = R.r(0, 7), r = R.r(1.15f, 1.5f); int mt = m.mat(mGround(mCane2(hex(C[k][0]), hex(C[k][1]), L, of), 9, .6f)); m.group(); m.use(mt); m.bez(W(p - V(0, 0, 1)), W(md), W(q), r, r * .8f).disp(.24f, [=](V3 l) { (void)l; return 0.f; });
    // nudos como anillos
    for (float z = std::ceil((of) / L) * L - of; z < H; z += L) { if (z < 2) continue; float t = z / H; V3 c = bezp(W(p - V(0, 0, 1)), W(md), W(q), t); c.z = z; m.tor(c, V(0, .05f, 1), r * .92f, .32f).k(.3f); }
    // penacho: hojas largas que se arquean
    int nl = 9; for (int j = 0; j < nl; j++) { float u = fractf(j * .618f + .1f) * 2 - 1, g = R.r(-.3f, .3f), dn = j / float(nl); V3 d(R.r(-.5f, .8f), u * .95f + g, 0); float l = R.r(19, 29) * (1 - .15f * std::fabs(u)), up = R.r(15, 25) * (1 - .35f * std::fabs(u)) * (1 - .45f * dn); V3 a0 = bezp(p, md, q, 1 - .42f * dn * dn); lf(a0, a0 + V(d.x * l * .35f, d.y * l * .35f, up), a0 + V(d.x * l, d.y * l, up * R.r(-.25f, .7f) - std::fabs(u) * 7), R.r(1.05f, 1.55f), .20f, i * 9 + j, false); }
    // chalas secas que cuelgan
    for (int j = 0; j < 3; j++) { float z = H * R.r(.22f, .85f); V3 a0 = bezp(p, md, q, z / H); a0.z = z; float s = R.u() < .5f ? -1.f : 1.f; lf(a0, a0 + V(R.r(0, 3), s * R.r(3, 6), R.r(2, 6)), a0 + V(R.r(0, 4), s * R.r(5, 9), -R.r(7, 15)), R.r(.8f, 1.2f), .5f, i * 9 + j + 60, true); }
    if (i % 5 == 1) { V3 t0 = q + V(0, 0, 2), t1 = q + V(0, sw * .2f, 25); m.group(); m.use(TASS); m.cone(W(q), W(t1), .45f, .2f); for (int j = 0; j < 9; j++) { V3 b0 = mix(t0, t1, .45f + j * .06f), e = b0 + V(R.r(-.5f, .5f), ((j & 1) ? 1.f : -1.f) * R.r(2, 4) * (1 - j * .07f) + sw * .4f, R.r(2, 5)); m.cone(W(b0), W(e), .6f, .18f).k(.4f); } } }
  place(m, .97f);
}

// ---------- maceton de hierro con helecho ----------
static void maceta(Model& m) {
  int IR = m.mat(mGround([](const Ctx& c) { Surf s = mIron(hex(0x4c4e5a), hex(0x9a4418), .30f)(c); float n = fbm(c.w + V3(2), .5f, 4) * .5f + .5f, st = fbm(V(c.w.x * .8f, c.w.y * .8f, c.w.z * .1f), 1, 3) * .5f + .5f, p = sstep(.52f, .60f, n * .6f + st * .4f); V3 g = mix(hex(0x2c6a60), hex(0x78c0a4), n); s.col = mix(g, s.col, p); s.metal *= p; s.spec = mixf(.35f, s.spec, p); s.gloss = mixf(20, s.gloss, p); s.bump += .12f * (1 - p); return s; }, 5, .5f)), SO = m.mat(mNoise(hex(0x1c100c), hex(0x4a3020), .8f, .4f));
  Bone b = {rotZ(20), V()}; m.group(); m.use(IR); m.box(V(0, 0, 1.4f), V(6.6f, 6.6f, 1.4f), b.r, .3f); m.box(V(0, 0, 3.4f), V(5.4f, 5.4f, .8f), b.r, .3f);
  m.group(.3f); lathe(m, {I3, V()}, VP{{4.6f, 4.0f}, {4.2f, 5.0f}, {2.5f, 6.4f}, {2.3f, 8.0f}, {3.4f, 8.8f}, {3.4f, 9.6f}, {2.6f, 10.0f}}, .2f); m.custom(V(0, 0, 15), 11.5f, [=](V3 q) { float a = std::atan2(q.y, q.x), r = hyp(q.x, q.y), t = sat((q.z - 9.6f) / 9.0f); float R = 3.0f + 5.4f * std::pow(t, .62f) + (t < .62f ? .55f : 0.f) * std::fabs(std::sin(a * 9)) * sstep(0, .2f, t); return std::max(r - R, std::fabs(q.z - 14.1f) - 4.5f) * .72f; }).k(.4f);
  lathe(m, {I3, V()}, VP{{7.6f, 18.2f}, {7.2f, 19.6f}, {8.0f, 21.4f}, {10.4f, 23.0f}, {10.8f, 23.8f}, {10.2f, 24.4f}, {8.6f, 23.8f}, {8.4f, 23.0f}}, .2f).k(.4f); m.group(); rivets(m, {I3, V()}, 8.5f, 17.8f, 20, .55f); m.use(SO); m.cyl(V(0, 0, 22), V(0, 0, 23.6f), 8.6f, 8.6f, .2f).bumpy(.4f, .6f);
  m.use(IR); for (float s : {-1.f, 1.f}) { m.group(.3f); tube(m, {V(0, s * 7.2f, 19.6f), V(0, s * 11.0f, 20.6f), V(0, s * 12.8f, 17.4f), V(0, s * 11.0f, 13.6f), V(0, s * 8.0f, 13.6f), V(0, s * 7.8f, 15.6f), V(0, s * 9.4f, 15.8f)}, .85f, .6f, .2f); }
  Rng R(23); for (int i = 0; i < 19; i++) { bool fr = i >= 13; float a = fr ? -62.f + (i - 13) * 25 : R.r(0, 360), l = fr ? R.r(9, 13) : R.r(14, 20), up = fr ? R.r(5, 10) : R.r(15, 25); if (!fr) a = i * 360.f / 13 + R.r(-10, 10); V3 d = cyli(a, 1, 0); d.x *= .7f; Leaf L; L.a = d * 2.0f + V(0, 0, 23.0f); L.b = L.a + d * (l * .42f) + V(0, 0, up * 1.25f); L.c = L.a + d * l + V(0, 0, fr ? -R.r(1, 6) : up * R.r(.30f, .8f)); L.w = R.r(2.7f, 3.5f); L.gap = 1.55f; L.duty = .62f; L.slant = .55f; L.fold = .3f; L.base = .35f; L.tipK = 1.35f; L.th = .2f; L.up = V(.7f, 0, 1); int mt = m.mat(mLeaf(L, hex(0x1e3c1c), hex(0x8aa83a), hex(0xb08a40), .12f, i)); m.group(); m.use(mt); leaf(m, L); }
}

// ---------- palmera en maceta ----------
static void palma(Model& m) {
  Bone b = {rotZ(0), V()}; int GL = m.mat(mGround([](const Ctx& c) { Surf s; float a = std::atan2(c.w.y, c.w.x), z = c.w.z, n = fbm(c.w, .5f, 3) * .5f + .5f; s.col = mix(hex(0x1c2c70), hex(0x4464b4), n); float u = fractf(a * 6 / (2 * PI) + .5f) - .5f; bool band = z > 7.2f && z < 13.6f; float e = band ? emblem(u * 2.9f, (z - 10.4f) / 2.6f, .1f) : 0; s.col = mix(s.col, hex(0xe8dcb8), std::max(e, sstep(.35f, .2f, std::min(std::fabs(z - 6.7f), std::fabs(z - 14.1f))))); float ck = sstep(.93f, .98f, ridge(c.w, .16f, 2) * .5f + .5f); s.col = mix(s.col, hex(0x140c18), ck); s.spec = .9f; s.gloss = 50; return s; }, 3, .5f)), SO = m.mat(mNoise(hex(0x1c100c), hex(0x4a3020), .8f, .4f)), TR = m.mat([](const Ctx& c) { Surf s; float n = ridge(V(c.l.x * 1.2f, c.l.y * 1.2f, c.l.z * .12f), 1, 2) * .5f + .5f, r = fractf(c.w.z / 3.1f); s.col = mix(hex(0x3c2c1c), hex(0x9a8850), n) * (r < .22f ? .5f : 1.f); s.bump = .15f * n; s.spec = .08f; return s; });
  m.group(.2f); m.use(GL); lathe(m, b, VP{{5.6f, 0}, {6.4f, .4f}, {6.6f, 1.4f}, {6.2f, 2.2f}, {7.8f, 6}, {8.6f, 10.5f}, {8.0f, 14.6f}, {7.4f, 15.6f}, {8.6f, 16.6f}, {9.0f, 17.4f}, {8.4f, 18.0f}, {7.4f, 17.6f}, {7.2f, 16.6f}}, .2f); m.group(); m.use(SO); m.cyl(V(0, 0, 15), V(0, 0, 16.8f), 7.3f, 7.3f, .2f).bumpy(.4f, .6f);
  static const float S[3][4] = {{0, -.6f, 37, 1.6f}, {1.8f, 2.4f, 31, 1.25f}, {-1.6f, -2.8f, 28, 1.15f}}; Rng R(31); int k = 0; int PE = m.mat(mFiber(hex(0x3a4a20), hex(0x9aa040), 1.4f, .1f, .1f));
  for (auto& s : S) { V3 p(s[0], s[1], 15.5f), q(s[0] * 1.2f, s[1] * 2.0f, s[2]); m.group(); m.use(TR); m.bez(p, mix(p, q, .5f) + V(0, -s[1] * .4f, 0), q, s[3] * 1.25f, s[3] * .85f).bumpy(.2f, .5f); m.use(PE); m.cone(q - V(0, 0, 3), q + V(0, 0, 4), s[3] * 1.15f, s[3] * .7f).k(1); int n = k ? 6 : 9;
    for (int i = 0; i < n; i++) { float u = i / float(n - 1) * 2 - 1 + R.r(-.07f, .07f), au = std::fabs(u); V3 d(R.r(-.5f, .75f), (u < 0 ? -1.f : 1.f) * std::pow(au, .75f), 0); float l = (k ? 21 : 29) * (.35f + .72f * au) * R.r(.9f, 1.1f), up = (k ? 21 : 33) * (1 - .30f * au * au) * R.r(.92f, 1.06f); Leaf L; L.a = q + V(0, 0, 1); L.b = L.a + V(d.x * l * .3f, d.y * l * .42f, up * 1.22f); L.c = L.a + V(d.x * l, d.y * l, up * (1.05f - 1.45f * au)); L.w = k ? R.r(4.6f, 5.6f) : R.r(6.0f, 7.2f); L.gap = 2.15f; L.duty = .52f; L.slant = 1.25f; L.fold = .7f; L.base = .05f; L.tipK = 2.8f; L.th = .22f; L.up = V(.8f, 0, 1); int mt = m.mat(mLeaf(L, hex(0x1a3a20), hex(0x7c9c34), hex(0xa87c38), .16f, k * 20 + i)); m.group(); m.use(mt); leaf(m, L); m.use(PE); m.group(); m.bez(L.a, mix(L.a, L.b, .5f), bezp(L.a, L.b, L.c, .35f), .5f, .32f); } k++; }
  place(m, 1.04f);
}

// ---------- perro de piedra ----------
static void estatua(Model& m) {
  MatFn base = mStone(hex(0x5c5660), hex(0xb8b0a8), hex(0x231c26), .22f, .7f); auto moss = [=](MatFn g, float k) { return MatFn([=](const Ctx& c) { Surf s = g(c); float n = fbm(c.w + V3(11), .24f, 4) * .5f + .5f, st = fbm(V(c.w.x * .5f, c.w.y * .5f, c.w.z * .07f) + V3(5), 1, 3) * .5f + .5f; s.col = mix(s.col, hex(0x2c2630), sstep(.50f, .70f, st) * .55f); s.col = mix(s.col, hex(0x57702f), sstep(.54f, .70f, n + .16f * c.n.z) * k); return s; }); };
  int ST = m.mat(mGround(moss(base, .55f), 5, .5f)), DG = m.mat(moss(base, .30f)), DK = m.mat(mPlain(hex(0x0c080e), 0)), IR = m.mat(mIron(hex(0x4a4c58), hex(0xa04a1a), .5f)); Bone o = {rotZ(-31), V()};
  auto bx = [&](V3 c, V3 h, float r) { return &m.box(o(c), h, o.r, r); };
  m.group(); m.use(ST); bx(V(0, 0, 1.3f), V(13, 11.6f, 1.6f), .4f)->bumpy(.25f, .4f); bx(V(0, 0, 3.4f), V(12, 10.6f, .9f), .3f)->bumpy(.2f, .4f); bx(V(0, 0, 8), V(10.8f, 9.4f, 4.6f), .3f)->bumpy(.25f, .4f); bx(V(0, 0, 13), V(12.2f, 10.8f, 1.2f), .5f)->bumpy(.25f, .4f); bx(V(10.6f, 0, 8), V(.9f, 6.0f, 2.9f), .2f)->sub().mat_(0);
  Bone d = o.at(V(-2.2f, 0, 13.6f)); m.use(DG);
  // cuerpo sentado
  m.group(2.0f); m.ell(d(-5.5f, 0, 8), V(7.6f, 7.4f, 8.2f), d.r); m.cone(d(-4.5f, 0, 11), d(2.2f, 0, 21.5f), 6.9f, 6.4f).k(3); m.ell(d(3.4f, 0, 19.0f), V(6.0f, 6.2f, 7.8f), d.r * rotY(-14)).k(3); for (float s : {-1.f, 1.f}) { m.ell(d(-2.4f, s * 6.4f, 6.4f), V(7.0f, 3.2f, 6.0f), d.r * rotY(18)).k(1.6f); m.cap(d(-3, s * 7.4f, 1.9f), d(5.4f, s * 7.6f, 1.6f), 1.9f).k(1.2f); m.ell(d(7.0f, s * 7.6f, 1.4f), V(2.7f, 2.1f, 1.5f), d.r).k(.8f); m.ell(d(3.6f, s * 4.7f, 19.5f), V(3.6f, 2.5f, 5.0f), d.r * rotY(-12)).k(1.4f); m.cone(d(4.6f, s * 4.7f, 16.5f), d(8.0f, s * 4.2f, 2.6f), 2.5f, 1.7f).k(1.4f); m.ell(d(9.4f, s * 4.2f, 1.5f), V(2.9f, 2.2f, 1.6f), d.r).k(.7f); }
  m.bez(d(-10, 0, 3), d(-14, 3, 1.2f), d(-10, 9.4f, 1.3f), 1.6f, .8f).k(1.2f);
  for (float s : {-1.f, 1.f}) for (int i = -1; i <= 1; i++) { m.cap(d(12.4f, s * 4.2f + i * 1.05f - .5f, 2.4f), d(10.6f, s * 4.2f + i * 1.05f - .5f, 1.6f), .24f).sub(.2f).mat_(0); }
  // cuello y cabeza: mastin de orejas cortadas, ceja pesada, belfos caidos y colmillos
  m.cone(d(3.0f, 0, 23.0f), d(7.0f, 0, 30.5f), 6.2f, 5.4f).k(3); Bone h = {d.r * rotY(15), d(8.4f, 0, 34.4f)}; m.ell(h(-.4f, 0, .2f), V(6.0f, 5.8f, 5.2f), h.r).k(2); m.cone(h(3.2f, 0, -1.2f), h(10.4f, 0, -2.0f), 4.0f, 3.5f).k(1.8f);
  for (float s : {-1.f, 1.f}) { m.ell(h(3.6f, s * 2.9f, 2.9f), V(2.9f, 2.1f, 1.35f), h.r * rotX(s * 24) * rotY(12)).k(.8f); m.ell(h(8.0f, s * 2.5f, -3.4f), V(3.7f, 1.7f, 2.7f), h.r * rotY(-6)).k(.9f); m.ell(h(-1.6f, s * 4.4f, -1.4f), V(3.2f, 1.8f, 3.0f), h.r).k(1.2f); m.cone(h(-1.6f, s * 4.2f, 3.4f), h(-4.2f, s * 6.0f, 7.4f), 2.3f, .7f).k(1.0f); } m.ell(h(13.2f, 0, -.6f), V(1.7f, 2.3f, 1.6f), h.r).k(.6f); m.cone(h(3.0f, 0, -5.0f), h(10.0f, 0, -5.8f), 2.5f, 2.2f).k(.8f); m.cap(h(1, 0, 4.6f), h(6.5f, 0, 1.2f), .5f).sub(.8f).mat_(0);
  for (float s : {-1.f, 1.f}) { m.ell(h(5.2f, s * 3.0f, 1.0f), V(1.9f, 1.5f, 1.05f), h.r * rotX(s * 22)).sub(.25f).mat_(0); m.cone(h(.2f, s * 4.7f, 3.8f), h(-2.6f, s * 5.9f, 6.6f), 1.0f, .3f).sub(.3f).mat_(0); m.cap(h(5.0f, s * 4.4f, -5.1f), h(12.4f, s * 2.4f, -4.6f), .42f).sub(.3f).mat_(0); m.ell(h(14.8f, s * 1.1f, -.8f), V(.9f, .55f, .55f), h.r).sub(.15f).mat_(0); }
  m.group(); m.use(DG); for (float s : {-1.f, 1.f}) { m.cone(h(12.0f, s * 1.9f, -4.4f), h(12.3f, s * 1.9f, -6.4f), .7f, .2f); m.cone(h(10.4f, s * 2.9f, -5.9f), h(10.8f, s * 3.0f, -4.2f), .6f, .2f); }
  m.group(); m.use(DK); for (float s : {-1.f, 1.f}) m.ell(h(4.0f, s * 2.6f, .8f), V(1.7f, 1.3f, 1.0f), h.r);
  // cadena verdadera al cuello
  m.use(IR); { V3 c0 = d(4.6f, 0, 26.0f); M3 F = frameZ(d.dir(V(.32f, 0, 1)), d.dir(V(1, 0, 0))); chainPath(m, [=](float u) { float a = u * 2 * PI + .3f; return c0 + F * V(std::cos(a) * 7.0f, std::sin(a) * 6.8f, 0); }, 1.0f, 1.0f, .46f, 20); V3 p0 = c0 + F * V(7.2f, -.6f, -.6f), p1 = d(11.0f, -1.2f, .8f); chainPath(m, [=](float u) { return u < .72f ? bezp(p0, mix(p0, p1, .5f) + d.dir(V(3.2f, 0, -5)), p1, u / .72f) : p1 + d.dir(V(1.4f, -3.0f, -.1f)) * ((u - .72f) / .28f) * 1.6f; }, 1.0f, 1.0f, .46f, 20); }
  place(m, 1.02f);
}

// ---------- candelabro ----------
static void vela(Model& m, V3 p, float r, float h, int WX, int CO, float fl, float bend) {
  m.group(.35f); m.use(WX); m.cyl(p, p + V(0, 0, h), r, r * .92f, .25f); Rng R((int)(p.y * 37 + p.x * 11 + 900)); for (int i = 0; i < 4; i++) { float a = R.r(-80, 80), l = R.r(.25f, .75f) * h; V3 q = p + cyli(a, r * .92f, 0); m.cone(q + V(0, 0, h - .2f), q + V(.12f, 0, h - l), .36f, .46f).k(.3f); } m.group(); m.use(CO); m.cap(p + V(0, 0, h - .2f), p + V(0, bend * .15f, h + .5f), .2f); if (fl > 0) { candleFlame(m, p + V(.1f, 0, h + .35f), r * 1.35f, 2.5f + 1.3f * fl, bend); m.light(p + V(1.5f, 0, h + 2), V(1, .56f, .18f), 11, 1.3f * (.7f + .3f * fl)); m.light(p + V(.8f, 0, h - 1), V(1, .5f, .16f), 5, 1.1f); }
}
static MatFn mWax(V3 a = hex(0xc8b088), V3 b = hex(0xf8ecc8)) { return [=](const Ctx& c) { Surf s; float n = fbm(c.w, .7f, 3) * .5f + .5f; s.col = mix(a, b, n); s.spec = .4f; s.gloss = 24; s.bump = .06f * n; return s; }; }
static void candelabro(Model& m, int f) {
  int BZ = m.mat(mGround(mCopper(hex(0xd0a03c), hex(0x5a3c12), hex(0x3f8a78), .32f, 50), 6, .5f)), WX = m.mat(mWax()), CO = m.mat(mPlain(hex(0x120a0a), 0)); Bone o;
  // tres patas con voluta
  for (int i = 0; i < 3; i++) { float a = 62 + i * 118.f; auto P = [&](float r, float z) { return cyli(a, r, z); }; m.group(.4f); m.use(BZ); tube(m, {P(1.2f, 9), P(3.4f, 10.4f), P(6.8f, 8.0f), P(7.6f, 3.4f), P(10.2f, 1.2f), P(11.2f, 3.2f), P(9.6f, 3.8f)}, 1.25f, .7f, .3f); m.ell(P(9.2f, .9f), V(1.6f, 1.6f, .9f)); }
  m.group(.2f); m.use(BZ); lathe(m, o, VP{{.6f, 6.4f}, {1.8f, 7.2f}, {2.6f, 9}, {2.2f, 10.8f}, {1.1f, 12}, {1.0f, 14}, {1.7f, 15}, {1.1f, 16}, {.95f, 22}, {1.2f, 24}, {2.3f, 25.2f}, {2.6f, 26.6f}, {1.9f, 28.2f}, {1.0f, 29.4f}, {.9f, 34}, {1.6f, 35.4f}, {2.7f, 37}, {2.1f, 38.6f}, {1.1f, 39.8f}, {.9f, 43}, {1.4f, 44}}, .15f);
  auto cup = [&](V3 p) { m.group(.2f); m.use(BZ); lathe(m, {I3, p}, VP{{.6f, -1.6f}, {1.0f, -.8f}, {2.7f, 0}, {2.9f, .5f}, {1.6f, .5f}, {1.5f, 1.3f}}, .15f); };
  static const float A[5][3] = {{-13.4f, 38.5f, 5.2f}, {-7.0f, 42.0f, 6.4f}, {0, 45, 7.2f}, {7.0f, 42.0f, 4.4f}, {13.4f, 38.5f, 6.0f}};
  for (int i = 0; i < 5; i++) { float y = A[i][0], z = A[i][1], s = y < 0 ? -1.f : 1.f, w = std::fabs(y); if (y != 0) { m.group(.25f); m.use(BZ); float x = (w < 10) ? 1.2f : -.6f; tube(m, {V(x * .4f, 0, w > 10 ? 33 : 36.5f), V(x, s * w * .5f, w > 10 ? 29.5f : 34.5f), V(x, s * w * 1.12f, w > 10 ? 30.5f : 35.5f), V(x, y, z - 1.2f)}, .85f, .62f, .2f); if (w > 10) { tube(m, {V(x, s * 5.4f, 31.0f), V(x, s * 7.4f, 34.6f), V(x, s * 9.8f, 34.4f), V(x, s * 9.0f, 32.4f)}, .55f, .35f, .2f); } { // nudos de cania y hojas que caen de cada brazo
      V3 a0(x * .4f, 0, w > 10 ? 33 : 36.5f), b0(x, s * w * .5f, w > 10 ? 29.5f : 34.5f), c0(x, s * w * 1.12f, w > 10 ? 30.5f : 35.5f), d0(x, y, z - 1.2f), m0 = mix(b0, c0, .5f); m.group(); for (float t : {.55f, .98f}) { V3 q = bezp(a0, b0, m0, t); m.tor(q, bezp(a0, b0, m0, t + .02f) - bezp(a0, b0, m0, t - .05f), .72f, .42f); } for (float t : {.35f, .8f}) { V3 q = bezp(m0, c0, d0, t); m.tor(q, bezp(m0, c0, d0, t + .02f) - bezp(m0, c0, d0, t - .05f), .66f, .40f); } V3 q = bezp(m0, c0, d0, .72f); for (float g : {-1.f, 1.f}) { Leaf L; L.a = q; L.b = q + V(.6f, g * 2.6f, 3.0f); L.c = q + V(1.0f, g * 4.6f, -1.6f); L.w = .85f; L.fold = .3f; m.group(); leaf(m, L); } }
      cup(V(x, y, z)); vela(m, V(x, y, z + .8f), 1.15f, A[i][2], WX, CO, (i + f) & 1 ? .35f : 1.f, ((i + f) & 1 ? .7f : -.5f)); } else { cup(V(0, 0, z)); vela(m, V(0, 0, z + .8f), 1.25f, A[i][2], WX, CO, f ? .6f : 1.f, f ? -.6f : .4f); } }
}

// ---------- reloj de pendulo ----------
static void reloj(Model& m) {
  Bone o = {rotZ(-24), V()}; auto W = [&](int ax, float sd, float k = 1) { return m.mat(mGround(mWood(hex(0x2c120e) * k, hex(0x9a5230) * k, ax, 1.0f, sd, .35f), 5, .5f)); }; int W2 = W(2, 1), WY = W(1, 2), WB = W(2, 5, .8f), WL = W(1, 3, 1.25f); int BZ = m.mat(mCopper(hex(0xd8a83c), hex(0x6a4614), hex(0x3f8a78), .18f, 50)), DK = m.mat(mPlain(hex(0x0e0808), .2f, 20));
  auto bx = [&](V3 c, V3 h, float r = .3f) { return &m.box(o(c), h, o.r, r); };
  // zocalo
  m.group(); m.use(WY); bx(V(0, 0, 1.4f), V(6.4f, 9.8f, 1.5f)); bx(V(0, 0, 3.6f), V(5.8f, 9.1f, .9f)); m.use(W2); m.group(); bx(V(0, 0, 10), V(5.2f, 8.4f, 6.4f)); bx(V(5.2f, 0, 10.2f), V(.8f, 6.0f, 4.4f), .2f)->sub().mat_(0); m.group(); m.use(WB); bx(V(5.0f, 0, 10.2f), V(.5f, 5.0f, 3.4f), .4f); m.group(); m.use(WL); bx(V(0, 0, 17), V(5.8f, 9.0f, .9f), .4f);
  // caja con puerta de vidrio: se ve el pendulo
  m.group(); m.use(W2); bx(V(-.4f, 0, 32), V(4.6f, 6.9f, 14.5f)); bx(V(3, 0, 32.4f), V(2.6f, 4.7f, 11.6f), .2f)->sub().mat_(0); m.custom(o(3, 0, 44), 6, [=](V3 q) { V3 l = o.r.inv(q - o.o); return std::max(hyp(l.y, l.z - 43.6f) - 4.7f, .4f - l.x); }).sub().mat_(0); m.group(); m.use(DK); bx(V(.2f, 0, 33.5f), V(.4f, 5.4f, 15), 0);
  for (float y : {-6.2f, 6.2f}) { m.group(); m.use(W2); lathe(m, {o.r, o(4.0f, y, 18)}, VP{{1.0f, 0}, {1.1f, 1.2f}, {.7f, 2.0f}, {.8f, 24}, {.7f, 26.6f}, {1.1f, 27.4f}, {1.0f, 28.4f}}, .15f); }
  m.group(); m.use(BZ); m.cap(o(1.6f, 1.1f, 46), o(1.6f, 1.9f, 26.6f), .3f); m.ell(o(1.8f, 2.0f, 24.8f), V(.7f, 2.8f, 2.8f), o.r); for (float y : {-2.9f, -.4f}) { m.group(); m.use(BZ); m.cap(o(1.2f, y, 47), o(1.2f, y, y < -1 ? 36 : 30.f), .18f); m.cyl(o(1.4f, y, y < -1 ? 36.5f : 30.5f), o(1.4f, y, y < -1 ? 30.5f : 24.6f), 1.05f, 1.05f, .25f); }
  // reflejos del vidrio
  { int GL = m.mat(mPlain(hex(0x6a7a9a), 1, 40)); m.group(); m.use(GL); for (int i = 0; i < 2; i++) m.cap(o(3.0f, -3.6f + i * 1.3f, 39.5f - i * .6f), o(3.0f, -2.0f + i * 1.3f, 43.5f - i * .6f), .17f); }
  // cabezal
  m.group(); m.use(WL); bx(V(0, 0, 47.6f), V(5.8f, 8.8f, .9f), .4f); m.group(); m.use(W2); bx(V(0, 0, 56.4f), V(5.4f, 8.2f, 8.2f)); m.cyl(o(4.2f, 0, 56.6f), o(7, 0, 56.6f), 6.9f, 6.9f).sub().mat_(0);
  { V3 c = o(4.5f, 0, 56.6f); V3 ey = o.dir(V(0, 1, 0)); int DI = m.mat([=](const Ctx& k) { Surf s; V3 l = k.w - c; float y = dot(l, ey), z = l.z, r = hyp(y, z), a = std::atan2(y, z); float n = fbm(k.w, .5f, 3) * .5f + .5f; s.col = mix(hex(0xb8a484), hex(0xfff4d8), sat(n * 1.4f)); s.spec = .5f; s.gloss = 40; float h12 = a * 12 / (2 * PI), tk = std::fabs(h12 - std::round(h12)) * r * (2 * PI / 12); bool q4 = ((int)std::round(h12) % 3) == 0; float t = 0; if (r > (q4 ? 3.9f : 4.4f) && r < 5.7f) t = sstep(.62f, .34f, tk * (q4 ? .75f : 1.1f)); if (std::fabs(r - 6.1f) < .2f) t = std::max(t, .5f);
      auto hand = [&](float ang, float L, float w) { float hy = std::sin(ang), hz = std::cos(ang), u = y * hy + z * hz, v = std::fabs(y * hz - z * hy); return (u > -.9f && u < L) ? sstep(w + .22f, w - .10f, v * (u > L * .6f ? 1 + (u - L * .6f) / L : 1)) : 0.f; }; float hh = std::max(hand(rad(95), 3.3f, .52f), hand(rad(60), 5.0f, .36f)); if (r < .9f) hh = 1; s.col = mix(s.col, hex(0x140c10), std::max(t * .9f, hh)); float ck = segT(y, z, -1.2f, 5.6f, .8f, 2.2f, .07f, .07f); ck = std::min(ck, segT(y, z, .8f, 2.2f, 3.6f, 1.4f, .07f, .05f)); s.col = mix(s.col, hex(0x5a4a44), sstep(.14f, .02f, ck) * .8f * (1 - hh)); return s; });
    m.group(); m.use(DI); m.cyl(o(3, 0, 56.6f), o(4.5f, 0, 56.6f), 6.7f, 6.7f); m.group(); m.use(BZ); m.tor(o(5.5f, 0, 56.6f), o.dir(V(1, 0, 0)), 6.8f, .62f); for (float y : {-1.f, 1.f}) for (float z : {-1.f, 1.f}) m.ell(o(5.5f, y * 6.6f, 56.6f + z * 6.6f), V(.4f, 1.0f, 1.0f), o.r); }
  // copete: dos volutas y la luna del ingenio
  m.group(); m.use(WL); bx(V(0, 0, 65.2f), V(6.4f, 9.4f, .9f), .4f); m.group(.4f); m.use(W2); for (float s : {-1.f, 1.f}) { tube(m, {o(3.4f, s * 9.0f, 66.4f), o(3.4f, s * 7.6f, 69.6f), o(3.4f, s * 4.6f, 70.6f), o(3.4f, s * 2.4f, 73.6f), o(3.4f, s * 1.9f, 76.0f), o(3.4f, s * 3.8f, 76.2f), o(3.4f, s * 3.6f, 74.4f)}, 1.5f, .75f, .3f); } bx(V(2.4f, 0, 68), V(1.4f, 7.2f, 2.2f), .4f); { V3 c = o(4.6f, 0, 71.4f); M3 r = o.r; m.group(); m.use(BZ); m.custom(c, 3.6f, [=](V3 q) { V3 l = r.inv(q - c); float u = l.y / 2.9f, v = l.z / 2.9f; return std::max(std::max(hyp(u, v) - 1, .68f - hyp(u - .44f, v - .1f)) * 2.9f, std::fabs(l.x) - .6f) * .9f; }); }
  m.group(); m.use(BZ); for (float y : {-8.4f, 8.4f}) lathe(m, {o.r, o(2.6f, y, 66)}, VP{{.9f, 0}, {.6f, .8f}, {1.3f, 2.2f}, {.9f, 3.4f}, {.3f, 5.0f}}, .1f); m.sph(o(5.6f, 0, 16.0f), .01f);
}

// ---------- silla de Viena caida ----------
static void silla(Model& m) {
  int WD = m.mat(mGround([](const Ctx& c) { Surf s; float n = ridge(V(c.l.x * 1.4f, c.l.y * 1.4f, c.w.y * .1f + c.w.z * .1f), 1, 2) * .5f + .5f, g = fbm(c.w, .3f, 3) * .5f + .5f; s.col = mix(hex(0x3a1810), hex(0xb0643a), sat(n * .6f + g * .5f)); s.spec = .8f; s.gloss = 40; s.bump = .05f * n; return s; }, 3, .4f)), BK = m.mat(mNoise(hex(0x8a5a30), hex(0xe0b070), 1.6f, .3f));
  Bone b = {rotZ(27) * rotX(-90.5f) * rotZ(-6), V(6.5f, -15.0f, 7.75f)};  // z local = alto de la silla, acostada hacia la derecha
  int CN = m.mat([=](const Ctx& c) { Surf s; V3 l = b.r.inv(c.w - b.o); float a = std::fabs(fractf(l.x * .62f) - .5f), e = std::fabs(fractf(l.y * .62f) - .5f); bool h = a < .22f && e < .22f; s.col = h ? hex(0x2c1a14) : mix(hex(0xa8854c), hex(0xf0d898), fbm(c.w, .6f, 3) * .5f + .5f); s.spec = .1f; return s; });
  auto T = [&](VV p, float r1, float r2, bool cl = false) { for (auto& q : p) q = b(q); tube(m, p, r1, r2, 0, cl); };
  // asiento: aro y esterilla rota
  m.group(); m.use(WD); m.tor(b(0, 0, 14.8f), b.dir(V(0, 0, 1)), 6.9f, .95f); m.group(); m.use(CN); m.cyl(b(0, 0, 14.7f), b(0, 0, 15.2f), 6.6f, 6.6f); m.custom(b(1.8f, -1.6f, 15), 4.5f, [=](V3 q) { V3 l = b.r.inv(q - b.o); float a = std::atan2(l.y + 1.6f, l.x - 1.8f); return hyp(l.x - 1.8f, l.y + 1.6f) - 2.5f - .8f * std::sin(a * 5 + 1) - .4f * std::sin(a * 11); }).sub().mat_(0);
  // patas delanteras (una quebrada) y aro de refuerzo
  m.group(); m.use(WD); T({V(5.0f, 4.4f, 14.4f), V(5.8f, 5.0f, 8), V(7.0f, 6.0f, 0)}, .95f, .7f); T({V(5.0f, -4.4f, 14.4f), V(5.7f, -4.9f, 9), V(6.0f, -5.2f, 6.4f)}, .95f, .8f); m.group(); m.use(BK); m.cone(b(6.0f, -5.2f, 6.6f), b(6.3f, -5.4f, 5.0f), .8f, .15f); m.group(); m.use(WD); m.tor(b(0, 0, 6.4f), b.dir(V(0, 0, 1)), 6.2f, .55f);
  // respaldo: una sola vara curvada que baja hasta las patas de atras, y otra adentro
  T({V(-7.0f, 6.4f, 0), V(-5.6f, 5.6f, 8), V(-5.6f, 5.8f, 15), V(-7.6f, 6.6f, 24), V(-9.2f, 5.6f, 31.5f), V(-9.8f, 0, 34.0f), V(-9.2f, -5.6f, 31.5f), V(-7.6f, -6.6f, 24), V(-5.6f, -5.8f, 15), V(-5.6f, -5.6f, 8), V(-7.0f, -6.4f, 0)}, .92f, .92f); T({V(-5.8f, 2.8f, 15), V(-7.2f, 4.0f, 21), V(-8.6f, 2.6f, 27.6f), V(-8.9f, 0, 29.2f), V(-8.6f, -2.6f, 27.6f), V(-7.2f, -4.0f, 21), V(-5.8f, -2.8f, 15)}, .68f, .68f);
  // la pata quebrada, en el piso
  m.group(); m.use(WD); m.cone(V(12.0f, -4.5f, .85f), V(14.0f, 1.8f, .75f), .85f, .7f); m.group(); m.use(BK); m.cone(V(12.0f, -4.7f, .85f), V(11.4f, -6.6f, 1.3f), .8f, .15f);
}

// ---------- tacho de cobre con cucharon ----------
static void tacho(Model& m) {
  int CU = m.mat(mGround([](const Ctx& c) { Surf s = mCopper(hex(0xd07a44), hex(0x6a2c16), hex(0x4fa08a), .36f, 34)(c); float a = std::atan2(c.w.y, c.w.x), v = std::min(1.f, voronoi(V(a * 12, c.w.z, 0), .42f) * 2.2f); s.bump += .28f * v; s.col = s.col * (.80f + .24f * v); float so = sstep(9, 1, c.w.z + 1.5f * noise(c.w, .3f)); s.col = mix(s.col, hex(0x140c0e), so * .8f); s.metal *= 1 - so * .8f; s.spec *= 1 - so * .8f; return s; }, 3, .4f)), RM = m.mat(mCopper(hex(0xe09a5c), hex(0x7a3a1c), hex(0x6cc0a4), .34f, 40)), IR = m.mat(mGround(mIron(hex(0x50525c), hex(0x8e3e18), .44f), 4, .4f)), MEL = m.mat(mMelaza(.1f)), WD = m.mat(mWood(hex(0x3a2014), hex(0xb07c48), 2, 1.3f, 3));
  // tripode
  m.group(); m.use(IR); m.tor(V(0, 0, 5.6f), V(0, 0, 1), 11.0f, .9f); for (float a : {-48.f, 48.f, 180.f}) { m.group(.3f); m.use(IR); tube(m, {cyli(a, 10.8f, 6.0f), cyli(a, 13.4f, 5.4f), cyli(a, 12.4f, 1.8f), cyli(a, 14.4f, .7f)}, 1.05f, .85f); }
  auto R = [](float z) { float t = sat((z - 3) / 15); return 15.4f * std::pow(t, .42f); }; m.group(); m.use(CU); m.custom(V(0, 0, 11.5f), 18, [=](V3 q) { float r = hyp(q.x, q.y); return std::max(r - R(q.z) - (q.z > 18 ? (q.z - 18) * .22f : 0), std::max(q.z - 21, 3.02f - q.z)) * .55f; }); m.cyl(V(0, 0, 17.6f), V(0, 0, 26), 14.4f, 15.2f).sub().mat_(0);
  m.group(); m.use(RM); m.tor(V(0, 0, 21.2f), V(0, 0, 1), 15.9f, 1.0f); m.group(); rivets(m, Bone(), 15.6f, 17.4f, 22, .6f); m.group(); m.use(MEL); m.cyl(V(0, 0, 18), V(0, 0, 19.8f), 14.9f, 14.9f, .2f).bumpy(.25f, .3f);
  // asas
  for (float s : {-1.f, 1.f}) { m.group(.3f); m.use(RM); V3 p = cyli(s * 74, 15.9f, 15.6f); m.ell(p, V(1.1f, 1.1f, 2.3f)); m.group(); m.use(IR); tube(m, {p + V(1.2f, 0, .8f), p + V(2.2f, s * 1.0f, 1.2f), p + V(3.0f, s * 2.6f, -2.2f), p + V(1.4f, s * 2.9f, -6.0f), p + V(-.8f, s * 2.4f, -3.0f), p + V(-.6f, s * .8f, .8f)}, .72f, .72f, 0, true); }
  // melaza que rebalsa, cucharon apoyado
  m.group(.5f); m.use(MEL); for (auto& q : std::vector<V3>{{-24, 21.6f, 11.5f}, {-15, 21.6f, 5.5f}, {-33, 21.6f, 4.0f}, {30, 21.6f, 8.0f}}) { m.bez(cyli(q.x, 16.6f, q.y), cyli(q.x, 17.4f, q.y - q.z * .5f), cyli(q.x, R(q.y - q.z) + .9f, q.y - q.z), 1.15f, .7f); m.sph(cyli(q.x, R(q.y - q.z) + .9f, q.y - q.z), 1.05f).k(.6f); }
  int LD = m.mat(mCopper(hex(0xe8c878), hex(0x8a6028), hex(0x6cc0a4), .14f, 44));
  { V3 a(6.0f, -5.4f, 23.4f), e(-3.0f, 13.0f, 35.6f), d = norm(e - a), up = norm(V(.42f, -.12f, .9f)); m.group(.4f); m.use(LD); m.custom(a, 4.6f, [=](V3 q) { V3 l = q - a; float r = len(l); return std::max(std::fabs(r - 3.9f) - .42f, dot(l, up) - .9f) * .9f; }); m.cone(a + d * 3.8f + up * .6f, a + d * 10 + up * .3f, .85f, .7f); m.group(); m.use(WD); m.cone(a + d * 9.6f + up * .3f, e, 1.05f, 1.2f); m.group(); m.use(IR); m.tor(e + d * .9f, V(1, .2f, 0), 1.1f, .32f); m.group(.3f); m.use(MEL); m.ell(a + up * .2f, V(3.2f, 3.2f, 1.0f), frameZ(up)); m.cone(a + V(2.6f, -1.6f, -2.0f), a + V(2.8f, -1.6f, -5.6f), .9f, .55f).k(.6f); m.sph(a + V(2.8f, -1.6f, -5.8f), .85f).k(.5f); }
  place(m, .96f, V(-1, 0, 0));
}

// ---------- canio con volante ----------
static void valvula(Model& m) {
  int IR = m.mat(mGround(mIron(hex(0x585a66), hex(0xa04a1a), .42f), 6, .5f)), DK = m.mat(mGround(mIron(hex(0x3c3e4a), hex(0x86381a), .45f), 6, .5f)), BZ = m.mat(mCopper(hex(0xc89434), hex(0x5a3a10), hex(0x3f8a78), .3f, 44)), RD = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.w, .5f, 4) * .5f + .5f; s.col = mix(hex(0x8a141a), hex(0xd83a34), n); float ch = sstep(.62f, .67f, n + .12f * fbm(c.w, 1.8f, 2)); s.col = mix(s.col, hex(0x5a3a34), ch); s.spec = .5f * (1 - ch); s.gloss = 26; return s; }), MEL = m.mat(mMelaza());
  Bone o; m.group(); m.use(IR); m.cyl(V(0, 0, -.5f), V(0, 0, 43), 3.1f, 3.1f).bumpy(.12f, .5f); auto fl = [&](float z) { m.group(); m.use(DK); lathe(m, o, VP{{4.9f, z - 1.6f}, {5.1f, z - 1.2f}, {5.1f, z - .25f}, {4.7f, z - .1f}, {4.7f, z + .1f}, {5.1f, z + .25f}, {5.1f, z + 1.2f}, {4.9f, z + 1.6f}}, .1f); m.group(); m.use(IR); m.custom(V(0, 0, z), 5.6f, [=](V3 q) { float st = 2 * PI / 8, a = std::atan2(q.y, q.x) - .2f; a -= st * std::round(a / st); float h = hyp(q.x, q.y); V3 l(h * std::cos(a) - 4.1f, h * std::sin(a), q.z - z); return std::max(hyp(l.x, l.y) - .75f, std::fabs(l.z) - 2.3f); }); }; fl(6.5f); fl(32.5f);
  // cuerpo de la valvula y volante rojo de frente
  m.group(.8f); m.use(IR); m.ell(V(0, 0, 19), V(5.6f, 5.6f, 6.8f)).bumpy(.15f, .5f); m.cyl(V(3, 0, 19), V(7.4f, 0, 19), 3.6f, 3.0f, .4f); m.group(); m.use(DK); m.cyl(V(7, 0, 19), V(8.4f, 0, 19), 4.0f, 4.0f, .25f); rivets(m, {rotY(90), V(8.4f, 0, 19)}, 3.2f, 0, 6, .55f); m.group(); m.use(BZ); m.cyl(V(8, 0, 19), V(12.6f, 0, 19), 1.2f, 1.0f, .15f);
  { Bone w = {rotZ(-7) * rotY(84), V(11.4f, 0, 19)}; m.group(.5f); m.use(RD); m.tor(w(0, 0, 0), w.dir(V(0, 0, 1)), 8.6f, 1.05f); for (int i = 0; i < 5; i++) { float a = i * 2 * PI / 5 + .3f; tube(m, {w(std::cos(a) * 1.4f, std::sin(a) * 1.4f, .4f), w(std::cos(a + .16f) * 5, std::sin(a + .16f) * 5, .9f), w(std::cos(a) * 8.4f, std::sin(a) * 8.4f, 0)}, .95f, .72f); } m.cyl(w(0, 0, -.7f), w(0, 0, 1.4f), 2.2f, 1.9f, .3f); m.group(); m.use(BZ); m.cyl(w(0, 0, 1.2f), w(0, 0, 2.6f), 1.05f, .95f, .2f); }
  // manometro
  { V3 c(5.6f, 3.4f, 38.2f), e = norm(V(.97f, .16f, .14f)); m.group(); m.use(BZ); m.cap(V(2, 1.6f, 37.2f), c - e * 1.4f - V(0, 0, .6f), .8f); m.cyl(c - e * 1.0f, c + e * 1.0f, 4.5f, 4.5f, .35f); m.cyl(c + e * .2f, c + e * 3, 3.65f, 3.65f).sub().mat_(0); int DI = m.mat([=](const Ctx& k) { Surf s; V3 l = k.w - c; float y = l.y, z = l.z, r = hyp(y, z), a = std::atan2(y, z); s.col = hex(0xf0e6c8); float t = std::fabs(fractf(a * 8 / (2 * PI)) - .5f); if (r > 2.5f && t > .33f && std::fabs(a) < 2.4f) s.col = hex(0x2a2028); if (a > .7f && a < 2.4f && r > 2.2f && r < 3.4f) s.col = hex(0xd0282a); float hd = segT(y, z, -.5f, .3f, 2.5f, -.7f, .55f, .28f); if (hd < 0) s.col = hex(0x120c12); s.spec = .6f; s.gloss = 50; return s; }); m.group(); m.use(DI); m.cyl(c - e * .5f, c + e * .55f, 3.6f, 3.6f); }
  // codo de arriba y perdida de melaza en la brida
  m.group(.3f); m.use(IR); m.sph(V(0, 0, 42.2f), 3.6f); m.cyl(V(0, 0, 42.4f), V(0, -7.0f, 42.4f), 3.1f, 3.1f); m.group(); m.use(DK); m.cyl(V(0, -6.0f, 42.4f), V(0, -7.6f, 42.4f), 4.8f, 4.8f, .2f); m.group(.4f); m.use(MEL); m.bez(cyli(-20, 5.0f, 32), cyli(-20, 5.2f, 29), cyli(-22, 3.4f, 24), .9f, .6f); m.sph(cyli(-22, 3.6f, 23.4f), .9f).k(.4f); m.bez(cyli(30, 5.0f, 6), cyli(30, 5.2f, 4), cyli(30, 4.4f, .3f), .8f, .9f); m.ell(V(5.5f, 2.0f, 0), V(3.0f, 4.4f, .5f)).k(.5f);
  place(m, .96f, V(-1, 1.4f, 0));
}

// ---------- sombrero sobre alpargatas ----------
static void sombrero(Model& m) {
  int HAT = m.mat([](const Ctx& c) { Surf s; float a = std::atan2(c.l.y, c.l.x), r = hyp(c.l.x, c.l.y); float w = std::sin(a * 34) * .5f + std::sin(r * 5.5f) * .5f; float n = fbm(c.l, .3f, 4) * .5f + .5f; s.col = mix(hex(0x5a3c1c), hex(0xecd08a), sat(.55f + .34f * w + (n - .5f) * 1.0f)); s.bump = .12f * w + .1f * n; s.spec = .06f; return s; }), RB = m.mat(mCloth(hex(0x8a2a2c), hex(0x2a1012), 2.4f, .4f)), YU = m.mat([](const Ctx& c) { Surf s; float t = std::sin(c.w.z * 7.0f) * .5f + .5f, n = std::sin((c.w.x + c.w.y) * 5) * .5f + .5f; s.col = mix(hex(0x6a4a28), hex(0xdcb878), .4f * t + .6f * n); s.bump = .15f * n; s.spec = .03f; return s; }), LO = m.mat(mGround(mCloth(hex(0x34508e), hex(0x141828), 2.8f, .42f), 2, .2f)), IN = m.mat(mPlain(hex(0x140c10), 0));
  // alpargatas juntas, de perfil, con las puntas asomando a la izquierda
  for (int k = 0; k < 2; k++) { Bone f = k ? Bone{rotZ(-94), V(-1.0f, -8.4f, 0)} : Bone{rotZ(-60), V(6.4f, -4.6f, 0)}; auto fp = [=](V3 l, float g) { float t = sat((l.x + 5) / 10); float w = mixf(1.8f, 2.35f, sstep(.1f, .75f, t)); float cx = clampf(l.x, -5 + w, 5 - 2.2f); return hyp(l.x - cx, l.y) - w - g; };
    m.group(); m.use(YU); m.custom(f(0, 0, .8f), 6.0f, [=](V3 q) { V3 l = f.r.inv(q - f.o); return std::max(fp(l, .22f), std::fabs(l.z - .8f) - .8f) * .9f; });
    m.group(.3f); m.use(LO); m.custom(f(0, 0, 2.4f), 6.4f, [=](V3 q) { V3 l = f.r.inv(q - f.o); float t = sat((l.x + 5) / 10), h = mixf(4.1f, 2.3f, sstep(.30f, 1.0f, t)) - .9f * sstep(.30f, .05f, std::fabs(t - .32f)); float d2 = fp(l, 0); return std::max((hyp(std::max(0.f, 1 + d2 / 1.9f), std::max(0.f, l.z - 1.2f) / h) - 1) * 1.5f, 1.0f - l.z); });
    m.custom(f(-1.4f, 0, 4), 6, [=](V3 q) { V3 l = f.r.inv(q - f.o); float e = hyp(std::max(std::fabs(l.x + 1.5f) - 1.5f, 0.f), l.y) - 1.25f; return std::max(e, 1.6f - l.z); }).sub(.2f).mat_(0); m.group(); m.use(IN); m.ell(f(-1.5f, 0, 1.7f), V(2.7f, 1.2f, .5f), f.r);
    m.group(); m.use(YU); m.cap(f(3.6f, -1.5f, 2.0f), f(3.6f, 1.5f, 2.0f), .3f); }
  // sombrero: ala gastada; la izquierda sobre los talones, la derecha en el piso
  Bone ht = {rotZ(8) * rotX(-13) * rotY(17), V(-1.0f, 3.6f, 4.7f)}; m.group(); m.use(HAT); m.custom(ht(0, 0, 0), 14.0f, [=](V3 q) { V3 l = ht.r.inv(q - ht.o); float r = hyp(l.x, l.y), a = std::atan2(l.y, l.x); float zc = -.010f * r * r + .9f * std::cos(2 * a + .4f) * sq(r / 12); float R = 10.8f + .6f * std::sin(a * 5 + 1) + .45f * std::sin(a * 13); if (a > -1.2f && a < -.75f) R -= 3.0f * std::sin((a + 1.2f) / .45f * PI); float d = std::max(std::fabs(l.z - zc) - .42f, r - R); return d * .8f; });
  m.custom(ht(0, 0, 3), 8.0f, [=](V3 q) { V3 l = ht.r.inv(q - ht.o); float z = l.z, a = std::atan2(l.y, l.x), R = 5.6f - .16f * z - .25f * std::cos(2 * a); float dent = 1.5f * std::exp(-sq(l.y / 1.7f)) * sstep(-5, 3, l.x); return smaxf(hyp(l.x, l.y) - R, std::max(z - 6.4f + dent, -.8f - z), 1.8f) * .8f; }).k(1.2f).bumpy(.25f, .4f); m.group(); m.use(RB); m.tor(ht(0, 0, 1.4f), ht.dir(V(0, 0, 1)), 5.4f, .78f); tube(m, {ht(1.6f, 5.4f, 1.4f), ht(3.4f, 7.4f, 1.2f), ht(5.0f, 9.0f, .3f), ht(7.2f, 9.6f, -.8f)}, .75f, .55f);
  // ramito de azahar en la cinta
  { int FL = m.mat(mPlain(hex(0xfff4e0), .2f, 10)), GR = m.mat(mPlain(hex(0x5c7a2a), .2f, 10)), YE = m.mat(mPlain(hex(0xe0b038), .1f, 6)); V3 p = ht(5.7f, -2.6f, 1.8f); m.group(); m.use(GR); m.ell(p + V(.3f, -1.6f, -.3f), V(.4f, 1.4f, .6f), rotX(30)); m.ell(p + V(.3f, 1.5f, -.5f), V(.4f, 1.3f, .6f), rotX(-25)); for (int k = 0; k < 2; k++) { V3 c = p + V(.6f, k * 1.7f - .8f, k * .9f); m.group(); m.use(FL); for (int i = 0; i < 5; i++) { float a = i * 2 * PI / 5; m.ell(c + V(0, std::cos(a) * .85f, std::sin(a) * .85f), V(.35f, .62f, .62f)); } m.group(); m.use(YE); m.sph(c + V(.35f, 0, 0), .42f); } }
  place(m, 1.06f, V(-1, 0, 0));
}

// ---------- escritorio con libros de cuentas ----------
static void libro(Model& m, Bone b, V3 h, V3 tapa, V3 lomo, float sd) {
  int T = m.mat([=](const Ctx& c) { Surf s; float n = fbm(c.w + V3(sd), .5f, 4) * .5f + .5f; V3 l = b.r.inv(c.w - b.o); s.col = mix(tapa * .55f, tapa * 1.25f, n); if (std::fabs(std::fabs(l.y) - h.y * .62f) < .35f) s.col = hex(0xc89a3c); s.spec = .3f; s.gloss = 18; s.bump = .06f * n; return s; }), P = m.mat([=](const Ctx& c) { Surf s; V3 l = b.r.inv(c.w - b.o); float n = std::sin(l.z * 14) * .5f + .5f; s.col = mix(hex(0xa08c68), hex(0xf0e2bc), n * .6f + .4f * (fbm(c.w, .5f, 2) * .5f + .5f)); s.spec = .03f; return s; }), LM = m.mat(mLeather(lomo, lomo * .4f));
  m.group(); m.use(P); m.box(b(0, 0, 0), V(h.x - .5f, h.y - .4f, h.z - .3f), b.r, .1f); m.group(); m.use(T); m.box(b(0, 0, h.z - .2f), V(h.x, h.y, .28f), b.r, .15f); m.box(b(0, 0, -h.z + .2f), V(h.x, h.y, .28f), b.r, .15f); m.group(); m.use(LM); m.cyl(b(h.x - .5f, -h.y, 0), b(h.x - .5f, h.y, 0), h.z, h.z, .3f);
}
static void escritorio(Model& m) {
  Bone o = {rotZ(-13), V(-5, 0, 0)}; auto W = [&](int ax, float sd, float k = 1) { return m.mat(mGround(mWood(hex(0x2e160e) * k, hex(0x9a5c34) * k, ax, 1.0f, sd, .28f), 5, .5f)); }; int WY = W(1, 1), WT = W(1, 6, 1.2f), WZ = W(2, 2), WD = W(1, 4, 1.05f), DK = m.mat(mPlain(hex(0x0e0808), 0)), BZ = m.mat(mCopper(hex(0xd8a83c), hex(0x6a4614), hex(0x3f8a78), .2f, 50));
  auto bx = [&](V3 c, V3 h, float r = .2f) { return &m.box(o(c), h, o.r, r); };
  m.group(); m.use(WT); bx(V(0, 0, 22.4f), V(12.4f, 29.4f, 1.1f), .5f); m.group(); m.use(WY); bx(V(0, 0, 20.6f), V(11.4f, 28.2f, .8f), .3f); m.group(); m.use(WZ); bx(V(-8, 0, 11), V(1, 12, 9)); 
  int GR = m.mat(mStain(mLeather(hex(0x2c5a40), hex(0x16302a)), hex(0x120c10), .2f, .5f)); m.group(); m.use(GR); bx(V(.6f, 2, 23.5f), V(9.4f, 15, .25f), .1f);
  for (float s : {-1.f, 1.f}) { m.group(); m.use(WZ); bx(V(0, s * 19.6f, 10.6f), V(10.8f, 8.2f, 9.8f), .3f); m.group(); m.use(WY); bx(V(0, s * 19.6f, 1.0f), V(11.6f, 8.9f, 1.1f), .4f); for (int i = 0; i < 3; i++) { bool op = s > 0 && i == 0; float z = 17.2f - i * 5.6f, x = op ? 14.6f : 10.8f; m.group(); m.use(WD); if (op) { bx(V(12.4f, s * 19.6f, z - .3f), V(2.6f, 6.6f, 2.0f), .2f); bx(V(12.4f, s * 19.6f, z + 1), V(2.2f, 6.0f, 2.0f), .1f)->sub().mat_(0); } bx(V(x, s * 19.6f, z), V(.7f, 7.2f, 2.4f), .3f); m.group(); m.use(BZ); m.cap(o(x + 1.7f, s * 19.6f - 1.7f, z - .2f), o(x + 1.7f, s * 19.6f + 1.7f, z - .2f), .42f); for (float e : {-1.7f, 1.7f}) m.cap(o(x + .5f, s * 19.6f + e, z + .1f), o(x + 1.7f, s * 19.6f + e, z - .2f), .42f); } }
  { int PA = m.mat(mNoise(hex(0xb8a47c), hex(0xfff2d0), .8f, .1f)); m.group(); m.use(PA); m.box(o(13.0f, 17.4f, 20.0f), V(1.6f, 2.6f, .14f), o.r * rotX(14) * rotY(-24)); m.box(o(13.4f, 21.6f, 19.6f), V(1.8f, 2.4f, .14f), o.r * rotX(-22) * rotY(-40)); }
  // pila de libros de cuentas a la izquierda
  libro(m, {o.r * rotZ(6), o(-1, -19.6f, 25.0f)}, V(6.4f, 7.8f, 1.6f), hex(0x5a1a1c), hex(0x9a5c34), 1); libro(m, {o.r * rotZ(-5), o(-1.4f, -19.0f, 28.1f)}, V(6.0f, 7.2f, 1.45f), hex(0x24386a), hex(0x7a4a28), 2); libro(m, {o.r * rotZ(12), o(-1.4f, -20.0f, 30.8f)}, V(5.4f, 6.6f, 1.2f), hex(0x2c5a40), hex(0x5a3420), 3);
  // libro abierto en atril: renglones y nombres tachados
  { Bone b = {o.r * rotY(56), o(-.6f, 1.6f, 27.4f)}; int PG = m.mat([=](const Ctx& c) { Surf s; V3 l = b.r.inv(c.w - b.o); float u = l.y, v = -l.x, n = fbm(c.w, .4f, 3) * .5f + .5f; s.col = mix(hex(0xc4b088), hex(0xfff2d0), sat(n * 1.3f)); float ln = std::fabs(fractf(v / 1.15f) - .5f); float au = std::fabs(u); if (au > 1.0f && au < 7.4f && std::fabs(v) < 4.4f) { int k = (int)std::floor(v / 1.15f); float w = 2.6f + 3.6f * hash3(k, u > 0, 7); if (ln < .24f && au - 1.0f < w) s.col = mix(s.col, hex(0x2a2438), .75f); if (hash3(k, u > 0, 11) > .45f && std::fabs(ln) < .12f && au - 1.0f < w + .7f) s.col = hex(0xb8201c); } if (au < .5f) s.col = s.col * .55f; s.spec = .05f; return s; }), CV = m.mat(mLeather(hex(0x5a1a1c), hex(0x240a0c)));
    m.group(); m.use(CV); m.box(b(0, 0, -.5f), V(5.6f, 9.0f, .35f), b.r, .15f); m.group(); m.use(PG); m.custom(b(0, 0, .4f), 10.5f, [=](V3 q) { V3 l = b.r.inv(q - b.o); float h = .35f + .75f * std::sin(sat(std::fabs(l.y) / 8.4f) * PI * .92f); return std::max(std::max(std::fabs(l.x) - 5.0f, std::fabs(l.y) - 8.3f), std::fabs(l.z - h * .5f + .2f) - h * .5f - .2f) * .8f; }); m.group(); m.use(WZ); m.box(o(-3.4f, 1.6f, 25.4f), V(1.0f, 6, 2.4f), o.r * rotY(20), .2f); m.box(o(3.0f, 1.6f, 24.2f), V(.8f, 8, .6f), o.r, .2f); }
  // tintero, pluma y sello
  { V3 p = o(2, 18.6f, 23.4f); int GL = m.mat(mPlain(hex(0x1c2450), 1, 50)), FE = m.mat(mFiber(hex(0x8a8290), hex(0xf4ecdc), 2.0f, .2f, .2f)); m.group(); m.use(BZ); lathe(m, {I3, p}, VP{{3.6f, 0}, {3.8f, .5f}, {3.4f, .9f}}, .15f); m.group(); m.use(GL); lathe(m, {I3, p + V(0, 0, .8f)}, VP{{2.0f, 0}, {2.2f, 1.4f}, {1.3f, 2.4f}, {1.4f, 3.0f}, {.9f, 3.0f}}, .15f); m.group(); m.use(FE); Leaf L; L.a = p + V(0, .2f, 3.0f); L.b = p + V(.4f, 2.2f, 8.0f); L.c = p + V(.2f, 6.2f, 11.0f); L.w = 1.25f; L.th = .22f; L.base = .15f; L.tipK = 3; leaf(m, L); }
  { V3 p = o(3, 25.4f, 23.4f); m.group(); m.use(WZ); lathe(m, {I3, p}, VP{{1.9f, 0}, {1.9f, 1.0f}, {.8f, 1.6f}, {.7f, 2.8f}, {1.3f, 3.8f}, {.9f, 4.8f}}, .2f); }
  { int CO = m.mat(mCopper(hex(0xd0c8b8), hex(0x6a6470), hex(0x504a50), .25f, 50)); m.group(); m.use(CO); for (int i = 0; i < 5; i++) m.cyl(o(7.4f, 14.6f + .15f * (i & 1), 23.5f + i * .62f), o(7.4f, 14.6f + .15f * (i & 1), 24.0f + i * .62f), 1.35f, 1.35f, .1f); m.cyl(o(8.4f, 17.6f, 23.5f), o(8.4f, 17.6f, 24.0f), 1.35f, 1.35f, .1f); }
  place(m, .955f); (void)DK;
}

// ---------- velas en el piso ----------
static void velas(Model& m, int f) {
  int WX = m.mat(mGround(mWax(hex(0xa8988c), hex(0xf2e8d8)), 1.0f, .35f)), CO = m.mat(mPlain(hex(0x120a0a), 0)); Rng R(5);
  m.group(.6f); m.use(WX); m.ell(V(.5f, 0, .1f), V(4.6f, 6.4f, .75f)).bumpy(.3f, .5f); m.ell(V(2, 4.4f, .1f), V(2.6f, 3.2f, .6f)).k(.6f); m.ell(V(2.5f, -5.0f, .1f), V(2.4f, 2.8f, .6f)).k(.6f);
  static const float C[5][4] = {{-1.4f, -1.3f, 6.4f, 1.35f}, {.6f, -4.7f, 4.0f, 1.25f}, {.4f, 4.1f, 3.5f, 1.25f}, {2.4f, 1.45f, 1.7f, 1.3f}, {1.6f, 6.2f, 1.5f, 1.1f}}; for (int i = 0; i < 5; i++) { float g = ((i + f) & 1) ? .3f : 1.f; vela(m, V(C[i][0], C[i][1], .2f), C[i][3], C[i][2], WX, CO, i == 4 ? 0 : g, g > .5f ? -.45f : .6f); }
}

static void build(Model& m, const std::string& f, float) {
  int n = f.back() >= '0' && f.back() <= '9' ? f.back() - '0' : 0; auto is = [&](const char* k) { return f.rfind(k, 0) == 0; };
  if (is("o_arbol")) arbol(m);
  else if (is("o_cania")) cania(m, n);
  else if (is("o_maceta")) maceta(m);
  else if (is("o_palma")) palma(m);
  else if (is("o_estatua")) estatua(m);
  else if (is("o_candelabro")) candelabro(m, n);
  else if (is("o_reloj")) reloj(m);
  else if (is("o_silla")) silla(m);
  else if (is("o_tacho")) tacho(m);
  else if (is("o_valvula")) valvula(m);
  else if (is("o_sombrero")) sombrero(m);
  else if (is("o_escritorio")) escritorio(m);
  else if (is("o_vela")) velas(m, n);
}
int main(int c, char** v) { Config cf; cf.name = "escena2"; cf.ppu = 2; for (auto s : {"o_arbol", "o_cania0", "o_cania1", "o_maceta", "o_palma", "o_estatua", "o_candelabro0", "o_candelabro1", "o_reloj", "o_silla", "o_tacho", "o_valvula", "o_sombrero", "o_escritorio", "o_vela0", "o_vela1"}) cf.frames.push_back({s, 1}); return runMain(c, v, cf, build); }
