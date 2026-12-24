// Paredes de 64x128 sobre ladrillo: LADRILLO_H, VENTANA, CANOS.
// q: dither=0.022 contrast=1.05 sat=1.08 sharpen=0.35
#include "muro_ladrillo.hpp"
#include "materiales.hpp"
using namespace pw;
// distancia a una linea quebrada en el plano de la pared; t = avance 0..1
struct Linea { std::vector<V3> p; };
static float dLinea(const Linea& l, float y, float z, float* t = nullptr) { float b = 1e9; int n = (int)l.p.size() - 1; for (int i = 0; i < n; i++) { float ay = l.p[i].y, az = l.p[i].z, by = l.p[i + 1].y - ay, bz = l.p[i + 1].z - az, py = dy(y - ay), pz = z - az; float k = sat((py * by + pz * bz) / (by * by + bz * bz)); float d = std::hypot(py - by * k, pz - bz * k); if (d < b) { b = d; if (t) *t = (i + k) / n; } } return b; }
// ---------- melaza que baja de una grieta ----------
static void ladrilloH(Model& m, const std::string&, float) {
  std::vector<Linea> G = {{{V3(0, 16, 121), V3(0, 21, 115), V3(0, 20, 111), V3(0, 27, 106), V3(0, 31, 107.5f), V3(0, 36, 101), V3(0, 41, 102), V3(0, 46, 95)}}, {{V3(0, 27, 106), V3(0, 29, 112), V3(0, 33, 116), V3(0, 34, 122)}}, {{V3(0, 36, 101), V3(0, 35, 96), V3(0, 38, 91)}}};
  auto gri = mapa([=](V3 w) { float d = 1e9; for (auto& l : G) { float t; float e = dLinea(l, w.y + 0.8f * F(w, 0.3f, 0.3f, 1701, 2), w.z + 0.8f * F(w, 0.3f, 0.3f, 1702, 2), &t); d = std::min(d, e - (0.95f * std::sin(PI * sat(t * 0.92f + 0.05f)) + 0.05f)); } return sstep(0.25f, -0.35f, d); }, 6);
  // hilos: y0, z0, largo, radio arriba, radio abajo
  struct Hilo { float y, z, z1, r0, r1, dv; }; std::vector<Hilo> H = {{30, 105, 1, 2.2f, 2.9f, 1.5f}, {22.5f, 110, 45, 1.3f, 2.1f, -1.6f}, {38, 100, 60, 1.5f, 2.2f, 1.8f}, {33.5f, 86, 24, 1.5f, 2.2f, 6.0f}, {44, 97, 78, 1.0f, 1.6f, 0.8f}, {27.0f, 74, 33, 1.3f, 1.7f, -4.2f}, {17.5f, 116, 90, 0.8f, 1.5f, -1.0f}};
  auto cam = [=](const Hilo& h, float t) { float z = mixf(h.z, h.z1, t); return V3(1.15f, h.y + h.dv * std::sin(PI * 0.5f * sat(t * 1.6f)) + 1.5f * gn(z * 0.065f, h.y, 0, 0, 1710) + 0.35f * gn(z * 0.3f, h.y, 0, 0, 1711), z); };
  std::vector<Linea> L_; for (auto& h : H) { Linea l; for (int i = 0; i <= 10; i++) l.p.push_back(cam(h, i / 10.f)); L_.push_back(l); }
  auto hal = mapa([=](V3 w) { float d = 1e9; for (auto& l : L_) d = std::min(d, dLinea(l, w.y, w.z)); d += 1.6f * F(w, 0.2f, 0.12f, 1712, 3); float ch = std::hypot(dy(w.y - 32) * 0.55f, std::max(0.f, w.z - 1)) - 9; return std::max(sstep(5.5f, 1.8f, d) * 0.72f, sstep(4, 0, ch + 3 * F(w, 0.15f, 0.15f, 1713, 2)) * 0.75f); }, 4);
  MuroOp o; o.sd = 0; o.cal = 0.7f; o.hueco = [=](V3 w) { return gri(w); }; o.mancha = [=](V3 w) { return 0.80f * hal(w); }; muroLadrillo(m, o);
  // la melaza es una lamina espesa: union suave de todos los hilos, mas alta en el medio y con gota en la punta
  auto E = mapa([=](V3 w) {
    float e = 1e9; for (size_t i = 0; i < H.size(); i++) { float t; float d = dLinea(L_[i], w.y, w.z, &t); const Hilo& h = H[i]; float go = std::exp(-std::pow((t - 0.955f) / 0.055f, 2.f) * (h.z - h.z1) / 60); float r = mixf(h.r0, h.r1, t) * (1 + 0.16f * gn(w.z * 0.07f + h.y, 0.5f, 0, 0, 1722)) + (h.z1 > 2 ? 0.75f * go : 0.f); e = smin(e, d - r, 1.6f); }
    for (float t : {0.12f, 0.36f, 0.58f, 0.84f}) { const Linea& l = G[0]; int n = (int)l.p.size() - 1; float a = t * n; int i = (int)a; V3 p = mix(l.p[i], l.p[i + 1], a - i); e = smin(e, std::hypot(dy(w.y - p.y) * 0.62f, w.z - p.z + 0.8f) - 1.25f, 2.0f); }
    float u = dy(w.y - 32); float ch = w.z - (5.2f + 1.3f * std::cos(u * 0.42f) + 1.3f * gn(u * 0.21f, 1.5f, 0, 0, 1731)) + 0.017f * u * u; return smin(e, ch * 0.8f, 3.0f); }, 8);
  auto alt = [=](float y, float z) { float e = E(y, z); return e >= 0 ? -1.5f * sat(e * 2) : 2.5f * std::sqrt(sat(-e / 2.6f)) * (1 + 0.10f * gn(z * 0.12f, y * 0.1f, 0, 0, 1735)); };
  int ME = m.mat([=](const Ctx& c) { Surf s; V3 w = c.w; float e = -E(w), n = F(w, 0.12f, 0.05f, 1720, 3); float bo = sstep(0.95f, 0.10f, e); V3 k = rampa(0.16f + 0.24f * n + 0.66f * bo, {hex(0x1a0a08), hex(0x34150b), hex(0x6e360c), hex(0xb06a16)}); s.col = k; s.spec = 0.34f * (0.18f + 0.82f * sstep(6, 16, w.z)); s.gloss = 60; return s; });
  grupoFijo(m); m.use(ME); m.custom(V3(0, 32, 64), 95, [=](V3 q) { float a = q.x - 5.2f; if (a > 1) return a; return (q.x - 0.9f - alt(wy(q.y), clampf(q.z, 0.1f, 127.9f))) * 0.40f; });
}
// ---------- ventana encendida ----------
static void ventana(Model& m, const std::string&, float) {
  const float C = 32, HW = 17.5f, Z0 = 42, Z1 = 88, SUBE = 6.5f; const float R = (HW * HW + SUBE * SUBE) / (2 * SUBE), ZC = Z1 + SUBE - R;   // arco rebajado
  auto fuera = [=](float y, float z) { float a = std::fabs(dy(y - C)) - HW, b = Z0 - z, c = std::hypot(dy(y - C), std::max(0.f, z - ZC)) - R; return std::max(std::max(a, b), z > ZC ? c : -99.f); };   // <0 = adentro del vano
  MuroOp o; o.cal = 0.6f; o.sin = [=](float y, float z) { bool d = std::fabs(dy(y - C)) < HW + 3.5f; float t = std::hypot(dy(y - C), std::max(0.f, z - ZC)); return (d && z > Z0 - 5 && z < Z1) || (z > ZC && t < R + 9.5f && z > Z1 - 3 && d) ; }; 
  o.mancha = [=](V3 w) { float f = fuera(w.y, w.z); return 0.45f * sstep(9, 0, w.z < Z0 ? 99 : f) * sstep(Z1 - 10, Z1 + 12, w.z) + (w.z < Z0 ? 0.35f * sstep(24, 2, Z0 - w.z) * sstep(0.1f, 0.6f, N(w, 0.3f, 1 / 32.f, 1741)) * sstep(HW + 5, HW - 2, std::fabs(dy(w.y - C))) : 0.f); }; o.vano = [=](float y, float z) { return fuera(y, z); }; muroLadrillo(m, o);
  // jambas de ladrillo entero y arco de ladrillos parados
  int BR = m.mat([=](const Ctx& c) { Surf s; float n = vnoise(c.l * 0.45f) * 0.6f + 0.4f * vnoise(c.l * 1.3f), g = vnoise(c.l * 2.4f); int k = (int)std::lround(c.t * 0) + 1; (void)k; V3 a = tonoLadrillo(900 + (int)std::floor(wy(c.w.y) / 4) + 31 * (int)std::floor(wz(c.w.z) / 8)); a = a * (1 + 0.32f * n + 0.10f * g); s.col = mugre(c.w, a, o, 0) * 0.95f; s.bump = 0.10f * g + 0.10f * n; s.spec = 0.05f; s.gloss = 7; return s; });
  for (int i = 0; i < 6; i++) for (int s = 0; s < 2; s++) { float z = Z0 - 2 + i * 8 + 4.0f, w = (i & 1) ? 2.4f : 1.6f; float y = s ? C + HW + 0.4f + w : C - HW - 0.4f - w; int k = 60 + i * 2 + s; m.group(); m.use(BR); rel(m.box(V3(-1.2f + 0.3f * hs(k, 3), y, z), V3(2.8f, w, 3.45f), rotX(hs(k, 4) * 1.2f) * rotZ(hs(k, 5) * 1.5f), 0.5f), 0.6f, [=](V3 l) { return 0.30f * LF(l.y * 0.3f, l.z * 0.3f, k, 2) - 0.4f * sstep(0.45f, 0.75f, L(l.y * 0.8f, l.z * 0.8f, k + 3.f)); }); }
  { float a0 = std::asin((HW + 3) / R); int n = 13; for (int i = 0; i < n; i++) { float a = -a0 + (i + 0.5f) * 2 * a0 / n; int k = 90 + i; float rr = R + 4.4f; V3 p(-0.6f + 0.35f * hs(k, 3), C + std::sin(a) * rr, ZC + std::cos(a) * rr); m.group(); m.use(BR); rel(m.box(p, V3(2.6f, R * a0 / n - 0.30f + 0.12f, 4.0f), rotX(-a * 180 / PI), 0.45f), 0.6f, [=](V3 l) { return 0.28f * LF(l.y * 0.35f, l.z * 0.3f, k, 2) - 0.35f * sstep(0.45f, 0.75f, L(l.y * 0.8f, l.z * 0.8f, k + 3.f)); }); } }
  // alfeizar de piedra
  int PI_ = m.mat([=](const Ctx& c) { Surf s; float n = F(c.w, 0.12f, 0.2f, 1750, 4), g = N(c.w, 1.8f, 1.8f, 1751); s.col = mugre(c.w, mix(hex(0x5d5460), hex(0x8d8480), sat(0.5f + 0.6f * n + 0.12f * g)), o, 0); s.bump = 0.08f * g; s.spec = 0.06f; return s; });
  m.group(); m.use(PI_); rel(m.box(V3(1.4f, C, Z0 - 2.6f), V3(4.2f, HW + 4.5f, 2.3f), rotY(5), 0.6f), 0.5f, [](V3 l) { return 0.25f * LF(l.y * 0.2f, l.z * 0.4f, 5.5f, 3) - 0.35f * sstep(0.5f, 0.8f, L(l.y * 0.5f, l.x * 0.5f, 8.f)); });
  // fondo del vano y vidrios: 4 x 5 panos
  int HF = m.mat(hierro(hop(0x3c3a42, 0.52f, 40)));
  const float PX = -3.2f; float cw = 2 * HW / 4, ch = 10.4f; auto pano = [=](float y, float z, int& i, int& j) { i = (int)std::floor((dy(y - C) + HW) / cw); j = (int)std::floor((z - Z0) / ch); return i * 7 + j; };
  int VI = m.mat([=](const Ctx& c) {
    Surf s; V3 w = c.w; int i, j; int k = pano(w.y, w.z, i, j); float y = dy(w.y - C), z = w.z - Z0; float u = (y + HW) / cw - i, v = z / ch - j; float q = h1(k, 1760); float r = std::hypot(y / 19, (z - 20) / 30); float sucio = F(w, 0.14f, 0.12f, 1761, 4), pol = N(w, 0.9f, 0.9f, 1762); float bo = std::min(std::min(u, 1 - u) * cw, std::min(v, 1 - v) * ch);
    float l = 0.80f - 0.42f * r + 0.20f * (q - 0.5f) + 0.20f * sucio + 0.06f * pol - 0.26f * sstep(2.2f, 0.4f, bo) - 0.10f * sstep(0.2f, 0.9f, v) ;
    float viga = std::min(std::fabs(z - 30 - 0.55f * y) , std::fabs(y + 7.0f)); l -= 0.22f * sstep(1.9f, 1.0f, viga);   // tirantes del galpon, a contraluz
    s.col = rampa(l, {hex(0x4a0a08), hex(0xa8200a), hex(0xd8440c), hex(0xf47a14), hex(0xffa92a), hex(0xffd450)}); s.emit = 1.25f; 
    bool roto = (k == 1 * 7 + 3); if (roto || k == 2 * 7) { float a = u * cw, b = v * ch; if (k == 14) { a = cw - a; b = ch - b; } float d = std::max(b - 6.6f + 0.55f * a + 1.1f * std::fabs(md(a * 0.45f, 1) - 0.5f) * 2, a - 6.8f); if (d < 0) s.col = rampa(l + 0.42f, {hex(0xd8440c), hex(0xffa92a), hex(0xffdc5a), hex(0xfff0a8)}); else if (d < 0.45f) s.col = hex(0x8a1808); }
    if (k == 3 * 7 + 1) { s.col = mix(hex(0x3a2e30), hex(0x5a4a46), sat(0.5f + sucio)); s.emit = 0; }   // pano tapado con chapa
    s.spec = 0; return s; });
  m.group(); m.use(VI); m.box(V3(PX - 1, C, (Z0 + Z1) / 2 + 4), V3(1, HW + 2, (Z1 - Z0) / 2 + 9));
  m.group(); m.use(HF); for (int i = 1; i < 4; i++) m.box(V3(PX + 0.5f, C - HW + i * cw, (Z0 + Z1) / 2 + 3), V3(0.75f, i == 2 ? 0.95f : 0.55f, 27), M3(), 0.2f); for (int j = 1; j < 5; j++) m.box(V3(PX + 0.5f, C, Z0 + j * ch), V3(0.75f, HW + 1, 0.55f), M3(), 0.2f);
  m.group(); for (int s = 0; s < 2; s++) m.box(V3(PX + 0.8f, C + (s ? 1 : -1) * (HW - 0.5f), (Z0 + Z1) / 2 + 1), V3(1.3f, 1.0f, 26), M3(), 0.3f); m.box(V3(PX + 0.8f, C, Z0 + 0.6f), V3(1.3f, HW, 1.1f), M3(), 0.3f);
  m.custom(V3(PX + 0.8f, C, Z1 + 3), HW + 4, [=](V3 q) { float d = std::fabs(std::hypot(q.y - C, q.z - ZC) - R + 0.7f) - 1.0f; if (q.z < ZC) d = 9; return std::max(std::max(d, std::fabs(q.x - PX - 0.8f) - 1.3f), std::fabs(q.y - C) - HW - 0.5f); });
  // resplandor sobre las jambas y el alfeizar
  m.light(V3(3.5f, C, 60), V3(1, 0.46f, 0.12f), 30, 1.0f); m.light(V3(6, C - 9, Z0 + 3), V3(1, 0.46f, 0.12f), 16, 1.2f); m.light(V3(6, C + 9, Z0 + 3), V3(1, 0.46f, 0.12f), 16, 1.2f);
}
// ---------- canios de cobre y hierro ----------
static void volante(Model& m, int mat, int eje, V3 c, float R, float giro) { m.group(); m.use(mat); m.tor(c, V3(1, 0, 0), R, R * 0.17f); for (int i = 0; i < 5; i++) { float a = giro + i * 2 * PI / 5; m.cap(c + V3(-0.5f, 0, 0), c + V3(0, std::cos(a) * R, std::sin(a) * R), R * 0.10f + 0.12f).k(0.3f); } m.group(); m.use(eje); m.cyl(c - V3(3.5f, 0, 0), c + V3(0.8f, 0, 0), R * 0.20f, -1, 0.3f); }
static void canos(Model& m, const std::string&, float) {
  MuroOp o; o.oscuro = 0.38f; o.hollin = 1.1f; o.cal = 0; o.sd = 3; std::vector<Gota> ve = {{14, 103, 30, 2.6f, 1}, {11.8f, 103, 18, 1.2f, 0.9f}, {16.4f, 40, 26, 1.8f, 1}, {13, 40, 34, 1.4f, 0.9f}, {14, 62, 14, 2.4f, 0.8f}, {31, 109, 12, 2.2f, 0.9f}, {63, 109, 14, 2.4f, 0.9f}, {3, 109, 9, 1.2f, 0.8f}, {46, 108, 10, 2.6f, 0.7f}}; std::vector<Gota> ro = {{48, 88, 26, 4.0f, 1}, {44.5f, 86, 34, 1.6f, 1}, {51.5f, 86, 22, 1.5f, 1}, {48, 24, 22, 4.0f, 1}, {45, 22, 18, 1.4f, 1}, {30, 96, 20, 1.2f, 0.8f}, {30, 70, 18, 1.3f, 0.8f}, {48, 56, 16, 4.5f, 0.9f}};
  o.mancha = [=](V3 w) { float d = std::min(std::fabs(dy(w.y - 48)) - 6, std::fabs(dy(w.y - 14)) - 4); return 0.45f * sstep(5, 0, d) + 0.4f * chorro(w, ro, 1); }; muroLadrillo(m, o); const size_t g0 = m.pr.size();
  auto cv = [=](V3 w) { return 1.1f * chorro(w, ve, 0.8f) + 0.55f * sstep(0.35f, 0.75f, F(w, 0.10f, 0.10f, 1801, 3)); };
  int CO = m.mat(cobre(3, cv, 0.35f)), HI = m.mat(hierro(hop(0x50566a, 0.33f, 50, baja(ro)))), HB = m.mat(hierro(hop(0x3f4352, 0.42f, 51, baja(ro)))), AC = m.mat(hierro(hop(0x6c717c, 0.18f, 52)));
  int RJ = m.mat([](const Ctx& c) { Surf s; float n = vnoise(c.l * 0.6f), g = vnoise(c.l * 1.8f); float gas = sstep(0.25f, 0.5f, n + 0.5f * g); s.col = mix(hex(0x8a2424) * (0.9f + 0.25f * g), hex(0x5c4a48), gas); s.spec = 0.3f; s.gloss = 18; return s; }), LA = m.mat([](const Ctx& c) { Surf s; float n = vnoise(c.l * 0.6f), g = vnoise(c.l * 1.8f); s.col = rampa(0.5f + 0.35f * n + 0.2f * g, {hex(0x54390f), hex(0x86621c), hex(0xb48a30)}); s.metal = 0.6f; s.spec = 0.5f; s.gloss = 22; return s; });
  auto brida = [&](V3 c, V3 ax, float R, float g, int mat, int bul) { m.group(); m.use(mat); m.cyl(c - ax * g, c + ax * g, R, -1, 0.35f); V3 u = std::fabs(ax.z) > 0.5f ? V3(0, 1, 0) : V3(0, 0, 1); for (int i = 0; i < bul; i++) { float a = PI * (i + 0.5f) / bul; V3 p = c + u * (std::cos(a) * (R - 0.2f)) + V3(std::sin(a) * (R - 0.2f), 0, 0); m.group(); m.use(AC); m.cap(p - ax * (g + 0.6f), p + ax * (g + 0.6f), 0.62f); } };
  // canio grueso de hierro, de arriba abajo
  grupoAlto(m); m.use(HI); rel(m.cap(V3(4.2f, 48, -30), V3(4.2f, 48, 158), 5.6f), 0.3f, [](V3 l) { return 0.10f * std::sin(l.z * 2 * PI / 32) + 0.12f * L(l.y * 0.3f, std::sin(l.z * 2 * PI / 128) * 6, 3); });
  for (float z : {24.f, 88.f}) { brida(V3(4.2f, 48, z + 1.1f), V3(0, 0, 1), 8.0f, 0.95f, HB, 5); brida(V3(4.2f, 48, z - 1.1f), V3(0, 0, 1), 8.0f, 0.95f, HB, 0); }
  m.group(); m.use(HB); m.cyl(V3(4.2f, 48, 54.5f), V3(4.2f, 48, 57.5f), 6.4f, -1, 0.3f); m.box(V3(0.6f, 48, 56), V3(1.2f, 10, 2.2f), M3(), 0.4f); remache(m, 2.0f, 39.8f, 56, 1.0f); remache(m, 2.0f, 56.2f, 56, 1.0f);
  // canio de cobre
  grupoAlto(m); m.use(CO); m.cap(V3(3.6f, 14, -30), V3(3.6f, 14, 158), 3.7f); for (float z : {40.f, 104.f}) { m.group(); m.use(CO); m.cyl(V3(3.6f, 14, z - 2.4f), V3(3.6f, 14, z + 2.4f), 4.7f, -1, 0.5f); m.tor(V3(3.6f, 14, z + 2.2f), V3(0, 0, 1), 4.4f, 0.55f); m.tor(V3(3.6f, 14, z - 2.2f), V3(0, 0, 1), 4.4f, 0.55f); }
  // valvula grande del cobre
  m.group(); m.use(LA); m.ell(V3(4.5f, 14, 66), V3(5.6f, 5.4f, 6.4f)); m.cyl(V3(3.6f, 14, 58.6f), V3(3.6f, 14, 61), 5.0f, -1, 0.4f).k(0.5f); m.cyl(V3(3.6f, 14, 71), V3(3.6f, 14, 73.4f), 5.0f, -1, 0.4f).k(0.5f); m.cyl(V3(8, 14, 66), V3(12.5f, 14, 66), 2.0f, 1.4f, 0.3f).k(0.6f); volante(m, RJ, AC, V3(13.2f, 14, 66), 6.6f, 0.35f);
  // cobre acostado que cruza todo el cuadro
  grupoFijo(m); m.use(CO); m.cap(V3(10.5f, -40, 112), V3(10.5f, 104, 112), 3.1f); for (float y : {31.f, 63.f}) { m.group(); m.use(CO); m.cyl(V3(10.5f, y - 2.0f, 112), V3(10.5f, y + 2.0f, 112), 4.0f, -1, 0.5f); } for (float y : {8.f, 39.f}) { m.group(); m.use(HB); m.tor(V3(10.5f, y, 112), V3(0, 1, 0), 3.5f, 0.7f); m.box(V3(5, y, 116), V3(6, 0.9f, 1.0f), M3(), 0.3f); }
  // ramal fino con codo, manometro y llave
  m.group(); m.use(AC); m.cap(V3(7.5f, 30, 111), V3(5.0f, 30, 100), 1.7f); m.cap(V3(5, 30, 100), V3(5, 30, 39), 1.7f).k(0.4f); m.bez(V3(5, 30, 39), V3(5, 30, 34), V3(5, 35, 34), 1.7f, 1.7f).k(0.3f); m.cap(V3(5, 35, 34), V3(5, 44, 34), 1.7f).k(0.3f); for (float z : {99.f, 45.f}) { m.group(); m.cyl(V3(5, 30, z - 1.4f), V3(5, 30, z + 1.4f), 2.5f, -1, 0.3f); }
  m.group(); m.use(LA); m.ell(V3(5.6f, 30, 72), V3(3.2f, 3.0f, 3.6f)); m.cyl(V3(7, 30, 72), V3(9.6f, 30, 72), 1.2f, 1.0f, 0.2f).k(0.4f); volante(m, LA, AC, V3(10.0f, 30, 72), 3.9f, 0.9f);
  int ES = m.mat([](const Ctx& c) { Surf s; float y = c.w.y - 30, z = c.w.z - 90, r = std::hypot(y, z), a = std::atan2(y, z); s.col = hex(0xb3a68c); if (std::fabs(a) < 2.2f && r > 3.0f && std::fabs(md(a + 0.275f, 0.55f) - 0.275f) * r < 0.34f) s.col = hex(0x2a2024); if (std::fabs(y * 0.80f - z * 0.60f) < 0.42f && y * 0.60f + z * 0.80f > -0.8f && r < 3.4f) s.col = hex(0x9a2020); s.spec = 0.25f; s.gloss = 30; return s; });
  m.group(); m.use(LA); m.cyl(V3(6.5f, 30, 90), V3(9.6f, 30, 90), 5.2f, -1, 0.5f); m.group(); m.use(ES); m.cyl(V3(9.0f, 30, 90), V3(9.9f, 30, 90), 4.3f, -1, 0.1f); m.group(); m.use(LA); m.tor(V3(9.7f, 30, 90), V3(1, 0, 0), 4.7f, 0.55f);
  // par de canios finos abajo
  grupoFijo(m); m.use(CO); m.cap(V3(3.2f, -40, 13), V3(3.2f, 104, 13), 1.6f); grupoFijo(m); m.use(HI); m.cap(V3(3.0f, -40, 8.2f), V3(3.0f, 104, 8.2f), 1.8f); for (float y : {4.f, 31.f}) { m.group(); m.use(HB); m.box(V3(2.6f, y, 10.6f), V3(2.9f, 1.4f, 5.6f), M3(), 0.6f); remache(m, 5.4f, y, 10.6f, 0.9f); }
  for (size_t i = g0; i < m.pr.size(); i++) { Prim& p = m.pr[i]; V3 d(-1.9f, 0, 0); p.a += d; p.bc += d; p.off += d; if (p.kind != BOX && p.kind != ELL && p.kind != TOR && p.kind != SPH) { p.b += d; p.c += d; } }   // todo el canierio mas pegado al muro
}
int main(int c, char** v) { Config cf = muro("PAREDES128", 64, 128); return correr(c, v, cf, {{"LADRILLO_H", ladrilloH, false, 5}, {"VENTANA", ventana, true, 6}, {"CANOS", canos, true, 14}}); }
