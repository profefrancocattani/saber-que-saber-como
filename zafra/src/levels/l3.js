// ---------- nivel 3: Los tachos ----------
// La sala de cocimiento es el centro: una pileta de melaza en tres escalones que se desagota con tres válvulas.
//   válvula 1 (cristalizadores, oeste)  -> baja la tina A y hunde el cajón que tapa la escalera a la rotonda
//   válvula 2 (calderas, este)          -> baja la tina B y abre la compuerta 1
//   válvula 3 (tableros, norte)         -> baja la tina C, abre la compuerta 2 y la boca de salida
// Alturas de la sala: 0 el piso, 128 pasarelas y balcones, 448 el techo.
NIVEL({
  id: 'l3', nombre: 'Los tachos', lugar: 'Cocimiento y calderas · 00:30', cielo: 'CIELO_HUMO', musica: 'l3', portada: [],
  antes: [
    'Detrás del trapiche está el cocimiento: seis tachos de cobre y una pileta de melaza que hierve desde junio.',
    'Tres válvulas la desagotan. En la cuadrilla contaban que el fondo tiene una boca, y que por ahí sacan a los que el patrón anota aparte.',
    'En una columna encontrás la raya de tiza de tu gente: diez palitos. El último todavía mancha los dedos.',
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
    const alta = { f: 128, c: 288, ft: 'TABLON', ct: 'TECHO_C', w: 'CHAPA', wl: 'LADRILLO_H', l: 112 }, pozo = { f: 16, c: 288, ft: 'CEMENTO', ct: 'TECHO_C', w: 'LADRILLO_H', l: 136 };
    M.sec('llegada', [[1536, 608], [2432, 608], [2432, 800], [1760, 800], [1760, 1088], [2720, 1088], [2720, 1248], [1536, 1248]], alta);
    M.sec('pozo', R(1760, 800, 544, 288), pozo);
    M.escalera('ep', 2176, 896, 'n', 6, { ...pozo, ancho: 128, z0: 16, ft: 'ESCALON_P' });
    M.sec('deposito', R(1856, 656, 288, 144), { ...pozo, l: 88 });
    M.puente('piso_dep', R(1856, 656, 288, 144), { alto: 128, grosor: 16, ft: 'TABLON', ct: 'TECHO_V', tex: 'TABLAS' });
    M.sec('antesala', R(2528, 1248, 192, 192), { f: 128, c: 256, l: 120 });
    vano('p_sala', 2560, 1440, 128, 64, { f: 128, tex: 'PUERTA_H' }, { l: 144 });

    // ================= 2. sala de cocimiento =================
    const TECHO = 448, sala = { f: 0, c: TECHO, ft: 'LAJA', ct: 'TECHO_V', w: 'LADRILLO_H', l: 108 };
    M.sec('sala', R(1760, 1504, 1728, 1600), sala);
    M.sec('borde', R(1952, 1728, 1344, 1184), { ...sala, l: 148 });
    // --- pileta: tres tinas que bajan de a escalón, separadas por diques
    const caldo = { f: -8, c: TECHO, ft: 'MELAZA', ct: 'TECHO_V', liq: true, dmg: 12, w: 'COBRE', wl: 'COBRE', l: 196, fx: 'pulso', tag: 'pileta' };
    M.sec('tinaA', R(2016, 1792, 1216, 280), caldo);
    M.sec('tinaB', R(2016, 2184, 1216, 272), caldo);
    M.sec('tinaC', R(2176, 2568, 896, 280), caldo);
    const dique = { f: 24, c: TECHO, ft: 'CHAPA_P', ct: 'TECHO_V', wl: 'LADRILLO_H', w: 'LADRILLO_H', l: 144 };
    M.sec('dique1', R(2016, 2072, 1216, 112), dique);
    M.sec('dique2', R(2016, 2456, 1216, 112), dique);
    M.sec('comp1', R(2880, 2072, 128, 112), { ...dique, f: 88, wl: 'HIERRO_R' });
    M.sec('comp2', R(2240, 2456, 128, 112), { ...dique, f: 88, wl: 'HIERRO_R' });
    // cajón de hierro sobre la escalera que baja a la rotonda
    [0, 1, 2].forEach(i => M.sec('cajon' + i, R(2144, 1856 - i * 32, 128, 32), { ...caldo, f: 16, ft: 'CHAPA_P', liq: false, dmg: 0, wl: 'HIERRO', l: 120, fx: '', tag: '' }));
    // caño por debajo del andén sur: de la boca del cajón hacia el oeste
    const cano = [[2144, 1792], [2272, 1792], [2272, 1600], [1760, 1600], [1760, 1728], [2144, 1728]];
    M.sec('cano', cano, { ...sala, f: -88, w: 'CANOS', wl: 'CANOS', ft: 'CEMENTO', l: 104 });
    // boca de salida: pasa por debajo del andén norte y se destapa a medida que baja la melaza
    M.sec('bocaC', R(2880, 2848, 128, 256), { ...caldo, dmg: 0, l: 140, fx: '' });
    // --- seis tachos: tambor de cobre, melaza a la vista y campana hasta el techo
    const campanas = [], tacho = (x, y, o = {}) => { const d = M.ngon(x, y, 80, 16); M.sec('tacho', M.ngon(x, y, 104, 16), { ...sala, f: o.id ? 176 : 192, ft: 'COBRE', wl: 'COBRE', l: 156 }); M.sec('caldo_tacho', d, { ...caldo, f: 176, dmg: 14, l: 224, tag: '', ...o }); campanas.push(d); };
    for (const y of [1936, 2320, 2704]) { if (y < 2704) tacho(2016, y); tacho(3232, y); }
    tacho(2016, 2704, { id: 'tacho_seco', f: 128, ft: 'COBRE', liq: false, dmg: 0, fx: '', l: 84, secreto: true });
    M.sec('labio', R(1920, 2672, 48, 64), { ...sala, f: 176, ft: 'COBRE', wl: 'COBRE', l: 150 });
    // --- escaleras y montacargas a las pasarelas
    M.escalera('eb', 2880, 1504, 'e', 7, { ...sala, ancho: 96, z0: 128, dz: -16, ft: 'ESCALON_P' });
    M.escalera('so', 1760, 1824, 'n', 7, { ...sala, ancho: 128, z0: 0, ft: 'ESCALON_P' });
    M.montacargas('ele_sala', R(3360, 1952, 128, 128), { ...sala, abajo: 0, arriba: 128, l: 140 });
    // --- losas: fondos de las tinas, tapas de los caños y pasarelas
    const fondo = { ft: 'MELAZA_F', tex: 'COBRE', ct: 'COBRE' };
    M.puente('fondoA', [[2016, 1792], [2144, 1792], [2144, 1888], [2272, 1888], [2272, 1792], [3232, 1792], ...arco(3232, 1936, 104, 270, 90), [3232, 2072], [2016, 2072], ...arco(2016, 1936, 104, 90, -90)], { ...fondo, alto: -40, grosor: 160 });
    M.puente('fondoB', [[2016, 2184], [3232, 2184], ...arco(3232, 2320, 104, 270, 90), [3232, 2456], [2016, 2456], ...arco(2016, 2320, 104, 90, -90)], { ...fondo, alto: -104, grosor: 96 });
    M.puente('fondoC', [[2176, 2568], [3072, 2568], [3072, 2848], [3008, 2848], [3008, 3104], [2880, 3104], [2880, 2848], [2176, 2848]], { ...fondo, alto: -168, grosor: 32 });
    M.puente('pisada', R(2528, 1792, 192, 32), { alto: -24, grosor: 16, ft: 'CHAPA_P', tex: 'HIERRO' });
    [0, 1, 2].forEach(i => { M.puente('gradaB' + i, R(2880, 2184 + i * 32, 128, 32), { alto: -56 - i * 16, grosor: 48 - i * 16, ft: 'CHAPA_P', tex: 'HIERRO' }); M.puente('gradaC' + i, R(2240, 2568 + i * 32, 128, 32), { alto: -120 - i * 16, grosor: 48 - i * 16, ft: 'CHAPA_P', tex: 'HIERRO' }); });
    M.puente('tapa_cano', cano, { alto: 0, grosor: 8, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO' });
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
    alta1(2080, [[2016, 2368], [2816, 2880], [3008, 3232]]);
    alta1(2464, [[1888, 2016], [2016, 2240], [2368, 3232], [3232, 3360]]);
    alta1(2560, [[1888, 2016], [2016, 2240], [2368, 3232], [3232, 3360]]);
    for (const [y1, y2] of [[2048, 2080], [2176, 2464], [2560, 2656], [2752, 2976]]) baranda(1888, y1, 1888, y2, 128);
    for (const [y1, y2] of [[2176, 2464], [2560, 2976]]) baranda(3360, y1, 3360, y2, 128);
    for (const [x1, x2] of [[1888, 2880], [3008, 3360]]) baranda(x1, 2976, x2, 2976, 128);
    for (const [x1, x2] of [[2368, 2560], [2688, 2880]]) baranda(x1, 1600, x2, 1600, 128);
    baranda(2368, 1504, 2368, 1600, 128);
    // el tacho seco se alcanza de un salto desde el balcón; del lado de la pileta tiene baranda
    { const p = M.ngon(2016, 2704, 104, 16); p.forEach((a, i) => { const b = p[(i + 1) % 16]; if (a[0] + b[0] > 4040) baranda(a[0], a[1], b[0], b[1]); }); }

    // ================= 3. cristalizadores (oeste): válvula 1 =================
    const cri = { f: -32, c: 288, ft: 'CEMENTO', ct: 'TECHO_V', w: 'LADRILLO_H', l: 108 };
    M.sec('cristal', R(352, 1888, 1376, 1056), cri);
    M.sec('abside', M.ngon(368, 2448, 176, 16), { ...cri, l: 140 });
    const batea = (x, y, w, h) => { M.sec('batea', R(x, y, w, h), { ...cri, f: 16, ft: 'HIERRO', wl: 'HIERRO', l: 116 }); M.sec('templa', R(x + 16, y + 16, w - 32, h - 32), { ...cri, f: 0, ft: 'MELAZA_F', liq: true, wl: 'HIERRO', l: 124 }); };
    batea(544, 2048, 160, 736); batea(816, 2048, 160, 304); batea(816, 2544, 160, 240); batea(1088, 2048, 160, 304); batea(1088, 2544, 160, 240); batea(1360, 2048, 160, 304);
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

    // ================= 4. rotonda: la base de la chimenea =================
    const ROT = M.ngon(960, 1088, 512, 24, 7.5), rot = { f: -88, c: 296, ft: 'CENIZA', ct: 'TECHO_H', w: 'LADRILLO_H', l: 104 };
    M.sec('rotonda', ROT, rot);
    M.sec('ruedo', M.ngon(960, 1088, 216, 16), { ...rot, l: 168, fx: 'fuego' });
    M.sec('brocal', M.ngon(960, 1088, 128, 16), { ...rot, f: -64, ft: 'LAJA', wl: 'PIEDRA', l: 190, fx: 'fuego' });
    M.sec('brasero', M.ngon(960, 1088, 104, 16), { ...rot, f: -72, c: 1024, ct: 'CIELO', muro: 800, ft: 'BRASAS', liq: true, dmg: 10, l: 224, fx: 'fuego' });
    for (const [a, b] of [[1, 1], [-1, 1], [-1, -1], [1, -1]]) columna(960 + a * 240, 1088 + b * 240, 64, 'HIERRO', 12, 15);
    [9, 11, 13, 17].forEach(i => M.sec('fogata' + i, saliente(ROT, i, 0, i === 17 ? 36 : 24), { ...rot, f: -56, c: 8, w: 'HORNO', l: 230, fx: 'fuego' }));
    // entrada por el este: caño, sala de purga, puerta y un codo que pasa por debajo de la galería de la llegada
    const bajo = { ...rot, c: 40, ft: 'CEMENTO', w: 'CANOS', l: 104 };
    M.sec('purga', R(1536, 1312, 192, 448), bajo);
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
    const cal = { f: 0, c: 352, ft: 'LAJA', ct: 'TECHO_C', w: 'LADRILLO_H', l: 100 };
    M.sec('calderas', R(3552, 1504, 1216, 1504), cal);
    vano('p_cobre', 3488, 1600, 64, 128, { tex: 'PUERTA_COBRE', llave: 'cobre', espera: 0 });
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
    M.sec('brasas', R(3936, 1664, 96, 832), { ...cen, f: -120, ft: 'BRASAS', liq: true, dmg: 10, l: 216, fx: 'fuego' });
    M.escalera('ef', 3872, 2560, 'n', 6, { ...cen, ancho: 224, z0: -112, ft: 'ESCALON_P' });
    // cuatro calderas: bocas de horno al frente y techo transitable
    const CALD = [1568, 1888, 2208, 2528];
    CALD.forEach((y, i) => { M.sec('reflejo', R(4272, y, 80, 224), { ...cal, l: i === 2 ? 84 : 196, fx: i === 2 ? '' : 'fuego' }); M.sec('caldera', R(4352, y, 224, 224), { ...cal, f: 160, ft: 'CHAPA_P', l: 116 }); for (const [a, b] of [[[4352, y], [4352, y + 224]], [[4576, y], [4576, y + 224]], [[4352, y], [4576, y]], [[4352, y + 224], [4576, y + 224]]]) M.pared(a, b, { tex: 'HIERRO' }); });
    CALD.forEach((y, i) => { if (i === 2) { M.sec('boca_apagada', R(4352, y + 80, 64, 64), { ...cal, f: 32, ft: 'CENIZA', w: 'LADRILLO_H', l: 64 }); M.sec('caldera_fria', R(4416, y + 32, 128, 160), { ...cal, f: 32, ft: 'CENIZA', l: 72, secreto: true }); M.puente('techo_f1', R(4352, y + 80, 64, 64), { alto: 160, grosor: 64, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO' }); M.puente('techo_f2', R(4416, y + 32, 128, 160), { alto: 160, grosor: 24, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO' }); } else { M.sec('boca_horno', R(4352, y + 16, 16, 192), { ...cal, f: 32, wl: i & 1 ? 'HORNO2' : 'HORNO', l: 236, fx: 'fuego' }); M.puente('frente' + i, R(4352, y + 16, 16, 192), { alto: 160, grosor: 64, ft: 'CHAPA_P', ct: 'HIERRO', tex: 'HIERRO' }); } });
    M.escalera('et', 4352, 3008, 's', 9, { ...cal, ancho: 128, huella: 28, z0: 0, ft: 'ESCALON_P' });
    M.montacargas('ele_cal', R(4576, 1600, 96, 96), { ...cal, abajo: 0, arriba: 160, l: 130 });
    [1728, 2080, 2432].forEach((y, i) => M.puente('cruce' + i, R(3872, y, 224, 96), { ...pasarela, alto: 0 }));
    [1792, 2112, 2432].forEach((y, i) => M.puente('tablon' + i, R(4416, y, 96, 96), { ...pasarela, alto: 160 }));

    // ================= 6. cenicero (sur): ficha de verdín =================
    const pat = { f: -112, c: 512, ct: 'CIELO', muro: 112, ft: 'CENIZA', w: 'LADRILLO_H', l: 96 };
    M.sec('cenicero', [[3616, 736], [3776, 672], [4416, 672], [4576, 832], [4576, 1152], [4416, 1344], [4160, 1376], [3616, 1376]], pat);
    M.sec('boca_cen', R(3872, 1376, 224, 128), { ...cen, c: 0, l: 120 });
    M.montacargas('ele_cen', R(3616, 1248, 128, 128), { ...pat, abajo: -112, arriba: 0, l: 130 });
    M.sec('pasaje', [[3360, 1248], [3616, 1248], [3616, 1376], [3488, 1376], [3488, 1472], [3360, 1472]], { c: 128, l: 116 });
    vano('p_cen', 3360, 1472, 128, 32, { tex: 'PUERTA_H', modo: 'accion', espera: 0 });

    // ================= 7. tableros (norte): válvula 3 =================
    const tab = { f: 128, c: 256, ft: 'BALDOSA', ct: 'TECHO_P', w: 'AZULEJO', l: 132 };
    M.sec('tableros', [[2176, 3168], [2816, 3168], [2816, 3552], [2688, 3680], [2304, 3680], [2176, 3552]], tab);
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
    const playa = { f: 0, c: 512, ct: 'CIELO', muro: 208, ft: 'TIERRA', w: 'LADRILLO_H', l: 96 };
    M.sec('playa', [[3232, 3168], [4640, 3168], [4768, 3296], [4768, 4224], [4576, 4416], [3424, 4416], [3232, 4224]], playa);
    M.puerta('p_salida', R(4768, 3712, 24, 128), { tex: 'PORTON', modo: 'accion', espera: 0 });
    M.sec('salida', R(4792, 3680, 160, 192), { c: 144, l: 200 });
    M.zona(R(4824, 3712, 128, 128), { accion: [['salir']] });

    // ================= válvulas y progresión =================
    M.palanca('v1', 1728, 2768, 180, { tex: 'd_valvula', accion: [['piso', 'pileta', -72, 40], ['piso', 'cajon0', -56, 40], ['piso', 'cajon1', -72, 40], ['piso', 'cajon2', -88, 40], ['abrir', 'p_balO', 'queda'], ['mensaje', 'La pileta baja. Algo se hundió al sur.', 4]] });
    M.palanca('v2', 3648, 3008, 270, { tex: 'd_valvula', accion: [['piso', 'pileta', -136, 40], ['piso', 'comp1', -40, 60], ['abrir', 'p_balE', 'queda'], ['mensaje', 'Se abrió la primera compuerta.', 4]] });
    M.palanca('v3', 2496, 3680, 270, { tex: 'd_valvula', accion: [['piso', 'pileta', -200, 40], ['piso', 'comp2', -104, 60], ['abrir', 'p_tabO', 'queda'], ['abrir', 'p_no', 'queda'], ['abrir', 'p_boca', 'queda'], ['mensaje', 'La pileta quedó seca. Hay una boca en el fondo.', 4]] });
    M.palanca('pal_cen', 3360, 1312, 0, { accion: [['abrir', 'p_cen', 'queda']] });
    E();
    function E() {
      M.inicio(2368, 704, 165);
      M.cosa('calderero', 760, 1088, { ang: 180, grupo: 'cald1', emboscada: true });
      M.alMorir('cald1', [['despertar', 'premio1'], ['abrir', 'p_rotN', 'queda']]);
      M.cosa('ficha_cobre', 960, 1440, { grupo: 'premio1', aparece: true });
      M.cosa('w_lanzamelaza', 960, 1936);
      M.cosa('ficha_verdin', 4384, 944);
      M.cosa('calderero', 4256, 3824, { ang: 200, grupo: 'cald3' });
      M.alMorir('cald3', [['abrir', 'p_salida', 'queda']]);
    }
    void dif;
  } });
