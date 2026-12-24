// muro_ladrillo.hpp: el muro de ladrillo comun de ZAFRA. Lo comparten LADRILLO, LADRILLO_H, VENTANA y los fondos.
// Hileras de 8 y ladrillos de 16. El ladrillo que cruza el borde y la mugre del borde son iguales en toda la familia.
#pragma once
#include "paredes.hpp"
namespace pw {
struct MuroOp {
  float cal = 1, hollin = 1, humedad = 1, oscuro = 0;          // cuanto de cada cosa
  std::function<bool(float, float)> sin;                       // true = ahi no va ladrillo
  std::function<float(float, float)> vano;                     // <0 = abertura: se calan el muro y la mezcla
  std::function<float(V3)> hueco;                              // grieta: hunde el ladrillo, 0..1
  std::function<float(V3)> mancha;                             // mugre propia de la textura, 0..1
  int sd = 0; bool arreglos = true;
};
inline V3 tonoLadrillo(int key) {
  float h = h1(key, 3); V3 a = h < 0.30f ? hex(0x744038) : h < 0.52f ? hex(0x623530) : h < 0.70f ? hex(0x7c4c3e) : h < 0.84f ? hex(0x55322f) : h < 0.95f ? hex(0x4c2d33) : hex(0x855947);
  return a * (0.9f + 0.2f * h1(key, 5));
}
// cal que queda pegada, 0..1
inline float calEn(V3 w, const MuroOp& o) { if (o.cal <= 0) return 0; float n = Fe(w, 1 / 30.f, 1 / 19.f, 210 + o.sd, 2) + 0.26f * F(w, 0.16f, 0.2f, 260 + o.sd, 2) + 0.24f * F(w, 0.55f, 0.6f, 270 + o.sd, 2); return sstep(0.36f, 0.45f, n + 0.12f * (o.cal - 1) * adentro(w.y)); }
// mugre comun: hollin en nubes y arriba, humedad abajo. Devuelve el color ya manchado
inline V3 mugre(V3 w, V3 c, const MuroOp& o, float cal) {
  float z = wz(w.z), H = TH(); float nb = Fe(w, 1 / 34.f, 1 / 22.f, 310 + o.sd, 4); float ho = sstep(-0.15f, 0.62f, nb) * 0.62f; float ar = sstep(H - 20, H + 4, z + 7 * Fe(w, 1 / 13.f, 1 / 30.f, 330, 3)) * 0.55f;
  c = mix(c, c * V3(0.36f, 0.33f, 0.40f), sat((ho + ar) * o.hollin));
  float hz = z + 8 * Fe(w, 1 / 11.f, 1 / 26.f, 350, 3); float hu = sstep(26, 3, hz) * o.humedad; c = mix(c, c * V3(0.42f, 0.46f, 0.44f) + hex(0x10201c) * 0.35f, hu * 0.85f);
  float sal = sstep(17, 23, hz) * sstep(33, 25, hz) * sstep(0.05f, 0.55f, F(w, 0.35f, 0.35f, 370, 3) + 0.2f) * o.humedad; c = mix(c, hex(0xa89c8c), sal * 0.45f * (1 - cal));  // salitre
  float mu = sstep(0.25f, 0.6f, F(w, 0.12f, 0.16f, 380, 3)) * sstep(16, 1, hz) * o.humedad; c = mix(c, hex(0x2f5a4a), mu * 0.5f);
  c = mix(c, V3(1, 1, 1) * (0.3f * c.x + 0.55f * c.y + 0.15f * c.z), 0.12f);
  if (o.hueco) c = mix(c, hex(0x120a0c), sat(o.hueco(w)) * 0.9f);
  if (o.mancha) c = mix(c, c * V3(0.22f, 0.18f, 0.18f), sat(o.mancha(w)));
  return c * (1 - o.oscuro);
}
inline void muroLadrillo(Model& m, const MuroOp& o) {
  float WW = TW(), HH = TH();
  int MOR = m.mat([=](const Ctx& c) { Surf s; float n = F(c.w, 0.35f, 0.35f, 20, 3) * 0.5f + 0.5f, g = N(c.w, 2.2f, 2.2f, 24); float cal = calEn(c.w, o); V3 a = mix(hex(0x51443d), hex(0x7f7062), sat(n + 0.18f * g)); a = mix(a, hex(0x9c907c), cal * 0.7f); s.col = mugre(c.w, a, o, cal); s.bump = 0.10f * g + 0.15f * n; s.spec = 0.02f; s.gloss = 5; return s; });
  int BR = m.mat([=](const Ctx& c) {
    Surf s; Lad b = ladrilloEn(wy(c.w.y), c.w.z); float sd = h1(b.key, 9) * 40; float n = LF(b.ly * 0.17f, b.lz * 0.24f, sd, 4), gr = L(b.ly * 1.7f, b.lz * 1.7f, sd + 3), pe = L(b.ly * 0.8f, b.lz * 0.8f, sd + 6);
    V3 a = tonoLadrillo(b.key); a = a * (1 + 0.30f * n); a = mix(a, a * V3(0.52f, 0.47f, 0.52f), sstep(0.30f, 0.75f, LF(b.ly * 0.10f + 3, b.lz * 0.13f, sd + 8, 2)) * 0.8f);  // cara quemada
    a = mix(a, hex(0xa87a5c), sstep(0.46f, 0.76f, pe) * 0.30f); a = a * (1 + 0.14f * gr);
    float cal = calEn(c.w, o); V3 kc = mix(hex(0x7d7265), hex(0xafa38b), sat(0.5f + 0.6f * F(c.w, 0.18f, 0.3f, 280, 3))); a = mix(a, kc, cal * 0.92f);
    float vel = sstep(0.02f, 0.40f, Fe(c.w, 1 / 30.f, 1 / 19.f, 210 + o.sd, 2)) * sat(0.4f + 0.8f * F(c.w, 0.6f, 0.9f, 290, 2)) * (o.cal > 0 ? 1.f : 0.f); a = mix(a, hex(0x988a78), vel * 0.42f);  // velo de cal gastada
    s.col = mugre(c.w, a, o, cal); s.bump = 0.09f * gr + 0.10f * n + 0.38f * cal; s.spec = 0.05f; s.gloss = 7; return s; });
  grupoFijo(m); m.use(MOR); m.box(V3(-6, WW / 2, HH / 2), V3(6, WW / 2 + 12, HH / 2 + 12)).disp(1, [=](V3 l) { V3 w(0, l.y + WW / 2, l.z + HH / 2); return 0.22f * F(w, 0.4f, 0.4f, 41, 2) + 0.28f * calEn(w, o) - (o.hueco ? 1.5f * sat(o.hueco(w)) : 0.f); });
  if (o.vano) m.custom(V3(-6, WW / 2, HH / 2), WW + HH, [=](V3 q) { return std::max(o.vano(q.y, q.z), -(q.x + 11.5f)); }).sub();
  int rows = (int)std::lround(HH / 8), cols = (int)std::lround(WW / 16);
  for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) {
    float y = c * 16 + ((r & 1) ? 0 : 8), z = r * 8 + 4; if (o.sin && o.sin(y, z)) continue; int k = ladrilloEn(y, z).key; float hw = 7.42f - 0.22f * h1(k, 11), hh = 3.46f - 0.18f * h1(k, 12); float sd = h1(k, 9) * 40; bool roto = h1(k, 13) < 0.22f; float ey = hs(k, 14) > 0 ? 1.f : -1.f, ez = hs(k, 15) > 0 ? 1.f : -1.f;
    m.group(); m.use(BR); m.box(V3(-0.75f + 0.42f * hs(k, 10), y + 0.15f * hs(k, 16), z + 0.12f * hs(k, 17)), V3(1.9f, hw, hh), rotX(hs(k, 18) * 1.0f) * rotZ(hs(k, 19) * 1.5f) * rotY(hs(k, 20) * 1.8f), 0.55f).disp(1, [=](V3 l) {
      float n = 0.26f * LF(l.y * 0.21f, l.z * 0.30f, sd, 3); n -= 0.34f * sstep(0.50f, 0.78f, L(l.y * 0.62f, l.z * 0.7f, sd + 2)); float e = std::max(std::fabs(l.y) - (hw - 1.4f), std::fabs(l.z) - (hh - 1.2f)); n -= sat(e / 1.4f) * sat(L(l.y * 0.36f, l.z * 0.36f, sd + 4) * 1.7f + 0.15f) * 0.85f;
      if (o.hueco) n -= 1.7f * sat(o.hueco(V3(0, y + l.y, z + l.z))); if (roto) { float d = std::hypot(l.y - ey * hw, (l.z - ez * hh) * 1.3f) + 1.2f * L(l.y * 0.5f, l.z * 0.5f, sd + 5); n -= 1.5f * sstep(4.2f, 3.0f, d); } return n; });
  }
}
}  // namespace pw
