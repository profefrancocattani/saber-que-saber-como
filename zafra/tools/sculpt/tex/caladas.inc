// Comun a caladas64.cpp y caladas128.cpp: programa principal que respeta lo hueco (pw::correr lo tapa) y utiles de hierro.
#include "materiales.hpp"
using namespace pw;
static float caja2(float u, float v, float a, float b, float r = 0) { float x = std::fabs(u) - a + r, y = std::fabs(v) - b + r; return std::hypot(std::max(x, 0.f), std::max(y, 0.f)) + std::min(std::max(x, y), 0.f) - r; }
// eslabon: a = a lo largo, b = a lo ancho, c = normal; L = medio tramo recto, R = radio del eje, r = grosor
static float eslabon(float a, float b, float c, float L, float R, float r) { a = std::max(std::fabs(a) - L, 0.f); return std::hypot(std::hypot(a, b) - R, c) - r; }
// ---------- hoja de cania: cinta sobre una curva, plegada en V, con ancho segun perfil ----------
struct Hoja { V3 a, b, c; float w = 1.4f, pli = 0.5f, sd = 0; int tipo = 0; float lejos = 0, gro = 0.32f; V3 p[13]; V3 mi, ma, ce; float ra = 0; };
static float perfil(float t) { return std::min(1.f, 0.40f + 2.4f * t) * std::pow(std::max(0.f, 1 - t), 0.60f) * 1.14f; }   // vaina angosta, panza y punta larga
struct Cerca { float s, t, x; };
static void prepara(Hoja& h) { h.mi = V3(1e9f, 1e9f, 1e9f); h.ma = V3(-1e9f, -1e9f, -1e9f); for (int i = 0; i <= 12; i++) { V3 p = bezp(h.a, h.b, h.c, i / 12.f); h.p[i] = p; h.mi = V3(std::min(h.mi.x, p.x), std::min(h.mi.y, p.y), std::min(h.mi.z, p.z)); h.ma = V3(std::max(h.ma.x, p.x), std::max(h.ma.y, p.y), std::max(h.ma.z, p.z)); } h.ce = (h.mi + h.ma) * 0.5f; h.ra = len(h.ma - h.mi) * 0.5f + h.w + 2; }
static Cerca cerca(const Hoja& h, V3 q) { float bd = 1e9f; Cerca c{0, 0, 0}; for (int i = 0; i < 12; i++) { V3 A = h.p[i], B = h.p[i + 1]; float by = B.y - A.y, bz = B.z - A.z, py = q.y - A.y, pz = q.z - A.z, k = sat((py * by + pz * bz) / (by * by + bz * bz + 1e-6f)), ey = py - by * k, ez = pz - bz * k, d = ey * ey + ez * ez; if (d < bd) { bd = d; c.t = (i + k) / 12; c.s = by * ez - bz * ey > 0 ? 1.f : -1.f; c.x = mixf(A.x, B.x, k); } } c.s *= std::sqrt(bd); return c; }
static float dHoja(const Hoja& h, V3 q) {
  float g = h.w + 0.3f, oy = std::max(std::max(h.mi.y - g - q.y, q.y - h.ma.y - g), 0.f), oz = std::max(std::max(h.mi.z - g - q.z, q.z - h.ma.z - g), 0.f), ox = std::max(std::max(h.mi.x - g - 1 - q.x, q.x - h.ma.x - g - 1), 0.f); if (ox + oy + oz > 1.2f) return std::sqrt(ox * ox + oy * oy + oz * oz) * 0.95f;
  Cerca c = cerca(h, q); float an = std::max(h.w * perfil(c.t), 0.28f), as = std::fabs(c.s), xs = c.x + h.pli * (as - 0.4f * h.w) - 0.30f * sstep(0.5f, 0.1f, as); return std::max(std::fabs(q.x - xs) - h.gro, as - an) * 0.68f;
}
template <class F> static void ponHoja(Model& m, Hoja h, F piel) { prepara(h); int M = m.mat([h, piel](const Ctx& c) { V3 q = c.l + h.ce; return piel(h, cerca(h, q), q); }); m.group(); m.use(M); m.custom(h.ce, h.ra, [h](V3 q) { return dHoja(h, q); }); }
// saca motas sueltas y tapa agujeros de un pixel: a 2 px por unidad se ven como suciedad
static void limpia(Shot& s, bool alto) {
  auto A = [&](int x, int y) -> uint8_t* { if (alto) y = wrapi(y, s.h); if (y < 0 || y >= s.h) return nullptr; return &s.px[((size_t)y * s.w + wrapi(x, s.w)) * 5]; };
  std::vector<uint8_t> v(s.w * s.h); for (int y = 0; y < s.h; y++) for (int x = 0; x < s.w; x++) v[y * s.w + x] = A(x, y)[3] > 127;
  auto V = [&](int x, int y) { if (alto) y = wrapi(y, s.h); if (y < 0) return 0; if (y >= s.h) y = s.h - 1; return (int)v[y * s.w + wrapi(x, s.w)]; };
  for (int y = 0; y < s.h; y++) for (int x = 0; x < s.w; x++) { int n = 0; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) if (i || j) n += V(x + i, y + j); uint8_t* q = A(x, y); if (v[y * s.w + x]) { q[3] = n < 2 ? 0 : 255; continue; } q[3] = 0; if (n < 8) continue; int c[3] = {0, 0, 0}, m = 0; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { uint8_t* r = A(x + i, y + j); if ((i || j) && r) { m++; for (int k = 0; k < 3; k++) c[k] += r[k]; } } for (int k = 0; k < 3; k++) q[k] = c[k] / m; q[3] = 255; q[4] = 0; }
}
static int calada(int argc, char** argv, Config cf, const std::vector<Tex>& ts) {
  std::string dir = ".", only; int ss = 3, threads = 2;
  for (int i = 1; i < argc; i++) { std::string a = argv[i]; auto nx = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); }; if (a == "--out") dir = nx(); else if (a == "--frames") only = nx(); else if (a == "--rots") nx(); else if (a == "--ss") ss = std::stoi(nx()); else if (a == "--threads") threads = std::stoi(nx()); else if (a == "--ppu") cf.ppu = std::stof(nx()); }
  TW() = cf.tileW; TH() = cf.tileH; PERIOD() = std::min(cf.tileW, cf.tileH); cf.tile = true; std::string sys = "mkdir -p '" + dir + "'"; if (std::system(sys.c_str())) return 1;
  FILE* fb = std::fopen((dir + "/" + cf.name + ".raw").c_str(), "wb"); FILE* fj = std::fopen((dir + "/" + cf.name + ".json").c_str(), "w"); if (!fb || !fj) return 1;
  std::fprintf(fj, "{\"name\":\"%s\",\"ppu\":%g,\"shots\":[", cf.name.c_str(), cf.ppu); bool first = true; size_t off = 0;
  for (auto& t : ts) { if (!only.empty() && ("," + only + ",").find("," + t.name + ",") == std::string::npos) continue; FIJOS().clear(); ALTOS().clear(); Model m; m.mat(mPlain(V3(0.5f, 0.5f, 0.5f))); t.fn(m, t.name, 0); m.finish(); copias(m, cf.tileW, cf.tileH, t.borde, t.alto);
    Shot s; render(cf, m, 0, 1, ss, threads, s); limpia(s, t.alto); size_t n = 0; for (size_t i = 3; i < s.px.size(); i += 5) n += s.px[i] == 0; std::printf("  %s hueco %.0f%%\n", t.name.c_str(), 100.0 * n / (s.w * (double)s.h)); std::fflush(stdout); std::fwrite(s.px.data(), 1, s.px.size(), fb);
    std::fprintf(fj, "%s\n{\"frame\":\"%s\",\"rot\":0,\"rots\":1,\"w\":%d,\"h\":%d,\"ax\":0,\"ay\":0,\"off\":%zu,\"weak\":[]}", first ? "" : ",", t.name.c_str(), s.w, s.h, off); first = false; off += s.px.size(); }
  std::fprintf(fj, "]}\n"); std::fclose(fb); std::fclose(fj); return 0;
}
