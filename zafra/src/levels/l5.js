// l5 "El sótano": bajada por los nichos, pozo con pasarela en espiral, galería de cadenas, celdas, horno viejo,
// antesala y la guarida de El Familiar. El pozo es el centro: al este y al oeste hay una vuelta que baja y vuelve a él.
NIVEL({
  id: 'l5', nombre: 'El sótano', lugar: 'Debajo del ingenio · 03:33', cielo: 'CIELO_ALBA', musica: 'l5', portada: [],
  antes: [
    'Al fondo de la bodega del chalet, un túnel termina en un portón de hierro. La ficha de verdín lo abrió. Sale un aire tibio, con olor a melaza quemada.',
    'En la planilla de la zafra hay un renglón que se repite cada agosto: un nombre, un año y la palabra «entregado».',
    'Este año el renglón tiene cinco nombres anotados con lápiz: Rosa, Eusebio, Nicanor, Santos y el Chango Ibarra. Tu cuadrilla.',
    'Abajo suena una cadena.'],
  vistas: [[1330, 4048, 130, 0.24, 0.05, 0.12], [2520, 1790, -392, -1.3, 0.09, 0.14]],
  final: { lugar: 'El Desvelo · 06:50', t: 'Amanece', vistas: [[2990, -320, 84, -0.3, 0.12, 0.14], [3560, -400, 176, 3.12, 0.07, 0.12]], p: [
    'Salen por la acequia, de a uno. Rosa cuenta en voz alta y repite la cuenta: cinco, y vos.',
    'Eusebio trae la planilla adentro de la camisa. La abren en el piso, buscan agosto y le arriman el farol. El papel prende rápido.',
    'Nicanor se lava las manos en el agua fría. Santos encontró su sombrero. El Chango se durmió sentado, con la boca abierta.',
    'A las siete suena la sirena. La chimenea larga el humo de siempre y en el portón hay una fila de hombres con el machete envuelto en una bolsa.',
    'Rosa mira la fila un rato. Después se acomoda el pañuelo y cruza el camino para avisarles.'] },
  crear(M, dif) {
    // ---------- herramientas de dibujo ----------
    const rect = (x, y, w, h) => M.rect(x, y, w, h);
    const pt = (c, r, g) => [Math.round(c[0] + Math.cos(g * Math.PI / 180) * r), Math.round(c[1] + Math.sin(g * Math.PI / 180) * r)];
    // rueda de 24 lados con caras planas hacia los cuatro rumbos
    const rueda = (c, r) => Array.from({ length: 24 }, (_, i) => pt(c, r, 7.5 + 15 * i));
    // pedazo de anillo entre dos radios y dos ángulos (los ángulos caen en 7.5 + 15 n)
    const gajo = (c, r0, r1, g0, g1) => { const a = [], b = []; for (let g = g0; g <= g1 + 0.01; g += 15) { a.push(pt(c, r1, g)); b.push(pt(c, r0, g)); } return [...a, ...b.reverse()]; };
    // mismo sector que s con otra forma y algún cambio: sirve para charcos de luz
    const igual = (s, id, pts, p) => { const { id: _i, pts: _p, ...q } = s; return M.sec(id, pts, { ...q, ...p }); };
    // columna maciza con textura propia en cada cara
    const columna = (pts, tex) => { M.hueco(pts); pts.forEach((a, i) => M.pared(a, pts[(i + 1) % pts.length], { tex })); };
    // varias cosas iguales: [x, y, ang, { extra }]
    const pon = (tipo, lista, p = {}) => lista.forEach(([x, y, ang = 0, q = {}]) => M.cosa(tipo, x, y, { ang, ...p, ...q }));

    M.base({ f: 0, c: 176, ft: 'TIERRA', ct: 'ROCA', w: 'ROCA', l: 128, ext: 'ROCA' });

    // =====================================================================
    // 1. la entrada y la nave de los nichos (z 96 a 0)
    // =====================================================================
    const esco = M.sec('escotilla', [[640, 4192], [704, 4128], [896, 4128], [960, 4192], [960, 4352], [896, 4416], [704, 4416], [640, 4352]], { f: 96, c: 232, l: 150 });
    igual(esco, 'escotilla_l', M.ngon(752, 4272, 88, 8, 22.5), { l: 206 });
    M.sec('entrada', rect(632, 4208, 8, 128), { f: 96, c: 224, w: 'PORTON', l: 230 }); // el portón por el que se entra desde la bodega del chalet
    M.sec('raices0', rect(960, 4208, 112, 128), { f: 96, c: 216, w: 'RAICES', l: 120 });
    M.escalera('baja', 1072, 4208, 'e', 2, { dz: -16, z0: 96, c: 208, w: 'RAICES', l: 120 });
    M.sec('raices1', [[1136, 4208], [1136, 4336], [1232, 4352], [1264, 4304], [1264, 3984], [1200, 3960], [1136, 4008], [1120, 4112]], { f: 64, c: 192, w: 'RAICES', l: 120 });

    const NAVE = { c: 128, w: 'NICHOS', ft: 'LAJA', l: 124 };
    M.sec('nave', rect(1280, 3840, 1088, 416), NAVE);
    M.sec('nave_s', rect(1536, 3840, 832, 160), { ...NAVE, f: -16, c: 112, l: 112 });
    M.sec('nave_c', rect(1408, 4000, 960, 96), { ...NAVE, c: 224, wu: 'NICHOS', l: 168 });
    M.sec('rellano', rect(1264, 3984, 144, 128), { ...NAVE, f: 64, c: 224, l: 128, wl: 'PIEDRA' });
    M.sec('rellano_p', rect(1392, 3984, 16, 128), { ...NAVE, f: 104, c: 224, l: 128, wl: 'PIEDRA' });
    for (const [id, y, d] of [['gn', 4112, 'n'], ['gs', 3984, 's']]) M.escalera(id, 1280, y, d, 3, { ...NAVE, ancho: 128, huella: 48, dz: -16, z0: 64, c: 192, wl: 'ESCALON_P', l: 112 });
    for (const x of [1600, 1856, 2112]) columna(rect(x, 4000, 128, 96), 'NICHOS');
    // capillas laterales: una vela, un sombrero y la planilla de ese año
    const capilla = (x, lado, f = 16) => { const y = lado > 0 ? 4256 : 3784, m = lado > 0 ? 4312 : 3784, p = lado > 0 ? -1 : 1; M.sec('cap' + x, rect(x - 48, y, 96, 56), { f, c: 128, ft: 'LOSA', w: 'PIEDRA', wl: 'PIEDRA', l: 172 });
      M.calco('d_planilla', x, m, lado > 0 ? 270 : 90, { z: 60 }); M.cosa('vela', x - 32, m + p * 16); M.cosa('sombrero', x + 8, m + p * 26); };
    capilla(1664, 1); capilla(1920, 1); capilla(1792, -1); capilla(2048, -1);
    M.sec('cap_alta', rect(2128, 4256, 96, 56), { f: 48, c: 128, ft: 'LOSA', w: 'PIEDRA', wl: 'NICHOS', l: 148 });
    // el nicho de este año, barrido y vacío, al fondo de la nave
    M.sec('n1932', rect(2368, 4000, 64, 96), { f: 16, c: 144, ft: 'LOSA', w: 'PIEDRA', wl: 'PIEDRA', l: 216 });
    // rincón 1: detrás de las raíces
    M.puerta('raiz', rect(1440, 4256, 96, 16), { tex: 'RAICES', jamba: 'RAICES', espera: 0 });
    M.sec('sacristia', rect(1392, 4272, 192, 128), { c: 112, ft: 'TABLON', w: 'TABLAS', l: 116, secreto: true });
    M.sec('vano_s', rect(2368, 3856, 32, 112), { f: 0, c: 112, w: 'PIEDRA' });
    M.sec('vano_n', rect(2368, 4128, 32, 112), { f: 0, c: 112, w: 'PIEDRA' });
    M.puerta('reja_ns', rect(2376, 3856, 24, 112), { f: 0, tex: 'REJA', modo: 'accion', espera: 0, tag: 'rejas_n' });
    M.puerta('reja_nn', rect(2376, 4128, 24, 112), { f: 0, tex: 'REJA', modo: 'accion', espera: 0, tag: 'rejas_n' });
    M.sec('paso_n', [[2400, 4128], [2400, 4240], [2560, 4256], [2608, 4208], [2592, 3984], [2464, 3984], [2464, 4128]], { c: 144, w: 'RAICES', l: 116 });
    const vest = M.sec('vestibulo', [[2400, 3644], [2432, 3612], [2688, 3612], [2736, 3660], [2736, 3936], [2688, 3984], [2400, 3984]], { c: 192, l: 136 });
    igual(vest, 'vestibulo_l', M.ngon(2560, 3700, 80, 8, 22.5), { l: 208, fx: 'fuego' });

    // =====================================================================
    // 2. el pozo: pasarela en espiral de z 0 a -384
    // =====================================================================
    const POZO = [2560, 3072], RP = 512, RI = 352, FP = -384;
    // túneles del fondo: se dibujan antes para que el pozo los corte con su curva
    M.sec('tunel_h', [[1952, 2608], [2064, 2592], [2400, 2592], [2400, 2736], [2064, 2752], [1952, 2736]], { f: -384, c: -256, l: 116 });
    M.sec('tunel_c', [[2832, 2688], [2944, 2688], [2944, 2672], [3072, 2672], [3072, 2768], [3024, 2816], [2832, 2816]], { f: -384, c: -256, l: 116 });
    const pozo = M.sec('pozo', rueda(POZO, RP), { f: FP, c: 288, ft: 'LAJA', w: 'LADRILLO_H', l: 116 });
    for (const g of [22.5, 67.5, 127.5, 142.5, 202.5, 247.5, 322.5]) M.pared(pt(POZO, RP, g), pt(POZO, RP, g + 15), { tex: 'RAICES' });
    igual(pozo, 'pozo_m', rueda(POZO, 224), { l: 148 });
    igual(pozo, 'pozo_l', M.ngon(...POZO, 104, 12), { f: FP - 8, ft: 'REJILLA', l: 212, fx: 'pulso', wl: 'HIERRO' });
    for (let k = 0; k < 24; k++) {
      // el tramo 9 está medio caído: queda una cornisa contra la pared
      const g1 = 97.5 - 15 * k, g0 = g1 - 15, p = gajo(POZO, k === 9 ? 440 : RI, RP, g0, g1), z = -16 * k;
      if (k < 16) M.puente('esp' + k, p, { alto: z, grosor: 16, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS', l: k === 6 || k === 12 ? 190 : 140 });
      else M.sec('rampa' + k, p, { f: z, c: 288, ft: 'LAJA', w: 'LADRILLO_H', wl: 'PIEDRA', l: k === 18 ? 190 : 132 });
      // baranda al borde, salvo en los tramos rotos; parapetos de tablas donde pegan los tiradores
      if (![3, 8, 9, 10, 22, 23].includes(k)) M.linea(pt(POZO, RI, g0), pt(POZO, RI, g1), { tex: 'BARANDA', z: z - (k < 16 ? FP : z), alto: 48, bala: false });
      if ([1, 4, 7, 11, 14].includes(k)) M.puente('parapeto' + k, gajo(POZO, RI, RI + 24, g0, g1), { alto: z + 40, grosor: 40, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS' });
      if ([17, 20].includes(k)) M.sec('parapeto' + k, gajo(POZO, RI, RI + 24, g0, g1), { f: z + 40, c: 288, ft: 'LAJA', w: 'LADRILLO_H', wl: 'PIEDRA', l: 108 });
    }
    // puntales de abajo hasta el techo, sobre el borde de la pasarela
    for (const k of [1, 3, 6, 8, 12, 14, 17, 20]) columna(M.ngon(...pt(POZO, RI, 97.5 - 15 * k), 20, 6, 97.5 - 15 * k), 'TABLAS');
    // la cadena grande, del techo a la rejilla del medio
    { const c = [[2536, 3048], [2584, 3048], [2584, 3096], [2536, 3096]]; c.forEach((a, i) => M.linea(a, c[(i + 1) % 4], { tex: 'CADENAS_M', alto: 680, bala: false })); }
    // piedras caídas para cubrirse en el fondo
    for (const [x, y, r, g] of [[2368, 3232, 44, 10], [2744, 3208, 40, 40], [2392, 2888, 40, 25], [2712, 2848, 48, 0]]) M.sec('piedra' + x, M.ngon(x, y, r, 6, g), { f: FP + 56, c: 288, ft: 'ROCA', w: 'LADRILLO_H', wl: 'ROCA', l: 112 });
    // ménsula suelta en el aire, frente al tramo caído
    M.puente('mensula', M.ngon(...pt(POZO, 256, -30), 44, 6, 0), { alto: -120, grosor: 16, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS', l: 150 });
    M.sec('vano_pozo', rect(2496, 3580, 128, 32), { f: 0, c: 144, w: 'TABLAS', l: 150 });

    // =====================================================================
    // 3. galería de las cadenas (este, z -96)
    // =====================================================================
    M.sec('boca_cad', rect(3068, 3008, 68, 128), { f: -96, c: 32, w: 'PIEDRA', l: 120 });
    const cad = M.sec('cadenas', [[3136, 2976], [3216, 2896], [4128, 2896], [4192, 2960], [4192, 3600], [4128, 3664], [3136, 3664]], { f: -96, c: 112, ft: 'LAJA', w: 'LADRILLO_H', l: 116 });
    igual(cad, 'cad_l0', rect(3488, 2928, 128, 128), { l: 204, fx: 'parpadeo' }); igual(cad, 'cad_l1', rect(4000, 2912, 160, 160), { l: 200 }); igual(cad, 'cad_l2', rect(3744, 3392, 128, 128), { l: 196 });
    igual(cad, 'canal', [[3264, 3200], [3936, 3200], [4000, 3264], [3936, 3328], [3264, 3328]], { f: -112, ft: 'MELAZA_F', liq: true, wl: 'PIEDRA', l: 128 });
    igual(cad, 'tablon1', rect(3520, 3200, 64, 128), { ft: 'TABLON' });
    // tarima de los capataces, con subida en las dos puntas
    M.escalera('ta', 3168, 3568, 'e', 3, { ancho: 96, z0: -96, c: 112, ft: 'TABLON', w: 'LADRILLO_H', wl: 'ESCALON_M', l: 100 });
    M.sec('tarima_c', rect(3264, 3568, 640, 96), { f: -32, c: 112, ft: 'TABLON', w: 'LADRILLO_H', wl: 'TABLAS', l: 156 });
    M.escalera('tb', 3904, 3568, 'e', 3, { ancho: 96, dz: -16, z0: -32, c: 112, ft: 'TABLON', w: 'LADRILLO_H', wl: 'ESCALON_M', l: 100 });
    for (const x of [3424, 3680, 3936]) for (const y of [3104, 3440]) columna(rect(x - 32, y - 32, 64, 64), 'PIEDRA');
    for (const y of [3104, 3440]) for (const x of [3456, 3712]) M.linea([x, y], [x + 192, y], { tex: 'CADENAS_M', z: 80, alto: 128, pasa: true, bala: false });
    // rincón 2: hueco alto detrás de las cadenas de la tarima
    M.sec('boca_g', rect(3520, 3664, 64, 16), { f: 16, c: 88, w: 'LADRILLO_H', wl: 'LADRILLO_H' });
    M.sec('ganchos', rect(3456, 3680, 192, 128), { f: 16, c: 112, ft: 'TABLON', w: 'HIERRO', l: 120, secreto: true });
    M.linea([3520, 3664], [3584, 3664], { tex: 'CADENAS_M', z: 0, alto: 72, pasa: true, bala: false });
    // bajada larga a las celdas: 18 escalones con el techo que acompaña
    for (let i = 0; i < 18; i++) M.sec('bajac' + i, rect(3968, 2864 - 32 * i, 128, 32), { f: -112 - 16 * i, c: 48 - 16 * i, ft: 'LAJA', w: 'LADRILLO_H', wl: 'ESCALON_P', l: i === 8 || i === 9 ? 176 : 112 });

    // =====================================================================
    // 4. las celdas (sudeste, z -384)
    // =====================================================================
    const CEL = { f: -384, c: -144, ft: 'LAJA', w: 'PIEDRA', l: 120 };
    const cel = M.sec('celdas', rect(3232, 2208, 704, 432), CEL);
    igual(cel, 'cel_l0', rect(3440, 2224, 160, 112), { l: 208 }); igual(cel, 'cel_l1', rect(3264, 2352, 112, 144), { l: 188 });
    igual(cel, 'desague', rect(3296, 2424, 608, 32), { f: -392, ft: 'REJILLA', wl: 'HIERRO', l: 80 });
    M.sec('pie_cel', rect(3936, 2208, 160, 112), { ...CEL, c: -208, l: 132 });
    M.sec('alta_cel', rect(3936, 2512, 32, 96), { ...CEL, f: -272, l: 120 });
    // la ronda: pasarela de los carceleros, con escalera en la punta oeste
    M.puente('ronda', rect(3424, 2512, 512, 96), { alto: -272, grosor: 8, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO', l: 96 });
    M.linea([3424, 2512], [3936, 2512], { tex: 'BARANDA', z: 112, alto: 48, bala: false });
    M.escalera('subec', 3424, 2512, 'o', 6, { ...CEL, ancho: 96, dz: -16, z0: -272, wl: 'ESCALON_P', l: 104 });
    // lado: 1 celdas del norte, -1 celdas del sur
    const celda = (id, x, lado, p = {}) => { const y = lado > 0 ? 2640 : 2208, r = (a, h) => lado > 0 ? y + a : y - a - h, P = { f: -384, c: -256, ft: 'LAJA', w: 'PIEDRA', l: 88 };
      M.sec(id, rect(x, r(32, 136), 160, 136), { ...P, l: 72, ...p });
      M.sec(id + 'm', rect(x + 16, r(0, 8), 128, 8), P);
      M.sec(id + 'v', rect(x + 112, r(8, 24), 32, 24), { ...P, f: -352, c: -296, wl: 'PIEDRA' }); M.linea([x + 112, r(16, 0)], [x + 144, r(16, 0)], { tex: 'REJA', alto: 56, bala: false });
      M.puerta(id + 'p', rect(x + 16, r(8, 24), 96, 24), { f: -384, ft: 'LAJA', tex: 'REJA', modo: 'accion', espera: 0, tag: 'rejas' }); };
    celda('cn1', 3440, 1); celda('cn2', 3632, 1); celda('cs1', 3248, -1); celda('cs2', 3440, -1, { l: 184 }); celda('cs3', 3632, -1);
    M.sec('boquete', [[3600, 2072], [3632, 2064], [3632, 2136], [3600, 2128]], { f: -384, c: -304, ft: 'TIERRA', l: 100 });
    for (const [x, y] of [[3376, 2288], [3680, 2352], [3824, 2288]]) columna(rect(x, y, 48, 48), 'PIEDRA');
    M.sec('cepo', rect(3504, 2368, 96, 40), { ...CEL, f: -336, ft: 'TABLON', wl: 'TABLAS' });
    // cuarto de guardia: el escritorio donde se lleva la planilla
    const gua = M.sec('guardia', [[2944, 2304], [2976, 2272], [3200, 2272], [3200, 2640], [2944, 2640]], { f: -384, c: -240, ft: 'TABLON', w: 'TABLAS', l: 136 });
    igual(gua, 'guardia_l', M.ngon(3072, 2368, 80, 8, 22.5), { l: 214 });
    M.sec('vano_g', rect(3200, 2368, 32, 128), { ...CEL, c: -256 });
    M.sec('atajo_v', rect(2944, 2640, 128, 8), { f: -384, c: -256, w: 'PIEDRA' });
    M.puerta('atajo', rect(2944, 2648, 128, 24), { f: -384, tex: 'PUERTA_H', modo: 'accion', espera: 0 });

    // =====================================================================
    // 5. el horno viejo (oeste, z -352)
    // =====================================================================
    const HOR = { f: -352, c: 64, ft: 'CENIZA', w: 'LADRILLO_H', l: 116 };
    const hor = M.sec('horno', [[1088, 2784], [1216, 2656], [1856, 2656], [1984, 2784], [1984, 3424], [1856, 3552], [1216, 3552], [1088, 3424]], HOR);
    igual(hor, 'horno_m', M.ngon(1536, 3104, 272, 8, 22.5), { l: 176, fx: 'fuego' });
    M.sec('tunel_h1', rect(1856, 2608, 96, 128), { f: -368, c: -240, l: 116 });
    M.sec('tunel_h0', rect(1760, 2608, 96, 128), { f: -352, c: -224, l: 92 });
    M.sec('boca_h', rect(2020, 3008, 32, 128), { f: -288, c: -160, w: 'PIEDRA', l: 128 });
    M.sec('balcon', rect(1888, 2976, 132, 192), { ...HOR, f: -288, ft: 'CHAPA_P', wl: 'HIERRO', l: 120 });
    M.escalera('bajah', 1888, 3008, 'o', 3, { ...HOR, ancho: 128, dz: -16, z0: -288, ft: 'CHAPA_P', wl: 'HIERRO', l: 112 });
    // el horno: cuerpo de 128 de alto con bocas prendidas y el tiraje que sigue hasta el techo
    M.sec('cuerpo', rect(1424, 2992, 224, 224), { ...HOR, f: -224, ft: 'LADRILLO_H', wl: 'HORNO', l: 150 });
    for (const [a, b] of [[[1424, 3216], [1424, 3136]], [[1424, 3072], [1424, 2992]]]) M.pared(a, b, { tex: 'LADRILLO_H' });
    // rincón 3: la boca del oeste está apagada y se puede entrar
    M.sec('hornalla', rect(1464, 3032, 144, 144), { ...HOR, l: 104, secreto: true });
    M.sec('boca_o', rect(1424, 3072, 40, 64), { ...HOR, l: 60 });
    M.puente('tiraje', rect(1464, 3032, 144, 144), { alto: 64, grosor: 320, ft: 'LADRILLO_H', ct: 'ROCA', tex: 'LADRILLO_H' });
    M.puente('dintel_o', rect(1424, 3072, 40, 64), { alto: -224, grosor: 52, ft: 'LADRILLO_H', ct: 'LADRILLO_H', tex: 'LADRILLO_H' });
    // brasas al pie de las tres bocas prendidas
    for (const [id, x, y, w, h] of [['br_e', 1648, 3040, 48, 128], ['br_n', 1472, 3216, 128, 48], ['br_s', 1472, 2944, 128, 48]]) M.sec(id, rect(x, y, w, h), { ...HOR, f: -368, ft: 'BRASAS', liq: true, dmg: 10, wl: 'HIERRO', l: 232, fx: 'fuego' });
    for (const [x, y] of [[1248, 3296], [1760, 3296], [1760, 2832], [1328, 2816]]) columna(rect(x, y, 64, 64), 'LADRILLO_H');
    // pasarela alta: del balcón, por el norte, hasta la tarima de la palanca. Dos saltos en la esquina
    M.puente('alta0', rect(1888, 3168, 80, 64), { alto: -272, grosor: 8, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO' });
    M.puente('alta1', [[1888, 3232], [1968, 3232], [1968, 3432], [1864, 3536], [1312, 3536], [1312, 3456], [1832, 3456], [1888, 3400]], { alto: -256, grosor: 8, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO' });
    M.linea([1888, 3168], [1888, 3400], { tex: 'BARANDA', z: 96, alto: 48, bala: false }); M.linea([1888, 3400], [1832, 3456], { tex: 'BARANDA', z: 96, alto: 48, bala: false }); M.linea([1832, 3456], [1440, 3456], { tex: 'BARANDA', z: 96, alto: 48, bala: false });
    M.puente('alta2', [[1136, 3400], [1216, 3400], [1216, 3480], [1152, 3480], [1136, 3464]], { alto: -256, grosor: 8, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO', l: 150 });
    const tar = M.sec('tarima_h', rect(1088, 2912, 112, 368), { ...HOR, f: -256, ft: 'CHAPA_P', wl: 'HIERRO', l: 108 });
    igual(tar, 'tarima_hl', rect(1088, 3072, 112, 128), { l: 184 });
    M.escalera('subeh', 1088, 2912, 's', 5, { ...HOR, ancho: 112, dz: -16, z0: -256, ft: 'CHAPA_P', wl: 'HIERRO', l: 108 });

    // =====================================================================
    // 6. la antesala (z -416)
    // =====================================================================
    M.sec('umbral_v', rect(2496, 2516, 128, 48), { f: FP, c: -256, w: 'PIEDRA', l: 152 });
        M.puerta('verdin', rect(2496, 2492, 128, 24), { f: FP, tex: 'PUERTA_VERDIN', llave: 'verdin', espera: 0 });
    M.sec('umbral_a', rect(2496, 2460, 128, 32), { f: -400, c: -256, w: 'PIEDRA', l: 128 });
    M.puerta('reja_v', rect(2496, 2460, 128, 24), { f: -400, tex: 'REJA', modo: 'accion', espera: 0 });
    const ant = M.sec('antesala', [[2384, 2112], [2464, 2032], [2656, 2032], [2736, 2112], [2736, 2380], [2656, 2460], [2464, 2460], [2384, 2380]], { f: -416, c: -240, w: 'PIEDRA', l: 140 });
    igual(ant, 'antesala_l', M.ngon(2560, 2256, 104, 12), { l: 216, fx: 'fuego' });
    for (const [id, x] of [['al_o', 2336], ['al_e', 2736]]) M.sec(id, rect(x, 2176, 48, 160), { f: -408, c: -304, ft: 'TABLON', w: 'TABLAS', l: 180 });

    // =====================================================================
    // 7. la guarida
    // =====================================================================
    const G = [2560, 1024], RG = 960, FG = -448;
    const gui = M.sec('guarida', rueda(G, RG), { f: FG, c: -16, l: 156 });
    igual(gui, 'guarida1', rueda(G, 736), { c: 48, l: 176 });
    igual(gui, 'guarida2', rueda(G, 336), { c: 112, ft: 'LAJA', l: 218 });
    // melaza contra la pared: baja 16 y quema
    for (const [id, a, b] of [['mel_a', 37.5, 67.5], ['mel_b', 157.5, 202.5], ['mel_c', 292.5, 322.5]]) igual(gui, id, gajo(G, 832, RG, a, b), { f: FG - 16, ft: 'MELAZA', liq: true, dmg: 8, wl: 'ROCA', l: 200 });
    // cuatro repisas con munición: ahí no llega la onda del piso
    for (const [id, a, b] of [['rep_e', -7.5, 22.5], ['rep_no', 112.5, 142.5], ['rep_so', 217.5, 247.5], ['rep_se', 322.5, 337.5]]) igual(gui, id, gajo(G, 832, RG, a, b), { f: FG + 40, ft: 'LOSA', wl: 'PIEDRA', l: 206 });
    for (let i = 0; i < 8; i++) columna(M.ngon(...pt(G, 520, 22.5 + 45 * i), 72, 8, 22.5), i % 2 ? 'RAICES' : 'ROCA');
    for (const g of [-37.5, 22.5, 82.5, 97.5, 142.5, 202.5, 262.5]) M.pared(pt(G, RG, g), pt(G, RG, g + 15), { tex: 'RAICES' });
    M.sec('paso_g', rect(2496, 1976, 128, 56), { f: -432, c: -304, w: 'PIEDRA' });
    M.puerta('porton', rect(2496, 1992, 128, 24), { f: -432, tex: 'PORTON', espera: 4 });

    // =====================================================================
    // 8. la subida al amanecer
    // =====================================================================
    M.puerta('salida', rect(2496, 40, 128, 32), { f: FG, tex: 'ROCA', jamba: 'ROCA', modo: 'accion', espera: 0 });
    for (let i = 0; i < 10; i++) M.sec('sube' + i, rect(2496, 8 - 32 * i, 128, 32), { f: FG + 24 * (i + 1), c: FG + 24 * (i + 1) + 176, w: 'RAICES', wl: 'ESCALON_P', l: 104 + 8 * i });
    M.sec('descanso', [[2496, -280], [2464, -312], [2464, -408], [2496, -440], [2624, -440], [2624, -280]], { f: -208, c: 0, w: 'RAICES', l: 188 });
    for (let i = 0; i < 10; i++) M.sec('sale' + i, rect(2624 + 32 * i, -424, 32, 128), { f: -208 + 24 * (i + 1), c: -208 + 24 * (i + 1) + 176, w: 'RAICES', wl: 'ESCALON_P', l: 190 + 4 * i });
    M.sec('afuera', [[2944, -648], [3040, -744], [3520, -744], [3616, -648], [3616, -152], [3520, -88], [3040, -88], [2944, -152]], { f: 32, ct: 'CIELO', c: 900, muro: 176, ft: 'PASTO', w: 'CANAVERAL', l: 226 });
    M.sec('huella', rect(2944, -424, 672, 128), { f: 32, ct: 'CIELO', c: 900, muro: 176, ft: 'TIERRA', w: 'CANAVERAL', l: 236 });

    M.sec('acequia', rect(3040, -248, 512, 80), { f: 16, ct: 'CIELO', c: 900, muro: 176, ft: 'AGUA', liq: true, w: 'CANAVERAL', wl: 'PIEDRA', l: 236 });

    poblar({ M, dif, pon, pt, POZO, G, FP, FG });
  }
});

// enemigos, botín, luces y escenografía. Va aparte para que el plano se lea de corrido
function poblar({ M, dif, pon, pt, POZO, G, FP, FG }) {
  // lugar en la espiral del pozo: tramo k, a un radio dado, con su altura
  const esp = (k, ang, q = {}, r = 440) => [...pt(POZO, r, 90 - 15 * k), ang, { z: -16 * k, ...q }];
  // muchos mensajes van en una zona rectangular
  const aviso = (x, y, w, h, texto, seg = 4, mas = [], si = '') => M.zona(M.rect(x, y, w, h), { si, accion: [['mensaje', texto, seg], ...mas] });
  const llega = (grupo, q = {}) => ({ grupo, aparece: true, ...q });

  M.inicio(720, 4272, 0);

  // ---------- 1. entrada y nave ----------
  pon('chapita', [[1010, 4272], [1060, 4272], [1200, 4240], [1200, 4150]]);
  M.cosa('guarapo', 720, 4176);
  M.alMorir('nave', [['abrir', 'rejas_n', 'queda'], ['mensaje', 'Se levantan las rejas del fondo de la nave', 3]]);
  pon('peon', [[2060, 4190, 180, { grupo: 'nave', patrulla: [[2060, 4190], [1480, 4190]] }], [2300, 3920, 180, { min: 1, grupo: 'nave', patrulla: [[2300, 3920], [1500, 3920]] }]]);
  pon('cenizo', [[2290, 4200, 180, llega('nave')], [2290, 3900, 180, llega('nave')], [1450, 3900, 0, llega('nave', { min: 1 })]]);
  pon('luzmala', [[2520, 4200, 180, { emboscada: true, min: 3 }], [2320, 4048, 180, llega('nave')], [2300, 4048, 180, { min: 2 }]]);
  aviso(1744, 3840, 96, 416, 'Entre los nichos se mueve ceniza', 3, [['sonido', 'cadena'], ['despertar', 'nave']]);
  aviso(2256, 4000, 160, 96, 'Un nicho recién barrido: 1932', 4);
  pon('metralla', [[1420, 4220], [1900, 3870]]); M.cosa('balas', 1330, 3880); M.cosa('remaches', 2200, 3870);
  M.cosa('locro', 2390, 4048, { max: 0 }); M.cosa('vale', 2176, 4284);
  // rincón 1: la sacristía detrás de las raíces
  M.cosa('guardamonte', 1424, 4364); M.cosa('centella_c', 1552, 4364); M.cosa('vela', 1408, 4300); M.cosa('sombrero', 1530, 4310);

  // ---------- vestíbulo y pozo ----------
  M.cosa('fogon', 2560, 3676); M.cosa('locro', 2560, 3740);
  M.cosa('remaches_c', 2448, 3672); M.cosa('metralla', 2448, 3720); M.cosa('balas', 2448, 3768); M.cosa('guardamonte', 2470, 3850); M.cosa('locro', 2690, 3950, { max: 0 });
  pon('capataz', [esp(11, 100), esp(14, 60, { min: 1 }), esp(17, 20, { min: 3 })]);
  pon('luzmala', [esp(12, 90), esp(5, 60, { min: 2 }), esp(15, 45, { min: 3 })]);
  aviso(2816, 3264, 256, 256, 'Hay faroles del otro lado del pozo. Usá los parapetos', 4);
  M.cosa('remaches', ...esp(4, 0).slice(0, 2), { z: -64 }); M.cosa('metralla', ...esp(13, 0).slice(0, 2), { z: -208 }); M.cosa('centella', ...esp(12, 0).slice(0, 2), { z: -192 }); M.cosa('guarapo', ...esp(15, 0).slice(0, 2), { z: -240 });
  M.cosa('vale', ...pt(POZO, 256, -30), { z: -120 });
  aviso(2930, 2676, 144, 90, 'Hay comida fresca. Alguien pasó por acá hace un rato', 4, [], 'ficha:verdin');
  // el fondo se puebla cuando se vuelve con la ficha
  M.cosa('viuda', 2560, 3330, { ang: 270, ...llega('fondo', { z: FP }) });
  pon('cenizo', [[2300, 3072, 0, llega('fondo', { z: FP })], [2690, 3320, 270, llega('fondo', { z: FP, min: 2 })]]);
  pon('luzmala', [[2150, 2670, 0, { z: FP, min: 1 }], [2620, 3230, 270, llega('fondo', { z: FP, min: 3 })], [3800, 3264, 180, { min: 1 }]]);
  pon('quemado', [[2330, 2970, 0, llega('fondo', { z: FP, min: 3 })]]);
  M.zona(M.rect(2230, 2700, 660, 560), { si: 'ficha:verdin', accion: [['temblor', 1], ['cerrar', 'atajo'], ['mensaje', 'Alguien llora al lado de la cadena grande', 4], ['despertar', 'fondo']] });
  M.alMorir('fondo', [['sonido', 'cadena'], ['abrir', 'reja_v', 'queda'], ['mensaje', 'Afloja la cadena y se levanta la reja del sur', 4]]);
  pon('locro', [[2560, 3000]], { z: FP }); pon('guarapo', [[2350, 3080], [2780, 3060], [2560, 2720], [2620, 3340]], { z: FP, max: 1 }); pon('metralla', [[2700, 2720]], { z: FP });

  // ---------- 3. cadenas ----------
  M.cosa('almamula', 4080, 3440, { ang: 180, emboscada: true }); M.cosa('almamula', 3300, 3440, { ang: 0, min: 3, emboscada: true });
  pon('capataz', [[3480, 3616, 270], [3800, 3616, 270, { min: 1 }]], { z: -32 });
  pon('peon', [[3560, 2990, 180], [4060, 3050, 180, { min: 1 }]]);
  pon('quemado', [[4140, 3500, 180], [4100, 3560, 180, { min: 2, emboscada: true }], [3560, 3380, 180, { min: 3, emboscada: true }]]);
  M.cosa('melaza', 3552, 3264); M.cosa('remaches', 3860, 3616, { z: -32 }); M.cosa('locro', 3200, 3590, { z: -80, max: 0 }); M.cosa('metralla', 4120, 3000); M.cosa('guarapo', 4100, 3600); M.cosa('guarapo', 3300, 2920);
  // rincón 2: el cuarto de los ganchos
  M.cosa('vale', 3552, 3776); M.cosa('centella', 3488, 3776); M.cosa('mate', 3616, 3776); M.cosa('zurron', 3488, 3712);

  // ---------- 4. celdas ----------
  M.cosa('ficha_verdin', 3520, 2120);
  M.cosa('cenizo', 3480, 2470, { ang: 0, min: 1 }); pon('peon', [[3330, 2300, 0], [3860, 2420, 90, { min: 3 }]]);
  M.cosa('capataz', 3640, 2560, { z: -272, ang: 330, min: 1 }); M.cosa('capataz', 3860, 2560, { z: -272, ang: 330, min: 3 });
  // enjaulados: se les puede tirar por la reja antes de abrirla
  M.cosa('peon', 3540, 2730, { ang: 270, emboscada: true }); M.cosa('quemado', 3732, 2730, { ang: 270, emboscada: true, min: 1 });
  // cuando se levanta la ficha, alguien dejó comida y un fogón prendido en la boca del pozo
  for (const [t, x, y, q] of [['peto', 3008, 2706], ['metralla', 2968, 2730], ['locro', 2930, 2750], ['remaches', 2960, 2766], ['fogon', 2858, 2752], ['locro', 3040, 2740, { max: 0 }]]) M.cosa(t, x, y, llega('pasillo', { z: FP, ...q }));
  M.cosa('almamula', 3340, 2400, { ang: 0, ...llega('pasillo', { min: 3 }) }); M.cosa('cenizo', 3290, 2380, { ang: 0, ...llega('pasillo') }); M.cosa('cenizo', 3850, 2400, { ang: 200, ...llega('pasillo', { min: 1 }) }); pon('peon', [[3860, 2470, 200, llega('pasillo', { min: 2 })]]);
  M.zona(M.rect(3424, 2208, 200, 128), { si: 'ficha:verdin', accion: [['luz', 'celdas', 104, 'parpadeo'], ['mensaje', 'Se apagan los faroles. Algo resopla en el pasillo', 4], ['despertar', 'pasillo'], ['esperar', 25], ['luz', 'celdas', 128, '']] });
  aviso(3936, 2208, 160, 112, 'Hay sombreros en las celdas. A ellos los llevaron más abajo', 5);
  M.cosa('metralla', 3520, 2770, { max: 0 }); M.cosa('centella', 3328, 2080); M.cosa('balas', 3900, 2560, { z: -272 }); M.cosa('guarapo', 3270, 2592); M.cosa('locro', 3712, 2070);
  pon('sombrero', [[3480, 2700], [3570, 2740], [3680, 2700], [3290, 2110], [3760, 2100]]);
  // guardia
  M.cosa('mayordomo', 3000, 2430, { ang: 0 }); M.cosa('capataz', 3130, 2600, { ang: 0, min: 2 });
  M.palanca('saca_atajo', 2944, 2464, 0, { accion: [['abrir', 'atajo', 'queda'], ['mensaje', 'Se abre el paso al fondo del pozo', 3]] });
  M.cosa('fogon', 4064, 2272); M.cosa('guardamonte', 4070, 2226); M.cosa('locro', 4000, 2236); M.cosa('fogon', 3050, 2510); M.cosa('locro', 3160, 2440); M.cosa('locro', 3090, 2420, { max: 0 }); M.cosa('peto', 3110, 2470); M.cosa('metralla_c', 2990, 2600); M.cosa('remaches', 3170, 2300); M.cosa('metralla', 3060, 2300, { max: 0 });

  // ---------- 5. horno ----------
  M.cosa('calderero', 1560, 3390, { ang: 270, emboscada: true });
  pon('quemado', [[1810, 2760, 90], [1300, 3400, 0, { min: 1 }], [1300, 2720, 0, llega('horno', { min: 2 })]]);
  pon('peon', [[1860, 3330, 270], [1270, 2960, 0, { min: 3, emboscada: true }]]); M.cosa('peon', 1880, 2670, { ang: 180, grupo: 'horno', aparece: true }); pon('quemado', [[1700, 3420, 180, llega('horno', { min: 3 })]]); M.cosa('capataz', 1500, 3496, { z: -256, ang: 300, min: 2 });
  pon('cenizo', [[1560, 3400, 180, llega('horno', { min: 3 })]]);
  M.palanca('rejas', 1088, 3136, 0, { accion: [['abrir', 'rejas', 'queda'], ['mensaje', 'Lejos, abajo, se levantan las rejas', 4], ['despertar', 'horno']] });
  M.cosa('locro', 1144, 2940); M.cosa('guardamonte', 1940, 3200, { z: -272 }); M.cosa('guardamonte', 2010, 2670, { z: FP }); M.cosa('locro', 1900, 2640, { z: -368, max: 1 }); M.cosa('metralla', 1144, 3250); M.cosa('remaches', 1240, 2700); M.cosa('guarapo', 1800, 3500, { z: -352, max: 0 });
  M.cosa('vale', 1176, 3440, { z: -256 }); M.cosa('metralla', 1400, 3496, { z: -256 });
  // rincón 3: la hornalla apagada
  M.cosa('botas', 1536, 3140); M.cosa('metralla', 1580, 3060); M.cosa('chapita', 1500, 3060); M.cosa('chapita', 1500, 3090); M.cosa('huesos', 1560, 3110); M.cosa('sombrero', 1490, 3150);

  // ---------- 6. antesala ----------
  // el fogón va primero y la comida después: cada intento contra el jefe sale con la mochila llena
  M.cosa('fogon', 2560, 2392);
  const fila = [['centella_c', 2216], ['remaches_c', 2184], ['remaches_c', 2248], ['metralla_c', 2152], ['melaza', 2120], ['peto', 2088], ['yunta', 2056], ['poncho', 2020]];
  for (const [t, y] of fila) M.cosa(t, 2560, y);
  pon('barril', [[2508, 2064], [2612, 2064]]);
  M.cosa('melaza', 2360, 2256); M.cosa('locro', 2760, 2256, { max: 0 });
  aviso(2496, 2460, 128, 32, 'Respira del otro lado del portón. Cargá todo', 4);

  // ---------- 7. guarida ----------
  M.zona([[2400, 1824], [2720, 1824], [2720, 1904], [2400, 1904]], { accion: [['cerrar', 'porton'], ['musica', 'jefe'], ['temblor', 1], ['mensaje', 'El Familiar. La cadena llega a todos lados', 4], ['despertar', 'jefe']] });
  M.cosa('familiar', G[0], G[1], { ang: 90, grupo: 'jefe', emboscada: true });
  M.alMorir('jefe', [['musica', 'l5'], ['temblor', 1], ['abrir', 'salida', 'queda'], ['mensaje', 'Se abrió la piedra del fondo. Entra aire', 5]]);
  const rep = (g, tipo, q = {}) => M.cosa(tipo, ...pt(G, 890, g), q);
  rep(-3, 'remaches'); rep(4, 'locro'); rep(11, 'metralla'); 
  rep(117, 'chapita'); rep(124, 'centella_c'); rep(131, 'balas_c'); rep(138, 'guarapo');
  rep(243, 'chapita'); rep(222, 'guarapo'); rep(228, 'guarapo'); rep(236, 'guardamonte');
  rep(325, 'guarapo'); rep(330, 'melaza'); rep(335, 'remaches_c');
  // al pie de los pilares, para no tener que cruzar todo
  for (let i = 0; i < 12; i++) { M.cosa('guarapo', ...pt(G, i % 2 ? 660 : 380, 15 + 30 * i), i % 3 === 2 ? { max: 1 } : {}); if (i < 8) M.cosa('chapita', ...pt(G, 520, 45 * i)); }
  for (const g of [30, 150, 210, 330]) M.cosa('locro', ...pt(G, 640, g), g > 200 ? { max: 1 } : {});
  // El Familiar se come la mitad de cada tiro: la munición tiene que alcanzar para el doble de su vida
  for (const [t, r, g] of [['remaches_c', 420, 0], ['metralla_c', 420, 125], ['remaches_c', 420, 245], ['centella_c', 420, 305]]) M.cosa(t, ...pt(G, r, g));
  for (const [g, max] of [[0, 1], [90, 2], [180, 1], [270, 3]]) M.cosa('yunta', ...pt(G, 650, g), { max }); for (const g of [45, 165, 285]) M.cosa('guardamonte', ...pt(G, 430, g)); M.cosa('guardamonte', ...pt(G, 640, 75)); for (const g of [105, 225, 345]) M.cosa('guardamonte', ...pt(G, 430, g), { max: 1 }); pon('guardamonte', [[...pt(G, 620, 200), 0, { max: 0 }]]); pon('metralla', [[...pt(G, 620, 60)], [...pt(G, 620, 300)]], { max: 0 }); pon('tambor', [30, 150, 210, 330].map(g => pt(G, 790, g)));

  // ---------- 8. la subida ----------
  aviso(2464, -440, 160, 160, 'Rosa, desde arriba: «Estamos los cinco. Subí»', 5);
  M.zona(M.rect(3440, -664, 144, 560), { accion: [['salir']] });

  escena({ M, pon, pt, POZO, G, FP, FG });
}

// luces, objetos quietos y calcos
function escena({ M, pon, pt, POZO, G, FP, FG }) {
  // entrada
  pon('farol_pie', [[680, 4320]]); pon('barril', [[912, 4180], [890, 4160]]); M.cosa('atado', 700, 4380); M.cosa('sombrero', 850, 4370);
  M.calco('d_tiza_golondrina', 1264, 4150, 180); M.calco('d_tiza_nobajes', 1264, 4060, 180, { z: 60 });
  M.cosa('antorcha', 1240, 4000);
  // nave
  pon('candelabro', [[1580, 4048], [2010, 4048], [2262, 4048]]); pon('vela', [[2396, 4020], [2396, 4076], [2140, 4300], [1424, 3860], [2340, 3860]]); pon('huesos', [[1500, 4236], [1750, 3856], [2000, 3856], [2340, 4180]]); pon('sombrero', [[2210, 4304], [2150, 3860]]);
  M.calco('d_tiza_diez', 1600, 4048, 180, { z: 60 }); M.calco('d_tiza_poraca', 1728, 4048, 0, { z: 60 }); M.calco('d_zarpazo0', 2432, 4048, 180, { z: 56 });
  M.mancha('d_mancha0', 1960, 4180); M.mancha('d_mancha1', 2300, 3960, { ang: 40 });
  // vestíbulo
  pon('barril', [[2716, 3900], [2700, 3930]]); M.cosa('bolsas', 2706, 3688); M.calco('d_cartel_peligro', 2736, 3760, 180, { z: 72 }); M.cosa('farol_colg', 2440, 3900); M.calco('d_tiza_flecha', 2400, 3820, 0);
  // pozo
  pon('antorcha', [[2660, 2650], [2460, 2650], [2099, 3245], [2097, 2905]], { z: FP }); pon('huesos', [[2480, 3010], [2640, 3120], [2600, 2900], [2880, 3060]], { z: FP }); pon('sombrero', [[2500, 3160], [2450, 3040]], { z: FP });
  pon('tambor', [[2790, 3130], [2330, 2920]], { z: FP }); pon('vela', [[...pt(POZO, 470, 82), 0, { z: 0 }], [...pt(POZO, 470, -60), 0, { z: -160 }], [...pt(POZO, 470, -110), 0, { z: -208 }]]);
  pon('farol_pie', [[...pt(POZO, 488, 0), 0, { z: -96 }]]);
  M.mancha('d_mancha2', 2470, 2930, { esc: 1.4 }); M.sonido('cadena', 2560, 3072, 0.6); M.sonido('viento', 2560, 3072, 0.5);
  // cadenas
  pon('gancho', [[3250, 3100], [3330, 3380], [3560, 3380], [3560, 3140], [3820, 3380], [3820, 3140], [4080, 3260]]); pon('cadena', [[3300, 3040], [3290, 3480], [3600, 3420], [3780, 3060], [4040, 3500], [4040, 3180]]);
  M.cosa('carro', 3330, 2960, { ang: 20 }); pon('bolsas', [[3560, 3520], [3600, 3520], [4150, 3260], [3250, 3130], [3250, 3176], [4050, 2980], [4096, 2980]]); pon('tambor', [[4150, 3560], [3700, 2950]]); pon('barril', [[3600, 3640, 0, { z: -32 }], [3160, 3230]]); pon('farol_pie', [[3170, 2990], [3946, 2914]]); M.cosa('antorcha', 3680, 3500);
  M.calco('d_zarpazo0', 3360, 3664, 270); M.calco('d_zarpazo1', 3760, 3664, 270); M.calco('d_tiza_flecha', 3900, 2896, 90); M.calco('d_tiza_poraca', 3136, 3300, 0); M.mancha('d_mancha1', 3560, 3060, { esc: 1.3 }); M.mancha('d_mancha0', 4060, 3480); M.sonido('cadena', 3680, 3260, 0.7); M.sonido('melaza', 3600, 3264, 0.5);
  // celdas y guardia
  pon('farol_pie', [[3956, 2300], [3250, 2350]]); pon('antorcha', [[3250, 2620], [3400, 2348]]); pon('huesos', [[3490, 2740], [3300, 2060], [3680, 2060], [3560, 2070]]); pon('cadena', [[3560, 2390], [3400, 2400], [3850, 2400]]); M.cosa('barril', 3910, 2480); M.cosa('tambor', 3910, 2350); M.cosa('vela', 3470, 2060);
  M.calco('d_tiza_diez', 3520, 2808, 270); M.calco('d_tiza_golondrina', 3712, 2808, 270); M.calco('d_tiza_nobajes', 3328, 2040, 90); M.calco('d_zarpazo1', 3520, 2040, 90); M.mancha('d_mancha2', 3552, 2450); M.sonido('cadena', 3560, 2700, 0.5);
  M.cosa('escritorio', 2980, 2360, { ang: 0 }); M.cosa('silla', 3030, 2360, { ang: 180 }); M.cosa('farol_colg', 3072, 2368); M.cosa('barril', 3180, 2620); M.cosa('candelabro', 2966, 2310);
  M.calco('d_planilla', 2944, 2352, 0, { z: 64 }); M.calco('d_almanaque', 2944, 2392, 0, { z: 64 }); M.calco('d_retrato', 3072, 2272, 90, { z: 72 }); M.calco('d_cartel_cuadrilla', 3130, 2272, 90, { z: 64 });
  // horno
  pon('farol_pie', [[1980, 2990], [1980, 3150]]); pon('tambor', [[1230, 3250], [1780, 2960], [1460, 3510], [1640, 3510]]); pon('barril', [[1900, 3480], [1920, 3450]]); pon('atado', [[1240, 2680], [1290, 2680], [1860, 2690]]); M.cosa('carro', 1700, 3480); pon('tacho', [[1190, 3480], [1720, 2690]]); pon('antorcha', [[1300, 3520], [1104, 3264]]); pon('huesos', [[1400, 2760], [1820, 3100]]);
  M.calco('d_cartel_calderas', 1088, 3060, 0, { z: 72 }); M.mancha('d_quemado', 1760, 3130); M.mancha('d_quemado', 1380, 3300, { ang: 60 }); M.sonido('fuego', 1536, 3104, 1);
  // antesala
  pon('vela', [[2340, 2190], [2340, 2322], [2780, 2190], [2780, 2322]]); pon('sombrero', [[2430, 2120], [2690, 2120]]); pon('antorcha', [[2410, 2110], [2710, 2110]]); M.calco('d_tiza_poraca', 2336, 2256, 0); M.calco('d_tiza_diez', 2784, 2256, 180);
  // guarida: fuego en los pilares, huesos y cadenas del techo
  for (let i = 0; i < 8; i++) { const g = 22.5 + 45 * i; M.cosa('antorcha', ...pt(G, 430, g)); M.cosa('cadena', ...pt(G, 330, g + 30)); M.cosa('huesos', ...pt(G, 700, g + 22)); M.calco(i % 2 ? 'd_zarpazo0' : 'd_zarpazo1', pt(G, 520, g)[0], pt(G, 520, g)[1] + 66.5, 90, { z: 80 }); }
  pon('antorcha', [...[-3, 18, 114, 141, 219, 246, 324, 336].map(g => pt(G, 936, g))]); pon('sombrero', [pt(G, 200, 40), pt(G, 240, 160), pt(G, 260, 290), pt(G, 780, 75), pt(G, 780, 255)]);
  M.mancha('d_mancha2', 2560, 1100, { esc: 2 }); M.mancha('d_mancha0', 2440, 900, { esc: 1.6 }); M.mancha('d_charco0', 2760, 1180, { esc: 1.5 }); M.sonido('melaza', 2560, 1024, 0.6);
  // afuera
  pon('cania', [[2970, -500], [2990, -560], [3030, -620], [3090, -680], [2975, -220], [3000, -170], [3580, -560], [3580, -220]]); pon('atado', [[3080, -480], [3120, -500], [3100, -530]]); M.cosa('carro', 3240, -520, { ang: 160 }); M.cosa('poste', 3330, -450); M.cosa('arbol', 3440, -620); pon('sombrero', [[3180, -270], [3230, -275]]); M.cosa('farol_pie', 2970, -440);
  M.sonido('grillos', 3300, -300, 0.7);
}
