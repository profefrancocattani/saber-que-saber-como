// La Viuda: aparicion de luto de la leyenda del norte. Vestido negro de 1900 con encaje, peineton de hueso,
// velo largo, manos larguisimas y un resplandor de luz mala donde iria la cara. Flota: el ruedo cuelga deshilachado.
// q: dither=0.025 contrast=1.14 sat=1.12 sharpen=0.4
#include "../rig.hpp"
using namespace sc;
namespace {
// ---------- herramientas propias ----------
float elip2(float x, float y, float rx, float ry) { float ux = x / rx, uy = y / ry, k0 = std::sqrt(ux * ux + uy * uy), k1 = std::sqrt(ux * ux / (rx * rx) + uy * uy / (ry * ry)); return k1 > 1e-5f ? k0 * (k0 - 1) / k1 : -std::min(rx, ry); }
float dientes(float x) { x = x / (2 * PI); x -= std::floor(x); return std::fabs(x * 2 - 1); }  // onda triangular 0..1
enum Borde { LISO, ROTO, ONDAS };
// Pano: tela alrededor de un eje recto con perfil libre (frente, espalda, costado, media abertura), pliegues, ola que baja y ruedo roto o de ondas
struct Pano {
  V3 A, ex, ey, ez; float L = 1, tab[4][65]; int n = 14; float a0 = 0.2f, a1 = 1.2f, ph = 0, ir = 0.5f;
  V3 ola, corre; float kw = 4.5f, fase = 0;       // ola: amplitud; corre: desvio del ruedo (locales)
  float th = 0.32f, roto = 0.18f, xmax = 99, piso = -99; Borde borde = LISO; float onda = 2.6f;
  bool tiras = false; float hel = 0, helN = 3, helW = 0.2f, helF = 0;  // tiras en espiral (para deshacerse)
  void eje(V3 a, V3 c, V3 frente) { A = a; L = len(c - a); ez = norm(c - a); ex = norm(frente - ez * dot(frente, ez)); ey = cross(ex, ez); }
  // puntos de control: {t, frente, espalda, costado, abertura}
  void perfil(const float (*p)[5], int k, float esc = 1) {
    for (int i = 0; i <= 64; i++) { float t = i / 64.f; int j = 0; while (j < k - 2 && t > p[j + 1][0]) j++; float h = p[j + 1][0] - p[j][0], u = sat((t - p[j][0]) / h);
      for (int c = 0; c < 4; c++) { auto m = [&](int q) { int a = std::max(0, q - 1), b = std::min(k - 1, q + 1); return (p[b][c + 1] - p[a][c + 1]) / (p[b][0] - p[a][0]); }; float u2 = u * u, u3 = u2 * u; tab[c][i] = ((2 * u3 - 3 * u2 + 1) * p[j][c + 1] + (u3 - 2 * u2 + u) * m(j) * h + (3 * u2 - 2 * u3) * p[j + 1][c + 1] + (u3 - u2) * m(j + 1) * h) * (c < 3 ? esc : 1); } }
  }
  float val(int c, float t) const { float x = sat(t) * 64; int i = std::min(63, (int)x); return mixf(tab[c][i], tab[c][i + 1], x - i); }
  float ruedo(float an) const {
    if (borde == ROTO) { float d1 = dientes(an * 7 + 0.8f * std::sin(an * 2 + 1)), j = 0.55f * d1 * (1.25f - 0.25f * d1) + 0.3f * dientes(an * 13 + 2) + 0.15f * dientes(an * 29 + 1); return 1 - roto * j; }
    if (borde == ONDAS) { float R = val(2, 1); int k = std::max(4, (int)std::lround(2 * PI * R / onda)); return 1 - 0.7f / L * (1 - std::fabs(std::sin(an * k * 0.5f))); }
    return 1;
  }
  float pliegue(float an, float t) const { float u = an * n * 0.5f + ph + ir * (0.9f * std::sin(an * 2 + 1.3f + ph) + 0.6f * std::sin(an * 3 - 0.7f + t * 1.6f + fase * 0.35f)); float c = std::cos(u); return std::sqrt(c * c + 0.012f) * 2 - 1.05f; }
  V3 centro(float t) const { return V3(corre.x * t * t + ola.x * t * std::sin(t * kw - fase), corre.y * t * t + ola.y * t * std::sin(t * kw * 0.9f - fase + 1.4f), 0); }
  float base(V3 q, float& an, float& t, float& x, float& y) const {
    V3 p = q - A; t = dot(p, ez) / L; float tc = sat(t); V3 o = centro(tc); x = dot(p, ex) - o.x; y = dot(p, ey) - o.y;
    float d = elip2(x, y, val(x > 0 ? 0 : 1, tc), val(2, tc)); an = std::atan2(y, x); return d - pliegue(an, tc) * mixf(a0, a1, tc) * (0.72f + 0.28f * std::sin(an * 2 + ph * 1.7f));
  }
  float dist(V3 q) const {
    float an, t, x, y, d = base(q, an, t, x, y); float s = std::max(std::fabs(d) - th, -t * L); if (t > 0.98f - (borde == ROTO ? roto : 0.12f)) s = std::max(s, (t - ruedo(an)) * L * 0.8f);
    if (x > 0) { float g = val(3, t); if (g > 0) s = std::max(s, g - std::fabs(y)); }
    if (xmax < 90) s = std::max(s, x - xmax);
    if (tiras) s = std::max(s, (helW - std::sin(an * helN + t * L * hel + helF)) * 1.6f);
    return std::max(s * 0.68f, piso - q.z);
  }
  void poner(Model& m) const { Pano c = *this; float R = 0; for (int i = 0; i <= 64; i++) R = std::max(R, std::max(tab[2][i], std::max(tab[0][i], tab[1][i]))); R += a1 + 1.5f + len(ola) + len(corre); m.custom(A + ez * (L * 0.5f), std::sqrt(L * L * 0.25f + R * R), [c](V3 q) { return c.dist(q); }); }
};
// Monton: tela caida en el piso, como un campo de alturas con pliegues
struct Monton {
  V3 c; float rx = 16, ry = 20, h = 8, ph = 0, am = 0.34f, des = 0.2f; int n = 9;
  float alto(float x, float y, float& r, float& an) const {
    x -= c.x; y -= c.y; an = std::atan2(y / ry, x / rx); r = std::sqrt(x * x / (rx * rx) + y * y / (ry * ry)) / (1 + 0.10f * std::sin(an * 3 + ph) + 0.06f * std::sin(an * 7 + ph * 2)); if (r > 1.2f) return -1;
    float k = std::max(0.f, 1 - r * r), u = an * n * 0.5f + ph + 1.1f * std::sin(an * 2 + r * 3 + ph) + r * 1.4f, p = std::sqrt(std::pow(std::cos(u), 2.f) + 0.02f) * 2 - 1.05f, o = std::sin(r * 11 + std::sin(an * 3 + ph) * 2);
    return h * std::pow(k, 0.55f) * (1 + am * p * sat(r * 2.2f) + 0.05f * o) * (1 + des * std::sin(y * 0.17f + 0.6f) + 0.5f * des * std::sin(y * 0.41f + x * 0.2f)) + 0.35f * p * sat(r * 2);
  }
  float cresta(float r, float an) const { float u = an * n * 0.5f + ph + 1.1f * std::sin(an * 2 + r * 3 + ph) + r * 1.4f; return sat(std::fabs(std::cos(u)) * 2 - 1.2f); }
  float dist(V3 q) const { float r, a, H = alto(q.x, q.y, r, a); return std::max(std::max((q.z - H) * 0.5f, (r - 1) * std::min(rx, ry) * 0.5f), -q.z); }
};
// dibujo de encaje: u a lo largo, v desde el borde superior (unidades). Malla oscura con motas y cantos claros
float encaje(float u, float v, float alto) {
  float P = 3.2f, du = (u / P - std::floor(u / P) - 0.5f) * P, dv = v - alto * 0.52f, ds = 1.6f - std::fabs(du), dw = v - alto * 0.78f; float k = 0.10f;
  if (v < 0.55f) k = 0.9f;
  if (du * du + dv * dv < 0.42f) k = 1;
  if (ds * ds + dw * dw < 0.16f) k = 0.6f;
  return k;
}
const V3 NEG0 = hex(0x090a15), NEG1 = hex(0x272a40), NEG2 = hex(0x525a78), ENC0 = hex(0x1a1428), ENC1 = hex(0xb8b8d0), AZ = hex(0x202a60);
// seda negra: p en unidades pegadas a la prenda, cre = cresta del pliegue 0..1
Surf seda(V3 p, float cre) {
  Surf s; float n = fbm(p, 0.2f, 4) * 0.5f + 0.5f; s.col = mix(NEG0, NEG1, sat(n * 1.3f - 0.2f)); s.col = mix(s.col, AZ, 0.35f * n); s.col = mix(s.col, NEG2, cre * 0.55f); s.bump = 0.14f * n; s.spec = 0.75f; s.gloss = 20; s.metal = 0.7f; return s;
}
// tul del velo: reticula fina y flores bordadas. u, v en unidades; bo = distancia al borde (guarda de encaje)
Surf tul(float u, float v, float cre, float bo, bool adentro) {
  Surf s = seda(V3(u, 90, v), cre * 0.6f); s.col = s.col * 0.80f; s.spec = 0.42f; float l1 = std::fabs(std::sin((u + v) * 1.05f)), l2 = std::fabs(std::sin((u - v) * 1.05f)); if (std::min(l1, l2) < 0.16f) s.col = mix(s.col, hex(0x34344a), 0.5f);
  float fi = std::floor(v / 8), gu = u + 400 + (std::fmod(std::fabs(fi), 2.f) > 0.5f ? 4.f : 0.f); gu = gu - std::floor(gu / 8) * 8 - 4; float gv = v - fi * 8 - 4, gr = std::sqrt(gu * gu + gv * gv), ga = std::atan2(gv, gu); if (gr < 1.4f + 0.5f * std::cos(ga * 5) && gr > 0.4f) { s.col = mix(s.col, hex(0x7a7e96), 0.6f); s.metal = 0.2f; s.spec = 0.1f; }
  if (bo < 2.6f) { float w = (v + u * 0.6f) / 2.7f; w = (w - std::floor(w) - 0.5f) * 2.7f; float e = bo < 0.65f ? 1.f : (bo > 2.2f ? 0.45f : (w * w + (bo - 1.45f) * (bo - 1.45f) < 0.36f ? 0.75f : 0.10f)); s.col = mix(ENC0, ENC1, e); s.spec = 0.08f; s.metal = 0; }
  if (adentro && bo > 2.6f) s.col = s.col * 0.4f;
  return s;
}
struct Gesto {
  V3 raiz; float yaw = 0, lean = 8, side = 0, twist = 0, hPitch = 4, hRoll = 0, hYaw = 0, cintura = 43, talle = 13, ruedoZ = 5;
  V3 haL{8, 15.5f, 37}, haR{8, -15.5f, 37}, diL{0.4f, 0.45f, -1}, diR{0.4f, -0.45f, -1}, paL{0.93f, 0.32f, 0}, paR{0.8f, 0.6f, 0}, poL{-0.6f, 1, -0.2f}, poR{-0.6f, -1, -0.2f};
  float abre = 0.24f, curva = 0.30f, cara = 1, palma = 0, fase = 0, falda = 1, velo = 1, olaF = 1, olaV = 1; V3 colaF, colaV;  // colas: desvio del ruedo de la falda y del velo
  bool cuerpo = true, brazos = true, tiras = false, suelto = false; V3 veloZ; float veloR = 17;  // veloZ: el velo se despega
};
}  // namespace

// mano larguisima: dedos finos con nudillos
static void mano(Model& m, int HU, V3 w, V3 dir, V3 pal, float lado, float abre, float curva, float esc = 1.1f) {
  dir = norm(dir); pal = norm(pal - dir * dot(pal, dir)); V3 lat = cross(dir, pal) * lado; M3 R; R.c = dir; R.a = pal; R.b = cross(dir, pal);
  m.group(0.3f); m.use(HU); m.cone(w - dir * 1.5f, w + dir * 1.2f, 0.95f, 1.0f); m.ell(w + dir * 2.0f * esc, V3(0.75f, 1.45f, 2.1f) * esc, R).k(0.8f); static const float LG[4] = {6.6f, 7.8f, 7.4f, 5.8f};
  for (int i = 0; i < 4; i++) { float k = i - 1.5f; V3 b = w + dir * (3.3f * esc) + lat * (-k * 0.86f * esc), d = norm(dir - lat * (k * abre)); float l = LG[i] * esc; V3 c1 = b + d * (l * 0.55f) - pal * (curva * l * 0.06f), e = b + d * (l * (1 - curva * 0.22f)) + pal * (curva * l * 0.62f); m.bez(b, c1, e, 0.58f, 0.34f).k(0.35f); m.sph(bezp(b, c1, e, 0.42f), 0.66f).k(0.3f); }
  V3 b = w + dir * 1.0f * esc + lat * (1.0f * esc), d = norm(dir * 0.55f + lat * (0.6f + abre)); m.bez(b, b + d * 2.6f * esc, b + d * 4.4f * esc + dir * 1.2f + pal * (curva * 1.4f), 0.62f, 0.36f).k(0.4f);
}
// destello de luz mala en la palma: nucleo blanco, puntas que se apagan hacia el verde
static void destello(Model& m, V3 o, V3 eje, float k, int semilla) {
  eje = norm(eje); int LP = m.mat([o, eje, k](const Ctx& c) { Surf s; float r = len(cross(c.w - o, eje)) / k; s.col = r < 0.9f ? hex(0xf6fff4) : r < 1.5f ? mix(hex(0xf6fff4), hex(0x78f0b8), (r - 0.9f) / 0.6f) : r < 2.6f ? mix(hex(0x78f0b8), hex(0x22c49a), (r - 1.5f) / 1.1f) : mix(hex(0x22c49a), hex(0x0a7a70), sat((r - 2.6f) / 2.0f)); s.emit = 1.08f; return s; });
  M3 F = frameZ(eje); m.group(); m.use(LP); m.ell(o, V3(1.9f, 1.9f, 1.1f) * k, F).bumpy(0.3f * k, 0.6f / k);
  for (int i = 0; i < 9; i++) { float a = i * 2 * PI / 9 + 0.35f * hash1(i + semilla), l = (i % 2 ? 2.9f : 4.7f) * (0.85f + 0.35f * hash1(i * 3 + semilla)) * k; V3 v = F * V3(std::cos(a), std::sin(a), 0.22f); m.bez(o + v * (0.8f * k), o + v * (l * 0.6f), o + v * l + V3(0, 0, 0.5f * k), 0.85f * k, 0.18f).k(0.5f); }
  m.light(o + eje * (2 * k), V3(0.10f, 0.95f, 0.78f), 18 * k, 2.1f);
}
// cinta: jiron plano que gira en helice alrededor del eje z
static void cinta(Model& m, int MA, V3 c, float a0, float largo, float z0, float alto, float R0, float R1, float W, float semilla) {
  auto D = [=](V3 q, float& u, float& v) { q = q - c; float an = std::atan2(q.y, q.x) - a0; an -= std::floor(an / (2 * PI)) * 2 * PI; if (an > PI + largo * 0.5f) an -= 2 * PI; float s0 = an / largo, s = sat(s0), r = std::sqrt(q.x * q.x + q.y * q.y), R = mixf(R0, R1, s) + 0.7f * std::sin(s * 9 + semilla), zc = z0 + alto * s + 0.9f * std::sin(s * 7 + semilla * 2), w = W * std::pow(std::max(0.f, std::sin(PI * s)), 0.7f) * (1 - 0.3f * dientes(an * 9 + semilla)) - 0.12f; u = an * R; v = (q.z - zc); float fuera = std::max(s0 - 1, -s0) * largo * r; return std::max(std::max(std::fabs(r - R + v * 0.22f) - 0.34f, std::fabs(v) * 0.85f - w), fuera); };
  int M = m.mat([=](const Ctx& k) { float u, v; D(k.w, u, v); if (MA == 1) { Surf s; float e = std::fabs(v) > W * 0.62f ? 1.f : (std::sin(u * 2.2f) > 0.2f ? 0.8f : 0.1f); s.col = mix(ENC0, ENC1, e); s.spec = 0.08f; return s; } float e = sstep(W * 0.42f, W * 0.72f, std::fabs(v)); Surf s = seda(V3(u, v, semilla * 9), 0.05f + 0.35f * std::fabs(std::sin(u * 0.7f + semilla))); s.col = mix(s.col, ENC1, e * 0.45f); return s; });
  float R = std::max(R0, R1) + 2; m.group(); m.use(M); m.custom(c + V3(0, 0, z0 + alto * 0.5f), std::sqrt(R * R + (alto * 0.5f + W + 1.5f) * (alto * 0.5f + W + 1.5f)), [=](V3 q) { float u, v; return D(q, u, v) * 0.6f; });
}
// peineton: abanico de hueso calado, parado sobre la cabeza
static void peineton(Model& m, int PEI, Bone t) {
  m.group(); m.use(PEI); m.custom(t(0, 0, 6.0f), 11.5f, [t](V3 q) {
    V3 l = t.r.inv(q - t.o); float r = std::sqrt(l.y * l.y + l.z * l.z), a = std::atan2(l.y, l.z), R = 10.6f + 0.55f * std::fabs(std::cos(a * 6.5f)); float d = std::max(std::max(r - R, 4.6f - r), (std::fabs(a) - 0.98f) * r);
    float pa = 0.2417f, ca = std::floor(a / pa + 0.5f) * pa, y = (a - ca) * r, z = r - 7.9f; float ho = std::sqrt(y * y + z * z * 0.23f) - (0.40f + 0.055f * r); d = std::max(d, -std::max(ho, std::fabs(a) - 0.88f));  // gajos calados entre varillas
    float cv = l.x + 0.012f * l.y * l.y; return std::max(d, std::fabs(cv) - 0.45f) * 0.8f; });
  for (int i = -3; i <= 3; i++) { float a = i * 0.2417f; m.sph(t(-0.012f * std::pow(std::sin(a) * 11.4f, 2.f), std::sin(a) * 11.3f, std::cos(a) * 11.3f), 0.62f); }
}

static void build(Model& m, const std::string& f, float) {
  int HU = m.mat(mBone(hex(0xf4e8cc), hex(0x9a8a78))), PEI = m.mat(mBone(hex(0xdcc8a4), hex(0x66564c)));
  Gesto g; char c0 = f[0]; int n = f.size() > 1 ? f[1] - '0' : 0;
  // ---------- poses ----------
  if (c0 == 'w') { g.fase = n * PI / 2; float s = std::sin(g.fase), c = std::cos(g.fase); g.raiz = V3(0, 0, s * 1.1f); g.side = c * 2.5f; g.hRoll = -c * 3; g.haL += V3(s * 1.2f, c * 0.8f, c * 1.4f); g.haR += V3(-s * 1.2f, c * 0.8f, -c * 1.4f); g.colaF = V3(-3 - s * 1.2f, c * 2.0f, 0); g.colaV = V3(-3 + c * 1.5f, s * 2.4f, 0); g.curva = 0.28f + 0.1f * s; }
  if (c0 == 'a' && n == 0) { g.raiz = V3(-1, 0, 2); g.lean = -7; g.hPitch = 12; g.haL = V3(4, 16, 74); g.haR = V3(4, -16, 74); g.diL = V3(0.1f, 0.38f, 1); g.diR = V3(0.1f, -0.38f, 1); g.paL = V3(1, -0.25f, 0.1f); g.paR = V3(1, 0.25f, 0.1f); g.poL = V3(-0.3f, 1, -0.6f); g.poR = V3(-0.3f, -1, -0.6f); g.abre = 0.26f; g.curva = 0.22f; g.palma = 1; g.cara = 1.2f; g.fase = 0.8f; g.colaF = V3(-2, 0, 0); g.colaV = V3(-4, 0, 0); g.velo = 1.12f; g.olaV = 1.4f; }
  if (c0 == 'a' && n == 1) { g.raiz = V3(3, 0, 0); g.lean = 22; g.side = 3; g.twist = -8; g.hPitch = -8; g.haL = V3(27, 9.5f, 57); g.haR = V3(25, -10, 49); g.diL = V3(0.45f, 0.35f, 1); g.diR = V3(0.5f, -0.5f, 0.85f); g.paL = V3(1, -0.05f, -0.35f); g.paR = V3(1, 0.05f, -0.35f); g.poL = V3(-0.2f, 1, -0.7f); g.poR = V3(-0.2f, -1, -0.7f); g.abre = 0.30f; g.curva = 0.15f; g.palma = 1.35f; g.cara = 1.25f; g.fase = 2.4f; g.colaF = V3(-8, 0, 0); g.colaV = V3(-10, 2, 0); g.olaF = 1.3f; g.olaV = 1.6f; }
  if (c0 == 's') { g.cuerpo = g.brazos = false; g.tiras = true; g.lean = 2; g.cara = 0.8f; g.fase = 1.5f; g.falda = 1.12f; g.velo = 1.12f; g.colaF = V3(0, 4, 0); g.colaV = V3(0, -5, 0); g.olaF = 1.6f; g.olaV = 1.8f; g.raiz = V3(0, 0, 1); }
  if (c0 == 'p') { g.raiz = V3(-3, -2, 1); g.lean = -18; g.side = -15; g.twist = 20; g.hPitch = -12; g.hRoll = -18; g.haL = V3(8, 15, 66); g.haR = V3(10, -18, 40); g.diL = V3(0.25f, 0.55f, 0.9f); g.diR = V3(0.5f, -0.8f, -0.25f); g.paL = V3(1, 0.1f, -0.1f); g.paR = V3(0.5f, 0.3f, -1); g.poL = V3(-0.2f, 1, -0.9f); g.poR = V3(-0.5f, -0.6f, 0.4f); g.abre = 0.3f; g.curva = 0.75f; g.cara = 0.75f; g.fase = 3.6f; g.colaF = V3(6, 5, 0); g.colaV = V3(1, 10, 0); g.olaF = 1.5f; g.olaV = 1.9f; }
  if (c0 == 'd') {
    if (n == 0) { g.raiz = V3(-2, 0, 1); g.lean = -15; g.hPitch = -10; g.haL = V3(6, 21, 62); g.haR = V3(6, -21, 58); g.diL = V3(0.2f, 0.8f, 0.7f); g.diR = V3(0.2f, -0.8f, 0.5f); g.paL = V3(1, 0, 0); g.paR = V3(1, 0, 0); g.abre = 0.32f; g.curva = 0.1f; g.cara = 1.5f; g.fase = 1; g.colaF = V3(3, 0, 0); g.colaV = V3(-5, 0, 0); g.olaF = g.olaV = 1.5f; }
    if (n == 1) { g.raiz = V3(0, 1, -5); g.cintura = 38; g.talle = 11.5f; g.ruedoZ = 3; g.lean = 16; g.side = 8; g.hPitch = 14; g.hRoll = 10; g.haL = V3(9, 17, 34); g.haR = V3(9, -15, 30); g.diL = V3(0.4f, 0.6f, -0.8f); g.diR = V3(0.4f, -0.5f, -1); g.curva = 0.6f; g.cara = 0.9f; g.fase = 2.2f; g.falda = 1.12f; g.olaF = 1.3f; g.olaV = 1.8f; g.veloZ = V3(-3, 0, 3.5f); }
    if (n == 2) { g.raiz = V3(0, 2, -8); g.cintura = 29; g.talle = 9; g.ruedoZ = 1; g.lean = 42; g.side = 22; g.hPitch = 20; g.hRoll = 12; g.haL = V3(14, 16, 12); g.haR = V3(13, -17, 10); g.diL = V3(0.5f, 0.6f, -0.5f); g.diR = V3(0.5f, -0.6f, -0.5f); g.curva = 0.7f; g.cara = 0.55f; g.fase = 3.2f; g.falda = 1.35f; g.velo = 1.25f; g.olaF = 1.2f; g.olaV = 1.5f; g.suelto = true; }
  }
  if (c0 == 'd' && n >= 3) {  // queda el vestido vacio: monton de tela, manos sueltas, peineton y el velo que baja
    int k = n - 3; Monton mo; static const float HH[3] = {14, 9.2f, 6.8f}, RY[3] = {16, 19.5f, 21}, RX[3] = {12, 12.5f, 13}; mo.c = V3(-3, 0, 0); mo.h = HH[k]; mo.ry = RY[k]; mo.rx = RX[k]; mo.ph = 0.8f; mo.n = k ? 9 : 13; mo.am = k ? 0.30f : 0.22f; mo.des = k ? 0.22f : 0.05f;
    int TE = m.mat([mo](const Ctx& c) { float r, a; mo.alto(c.w.x, c.w.y, r, a); Surf s = seda(V3(a * 9, 3, r * 18), mo.cresta(r, a) * 0.45f); s.col = s.col * (mo.h > 12 ? 0.55f : 0.62f); s.spec *= mo.h > 12 ? 0.55f : 0.7f; return s; });
    m.group(); m.use(TE); m.custom(V3(-3, 0, 3), 27, [mo](V3 q) { return mo.dist(q); });
    // jirones del ruedo alrededor
    m.group(); m.use(TE); for (int i = 0; i < 11; i++) { float a = -1.7f + i * 0.34f, l = 2.5f + 3 * hash1(i + 4); V3 b(std::cos(a) * mo.rx * 0.93f - 3, std::sin(a) * mo.ry * 0.95f, 0.5f), d(std::cos(a + 0.4f * (hash1(i) - 0.5f)), std::sin(a), 0); m.cone(b, b + d * l, 1.2f, 0.3f); }
    // ruedo de encaje vencido: festones irregulares al pie del monton
    if (!k) { int VO = m.mat([](const Ctx& c) { Surf s; float e = std::fabs(std::sin(c.t * 7.5f)) > 0.45f ? 0.95f : 0.45f; s.col = mix(ENC0, ENC1, e); s.spec = 0.08f; return s; }); m.group(); m.use(VO); float a = -1.18f;
      for (int i = 0; i < 8; i++) { float b = a + 0.22f + 0.16f * hash1(i * 5 + 2), z0 = 2.4f + 1.6f * hash1(i * 7 + 1), z1 = 2.4f + 1.6f * hash1(i * 7 + 8), c = (a + b) * 0.5f; V3 p(std::cos(a) * 12.8f - 3, std::sin(a) * 17, z0), q(std::cos(b) * 12.8f - 3, std::sin(b) * 17, z1), v(std::cos(c) * 15.0f - 3, std::sin(c) * 18.5f, -1.0f); m.bez(p, v, q, 0.62f, 0.62f); m.cone(p, V3(std::cos(a) * 11.0f - 3, std::sin(a) * 15.5f, z0 + 3.0f), 0.5f, 0.2f); a = b; } }
    if (k) { m.group(0.8f); m.use(TE); m.bez(V3(5.5f, -15, 0.8f), V3(12.5f, -4, 1.3f), V3(8.5f, 9, 0.8f), 1.5f, 1.2f); m.bez(V3(2, -18, 0.8f), V3(9, -11, 2.6f), V3(6, -2, 3.2f), 1.3f, 1.0f); }
    if (k == 0) { M3 R = rotX(-44) * rotY(30); m.group(1.5f); m.use(TE); m.ell(V3(-2, 4, 14), V3(3.2f, 4.8f, 6), R).bumpy(0.4f, 0.3f); m.ell(V3(-2, 4, 14) + R * V3(0, 4.6f, 3.5f), V3(2.6f, 3, 3.6f), R).k(1.5f); m.ell(V3(-2, 4, 14) + R * V3(0, -4.6f, 3.5f), V3(2.6f, 3, 3.6f), R).k(1.5f); }  // corpino vencido
    // manos de hueso: el dorso de una sobre la ladera, la otra en el piso con la palma hacia arriba
    if (k == 0) { mano(m, HU, V3(10.5f, 13.5f, 8), V3(0.30f, 0.55f, -0.8f), V3(-1, 0.1f, -0.4f), 1, 0.26f, 0.25f); mano(m, HU, V3(10.5f, -13, 8.5f), V3(0.30f, -0.5f, -0.8f), V3(-1, -0.1f, -0.4f), -1, 0.26f, 0.25f); }
    else { mano(m, HU, k == 1 ? V3(8.5f, 13.5f, 5.5f) : V3(9, 14.5f, 4.2f), V3(0.38f, 0.85f, -0.36f), V3(-0.85f, 0.1f, -0.65f), 1, 0.25f, 0.18f); mano(m, HU, V3(11.5f, -13.5f, 1.6f), V3(0.35f, -1, 0.10f), V3(0.45f, 0.1f, 1), 1, 0.24f, 0.7f); }
    // peineton caido, apoyado contra el monton
    { Bone t; if (k == 0) t = Bone{rotX(-40) * rotY(16), V3(8, 8, 13)}; else t = Bone{rotX(k == 1 ? -30 : -40) * rotY(k == 1 ? -10 : -24), V3(k == 1 ? 9.5f : 10.5f, k == 1 ? 7.5f : 8.0f, k == 1 ? 3.0f : 0.8f)}; peineton(m, PEI, t); }
    // velo: en d3 todavia baja; despues tapa el monton
    if (k == 0) { Pano ve; ve.eje(V3(-4, -2, 34), V3(-5, -3, 11), V3(1, 0, 0)); static const float P[4][5] = {{0, 1.5f, 2, 3, -9}, {0.2f, 7, 7.5f, 9, -9}, {0.55f, 10.5f, 12, 15, -9}, {1, 13.5f, 15, 20, -9}}; ve.perfil(P, 4); ve.n = 11; ve.a0 = 0.2f; ve.a1 = 2.4f; ve.ph = 0.6f; ve.borde = ONDAS; ve.onda = 3.2f; ve.ola = V3(2, 2.5f, 0); ve.fase = 2; ve.th = 0.3f; int VE = m.mat([ve](const Ctx& c) { float a, t, x, y, d = ve.base(c.w, a, t, x, y); float bo = (ve.ruedo(a) - t) * ve.L; return tul(a * 11, t * ve.L, sat(ve.pliegue(a, t) - 0.45f), bo, d < 0); }); m.group(); m.use(VE); ve.poner(m); }
    else { float al = k == 1 ? 1.4f : 0.5f, ya = -10, yb = 16.5f; Monton li = mo; li.am = 0.05f; li.rx += 0.6f; li.ry += 0.8f;
      auto plie = [](float x, float y) { return std::fabs(std::cos(y * 0.62f + 1.0f * std::sin(x * 0.21f + 1) + 0.9f * std::sin(y * 0.27f + 2))); };
      auto alt = [=](float x, float y) { float r, a, am = 0.55f + 0.5f * std::sin(y * 0.33f + 1.7f); return std::max(0.3f, li.alto(x, y, r, a)) + al + (0.35f + am) * std::pow(plie(x, y), 0.7f) - 0.3f; };
      auto bor = [=](V3 q) { float ze = (k == 1 ? 3.0f : 2.2f) + 1.0f * std::sin(q.y * 0.42f + 1.2f) - 0.45f * std::fabs(std::sin(q.y * 1.05f)); float b = std::min(q.y - ya - 1.5f * std::sin(q.x * 0.4f), yb - q.y + 1.5f * std::sin(q.x * 0.35f + 1)); return q.x > -3 ? std::min(b, (q.z - ze) * 1.15f) : b; };
      int VE = m.mat([=](const Ctx& c) { return tul(c.w.y + 4, c.w.x > 2 ? -c.w.z * 1.5f + 3 : c.w.x - 6, sat(plie(c.w.x, c.w.y) * 1.5f - 0.65f), bor(c.w), false); });
      m.group(); m.use(VE); m.custom(V3(-3, 2, 5), 24, [=](V3 q) { return std::max(std::max(std::fabs(q.z - alt(q.x, q.y)) * 0.45f - 0.22f, -bor(q) * 0.6f), 0.1f - q.z) * 0.8f; }); }
    // la luz mala se escapa hacia arriba
    if (k < 2) { int LU = m.mat([](const Ctx& c) { Surf s; s.col = mix(hex(0xe0ffe8), hex(0x22c49a), sat(c.t * 1.5f)); s.emit = 1.05f; return s; }); m.group(); m.use(LU); for (int i = 0; i < (k ? 3 : 6); i++) { float a = i * 1.9f, z = (k ? 13 : 22) + i * 5.0f, g = 1.35f - i * 0.13f; V3 o(8 + std::cos(a) * 2, (k ? 3 : 1) + std::sin(a) * (2.5f + i * 0.8f), z); m.bez(o, o + V3(0, 1.9f * std::cos(a * 2), 2.4f * g), o + V3(0, -1.0f * std::sin(a), 5.4f * g), g, 0.22f); } m.light(V3(10, 2, k ? 14 : 24), V3(0.1f, 0.9f, 0.78f), 20, k ? 1.1f : 1.8f); }
    m.weakPoint("rostro", V3(2, 3, k == 0 ? 18 : 6), 5.0f); return;
  }
  float f0 = g.fase;

  // ---------- cuerpo ----------
  Bone pe{rotZ(g.yaw) * rotX(-g.side * 0.4f) * rotY(g.lean * 0.4f), g.raiz + V3(0, 0, g.cintura)}, ch{pe.r * rotZ(g.twist) * rotX(-g.side * 0.6f) * rotY(g.lean * 0.6f), V3()}; ch.o = pe(0, 0, g.talle); V3 nk = ch(0, 0, 3.0f); Bone hd{ch.r * rotZ(g.hYaw) * rotY(g.hPitch - g.lean * 0.6f) * rotX(g.hRoll), V3()}; hd.o = nk + hd.r * V3(0.8f, 0, 5.2f);

  // ---------- falda ----------
  static const float PF[6][5] = {{0, 3.3f, 3.5f, 3.6f, -9}, {0.13f, 4.4f, 6.8f, 5.6f, -9}, {0.32f, 4.7f, 7.2f, 6.0f, -9}, {0.55f, 5.2f, 7.6f, 6.4f, -9}, {0.78f, 7.4f, 11.0f, 9.2f, -9}, {1, 11.0f, 17.0f, 13.5f, -9}};
  Pano fa; fa.eje(pe(0, 0, 1), V3(g.raiz.x - 1.0f, g.raiz.y, std::max(0.6f, g.raiz.z + g.ruedoZ)), pe.r.a); fa.perfil(PF, 6, g.falda); fa.n = 15; fa.a0 = 0.12f; fa.a1 = 2.0f; fa.ph = 0.3f; fa.borde = ROTO; fa.roto = 0.24f; fa.ola = V3(1.8f, 2.0f, 0) * g.olaF; fa.fase = f0; fa.corre = g.colaF; fa.th = 0.36f; if (c0 == 'd') fa.piso = 0.1f;
  if (g.tiras) { fa.tiras = true; fa.hel = 0.30f; fa.helN = 4; fa.helW = 0.15f; fa.helF = 0.5f; fa.a1 = 1.2f; }
  int SF = m.mat([fa](const Ctx& c) { float a, t, x, y, d = fa.base(c.w, a, t, x, y); float cre = sat(fa.pliegue(a, t) - 0.45f) * (0.3f + 0.7f * sat(t)), ru = fa.ruedo(a), filo = sstep(ru - 1.6f / fa.L, ru - 0.2f / fa.L, t) * 0.5f; if (fa.tiras) { float h = std::sin(a * fa.helN + t * fa.L * fa.hel + fa.helF) - fa.helW; filo = std::max(filo, sstep(0.30f, 0.12f, h) * 1.5f); } Surf s = seda(V3(a * 8, 3, t * fa.L), std::max(cre * 0.8f, filo)); if (!fa.tiras) { float b = 1 - 0.45f * sstep(0.68f, 0.95f, t); s.col = s.col * b; s.spec *= b; } if (d < 0 && filo < 0.6f) { s.col = s.col * 0.4f; s.spec = 0.05f; } return s; });
  m.group(); m.use(SF); fa.poner(m);
  // volado de encaje sobre la falda
  auto encajeDe = [](const Pano& P, float alto) { return [P, alto](const Ctx& c) { float a, t, x, y, d = P.base(c.w, a, t, x, y); float R = P.val(2, t); int k = std::max(4, (int)std::lround(2 * PI * P.val(2, 1) / P.onda)); float v = t * P.L, ru = P.ruedo(a) * P.L; float e = encaje(a * k / (2 * PI) * 3.2f, v, alto); if (ru - v < 0.7f) e = 1; Surf s; s.col = mix(ENC0, ENC1, e * (0.8f + 0.2f * fbm(V3(a * R, 0, v), 0.4f, 2))); s.bump = 0.12f * e; s.spec = 0.08f; s.gloss = 8; if (d < 0) s.col = s.col * 0.3f; return s; }; };
  { float t0 = 0.56f, t1 = 0.675f; Pano v = fa; V3 o0 = fa.centro(t0), o1 = fa.centro(t1); v.eje(fa.A + fa.ez * (t0 * fa.L) + fa.ex * o0.x + fa.ey * o0.y, fa.A + fa.ez * (t1 * fa.L) + fa.ex * o1.x + fa.ey * o1.y, fa.ex); float P[2][5]; for (int k = 0; k < 2; k++) { float tt = k ? t1 : t0, ex = k ? 2.4f : 0.5f; P[k][0] = (float)k; P[k][1] = fa.val(0, tt) + ex; P[k][2] = fa.val(1, tt) + ex; P[k][3] = fa.val(2, tt) + ex; P[k][4] = -9; } v.perfil(P, 2); v.ola = v.corre = V3(); v.a0 = 0.3f; v.a1 = 1.3f; v.borde = ONDAS; v.onda = 3.2f; v.th = 0.3f; if (g.tiras) { v.helF += t0 * fa.L * fa.hel; } m.group(); m.use(m.mat(encajeDe(v, v.L - 0.8f))); v.poner(m); }

  // ---------- corpino ----------
  if (g.cuerpo) { Bone B = ch; int COR = m.mat([B](const Ctx& c) { V3 l = B.r.inv(c.w - B.o); float a = std::atan2(l.y, l.x), va = std::fabs(std::sin(a * 5)); Surf s = seda(l + V3(30), sstep(0.93f, 1.0f, 1 - va) * 0.8f); if (l.x > 0) { float cz = -3.6f + 0.16f * l.y * l.y - 0.45f * std::fabs(std::sin(l.y * 1.5f)), dz = l.z - cz; if (dz > 0 && l.z < 2.5f) { float e = dz < 0.6f ? 0.95f : (std::sin(l.y * 3.0f + l.z * 3.0f) * std::sin(l.y * 3.0f - l.z * 3.0f) > 0.25f ? 0.55f : 0.12f); s.col = mix(ENC0, ENC1, e); s.spec = 0.1f; s.metal = 0; } }
      if (l.x > 0 && std::fabs(l.y) < 0.55f && l.z > -11 && l.z < -3.4f) { float b = std::fmod(l.z + 40, 1.7f) / 1.7f - 0.5f; if (std::fabs(b) < 0.28f) { s.col = hex(0xa8a4b4); s.spec = 0.8f; s.metal = 0; } } return s; });
    m.group(0.5f); m.use(COR); m.ell(pe(0, 0, 2), V3(3.5f, 3.9f, 3.5f), pe.r); m.ell(ch(0.1f, 0, -7), V3(3.5f, 4.2f, 6.5f), ch.r).k(2); m.ell(ch(0.5f, 0, -3.0f), V3(4.0f, 5.2f, 4.8f), ch.r).k(2.5f); m.cone(ch(0, 4.4f, 0.2f), ch(0, -4.4f, 0.2f), 2.2f, 2.2f).k(1.5f); m.cyl(ch(0.1f, 0, 1.0f), nk + ch.dir(V3(0.2f, 0, 1.6f)), 2.5f, 2.2f, 0.4f).k(0.8f);
    int EN = m.mat([B](const Ctx& c) { V3 l = B.r.inv(c.w - B.o); float a = std::atan2(l.y, l.x); Surf s; float e = std::fabs(std::sin(a * 6)) > 0.5f ? 0.95f : 0.25f; s.col = mix(ENC0, ENC1, e); s.spec = 0.08f; s.bump = 0.1f * e; return s; }); m.group(); m.use(EN); m.tor(nk + ch.dir(V3(0.2f, 0, 1.7f)), ch.dir(V3(-0.1f, 0, 1)), 2.35f, 0.5f); m.tor(ch(0.2f, 0, 1.7f), ch.dir(V3(0.35f, 0, 1)), 3.3f, 0.55f); m.group(); m.use(PEI); m.ell(ch(4.1f, 0, 0.6f), V3(0.5f, 0.85f, 1.1f), ch.r); m.group(); m.use(m.mat(mNoise(hex(0x3a3d4a), hex(0x747885), 0.6f))); m.tor(pe(0, 0, 1.2f), pe.dir(V3(0, 0, 1)), 3.7f, 0.5f); }

  // ---------- brazos y manos ----------
  if (g.brazos) for (int s = 0; s < 2; s++) {
    float sd = s ? -1.f : 1.f; V3 sh = ch(0, sd * 5.4f, 0.2f), ha = s ? g.haR : g.haL, el = ik2(sh, ha, 12.6f, 12.4f, s ? g.poR : g.poL), d = norm(ha - el), dp = norm(el - sh);
    // manga jamon: globo fruncido en el hombro, ajustada en el antebrazo
    int MA = m.mat([=](const Ctx& c) { float a = std::atan2(c.l.y, c.l.x), fr = std::fabs(std::sin(a * 5)); Surf q = seda(V3(a * 3, c.l.z, 60 + s * 9), sstep(0.7f, 1.0f, fr) * 0.55f); q.spec = 0.55f; return q; });
    auto frunce = [](V3 l) { return std::fabs(std::sin(std::atan2(l.y, l.x) * 5)) * 1.4f - 0.7f; };
    m.group(0.5f); m.use(MA); m.ell(sh + dp * 2.4f + ch.dir(V3(0, sd * 0.5f, 0.6f)), V3(3.5f, 3.5f, 4.6f), frameZ(dp)).disp(0.45f, frunce); m.cone(sh + dp * 5.5f, el, 2.2f, 1.7f).k(1.5f); m.cone(el, mix(el, ha, 0.93f), 1.75f, 1.25f).k(0.6f);
    m.group(); m.use(m.mat(mPlain(hex(0xa8a4b4), 0.8f, 20))); V3 lado = norm(cross(d, V3(0.2f, 0, 1))) * sd; for (int i = 0; i < 4; i++) { float k = 0.25f + i * 0.17f; m.sph(mix(el, ha, k) + lado * (mixf(1.75f, 1.25f, k) + 0.05f), 0.36f); }
    // puno de encaje
    Pano pu; pu.eje(mix(el, ha, 0.72f), ha + d * 0.6f, std::fabs(d.z) < 0.8f ? V3(0, 0, 1) : V3(1, 0, 0)); static const float PP[2][5] = {{0, 1.6f, 1.6f, 1.6f, -9}, {1, 3.0f, 3.0f, 3.0f, -9}}; pu.perfil(PP, 2); pu.n = 9; pu.a0 = 0.1f; pu.a1 = 0.6f; pu.ph = s; pu.borde = ONDAS; pu.onda = 2.2f; pu.th = 0.28f; m.group(); m.use(m.mat(encajeDe(pu, pu.L - 0.8f))); pu.poner(m);
    V3 di = s ? g.diR : g.diL, pa = s ? g.paR : g.paL, w = ha + d * 0.8f; mano(m, HU, w, di, pa, sd, g.abre, g.curva);
    // palma encendida
    if (g.palma > 0) { V3 dn = norm(di), pn = norm(pa - dn * dot(pa, dn)); destello(m, w + dn * 3.4f + pn * (1.5f + 0.5f * g.palma), pn, g.palma, s * 5 + (int)(g.palma * 10)); }
  }

  // ---------- resplandor sin cara ----------
  Bone B = hd; if (g.cara > 0) { float k = std::min(1.3f, g.cara), fz = f0; int LUZ = m.mat([B, k, fz](const Ctx& c) { V3 l = B.r.inv(c.w - B.o); float zz = l.z + 0.7f, r = std::sqrt(l.y * l.y / 8.0f + zz * zz / 20.f), ve = std::sin(l.y * 2.5f + std::sin(l.z * 0.55f + fz) * 0.9f), hu = fbm(V3(l.y * 0.8f, 3, l.z * 0.35f - fz * 0.7f), 1, 2); Surf s; float u = sat((1.16f - r * r * 0.9f + 0.10f * ve + hu * 0.35f) * k);
      s.col = u > 0.82f ? mix(hex(0xc0ffd8), hex(0xf6fff4), (u - 0.82f) / 0.18f) : u > 0.55f ? mix(hex(0x22c49a), hex(0xc0ffd8), (u - 0.55f) / 0.27f) : mix(hex(0x04383c), hex(0x22c49a), u / 0.55f); s.emit = 1.05f; return s; });
    m.group(); m.use(LUZ); m.ell(hd(0.6f, 0, -0.3f), V3(2.7f, 3.4f, 4.7f), hd.r).bumpy(0.3f, 0.5f); m.light(hd(5.5f, 0, -0.5f), V3(0.10f, 0.90f, 0.78f), 15, 1.8f * k); }
  { m.group(); m.use(m.mat(mPlain(hex(0x08070c), 0))); m.ell(hd(-1.6f, 0, 0.4f), V3(3.4f, 4.3f, 5.4f), hd.r); }  // fondo oscuro
  peineton(m, PEI, hd.at(V3(1.7f, 0, -0.6f)).rot(rotY(-9)));

  // ---------- velo ----------
  static const float PV[9][5] = {{0, 0.5f, 0.8f, 5.6f, -9}, {0.07f, 1.8f, 3.6f, 6.3f, 0.2f}, {0.13f, 3.6f, 5.2f, 5.9f, 2.5f}, {0.21f, 4.8f, 5.2f, 5.6f, 3.4f}, {0.30f, 5.0f, 4.4f, 6.4f, 2.9f}, {0.40f, 5.2f, 5.6f, 9.4f, 4.6f}, {0.60f, 5.0f, 7.0f, 10.2f, 9.6f}, {0.80f, 5.0f, 9.0f, 11.0f, 12}, {1, 5.0f, 15.0f, 13.5f, 14}};
  Pano ve; ve.eje(hd(-1.2f, 0, 9.4f) + g.veloZ, V3(g.raiz.x - 4.0f, g.raiz.y, std::max(3.f, g.raiz.z + g.veloR)) + g.veloZ * 0.5f, ch.r.a); ve.perfil(PV, 9, g.velo); if (g.veloZ.z > 0) for (int i = 0; i <= 10; i++) ve.tab[2][i] *= mixf(0.30f, 1.0f, std::sqrt(i / 10.f)); ve.n = 13; ve.a0 = 0.08f; ve.a1 = 1.6f; ve.ph = 1.1f; ve.borde = ONDAS; ve.onda = 3.2f; ve.ola = V3(2.0f, 2.0f, 0) * g.olaV; ve.fase = f0 - 0.9f; ve.corre = g.colaV; ve.th = 0.3f; ve.xmax = 4.4f;
  if (g.suelto) { static const float PS[6][5] = {{0, 0.7f, 0.8f, 1.6f, -9}, {0.12f, 4.2f, 5.0f, 6.5f, -9}, {0.32f, 7.0f, 8.5f, 11.0f, -9}, {0.55f, 8.0f, 11.0f, 13.5f, 1.5f}, {0.8f, 9.0f, 13.0f, 15.0f, 6.5f}, {1, 9.0f, 16.0f, 19.0f, 11.0f}}; ve.eje(hd(-1, 0, 0) + V3(-5, -4, 24), hd(-1, 0, 0) + V3(-12, 1, -13), V3(1, 0.1f, 0)); ve.perfil(PS, 6); ve.a0 = 0.25f; ve.a1 = 2.6f; ve.n = 11; ve.xmax = 9; ve.corre = V3(-3, 3, 0); }
  if (g.tiras) { ve.tiras = true; ve.hel = -0.26f; ve.helN = 3; ve.helW = 0.2f; ve.helF = 1.2f; }
  int VEL = m.mat([ve](const Ctx& c) { float a, t, x, y, d = ve.base(c.w, a, t, x, y); float v = t * ve.L, bo = ve.ruedo(a) * ve.L - v; if (x > 0) { float rx = ve.val(0, t), ry = ve.val(2, t), nx = std::fabs(x) / (rx * rx), ny = std::fabs(y) / (ry * ry), nh = std::sqrt(nx * nx + ny * ny) + 1e-4f; if (ve.val(3, t) > 0) bo = std::min(bo, (std::fabs(y) - ve.val(3, t)) / std::max(0.2f, nx / nh)); bo = std::min(bo, (ve.xmax - x) / std::max(0.2f, ny / nh)); } if (ve.tiras) bo = std::min(bo, (std::sin(a * ve.helN + v * ve.hel + ve.helF) - ve.helW) * 5); return tul(a * 8, v, sat(ve.pliegue(a, t) - 0.45f) * sat(t * 1.6f), bo, d < 0); });
  m.group(); m.use(VEL); ve.poner(m);

  // ---------- jirones que giran (aparecer y desaparecer) ----------
  if (g.tiras) {
    for (int i = 0; i < 7; i++) { float z = 5 + i * 7.2f, R = 13.0f + 3.0f * hash1(i + 2) - 4.0f * std::fabs(i / 6.f - 0.35f); cinta(m, i % 3 == 1, V3(0, 0, 0), i * 2.35f + 0.4f, 2.5f + 0.7f * hash1(i + 9), z, 13.5f + 4.0f * hash1(i + 5), R, R + 3.0f, i % 3 == 1 ? 1.6f : 2.1f, i * 1.3f); }
    int CH = m.mat(mEmber(hex(0x22c49a), hex(0xf6fff4), 0.8f, 1.2f)); m.group(); m.use(CH); for (int i = 0; i < 14; i++) { float a = i * 2.1f + 0.5f, z = 9 + i * 4.3f, R = 5 + 8 * hash1(i + 31); V3 o(std::cos(a) * R, std::sin(a) * R, z); m.bez(o, o + V3(-std::sin(a), std::cos(a), 0.7f) * 1.4f, o + V3(-std::sin(a + 0.5f), std::cos(a + 0.5f), 0.9f) * 3.0f, 0.62f, 0.2f); }
    m.group(); m.ell(V3(0, 0, 34), V3(1.7f, 1.7f, 17)).bumpy(1.1f, 0.35f); m.light(V3(0, 0, 40), V3(0.1f, 0.9f, 0.78f), 30, 2.2f); }

  m.weakPoint("rostro", hd(1.0f, 0, -0.3f), 5.0f);
}
int main(int c, char** v) { Config cf; cf.name = "viuda"; cf.ppu = 2; cf.rim = 1.25f; for (auto s : {"w0", "w1", "w2", "w3", "a0", "a1", "s0", "p"}) cf.frames.push_back({s, 5}); for (auto s : {"d0", "d1", "d2", "d3", "d4", "d5"}) cf.frames.push_back({s, 1}); return runMain(c, v, cf, build); }
