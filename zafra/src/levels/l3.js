// ---------- nivel 3: Los tachos ----------
// La sala de cocimiento es el centro: una pileta de melaza en tres escalones que se desagota con tres válvulas.
//   válvula 1 (cristalizadores, oeste)  -> baja la tina A y hunde el cajón que tapa la escalera a la rotonda
//   válvula 2 (calderas, este)          -> baja la tina B, abre la compuerta 1 y trae al segundo calderero (al caer, abre el foso)
//   válvula 3 (tableros, norte)         -> baja la tina C, abre la compuerta 2 y la boca de salida
// Alturas de la sala: 0 el piso, 128 pasarelas y balcones, 448 el techo.
NIVEL({
  id: 'l3', nombre: 'Los tachos', lugar: 'Cocimiento y calderas · 00:30', cielo: 'CIELO_HUMO', musica: 'l3', portada: [],
  vistas: [[2560, 1580, 178, 1.2, -0.12, 0.16], [3330, 3290, 62, 0.92, 0.12, 0.14]],
  antes: [
    'Detrás del trapiche está el cocimiento: seis tachos de cobre y una pileta de melaza que hierve desde junio.',
    'Tres válvulas la desagotan. En la cuadrilla contaban que el fondo tiene una boca, y que por ahí sacan a los que el patrón anota aparte.',
    'En la chapa de la entrada encontrás la tiza de tu gente: cinco palitos, y al lado otros cinco. Rosa cuenta siempre dos veces. El último todavía mancha los dedos.',
  ],
  crear(M, dif) {
    // ================= herramientas de dibujo =================
    const R = (x, y, w, h) => M.rect(x, y, w, h), GR = Math.PI / 180;
    // columna redonda con su propia chapa
    const columna = (x, y, r, tex, n = 12, giro = 0) => { const p = M.ngon(x, y, r, n, giro); M.hueco(p); p.forEach((a, i) => M.pared(a, p[(i + 1) % n], { tex })); };
    // baranda de media altura: deja pasar los tiros
    const baranda = (x1, y1, x2, y2, z = 0) => M.linea([x1, y1], [x2, y2], { tex: 'BARANDA', alto: 64, z, bala: false });
    // arco de circunferencia con los mismos vértices que M.ngon(cx, cy, r, 16)
    const arco = (cx, cy, r, a0, a1) => { const n = Math.round(Math.abs(a1 - a0) / 22.5), q = []; for (let i = 0; i <= n; i++) { const a = (a0 + (a1 - a0) * i / n) * GR; q.push([Math.round(cx + Math.cos(a) * r), Math.round(cy + Math.sin(a) * r)]); } return q; };
    // cuadrilátero que sale hacia afuera desde el lado i de un polígono antihorario, entre las distancias d0 y d1
    const saliente = (p, i, d0, d1) => { const a = p[i], b = p[(i + 1) % p.length], l = Math.hypot(b[0] - a[0], b[1] - a[1]), nx = (b[1] - a[1]) / l, ny = (a[0] - b[0]) / l, s = (q, d) => [q[0] + nx * d, q[1] + ny * d]; return [s(a, d0), s(b, d0), s(b, d1), s(a, d1)]; };

    // puerta metida en el grueso de una pared. La hoja mide 16 y su centro cae en el centro de una celda de 32; `o` corre la hoja una celda.
    // Las celdas de los dos lados tienen que estar libres de losas o los enemigos no la cruzan.
    const vano = (id, x, y, w, h, p = {}, q = {}, o = 0) => { const f = p.f ?? 0; M.sec('u' + id, R(x, y, w, h), { f, c: f + 128, l: 130, ...q }); M.puerta(id, w > h ? R(x, y + o + 8, w, 16) : R(x + o + 8, y, 16, h), p); };

    M.base({ f: 0, c: 160, ft: 'LAJA', ct: 'TECHO_V', w: 'LADRILLO_H', l: 112 });

    // ================= 1. llegada: galería alta alrededor del pozo de tambores =================
    const alta = { f: 128, c: 288, ft: 'TABLON', ct: 'TECHO_C', w: 'CHAPA', wl: 'LADRILLO_H', l: 144 }, pozo = { f: 16, c: 288, ft: 'CEMENTO', ct: 'TECHO_C', w: 'LADRILLO_H', l: 136 };
    M.sec('llegada', [[1536, 608], [2432, 608], [2432, 800], [1760, 800], [1760, 1088], [2720, 1088], [2720, 1248], [1536, 1248]], alta);
    M.sec('pozo', R(1760, 800, 544, 288), pozo);
    M.escalera('ep', 2176, 896, 'n', 6, { ...pozo, ancho: 128, z0: 16, ft: 'ESCALON_P' });
    M.sec('deposito', R(1856, 656, 288, 144), { ...pozo, l: 88 });
    M.puente('piso_dep', R(1856, 656, 288, 144), { alto: 128, grosor: 16, ft: 'TABLON', ct: 'TECHO_V', tex: 'TABLAS' });
    M.sec('antesala', R(2528, 1248, 192, 192), { f: 128, c: 256, l: 120 });
    vano('p_sala', 2560, 1440, 128, 64, { f: 128, tex: 'PUERTA_H' }, { l: 144 });

    // ================= 2. sala de cocimiento =================
    const TECHO = 448, sala = { f: 0, c: TECHO, ft: 'LAJA', ct: 'TECHO_V', w: 'LADRILLO_H', l: 138 };
    M.sec('sala', R(1760, 1504, 1728, 1600), sala);
    M.sec('borde', R(1952, 1728, 1344, 1184), { ...sala, l: 180 });
    // --- pileta: tres tinas que bajan de a escalón, separadas por diques
    const caldo = { f: -8, c: TECHO, ft: 'MELAZA', ct: 'TECHO_V', liq: true, dmg: 12, w: 'COBRE', wl: 'COBRE', l: 196, fx: 'pulso' };
    M.sec('tinaA', R(2016, 1792, 1216, 280), caldo);
    M.sec('tinaB', R(2016, 2184, 1216, 272), caldo);
    M.sec('tinaC', R(2176, 2568, 896, 280), caldo);
    const dique = { f: 24, c: TECHO, ft: 'CHAPA_P', ct: 'TECHO_V', wl: 'LADRILLO_H', w: 'LADRILLO_H', l: 144 };
    M.sec('dique1', R(2016, 2072, 1216, 112), dique);
    M.sec('dique2', R(2016, 2456, 1216, 112), dique);
    // rincones entre los tachos y los diques: macizos, para que en la tina vacía no quede un bolsillo donde trabarse
    for (const x of [2016, 3176]) for (const [y, f] of [[1792, 0], [2008, 24], [2184, 24], [2392, 24]]) M.sec('rincon', R(x, y, 56, 64), { ...dique, f });
    M.sec('comp1', R(2880, 2072, 128, 112), { ...dique, f: 88, wl: 'HIERRO_R' });
    M.sec('comp2', R(2240, 2456, 128, 112), { ...dique, f: 88, wl: 'HIERRO_R' });
    // cajón de hierro sobre la escalera que baja a la rotonda
    [0, 1, 2].forEach(i => M.sec('cajon' + i, R(2144, 1856 - i * 32, 128, 32), { ...caldo, f: 16, ft: 'CHAPA_P', liq: false, dmg: 0, wl: 'HIERRO', l: 120, fx: '', tag: '' }));
    // caño por debajo del andén sur: de la boca del cajón hacia el oeste
    const cano = [[2144, 1792], [2272, 1792], [2272, 1600], [1760, 1600], [1760, 1728], [2144, 1728]];
    M.sec('cano', cano, { ...sala, f: -88, w: 'CANOS', wl: 'CANOS', ft: 'CEMENTO', l: 104 });
    // boca de salida: pasa por debajo del andén norte y se destapa a medida que baja la melaza (arranca en -56: los enemigos necesitan 40 u libres para conocer el paso)
    M.sec('bocaC', R(2880, 2848, 128, 256), { ...caldo, f: -56, dmg: 0, l: 140, fx: '', tag: 'tinaC' });
    // --- seis tachos: tambor de cobre, melaza a la vista y campana hasta el techo
    const campanas = [], tacho = (x, y, o = {}) => { const d = M.ngon(x, y, 80, 16); M.sec('tacho', M.ngon(x, y, 104, 16), { ...sala, f: o.id ? 176 : 208, ft: 'COBRE', wl: 'COBRE', l: 156 }); M.sec('caldo_tacho', d, { ...caldo, f: 192, dmg: 14, l: 224, tag: '', ...o }); campanas.push(d); };
    for (const y of [1936, 2320, 2704]) { if (y < 2704) tacho(2016, y); tacho(3232, y); }
    tacho(2016, 2704, { id: 'tacho_seco', f: 128, ft: 'COBRE', liq: false, dmg: 0, fx: '', l: 84, secreto: true });
    M.sec('labio', R(1888, 2672, 80, 64), { ...sala, f: 176, ft: 'COBRE', wl: 'COBRE', l: 150 });
    // --- escaleras y montacargas a las pasarelas
    M.escalera('eb', 2880, 1504, 'e', 7, { ...sala, ancho: 96, z0: 128, dz: -16, ft: 'ESCALON_P' });
    M.escalera('so', 1760, 1824, 'n', 7, { ...sala, ancho: 80, z0: 0, ft: 'ESCALON_P' });
    M.montacargas('ele_sala', R(3400, 1952, 88, 128), { ...sala, abajo: 0, arriba: 128, l: 140 });
    // --- losas: fondos de las tinas, tapas de los caños y pasarelas
    const fondo = { ft: 'MELAZA_F', tex: 'COBRE', ct: 'COBRE' };
    M.puente('fondoA', [[2016, 1792], [2144, 1792], [2144, 1888], [2272, 1888], [2272, 1792], [3232, 1792], ...arco(3232, 1936, 104, 270, 90), [3232, 2072], [2016, 2072], ...arco(2016, 1936, 104, 90, -90)], { ...fondo, alto: -40, grosor: 160 });
    M.puente('fondoB', [[2016, 2184], [3232, 2184], ...arco(3232, 2320, 104, 270, 90), [3232, 2456], [2016, 2456], ...arco(2016, 2320, 104, 90, -90)], { ...fondo, alto: -104, grosor: 96 });
    M.puente('fondoC', [[2176, 2568], [3072, 2568], [3072, 2848], [3008, 2848], [3008, 3104], [2880, 3104], [2880, 2848], [2176, 2848]], { ...fondo, alto: -168, grosor: 32 });
    M.puente('pisada', R(2400, 1792, 480, 32), { alto: -24, grosor: 16, ft: 'CHAPA_P', tex: 'HIERRO' });
    [0, 1, 2].forEach(i => { M.puente('gradaB' + i, R(2880, 2184 + i * 32, 128, 32), { alto: -56 - i * 16, grosor: 48 - i * 16, ft: 'CHAPA_P', tex: 'HIERRO' }); M.puente('gradaC' + i, R(2240, 2568 + i * 32, 128, 32), { alto: -120 - i * 16, grosor: 48 - i * 16, ft: 'CHAPA_P', tex: 'HIERRO' }); });
    M.puente('tapa_cano', cano, { alto: 0, grosor: 8, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO' });
    M.puente('brocal_cano', R(2144, 1776, 128, 16), { alto: 64, grosor: 64, ft: 'HIERRO', tex: 'HIERRO_R' }); // tapa el borde: a la escalera se entra desde el fondo de la tina
    M.puente('tapa_boca', R(2880, 2848, 128, 256), { alto: 0, grosor: 8, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO_R' });
    M.puente('frente_boca', R(2880, 2848, 128, 8), { alto: 64, grosor: 64, ft: 'HIERRO', tex: 'HIERRO_R' });
    const pasarela = { alto: 128, grosor: 8, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO' };
    M.puente('mirador', R(2368, 1504, 512, 96), pasarela);
    M.puente('balO', R(1760, 2048, 128, 1056), pasarela);
    M.puente('balN', R(1888, 2976, 1472, 128), pasarela);
    M.puente('balE', R(3360, 2080, 128, 1024), pasarela);
    M.puente('pas1', R(1888, 2080, 1472, 96), pasarela);
    M.puente('pas2', R(1888, 2464, 1472, 96), pasarela);
    // chapones fijos sobre las compuertas: ahí la baranda se hundiría con ellas
    [[2880, 2080], [2880, 2168], [2240, 2464], [2240, 2552], [2880, 2976]].forEach(([x, y], i) => M.puente('chapon' + i, R(x, y, 128, 8), { alto: 192, grosor: 64, ft: 'HIERRO', tex: 'HIERRO_R' }));
    campanas.forEach((p, i) => M.puente('campana' + i, p, { alto: TECHO, grosor: TECHO - 288, ft: 'COBRE', ct: 'COBRE', tex: 'COBRE' }));
    // la tina A tiene una baranda baja, que se salta: avisa del borde y ataja las esquivadas
    const bajo_b = (x1, y1, x2, y2) => M.linea([x1, y1], [x2, y2], { tex: 'BARANDA', alto: 36, z: 0, bala: false });
    for (const [x1, x2] of [[2016, 2144], [2272, 2400], [2880, 3232]]) bajo_b(x1, 1792, x2, 1792);
    for (const [x1, x2] of [[2016, 2880], [3008, 3232]]) bajo_b(x1, 2072, x2, 2072);
    for (const x of [2016, 3232]) { bajo_b(x, 1792, x, 1832); bajo_b(x, 2040, x, 2072); }
    // --- barandas. Las tinas B y C son hondas hasta que se vacían: se entra solo por las compuertas
    for (const x of [2016, 3232]) { baranda(x, 2184, x, 2216); baranda(x, 2424, x, 2456); }
    for (const [x1, x2] of [[2016, 2880], [3008, 3232]]) baranda(x1, 2184, x2, 2184);
    for (const [x1, x2] of [[2016, 2240], [2368, 3232]]) baranda(x1, 2456, x2, 2456);
    for (const [x1, x2] of [[2176, 2240], [2368, 3072]]) baranda(x1, 2568, x2, 2568);
    for (const [x1, x2] of [[2176, 2880], [3008, 3072]]) baranda(x1, 2848, x2, 2848);
    for (const x of [2176, 3072]) baranda(x, 2568, x, 2848);
    // pasarelas: z se mide desde el piso de abajo (0 en los andenes, 24 en los diques)
    const alta1 = (y, tramos) => tramos.forEach(([x1, x2]) => baranda(x1, y, x2, y, x1 >= 2016 && x2 <= 3232 ? 104 : 128));
    alta1(2176, [[1888, 2016], [2016, 2880], [3008, 3232], [3232, 3360]]);
    alta1(2080, [[1888, 2016], [2016, 2368], [2816, 2880], [3008, 3232], [3232, 3360]]);
    alta1(2464, [[1888, 2016], [2016, 2240], [2368, 3232], [3232, 3360]]);
    alta1(2560, [[1888, 2016], [2016, 2240], [2368, 3232], [3232, 3360]]);
    for (const [y1, y2] of [[2048, 2080], [2176, 2464], [2560, 2672], [2736, 2976]]) baranda(1888, y1, 1888, y2, 128);
    for (const [y1, y2] of [[2176, 2464], [2560, 2976]]) baranda(3360, y1, 3360, y2, 128);
    for (const [x1, x2] of [[1888, 2880], [3008, 3360]]) baranda(x1, 2976, x2, 2976, 128);
    for (const [x1, x2] of [[2368, 2560], [2688, 2880]]) baranda(x1, 1600, x2, 1600, 128);
    baranda(2368, 1504, 2368, 1600, 128); baranda(1840, 2048, 1888, 2048, 128); baranda(3360, 2080, 3400, 2080, 128);
    // el tacho seco se alcanza de un salto desde el balcón; del lado de la pileta tiene baranda
    { const p = M.ngon(2016, 2704, 104, 16); p.forEach((a, i) => { const b = p[(i + 1) % 16]; if (a[0] + b[0] > 4040) baranda(a[0], a[1], b[0], b[1]); }); }

    // ================= 3. cristalizadores (oeste): válvula 1 =================
    const cri = { f: -32, c: 288, ft: 'CEMENTO', ct: 'TECHO_V', w: 'LADRILLO', l: 142 };
    M.sec('cristal', R(352, 1888, 1376, 1056), cri);
    M.sec('abside', M.ngon(368, 2448, 176, 16), { ...cri, l: 140 });
    const batea = (x, y, w, h) => { M.sec('batea', R(x, y, w, h), { ...cri, f: 16, ft: 'HIERRO', wl: 'HIERRO', l: 116 }); M.sec('templa', R(x + 16, y + 16, w - 32, h - 32), { ...cri, f: 0, ft: 'MELAZA_F', liq: true, wl: 'HIERRO', l: 124 }); };
    batea(544, 2048, 160, 736); batea(816, 2112, 160, 240); batea(816, 2544, 160, 240); batea(1088, 2048, 160, 304); batea(1088, 2544, 160, 240); batea(1360, 2048, 160, 304);
    M.sec('estrado', R(1568, 2496, 160, 448), { ...cri, f: 128, c: 256, ft: 'CHAPA_P', wl: 'HIERRO', l: 150 });
    M.escalera('en', 512, 2816, 'e', 9, { ...cri, ancho: 128, z0: -32, ft: 'ESCALON_P' });
    M.montacargas('ele_cri', R(256, 2400, 96, 96), { ...cri, abajo: -32, arriba: 128, l: 140 });
    M.sec('escalon_o', R(1696, 2240, 32, 160), { ...cri, f: -16, ft: 'ESCALON_P', l: 128 });
    M.sec('arco_o', R(1728, 2240, 32, 160), { f: 0, c: 112, l: 128 });
    M.sec('ventana_o', R(1728, 2528, 32, 192), { ...cri, f: 176, c: 256, l: 150 });
    M.linea([1744, 2528], [1744, 2720], { tex: 'REJA', alto: 80, bala: false });
    M.hueco(R(1696, 2784, 32, 160));
    vano('p_balO', 1696, 2816, 64, 112, { f: 128, tex: 'PUERTA_H', modo: 'accion', espera: 0 });
    M.sec('repisa', R(832, 1888, 256, 96), { ...cri, f: 80, ft: 'TABLON', wl: 'MADERA', l: 168 });
    M.puente('gal_cri', R(800, 2816, 768, 128), pasarela);
    M.puente('pas_cri', R(352, 2400, 1376, 96), pasarela);

    // canal de trasiego: melaza hirviendo en zigzag hasta la sala de purga. Con botas es un paseo; sin botas, media vida
    const can = { f: -48, c: 56, ft: 'MELAZA', ct: 'HIERRO', liq: true, dmg: 16, w: 'CANOS', wl: 'COBRE', l: 170, fx: 'pulso' };
    [[1088, 1616, 96, 272], [1184, 1616, 128, 96], [1216, 1712, 96, 144], [1312, 1760, 128, 96], [1344, 1520, 96, 240], [1440, 1520, 96, 96]].forEach(q => M.sec('canal', R(...q), can));
    M.linea([1088, 1888], [1184, 1888], { tex: 'BARANDA', alto: 36, bala: false });
    M.sec('trasiego_b', R(1440, 1784, 16, 64), { f: -24, c: 40, w: 'CANOS', wl: 'COBRE', l: 90 });
    M.sec('trasiego', R(1456, 1776, 240, 80), { f: -24, c: 72, w: 'COBRE', ft: 'CHAPA_P', ct: 'TECHO_H', l: 84, secreto: true });

    // ================= 4. rotonda: la base de la chimenea =================
    const ROT = M.ngon(960, 1088, 512, 24, 7.5), rot = { f: -88, c: 296, ft: 'CENIZA', ct: 'TECHO_H', w: 'LADRILLO_H', l: 128 };
    M.sec('rotonda', ROT, rot);
    M.sec('ruedo', M.ngon(960, 1088, 216, 16), { ...rot, l: 168, fx: 'fuego' });
    M.sec('brocal', M.ngon(960, 1088, 128, 16), { ...rot, f: -64, ft: 'LAJA', wl: 'PIEDRA', l: 190, fx: 'fuego' });
    M.sec('brasero', M.ngon(960, 1088, 104, 16), { ...rot, f: -72, c: 1024, ct: 'CIELO', muro: 800, ft: 'BRASAS', liq: true, dmg: 10, l: 224, fx: 'fuego' });
    for (const [a, b] of [[1, 1], [-1, 1], [-1, -1], [1, -1]]) columna(960 + a * 240, 1088 + b * 240, 64, 'HIERRO', 12, 15);
    [9, 11, 13, 17].forEach(i => M.sec('fogata' + i, saliente(ROT, i, 0, i === 17 ? 36 : 24), { ...rot, f: -56, c: 8, w: 'HORNO', l: 230, fx: 'fuego' }));
    // entrada por el este: caño, sala de purga, puerta y un codo que pasa por debajo de la galería de la llegada
    const bajo = { ...rot, c: 40, ft: 'CEMENTO', w: 'CANOS', l: 104 };
    M.sec('purga', R(1536, 1312, 192, 448), bajo);
    M.sec('escalon_can', R(1536, 1520, 40, 96), { ...bajo, f: -68, ft: 'ESCALON_P', l: 130 });
    M.sec('cano2', R(1728, 1600, 32, 128), { ...bajo, c: 24 });
    vano('p_rot', 1568, 1280, 128, 32, { f: -88, tex: 'PUERTA_H', espera: 5 }, { l: 112 });
    M.sec('codo', R(1568, 1248, 128, 32), bajo);
    M.sec('codo_g', R(1568, 1024, 128, 224), { ...alta, f: -88, w: 'CANOS' });
    M.sec('mirilla', R(1468, 1024, 100, 128), { ...alta, f: -88, c: 256, w: 'LADRILLO_H', l: 110 });
    M.puente('piso_g', R(1568, 1024, 128, 224), { alto: 128, grosor: 88, ft: 'TABLON', ct: 'TECHO_H', tex: 'LADRILLO_H' });
    M.puente('piso_m', R(1468, 1024, 100, 128), { alto: 128, grosor: 88, ft: 'TABLON', ct: 'TECHO_H', tex: 'LADRILLO_H' });
    M.linea([1500, 1024], [1500, 1152], { tex: 'REJA', alto: 128, z: 216, ve: false });
    // salida al norte: sube a la repisa de los cristalizadores, sin vuelta
    M.sec('umbral_n', R(896, 1596, 128, 4), { ...bajo, w: 'LADRILLO_H' });
    vano('p_rotN', 896, 1600, 128, 32, { f: -88, tex: 'PUERTA_H', modo: 'accion', espera: 0 });
    M.sec('subida', R(896, 1632, 128, 64), { ...rot, c: 208, l: 110 });
    M.escalera('es', 896, 1696, 'n', 6, { ...rot, c: 208, ancho: 128, z0: -88, dz: 24, ft: 'ESCALON_P', l: 116 });

    // ================= 5. calderas (este): válvula 2 =================
    const cal = { f: 0, c: 352, ft: 'LAJA', ct: 'TECHO_C', w: 'LADRILLO_H', l: 152 };
    M.sec('calderas', R(3552, 1504, 1216, 1504), cal);
    vano('p_cobre', 3488, 1600, 64, 128, { tex: 'PUERTA_COBRE', llave: 'cobre', espera: 0 });
    [1888, 2272, 2656].forEach(y => columna(3784, y, 32, 'HIERRO', 10));
    [1840, 2176, 2512].forEach(y => columna(4212, y, 32, 'HIERRO', 10));
    // cinta de bagazo sobre la pared oeste y tarima de la válvula
    M.sec('cinta', R(3552, 1856, 128, 1024), { ...cal, f: 128, ft: 'CINTA', wl: 'CANOS', sy: -150, l: 120 });
    M.sec('tarima', R(3552, 2880, 192, 128), { ...cal, f: 128, ft: 'CHAPA_P', wl: 'HIERRO', l: 160 });
    M.escalera('ev', 3968, 2880, 'o', 7, { ...cal, ancho: 128, z0: 0, ft: 'ESCALON_P' });
    M.sec('ventana_e', R(3488, 2560, 64, 224), { ...cal, f: 176, c: 272, l: 140 });
    M.linea([3520, 2560], [3520, 2784], { tex: 'REJA', alto: 96, bala: false });
    vano('p_balE', 3488, 2880, 64, 96, { f: 128, tex: 'PUERTA_H', modo: 'accion', espera: 0 }, {}, 32);
    // foso de cenizas
    const cen = { ...cal, f: -112, ft: 'CENIZA', wl: 'LADRILLO_H', l: 112 };
    M.sec('foso', R(3872, 1504, 224, 1056), cen);
    M.sec('brasas', R(3952, 1664, 64, 832), { ...cen, f: -120, ft: 'BRASAS', liq: true, dmg: 10, l: 216, fx: 'fuego' });
    M.escalera('ef', 3872, 2560, 'n', 6, { ...cen, ancho: 224, z0: -112, ft: 'ESCALON_P' });
    // baranda baja en los dos bordes del foso, con lugar para los cruces
    for (const x of [3872, 4096]) for (const [y1, y2] of [[1504, 1728], [1824, 2080], [2176, 2432], [2528, 2560]]) M.linea([x, y1], [x, y2], { tex: 'BARANDA', alto: 36, bala: false });
    // cuatro calderas: bocas de horno al frente y techo transitable
    const CALD = [1568, 1888, 2208, 2528];
    CALD.forEach((y, i) => { M.sec('reflejo', R(4272, y, 80, 224), { ...cal, l: i === 2 ? 84 : 196, fx: i === 2 ? '' : 'fuego' }); M.sec('caldera', R(4352, y, 224, 224), { ...cal, f: 160, ft: 'CHAPA_P', l: 116 }); for (const [a, b] of [[[4352, y], [4352, y + 224]], [[4576, y], [4576, y + 224]], [[4352, y], [4576, y]], [[4352, y + 224], [4576, y + 224]]]) M.pared(a, b, { tex: 'HIERRO' }); });
    CALD.forEach((y, i) => { if (i === 2) { M.sec('boca_apagada', R(4352, y + 80, 64, 64), { ...cal, f: 16, ft: 'CENIZA', w: 'LADRILLO_H', l: 64 }); M.sec('caldera_fria', R(4416, y + 32, 128, 160), { ...cal, f: 32, ft: 'CENIZA', l: 72, secreto: true }); M.puente('techo_f1', R(4352, y + 80, 64, 64), { alto: 160, grosor: 64, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO' }); M.puente('techo_f2', R(4416, y + 32, 128, 160), { alto: 160, grosor: 24, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO' }); } else { M.sec('boca_horno', R(4352, y + 16, 16, 192), { ...cal, f: 32, wl: i & 1 ? 'HORNO2' : 'HORNO', l: 236, fx: 'fuego' }); M.puente('frente' + i, R(4352, y + 16, 16, 192), { alto: 160, grosor: 64, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO' }); } });
    M.escalera('et', 4352, 3008, 's', 9, { ...cal, ancho: 128, huella: 28, z0: 0, ft: 'ESCALON_P' });
    M.montacargas('ele_cal', R(4576, 1600, 96, 96), { ...cal, abajo: 0, arriba: 160, l: 130 });
    [1728, 2080, 2432].forEach((y, i) => M.puente('cruce' + i, R(3872, y, 224, 96), { ...pasarela, alto: 0 }));
    [1792, 2112, 2432].forEach((y, i) => M.puente('tablon' + i, R(4416, y, 96, 96), { ...pasarela, alto: 160 }));

    // ================= 6. cenicero (sur): ficha de verdín =================
    const pat = { f: -112, c: 512, ct: 'CIELO', muro: 112, ft: 'CENIZA', w: 'PIEDRA', l: 132 };
    M.sec('cenicero', [[3616, 736], [3776, 672], [4416, 672], [4576, 832], [4576, 1152], [4416, 1344], [4160, 1376], [3616, 1376]], pat);
    const loma = (x, y, rs) => rs.forEach((r, i) => M.sec('loma', M.ngon(x, y, r, 14, i * 9), { ...pat, f: -96 + i * 16, wl: 'CENIZA', l: 100 + i * 12 }));
    loma(4320, 1040, [208, 164, 124, 84]); loma(3904, 880, [168, 120, 76]);
    M.sec('rescoldo', M.ngon(4112, 1184, 72, 10), { ...pat, f: -120, ft: 'BRASAS', liq: true, dmg: 10, l: 210, fx: 'fuego' });
    M.sec('rescoldo2', M.ngon(3712, 1040, 56, 10), { ...pat, f: -120, ft: 'BRASAS', liq: true, dmg: 10, l: 210, fx: 'fuego' });
    M.sec('vagoneta', R(4176, 720, 192, 64), { ...pat, f: -56, ft: 'CHAPA_P', wl: 'HIERRO', l: 110 });
    M.sec('nicho_boca', R(3936, 640, 96, 32), { ...pat, ct: 'TECHO_H', f: -64, c: 32, muro: 0, l: 96 });
    M.sec('nicho', R(3904, 512, 160, 128), { ...pat, ct: 'TECHO_H', f: -64, c: 48, muro: 0, l: 88, secreto: true });
    M.sec('boca_cen', R(3872, 1376, 224, 128), { ...cen, c: 0, l: 120 });
    M.puerta('p_foso', R(3872, 1416, 224, 16), { f: -112, tex: 'PORTON', modo: 'accion', espera: 0 });
    M.montacargas('ele_cen', R(3616, 1248, 128, 128), { ...pat, abajo: -112, arriba: 0, l: 130 });
    M.sec('pasaje', [[3360, 1248], [3616, 1248], [3616, 1376], [3488, 1376], [3488, 1472], [3360, 1472]], { c: 128, l: 116 });
    vano('p_cen', 3360, 1472, 128, 32, { tex: 'PUERTA_H', modo: 'accion', espera: 0 });

    // ================= 7. tableros (norte): válvula 3 =================
    const tab = { f: 128, c: 256, ft: 'BALDOSA', ct: 'TECHO_P', w: 'AZULEJO', l: 132 };
    M.sec('tableros', [[2176, 3168], [2816, 3168], [2816, 3552], [2688, 3680], [2304, 3680], [2176, 3552]], tab);
    M.sec('consola', R(2400, 3392, 192, 48), { ...tab, f: 176, ft: 'CHAPA_P', wl: 'TABLERO', l: 150 });
    for (const [a, b] of [[[2304, 3680], [2688, 3680]], [[2176, 3552], [2304, 3680]], [[2688, 3680], [2816, 3552]]]) M.pared(a, b, { tex: 'TABLERO' });
    vano('p_verdin', 2656, 3104, 128, 64, { f: 128, tex: 'PUERTA_VERDIN', llave: 'verdin', espera: 0 }, { l: 150 }, 32);
    [2240, 2432].forEach(x => { M.sec('ventana_t', R(x, 3104, 128, 64), { ...tab, f: 176, l: 160 }); M.linea([x, 3136], [x + 128, 3136], { tex: 'REJA', alto: 80, bala: false }); });
    vano('p_tabO', 2144, 3376, 32, 128, { f: 128, tex: 'PUERTA_H', modo: 'accion', espera: 0 });
    M.escalera('eto', 2144, 3376, 'o', 7, { c: 256, ancho: 128, z0: 128, dz: -16, ft: 'ESCALON_P' });
    M.sec('bajada', R(1792, 3168, 128, 336), { c: 256, l: 104 });
    vano('p_no', 1792, 3104, 128, 64, { tex: 'PUERTA_H', modo: 'accion', espera: 0 }, { c: 120 }, 32);

    // ================= 8. boca de salida, túnel y playa de tanques =================
    const tun = { f: -168, c: -40, ft: 'CEMENTO', ct: 'TECHO_H', w: 'LADRILLO_H', l: 112 };
    M.sec('umb_b', R(2880, 3104, 128, 32), tun);
    vano('p_boca', 2880, 3136, 128, 32, { f: -168, tex: 'PUERTA_H', modo: 'accion', espera: 0 });
    M.sec('tunel', R(2848, 3168, 192, 336), { ...tun, c: -24 });
    M.escalera('ey', 3040, 3312, 'e', 6, { ...tun, c: 120, ancho: 160, z0: -168, dz: 24, ft: 'ESCALON_P' });
    const playa = { f: 0, c: 512, ct: 'CIELO', muro: 208, ft: 'TIERRA', w: 'LADRILLO', l: 136 };
    M.sec('playa', [[3232, 3168], [4640, 3168], [4768, 3296], [4768, 4224], [4576, 4416], [3424, 4416], [3232, 4224]], playa);
    const tanque = (x, y, r) => { M.sec('base_tanque', M.ngon(x, y, r + 40, 16), { ...playa, f: 16, ft: 'CEMENTO', wl: 'LADRILLO_H', muro: 384, l: 112 }); };
    [[3712, 3712, 144], [4144, 4112, 144], [4144, 3400, 136]].forEach(([x, y, r]) => { tanque(x, y, r); columna(x, y, r, 'CHAPA', 16); });
    // el tercer tanque está vacío: la tapa quedó abierta contra la pared
    M.sec('tanque_vacio', M.ngon(4144, 3400, 112, 14), { ...playa, f: 16, c: 208, ct: 'TECHO_H', muro: 0, ft: 'MELAZA_F', w: 'HIERRO', l: 84, secreto: true });
    M.sec('tapa_tanque', R(4104, 3256, 80, 48), { ...playa, f: 16, c: 112, ct: 'HIERRO', muro: 0, w: 'HIERRO', l: 100 });
    // muelle de carga, caños caídos y un charco de vinaza fría
    const muelle = { ...playa, f: 96, ft: 'TABLON', wl: 'TABLAS', l: 116 };
    M.sec('muelle', [[4400, 4160], [4768, 4160], [4768, 4224], [4576, 4416], [4400, 4416]], muelle);
    M.escalera('em', 4400, 4224, 'o', 6, { ...playa, ancho: 128, z0: 0, ft: 'ESCALON_M' });
    M.sec('muelle_s', R(4512, 3232, 192, 224), { ...muelle, f: 48 });
    M.sec('cano_caido', R(3424, 4000, 224, 48), { ...playa, f: 56, ft: 'CHAPA_P', wl: 'CANOS' });
    M.sec('cano_caido', R(3904, 3696, 48, 208), { ...playa, f: 56, ft: 'CHAPA_P', wl: 'CANOS' });
    M.sec('cano_caido', R(4448, 3584, 48, 160), { ...playa, f: 56, ft: 'CHAPA_P', wl: 'CANOS' });
    M.sec('vinaza', M.ngon(3536, 4224, 104, 12), { ...playa, f: -8, ft: 'MELAZA_F', liq: true, l: 108 });
    M.puerta('p_salida', R(4768, 3712, 24, 128), { tex: 'PORTON', modo: 'accion', espera: 0 });
    M.sec('salida', R(4792, 3680, 160, 192), { c: 144, l: 200 });
    M.zona(R(4824, 3712, 128, 128), { accion: [['salir']] });

    // ================= válvulas y progresión =================
    // cada válvula deja su tina y las anteriores en el nivel final: el orden en que se usen no importa
    const vaciaA = [['piso', 'tinaA', -72, 40]], vaciaB = [...vaciaA, ['piso', 'tinaB', -136, 40], ['piso', 'comp1', -40, 60]], vaciaC = [...vaciaB, ['piso', 'tinaC', -200, 40], ['piso', 'comp2', -104, 60]];
    M.palanca('v1', 1728, 2768, 180, { tex: 'd_valvula', accion: [...vaciaA, ['piso', 'cajon0', -56, 40], ['piso', 'cajon1', -72, 40], ['piso', 'cajon2', -88, 40], ['abrir', 'p_balO', 'queda'], ['despertar', 'vuelta'], ['temblor', 0.6], ['mensaje', 'Baja la pileta: apareció una escalera al sur.', 4]] });
    M.palanca('v2', 3648, 3008, 270, { tex: 'd_valvula', accion: [...vaciaB, ['abrir', 'p_balE', 'queda'], ['temblor', 0.8], ['mensaje', 'Bajó la segunda tina. Alguien vino a ver.', 4], ['esperar', 0.8], ['despertar', 'cald2']] });
    M.palanca('v3', 2496, 3680, 270, { tex: 'd_valvula', accion: [...vaciaC, ['abrir', 'p_tabO', 'queda'], ['abrir', 'p_no', 'queda'], ['abrir', 'p_boca', 'queda'], ['temblor', 1], ['mensaje', 'La pileta quedó seca. Hay una boca en el fondo.', 4], ['despertar', 'seca']] });
    M.palanca('pal_cen', 3360, 1312, 0, { accion: [['abrir', 'p_cen', 'queda']] });

    // ================= enemigos =================
    // tanda(min, max, lista): cada renglón es [tipo, x, y, ángulo, extras]
    const tanda = (min, max, l) => l.forEach(([t, x, y, ang, o]) => M.cosa(t, x, y, { ang, min, max, ...o }));
    const TODAS = [0, 3], G = [1, 3], MA = [2, 3], CP = [3, 3], arriba = { z: 128 };
    M.inicio(2368, 704, 165);
    // 1. llegada: el pozo de tambores enseña la cadena desde arriba
    tanda(...TODAS, [['quemado', 1904, 1000, 0], ['quemado', 2032, 1040, 0], ['peon', 1824, 872, 0], ['peon', 1648, 1168, 0, arriba]]);
    tanda(...G, [['peon', 2032, 720, 90]]);
    tanda(...MA, [['quemado', 2112, 860, 0], ['capataz', 2620, 1168, 180]]);
    tanda(...CP, [['quemado', 1824, 1048, 0]]);
    // 2. sala: tirador y luz mala en las pasarelas, a la altura de los tachos; peones en los andenes
    tanda(...TODAS, [['peon', 2110, 1660, 0, { z: 0 }], ['peon', 3150, 1680, 180], ['capataz', 2560, 2512, 270, arriba], ['luzmala', 2200, 2512, 270, arriba], ['peon', 3420, 1860, 200], ['peon', 2600, 2128, 270]]);
    tanda(...MA, [['peon', 1824, 2560, 270, arriba], ['luzmala', 3060, 2128, 200, arriba]]);
    tanda(...CP, [['capataz', 2060, 3040, 300, arriba], ['peon', 3080, 2128, 220]]);
    // 3. cristalizadores
    tanda(...TODAS, [['peon', 1300, 2448, 0], ['peon', 760, 2300, 0], ['quemado', 1040, 2640, 0], ['capataz', 1240, 2880, 300, arriba], ['peon', 1000, 2448, 0, arriba]]);
    tanda(...G, [['peon', 1640, 2300, 180], ['quemado', 760, 2600, 0]]);
    tanda(...MA, [['peon', 1640, 2720, 180, arriba], ['cenizo', 1300, 1980, 90]]);
    tanda(...CP, [['capataz', 440, 2448, 0, arriba], ['quemado', 1040, 2200, 0]]);
    // la vuelta por la pasarela, después de la primera válvula
    const vuelta = { grupo: 'vuelta', aparece: true };
    tanda(...TODAS, [['quemado', 2300, 3040, 180, { ...vuelta, ...arriba }], ['luzmala', 3100, 2512, 180, { ...vuelta, ...arriba }]]);
    tanda(...G, [['peon', 2100, 2128, 180, { ...vuelta, ...arriba }], ['capataz', 3420, 2700, 200, { ...vuelta, ...arriba }]]);
    // 4. rotonda: el primer calderero, solo
    M.cosa('calderero', 760, 1088, { ang: 180, grupo: 'cald1', emboscada: true });
    tanda(...CP, [['luzmala', 960, 760, 90, { grupo: 'cald1' }]]);
    M.alMorir('cald1', [['despertar', 'premio1'], ['abrir', 'p_rotN', 'queda'], ['mensaje', 'Dejó su lanzamelaza y una ficha. Se abrió el norte.', 4]]);
    M.cosa('w_lanzamelaza', 960, 1424, { grupo: 'premio1', aparece: true }); M.cosa('ficha_cobre', 960, 1512, { grupo: 'premio1', aparece: true });
    // 2 bis. con la ficha en la mano, el mayordomo espera del otro lado de la sala
    M.zona(R(1760, 2176, 128, 928), { si: 'ficha:cobre', accion: [['mensaje', 'El mayordomo cuida la puerta de cobre.', 3], ['despertar', 'guardia']] });
    const guardia = { grupo: 'guardia', aparece: true };
    tanda(...TODAS, [['mayordomo', 3400, 1660, 180, guardia]]);
    tanda(...G, [['peon', 3180, 1660, 180, guardia]]);
    tanda(...MA, [['capataz', 3040, 2128, 200, { ...guardia, ...arriba }]]);
    tanda(...CP, [['luzmala', 2624, 1550, 180, { ...guardia, ...arriba }]]);
    // 5. calderas: la válvula trae al segundo calderero, que tira por encima del foso y guarda su portón
    tanda(...TODAS, [['calderero', 4200, 2020, 200, { grupo: 'cald2', aparece: true }], ['peon', 3760, 2400, 270], ['quemado', 4200, 2880, 230], ['peon', 4200, 1600, 180]]);
    
    tanda(...MA, [['capataz', 4460, 1680, 180, { z: 160 }], ['capataz', 4460, 2620, 200, { z: 160 }], ['quemado', 4680, 2900, 180]]);
    tanda(...CP, [['luzmala', 4680, 1900, 180]]);
    M.alMorir('cald2', [['abrir', 'p_foso', 'queda'], ['mensaje', 'Se abrió el foso. Algo sacude la ceniza.', 4], ['esperar', 1], ['despertar', 'foso']]);
    const foso = { grupo: 'foso', aparece: true }, boca = { grupo: 'boca', aparece: true };
    M.zona(R(3616, 672, 960, 700), { si: 'ficha:verdin', accion: [['mensaje', 'La ceniza se mueve en la boca del foso.', 3], ['despertar', 'boca']] });
    tanda(...TODAS, [['cenizo', 3904, 1640, 90, foso], ['cenizo', 3904, 1330, 90, boca]]);
    tanda(...G, [['cenizo', 4064, 1700, 90, foso], ['cenizo', 4064, 1330, 90, boca]]);
    tanda(...CP, [['cenizo', 4064, 1960, 90, foso]]);
    // 6. cenicero: la almamula entre lomas de ceniza
    tanda(...TODAS, [['almamula', 4120, 960, 110, { emboscada: true }], ['cenizo', 4460, 900, 160, { emboscada: true }], ['capataz', 4270, 752, 110]]);
    tanda(...G, [['cenizo', 3700, 820, 60, { emboscada: true }]]);
    // 7. tableros
    tanda(...TODAS, [['capataz', 2496, 3560, 270]]);
    tanda(...G, [['peon', 2300, 3420, 300], ['peon', 2640, 3560, 250], ['quemado', 1856, 3260, 90], ['luzmala', 2720, 3250, 230, { emboscada: true }]]);
    tanda(...MA, [['peon', 2720, 3500, 250]]);
    // 7 bis. con la pileta seca, lo último que queda en la sala
    const seca = { grupo: 'seca', aparece: true };
    tanda(...TODAS, [['luzmala', 2700, 2128, 90, { ...seca, ...arriba }], ['quemado', 2400, 2120, 90, seca]]);
    tanda(...G, [['luzmala', 2400, 2512, 60, { ...seca, ...arriba }], ['quemado', 2900, 2510, 90, seca], ['peon', 2750, 2510, 90, seca]]);
    tanda(...MA, [['capataz', 2560, 1550, 90, { ...seca, ...arriba }]]);
    tanda(...CP, [['luzmala', 3424, 2560, 180, { ...seca, ...arriba }]]);
    // 8. playa de tanques: el tercer calderero, con gente
    tanda(...TODAS, [['calderero', 4580, 3790, 190, { grupo: 'cald3', aparece: true }], ['peon', 3520, 3600, 180, { emboscada: true, grupo: 'playa' }], ['cenizo', 4000, 3800, 180, { emboscada: true, grupo: 'playa' }]]);
    tanda(...G, [['peon', 4330, 3560, 180, { grupo: 'playa' }], ['peon', 3420, 3860, 200], ['capataz', 4500, 4260, 210, { emboscada: true }], ['cenizo', 3800, 4200, 200, { emboscada: true, grupo: 'playa' }]]);
    tanda(...MA, [['capataz', 4610, 3340, 160], ['quemado', 3900, 3300, 180]]);
    tanda(...CP, [['luzmala', 4144, 3700, 200], ['quemado', 4600, 3560, 180], ['peon', 3600, 3300, 180]]);
    M.alMorir('playa', [['mensaje', 'Algo pesado se mueve cerca del portón.', 3], ['esperar', 0.5], ['despertar', 'cald3']]);
    M.alMorir('cald3', [['abrir', 'p_salida', 'queda'], ['mensaje', 'El portón del este cedió.', 4]]);

    // ================= botín =================
    const deja = l => l.forEach(([t, x, y, z]) => M.cosa(t, x, y, z === undefined ? {} : { z }));
    deja([
      ['tableta', 1648, 900], ['metralla', 2000, 700, 16], ['tableta', 1600, 760], ['tableta', 1600, 820], ['guarapo', 2240, 860],
      ['fogon', 3424, 1392], ['balas_c', 2660, 1300], ['locro', 2660, 1390],
      ['tableta', 2660, 3040, 128], ['tableta', 2780, 3040, 128], ['chapita', 1824, 1780], ['balas', 3080, 1764], ['balas', 1560, 2300], ['balas', 2640, 1764], ['locro', 3430, 2320],
      ['locro', 420, 2560], ['botas', 400, 2448, 128], ['balas', 640, 1960], ['chapita', 1600, 2880, 128], ['chapita', 1640, 2880, 128], ['chapita', 1680, 2880, 128], ['remaches', 1640, 2560], ['guarapo', 1640, 2620],
      ['fogon', 1640, 1420], ['guardamonte', 1632, 1190, -88], ['poncho', 1632, 1100, -88], ['balas_c', 1580, 1380], ['metralla', 1660, 1500], ['locro', 1600, 1680], ['metralla', 600, 960], ['locro', 1330, 1230], ['locro', 960, 660], ['metralla', 1320, 940],
      ['melaza', 960, 1936, 80],
      ['fogon', 3680, 1664], ['guardamonte', 3752, 1600], ['locro', 3720, 1580], ['remaches_c', 3760, 1730], ['guarapo', 4680, 2700], ['poncho', 3700, 2900, 128], ['guardamonte', 3712, 2970, 128], ['metralla', 4180, 2660], ['guarapo', 4464, 2640, 160], ['locro', 3700, 2940, 128],
      ['balas', 3700, 1200], ['guarapo', 4300, 752], ['locro', 3984, 1560], ['guardamonte', 3984, 1460], ['ficha_verdin', 4320, 1040],
      ['chapita', 2240, 3230], ['guarapo', 2750, 3300], ['fogon', 2976, 3392],
      ['balas', 3360, 3700], ['metralla', 3440, 3240], ['locro', 3290, 3400], ['poncho', 3920, 3960], ['guardamonte', 3300, 3460], ['locro', 4600, 3340], ['chapita', 4640, 4240], ['metralla', 3280, 3500],
      // rincones y vales
      ['vale', 2016, 2720], ['peto', 2016, 2690], ['vale', 4480, 2320], ['mate', 4480, 2280], ['vale', 3950, 560], ['yunta', 4020, 560],
      ['vale', 1660, 1816], ['zurron', 1580, 1816], ['vale', 4144, 3420],
    ]);

    // ================= escenografía y luces =================
    const pone = (t, l, o = {}) => l.forEach(([x, y, z]) => M.cosa(t, x, y, z === undefined ? { ...o } : { ...o, z }));
    pone('tambor', [
      [1960, 960], [1990, 930], [1930, 926], [1880, 944], [2090, 1010], [2110, 980], // pozo
      [3310, 1540], [3342, 1536], [3326, 1568], [1790, 3060, 0], [1822, 3064, 0], [1786, 2700, 0], // sala
      [1040, 2690], [1024, 2716], [1040, 2150], [736, 2670], // cristalizadores
      [4150, 2700], [4180, 2716], [4150, 2732], [3712, 2680], [3712, 2712], // calderas
      [3684, 752], [3660, 780], [3560, 3560], [3590, 3540], [4390, 3470], [4360, 3450], [3950, 4260], [3980, 4280], // cenicero y playa
    ]);
    pone('farol_colg', [[1648, 944], [2100, 1168], [2360, 700], [2624, 1168], [2624, 1344], [1632, 1130, -88], [1500, 1850], [2496, 3330], [2240, 3500], [2752, 3500], [1856, 3260], [1632, 1500], [960, 1650]]);
    pone('farol_pie', [[1780, 2200, 0], [1780, 2440, 0], [3470, 2140, 0], [3470, 2900, 0], [3464, 1560], [3570, 1540], [4250, 2980], [4744, 1540], [4744, 2980], [1700, 2200], [380, 1910], [3376, 1264], [1580, 1330]]);
    pone('poste_luz', [[2470, 1756], [2960, 1756], [2110, 2900], [3130, 2900], [1304, 2200], [760, 2560], [3790, 1210], [4430, 760], [3300, 3300], [3400, 3900], [4000, 3580], [4720, 3640], [4720, 3910], [4040, 4340]]);
    pone('antorcha', [[1160, 1160], [1160, 1016], [760, 1160 + 96], [760, 1016 - 96]]);
    pone('bolsas', [[1700, 640], [1740, 644], [2420, 1120], [2460, 1124], [1560, 1220], [1604, 1224], [430, 1920], [480, 1914], [4600, 3260, 48], [4650, 3264, 48], [4540, 4380, 96], [4500, 4384, 96], [3380, 4100], [3380, 4060]]);
    pone('barril', [[1556, 630], [1588, 628], [1880, 676, 16], [1910, 676, 16], [1690, 1916], [3260, 3560], [3262, 3594], [4700, 4180, 96]]);
    pone('atado', [[3704, 2100], [3704, 2480], [4740, 2300], [2110, 676, 16]]);
    pone('tacho', [[240, 2364], [1310, 800], [1780, 1530, 0], [4744, 1800]]);
    pone('valvula', [[1880, 1530, 0], [3466, 3070, 0], [560, 1912], [4744, 2100], [3000, 3490], [1560, 1740]]);
    pone('carro', [[4712, 2560], [3420, 3500], [3780, 740], [4300, 4310]], { ang: 90 });
    pone('huesos', [[960, 640], [820, 720], [1160, 1420], [4110, 900], [3960, 860], [4000, 600], [2016, 2660], [4144, 3360]]);
    pone('escritorio', [[2230, 3220]], { ang: 90 }); pone('silla', [[2270, 3250]]); pone('reloj', [[2794, 3400]]); pone('candelabro', [[2200, 3560], [2790, 3560]]);
    pone('vela', [[4460, 2360], [1470, 1790], [2016, 2750], [3920, 530], [4180, 3430], [1880, 760, 16]]);
    pone('cadena', [[2300, 2320], [2900, 2700], [960, 940], [1108, 1088], [812, 1088], [3984, 2000]]);
    // carteles, tizas y manchas
    const cartel = l => l.forEach(([n, x, y, a, z]) => M.calco(n, x, y, a, { z: z || 64 }));
    cartel([['d_tiza_diez', 2368, 800, 270, 56], ['d_cartel_tachos', 2720, 1200, 180, 72], ['d_cartel_calderas', 3488, 1780, 180, 80], ['d_cartel_peligro', 1760, 2180, 0, 72], ['d_planilla', 2816, 3300, 180, 60], ['d_almanaque', 2176, 3260, 0, 60],
      ['d_tiza_poraca', 1060, 1888, 90, 60], ['d_cartel_peligro', 1220, 1888, 90, 64], ['d_tiza_flecha', 3890, 672, 90, 48], ['d_zarpazo0', 4096, 1450, 180, 48], ['d_zarpazo1', 1536, 1560, 0, 48], ['d_tiza_nobajes', 1536, 1420, 0, 48], ['d_tiza_golondrina', 2848, 3400, 0, 52],
      ['d_cartel_salida', 4768, 3660, 180, 110], ['d_cartel_salida', 3040, 3240, 180, 60], ['d_cartel_calderas', 3872, 1504, 90, 72]]);
    [['d_quemado', 1960, 940], ['d_mancha0', 960, 700], ['d_mancha1', 4120, 1000], ['d_mancha2', 2944, 3300], ['d_charco0', 1040, 2448], ['d_charco1', 760, 2150], ['d_quemado', 4200, 2300], ['d_quemado', 4320, 3780], ['d_charco0', 3560, 3900], ['d_mancha0', 1632, 1600]].forEach(([n, x, y]) => M.mancha(n, x, y));
    [['melaza', 2600, 1930], ['melaza', 2600, 2700], ['vapor', 2016, 2320], ['fuego', 960, 1088], ['fuego', 4340, 1700], ['fuego', 4340, 2640], ['cinta', 3616, 2300], ['maquina', 2496, 3600], ['melaza', 1264, 1700], ['viento', 4100, 3700], ['viento', 4100, 1000], ['cadena', 960, 1400]].forEach(([n, x, y]) => M.sonido(n, x, y, 0.8));
    void dif;
  } });
