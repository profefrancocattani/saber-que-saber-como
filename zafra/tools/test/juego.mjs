// corre la partida en Node, sin pantalla: que cada enemigo ataque, que el daño y las fotos funcionen, y cuanto cuesta
import { cargar, arteReal } from './base.mjs';
const X = cargar(['0', '1', '4', '5', '6', '18'], ['J', 'IA', 'Jug', 'Arma', 'ARMAS', 'ENEMIGOS', 'Arte', 'Fx', 'NIVELES', 'NIVEL', 'Rng', 'Donde', 'Mapa', 'PROYEC'], false);
const { J, IA, ENEMIGOS, Arte, NIVEL, Rng, ARMAS } = X; let mal = 0; const ok = (n, c, x = '') => { if (!c) mal++; console.log((c ? 'ok   ' : 'MAL  ') + n + (x !== '' ? '  ' + x : '')); };
Arte.spr = Arte.spr || {}; await arteReal(X); const en = (o = {}) => ({ mx: 0, my: 0, corre: true, fuego: false, salto: false, pulso: false, usar: false, ...o });
NIVEL({ id: 'arena', nombre: 'Arena', cielo: 'CIELO_QUEMA', musica: 'l1', crear(M) { M.base({ f: 0, c: 256, ft: 'LAJA', ct: 'TECHO_V', w: 'LADRILLO', l: 150 }); M.sec('a', M.rect(-900, -900, 1800, 1800), {}); for (const [x, y] of [[-400, -300], [400, -300], [-400, 300], [400, 300], [0, 420]]) M.hueco(M.rect(x - 32, y - 32, 64, 64)); M.inicio(0, -700, 90); } });
const nivel = 0; const cuales = process.argv.slice(2).length ? process.argv.slice(2) : Object.keys(ENEMIGOS); const SEG = 25;
for (const tipo of cuales) {
  J.empezar(nivel, 2); J.jug.vida = 1e6; const e = J.pon({ tipo, x: 0, y: 100, ang: -Math.PI / 2 }); IA.despierta(e, 0.1); const est = new Set(), pro = new Set(); let v0 = J.jug.vida, dano = 0, t0 = performance.now(), nan = false; let dir = 1;
  for (let i = 0; i < 60 * SEG; i++) { if (i % 90 === 0) dir = -dir; J.tic(en({ mx: i % 400 < 200 ? dir : 0 })); est.add(e.est); for (const q of J.pro) pro.add(q.tipo); if (!isFinite(e.x + e.y + e.z + e.vx + e.vy)) { nan = true; break; } if (J.jug.vida < v0) { dano += v0 - J.jug.vida; v0 = J.jug.vida; } J.jug.muerto = 0; J.fase = 'juego'; }
  const ms = (performance.now() - t0) / (60 * SEG); ok(tipo.padEnd(10), !nan && dano > 0, `daño ${dano.toFixed(0)} en ${SEG} s, ${ms.toFixed(3)} ms/tic, estados: ${[...est].join(' ')}; tira: ${[...pro].join(' ')}`); }
if (mal) console.log(`${mal} fallas`); process.exit(mal ? 1 : 0);
