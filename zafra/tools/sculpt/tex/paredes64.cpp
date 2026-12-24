// Paredes de 64x64: HIERRO, HIERRO_R, COBRE, BOLSAS y JAMBA.
// q: dither=0.020 contrast=1.05 sat=1.05 sharpen=0.35
#include "materiales.hpp"
using namespace pw;
static inline float sq(float a) { return a * a; }
// ---------- planchas remachadas ----------
static void hierroP(Model& m, const std::string&, float) {
  std::vector<V3> R; std::vector<Gota> go; int k = 0; auto rem = [&](float y, float z) { k++; R.push_back(V3(0, y, z)); if (h1(k, 3001) < 0.6f) go.push_back({y + 0.2f * hs(k, 3002), z, 4 + 11 * h1(k, 3003) * h1(k, 3004), 0.6f, 0.75f}); };
  for (int i = 0; i < 8; i++) for (float z : {29.0f, 61.0f}) rem(i * 8 + 4, z); for (int i = 0; i < 3; i++) { rem(3.0f, 5.5f + i * 8); rem(61.0f, 5.5f + i * 8); rem(35.0f, 37.5f + i * 8); rem(29.0f, 37.5f + i * 8); }
  auto B = baja(go); auto mas = [=](V3 w) { float z = md(w.z, 32); return B(w) + 0.30f * sstep(3.0f, 0.5f, z) - 0.04f; };
  int PL = m.mat(hierro(hop(0x4a5060, 0.34f, 100, mas))), PJ = m.mat(hierro(hop(0x565c6c, 0.30f, 101, mas))), RE = m.mat(hierro(hop(0x6a707e, 0.24f, 102, mas)));
  auto H = mapa([](V3 w) { int f = (int)std::floor(wz(w.z) / 32); float y = f ? w.y + 32 : w.y; float u = std::fabs(dy(y)), z = md(w.z, 32); float jz = std::min(z, 32 - z); float h = 0.55f * F(w, 1 / 16.f, 1 / 16.f, 3010, 2) + 0.35f * (h1(f, 3011) - 0.5f); h -= 0.9f * sstep(0.55f, 0.15f, std::min(u, jz)); return h; }, 8);
  grupoFijo(m); m.use(PL); relieve(m, [=](V3 q) { return H(q); }, 1.2f, 1.4f);
  // cubrejuntas: horizontales de lado a lado y verticales trabadas
  for (float z : {29.0f, 61.0f}) { grupoFijo(m); m.use(PJ); for (float dzz : {-64.f, 0.f, 64.f}) rel(m.box(V3(0, 32, z + dzz), V3(1.7f, 80, 3.1f), M3(), 0.35f), 0.25f, [](V3 l) { return 0.16f * N(V3(0, l.y + 32, l.z), 0.2f, 0.2f, 3012); }); }
  for (int i = 0; i < 2; i++) for (int j = 0; j < 2; j++) { float y = i ? (j ? 35.f : 29.f) : (j ? 61.f : 3.f), z = i ? 45.f : 13.f; m.group(); m.use(PJ); m.box(V3(0, y, z), V3(1.3f, 2.8f, 13.2f), M3(), 0.35f).bumpy(0.12f, 0.2f); }
  m.use(RE); for (auto& p : R) remache(m, (md(p.z, 32) > 26 ? 1.7f : 1.3f), p.y, p.z, 1.25f, 0.8f);
}
// ---------- planchas oxidadas con refuerzo en X ----------
static void hierroR(Model& m, const std::string&, float) {
  std::vector<Gota> go; for (int i = 0; i < 16; i++) go.push_back({h1(i, 3101) * 64, h1(i, 3102) * 64, 8 + 18 * h1(i, 3103), 0.9f, 0.5f}); auto B = baja(go);
  auto diag = [](V3 w) { float a = std::fabs(md(w.y - w.z + 32, 64) - 32), b = std::fabs(md(w.y + w.z + 32, 64) - 32); return std::min(a, b) * 0.7071f; };   // distancia a los brazos de la X
  auto mas = [=](V3 w) { float d = diag(w); return B(w) + 0.42f * sstep(9, 4.6f, d) * (d > 4 ? 1.f : 0.f) + 0.25f * sstep(10, 3, std::min(w.y, 64 - w.y)); };
  int PL = m.mat(hierro(hop(0x575564, 0.58f, 110, mas))), BR = m.mat(hierro(hop(0x5d6170, 0.40f, 111, B))), RE = m.mat(hierro(hop(0x747985, 0.30f, 112)));
  grupoFijo(m); m.use(PL); relieve(m, [](V3 q) { return -0.6f + 0.7f * F(q, 1 / 15.f, 1 / 15.f, 3110, 3) + 0.12f * F(q, 0.4f, 0.4f, 3111, 2); }, 1.0f, 0.9f);
  // brazos: perfil en U, uno pasa por delante del otro
  for (int s = 0; s < 2; s++) for (int k = -1; k <= 1; k++) { grupoFijo(m); m.use(BR); float q = s ? -1.f : 1.f; m.box(V3(s ? 1.3f : 0.7f, 32, 32 + k * 64), V3(1.1f, 62, 4.1f), rotX(q * 45), 0.35f).bumpy(0.10f, 0.22f); m.box(V3(s ? 2.6f : 2.0f, 32, 32 + k * 64), V3(1.4f, 63, 2.2f), rotX(q * 45), 0.2f).sub(0.2f); }
  // marco: medio perfil a cada lado, cierra con el vecino
  for (int k = -1; k <= 1; k++) { grupoFijo(m); m.use(BR); m.box(V3(1.6f, k * 64, 32), V3(1.6f, 3.4f, 90), M3(), 0.45f).bumpy(0.10f, 0.22f); grupoFijo(m); m.box(V3(1.6f, 32, k * 64), V3(1.6f, 90, 3.4f), M3(), 0.45f).bumpy(0.10f, 0.22f); }
  // cartela del centro y de las esquinas
  auto cart = [&](float y, float z, float r) { m.group(); m.use(BR); m.cyl(V3(0, y, z), V3(3.8f, y, z), r, -1, 0.5f).bumpy(0.10f, 0.22f); m.use(RE); for (int i = 0; i < 6; i++) { float a = (i + 0.5f) * PI / 3; remache(m, 3.8f, y + std::cos(a) * (r - 2.4f), z + std::sin(a) * (r - 2.4f), 1.25f, 0.8f); } m.use(RE); m.group(); m.cyl(V3(3.6f, y, z), V3(5.0f, y, z), 2.1f, 1.7f, 0.35f); };
  cart(32, 32, 9.0f); cart(0, 0, 8.4f);
  m.use(RE); for (int i = 0; i < 4; i++) for (int s = -1; s <= 1; s += 2) { float d = 13.0f + (i % 2) * 5.6f; if (i > 1) d = -d; remache(m, 2.0f, 32 + d, 32 + s * d, 0.95f, 0.7f); } for (float t : {16.f, 24.f, 32.f, 40.f, 48.f}) { remache(m, 3.2f, 0, t, 1.2f, 0.8f); remache(m, 3.2f, t, 0, 1.2f, 0.8f); }
}
// ---------- chapa de tacho de cobre ----------
static void cobreP(Model& m, const std::string&, float) {
  std::vector<V3> R; std::vector<Gota> go; int k = 0; for (int i = 0; i < 12; i++) for (float z : {30.2f, 33.8f}) { k++; float y = i * 64 / 12.f + (z > 32 ? 2.6f : 0.f); R.push_back(V3(0, y, z)); if (z < 32 && h1(k, 3201) < 0.55f) go.push_back({y + 0.5f * hs(k, 3202), z, 8 + 20 * h1(k, 3203), 1.0f + 0.7f * h1(k, 3204), 1.0f}); } for (int i = 0; i < 9; i++) if (i != 4) for (float y : {14.6f, 18.2f}) R.push_back(V3(1, y, 1.5f + i * 3.45f + (y > 16 ? 1.7f : 0)));
  for (int i = 0; i < 9; i++) if (i < 8) for (float y : {46.6f, 50.2f}) R.push_back(V3(2, y, 37.2f + i * 3.3f + (y > 48 ? 1.6f : 0)));
  auto V_ = [=](V3 w) { float v = 1.1f * chorro(w, go, 0.8f); v = std::max(v, 0.60f * sstep(3.4f, 0.8f, std::fabs(dz(w.z - 32))) * sat(0.3f + F(w, 0.14f, 0.2f, 3210, 3) * 1.4f)); v = std::max(v, 0.62f * sstep(0.12f, 0.5f, F(w, 1 / 14.f, 1 / 20.f, 3211, 4))); return v; };
  int CO = m.mat(cobre(200, V_, 0.42f)), CR = m.mat(cobre(201, [](V3 w) { return 0.30f + 0.3f * F(w, 0.1f, 0.1f, 3212, 2); }, 0.2f));
  auto H = mapa([](V3 w) { Cel c = W(w, 1 / 5.8f, 1 / 5.8f, 3220, 0.55f); Cel c2 = W(w, 1 / 3.6f, 1 / 3.6f, 3222, 0.8f); float h = -0.42f * std::exp(-sq(c.f1) * 5.5f) * (0.5f + c.id) - 0.20f * std::exp(-sq(c2.f1) * 5.0f) * (0.4f + c2.id); h += 0.55f * F(w, 1 / 22.f, 1 / 22.f, 3221, 2); bool ar = w.z > 32; float u = ar ? dy(w.y - 48.4f) : dy(w.y - 16.4f); h += u > 0 ? 0.45f * sstep(9, 0, u) : 0; h += ar ? 0.50f * sstep(12, 0, w.z - 32 + 0) : 0; float ju = std::min(std::fabs(u + 0.0f) + 0.0f, 9.f); h -= 0.55f * sstep(0.45f, 0.1f, ju); h -= 0.6f * sstep(0.45f, 0.1f, std::fabs(w.z - 32)); return h; }, 8);   // martillado y solapes
  grupoFijo(m); m.use(CO); relieve(m, [=](V3 q) { return H(q); }, 1.8f, 1.3f);
  m.use(CR); for (auto& p : R) { float h = H(p); remache(m, h - 0.05f, p.y, p.z, 1.15f, 0.8f); }
}
// ---------- bolsas de azucar apiladas ----------
static void bolsas(Model& m, const std::string&, float) {
  int FO = m.mat([](const Ctx& c) { Surf s; float t = std::sin(c.w.y * 4) * std::sin(c.w.z * 4); s.col = hex(0x4c3c36) * (1 + 0.15f * t); s.spec = 0; return s; }); grupoFijo(m); m.use(FO); m.box(V3(-7, 32, 32), V3(3, 70, 70));
  const float B = 64 / 3.f; int id = 0; for (int r = 0; r < 3; r++) for (int c = 0; c < 2; c++) { id++; int k = id; float y = c * 32 + (r & 1 ? 16.f : 0.f) + 16 + 0.25f, z = std::floor((r * B + B / 2) * 2) * 0.5f + 0.25f, x = -3.4f + 0.9f * hs(k, 3303), gi = 1.1f * hs(k, 3304), hw = 16.7f, hh = 11.5f, sd = k * 0.217f, pan = 0.9f * hs(k, 3305); bool sello = k != 3; M3 R = rotX(gi); V3 o(x, y, z); float ty = 0.5f * (int)(2 * hs(k, 3306)), tz = 0.5f * (int)(1.5f * hs(k, 3308));
    auto arr = [=](float u, float v) { float e = std::fabs(u) / hw, w = std::fabs(v) / hh; float f = 0.42f * LF(u * 0.09f, v * 0.13f, sd, 2); f += 0.26f * sstep(0.62f, 0.95f, e) * std::sin(v * 1.35f * (1.15f - 0.35f * e) + 1.8f * L(u * 0.1f, v * 0.15f, sd + 1) + k); f += 0.18f * sstep(0.55f, 0.95f, w) * std::sin(u * 0.75f + 2.2f * L(u * 0.08f, v * 0.1f, sd + 6)); f -= 0.16f * sstep(0.14f, 0.0f, std::fabs(L(u * 0.055f + 0.05f * v, v * 0.09f, sd + 7))) * sstep(0.45f, 0.8f, std::max(e, w)); return f; };   // pliegues: puntas fruncidas, bordes y dobleces
    int MT = m.mat([=](const Ctx& q) { Surf s; V3 l = R.inv(q.w - o); float u = l.y, v = l.z; float tr = std::sin(u * 4.4f) * std::sin(v * 4.4f), n = LF(u * 0.08f, v * 0.08f, sd + 2, 3), f = LF(u * 0.6f, v * 0.6f, sd + 3, 2); V3 a = rampa(0.56f + 0.24f * n + 0.06f * f + 0.07f * tr + 0.10f * hs(k, 3309), {hex(0x65564a), hex(0x857464), hex(0xa2917c), hex(0xb9a992)}); float mu = sstep(0.12f, 0.6f, LF(u * 0.07f, v * 0.12f, sd + 4, 4) + 0.35f * sstep(-4, -hh, v)); a = mix(a, a * V3(0.62f, 0.53f, 0.46f), mu * 0.7f); a = mix(a, a * 0.62f, sstep(0.80f, 1.02f, std::max(std::fabs(u) / hw, std::fabs(v) / hh)) * 0.7f);
      { float lu = std::fabs(u) + 0.35f * L(v * 0.12f, u * 0.05f, sd + 9), li = std::max(sstep(0.62f, 0.38f, std::fabs(lu - 12.3f)), sstep(0.40f, 0.18f, std::fabs(lu - 13.7f))); a = mix(a, a * V3(0.74f, 0.40f, 0.38f), li * (0.55f + 0.25f * tr) * sstep(-0.6f, 0.0f, n + 0.4f)); } a = a * (1.0f + 0.16f * clampf(v / hh, -1, 1));
      if (sello) { float uu = dy(q.w.y - y - ty), vv = dz(q.w.z - z - tz); float t = std::max(texto("EL", uu, vv - 7.0f, 0.5f, 0.5f), texto("DESVELO", uu, vv - 1.0f, 0.5f, 1.0f)); float ov = vv + 5.0f; /* ojo abierto entre dos hojas */ float oj = std::fabs(ov) - 1.75f * (1 - sq(uu / 4.2f)); if (std::fabs(uu) < 4.2f && std::fabs(oj + 0.1f) < 0.36f) t = 1; if (std::hypot(uu, ov) < 0.85f) t = 1; float a1 = std::fabs(uu) - 5.0f; if (a1 > 0 && a1 < 4.6f && std::fabs(ov - 0.10f * a1 * a1 * 0.5f + 0.4f) < 0.75f * std::sin(PI * sat(a1 / 4.6f))) t = 1; for (int sg = -1; sg <= 1; sg += 2) if (std::fabs(vv - 7.0f) < 0.26f && std::fabs(sg * uu - 7.2f) < 3.0f) t = 1; float gas = 0.35f + 0.65f * sstep(-0.70f, -0.30f, LF(u * 0.30f, v * 0.30f, sd + 5, 3)); a = mix(a, hex(0x43201f), t * 0.90f * gas); }
      s.col = a; s.bump = 0.05f * tr + 0.03f * f; s.spec = 0.03f; s.gloss = 5; return s; });
    m.group(); m.use(MT); m.custom(o, 22, [=](V3 q) { V3 l = R.inv(q - o); float u = l.y, v = l.z; if (std::fabs(u) > 21 || std::fabs(v) > 16) return std::max(std::fabs(u) - 19, std::fabs(v) - 13); float e = std::fabs(u) / hw; float an = hh * (1 - 0.09f * std::pow(e, 5.f)); float de = 7.6f + pan; float g = std::pow(std::pow(e, 5.0f) + std::pow(std::fabs(v / an), 3.4f) + std::pow(std::fabs(l.x / de), 2.3f), 0.29f); float d = (g - 1) * 7.5f; d -= arr(u, v) * sstep(3.0f, 0.5f, std::fabs(d)); return d * 0.62f; });
    // costura de la boca y orejas
    int HI = m.mat(mFiber(hex(0x4a382c), hex(0x8e7658), 2.2f, 0.3f, 0.2f)); m.use(HI); for (int i = 0; i < 11; i++) { float u = -hw + 4 + i * (2 * hw - 8) / 10; V3 p = o + R * V3(4.4f + pan * 0.7f - 2.4f * std::pow(std::fabs(u / hw), 3.f), u, hh - 2.5f); m.group(); m.cap(p, p + R * V3(-1.3f, 0.9f, 1.5f), 0.32f); } for (int s = -1; s <= 1; s += 2) { V3 p = o + R * V3(3.6f, s * (hw - 1.6f), hh - 2.6f); m.group(); m.cone(p, p + R * V3(1.6f, s * 0.6f, 2.2f), 0.9f, 1.35f).fiber(0.25f, 1.4f); }
  }
  // azucar que se escapa de una bolsa rota
  int AZ = m.mat([](const Ctx& c) { Surf s; float g = hash3((int)std::floor(c.w.y * 4), (int)std::floor(c.w.z * 4), 9); s.col = mix(hex(0xa1968a), hex(0xd0c5b0), g * 0.7f + 0.3f * sat(0.5f + vnoise(c.w * 0.6f))); s.spec = g > 0.9f ? 0.9f : 0.08f; s.gloss = 30; s.bump = 0.06f * g; return s; }), TA = m.mat(mPlain(hex(0x3a2824), 0.02f));
  m.group(); m.use(TA); m.ell(V3(4.6f, 25.0f, 33.2f), V3(1.0f, 3.4f, 0.9f), rotX(14)); m.group(); m.use(AZ); m.custom(V3(4, 25, 27), 10, [](V3 q) { float t = (33.2f - q.z) / 11.6f; float an = 0.9f + 3.4f * t * t * t, x = 4.8f - 1.6f * t; float d = std::hypot((q.y - 25.2f - 0.5f * std::sin(t * 3)) / an, (q.x - x) / (0.7f + 0.9f * t)) - 1; return std::max(d * 0.5f, std::max(q.z - 33.4f, 21.8f - q.z)); });
}
// ---------- marco de hierro: cada franja de 16 vale sola ----------
static void jamba(Model& m, const std::string&, float) {
  std::vector<Gota> go; for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) { int k = i * 4 + j; if (h1(k, 3401) < 0.7f) go.push_back({i * 16 + 8 + 0.2f * hs(k, 3402), j * 16 + 8.f, 4 + 8 * h1(k, 3403), 0.7f, 0.7f}); } auto B = baja(go);
  int CA = m.mat(hierro(hop(0x5a5f6e, 0.32f, 120, B))), AL = m.mat(hierro(hop(0x434857, 0.36f, 121, B))), RE = m.mat(hierro(hop(0x747a87, 0.24f, 122)));
  grupoFijo(m); m.use(AL); relieve(m, [](V3 q) { return 0.25f * F(q, 1 / 12.f, 1 / 16.f, 3410, 3); }, 0.7f, 0.6f);
  for (int i = -1; i <= 4; i++) { float y = i * 16; for (float d : {2.2f, 13.8f}) { grupoFijo(m); m.use(CA); m.box(V3(1.4f, y + d, 32), V3(2.6f, 1.9f, 80), M3(), 0.6f).bumpy(0.10f, 0.2f); } if (i < 0 || i > 3) continue; m.use(RE); for (int j = 0; j < 4; j++) remache(m, 0.35f, y + 8, j * 16 + 8, 1.9f, 0.75f); m.use(CA); for (int j = 0; j < 4; j++) { m.group(); m.box(V3(0.5f, y + 8, j * 16.f), V3(1.1f, 4.6f, 1.5f), M3(), 0.35f).bumpy(0.08f, 0.2f); } }
}
int main(int c, char** v) { Config cf = muro("PAREDES64", 64, 64); return correr(c, v, cf, {{"HIERRO", hierroP, true, 5}, {"HIERRO_R", hierroR, true, 6}, {"COBRE", cobreP, true, 5}, {"BOLSAS", bolsas, true, 8}, {"JAMBA", jamba, true, 5}}); }
