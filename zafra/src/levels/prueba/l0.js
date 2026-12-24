// nivel de prueba: un poco de cada cosa
NIVEL({ id: 'l0', nombre: 'Patio de pruebas', cielo: 'CIELO_QUEMA', musica: 'l1', crear(M) {
  M.base({ f: 0, c: 160, ft: 'LAJA', ct: 'TECHO_V', w: 'LADRILLO', l: 120 });
  M.sec('patio', M.rect(-900, -700, 1800, 1000), { c: 512, muro: 176, ct: 'CIELO', ft: 'TIERRA', w: 'CANAVERAL', l: 112 });
  M.sec('pasto', M.ngon(-420, -260, 190, 9), { c: 512, muro: 176, ct: 'CIELO', ft: 'PASTO', w: 'CANAVERAL', l: 112 });
  M.sec('galpon', M.rect(-512, 300, 1024, 640), { ext: 'CHAPA' });
  M.sec('luzgal', M.rect(-96, 560, 192, 128), { ft: 'LAJA', l: 200, fx: 'fuego' });
  M.puerta('porton', M.rect(-64, 284, 128, 24), { tex: 'PUERTA_M', espera: 3 });
  M.hueco(M.rect(-280, 420, 48, 48)); M.hueco(M.rect(232, 420, 48, 48)); M.hueco(M.ngon(0, 800, 40, 8));
  M.sec('tarima', M.rect(256, 700, 256, 240), { f: 48, wl: 'TABLAS', ft: 'TABLON' }); M.escalera('esc', 256, 740, 'o', 2, { ancho: 128, z0: 48, dz: -16, huella: 32 });
  M.sec('tacho', M.rect(-512, 700, 200, 240), { f: -32, ft: 'MELAZA', liq: true, dmg: 10, l: 90 }); M.puente('pasarela', M.rect(-540, 790, 260, 56), { alto: 0, grosor: 8 });
  M.linea([-900, -100], [-500, -100], { tex: 'CANA_R', alto: 128, bala: true, ve: false, pasa: true });
  M.sec('cuarto', M.rect(512, 420, 32, 96), { c: 112 }); M.sec('oficina', M.rect(544, 320, 384, 320), { c: 144, w: 'EMPAPELADO', ft: 'BALDOSA', ct: 'TECHO_P', l: 150, ext: 'REVOQUE' });
  M.montacargas('ele', M.rect(800, 520, 96, 96), { abajo: 0, arriba: 80 }); M.inicio(0, -500, 90);
  M.cosa('peon', 0, -100, { ang: 270 }); M.cosa('peon', 200, 500, { ang: 200 }); M.cosa('peon', -300, 60, { ang: 0 });
} });
