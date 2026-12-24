// materiales.hpp: metales, maderas, hebras y piezas de maquina para las paredes de ZAFRA.
#pragma once
#include "paredes.hpp"
namespace pw {
// ---------- hierro: chapa gris azulada con oxido que chorrea ----------
struct HierroOp { V3 base; float oxido; int sd; std::function<float(V3)> mas; float brillo; };
inline HierroOp hop(uint32_t base, float oxido = 0.35f, int sd = 0, std::function<float(V3)> mas = nullptr, float brillo = 1) { return {hex(base), oxido, sd, mas, brillo}; }
inline V3 tonoOxido(float t) { return rampa(t, {hex(0x34170f), hex(0x57250f), hex(0x7a3a18), hex(0x99552a)}); }
inline MatFn hierro(HierroOp o) {
  return [=](const Ctx& c) {
    Surf s; V3 w = c.w; float n = F(w, 1 / 17.f, 1 / 14.f, 1000 + o.sd, 3), f = F(w, 0.45f, 0.40f, 1001 + o.sd, 3), g = N(w, 2.3f, 2.3f, 1002 + o.sd), ch = 0.6f * N(w, 0.50f, 1 / 32.f, 1003 + o.sd) + 0.4f * N(w, 1.2f, 1 / 20.f, 1004 + o.sd);
    float r = 0.65f * n + 0.45f * ch + 0.30f * f + (o.mas ? o.mas(w) : 0.f) + (o.oxido - 0.5f) * 1.5f, k = sstep(-0.06f, 0.26f, r), vel = sstep(-0.45f, 0.0f, r) * (1 - k);
    float ray = sstep(0.62f, 0.9f, N(V3(0, w.y + w.z, w.z), 0.10f, 1.6f, 1005 + o.sd)) * sstep(0.0f, 0.4f, n);
    float st = N(w, 1.3f, 1 / 14.f, 1006 + o.sd); V3 met = o.base * (1 + 0.30f * n + 0.08f * f + 0.025f * g + 0.07f * st); met = mix(met, met * V3(0.95f, 0.78f, 0.66f), vel * 0.8f); met = mix(met, met * 1.5f, ray * 0.4f);
    s.col = mix(met, tonoOxido(0.5f + 0.55f * f + 0.18f * g), k * 0.93f); s.metal = (1 - k) * 0.6f; s.spec = mixf(0.45f * o.brillo, 0.04f, k); s.gloss = mixf(18, 5, k); s.bump = 0.012f * g + 0.02f * st + k * (0.04f * g + 0.16f * (0.6f + 0.5f * f)); return s; };
}
// pintura gastada sobre hierro: cob(w) = 0..1 donde se pinto
inline MatFn pintado(HierroOp o, std::function<float(V3)> cob, std::function<V3(V3)> tono, float gasto = 0.35f) {
  MatFn h = hierro(o); return [=](const Ctx& c) { Surf s = h(c); V3 w = c.w; float p = cob(w); if (p <= 0) return s; float n = F(w, 0.10f, 0.13f, 1101 + o.sd, 4), g = F(w, 0.9f, 0.7f, 1102 + o.sd, 2), ch = N(w, 0.7f, 1 / 24.f, 1103 + o.sd); float e = 0.5f + 0.5f * n + 0.30f * g + 0.16f * ch - (gasto - 0.35f) * 1.2f; float k = p * sstep(0.22f, 0.34f, e);
    V3 col = tono(w) * (0.92f + 0.22f * n + 0.10f * g); col = mix(col, col * V3(0.62f, 0.52f, 0.46f), sstep(0.1f, 0.6f, ch + 0.4f * n) * 0.5f); s.col = mix(s.col, col, k * 0.94f); s.metal *= 1 - k; s.spec = mixf(s.spec, 0.10f, k); s.gloss = mixf(s.gloss, 10, k); s.bump += 0.16f * k; return s; };
}
// ---------- cobre martillado con patina y verdin ----------
inline MatFn cobre(int sd, std::function<float(V3)> verde = nullptr, float patina = 0.35f) {
  return [=](const Ctx& c) {
    Surf s; V3 w = c.w; float n = F(w, 1 / 16.f, 1 / 14.f, 1200 + sd, 4), f = F(w, 0.5f, 0.4f, 1201 + sd, 3), g = N(w, 2.0f, 2.0f, 1202 + sd); V3 a = rampa(0.52f + 0.40f * n + 0.16f * f, {hex(0x4c2a20), hex(0x6f3f2a), hex(0x8f5636), hex(0xac7348)}); a = mix(a, hex(0x3d2524), sstep(0.62f - patina, 1.0f - patina, 0.5f + 0.6f * F(w, 1 / 12.f, 1 / 20.f, 1203 + sd, 3)) * 0.7f);
    float v = verde ? sat(verde(w)) : 0.f; v = sstep(0.25f, 0.62f, v + 0.28f * f + 0.10f * g) * (v > 0.02f ? 1.f : 0.f); V3 ve = rampa(0.5f + 0.5f * f + 0.25f * g + 0.2f * n, {hex(0x1c4a48), hex(0x2f6f66), hex(0x4f9684), hex(0x86bfa4)}); s.col = mix(a, ve, v * 0.92f);
    s.metal = (1 - v) * 0.75f; s.spec = mixf(0.55f, 0.04f, v); s.gloss = mixf(20, 5, v); s.bump = 0.04f * g + 0.20f * v * (0.6f + 0.5f * f); return s; };
}
// ---------- madera: u = a lo ancho, v = a lo largo (se repite cada per), sd = semilla de la tabla ----------
inline float LV(float u, float v, float per, float fu, float fv, float sd) { int n = std::max(1, (int)std::lround(fv * per)); return gn(u * fu + sd * 37.7f, v * n / per, 0, n, 11 + (int)(sd * 977)); }
struct Veta { float t, nudo, x; };
inline Veta veta(float u, float v, float per, float sd, float nudos = 1, float med = 5) {
  float k = 0, du = 0; int q = (int)(sd * 977); for (int i = 0; i < 4; i++) { if (h1(q + i, 40) > 0.5f * nudos) continue; float ku = hs(q + i, 41) * med * 0.7f, kv = h1(q + i, 42) * per, r = 0.8f + 0.9f * h1(q + i, 43); float b = md(v - kv + per * 0.5f, per) - per * 0.5f, a = (u - ku); b /= 2.4f; float d2 = (a * a + b * b) / (r * r); du += a * std::exp(-d2 * 0.16f) * 0.75f; k = std::max(k, std::exp(-d2 * 1.1f)); }
  float x = u - du + 1.1f * LV(u, v, per, 0.10f, 0.045f, sd) + 0.35f * LV(u, v, per, 0.3f, 0.12f, sd + 1); float an = 0.5f + 0.5f * std::sin(x * 2.9f + sd * 9 + 1.2f * LV(u, v, per, 0.18f, 0.03f, sd + 2)); float f1 = LV(x, v, per, 2.1f, 0.09f, sd + 3), f2 = LV(x, v, per, 4.6f, 0.22f, sd + 4);
  Veta o; o.t = sat(0.40f * an + 0.30f + 0.26f * f1 + 0.16f * f2); o.nudo = k; o.x = x; return o;
}
// ---------- bagazo: hebras sueltas y mazacotes ----------
inline MatFn bagazo(uint32_t osc = 0x4a3020, uint32_t cla = 0xb48c4c, float k = 1) { V3 a = hex(osc) * k, b = hex(cla) * k; return [=](const Ctx& c) { Surf s; float n = ridge(V3(c.l.x * 1.3f, c.l.y * 1.3f, c.l.z * 0.09f), 1, 2) * 0.5f + 0.5f, m = vnoise(c.l * 0.35f, 0) * 0.5f + 0.5f; s.col = mix(a, b, sat(n * 1.2f - 0.35f + 0.5f * m)); s.bump = 0.2f * n; s.spec = 0.05f; s.gloss = 8; return s; }; }
// mechon de hebras que sale de p hacia d
inline void mechon(Model& m, V3 p, V3 d, float ancho, float largo, int n, int sd, float r = 0.42f, float caida = 0.5f) {
  d = norm(d); V3 s = norm(cross(d, V3(1, 0, 0.01f))); for (int i = 0; i < n; i++) { float a = hs(sd + i, 1), l = largo * (0.45f + 0.55f * h1(sd + i, 2)); V3 q = p + s * (a * ancho) + V3(hs(sd + i, 3) * 0.8f, 0, 0); V3 e = q + (d + s * (hs(sd + i, 4) * 0.55f) + V3(0.18f * h1(sd + i, 5), 0, 0)) * l; V3 mid = (q + e) * 0.5f + V3(0.8f * h1(sd + i, 6), hs(sd + i, 7) * l * 0.18f, 0.12f * l); e.z -= l * caida * h1(sd + i, 8); m.bez(q, mid, e, r * (0.8f + 0.5f * h1(sd + i, 9)), 0.12f); }
}
// ---------- engranaje de frente: centro (y,z), radio, dientes ----------
struct Eng { float y, z, R; int n; float fase, x, gr; int rayos; float maza; };
inline void engranaje(Model& m, const Eng& e) {
  m.custom(V3(e.x, e.y, e.z), e.R + 5, [=](V3 q) {
    float u = q.y - e.y, v = q.z - e.z, r = std::hypot(u, v), a = std::atan2(v, u); if (r > e.R + 5) return (r - e.R - 3.4f) * 0.9f; float dd = std::cos(e.n * a + e.fase); float di = clampf(dd * 1.9f, -1, 1); float ext = (r - (e.R + 1.9f * di)) * 0.55f; float ri = e.R - 5.2f; float g = e.gr;
    float w = 2 * PI / e.rayos, al = md(a + e.fase / e.n + w / 2, w) - w / 2; float brazo = std::fabs(std::sin(al)) * r - (1.6f + 1.1f * sat(1 - (r - e.maza) / (ri - e.maza))); if (std::cos(al) < 0) brazo = 9;
    float aro = std::max(ext, ri - r), cubo = r - e.maza, alma = std::max(std::min(brazo, 0.f + brazo), ext); float ax = std::fabs(q.x - e.x);
    auto ex = [&](float d2, float t) { float y = ax - t; return std::max(d2, y) < 0 ? std::max(d2, y) : std::hypot(std::max(d2, 0.f), std::max(y, 0.f)); };
    float d = std::min(ex(aro, g), std::min(ex(cubo, g * 1.25f), ex(alma, g * 0.55f))); d = std::max(d, -ex(r - e.maza * 0.42f, 99) - 0.0f); float ranura = std::fabs(r - (e.R - 2.6f)) - 0.45f; if (q.x > e.x) d = std::max(d, -std::max(ranura, (e.x + g - 0.7f) - q.x)); return d * 0.8f; });
}
// ---------- letras en relieve ----------
inline Prim& textoRel(Model& m, std::string s, V3 c, float px, float alto) {
  int n = (int)s.size(); float an = (n * 6 - 1) * px; return m.custom(c, std::hypot(an * 0.5f, 4 * px) + alto, [=](V3 q) { float x = (q.y - c.y + an * 0.5f) / px, y = (3.5f * px - (q.z - c.z)) / px; int ix = (int)std::floor(x), iy = (int)std::floor(y); float d = 1e9f; for (int a = -1; a <= 1; a++) for (int b = -1; b <= 1; b++) { int i = ix + a, j = iy + b; if (i < 0 || j < 0 || j >= 7 || i >= n * 6 || i % 6 == 5) continue; if (letra(s[i / 6])[j * 5 + i % 6] != '1') continue; float dx = std::fabs(x - i - 0.5f) - 0.5f, dyy = std::fabs(y - j - 0.5f) - 0.5f; float dd = std::max(dx, dyy) < 0 ? std::max(dx, dyy) : std::hypot(std::max(dx, 0.f), std::max(dyy, 0.f)); d = std::min(d, dd); } if (d > 1e8f) { float ox = std::max(std::fabs(q.y - c.y) - an * 0.5f, 0.f), oz = std::max(std::fabs(q.z - c.z) - 3.5f * px, 0.f); d = std::max(1.0f, std::hypot(ox, oz) / px); } d *= px; float h = std::fabs(q.x - c.x) - alto; return std::max(d, h); });
}
// remaches en fila
inline void fila(Model& m, float x, V3 a, V3 b, int n, float r, float alto = 0.7f) { for (int i = 0; i < n; i++) { float t = (i + 0.5f) / n; remache(m, x, mixf(a.y, b.y, t), mixf(a.z, b.z, t), r, alto); } }
// oxido que baja de cada remache o borde de la lista
inline std::function<float(V3)> baja(std::vector<Gota> g) { return [g](V3 w) { return 0.75f * chorro(w, g); }; }
}  // namespace pw
