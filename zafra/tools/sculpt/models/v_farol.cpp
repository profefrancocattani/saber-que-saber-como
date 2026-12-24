// q: dither=0.03 contrast=1.12 sat=1.12 sharpen=0.35
// Farol de luz mala: jaula de costillas y bronce viejo con una llama viva adentro, faldon de seis chapas que se levanta con una palanca.
#include "manos.hpp"
using namespace sc;
static void build(Model& m, const std::string& f, float) {
  // ab = grados que se levantan las chapas; vi = fuerza de la llama; pal = palanca hacia atras; fase = momento de la llama
  float px = 203, py = 269, dx = 57, ab = 50, vi = 0.90f, pal = -14, fase = 0, lad = 2, cab = 2; V3 codoI(42, 18.5f, -28), codoD(39, -11.5f, -35);
  if (f == "i1") { fase = 2.1f; vi = 0.80f; lad = 0.8f; ab = 48; py = 269.6f; }
  if (f == "f0") { fase = 4.0f; vi = 1.25f; ab = 80; pal = 12; lad = 0; py = 265; }
  if (f == "f1") { fase = 5.2f; vi = 1.75f; ab = 118; pal = 34; lad = -3; py = 260; dx = 54; cab = -5; }
  if (f == "f2") { fase = 1.0f; vi = 0.55f; ab = 40; pal = 4; lad = 4; py = 272; cab = 4; }
  Bone L; L.r = rotY(cab) * rotX(lad); L.o = enPixel(px, py, dx); auto w = [&](float x, float y, float z) { return L(x, y, z); }; auto D = [&](float x, float y, float z) { return L.dir(V3(x, y, z)); }; auto loc = [L](V3 q) { return L.r.inv(q - L.o); };
  Metal viejo{hex(0x74552a), hex(0xf4d890), hex(0x2e2016), hex(0x2a6458), 0.42f, 36, 1, 0.07f, 0.85f};
  Metal chapa{hex(0x60401a), hex(0xe0b058), hex(0x32200f), hex(0x2a6458), 0.62f, 30, 1.3f, 0.09f, 0.6f};
  int BRO = m.mat(mTaller(m, L, viejo)), CHA = m.mat(mTaller(m, L, chapa)), HIE = m.mat(mTaller(m, L, mtHierro())), CUE = m.mat(mCuero(m, L, hex(0x2c1612), hex(0x7a4a2c))), NEG = m.mat(mPlain(hex(0x0c0a0a), 0.02f));
  int HUE = m.mat([=, &m](const Ctx& c) { V3 l = loc(c.w); Surf s; float n = fbm(V3(l.x * 1.5f, l.y * 1.5f, l.z * 0.5f), 0.8f, 4) * 0.5f + 0.5f, r = rincon(m, c.w, c.n, 0.6f), g = ridge(V3(l.x * 1.4f, l.y * 1.4f, l.z * 0.22f), 1, 2) * 0.5f + 0.5f; s.col = mix(hex(0x7a6448), hex(0xe4d6b0), sat(n * 1.6f - 0.3f)) * (1 - 0.6f * r) * (0.75f + 0.25f * sat(1.5f - g)); s.bump = 0.08f * g; s.spec = 0.3f; s.gloss = 22; return s; });

  // asa: medio aro que nace a los lados del techo, girado para que la izquierda entre de costado sin tapar el farol
  const float RA = 5.6f, GI = 62; const V3 AC(0, 0, 6.4f), ac = w(0, 0, 6.4f); const M3 GA = rotZ(GI); auto asa = [=](float g) { return [=](V3 q) { V3 l = GA.inv(loc(q) - AC); float r = std::sqrt(l.y * l.y + l.z * l.z); if (l.z < 0) { float a = std::fabs(l.y) - RA; return std::sqrt(a * a + l.x * l.x + l.z * l.z) - g; } return std::sqrt((r - RA) * (r - RA) + l.x * l.x) - g; }; };
  V3 ba = L.dir(GA * V3(0, 1, 0)), bl = L.dir(GA * V3(1, 0, 0)); Agarre z; z.centro = ac + L.r.c * RA; z.eje = ba; z.dorso = norm(L.r.c * 0.80f + bl * 0.60f); z.codo = codoI; z.avance = -0.2f;
  z.pulDir = V3(0.55f, 0.30f, -0.78f); z.pulPunta = z.centro + ba * 1.5f - L.r.c * 1.6f - bl * 2.7f; z.pulPolo = V3(-0.25f, 0.93f, 0.25f);
  Mano izq = agarrar(true, z, asa(0.95f)); Manga mg; mg.desde = 9; mg.largo = 30; esculpirMano(m, izq, mg);
  // palanca y mano derecha
  V3 pv(-0.4f, -7.1f, -7.0f); M3 PM = rotY(-pal); V3 p0 = L(pv), p1 = L(pv + PM * V3(0, -2.0f, 11.0f)), pd = norm(p1 - p0); auto pom = [=](V3 q) { V3 ba = p1 - p0; float t = clampf(dot(q - p0, ba) / dot(ba, ba), 0.35f, 1.05f); return len(q - p0 - ba * t) - 1.45f; };
  Agarre g; g.centro = mix(p0, p1, 0.70f); g.eje = pd; g.dorso = norm(D(-0.60f, -0.79f, 0.10f)); g.codo = codoD; g.pulDir = V3(0.48f, 0.12f, -0.86f); g.pulPunta = mix(p0, p1, 0.90f) + D(0.8f, 1.7f, 0); g.pulPolo = V3(-0.85f, 0.45f, -0.2f);
  Mano der = agarrar(false, g, pom); mg.desde = 7; mg.largo = 26; esculpirMano(m, der, mg);
  m.group(); m.use(HIE); m.cap(p0, mix(p0, p1, 0.42f), 0.62f); m.cyl(L(pv + V3(0, 1.8f, 0)), L(pv + V3(0, -0.7f, 0)), 1.35f, 1.35f, 0.25f); m.group(); m.use(HUE); m.cone(mix(p0, p1, 0.36f), mix(p0, p1, 1.0f), 1.15f, 1.40f); m.sph(p1 + pd * 0.5f, 1.65f).k(0.4f); m.group(); m.use(BRO); m.tor(mix(p0, p1, 0.37f), pd, 1.15f, 0.32f); m.cap(mix(p0, p1, 0.26f), w(-0.8f, -5.9f, 5.0f), 0.26f);

  m.group(); m.use(BRO); m.custom(ac, RA + 1.2f, asa(0.50f)); for (int k : {-1, 1}) m.cyl(L(AC + GA * V3(0, k * 4.9f, 0)), L(AC + GA * V3(0, k * 6.3f, 0)), 0.95f, 0.8f, 0.2f);
  m.group(); m.use(CUE); { auto a1 = asa(0.80f); m.custom(ac, RA + 1.4f, [=](V3 q) { V3 l = GA.inv(loc(q) - AC); float a = std::atan2(l.y, l.z); return std::max(a1(q) - 0.07f * std::sin(a * 34), std::fabs(a) - 0.85f) * 0.8f; }); }
  // techo: ala, cono, chimenea con agujeros
  m.group(); m.use(BRO); m.cyl(w(0, 0, 5.0f), w(0, 0, 6.0f), 6.2f, 5.7f, 0.35f); m.cone(w(0, 0, 5.6f), w(0, 0, 7.6f), 4.4f, 2.6f).k(0.5f); m.cyl(w(0, 0, 7.6f), w(0, 0, 9.3f), 2.3f, 2.0f, 0.2f).k(0.2f); m.cyl(w(0, 0, 9.1f), w(0, 0, 9.7f), 2.7f, 2.3f, 0.25f);
  for (int i = 0; i < 8; i++) { float a = rad(i * 45 + 22.5f); m.sph(w(std::cos(a) * 2.3f, std::sin(a) * 2.3f, 8.5f), 0.48f).sub(0.05f).mat_(NEG); }
  // base: deposito panzon con aro
  m.group(); m.use(BRO); m.cyl(w(0, 0, -7.0f), w(0, 0, -6.0f), 6.1f, 5.5f, 0.35f); m.tor(w(0, 0, -6.2f), D(0, 0, 1), 5.7f, 0.40f); m.cyl(w(0, 0, -11.5f), w(0, 0, -7.0f), 5.6f, 6.0f, 1.1f).k(0.2f); m.tor(w(0, 0, -9.0f), D(0, 0, 1), 5.95f, 0.35f);
  // jaula: cuatro costillas de hueso y dos varillas
  for (float a0 : {33.f, 147.f, 213.f, 327.f}) { float a = rad(a0), ca = std::cos(a), sa = std::sin(a); m.group(); m.use(HUE); m.bez(w(ca * 5.2f, sa * 5.2f, -6.2f), w(ca * 8.1f, sa * 8.1f, -0.8f), w(ca * 5.0f, sa * 5.0f, 5.2f), 0.72f, 0.50f).bumpy(0.08f, 0.8f); m.group(); m.use(BRO); m.sph(w(ca * 5.2f, sa * 5.2f, -5.8f), 0.95f); }
  for (float y : {-5.4f, 5.4f}) { m.group(); m.use(BRO); m.cap(w(0, y, -6.2f), w(0, y, 5.2f), 0.34f); m.sph(w(0, y, -0.6f), 0.62f); }
  // faldon: seis chapas con bisagra bajo el ala, caladas
  m.group(); m.use(BRO); m.tor(w(0, 0, 4.7f), D(0, 0, 1), 5.55f, 0.36f);
  for (int i = 0; i < 6; i++) { float a = rad(i * 60), th = rad(ab + (i == 3 ? 0 : 2.5f * std::sin(i * 2.f))); V3 er(std::cos(a), std::sin(a), 0), et(-std::sin(a), std::cos(a), 0), ez(0, 0, 1); V3 H = w(er.x * 5.75f, er.y * 5.75f, 4.6f), dd = L.dir(ez * -std::cos(th) + er * std::sin(th)), nn = L.dir(er * std::cos(th) + ez * std::sin(th)), tt = L.dir(et); const float LC = 3.7f;
    m.group(); m.use(CHA); m.custom(H + dd * (LC * 0.5f), 4.2f, [=](V3 q) { V3 e = q - H; float n = dot(e, nn), t = dot(e, tt), d = dot(e, dd); n += 0.055f * t * t; float hw = mixf(2.75f, 1.95f, sat(d / LC)), borde = std::min(hw - std::fabs(t), std::min(LC - d, d + 0.2f)); float gr = borde < 0.42f ? 0.30f : 0.16f; float o = std::max(std::fabs(n) - gr, -borde);
      float u = std::fabs(t), cal = 1e9f; cal = std::min(cal, len(V3(u * 1.0f, (d - 0.95f), 0)) - 0.40f); cal = std::min(cal, std::fabs(u - 0.95f - 0.15f * (2.1f - d)) + 0.45f * std::fabs(d - 2.1f) - 0.50f); return std::max(o, -cal) * 0.8f; }); }

  // llama: una lengua grande que se retuerce y otras chicas
  auto lengua = [&](V3 b, float h, float R, float fa, float inc) {
    m.group(0.8f); V3 o = L.o + L.r * b; float te = vi; m.use(m.mat([=](const Ctx& c) { V3 l = L.r.inv(c.w - o); Surf s; float t = sat(l.z / h), fac = sat(-dot(c.n, norm(c.w))), n = fbm(l + V3(fa, 0, -fa * 2), 0.5f, 3); float y = (1 - fac) * 1.05f + 0.75f * t * t + 0.26f * n - (te - 1) * 0.45f + 0.06f + 0.55f * sat(1 - t * 5.5f) * sat(1.7f - te); static const uint32_t C[6] = {0xf6fff4, 0xd8ffe4, 0x9cf6c8, 0x40d8a4, 0x14a084, 0x087068}; float q = sat(y) * 4.99f; int i = std::min(4, (int)q); s.col = mix(hex(C[i]), hex(C[i + 1]), q - i); s.emit = 1; s.spec = 0; return s; }));
    m.custom(o + L.r.c * (h * 0.5f), h * 0.5f + R + 1.5f, [=](V3 q) { V3 l = L.r.inv(q - o); float t = clampf(l.z / h, 0, 1), s = t * t; float cx = std::sin(t * 5.0f + fa) * 0.7f * s, cy = std::cos(t * 4.2f + fa * 1.3f) * 1.0f * s + inc * t; float r = R * (0.45f + 1.05f * std::sqrt(t + 0.02f) * (1 - t)) * (1 - t * t * 0.9f) + 0.02f; float d = std::sqrt((l.x - cx) * (l.x - cx) + (l.y - cy) * (l.y - cy)) - r - 0.35f * fbm(V3(l.x, l.y, l.z * 0.6f) + V3(fa, fa, -fa * 2), 0.6f, 2) * (0.3f + t); float dz = std::max(-l.z - 0.4f, l.z - h); return std::max(d, dz) * 0.55f; }); };
  m.group(); m.use(BRO); m.cone(w(0, 0, -6.2f), w(0, 0, -4.9f), 3.2f, 1.9f); m.tor(w(0, 0, -4.9f), D(0, 0, 1), 1.75f, 0.35f);
  const float hv = 0.55f + 0.45f * vi, gv = 0.7f + 0.3f * vi; lengua(V3(-0.2f, 0, -5.0f), 8.6f * hv, 1.95f * gv, fase, 0.3f); lengua(V3(-0.7f, 0.7f, -4.7f), 5.6f * hv, 1.15f * gv, fase + 2, 2.2f); lengua(V3(-0.8f, -0.7f, -4.7f), 6.6f * hv, 1.15f * gv, fase + 4, -2.0f); lengua(V3(0.6f, 1.0f, -4.6f), 3.8f * hv, 0.8f, fase + 1, 3.0f); lengua(V3(0.6f, -1.0f, -4.6f), 3.4f * hv, 0.8f, fase + 3, -3.0f);
  chispas(m, w(-2.5f, 0, -1), 7, 1.8f, 4.0f, 1.0f + fase, 0.15f, true);
  // luz verdeazulada
  V3 v(0.34f, 1.0f, 1.02f); m.light(w(-0.5f, 0, -1), v, 13 * (0.6f + 0.4f * vi) + 5, 3.0f * vi); m.light(w(-7, -5, 1), v, 16, 0.8f * vi); m.light(w(-4, 1, 10), v, 11, 0.6f * vi);
  if (f == "i0" || f == "i1") resplandor(m, w(4, 0, -0.8f), 10.5f, 0.80f, true, 1 + fase); if (f == "f2") resplandor(m, w(4, 0, -1), 8, 0.6f, true, 3);
  if (f == "f0") { resplandor(m, w(5, 0, -0.5f), 15, 0.95f, true, 1); chispas(m, w(-2, 0, 0), 18, 8, 16, 2.2f, 0.20f, true); m.light(w(-9, 0, 6), v, 30, 1.0f); }
  if (f == "f1") {
    V3 c = w(7, 0, 0); resplandor(m, c + V3(3, 0, 0), 27, 1.0f, true, 2.5f); Fuego a; a.verde = true; a.c = c; a.r = 27; a.semilla = 4; a.nucleo = 0.44f; a.ruido = 0.10f; a.fr = 0.35f; for (int i = 0; i < 24; i++) a.leng.push_back({i * 15.f + 6 * hash1(i), 3.6f + 2.0f * hash1(i + 30), (i & 1 ? 0.66f : 0.92f) + 0.24f * hash1(i * 3 + 1)}); llamarada(m, a); chispas(m, c, 26, 18, 27, 5.1f, 0.24f, true);
    m.light(w(-12, 0, 13), v, 60, 1.7f); m.light(w(-9, -13, 0), v, 34, 1.3f); m.light(w(-7, 13, 3), v, 34, 1.3f);
  }
}
int main(int c, char** v) { return runMain(c, v, camaraArma("v_farol", {"i0", "i1", "f0", "f1", "f2"}), build); }
