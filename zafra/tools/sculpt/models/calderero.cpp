// Calderero: hombre-caldera de cobre con horno en la panza, mortero de chimenea al hombro y cucharon de melaza.
// q: dither=0.03 contrast=1.10 sat=1.10 sharpen=0.35
#include "../rig.hpp"
using namespace sc;

static HumanSpec S;
static V3 VIEW(1, 0, 0);          // hacia la camara de la foto en curso: colorea fuego y vapor segun el borde
static const Model* MD = nullptr; // para medir aristas y rincones dentro de los materiales
static Bone T, MB;                // marco del torso (altura de hombros) y del mortero (perno, z hacia la boca)
static float HIN = 0, GRI = 0, FU = 1; static int SEM = 0;  // hinchazon, grietas al rojo, fuerza del horno, semilla del fuego
static const float ZC = -17.f, HC = 22.f, RC = 18.5f, ZD = -18.f;  // caldera: centro, media altura, radio; altura de la puerta

// ---------- utiles ----------
static float nc(V3 p, float fr, int oct = 4, float k = 2) { return sat(fbm(p, fr, oct) * k * 0.5f + 0.5f); }
static float filo(V3 p, V3 n, float e) { return sat((MD->dist(p - n * e) + e) / e); }    // 1 en aristas vivas
static float hueco(V3 p, V3 n, float e) { return sat((e - MD->dist(p + n * e)) / e); }   // 1 en rincones
static float cara(V3 n) { return sat(dot(n, VIEW)); }
static V3 brasa(float k) { static const V3 c[6] = {hex(0x6a0e08), hex(0xa8200a), hex(0xf05a0c), hex(0xffa31e), hex(0xffdc5a), hex(0xfffbdc)}; k = sat(k) * 5; int i = std::min(4, (int)k); return mix(c[i], c[i + 1], k - i); }
static Surf luz(V3 col, float e = 1.2f) { Surf s; s.col = col; s.emit = e; s.spec = 0; s.gloss = 1; return s; }
// corona de remaches alrededor del eje z de un marco
static void corona(Model& m, Bone b, float R, int n, float r, float fase = 0) { m.custom(b.o, R + r + 0.4f, [=](V3 q) { V3 l = b.r.inv(q - b.o); float st = 2 * PI / n, a = std::atan2(l.y, l.x) - fase; a -= std::round(a / st) * st; float rho = std::sqrt(l.x * l.x + l.y * l.y); return len(V3(rho * std::cos(a) - R, rho * std::sin(a), l.z)) - r; }); }

// forro de un hueco: tubo fino de un solo material, porque el corte de una resta sale mezclado con el color de afuera
static void forro(Model& m, V3 a, V3 b, float r1, float r2, int mat, float e = 0.35f) { V3 d = norm(b - a); m.group(); m.use(mat); m.cyl(a - d * 0.4f, b, r1 + e, r2 + e); m.cyl(a, b + d * 2, r1 - 0.15f, r2 - 0.15f + (r2 - r1) * 2 / std::max(0.1f, len(b - a))).sub(); }

// ---------- cuerpo de caldera: zunchos, costuras, remaches y abolladuras ----------
static float lisa(V3 l) { float u = (l.z - ZC) / HC, q = std::sqrt(l.x * l.x * 1.07f + l.y * l.y) / ((RC + HIN) * (1 - 0.10f * u)); return (std::cbrt(q * q * q + std::fabs(u * u * u)) - 1) * 17.f; }
struct Chapa { float d, cinta, zun, rem, abo; };   // distancia, costura de cobre, zuncho de hierro, remache, abolladura
static Chapa caldera(V3 l) {
  Chapa c; float u = (l.z - ZC) / HC, R = (RC + HIN) * (1 - 0.10f * u), rho = std::sqrt(l.x * l.x * 1.07f + l.y * l.y), q = rho / R; c.cinta = c.rem = c.zun = c.abo = 0;
  c.d = (std::cbrt(q * q * q + std::fabs(u * u * u)) - 1) * 17.f; if (c.d > 4) { c.d -= 1.9f; return c; }
  static const float AB[9][5] = {{12, 11.5f, -7, 5.5f, 1.9f}, {5, -18, -21, 6.5f, 2.2f}, {3, 18.5f, -24, 6, 2.1f}, {-15, 10, -13, 6, 1.8f}, {-13, -13, -23, 7, 2.2f}, {13, -12, -27, 5, 1.6f}, {-3, 17, -10, 5, 1.7f}, {-17, 2, -25, 5.5f, 1.8f}, {12, -10, -6.5f, 4.5f, 1.5f}};
  for (auto& a : AB) { float t = len(l - V3(a[0], a[1], a[2])) / a[3]; if (t < 1.35f) { float t2 = t * t; c.abo += t < 1 ? (1 - t2) : -0.35f * (1.35f - t) / 0.35f; c.d += a[4] * (t < 1 ? (1 - t2) * (1 - t2) : 0.f) - a[4] * 0.22f * std::exp(-(t - 1.02f) * (t - 1.02f) * 40); } }
  c.d += 0.3f * noise(l, 0.16f); float ang = std::atan2(l.y, l.x * 1.034f);
  auto rem = [&](float a, float b) { float t2 = (a * a + b * b) / 1.3f; if (t2 < 1) c.rem = std::max(c.rem, std::sqrt(1 - t2)); };
  static const float HZ[2] = {-3.2f, -31.5f};
  for (float z : HZ) { float dz = l.z - z; c.zun = std::max(c.zun, sstep(2.2f, 1.8f, std::fabs(dz))); float st = 2 * PI / 20, da = ang - std::round(ang / st) * st; rem(da * rho, dz); }
  static const float VS[6][3] = {{0.93f, -30, -5}, {-0.93f, -30, -5}, {1.78f, -30, -5}, {-1.78f, -30, -5}, {2.6f, -30, -5}, {-2.6f, -30, -5}};
  for (auto& v : VS) if (l.z > v[1] && l.z < v[2]) { float da = ang - v[0]; if (da > PI) da -= 2 * PI; if (da < -PI) da += 2 * PI; float x = da * rho; c.cinta = std::max(c.cinta, sstep(1.75f, 1.35f, std::fabs(x))); float st = 4.3f, z = l.z - v[1] - 3.6f, dz = z - std::round(z / st) * st; if (z > -2.2f && l.z < v[2] - 0.8f) rem(x, dz); }
  c.cinta *= 1 - c.zun; c.d -= 0.65f * c.cinta + 1.0f * c.zun + 0.9f * c.rem; return c;
}

// cobre golpeado, con verdin en juntas y chorreaduras; zunchos de hierro
static Surf cobre(V3 l, float ang, const Chapa& k, const Ctx& c, float hol) {
  Surf s; float n = nc(l, 0.11f, 4, 2.6f), f = nc(l, 0.6f, 3, 2.2f), e = filo(c.w, c.n, 0.7f), h = hueco(c.w, c.n, 1.4f);
  if (k.zun > 0.5f && k.rem < 0.1f) { float ox = nc(V3(ang * 9, l.z * 0.5f, 5), 0.35f, 4, 2.6f); s.col = mix(mix(hex(0x34363f), hex(0x787c86), f), hex(0x8a3c16), sstep(0.5f, 0.75f, ox) * 0.85f) * (1 - 0.4f * h); s.col = mix(s.col, hex(0xb4b8bc), sstep(0.5f, 0.95f, e) * 0.4f); s.metal = 0.6f; s.spec = 0.6f; s.gloss = 24; s.bump = 0.12f * f; return s; }
  V3 col = mix(hex(0x6e2e10), hex(0xc46a28), n); col = mix(col, hex(0xeca04c), sstep(0.62f, 0.95f, f) * 0.4f); col = mix(col, hex(0x6a2c10), k.cinta * (1 - k.rem) * 0.55f) * (1 - 0.20f * clampf(k.abo, -0.6f, 1));
  float ch = nc(V3(ang * 6.5f, l.z * 0.10f, 3), 0.55f, 4, 2.6f), v = ch * 0.60f + nc(l, 0.17f, 4, 2.4f) * 0.52f + h * 0.5f + k.cinta * 0.10f - k.rem * 0.5f, vm = sstep(0.80f, 0.86f, v); col = col * (1 - 0.45f * sstep(0.68f, 0.80f, v));
  col = mix(col, mix(hex(0x1c5c56), hex(0x7fcfae), sat(f * 0.8f + nc(l, 0.3f, 3) * 0.4f - 0.1f)), vm); col = col * (1 - 0.55f * hol * nc(l, 0.35f, 3)) * (1 - 0.45f * h); col = mix(col, hex(0xf8c078), sstep(0.35f, 0.9f, std::max(e * 0.7f, k.rem * 0.9f)) * 0.7f * (1 - vm * 0.6f));
  s.col = col; s.metal = 0.8f * (1 - vm); s.spec = mixf(0.62f, 0.05f, vm); s.gloss = mixf(13, 5, vm); s.bump = 0.09f * f + 0.18f * vm * f; return s;
}

struct Mats { int cobre, cobrein, hierro, fleje, chapa, cuero, delantal, guante, tela, laton, rojo, reloj, reloj0, vidrio, fuego, melf, melaza, humo, vapor, flash, osc, rescoldo, hollin, ladrillo, chispa; };
static Mats K;

static void materiales(Model& m) {
  K.cobre = m.mat([](const Ctx& c) { V3 l = T.r.inv(c.w - T.o); float hol = sat(1.25f - len(V3(0, l.y, l.z - ZD - 9)) / 12.f) * (l.x > 0 ? 1 : 0); Surf s = cobre(l, std::atan2(l.y, l.x), caldera(l), c, hol);
    if (GRI > 0) { float g = voronoi(l + V3(0.8f * noise(l, 0.3f)), 0.13f), w = GRI * 0.10f; if (g < w) { float q = 1 - g / w; if (q > 0.25f) return luz(brasa(0.35f + 0.65f * q)); } s.col = mix(s.col, hex(0xff5a10), sat(1 - g / (w * 3 + 0.01f)) * 0.6f); }
    return s; });
  // cara de adentro de la chapa: hollin, cobre recocido y bordes al rojo si hay fuego
  K.cobrein = m.mat([](const Ctx& c) { Surf s; float n = nc(c.w, 0.2f, 4, 2.4f), f = nc(c.w, 0.8f, 3); s.col = mix(hex(0x2a1410), hex(0x9a4c26), n * 0.8f + f * 0.2f); s.metal = 0.5f; s.spec = 0.35f; s.gloss = 14; s.bump = 0.15f * f; return s; });
  auto hierro = [](V3 osc, V3 cl, float oxk, float brd) { return [=](const Ctx& c) { Surf s; float a = nc(c.l, 0.22f, 4, 2.2f), b = nc(c.l, 0.95f, 3, 2.0f), e = filo(c.w, c.n, 0.6f), h = hueco(c.w, c.n, 1.2f); V3 col = mix(osc, cl, sat(a * 0.7f + b * 0.4f - 0.05f));
    float ox = sstep(1 - oxk - 0.14f, 1 - oxk + 0.1f, a * 0.45f + (1 - b) * 0.35f + h * 0.4f); col = mix(col, mix(hex(0x4a1c10), hex(0xa8521e), b), ox * 0.85f); col = mix(col, hex(0xc4c8cc), sstep(0.35f, 0.9f, e) * brd) * (1 - 0.5f * h);
    s.col = col; s.metal = 0.8f * (1 - 0.8f * ox); s.spec = mixf(0.8f, 0.08f, ox); s.gloss = 26; s.bump = 0.09f * b + 0.14f * ox * a; return s; }; };
  K.hierro = m.mat(hierro(hex(0x343742), hex(0x868c98), 0.42f, 0.5f)); K.fleje = m.mat(hierro(hex(0x24252e), hex(0x5c606c), 0.5f, 0.12f));
  // chapa de chimenea: hollin hacia la boca, oxido en franjas
  K.chapa = m.mat([](const Ctx& c) { V3 l = MB.r.inv(c.w - MB.o); Surf s; float ang = std::atan2(l.y, l.x), a = nc(l, 0.16f, 4, 2.4f), b = nc(l, 0.8f, 3), st = nc(V3(ang * 6, l.z * 0.13f, 7), 0.6f, 4, 2.6f), e = filo(c.w, c.n, 0.7f), h = hueco(c.w, c.n, 1.2f);
    V3 col = mix(hex(0x3c3a44), hex(0x8a8a92), sat(a * 0.7f + b * 0.3f)); col = mix(col, mix(hex(0x54200f), hex(0xb0561e), b), sstep(0.48f, 0.75f, st * 0.6f + h * 0.4f + 0.12f)); col = col * mixf(1, 0.34f, sstep(9, 19, l.z + 4 * (a - 0.5f))); col = mix(col, hex(0xb0aca6), sstep(0.4f, 0.9f, e) * 0.25f) * (1 - 0.5f * h);
    s.col = col; s.metal = 0.35f; s.spec = 0.28f; s.gloss = 12; s.bump = 0.12f * b; return s; });
  auto cuero = [](V3 osc, V3 cl, float br) { return [=](const Ctx& c) { Surf s; float v = std::min(1.f, voronoi(c.l, 0.75f) * 3.5f), a = nc(c.l, 0.2f, 4, 2.3f), b = nc(c.l, 0.9f, 3), e = filo(c.w, c.n, 0.9f), h = hueco(c.w, c.n, 1.3f); V3 col = mix(osc, cl, sat(a * 0.8f + b * 0.25f)) * (0.72f + 0.28f * v); col = mix(col, cl * 1.7f + V3(0.03f), sstep(0.25f, 0.8f, e) * 0.55f) * (1 - 0.55f * h); s.col = col; s.spec = br; s.gloss = 16; s.bump = 0.10f * v + 0.16f * a; return s; }; };
  K.cuero = m.mat(cuero(hex(0x3c1c12), hex(0x8a4a26), 0.10f)); K.guante = m.mat(cuero(hex(0x5e3216), hex(0xb67c40), 0.10f)); K.delantal = m.mat(cuero(hex(0x341a16), hex(0x7c4628), 0.12f));
  K.tela = m.mat([](const Ctx& c) { Surf s; float a = nc(c.l, 0.2f, 4, 2.6f), b = nc(c.l, 0.9f, 3), h = hueco(c.w, c.n, 1.4f), w = std::sin((c.l.z + c.l.x) * 4.5f) * 0.5f + 0.5f; s.col = mix(hex(0x1b2346), hex(0x5a6fa0), sat(a * 0.75f + b * 0.3f)) * (0.88f + 0.16f * w); s.col = mix(s.col, hex(0x2a1a1c), sstep(0.62f, 0.8f, nc(c.l + V3(5), 0.24f, 3, 2.6f)) * 0.75f) * (1 - 0.5f * h); s.bump = 0.25f * a + 0.05f * w; s.spec = 0.03f; s.gloss = 5; return s; });
  K.laton = m.mat([](const Ctx& c) { Surf s; float a = nc(c.l, 0.35f, 4, 2.2f), e = filo(c.w, c.n, 0.6f), h = hueco(c.w, c.n, 1.0f); s.col = mix(mix(hex(0x5c3c10), hex(0xc8962c), a), hex(0xffe49a), sstep(0.3f, 0.8f, e) * 0.7f); s.col = mix(s.col, hex(0x2f7a68), h * 0.6f) * (1 - 0.3f * h); s.metal = 0.9f; s.spec = 0.9f; s.gloss = 34; return s; });
  K.rojo = m.mat([](const Ctx& c) { Surf s; float a = nc(c.w, 0.5f, 4, 2.4f), e = filo(c.w, c.n, 0.6f); s.col = mix(hex(0x8a0e12), hex(0xe0342a), sat(a + 0.15f)); float p = sstep(0.55f, 0.9f, e * 0.6f + a * 0.5f - 0.1f); s.col = mix(s.col, hex(0xb0a8a4), p * 0.7f); s.spec = 0.6f; s.gloss = 30; return s; });
  K.vidrio = m.mat([](const Ctx& c) { float r = len(V3(c.l.x, c.l.y, 0)) / 3.2f, n = nc(c.l + V3(9), 0.55f, 4, 2.4f); float g = len(V3(c.l.x - 1.0f, c.l.y + 0.9f, 0)); return luz(brasa(std::max(0.88f - 0.42f * r * r - 0.50f * n * (0.3f + r), 1.05f - g * 0.45f))); });
  K.fuego = m.mat([](const Ctx& c) { V3 l = T.r.inv(c.w - T.o); float r = std::sqrt(l.y * l.y + (l.z - ZD) * (l.z - ZD)) / 8.4f, n = nc(V3(l.x, l.y, l.z * 0.55f) + V3(0, SEM * 1.7f, -SEM * 2.3f), 0.34f, 4, 2.6f); return luz(brasa(0.62f * FU + 0.42f - 0.55f * r * r - 0.55f * n)); });
  // melaza fundida: costra oscura partida con luz adentro
  K.melf = m.mat([](const Ctx& c) { float v = voronoi(c.l + V3(0, 0, SEM * 0.3f), 0.32f), n = nc(c.l, 0.5f, 3); if (v > 0.34f && n > 0.3f) { Surf s; s.col = mix(hex(0x5a240a), hex(0x9a4a10), n); s.spec = 0.9f; s.gloss = 40; s.bump = 0.3f; s.emit = 0.25f; return s; } return luz(brasa(0.74f - v * 0.75f - 0.12f * n)); });
  K.melaza = m.mat([](const Ctx& c) { Surf s; float n = nc(c.w, 0.25f, 3), br = nc(V3(c.w.x * 0.9f, c.w.y * 0.25f, 5), 0.5f, 3, 2.6f); s.col = mix(mix(hex(0x240c08), hex(0x74340c), n), hex(0xd8942c), sstep(0.66f, 0.82f, br) * 0.85f); s.spec = 0.15f; s.gloss = 24; s.bump = 0.12f * n; return s; });
  K.humo = m.mat([](const Ctx& c) { Surf s; float n = nc(c.w, 0.35f, 4, 2.2f); s.col = mix(hex(0x3c3442), hex(0xa098a2), sat(n * 0.7f + 0.35f * c.n.z + 0.1f)); s.spec = 0; s.bump = 0.25f * n; return s; });
  K.vapor = m.mat([](const Ctx& c) { Surf s; float n = nc(c.w, 0.3f, 4, 2.4f); s.col = mix(hex(0x8a90a0), hex(0xf0f2ee), n); s.spec = 0; s.bump = 0.3f * n; return s; });
  K.flash = m.mat([](const Ctx& c) { return luz(brasa(0.30f + 0.85f * cara(c.n) - 0.25f * nc(c.w, 0.3f, 3)), 1.3f); }); K.chispa = m.mat([](const Ctx& c) { return luz(brasa(0.42f + 0.45f * cara(c.n) * hash1((int)std::floor(c.w.z * 0.4f + c.w.y * 0.7f))), 1.2f); });
  K.osc = m.mat(mPlain(hex(0x0c0608), 0));
  K.hollin = m.mat([](const Ctx& c) { Surf s; float a = nc(c.l, 0.5f, 4, 2.4f), e = filo(c.w, c.n, 0.6f); s.col = mix(hex(0x140e12), hex(0x3a2c2e), a); (void)e; s.metal = 0.2f; s.spec = 0.25f; s.gloss = 14; s.bump = 0.15f * a; return s; });
  K.ladrillo = m.mat([](const Ctx& c) { V3 l = T.r.inv(c.w - T.o); float n = nc(l, 0.45f, 3, 2.4f), k = 0.16f + 0.30f * FU * sat(1 - (l.x - 11) / 11.f) + 0.12f * (n - 0.5f); return luz(brasa(k)); });
  K.rescoldo = m.mat([](const Ctx& c) { float n = nc(c.w, 0.35f, 3, 2.4f), r = std::sqrt(c.l.x * c.l.x + c.l.y * c.l.y) / 5.6f; return luz(brasa(0.62f - 0.45f * r * r - 0.35f * n)); });
  K.reloj0 = m.mat([](const Ctx& c) { Surf s; float n = nc(c.l, 0.6f, 3), g = len(V3(c.l.x - 1.0f, c.l.y + 0.9f, 0)); s.col = mix(mix(hex(0x0e0a10), hex(0x30242a), n), hex(0xc8b890), sstep(1.0f, 0.5f, g)); s.spec = 0; s.gloss = 10; return s; });
  K.reloj = m.mat([](const Ctx& c) { Surf s; float r = std::sqrt(c.l.x * c.l.x + c.l.y * c.l.y), a = std::atan2(c.l.y, c.l.x), st = 2 * PI / 12, da = a - std::round(a / st) * st; s.col = mix(hex(0xc8b890), hex(0x8f8064), nc(c.l, 0.8f, 2)); if (r > 2.05f && std::fabs(da * r) < 0.22f) s.col = hex(0x2a1a18); if (a > 0.2f && a < 1.5f && r > 1.7f && r < 2.3f) s.col = hex(0xc02018); s.spec = 0.5f; s.gloss = 40; return s; });
}

// ---------- partes sueltas (se reusan en la muerte) ----------
static void bota(Model& m, Bone b) {   // b en el tobillo, suela en z=-5
  V3 ax = b.dir(V3(0, 0, 1)); m.group(); m.use(K.hierro); m.cyl(b(-0.6f, 0, -3), b(-0.8f, 0, 6.4f), 5.3f, 6.1f, 1.0f); m.box(b(2.4f, 0, -2.3f), V3(6.4f, 4.9f, 2.5f), b.r, 1.9f).k(1.5f); m.ell(b(6.0f, 0, -1.9f), V3(4.6f, 5.3f, 3.1f), b.r).k(0.6f); m.box(b(-5.6f, 0, -2.2f), V3(1.2f, 3.0f, 2.6f), b.r, 0.8f).k(0.5f);
  m.group(); m.use(K.fleje); m.box(b(2.3f, 0, -4.4f), V3(8.1f, 5.6f, 0.6f), b.r, 0.45f); m.tor(b(-0.8f, 0, 6.3f), ax, 5.8f, 0.9f); m.box(b(-5.6f, 0, 2.2f), V3(1.0f, 1.0f, 4.0f), b.r, 0.4f);
  m.group(); m.use(K.guante); m.tor(b(-0.7f, 0, 2.6f), ax, 5.4f, 1.0f); m.group(); m.use(K.laton); m.box(b(0.6f, 6.2f, 2.6f), V3(1.3f, 0.5f, 1.4f), b.r, 0.3f); m.box(b(0.6f, -6.2f, 2.6f), V3(1.3f, 0.5f, 1.4f), b.r, 0.3f);
  m.group(); m.use(K.fleje); m.bez(b(2.4f, 5.1f, -3.6f), b(2.0f, 0, 6.0f), b(2.4f, -5.1f, -3.6f), 0.75f, 0.75f); m.use(K.hierro); for (int i = -2; i <= 2; i++) { float a = i * 0.55f; m.sph(b(6.0f + 4.1f * std::cos(a), 4.9f * std::sin(a), -2.4f), 0.75f); } m.sph(b(-6.7f, 1.7f, -2), 0.7f); m.sph(b(-6.7f, -1.7f, -2), 0.7f);
}
static void mortero(Model& m, Bone b, float cal) {   // tramo de chimenea con culote de hierro
  MB = b; V3 ax = b.dir(V3(0, 0, 1)); m.group(); m.use(K.hierro); m.ell(b(0, 0, -9), V3(7.8f, 7.8f, 6.0f), b.r); m.cyl(b(0, 0, -9), b(0, 0, -3.4f), 7.8f, 7.6f, 0.6f).k(0.4f);
  m.group(); m.use(K.chapa); m.cyl(b(0, 0, -4), b(0, 0, 5), 6.7f, 6.5f, 0.2f); m.cyl(b(0, 0, 4), b(0, 0, 14), 6.2f, 6.4f, 0.2f); m.cyl(b(0, 0, 13), b(0, 0, 17.5f), 6.5f, 8.3f, 0.3f); m.box(b(-6.4f, 0, 5), V3(0.5f, 1.3f, 9), b.r, 0.2f); m.use(K.hierro); m.cyl(b(0, 0, 3.4f), b(0, 0, 5.6f), 7.2f, 7.2f, 0.4f); m.cyl(b(0, 0, 11.6f), b(0, 0, 13.6f), 7.1f, 7.1f, 0.4f); m.use(K.osc); m.cyl(b(0, 0, -1), b(0, 0, 21), 5.1f, 7.0f).sub();
  forro(m, b(0, 0, 1), b(0, 0, 17.6f), 5.1f, 6.7f, K.hollin); m.group(); m.use(K.hierro); m.tor(b(0, 0, 17.4f), ax, 7.7f, 1.0f); corona(m, b.at(V3(0, 0, 4.5f)), 7.2f, 10, 0.75f); corona(m, b.at(V3(0, 0, 12.6f)), 7.1f, 10, 0.75f, 0.3f); corona(m, b.at(V3(0, 0, -5.6f)), 7.7f, 12, 0.8f);
  if (cal > 0) { m.group(); m.use(K.rescoldo); m.cyl(b(0, 0, -1.5f), b(0, 0, 1.5f + 4 * cal), 5.6f); }
}
static void aplastado(Model& m, Bone b, float k) {   // la misma chimenea, chata: k = alto respecto del ancho. z hacia la boca, y local = vertical
  MB = b; auto tubo = [=](V3 q) { V3 l = b.r.inv(q - b.o); l.y += 1.1f * std::sin(l.z * 0.23f + 1); l.y /= k; float z = l.z, r = std::sqrt(l.x * l.x + l.y * l.y), R = (z < 4 ? 6.7f : 6.4f) + (z > 13 ? (z - 13) * 0.42f : 0) + 0.7f * (sstep(1.3f, 1.0f, std::fabs(z - 4.5f)) + sstep(1.3f, 1.0f, std::fabs(z - 12.6f))) + (z < -5 ? 0.9f : 0) + 0.35f * noise(l, 0.22f); float d = std::max(r - R, std::max(-12.f - z, z - 17.5f)); d = std::max(d, -std::max(r - (R - 1.5f), 1.f - z)); return d * k * 0.9f; };
  m.group(); m.use(K.chapa); m.custom(b(0, 0, 3), 17, tubo); m.group(); m.use(K.osc); m.ell(b(0, 0, 3.5f), V3(5.4f, 5.2f * k, 1.2f), b.r);
}
static void cucharon(Model& m, V3 H, V3 C, V3 up, float llena, float cola = 10) {
  Bone b{frameZ(up, H - C), C}; m.group(); m.use(K.hierro); m.sph(C, 8.9f); m.box(b(0, 0, 10), V3(12, 12, 10), b.r).sub(); m.sph(b(0, 0, 0.5f), 7.8f).sub();
  m.group(); m.tor(b(0, 0, -0.1f), up, 8.4f, 0.85f); m.box(b(8.7f, 0, -2.5f), V3(0.7f, 2.4f, 2.6f), b.r * rotY(-14), 0.3f); V3 q = b(10.2f, 0, 3.0f), d = norm(H - q); m.bez(b(9.0f, 0, -3.5f), b(10.6f, 0, 0), q, 1.3f, 1.25f); m.cap(q, H + d * cola, 1.25f); m.bez(H + d * cola, H + d * (cola + 4), H + d * (cola + 2.5f) + b.dir(V3(3.4f, 0, 0)), 1.2f, 0.8f);
  if (llena > 0) { m.group(); m.use(K.melf); m.ell(b(0, 0, -0.5f), V3(7.9f, 7.9f, 2.1f * llena), b.r).bumpy(0.35f, 0.35f); for (int i = 0; i < 3; i++) { float a = 2.2f + i * 0.95f; V3 r = b(8.7f * std::cos(a), 8.7f * std::sin(a), 0.6f); float L = 3.2f + 3.6f * hash1(i + 5 + SEM); m.cone(r, r - V3(0, 0, L), 0.95f, 0.55f); m.sph(r - V3(0, 0, L + 0.4f), 1.0f).k(0.6f); } m.light(b(0, 0, 5), V3(1, 0.5f, 0.12f), 15, 2.0f); }
}
static void capucha(Model& m, Bone h, bool falda, V3 pie, float vivo = 1) {   // vidrio corrido a la izquierda, parche cosido a la derecha
  m.group(0.5f); m.use(K.cuero); m.ell(h(0, 0, 0.4f), V3(6.4f, 6.2f, 6.6f), h.r).bumpy(0.25f, 0.35f); m.ell(h(-2.6f, 0, 4.0f), V3(4.4f, 3.4f, 4.8f), h.r).k(2.0f); m.bez(h(4.6f, 5.0f, 2.2f), h(9.5f, 0.6f, 6.0f), h(4.6f, -4.8f, 2.6f), 1.5f, 1.3f).k(1.0f);
  if (falda) { auto ruedo = [](float a) { return -0.6f + 0.7f * std::sin(a * 5 + 1) - 1.4f * std::cos(a); };   // capa de cuero apoyada en la cupula, con cordon en el ruedo
    m.cone(h(-0.6f, 0, -1), pie, 5.6f, 8.6f).k(2.5f); m.custom(T(0, 0, 1), 19, [=](V3 q) { V3 l = T.r.inv(q - T.o); float a = std::atan2(l.y, l.x); return std::max(lisa(l) - 1.7f - 0.35f * std::sin(a * 9), ruedo(a) - l.z) * 0.85f; }).k(3.0f);
    m.group(); m.use(K.guante); m.custom(T(0, 0, -1), 19, [=](V3 q) { V3 l = T.r.inv(q - T.o); float a = std::atan2(l.y, l.x); return (len(V3(lisa(l) - 1.3f, ruedo(a) - l.z + 0.3f, 0)) - 0.85f) * 0.8f; }); }
  m.group(); m.use(K.guante); for (int i = 0; i < 6; i++) { float a = rad(44 + i * 21.f); V3 c = h(-1.0f + 6.7f * std::cos(a), 0, 1.4f + 7.4f * std::sin(a)); m.cap(c + h.dir(V3(0, 1.2f, 0)), c - h.dir(V3(0, 1.2f, 0)), 0.45f); }
  m.ell(h(4.3f, -3.3f, 0.2f), V3(2.0f, 2.2f, 2.6f), h.r * rotZ(-34)).bumpy(0.15f, 0.6f); m.use(K.hollin); for (int i = 0; i < 3; i++) m.cap(h(6.5f - i * 0.45f, -2.2f - i * 0.9f, 1.8f), h(6.5f - i * 0.45f, -2.7f - i * 0.9f, -1.4f), 0.34f);
  Bone v{h.r * rotZ(9) * frameZ(V3(1, 0, 0), V3(0, 0, 1)), h(3.4f, 1.7f, -0.2f)}; m.group(); m.use(K.fleje); m.cyl(v.o, v(0, 0, 4.0f), 4.5f, 4.1f, 0.5f); m.use(K.osc); m.cyl(v(0, 0, 3.0f), v(0, 0, 7), 3.1f).sub(); m.use(K.laton); corona(m, v.at(V3(0, 0, 3.9f)), 3.65f, 6, 0.55f, 0.5f);
  if (vivo > 0) { m.group(); m.use(K.vidrio); m.ell(v(0, 0, 2.9f), V3(3.2f, 3.2f, 1.0f), v.r); m.light(v(0, 0, 7), V3(1, 0.6f, 0.2f), 9, 0.7f * vivo); }
}
static void volante(Model& m, Bone b) {   // eje z hacia afuera
  V3 ax = b.dir(V3(0, 0, 1)); m.group(); m.use(K.rojo); m.tor(b.o, ax, 4.7f, 0.95f); for (int i = 0; i < 5; i++) { float a = i * 2 * PI / 5 + 0.3f; m.cap(b(0, 0, 0.2f), b(4.6f * std::cos(a), 4.6f * std::sin(a), 0), 0.6f); } m.group(); m.use(K.laton); m.cyl(b(0, 0, -5), b(0, 0, 1.0f), 1.5f, 1.5f, 0.3f); m.sph(b(0, 0, 1.0f), 1.2f);
}
static void manometro(Model& m, Bone b, float aguja) {
  m.group(); m.use(K.laton); m.cyl(b(0, 0, -1.6f), b(0, 0, 0.8f), 3.7f, 3.7f, 0.4f); m.use(K.reloj); m.cyl(b(0, 0, 0.35f), b(0, 0, 3), 2.95f).sub(); m.group(); m.use(K.osc); m.cap(b(0, 0, 0.6f), b(2.3f * std::cos(aguja), 2.3f * std::sin(aguja), 0.6f), 0.3f);
}
static void puertaH(Model& m, Bone b) {   // b en la bisagra; el disco se extiende hacia -y
  m.group(); m.use(K.hierro); V3 o = b(1.0f, -9.6f, 0); m.cyl(b(0.1f, -9.6f, 0), b(1.7f, -9.6f, 0), 9.1f, 9.1f, 0.5f); m.use(K.osc); for (int i = -2; i <= 2; i++) { float y = i * 3.15f, hh = std::sqrt(std::max(4.f, 50 - y * y)) * 0.86f; m.box(b(1.0f, -9.6f + y, 0), V3(2.2f, 0.92f, hh), b.r, 0.4f).sub(); }
  m.group(); m.use(K.fleje); m.box(b(1.9f, -9.6f, 0), V3(0.5f, 8.4f, 1.0f), b.r, 0.3f); m.use(K.hierro); m.tor(b(1.6f, -9.6f, 0), b.dir(V3(1, 0, 0)), 8.4f, 0.75f); for (int k = -1; k <= 1; k += 2) { m.cap(b(0.6f, 0, k * 3.0f), b(0.6f, 0, k * 6.0f), 1.35f); m.box(b(1.9f, -4.2f, k * 4.5f), V3(0.55f, 4.4f, 1.0f), b.r, 0.3f); m.box(b(-0.3f, 1.2f, k * 4.5f), V3(0.6f, 1.6f, 1.1f), b.r, 0.3f); } m.bez(b(2.0f, -17.2f, 2.2f), b(5.0f, -17.4f, 0), b(2.0f, -17.2f, -2.2f), 0.65f, 0.65f); (void)o;
}
static void piernas(Model& m, const Human& h, Bone bL, Bone bR) {
  for (int s = 0; s < 2; s++) { V3 hi = s ? h.hiR : h.hiL, kn = s ? h.knR : h.knL; kn.z = std::max(kn.z, 6.5f); Bone b = s ? bR : bL; m.group(1.0f); m.use(K.tela); m.cone(hi, kn, 8.2f, 6.9f).bumpy(0.6f, 0.28f); m.cone(kn, b(-0.6f, 0, 4), 6.8f, 5.6f).k(2).bumpy(0.6f, 0.3f);
    V3 fw = norm(kn - (hi + b.o) * 0.5f + V3(1.5f, 0, 0)); m.group(); m.use(K.hierro); m.ell(kn + fw * 4.6f, V3(3.0f, 4.8f, 4.8f), frameZ(V3(0, 0, 1), fw)); m.use(K.fleje); m.tor(kn + fw * 5.2f, fw, 3.9f, 0.7f); bota(m, b); }
  m.group(2); m.use(K.tela); m.ell(h.pelvis(0, 0, 1), V3(11.5f, 14, 7), h.pelvis.r).bumpy(0.5f, 0.25f);
}
static void nube(Model& m, V3 c, float r, int mat, int sd) {   // bocanada: racimo de bolas mordidas por ruido
  m.group(); m.use(mat); for (int i = 0; i < 7; i++) { float a = 2 * PI * hash1(sd * 9 + i), z = hash1(sd * 9 + i + 40) * 1.5f - 0.6f; V3 o = i ? V3(std::cos(a) * 0.75f, std::sin(a) * 0.75f, z * 0.8f) : V3(); m.sph(c + o * r, r * (i ? 0.38f + 0.22f * hash1(sd + i + 80) : 0.72f)).k(r * 0.18f).bumpy(r * 0.12f, 2.2f / r); }
}
static void chispas(Model& m, V3 o, V3 d, int n, float r0, float r1, float ab, int sd, int mat) { m.group(); m.use(mat); Bone b{frameZ(d), o}; for (int i = 0; i < n; i++) { float a = 2 * PI * hash1(sd + i * 3), q = ab * std::sqrt(hash1(sd + i * 3 + 1)), L = mixf(r0, r1, hash1(sd + i * 3 + 2)); V3 u = b.dir(V3(std::sin(q) * std::cos(a), std::sin(q) * std::sin(a), std::cos(q))); m.cone(o + u * L, o + u * (L + 1.6f), 0.75f, 0.35f); } }
static void fogonazo(Model& m, V3 M, V3 d, float r) {   // boca de fuego: nucleo y lenguas
  Bone b{frameZ(d), M}; m.group(1.5f); m.use(K.flash); m.ell(b(0, 0, r * 0.5f), V3(r, r, r * 1.05f), b.r).bumpy(r * 0.12f, 1.6f / r); m.cone(b(0, 0, r * 0.6f), b(0.6f, -0.4f, r * 3.2f), r * 0.62f, 0.5f).k(r * 0.5f); for (int i = 0; i < 9; i++) { float a = i * 2 * PI / 9 + 0.4f * hash1(i + 3), q = rad(i & 1 ? 74 : 42), L = r * (1.6f + 0.9f * hash1(i + 11)); m.cone(b(0, 0, r * 0.4f), b(std::cos(a) * std::sin(q) * L, std::sin(a) * std::sin(q) * L, r * 0.4f + std::cos(q) * L), r * 0.42f, 0.35f).k(r * 0.3f); }
  m.light(b(0, 0, r), V3(1, 0.62f, 0.25f), 46, 2.6f);
}
static void chorro(Model& m, V3 o, V3 d, float L, float r, int sd) {   // vapor a presion: pico fino y bocanadas que crecen y suben
  d = norm(d); m.group(); m.use(K.vapor); m.cone(o - d, o + d * L * 0.62f, 0.55f, r * 0.42f).bumpy(0.45f, 0.5f); for (int i = 0; i < 3; i++) { float t = 0.55f + 0.28f * i; nube(m, o + d * (L * t) + V3(0, 0, r * 0.35f * i * i), r * (0.52f + 0.24f * i), K.vapor, sd + i * 5); }
}

static void muerte(Model& m, int n);
static void build(Model& m, const std::string& f, float) {
  MD = &m; S.hip = 24; S.spine = 36; S.shW = 19.5f; S.hipW = 8.5f; S.uarm = 14; S.farm = 14; S.thigh = 12.5f; S.shin = 12;
  char c0 = f[0]; int n = f.size() > 1 ? f[1] - '0' : 0; HIN = GRI = 0; FU = 1; SEM = (c0 == 'w' ? 0 : c0 == 'a' ? 10 : 20) + n;
  if (c0 == 'd' && n >= 2) { muerte(m, n); return; }
  bool sinPuerta = false; float cabAlto = 0, morInc = 0; Pose p; p.root = V3(-2.5f, 0, 0); p.lean = 9; p.footL = V3(0, 10, 5); p.footR = V3(0, -10, 5); float puerta = 0, elev = 45, retro = 0, bl = 0, br = 0, hp = 4, hy = 0, hr = 0, mCal = 0.4f; V3 H(13, 26, 37), C(31, 27.5f, 19.5f), up(0.10f, 0.05f, 1);
  if (c0 == 'w') { float a = n * PI / 2, co = std::cos(a), si = std::sin(a); auto pie = [&](float q, float y, float& inc) { float s = std::sin(q), k = std::cos(q), z = 5 + std::max(0.f, -s) * 4.5f; inc = 0; if (k < -0.5f) { inc = 15; z += 2.2f; } if (s < -0.5f) inc = 9; return V3(k * 8.5f - 1, y, z); };
    p.footL = pie(a, 10, bl); p.footR = pie(a + PI, -10, br); p.root.z = (n & 1) ? 0.6f : -2.2f; p.root.y = si * 2.6f; p.side = si * 6; p.twist = -co * 7; hr = -si * 6; hp = (n & 1) ? 0 : 8; H += V3(-co * 4, si * 1.5f, (n & 1) ? 1.f : -1.5f); C += V3(-co * 6, si * 2, (n & 1) ? 1.5f : -1.f); }
  if (c0 == 'a') { p.footL = V3(6, 11, 5); p.footR = V3(-7, -11, 5);
    if (n == 0) { p.lean = -13; p.root = V3(1, 0, -2.5f); p.twist = -8; elev = 64; puerta = 1; hp = -10; FU = 1.25f; mCal = 1; H = V3(5, 33, 40); C = V3(19, 40, 22); up = V3(0.1f, 0.2f, 1); }
    if (n == 1) { p.lean = -3; p.root = V3(-3, 0, -5); p.twist = 6; elev = 62; retro = 4.5f; puerta = 1; hp = 10; FU = 1.7f; mCal = 2; H = V3(2, 34, 34); C = V3(13, 42, 15); up = V3(0.2f, 0.25f, 1); }
    if (n == 2) { p.lean = 13; p.root = V3(-3.5f, 0, -2); p.twist = 4; elev = 50; retro = 1; puerta = 0.8f; hp = 8; FU = 1.0f; mCal = 0.8f; H = V3(9, 31, 36); C = V3(25, 36, 19); } }
  if (c0 == 'p') { p.lean = -11; p.side = 11; p.twist = 16; p.root = V3(-1, 2, -1.5f); hp = -16; hr = 16; elev = 38; p.footL = V3(7, 12, 5); p.footR = V3(-7, -10, 5); H = V3(8, 33, 42); C = V3(15, 42, 24); up = V3(0.3f, 0.35f, 1); FU = 1.3f; }
  if (c0 == 'd') { FU = 1.5f; p.footL = V3(4, 12, 5); p.footR = V3(-5, -12, 5); mCal = 1;
    if (n == 0) { p.lean = -9; p.side = -7; p.twist = -12; p.root = V3(-1, -2, -1.5f); hp = -18; hr = -14; GRI = 0.6f; puerta = 0.45f; H = V3(6, 37, 46); C = V3(14, 50, 31); up = V3(0.3f, 0.5f, 1); morInc = 8; }
    if (n == 1) { p.lean = -3; p.side = 3; p.twist = 5; p.root = V3(0, 0, -5); hp = -26; GRI = 1.5f; HIN = 1.7f; sinPuerta = true; FU = 1.9f; cabAlto = 5; H = V3(2, 40, 55); C = V3(6, 57, 47); up = V3(0.5f, 0.9f, 0.6f); morInc = 24; } }
  T = Bone(); Human h = solve(S, p); T = h.chest; materiales(m); V3 up0(0, 0, 1);

  Bone bL{rotZ(p.yaw + 9) * rotY(bl), h.anL}, bR{rotZ(p.yaw - 9) * rotY(br), h.anR}; piernas(m, h, bL, bR);

  // caldera con la boca del horno cortada
  m.group(); m.use(K.cobre); m.custom(T(0, 0, ZC), 25, [](V3 q) { return caldera(T.r.inv(q - T.o)).d; }); m.use(K.osc); m.cyl(T(7.5f, 0, ZD), T(26, 0, ZD), 8.5f).sub();
  m.group(); m.use(K.hierro); m.cyl(T(12, 0, ZD), T(19.2f, 0, ZD), 11.4f, 10.7f, 0.9f); m.use(K.osc); m.cyl(T(8, 0, ZD), T(26, 0, ZD), 8.5f).sub(); m.use(K.laton); corona(m, Bone{frameZ(T.dir(V3(1, 0, 0))), T(19.2f, 0, ZD)}, 9.9f, 10, 0.8f, 0.31f);
  forro(m, T(8, 0, ZD), T(19.2f, 0, ZD), 8.5f, 8.5f, K.ladrillo);
  m.group(); m.use(K.fuego); m.ell(T(10.5f, 0, ZD), V3(3.6f, 8.6f, 8.6f), T.r).bumpy(1.1f, 0.3f); if (puerta > 0.5f) for (int i = 0; i < 5; i++) { float a = -0.9f + i * 0.45f; m.cone(T(13, a * 6, ZD - 4), T(16 + 2 * hash1(i + SEM), a * 7.5f, ZD + 1 + 5 * hash1(i * 3 + SEM)), 2.0f, 0.3f); }
  m.light(T(27, 0, ZD - 1), V3(1, 0.42f, 0.10f), 20 + 12 * puerta, (1.1f + 1.7f * puerta) * FU);
  if (!sinPuerta) puertaH(m, T.at(V3(19.4f, -9.6f, ZD)).rot(rotZ(puerta * -132) * rotX(180)));

  // cinto con hebilla y cadena, y delantal que empujan las rodillas
  Bone P = h.pelvis; float eL = clampf(h.knL.x - P.o.x - 9, -3, 9), eR = clampf(h.knR.x - P.o.x - 9, -3, 9); V3 cin = T(15.2f, 0, -32); float x0 = dot(cin - P.o, P.r.a), z0 = dot(cin - P.o, P.r.c);
  m.group(); m.use(K.delantal); m.custom(P(12, 0, -7), 22, [=](V3 q) { V3 l = P.r.inv(q - P.o); float t = sat((z0 - l.z) / 20), e = mixf(eR, eL, sstep(-7, 7, l.y)) * sstep(0.1f, 0.8f, t); float X = x0 + 1.4f - 0.030f * l.y * l.y * (1 - 0.55f * t) + e + 0.8f * t * std::sin(l.y * 0.75f + 0.6f), w = 9.0f + 3.2f * t + 0.5f * std::sin(l.z * 0.9f), zb = z0 - 19.5f + 0.9f * std::sin(l.y * 1.3f) + 0.9f * std::sin(l.y * 0.55f + 2); float d = std::max(std::fabs(l.x - X) - 0.6f, std::max(std::fabs(l.y) - w, std::max(l.z - z0, zb - l.z))); d = std::max(d, 1.7f - len(V3(0, l.y + 6.5f, l.z - z0 + 14.5f))); return d * 0.75f; });
  m.group(); m.use(K.guante); for (int i = 0; i < 5; i++) for (int s = -1; s <= 1; s += 2) { float t = 0.14f + i * 0.18f, y = s * (7.9f + 3.0f * t), e = (s > 0 ? eL : eR) * sstep(0.1f, 0.8f, t); V3 c = P(x0 + 2.1f - 0.030f * y * y * (1 - 0.55f * t) + e + 0.8f * t * std::sin(y * 0.75f + 0.6f), y, z0 - 20 * t); m.cap(c - V3(0, 0, 1.0f), c + V3(0, 0, 1.0f), 0.42f); }
  m.group(); m.use(K.hierro); m.chain(T(10, 13.5f, -32), T(-8, 16, -32), 3.2f, 3.4f, 0.55f); for (int s = -1; s <= 1; s += 2) m.tor(T(14.2f, s * 7.0f, -32.5f), T.dir(V3(1, s * 0.4f, 0)), 1.5f, 0.5f);

  // hombreras de cobre y brazos
  for (int s = 0; s < 2; s++) { float sd = s ? -1 : 1; V3 sh = s ? h.shR : h.shL; if (s) { h.haR = T(10.5f, -20, 1.5f); h.elR = ik2(h.shR, h.haR, S.uarm, S.farm, T.dir(V3(-0.25f, -0.75f, -1))); } else { h.haL = H; h.elL = ik2(h.shL, h.haL, S.uarm, S.farm, T.dir(V3(-0.8f, 0.8f, -0.2f))); }
    V3 el = s ? h.elR : h.elL, ha = s ? h.haR : h.haL, d = norm(ha - el), wr = ha - d * 4.4f; m.group(0.8f); m.use(K.tela); m.cone(sh, el, 6.0f, 5.0f).bumpy(0.6f, 0.32f); m.cone(el, mix(el, ha, 0.4f), 5.0f, 4.4f).k(1.5f).bumpy(0.5f, 0.35f);
    m.group(); m.use(K.cobre); Bone hb{T.r * rotX(sd * -16), sh + T.dir(V3(0, sd * 0.8f, s ? -2.5f : 1.0f))}; m.ell(hb.o, V3(8.2f, 7.4f, s ? 6.0f : 7.2f), hb.r); m.use(K.osc); m.box(hb(0, 0, -9), V3(12, 12, 7.5f), hb.r).sub(); m.group(); m.use(K.fleje); m.tor(hb(0, 0, -1.6f), hb.dir(up0), 7.7f, 0.9f); m.use(K.laton); corona(m, hb.at(V3(0, 0, 0.9f)), 7.6f, 10, 0.8f);
    m.group(); m.use(K.hierro); m.ell(el, V3(5.4f, 5.4f, 5.0f)); m.group(); m.use(K.fleje); m.tor(el, d, 5.1f, 0.8f);
    m.group(); m.use(K.guante); m.cyl(mix(el, ha, 0.36f), wr, 5.9f, 3.9f, 0.8f).bumpy(0.3f, 0.4f); m.group(); m.use(K.fleje); m.tor(mix(el, ha, 0.52f), d, 5.0f, 0.6f);
    // punio cerrado sobre el mango g
    V3 g = norm(s ? T.dir(V3(0.05f, 0.1f, 1)) : H - C), w = norm(cross(g, d)); if (s) w = -w; V3 fr = norm(cross(w, g)); m.group(0.6f); m.use(K.guante); m.box(ha - fr * 0.6f, V3(3.2f, 3.4f, 4.4f), M3(Bone{frameZ(g, fr), ha}.r), 2.4f); m.cap(wr, ha - fr * 1.5f, 3.6f).k(1.5f);
    m.group(0.2f); for (int i = 0; i < 4; i++) { V3 o = ha + g * ((i - 1.5f) * 2.25f); m.bez(o + w * 3.6f - fr * 0.5f, o + w * 2.6f + fr * 6.0f, o - w * 2.6f + fr * 2.6f, 1.35f, 1.15f); } m.cone(ha - w * 3.0f + g * 3.4f, ha + fr * 3.2f - w * 0.6f + g * 4.6f, 1.6f, 1.2f); }

  // mortero, cuna, manija y manguera
  { M3 r = T.r * rotX(morInc) * rotY(90 - elev + p.lean * 0.4f); Bone b{r, T(-4, -18, 7.5f) - (r * V3(0, 0, 1)) * retro}; mortero(m, b, mCal); m.group(); m.use(K.hierro); m.box(T(-4, -18, 2.0f), V3(3.2f, 6.4f, 4.2f), T.r, 0.8f); m.cyl(T(-4, -26, 5.5f), T(-4, -10, 5.5f), 1.9f, 1.9f, 0.4f); V3 g = T(10.5f, -20, 1.5f); m.group(); m.use(K.hierro); m.cap(g - T.dir(V3(0, 0, 4.4f)), b(5.6f, -1.5f, 9), 1.2f);
    V3 a = b(-3, 0, -13), q = T(-24, -22, -4), e = T(-14, -10.5f, -14); m.group(); m.use(K.cuero); m.bez(a, q, e, 1.9f, 1.9f); m.group(); m.use(K.laton); for (int i = 0; i < 9; i++) { float t = (i + 0.5f) / 9; m.tor(bezp(a, q, e, t), bezp(a, q, e, t + 0.03f) - bezp(a, q, e, t - 0.03f), 1.85f, 0.5f); } m.cyl(e, T(-11, -9, -14), 2.8f, 2.8f, 0.4f);
  }

  cucharon(m, H, C, up, 1);

  // cabeza
  Bone hd{T.r * rotY(-p.lean * 0.55f) * rotZ(hy) * rotY(hp) * rotX(hr), T(7.5f, 0, 8.5f + cabAlto)}; capucha(m, hd, cabAlto < 1, T(1.2f, 0, -0.4f));

  // espalda: escapes, valvula y manometro
  for (int s = 0; s < 2; s++) { float sd = s ? -1 : 1, top = s ? 7.f : 13.5f; V3 a = T(-12, sd * 8.6f, -27), b = T(-22, sd * 8.6f, -25), c = T(-20.5f, sd * 9.2f, -14), e = T(-20.5f, sd * 9.6f, top), g = T(-24.5f, sd * 11, top + 5.5f); m.group(0.2f); m.use(K.hierro); m.bez(a, b, c, 2.5f, 2.5f); m.cap(c, e, 2.5f).k(0.3f); m.use(K.hollin); m.cyl(e, g, 2.5f, 3.1f, 0.3f).k(0.3f); m.use(K.osc); m.cyl(mix(e, g, 0.3f), g + (g - e), 2.2f).sub(); forro(m, mix(e, g, 0.35f), g, 2.2f, 2.2f, K.osc); m.group(); m.use(K.rescoldo); m.cyl(mix(e, g, 0.2f), mix(e, g, 0.6f), 2.1f); m.group(); m.use(K.cobre); m.tor(c, T.dir(up0), 2.6f, 0.8f); m.tor(mix(c, e, 0.55f), T.dir(up0), 2.6f, 0.8f); m.tor(e, T.dir(V3(-0.3f, 0, 1)), 2.6f, 0.8f); }
  Bone vb{T.r * frameZ(V3(-1, 0, 0.12f), V3(0, 0, 1)), T(-22.8f, 0, -12)}; volante(m, vb); m.group(); m.use(K.hierro); m.cyl(T(-14, 0, -12), T(-19, 0, -12), 3.4f, 2.6f, 0.5f); manometro(m, Bone{T.r * frameZ(V3(-1, 0, 0.45f), V3(0, 0, 1)), T(-17.6f, 0, 0.4f)}, 0.8f + 0.5f * hash1(SEM)); m.group(); m.use(K.laton); m.cap(T(-15.5f, 0, -1), T(-13, 0, -7), 1.2f);
  // efectos de cada cuadro
  if (c0 == 'a') { V3 M = MB(0, 0, 18), d = MB.dir(V3(0, 0, 1)); if (n == 0) chispas(m, M, d, 8, 1, 14, 0.75f, 5, K.chispa); if (n == 1) { fogonazo(m, M, d, 6.5f); chispas(m, M, d, 14, 16, 27, 0.95f, 60, K.flash); } if (n == 2) { nube(m, M + d * 1.5f + V3(0, 0, 3), 5.6f, K.humo, 3); nube(m, M + d * 3 + V3(-3, 3.5f, 10.5f), 4.2f, K.humo, 8); nube(m, M + d * 3 + V3(-6, -1, 16.5f), 2.6f, K.humo, 5); nube(m, T(21.5f, 2, ZD + 9.5f), 3.4f, K.humo, 12); nube(m, T(22, 5.5f, ZD + 14.5f), 2.4f, K.humo, 17); m.light(M, V3(1, 0.45f, 0.12f), 14, 1.6f); } }
  if (c0 == 'p') { chorro(m, T(9, 13, -4), T.dir(V3(0.35f, 0.7f, 1)), 17, 4.6f, 4); chorro(m, T(12, -10, -5), T.dir(V3(0.6f, -0.7f, 0.5f)), 11, 3.2f, 11); chispas(m, T(21, 0, ZD), T.dir(V3(1, 0, 0.5f)), 7, 6, 15, 1.2f, 31, K.chispa); }
  if (c0 == 'd') { chorro(m, T(8, 14, -4), T.dir(V3(0.4f, 1, 0.7f)), 15 + 5 * n, 4.0f + n, 4); chorro(m, T(10, -13, -6), T.dir(V3(0.5f, -1, 0.15f)), 13 + 5 * n, 3.6f + n, 9); chispas(m, T(17, 0, ZD), T.dir(V3(1, 0, 0.3f)), 12 + 10 * n, 8, 26, 1.35f, 77, K.chispa);
    if (n == 1) { chorro(m, T(2, 0, 4), T.dir(V3(0.1f, -0.15f, 1)), 15, 4.6f, 14); chorro(m, T(10, 13, -30), T.dir(V3(0.5f, 1, -0.2f)), 15, 4.0f, 19); chorro(m, T(9, -14, -30), T.dir(V3(0.5f, -1, -0.3f)), 14, 3.8f, 27); puertaH(m, Bone{rotZ(-30) * rotY(50) * rotX(35), V3(44, 8, 26)}); } }
  m.weakPoint("horno", T(19.5f, 0, ZD), 8.0f); m.weakPoint("valvula", vb.o, 5.5f);
}

// ---------- muerte: la caldera se abre en gajos ----------
// gajo: lonja de chapa a lo largo de una curva a-b-c, ancho hacia sd, cara de afuera hacia sd x tangente
struct Gajo { V3 a, b, c, sd; float w0, wm, w1, L; int id; float hueco; };
struct Lugar { float s, v, k, w, cinta, zun, rem; };   // a lo largo, a lo ancho, altura sobre la chapa, semiancho y adornos
static float gajoD(const Gajo& g, V3 q, Lugar& o) {
  float bt = 0, bd = 1e9; auto pr = [&](float t) { V3 e = q - bezp(g.a, g.b, g.c, t); float d = dot(e, e); if (d < bd) { bd = d; bt = t; } }; for (int i = 0; i <= 8; i++) pr(i / 8.f); for (float st = 0.0625f; st > 0.003f; st *= 0.5f) { float t0 = bt; pr(sat(t0 - st)); pr(sat(t0 + st)); }
  V3 P = bezp(g.a, g.b, g.c, bt), t = norm(bezp(g.a, g.b, g.c, std::min(1.f, bt + 0.03f)) - bezp(g.a, g.b, g.c, std::max(0.f, bt - 0.03f))), N = norm(cross(g.sd, t)), S = cross(t, N), r = q - P; o.s = bt * g.L; o.v = dot(r, S); o.k = dot(r, N) + o.v * o.v / 34.f; float u = std::fabs(dot(r, t));
  o.w = (bt < 0.5f ? mixf(g.w0, g.wm, sstep(0, 0.5f, bt)) : mixf(g.wm, g.w1, sstep(0.5f, 1, bt))) + 1.0f * noise(V3(o.s, g.id * 7.f, o.v > 0 ? 3.f : 9.f), 0.5f); o.cinta = o.zun = o.rem = 0;
  auto rem = [&](float x, float y) { float t2 = (x * x + y * y) / 1.3f; if (t2 < 1) o.rem = std::max(o.rem, std::sqrt(1 - t2)); }; float e = std::fabs(o.v) - (o.w - 1.7f); o.cinta = sstep(1.7f, 1.3f, std::fabs(e));
  for (float z : {0.14f, 0.84f}) { float ds = o.s - z * g.L; o.zun = std::max(o.zun, sstep(2.2f, 1.8f, std::fabs(ds))); rem(ds, o.v - std::round(o.v / 4.4f) * 4.4f); } o.cinta *= 1 - o.zun; if (std::fabs(o.s / g.L - 0.5f) < 0.28f) rem(e, o.s - std::round(o.s / 4.3f) * 4.3f);
  float dn = std::fabs(o.k) - 0.75f, dv = std::fabs(o.v) - o.w, du = u - 0.05f, d = len(V3(std::max(dn, 0.f), std::max(dv, 0.f), std::max(du, 0.f))) + std::min(std::max(dn, dv), 0.f);
  if (g.hueco != 0) d = std::max(d, 8.8f - len(V3(o.s - 0.46f * g.L, o.v - g.hueco * (o.w + 0.5f), 0)));
  if (d < 1.5f) d -= 0.6f * o.cinta + 0.9f * o.zun + 0.85f * o.rem; return d * 0.85f;
}
static void gajo(Model& m, Gajo g, float rojo) {   // rojo = bordes todavia al rojo
  int mt = m.mat([=](const Ctx& c) { Lugar u; gajoD(g, c.w, u); float bor = u.w - std::fabs(u.v), n = nc(V3(u.s, u.v, g.id * 5.f), 0.3f, 3, 2.4f); if (rojo > 0) { float k = rojo * 1.15f - bor * 0.30f - 0.5f * n; if (k > 0.22f) return luz(brasa(0.18f + 0.8f * k)); }
    if (u.k > -0.35f) { Chapa k; k.d = 0; k.cinta = u.cinta; k.zun = u.zun; k.rem = u.rem; k.abo = 0.8f * sstep(0.62f, 0.8f, nc(V3(u.v, g.id * 9.f, u.s), 0.13f, 2, 2.6f)); return cobre(V3(18, u.v, u.s - 36 + g.id * 17), u.v * 0.055f + g.id, k, c, 0); }
    Surf s; float f = nc(V3(u.v, u.s, g.id * 3.f), 0.7f, 3), e = filo(c.w, c.n, 0.6f); s.col = mix(hex(0x3a1c12), hex(0xb0602a), sat(n * 0.75f + f * 0.25f)); s.col = mix(s.col, hex(0xd89650), sstep(0.5f, 1.f, e) * 0.5f); s.metal = 0.5f; s.spec = 0.4f; s.gloss = 12; s.bump = 0.2f * f; return s; });
  m.group(); m.use(mt); V3 md = bezp(g.a, g.b, g.c, 0.5f); float r = std::max(len(g.a - md), std::max(len(g.c - md), len(g.b - md) * 0.6f)) + std::max(g.wm, 9.f) * 0.8f + 2; m.custom(md, r, [=](V3 q) { Lugar u; return gajoD(g, q, u); });
}
static void remaches(Model& m, int n, float R0, float R1, float z0, float z1, int sd) { m.group(); m.use(K.laton); for (int i = 0; i < n; i++) { float a = 2 * PI * hash1(sd + i * 3), r = mixf(R0, R1, hash1(sd + i * 3 + 1)), z = mixf(z0, z1, hash1(sd + i * 3 + 2)); m.ell(V3(r * std::cos(a) * (z1 < 3 ? 0.62f : 0.8f), r * std::sin(a), z), V3(1.05f, 1.05f, 0.85f)); } }
static void charco(Model& m, float R, float calor) {   // melaza derramada: chata, brillante, con brazos
  int mt = m.mat([=](const Ctx& c) { float v = voronoi(c.w + V3(0, 0, 4), 0.17f), n = nc(c.w, 0.12f, 3, 2.4f); if (calor > 0 && v < 0.16f * calor && n > 0.42f) return luz(brasa(0.62f * calor - v * 1.5f)); Surf s; float n2 = nc(c.w, 0.35f, 3); float br = nc(V3(c.w.x * 0.9f, c.w.y * 0.22f, 2), 0.35f, 3, 2.6f); s.col = mix(hex(0x34120a), hex(0x94480e), sat(n2 * 0.6f + 0.3f * n)); s.col = mix(s.col, hex(0xe8a83c), sstep(0.66f, 0.80f, br) * 0.9f); s.spec = 0.8f; s.gloss = 30; s.bump = 0.3f * n2; return s; });
  m.group(); m.use(mt); m.custom(V3(2, 2, 0.5f), R * 1.35f, [=](V3 q) { float a = std::atan2(q.y, q.x * 1.45f), r = std::sqrt(q.x * q.x * 2.1f + q.y * q.y), Re = R * (0.80f + 0.13f * std::sin(a * 3 + 0.7f) + 0.09f * std::sin(a * 7 + 2) + 0.05f * std::sin(a * 11)); float e = (Re - r) * 0.6f; return std::max(-e, std::fabs(q.z - 0.5f) - 0.9f * std::sqrt(sat(e * 0.35f + 0.1f))) * 0.6f; });
}
static void llamas(Model& m, V3 o, float R, float H, int n, int sd) { int mt = m.mat([=](const Ctx& c) { float t = (c.w.z - o.z) / H; return luz(brasa(0.98f - 0.75f * t - 0.35f * nc(c.w, 0.25f, 3) - 0.25f * (1 - cara(c.n)))); }); m.group(); m.use(mt); m.ell(o, V3(R * 0.8f, R, R * 0.55f)).bumpy(0.8f, 0.25f); for (int i = 0; i < n; i++) { float a = 2 * PI * i / n + sd, r = R * 0.62f * hash1(sd + i), h = H * (0.5f + 0.5f * hash1(sd + i + 9)); V3 b = o + V3(r * std::cos(a), r * std::sin(a), 0), t = b + V3(0, 3.5f * (hash1(sd + i + 20) - 0.5f), h); m.bez(b, mix(b, t, 0.5f) + V3(0, 4.5f * (hash1(sd + i + 31) - 0.5f), 0), t, R * 0.34f, 0.35f).k(R * 0.2f); } m.light(o + V3(8, 0, H * 0.4f), V3(1, 0.45f, 0.12f), H + 26, 1.8f); }

static void muerte(Model& m, int n) {
  int q = n - 2; T = Bone{M3(), V3(0, 0, 60)}; materiales(m); FU = 1.6f; V3 X(1, 0, 0);
  // gajos: base, inclinacion de la mitad de abajo y de la de arriba, largo
  static const float BZ[5] = {23, 17, 8.5f, 3.4f, 2.6f}, BR[5] = {11, 10.5f, 9.5f, 8, 7}, F1[5] = {30, 66, 92, 90, 89}, F2[5] = {22, 84, 116, 90, 80}, LA[5] = {42, 41, 36, 30, 28}, RJ[5] = {0.9f, 0.55f, 0.42f, 0.2f, 0};
  for (int i = 0; i < 6; i++) { float th = rad(30 + i * 60 + 8 * (hash1(i + 3) - 0.5f)), v1 = (hash1(i + 11) - 0.5f), v2 = (hash1(i + 21) - 0.5f), f1 = rad(F1[q] + v1 * 14), f2 = rad(F2[q] + v2 * (q < 3 ? 26 : 22)); bool fr = i == 0 || i == 5; float L = LA[q] * (q >= 2 && fr ? 0.80f : 1) * (1 + 0.12f * v2);
    V3 er(std::cos(th), std::sin(th), 0), et(-std::sin(th), std::cos(th), 0), up(0, 0, 1); Gajo g; g.a = er * BR[q] + up * (BZ[q] + (q >= 3 ? 1.5f * (i & 1) : 0)); g.b = g.a + (er * std::sin(f1) + up * std::cos(f1)) * (L * 0.5f); g.c = g.b + (er * std::sin(f2) + up * std::cos(f2)) * (L * 0.5f); if (q >= 2) { g.b.z = std::max(g.b.z, 2.2f); g.c.z = std::max(g.c.z, 1.6f); if (q >= 3 && !fr) { g.b.z = std::min(g.b.z, 4.5f); g.c.z = std::min(g.c.z, i == 2 || i == 3 ? 4.8f : 7.0f); } }
    g.sd = q >= 3 && (i == 1 || i == 3 || i == 5) ? -et : et; g.w0 = 5.4f; g.wm = 9.3f; g.w1 = q >= 3 ? 4.2f : 5.2f; g.L = L; g.id = i; g.hueco = i == 0 ? -1.f : (i == 5 ? 1.f : 0); gajo(m, g, RJ[q]); }
  // fuego y vapor
  if (q == 0) { m.group(2); m.use(K.flash); m.ell(V3(0, 0, 44), V3(12, 13, 17)).bumpy(2.0f, 0.14f); for (int i = 0; i < 11; i++) { float a = 2 * PI * i / 11 + 0.3f, L = 25 + 13 * hash1(i + 7); m.cone(V3(4, 0, 46), V3(6 + 6 * hash1(i), std::sin(a) * L, 46 + std::cos(a) * L * 0.95f), 5.0f, 0.4f).k(4); } m.light(V3(26, 0, 46), V3(1, 0.6f, 0.25f), 60, 3.0f);
    static const float N[7][4] = {{-6, -21, 60, 9}, {-8, 20, 63, 10}, {-10, 2, 76, 10}, {-4, 29, 44, 7}, {-4, -29, 42, 7}, {4, -9, 80, 6}, {2, 14, 80, 5.5f}}; for (int i = 0; i < 7; i++) nube(m, V3(N[i][0], N[i][1], N[i][2]), N[i][3], K.vapor, 3 + i * 4); chispas(m, V3(6, 0, 44), X, 30, 24, 46, 1.5f, 77, K.chispa); }
  if (q == 1) { llamas(m, V3(0, 0, 21), 10, 26, 8, 3); static const float N[6][4] = {{-6, -7, 58, 9}, {-6, 9, 66, 9.5f}, {-8, -5, 78, 7.5f}, {-4, 20, 52, 5.5f}, {-4, -21, 48, 5}, {-6, 12, 84, 5}}; for (int i = 0; i < 6; i++) nube(m, V3(N[i][0], N[i][1], N[i][2]), N[i][3], K.vapor, 5 + i * 4); chispas(m, V3(4, 0, 34), V3(0.5f, 0, 1), 18, 14, 38, 1.4f, 41, K.chispa); }
  if (q == 2) { llamas(m, V3(0, 0, 10), 9, 14, 7, 6); static const float N[4][4] = {{-5, 4, 40, 7}, {-6, -4, 52, 6}, {-6, 6, 62, 4.5f}, {-6, 1, 70, 2.8f}}; for (int i = 0; i < 4; i++) nube(m, V3(N[i][0], N[i][1], N[i][2]), N[i][3], i < 2 ? K.vapor : K.humo, 7 + i * 4); chispas(m, V3(4, 0, 14), V3(0.4f, 0, 1), 9, 10, 26, 1.2f, 55, K.chispa); }
  if (q == 3) { llamas(m, V3(2, 0, 3.5f), 8, 6.5f, 6, 9); nube(m, V3(-4, 2, 20), 4.0f, K.humo, 11); nube(m, V3(-4, -2, 28), 3.0f, K.humo, 16); nube(m, V3(-4, 1, 35), 1.9f, K.humo, 4); }
  if (q == 4) { m.group(); m.use(K.rescoldo); m.ell(V3(3, 0, 2.4f), V3(5, 7, 2.4f)).bumpy(0.7f, 0.4f); m.light(V3(8, 0, 6), V3(1, 0.4f, 0.1f), 14, 1.4f); }
  // piernas mientras aguantan; despues quedan las botas
  if (q < 2) { S.hip = 24; S.spine = 36; S.hipW = 8.5f; S.thigh = 12.5f; S.shin = 12; Pose p; p.root = V3(0, 0, q ? -11.f : -4.f); p.footL = V3(q ? -1 : 3, 13, 5); p.footR = V3(q ? -5 : -4, -13, 5); p.kneeL = V3(1, 0.6f, 0); p.kneeR = V3(1, -0.6f, 0); Human h = solve(S, p); piernas(m, h, Bone{rotZ(16), h.anL}, Bone{rotZ(-16), h.anR}); }
  else { Bone bL = q == 2 ? Bone{rotZ(40) * rotX(-38) * rotY(-12), V3(10, 21, 8)} : Bone{rotZ(74) * rotY(-74), V3(7, 20, 5.2f)}, bR = q == 2 ? Bone{rotZ(-30) * rotY(8), V3(6, -18, 5.6f)} : Bone{rotZ(-58), V3(2, -15.5f, 5)}; bota(m, bL); bota(m, bR); m.group(); m.use(K.tela); m.ell(bR(-0.6f, 0, 6.0f), V3(5.2f, 5.2f, 2.2f), bR.r).bumpy(0.9f, 0.3f); m.ell(V3(-6, 27, 2.6f), V3(8, 9, 2.4f), rotZ(20)).bumpy(1.0f, 0.22f); }
  // piezas que vuelan y caen
  static const float CP[5][6] = {{8, 4, 84, -24, 14, 10}, {12, 10, 66, -60, 40, 30}, {18, 13, 26, -20, 40, 60}, {15, 9, 5.8f, -34, -14, 74}, {15, 9, 5.4f, -36, -14, 78}};   // capucha
  { const float* c = CP[q]; Bone h{rotZ(c[4]) * rotY(c[3]) * rotX(c[5]), V3(c[0], c[1], c[2])}; capucha(m, h, false, V3(), q < 3 ? 1 : 0); if (q >= 3) { Bone v{h.r * rotZ(9) * frameZ(V3(1, 0, 0), V3(0, 0, 1)), h(3.4f, 1.7f, -0.2f)}; m.group(); m.use(K.reloj0); m.ell(v(0, 0, 2.9f), V3(3.2f, 3.2f, 1.0f), v.r); } }
  static const float MO[5][5] = {{-2, -37, 60, 52, 14}, {4, -47, 38, 96, 24}, {12, -42, 13, 100, 40}, {8, -33, 5, 0, 0}, {8, -33, 4.8f, 0, 0}};   // mortero: posicion, vuelco y giro
  { const float* c = MO[q]; if (q >= 3) { Bone b; b.r.c = norm(V3(0.62f, -0.78f, 0)); b.r.b = V3(0, 0, 1); b.r.a = cross(b.r.b, b.r.c); b.o = V3(c[0], c[1], c[2]); aplastado(m, b, 0.56f); } else mortero(m, Bone{rotZ(c[4]) * rotX(c[3]), V3(c[0], c[1], c[2])}, q < 2 ? 1.f : (q < 4 ? 0.3f : 0)); }
  static const float CU[5][9] = {{10, 44, 55, 14, 30, 64, 0.2f, 0.7f, 0.6f}, {14, 50, 30, 6, 40, 48, 0.4f, 0.5f, 0.7f}, {18, 44, 11, 2, 30, 22, 0.35f, -0.1f, 0.9f}, {7, 40, 7.4f, -8, 22, 7, 0.42f, -0.1f, 0.9f}, {7, 40, 7.2f, -8, 22, 7, 0.42f, -0.1f, 0.9f}};   // cucharon: cazo, punta del mango, boca
  { const float* c = CU[q]; V3 C(c[0], c[1], c[2]), H(c[3], c[4], c[5]); SEM = q; cucharon(m, H, C, norm(V3(c[6], c[7], c[8])), q < 3 ? 1 : 0, 5); if (q >= 3) { Bone b{frameZ(norm(V3(c[6], c[7], c[8]))), C}; m.group(); m.use(q == 3 ? K.melf : K.melaza); m.ell(b(0, 0, -2), V3(7.4f, 7.4f, 1.6f), b.r).bumpy(0.3f, 0.3f); } }
  static const float VO[5][6] = {{0, -15, 74, 30, 60, 0}, {6, -24, 58, 80, 20, 0}, {24, -8, 24, 40, 60, 0}, {20, -8.5f, 5.0f, 58, -10, 0}, {20, -8.5f, 4.8f, 56, -10, 0}};   // volante
  { const float* c = VO[q]; volante(m, Bone{rotZ(c[4]) * rotY(c[3]), V3(c[0], c[1], c[2])}); }
  static const float PU[5][6] = {{42, 20, 34, -40, 40, 20}, {40, 27, 14, -20, 66, 10}, {25, 11, 7.5f, 12, 46, 0}, {22, 7, 5.0f, 8, 48, 0}, {21, 6.5f, 4.6f, 8, 50, 0}};   // puerta del horno
  { const float* c = PU[q]; Bone b{rotZ(c[3]) * rotY(-c[4]) * rotX(c[5]), V3(c[0], c[1], c[2])}; if (q < 3) puertaH(m, b); }
  if (q >= 3) puertaH(m, Bone{rotZ(6) * rotY(-52), V3(6, 9.0f, 5.6f)});
  // caños de escape, manometro y hombrera
  static const float CA[5][6] = {{-16, 9, 52, -24, 22, 76}, {-14, 14, 34, -16, 38, 50}, {-12, 8, 14, -10, 34, 16}, {-14, -16, 3.4f, -11, 16, 6}, {-14, -16, 3.2f, -11, 16, 5.6f}}; { const float* c = CA[q]; V3 a(c[0], c[1], c[2]), b(c[3], c[4], c[5]), d = norm(b - a); m.group(); m.use(K.hierro); m.cap(a, b, 2.5f); m.use(K.hollin); m.cyl(b, b + d * 6, 2.5f, 3.1f, 0.3f); m.group(); m.use(K.cobre); m.tor(mix(a, b, 0.5f), d, 2.6f, 0.8f); m.tor(b, d, 2.6f, 0.8f); }
  if (q >= 2) { V3 c = q == 2 ? V3(20, -24, 12) : V3(12, -23, 0.4f); M3 r = q == 2 ? rotX(50) : rotY(12) * rotX(8); m.group(); m.use(K.cobre); m.ell(c, V3(7.6f, 7.2f, 6.2f), r); m.box(c - r.c * 9, V3(12, 12, 8.5f), r).sub(); m.group(); m.use(K.laton); corona(m, Bone{r, c + r.c * 0.9f}, 7.4f, 10, 0.8f); manometro(m, Bone{frameZ(norm(V3(0.8f, 0.1f, 0.6f)), V3(0, 0, 1)), q == 2 ? V3(28, 22, 16) : V3(18, 21, 2.4f)}, 2.4f); }
  if (q < 2) remaches(m, 22, 26, 46, q ? 14 : 24, q ? 70 : 84, 90); else remaches(m, 22, 20, 42, q == 2 ? 2 : 0.8f, q == 2 ? 26 : 0.9f, 120);
  if (q >= 1) charco(m, q == 1 ? 17 : (q == 2 ? 28 : (q == 3 ? 38 : 43)), q == 4 ? 0.5f : 1.0f);
}

// como runMain, pero avisa a los materiales desde donde se mira cada foto
static int fotos(int argc, char** argv, Config cf) {
  std::string dir = ".", only, rs; int ss = 3, th = 2;
  for (int i = 1; i < argc; i++) { std::string a = argv[i]; auto nx = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); }; if (a == "--out") dir = nx(); else if (a == "--frames") only = nx(); else if (a == "--rots") rs = nx(); else if (a == "--ss") ss = std::stoi(nx()); else if (a == "--threads") th = std::stoi(nx()); else if (a == "--ppu") cf.ppu = std::stof(nx()); }
  auto has = [](const std::string& l, const std::string& k) { return l.empty() || ("," + l + ",").find("," + k + ",") != std::string::npos; }; if (std::system(("mkdir -p '" + dir + "'").c_str())) return 1;
  FILE* fb = std::fopen((dir + "/" + cf.name + ".raw").c_str(), "wb"); FILE* fj = std::fopen((dir + "/" + cf.name + ".json").c_str(), "w"); if (!fb || !fj) return 1;
  std::fprintf(fj, "{\"name\":\"%s\",\"ppu\":%g,\"shots\":[", cf.name.c_str(), cf.ppu); bool first = true; size_t off = 0;
  for (auto& f : cf.frames) { if (!has(only, f.name)) continue; for (int r = 0; r < f.rots; r++) { if (!has(rs, std::to_string(r))) continue; float a = rad(r * 45.f), e = rad(cf.elev); VIEW = V3(std::cos(a) * std::cos(e), std::sin(a) * std::cos(e), std::sin(e));
    Model m; m.mat(mPlain(V3(0.5f))); build(m, f.name, 0); m.finish(); Shot s; render(cf, m, r, f.rots, ss, th, s); std::fwrite(s.px.data(), 1, s.px.size(), fb);
    std::fprintf(fj, "%s\n{\"frame\":\"%s\",\"rot\":%d,\"rots\":%d,\"w\":%d,\"h\":%d,\"ax\":%.2f,\"ay\":%.2f,\"off\":%zu,\"weak\":[", first ? "" : ",", f.name.c_str(), r, f.rots, s.w, s.h, s.ax, s.ay, off); first = false; off += s.px.size();
    for (size_t k = 0; k < s.wid.size(); k++) std::fprintf(fj, "%s{\"id\":\"%s\",\"x\":%.1f,\"y\":%.1f,\"r\":%.1f,\"vis\":%d}", k ? "," : "", s.wid[k].c_str(), s.wxy[k * 4], s.wxy[k * 4 + 1], s.wxy[k * 4 + 2], (int)s.wxy[k * 4 + 3]); std::fprintf(fj, "]}"); } }
  std::fprintf(fj, "]}\n"); std::fclose(fb); std::fclose(fj); return 0;
}
int main(int c, char** v) { Config cf; cf.name = "calderero"; cf.ppu = 2; for (auto s : {"w0", "w1", "w2", "w3", "a0", "a1", "a2", "p"}) cf.frames.push_back({s, 5}); for (auto s : {"d0", "d1", "d2", "d3", "d4", "d5", "d6"}) cf.frames.push_back({s, 1}); return fotos(c, v, cf); }
