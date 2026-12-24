// paredes.hpp: ayudas para las texturas de pared de ZAFRA.
// Ruido que se repite con el lado exacto del cuadro (TW x TH), ladrillo de familia, chorreados, letras y programa principal.
#pragma once
#include "../sculpt.hpp"
namespace pw {
using namespace sc;
inline float& TW() { static float v = 64; return v; }   // ancho del cuadro en unidades
inline float& TH() { static float v = 64; return v; }   // alto del cuadro en unidades
inline float md(float a, float n) { a = std::fmod(a, n); return a < 0 ? a + n : a; }
inline float wy(float a) { return md(a, TW()); }
inline float wz(float a) { return md(a, TH()); }
inline float dy(float a) { float w = TW(); return md(a + w * 0.5f, w) - w * 0.5f; }  // diferencia horizontal con vuelta
inline float dz(float a) { float h = TH(); return md(a + h * 0.5f, h) - h * 0.5f; }  // diferencia vertical con vuelta
inline float h1(int a, int b = 0) { return hash3(a, b + 31, 7); }
inline float hs(int a, int b = 0) { return h1(a, b) * 2 - 1; }

// ---------- ruido de gradiente 2D con periodo propio en cada lado ----------
inline const float* gradT() { static float t[512]; static bool ok = [] { for (int i = 0; i < 256; i++) { t[i * 2] = std::cos(i * 2 * PI / 256); t[i * 2 + 1] = std::sin(i * 2 * PI / 256); } return true; }(); (void)ok; return t; }
inline float gn(float y, float z, int ny, int nz, int sd) {
  float fy = std::floor(y), fz = std::floor(z); int iy = (int)fy, iz = (int)fz; float u = y - fy, v = z - fz; const float* T = gradT();
  auto G = [&](int a, int b) { int k = (hsh(wrapi(iy + a, ny), wrapi(iz + b, nz), sd) >> 9) & 255; return T[k * 2] * (u - a) + T[k * 2 + 1] * (v - b); };
  float s = u * u * u * (u * (u * 6 - 15) + 10), t = v * v * v * (v * (v * 6 - 15) + 10);
  return 1.45f * mixf(mixf(G(0, 0), G(1, 0), s), mixf(G(0, 1), G(1, 1), s), t);
}
// frecuencias en celdas por unidad; se redondean para que el dibujo cierre
inline float N(V3 w, float fy, float fz, int sd) { int ny = std::max(1, (int)std::lround(fy * TW())), nz = std::max(1, (int)std::lround(fz * TH())); return gn(w.y * ny / TW(), w.z * nz / TH(), ny, nz, sd); }
inline float F(V3 w, float fy, float fz, int sd, int oct = 4, float g = 0.5f) { float a = 1, s = 0, n = 0; for (int i = 0; i < oct; i++) { s += a * N(w, fy, fz, sd + i * 131); n += a; a *= g; fy *= 2; fz *= 2; } return s / n * 1.35f; }
inline float RG(V3 w, float fy, float fz, int sd, int oct = 3, float g = 0.5f) { float a = 1, s = 0, n = 0; for (int i = 0; i < oct; i++) { s += a * (1 - 2 * std::fabs(N(w, fy, fz, sd + i * 71))); n += a; a *= g; fy *= 2; fz *= 2; } return s / n; }
// ruido suelto (sin periodo) en coordenadas de la pieza: s = semilla de la pieza
inline float L(float y, float z, float s) { return gn(y + s * 37.7f, z + s * 91.3f, 0, 0, 5 + (int)(s * 977)); }
inline float LF(float y, float z, float s, int oct = 3) { float a = 1, r = 0, n = 0, f = 1; for (int i = 0; i < oct; i++) { r += a * L(y * f, z * f, s + i * 0.137f); n += a; a *= 0.5f; f *= 2; } return r / n * 1.3f; }
// celdas: f1 y f2 = distancias a los dos centros mas cercanos (en celdas), id = numero de celda 0..1, cy cz = vector al centro
struct Cel { float f1, f2, id, cy, cz; };
inline Cel W(V3 w, float fy, float fz, int sd, float jit = 0.9f) {
  int ny = std::max(1, (int)std::lround(fy * TW())), nz = std::max(1, (int)std::lround(fz * TH())); float y = w.y * ny / TW(), z = w.z * nz / TH(); int iy = (int)std::floor(y), iz = (int)std::floor(z); Cel r{1e9f, 1e9f, 0, 0, 0};
  for (int a = -1; a <= 1; a++) for (int b = -1; b <= 1; b++) { int cy = wrapi(iy + a, ny), cz = wrapi(iz + b, nz); float py = iy + a + 0.5f + jit * (hash3(cy, cz, sd) - 0.5f), pz = iz + b + 0.5f + jit * (hash3(cy, cz, sd + 500) - 0.5f); float d = std::sqrt((py - y) * (py - y) + (pz - z) * (pz - z)); if (d < r.f1) { r.f2 = r.f1; r.f1 = d; r.id = hash3(cy, cz, sd + 900); r.cy = py - y; r.cz = pz - z; } else if (d < r.f2) r.f2 = d; }
  return r;
}
// curva entre varios colores
inline V3 rampa(float t, std::initializer_list<V3> c) { int n = (int)c.size(); t = sat(t) * (n - 1); int i = std::min(n - 2, (int)t); return mix(c.begin()[i], c.begin()[i + 1], t - i); }

// ---------- ladrillo de familia: hileras de 8, ladrillos de 16. Los del borde son iguales en todas las texturas ----------
struct Lad { int key; float y, z, ly, lz; bool borde; };
inline Lad ladrilloEn(float y, float z) {
  z = wz(z); int r = (int)std::floor(z / 8); bool odd = r & 1; int c = (int)std::floor((y + (odd ? 8 : 0)) / 16); Lad b; b.y = c * 16 + (odd ? 0 : 8); b.z = r * 8 + 4; b.ly = y - b.y; b.lz = z - b.z;
  int n = (int)std::lround(TW() / 16); int cc = wrapi(c, n); b.borde = odd && cc == 0; b.key = b.borde ? 5000 + r : r * 40 + cc + (int)TW() * 7; return b;
}
// 0 en el borde lateral del cuadro, 1 adentro: sirve para que texturas distintas coincidan al ponerlas juntas
inline float adentro(float y, float a = 3, float b = 16) { float d = std::fabs(dy(y)); return sstep(a, b, d); }
// ruido que en el borde lateral depende solo de la altura (mismo valor en toda la familia)
inline float Fe(V3 w, float fy, float fz, int sd, int oct = 4, float a = 3, float b = 16) { float k = adentro(w.y, a, b); float e = 0; { float z = wz(w.z), am = 1, n = 0, f = fz; for (int i = 0; i < oct; i++) { int nz = std::max(1, (int)std::lround(f * 128)); e += am * gn(0.37f, z * nz / 128, 0, nz, sd + 17 + i * 131); n += am; am *= 0.5f; f *= 2; } e = e / n * 1.35f; } return k >= 1 ? F(w, fy, fz, sd, oct) : mixf(e, F(w, fy, fz, sd, oct), k); }

// ---------- chorreados: cada gota baja desde (y,z) ----------
struct Gota { float y, z, l, w, k; };
inline float chorro(V3 w, const std::vector<Gota>& v, float ond = 0.5f) {
  float m = 0; for (auto& g : v) { float d = dz(g.z - w.z - TH() * 0.5f) + TH() * 0.5f; if (d < 0 || d > g.l) continue; float t = d / g.l; float y = dy(w.y - g.y - ond * gn(w.z * 0.13f, g.y, 0, 0, 77)); float an = g.w * (1 - 0.55f * t); float a = 1 - std::fabs(y) / an; if (a <= 0) continue; m = std::max(m, sat(a * 1.6f) * (1 - t) * g.k * sstep(0, 0.6f, d + 0.3f)); }
  return m;
}

// ---------- letras propias, 5x7 ----------
inline const char* letra(char c) {
  switch (c) {
    case 'A': return "01110100011000111111100011000110001"; case 'B': return "11110100011000111110100011000111110"; case 'C': return "01111100001000010000100001000001111"; case 'D': return "11110100011000110001100011000111110";
    case 'E': return "11111100001000011110100001000011111"; case 'F': return "11111100001000011110100001000010000"; case 'G': return "01111100001000010011100011000101111"; case 'H': return "10001100011000111111100011000110001";
    case 'I': return "11111001000010000100001000010011111"; case 'L': return "10000100001000010000100001000011111"; case 'M': return "10001110111010110101100011000110001"; case 'N': return "10001110011010110011100011000110001";
    case 'O': return "01110100011000110001100011000101110"; case 'P': return "11110100011000111110100001000010000"; case 'R': return "11110100011000111110101001001010001"; case 'S': return "01111100001000001110000010000111110";
    case 'T': return "11111001000010000100001000010000100"; case 'U': return "10001100011000110001100011000101110"; case 'V': return "10001100011000110001010100101000100"; case 'Z': return "11111000010001000100010001000011111";
    case '0': return "01110100011001110101110011000101110"; case '1': return "00100011000010000100001000010001110"; case '2': return "01110100010000100010001000100011111"; case '3': return "11110000010000101110000010000111110";
    case '4': return "00010001100101010010111110001000010"; case '5': return "11111100001111000001000010000111110"; case '6': return "01110100001000011110100011000101110"; case '7': return "11111000010001000100010000100001000";
    case '8': return "01110100011000101110100011000101110"; case '9': return "01110100011000101111000010000101110"; case '.': return "00000000000000000000000000110001100";
  }
  return "00000000000000000000000000000000000";
}
// cobertura 0..1 de un renglon centrado en (0,0). u a la derecha, v arriba, px = tamano del punto en unidades
inline float texto(const char* s, float u, float v, float px = 0.5f, float py = 0) {
  if (py <= 0) py = px; int n = (int)std::strlen(s); float an = (n * 6 - 1) * px, x = (u + an * 0.5f) / px, y = (3.5f * py - v) / py; if (x < 0 || y < 0 || y >= 7) return 0; int i = (int)(x / 6); if (i >= n) return 0; int cx = (int)(x - i * 6); if (cx >= 5) return 0; return letra(s[i])[(int)y * 5 + cx] == '1' ? 1.f : 0.f;
}

// ---------- mapa precalculado que se repite: alturas o mascaras complejas ----------
struct Mapa {
  int w = 0, h = 0; float ey = 1, ez = 1; std::vector<float> v;
  float& at(int i, int j) { return v[(size_t)wrapi(j, h) * w + wrapi(i, w)]; }
  float at(int i, int j) const { return v[(size_t)wrapi(j, h) * w + wrapi(i, w)]; }
  float operator()(float y, float z) const { float a = y * ey - 0.5f, b = z * ez - 0.5f, fa = std::floor(a), fb = std::floor(b); int i = (int)fa, j = (int)fb; float u = a - fa, t = b - fb; u = u * u * (3 - 2 * u); t = t * t * (3 - 2 * t); return mixf(mixf(at(i, j), at(i + 1, j), u), mixf(at(i, j + 1), at(i + 1, j + 1), u), t); }
  float operator()(V3 p) const { return (*this)(p.y, p.z); }
};
inline Mapa mapa(std::function<float(V3)> f, int res = 6) {  // res = muestras por unidad
  Mapa m; m.w = (int)std::lround(TW() * res); m.h = (int)std::lround(TH() * res); m.ey = m.w / TW(); m.ez = m.h / TH(); m.v.resize((size_t)m.w * m.h);
  std::atomic<int> r(0); auto go = [&]() { int j; while ((j = r++) < m.h) for (int i = 0; i < m.w; i++) m.v[(size_t)j * m.w + i] = f(V3(0, (i + 0.5f) / m.ey, (j + 0.5f) / m.ez)); }; std::thread a(go), b(go); a.join(); b.join(); return m;
}
inline Mapa borroso(const Mapa& m, float r) {  // promedio en dos pasadas, r en unidades
  Mapa o = m; int k = std::max(1, (int)std::lround(r * m.ey));
  for (int pas = 0; pas < 2; pas++) { Mapa t = o; for (int j = 0; j < m.h; j++) { float s = 0; for (int i = -k; i <= k; i++) s += o.at(i, j); for (int i = 0; i < m.w; i++) { t.at(i, j) = s / (2 * k + 1); s += o.at(i + k + 1, j) - o.at(i - k, j); } } for (int i = 0; i < m.w; i++) { float s = 0; for (int j = -k; j <= k; j++) s += t.at(i, j); for (int j = 0; j < m.h; j++) { o.at(i, j) = s / (2 * k + 1); s += t.at(i, j + k + 1) - t.at(i, j - k); } } }
  return o;
}
// ---------- piezas ----------
// relieve propio sin sobrepaso: f devuelve unidades y mx es su maximo. (disp() a secas se pasa de largo si f > 0.5)
inline Prim& rel(Prim& p, float mx, std::function<float(V3)> f) { float da = mx * 2.1f; return p.disp(da, [=](V3 l) { return clampf(f(l), -4 * mx, mx) / da; }); }
inline std::vector<int>& FIJOS() { static std::vector<int> v; return v; }   // grupos que ya se repiten solos: no se copian
inline std::vector<int>& ALTOS() { static std::vector<int> v; return v; }   // grupos que se repiten solos en alto: se copian solo a los lados
inline void grupoAlto(Model& m, float k = 0) { m.group(k); ALTOS().push_back((int)m.gr.size() - 1); }
inline void grupoFijo(Model& m, float k = 0) { m.group(k); FIJOS().push_back((int)m.gr.size() - 1); }
// superficie de altura h(y,z) que cubre todo el cuadro. tope = altura maxima, pend = pendiente maxima esperada
inline Prim& relieve(Model& m, std::function<float(V3)> h, float tope, float pend = 1.2f) { float k = 1 / std::sqrt(1 + pend * pend); return m.custom(V3(0, TW() / 2, TH() / 2), std::hypot(TW(), TH()) / 2 + 24, [=](V3 q) { float a = q.x - tope; if (a > 1.5f) return a; return (q.x - h(q)) * k; }); }
// copia los grupos que tocan el borde (menos los fijos)
inline void copias(Model& m, float W, float H, float margen, bool alto) {
  size_t n = m.gr.size(); for (size_t gi = 0; gi < n; gi++) { Group g = m.gr[gi]; if (g.br < 0 || std::find(FIJOS().begin(), FIJOS().end(), (int)gi) != FIJOS().end()) continue;
    bool so = std::find(ALTOS().begin(), ALTOS().end(), (int)gi) != ALTOS().end();
    for (int i = -1; i <= 1; i++) for (int j = alto && !so ? -1 : 0; j <= (alto && !so ? 1 : 0); j++) { if (!i && !j) continue; V3 o(0, i * W, j * H), c = g.bc + o; if (c.y + g.br < -margen || c.y - g.br > W + margen || c.z + g.br < -margen || c.z - g.br > H + margen) continue;
      Group ng = g; ng.bc = c; ng.i0 = (int)m.pr.size(); for (int k = g.i0; k < g.i1; k++) { Prim p = m.pr[k]; p.a += o; p.b = (p.kind == BOX || p.kind == ELL) ? p.b : p.b + o; p.c += o; p.bc += o; p.off += o; m.pr.push_back(p); } ng.i1 = (int)m.pr.size(); m.gr.push_back(ng); } }
  std::vector<Group> g2; for (auto& g : m.gr) { if (g.br < 0 || g.bc.y + g.br < -margen || g.bc.y - g.br > W + margen || g.bc.z + g.br < -margen || g.bc.z - g.br > H + margen) continue; g2.push_back(g); } m.gr = g2;
}
// remache redondo en la pared: cabeza apoyada en x
inline void remache(Model& m, float x, float y, float z, float r, float alto = 0.75f) { m.group(); m.ell(V3(x, y, z), V3(r * alto, r, r)); }

// ---------- programa principal: igual que runMain, con copias por textura ----------
// alto = false: no copia piezas hacia arriba y abajo (texturas con zocalo o puertas). borde = cuanto sobresalen piezas o sombras
struct Tex { std::string name; BuildFn fn; bool alto = true; float borde = 8; };
inline int correr(int argc, char** argv, Config cf, const std::vector<Tex>& ts) {
  std::string dir = ".", only; int ss = 3, threads = 2;
  for (int i = 1; i < argc; i++) { std::string a = argv[i]; auto nx = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); }; if (a == "--out") dir = nx(); else if (a == "--frames") only = nx(); else if (a == "--rots") nx(); else if (a == "--ss") ss = std::stoi(nx()); else if (a == "--threads") threads = std::stoi(nx()); else if (a == "--ppu") cf.ppu = std::stof(nx()); }
  TW() = cf.tileW; TH() = cf.tileH; PERIOD() = std::min(cf.tileW, cf.tileH); cf.tile = true;
  std::string sys = "mkdir -p '" + dir + "'"; if (std::system(sys.c_str())) return 1;
  FILE* fb = std::fopen((dir + "/" + cf.name + ".raw").c_str(), "wb"); FILE* fj = std::fopen((dir + "/" + cf.name + ".json").c_str(), "w"); if (!fb || !fj) return 1;
  std::fprintf(fj, "{\"name\":\"%s\",\"ppu\":%g,\"shots\":[", cf.name.c_str(), cf.ppu); bool first = true; size_t off = 0;
  for (auto& t : ts) { if (!only.empty() && ("," + only + ",").find("," + t.name + ",") == std::string::npos) continue; FIJOS().clear(); ALTOS().clear(); Model m; m.mat(mPlain(V3(0.5f, 0.5f, 0.5f))); t.fn(m, t.name, 0); m.finish();
    copias(m, cf.tileW, cf.tileH, t.borde, t.alto);
    Shot s; render(cf, m, 0, 1, ss, threads, s);
    for (int y = 0; y < s.h; y++) for (int x = 0; x < s.w; x++) { uint8_t* q = &s.px[((size_t)y * s.w + x) * 5]; if (q[3] == 255) continue; if (q[3] > 0) { q[3] = 255; continue; }  // rayo perdido en un canto: toma el promedio de los vecinos
      int n = 0, c[3] = {0, 0, 0}; for (int j = -1; j <= 1; j++) for (int i = -1; i <= 1; i++) { uint8_t* r = &s.px[((size_t)wrapi(y + j, s.h) * s.w + wrapi(x + i, s.w)) * 5]; if ((i || j) && r[3] > 0) { n++; for (int k = 0; k < 3; k++) c[k] += r[k]; } } if (n) { for (int k = 0; k < 3; k++) q[k] = c[k] / n; q[3] = 255; q[4] = 0; } } std::fwrite(s.px.data(), 1, s.px.size(), fb);
    std::fprintf(fj, "%s\n{\"frame\":\"%s\",\"rot\":0,\"rots\":1,\"w\":%d,\"h\":%d,\"ax\":0,\"ay\":0,\"off\":%zu,\"weak\":[]}", first ? "" : ",", t.name.c_str(), s.w, s.h, off); first = false; off += s.px.size(); }
  std::fprintf(fj, "]}\n"); std::fclose(fb); std::fclose(fj); return 0;
}
// luz pareja de toda la familia: arriba a la izquierda y bastante de frente, asi las sombras son cortas
inline Config muro(const char* nombre, float w, float h) { Config cf; cf.name = nombre; cf.tile = true; cf.tileW = w; cf.tileH = h; cf.key = V3(-0.44f, 0.66f, 0.62f); cf.rim = 0.15f; return cf; }
}  // namespace pw
