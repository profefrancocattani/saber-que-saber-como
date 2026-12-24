// una persona de mentira: camina, apunta con pulso imperfecto, esquiva y tira. Sirve para medir balance y encontrar errores.
// mano 1 = alguien que juega bien con los pulgares; 0.7 = quien recien empieza; 1.4 = muy buena mano. 'maquina' = reflejos imposibles, para pruebas de aguante
export function bot(X, { mano = 1, arma = -1, maquina = false } = {}) {
  const { J, Arma, ARMAS } = X; const st = { dir: 1, td: 0, tq: 0, ob: null, ve: false, ex: 0, ey: 0, te: 0, cola: [], sal: 0, tv: 0, ult: 0 }; let sem = 77 + ((X.Rng && X.Rng.s) | 0); const az = () => { sem = (sem * 1103515245 + 12345) & 0x7fffffff; return sem / 0x7fffffff; }, g = () => (az() + az() + az() - 1.5) * 1.15;
  const REA = maquina ? 0.03 : 0.3 / Math.sqrt(mano); // segundos que tarda en reaccionar
  return () => {
    const p = J.jug, W = J.W, en = { mx: 0, my: 0, corre: true, fuego: false, salto: false, pulso: false, usar: false }; if (p.muerto) return en; const z = p.z + p.ojo;
    // elige a quien mirar: el mas cercano a la vista, con ganas de quedarse con el que ya mira
    let m = null, md = 1e9; for (const e of J.ene) { if (e.muerto || e.est === 'aparece' || e.alfa < 0.25 || (e.falsa && az() < 0.5)) continue; const d = Math.hypot(e.x - p.x, e.y - p.y), giro = Math.abs(Math.atan2(Math.sin(Math.atan2(e.y - p.y, e.x - p.x) - p.ang), Math.cos(Math.atan2(e.y - p.y, e.x - p.x) - p.ang))), c = d * (e === st.ob ? 0.7 : 1) * (1 + giro * 0.25); if (c < md && d < 1500 && W.ve(p.x, p.y, z, e.x, e.y, e.z + e.h * 0.7)) { md = c; m = e; } } if (m !== st.ob) st.tv = maquina ? 0 : 0.16 / mano; st.ob = m; st.ve = !!m; if (m) md = Math.hypot(m.x - p.x, m.y - p.y);
    // reflejos: lo que ve entra en una cola y actua recien despues del tiempo de reaccion
    if (J.ene.some(e => e.fijo && !e.muerto) && !st.av) { st.av = 1; if (az() < 0.62 * mano) st.cola.push([J.t + REA, 'gira']); } else if (!J.ene.some(e => e.fijo && !e.muerto)) st.av = 0;
    for (const o of J.ond || []) { const d = Math.hypot(p.x - o.x, p.y - o.y); if (d - o.r > 0 && d - o.r < 150 && !o.visto) { o.visto = 1; if (az() < 0.7 * mano) st.cola.push([J.t + REA * 0.6, 'salta']); } }
    for (const q of J.pro) { if (!q.de || q.visto) continue; const d = Math.hypot(p.x - q.x, p.y - q.y); if (d < 420 && (p.x - q.x) * q.vx + (p.y - q.y) * q.vy > 0) { q.visto = 1; if (az() < 0.5 * mano) st.cola.push([J.t + REA * 0.7, 'gira']); } }
    while (st.cola.length && st.cola[0][0] <= J.t) { const [, q] = st.cola.shift(); if (q === 'gira') { st.dir = -(st.dir || (az() < 0.5 ? 1 : -1)); st.td = 0.4 + az() * 0.5; } else en.salto = true; }
    if ((st.td -= 1 / 60) <= 0) { const r = az(); st.dir = !maquina && r < 0.26 / mano ? 0 : az() < 0.5 ? 1 : -1; st.td = st.dir ? 0.45 + az() * 1.1 : 0.3 + az() * 0.6; }
    if (m) {
      // la mira va hacia el pecho con demora y con un error que cambia despacio
      if ((st.te -= 1 / 60) <= 0) { st.te = 0.22 + az() * 0.3; const k = (maquina ? 0.2 : 1) / mano; st.ex = g() * 0.05 * k; st.ey = g() * 0.032 * k; } st.tv -= 1 / 60;
      const h = m.tipo === 'familiar' ? (m.fase === 0 ? 0.66 : 0.55) : 0.62, q = Math.atan2(m.z + m.h * h - z, md) + st.ey, a = Math.atan2(m.y - p.y, m.x - p.x) + st.ex; let da = a - p.ang; da = Math.atan2(Math.sin(da), Math.cos(da)); if (st.tv <= 0) { p.ang += Math.max(-0.13, Math.min(0.13, da * 0.2 * Math.min(1.4, mano))); p.pit += (q - p.pit) * 0.18 * Math.min(1.4, mano); }
      if (Math.abs(da) < Math.atan2(m.r * 1.25, md) + 0.025) en.fuego = true; en.mx = st.dir; const R = p.arma === 0 ? 40 : p.arma === 2 ? 230 : 380; en.my = md > R + 80 ? 0.75 : md < R - 90 && p.arma !== 0 ? -0.7 : 0; if (m.d < 90 && p.arma !== 0) en.my = -1; }
    if (J.n % 40 === 0) { const l = md < 330 ? [2, 3, 1, 5, 4, 0] : [3, 5, 1, 4, 2, 0]; if (arma >= 0) Arma.elige(p, arma); else for (const i of l) if (Arma.puede(p, i) && !(i === 4 && md < 220)) { Arma.elige(p, i); break; } }
    return en; }; }
