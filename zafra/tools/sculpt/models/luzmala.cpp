// Luz mala: costillar de vaca que flota como farol, con un corazon de llama verde azulada entre las costillas.
// q: dither=0.025 contrast=1.16 sat=1.12 sharpen=0.4
#include "../sculpt.hpp"
using namespace sc;

static V3 VIEW(1, 0, 0);           // hacia la camara de la foto en curso
static const Model* MD = nullptr;  // para medir aristas y rincones dentro de los materiales
static V3 CO; static float RCO = 5; // corazon: centro y radio
static float OSC = 0, CON = 0; static int SEM = 0;  // apagada (hueso casi negro), contraluz del estallido, semilla de la llama

static float nc(V3 p, float fr, int oct = 4, float k = 2) { return sat(fbm(p, fr, oct) * k * 0.5f + 0.5f); }
static float filo(V3 p, V3 n, float e) { return sat((MD->dist(p - n * e) + e) / e); }
static float hueco(V3 p, V3 n, float e) { return sat((e - MD->dist(p + n * e)) / e); }
static V3 mala(float k) { static const V3 c[6] = {hex(0x04383c), hex(0x0a7a70), hex(0x22c49a), hex(0x78f0b8), hex(0xc0ffd8), hex(0xf6fff4)}; k = sat(k) * 5; int i = std::min(4, (int)k); return mix(c[i], c[i + 1], k - i); }
static Surf luz(V3 col, float e = 1.2f) { Surf s; s.col = col; s.emit = e; s.spec = 0; s.gloss = 1; return s; }
static V3 sombra(V3 col) { return mix(col, V3(col.x * 0.055f, col.y * 0.06f, col.z * 0.13f), OSC); }

// hueso viejo: crema con vetas a lo largo, sarro en rincones y grietas; b = marco propio para que el dibujo viaje con la pieza
static int hueso(Model& m, Bone b, V3 osc, V3 cl, float sd = 0) {
  return m.mat([=](const Ctx& c) { V3 l = b.r.inv(c.w - b.o) + V3(sd * 7.3f, sd * 3.1f, sd * 11.7f); Surf s; float a = nc(l, 0.17f, 3, 2.4f), v = nc(V3(l.x * 1.8f, l.y * 0.5f, l.z * 0.5f), 0.6f, 3, 2.4f), e = filo(c.w, c.n, 0.7f), h = hueco(c.w, c.n, 1.5f), arr = c.n.z * 0.5f + 0.5f; V3 col = mix(osc, cl, sat(0.02f + a * 0.42f + v * 0.24f + arr * 0.40f)); col = mix(col, hex(0x4a3630), sstep(0.68f, 0.84f, nc(l + V3(3, 8, 1), 0.33f, 3, 2.6f)) * 0.75f);
    col = mix(col, hex(0xe8dcc0), sstep(0.5f, 1.f, e) * 0.22f) * (1 - 0.66f * h); float haz = dot(c.n, norm(CO - c.w)); col = col * (1 - CON * sstep(0.1f, -0.6f, haz)); s.col = sombra(col); s.spec = 0.16f * (1 - OSC); s.gloss = 14; s.bump = 0.10f * v; return s; });
}
struct Mats { int vert, taba, trapo, trapo2, crin, llama, rayo, chispa, punto, alambre; };
static Mats K; static const V3 HO = hex(0x5c4c46), HC = hex(0xc6b698);
static void materiales(Model& m) {
  K.vert = m.mat([](const Ctx& c) { Surf s; float a = nc(c.l, 0.4f, 3, 2.4f), h = hueco(c.w, c.n, 1.2f), arr = c.n.z * 0.5f + 0.5f; V3 col = mix(hex(0x4c3e3c), hex(0xb4a486), sat(a * 0.30f + 0.10f + arr * 0.58f)) * (1 - 0.62f * h); s.col = sombra(col * (1 - 0.6f * CON * sstep(0.1f, -0.6f, dot(c.n, norm(CO - c.w))))); s.spec = 0.12f * (1 - OSC); s.gloss = 12; s.bump = 0.12f * a; return s; });
  K.taba = m.mat([](const Ctx& c) { Surf s; float a = nc(c.l, 0.6f, 3, 2.2f), h = hueco(c.w, c.n, 0.9f); s.col = sombra(mix(hex(0x5c4c48), hex(0xcabc9c), sat(a * 0.5f + 0.22f + 0.45f * c.n.z)) * (1 - 0.65f * h)); s.spec = 0.25f * (1 - OSC); s.gloss = 18; return s; });
  auto trapo = [](V3 osc, V3 cl) { return [=](const Ctx& c) { Surf s; float a = nc(c.w, 0.26f, 3, 2.4f), w = std::sin(c.w.z * 4.5f) * std::sin((c.w.x + c.w.y) * 4.5f), h = hueco(c.w, c.n, 1.3f); s.col = sombra(mix(osc, cl, a) * (0.92f + 0.10f * w) * (1 - 0.5f * h)); s.spec = 0.02f; s.gloss = 4; s.bump = 0.15f * a; return s; }; };
  K.trapo = m.mat(trapo(hex(0x54444e), hex(0xc4aeb0))); K.trapo2 = m.mat(trapo(hex(0x4a1c1c), hex(0xb0523e)));
  K.crin = m.mat([](const Ctx& c) { Surf s; float a = nc(V3(c.l.x * 3, c.l.y * 3, c.l.z * 0.3f), 0.8f, 2); s.col = sombra(mix(hex(0x20161a), hex(0x74584a), a)); s.spec = 0.4f * (1 - OSC); s.gloss = 20; return s; });
  // llama: calor medido en la pantalla y estirado hacia arriba, con vetas que suben; cada lengua lleva su borde oscuro
  auto veta = [](V3 d) { V3 w(d.x, d.y, d.z * 0.30f - SEM * 2.1f); w.y += 1.6f * noise(w + V3(9.1f), 0.35f); return nc(w + V3(SEM * 1.3f), 0.40f, 3, 3.0f); };
  K.llama = m.mat([=](const Ctx& c) { V3 d = c.w - CO, q = d - VIEW * dot(d, VIEW); float z = q.z, h2 = std::max(0.f, dot(q, q) - z * z), zz = z > 0 ? z * 0.50f : z * 0.95f, rho = std::sqrt(h2 + zz * zz) / RCO, bor = 1 - sat(dot(c.n, VIEW)); return luz(mala(1.24f - 0.66f * rho - 0.58f * veta(d) * (0.16f + rho) - 0.34f * std::pow(bor, 1.7f)), 1.25f); });
  K.rayo = m.mat([=](const Ctx& c) { V3 d = c.w - CO, q = d - VIEW * dot(d, VIEW); float L = len(q); return luz(mala(1.34f - 0.050f * L - 0.30f * veta(d) * sat(L / 12) - 0.16f * std::pow(1 - sat(dot(c.n, VIEW)), 1.5f)), 1.25f); });
  K.chispa = m.mat([](const Ctx& c) { return luz(mala(0.35f + 0.5f * sat(dot(c.n, VIEW))), 1.2f); });
  K.punto = m.mat([](const Ctx& c) { return luz(mala(0.30f + 0.55f * sat(dot(c.n, VIEW))), 1.0f); });
  K.alambre = m.mat([](const Ctx& c) { Surf s; float a = nc(c.w, 0.8f, 3, 2.4f); s.col = sombra(mix(hex(0x4a4c56), hex(0xa05a2a), a)); s.metal = 0.4f; s.spec = 0.4f * (1 - OSC); s.gloss = 20; return s; });
}

// ---------- piezas ----------
// tira de tela: cinta a lo largo de una curva, con borde y punta deshilachados
struct Tira { V3 a, b, c, sd; float w0, w1; int id; };
static void tira(Model& m, Tira g, int mat) {
  float L = len(g.b - g.a) + len(g.c - g.b); V3 md = bezp(g.a, g.b, g.c, 0.5f); m.group(); m.use(mat); m.custom(md, std::max(len(g.a - md), len(g.c - md)) + g.w0 + 1.0f, [=](V3 q) {
    float bt = 0, bd = 1e9; auto pr = [&](float t) { V3 e = q - bezp(g.a, g.b, g.c, t); float d = dot(e, e); if (d < bd) { bd = d; bt = t; } }; for (int i = 0; i <= 6; i++) pr(i / 6.f); float lejos = std::sqrt(bd) - g.w0 * 1.2f - L / 12 - 0.6f; if (lejos > 1.2f) return lejos; for (float st = 0.0833f; st > 0.006f; st *= 0.5f) { float t0 = bt; pr(sat(t0 - st)); pr(sat(t0 + st)); }
    V3 P = bezp(g.a, g.b, g.c, bt), t = norm(bezp(g.a, g.b, g.c, std::min(1.f, bt + 0.04f)) - bezp(g.a, g.b, g.c, std::max(0.f, bt - 0.04f))), N = norm(cross(g.sd, t)), S = cross(t, N), r = q - P; float v = dot(r, S), s = bt * L, k = dot(r, N) - 0.5f * std::sin(v * 1.7f + s * 0.35f + g.id), u = std::fabs(dot(r, t));
    float w = mixf(g.w0, g.w1, bt) * (0.85f + 0.30f * noise(V3(s, g.id * 5.f, v > 0 ? 2.f : 8.f), 0.7f)), fin = s - L + 1.8f + 2.2f * noise(V3(v * 1.3f, g.id * 3.f, 1), 0.8f); return std::max(std::max(std::max(std::fabs(v) - w, std::fabs(k) - 0.42f), u - 0.1f), fin * 0.6f) * 0.75f; });
}
// costilla en el marco b: nace en el origen, sale hacia +y local y baja. an = ancho, la = largo, corte = 1 entera. Devuelve la punta
struct Curva { V3 a, c1, md, c2, fin; V3 en(float t) const { return t < 0.4f ? bezp(a, c1, md, t / 0.4f) : bezp(md, c2, fin, (t - 0.4f) / 0.6f); } };
static Curva curva(Bone b, float an, float la) { return {b(0, 0.5f, 0), b(0, an * 0.82f, la * 0.085f), b(0, an, -la * 0.34f), b(0, an * 1.10f, -la * 0.80f), b(0, an * 0.20f, -la)}; }
// chata: ancha a lo largo del animal y fina de frente, con cabeza redonda y punta de cartilago
static V3 costilla(Model& m, Bone b, float an, float la, float gr, float corte = 1, int id = 0) {
  struct Pol { float y[13], z[13], g[13], w[13]; } P; const int N = 12; Curva k = curva(Bone{M3(), V3(0)}, an, la);
  for (int i = 0; i <= N; i++) { float t = corte * i / N; V3 p = k.en(t); P.y[i] = p.y; P.z[i] = p.z; P.g[i] = gr * (0.84f - 0.12f * t + 0.30f * sstep(0.10f, 0.f, t) + 0.14f * sstep(0.90f, 1.f, t)); P.w[i] = gr * (0.05f + 0.55f * sstep(0.02f, 0.28f, t) - 0.30f * sstep(0.70f, 1.f, t)); }
  m.group(); m.use(hueso(m, b, HO, HC, (float)id)); m.custom(b(0, an * 0.5f, -la * 0.42f), la * 0.60f + 2, [=](V3 q) { V3 l = b.r.inv(q - b.o); float ax = std::fabs(l.x); if (ax > 4) return ax - 2.6f; float bd = 1e9f, gg = 1, ww = 0;
    for (int i = 0; i < N; i++) { float ay = P.y[i], az = P.z[i], by = P.y[i + 1] - ay, bz = P.z[i + 1] - az, py = l.y - ay, pz = l.z - az, t = sat((py * by + pz * bz) / (by * by + bz * bz + 1e-6f)), ey = py - by * t, ez = pz - bz * t, d = ey * ey + ez * ez; if (d < bd) { bd = d; gg = mixf(P.g[i], P.g[i + 1], t); ww = mixf(P.w[i], P.w[i + 1], t); } }
    float dx = std::max(0.f, ax - ww); return std::sqrt(dx * dx + bd) - gg; });
  m.sph(b(k.a), gr * 1.35f).k(0.5f); V3 p = b(k.en(corte)); if (corte < 0.95f) { V3 d = norm(p - b(k.en(corte - 0.08f))), x = b.dir(V3(1, 0, 0)); m.cone(p, p + d * 2.4f + x * 0.8f, gr * 0.70f, 0.15f).k(0.3f); m.cone(p, p + d * 1.4f - x * 1.0f, gr * 0.60f, 0.15f).k(0.3f); } return p;
}
static void vertebra(Model& m, Bone b, float t, float ap) {   // cuerpo, alas y espina plana hacia arriba y atras
  m.group(); m.use(K.vert); m.ell(b(0, 0, 0), V3(1.8f, 2.4f, 2.0f) * t, b.r); m.cone(b(0, 0.8f, 0.4f), b(-0.5f, 3.6f * t, 1.3f * t), 0.95f * t, 0.65f * t).k(0.6f); m.cone(b(0, -0.8f, 0.4f), b(-0.5f, -3.6f * t, 1.3f * t), 0.95f * t, 0.65f * t).k(0.6f);
  if (ap > 0) { V3 d = norm(V3(-0.42f, 0, 1)); m.ell(b(d * (ap * 0.55f)), V3(1.35f * t, 0.72f * t, ap * 0.52f), b.r * frameZ(d)).k(0.5f); m.sph(b(d * (ap - 0.5f)), 0.95f * t).k(0.4f); }
}
static void taba(Model& m, Bone b, float t) {   // huesito: caña corta con dos nudos en cada punta
  m.group(); m.use(K.taba); m.cone(b(-2.4f * t, 0, 0), b(0, 0, 0.15f * t), 0.85f * t, 0.62f * t); m.cone(b(0, 0, 0.15f * t), b(2.4f * t, 0, 0), 0.62f * t, 0.85f * t).k(0.4f); for (int i = 0; i < 4; i++) m.sph(b((i & 1 ? 2.75f : -2.75f) * t, (i & 2 ? 0.85f : -0.85f) * t, (i & 2 ? 0.25f : -0.1f) * t), (i == 1 ? 1.15f : 1.0f) * t).k(0.45f); }
static void bollo(Model& m, V3 o, V3 r, float gz, int id, int mt) {   // trapo caido, arrugado
  Bone b{rotZ(gz), o}; m.group(); m.use(mt); m.custom(o, std::max(r.x, r.y) * 1.15f + 1, [=](V3 q) { V3 l = b.r.inv(q - b.o); float a = std::atan2(l.y / r.y, l.x / r.x), R = 0.80f + 0.20f * noise(V3(std::cos(a) * 1.6f, std::sin(a) * 1.6f, id * 4.f), 1.1f), u = std::sqrt(l.x * l.x / (r.x * r.x) + l.y * l.y / (r.y * r.y)) / R, h = r.z * std::sqrt(std::max(0.f, 1 - u * u)) * (0.58f + 0.42f * std::sin(l.y * 1.35f + 1.8f * std::sin(l.x * 0.7f + id) + id)); return std::max((u - 1) * std::min(r.x, r.y) * 0.8f, std::max(l.z - h - 0.25f, -l.z)) * 0.55f; });
}
static void corazon(Model& m, V3 c, float r, int sd, float leng = 1, float lat = 1, int mt = -1) {   // corazon de llama: dos lobulos, punta abajo y lenguas que lamen hacia arriba
  CO = c; RCO = r; m.group(); m.use(mt < 0 ? K.llama : mt); m.ell(c + V3(0, r * 0.38f, r * 0.10f), V3(r * 0.72f, r * 0.62f, r * 0.76f)).bumpy(r * 0.06f, 2.2f / r); m.ell(c + V3(0, -r * 0.38f, 0), V3(r * 0.72f, r * 0.60f, r * 0.72f)).k(r * 0.18f); m.cone(c - V3(0, 0, r * 0.2f), c + V3(0, r * 0.10f, -r * 1.28f), r * 0.66f, r * 0.10f).k(r * 0.5f);
  static const float LE[6][4] = {{0, 0.05f, 1.75f, 0.40f}, {0.1f, 0.62f, 1.30f, 0.32f}, {-0.1f, -0.62f, 1.42f, 0.32f}, {0.62f, 0.10f, 1.15f, 0.30f}, {-0.62f, -0.10f, 1.25f, 0.30f}, {0, 0.85f, 0.75f, 0.22f}};
  for (int i = 0; i < 6; i++) { const float* e = LE[i]; float u = hash1(sd * 7 + i) - 0.5f, v = hash1(sd * 3 + i * 5) - 0.5f, h = r * (0.30f + (e[2] * (1 + 0.45f * u) - 0.30f) * (i == 0 ? leng : lat)); V3 p = c + V3(e[0] * r, e[1] * r, r * 0.25f), t = c + V3((e[0] * 0.7f + 0.3f * v) * r, (e[1] * 0.75f + 0.55f * u) * r, h); m.bez(p, mix(p, t, 0.5f) + V3(e[0] * 0.25f * r, (e[1] * 0.35f - 0.75f * u) * r, 0), t, r * e[3], 0.12f).k(r * 0.16f); }
}
static void chispas(Model& m, V3 o, int n, float r0, float r1, int sd, float t = 0.8f) { m.group(); m.use(K.chispa); for (int i = 0; i < n; i++) { float a = 2 * PI * hash1(sd + i * 3), z = hash1(sd + i * 3 + 1) * 1.6f - 0.6f, q = std::sqrt(std::max(0.f, 1 - z * z)), L = mixf(r0, r1, hash1(sd + i * 3 + 2)); V3 u(q * std::cos(a), q * std::sin(a), z); m.cone(o + u * L, o + u * (L + 1.8f), t, 0.3f); } }
static void rayos(Model& m, V3 c, float r, float L, int n, int sd) {   // estallido en el plano de la foto, fundido con el corazon
  V3 rt = norm(cross(-VIEW, V3(0, 0, 1))), up = cross(rt, -VIEW); m.use(K.rayo); for (int i = 0; i < n; i++) { bool g = i % 2 == 0; float a = 2 * PI * (i + 0.8f * (hash1(sd + i) - 0.5f)) / n, l = L * (g ? 0.70f + 0.42f * hash1(sd + i + 20) : 0.42f + 0.22f * hash1(sd + i + 40)); V3 u = rt * std::cos(a) + up * std::sin(a); if (c.z + u.z * l > 45) l = (45 - c.z) / u.z; if (c.z + u.z * l < 1) l = (1 - c.z) / u.z; m.cone(c + u * (r * 0.5f), c + u * l, r * (g ? 0.30f : 0.22f), 0.15f).k(r * 0.16f); }
}
static const int NP = 6; static const float XR[NP] = {-11.2f, -7.2f, -3.1f, 3.1f, 7.2f, 11.2f}, AN[NP] = {7.8f, 10.8f, 12.9f, 12.9f, 10.6f, 7.6f}, LA[NP] = {21.5f, 24.5f, 26, 26, 24.5f, 21.5f};
static V3 lomo(float x) { return V3(x, 0, 11.4f - 0.022f * x * x); }   // espinazo arqueado, en el marco del cuerpo
static float espina(int i) { static const float E[7] = {3.6f, 4.4f, 5.2f, 5.8f, 6.2f, 6.0f, 4.6f}; return E[i]; }

static void muerte(Model& m, int n);
static void build(Model& m, const std::string& f) {
  MD = &m; OSC = CON = 0; char c0 = f[0]; int n = f.size() > 1 ? f[1] - '0' : 0; SEM = (c0 == 'w' ? 0 : c0 == 'a' ? 6 : 11) + n; materiales(m); if (c0 == 'd') { muerte(m, n); return; }
  float ab = 0, rc = 4.8f, lat = 1.1f, roll = 0, pit = 0, zz = 0, giro = 0, vu = 0, leng = 1.1f, desp = 0;   // apertura, corazon, ladeo, cabeceo, altura, huesitos, vuelo de los trapos
  if (c0 == 'w') { static const float A[4] = {0, 5, 2, -3}, R[4] = {4.7f, 5.3f, 4.4f, 5.0f}, B[4] = {-3, 1, 3, -1}, Z[4] = {0, 0.5f, 0, -0.4f}; ab = A[n]; rc = R[n]; roll = B[n]; pit = -B[(n + 1) & 3] * 0.8f; zz = Z[n]; giro = n * 30.f; vu = B[n] * 0.25f; }
  if (c0 == 'a' && n == 0) { ab = 64; rc = 9.6f; pit = -5; leng = 0.5f; lat = 1.05f; vu = -2; giro = -23; desp = 5; zz = -1.5f; CON = 0.3f; }
  if (c0 == 'a' && n == 1) { ab = 54; rc = 8.0f; pit = 6; leng = 0.4f; lat = 0.9f; vu = 4; giro = 17; desp = 8; zz = -1.0f; CON = 0.55f; }
  if (c0 == 's') { ab = -8; rc = 1.1f; OSC = 1; giro = 20; }
  if (c0 == 'p') { ab = 9; rc = 4.0f; roll = -20; pit = -14; giro = 80; desp = 5; vu = 3; leng = 1.3f; lat = 1.2f; zz = -1; }
  Bone B{rotX(roll) * rotY(pit), V3(0, 0, 26 + zz)}; V3 c = B(0, 0, 0); CO = c; RCO = rc;

  // espinazo: siete vertebras y un cabo de cola
  for (int i = 0; i < 7; i++) { float x = -10.2f + i * 3.4f; vertebra(m, B.at(lomo(x)).rot(rotY(x * 2.4f)), 1, espina(i)); }
  for (int i = 0; i < 3; i++) vertebra(m, B.at(V3(-13.2f - 2.3f * i, 0.5f * i, 8.4f - 1.1f * i)).rot(rotY(-34 - 6 * i)), 0.78f - 0.14f * i, 0);
  m.group(); m.use(K.alambre); m.tor(B(lomo(-1.7f)), B.dir(V3(1, 0, 0.1f)), 2.6f, 0.4f); m.tor(B(lomo(5.1f)), B.dir(V3(1, 0, -0.2f)), 2.6f, 0.4f);

  // costillas: seis pares que giran en la vertebra; las de las puntas ademas se despliegan
  V3 pun[NP][2]; for (int i = 0; i < NP; i++) for (int s = 0; s < 2; s++) { float sd = s ? -1.f : 1.f, x = XR[i], q = ab > 20 ? ab * (1 + 0.026f * x) + 6 * (hash1(i * 2 + s) - 0.5f) : ab; if (c0 == 'p') q = (i == 4 && s == 1) || (i == 1 && s == 0) ? 34.f : (i == 5 && s == 0 ? 22.f : (s ? -2.f : 7.f)); if (c0 == 'w') q += 1.5f * std::sin(SEM * 1.57f + i * 1.1f);
    M3 r = rotX(sd * q) * rotY(x * 1.2f - (ab > 20 ? q * x * 0.026f : std::max(0.f, q) * x * 0.05f)) * rotZ(s ? 180.f : 0.f); pun[i][s] = costilla(m, B.at(lomo(x) + V3(0, sd * 1.5f, 0.2f)).rot(r), AN[i], LA[i], 1.0f, (i == 1 && s == 0) ? 0.60f : 1, i * 2 + s); }

  // corazon y los tientos que lo cuelgan del lomo
  if (c0 == 's') { m.group(); m.use(K.punto); m.sph(c, rc); } else { corazon(m, c, rc, SEM, leng, lat, f == "a1" ? K.rayo : -1); if (f == "a1") rayos(m, c, rc, 25, 20, 5); m.light(c, V3(0.20f, 1.0f, 0.74f), 24 + rc, c0 == 'a' ? 4.2f : 3.2f); }
  m.group(); m.use(K.crin); m.bez(B(2, 0.5f, 10), B(1.8f, 1.6f, 8), c + V3(0.6f, 0.5f, rc * 0.7f), 0.55f, 0.35f); m.bez(B(-2, -0.5f, 10), B(-1.8f, -1.6f, 8), c + V3(-0.6f, -0.8f, rc * 0.6f), 0.55f, 0.35f);

  // trapos y crines atados a las puntas de las costillas
  static const float TR[8][6] = {{5, 0, 2.2f, 13.0f, 0, 1}, {5, 1, 1.9f, 8.5f, 1, 2}, {3, 0, 2.6f, 9.5f, 1, 3}, {3, 1, 2.4f, 12.6f, 0, 4}, {1, 0, 2.2f, 12.6f, 0, 5}, {1, 1, 2.0f, 9.0f, 1, 6}, {0, 0, 1.8f, 11.0f, 0, 7}, {4, 1, 1.6f, 11.5f, 0, 8}};
  for (auto& t : TR) { V3 a = pun[(int)t[0]][(int)t[1]]; float sd = t[1] > 0 ? -1.f : 1.f, fl = std::min(t[3], a.z - 0.4f); V3 e = a + V3(-0.4f * vu, 1.0f * std::sin(SEM * 1.6f + t[5] * 1.3f) - sd * vu * (ab > 20 ? 0.8f : 0.3f), -fl), mi = (a + e) * 0.5f + V3(1.2f * std::sin(t[5] * 2 + SEM), 1.5f * std::cos(SEM * 1.6f + t[5]) + sd * (ab > 20 ? 1.5f : 0), 0); a.z += 0.6f; tira(m, Tira{a, mi, e, norm(V3(0.5f * std::sin(t[5] * 2.1f), 1, 0)), t[2], t[2] * 0.6f, (int)t[5]}, t[4] > 0 ? K.trapo2 : K.trapo); }
  m.group(); m.use(K.crin); for (int i = 0; i < 14; i++) { float a = i * 2.4f, h1 = hash1(i + 60), h2 = hash1(i + 90); V3 o = pun[i % NP][(i / NP) & 1] + V3(0, 0, 0.4f), e(o.x - 1.0f - vu * 0.4f + 3 * (h1 - 0.5f), o.y + 1.8f * std::sin(a) + 0.8f * std::sin(SEM * 1.6f + i), std::max(0.6f, o.z - 7 - 5.5f * h2)); m.bez(o, (o + e) * 0.5f + V3(-1.2f, 1.4f * std::sin(a + SEM), 0), e, 0.6f, 0.2f); }

  for (int i = 0; i < 13; i++) { float h1 = hash1(i + 160) - 0.5f, h2 = hash1(i + 190), k = i / 12.f, on = std::sin(SEM * 1.57f + 0.5f); V3 o = B(V3(-12.5f - 5.4f * k, h1 * 1.8f, 8.0f - 2.4f * k)), e(-20.5f - 2.2f * k - vu * 0.6f + 1.2f * h1, 1.8f + 1.3f * on + 1.8f * h1, 6 + 8 * h2 * h2 + (1 - k) * 3); m.bez(o, V3(-19.5f - 5.0f * k, 4.2f * h1 - 2.4f + 0.8f * on, mixf(o.z, e.z, 0.42f)), e, 0.85f, 0.22f).k(0.35f); }

  // tres huesitos de taba a 120 grados, avanzan 30 por cuadro; la orbita baja adelante y sube atras
  for (int i = 0; i < 3; i++) { float a = rad(giro + i * 120.f + 48), R = 17.0f + desp; V3 o(std::cos(a) * R * 0.86f, std::sin(a) * R, 25 - 10.5f * std::cos(a) + 1.5f * std::sin(a)); taba(m, Bone{rotZ(giro * 3 + i * 70) * rotX(35 + i * 50), o}, 1.2f); }

  if (c0 == 'w') { m.group(); m.use(K.chispa); for (int i = 0; i < 3; i++) { float h = hash1(SEM * 3 + i), a = 2 * PI * hash1(SEM * 5 + i); V3 o(4 * std::cos(a), 9.5f * std::sin(a), 14 + 24 * h); m.cone(o, o + V3(0, 0.4f, 1.7f), 0.65f, 0.2f); } }
  if (c0 == 'a' && n == 0) chispas(m, c, 10, 12, 19, 31, 0.65f);
  if (c0 == 'a' && n == 1) { chispas(m, c, 14, 18, 25, 71, 0.9f); m.light(c + VIEW * 14, V3(0.35f, 1, 0.8f), 30, 1.2f); }
  if (c0 == 'p') chispas(m, c, 9, 8, 17, 47, 0.7f);
  m.weakPoint("corazon", c + VIEW * std::max(0.f, rc - 4.5f), 6.0f);   // adelantado hacia la camara: el corazon abierto es mas grande que el radio y se tapaba solo
}

// ---------- muerte: la jaula se desarma y la luz sube y se apaga ----------
static void muerte(Model& m, int n) {
  static const float TT[5] = {0.10f, 0.36f, 0.70f, 0.97f, 1.0f}, AL[5] = {8, 26, 26, 5, 0}; float t = TT[n], h4 = 4 * t * (1 - t); CON = n == 0 ? 0.5f : 0;
  static const float LZ[5][2] = {{26, 9.5f}, {31, 5.2f}, {37, 3.0f}, {42, 1.5f}, {0, 0}}; V3 c(0, 0, LZ[n][0]); CO = n == 4 ? V3(0, 0, 60) : c; RCO = std::max(0.5f, LZ[n][1]);
  // costillas: del lugar en la jaula al piso, volando hacia afuera
  static const float FX[NP] = {-11, -7, -2, 2, 6, 10}; for (int i = 0; i < NP; i++) for (int s = 0; s < 2; s++) { if (n >= 3 && ((i == 0 && s == 0) || (i == 2 && s == 1) || (i == 5 && s == 1) || (i == 3 && s == 0))) continue; float sd = s ? -1.f : 1.f, x = XR[i], u = hash1(i * 7 + s * 3 + 1), v = hash1(i * 5 + s * 11 + 2); V3 p0(x, sd * 1.5f, 26 + lomo(x).z), p1(FX[i] + 5 * (u - 0.5f), sd * (3 + 9 * v), 1.6f + 1.1f * ((i * 2 + s) % 4)), out(x * 0.5f, sd * 13, 4);
    V3 p = mix(p0, p1, t * t * 0.55f + t * 0.45f) + out * (h4 * 0.75f) + V3(0, 0, n == 0 ? 1.f : h4 * 3 * u); bool arco = (i == 1 && s == 1) || (i == 4 && s == 0) || (i == 3 && s == 1); float r0 = sd * 62, r1 = sd * (6 + 8 * u), pi0 = x * 1.2f, pi1 = (s ? 84.f : -84.f) + 9 * (v - 0.5f), y1 = -40 + 80 * u + (i & 1 ? 150 : 0); float cae = 0; if (arco) { r1 = sd * 90; pi1 = 0; cae = i == 1 ? 60 : (i == 4 ? -64 : 58); y1 = i == 1 ? 12 : (i == 4 ? -14 : 40); p1.y = sd * (i == 3 ? -4.f : (i == 1 ? -6.f : -8.f)); p1.x = i == 1 ? -8.f : (i == 4 ? 8.f : 2.f); }
    float tr = sat(t * 1.05f); M3 r = rotZ(y1 * tr) * rotY(cae * tr) * rotX(mixf(r0, r1, tr)) * rotY(mixf(pi0, pi1, tr)) * rotZ(s ? 180.f : 0.f); Bone b{r, p}; float cor = (i == 1 && s == 0) ? 0.60f : (n >= 3 && i == 3 && s == 1 ? 0.72f : 1);
    float mz = 1e9; Curva k = curva(b, AN[i], LA[i]); for (int j = 0; j <= 8; j++) mz = std::min(mz, k.en(cor * j / 8.f).z); if (mz < 1.2f) b.o.z += 1.2f - mz; costilla(m, b, AN[i], LA[i], 1.0f, cor, i * 2 + s); }
  // espinazo partido en dos
  for (int g = 0; g < 2; g++) { float sg = g ? 1.f : -1.f; V3 p0(sg * 5, 0, 36.5f), p1(g ? 7.f : 10.f, g ? 13.f : -9.f, 2.5f), p = mix(p0, p1, t * t) + V3(0, sg * 4 * h4, 5 * h4); Bone b{rotZ(mixf(0, g ? 72 : 104, t)) * rotX(mixf(0, g ? 78 : -70, t)) * rotY(sg * 20 * h4), p}; int k0 = g ? 4 : 0, k1 = g ? 7 : 4; for (int i = k0; i < k1; i++) { float x = -10.2f + i * 3.4f - sg * 5; vertebra(m, b.at(V3(x, 0, -0.03f * x * x)).rot(rotY(x * 3)), 1, espina(i) * 0.85f); } }
  // tabas, trapos y crines
  for (int i = 0; i < 3; i++) { float a = rad(100 + i * 120.f); V3 p0(std::cos(a) * 16, std::sin(a) * 18, 26), p1(6 + 5 * std::cos(a), std::sin(a) * 22, 1.6f); taba(m, Bone{rotZ(70 * i + 200 * t) * rotX(300 * t * (1 - t)), mix(p0, p1, t * t) + V3(0, std::sin(a) * 5 * h4, 6 * h4)}, 1.2f); }
  if (n < 3) for (int i = 0; i < 6; i++) { float u = hash1(i + 31), v = hash1(i + 57), sd = i & 1 ? -1.f : 1.f; V3 q0(-6 + 2.4f * i, sd * 5, 14), q1(6 + 9 * u, sd * (1 + 5.5f * (i / 2) + 2 * v), 1.2f), a = mix(q0, q1, t) + V3(0, sd * 7 * h4, 10 * h4 * (0.5f + u)), dv = mix(V3(0, 0.1f * sd, -1), norm(V3(u - 0.3f, sd * (v - 0.35f), -0.25f)), sstep(0.15f, 0.9f, t)); float L = 9 + 5 * v; V3 e = a + dv * L; e.z = std::max(e.z, 0.7f); a.z = std::max(a.z, 1.0f); tira(m, Tira{a, (a + e) * 0.5f + V3(0, sd * 1.5f * h4, 2.5f), e, norm(V3(0.3f, 0.95f, 0.4f * h4 * (u - 0.5f))), 2.2f, 1.4f, i + 1}, i == 1 || i == 4 ? K.trapo2 : K.trapo); }
  else { bollo(m, V3(9, 1.5f, 0), V3(5.5f, 8.0f, 3.8f), 12, 1, K.trapo2); bollo(m, V3(2, 21, 0), V3(5, 7.0f, 3.2f), -14, 2, K.trapo); bollo(m, V3(-6, 9, 0), V3(4.5f, 6, 5.0f), 24, 3, K.trapo2); bollo(m, V3(2, -20, 0), V3(4.5f, 6.5f, 3.4f), 5, 4, K.trapo); }
  if (n >= 2) { m.group(); m.use(K.crin); for (int i = 0; i < 9; i++) { float u = hash1(i + 301) - 0.5f, k = i / 8.f, zc = n == 2 ? 9.f : 0; V3 o(-2, -13 - 1.5f * k, 1.0f + zc); m.bez(o, o + V3(5 + 2 * u, -6 + 3 * u, 1.4f - zc * 0.3f), V3(9 + 5 * u, -17 - 3 * k + 3 * u, 0.7f + zc * 0.5f), 0.8f, 0.22f).k(0.3f); } }
  // la luz: estalla, se achica, sube y se va
  if (n < 4) { corazon(m, c, RCO, 20 + n, n == 0 ? 0.5f : 1.4f, n == 0 ? 0.9f : 1.2f, n == 0 ? K.rayo : -1); if (n == 0) rayos(m, c, RCO, 25, 18, 9); m.light(c, V3(0.20f, 1.0f, 0.74f), n == 0 ? 36 : 22, n == 0 ? 3.6f : 2.2f); chispas(m, c - V3(0, 0, n * 3.f), 16 - n * 4, 8 + n * 1.5f, 24 - n * 3, 90 + n, 0.75f); }
}

// como runMain, pero avisa a los materiales desde donde se mira cada foto
static int fotos(int argc, char** argv, Config cf) {
  std::string dir = ".", only, rs; int ss = 3, th = 2;
  for (int i = 1; i < argc; i++) { std::string a = argv[i]; auto nx = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); }; if (a == "--out") dir = nx(); else if (a == "--frames") only = nx(); else if (a == "--rots") rs = nx(); else if (a == "--ss") ss = std::stoi(nx()); else if (a == "--threads") th = std::stoi(nx()); else if (a == "--ppu") cf.ppu = std::stof(nx()); }
  auto has = [](const std::string& l, const std::string& k) { return l.empty() || ("," + l + ",").find("," + k + ",") != std::string::npos; }; if (std::system(("mkdir -p '" + dir + "'").c_str())) return 1;
  FILE* fb = std::fopen((dir + "/" + cf.name + ".raw").c_str(), "wb"); FILE* fj = std::fopen((dir + "/" + cf.name + ".json").c_str(), "w"); if (!fb || !fj) return 1;
  std::fprintf(fj, "{\"name\":\"%s\",\"ppu\":%g,\"shots\":[", cf.name.c_str(), cf.ppu); bool first = true; size_t off = 0;
  for (auto& f : cf.frames) { if (!has(only, f.name)) continue; for (int r = 0; r < f.rots; r++) { if (!has(rs, std::to_string(r))) continue; float a = rad(r * 45.f), e = rad(cf.elev); VIEW = V3(std::cos(a) * std::cos(e), std::sin(a) * std::cos(e), std::sin(e));
    Model m; m.mat(mPlain(V3(0.5f))); build(m, f.name); m.finish(); Shot s; render(cf, m, r, f.rots, ss, th, s); std::fwrite(s.px.data(), 1, s.px.size(), fb);
    std::fprintf(fj, "%s\n{\"frame\":\"%s\",\"rot\":%d,\"rots\":%d,\"w\":%d,\"h\":%d,\"ax\":%.2f,\"ay\":%.2f,\"off\":%zu,\"weak\":[", first ? "" : ",", f.name.c_str(), r, f.rots, s.w, s.h, s.ax, s.ay, off); first = false; off += s.px.size();
    for (size_t k = 0; k < s.wid.size(); k++) std::fprintf(fj, "%s{\"id\":\"%s\",\"x\":%.1f,\"y\":%.1f,\"r\":%.1f,\"vis\":%d}", k ? "," : "", s.wid[k].c_str(), s.wxy[k * 4], s.wxy[k * 4 + 1], s.wxy[k * 4 + 2], (int)s.wxy[k * 4 + 3]); std::fprintf(fj, "]}"); } }
  std::fprintf(fj, "]}\n"); std::fclose(fb); std::fclose(fj); return 0;
}
int main(int c, char** v) { Config cf; cf.name = "luzmala"; cf.ppu = 2; for (auto s : {"w0", "w1", "w2", "w3", "a0", "a1", "s0", "p"}) cf.frames.push_back({s, 5}); for (auto s : {"d0", "d1", "d2", "d3", "d4"}) cf.frames.push_back({s, 1}); return fotos(c, v, cf); }
