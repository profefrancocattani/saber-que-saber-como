// sculpt.hpp: escultor SDF de ZAFRA. Modela figuras por codigo y las fotografia
// desde varios angulos para convertirlas en sprites pixelados, o en texturas repetibles.
//
// ESPACIO DEL MODELO: +X = adelante (hacia donde mira), +Y = izquierda del modelo, +Z = arriba.
// El piso es z=0 y el origen queda entre los pies. 1 unidad = 1 unidad del juego (una persona mide unas 58).
// ROTACIONES: rot 0 = de frente a camara; 1 = camara 45 grados hacia la izquierda del modelo (+Y);
// 2 = perfil (la figura mira hacia la IZQUIERDA de la imagen); 3 = tres cuartos de atras; 4 = de espaldas.
#pragma once
#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <map>
#include <string>
#include <thread>
#include <vector>

namespace sc {
constexpr float PI = 3.14159265358979f;
inline float rad(float d) { return d * PI / 180.f; }
inline float clampf(float x, float a, float b) { return x < a ? a : (x > b ? b : x); }
inline float sat(float x) { return clampf(x, 0.f, 1.f); }
inline float mixf(float a, float b, float t) { return a + (b - a) * t; }
inline float sstep(float a, float b, float x) { float t = sat((x - a) / (b - a)); return t * t * (3 - 2 * t); }

struct V3 {
  float x = 0, y = 0, z = 0;
  V3() {}
  V3(float x, float y, float z) : x(x), y(y), z(z) {}
  explicit V3(float s) : x(s), y(s), z(s) {}
  V3 operator+(V3 o) const { return {x + o.x, y + o.y, z + o.z}; }
  V3 operator-(V3 o) const { return {x - o.x, y - o.y, z - o.z}; }
  V3 operator*(float s) const { return {x * s, y * s, z * s}; }
  V3 operator*(V3 o) const { return {x * o.x, y * o.y, z * o.z}; }
  V3 operator/(float s) const { return {x / s, y / s, z / s}; }
  V3 operator-() const { return {-x, -y, -z}; }
  V3& operator+=(V3 o) { x += o.x; y += o.y; z += o.z; return *this; }
};
inline V3 operator*(float s, V3 v) { return v * s; }
inline float dot(V3 a, V3 b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
inline V3 cross(V3 a, V3 b) { return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x}; }
inline float len(V3 a) { return std::sqrt(dot(a, a)); }
inline V3 norm(V3 a) { float l = len(a); return l > 1e-9f ? a / l : V3(0, 0, 1); }
inline V3 mix(V3 a, V3 b, float t) { return a + (b - a) * t; }
inline V3 vmax(V3 a, V3 b) { return {std::max(a.x, b.x), std::max(a.y, b.y), std::max(a.z, b.z)}; }
inline V3 vabs(V3 a) { return {std::fabs(a.x), std::fabs(a.y), std::fabs(a.z)}; }
// espejo izquierda/derecha
inline V3 mirY(V3 a) { return {a.x, -a.y, a.z}; }

// matriz por columnas: a,b,c son los ejes locales x,y,z en el mundo
struct M3 {
  V3 a{1, 0, 0}, b{0, 1, 0}, c{0, 0, 1};
  V3 operator*(V3 v) const { return a * v.x + b * v.y + c * v.z; }      // local -> mundo
  V3 inv(V3 v) const { return {dot(a, v), dot(b, v), dot(c, v)}; }      // mundo -> local
  M3 operator*(const M3& o) const { M3 r; r.a = (*this) * o.a; r.b = (*this) * o.b; r.c = (*this) * o.c; return r; }
};
inline M3 rotX(float d) { float c = std::cos(rad(d)), s = std::sin(rad(d)); M3 m; m.b = {0, c, s}; m.c = {0, -s, c}; return m; }  // + inclina hacia -Y
inline M3 rotY(float d) { float c = std::cos(rad(d)), s = std::sin(rad(d)); M3 m; m.a = {c, 0, -s}; m.c = {s, 0, c}; return m; }  // + inclina hacia adelante (+X)
inline M3 rotZ(float d) { float c = std::cos(rad(d)), s = std::sin(rad(d)); M3 m; m.a = {c, s, 0}; m.b = {-s, c, 0}; return m; }  // + gira a la izquierda (+Y)
// base cuyo eje z local apunta a dir; hint define hacia donde mira el x local
inline M3 frameZ(V3 dir, V3 hint = V3(1, 0, 0)) {
  M3 m; m.c = norm(dir); V3 h = hint;
  if (std::fabs(dot(norm(h), m.c)) > 0.98f) h = std::fabs(m.c.z) < 0.9f ? V3(0, 0, 1) : V3(0, 1, 0);
  m.b = norm(cross(m.c, h)); m.a = cross(m.b, m.c); return m;
}
// marco con posicion: util como "hueso"
struct Bone {
  M3 r; V3 o;
  V3 operator()(V3 p) const { return o + r * p; }
  V3 operator()(float x, float y, float z) const { return o + r * V3(x, y, z); }
  V3 dir(V3 d) const { return r * d; }
  Bone rot(M3 m) const { return {r * m, o}; }
  Bone at(V3 p) const { return {r, (*this)(p)}; }
};
// cinematica inversa de dos huesos: codo o rodilla entre a y el objetivo t. pole = hacia donde se dobla
inline V3 ik2(V3 a, V3& t, float l1, float l2, V3 pole) {
  V3 d = t - a; float L = len(d), mx = (l1 + l2) * 0.999f;
  if (L > mx) { t = a + d * (mx / L); d = t - a; L = mx; }
  if (L < 1e-4f) L = 1e-4f;
  float x = (l1 * l1 - l2 * l2 + L * L) / (2 * L), h = std::sqrt(std::max(0.f, l1 * l1 - x * x));
  V3 u = d / L, pv = pole - u * dot(pole, u);
  return a + u * x + norm(pv) * h;
}
inline V3 bezp(V3 a, V3 b, V3 c, float t) { float s = 1 - t; return a * (s * s) + b * (2 * s * t) + c * (t * t); }

// ---------- ruido ----------
// PERIOD > 0 hace que todo el ruido se repita cada PERIOD unidades (para texturas repetibles)
inline float& PERIOD() { static float p = 0; return p; }
inline uint32_t hsh(int x, int y, int z) {
  uint32_t h = (uint32_t)x * 374761393u + (uint32_t)y * 668265263u + (uint32_t)z * 2147483647u + 1274126177u;
  h = (h ^ (h >> 13)) * 1274126177u; h ^= h >> 16; h *= 2246822519u; return h ^ (h >> 13);
}
inline float hash3(int x, int y, int z) { return (hsh(x, y, z) & 0xffffff) / float(0x1000000); }
inline float hash1(int n) { return hash3(n, 17, 91); }
inline int wrapi(int i, int n) { if (n <= 0) return i; i %= n; return i < 0 ? i + n : i; }
inline float vnoise(V3 p, int per = 0) {  // -1..1
  float fx = std::floor(p.x), fy = std::floor(p.y), fz = std::floor(p.z);
  int ix = (int)fx, iy = (int)fy, iz = (int)fz; float u = p.x - fx, v = p.y - fy, w = p.z - fz;
  u = u * u * u * (u * (u * 6 - 15) + 10); v = v * v * v * (v * (v * 6 - 15) + 10); w = w * w * w * (w * (w * 6 - 15) + 10);
  auto H = [&](int a, int b, int c) { return hash3(wrapi(ix + a, per), wrapi(iy + b, per), wrapi(iz + c, per)); };
  float r = mixf(mixf(mixf(H(0, 0, 0), H(1, 0, 0), u), mixf(H(0, 1, 0), H(1, 1, 0), u), v),
                 mixf(mixf(H(0, 0, 1), H(1, 0, 1), u), mixf(H(0, 1, 1), H(1, 1, 1), u), v), w);
  return r * 2 - 1;
}
// ruido a frecuencia fr (celdas por unidad). Con PERIOD, fr*PERIOD debe ser entero o se redondea.
inline float noise(V3 p, float fr = 1) {
  float P = PERIOD(); if (P > 0) { int n = std::max(1, (int)std::lround(fr * P)); fr = n / P; return vnoise(p * fr, n); }
  return vnoise(p * fr, 0);
}
inline float fbm(V3 p, float fr = 1, int oct = 4, float g = 0.5f) { float a = 1, s = 0, n = 0; for (int i = 0; i < oct; i++) { s += a * noise(p + V3(i * 7.f * (PERIOD() > 0 ? 0 : 1)), fr); n += a; a *= g; fr *= 2; } return s / n; }
inline float ridge(V3 p, float fr = 1, int oct = 4) { float a = 1, s = 0, n = 0; for (int i = 0; i < oct; i++) { s += a * (1 - 2 * std::fabs(noise(p, fr))); n += a; a *= 0.5f; fr *= 2; } return s / n; }
// voronoi: devuelve distancia al borde (0 en la grieta) y el id de celda
inline float voronoi(V3 p, float fr, float* id = nullptr) {
  int n = 0; float P = PERIOD(); if (P > 0) { n = std::max(1, (int)std::lround(fr * P)); fr = n / P; } p = p * fr;
  int ix = (int)std::floor(p.x), iy = (int)std::floor(p.y), iz = (int)std::floor(p.z); float d1 = 1e9, d2 = 1e9; uint32_t bi = 0;
  for (int a = -1; a <= 1; a++) for (int b = -1; b <= 1; b++) for (int c = -1; c <= 1; c++) {
    int x = ix + a, y = iy + b, z = iz + c, wx = wrapi(x, n), wy = wrapi(y, n), wz = wrapi(z, n);
    V3 q(x + hash3(wx, wy, wz), y + hash3(wx + 57, wy, wz), z + hash3(wx, wy + 113, wz)); float d = dot(q - p, q - p);
    if (d < d1) { d2 = d1; d1 = d; bi = hsh(wx, wy, wz); } else if (d < d2) d2 = d;
  }
  if (id) *id = (bi & 0xffff) / 65536.f;
  return std::sqrt(d2) - std::sqrt(d1);
}

// ---------- materiales ----------
inline V3 lin(V3 c) { auto f = [](float v) { return v <= 0.04045f ? v / 12.92f : std::pow((v + 0.055f) / 1.055f, 2.4f); }; return {f(c.x), f(c.y), f(c.z)}; }
inline V3 hex(uint32_t h) { return lin(V3(((h >> 16) & 255) / 255.f, ((h >> 8) & 255) / 255.f, (h & 255) / 255.f)); }
struct Surf {              // lo que un material devuelve en un punto
  V3 col{0.5f, 0.5f, 0.5f};  // color lineal (usar hex(0xRRGGBB))
  float spec = 0.15f, gloss = 12;  // brillo: intensidad y dureza
  float metal = 0;           // 1 = el reflejo toma el color del material
  float emit = 0;            // >0 = brasa o luz: usa las rampas de brillo pleno
  float bump = 0;            // altura para relieve fino (unidades)
};
// l = posicion local de la pieza (z a lo largo del hueso en cap/cone/bez), w = posicion en el mundo, t = 0..1 a lo largo del hueso
struct Ctx { V3 l, w; float t; V3 n; };
using MatFn = std::function<Surf(const Ctx&)>;
struct Material { MatFn fn; };

// ---------- piezas ----------
enum Kind { SPH, ELL, CAP, CONE, BOX, CYL, TOR, BEZ, FN };
enum Op { ADD, SUB, INT, PAINT };
struct Prim {
  Kind kind; Op op = ADD; V3 a, b, c; float r1 = 0, r2 = 0, rnd = 0, kk = 0; M3 R; int mat = 0;
  float da = 0, df = 0, dz = 0; int dk = 0; std::function<float(V3)> fn, dfn; V3 bc, off; float br = 0; float soft = 0.3f;
  // encadenables:
  Prim& mat_(int m) { mat = m; return *this; }
  Prim& k(float v) { kk = v; return *this; }                       // suavidad de la union con lo anterior del grupo
  Prim& sub(float v = 0) { op = SUB; kk = v; return *this; }       // resta del grupo
  Prim& inter(float v = 0) { op = INT; kk = v; return *this; }     // interseca el grupo
  Prim& paint(int m, float s = 0.3f) { op = PAINT; mat = m; soft = s; return *this; }  // cambia el material donde toca, sin cambiar la forma
  Prim& bumpy(float amp, float freq) { dk = 1; da = amp; df = freq; return *this; }            // relieve de ruido
  Prim& fiber(float amp, float across, float along = 0.12f) { dk = 2; da = amp; df = across; dz = along; return *this; }  // hebras a lo largo del hueso
  Prim& crack(float amp, float freq) { dk = 3; da = amp; df = freq; return *this; }            // grietas o escamas
  Prim& disp(float amp, std::function<float(V3)> f) { dk = 4; da = amp; dfn = f; return *this; } // relieve propio: f(posicion local) en -1..1
};
inline float smin(float a, float b, float k) { if (k <= 0) return std::min(a, b); float h = std::max(k - std::fabs(a - b), 0.f) / k; return std::min(a, b) - h * h * k * 0.25f; }
inline float smaxf(float a, float b, float k) { return -smin(-a, -b, k); }

struct Light { V3 p, col; float rad, inten; };
struct Weak { std::string id; V3 p; float r; };   // punto debil: se exporta su posicion en pixeles por cuadro
struct Group { int i0 = 0, i1 = 0; float k = 0; V3 bc; float br = 0; };

struct Model {
  std::vector<Prim> pr; std::vector<Group> gr; std::vector<Material> mats; std::vector<Light> lights; std::vector<Weak> weak; int cur = 0;
  int mat(MatFn f) { mats.push_back({f}); return (int)mats.size() - 1; }
  void use(int m) { cur = m; }
  // empieza un grupo nuevo. k = suavidad con que se une a los grupos anteriores. Las restas solo afectan a su grupo.
  void group(float k = 0) { Group g; g.i0 = g.i1 = (int)pr.size(); g.k = k; gr.push_back(g); }
  Prim& add(Prim p) { if (gr.empty()) group(); p.mat = cur; pr.push_back(p); gr.back().i1 = (int)pr.size(); return pr.back(); }
  Prim& sph(V3 c, float r) { Prim p; p.kind = SPH; p.a = c; p.r1 = r; p.bc = c; p.br = r; return add(p); }
  Prim& ell(V3 c, V3 r, M3 R = M3()) { Prim p; p.kind = ELL; p.a = c; p.b = r; p.R = R; p.bc = c; p.br = std::max(r.x, std::max(r.y, r.z)); return add(p); }
  Prim& cap(V3 a, V3 b, float r) { return cone(a, b, r, r); }
  Prim& cone(V3 a, V3 b, float r1, float r2) { Prim p; p.kind = CONE; p.a = a; p.b = b; p.r1 = r1; p.r2 = r2; p.R = frameZ(b - a); p.bc = (a + b) * 0.5f; p.br = len(b - a) * 0.5f + std::max(r1, r2); return add(p); }
  Prim& box(V3 c, V3 half, M3 R = M3(), float round = 0) { Prim p; p.kind = BOX; p.a = c; p.b = half; p.R = R; p.rnd = round; p.bc = c; p.br = len(half); return add(p); }
  // cilindro (o cono truncado si r2 != r1) de tapas planas entre a y b
  Prim& cyl(V3 a, V3 b, float r1, float r2 = -1, float round = 0) { if (r2 < 0) r2 = r1; Prim p; p.kind = CYL; p.a = a; p.b = b; p.r1 = r1; p.r2 = r2; p.rnd = round; p.R = frameZ(b - a); p.bc = (a + b) * 0.5f; float h = len(b - a) * 0.5f, r = std::max(r1, r2); p.br = std::sqrt(h * h + r * r); return add(p); }
  Prim& tor(V3 c, V3 axis, float R, float r) { Prim p; p.kind = TOR; p.a = c; p.r1 = R; p.r2 = r; p.R = frameZ(axis); p.bc = c; p.br = R + r; return add(p); }
  // tubo curvo (bezier cuadratica) de radio r1 a r2: cuernos, colas, cadenas, cables, pliegues
  Prim& bez(V3 a, V3 b, V3 c, float r1, float r2) { Prim p; p.kind = BEZ; p.a = a; p.b = b; p.c = c; p.r1 = r1; p.r2 = r2; p.R = frameZ(c - a); p.bc = (a + c) * 0.5f * 0.5f + b * 0.5f; p.br = std::max(len(p.bc - a), std::max(len(p.bc - b), len(p.bc - c))) + std::max(r1, r2); return add(p); }
  // forma libre: f(posicion del mundo) = distancia. c y r acotan la esfera que la contiene
  Prim& custom(V3 c, float r, std::function<float(V3)> f) { Prim p; p.kind = FN; p.a = c; p.fn = f; p.bc = c; p.br = r; return add(p); }
  void light(V3 p, V3 col, float radius, float inten) { lights.push_back({p, col, radius, inten}); }
  void weakPoint(const char* id, V3 p, float r) { weak.push_back({id, p, r}); }
  // cadena de eslabones entre a y b con panza sag
  void chain(V3 a, V3 b, float sag, float link, float r) {
    V3 m = (a + b) * 0.5f - V3(0, 0, sag * 2); int n = std::max(2, (int)(len(b - a) * 1.15f / (link * 1.5f)));
    for (int i = 0; i < n; i++) { V3 p = bezp(a, m, b, (i + 0.5f) / n), q = bezp(a, m, b, (i + 0.6f) / n); V3 d = norm(q - p); V3 s = norm(cross(d, std::fabs(d.z) < 0.9f ? V3(0, 0, 1) : V3(1, 0, 0))); V3 u = cross(s, d); V3 ax = (i & 1) ? s : u; V3 w = cross(ax, d);
      V3 h = d * (link * 0.5f), e = w * (link * 0.32f); cap(p - h + e, p + h + e, r); cap(p - h - e, p + h - e, r); cap(p + h + e, p + h - e, r); cap(p - h + e, p - h - e, r); }
  }

  void finish() {
    for (auto& g : gr) { V3 c; int n = 0; for (int i = g.i0; i < g.i1; i++) if (pr[i].op == ADD) { c += pr[i].bc; n++; } if (!n) { g.br = -1; continue; } c = c / (float)n; float r = 0; for (int i = g.i0; i < g.i1; i++) if (pr[i].op == ADD) r = std::max(r, len(pr[i].bc - c) + pr[i].br + pr[i].da + pr[i].kk * 0.25f); g.bc = c; g.br = r; }
  }
  // modo textura: copia los grupos que tocan el borde para que el dibujo y sus sombras se repitan sin costura
  void tileCopies(float W, float H, float margin = 14) {
    size_t n = gr.size(); for (size_t gi = 0; gi < n; gi++) { Group g = gr[gi]; if (g.br < 0) continue; for (int i = -1; i <= 1; i++) for (int j = -1; j <= 1; j++) { if (!i && !j) continue; V3 o(0, i * W, j * H), c = g.bc + o; if (c.y + g.br < -margin || c.y - g.br > W + margin || c.z + g.br < -margin || c.z - g.br > H + margin) continue;
      Group ng = g; ng.bc = c; ng.i0 = (int)pr.size(); for (int k = g.i0; k < g.i1; k++) { Prim p = pr[k]; p.a += o; p.b = (p.kind == BOX || p.kind == ELL) ? p.b : p.b + o; p.c += o; p.bc += o; p.off += o; pr.push_back(p); } ng.i1 = (int)pr.size(); gr.push_back(ng); } }
  }
  void bounds(V3& c, float& r) const { c = V3(); int n = 0; for (auto& g : gr) if (g.br >= 0) { c += g.bc; n++; } c = c / std::max(1.f, (float)n); r = 0; for (auto& g : gr) if (g.br >= 0) r = std::max(r, len(g.bc - c) + g.br); }

  static float localT(const Prim& p, V3 q, V3& l) {
    switch (p.kind) {
      case CONE: case CYL: { V3 d = q - p.a; l = p.R.inv(d); float L = len(p.b - p.a); return L > 0 ? sat(l.z / L) : 0; }
      case BEZ: { float bt = 0, bd = 1e9; for (int i = 0; i <= 12; i++) { float t = i / 12.f, d = len(q - bezp(p.a, p.b, p.c, t)); if (d < bd) { bd = d; bt = t; } } V3 P = bezp(p.a, p.b, p.c, bt), T = norm(bezp(p.a, p.b, p.c, std::min(1.f, bt + 0.05f)) - bezp(p.a, p.b, p.c, std::max(0.f, bt - 0.05f))); M3 F = frameZ(T); l = F.inv(q - P); l.z = bt * (len(p.b - p.a) + len(p.c - p.b)); return bt; }
      case BOX: case ELL: l = p.R.inv(q - p.a); return 0.5f;
      default: l = q - p.a; return 0.5f;
    }
  }
  static float dispv(const Prim& p, V3 q) {
    V3 l; localT(p, q, l);
    if (p.dk == 1) return p.da * fbm(l + V3(p.a.x * 0.01f), p.df, 3);
    if (p.dk == 2) return p.da * ridge(V3(l.x * p.df, l.y * p.df, l.z * p.dz), 1, 2);
    if (p.dk == 3) return p.da * (std::min(1.f, voronoi(l, p.df) * 3.f) - 0.6f);
    return p.da * p.dfn(l);
  }
  static float primDist(const Prim& p, V3 q) {
    float d = 0;
    switch (p.kind) {
      case SPH: d = len(q - p.a) - p.r1; break;
      case ELL: { V3 l = p.R.inv(q - p.a); V3 e(l.x / p.b.x, l.y / p.b.y, l.z / p.b.z), g(e.x / p.b.x, e.y / p.b.y, e.z / p.b.z); float k0 = len(e), k1 = len(g); d = k1 > 1e-6f ? k0 * (k0 - 1) / k1 : -std::min(p.b.x, std::min(p.b.y, p.b.z)); break; }
      case CAP: case CONE: {
        V3 ba = p.b - p.a; float l2 = dot(ba, ba), rr = p.r1 - p.r2, a2 = l2 - rr * rr; if (l2 < 1e-6f || a2 <= 0) { d = std::min(len(q - p.a) - p.r1, len(q - p.b) - p.r2); break; }
        float il2 = 1 / l2; V3 pa = q - p.a; float y = dot(pa, ba), z = y - l2; V3 xv = pa * l2 - ba * y; float x2 = dot(xv, xv), y2 = y * y * l2, z2 = z * z * l2;
        float k = (rr > 0 ? 1.f : (rr < 0 ? -1.f : 0.f)) * rr * rr * x2;
        if ((z > 0 ? 1 : -1) * a2 * z2 > k) d = std::sqrt(x2 + z2) * il2 - p.r2; else if ((y > 0 ? 1 : -1) * a2 * y2 < k) d = std::sqrt(x2 + y2) * il2 - p.r1; else d = (std::sqrt(x2 * a2 * il2) + y * rr) * il2 - p.r1; break; }
      case BOX: { V3 l = vabs(p.R.inv(q - p.a)) - (p.b - V3(p.rnd)); V3 m = vmax(l, V3(0)); d = len(m) + std::min(std::max(l.x, std::max(l.y, l.z)), 0.f) - p.rnd; break; }
      case CYL: { V3 l = p.R.inv(q - p.a); float h = len(p.b - p.a) * 0.5f, x = std::sqrt(l.x * l.x + l.y * l.y), y = l.z - h; float r1 = p.r1 - p.rnd, r2 = p.r2 - p.rnd, hh = h - p.rnd;
        float k1x = r2, k1y = hh, k2x = r2 - r1, k2y = 2 * hh; float cax = x - std::min(x, (y < 0) ? r1 : r2), cay = std::fabs(y) - hh; float t = clampf(((k1x - x) * k2x + (k1y - y) * k2y) / (k2x * k2x + k2y * k2y), 0.f, 1.f);
        float cbx = x - k1x + k2x * t, cby = y - k1y + k2y * t; float s = (cbx < 0 && cay < 0) ? -1.f : 1.f; d = s * std::sqrt(std::min(cax * cax + cay * cay, cbx * cbx + cby * cby)) - p.rnd; break; }
      case TOR: { V3 l = p.R.inv(q - p.a); float x = std::sqrt(l.x * l.x + l.y * l.y) - p.r1; d = std::sqrt(x * x + l.z * l.z) - p.r2; break; }
      case BEZ: { float bt = 0, bd = 1e9; const int N = 8; for (int i = 0; i <= N; i++) { float t = i / (float)N; V3 e = q - bezp(p.a, p.b, p.c, t); float dd = dot(e, e); if (dd < bd) { bd = dd; bt = t; } }
        float st = 0.5f / N; for (int i = 0; i < 5; i++) { float t1 = sat(bt - st), t2 = sat(bt + st); V3 e1 = q - bezp(p.a, p.b, p.c, t1), e2 = q - bezp(p.a, p.b, p.c, t2); float d1 = dot(e1, e1), d2 = dot(e2, e2); if (d1 < bd) { bd = d1; bt = t1; } if (d2 < bd) { bd = d2; bt = t2; } st *= 0.5f; }
        d = std::sqrt(bd) - mixf(p.r1, p.r2, bt); break; }
      case FN: d = p.fn(q - p.off); break;
    }
    if (p.dk && std::fabs(d) < p.da * 2.5f + 0.05f) d -= dispv(p, q);
    return d;
  }
  float groupDist(const Group& g, V3 q) const {
    float gd = 1e9;
    for (int i = g.i0; i < g.i1; i++) { const Prim& p = pr[i]; if (p.op == PAINT) continue; float lb = p.op == INT ? -1e9f : len(q - p.bc) - p.br - p.da;
      if (p.op == ADD) { if (lb > gd + p.kk) continue; gd = smin(gd, primDist(p, q), p.kk); }
      else if (p.op == SUB) { if (lb > p.kk - gd) continue; gd = smaxf(gd, -primDist(p, q), p.kk); }
      else gd = smaxf(gd, primDist(p, q), p.kk); }
    return gd;
  }
  float dist(V3 q) const {
    float d = 1e9;
    for (auto& g : gr) { if (g.br < 0) continue; float lb = len(q - g.bc) - g.br; if (lb > d + g.k) continue; if (lb > 4.f + g.k) { d = std::min(d, lb); continue; } d = smin(d, groupDist(g, q), g.k); }
    return d;
  }
  V3 normal(V3 p, float e) const { const V3 k1(1, -1, -1), k2(-1, -1, 1), k3(-1, 1, -1), k4(1, 1, 1); return norm(k1 * dist(p + k1 * e) + k2 * dist(p + k2 * e) + k3 * dist(p + k3 * e) + k4 * dist(p + k4 * e)); }
  Surf surf(V3 q, V3 n, bool withBump = true) const {
    struct W { float w; const Prim* p; }; std::vector<W> ws; float dmin = 1e9; float best = 1e9;
    for (auto& g : gr) { if (g.br < 0 || len(q - g.bc) - g.br > 1.5f + g.k) continue; float gd = groupDist(g, q); best = std::min(best, gd); }
    for (auto& g : gr) { if (g.br < 0 || len(q - g.bc) - g.br > 1.5f + g.k) continue; float gd = groupDist(g, q); if (gd > best + 0.05f + g.k) continue; float gp = gd - best;
      for (int i = g.i0; i < g.i1; i++) { const Prim& p = pr[i]; if (p.op != ADD && p.op != SUB) continue; if (p.op == SUB) { if (p.mat == 0) continue; float d = std::fabs(primDist(p, q)); if (d < 0.12f) { ws.push_back({-1.f - gp, &p}); dmin = std::min(dmin, gp); } continue; } float d = primDist(p, q) + gp; ws.push_back({d, &p}); dmin = std::min(dmin, d); } }
    Surf o; o.col = V3(0); o.spec = o.gloss = o.metal = o.emit = o.bump = 0; float tw = 0;
    for (auto& w : ws) { float d = w.w <= -1.f ? 0.f : w.w - dmin; float bw = std::max(0.08f, w.p->kk * 0.3f); float x = 1 - d / bw; if (x <= 0) continue; x = x * x; Ctx c; c.w = q; c.n = n; c.t = localT(*w.p, q, c.l); Surf s = mats[w.p->mat].fn(c);
      o.col += s.col * x; o.spec += s.spec * x; o.gloss += s.gloss * x; o.metal += s.metal * x; o.emit += s.emit * x; o.bump += s.bump * x; tw += x; }
    if (tw > 0) { float i = 1 / tw; o.col = o.col * i; o.spec *= i; o.gloss *= i; o.metal *= i; o.emit *= i; o.bump *= i; }
    for (auto& g : gr) { if (g.br < 0 || len(q - g.bc) - g.br > 1.5f + g.k) continue; for (int i = g.i0; i < g.i1; i++) { const Prim& p = pr[i]; if (p.op != PAINT) continue; float w = sstep(p.soft, -p.soft, primDist(p, q)); if (w <= 0) continue; Ctx c; c.w = q; c.n = n; c.t = localT(p, q, c.l); Surf s = mats[p.mat].fn(c);
      o.col = mix(o.col, s.col, w); o.spec = mixf(o.spec, s.spec, w); o.gloss = mixf(o.gloss, s.gloss, w); o.metal = mixf(o.metal, s.metal, w); o.emit = mixf(o.emit, s.emit, w); o.bump = mixf(o.bump, s.bump, w); } }
    return o;
  }
};

// ---------- materiales listos (se pueden copiar y cambiar) ----------
inline MatFn mPlain(V3 a, float spec = 0.12f, float gloss = 10) { return [=](const Ctx&) { Surf s; s.col = a; s.spec = spec; s.gloss = gloss; return s; }; }
// dos colores mezclados por ruido, con relieve
inline MatFn mNoise(V3 a, V3 b, float fr, float bump = 0.15f, float spec = 0.12f, float gloss = 10) { return [=](const Ctx& c) { Surf s; float n = fbm(c.l, fr, 4) * 0.5f + 0.5f; s.col = mix(a, b, sat((n - 0.5f) * 1.8f + 0.5f)); s.bump = bump * n; s.spec = spec; s.gloss = gloss; return s; }; }
// hebras a lo largo del hueso: paja, pelo, tendones
inline MatFn mFiber(V3 a, V3 b, float across, float along = 0.1f, float bump = 0.25f, float spec = 0.1f) { return [=](const Ctx& c) { Surf s; float n = ridge(V3(c.l.x * across, c.l.y * across, c.l.z * along), 1, 3) * 0.5f + 0.5f; float m = fbm(c.l, 0.25f, 3) * 0.5f + 0.5f; s.col = mix(a, b, sat(n * 1.3f - 0.3f + (m - 0.5f) * 0.6f)); s.bump = bump * n; s.spec = spec; s.gloss = 14; return s; }; }
// metal con manchas de oxido
inline MatFn mMetal(V3 base, V3 rust, float rustK = 0.4f, float fr = 0.35f, float gloss = 40) { return [=](const Ctx& c) { Surf s; float n = fbm(c.l, fr, 5) * 0.5f + 0.5f; float r = sstep(1 - rustK - 0.12f, 1 - rustK + 0.12f, n + 0.2f * fbm(c.l, fr * 5, 2)); s.col = mix(base * (0.75f + 0.5f * n), rust * (0.5f + 0.8f * n), r); s.metal = 1 - r; s.spec = mixf(0.9f, 0.08f, r); s.gloss = mixf(gloss, 6, r); s.bump = 0.12f * r * n; return s; }; }
// tela gastada con trama y mugre
inline MatFn mCloth(V3 a, V3 dirt, float weave = 3.0f, float dirtK = 0.5f) { return [=](const Ctx& c) { Surf s; float w = std::sin(c.l.x * weave * 2) * std::sin(c.l.z * weave * 2 + c.l.y * weave * 2); float n = fbm(c.l, 0.22f, 4) * 0.5f + 0.5f; s.col = mix(a, dirt, sat((n - (1 - dirtK)) * 3)) * (0.9f + 0.12f * w); s.bump = 0.05f * w + 0.25f * n; s.spec = 0.03f; s.gloss = 4; return s; }; }
inline MatFn mLeather(V3 a, V3 b) { return [=](const Ctx& c) { Surf s; float v = std::min(1.f, voronoi(c.l, 0.9f) * 4), n = fbm(c.l, 0.3f, 4) * 0.5f + 0.5f; s.col = mix(a, b, sat(n * 1.4f - 0.2f)) * (0.72f + 0.28f * v); s.bump = 0.12f * v + 0.2f * n; s.spec = 0.28f; s.gloss = 18; return s; }; }
inline MatFn mBone(V3 a, V3 dark) { return [=](const Ctx& c) { Surf s; float n = fbm(c.l, 0.4f, 5) * 0.5f + 0.5f, r = ridge(c.l, 0.35f, 3) * 0.5f + 0.5f; s.col = mix(dark, a, sat(n * 1.7f - 0.15f)) * (0.8f + 0.2f * sat(1.4f - r)); s.bump = 0.2f * n; s.spec = 0.2f; s.gloss = 16; return s; }; }
// brasa: emite luz, con vetas. a = borde, b = centro
inline MatFn mEmber(V3 a, V3 b, float fr = 0.5f, float e = 1.6f) { return [=](const Ctx& c) { Surf s; float n = fbm(c.l, fr, 4) * 0.5f + 0.5f; s.col = mix(a, b, sat(n * 1.8f - 0.4f)); s.emit = e; s.spec = 0; s.gloss = 1; return s; }; }

// ---------- camara, luces y salida ----------
struct Frame { std::string name; int rots = 5; };   // rots: 5 (se espejan las otras 3) u 8, o 1 para muertes y objetos
struct Config {
  std::string name = "modelo"; float ppu = 2;       // pixeles por unidad del juego
  float elev = 9;                                   // inclinacion de camara hacia abajo, en grados
  V3 key = V3(-0.28f, 0.80f, 0.58f), keyCol = V3(1.55f, 1.42f, 1.18f);  // direccion en espacio de camara (derecha, arriba, hacia camara)
  V3 rimCol = V3(0.34f, 0.46f, 0.95f); float rim = 0.9f;                  // luces de contorno, a los dos lados
  V3 sky = V3(0.36f, 0.38f, 0.52f), ground = V3(0.24f, 0.15f, 0.11f); float exposure = 1.0f;
  bool persp = false; V3 eye, look; float fov = 60; int w = 0, h = 0;     // perspectiva: armas en primera persona e imagenes
  bool tile = false; float tileW = 64, tileH = 64;                        // textura: mira a -X, cubre y en [0,tileW), z en [0,tileH); usar repeticion con PERIOD
  float alphaCut = 0.5f; float normEps = 0.06f; float stepK = 0.8f; float far = 600;
  std::vector<Frame> frames;
};
using BuildFn = std::function<void(Model&, const std::string& frame, float t)>;

struct Shot { std::string frame; int rot; int w, h; float ax, ay; std::vector<uint8_t> px; std::vector<std::string> wid; std::vector<float> wxy; };

inline void render(const Config& cf, const Model& m, int rot, int nrot, int ss, int threads, Shot& out) {
  V3 bc; float br; m.bounds(bc, br);
  float th = rad(nrot > 1 ? rot * (nrot == 8 || nrot == 5 ? 45.f : 360.f / nrot) : 0.f), el = rad(cf.elev);
  V3 toCam(std::cos(th) * std::cos(el), std::sin(th) * std::cos(el), std::sin(el)); V3 fwd = -toCam; V3 right = norm(cross(fwd, V3(0, 0, 1))), up = cross(right, fwd);
  V3 eye; float px = 1 / cf.ppu; int W, H; float x0 = 0, y0 = 0;
  if (cf.persp) { eye = cf.eye; fwd = norm(cf.look - cf.eye); right = norm(cross(fwd, V3(0, 0, 1))); up = cross(right, fwd); W = cf.w; H = cf.h; }
  else if (cf.tile) { fwd = V3(-1, 0, 0); right = V3(0, 1, 0); up = V3(0, 0, 1); W = (int)std::lround(cf.tileW * cf.ppu); H = (int)std::lround(cf.tileH * cf.ppu); }
  else { float cx = dot(bc, right), cy = dot(bc, up); int l = (int)std::floor((cx - br) * cf.ppu) - 2, r = (int)std::ceil((cx + br) * cf.ppu) + 2, b = (int)std::floor((cy - br) * cf.ppu) - 2, t = (int)std::ceil((cy + br) * cf.ppu) + 2; W = r - l; H = t - b; x0 = l * px; y0 = t * px; }
  out.w = W; out.h = H; out.ax = cf.persp || cf.tile ? 0 : -x0 * cf.ppu; out.ay = cf.persp || cf.tile ? 0 : y0 * cf.ppu; out.px.assign((size_t)W * H * 5, 0);
  V3 key = norm(right * cf.key.x + up * cf.key.y - fwd * cf.key.z), rl = norm(right * -0.85f + up * 0.42f + fwd * 0.5f), rr = norm(right * 0.85f + up * 0.42f + fwd * 0.5f);
  float tanF = std::tan(rad(cf.fov) * 0.5f), tstart = cf.tile ? 0 : 0;
  auto ray = [&](float fx, float fy, V3& o, V3& d) {  // en pixeles
    if (cf.persp) { float ux = (2 * fx / W - 1) * tanF * W / H, uy = (1 - 2 * fy / H) * tanF; o = eye; d = norm(fwd + right * ux + up * uy); }
    else if (cf.tile) { o = V3(60, fx * px, cf.tileH - fy * px); d = fwd; }
    else { o = right * (x0 + fx * px) + up * (y0 - fy * px) + fwd * (dot(bc, fwd) - br - 2); d = fwd; } };
  float tmax = cf.persp ? cf.far : (cf.tile ? 140 : 2 * br + 4);
  auto march = [&](V3 o, V3 d, float t0, float tm, float eps) { float t = t0; for (int i = 0; i < 160 && t < tm; i++) { float h = m.dist(o + d * t); if (h < eps) return t; t += std::max(h * cf.stepK, eps * 0.6f); } return -1.f; };
  auto shade = [&](V3 p, V3 v, float& em) {
    V3 n = m.normal(p, cf.normEps); Surf s = m.surf(p, n);
    if (s.bump != 0) { float e = 0.12f; V3 t1 = norm(cross(n, std::fabs(n.z) < 0.9f ? V3(0, 0, 1) : V3(1, 0, 0))), t2 = cross(n, t1); float b1 = m.surf(p + t1 * e, n).bump, b2 = m.surf(p + t2 * e, n).bump; V3 g = t1 * ((b1 - s.bump) / e) + t2 * ((b2 - s.bump) / e); float gl = len(g); if (gl > 1.2f) g = g * (1.2f / gl); n = norm(n - g); }
    em = s.emit; if (s.emit > 0.99f) return s.col * s.emit;
    float ao = 0, sc = 1; for (int i = 1; i <= 5; i++) { float h = 0.35f * i * i * 0.42f + 0.1f; float d = m.dist(p + n * h); ao += (h - d) * sc; sc *= 0.62f; } ao = sat(1 - ao * 0.55f);
    float sh = 1, t = 0.35f; V3 so = p + n * 0.12f; if (dot(n, key) > 0) for (int i = 0; i < 30 && t < 46; i++) { float h = m.dist(so + key * t); sh = std::min(sh, 9 * h / t); if (sh < 0.01f) { sh = 0; break; } t += clampf(h, 0.35f, 5.f); } sh = sh * sh * (3 - 2 * sh);
    float ndl = sat(dot(n, key)); V3 hv = norm(key - v); float sp = std::pow(sat(dot(n, hv)), s.gloss) * s.spec * (s.gloss + 6) * 0.045f;
    V3 L = cf.keyCol * (ndl * sh); V3 amb = mix(cf.ground, cf.sky, n.z * 0.5f + 0.5f) * ao;
    float r1 = sat(dot(n, rl)), r2 = sat(dot(n, rr)), fr = std::pow(1 - sat(-dot(n, v)), 2.f); V3 rim = cf.rimCol * (cf.rim * (r1 + r2) * (0.35f + 0.65f * fr) * (0.35f + 0.65f * ao));
    V3 c = s.col * (L + amb + rim); V3 sc3 = mix(V3(1, 1, 1), s.col * 2.2f, s.metal); c += sc3 * cf.keyCol * (sp * sh * (ndl > 0 ? 1.f : 0.f));
    if (s.metal > 0) { V3 rf = v - n * (2 * dot(n, v)); float ev = sstep(-0.3f, 0.9f, rf.z) * 0.8f + 0.25f * sstep(0.2f, 0.35f, std::sin(rf.z * 9 + rf.x * 3)); c += s.col * V3(0.9f, 0.95f, 1.1f) * (ev * s.metal * 0.75f * ao); }
    for (auto& l : m.lights) { V3 d = l.p - p; float D = len(d); if (D > l.rad) continue; d = d / D; float a = 1 - D / l.rad; a *= a; c += s.col * l.col * (l.inten * a * (0.25f + 0.75f * sat(dot(n, d)))); }
    return mix(c * cf.exposure, s.col * std::max(1.f, s.emit), sat(s.emit)); };
  std::atomic<int> row(0);
  auto work = [&]() { int y; while ((y = row++) < H) for (int x = 0; x < W; x++) { V3 acc; float A = 0, E = 0; for (int sy = 0; sy < ss; sy++) for (int sx = 0; sx < ss; sx++) { V3 o, d; ray(x + (sx + 0.5f) / ss, y + (sy + 0.5f) / ss, o, d); float t = march(o, d, tstart, tmax, 0.02f); if (t < 0) continue; float em = 0; V3 c = shade(o + d * t, d, em); auto tm = [](float v) { v = std::max(0.f, v); return v / (1 + v * 0.18f) ; }; c = V3(tm(c.x), tm(c.y), tm(c.z)); c = V3(std::min(c.x, 1.f), std::min(c.y, 1.f), std::min(c.z, 1.f)); acc += c; A += 1; if (em > 0.5f) E += 1; }
      uint8_t* q = &out.px[((size_t)y * W + x) * 5]; float n = (float)(ss * ss); if (A > 0) { V3 c = acc / A; auto g = [](float v) { v = v <= 0.0031308f ? v * 12.92f : 1.055f * std::pow(v, 1 / 2.4f) - 0.055f; return (uint8_t)std::lround(sat(v) * 255); }; q[0] = g(c.x); q[1] = g(c.y); q[2] = g(c.z); } q[3] = (uint8_t)std::lround(255 * A / n); q[4] = A > 0 ? (uint8_t)std::lround(255 * E / A) : 0; } };
  std::vector<std::thread> ts; for (int i = 0; i < threads; i++) ts.emplace_back(work); for (auto& t : ts) t.join();
  for (auto& w : m.weak) { float fx, fy, dep; V3 o, d; if (cf.persp) { V3 r = w.p - eye; float z = dot(r, fwd); fx = (dot(r, right) / (z * tanF * W / H) + 1) * W / 2; fy = (1 - dot(r, up) / (z * tanF)) * H / 2; dep = len(r); } else { fx = (dot(w.p, right) - x0) * cf.ppu; fy = (y0 - dot(w.p, up)) * cf.ppu; dep = dot(w.p, fwd) - (dot(bc, fwd) - br - 2); }
    ray(fx, fy, o, d); float t = march(o, d, tstart, tmax, 0.02f); float vis = (t < 0 || t > dep - w.r * 1.35f - 0.6f) ? 1.f : 0.f; out.wid.push_back(w.id); out.wxy.insert(out.wxy.end(), {fx - out.ax, out.ay - fy, w.r * cf.ppu, vis}); }
}

// Programa principal. Uso:
//   ./modelo --out DIR [--frames a,b,c] [--rots 0,2] [--ss 3] [--threads 2] [--ppu N]
// Escribe DIR/<nombre>.raw (RGBA + mascara de emision) y DIR/<nombre>.json para tools/sprites.py
inline int runMain(int argc, char** argv, Config cf, BuildFn build) {
  std::string dir = ".", only, rotsS; int ss = 3, threads = 2;
  for (int i = 1; i < argc; i++) { std::string a = argv[i]; auto nx = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); }; if (a == "--out") dir = nx(); else if (a == "--frames") only = nx(); else if (a == "--rots") rotsS = nx(); else if (a == "--ss") ss = std::stoi(nx()); else if (a == "--threads") threads = std::stoi(nx()); else if (a == "--ppu") cf.ppu = std::stof(nx()); }
  if (cf.tile) PERIOD() = std::min(cf.tileW, cf.tileH);  // debe dividir a los dos lados
  auto has = [](const std::string& l, const std::string& k) { return l.empty() || ("," + l + ",").find("," + k + ",") != std::string::npos; };
  std::string sys = "mkdir -p '" + dir + "'"; if (std::system(sys.c_str())) return 1;
  FILE* fb = std::fopen((dir + "/" + cf.name + ".raw").c_str(), "wb"); FILE* fj = std::fopen((dir + "/" + cf.name + ".json").c_str(), "w"); if (!fb || !fj) return 1;
  std::fprintf(fj, "{\"name\":\"%s\",\"ppu\":%g,\"shots\":[", cf.name.c_str(), cf.ppu); bool first = true; size_t off = 0;
  for (size_t i = 0; i < cf.frames.size(); i++) { auto& f = cf.frames[i]; if (!has(only, f.name)) continue; Model m; m.mat(mPlain(V3(0.5f, 0.5f, 0.5f))); build(m, f.name, cf.frames.size() > 1 ? i / float(cf.frames.size() - 1) : 0); m.finish(); if (cf.tile) m.tileCopies(cf.tileW, cf.tileH);
    for (int r = 0; r < f.rots; r++) { if (!has(rotsS, std::to_string(r))) continue; Shot s; render(cf, m, r, f.rots, ss, threads, s); std::fwrite(s.px.data(), 1, s.px.size(), fb);
      std::fprintf(fj, "%s\n{\"frame\":\"%s\",\"rot\":%d,\"rots\":%d,\"w\":%d,\"h\":%d,\"ax\":%.2f,\"ay\":%.2f,\"off\":%zu,\"weak\":[", first ? "" : ",", f.name.c_str(), r, f.rots, s.w, s.h, s.ax, s.ay, off); first = false; off += s.px.size();
      for (size_t k = 0; k < s.wid.size(); k++) std::fprintf(fj, "%s{\"id\":\"%s\",\"x\":%.1f,\"y\":%.1f,\"r\":%.1f,\"vis\":%d}", k ? "," : "", s.wid[k].c_str(), s.wxy[k * 4], s.wxy[k * 4 + 1], s.wxy[k * 4 + 2], (int)s.wxy[k * 4 + 3]);
      std::fprintf(fj, "]}"); } }
  std::fprintf(fj, "]}\n"); std::fclose(fb); std::fclose(fj); return 0;
}
}  // namespace sc
