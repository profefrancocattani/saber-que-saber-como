// Paredes de 128x128: LADRILLO, REVOQUE, ADOBE, PIEDRA.
// q: dither=0.022 contrast=1.05 sat=1.08 sharpen=0.35
#include "muro_ladrillo.hpp"
using namespace pw;
// ladrillo comun viejo: hollin, cal que se descascara y arreglos de mezcla
static void ladrillo(Model& m, const std::string&, float) {
  MuroOp o; muroLadrillo(m, o);
  // arreglos: tres emparches de mezcla gris alisados a cuchara
  static const float A[4][4] = {{38, 87, 9.5f, 6.5f}, {84, 41, 11, 6}, {103, 105, 7, 5.5f}, {58, 20, 6.5f, 5}};
  int MZ = m.mat([=](const Ctx& c) { Surf s; float n = F(c.w, 0.10f, 0.22f, 611, 4), g = N(c.w, 2.0f, 2.0f, 612); float ll = RG(V3(0, c.w.y, c.w.z + 0.35f * c.w.y), 0.08f, 0.55f, 613, 2); s.col = mugre(c.w, mix(hex(0x4a403d), hex(0x776a5e), sat(0.45f + 0.9f * n + 0.16f * g + 0.16f * ll)), o, 0); s.bump = 0.10f * ll + 0.05f * g; s.spec = 0.04f; s.gloss = 6; return s; });
  for (int i = 0; i < 4; i++) { float y = A[i][0], z = A[i][1], a = A[i][2], b = A[i][3]; m.group(); m.use(MZ); m.custom(V3(0, y, z), a + 6, [=](V3 q) { float u = q.y - y, v = q.z - z; float r = std::max(std::fabs(u + 0.3f * v) / a, std::fabs(v - 0.12f * u) / b) - 1 + 0.62f * LF(u * 0.11f, v * 0.14f, i + 3.f, 4); float h = 1.35f + 0.5f * LF(u * 0.12f, v * 0.2f, i + 8.f, 3) - 0.8f * sstep(-0.35f, 0.0f, r); return std::max(q.x - h, r * b * 0.6f) * 0.75f; }); }
}
// revoque de cal que se cae y deja ver el ladrillo
static void revoque(Model& m, const std::string&, float) {
  MuroOp o; o.cal = 0; o.sd = 7; o.hollin = 0.8f; muroLadrillo(m, o);
  auto M0 = mapa([](V3 w) { float z = w.z; float n = F(w, 1 / 30.f, 1 / 26.f, 701, 3) + 0.30f * F(w, 1 / 8.f, 1 / 8.f, 702, 2) + 0.045f * F(w, 0.6f, 0.6f, 703, 2); return n + 0.27f - 0.75f * sstep(34, 4, z + 6 * F(w, 1 / 14.f, 1 / 20.f, 704, 2)) - 0.12f * sstep(112, 128, z); }, 6);
  auto G = mapa([](V3 w) { V3 q = w + V3(0, 3.2f * F(w, 1 / 13.f, 1 / 13.f, 711, 3), 3.2f * F(w, 1 / 13.f, 1 / 13.f, 712, 3)); Cel c = W(q, 1 / 21.f, 1 / 18.f, 713); float a = sstep(0.055f, 0.0f, c.f2 - c.f1) * sstep(-0.15f, 0.15f, F(w, 1 / 17.f, 1 / 17.f, 714, 2)); Cel d = W(q, 1 / 9.f, 1 / 8.f, 715); return std::max(a, 0.55f * sstep(0.05f, 0.0f, d.f2 - d.f1) * sstep(0.15f, 0.4f, F(w, 1 / 19.f, 1 / 19.f, 716, 2))); }, 6);  // grietas
  auto H = [=](V3 q) { float a = M0(q); return 3.0f + 0.55f * F(q, 1 / 18.f, 1 / 15.f, 720, 2) + 0.16f * F(q, 0.3f, 0.3f, 721, 2) - 0.8f * G(q) - 0.7f * sstep(0.16f, 0.0f, a); };
  int RV = m.mat([=](const Ctx& c) {
    Surf s; V3 w = c.w; float a = M0(w), z = wz(w.z), n = F(w, 1 / 16.f, 1 / 13.f, 730, 4), g = N(w, 1.8f, 1.8f, 731), f = F(w, 0.32f, 0.32f, 732, 3);
    V3 k = rampa(0.52f + 0.42f * n + 0.12f * f + 0.06f * g, {hex(0x4c4442), hex(0x645a54), hex(0x7b7066), hex(0x908473)});
    float borde = sstep(0.12f, 0.0f, a) * sstep(0.95f, 0.6f, c.n.x); k = mix(k, hex(0xa39680), borde * 0.8f); { float mh = sstep(0.10f, 0.42f, F(w, 1 / 24.f, 1 / 30.f, 739, 3)), an = sstep(0.0f, 0.10f, F(w, 1 / 24.f, 1 / 30.f, 739, 3)) * (1 - mh); k = mix(k, k * V3(0.74f, 0.60f, 0.48f), mh * 0.55f); k = mix(k, hex(0x54402e), an * 0.38f); }                       // cal fresca en la rotura
    float ch = sstep(0.05f, 0.55f, N(w, 0.42f, 1 / 40.f, 733) + 0.4f * N(w, 1.0f, 1 / 26.f, 734)) * sstep(-0.2f, 0.4f, F(w, 1 / 26.f, 1 / 34.f, 735, 2)); k = mix(k, k * V3(0.60f, 0.52f, 0.46f), ch * 0.55f);  // chorreaduras
    float ho = sstep(0.0f, 0.7f, F(w, 1 / 40.f, 1 / 30.f, 736, 3)); k = mix(k, k * V3(0.55f, 0.52f, 0.60f), ho * 0.6f);
    float hz = z + 9 * F(w, 1 / 12.f, 1 / 26.f, 737, 3); float hu = sstep(46, 14, hz); k = mix(k, k * V3(0.50f, 0.50f, 0.44f), hu * 0.85f); float an = sstep(3.5f, 0.0f, std::fabs(hz - 44)) * 0.35f; k = mix(k, hex(0x5a4430), an); float mo = sstep(0.12f, 0.5f, F(w, 0.14f, 0.14f, 738, 3)) * sstep(34, 8, hz); k = mix(k, hex(0x2f5548), mo * 0.6f);
    k = mix(k, k * V3(0.62f, 0.56f, 0.6f), sstep(112, 130, z) * 0.6f); k = k * (1 - 0.62f * G(w));
    s.col = k; s.bump = 0.05f * g + 0.06f * f; s.spec = 0.05f + 0.12f * hu; s.gloss = 9; return s; });
  grupoFijo(m); m.use(RV); m.custom(V3(0, 64, 64), 115, [=](V3 q) { float a = q.x - 4.6f; if (a > 1.2f) return a; float e = -M0(q) * 13.f; return std::max(q.x - H(q), e) * 0.55f; });
}
// adobe con paja y grietas
struct Paja { float d, id; };
static Paja paja(V3 w, float cel, int sd, float largo) {  // distancia a la hebra mas cercana
  int ny = (int)std::lround(TW() / cel), nz = (int)std::lround(TH() / cel); float cy = TW() / ny, cz = TH() / nz; int iy = (int)std::floor(w.y / cy), iz = (int)std::floor(w.z / cz); Paja r{1e9f, 0};
  for (int a = -1; a <= 1; a++) for (int b = -1; b <= 1; b++) { int i = wrapi(iy + a, ny), j = wrapi(iz + b, nz); float h = hash3(i, j, sd); if (h > 0.34f) continue; float py = (iy + a + hash3(i, j, sd + 1)) * cy, pz = (iz + b + hash3(i, j, sd + 2)) * cz, an = (hash3(i, j, sd + 3) - 0.5f) * 2.4f, l = largo * (0.5f + 0.5f * hash3(i, j, sd + 4)) * 0.5f; float dyy = w.y - py, dzz = w.z - pz, c = std::cos(an), s = std::sin(an); float u = dyy * c + dzz * s, v = -dyy * s + dzz * c + 0.06f * u * u * (hash3(i, j, sd + 5) - 0.5f); float d = std::hypot(std::max(std::fabs(u) - l, 0.f), v); if (d < r.d) { r.d = d; r.id = hash3(i, j, sd + 6); } }
  return r;
}
static void adobe(Model& m, const std::string&, float) {
  auto blo = [](V3 w, float& id) { float zz = w.z + 0.7f * F(w, 1 / 16.f, 1 / 32.f, 801, 2); int r = (int)std::floor(zz / 16); int rr = wrapi(r, 8); float y = w.y + ((rr & 1) ? 16 : 0) + 3.0f * hs(rr, 5) + 0.6f * F(w, 1 / 32.f, 1 / 16.f, 802, 2); int c = (int)std::floor(y / 32); int cc = wrapi(c, 4); id = h1(rr * 9 + cc, 8); float u = y - (c + 0.5f) * 32, v = zz - (r + 0.5f) * 16; return std::max(std::fabs(u) - 15.4f, std::fabs(v) - 7.4f); };  // distancia al canto del bloque
  auto GR = mapa([](V3 w) { V3 q = w + V3(0, 2.6f * F(w, 1 / 11.f, 1 / 11.f, 811, 3), 2.6f * F(w, 1 / 11.f, 1 / 11.f, 812, 3)); Cel c = W(q, 1 / 26.f, 1 / 17.f, 813), d = W(q, 1 / 8.f, 1 / 7.f, 814); return std::max(sstep(0.075f, 0.0f, c.f2 - c.f1) * sstep(-0.3f, 0.05f, F(w, 1 / 21.f, 1 / 21.f, 815, 2)), 0.6f * sstep(0.06f, 0.0f, d.f2 - d.f1) * sstep(0.0f, 0.35f, F(w, 1 / 16.f, 1 / 16.f, 816, 2))); }, 6);
  auto BA = mapa([](V3 w) { return F(w, 1 / 30.f, 1 / 22.f, 820, 3) + 0.25f * F(w, 0.2f, 0.2f, 821, 3) + 0.1f; }, 4);  // barro que tapa las juntas
  auto H = mapa([=](V3 w) { float id; float e = blo(w, id); float ta = sstep(-0.05f, 0.35f, BA(w)); float h = 0.8f * (id - 0.5f) * (1 - ta) - (1 - ta) * 1.7f * sstep(-1.7f, 0.5f, e + 0.6f * F(w, 0.3f, 0.3f, 822, 2)); h += 0.9f * F(w, 1 / 12.f, 1 / 10.f, 823, 3) + 0.25f * F(w, 0.45f, 0.45f, 824, 2) + 0.5f * ta; h -= 0.95f * GR(w); Paja p = paja(w, 3.2f, 830, 5.5f), p2 = paja(w, 2.4f, 840, 3.5f); h += 0.34f * sstep(0.42f, 0.12f, p.d) + 0.22f * sstep(0.36f, 0.1f, p2.d); Cel pi = W(w, 1 / 7.f, 1 / 7.f, 850); if (pi.id < 0.22f) h += 0.7f * std::sqrt(std::max(0.f, 1 - pi.f1 * pi.f1 / 0.035f)); h -= 1.1f * sstep(20, 2, w.z + 6 * F(w, 1 / 12.f, 1 / 20.f, 825, 2)) * (0.6f + 0.5f * F(w, 0.15f, 0.15f, 826, 2)); return h; }, 8);
  int AD = m.mat([=](const Ctx& c) {
    Surf s; V3 w = c.w; w.y = wy(w.y); w.z = wz(w.z); float id; float e = blo(w, id); float ta = sstep(-0.05f, 0.35f, BA(w)); float n = F(w, 1 / 14.f, 1 / 12.f, 860, 4), f = F(w, 0.5f, 0.5f, 861, 3), g = N(w, 2.3f, 2.3f, 862);
    V3 k = rampa(0.5f + 0.35f * n + 0.18f * f + 0.10f * g + (id - 0.5f) * 0.5f * (1 - ta), {hex(0x422f30), hex(0x583f3b), hex(0x6e4e47), hex(0x826157)}); k = mix(k, k * V3(1.05f, 0.98f, 0.92f), ta); k = mix(k, k * 0.62f, sstep(-1.2f, 0.6f, e) * (1 - ta) * 0.8f);
    Cel pi = W(w, 1 / 7.f, 1 / 7.f, 850); if (pi.id < 0.22f) k = mix(k, mix(hex(0x5e5660), hex(0x8a7f78), h1((int)(pi.id * 9999))), sstep(0.19f, 0.16f, pi.f1));
    k = k * (1 - 0.7f * GR(w)); Paja p = paja(w, 3.2f, 830, 5.5f), p2 = paja(w, 2.4f, 840, 3.5f); float a = sstep(0.36f, 0.16f, p.d), b = sstep(0.32f, 0.14f, p2.d) * 0.7f; V3 pj = mix(hex(0x6f5638), hex(0xa58a60), p.id * p.id); k = mix(k, pj, a * 0.8f); k = mix(k, mix(hex(0x4a362c), hex(0x86694a), p2.id), b * (1 - a));
    float hz = w.z + 8 * F(w, 1 / 12.f, 1 / 26.f, 870, 3); k = mix(k, k * V3(0.52f, 0.50f, 0.52f), sstep(30, 4, hz) * 0.85f); k = mix(k, hex(0x9a8c7a), sstep(20, 27, hz) * sstep(38, 29, hz) * sstep(0.0f, 0.6f, F(w, 0.3f, 0.3f, 871, 3)) * 0.35f); k = mix(k, k * V3(0.6f, 0.56f, 0.62f), sstep(110, 130, w.z + 6 * F(w, 1 / 16.f, 1 / 30.f, 872, 2)) * 0.6f);
    s.col = k; s.bump = 0.06f * g; s.spec = 0.03f; s.gloss = 5; return s; });
  grupoFijo(m); m.use(AD); relieve(m, [=](V3 q) { return H(q); }, 3.2f, 1.6f);
}
// bloques de sotano humedos
struct Blo { float y, z, w, h; };
static std::vector<Blo> sillares(int sd, std::initializer_list<float> alt, float amin, float amax) {
  std::vector<Blo> v; float z = 0; int r = 0; for (float a : alt) { std::vector<float> an; float s = 0; int i = 0; while (s < TW() - amin * 0.6f) { float x = mixf(amin, amax, h1(sd + r * 17, i++)); an.push_back(x); s += x; } for (auto& x : an) x *= TW() / s; float y = TW() * h1(sd + r, 77); for (float x : an) { v.push_back({wy(y + x / 2), z + a / 2, x, a}); y += x; } z += a; r++; } return v;
}
static void piedra(Model& m, const std::string&, float) {
  auto agua = mapa([](V3 w) { float a = N(w, 0.30f, 1 / 64.f, 901) + 0.45f * N(w, 0.8f, 1 / 40.f, 902); return sstep(0.12f, 0.55f, a) * sstep(-0.25f, 0.25f, F(w, 1 / 28.f, 1 / 64.f, 903, 2)); }, 5);
  auto moho = mapa([](V3 w) { return F(w, 1 / 13.f, 1 / 11.f, 905, 4); }, 5);
  int JU = m.mat([=](const Ctx& c) { Surf s; float n = F(c.w, 0.4f, 0.4f, 911, 3), mo = sstep(-0.15f, 0.35f, moho(c.w)); s.col = mix(mix(hex(0x2e2a33), hex(0x4d4650), sat(0.5f + 0.7f * n)), mix(hex(0x1f4038), hex(0x3c6a4c), sat(0.5f + n)), mo * 0.75f); s.bump = 0.25f * n; s.spec = 0.05f; return s; });
  int PI_ = m.mat([=](const Ctx& c) { Surf s; s.col = hex(0x5a5562); return s; }); (void)PI_;
  grupoFijo(m); m.use(JU); m.box(V3(-6, 64, 64), V3(6, 76, 76)).disp(0.5f, [](V3 l) { return F(V3(0, l.y + 64, l.z + 64), 0.35f, 0.35f, 912, 3); });
  auto bl = sillares(920, {23, 18, 25, 20, 23, 19}, 20, 40); int k = 0;
  for (auto& b : bl) { k++; int kk = k; float hw = b.w / 2 - 0.65f, hh = b.h / 2 - 0.65f, sd = h1(kk, 921) * 50, bz = b.z, by = b.y; float tono = h1(kk, 922);
    int MB = m.mat([=](const Ctx& c) {
      Surf s; V3 l = c.l; float n = LF(l.y * 0.10f, l.z * 0.13f, sd, 4), f = LF(l.y * 0.5f, l.z * 0.5f, sd + 1, 3), g = L(l.y * 1.8f, l.z * 1.8f, sd + 2); float z = wz(c.w.z);
      V3 a = tono < 0.35f ? hex(0x575264) : tono < 0.65f ? hex(0x645a62) : tono < 0.85f ? hex(0x4d4d5e) : hex(0x6b5f5c); a = a * (1 + 0.42f * n + 0.20f * f + 0.10f * g); a = mix(a, hex(0x8e8488), sstep(0.35f, 0.7f, f) * 0.35f);  // granos claros
      float e = std::max(std::fabs(l.y) - hw, std::fabs(l.z) - hh); a = mix(a, a * 1.25f, sstep(-1.6f, -0.4f, e) * 0.5f);                // canto gastado
      float ag = agua(c.w); float hz = z + 10 * F(c.w, 1 / 14.f, 1 / 26.f, 930, 3); float hu = std::max(ag * 0.8f, sstep(50, 8, hz)); a = mix(a, a * V3(0.52f, 0.56f, 0.64f), hu * 0.8f);
      float mo = sstep(0.10f, 0.42f, moho(c.w) + 0.35f * sstep(-3.0f, -0.3f, e) + 0.35f * sstep(40, 5, hz) - 0.12f); a = mix(a, mix(hex(0x234a40), hex(0x4f7a50), sat(0.5f + f)), mo * 0.62f);
      float sa = sstep(0.45f, 0.75f, F(c.w, 0.22f, 0.16f, 931, 3) + 0.25f * ag); a = mix(a, hex(0x85808c), sa * 0.35f);
      s.col = a; s.bump = 0.10f * f + 0.05f * g; s.spec = mixf(0.05f, 0.20f, hu); s.gloss = mixf(7, 16, hu); return s; });
    m.group(); m.use(MB); float dx = hs(kk, 923) * 0.55f; bool cinc = h1(kk, 924) < 0.55f; float ci = h1(kk, 925) < 0.5f ? 1.f : -1.f; (void)by; (void)bz;
    m.box(V3(-2.0f + dx, b.y, b.z), V3(4.2f, hw, hh), rotX(hs(kk, 926) * 0.5f) * rotZ(hs(kk, 927) * 1.4f) * rotY(hs(kk, 928) * 1.6f), 1.5f).disp(1, [=](V3 l) { float n = 0.85f * LF(l.y * 0.11f, l.z * 0.14f, sd + 3, 3) + 0.20f * LF(l.y * 0.55f, l.z * 0.55f, sd + 4, 2); if (cinc) n += 0.13f * sat(0.5f + 1.2f * L(l.y * 0.12f, l.z * 0.12f, sd + 9)) * std::sin((l.y * 0.72f + ci * l.z * 0.70f) * 1.75f + 2.2f * L(l.y * 0.16f, l.z * 0.16f, sd + 5)); float e = std::max(std::fabs(l.y) - hw + 2.2f, std::fabs(l.z) - hh + 2.2f); n -= sat(e / 2.2f) * sat(L(l.y * 0.22f, l.z * 0.22f, sd + 6) * 1.6f + 0.1f) * 1.3f; if (h1(kk, 929) < 0.4f) { float t = l.z / hh, xc = hw * 0.55f * hs(kk, 933) + 2.4f * std::sin(t * 2.2f + sd) + 1.5f * L(l.z * 0.45f, 2, sd + 7) + 0.6f * L(l.z * 1.3f, 5, sd + 8); float gw = 0.42f * sat(1.15f - std::fabs(t + 0.5f * hs(kk, 934))); n -= 1.1f * sstep(gw, 0.0f, std::fabs(l.y - xc)); } return n; }); }
}
int main(int c, char** v) { Config cf = muro("PAREDES_G", 128, 128); return correr(c, v, cf, {{"LADRILLO", ladrillo, true, 5}, {"REVOQUE", revoque, true, 6}, {"ADOBE", adobe, true, 4}, {"PIEDRA", piedra, true, 6}}); }
