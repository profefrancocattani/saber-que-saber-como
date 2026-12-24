// manos.hpp: lo que comparten las seis armas en primera persona.
// Camara comun, manos curtidas con vendas y camisa arremangada, agarre automatico,
// materiales gastados de taller y fogonazos. Escala: 1 unidad = 1 centimetro.
#pragma once
#include <memory>
#include "../rig.hpp"
namespace sc {

// ---------- camara comun ----------
constexpr float V_FOV = 56;
inline float fpx() { return 165.f / std::tan(rad(V_FOV * 0.5f)); }
// punto del mundo que cae en el pixel (px, py) del lienzo a distancia x
inline V3 enPixel(float px, float py, float x) { float k = x / fpx(); return V3(x, (220 - px) * k, (165 - py) * k); }
inline Config camaraArma(const char* nombre, std::vector<std::string> cuadros) {
  Config cf; cf.name = nombre; cf.persp = true; cf.w = 440; cf.h = 330; cf.eye = V3(0, 0, 0); cf.look = V3(1, 0, 0); cf.fov = V_FOV; cf.far = 170;
  cf.normEps = 0.05f; cf.stepK = 0.78f; cf.rim = 0.7f; cf.rimCol = V3(0.44f, 0.46f, 0.78f);
  for (auto& s : cuadros) cf.frames.push_back({s, 1});
  return cf;
}

// ---------- desgaste: usa la forma misma para saber donde se pule y donde junta mugre ----------
inline float filo(const Model& m, V3 w, V3 n, float h) { return sat((m.dist(w - n * h) + h) / h); }      // 0 en lo plano, 1 en la arista
inline float rincon(const Model& m, V3 w, V3 n, float h) { return sat(1 - m.dist(w + n * h) / h); }       // 0 al aire, 1 en el rincon
using Alto = std::function<float(V3)>;  // grabado: posicion local -> 0 (hundido) .. 1 (liso)

// metal de taller: base manchada, aristas pulidas, pavon oscuro por zonas y oxido o verdin en los rincones.
// b = hueso del arma, asi la textura no resbala entre cuadros
struct Metal { V3 base, pulido, sucio, rinc; float pat = 0.35f, gloss = 45, esc = 1, hondo = 0.05f, espejo = 1; };
inline MatFn mTaller(const Model& m, Bone b, Metal q, Alto grab = nullptr) {
  return [=, &m](const Ctx& c) {
    V3 l = b.r.inv(c.w - b.o); Surf s; float n = fbm(l, 0.42f * q.esc, 4) * 0.5f + 0.5f, g = fbm(l + V3(9, 4, 2), 1.7f * q.esc, 3) * 0.5f + 0.5f;
    float e = filo(m, c.w, c.n, 0.24f), h = rincon(m, c.w, c.n, 0.8f), hh = grab ? grab(l) : 1.f;
    float p = sstep(1 - q.pat - 0.16f, 1 - q.pat + 0.16f, n * 0.7f + g * 0.3f) * (1 - 0.8f * e), v = sstep(0.30f, 0.75f, h + 0.45f * (g - 0.5f)) * (1 - e);
    s.col = q.base * (0.70f + 0.55f * n); s.col = mix(s.col, q.sucio * (0.6f + 0.8f * g), 0.85f * p); s.col = mix(s.col, q.pulido, sat(e * 1.1f) * (0.45f + 0.55f * g)); s.col = mix(s.col, q.rinc * (0.6f + 0.8f * g), 0.8f * v);
    s.col = s.col * (1 - 0.35f * h) * mixf(0.30f, 1.f, hh);
    s.metal = q.espejo * (1 - 0.75f * p) * (1 - v) * mixf(0.3f, 1.f, hh); s.spec = mixf(0.95f, 0.18f, sat(p + v)) * mixf(0.3f, 1.f, hh); s.gloss = mixf(q.gloss, 9, sat(p + v)); s.bump = q.hondo * hh + 0.04f * g * p; return s; };
}
// las aleaciones del ingenio
inline Metal mtHierro() { return {hex(0x3c404c), hex(0xb4bcc4), hex(0x2a2024), hex(0x6a2c12), 0.36f, 42, 1, 0.05f, 0.9f}; }
inline Metal mtPavon() { return {hex(0x23263a), hex(0x8e98a8), hex(0x2a1a1a), hex(0x4a2012), 0.24f, 60, 1, 0.05f, 0.85f}; }
inline Metal mtBronce() { return {hex(0x8a5c1a), hex(0xffd878), hex(0x3a2210), hex(0x2a6656), 0.40f, 38, 1, 0.07f, 0.9f}; }
inline Metal mtCobre() { return {hex(0x9a4a28), hex(0xffb080), hex(0x40180e), hex(0x2c7466), 0.38f, 40, 1, 0.07f, 0.9f}; }
// madera aceitada con veta a lo largo del eje x del hueso
inline MatFn mMadera(const Model& m, Bone b, V3 osc, V3 cla, float veta = 1.5f, float brillo = 0.32f) {
  return [=, &m](const Ctx& c) {
    V3 l = b.r.inv(c.w - b.o); Surf s; float w = fbm(V3(l.x * 0.10f, l.y * 0.5f, l.z * 0.5f), 1, 3) * 1.4f;
    float r = ridge(V3(l.x * 0.13f, l.y * veta + w, l.z * veta - w), 1, 3) * 0.5f + 0.5f, n = fbm(l, 0.3f, 3) * 0.5f + 0.5f;
    float e = filo(m, c.w, c.n, 0.3f), h = rincon(m, c.w, c.n, 0.8f);
    s.col = mix(osc, cla, sat(r * 1.25f - 0.25f + (n - 0.5f) * 0.9f)); s.col = mix(s.col, cla * 1.35f, 0.55f * e) * (1 - 0.5f * h);
    s.bump = 0.09f * r; s.spec = brillo; s.gloss = 22; return s; };
}
// parametro 0..1 del punto mas cercano de una curva (el de la herramienta va de a saltos y corta los dibujos)
inline float enCurva(V3 a, V3 b, V3 c, V3 q) { float bt = 0, bd = 1e9; for (int i = 0; i <= 16; i++) { V3 e = q - bezp(a, b, c, i / 16.f); float d = dot(e, e); if (d < bd) { bd = d; bt = i / 16.f; } } float st = 1 / 32.f; for (int i = 0; i < 7; i++) { for (float t : {sat(bt - st), sat(bt + st)}) { V3 e = q - bezp(a, b, c, t); float d = dot(e, e); if (d < bd) { bd = d; bt = t; } } st *= 0.5f; } return bt; }
inline float largoCurva(V3 a, V3 b, V3 c) { float L = 0; V3 p = a; for (int i = 1; i <= 16; i++) { V3 q = bezp(a, b, c, i / 16.f); L += len(q - p); p = q; } return L; }
// manguera de lona engomada con espiral de alambre
inline MatFn mManguera(V3 a, V3 b, V3 c, float paso = 1.35f) {
  float L = largoCurva(a, b, c);
  return [=](const Ctx& x) { Surf s; float t = enCurva(a, b, c, x.w) * L, k = std::sin(t * 2 * PI / paso) * 0.5f + 0.5f, n = fbm(x.w - a, 0.45f, 3) * 0.5f + 0.5f; s.col = mix(hex(0x1c161c), mix(hex(0x5e4a3a), hex(0x8a745a), n), sat(k * 1.5f - 0.15f)); s.bump = 0.28f * k; s.spec = 0.22f; s.gloss = 14; return s; };
}
// cuero sobado: pliegues largos, bordes claros, costuras aparte
inline MatFn mCuero(const Model& m, Bone b, V3 osc, V3 cla, float brillo = 0.22f) {
  return [=, &m](const Ctx& c) { V3 l = b.r.inv(c.w - b.o); Surf s; float n = fbm(l, 0.35f, 4) * 0.5f + 0.5f, r = ridge(l + V3(4, 1, 7), 0.45f, 2) * 0.5f + 0.5f, g = noise(l, 2.6f); float e = filo(m, c.w, c.n, 0.3f), h = rincon(m, c.w, c.n, 0.8f);
    s.col = mix(osc, cla, sat(n * 1.5f - 0.3f + 0.10f * g + 0.4f * e)) * (1 - 0.35f * sat(r * 2.2f - 1.3f)) * (1 - 0.5f * h); s.bump = 0.10f * r + 0.03f * g; s.spec = brillo; s.gloss = 16; return s; };
}

// ---------- la mano ----------
// Espacio de la palma (mano derecha): origen en la muneca, +x hacia los nudillos, +y hacia el pulgar, +z el dorso.
// La izquierda es el espejo en y. Dedos: 0 indice, 1 mayor, 2 anular, 3 menique, 4 pulgar.
static const float NUD[4][3] = {{9.0f, 3.15f, 0.10f}, {9.6f, 1.02f, 0.42f}, {9.1f, -1.15f, 0.26f}, {8.1f, -3.12f, -0.22f}};
static const float LARGO[4][3] = {{4.7f, 2.9f, 2.1f}, {5.1f, 3.2f, 2.2f}, {4.8f, 3.0f, 2.2f}, {3.8f, 2.2f, 1.9f}};
static const float GROSOR[4][4] = {{1.14f, 1.02f, 0.92f, 0.76f}, {1.16f, 1.05f, 0.94f, 0.78f}, {1.10f, 1.00f, 0.90f, 0.75f}, {0.98f, 0.88f, 0.80f, 0.66f}};
struct Mano {
  bool izq = false; Bone p; float s = 1;  // s = -1 en la izquierda
  V3 art[5][4], lomo[5][3];               // articulaciones y normal del dorso de cada falange (pulgar: base, nudillo, medio, punta)
  V3 codo, u, lat, dor; Bone fb;          // antebrazo: u = hacia el codo; fb tiene z = u, x = dorso
  V3 P(float x, float y, float z) const { return p(x, s * y, z); }
  V3 D(float x, float y, float z) const { return p.dir(V3(x, s * y, z)); }
  V3 L(V3 w) const { V3 l = p.r.inv(w - p.o); l.y *= s; return l; }  // mundo -> palma, ya espejado
};
struct Agarre {
  V3 centro, eje, dorso;          // punto del mango bajo la palma, eje hacia el lado del pulgar, normal del dorso
  float avance = 0, corre = 0;    // corre la palma hacia los nudillos / hacia el pulgar
  float aprieta = 0;              // separa (+) o hunde (-) la palma
  float abre[4] = {5, 1.5f, -2, -7}; float maxA[3] = {92, 108, 78}, minA[3] = {-12, 6, 6};
  bool fijo[4] = {false, false, false, false}; V3 meta[4];   // dedos que van a un punto (gatillo)
  V3 pulDir = V3(0.70f, 0.60f, -0.40f), pulPunta, pulPolo = V3(0, 0.8f, 0.6f);  // direccion del metacarpo y polo en la palma, punta en el mundo
  V3 codo;
};
inline void cerrarAntebrazo(Mano& h, V3 codo) {
  h.codo = codo; h.u = norm(codo - h.p.o); V3 dz = h.p.r.c - h.u * dot(h.p.r.c, h.u); if (len(dz) < 0.2f) dz = h.p.r.a; h.dor = norm(dz); h.lat = norm(cross(h.u, h.dor)); if (dot(h.lat, h.D(0, 1, 0)) < 0) h.lat = -h.lat;
  h.fb.o = h.p.o; h.fb.r = frameZ(h.u, h.dor);
}
// cierra la mano sobre el objeto obj: cada falange gira hasta tocarlo
inline Mano agarrar(bool izq, const Agarre& g, const std::function<float(V3)>& obj) {
  Mano h; h.izq = izq; h.s = izq ? -1.f : 1.f; V3 c = norm(g.dorso), b = g.eje * h.s; b = norm(b - c * dot(b, c)); h.p.r.a = cross(b, c); h.p.r.b = b; h.p.r.c = c;
  float d = 0; for (int i = 0; i < 400; i++) { if (obj(g.centro + c * d) >= 1.42f) break; d += 0.04f; }  // la palma apoya en el mango
  h.p.o = g.centro + c * (d + g.aprieta) - h.p.r.a * (6.3f - g.avance) + g.eje * g.corre;
  for (int i = 0; i < 4; i++) {
    V3 K = h.P(NUD[i][0], NUD[i][1], NUD[i][2]); h.art[i][0] = K;
    auto dirDe = [&](float ab, float th) { return h.D(std::cos(rad(th)) * std::cos(rad(ab)), std::cos(rad(th)) * std::sin(rad(ab)), -std::sin(rad(th))); };
    auto lomoDe = [&](float ab, float th) { return h.D(std::sin(rad(th)) * std::cos(rad(ab)), std::sin(rad(th)) * std::sin(rad(ab)), std::cos(rad(th))); };
    float ab = g.abre[i], an[3];
    if (g.fijo[i]) {  // busca los angulos que llevan la yema al punto pedido
      float mejor = 1e9; for (float q = -24; q <= 24; q += 2) for (float a1 = -20; a1 <= 95; a1 += 2.5f) for (float a2 = 4; a2 <= 110; a2 += 3) { V3 t = K + dirDe(q, a1) * LARGO[i][0]; t += dirDe(q, a1 + a2) * LARGO[i][1]; t += dirDe(q, a1 + a2 * 1.6f) * LARGO[i][2]; float e = len(t - g.meta[i]) + 0.004f * std::fabs(q); if (e < mejor) { mejor = e; ab = q; an[0] = a1; an[1] = a2; an[2] = a2 * 0.6f; } }
      float th = 0; V3 J = K; for (int j = 0; j < 3; j++) { th += an[j]; h.lomo[i][j] = lomoDe(ab, th); J += dirDe(ab, th) * LARGO[i][j]; h.art[i][j + 1] = J; }
      continue;
    }
    float th = 0; V3 J = K;
    for (int j = 0; j < 3; j++) {
      float r0 = GROSOR[i][j], r1 = GROSOR[i][j + 1], best = g.maxA[j]; bool toco = false;
      for (float a = g.minA[j]; a <= g.maxA[j]; a += 1.5f) { V3 dr = dirDe(ab, th + a); float md = 1e9; for (float t : {0.45f, 0.7f, 1.0f}) md = std::min(md, obj(J + dr * (LARGO[i][j] * t)) - mixf(r0, r1, t) * 0.94f); if (md < 0) { best = a; toco = true; break; } }
      if (!toco) best = std::min(g.maxA[j], j == 0 ? 60.f : 55.f);
      th += best; h.lomo[i][j] = lomoDe(ab, th); J += dirDe(ab, th) * LARGO[i][j]; h.art[i][j + 1] = J;
    }
  }
  // pulgar
  h.art[4][0] = h.P(1.8f, 2.2f, -0.9f); V3 md = norm(g.pulDir); h.art[4][1] = h.art[4][0] + h.D(md.x, md.y, md.z) * 4.6f; V3 t = g.pulPunta, polo = h.D(g.pulPolo.x, g.pulPolo.y, g.pulPolo.z);
  h.art[4][2] = ik2(h.art[4][1], t, 3.5f, 2.9f, polo); h.art[4][3] = t; h.lomo[4][0] = norm(polo);
  for (int j = 1; j < 3; j++) { V3 dd = norm(h.art[4][j + 1] - h.art[4][j]); h.lomo[4][j] = norm(polo - dd * dot(polo, dd)); }
  cerrarAntebrazo(h, g.codo); return h;
}

// ---------- materiales de la mano ----------
inline MatFn mPiel(const Model& m, const Mano& h) {
  Mano k = h;
  return [k, &m](const Ctx& c) {
    V3 l = k.L(c.w); Surf s; float n = fbm(l, 0.42f, 4) * 0.5f + 0.5f, g = fbm(l + V3(3, 7, 1), 1.7f, 3) * 0.5f + 0.5f;
    s.col = mix(hex(0x74452f), hex(0xa86c48), sat((n - 0.5f) * 1.7f + 0.5f)); s.bump = 0.05f * g;
    float roj = 0, pli = 0;  // nudillos mas rojos, con pliegues
    for (int i = 0; i < 5; i++) for (int j = i == 4 ? 1 : 0; j < 3; j++) {
      V3 q = c.w - k.art[i][j]; float d2 = dot(q, q); if (d2 > 5) continue; V3 lo = k.lomo[i][j]; float up = dot(q, lo); if (up < 0.1f) continue;
      roj = std::max(roj, std::exp(-d2 / 1.9f)); if (j == 0 && i < 4) continue; V3 ax = norm(k.art[i][j + 1] - k.art[i][j]); float t = dot(q, ax) + 0.12f * noise(l, 2.2f); if (std::fabs(t) < 0.75f) pli = std::max(pli, (0.5f + 0.5f * std::cos(t * 13.5f)) * sat(1.3f - std::fabs(t) * 1.6f)); }
    s.col = mix(s.col, hex(0x8c3f2a), 0.55f * sat(roj * 1.2f)); s.col = s.col * (1 - 0.42f * pli); s.bump -= 0.06f * pli;
    float mug = sstep(0.56f, 0.80f, fbm(l + V3(20, 3, 5), 0.6f, 3) * 0.5f + 0.5f); s.col = mix(s.col, hex(0x3a2018), 0.45f * mug);  // tierra y jugo de cania
    float r = rincon(m, c.w, c.n, 0.45f); s.col = s.col * (1 - 0.6f * r); s.spec = 0.20f * (1 - r); s.gloss = 14; return s; };
}
inline MatFn mUna() { return [](const Ctx& c) { Surf s; s.col = mix(hex(0x9c6a4c), hex(0xbc906c), sat(0.5f + c.l.x * 0.9f)); if (c.l.x > 0.46f) s.col = hex(0x35221c); s.spec = 0.24f; s.gloss = 20; return s; }; }

// tiras de trapo: planos que cortan una cascara alrededor de la palma y de la muneca
struct Tira { bool brazo; V3 n; float c, w, t; };
inline std::vector<Tira> tirasMano() {
  return {{false, norm(V3(1, 0.10f, 0.05f)), 4.1f, 1.05f, 0.20f}, {false, norm(V3(1, -0.22f, 0.02f)), 7.0f, 0.95f, 0.22f}, {false, norm(V3(1, 0.16f, -0.05f)), 5.75f, 1.00f, 0.34f}, {false, norm(V3(0.80f, 0.60f, 0.0f)), 3.4f, 0.85f, 0.46f},
          {true, norm(V3(0.10f, 0.05f, 1)), 0.7f, 1.0f, 0.20f}, {true, norm(V3(-0.12f, 0.12f, 1)), 2.4f, 1.0f, 0.32f}, {true, norm(V3(0.16f, -0.10f, 1)), 4.0f, 0.95f, 0.22f}};
}
inline MatFn mVenda(const Mano& h, std::vector<Tira> T, float sangre = 0.5f) {
  Mano k = h;
  return [k, T, sangre](const Ctx& c) {
    V3 l = k.L(c.w), a = k.fb.r.inv(c.w - k.fb.o); a.y *= k.s; Surf s; int top = -1; float tt = -1, uu = 0, som = 0;
    for (size_t i = 0; i < T.size(); i++) { float u = std::fabs(dot(T[i].brazo ? a : l, T[i].n) - T[i].c) - T[i].w; if (u < 0.06f && T[i].t > tt) { tt = T[i].t; top = (int)i; uu = u; } }
    for (size_t i = 0; i < T.size(); i++) if (T[i].t > tt + 0.02f) { float u = std::fabs(dot(T[i].brazo ? a : l, T[i].n) - T[i].c) - T[i].w; if (u > 0) som = std::max(som, sat(1 - u / 0.26f)); }
    float n = fbm(l, 0.5f, 4) * 0.5f + 0.5f, g = noise(l, 3.1f), v = top >= 0 ? hash1(top * 5 + 3) : 0.5f; float hilo = std::sin(uu * 21) * 0.5f + 0.5f;
    s.col = mix(hex(0xb6a684), hex(0x8a785e), v) * (0.94f + 0.07f * hilo + 0.08f * g); s.col = mix(s.col, hex(0x54402f), 0.8f * sstep(0.50f, 0.78f, n)); s.col = mix(s.col, hex(0x5a1c14), sangre * sstep(0.60f, 0.72f, fbm(l + V3(5, 1, 8), 0.45f, 3) * 0.5f + 0.5f));
    s.col = s.col * (1 - 0.72f * som) * (uu > -0.14f ? 1.22f : 1.f); s.bump = 0.018f * hilo + 0.10f * n; s.spec = 0.04f; s.gloss = 5; return s; };
}
inline MatFn mLienzo(const Mano& h, float z0) {
  Mano k = h;
  return [k, z0](const Ctx& c) { V3 a = k.fb.r.inv(c.w - k.fb.o); Surf s; float an = std::atan2(a.y, a.x), zc = a.z - z0 + 0.35f * std::sin(an + 0.7f) + 0.14f * std::sin(an * 3 + 1); float n = fbm(a, 0.30f, 4) * 0.5f + 0.5f, w = noise(V3(a.x * 0.6f, a.y * 0.6f, a.z * 3.2f), 1); s.col = mix(hex(0xb4a688), hex(0x86765a), sat(n * 1.7f - 0.45f)) * (0.97f + 0.07f * w); s.col = mix(s.col, hex(0x46342a), 0.45f * sstep(0.56f, 0.80f, fbm(a + V3(4, 9, 2), 0.55f, 3) * 0.5f + 0.5f)); if (std::fabs(zc - 0.62f) < 0.085f && std::sin(an * 34) > -0.25f) s.col = s.col * 0.42f; s.bump = 0.03f * w + 0.10f * n; s.spec = 0.03f; s.gloss = 5; return s; };
}

// ---------- escultura ----------
struct Manga { float desde = 11.5f; bool cola = false; V3 colaDir = V3(0, 0, -1); float sangre = 0.45f; float largo = 24; };  // desde = cm entre la muneca y el doblez de la camisa
inline void esculpirMano(Model& m, const Mano& h, Manga mg = Manga()) {
  int PIEL = m.mat(mPiel(m, h)), UNA = m.mat(mUna()); auto T = tirasMano(); int VENDA = m.mat(mVenda(h, T, mg.sangre)), LIENZO = m.mat(mLienzo(h, mg.desde));
  V3 w = h.p.o; const M3& R = h.p.r;
  const float LB = mg.largo, GB = 1.7f + 0.03f * (LB - 24);
  auto cuerpo = [&](Model& q) {  // palma, muneca y antebrazo
    q.cone(w + h.lat * 0.95f + h.u * 0.5f, w + h.u * LB + h.lat * GB, 1.85f, 3.5f); q.cone(w - h.lat * 0.95f + h.u * 0.5f, w + h.u * LB - h.lat * GB, 1.80f, 3.4f).k(1.8f);
    q.ell(h.P(0.6f, 0, 0), V3(2.3f, 2.75f, 1.85f), R).k(1.6f);
    for (int i = 0; i < 4; i++) q.cone(h.P(1.3f, 1.5f - i * 1.0f, 0.05f), h.P(NUD[i][0], NUD[i][1], NUD[i][2] - 0.1f), 1.45f, GROSOR[i][0] * 1.02f).k(1.1f);
    q.ell(h.P(4.2f, -2.5f, -0.9f), V3(3.2f, 1.5f, 1.4f), R).k(1.3f);
  };
  m.group(); m.use(PIEL); cuerpo(m);
  m.cone(h.art[4][0], h.art[4][1], 1.65f, 1.30f).k(1.7f); m.cone(h.P(5.0f, 2.6f, -0.7f), mix(h.art[4][1], h.art[4][0], 0.45f), 0.9f, 1.0f).k(1.5f);  // base del pulgar y membrana
  for (int i = 0; i < 4; i++) { m.sph(h.P(NUD[i][0], NUD[i][1], NUD[i][2] + 0.22f), GROSOR[i][0] * 1.03f).k(0.55f); m.cone(h.P(2.6f, 1.1f - i * 0.72f, 1.05f), h.P(NUD[i][0] - 0.9f, NUD[i][1], NUD[i][2] + 0.86f), 0.30f, 0.34f).k(0.55f); }  // nudillos y tendones
  m.bez(w + h.u * 3 + h.dor * 2.2f + h.lat * 0.9f, w + h.u * 7 + h.dor * 2.5f - h.lat * 0.5f, w + h.u * 13 + h.dor * 2.9f + h.lat * 1.3f, 0.26f, 0.34f).k(0.5f);  // vena
  for (int i = 0; i < 5; i++) {
    m.group(0.30f); m.use(PIEL); auto& A = h.art[i]; const float PR[4] = {1.30f, 1.20f, 1.08f, 0.88f}; const float* r = i < 4 ? GROSOR[i] : PR; int j0 = i < 4 ? 0 : 1;
    for (int j = j0; j < 3; j++) { m.cone(A[j], A[j + 1], r[j], r[j + 1]).k(0.25f); if (j > j0) m.sph(A[j] + h.lomo[i][j] * 0.10f, r[j] * 1.04f).k(0.3f); }
    V3 d = norm(A[3] - A[2]), up = h.lomo[i][2]; m.ell(mix(A[2], A[3], 0.75f) - up * (r[3] * 0.25f), V3(1.05f, r[3] * 0.98f, r[3] * 0.86f), M3{d, cross(up, d), up}).k(0.3f);  // yema
    m.group(); m.use(UNA); float a = i == 4 ? 1.28f : 1.f, rr = mixf(r[2], r[3], 0.86f); m.ell(mix(A[2], A[3], 0.86f) + up * (rr - 0.13f), V3(0.74f * a, 0.58f * a, 0.24f), M3{d, cross(up, d), up});
  }
  // vendas
  auto sk = std::make_shared<Model>(); cuerpo(*sk); sk->finish(); Mano k = h;
  m.group(); m.use(VENDA); m.custom(h.P(1.6f, 0, 0), 10.5f, [sk, k, T](V3 q) {
    float d = sk->dist(q); if (d > 1.5f) return d - 0.6f; V3 l = k.L(q), a = k.fb.r.inv(q - k.fb.o); a.y *= k.s; float jag = 0.05f * noise(l, 2.4f), best = 1e9f;
    for (auto& t : T) { float u = std::fabs(dot(t.brazo ? a : l, t.n) - t.c) - t.w + jag; if (t.brazo && l.x > 2.2f) u = std::max(u, l.x - 2.2f); if (!t.brazo && a.z > 1.5f) u = std::max(u, a.z - 1.5f); best = std::min(best, smaxf(u, d - t.t - jag * 0.6f, 0.12f)); }
    return best * 0.9f; });
  if (mg.cola) { V3 a = w + h.u * 4.6f + h.lat * 2.5f, d = norm(mg.colaDir); m.group(); for (int i = 0; i < 3; i++) { V3 b = a + d * 1.9f + V3(0, 0.3f * (i & 1 ? 1 : -1), -0.25f * i); m.box((a + b) * 0.5f, V3(0.13f, 0.62f - 0.08f * i, 1.15f), frameZ(b - a, h.dor), 0.1f).k(0.4f).bumpy(0.12f, 0.9f); a = b; } }
  // camisa arremangada: doblez de dos vueltas y tela suelta hacia el codo
  Bone fb = h.fb; float z0 = mg.desde, ex = (LB - 24) * 0.5f; m.group(); m.use(LIENZO);
  m.custom(w + h.u * (z0 + 9 + ex), 14.5f + ex, [fb, z0, ex, LB](V3 q) {
    V3 a = fb.r.inv(q - fb.o); float r = std::sqrt(a.x * a.x * 1.10f + a.y * a.y), an = std::atan2(a.y, a.x), ar = mixf(2.6f, 4.3f, sat(a.z / LB)), z = a.z - z0 + 0.35f * std::sin(an + 0.7f) + 0.14f * std::sin(an * 3 + 1);
    float f = 0.10f * std::sin(an * 7 + z * 1.1f) + 0.18f * noise(a, 0.55f);
    float d1 = smaxf(r - (ar + 0.95f + f), std::fabs(z - 1.0f) - 1.0f, 0.9f), d2 = smaxf(r - (ar + 1.45f + f), std::fabs(z - 2.9f + 0.25f * std::sin(an * 2)) - 1.35f, 1.1f);
    float pl = 0.50f * ridge(V3(std::cos(an) * 1.3f, std::sin(an) * 1.3f, z * 0.17f + 0.55f * std::sin(an + 1.1f)), 1, 2), d3 = smaxf(r - (ar + 1.15f + pl + 0.04f * z), std::fabs(z - 13.5f - ex) - 9.8f - ex, 0.5f);
    return std::min(d1, std::min(d2, d3)) * 0.72f; });
}

// ---------- fuego ----------
// Llamarada plana de cara a quien juega: lenguas alrededor de un centro. Colores de la rampa de brillo pleno segun la distancia al borde.
struct Lengua { float ang, ancho, largo; };
struct Fuego { V3 c; float r = 6; std::vector<Lengua> leng; float nucleo = 0.42f, grosor = 0.8f, ruido = 0.10f, semilla = 0; bool verde = false; float tibio = 0, fr = 0.55f; };  // tibio corre los colores hacia el rojo (capas de atras)
inline float radioFuego(const Fuego& f, V3 q, float& r) {
  V3 d = q - f.c; float a = std::atan2(d.z, -d.y); r = std::sqrt(d.y * d.y + d.z * d.z); float R = f.nucleo;  // angulo en pantalla: 0 = derecha, 90 = arriba
  for (auto& l : f.leng) { float da = std::fabs(std::remainder(a - rad(l.ang), 2 * PI)); float x = da / rad(l.ancho); if (x < 1) R = std::max(R, f.nucleo * 0.8f + (l.largo - f.nucleo * 0.8f) * std::pow(1 - x, 1.35f)); }
  return f.r * (R + f.ruido * fbm(V3(d.y * f.fr + f.semilla, d.z * f.fr, f.semilla * 1.7f), 1, 3)); }
inline MatFn mFuego(Fuego f) {
  return [f](const Ctx& c) { Surf s; float r, R = radioFuego(f, c.w, r); float x = r / std::max(R, 0.01f) + 0.16f * fbm(c.w * 0.8f + V3(f.semilla), 1, 3); float y = std::max(x, 0.55f * r / f.r + 0.25f * x) * (1 - f.tibio) + f.tibio;
    static const float P[6] = {0.0f, 0.42f, 0.62f, 0.78f, 0.90f, 1.05f}; static const uint32_t C1[6] = {0xfffbdc, 0xfff2b0, 0xffcf48, 0xff9a1c, 0xf05a0c, 0xb4260a}, C2[6] = {0xf6fff4, 0xd8ffe4, 0x9cf6c8, 0x40d8a4, 0x16a888, 0x0a7a70};
    int i = 0; while (i < 4 && y > P[i + 1]) i++; const uint32_t* C = f.verde ? C2 : C1; s.col = mix(hex(C[i]), hex(C[i + 1]), sat((y - P[i]) / (P[i + 1] - P[i]))); s.emit = 1; s.spec = 0; s.gloss = 1; return s; };
}
inline void llamarada(Model& m, Fuego f) {
  float mx = f.nucleo; for (auto& l : f.leng) mx = std::max(mx, l.largo); m.group(); m.use(m.mat(mFuego(f)));
  m.custom(f.c, f.r * (mx + f.ruido) + 1, [f](V3 q) { float r, R = radioFuego(f, q, r), e = f.grosor * sat(1.15f - r / std::max(R, 0.01f)); return std::max((r - R) * 0.45f, std::fabs(q.x - f.c.x) - e) * 0.8f; });
}
// chispas: trazos finos encendidos que salen del centro hacia afuera
inline void chispas(Model& m, V3 c, int n, float r0, float r1, float sem, float tam = 0.22f, bool verde = false, float a0 = 0, float a1 = 360) {
  int id[3]; const uint32_t C1[3] = {0xfff2b0, 0xffc03c, 0xff7a14}, C2[3] = {0xf6fff4, 0x9cf6c8, 0x22c49a}; for (int k = 0; k < 3; k++) { V3 col = hex(verde ? C2[k] : C1[k]); id[k] = m.mat([col](const Ctx&) { Surf s; s.col = col; s.emit = 1; s.spec = 0; return s; }); }
  m.group(); for (int i = 0; i < n; i++) { float q = hash1(i * 7 + 2 + (int)(sem * 31)), a = rad(a0 + (a1 - a0) * (i + 0.8f * hash1(i * 3 + (int)(sem * 17))) / n), r = mixf(r0, r1, std::sqrt(q)), z = hash1(i * 11 + 5); V3 d(0.2f * (z - 0.5f), -std::cos(a), std::sin(a)); m.use(id[i % 3]); V3 p = c + d * r; float t = tam * (0.7f + 0.7f * z); m.cone(p, p + d * (t * (3 + 9 * hash1(i + 40))) - V3(0, 0, 0.3f * q), t * 0.45f, t); }
}
// tramado de pantalla: cada rayo cae en un pixel fijo, asi que un punto sabe si su pixel queda abierto. Celdas de 2x1 para que no se borren solas.
inline float trama(V3 q) { float k = fpx() / std::max(q.x, 1.f); int ix = (int)std::floor((220 - q.y * k) * 0.5f), iy = (int)std::floor(165 - q.z * k); static const int B[4][4] = {{0, 8, 2, 10}, {12, 4, 14, 6}, {3, 11, 1, 9}, {15, 7, 13, 5}}; return (B[iy & 3][ix & 3] + 0.5f) / 16.f; }
// resplandor: disco plano detras de una luz, que se apaga en puntos hacia el borde
inline void resplandor(Model& m, V3 c, float r, float fuerza, bool verde, float sem = 0) {
  m.group(); m.use(m.mat([=](const Ctx& x) { Surf s; V3 d = x.w - c; float k = std::sqrt(d.y * d.y + d.z * d.z) / r + 0.10f * noise(x.w * 0.3f + V3(sem), 1); static const uint32_t A[4] = {0xffc03c, 0xff7a14, 0xc8380a, 0x8a1608}, B[4] = {0x78f0b8, 0x22c49a, 0x0f8f7e, 0x066a64}; float q = sat(k) * 2.99f; int i = (int)q; const uint32_t* C = verde ? B : A; s.col = mix(hex(C[i]), hex(C[i + 1]), q - i); s.emit = 1; s.spec = 0; return s; }));
  m.custom(c, r + 0.5f, [=](V3 q) { V3 d = q - c; float R = std::sqrt(d.y * d.y + d.z * d.z), a = std::atan2(d.z, d.y), k = 1 - R / r + 0.10f * std::sin(a * 9 + sem) * R / r; if (fuerza * std::pow(sat(k), 0.8f) < trama(q)) return std::fabs(q.x - c.x) + 0.4f; return std::max(std::fabs(q.x - c.x) - 0.05f, R - r); });
}
// humo o vapor: bocanadas redondas que suben, con el borde deshecho en puntos
struct Bocanada { V3 c; float r; };
inline void humareda(Model& m, std::vector<Bocanada> P, float sem, uint32_t claro = 0xb0a69c, uint32_t osc = 0x544a54, float deshecho = 0.45f) {
  V3 A = hex(claro), B = hex(osc), c; for (auto& e : P) c += e.c; c = c / (float)P.size(); float R = 0; for (auto& e : P) R = std::max(R, len(e.c - c) + e.r);
  m.group(); m.use(m.mat([=](const Ctx& x) { Surf s; float k = fbm(x.w * 0.22f + V3(sem), 1, 3) * 0.5f + 0.5f; s.col = mix(B, A, sat(k * 1.1f - 0.05f + 0.45f * x.n.z)); s.spec = 0; s.emit = 0.45f; return s; }));
  m.custom(c, R + 2.2f, [=](V3 q0) { float k = fpx() / std::max(q0.x, 1.f), u0 = q0.y * k * 0.055f, v0 = q0.z * k * 0.055f; V3 q = q0 + V3(0, noise(V3(u0, v0, sem), 1) + 0.4f * noise(V3(u0 * 2.6f, v0 * 2.6f, sem + 2), 1), noise(V3(u0 + 9, v0 + 4, sem), 1)) * 1.25f; float d = 1e9, ro = 0, u = q.y * k, v = q.z * k;
    for (auto& e : P) { float ke = fpx() / e.c.x, du = u - e.c.y * ke, dv = v - e.c.z * ke; ro = std::max(ro, 1 - std::sqrt(du * du + dv * dv) / (e.r * ke)); d = smin(d, len(q - e.c) - e.r, 2.0f); }
    if (ro < deshecho * trama(q0)) return std::max(d, 0.f) + 0.6f; return (d + 0.30f * noise(q * 0.6f + V3(sem * 3), 1)) * 0.55f; });
}
}  // namespace sc
