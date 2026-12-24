// ---------- nivel 2: El trapiche ----------
// La sala de molienda es el centro: se entra por arriba (cinta), se pelea abajo y se sale por el este.
//   playa de carros  -> cae la almamula y arranca la cinta que sube a la sala
//   sala del motor   -> emboscada: remachadora y ficha de cobre
//   bolsas y oficina -> el freno: para la prensa grande del balcón y levanta las planchas
//   pasarela alta    -> ficha de hueso -> bagacera -> cinta final con tres prensas
// Alturas de la sala: -96 la canaleta, 0 el piso, 128 balcones, 256 pasarela alta, 384 el techo.
NIVEL({
  id: 'l2', nombre: 'El trapiche', lugar: 'Playa de molienda · 22:50', cielo: 'CIELO_HUMO', musica: 'l2', portada: [],
  antes: [
    'Adentro del ingenio la zafra sigue de noche. Los carros entran cargados y la cinta sube la caña hasta las mazas.',
    'Tu cuadrilla cobraba por tonelada. El último vale que firmaron dice «trapiche, turno de once», con la letra de Eusebio.',
    'En la playa falta la mula vieja de los carros. Los peones dicen que la herraron con una máscara y que ya no come pasto.',
  ],
  vistas: [[1700, 2660, 200, -0.6, -0.16, 0.18], [4300, 2560, 116, 2.5, 0.2, 0.14]],
  crear(M, dif) {
    // ================= herramientas de dibujo =================
    const R = (x, y, w, h) => M.rect(x, y, w, h);
    const baranda = (x1, y1, x2, y2, z = 0) => M.linea([x1, y1], [x2, y2], { tex: 'BARANDA', alto: 36, z, bala: false });
    // bloque macizo que se puede pisar arriba
    const bloque = (id, r, base, f, wl, ft, p = {}) => M.sec(id, r, { ...base, f, wl, ft, ...p });
    const columna = (x, y, a, tex) => { const p = R(x - a / 2, y - a / 2, a, a); M.hueco(p); p.forEach((q, i) => M.pared(q, p[(i + 1) % 4], { tex })); };
    // puerta metida en el grueso de una pared: la hoja mide 16 y queda centrada en una celda de 32. `o` la corre una celda
    const vano = (id, x, y, w, h, p = {}, q = {}, o = 0) => { const f = p.f ?? 0; M.sec('u' + id, R(x, y, w, h), { f, c: f + 128, l: 144, ...q }); M.puerta(id, w > h ? R(x, y + o + 8, w, 16) : R(x + o + 8, y, 16, h), p); };
    const ventana = (id, r, a, b, base, p = {}) => { M.sec(id, r, { ...base, f: 176, c: 256, l: 168, ...p }); M.linea(a, b, { tex: 'REJA', alto: 80, bala: false }); };

    // paño de 8 de fondo metido en la pared: ventanas, bocas de horno, tableros
    const nicho = (id, r, base, f, c, w, l, fx = '') => M.sec(id, r, { ...base, f, c, ct: 'TECHO_H', w, l, fx });
    // el golpe se carga aparte: si va en las opciones, el piso de la prensa también lastima
    const prensa = (id, r, dmg, p) => { M.prensa(id, r, p).prensa.dmg = dmg; };

    M.base({ f: 0, c: 160, ft: 'CEMENTO', ct: 'TECHO_C', w: 'LADRILLO_H', l: 112 });

    // ================= 1. callejón y playa de carros =================
    const aire = { f: 0, c: 512, ct: 'CIELO', muro: 176, ft: 'TIERRA', w: 'LADRILLO', l: 118 }, frente = { ...aire, w: 'LADRILLO_H', muro: 304 };
    M.sec('callejon', [[672, 256], [864, 256], [864, 544], [1088, 544], [1088, 736], [736, 736], [672, 672]], { ...aire, ft: 'LAJA', l: 112 });
    M.sec('playa', [[1088, 448], [1216, 320], [3360, 320], [3360, 1440], [3232, 1440], [3232, 1568], [1088, 1568]], aire);
    M.sec('frente', R(1088, 1408, 2144, 160), { ...frente, ft: 'LAJA', l: 124 });
    M.sec('huella', R(1088, 640, 2272, 112), { ...aire, ft: 'LAJA', l: 116 });
    M.sec('huella', R(2784, 752, 128, 816), { ...frente, ft: 'LAJA', l: 128 });
    [[1256, 960, 144], [2320, 976, 176], [3104, 896, 144], [1520, 1440, 112]].forEach(([x, y, r]) => M.sec('luz_playa', M.ngon(x, y, r, 10), { ...aire, l: 176, muro: 304 }));
    // andenes de descarga, contra la fábrica
    const anden = { ...frente, f: 48, ft: 'TABLON', wl: 'LADRILLO_H', l: 140 };
    M.sec('anden', R(1984, 1440, 704, 128), anden); M.sec('anden', R(3008, 1440, 224, 128), anden);
    M.escalera('ea', 1984, 1440, 'o', 2, { ...frente, ancho: 128, z0: 48, dz: -16, ft: 'TABLON', wl: 'ESCALON_M' });
    [[1152, 'VENTANA'], [1440, 'VENTANA'], [2048, 'VENTANA_C'], [2240, 'VENTANA'], [2432, 'VENTANA'], [2624, 'VENTANA_C'], [3072, 'VENTANA']].forEach(([x, t]) => nicho('ventanal', R(x, 1568, 64, 8), frente, 112, 240, t, t === 'VENTANA' ? 220 : 110));
    // vagones con caña: media altura para los dos lados y contra ellos choca la almamula
    const vagon = (x, y, w, h) => { bloque('vagon', R(x, y, w, h), aire, 48, 'TABLAS', 'TABLON', { l: 120 }); bloque('carga', R(x + 8, y + 8, w - 16, h - 16), aire, 56, 'RAICES', 'PASTO', { l: 116 }); };
    [[2016, 784], [2336, 784], [2976, 784], [2048, 1152], [2464, 1152]].forEach(([x, y]) => vagon(x, y, 224, 96));
    [[1376, 896], [1536, 1152]].forEach(([x, y]) => vagon(x, y, 96, 224)); vagon(1440, 352, 224, 96); vagon(2240, 352, 224, 96);
    // grúa de caña: escalera al este, puente a 176 y la cabina del otro lado de un salto
    M.escalera('eg', 3232, 992, 's', 11, { ...aire, ancho: 128, wl: 'HIERRO', ft: 'CHAPA_P', l: 124 });
    M.sec('rellano_g', R(3232, 512, 128, 128), { ...aire, f: 176, wl: 'HIERRO', ft: 'CHAPA_P', l: 150 });
    M.sec('cabina', R(1728, 512, 144, 128), { ...aire, f: 176, wl: 'TABLAS', ft: 'TABLON', l: 176 });
    for (const x of [2032, 2624]) bloque('pilar', R(x, 552, 48, 48), aire, 152, 'HIERRO', 'CHAPA_P');
    for (const x of [2288, 2688]) bloque('pilar', M.ngon(x, 1008, 40, 8, 22.5), aire, 240, 'HIERRO', 'CHAPA_P', { l: 130 });
    M.puente('grua', R(1984, 528, 1248, 96), { alto: 176, grosor: 16, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO_R' });
    // la cinta que sube la caña: 16 tramos de 8
    for (let i = 0; i < 16; i++) M.sec('cinta', R(1760, 1056 + i * 32, 128, 32), { ...frente, f: 8 + i * 8, ft: 'CINTA', wl: 'HIERRO', sy: 120, l: 132 + i * 3 });
    for (const x of [1760, 1888]) baranda(x, 1248, x, 1568);
    vano('p_cinta', 1760, 1568, 128, 32, { f: 128, tex: 'HIERRO_R', modo: 'accion', espera: 0 }, { ft: 'CINTA', l: 180 });
    M.puente('techito', R(1744, 1312, 160, 224), { alto: 272, grosor: 8, ft: 'TECHO_C', ct: 'TECHO_V', tex: 'CHAPA' });
    // cobertizo de herramientas, al este
    M.sec('cobertizo', R(3360, 1088, 352, 384), { c: 144, ft: 'TIERRA', w: 'TABLAS', ct: 'TECHO_V', l: 92 });
    M.sec('cob_luz', M.ngon(3536, 1280, 96, 8), { c: 144, ft: 'TIERRA', ct: 'TECHO_V', l: 168 });

    // ================= 2. sala de molienda =================
    const TECHO = 384, sala = { f: 0, c: TECHO, ft: 'CEMENTO', ct: 'TECHO_V', w: 'LADRILLO_H', wl: 'HIERRO', l: 134 };
    M.sec('sala', R(1600, 1600, 1792, 1216), sala);
    M.sec('nave', R(1856, 1920, 1280, 576), { ...sala, ft: 'CHAPA_P', l: 166 });
    [[2528, 1840, 112], [3232, 2208, 104], [1760, 2208, 104], [3232, 2592, 96]].forEach(([x, y, r]) => M.sec('luz_sala', M.ngon(x, y, r, 10), { ...sala, l: 204 }));
    vano('p_porton', 2784, 1568, 128, 32, { tex: 'PORTON', modo: 'accion', espera: 0 }, { l: 170 });
    // canaleta del jugo, al norte de las mazas. Se cruza por dos rejillas
    const canal = { ...sala, f: -96, ft: 'MELAZA_F', wl: 'CANOS', l: 128 };
    M.sec('canaleta', R(1888, 2368, 1184, 96), { ...canal, liq: true });
    M.escalera('ecO', 1888, 2368, 'o', 5, { ...sala, ancho: 96, z0: -96, ft: 'ESCALON_P' }); M.escalera('ecE', 3072, 2368, 'e', 5, { ...sala, ancho: 96, z0: -96, ft: 'ESCALON_P' });
    // los tres molinos. Entre uno y otro, las mazas que caen: atajo para apurados
    const MOL = [1888, 2336, 2784], YM = 2080;
    M.sec('aceite', R(1888, 2016, 1184, 64), { ...sala, ft: 'REJILLA', l: 178, fx: 'pulso' });
    MOL.forEach(x => { M.sec('molino', R(x, YM, 288, 256), { ...sala, f: 128, ft: 'CHAPA_P', wl: 'TRAPICHE', l: 150 }); for (const y of [YM + 24, YM + 152]) M.sec('maza', R(x + 32, y, 224, 80), { ...sala, f: 152, ft: 'HIERRO_R', wl: 'COBRE', l: 170 }); });
    [2176, 2624].forEach((x, i) => { M.sec('paso_maza', R(x, YM, 160, 256), { ...sala, ft: 'REJILLA', l: 170 }); prensa('maza' + i, R(x, YM + 48, 160, 160), 14, { ...sala, ct: 'HIERRO_R', wu: 'HIERRO_R', ft: 'REJILLA', abajo: 8, arriba: 128, vel: 80, pausa: i ? 1.5 : 1.9, l: 150 }); M.puente('rejilla' + i, R(x, 2368, 160, 96), { alto: 0, ft: 'REJILLA' }); });
    // rincón: la caja de las mazas, debajo del molino del medio
    M.sec('boca_caja', R(2448, 2304, 64, 64), { ...canal, ft: 'CHAPA_P', w: 'CANOS', l: 150 }); M.sec('caja_mazas', R(2384, 2112, 192, 192), { ...canal, ft: 'CHAPA_P', wl: 'CANOS', l: 96, secreto: true });
    M.puente('tapa_c1', R(2448, 2336, 64, 32), { alto: 0, grosor: 16, ft: 'CHAPA_P' }); M.puente('tapa_c2', R(2448, 2304, 64, 32), { alto: 128, grosor: 144, ft: 'CHAPA_P', tex: 'TRAPICHE' }); M.puente('tapa_c3', R(2384, 2112, 192, 192), { alto: 128, grosor: 144, ft: 'CHAPA_P', tex: 'TRAPICHE' });
    // --- balcones a 128
    const pas = { alto: 128, grosor: 16, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO_R' };
    M.sec('tope', R(1760, 1600, 128, 128), { ...sala, f: 128, ft: 'CINTA', sy: 90, l: 176 });
    M.puente('balS1', R(1600, 1600, 160, 128), pas); M.puente('balS2', R(1888, 1600, 512, 128), pas);
    M.escalera('es', 2400, 1600, 'e', 7, { ...sala, ancho: 128, z0: 128, dz: -16, ft: 'ESCALON_P', l: 130 });
    M.puente('balO1', R(1600, 1728, 128, 416), pas); M.puente('balO2', R(1600, 2272, 128, 416), pas);
    M.sec('gran_base', R(2624, 2688, 160, 128), { ...sala, f: 128, ft: 'CHAPA_P', l: 160 }); prensa('gran_prensa', R(2656, 2688, 96, 128), 16, { ...sala, f: 128, ft: 'CHAPA_P', ct: 'HIERRO_R', wu: 'HIERRO_R', abajo: 136, arriba: 256, vel: 120, pausa: 1.1, l: 176 });
    M.puente('balN1', R(1600, 2688, 1024, 128), pas); M.puente('balN2', R(2784, 2688, 96, 128), pas); M.puente('mirador', R(2368, 2592, 256, 96), { ...pas, ft: 'CHAPA_P', l: 180 });
    M.montacargas('ele_sala', R(2752, 2592, 96, 96), { ...sala, ft: 'TRAMPILLA', abajo: 0, arriba: 128, l: 180 });
    // planchas: las levanta el freno de la oficina
    [0, 1, 2].forEach(i => M.sec('plancha' + i, R(2880 + i * 96, 2688, 96, 128), { ...sala, f: 0, ft: 'CHAPA_P', wl: 'HIERRO_R', l: 150 }));
    M.puente('balNE', R(3168, 2688, 224, 128), pas); M.puente('balE', R(3264, 2080, 128, 608), pas);
    // --- pasarela alta: escalera de chapones, puente a 256 y cabina de maniobra
    for (let i = 0; i < 8; i++) M.puente('chapon' + i, R(3264, 2048 - i * 32, 128, 32), { ...pas, alto: 144 + i * 16, ft: 'CHAPA_P' });
    M.puente('alta_r', R(3264, 1696, 128, 128), { ...pas, alto: 256 }); M.puente('alta', R(2304, 1728, 960, 96), { ...pas, alto: 256 });
    M.puente('maniobra', R(2112, 1696, 192, 160), { ...pas, alto: 256, ft: 'CHAPA_P', l: 216 });
    // columnas de hierro: cobertura abajo
    [[2112, 1968], [2688, 1904], [3008, 1904], [2016, 2560], [3104, 2560]].forEach(([x, y]) => columna(x, y, 48, 'HIERRO'));
    [[2240, 1920, 128, 48], [2272, 2528, 112, 48]].forEach(([x, y, w, h]) => bloque('cajon', R(x, y, w, h), sala, 56, 'TABLAS', 'TABLON', { l: 130 }));
    // ventanales altos
    [1696, 1984, 2272, 2560].forEach(y => { nicho('ventanal', R(1592, y, 8, 64), sala, 224, 352, 'VENTANA', 215); if (y > 2100) nicho('ventanal', R(3392, y, 8, 64), sala, 224, 352, 'VENTANA', 215); });
    // barandas (se saltan)
    for (const [a, b] of [[1728, 1760], [1888, 2400]]) baranda(a, 1728, b, 1728, 128);
    baranda(1728, 1728, 1728, 2064, 128); baranda(1728, 2272, 1728, 2688, 128);
    baranda(2624, 2688, 2752, 2688); baranda(1728, 2688, 2368, 2688, 128); baranda(2368, 2592, 2624, 2592, 128); baranda(2368, 2592, 2368, 2688, 128); baranda(2624, 2592, 2624, 2688, 128);
    baranda(3168, 2688, 3264, 2688, 128); baranda(3264, 2080, 3264, 2688, 128);
    baranda(2304, 1728, 3264, 1728, 256); baranda(2304, 1824, 3264, 1824, 256); baranda(2112, 1696, 2112, 1856, 256); baranda(2112, 1856, 2304, 1856, 256);

    // ================= 3. sala del motor a vapor (este) =================
    const mot = { f: 0, c: 352, ft: 'LAJA', ct: 'TECHO_V', w: 'LADRILLO_H', wl: 'HIERRO', l: 136 };
    M.sec('motor', [[3456, 1504], [4544, 1504], [4544, 2432], [3584, 2432], [3456, 2304]], mot);
    M.sec('motor_m', M.ngon(3936, 1968, 368, 12), { ...mot, ft: 'CHAPA_P', l: 174, tag: 'luces_motor' });
    M.sec('motor_h', R(4320, 1664, 96, 608), { ...mot, l: 196, fx: 'fuego' });
    vano('p_motor', 3392, 1888, 64, 128, { tex: 'PUERTA_H' }, { l: 168 }, 32); vano('p_motorS', 3552, 1472, 128, 32, { tex: 'PUERTA_H', modo: 'accion', espera: 0 });
    const gal = { alto: 112, grosor: 16, ft: 'REJILLA', ct: 'HIERRO', tex: 'HIERRO_R' };
    M.puente('gal_m', R(4416, 1632, 128, 672), gal);
    for (const [k, y] of [['a', 1504], ['b', 2304]]) { M.escalera('em' + k, 4192, y, 'e', 7, { ...mot, ancho: 128, ft: 'ESCALON_P' }); M.sec('rell_m', R(4416, y, 128, 128), { ...mot, f: 112, ft: 'CHAPA_P', l: 150 }); }
    baranda(4416, 1632, 4416, 1760, 112); baranda(4416, 2032, 4416, 2304, 112);
    // cilindro, volante en su foso y pedestal
    bloque('cilindro', R(3888, 1760, 368, 160), mot, 96, 'COBRE', 'CHAPA_P', { l: 160 }); bloque('cilindro2', R(4080, 1824, 96, 64), mot, 160, 'HIERRO', 'COBRE', { l: 160 });
    M.sec('rueda', R(3856, 1712, 32, 240), { ...mot, f: 256, ft: 'HIERRO', wl: 'TRAPICHE', l: 200 });
    const foso = { ...mot, f: -80, ft: 'CENIZA', wl: 'LADRILLO_H', l: 100 };
    M.sec('foso_v', R(3808, 1968, 448, 160), foso); M.sec('volante', R(3872, 2032, 320, 32), { ...mot, f: 208, ft: 'HIERRO', wl: 'TRAPICHE', l: 176 });
    M.escalera('ef', 3808, 1968, 'o', 4, { ...mot, ancho: 160, z0: -80, ft: 'ESCALON_P' });
    // rincón: la carbonera, al fondo del foso
    M.sec('boca_carb', R(4256, 2016, 32, 64), { ...foso, l: 150 }); M.sec('carbonera', R(4288, 1984, 128, 160), { ...foso, l: 88, secreto: true });
    M.puente('tapa_k1', R(4256, 2016, 32, 64), { alto: 0, grosor: 8, ft: 'LAJA' }); M.puente('tapa_k2', R(4288, 1984, 128, 160), { alto: 0, grosor: 8, ft: 'LAJA' });
    bloque('pedestal', R(3584, 1808, 96, 96), mot, 24, 'HIERRO_R', 'CHAPA_P', { l: 224, tag: 'ped' });
    for (const [x, y] of [[3712, 1680], [3712, 2240], [4064, 2256]]) columna(x, y, 64, 'HIERRO');
    [1664, 1792, 1920, 2048, 2176].forEach(y => nicho('hornalla', R(4544, y, 64, 64), mot, 24, 88, 'HORNO2', 235, 'fuego'));
    nicho('tablero', R(3872, 2432, 256, 8), mot, 48, 112, 'TABLERO', 190);

    // ================= 4. depósito de bolsas (oeste) =================
    const dep = { f: 0, c: 256, ft: 'TABLON', ct: 'TECHO_V', w: 'LADRILLO_H', wl: 'BOLSAS', l: 108 };
    M.sec('deposito', [[448, 1856], [576, 1728], [1536, 1728], [1536, 2848], [576, 2848], [448, 2720]], dep);
    M.sec('dep_luz', R(1312, 1984, 224, 416), { ...dep, l: 156 }); M.sec('dep_luz', M.ngon(864, 2288, 224, 12), { ...dep, l: 148 }); M.sec('dep_luz', R(1248, 2656, 192, 192), { ...dep, l: 168 });
    vano('p_cobre', 1536, 2144, 64, 128, { tex: 'PUERTA_COBRE', llave: 'cobre', espera: 0 }, { l: 176 });
    const pila = (x, y, w, h, f, p = {}) => bloque('pila', R(x, y, w, h), dep, f, 'BOLSAS', 'AZUCAR', p);
    pila(1184, 1888, 96, 320, 96); pila(1184, 2336, 96, 224, 144); pila(1056, 1888, 128, 64, 48); pila(832, 1888, 96, 160, 192); pila(576, 1888, 128, 96, 48);
    pila(480, 2112, 96, 192, 128); pila(576, 2240, 64, 64, 56); pila(640, 2560, 192, 96, 192); pila(960, 2560, 224, 96, 128); pila(896, 2592, 64, 64, 56); pila(1056, 2736, 64, 112, 64); pila(1408, 2464, 128, 96, 128); pila(1344, 1792, 96, 64, 56);
    // la montaña de azúcar
    M.sec('monte', M.ngon(864, 2288, 144, 12), { ...dep, f: 24, ft: 'AZUCAR', wl: 'AZUCAR', l: 176 }); M.sec('monte', M.ngon(864, 2288, 100, 10), { ...dep, f: 48, ft: 'AZUCAR', wl: 'AZUCAR', l: 188 }); M.sec('monte', M.ngon(872, 2296, 52, 8), { ...dep, f: 72, ft: 'AZUCAR', wl: 'AZUCAR', l: 200 });
    // rincón: un hueco entre las bolsas, se entra por arriba
    pila(704, 1760, 128, 224, 96); M.sec('nido', R(728, 1784, 80, 128), { ...dep, f: 48, l: 196, secreto: true });
    // salida al playón
    M.sec('zag_dep', R(1216, 1568, 128, 160), { c: 128, l: 120 }); M.puerta('p_dep', R(1216, 1640, 128, 16), { tex: 'PORTON', modo: 'accion', espera: 0 });

    // ================= 5. subida y oficina del mecánico (norte) =================
    const ofi = { f: 128, c: 288, ft: 'BALDOSA', ct: 'TECHO_P', w: 'AZULEJO', l: 132 };
    vano('p_sub', 1280, 2848, 128, 32, { tex: 'PUERTA_H' });
    M.sec('subida', R(1248, 2880, 224, 192), { c: 288, l: 132 }); M.escalera('eo', 1472, 2912, 'e', 8, { c: 288, ancho: 128, ft: 'ESCALON_P', l: 116 });
    M.sec('pasillo', R(1728, 2912, 320, 128), { ...ofi, ft: 'TABLON', w: 'TABLAS', l: 112 });
    ventana('ven_p', R(1824, 2816, 128, 96), [1824, 2864], [1952, 2864], ofi);
    M.sec('oficina', [[2112, 2880], [2880, 2880], [2880, 3200], [2752, 3328], [2112, 3328]], ofi);
    M.sec('ofi_luz', M.ngon(2512, 3040, 128, 10), { ...ofi, l: 192 });
    vano('p_ofiO', 2048, 2912, 64, 128, { f: 128, tex: 'PUERTA_M' }, {}, 32);
    vano('p_ofi', 2176, 2816, 128, 64, { f: 128, tex: 'PUERTA_H', modo: 'accion', espera: 0 }, { l: 168 }, 32);
    ventana('ven_o', R(2368, 2816, 128, 64), [2368, 2848], [2496, 2848], ofi); ventana('ven_o', R(2528, 2816, 96, 64), [2528, 2848], [2624, 2848], ofi);
    ventana('ven_g', R(2400, 3328, 192, 128), [2400, 3392], [2592, 3392], ofi);
    M.hueco(R(2272, 3136, 64, 96)); M.hueco(R(2656, 3072, 64, 64));

    // ================= 6. bagacera (noreste, al aire libre) =================
    const bag = { ...aire, l: 116, muro: 208, w: 'LADRILLO_H' };
    M.sec('bagacera', [[3456, 2496], [4608, 2496], [4608, 3392], [3136, 3392], [3008, 3264], [3008, 2912], [3456, 2912]], bag);
    [[3600, 2608, 112], [4160, 3200, 176], [3200, 3152, 128], [4416, 2688, 112]].forEach(([x, y, r]) => M.sec('luz_bag', M.ngon(x, y, r, 10), { ...bag, l: 176 }));
    vano('p_hueso', 3392, 2528, 64, 128, { tex: 'PUERTA_HUESO', llave: 'hueso', espera: 0 }, { l: 176 }, 32);
    // montones de bagazo, de a dos alturas
    const monton = (x, y, a, b, g = 0) => { bloque('monton', M.ngon(x, y, a, 9, g, a * 0.7), bag, 24, 'RAICES', 'PASTO', { l: 112 }); bloque('monton', M.ngon(x, y, b, 7, g, b * 0.7), bag, 56, 'RAICES', 'PASTO', { l: 120 }); };
    monton(3744, 2976, 144, 104, 0); monton(4352, 2928, 128, 84, 40); monton(3456, 3216, 136, 92); monton(4224, 2592, 112, 72, 20);
    // la chimenea vieja: hito, columna para que choque la almamula y rincón
    const CH = [3984, 2976]; M.sec('chimenea', M.ngon(...CH, 112, 12), { ...bag, f: 480, wl: 'LADRILLO_H', ft: 'LADRILLO_H', l: 140 });
    M.sec('tiraje', M.ngon(...CH, 72, 10), { ...bag, f: 88, wl: 'LADRILLO_H', ft: 'CENIZA', l: 190, secreto: true, fx: 'fuego' }); M.sec('boca_ch', R(3864, 2944, 64, 64), { ...bag, f: 88, ft: 'CENIZA', wl: 'LADRILLO_H', l: 200 });
    M.puente('dintel_ch', R(3864, 2944, 56, 64), { alto: 480, grosor: 304, ft: 'LADRILLO_H', ct: 'LADRILLO_H', tex: 'LADRILLO_H' });
    // puesto de mando del segundo mayordomo, con dos subidas
    M.puente('mando', R(3936, 3264, 576, 128), { ...pas, alto: 144, ft: 'CHAPA_P', l: 170 }); M.escalera('eb', 3648, 3280, 'e', 9, { ...bag, ancho: 112, wl: 'HIERRO', ft: 'CHAPA_P', l: 130 });
    M.montacargas('ele_bag', R(4512, 3280, 96, 96), { ...bag, ft: 'TRAMPILLA', abajo: 0, arriba: 144, l: 180 });
    baranda(3936, 3264, 4032, 3264, 144); baranda(4416, 3264, 4512, 3264, 144);

    // ================= 7. la cinta final =================
    const cin = { f: 0, c: 224, ft: 'CEMENTO', ct: 'TECHO_C', w: 'CHAPA', wl: 'HIERRO', l: 104 };
    vano('p_cintas', 4096, 3392, 128, 64, { tex: 'PORTON', modo: 'accion', espera: 0 }, { l: 176 }, 32);
    M.sec('tolva', [[3936, 3456], [4480, 3456], [4608, 3584], [4608, 3712], [4480, 3776], [3936, 3776]], { ...cin, l: 132 });
    [[4000, 3680, 144, 64], [4288, 3536, 96, 64]].forEach(([x, y, w, h]) => bloque('cajon', R(x, y, w, h), cin, 56, 'TABLAS', 'TABLON', { l: 140 }));
    M.sec('galeria', R(2560, 3456, 1376, 256), cin);
    M.sec('cinta_f', R(2560, 3520, 1376, 128), { ...cin, ft: 'CINTA', sx: -110, l: 140 });
    [3584, 3168, 2784].forEach((x, i) => {
      M.hueco(R(x, 3456, 128, 64)); M.hueco(R(x, 3648, 128, 64)); M.sec('aviso', R(x + 128, 3456, 96, 256), { ...cin, ct: 'LUZ', l: 200 }); M.sec('aviso_c', R(x + 128, 3520, 96, 128), { ...cin, ct: 'LUZ', ft: 'CINTA', sx: -110, l: 220 });
      prensa('final' + i, R(x, 3520, 128, 128), 14, { ...cin, ft: 'CINTA', sx: -110, ct: 'HIERRO_R', wu: 'HIERRO_R', w: 'HIERRO', abajo: 8, arriba: 128, vel: 90, pausa: [1.9, 1.6, 1.4][i], l: 150 });
    });
    M.sec('boca', [[2272, 3520], [2336, 3456], [2560, 3456], [2560, 3712], [2336, 3712], [2272, 3648]], { ...cin, ct: 'LUZ', l: 240, w: 'COBRE' });
    M.zona(R(2272, 3472, 192, 224), { accion: [['salir']] });

    poblar({ M, dif, R });
  }
});

// enemigos, botín, luces y escenografía. Va aparte para que el plano se lea de corrido
function poblar({ M, dif, R }) {
  const pon = (tipo, l, p = {}) => l.forEach(([x, y, ang, q]) => M.cosa(tipo, x, y, { ang: ang || 0, ...p, ...(q || {}) }));
  const G = { min: 1 }, H = { min: 2 }, C = { min: 3 };
  M.inicio(768, 320, 90);

  // ================= progresión =================
  M.zona(R(1152, 448, 96, 1100), { accion: [['temblor', 0.5], ['sonido', 'cadena'], ['mensaje', 'Algo pesado arrastra cadenas entre los carros', 4], ['despertar', 'mula']] });
  M.cosa('almamula', 2720, 696, { ang: 180, grupo: 'mula', aparece: true });
  M.alMorir('mula', [['abrir', 'p_cinta', 'queda'], ['mensaje', 'Arrancó la cinta: por ahí sube la caña', 4], ['despertar', 'turno']]);
  M.palanca('pal_porton', 3000, 1600, 90, { accion: [['abrir', 'p_porton', 'queda'], ['mensaje', 'El portón da a la playa de carros', 3]] });
  M.zona(R(3552, 1776, 160, 160), { accion: [['cerrar', 'p_motor'], ['luz', 'luces_motor', 100, 'parpadeo'], ['temblor', 0.6], ['mensaje', 'Se apagaron los faroles. Viene gente', 3], ['esperar', 1.2], ['despertar', 'emb'], ['esperar', 7], ['despertar', 'emb2'], ['mensaje', 'Hay gente en la galería', 2.5]] });
  M.alMorir('emb2', [['luz', 'luces_motor', 174, ''], ['abrir', 'p_motor', 'queda'], ['abrir', 'p_motorS', 'queda'], ['despertar', 'premio'], ['mensaje', 'En la galería quedó una ficha de cobre', 4]]);
  M.cosa('ficha_cobre', 4480, 1968, { z: 112, grupo: 'premio', aparece: true });
  M.palanca('pal_dep', 1408, 1728, 90, { accion: [['abrir', 'p_dep', 'queda'], ['mensaje', 'El depósito quedó abierto a la playa', 3]] });
  // freno: la prensa sube y queda clavada. El destino es inalcanzable a propósito: al llegar volvería a su ciclo
  M.palanca('freno', 2688, 2880, 90, { tex: 'd_palanca', accion: [['techo', 'gran_prensa', 4000, 200], ['piso', 'plancha0', 128, 90], ['piso', 'plancha1', 128, 70], ['piso', 'plancha2', 128, 55], ['abrir', 'p_ofi', 'queda'], ['mensaje', 'Frenó la prensa. Se armó la pasarela', 4], ['despertar', 'relevo'], ['esperar', 0.6], ['techo', 'gran_prensa', 4000, 0.0001]] });
  M.cosa('ficha_hueso', 2176, 1776, { z: 256 });
  M.palanca('pal_cintas', 4320, 3392, 270, { z: 184, accion: [['abrir', 'p_cintas', 'queda'], ['mensaje', 'Se abrió la galería de las cintas', 3]] });

  // ================= enemigos =================
  // playa: dos avisos, la almamula sola, y después el turno que baja a ver qué pasó
  pon('peon', [[960, 640, 180], [1000, 592, 200, H]]);
  pon('peon', [[2240, 1504, 200], [2560, 1504, 200], [2848, 1376, 200, H], [1200, 1504, 0, C]], { grupo: 'turno', aparece: true }); pon('capataz', [[2300, 576, 180, { z: 176, min: 1 }]], { grupo: 'turno', aparece: true }); pon('quemado', [[3104, 1200, 180]], { grupo: 'turno', aparece: true, min: 3 });
  // sala: abajo te reciben tres; los de arriba miden desde el balcón y el resto espera detrás de los molinos hasta que te ve
  const E = { emboscada: true };
  M.cosa('mayordomo', 2496, 2656, { ang: 250, z: 128, ...E }); pon('capataz', [[2080, 2752, 270], [2592, 2752, 270], [1664, 2560, 270, H]], { z: 128, ...E }); pon('capataz', [[3328, 2368, 180, G]], { z: 128, ...E });
  pon('peon', [[2560, 1952, 180], [2944, 1840, 180], [1840, 2016, 270, H]]); pon('peon', [[2208, 2560, 270], [2880, 2560, 200]], E); pon('quemado', [[2960, 2416, 180, G], [2704, 2040, 180, C]], E); pon('perro', [[3200, 2000, 180], [1808, 2560, 270], [2528, 2540, 200, H], [2560, 2208, 0, { z: 128, min: 3 }]], E);
  // motor: primero los que corren, después los que apuntan
  pon('peon', [[3648, 2160, 180]]);
  pon('quemado', [[4096, 1600, 180], [4128, 2352, 180], [4000, 2208, 180, H]], { grupo: 'emb', aparece: true }); pon('perro', [[4288, 2208, 180, G], [4256, 1728, 180, C]], { grupo: 'emb', aparece: true });
  pon('capataz', [[4480, 1760, 180], [4480, 2176, 180, G]], { grupo: 'emb2', aparece: true, z: 112 }); pon('peon', [[4320, 1568, 180, G], [4320, 2368, 180, H]], { grupo: 'emb2', aparece: true, z: 64 });
  // depósito: pasillos cortos y dos luces que salen de atrás de las bolsas
  pon('peon', [[1120, 2048, 0], [992, 2464, 0], [768, 2752, 0]]); pon('perro', [[672, 2432, 0], [1000, 2288, 0, H], [992, 1808, 0, G]]); pon('luzmala', [[704, 2080, 0], [1000, 2720, 0, G], [512, 2448, 0, H]]); pon('quemado', [[1344, 2720, 200, G], [544, 2784, 0, H]]);
  // oficina
  pon('capataz', [[2560, 3216, 180]], { z: 128 }); pon('peon', [[1920, 2976, 180, { min: 1 }]], { z: 128 });
  // relevo: entra a la sala cuando frena la prensa
  pon('quemado', [[2560, 1888, 90], [3136, 2240, 90, G]], { grupo: 'relevo', aparece: true }); pon('capataz', [[2560, 1776, 90, { min: 1 }]], { grupo: 'relevo', aparece: true, z: 256 }); pon('perro', [[2848, 1700, 90, C]], { grupo: 'relevo', aparece: true });
  // bagacera
  M.cosa('almamula', 3264, 3120, { ang: 0, min: 1 }); M.cosa('mayordomo', 4224, 3328, { ang: 250, z: 144 }); pon('capataz', [[4000, 3328, 250, H], [4400, 3328, 250, C]], { z: 144 }); pon('perro', [[4160, 3088, 200], [4480, 3088, 200], [4400, 2560, 180, G]]); pon('peon', [[3840, 2656, 180], [4192, 2784, 180], [3744, 3136, 270, H]]); pon('luzmala', [[4480, 2816, 180, C]]);
  // galería
  pon('peon', [[4448, 3616, 180], [3456, 3488, 0], [3040, 3680, 0, G]]); pon('capataz', [[2624, 3488, 0, G]]); pon('quemado', [[3072, 3488, 0, G], [3456, 3680, 0, C]]);

  // ================= puntos de guardado, botín =================
  pon('fogon', [[1696, 1248], [3088, 1664], [1668, 2064], [3552, 2720]]);
  M.cosa('w_remachadora', 3632, 1856);
  pon('w_trabuco', [[1500, 1504, 0, { max: 1 }]]);
  pon('balas_c', [[3040, 1504], [3664, 2560]]); pon('balas', [[1024, 700], [1300, 1100], [2096, 1664, 0, { z: 128 }], [3536, 1408]]);
  pon('metralla', [[1488, 1056], [640, 2768]]); pon('metralla_c', [[3984, 2976]]);
  pon('remaches', [[3552, 1712], [3520, 2240], [2208, 3264, 0, { z: 128 }], [3328, 2752, 0, { z: 128 }], [4320, 3568, 0, { max: 1 }]]); pon('remaches_c', [[4224, 2000, 0, { z: -80 }]]);
  pon('locro', [[2112, 1504], [3552, 2112], [1424, 2176], [3600, 1152], [1700, 2752, 0, { z: 128 }], [2816, 3168, 0, { z: 128 }], [4416, 3488]]); pon('guarapo', [[1144, 1504], [1392, 704], [1440, 704], [2976, 1504], [2304, 640], [3040, 1696], [3312, 1664], [3312, 1728], [4480, 1568], [4480, 2368], [1328, 2944], [1424, 2944], [3536, 2800], [4544, 2560], [3392, 3680]]);
  pon('tableta', [[1728, 976], [1824, 976], [1968, 2416], [2560, 2416], [2992, 2416], [512, 2048], [1120, 2688], [4544, 2944], [3520, 3488], [3400, 3488]]); pon('chapita', [[2000, 576, 0, { z: 176 }], [2720, 576, 0, { z: 176 }], [2700, 1776, 0, { z: 256 }], [2900, 1776, 0, { z: 256 }], [3840, 2096, 0, { z: -80 }], [4224, 2096, 0, { z: -80 }]]);
  M.cosa('yunta', 768, 1840); M.cosa('guardamonte', 2240, 1504); M.cosa('guardamonte', 4480, 1872, { z: 112 }); M.cosa('peto', 2432, 2160, { z: -96 }); M.cosa('mate', 2528, 2160, { z: -96 }); M.cosa('poncho', 4368, 2064, { z: -80 });
  pon('vale', [[1800, 576], [2032, 2208], [3952, 1856], [1232, 2448], [3712, 2976]]);

  // ================= luces y escenografía =================
  pon('poste_luz', [[1216, 960], [2320, 1040], [3104, 912], [1520, 1440]]); pon('antorcha', [[1056, 576], [1056, 704], [3488, 2688], [3040, 2944]]); pon('farol_pie', [[2720, 1648], [2944, 1648], [1648, 2112], [1648, 2304], [3344, 1856], [3344, 2496], [2160, 3296], [3632, 1536], [3488, 2512], [1500, 1984], [1264, 2832], [3968, 3744], [2592, 3472], [2592, 3696]]);
  pon('farol_colg', [[2528, 1888], [1824, 1664], [3232, 2208], [2496, 2736], [1408, 2208], [864, 2288], [2512, 3040], [3536, 1280], [3456, 3488], [3040, 3488], [2688, 3488], [4192, 3616], [3632, 1856]]);
  pon('carro', [[1248, 1312, 80], [3136, 1120, 10], [1936, 416, 20]]); pon('atado', [[1704, 1088], [1944, 1104], [2112, 1408], [1160, 1200], [2800, 400], [2864, 384], [2560, 720]]);
  pon('barril', [[704, 480], [704, 528], [3168, 1504], [3680, 1440], [3632, 1440], [1632, 2784], [1904, 1632], [3040, 1632]]); pon('tambor', [[2432, 1904], [2752, 2512], [3120, 1968], [1936, 2512], [3840, 1600], [4000, 2384], [3392, 3008], [4032, 2560], [4544, 3200], [4480, 3728]]);
  pon('engranajes', [[1824, 1856, 0], [3168, 1648, 0], [3520, 1664, 0], [3968, 1568, 90], [2784, 3216, 0]]); pon('valvula', [[3904, 2400, 270], [4160, 2400, 270], [1632, 1856], [2848, 2976, 180]]);
  pon('bolsas', [[1344, 1904], [1504, 1776], [1000, 2176], [704, 2688], [1200, 2624], [896, 2752], [544, 2640], [1072, 1808]]); pon('escritorio', [[2512, 3168, 270], [2208, 3072, 0]]); pon('silla', [[2512, 3216, 90], [2160, 3072, 0]]); pon('reloj', [[2848, 2912, 180]]);
  pon('sombrero', [[1660, 740], [2980, 3500], [900, 2700]]); pon('huesos', [[4352, 2016, 0, { z: -80 }], [3984, 3010], [2980, 3680], [3300, 3300]]); pon('gancho', [[2080, 2240], [2520, 2520], [2960, 1980], [3120, 2300], [3800, 1700]]); pon('cadena', [[2300, 1990], [2740, 2000], [3180, 1880], [3560, 2100], [3400, 3584], [2980, 3584]]);
  pon('vela', [[2400, 2140, 0, { z: -96 }], [744, 1800]]);
  M.calco('d_cartel_trapiche', 1824, 1568, 270, { z: 250 }); M.calco('d_cartel_peligro', 2336, 2208, 180, { z: 80 }); M.calco('d_cartel_tachos', 2272, 3584, 0, { z: 150 }); M.calco('d_cartel_salida', 3936, 3744, 180, { z: 100 });
  M.calco('d_almanaque', 2112, 3200, 0, { z: 60 }); M.calco('d_planilla', 2320, 3328, 270, { z: 60 }); M.calco('d_tiza_golondrina', 672, 440, 0, { z: 56 }); M.calco('d_tiza_flecha', 2384, 2464, 270, { z: 50 }); M.calco('d_tiza_poraca', 1536, 1840, 180); M.calco('d_tiza_diez', 1248, 2976, 0); M.calco('d_flecha_der', 3392, 2464, 180, { z: 64 }); M.calco('d_zarpazo0', 3008, 3088, 0); M.calco('d_tiza_nobajes', 4000, 2128, 270, { z: 40 });
  [[1700, 760, 0], [2560, 940, 1], [3200, 2320, 2], [2420, 2620, 0], [3760, 2180, 1], [760, 2440, 2], [3500, 3000, 0]].forEach(([x, y, k]) => M.mancha('d_mancha' + k, x, y)); M.mancha('d_charco0', 2256, 2000); M.mancha('d_quemado', 4368, 1800);
  M.sonido('cinta', 1824, 1400, 0.8); M.sonido('maquina', 2480, 2200, 1); M.sonido('vapor', 3950, 1850, 0.9); M.sonido('fuego', 4500, 1968, 0.7); M.sonido('melaza', 2480, 2416, 0.5); M.sonido('viento', 3900, 3050, 0.7); M.sonido('grillos', 1400, 500, 0.6); M.sonido('cinta', 3200, 3584, 0.8); M.sonido('maquina', 3200, 3584, 0.5);
  void dif;
}
