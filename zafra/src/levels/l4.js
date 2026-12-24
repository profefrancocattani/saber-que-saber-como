// ---------- nivel 4: La casa del patrón ----------
// Jardín al sur, chalet de dos plantas al norte. El hall es el nudo: de ahí se ve todo lo que está cerrado.
//   ficha de cobre  (invernadero, por comedor, cocina y patio)   -> salón de baile
//   ficha de hueso  (dormitorio principal, por la planta alta)   -> despacho, en el palco del salón
//   ficha de verdín (despacho)                                   -> bodega y túnel
// Alturas: 0 la planta baja, 128 la planta alta, -112 y -176 la bodega.
NIVEL({
  id: 'l4', nombre: 'La casa del patrón', lugar: 'El chalet · 02:10', cielo: 'CIELO_LUNA', musica: 'l4', portada: [],
  antes: [
    'Salís del ingenio por el portón de los jardineros. Adelante está el chalet, con todas las ventanas encendidas.',
    'En la cuadrilla se decía que el patrón anota a los entregados en una planilla y que la guarda en su despacho, bajo llave.',
    'Desde el salón llega un vals. La señora de la casa murió en 1919 y todavía baja a bailar.',
  ],
  vistas: [[2520, 640, 104, 1.52, 0.10, 0.12], [2400, 2760, 236, 1.15, -0.10, 0.16]],
  crear(M, dif) {
    // ================= herramientas de dibujo =================
    const R = (x, y, w, h) => M.rect(x, y, w, h), ALTA = 128;
    const columna = (x, y, r, tex, n = 8) => { const p = M.ngon(x, y, r, n, 180 / n); M.hueco(p); p.forEach((a, i) => M.pared(a, p[(i + 1) % n], { tex })); };
    const baranda = (x1, y1, x2, y2, z = ALTA) => M.linea([x1, y1], [x2, y2], { tex: 'BARANDA', alto: 36, z, bala: false });
    const reja = (x1, y1, x2, y2, alto) => M.linea([x1, y1], [x2, y2], { tex: 'REJA', alto, bala: false });
    // puerta de 16 metida en el centro de una pared de 32 o 96: la hoja queda en el medio de una celda
    const vano = (id, x, y, w, h, p = {}, q = {}) => {
      const f = p.f ?? 0; M.sec('u' + id, R(x, y, w, h), { f, c: f + 128, w: 'MADERA', l: 130, ...q });
      M.puerta(id, q.eje === 'x' || (!q.eje && w > h) ? R(x, y + h / 2 - 8, w, 16) : R(x + w / 2 - 8, y, 16, h), p);
    };
    // cambia el dibujo de un tramo de pared: nicho de 8 de hondo contra el vacío
    const nicho = (x, y, w, h, o) => M.sec('nicho', R(x, y, w, h), o);
    // mueble macizo hasta el techo
    const mueble = (x, y, w, h, tex) => { const p = R(x, y, w, h); M.hueco(p); p.forEach((a, i) => M.pared(a, p[(i + 1) % 4], { tex })); };
    // chimenea de salón: hueco bajo con brasas
    const hogar = (x, y, w, h, z, o) => M.sec('hogar', R(x, y, w, h), { ...o, f: z + 8, c: z + 72, ft: 'BRASAS', w: 'LADRILLO_H', wl: 'LOSA', l: 236, fx: 'fuego' });
    // ventana en una pared horizontal de 32, con reja: se ve y se tira a través
    const ventanaS = (x, y, w, f, c, o = {}) => { M.sec('ventana', R(x, y, w, 32), { f, c, w: 'MADERA', l: 170, ...o }); reja(x, y + 16, x + w, y + 16, c - f); };

    // ================= 1. jardín =================
    const JAR = { f: 0, c: 640, ct: 'CIELO', muro: 144, ft: 'PASTO', w: 'LADRILLO', wl: 'PIEDRA', l: 112 };
    M.base(JAR);
    M.sec('jardin', [[768, 192], [4832, 192], [4960, 320], [4960, 1632], [4192, 1632], [4192, 1664], [1184, 1664], [1184, 2016], [736, 2016], [640, 1920], [640, 320]], JAR);
    M.sec('porton', R(2560, 32, 256, 160), { ...JAR, ft: 'LAJA', muro: 176, l: 136 });
    // avenida, plaza de la fuente y senderos
    M.sec('avenida', R(2592, 192, 192, 1312), { ...JAR, ft: 'LAJA', l: 134 });
    M.sec('sendero_o', R(736, 1120, 1856, 128), { ...JAR, ft: 'TIERRA', l: 118 });
    M.sec('sendero_e', R(2784, 1120, 2080, 128), { ...JAR, ft: 'TIERRA', l: 122 });
    M.sec('plaza', M.ngon(2688, 864, 336, 16, 11.25), { ...JAR, ft: 'LAJA', l: 148 });
    M.sec('brocal', M.ngon(2688, 864, 176, 16, 11.25), { ...JAR, f: 24, ft: 'LOSA', l: 170 });
    M.sec('fuente', M.ngon(2688, 864, 144, 16, 11.25), { ...JAR, f: 8, ft: 'AGUA', liq: true, l: 190, fx: 'pulso' });
    M.sec('pie_fuente', M.ngon(2688, 864, 56, 8, 22.5), { ...JAR, f: 56, ft: 'LOSA', l: 200 });
    // cercos: bajos para tirar por arriba, altos para taparse
    const cerco = (x, y, w, h, f = 40, l = 104) => M.sec('cerco', R(x, y, w, h), { ...JAR, f, ft: 'PASTO', wl: 'CANAVERAL', l });
    for (const s of [-1, 1]) for (const [y, h] of [[256, 224], [1296, 144]]) cerco(2688 + s * 144 - 16, y, 32, h, 40, 124);
    cerco(2144, 192, 48, 416, 104); cerco(2144, 800, 48, 320, 104); cerco(2144, 1248, 48, 176, 104);
    // palmar, al oeste: estanque, loma y glorieta
    M.sec('loma', M.ngon(1824, 512, 224, 12), { ...JAR, f: 16, l: 104 }); M.sec('loma2', M.ngon(1824, 512, 144, 12), { ...JAR, f: 32, l: 116 });
    M.sec('orilla', M.ngon(1376, 800, 288, 16, 0, 208), { ...JAR, f: -16, ft: 'TIERRA', l: 116 });
    M.sec('estanque', M.ngon(1376, 800, 240, 16, 0, 160), { ...JAR, f: -40, ft: 'AGUA', liq: true, l: 150 });
    M.sec('isla', M.ngon(1376, 800, 64, 8), { ...JAR, f: 8, l: 160 });
    M.sec('glorieta', M.ngon(960, 1408, 160, 8, 22.5), { ...JAR, f: 24, ft: 'TABLON', wl: 'TABLAS', l: 150 });
    // rincón 1: detrás del cerco alto del sudoeste, tapado con caña
    cerco(832, 192, 32, 256, 104); cerco(640, 448, 96, 32, 104); 
    M.sec('rincon_jardin', [[768, 192], [832, 192], [832, 448], [640, 448], [640, 320]], { ...JAR, ft: 'TIERRA', l: 96, secreto: true });
    M.linea([736, 464], [864, 464], { tex: 'CANA_R', alto: 128, pasa: true, bala: false, ve: false });
    // rosedal, al este: cantero hundido con cuatro cercos en escuadra
    M.sec('gradas', R(3232, 480, 640, 544), { ...JAR, f: -16, ft: 'LAJA', l: 124 });
    M.sec('rosedal', R(3264, 512, 576, 480), { ...JAR, f: -32, ft: 'TIERRA', l: 132 });
    for (const [x, sx] of [[3328, 1], [3776, -1]]) for (const [y, sy] of [[576, 1], [928, -1]]) M.sec('escuadra', [[x, y], [x + sx * 128, y], [x + sx * 128, y + sy * 32], [x + sx * 32, y + sy * 32], [x + sx * 32, y + sy * 112], [x, y + sy * 112]], { ...JAR, f: 16, ft: 'PASTO', wl: 'CANAVERAL', l: 128 });
    cerco(3040, 352, 32, 448, 56); cerco(4032, 192, 48, 416, 104); cerco(4032, 864, 48, 256, 104); cerco(4288, 640, 416, 48, 56); cerco(4288, 880, 416, 48, 56);
    cerco(3296, 1312, 288, 40, 56); cerco(3776, 1312, 288, 40, 56); cerco(1472, 1312, 416, 40, 56);
    // frente de la casa: vereda techada, portal y terrazas encima
    const FRE = { ...JAR, muro: 288, w: 'REVOQUE' };
    M.sec('vereda', R(1216, 1504, 2944, 160), { ...FRE, f: 16, ft: 'BALDOSA', wl: 'ESCALON_P', l: 168 });
    M.sec('portal', R(2496, 1472, 384, 192), { ...FRE, f: 16, muro: 416, ft: 'BALDOSA', wl: 'ESCALON_P', l: 214 });
    for (const x of [1216, 1472, 1728, 1984, 2240, 2880, 3136, 3392, 3648, 3904, 4128]) M.sec('pilar', R(x, 1472, 32, 32), { ...JAR, f: ALTA, ft: 'LOSA', wl: 'REVOQUE', l: 160 });
    M.escalera('ext', 992, 1536, 'e', 7, { ...FRE, ancho: 128, z0: 0, ft: 'ESCALON_P', muro: 176, l: 130 });
    M.escalera('exe', 4384, 1504, 'o', 7, { ...FRE, ancho: 128, z0: 0, ft: 'ESCALON_P', muro: 176, l: 130 });
    const terraza = { alto: ALTA, grosor: 16, ft: 'BALDOSA', ct: 'TECHO_V', tex: 'LOSA' };
    M.puente('terrazaO', R(1216, 1504, 1248, 160), terraza); M.puente('terrazaE', R(2912, 1504, 1248, 160), terraza);
    baranda(1216, 1504, 2464, 1504, 112); baranda(2464, 1504, 2464, 1664, 112); baranda(2912, 1504, 4160, 1504, 112); baranda(2912, 1504, 2912, 1664, 112);
    // ventanas encendidas del frente (el dibujo se repite en las dos plantas)
    for (const x of [1248, 1376, 1696, 1856, 2176, 2912, 3104, 3232, 3488, 3936, 4064]) nicho(x, 1664, 64, 8, { ...FRE, f: 16, w: 'VENTANA', l: 232 });

    // ================= 2. hall: escalera doble y balcón =================
    const INT = { f: 0, c: 288, ct: 'TECHO_P', ft: 'TABLON', w: 'MADERA', wl: 'MADERA', ext: 'REVOQUE', l: 116 };
    M.base({ ...INT, muro: 0 });
    M.sec('hall', R(2240, 1696, 896, 736), { ...INT, c: 384, ft: 'MOSAICO', l: 122 });
    M.sec('alfombra', R(2624, 1728, 128, 704), { ...INT, c: 384, ft: 'ALFOMBRA', l: 156 });
    for (const x of [2240, 2976]) M.escalera('eh', x, 2048, 'n', 7, { ...INT, c: 384, ancho: 160, ft: 'ALFOMBRA', wl: 'ESCALON_M', l: 138 });
    const piso1 = { alto: ALTA, grosor: 16, ft: 'TABLON', ct: 'TECHO_V', tex: 'MADERA' };
    M.puente('balcon', R(2240, 2272, 896, 160), piso1); baranda(2400, 2272, 2976, 2272);
    for (const x of [2496, 2880]) { columna(x, 1888, 32, 'LOSA'); columna(x, 2240, 24, 'LOSA'); }
    vano('p_frente', 2624, 1664, 128, 32, { tex: 'PUERTA_H', modo: 'accion', espera: 0 }, { l: 180 });
    ventanaS(2304, 1664, 128, 48, 144); ventanaS(2944, 1664, 128, 48, 144);
    vano('p_biblio', 2208, 1760, 32, 128, { tex: 'PUERTA_H' });
    vano('p_comedor', 3136, 1760, 32, 128, { tex: 'PUERTA_H' });
    M.sec('arco_o', R(2208, 2304, 32, 128), { ...INT, f: ALTA, c: 256, l: 140 });
    M.sec('arco_e', R(3136, 2304, 32, 128), { ...INT, f: ALTA, c: 256, l: 140 });

    // ================= 3. biblioteca y pasaje oculto =================
    const BIB = { ...INT, c: 256, ct: 'TECHO_V', w: 'BIBLIOTECA', l: 108 };
    M.sec('biblioteca', R(1216, 1696, 992, 576), BIB);
    M.sec('lectura', R(1824, 1760, 224, 448), { ...BIB, ft: 'ALFOMBRA', l: 146 });
    // estantes sueltos: se salta de uno a otro. Rincón 2: el último
    const estante = (id, x, y, h, o = {}) => M.sec(id, R(x, y, 64, h), { ...BIB, f: 96, ft: 'TABLON', wl: 'BIBLIOTECA', l: 128, ...o });
    estante('estante', 1408, 1888, 256); estante('estante', 1568, 1824, 256); estante('ultimo', 1728, 1888, 256, { secreto: true, l: 156 });
    M.sec('banqueta', R(1344, 1952, 64, 96), { ...BIB, f: 48, ft: 'TABLON', wl: 'MADERA', l: 130 });
    hogar(1712, 2272, 128, 24, 0, BIB);
    for (const x of [1504, 1984]) ventanaS(x, 1664, 128, 64, 112);
    vano('p_patioO', 1184, 1760, 32, 128, { tex: 'PUERTA_M', modo: 'accion', espera: 0 });
    const PAS = { ...INT, f: 0, c: 128, ft: 'TABLON', ct: 'TECHO_V', w: 'LADRILLO', wl: 'ESCALON_M', l: 88 };
    M.sec('pasaje', R(1056, 2048, 128, 192), { ...PAS, l: 150 });
    M.sec('mirilla', R(1184, 2064, 32, 64), { ...PAS, f: 32, c: 104, l: 170 }); reja(1200, 2064, 1200, 2128, 72);
    vano('p_estante', 1184, 2144, 32, 96, { tex: 'BIBLIOTECA', jamba: 'BIBLIOTECA', modo: 'accion', espera: 0 });
    M.escalera('ep', 1056, 2240, 'n', 7, { ...PAS, c: 256, ancho: 128, ft: 'ESCALON_M' });
    M.sec('pasaje_a', R(1056, 2464, 128, 576), { ...PAS, f: ALTA, c: 256, l: 96 });
    vano('p_ropero', 1184, 2912, 32, 96, { f: ALTA, tex: 'MADERA', jamba: 'MADERA' });

    // ================= 4. planta alta del oeste: dormitorios =================
    const DOR = { ...INT, f: ALTA, c: 256, w: 'EMPAPELADO', l: 112 };
    M.sec('pasillo', R(1216, 2304, 992, 128), { ...DOR, ft: 'ALFOMBRA', l: 124 });
    M.sec('costura', R(1216, 2464, 384, 416), { ...DOR, c: 320, l: 104 });
    M.sec('patrona', R(1632, 2464, 320, 416), { ...DOR, l: 116 });
    M.sec('principal', [[1216, 2912], [1952, 2912], [1952, 3488], [1792, 3488], [1728, 3584], [1440, 3584], [1376, 3488], [1216, 3488]], { ...DOR, c: 288, l: 116 });
    M.sec('bahia', [[1728, 3584], [1440, 3584], [1376, 3488], [1792, 3488]], { ...DOR, c: 288, w: 'VENTANA_C', l: 160 });
    M.sec('tapete', R(1408, 3104, 352, 384), { ...DOR, c: 288, ft: 'ALFOMBRA', l: 142 });
    M.sec('cama', R(1504, 3264, 160, 208), { ...DOR, c: 288, f: ALTA + 32, ft: 'ALFOMBRA', wl: 'MADERA', l: 184 });
    M.sec('cama_p', R(1808, 2656, 144, 176), { ...DOR, f: ALTA + 32, ft: 'ALFOMBRA', wl: 'MADERA', l: 130 });
    M.sec('baul', R(1216, 2656, 64, 64), { ...DOR, c: 320, f: ALTA + 48, ft: 'TABLON', wl: 'MADERA', l: 110 });
    M.sec('ropero_c', R(1216, 2720, 64, 128), { ...DOR, c: 320, f: ALTA + 96, ft: 'TABLON', wl: 'MADERA', l: 110 });
    const alta = { f: ALTA, tex: 'PUERTA_M' };
    vano('p_cos', 1344, 2432, 96, 32, alta); vano('p_pat', 1696, 2432, 96, 32, alta);
    vano('p_cos2', 1440, 2880, 96, 32, alta); vano('p_pat2', 1696, 2880, 96, 32, alta);
    // hacia el salón: una ventana con reja y la puerta del palco, que se abre al final del baile
    M.sec('ventana_s', R(1952, 3232, 96, 96), { ...DOR, f: 176, c: 256, l: 130 }); reja(2000, 3232, 2000, 3328, 80);
    vano('p_palcoO', 1952, 3040, 96, 96, { ...alta, modo: 'accion', espera: 0 }, { eje: 'y' });

    // ================= 5. comedor con entrepiso =================
    const COM = { ...INT, l: 112 };
    M.sec('comedor', R(3168, 1696, 992, 736), COM);
    M.sec('centro_c', R(3328, 1856, 640, 320), { ...COM, ft: 'ALFOMBRA', l: 146 });
    M.sec('mesa', R(3392, 1952, 512, 128), { ...COM, f: 40, ft: 'TABLON', l: 176 });
    M.escalera('ec', 4000, 2048, 's', 7, { ...COM, ancho: 160, ft: 'ESCALON_M', wl: 'ESCALON_M', l: 130 });
    M.sec('rellano', R(4000, 1696, 160, 128), { ...COM, f: ALTA, l: 150 });
    M.puente('entrepiso', [[3168, 2272], [3296, 2272], [3296, 1696], [4000, 1696], [4000, 2432], [3168, 2432]], piso1);
    baranda(3296, 1696, 3296, 2272); baranda(3168, 2272, 3296, 2272); baranda(4000, 2048, 4000, 2432);
    for (let i = 0; i < 7; i++) baranda(4000, 2016 - i * 32, 4000, 2048 - i * 32, ALTA - 16 * (i + 1)); // la altura se mide desde cada escalón
    for (const [x, y] of [[3264, 1920], [3264, 2240], [4000, 2208]]) M.hueco(R(x, y, 32, 32));
    M.puente('billar', R(3568, 1984, 192, 96), { alto: ALTA + 40, grosor: 40, ft: 'ALFOMBRA', ct: 'MADERA', tex: 'MADERA' });
    vano('p_ventanal', 3584, 1664, 128, 32, { f: ALTA, tex: 'PUERTA_H' }, { l: 170 });
    ventanaS(3328, 1664, 128, 48, 112); ventanaS(3776, 1664, 128, 48, 112);

    // ================= 6. cocina y patio de servicio =================
    const COC = { ...INT, c: 160, ft: 'BALDOSA', w: 'AZULEJO', wl: 'AZULEJO', l: 124 };
    M.sec('cocina', R(3424, 2464, 736, 512), COC);
    vano('p_cocina', 4032, 2432, 96, 32, { tex: 'PUERTA_M', modo: 'accion', espera: 0 });
    M.sec('mesada', R(3680, 2656, 224, 80), { ...COC, f: 48, ft: 'LOSA', l: 160 });
    M.sec('fogon_l', R(3424, 2560, 96, 160), { ...COC, l: 200, fx: 'fuego' });
    nicho(3416, 2576, 8, 128, { ...COC, c: 64, w: 'HORNO2', l: 240, fx: 'fuego' });
    vano('p_servicio', 3328, 2752, 96, 96, { tex: 'PUERTA_M', modo: 'accion', espera: 0 }, { eje: 'y', c: 112 });
    vano('p_patio', 4160, 2528, 32, 128, { tex: 'PUERTA_H' });
    vano('p_verdin', 4160, 2816, 32, 128, { tex: 'PUERTA_VERDIN', llave: 'verdin', espera: 0 }, { l: 180 });
    const PAT = { ...JAR, muro: 192, ft: 'LAJA', w: 'REVOQUE', l: 118 };
    M.sec('patio', R(4192, 2432, 768, 320), PAT);
    M.sec('charco_l', R(4192, 2496, 224, 192), { ...PAT, l: 160 });
    // rincón 5: la leñera, detrás de un tramo de empalizada
    for (const y of [2480, 2624]) nicho(4960, y, 8, 80, { ...PAT, w: 'EMPALIZADA' });
    vano('p_lena', 4960, 2560, 32, 64, { tex: 'EMPALIZADA', jamba: 'EMPALIZADA' }, { w: 'TABLAS', c: 112 });
    M.sec('lenera', R(4992, 2496, 128, 192), { ...INT, c: 112, ft: 'TIERRA', ct: 'TECHO_C', w: 'TABLAS', l: 128, secreto: true });

    // ================= 7. invernadero =================
    const INV = { ...JAR, muro: 224, ft: 'TIERRA', w: 'VENTANA_C', wl: 'LADRILLO', l: 128 };
    M.sec('invernadero', R(4224, 1664, 736, 736), INV);
    M.sec('arco_i', R(4512, 2400, 160, 32), { ...INV, f: 0, w: 'LADRILLO', l: 150 });
    M.sec('nave', R(4448, 1664, 288, 736), { ...INV, ft: 'LAJA', l: 146 });
    M.sec('pileta', R(4528, 2016, 128, 96), { ...INV, f: 32, ft: 'LOSA', l: 170 }); M.sec('pileta_a', R(4544, 2032, 96, 64), { ...INV, f: 16, ft: 'AGUA', liq: true, l: 190 });
    for (const x of [4352, 4736]) for (const [y, h] of [[1792, 192], [2112, 192]]) M.sec('cantero', R(x, y, 96, h), { ...INV, f: 40, ft: 'PASTO', l: 132 });
    // tabique de alambre al jardín, con puerta que se abre desde adentro
    M.sec('murete', R(4224, 1632, 736, 32), { ...INV, f: 40, ft: 'LOSA', l: 140 }); M.linea([4224, 1648], [4960, 1648], { tex: 'ALAMBRADO', alto: 128, bala: false });
    for (const x of [4496, 4672]) M.hueco(R(x, 1632, 48, 32));
    M.sec('up_inv', R(4544, 1632, 128, 32), { ...INV, l: 170 }); M.puerta('p_inv', R(4544, 1640, 128, 16), { tex: 'PORTON', modo: 'accion', espera: 0 });
    for (const y of [1760, 1952, 2144, 2336]) M.puente('viga', R(4224, y, 736, 16), { alto: 216, grosor: 12, ft: 'HIERRO', ct: 'HIERRO', tex: 'HIERRO' });

    // ================= 8. salón de baile =================
    const SAL = { ...INT, c: 448, ft: 'MOSAICO', w: 'EMPAPELADO', l: 128, tag: 'baile' };
    M.sec('salon', R(2048, 2528, 1280, 1088), SAL);
    M.sec('ronda', M.ngon(2688, 3136, 400, 16, 11.25), { ...SAL, l: 150 });
    M.sec('pista', M.ngon(2688, 3136, 336, 16, 11.25), { ...SAL, f: -16, wl: 'LOSA', l: 176 });
    // sillones contra la pista: cobertura de media altura para los dos bandos
    for (const x of [2344, 2904]) for (const y of [2832, 3400]) M.sec('sillon', R(x, y, 128, 40), { ...SAL, f: 48, ft: 'ALFOMBRA', wl: 'MADERA', l: 150 });
    M.sec('grada', R(2560, 3584, 256, 32), { ...SAL, f: 24, wl: 'ESCALON_M' });
    M.sec('tarima', R(2400, 3616, 576, 192), { ...SAL, f: 48, c: 320, ft: 'TABLON', w: 'VENTANA_C', wl: 'MADERA', l: 168 });
    for (const x of [2048, 3168]) M.escalera('es', x, 3264, 'n', 7, { ...SAL, ancho: 160, z0: ALTA, dz: -16, ft: 'ALFOMBRA', wl: 'ESCALON_M', l: 138 });
    M.puente('palco', [[2048, 2528], [3328, 2528], [3328, 3264], [3168, 3264], [3168, 2688], [2208, 2688], [2208, 3264], [2048, 3264]], piso1);
    baranda(2208, 2688, 2208, 3264); baranda(3168, 2688, 3168, 3264); baranda(2208, 2688, 3168, 2688);
    for (const x of [2240, 3136]) for (const y of [2720, 2976, 3232]) columna(x, y, 32, 'LOSA');
    for (const x of [2496, 2880]) columna(x, 2720, 32, 'LOSA');
    M.puente('arana', M.ngon(2688, 3136, 72, 12), { alto: 336, grosor: 16, ft: 'COBRE', ct: 'LUZ', tex: 'COBRE' });
    for (const x of [2080, 2240, 3008, 3168]) nicho(x, 3616, 128, 8, { ...SAL, c: 320, w: 'VENTANA_C', l: 170 });
    vano('p_cobre', 2624, 2432, 128, 96, { tex: 'PUERTA_COBRE', llave: 'cobre' }, { c: 112, l: 180, eje: 'x' });
    vano('p_palcoS', 2304, 2432, 96, 96, { ...alta, modo: 'accion', espera: 0 }, { eje: 'x' });
    M.sec('mirador', R(2880, 2432, 192, 96), { ...INT, f: 176, c: 256, l: 150 }); reja(2880, 2480, 3072, 2480, 80);

    // ================= 9. despacho =================
    const DES = { ...INT, f: ALTA, l: 116 };
    M.sec('despacho', [[3424, 3072], [4032, 3072], [4032, 3520], [3904, 3648], [3424, 3648]], DES);
    M.sec('despacho_l', R(3552, 3200, 352, 320), { ...DES, ft: 'ALFOMBRA', l: 152 });
    vano('p_hueso', 3328, 3104, 96, 96, { f: ALTA, tex: 'PUERTA_HUESO', llave: 'hueso', espera: 0 }, { eje: 'y', l: 180 });
    M.sec('estrado', R(3616, 3424, 256, 224), { ...DES, f: ALTA + 16, wl: 'MADERA', l: 170 });
    mueble(3520, 3072, 96, 48, 'BIBLIOTECA'); mueble(3792, 3072, 160, 48, 'BIBLIOTECA'); mueble(3984, 3120, 48, 128, 'BIBLIOTECA'); mueble(3984, 3344, 48, 128, 'BIBLIOTECA');
    hogar(3384, 3360, 40, 112, ALTA, DES); M.sec('hogar_l', R(3424, 3328, 96, 176), { ...DES, l: 190, fx: 'fuego' });
    // segunda hoja: espera a que termine el baile, así quien juega no sale del salón con La Viuda viva
    M.puerta('p_vals', R(3400, 3104, 16, 96), { f: ALTA, tex: 'PUERTA_M', modo: 'accion', espera: 0 });
    // montaplatos: se baja de un salto a la cocina y no se vuelve
    M.sec('montaplatos', R(3648, 2976, 96, 96), { ...INT, f: 0, c: 256, w: 'AZULEJO', wl: 'AZULEJO', l: 170 });
    // rincón 3: la caja fuerte, detrás de la boiserie
    vano('p_caja', 3552, 3648, 96, 32, { f: ALTA, tex: 'MADERA', jamba: 'MADERA', modo: 'accion', espera: 0 });
    M.sec('caja_fuerte', R(3520, 3680, 160, 96), { ...DES, c: 240, w: 'HIERRO', ft: 'CHAPA_P', l: 120, secreto: true });

    // ================= 10. bodega, túnel y salida =================
    const BOD = { f: -176, c: 32, ft: 'LAJA', ct: 'TECHO_H', w: 'PIEDRA', wl: 'PIEDRA', l: 128 };
    M.sec('antebodega', R(4192, 2784, 128, 192), { ...BOD, f: 0, c: 144, w: 'LADRILLO', l: 130 });
    M.escalera('eb', 4192, 2976, 'n', 7, { ...BOD, c: 96, ancho: 128, z0: 0, dz: -16, ft: 'ESCALON_P', w: 'LADRILLO', l: 112 });
    M.sec('altillo', R(4096, 3200, 928, 192), { ...BOD, f: -112, ft: 'TABLON', l: 146 });
    M.sec('bodega', [[4096, 3392], [5024, 3392], [5024, 4064], [4896, 4192], [4096, 4192]], BOD);
    M.sec('bodega_l', M.ngon(4544, 3808, 160, 12), { ...BOD, l: 184 });
    for (const x of [4096, 4896]) M.escalera('ea', x, 3392, 'n', 3, { ...BOD, ancho: 128, z0: -112, dz: -16, ft: 'ESCALON_P', l: 116 });
    baranda(4224, 3392, 4896, 3392, 64);
    // cubas de roble. Rincón 4: la del fondo está vacía y tiene una boca del lado del este
    const cuba = (x, y) => columna(x, y, 96, 'TABLAS', 12);
    cuba(4320, 3648); cuba(4768, 3616); cuba(4384, 4000); cuba(4736, 3968);
    M.sec('cuba_h', M.ngon(4736, 3968, 72, 8, 22.5), { ...BOD, c: -64, ft: 'TABLON', w: 'TABLAS', l: 140, secreto: true }); M.sec('cuba_b', R(4784, 3936, 56, 64), { ...BOD, c: -96, w: 'TABLAS', l: 150 });
    vano('p_tunel', 4064, 3968, 32, 128, { f: -176, tex: 'PUERTA_H' }, { w: 'PIEDRA' });
    const TUN = { ...BOD, c: -40, w: 'LADRILLO_H', ft: 'TIERRA', l: 96 };
    M.sec('tunel', [[4064, 3968], [4064, 4096], [3584, 4096], [3584, 4320], [3456, 4320], [3456, 3968]], TUN);
    M.sec('tunel_l', R(3456, 3968, 128, 128), { ...TUN, l: 150 });
    M.sec('boca', R(3328, 4320, 384, 192), { ...TUN, c: -24, l: 170 });
    nicho(3456, 4512, 128, 8, { ...TUN, c: -48, w: 'PORTON', l: 236 }); // el portón del sótano, al fondo y con luz

    poblar(M, dif);
  },
});

// enemigos, botín, luces y escenografía
function poblar(M, dif) {
  const ALTA = 128, R = (x, y, w, h) => M.rect(x, y, w, h), C = (t, x, y, ang = 0, p = {}) => M.cosa(t, x, y, { ang, ...p }), varios = (t, l, p = {}) => l.forEach(([x, y, a]) => C(t, x, y, a, p));
  M.inicio(2688, 96, 90);
  C('ficha_cobre', 4592, 1744); C('ficha_hueso', 1584, 3360); C('ficha_verdin', 3744, 3440); C('w_farol', 1120, 2096);

  // ---- mecanismos ----
  M.palanca('b_estante', 1312, 1696, 90, { tex: 'd_boton', accion: [['abrir', 'p_estante', 'queda'], ['mensaje', 'Un estante se corre al fondo.', 4]] });
  M.palanca('b_pasaje', 1056, 2192, 0, { accion: [['abrir', 'p_estante', 'queda']] });
  M.palanca('pal_patio', 1216, 1936, 0, { accion: [['abrir', 'p_patioO', 'queda'], ['mensaje', 'Se abre la puerta al palmar.', 3]] });
  M.palanca('pal_inv', 4520, 1664, 90, { accion: [['abrir', 'p_inv', 'queda'], ['mensaje', 'Se abre el portón al jardín.', 3]] });
  M.palanca('b_caja', 4032, 3296, 180, { tex: 'd_boton', accion: [['abrir', 'p_caja', 'queda'], ['mensaje', 'Suena un resorte en la pared del norte.', 4]] });
  // el baile
  M.zona(R(2048, 2944, 1280, 96), { accion: [['cerrar', 'p_cobre'], ['luz', 'baile', 72, 'pulso'], ['musica', 'jefe'], ['temblor', 1], ['mensaje', 'Las velas se apagan. Alguien baja a bailar.', 4], ['esperar', 1], ['despertar', 'viuda'], ['esperar', 3], ['despertar', 'corte']] });
  M.alMorir('viuda', [['luz', 'baile', 140, ''], ['musica', 'l4'], ['abrir', 'p_cobre', 'queda'], ['abrir', 'p_palcoS', 'queda'], ['abrir', 'p_palcoO', 'queda'], ['abrir', 'p_servicio', 'queda'], ['abrir', 'p_vals', 'queda'], ['mensaje', 'Terminó el vals. La casa se abre.', 4]]);
  C('viuda', 2688, 3712, 270, { grupo: 'viuda', aparece: true });
  // salida
  M.zona(R(3360, 4384, 320, 112), { accion: [['salir']] });
  varios('fogon', [[2768, 1610], [1560, 2520], [4080, 2580], [3480, 3240]]);

  // ---- enemigos: lista de [x, y, ángulo, dificultad mínima, z] ----
  const E = (t, l, p = {}) => l.forEach(([x, y, a, min = 0, z]) => C(t, x, y, a, { ...(min ? { min } : {}), ...(z ? { z } : {}), ...p }));
  // jardín: perros en el rosedal, luces en el palmar, tiradores en las terrazas
  E('perro', [[3552, 880, 200], [3456, 656, 200, 1], [4460, 780, 200], [2400, 1344, 270, 2]], { emboscada: true });
  E('luzmala', [[1200, 940, 330], [1120, 640, 20], [1560, 440, 60, 1], [1700, 980, 0, 2], [960, 1408, 0, 3]], { emboscada: true });
  E('capataz', [[2240, 1590, 300, 0, ALTA], [3100, 1590, 240, 2, ALTA], [4000, 1590, 220, 2, ALTA], [1408, 1590, 300, 3, ALTA]]); E('peon', [[4500, 1080, 180, 1]]);
  // la guardia del portal: cuando cae, la puerta principal queda abierta
  const guardia = { grupo: 'guardia' };
  E('capataz', [[2688, 1590, 270]], guardia); E('peon', [[2624, 1360, 270], [2776, 1400, 270, 1]], guardia);
  M.alMorir('guardia', [['abrir', 'p_frente', 'queda'], ['mensaje', 'Cayó la guardia. La puerta principal cede.', 4]]);
  // puertas adentro, cada cuarto espera a verte: el ruido del hall no levanta toda la casa
  const quietos = { emboscada: true };
  // hall
  E('capataz', [[2560, 2352, 270, 0, ALTA], [2816, 2352, 270, 2, ALTA], [3056, 2352, 230, 3, ALTA]], quietos);
  E('peon', [[2448, 2000, 270], [2928, 2000, 270], [2624, 2350, 270, 2]], quietos); E('mayordomo', [[2820, 2390, 270, 1]], quietos);
  // biblioteca y pasaje
  E('peon', [[1984, 2200, 270], [1540, 2200, 340], [1290, 1810, 0, 1]], quietos); E('capataz', [[1760, 2200, 290, 1]], quietos); E('luzmala', [[1120, 2700, 270, 1]], quietos); E('quemado', [[1300, 2210, 0, 3]], quietos);
  // dormitorios
  E('capataz', [[1290, 2368, 0]], quietos); E('peon', [[1720, 2720, 270], [1560, 2368, 0, 2]], quietos); E('quemado', [[1420, 2700, 270, 1]], quietos); E('mayordomo', [[1840, 3400, 220, 1]], quietos); E('capataz', [[1290, 3400, 320, 3]], quietos);
  M.zona(R(1408, 3104, 352, 480), { si: 'ficha:hueso', accion: [['sonido', 'puerta_abre'], ['mensaje', 'Pasos en el corredor.', 3], ['despertar', 'amb_h']] });
  E('capataz', [[1420, 2580, 90]], { grupo: 'amb_h', aparece: true }); E('peon', [[1290, 2970, 60, 1]], { grupo: 'amb_h', aparece: true }); E('quemado', [[1720, 2540, 90]], { grupo: 'amb_h', aparece: true }); E('mayordomo', [[1500, 2368, 0, 3]], { grupo: 'amb_h', aparece: true }); E('peon', [[1860, 2980, 120, 3]], { grupo: 'amb_h', aparece: true });
  // comedor y cocina
  E('peon', [[3420, 1810, 180], [3620, 2140, 200], [3930, 2290, 200, 1], [3210, 2210, 270, 3]], { grupo: 'mesa' });
  M.alMorir('mesa', [['abrir', 'p_cocina', 'queda'], ['mensaje', 'Se destraba la puerta de la cocina.', 4]]); E('capataz', [[3600, 2350, 210, 0, ALTA], [3860, 1790, 200, 1, ALTA]]); E('mayordomo', [[3936, 1900, 180, 3]]);
  E('quemado', [[3580, 2820, 20], [3640, 2540, 0, 1]], quietos); E('peon', [[3960, 2880, 270, 2]], quietos);
  // patio e invernadero
  E('perro', [[4860, 2590, 180], [4740, 2690, 180, 2], [4480, 2490, 180, 3]], quietos);
  E('almamula', [[4592, 1880, 90]], quietos); E('luzmala', [[4290, 1730, 60], [4890, 1730, 120, 3]], quietos); E('peon', [[4290, 2040, 90, 3]], quietos);
  M.zona(R(4448, 1664, 288, 224), { si: 'ficha:cobre', accion: [['sonido', 'perro_ve'], ['mensaje', 'Ladridos en el jardín.', 3], ['despertar', 'amb_c']] });
  E('perro', [[4320, 1380, 60], [4600, 1260, 90, 3], [4820, 1340, 110, 2]], { grupo: 'amb_c', aparece: true }); E('capataz', [[3960, 1590, 340, 1, ALTA]], { grupo: 'amb_c', aparece: true });
  // el baile: una pareja que gira y, después, la corte de La Viuda
  E('peon', [[2650, 3136, 0], [2728, 3136, 180, 1]]);
  E('viuda', [[2540, 3700, 280, 3]], { grupo: 'viuda', aparece: true });
  const corte = { grupo: 'corte', aparece: true };
  E('peon', [[2110, 3550, 330], [3266, 3550, 210, 2]], corte); E('capataz', [[3248, 2900, 200, 2, ALTA], [2128, 2900, 340, 3, ALTA]], corte); E('quemado', [[2920, 3690, 230, 2]], corte);
  // con la ficha de verdín en la mano, la casa se da por enterada
  M.zona(R(3552, 3200, 352, 320), { si: 'ficha:verdin', accion: [['mensaje', 'Abajo se mueven muebles.', 3], ['despertar', 'amb_v']] });
  const casa = { grupo: 'amb_v', aparece: true };
  E('mayordomo', [[3620, 2560, 60]], casa); E('capataz', [[3248, 2760, 90, 0, ALTA], [3960, 2880, 180, 1]], casa); E('peon', [[2900, 2900, 40]], casa); E('perro', [[2500, 3300, 0, 2]], casa); E('quemado', [[3500, 2500, 60, 3]], casa);
  // bodega y túnel
  E('perro', [[4544, 3860, 90], [4240, 4110, 60]]); E('peon', [[4560, 3540, 90], [4930, 3800, 120]]); E('capataz', [[4550, 4140, 90]]); E('mayordomo', [[4170, 3860, 60, 1]]); E('quemado', [[4920, 4050, 120, 2]]);
  E('peon', [[3520, 4030, 0]]); E('luzmala', [[2080, 1800, 0, 1]], quietos);

  // ---- botín ----
  varios('vale', [[2688, 864], [1760, 2016], [1248, 2784], [3560, 3730], [4736, 3968]]); C('vale', 2420, 1580, 0, { z: ALTA });
  C('peto', 5060, 2560); C('locro', 5060, 2620); C('guardamonte', 2688, 3660); C('guardamonte', 2688, 2200); C('guardamonte', 4256, 2850); C('guardamonte', 1584, 3180); C('peto', 3640, 3730); C('guardamonte', 1300, 1580, 0, { z: ALTA }); C('metralla', 700, 380); C('mate', 750, 260); C('melaza', 4736, 3930); C('poncho', 1830, 2510);
  varios('chapita', [[1350, 780], [1400, 780], [1824, 480], [960, 1370], [2300, 1720], [3080, 1720], [3700, 3240], [3800, 3240], [1300, 3000], [4900, 2700], [1600, 1940]]);
  varios('locro', [[2560, 3680], [2816, 3680], [1900, 2368], [960, 1430], [1250, 2230], [4060, 2300], [3720, 2690], [4850, 3300], [1840, 2700]]);
  C('guarapo', 2270, 2400, 0, { z: ALTA }); C('locro', 3106, 2400, 0, { z: ALTA }); varios('guarapo', [[3100, 3560], [3100, 3590], [1830, 560], [3552, 752], [2270, 3590], [2290, 1880], [3790, 2690], [4400, 1880], [2270, 3560], [3590, 3300], [3590, 3340], [4900, 2500], [2740, 3750], [2640, 3750], [4290, 2900]]);
  varios('tableta', [[2600, 700], [2776, 700], [2688, 600], [1296, 3540 - 80], [4160, 3300], [4200, 3300], [4240, 3300]]);
  varios('balas', [[2480, 1560], [4500, 780], [3080, 1880], [1680, 1740], [3230, 2190], [4240, 2700], [3940, 3180], [4400, 3300]]); varios('balas_c', [[2600, 3740]]);
  varios('metralla', [[2640, 3780], [3552, 620], [1560, 2230], [4130, 2390], [4400, 2200], [4700, 3300]]);
  varios('remaches', [[2900, 2380], [1300, 2500], [3270, 3540], [2736, 3770]]); C('remaches_c', 3990, 2920); C('remaches', 3400, 1740, 0, { z: ALTA });
  varios('melaza', [[1850, 3260], [4784, 1900], [3480, 3120]]); varios('centella', [[1120, 2160], [1120, 2920], [2780, 3700], [4290, 2340]]);

  // ---- luces y escenografía ----
  for (const s of [-1, 1]) { varios('farol_pie', [[2688 + s * 144, 512], [2688 + s * 144, 1264], [2688 + s * 144, 1490]]); varios('estatua', [[2688 + s * 240, 620], [2688 + s * 240, 1108]]); C('palma', 2688 + s * 144, 224); }
  varios('palma', [[1100, 560], [1240, 460], [1560, 560], [1640, 760], [1660, 900], [1080, 960], [1220, 1060], [1500, 1060], [1980, 700], [1940, 300], [1560, 300], [900, 700], [860, 1000], [1376, 830], [1900, 1000], [1300, 1400]]);
  varios('arbol', [[720, 1800], [820, 1960], [1080, 1960], [4760, 300], [4860, 520], [3100, 260], [3900, 280]]);
  varios('estatua', [[3552, 816], [3300, 440], [3804, 440], [3300, 1060], [3804, 1060], [4380, 1200], [4820, 1200]]); varios('maceta', [[1960, 1360], [2080, 1360], [3650, 1332], [3710, 1332], [4120, 1360], [2520, 1640], [2856, 1640]]);
  varios('farol_pie', [[1824, 560], [4300, 1060], [4300, 1580], [1060, 1500], [3552, 460], [780, 1500]]); varios('sombrero', [[1376, 760]]); varios('huesos', [[720, 300], [3700, 900], [4800, 2050], [3480, 4400]]);
  // hall y biblioteca
  varios('candelabro', [[2420, 2030], [2956, 2030], [2580, 2400], [2796, 2400]]); C('reloj', 2270, 1990, 0); varios('maceta', [[2270, 1910], [3106, 1910], [2560, 1720], [2816, 1720]]);
  varios('farol_colg', [[2688, 2340], [1776, 1980], [1300, 1840], [2060, 1900], [3480, 2016], [3808, 2016], [3790, 2700], [3520, 2850], [2128, 3000], [3248, 3000], [2400, 2600], [2976, 2600], [1400, 2368], [2000, 2368], [1400, 2640], [1500, 3000], [4256, 2860], [4300, 3290], [4820, 3290], [4544, 3808], [3520, 4032], [3520, 4400]]);
  C('escritorio', 1290, 2110, 0); varios('silla', [[1340, 1800], [1760, 1800], [1790, 2160]]); varios('vela', [[1760, 1910], [1440, 1910], [1600, 1850], [1070, 2060], [1070, 2500], [1170, 2820], [1070, 3000]]);
  // comedor, cocina y patio
  varios('candelabro', [[3456, 2016], [3840, 2016], [3200, 1720], [4130, 2100]]); varios('silla', [[3440, 1920], [3540, 1920], [3740, 1920], [3840, 1920], [3440, 2110], [3540, 2110], [3740, 2110], [3840, 2110]]); C('reloj', 3200, 2400, 0);
  varios('barril', [[3450, 2490], [3490, 2490], [4130, 2700], [4130, 2740], [4230, 2730], [4930, 2460], [4210, 2800]]); varios('bolsas', [[3850, 2500], [3900, 2500], [3450, 2950]]); varios('atado', [[4700, 2460], [4740, 2460], [5080, 2520], [5080, 2660]]); C('carro', 4800, 2470); C('antorcha', 4210, 2590); C('antorcha', 4940, 2720); C('tambor', 4420, 2720);
  // invernadero
  varios('maceta', [[4250, 1800], [4250, 1900], [4250, 2100], [4250, 2240], [4930, 1850], [4930, 1950], [4930, 2150], [4470, 1700], [4470, 2370], [4714, 2370]]); varios('cania', [[4400, 1820], [4400, 1940], [4784, 1830], [4400, 2140], [4400, 2270], [4784, 2280], [4784, 1960]]); varios('farol_pie', [[4470, 2000], [4714, 1720]]); varios('palma', [[4270, 2370], [4930, 1690]]);
  varios('maceta', [[3330, 2400], [3970, 2400]], { z: ALTA }); varios('silla', [[3500, 2030], [3830, 2030]], { z: ALTA }); C('reloj', 3700, 2405, 270, { z: ALTA }); C('estatua', 3340, 1740, 0, { z: ALTA }); C('estatua', 4120, 1730, 90);
  // dormitorios
  varios('candelabro', [[1480, 3240], [1688, 3240], [1900, 2850], [1240, 3460]]); varios('silla', [[1300, 2600], [1380, 2600], [1700, 2860], [1330, 3120]]); C('reloj', 1240, 3160, 0); C('escritorio', 1560, 2800, 180); C('maceta', 1240, 2330); C('maceta', 2180, 2330);
  // salón, despacho y bodega
  varios('candelabro', [[2240, 3040], [3136, 3040], [2420, 3640], [2956, 3640], [2090, 3590], [3286, 3590], [2600, 2560], [2780, 2560]]); varios('silla', [[2090, 2900], [2090, 2960], [3290, 2700], [3290, 2760], [2470, 3760], [2530, 3770], [2860, 3770], [2920, 3760]]); C('reloj', 2690, 3785, 270);
  C('escritorio', 3744, 3500, 270); C('silla', 3744, 3580, 270); varios('candelabro', [[3600, 3220], [3880, 3220], [3700, 3620]]); C('maceta', 3460, 3610); varios('vela', [[3530, 3700], [3670, 3760], [4736, 4010]]);
  varios('barril', [[4120, 3230], [4160, 3230], [4990, 3230], [4990, 3270], [4130, 4150], [4170, 4150], [4210, 4150], [4990, 3900], [4990, 3940], [4800, 4150]]); varios('tambor', [[4544, 3420], [4440, 3830], [4900, 4000]]); varios('antorcha', [[4110, 3940], [4110, 4124], [4544, 4176], [5010, 3620]]); varios('cadena', [[3600, 4030], [3520, 4200]]); varios('antorcha', [[3350, 4340], [3690, 4340]]);

  // ---- calcos (z se mide desde el piso de cada cuarto) ----
  M.calco('d_cartel_administracion', 2560, 1664, 270, { z: 110 }); M.calco('d_tiza_golondrina', 2560, 120, 0, { z: 56 }); M.calco('d_tiza_flecha', 832, 300, 0, { z: 50 });
  for (const [x, y, a] of [[2400, 1696, 90], [2976, 1696, 90], [3136, 1960, 180], [2240, 1960, 0]]) M.calco('d_retrato', x, y, a, { z: 80 });
  M.calco('d_retrato', 1300, 2304, 90, { z: 60 }); M.calco('d_retrato', 1900, 2304, 90, { z: 60 }); M.calco('d_retrato', 1216, 3300, 0, { z: 60 });
  M.calco('d_planilla', 3728, 3648, 270, { z: 54, esc: 1.5 }); M.calco('d_planilla', 3808, 3648, 270, { z: 54, esc: 1.5 }); M.calco('d_retrato', 3440, 3648, 270, { z: 70, esc: 1.4 }); M.calco('d_almanaque', 4032, 3400, 180, { z: 56 }); M.calco('d_zarpazo0', 3520, 3648, 270, { z: 40 });
  M.calco('d_almanaque', 3900, 2464, 90, { z: 60 }); M.calco('d_zarpazo1', 4960, 2540, 180, { z: 40 }); M.calco('d_tiza_nobajes', 4192, 2900, 0, { z: 60 }); M.calco('d_tiza_diez', 4064, 4192 - 60, 180, { z: 56 });
  M.calco('d_cartel_sotano', 4096, 3900, 0, { z: 90 }); M.calco('d_flecha_izq', 4096, 3840, 0, { z: 90 }); M.calco('d_cartel_sotano', 3400, 4512, 270, { z: 76 }); M.calco('d_cartel_sotano', 3640, 4512, 270, { z: 76 }); M.calco('d_tiza_poraca', 1056, 2300, 0, { z: 90 });
  M.mancha('d_charco0', 4592, 2300); M.mancha('d_mancha1', 2300, 3400); M.mancha('d_mancha0', 4300, 3560); M.mancha('d_mancha2', 3850, 2850); M.mancha('d_charco1', 1500, 2700);
  M.sonido('grillos', 1376, 800, 0.9); M.sonido('grillos', 3552, 760, 0.7); M.sonido('viento', 2688, 1500, 0.6); M.sonido('fuego', 3440, 2640, 0.8); M.sonido('cadena', 3520, 4200, 0.9);
}
