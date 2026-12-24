# ZAFRA

Juego de tiros en primera persona para el celular, en horizontal, con ritmo de los años 90. Es un juego **original**: nombre, historia, personajes, dibujos, niveles, sonidos y música se hicieron para este proyecto, por código. Transcurre en Tucumán, en agosto de 1932, dentro de un ingenio inventado y con leyendas del norte argentino.

## Jugar

Abrí `index.html` en el navegador del celular. Es un solo archivo y anda sin internet. Si el teléfono está parado, el juego se dibuja girado: ponelo de costado. El botón **Pantalla** lo agranda donde el navegador lo permite.

| | Celular | Teclado y mouse |
|---|---|---|
| Caminar y correr | Pulgar izquierdo; hasta el borde, corre | WASD; Shift va despacio |
| Mirar y apuntar | Arrastrar del lado derecho | Mouse |
| Tirar | Fuego (también se arrastra) | Botón izquierdo |
| Saltar | Saltar | Espacio |
| Pulso firme | Pulso | Botón derecho o Q |
| Cambiar de arma | Arma: tocar o deslizar | Rueda o 1 a 6 |
| Puertas y palancas | Aparece un botón al lado | E |
| Mapa y pausa | Arriba a la derecha | M y Escape |

También acepta joystick. La partida se guarda en el navegador.

## Armar el HTML

```sh
node tools/build.mjs            # arma index.html
node tools/build.mjs --prueba   # suma los niveles de prueba, en build/prueba.html
```

El arte ya está empaquetado en `src/assets`. Para rehacerlo hacen falta Python (numpy y Pillow) y g++: `python3 tools/arte.py todo` y después `python3 tools/arte.py empaquetar`.

- `src/js`: motor, jugador, enemigos, sonido, controles y menús, en orden de carga.
- `src/levels`: un archivo por nivel. `docs/NIVELES.md` explica cómo se arma uno.
- `tools/sculpt` y `tools/tex`: esculturas y texturas que se convierten en sprites.
- `docs/ARTE.md` y `docs/AUDIO.md`: criterios de dibujo y de sonido.

## Probar

```sh
node tools/nivel.mjs l1                     # revisa el nivel, el recorrido y la munición
node tools/test/recorre.mjs l1 1 7          # una persona simulada lo juega (dificultad 1, semilla 7)
node tools/test/toques.mjs 844 390          # dedos simulados en un celular
node tools/test/teclado.mjs                 # teclado, mouse y joystick
node tools/test/telefono.mjs build/prueba.html dedos   # casos finos del celular; también noche, sensor, marco, almacen y ritmo
node tools/test/encaje.mjs l1               # busca rincones donde alguien podría quedar encajado
node tools/test/reglas.mjs                  # reglas que alguna vez se rompieron: paredes, saltos, montacargas, trampas
node tools/test/trabas.mjs                  # enemigos que podrían quedar trabados y frenar la partida
node tools/test/caida.mjs                   # qué cambia al volver al fogón después de una caída
node tools/test/jefe.mjs 1                  # peleas simuladas contra El Familiar
node tools/test/rinde.mjs index.html 0 4    # tiempo por cuadro con el procesador frenado 4 veces
```

Letra de los menús: Jersey, de The Soft Type Project Authors (licencia SIL Open Font License 1.1, en `src/fonts`).
