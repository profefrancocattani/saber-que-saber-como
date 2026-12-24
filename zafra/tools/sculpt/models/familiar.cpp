// El Familiar: perro negro de la leyenda azucarera, encadenado bajo el ingenio. Jefe final.
// q: dither=0.028 contrast=1.12 sat=1.14 sharpen=0.42
// Cuerpo de brea y melaza en capas sobre pelambre dura, pecho de caldera con rejilla, dientes de machete.
// La escultura vive en un espacio de reposo; cada pose la dobla con dos huesos (pecho y cadera).
// En la muerte, la bestia entera se arma en un modelo aparte y se la derrite con una deformacion.
#include "../rig.hpp"
#include <memory>
using namespace sc;

// ---------- distancias propias ----------
static inline float elld(V3 p, V3 r) { V3 e(p.x / r.x, p.y / r.y, p.z / r.z), g(e.x / r.x, e.y / r.y, e.z / r.z); float a = len(e), b = len(g); return b > 1e-6f ? a * (a - 1) / b : -std::min(r.x, std::min(r.y, r.z)); }
static inline float capd(V3 p, V3 a, V3 b, float r1, float r2) { V3 pa = p - a, ba = b - a; float h = sat(dot(pa, ba) / dot(ba, ba)); return len(pa - ba * h) - mixf(r1, r2, h); }
static inline float cajad(V3 p, V3 h, float r) { V3 l = vabs(p) - (h - V3(r)); V3 m = vmax(l, V3(0.f)); return len(m) + std::min(std::max(l.x, std::max(l.y, l.z)), 0.f) - r; }
static inline float caja2(float x, float y, float hx, float hy, float r) { float a = std::fabs(x) - hx + r, b = std::fabs(y) - hy + r, c = std::max(a, 0.f), d = std::max(b, 0.f); return std::sqrt(c * c + d * d) + std::min(std::max(a, b), 0.f) - r; }
// eslabon ovalado: largo en z, ancho en x, plano xz
static inline float eslabd(V3 p, float le, float r1, float r2) { float z = std::max(std::fabs(p.z) - le, 0.f), a = std::sqrt(p.x * p.x + z * z) - r1; return std::sqrt(a * a + p.y * p.y) - r2; }

// ---------- piel en capas ----------
static float DERR = 0;       // 0 = entero, 1 = todo hecho brea (muerte)
constexpr float HM = 3.5f;   // alto maximo del relieve sobre el casco
// mechones encimados como tejas. u: a favor del pelo; v: a lo ancho. 0 raiz .. 1 punta
static float mechon(float u, float v, int per, int sd, float& tono) {
  int i0 = (int)std::floor(u); float best = 0; tono = 0.5f;
  for (int i = i0 - 1; i <= i0; i++) { float vv = v + ((i & 1) ? 0.5f : 0.f); int j0 = (int)std::floor(vv);
    for (int j = j0 - 1; j <= j0 + 1; j++) { int jw = wrapi(j, per); float h1 = hash3(i, jw, sd), h2 = hash3(i, jw, sd + 31), s = (u - i - 0.25f * h1) / (1.5f + 0.4f * h2); if (s <= 0 || s >= 1) continue;
      float w = std::fabs(vv - j - 0.5f - (h2 - 0.5f) * 0.7f * s), hw = 0.66f * (1 - s) * (1 + 1.1f * s), q = 1 - w / hw; if (q <= 0) continue;
      float h = (0.22f + 0.78f * s) * std::min(1.f, q * 2.4f); if (h > best) { best = h; tono = h1; } } }
  return best;
}
// chorreras: distancia al borde de una capa que baja y gotea (>0 adentro). u: hacia abajo; v: a lo ancho
static float chorro(float u, float v, float paso, float lmax, int per, int sd) {
  float n = std::sin(v * 0.21f + sd) * 1.6f + std::sin(v * 0.47f + sd * 1.7f) * 0.9f; float d = u - n; int j0 = (int)std::floor(v / paso);
  for (int j = j0 - 1; j <= j0 + 1; j++) { int jw = wrapi(j, per); float h1 = hash3(jw, sd, 1), h2 = hash3(jw, sd, 2), h3 = hash3(jw, sd, 3); if (h3 < 0.2f) continue;
    float vc = (j + 0.5f + (h1 - 0.5f) * 0.55f) * paso, L = lmax * (0.18f + 0.82f * h3 * h2), w = paso * (0.15f + 0.13f * h1) * (0.85f + 0.5f * sstep(L - 9, L, u)); float du = std::max(0.f, std::max(-(u + 5), u - L)), dv = v - vc;
    d = smin(d, std::sqrt(du * du + dv * dv) - w, 3.2f); }
  return -d;
}
static inline float perfil(float t, float r) { if (t <= 0) return 0; t = std::min(1.f, t / r); return std::sqrt(1 - (1 - t) * (1 - t)); }
struct Capa { float h = 0, pelo = 0, tono = 0, tm = -9, tt = -9, cord = 0, costilla = 0, hueco = 0; };
// cordones de colada: pliegues que bajan con la melaza
static inline float cordon(float u, float v) { float w = std::sin(v * 1.05f + 1.7f * std::sin(u * 0.17f + v * 0.05f)); return (1 - std::fabs(w)) * (0.55f + 0.45f * std::sin(u * 0.31f + v * 0.4f)); }
static inline void juntar(Capa& k, float altoPelo) { k.h = altoPelo * k.pelo; k.h = std::max(k.h, -0.4f + 2.1f * perfil(k.tm, 2.0f) - 0.35f * k.cord * sat(k.tm - 1)); k.h = std::max(k.h, -0.4f + 3.6f * perfil(k.tt, 2.6f) - 0.6f * k.cord * sat((k.tt - 1.5f) * 0.6f)); }
// color de la piel segun la capa que quedo arriba
static Surf piel(const Capa& k, V3 n, float claro = 1) {
  static const V3 raiz = hex(0x08080e), medio = hex(0x1e1f2a), punta = hex(0x4c4e5e), rojiza = hex(0x4a3028);
  Surf s; float b = k.pelo * k.pelo; V3 c = b < 0.4f ? mix(raiz, medio, b / 0.4f) : mix(medio, mix(punta, rojiza, k.tono > 0.82f ? 0.85f : 0.f), (b - 0.4f) / 0.6f); s.col = c * ((0.65f + 0.6f * k.tono) * claro); s.spec = 0.13f; s.gloss = 18;
  if (k.tm > 0.1f) { static const V3 filo = hex(0xc07a1e), cuerpo = hex(0x54200c), hondo = hex(0x2c0f08), veta = hex(0x7a3a10); float e = sat(k.tm / 3.4f); V3 m = e < 0.45f ? mix(filo, cuerpo, e / 0.45f) : mix(cuerpo, hondo, (e - 0.45f) / 0.55f); m = mix(m, veta, 0.35f * k.cord * e); float w = sat((k.tm - 0.1f) * 3); s.col = mix(s.col, m, w); s.spec = mixf(s.spec, 0.26f, w); s.gloss = mixf(s.gloss, 60, w); }
  if (k.tt > 0.1f) { static const V3 filo = hex(0x4a2410), cuerpo = hex(0x100d16), cielo = hex(0x3a4056); float e = sat(k.tt / 2.4f); V3 m = mix(filo, cuerpo, e); m = m * (1 - 0.45f * k.cord) + cielo * (0.50f * sstep(0.35f, 0.95f, n.z)); float w = sat((k.tt - 0.1f) * 3); s.col = mix(s.col, m, w); s.spec = mixf(s.spec, 0.19f, w); s.gloss = mixf(s.gloss, 95, w); }
  return s;
}
// brasa: 0 rojo apagado .. 1 blanco
static V3 fuegoCol(float t) { static const V3 c[6] = {hex(0x7a1208), hex(0xc42c08), hex(0xf4640c), hex(0xffa31e), hex(0xffdc5a), hex(0xfffbdc)}; t = sat(t) * 5; int i = std::min(4, (int)t); return mix(c[i], c[i + 1], t - i); }
static Surf carbon(float n) { Surf s; s.col = mix(hex(0x0e0a0c), hex(0x4a4044), n * n); s.spec = 0.08f; return s; }

// ---------- cuerpo ----------
static const V3 CR(28, 0, 74), PR(-44, 0, 70);   // huesos en reposo: pecho y cadera
struct Cuerpo {
  Bone C, P; float oL = 0, oR = 0, il = 1, fuego = 1, fase = 0;
  void fin() { V3 a = C.o - P.o; il = 1 / dot(a, a); }
  V3 rest(V3 q) const { float w = sstep(0.12f, 0.88f, dot(q - P.o, C.o - P.o) * il); V3 a = C.r.inv(q - C.o) + CR, b = P.r.inv(q - P.o) + PR; return mix(b, a, w); }
  V3 pose(V3 r) const { float w = sstep(0.12f, 0.88f, (r.x - PR.x) / (CR.x - PR.x)); return mix(P.r * (r - PR) + P.o, C.r * (r - CR) + C.o, w); }
  V3 dirp(V3 r, V3 d) const { return norm(pose(r + d) - pose(r)); }
  float casco(V3 p) const {
    V3 q(p.x, std::fabs(p.y), p.z); float om = p.y > 0 ? oL : oR;
    float d = elld(p - V3(17, 0, 66), V3(37, 26, 30));                              // costillar
    d = smin(d, elld(p - V3(37, 0, 59.5f), V3(22, 26, 25.5f)), 7);                  // quilla del pecho
    d = smin(d, elld(p - V3(8, 0, 85), V3(34, 19, 19)), 9);                         // joroba
    d = smin(d, elld(q - V3(15, 12, 94 + om), V3(15, 7, 12.5f)), 6);                // paletas
    d = smin(d, capd(p, V3(-8, 0, 71), V3(-40, 0, 73), 21.5f, 16.5f), 10);          // lomo
    d = smin(d, elld(p - V3(-47, 0, 73), V3(21, 19, 19)), 8);                       // ancas
    return d;
  }
  V3 normalR(V3 p) const { float e = 0.4f; return norm(V3(casco(p + V3(e, 0, 0)) - casco(p - V3(e, 0, 0)), casco(p + V3(0, e, 0)) - casco(p - V3(0, e, 0)), casco(p + V3(0, 0, e)) - casco(p - V3(0, 0, e)))); }
  // punto del casco (reposo) a la altura x del lomo y angulo ang desde arriba (+ izquierda)
  V3 sup(float x, float ang, float off) const { V3 d(0, std::sin(rad(ang)), std::cos(rad(ang))), o(x, 0, 64); float t = 60; for (int i = 0; i < 60; i++) { float h = casco(o + d * t); if (h < 0.05f) break; t -= h * 0.7f; } V3 p = o + d * t; return p + normalR(p) * off; }
  float frente(float y, float z) const { float x = 80; for (int i = 0; i < 50; i++) { float h = casco(V3(x, y, z)); if (h < 0.05f) break; x -= h * 0.8f; if (x < 20) break; } return x; }
  float boca(V3 p) const { return caja2(p.y, p.z - 50, 18, 13, 8); }                             // contorno de la puerta de caldera
  float cav(V3 p, float c) const { return std::max(boca(p), std::max(30 - p.x, -c - 6.5f)); }   // hueco del pecho
  Capa capa(V3 p) const {
    float a = std::atan2(std::fabs(p.y), p.z - 64), s = a * 29; int sd = p.y < 0 ? 400 : 100; Capa k;
    k.pelo = mechon((s * 0.62f - p.x * 0.78f) / 8.5f, (p.x * 0.62f + s * 0.78f) / 5.4f, 0, sd, k.tono);
    float ax = std::fabs(p.x + 10); k.tm = chorro(s - 33 + 0.10f * ax - DERR * 60, p.x, 8.5f, 40, 0, sd + 1); k.tt = chorro(s - 17 + 0.08f * ax - DERR * 26, p.x + 3, 9.5f, 34, 0, sd + 2);
    if (p.x > 40) { float c = sstep(9, 2, std::fabs(boca(p))); k.pelo *= 1 - 0.7f * c; k.tono *= 1 - c; k.tt = std::min(k.tt, boca(p) - 3); k.tm = std::min(k.tm, boca(p) - 2); }   // pelo chamuscado alrededor de la puerta
    k.cord = 0.6f * cordon(s, p.x) * (1 - DERR); juntar(k, 1.9f);
    // costillas del flanco: barrotes con el fuego atras
    float ex = (p.x + 7) / 19, ez = (p.z - 57) / 14.5f, M = 1 - ex * ex - ez * ez;
    if (M > 0 && std::fabs(p.y) > 9) { float g = (p.x + (p.z - 57) * 0.35f) / 7.0f, r = (g - std::floor(g) - 0.5f) / 0.34f, b = std::max(0.f, 1 - r * r); k.costilla = sstep(0, 0.22f, M) * (1 - DERR); float h = -2.6f + 5.2f * std::sqrt(b); k.hueco = b <= 0.02f ? k.costilla : 0; k.h = mixf(k.h, h, k.costilla); }
    return k;
  }
  float d(V3 q) const { V3 p = rest(q); float b = casco(p); if (b > HM + 2) return (b - HM) * 0.82f; float r = b < -7 ? b : b - capa(p).h; r = smaxf(r, -cav(p, b), 1.2f); return r * (std::fabs(p.x + 7) < 20 && std::fabs(p.z - 57) < 16 && std::fabs(p.y) > 9 ? 0.5f : 0.82f); }
};

// ---------- pelaje de los miembros: z local a lo largo del hueso ----------
struct Pelaje { float R; int sd; float um, ut, lm, lt, pelo; float dir = 1, u0 = 0; bool plano = false; };
static Capa capaM(const Pelaje& p, V3 l) {
  Capa k; if (p.plano) { k.pelo = mechon((l.x + 20) / 7.f, l.y / 4.2f + 40, 0, p.sd, k.tono); if (DERR > 0.3f) k.tm = 6 * DERR, k.tt = l.z > 0 ? l.z * 1.5f * DERR : -1; juntar(k, p.pelo); return k; }
  float a = std::atan2(l.y, l.x) / (2 * PI) + 0.5f, u = p.dir * l.z + p.u0, ro = std::sqrt(l.x * l.x + l.y * l.y); int nf = std::max(5, (int)std::lround(2 * PI * p.R / 5.0f)), nd = std::max(4, (int)std::lround(2 * PI * p.R / 8.0f));
  k.pelo = mechon(u / 8.f, a * nf, nf, p.sd, k.tono); k.tm = chorro(u - p.um - DERR * 45, a * nd * 8, 8, p.lm, nd, p.sd + 1); k.tt = std::max(chorro(u - p.ut - DERR * 14, a * nd * 8, 8, p.lt, nd, p.sd + 2), 0.62f * p.R - ro);
  k.cord = 0.3f * (1 - DERR) * cordon(u, a * 2 * PI * p.R) * sstep(0.80f, 1.05f, ro / p.R); juntar(k, p.pelo); return k;
}
static Prim& peluda(Model& m, Prim& pr, Pelaje pj) { pr.disp(HM, [pj](V3 l) { return capaM(pj, l).h / HM - 1; }); int id = m.mat([pj](const Ctx& c) { return piel(capaM(pj, c.l), c.n); }); return pr.mat_(id); }

// ---------- machetes, orejas ----------
struct Hoja { V3 o; M3 R; float L, w; };   // R: x = ancho, y = plano, z = largo
static Hoja hoja(const Bone& B, V3 o, V3 dir, V3 plano, float L, float w) { Hoja h; V3 d = norm(dir), y = norm(plano - d * dot(plano, d)); M3 R; R.c = d; R.b = y; R.a = cross(y, d); h.o = B(o); h.R = B.r * R; h.L = L; h.w = w; return h; }
static inline float hojad(V3 l, float L, float w) {
  float wz = w * (0.68f + 0.32f * sstep(0.1f * L, 0.7f * L, l.z)), lomo = 0.72f * w, nx = 0.30f * L, nz = 1.72f * w, nn = 1 / std::sqrt(nx * nx + nz * nz);
  float dt = ((l.x - lomo) * nx + (l.z - 0.70f * L) * nz) * nn, d2 = std::max(std::max(l.x - lomo, -l.x - wz), std::max(dt, -l.z - 2)); return std::max(d2, std::fabs(l.y) - mixf(0.35f, 1.0f, sat((l.x + wz) / (0.9f * w)))) * 0.9f;
}
static void machetes(Model& m, const std::vector<Hoja>& hs) {
  V3 c; for (auto& h : hs) c += h.o + h.R * V3(0, 0, h.L * 0.5f); c = c / (float)hs.size(); float r = 0; for (auto& h : hs) r = std::max(r, len(h.o + h.R * V3(0, 0, h.L * 0.5f) - c) + h.L * 0.5f + h.w + 2);
  auto v = std::make_shared<std::vector<Hoja>>(hs);
  int A = m.mat([v](const Ctx& x) { float bd = 1e9; const Hoja* b = nullptr; for (auto& h : *v) { float d = hojad(h.R.inv(x.w - h.o), h.L, h.w); if (d < bd) { bd = d; b = &h; } } V3 l = b->R.inv(x.w - b->o); Surf s; float t = l.z / b->L, f = sat((l.x + b->w) / (b->w * 0.75f)), n = fbm(l + b->o, 0.35f, 3) * 0.5f + 0.5f;
    s.col = mix(hex(0xe6e8e0), hex(0x969ea8), f); s.col = mix(s.col, hex(0x6a2a10), sat((0.42f - t) * 3 + (n - 0.5f) * 1.2f)); s.metal = 0.75f; s.spec = 0.9f; s.gloss = 36; return s; });
  m.group(); m.use(A); m.custom(c, r, [v](V3 q) { float d = 1e9; for (auto& h : *v) { V3 l = h.R.inv(q - h.o); float e = len(l - V3(0, 0, h.L * 0.5f)) - h.L * 0.5f - h.w - 1; if (e > d) continue; d = std::min(d, hojad(l, h.L, h.w)); } return d; });
}
// oreja: hoja gruesa y mordida. x = ancho, y = grueso, z = largo
static inline float orejad(V3 l, float L, float W, float corte, float sd) {
  float t = sat(l.z / L), hw = W * (1 - t) * (1 + 1.1f * t) + 1.1f * noise(V3(l.z * 0.33f, l.x > 0 ? 3 : 9, sd)), y = l.y - 0.05f * l.x * l.x;
  float d = std::max(std::fabs(l.x) - hw, std::max(l.z - corte - 3.0f * noise(V3(l.x * 0.5f, sd, 0)), -l.z - 3)); return std::max(d * 0.75f, std::fabs(y) - mixf(3.0f, 1.2f, t)) * 0.8f;
}

// ---------- cabeza ----------
static inline float suav(float y) { return std::sqrt(y * y + 5) - 0.6f; }   // valor absoluto sin costura en el medio
static float craneod(V3 p) {
  V3 q(p.x, std::fabs(p.y), p.z); float d = elld(p - V3(3, 0, 4), V3(15.5f, 13.5f, 11.5f));     // craneo
  d = smin(d, elld(q - V3(4, 11.5f, -3.5f), V3(10.5f, 6.5f, 10)), 4);                             // maseteros
  float t = sat((p.x - 10) / 33), hw = mixf(11.2f, 8.4f, t), up = mixf(7.6f, 3.0f, t), dn = mixf(-8.0f, -6.6f, t); d = smin(d, cajad(p - V3(27, 0, (up + dn) * 0.5f), V3(16, hw, (up - dn) * 0.5f), 4.0f), 4);  // hocico
  d = smin(d, capd(p, V3(13, 0, 8.2f), V3(39, 0, 3.4f), 3.9f, 3.0f), 3);                          // cana de la nariz
  d = smin(d, elld(q - V3(35, 6.4f, -3.6f), V3(6.5f, 4.2f, 5.0f)), 2.5f);                         // belfos levantados
  V3 b = q - V3(17, 8.0f, 9.0f); b = V3(b.x * 0.94f - b.y * 0.34f, b.y * 0.94f * 0.88f + b.x * 0.34f * 0.88f + b.z * 0.47f, -b.y * 0.47f + b.z * 0.88f); d = smin(d, elld(b, V3(6.6f, 7.4f, 3.0f)), 1.6f);   // ceja fruncida en V
  return d;
}
static float cuenca(V3 p) { V3 q(p.x, std::fabs(p.y), p.z); return elld(q - V3(21.5f, 8.8f, 3.9f), V3(5.0f, 4.4f, 3.3f)); }
static inline bool paladar(V3 p) { return p.x > 5 && p.z < -4.2f && std::fabs(p.y) < 8.8f; }
static Capa capaCab(V3 p) {
  float s = std::atan2(suav(p.y), p.z + 3) * 13; int sd = p.y < 0 ? 900 : 700; Capa k; if (paladar(p)) { k.h = 0.35f * std::sin(p.x * 1.15f); return k; }   // paladar con estrias
  k.pelo = mechon((40 - p.x) / 5.6f, s / 3.8f, 0, sd, k.tono); float at = sat((28 - p.x) / 24);
  k.tm = chorro(s - 17 + 0.25f * std::max(0.f, p.x - 8) - DERR * 30, p.x, 6.5f, 17, 0, sd + 1); k.tt = chorro(s - 9 + 0.3f * std::max(0.f, p.x - 6) - DERR * 9, p.x + 2, 7.f, 14, 0, sd + 2); k.cord = 0.7f * (1 - DERR) * cordon(p.x * 0.7f, s * 0.9f);
  juntar(k, 0.5f + 1.5f * at); k.h *= 0.55f + 0.25f * at;
  if (p.x > 12 && p.x < 40) { float w = sstep(12, 18, p.x) * sstep(40, 35, p.x), g = std::sin(p.x * 1.0f + suav(p.y) * 0.8f - p.z * 0.35f); k.h += w * 0.75f * g; }   // arrugas del grunido
  return k;
}
static float mandd(V3 p) { V3 q(p.x, std::fabs(p.y), p.z); float d = capd(q, V3(0, 11.6f, -2), V3(33, 8.8f, -4.4f), 5.0f, 4.0f); d = smin(d, elld(p - V3(34.5f, 0, -4.8f), V3(5.6f, 10.6f, 4.2f)), 3); return smin(d, cajad(p - V3(17, 0, -5.8f), V3(18, 8.6f, 2.2f), 2), 2); }
static Capa capaMan(V3 q) { Capa k; if (q.x > 0 && std::fabs(q.y) < 8.5f && q.z > -5.2f) return k; float a = std::atan2(q.z + 4, std::fabs(q.y)) * 8; k.pelo = mechon((30 - q.x) / 5.5f, a / 3.6f, 0, 820, k.tono); k.tt = chorro(26 - q.x - DERR * 40, a * 1.3f + q.y * 0.3f, 6, 15, 0, 830); if (q.x > 24) k.tm = chorro(-3.0f - q.z, q.y * 1.1f + q.x * 0.3f, 5.5f, 9, 0, 833), k.tt = std::min(k.tt, 1.2f - k.tm); k.cord = 0.6f * cordon(q.x, q.y); juntar(k, 1.5f); k.h *= 0.6f; return k; }

// ---------- materiales comunes ----------
struct Mats { int HIE, COL, REJ, NEG, LAT, GAR, MECHA, GOTA, MED, HOJ, LEN; };
static Mats materiales(Model& m) {
  Mats M; M.HIE = m.mat(mMetal(hex(0x656b78), hex(0x7c3412), 0.42f, 0.16f, 34)); M.COL = m.mat(mMetal(hex(0x494d59), hex(0x6e2a0e), 0.50f, 0.14f, 30)); M.NEG = m.mat(mPlain(hex(0x0a0608), 0.05f));
  M.REJ = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.w, 0.3f, 4) * 0.5f + 0.5f; s.col = mix(hex(0x24232c), mix(hex(0x70747f), hex(0x84380f), sat(n * 2.4f - 1.4f)), n); s.metal = 0.6f; s.spec = 0.7f; s.gloss = 22; return s; });
  M.LAT = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.l, 0.22f, 4) * 0.5f + 0.5f, v = sstep(0.62f, 0.76f, n), b = std::max(std::fabs(c.l.y) / 11, std::fabs(c.l.z) / 9.6f); s.col = mix(mix(hex(0x4a320c), hex(0xc8961f), sat(n * 1.8f - 0.1f)), hex(0x2c6a5c), v * 0.8f) * (0.62f + 0.65f * sstep(0.62f, 0.98f, b)); s.metal = 0.85f; s.spec = 0.9f; s.gloss = 30; return s; });
  M.GAR = m.mat([](const Ctx& c) { Surf s; s.col = mix(hex(0x2a2428), hex(0xb8ab9a), sat(c.t * 1.2f)); s.spec = 0.7f; s.gloss = 30; return s; });
  M.MECHA = m.mat([](const Ctx& c) { Surf s; float n = noise(V3(c.l.x * 0.9f, c.l.y * 0.9f, c.l.z * 0.1f)) * 0.5f + 0.5f; s.col = mix(hex(0x0c0b12), mix(hex(0x33323c), hex(0x66626a), n), sat(c.t * 1.3f - 0.15f)); s.col = mix(s.col, hex(0x24120c), DERR); s.spec = 0.35f; s.gloss = 18; return s; });
  M.GOTA = m.mat([](const Ctx& c) { Surf s; s.col = mix(hex(0x2a0f08), hex(0x9a5614), sat(c.t * 0.9f)); s.spec = 1.2f; s.gloss = 34; return s; });
  M.MED = m.mat(mFiber(hex(0x7a5a2a), hex(0xf4dca0), 1.2f, 0.1f, 0.2f)); M.HOJ = m.mat([](const Ctx& c) { Surf s; s.col = mix(hex(0x3a2a1a), hex(0xa88a4c), sat(c.t * 1.2f)); s.spec = 0.1f; return s; });
  M.LEN = m.mat([](const Ctx& c) { Surf s; float n = fbm(c.w, 0.35f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x1a0508), hex(0x6a1a14), n); s.spec = 0.5f; s.gloss = 30; return s; });
  return M;
}

// ---------- piezas sueltas: sirven puestas en el cuerpo y tiradas en el charco ----------
static void racimo(Model& m, V3 o, V3 d, float L, float r, int sd) {   // mecha de tres puntas
  V3 a = norm(cross(d, V3(0.3f, 0.2f, 1))), b = cross(d, a); m.cone(o, o + d * L, r, 0.3f).k(1);
  for (int j = 0; j < 2; j++) { float q = (hash1(sd * 3 + j) - 0.5f) * 5, e = j ? -1.f : 1.f; m.cone(o + a * (e * r * 0.6f), o + norm(d + a * (e * 0.34f) + b * (0.12f * q)) * (L * (0.62f + 0.2f * hash1(sd + j))), r * 0.8f, 0.3f).k(1); }
}
static void gotera(Model& m, V3 o, float L) { m.cone(o + V3(0, 0, 2.5f), o - V3(0, 0, L), 1.6f, 0.75f); m.sph(o - V3(0, 0, L), 1.65f).k(0.8f); }
static void eslabon(Model& m, V3 c, V3 dir, V3 lado, float le, float r1, float r2, bool roto = false) { M3 E = frameZ(dir, lado); m.custom(c, le + r1 + r2, [=](V3 q) { V3 l = E.inv(q - c); float d = eslabd(l, le, r1, r2); if (roto) d = std::max(d, -cajad(l - V3(r1 * 0.8f, 0, le * 1.5f), V3(r1 * 0.9f, 3, r1 * 0.8f), 0)); return d; }); }
// cadena por una linea de puntos; el ultimo eslabon queda cortado
static void cadena(Model& m, const std::vector<V3>& v, V3 lado, float le, float r1, float r2) { for (size_t j = 0; j + 1 < v.size(); j++) { V3 d = norm(v[j + 1] - v[j]), w = norm(cross(d, lado)); if (j & 1) w = cross(w, d); eslabon(m, (v[j] + v[j + 1]) * 0.5f, d, w, le, r1, r2, j + 2 == v.size()); } }
static void grillete(Model& m, const Mats& M, V3 c, V3 x, V3 lado, float R) { m.group(); m.use(M.HIE); m.cyl(c - x * 4.4f, c + x * 4.4f, R, R, 0.8f); m.tor(c - x * 4.2f, x, R, 1.5f); m.tor(c + x * 4.2f, x, R, 1.5f); M3 F = frameZ(x, lado); for (int j = 0; j < 6; j++) { float an = rad(j * 60 + 30); m.sph(c + F * V3(std::cos(an) * R, std::sin(an) * R, 0), 1.5f); } }
static void collar(Model& m, const Mats& M, V3 cc, M3 F, float R) {
  m.group(); m.use(M.COL); m.custom(cc, R + 6, [=](V3 q) { V3 l = F.inv(q - cc); float r = std::sqrt(l.x * l.x + l.y * l.y), b = std::max(std::fabs(r - R) - 2.0f, std::fabs(l.z) - 5.6f), t = std::sqrt((r - R - 1.6f) * (r - R - 1.6f) + (std::fabs(l.z) - 5.2f) * (std::fabs(l.z) - 5.2f)) - 1.6f; return smin(b, t, 0.8f); });
  for (int i = 0; i < 9; i++) { float a = rad(40 * i + 20); m.sph(cc + F * V3(std::cos(a) * (R + 2), std::sin(a) * (R + 2), 0), 1.7f); }
  m.box(cc + F * V3(R + 2.5f, 0, 0), V3(2.2f, 4.5f, 3.4f), F, 1);   // orejera del candado
}
// candado: o = centro del cuerpo, K = marco (x = frente, z = arriba), abre = giro del arco
static void candado(Model& m, const Mats& M, V3 o, M3 K, float abre) {
  V3 g = o + K * V3(0, 0, 9.4f); M3 A = K * rotZ(abre); V3 ga = g + K * V3(0, abre != 0 ? 5.6f : 0.f, abre != 0 ? 2.5f : 0.f) - A * V3(0, abre != 0 ? 5.6f : 0.f, 0);
  m.group(); m.use(M.HIE); m.custom(ga, 13, [=](V3 q) { V3 l = A.inv(q - ga); return eslabd(V3(l.y, l.x, l.z + 1), 4.0f, 5.6f, 1.9f); });
  m.group(); m.use(M.LAT); m.box(o, V3(4.8f, 11, 9.6f), K, 2.6f); m.box(o + K * V3(4.6f, 0, 0), V3(1.1f, 8.2f, 7.0f), K, 0.8f); m.group(); for (int i = 0; i < 4; i++) m.sph(o + K * V3(4.6f, (i & 1 ? 1 : -1) * 9.2f, (i & 2 ? 1 : -1) * 7.8f), 1.5f);
  m.group(); m.box(o + K * V3(5.0f, 0, 0), V3(1.0f, 4.6f, 6.0f), K, 0.8f); m.group(); m.use(M.NEG); m.cyl(o + K * V3(5, 0, 1.8f), o + K * V3(6.3f, 0, 1.8f), 2.3f); m.box(o + K * V3(5.6f, 0, -1.8f), V3(0.7f, 1.25f, 3.2f), K);
}
// cania quebrada: tallo con nudos, hollin, corte sesgado y astillas. tipo: 0 verde, 1 morada, 2 seca, 3 quemada
static void cania(Model& m, const Mats& M, V3 o, V3 d, float L, float R, int tipo, int se, float k) {
  static const uint32_t A[4] = {0x4e5a20, 0x40202a, 0x7a5a2c, 0x16141a}, B[4] = {0xa8a448, 0x8c4c3c, 0xd2b26a, 0x4c464c}; V3 a0 = hex(A[tipo]), b0 = hex(B[tipo]); float paso = 8.5f + 2.5f * hash1(se), fa = hash1(se + 7);
  int id = m.mat([=](const Ctx& c) { Surf s; float z = c.l.z / paso + fa, r = z - std::floor(z), v = noise(V3(c.l.x * 0.8f, c.l.y * 0.8f, c.l.z * 0.10f + se)) * 0.5f + 0.5f, h = fbm(V3(c.l.x * 0.12f, c.l.y * 0.12f, c.l.z * 0.09f + se * 3.f), 1, 3) * 0.5f + 0.5f; V3 a = mix(a0, b0, v); a = mix(a, hex(0xd8c890), 0.7f * sstep(0.16f, 0.09f, r) * sstep(0.02f, 0.06f, r)); a = a * (1 - 0.65f * sstep(0.95f, 0.99f, r) - 0.65f * sstep(0.03f, 0.0f, r)); float q = sat(sstep(0.42f, 0.10f, c.t) + 1.3f * sstep(0.56f, 0.68f, h)); s.col = mix(a, hex(0x120e12), q * 0.92f); s.spec = 0.4f; s.gloss = 22; return s; });
  m.group(k); m.use(id); m.cyl(o, o + d * L, R + 0.4f, R, 0.3f).disp(0.5f, [=](V3 l) { float z = l.z / paso + fa, r = z - std::floor(z); return sstep(0.14f, 0.04f, std::min(r, 1 - r)) - 1; });
  // corte a machete: bisel largo con la medula clara a la vista y un par de astillas del lado alto
  M3 F = frameZ(d); float a = se * 2.4f; V3 u = F * V3(std::cos(a), std::sin(a), 0), w = cross(d, u), e = o + d * (L - R * 1.9f), n = norm(d * 0.42f + u * 0.91f); m.use(M.MED); m.box(e + n * 8, V3(12, 12, 8), frameZ(n)).sub().mat_(M.MED);
  m.group(); m.use(M.MED); for (int j = 0; j < 1 + (se & 1); j++) { float h = hash1(se * 5 + j); V3 b = e - u * (R * 0.62f) + w * (R * 0.5f * (j ? 1 : -1)); m.cone(b, b + d * (R * 2.2f + 2 + 7 * h) - u * (0.6f + 1.4f * h) + w * (0.7f * (j ? 1 : -1)), 0.95f, 0.22f); }
}

// ---------- charco, ceniza y piso partido ----------
static void charco(Model& m, V3 c, float rx, float ry, float h, int sd) {
  auto borde = [=](V3 q) { float x = (q.x - c.x) / rx, y = (q.y - c.y) / ry, a = std::atan2(y, x), r = std::sqrt(x * x + y * y), R = 1 + 0.09f * std::sin(3 * a + sd) + 0.08f * std::sin(5 * a + 1.3f * sd) + 0.05f * std::sin(9 * a + 2.1f * sd); return (R - r) * std::min(rx, ry); };   // >0 adentro
  int id = m.mat([=](const Ctx& k) { float e = borde(k.w); Capa p; p.tm = e * 1.6f; p.tt = e - 3.2f + 4 * fbm(V3(k.w.x * 0.07f, k.w.y * 0.045f, sd), 1, 3); p.cord = 0; return piel(p, k.n); });
  m.use(id); m.custom(c, std::max(rx, ry) * 1.28f + h, [=](V3 q) { float e = borde(q), z = q.z - c.z; if (e <= 0) return std::max(std::sqrt(e * e + z * z) * 0.8f, 0.05f); return std::max((z - h * perfil(e, 6.5f) - 0.25f * noise(q, 0.18f) * sat(e * 0.3f)) * 0.7f, -z - 0.6f); });
  for (int i = 0; i < 9; i++) { float a = i * 0.7f + sd, r = 1.12f + 0.16f * hash1(i + sd); m.ell(c + V3(std::cos(a) * rx * r, std::sin(a) * ry * r, 0.2f), V3(2.4f, 2 + 2.5f * hash1(i * 3 + sd), 0.9f)); }   // salpicaduras
}
static void ceniza(Model& m, V3 c, V3 r, float brasas, float fase) {
  int id = m.mat([=](const Ctx& k) { float n = fbm(k.w, 0.45f, 4) * 0.5f + 0.5f, v = noise(k.w + V3(0, fase * 0.7f, 0), 0.42f); Surf s; s.col = mix(hex(0x2c272c), hex(0xb4a8a4), sat(n * 1.9f - 0.45f)); s.spec = 0.02f; if (v < -0.42f) s.col = hex(0x0e0a0c); if (v > 0.78f - 0.5f * brasas) { s.col = fuegoCol((v - 0.78f + 0.5f * brasas) * 2.0f + 0.05f); s.emit = 1.1f; } return s; });
  m.use(id); m.ell(c, r).bumpy(1.3f, 0.22f); for (int i = 0; i < 7; i++) { float a = i * 0.9f + 0.4f; m.sph(c + V3(std::cos(a) * r.x * 0.85f, std::sin(a) * r.y * 0.85f, 0.4f), 1.1f + 0.9f * hash1(i + 4)).k(0.6f); }
}
static void pisoPartido(Model& m, V3 c) {   // losas levantadas por el zarpazo, apoyadas en el piso
  int id = m.mat([](const Ctx& k) { Surf s; float n = fbm(k.l, 0.35f, 4) * 0.5f + 0.5f; s.col = mix(hex(0x2a1416), hex(0x9a5844), n * n * 1.3f); s.spec = 0.05f; return s; }); m.use(id);
  static const float an[6] = {-128, -96, -66, 66, 97, 130}; for (int i = 0; i < 6; i++) { float a = an[i], r = 19 + 4 * hash1(i + 9), t = 40 + 24 * hash1(i + 3); V3 h(5 + 3 * hash1(i + 5), 4 + 2.5f * hash1(i + 7), 1.1f); M3 R = rotZ(a) * rotY(-t) * rotZ(35 * (hash1(i + 20) - 0.5f)); V3 o = c + rotZ(a) * V3(r, 0, 0) + V3(0, 0, h.x * std::sin(rad(t)) - 0.6f); m.group(); m.box(o, h, R, 0.2f).bumpy(0.4f, 0.35f); }
  for (int i = 0; i < 15; i++) { float a = -130 + i * 18.5f + 9 * hash1(i + 40), r = 20 + 15 * hash1(i + 60), z = 3 + 25 * hash1(i + 80); if (std::fabs(a) < 40) r += 5, z = 1.2f + 3 * hash1(i + 33); float e = 1.2f + 1.6f * hash1(i + 90); m.group(); m.box(c + rotZ(a) * V3(r, 0, 0) + V3(0, 0, z), V3(e * 1.25f, e, e * 0.7f), rotZ(i * 50) * rotX(i * 37) * rotY(i * 71), 0.2f); }
}

// ---------- pose ----------
struct Pos {
  V3 pe = CR, ca = PR; float pP = 0, pY = 0, pR = 0, cP = 0, cY = 0, cR = 0;        // pecho y cadera: cabeceo (+ baja), giro, rolido
  float nE = 47, nY = 0, nL = 29; float hP = 3, hY = 0, hR = 0, boca = 14;          // cuello (elevacion), cabeza en absoluto, mandibula
  V3 pie[4] = {{42, 30, 0}, {42, -30, 0}, {-50, 22, 0}, {-50, -22, 0}}; float pz[4] = {0, 0, 0, 0}, gz[4] = {5, -5, 6, -6}, abre[4] = {1, 1, 1, 1}; V3 codo[2] = {{-1, 0.45f, 0}, {-1, -0.45f, 0}};
  float fuego = 1, llama = 0, ojo = 1, oL = 0, oR = 0, fase = 0; V3 cola{-94, 0, 34}; float vaiven = 0; bool duro = true;
};
static void andar(Pos& p, int i) {   // marcha pesada: siempre tres patas en el piso
  const float S = 14, alto = 12; static const int fd[4] = {0, 2, 3, 1};   // desfase de cada pata
  for (int k = 0; k < 4; k++) { int e = (i + fd[k]) & 3; float dx = e == 0 ? S : (e == 2 ? -S : 0); p.pie[k].x += dx + (e == 3 ? 3 : 0); p.pie[k].z = e == 3 ? alto : 0; p.pz[k] = e == 3 ? 38 : 0; }
  static const float bz[4] = {-2.5f, 1, -2.5f, 1}, yaw[4] = {-6, 0, 6, 0}, lado[4] = {0, 3, 0, -3}; p.pe.z += bz[i]; p.pe.y = lado[i]; p.pY = yaw[i]; p.pR = -lado[i] * 1.6f; p.oL = i == 1 ? 4.f : (i == 3 ? -3.f : 1.f); p.oR = i == 3 ? 4.f : (i == 1 ? -3.f : 1.f);
  static const float cy[4] = {0, 5, 0, -5}, cl[4] = {2.5f, 0, -2.5f, 0}; p.ca.z += -bz[i] * 0.7f; p.ca.y = cl[i]; p.cY = cy[i]; p.cR = -cl[i] * 1.6f; p.nY = -yaw[i] * 0.8f; p.hR = lado[i] * 1.5f; p.hP = 3 + (i & 1 ? -3 : 3); p.boca = i & 1 ? 18 : 13; p.cola.y = lado[i] * 4 + cl[i] * 3; p.vaiven = yaw[i] * 0.3f; p.fase = i;
}
static Pos posar(const std::string& f) {
  Pos p; char c = f[0]; int n = f.size() > 1 ? f[1] - '0' : 0;
  if (c == 'w') andar(p, n);
  if (c == 'a' && n == 0) { p.pe = V3(24, 0, 66); p.pP = 10; p.ca = V3(-47, 0, 71); p.cP = 2; p.nE = 6; p.hP = 14; p.boca = 30; p.llama = 0.80f; p.pie[0] = V3(48, 33, 0); p.pie[1] = V3(44, -33, 0); p.oL = p.oR = 5; p.fase = 5; p.fuego = 1.2f; }
  if (c == 'a' && n == 1) { p.pe = V3(33, 0, 71); p.pP = -4; p.ca = V3(-42, 0, 68); p.nE = 30; p.hP = -7; p.boca = 50; p.llama = 1; p.pie[0] = V3(50, 33, 0); p.pie[1] = V3(46, -33, 0); p.fase = 6; p.fuego = 1.35f; }
  if (c == 'a' && n == 2) { p.pe = V3(23, -7, 81); p.pP = -18; p.pR = 13; p.pY = -12; p.ca = V3(-43, -3, 64); p.cP = -12; p.nE = 22; p.nY = 10; p.hP = 9; p.hR = 13; p.boca = 32; p.pie[0] = V3(57, 53, 121); p.pz[0] = -52; p.gz[0] = 12; p.abre[0] = 1.35f; p.codo[0] = V3(-0.6f, 1.0f, -0.6f); p.pie[1] = V3(36, -29, 0); p.fase = 7; }
  if (c == 'a' && n == 3) { p.pe = V3(37, 4, 58); p.pP = 17; p.pR = -10; p.pY = -8; p.ca = V3(-43, 0, 76); p.cP = 8; p.nE = 22; p.hP = 13; p.hR = -12; p.hY = 5; p.boca = 26; p.pie[0] = V3(88, 21, 0); p.pie[1] = V3(33, -32, 0); p.gz[0] = 2; p.abre[0] = 1.4f; p.oL = 7; p.fase = 8; }
  if (c == 's' && n == 0) { p.pe = V3(19, 0, 75); p.pP = -27; p.ca = V3(-41, 0, 55); p.cP = -20; p.nE = 46; p.hP = -63; p.boca = 40; p.fuego = 1.6f; p.pie[0].x = p.pie[1].x = 36; p.pie[2] = V3(-38, 25, 0); p.pie[3] = V3(-38, -25, 0); p.cola = V3(-92, 6, 14); p.fase = 9; }
  if (c == 's' && n == 1) { p.pe = V3(19, 0, 46); p.pP = 3; p.ca = V3(-50, 0, 61); p.cP = 6; p.nE = 0; p.hP = -3; p.boca = 11; p.pie[0] = V3(61, 34, 0); p.pie[1] = V3(55, -34, 0); p.pie[2] = V3(-38, 26, 0); p.pie[3] = V3(-43, -26, 0); p.oL = p.oR = 9; p.cola = V3(-104, 0, 74); p.fase = 10; }
  if (c == 's' && n == 2) { p.pe = V3(36, 0, 86); p.pP = -10; p.ca = V3(-48, 0, 76); p.cP = 6; p.nE = 24; p.hP = 3; p.boca = 46; p.pie[0] = V3(106, 33, 78); p.pie[1] = V3(100, -35, 70); p.pz[0] = -28; p.pz[1] = -20; p.abre[0] = p.abre[1] = 1.3f; p.codo[0] = V3(-0.6f, 0.9f, -0.6f); p.codo[1] = V3(-0.6f, -0.9f, -0.6f); p.pie[2] = V3(-108, 20, 42); p.pie[3] = V3(-100, -21, 34); p.pz[2] = 100; p.pz[3] = 95; p.cola = V3(-106, 0, 90); p.fase = 11; }
  if (c == 'p') { p.pe = V3(21, 4, 73); p.pP = -9; p.pR = -11; p.pY = 11; p.ca = V3(-45, -2, 67); p.cR = 7; p.cY = -7; p.nE = 44; p.nY = 18; p.hP = -16; p.hY = 8; p.hR = 26; p.boca = 38; p.pie[1] = V3(50, -36, 17); p.pz[1] = 35; p.fuego = 1.4f; p.fase = 12; p.cola = V3(-90, -22, 50); }
  if (c == 'd') { p.fase = 13 + n;
    if (n == 0) { p.pe = V3(17, -4, 78); p.pP = -20; p.pR = 9; p.pY = -9; p.ca = V3(-46, 0, 62); p.cP = -12; p.nE = 44; p.hP = -34; p.hR = -20; p.boca = 46; p.pie[0] = V3(50, 42, 24); p.pz[0] = 20; p.fuego = 1.6f; p.ojo = 1.15f; }
    if (n == 1) { p.pe = V3(27, 6, 60); p.pP = 6; p.pR = -13; p.pY = 7; p.ca = V3(-45, 0, 67); p.cR = 5; p.nE = 26; p.hP = 20; p.hR = 16; p.boca = 30; p.pie[0] = V3(38, 40, 0); p.pie[1] = V3(56, -36, 0); p.fuego = 0.62f; p.ojo = 0.9f; }
    if (n == 2) { p.pe = V3(33, 3, 43); p.pP = 13; p.pR = -6; p.ca = V3(-42, 0, 58); p.cP = 8; p.nE = 4; p.hP = 24; p.hR = 22; p.hY = 6; p.boca = 26; p.pie[0] = V3(58, 46, 0); p.pie[1] = V3(60, -42, 0); p.gz[0] = 25; p.gz[1] = -20; p.fuego = 0.34f; p.ojo = 0.7f; }
    if (n >= 3) { p.pe = V3(32, 2, 42); p.pP = 5; p.pR = -5; p.ca = V3(-40, 0, 34); p.cP = -4; p.nE = -52; p.hP = 9; p.hR = 15; p.hY = 5; p.boca = 17; p.pie[0] = V3(66, 49, 0); p.pie[1] = V3(64, -46, 0); p.pie[2] = V3(-28, 46, 0); p.pie[3] = V3(-30, -46, 0); p.gz[0] = 32; p.gz[1] = -28; p.gz[2] = 40; p.gz[3] = -40; p.cola = V3(-88, 18, 6); p.fuego = n == 3 ? 0.14f : 0.05f; p.ojo = 0; } }
  return p;
}

// ---------- la bestia ----------
static void bestia(Model& m, const Pos& p) {
  Mats M = materiales(m);
  // ----- esqueleto -----
  auto cu = std::make_shared<Cuerpo>(); cu->C = {rotZ(p.pY) * rotX(p.pR) * rotY(p.pP), p.pe}; cu->P = {rotZ(p.cY) * rotX(p.cR) * rotY(p.cP), p.ca}; cu->oL = p.oL; cu->oR = p.oR; cu->fuego = p.fuego; cu->fase = p.fase; cu->fin();
  auto cb = [&](V3 r) { return cu->C(r - CR); };
  V3 n0 = cb(V3(35, 0, 87)), nd = cu->C.r * (rotZ(p.nY) * V3(std::cos(rad(p.nE)), 0, std::sin(rad(p.nE)))); Bone H{rotZ(p.pY + p.nY + p.hY) * rotY(p.hP) * rotX(p.hR), n0 + nd * p.nL}; Bone J{H.r * rotY(p.boca), H(2.5f, 0, -7)};

  // ----- cuerpo -----
  int CUE = m.mat([cu](const Ctx& c) { V3 q = cu->rest(c.w); if (cu->cav(q, cu->casco(q)) < 0.7f) { Surf s; float n = fbm(q, 0.3f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x140a0a), hex(0x4a1c10), n * (0.35f + 0.65f * std::min(1.f, cu->fuego))); s.spec = 0.1f; return s; }
    Capa k = cu->capa(q); Surf s = piel(k, c.n); if (k.costilla > 0.4f) { float n = fbm(q, 0.3f, 3) * 0.5f + 0.5f; if (k.hueco > 0.4f && (cu->fuego > 0.5f || n < cu->fuego)) { float t = 0.14f + 0.55f * k.costilla * n * cu->fuego; s.col = fuegoCol(t); s.emit = 1.15f; } else { s.col = mix(hex(0x1c1618), hex(0x5c4a44), n) * (k.hueco > 0.4f ? 0.3f : 1.f); s.spec = 0.4f; s.gloss = 18; } } return s; });
  m.group(); m.use(CUE); V3 cen = (p.pe + p.ca) * 0.5f; m.custom(cen, len(p.pe - p.ca) * 0.5f + 46, [cu](V3 q) { return cu->d(q); });

  // ----- cuello y melena -----
  V3 n1 = H(-3, 0, -1); m.group(6); peluda(m, m.cone(n0 - nd * 6, n1, 20.5f, 15.5f), {19, 40, 14, 5, 22, 14, 1.9f});
  if (p.duro) { M3 NF = frameZ(nd, cu->C.r * V3(0, 0, -1)); m.use(M.MECHA);   // a = 0 en la garganta
    for (int k = 0; k < 2; k++) for (int i = 0; i < 13; i++) { if (i % 4 == 0) m.group(1); float a = rad(30 + i * 25 + 8 * hash1(i + k * 20)), h = hash1(i * 3 + k); V3 o = NF * V3(std::cos(a), std::sin(a), 0), b = mix(n0, n1, k ? 0.95f : 0.10f) + o * (k ? 11.5f : 15.5f), d = norm(o * (k ? 0.8f : 0.6f) - nd * 0.75f + V3(0, 0, -0.35f)); racimo(m, b, d, (k ? 14 : 17) + 7 * h, 2.7f, i + 40 * k); } }

  // ----- fuego del pecho y rejilla -----
  if (p.duro) { auto pc = [&](float y, float z, float off) { return cb(V3(cu->frente(y, z) + off, y, z)); };
    int FUE = m.mat([cu](const Ctx& c) { V3 q = cu->rest(c.w); float f = cu->fuego, y = q.y / 20, z = (q.z - 47) / 18, n = fbm(V3(q.y * 0.15f, q.z * 0.075f - cu->fase * 0.9f, cu->fase * 1.7f), 1, 3), t = 0.30f + 0.62f * (1 - y * y - z * z) + 0.85f * n; if (f < 0.9f && noise(q, 0.33f) * 0.5f + 0.5f > 0.15f + 0.9f * f) return carbon(n * 0.5f + 0.5f); Surf s; s.col = fuegoCol(t * (0.42f + 0.58f * std::min(1.35f, f))); s.emit = 1.15f; return s; });
    m.group(); m.use(FUE); m.custom(cb(V3(46, 0, 50)), 25, [cu](V3 q) { V3 r = cu->rest(q); if (r.x < 28) return 28.5f - r.x; return smaxf(cu->casco(r) + 3.4f + 1.2f * noise(r, 0.22f), cu->boca(r) + 0.4f, 1.5f) * 0.75f; }); if (p.fuego > 0.1f) m.light(cb(V3(68, 0, 48)), V3(1, 0.42f, 0.10f), 38, 2.2f * p.fuego);
    m.group(0.4f); m.use(M.REJ); m.custom(cb(V3(50, 0, 50)), 28, [cu](V3 q) { V3 r = cu->rest(q); if (r.x < 28) return 28.5f - r.x; return smaxf(std::fabs(cu->boca(r) - 0.6f) - 1.5f, std::fabs(cu->casco(r) - 1.8f) - 2.4f, 0.6f) * 0.8f; });   // marco
    m.bez(pc(0, 36, 0.2f), pc(0, 50, 2.0f), pc(0, 63.5f, 1.0f), 1.7f, 1.9f).k(0.8f);   // esternon
    for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 4; i++) { float z = 38.0f + i * 5.9f; V3 a = pc(0, z, 0.8f), b = pc(s * 10, z + 0.9f, 0.6f), c = pc(s * 18.5f, z + 4.2f, 0.3f); m.bez(a, b * 2 - (a + c) * 0.5f, c, 1.35f, 1.2f).k(0.8f); }
    m.group(); for (int s = -1; s <= 1; s += 2) { for (int i = 0; i < 2; i++) { float z = i ? 63 : 37, y = s * 16.5f; V3 a = pc(y, z, 1.6f), b = pc(y + s * 6.5f, z + (i ? 8.5f : -5.5f), 1.4f); m.cone(a, b, 1.9f, 1.9f); m.sph(b, 2.7f).k(0.5f); } for (int i = 0; i < 3; i++) m.sph(pc(s * 18.6f, 43 + i * 7.f, 3.6f), 1.35f); }   // flejes y remaches
    m.weakPoint("corazon", cb(V3(52, 0, 50)), 12); }

  // ----- collar y candado -----
  if (p.duro) { V3 cc = n0 + nd * (12.5f + (p.nE > -10 ? 7.5f * sat((26 - p.nE) / 26) : 0)), ab = norm(V3(0, 0, -0.85f) + cu->C.r * V3(0.45f, 0, 0)); ab = norm(ab - nd * dot(ab, nd)); float R = 21.5f; collar(m, M, cc, frameZ(nd, ab), R);
    M3 K = rotZ(p.pY + p.nY * 0.5f) * rotX(p.vaiven * 4) * rotY(std::min(12.f, -p.pP * 0.4f)); V3 o = cc + ab * (R + 2.5f) + V3(0, 0, -0.5f) + K * V3(2.8f, 0, -9.4f); o.z = std::max(o.z, 10.f);
    V3 o0 = o, ad = cu->C.r * V3(1, 0, 0); for (int j = 0; j < 40 && cu->casco(cu->rest(o)) < 6.4f; j++) o += ad;   // siempre por fuera de la reja
#ifndef SIN_CANDADO
    if (len(o - o0) > 3) { V3 a = cc + ab * (R + 1) + nd * 4, b = o + K * V3(0, 0, 21), d = b - a; int ne = std::max(1, (int)std::lround(len(d) / 7.f)); std::vector<V3> v; for (int j = 0; j <= ne; j++) v.push_back(a + d * ((float)j / ne)); m.group(); m.use(M.HIE); for (int j = 0; j < ne; j++) { V3 e = norm(v[j + 1] - v[j]); V3 w = norm(cross(e, V3(0.2f, 1, 0.1f))); if (j & 1) w = cross(w, e); eslabon(m, (v[j] + v[j + 1]) * 0.5f, e, w, 2.0f, 2.6f, 1.3f); } }
    candado(m, M, o, K, 0); m.light(o + K * V3(14, 5, 9), V3(1, 0.92f, 0.75f), 22, 0.75f); m.weakPoint("candado", o, 9);
#endif
  }

  // ----- patas -----
  for (int i = 0; i < 4; i++) { bool del = i < 2; float sd = i & 1 ? -1.f : 1.f, g = del ? 1 : 0.92f, ab = p.abre[i]; int se = 1000 + i * 50; M3 PZ = rotZ(p.gz[i] + (del ? p.pY : p.cY) * 0.6f) * rotY(p.pz[i]); V3 pie = p.pie[i], mu, co, ho;
    if (del) { ho = cb(V3(31, sd * 27.5f, 74)); mu = pie + PZ * V3(-5, 0, 15); co = ik2(ho, mu, 28, 33.5f, cu->C.r * p.codo[i]); co.z = std::max(co.z, 11.f);
      m.group(8); peluda(m, m.ell(mix(cb(V3(20, sd * 22, 83)), ho, 0.45f), V3(16, 12.5f, 21), cu->C.r * rotY(18)), {14, se, 20, 6, 26, 26, 2.0f, -1, 21}); peluda(m, m.cone(ho, co, 16.5f, 12.5f).k(5), {13, se + 10, 6, -8, 22, 20, 2.0f}); peluda(m, m.cone(co, mu, 12.5f, 10.2f).k(4), {10.5f, se + 20, 2, -14, 26, 22, 1.7f});
    } else { ho = cu->pose(V3(-46, sd * 15.5f, 72)); mu = pie + PZ * V3(-11, 0, 23); co = ik2(ho, mu, 30, 31, cu->P.r * V3(1, sd * 0.3f, 0)); co.z = std::max(co.z, 11.f);
      m.group(8); peluda(m, m.cone(ho, co, 18.5f, 13), {16, se, 12, -2, 26, 24, 2.0f}); peluda(m, m.cone(co, mu, 12.5f, 8.6f).k(5), {10.5f, se + 10, 4, -12, 24, 22, 1.8f}); }
    m.group(4); peluda(m, m.cone(mu, pie + PZ * V3(-2, 0, 10), del ? 10.2f : 8.6f, del ? 9.5f : 8.6f), {9, se + 30, -20, -30, 6, 6, 1.4f});
    // zarpa: almohadilla, cuatro dedos y ganchos
    peluda(m, m.ell(pie + PZ * V3(0.5f, 0, 6.8f * g), V3(12.5f * g, 11.8f * g * (0.6f + 0.4f * ab), 7.6f * g), PZ).k(4), {11, se + 40, 0, 0, 5, 8, 1.6f, 1, 0, true});
    for (int j = 0; j < 4; j++) { float a = j - 1.5f; V3 c = pie + PZ * V3((11.5f - std::fabs(a) * 2.2f) * g, a * 5.7f * g * ab, 4.9f * g); peluda(m, m.ell(c, V3(7.2f * g, 3.7f * g, 5.2f * g), PZ * rotZ(a * 9 * ab)).k(1.2f), {5, se + 41 + j, 0, 0, 2, 2, 1.0f, 1, 0, true}); }
    if (!p.duro) continue;
    m.group(0.8f); m.use(M.GAR); for (int j = 0; j < 4; j++) { float a = j - 1.5f; M3 D = PZ * rotZ(a * 10 * ab); V3 b = pie + PZ * V3((16.5f - std::fabs(a) * 2.2f) * g, a * 6.4f * g * ab, 6.2f * g); m.bez(b, b + D * V3(6.5f, 0, 2.4f), b + D * V3(8.2f, 0, -5.4f * g), 2.1f, 0.55f); }
    // codo o corvejon con mechas
    m.group(1); m.use(M.MECHA); V3 atr = del ? cu->C.r * V3(-1, 0, 0) : cu->P.r * V3(-1, 0, 0); V3 hb = del ? co : mu; for (int j = 0; j < 3; j++) { V3 b = hb + V3(0, sd * (j - 1) * 4, 5 - j * 3.f); racimo(m, b, norm(atr + V3(0, sd * (j - 1) * 0.3f, -0.45f - 0.25f * j)), del ? 18 + 4 * hash1(se + j) : 14, 2.6f, se + j); }
    // grillete con la cadena cortada
    V3 a = del ? co : mu, b = del ? mu : pie + PZ * V3(-2, 0, 7), x = norm(b - a), c = del ? mix(a, b, 0.78f) : mix(a, b, 0.45f); float R = del ? 11.8f : 10.0f; grillete(m, M, c, x, V3(0, sd, 0), R);
    std::vector<V3> v{c + frameZ(x, V3(0, sd, 0)) * V3(R + 1.5f, 0, 0) + atr * 2}; V3 caida = norm(V3(atr.x * 0.25f + p.vaiven * 0.04f, sd * 0.35f, -1)); for (int j = 0; j < 4; j++) { V3 q = v.back(), dd = caida; if (q.z - 8.6f < 3.6f) dd = norm(V3(atr.x * 0.8f, sd * 0.7f, (3.6f - q.z) / 8.6f)); v.push_back(q + dd * 8.6f); } m.group(); cadena(m, v, V3(0.3f, sd, 0.2f), 2.6f, 3.0f, 1.35f);
  }

  // ----- cabeza -----
  { auto hb = std::make_shared<Bone>(H); auto jb = std::make_shared<Bone>(J); float llama = p.llama, fase = p.fase, abr = p.boca;
    // ardor de la garganta: blanco en el fondo, rojo hacia los labios, con lenguas que salen
    auto ardor = [=](V3 w, Surf& s, float base) { if (llama <= 0) return; V3 q = hb->r.inv(w - hb->o), d = q - V3(8, 0, -9 - abr * 0.10f); float alto = d.z + 0.35f * d.x, n = fbm(V3(d.y * 0.24f + 0.8f * noise(V3(d.y * 0.1f, alto * 0.12f, fase)), alto * 0.085f - fase * 1.7f, d.x * 0.05f + fase), 1, 3);
      float lejos = sat(std::max(q.x - 12, 0.f) / 30), an = mixf(9.4f, 5.2f, lejos) * (1 + 0.35f * n), bo = std::fabs(d.y) / an; if (bo > 1) return;
      float t = base + 1.0f - 0.55f * bo * bo * bo - 0.75f * lejos - 0.010f * std::fabs(alto) + 0.75f * n; s.col = fuegoCol(t * (0.45f + 0.55f * llama)); s.emit = 1.15f; };
    int CAB = m.mat([=](const Ctx& c) { V3 q = hb->r.inv(c.w - hb->o), n = hb->r.inv(c.n); Surf s; if (cuenca(q) < 0.45f) { s.col = hex(0x0c0608); s.spec = 0.1f; return s; } if (paladar(q) && n.z < 0.1f) { float k = fbm(q, 0.4f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x1c0608), hex(0x561014), k); s.spec = 0.5f; s.gloss = 24; ardor(c.w, s, -0.10f - 0.12f * std::sin(q.x * 1.15f)); return s; }
      Capa k = capaCab(q); s = piel(k, c.n, 1.05f); if (q.x > 26) { float w = sstep(26, 36, q.x) * 0.55f; s.col = mix(s.col, hex(0x30242a), w); } return s; });
    m.group(3); m.use(CAB); m.custom(H(15, 0, 0), 36, [hb](V3 q) { V3 l = hb->r.inv(q - hb->o); float b = craneod(l); if (b > 5.5f) return b - HM; float d = b - capaCab(l).h; return smaxf(d, -cuenca(l), 1.0f) * 0.85f; });
    int MAN = m.mat([=](const Ctx& c) { V3 q = jb->r.inv(c.w - jb->o), n = jb->r.inv(c.n); Surf s; if (q.x > 0 && std::fabs(q.y) < 11 && n.z > 0.35f && q.z > -5.4f) { float k = fbm(q, 0.4f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x1c0608), hex(0x561014), k); s.spec = 0.5f; s.gloss = 24; if (std::fabs(q.y) < 8.0f) ardor(c.w, s, -0.12f); return s; } return piel(capaMan(q), c.n); });
    m.group(2); m.use(MAN); m.custom(J(17, 0, -4), 33, [jb](V3 q) { V3 l = jb->r.inv(q - jb->o); float b = mandd(l); if (b > 4.5f) return b - 2.4f; return (b - capaMan(l).h) * 0.85f; });
    // fondo de la garganta y lengua
    int GAR2 = m.mat([=](const Ctx& c) { Surf s; s.col = hex(0x120406); s.spec = 0.1f; ardor(c.w, s, 0.10f); return s; }); m.group(); m.use(GAR2); m.ell(H(7, 0, -9 - abr * 0.09f), V3(7 + 5 * llama, 8.8f, 5 + abr * 0.16f), H.r * rotY(abr * 0.5f));
    m.group(1.5f); m.use(M.LEN); m.bez(J(4, 0, -5), J(20, -0.5f, 1.5f + abr * 0.05f), J(35, 1.2f, -2.2f), 4.6f, 2.7f);
    if (llama > 0) { m.light(H(24, 0, -10 - abr * 0.12f), V3(1, 0.45f, 0.11f), 30, 2.4f * llama); m.light(H(48, 0, -14 - abr * 0.1f), V3(1, 0.42f, 0.10f), 36, 1.7f * llama); }
    // barbijo de mechas en las quijadas
    if (p.duro) { m.use(M.MECHA); for (int s = -1; s <= 1; s += 2) { m.group(1); static const V3 bo[6] = {{-1, 13, 6}, {1, 16, 0}, {2, 16.5f, -6}, {0, 14.5f, -11}, {-5, 13, 11}, {-3, 11, -14}}, di[6] = {{-0.75f, 0.8f, 0.10f}, {-0.6f, 0.95f, -0.25f}, {-0.5f, 0.8f, -0.7f}, {-0.45f, 0.5f, -1.0f}, {-0.9f, 0.6f, 0.45f}, {-0.3f, 0.15f, -1.1f}}; for (int j = 0; j < 6; j++) racimo(m, H(bo[j].x, s * bo[j].y, bo[j].z), H.r * norm(V3(di[j].x, s * di[j].y, di[j].z)), 11 + 5 * hash1(j + 11 * s), 2.7f, j + 200 + 7 * s); } }
    // trufa
    int TRU = m.mat([](const Ctx& c) { Surf s; s.col = hex(0x16121a) + hex(0x38405a) * (0.5f * sstep(0.4f, 0.9f, c.n.z)); s.spec = 0.35f; s.gloss = 45; return s; }); m.group(1); m.use(TRU); m.ell(H(42.0f, 0, 2.0f), V3(3.8f, 5.6f, 3.9f), H.r); m.use(M.NEG); for (int s = -1; s <= 1; s += 2) m.ell(H(45.5f, s * 2.8f, 1.4f), V3(2.0f, 1.5f, 1.2f), H.r).sub(0.3f).mat_(M.NEG);
    // machetes
    if (p.duro) { std::vector<Hoja> a, b; for (int s = -1; s <= 1; s += 2) {
        a.push_back(hoja(H, V3(38, s * 6.0f, -5.5f), V3(0.12f, s * 0.05f, -1), V3(0.8f, s * 0.55f, 0), 14.5f, 3.2f)); for (int i = 0; i < 2; i++) a.push_back(hoja(H, V3(29.5f - i * 7.6f, s * (8.2f + i * 0.8f), -6), V3(0, s * 0.12f, -1), V3(0.15f, s, 0), 9.5f - i * 1.6f, 3.0f));
        b.push_back(hoja(J, V3(36.5f, s * 10.2f, -2.0f), V3(0.14f, s * 0.18f, 1), V3(0.7f, s * 0.65f, 0), 15.0f, 3.2f)); for (int i = 0; i < 2; i++) b.push_back(hoja(J, V3(26.5f - i * 7.6f, s * (10.4f + i * 0.6f), -2), V3(0, s * 0.14f, 1), V3(0.15f, s, 0), 8.8f - i * 1.4f, 2.8f)); b.push_back(hoja(J, V3(40, s * 3.2f, -2.4f), V3(0.12f, s * 0.05f, 1), V3(1, s * 0.12f, 0), 7.5f, 2.6f)); }
      machetes(m, a); machetes(m, b); }
    // ojos de brasa
    if (p.ojo > 0) { int OJO = m.mat([](const Ctx& c) { Surf s; s.col = fuegoCol(0.98f - 0.10f * len(c.l)); s.emit = 1.2f; return s; }); m.group(); m.use(OJO); for (int s = -1; s <= 1; s += 2) { m.ell(H(19.8f, s * 8.6f, 4.0f), V3(2.8f, 3.8f, 2.3f) * p.ojo, H.r * rotX(s * 24)); m.light(H(25, s * 9.5f, 2), V3(1, 0.45f, 0.1f), 11, 1.3f * p.ojo); m.weakPoint("ojo", H(20.5f, s * 8.6f, 4.0f), 6); } }
    // orejas rotas
    int ORE = m.mat([hb](const Ctx& c) { Surf s; V3 q = hb->r.inv(c.w - hb->o), nn = hb->r.inv(c.n); float n = fbm(q, 0.3f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x14121a), hex(0x565460), n * n); if (nn.x > 0.35f) s.col = mix(s.col, hex(0x5a2a1c), 0.55f); s.col = mix(s.col, hex(0x1a100e), DERR); s.spec = 0.3f; s.gloss = 14; return s; });
    { auto pab = [&](Bone E, float L, float W, float corte, float sd) { m.custom(E(0, 0, corte * 0.5f), corte * 0.5f + W + 4, [=](V3 q) { V3 l = E.r.inv(q - E.o); return orejad(V3(l.y, l.x, l.z), L, W, corte, sd); }); };
      m.group(2.5f); m.use(ORE); Bone E{H.r * rotX(-24) * rotY(-26) * rotZ(16), H(-3, 9.5f, 9.5f)}; pab(E, 29, 7.4f, 25, 3); m.sph(E(1, 7.0f, 12), 3.0f).sub(0.5f).mat_(ORE); m.sph(E(1, -5.5f, 19), 1.8f).sub(0.5f).mat_(ORE);
      m.group(2.5f); Bone D{H.r * rotX(26) * rotY(-24) * rotZ(-16), H(-3, -9.5f, 9.5f)}; pab(D, 29, 7.4f, 12.5f, 8); m.group(1); Bone D2{D.r * rotX(98) * rotY(16), D(0.5f, -1.5f, 13)}; pab(D2, 15, 5.0f, 13, 5); }   // la derecha, quebrada
    // baba de melaza
    if (p.duro) { m.use(M.GOTA); m.group(); static const float lb[5] = {15, 7, 11, 9, 12}, yb[5] = {-10.5f, -12, 11, 12.5f, 12}, xb[5] = {32, 22, 34, 24, 15}; for (int i = 0; i < 5; i++) { V3 o = J(xb[i], yb[i], -8.0f); float L = std::min(lb[i] * (0.8f + 0.2f * std::sin(p.fase * 2.1f + i)), o.z - 2); if (L > 1) gotera(m, o, L); } }
  }
  if (!p.duro) return;

  // ----- lomo: canias quebradas, mechas y cadena hundida -----
  { struct K { float x, a, L, ex, ey; int tipo; float qx, qy, qz; };   // q: direccion del tramo quebrado (0 = entera)
    static const K ks[] = {{29, 14, 24, 0.35f, 0.55f, 2, 0, 0, 0}, {23, -20, 33, 0.02f, -0.60f, 0, 0, 0, 0}, {15, 30, 24, -0.05f, 0.95f, 1, -0.5f, 0.9f, -0.5f}, {10, -3, 38, -0.22f, -0.16f, 2, 0, 0, 0}, {5, 40, 17, -0.5f, 1.1f, 3, 0, 0, 0}, {3, -36, 27, -0.30f, -0.95f, 3, 0, 0, 0}, {-5, 12, 30, -0.50f, 0.30f, 0, -1, -0.3f, -0.35f}, {-13, -20, 23, -0.75f, -0.45f, 1, 0, 0, 0}, {-19, 26, 26, -0.65f, 0.62f, 2, 0, 0, 0}, {-29, -8, 25, -0.95f, -0.05f, 0, 0, 0, 0}, {-39, 16, 15, -1.0f, 0.4f, 3, 0, 0, 0}, {27, -44, 18, 0.2f, -1.2f, 2, 0, 0, 0}};
    int i = 0; for (auto& k : ks) { V3 r = cu->sup(k.x, k.a, -4), o = cu->pose(r), d = cu->dirp(r, V3(k.ex, k.ey, 1)); float L = k.L + 4, R = 2.0f + 0.8f * hash1(i + 50); cania(m, M, o, d, L, R, k.tipo, i + 11, 3); if (k.qx != 0) { V3 t = o + d * (L - 1.5f), e = norm(cu->pose(r + V3(k.qx, k.qy, k.qz)) - o); cania(m, M, t, e, 15 + 4 * hash1(i), R * 0.95f, k.tipo, i + 31, 0.8f); }
      if (i % 2 == 0) { m.group(); m.use(M.HOJ); for (int j = 0; j < 2; j++) { V3 b = o + d * (L * (0.45f + 0.3f * j)), u = norm(cross(d, V3(j ? 1 : -1, 0.4f, 0.2f))); m.bez(b, b + u * 6 + d * 5, b + u * (12 + 4 * hash1(i + j)) - V3(0, 0, 5), 1.1f, 0.35f); } } i++; }
    // cresta de mechas duras
    m.use(M.MECHA); for (int k = 0; k < 4; k++) { m.group(1); for (int j = 0; j < 4; j++) { float h = hash1(k * 9 + j), x = 30 - k * 21 - j * 5.0f, a = ((j * 3) % 4 - 1.5f) * 15.f + 6 * h; V3 r = cu->sup(x, a, 0.5f), o = cu->pose(r), d = cu->dirp(r, V3(-1, 0.022f * a, 0.55f + 0.5f * h)); racimo(m, o, d, 12 + 7 * h, 2.6f, k * 9 + j); } }
    // panza: mechas empapadas y goteras, sin atravesar el piso
    m.group(1); for (int j = 0; j < 6; j++) { V3 r = cu->sup(18 - j * 10, 180 + ((j * 5) % 3 - 1) * 16, 0), o = cu->pose(r); float L = std::min(11 + 5 * hash1(j), o.z - 1); if (L > 3) racimo(m, o, norm(V3(-0.45f, 0, -1)), L, 2.8f, j + 70); }
    m.use(M.GOTA); m.group(); for (int j = 0; j < 7; j++) { V3 r = cu->sup(14 - j * 10, (j & 1 ? 1 : -1) * (100 + 30 * hash1(j + 3)), 1), o = cu->pose(r); float L = std::min(8 + 10 * hash1(j + 60), o.z - 2); if (L > 2) gotera(m, o, L); }
    // cadena enorme tragada por la carne, una por flanco
    m.use(M.HIE); for (int s = -1; s <= 1; s += 2) { V3 pr[6]; for (int j = 0; j < 6; j++) pr[j] = cu->sup(s > 0 ? 13 - j * 12.5f : 6 - j * 12.f, s * (s > 0 ? 44 + j * 6.f : 66 - j * 5.f), 2.4f); for (int j = 0; j < 5; j++) { V3 c = (pr[j] + pr[j + 1]) * 0.5f, n = cu->normalR(c), P0 = cu->pose(pr[j]), P1 = cu->pose(pr[j + 1]), dd = norm(P1 - P0), nn = cu->dirp(c, n); m.group(2.6f); eslabon(m, (P0 + P1) * 0.5f, dd, j & 1 ? nn : norm(cross(nn, dd)), 5.0f, 6.2f, 2.7f); } }
  }

  // ----- cola -----
  { V3 a = cu->pose(V3(-62, 0, 80)), c = p.cola, b = mix(a, c, 0.45f) + V3(-10, 0, 9); m.group(4); peluda(m, m.bez(a, b, c, 9.0f, 5.5f), {6.5f, 3000, 22, 8, 26, 20, 1.8f}); m.use(M.MECHA); for (int j = 0; j < 8; j++) { if (j % 4 == 0) m.group(1); float t = 0.30f + j * 0.10f; V3 o = bezp(a, b, c, t), d = norm(bezp(a, b, c, std::min(1.f, t + 0.1f)) - bezp(a, b, c, t - 0.05f)); float an = j * 2.4f; V3 u = norm(cross(d, V3(0, 1, 0))), v = cross(d, u); racimo(m, o, norm(d + (u * std::cos(an) + v * std::sin(an)) * 0.55f), 14 + 4 * hash1(j + 5), 2.6f, j + 90); }
    m.use(M.GOTA); m.group(); for (int j = 0; j < 2; j++) { V3 o = bezp(a, b, c, 0.55f + 0.4f * j); float L = std::min(13.f + 5 * j, o.z - 2); if (L > 2) gotera(m, o, L); } }
}

// ---------- restos ----------
static void restos(Model& m, int n) {   // hierros, canias y hojas que quedan sobre la brea. n = 5, 6, 7
  Mats M = materiales(m); float t = (n - 5) * 0.5f; auto P = [&](V3 a, V3 b) { return mix(a, b, t); }; auto D = [&](V3 a, V3 b) { return norm(mix(a, b, t)); };
  // rejilla caida sobre el monton de ceniza
  { V3 c = P(V3(24, -6, 18), V3(-6, -10, 6.2f)); M3 F = frameZ(D(V3(0.85f, 0.1f, 0.5f), V3(0.32f, 0.08f, 1)), V3(0, 1, 0)); m.group(0.5f); m.use(M.REJ); m.custom(c, 23, [=](V3 q) { V3 l = F.inv(q - c); float d = std::max(std::fabs(caja2(l.x, l.y, 17, 12, 7)) - 1.6f, std::fabs(l.z) - 1.9f); d = std::min(d, capd(l, V3(0, -12, 0), V3(0, 12, 0), 1.7f, 1.7f)); for (int i = -1; i <= 1; i++) d = std::min(d, capd(l, V3(-16, i * 6.f, 0), V3(16, i * 6.f, 0), 1.35f, 1.35f)); return d; }); }
  m.group(1.5f); ceniza(m, P(V3(24, -6, 6), V3(10, -8, 2.0f)), P(V3(13, 18, 10), V3(13, 22, 5.6f)), n == 5 ? 0.9f : (n == 6 ? 0.75f : 0.6f), n);
  // collar volcado y candado abierto
  { V3 ax = D(V3(0.75f, 0.35f, 0.62f), V3(0.05f, 0.05f, 1)); collar(m, M, P(V3(8, 31, 17), V3(-7, 37, 5.0f)), frameZ(ax, V3(1, 0.3f, 0)), 19); }
  candado(m, M, P(V3(40, 24, 11), V3(24, 25, 5.4f)), rotZ(mixf(12, 28, t)) * rotY(-mixf(18, 80, t)) * rotX(mixf(6, 4, t)), mixf(70, 18, t));
  // canias
  struct K { V3 a5, d5, a7, d7; float L, R; int tipo; }; static const K ks[] = {{{-14, -16, 14}, {-0.3f, -0.7f, 0.65f}, {-12, -30, 4.5f}, {-0.15f, -1, 0.10f}, 27, 2.6f, 2}, {{-20, 10, 17}, {-0.2f, 0.25f, 1}, {-16, 4, 5}, {-0.1f, 0.95f, 0.12f}, 30, 2.4f, 0}, {{2, -27, 11}, {0.1f, -0.8f, 0.45f}, {8, -37, 4}, {0.35f, -1, 0.06f}, 20, 2.5f, 1}, {{-12, 26, 12}, {-0.2f, 0.8f, 0.6f}, {-15, 40, 4}, {0.1f, 1, 0.08f}, 22, 2.4f, 3}, {{12, 40, 6}, {0.3f, 0.9f, 0.3f}, {13, 44, 3}, {0.4f, 1, 0.04f}, 17, 2.3f, 2}};
  int i = 0; for (auto& k : ks) { cania(m, M, P(k.a5, k.a7), D(k.d5, k.d7), k.L, k.R, k.tipo, i + 60, 1.5f); i++; }
  // cadenas y grilletes
  auto vibora = [&](V3 o, V3 d, int k, float amp, float fa) { std::vector<V3> v; V3 s = norm(cross(V3(0, 0, 1), d)); for (int j = 0; j <= k; j++) v.push_back(o + d * (j * 8.4f) + s * (amp * std::sin(j * 0.9f + fa))); return v; };
  m.group(1.2f); m.use(M.HIE); cadena(m, vibora(V3(20, -22, 5.2f), norm(V3(0.10f, -1, -0.03f)), 5, 3.5f, 0.4f), V3(0, 0, 1), 2.8f, 3.2f, 1.5f); m.group(1.2f); cadena(m, vibora(V3(-2, 14, 5.8f), norm(V3(0.2f, 1, -0.03f)), 5, 3.0f, 2.0f), V3(0, 0, 1), 2.8f, 3.2f, 1.5f);
  grillete(m, M, P(V3(24, -42, 9), V3(18, -47, 5.2f)), D(V3(0.5f, 0.6f, 0.6f), V3(0.08f, 0.05f, 1)), V3(1, 0, 0), 9.5f); grillete(m, M, P(V3(10, 53, 9), V3(6, 57, 5.0f)), D(V3(0.6f, -0.5f, 0.6f), V3(0.06f, -0.08f, 1)), V3(1, 0, 0), 9.0f);
  // machetes sueltos
  Bone W; std::vector<Hoja> h; static const float hy[7] = {-15, -28, 7, 33, -52, 14, 47}, hx[7] = {24, 12, 26, 24, 8, -3, 20}, ha[7] = {20, -50, 70, -25, 110, 160, 65}; for (int j = 0; j < 7; j++) { V3 d(std::sin(rad(ha[j])), std::cos(rad(ha[j])), 0.10f + 0.25f * (1 - t)); h.push_back(hoja(W, V3(hx[j], hy[j], 5.0f), d, V3(0.35f, 0, 1), 13 - j * 0.6f, 3.1f)); } machetes(m, h);
}

static void build(Model& m, const std::string& f, float) {
  Pos p = posar(f); int n = f[0] == 'd' ? f[1] - '0' : -1; static const float derr[8] = {0, 0.04f, 0.14f, 0.38f, 1, 1, 1, 1}; DERR = n < 0 ? 0 : derr[n];
  if (n < 4) { if (n == 2) { m.group(); charco(m, V3(34, 0, 0), 20, 32, 2.2f, 3); } if (n == 3) { m.group(); charco(m, V3(26, 0, 0), 34, 54, 3.0f, 3); } bestia(m, p); if (f == "a3") pisoPartido(m, V3(91, 21, 0)); if (n >= 0) m.weak.clear(); return; }
  static const float rx[4] = {34, 36, 38, 38}, ry[4] = {60, 66, 70, 72}, hh[4] = {3.6f, 4.0f, 3.6f, 2.6f}, sz[3] = {0.72f, 0.42f, 0.19f}, cx[4] = {20, 16, 8, 4};
  m.group(); charco(m, V3(cx[n - 4], 0, 0), rx[n - 4], ry[n - 4], hh[n - 4], 3);
  if (n < 7) {   // la bestia entera, aplastada y chorreando
    auto sub = std::make_shared<Model>(); sub->mat(mPlain(V3(0.5f, 0.5f, 0.5f))); p.duro = n == 4; if (n > 4) { p.boca = 8; p.pe.z -= 3; } bestia(*sub, p); sub->finish(); float s = sz[n - 4], e = 1 + 0.16f * (n - 3), k = n == 6 ? 0.80f : 1.f;
    auto des = [=](V3 q) { float w = 1 + 0.22f * noise(V3(q.x * 0.045f, q.y * 0.045f, 5)) * (n - 3) * 0.5f; return V3((q.x - 14) / k + 14, q.y / e, q.z / (s * w)); };
    int id = m.mat([=](const Ctx& c) { return sub->surf(des(c.w), c.n); }); m.use(id); float mn = std::min(s, 1.f) * 0.85f; m.custom(V3(5, 0, 20), 118, [=](V3 q) { float d = sub->dist(des(q)); return d * mn; }).k(n == 4 ? 4 : 7);
  }
  if (n > 4) restos(m, n);
}
int main(int c, char** v) { Config cf; cf.name = "familiar"; cf.ppu = 1.25f; cf.normEps = 0.10f; cf.rim = 1.1f; cf.rimCol = V3(0.40f, 0.48f, 0.86f); for (auto s : {"w0", "w1", "w2", "w3", "a0", "a1", "a2", "a3", "s0", "s1", "s2", "p"}) cf.frames.push_back({s, 5}); 
#ifdef SIN_CANDADO
  cf.name = "familiar2";   // el perro suelto: los mismos cuadros, sin el candado
#else
  for (auto s : {"d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"}) cf.frames.push_back({s, 1});
#endif
  return runMain(c, v, cf, build); }
