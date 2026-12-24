// objcomun.hpp: piezas y materiales que comparten objetos.cpp, proyectiles.cpp y efectos.cpp.
// Vive fuera de models/ para que editarlo no obligue a recompilar los modelos de los demas.
#pragma once
#include "../sculpt.hpp"
namespace sc {
enum Rampa { HIERRO, HUESO, BAGAZO, CUERO, LADRILLO, OXIDO, PIEL, SANGRE, MELAZA, BRONCE, VERDIN, CANAVERAL, NOCHE, CENIZA, BRASA, LUZMALA };
// color lineal del tono i (0..15) de una rampa de tools/palette.py
inline V3 pal(int r, float i) {
  static const float P5[6] = {0, 4, 8, 12, 15, 16}, P6[6] = {0, 4, 8, 11, 13, 15};
  static const uint32_t H[16][6] = {{0x07070c, 0x23242f, 0x4b4f5c, 0x868a93, 0xcfd2d2, 0}, {0x120e18, 0x443a42, 0x8b7c6e, 0xcfc0a0, 0xfff8e2, 0}, {0x140c10, 0x4a3020, 0x8f6630, 0xcfa050, 0xf5de98, 0}, {0x100810, 0x33191a, 0x643722, 0x9c6338, 0xd39f6a, 0}, {0x150812, 0x451a22, 0x833a30, 0xb9624a, 0xe79c7c, 0}, {0x160709, 0x4c1710, 0x933410, 0xcf5e18, 0xf59a42, 0}, {0x1a0a10, 0x4d2520, 0x8a4c36, 0xc0805a, 0xeebd92, 0}, {0x130308, 0x430712, 0x86101a, 0xc4242a, 0xf06858, 0}, {0x0a0407, 0x28100b, 0x5c280c, 0xa35a10, 0xe2a02c, 0}, {0x130c08, 0x4a320c, 0x8f6a14, 0xd3a92c, 0xffe98a, 0}, {0x050f14, 0x0f3a3c, 0x236f66, 0x56ad92, 0xaaead0, 0}, {0x080f0e, 0x1b3018, 0x40601f, 0x82992f, 0xccd96c, 0}, {0x05051a, 0x151a46, 0x2e3f86, 0x5f7cc4, 0xabc6f2, 0}, {0x0d0716, 0x33203f, 0x66476c, 0xa07c9c, 0xdcc0d2, 0}, {0x4a0a08, 0xa8200a, 0xf05a0c, 0xffa31e, 0xffdc5a, 0xfffbdc}, {0x04383c, 0x0a7a70, 0x22c49a, 0x78f0b8, 0xc0ffd8, 0xf6fff4}};
  int n = r >= BRASA ? 6 : 5; const float* p = r >= BRASA ? P6 : P5; i = clampf(i, 0, 15); int k = 0; while (k < n - 2 && i > p[k + 1]) k++;
  auto s = [](uint32_t h) { return V3(((h >> 16) & 255) / 255.f, ((h >> 8) & 255) / 255.f, (h & 255) / 255.f); };
  return lin(mix(s(H[r][k]), s(H[r][k + 1]), (i - p[k]) / (p[k + 1] - p[k])));
}
// color de luz propia: compensa el mapeo de tonos para que caiga justo en la rampa
inline V3 brillo(int r, float i) { V3 c = pal(r, i); auto f = [](float v) { return v / (1 - 0.18f * v); }; return V3(f(c.x), f(c.y), f(c.z)); }
inline Surf luz(int r, float i) { Surf s; s.col = brillo(r, i); s.emit = 1; s.spec = 0; s.gloss = 1; return s; }

// cuanto se corrio el modelo entero (ver correr): los materiales que miden contra un punto fijo usan wl(c)
inline V3& DESP() { static V3 o; return o; }
inline V3 wl(const Ctx& c) { return c.w - DESP(); }

// hacia donde esta la camara en la rotacion que se fotografia (la pone runVistas). cam = V3() en un material significa: usar VISTA()
inline V3& VISTA() { static V3 v(1, 0, 0); return v; }
inline V3 mira(V3 cam) { return dot(cam, cam) > 0 ? cam : VISTA(); }

// ---------- materiales ----------
// tono de rampa movido por ruido
inline MatFn mTono(int r, float lo, float hi, float fr = 0.4f, float bump = 0.15f, float spec = 0.12f, float gloss = 12) { return [=](const Ctx& c) { Surf s; float n = fbm(c.l, fr, 4) * 0.5f + 0.5f; s.col = pal(r, mixf(lo, hi, sat((n - 0.5f) * 1.9f + 0.5f))); s.bump = bump * n; s.spec = spec; s.gloss = gloss; return s; }; }
// metal bruniado con manchas (r2 = rampa de la mancha), rayones y borde gastado
inline MatFn mBrunido(int r, float t, int r2, float t2, float k = 0.3f, float fr = 0.4f, float gloss = 45) { return [=](const Ctx& c) { Surf s; float n = fbm(c.l + V3(3.1f), fr, 4) * 0.5f + 0.5f, m = sstep(1 - k - 0.1f, 1 - k + 0.1f, n + 0.18f * fbm(c.l, fr * 5, 2)); float ray = noise(V3(c.l.x * 2.2f, c.l.y * 2.2f, c.l.z * 0.35f), 1); s.col = mix(pal(r, t + 1.1f * ray + (n - 0.5f) * 2.5f), pal(r2, t2 + (n - 0.5f) * 5), m); s.metal = 1 - m * 0.85f; s.spec = mixf(0.95f, 0.1f, m); s.gloss = mixf(gloss, 7, m); s.bump = 0.1f * m * n; return s; }; }
// madera: veta a lo largo del eje a (0 x, 1 y, 2 z) de la pieza
inline MatFn mMadera(int a, float lo, float hi, float sem = 0, int r = BAGAZO) { return [=](const Ctx& c) { Surf s; float u = a == 0 ? c.l.x : (a == 1 ? c.l.y : c.l.z), v = a == 0 ? c.l.y : c.l.x, w = a == 2 ? c.l.y : c.l.z; V3 q(v * 1.0f + sem * 7.3f, w * 1.0f + sem * 3.1f, u * 0.13f + sem); q = q + V3(noise(q * 0.7f) * 0.6f); float g = ridge(q, 0.9f, 3) * 0.5f + 0.5f, n = fbm(V3(u * 0.12f, v * 0.3f, w * 0.3f) + V3(sem * 5), 1, 3) * 0.5f + 0.5f; s.col = pal(r, mixf(lo, hi, sat(g * 0.75f + (n - 0.5f) * 0.9f + 0.1f))); s.bump = 0.22f * g; s.spec = 0.08f; s.gloss = 8; return s; }; }
// papel: crema con fibra, pliegues y manchas
inline MatFn mPapel(float lo = 11, float hi = 15) { return [=](const Ctx& c) { Surf s; float n = fbm(c.l, 0.35f, 4) * 0.5f + 0.5f, f = std::fabs(noise(c.l + V3(9), 0.28f)); s.col = pal(HUESO, mixf(lo, hi, sat(n * 1.5f - 0.1f)) - 2.2f * sstep(0.08f, 0.0f, f)); s.bump = 0.2f * n - 0.25f * sstep(0.1f, 0.0f, f); s.spec = 0.05f; s.gloss = 6; return s; }; }
// soga o hilo torcido: vueltas en diagonal
inline MatFn mSoga(int r, float lo, float hi, float paso = 2.2f) { return [=](const Ctx& c) { Surf s; float a = std::atan2(c.l.y, c.l.x), w = std::sin(a * 1.0f + c.l.z * paso) * 0.5f + 0.5f; s.col = pal(r, mixf(lo, hi, w)); s.bump = 0.25f * w; s.spec = 0.04f; s.gloss = 5; return s; }; }
// vidrio con liquido, visto con la camara en la direccion cam. Borde oscuro, centro que deja pasar la luz, ventana reflejada
struct VidrioP { int r = CANAVERAL; float borde = 3, medio = 9, claro = 14; float nivel = 1e9f; int rv = VERDIN; float vacio = 5; float luzp = 0.35f; };
inline MatFn mVidrio(V3 cam, VidrioP v) { return [=](const Ctx& c) { Surf s; float f = sat(dot(c.n, cam)), k = sstep(0.12f, 0.8f, f), g = sat(0.62f * c.n.y - 0.25f * c.n.z + 0.42f); float n = fbm(wl(c), 0.3f, 3); float t = mixf(v.borde, v.medio, k) + (v.claro - v.medio) * k * sstep(0.25f, 0.8f, g) + n * 1.2f; V3 col = pal(v.r, t);
    if (wl(c).z > v.nivel) { col = mix(col, pal(v.rv, mixf(v.borde, v.vacio, k) + 2.5f * g * k), 0.85f); } float me = std::fabs(wl(c).z - v.nivel); if (me < 0.35f) col = mix(col, pal(v.r, v.claro + 1), 0.75f * k);
    s.col = col; s.emit = v.luzp; s.spec = 1.3f; s.gloss = 70; float hl = sstep(0.13f, 0.05f, std::fabs(c.n.y + 0.52f)) * sstep(0.55f, 0.35f, std::fabs(c.n.z)); s.col = mix(s.col, V3(1.2f, 1.25f, 1.1f), hl * 0.85f); return s; }; }

// grupo sin cuerpo que lleva pintura sobre piezas de otros grupos: c y R acotan la zona
inline void lienzo(Model& m, V3 c, float R) { m.group(); m.custom(c, R, [](V3) { return 50.f; }); }

// pixel de pantalla (ppu 2) de un punto, contado desde el punto o: sirve para letras y dibujos nitidos
inline void pixel(const Ctx& c, V3 o, V3 cam, int& px, int& py) { V3 up = cross(cam, V3(0, 1, 0)); if (up.z < 0) up = -up; px = (int)std::floor(c.w.y * 2 + 0.001f) - (int)std::lround(o.y * 2); py = (int)std::floor(dot(c.w, up) * 2 + 0.001f) - (int)std::lround(dot(o + DESP(), up) * 2); }

// ---------- piezas chicas ----------
// bala: vaina de laton con culote y punta de plomo. p = culote, d = hacia la punta
inline void bala(Model& m, V3 p, V3 d, float L, float r, int VAI, int PLO) { d = norm(d); m.group(); m.use(VAI); m.cyl(p + d * 0.5f, p + d * (L * 0.63f), r, r * 0.97f, 0.12f); m.cyl(p, p + d * 0.75f, r * 1.24f, r * 1.24f, 0.18f); m.group(); m.use(PLO); m.cone(p + d * (L * 0.58f), p + d * (L * 0.86f), r * 0.84f, r * 0.4f); }
// clavo: p = cabeza, d = hacia la punta
inline void clavo(Model& m, V3 p, V3 d, float L, float r, int MET) { d = norm(d); m.group(); m.use(MET); m.cone(p, p + d * L, r, r * 0.3f); m.cyl(p - d * 0.3f, p + d * 0.3f, r * 2.3f, r * 2.3f, 0.15f); }
// remache: cabeza de hongo en p mirando a d, con vastago de largo L para atras
inline void remache(Model& m, V3 p, V3 d, float r, float L, int MET) { d = norm(d); m.group(); m.use(MET); m.ell(p, V3(r, r, r * 0.78f), frameZ(d)); m.box(p - d * (r * 1.0f), V3(r * 1.3f, r * 1.3f, r * 1.0f), frameZ(d)).sub(0.15f); if (L > 0) m.cyl(p, p - d * L, r * 0.52f, r * 0.5f, 0.15f); }
// tuerca hexagonal
inline void tuerca(Model& m, V3 c, V3 eje, float R, float h, int MET) { M3 F = frameZ(eje); m.group(); m.use(MET); m.custom(c, R * 1.3f + h, [=](V3 q) { V3 l = F.inv(q - c); float ax = std::fabs(l.x), ay = std::fabs(l.y); float hx = std::max(ax * 0.866f + ay * 0.5f, ay) - R; float d = std::max(hx, std::fabs(l.z) - h); return std::max(d, R * 0.52f - std::sqrt(l.x * l.x + l.y * l.y)); }); }
// destello de cuatro puntas mirando a la camara. r = largo de la punta. Va adelantado para que no haga sombra sobre la pieza
inline void destello(Model& m, V3 p, float r, V3 cam, int rampa, float g = 0) { p += cam * 16; M3 F; F.c = cam; F.a = rotX(0) * V3(0, std::cos(rad(g)), 0); F.a = norm(V3(0, 1, 0) * std::cos(rad(g)) + cross(cam, V3(0, 1, 0)) * std::sin(rad(g))); F.b = cross(F.c, F.a); int M = m.mat([=](const Ctx& c) { float d = len(wl(c) - p) / r; return luz(rampa, 15.5f - 6.5f * d); });
  m.group(); m.use(M); m.custom(p, r + 0.5f, [=](V3 q) { V3 l = F.inv(q - p); float x = std::fabs(l.x), y = std::fabs(l.y), a = std::sqrt(x / r) + std::sqrt(y / r); float d = (a - 1) * r * 0.42f; return std::max(d, std::fabs(l.z) - 0.35f) * 0.7f; }); m.sph(p, r * 0.17f); }
// ---------- melaza viva, luz mala y llamas ----------
// melaza oscura y brillante con hilos encendidos que hacen remolino. um = grosor de los hilos, cal = calor (0..15)
// hilo de calor: 0 en el centro de la veta. El ruido va girado para que no se le note la cuadricula
inline float veta(V3 q) { static const M3 G = rotX(37) * rotY(23) * rotZ(51); q = G * q; V3 w(noise(q * 0.9f + V3(11)), noise(q * 0.9f + V3(23)), noise(q * 0.9f + V3(37))); q += w * 1.7f; V3 w2(noise(q * 1.9f + V3(3)), noise(q * 1.9f + V3(71)), noise(q * 1.9f + V3(53))); q += w2 * 0.55f; return std::fabs(noise(q) + 0.35f * noise(q * 2.1f + V3(9))); }
inline MatFn mMelazaViva(float fr = 0.35f, float um = 0.11f, float cal = 15, V3 sem = V3()) { return [=](const Ctx& c) { V3 q = wl(c) * fr + sem; float v = veta(q); if (v < um) return luz(BRASA, cal - 9 * v / um); Surf s; float n = noise(q * 2.f) * 0.5f + 0.5f; s.col = pal(MELAZA, 3.2f + 2.5f * n + 5 * sstep(um * 2.2f, um, v)); s.spec = 1.5f; s.gloss = 55; s.bump = 0.2f * n; return s; }; }
// fuego por capas: centro claro, orillas oscuras y punta fria. z0 = base, h = alto
inline MatFn mLlama(V3 cam, int r, V3 base, V3 dir, float h, float top = 15.5f) { return [=](const Ctx& c) { V3 k = mira(cam); float f = sat(dot(c.n, k)), a = dot(wl(c) - base, dir) / h; V3 q = wl(c), u = norm(cross(k, dir)); float n = noise(V3(dot(q, u) * 0.75f, dot(q, dir) * 0.24f, 3)); float t = top - 9.0f * std::pow(1 - f, 1.15f) - 6.5f * std::pow(sat(a), 1.7f) + 2.4f * n; return luz(r, clampf(t, 3, 15)); }; }
// llama con lenguas: b = base, d = hacia donde sube, h = alto, r = grosor
inline void llama(Model& m, V3 cam, V3 b, V3 d, float h, float r, float fase, int rampa, float top = 15.5f) {
  d = norm(d); M3 F = frameZ(d, dot(cam, cam) > 0 ? cam : V3(0.3f, 1, 0.2f)); int L = m.mat(mLlama(cam, rampa, b, d, h, top)); m.group(); m.use(L); auto P = [&](float x, float y, float z) { return b + F * V3(x, y, z); };
  float s = std::sin(fase), c = std::cos(fase); m.sph(P(0, 0, r * 0.75f), r); m.bez(P(0, 0, r * 0.7f), P(0, s * r * 1.5f, h * 0.55f), P(0, -s * r * 0.9f, h), r * 0.9f, 0.12f).k(r * 0.5f);
  m.bez(P(0.1f, r * 0.4f, r * 0.6f), P(0, r * (1.5f + 0.3f * c), h * 0.35f), P(0, r * (1.15f + 0.5f * s), h * (0.66f + 0.1f * c)), r * 0.55f, 0.1f).k(r * 0.4f); m.bez(P(0.1f, -r * 0.4f, r * 0.6f), P(0, -r * (1.5f - 0.3f * c), h * 0.3f), P(0, -r * (1.2f - 0.5f * s), h * (0.55f - 0.12f * c)), r * 0.5f, 0.1f).k(r * 0.4f);
}
// tarro de vidrio con melaza encendida: b = base del tarro, R radio, H alto. trapo = mecha encendida
inline void tarro(Model& m, V3 cam, Bone b, float R, float H, int MET, int TRAPO, float sem, bool trapo, float fase = 0, V3 dl = V3(0, 0, 1)) {
  V3 eje = b.r.c; float niv = H * 0.72f; MatFn viva = mMelazaViva(0.33f * 4.6f / R, 0.13f, 15, V3(sem * 3.7f)); V3 o = b.o;
  int VI = m.mat([=](const Ctx& c) { float z = dot(wl(c) - o, eje); float f = sat(dot(c.n, cam)); Surf s; if (z > 0.9f && z < niv) { s = viva(c); s.spec *= 0.25f; if (f < 0.42f) { s.emit = 0; s.col = mix(pal(MELAZA, 5), pal(OXIDO, 13), sstep(0.1f, 0.42f, f)); s.spec = 1; s.gloss = 40; } } else { s.col = z < 1 ? pal(MELAZA, 6 + 5 * f + 2.5f * std::sin(len(wl(c) - o) * 2.4f)) : pal(BRONCE, 6 + 5 * f); s.emit = 0.3f; s.spec = 1.4f; s.gloss = 60; }
    V3 u = norm(cross(mira(cam), eje)); if (dot(u, V3(0, -0.28f, 0.8f)) > 0) u = -u; float hl = sstep(0.13f, 0.05f, std::fabs(dot(c.n, u) + 0.5f)) * sstep(0.6f, 0.4f, std::fabs(dot(c.n, eje))); if (hl > 0.45f) { s.col = V3(1.1f, 1.1f, 0.95f); s.emit = 0.6f; } return s; });
  m.group(); m.use(VI); m.cyl(b(0, 0, 0), b(0, 0, H * 0.86f), R, R, R * 0.2f); m.cyl(b(0, 0, H * 0.8f), b(0, 0, H * 0.95f), R * 0.78f, R * 0.78f).k(R * 0.25f);
  m.group(); m.use(MET); m.cyl(b(0, 0, H * 0.9f), b(0, 0, H * 1.03f), R * 0.92f, R * 0.88f, 0.25f); m.tor(b(0, 0, H * 0.86f), eje, R * 0.86f, R * 0.09f); m.cap(b(0, R * 0.98f, H * 0.62f), b(0, R * 0.95f, H * 0.98f), R * 0.085f); m.cap(b(0, -R * 0.98f, H * 0.62f), b(0, -R * 0.95f, H * 0.98f), R * 0.085f);
  if (trapo) { m.group(); m.use(TRAPO); m.cone(b(0, 0, H), b(0, R * 0.12f, H * 1.2f), R * 0.42f, R * 0.3f).bumpy(0.2f, 0.8f); llama(m, cam, b(0, R * 0.1f, H * 1.16f), dl, H * 0.62f, R * 0.42f, fase, BRASA); }
  m.light(b(0, 0, H * 0.5f) + cam * (R * 2.2f), V3(1, 0.45f, 0.1f), R * 4.5f, 1.1f);
}
// ampolla de vidrio con luz mala: tapas de bronce y un hilo de luz adentro
inline void ampolla(Model& m, V3 cam, Bone b, float R, float H, int MET, float fase) {
  V3 eje = b.r.c, o = b.o, u = norm(cross(cam, eje)); int VI = m.mat([=](const Ctx& c) { float z = dot(wl(c) - o, eje) / H, y = dot(wl(c) - o, u) / R; float f = sat(dot(c.n, cam)); float cx = 0.42f * std::sin(z * 9 + fase) * std::sin(z * PI); float an = 0.34f * std::sin(sat((z - 0.12f) / 0.76f) * PI) + 0.12f; float d = std::fabs(y - cx) / an; float t = 15.5f - 5.5f * d - 1.5f * noise(wl(c) * 0.8f); if (f < 0.25f) t = std::min(t, 2.5f + 10 * f); Surf s = luz(LUZMALA, std::max(1.2f, t));
    float hl = sstep(0.13f, 0.05f, std::fabs(c.n.y + 0.55f)) * sstep(0.7f, 0.5f, std::fabs(dot(c.n, eje))); if (hl > 0.5f && f > 0.2f) s = luz(LUZMALA, 15); return s; });
  m.group(); m.use(VI); m.ell(b(0, 0, H * 0.5f), V3(R, R, H * 0.43f), b.r);
  m.group(); m.use(MET); for (int s = 0; s < 2; s++) { float z = s ? H : 0, g = s ? -1.f : 1.f; m.cyl(b(0, 0, z), b(0, 0, z + g * H * 0.1f), R * 0.8f, R * 0.92f, 0.2f); m.tor(b(0, 0, z + g * H * 0.13f), eje, R * 0.84f, R * 0.14f); } m.sph(b(0, 0, H + R * 0.25f), R * 0.3f); m.tor(b(0, 0, H + R * 0.72f), norm(cam - eje * dot(cam, eje)), R * 0.34f, R * 0.12f);
  for (int i = 0; i < 3; i++) { float a = 0.9f + i * 2.094f; V3 q(std::cos(a) * R, std::sin(a) * R, 0); m.bez(b(q.x * 0.9f, q.y * 0.9f, H * 0.12f), b(q.x * 1.38f, q.y * 1.38f, H * 0.5f), b(q.x * 0.9f, q.y * 0.9f, H * 0.88f), R * 0.1f, R * 0.1f); }
  m.light(b(0, 0, H * 0.5f) + cam * (R * 2.5f), V3(0.25f, 1, 0.75f), R * 5, 1.2f);
}
// corre todo el modelo: sirve para apoyar el frente del objeto justo en el origen
inline void correr(Model& m, V3 o) { for (auto& p : m.pr) { p.a += o; if (p.kind != BOX && p.kind != ELL) p.b += o; p.c += o; p.bc += o; p.off += o; } for (auto& l : m.lights) l.p += o; for (auto& w : m.weak) w.p += o; DESP() += o; }
// ---------- fuego, humo y nubes ----------
// ---------- bola de fuego de lomos: cuerpo hinchado con grietas calientes entre bulto y bulto ----------
// El dibujo vive en coordenadas divididas por R: cuando la bola crece, los mismos lomos se agrandan.
struct LomosP { V3 o; float R = 12; V3 esc = V3(0.85f, 1, 1); float amp = 0.28f; float f = 1.5f; V3 sem; float roto = 0; float T = 13; float kh = 3; float orilla = 5; float centro = 0; float lim = 0; int r = BRASA; int rs = MELAZA; float ts = 3; float ds = 4; float brillo = 1.0f; float solo = 0; float luzp = 0; float rug = 0.2f; float turb = 0; float fino = 1; };
inline float lomos(V3 u, const LomosP& p) { float a = std::min(1.f, voronoi(u + p.sem, p.f) * 1.7f); if (p.fino <= 0) { a = 1 - (1 - a) * (1 - a); return 0.84f * a + 0.08f; } float b = std::min(1.f, voronoi(u + p.sem * 1.7f + V3(4), p.f * 2.3f) * 1.7f); a = 1 - (1 - a) * (1 - a); return 0.68f * a + 0.32f * mixf(0.5f, b, p.fino); }
inline void bolaLomos(Model& m, V3 cam, LomosP p) {
  int M = m.mat([=](const Ctx& c) { V3 q = wl(c) - p.o, u = q / p.R; float h = lomos(u, p), f = sat(dot(c.n, mira(cam))), n = fbm(u * 1.4f + p.sem * 2.3f, 1, 3); V3 k = mira(cam), pl = q - k * dot(q, k); float r = len(pl) / p.R; if (p.turb > 0) h = sat(h + p.turb * fbm(u * 3.1f + p.sem * 1.9f, 1, 3));
    float t = p.T + p.kh * (h - 0.45f) - p.orilla * std::pow(1 - f, 1.3f) - p.centro * r * r + 4.5f * n; if (p.solo > 0 || t < p.lim) { Surf s; s.col = pal(p.rs, p.ts + p.ds * h + 1.5f * n); s.emit = p.luzp; s.spec = p.brillo; s.gloss = 24; s.bump = p.rug * noise(q * 0.8f); return s; } return luz(p.r, clampf(t, 1, 15)); });
  m.group(); m.use(M); m.custom(p.o, p.R * (1.15f + p.amp) + 1, [=](V3 q) { V3 l = q - p.o, u = l / p.R; float d0 = (len(V3(u.x / p.esc.x, u.y / p.esc.y, u.z / p.esc.z)) - 1) * p.R * std::min(p.esc.x, std::min(p.esc.y, p.esc.z)); if (d0 > p.R * p.amp * 1.3f + 1) return d0 - p.R * p.amp; float h = lomos(u, p), n = noise(u * 1.1f + p.sem * 3.1f); float d = d0 - p.R * p.amp * (h - 0.35f) - p.R * p.amp * 0.55f * n; if (p.roto > 0) { float g = fbm(u * 1.5f + p.sem * 5.3f, 1, 2) * 0.5f + 0.5f; d = std::max(d, (g - (1.02f - p.roto)) * p.R * 0.9f); } return d * 0.5f; });
}
// lengua suelta: nace en a, se curva por b y termina en c. Color por largo: caliente en la raiz
inline void lengua(Model& m, V3 cam, V3 a, V3 b, V3 c, float r1, float r2, int rampa, float t1, float t2) { int M = m.mat([=](const Ctx& x) { float f = sat(dot(x.n, mira(cam))); return luz(rampa, clampf(mixf(t1, t2, x.t) - 4.5f * std::pow(1 - f, 1.3f) + 1.6f * noise(wl(x) * 0.6f), 1.5f, 15)); }); m.group(); m.use(M); m.bez(a, b, c, r1, r2); }
// gota de melaza: oscura en el medio, ambar en la orilla y con un brillo chico
inline MatFn mGota(V3 cam, float claro = 11, float em = 0.18f, float br = 2.2f) { return [=](const Ctx& c) { Surf s; float f = sat(dot(c.n, mira(cam))), n = noise(wl(c) * 0.8f); s.col = pal(MELAZA, 4 + (claro - 4) * std::pow(1 - f, 1.1f) + 1.2f * n); s.spec = br; s.gloss = 70; s.emit = em; return s; }; }
// igual que runMain pero avisa a los materiales desde donde se mira cada rotacion
inline int runVistas(int argc, char** argv, Config cf, BuildFn build) {
  std::string dir = ".", only, rotsS; int ss = 3, threads = 2; for (int i = 1; i < argc; i++) { std::string a = argv[i]; auto nx = [&]() { return std::string(i + 1 < argc ? argv[++i] : ""); }; if (a == "--out") dir = nx(); else if (a == "--frames") only = nx(); else if (a == "--rots") rotsS = nx(); else if (a == "--ss") ss = std::stoi(nx()); else if (a == "--threads") threads = std::stoi(nx()); else if (a == "--ppu") cf.ppu = std::stof(nx()); }
  auto has = [](const std::string& l, const std::string& k) { return l.empty() || ("," + l + ",").find("," + k + ",") != std::string::npos; }; std::string sys = "mkdir -p '" + dir + "'"; if (std::system(sys.c_str())) return 1;
  FILE* fb = std::fopen((dir + "/" + cf.name + ".raw").c_str(), "wb"); FILE* fj = std::fopen((dir + "/" + cf.name + ".json").c_str(), "w"); if (!fb || !fj) return 1; std::fprintf(fj, "{\"name\":\"%s\",\"ppu\":%g,\"shots\":[", cf.name.c_str(), cf.ppu); bool first = true; size_t off = 0;
  for (auto& f : cf.frames) { if (!has(only, f.name)) continue; for (int r = 0; r < f.rots; r++) { if (!has(rotsS, std::to_string(r))) continue; float th = rad(f.rots > 1 ? r * 45.f : 0.f), el = rad(cf.elev); VISTA() = V3(std::cos(th) * std::cos(el), std::sin(th) * std::cos(el), std::sin(el)); DESP() = V3();
      Model m; m.mat(mPlain(V3(0.5f, 0.5f, 0.5f))); build(m, f.name, 0); m.finish(); Shot s; render(cf, m, r, f.rots, ss, threads, s); std::fwrite(s.px.data(), 1, s.px.size(), fb); std::fprintf(fj, "%s\n{\"frame\":\"%s\",\"rot\":%d,\"rots\":%d,\"w\":%d,\"h\":%d,\"ax\":%.2f,\"ay\":%.2f,\"off\":%zu,\"weak\":[]}", first ? "" : ",", f.name.c_str(), r, f.rots, s.w, s.h, s.ax, s.ay, off); first = false; off += s.px.size(); } }
  std::fprintf(fj, "]}\n"); std::fclose(fb); std::fclose(fj); return 0;
}
}  // namespace sc
