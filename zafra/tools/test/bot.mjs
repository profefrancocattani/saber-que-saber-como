// una persona de mentira: camina, apunta con pulso imperfecto, esquiva y tira. Sirve para medir balance y encontrar errores
export function bot(X, { mano = 1, punto = 0.5, arma = -1 } = {}) {
  const { J, Arma, ARMAS, Rng } = X; const st = { mira: 0, pit: 0, dir: 1, td: 0, ob: null, ang: null, sal: 0 }; let sem = 77; const az = () => { sem = (sem * 1103515245 + 12345) & 0x7fffffff; return sem / 0x7fffffff; };
  return () => {
    const p = J.jug, W = J.W, en = { mx: 0, my: 0, corre: true, fuego: false, salto: false, pulso: false, usar: false }; if (p.muerto) return en; const z = p.z + p.ojo;
    let m = null, md = 1e9; for (const e of J.ene) { if (e.muerto || e.est === 'aparece' || (e.falsa && az() < 0.5)) continue; const d = Math.hypot(e.x - p.x, e.y - p.y); if (d < md && d < 1500 && W.ve(p.x, p.y, z, e.x, e.y, e.z + e.h * 0.7)) { md = d; m = e; } } st.ob = m; st.ve = !!m;
    // esquive: cambia de lado cada tanto o cuando le clavan la mira
    if ((st.td -= 1 / 60) <= 0) { st.td = 0.35 + az() * 0.9; st.dir = az() < 0.5 ? 1 : -1; } if (J.ene.some(e => e.fijo && !e.muerto) && az() < 0.25 * mano) st.dir = -st.dir; for (const o of J.ond || []) { const d = Math.hypot(p.x - o.x, p.y - o.y); if (d - o.r > 0 && d - o.r < 90 && az() < 0.35 * mano) en.salto = true; }
    if (m) { const h = m.tipo === 'familiar' ? (m.fase === 0 ? 0.66 : 0.55) : m.fr === 'a0' ? 0.6 : 0.62, q = Math.atan2(m.z + m.h * h - z, md), a = Math.atan2(m.y - p.y, m.x - p.x); const k = 0.11 * mano; let da = a - p.ang; da = Math.atan2(Math.sin(da), Math.cos(da)); p.ang += Math.max(-0.12, Math.min(0.12, da * k * 2.2)) + (az() - 0.5) * 0.02 / mano; p.pit += (q - p.pit) * k * 2 + (az() - 0.5) * 0.012 / mano; if (Math.abs(da) < Math.atan2(m.r * 1.1, md) + 0.02) en.fuego = true; en.mx = st.dir; const R = p.arma === 0 ? 40 : p.arma === 2 ? 240 : 420; en.my = md > R + 80 ? 0.7 : md < R - 80 && p.arma !== 0 ? -0.8 : 0; }
    // elige arma
    if (J.n % 40 === 0) { const l = md < 330 ? [2, 3, 1, 5, 4, 0] : [3, 5, 1, 4, 2, 0]; if (arma >= 0) Arma.elige(p, arma); else for (const i of l) if (Arma.puede(p, i) && !(i === 4 && md < 220)) { Arma.elige(p, i); break; } }
    return en; }; }
