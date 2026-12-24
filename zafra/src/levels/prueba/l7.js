// muestrario de rejas, puertas y paredes
NIVEL({ id: 'l7', nombre: 'Muestrario de rejas', lugar: 'x', antes: ['x'], cielo: 'CIELO_LUNA', musica: 'l1', portada: [], crear(M) {
  M.base({ f: 0, c: 192, ft: 'LAJA', ct: 'CIELO', w: 'LADRILLO', l: 175 });
  M.sec('patio', M.rect(0, 0, 1600, 900));
  const T = ['REJA', 'ALAMBRADO', 'BARANDA', 'CADENAS_M', 'CANA_R']; T.forEach((t, i) => M.linea([100 + i * 300, 420], [340 + i * 300, 420], { tex: t, alto: t === 'BARANDA' ? 40 : 128, bala: false, pasa: t === 'CANA_R', ve: t !== 'CANA_R' }));
  const D = ['PUERTA_M', 'PUERTA_H', 'PUERTA_COBRE', 'PUERTA_HUESO', 'PUERTA_VERDIN', 'PORTON']; D.forEach((t, i) => M.puerta('q' + i, M.rect(80 + i * 250, 900, 128, 24), { tex: t }));
  const W = ['ADOBE', 'AZULEJO', 'EMPAPELADO', 'BIBLIOTECA', 'NICHOS', 'TRAPICHE']; W.forEach((t, i) => M.sec('c' + i, M.rect(80 + i * 250, 924, 128, 160), { w: t, ct: ['TECHO_V', 'TECHO_C', 'TECHO_P', 'TECHO_H', 'LUZ', 'ROCA'][i], ft: ['BALDOSA', 'MOSAICO', 'ALFOMBRA', 'REJILLA', 'TABLON', 'TRAMPILLA'][i], c: 128 }));
  ['peon', 'capataz', 'perro', 'calderero', 'viuda'].forEach((t, i) => M.cosa(t, 220 + i * 300, 560, { ang: 270 })); M.cosa('familiar', 800, 760, { ang: 270 }); M.inicio(800, 60, 90); } });
