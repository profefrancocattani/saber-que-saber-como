# ZAFRA: cómo se hace un nivel

Un nivel es un archivo `src/levels/lN.js` con una sola llamada `NIVEL({...})`. Todo es original: planos, trampas y textos propios. Prohibido calcar mapas de otros juegos.

## Unidades y cuerpos

- 32 unidades (u) = 1 m. `x` crece al este, `y` al norte, `z` hacia arriba. Ángulos en grados: 0 este, 90 norte, 180 oeste, 270 sur.
- Quien juega: radio 15, alto 56, ojos a 46. Sube escalones de hasta 24. **Salta**: llega a repisas de hasta 48 u con comodidad (56 al límite) y cruza huecos de hasta 176 u corriendo. Corre a 560 u/s: cruza 1000 u en menos de 2 segundos, así que los espacios tienen que ser amplios.
- Puertas: 96 a 128 u de ancho (mínimo 64), 16 a 24 de espesor, y las paredes de alrededor de 16 a 32 u de espesor. Pasillos: 128 u o más. Techo mínimo 80 (peón y capataz miden 56 y 64), 112 donde anden viuda (72) o calderero (84), 160 o más para El Familiar (118).
- Anchos por bicho: `almamula` necesita pasos de 96+, `calderero` 112+, `familiar` 200+.
- Líquido con `dmg`: hace daño por segundo salvo con botas. Poner siempre cómo salir (escalón de 24 o menos o repisa de 48 o menos).

## Definición

```js
NIVEL({
  id: 'l1', nombre: 'El cañaveral', lugar: 'Ingenio El Desvelo · 21:40', cielo: 'CIELO_QUEMA', musica: 'l1',
  antes: ['Dos a cuatro párrafos breves que se leen antes de entrar.', '...'],
  portada: [[x, y, zOjo, angRad, pitchRad, barridoRad], ...],   // solo l1: 3 o 4 vistas lindas para el fondo del menú (z absoluta)
  crear(M, dif) { ... }
});
```

## Dibujo del mapa (métodos de `M`)

Las formas se apilan: **cada forma nueva tapa a las anteriores donde se superponen**. Primero lo grande, después el detalle. Dos sectores que se tocan quedan comunicados si las alturas lo permiten; donde no hay sector, hay pared maciza. Para separar dos cuartos hay que dejar un espacio sin sector entre ellos (16 a 32 u) y unirlos con una puerta o un vano que cubra ese espacio.

- Figuras: `M.rect(x, y, ancho, alto)`, `M.ngon(cx, cy, radio, lados, giroGrados, radioY)`, o una lista `[[x,y],...]` en cualquier sentido.
- `M.base({...})` valores por defecto para lo que sigue: `f` piso, `c` techo, `ft` textura de piso, `ct` de techo (`'CIELO'` para aire libre), `w` pared, `wl` escalón de abajo, `wu` dintel, `l` luz 0..255, `ext` textura de afuera del edificio.
- `M.sec(id, pts, {f, c, ft, ct, w, wl, wu, l, fx, dmg, liq, sx, sy, secreto, tag, muro, ext})`. `fx`: `'parpadeo' | 'pulso' | 'fuego' | 'estrobo'`. `liq: true` ondula (con `ft` MELAZA, AGUA o BRASAS). `sx, sy`: cinta transportadora en u/s (con `ft: 'CINTA'`). `secreto: true` cuenta como rincón escondido. Al aire libre usar `ct: 'CIELO', c: 512, muro: 176`: `muro` es la altura visible de las paredes que dan al vacío.
- `M.hueco(pts)` saca un pedazo (columnas, macizos). Ideal para cobertura.
- `M.puerta(id, pts, {tex, llave: 'cobre'|'hueso'|'verdin', espera: 4, modo: 'uso'|'accion', alto, vel, jamba})`. Se abren al empujarlas. `modo: 'accion'` solo se abre con una palanca o zona. `espera: 0` queda abierta. Texturas: PUERTA_M (64 ancho x 128 alto), PUERTA_H y PORTON (128x128), PUERTA_COBRE, PUERTA_HUESO, PUERTA_VERDIN (64x128). La puerta debe medir 128 de alto o menos: el sector vecino da la altura.
- `M.montacargas(id, pts, {abajo, arriba, inicia: 'abajo'|'arriba', modo: 'piso'|'ciclo', vel, espera, ft})`: sube al pararse encima o al empujarlo; `'ciclo'` va y viene solo.
- `M.prensa(id, pts, {abajo, arriba, vel, dmg, pausa})`: techo que baja y aplasta. `dmg` es el golpe; el piso queda limpio.
- `M.puente(id, pts, {alto, grosor: 8, ft, ct, tex, l})`: losa sobre lo que ya haya abajo (pasarelas, entrepisos, techitos). Se puede pasar por arriba y por abajo. Declararlo **después** de los sectores que cruza. `alto` es la altura absoluta de la cara de arriba. Dejar 72 u libres abajo para pasar.
- `M.escalera(id, x, y, dir, n, {ancho, huella: 32, dz: 16, z0})`: `n` escalones desde (x,y) hacia `'e'|'o'|'n'|'s'`. El rectángulo crece desde (x,y): hacia el este ocupa `x..x+n*huella`, `y..y+ancho`; hacia el oeste `x-n*huella..x`; hacia el norte `x..x+ancho`, `y..y+n*huella`; hacia el sur `y-n*huella..y`. El primer escalón queda en `z0+dz`. Con `dz` negativo baja.
- `M.linea(a, b, {tex, alto, z, pasa, bala, ve})`: reja, alambrado, baranda o cortina de caña entre dos puntos. `pasa: true` se atraviesa; `bala: false` deja pasar tiros; `ve: false` tapa la vista. Para REJA y BARANDA: `bala: false`. CANA_R: `pasa: true, ve: false, bala: false` (cortina de cañas: escondite y emboscada). `z` se cuenta desde el piso más alto de los dos sectores que separa.
- `M.pared(a, b, {tex})` cambia la textura de ese tramo, siempre que `a` y `b` sean vértices que ya existen (la pared no se corta sola); con `fit: true, z` centra y estira a tramos enteros (carteles grandes, máquinas).
- `M.inicio(x, y, ang)`.
- `M.cosa(tipo, x, y, {ang, z, grupo, aparece, emboscada, patrulla: [[x,y],...], min, max})`: enemigos, objetos y escenografía. `min`/`max` = dificultad (0 Changuito, 1 Golondrina, 2 Machetero, 3 Carne de perro). `aparece: true` + `grupo`: no está hasta que una acción `['despertar', grupo]` lo trae. `emboscada: true`: no reacciona al ruido, solo a la vista. `z`: para ponerlo sobre un puente.
- `M.calco(nombre, x, y, ang, {z: 48, esc})` pegado a la pared: (x,y) sobre la línea de la pared y `ang` hacia donde mira (la normal). `M.mancha(nombre, x, y, {ang, esc})` en el piso.
- `M.palanca(id, x, y, ang, {z: 40, tex: 'd_palanca'|'d_boton'|'d_valvula', accion: [...], llave, unaVez: true, tiro, vuelve})`: sobre la pared, igual que un calco. `tiro: true`: se activa disparándole.
- `M.zona(pts, {accion, unaVez: true, si: 'muertos:grupo' | 'ficha:cobre'})`: al pisarla.
- `M.alMorir(grupo, [...acciones])`: cuando cae todo el grupo.
- `M.sonido(nombre, x, y, vol)`: fuego, vapor, melaza, viento, maquina, grillos, cinta, cadena.

**Acciones:** `['abrir', id, 'queda']`, `['cerrar', id]`, `['montacargas', id]`, `['piso', id, z, vel]`, `['techo', id, z, vel]`, `['despertar', grupo]`, `['mensaje', texto, segundos]`, `['luz', id, nivel, fx]`, `['sonido', nombre, id]`, `['musica', pista]`, `['temblor', 1]`, `['esperar', segundos]`, `['ir', x, y, ang]`, `['dar', objeto]`, `['salir']`. El `id` es el del sector (o su `tag`).

La salida es una zona o palanca con `['salir']`. Que se vea venir: cartel, puerta grande, luz.

## Texturas

Medidas en unidades: ancho x alto. La pared se alinea desde el piso del sector.

- Paredes de 64x64: HIERRO (chapa con remaches), HIERRO_R (rayas de peligro), COBRE, BOLSAS (azúcar apilada), RAICES, AZULEJO, HORNO, HORNO2 (bocas de horno prendidas), TABLERO (manómetros), JAMBA.
- 64x128: LADRILLO_H (con hollín), CHAPA (acanalada), CANOS, TABLAS, EMPALIZADA, CANAVERAL (muralla de caña), NICHOS, EMPAPELADO, MADERA (boiserie), BIBLIOTECA, VENTANA (con luz), VENTANA_C (a oscuras).
- 128x128: LADRILLO, ADOBE, REVOQUE, PIEDRA, TRAPICHE (engranajes).
- Pisos (64x64): TIERRA, PASTO, CENIZA, CEMENTO, LAJA, TABLON, BALDOSA, MOSAICO, REJILLA, CHAPA_P, AZUCAR, ALFOMBRA, CINTA, TRAMPILLA, LOSA, ROCA. Escalones: ESCALON_M (madera), ESCALON_P (piedra). Líquidos: MELAZA, MELAZA_F (fría), AGUA, BRASAS.
- Techos: TECHO_V (vigas), TECHO_C (chapa), TECHO_P (cielorraso), TECHO_H (hormigón), ROCA, LUZ (panel que alumbra).
- Líneas: CANA_R (64x128), REJA, ALAMBRADO (64x64), BARANDA (se usa con `alto: 36`, se puede saltar), CADENAS_M (64x128). El dibujo se apoya en el piso y se repite hacia arriba; ALAMBRADO tiene pasto al pie, así que va con `alto: 64`.
- Cielos: CIELO_QUEMA (cañaveral ardiendo), CIELO_LUNA, CIELO_HUMO, CIELO_ALBA.
- Calcos de pared: d_cartel_{trapiche, tachos, calderas, administracion, sotano, balanza, peligro, salida, canaveral, cuadrilla}, d_flecha_izq, d_flecha_der, d_almanaque, d_retrato, d_planilla, d_tiza_{flecha, diez, poraca, nobajes, golondrina}, d_zarpazo0/1, d_agujero0/1. De piso: d_mancha0/1/2, d_charco0/1, d_quemado.

## Cosas

- **Enemigos** (vida): `peon` 60 tira cañas y pega cerca; `quemado` 42 corre y estalla; `capataz` 110 marca con una línea y tira adonde vas a estar; `mayordomo` 190 capataz jefe que da órdenes; `perro` 70 rodea y salta; `cenizo` 55 perro más rápido; `luzmala` 90 vuela y tira chispas que persiguen; `almamula` 330 embiste, máscara blindada; `calderero` 650 bombardea por elevación; `viuda` 520 se copia y levanta caídos; `familiar` jefe.
- **Cura y peto:** guarapo +10, locro +25, tableta +2, yunta (100, hasta 200), chapita +2, guardamonte (peto 100), peto (200).
- **Munición:** balas 10, balas_c 50, metralla 4, metralla_c 20, remaches 20, remaches_c 100, melaza 2, melaza_c 8, centella 20, centella_c 80, zurron (entra el doble).
- **Armas:** w_revolver, w_trabuco (cerca), w_remachadora (rápida), w_lanzamelaza (explosiva), w_farol (rayo que salta). Quien juega arranca con machete, revólver y 40 balas.
- **Llaves:** ficha_cobre, ficha_hueso, ficha_verdin. **Poderes:** mate (pulso firme 40 s), poncho (les cuesta apuntarte), botas (la melaza no quema). **vale**: coleccionable.
- **Escenografía sólida:** tambor (explota), barril, bolsas (se rompe), atado, farol_pie (luz), antorcha (luz), carro, engranajes, poste, poste_luz (luz alta), arbol, maceta, palma, estatua, candelabro (luz), reloj, tacho, valvula, escritorio. **Sin choque:** cania, huesos, silla, sombrero, vela (luz). **Colgadas del techo:** farol_colg (luz), gancho, cadena. **fogon**: punto de guardado, uno cada 90 a 150 segundos de juego y siempre antes de una pelea grande.

## Diseño

1. **Se entiende sin leer.** Un hito visible desde lejos en cada zona (chimenea, portón, máquina, boca de horno). La puerta cerrada se ve **antes** que su ficha.
2. **Vueltas, atajos y ventanas.** El plano se recorre en anillos: cada puerta con ficha se abre a un lugar ya visto o crea un atajo. Mínimo dos caminos entre las zonas grandes. Ventanas y rejas que muestren adónde se va a llegar.
3. **Tres alturas o más.** Pasarelas, fosos, balcones, montacargas. Tiradores arriba, cuerpo a cuerpo abajo.
4. **Cada pelea plantea una pregunta distinta.** Mezclar funciones: uno que empuja (perro, quemado, almamula) con uno que fija (capataz, luzmala, calderero). Cobertura de media altura (48 a 64 u) y columnas de 48 a 96 u. Las arenas miden de 700 a 1400 u de lado, con dos salidas.
5. **Emboscadas justas.** Se anuncian (sonido, luz que baja, mensaje) y dejan espacio para moverse. Que aparezcan a más de 260 u de donde está parado quien juega.
6. **Ritmo.** Tensión, pelea, respiro con botín, rareza, pelea grande. El primer minuto enseña algo sin riesgo.
7. **Luz con dirección.** Fondo de 96 a 144; focos de 176 a 224 donde hay que ir; rincones de 64 a 88 con algo adentro. Cada fuente visible (farol, horno, ventana) con un charco de luz: un sector más chico y más claro alrededor.
8. **Rincones escondidos:** 3 a 5 por nivel, con pista (textura distinta, tiza, una pared que suena hueca con luz, una repisa que se ve de lejos). Cada uno con algo que valga. 4 a 6 vales repartidos, casi todos en lugares que piden saltar o buscar.
9. **Detalle con moderación.** Cada cuarto cuenta para qué servía. Escenografía contra las paredes y en grupos, sin tapar pasos. De 60 a 140 piezas por nivel.
10. **Encastre limpio.** Coordenadas múltiplos de 8, mejor de 16 o 32. Alturas de piso múltiplos de 8. Nada de sectores de menos de 8 u.

Medida de referencia: entre 3500x3000 y 6000x5000 u, de 120 a 450 sectores, de 7 a 12 minutos la primera vez.

## Comprobar

```sh
node tools/nivel.mjs l1 --plano=build/vista/l1.png     # errores, recorrido, balance y plano
node tools/nivel.mjs l1 --dif=3 --breve
node tools/foto.mjs l1 build/vista/l1 --hoja --sin "x,y,ang" "x,y,ang,pitch"   # fotos en 3D con el dibujo real
node tools/test/recorre.mjs l1 1 7                     # una persona simulada intenta terminarlo
```

Tiene que dar **sin errores** y el recorrido tiene que llegar a la salida. El balance en Golondrina: munición entre x1.5 y x2.6 de la vida enemiga (sin contar lo que se trae puesto), cura entre 200 y 450.

## Trampas conocidas

- Una losa pegada a una puerta cerrada deja a la persona simulada sin camino: dejar un paso de 32 entre las dos.
- Una puerta más angosta que 32 tiene que contener una fila de la grilla (x = 16 + 32k, y = 8 + 32k); si no, el recorrido la atraviesa.
- `fx: 'pulso'` baja la luz al 44 %: con paredes grandes y oscuras se ve un rectángulo negro.
- Munición y cura debajo de una losa: la persona simulada se queda arriba dando vueltas.
- Una prensa en ciclo se frena subiéndole el techo a una altura inalcanzable a velocidad casi nula.

## Textos

Español rioplatense, voseo, frases cortas y concretas. Palabras vedadas: habitar, sostener, intención, genuino, autenticidad, nadie, ninguno, ninguna. Vedadas también las fórmulas «no es X, es Y», «mientras A hace B, X hace Y», «poco X, mucho Y», «es X, pero también Y», «donde hay X, no hay Y». Los mensajes dentro del juego llevan 60 caracteres o menos.
