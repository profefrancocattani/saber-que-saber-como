# ZAFRA: contrato de audio

Un solo archivo: `src/js/30-audio.js`. Define la constante global `Snd`. Sin archivos de sonido: todo se sintetiza por código. Sin dependencias. Se concatena con el resto del juego dentro de un mismo `<script>`, así que no usa `import`/`export` y todo lo interno queda dentro de una función autoejecutable: `const Snd = (() => { ...; return api; })();`

Todo es original: efectos y melodías. Prohibido citar o imitar temas de juegos, películas, canciones o himnos existentes.

## API

```js
Snd.prepare(ms)            // genera efectos por tandas: trabaja como mucho `ms` milisegundos y devuelve el progreso 0..1. Se llama en cada cuadro de la pantalla de carga. No necesita AudioContext.
Snd.init()                 // crea o reanuda el AudioContext. Se llama dentro de un toque del usuario. Se puede llamar muchas veces.
Snd.play(nombre, o)        // o = {x, y, vol = 1, rate = 1, ui = false}. Con x,y el sonido es espacial. Devuelve un identificador o 0. Nombre desconocido: no falla, avisa una vez por consola.
Snd.stop(id)               // corta con una caída de 30 ms
Snd.loop(clave, nombre, x, y, vol)   // prende o actualiza un sonido continuo ubicado en el mundo. Se llama seguido con la misma clave.
Snd.unloop(clave)          // lo apaga con caída suave. Snd.unloopAll() apaga todos.
Snd.listener(x, y, ang)    // posición y ángulo (radianes, 0 = +x, crece hacia la izquierda) de quien juega, en cada cuadro
Snd.music(pista)           // cambia de pista con fundido de 0,6 s. Snd.music(null) apaga.
Snd.intensity(v)           // 0..1: con enemigos despiertos la música suma percusión y distorsión, sin cortes
Snd.setVol({sfx, music})   // 0..1 cada uno, con curva perceptual
Snd.suspend(); Snd.resume();
Snd.names                  // lista de efectos disponibles
Snd.ready                  // true cuando prepare() terminó
```

Todo tolera la falta de `AudioContext` (pruebas en Node o navegadores sin sonido): no tira errores.

**Espacial.** Distancia: volumen pleno hasta 160 unidades, cae suave y llega a 0 a las 1500. Paneo estéreo según el ángulo respecto de quien escucha; lo que suena atrás pierde agudos (pasabajos suave). Usar `StereoPannerNode` y, si falta, paneo con dos ganancias.

**Polifonía.** 26 voces como máximo. Si se llena, se corta la más vieja y más baja. El mismo efecto no se repite más de 4 veces a la vez ni dentro de los 25 ms. Compresor suave a la salida para que un tiroteo no sature.

**Sonido de época.** Muestras a 22 050 Hz mono, pegada fuerte, algo de saturación, colas cortas. Cada disparo se compone por capas: chasquido inicial (1 a 3 ms), cuerpo grave que cae de tono, ruido filtrado, cola de sala corta, y el ruido mecánico del arma. Variación de ±4 % en la altura para que no canse. Los que se repiten mucho (`paso`, `impacto`, `peon_dolor`...) tienen 2 a 4 variantes.

**Costo.** Todos los efectos juntos: menos de 2,5 s de cálculo en Node de escritorio y menos de 14 MB en memoria. Música: sin renderizar temas completos; motor de patrones tipo tracker que programa notas con anticipación de 0,15 a 0,3 s usando muestras cortas sintetizadas (bombo, caja, palmas, bajo, cuerda punteada, guitarra distorsionada, viento, coro) y nodos nativos. Nunca más de 40 nodos vivos.

## Efectos

Armas: `machete`, `machete_hit`, `machete_pared`, `revolver`, `gatillo` (sin balas), `trabuco`, `trabuco_carga`, `remachadora`, `remachadora_vapor`, `lanzamelaza`, `farol_carga`, `farol_rayo`, `cambio`.
Impactos: `rebote` (chapa que desvía un tiro), `impacto` (pared), `impacto_fibra` (cuerpo), `critico` (punto débil: crujido brillante, muy satisfactorio), `explosion`, `melaza_splash`, `chispazo`.
Quien juega: `paso`, `paso_chapa`, `salto`, `caida`, `dolor`, `muerte`, `uso_no`, `pulso` (respiración al apuntar fino, muy suave).
Objetos: `item`, `arma`, `ficha`, `poder`, `secreto`, `fogon`.
Mundo: `puerta_abre`, `puerta_cierra`, `puerta_traba`, `montacargas`, `montacargas_fin`, `palanca`, `prensa`, `portal` (aparición de enemigos).
Continuos (se repiten sin costura): `fuego`, `vapor`, `melaza`, `viento`, `maquina`, `grillos`, `cinta`, `cadena`.
Enemigos, para cada uno de `peon`, `capataz`, `perro`, `luzmala`, `almamula`, `calderero`, `viuda`, `familiar`: `X_ve` (te descubrió), `X_ataca`, `X_dolor`, `X_muere`, `X_idle`. Cada especie con timbre propio: el peón cruje y sopla como caña seca; el capataz silba y murmura entre dientes; el perro gruñe con cadena; la luz mala canta con vidrio; la almamula relincha con hierro; el calderero resopla vapor y retumba; la viuda susurra al revés; El Familiar ruge grave con cadenas enormes.
Ataques: `fija` (tono que sube cuando te están apuntando), `lanza` (algo arrojado), `llamarada`, `embestida`, `mortero`, `silbido` (proyectil de mortero cayendo), `escudo`.
Interfaz: `ui_mover`, `ui_ok`, `ui_no`, `conteo`.

## Música

El folklore del norte argentino con máquinas: bombo legüero, ritmos de malambo, chacarera, vidala y baguala (compás de 6/8 contra 3/4), cuerdas punteadas, y encima bajo sucio, guitarra distorsionada, golpes de hierro. Composición propia, con secciones que cambian (mínimo A-A-B-A-C por tema y 60 a 100 segundos antes de repetir).

| pista | lugar | carácter |
|---|---|---|
| `menu` | pantalla de título | vidala lenta y amenazante, viento, bombo lejano |
| `l1` | El cañaveral | malambo rápido y nervioso, guitarra distorsionada en riff, grillos entre frases |
| `l2` | El trapiche | industrial en 6/8, hierros a tempo, bajo que empuja |
| `l3` | Los tachos | medio tiempo pesado, burbujeo grave, melodía de quena distorsionada |
| `l4` | La casa del patrón | vals criollo torcido que se rompe en distorsión |
| `l5` | El sótano | casi sin melodía: baguala grave, coro, cadenas, latido |
| `jefe` | El Familiar | malambo al límite, doble bombo, riff cromático |
| `conteo` | planilla de fin de nivel | chacarera breve, tensa |
| `final` | amanecer | zamba serena, cuerda punteada y bombo suave |

## Prueba

No se puede escuchar: se mide. Un banco de prueba en `tools/test/audio.mjs` (Node, sin navegador) genera cada efecto, informa duración, pico, RMS, centroide espectral y tiempo de cálculo, y dibuja espectrogramas en una hoja PNG para mirar. Otro, con Playwright y `OfflineAudioContext` o `MediaStreamDestination`, comprueba que la música programa notas sin errores y que la mezcla no satura (pico menor a 0,98). Cada pista se exporta a WAV en `build/audio/` y se revisa su espectrograma: secciones distinguibles, bombo presente, sin silencios raros.
