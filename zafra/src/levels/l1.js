// l1: el cañaveral. De noche, con la quema al norte y el ingenio al oeste.
// El fogón de la cuadrilla, el puente roto, la calle del claro, la avenida y el portón caen en la misma línea (EJE):
// desde el primer descanso se ve adónde hay que llegar.
NIVEL({
  id: 'l1', nombre: 'El cañaveral', lugar: 'Ingenio El Desvelo · 21:40', cielo: 'CIELO_QUEMA', musica: 'l1',
  antes: ['x'],
  portada: [],
  crear(M, dif) {
    const EJE = 2912, R = M.rect, r8 = v => Math.round(v / 8) * 8;

    // ================= herramientas de dibujo =================
    // engorda una línea quebrada: sirve para callejones, acequia, terraplén y rieles
    const senda = (pts, ancho, paso = 8) => {
      const a = [], b = [], re = v => Math.round(v / paso) * paso;
      pts.forEach((p, i) => {
        const q = pts[Math.max(0, i - 1)], s = pts[Math.min(pts.length - 1, i + 1)];
        const u = [p[0] - q[0], p[1] - q[1]], v = [s[0] - p[0], s[1] - p[1]], lu = Math.hypot(...u), lv = Math.hypot(...v);
        const n1 = lu ? [-u[1] / lu, u[0] / lu] : [-v[1] / lv, v[0] / lv], n2 = lv ? [-v[1] / lv, v[0] / lv] : n1;
        const k = 1 + n1[0] * n2[0] + n1[1] * n2[1], m = [(n1[0] + n2[0]) / k * ancho / 2, (n1[1] + n2[1]) / k * ancho / 2];
        a.push([re(p[0] + m[0]), re(p[1] + m[1])]); b.push([re(p[0] - m[0]), re(p[1] - m[1])]);
      });
      return [...a, ...b.reverse()];
    };

    // ================= el mar de cañas =================
    // Todo empieza tapado de caña (piso y techo a la misma altura: macizo). Los lugares se abren después, encima.
    const ALTOS = [120, 104, 128, 112, 128, 120, 104], NX = 7, NY = 8;
    const nudo = (i, j) => [i === 0 ? 320 : i === NX ? 4752 : 320 + i * 632 + ((i * 5 + j * 11) % 7 - 3) * 32, j === 0 ? 0 : j === NY ? 4736 : j * 592 + ((i * 7 + j * 3) % 7 - 3) * 32];
    for (let i = 0; i < NX; i++) for (let j = 0; j < NY; j++) { const h = ALTOS[(i * 3 + j * 5) % 7]; M.sec('mar', [nudo(i, j), nudo(i + 1, j), nudo(i + 1, j + 1), nudo(i, j + 1)], { f: h, c: h, ct: 'CIELO', ft: 'PASTO', w: 'CANAVERAL', wl: 'CANAVERAL', muro: h, l: 104 }); }
    M.base({ f: 0, c: 512, ct: 'CIELO', ft: 'TIERRA', w: 'CANAVERAL', wl: 'RAICES', muro: 128, l: 112 });

    // ================= 1. la llegada =================
    M.sec('llegada', senda([[4656, 4432], [4304, 4432], [4056, 4328], [3888, 4136], [3744, 3984], [3728, 3808]], 208), { l: 104 });

    // ================= 2. el claro del rancho =================
    M.sec('rancheria', [[3600, 3792], [3856, 3792], [4016, 3712], [4208, 3648], [4368, 3472], [4416, 3216], [4336, 2992], [4384, 2800], [4256, 2640], [4000, 2576], [3776, 2560], [3560, 2624], [3488, 2720], [3400, 2800], [3400, 3024], [3440, 3200], [3408, 3392], [3472, 3600]]);
    M.puerta('tranquera', R(3664, 3792, 128, 24), { tex: 'PUERTA_M', jamba: 'TABLAS' });

    // ================= 3. la acequia =================
    const CAUCE_N = [[3232, 2912], [3224, 3200], [3160, 3480], [3120, 3760], [3024, 3968], [2832, 4080], [2704, 4096]], CAUCE_S = [[3232, 2912], [3224, 2640], [3176, 2400], [3152, 2160], [3184, 1960], [3280, 1824]];
    M.sec('orilla', senda(CAUCE_N, 224), { ft: 'PASTO' }); M.sec('orilla', senda(CAUCE_S, 224), { ft: 'PASTO' });
    M.sec('pasaje', R(2976, EJE - 96, 448, 192));
    M.sec('acequia', senda(CAUCE_N, 160), { f: -72, ft: 'AGUA', liq: true, l: 96 }); M.sec('acequia', senda(CAUCE_S, 160), { f: -72, ft: 'AGUA', liq: true, l: 96 });
    M.sec('laguna', M.ngon(3312, 1776, 152, 9, 10), { f: -72, ft: 'AGUA', liq: true, l: 88 });

    // ================= 4. el claro del mangrullo =================
    M.sec('claro', [[3024, 2816], [2992, 2640], [2912, 2448], [2960, 2272], [2928, 2064], [2720, 1984], [2496, 1960], [2320, 1960], [2112, 2016], [1936, 2176], [1840, 2400], [1864, 2640], [1808, 2800], [1808, 3024], [1888, 3200], [1984, 3344], [1984, 3376], [2640, 3376], [2800, 3360], [2944, 3248], [3008, 3120], [3024, 3008]]);

    // ================= 5. terraplén de las vías =================
    const VIA = [[3560, 2592], [3400, 2480], [3200, 2360], [3008, 2240], [2896, 2080], [2832, 1840], [2752, 1600], [2640, 1360], [2480, 1160], [2304, 1040]];
    M.sec('terraplen', senda(VIA, 144), { f: 64, ft: 'TIERRA', wl: 'RAICES' });

    // ================= 6. la quema =================
    M.sec('patio', R(1984, 3344, 160, 528));
    M.sec('quema', [[2720, 4000], [2736, 4176], [2640, 4400], [2360, 4512], [2040, 4560], [1700, 4480], [1360, 4544], [1080, 4400], [944, 4120], [1040, 3840], [1200, 3696], [1440, 3664], [1680, 3728], [1840, 3840], [2144, 3856], [2560, 3840]], { ft: 'CENIZA', l: 128 });
    M.sec('bajada', senda([[1120, 3800], [960, 3620], [900, 3440]], 176), { ft: 'CENIZA' });

    // ================= 7. galpón de herramientas =================
    M.sec('galpon_m', R(2224, 3376, 416, 464), { f: 208, wl: 'CHAPA', ft: 'TECHO_C' }); M.sec('galpon', R(2256, 3408, 352, 400), { ft: 'TABLON' });
    M.sec('gal_s', R(2384, 3376, 96, 32)); M.sec('gal_n', R(2304, 3808, 96, 32));

    // ================= 8. las cortinas =================
    M.sec('cortinas', senda([[2408, 1984], [2384, 1760], [2240, 1600], [2096, 1440], [2032, 1280], [2016, 1120]], 160), { l: 96 });
    M.sec('cortinas_e', senda([[2408, 1840], [2560, 1680], [2560, 1472], [2432, 1328], [2240, 1264], [2064, 1240]], 144), { l: 96 });

    // ================= 9. la balanza =================
    M.sec('balanza', [[1344, 784], [1344, 1016], [1480, 1120], [1760, 1184], [1960, 1152], [2176, 1136], [2320, 1104], [2376, 960], [2320, 760], [2240, 520], [2080, 336], [1860, 224], [1600, 208], [1420, 320], [1328, 520]]);
    M.sec('casilla_m', R(1600, 304, 288, 256), { f: 128, c: 128, wl: 'LADRILLO_H', ft: 'TECHO_C' }); M.sec('casilla', R(1624, 328, 240, 208), { c: 120, ct: 'TECHO_V', ft: 'TABLON', w: 'LADRILLO_H', l: 176 });
    M.sec('cas_n', R(1696, 536, 96, 24), { c: 104, ct: 'TECHO_V', wu: 'LADRILLO_H' });

    // ================= 10. el ramal =================
    M.sec('ramal', senda([[1376, 900], [1200, 944], [1040, 1120], [960, 1360], [960, 2080]], 176));

    // ================= 11. la avenida y el playón =================
    M.sec('avenida', R(1200, EJE - 112, 640, 224));
    M.sec('playon', [[384, 2080], [384, 3488], [700, 3520], [1000, 3488], [1200, 3360], [1248, 3120], [1216, 3024], [1216, 2800], [1264, 2600], [1232, 2336], [1120, 2112], [900, 2048], [560, 2032]], { ft: 'CEMENTO', l: 128 });
    M.puerta('barrera', R(896, 1888, 128, 24), { tex: 'PUERTA_H', modo: 'accion', espera: 0 });

    // ================= 12. el portón =================
    M.sec('muralla', R(320, 1960, 64, 1640), { f: 224, c: 224, wl: 'LADRILLO', ft: 'LADRILLO' });
    M.sec('entrada', R(0, EJE - 192, 320, 384), { l: 200, ft: 'LAJA' });
    M.sec('arco_a', R(360, EJE - 64, 24, 128), { l: 208 }); M.puerta('porton', R(336, EJE - 64, 24, 128), { tex: 'PORTON', llave: 'cobre', jamba: 'COBRE' }); M.sec('arco_b', R(320, EJE - 64, 16, 128), { l: 208 });
    M.zona(R(32, EJE - 96, 192, 192), { accion: [['salir']] });

    M.puente('puente_e', R(3288, EJE - 48, 40, 96), { alto: 8, ft: 'TABLON', tex: 'TABLAS' }); M.puente('puente_o', R(3136, EJE - 48, 48, 96), { alto: 8, ft: 'TABLON', tex: 'TABLAS' });

    M.cosa('ficha_cobre', 1744, 400);
    M.inicio(4560, 4432, 180);
  }
});
