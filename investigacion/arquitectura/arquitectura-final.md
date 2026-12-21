# Arquitectura final del libro

**Libro.** Ensayo de divulgación científica sobre la distancia entre sentir que se entiende y poder hacer, con la trampa de los tutoriales como punto de partida. Introducción, 12 capítulos en 4 partes y epílogo; unas 75.300 palabras.

**Base y procedencia.** Esta arquitectura toma como base la propuesta narrativa (el arco del aprendiz) e injerta piezas de la propuesta por preguntas y de la propuesta por decisiones. El detalle de puntajes e injertos está en `investigacion/arquitectura/evaluacion-del-juez.md`. Cuando una pieza viene de una propuesta distinta de la base, se marca con (P) si viene de la propuesta por preguntas y con (D) si viene de la propuesta por decisiones.

**Título de trabajo.** *Ver no alcanza*. La lista corta de títulos, con su estado de chequeo, cierra este documento.

**Convenciones.**
- Referencias al material: [dossier·ficha]. [B·B1] es la ficha B1 del dossier B; [D·f29], la ficha 29 del dossier D; [E·f7], la ficha 7 del dossier E; [F·F3.1], la ficha F3.1 del dossier F; [G·F17], la ficha F17 de la sección 2.2 del dossier G; [G·t9], la fila 9 de la tabla 2.1 del dossier G; [H·2.6], la ficha 2.6 del dossier H. "§6.3" remite al ítem 3 de la sección 6 del dossier indicado. V1 a V4 son las verificaciones dirigidas.
- Las marcas [SÓLIDO]/[ACOTADO]/[HIPÓTESIS] y [CONFIRMADO]/[VERIFICAR] se copian del dossier de origen. Cuando el libro propone algo sin prueba directa, la marca es [HIPÓTESIS].
- En cada aplicación, "Evidencia" señala lo que tiene prueba directa en los dossiers y "Extrapolación", lo que el libro propone probar.

---

## 1. Tesis central

Cuando una persona aprende una habilidad mirando demostraciones, releyendo o recibiendo explicaciones fluidas, su confianza en poder ejecutarla crece con cada exposición y su desempeño sin ayuda crece menos o se queda igual. Esa brecha se agranda cuanto más pulido, experto e inmediato es el recurso, porque la mente estima su propio dominio a partir de la facilidad con que procesa la explicación, y esa facilidad informa sobre la explicación y casi nada sobre la ejecución propia: entrega el "qué" de los pasos y deja sin datos el "cómo se sienten" al darlos. La brecha se achica con intervenciones que obligan a producir: intentar antes de ver la solución, recuperar sin el material a la vista, mezclar tipos de problema, explicar paso a paso, tener la herramienta en la mano y retirar el apoyo a medida que el aprendiz progresa. En aulas escolares esas intervenciones rinden efectos moderados (g de 0,20 a 0,40), dentro de fronteras medibles (conocimiento previo mínimo, retroalimentación correctiva, ayuda que se retira según el desempeño), y se sienten peor que las alternativas fluidas, lo que explica buena parte del abandono temprano.

### Eslabones de la tesis y su solidez (D)

| Eslabón | Evidencia principal | Solidez declarada en el libro | Capítulo |
|---|---|---|---|
| Mirar repetidamente sube la confianza más que el desempeño | Kardas y O'Brien (2018), seis experimentos de un laboratorio; extensión de Jordan et al. (2022) | [ACOTADO] | 1 |
| La fluidez es la clave dominante del juicio de aprendizaje | Koriat (1997); Rhodes y Castel (2008); Koriat y Bjork (2005); Rozenblit y Keil (2002) | [SÓLIDO] en laboratorio; [ACOTADO] en clases reales | 3 |
| La sensación de saber y la habilidad se disocian | H.M.; Cohen y Squire (1980); Packard y McGaugh (1996) | [SÓLIDO] en la clínica; la lectura del espectador como su negativo, [HIPÓTESIS] | 2 |
| Los recursos más pulidos, expertos e inmediatos amplifican la ilusión | Sullivan et al. (2014); Carpenter et al. (2013); Deslauriers et al. (2019); Fisher et al. (2015) | [HIPÓTESIS] integradora armada con piezas [SÓLIDO] y [ACOTADO] | 4 a 6 |
| Recuperar y espaciar dejan más que releer | Roediger y Karpicke (2006a); Yang et al. (2021); Ruitenburg et al. (2026) | [SÓLIDO] para retención; [ACOTADO] para transferencia | 7 |
| Intentar antes, mezclar y retirar el apoyo ayudan dentro de fronteras | Sinha y Kapur (2021); Brunmair y Richter (2019); Tetzlaff et al. (2025); Smit et al. (2025) | [ACOTADO] | 8 a 11 |
| La IA de acceso libre repite el patrón; con salvaguardas, lo atenúa | Bastani et al. (2025); Kestin et al. (2025); De Simone et al. (2025) | [ACOTADO], un solo ensayo grande publicado con evaluación sin acceso | 12 |
| Lo que enseña más se siente peor y eso empuja al abandono | Deslauriers et al. (2019); Kirk-Johnson et al. (2019); David et al. (2024b) | [SÓLIDO] el vínculo esfuerzo → juicio; [ACOTADO] juicio → elección | 5, 9, epílogo |

### Datos que refutarían la tesis
1. Réplicas independientes y preregistradas de Kardas y O'Brien (2018) en las que la exposición repetida a una demostración suba el desempeño sin ayuda en la misma medida que la confianza [B·B1; G·t9].
2. Estudios que comparen recursos pulidos con recursos que muestran tropiezos y encuentren la misma calibración de la confianza. Hoy esa pieza está en [ACOTADO]: Carpenter et al. (2013) y Deslauriers et al. (2019) [B·B14, B15].
3. Meta-análisis de aula en los que recuperar, espaciar o intercalar no superen a releer o practicar en bloque en pruebas demoradas sin ayuda. Hoy los efectos de aula van de g = 0,20 a g = 0,40 [G·t1–t3].
4. Ensayos con IA generativa en los que el acceso libre durante la práctica deje intacto el desempeño posterior sin la herramienta. Hoy el patrón de daño está en [ACOTADO], con un solo ensayo grande publicado (Bastani et al., 2025) [F·F3.1].
5. (D) Estudios en los que la confianza declarada después de un intento sin ayuda prediga el desempeño demorado igual o peor que la confianza declarada después de un recurso pulido. Si eso pasa, cae la aplicación central del libro, que es mover el momento del juicio al final del intento [B·B1, Exp. 6; B·B18; HIPÓTESIS como protocolo].

---

## 2. Ángulo diferencial frente a las obras de referencia

Hallazgo central del dossier H: cada familia de obras cubre una o dos de las tres preguntas del libro (mecanismo, asimetría, transferencia), y entre las relevadas falta la que las articule alrededor del fenómeno concreto de mirar cómo se hace algo y salir con más confianza que destreza [H·§1, §4.2].

| Obra | Qué cubre según el dossier H | Qué le falta, con la evidencia del dossier H | Respuesta de este libro |
|---|---|---|---|
| *Make It Stick* (Brown, Roediger y McDaniel, 2014; *Apréndetelo*, Paidós, 2018) [H·2.1] | Mecanismo alto: ilusión de fluidez, recuperación, espaciado, intercalado | Video tutorial, IA generativa (el libro es de 2014), diseño del paso de la ayuda a la autonomía en secundaria, oficio manual. Asimetría media: explica por qué lo fácil engaña y deja sin analizar el ecosistema de recursos pulidos | Parte II entera (el lado de la oferta). Parte III contada desde el tutorial y con tamaños de aula (Ruitenburg et al., 2026), heterogeneidad del intercalado (Brunmair y Richter, 2019), la crítica de Gereau et al. (2026) y la transferencia que puede ser nula tras corregir sesgo (Pan y Rickard, 2018). Caps. 10 a 12 para el retiro de la ayuda |
| *¿Cómo aprendemos?* (Dehaene, 2018; Siglo XXI, 2019) [H·2.2] | Mecanismo alto en lo neurocognitivo: cuatro pilares | Transferencia baja. Omite la confianza subjetiva como variable, los recursos audiovisuales, la IA generativa (compara el cerebro con el aprendizaje automático previo a los grandes modelos de lenguaje) y el oficio. Hereda la crítica de Bowers (2016) a la neuroeducación | La psicología cognitiva como base y la neurociencia como ilustración marcada (cap. 2). La confianza como variable medida (hilo de calibración en caps. 1, 3, 7, 9, 12 y epílogo). IA de 2023 a 2026 (caps. 6 y 12) |
| *Peak* (Ericsson y Pool, 2016; *Número uno*, Conecta, 2017) [H·2.3] | Mecanismo alto (representaciones mentales); transferencia alta y escéptica | Ilusión de confianza al observar, autoformación con video e IA, aula de secundaria. Su tesis recibió críticas con números: la práctica deliberada explica de menos de 1 % a 26 % de la varianza según el dominio (Macnamara et al., 2014), y la réplica del estudio de violinistas no reprodujo el hallazgo central (Macnamara y Maitra, 2019) | Subcap. 11.6 incorpora la crítica con sus cifras. Caps. 1, 4 y 5 cubren la observación. La escena de apertura de *Peak* (los dígitos de Faloon) queda reducida a una nota |
| *Why Don't Students Like School?* (Willingham, 2009 y 2021; Graó, 2011) [H·2.4] | Mecanismo alto (memoria de trabajo, conocimiento previo); transferencia alta | Habilidades motoras, adultos autodidactas, IA generativa | Tres terrenos en cada capítulo; el motor es el terreno con evidencia directa de la ilusión (caps. 1, 2 y 9) |
| *How We Learn* (Carey, 2014; *Aprender a aprender*, Urano) [H·2.5] | Mecanismo medio (teoría del desuso de Bjork), ilusión de fluidez; estilo periodístico | Transferencia baja; omite docentes, oficios e IA | Pulso narrativo comparable, con aplicación separada para docentes y formadores en cada capítulo |
| *The Knowledge Illusion* (Sloman y Fernbach, 2017; la edición de Taurus no aparece en la verificación V4, así que se cita el título en inglés) [H·2.6; V4] | Mecanismo alto para el conocimiento explicativo; ilusión de profundidad explicativa | Sus propias fuentes muestran que la ilusión es mucho más débil para procedimientos (Rozenblit y Keil, 2002) y que no apareció con procedimientos en chicos de 2.º y 4.º grado (Mills y Keil, 2004): el tutorial, que es procedimental, queda fuera de su marco. Su estudio emblemático sobre actitudes falló en tres réplicas preregistradas (Crawford y Ruscio, 2021) y se invirtió con 5.139 personas de Hong Kong (Walker et al., 2024) | Subcap. 3.4 (reforzado con P): dos ilusiones emparentadas con claves distintas. Subcap. 3.5: las réplicas fallidas como límite de las propias recomendaciones del libro |
| *Get Better at Anything* (Young, 2024; sin edición en español localizada [VERIFICAR]) [H·2.7] | La obra más cercana por estructura: "ver, hacer, retroalimentación"; "el conocimiento se vuelve invisible"; el rechazo de la metáfora de la mente como músculo | Omisiones probables: el desajuste entre confianza y destreza como eje, el análisis de por qué los recursos más pulidos amplifican la ilusión, la traducción al aula de secundaria y un tratamiento sistemático de la IA [VERIFICAR con lectura completa, incluida una posible cita de Kardas y O'Brien] | Young prescribe cómo mejorar; este libro se ocupa de una pregunta previa, por qué juzgamos mal cuánto mejoramos, y de cómo se diseña contra ese error [H·§4.3]. Se lo cita y se lo discute en los caps. 4 y 11 |

**Mercado en español** [H·§3]. Ruiz Martín (*¿Cómo aprendemos?*, Graó, 2020) ofrece un manual temático para docentes; Furman (*Enseñar distinto*, Siglo XXI, 2021) es el título más cercano al público docente rioplatense; Sigman y Bilinkis (*Artificial*, Debate, 2023) tratan la IA de forma reflexiva y general, sin foco en el aprendizaje de destrezas. El relevamiento del dossier H no encontró un libro en voz rioplatense que una la filosofía del saber hacer (Ryle, Polanyi), la ciencia cognitiva, el oficio y la IA para docentes y autodidactas [H·§4.2, HIPÓTESIS sujeta al relevamiento pendiente de 2024 a 2026]. Las obras de oficio (Sennett, Crawford, Polanyi) circulan en estantes de ensayo separados de los de educación; unir los dos estantes es parte del ángulo [H·§3.3].

**Cinco rasgos diferenciales concretos.**
1. **Hilo fenoménico.** Un fenómeno cotidiano y verificable, el tutorial que deja confianza sin destreza, ordena los doce capítulos.
2. **La asimetría como regla de diseño (P).** Cuanto más pulido, experto e inmediato el recurso, más fricción necesita agregada a propósito [H·§4.3]. La Parte II la arma pieza por pieza y el subcap. 6.6 la formula como regla con su nivel de evidencia.
3. **Protocolo de rigor visible y repartido.** Cada capítulo cierra con cuatro líneas: estado de replicación y tamaño de efecto, frontera, tres terrenos y costo motivacional. Las réplicas fallidas forman parte del relato [H·§10.4].
4. **La confianza como variable medida (D).** El lector hace en la introducción una prueba de calibración (predecir, intentar, comparar) que vuelve en cinco capítulos y se cierra en el epílogo con un tablero de lo que queda.
5. **La IA como el caso más reciente de una asimetría vieja** (Postman, buscador, video), con las herramientas concretas en recuadros fechados para resistir la obsolescencia [H·§10.5].

---

## 3. Arco estructural

El recorrido cambia la pregunta que se hace el lector en cada parte: de "¿qué me pasa cuando miro?" a "¿qué me hacen los recursos?", luego a "¿qué fricción necesito?" y por último a "¿cómo se arma una secuencia que me deje hacerlo solo?".

### Parte I. Sentirse capaz (caps. 1 a 3; unas 17.400 palabras)
- **De dónde parte el lector.** "Vi el tutorial, lo entendí y no me sale: me falta talento o disciplina."
- **Qué descubre.** La ilusión se puede medir (cap. 1); tiene una anatomía, la distancia entre saber qué y saber cómo (cap. 2); y se fabrica con claves de fluidez que la mente usa para estimar su propio dominio (cap. 3).
- **Cómo sale.** Con una explicación del fracaso que reemplaza la falta de talento por un error de medición: la sensación de "ya lo sé" mide la explicación recibida.

### Parte II. La fábrica de fluidez (caps. 4 a 6; unas 17.400 palabras)
- **De dónde parte el lector.** "Si el problema es mío, necesito mejores explicaciones."
- **Qué descubre.** Las mejores explicaciones traen más ilusión: el experto comprime y omite decisiones (cap. 4); la entrega pulida convence más sin enseñar más (cap. 5); el ecosistema ordena las explicaciones por minutos retenidos y entrega respuestas en un segundo (cap. 6).
- **Cómo sale.** Con la regla de la asimetría: el recurso más atractivo es el que más fricción necesita que alguien le agregue.

### Parte III. La fricción que enseña (caps. 7 a 9; unas 17.400 palabras)
- **De dónde parte el lector.** "Entonces tengo que devolver la dificultad que el recurso me sacó. ¿Cuál?"
- **Qué descubre.** Tres fricciones con evidencia: recuperar y espaciar (cap. 7), intentar y equivocarse antes de la explicación (cap. 8), mezclar y variar (cap. 9). Las tres se sienten peor y el capítulo 9 explica por qué esa sensación empuja al abandono y qué ayuda a seguir.
- **Cómo sale.** Con una regla y una duda. La regla: una dificultad es deseable cuando el aprendiz puede responderle con el procesamiento que la tarea final va a pedir y puede corregir el error antes de que se fije. La duda: ¿y si todavía no tiene con qué responder?

### Parte IV. Del andamio a la autonomía (caps. 10 a 12; unas 17.400 palabras)
- **De dónde parte el lector.** "La fricción sirve si tengo base. ¿Cómo llego a tenerla sin quedarme pegado a la ayuda?"
- **Qué descubre.** El ejemplo resuelto protege al novato y estorba al avanzado (cap. 10); retirar el apoyo de a un paso y según el desempeño es la operación central, con una réplica fallida que obliga a la modestia (cap. 11); la IA es un andamio que nunca se retira por su cuenta, y su efecto depende de si sustituye o provoca la actividad del aprendiz (cap. 12).
- **Cómo sale.** Con una secuencia completa, en dos versiones (aprendiz autónomo y docente), y con la pregunta motivacional que el epílogo retoma: qué hace que alguien se quede en la parte de la secuencia que se siente peor.

### Cadena de preguntas abiertas
Cada capítulo cierra con el límite de su propio hallazgo, y ese límite es la pregunta del capítulo siguiente: la ilusión se mide (1) → ¿qué clase de saber falta? (2) → ¿de dónde sale la sensación? (3) → ¿quién la produce? (4) → ¿la forma de presentar agrega ilusión? (5) → ¿qué pasa a escala de ecosistema? (6) → ¿qué fricción devolver? (7) → ¿y si el intento sale mal? (8) → ¿y el orden de la práctica? (9) → ¿y si el aprendiz no tiene base? (10) → ¿cómo se retira la ayuda? (11) → ¿y la ayuda que nunca se retira? (12) → ¿qué hace que alguien se quede? (epílogo).

### Hilos transversales
- **Hilo de calibración (D).** Introducción (registro inicial: predecir de 0 a 10, intentar sin ayuda, anotar el resultado) → cap. 1 (los pinos en la mano: juzgar después de tocar la herramienta) → cap. 3 (juicio diferido) → cap. 7 (predicción frente a recuerdo a la semana) → cap. 9 (la sensación de la sesión frente a la prueba demorada) → cap. 12 (prueba de apagón) → epílogo (el mismo registro repetido y el tablero de lo que queda). Como protocolo es [HIPÓTESIS] armada con [B·§7] y [G·§7.1], y así se presenta.
- **Eje IA y aula.** Recuadro fijo al cierre de cada capítulo: qué cambia con las respuestas instantáneas, una pregunta concreta para hacerle al asistente o plantear en clase (D) y una traducción a una clase de secundaria.
- **Tensión motivacional repartida.** El punto 4 del protocolo tiene evidencia propia en los caps. 1, 5, 7, 8, 9, 11 y 12 y en el epílogo (ver tabla de cobertura).

---

## 4. Mapa conceptual

### Conceptos, sede y retornos

| Concepto | Se presenta en | Depende de | Se retoma en |
|---|---|---|---|
| Ilusión de destreza por observación | 1 | — | 3, 5, 10, 12, epílogo |
| Qué pasos frente a cómo se sienten (Exp. 5 de Kardas) | 1 | — | 2, 3.4, 4, 12 |
| Contacto mínimo con la herramienta (Exp. 6) | 1 | Ilusión por observación | 5, 9, epílogo |
| Saber qué y saber cómo (Ryle, intelectualismo, instructor de esquí) | 2 | Exp. 5 | 4, 11, epílogo |
| Disociación de sistemas de memoria (H.M., Squire) | 2 | Saber qué y saber cómo | 8 (aprendizaje sin errores) |
| Frontera porosa entre sistemas | 2 | Disociación | 9, 11 |
| Proceduralización (Fitts, Anderson) | 2 | Saber qué y saber cómo | 4, 10, 11 |
| Especificidad de uso y saber atado al formato | 2 | Proceduralización | 7, 9, 11 |
| Juicio de aprendizaje por claves (Koriat) | 3 | — | 5, 7, 9, 12 |
| Fluidez como clave | 3 | Juicio por claves | 5, 6, 7, 9 |
| Sesgo de previsión (la respuesta a la vista) | 3 | Juicio por claves | 4 (Kelley y Jacoby), 8, 12 |
| Sesgo de estabilidad | 3 | Juicio por claves | 7 |
| Ilusión de profundidad explicativa y su debilidad con procedimientos | 3 | Juicio por claves | 4 (Fisher y Keil, 2016), 11 |
| Juicio diferido | 3 | Juicio por claves | 7, 12, epílogo |
| Disfluencia que no enseña (letra difícil, Sans Forgetica) | 3 | Fluidez como clave | 9 (regla de McDaniel y Butler) |
| Compresión experta (chunking, plantillas) | 4 | Proceduralización | 10, 11 |
| Maldición del conocimiento | 4 | Compresión experta | 5, 11 |
| Ceguera experta en la enseñanza | 4 | Maldición del conocimiento | 11 |
| Omisión de decisiones y análisis cognitivo de tareas | 4 | Automatización | 11 |
| Fluidez del instructor | 5 | Fluidez como clave | 6, 12 |
| Sentir que se aprende frente a aprender (Deslauriers) | 5 | Fluidez del instructor | 7, 9, epílogo |
| Observación útil (observar y practicar, modelos que se equivocan) | 5 | Ilusión por observación | 8 (Hartmann), 11 |
| Economía de la atención y optimización por retención | 6 | — | 12 |
| Inflación de la autoevaluación por búsqueda | 6 | Fluidez como clave | 12 |
| Descarga cognitiva adaptativa frente a dañina | 6 | Inflación por búsqueda | 12 |
| Regla de la asimetría | 6 | Caps. 4, 5 y 6 | 7 a 12 |
| Desempeño frente a aprendizaje (Bjork) | 7 | Juicio por claves | 8, 9, 10, 12 |
| Práctica de recuperación | 7 | Desempeño frente a aprendizaje | 8, 9, 12, epílogo |
| Espaciado | 7 | Desempeño frente a aprendizaje | 9, 11 |
| Error previo, preguntas previas, hipercorrección | 8 | Recuperación | 10, 12 |
| Retroalimentación sobre la tarea | 8 | Error previo | 9, 11, 12 |
| Fracaso productivo | 8 | Error previo | 10 |
| Aprendizaje sin errores y su frontera | 8 | Disociación de sistemas | 11 |
| Confusión pertinente | 8 | Fracaso productivo | 9 |
| Intercalado y contraste discriminativo | 9 | Recuperación | 11 |
| Práctica variable e interferencia contextual | 9 | Frontera porosa | 11 |
| El esfuerzo leído como mala señal | 9 | Desempeño frente a aprendizaje; Deslauriers | 12, epílogo |
| Regla de la dificultad deseable | 9 | Caps. 3, 7, 8 y 9 | 10, 12 |
| Carga cognitiva y ejemplo resuelto | 10 | Proceduralización; regla de la dificultad deseable | 11, 12 |
| Reversión por pericia | 10 | Carga cognitiva | 11, 12 |
| Tutorial como ejemplo resuelto degradado | 10 | Ejemplo resuelto | 11, epílogo |
| Andamiaje, contingencia y desvanecimiento | 11 | Reversión por pericia | 12 |
| Instrucciones de experto frente a principiante (Hinds et al., 2001) | 11 | Maldición del conocimiento | 12 |
| Práctica deliberada y su crítica | 11 | Compresión experta | epílogo |
| Sustituir o complementar con IA | 12 | Descarga cognitiva; ejemplo resuelto; andamiaje | epílogo |
| Desespecialización por automatización | 12 | Proceduralización | epílogo |
| Contexto, pertenencia y mentalidad a escala | epílogo | El esfuerzo como señal | — |

### Tres cadenas de dependencia que el libro respeta
1. **Cadena del juicio.** Ilusión por observación (1) → claves de fluidez (3) → fluidez del instructor (5) → inflación por búsqueda (6) → desempeño frente a aprendizaje (7) → esfuerzo como mala señal (9) → calibración en el uso de IA (12).
2. **Cadena del saber hacer.** Saber qué y saber cómo (2) → proceduralización (2) → compresión experta (4) → carga cognitiva (10) → reversión por pericia (10) → retiro del andamio (11) → desespecialización (12).
3. **Cadena de la fricción.** Regla de la asimetría (6) → recuperación (7) → error previo y retroalimentación (8) → intercalado y regla de la dificultad deseable (9) → umbral del ejemplo resuelto (10) → desvanecimiento (11) → tutor que retiene la respuesta (12).

---

## 5. Índice

Extensión: introducción, unas 3.500 palabras; cada capítulo, unas 5.800; epílogo, unas 2.200. Total aproximado: 75.300.

Todos los capítulos llevan, además de los siete campos de la especificación, dos recuadros fijos al cierre:
- **Eje IA y aula:** qué cambia con las respuestas instantáneas, una pregunta concreta (D) y una traducción a una clase de secundaria.
- **Protocolo de rigor en el capítulo:** (1) estado de replicación y tamaño de efecto; (2) condiciones de frontera; (3) tres terrenos (D): motor, resolución estructurada, comprensión compleja en humanidades, cada uno con un ejemplo de autodidacta; (4) tensión motivacional.

El campo de aplicación nombra la decisión que cambia y su forma (D): binaria, de orden, de umbral, de condición o de persistencia.

---

### Introducción. El purgatorio de los tutoriales

**Subcapítulos**
- I.1 Treinta pestañas abiertas
- I.2 La abundancia y la pared
- I.3 Tres preguntas
- I.4 Cómo se lee la evidencia en este libro
- I.5 Dos lectores, un recorrido
- I.6 Lo que este libro deja afuera

**Pregunta central.** ¿Por qué, con más explicaciones claras y bien editadas que en cualquier época anterior, el paso de entender a hacer sigue costando lo mismo?

**Escena de apertura.** Las voces en primera persona del "purgatorio de los tutoriales": la entrada de Daniel Chae en freeCodeCamp sobre cómo salió de ese purgatorio y el hilo "Getting out of tutorial hell" del foro de freeCodeCamp, con su eco en docentes de guitarra y piano (JustinGuitar, Soundfly) que describen el mismo patrón: sobrecarga de cursos, comparación con intérpretes pulidos y bloqueo al construir algo desde cero [D·f36; D·§6.8]. Estado: [CONFIRMADO: existencia y uso del término]; [VERIFICAR: citas textuales antes de usarlas]. El origen del término no está rastreado y las fuentes musicales tienen interés comercial en el problema; el texto lo dice.

**Núcleo conceptual y evidencia.**
- La premisa: abundancia de explicaciones y la misma pared al pasar a la ejecución autónoma, en programación, música, oficios, idiomas y estudio universitario.
- Las tres piezas que el libro va a probar: la confianza crece con la exposición (Kardas y O'Brien, 2018) [B·B1]; los recursos más pulidos y rápidos la inflan más (Carpenter et al., 2013; Fisher et al., 2015) [B·B14; F·F2.4]; el aprendizaje duradero responde a una fricción calibrada (Bjork) [E·f1].
- (P) El eje de IA se anuncia con el diseño del ensayo de Turquía, sin cifras: estudiantes secundarios que practican matemática con un asistente sin salvaguardas, con un tutor que retiene la respuesta o sin IA, y después rinden un examen sin pantallas. Las cifras quedan para el cap. 12 [F·F3.1].
- "Tutorial hell" como jerga de programadores; su conexión con la investigación es interpretativa [D·§8, HIPÓTESIS].

**Matiz o contrapunto.** El libro avisa desde el comienzo que su estudio ancla viene de un solo laboratorio [ACOTADO] y que la tesis se apoya en la convergencia de varias líneas [H·§4.3, §10.4]. Avisa también que mirar tutoriales enseña cuando se combina con práctica [B·B20; G·§8], para que el lector no salga con la consigna "los tutoriales no sirven".

**Aplicación o transferencia.** Decisión que cambia, de orden: juzgar después de intentar.
- (D) Registro de calibración inicial: el lector elige algo que vio explicar en la última semana, anota de 0 a 10 cuánto podría hacerlo sin ayuda, lo intenta sin mirar y anota el resultado. El epílogo vuelve sobre ese registro [B·§7; G·§7.1; HIPÓTESIS como protocolo].
- I.4, contrato de lectura (P): las marcas de solidez explicadas en lenguaje llano y la escala esperable antes de leer cualquier capítulo. En aulas de primaria y secundaria, recuperación g = 0,37, espaciado g = 0,20 e intercalado g = 0,40 (Ruitenburg et al., 2026); en el meta-análisis de aula de Yang et al. (2021), 222 estudios con otros criterios de inclusión, recuperación g ≈ 0,50 [V3; G·§3.9]; el video que complementa la enseñanza rinde g = 0,80 y el que la reemplaza, g = 0,28 (Noetel et al., 2021) [G·t1–t3; F·F1.10]. La lección: un efecto real de aula mueve promedios en décimas de desvío, sin transformar a un estudiante en otro.
- I.5 presenta el formato aplicado: una sección para el aprendiz autónomo y otra para docentes y formadores, cada una dividida en evidencia y extrapolación.
- I.6 (D): lo que el libro deja afuera: las recetas para aprender en pocos días, la postura contra las pantallas y la neurociencia como fuente de prescripciones para el aula (Bowers, 2016) [H·2.2].

**Puente.** Para saber si la sensación de "ya lo entendí" engaña, hace falta medirla. Dos investigadores de la escuela de negocios de la Universidad de Chicago lo hicieron con un paso de baile.

---

## PARTE I. SENTIRSE CAPAZ

### Capítulo 1. Veinte veces el mismo moonwalk

**Subcapítulos**
- 1.1 Veinte veces el mismo paso
- 1.2 El mantel, los dardos y el espejo
- 1.3 Lo que el ojo registra y el cuerpo no
- 1.4 Los pinos en la mano
- 1.5 Tres minutos de cabina
- 1.6 Lo que el experimento deja afuera

**Pregunta central.** ¿Mirar una y otra vez a alguien hacer algo cambia lo que podemos hacer o lo que creemos poder hacer?

**Escena de apertura.** Participantes que ven a un experto hacer el moonwalk una vez o veinte veces intentan el paso frente a una cámara, y unos jueces miran las filmaciones: quienes vieron veinte veces se sentían más preparados y bailaron igual (Kardas y O'Brien, 2018, Exp. 3) [B·§6.1; B·B1]. Estado: [CONFIRMADO por el investigador: patrón de resultado, filmación y jueces]; [VERIFICAR: N, composición de la muestra (las fuentes se contradicen) y lugar físico]. Regla de escritura: narrar diseño y resultado y omitir el lugar hasta resolverlo.

**Núcleo conceptual y evidencia.**
- Kardas y O'Brien (2018), *Psychological Science, 29*(4), 521–536: seis experimentos, N total = 2.225, autores de la Booth School of Business; preregistrados los Exps. 1, 3, 4 y 6 [B·B1; V2, CONFIRMADO]. Exp. 1: el truco del mantel, elegido porque no se puede practicar durante el estudio; la confianza sube con cada visionado (N = 1.003, confirmado por nota de prensa) [VERIFICAR: grilla de exposiciones y si leer instrucciones o imaginar la ejecución quedaron sin efecto]. Exp. 2: dardos, 193 participantes; quienes vieron veinte veces predijeron más puntaje y rindieron igual. Exp. 4: juego en línea de trazado en espejo [VERIFICAR: N].
- Exp. 5, el mecanismo: mirar mucho permite registrar qué pasos seguir y deja sin información sobre cómo se sienten esos pasos al darlos [B·B1, CONFIRMADO: formulación del resumen]. Falta la información propioceptiva y de esfuerzo: peso, resistencia, sincronía, cuánto cuesta corregir.
- Exp. 6: tener los pinos de malabares un momento en la mano, sin intentar el malabar, atenúa la ilusión [B·B1, CONFIRMADO: resumen; VERIFICAR: N y números].
- Jordan et al. (2022), *Royal Society Open Science, 9*(3): un video de unos tres minutos de un piloto aterrizando, sin información útil para la tarea, sube la confianza de personas sin experiencia en poder aterrizar un avión; el mecanismo propuesto es que el video facilita imaginar el escenario [B·B2, ACOTADO]. Extensión conceptual de otro laboratorio.
- Puente neural prudente: la resonancia motora al mirar depende del repertorio propio (Calvo-Merino et al., 2005) [B·B21, ACOTADO; el puente con el Exp. 5 es HIPÓTESIS].

**Matiz, límite o contrapunto.**
- Sin réplica directa independiente localizada; la serie funciona como réplica interna [B·B1; G·F17]. El texto usa "encontraron" o "mostraron" y evita "demostrado" [B·§3.8].
- Las tareas son destrezas motoras breves y novedosas; la comparación es de 1 contra 20 visionados del mismo clip; la predicción se mide justo antes de intentar. Queda abierto qué pasa con veinte clips distintos, con tutoriales largos y comentados o con modelos que muestran errores [B·B1].
- Distorsiones que el capítulo desarma: "ver tutoriales no sirve" y "2.225 personas vieron un video veinte veces" [B·§8; G·§8].
- La cifra de Jordan et al. que circula ("un 30 % más confiados") queda fuera del texto hasta saber si es relativa o en puntos [B·B2].

**Aplicación o transferencia.** Decisión que cambia, de orden: el momento de juzgar cuánto se aprendió pasa del final del video al final del primer intento con la herramienta en la mano.
- Aprendiz autónomo. Evidencia: un contacto mínimo con la herramienta recalibra la confianza (Exp. 6). Extrapolación [HIPÓTESIS]: limitar el tutorial a una o dos vistas, intentar y volver al video buscando lo que salió mal; con la guitarra, el código o la garlopa, tocar la herramienta antes de dar por entendido el paso [B·§7].
- Docente y formador. Evidencia: los dossiers no registran estudios de este efecto en aulas. Extrapolación [HIPÓTESIS]: después de cada demostración, dos minutos de intento sin ayuda con la predicción anotada antes; mostrar la brecha entre predicción y resultado como dato de la clase; en talleres de oficio, entregar la herramienta antes de la demostración [B·§7].
- Registro de calibración (D), primer retorno: el lector repite su registro de la introducción con una variante, tocar la herramienta antes de predecir.

**Eje IA y aula.** Una explicación generada por IA es una demostración sin cuerpo: entrega los pasos y omite cómo se sienten. Pregunta (D): "¿qué parte de esto no puedo saber hasta intentarlo?". Traducción a secundaria [HIPÓTESIS]: antes de usar el asistente en una práctica, cada estudiante anota cuánto cree que va a lograr sin él; al final de la semana compara esa cifra con un ejercicio resuelto sin asistente.

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: [ACOTADO]. Seis experimentos de un equipo, cuatro preregistrados; tamaños de efecto por experimento sin cotejar; extensión conceptual de otro laboratorio [G·t9; V2].
2. Frontera: la ilusión crece con la repetición del mismo modelo sin práctica y cede con contacto físico mínimo, con experiencia previa en la tarea y cuando hay que producir una explicación [B·§4].
3. Tres terrenos: motor, evidencia directa (baile, dardos, malabares). Resolución estructurada: en programación falta evidencia directa sobre tutoriales [B·§5, VERIFICAR con búsqueda específica]. Humanidades e idiomas: la tesis de Jordan menciona una extensión con un clip en danés [B·B2, VERIFICAR si entró al artículo].
4. Tensión motivacional: la confianza inflada se siente bien y el primer contacto con la herramienta la desinfla. El primer paso para aprender se parece a perder algo; el cap. 9 vuelve sobre ese costo con su mecanismo.

**Puente.** El Exp. 5 separa saber qué pasos seguir de poder darlos. Esa separación tiene un nombre en la filosofía de los años cuarenta y un paciente famoso en la neuropsicología de los cincuenta.

---

### Capítulo 2. La estrella en el espejo

**Subcapítulos**
- 2.1 Hartford, 1953
- 2.2 Mejorar sin recordar haber practicado
- 2.3 Ryle, el intelectualismo y el instructor de esquí
- 2.4 Una frontera porosa
- 2.5 Del instructivo a la mano
- 2.6 El negativo del espectador

**Pregunta central.** ¿Qué clase de saber deja la observación y qué clase de saber exige la ejecución?

**Escena de apertura.** Brenda Milner le pide a Henry Molaison, durante tres días, que trace una estrella mirando solo su reflejo; cada sesión él asegura no conocer la tarea y cada sesión la hace mejor [A·§6.2; A·B2]. Estado: [CONFIRMADO: tres días, 30 ensayos y mejora sin recuerdo, por fuentes secundarias; Milner (1962) es un capítulo de *Physiologie de l'hippocampe*, CNRS, según V1]; [VERIFICAR: lugar y año de las sesiones (la escena no se ubica en Montreal sin fuente) y la frase atribuida a H.M.]. El subcap. 2.1 retrocede a la operación de 1953 en Hartford, con Henry de 27 años [A·§6.1, CONFIRMADO: año, edad y carácter experimental; VERIFICAR: fecha exacta y origen de la epilepsia].

**Núcleo conceptual y evidencia.**
- Neuropsicología clásica: Scoville y Milner (1957); Milner (1962); Corkin (1968); retención durante un año (Gabrieli et al., 1993); la lectura en espejo de Cohen y Squire (1980), que toma el vocabulario de Ryle para nombrar la disociación [A·B1–B4, C1].
- Filosofía: la "leyenda intelectualista" de Ryle (actuar con inteligencia no requiere consultar antes una proposición) [A·A1]; el intelectualismo de Stanley y Williamson (2001), *The Journal of Philosophy, 98*(8), con el instructor de esquí que sabe cómo se hace una pirueta que no puede hacer: un espejo del espectador con una diferencia, el instructor sabe que no puede [A·A2; A·§6.9, CONFIRMADO el artículo; VERIFICAR la formulación exacta del ejemplo]; Polanyi: sabemos más de lo que podemos decir [A·A3].
- Taxonomía y frontera porosa: memoria declarativa y no declarativa (Squire) [A·C2]; las ratas de Irvine guardan dos memorias del mismo laberinto y la repetición desplaza el control sin borrar lo anterior (Packard y McGaugh, 1996) [A·C4; A·§6.5, CONFIRMADO]; sistemas que compiten durante el entrenamiento (Poldrack et al., 2001) y cooperan con el sueño (Albouy et al.) [A·D1, D3]; modos de procesamiento (Henke, 2010) [A·D4].
- Saber atado al formato: E.P. aprende durante semanas cuál de ocho pares de objetos es el correcto sin poder decir por qué (Bayley, Frascino y Squire, 2005) [A·C5; A·§6.7, CONFIRMADO: aprendizaje sin conocimiento reportable; VERIFICAR: la caída al cambiar el formato].
- Proceduralización: las tres fases de Fitts (1964; difundidas por Fitts y Posner, 1967) y la compilación del conocimiento de Anderson (1982): pasar de instrucciones interpretadas paso a paso a ejecución compilada exige ejecutar [A·E1, E2]. Especificidad de uso: leer código resuelto entrena producciones de lectura y deja sin compilar las de escritura (Singley y Anderson, 1989) [A·§5.2, VERIFICAR].
- El negativo fotográfico: H.M. mejoraba sin saber que había practicado; el espectador siente que sabe sin haber mejorado [A·§1.6, HIPÓTESIS interpretativa].

**Matiz, límite o contrapunto.**
- La disociación es robusta en la clínica y discutida en su explicación: modelos de un solo sistema (Berry, Shanks y Henson, 2008 [VERIFICAR]) y la propuesta de Henke [A·§3.1]. Stanley y Krakauer (2013) leen a H.M. a favor del intelectualismo y Wallis (2008), en contra [A·§3.4].
- La frontera entre sistemas depende de la estructura de la tarea más que de que su contenido sea "motor" o "intelectual" [A·§1.4].
- La proceduralización tiene recorridos inversos: en oficios y música es frecuente hacer primero y poner en palabras después (Willingham, 1998; Sun et al., 2001) [A·§3.5].
- El saber explícito puede estorbar: la estrategia correcta para compensar una rotación visual se arruina sola porque otra parte del sistema motor sigue aprendiendo por su cuenta (Mazzoni y Krakauer, 2006) [A·§6.6, VERIFICAR]; escena secundaria.
- Distorsiones que el capítulo desarma: a H.M. le quedó tejido hipocampal; aprendía tareas motoras por debajo de los controles en dos de tres tareas; fue uno de varios pacientes; la "memoria muscular"; las neuronas espejo como explicación del aprendizaje por imitación (Cook et al., 2014); "el sueño consolida lo motor" como receta (Pan y Rickard, 2015, según V1) [A·§8; A·G1–G3, H4; V1].
- Los gatitos del carrusel (Held y Hein, 1963) quedan como mención breve [H·§8.6, VERIFICAR todo]; probablemente los usa Dehaene, por eso no abren capítulo.

**Aplicación o transferencia.** Decisión que cambia, de condición: el progreso se da por bueno solo si aparece en ejecución sin apoyo y en un formato distinto del practicado.
- Aprendiz autónomo. Evidencia: la sensación de recordar y la habilidad se disocian en las dos direcciones; H.M. mejoraba sin recordar, y pacientes con Parkinson recordaban el episodio sin haber aprendido (Knowlton et al., 1996) [A·§7.1]. Extrapolación [HIPÓTESIS]: cambiar el formato al evaluarse (otra tonalidad, otro conjunto de datos, otra pieza, otro texto en el idioma que se estudia) para detectar saber atado al formato; hacer pausas breves dentro de la práctica sin prometer que "el cerebro consolida" en ellas, porque el mecanismo está discutido (Gupta y Rickard, 2022) [A·H2, VERIFICAR].
- Docente y formador. Evidencia de laboratorio: aprender con retroalimentación propia y aprender observando pares correctos reclutan circuitos distintos (Poldrack et al., 2001; Shohamy et al., 2004 [VERIFICAR]); la distracción durante la práctica deja saber menos flexible (Foerde et al., 2006 [VERIFICAR]) [A·§7.2]. Extrapolación [HIPÓTESIS]: una instrucción explícita breve para la fase cognitiva, seguida de ejecución individual con corrección; evaluaciones que cambien el formato del ejercicio practicado; en oficios, listas de control que se retiran en forma gradual [A·§7.2, §7.3].

**Eje IA y aula.** La IA entrega "saber qué" impecable y a pedido. En los términos de Anderson, alimenta la etapa declarativa y deja intacto el cuello de botella de la compilación, que ocurre cuando el aprendiz recupera y ejecuta por su cuenta [A·§7.4, HIPÓTESIS]. Pregunta (D): "dame un problema del mismo tipo en otro formato, y la corrección recién cuando te mande mi intento". Traducción a secundaria: el asistente genera variantes de formato del ejercicio trabajado en clase y la corrección llega después del intento.

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: disociación clínica [SÓLIDO]; la lectura del espectador como negativo de H.M., [HIPÓTESIS]. Varias cifras del caso circulan distorsionadas (los 8 cm de la estimación quirúrgica frente a unos 5 cm en la resonancia; el número de pacientes de 1957) [A·§8]. La neurociencia funciona como ilustración, en línea con la crítica de Bowers [H·§5.3, §10.3].
2. Frontera: la disociación es nítida en tareas perceptivo-motoras con práctica repetida y retroalimentación inmediata y se desdibuja con secuencias largas de decisiones o aprendizaje en un solo ensayo; la distracción y el estrés desplazan el aprendizaje hacia formas menos flexibles [A·§4, VERIFICAR Foerde et al. y Schwabe y Wolf].
3. Tres terrenos: motor, evidencia directa (trazado en espejo, secuencias). Resolución estructurada: los amnésicos aprenden habilidades cognitivas complejas con mucha más dificultad que las motoras (Xu y Corkin, 2001; Glisky et al., 1986) [A·§5.2, VERIFICAR], y el "saber qué" es condición de entrada. Humanidades: la evidencia de sistemas de memoria es casi nula; rinde más el argumento de Ryle (interpretar una fuente o comparar posiciones es un saber cómo), y la trampa toma la forma de reconocer un argumento bien construido y confundirlo con poder construirlo [A·§5.3, HIPÓTESIS].
4. Tensión motivacional: el progreso procedimental puede ocurrir sin que el aprendiz lo registre y la sensación de saber puede aparecer sin progreso. Como la señal interna falla en las dos direcciones, el aprendiz necesita registros externos de su avance para no abandonar justo cuando mejora [HIPÓTESIS derivada de A·§7.1].

**Puente.** H.M. mejoraba sin saberlo. El espectador del tutorial siente que sabe sin haber mejorado. Si la sensación de saber no sale de la habilidad, ¿de dónde sale?

---

### Capítulo 3. La bicicleta que no anda

**Subcapítulos**
- 3.1 Bolonia, 2009: 376 bicicletas
- 3.2 El juicio de aprendizaje es una inferencia
- 3.3 La respuesta a la vista
- 3.4 Dos ilusiones emparentadas: explicar y ejecutar
- 3.5 Explicar baja la confianza
- 3.6 La letra difícil tampoco enseña

**Pregunta central.** ¿Con qué materiales arma la mente la sensación de "esto ya lo sé"?

**Escena de apertura.** En un bar de Bolonia, en 2009, Gianluca Gimini recuerda a un compañero de escuela al que la maestra le preguntó cómo funcionaba una bicicleta; empieza a pedir dibujos de bicicletas de memoria a personas de 3 a 88 años y siete años después los convierte en bicicletas imposibles con apariencia de fotografía (Velocipedia) [B·§6.3; B·B7, CONFIRMADO por el investigador: cobertura de Dezeen, 2016]. Contraparte experimental: en Liverpool, Rebecca Lawson pide a estudiantes que completen el dibujo de una bicicleta y más de un tercio hace pasar la cadena por las dos ruedas (Lawson, 2006, *Memory & Cognition, 34*[8]) [B·§6.4; V2, CONFIRMADO lo central; VERIFICAR: la relación entre autocalificación y errores, que no se narra hasta cotejarla]. Aclaración obligatoria en el texto: Velocipedia es un proyecto artístico; el estudio es el de Lawson [B·§8].

**Núcleo conceptual y evidencia.**
- El juicio de aprendizaje es una inferencia hecha a partir de claves, dentro de un marco de monitoreo y control (Koriat, 1997) [B·B9]; la fluidez es la clave dominante (Alter y Oppenheimer, 2009) [B·B11].
- Letra grande: sube las predicciones de memoria más que la memoria (Rhodes y Castel, 2008); parte del efecto viene de creencias (Mueller et al., 2014); meta-análisis de Chang y Brainerd (2022) [B·B12, VERIFICAR cifras].
- Sesgo de previsión: con la respuesta presente al juzgar, la confianza se infla (Koriat y Bjork, 2005) [B·B10]. Sesgo de estabilidad: subestimamos cuánto vamos a olvidar (Kornell y Bjork, 2009) [B·B13].
- Ilusión de profundidad explicativa: estudiantes de Yale califican cuánto entienden cómo funciona un cierre, escriben la explicación paso a paso y la calificación baja (Rozenblit y Keil, 2002, 12 estudios) [B·B3; B·§6.8, VERIFICAR qué artefactos se usaron]. El nivel de construcción abstracto la favorece (Alter et al., 2010) [B·B5].
- 3.4, dos ilusiones emparentadas (reforzado con P): la ilusión explicativa es mucho más débil para procedimientos (Rozenblit y Keil, 2002) y no apareció con procedimientos en chicos de 2.º y 4.º grado (Mills y Keil, 2004) [B·B4; H·2.6, CONFIRMADO]. La ilusión del tutorial viaja por otras claves: los pasos registrados (Kardas, Exp. 5) y la facilidad para imaginar la escena (Jordan et al., 2022) [HIPÓTESIS integradora]. El subcapítulo presenta las dos ilusiones lado a lado, con qué las infla y qué las corrige, y marca la diferencia con *The Knowledge Illusion*.
- Explicar como diagnóstico: la caída de la confianza al explicar se reprodujo en tres réplicas preregistradas (Crawford y Ruscio, 2021) y se extiende a otros fenómenos (Meyers et al., 2023) [B·B6; H·2.6]. El juicio diferido, hecho con solo la pista, gana precisión (Nelson y Dunlosky, 1991; meta-análisis de Rhodes y Tauber, 2011) [B·B18, VERIFICAR].
- 3.6, la disfluencia que no enseña (evidencia principal movida desde el cap. 9): si la facilidad engaña, ¿alcanza con volver difícil la lectura? Las tipografías difíciles de leer dieron efecto nulo en meta-análisis y réplicas (Diemand-Yauman et al., 2011; Xie, Zhou y Liu, 2018), y Sans Forgetica, lanzada en Melbourne en 2018, no mostró beneficio en estudios posteriores (Taylor et al., 2020; Geller et al., 2020) [B·B17; E·f33, f34; E·§6.8, VERIFICAR fechas, cobertura y equipos]. La dificultad perceptiva no obliga a recuperar ni a discriminar, y por eso no rinde.

**Matiz, límite o contrapunto.**
- ¿Fluidez o creencias? El efecto puede venir de la experiencia de facilidad o de teorías ingenuas del tipo "ver al experto enseña"; probablemente suman las dos [B·§3.1].
- La caída de la autocalificación al explicar puede indicar descubrimiento de ignorancia o un cambio en lo que la persona entiende por "un 7" [B·§3.2].
- Explicar corrige la confianza y deja intactas las actitudes: el efecto de moderación política falló en tres réplicas y se invirtió con 5.139 personas de Hong Kong (Walker et al., 2024) [B·B6; H·2.6]. El libro lo usa como advertencia sobre sus propias recomendaciones [H·§5.2].
- El efecto Dunning-Kruger queda fuera como explicación: buena parte del patrón surge de regresión a la media y de la forma de graficar [B·B16].

**Aplicación o transferencia.** Decisión que cambia, binaria: después de "lo entendí", escribir la explicación paso a paso antes de avanzar, en lugar de pasar al tema siguiente.
- Aprendiz autónomo. Evidencia: escribir cómo funciona algo, paso a paso, baja la confianza inflada (Rozenblit y Keil; Crawford y Ruscio) [B·§7]; esperar y juzgar con solo la pista mejora la precisión del juicio [B·B18]. Extrapolación [HIPÓTESIS]: desconfiar del "ahora lo entiendo" que deja una explicación fluida y del "ya lo tengo" con la respuesta a la vista.
- Docente y formador. Evidencia: explicar un mecanismo es una herramienta de diagnóstico barata [H·§11, SÓLIDO]; los trucos tipográficos no mejoran el aprendizaje [B·B17]. Extrapolación [HIPÓTESIS]: en ciencias sociales, pedir explicaciones mecanicistas ("contá paso a paso cómo una medida produce tal efecto") en lugar de opiniones (Fernbach et al., 2013, Exp. 2), sabiendo que el efecto sobre las posturas queda en duda [B·§5].
- Registro de calibración (D), segundo retorno: el lector juzga cuánto sabe de un tema al día siguiente, con solo el título a la vista, y compara con el juicio que hizo al terminar de leerlo.

**Eje IA y aula.** Una respuesta de IA que aparece junto a la pregunta reproduce la condición del sesgo de previsión: ver la solución genera la sensación de "lo hubiera resuelto" [B·§5, HIPÓTESIS]. Pregunta (D): "antes de explicarme, preguntame cómo creo que funciona". Traducción a secundaria: después de recibir una explicación del asistente, cerrar la ventana, reconstruirla por escrito y recién después compararla [B·§7].

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: ilusión de profundidad explicativa, efecto básico [SÓLIDO] (réplicas con N = 306, 405 y 343) y consecuencias actitudinales [ACOTADO]; el efecto de la letra sobre la memoria es pequeño y su efecto sobre las predicciones, mayor; disfluencia, nula en meta-análisis [G·t8; B·B17; B·§8].
2. Frontera: la ilusión se reduce al producir una explicación, al juzgar con retraso, al pensar en concreto, en expertos (los ciclistas casi no se equivocaron con la bicicleta) y con el objeto a la vista; crece con la respuesta presente, con el pensamiento abstracto y con mecanismos de partes visibles. Con práctica repetida puede pasar a subconfianza (Koriat et al., 2002 [VERIFICAR]) [B·§4].
3. Tres terrenos: motor, Kardas (cap. 1) y la bicicleta. Resolución estructurada: el sesgo de previsión al ver el código o la solución resuelta [B·§5]. Humanidades: la ilusión es más fuerte para explicaciones causales ("por qué cayó el Imperio", "cómo funciona la inflación") que para narraciones, y los juicios de comprensión de textos mejoran con resúmenes o palabras clave generados con retraso (Thiede et al., 2003 [VERIFICAR]) [B·§5]; para el estudiante universitario, la lectura subrayada genera la misma fluidez.
4. Tensión motivacional: explicar baja la confianza y eso molesta. El texto propone leer la caída como un diagnóstico útil, sin prometer que la persona la viva de ese modo.

**Puente.** Si la confianza se fabrica con fluidez, la pregunta se muda del aprendiz al recurso: ¿quién produce la fluidez y por qué las mejores explicaciones traen más? La respuesta empieza por la persona que aparece en la pantalla: el experto.

---

## PARTE II. LA FÁBRICA DE FLUIDEZ

### Capítulo 4. Lo que el experto ya no ve

**Subcapítulos**
- 4.1 Tres cirujanos frente a una cámara
- 4.2 Ráfagas de piezas
- 4.3 La canción que suena en una sola cabeza
- 4.4 El docente que apuesta por la ecuación
- 4.5 Automatizar es dejar de ver los pasos

**Pregunta central.** ¿Por qué la demostración del que más sabe llega con huecos que ni el experto ni el aprendiz registran?

**Escena de apertura.** Tres cirujanos enseñan frente a una cámara, en la University of Southern California en 2010, una cricotirotomía, el corte de urgencia en el cuello para abrir la vía aérea. Frente a la lista patrón faltan muchas decisiones; con preguntas guiadas, la cobertura sube de 44 % a 66 % (Sullivan et al., 2014, *Academic Medicine, 89*[5], 811–816) [C·§6.6; C·D5; V1, CONFIRMADO como referencia]. [VERIFICAR: cuentas internas (14/27 da 52 %; 31/46 da 67 %)]. Regla para el texto: usar el rango de los estudios de análisis cognitivo de tareas (de 34 % a 77 % de decisiones omitidas según el procedimiento; Yates et al., 2012) y nunca el "70 %" como ley [C·D5; C·§8].

**Núcleo conceptual y evidencia.**
- Percepción experta: los grandes maestros de De Groot no calculan más jugadas que los jugadores fuertes de club [C·A1; C·§6.1, VERIFICAR fechas, lugar y tiempos de reflexión]. Chase y Simon (1973): un maestro, un jugador clase A y un principiante rearman un tablero visto cinco segundos (los cinco segundos corresponden a la tarea de memoria, según V1), y el cronómetro revela que el maestro coloca las piezas en ráfagas con sentido ajedrecístico [C·A2; C·§6.2]; plantillas y memoria de trabajo de largo plazo [C·A5, A6].
- Maldición del conocimiento: el término nace en economía experimental (Camerer, Loewenstein y Weber, 1989) [C·B1]. Golpear canciones con los nudillos (Newton, 1990, tesis doctoral de Stanford): quien golpea predice la mitad de aciertos y el oyente reconoce alrededor de una canción de cada cuarenta [C·B2; C·§6.5, VERIFICAR cifras en la fuente primaria; presentarlo como tesis sin versión en revista, difundida por Heath y Heath]. El violín de Vicki (Birch y Bloom, 2007) y su réplica, con menos de la mitad del efecto original (Ryskin y Brown-Schmidt, 2014) [C·B3; C·§6.4].
- Ver la solución vuelve fácil el problema ajeno: quienes vieron la solución de un anagrama lo juzgan más fácil para otros (Kelley y Jacoby, 1996) [C·F1, VERIFICAR]; retoma el sesgo de previsión del cap. 3. La formación en un campo aumenta la sobreestimación de la propia capacidad de explicarlo (Fisher y Keil, 2016) [C·F2, VERIFICAR].
- Ceguera experta en la enseñanza: docentes que ubican la ecuación como más fácil que el enunciado verbal, con alumnos que rinden al revés (Nathan y Koedinger, 2000; Koedinger y Nathan, 2004) [C·C1–C3; C·§6.10, CONFIRMADO]. Quienes más saben de un teléfono celular fallan más al estimar cuánto tardará un novato con el manual (Hinds, 1999) [C·B4; C·§6.8, VERIFICAR minutos y perfil]. Ponerse en el lugar del alumno corrige poco, porque falta información diagnóstica (Tullis y Fraundorf, 2022) [C·B5].
- Automatización: las fases de Fitts retomadas del cap. 2 [C·D1]; golfistas que saben más sobre el putt en general y recuerdan peor el que acaban de pegar (Beilock y Carr, 2001) [C·D3; C·§6.7]; rutinas docentes que quedan fuera de la conciencia (Feldon, 2007) [C·D4]; Polanyi [C·D6].

**Matiz, límite o contrapunto.**
- Los diseños con más potencia estadística dan efectos menores de la maldición del conocimiento [C·§3.4].
- "Los novatos ven la superficie y los expertos la estructura" es una tendencia con mucha superposición (Chi et al., 1981 [ACOTADO]; Mason y Singh, 2011) [C·A7; C·§3.3].
- "Los expertos son malos docentes" es distorsión: instruyen con más abstracción, lo que perjudica la ejecución inmediata y favorece la transferencia (Hinds et al., 2001); el intercambio se desarrolla en el cap. 11 [C·§8].
- La pericia también fija soluciones conocidas: la mirada del jugador fuerte vuelve una y otra vez a la jugada que ya conoce (Bilalić, McLeod y Gobet, 2008) [C·F3; C·§6.11, VERIFICAR todo].
- Quienes tienen pericia intermedia predicen mejor el tiempo de los novatos (Hinds, 1999) [C·§4].
- El libro cita y discute la máxima de Young "el conocimiento se vuelve invisible con la experiencia" [H·2.7] y le suma la evidencia cuantitativa del análisis cognitivo de tareas.

**Aplicación o transferencia.** Decisión que cambia, de condición: para la estructura, el tutorial del experto; para los pasos, la explicación de alguien que aprendió hace poco; para el docente, sondear antes de explicar.
- Aprendiz autónomo. Evidencia: la explicación experta omite decisiones y el experto subestima la dificultad del novato [C·§7]. Extrapolación [HIPÓTESIS]: combinar el tutorial experto con el foro o el compañero que aprendió el año pasado; medir el progreso trasladando la tarea de Chase y Simon (mirar, tapar, rehacer); leer la fluidez de una demostración como señal de compresión experta.
- Docente y formador. Evidencia: la formación disciplinar avanzada se asocia con peores predicciones del orden de dificultad en álgebra (Nathan y Petrosino, 2003); la pericia endurece y empobrece el juicio sobre desempeños iniciales (Larson et al., 2017) [C·§4, §7]. Extrapolación [HIPÓTESIS]: sondeos breves antes de explicar; pensar en voz alta mostrando dudas y decisiones; preguntar a los alumnos del año anterior dónde se trabaron.

**Eje IA y aula.** La respuesta instantánea y pulida comparte rasgos con la explicación experta sin tropiezos: llega comprimida, con decisiones implícitas y sin datos sobre el estado de quien pregunta. Los dossiers no registran estudios que midan omisión de decisiones en explicaciones generadas por IA [C·§7, HIPÓTESIS; VERIFICAR en otra ronda]. Pregunta (D): "antes de explicarme, preguntame qué sé; y marcá cada punto en que podrías elegir otro camino". Traducción a secundaria: pedirle al asistente dos versiones de la misma explicación, una concreta de principiante y otra abstracta de experto, y discutir en clase qué decisiones aparecen en una y faltan en la otra [C·§7].

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: efecto de pericia en ajedrez con posiciones de partida [SÓLIDO]; con piezas al azar queda una ventaja residual (r̄ = .41 en 24 estudios; Sala y Gobet, 2017), y el estudio original tenía tres participantes. Maldición del conocimiento [ACOTADO]: el efecto de la réplica quedó por debajo de la mitad del original. Análisis cognitivo de tareas [ACOTADO], con 3 a 6 expertos por procedimiento [C·§8; G·t11].
2. Frontera: la ventaja experta desaparece al quitar el tablero o al espejar las posiciones; la maldición cede con datos (los mercados la reducen a la mitad) y resiste a la introspección; atender a los pasos daña a quien automatizó y ayuda a quien empieza [C·§4].
3. Tres terrenos: motor, en cirugía describir el "cómo" de las acciones fue raro (alrededor de 13 % de las veces), y lo mismo pasa con el profesor de guitarra que ya no piensa la digitación. Resolución estructurada: ceguera experta en álgebra; ventaja experta en programación con material desordenado (Sala y Gobet, 2017). Humanidades: los historiadores de Wineburg preguntan primero quién escribe el documento [C·F6, VERIFICAR; desarrollo en cap. 11], y la maldición probablemente tome la forma de marcos interpretativos que el experto da por obvios [C·§5, HIPÓTESIS].
4. Tensión motivacional: los testimonios de aprendices de música describen la comparación con intérpretes pulidos como fuente de desánimo [D·f36]; mostrar los huecos del experto normaliza la dificultad del novato [HIPÓTESIS].

**Puente.** El experto omite sin darse cuenta. Con el mismo contenido, la forma de presentarlo agrega otra capa: una exposición sin tropiezos convence más. ¿Esa pulidez cambia lo que se aprende o cuánto se cree haber aprendido?

---

### Capítulo 5. El orador sin tropiezos

**Subcapítulos**
- 5.1 Sesenta y cinco segundos sobre gatos calicó
- 5.2 La semana 12
- 5.3 Los cadetes y las encuestas
- 5.4 Las condiciones en que mirar enseña
- 5.5 El modelo que se equivoca

**Pregunta central.** ¿La fluidez con que se presenta una explicación cambia lo que aprendemos o cuánto creemos haber aprendido?

**Escena de apertura.** Un video de sesenta y cinco segundos sobre por qué los gatos calicó son hembras, la misma persona al frente y dos versiones: en una, erguida y sin notas; en la otra, con una presentación menos fluida. La versión fluida convence a los estudiantes de que van a recordar más; recuerdan lo mismo (Carpenter et al., 2013, *Psychonomic Bulletin & Review, 20*[6], 1350–1356) [B·§6.5; B·B14; V2, CONFIRMADO la referencia]. [VERIFICAR: género y rol de quien aparece en el video y detalles de la versión menos fluida; narrar sin esos datos hasta cotejarlos].

**Núcleo conceptual y evidencia.**
- Fluidez del instructor: Carpenter et al. (2013, 2016) y Toftness et al. (2018): sube el juicio de aprendizaje y el recuerdo queda igual [B·B14; G·t10].
- Deslauriers et al. (2019), *PNAS, 116*(39), 19251–19257: en un curso de física de Harvard de 15 semanas, en la semana 12, la mitad va a una clase activa y la otra a una exposición impecable, y después se cruzan; los de la clase activa aprenden más y sienten que aprendieron menos [B·B15; B·§6.6; G·t18; V2; VERIFICAR N]. Es la evidencia principal del libro sobre la tensión motivacional en su forma más simple: el método que más enseña se siente peor.
- Carrell y West (2010): cadetes de la Academia de la Fuerza Aérea asignados al azar, mismo programa y mismos exámenes para todas las secciones; los profesores mejor evaluados tenían alumnos que rendían peor en los cursos siguientes [H·§4.2, §8.4, CONFIRMADO: NBER; VERIFICAR N]. Epstein la narra en *Range*; el capítulo la cuenta desde la fuente primaria.
- El doctor Fox (1973) va como nota y con su debilidad de diseño a la vista: un actor presentado como experto da una charla brillante y vacía que profesionales de la salud evalúan muy bien, con un cuestionario de satisfacción y sin grupo de comparación [G·§6.8, VERIFICAR todos los detalles].
- Cuándo la observación enseña: Bandura y la autoeficacia [B·B19]; alternar observación y práctica física en parejas (Shea et al., 2000) y el meta-análisis de modelado observacional (Ashford, Bennett y Davids, 2006) [B·B20, VERIFICAR]; mirar a alguien que aprende, con errores y correcciones, mejora la adaptación posterior (Mattar y Gribble, 2005) [A·§5.1, VERIFICAR]; observar el proceso completo de fracaso de otro estudiante superó a fracasar uno mismo (Hartmann et al., 2021) [D·f30].

**Matiz, límite o contrapunto.**
- La sensación de no aprender en la clase activa puede deberse en parte a la incomodidad social, la novedad del formato o la falta de cierre expositivo [B·§3.7].
- "Los buenos oradores enseñan peor" es distorsión: en los estudios principales lo aprendido quedó igual [B·§8]; los resultados de trabajos más recientes son mixtos [G·t10].
- Recetas de aprendizaje motor debilitadas por reanálisis: la práctica autocontrolada pasa de g = 0,44 a g = 0,107 al corregir el sesgo, y el foco atencional externo queda con efectos despreciables (McKay et al., 2022, 2024) [G·t14, t14b; B·B20]. La observación útil se presenta como [ACOTADO] y sin receta.
- Conciliación con Kardas [B·B20, HIPÓTESIS integradora]: la observación enseña combinada con práctica física, cuando es activa (buscar el error, comparar con el propio intento) y cuando el resultado se evalúa con una ejecución observable.

**Aplicación o transferencia.** Decisión que cambia, binaria: elegir y evaluar recursos y clases por una prueba demorada, y dejar de usar la sensación de claridad como criterio.
- Aprendiz autónomo. Evidencia: la fluidez de una clase no indica su calidad (Carpenter; Deslauriers) [B·§7]. Extrapolación [HIPÓTESIS]: preferir recursos que muestren errores corregidos; alternar mirar y hacer, en pareja si se puede; con un instrumento, filmarse y comparar con el modelo en lugar de volver a mirar el modelo.
- Docente y formador. Evidencia: las encuestas de satisfacción premian la fluidez (Carpenter; Deslauriers; Carrell y West). Deslauriers et al. recomiendan explicar al inicio que la clase activa se siente peor y enseña más [B·§7, VERIFICAR la recomendación exacta]. Extrapolación [HIPÓTESIS]: modelar con errores y correcciones; cortar la propia exposición con preguntas de recuperación (desarrollo en 7.4); en formación profesional, evaluar con ejecución observada y usar modelos que se equivocan y corrigen [B·§7].

**Eje IA y aula.** La respuesta de un asistente es el orador sin tropiezos llevado al extremo: no duda, no se corrige y no muestra cómo llegó. Pregunta (D): "mostrame un camino que pruebe primero algo equivocado y lo corrija". Traducción a secundaria [HIPÓTESIS]: comparar en clase la explicación fluida del asistente con la explicación titubeante de un compañero sobre el mismo tema, registrar cuál "se sintió" más clara y evaluar las dos una semana después.

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: fluidez del instructor [ACOTADO], sin meta-análisis; Deslauriers, estudio único en un solo contexto; Carrell y West, confirmado; doctor Fox, sin grupo de comparación; literatura de aprendizaje motor con sesgo de selección sustancial (McKay et al.) [G·t10, t14, t18].
2. Frontera: la observación rinde más a quien ya tiene repertorio motor (Calvo-Merino et al., 2005 [VERIFICAR]) y cuando se intercala con intentos propios en lugar de concentrarse al principio [B·B20, B21].
3. Tres terrenos: motor, práctica observacional (danza, deporte, instrumento). Resolución estructurada: física universitaria (Deslauriers) y cursos de la Academia de la Fuerza Aérea (Carrell y West). Humanidades: los dossiers no registran estudios de fluidez del instructor en clases de historia o literatura; extrapolar es [HIPÓTESIS].
4. Tensión motivacional: primer dato central del libro sobre el costo emocional. Si el estudiante elige por la sensación, elige la exposición pulida. El cap. 9 desarrolla el mecanismo (el esfuerzo leído como mala señal).

**Puente.** Compresión experta más entrega pulida. Falta multiplicar las dos por un sistema que ordena las explicaciones según los minutos que retienen y entrega respuestas en un segundo.

---

### Capítulo 6. Ordenado por minutos vistos

**Subcapítulos**
- 6.1 Una decisión de 2012
- 6.2 Los mandamientos de Postman
- 6.3 Lo que engancha y lo que enseña
- 6.4 Buscar y creer que se sabe
- 6.5 Altavista y Lycos: un hallazgo que envejece
- 6.6 Del buscador al asistente: la regla de la asimetría

**Pregunta central.** ¿Qué le pasa a la ilusión de comprensión cuando el ambiente entero premia la explicación sin fricción y la respuesta instantánea?

**Escena de apertura.** En 2012 YouTube empieza a ordenar resultados y sugerencias por tiempo de visualización en lugar de clics, con un anuncio que la prensa resume en una frase que privilegia mirar sobre cliquear [F·§6.3; F·F1.4]. Estado: [CONFIRMADO: cobertura de prensa de 2012]; [VERIFICAR: entrada original del blog de creadores, si marzo y octubre corresponden a sugeridos y a búsqueda, y la cifra de AdWeek según la cual el tiempo promedio pasó de 1 a 4 minutos]. Cierre de la escena: el artículo de 2016 en el que ingenieros de Google explican que su red de recomendación predice minutos vistos (Covington, Adams y Sargin, 2016) [F·F1.5, CONFIRMADO]. Apertura alternativa (D): los nueve experimentos de Fisher, Goddu y Keil (2015), en los que buscar en internet infla el conocimiento que la persona se atribuye [F·F2.4, CONFIRMADO, con réplica independiente].

**Núcleo conceptual y evidencia.**
- Simon (1971): la abundancia de información crea pobreza de atención [F·F1.1].
- Postman (1985) enuncia tres "mandamientos" de la televisión educativa (sin prerrequisitos, sin perplejidad, sin exposición), una formulación temprana de lo que el libro llama baja fricción [F·F1.3; F·§6.8, VERIFICAR redacción, capítulo y página; no se cita entre comillas hasta cotejar].
- Diseño multimedia: los detalles seductores perjudican (Harp y Mayer, 1998; meta-análisis de Rey, 2012, y de Sundararajan y Adesope, 2020); segmentar y quitar el adorno irrelevante ayuda (principios de Mayer) [F·F1.7–F1.9]. Guo, Kim y Rubin (2014) midieron enganche en cursos masivos en línea y dejaron el aprendizaje sin medir [F·F1.6]. El video sumado a la enseñanza rinde g = 0,80 y el que la reemplaza, g = 0,28 (Noetel et al., 2021) [F·F1.10].
- Buscar infla la autoevaluación (evidencia principal): en nueve experimentos, quienes buscaron en internet se atribuyen más conocimiento "en la cabeza" y hasta eligen imágenes cerebrales con más actividad para representarse (Fisher, Goddu y Keil, 2015) [F·F2.4; B·B8]. Réplica de un laboratorio independiente (Eliseev y Marsh, 2023); los fragmentos destacados con acceso inmediato inflan más que el acceso demorado (Hamilton et al., 2023). Confundir el conocimiento de internet con el propio, atribuido a la velocidad y a la falta de costuras de la búsqueda (Ward, 2021, *PNAS*, ocho experimentos) [F·F2.5].
- La réplica fallida del "efecto Google": un equipo internacional reproduce el experimento con las palabras de 2006 ("Altavista", "Lycos") y el efecto no aparece (Camerer et al., 2018); el efecto de guardar y recordar peor reaparece cuando la persona confía en que lo guardado va a estar disponible (Schooler y Storm, 2021) [F·F2.2; F·§6.4, VERIFICAR año de la recolección de datos].
- Del buscador al asistente: investigar con un modelo de lenguaje en lugar de un buscador bajó la carga percibida y la calidad de los argumentos (Stadler, Bannert y Sailer, 2024; 91 universitarios) [F·F3.6, CONFIRMADO]; aprender por esa vía dejaría conocimiento más superficial que la búsqueda web (Melumad y Yun, 2025) [F·F3.6, VERIFICAR]; con ChatGPT, los participantes mejoran su puntaje en razonamiento lógico y sobreestiman todavía más su desempeño (Fernandes et al., 2025) [F·F2.4, VERIFICAR todo]. El ensayo de Turquía se nombra como puente, sin cifras, hacia el cap. 12.
- 6.6, la regla de la asimetría (P): síntesis de la Parte II. Cuanto más pulido (cap. 5), experto (cap. 4) e inmediato (cap. 6) es el recurso, más infla la confianza y más fricción necesita que alguien le agregue a propósito. Se formula como regla de diseño con su nivel: [HIPÓTESIS] integradora armada con piezas [SÓLIDO] (fluidez y juicio, inflación por búsqueda) y [ACOTADO] (fluidez del instructor, omisión de decisiones).

**Matiz, límite o contrapunto.**
- El vínculo directo entre retención algorítmica y menor aprendizaje carece de estudio propio. Es la hipótesis central del dossier F y el capítulo la presenta como tal, con una invitación a investigarla [F·§3.7, HIPÓTESIS].
- Descargar memoria en una herramienta puede ser una estrategia adaptativa: guardar libera recursos para aprender otra cosa (Storm y Stone, 2015; Risko y Gilbert, 2016). El problema aparece cuando se delega justo el proceso que el aprendizaje necesita: recuperar, generar, explicar, depurar [F·§3.3, HIPÓTESIS útil].
- Distorsiones que el capítulo desarma: la atención "menor que la de un pez dorado", los videos de seis minutos como regla, "Simon dijo que la información es el nuevo petróleo", "Google nos hace olvidar" [F·§8].
- El capítulo evita el tono contra las pantallas: Noetel muestra que el video suma cuando complementa [H·§6, §10.6].

**Aplicación o transferencia.** Decisión que cambia, de orden: escribir la propia respuesta antes de buscar o consultar; para el docente, el video asignado pasa a ser complemento con preguntas intercaladas.
- Aprendiz autónomo. Evidencia: buscar o recibir respuestas instantáneas infla la autoevaluación; el acceso demorado reduce esa inflación (Hamilton) [F·§7.1]. Extrapolación [HIPÓTESIS]: una fricción mínima antes de consultar (dos minutos con la pregunta en papel); en idiomas, intentar la frase antes de pasarla por el traductor.
- Docente y formador. Evidencia: video como complemento, segmentado y sin adorno irrelevante (Noetel; Rey et al., 2019; Sundararajan y Adesope, 2020) [F·§7.1]. Extrapolación [HIPÓTESIS]: medir por separado el enganche y el aprendizaje de los materiales que se asignan.

**Eje IA y aula.** El asistente es el punto final del ecosistema de baja fricción: responde sin lista de resultados, sin elección de fuente y sin costuras. Pregunta (D): "¿de dónde sale esto y qué fuente lo contradice?". Traducción a secundaria [HIPÓTESIS]: en una tarea de investigación, una mitad de la clase arma su argumento con buscador y la otra con asistente; después cada estudiante defiende oralmente su argumento sin pantallas y la clase compara la calidad, con el diseño de Stadler et al. como guía y sin prometer su resultado.

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: inflación de la autoevaluación tras buscar [SÓLIDO] en laboratorio, con réplica independiente; Ward [ACOTADO], un autor sin réplicas independientes; efecto Google con réplica fallida; Noetel [SÓLIDO]; los estudios que comparan modelos de lenguaje con búsqueda web, [ACOTADO] [F·F2.4–F2.6, F3.6].
2. Frontera: los detalles seductores dañan más con tiempo de estudio limitado; con conocimiento previo alto la segmentación rinde más; el acceso demorado baja la confianza inflada [F·§4].
3. Tres terrenos: motor, el video rinde más para habilidades que para conocimiento cuando complementa (Noetel) [F·§5]. Resolución estructurada: la inflación por búsqueda en tareas de laboratorio; el programador que copia de un foro. Humanidades: argumentación sociocientífica más pobre con un modelo de lenguaje (Stadler) y el producto escrito que mejora y confunde a quien evalúa (desarrollo en cap. 12).
4. Tensión motivacional: las métricas de enganche y satisfacción funcionan mal como indicadores de aprendizaje [F·§3.8, ACOTADO]; lo que retiene la mirada y lo que deja aprendizaje se miden con instrumentos distintos, y el aprendiz que se guía por el gusto del momento elige lo primero.

**Puente.** La Parte II cierra el diagnóstico: la ilusión tiene proveedores. Si sacar fricción infla la confianza, ¿qué fricción hay que devolver y cuánta? La primera respuesta tiene más de un siglo de antecedentes y entra en una hoja: cerrar el material y tratar de recordar.

---

## PARTE III. LA FRICCIÓN QUE ENSEÑA

### Capítulo 7. Leer cuatro veces

**Subcapítulos**
- 7.1 St. Louis, 2006
- 7.2 Desempeño y aprendizaje
- 7.3 Las palabras que ya "sabían"
- 7.4 Pausar el video
- 7.5 Del laboratorio al aula
- 7.6 El olvido como condición

**Pregunta central.** ¿Por qué cerrar el material e intentar recordar deja más que volver a mirarlo, aunque se sienta peor?

**Escena de apertura.** En el Exp. 2 de Roediger y Karpicke (2006a), en Washington University in St. Louis, los estudiantes que leyeron cuatro veces el mismo texto predijeron que recordarían más; una semana después recordaban 40 %, frente a 61 % del grupo que lo había leído una vez y se había evaluado tres [E·§6.1; E·f7; V3, CONFIRMADO]. La escena incluye su contrapeso: a los cinco minutos ganaba la relectura [E·§8]. En el Exp. 1, la diferencia a la semana fue de 56 % frente a 42 % [E·f7].

**Núcleo conceptual y evidencia.**
- El marco de Bjork: desempeño durante la práctica frente a aprendizaje duradero; teoría nueva del desuso, con fuerza de almacenamiento y fuerza de recuperación; la ganancia en almacenamiento crece cuando recuperar cuesta (Bjork y Bjork, 1992; Bjork, 1994; Soderstrom y Bjork, 2015) [E·f1, f2, f4].
- Suajili en una semana: estudiantes que dejan de evaluarse en las palabras que ya "saben" pierden buena parte de lo aprendido y sus predicciones no anticipan la pérdida (Karpicke y Roediger, 2008) [E·f9; E·§6.4, VERIFICAR cifras finas]. Retoma el sesgo de estabilidad del cap. 3.
- Qué eligen los estudiantes cuando estudian solos: prefieren releer (Karpicke et al., 2009, N = 177) [E·f11]. Las cifras de 84 % y 11 % que circulan quedan fuera hasta confirmarlas [E·§8].
- 7.4, pausar el video (P): intercalar preguntas breves entre segmentos de una clase grabada redujo la divagación mental, mejoró el aprendizaje del último segmento y bajó la sobreconfianza respecto de mirar el video de corrido (Szpunar, Khan y Schacter, 2013, *PNAS*; Szpunar, Jing y Schacter, 2014) [B·B22, ACOTADO; VERIFICAR referencias]. Es la traducción más directa de la recuperación al formato del tutorial.
- Del laboratorio al aula: Yang et al. (2021), meta-análisis de estudios en aula, 222 estudios y 48.478 estudiantes, g ≈ 0,50; Ruitenburg et al. (2026), 53 estudios de primaria y secundaria, g = 0,37. Moderadores: retroalimentación correctiva y coincidencia entre el formato de práctica y el de la prueba [G·t2; E·f13].
- Transferencia: d = 0,40, mayor hacia preguntas de aplicación e inferencia y menor con ejemplos resueltos y material no evaluado; corregida por sesgo de publicación y sin los moderadores favorables, puede ser nula (Pan y Rickard, 2018) [G·t2b].
- Crítica metodológica: dos tercios de los estudios de testeo con recuerdo libre mezclan el efecto directo con el efecto hacia adelante (Gereau et al., 2026) [E·f37].
- Mapas conceptuales: la mayoría de los estudiantes de Purdue creía que el mapa sería lo mejor y la recuperación ganó por 67 % a 45 % (Karpicke y Blunt, 2011); una réplica alemana atribuye la ventaja a un tiempo de memorización desigual (Mayrhofer et al., 2023) [E·f10; E·§6.5].
- Preguntas de orden superior en la práctica de recuperación mejoran el desempeño de orden superior; las de hechos no lo mejoran (Agarwal, 2019) [G·F3, ACOTADO].
- 7.6, espaciado: la cresta del intervalo óptimo depende de cuándo se necesita el recuerdo (Cepeda et al., 2006, 2008); espaciar episodios de recuperación (Latimier, Peyre y Ramus, 2021); en aulas escolares, g = 0,20 (Ruitenburg et al., 2026) [E·f27, f28, f38; G·t1]. Ebbinghaus como un solo sujeto con sílabas sin sentido, para desarmar la cifra "olvidamos el 70 % en 24 horas" [E·f26; E·§8].

**Matiz, límite o contrapunto.**
- El efecto es robusto y su mecanismo está abierto: esfuerzo de recuperación, exposición adicional, procesamiento apropiado para la transferencia, contexto episódico [E·§3.1].
- Debate sobre la complejidad del material: van Gog y Sweller (2015) frente a Karpicke y Aue (2015); el terreno común es que con material muy interactivo y prueba inmediata el beneficio se achica, y con preguntas de aplicación a la semana vuelve [E·f39; G·F1; G·§3.1].
- Releer espaciado suma (Soderstrom et al.); lo que falla es releer como única estrategia y confiar en la fluidez [E·§3.3].
- Distorsión que se desarma: "testearse mejora la memoria un 50 %" [E·§8].

**Aplicación o transferencia.** Decisión que cambia, binaria: el tiempo de repaso se usa para cerrar el material y recuperar, en sesiones repartidas en varios días, en lugar de releer.
- Aprendiz autónomo. Evidencia: cerrar el material y escribir o decir lo que se recuerda rinde más a la semana que releer [SÓLIDO]; seguir evaluándose en lo que ya se sabe mejora la retención [SÓLIDO]; repartir el repaso supera a concentrarlo [SÓLIDO; VERIFICAR cifras] [E·§7]. Extrapolación [HIPÓTESIS]: después de un tutorial, reproducir el resultado sin el video y recién después volver a mirarlo; la observación pasa a funcionar como retroalimentación de una recuperación; en idiomas, tarjetas que se responden antes de darlas vuelta.
- Docente y formador. Evidencia: preguntas breves de bajo riesgo, con retroalimentación correctiva y formato alineado con la evaluación; para planificar, la cifra prudente es la de aulas escolares, g ≈ 0,37 [G·§3.9]; en historia, ciencias sociales y ciencias, preguntas de orden superior en la práctica de recuperación (Agarwal, 2019) [G·§7.2]; cortar los videos que se asignan con preguntas (Szpunar) [B·B22]. Extrapolación [HIPÓTESIS en lo causal]: separar la recuperación de la calificación [E·§7].
- Registro de calibración (D), tercer retorno: el lector predice cuánto va a recordar de un capítulo de este libro a la semana, lo comprueba sin abrirlo y compara.

**Eje IA y aula.** Protocolo de "recuperar antes de preguntar": escribir la respuesta, consultar después al asistente y comparar. Funciona si el estudiante tiene una base mínima para generar intentos [G·§7.4, HIPÓTESIS]. Pregunta (D): "haceme cinco preguntas sobre esto, de a una, y no me des la respuesta hasta que conteste". Traducción a secundaria: el asistente funciona como generador de preguntas y de un calendario de repasos espaciados, y la explicación queda para después del intento [E·§7, HIPÓTESIS].

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: retención [SÓLIDO]; transferencia [ACOTADO]; los dos meta-análisis de aula difieren según sus criterios de inclusión (0,50 en Yang et al. frente a 0,37 en aulas escolares de Ruitenburg et al. para recuperación; 0,20 para espaciado en aulas escolares) [G·§3.9]; crítica metodológica de Gereau et al.; pruebas intercaladas en video, pocos estudios [G·t1, t2, t2b; B·B22].
2. Frontera: prueba inmediata; recuperación fallida sin retroalimentación; material muy interactivo con prueba inmediata (Hanham et al., 2017); espaciado más largo que la cresta para la fecha de la evaluación; transferencia hacia material no practicado [E·§4; G·§4].
3. Tres terrenos: motor, la literatura de recuperación es casi toda verbal, y lo motor se trata por la vía de la práctica variable (cap. 9). Resolución estructurada: la transferencia del testeo cae con ejemplos resueltos, y en programación no hay estudios directos localizados [E·§5, VERIFICAR]. Humanidades: el testeo funciona con prosa y preguntas de inferencia (Karpicke y Blunt) y el espaciado tiene apoyo largo en vocabulario de idiomas (Bahrick et al., 1993 [VERIFICAR]). Solo 6 % de los experimentos de aula vienen de países no occidentales e industrializados (Agarwal et al., 2021) y falta evidencia latinoamericana [E·§3.9, VERIFICAR].
4. Tensión motivacional: la recuperación da menos sensación de dominio que la relectura y por eso se elige menos (Karpicke et al., 2009). Con pruebas de bajo riesgo, el 72 % de 1.408 estudiantes dijo sentirse menos nervioso, en una encuesta sin grupo control (Agarwal et al., 2014) [G·F4].

**Puente.** Recuperar fortalece lo que ya está. Queda una pregunta más incómoda: ¿qué pasa cuando se intenta responder antes de haber aprendido, y la respuesta sale mal? El sentido común dice que el error se fija. Los datos dicen otra cosa, con condiciones.

---

### Capítulo 8. Fracasar primero

**Subcapítulos**
- 8.1 Séptimo grado, Singapur
- 8.2 Adivinar antes de leer
- 8.3 El error que se corrige
- 8.4 Cuánto pesa el fracaso productivo
- 8.5 Cuando el error se graba
- 8.6 Fallar en público

**Pregunta central.** ¿Equivocarse antes de recibir la explicación ayuda o estorba, y de qué depende?

**Escena de apertura.** Kapur (2009): 75 alumnos de séptimo grado de una escuela pública de Singapur trabajan dos semanas en problemas de velocidad sin ayuda, fracasan, declaran poca confianza en lo que hicieron y en el postest superan al grupo que recibió clase y práctica; después resuelven mejor problemas de velocidad relativa, un concepto que no se había enseñado en la unidad [D·§6.3; D·f28]. Estado: [CONFIRMADO]; [VERIFICAR: nombre de la escuela, si se puede publicar, y año de la versión impresa, probablemente Kapur (2010)]. Es la imagen inversa de la trampa del tutorial: la confianza baja y el aprendizaje sube.

**Núcleo conceptual y evidencia.**
- Error previo y preguntas previas: intentos fallidos antes de la respuesta (Kornell, Hays y Bjork, 2009); preguntas antes de leer (Richland, Kornell y Kao, 2009); la revisión de Pan y Carpenter (2023), con beneficio claro para lo preguntado y mixto para el resto; límites con pares no relacionados o retroalimentación demorada (Grimaldi y Karpicke, 2012) [E·f14–f17; G·t4].
- 8.3, el error que se corrige (reforzado con P): los errores cometidos con alta confianza se corrigen mejor cuando llega la respuesta correcta (hipercorrección; Metcalfe) [E·f18, f19]. La corrección tiene su propia evidencia: la retroalimentación rinde d = 0,48 en 435 estudios, más cuando informa sobre la tarea y poco cuando es elogio, premio o castigo (Wisniewski et al., 2020); en el meta-análisis de Kluger y DeNisi (1996), con 607 efectos, más de un tercio de las intervenciones de retroalimentación empeora el desempeño [G·F13; G·t15, CONFIRMADO; V4]. La explicación de los autores (la atención que se desplaza de la tarea hacia el yo) se presenta como teoría, con otro nivel de respaldo que el dato del tercio [V4].
- Fracaso productivo: Sinha y Kapur (2021), 53 estudios y 166 comparaciones, g = 0,36 [0,20; 0,51]; de 0,37 a 0,58 con alta fidelidad al diseño; la estimación corregida por sesgo de 0,87 es inusual y exige leer el método; el efecto se invierte (favorece explicar primero) en segundo a quinto grado y en habilidades de dominio general [D·f29; G·t7; G·F11]. Kapur (2016) distingue éxito y fracaso, productivos e improductivos [D·f30].
- Réplica conceptual sin efecto (Loibl et al., 2024): los alumnos activaron conocimiento sin explorar el problema ni detectar sus lagunas [D·f30]. Observar el fracaso completo de otro (Hartmann et al., 2021), retomado del cap. 5 [D·f30]. Un meta-análisis independiente del grupo de Kapur (Darabi, Arrington y Sayilir, 2018) [D·f40, VERIFICAR todo].
- Aprendizaje sin errores en amnesia: la conjetura equivocada queda guardada en la memoria implícita y tiende a reaparecer (Baddeley y Wilson, 1994; Wilson et al., 1994; Evans et al., 2000; Clare y Jones, 2008) [G·F5; G·§6.3, VERIFICAR detalles de los casos]. Cyr y Anderson (2015): las conjeturas conceptuales ayudan y las léxicas agregan ruido, en jóvenes y en mayores sanos [G·F6]. La variable que concilia las dos líneas: la capacidad de detectar y corregir el propio error [G·§3.7]. Retoma la disociación de sistemas del cap. 2.
- 8.6, fallar en público: universitarios japoneses persisten más que norteamericanos después de un fracaso y le dan más valor diagnóstico a la tarea (Heine et al., 2001, *JPSP, 81*[4], 599–615; cuatro estudios) [G·F10; G·§6.4, VERIFICAR N y universidades]; el estudio de video TIMSS y la "oportunidad de luchar" para darle sentido a lo que no resulta evidente (Stigler y Hiebert, 1999; Hiebert y Grouws, 2007) [G·F10]. Confusión (P): inducida y ligada al contenido, con dos agentes que presentan información contradictoria sobre método científico, mejora el aprendizaje si el aprendiz intenta resolverla y hay ayuda; prolongada, deriva en frustración y aburrimiento (D'Mello et al., 2014; D'Mello y Graesser, 2012 [VERIFICAR]) [G·F9].

**Matiz, límite o contrapunto.**
- Tensión con la tradición de la carga cognitiva, que pone el ejemplo resuelto primero; el puente llega en el cap. 10 con la reversión por pericia [G·§3.5].
- "Dejar que se frustren" es distorsión: el diseño exige problemas con varias vías de solución, base previa para generar intentos y una consolidación que compare los intentos con la solución canónica [D·§8].
- "Los japoneses aprenden mejor porque sufren" es distorsión: los estudios de video describen clases y no aíslan causas [G·§8]; el estudio de 1999 habría encontrado variedad de métodos entre países de alto rendimiento [G·§3.6, VERIFICAR].
- "Toda retroalimentación ayuda" es distorsión: el promedio es positivo y el signo depende del tipo [G·t15].

**Aplicación o transferencia.** Decisión que cambia, de orden: el intento propio va antes de la explicación cuando hay una base mínima y la corrección llega enseguida.
- Aprendiz autónomo. Evidencia: intentar responder antes de ver la respuesta ayuda si la corrección llega enseguida [ACOTADO] [E·§7]; la corrección que informa sobre la tarea rinde más que la que juzga a la persona [G·F13]. Extrapolación [HIPÓTESIS]: intentar el proyecto antes del tutorial, anotar dónde se trabó y mirar después el video buscando ese punto; anotar la confianza en cada intento para aprovechar la hipercorrección.
- Docente y formador. Evidencia: en secundaria, un problema exploratorio antes de la explicación puede mejorar la comprensión conceptual si la explicación posterior retoma las soluciones fallidas; con alumnos de primaria rinde más explicar primero [D·§7.1]; devoluciones sobre la tarea, sin elogio ni comparación con otros [G·§7.2]; en rehabilitación y capacitación inclusiva con deterioro de memoria, el aprendizaje sin errores rinde más en tareas apoyadas en memoria implícita [G·§7.3]. Extrapolación [HIPÓTESIS]: preguntas previas al comienzo de la clase, con respuesta inmediata [ACOTADO]; trabajar el error en público como material de la clase [G·§7.2].

**Eje IA y aula.** La respuesta instantánea cierra la ventana del error previo. Pregunta (D): "te mando mi intento y mi confianza de 0 a 10; decime dónde está el error sin darme la solución". Traducción a secundaria [HIPÓTESIS derivada de preguntas previas e hipercorrección]: cada estudiante escribe su respuesta y su grado de confianza antes de consultar; después compara y anota dónde estuvo la diferencia [E·§7]. Variante tomada de Hartmann et al.: pedirle al asistente soluciones fallidas típicas para que la clase las compare con la correcta [D·§7.2].

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: preguntas previas [ACOTADO], revisión narrativa sin efecto global; fracaso productivo [ACOTADO], un único meta-análisis firmado por el autor del enfoque, con muchos estudios del mismo grupo y una corrección por sesgo que sube el efecto; retroalimentación [SÓLIDO] en el promedio y [ACOTADO] en el signo; aprendizaje sin errores [SÓLIDO] en amnesia grave; cultura y persistencia [ACOTADO], sin réplicas preregistradas [G·t4, t7, t15; G·§4].
2. Frontera: falta de conocimiento previo mínimo; intento sin retroalimentación correctiva; meta formulada como "resolver" en lugar de "aprender" (Brand et al., 2025); primeros grados de primaria; amnesia y deterioro de memoria; error de alta confianza que queda sin corregir; confusión que se prolonga sin ayuda [D·§4; G·§4; E·§4].
3. Tres terrenos: resolución estructurada, el beneficio del fracaso productivo aparece en matemática, física, química, biología y medicina. Motor: observar a un aprendiz que se equivoca (cap. 5), retroalimentación con efecto mayor en resultados motores (Wisniewski) y aprendizaje sin errores en rehabilitación. Humanidades: la confusión ante información contradictoria se parece al trabajo con fuentes en historia, una traslación [HIPÓTESIS] porque los estudios usaron temas de método científico [G·§5.3].
4. Tensión motivacional: los alumnos de Kapur aprendieron más y declararon baja confianza. El costo de fallar en público depende de creencias sobre la utilidad del esfuerzo (Heine) y del control percibido (teoría de control y valor de Pekrun, 2006 [VERIFICAR]) [G·F9, F10]; la retroalimentación que apunta a la persona puede empeorar el desempeño (Kluger y DeNisi).

**Puente.** Recuperar, equivocarse antes de saber. Falta el orden de la práctica. Los tutoriales avanzan tema por tema, bloque por bloque. ¿Qué pasa cuando se mezcla, y por qué quienes más ganan mezclando juran que les fue peor?

---

### Capítulo 9. Los doce pintores

**Subcapítulos**
- 9.1 Estilos mezclados
- 9.2 La prueba sorpresa en Florida
- 9.3 Las bolsitas y el gesto variable
- 9.4 Si cuesta, ¿estás aprendiendo?
- 9.5 Lo que ayuda a no abandonar

**Pregunta central.** Si mezclar y variar enseña más, ¿por qué el aprendiz lo vive como un retroceso y qué impide que abandone?

**Escena de apertura.** Participantes que aprenden los estilos de doce pintores de escasa fama rinden mejor con las pinturas mezcladas y, con su propio resultado a la vista, insisten en que el bloqueo les sirvió más (Kornell y Bjork, 2008) [E·§6.3; E·f22; V3, CONFIRMADO lo esencial]. [VERIFICAR: nombres de los artistas y ubicación en el laboratorio de Bjork en UCLA]. Cifra para la escena: más de 80 % juzgó el bloqueo igual o más eficaz y solo 15 % rindió mejor con él; el "78 %" que circula queda fuera [E·§8].

**Núcleo conceptual y evidencia.**
- Intercalado en aula: el ensayo de Rohrer et al. (2020) en 54 cursos de escuelas públicas de Florida, con 787 alumnos de séptimo grado: mismos problemas, distinto orden, y una prueba no anunciada en la que los de práctica mezclada sacaron 61 % frente a 38 % (d = 0,83) [E·f23; E·§6.9; V3, CONFIRMADO; VERIFICAR demora de la prueba].
- Meta-análisis: Brunmair y Richter (2019), 59 estudios: pinturas g = 0,67; matemática g ≈ 0,34; listas de palabras g = −0,39 (gana el bloqueo); textos expositivos, resultado ambiguo. En aulas escolares, g = 0,40 (Ruitenburg et al., 2026) [G·t3; G·F15; E·f24].
- Mecanismo: contraste discriminativo entre categorías parecidas (Kang y Pashler, 2012; Carvalho y Goldstone, 2014) [E·f22; E·§3.4]. En bloque, el aprendiz aplica el procedimiento que indica la sección; mezclado, tiene que reconocer qué tipo de problema enfrenta, que es lo que pide el examen [E·§5].
- Práctica variable e interferencia contextual: 64 niños de 8 y 12 años lanzan bolsitas sin ver el blanco; los que practicaron a dos distancias distintas (2 y 4 pies a los 8 años; 3 y 5 a los 12), sin pisar nunca la de la prueba (3 y 4 pies), aciertan más que los que practicaron solo en ella (Kerr y Booth, 1978) [E·f20; E·§6.2; V3, CONFIRMADO; VERIFICAR ciudad y escuela]; Shea y Morgan (1979); laboratorio d = 0,57 y destrezas deportivas reales d = 0,19 (Brady, 2004, 2008); Czyż et al. (2024) [E·f21; G·§5.1]. Retoma la frontera porosa del cap. 2.
- 9.4, el esfuerzo leído como mala señal (evidencia principal del punto 4 del protocolo en su mecanismo): cuanto más esfuerzo perciben los participantes con una estrategia, menos eficaz la juzgan y menos la eligen (Kirk-Johnson, Galla y Fraundorf, 2019, cuatro estudios con mediación); meta-análisis de David et al. (2024b): esfuerzo → juicio, β = −0,19; efecto indirecto sobre el resultado, −0,05 [E·f36; G·F7; G·t16]. Esfuerzo y afecto: asociación fuerte entre esfuerzo y afecto negativo (β = 0,85) en 170 estudios medidos con el NASA-TLX (David, Vassena y Bijleveld, 2024a); Grund et al. (2026) objetan la medida; el esfuerzo también produce valor y sentido (Inzlicht et al., 2018; Campbell et al., 2025, seis estudios, N = 2.883) [G·F8; G·t17].
- 9.4, la regla de la dificultad deseable: el marco de McDaniel y Butler (2011) dice que una dificultad es deseable según el aprendiz, el material, la tarea final y el tipo de dificultad [E·f35]. Con la letra difícil del cap. 3 como contraejemplo, el libro enuncia su regla de síntesis: una dificultad es deseable cuando el aprendiz puede responder a ella con el procesamiento que la tarea final va a pedir y cuando existe un camino para corregir el error antes de que se fije [G·§4, HIPÓTESIS de síntesis].
- 9.5, lo que ayuda a persistir: con la experiencia, el esfuerzo percibido baja y la elección del intercalado sube de 13 % a 40 %, sin efecto del aviso metacognitivo (Onan et al., 2022); la retroalimentación mejora la valoración del intercalado sin volverlo la estrategia preferida (Janssen et al., 2023); la ilusión resiste (Yan, Bjork y Bjork, 2016) [G·F7; E·f25]. El marco S2D2 separa dos momentos, empezar a usar una estrategia exigente y persistir en ella (de Bruin et al., 2023) [E·f36; G·F19, HIPÓTESIS como marco].

**Matiz, límite o contrapunto.**
- "Intercalar materias distintas (matemática con historia)" es distorsión: la evidencia es sobre tipos de problema o categorías parecidas dentro de un dominio [E·§8].
- "La práctica aleatoria siempre gana en el deporte" es distorsión [E·§8].
- "Si cuesta, estás aprendiendo" es distorsión: hay dificultades que no enseñan (cap. 3), y los aprendices leen el esfuerzo como mala noticia [E·§8; G·§8].
- ¿El esfuerzo es aversivo en sí mismo? Debate abierto (David frente a Grund e Inzlicht). La síntesis del dossier G, según la cual el esfuerzo impuesto y sin perspectiva de éxito resulta aversivo y el esfuerzo con control percibido y meta valiosa puede vivirse de otro modo, es [HIPÓTESIS] [G·§3.3].

**Aplicación o transferencia.** Decisión que cambia, de orden y de persistencia: la práctica se mezcla cuando el aprendiz ya distingue los procedimientos, y el avance se juzga con una prueba demorada; la sensación de la sesión informa poco y no decide si se sigue.
- Aprendiz autónomo. Evidencia: la sensación de esfuerzo es un mal indicador del aprendizaje; repetir la experiencia con una estrategia costosa baja su costo percibido y aumenta su elección (Onan) [G·§7.1]. Extrapolación [HIPÓTESIS]: mezclar tipos de ejercicio cuando ya se distinguen los procedimientos; en música, oficios o deporte, bloquear al principio para estabilizar el gesto y variar después [E·§5]; en idiomas, mezclar tiempos verbales una vez que se reconocen por separado.
- Docente y formador. Evidencia: intercalar tipos de problema en matemática con retroalimentación (Rohrer et al., 2020 [ACOTADO por depender de un grupo]; Ruitenburg et al., 2026); evitar fuentes "difíciles" y trucos de presentación [E·§7]. Extrapolación [HIPÓTESIS con apoyo parcial]: avisar que la estrategia se va a sentir más difícil y mostrar después los resultados de una prueba demorada (S2D2; Janssen) [G·§7.2]; en formación técnica, adaptar programas como Study Smart (Biwer et al., 2023, cuasiexperimental) [G·§7.3].
- Registro de calibración (D), cuarto retorno: al final de una semana de práctica mezclada, el lector anota cómo sintió cada sesión y compara con una prueba demorada sin ayuda.

**Eje IA y aula.** Un asistente responde la pregunta que se le hace, en el bloque en que se le hace. Pregunta (D): "armame diez problemas mezclados, sin decirme de qué tipo es cada uno". Traducción a secundaria [HIPÓTESIS]: series mezcladas generadas por el asistente, con el procedimiento correspondiente revelado recién después del intento. Costo motivacional: en el Estudio 4 de Campbell et al. (2025), escribir con ayuda de ChatGPT volvió la tarea más fácil y menos significativa [G·F8; G·§6.10, CONFIRMADO en el abstract]; el cap. 12 lo retoma.

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: intercalado [ACOTADO], por la heterogeneidad y porque el ensayo grande de aula depende de un grupo; interferencia contextual con efecto medio en laboratorio y chico en contextos aplicados; esfuerzo → juicio [SÓLIDO] y juicio → elección [ACOTADO] [G·t3, t16, t17].
2. Frontera: categorías muy distintas entre sí, listas de palabras, ausencia de retroalimentación, principiantes en contextos aplicados, dificultad perceptiva que no exige recuperar ni discriminar, confusión prolongada, contexto institucional hostil [E·§4; G·§4].
3. Tres terrenos: motor, origen de la práctica variable, con efecto aplicado chico. Resolución estructurada: la evidencia de aula más fuerte. Humanidades: con textos expositivos el intercalado da resultados ambiguos y mezclar temas sin categorías discriminables carece de respaldo; la dificultad útil es la que obliga a relacionar ideas (McDaniel y Butler) [E·§5; G·§5.3].
4. Tensión motivacional: aporta el mecanismo (el esfuerzo leído como mala señal), su tamaño (asociación sólida, efecto indirecto chico) y las intervenciones con su nivel: experiencia repetida [ACOTADO]; aviso metacognitivo solo, sin efecto en Onan et al.; marcos como S2D2 [HIPÓTESIS]. Las intervenciones de mentalidad y pertenencia, con sus tamaños, quedan para el epílogo.

**Puente.** La regla de la Parte III pide que la dificultad pueda resolverse con lo que el aprendiz tiene. Eso traslada el problema: ¿cuánto tiene? Para un novato frente a un problema sin guía, la dificultad deja de ser deseable, y un ejemplo resuelto puede darle lo que el tutorial prometía.

---

## PARTE IV. DEL ANDAMIO A LA AUTONOMÍA

### Capítulo 10. El ejemplo y la muleta

**Subcapítulos**
- 10.1 Diez líneas que no se pueden leer
- 10.2 Una memoria de trabajo angosta
- 10.3 El ejemplo resuelto
- 10.4 Guía y descubrimiento
- 10.5 El día en que el ejemplo estorba
- 10.6 El tutorial, un ejemplo resuelto al que le faltan piezas

**Pregunta central.** ¿Cuándo estudiar una solución completa enseña más que intentar, y en qué momento esa misma ayuda empieza a estorbar?

**Escena de apertura.** Un grupo de trabajo de doce investigadores aplica doce preguntas de opción múltiple a más de 500 estudiantes de programación de siete países; muchos no logran predecir qué imprime un fragmento corto de código ni elegir la línea que completa un programa casi terminado (Lister et al., 2004) [D·§6.5; D·f24]. Estado: [CONFIRMADO: referencia y DOI]; [VERIFICAR: países, N exacto y porcentajes de acierto]. La escena vuelve a las voces del purgatorio de la introducción: quien escribe programas siguiendo tutoriales puede terminar un curso sin poder leer diez líneas [D·f24].

**Núcleo conceptual y evidencia.**
- Teoría de la carga cognitiva: memoria de trabajo estrecha para información nueva y memoria de largo plazo amplia (Sweller, 1988; Sweller, van Merriënboer y Paas, 1998 y 2019); alrededor de cuatro fragmentos cuando se impide agrupar y repasar (Cowan, 2001), y la cifra de 7 ± 2 como distorsión [D·f1, f2, f5; D·§8].
- Efecto del ejemplo resuelto: Sweller y Cooper (1985) en álgebra; meta-análisis en matemática, g = 0,48 (Barbieri, Clerjuste y Chawla, 2023); con material de baja interactividad conviene generar (Chen, Kalyuga y Sweller, 2015); los ejemplos que obligan a integrar fuentes separadas pierden su ventaja (Ward y Sweller, 1990) [D·f6, f8, f9; D·§4].
- Ejemplos sin problemas: las secuencias que incluyen resolver superaron a estudiar solo ejemplos y dejaron juicios de aprendizaje más precisos (Zeitlhofer et al., 2026, 124 participantes) [D·§4]. Resolver un problema parecido después del ejemplo mejora el monitoreo (Baars et al., 2014, 2017) [B·B23, VERIFICAR].
- Guía y descubrimiento: descubrimiento sin asistencia, d = −0,38; descubrimiento asistido, d = 0,30 (Alfieri et al., 2011); Kirschner, Sweller y Clark (2006) frente a Hmelo-Silver, Duncan y Chinn (2007); indagación guiada (Lazonder y Harmsen, 2016); rampas y control de variables (Klahr y Nigam, 2004) [VERIFICAR]; indagación sin guía asociada a peores resultados en PISA 2015 (Aditomo y Klieme, 2020, correlacional) [D·f10–f15].
- Reversión por pericia: aprendices de un oficio mecánico aprenden mejor con ejemplos al principio y con problemas después (Kalyuga et al., 2001) [D·f16; D·§6.4, VERIFICAR oficio, institución y N]; meta-análisis de Tetzlaff et al. (2025), 60 estudios, 176 efectos y 5.924 participantes: d = 0,505 a favor de alta asistencia para novatos y d = −0,428 a favor de baja asistencia para avanzados [D·f18; G·t6]. La asimetría importa: el beneficio para el novato supera al costo para el avanzado.
- 10.6, el tutorial como ejemplo resuelto degradado (P): conserva la baja carga y pierde tres componentes con respaldo, la alternancia con problemas equivalentes, el retiro progresivo de pasos y la autoexplicación del principio de cada paso; para quien ya superó la etapa de novato agrega redundancia [D·f36, HIPÓTESIS de trabajo]. La versión motora de la muleta: practicar con conocimiento de resultados en 50 % de los ensayos mejoró la retención frente a 100 % (Winstein y Schmidt, 1990); el meta-análisis de McKay et al. (2022) no encuentra un efecto confiable [D·f35].

**Matiz, límite o contrapunto.**
- La aparente contradicción con el fracaso productivo del cap. 8 se ordena con la reversión por pericia y con la interactividad del material: el apoyo que ayuda al novato estorba al que ya sabe, y el problema previo sirve cuando el aprendiz tiene recursos para generar intentos [G·§3.5; D·§3.3].
- Consignas de autoexplicación: Atkinson et al. (2003), a favor en transferencia lejana; Bisra et al. (2018), a favor en el agregado [VERIFICAR]; Barbieri et al. (2023), moderador negativo dentro de los ejemplos de matemática [D·§3.4; D·f39].
- La carga pertinente funciona como metáfora útil y como medida endeble; la teoría es de diseño instruccional, con medición mayormente por autoinforme, y su falsabilidad está discutida (de Jong, 2010; Moreno, 2010) [D·f3, f4; D·§3.7, §8].
- "Los ejemplos resueltos siempre ayudan" y "el descubrimiento no sirve" son distorsiones [D·§8].

**Aplicación o transferencia.** Decisión que cambia, de umbral: los ejemplos se usan al principio, cada uno seguido de un problema equivalente sin mirar, y se dejan cuando el material empieza a resultar fácil.
- Aprendiz autónomo. Evidencia: en la etapa inicial, estudiar ejemplos resueltos rinde más que resolver a ciegas, sobre todo con material de alta interactividad; cada ejemplo, seguido de un problema equivalente resuelto sin mirar; cuando el material se vuelve fácil, el ejemplo completo estorba y conviene pasar a problemas [D·§7.1]. Extrapolación [HIPÓTESIS]: ver el tutorial una vez, cerrarlo y rehacer el proyecto de memoria; cambiar una variable del proyecto (otro dato, otra canción en la misma tonalidad, otra pieza en el mismo material) para forzar transferencia [D·§7.2].
- Docente y formador. Evidencia: la indagación funciona con guía y sin guía la asociación con los resultados es negativa [D·§7.1]; en formación profesional, medir el nivel de pericia con frecuencia, porque el formato óptimo cambia a medida que el aprendiz avanza (Kalyuga y Sweller, 2004) [D·§7.1]. Extrapolación [HIPÓTESIS]: un indicador simple de umbral para la clase (resolver sin mirar dos problemas seguidos) que marque el paso del ejemplo al problema.

**Eje IA y aula.** La IA funciona como una máquina de ejemplos resueltos infinitos: una respuesta completa equivale a un ejemplo resuelto y le caben las mismas reglas. El riesgo principal es que la IA nunca deja de dar ejemplos completos y el aprendiz rara vez detecta el momento del cruce; el dato de Zeitlhofer et al. sugiere que el daño mayor puede estar en la calibración [D·§7.2, HIPÓTESIS]. Pregunta (D): "dame un ejemplo resuelto y después uno igual con los pasos en blanco". Traducción a secundaria: asistente permitido en la fase de ejemplo y retirado en la fase de problema; evaluación siempre sin asistente [D·§7.2].

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: ejemplo resuelto [SÓLIDO] para novatos en matemática; reversión por pericia [SÓLIDO] en dominios estructurados y [ACOTADO] en el resto; hipótesis de la guía [ACOTADO], tendiendo a no confirmada [G·t5, t6; D·f35].
2. Frontera: esquemas previos, material de baja interactividad, fuentes separadas, solo ejemplos sin problemas, ejemplos combinados con trabajo grupal (Retnowati et al., 2017), efectos que aparecen en pruebas diferidas y no en las inmediatas (Chen et al., 2016) [D·§4].
3. Tres terrenos: motor, la muleta motora tiene evidencia frágil y la reversión cuenta con pocos estudios. Resolución estructurada: la evidencia más fuerte; programación [ACOTADO]. Humanidades: la evidencia sobre la reversión es confusa (Tetzlaff) y los ejemplos de proceso, que muestran cómo se razona, rinden más que los de producto (Sozio et al., 2024) [D·§5]; para el estudiante universitario, un ensayo modelo comentado vale más que un ensayo modelo terminado.
4. Tensión motivacional: para el novato, el ejemplo resuelto baja la frustración temprana, y en ese tramo la baja fricción protege contra el abandono [HIPÓTESIS]. El cap. 11 trae un dato directo sobre abandono en programación.

**Puente.** El ejemplo ayuda al principio y estorba después. La pregunta decisiva pasa a ser cómo retirar la ayuda. La palabra que se usa para eso, andamiaje, se difundió con un experimento de 1976 con una pirámide de bloques, y su prueba experimental más citada no se replicó en 2025.

---

### Capítulo 11. La pirámide de bloques

**Subcapítulos**
- 11.1 La tutora que delataba la edad
- 11.2 Cuarenta y siete años después
- 11.3 Retirar pasos
- 11.4 Hacer visible lo que el experto omite
- 11.5 Tres terrenos, tres transiciones
- 11.6 Cuánta práctica, y de qué clase

**Pregunta central.** ¿Cómo se retira una ayuda sin que el aprendiz se caiga, y con qué criterio se elige el momento?

**Escena de apertura.** Una tutora, G. Ross, ayuda uno por uno a niños de 3, 4 y 5 años a armar una pirámide de bloques encastrables. Las reglas de ayuda estaban fijadas de antemano y aun así, según Wood (2001), mirando solo a la tutora se podía adivinar la edad del niño (Wood, Bruner y Ross, 1976, *Journal of Child Psychology and Psychiatry, 17*[2], 89–100) [D·§6.1; D·f20; V3, CONFIRMADO: autores, edades, tarea, seis funciones y referencia]. [VERIFICAR: N, número de bloques, ciudad e institución]. Segunda mitad de la escena: un equipo de la Universidad de Utrecht repite el experimento de contingencia de 1978 con el mismo rompecabezas y las mismas instrucciones, con 285 niños de 3 años frente a 32 del original; logra la misma precisión de la tutora (68,9 % frente a 70 %) y el efecto de la contingencia desaparece (Smit et al., 2025, *Journal of Educational Psychology, 117*[8], 1313–1329) [D·§6.2; D·f21, CONFIRMADO; VERIFICAR año de recolección de datos].

**Núcleo conceptual y evidencia.**
- Andamiaje: el artículo de 1976 difundió el término en la psicología educativa; Bruner ya había usado la metáfora antes [D·f20; D·§8].
- Contingencia: la versión mecánica ("más ayuda después del error, menos después del acierto") quedó debilitada; la contingencia de dominio, que atiende a qué se ayuda, parece más prometedora; la frecuencia de la ayuda importa (van de Pol et al., 2015, en un aula de ciencias sociales) [D·f21, f22; D·§3.5].
- Desvanecimiento: hacia atrás, primero se borra el último paso (Renkl et al., 2002); con preguntas sobre el principio de cada paso (Atkinson et al., 2003); adaptativo según el desempeño, rinde más que el fijo en transferencia diferida (Salden et al., 2009) [D·f19; D·§7.1]. En andamios digitales, el desvanecimiento podría no rendir más que el apoyo fijo (Belland et al., 2017) [D·f37, VERIFICAR todo]. El dilema de la asistencia: dar información ayuda al desempeño inmediato y puede restar aprendizaje; retenerla obliga a generar y puede frustrar (Koedinger y Aleven, 2007) [D·f38, VERIFICAR].
- Modelos de diseño de la transición: liberación gradual de la responsabilidad (Pearson y Gallagher, 1983); principios de instrucción de Rosenshine (2012); 4C/ID, con apoyo decreciente dentro de cada clase de tarea: ejemplo resuelto, problema de completamiento, problema convencional (van Merriënboer y Kirschner, 2018) [D·f31–f33].
- 11.4, hacer visible lo que el experto omite: aprendizaje cognitivo, con seis métodos (modelado, entrenamiento, andamiaje con retiro, articulación, reflexión y exploración) para volver visible el pensamiento experto (Collins, Brown y Newman, 1989) [C·E6]. El análisis cognitivo de tareas con indagación guiada recupera buena parte de las decisiones omitidas (Yates et al., 2012; Sullivan et al., 2014, retomado del cap. 4) [C·D5; C·§7]. Instrucciones para un circuito (P, evidencia principal): con instrucciones de principiantes se arma mejor el circuito enseñado; con instrucciones de expertos, uno distinto (Hinds et al., 2001) [C·B4; C·§6.9, CONFIRMADO]. Pericia rutinaria y pericia adaptativa (Hatano e Inagaki, 1986) [C·E5].
- 11.5, tres terrenos, tres transiciones, con un mapa de la transición en dos versiones (P), una para el aprendiz autónomo y otra para el docente. Programación: problemas de Parsons (igual aprendizaje en menos tiempo); PRIMM (predecir, ejecutar, investigar, modificar, crear); etiquetas de submetas: con 265 estudiantes, mejores cuestionarios formativos, exámenes iguales y menos abandonos y aplazos (Margulieux, Morrison y Decker, 2020) [D·f25–f27]. Motor: la guía que se retira y la hipótesis de la guía (retomada del cap. 10) [D·f35]. Humanidades: ejemplos de proceso por encima de ejemplos de producto en un dominio mal estructurado (Sozio et al., 2024) [D·§4]; los historiadores leen primero quién escribió y cuándo, y cruzan los documentos, y los alumnos los leen como fuentes de datos (Wineburg, 1991) [C·F6; C·§6.12, VERIFICAR todo]; recuperación con preguntas de orden superior (Agarwal, 2019, retomada del cap. 7).
- 11.6, cuánta práctica (evidencia principal de la crítica a la práctica deliberada): la práctica deliberada explica 26 % de la varianza en juegos, 21 % en música, 18 % en deportes, 4 % en educación y menos de 1 % en profesiones (Macnamara, Hambrick y Oswald, 2014); la réplica del estudio de violinistas de Berlín, con 39 violinistas y procedimiento doble ciego, no reprodujo el hallazgo central (Macnamara y Maitra, 2019) [G·§6.7]; con definición estricta, Ericsson y Harwell (2019) obtienen de 29 % a 61 %; en 178 ajedrecistas, la individualización y la calidad de la práctica triplican su efecto (Debatin et al., 2021) [C·E1–E4; H·2.3; G·F16]. Nota de especificidad (P): el estudiante que tras unas 230 horas pasó de unos 7 a unos 80 dígitos sin transferir la destreza a otro material (Ericsson, Chase y Faloon, 1980), contado en una línea porque es la apertura de *Peak* [C·A6, VERIFICAR]. Los aspirantes a taxista de Londres, como escena secundaria sobre el costo en años de la pericia de campo [A·F2; A·§6.8, VERIFICAR cifras].

**Matiz, límite o contrapunto.**
- La réplica de Utrecht obliga a la modestia: la contingencia mecánica, la versión más citada del andamiaje, no se reprodujo con una muestra nueve veces mayor [D·f21].
- Los modelos de transición tienen respaldo empírico indirecto como paquete [D·f31–f33, HIPÓTESIS]; la fórmula "yo hago, nosotros hacemos, vos hacés" es una popularización posterior a Pearson y Gallagher [D·§8].
- La tasa de acierto de "alrededor de 80 %" atribuida a Rosenshine necesita cotejo con el texto y con su fuente (Fisher et al., 1980) [D·f32, VERIFICAR].
- El beneficio central de los problemas de Parsons es de eficiencia; la ventaja en aprendizaje no está demostrada [D·f25].
- Práctica deliberada: el desacuerdo depende de qué se cuenta como práctica de calidad, y eso conecta con el tema del libro, porque mirar y practicar se cuentan de forma distinta [H·§5.1]. Las "diez mil horas" como distorsión [G·§8].

**Aplicación o transferencia.** Decisión que cambia, de umbral: la ayuda se retira de a un paso por ronda y según el desempeño, sin seguir un calendario fijo.
- Aprendiz autónomo. Evidencia: en programación, predecir la salida antes de ejecutar, ordenar bloques antes de escribir y nombrar las submetas de cada solución [D·§7.1]; para ejecutar ya, instrucciones de alguien que aprendió hace poco; para transferir, las de un experto (Hinds et al., 2001). Extrapolación [HIPÓTESIS]: un plan propio de retiro, con un paso más en blanco en cada ronda; evaluarse cambiando el formato; buscar retroalimentación de calidad antes que sumar horas.
- Docente y formador. Evidencia: desvanecer hacia atrás, combinar el desvanecimiento con preguntas sobre el principio de cada paso, vigilar que la consigna no agregue carga y espaciar la ayuda [D·§7.1]; en cirugía, el análisis cognitivo de tareas recupera buena parte de las decisiones omitidas, con cobertura todavía incompleta [C·§7]. Extrapolación [HIPÓTESIS]: pensar en voz alta con los puntos de decisión explícitos; entrevistas de análisis cognitivo de tareas antes de filmar demostraciones de oficios; contrastar versiones de varios expertos; en historia, enseñar de forma explícita a preguntar quién escribe y cuándo [C·§7].

**Eje IA y aula.** Pedirle al asistente andamios con retiro incorporado: problemas de Parsons a pedido, ejemplos con un paso en blanco más en cada ronda, pistas graduadas en lugar de soluciones, etiquetas de submetas [D·§7.2, HIPÓTESIS]. Pregunta (D): "en cada ronda, dame un paso menos". Traducción a secundaria: una secuencia de cuatro clases en la que el apoyo del asistente baja de ronda en ronda y el último ejercicio se resuelve en papel.

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: réplica preregistrada fallida de la contingencia (285 niños frente a 32); desvanecimiento con buen apoyo en ejemplos resueltos y apoyo menos claro en software; práctica deliberada [SÓLIDO] en que importa y no alcanza, con réplica fallida de su estudio fundacional [D·f21, f37; G·t12].
2. Frontera: apoyo fijo que no se retira; ayuda muy frecuente, aun siendo contingente; retiro guiado por el calendario en lugar del desempeño [D·§4].
3. Tres terrenos: tratados de frente en 11.5, con la advertencia de que en humanidades la base es la más angosta [ACOTADO a HIPÓTESIS].
4. Tensión motivacional: las etiquetas de submetas redujeron abandonos y aplazos en un curso introductorio de programación (Margulieux et al., 2020) [D·f27, CONFIRMADO el resultado; VERIFICAR cantidades]. La hipótesis del punto de desafío propone ajustar la dificultad al nivel del aprendiz (Guadagnoli y Lee, 2004 [VERIFICAR]), un recurso de diseño contra el abandono temprano [HIPÓTESIS].

**Puente.** Cada andamio de este capítulo tiene un diseñador que decide cuándo retirarlo. La ayuda más usada hoy carece de ese diseñador: responde cualquier cosa, siempre y al instante, y nunca se retira por su cuenta.

---

### Capítulo 12. El tutor que se niega a responder

**Subcapítulos**
- 12.1 Las aulas de Turquía
- 12.2 Sustituir o complementar
- 12.3 Un tutor que pregunta
- 12.4 Números que circulan
- 12.5 Cuando la máquina se apaga
- 12.6 Principios para una ayuda que se retira

**Pregunta central.** ¿Qué le pasa al aprendizaje cuando el andamio responde todo, al instante, y nunca se retira?

**Escena de apertura.** Casi mil adolescentes turcos practican matemática con laptops. Una parte tiene una interfaz que imita a ChatGPT con GPT-4; otra, un tutor que se niega a dar la respuesta. En la práctica, los primeros mejoran 48 %; en el examen sin pantallas rinden 17 % menos que quienes nunca tuvieron IA. El tutor sube la práctica 127 % y mitiga en gran parte el daño (Bastani et al., 2025, *PNAS, 122*[26]) [F·§6.1; F·F3.1; D·§6.7]. Estado: [CONFIRMADO: cifras y mecanismo de la muleta]; [VERIFICAR: tipo de escuela, número y duración de las sesiones, ejemplos de mensajes de los alumnos y si el grupo con tutor quedó estadísticamente igual al control en el examen]. Es el único capítulo donde Bastani funciona como evidencia principal (P).

**Núcleo conceptual y evidencia.**
- Sustituir o complementar: pedir soluciones empeora el aprendizaje y pedir explicaciones o hacer preguntas conceptuales lo preserva o lo mejora (Lehmann, Cornelius y Sting, preprint) [F·F3.2]. Cincuenta y dos programadores, en su mayoría juniors, aprenden una biblioteca asincrónica de Python que no conocían: con asistente promedian 50 % en el cuestionario y sin asistente 67 %, con la brecha mayor en depuración; tres patrones de interacción preservan el aprendizaje (Shen y Tamkin, 2026, preprint) [F·F3.3; F·§6.7, VERIFICAR reclutamiento]. Con 1.625 estudiantes, los participantes se apoyaron en la IA para redactar devoluciones y la calidad cayó al retirarla (Darvishi et al., 2024) [F·F3.4]. Mejor ensayo sin mejor aprendizaje y menos actividad metacognitiva (Fan et al., 2025) [F·F3.5]. Menos retención a 45 días (Barcaui, 2025) y mejor desempeño cuando el modelo explica y el participante resuelve solo después (Kumar et al., 2023) [F·F3.18, F3.19, VERIFICAR ambos].
- Un tutor que pregunta: el equipo docente de Physical Sciences 2 en Harvard construye un tutor que pregunta en lugar de responder y da andamiaje paso a paso; en otoño de 2023, con 194 estudiantes y diseño cruzado, la ganancia mediana con el tutor más que duplica la de la clase activa, en menos tiempo (Kestin et al., 2025) [F·F3.11; F·§6.6, VERIFICAR quiénes construyeron el tutor]. En Nigeria, adolescentes practican inglés dos tardes por semana con un docente que les enseña a usar la IA, y a las seis semanas el Banco Mundial mide 0,31 desviaciones estándar (De Simone et al., 2025) [F·F3.12; F·§6.10, VERIFICAR ciudad]. Tutor CoPilot, la IA que asiste al tutor humano [F·F3.14]. Pistas generadas por ChatGPT con 32 % de errores sin control (Pardos y Bhandari, 2024) [F·F3.15].
- Lectura que ordena el debate: el uso que reemplaza la actividad generativa del estudiante perjudica y el uso que la guía o la provoca ayuda [F·§3.1, ACOTADO]. Casi todos los efectos positivos grandes se midieron con evaluación inmediata; los negativos aparecen cuando se retira la ayuda [F·§4].
- 12.4, números que circulan: el meta-análisis con g = 0,867 (Wang y Fan, 2025) fue retractado en abril de 2026 [F·F3.16; F·§0, VERIFICAR la nota de retractación]; las reextracciones muestran que sesgo y errores de codificación inflan los efectos [F·§3.2]. "ChatGPT pudre el cerebro", frente a un preprint de EEG con 54 participantes y 18 en la sesión clave, cuya autora rechaza esa lectura (Kosmyna et al., 2025) [F·F3.8]; el texto pone primero el dato conductual (la dificultad para citar el texto propio) y después el registro de EEG, con la versión del preprint consultada (P). Encuestas correlacionales sobre pensamiento crítico (Gerlich, 2025; Lee et al., 2025) [F·F3.9, F3.10]. Todos los preprints se citan con número de versión y fecha de consulta (P).
- 12.5, cuando la máquina se apaga: diecinueve endoscopistas de cuatro centros de Polonia detectan adenomas en 22,4 % de los pacientes cuando vuelven a trabajar sin el sistema, frente a 28,4 % antes de conocerlo (Budzyń et al., 2025, observacional antes y después) [F·F4.4; F·§6.2]; las ironías de la automatización (Bainbridge, 1983) y el sesgo de automatización (Parasuraman y Manzey, 2010) [F·F4.1, F4.2]; Air France 447 como caso canónico, contado sin simplificar causas múltiples [F·§6.9, VERIFICAR con el informe final del BEA]; habilidades de vuelo manual (Casner et al., 2014) [F·F4.3, VERIFICAR].
- Modos "estudio" de los asistentes comerciales lanzados en 2025, en recuadro fechado [F·F5.1].
- Motivación: la ayuda de ChatGPT redujo la dificultad y el sentido de una tarea de escritura (Campbell et al., 2025, Estudio 4), retomado del cap. 9 [G·F8]; el tutor de Kestin dejó más motivación, un dato que se lee con la cautela del cap. 6 sobre el enganche como señal [F·§3.8].

**Matiz, límite o contrapunto.**
- Las dos respuestas, daño y ganancia, tienen ensayos detrás; cambian el diseño y lo que se mide [F·§3.1]. El patrón queda en [ACOTADO]: el único ensayo grande, publicado y con evaluación sin acceso es el de Bastani; el resto son preprints o estudios chicos [F·§5].
- Bastani: un país, un período breve, examen de procedimientos del mismo curso [D·§6.7]. Kestin: dos temas, una institución, evaluación de corto plazo y un tutor construido por el mismo equipo que evaluó [F·F3.11].
- ¿La brecha entre quien sabe y quien no se abre o se cierra? Lehmann et al. y Prather et al. encuentran que se amplía; Tutor CoPilot encuentra más ganancia en los estudiantes de tutores flojos. La diferencia probable está en quién usa la IA: el estudiante solo o un adulto que la integra a la enseñanza [F·§3.6, HIPÓTESIS].
- ¿Desespecialización o transferencia de pericia? El estudio noruego que apuntaría en sentido contrario al polaco solo se conoce por publicaciones de LinkedIn [F·§3.5, VERIFICAR]; la escena polaca cierra con los límites del diseño observacional.
- Conflicto de interés declarado en el texto: Shen y Tamkin trabajan en el programa de una empresa que vende el tipo de producto que estudian, y el resultado va en contra de su interés comercial inmediato [F·F3.3].

**Aplicación o transferencia.** Decisión que cambia, de condición: durante la práctica, la IA funciona como tutor que retiene la respuesta; la evaluación se hace sin ella y con demora.
- Aprendiz autónomo. Evidencia: pedir explicaciones antes que soluciones; desconfiar de la propia confianza después de recibir respuestas instantáneas [F·§7.1]. Extrapolación [HIPÓTESIS]: intentar antes de preguntar; usar el modo estudio y prohibirse la solución completa durante la práctica.
- Docente y formador. Evidencia: evaluar al menos una parte sin asistencia; un tutor que da pistas y conoce la solución correcta elimina gran parte del daño; las ganancias escolares más grandes aparecen con un adulto en el circuito (De Simone; Tutor CoPilot) [F·§7.1]. Extrapolación [HIPÓTESIS]: separar los momentos con IA permitida (explicaciones, devoluciones sobre borradores) de los momentos evaluados sin ella (escritura en clase, defensa oral, resolución en el pizarrón); evaluar el proceso (borradores, registro de preguntas al asistente, explicación oral del código o del argumento); enseñar con ejemplos la diferencia entre pedir explicación y pedir solución; revisar la recomendación de edad de la UNESCO y la normativa de cada jurisdicción [F·§7.2, VERIFICAR UNESCO]. En formación profesional: prácticas periódicas sin asistencia, al estilo del aviso de seguridad de la FAA sobre vuelo manual (SAFO 13002, 2013) [VERIFICAR], y auditoría de la tasa de acierto propia con y sin la herramienta [F·§7.2].
- Registro de calibración (D), quinto retorno: la prueba de apagón. Al final de cada sesión con asistente, un ejercicio nuevo sin ayuda, comparado con la confianza declarada antes de hacerlo [F·§7.2, HIPÓTESIS].

**Eje IA y aula.** Capítulo eje del eje transversal. Pregunta (D): "guardate la respuesta y dame la pista más chica que me destrabe". Propuesta para secundaria, como paquete sin ensayo propio [HIPÓTESIS armada con piezas de Bastani, Lehmann, Shen y Tamkin, Janssen y Onan]: (1) intento individual en papel; (2) asistente en modo tutor, con pistas graduadas y la solución verificada por docentes; (3) problema nuevo sin asistente; (4) a la semana, una prueba demorada sin asistente cuyos resultados se muestran a la clase junto a la confianza que cada estudiante había declarado.
- 12.6, principios para una ayuda que se retira, formulados con independencia del producto: el intento va antes de la consulta; la ayuda entrega la pista mínima; la ayuda baja de ronda en ronda; la evaluación ocurre sin la herramienta y con demora; la confianza se declara antes de la prueba y se compara después; un adulto decide cuándo se retira la ayuda [síntesis de F·§7, D·§7 y B·§7; HIPÓTESIS como paquete].

**Protocolo de rigor en el capítulo.**
1. Replicación y tamaño: patrón de daño con acceso libre [ACOTADO]; meta-análisis optimistas con problemas de calidad y una retractación; casi todos los efectos positivos grandes medidos con evaluación inmediata [F·§3.2, §4].
2. Frontera: con salvaguardas pedagógicas obligatorias el daño casi desaparece, sin garantía de ganancia; con conocimiento previo alto la IA acelera sin daño observable (Prather); cuando la IA se equivoca, apoyarse en ella pasa de inútil a dañino; descargar para terminar una tarea difiere de descargar cuando la meta es aprender [F·§4].
3. Tres terrenos: motor y perceptivo, endoscopia y aviación, donde la automatización tiende a erosionar primero la parte cognitiva (anticipar, situarse, decidir). Resolución estructurada: el terreno con más ensayos. Humanidades: mejor ensayo sin mejor aprendizaje (Fan), argumentos más pobres (Stadler, retomado del cap. 6), dificultad para citar el texto propio (Kosmyna, preprint), ganancia en inglés como lengua extranjera con docente (De Simone); la evaluación por producto escrito pierde poder diagnóstico cuando la IA está disponible [F·§5, HIPÓTESIS con apoyo en Fan].
4. Tensión motivacional: un tutor que retiene la respuesta puede frustrar, y una IA que resuelve puede vaciar de sentido la tarea (Campbell). El diseño tiene que calibrar las pistas y dejar al docente en el circuito.

**Puente hacia el epílogo.** El libro empezó con una persona frente a un tutorial y termina con una máquina que puede funcionar como el mejor tutor o como la muleta más cómoda. Lo que decide es la secuencia que la rodea y la capacidad del aprendiz de tolerar un tiempo sentirse peor.

---

### Epílogo. El cubo en el pizarrón

**Subcapítulos**
- E.1 Japón, 1979
- E.2 Volver al tutorial
- E.3 Lo que ayuda a quedarse
- E.4 El libro frente a su propia prueba

**Pregunta central.** Si aprender mejor se siente peor, ¿qué hace que alguien se quede?

**Escena de apertura.** Jim Stigler, entonces estudiante de posgrado, observa una clase de matemática de cuarto grado en Japón. La maestra manda al pizarrón a un chico que no logra dibujar un cubo en perspectiva y lo deja intentar una y otra vez frente a la clase; cuando finalmente le sale, los compañeros aplauden [G·§6.1]. Estado: [CONFIRMADO: NPR, 12 de noviembre de 2012, y NOVA]; el año 1979 viene de NOVA y no figura en la transcripción de NPR. Cuidado obligatorio en el texto: es el relato retrospectivo de un solo observador, y el cap. 8 ya advirtió contra la lectura "los japoneses aprenden mejor porque sufren".

**Núcleo conceptual y evidencia.**
- E.2 reescribe la escena de la introducción con lo aprendido: mirar una vez, cerrar, intentar con la herramienta en la mano, volver al video buscando el error y evaluarse días después sin ayuda. Cierra el hilo de calibración (D): el lector repite su registro de la introducción con la misma habilidad y arma el tablero de lo que queda, una hoja con la prueba demorada sin ayuda, la confianza declarada antes y la diferencia [B·§7; G·§7.1; HIPÓTESIS como protocolo].
- E.3, evidencia principal sobre intervenciones motivacionales a escala: la mentalidad de crecimiento tiene d = 0,05 global, 0,02 en los estudios de mejor calidad y 0,14 en subgrupos focalizados, con efectos mayores en autores con incentivo financiero [G·t13; V4]; la intervención breve publicada en *Nature*, aplicada a unos 12.500 alumnos de noveno grado en 65 escuelas, mejoró el promedio de los estudiantes de bajo rendimiento en una décima de punto en un promedio de 4 (Yeager et al., 2019) [G·§6.5; V4]; las intervenciones de pertenencia pasan de 92 estudiantes (Walton y Cohen, 2011) a 26.911 (Walton et al., 2023), con efectos chicos a escala y dependientes del contexto (P) [G·§6.6]. Retoma con su nivel lo que los capítulos anteriores ya probaron: la experiencia repetida baja el costo percibido (Onan, cap. 9) [ACOTADO]; ver los resultados de una prueba demorada (Janssen; S2D2) [HIPÓTESIS con apoyo parcial]; el error como material compartido de la clase (Stigler y Hiebert; Hiebert y Grouws, cap. 8) [HIPÓTESIS]; el esfuerzo con control percibido y meta valiosa (Inzlicht et al., 2018; Campbell et al., 2025; Pekrun, 2006) [HIPÓTESIS].
- E.4, el libro frente a su propia prueba (P): recorre los cinco criterios de refutación de la tesis y dice en qué estado está cada uno; usa la réplica fallida de los violinistas de Berlín (cap. 11) como ejemplo de cómo cae un hallazgo famoso; deja la agenda abierta: réplicas independientes de Kardas y O'Brien; estudios que midan si el video optimizado para retención enseña menos; ensayos con IA con evaluación demorada y sin herramienta; evidencia de aula latinoamericana; evidencia directa de la ilusión con tutoriales de programación [B·§5; F·§3.7; E·§3.9]. Imagen de cierre (D): el instructor de esquí de Stanley y Williamson, retomado del cap. 2, que sabe cómo se hace una pirueta que no puede hacer y sabe que no puede. El libro le propone al lector parecerse al instructor: saber con precisión qué todavía no sabe hacer, como punto de partida para practicarlo [A·A2, VERIFICAR formulación exacta].

**Matiz, límite o contrapunto.** El epílogo evita la promesa de autoayuda: los apoyos de E.3 tienen efectos chicos o todavía sin medir, y varios son hipótesis; el texto lo dice con las cifras. La escena de Stigler ilustra una cultura de aula y no prueba una causa.

**Aplicación o transferencia.** Decisión que cambia, de persistencia: seguir o abandonar se decide con el tablero de lo que queda, y la sensación de la sesión pasa a ser un dato más. Dos páginas finales, una para el aprendiz autónomo y otra para docentes y formadores, con la secuencia completa del libro y la marca de evidencia de cada paso: (1) predecir; (2) mirar una vez; (3) intentar con la herramienta en la mano; (4) volver al recurso buscando el error; (5) recuperar y mezclar en días distintos; (6) retirar la ayuda de a un paso; (7) evaluarse sin ayuda y con demora; (8) comparar con la predicción.

**Cierre.** El libro termina pidiéndose a sí mismo lo que le pidió al lector: comparar la confianza con una prueba.

---

## 6. Tabla anti-repetición

Regla: cada estudio o concepto es evidencia principal en un solo capítulo; en los demás se retoma en una o dos frases, con remisión.

| Estudio o concepto | Evidencia principal en | Solo se retoma en |
|---|---|---|
| Kardas y O'Brien (2018), seis experimentos | 1 | Intro, 3.4, 5, 12, epílogo |
| Jordan et al. (2022), aterrizar un avión | 1 | 3.4 |
| Calvo-Merino et al. (2005), repertorio motor | 1 | 5 |
| H.M., Scoville y Milner, Milner (1962), Corkin | 2 | 8 |
| Ryle, Stanley y Williamson, instructor de esquí, Polanyi | 2 | 4, epílogo |
| Packard y McGaugh (1996), ratas de Irvine | 2 | 9 |
| Fitts (1964); Anderson (1982) | 2 | 4, 10, 11 |
| Bayley et al. (2005), E.P. | 2 | — |
| Velocipedia y Lawson (2006) | 3 | — |
| Koriat (1997); Koriat y Bjork (2005) | 3 | 4, 7, 8, 12 |
| Rhodes y Castel (2008), letra grande | 3 | — |
| Kornell y Bjork (2009), sesgo de estabilidad | 3 | 7 |
| Rozenblit y Keil (2002); Mills y Keil (2004) | 3 | 4, 11 |
| Crawford y Ruscio (2021); Walker et al. (2024) | 3 | epílogo |
| Nelson y Dunlosky (1991), juicio diferido | 3 | 7, 12, epílogo |
| Disfluencia: Diemand-Yauman et al. (2011), Sans Forgetica | 3 | 9 |
| Sullivan et al. (2014); Yates et al. (2012) | 4 | 11 |
| De Groot; Chase y Simon (1973); Sala y Gobet (2017) | 4 | 10 |
| Newton (1990); Camerer et al. (1989); Birch y Bloom (2007) | 4 | — |
| Nathan y Koedinger (2000) | 4 | 11 |
| Hinds (1999) | 4 | 11 |
| Beilock y Carr (2001) | 4 | — |
| Carpenter et al. (2013) | 5 | 6.6, 12 |
| Deslauriers et al. (2019) | 5 | 7, 9, epílogo |
| Carrell y West (2010) | 5 | — |
| Doctor Fox (1973), solo nota | 5 | — |
| Observación útil (Shea et al., 2000; Ashford et al., 2006; Mattar y Gribble, 2005) | 5 | 11 |
| Hartmann et al. (2021) | 5 | 8 |
| McKay et al. (2022, 2024) | 5 | 10 |
| YouTube 2012; Covington et al. (2016) | 6 | 12 |
| Postman (1985) | 6 | — |
| Noetel et al. (2021) | 6 | Intro (I.4) |
| Fisher, Goddu y Keil (2015); Hamilton et al. (2023); Ward (2021) | 6 | 12 |
| Efecto Google y su réplica fallida | 6 | — |
| Stadler et al. (2024) | 6 | 12 |
| Regla de la asimetría | 6.6 | 7 a 12 |
| Roediger y Karpicke (2006a) | 7 | — |
| Karpicke y Roediger (2008) | 7 | — |
| Szpunar et al. (2013, 2014) | 7 | 5, 6 |
| Yang et al. (2021); Ruitenburg et al. (2026) | 7 (recuperación y espaciado); 9 (intercalado) | Intro (I.4) |
| Pan y Rickard (2018); Gereau et al. (2026) | 7 | — |
| Karpicke y Blunt (2011); Mayrhofer et al. (2023) | 7 | — |
| Agarwal (2019) | 7 | 11 |
| Cepeda et al. (2006, 2008) | 7 | 11 |
| Kapur (2009); Sinha y Kapur (2021); Loibl et al. (2024) | 8 | 10 |
| Preguntas previas (Richland et al., 2009; Pan y Carpenter, 2023) | 8 | 12 |
| Hipercorrección (Metcalfe) | 8 | — |
| Retroalimentación (Wisniewski et al., 2020; Kluger y DeNisi, 1996) | 8 | 11, 12 |
| Aprendizaje sin errores (Baddeley y Wilson, 1994); Cyr y Anderson (2015) | 8 | — |
| Heine et al. (2001); TIMSS (Stigler y Hiebert, 1999) | 8 | epílogo |
| D'Mello et al. (2014), confusión | 8 | 9 |
| Kornell y Bjork (2008), pintores | 9 | — |
| Rohrer et al. (2020) | 9 | — |
| Brunmair y Richter (2019) | 9 | — |
| Kerr y Booth (1978); Shea y Morgan (1979) | 9 | 11 |
| Kirk-Johnson et al. (2019); David et al. (2024a, 2024b) | 9 | 12, epílogo |
| McDaniel y Butler (2011); regla de la dificultad deseable | 9 | 10, 12 |
| Onan et al. (2022); Janssen et al. (2023); S2D2 | 9 | epílogo |
| Campbell et al. (2025), Estudio 4 | 9 | 12 |
| Lister et al. (2004) | 10 | — |
| Carga cognitiva (Sweller); Cowan (2001) | 10 | 11 |
| Ejemplo resuelto (Sweller y Cooper, 1985; Barbieri et al., 2023) | 10 | 11, 12 |
| Alfieri et al. (2011); Kirschner, Sweller y Clark (2006) | 10 | — |
| Reversión por pericia (Kalyuga et al., 2001; Tetzlaff et al., 2025) | 10 | 11, 12 |
| Tutorial como ejemplo resuelto degradado | 10.6 | 11, epílogo |
| Hipótesis de la guía (Winstein y Schmidt, 1990) | 10 | 11 |
| Wood, Bruner y Ross (1976); Smit et al. (2025) | 11 | — |
| Desvanecimiento (Renkl et al., 2002; Salden et al., 2009) | 11 | 12 |
| Collins, Brown y Newman (1989) | 11 | — |
| Hinds et al. (2001), instrucciones para un circuito | 11 | — |
| Parsons, PRIMM, submetas (Margulieux et al., 2020) | 11 | 12 |
| Wineburg (1991); Sozio et al. (2024) | 11 | 4, 10 |
| Macnamara et al. (2014); Macnamara y Maitra (2019); Debatin et al. (2021) | 11 | epílogo |
| Ericsson, Chase y Faloon (1980), solo nota | 11 | — |
| Bastani et al. (2025) | 12 | Intro (diseño sin cifras), 6 (puente) |
| Kestin et al. (2025); De Simone et al. (2025); Tutor CoPilot | 12 | — |
| Shen y Tamkin (2026); Lehmann et al.; Darvishi et al. (2024); Fan et al. (2025) | 12 | — |
| Wang y Fan (2025), retractado; Kosmyna et al. (2025) | 12 | — |
| Budzyń et al. (2025); Bainbridge (1983) | 12 | epílogo |
| Stigler y el cubo | epílogo | — |
| Mentalidad de crecimiento (Yeager et al., 2019); pertenencia (Walton) | epílogo | — |

---

## 7. Tabla de cobertura

### Bloques temáticos

| Bloque | Capítulo sede | Tratamiento secundario |
|---|---|---|
| A. Epistemología y sistemas de memoria | 2 | 1 (Exp. 5 como saber qué sin saber cómo), 4 (automatización), 8 (aprendizaje sin errores), 10 y 11 (proceduralización y transición), epílogo (instructor de esquí) |
| B. Metacognición y fluidez | 1, 3 | 5 (fluidez del instructor), 6 (inflación por búsqueda), 7 (predicciones y relectura), 9 (esfuerzo como señal), 12 (calibración con IA) |
| C. Asimetría experto-principiante | 4 | 5 (orador pulido), 11 (aprendizaje cognitivo, Hinds et al., 2001, práctica deliberada) |
| D. Carga cognitiva y andamio que se vuelve muleta | 10, 11 | Intro (tutorial hell), 8 (fracaso productivo), 12 (IA como andamio que no se retira) |
| E. Dificultades deseables | 7, 8, 9 | 3 (disfluencia que no enseña), 5 (Szpunar retomado), 11 (desvanecimiento con recuperación) |
| F. Ecosistema de baja fricción e IA generativa | 6, 12 | Intro, recuadro "Eje IA y aula" en cada capítulo, epílogo |

### Protocolo de rigor

| Punto | Dónde aparece | Momentos de mayor peso |
|---|---|---|
| 1. Estado de replicación y tamaños de efecto | Línea 1 del recuadro en los 12 capítulos; contrato de lectura en I.4; E.4 | Réplicas fallidas narradas como parte del relato: efecto político de la ilusión explicativa (3), maldición del conocimiento (4), efecto Google (6), Karpicke y Blunt (7), Loibl (8), contingencia de Wood (11), violinistas (11), Wang y Fan retractado (12) |
| 2. Condiciones de frontera | Línea 2 del recuadro en los 12 capítulos | Regla de la dificultad deseable (9); umbral del ejemplo resuelto (10); salvaguardas de la IA (12) |
| 3. Tres terrenos (motor, resolución estructurada, humanidades) | Línea 3 del recuadro en los 12 capítulos, con un ejemplo de autodidacta | Motor con evidencia directa de la ilusión (1, 2, 9); resolución estructurada con la evidencia de aula más fuerte (7 a 10); humanidades en 3, 7 y 11.5, con la base más angosta declarada |
| 4. Tensión motivacional | Línea 4 del recuadro en los 12 capítulos | Evidencia propia en 1 (la confianza que se desinfla), 5 (Deslauriers), 7 (preferencia por releer), 8 (fallar en público, retroalimentación sobre la persona), 9 (mecanismo y persistencia), 11 (submetas y abandono), 12 (Campbell), epílogo (intervenciones a escala) |

### Eje transversal de IA generativa y traducción a secundaria

| Capítulo | Lo que la IA cambia | Pregunta concreta (D) | Traducción a secundaria |
|---|---|---|---|
| Intro | Anuncio del ensayo de Turquía, sin cifras | — | — |
| 1 | Demostración sin cuerpo | ¿Qué parte no puedo saber hasta intentarlo? | Predicción anotada antes de usar el asistente |
| 2 | Saber qué a pedido | Otro formato y corrección después del intento | Variantes de formato del ejercicio trabajado |
| 3 | Respuesta a la vista | Preguntame cómo creo que funciona | Cerrar la ventana y reconstruir por escrito |
| 4 | Explicación comprimida | Preguntame qué sé y marcá las decisiones | Dos versiones, principiante y experto |
| 5 | Orador sin tropiezos | Mostrame un camino que se equivoque y corrija | Explicación fluida frente a la de un compañero |
| 6 | Respuesta sin costuras | ¿De dónde sale y qué lo contradice? | Buscador frente a asistente con defensa oral |
| 7 | Recuperación salteada | Cinco preguntas, de a una | Asistente como generador de preguntas y calendario |
| 8 | Ventana del error cerrada | Decime dónde está el error sin la solución | Respuesta y confianza antes de consultar |
| 9 | Práctica en bloque | Diez problemas mezclados sin rótulo | Series mezcladas con el procedimiento revelado después |
| 10 | Ejemplos completos infinitos | Un ejemplo y uno igual con pasos en blanco | Asistente en la fase de ejemplo, retirado en la de problema |
| 11 | Andamio sin retiro | En cada ronda, un paso menos | Cuatro clases con apoyo decreciente |
| 12 | Sustituir o complementar | La pista más chica que me destrabe | Secuencia de cuatro pasos con prueba demorada |

---

## 8. Riesgos de la arquitectura y cómo se mitigan

Los tres primeros son los principales.

**R1. El ancla del arco es frágil.** El recorrido arranca en Kardas y O'Brien (2018), seis experimentos de un solo laboratorio, sin réplica directa independiente localizada y con tamaños de efecto por experimento sin cotejar [B·B1; G·t9; H·§10.4].
- Mitigación 1: búsqueda de trabajos que citan el artículo y de réplicas antes de escribir el cap. 1 [G·F17].
- Mitigación 2: la tesis descansa en una convergencia y el texto lo dice desde la introducción. El cap. 1 suma a Jordan et al. (otro laboratorio); el cap. 3, el sesgo de previsión, la ilusión explicativa y el juicio por fluidez; el cap. 5, Carpenter, Deslauriers y Carrell y West; el cap. 6, la línea de Fisher con réplica independiente.
- Mitigación 3, plan alternativo: si la réplica falla, el cap. 1 abre con Roediger y Karpicke (2006a) o con Carpenter et al. (2013), y Kardas y O'Brien pasa a formar parte del relato de rigor, como el efecto Google en el cap. 6. El criterio de refutación 1 se declara cumplido en E.4.

**R2. Escenas con datos sin verificar.** Varias aperturas tienen elementos en [VERIFICAR]: el lugar y la muestra del moonwalk, el lugar y el año de las sesiones de Milner, las cifras de Newton, todo el doctor Fox, los nombres de los pintores, la redacción de Postman, el N y los bloques de Wood et al., el oficio de los aprendices de Kalyuga y el carácter retrospectivo del relato de Stigler.
- Mitigación 1: regla de escritura. Una escena se narra solo con sus elementos confirmados, y el dato pendiente queda fuera del texto hasta cotejarlo.
- Mitigación 2: cada capítulo tiene una escena de reemplazo dentro de su propio material:

| Capítulo | Escena de apertura | Reemplazo si la apertura cae |
|---|---|---|
| Intro | Voces del purgatorio de los tutoriales [CONFIRMADO: existencia] | Lister et al. (2004), adelantado [CONFIRMADO: referencia] |
| 1 | Moonwalk [VERIFICAR lugar y N] | Truco del mantel, Exp. 1 [CONFIRMADO el patrón y N = 1.003] |
| 2 | Estrella en el espejo [VERIFICAR lugar y año] | Las ratas de Irvine [CONFIRMADO] |
| 3 | Velocipedia y Lawson [CONFIRMADO lo central] | El cierre de Rozenblit y Keil [CONFIRMADO el procedimiento general] |
| 4 | Tres cirujanos [CONFIRMADO la referencia] | Docentes que apuestan por la ecuación [CONFIRMADO] |
| 5 | Gatos calicó [CONFIRMADO] | Semana 12 en Harvard [CONFIRMADO; VERIFICAR N] |
| 6 | YouTube 2012 [CONFIRMADO: prensa] | Buscar e inflar la autoevaluación, Fisher et al. [CONFIRMADO] |
| 7 | St. Louis, 2006 [CONFIRMADO] | Mapas conceptuales de Purdue [CONFIRMADO] |
| 8 | Singapur [CONFIRMADO] | Preguntas antes de leer (Richland et al.) [E·f15] |
| 9 | Doce pintores [CONFIRMADO lo esencial] | Prueba sorpresa en Florida [CONFIRMADO] |
| 10 | Lister et al. [CONFIRMADO; VERIFICAR cifras] | Aprendices de Kalyuga [CONFIRMADO diseño y resultado] |
| 11 | Pirámide y réplica de Utrecht [CONFIRMADO] | Instrucciones para un circuito (Hinds et al.) [CONFIRMADO] |
| 12 | Aulas de Turquía [CONFIRMADO] | Physical Sciences 2 (Kestin) [CONFIRMADO lo central] |
| Epílogo | El cubo en el pizarrón [CONFIRMADO; relato de un observador] | Los pinos en la mano (Exp. 6) [CONFIRMADO: resumen] |

**R3. Superposición de la Parte III con *Make It Stick* y *How We Learn*.** Roediger y Karpicke, Kornell y Bjork y probablemente Kerr y Booth figuran en esas obras [H·2.1, VERIFICAR].
- Mitigación 1: la Parte III se cuenta desde el tutorial (cada dificultad se presenta como la fricción que el recurso pulido quitó, empezando por "pausar el video" en 7.4) y con datos que esas obras no tienen: tamaños de aula de Ruitenburg et al. (2026), heterogeneidad del intercalado por material, la crítica de Gereau et al. (2026), la transferencia que puede ser nula tras corregir sesgo, la retroalimentación que empeora el desempeño en más de un tercio de las intervenciones y la evidencia sobre el esfuerzo como mala señal.
- Mitigación 2: las bolsitas de Kerr y Booth quedan dentro del cap. 9, que abre con los pintores y apoya el aula en Rohrer et al. (2020).

**R4. Obsolescencia del eje de IA.** Un capítulo atado a herramientas concretas caduca rápido [H·§6, §10.5]. Mitigación: la IA aparece como el caso más reciente de una asimetría vieja (Postman, buscador, video); los principios de 12.6 se formulan con independencia del producto; los modos comerciales y sus fechas van en recuadros; los preprints se citan con versión y fecha de consulta.

**R5. Encasillamiento contra las pantallas.** El tono "anti-pantallas" coloca al libro junto a Horvath y hereda la crítica de ludita [H·§10.6]. Mitigación: el cap. 6 muestra que el video suma como complemento (Noetel) y el cap. 12 da el mismo espacio a Kestin, De Simone y Tutor CoPilot que a Bastani, con propuestas de diseño que usan la tecnología. I.6 declara el límite.

**R6. Deriva hacia el recetario.** El campo de decisión, tomado de la propuesta por decisiones, puede empujar el libro hacia el estante de manuales de estrategias. Mitigación: la decisión queda dentro del campo de aplicación, después del mecanismo y del contrapunto; cada decisión lleva su marca de evidencia y su forma; los títulos de capítulo conservan la escena.

**R7. Base empírica angosta en humanidades y en programación.** Mitigación: la línea 3 del protocolo marca en cada capítulo lo que es [HIPÓTESIS]; las piezas con más respaldo para humanidades (Agarwal, 2019; Rozenblit y Keil sobre explicaciones causales; Sozio et al., 2024; Brunmair y Richter con textos expositivos; Wineburg, pendiente de verificación) se concentran en los caps. 3, 7 y 11.5. La ausencia de estudios directos sobre tutoriales de programación se declara como agenda en E.4.

**R8. Uso excesivo de la neurociencia.** H.M., neuronas espejo y resonancia motora invitan a la sobreinterpretación, y la crítica de Bowers ya pesa sobre el estante [H·§10.3]. Mitigación: la psicología cognitiva es la base; cada afirmación neural lleva su nivel, y el cap. 2 desarma las distorsiones del caso H.M. y de las neuronas espejo.

**R9. Deriva hacia la autoayuda en la tensión motivacional.** Mitigación: la motivación se trata con evidencia en ocho lugares del libro y cada intervención lleva su tamaño (mentalidad de crecimiento entre nulo y pequeño; una décima de punto en un promedio de 4; pertenencia con efectos chicos a escala), sin promesas de productividad.

**R10. Densidad del cap. 12.** Seis subcapítulos y muchos estudios pueden volverlo un catálogo. Mitigación: una escena y un hilo (sustituir o complementar); los estudios secundarios pasan a notas; los números que circulan se agrupan en 12.4.

**R11. Dos públicos con necesidades distintas.** Las obras para docentes y las de autoformación se venden en estantes distintos [H·§10.7]. Mitigación: hilo narrativo común, secciones aplicadas separadas para el aprendiz autónomo y para el docente o formador en cada capítulo, ejemplos de autodidacta en la línea de tres terrenos (programación, música, oficios, idiomas, universidad) y las dos páginas finales del epílogo.

**R12. Competidor sin traducir.** Si *Get Better at Anything* se traduce antes de la salida, el esquema "ver, hacer, retroalimentación" pierde novedad [H·§6, §10.1]. Mitigación: la diferencia descansa en la asimetría (Parte II), en la confianza como variable medida, en el aula de secundaria y en la voz rioplatense; el libro cita a Young y lo discute de manera explícita.

### Verificación previa a la escritura, por orden de prioridad (P)
1. Réplicas o citas críticas de Kardas y O'Brien (2018); N y tamaños de los Exps. 3 a 6 [B·B1; G·F17].
2. Bastani et al. (2025): sesiones, tipo de escuela y si el grupo con tutor quedó igual al control en el examen [F·F3.1].
3. Deslauriers et al. (2019): N y recomendación exacta sobre avisar a los estudiantes [B·B15].
4. Smit et al. (2025) y Wood et al. (1976): año de recolección; N y número de bloques del original [D·f20, f21].
5. Nota de retractación de Wang y Fan (2025) y versión vigente de los preprints de Shen y Tamkin, Lehmann et al. y Kosmyna et al. [F·F3.2, F3.3, F3.8, F3.16].
6. Lugar y año de las sesiones de Milner con H.M. [A·B2].
7. Szpunar et al. (2013, 2014): referencias y resultados [B·B22].
8. Newton (1990): cifras en la fuente primaria [C·B2].
9. Postman (1985): redacción de los mandamientos, capítulo y página [F·F1.3].
10. Stanley y Williamson (2001): formulación exacta del ejemplo del instructor de esquí [A·A2].
11. Disponibilidad de los títulos de la lista corta en la Agencia Argentina del ISBN, WorldCat, Google Books y Dialnet [H·§9; V4].

---

## 9. Lista corta de títulos

Criterios: evitar "cómo aprendemos" y "aprender a aprender" por saturación confirmada [H·§9, §10.2]; evitar "Fricción" (saturado) y "El atajo" (posible choque con Cristianini) [V4]; descartar *La ilusión de saber* por cercanía conceptual con *The Knowledge Illusion* y *El espejismo de la fluidez* por su cercanía con *La sensación de fluidez*, de Cubeiro [V4]. Una búsqueda web sin resultados no prueba que el título esté libre; todos requieren el chequeo del punto 11 de la lista de verificación.

| # | Título y subtítulo | Estado de chequeo | Justificación |
|---|---|---|---|
| 1 | *Ver no alcanza. Por qué mirar cómo se hace algo deja más confianza que destreza* | Sin búsqueda específica [V4] | Nombra el fenómeno en tres palabras con voz rioplatense, y el subtítulo enuncia la tesis de manera verificable. |
| 2 | *Saber qué, saber cómo. La distancia entre entender una explicación y poder hacerlo* | Sin libro homónimo localizado [V4] | Toma la distinción de Ryle que organiza la Parte I y la vuelve legible para el docente y para el autodidacta. |
| 3 | *Después del tutorial. La ciencia del paso de mirar a hacer, para quien aprende y para quien enseña* | Sin libro homónimo localizado [V4] | Ubica al lector en el momento exacto en que el libro le sirve y declara los dos públicos en el subtítulo. |
| 4 | *La trampa del tutorial. Lo que la ciencia cognitiva sabe sobre la ilusión de aprender mirando* | Sin libro homónimo localizado [V4] | Usa el punto de partida del encargo y promete evidencia, sin promesas de resultado. |
| 5 | *El andamio y la muleta. Cómo se retira la ayuda para que alguien aprenda a hacerlo solo* | Sin búsqueda específica [V4] | Condensa la pregunta de transferencia en una imagen material que recorre la Parte IV y el capítulo de IA. |
| 6 | *Veinte veces el mismo paso. Lo que mirar enseña, lo que deja afuera y qué hacer con la diferencia* | Sin búsqueda | Abre con la escena del experimento ancla y adelanta el equilibrio del libro entre lo que la observación da y lo que le falta. |
| 7 | *La estrella en el espejo. Memoria, fluidez y la ilusión de saber hacer* | Sin búsqueda | Imagen literaria con respaldo científico (H.M.), que conecta la neuropsicología clásica con la trampa del tutorial. |
| 8 | *Lo que el video no te enseña. Tutoriales, inteligencia artificial y la parte del aprendizaje que no se puede mirar* | Sin búsqueda específica [V4] | Habla al público ampliado con el objeto que usa todos los días e incluye el eje de IA sin sensacionalismo. |
