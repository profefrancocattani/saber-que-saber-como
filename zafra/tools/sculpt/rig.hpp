// rig.hpp: esqueletos con cinematica inversa para humanoides y cuadrupedos.
#pragma once
#include "sculpt.hpp"
namespace sc {
// ---------- humanoide ----------
struct HumanSpec { float hip = 27, spine = 15, neck = 9, head = 5, shW = 8, hipW = 4, uarm = 10.5f, farm = 10, thigh = 14, shin = 14, foot = 6; };
struct Pose {
  V3 root;                                   // desplazamiento de la cadera respecto de (0,0,hip)
  float yaw = 0, lean = 6, side = 0, twist = 0;  // tronco: giro, inclinacion adelante, inclinacion a la izquierda, torsion del pecho
  float hPitch = 0, hYaw = 0, hRoll = 0;     // cabeza: + abajo, + izquierda, + ladeada
  V3 footL{0, 5, 2}, footR{0, -5, 2};        // tobillos en el mundo
  V3 handL{5, 12, 24}, handR{5, -12, 24};    // manos en el mundo
  V3 poleL{-1, 0.6f, -0.2f}, poleR{-1, -0.6f, -0.2f};  // hacia donde apuntan los codos
  V3 kneeL{1, 0.15f, 0}, kneeR{1, -0.15f, 0};          // hacia donde apuntan las rodillas
};
struct Human { Bone pelvis, chest, head; V3 neck, shL, shR, elL, elR, haL, haR, hiL, hiR, knL, knR, anL, anR, toL, toR; };
inline Human solve(const HumanSpec& s, const Pose& p) {
  Human h; h.pelvis = {rotZ(p.yaw) * rotX(-p.side * 0.3f), V3(p.root.x, p.root.y, s.hip + p.root.z)};
  h.chest = {h.pelvis.r * rotZ(p.twist) * rotX(-p.side) * rotY(p.lean), V3()}; h.chest.o = h.pelvis.o + h.chest.r * V3(0, 0, s.spine);
  h.neck = h.chest(0, 0, s.neck * 0.55f); h.head = {h.chest.r * rotY(-p.lean * 0.6f) * rotZ(p.hYaw) * rotY(p.hPitch) * rotX(p.hRoll), V3()}; h.head.o = h.neck + h.head.r * V3(1.2f, 0, s.neck * 0.45f + s.head * 0.6f);
  h.shL = h.chest(0, s.shW, 0); h.shR = h.chest(0, -s.shW, 0); h.hiL = h.pelvis(0, s.hipW, 0); h.hiR = h.pelvis(0, -s.hipW, 0);
  h.haL = p.handL; h.haR = p.handR; h.elL = ik2(h.shL, h.haL, s.uarm, s.farm, p.poleL); h.elR = ik2(h.shR, h.haR, s.uarm, s.farm, p.poleR);
  h.anL = p.footL; h.anR = p.footR; h.knL = ik2(h.hiL, h.anL, s.thigh, s.shin, h.pelvis.dir(p.kneeL)); h.knR = ik2(h.hiR, h.anR, s.thigh, s.shin, h.pelvis.dir(p.kneeR));
  h.toL = h.anL + rotZ(p.yaw) * V3(s.foot, 0.8f, -1); h.toR = h.anR + rotZ(p.yaw) * V3(s.foot, -0.8f, -1); return h;
}
// ciclo de caminata: i = 0..3. paso = zancada, alto = altura del pie que avanza. Mueve pies, cadera y brazos.
inline void walkPose(Pose& p, int i, float paso = 9, float alto = 4, float brazo = 7, float ancho = 5) {
  float f = i * PI / 2; auto foot = [&](float ph, float y) { return V3(std::cos(ph) * paso, y, 2 + std::max(0.f, -std::sin(ph)) * alto); };
  p.footL = foot(f, ancho); p.footR = foot(f + PI, -ancho); p.root.z += (i & 1) ? 0.8f : -0.9f; p.twist += std::cos(f) * -6; p.side += std::sin(f) * 3;
  p.handL.x += -std::cos(f) * brazo; p.handR.x += std::cos(f) * brazo;
}
// ---------- cuadrupedo ----------
// legs: 0 = delantera izq, 1 = delantera der, 2 = trasera izq, 3 = trasera der
struct QuadSpec { float front = 24, back = 24, len = 34, wF = 6, wB = 6, up1 = 12, up2 = 13, bk1 = 13, bk2 = 13, neck = 14; };
struct QuadPose { V3 root; float pitch = 0, yaw = 0, roll = 0; V3 foot[4]; float nPitch = 35, nYaw = 0, hPitch = 0, hYaw = 0, hRoll = 0; float jaw = 0; };
struct Quad { Bone body; V3 shF, hipB, neckBase; Bone neck, head; V3 top[4], mid[4], foot[4]; };
inline Quad solve(const QuadSpec& s, const QuadPose& p) {
  Quad q; q.body = {rotZ(p.yaw) * rotX(p.roll) * rotY(p.pitch), p.root + V3(0, 0, (s.front + s.back) * 0.5f)};
  q.shF = q.body(s.len * 0.5f, 0, (s.front - s.back) * 0.5f); q.hipB = q.body(-s.len * 0.5f, 0, (s.back - s.front) * 0.5f); q.neckBase = q.body(s.len * 0.5f + 2, 0, (s.front - s.back) * 0.5f + 5);
  q.neck = {q.body.r * rotZ(p.nYaw) * rotY(90 - p.nPitch - 90), q.neckBase}; q.neck.r = q.body.r * rotZ(p.nYaw) * rotY(-p.nPitch); V3 hp = q.neckBase + q.neck.r * V3(s.neck, 0, 0);
  q.head = {q.body.r * rotZ(p.nYaw + p.hYaw) * rotX(p.hRoll) * rotY(p.hPitch), hp};
  for (int i = 0; i < 4; i++) { bool fr = i < 2; float sd = (i & 1) ? -1.f : 1.f; q.top[i] = (fr ? q.shF : q.hipB) + q.body.r * V3(0, sd * (fr ? s.wF : s.wB), -1); q.foot[i] = p.foot[i]; q.mid[i] = ik2(q.top[i], q.foot[i], fr ? s.up1 : s.bk1, fr ? s.up2 : s.bk2, q.body.r * (fr ? V3(-1, 0, 0) : V3(1, 0, 0))); }
  return q;
}
// galope/trote de 4 cuadros para QuadPose
inline void trotPose(QuadPose& p, const QuadSpec& s, int i, float paso = 9, float alto = 5) {
  float f = i * PI / 2; for (int k = 0; k < 4; k++) { bool fr = k < 2; float ph = f + ((k == 0 || k == 3) ? 0 : PI); p.foot[k] = V3((fr ? 0.5f : -0.5f) * s.len + std::cos(ph) * paso + p.root.x, ((k & 1) ? -1.f : 1.f) * (fr ? s.wF : s.wB), 1.5f + std::max(0.f, -std::sin(ph)) * alto); }
  p.root.z += (i & 1) ? 1.f : -1.f;
}
}  // namespace sc
