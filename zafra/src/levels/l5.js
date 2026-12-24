// l5 "El sótano": bajada por los nichos, pozo con pasarela en espiral, galería de cadenas, celdas, horno viejo,
// antesala y la guarida de El Familiar. Tres vueltas alrededor del pozo; la ficha de verdín abre el fondo.
NIVEL({
  id: 'l5', nombre: 'El sótano', lugar: 'Debajo del ingenio · 03:33', cielo: 'CIELO_ALBA', musica: 'l5',
  antes: ['a', 'b'],
  final: { lugar: 'El Desvelo · 06:50', t: 'Amanece', p: ['a', 'b', 'c'] },
  crear(M, dif) {
    // ---------- herramientas de dibujo ----------
    const rect = (x, y, w, h) => M.rect(x, y, w, h);
    const pt = (c, r, g) => [Math.round(c[0] + Math.cos(g * Math.PI / 180) * r), Math.round(c[1] + Math.sin(g * Math.PI / 180) * r)];
    // rueda de 24 lados con caras planas hacia los cuatro rumbos
    const rueda = (c, r) => Array.from({ length: 24 }, (_, i) => pt(c, r, 7.5 + 15 * i));
    // pedazo de anillo entre dos radios y dos ángulos (los ángulos caen en 7.5 + 15 n)
    const gajo = (c, r0, r1, g0, g1) => { const a = [], b = []; for (let g = g0; g <= g1 + 0.01; g += 15) { a.push(pt(c, r1, g)); b.push(pt(c, r0, g)); } return [...a, ...b.reverse()]; };

    M.base({ f: 0, c: 176, ft: 'TIERRA', ct: 'ROCA', w: 'ROCA', l: 104, ext: 'ROCA' });

    // ---------- 1. la escotilla y la nave de los nichos (z 96 a 0) ----------
    M.sec('escotilla', [[640, 4192], [704, 4128], [896, 4128], [960, 4192], [960, 4352], [896, 4416], [704, 4416], [640, 4352]], { f: 96, c: 232 });
    M.sec('raices0', rect(960, 4208, 112, 128), { f: 96, c: 216, w: 'RAICES', l: 88 });
    M.escalera('baja', 1072, 4208, 'e', 2, { dz: -16, z0: 96, c: 208, w: 'RAICES', l: 88 });
    M.sec('raices1', rect(1136, 3984, 128, 352), { f: 64, c: 192, w: 'RAICES', l: 88 });

    M.sec('nave', rect(1280, 3840, 1088, 416), { c: 160, w: 'NICHOS', ft: 'LAJA', l: 100 });
    M.sec('nave_c', rect(1280, 4000, 1088, 96), { c: 224, w: 'NICHOS', ft: 'LAJA', l: 116 });
    M.sec('nave_s', rect(1536, 3840, 832, 160), { f: -16, c: 160, w: 'NICHOS', ft: 'LAJA', l: 92 });
    M.sec('rellano', rect(1264, 3984, 144, 128), { f: 64, c: 224, ft: 'LAJA', w: 'NICHOS', l: 128 });
    M.escalera('gn', 1280, 4112, 'n', 3, { ancho: 128, huella: 48, dz: -16, z0: 64, c: 192, ft: 'LAJA', w: 'NICHOS' });
    M.escalera('gs', 1280, 3984, 's', 3, { ancho: 128, huella: 48, dz: -16, z0: 64, c: 192, ft: 'LAJA', w: 'NICHOS' });
    for (const x of [1600, 1856, 2112]) M.hueco(rect(x, 4000, 128, 96));

    M.sec('vano_s', rect(2368, 3856, 32, 112), { f: 0, c: 128 });
    M.sec('vano_n', rect(2368, 4128, 32, 112), { f: 0, c: 128 });
    M.sec('paso_n', [[2400, 4128], [2400, 4240], [2560, 4240], [2592, 4208], [2592, 3984], [2464, 3984], [2464, 4128]], { c: 144, w: 'RAICES', l: 84 });
    M.sec('vestibulo', [[2400, 3644], [2432, 3612], [2688, 3612], [2720, 3644], [2720, 3952], [2688, 3984], [2400, 3984]], { c: 192, l: 116 });

    // ---------- 2. el pozo: pasarela en espiral de z 0 a -384 ----------
    const POZO = [2560, 3072], RP = 512, RI = 352, FP = -384;
    // túneles del fondo: se dibujan antes para que el pozo los corte con su curva
    M.sec('tunel_h', rect(1952, 2608, 448, 128), { f: -384, c: -256, l: 92 });
    M.sec('tunel_c', [[2832, 2688], [2944, 2688], [2944, 2672], [3072, 2672], [3072, 2816], [2832, 2816]], { f: -384, c: -256, l: 92 });
    M.sec('pozo', rueda(POZO, RP), { f: FP, c: 288, ft: 'LAJA', w: 'LADRILLO_H', l: 96 });
    for (let k = 0; k < 24; k++) {
      if (k === 9) continue; // tramo caído: se salta
      const g1 = 97.5 - 15 * k, p = gajo(POZO, RI, RP, g1 - 15, g1), z = -16 * k;
      if (k < 16) M.puente('esp' + k, p, { alto: z, grosor: 16, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS', l: 112 });
      else M.sec('rampa' + k, p, { f: z, c: 288, ft: 'LAJA', w: 'LADRILLO_H', wl: 'PIEDRA', l: 108 });
    }
    M.sec('vano_pozo', rect(2496, 3580, 128, 32), { f: 0, c: 144, w: 'LADRILLO_H' });

    // ---------- 3. galería de las cadenas (este, z -96) ----------
    M.sec('boca_cad', rect(3068, 3008, 68, 128), { f: -96, c: 32, w: 'LADRILLO_H' });
    M.sec('cadenas', [[3136, 2960], [3200, 2896], [4064, 2896], [4128, 2960], [4128, 3600], [4064, 3664], [3200, 3664], [3136, 3600]], { f: -96, c: 112, ft: 'LAJA', w: 'LADRILLO_H', l: 96 });
    // bajada larga a las celdas: 18 escalones con el techo que acompaña
    for (let i = 0; i < 18; i++) M.sec('bajac' + i, rect(3968, 2864 - 32 * i, 128, 32), { f: -112 - 16 * i, c: 64 - 16 * i, ft: 'LAJA', w: 'LADRILLO_H', wl: 'ESCALON_P', l: 88 });

    // ---------- 4. las celdas (sudeste, z -384) ----------
    M.sec('celdas', rect(3232, 2208, 704, 432), { f: -384, c: -144, ft: 'LAJA', w: 'PIEDRA', l: 100 });
    M.sec('pie_cel', rect(3936, 2208, 160, 112), { f: -384, c: -208, ft: 'LAJA', w: 'PIEDRA', l: 100 });
    M.sec('alta_cel', rect(3936, 2512, 32, 96), { f: -272, c: -144, ft: 'LAJA', w: 'PIEDRA', l: 100 });
    M.puente('ronda', rect(3424, 2512, 512, 96), { alto: -272, grosor: 8, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO' });
    M.escalera('subec', 3424, 2512, 'o', 6, { ancho: 96, dz: -16, z0: -272, c: -144, ft: 'LAJA', w: 'PIEDRA' });
    // lado: 1 celdas del norte, -1 celdas del sur
    const celda = (id, x, lado) => { const y = lado > 0 ? 2640 : 2208, r = (a, h) => lado > 0 ? [y + a, h] : [y - a - h, h];
      const [ym] = r(0, 8), [yp] = r(8, 16), [yc] = r(24, 144), P = { f: -384, c: -256, ft: 'LAJA', w: 'PIEDRA' };
      M.sec(id, rect(x, yc, 160, 144), { ...P, l: 84 });
      M.sec(id + 'm', rect(x + 16, ym, 128, 8), P);
      M.sec(id + 'v', rect(x + 80, yp, 64, 16), P); M.linea([x + 80, yp + 8], [x + 144, yp + 8], { tex: 'REJA', alto: 128, bala: false });
      M.puerta(id + 'p', rect(x + 16, yp, 64, 16), { ...P, c: undefined, tex: 'REJA', modo: 'accion', espera: 0, tag: 'rejas' }); };
    for (const x of [3440, 3632]) celda('cn' + x, x, 1);
    for (const x of [3248, 3440, 3632]) celda('cs' + x, x, -1);
    M.sec('guardia', [[2944, 2304], [3200, 2304], [3200, 2640], [2944, 2640]], { f: -384, c: -240, ft: 'TABLON', w: 'PIEDRA', l: 128 });
    M.sec('vano_g', rect(3200, 2368, 32, 128), { f: -384, c: -256, w: 'PIEDRA' });
    M.puerta('atajo', rect(2944, 2648, 128, 24), { f: -384, tex: 'PUERTA_H', modo: 'accion', espera: 0 });
    M.sec('atajo_v', rect(2944, 2640, 128, 8), { f: -384, c: -256 });

    // ---------- 5. el horno viejo (oeste, z -352) ----------
    M.sec('horno', [[1088, 2784], [1216, 2656], [1856, 2656], [1984, 2784], [1984, 3424], [1856, 3552], [1216, 3552], [1088, 3424]], { f: -352, c: 64, ft: 'CENIZA', w: 'LADRILLO_H', l: 100 });
    M.sec('boca_h', rect(2020, 3008, 32, 128), { f: -288, c: -160, w: 'LADRILLO_H' });
    M.sec('balcon', rect(1888, 2976, 132, 192), { f: -288, c: 64, ft: 'LAJA', w: 'LADRILLO_H', l: 116 });
    M.escalera('bajah', 1888, 3008, 'o', 3, { ancho: 128, dz: -16, z0: -288, c: 64, ft: 'LAJA', w: 'LADRILLO_H' });
    M.sec('tunel_h1', rect(1856, 2608, 96, 128), { f: -368, c: -240, l: 92 });
    M.sec('tunel_h0', rect(1760, 2608, 96, 128), { f: -352, c: -224, l: 92 });
    M.sec('tarima', rect(1088, 2912, 112, 448), { f: -256, c: 64, ft: 'CHAPA_P', w: 'LADRILLO_H', wl: 'HIERRO', l: 116 });
    M.escalera('subeh', 1088, 2912, 's', 5, { ancho: 112, dz: -16, z0: -256, c: 64, ft: 'CHAPA_P', w: 'LADRILLO_H', wl: 'HIERRO' });
    M.hueco(rect(1424, 2992, 224, 224));

    // ---------- 6. la antesala (z -416) ----------
    M.puerta('verdin', rect(2496, 2540, 128, 24), { f: -384, tex: 'PUERTA_VERDIN', llave: 'verdin', espera: 0 });
    M.sec('umbral0', rect(2496, 2516, 128, 24), { f: -400, c: -256 });
    M.sec('antesala', [[2400, 2096], [2464, 2032], [2656, 2032], [2720, 2096], [2720, 2452], [2656, 2516], [2464, 2516], [2400, 2452]], { f: -416, c: -240, l: 132 });

    // ---------- 7. la guarida ----------
    const G = [2560, 1024], RG = 960, FG = -448;
    M.sec('guarida', rueda(G, RG), { f: FG, c: 0, ft: 'TIERRA', l: 104 });
    M.sec('paso_g', rect(2496, 1976, 128, 56), { f: -432, c: -304 });
    M.puerta('porton', rect(2496, 1992, 128, 24), { f: -432, tex: 'PORTON', espera: 4 });
    for (let i = 0; i < 6; i++) M.hueco(M.ngon(...pt(G, 520, 30 + 60 * i), 72, 8, 22.5));

    // ---------- 8. la subida al amanecer ----------
    M.puerta('salida', rect(2496, 40, 128, 32), { f: FG, tex: 'ROCA', modo: 'accion', espera: 0 });
    for (let i = 0; i < 10; i++) M.sec('sube' + i, rect(2496, 8 - 32 * i, 128, 32), { f: FG + 24 * (i + 1), c: FG + 24 * (i + 1) + 176, wl: 'ESCALON_P', l: 100 + 8 * i });
    M.sec('descanso', rect(2496, -408, 128, 128), { f: -208, c: 0, l: 184 });
    for (let i = 0; i < 10; i++) M.sec('sale' + i, rect(2624 + 32 * i, -408, 32, 128), { f: -208 + 24 * (i + 1), c: -208 + 24 * (i + 1) + 176, wl: 'ESCALON_P', l: 188 + 4 * i });
    M.sec('afuera', rect(2944, -704, 640, 576), { f: 32, ct: 'CIELO', c: 640, muro: 160, ft: 'PASTO', w: 'CANAVERAL', l: 232 });

    // ---------- fichas, palancas y zonas ----------
    M.cosa('ficha_verdin', 3520, 2112);
    M.palanca('saca_atajo', 2944, 2480, 0, { accion: [['abrir', 'atajo', 'queda'], ['mensaje', 'Se abre el paso al fondo del pozo', 3]] });
    M.palanca('rejas', 1088, 3136, 0, { accion: [['abrir', 'rejas', 'queda'], ['mensaje', 'Lejos, abajo, se levantan las rejas', 4]] });
    M.zona([[2400, 1840], [2720, 1840], [2720, 1912], [2400, 1912]], { accion: [['cerrar', 'porton'], ['musica', 'jefe'], ['temblor', 1], ['mensaje', 'Algo tira de la cadena', 4], ['despertar', 'jefe']] });
    M.cosa('familiar', 2560, 1024, { ang: 90, grupo: 'jefe', emboscada: true });
    M.alMorir('jefe', [['musica', 'l5'], ['temblor', 1], ['abrir', 'salida', 'queda'], ['mensaje', 'Se abrió la piedra del fondo. Entra aire', 5]]);
    M.zona(rect(3392, -640, 160, 448), { accion: [['salir']] });

    M.cosa('fogon', 2640, 3760); M.cosa('fogon', 3104, 2560); M.cosa('fogon', 2560, 2288);
    M.inicio(736, 4272, 0);
  }
});
