# ZAFRA: guía de arte

ZAFRA es un juego de disparos en primera persona con ritmo de los 90, hecho para jugar en el celular en horizontal. Todo el arte es propio.

**Mundo.** Tucumán, agosto de 1932. El Ingenio El Desvelo (inventado) tuvo diez cosechas récord seguidas. La leyenda popular dice que los dueños de ingenios firmaban un trato: cosecha asegurada a cambio de un peón por año, entregado a El Familiar, el perro negro que arrastra cadenas en el sótano. Quien juega es golondrina: así se llama a quien viaja cada invierno a cortar caña. Entra de noche, con un machete, a buscar a su cuadrilla.

**Aspecto.** Noche índigo, brasas naranjas, azúcar color hueso, cobre con verdín, melaza oscura y brillante. Las criaturas están hechas de lo que hay en un ingenio: bagazo, cuero, cadenas, cobre, trapos, huesos de animales, melaza. Al recibir golpes sueltan melaza espesa y chispas.

## Originalidad (regla dura)

Cada figura nace de la leyenda y del ingenio. Está prohibido parecerse a personajes, armas, íconos, retratos o composiciones de juegos, películas o series existentes. En particular, evitar: calaveras flotantes en llamas, demonios marrones con púas, demonios rosados, bolas rojas de un solo ojo, bestias con cuernos y lanzacohetes en el brazo, soldados de armadura verde, una cara de protagonista en la barra de estado, letras metálicas con forma de logo conocido. Si una idea te recuerda a un juego concreto, cambiá silueta, material y función.

## Herramienta

Todo sprite sale de un modelo 3D escrito en C++ con campos de distancia (`tools/sculpt/sculpt.hpp`, esqueletos en `tools/sculpt/rig.hpp`). El programa lo fotografía desde 5 ángulos (el motor espeja los otros 3), y `tools/arte.py` lo pasa a la paleta de 256 colores (`tools/palette.py`).

Leé primero `tools/sculpt/sculpt.hpp` completo, `tools/sculpt/rig.hpp` y el ejemplo terminado `tools/sculpt/models/peon.cpp`. Su hoja de contacto es `docs/ref_peon.png`: **esa es la vara de calidad**.

```
python3 tools/arte.py modelo NOMBRE --frames w0,a0 --rots 0,2 --ss 2 --scale 4   # vistazo rápido: build/vista/NOMBRE.png
python3 tools/arte.py modelo NOMBRE                                              # completo: build/raw + build/hojas/NOMBRE.png
python3 tools/arte.py textura ARCHIVO                                            # texturas repetibles
python3 tools/arte.py imagen ARCHIVO                                             # imágenes en perspectiva
```

La máquina tiene 4 núcleos y la comparten varios agentes: usá `--threads 2`, `--ss 2` para vistazos y nunca lances más de dos renders a la vez. Mirá SIEMPRE el resultado con la herramienta Read sobre el PNG y corregí. Mínimo tres rondas de mirar y mejorar por figura.

### Convenciones

- Modelo: +X adelante, +Y izquierda del modelo, +Z arriba, piso en z=0, origen entre los pies. 1 unidad del modelo = 1 unidad del juego. Una persona mide unas 58 unidades (32 unidades ≈ 1 metro).
- `ppu` = píxeles por unidad. 2 para casi todo.
- `rot 0` de frente a cámara, `1` a 45° por la izquierda del modelo, `2` perfil (mira hacia la izquierda de la imagen), `3` tres cuartos de atrás, `4` de espaldas.
- `m.weakPoint("id", posición, radio)` marca puntos débiles. El juego usa su posición en píxeles por cuadro y rotación para decidir los impactos, así que tienen que coincidir con lo dibujado. `vis` se calcula solo.
- `emit > 0.99` = luz propia (ojos, brasas, fogonazos). Usa rampas de brillo pleno que la oscuridad no apaga. El color de la brasa va de rojo a naranja, amarillo y blanco; el de la luz mala, de verde azulado a menta y blanco. Emitir solo lo que de verdad brilla.
- Las restas (`sub`) pintan el corte con el material en uso.

### Calidad que se espera

1. **Silueta** reconocible en negro a 60 px de alto. Cada enemigo se distingue de los otros sin ver el color.
2. **Volumen y material**: relieve, vetas, costuras, remaches, mugre, brillo según el material. Cero superficies lisas y vacías.
3. **Contraste**: zonas claras y oscuras bien separadas. Los sprites se ven chicos en un celular, sobre fondos oscuros.
4. **Animación** con peso: la caminata mueve cadera, hombros y cabeza; el ataque tiene preparación clara (el jugador debe leerla), golpe y recuperación; el dolor sacude todo el cuerpo; la muerte se desarma en etapas y termina en un resto plano sobre el piso (alto menor a 14 unidades).
5. **Pie firme**: los pies apoyan en z≈0 y la figura no salta entre cuadros sin motivo.
6. **Coherencia** entre rotaciones: es el mismo cuerpo visto de otro lado.

### Nombres de cuadros

`w0..w3` caminata, `a0` preparación del ataque, `a1` golpe o disparo, `a2` recuperación, `p` dolor, `s0..` especial, `d0..` muerte (1 sola rotación, `rots: 1`; el último queda como cuerpo en el piso). Todo lo demás lleva `rots: 5`.

## Paleta

16 rampas de 16 tonos: hierro, hueso, bagazo, cuero, ladrillo, óxido, piel, sangre, melaza, bronce, verdín, cañaveral, noche, ceniza, y las dos de brillo pleno: brasa y luzmala. Los colores de los materiales se eligen en `hex(0xRRGGBB)` cerca de esas rampas; el cuantizado hace el resto. Si un color sale sucio, acercalo a una rampa.

## Reglas de texto en español

Si algo lleva texto visible, es español rioplatense claro y concreto. Palabras prohibidas en todo texto visible: nadie, ninguno, ninguna, habitar, sostener, intención, genuino, autenticidad. Prohibidas también las fórmulas «No es X, es Y», «Mientras A hace B, X hace Y», «Poco X, mucho Y», «Es X, pero también Y», «Donde hay X, no hay Y».
