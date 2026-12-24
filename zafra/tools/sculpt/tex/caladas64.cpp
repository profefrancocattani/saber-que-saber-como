// Texturas caladas de 64x64: REJA, ALAMBRADO, BARANDA. Lo que no se dibuja queda transparente.
// q: dither=0.016 contrast=1.05 sat=1.05 sharpen=0.30
#include "caladas.inc"

// ---------- REJA: barrotes con forma de cania (nudos), hojas forjadas y una cadena pasante entre dos planchuelas ----------
static const float ZB = 42.667f;   // planchuela de arriba; la otra cae en el borde (z = 0 = 64)
static float barrotes(V3 q, float paso, float fase, float r) {   // cania de hierro: nudo cada 64/6
  float b = 1e9; int i = (int)std::floor((q.y - fase) / paso); for (int k = 0; k <= 1; k++) { float a = std::hypot(q.y - fase - (i + k) * paso, q.x); int j = wrapi(i + k, (int)(64 / paso)); float s = 64 / 6.f, z = md(q.z - ((j & 1) ? 5.3f : 0.f), s), d = std::min(z, s - z); b = std::min(b, (a - r * (1 - 0.09f * std::sin(PI * z / s)) - 0.48f * std::exp(-d * d * 1.7f)) * 0.8f); } return b;
}
static void reja(Model& m, const std::string&, float) {
  auto ox = [](V3 w) { return 0.22f * sstep(4, 0.5f, std::min(std::fabs(dz(w.z)), std::fabs(dz(w.z - ZB)))) - 0.06f; };
  int BA = m.mat(hierro(hop(0x5a6071, 0.32f, 501, ox))), PL = m.mat(hierro(hop(0x535969, 0.36f, 502))), CA = m.mat(hierro(hop(0x747a88, 0.26f, 504))), RE = m.mat(hierro(hop(0x868c98, 0.18f, 505)));
  grupoFijo(m); m.use(BA); m.custom(V3(0, 32, 32), 60, [](V3 q) { float z = wz(q.z); if (z < ZB) return barrotes(q, 8, 0, 1.02f); return std::max(barrotes(q, 16, 8, 1.02f), -99.f); });
  grupoFijo(m); m.use(PL); m.custom(V3(0, 32, 32), 60, [](V3 q) { float a = caja2(dz(q.z), q.x, 1.55f, 1.6f, 0.3f), b = caja2(dz(q.z - ZB), q.x, 1.45f, 1.6f, 0.3f); return std::min(a, b); });
  m.use(RE); for (int i = 0; i < 8; i++) { remache(m, 1.6f, i * 8, 0, 0.95f, 0.7f); remache(m, 1.6f, i * 8, ZB, 0.90f, 0.7f); }
  // hojas forjadas: nacen de la abrazadera como brotes de cania, abren hasta los barrotes vecinos y caen; arriba, un par mas chico
  MatFn hh = hierro(hop(0x6c7282, 0.26f, 503)); auto piel = [hh](const Hoja& h, Cerca c, V3 q) { Ctx k; k.w = q; k.l = q; k.t = c.t; k.n = V3(1, 0, 0); Surf s = hh(k); float a = std::fabs(c.s) / std::max(0.3f, h.w * perfil(c.t)); s.col = s.col * (1.12f - 0.34f * a); return s; };
  for (int k = 0; k < 4; k++) for (int s = -1; s <= 1; s += 2) { float y = 8 + 16 * k; auto hoja = [&](float w, float y0, float z0, float y1, float z1, float y2, float z2) { Hoja h; h.w = w; h.pli = -0.55f; h.gro = 0.55f; h.a = V3(1.0f, y + s * y0, z0); h.b = V3(3.6f, y + s * y1, z1); h.c = V3(1.7f, y + s * y2, z2); ponHoja(m, h, piel); }; hoja(1.35f, 0.9f, 7, 4.2f, 47, 7.7f, 14.0f); hoja(1.0f, 0.7f, 25.5f, 3.2f, 48, 5.8f, 32.0f); }
  m.use(PL); for (int k = 0; k < 4; k++) { float y = 8 + 16 * k; for (float z : {7.0f, 25.0f}) { m.group(); m.box(V3(0.8f, y, z), V3(1.7f, 1.75f, 0.90f), M3(), 0.25f); } }
  // cadena pasante: un eslabon por barrote
  grupoFijo(m); m.use(CA); m.custom(V3(0, 32, 53.33f), 60, [](V3 q) { float b = 1e9; int i = (int)std::floor(q.y / 16); for (int k = -1; k <= 1; k++) { int j = i + k; float y = q.y - (j * 16 + 8), z = dz(q.z - 53.33f), t = (wrapi(j, 4) & 1) ? 0.13f : -0.13f; float x = q.x - 1.9f - y * t; b = std::min(b, eslabon(y, z, x, 5.0f, 4.0f, 1.15f)); } return b * 0.95f; });
}

// ---------- ALAMBRADO: poste de quebracho, hilos lisos, uno de puas y varillas; pasto al pie ----------
static void alambrado(Model& m, const std::string&, float) {
  const float YP = 16; auto eje = [=](float z) { return YP + 0.9f * std::sin(z * 0.075f + 0.6f) + 0.35f * std::sin(z * 0.21f); };
  int PO = m.mat([=](const Ctx& c) { Surf s; float u = c.w.y - eje(c.w.z), a = std::atan2(c.w.x, u) * 3.4f; Veta v = veta(a, c.w.z, 128, 0.43f, 0.8f, 6); float n = gn(a * 0.5f, c.w.z * 0.10f, 0, 0, 6001), g = gn(a * 2.2f, c.w.z * 0.9f, 0, 0, 6002), raj = sstep(0.17f, 0.04f, std::fabs(gn(a * 0.75f + 3, c.w.z * 0.028f, 0, 0, 6003))); s.col = rampa(v.t * 0.62f + 0.24f + 0.20f * n + 0.06f * g, {hex(0x2f2424), hex(0x5a4a44), hex(0x857262), hex(0xb09c84)}); s.col = mix(s.col, hex(0x1a1216), raj * 0.85f); s.col = mix(s.col, hex(0x3f4a26), sstep(0.15f, 0.5f, n + 0.3f * g) * sstep(16, 4, c.w.z) * 0.6f); if (c.w.z > 55.2f) s.col = mix(s.col, hex(0x9c8468), 0.4f); s.spec = 0.05f; s.gloss = 10; s.bump = 0.10f * v.t - 0.35f * raj; return s; });
  m.group(); m.use(PO); m.custom(V3(0, YP, 28), 33, [=](V3 q) { float u = q.y - eje(q.z), an = std::atan2(q.x, u), r = 3.55f - 0.012f * q.z + 0.30f * std::sin(an * 3 + 1) + 0.22f * std::sin(an * 5 + q.z * 0.05f) + 0.9f * sstep(4, -1, q.z); float d = std::hypot(u, q.x * 0.95f) - r; float top = q.z - 56.2f - 0.42f * u + 0.15f * q.x; return std::max(d * 0.85f, top * 0.9f); });
  // hilos: panza suave entre poste y varilla
  static const float Z[6] = {7.75f, 15.75f, 24.25f, 33.25f, 42.25f, 50.75f}; int AL = m.mat([](const Ctx& c) { Surf s; float n = F(c.w, 0.12f, 0.12f, 6010, 3); s.col = mix(hex(0x757b87), hex(0x74391e), sstep(-0.02f, 0.30f, n)); s.metal = 0.2f; s.spec = 0.18f; s.gloss = 18; return s; });
  auto hz = [](int k, float y) { float u = md(y - 16, 64) / 64, p = 0.42f * std::fabs(std::sin(PI * 3 * u)); return Z[k] - p * (0.6f + 0.5f * h1(k, 6011)); };
  grupoFijo(m); m.use(AL); m.custom(V3(2, 32, 29), 60, [=](V3 q) { float b = 1e9; for (int k = 0; k < 6; k++) { float dzv = q.z - hz(k, q.y), x = q.x - 3.45f; if (std::fabs(dzv) > b + 0.5f) continue; if (k == 5) { float a = q.y * 2 * PI * 24 / 64; float d1 = std::hypot(dzv - 0.30f * std::sin(a), x - 0.30f * std::cos(a)) - 0.30f, d2 = std::hypot(dzv + 0.30f * std::sin(a), x + 0.30f * std::cos(a)) - 0.30f; b = std::min(b, std::min(d1, d2) * 0.75f); } else b = std::min(b, (std::hypot(dzv, x) - 0.37f) * 0.9f); } return b; });
  int PU = m.mat(hierro(hop(0x9aa0aa, 0.22f, 512))); m.use(PU); for (int i = 0; i < 8; i++) { float y = i * 8 + 4.2f, z = hz(5, y); for (int s = -1; s <= 1; s += 2) { m.group(0.1f); m.cone(V3(3.0f, y - 0.9f * s, z - 1.7f), V3(3.9f, y + 0.9f * s, z + 1.7f), 0.36f, 0.30f); } m.group(); m.cyl(V3(3.45f, y - 0.7f, z), V3(3.45f, y + 0.7f, z), 0.75f, 0.75f, 0.2f); }
  // varillas y ataduras
  int VA = m.mat([](const Ctx& c) { Surf s; float v = gn(c.w.y * 2.6f, c.w.z * 0.16f, 0, 0, 6020), g = gn(c.w.y * 5.0f, c.w.z * 1.2f, 0, 0, 6021); s.col = rampa(0.5f + 0.4f * v + 0.12f * g, {hex(0x3a2a22), hex(0x6b5240), hex(0x9a7c5e)}); s.spec = 0.05f; s.bump = 0.05f * v; return s; });
  for (float y : {37.33f, 58.67f}) { m.use(VA); m.group(); m.box(V3(3.9f, y, 28.6f), V3(0.6f, 0.95f, 24.4f), rotX(y > 40 ? 0.8f : -0.9f), 0.35f); m.use(AL); for (int k = 0; k < 6; k++) { m.group(); m.tor(V3(3.9f, y, hz(k, y)), V3(0, 0.25f, 1), 1.0f, 0.34f); } }
  m.use(AL); for (int k = 0; k < 6; k++) { m.group(); m.box(V3(3.7f, YP + (k & 1 ? 0.6f : -0.5f), Z[k] - 0.1f), V3(0.42f, 0.42f, 1.0f), M3(), 0.1f); }   // grampas
  // pasto: matas al pie del poste y briznas salteadas
  for (int t = 0; t < 3; t++) { static const uint32_t P[3][3] = {{0x3f3a1c, 0x7a6c30, 0xb39c56}, {0x2c3a1a, 0x55682a, 0x8a9444}, {0x4a3520, 0x856338, 0xb8935a}}; int GR = m.mat([t](const Ctx& c) { Surf s; float h = sat(c.w.z / 11); s.col = rampa(0.18f + 0.75f * h, {hex(P[t][0]), hex(P[t][1]), hex(P[t][2])}); s.spec = 0.05f; return s; }); m.use(GR);
    for (int i = t; i < 66; i += 3) { bool pie = i < 30; float y = pie ? YP + 7.5f * hs(i, 6030) : 64 * h1(i, 6031), al = (pie ? 6 : 3.2f) + (pie ? 7 : 4.5f) * h1(i, 6032) * h1(i, 6033), x = pie ? 4.2f + 2 * h1(i, 6034) : 1 + 4 * h1(i, 6035), in = al * (0.55f * hs(i, 6036) + (pie ? 0.05f * (y - YP) : 0)); m.group(); m.bez(V3(x, y, -1), V3(x, y + in * 0.25f, al * 0.6f), V3(x + 0.5f, y + in, al), 0.62f, 0.30f); } }
}

// ---------- BARANDA: pasamanos a 34, balaustres de cania y un eslabon forjado en cada panio ----------
static void baranda(Model& m, const std::string&, float) {
  int PA = m.mat([](const Ctx& c) { Surf s = hierro(hop(0x5c6272, 0.22f, 520))(c); float u = sstep(32.2f, 33.8f, c.w.z) * sstep(-0.2f, 0.25f, F(c.w, 1 / 32.f, 0.1f, 6101, 3)); s.col = mix(s.col, hex(0xa2a6ac), u * 0.7f); s.spec += 0.2f * u; return s; });   // lustrado por las manos
  int BA = m.mat(hierro(hop(0x5a6071, 0.32f, 521))), PO = m.mat(hierro(hop(0x505666, 0.34f, 522))), ES = m.mat(hierro(hop(0x757b89, 0.24f, 523))), RE = m.mat(hierro(hop(0x868c98, 0.18f, 524)));
  grupoFijo(m); m.use(PA); m.custom(V3(0, 32, 30), 60, [](V3 q) { return std::min(caja2(q.z - 32.35f, q.x, 1.65f, 2.3f, 0.9f), caja2(q.z - 30.3f, q.x, 0.7f, 1.3f, 0.2f)); });
  grupoFijo(m); m.use(BA); m.custom(V3(0, 32, 16), 60, [](V3 q) { return std::min(caja2(q.z - 25.4f, q.x, 0.85f, 1.2f, 0.25f), caja2(q.z - 4.6f, q.x, 1.0f, 1.3f, 0.25f)); });
  // balaustres entre las dos planchuelas; los del medio de cada panio dejan lugar al eslabon
  for (int k = 0; k < 2; k++) for (float o : {5.6f, 10.4f, 21.6f, 26.4f}) { float y = k * 32 + o; m.use(BA); m.group(0.25f); m.cyl(V3(0, y, 4), V3(0, y, 26), 0.82f, 0.82f, 0.1f); for (float z : {10.f, 15.f, 20.f}) m.ell(V3(0, y, z), V3(1.25f, 1.25f, 0.75f)).k(0.4f); }
  for (int k = 0; k < 2; k++) { float y = k * 32 + 16; m.use(ES); m.group(); m.custom(V3(1, y, 15), 13, [y](V3 q) { return eslabon(q.z - 15, q.y - y, q.x - 0.9f, 5.2f, 3.4f, 1.05f); }); m.use(BA); m.group(0.3f); m.cyl(V3(0, y, 4), V3(0, y, 26), 0.72f, 0.72f, 0.1f); m.ell(V3(0.2f, y, 15), V3(1.3f, 1.5f, 1.9f)).k(0.5f); }
  // aros entre el pasamanos y la planchuela
  m.use(ES); for (int i = 0; i < 12; i++) { float y = 64 * (i + 0.5f) / 12; m.group(); m.tor(V3(0.2f, y, 27.9f), V3(1, 0, 0), 1.35f, 0.55f); }
  // postes con zapata
  for (int k = 0; k < 2; k++) { float y = k * 32; m.use(PO); m.group(0.2f); m.box(V3(0, y, 15.5f), V3(1.6f, 1.55f, 15.5f), M3(), 0.35f); m.box(V3(0.3f, y, 25.4f), V3(2.1f, 2.1f, 1.3f), M3(), 0.4f); m.box(V3(0.3f, y, 4.6f), V3(2.1f, 2.1f, 1.4f), M3(), 0.4f); m.box(V3(0.4f, y, 0.55f), V3(3.0f, 3.8f, 0.75f), M3(), 0.3f); m.box(V3(0.2f, y, 2.0f), V3(2.0f, 2.2f, 1.2f), M3(), 0.5f).k(0.5f); m.use(RE); remache(m, 2.3f, y, 25.4f, 0.95f, 0.7f); remache(m, 2.3f, y, 4.6f, 0.95f, 0.7f); for (int s = -1; s <= 1; s += 2) { m.group(); m.ell(V3(1.7f, y + s * 3.0f, 1.35f), V3(0.6f, 0.65f, 0.5f)); } }
}

int main(int c, char** v) { return calada(c, v, muro("CALADAS64", 64, 64), {{"REJA", reja}, {"ALAMBRADO", alambrado, false}, {"BARANDA", baranda, false}}); }
