// Almamula: mula condenada que corre de noche arrastrando cadenas. Cuero chamuscado, crines y cola de fuego,
// placa de caldera remachada en la frente y el pecho, y las costillas abiertas en brasa: ahi duele.
// q: dither=0.03 contrast=1.03 sat=1.1 sharpen=0.45
#include "../sculpt.hpp"
#include <memory>
using namespace sc;

static V3 CAM(1, 0, 0);  // hacia la camara: lo actualiza correr() en cada rotacion, sirve para el corazon de las llamas

// ---------- cuerpo torneado: secciones elipticas sobre una curva ----------
struct Sec { V3 p, up; float w, u, d; };  // centro, arriba, medio ancho, alto, hondo
template <class T> static T crom(T a, T b, T c, T d, float t) { return (b * 2.f + (c - a) * t + (a * 2.f - b * 5.f + c * 4.f - d) * (t * t) + (b * 3.f - a - c * 3.f + d) * (t * t * t)) * 0.5f; }
struct Torno {
  struct Q { float d = 0, s = 0, a = 0, y = 0, h = 0, v = 0, t = 0; };  // distancia, seccion, largo recorrido, lado, alto, alto en -1..1, 0..1
  std::vector<V3> P, T, U, R; std::vector<float> A, I, S; float ca, cb; int n; V3 bc; float br = 0;
  Torno(const std::vector<Sec>& s, float ca, float cb, int sub = 5) : ca(ca), cb(cb) {
    int m = (int)s.size(); auto g = [&](int i) -> const Sec& { return s[std::max(0, std::min(m - 1, i))]; };
    for (int i = 0; i + 1 < m; i++) for (int k = 0; k < sub + (i + 2 == m ? 1 : 0); k++) { float t = k / (float)sub; const Sec &a = g(i - 1), &b = g(i), &c = g(i + 1), &e = g(i + 2);
      P.push_back(crom(a.p, b.p, c.p, e.p, t)); U.push_back(mix(b.up, c.up, t)); V3 r = crom(V3(a.w, a.u, a.d), V3(b.w, b.u, b.d), V3(c.w, c.u, c.d), V3(e.w, e.u, e.d), t); R.push_back(vmax(r, V3(0.08f))); S.push_back(i + t); }
    n = (int)P.size(); for (int i = 0; i < n; i++) { T.push_back(norm(P[std::min(i + 1, n - 1)] - P[std::max(i - 1, 0)])); U[i] = norm(U[i] - T[i] * dot(U[i], T[i])); bc += P[i] / (float)n; }
    A.push_back(0); for (int i = 0; i + 1 < n; i++) { V3 ab = P[i + 1] - P[i]; A.push_back(A[i] + len(ab)); I.push_back(1 / std::max(1e-6f, dot(ab, ab))); }
    for (int i = 0; i < n; i++) br = std::max(br, len(P[i] - bc) + std::max(R[i].x, std::max(R[i].y, R[i].z)));
  }
  Q operator()(V3 q) const {
    float bd = 1e18f, bt = 0; int bi = 0; for (int i = 0; i + 1 < n; i++) { V3 ab = P[i + 1] - P[i], v = q - P[i]; float t = clampf(dot(v, ab) * I[i], 0.f, 1.f); V3 r = v - ab * t; float d = dot(r, r); if (d < bd) { bd = d; bt = t; bi = i; } }
    V3 t = norm(mix(T[bi], T[bi + 1], bt)), u = mix(U[bi], U[bi + 1], bt); u = norm(u - t * dot(u, t)); V3 l = cross(u, t), r = mix(R[bi], R[bi + 1], bt), v = q - mix(P[bi], P[bi + 1], bt);
    Q k; k.y = dot(v, l); k.h = dot(v, u); k.s = mixf(S[bi], S[bi + 1], bt); float rh = k.h > 0 ? r.y : r.z, x = 0, re = 1; if (bi == 0 && bt <= 0) { x = dot(v, t); re = ca; } if (bi == n - 2 && bt >= 1) { x = dot(v, t); re = cb; }
    k.a = mixf(A[bi], A[bi + 1], bt) + x; k.t = sat(k.a / A.back()); k.v = k.h / rh; float ex = x / re, ey = k.y / r.x, gx = ex / re, gy = ey / r.x, gh = k.v / rh, k0 = std::sqrt(ex * ex + ey * ey + k.v * k.v), k1 = std::sqrt(gx * gx + gy * gy + gh * gh);
    k.d = k1 > 1e-5f ? k0 * (k0 - 1) / k1 : -std::min(r.x, rh); return k;
  }
};
using TornoP = std::shared_ptr<Torno>;
static TornoP torno(const std::vector<Sec>& s, float ca, float cb, int sub = 5) { return std::make_shared<Torno>(s, ca, cb, sub); }

// ---------- materiales ----------
static V3 fuegoCol(float t) {  // 0 rojo oscuro .. 1 blanco
  static const V3 c[6] = {hex(0x8a1606), hex(0xd43409), hex(0xff6a10), hex(0xffa320), hex(0xffdc5a), hex(0xfff6d0)}; t = sat(t) * 5; int i = std::min(4, (int)t); return mix(c[i], c[i + 1], t - i);
}
static Surf brasaS(float t) { Surf s; s.col = fuegoCol(t); s.emit = 1.15f; s.spec = 0; s.gloss = 1; return s; }
static Surf cuero(V3 l, V3 n, float cl) {  // cuero chamuscado: cl aclara. Grietas grandes y salteadas
  Surf s; float a = fbm(l, 0.13f, 4) * 0.5f + 0.5f, f = fbm(V3(l.x, l.y, l.z * 0.35f), 0.7f, 2) * 0.5f + 0.5f, v = voronoi(l + V3(fbm(l, 0.3f, 2)) * 1.4f, 0.17f), q = sat(fbm(l + V3(23), 0.09f, 2) * 4 + 0.35f), g = 1 - q * (1 - sat(v * 9));
  V3 c = mix(hex(0x1a0e10), hex(0x5f3a28), sat(a * 1.9f - 0.58f + cl)); c = mix(c, hex(0x6e280f), 0.34f * sat(fbm(l + V3(40), 0.12f, 3) * 3 - 0.3f)); s.col = mix(hex(0x0c0506), c, 0.12f + 0.88f * g) * (0.72f + 0.5f * f); s.col = s.col + V3(0.004f, 0.007f, 0.016f) * sat(n.z * 0.7f + 0.3f);
  s.spec = 0.34f; s.gloss = 16; s.bump = 0.22f * g + 0.16f * f + 0.25f * a; return s;
}
static Surf chapa(V3 l, float oxi) {  // chapa de caldera: gris gastado, oxido en manchas y rayones claros
  Surf s; float n = fbm(l, 0.16f, 3) * 0.5f + 0.5f, r = sat((fbm(l + V3(17), 0.21f, 3) * 0.5f + 0.5f - 0.57f + oxi) * 5), y = ridge(V3(l.x * 0.25f + l.y * 0.6f, l.y * 0.2f - l.z * 0.35f, l.z * 0.6f), 1, 1);
  s.col = mix(hex(0x4e535e) * (0.55f + 0.85f * n), hex(0x94400f) * (0.55f + 0.8f * n), r); s.col = mix(s.col, hex(0x9ca2ac), sat((y - 0.82f) * 6) * (1 - r) * 0.5f); s.metal = 1 - 0.9f * r; s.spec = mixf(0.6f, 0.1f, r); s.gloss = mixf(18, 7, r); s.bump = 0.12f * r * n + 0.05f * n; return s;
}

// marcas de bala que reboto: hundido oscuro con labio apenas claro, y rayones largos donde paso de costado
struct Tiro { float a, b, r; };
struct Raya { float a0, b0, a1, b1; };
struct Golpe { float h = 0, osc = 0, luz = 0; };
static Golpe golpes(float a, float b, const Tiro* t, int n, const Raya* y, int m) {
  Golpe g; for (int i = 0; i < n; i++) { float x = (a - t[i].a) / t[i].r, z = (b - t[i].b) / t[i].r, d = std::sqrt(x * x + z * z); if (d > 3) continue; float hoyo = std::exp(-d * d * d * 0.9f), labio = std::exp(-(d - 1.45f) * (d - 1.45f) * 8); g.h += -0.75f * hoyo + 0.18f * labio; g.osc = std::max(g.osc, sat(hoyo * 1.6f - 0.3f)); g.luz = std::max(g.luz, labio * 0.55f * sat(0.6f + 0.6f * (x + z))); }
  for (int i = 0; i < m; i++) { float u = y[i].a1 - y[i].a0, v = y[i].b1 - y[i].b0, q = sat(((a - y[i].a0) * u + (b - y[i].b0) * v) / (u * u + v * v)), d = std::hypot(a - y[i].a0 - u * q, b - y[i].b0 - v * q), w = 0.42f * std::sqrt(sat(4 * q * (1 - q))) + 0.05f, k = sstep(w + 0.25f, w - 0.1f, d); g.h -= 0.25f * k; g.luz = std::max(g.luz, k); }
  return g;
}
static Surf marca(Surf s, const Golpe& g) { s.col = mix(s.col, hex(0x17181f), g.osc * 0.9f); s.spec = mixf(s.spec, 0.1f, g.osc); s.col = mix(s.col, hex(0xb4bac4), sat(g.luz) * (1 - g.osc)); s.metal = mixf(s.metal, 1, g.luz); return s; }

// ---------- postura ----------
struct Pata { V3 p; float h = 0, pa = -32, ca = 0; V3 vh, vp, vc;  // casco, inclinacion de casco, cuartilla y cania (+ adelante); v*: direcciones libres
  static V3 d(V3 v, float a) { return dot(v, v) > 0 ? norm(v) : rotY(a) * V3(0, 0, 1); } };
struct Postura {
  V3 ch{12, 0, 40}, pe{-18, 0, 41}; float cp = 0, cy = 0, cr = 0, pp = 0, py = 0, pr = 0, lomo = 0.5f;
  V3 nuca{37, 0, 61}; float arco = 3, hp = 52, hy = 0, hr = 0, jaw = 2, oreja = 0;  // oreja: 0 paradas, 1 pegadas atras
  Pata d[2] = {{{21, 6.5f, 0}}, {{19, -6.5f, 0}}}, t[2] = {{{-19, 6, 0}}, {{-21, -6, 0}}};
  V3 cola{-0.95f, 0, 0.1f}; std::vector<V3> cadI = {{40, 8, 27}, {36, 11, 7}, {26, 13, 1}, {10, 14.5f, 1}, {-6, 15.5f, 1}}, cadD = {{40, -8, 27}, {36, -11, 7}, {27, -13, 1}, {12, -14, 1}, {-3, -15.5f, 1}}; float fuego = 1, viento = 0.6f, fase = 0, brasa = 1, abre = 1, pecho = 1, chato = 1, flaco = 1, hund = 0, costi = 0, tragar = 0; bool caido = false, suelto = false; Bone peto;  // brasa y abre: fuego interior y ancho de las grietas; chato, flaco, hund, costi: para el cuerpo caido
};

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

static void mula(Model& m, const Postura& p) {
  Bone C{rotZ(p.cy) * rotY(p.cp) * rotX(p.cr), p.ch}, P{rotZ(p.py) * rotY(p.pp) * rotX(p.pr), p.pe}, H{rotZ(p.hy) * rotY(p.hp) * rotX(p.hr), p.nuca};
  float w = p.chato, pw = p.pecho; V3 med = (C(-13, 0, 0) + P(4, 0, 0)) * 0.5f + norm(C.r.c + P.r.c) * p.lomo;
  TornoP tor = torno({{P(-11.5f, 0, 0.5f), P.r.c, 5.0f * w, 5.0f, 7.0f}, {P(-4, 0, 0), P.r.c, 8.8f * w, 9.2f, 10.0f}, {med, norm(C.r.c + P.r.c), 8.4f * w, 8.2f, 9.0f}, {C(-10, 0, -0.5f), C.r.c, 9.9f * w * pw, 9.4f, 11.8f * pw}, {C(-1, 0, 0), C.r.c, 9.4f * w * pw, 10.8f, 13.0f}, {C(8, 0, 0), C.r.c, 7.8f * w, 11.0f, 11.8f}, {C(14, 0, 0.5f), C.r.c, 5.4f * w, 8.0f, 8.6f}}, 5, 3);
  V3 nb = C(8, 0, 3.5f), ej = p.nuca - nb, nu = norm(C.r.c + V3(-ej.z, 0, ej.x) * 0.02f); V3 nm = (nb + p.nuca) * 0.5f + nu * p.arco;
  TornoP cue = torno({{nb, C.r.c, 6.4f * w, 7.5f, 9.5f}, {mix(nb, nm, 0.62f), nu, 5.4f * w, 7.0f, 8.6f}, {nm + (p.nuca - nm) * 0.25f, nu, 4.4f, 5.8f, 6.6f}, {p.nuca + H.r * V3(1.5f, 0, -2.2f), norm(nu + H.r.c - H.r.a), 3.5f, 3.6f, 4.4f}}, 3, 2);

  // grietas grandes entre las costillas: >0 adentro. l en coordenadas del pecho
  float W = 1.25f * p.abre; auto grieta = [=](V3 l) { static const float X[4] = {-17.0f, -13.3f, -9.6f, -6.0f}, L[4] = {5.6f, 8.0f, 7.4f, 5.2f}, Z[4] = {0.2f, -1.2f, -0.6f, -2.4f}; float g = -9, sg = l.y > 0 ? 0.f : 31.f; if (p.caido && l.y > 0) return g; for (int i = 0; i < 4; i++) { float q = (l.z - Z[i]) / L[i], xc = X[i] + 0.27f * (l.z + 1) + 0.75f * noise(V3(i * 7.f + sg, 3, l.z), 0.42f); g = std::max(g, W * (1 - q * q) * (1 + 0.35f * noise(V3(l.x, sg, l.z), 0.9f)) - std::fabs(l.x - xc)); } return g; };
  int CUERPO = m.mat([=](const Ctx& c) { auto k = (*tor)(c.w); V3 l = C.r.inv(c.w - C.o); Surf s = cuero(V3(k.a, k.y, k.h), c.n, 0.0f); if (l.x > -24 && l.x < 0 && std::fabs(l.y) > 3) { float g = grieta(l); if (g > 0.05f && p.brasa > 0.12f) return brasaS(sat(0.30f + 0.75f * g / 1.15f) * p.brasa); if (g > -1.6f) { float e = sat(-g / 1.6f); s.col = mix(hex(0x0a0404), s.col, sat(e * 1.4f)); if (p.brasa > 0.2f) { s.col = s.col + hex(0xd03a08) * (0.5f * (1 - e) * (1 - e) * p.brasa); } } } return s; });
  auto anillo = [=](const Torno::Q& k) { if (p.tragar <= 0 || k.v > 0.1f) return -9.f; float an = 1 - std::fabs(k.y) / 4.2f, u = k.a / 2.7f + 0.25f * noise(V3(k.y, k.a, 3), 0.5f), fr = std::fabs(u - std::floor(u) - 0.5f) * 2.7f; return p.tragar * 0.95f * an * sstep(3.5f, 7.0f, k.a) * sstep(33.0f, 26.0f, k.a) - fr; };  // >0 adentro de la rajadura
  int CUELLO = m.mat([=](const Ctx& c) { auto k = (*cue)(c.w); float g = anillo(k); if (g > 0.03f) return brasaS(sat(0.35f + 0.8f * g)); Surf s = cuero(V3(k.h, k.y + 9, k.a), c.n, 0.02f); if (g > -1.2f) { float e = sat(-g / 1.2f); s.col = mix(hex(0x3a0c04), s.col, e) + hex(0xd03a08) * (0.45f * (1 - e) * (1 - e)); } return s; });
  int CUERO = m.mat([=](const Ctx& c) { return cuero(c.l, c.n, 0.0f); });
  int CANIA = m.mat([=](const Ctx& c) { return cuero(c.l * 1.3f, c.n, -0.12f); });
  int CARA = m.mat([=](const Ctx& c) { return cuero(H.r.inv(c.w - H.o) * 1.1f + V3(60, 0, 0), c.n, 0.05f); });
  int CASCO = m.mat([=](const Ctx& c) { Surf s; float n = fbm(V3(c.l.x, c.l.y, c.l.z * 4), 0.4f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x34292a), hex(0x7a675a), n * n); s.spec = 0.4f; s.gloss = 20; s.bump = 0.2f * n; return s; });
  int SUELA = m.mat(mNoise(hex(0x2a1c18), hex(0x5e4838), 0.6f, 0.15f, 0.05f, 6));
  int HERR = m.mat(mMetal(hex(0x7e848e), hex(0xa04a12), 0.35f, 0.4f, 28));
  int HIERRO = m.mat(mMetal(hex(0x50555f), hex(0x9c430e), 0.45f, 0.3f, 26));
  int CADENA = m.mat(mMetal(hex(0x6c727e), hex(0x9a430f), 0.30f, 0.2f, 26));
  int DIENTE = m.mat(mBone(hex(0xe8d6a4), hex(0x7a6040)));
  int NARIZ = m.mat([=](const Ctx& c) { V3 l = H.r.inv(c.w - H.o); if (p.brasa > 0.2f && l.x < 21.9f) return brasaS(0.45f * p.brasa); Surf s; s.col = hex(0x120606); s.spec = 0.2f; return s; });
  int BOCA = m.mat([=](const Ctx& c) { V3 l = H.r.inv(c.w - H.o); float n = fbm(c.w, 0.4f, 3) * 0.5f + 0.5f; Surf s = brasaS(sat((19.5f - l.x) / 12 + (n - 0.5f) * 0.6f) * p.brasa); if (p.brasa < 0.2f) { s.emit = 0; s.col = hex(0x2a0c08); } return s; });
  int OREJA = m.mat([=](const Ctx& c) { float ad = sstep(0.1f, 0.5f, dot(c.n, H.r.c)); Surf s = cuero(V3(c.w.x, c.w.y, c.w.z) * 1.2f, c.n, 0.05f); s.col = s.col * mixf(1.2f, 0.4f, ad); return s; });
  int OJO = p.brasa > 0.2f ? m.mat(mEmber(hex(0xffa020), hex(0xfff2b0), 0.9f, 1.6f)) : m.mat(mPlain(hex(0x120606), 0.4f, 20));

  auto fin = [&]() { if (p.caido) m.custom(V3(0, 0, 0), 1, [](V3 q) { return -q.z; }).inter(); };  // el piso corta lo que queda debajo
  auto pliegue = [=](const Torno::Q& k) { return 0.5f * (1.25f - p.flaco) * std::sin(k.a * 1.9f + 2.2f * noise(V3(k.a, k.y, k.h), 0.16f) + k.h * 0.5f) * sstep(0.2f, -0.5f, k.v) + 0.35f * fbm(V3(k.a, k.y, k.h), 0.35f, 2); };  // arrugas de la panza vacia
  // tronco
  m.group(); m.use(CUERPO); m.custom(tor->bc, tor->br + 1, [=](V3 q) { auto k = (*tor)(q); if (k.d > 3) return k.d; float d = k.d, cost = std::sin((k.a - k.h * 0.25f) * 2 * PI / 3.7f), z = sstep(1.9f, 2.7f, k.s) * sstep(4.6f, 3.8f, k.s) * sstep(0.7f, 0.3f, k.v) * sstep(-0.98f, -0.7f, k.v); d -= 0.55f * z * (cost > 0 ? std::sqrt(cost) : cost); V3 l = C.r.inv(q - C.o); if (l.x > -24 && l.x < 0 && std::fabs(l.y) > 3) { float g = grieta(l); d += 1.5f * sstep(-0.1f, 0.8f, g) - 0.45f * std::exp(-(g + 0.5f) * (g + 0.5f) * 5); } if (p.caido) d += pliegue(k); return d * 0.8f; }); fin();
  m.group(4); m.use(CUELLO); m.custom(cue->bc, cue->br + 1, [=](V3 q) { auto k = (*cue)(q); if (k.d > 3) return k.d; float d = k.d; d -= 0.35f * std::sin(k.h * 1.1f + k.a * 0.35f) * sstep(0.95f, 0.6f, std::fabs(k.v)); if (p.tragar > 0) { float g = anillo(k); d += 0.8f * sstep(-0.15f, 0.5f, g) - 0.35f * std::exp(-(g + 0.6f) * (g + 0.6f) * 4) * (g > -3 ? 1.f : 0.f); } return d * 0.8f; }); fin();

  m.group(3); m.use(CUERO); for (int s = -1; s <= 1; s += 2) m.ell(C(12, s * 3.6f * w, -5.5f), V3(5.6f, 4.6f, 7.0f), C.r * rotY(-14)).k(1.5f); fin();  // pectorales

  // patas
  float gr = p.flaco; auto piso = [&](V3 a, float r) { a.z = std::max(a.z, r - p.hund); return a; };
  for (int i = 0; i < 2; i++) { float sd = i ? -1.f : 1.f;
    auto pie = [&](const Pata& a, V3 co, V3 F, V3 Q, float g) {  // casco, herradura, cuartilla y cania
      V3 vh = Pata::d(a.vh, a.h); V3 vp = norm(F - co), ad = vh * dot(vp, vh) - vp, hp = a.p; if (dot(ad, ad) < 0.01f) ad = rotY(90) * vh; ad = norm(ad); V3 la = cross(vh, ad); m.group(); m.use(CASCO); m.cyl(hp + vh * 0.7f, co + vh * 0.2f, 3.55f * g, 2.5f * g, 0.3f); m.use(SUELA); m.ell(hp + vh * 0.3f, V3(2.5f, 2.5f, 1.3f) * g, frameZ(vh)).sub(0.2f); fin();
      m.group(); m.use(HERR); m.custom(hp + vh * 0.5f, 4.1f * g, [=](V3 q) { V3 v = q - hp; float z = dot(v, vh), x = dot(v, ad), y = dot(v, la), r = std::sqrt(x * x + y * y), d = smaxf(std::fabs(r - 3.05f * g) - 0.85f * g, std::fabs(z - 0.55f) - 0.6f, 0.3f); return std::max(d, -std::max(std::fabs(y) - 1.5f * g, x)); }); fin();
      m.group(0.8f); m.use(CANIA); m.cone(co, F, 2.1f * g, 2.0f * g); m.sph(F, 2.45f * g).k(0.8f); m.cone(F, Q, 1.75f * g, 1.9f * g).k(0.8f); m.tor(co + vh * 0.2f, vh, 2.3f * g, 0.55f).k(0.4f); fin(); };
    { const Pata& a = p.d[i]; V3 co = a.p + Pata::d(a.vh, a.h) * 3.6f, F = co + Pata::d(a.vp, a.pa) * 4.2f, Q = F + Pata::d(a.vc, a.ca) * 9.0f, Q0 = Q, S = C(10, sd * 6.4f * w, -4), E = piso(ik2(S, Q, 9.5f, 13.5f, C.r * V3(-1, p.caido && sd < 0 ? 0.6f : 0.05f * sd, 0.1f)), 2.6f); V3 dq = Q - Q0; Pata b = a; b.p += dq; co += dq; F += dq;
      pie(b, co, F, Q, 1); m.group(2.5f); m.use(CUERO); m.cone(C(3, sd * 5.8f * w, 8), S, 4.4f * gr, 4.8f * gr); m.cone(S, E, 4.6f * gr, 3.4f * gr).k(1.5f); m.cone(C(0, sd * 6.6f * w, 3), E, 4.6f * gr, 2.8f * gr).k(1.5f); fin();
      m.group(1.2f); m.use(CUERO); m.cone(E, Q, 3.3f * gr, 2.1f * gr); m.cone(mix(E, Q, 0.05f) + C.dir(V3(1.1f, 0, 0)), mix(E, Q, 0.55f), 3.0f * gr, 1.5f * gr).k(1.2f); m.sph(E - norm(Q - E) * 1.4f, 2.3f * gr).k(1); m.ell(Q, V3(2.5f, 2.5f, 2.9f), frameZ(E - Q)).k(0.8f); fin(); }
    { const Pata& a = p.t[i]; V3 co = a.p + Pata::d(a.vh, a.h) * 3.6f, F = co + Pata::d(a.vp, a.pa) * 4.2f, J = F + Pata::d(a.vc, a.ca) * 11.5f, Hp = P(-3, sd * 5.2f * w, 0), J0 = J, K = piso(ik2(Hp, J, 14, 15.0f, P.r * V3(1, p.caido ? (sd < 0 ? 0.55f : 0.f) : 0.18f * sd, 0.1f)), 3.0f); V3 dq = J - J0; Pata b = a; b.p += dq; co += dq; F += dq;
      pie(b, co, F, J, 1); m.group(3); m.use(CUERO); m.cone(Hp, K, 7.2f * gr, 4.0f * gr); m.cone(P(-9, sd * 4.2f * w, 1), mix(K, J, 0.3f), 5.2f * gr, 2.6f * gr).k(2.5f); fin();
      m.group(1.2f); m.use(CUERO); m.cone(K, J, 3.9f * gr, 1.8f * gr); m.cone(mix(K, J, 0.05f) - P.dir(V3(1.6f, 0, 0)), mix(K, J, 0.6f), 3.2f * gr, 1.4f * gr).k(1.5f); m.sph(K, 3.9f * gr).k(1.2f); m.ell(J, V3(2.4f, 2.1f, 2.8f), frameZ(K - J)).k(0.8f); m.cone(J - norm(F - J) * 0.5f - P.dir(V3(0.8f, 0, 0)), J - norm(F - J) * 2.2f - P.dir(V3(1.6f, 0, 0)), 1.6f, 1.2f).k(0.6f); fin(); } }

  // cabeza: x va de la nuca al hocico, z sale de la frente
  Bone J = H.at(V3(3.5f, 0, -5.0f)).rot(rotY(p.jaw));
  TornoP cab = torno({{H(-1.5f, 0, -2.4f), H.r.c, 3.6f, 2.8f, 3.8f}, {H(4, 0, -1.9f), H.r.c, 4.4f, 3.0f, 4.8f}, {H(10, 0, -2.2f), H.r.c, 3.7f, 2.6f, 3.6f}, {H(15.5f, 0, -2.9f), H.r.c, 3.1f, 2.5f, 2.5f}, {H(20, 0, -3.3f), H.r.c, 3.7f, 2.9f, 2.6f}, {H(22.0f, 0, -3.7f), H.r.c, 3.3f, 2.3f, 2.2f}}, 2, 1.5f);
  m.group(1.5f); m.use(CARA); m.custom(cab->bc, cab->br, [=](V3 q) { return (*cab)(q).d * 0.85f; }); for (int s = -1; s <= 1; s += 2) { m.ell(H(3.6f, s * 2.7f, -5.4f), V3(5.0f, 1.9f, 4.3f), H.r).k(1.2f); m.ell(H(6.2f, s * 3.7f, 0.1f), V3(2.6f, 1.3f, 1.1f), H.r).k(0.6f); m.ell(H(20.8f, s * 2.5f, -1.7f), V3(2.6f, 1.3f, 1.6f), H.r * rotX(s * 30)).k(0.6f); }
  m.use(NARIZ); for (int s = -1; s <= 1; s += 2) m.ell(H(22.6f, s * 2.4f, -1.5f), V3(1.7f, 0.6f, 1.25f), H.r * rotX(s * 38)).sub(0.3f).mat_(NARIZ); fin();
  m.group(0.8f); m.use(CARA); TornoP man = torno({{J(0, 0, -1.4f), J.r.c, 3.0f, 1.8f, 2.8f}, {J(7, 0, -1.2f), J.r.c, 2.3f, 1.2f, 2.0f}, {J(13, 0, -0.9f), J.r.c, 2.1f, 1.0f, 1.6f}, {J(17, 0, -0.6f), J.r.c, 2.6f, 1.2f, 2.1f}}, 1.5f, 1.6f); m.custom(man->bc, man->br, [=](V3 q) { return (*man)(q).d * 0.85f; }); fin();
  // boca: horno, lengua de brasa y dientes de mula
  float ab = sat(p.jaw / 30); if (p.jaw > 6) { m.group(); m.use(BOCA); V3 g = mix(H(9, 0, -4.6f), J(5.5f, 0, 0.2f), 0.5f); m.ell(g, V3(6.5f, 2.0f, 0.6f + 2.8f * ab), H.r * rotY(p.jaw * 0.5f)); m.ell(J(10, 0, 0.3f), V3(6.0f, 1.5f, 0.7f), J.r); fin(); if (p.brasa > 0.2f) m.light(mix(H(20, 0, -6), J(16, 0, 1), 0.5f), V3(1, 0.45f, 0.12f), 24, 3.0f * ab * p.brasa); }
  m.group(); m.use(DIENTE); for (int i = -2; i <= 2; i++) { float y = i * 1.0f, x = -0.18f * i * i; m.box(H(22.4f + x, y, -5.9f), V3(0.42f, 0.46f, 1.25f), H.r * rotY(-14), 0.2f); m.box(J(17.9f + x, y * 0.9f, 1.4f), V3(0.42f, 0.42f, 1.25f), J.r * rotY(14), 0.2f); } fin();
  // orejas largas, una mordida
  for (int s = -1; s <= 1; s += 2) { V3 dir = norm(mix(V3(-0.90f, s * 0.26f, 0.36f), V3(-0.80f, s * 0.34f, -0.50f), p.oreja)), b = H(-0.6f, s * 2.5f, -0.4f); M3 R; R.c = H.r * dir; R.b = norm(H.r * V3(0, 1, 0) - R.c * dot(H.r * V3(0, 1, 0), R.c)); R.a = cross(R.b, R.c); m.group(0.8f); m.use(OREJA);
    m.custom(b + R.c * 6.5f, 8.5f, [=](V3 q) { V3 l = R.inv(q - b); float L = s < 0 ? 10.0f : 13.5f, t = sat(l.z / 13.5f), w = 2.25f * std::sqrt(sat(1.02f - t)) * (0.55f + 1.3f * t * (1 - t) * 2) + 0.15f, dx = std::fabs(l.y) - w, dy = std::fabs(l.x + l.y * l.y * 0.24f - 0.9f + 0.010f * l.z * l.z) - 0.6f, dz = std::max(-l.z - 1, l.z - L + (s < 0 ? 0.9f * std::sin(l.y * 2.2f) : 0.f)); return std::max(std::max(dx, dy), dz) * 0.65f - 0.15f; }); }
  // placa de la frente: dos chapas de caldera solapadas, nervio al medio, remaches y marcas de tiros
  static const Tiro DF[3] = {{1.8f, -1.9f, 0.85f}, {5.0f, 2.0f, 1.0f}, {11.0f, 1.5f, 0.8f}}; static const Raya YF[1] = {{8.6f, -2.6f, 12.4f, -0.4f}};
  auto anchoF = [](float x) { return x < 4 ? mixf(3.0f, 4.5f, sstep(-1.5f, 4, x)) : (x < 7 ? mixf(4.5f, 3.2f, sstep(4.2f, 6.4f, x)) : (x < 10 ? mixf(3.2f, 3.7f, sstep(7, 9.5f, x)) : mixf(3.7f, 1.6f, sstep(10, 15.5f, x)))); };
  int CHAPAF = m.mat([=](const Ctx& c) { V3 l = H.r.inv(c.w - H.o); Surf s = chapa(l + V3(5, 0, 0), 0.06f * sstep(2.2f, 1.2f, anchoF(l.x) - std::fabs(l.y))); return marca(s, golpes(l.x, l.y, DF, 3, YF, 1)); });
  m.group(); m.use(CHAPAF); m.custom(H(7, 0, 1), 11, [=](V3 q) { V3 l = H.r.inv(q - H.o); float zs = 2.1f - 0.085f * l.x - 0.075f * l.y * l.y + (l.x < 8.4f ? 0.45f : 0.f) + 0.55f * std::exp(-l.y * l.y * 1.6f) + golpes(l.x, l.y, DF, 3, YF, 1).h + 0.45f * sstep(1.25f, 0.8f, anchoF(l.x) - std::fabs(l.y)), d = std::fabs(l.z - zs) - 0.55f, o = std::max(std::fabs(l.y) - anchoF(l.x), std::max(-1.8f - l.x, l.x - 15.5f)); return smaxf(d, o, 0.4f) * 0.7f; });
  { static const float R[6][2] = {{-0.8f, 2.0f}, {3.8f, 3.6f}, {7.5f, 2.3f}, {10.6f, 2.8f}, {14.4f, 0}, {7.5f, 0}}; for (int i = 0; i < 6; i++) for (int s = -1; s <= 1; s += 2) { float x = R[i][0], y = R[i][1] * s; if (y == 0 && s > 0) continue; m.sph(H(x, y, 2.1f - 0.085f * x - 0.075f * y * y + (x < 8.4f ? 0.45f : 0.f) + 0.55f * std::exp(-y * y * 1.6f) + 0.75f), 0.66f); } }
  // cabezada y freno
  m.group(); m.use(HIERRO); for (int s = -1; s <= 1; s += 2) { m.bez(H(15.8f, 0, 0.3f), H(15.8f, s * 4.6f, 0.4f), H(15.4f, s * 3.5f, -4.6f), 0.62f, 0.62f); m.bez(H(15.4f, s * 3.4f, -3.4f), H(9, s * 5.6f, -4.2f), H(-0.2f, s * 4.1f, -3.0f), 0.6f, 0.6f); m.tor(H(15.6f, s * 3.8f, -5.6f), H.dir(V3(0.1f, 1, 0)), 1.75f, 0.5f); } fin();
  m.group(); m.use(OJO); for (int s = -1; s <= 1; s += 2) m.ell(H(7.0f, s * 3.95f, 0.55f), V3(0.95f, 1.5f, 0.85f), H.r * rotZ(s * 30)); if (p.brasa > 0.2f) m.light(H(9, 0, 5), V3(1, 0.5f, 0.12f), 9, 0.7f * p.brasa);

  // peto: tres chapas solapadas que cubren el pecho
  static const Tiro DP[5] = {{-4.4f, 3.4f, 1.15f}, {3.6f, -3.6f, 1.3f}, {5.2f, 4.0f, 0.95f}, {-4.4f, -5.0f, 1.05f}, {0.9f, -10.2f, 0.9f}}; static const Raya YP[2] = {{-1.4f, 5.6f, 2.2f, 0.6f}, {-6.6f, -1.2f, -2.6f, -2.8f}};
  auto anchoP = [](float z) { return z > 0 ? mixf(9.4f, 7.2f, sstep(1, 8, z)) : mixf(9.4f, 3.6f, sstep(-2, -14.5f, z)); }; auto lama = [](float z) { float u = (z + 14.5f) / 7.4f; return u - std::floor(u); };
  auto petoX = [=](float y, float z) { float v = z + 1; return 19.2f - 0.050f * y * y - (z > -1 ? 0.020f : 0.034f) * v * v + 0.75f * lama(z) + 0.7f * std::exp(-y * y * 0.8f) + golpes(y, z, DP, 5, YP, 2).h + 0.5f * sstep(1.7f, 1.1f, anchoP(z) - std::fabs(y)); };
  Bone B = p.suelto ? p.peto : C; int CHAPAP = m.mat([=](const Ctx& c) { V3 l = B.r.inv(c.w - B.o); Surf s = chapa(V3(l.y, l.z, l.x), 0.13f * sstep(0.25f, 0.02f, lama(l.z)) + 0.08f * sstep(2.6f, 1.6f, anchoP(l.z) - std::fabs(l.y))); return marca(s, golpes(l.y, l.z, DP, 5, YP, 2)); });
  m.group(); m.use(CHAPAP); m.custom(B(17, 0, -3), 16, [=](V3 q) { V3 l = B.r.inv(q - B.o); if (l.x < 8) return 2.f + (8 - l.x) * 0.5f; float d = std::fabs(l.x - petoX(l.y, l.z)) - 0.6f, o = std::max(std::fabs(l.y) - anchoP(l.z), std::max(-14.2f - l.z, l.z - 8.0f)); return smaxf(d, o, 0.4f) * 0.62f; });
  for (int i = 0; i < 3; i++) for (int j = -2; j <= 2; j++) { float z = -8.2f + i * 7.4f, wz = anchoP(z) - 1.1f, y = j / 2.f * wz; m.sph(B(petoX(y, z) + 0.6f, y, z), 0.8f); } fin();
  if (!p.suelto) { m.group(); m.use(HIERRO); for (int s = -1; s <= 1; s += 2) m.bez(C(17.0f, s * 6.6f, 6.6f), C(11, s * 10.5f, 11), C(1.5f, s * 5.0f, 12.6f), 0.8f, 0.8f); }

  // costillas quemadas que asoman cuando el cuero se vacia
  if (p.costi > 0) { m.group(0.4f); m.use(m.mat([=](const Ctx& c) { Surf s = mBone(hex(0xc9b184), hex(0x4a3222))(c); s.col = mix(s.col, hex(0x1a0f0c), 0.75f * sat(std::fabs(c.t - 0.45f) * 3.2f - 0.55f)); return s; })); float al = 5.6f + 2.2f * (1 - p.costi); for (int i = 0; i < 7; i++) { float x = -17.5f + i * 3.4f, q = 1 - 0.05f * (i - 3) * (i - 3) * 0.6f; m.bez(C(x + 1.5f, -1, 8.5f), C(x + 0.3f, -al * 1.75f * q, 0.5f), C(x - 1.8f + 0.8f * hash1(i), -1.2f, -8.6f * q), 0.95f, 0.6f); } fin(); }

  // cadenas: cuelgan del freno y arrastran
  m.use(CADENA); for (int s = -1; s <= 1; s += 2) { std::vector<V3> q = s > 0 ? p.cadI : p.cadD; q.insert(q.begin(), H(15.6f, s * 3.9f, -7.6f)); cadena(m, q, 0.95f, 1.25f, 0.53f); }

  // crin y cola de fuego
  if (p.fuego > 0) { int k = 0; m.group(0.5f);
    auto mechon = [&](V3 b, V3 v0, V3 v1, float L, float R, float calor) { float f = p.fase + k * 1.9f, r = R; V3 sd = norm(cross(v1, V3(0.2f, 1, 0.1f))), y = norm(cross(v0, sd)); V3 a = b + v0 * (L * 0.34f) + sd * (std::sin(f) * 0.07f * L) + y * (std::cos(f * 1.3f) * 0.04f * L), c = a + norm(v0 + v1) * (L * 0.33f) - sd * (std::sin(f + 0.6f) * 0.12f * L), e = c + v1 * (L * 0.36f) + sd * (std::sin(f + 1.5f) * 0.15f * L);
      TornoP t = torno({{b, sd, r * 0.75f, r * 0.8f, r * 0.8f}, {a, sd, r * 0.85f, r, r}, {c, sd, r * 0.5f, r * 0.62f, r * 0.62f}, {e, sd, 0.12f, 0.12f, 0.12f}}, r * 0.7f, 0.3f, 4); float id = k * 3.1f; V3 eje = norm(e - b); k++;
      m.use(m.mat([=](const Ctx& x) { auto q = (*t)(x.w); float fr = sat(dot(x.n, CAM)), al = sstep(0.45f, 0.95f, dot(eje, CAM)), h = ridge(V3(q.y * 0.7f + id, q.h * 0.7f, q.a * 0.13f), 1, 2) * 0.5f + 0.5f; return brasaS(sat((1.02f - q.t * (1 - 0.55f * al)) * (0.42f + 0.72f * fr * fr) * calor + 0.26f * (h - 0.55f))); }));  // al: lengua que viene hacia la camara, se ve el corazon
      m.custom(t->bc, t->br, [=](V3 q) { return (*t)(q).d * 0.8f; }).k(0.9f); };
    float F = p.fuego; V3 at = norm(V3(-p.viento, 0, 1.0f)); const Torno& cu = *cue; int N = cu.n;
    for (int i = 0; i < 13; i++) { float u = (i + 0.3f) / 13.f * (N - 1); int a = std::min(N - 2, (int)u); V3 b = mix(cu.P[a], cu.P[a + 1], u - a) + cu.U[a] * (cu.R[a].y - 0.8f); float q = i / 12.f, L = (8.5f + 8.5f * std::sin(q * PI * 0.9f + 0.35f) + 3.5f * hash1(i + 7)) * F; V3 v0 = norm(cu.U[a] * 0.9f + at * 0.5f + V3(0, (i % 3 - 1) * 0.16f, 0)), v1 = norm(at + V3(-p.viento * 0.35f, (i % 3 - 1) * 0.12f, 0.1f)); mechon(b, v0, v1, L, 2.5f * std::sqrt(F), 1.0f); if (i % 2 == 0) mechon(b + V3(0, (i % 4 ? 1.4f : -1.4f), -0.6f), norm(v0 + V3(-0.4f, (i % 4 ? 0.5f : -0.5f), 0)), v1, L * 0.55f, 1.7f * std::sqrt(F), 1.25f); }
    V3 cb = P(-15.0f, 0, 4.0f); m.group(1.5f); m.use(CUERO); m.cone(P(-9.5f, 0, 3.6f), cb + p.cola * 2.0f, 2.8f, 1.3f); m.group(0.3f); for (int i = 0; i < 9; i++) { float q = (i - 4) / 4.f, L = (20 + 8 * hash1(i + 30) - 7 * std::fabs(q)) * F; V3 v0 = norm(P.dir(V3(-1, 0.16f * ((i * 2) % 3 - 1), 0.35f)) + p.cola * 0.3f + V3(0, 0, q * 0.35f)), v1 = norm(p.cola + V3(0, 0.22f * ((i * 2) % 3 - 1), q * 0.55f)); mechon(cb + p.cola * (i % 3) + V3(0, ((i * 2) % 3 - 1) * 0.7f, q * 1.0f), v0, v1, L, (1.7f + 0.5f * (i % 3)) * std::sqrt(F), 0.95f); }
    V3 lc(1, 0.36f, 0.07f); m.light(cu.P[N / 2] + cu.U[N / 2] * 12, lc, 26, 1.7f * F); m.light(cu.P[N / 5] + cu.U[N / 5] * 12, lc, 25, 1.5f * F); m.light(cb + p.cola * 6 + V3(0, 0, 3), lc, 24, 2.0f * F); }
  if (p.tragar > 0) m.light(cue->P[cue->n / 2] - cue->U[cue->n / 2] * 13, V3(1, 0.4f, 0.08f), 20, 1.6f * p.tragar);
  m.weakPoint("flanco", C(-11.2f, 9.2f * w * pw, -1), 7); m.weakPoint("flanco", C(-11.2f, -9.2f * w * pw, -1), 7); m.weakPoint("mascara", H(6.5f, 0, 1.8f), 8);
}

static void build(Model& m, const std::string& f, float) {
  Postura p; char c = f[0]; int n = f.size() > 1 ? f[1] - '0' : 0; (void)c; (void)n;
  if (c == 'w') {  // trote: diagonales
    p.fase = n * PI / 2; int a = n < 2 ? 0 : 1, b = 1 - a; float sa = a ? -1.f : 1.f;
    if (n & 1) { p.ch.z += 1.2f; p.pe.z += 1.0f; p.nuca.z += 1.5f; p.d[a] = {{21, 6.5f * sa, 0}, 0, -32, 2}; p.t[b] = {{-20, -6 * sa, 0}, 0, -30, -6}; p.d[b] = {{17, -6.5f * sa, 12}, 95, 100, 72}; p.t[a] = {{-23, 6 * sa, 9}, 50, 55, 28}; }
    else { p.ch.z -= 1.0f; p.pe.z -= 0.8f; p.nuca.z -= 1.0f; p.d[a] = {{32, 6.5f * sa, 0.6f}, -12, -45, -22}; p.t[b] = {{-9, -6 * sa, 0.6f}, -8, -45, -30}; p.d[b] = {{9, -6.5f * sa, 1.2f}, 28, 10, 28}; p.t[a] = {{-31, 6 * sa, 1.4f}, 34, 12, 26}; } }
  auto cad = [&](V3 a, V3 b, V3 d, V3 e, V3 g) { p.cadI = {a, b, d, e, g}; p.cadD.clear(); for (V3 v : p.cadI) p.cadD.push_back(V3(v.x + 1.5f, -v.y, v.z)); };
  if (c == 'w') { float k = (n & 1) ? 1.f : -1.f; p.cola = norm(V3(-0.9f, 0.16f * (n == 0 || n == 3 ? 1.f : -1.f), 0.06f + 0.10f * k)); cad(V3(40 + k, 9, 27), V3(35 - k * 1.5f, 11.5f, 7), V3(25 - k * 2, 13, 1), V3(9 - k * 2, 14.5f, 1), V3(-6 - k * 2, 15.5f + k, 1 + (k > 0 ? 1.2f : 0.f))); }
  if (c == 'c') {  // embestida: galope con la placa por delante
    p.oreja = 1; p.viento = 1.5f; p.fase = 0.7f + n * PI / 2; p.hp = 70; p.arco = 1.5f; p.nuca = V3(39, 0, 47); p.cola = V3(-1, 0, 0.22f); p.fuego = 1.1f; cad(V3(35, 9, 15), V3(24, 12, 5), V3(10, 13.5f, 1.5f), V3(-5, 14, 1), V3(-19, 15, 3));
    if (n == 0) { p.ch = V3(14, 0, 37.5f); p.cp = 3; p.pe = V3(-18, 0, 39); p.pp = 6; p.lomo = -0.8f; p.nuca = V3(42, 0, 45); p.d[0] = {{44, 6.5f, 9}, -35, -62, -55}; p.d[1] = {{37, -6.5f, 3.5f}, -25, -58, -42}; p.t[0] = {{-45, 6, 5}, 62, 48, 44}; p.t[1] = {{-38, -6, 1.6f}, 45, 30, 36}; }
    if (n == 1) { p.ch = V3(12, 0, 36.5f); p.cp = 9; p.pe = V3(-18, 0, 42); p.pp = 11; p.nuca = V3(39, 0, 43); p.hp = 66; p.d[0] = {{31, 6.5f, 0.4f}, -6, -44, -20}; p.d[1] = {{20, -6.5f, 0}, 0, -28, 4}; p.t[0] = {{-39, 6, 15}, 100, 95, 72}; p.t[1] = {{-33, -6, 20}, 115, 108, 85}; }
    if (n == 2) { p.ch = V3(9, 0, 38.5f); p.cp = 12; p.pe = V3(-15, 0, 38.5f); p.pp = -20; p.lomo = 1.6f; p.nuca = V3(36, 0, 45); p.hp = 72; p.d[0] = {{3, 5, 4}, 60, 45, 42}; p.d[1] = {{10, -5, 9}, 92, 95, 66}; p.t[0] = {{7, 9.5f, 0.4f}, -10, -48, -38}; p.t[1] = {{-1, -9.5f, 1.5f}, -14, -46, -34}; cad(V3(33, 10, 14), V3(26, 14, 2), V3(14, 15.5f, 1), V3(0, 15.5f, 1), V3(-13, 17, 1.5f)); }
    if (n == 3) { p.ch = V3(13, 0, 41); p.cp = -9; p.pe = V3(-17, 0, 38); p.pp = -9; p.nuca = V3(39, 0, 51); p.hp = 68; p.d[0] = {{29, 6.5f, 17}, 95, 100, 74}; p.d[1] = {{25, -6.5f, 11}, 88, 92, 62}; p.t[0] = {{-12, 7, 0}, 0, -34, -14}; p.t[1] = {{-22, -7, 0.4f}, 6, -22, 4}; } }
  if (c == 'a') {
    if (n == 0) { p.ch = V3(9, 0, 42); p.cp = -11; p.pe = V3(-18, 0, 38); p.pp = -7; p.nuca = V3(20, 0, 70); p.arco = 4.0f; p.hp = -36; p.jaw = 17; p.oreja = 0.75f; p.d[0] = {{29, 7.5f, 0}, -4, -40, -16}; p.d[1] = {{23, -7.5f, 0}, 0, -34, -6}; p.t[0] = {{-15, 7, 0}, 0, -34, -10}; p.t[1] = {{-23, -7, 0}, 0, -28, 2}; p.abre = 1.45f; p.pecho = 1.07f; p.fuego = 1.15f; p.viento = 0.25f; p.fase = 0.4f; p.tragar = 1; p.cola = norm(V3(-0.7f, 0.15f, 0.6f)); cad(V3(33, 10, 40), V3(33, 13, 12), V3(27, 15, 1), V3(12, 17, 1), V3(-2, 19, 1)); }
    if (n == 1) { p.ch = V3(13, 0, 37); p.cp = 7; p.pe = V3(-17, 0, 41); p.pp = 6; p.nuca = V3(42, 0, 55); p.arco = 1; p.hp = 16; p.jaw = 40; p.oreja = 1; p.d[0] = {{34, 9, 0.3f}, -5, -46, -24}; p.d[1] = {{26, -9, 0}, 0, -38, -10}; p.t[0] = {{-24, 7.5f, 0.2f}, 5, -20, 10}; p.t[1] = {{-31, -7.5f, 0.9f}, 20, 2, 20}; p.abre = 0.8f; p.fuego = 1.25f; p.viento = 1.1f; p.fase = 2.2f; p.cola = V3(-0.9f, -0.15f, 0.4f); cad(V3(48, 12, 24), V3(42, 15, 5), V3(31, 16, 1), V3(15, 17, 1), V3(0, 18, 1)); } }
  if (c == 'p') { p.ch = V3(11, 0, 26); p.cp = 13; p.cr = 7; p.pe = V3(-18, -1, 38.5f); p.pp = 15; p.nuca = V3(34, 9, 34); p.arco = 4; p.hp = 58; p.hy = 24; p.hr = 30; p.jaw = 9; p.oreja = 0.5f; p.d[0] = {{14, 9.5f, 3}, 100, 96, 84}; p.d[1] = {{35, -12, 0.5f}, -8, -52, -44}; p.t[0] = {{-15, 8, 0}, 0, -36, -14}; p.t[1] = {{-25, -8, 0}, 0, -26, 4}; p.fuego = 0.68f; p.viento = 0.1f; p.fase = 1.1f; p.brasa = 0.9f; p.abre = 1.35f; p.cola = norm(V3(-0.6f, -0.25f, -0.5f));
    p.cadI = {{40, 17, 5}, {33, 20, 1}, {19, 21, 1}, {5, 19, 1}}; p.cadD = {{40, 0, 6}, {38, -4, 1}, {26, -5, 1}, {12, -13, 1}, {0, -17, 1}}; }
  if (c == 'd') {  // se apaga: corcovea, vence las manos, cae de lado y queda el cuero con las chapas
    auto pata = [&](bool atras, int i, V3 l, V3 vh, V3 vp, V3 vc) { Bone B = atras ? Bone{rotZ(p.py) * rotY(p.pp) * rotX(p.pr), p.pe} : Bone{rotZ(p.cy) * rotY(p.cp) * rotX(p.cr), p.ch}; Pata& k = atras ? p.t[i] : p.d[i]; k.p = B(l); k.p.z = std::max(k.p.z, 3.2f - p.hund); k.vh = B.dir(vh); k.vp = B.dir(vp); k.vc = B.dir(vc); };
    if (n == 0) { p.ch = V3(6, 1, 43); p.cp = -20; p.cy = 10; p.cr = -8; p.pe = V3(-18, -2, 35.5f); p.pp = -12; p.py = 5; p.nuca = V3(20, 11, 68); p.arco = 5; p.hp = -4; p.hy = 34; p.hr = -20; p.jaw = 34; p.oreja = 1; p.d[0] = {{28, 12, 13}, 85, 92, 58}; p.d[1] = {{24, -7, 6}, 60, 62, 40}; p.t[0] = {{-13, 8, 0}, 0, -36, -14}; p.t[1] = {{-22, -9, 0}, 0, -26, 2}; p.fuego = 1.3f; p.viento = 0.1f; p.fase = 0.9f; p.abre = 1.6f; p.cola = norm(V3(-0.5f, -0.5f, 0.6f)); p.cadI = {{34, 26, 45}, {32, 27, 20}, {28, 27, 2}, {16, 30, 1}}; p.cadD = {{30, 14, 38}, {31, -4, 16}, {30, -14, 1}, {17, -22, 1}, {4, -27, 1}}; }
    if (n == 1) { p.ch = V3(8, 2, 23.5f); p.cp = 17; p.cy = 16; p.cr = -12; p.pe = V3(-18, -5, 36); p.pp = 17; p.py = 14; p.nuca = V3(27, 17, 33); p.arco = 4; p.hp = 46; p.hy = 40; p.hr = -28; p.jaw = 18; p.oreja = 0.8f; p.d[0] = {{12, 14, 3}, 100, 96, 84}; p.d[1] = {{22, -8, 3}, 98, 94, 82}; p.t[0] = {{-13, 4, 0}, 0, -36, -14}; p.t[1] = {{-21, -14, 0}, 0, -26, 4}; p.fuego = 0.9f; p.viento = 0; p.fase = 1.8f; p.abre = 1.5f; p.brasa = 0.95f; p.cola = norm(V3(-0.4f, -0.6f, 0.1f)); p.cadI = {{32, 30, 8}, {28, 33, 1}, {15, 34, 1}, {4, 31, 1}}; p.cadD = {{32, 10, 6}, {31, 2, 1}, {28, -10, 1}, {18, -23, 1}, {6, -29, 1}}; }
    if (n == 2) { p.ch = V3(2, 6, 16); p.cp = 7; p.cy = 44; p.cr = -52; p.pe = V3(-14, -14, 20); p.pp = 11; p.py = 42; p.pr = -40; p.nuca = V3(18, 31, 19); p.arco = 1; p.hp = 34; p.hy = 62; p.hr = -52; p.jaw = 16; p.oreja = 0.8f; p.flaco = 0.95f; pata(false, 0, V3(13, 4, -26), V3(-0.8f, 0, 0.3f), V3(-0.9f, 0, 0.2f), V3(0.75f, 0, 0.6f)); pata(false, 1, V3(21, -3, -28), V3(-0.2f, 0, 1), V3(-0.6f, 0, 0.8f), V3(-0.3f, 0, 1)); pata(true, 0, V3(6, 2, -30), V3(-0.2f, 0, 1), V3(-0.6f, 0, 0.8f), V3(-0.4f, 0, 1)); pata(true, 1, V3(-8, -3, -31), V3(0.3f, 0, 1), V3(-0.3f, 0, 1), V3(0, 0, 1)); p.fuego = 0.66f; p.viento = 0; p.fase = 2.8f; p.abre = 1.6f; p.brasa = 0.85f; p.cola = norm(V3(-0.1f, -0.9f, 0.1f)); p.cadI = {{18, 47, 2}, {14, 42, 1}, {24, 33, 1}, {28, 20, 1}}; p.cadD = {{23, 41, 3}, {30, 28, 1}, {28, 10, 1}, {30, -8, 1}, {24, -24, 1}}; }
    if (n >= 3) { int k = n - 3; p.caido = true; static const float Z[3] = {9.2f, 5.6f, 1.0f}, W[3] = {0.95f, 0.68f, 0.42f}, FU[3] = {0.42f, 0.20f, 0}, BR[3] = {0.7f, 0.42f, 0}, G[3] = {0.92f, 0.74f, 0.50f}, CO[3] = {0, 0.4f, 1}, HR[3] = {-76, -34, 30}, HZ[3] = {7.5f, 6.0f, 4.0f};
      p.ch = V3(-9, 8, Z[k]); p.cy = 80; p.cr = p.pr = -80 - k * 3; p.pe = V3(-11, -23, Z[k] * 0.92f); p.py = 78; p.nuca = V3(-4 + k, 36, HZ[k]); p.arco = 0; p.hp = 8 - k * 2; p.hy = 66 - k * 5; p.hr = HR[k]; p.jaw = 12; p.oreja = 0.7f + 0.15f * k; p.chato = W[k]; p.flaco = G[k]; p.costi = CO[k]; p.hund = k * 0.9f;
      pata(false, 0, V3(6, 3, -24 + k), V3(-0.9f, 0, 0.3f), V3(-0.95f, 0, 0.1f), V3(0.8f, 0, 0.55f)); pata(false, 1, V3(k ? 7.5f : 17.f, -3, k ? -26.f : -23.f), V3(-0.5f, 0, 0.8f), V3(-0.8f, 0, 0.5f), V3(0.1f, 0, 1)); pata(true, 0, V3(9, 2, -26 + k), V3(-0.4f, 0, 1), V3(-0.7f, 0, 0.7f), V3(-0.6f, 0, 0.8f)); pata(true, 1, V3(-6, -3, -27 + 2 * k), V3(0.2f, 0, 1), V3(-0.3f, 0, 1), V3(-0.3f, 0, 1));
      p.fuego = FU[k]; p.viento = 0; p.fase = 3.6f + k; p.abre = 1.5f; p.brasa = BR[k]; p.cola = norm(V3(-0.1f, -0.8f, 0.15f)); p.cadI = {{14, 52, 1.2f}, {17, 45, 1}, {20, 37, 1}, {16, 33, 1}}; p.cadD = {{12, 44, 1.5f}, {5, 32, 1}, {9, 18, 1}, {18, 4, 1}, {17, -10, 1}, {12, -27, 1}}; if (!k) { p.cadI = {{12, 50, 1.2f}, {8, 41, 1}, {17, 33, 1}, {13, 22, 1}}; p.cadD = {{15, 44, 1.5f}, {19, 27, 1}, {15, 9, 1}, {18, -8, 1}, {12, -26, 1}}; }
      if (k > 0) { p.suelto = true; V3 nn = norm(k == 1 ? V3(0.42f, 0.50f, 0.76f) : V3(0.24f, 0.06f, 0.97f)), tt = k == 1 ? V3(-1, 0.05f, 0) : V3(-1, -0.22f, 0); p.peto.r.a = nn; p.peto.r.c = norm(tt - nn * dot(tt, nn)); p.peto.r.b = cross(p.peto.r.c, nn); p.peto.o = (k == 1 ? V3(10, 26, 7.0f) : V3(12, 26, 4.2f)) - p.peto.r * V3(19, 0, -3); } } }
  mula(m, p);
}

// igual que runMain, pero avisa a los materiales donde esta la camara
static int correr(int argc, char** argv, Config cf, BuildFn build) {
  std::string dir = ".", only, rotsS; int ss = 3, threads = 2;
  for (int i = 1; i < argc; i++) { std::string a = argv[i]; auto nx = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); }; if (a == "--out") dir = nx(); else if (a == "--frames") only = nx(); else if (a == "--rots") rotsS = nx(); else if (a == "--ss") ss = std::stoi(nx()); else if (a == "--threads") threads = std::stoi(nx()); else if (a == "--ppu") cf.ppu = std::stof(nx()); }
  auto has = [](const std::string& l, const std::string& k) { return l.empty() || ("," + l + ",").find("," + k + ",") != std::string::npos; }; std::string sys = "mkdir -p '" + dir + "'"; if (std::system(sys.c_str())) return 1;
  FILE* fb = std::fopen((dir + "/" + cf.name + ".raw").c_str(), "wb"); FILE* fj = std::fopen((dir + "/" + cf.name + ".json").c_str(), "w"); if (!fb || !fj) return 1;
  std::fprintf(fj, "{\"name\":\"%s\",\"ppu\":%g,\"shots\":[", cf.name.c_str(), cf.ppu); bool first = true; size_t off = 0;
  for (size_t i = 0; i < cf.frames.size(); i++) { auto& f = cf.frames[i]; if (!has(only, f.name)) continue; Model m; m.mat(mPlain(V3(0.5f, 0.5f, 0.5f))); build(m, f.name, 0); m.finish();
    for (int r = 0; r < f.rots; r++) { if (!has(rotsS, std::to_string(r))) continue; float th = rad(f.rots > 1 ? r * 45.f : 0.f), el = rad(cf.elev); CAM = V3(std::cos(th) * std::cos(el), std::sin(th) * std::cos(el), std::sin(el));
      Shot s; render(cf, m, r, f.rots, ss, threads, s); std::fwrite(s.px.data(), 1, s.px.size(), fb);
      std::fprintf(fj, "%s\n{\"frame\":\"%s\",\"rot\":%d,\"rots\":%d,\"w\":%d,\"h\":%d,\"ax\":%.2f,\"ay\":%.2f,\"off\":%zu,\"weak\":[", first ? "" : ",", f.name.c_str(), r, f.rots, s.w, s.h, s.ax, s.ay, off); first = false; off += s.px.size();
      for (size_t k = 0; k < s.wid.size(); k++) std::fprintf(fj, "%s{\"id\":\"%s\",\"x\":%.1f,\"y\":%.1f,\"r\":%.1f,\"vis\":%d}", k ? "," : "", s.wid[k].c_str(), s.wxy[k * 4], s.wxy[k * 4 + 1], s.wxy[k * 4 + 2], (int)s.wxy[k * 4 + 3]); std::fprintf(fj, "]}"); } }
  std::fprintf(fj, "]}\n"); std::fclose(fb); std::fclose(fj); return 0;
}
int main(int c, char** v) { Config cf; cf.name = "almamula"; cf.ppu = 2; cf.rim = 2.2f; cf.rimCol = V3(0.28f, 0.44f, 0.92f); cf.sky = V3(0.40f, 0.43f, 0.60f); for (auto s : {"w0", "w1", "w2", "w3", "c0", "c1", "c2", "c3", "a0", "a1", "p"}) cf.frames.push_back({s, 5}); for (auto s : {"d0", "d1", "d2", "d3", "d4", "d5"}) cf.frames.push_back({s, 1}); return correr(c, v, cf, build); }
