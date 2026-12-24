// l1: el cañaveral. De noche, con la quema al norte y el ingenio al oeste.
// El fogón de la cuadrilla, el puente roto, la calle del claro, la avenida y el portón caen en la misma línea (EJE):
// desde el primer descanso se ve adónde hay que llegar.
NIVEL({
  id: 'l1', nombre: 'El cañaveral', lugar: 'Ingenio El Desvelo · 21:40', cielo: 'CIELO_QUEMA', musica: 'l1',
  antes: [
    'Llegaste a Tucumán en el tren de los golondrinas. Tu cuadrilla venía de Santiago, diez hombres. Entraron a El Desvelo el lunes.',
    'El viernes el pagador leyó la planilla sin nombrar a los diez. En el almacén te contaron del perro negro que arrastra cadenas bajo el trapiche.',
    'Dicen que el patrón le entrega un obrero por año y la zafra sale buena. Este invierno la zafra viene muy buena.',
    'Tenés un machete, un revólver y cuarenta balas. Al norte ya prendieron el cañaveral.'],
  portada: [[4560, 4432, 60, 3.3, 0.04, 0.12], [2900, 2830, 70, 2.95, 0.06, 0.14], [1000, 2960, 60, 3.4, 0.07, 0.12], [2700, 4060, 80, 2.95, 0.04, 0.14]],
  vistas: [[2900, 2830, 70, 2.95, 0.06, 0.14], [1000, 2960, 60, 3.4, 0.07, 0.12]],
  crear(M, dif) {
    const EJE = 2912, R = (x, y, w, h) => M.rect(x, y, w, h);

    // ================= herramientas de dibujo =================
    // engorda una línea quebrada: sirve para callejones, acequia, terraplén y rieles. `corre` la desplaza al costado
    const senda = (pts, ancho, paso = 8, corre = 0) => {
      const a = [], b = [], re = v => Math.round(v / paso) * paso;
      pts.forEach((p, i) => {
        const q = pts[Math.max(0, i - 1)], s = pts[Math.min(pts.length - 1, i + 1)], u = [p[0] - q[0], p[1] - q[1]], v = [s[0] - p[0], s[1] - p[1]], lu = Math.hypot(...u), lv = Math.hypot(...v);
        const n2 = lv ? [-v[1] / lv, v[0] / lv] : [-u[1] / lu, u[0] / lu], n1 = lu ? [-u[1] / lu, u[0] / lu] : n2, k = 1 + n1[0] * n2[0] + n1[1] * n2[1], nx = (n1[0] + n2[0]) / k, ny = (n1[1] + n2[1]) / k;
        a.push([re(p[0] + nx * (corre + ancho / 2)), re(p[1] + ny * (corre + ancho / 2))]); b.push([re(p[0] + nx * (corre - ancho / 2)), re(p[1] + ny * (corre - ancho / 2))]);
      });
      return [...a, ...b.reverse()];
    };
    const macizo = (pts, alto, wl, ft = wl, p = {}) => M.sec('macizo', pts, { f: alto, c: alto, wl, ft, ...p });           // pared: frena todo
    const bloque = (pts, alto, wl, ft = wl, p = {}) => M.sec('bloque', pts, { f: alto, wl, ft, ...p });                    // cobertura: se tira por encima
    const mata = (pts, alto = 104, p = {}) => M.sec('mata', pts, { f: alto, c: alto, wl: 'CANAVERAL', ft: 'PASTO', cana: true, ...p });
    const surco = (x, y, w, h) => M.sec('surco', R(x, y, w, h), { f: 104, wl: 'CANAVERAL', ft: 'PASTO', cana: true });     // hilera de caña en pie: desde lo alto se tira por encima
    const palo = (x, y, alto, wl = 'TABLAS') => macizo(R(x - 8, y - 8, 16, 16), alto, wl);
    const charco = (x, y, r, l, p = {}) => M.sec('charco', M.ngon(x, y, r, 8, 22.5), { l, ...p });                        // luz alrededor de un farol
    const cortina = (a, b) => M.linea(a, b, { tex: 'CANA_R', alto: 128, pasa: true, ve: false, bala: false });
    const alambre = (...pts) => { for (let i = 1; i < pts.length; i++) M.linea(pts[i - 1], pts[i], { tex: 'ALAMBRADO', alto: 64, bala: false }); };
    const riel = (pts, f = 0, l) => { const p = l ? { l } : {}; M.sec('durmientes', senda(pts, 72), { f, ft: 'TABLON', ...p }); for (const c of [-22, 22]) M.sec('riel', senda(pts, 8, 1, c), { f: f + 8, ft: 'HIERRO', wl: 'HIERRO', ...p }); };
    // vagón cañero: caja de tablas con aire abajo. Vacío se usa de media cobertura; cargado tapa
    const vagon = (x, y, w, h, lleno, z = 0) => { M.puente('vagon', R(x, y, w, h), { alto: z + 56, grosor: 40, ft: 'TABLON', ct: 'HIERRO', tex: 'TABLAS' }); if (lleno) M.puente('carga', R(x + 8, y + 8, w - 16, h - 16), { alto: z + 120, grosor: 64, ft: 'PASTO', ct: 'TABLON', tex: 'CANAVERAL' }); };

    // ================= el mar de cañas =================
    // Todo empieza tapado de caña (piso y techo a la misma altura: macizo). Los lugares se abren después, encima.
    const ALTOS = [112, 104, 112, 96, 112, 104, 96], NX = 7, NY = 8;
    const nudo = (i, j) => [i === 0 ? 320 : i === NX ? 4768 : 320 + i * 632 + ((i * 5 + j * 11) % 7 - 3) * 32, j === 0 ? 0 : j === NY ? 4736 : j * 592 + ((i * 7 + j * 3) % 7 - 3) * 32];
    for (let i = 0; i < NX; i++) for (let j = 0; j < NY; j++) { const h = ALTOS[(i * 3 + j * 5) % 7]; M.sec('mar', [nudo(i, j), nudo(i + 1, j), nudo(i + 1, j + 1), nudo(i, j + 1)], { f: h, c: h, ct: 'CIELO', ft: 'CANAVERAL', w: 'CANAVERAL', wl: 'CANAVERAL', muro: h, l: 104, cana: true }); }
    M.base({ f: 0, c: 512, ct: 'CIELO', ft: 'TIERRA', w: 'CANAVERAL', wl: 'RAICES', muro: 128, l: 112 });

    // ================= 1. la llegada =================
    const CAMINO = [[4656, 4432], [4304, 4432], [4056, 4328], [3888, 4136], [3744, 3984], [3728, 3784]];
    M.sec('llegada', senda(CAMINO, 208), { l: 112 }); charco(4376, 4440, 120, 148);
    charco(4000, 4384, 136, 156);
    M.sec('huella', senda(CAMINO, 48), { ft: 'PASTO', l: 116 });
    M.sec('nido', R(4320, 4224, 128, 104), { l: 88, ft: 'PASTO' }); cortina([4320, 4328], [4448, 4328]);
    macizo(R(4640, 4320, 16, 224), 104, 'EMPALIZADA'); macizo(R(4272, 4472, 16, 88), 96, 'TABLAS'); M.calco('d_cartel_canaveral', 4288, 4508, 0, { z: 66 });

    // ================= 2. el claro del rancho =================
    M.sec('rancheria', [[3600, 3784], [3856, 3784], [4016, 3712], [4208, 3648], [4368, 3472], [4416, 3216], [4336, 2992], [4384, 2800], [4256, 2640], [4000, 2576], [3776, 2560], [3560, 2624], [3488, 2720], [3400, 2800], [3400, 3024], [3440, 3200], [3408, 3392], [3472, 3600]]);
    M.puerta('tranquera', R(3664, 3784, 128, 16), { tex: 'PUERTA_M', jamba: 'TABLAS' });
    macizo(R(3640, 3776, 24, 32), 136, 'TABLAS'); macizo(R(3792, 3776, 24, 32), 136, 'TABLAS');
    M.sec('rincon_rancho', [[4344, 3040], [4392, 3168], [4544, 3176], [4600, 3104], [4552, 3024]], { ft: 'PASTO', l: 84, secreto: true }); cortina([4354, 3040], [4400, 3168]);
    M.sec('patio_rancho', [[3520, 3040], [3600, 3280], [3800, 3360], [3936, 3304], [3936, 3104], [3808, 2976], [3680, 2816], [3520, 2800], [3456, 2912]], { l: 136 }); charco(3512, 2912, 104, 184);
    // rancho de adobe: dormitorio de los diez y cocina, con galería al oeste
    macizo(R(4032, 3072, 256, 448), 128, 'ADOBE', 'PASTO');
    const dentro = { c: 120, ct: 'TECHO_V', ft: 'TIERRA', w: 'ADOBE', wu: 'ADOBE', l: 92 };
    M.sec('rancho', R(4056, 3096, 208, 400), dentro); macizo(R(4056, 3360, 120, 16), 120, 'ADOBE'); M.sec('cocina', R(4056, 3376, 208, 120), { ...dentro, l: 140 });
    M.sec('puerta_o', R(4032, 3216, 24, 96), { ...dentro, c: 104 }); M.sec('puerta_s', R(4120, 3072, 96, 24), { ...dentro, c: 104 });
    [3136, 3192, 3248, 3304].forEach(y => bloque(R(4192, y, 72, 32), 16, 'TABLAS', 'BOLSAS', { c: 120, ct: 'TECHO_V', l: 92 })); [3112, 3168].forEach(y => bloque(R(4056, y, 64, 32), 16, 'TABLAS', 'BOLSAS', { c: 120, ct: 'TECHO_V', l: 92 }));
    bloque(R(4056, 3464, 96, 32), 40, 'TABLAS', 'TABLON', { c: 120, ct: 'TECHO_V', l: 140 });
    M.puente('galeria', R(3936, 3088, 96, 416), { alto: 120, ft: 'PASTO', ct: 'TECHO_V', tex: 'TABLAS', l: 100 });
    [3104, 3208, 3320, 3488].forEach(y => palo(3952, y, 112));

    // ================= 3. la acequia =================
    const CAUCE_N = [[3232, 2912], [3224, 3200], [3160, 3480], [3120, 3760], [3024, 3968], [2832, 4080], [2704, 4096]], CAUCE_S = [[3232, 2912], [3224, 2640], [3176, 2400], [3152, 2160], [3184, 1960], [3280, 1824]];
    M.sec('orilla', senda(CAUCE_N, 224), { ft: 'PASTO' }); M.sec('orilla', senda(CAUCE_S, 224), { ft: 'PASTO' });
    M.sec('pasaje', R(2976, EJE - 96, 448, 192));
    const agua = { f: -72, ft: 'AGUA', liq: true, l: 96 };
    M.sec('acequia', senda(CAUCE_N, 160), agua); M.sec('acequia', senda(CAUCE_S, 160), agua); M.sec('laguna', M.ngon(3312, 1776, 152, 9, 10), { ...agua, l: 84 });
    // escalones para salir del agua: uno en cada orilla, uno al norte
    const baja = (x, y, w, h, dx, dy) => { [-24, -48].forEach((f, i) => M.sec('grada', R(x + dx * i, y + dy * i, w, h), { f, ft: 'TABLON', wl: 'TABLAS', l: 132 })); };
    baja(3152, 2960, 40, 80, 40, 0); baja(2736, 4016, 32, 160, 32, 0);
    // matas que cortan las orillas y obligan a meterse o a saltar
    mata(M.ngon(3344, 3168, 56, 7, 20)); mata(M.ngon(3112, 3296, 52, 7)); mata(M.ngon(3224, 3704, 56, 6, 15));

    // ================= 4. el claro del mangrullo =================
    M.sec('claro', [[3024, 2816], [2992, 2640], [2912, 2448], [2960, 2272], [2928, 2064], [2720, 1984], [2496, 1960], [2320, 1960], [2112, 2016], [1936, 2176], [1840, 2400], [1864, 2640], [1808, 2800], [1808, 3024], [1888, 3200], [1984, 3344], [1984, 3376], [2640, 3376], [2800, 3360], [2944, 3248], [3008, 3120], [3024, 3008]], { l: 122 });
    // surcos en pie al sur de la calle: calles de 128 con pasos salteados
    [[2832, 2240, 176], [2832, 2544, 176], [2672, 2096, 240], [2672, 2464, 192], [2512, 2176, 224], [2512, 2528, 176], [2352, 2112, 176], [2352, 2416, 272], [2192, 2144, 240], [2192, 2512, 192], [2032, 2256, 192], [2032, 2576, 144]].forEach(([x, y, l]) => surco(x, y, 32, l));
    // caña cortada y apilada: media altura para los dos lados
    [[2704, 3072, 112, 48], [2496, 3040, 64, 80], [1968, 3088, 48, 112], [2592, 3232, 96, 48], [2064, 2848, 80, 40]].forEach(([x, y, w, h]) => bloque(R(x, y, w, h), 48, 'RAICES', 'PASTO'));

    // ================= 5. terraplén de las vías =================
    const VIA = [[3560, 2592], [3400, 2480], [3200, 2360], [3008, 2240], [2896, 2080], [2832, 1840], [2752, 1600], [2640, 1360], [2480, 1160], [2304, 1040]];
    // baja hacia la balanza en tres escalones largos; en la otra punta termina en el aire, sobre la ranchería
    const TRAMOS = [[16, [[2392, 1100], [2304, 1040]]], [32, [[2480, 1160], [2392, 1100]]], [48, [[2560, 1260], [2480, 1160]]], [64, [...VIA.slice(0, 8), [2560, 1260]]]];
    M.sec('rampa', senda([[2560, 1260], [2480, 1160], [2304, 1040]], 176), { f: 16, l: 116 }); M.sec('rampa', senda([[2560, 1260], [2480, 1160], [2392, 1100]], 176), { f: 32, l: 116 }); M.sec('rampa', senda([[2560, 1260], [2480, 1160]], 176), { f: 48, l: 116 });
    M.sec('terraplen', senda(TRAMOS[3][1], 176), { f: 64, l: 124 }); for (const [f, q] of TRAMOS) riel(q, f, 120);
    // la acequia pasa por debajo: la alcantarilla lleva a la laguna
    M.sec('acequia', senda(CAUCE_S.slice(1, 5), 160), agua); M.sec('laguna', M.ngon(3312, 1776, 152, 9, 10), { ...agua, l: 92 });
    M.puente('alcantarilla', senda([[3336, 2442], [3200, 2360], [3024, 2250]], 176), { alto: 64, grosor: 32, ft: 'TABLON', ct: 'TABLON', tex: 'LADRILLO_H', l: 112 });
    M.sec('playita', [[3448, 1664], [3584, 1632], [3664, 1760], [3600, 1904], [3448, 1888]], { ft: 'PASTO', l: 96, secreto: true });
    [[3416, -24], [3384, -48]].forEach(([x, f]) => M.sec('grada', R(x, 1736, 32, 80), { f, ft: 'TABLON', wl: 'TABLAS', l: 104 }));
    baja(3272, 2784, 40, 80, -40, 0);
    mata(M.ngon(3104, 2592, 52, 7, 10)); mata(M.ngon(3280, 2496, 40, 6));

    // ================= 6. la quema =================
    M.sec('patio', R(1984, 3344, 160, 528));
    const ceniza = { ft: 'CENIZA', l: 120 }, tizon = { ft: 'BRASAS', f: -8, liq: true, dmg: 8, l: 232, fx: 'fuego', wl: 'CENIZA' };
    M.sec('quema', [[2720, 4000], [2736, 4176], [2640, 4400], [2360, 4512], [2040, 4560], [1700, 4480], [1360, 4544], [1080, 4400], [944, 4120], [1040, 3840], [1200, 3696], [1440, 3664], [1680, 3728], [1840, 3840], [2144, 3856], [2560, 3840]], ceniza);
    M.sec('bajada', senda([[1120, 3800], [960, 3620], [900, 3440]], 176), ceniza);
    const FUEGO1 = [[2272, 4544], [2208, 4352], [2240, 4160], [2176, 4000]], FUEGO2 = [[1632, 3696], [1600, 3872], [1648, 4064], [1600, 4256]];
    for (const q of [FUEGO1, FUEGO2]) M.sec('resplandor', senda(q, 216), { ft: 'CENIZA', l: 172, fx: 'fuego' }); for (const q of [FUEGO1, FUEGO2]) M.sec('brasas', senda(q, 104), tizon);
    mata(M.ngon(1912, 4216, 88, 7), 96, { l: 120 }); mata(M.ngon(1304, 3984, 88, 7, 12), 96, { l: 120 }); mata(M.ngon(2496, 4240, 80, 6), 96, { l: 120 });

    // ================= 7. galpón de herramientas =================
    // Todo a cielo abierto, con el techo como losa que se camina: así el que sube a la chapa ve el claro y salta al mangrullo.
    M.sec('galpon_m', R(2224, 3376, 416, 464), { f: 208, wl: 'CHAPA', ft: 'TECHO_C' });
    M.sec('galpon', R(2256, 3408, 352, 400), { ft: 'TABLON', l: 104, wl: 'CHAPA' });
    M.sec('gal_s', R(2384, 3376, 96, 32), { l: 144 }); M.sec('gal_n', R(2304, 3808, 96, 32), { l: 128 }); M.sec('gal_v', R(2512, 3376, 80, 32), { f: 40, wl: 'CHAPA', ft: 'TABLON', l: 160 });
    M.linea([2512, 3392], [2592, 3392], { tex: 'REJA', alto: 72, bala: false });
    M.puente('techo', R(2256, 3408, 352, 400), { alto: 208, ft: 'TECHO_C', ct: 'TECHO_V', tex: 'CHAPA' });
    for (const [x, y, w] of [[2384, 3376, 96], [2512, 3376, 80], [2304, 3808, 96]]) M.puente('dintel', R(x, y, w, 32), { alto: 208, grosor: 96, ft: 'TECHO_C', ct: 'TABLON', tex: 'CHAPA' });
    M.escalera('subida', 2144, 3376, 'n', 13, { ancho: 80, wl: 'ESCALON_M', ft: 'TABLON', dz: 16 }); M.sec('rellano', R(2144, 3792, 80, 48), { f: 208, wl: 'TABLAS', ft: 'TABLON' });

    // ================= 8. el mangrullo =================
    M.sec('mangrullo', R(2160, 3088, 192, 192), { c: 344, l: 136 });
    [[2176, 3104], [2320, 3104], [2176, 3248], [2320, 3248]].forEach(([x, y]) => macizo(R(x, y, 16, 16), 304, 'TABLAS'));
    const plataforma = [[2192, 3104], [2320, 3104], [2320, 3120], [2336, 3120], [2336, 3248], [2320, 3248], [2320, 3264], [2192, 3264], [2192, 3248], [2176, 3248], [2176, 3120], [2192, 3120]];
    M.puente('plataforma', plataforma, { alto: 208, grosor: 16, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS' }); M.puente('sombrero', R(2160, 3088, 192, 192), { alto: 312, ft: 'TECHO_C', ct: 'TABLON', tex: 'TABLAS' });
    for (const [a, b] of [[[2192, 3104], [2320, 3104]], [[2176, 3120], [2176, 3248]], [[2336, 3120], [2336, 3248]]]) M.linea(a, b, { tex: 'BARANDA', alto: 36, z: 208, bala: false });

    // ================= 9. las cortinas =================
    M.sec('cortinas', senda([[2408, 1984], [2384, 1760], [2240, 1600], [2096, 1440], [2032, 1280], [2016, 1120]], 160), { l: 92 });
    M.sec('cortinas_e', senda([[2408, 1840], [2560, 1680], [2560, 1472], [2432, 1328], [2240, 1264], [2064, 1240]], 144), { l: 92 });

    // ================= 10. la balanza =================
    M.sec('balanza', [[1344, 784], [1344, 1016], [1480, 1120], [1760, 1184], [1960, 1152], [2176, 1136], [2320, 1104], [2376, 960], [2320, 760], [2240, 520], [2080, 336], [1860, 224], [1600, 208], [1420, 320], [1328, 520]], { l: 122 });
    macizo(R(1600, 304, 288, 256), 128, 'LADRILLO_H', 'TECHO_C'); M.sec('casilla', R(1624, 328, 240, 208), { c: 120, ct: 'TECHO_V', ft: 'TABLON', w: 'LADRILLO_H', l: 176 });
    M.sec('cas_n', R(1696, 536, 96, 24), { c: 104, ct: 'TECHO_V', wu: 'LADRILLO_H', l: 176 }); M.sec('cas_o', R(1600, 392, 24, 96), { c: 104, ct: 'TECHO_V', wu: 'LADRILLO_H', l: 176 }); M.sec('umbral_b', [[1648, 560], [1840, 560], [1920, 700], [1840, 800], [1648, 800], [1568, 700]], { l: 160 });
    M.sec('rincon_balanza', [[2240, 576], [2284, 704], [2480, 720], [2520, 608], [2440, 528]], { ft: 'PASTO', l: 80, secreto: true }); cortina([2259, 576], [2302, 704]);

    // ================= 11. el ramal =================
    const RAMAL = [[2304, 1040], [2080, 944], [1800, 928], [1376, 900], [1200, 944], [1040, 1120], [960, 1360], [960, 3392]];
    M.sec('ramal', senda([[1376, 900], [1200, 944], [1040, 1120], [960, 1360], [960, 2048]], 176));

    // ================= 12. la avenida y el playón =================
    M.sec('avenida', R(1200, EJE - 112, 640, 224));
    M.sec('playon', [[384, 2048], [384, 3520], [1104, 3520], [1104, 3360], [1216, 3264], [1216, 2560], [1152, 2496], [1152, 2160], [1056, 2048]], { ft: 'CEMENTO', l: 120, muro: 224 });
    riel(RAMAL.slice(0, 3)); riel(RAMAL.slice(2));
    macizo(R(856, 1984, 32, 40), 152, 'LADRILLO_H'); macizo(R(1032, 1984, 32, 40), 152, 'LADRILLO_H'); M.puerta('barrera', R(888, 1996, 144, 16), { tex: 'PUERTA_H', modo: 'accion', espera: 0 });
    vagon(916, 2144, 88, 208, true); vagon(916, 2432, 88, 208); vagon(916, 3104, 88, 208, true); macizo(R(912, 3392, 96, 24), 48, 'HIERRO_R');

    // ================= 13. el portón =================
    macizo(R(320, 1984, 64, 1600), 224, 'LADRILLO');
    M.sec('umbral', [[384, EJE - 160], [560, EJE - 160], [656, EJE - 64], [656, EJE + 64], [560, EJE + 160], [384, EJE + 160]], { ft: 'LAJA', l: 212 });
    M.sec('entrada', R(0, EJE - 192, 320, 384), { l: 200, ft: 'LAJA', w: 'LADRILLO_H', muro: 224 });
    const arco = { c: 132, ct: 'TECHO_V', ft: 'LAJA', w: 'LADRILLO_H', wu: 'LADRILLO', l: 208 };
    M.sec('arco_a', R(344, EJE - 128, 40, 256), arco); M.puerta('porton', R(328, EJE - 128, 16, 256), { tex: 'PORTON', llave: 'cobre', jamba: 'COBRE' }); M.sec('arco_b', R(320, EJE - 128, 8, 256), arco);
    macizo(R(384, EJE - 160, 32, 32), 256, 'LADRILLO_H'); macizo(R(384, EJE + 128, 32, 32), 256, 'LADRILLO_H');
    // garitas a los costados: escalera pegada al muro, baranda hacia el playón
    for (const k of [-1, 1]) {
      const y0 = k > 0 ? EJE + 320 : EJE - 464; bloque(R(384, y0, 160, 144), 96, 'LADRILLO_H', 'TABLON', { l: 140 });
      M.escalera('garita', 416, EJE + 160 * k, k > 0 ? 'n' : 's', 5, { ancho: 64, ft: 'TABLON', wl: 'ESCALON_M', l: 140 });
      M.linea([544, y0], [544, y0 + 144], { tex: 'BARANDA', alto: 36, bala: false });
    }
    M.zona(R(32, EJE - 128, 192, 256), { accion: [['salir']] });

    // ================= puentes =================
    const tablones = { alto: 8, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS' };
    M.puente('puente_e', R(3280, EJE - 48, 48, 96), tablones); M.puente('puente_o', R(3136, EJE - 48, 48, 96), tablones);

    vagon(2856, 1896, 88, 88, false, 56);

    // ================= luz en los pisos =================
    M.mancha('d_quemado', 1500, 4240, { esc: 2 }); M.mancha('d_quemado', 2440, 4080, { esc: 2 });

    // ================= gente =================
    M.inicio(4560, 4432, 180);
    const E = (tipo, x, y, ang, min = 0, mas = {}) => M.cosa(tipo, x, y, { ang, ...(min ? { min } : {}), ...mas }), ronda = (...p) => ({ patrulla: p });
    // llegada: uno solo y de espaldas; después dos, con un farol atrás
    E('peon', 4040, 4352, 225); E('peon', 3712, 3520, 250); E('peon', 3872, 3560, 200);
    // ranchería
    E('peon', 3860, 3180, 270, 0, ronda([3860, 3180], [3860, 2840])); E('peon', 4110, 3250, 180, 1, { emboscada: true }); E('perro', 4340, 3340, 90, 2); E('peon', 4200, 2760, 180, 3); E('capataz', 3640, 2700, 90, 3);
    // acequia
    E('peon', 3056, 2880, 180); E('luzmala', 3150, 3560, 270, 2, { emboscada: true }); E('luzmala', 3176, 2560, 90, 3);
    // claro: el capataz arriba manda sobre la calle, los perros esperan entre los surcos
    E('capataz', 2256, 3184, 255, 0, { z: 208, emboscada: true }); E('peon', 2620, 2912, 20); E('peon', 2060, 2960, 300, 0, { emboscada: true }); E('peon', 2360, 2790, 250, 1, { emboscada: true }); E('perro', 2440, 2330, 90, 0, { emboscada: true }); E('perro', 2112, 2440, 80, 2, { emboscada: true });
    E('peon', 2720, 3280, 300, 2); E('quemado', 1920, 2300, 60, 2, { emboscada: true }); E('capataz', 2300, 3500, 270, 3, { z: 208 }); E('perro', 2760, 2420, 60, 3, { emboscada: true });
    // galpón
    E('peon', 2430, 3600, 270); E('peon', 2320, 3720, 300, 1); E('peon', 2560, 3700, 240, 3);
    // quema: no oyen los tiros de lejos, hay que entrar
    const brasero = (x, y, ang, min) => E('quemado', x, y, ang, min, { emboscada: true });
    brasero(2480, 4060, 0, 0); brasero(1960, 4400, 0, 0); brasero(1420, 4240, 0, 1); brasero(1160, 4100, 0, 2); brasero(1880, 3960, 0, 3);
    // playón, antes de tener la ficha
    E('peon', 760, 2912, 0, 0, { ...ronda([760, 2760], [760, 3060]), emboscada: true }); E('peon', 720, 2400, 45, 1, { emboscada: true }); E('peon', 1100, 3300, 0, 2);
    // cortinas: los perros abajo, el capataz sobre las vías
    E('perro', 2208, 1560, 60, 0, { emboscada: true }); E('perro', 2528, 1440, 70, 1, { emboscada: true }); E('capataz', 2700, 1500, 150, 0, ronda([2700, 1500], [2820, 1800])); E('perro', 2060, 1280, 60, 2, { emboscada: true }); E('cenizo', 2440, 1330, 60, 3, { emboscada: true });
    // balanza
    E('peon', 1960, 1040, 60); E('peon', 1500, 720, 45); E('capataz', 2120, 620, 100, 2); E('peon', 1440, 460, 60, 2); E('peon', 1700, 1090, 60, 3);
    // al levantar la ficha: quemados desde la caña, por los cuatro costados
    const sale = (tipo, x, y, ang, min, grupo) => E(tipo, x, y, ang, min, { grupo, aparece: true });
    sale('quemado', 2180, 960, 220, 0, 'quemados'); sale('quemado', 1420, 940, 300, 0, 'quemados'); sale('quemado', 1800, 1130, 270, 1, 'quemados2'); sale('quemado', 1390, 700, 0, 1, 'quemados2'); sale('quemado', 2160, 620, 180, 0, 'quemados2'); sale('quemado', 2080, 1100, 250, 2, 'quemados'); sale('quemado', 1560, 1100, 280, 2, 'quemados2'); sale('capataz', 1760, 1140, 270, 3, 'quemados');
    M.zona(R(1624, 328, 240, 208), { si: 'ficha:cobre', accion: [['sonido', 'cadena'], ['abrir', 'barrera', 'queda'], ['mensaje', 'El cañaveral se movió. Salí de la casilla.', 4], ['despertar', 'quemados'], ['temblor', 1], ['esperar', 3], ['mensaje', 'Se abrió la barrera del ramal, al oeste.', 4], ['esperar', 7], ['despertar', 'quemados2']] });
    // ramal
    E('peon', 960, 1500, 270); E('perro', 1020, 1880, 270, 1); E('capataz', 960, 1700, 270, 3);
    // pelea del portón
    M.zona([[400, 2064], [400, 3504], [1088, 3504], [1200, 3260], [1200, 2564], [1040, 2064]], { si: 'ficha:cobre', accion: [['mensaje', 'Te esperaban en el portón.', 3], ['sonido', 'cadena'], ['despertar', 'final']] });
    sale('capataz', 464, 3304, 0, 0, 'final'); sale('peon', 560, 2720, 20, 0, 'final'); sale('peon', 560, 3120, 340, 0, 'final'); sale('peon', 720, 3440, 300, 1, 'final'); sale('perro', 600, 2240, 60, 1, 'final');
    sale('capataz', 464, 2520, 0, 2, 'final'); sale('quemado', 440, 2912, 0, 2, 'final'); sale('quemado', 480, 2840, 0, 3, 'final'); sale('mayordomo', 600, 2912, 0, 3, 'final');
    M.alMorir('final', [['mensaje', 'Silencio. El portón es tuyo.', 4]]);

    // ================= mensajes =================
    M.zona(R(4320, 4336, 96, 192), { accion: [['mensaje', 'Seguí la huella. Hay uno de espaldas.', 4]] });
    M.zona(R(3392, EJE - 96, 64, 192), { accion: [['mensaje', 'El puente está cortado. Corré y saltá.', 4]] });
    M.zona(R(1216, EJE - 112, 64, 224), { accion: [['mensaje', 'El portón pide ficha. La tienen en la balanza, al sur.', 5]] });

    // ================= botín =================
    const O = (t, ...ps) => ps.forEach(([x, y, z, p]) => M.cosa(t, x, y, { ...(z !== undefined ? { z } : {}), ...(p || {}) }));
    O('ficha_cobre', [1744, 380]);
    O('fogon', [3496, 2920], [2420, 2064], [2080, 1040], [1010, 1760]);
    O('w_trabuco', [2536, 3480]); O('metralla', [2300, 3460]);
    O('balas', [1320, 4240], [2880, 2950], [2360, 1990], [3888, 4060], [4090, 3420], [2976, 3040], [2032, 3300], [2120, 1440], [2050, 1000], [1650, 350], [480, 2500, 96]); O('balas_c', [916, 1790], [500, 2560, 96, { min: 2 }], [2300, 3570, undefined, { min: 3 }]);
    O('guarapo', [4360, 4260], [3500, 3140], [2900, 2700], [2480, 3300], [2780, 2130], [2820, 4090], [2240, 1290], [2120, 1000], [1100, 1100], [1060, 3180]); O('locro', [4210, 3440], [1900, 2700], [1840, 350], [1000, 1840], [1000, 4000], [2280, 900], [620, 3460]);
    O('tableta', [4232, 3400], [4232, 3420], [3600, 2660], [3640, 2640], [3680, 2628], [3000, 2300, 64], [2960, 2200, 64], [2900, 2090, 64]); O('chapita', [2270, 3500, 208], [2400, 3700, 208], [2560, 3560, 208], [2256, 3230, 208]);
    O('vale', [2208, 3216, 208], [3560, 1760], [2440, 624], [2900, 1940, 112]);
    O('yunta', [4500, 3100]); O('guardamonte', [960, 1650], [1080, 4330]); O('poncho', [3520, 1840]); O('metralla', [2390, 640]);

    // ================= escenografía =================
    const P = (t, ...ps) => ps.forEach(([x, y, ang = 0]) => M.cosa(t, x, y, { ang }));
    P('farol_pie', [4320, 4504], [3936, 4352], [3640, 3700], [3920, 3216], [3480, 2820], [2150, 1980]);
    P('poste_luz', [3472, 3040], [2480, 2836], [1872, 2820], [2660, 3344], [1580, 620], [600, 2700], [600, 3124], [1180, 3060], [2120, 1080]);
    P('carro', [4440, 4376, 30], [3560, 3540], [4120, 2720], [2860, 3190], [2000, 3240], [2200, 760], [1440, 860], [720, 2140], [640, 3280]);
    P('atado', [3520, 2990], [3500, 2860], [3640, 2960], [3580, 3480], [2900, 3150], [2660, 3250], [2240, 720], [1160, 2620], [1150, 2660], [2140, 3500]);
    P('arbol', [3640, 3420], [4180, 2640], [3480, 2740], [2800, 3310], [1960, 2120], [1380, 380], [2260, 640]);
    P('barril', [3990, 3140], [3990, 3170], [4000, 3460], [2280, 3780], [2310, 3780], [1610, 580], [1880, 580], [580, 3480]);
    P('tacho', [4080, 3410], [3600, 3000], [2580, 3440]); P('silla', [3980, 3260, 200], [3620, 2850, 90], [1700, 500, 90]); P('escritorio', [1800, 440]); P('bolsas', [1840, 500], [1850, 460], [2280, 3560], [2280, 3610], [420, 2420], [420, 2370], [430, 3420], [430, 3460]);
    P('tambor', [2590, 3640], [2360, 3040], [1900, 1060], [820, 3200], [800, 2560], [1130, 2300], [1300, 860]);
    P('sombrero', [3540, 3010], [2230, 600], [4420, 3090]); P('huesos', [4200, 3180], [2200, 620], [3600, 1700], [1760, 4400], [2040, 1500], [1500, 3900]); P('vela', [4150, 3340], [4560, 3120], [3620, 1780], [2430, 580], [1690, 470], [4240, 3300]);
    P('poste', [1700, 3720], [1240, 4440], [2080, 4500], [2620, 4120]); P('cania', [3420, 3300], [3440, 3340], [2000, 2200], [1880, 2500], [2960, 2500], [2940, 2250], [1240, 2580], [1130, 3340], [2100, 1200], [1360, 700], [4230, 3580], [4340, 2860]);
    P('engranajes', [2290, 3440], [420, 2140]); P('farol_colg', [4160, 3440], [1744, 470]);
    // tizas y carteles
    macizo(R(2512, 2000, 96, 16), 104, 'TABLAS'); M.calco('d_cartel_balanza', 2560, 2016, 90, { z: 64 }); M.calco('d_flecha_der', 2528, 2016, 90, { z: 32 });
    M.calco('d_cartel_balanza', 1660, 560, 90, { z: 80 }); M.calco('d_cartel_trapiche', 384, EJE, 0, { z: 176, esc: 1.5 }); M.calco('d_cartel_peligro', 384, 2600, 0, { z: 150 }); M.calco('d_cartel_cuadrilla', 4032, 3180, 180, { z: 72 });
    M.calco('d_tiza_diez', 4264, 3230, 180, { z: 64 }); M.calco('d_tiza_flecha', 4288, 3104, 0, { z: 56 }); M.calco('d_tiza_golondrina', 1888, 430, 0, { z: 56 }); M.calco('d_planilla', 1624, 360, 0, { z: 60 }); M.calco('d_almanaque', 1864, 400, 180, { z: 60 });
    // sonidos
    M.sonido('fuego', 2240, 4280, 1); M.sonido('fuego', 1620, 4000, 1); M.sonido('grillos', 4300, 4400, 0.7); M.sonido('grillos', 3176, 2900, 0.7); M.sonido('viento', 2240, 1500, 0.6); M.sonido('cadena', 200, EJE, 0.5);

    // ================= flecos =================
    // Una hilera de caña suelta delante de cada pared de caña: rompe el borde recto contra el cielo.
    const adentro = (p, x, y) => { let c = false; for (let i = 0, j = p.length - 1; i < p.length; j = i++) { const a = p[i], b = p[j]; if ((a[1] > y) !== (b[1] > y) && x < (b[0] - a[0]) * (y - a[1]) / (b[1] - a[1]) + a[0]) c = !c; } return c; };
    const F = M.formas.filter(q => !q.puente).map(q => ({ q, x0: Math.min(...q.pts.map(p => p[0])), x1: Math.max(...q.pts.map(p => p[0])), y0: Math.min(...q.pts.map(p => p[1])), y1: Math.max(...q.pts.map(p => p[1])) }));
    for (const { q } of F.slice()) for (let i = 0; i < q.pts.length; i++) {
      const a = q.pts[i], b = q.pts[(i + 1) % q.pts.length], dx = b[0] - a[0], dy = b[1] - a[1], l = Math.hypot(dx, dy); if (l < 24) continue; const nx = -dy / l, ny = dx / l, n = Math.max(2, Math.round(l / 16));
      const cerca = F.filter(o => o.x0 < Math.max(a[0], b[0]) + 2 && o.x1 > Math.min(a[0], b[0]) - 2 && o.y0 < Math.max(a[1], b[1]) + 2 && o.y1 > Math.min(a[1], b[1]) - 2), arriba = (x, y) => { for (let k = cerca.length - 1; k >= 0; k--) if (adentro(cerca[k].q.pts, x, y)) return cerca[k].q; return null; };
      let ini = -1, lado = 0, piso = 0; for (let k = 0; k <= n; k++) {
        let s = 0, f = 0; if (k < n) { const t = (k + 0.5) / n, x = a[0] + dx * t, y = a[1] + dy * t, p = arriba(x + nx * 1.5, y + ny * 1.5), o = arriba(x - nx * 1.5, y - ny * 1.5); if (p && o && (p === q || o === q) && !!p.cana !== !!o.cana) { const z = p.cana ? o : p; if (z.f <= 64 && !z.vacio) { s = p.cana ? -1 : 1; f = z.f; } } }
        if (ini >= 0 && (s !== lado || f !== piso)) { const t0 = ini === 0 ? 8 / l : (ini + 0.5) / n, t1 = k === n ? 1 - 8 / l : (k - 0.5) / n; if ((t1 - t0) * l > 24) { const p = t => [a[0] + dx * t + nx * 8 * lado, a[1] + dy * t + ny * 8 * lado]; M.linea(p(t0), p(t1), { tex: 'CANA_R', alto: 128, z: (piso < 0 ? 0 : -piso) - (ini * 7 + i * 3) % 3 * 8, pasa: true }); } ini = -1; }
        if (s && ini < 0) { ini = k; lado = s; piso = f; }
      }
    }
  }
});
