// Proyectiles: lo que tiran los enemigos y las armas. Todo centrado en el origen y visto a la altura de los ojos.
// q: contrast=1.04 sat=1.06 sharpen=0.3 dither=0.03
#include "objcomun.hpp"
using namespace sc;
static const V3 V0;  // camara "la que toque": los materiales miran VISTA()

// cania encendida que vuela hacia +X: tallo con nudos, punta carbonizada y fuego que se va para atras
static void cania(Model& m, int n) {
  int CA = m.mat([](const Ctx& c) { Surf s; float x = c.w.x, nd = std::fabs(std::fmod(x + 40.6f, 4.6f) - 2.3f), h = noise(V3(c.l.x * 2.2f, c.l.y * 2.2f, x * 0.2f)); float q = sstep(-3.5f, 4.5f, x + 1.8f * noise(c.w * 0.8f)); s.col = mix(pal(CANAVERAL, 13 + 1.2f * h - 5 * sstep(0.45f, 0.15f, nd)), pal(MELAZA, 2.5f + 2 * h), q); s.bump = 0.3f * sstep(0.7f, 0.2f, nd); s.spec = 0.4f * (1 - q); s.gloss = 22; float br = noise(c.w * 1.3f + V3(5)); if (q > 0.55f && br > 0.18f) return luz(BRASA, 6 + 9 * br); return s; });
  int PU = m.mat(mTono(BAGAZO, 13, 15, 1.2f)); m.group(); m.use(CA); m.cyl(V3(-13, 0, 0), V3(9.4f, 0, 0), 1.45f, 1.5f, 0.2f); for (int i = 0; i < 4; i++) m.tor(V3(-10.4f + i * 4.6f, 0, 0), V3(1, 0, 0), 1.35f, 0.42f); m.group(); m.use(PU); m.cyl(V3(-13.4f, 0, 0), V3(-12.8f, 0, 0), 1.25f);
  // hojas secas en la cola
  m.group(); m.use(m.mat(mTono(CANAVERAL, 9, 13, 0.8f))); for (int i = 0; i < 3; i++) { float a = 0.9f + i * 2.1f + n * 0.5f; V3 d(0, std::cos(a), std::sin(a)); m.bez(V3(-9.8f, 0, 0) + d * 1.2f, V3(-12.5f, 0, 0) + d * 3.0f, V3(-15.6f, 0, 0) + d * (2.4f + 0.6f * ((i + n) & 1)), 0.6f, 0.2f); }
  // cabeza de fuego y lenguas hacia atras
  int FU = m.mat([](const Ctx& c) { float f = sat(dot(c.n, VISTA())); V3 q = c.w; float n = noise(V3(q.x * 0.28f, q.y * 0.7f, q.z * 0.7f)); float t = 15.5f - 7.5f * std::pow(1 - f, 1.2f) - 0.62f * std::max(0.f, 7.5f - q.x) + 2.4f * n; return luz(BRASA, clampf(t, 3.5f, 15)); });
  m.group(); m.use(FU); m.ell(V3(9.6f, 0, 0.1f), V3(3.6f, 2.7f, 2.8f)); float w = n ? 1.f : -1.f; for (int i = 0; i < 6; i++) { float a = i * PI / 3 + (n ? 0.5f : 0.0f); V3 d(0, std::cos(a), std::sin(a)), e(0, -std::sin(a), std::cos(a)); float L = 9.5f + 4 * hash1(i * 3 + n * 7); V3 p0 = V3(9.4f, 0, 0) + d * 1.5f, p2 = V3(9.0f - L, 0, 1.4f) + d * (1.9f + 1.5f * hash1(i + n * 5)) + e * (w * 1.1f); m.bez(p0, V3(7.4f - L * 0.4f, 0, 0.6f) + d * 3.9f + e * (-w * 0.9f), p2, 1.45f, 0.16f).k(0.7f); }
  for (int i = 0; i < 3; i++) { V3 p(-3 - 4.2f * i - 1.5f * n, (hash1(i + n * 4) - 0.5f) * 5, 1.6f + 2.4f * hash1(i + 9 + n * 3)); int CH = m.mat([=](const Ctx&) { return luz(BRASA, 12 - 2.f * i); }); m.group(); m.use(CH); m.sph(p, 0.62f - 0.06f * i); }
  m.light(V3(8, 0, 3), V3(1, 0.5f, 0.12f), 16, 1.8f);
}
// chispa de luz mala: nucleo vivo con una cola que latiguea y gira
static void chispa(Model& m, int n) {
  float g = n * 2.094f + 0.5f; auto P = [&](float r, float a) { return V3(0, r * std::cos(a + g), r * std::sin(a + g)); };
  int NU = m.mat([=](const Ctx& c) { float f = sat(dot(c.n, VISTA())); return luz(LUZMALA, clampf(15.5f - 6.5f * std::pow(1 - f, 1.2f) + 1.5f * noise(c.w * 0.9f + V3(n * 3.f)), 5, 15)); });
  auto cola = [&](float t1, float t2) { return m.mat([=](const Ctx& c) { return luz(LUZMALA, clampf(mixf(t1, t2, c.t) + 1.5f * noise(c.w * 0.8f), 2.5f, 14)); }); };
  m.group(); m.use(cola(14.5f, 9)); m.bez(P(1.0f, 0.2f), P(5.9f, 0.6f), P(5.6f, 1.75f), 2.3f, 1.1f); m.group(); m.use(cola(9.5f, 3)); m.bez(P(5.6f, 1.75f), P(6.0f, 2.5f), P(6.6f, 3.0f), 1.1f, 0.2f); m.group(); m.use(cola(11, 5)); m.bez(P(4.4f, 0.8f), P(6.6f, 1.0f), P(7.0f, 1.6f), 0.9f, 0.2f);
  m.group(); m.use(NU); m.ell(P(0.3f, 4.2f) + V3(1.2f, 0, 0), V3(2.6f, 3.0f, 2.6f), rotX((4.2f + g) * 57.3f)); static const float AN[3] = {3.5f, 4.45f, 5.2f}, LA[3] = {5.0f, 6.6f, 4.6f}; for (int i = 0; i < 3; i++) m.bez(P(1.6f, AN[i]), P(LA[i] * 0.6f, AN[i] - 0.12f), P(LA[(i + n) % 3], AN[i] + 0.22f), 1.25f, 0.18f).k(0.6f);
  int CH = m.mat([](const Ctx&) { return luz(LUZMALA, 13); }); m.group(); m.use(CH); m.sph(P(4.6f, 5.6f), 0.55f); m.sph(P(3.6f, 2.9f), 0.5f);
}
// bola de melaza fundida: grumo torcido y brillante, rajado de vetas calientes, que arrastra una orla de fuego
static void bola(Model& m, int n) {
  float w = n ? 1.f : -1.f; int ME = m.mat([=](const Ctx& c) { V3 q = c.w * 0.135f + V3(2.2f + n * 0.3f, 0.7f, 1.9f); float v = veta(q), f = sat(dot(c.n, VISTA())); const float um = 0.21f; if (v < um) return luz(BRASA, 15.5f - 9.0f * v / um - 2.5f * std::pow(1 - f, 2.f)); Surf s; s.col = pal(MELAZA, 4.6f + 6.0f * sstep(um * 1.9f, um, v) + 8.0f * std::pow(1 - f, 1.6f)); s.emit = 0.26f; s.spec = 0.40f; s.gloss = 150; return s; });
  // orla de fuego por detras, despareja y con lenguas
  LomosP p; p.o = V3(-3.5f, 0.4f * w, 0.7f); p.R = 7.4f; p.amp = 0.26f; p.f = 1.5f; p.sem = V3(6.2f, 1.1f + 0.3f * n, 3.4f); p.T = 12.0f; p.kh = 4; p.orilla = 3; p.centro = 0; bolaLomos(m, V0, p); for (int i = 0; i < 9; i++) { float a = i * 0.698f + 0.4f * hash1(i + n * 11), h = hash1(i * 3 + n * 5), g = w * (0.25f + 0.2f * h), L = 8.6f + 2.0f * h; auto P = [&](float r, float b) { return V3(-3.0f, std::cos(b) * r, std::sin(b) * r + 0.5f); }; lengua(m, V0, P(5.6f, a), P(L * 0.92f, a + g * 0.3f), P(L, a + g), 1.7f, 0.2f, BRASA, 13, 5); }
  // el grumo: cuerpo, dos bultos y chorros desparejos
  m.group(); m.use(ME); m.ell(V3(0, 0, 0), n ? V3(5.6f, 6.0f, 5.2f) : V3(5.6f, 5.3f, 5.9f), rotX(n ? 25.f : -20.f)).bumpy(0.5f, 0.24f); m.sph(V3(1.4f, -3.1f * w, 2.7f), 3.3f).k(1.8f); m.sph(V3(1.0f, 3.5f * w, -2.1f), 3.0f).k(1.8f); static const float AN[3] = {0.9f, 2.9f, 4.85f}, LA[3] = {7.8f, 7.2f, 8.4f}; for (int i = 0; i < 3; i++) { float a = AN[i] + n * 0.5f; V3 d(0, std::cos(a), std::sin(a)), e(0, -d.z, d.y); float L = LA[(i + n) % 3]; m.bez(d * 4.4f, d * 6.4f + e * (w * 0.7f), d * L + e * (w * 1.8f), 1.7f, 0.8f).k(1.5f); m.sph(d * L + e * (w * 1.8f), 1.05f).k(0.5f); }
  int GO = m.mat(mGota(V0, 14, 0.3f, 1.5f)); m.group(); m.use(GO); m.sph(V3(2, 7.4f * w, 6.4f), 0.95f); m.sph(V3(2, -8.2f * w, -4.8f), 0.85f);
}
// tarro de melaza dando vueltas en el aire
static void tacho(Model& m, int n) {
  int MET = m.mat(mBrunido(HIERRO, 11, OXIDO, 6.5f, 0.3f, 0.4f)), TR = m.mat(mCloth(pal(BAGAZO, 13), pal(BAGAZO, 7), 2.4f, 0.4f)); M3 R = rotX(-n * 90.f - 24) * rotY(18); const float H = 8.2f; V3 e = R * V3(0, 0, 1); tarro(m, VISTA(), {R, e * (-H * 0.56f)}, 3.5f, H, MET, TR, 2, true, n * 1.6f, norm(e * 0.75f + V3(0, 0, 0.55f)));
}
// descarga verde azulada: nudo de luz con brazos quebrados
static void rayo(Model& m, int n) {
  auto P = [](float r, float a) { return V3(0.8f, std::cos(a) * r, std::sin(a) * r); }; int NU = m.mat([=](const Ctx& c) { float f = sat(dot(c.n, VISTA())); return luz(LUZMALA, clampf(16 - 6.5f * std::pow(1 - f, 1.2f) + 2 * noise(c.w * 0.8f + V3(n * 4.f)), 6, 15)); }); auto arco = [&](float t1, float t2) { return m.mat([=](const Ctx& c) { float f = sat(dot(c.n, VISTA())); return luz(LUZMALA, clampf(mixf(t1, t2, c.t) - 3 * std::pow(1 - f, 1.4f), 3, 15)); }); };
  m.group(); m.use(NU); m.ell(V3(0.5f, 0, 0), V3(2.6f, 3.3f, 2.5f), rotX(n ? 70.f : 10.f)).bumpy(0.8f, 0.45f);
  // cuatro arcos que salen del nudo y se enroscan, dos gruesos y dos finos
  for (int i = 0; i < 4; i++) { bool g = !(i & 1); float a = i * 1.5708f + n * 0.95f + 0.25f * hash1(i + n * 3), r = 2.2f, w = g ? 1.35f : 0.85f; const int K = g ? 7 : 5; V3 p = P(r, a); for (int j = 1; j <= K; j++) { float u = j / (float)K; float da = (0.16f + 0.24f * u) * (1 + 0.5f * hash1(i * 9 + j + n * 5)), zig = ((j & 1) ? 1.f : -1.f) * (0.75f + 0.5f * hash1(i + j * 7 + n)); a += da; r = 2.4f + (g ? 7.0f : 5.2f) * std::pow(u, 0.8f) + zig * (0.4f + 0.5f * u); V3 q = P(r, a); float t1 = 15 - 9 * (j - 1) / (float)K, t2 = 15 - 9 * u; m.group(); m.use(arco(t1, t2)); m.cone(p, q, w * (1.05f - 0.8f * (j - 1) / K), w * (1.05f - 0.8f * u)); if (g && (j == 3 || j == 5)) { V3 e = P(r + 1.9f, a - 0.12f), e2 = P(r + 2.9f, a + 0.18f); m.group(); m.use(arco(t2 - 1, t2 - 4)); m.cone(q, e, 0.55f, 0.42f); m.cone(e, e2, 0.42f, 0.22f); } p = q; } }
  int CH = m.mat([](const Ctx&) { return luz(LUZMALA, 12); }); for (int i = 0; i < 3; i++) { m.group(); m.use(CH); m.sph(P(7.6f + 2.4f * hash1(i + n * 3), i * 2.1f + 1.1f + n), 0.55f); }
}
// bocanada de fuego: crece de 14 a 40 y se va llenando de hollin
static void aliento(Model& m, int n) {
  static const float R[4] = {5.6f, 9.6f, 13.6f, 15.8f}, T[4] = {15.5f, 13.6f, 11.6f, 9.2f}, KH[4] = {2, 4, 4, -10}, LI[4] = {0, 0, 5.4f, 6.2f}, RO[4] = {0, 0, 0.2f, 0.38f}; LomosP p; p.R = R[n]; p.amp = 0.24f + 0.03f * n; p.f = 1.35f; p.sem = V3(1.3f + 0.05f * n, 2.1f, 0.4f - 0.12f * n); p.T = T[n]; p.kh = KH[n]; p.lim = LI[n]; p.roto = RO[n]; p.centro = 3.5f; p.rs = CENIZA; p.ts = 2.6f; p.ds = 3.4f; p.brillo = 0.08f; p.esc = V3(0.8f, 1, 0.95f);
  bolaLomos(m, V0, p); const int K = 7 + n * 2; for (int i = 0; i < K; i++) { float a = i * 6.283f / K + 0.5f * (hash1(i + n * 13) - 0.5f) + n * 0.3f, g = (hash1(i * 3 + 5) > 0.5f ? 1.f : -1.f); auto P = [&](float r, float b) { return V3(0, std::cos(b) * r, std::sin(b) * r); }; float L = R[n] * (1.04f + 0.24f * hash1(i * 3 + n)); lengua(m, V0, P(R[n] * 0.72f, a), P(L * 0.98f, a + g * 0.10f), P(L * 1.04f, a + g * 0.42f), R[n] * 0.17f, 0.25f, BRASA, T[n] - 1, T[n] - 7.5f); }
}
// remache al rojo: cabeza de hongo, vastago y una estela corta
static void remacheVivo(Model& m) {
  V3 d = norm(V3(0.45f, -0.72f, 0.42f)); int CA = m.mat([](const Ctx& c) { float f = sat(dot(c.n, VISTA())); return luz(BRASA, 15.5f - 7 * std::pow(1 - f, 1.1f)); }), VA = m.mat([=](const Ctx& c) { float f = sat(dot(c.n, VISTA())); return luz(BRASA, 11.5f - 5 * (1 - f) + 1.6f * dot(c.w, d)); });
  m.group(); m.use(VA); m.cyl(d * -2.3f, d * 0.6f, 0.85f, 0.95f, 0.15f); m.group(); m.use(CA); m.ell(d * 0.9f, V3(1.75f, 1.75f, 1.35f), frameZ(d)); m.box(d * -0.6f, V3(2.5f, 2.5f, 1.2f), frameZ(d)).sub(0.1f).mat_(0);
}
// jiron de luto encendido: tira de crespon negro que se quema por el borde
static void pluma(Model& m, int n) {
  float s = n ? 1.f : -1.f; V3 A(0, -5.6f, 4.2f * s), B(0, -1.0f, -4.8f * s), C(0, 5.4f, 3.4f * s); M3 g = rotX(n ? 12.f : -16.f); auto eje = [=](float t) { return g * bezp(A, B, C, t); }; auto cerca = [=](V3 q, float& t, float& u) { float bd = 1e9; for (int i = 0; i <= 24; i++) { float k = i / 24.f; float d = dot(q - eje(k), q - eje(k)); if (d < bd) { bd = d; t = k; } } V3 T = norm(eje(std::min(1.f, t + 0.03f)) - eje(std::max(0.f, t - 0.03f))), N(0, -T.z, T.y); u = dot(q - eje(t), N); };
  auto ancho = [=](float t) { return (3.7f * std::sin(PI * std::min(1.f, t * 0.86f + 0.10f)) + 0.35f) * (1 + 0.20f * std::sin(t * 19 + n) + 0.14f * std::sin(t * 41)); };
  int TE = m.mat([=](const Ctx& c) { float t, u; cerca(c.w, t, u); float w = ancho(t), e = w - std::fabs(u) + 0.5f * noise(c.w * 1.1f), q = e - 1.9f * sstep(0.45f, 1.0f, t); if (q < 0.45f) return luz(BRASA, clampf(8.5f + 6 * sstep(0.45f, -1.4f, q) + 2 * noise(c.w * 0.9f), 6, 15)); if (q < 0.85f) return luz(BRASA, 3); Surf s; float p = std::sin(u * 2.7f + std::sin(t * 9)) * 0.5f + 0.5f; s.col = pal(CENIZA, 2.0f + 4.6f * p); s.spec = 0.12f; s.gloss = 14; s.bump = 0.2f * p; return s; });
  m.group(); m.use(TE); m.custom(V3(), 9.5f, [=](V3 q) { float t, u; cerca(V3(0, q.y, q.z), t, u); V3 e = eje(t); float x = q.x - 0.9f * std::sin(t * 7 + n * 1.5f) - 0.35f * std::sin(u * 2.2f); float d2 = len(V3(0, q.y - e.y, q.z - e.z)); float fin = std::max(0.f, d2 - std::fabs(u)); return std::max(std::fabs(u) + fin * 0.6f - ancho(t), std::fabs(x) - 0.45f) * 0.5f; });
  // fuego en la punta
  V3 p = eje(0.96f); llama(m, V0, p + V3(0.4f, -0.3f, -0.6f), norm(V3(0, 0.35f + 0.2f * s, 1)), 5.0f, 1.3f, n * 2.2f, BRASA); int CH = m.mat([](const Ctx&) { return luz(BRASA, 11.5f); }); m.group(); m.use(CH); m.sph(eje(0.3f) + V3(1, 0.6f, 3.9f * s), 0.5f); m.sph(eje(0.62f) + V3(1, -0.4f, -3.4f * s), 0.5f);
}
static void build(Model& m, const std::string& f, float) {
  int n = f.back() - '0'; auto es = [&](const char* k) { return f.find(k) != std::string::npos; };
  if (es("cania")) cania(m, n); else if (es("chispa")) chispa(m, n); else if (es("bola")) bola(m, n); else if (es("tacho")) tacho(m, n); else if (es("rayo")) rayo(m, n); else if (es("aliento")) aliento(m, n); else if (es("remache")) remacheVivo(m); else if (es("pluma")) pluma(m, n);
}
int main(int c, char** v) {
  Config cf; cf.name = "proyectiles"; cf.ppu = 2; cf.elev = 9; cf.frames = {{"x_cania0", 5}, {"x_cania1", 5}};
  for (auto s : {"x_chispa0", "x_chispa1", "x_chispa2", "x_bola0", "x_bola1", "x_tacho0", "x_tacho1", "x_tacho2", "x_tacho3", "x_rayo0", "x_rayo1", "x_aliento0", "x_aliento1", "x_aliento2", "x_aliento3", "x_remache", "x_pluma0", "x_pluma1"}) cf.frames.push_back({s, 1});
  return runVistas(c, v, cf, build);
}
