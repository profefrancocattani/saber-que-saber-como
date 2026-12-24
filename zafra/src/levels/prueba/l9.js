// nivel chico para probar el recorrido completo
NIVEL({ id: 'l9', nombre: 'Prueba de recorrido', lugar: 'x', antes: ['x'], cielo: 'CIELO_QUEMA', musica: 'l1', portada: [], crear(M) {
  M.base({ f: 0, c: 160, ft: 'LAJA', ct: 'TECHO_V', w: 'LADRILLO', l: 130 });
  M.sec('a', M.rect(0, 0, 640, 640)); M.sec('b', M.rect(672, 0, 640, 640)); M.sec('c', M.rect(0, 672, 640, 640)); M.sec('d', M.rect(672, 672, 640, 640), { f: 64 });
  M.puerta('p1', M.rect(640, 256, 32, 128)); M.puerta('p2', M.rect(256, 640, 128, 32), { llave: 'cobre', tex: 'PUERTA_COBRE' }); M.puerta('p3', M.rect(640, 928, 32, 128), { modo: 'accion', espera: 0 });
  M.sec('foso', M.rect(736, 224, 512, 160), { f: -96, ft: 'TIERRA' }); M.sec('sal', M.rect(736, 224, 32, 32), { f: -48 }); M.sec('repisa', M.rect(1120, 480, 192, 160), { f: 40 }); M.montacargas('ele', M.rect(544, 1184, 96, 96), { abajo: 0, arriba: 64 }); M.sec('paso', M.rect(640, 1184, 32, 96), { f: 64, c: 192 });
  M.palanca('pal', 0, 1000, 0, { accion: [['abrir', 'p3', 'queda'], ['despertar', 'g'], ['mensaje', 'Se abrió algo']] });
  M.cosa('ficha_cobre', 1216, 560); M.cosa('locro', 300, 60); M.cosa('metralla', 300, 900); M.cosa('w_trabuco', 100, 300); M.cosa('peon', 900, 120, { ang: 180 }); M.cosa('peon', 300, 1200, { ang: 270 }); M.cosa('peon', 900, 900, { ang: 180, grupo: 'g', aparece: true }); M.cosa('perro', 1000, 1000, { ang: 180, grupo: 'g', aparece: true }); M.cosa('fogon', 520, 100); M.cosa('tambor', 60, 600);
  M.alMorir('g', [['mensaje', 'Silencio'], ['abrir', 'fin', 'queda']]); M.puerta('fin', M.rect(1312, 928, 32, 128), { f: 64, modo: 'accion', espera: 0 }); M.sec('salida', M.rect(1344, 896, 192, 192), { f: 64 }); M.zona(M.rect(1376, 928, 128, 128), { accion: [['salir']] }); M.inicio(100, 100, 0); } });
