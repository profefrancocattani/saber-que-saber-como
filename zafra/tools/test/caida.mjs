// que pasa al volver al fogon: el jefe conserva heridas segun la dificultad y los golpes aflojan tras varias caidas seguidas.  node tools/test/caida.mjs
import { cargar, arteReal } from './base.mjs';
const X = cargar(['00', '10', '15', '18', '40', '45', '48', '50', '55', '60', '61'], ['NIVELES', 'J', 'IA', 'Rng', 'Fx', 'Arte', 'ENEMIGOS', 'DIFIC'], ['l5']); await arteReal(X); const { J, IA, Rng, ENEMIGOS, DIFIC } = X; let mal = 0; const ok = (c, t, x = '') => { if (!c) mal++; console.log(`  ${c ? 'ok ' : 'MAL'}  ${t}`, x); };
const jefe = () => J.ene.find(e => ENEMIGOS[e.tipo].jefe), quieto = { mx: 0, my: 0, corre: false, fuego: false, salto: false, pulso: false, usar: false }, cae = () => { J.jug.vida = 1; J.jug.peto = 0; J.jug.inv = 0; J.hiereJug(400, { tipo: 'golpe', de: jefe().id, causa: 'la prueba' }); for (let i = 0; i < 90; i++) J.tic(quieto); };
for (let dif = 0; dif < 4; dif++) {
  J.empezar(0, dif, undefined); Rng.s = 4321; let b = jefe(); ok(b && b.est === 'quieto', `dif ${dif}: el jefe espera quieto`); const H = DIFIC[dif].herida;
  J.volver(); b = jefe(); ok(!(b.fase > 0) && b.vida === b.max, `dif ${dif}: sin pelear, el jefe queda entero`);
  IA.despierta(b, 0); IA.armaJefe(b); IA.rompeCandado(b); b.vida = Math.round(b.max * 0.5); b.fase = 2; cae(); ok(J.jug.muerto, `dif ${dif}: quien juega cae`); J.volver(); b = jefe(); const k = b.vida / b.max;
  if (H) ok(b.fase === 1 && b.can === 0 && Math.abs(k - (1 - 0.5 * H)) < 0.01, `dif ${dif}: vuelve con parte de las heridas`, k.toFixed(2)); else ok(!(b.fase > 0) && k === 1, `dif ${dif}: vuelve entero`);
  const v1 = b.vida; J.volver(); b = jefe(); ok(b.vida === v1 || !H, `dif ${dif}: caer antes de llegar al jefe no le cura nada`, b.vida / b.max);
  const golpe = r => { J.est.racha = r; J.jug.vida = 100; J.jug.peto = 0; J.jug.inv = 0; J.hiereJug(20, { tipo: 'golpe', de: 1, causa: 'la prueba' }); return 100 - J.jug.vida; }; const g0 = golpe(0), g3 = golpe(3), g8 = golpe(8), g20 = golpe(20);
  ok(g0 === g3 && (dif === 3 ? g8 === g0 : Math.abs(g8 / g0 - 0.6) < 0.03) && g20 === g8, `dif ${dif}: los golpes aflojan desde la cuarta caida`, [g0, g3, g8, g20].map(q => q.toFixed(1)).join(' '));
}
console.log(mal ? `${mal} fallas` : 'todo bien'); process.exit(mal ? 1 : 0);
