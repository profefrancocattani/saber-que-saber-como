// Capataz del ingenio: altisimo y flaco, guardapolvo de cuero azul noche, sombrero plano,
// cara envuelta en cuero cosido, ojos de luz mala, farol en la cadera y carabina con cajon de bronce.
// q: dither=0.025 contrast=1.12 sat=1.15 sharpen=0.4
#include "../rig.hpp"
using namespace sc;
namespace {
// ---------- herramientas propias ----------
float segm(V3 q, V3 a, V3 b) { V3 pa = q - a, ba = b - a; return len(pa - ba * sat(dot(pa, ba) / std::max(1e-6f, dot(ba, ba)))); }
// distancia con signo a un poligono 2D
float poli(const float (*v)[2], int n, float x, float y) {
  float d = 1e9f, s = 1;
  for (int i = 0, j = n - 1; i < n; j = i++) {
    float ex = v[j][0] - v[i][0], ey = v[j][1] - v[i][1], wx = x - v[i][0], wy = y - v[i][1], t = sat((wx * ex + wy * ey) / (ex * ex + ey * ey)), bx = wx - ex * t, by = wy - ey * t;
    d = std::min(d, bx * bx + by * by); bool c1 = y >= v[i][1], c2 = y < v[j][1], c3 = ex * wy > ey * wx; if ((c1 && c2 && c3) || (!c1 && !c2 && !c3)) s = -s;
  }
  return s * std::sqrt(d);
}
float elip2(float x, float y, float rx, float ry) { float ux = x / rx, uy = y / ry, k0 = std::sqrt(ux * ux + uy * uy), k1 = std::sqrt(ux * ux / (rx * rx) + uy * uy / (ry * ry)); return k1 > 1e-5f ? k0 * (k0 - 1) / k1 : -std::min(rx, ry); }
struct Cano { V3 a, b; float r; };
// Tela: cascara de cuero alrededor de un eje, con pliegues, campana, abertura adelante y tajo atras.
struct Tela {
  V3 A, C, ex, ey, ez; float L = 1; V3 d1, d2;                   // eje de la cintura al ruedo; d1 = panza, d2 = onda en S (locales)
  float f0 = 5, b0 = 5, s0 = 6, f1 = 7, b1 = 8, s1 = 9, pw = 1;  // radios arriba y abajo: frente, espalda, costado
  int n = 12; float a0 = 0.2f, a1 = 1, ph = 0, ir = 0.5f;        // pliegues
  float g0 = 0, g1 = 0, h0 = 0, h1 = 0, ht = 0.3f;               // media abertura adelante y atras
  float th = 0.38f, rag = 0.02f, xmax = 99, piso = -99, pt = 0, kp = 6, zr = -99, arr = 0; V3 corte; std::vector<Cano> piernas;  // xmax: recorte del frente; zr: altura minima; corte: hacia abajo desde la cintura; piernas: empujan la tela
  void eje(V3 a, V3 c, V3 frente) { A = a; C = c; L = len(c - a); ez = corte = norm(c - a); ex = norm(frente - ez * dot(frente, ez)); ey = cross(ex, ez); }
  float ruedo(float an) const { return 1 - rag * (1 + std::sin(an * 5 + ph) * 0.6f + std::sin(an * 11 + 2) * 0.4f) - pt * (0.5f + 0.5f * std::cos(an * 2)); }
  float pliegue(float an, float t) const { float u = an * n * 0.5f + ph + ir * (0.9f * std::sin(an * 2 + 1.3f + ph) + 0.6f * std::sin(an * 3 - 0.7f + t * 1.6f)); float c = std::cos(u); return std::sqrt(c * c + 0.015f) * 2 - 1.05f; }
  float base(V3 q, float& an, float& t, float& x, float& y) const {  // distancia sin espesor y coordenadas de la prenda
    V3 p = q - A; t = dot(p, ez) / L; float tc = sat(t), m1 = 4 * tc * (1 - tc), m2 = std::sin(2 * PI * tc);
    x = dot(p, ex) - d1.x * m1 - d2.x * m2; y = dot(p, ey) - d1.y * m1 - d2.y * m2; float s = pw == 1 ? tc : std::pow(tc, pw);
    float d = elip2(x, y, x > 0 ? mixf(f0, f1, s) : mixf(b0, b1, s), mixf(s0, s1, s));
    for (auto& c : piernas) d = smin(d, segm(q, c.a, c.b) - c.r, kp);
    if (arr > 0) d -= arr * std::sin(q.x * 0.8f + q.y * 0.75f + 1.6f * std::sin(q.z * 0.45f + q.y * 0.28f)); an = std::atan2(y, x); return d - pliegue(an, tc) * mixf(a0, a1, tc) * (0.72f + 0.28f * std::sin(an * 2 + ph * 1.7f));
  }
  float dist(V3 q) const {
    float an, t, x, y, d = base(q, an, t, x, y), tc = sat(t); float s = std::max(std::fabs(d) - th, std::max((t - ruedo(an)) * L, -dot(q - A, corte)));
    if (x > 0) { float g = mixf(g0, g1, tc); if (g > 0) s = std::max(s, g - std::fabs(y)); }
    else if (h1 > 0 && t > ht) s = std::max(s, mixf(h0, h1, (t - ht) / (1 - ht)) - std::fabs(y));
    if (xmax < 90) s = std::max(s, x - xmax); return std::max(s * 0.72f, std::max(piso, zr) - q.z);
  }
  void poner(Model& m) const { Tela c = *this; float R = std::max(std::max(std::max(f0, f1), std::max(b0, b1)), std::max(s0, s1)) + a1 + 2.5f + std::max(len(d1), len(d2)); V3 o = (A + C) * 0.5f; float re = std::sqrt(L * L * 0.25f + R * R); for (auto& k : piernas) re = std::max(re, std::max(len(k.a - o), len(k.b - o)) + k.r + a1 + 2); m.custom(o, re, [c](V3 q) { return c.dist(q); }); }
};
// cuero azul noche, casi negro. p = coordenada pegada a la prenda, filo = 0..1 canto gastado
Surf abrigo(V3 p, float filo) {
  Surf s; float n = fbm(p, 0.17f, 4) * 0.5f + 0.5f, v = std::min(1.f, voronoi(p, 0.5f) * 3.2f), r = sstep(0.42f, 0.78f, fbm(V3(p.x * 0.55f, p.y * 0.55f, p.z * 0.12f) + V3(9, 3, 1), 1, 3) * 0.5f + 0.5f);
  s.col = mix(hex(0x040620), hex(0x0c1541), sat(n * 1.6f - 0.3f)); s.col = mix(s.col, hex(0x20347c), r * 0.30f); s.col = mix(s.col, hex(0x5f7dc6), filo * 0.70f) * (0.86f + 0.14f * v);
  s.bump = 0.06f * v + 0.18f * n; s.spec = 2.6f; s.gloss = 13; s.metal = 1; return s;
}
// cuero marron con brillo tenido, para que no salga gris
MatFn cuero(V3 a, V3 b, float sp = 0.9f) { return [=](const Ctx& c) { Surf s; float v = std::min(1.f, voronoi(c.l, 0.7f) * 3.5f), n = fbm(c.l, 0.3f, 4) * 0.5f + 0.5f; s.col = mix(a, b, sat(n * 1.5f - 0.25f)) * (0.78f + 0.22f * v); s.bump = 0.1f * v + 0.2f * n; s.spec = sp; s.gloss = 16; s.metal = 0.85f; return s; }; }
Bone marco(V3 o, V3 dir, V3 arriba) { Bone g; g.o = o; g.r.a = norm(dir); g.r.b = norm(cross(arriba, g.r.a)); g.r.c = cross(g.r.a, g.r.b); return g; }
// altura del tobillo para que la bota inclinada toque el piso
float altoBota(float pitch) { float s = std::sin(rad(pitch)), c = std::cos(rad(pitch)); return std::max(-1.6f * s + 2.1f * c, 6.6f * s + 2.0f * c); }
// igual que solve(), con un giro del cuerpo entero (para caer de espaldas)
Human armar(const HumanSpec& s, const Pose& p, const M3& caida, bool polosMundo) {
  Human h; h.pelvis = {caida * rotZ(p.yaw) * rotX(-p.side * 0.3f), V3(p.root.x, p.root.y, s.hip + p.root.z)};
  h.chest = {h.pelvis.r * rotZ(p.twist) * rotX(-p.side) * rotY(p.lean), V3()}; h.chest.o = h.pelvis.o + h.chest.r * V3(0, 0, s.spine);
  h.neck = h.chest(0, 0, s.neck * 0.55f); h.head = {h.chest.r * rotY(-p.lean * 0.6f) * rotZ(p.hYaw) * rotY(p.hPitch) * rotX(p.hRoll), V3()}; h.head.o = h.neck + h.head.r * V3(1.2f, 0, s.neck * 0.45f + s.head * 0.6f);
  h.shL = h.chest(0, s.shW, 0); h.shR = h.chest(0, -s.shW, 0); h.hiL = h.pelvis(0, s.hipW, 0); h.hiR = h.pelvis(0, -s.hipW, 0);
  h.haL = p.handL; h.haR = p.handR; h.elL = ik2(h.shL, h.haL, s.uarm, s.farm, p.poleL); h.elR = ik2(h.shR, h.haR, s.uarm, s.farm, p.poleR);
  h.anL = p.footL; h.anR = p.footR; h.knL = ik2(h.hiL, h.anL, s.thigh, s.shin, polosMundo ? p.kneeL : h.pelvis.dir(p.kneeL)); h.knR = ik2(h.hiR, h.anR, s.thigh, s.shin, polosMundo ? p.kneeR : h.pelvis.dir(p.kneeR)); return h;
}
struct Gesto {
  Pose p; M3 caida; bool polosMundo = false; float pasoL = 0, pasoR = 0, giroL = 8, giroR = -8;  // inclinacion y giro de cada bota
  bool manoL = true, manoR = true, enPecho = true, alPecho = false;                      // manos sobre la carabina; carabina en ejes del pecho o del mundo
  V3 gO{8.2f, -3.6f, -11.5f}, gD{0.36f, 0.56f, 0.75f}, gU{0, 0, 1};     // carabina: origen, direccion y arriba
  float palanca = 0, ojo = 1, farol = 1; bool fogon = false, estrella = false, vaina = false;
  V3 cola, panza, onda, ruedo; bool ruedoFijo = false; float abre = 0, vuelo = 0, aplasta = 1;  // faldon
  V3 farolV; bool farolSuelto = false; float farolCae = 0, charco = 0, melaza = 0;
  bool sombSuelto = false; Bone somb;                                   // sombrero fuera de la cabeza
};
}  // namespace

static HumanSpec S;
static void build(Model& m, const std::string& f, float) {
  S.hip = 33; S.spine = 16.5f; S.neck = 8; S.head = 5; S.shW = 7.0f; S.hipW = 3.1f; S.uarm = 12.6f; S.farm = 12; S.thigh = 16.6f; S.shin = 15.6f; S.foot = 6.5f;
  // ---------- materiales ----------
  int COAT = m.mat([](const Ctx& c) { return abrigo(c.l, 0); }), CANTO = m.mat([](const Ctx& c) { return abrigo(c.l, 0.75f); });
  int HAT = m.mat([](const Ctx& c) { float r = std::sqrt(c.l.x * c.l.x + c.l.y * c.l.y); Surf s = abrigo(c.l + V3(40), sstep(10.9f, 11.9f, r) * 0.95f); if (r < 11) s.col = s.col * 0.62f; s.spec = 1.4f; s.gloss = 7; return s; });
  int BOOT = m.mat(cuero(hex(0x34180f), hex(0x7a4a28))), PANT = m.mat(mCloth(hex(0x54463e), hex(0x241a1c), 2.2f, 0.45f)), BELT = m.mat(cuero(hex(0x5a2f18), hex(0xa0683c))), LATIGO = m.mat(cuero(hex(0x4a2614), hex(0xb07844)));
  int CARA = m.mat(cuero(hex(0x26100a), hex(0x4a2614), 0.3f)), TIRA = m.mat(cuero(hex(0x94744a), hex(0xd8b884), 0.45f)), GUANTE = m.mat(cuero(hex(0x6a3c20), hex(0xb07844)));
  int HILO = m.mat(mPlain(hex(0x1c0e0a), 0.02f)), BRONCE = m.mat(mMetal(hex(0xc8962a), hex(0x4a320c), 0.28f, 0.6f, 34)), ACERO = m.mat(mMetal(hex(0x6e655b), hex(0x4a2412), 0.3f, 0.5f, 40)), MADERA = m.mat(mFiber(hex(0x4a2412), hex(0xa86a34), 1.3f, 0.08f, 0.12f, 0.35f));
  int NEGRO = m.mat(mPlain(hex(0x0c0708), 0)), SUELA = m.mat(mPlain(hex(0x1c0e0c), 0.1f));

  // ---------- pose ----------
  Gesto g; Pose& p = g.p; char c0 = f[0]; int n = f.size() > 1 ? f[1] - '0' : 0;
  p.lean = 9; p.hPitch = 2; p.footL = V3(3, 4.2f, 0); p.footR = V3(-3, -4.2f, 0); p.kneeL = V3(1, 0.12f, 0); p.kneeR = V3(1, -0.12f, 0); p.poleL = V3(-0.5f, 1, -0.5f); p.poleR = V3(-0.8f, -0.9f, -0.2f);
  if (c0 == 'w') {
    static const float LX[4] = {10, 1, -10, -1}, PL[4] = {-14, 0, 30, 24}, LZ[4] = {0, 0, 0, 4.2f};
    p.footL.x = LX[n]; g.pasoL = PL[n]; p.footL.z = LZ[n]; int k = (n + 2) & 3; p.footR.x = LX[k]; g.pasoR = PL[k]; p.footR.z = LZ[k];
    float s = n == 0 ? 1.f : (n == 2 ? -1.f : 0.f), l = n == 1 ? 1.f : (n == 3 ? -1.f : 0.f); p.root.z = (n & 1) ? 0.6f : -1.5f; p.root.y = l * 0.9f; p.yaw = -s * 5; p.twist = s * 9; p.side = -l * 2.5f; p.hYaw = -s * 4; p.hRoll = l * 1.5f;
    g.cola = V3((n & 1) ? -2.4f : -0.6f, l * 1.8f, 0); g.onda = V3((n & 1) ? 1.0f : -0.8f, s * 1.1f, 0); g.vuelo = (n & 1) ? 0 : 1; g.farolV = V3(-s * 1.6f, 0.4f + l * 0.5f, 0); g.gO.z += (n & 1) ? 0.4f : -0.3f;
  }
  if (c0 == 'a') {  // apunta, dispara y acciona la palanca
    p.footL = V3(9, 5, 0); p.footR = V3(-8, -7, 0); p.yaw = -24; p.twist = -22; p.lean = 7; p.root.z = -1.8f; p.hYaw = 40; p.hPitch = -1; p.hRoll = -4; g.abre = 1.5f; g.enPecho = false; g.cola = V3(-1, -1, 0); g.vuelo = 1; p.poleL = V3(0.1f, 0.6f, -1); p.poleR = V3(-0.5f, -1, 0.1f);
    if (n == 0) { g.gO = V3(11.5f, -4.2f, 51.3f); g.gD = V3(1, 0.05f, 0.01f); g.ojo = 1.45f; g.farol = 1.3f; g.estrella = true; }
    if (n == 1) { g.gO = V3(8.8f, -4.6f, 52.0f); g.gD = V3(1, 0.05f, 0.12f); g.ojo = 1.25f; g.fogon = true; p.lean = -3; g.cola = V3(-3, -1.5f, 0); g.vuelo = 2; p.hPitch = 3; }
    if (n == 2) { g.gO = V3(11, -4.6f, 44.5f); g.gD = V3(1, 0.22f, 0.42f); g.palanca = 1; g.vaina = true; p.lean = 5; p.hPitch = 3; p.hRoll = -2; }
  }
  if (c0 == 's') {  // esquive: se tira hacia su izquierda y el abrigo queda atras
    p.side = 29; p.lean = 12; p.root = V3(1, 8, -6.5f); p.footL = V3(4, 20, 0); p.footR = V3(-4, -11, 0); g.pasoR = 34; g.giroL = 35; p.kneeL = V3(1, 0.7f, 0); p.kneeR = V3(1, 0.2f, 0); p.hRoll = 27; p.hYaw = -6; p.twist = -8;
    g.cola = V3(-4, -17, 9); g.panza = V3(0, 2.5f, 0); g.onda = V3(1.5f, 1.8f, 0); g.vuelo = 3; g.abre = 4.5f; g.farolV = V3(4, 9.0f, 4.0f); g.ojo = 1.1f;
  }
  if (c0 == 'p') { p.lean = -17; p.side = -9; p.twist = 20; p.root = V3(-2, -1, -4.5f); p.hPitch = -8; p.hRoll = -12; p.hYaw = 8; p.footL = V3(7, 5, 0); p.footR = V3(-9, -6, 0); g.pasoL = -10; g.manoL = false; g.alPecho = true; p.poleL = V3(0.1f, 1, -0.75f); g.gO = V3(6, -7, -9); g.gD = V3(0.55f, -0.35f, 0.75f); g.cola = V3(4, 2, 1); g.vuelo = 2.5f; g.panza = V3(-1.5f, 0, 0); g.farolV = V3(3, 2, 1); g.ojo = 0.8f; }
  if (c0 == 'd') {  // cae de espaldas, girado: la cabeza queda a la derecha de la imagen
    static const float CA[6] = {4, 14, 30, 62, 84, 86}, YA[6] = {-8, -24, -42, -58, -62, -64}, RZ[6] = {-3, -9, -17, -24, -28.4f, -29.0f}, RY[6] = {-1, -2, -4, -6, -8, -8}, OJ[6] = {0.9f, 0.8f, 0.65f, 0.5f, 0, 0};
    g.caida = rotX(-CA[n]); p.yaw = YA[n]; p.root = V3(-1, RY[n], RZ[n]); g.ojo = OJ[n]; g.manoL = g.manoR = false; g.enPecho = false; p.lean = n == 0 ? -14 : (n == 1 ? -8 : 2); p.hPitch = n < 2 ? -8 : 14;
    static const V3 FL[6] = {{7, 3, 0}, {8, -3, 0}, {9, -9, 0}, {9, -17, 0}, {8, -21, 0}, {8, -21.5f, 0}}, FR[6] = {{-7, -6, 0}, {-3, -11, 0}, {-1, -17, 0}, {-3, -21, 0}, {-3, -27, 0}, {-2, -28.5f, 0}}; p.footL = FL[n]; p.footR = FR[n];
    static const float PA[6] = {-6, 0, 0, -20, -58, -66}; g.pasoL = PA[n]; g.pasoR = PA[n] * 0.9f; g.giroL = n < 2 ? -10 : -50; g.giroR = n < 2 ? -20 : -80; p.kneeL = V3(1, 0.5f, 0.2f); p.kneeR = V3(1, -0.4f, 0.2f); if (n >= 4) { g.polosMundo = true; p.kneeL = V3(1, 0, 0.1f); p.kneeR = V3(-0.8f, 0.1f, 0.12f); }
    static const V3 HL[6] = {{8, 20, 52}, {12, 19, 46}, {13, 18, 33}, {13, 14, 14}, {14, 8, 2.2f}, {15, 7, 1.8f}}, HR[6] = {{2, -19, 48}, {-2, -18, 42}, {-6, 4, 40}, {-5, 9, 41}, {3, -1, 10.6f}, {3, -1.5f, 9.6f}}; p.handL = HL[n]; p.handR = HR[n]; p.poleL = V3(0.6f, 0.3f, 0.6f); p.poleR = n >= 4 ? V3(-1, 0.2f, -0.8f) : V3(-0.6f, 0.2f, 0.5f); p.hYaw = n >= 3 ? 36 : 0;
    static const V3 GO[6] = {{9, -18, 44}, {10, -21, 32}, {11, -21, 15}, {13, -12, 2.6f}, {13, -9, 1.6f}, {13, -9, 1.6f}}, GD[6] = {{0.3f, -0.5f, 0.8f}, {0.25f, 0.35f, 0.9f}, {0.1f, 0.9f, 0.45f}, {0.05f, 1, 0.1f}, {0.12f, 1, 0}, {0.12f, 1, 0}}; g.gO = GO[n]; g.gD = GD[n]; g.gU = n < 3 ? V3(0.2f, 0, 1) : V3(1, 0, 0.25f);
    g.vuelo = n < 4 ? 2 : 1; g.cola = n < 3 ? V3(3, -2, 1) : V3(); if (n >= 3) { g.ruedoFijo = true; g.ruedo = n == 3 ? V3(2, -21, 7) : (n == 4 ? V3(2, -24, 3.6f) : V3(2, -24.5f, 2.4f)); g.aplasta = n == 3 ? 0.8f : (n == 4 ? 0.6f : 0.46f); g.abre = -2.4f; }
    if (n >= 1) { static const V3 HO[6] = {{}, {-3, 9, 67}, {8, 3, 55}, {15, -8, 30}, {16, -15, 4.2f}, {16, -16, 1.6f}}; static const float HA[6] = {0, 18, 6, -24, -14, 4}, HB[6] = {0, 10, 34, 52, 16, 3}; g.sombSuelto = true; g.somb = {rotX(-HA[n]) * rotY(HB[n]), HO[n]}; }
    if (n >= 3) { g.farolSuelto = true; g.farolCae = n == 3 ? 40 : 82; g.farolV = n == 3 ? V3(14, 1, 6.5f) : V3(18, 6, 2.2f); g.farol = n == 3 ? 1.35f : (n == 4 ? 1.0f : 0.8f); g.charco = n == 3 ? 0 : (n == 4 ? 1.0f : 0.75f); } g.melaza = n < 3 ? 0 : (n == 3 ? 0.4f : (n == 4 ? 0.85f : 1.0f));
  }
  p.footL.z += altoBota(g.pasoL); p.footR.z += altoBota(g.pasoR); if (c0 == 'd' && n >= 4) { p.footL.z = 3.6f; p.footR.z = 3.2f; }

  // ---------- esqueleto ----------
  Human h = armar(S, p, g.caida, g.polosMundo); Bone arma = g.enPecho ? marco(h.chest(g.gO), h.chest.dir(g.gD), h.chest.dir(V3(0.9f, 0, -0.1f))) : marco(g.gO, g.gD, g.gU);
  if (g.manoR) p.handR = arma(-3.4f, 0, -0.9f);
  if (g.manoL) p.handL = arma(9.5f, 0, -1.0f);
  if (g.alPecho) p.handL = h.chest(6.4f, 2.4f, -2.0f);
  h = armar(S, p, g.caida, g.polosMundo); if (c0 == 'd') for (V3* v : {&h.elL, &h.elR, &h.knL, &h.knR}) v->z = std::max(v->z, 3.0f);
  Bone &ch = h.chest, &pe = h.pelvis, &hd = h.head;

  // ---------- botas y piernas ----------
  for (int s = 0; s < 2; s++) {
    V3 hi = s ? h.hiR : h.hiL, kn = s ? h.knR : h.knL, an = s ? h.anR : h.anL; Bone F{rotZ(p.yaw * 0.6f + (s ? g.giroR : g.giroL)) * rotY(s ? g.pasoR : g.pasoL), an};
    m.group(0.8f); m.use(PANT); m.cone(hi, kn, 3.4f, 2.4f).bumpy(0.3f, 0.3f); m.cone(kn, mix(kn, an, 0.3f), 2.4f, 2.1f).k(1);
    m.group(); m.use(BOOT); m.cone(mix(kn, an, 0.12f), mix(kn, an, 0.72f), 2.7f, 1.9f).disp(0.24f, [](V3 l) { return std::sin(l.z * 1.5f + std::sin(l.x * 1.2f + l.y) * 1.2f); });
    m.cone(mix(kn, an, 0.72f), an, 1.9f, 1.75f).k(0.8f); m.sph(an, 1.95f).k(1); m.ell(F(2.6f, 0, -0.75f), V3(3.9f, 1.75f, 1.4f), F.r).k(1.6f); m.ell(F(5.6f, 0, -1.1f), V3(2.3f, 1.4f, 0.95f), F.r).k(1);
    m.use(SUELA); m.box(F(3.0f, 0, -1.8f), V3(4.5f, 1.45f, 0.26f), F.r, 0.2f); m.cyl(F(-1.1f, 0, -0.8f), F(-1.4f, 0, -2.05f), 1.45f, 1.25f, 0.2f);
    m.group(); m.use(BELT); m.cyl(mix(kn, an, 0.09f), mix(kn, an, 0.2f), 3.0f, 2.9f, 0.3f);
    // espuela con rodaja
    m.group(); m.use(BRONCE); m.tor(F(-0.5f, 0, 0.1f), F.dir(V3(0.35f, 0, 1)), 2.05f, 0.32f); m.cone(F(-2.4f, 0, 0.2f), F(-4.2f, 0, 0.9f), 0.45f, 0.35f); V3 r = F(-4.9f, 0, 1.0f);
    for (int i = 0; i < 4; i++) { float a = i * PI / 4; V3 d = F.dir(V3(std::cos(a), 0, std::sin(a))) * 1.7f; m.cone(r, r + d, 0.42f, 0.2f); m.cone(r, r - d, 0.42f, 0.2f); }
    m.sph(F(0.6f, s ? -1.9f : 1.9f, 0.2f), 0.6f);
  }

  // ---------- faldon del guardapolvo ----------
  Tela fal; V3 rod = (h.knL + h.knR) * 0.5f, ru = g.ruedoFijo ? g.ruedo : V3(mixf(pe.o.x, rod.x, 0.75f), mixf(pe.o.y, rod.y, 0.75f), std::max(3.f, 13.5f + std::min(0.f, p.root.z + 3) * 0.8f)) + g.cola; fal.eje(pe(0, 0, 5), ru, pe.r.a);
  fal.f0 = 4.4f; fal.b0 = 4.5f; fal.s0 = 5.0f; fal.f1 = (6.2f + g.vuelo * 0.7f) * g.aplasta; fal.b1 = (7.8f + g.vuelo) * g.aplasta; fal.s1 = (8.3f + g.vuelo * 0.6f) * (g.aplasta < 1 ? 1.12f : 1); fal.pw = 0.9f; fal.n = 14; fal.a0 = 0.12f; fal.a1 = 1.15f * (0.5f + 0.5f * g.aplasta); fal.ph = 0.4f; fal.d1 = g.panza; fal.d2 = g.onda;
  fal.g0 = 0.15f; fal.g1 = 3.5f + g.abre; fal.h0 = 0.12f; fal.h1 = 1.5f; fal.ht = 0.38f; fal.th = 0.42f; fal.rag = 0.025f; if (c0 == 'd') { fal.piso = 0.15f; fal.arr = n >= 2 ? 0.55f : 0; fal.a1 = std::max(fal.a1, 1.0f); } if (c0 == 's') { fal.corte = -pe.r.c; fal.zr = 10; }
  for (int s = 0; s < 2; s++) { V3 hi = s ? h.hiR : h.hiL, kn = s ? h.knR : h.knL, an = s ? h.anR : h.anL; float rp = c0 == 'd' && n >= 3 ? 2.7f : 3.5f; fal.piernas.push_back({hi, kn, rp}); fal.piernas.push_back({kn, mix(kn, an, 0.4f), rp - 0.4f}); }
  int FAL = m.mat([fal](const Ctx& c) {
    float a, t, x, y, d = fal.base(c.w, a, t, x, y); float tc = sat(t), ru = fal.ruedo(a), filo = sstep(ru - 0.045f, ru - 0.015f, t); if (x > 0) { float e = std::fabs(y) - mixf(fal.g0, fal.g1, tc); filo = std::max(filo, sstep(0.9f, 0.4f, e)); } filo = std::max(filo, sstep(1.3f, 0.5f, c.w.z - fal.zr));
    float cre = sat(fal.pliegue(a, tc) - 0.5f) * (0.25f + 0.75f * tc); Surf s = abrigo(V3(a * 8, 7, t * fal.L), std::max(filo * 0.9f, cre * 0.62f)); float cos = std::fabs(t - ru + 0.085f) * fal.L; if (cos < 0.35f && d > 0) s.col = s.col * (std::sin(a * 60) > 0 ? 2.0f : 0.5f);
    if (d < 0 && filo < 0.5f) { s.col = s.col * 0.4f; s.spec = 0.2f; } return s; });
  m.group(); m.use(FAL); fal.poner(m);
  // botones del faldon: se apoyan sobre la tela
  m.group(); m.use(BRONCE); for (int i = 0; i < 3; i++) { float t = 0.12f + i * 0.17f; V3 q = mix(fal.A, fal.C, t) + fal.ex * 14 + fal.ey * (mixf(fal.g0, fal.g1, t) + 1.5f); for (int k = 0; k < 24; k++) { float d = fal.dist(q); if (d < 0.05f) break; q = q - fal.ex * d; } m.ell(q, V3(0.45f, 0.85f, 0.85f), M3{fal.ex, fal.ey, -fal.ez}); }

  // ---------- torso ----------
  { Bone B = ch; int TOR = m.mat([B](const Ctx& c) { V3 l = B.r.inv(c.w - B.o); Surf s = abrigo(l + V3(3, 11, 5), 0); if (l.x < 0) { float e = std::fabs(l.y + 0.15f); if (e < 0.32f) s.col = s.col * 0.35f; else if (e < 0.95f && std::sin(l.z * 4.2f) > 0) s.col = s.col * 1.8f; } return s; });
    m.group(0.6f); m.use(TOR); m.ell(mix(pe(0, 0, 4), ch(0, 0, -9), 0.5f), V3(4.2f, 4.8f, 6), ch.r); m.ell(ch(0.2f, 0, -5), V3(4.6f, 6.4f, 9.2f), ch.r).k(2.5f); m.cone(ch(0, 1.5f, 1.4f), ch(-0.3f, 7.0f, 0.5f), 2.8f, 2.45f).k(2); m.cone(ch(0, -1.5f, 1.4f), ch(-0.3f, -7.0f, 0.5f), 2.8f, 2.45f).k(2);
    auto pecho = [](float y, float z) { return 0.2f + 4.65f * std::sqrt(std::max(0.14f, 1 - y * y / 44.f - (z + 5) * (z + 5) / 100.f)); };
    auto V = [B, pecho](V3 q) { static const float v[4][2] = {{-0.1f, 5.5f}, {2.7f, 5.5f}, {1.0f, -8.8f}, {-0.1f, -9.4f}}; V3 l = B.r.inv(q - B.o); return std::max(poli(v, 4, std::fabs(l.y), l.z), std::fabs(l.x - pecho(l.y, l.z)) - 2.0f); };
    int PECH = m.mat([B](const Ctx& c) { V3 l = B.r.inv(c.w - B.o); Surf s; float t = std::fabs(std::fmod(l.z * 0.42f + l.y * 0.16f + 20, 1.f) - 0.5f) * 2, k = fbm(l, 0.4f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x24120c), hex(0x4c2c1c), k) * (t > 0.80f ? 0.30f : (t > 0.55f ? 1.4f : 1.f)); s.spec = 0.35f; s.gloss = 10; s.metal = 0.7f; s.bump = 0.1f * k; for (int i = 0; i < 3; i++) { float dz = l.z - 1.2f + i * 3.0f; if (l.y * l.y + dz * dz < 0.42f) { s.col = hex(0xe0b440); s.spec = 0.8f; s.metal = 0.3f; s.bump = 0; } } return s; }); m.custom(ch(4, 0, -2), 9, V).paint(PECH, 0.15f);
    // solapas con muesca
    static const float LA[7][2] = {{1.8f, 4.6f}, {5.0f, 3.0f}, {4.3f, 1.2f}, {6.1f, 0.5f}, {5.4f, -2.4f}, {1.8f, -9.4f}, {0.6f, -9.4f}};
    int SOL = m.mat([B](const Ctx& c) { V3 l = B.r.inv(c.w - B.o); float d = -poli(LA, 7, std::fabs(l.y), l.z); return abrigo(l + V3(20), sstep(0.8f, 0.2f, d)); });
    m.group(); m.use(SOL); m.custom(ch(3.5f, 0, -3), 11, [B, pecho](V3 q) { V3 l = B.r.inv(q - B.o); float d = std::max(poli(LA, 7, std::fabs(l.y), l.z) + 0.25f, 0.f), e = std::max(std::fabs(l.x - pecho(l.y, l.z) - 0.5f) - 0.3f, 0.f); return (std::sqrt(d * d + e * e) - 0.25f) * 0.75f; });
    m.group(); m.use(BRONCE); for (int i = 0; i < 3; i++) { float z = 1.2f - i * 3.0f; m.sph(ch(pecho(0, z) + 0.25f, 0, z), 0.55f); }  // botones del chaleco
    m.group(); m.use(BRONCE); for (int s = -1; s <= 1; s += 2) for (int i = 0; i < 2; i++) { float y = s * (3.5f - i * 0.4f), z = -7.2f - i * 3.0f; m.ell(ch(pecho(y, z) + 0.15f, y, z), V3(0.5f, 0.85f, 0.85f), ch.r); } }
  // cuello levantado y canesu de la espalda
  { Tela cu; cu.eje(ch(-0.5f, 0, 1.4f), ch(-1.3f, 0, 8.2f), ch.dir(V3(1, 0, 0.1f))); cu.f0 = 4.4f; cu.b0 = 3.9f; cu.s0 = 5.4f; cu.f1 = 5.0f; cu.b1 = 4.3f; cu.s1 = 5.3f; cu.n = 2; cu.a0 = cu.a1 = 0.01f; cu.g0 = 2.0f; cu.g1 = 3.9f; cu.th = 0.42f; cu.rag = 0.01f; cu.pt = 0.16f;
    int CU = m.mat([cu](const Ctx& c) { float a, t, x, y, d = cu.base(c.w, a, t, x, y); float e = x > 0 ? std::fabs(y) - mixf(cu.g0, cu.g1, sat(t)) : 9, r = cu.ruedo(a); Surf s = abrigo(V3(a * 5, 50, t * 7), std::max(sstep(r - 0.15f, r - 0.06f, t), sstep(0.8f, 0.3f, e))); if (d < 0) s.col = s.col * 0.55f; return s; }); m.group(1.0f); m.use(CU); cu.poner(m);
    Tela ca; ca.eje(ch(-0.6f, 0, 3.0f), ch(-1.0f, 0, -7.0f), ch.dir(V3(1, 0, 0))); ca.f0 = 3.4f; ca.b0 = 3.3f; ca.s0 = 5.6f; ca.f1 = 5.0f; ca.b1 = 5.6f; ca.s1 = 7.6f; ca.n = 6; ca.a0 = 0.05f; ca.a1 = 0.5f; ca.th = 0.4f; ca.rag = 0.03f; ca.pt = -0.10f; ca.xmax = 0.6f;
    int CA = m.mat([ca](const Ctx& c) { float a, t, x, y; ca.base(c.w, a, t, x, y); float r = ca.ruedo(a); return abrigo(V3(a * 7, 80, t * 10), std::max(sstep(r - 0.12f, r - 0.04f, t), sstep(-0.3f, 0.3f, x)) * 0.85f); }); m.group(); m.use(CA); ca.poner(m); }
  // cinto con rastra de bronce y latigo enrollado
  { Bone B = pe; B.o = pe(0, 0, 5.2f); B.r = pe.r * rotY(4); int CIN = m.mat([B](const Ctx& c) { V3 l = B.r.inv(c.w - B.o); Surf s; float k = fbm(l, 0.35f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x5a2f18), hex(0xa0683c), sat(k * 1.5f - 0.25f)) * (std::fabs(l.z) > 0.85f ? 1.35f : 0.85f); s.spec = 0.8f; s.gloss = 16; s.metal = 0.85f; return s; });
    m.group(); m.use(CIN); m.custom(B.o, 8.5f, [B](V3 q) { V3 l = B.r.inv(q - B.o); return std::max(std::fabs(elip2(l.x, l.y, 4.9f, 5.5f)) - 0.55f, std::fabs(l.z) - 1.25f) * 0.9f; });
    m.group(); m.use(BRONCE); m.box(B(5.4f, 0, 0), V3(0.45f, 1.6f, 1.55f), B.r, 0.3f); m.sph(B(5.8f, 0, 0), 0.75f); for (int s = -1; s <= 1; s += 2) m.ell(B(4.9f, s * 2.8f, 0), V3(0.5f, 0.85f, 0.95f), B.r * rotZ(s * 25));
    m.group(); m.use(LATIGO); V3 lo = pe(-0.6f, -7.0f, 0.6f); for (int i = 0; i < 3; i++) m.tor(lo + pe.dir(V3(0, -0.45f * i, -0.3f * i)), pe.dir(V3(0.25f * (i - 1), 1, 0.12f * (i - 1))), 2.9f - 0.25f * i, 0.5f); m.cone(lo + pe.dir(V3(0.5f, -0.4f, 3.2f)), lo + pe.dir(V3(-0.8f, -0.8f, -5.5f)), 0.7f, 0.5f); }

  // ---------- brazos ----------
  for (int s = 0; s < 2; s++) {
    bool toma = s ? g.manoR : g.manoL; V3 sh = s ? h.shR : h.shL, el = s ? h.elR : h.elL, ha = s ? h.haR : h.haL, d = norm(ha - el), wr = ha - d * 1.6f, sd = norm(cross(d, V3(0.1f, 0, 1))); auto arruga = [](V3 l) { return std::sin(l.z * 1.25f + std::sin(l.x * 0.9f + l.y * 0.7f) * 1.6f); };
    m.group(0.6f); m.use(COAT); m.sph(sh + ch.dir(V3(0, 0, 0.3f)), 2.75f); m.cone(sh, el, 2.45f, 1.85f).k(1.2f).disp(0.24f, arruga); m.cone(el, mix(el, wr, 0.86f), 1.95f, 1.6f).k(0.8f).disp(0.2f, arruga);
    m.group(); m.use(CANTO); m.cyl(mix(el, wr, 0.64f), mix(el, wr, 0.98f), 1.95f, 2.4f, 0.35f); m.use(BRONCE); m.sph(mix(el, wr, 0.8f) + sd * (s ? 2.2f : -2.2f), 0.6f);
    m.group(0.4f); m.use(GUANTE); m.cone(wr, ha, 1.35f, 1.45f);
    if (toma) { float x0 = s ? -3.4f : 9.5f; for (int i = 0; i < 4; i++) { float x = x0 - 1.6f + i * 1.1f; m.bez(arma(x, 1.35f, -1.1f), arma(x + 0.2f, -0.2f, -2.6f), arma(x + 0.2f, -1.45f, 0.35f), 0.62f, 0.5f).k(0.25f); } m.bez(arma(x0 - 0.6f, 1.2f, -0.9f), arma(x0 + 0.8f, 1.9f, 0.4f), arma(x0 + 2.0f, 1.0f, 1.2f), 0.65f, 0.5f).k(0.25f); }
    else for (int i = 0; i < 5; i++) { V3 ab = c0 == 'd' && n >= 3 ? sd : norm(cross(d, ch.r.a)), v = norm(d + ab * ((i - 2) * 0.34f)); m.bez(ha, ha + v * 2.6f, ha + v * (i == 0 || i == 4 ? 3.4f : 4.4f) - V3(0, 0, std::min(0.9f, ha.z - 1)), 0.62f, 0.4f).k(0.3f); }
  }

  // ---------- carabina ----------
  { Bone& a = arma; m.group(); m.use(BRONCE); m.box(a(0, 0, 0.5f), V3(3.9f, 1.0f, 1.7f), a.r, 0.35f); m.tor(a(0.4f, 1.0f, 0.6f), a.r.b, 0.95f, 0.28f); m.tor(a(0.4f, -1.0f, 0.6f), a.r.b, 0.95f, 0.28f); for (int i = 0; i < 4; i++) m.sph(a(i & 1 ? 3.1f : -3.0f, i & 2 ? 1.0f : -1.0f, 0.6f), 0.38f); m.use(NEGRO); m.sph(a(0.4f, 1.0f, 0.6f), 0.7f).sub().mat_(NEGRO);
    m.group(); m.use(MADERA); m.cone(a(-3.6f, 0, 0.2f), a(-7.2f, 0, -0.9f), 1.05f, 1.15f); m.box(a(-10.2f, 0, -1.7f), V3(3.3f, 0.85f, 1.7f), a.r * rotY(-12), 0.6f).k(1.5f); m.box(a(8.4f, 0, 0.4f), V3(4.4f, 1.0f, 1.25f), a.r, 0.6f); m.use(BRONCE); m.box(a(-13.4f, 0, -2.4f), V3(0.4f, 0.95f, 2.0f), a.r * rotY(-12), 0.25f);
    m.group(); m.use(ACERO); m.cyl(a(3.5f, 0, 1.2f), a(28.5f, 0, 1.2f), 0.72f); m.cyl(a(12, 0, -0.2f), a(23.0f, 0, -0.2f), 0.55f); m.cone(a(27, 0, 1.6f), a(27.2f, 0, 3.0f), 0.4f, 0.28f); m.cyl(a(27.6f, 0, 1.2f), a(29.6f, 0, 1.2f), 0.95f, 1.1f); m.use(NEGRO); m.cyl(a(28.6f, 0, 1.2f), a(30, 0, 1.2f), 0.5f).sub().mat_(NEGRO);
    m.group(); m.use(BRONCE); for (int i = 0; i < 5; i++) m.tor(a(14.6f + i * 1.15f, 0, 1.2f), a.r.a, 0.95f, 0.36f); m.box(a(23.2f, 0, 0.6f), V3(0.45f, 0.85f, 1.4f), a.r, 0.2f);  // serpentin de cobre y abrazadera
    Bone pal = a.at(V3(2.2f, 0, -1.2f)).rot(rotY(g.palanca * 55)); m.group(); m.use(ACERO); m.bez(pal(0, 0, 0), pal(-1.6f, 0, -1.6f), pal(-3.2f, 0, -1.5f), 0.4f, 0.4f); m.bez(pal(-3.2f, 0, -1.5f), pal(-8.5f, 0, -2.9f), pal(-7.0f, 0, -0.2f), 0.42f, 0.42f);
    if (g.vaina) { m.group(); m.use(BRONCE); m.cyl(a(-1.5f, -1.5f, 6.0f), a(0.4f, -2.8f, 7.6f), 0.62f); } }

  // ---------- farol de luz mala en la cadera izquierda ----------
  V3 fc = g.farolSuelto ? g.farolV : pe(1.2f, 10.6f, -4.6f) + g.farolV;
  { M3 FR = g.farolSuelto ? rotX(-g.farolCae) : M3(); auto L = [&](float x, float y, float z) { return fc + FR * V3(x, y, z); }; int VID = m.mat(mEmber(hex(0x22c49a), hex(0xd8ffe4), 0.7f, 1.25f * g.farol)); m.group(); m.use(BRONCE); if (!g.farolSuelto) m.chain(pe(0.8f, 5.6f, 4.6f), L(0, 0, 4.4f), 0.2f, 1.5f, 0.3f); m.tor(L(0, 0, 3.7f), FR * V3(1, 0, 0), 0.9f, 0.3f);
    m.cone(L(0, 0, 1.9f), L(0, 0, 3.0f), 2.1f, 0.7f); m.cyl(L(0, 0, -2.9f), L(0, 0, -1.9f), 2.0f, 1.8f, 0.25f); for (int i = 0; i < 4; i++) { float a = rad(45 + i * 90.f), x = std::cos(a) * 1.85f, y = std::sin(a) * 1.85f; m.cap(L(x, y, -2), L(x, y, 2), 0.28f); }
    m.group(); m.use(VID); m.ell(fc, V3(1.55f, 1.55f, 2.0f), FR); m.light(fc, V3(0.08f, 0.80f, 0.80f), 13, 1.5f * g.farol);
    if (g.charco > 0) { m.ell(V3(fc.x + 1.5f, fc.y + 3.2f, 0.3f), V3(2.4f, 3.4f, 0.45f) * g.charco).bumpy(0.5f, 0.6f); m.ell(V3(fc.x + 2.4f, fc.y - 3.4f, 0.25f), V3(1.1f, 1.5f, 0.35f) * g.charco); } }

  // ---------- cabeza ----------
  { Bone B = hd; m.group(0.4f); m.use(CARA); m.cone(h.neck - ch.dir(V3(0.6f, 0, 3.5f)), hd(-0.6f, 0, -2.5f), 2.4f, 2.2f); m.ell(hd(0, 0, 0.3f), V3(4.1f, 3.4f, 4.9f), hd.r).k(1.2f); m.ell(hd(1.3f, 0, -3.1f), V3(2.8f, 2.4f, 2.7f), hd.r).k(1.6f);
    // tiras de cuero que envuelven la cara, y una costura en diagonal donde iria la boca
    m.use(TIRA); m.custom(hd(0, 0, 0), 6.4f, [B](V3 q) { V3 l = B.r.inv(q - B.o); float a = len(V3(l.x / 4.25f, l.y / 3.55f, (l.z - 0.3f) / 5.05f)), b = len(V3((l.x - 1.3f) / 2.95f, l.y / 2.55f, (l.z + 3.1f) / 2.85f)), e = std::min((a - 1) * 3.7f, (b - 1) * 2.7f);
      static const float T[5][5] = {{0.18f, 0.20f, 1, 3.5f, 0.80f}, {0.10f, -0.42f, 1, -1.20f, 0.54f}, {0.10f, 0.45f, 1, -2.85f, 0.56f}, {0.10f, -0.40f, 1, -4.60f, 0.62f}, {-0.1f, 1, 0.55f, 0.2f, 0.7f}}; float d = 1e9f; for (int i = 0; i < 5; i++) { if (i == 4 && l.x > 1.0f) continue; V3 nn = norm(V3(T[i][0], T[i][1], T[i][2])); d = std::min(d, std::fabs(dot(l, nn) - T[i][3]) - T[i][4]); } d = std::min(d, 4.35f - l.z); return std::max(std::fabs(e) - 0.34f, d) * 0.8f; });
    m.use(NEGRO); for (int s = -1; s <= 1; s += 2) m.ell(hd(4.1f, s * 1.65f, 0.75f), V3(1.7f, 1.42f, 1.42f), hd.r).sub(0.25f).mat_(NEGRO);
    m.cone(hd(4.0f, -1.7f, -1.3f), hd(3.7f, 1.5f, -5.2f), 0.5f, 0.45f).paint(NEGRO, 0.12f);  // costura en diagonal
    m.group(); m.use(HILO); for (int i = 0; i < 3; i++) { float k = i / 2.f, y = mixf(-1.1f, 1.0f, k), z = mixf(-2.1f, -4.6f, k), x = 4.35f - std::fabs(y) * 0.32f - k * 0.42f; m.cone(hd(x, y - 0.9f, z - 0.72f), hd(x, y + 0.9f, z + 0.72f), 0.27f, 0.27f); }
    if (g.ojo > 0) { int OJO = m.mat(mEmber(hex(g.ojo > 1.1f ? 0x9cf8cc : 0x50e0ac), hex(0xf6fff4), 0.9f, 1.3f * std::max(0.8f, g.ojo))); m.group(); m.use(OJO); for (int s = -1; s <= 1; s += 2) { V3 o = hd(3.45f, s * 1.65f, 0.75f); m.sph(o, 1.0f * std::sqrt(g.ojo)); if (g.estrella) { V3 e = hd(4.6f, s * 1.65f, 0.75f); m.cone(e, e + hd.dir(V3(0, s * 3.8f, 0.2f)), 0.55f, 0.18f); m.cone(e, e + hd.dir(V3(0, 0, 2.4f)), 0.42f, 0.18f); m.cone(e, e - hd.dir(V3(0, 0, 2.4f)), 0.42f, 0.18f); } } m.light(hd(6.5f, 0, 0.9f), V3(0.08f, 0.80f, 0.75f), 6.5f, 0.8f * g.ojo); }
    if (c0 != 'd' || n < 2) m.light(hd(8.0f, 0, -2.0f), V3(1.0f, 0.86f, 0.70f), 8.5f, 3.0f); }

  // ---------- sombrero ----------
  { Bone t = g.sombSuelto ? g.somb : hd.at(V3(-0.5f, 0, 4.4f)).rot(rotY(-4)); m.group(); m.use(HAT); m.custom(t(0, 0, 0), 13.6f, [t](V3 q) { V3 l = t.r.inv(q - t.o); float r = std::sqrt(l.x * l.x + l.y * l.y), a = std::atan2(l.y, l.x), z = 0.35f * std::cos(2 * a) * (r / 12) * (r / 12) - 0.004f * r * r, R = 12.0f + 0.25f * std::sin(a * 5 + 1); float mu = std::fabs(a + 0.95f); if (mu < 0.2f) R -= 1.8f * (1 - mu / 0.2f); return std::max(std::fabs(l.z - z) - 0.42f, r - R) * 0.8f; });
    m.cyl(t(0, 0, -0.4f), t(-0.2f, 0, 5.6f), 5.0f, 4.7f, 0.9f).k(0.8f); m.ell(t(0, 0, 6.2f), V3(3.4f, 1.5f, 1.2f), t.r).sub(0.8f); m.group(); m.use(BELT); m.cyl(t(0, 0, 0.5f), t(0, 0, 1.9f), 5.2f, 5.15f, 0.2f); m.use(BRONCE); m.box(t(0.3f, 5.15f, 1.2f), V3(1.0f, 0.4f, 0.95f), t.r, 0.2f); }

  // ---------- fogonazo ----------
  if (g.fogon) { V3 b = arma(31, 0, 1.2f), ej = arma.r.a; int FU = m.mat([b, ej](const Ctx& c) { Surf s; V3 q = c.w - b; float x = dot(q, ej), r = len(q - ej * x) + std::max(0.f, x - 5) * 0.6f; s.col = mix(hex(0xfffbdc), hex(0xff8a18), sat(r / 6.5f)); s.emit = 1.5f; return s; }); m.group(); m.use(FU); m.ell(b + arma.dir(V3(1.5f, 0, 0)), V3(4.2f, 2.4f, 2.4f), arma.r).bumpy(0.4f, 0.5f); for (int i = 0; i < 7; i++) { float a = i * 2 * PI / 7 + 0.4f, l = 5.2f + 2.4f * hash1(i + 5); m.cone(b, b + arma.dir(V3(2.2f, std::cos(a) * l, std::sin(a) * l)), 1.3f, 0.25f).k(0.6f); } m.cone(b, b + arma.dir(V3(9, 0, 0)), 2, 0.4f).k(0.8f); m.light(b + V3(2, 0, 2), V3(1, 0.55f, 0.16f), 42, 2.4f); }
  // charco de melaza
  if (g.melaza > 0) { int MEL = m.mat([](const Ctx& c) { Surf s; s.col = mix(hex(0x1c0a06), hex(0x5c280c), sat(fbm(c.w, 0.2f, 3) + 0.4f)); s.spec = 1.6f; s.gloss = 40; s.metal = 0.3f; return s; }); m.group(); m.use(MEL); float k = g.melaza; m.ell(V3(5, 6, 0.2f), V3(9, 15, 0.7f) * k).bumpy(0.35f, 0.3f); m.ell(V3(9, -5, 0.2f), V3(6, 9, 0.6f) * k).k(2).bumpy(0.35f, 0.3f); }

  m.weakPoint("cabeza", hd(0, 0, 0), 5.0f); m.weakPoint("farol", fc, 3.5f);
}
int main(int c, char** v) { Config cf; cf.name = "capataz"; cf.ppu = 2; for (auto s : {"w0", "w1", "w2", "w3", "a0", "a1", "a2", "s0", "p"}) cf.frames.push_back({s, 5}); for (auto s : {"d0", "d1", "d2", "d3", "d4", "d5"}) cf.frames.push_back({s, 1}); return runMain(c, v, cf, build); }
