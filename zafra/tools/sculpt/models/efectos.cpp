// Efectos: explosiones, humo, vapor, impactos, salpicaduras, chispas y el remolino por donde aparecen enemigos.
// Todos vistos de frente (camara sobre +X) y centrados en el origen.
// q: contrast=1.04 sat=1.06 sharpen=0.3 dither=0.03
#include "objcomun.hpp"
using namespace sc;
static const V3 V0;
static V3 pol(float r, float a, float x = 0) { return V3(x, std::cos(a) * r, std::sin(a) * r); }
static int brasa(Model& m, float t) { return m.mat([=](const Ctx& c) { return luz(BRASA, t - 4 * (1 - sat(dot(c.n, VISTA())))); }); }
static int mala(Model& m, float t) { return m.mat([=](const Ctx& c) { return luz(LUZMALA, t - 4 * (1 - sat(dot(c.n, VISTA())))); }); }
// color liso y color segun la distancia al centro del dibujo
static int liso(Model& m, int r, float t) { return m.mat([=](const Ctx&) { return luz(r, t); }); }
static int porRadio(Model& m, int r, float r0, float t0, float r1, float t1) { return m.mat([=](const Ctx& c) { float q = len(V3(0, c.w.y, c.w.z)), f = sat(dot(c.n, VISTA())); return luz(r, clampf(mixf(t0, t1, sat((q - r0) / (r1 - r0))) - 2.5f * std::pow(1 - f, 1.4f), 1.5f, 15)); }); }
// gajo: arco que se afina en las dos puntas y se abre en espiral
static void gajo(Model& m, float r0, float r1, float a0, float a1, float w, float x) { const int K = 8; V3 p0; float w0 = 0; for (int j = 0; j <= K; j++) { float k = j / (float)K; V3 q = pol(mixf(r0, r1, k), mixf(a0, a1, k), x); float ww = 0.16f + w * std::pow(std::sin(PI * (0.03f + 0.94f * k)), 0.9f); if (j) m.cone(p0, q, w0, ww); p0 = q; w0 = ww; } }
// astilla: rombo largo y filoso. p = centro, d = direccion, L = medio largo, w = medio ancho
static void astilla(Model& m, V3 p, V3 d, float L, float w, int mat) { M3 F; F.c = norm(d); F.a = V3(1, 0, 0); F.b = cross(F.c, F.a); m.group(); m.use(mat); m.custom(p, L + 0.5f, [=](V3 q) { V3 l = F.inv(q - p); float z = l.z / L; float k = z > 0 ? 1 - z : 1 + z * 1.0f; return std::max((std::fabs(l.y) - w * k), std::fabs(l.x) - 0.35f) * 0.8f; }); }

// copo de humo, vapor o polvo: rampa r, tono t, plano = cuanto se aplana la sombra, roto = cuanto se deshizo
static void copo(Model& m, V3 o, float R, int r, float t, float d, float plano, float roto, float sem, float f = 1.0f, float fino = 1, float amp = 0.32f) { LomosP p; p.fino = fino; p.o = o; p.R = R; p.esc = V3(0.8f, 1.08f, 0.94f); p.amp = amp; p.f = f; p.sem = V3(sem * 1.7f + 0.3f, 3.1f, 5.5f - sem); p.roto = roto; p.solo = 1; p.rs = r; p.ts = t; p.ds = d; p.brillo = 0; p.luzp = plano; p.rug = 0.02f; bolaLomos(m, V0, p); }

// ---------- explosion de melaza y fuego ----------
static void expl(Model& m, int n) {
  static const float R[7] = {6.5f, 11.8f, 16.6f, 19.6f, 21, 21.4f, 20.6f}, T[7] = {16.5f, 14.8f, 13, 11.8f, 8.8f, 6.4f, 0}, KH[7] = {1, 3, 4.5f, -10.5f, -10, -10, 0}, LI[7] = {0, 0, 5.4f, 6.8f, 6.8f, 6.6f, 0}, RO[7] = {0, 0, 0.12f, 0.22f, 0.32f, 0.46f, 0.6f}, Z[7] = {0, 0, 0.4f, 1.0f, 2.0f, 3.2f, 4.4f};
  LomosP p; p.o = V3(0, 0, Z[n]); p.R = R[n]; p.amp = 0.24f + 0.012f * n; p.f = 1.4f; p.sem = V3(5.2f + 0.04f * n, 1.4f, 7.7f - 0.05f * n); p.T = T[n]; p.kh = KH[n]; p.lim = LI[n]; p.roto = RO[n]; p.centro = n < 3 ? 4 : 2.5f; p.esc = V3(0.85f, 1, 0.94f); if (n < 5) { p.rs = MELAZA; p.ts = 2.2f; p.ds = 4.2f; p.brillo = 0.55f; } else { p.rs = CENIZA; p.ts = 4.4f + 1.2f * (n - 5); p.ds = 4.8f; p.brillo = 0.05f; p.rug = 0.08f; } p.solo = n == 6 ? 1.f : 0.f; p.turb = n == 3 ? 0.55f : n == 4 ? 0.5f : n == 5 ? 0.35f : 0; if (n < 6) bolaLomos(m, V0, p); else { for (int i = 0; i < 10; i++) { float h = hash1(i * 3 + 2), a = i * 0.6283f + 0.35f * h; copo(m, V3(-1, 0, 3.5f) + pol(16.0f + 5.5f * h, a, h * 3), 4.8f + 3.4f * hash1(i * 5 + 3), CENIZA, 6.2f + h, 4.6f, 0.22f, 0.20f + 0.2f * h, i); } for (int i = 0; i < 4; i++) copo(m, V3(-3, 0, 3) + pol(8.0f, i * 1.57f + 0.5f), 5.2f, CENIZA, 5.0f, 3.8f, 0.2f, 0.38f, i + 20); }
  // rayos del fogonazo
  if (n < 2) for (int i = 0; i < 9; i++) { float a = i * 0.698f + 0.3f * hash1(i + 3), L = (n ? 20.f : 14.f) * (0.72f + 0.35f * hash1(i * 5 + 1)); lengua(m, V0, pol(R[n] * 0.5f, a), pol(L * 0.6f, a + 0.03f), pol(L, a + 0.05f), n ? 1.5f : 2.0f, 0.2f, BRASA, 16, n ? 8.f : 10.f); }
  // lenguas de fuego que se despegan
  if (n >= 1 && n <= 4) for (int i = 0; i < 12; i++) { float a = i * 0.5236f + 0.35f * hash1(i + n * 7), g = hash1(i * 3 + 2) > 0.5f ? 1.f : -1.f, L = R[n] * (1.10f + 0.24f * hash1(i * 5 + n)); V3 o(0, 0, Z[n]); lengua(m, V0, o + pol(R[n] * 0.75f, a), o + pol(L, a + g * 0.08f), o + pol(L * 1.04f, a + g * 0.34f), R[n] * (0.16f - 0.02f * n), 0.25f, BRASA, T[n] - 1, T[n] - 7); }
  // chorros y gotas de melaza que salen volando y despues caen
  if (n >= 1 && n <= 5) { int GO = m.mat(mGota(V0, 12.5f)); static const float D[6] = {0, 17.5f, 23.0f, 25.8f, 26.6f, 26.4f}, S[6] = {0, 7, 7.5f, 5, 3, 1.8f}; for (int i = 0; i < 11; i++) { float a = i * 0.5712f + 0.3f * hash1(i + 40), k = 0.78f + 0.24f * hash1(i * 7 + 5); if (n > 3 && i % 3 == 0) continue; float q = D[n] * k, s = S[n] * k; auto G = [&](float r) { V3 v = pol(r, a, 2); float t = n * 0.42f * r / D[n]; v.z -= t * t * 1.5f; return v; }; bool fu = (i % 3 == 1) && n < 5; float w = 1.45f - 0.13f * n + 0.4f * hash1(i + 9); m.group(); m.use(fu ? brasa(m, 14.5f - 1.2f * n) : GO); m.sph(G(q), w); m.bez(G(q), G(q - s * 0.5f), G(q - s), w * 0.75f, 0.28f).k(0.4f); } }
  // brasas del final
  if (n >= 4) for (int i = 0; i < 9; i++) { float a = i * 0.7f + n * 0.21f, r = 9 + 14 * hash1(i * 3 + 11); V3 q = pol(r, a, 14); q.z += (n - 4) * 1.2f; m.group(); m.use(brasa(m, 13.5f - 1.8f * (n - 4))); m.sph(q, 0.72f - 0.08f * (n - 4)); }
}
// ---------- estallido de luz mala: flor de lenguas que se enroscan y un anillo quebrado ----------
static void expt(Model& m, int n) {
  static const float R[5] = {5.0f, 7.6f, 8.6f, 0, 0}, T[5] = {17, 15, 11.5f, 0, 0}, RI[5] = {2, 4.6f, 8.2f, 0, 0}, RE[5] = {10, 15, 19, 21.0f, 22}, W[5] = {1.9f, 2.6f, 2.2f, 0, 0}, TT[5] = {16, 15.5f, 14, 0, 0};
  if (R[n] > 0) { LomosP p; p.R = R[n]; p.amp = 0.3f; p.f = 1.25f; p.sem = V3(2.2f, 6.1f, 3.3f + 0.1f * n); p.T = T[n]; p.kh = n == 2 ? -6.f : 3.f; p.r = LUZMALA; p.centro = 3; p.roto = n == 2 ? 0.3f : 0; bolaLomos(m, V0, p); }
  const int K = 9; for (int i = 0; i < K; i++) { float h = hash1(i * 5 + 2), g = hash1(i * 3 + 8), a = i * 6.2832f / K + 0.3f * h + n * 0.17f, re = RE[n] * (0.82f + 0.2f * h);
    if (n < 3) { float ri = RI[n], tw = 0.42f + 0.10f * n; lengua(m, V0, pol(ri, a, 1), pol(mixf(ri, re, 0.62f), a + tw * 0.15f, 1), pol(re, a + tw, 1), W[n] * (0.8f + 0.4f * h), 0.22f, LUZMALA, TT[n], TT[n] - 8.5f); if (n > 0) lengua(m, V0, pol(mixf(ri, re, 0.45f), a + tw * 0.2f, 1.4f), pol(re * 0.86f, a - 0.10f, 1.4f), pol(re * 0.96f, a - 0.34f, 1.4f), W[n] * 0.5f, 0.2f, LUZMALA, TT[n] - 2, TT[n] - 9); }
    else if (n == 3) { m.group(); m.use(porRadio(m, LUZMALA, 9.5f, 15.5f, 21.5f, 6)); gajo(m, 8.6f + 3.5f * g, re, a - 0.12f, a + 0.52f + 0.25f * g, 1.75f - 0.5f * h, 1); if (i % 2 == 0) { m.group(); m.use(porRadio(m, LUZMALA, 9, 11, 21, 5)); gajo(m, 6.2f + 2 * h, 11.5f + 2 * g, a + 0.42f, a + 0.78f, 0.85f, 1); } }
    else if (i % 3 != 1) { m.group(); m.use(porRadio(m, LUZMALA, 13, 12, 22, 4)); gajo(m, 13.0f + 4 * g, 17.5f + 3.6f * h, a + 0.15f, a + 0.55f + 0.2f * g, 0.95f, 1); } }
  // anillo quebrado y centellas sueltas
  if (n >= 1 && n <= 3) { static const float A[4] = {0, 9.5f, 14.6f, 18.6f}; const int S = 22; V3 q0; for (int i = 0; i <= S; i++) { float a = i * 6.2832f / S, r = A[n] + ((i & 1) ? 1.f : -1.f) * (0.7f + 0.5f * hash1(i % S + n * 5)); V3 q = pol(r, a, 2.6f); if (i && (n < 3 || (i % 5) < 2)) { m.group(); m.use(mala(m, 15 - 1.1f * n)); m.cap(q0, q, 0.62f - 0.07f * n); } q0 = q; } }
  for (int i = 0; i < 11; i++) { if (!n) break; float a = i * 0.571f + 0.4f + n * 0.12f, r = RE[n] * (0.50f + 0.47f * hash1(i * 3 + 7)); m.group(); m.use(liso(m, LUZMALA, 14.5f - 0.9f * n)); float w = 0.85f - 0.07f * n; if (i % 3) m.sph(pol(r, a, 4), w); else m.cone(pol(r - 1.6f, a - 0.05f, 4), pol(r + 1.2f, a, 4), 0.3f, w * 0.9f); }
}
// ---------- humos ----------
static void humo(Model& m, int n) {  // humo: copos que se abren, suben y se deshacen
  static const float D[4] = {2.4f, 4.4f, 6.4f, 8.2f}, Q[4] = {2.7f, 3.4f, 3.8f, 3.5f}, RO[4] = {0, 0, 0.16f, 0.34f}; const int K = 5 + n; for (int i = 0; i < K; i++) { float h = hash1(i * 3 + 5), g = hash1(i * 7 + 1), a = i * 6.2832f / K + 0.6f * h + 0.22f * n + 0.4f; V3 o = pol(D[n] * (0.70f + 0.5f * g), a, 3 * g); o.z += 0.8f * n * (0.3f + h) - 0.8f; copo(m, o, Q[n] * (0.72f + 0.62f * h), CENIZA, 5.6f + 0.5f * n, 6.4f, 0.16f, RO[n] * (0.6f + 0.8f * g), i + n * 0.06f, 0.75f, 0, 0.26f); }
  if (n < 3) copo(m, V3(-2.6f - 1.2f * n, 0, 0.5f * n), D[n] + 1.2f, CENIZA, 4.8f, 6, 0.14f, RO[n] * 1.6f, 11, 1.4f, 0, 0.36f);
}
static void vapor(Model& m, int n) {  // chorro blanco que sale de abajo, sube en rulos y se corta
  static const float Q[4] = {2.3f, 3.3f, 4.0f, 3.7f}, H[4] = {3.8f, 6.0f, 7.6f, 8.6f}, A[4] = {1.0f, 2.4f, 3.7f, 4.6f}, RO[4] = {0, 0.05f, 0.20f, 0.40f}; const int K = 5 + n; for (int i = 0; i < K; i++) { float k = i / float(K - 1), h = hash1(i * 5 + 3), v = ((i & 1) ? 1.f : -1.f); V3 o(h * 2, v * A[n] * (0.35f + 0.75f * k) + 0.6f * std::sin(i * 2.1f + n), mixf(-1.0f, 0.95f, k) * H[n]); copo(m, o, Q[n] * (0.62f + 0.42f * std::sin(PI * (0.15f + 0.7f * k)) + 0.22f * h), HIERRO, 12.6f, 2.8f, 0.46f, RO[n] * (0.6f + 0.8f * std::fabs(k - 0.5f)), i + 30 + n * 0.08f, 0.8f, 0, 0.28f); }
  // rulos sueltos en la punta
  int RU = m.mat([](const Ctx& c) { Surf s; s.col = pal(HIERRO, 14.5f - 2 * c.t); s.emit = 0.48f; return s; }); if (n) for (int i = 0; i < 2 + (n > 1); i++) { float v = (i & 1) ? 1.f : -1.f; V3 b(1, v * A[n] * 0.9f, H[n] * (0.55f + 0.22f * i)); m.group(); m.use(RU); m.bez(b, b + V3(0, v * 2.6f, 2.4f), b + V3(0, v * 0.6f, 3.9f), 1.15f, 0.5f); m.bez(b + V3(0, v * 0.6f, 3.9f), b + V3(0, -v * 0.5f, 4.3f), b + V3(0, -v * 0.3f, 3.0f), 0.5f, 0.25f).k(0.3f); }
}
static void azucar(Model& m, int n) {  // nube de azucar: copos sueltos de polvo y granos que saltan
  static const float D[3] = {1.6f, 4.0f, 5.9f}, RO[3] = {0, 0.10f, 0.34f}, Q[3] = {2.5f, 2.7f, 2.5f}; const int K = 5 + n; for (int i = 0; i < K; i++) { float h = hash1(i * 3 + 1), a = i * 6.2832f / K + 0.6f * h + n * 0.25f; LomosP p; p.o = pol(D[n] * (0.75f + 0.45f * hash1(i * 5 + 2)), a, h * 2); p.R = Q[n] * (0.70f + 0.55f * h); p.esc = V3(0.8f, 1.12f, 0.92f); p.amp = 0.34f; p.f = 1.05f; p.sem = V3(1.6f + 2.f * i, 9.2f, 2.8f + n * 0.1f); p.roto = RO[n]; p.solo = 1; p.rs = HUESO; p.ts = 10.6f; p.ds = 3.4f; p.brillo = 0; p.luzp = 0.42f; p.rug = 0.02f; bolaLomos(m, V0, p); }
  if (n < 2) { LomosP p; p.o = V3(-1.5f, 0, 0); p.R = n ? 3.3f : 2.6f; p.amp = 0.3f; p.f = 1.2f; p.sem = V3(3, 3, 3); p.solo = 1; p.rs = HUESO; p.ts = 8.6f; p.ds = 3; p.brillo = 0; p.luzp = 0.36f; p.roto = n * 0.2f; bolaLomos(m, V0, p); }
  int CR = m.mat([](const Ctx&) { Surf s; s.col = pal(HUESO, 15); s.emit = 0.36f; return s; }), CS = m.mat([](const Ctx&) { Surf s; s.col = pal(HUESO, 12); s.emit = 0.36f; return s; }); static const float R0[3] = {3.2f, 5.0f, 5.4f}, R1[3] = {5.8f, 8.6f, 10.0f};
  for (int i = 0; i < 26 + n * 17; i++) { float h = hash1(i * 3 + n * 7), a = i * 2.39996f + 0.7f * hash1(i * 11 + n), r = mixf(R0[n], R1[n], h * std::sqrt(h)); m.group(); m.use(i % 3 ? CR : CS); float t = (i % 4 ? 0.52f : 0.68f) - 0.04f * n; V3 q = pol(r, a, 6); q.z -= 0.35f * n * n * h; m.box(q, V3(t, t, t), rotX(hash1(i) * 90) * rotY(30)); }
}
// ---------- impactos ----------
static void polvo(Model& m, V3 o, float R, float roto, int sem, float t) { LomosP p; p.o = o; p.R = R; p.amp = 0.32f; p.f = 1.6f; p.sem = V3(sem * 1.3f, 4.2f, 2.9f); p.roto = roto; p.solo = 1; p.rs = LADRILLO; p.ts = t + 0.8f; p.ds = 5; p.brillo = 0; p.rug = 0.08f; p.luzp = 0.12f; bolaLomos(m, V0, p); }
static void imp(Model& m, int n) {  // tiro contra la pared: chispa, polvo de ladrillo y cascotes
  static const float R[4] = {2.4f, 3.6f, 4.5f, 4.9f}, RO[4] = {0, 0.12f, 0.36f, 0.56f}; polvo(m, V3(-2, 0.2f, -0.2f + 0.3f * n), R[n], RO[n], 1, 7.2f + 0.5f * n); if (n) for (int i = 0; i < 3; i++) polvo(m, V3(-1, 0, 0) + pol(R[n] * 0.95f, 0.5f + i * 1.9f + n * 0.3f), R[n] * 0.42f, RO[n], i + 3, 8.2f);
  if (n < 2) { m.group(); m.use(liso(m, BRASA, n ? 13.f : 15.f)); m.sph(V3(2, 0, 0), n ? 1.0f : 1.9f); for (int i = 0; i < 6; i++) { float a = i * 1.05f + 0.35f, L = (n ? 5.6f : 6.4f) * (0.7f + 0.4f * hash1(i * 3 + 2)); astilla(m, pol(n ? L * 0.8f : L * 0.5f, a, 3), pol(1, a), n ? L * 0.28f : L * 0.55f, n ? 0.45f : 0.95f, porRadio(m, BRASA, 2, n ? 14.f : 16.f, 7, 10)); } }
  int CA = m.mat(mTono(LADRILLO, 9, 13, 1)); if (n) for (int i = 0; i < 6; i++) { float a = i * 1.05f + 0.8f * hash1(i + 5), r = (3.2f + 1.3f * n) * (0.75f + 0.35f * hash1(i * 5)); V3 q = pol(r, a, 4); q.z -= 0.28f * n * n; float t = 0.85f - 0.12f * n; m.group(); m.use(CA); m.box(q, V3(t, t * 1.1f, t * 0.8f), rotX(a * 80 + n * 40) * rotY(25)); }
}
static void reb(Model& m, int n) {  // rebote en chapa: chorro de chispas filosas que se abre hacia un lado
  static const float A[9] = {0.12f, 0.50f, 0.86f, 1.32f, 1.95f, 2.8f, 3.7f, 4.7f, 5.75f}, L[9] = {8.8f, 6.0f, 9.0f, 6.4f, 7.2f, 4.6f, 3.6f, 4.4f, 6.4f}; if (n < 2) { m.group(); m.use(liso(m, BRASA, 15)); m.ell(V3(1, 0, 0), n ? V3(1, 1.2f, 0.9f) : V3(1, 2.2f, 1.9f), rotX(35)); }
  int F = porRadio(m, BRASA, 2.5f, n ? 15.f : 16.f, 9, n ? 9.5f : 9.f); for (int i = 0; i < 9; i++) { float a = A[i], l = L[i]; if (n == 0) astilla(m, pol(l * 0.48f, a), pol(1, a), l * 0.54f, 0.95f, F); else if (n == 1) { astilla(m, pol(l * 0.74f, a), pol(1, a + 0.08f), l * 0.30f, 0.62f, F); } else if (i % 4 != 1) { V3 q = pol(l * 0.95f, a); q.z -= 0.8f; astilla(m, q, V3(0, std::cos(a), std::sin(a) - 0.45f), 1.5f, 0.5f, liso(m, BRASA, 11.5f - i % 3)); } }
  if (n) for (int i = 0; i < 5; i++) { V3 q = pol(3.4f + i * 1.0f, 0.4f + i * 1.7f, 1); q.z -= 0.7f * (n - 1); m.group(); m.use(liso(m, BRASA, n == 1 ? 11.5f : 8.f)); m.sph(q, n == 1 ? 0.55f : 0.5f); }
}
static void mel(Model& m, int n) {  // salpicadura de melaza
  int GO = m.mat(mGota(V0, 15, 0.42f, n ? 1.5f : 0.12f)); static const float D[4] = {3.4f, 5.8f, 7.0f, 7.4f}, S[4] = {2.6f, 5.0f, 2.6f, 1.2f}, W[4] = {1.5f, 1.15f, 1.05f, 0.85f}, C[4] = {3.0f, 2.5f, 1.3f, 0}; if (C[n] > 0) { m.group(); m.use(GO); m.ell(V3(0.5f, 0, 0), V3(C[n], C[n] * 1.1f, C[n] * 0.92f)).bumpy(0.5f, 0.4f); if (n == 2) { m.sph(V3(0.5f, 2.6f, -1.8f), 1.0f); m.sph(V3(0.5f, -2.9f, 0.8f), 0.9f); } }
  for (int i = 0; i < 9; i++) { if (n == 3 && i % 3 == 0) continue; float h = hash1(i * 5 + 3), a = i * 0.698f + 0.4f * h + 0.2f, r = D[n] * (0.72f + 0.42f * h), s = S[n] * (0.7f + 0.4f * h), w = W[n] * (0.75f + 0.5f * hash1(i * 3 + 8)); auto G = [&](float q) { V3 v = pol(q, a, 1); v.z -= 0.16f * n * n * q / D[n]; return v; }; m.group(); m.use(GO); m.sph(G(r), w); m.bez(G(r), G(r - s * 0.5f), G(r - s), w * 0.72f, n < 2 ? w * 0.6f : 0.2f).k(0.4f); }
  if (n) for (int i = 0; i < 4; i++) { V3 q = pol(D[n] * (0.55f + 0.5f * hash1(i * 7 + 2)), i * 1.6f + 0.9f, 3); q.z -= 0.2f * n * n; m.group(); m.use(liso(m, BRASA, 13.5f - 1.6f * n)); m.sph(q, 0.62f - 0.05f * n); }
}
static void crit(Model& m, int n) {  // punto debil: estallan astillas de luz, largas y desparejas
  static const float A[13] = {1.44f, 0.05f, 4.86f, 3.02f, 0.72f, 2.22f, 3.95f, 5.55f, 1.05f, 2.62f, 4.42f, 5.98f, 1.84f}, L[13] = {11.4f, 11.0f, 10.4f, 11.6f, 7.8f, 8.6f, 7.4f, 8.8f, 6.0f, 5.6f, 6.6f, 6.2f, 6.4f}; static const float D[4] = {0.46f, 0.72f, 0.90f, 0.98f}, LA[4] = {0.56f, 0.34f, 0.20f, 0.10f}, W[4] = {1.0f, 0.82f, 0.62f, 0.5f};
  int OR = porRadio(m, BRASA, 2, 16.5f - n, 12, 10.5f - 0.7f * n), LM = porRadio(m, LUZMALA, 2, 16 - 0.8f * n, 10, 10.5f - n); for (int i = 0; i < 13; i++) { bool g = i < 4; if (n == 3 && i > 9) continue; astilla(m, pol(L[i] * D[n], A[i], g ? 1.4f : 0.8f), pol(1, A[i]), std::max(1.15f, L[i] * LA[n]), W[n] * (g ? 1.75f : i < 8 ? 1.25f : 0.9f), g ? OR : LM); }
  if (n == 0) { m.group(); m.use(liso(m, BRASA, 15)); m.ell(V3(1.5f, 0, 0), V3(0.8f, 2.9f, 2.5f), rotX(20)); }
  if (n == 1) for (int i = 0; i < 5; i++) { float a = i * 1.2566f + 0.4f; astilla(m, pol(1.6f, a, 1.6f), pol(1, a), 2.5f, 1.0f, liso(m, BRASA, 15)); }
  // golpe de aire: aro quebrado en tres
  if (n == 1 || n == 2) { float r = n == 1 ? 5.0f : 8.0f; m.group(); m.use(liso(m, LUZMALA, n == 1 ? 14.f : 11.f)); for (int i = 0; i < 3; i++) gajo(m, r, r * 1.06f, i * 2.094f + 0.35f + 0.4f * n, i * 2.094f + 1.75f + 0.2f * n, n == 1 ? 0.62f : 0.42f, 0); }
}
// ---------- remolino por donde aparecen enemigos ----------
static void portal(Model& m, int n) {
  static const float R[6] = {7.6f, 16.0f, 23.4f, 26.4f, 25, 18}, H[6] = {0, 0, 0, 0, 10.0f, 11.6f}, PO[6] = {0, 4.2f, 8.2f, 10.6f, 0, 0}, E[6] = {14, 15, 15.5f, 15, 13, 10.5f}; const float R1 = R[n], H1 = H[n], E1 = E[n], P1 = PO[n], ro = n * 1.15f; const int B = 4;
  auto fase = [=](float y, float z, float& r) { r = std::sqrt(y * y + z * z) + 1e-3f; float w = 0.55f * noise(V3(y * 0.16f, z * 0.16f, n * 0.4f)); return std::atan2(z, y) * B + 5.2f * std::log(r / R1 + 0.05f) - ro * B * 0.35f + w * 1.6f; };
  auto brazo = [=](float f) { return 0.5f + 0.5f * std::cos(f); };
  // brazos de melaza oscura, fuego entre brazo y brazo y una boca honda en el medio
  int ME = m.mat([=](const Ctx& c) { float r, f = fase(c.w.y, c.w.z, r), s = brazo(f), u = r / R1; float hebra = std::sin(f * 3 + 2.5f * noise(c.w * 0.22f)); if (P1 > 0 && r < P1) { float k = r / P1; if (s < 0.05f + 0.34f * k) return luz(BRASA, clampf(2.0f + 11 * k * k + 1.4f * hebra, 1, 14)); Surf q; q.col = pal(MELAZA, 0.8f + 3.0f * k * k + 0.8f * hebra * k); q.spec = 0.1f; return q; }
    if (s < 0.46f + 0.10f * (1 - u)) { float t = E1 - 8.5f * u + 5 * (0.46f - s) + 1.6f * hebra; if (H1 > 0) t += 3.5f * sstep(4, 0, r - H1); if (P1 > 0) t += 3.0f * sstep(5, 0, r - P1); return luz(BRASA, clampf(t, 2.5f, 15)); } Surf q; float bo = sstep(0.74f, 0.5f, s); q.col = pal(MELAZA, 3.4f + 2.0f * hebra + 8.0f * bo); q.emit = 0.16f; q.spec = 0.30f; q.gloss = 60; q.bump = 0.35f * hebra; return q; });
  m.group(); m.use(ME); m.custom(V3(), R1 * 1.12f + 3, [=](V3 q) { float r, f = fase(q.y, q.z, r), s = brazo(f), u = r / R1; float re = R1 * (0.74f + 0.30f * s), hi = H1 * (1 - 0.22f * s); float x = (1.0f + 3.4f * s * s) * (1 - 0.55f * u) + 0.4f; float hondo = P1 > 0 ? 5.0f * sstep(P1 * 1.15f, 0, r) : 0; return std::max(std::max(r - re, H1 > 0 ? hi - r : -9.f), std::fabs(q.x + hondo) - x) * 0.42f; });
  // chispas arrastradas por el giro y gotas en la orilla
  for (int i = 0; i < 24; i++) { float h = hash1(i * 7 + 1), r = R1 * (0.45f + 0.62f * h), a = i * 2.4f + ro * (1.5f - 0.6f * h), l = 0.16f + 0.14f * hash1(i + 3); if (r < H1 || r < P1) continue; bool go = i % 4 == 3; m.group(); if (go) { m.use(m.mat(mGota(V0, 13.5f, 0.25f, 1.6f))); V3 q = pol(R1 * (0.98f + 0.12f * h), a, 3); m.sph(q, 1.0f + 0.5f * h); m.bez(q, pol(R1 * 1.0f, a - 0.06f, 3), pol(R1 * 0.94f, a - 0.14f, 3), 0.8f, 0.25f); } else { m.use(brasa(m, 16 - 1.5f * std::max(0, n - 3) - 2 * h)); m.bez(pol(r, a, 5), pol(r * 1.02f, a - l * 0.5f, 5), pol(r * 1.05f, a - l, 5), 0.85f - 0.25f * h, 0.2f); } }
  if (n == 0) { m.group(); m.use(liso(m, BRASA, 15)); m.sph(V3(2.5f, 0, 0), 2.4f); } m.light(V3(9, 0, 0), V3(1, 0.5f, 0.12f), R1 * 1.2f, 1.0f);
}
static void brasita(Model& m, int n) { m.group(); m.use(brasa(m, n ? 11.f : 15.5f)); m.ell(V3(), n ? V3(0.8f, 0.8f, 0.95f) : V3(1, 1.05f, 1.25f)); if (!n) m.cone(V3(0, 0, 0.4f), V3(0, 0.35f, 1.7f), 0.6f, 0.3f); }

static void build(Model& m, const std::string& f, float) {
  int n = f.back() - '0'; std::string k = f.substr(2, f.size() - 3); if (k == "expl") expl(m, n); else if (k == "expt") expt(m, n); else if (k == "humo") humo(m, n); else if (k == "vapor") vapor(m, n); else if (k == "imp") imp(m, n); else if (k == "reb") reb(m, n); else if (k == "mel") mel(m, n); else if (k == "crit") crit(m, n); else if (k == "portal") portal(m, n); else if (k == "brasa") brasita(m, n); else if (k == "azucar") azucar(m, n);
}
int main(int c, char** v) {
  Config cf; cf.name = "efectos"; cf.ppu = 2; cf.elev = 0; struct S { const char* k; int n; }; for (auto s : {S{"expl", 7}, S{"expt", 5}, S{"humo", 4}, S{"vapor", 4}, S{"imp", 4}, S{"reb", 3}, S{"mel", 4}, S{"crit", 4}, S{"portal", 6}, S{"brasa", 2}, S{"azucar", 3}}) for (int i = 0; i < s.n; i++) cf.frames.push_back({std::string("x_") + s.k + std::to_string(i), 1});
  return runVistas(c, v, cf, build);
}
