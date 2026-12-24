// arranque provisorio para probar el dibujo
const leerBloque = async n => inflateOp(n, b64bytes(document.getElementById('A_' + n).textContent)); const inflateOp = (n, b) => n === 'palette' || n === 'colormap' ? b : inflate(b);
(async () => {
  const Z = window.__zafra = { listo: false }; try {
    const t0 = performance.now(); await Arte.cargar(JSON.parse(document.getElementById('A_meta').textContent), leerBloque); const t1 = performance.now(); const cv = document.getElementById('lienzo'); if (!Render.init(cv)) throw new Error('sin webgl2'); const t2 = performance.now(); Render.tam(600, 270);
    const M = new Mapa(); const N = NIVELES[NIVELES.length - 1]; N.crear(M); const W = new Mundo(compilarMapa(M)); Render.nivel(W, N.cielo); Z.tiempos = [t1 - t0, t2 - t1, performance.now() - t2]; Z.W = W; Z.M = M; Z.Render = Render; Z.Arte = Arte;
    Z.toma = (x, y, z, a, p, o = {}) => { Render.camara(x, y, z, rad(a), rad(p)); Render.luces = o.luces || []; for (const c of M.cosas) { const s = W.sectorEn(c.x, c.y), an = Math.atan2(y - c.y, x - c.x), rot = Math.round((an - c.ang) / (TAU / 8)); Render.sprite('peon', o.fr || 'w0', rot, c.x, c.y, W.sec[s].f, W.luz(s, 0), { piso: W.sec[s].f }); } Render.capa2D(); Render.dibujar(o.t || 1); const e = Render.gl.getError(); return { e, q: Render.nq, tris: Render.tris, faltan: [...Arte.faltan] }; }; Z.listo = true;
  } catch (e) { Z.error = String(e.stack || e); } })();
