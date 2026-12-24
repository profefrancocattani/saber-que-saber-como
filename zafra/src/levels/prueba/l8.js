// muestrario: todo el arte a la vista para revisar escala, luz y alineacion
NIVEL({ id: 'l8', nombre: 'Muestrario', lugar: 'x', antes: ['x'], cielo: 'CIELO_LUNA', musica: 'l1', portada: [], crear(M) {
  M.base({ f: 0, c: 192, ft: 'LAJA', ct: 'TECHO_V', w: 'LADRILLO_H', l: 150 });
  M.sec('patio', M.rect(0, 0, 1600, 900), { c: 512, muro: 192, ct: 'CIELO', ft: 'TIERRA', w: 'NICHOS', l: 140 });
  M.sec('pasto', M.ngon(400, 420, 200, 10), { c: 512, muro: 192, ct: 'CIELO', ft: 'PASTO', w: 'NICHOS', l: 140 });
  M.sec('sala', M.rect(0, 932, 1600, 700), { ft: 'BALDOSA', w: 'EMPAPELADO', ct: 'TECHO_P', c: 160, l: 170 });
  M.sec('foso', M.rect(1200, 1300, 320, 260), { f: -40, ft: 'MELAZA', liq: true, dmg: 5, c: 160, w: 'COBRE', l: 160, ct: 'TECHO_P' });
  M.puerta('p1', M.rect(200, 900, 128, 32), { tex: 'PUERTA_COBRE', espera: 0 }); M.puerta('p2', M.rect(700, 900, 64, 32), { tex: 'PUERTA_HUESO' }); M.puerta('p3', M.rect(1200, 900, 64, 32), { tex: 'PUERTA_VERDIN' });
  M.sec('horno', M.rect(1632, 200, 500, 500), { ft: 'CENIZA', w: 'HORNO', ct: 'ROCA', c: 128, l: 120, fx: 'fuego' }); M.sec('boca', M.rect(1600, 380, 32, 128), { c: 112, w: 'JAMBA' });
  M.sec('hierro', M.rect(1632, 800, 500, 500), { ft: 'MOSAICO', w: 'HIERRO_R', c: 192, l: 150 }); M.sec('boca2', M.rect(1600, 1000, 32, 128), { c: 112, w: 'JAMBA' });
  const E = ['peon', 'quemado', 'capataz', 'mayordomo', 'perro', 'cenizo', 'luzmala', 'almamula', 'calderero', 'viuda', 'familiar']; E.forEach((e, i) => M.cosa(e, 120 + i * 135 + (i > 9 ? 40 : 0), 640, { ang: 270 - (i % 3) * 25 }));
  const O = 'guarapo locro tableta yunta chapita guardamonte peto balas balas_c metralla metralla_c remaches remaches_c melaza melaza_c centella centella_c zurron w_revolver w_trabuco w_remachadora w_lanzamelaza w_farol ficha_cobre ficha_hueso ficha_verdin mate poncho botas vale'.split(' '); O.forEach((o, i) => M.cosa(o, 80 + (i % 15) * 72, 1010 + ((i / 15) | 0) * 80));
  const S = 'tambor barril bolsas atado farol_pie antorcha fogon carro engranajes poste poste_luz arbol cania maceta palma estatua candelabro reloj silla tacho valvula sombrero escritorio vela huesos farol_colg gancho cadena'.split(' '); S.forEach((o, i) => M.cosa(o, 80 + (i % 14) * 84, 1300 + ((i / 14) | 0) * 180, { ang: 270 }));
  const C = 'd_cartel_trapiche d_cartel_tachos d_cartel_calderas d_cartel_administracion d_cartel_sotano d_cartel_balanza d_cartel_peligro d_cartel_salida d_cartel_canaveral d_cartel_cuadrilla d_flecha_izq d_flecha_der d_almanaque d_retrato d_planilla d_tiza_flecha d_tiza_diez d_tiza_poraca d_tiza_nobajes d_tiza_golondrina d_zarpazo0 d_agujero0'.split(' '); C.forEach((c, i) => M.calco(c, 1532 - i * 70, 0, 90, { z: 70 })); M.palanca('a', 40, 0, 90, { accion: [] }); M.palanca('b', 1600, 900 - 80, 180, { tex: 'd_valvula', accion: [] }); M.palanca('c', 0, 200, 0, { tex: 'd_boton', accion: [] });
  M.inicio(700, 120, 90); } });
