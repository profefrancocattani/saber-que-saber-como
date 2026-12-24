// q: dither=0.03 contrast=1.12 sat=1.12 sharpen=0.35
// Pistola de remaches a vapor: cilindro de hierro con aletas de bronce, manometro en la culata, manguera y peine de remaches al rojo.
#include "manos.hpp"
using namespace sc;
static void build(Model& m, const std::string& f, float) {
  float px = 223, py = 246, dx = 54.5f, yaw = 1.0f, pit = 9, rol = -2, aguja = -20, paso = 0, calor = 0; int fuego = 0; V3 codoD(32, -15, -32), codoI(38, 12.5f, -34);
  if (f == "f0") { py = 243; px = 224; dx = 51; pit = 10.5f; aguja = 14; paso = 0.45f; fuego = 1; }
  if (f == "f1") { py = 248; px = 222; dx = 50.5f; pit = 8.5f; rol = 0; aguja = -8; paso = 0; fuego = 2; }
  if (f == "v0") { py = 256; px = 229; dx = 51; pit = 13; yaw = 6; rol = 8; aguja = 112; calor = 1; }
  Bone W; W.r = rotZ(yaw) * rotY(-pit) * rotX(rol); W.o = enPixel(px, py, dx);
  auto w = [&](float x, float y, float z) { return W(x, y, z); }; auto D = [&](float x, float y, float z) { return W.dir(V3(x, y, z)); }; auto loc = [W](V3 q) { return W.r.inv(q - W.o); };
  int BRO = m.mat(mTaller(m, W, mtBronce())), HIE = m.mat(mTaller(m, W, mtHierro())), PAV = m.mat(mTaller(m, W, mtPavon())), QUE = m.mat(mMadera(m, W, hex(0x2e140c), hex(0x7a4424), 1.6f, 0.15f)), NEG = m.mat(mPlain(hex(0x0c0808), 0.02f));
  // hierro que se pone al rojo hacia la boca
  MatFn hf = m.mats[HIE].fn; int NARIZ = m.mat([=, &m](const Ctx& c) { Surf s = hf(c); if (calor <= 0) return s; V3 l = loc(c.w); float t = sat((l.x - 14.5f) / 17) + 0.12f * fbm(l, 0.8f, 3); if (t < 0.22f) { s.col = mix(s.col, hex(0x6a1408), sat(t * 4)); return s; } Surf e; float k = sat((t - 0.22f) / 0.75f), fa = sat(-dot(c.n, norm(c.w))); float ri = rincon(m, c.w, c.n, 0.9f), ca = sstep(0.62f, 0.74f, fbm(l, 1.1f, 3) * 0.5f + 0.5f); k = k * (0.42f + 0.62f * fa) * (0.86f + 0.20f * c.n.z) * (1 - 0.55f * ri) * (1 - 0.45f * ca); e.col = k < 0.45f ? mix(hex(0x8a1608), hex(0xe04a0a), k / 0.45f) : mix(hex(0xe04a0a), hex(0xffd050), (k - 0.45f) / 0.55f); e.emit = 1; e.spec = 0; return e; });
  int ROJO = m.mat([=](const Ctx& c) { Surf s; float fa = sat(-dot(c.n, norm(c.w))), n = fbm(c.w - W.o, 0.9f, 3); float k = sat(fa * 0.9f + 0.25f * n + 0.12f); s.col = k < 0.6f ? mix(hex(0x9a1c08), hex(0xf05a0c), k / 0.6f) : mix(hex(0xf05a0c), hex(0xffc848), (k - 0.6f) / 0.4f); s.emit = 1; s.spec = 0; return s; });

  // manijas y manos
  V3 a0 = w(-2.6f, -7.6f, -7.2f), a1 = w(-1.2f, -7.0f, 3.6f), b0 = w(13.0f, 4.2f, -0.6f), b1 = w(11.8f, 13.4f, -2.0f);
  auto barra = [](V3 a, V3 b, float r) { return [=](V3 q) { V3 ba = b - a; float t = sat(dot(q - a, ba) / dot(ba, ba)); return len(q - a - ba * t) - r; }; };
  Agarre g; g.centro = mix(a0, a1, 0.46f); g.eje = norm(a1 - a0); g.dorso = D(-0.60f, -0.79f, 0.10f); g.codo = codoD; g.pulDir = V3(0.48f, 0.12f, -0.86f); g.pulPunta = w(0.4f, -5.6f, -1.2f); g.pulPolo = V3(-0.85f, 0.45f, -0.2f);
  Mano der = agarrar(false, g, barra(a0, a1, 1.55f)); Manga mg; mg.desde = 7; esculpirMano(m, der, mg);
  Agarre z; z.centro = mix(b0, b1, 0.56f); z.eje = norm(b0 - b1); z.dorso = D(-0.52f, 0.05f, 0.85f); z.codo = codoI; z.pulDir = V3(0.55f, 0.35f, -0.75f); z.pulPunta = mix(b0, b1, 0.12f) + D(-1.6f, 0, -1.3f); z.pulPolo = V3(-0.5f, 0.8f, 0.2f);
  Mano izq = agarrar(true, z, barra(b0, b1, 1.5f)); mg.desde = 8; esculpirMano(m, izq, mg);

  // manija derecha: barra de madera entre dos brazos de hierro; gatillo de palanca
  m.group(); m.use(QUE); m.cap(mix(a0, a1, 0.05f), mix(a0, a1, 0.95f), 1.5f); m.group(); m.use(HIE); m.sph(a1, 1.35f); m.sph(a0, 1.35f); m.bez(a1, w(0.6f, -6.4f, 5.0f), w(1.2f, -3.4f, 3.6f), 0.85f, 1.0f); m.bez(a0, w(-0.6f, -7.0f, -7.2f), w(1.0f, -3.2f, -4.0f), 0.85f, 1.0f);
  // manija izquierda
  m.group(); m.use(QUE); m.cap(mix(b0, b1, 0.18f), mix(b0, b1, 0.92f), 1.45f); m.group(); m.use(BRO); m.sph(b1, 1.75f); m.cyl(b0, mix(b0, b1, 0.16f), 1.9f, 1.6f, 0.2f);
  // cuerpo: tapa de bronce, cilindro, aletas y tapa delantera
  m.group(); m.use(BRO); m.cyl(w(-1.3f, 0, 0), w(1.4f, 0, 0), 4.95f, 5.1f, 0.6f); m.cyl(w(-2.2f, 0, 0), w(0.5f, 0, 0), 3.75f, 3.75f, 0.35f); m.cyl(w(-2.9f, 0, 0), w(-1.55f, 0, 0), 3.05f).sub(0.05f).mat_(BRO);
  m.group(); m.use(HIE); for (int i = 0; i < 10; i++) { float a = rad(i * 36 + 18); m.sph(w(-1.3f, std::cos(a) * 4.4f, std::sin(a) * 4.4f), 0.42f); }
  m.group(); m.use(PAV); m.cyl(w(1, 0, 0), w(15, 0, 0), 4.05f); m.group(); for (int i = 0; i < 8; i++) { m.use(i & 1 ? HIE : BRO); m.cyl(w(2.5f + i * 1.5f, 0, 0), w(3.05f + i * 1.5f, 0, 0), 5.65f, 5.65f, 0.12f); }
  m.group(); m.use(BRO); m.cyl(w(14.4f, 0, 0), w(16.8f, 0, 0), 5.0f, 4.6f, 0.5f);
  // nariz, cano y estampa: van levantados respecto del cilindro para que asomen
  const float K = 2.7f; m.group(); m.use(NARIZ); m.cone(w(15.5f, 0, 1.2f), w(21, 0, K), 3.9f, 2.7f); m.cyl(w(20, 0, K), w(35, 0, K), 2.25f, 2.10f, 0.1f).k(0.4f); m.cyl(w(23.6f, 0, K), w(24.8f, 0, K), 2.9f, 2.9f, 0.2f).k(0.1f); m.cyl(w(28.4f, 0, K), w(29.4f, 0, K), 2.75f, 2.75f, 0.2f).k(0.1f); m.cyl(w(33.2f, 0, K), w(36.4f, 0, K), 2.6f, 3.1f, 0.4f).k(0.1f); m.cyl(w(35, 0, K), w(38, 0, K), 1.7f).sub(0.1f).mat_(NEG);
  // manometro mirando a quien juega
  { M3 E; E.c = D(-1, 0, 0); E.a = D(0, -1, 0); E.b = D(0, 0, 1); V3 o = w(-1.85f, 0, 0); float ag = aguja;
    m.group(); m.use(m.mat([=](const Ctx& c) { V3 l = E.inv(c.w - o); Surf s; float r = std::sqrt(l.x * l.x + l.y * l.y), a = std::atan2(l.x, l.y) * 180 / PI, n = fbm(l, 0.7f, 3) * 0.5f + 0.5f; s.col = mix(hex(0xe6d8b0), hex(0xa8905e), sat(n * 1.4f - 0.35f)); s.spec = 0.5f; s.gloss = 50;
      float m30 = std::fabs(a / 30 - std::round(a / 30)) * 30, m10 = std::fabs(a / 10 - std::round(a / 10)) * 10, arc = r * PI / 180; bool esc = std::fabs(a) < 136; if (esc && r > 2.0f && r < 2.65f && m30 * arc < 0.13f) s.col = hex(0x1c1418); if (esc && r > 2.35f && r < 2.65f && m10 * arc < 0.07f) s.col = hex(0x2c2020); if (a > 70 && a < 136 && r > 2.25f && r < 2.72f) s.col = mix(s.col, hex(0xb01c18), 0.85f);
      float ca = std::cos(rad(ag)), sa = std::sin(rad(ag)), lo = l.x * sa + l.y * ca, la = l.x * ca - l.y * sa; if (lo > -0.8f && lo < 2.35f && std::fabs(la) < 0.20f - 0.05f * lo) { s.col = hex(0x8a1210); s.spec = 0.2f; } if (r < 0.48f) { s.col = hex(0x9a7020); s.metal = 0.6f; } float br = l.x * 0.7f - l.y * 0.7f; if (br > -2.1f && br < -1.5f && std::fabs(l.x * 0.7f + l.y * 0.7f) < 1.5f) s.col = mix(s.col, V3(1, 1, 1), 0.45f); return s; }));
    m.cyl(o + E.c * -0.3f, o, 3.08f); }
  // valvula de alivio arriba y purgadores
  m.group(); m.use(BRO); m.cyl(w(8.2f, -1.6f, 4.0f), w(8.2f, -2.4f, 7.2f), 0.75f, 0.62f, 0.15f); m.cyl(w(8.2f, -2.4f, 7.0f), w(8.2f, -2.6f, 7.9f), 1.05f, 0.9f, 0.2f); m.use(HIE); m.cap(w(8.2f, -2.5f, 8.0f), w(4.6f, -3.4f, 8.4f), 0.32f); m.sph(w(4.6f, -3.4f, 8.4f), 0.62f);
  // manguera acanalada
  { V3 p = w(5.5f, -5.0f, -0.5f), q = enPixel(px + 98, py - 34, dx + 3), r = enPixel(px + 84, 352, dx - 8); m.group(); m.use(m.mat(mManguera(p, q, r))); m.bez(p, q, r, 1.55f, 1.65f); m.group(); m.use(BRO); m.cyl(w(5.5f, -3.6f, -0.5f), w(5.5f, -6.2f, -0.4f), 2.0f, 2.1f, 0.25f); }
  // peine: canaleta de hierro con remaches al rojo que entran por la izquierda
  { V3 e0 = w(19.0f, 1.0f, 3.0f), e1 = w(18.0f, 14.5f, 6.6f), d = norm(e1 - e0), up = norm(D(0, 0, 1) - d * dot(D(0, 0, 1), d)), la = cross(up, d); float L = len(e1 - e0); M3 E; E.a = d; E.b = -la; E.c = up; if (dot(cross(E.a, E.b), E.c) < 0) E.b = la;
    m.group(); m.use(HIE); m.box((e0 + e1) * 0.5f - up * 0.9f, V3(L * 0.5f, 1.0f, 0.55f), E, 0.12f); m.box((e0 + e1) * 0.5f - up * 0.35f, V3(L * 0.5f + 1, 0.42f, 0.5f), E).sub(0.03f); m.box(w(19.2f, 1.2f, 2.4f), V3(1.8f, 2.6f, 2.8f), W.r, 0.5f);
    m.group(); m.use(ROJO); for (int i = 0; i < 7; i++) { float t = 3.4f + (i - paso) * 1.95f; V3 c = e0 + d * t; if (t < 2.6f || t > L + 0.6f) continue; m.cyl(c - up * 1.0f, c + up * 0.9f, 0.52f, 0.52f, 0.05f); m.ell(c + up * 1.05f, V3(0.92f, 0.92f, 0.62f), E); m.light(c + up * 2.6f, V3(1, 0.40f, 0.10f), 9, 0.9f); } }
  if (calor > 0) { m.light(w(27, 0, 9), V3(1, 0.36f, 0.08f), 26, 2.6f); V3 v = w(8.2f, -2.6f, 8.6f); humareda(m, {{v + V3(0, -0.4f, 1.0f), 1.5f}, {v + V3(0, -1.4f, 3.2f), 2.1f}, {v + V3(0, -3.0f, 5.6f), 2.8f}, {v + V3(0, -5.6f, 7.8f), 3.4f}, {v + V3(0, -3.6f, 9.8f), 3.6f}, {v + V3(1, -8.2f, 11.5f), 3.6f}, {v + V3(1, -5.4f, 14.2f), 3.2f}}, 4.2f, 0xe8e2d4, 0x8a8288, 0.42f); }
  if (fuego) {
    V3 b = w(38, 0, 2.7f); Fuego a; a.c = b + V3(4, 0, 0); a.semilla = fuego == 1 ? 3 : 11; a.r = 12.5f; a.nucleo = 0.46f; a.ruido = 0.16f; a.fr = 0.5f;
    if (fuego == 1) a.leng = {{90, 24, 1.15f}, {48, 20, 0.92f}, {134, 20, 0.98f}, {4, 20, 1.0f}, {178, 18, 0.95f}, {-40, 22, 0.8f}, {222, 22, 0.8f}}; else a.leng = {{70, 22, 1.05f}, {112, 20, 1.1f}, {26, 22, 1.08f}, {156, 22, 1.05f}, {-16, 20, 0.95f}, {198, 20, 0.98f}, {-58, 20, 0.7f}, {242, 18, 0.7f}};
    llamarada(m, a); chispas(m, b, fuego == 1 ? 13 : 15, 11, 22, fuego == 1 ? 1.1f : 3.4f, 0.24f); m.light(w(33, 0, 11), V3(1.0f, 0.60f, 0.24f), 50, 5.0f); m.light(w(10, 3, 18), V3(1.0f, 0.54f, 0.18f), 52, fuego == 1 ? 2.6f : 2.0f);
  }
}
int main(int c, char** v) { return runMain(c, v, camaraArma("v_remachadora", {"i0", "f0", "f1", "v0"}), build); }
