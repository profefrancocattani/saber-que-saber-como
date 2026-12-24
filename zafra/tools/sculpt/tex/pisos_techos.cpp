// Techos esculpidos de 64x64: TECHO_V, TECHO_C, TECHO_P, TECHO_H y la lampara LUZ.
// q: dither=0.022 contrast=1.05 sat=1.05 sharpen=0.35
// Se miran desde abajo: x = lo que baja hacia quien mira, y = derecha, z = arriba de la imagen.
#include "materiales.hpp"
using namespace pw;
static float caja2(float u, float v, float a, float b, float r = 0) { float x = std::fabs(u) - a + r, y = std::fabs(v) - b + r; return std::hypot(std::max(x, 0.f), std::max(y, 0.f)) + std::min(std::max(x, y), 0.f) - r; }
static V3 cierra(V3 w) { w.y = wy(w.y); w.z = wz(w.z); return w; }

// ---------- TECHO_V: tablas a lo ancho y dos tirantes de quebracho a lo largo, con pernos ----------
static void techo_v(Model& m, const std::string&, float) {
  auto H = mapa([](V3 w) { float z = wz(w.z); int r = (int)std::floor(z / 8); float u = z - r * 8 - 4, y = wy(w.y), sd = h1(r, 4001); Veta v = veta(u, y, 64, sd, 1.0f, 4); float ca = 3.70f - 0.30f * sat(LV(u > 0 ? 4.f : -4.f, y, 64, 1, 0.12f, sd + 5)); return 0.35f * h1(r, 4002) - 1.5f * sstep(ca - 0.25f, ca + 0.35f, std::fabs(u)) + 0.14f * (v.t - 0.5f); }, 8);
  int TA = m.mat([=](const Ctx& c) { Surf s; V3 w = cierra(c.w); int r = (int)std::floor(w.z / 8); float u = w.z - r * 8 - 4, sd = h1(r, 4001); Veta v = veta(u, w.y, 64, sd, 1.0f, 4); float n = F(w, 1 / 16.f, 1 / 10.f, 4010, 3); s.col = rampa(v.t * 0.70f + 0.14f + 0.18f * n + 0.18f * (h1(r, 4011) - 0.5f), {hex(0x1f1518), hex(0x3a2824), hex(0x573d32), hex(0x745645)}); s.col = mix(s.col, hex(0x0e0a11), sstep(-0.4f, -1.1f, c.w.x)); float hum = sstep(0.35f, 0.65f, F(w, 1 / 14.f, 1 / 14.f, 4012, 3)); s.col = mix(s.col, hex(0x231a1e), hum * 0.5f); s.spec = 0.01f; s.bump = 0.05f * v.t; return s; });
  grupoFijo(m); m.use(TA); relieve(m, [=](V3 q) { return H(q); }, 0.6f, 1.8f);
  // tirantes labrados a hachuela: cara con facetas, cantos comidos
  for (int k = 0; k < 2; k++) { float yc = 16 + k * 32, sd = 0.37f + k * 0.41f;
    int TI = m.mat([=](const Ctx& c) { Surf s; V3 w = cierra(c.w); float u = dy(w.y - yc); bool cos_ = c.w.x < 4.6f; Veta v = veta(cos_ ? c.w.x + 9 : u, w.z, 64, sd, 1.3f, 5.4f); float n = F(w, 1 / 9.f, 1 / 18.f, 4020 + k, 3), g = N(w, 2.2f, 2.2f, 4021); s.col = rampa(v.t * 0.72f + 0.16f + 0.16f * n + 0.05f * g, {hex(0x2d1c17), hex(0x553527), hex(0x7d5239), hex(0xa57653)}); s.col = mix(s.col, hex(0x22130f), sat(v.nudo) * 0.7f); float raj = sstep(0.24f, 0.05f, std::fabs(u - 1.3f + k * 2.2f - 0.9f * LV(1, w.z, 64, 1, 0.06f, sd + 3))) * sstep(-0.1f, 0.2f, N(w, 1 / 64.f, 1 / 20.f, 4022 + k)); s.col = mix(s.col, hex(0x120b0f), raj * 0.85f); s.col = s.col * (0.5f + 0.5f * sstep(0.5f, 4.5f, c.w.x)); s.spec = 0.08f; s.gloss = 12; s.bump = 0.10f * v.t - 0.35f * raj; return s; });
    grupoFijo(m); m.use(TI); m.custom(V3(3, yc, 32), 72, [=](V3 q) { float u = dy(q.y - yc); float hach = 0.28f * gn(u * 0.35f + 9 * k, q.z * 12 / 64, 0, 12, 4030 + k) + 0.16f * gn(u * 0.8f, q.z * 28 / 64, 0, 28, 4031 + k); return caja2(u, q.x - 2.0f, 5.4f + 0.25f * gn(0.3f, q.z * 9 / 64, 0, 9, 4032 + k) + hach * 0.5f, 5.2f + hach, 0.9f) * 0.82f; }); }
  int HI = m.mat(hierro(hop(0x545a69, 0.40f, 401))), RE = m.mat(hierro(hop(0x737987, 0.28f, 402)));
  for (int k = 0; k < 2; k++) { float yc = 16 + k * 32, z = k ? 48.f : 16.f; m.use(HI); m.group(); m.box(V3(7.25f, yc, z), V3(0.5f, 5.9f, 2.7f), M3(), 0.25f); m.box(V3(3.6f, yc - 5.75f, z), V3(3.9f, 0.45f, 2.7f), M3(), 0.2f); m.box(V3(3.6f, yc + 5.75f, z), V3(3.9f, 0.45f, 2.7f), M3(), 0.2f); m.use(RE); for (int s = -1; s <= 1; s += 2) { m.group(); m.cyl(V3(7.6f, yc + s * 3.2f, z), V3(8.7f, yc + s * 3.2f, z), 1.35f, 1.2f, 0.2f); m.ell(V3(8.7f, yc + s * 3.2f, z), V3(0.5f, 0.8f, 0.8f)).k(0.2f); } }
}

// ---------- TECHO_C: chapa acanalada vista de abajo, correas de hierro en angulo y ganchos ----------
static void techo_c(Model& m, const std::string&, float) {
  const int NO = 12; const float P = 64.f / NO; std::vector<Gota> go; int k = 0; for (float z : {16.f, 48.f}) for (int i = 0; i < NO; i++) { k++; if (h1(k, 4101) < 0.45f) continue; go.push_back({(i + 0.5f) * P + 0.4f * hs(k, 4102), z - 2, 7 + 20 * h1(k, 4103), 1.0f + 0.9f * h1(k, 4104), 0.9f}); }
  auto OX = mapa([=](V3 w) { float n = F(w, 1 / 21.f, 1 / 21.f, 4110, 4), v = N(w, 0.5f, 1 / 32.f, 4111); return 0.85f * n + 0.25f * v + 0.20f * F(w, 0.4f, 0.4f, 4112, 3) + 0.70f * chorro(w, go, 0.4f) + 0.25f * sstep(7, 1, std::min(std::fabs(dz(w.z - 16)), std::fabs(dz(w.z - 48)))) - 0.10f; }, 6);
  auto H = mapa([=](V3 w) { float r = OX(w); return 1.25f * std::cos(2 * PI * w.y / P) + 0.45f * F(w, 1 / 21.f, 1 / 32.f, 4113, 2) + 0.12f * sstep(0.1f, 0.4f, r) * F(w, 0.7f, 0.7f, 4114, 2) - 1.1f * sstep(1.1f, 0.2f, std::fabs(dz(w.z - 33))) * 0.4f; }, 8);
  int CH = m.mat([=](const Ctx& c) { Surf s; V3 w = cierra(c.w); float r = OX(w), n = F(w, 1 / 13.f, 1 / 16.f, 4120, 3), g = N(w, 2.2f, 2.2f, 4121), f = F(w, 0.5f, 0.3f, 4122, 3); Cel ce = W(w, 1 / 2.7f, 1 / 2.7f, 4123); V3 zi = rampa(0.46f + 0.28f * n + 0.14f * (ce.id - 0.5f), {hex(0x272c3b), hex(0x3b4252), hex(0x525a69), hex(0x6d7480)}); float q = sstep(0.05f, 0.33f, r), v = sstep(-0.2f, 0.1f, r) * (1 - q); V3 ox = rampa(0.46f + 0.5f * f + 0.15f * g, {hex(0x2c140f), hex(0x4c2212), hex(0x6e3618), hex(0x8e5026)}); zi = mix(zi, zi * V3(0.96f, 0.74f, 0.58f), v * 0.85f); s.col = mix(zi, ox, q * 0.95f); s.metal = (1 - q) * 0.45f; s.spec = mixf(0.35f, 0.04f, q); s.gloss = 16; s.bump = 0.03f * g * q + 0.08f * q * f; return s; });
  grupoFijo(m); m.use(CH); relieve(m, [=](V3 q) { return H(q); }, 2.2f, 1.9f);
  int CO = m.mat(hierro(hop(0x4d5363, 0.36f, 410))), RE = m.mat(hierro(hop(0x6d7382, 0.32f, 411))); m.use(CO);
  for (float z : {16.f, 48.f}) { grupoFijo(m); m.custom(V3(3, 32, z), 60, [=](V3 q) { float a = caja2(q.z - z, q.x - 2.3f, 3.5f, 0.75f, 0.25f), b = caja2(q.z - z - 2.8f, q.x - 4.6f, 0.75f, 2.9f, 0.25f); return smin(a, b, 0.8f); }); }
  m.use(RE); for (float z : {16.f, 48.f}) for (int i = 0; i < 4; i++) { float y = i * 16 + 8 + (z > 30 ? 8 : 0); m.group(); m.cyl(V3(2.8f, wy(y), z - 0.7f), V3(4.1f, wy(y), z - 0.7f), 1.45f, 1.35f, 0.2f); m.cyl(V3(4.0f, wy(y), z - 0.7f), V3(5.1f, wy(y), z - 0.7f), 0.75f, 0.7f, 0.15f); }
}

// ---------- TECHO_P: cielorraso de yeso, cuadro con molduras y roseta de hojas de cania ----------
static void techo_p(Model& m, const std::string&, float) {
  auto cuadro = [](V3 w) { float y = std::fabs(dy(w.y - 32)), z = std::fabs(dz(w.z - 32)); float a = y - 25.5f, b = z - 25.5f; float d = std::max(a, b); float c = 5.5f - std::hypot(y - 25.5f, z - 25.5f); return std::max(d, c); };   // cuadro con esquinas en media cania
  auto grieta = mapa([](V3 w) { V3 q = w; q.y += 2.2f * F(w, 0.09f, 0.09f, 4200, 3); q.z += 2.2f * F(w, 0.09f, 0.09f, 4201, 3); Cel c = W(q, 1 / 32.f, 1 / 32.f, 4202, 1.0f); return sstep(0.030f, 0.0f, c.f2 - c.f1) * sstep(-0.15f, 0.25f, F(w, 1 / 16.f, 1 / 16.f, 4203, 2)); }, 8);
  auto cano = [](float d, float an) { return std::sqrt(std::max(0.f, 1 - d * d / (an * an))); };   // media cania de ancho 2*an
  auto H = mapa([=](V3 w) {
    float d = cuadro(w), y = dy(w.y - 32), z = dz(w.z - 32), h = 0; h += 1.9f * sstep(-1.2f, 1.2f, d); h += 1.15f * cano(d - 0.2f, 1.7f) + 0.55f * cano(d + 3.6f, 0.75f) + 0.45f * cano(d - 3.1f, 0.7f);
    float by = std::fabs(dy(w.y)), bz = std::fabs(dz(w.z)); h -= 0.9f * sstep(0.7f, 0.15f, std::min(by, bz));
    float r = std::hypot(y, z), a = std::atan2(z, y); h += 1.0f * cano(r - 13.2f, 1.1f) + 0.5f * cano(r - 15.6f, 0.6f);   // aro de la roseta
    float best = 0; for (int k = 0; k < 8; k++) { float an = k * PI / 4 + 0.10f, ca = std::cos(an), sa = std::sin(an), p = y * ca + z * sa, q = -y * sa + z * ca; float lar = (k & 1) ? 9.4f : 11.4f; if (p < 2 || p > lar) continue; float t = (p - 2) / (lar - 2); float cu = 0.9f * t * t * 1.6f; q -= cu; float an2 = 2.15f * std::pow(std::sin(PI * std::pow(t, 0.72f)), 0.8f); if (an2 < 0.05f) continue; float s = std::fabs(q) / an2; if (s < 1) best = std::max(best, (1.35f - 0.5f * t) * std::sqrt(1 - s * s) - 0.40f * sstep(0.35f, 0.0f, std::fabs(q))); }
    h += best; h += 1.6f * std::sqrt(std::max(0.f, 1 - r * r / (2.7f * 2.7f))); (void)a;
    float cai = sstep(0.42f, 0.50f, F(w, 1 / 13.f, 1 / 13.f, 4210, 3)); h -= 0.50f * cai; h -= 0.36f * grieta(w); return h + 0.10f * F(w, 0.25f, 0.25f, 4211, 3); }, 8);
  int YE = m.mat([=](const Ctx& c) { Surf s; V3 w = cierra(c.w); float n = F(w, 1 / 18.f, 1 / 18.f, 4220, 4), g = F(w, 0.6f, 0.6f, 4221, 3), p = N(w, 2.3f, 2.3f, 4222); s.col = rampa(0.55f + 0.26f * n + 0.10f * g + 0.03f * p, {hex(0x5f564f), hex(0x857a6b), hex(0xa79a85), hex(0xc4b699)}); float man = F(w, 1 / 21.f, 1 / 21.f, 4223, 4); s.col = mix(s.col, hex(0x6f5a3f), sstep(0.18f, 0.55f, man) * 0.55f); s.col = mix(s.col, hex(0x4a3a2c), sstep(0.03f, 0.0f, std::fabs(man - 0.22f)) * 0.55f);   // aureola de humedad
    float cai = sstep(0.42f, 0.50f, F(w, 1 / 13.f, 1 / 13.f, 4210, 3)); s.col = mix(s.col, rampa(0.5f + 0.5f * g, {hex(0x54483f), hex(0x7a6b5a), hex(0x94836c)}), cai * 0.85f); s.col = mix(s.col, hex(0x3a302c), grieta(w) * 0.60f); s.col = mix(s.col, hex(0x3a3130), sstep(0.9f, 0.2f, std::min(std::fabs(dy(w.y)), std::fabs(dz(w.z)))) * 0.7f); s.spec = 0.03f; s.gloss = 6; s.bump = 0.03f * g; return s; });
  grupoFijo(m); m.use(YE); relieve(m, [=](V3 q) { return H(q); }, 3.9f, 1.9f);
}

// ---------- TECHO_H: vigas de hierro remachadas con cartelas en los cruces ----------
static void techo_h(Model& m, const std::string&, float) {
  auto ox = [](V3 w) { return 0.30f * sstep(9, 4, std::min(std::fabs(dy(w.y - 16)), std::fabs(dy(w.y - 48)))) * 0.2f; };
  int FO = m.mat([=](const Ctx& c) { Surf s = hierro(hop(0x3d4252, 0.50f, 430))(c); s.col = s.col * 0.72f; return s; }); grupoFijo(m); m.use(FO); auto P = mapa([](V3 w) { float y = std::fabs(dy(w.y - 32)); return 0.35f * F(w, 1 / 16.f, 1 / 16.f, 4300, 3) - 0.8f * sstep(0.5f, 0.15f, std::fabs(y - 0.0f)); }, 8); relieve(m, [=](V3 q) { return P(q); }, 0.5f, 1.5f); (void)ox;
  int VI = m.mat(hierro(hop(0x555b6b, 0.32f, 431))), V2 = m.mat(hierro(hop(0x4a5060, 0.38f, 432))), CA = m.mat(hierro(hop(0x616776, 0.28f, 433))), RE = m.mat(hierro(hop(0x7b818f, 0.20f, 434)));
  // viguetas: alma hundida entre dos alas
  grupoFijo(m); m.use(V2); m.custom(V3(1, 32, 32), 72, [](V3 q) { float y = std::min(std::fabs(dy(q.y)), 99.f); float d = caja2(y, q.x - 1.3f, 4.4f, 1.9f, 0.3f); float r = caja2(std::fabs(y) - 0.0f, q.x - 3.4f, 2.3f, 0.9f, 0.2f); return std::max(d, -r); });
  // viga maestra a lo ancho
  grupoFijo(m); m.use(VI); m.custom(V3(3, 32, 32), 72, [](V3 q) { float z = dz(q.z - 32); float a = caja2(z, q.x - 5.6f, 7.4f, 0.75f, 0.25f), b = caja2(z, q.x - 2.6f, 1.6f, 3.2f, 0.2f), c = caja2(std::fabs(z) - 5.0f, q.x - 6.6f, 1.9f, 0.45f, 0.2f); return std::min(a, std::min(b, c)); });
  m.use(CA); m.group(); m.custom(V3(6, 0, 32), 15, [](V3 q) { float y = std::fabs(dy(q.y)), z = std::fabs(dz(q.z - 32)); float d = std::max(std::max(y - 9.5f, z - 9.5f), (y + z - 14.2f) * 0.7071f); float x = std::fabs(q.x - 7.35f) - 0.6f; return std::max(d, x) * 0.95f; });
  m.use(RE); for (int i = 0; i < 6; i++) { float y = 12.5f + i * 7.8f; for (int s = -1; s <= 1; s += 2) remache(m, 6.95f, y, 32 + s * 5.0f, 1.10f); }
  for (int i = 0; i < 6; i++) { float a = (i + 0.5f) * PI / 3; remache(m, 7.85f, 6.6f * std::cos(a), 32 + 6.6f * std::sin(a), 1.15f); } m.group(); m.cyl(V3(7.6f, 0, 32), V3(9.0f, 0, 32), 2.3f, 2.1f, 0.3f); m.ell(V3(9.0f, 0, 32), V3(0.6f, 1.2f, 1.2f)).k(0.3f);
  for (int i = 0; i < 5; i++) { float z = 32 + 14 + i * 9; for (int s = -1; s <= 1; s += 2) remache(m, 3.0f, s * 3.4f, wz(z), 0.85f); }
}

// ---------- LUZ: panel con lampara de campana enrejada, encendida ----------
static void luz(Model& m, const std::string&, float) {
  int PL = m.mat(hierro(hop(0x4a5061, 0.34f, 450))), MA = m.mat(hierro(hop(0x5b6171, 0.28f, 451))), RE = m.mat(hierro(hop(0x7d8391, 0.20f, 452))), JA = m.mat([](const Ctx& c) { Surf s; float n = N(c.w, 0.9f, 0.9f, 4512); s.col = hex(0x3c0f09) * (1 + 0.25f * n); s.spec = 0.05f; s.gloss = 14; return s; });
  auto H = mapa([](V3 w) { float y = std::fabs(dy(w.y - 32)), z = std::fabs(dz(w.z - 32)), d = std::max(y, z); float r = std::hypot(y, z); return 0.25f * F(w, 1 / 20.f, 1 / 20.f, 4500, 2) - 0.9f * sstep(0.7f, 0.2f, std::fabs(d - 25.6f)) - 0.5f * sstep(0.5f, 0.1f, std::fabs(r - 23.2f)); }, 8); grupoFijo(m); m.use(PL); relieve(m, [=](V3 q) { return H(q); }, 0.4f, 1.7f);
  grupoFijo(m); m.use(MA); m.custom(V3(0, 32, 32), 72, [](V3 q) { float y = std::fabs(dy(q.y)), z = std::fabs(dz(q.z)); return std::min(caja2(y, q.x - 0.6f, 4.6f, 1.1f, 0.3f), caja2(z, q.x - 0.6f, 4.6f, 1.1f, 0.3f)); });
  m.use(RE); for (int i = 0; i < 4; i++) { float a = i * 16 + 8; remache(m, 1.6f, 0, a, 1.15f); remache(m, 1.6f, a, 0, 1.15f); } remache(m, 1.6f, 0, 0, 1.7f); for (int i = 0; i < 4; i++) { float a = i * PI / 2 + PI / 4; m.group(); m.cyl(V3(0.2f, 32 + 24.3f * std::cos(a), 32 + 24.3f * std::sin(a)), V3(1.2f, 32 + 24.3f * std::cos(a), 32 + 24.3f * std::sin(a)), 1.5f, 1.4f, 0.2f); }
  // plato enlozado que recibe la luz: caliente cerca de la bombita, manchado en el borde
  int ES = m.mat([](const Ctx& c) { Surf s; float r = std::hypot(c.w.y - 32, c.w.z - 32), n = F(c.w, 1 / 8.f, 1 / 8.f, 4510, 3), g = N(c.w, 1.2f, 1.2f, 4511); float t = sat(1.25f - (r - 7) / 12.5f + 0.10f * n); s.col = rampa(t, {hex(0xa8200a), hex(0xde4c0c), hex(0xf67412), hex(0xffa31e), hex(0xffc040)}); s.emit = 1.0f; float man = sstep(0.55f, 0.75f, n + 0.3f * g); if (man > 0.4f && r > 13) { s.col = hex(0xba300b); } s.spec = 0; return s; });
  m.group(); m.use(MA); m.tor(V3(1.4f, 32, 32), V3(1, 0, 0), 19.6f, 1.75f); m.use(ES); m.group(); m.cyl(V3(-0.4f, 32, 32), V3(0.9f, 32, 32), 18.6f, 18.6f, 0.1f);
  int BO = m.mat([](const Ctx& c) { Surf s; float r = std::hypot(c.w.y - 32, c.w.z - 32); s.col = rampa(sat(1.08f - r / 9.0f), {hex(0xffb02c), hex(0xffc040), hex(0xffdc5a), hex(0xffdc5a), hex(0xffeca2)}); s.emit = 1; s.spec = 0; return s; }); m.use(BO); m.group(); m.ell(V3(2.2f, 32, 32), V3(5.6f, 8.6f, 8.6f));
  // jaula: dos aros y ocho costillas que se juntan en el frente
  m.use(JA); m.group(); m.tor(V3(5.6f, 32, 32), V3(1, 0, 0), 14.6f, 0.80f); m.group(); m.tor(V3(8.8f, 32, 32), V3(1, 0, 0), 8.2f, 0.75f); for (int i = 0; i < 8; i++) { float a = i * PI / 4 + PI / 8, ca = std::cos(a), sa = std::sin(a); m.group(); m.bez(V3(1.6f, 32 + 19.4f * ca, 32 + 19.4f * sa), V3(8.6f, 32 + 13.0f * ca, 32 + 13.0f * sa), V3(9.8f, 32 + 2.0f * ca, 32 + 2.0f * sa), 0.80f, 0.70f); } m.group(); m.cyl(V3(9.0f, 32, 32), V3(10.6f, 32, 32), 2.7f, 2.4f, 0.4f);
  m.light(V3(13, 32, 32), V3(1.5f, 0.72f, 0.25f), 46, 1.5f);
}

int main(int c, char** v) { return correr(c, v, muro("PISOS_TECHOS", 64, 64), {{"TECHO_V", techo_v}, {"TECHO_C", techo_c}, {"TECHO_P", techo_p}, {"TECHO_H", techo_h}, {"LUZ", luz}}); }
