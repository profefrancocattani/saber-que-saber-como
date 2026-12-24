// Cadenero: cachorro de El Familiar. Perro flaco de cuero quemado con una capa de melaza endurecida,
// bozal de hierro reventado, garganta de horno y una cadena cortada que arrastra.
// q: dither=0.03 contrast=1.02 sat=1.12 sharpen=0.5
#include "../sculpt.hpp"
#include <memory>
using namespace sc;

// ---------- cuerpo torneado: secciones elipticas sobre una curva ----------
struct Sec { V3 p, up; float w, u, d; };  // centro, arriba, medio ancho, alto, hondo
template <class T> static T crom(T a, T b, T c, T d, float t) { return (b * 2.f + (c - a) * t + (a * 2.f - b * 5.f + c * 4.f - d) * (t * t) + (b * 3.f - a - c * 3.f + d) * (t * t * t)) * 0.5f; }
struct Torno {
  struct Q { float d = 0, s = 0, a = 0, y = 0, h = 0, v = 0; };  // distancia, seccion, largo recorrido, lado, alto, alto en -1..1
  std::vector<V3> P, T, U, R; std::vector<float> A, I, S; float ca, cb; int n; V3 bc; float br = 0;
  Torno(const std::vector<Sec>& s, float ca, float cb, int sub = 5) : ca(ca), cb(cb) {
    int m = (int)s.size(); auto g = [&](int i) -> const Sec& { return s[std::max(0, std::min(m - 1, i))]; };
    for (int i = 0; i + 1 < m; i++) for (int k = 0; k < sub + (i + 2 == m ? 1 : 0); k++) { float t = k / (float)sub; const Sec &a = g(i - 1), &b = g(i), &c = g(i + 1), &e = g(i + 2);
      P.push_back(crom(a.p, b.p, c.p, e.p, t)); U.push_back(mix(b.up, c.up, t)); R.push_back(crom(V3(a.w, a.u, a.d), V3(b.w, b.u, b.d), V3(c.w, c.u, c.d), V3(e.w, e.u, e.d), t)); S.push_back(i + t); }
    n = (int)P.size(); for (int i = 0; i < n; i++) { T.push_back(norm(P[std::min(i + 1, n - 1)] - P[std::max(i - 1, 0)])); U[i] = norm(U[i] - T[i] * dot(U[i], T[i])); bc += P[i] / (float)n; }
    A.push_back(0); for (int i = 0; i + 1 < n; i++) { V3 ab = P[i + 1] - P[i]; A.push_back(A[i] + len(ab)); I.push_back(1 / std::max(1e-6f, dot(ab, ab))); }
    for (int i = 0; i < n; i++) br = std::max(br, len(P[i] - bc) + std::max(R[i].x, std::max(R[i].y, R[i].z))); br += 1.0f;
  }
  Q operator()(V3 q) const {
    float bd = 1e18f, bt = 0; int bi = 0; for (int i = 0; i + 1 < n; i++) { V3 ab = P[i + 1] - P[i], v = q - P[i]; float t = clampf(dot(v, ab) * I[i], 0.f, 1.f); V3 r = v - ab * t; float d = dot(r, r); if (d < bd) { bd = d; bt = t; bi = i; } }
    V3 t = norm(mix(T[bi], T[bi + 1], bt)), u = mix(U[bi], U[bi + 1], bt); u = norm(u - t * dot(u, t)); V3 l = cross(u, t), r = mix(R[bi], R[bi + 1], bt), v = q - mix(P[bi], P[bi + 1], bt);
    Q k; k.y = dot(v, l); k.h = dot(v, u); k.s = mixf(S[bi], S[bi + 1], bt); float rh = k.h > 0 ? r.y : r.z, x = 0, re = 1; if (bi == 0 && bt <= 0) { x = dot(v, t); re = ca; } if (bi == n - 2 && bt >= 1) { x = dot(v, t); re = cb; }
    k.a = mixf(A[bi], A[bi + 1], bt) + x; k.v = k.h / rh; float ex = x / re, ey = k.y / r.x, gx = ex / re, gy = ey / r.x, gh = k.v / rh, k0 = std::sqrt(ex * ex + ey * ey + k.v * k.v), k1 = std::sqrt(gx * gx + gy * gy + gh * gh);
    k.d = k1 > 1e-5f ? k0 * (k0 - 1) / k1 : -std::min(r.x, rh); return k;
  }
};
using TornoP = std::shared_ptr<Torno>;

// ---------- melaza y cuero ----------
// borde de la capa de melaza: positivo = cubierto. a = a lo largo, z = altura, lim = altura media del borde
static float goteo(float a, float z, float lim, float largo, float paso, int sem) {
  float f = -1e9f; int i0 = (int)std::floor(a / paso);
  for (int i = i0 - 1; i <= i0 + 1; i++) { float h1 = hash3(i, sem, 5), h2 = hash3(i, sem, 9), c = (i + 0.5f + (h2 - 0.5f) * 0.4f) * paso, hw = paso * (0.24f + 0.16f * h2), l = largo * (0.1f + 0.9f * h1), dz = std::max(lim - l - z, 0.f); f = std::max(f, hw - std::sqrt((a - c) * (a - c) + dz * dz)); }
  return smaxf(f, z - lim, 1.2f);
}
static float espesor(float f) { float e = sat(f / 0.9f); return std::sqrt(e * (2 - e)); }
static Surf mezcla(const Surf& a, const Surf& b, float t) { Surf s; s.col = mix(a.col, b.col, t); s.spec = mixf(a.spec, b.spec, t); s.gloss = mixf(a.gloss, b.gloss, t); s.metal = mixf(a.metal, b.metal, t); s.emit = mixf(a.emit, b.emit, t); s.bump = mixf(a.bump, b.bump, t); return s; }
static Surf cuero(V3 l, float oxi) {  // cuero quemado, partido, con zonas de oxido
  Surf s; float n = fbm(l, 0.28f, 4) * 0.5f + 0.5f, v = voronoi(l, 0.55f), g = sat(v * 5), o = sat((fbm(l + V3(31), 0.2f, 3) * 0.5f + 0.5f - 0.52f) * 5 + oxi);
  V3 c = mix(hex(0x2e1612), hex(0x8e5632), sat(n * 1.7f - 0.35f)); c = mix(c, hex(0xa8440f), o * 0.6f); s.col = mix(hex(0x140808), c, 0.25f + 0.75f * g) * (0.85f + 0.3f * sat(1 - v * 2)); s.bump = 0.22f * g + 0.15f * n; s.spec = 0.22f; s.gloss = 14; return s;
}
static Surf melaza(V3 l, V3 n, float e) {  // e = espesor 0..1: en el borde fino se ve ambar
  Surf s; float r = fbm(V3(l.x, l.y, l.z * 0.45f), 0.38f, 3) * 0.5f + 0.5f, v = sat(ridge(V3(l.x * 0.5f, l.y * 0.5f, l.z * 0.16f), 1, 2) * 1.2f), al = sat(n.z * 0.8f + 0.4f);
  s.col = mix(hex(0xc87818), mix(hex(0x170c0c), hex(0x3a1a0c), sat(r * 1.6f - 0.5f) * (1 - 0.75f * al)), sat(e * 1.25f)) * (0.85f + 0.4f * v); s.col = s.col + V3(0.0045f, 0.0115f, 0.026f) * (al * e) + V3(0.018f, 0.005f, 0.001f) * sat(-n.z);
  s.spec = 0.85f; s.gloss = 38; s.metal = 0.68f; s.bump = 0.34f * r + 0.2f * v; return s;
}
static Surf brasaS(float t) { Surf s; s.col = t < 0.5f ? mix(hex(0xb82a08), hex(0xff7a14), t * 2) : mix(hex(0xff7a14), hex(0xffe070), t * 2 - 1); s.emit = 1.2f; s.spec = 0; s.gloss = 1; return s; }

// ---------- postura ----------
struct Pie { V3 p; float a = 0, t = 0; V3 v, q;    // apoyo, inclinacion de la cania (+ adelante), caida de los dedos; v y q: direcciones libres para el cuerpo caido
  V3 cania() const { return dot(v, v) > 0 ? norm(v) : rotY(a) * V3(0, 0, 1); }
  V3 dedos(float sd) const { return norm(dot(q, q) > 0 ? q : rotY(t) * V3(1, sd * 0.06f, 0)); } };
struct Postura {
  V3 ch{5, 0, 25}, pe{-12, 0, 26.5f}; float cp = 0, cy = 0, cr = 0, pp = 0, py = 0, pr = 0, lomo = 1.2f;  // pecho y cadera: cabeceo, giro, rolido
  float np = 32, ny = 0, hp = 8, hy = 0, hr = 0, jaw = 6, oreja = 0.4f;                                        // cuello y cabeza (angulos en el mundo)
  Pie d[2] = {{{12, 4, 1.3f}, -14, 0}, {{9, -4, 1.3f}, -14, 0}}, t[2] = {{{-15, 4, 1.3f}, -14, 0}, {{-18, -4, 1.3f}, -12, 0}};
  V3 poloD{-1, 0.15f, 0.1f}; V3 co[3] = {{-9, 0, 3}, {-18, 1, 6}, {-26, 3, 16}};
  V3 charco; float costi = 0;
  std::vector<V3> cad = {{14, 1.2f, 9}, {10, 3, 1.4f}, {-1, 7, 0.9f}, {-13, 10, 0.9f}};
  float brasa = 1, chato = 1, derr = 0, hund = 0, flaco = 1;  // fuego interior, ancho del cuerpo, melaza derretida, hundido en el charco, grosor de patas
};
static M3 marcoX(V3 d, V3 up) { M3 m; m.a = norm(d); m.b = norm(cross(up, m.a)); m.c = cross(m.a, m.b); return m; }

static void eslabon(Model& m, V3 c, V3 d, V3 lado, float le, float R, float r) {
  V3 dd = norm(d), s = norm(lado - dd * dot(lado, dd)), n = cross(dd, s);
  m.custom(c, le + R + r, [=](V3 q) { V3 v = q - c; float y = std::max(std::fabs(dot(v, dd)) - le, 0.f), x = dot(v, s), z = dot(v, n), k = std::sqrt(x * x + y * y) - R; return std::sqrt(k * k + z * z) - r; });
}
static void cadena(Model& m, const std::vector<V3>& p, float le, float R, float r) {
  std::vector<V3> c; int n = (int)p.size(); auto g = [&](int i) { return p[std::max(0, std::min(n - 1, i))]; };
  for (int i = 0; i + 1 < n; i++) for (int k = 0; k < 24; k++) c.push_back(crom(g(i - 1), g(i), g(i + 1), g(i + 2), k / 24.f)); c.push_back(p.back());
  float paso = 2 * (le + R - r) * 1.02f, ac = 0, sig = paso * 0.5f; int k = 0; m.group();
  for (size_t i = 0; i + 1 < c.size(); i++) { float L = len(c[i + 1] - c[i]); while (L > 0 && ac + L >= sig) { V3 q = mix(c[i], c[i + 1], (sig - ac) / L), d = norm(c[i + 1] - c[i]), l = std::fabs(d.z) > 0.8f ? V3(0.5f, 1, 0) : V3(-d.y, d.x, 0.35f), up = cross(norm(l), d); V3 s = (k & 1) ? norm(up + l * 0.45f) : norm(l + up * 0.3f); q.z = std::max(q.z, r + ((k & 1) ? R * 0.55f : 0.15f)); eslabon(m, q, d, s, le, R, r); k++; sig += paso; } ac += L; }
}

static void perro(Model& m, Postura p) {
  auto piso = [&](V3 a) { a.z = std::max(a.z, 1.4f - p.hund); return a; };
  // ---------- huesos ----------
  Bone C{rotZ(p.cy) * rotY(p.cp) * rotX(p.cr), p.ch}, P{rotZ(p.py) * rotY(p.pp) * rotX(p.pr), p.pe};
  V3 med = (C(-7, 0, 0.5f) + P(2, 0, 0.5f)) * 0.5f + norm(C.r.c + P.r.c) * p.lomo;
  float ch = p.chato, df = p.derr * 5;
  TornoP tor = std::make_shared<Torno>(std::vector<Sec>{{P(-6.5f, 0, -0.5f), P.r.c, 2.6f * ch, 2.4f, 3.0f}, {P(-2, 0, 0), P.r.c, 4.3f * ch, 3.6f, 4.6f}, {med, norm(C.r.c + P.r.c), 3.3f * ch, 3.3f, 3.5f}, {C(-6.5f, 0, 0.5f), C.r.c, 4.7f * ch, 5.0f, 5.8f}, {C(0, 0, 0), C.r.c, 5.6f * ch, 6.6f, 8.6f}, {C(6.5f, 0, 0), C.r.c, 4.8f * ch, 6.8f, 8.0f}, {C(10.5f, 0, 0), C.r.c, 3.2f * ch, 4.6f, 5.0f}}, 2.6f, 2.4f);
  Bone N{rotZ(p.cy + p.ny) * rotY(-p.np), C(7.5f, 0, 3.0f)}; V3 nuca = N(9.5f, 0, 0); Bone H{rotZ(p.cy + p.ny + p.hy) * rotY(p.hp) * rotX(p.hr), V3()}; H.o = nuca + H.r * V3(2.0f, 0, 0.6f);
  Bone J = H.at(V3(0.2f, 0, -2.2f)).rot(rotY(p.jaw));

  // ---------- materiales ----------
  int CUERPO = m.mat([=](const Ctx& c) { auto k = (*tor)(c.w); V3 l(k.a, k.y, k.h); float f = goteo(k.a, k.v * 6.5f, 0.6f - df, 6.0f, 3.1f, k.y > 0 ? 3 : 8), e = espesor(f); Surf s = mezcla(cuero(l, sat(-k.v) * 0.3f), melaza(l, c.n, e), sstep(-0.2f, 0.15f, f));
    float u = (k.a - k.h * 0.28f) / 2.75f, cost = std::sin(u * 2 * PI), z = sstep(2.4f, 3.1f, k.s) * sstep(5.2f, 4.4f, k.s) * sstep(0.45f, 0.1f, k.v) * sstep(-0.98f, -0.75f, k.v); if (f < 0.1f) s.col = s.col * mixf(1.f, 0.5f + 0.7f * sat(cost + 0.6f), z);
    int i = (int)std::floor(u); float dg = std::fabs(u - i - 0.75f), v0 = -0.42f - 0.12f * hash3(i, 4, k.y > 0), lv = 0.22f + 0.24f * hash3(i, 7, k.y > 0), q = (k.v - v0) / lv, hw = (0.20f + 0.05f * noise(l, 1.1f)) * (1 - q * q);  // brasa entre costillas
    if (k.s > 2.7f && k.s < 5.0f && hash3(i, 2, k.y > 0) > 0.22f && dg < hw && p.brasa > 0.15f) return brasaS(sat((1 - dg / hw) * 0.85f) * p.brasa); return s; });
  auto pata = [&](float lim, float largo, int sem, float oxi) { return m.mat([=](const Ctx& c) { float a = std::atan2(c.l.y, c.l.x) * 1.9f, f = goteo(a, (lim - c.t) * 10.f, 0, largo, 2.0f, sem), e = espesor(f); return mezcla(cuero(c.l, oxi), melaza(c.l, c.n, e), sstep(-0.2f, 0.15f, f)); }); };
  int MUSLO = pata(0.95f, 3, 11, 0.05f), CANILLA = pata(0.22f, 4, 17, 0.2f), PIE = pata(-1, 0.1f, 23, 0.35f);
  int CARA = m.mat([=](const Ctx& c) { V3 l = H.r.inv(c.w - H.o); float f = goteo(l.x + 20, l.z * 1.6f + std::fabs(l.y) * 0.25f, 1.4f, 3.6f, 2.6f, l.y > 0 ? 5 : 6), e = espesor(f); return mezcla(cuero(l * 1.2f, 0.25f), melaza(l, c.n, e), sstep(-0.2f, 0.15f, f)); });
  int CUELLO = m.mat([=](const Ctx& c) { V3 l = N.r.inv(c.w - N.o); float f = goteo(l.x + 40, l.z * 1.5f, 0.2f, 5.f, 2.7f, l.y > 0 ? 15 : 16), e = espesor(f); return mezcla(cuero(l, 0.25f), melaza(l, c.n, e), sstep(-0.2f, 0.15f, f)); });
  int MEL = m.mat([=](const Ctx& c) { return melaza(c.l, c.n, 1); });
  int LATIGO = m.mat([=](const Ctx& c) { Surf s = melaza(c.l * 0.7f, c.n, 1); s.spec = 0.42f; s.gloss = 22; return s; });
  int OREJA = m.mat([=](const Ctx& c) { float ad = sstep(0.15f, 0.5f, dot(c.n, H.r.a)); Surf s = mezcla(melaza(c.l, c.n, 1), cuero(c.l * 1.5f, 0.3f), ad); s.col = s.col * mixf(1.f, 0.42f, ad); s.spec *= 1 - 0.8f * ad; return s; });
  int HIERRO = m.mat(mMetal(hex(0x4c505a), hex(0xa4460e), 0.52f, 0.3f, 26));
  int CADENA = m.mat(mMetal(hex(0x686e7a), hex(0x9a430f), 0.33f, 0.25f, 26));
  int DIENTE = m.mat(mBone(hex(0xfff0cc), hex(0xb09a78)));
  int GARRA = m.mat(mPlain(hex(0x93846f), 0.25f, 14));
  int HORNO = m.mat([=](const Ctx& c) { V3 l = H.r.inv(c.w - H.o); float n = fbm(c.w, 0.5f, 3) * 0.5f + 0.5f; Surf s = brasaS(sat((9.5f - l.x) / 8.5f + (n - 0.5f) * 0.7f) * p.brasa); if (p.brasa < 0.2f) { s.emit = 0; s.col = mix(hex(0x1c0808), hex(0x6a1a0a), n * n); } return s; });
  int OJO = p.brasa > 0.2f ? m.mat(mEmber(mix(hex(0xb82a08), hex(0xffa020), p.brasa), mix(hex(0xff7a14), hex(0xfff2b0), p.brasa), 0.9f, 1.8f)) : m.mat(mPlain(hex(0x140808), 0.5f, 20));

  // ---------- tronco ----------
  m.group(); m.use(CUERPO); m.custom(tor->bc, tor->br + 1, [=](V3 q) { auto k = (*tor)(q); if (k.d > 3) return k.d; float d = k.d;
    float cost = std::sin((k.a - k.h * 0.28f) * 2 * PI / 2.75f), z = sstep(2.2f, 3.0f, k.s) * sstep(5.4f, 4.4f, k.s) * sstep(0.75f, 0.35f, k.v) * sstep(-1.0f, -0.7f, k.v); d -= 0.55f * z * (cost > 0 ? std::sqrt(cost) : cost * 0.9f);  // costillas
    if (k.v > 0.5f) d -= 0.75f * std::exp(-k.y * k.y * 0.9f) * (0.5f + 0.5f * std::cos(k.a * 2 * PI / 2.5f)) * sstep(0.5f, 0.9f, k.v);  // vertebras
    d -= 0.42f * espesor(goteo(k.a, k.v * 6.5f, 0.6f - df, 6.0f, 3.1f, k.y > 0 ? 3 : 8)); return d * 0.85f; });
  if (p.costi > 0) { int HUESO = m.mat([=](const Ctx& c) { Surf s; float n = fbm(c.l, 0.6f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x3a1c12), mix(hex(0x7a5638), hex(0xc8a878), n), sstep(0.05f, 0.5f, c.t)) * (0.8f + 0.4f * n); s.spec = 0.35f; s.gloss = 18; return s; });  // costillas al aire, quemadas
    m.group(0.3f); m.use(HUESO); for (int i = 0; i < 6; i++) { float x = -9 + i * 3.0f, a = p.costi * (6.2f - std::fabs(i - 3.f) * 0.9f) * (0.75f + 0.35f * hash1(i + 5)); m.bez(C(x, -0.2f, 4.5f), C(x - 1.5f, -a * 1.9f, 3.5f), C(x - 4.5f - hash1(i), -a * (0.5f + 0.4f * hash1(i + 3)), -3.5f), 0.6f, 0.3f); } }
  // cuello: tendones y garganta
  m.group(2.5f); m.use(CUELLO); m.cone(C(5, 0, 1.5f), N(4, 0, 0), 5.0f, 3.5f); m.cone(N(4, 0, 0), nuca + H.r * V3(0.8f, 0, -0.4f), 3.4f, 2.9f).k(1.5f); for (int s = -1; s <= 1; s += 2) m.cone(C(8, s * 3.2f, -2), N(9, s * 1.8f, -0.6f), 1.5f, 1.1f).k(1.2f);

  // ---------- patas ----------
  float g = p.flaco; for (int i = 0; i < 2; i++) { float sd = i ? -1.f : 1.f;
    { V3 S = C(8, sd * 4.4f * ch, -3), W = p.d[i].p + p.d[i].cania() * 4, W0 = W, pol(p.poloD.x, p.poloD.y * sd, p.poloD.z), E = piso(ik2(S, W, 9, 12.5f, C.r * pol)); V3 F = p.d[i].p + (W - W0);
      m.group(2.2f); m.use(MUSLO); m.cone(C(3, sd * 3.6f * ch, 5.5f), S, 2.3f * g, 2.7f * g); m.cone(S, E, 2.7f * g, 1.75f * g).k(1.5f); m.cone(C(1.5f, sd * 4.3f * ch, 2), E, 2.5f * g, 1.3f * g).k(1.5f);
      m.group(0.8f); m.use(CANILLA); m.cone(E, W, 1.85f, 1.0f); m.cone(mix(E, W, 0.08f) + C.dir(V3(0.6f, 0, 0)), mix(E, W, 0.5f), 1.6f, 0.8f).k(1); m.sph(E - norm(W - E) * 0.8f, 1.2f).k(0.8f); m.sph(W, 1.25f).k(0.6f);
      m.group(0.5f); m.use(PIE); m.cone(W, F, 1.05f, 1.35f); V3 d = p.d[i].dedos(sd), u = p.d[i].cania(); u = norm(u - d * dot(u, d)); V3 l = cross(u, d); for (int j = -1; j <= 1; j++) m.cone(F + l * (j * 0.9f), F + d * (2.4f - std::fabs((float)j) * 0.5f) + l * (j * 1.45f) - u * 0.25f, 1.0f, 0.85f).k(0.4f);
      m.group(); m.use(GARRA); for (int j = -1; j <= 1; j++) { V3 q = F + d * (3.0f - std::fabs((float)j) * 0.5f) + l * (j * 1.55f); m.cone(q + u * 0.1f, q + d * 1.4f - u * 0.8f, 0.45f, 0.12f); } }
    { V3 Hp = P(-2.5f, sd * 3.2f * ch, -0.8f), K1 = p.t[i].p + p.t[i].cania() * 8.5f, K0 = K1, R = piso(ik2(Hp, K1, 11, 12.5f, P.r * V3(1, sd * 0.22f, 0.1f))); V3 F = p.t[i].p + (K1 - K0);
      m.group(2.2f); m.use(MUSLO); m.cone(Hp, R, 4.0f * g, 2.1f * g); m.cone(P(-5, sd * 2.8f * ch, -0.5f), mix(R, K1, 0.22f), 2.9f * g, 1.5f * g).k(2);
      m.group(0.8f); m.use(CANILLA); m.cone(R, K1, 1.95f, 0.9f); m.cone(mix(R, K1, 0.1f) - norm(cross(K1 - R, V3(0, sd, 0))) * (sd * -0.9f), mix(R, K1, 0.6f), 1.6f, 0.7f).k(1); m.sph(R, 2.0f).k(0.8f); m.sph(K1, 1.15f).k(0.5f);
      m.group(0.5f); m.use(PIE); m.cone(K1, F, 0.95f, 1.3f); V3 d = p.t[i].dedos(sd), u = p.t[i].cania(); u = norm(u - d * dot(u, d)); V3 l = cross(u, d); for (int j = -1; j <= 1; j++) m.cone(F + l * (j * 0.85f), F + d * (2.3f - std::fabs((float)j) * 0.5f) + l * (j * 1.35f) - u * 0.25f, 0.95f, 0.8f).k(0.4f);
      m.group(); m.use(GARRA); for (int j = -1; j <= 1; j++) { V3 q = F + d * (2.9f - std::fabs((float)j) * 0.5f) + l * (j * 1.45f); m.cone(q + u * 0.1f, q + d * 1.2f - u * 0.7f, 0.42f, 0.12f); } } }

  // ---------- cola de latigo ----------
  { V3 b = P(-7.5f, 0, 1); m.group(1.2f); m.use(LATIGO); V3 a1 = b + p.co[0], a2 = b + p.co[1], a3 = b + p.co[2]; std::vector<Sec> s; V3 q[4] = {b, a1, a2, a3}; float r[4] = {2.0f, 1.25f, 0.85f, 0.4f}; for (int i = 0; i < 4; i++) s.push_back({q[i], V3(0.1f, 0.2f, 1), r[i], r[i], r[i]}); TornoP co = std::make_shared<Torno>(s, 1, 0.5f, 6);
    m.custom(co->bc, co->br + 0.6f, [=](V3 x) { auto k = (*co)(x); if (k.d > 2) return k.d; return (k.d - 0.22f * std::sin(k.a * 2.3f + std::atan2(k.h, k.y))) * 0.85f; }); m.group(); m.use(HIERRO); m.sph(a3, 0.9f); }

  // ---------- cabeza ----------
  auto fin = [&]() { if (p.derr > 0.5f) m.custom(V3(0, 0, 0), 1, [](V3 q) { return -q.z; }).inter(); };  // tirado: el piso corta lo que queda debajo
  m.group(1.5f); m.use(CARA); m.ell(H(0, 0, 1.0f), V3(5.0f, 4.1f, 4.0f), H.r);
  for (int s = -1; s <= 1; s += 2) { m.ell(H(3.4f, s * 2.1f, 3.6f), V3(2.2f, 1.7f, 0.9f), H.r * rotX(s * 20) * rotY(14)).k(0.8f); m.ell(H(0.6f, s * 3.0f, -1.0f), V3(3.2f, 1.6f, 2.7f), H.r).k(1); }  // cejas y maseteros
  TornoP hoc = std::make_shared<Torno>(std::vector<Sec>{{H(1.5f, 0, 0.4f), H.r.c, 3.4f, 3.0f, 2.2f}, {H(5.5f, 0, 0), H.r.c, 2.9f, 2.1f, 1.7f}, {H(9.5f, 0, -0.5f), H.r.c, 2.6f, 1.9f, 1.4f}, {H(12.8f, 0, -0.8f), H.r.c, 2.2f, 1.7f, 1.2f}}, 1, 1.4f);
  m.custom(hoc->bc, hoc->br + 0.6f, [=](V3 x) { auto k = (*hoc)(x); if (k.d > 2) return k.d; float w = sstep(0.9f, 1.4f, k.s) * sstep(2.7f, 2.0f, k.s) * sstep(0.1f, 0.6f, k.v); return (k.d - 0.25f * w * std::sin(k.a * 3.9f)) * 0.85f; }).k(1.2f);  // hocico fruncido
  for (int s = -1; s <= 1; s += 2) m.ell(H(9.6f, s * 2.1f, -1.5f), V3(3.8f, 0.8f, 1.3f), H.r).k(0.8f);  // belfos
  m.use(MEL); m.ell(H(13.8f, 0, 0.3f), V3(1.3f, 1.9f, 1.25f), H.r).k(0.2f); fin();
  m.group(0.4f); m.use(CARA); TornoP man = std::make_shared<Torno>(std::vector<Sec>{{J(-0.8f, 0, -0.5f), J.r.c, 2.9f, 1.0f, 2.0f}, {J(4, 0, -0.8f), J.r.c, 2.2f, 0.6f, 1.5f}, {J(8.5f, 0, -0.9f), J.r.c, 1.8f, 0.5f, 1.1f}, {J(12.0f, 0, -0.8f), J.r.c, 1.4f, 0.5f, 0.9f}}, 1, 1); m.custom(man->bc, man->br, [=](V3 x) { return (*man)(x).d * 0.85f; }); fin();
  // orejas: puntas de cuero, una arrancada
  for (int s = -1; s <= 1; s += 2) { M3 R = H.r * rotX(-s * (34 + 16 * p.oreja)) * rotY(-20 - 54 * p.oreja); V3 b = H(-1.8f, s * 3.0f, 2.9f); m.group(0.6f); m.use(OREJA); m.custom(b + R * V3(0, 0, 4.2f), 6.0f, [=](V3 q) { V3 l = R.inv(q - b); float t = sat(l.z / 9.f), w = 2.1f * (1 - t) * (0.8f + 1.1f * t) + 0.2f, dx = std::fabs(l.y) - w, dy = std::fabs(l.x - l.y * l.y * 0.2f + l.z * l.z * 0.022f) - 0.5f, dz = std::max(-l.z, l.z - 9.f); if (s < 0) dz = std::max(dz, l.z - 5.6f + 0.9f * std::sin(l.y * 2.6f)); return std::max(std::max(dx, dy), dz) * 0.7f - 0.12f; }); }
  // ojos hundidos bajo la ceja
  m.group(); m.use(OJO); for (int s = -1; s <= 1; s += 2) m.ell(H(4.3f, s * 2.2f, 2.25f), V3(0.95f, 0.95f, 0.75f), H.r * rotX(s * 20)); if (p.brasa > 0.2f) m.light(H(7.5f, 0, 3.0f), V3(1, 0.5f, 0.12f), 7, 0.9f * p.brasa);
  // garganta de horno, lengua de brasa y dientes
  float ab = sat(p.jaw / 40); V3 gar = mix(H(3.4f, 0, -2.2f), J(3.4f, 0, 0), 0.5f); m.group(); m.use(HORNO); m.ell(gar, V3(3.8f, 1.5f + 1.0f * ab, 0.6f + 2.7f * ab), H.r * rotY(p.jaw * 0.5f)); m.ell(J(6.6f, 0, 0.0f), V3(4.8f, 1.3f, 0.6f), J.r); fin(); m.light(mix(H(11, 0, -2), J(11, 0, 0), 0.5f), V3(1, 0.42f, 0.10f), 16, (0.4f + 3.2f * ab) * p.brasa);
  m.group(); m.use(DIENTE); for (int s = -1; s <= 1; s += 2) { m.cone(H(11.9f, s * 1.8f, -1.4f), H(12.3f, s * 1.95f, -4.8f), 0.8f, 0.14f); m.cone(J(11.0f, s * 1.2f, -0.7f), J(11.4f, s * 1.35f, 2.3f), 0.72f, 0.14f); for (int i = 0; i < 3; i++) { m.cone(H(9.6f - i * 1.9f, s * (2.1f + i * 0.14f), -1.6f), H(9.6f - i * 1.9f, s * (2.2f + i * 0.14f), -3.3f), 0.62f, 0.14f); m.cone(J(8.9f - i * 1.9f, s * (1.4f + i * 0.14f), -0.5f), J(8.9f - i * 1.9f, s * (1.5f + i * 0.14f), 0.9f), 0.55f, 0.14f); } } fin();

  // ---------- bozal reventado, collar y cadena ----------
  m.group(); m.use(HIERRO); auto barra = [&](const Bone& b, V3 a, V3 q, V3 c, float r) { m.bez(b(a), b(q), b(c), r, r * 0.85f); };
  for (int s = -1; s <= 1; s += 2) { barra(H, V3(7.4f, 0, 2.3f), V3(7.4f, s * 4.1f, 2.5f), V3(7.0f, s * 3.5f, -1.4f), 0.68f); barra(H, V3(7.0f, s * 3.5f, -1.4f), V3(6.9f, s * 3.3f, -3.4f), V3(7.6f, s * (s > 0 ? 3.6f : 5.4f), -5.0f), 0.6f);  // aro abierto abajo
    barra(H, V3(7.2f, s * 3.4f, 0.2f), V3(3.5f, s * 4.9f, 0.0f), V3(-2.6f, s * 4.0f, 0.4f), 0.5f); barra(J, V3(6.2f, s * 2.8f, 0.2f), V3(6.2f, s * 2.9f, -3.0f), V3(6.4f, 0, -2.8f), 0.6f); }                     // tira a la nuca y aro de la mandibula
  barra(H, V3(7.2f, 3.4f, -0.4f), V3(10.0f, 3.9f, -0.6f), V3(10.6f, 6.0f, 1.6f), 0.58f); barra(H, V3(7.2f, -3.4f, -0.4f), V3(10.0f, -3.8f, -0.2f), V3(10.8f, -5.6f, -3.4f), 0.58f);                                 // barras vencidas, una arriba y otra abajo
  barra(H, V3(7.4f, -1.0f, 2.4f), V3(9.8f, -1.6f, 2.4f), V3(11.2f, -3.2f, 3.4f), 0.55f); barra(J, V3(6.4f, 0, -2.8f), V3(10.5f, 0, -2.7f), V3(12.4f, -0.8f, -5.4f), 0.58f); fin();
  { V3 e = N.dir(V3(1, 0, -0.12f)), c = N(4.6f, 0, -0.3f); m.group(); m.use(HIERRO); m.custom(c, 6.6f, [=](V3 q) { V3 v = q - c; float z = dot(v, e), r = len(v - e * z); return std::max(std::fabs(r - 4.5f) - 0.6f, std::fabs(z) - 1.35f) * 0.9f; }); for (int i = 0; i < 8; i++) { float a = (i + 0.5f) * 2 * PI / 8; V3 u = N.dir(V3(0, std::cos(a), std::sin(a))); u = norm(u - e * dot(u, e)); m.sph(c + u * 5.0f, 0.65f); }
    std::vector<V3> q = p.cad; V3 u = N.dir(V3(0, 0.2f, -1)); q.insert(q.begin(), c + u * 5.4f); m.use(CADENA); cadena(m, q, 0.85f, 1.1f, 0.48f); }

  if (p.derr > 0) { float R = p.derr; V3 o(p.charco.x, p.charco.y, 0); auto orilla = [=](V3 q) { V3 v = q - o; float a = std::atan2(v.y / 27, v.x / 22), r = std::sqrt(v.x * v.x / 484 + v.y * v.y / 729); return R * (0.86f + 0.10f * std::sin(a * 3 + 1) + 0.07f * std::sin(a * 7 + 2) + 0.05f * std::sin(a * 13)) - r; };  // >0 adentro
    int CHARCO = m.mat([=](const Ctx& c) { float b = orilla(c.w) * 14 + 1.2f * noise(c.w, 0.5f); Surf s = melaza(V3(c.w.x * 1.4f, c.w.y * 0.7f, 0), c.n, 0.45f + 0.55f * sstep(-0.5f, 2.4f, b)); s.col = s.col * 1.15f; s.spec = 0.7f; return s; }); m.group(1.0f); m.use(CHARCO);
    m.custom(o, 29 * R + 3, [=](V3 q) { return std::max(smaxf(q.z - 0.8f - 0.4f * noise(q, 0.25f), orilla(q) * -14, 1.8f), -q.z - 0.3f) * 0.8f; });
    for (int i = 0; i < 11; i++) { float a = i * 2.4f, r = 5 + 19 * hash1(i + 40); V3 b(o.x + 3 + std::cos(a) * r * 0.5f * R, o.y + std::sin(a) * r * R, 0.6f); m.ell(b, V3(1, 1, 0.9f) * (0.8f + 1.1f * hash1(i + 60))).k(0.2f); } }  // burbujas
  m.weakPoint("boca", mix(H(8, 0, -1.4f), J(8, 0, -0.3f), 0.5f), p.jaw > 15 ? 4.f : 0.1f); m.weakPoint("cabeza", H(2.8f, 0, 3.6f), 5);
}

static void build(Model& m, const std::string& f, float) {
  Postura p; char c = f[0]; int n = f.size() > 1 ? f[1] - '0' : 0;
  if (c == 'w') { p.oreja = 0.62f;  // galope: estirado, cae adelante, recogido, empuja atras
    if (n == 0) { p.ch = V3(8, 0, 24.5f); p.cp = -4; p.pe = V3(-11.5f, 0, 25.5f); p.pp = 6; p.lomo = 0; p.np = 14; p.hp = 3; p.d[0] = {{33, 4, 8.5f}, -72, -12}; p.d[1] = {{29, -4, 4}, -60, -5}; p.t[0] = {{-31, 3.8f, 2.2f}, 42, 35}; p.t[1] = {{-27, -3.8f, 1.5f}, 36, 20}; p.co[0] = V3(-9, 0, 1); p.co[1] = V3(-18, 1, 1.5f); p.co[2] = V3(-27, 2, 5); p.cad = {{13, 1, 11}, {5, 2.5f, 4}, {-7, 7, 1.2f}, {-20, 10, 2.5f}}; }
    if (n == 1) { p.ch = V3(6, 0, 23.5f); p.cp = 8; p.pe = V3(-12, 0, 27.5f); p.pp = 10; p.np = 26; p.hp = 6; p.d[0] = {{19, 3.8f, 1.3f}, -28, 0}; p.d[1] = {{11, -3.8f, 1.3f}, -5, 0}; p.t[0] = {{-27, 3.8f, 9}, 70, 60}; p.t[1] = {{-23, -3.8f, 13}, 85, 75}; p.co[0] = V3(-8, 0, 5); p.co[1] = V3(-17, 1, 8); p.co[2] = V3(-25, 2, 5); }
    if (n == 2) { p.ch = V3(3, 0, 25); p.cp = 15; p.pe = V3(-10, 0, 25); p.pp = -26; p.lomo = 1.6f; p.np = 34; p.hp = 10; p.d[0] = {{-2, 3, 1.6f}, 35, 25}; p.d[1] = {{2, -3, 5}, 70, 60}; p.t[0] = {{9, 6.5f, 1.4f}, -45, -8}; p.t[1] = {{4, -6.5f, 3.2f}, -40, -5}; p.co[0] = V3(-8, 0, -1); p.co[1] = V3(-15, 1, 3); p.co[2] = V3(-19, 2, 12); p.cad = {{13, 1, 10}, {12, 1.5f, 2}, {4, 1.5f, 0.9f}, {-9, 4, 0.9f}, {-17, 8, 2}}; }
    if (n == 3) { p.ch = V3(6.5f, 0, 26.5f); p.cp = -13; p.pe = V3(-10.5f, 0, 24); p.pp = -10; p.lomo = 1.5f; p.np = 26; p.hp = 2; p.d[0] = {{17, 4, 13}, 75, 65}; p.d[1] = {{14, -4, 9}, 60, 55}; p.t[0] = {{-5, 4.6f, 1.3f}, -20, 0}; p.t[1] = {{-12, -4.6f, 1.3f}, -4, 0}; p.co[0] = V3(-9, 0, 0); p.co[1] = V3(-17, 1, 5); p.co[2] = V3(-24, 2, 13); } }
  if (c == 'a') {
    if (n == 0) { p.ch = V3(2, 0, 14.5f); p.cp = 2; p.pe = V3(-14, 0, 20); p.pp = 14; p.np = 6; p.hp = -4; p.jaw = 34; p.oreja = 1; p.poloD = V3(-1, 0.8f, 0.6f); p.d[0] = {{14, 6, 1.3f}, -30, 0}; p.d[1] = {{9, -6.5f, 1.3f}, -30, 0}; p.t[0] = {{-10, 6, 1.3f}, -50, 0}; p.t[1] = {{-14, -6, 1.3f}, -50, 0}; p.co[0] = V3(-7, 1, 6); p.co[1] = V3(-9, 6, 14); p.co[2] = V3(-2, 15, 18); p.cad = {{14, 0, 3}, {11, 3, 0.9f}, {0, 10, 0.9f}, {-11, 13, 0.9f}}; }
    if (n == 1) { p.ch = V3(8, 0, 40); p.cp = -10; p.pe = V3(-11, 0, 36.5f); p.pp = 4; p.lomo = 0; p.np = 10; p.hp = -6; p.jaw = 46; p.oreja = 1; p.poloD = V3(-1, 0.1f, -0.2f); p.d[0] = {{30, 9.5f, 36}, -88, -20}; p.d[1] = {{28, -9, 32}, -80, -15}; p.t[0] = {{-41, 4.2f, 23}, 70, 55}; p.t[1] = {{-37.5f, -4.2f, 16.5f}, 60, 45}; p.co[0] = V3(-9, 0, -1); p.co[1] = V3(-18, -2, 1); p.co[2] = V3(-25, -7, 8); p.cad = {{13, 1, 24}, {6, 2, 15}, {-4, 3, 11}, {-16, 5, 13}}; }
    if (n == 2) { p.ch = V3(5, 0, 17.5f); p.cp = 14; p.pe = V3(-12, 0, 27.5f); p.pp = 18; p.np = -8; p.hp = 2; p.hr = 16; p.hy = -6; p.jaw = 11; p.oreja = 0.8f; p.poloD = V3(-1, 0.5f, 0.3f); p.d[0] = {{17, 6, 1.3f}, -35, 0}; p.d[1] = {{10, -6.5f, 1.3f}, -20, 0}; p.t[0] = {{-14, 4.4f, 2.2f}, 20, 20}; p.t[1] = {{-20, -4.4f, 8}, 60, 50}; p.co[0] = V3(-6, -1, 6); p.co[1] = V3(-12, -6, 11); p.co[2] = V3(-20, -13, 9); p.cad = {{13, 1, 4}, {9, 3, 0.9f}, {-2, 9, 0.9f}, {-13, 13, 0.9f}}; } }
  if (c == 'p') { p.ch = V3(2, 0, 25.5f); p.cp = -16; p.cr = 8; p.cy = 8; p.pe = V3(-13, 0, 23.5f); p.pp = -8; p.np = 55; p.ny = 18; p.hp = -20; p.hy = 30; p.hr = -22; p.jaw = 32; p.oreja = 1; p.d[0] = {{14, 8, 7}, 40, 40}; p.d[1] = {{9, -6.5f, 1.3f}, -10, 0}; p.t[0] = {{-10, 5.5f, 1.3f}, -25, 0}; p.t[1] = {{-16, -5.5f, 1.3f}, -15, 0}; p.co[0] = V3(-6, 1, -4); p.co[1] = V3(-9, 4, -10); p.co[2] = V3(-3, 8, -16); }
  if (c == 'd') {  // cae, se derrite y queda el cuero con el bozal y la cadena
    auto pata = [&](bool atras, int i, V3 l, V3 v, V3 q) { Bone B = atras ? Bone{rotZ(p.py) * rotY(p.pp) * rotX(p.pr), p.pe} : Bone{rotZ(p.cy) * rotY(p.cp) * rotX(p.cr), p.ch}; Pie& k = atras ? p.t[i] : p.d[i]; k.p = B(l); k.p.z = std::max(k.p.z, 1.3f); k.v = B.dir(v); k.q = B.dir(q); if (k.p.z < 2) k.q.z = std::max(k.q.z, 0.f); };
    p.oreja = 0.9f;
    if (n == 0) { p.ch = V3(0, 0, 25); p.cp = -26; p.cy = 16; p.cr = -8; p.pe = V3(-13, -2, 20); p.pp = -18; p.py = 8; p.np = 62; p.hp = -34; p.hy = 34; p.hr = 24; p.jaw = 46; p.d[0] = {{14, 11, 15}, 50, 40}; p.d[1] = {{12, -8, 11}, 60, 50}; p.t[0] = {{-9, 6, 1.3f}, -30, 0}; p.t[1] = {{-14, -7, 1.3f}, -20, 0}; p.co[0] = V3(-6, 2, -3); p.co[1] = V3(-9, 8, -8); p.co[2] = V3(-6, 16, -11); p.cad = {{13, -3, 14}, {12, -7, 4}, {4, -13, 1}, {-6, -17, 0.9f}}; }
    if (n == 1) { p.ch = V3(2, 2, 10); p.cp = 10; p.cy = 32; p.cr = -28; p.pe = V3(-11, -7, 18); p.pp = 20; p.py = 28; p.pr = -14; p.np = -2; p.hp = 14; p.hy = 26; p.hr = -26; p.jaw = 36; p.brasa = 0.85f; p.d[0] = {{12, 14, 1.3f}, -75, 0}; p.d[1] = {{14, -3, 1.3f}, -60, 0}; p.t[0] = {{-6, -2, 1.3f}, -40, 0}; p.t[1] = {{-12, -14, 1.3f}, -25, 0}; p.co[0] = V3(-4, -6, 5); p.co[1] = V3(-6, -14, 8); p.co[2] = V3(-6, -21, 5); p.cad = {{15, 6, 1.5f}, {13, -2, 0.9f}, {13, -11, 0.9f}, {8, -20, 0.9f}}; p.derr = 0.3f; p.charco = V3(4, 0, 0); }
    if (n >= 2) { static const float h[3] = {6.4f, 3.0f, 0.6f}, r[3] = {-62, -78, -86}, d[3] = {0.55f, 0.88f, 1.0f}, b[3] = {0.65f, 0.38f, 0}, w[3] = {0.95f, 0.70f, 0.5f}, j[3] = {30, 26, 20}, g[3] = {1, 0.72f, 0.5f}, co[3] = {0, 0.75f, 0.84f}; int k = n - 2;
      p.ch = V3(-1, 5, h[k]); p.pe = V3(-4, -11, h[k] * 0.85f); p.cy = 74; p.py = 66; p.cr = p.pr = r[k]; p.chato = w[k]; p.derr = d[k]; p.brasa = b[k]; p.charco = V3(6, 0, 0); p.lomo = 0.5f; p.flaco = g[k]; p.costi = co[k]; p.hund = k * 1.0f;
      p.np = 4 - k; p.ny = -10; p.hp = 10 - k * 3; p.hy = -14; p.hr = -52 - k * 12; p.jaw = j[k]; p.oreja = 1.15f;
      pata(false, 0, V3(11 + k, 2, -20), V3(-0.3f, 0, 1), V3(1, 0, -0.3f)); pata(false, 1, V3(4 - k, -3 + k * 2, -19), V3(-0.1f, 0.2f, 1), V3(1, 0, -0.5f)); pata(true, 0, V3(3, 2, -20), V3(-0.5f, 0, 1), V3(1, 0, -0.4f)); pata(true, 1, V3(-6, -3 + k * 2, -18), V3(-0.6f, 0.2f, 1), V3(1, 0, -0.5f));
      p.co[0] = V3(-1, -8, 0.5f - h[k] * 0.5f); p.co[1] = V3(3, -16, 0.7f - h[k] * 0.8f); p.co[2] = V3(9, -22, 0.8f - h[k] * 0.8f); p.cad = {{8, 17, 1}, {15, 13, 1.2f}, {17, 4, 1.4f}, {12, -3, 1.6f}, {15, -10, 1.4f}, {11, -19, 1.2f}}; } }
  perro(m, p);
}
int main(int c, char** v) { Config cf; cf.name = "perro"; cf.ppu = 2; cf.rim = 2.8f; cf.rimCol = V3(0.26f, 0.46f, 0.95f); cf.sky = V3(0.42f, 0.46f, 0.64f); for (auto s : {"w0", "w1", "w2", "w3", "a0", "a1", "a2", "p"}) cf.frames.push_back({s, 5}); for (auto s : {"d0", "d1", "d2", "d3", "d4"}) cf.frames.push_back({s, 1}); return runMain(c, v, cf, build); }
