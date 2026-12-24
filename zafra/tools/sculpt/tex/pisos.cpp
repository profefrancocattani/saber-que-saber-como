// Pisos esculpidos de 64x64: TABLON, REJILLA, CHAPA_P, CINTA, TRAMPILLA, LOSA, ESCALON_M, ESCALON_P.
// q: dither=0.022 contrast=1.05 sat=1.05 sharpen=0.35
// Se miran desde arriba: x = altura, y = derecha, z = arriba de la imagen. Usan los mismos hierros y maderas que las paredes.
#include "materiales.hpp"
using namespace pw;
static float caja2(float u, float v, float a, float b, float r = 0) { float x = std::fabs(u) - a + r, y = std::fabs(v) - b + r; return std::hypot(std::max(x, 0.f), std::max(y, 0.f)) + std::min(std::max(x, y), 0.f) - r; }
static float estadio(float a, float b, float L, float R) { a = std::max(std::fabs(a) - L, 0.f); return std::hypot(a, b) - R; }   // eslabon macizo: a a lo largo, b a lo ancho
// oscurece lo que queda hundido entre x0 (negro) y x1 (pleno)
static MatFn hondo(MatFn f, float x0, float x1, float minimo = 0.14f) { return [=](const Ctx& c) { Surf s = f(c); float k = mixf(minimo, 1.f, sstep(x0, x1, c.w.x)); s.col = s.col * k; s.spec *= k; s.metal *= k; return s; }; }
static V3 cierra(V3 w) { w.y = wy(w.y); w.z = wz(w.z); return w; }

// ---------- TABLON: ocho hileras de tablas de 8, cortes salteados, clavos y rajaduras ----------
static const float CORTE[8][2] = {{10, -1}, {41, -1}, {22, 54}, {60, -1}, {33, -1}, {6, 47}, {26, -1}, {16, 52}};
struct Tab { int id; float u, dc; };
static Tab tabla(V3 w) {
  float z = wz(w.z), y = wy(w.y); int r = (int)std::floor(z / 8); Tab t; t.u = z - r * 8 - 4; t.dc = 99; int n = 0, tot = 0;
  for (float c : CORTE[r]) { if (c < 0) continue; tot++; if (y > c) n++; float d = dy(y - c); if (std::fabs(d) < std::fabs(t.dc)) t.dc = d; } t.id = r * 10 + n % tot; return t;
}
static float rajadura(V3 w) {
  Tab t = tabla(w); float y = wy(w.y), r = 0; for (int k = 0; k < 2; k++) { if (h1(t.id * 2 + k, 3010) < 0.35f) continue; float u0 = hs(t.id * 2 + k, 3011) * 2.4f + 0.5f * LV(k * 5.f, y, 64, 1, 0.10f, 0.1f * t.id); float l = 5 + 13 * h1(t.id * 2 + k, 3012), a = std::fabs(t.dc) / l; if ((t.dc > 0) != (h1(t.id * 2 + k, 3013) > 0.5f)) continue; r = std::max(r, sstep(0.42f * (1.1f - a), 0.f, std::fabs(t.u - u0)) * sstep(1.0f, 0.7f, a)); } return r;
}
static void tablon(Model& m, const std::string&, float) {
  auto H = mapa([](V3 w) {
    Tab t = tabla(w); float y = wy(w.y), sd = h1(t.id, 3001); Veta v = veta(t.u, y, 64, sd, 1.0f, 4); float ca = 3.62f - 0.26f * sat(LV(t.u > 0 ? 4.f : -4.f, y, 64, 1, 0.14f, sd + 5)) - 0.12f * LV(t.u > 0 ? 4.f : -4.f, y, 64, 1, 0.5f, sd + 6); float dc = std::fabs(t.dc);
    float h = 0.42f * h1(t.id, 3002) - 0.022f * t.u * t.u * (0.4f + h1(t.id, 3003)) + 0.05f * t.u * hs(t.id, 3004); h -= 1.7f * sstep(ca - 0.30f, ca + 0.36f, std::fabs(t.u)); h -= 1.6f * sstep(0.46f, 0.12f, dc) + 0.22f * sstep(2.6f, 0.5f, dc); h -= 0.8f * rajadura(w); return h + 0.13f * (v.t - 0.5f) + 0.16f * v.nudo; }, 8);
  auto R = mapa(rajadura, 8);
  int MA = m.mat([=](const Ctx& c) {
    Surf s; V3 w = cierra(c.w); Tab t = tabla(w); float sd = h1(t.id, 3001); Veta v = veta(t.u, w.y, 64, sd, 1.0f, 4); float n = F(w, 1 / 16.f, 1 / 16.f, 3020, 3), g = N(w, 2.3f, 2.3f, 3021), tono = h1(t.id, 3022), gris = 0.26f + 0.34f * h1(t.id, 3023);
    float x = v.t * 0.74f + 0.12f + 0.17f * n + 0.05f * g + 0.17f * (tono - 0.5f); V3 a = rampa(x, {hex(0x2b1a17), hex(0x523326), hex(0x7c5135), hex(0xa87a53)}), b = rampa(x, {hex(0x2c2427), hex(0x524542), hex(0x7a6a60), hex(0xa3917f)}); s.col = mix(a, b, gris);
    float ga = sstep(0.05f, 0.7f, F(w, 1 / 21.f, 1 / 10.f, 3024, 3)); s.col = mix(s.col, s.col * 1.35f + V3(0.012f, 0.010f, 0.008f), ga * 0.6f); s.col = mix(s.col, hex(0x25150f), sat(v.nudo * 1.1f) * 0.72f);
    float bo = std::max(sstep(2.3f, 3.5f, std::fabs(t.u)), sstep(2.0f, 0.4f, std::fabs(t.dc)) * 0.7f); s.col = s.col * (1 - 0.40f * bo); s.col = mix(s.col, hex(0x130d13), std::max(R(w) * 0.85f, sstep(-0.45f, -1.3f, c.w.x)));
    s.spec = 0.05f + 0.10f * ga; s.gloss = 12; s.bump = 0.07f * v.t + 0.02f * g; return s; });
  grupoFijo(m); m.use(MA); relieve(m, [=](V3 q) { return H(q); }, 0.9f, 1.8f);
  int CL = m.mat(hierro(hop(0x5b606c, 0.45f, 301))); m.use(CL); int k = 0;
  for (int r = 0; r < 8; r++) for (float c : CORTE[r]) if (c >= 0) for (int s = -1; s <= 1; s += 2) for (int q = -1; q <= 1; q += 2) { k++; if (h1(k, 3030) < 0.10f) continue; V3 p(0, c + s * (1.75f + 0.3f * hs(k, 3031)), r * 8 + 4 + q * (1.95f + 0.25f * hs(k, 3032))); float h = H(p); m.group(); m.cyl(V3(h - 0.5f, p.y, p.z), V3(h + 0.12f, p.y, p.z), 0.72f, 0.62f, 0.08f); }
}

// ---------- REJILLA: reja remachada de planchuelas rectas con la planchuela ondulada entre medio ----------
static void rejilla(Model& m, const std::string&, float) {
  int FO = m.mat([](const Ctx& c) { Surf s; float n = F(c.w, 1 / 10.f, 1 / 10.f, 3100, 3); s.col = mix(hex(0x070917), hex(0x131731), sat(0.45f + n)); s.spec = 0; return s; }); grupoFijo(m); m.use(FO); m.box(V3(-19, 32, 32), V3(3, 90, 90));
  int CA = m.mat(hondo(hierro(hop(0x464c66, 0.12f, 302)), -20, -4, 0.17f)); m.use(CA); m.group(); m.cap(V3(-13, -20, 19), V3(-13, 84, 19), 3.6f); for (float y : {12.f, 44.f}) m.cyl(V3(-13, y - 1.4f, 19), V3(-13, y + 1.4f, 19), 4.8f, 4.8f, 0.4f);
  auto ox = [](V3 w) { return 0.20f * sstep(1.4f, 0.5f, std::fabs(md(w.z + 4, 8) - 4)) - 0.10f; };
  int HB = m.mat(hondo(hierro(hop(0x666c7b, 0.34f, 303, ox)), -3.6f, -0.2f, 0.10f)), HO = m.mat(hondo(hierro(hop(0x545967, 0.42f, 304)), -3.4f, -0.6f, 0.08f)), RE = m.mat(hierro(hop(0x7b8190, 0.22f, 305)));
  // onda: toca una barra y la otra cada 8 unidades
  grupoFijo(m); m.use(HO); m.custom(V3(0, 32, 32), 72, [](V3 q) { int i = (int)std::floor(q.y / 8); float yc = q.y - i * 8 - 4, f = 0, w = 2 * PI / 16, ph = (i & 1) ? PI : 0; f = 3.2f * std::cos(w * q.z + ph); float df = -3.2f * w * std::sin(w * q.z + ph); float d = std::fabs(yc - f) / std::sqrt(1 + df * df); return caja2(d, q.x + 1.95f, 0.44f, 1.45f, 0.12f) * 0.85f; });
  grupoFijo(m); m.use(HB); m.custom(V3(0, 32, 32), 72, [](V3 q) { float y = md(q.y + 4, 8) - 4; float a = caja2(y, q.x + 1.7f, 0.72f, 2.0f, 0.18f); float z = md(q.z + 32, 64) - 32, yy = md(q.y + 32, 64) - 32; float b = caja2(z, q.x + 1.5f, 1.25f, 2.1f, 0.2f), c = caja2(yy, q.x + 1.5f, 1.15f, 2.1f, 0.2f); return std::min(a, std::min(b, c)); });
  m.use(RE); for (int i = 0; i < 8; i++) for (int j = 0; j < 8; j++) { if (j == 0) continue; m.group(); m.ell(V3(0.28f, i * 8, j * 8), V3(0.45f, 1.02f, 1.02f)); } for (int i = 0; i < 8; i++) { m.group(); m.ell(V3(0.55f, i * 8 + 4, 0), V3(0.5f, 0.95f, 0.95f)); }
}

// ---------- CHAPA_P: chapa antideslizante con eslabones en relieve, cruzados ----------
static float eslabones(V3 w, float& borde) {
  float y = wy(w.y), z = wz(w.z); int i = (int)std::floor(y / 8), j = (int)std::floor(z / 8); float a = y - i * 8 - 4, b = z - j * 8 - 4; if ((i + j) & 1) std::swap(a, b); float d = std::fabs(estadio(a, b, 1.75f, 1.85f)) - 0.50f; borde = d; return d;
}
static void chapa_p(Model& m, const std::string&, float) {
  auto H = mapa([](V3 w) { float d; eslabones(w, d); float h = 0.80f * sstep(0.34f, -0.28f, d); float y = std::fabs(dy(w.y)), z = std::fabs(dz(w.z)); h -= 0.9f * sstep(0.55f, 0.20f, std::min(y, z)); return h + 0.12f * F(w, 1 / 16.f, 1 / 16.f, 3200, 3); }, 8);
  auto ox = [](V3 w) { float d; eslabones(w, d); float y = std::fabs(dy(w.y)), z = std::fabs(dz(w.z)); return 0.12f * sstep(0.1f, 0.8f, d) - 0.55f * sstep(0.1f, -0.3f, d) + 0.40f * sstep(3.2f, 0.4f, std::min(y, z)) + 0.30f * F(w, 1 / 21.f, 1 / 21.f, 3205, 2) - 0.10f; }; MatFn hi = hierro(hop(0x4c5160, 0.20f, 310, ox));
  int PL = m.mat([=](const Ctx& c) {
    Surf s = hi(c); V3 w = cierra(c.w); float d; eslabones(w, d); float n = F(w, 1 / 22.f, 1 / 22.f, 3210, 3), g = F(w, 0.7f, 0.7f, 3211, 2); float top = sstep(0.05f, -0.30f, d), gra = sstep(0.0f, 0.5f, n + 0.25f * g) * sstep(-0.1f, 0.5f, d);   // grasa en lo hundido
    s.col = mix(s.col, hex(0x1c1518), gra * 0.62f); s.spec = mixf(s.spec, 0.5f, gra * 0.6f); s.col = mix(s.col, hex(0x9aa0ab) * (0.86f + 0.22f * g + 0.25f * n), top * (0.62f + 0.3f * n)); s.metal = std::max(s.metal, top * 0.6f); s.spec = std::max(s.spec, top * 0.6f); s.gloss = mixf(s.gloss, 26, top); return s; });
  grupoFijo(m); m.use(PL); relieve(m, [=](V3 q) { return H(q); }, 1.2f, 1.9f);
  int RE = m.mat(hierro(hop(0x7a808d, 0.22f, 311))); m.use(RE);
  for (float y : {24.f, 40.f, 56.f, 8.f}) for (float z : {0.f}) { remache(m, -0.05f, y, z + 1.7f, 0.75f, 0.5f); remache(m, -0.05f, y, z - 1.7f, 0.75f, 0.5f); }
}

// ---------- CINTA: listones de madera sobre cadena, con planchuelas y tope de hierro ----------
static void cinta(Model& m, const std::string&, float) {
  int FO = m.mat([](const Ctx&) { Surf s; s.col = hex(0x0c0a11); s.spec = 0; return s; }); grupoFijo(m); m.use(FO); m.box(V3(-10, 32, 32), V3(3, 90, 90));
  auto H = mapa([](V3 w) { float z = wz(w.z); int r = (int)std::floor(z / 8); float u = z - r * 8 - 4, y = wy(w.y), sd = h1(r, 3301); Veta v = veta(u, y, 64, sd, 0.8f, 3.4f); float ca = 3.30f - 0.35f * sat(LV(u > 0 ? 4.f : -4.f, y, 64, 1, 0.16f, sd + 5)) - 0.10f * LV(u > 0 ? 4.f : -4.f, y, 64, 1, 0.6f, sd + 6); return 0.30f * hs(r, 3302) - 0.03f * u * u - 6.5f * sstep(ca - 0.15f, ca + 0.35f, std::fabs(u)) + 0.16f * (v.t - 0.5f) - 0.25f * sstep(0.3f, 0.8f, F(w, 1 / 6.f, 1 / 2.f, 3303, 2)); }, 8);
  int MA = m.mat([=](const Ctx& c) {
    Surf s; V3 w = cierra(c.w); int r = (int)std::floor(w.z / 8); float u = w.z - r * 8 - 4, sd = h1(r, 3301); Veta v = veta(u, w.y, 64, sd, 0.8f, 3.4f); float n = F(w, 1 / 13.f, 1 / 32.f, 3310, 3), g = N(w, 2.1f, 2.1f, 3311); float x = v.t * 0.72f + 0.10f + 0.20f * n + 0.05f * g + 0.22f * (h1(r, 3312) - 0.5f);
    s.col = mix(rampa(x, {hex(0x2d2019), hex(0x5a4028), hex(0x86643c), hex(0xb18a56)}), rampa(x, {hex(0x2a2424), hex(0x514641), hex(0x7b6c5d), hex(0xa6957c)}), 0.25f + 0.5f * h1(r, 3313)); float mel = sstep(0.30f, 0.52f, F(w, 1 / 9.f, 1 / 7.f, 3314, 3)); s.col = mix(s.col, hex(0x2a140c), mel * 0.70f);   // jugo pegado
    s.col = s.col * (1 - 0.35f * sstep(2.0f, 3.2f, std::fabs(u))); s.col = mix(s.col, hex(0x100c12), sstep(-0.7f, -2.4f, c.w.x)); s.spec = mixf(0.06f, 0.45f, mel); s.gloss = 18; s.bump = 0.08f * v.t; return s; });
  grupoFijo(m); m.use(MA); relieve(m, [=](V3 q) { return H(q); }, 0.8f, 2.6f);
  int CA = m.mat(hondo(hierro(hop(0x5a5f6b, 0.45f, 320)), -7, -2, 0.30f)), PL = m.mat(hierro(hop(0x616776, 0.38f, 321))), BU = m.mat(hierro(hop(0x838996, 0.22f, 322))), TO = m.mat(hierro(hop(0x565c6b, 0.34f, 323)));
  for (float y : {9.f, 55.f}) for (int r = 0; r < 8; r++) { float z = r * 8 + 4; m.use(CA); m.group(); m.cyl(V3(-2.6f, y - 3.1f, z + 4), V3(-2.6f, y + 3.1f, z + 4), 1.35f, 1.35f, 0.2f); m.use(PL); m.group(); m.box(V3(0.55f, y, z), V3(0.55f, 3.4f, 2.45f), M3(), 0.25f); m.use(BU); for (int s = -1; s <= 1; s += 2) { m.group(); m.cyl(V3(0.9f, y + s * 1.9f, z), V3(1.75f, y + s * 1.9f, z), 1.0f, 0.9f, 0.18f); } }
  // topes: angulo de hierro cada cuatro listones, es lo que marca el avance
  for (int r : {1, 5}) { float z = r * 8 + 4; m.use(TO); grupoFijo(m); m.box(V3(1.5f, 32, z - 1.5f), V3(1.5f, 60, 0.62f), M3(), 0.2f); m.box(V3(0.5f, 32, z + 0.3f), V3(0.55f, 60, 2.1f), M3(), 0.2f).k(0.5f); m.use(BU); for (float y : {20.f, 32.f, 44.f}) remache(m, 1.0f, y, z + 1.0f, 0.95f, 0.7f); }
  int BG = m.mat(bagazo(0x4a3222, 0xa5844e)); m.use(BG); for (int k = 0; k < 34; k++) { float y = 64 * h1(k, 3330), z = 64 * h1(k, 3331), a = 6.28f * h1(k, 3332), l = 1.2f + 1.9f * h1(k, 3333), q = hs(k, 3334); V3 p(0, y, z), d(0, std::cos(a) * l, std::sin(a) * l), t(0, -std::sin(a) * q, std::cos(a) * q); auto al = [&](V3 v) { v.x = std::max(H(v), -0.4f) + 0.22f; return v; }; m.group(); m.bez(al(p - d), al(p + t * 1.4f), al(p + d), 0.30f, 0.20f); }
}

// ---------- TRAMPILLA: dos hojas de chapa pintada con espiga en relieve, marco, bisagras y argollas ----------
static void trampilla(Model& m, const std::string&, float) {
  auto espiga = [](V3 w) { float y = wy(w.y) - 32, z = wz(w.z); float t = md(z + std::fabs(y) * 0.8f, 8) - 4; return std::fabs(t) * 0.78f - 0.72f; };
  auto cuenco = [](V3 w) { float y = std::fabs(wy(w.y) - 32) - 8.5f, z = wz(w.z) - 32; return std::hypot(y, z) - 5.2f; };
  auto hoja = [](V3 w) { float y = std::fabs(wy(w.y) - 32), z = std::fabs(wz(w.z) - 32); return std::max(std::max(y - 25.6f, 0.45f - y), z - 25.6f); };   // <0 adentro de la hoja
  auto H = mapa([=](V3 w) { float e = hoja(w), d = espiga(w), cu = cuenco(w); float lis = std::max(sstep(-3.0f, -2.2f, e), sstep(1.6f, 0.8f, cu)); float h = 0.55f * sstep(0.30f, -0.30f, d) * (1 - lis); h += 0.40f * sstep(-2.4f, -2.8f, e) * 0 + 0.35f * sstep(0.9f, 0.4f, std::fabs(cu - 0.4f)); h -= 1.9f * sstep(0.1f, -0.9f, cu); h -= 2.4f * sstep(-0.35f, 0.15f, e); return h + 0.18f * F(w, 1 / 20.f, 1 / 20.f, 3400, 2); }, 8);
  std::vector<Gota> v; auto ox = [=](V3 w) { return 0.35f * sstep(-1.8f, -0.2f, hoja(w)) + 0.4f * sstep(0.6f, -0.4f, cuenco(w)); }; auto tono = [](V3 w) { return hex(0x24483f) * (0.95f + 0.35f * F(w, 1 / 18.f, 1 / 18.f, 3401, 3)); }; auto cob = [=](V3 w) { return 1 - 0.97f * sstep(0.12f, -0.30f, espiga(w)) * sstep(-2.2f, -3.0f, hoja(w)) * sstep(1.0f, 1.4f, cuenco(w)); };
  int PL = m.mat(hondo(pintado(hop(0x5e6473, 0.26f, 330, ox), cob, tono, 0.16f), -3.0f, -1.2f, 0.16f)); grupoFijo(m); m.use(PL); relieve(m, [=](V3 q) { return H(q); }, 1.2f, 1.9f);
  // marco: angulo remachado que forma la grilla del montacargas
  int FR = m.mat(hierro(hop(0x565c6b, 0.32f, 331))), RE = m.mat(hierro(hop(0x7a808e, 0.22f, 332))), AR = m.mat(hierro(hop(0x6f7583, 0.18f, 333))); m.use(FR); grupoFijo(m); m.custom(V3(0, 32, 32), 72, [](V3 q) { float y = std::fabs(dy(q.y)), z = std::fabs(dz(q.z)); float a = caja2(y, q.x + 1.1f, 5.4f, 2.2f, 0.35f), b = caja2(z, q.x + 1.1f, 5.4f, 2.2f, 0.35f); float d = std::min(a, b); float g = std::min(y, z); return std::max(d, -caja2(g, q.x - 1.1f, 0.35f, 0.7f, 0.1f)); });
  m.use(RE); for (int i = 0; i < 8; i++) { float a = i * 8 + 4; remache(m, 1.05f, 0 + 3.0f, a, 1.05f); remache(m, 1.05f, 61.0f, a, 1.05f); remache(m, 1.05f, a, 3.0f, 1.05f); remache(m, 1.05f, a, 61.0f, 1.05f); }
  m.use(FR); for (int s = -1; s <= 1; s += 2) for (float z : {17.f, 47.f}) { float y = 32 + s * 25.4f; for (int k = -1; k <= 1; k++) { m.group(); m.cyl(V3(0.7f, y, z + k * 3.1f - 1.4f), V3(0.7f, y, z + k * 3.1f + 1.4f), 1.75f, 1.75f, 0.25f); } m.group(); m.box(V3(0.35f, y - s * 4.0f, z), V3(0.45f, 3.4f, 3.6f), M3(), 0.3f); m.use(RE); for (int q = -1; q <= 1; q += 2) remache(m, 0.8f, y - s * 4.8f, z + q * 2.0f, 0.85f); m.use(FR); }
  for (int s = -1; s <= 1; s += 2) { float y = 32 + s * 8.5f; m.use(AR); m.group(); m.tor(V3(-0.45f, y, 31.2f), norm(V3(1, 0, 0.10f)), 3.25f, 0.72f); m.use(FR); m.group(); m.cyl(V3(-0.6f, y - 1.5f, 35.0f), V3(-0.6f, y + 1.5f, 35.0f), 1.05f, 1.05f, 0.2f); }
}

// ---------- LOSA: piedra oscura biselada con un eslabon tallado ----------
static void losa(Model& m, const std::string&, float) {
  auto es = [](V3 w) { float a = dy(w.y - 32), b = dz(w.z - 32); float c = 0.70710678f, p = (a + b) * c, q = (b - a) * c; return estadio(p, q, 8.5f, 8.2f); };
  auto gri = mapa([](V3 w) { V3 q = w; q.y += 1.6f * F(w, 0.12f, 0.12f, 3500, 2); q.z += 1.6f * F(w, 0.12f, 0.12f, 3501, 2); Cel c = W(q, 1 / 32.f, 1 / 32.f, 3502, 1.0f); float d = c.f2 - c.f1; return sstep(0.045f, 0.0f, d) * sstep(-0.25f, 0.25f, F(w, 1 / 20.f, 1 / 20.f, 3503, 2)); }, 8);
  auto H = mapa([=](V3 w) {
    float y = 32 - std::fabs(dy(w.y - 32)), z = 32 - std::fabs(dz(w.z - 32)), b = std::min(y, z); float mel = sstep(0.15f, 0.6f, F(w, 1 / 5.f, 1 / 5.f, 3510, 3)); float r = 1.0f + 1.5f * mel; float h = -1.5f * std::pow(sat(1 - b / r), 1.6f) - 1.6f * sstep(0.75f, 0.25f, b);
    float e = es(w); float an = std::fabs(e) - 0.0f; h -= 1.75f * std::pow(sat(1 - (an / 2.55f) * (an / 2.55f)), 0.75f); h -= 0.55f * sstep(0.62f, 0.10f, std::fabs(std::fabs(e) - 4.3f)); float ma = std::fabs(b - 5.0f); h -= 0.50f * sstep(0.60f, 0.10f, ma) * sstep(5.6f, 6.2f, e);
    Cel c = W(w, 1 / 7.f, 1 / 7.f, 3511); h += 0.30f * F(w, 1 / 9.f, 1 / 9.f, 3512, 4) - 0.18f * sstep(0.25f, 0.0f, c.f1) - 0.7f * gri(w); return h; }, 8);
  int PI_ = m.mat([=](const Ctx& c) {
    Surf s; V3 w = cierra(c.w); float n = F(w, 1 / 13.f, 1 / 13.f, 3520, 4), g = F(w, 0.8f, 0.8f, 3521, 3), p = N(w, 2.4f, 2.4f, 3522), e = es(w); float y = 32 - std::fabs(dy(w.y - 32)), z = 32 - std::fabs(dz(w.z - 32)), b = std::min(y, z);
    s.col = rampa(0.42f + 0.30f * n + 0.20f * g + 0.07f * p, {hex(0x1c1f2b), hex(0x2e3240), hex(0x454957), hex(0x636571)}); float cla = sstep(0.62f, 0.8f, N(w, 1.5f, 1.5f, 3523)); s.col = mix(s.col, hex(0x8a8580), cla * 0.35f);
    float fon = sstep(1.9f, 0.4f, std::fabs(e)); s.col = mix(s.col, mix(hex(0x14141d), hex(0x7a756d), sat(0.30f + 0.9f * F(w, 0.35f, 0.35f, 3524, 3))), fon * 0.34f);   // polvo en el tallado
    s.col = mix(s.col, hex(0x100e15), std::max(sstep(0.9f, 0.3f, b), gri(w) * 0.8f)); s.spec = 0.16f + 0.10f * n; s.gloss = 16; s.bump = 0.05f * g + 0.02f * p; return s; });
  grupoFijo(m); m.use(PI_); relieve(m, [=](V3 q) { return H(q); }, 0.5f, 1.9f);
}

// ---------- ESCALON_M: cuatro escalones de 16, canto claro arriba, tabla con raspones ----------
static void escalon_m(Model& m, const std::string&, float) {
  // u = distancia desde el canto de arriba del escalon hacia abajo
  auto baja_ = [](V3 w, int& r) { float z = 64 - wz(w.z); r = (int)std::floor(z / 16) & 3; return z - std::floor(z / 16) * 16; };
  auto H = mapa([=](V3 w) { int r; float u = baja_(w, r), y = wy(w.y), sd = 0.21f + r * 0.23f; float h; Veta v = veta(u, y, 64, sd, 0.8f, 7);
    float gas = 0.7f * sstep(0.1f, 0.7f, F(w, 1 / 11.f, 1 / 64.f, 3600 + r, 3)); if (u < 3.0f) { float t = (u - 1.4f) / 1.65f; h = 1.15f + 0.7f * std::sqrt(std::max(0.f, 1 - t * t)) - 0.35f * gas * sstep(1.6f, 0.f, u); } else h = 0.25f * std::sin(u * 0.35f) * 0.3f - 1.2f * sstep(15.3f, 15.9f, u);
    float ju = r == 1 ? 9.4f : (r == 3 ? 10.6f : -9); if (ju > 0) h -= 0.9f * sstep(0.45f, 0.1f, std::fabs(u - ju - 0.3f * LV(1, y, 64, 1, 0.1f, sd + 3))); return h + 0.12f * (v.t - 0.5f); }, 8);
  int MA = m.mat([=](const Ctx& c) {
    Surf s; V3 w = cierra(c.w); int r; float u = baja_(w, r), sd = 0.21f + r * 0.23f; bool na = u < 3.05f; Veta v = veta(na ? u + 40 : u, w.y, 64, na ? sd + 0.4f : sd, 0.8f, 7); float n = F(w, 1 / 14.f, 1 / 9.f, 3610, 3), g = N(w, 2.2f, 2.2f, 3611); float x = v.t * 0.70f + 0.14f + 0.14f * n + 0.05f * g + 0.10f * hs(r, 3612);
    if (na) { s.col = rampa(x + 0.10f, {hex(0x50382a), hex(0x82603f), hex(0xad875a), hex(0xd3b082)}); float so = sstep(2.1f, 3.0f, u); s.col = s.col * (1 - 0.45f * so); s.spec = 0.16f; }
    else { s.col = rampa(x, {hex(0x271815), hex(0x482d22), hex(0x6b452f), hex(0x8f6444)}); s.col = s.col * (0.66f + 0.34f * sstep(3.0f, 6.0f, u)); float ras = sstep(0.40f, 0.75f, N(w, 1 / 5.f, 1.3f, 3613)) * sstep(5, 7, u) * sstep(15, 11, u); s.col = mix(s.col, hex(0x9c7a5a), ras * 0.40f); float mug = sstep(10, 15.5f, u + 2.5f * F(w, 0.15f, 0.1f, 3614, 2)); s.col = mix(s.col, hex(0x1d1416), mug * 0.55f); s.spec = 0.05f; }
    s.gloss = 14; s.bump = 0.06f * v.t; return s; });
  grupoFijo(m); m.use(MA); relieve(m, [=](V3 q) { return H(q); }, 2.9f, 2.4f);
  int CL = m.mat(hierro(hop(0x4d515d, 0.5f, 340))); m.use(CL); int k = 0; for (int r = 0; r < 4; r++) for (int i = 0; i < 4; i++) { k++; float y = i * 16 + 8 + 2.5f * hs(k, 3620), z = 64 - r * 16 - 7.2f - 0.5f * hs(k, 3621); m.group(); m.cyl(V3(-0.5f, y, z), V3(0.22f, y, z), 0.70f, 0.6f, 0.08f); }
}

// ---------- ESCALON_P: cuatro escalones de piedra, canto gastado y claro, sillares salteados ----------
static void escalon_p(Model& m, const std::string&, float) {
  auto baja_ = [](V3 w, int& r) { float z = 64 - wz(w.z); r = (int)std::floor(z / 16) & 3; return z - std::floor(z / 16) * 16; };
  static const float jun[4][2] = {{13, 45}, {29, 61}, {5, 37}, {21, 53}};
  auto H = mapa([=](V3 w) { int r; float u = baja_(w, r), y = wy(w.y); float dj = 99; for (float j : jun[r]) dj = std::min(dj, std::fabs(dy(y - j - 0.35f * F(w, 0.05f, 0.2f, 3700, 2)))); float h, n = F(w, 1 / 6.f, 1 / 5.f, 3701, 4), mel = sstep(0.15f, 0.65f, F(w, 1 / 6.f, 1 / 16.f, 3702 + r, 3));
    float al = 3.5f - 0.7f * mel; if (u < al) { float t = u / al; h = 1.7f * std::pow(sat(1 - std::pow(std::fabs(t * 2 - 0.9f), 3.0f) * 0.8f), 0.6f) - 0.8f * mel * sstep(1.8f, 0.f, u); } else h = 0.15f - 1.6f * sstep(15.0f, 15.8f, u);
    h -= 1.0f * sstep(0.60f, 0.15f, dj) + 0.35f * sstep(1.5f, 0.4f, dj); return h + 0.30f * n; }, 8);
  int PI_ = m.mat([=](const Ctx& c) {
    Surf s; V3 w = cierra(c.w); int r; float u = baja_(w, r); float dj = 99; int bl = r * 2; for (int k = 0; k < 2; k++) { float d = dy(w.y - jun[r][k]); dj = std::min(dj, std::fabs(d)); if (d > 0 && d < 32) bl = r * 2 + k; } float n = F(w, 1 / 10.f, 1 / 8.f, 3710, 4), g = F(w, 0.7f, 0.7f, 3711, 3), p = N(w, 2.3f, 2.3f, 3712);
    float x = 0.44f + 0.26f * n + 0.20f * g + 0.07f * p + 0.18f * (h1(bl, 3713) - 0.5f); if (u < 3.6f) { s.col = rampa(x + 0.08f, {hex(0x5a524e), hex(0x857a6e), hex(0xada08c), hex(0xd2c6ac)}); s.col = s.col * (1 - 0.45f * sstep(2.5f, 3.6f, u)); }
    else { s.col = rampa(x, {hex(0x2a2629), hex(0x474145), hex(0x67605e), hex(0x8a8279)}) * (0.52f + 0.48f * sstep(3.4f, 6.6f, u)); float mus = sstep(0.10f, 0.30f, F(w, 1 / 8.f, 1 / 8.f, 3714, 2) + 0.055f * (u - 12.5f) + 0.12f * g) * sstep(7, 11, u); s.col = mix(s.col, rampa(0.5f + 0.5f * g, {hex(0x1a2618), hex(0x2f4021), hex(0x4a5a2a)}), mus * 0.82f); }
    s.col = mix(s.col, hex(0x17131a), sstep(0.62f, 0.2f, dj) * 0.85f); s.spec = 0.08f; s.gloss = 10; s.bump = 0.06f * g + 0.02f * p; return s; });
  grupoFijo(m); m.use(PI_); relieve(m, [=](V3 q) { return H(q); }, 2.8f, 2.4f);
}

int main(int c, char** v) { return correr(c, v, muro("PISOS", 64, 64), {{"TABLON", tablon}, {"REJILLA", rejilla}, {"CHAPA_P", chapa_p}, {"CINTA", cinta}, {"TRAMPILLA", trampilla}, {"LOSA", losa}, {"ESCALON_M", escalon_m}, {"ESCALON_P", escalon_p}}); }
