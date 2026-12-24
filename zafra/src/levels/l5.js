// l5 "El sótano": bajada por los nichos, pozo con pasarela en espiral, galería de cadenas, celdas, horno viejo,
// antesala y la guarida de El Familiar. El pozo es el centro: al este y al oeste hay una vuelta que baja y vuelve a él.
NIVEL({
  id: 'l5', nombre: 'El sótano', lugar: 'Debajo del ingenio · 03:33', cielo: 'CIELO_ALBA', musica: 'l5',
  antes: [
    'La escotilla estaba atrás del altar de la casa grande. La abriste con las llaves del administrador. Sale un aire tibio, con olor a melaza quemada.',
    'En la planilla de la zafra hay un renglón que se repite cada agosto: un nombre, un año y la palabra «entregado».',
    'Este año el renglón tiene cinco nombres anotados con lápiz: Rosa, Eusebio, Nicanor, Santos y el Chango Ibarra. Tu cuadrilla.',
    'Abajo suena una cadena.'],
  final: { lugar: 'El Desvelo · 06:50', t: 'Amanece', p: [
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

    M.base({ f: 0, c: 176, ft: 'TIERRA', ct: 'ROCA', w: 'ROCA', l: 104, ext: 'ROCA' });

    // =====================================================================
    // 1. la escotilla y la nave de los nichos (z 96 a 0)
    // =====================================================================
    const esco = M.sec('escotilla', [[640, 4192], [704, 4128], [896, 4128], [960, 4192], [960, 4352], [896, 4416], [704, 4416], [640, 4352]], { f: 96, c: 232, l: 100 });
    igual(esco, 'escotilla_l', M.ngon(752, 4272, 88, 8, 22.5), { l: 168 });
    M.pared([640, 4192], [640, 4352], { tex: 'TABLAS' });
    M.sec('raices0', rect(960, 4208, 112, 128), { f: 96, c: 216, w: 'RAICES', l: 84 });
    M.escalera('baja', 1072, 4208, 'e', 2, { dz: -16, z0: 96, c: 208, w: 'RAICES', l: 84 });
    M.sec('raices1', [[1136, 4208], [1136, 4336], [1232, 4352], [1264, 4304], [1264, 3984], [1200, 3960], [1136, 4008], [1120, 4112]], { f: 64, c: 192, w: 'RAICES', l: 84 });

    const NAVE = { c: 128, w: 'NICHOS', ft: 'LAJA', l: 96 };
    M.sec('nave', rect(1280, 3840, 1088, 416), NAVE);
    M.sec('nave_s', rect(1536, 3840, 832, 160), { ...NAVE, f: -16, c: 112, l: 88 });
    M.sec('nave_c', rect(1408, 4000, 960, 96), { ...NAVE, c: 224, wu: 'NICHOS', l: 120 });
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
    M.sec('paso_n', [[2400, 4128], [2400, 4240], [2560, 4256], [2608, 4208], [2592, 3984], [2464, 3984], [2464, 4128]], { c: 144, w: 'RAICES', l: 80 });
    const vest = M.sec('vestibulo', [[2400, 3644], [2432, 3612], [2688, 3612], [2736, 3660], [2736, 3936], [2688, 3984], [2400, 3984]], { c: 192, l: 108 });
    igual(vest, 'vestibulo_l', M.ngon(2656, 3808, 72, 8, 22.5), { l: 164, fx: 'fuego' });

    // =====================================================================
    // 2. el pozo: pasarela en espiral de z 0 a -384
    // =====================================================================
    const POZO = [2560, 3072], RP = 512, RI = 352, FP = -384;
    // túneles del fondo: se dibujan antes para que el pozo los corte con su curva
    M.sec('tunel_h', [[1952, 2608], [2064, 2592], [2400, 2592], [2400, 2736], [2064, 2752], [1952, 2736]], { f: -384, c: -256, l: 84 });
    M.sec('tunel_c', [[2832, 2688], [2944, 2688], [2944, 2672], [3072, 2672], [3072, 2768], [3024, 2816], [2832, 2816]], { f: -384, c: -256, l: 84 });
    const pozo = M.sec('pozo', rueda(POZO, RP), { f: FP, c: 288, ft: 'LAJA', w: 'LADRILLO_H', l: 88 });
    for (const g of [22.5, 67.5, 127.5, 142.5, 202.5, 247.5, 322.5]) M.pared(pt(POZO, RP, g), pt(POZO, RP, g + 15), { tex: 'RAICES' });
    igual(pozo, 'pozo_m', rueda(POZO, 224), { l: 108 });
    igual(pozo, 'pozo_l', M.ngon(...POZO, 104, 12), { f: FP - 8, ft: 'REJILLA', l: 212, fx: 'pulso', wl: 'HIERRO' });
    for (let k = 0; k < 24; k++) {
      if (k === 9) continue; // tramo caído: se salta
      const g1 = 97.5 - 15 * k, g0 = g1 - 15, p = gajo(POZO, RI, RP, g0, g1), z = -16 * k;
      if (k < 16) M.puente('esp' + k, p, { alto: z, grosor: 16, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS', l: k === 6 || k === 12 ? 160 : 104 });
      else M.sec('rampa' + k, p, { f: z, c: 288, ft: 'LAJA', w: 'LADRILLO_H', wl: 'PIEDRA', l: k === 18 ? 152 : 100 });
      // baranda al borde, salvo en los tramos rotos; parapetos de tablas donde pegan los tiradores
      if (![3, 8, 10, 22, 23].includes(k)) M.linea(pt(POZO, RI, g0), pt(POZO, RI, g1), { tex: 'BARANDA', z: z - (k < 16 ? FP : z), alto: 48, bala: false });
      if ([1, 4, 7, 11, 14].includes(k)) M.puente('parapeto' + k, gajo(POZO, RI, RI + 24, g0, g1), { alto: z + 40, grosor: 40, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS' });
      if ([17, 20].includes(k)) M.sec('parapeto' + k, gajo(POZO, RI, RI + 24, g0, g1), { f: z + 40, c: 288, ft: 'LAJA', w: 'LADRILLO_H', wl: 'PIEDRA', l: 108 });
    }
    // puntales de abajo hasta el techo, sobre el borde de la pasarela
    for (const k of [1, 3, 6, 8, 12, 14, 17, 20]) columna(M.ngon(...pt(POZO, RI, 97.5 - 15 * k), 20, 6, 97.5 - 15 * k), 'MADERA');
    // la cadena grande, del techo a la rejilla del medio
    { const c = [[2536, 3048], [2584, 3048], [2584, 3096], [2536, 3096]]; c.forEach((a, i) => M.linea(a, c[(i + 1) % 4], { tex: 'CADENAS_M', alto: 680, bala: false })); }
    // piedras caídas para cubrirse en el fondo
    for (const [x, y, r, g] of [[2368, 3232, 44, 10], [2744, 3208, 40, 40], [2392, 2888, 40, 25], [2712, 2848, 48, 0]]) M.sec('piedra' + x, M.ngon(x, y, r, 6, g), { f: FP + 56, c: 288, ft: 'ROCA', w: 'LADRILLO_H', wl: 'ROCA', l: 112 });
    // ménsula suelta en el aire, frente al tramo caído
    M.puente('mensula', M.ngon(...pt(POZO, 256, -30), 44, 6, 0), { alto: -120, grosor: 16, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS', l: 150 });
    M.sec('vano_pozo', rect(2496, 3580, 128, 32), { f: 0, c: 144, w: 'MADERA' });

    // =====================================================================
    // 3. galería de las cadenas (este, z -96)
    // =====================================================================
    M.sec('boca_cad', rect(3068, 3008, 68, 128), { f: -96, c: 32, w: 'PIEDRA', l: 120 });
    const cad = M.sec('cadenas', [[3136, 2976], [3216, 2896], [4128, 2896], [4192, 2960], [4192, 3600], [4128, 3664], [3136, 3664]], { f: -96, c: 112, ft: 'LAJA', w: 'LADRILLO_H', l: 84 });
    igual(cad, 'cad_l0', rect(3488, 2928, 128, 128), { l: 160, fx: 'parpadeo' }); igual(cad, 'cad_l1', rect(4000, 2912, 160, 160), { l: 160 }); igual(cad, 'cad_l2', rect(3744, 3392, 128, 128), { l: 148 });
    igual(cad, 'canal', [[3264, 3200], [3936, 3200], [4000, 3264], [3936, 3328], [3264, 3328]], { f: -112, ft: 'MELAZA_F', liq: true, wl: 'PIEDRA', l: 92 });
    igual(cad, 'tablon1', rect(3520, 3200, 64, 128), { ft: 'TABLON' });
    // tarima de los capataces, con subida en las dos puntas
    M.escalera('ta', 3168, 3568, 'e', 3, { ancho: 96, z0: -96, c: 112, ft: 'TABLON', w: 'LADRILLO_H', wl: 'ESCALON_M', l: 100 });
    M.sec('tarima_c', rect(3264, 3568, 640, 96), { f: -32, c: 112, ft: 'TABLON', w: 'LADRILLO_H', wl: 'TABLAS', l: 116 });
    M.escalera('tb', 3904, 3568, 'e', 3, { ancho: 96, dz: -16, z0: -32, c: 112, ft: 'TABLON', w: 'LADRILLO_H', wl: 'ESCALON_M', l: 100 });
    for (const x of [3424, 3680, 3936]) for (const y of [3104, 3440]) columna(rect(x - 32, y - 32, 64, 64), 'PIEDRA');
    for (const y of [3104, 3440]) for (const x of [3456, 3712]) M.linea([x, y], [x + 192, y], { tex: 'CADENAS_M', z: 80, alto: 128, pasa: true, bala: false });
    // rincón 2: hueco alto detrás de las cadenas de la tarima
    M.sec('boca_g', rect(3520, 3664, 64, 16), { f: 16, c: 88, w: 'LADRILLO_H', wl: 'LADRILLO_H' });
    M.sec('ganchos', rect(3456, 3680, 192, 128), { f: 16, c: 112, ft: 'TABLON', w: 'HIERRO', l: 120, secreto: true });
    M.linea([3520, 3664], [3584, 3664], { tex: 'CADENAS_M', z: 0, alto: 72, pasa: true, bala: false });
    // bajada larga a las celdas: 18 escalones con el techo que acompaña
    for (let i = 0; i < 18; i++) M.sec('bajac' + i, rect(3968, 2864 - 32 * i, 128, 32), { f: -112 - 16 * i, c: 48 - 16 * i, ft: 'LAJA', w: 'LADRILLO_H', wl: 'ESCALON_P', l: i === 8 || i === 9 ? 148 : 80 });

    // =====================================================================
    // 4. las celdas (sudeste, z -384)
    // =====================================================================
    const CEL = { f: -384, c: -144, ft: 'LAJA', w: 'PIEDRA', l: 88 };
    const cel = M.sec('celdas', rect(3232, 2208, 704, 432), CEL);
    igual(cel, 'cel_l0', rect(3440, 2224, 160, 112), { l: 168 }); igual(cel, 'cel_l1', rect(3264, 2352, 112, 144), { l: 144 });
    igual(cel, 'desague', rect(3296, 2424, 608, 32), { f: -392, ft: 'REJILLA', wl: 'HIERRO', l: 80 });
    M.sec('pie_cel', rect(3936, 2208, 160, 112), { ...CEL, c: -208, l: 132 });
    M.sec('alta_cel', rect(3936, 2512, 32, 96), { ...CEL, f: -272, l: 120 });
    // la ronda: pasarela de los carceleros, con escalera en la punta oeste
    M.puente('ronda', rect(3424, 2512, 512, 96), { alto: -272, grosor: 8, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO', l: 96 });
    M.linea([3424, 2512], [3936, 2512], { tex: 'BARANDA', z: 112, alto: 48, bala: false });
    M.escalera('subec', 3424, 2512, 'o', 6, { ...CEL, ancho: 96, dz: -16, z0: -272, wl: 'ESCALON_P', l: 104 });
    // lado: 1 celdas del norte, -1 celdas del sur
    const celda = (id, x, lado, p = {}) => { const y = lado > 0 ? 2640 : 2208, r = (a, h) => lado > 0 ? y + a : y - a - h, P = { f: -384, c: -256, ft: 'LAJA', w: 'PIEDRA', l: 88 };
      M.sec(id, rect(x, r(24, 144), 160, 144), { ...P, l: 72, ...p });
      M.sec(id + 'm', rect(x + 16, r(0, 8), 128, 8), P);
      M.sec(id + 'v', rect(x + 80, r(8, 16), 64, 16), P); M.linea([x + 80, r(16, 0)], [x + 144, r(16, 0)], { tex: 'REJA', alto: 128, bala: false });
      M.puerta(id + 'p', rect(x + 16, r(8, 16), 64, 16), { f: -384, ft: 'LAJA', tex: 'REJA', modo: 'accion', espera: 0, tag: 'rejas' }); };
    celda('cn1', 3440, 1); celda('cn2', 3632, 1); celda('cs1', 3248, -1); celda('cs2', 3440, -1, { l: 184 }); celda('cs3', 3632, -1);
    M.sec('boquete', [[3600, 2072], [3632, 2064], [3632, 2136], [3600, 2128]], { f: -384, c: -304, ft: 'TIERRA', l: 100 });
    for (const [x, y] of [[3376, 2288], [3680, 2352], [3824, 2288]]) columna(rect(x, y, 48, 48), 'PIEDRA');
    M.sec('cepo', rect(3504, 2368, 96, 40), { ...CEL, f: -336, ft: 'TABLON', wl: 'TABLAS' });
    // cuarto de guardia: el escritorio donde se lleva la planilla
    const gua = M.sec('guardia', [[2944, 2304], [2976, 2272], [3200, 2272], [3200, 2640], [2944, 2640]], { f: -384, c: -240, ft: 'TABLON', w: 'TABLAS', l: 108 });
    igual(gua, 'guardia_l', M.ngon(3072, 2368, 80, 8, 22.5), { l: 176 });
    M.sec('vano_g', rect(3200, 2368, 32, 128), { ...CEL, c: -256 });
    M.sec('atajo_v', rect(2944, 2640, 128, 8), { f: -384, c: -256, w: 'PIEDRA' });
    M.puerta('atajo', rect(2944, 2648, 128, 24), { f: -384, tex: 'PUERTA_H', modo: 'accion', espera: 0 });

    // =====================================================================
    // 5. el horno viejo (oeste, z -352)
    // =====================================================================
    const HOR = { f: -352, c: 64, ft: 'CENIZA', w: 'LADRILLO_H', l: 88 };
    const hor = M.sec('horno', [[1088, 2784], [1216, 2656], [1856, 2656], [1984, 2784], [1984, 3424], [1856, 3552], [1216, 3552], [1088, 3424]], HOR);
    igual(hor, 'horno_m', M.ngon(1536, 3104, 272, 8, 22.5), { l: 132, fx: 'fuego' });
    M.sec('tunel_h1', rect(1856, 2608, 96, 128), { f: -368, c: -240, l: 84 });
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
    const ant = M.sec('antesala', [[2384, 2112], [2464, 2032], [2656, 2032], [2736, 2112], [2736, 2380], [2656, 2460], [2464, 2460], [2384, 2380]], { f: -416, c: -240, w: 'PIEDRA', l: 116 });
    igual(ant, 'antesala_l', M.ngon(2560, 2256, 104, 12), { l: 184, fx: 'fuego' });
    for (const [id, x] of [['al_o', 2336], ['al_e', 2736]]) M.sec(id, rect(x, 2176, 48, 160), { f: -408, c: -304, ft: 'TABLON', w: 'TABLAS', l: 148 });

    // =====================================================================
    // 7. la guarida
    // =====================================================================
    const G = [2560, 1024], RG = 960, FG = -448;
    const gui = M.sec('guarida', rueda(G, RG), { f: FG, c: -16, l: 92 });
    igual(gui, 'guarida1', rueda(G, 736), { c: 48, l: 108 });
    igual(gui, 'guarida2', rueda(G, 336), { c: 112, ft: 'LAJA', l: 136 });
    // melaza contra la pared: baja 16 y quema
    for (const [id, a, b] of [['mel_a', 37.5, 67.5], ['mel_b', 157.5, 202.5], ['mel_c', 292.5, 322.5]]) igual(gui, id, gajo(G, 832, RG, a, b), { f: FG - 16, ft: 'MELAZA', liq: true, dmg: 8, wl: 'ROCA', l: 120 });
    // cuatro repisas con munición: ahí no llega la onda del piso
    for (const [id, a, b] of [['rep_e', -7.5, 22.5], ['rep_no', 112.5, 142.5], ['rep_so', 217.5, 247.5], ['rep_se', 322.5, 337.5]]) igual(gui, id, gajo(G, 832, RG, a, b), { f: FG + 40, ft: 'LOSA', wl: 'PIEDRA', l: 160 });
    for (let i = 0; i < 6; i++) columna(M.ngon(...pt(G, 520, 30 + 60 * i), 72, 8, 22.5), i % 2 ? 'RAICES' : 'ROCA');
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

    poblar({ M, dif, pon, pt, POZO, G, FP, FG });
  }
});

// enemigos, botín, luces y escenografía. Va aparte para que el plano se lea de corrido
function poblar({ M, dif, pon, pt, POZO, G, FP, FG }) {
  M.inicio(720, 4272, 0);
  M.cosa('ficha_verdin', 3520, 2088);
  M.palanca('saca_atajo', 2944, 2464, 0, { accion: [['abrir', 'atajo', 'queda'], ['mensaje', 'Se abre el paso al fondo del pozo', 3]] });
  M.palanca('rejas', 1088, 3136, 0, { accion: [['abrir', 'rejas', 'queda'], ['mensaje', 'Lejos, abajo, se levantan las rejas', 4]] });
  M.zona([[2400, 1824], [2720, 1824], [2720, 1904], [2400, 1904]], { accion: [['cerrar', 'porton'], ['musica', 'jefe'], ['temblor', 1], ['mensaje', 'Algo tira de la cadena', 4], ['despertar', 'jefe']] });
  M.cosa('familiar', 2560, 1024, { ang: 90, grupo: 'jefe', emboscada: true });
  M.alMorir('jefe', [['musica', 'l5'], ['temblor', 1], ['abrir', 'salida', 'queda'], ['mensaje', 'Se abrió la piedra del fondo. Entra aire', 5]]);
  M.zona(M.rect(3440, -664, 144, 560), { accion: [['salir']] });
  M.cosa('fogon', 2656, 3808); M.cosa('fogon', 3104, 2576); M.cosa('fogon', 2560, 2256);
}
