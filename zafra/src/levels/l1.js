// l1: el cañaveral. De noche, con la quema al norte y el ingenio al oeste.
// El fogón de la cuadrilla, el puente roto, la calle del claro, la avenida y el portón caen en la misma línea (EJE):
// desde el primer descanso se ve adónde hay que llegar.
NIVEL({
  id: 'l1', nombre: 'El cañaveral', lugar: 'Ingenio El Desvelo · 21:40', cielo: 'CIELO_QUEMA', musica: 'l1',
  antes: ['x'],
  portada: [],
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
    const vagon = (x, y, w, h, lleno) => { M.puente('vagon', R(x, y, w, h), { alto: 56, grosor: 40, ft: 'TABLON', ct: 'HIERRO', tex: 'TABLAS' }); if (lleno) M.puente('carga', R(x + 8, y + 8, w - 16, h - 16), { alto: 120, grosor: 64, ft: 'PASTO', ct: 'TABLON', tex: 'CANAVERAL' }); };

    // ================= el mar de cañas =================
    // Todo empieza tapado de caña (piso y techo a la misma altura: macizo). Los lugares se abren después, encima.
    const ALTOS = [112, 104, 112, 96, 112, 104, 96], NX = 7, NY = 8;
    const nudo = (i, j) => [i === 0 ? 320 : i === NX ? 4768 : 320 + i * 632 + ((i * 5 + j * 11) % 7 - 3) * 32, j === 0 ? 0 : j === NY ? 4736 : j * 592 + ((i * 7 + j * 3) % 7 - 3) * 32];
    for (let i = 0; i < NX; i++) for (let j = 0; j < NY; j++) { const h = ALTOS[(i * 3 + j * 5) % 7]; M.sec('mar', [nudo(i, j), nudo(i + 1, j), nudo(i + 1, j + 1), nudo(i, j + 1)], { f: h, c: h, ct: 'CIELO', ft: 'CANAVERAL', w: 'CANAVERAL', wl: 'CANAVERAL', muro: h, l: 104, cana: true }); }
    M.base({ f: 0, c: 512, ct: 'CIELO', ft: 'TIERRA', w: 'CANAVERAL', wl: 'RAICES', muro: 128, l: 112 });

    // ================= 1. la llegada =================
    const CAMINO = [[4656, 4432], [4304, 4432], [4056, 4328], [3888, 4136], [3744, 3984], [3728, 3784]];
    M.sec('llegada', senda(CAMINO, 208), { l: 100 });
    charco(4000, 4384, 136, 156);
    M.sec('huella', senda(CAMINO, 48), { ft: 'PASTO', l: 116 });
    M.sec('nido', R(4320, 4224, 128, 104), { l: 88, ft: 'PASTO' }); cortina([4320, 4328], [4448, 4328]);
    macizo(R(4640, 4320, 16, 224), 104, 'EMPALIZADA');

    // ================= 2. el claro del rancho =================
    M.sec('rancheria', [[3600, 3784], [3856, 3784], [4016, 3712], [4208, 3648], [4368, 3472], [4416, 3216], [4336, 2992], [4384, 2800], [4256, 2640], [4000, 2576], [3776, 2560], [3560, 2624], [3488, 2720], [3400, 2800], [3400, 3024], [3440, 3200], [3408, 3392], [3472, 3600]]);
    M.puerta('tranquera', R(3664, 3784, 128, 16), { tex: 'PUERTA_M', jamba: 'TABLAS' });
    macizo(R(3640, 3776, 24, 32), 136, 'TABLAS'); macizo(R(3792, 3776, 24, 32), 136, 'TABLAS');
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
    const baja = (x, y, w, h, dx, dy) => { [-24, -48].forEach((f, i) => M.sec('grada', R(x + dx * i, y + dy * i, w, h), { f, ft: 'TABLON', wl: 'TABLAS', l: 104 })); };
    baja(3256, 2784, 56, 32, 0, -32); baja(3152, 3008, 56, 32, 0, 32); baja(2736, 4016, 32, 160, 32, 0);
    // matas que cortan las orillas y obligan a meterse o a saltar
    mata(M.ngon(3344, 3168, 56, 7, 20)); mata(M.ngon(3112, 3296, 52, 7)); mata(M.ngon(3224, 3704, 56, 6, 15)); mata(M.ngon(3104, 2592, 52, 7, 10)); mata(M.ngon(3280, 2464, 48, 6));

    // ================= 4. el claro del mangrullo =================
    M.sec('claro', [[3024, 2816], [2992, 2640], [2912, 2448], [2960, 2272], [2928, 2064], [2720, 1984], [2496, 1960], [2320, 1960], [2112, 2016], [1936, 2176], [1840, 2400], [1864, 2640], [1808, 2800], [1808, 3024], [1888, 3200], [1984, 3344], [1984, 3376], [2640, 3376], [2800, 3360], [2944, 3248], [3008, 3120], [3024, 3008]]);
    // surcos en pie al sur de la calle: calles de 128 con pasos salteados
    [[2832, 2240, 176], [2832, 2544, 176], [2672, 2096, 240], [2672, 2464, 192], [2512, 2176, 224], [2512, 2528, 176], [2352, 2112, 176], [2352, 2416, 272], [2192, 2144, 240], [2192, 2512, 192], [2032, 2256, 192], [2032, 2576, 144]].forEach(([x, y, l]) => surco(x, y, 32, l));
    // caña cortada y apilada: media altura para los dos lados
    [[2704, 3072, 112, 48], [2496, 3040, 64, 80], [1968, 3088, 48, 112], [2592, 3232, 96, 48], [2064, 2848, 80, 40]].forEach(([x, y, w, h]) => bloque(R(x, y, w, h), 48, 'RAICES', 'PASTO'));

    // ================= 5. terraplén de las vías =================
    const VIA = [[3560, 2592], [3400, 2480], [3200, 2360], [3008, 2240], [2896, 2080], [2832, 1840], [2752, 1600], [2640, 1360], [2480, 1160], [2304, 1040]];
    M.sec('terraplen', senda(VIA, 176), { f: 64, l: 116 }); riel(VIA, 64, 116);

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
    M.sec('balanza', [[1344, 784], [1344, 1016], [1480, 1120], [1760, 1184], [1960, 1152], [2176, 1136], [2320, 1104], [2376, 960], [2320, 760], [2240, 520], [2080, 336], [1860, 224], [1600, 208], [1420, 320], [1328, 520]]);
    macizo(R(1600, 304, 288, 256), 128, 'LADRILLO_H', 'TECHO_C'); M.sec('casilla', R(1624, 328, 240, 208), { c: 120, ct: 'TECHO_V', ft: 'TABLON', w: 'LADRILLO_H', l: 176 });
    M.sec('cas_n', R(1696, 536, 96, 24), { c: 104, ct: 'TECHO_V', wu: 'LADRILLO_H' });

    // ================= 11. el ramal =================
    const RAMAL = [[2304, 1040], [2080, 944], [1800, 928], [1376, 900], [1200, 944], [1040, 1120], [960, 1360], [960, 3392]];
    M.sec('ramal', senda([[1376, 900], [1200, 944], [1040, 1120], [960, 1360], [960, 2048]], 176));

    // ================= 12. la avenida y el playón =================
    M.sec('avenida', R(1200, EJE - 112, 640, 224));
    M.sec('playon', [[384, 2048], [384, 3520], [1104, 3520], [1104, 3360], [1216, 3264], [1216, 2560], [1152, 2496], [1152, 2160], [1056, 2048]], { ft: 'CEMENTO', l: 128 });
    M.puerta('barrera', R(896, 1992, 128, 16), { tex: 'PUERTA_H', modo: 'accion', espera: 0 });
    riel(RAMAL.slice(0, 3)); riel(RAMAL.slice(2));

    // ================= 13. el portón =================
    macizo(R(320, 1984, 64, 1600), 224, 'LADRILLO');
    M.sec('entrada', R(0, EJE - 192, 320, 384), { l: 200, ft: 'LAJA' });
    M.sec('arco_a', R(344, EJE - 64, 40, 128), { l: 208 }); M.puerta('porton', R(328, EJE - 64, 16, 128), { tex: 'PORTON', llave: 'cobre', jamba: 'COBRE' }); M.sec('arco_b', R(320, EJE - 64, 8, 128), { l: 208 });
    M.puente('dintel_p', R(352, EJE - 64, 32, 128), { alto: 224, grosor: 96, ft: 'LADRILLO', ct: 'LADRILLO', tex: 'LADRILLO' });
    M.zona(R(32, EJE - 96, 192, 192), { accion: [['salir']] });

    // ================= puentes =================
    const tablones = { alto: 8, ft: 'TABLON', ct: 'TABLON', tex: 'TABLAS' };
    M.puente('puente_e', R(3280, EJE - 48, 48, 96), tablones); M.puente('puente_o', R(3136, EJE - 48, 48, 96), tablones);

    M.cosa('ficha_cobre', 1744, 400);
    M.inicio(4560, 4432, 180);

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
