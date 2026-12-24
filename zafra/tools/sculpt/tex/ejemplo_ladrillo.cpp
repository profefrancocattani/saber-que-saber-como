// Ejemplo de textura repetible: muro de ladrillo comun con hollin. 64x64 unidades = 128x128 px.
// En modo textura el muro es el plano x=0, el relieve sale hacia +X, y va a la derecha y z hacia arriba.
#include "../sculpt.hpp"
using namespace sc;
static void build(Model& m, const std::string&, float) {
  int MOR = m.mat(mNoise(hex(0x3b322f), hex(0x6d6256), 0.5f, 0.3f, 0.03f));
  int BR = m.mat([](const Ctx& c) { Surf s; float id = hash3((int)std::lround(c.w.y * 0.0f + c.t), 1, 1); (void)id; float n = fbm(c.w, 0.5f, 4) * 0.5f + 0.5f, big = fbm(c.w, 1 / 32.f, 3) * 0.5f + 0.5f; V3 a = mix(hex(0x5e2620), hex(0xb0563a), n); s.col = mix(a, hex(0x2a1a1c), sstep(0.5f, 0.8f, big)); s.bump = 0.35f * n; s.spec = 0.05f; s.gloss = 6; return s; });
  m.group(); m.use(MOR); m.box(V3(-4, 32, 32), V3(4, 40, 40)).bumpy(0.3f, 0.5f);
  const float bh = 8, bw = 16; int rows = 8, cols = 4; m.use(BR);
  for (int r = 0; r < rows; r++) for (int c = 0; c < cols; c++) { int k = r * 10 + c; float ox = (r & 1) ? bw / 2 : 0; float y = c * bw + bw / 2 + ox, z = r * bh + bh / 2; float dp = hash1(k) * 0.9f; m.group(); m.box(V3(0.4f + dp, y, z), V3(1.6f, bw / 2 - 0.65f, bh / 2 - 0.6f), rotX((hash1(k + 50) - 0.5f) * 2.5f) * rotZ((hash1(k + 90) - 0.5f) * 3), 0.6f).bumpy(0.45f, 0.4f); }
}
int main(int c, char** v) { Config cf; cf.name = "LADRILLO_T"; cf.tile = true; cf.tileW = 64; cf.tileH = 64; cf.key = V3(-0.45f, 0.75f, 0.5f); cf.rim = 0.2f; cf.frames = {{"t", 1}}; return runMain(c, v, cf, build); }
