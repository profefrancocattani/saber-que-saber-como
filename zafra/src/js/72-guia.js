// ---------- guia de la primera vez: cada control se explica al lado y el cartel se va cuando se usa ----------
const Guia = {
  t: 0, ok: 0, a: 0, d: 0, x: 0, y: 0, ang: 0, mos: -1, e: null,
  // con: control que se ilumina; tac y tec: texto para dedos y para teclado; listo: cuando se da por aprendido
  PASOS: [
    { con: 'pal', tac: 'Apoyá el pulgar y movelo. Hasta el borde, corrés.', tec: 'W, A, S y D para moverte. Shift para ir despacio.', listo: G => G.d > 170 },
    { con: 'mira', tac: 'Arrastrá de este lado para mirar.', tec: 'Mirá con el mouse.', listo: G => G.a > 1.1 },
    { con: 'fuego', tac: 'Apretá para tirar. Si arrastrás, apuntás al mismo tiempo.', tec: 'Botón izquierdo para tirar.', listo: () => Entrada.en.fuego },
    { con: 'salto', tac: 'Saltá para pasar zanjas y cortarles la puntería.', tec: 'Espacio para saltar.', listo: () => J.jug.vz > 60 },
    { con: 'pulso', tac: 'Un toque y contenés la respiración: se marcan los puntos flojos.', tec: 'Botón derecho para contener la respiración y ver los puntos flojos.', listo: () => J.jug.pulso > 0.5 },
    { con: 'arma', tac: 'Tocá para cambiar de arma. Deslizá para volver.', tec: 'Rueda del mouse o números para cambiar de arma.', si: () => J.jug.armas.filter(Boolean).length > 2, listo: G => J.jug.quiere !== G.arma },
  ],
  // que cartel toca ahora: el primero pendiente que se pueda mostrar
  toca() { const h = Guarda.d.guia || 0; for (let i = 0; i < this.PASOS.length; i++) if (!(h >> i & 1)) { const P = this.PASOS[i]; if (!P.si || P.si()) return i; } return -1; },
  hecho(i) { Guarda.d.guia = (Guarda.d.guia || 0) | 1 << i; Guarda.pone(); },
  cuadro(dt) {
    const e = this.e || (this.e = document.getElementById('guia')), p = J.jug; if (!p || p.muerto || J.fase !== 'juego' || Mapita.on) { this.oculta(); return; }
    // la primera vez que le apuntan, que dice el arco. Va arriba, como los avisos del nivel, y queda anotado para no repetirlo
    if (!Guarda.d.arcos && IA.miras.some(m => m.k > 0.25)) { Guarda.d.arcos = 1; Guarda.pone(); J.decir('Te apuntan desde donde marca el arco. Cuando se pone naranja, movete para otro lado', 5); }
    this.d += Math.min(60, dist2(p.x - this.x, p.y - this.y)); this.a += Math.abs(angDiff(p.ang, this.ang)); this.x = p.x; this.y = p.y; this.ang = p.ang;
    const i = this.toca(); if (i < 0) { this.oculta(); return; }
    if (i !== this.mos) { this.oculta(); this.mos = i; this.t = -0.7; this.ok = 0; this.d = this.a = 0; this.arma = p.quiere; return; }
    const P = this.PASOS[i], antes = this.t; this.t += dt; if (antes < 0 && this.t >= 0) { this.muestra(P); this.d = this.a = 0; }
    if (this.t < 0) return; if (!this.ok && P.listo(this)) { this.ok = 1; e.classList.add('ya'); }
    // se queda un momento a la vista; a los 18 segundos pasa de largo
    if ((this.ok && (this.ok += dt) > 1.7 && this.t > 2.2) || this.t > 18) { this.hecho(i); this.oculta(); } },
  muestra(P) {
    const e = this.e, tac = Pant.tactil && !Entrada.conMouse, W = Pant.w, H = Pant.h, k = Entrada.esc(), I = Entrada.ins; e.textContent = tac ? P.tac : P.tec; e.className = 'ver'; e.style.left = e.style.right = e.style.top = e.style.bottom = ''; e.style.transform = '';
    if (!tac) { e.style.left = '50%'; e.style.bottom = H * 0.2 + 'px'; e.style.transform = 'translateX(-50%)'; return; }
    const izq = P.con === 'pal' ? !Entrada.aj.zurdo : Entrada.aj.zurdo, R = Entrada.R(); let y = H * 0.42, m = P.con === 'pal' ? R * 2.8 : (P.con === 'mira' ? 108 : 236) * k; const b = P.con !== 'pal' && P.con !== 'mira' && Entrada.bot[P.con];
    if (P.con === 'pal') { y = H - I.b - R * 1.9; Entrada.aro.classList.add('mira'); } else if (b) { y = Entrada.lugar(P.con)[1]; b.classList.add('mira'); }
    // siempre arriba del tablero y sin pisar la mira ni lo que tiene enfrente. El de mirar va bien al costado, entre los botones de arriba y el de arma
    const alto = e.offsetHeight, tope = Tablero.y0 / Render.h * H - 8 - alto, c = H / 2, g = 34 * k; let t = Math.min(y - 30, tope); if (t < c + g && t + alto > c - g) t = y > c && c + g <= tope ? c + g : c - g - alto; if (P.con === 'mira') { const a = I.t + 58 * k, q = H - I.b - 237 * k; if (q - a > alto + 6) { t = (a + q - alto) / 2; m = 20 * k; } } e.style[izq ? 'left' : 'right'] = Math.round((izq ? I.l : I.r) + m) + 'px'; e.style.top = Math.round(t) + 'px'; },
  oculta() { if (this.mos < 0) return; this.mos = -1; if (this.e) this.e.className = ''; for (const n in Entrada.bot) Entrada.bot[n] && Entrada.bot[n].classList.remove('mira'); Entrada.aro && Entrada.aro.classList.remove('mira'); },
};
