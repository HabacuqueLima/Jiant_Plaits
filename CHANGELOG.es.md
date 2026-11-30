# Historial de cambios de JIANT FM

Firmware personalizado para el M-VAVE FM-1, de Juan Jiant. Primero la versión más nueva.

**Estado de cada versión**

| Versión | Fecha | Estado |
| --- | --- | --- |
| **V10.8.76** | 2026-11-30 | **Pública** |
| **V10.8.75** | 2026-11-30 | **Pública** (ahora clásica) |
| **V10.8.74** | 2026-11-28 | **Pública** |
| **V10.8.73** | 2026-11-28 | **Pública** |
| **V10.8.72** | 2026-11-28 | **Pública** |
| V10.8.49 … V10.8.71 | 2026-11-26 … 11-28 | Beta |
| **V10.8.48** | 2026-11-25 | **Pública** |
| V10.8.43 … V10.8.47 | 2026-11-25 | Beta |
| **V10.8.42** | 2026-11-25 | **Pública** |
| V10.8.26 … V10.8.41 | 2026-11-24 | Beta |
| **V10.8.25** | 2026-11-24 | **Pública** |
| V10.8.22 … V10.8.24 | 2026-11-23 | Beta |
| **V10.8.21** | 2026-11-23 | **Pública** |
| V10.8.1 … V10.8.20 | 2026-11-21 … 11-23 | Beta |
| **V10.7.81** | 2026-11-21 | **Pública** |
| V10.7.59 … V10.7.80 | 2026-11-19 … 11-21 | Beta |
| **V10.7.58** | 2026-11-19 | **Pública** |
| V10.7.57 | 2026-11-19 | Beta |
| **V10.7.56** | 2026-11-19 | **Pública** |
| **V10.7.45** | 2026-11-17 | **Pública** |
| **V10.7.44** | 2026-11-17 | **Pública** |
| **V10.7.43** | 2026-11-17 | **Pública** |
| **V10.7.42** | 2026-11-15 | **Pública** |
| **V10.7.41** | 2026-11-15 | **Pública** |
| V10.7.40 | 2026-11-15 | Beta |
| **V10.7.39** | 2026-11-15 | **Pública** |
| **V10.7.38** | 2026-11-15 | **Pública** |
| V10.7.24 … V10.7.37 | 2026-11-13 … 11-15 | Beta |
| **V10.7.23** | 2026-11-13 | **Pública** |
| **V10.7.22** | 2026-11-13 | **Pública** |
| V10.7.18 … V10.7.21 | 2026-11-11 … 11-12 | Beta |
| **V10.7.17** | 2026-11-10 | **Pública** |
| **V10.7.16** | 2026-11-10 | **Pública** |
| V10.7.7 … V10.7.15 | 2026-11-09 … 11-10 | Beta |
| **V10.7.6** | 2026-11-09 | **Pública** |
| V10.6d … V10.7.5 (menos V10.6z2) | 2026-11-06 … 11-09 | Beta |
| **V10.6z2** | 2026-11-07 | **Pública** |
| **V10.6c** | 2026-11-03 | **Pública** (la última pública antes de este ciclo) |

Si venís de la **V10.8.48**, la V10.8.72 de abajo resume todo lo nuevo. Si venís de la **V10.6c**, leé todo hasta la V10.6c. Si venís de la **V10.6z2**, leé hasta la V10.6z3.
Antes de instalar, revisá los apartados **Compatibilidad**.

> **Sobre los números de versión.** Antes de la V10.6c las versiones iban V10.1, V10.2 … V10.61. Con la V10.6c arrancó
> otra numeración: V10.6c, V10.6d … V10.6z, V10.6z2 … V10.6z10, después V10.7, V10.7.1 … V10.7.5. La **V10.6** y la
> **V10.7** del 31 de octubre de 2026 son versiones mucho más viejas con el mismo nombre. Están en "Versiones anteriores",
> al final.

---

## V10.8.76 — PRESETS avisa cómo llegar a los pasos 17–64 (2026-11-30)

- En las páginas SEQ con la ventana de 16 pasos (STEP, la grilla de DRUM …), una pista con LEN mayor que 16 muestra **PRESETS: STEPS 1-16 OF 64** (el tramo visible), las primeras tres veces después de prender. PRESETS mueve el cursor de pasos: así se llega a los pasos 17–64.
- Manual: la fila de PRESETS lo explica.

---

## V10.8.75 — MATH › ALGO USER, una fórmula propia en cada pista MATH (2026-11-30)

- MATH › ALGO **USER**: cada pista MATH puede tener una fórmula propia, escrita o generada (siete familias, Caos 0–100) en la pestaña MATH del editor, escuchada ahí y mandada a la pista; el editor pone ALGO USER y el WAVE. Es el formato de fórmulas de JIANT BYTE: una fórmula INT suena como bytebeat en las ondas BYTE, una FIX como floatbeat en FLOAT. JIANT Studio tiene lo mismo en CREAR › Proyecto › SONIDO.
- Límites: hasta 64 bytes por fórmula (una pila de 12; `ph()` `lp()` `hp()` `eu()` y las llamadas de FUNC de BYTE no están), se calcula a lo sumo 11.025 veces por segundo, hasta 4 voces USER a la vez entre todas las pistas (una quinta apaga de a poco la más vieja).
- En el equipo el primer valor de ALGO es **USER**, antes de B01 / F01, en una pista que tiene una fórmula; una pista sin fórmula queda como antes.
- La fórmula se guarda con el proyecto (UNDO y los backups la llevan; CLEAR PROJECT la borra), no en el preset: un preset de usuario guarda ALGO USER y toca la fórmula de la pista. Un firmware anterior a la V10.8.75 abre ALGO USER como B01, sin la fórmula.
- Arreglo: MATH en B33–B48 / F33–F48 ahora se guarda; el guardado del proyecto fallaba con **SAVE FORMAT ERROR 4**, y un preset de usuario las cargaba como B01.
- Arreglo: sin click cuando se corta el audio en la pantalla de crash, al entrar en modo de actualización o en el reinicio después de una actualización.
- La CPU, como en la V10.8.74 salvo que suene USER. Protocolo del editor 1.5: FORMULA (100), tag 45 de INFO, ALGO −4 = USER (web/EDITOR_PROTOCOL.md).

---

## V10.8.74 — FX › GATE, el gate de la reverb y el del delay en una página propia (2026-11-28)

- FX › GATE, la tercera página de REVERB, entre REVERB 2 y CHORUS (11/21 en la cadena de FX): KNOB 1 **REV** el gate de la reverb, KNOB 2 **DLY** el del delay, 0–127 cada uno; KNOB 3 y KNOB 4 quedan vacíos. Son los mismos dos valores de antes, ahora a mano con SELECT.
- OCT+ mantenido + KNOB 4 en FX › REVERB o FX › DLY los sigue girando; su ayuda en el pie, **HOLD: K4 GATE**, ya no está.
- Los proyectos, los parámetros del editor y el sonido no cambian.

---

## V10.8.73 — La zona extrema del OTT para bajos de dubstep (2026-11-28)

- FX › OTT: el DEPTH 85–100 es una zona extrema nueva para bajos ultra comprimidos y saturados. Los dos umbrales suben hasta 9 dB, el drive al soft clip llega a +18 dB, la mitad negativa recibe 3 dB menos (un gruñido asimétrico) y el release es un cuarto más rápido; suena unos 3 dB más fuerte pasando 80 y nunca pasa de −0,3 dBFS.
- De 0 a 80 el DEPTH suena igual que en la V10.8.72, muestra por muestra. El generador usa como mucho 78, así que sus piezas suenan como antes.

---

## V10.8.72 — SEQ EDIT, OTT, RESOUND, VISUAL y un generador de JIANT BYTE (2026-11-28)

Incluye las betas V10.8.49 a V10.8.71. Si venís de V10.8.48, esto es todo lo nuevo.

**Compatibilidad**
- Los proyectos con LIFE **PUMP** abren con ese valor en **STEREO** (PUMP ya no está). Todas las profundidades de LIFE suenan igual hasta 60 y crecen por encima (unas 2,5 veces en 100): un proyecto con LIFE arriba de 60 suena más fuerte.
- Los proyectos guardados antes de **V10.7** ya no se convierten en el FM-1: LOAD dice **OLD PROJECT: OPEN IN STUDIO** y el slot queda como estaba (nunca se borra). Abrilo en JIANT Studio, que lo convierte.
- Los ajustes globales de Felucca anteriores a JIANT 0.6 (**PER1 / PER2**) ya no se migran: los ajustes arrancan por defecto una vez.
- **SEQ EDIT** reemplaza el mapa de teclas de SEQ TOOLS (SEQ mantenido, abajo): STRETCH, SQUEEZE y REPEAT ahora son ACTIONs, y B3–E4 eligen los compases 1–4.
- Una ruta de la matriz MOD por debajo de −100 % no abre en V10.8.50 o anteriores. Los proyectos y presets de antes de V10.8.71 abren con OTT apagado; los guardados con V10.8.71 abren con el TIME de OTT de cada pista 24 más abajo (su 72 de fábrica entra como el nuevo 48 de fábrica), y OTT en sí es mucho más duro que en V10.8.71.
- Protocolo del editor **1.4** (OTT por TRACK_PARAM y DESC, la biblioteca de proyectos 95–97): los clientes viejos siguen andando.
- Hacé un respaldo de tus proyectos antes de actualizar.

**Secuenciador**
- **SEQ EDIT** (SEQ mantenido en una página de SEQ): el roll con la selección; KNOB 1 START, KNOB 2 END (A3: MOVE / WIDTH), KNOB 3 la ACTION, KNOB 4 su cantidad; **OCT+** (o D5) la hace sobre la selección, o sobre toda la secuencia si no hay ninguna (**OCT−** o G3: ALL STEPS). ACTIONs: STRETCH, SQUEEZE, REPEAT, NUDGE, ROTATE, SHIFT, REVERSE, DUP, COPY, PASTE, CLEAR, CLR AUTO, CLR STEP, VEL RND, NOTE RND, HUMANIZE, TRANSP, OCTAVE, THIN, INVERT, STUTTER, ARP, MUTATE, **GEN** (el generador de la pista solo dentro de la selección, KNOB 4 el género) y **RANDOM** (notas de la escala en una grilla de 1/4 … 1/32; en DRUM, golpes).
- Teclas en SEQ EDIT: F3 CLEAR · G3 ALL · A3 MOVE · B3–E4 BAR 1–4 · F4 CLR AUTO · G4–B4 CLR / REV / FILL del carril (DRUM) · C5 DUP · D5 DO IT · E5 COPY · F5 PASTE · G5 CLR STEP; negras C#5 / D#5 **NUDGE** < / > (micro-tiempo, 4/64 por toque), **F#5 UNDO / REDO** de la última edición.
- Teclas de paso mantenidas en el roll eligen un rango; mantenidas + EDIT lo borran. COPY / PASTE / DUP / CLEAR dicen los pasos ("DUP 9-12").

**Efectos y sonido**
- **FX › OTT**, la cuarta página de FX › TRACK (de JIANT BYTE): un compresor de dos bandas hacia arriba y hacia abajo en cada pista: **DEPTH** (0 apagado: no gasta CPU, la pista como antes), **TIME**, **UP/DN**, **X-OVER**. LOW y HIGH se dibujan con su ganancia; el ECO de HOME marca la pista con OTT prendido. Se guarda con el proyecto y con los presets de usuario.
- V10.8.72: un OTT mucho más duro: hasta +36 dB de subida hacia −18 dBFS, 20:1 arriba de −22 dBFS, las dos bandas empujadas con hasta +9 dB a un recorte suave (nunca por encima de −0,3 dBFS); DEPTH al cuadrado hasta 70 y más empinado arriba; TIME 48 de fábrica (era 72), así bombea con el bombo. DEPTH en 0 sigue siendo, bit a bit, la pista sin él.
- V10.8.72: el generador pone OTT en los géneros electrónicos: la batería y el bajo con DEPTH 40 (HOUSE, DEEP HOUSE; MINIMAL TECHNO solo el bajo), 44 (TECH HOUSE, TRIBAL, REGGAETON, IDM GLITCH, la tirada synth de TECHNO ROCK), 48–54 (DRUM & BASS, ELECTRO, BREAKBEAT, DEMBOW, ELECTRO METAL, el trap, el drill y el pluggnb de HIP HOP, HARD TECHNO, EBM, BAILE FUNK) o 60 (HARD BASS, PHONK, DUBSTEP), 4 más con MOOD DANCE; en una semilla de cada dos, el lead con 60–78. Tres pistas como mucho, nunca los pads; nada en los géneros acústicos y orgánicos, en el boom bap y el lofi de HIP HOP, en el rock de TECHNO ROCK, en EXPLORE ni con MOOD CALM. RESOUND lo pone o lo saca en las pistas a las que les da sonidos nuevos. El mismo OTT en todas las secciones.
- V10.8.72: **DIST TYPE** suma los efectos de fórmula de JIANT BYTE: **6 RING**, **7 STEPS**, **8 XOR**, **9 WOB**, **10 SFOLD**, **11 SAT** (DIST su cantidad; TONE y NOISE como en los otros). SOFT … AMP siguen en 0–5: los proyectos viejos suenan igual.
- **MATH WAVE SYNC**: el ritmo de la fórmula enganchado al tempo, cada tecla el mismo patrón transpuesto; con SYNC, la KNOB 8 es **LOOP** (OFF, 4 BAR … 1/32) y el patrón se repite clavado al compás. Preset nuevo **BYTE SYNC**.
- **AMOUNT** de la matriz MOD hasta ±200 % (100 % recorre todo el rango). DRUM-X tiene un solo GAIN (el de LEVEL); los kits suenan como antes.

**Temas, sonidos y guardado**
- **RESOUND** (GLO + A4): sonidos nuevos para cada pista según su rol, con las notas, los pasos y el tema intactos ("RESOUND #seed"); GLO + G4 devuelve los sonidos.
- **SAVE pregunta antes de pisar** una parte con música (**OVERWRITE A?**: OCT+ sí, OCT− no); **GLO + G4** deshace el guardado. Guardar un borrador del generador lo vuelve ese proyecto; RESTORE LAST lo sigue.
- El generador toma lo de JIANT BYTE: plantillas de tema por género (de dos a cinco minutos, con fills), cada sección con su automatización (el tono del kit en la subida, redobles, tiros de delay, stabs, pads más lentos en el break), el timbre que se mueve en cada sección, pregunta y respuesta y el corte de EXPLORE, NEO CLASSIC sin batería; ninguna pieza pasa de −1 dBFS antes del master.

**HOME y pantallas**
- Vuelve **HOME › MACROS** (tercera página de ECOSYSTEM): KNOB 1–4 M1–M4, **HOME + SELECT** DICE MACROS (con UNDO).
- **LIFE**: la KNOB 3 es **STEREO** (antes PUMP): cada pista se mueve en el campo estéreo según sus vecinas.
- **HOME › VISUAL** (segunda página de BEING): una imagen a pantalla completa hecha con las propias gráficas de FM (FX, ENV, LFO, ECO, las criaturas, el morph de ANIMAL), deformadas, repetidas y rotas por el tema; KNOB 1 DENSITY, 2 WOBBLE, 3 PALETTE, 4 REACT, OCT+ una nueva. Le cede el lugar al sonido y no gasta nada fuera de su página; V10.8.72 dibuja todos los cuadros, con menos puntos cuando el sonido está cargado (unos 20 cuadros por segundo donde dibujaba 3 a 7). **MENU › DISPLAY › SAVER** (OFF, 1, 3, 5, 10 MIN; 3 por defecto) la muestra después de ese tiempo sin tocar nada.
- **MENU › DISPLAY › PANEL** (AUTO / A / B) para la pantalla de los FM-1 vendidos desde fines de 2026 (B sin probar en ese equipo); OCT− + SAVE mantenidos al encender fuerzan A.
- Las páginas sin gráfico muestran su nombre grande (LIFE, MACROS, GLOBAL, KEY SPLIT, LEVEL, PUNCH IN, las de CLAY); al girar una perilla el pie la dice entera con su página ("LIFE STEREO 100 %"). Más carteles (mutes, ROOT, QUANTIZE, RESTART, PROJECT n).
- Las criaturas redibujadas con un solo motor (el caracol de PHASE y la oruga de MATH como los originales, círculos que ondulan). Se fueron para hacer lugar: la cara de números grandes, las líneas AUDIO LOAD de ABOUT, la curva de RAMP y la curva del EQ.

**Conexiones y CPU**
- La biblioteca de proyectos de Studio: listar, renombrar en vivo, copiar, mover y borrar proyectos desde JIANT Studio.
- El USB MIDI HOST acepta más teclados y reintenta la conexión antes de decir NOT USB MIDI.
- Menos CPU (la técnica de JIANT BYTE: más del sonido en RAM, la tabla del resampler USB a la mitad), con el sonido igual bit a bit.

## V10.8.71 — OTT en cada pista (2026-11-28, beta)

- **FX › OTT** (cuarta página de FX › TRACK, de JIANT BYTE): DEPTH, TIME, UP/DN, X-OVER; en DEPTH 0 no gasta CPU. El ECO de HOME marca la pista con OTT. Protocolo del editor 1.4. El mapa de GLO nombra A4 **RESOUND**.

## V10.8.70 — cada sección con su automatización (2026-11-28, beta)

- El generador, de JIANT BYTE: el tono del kit sube en la subida, redobles hacia el cambio, tiro de delay en la última nota del lead, acordes stab, pads más lentos en el break. Vuelven la pregunta y respuesta y el corte de EXPLORE.

## V10.8.69 — los planes de tema del generador (2026-11-26, beta)

- Plantillas de tema por género, de dos a cinco minutos, con fills; el timbre se mueve en cada sección; las baterías recuperan su fuerza.
- El USB MIDI HOST acepta más teclados y reintenta la conexión.

## V10.8.68 — el generador de JIANT BYTE (2026-11-26, beta)

- Retocados la mezcla, DANCE y los moods, CALM y EXPLORE; el DJ FILTER de la subida es un pasabajos de barrido; NEO CLASSIC sin batería. VISUAL no gasta nada fuera de su página.

## V10.8.67 — VISUAL con las propias gráficas de FM (2026-11-26, beta)

- VISUAL dibuja FX, ENV, LFO, ECO, la criatura de una pista y el morph de ANIMAL, deformados, repetidos y rotos; con un presupuesto fijo, más liviana cuando el sonido está cargado.

## V10.8.66 — el LOOP de MATH a tempo (2026-11-26, beta)

- Con la WAVE de MATH en SYNC, la KNOB 8 es **LOOP** (OFF, 4 BAR … 1/32): el patrón se repite enganchado al compás.

## V10.8.65 — nombres grandes, la perilla dicha con su página (2026-11-26, beta)

- Las páginas sin gráfico muestran su nombre grande; al girar una perilla el pie la dice con su página ("LIFE STEREO 100 %", "LFO RATE 1.24 HZ").

## V10.8.64 — vuelve HOME › MACROS, LIFE STEREO (2026-11-26, beta)

- **HOME › MACROS** (tercera página de ECOSYSTEM): KNOB 1–4 M1–M4, HOME + SELECT DICE MACROS con UNDO.
- La KNOB 3 de LIFE es **STEREO** (antes PUMP; el valor de un proyecto pasa a STEREO); todas las profundidades de LIFE curvadas arriba de 60 (unas 2,5 veces en 100).

## V10.8.63 — el panel nuevo de pantalla (2026-11-26, beta)

- **MENU › DISPLAY › PANEL** AUTO / A / B (B para los equipos de fines de 2026, sin probar ahí); OCT− + SAVE mantenidos al encender: A.

## V10.8.62 — MATH WAVE SYNC (2026-11-26, beta)

- **WAVE SYNC** en MATH: el ritmo de la fórmula enganchado al tempo, cada tecla el mismo patrón transpuesto. Preset nuevo **BYTE SYNC**.

## V10.8.61 — VISUAL con las criaturas (2026-11-26, beta)

- VISUAL funde las criaturas del propio tema y las transforma unas en otras; VOICE o ANIMAL en una de cada tres escenas.

## V10.8.60 — menos CPU (2026-11-26, beta)

- La técnica de JIANT BYTE: más del sonido en RAM, la tabla del resampler USB a la mitad; el sonido igual bit a bit.

## V10.8.59 — VISUAL según el tema (2026-11-26, beta)

- Cada tema con su escena, que reacciona a cada golpe. SCL más liviano. Los ajustes globales anteriores a JIANT 0.6 (PER1 / PER2) ya no se migran.

## V10.8.58 — VISUAL compuesta (2026-11-26, beta)

- Los datos aparte, una cabeza de verdad, la seed varía todo, PALETTE pinta todas las capas.

## V10.8.57 — VISUAL a pantalla completa (2026-11-26, beta)

- HOME › VISUAL a pantalla completa; KNOB 1 DENSITY, 2 WOBBLE, 3 PALETTE, 4 REACT; el salvapantallas cambia de imagen cada 30 s.

## V10.8.56 — HOME › VISUAL y SAVER (2026-11-26, beta)

- **HOME › VISUAL** (segunda página de BEING; OCT+ una figura nueva) y **MENU › DISPLAY › SAVER** (OFF, 1, 3, 5, 10 MIN; 3 por defecto).

## V10.8.55 — el caracol y la oruga (2026-11-26, beta)

- El caracol de PHASE y la oruga de MATH como los originales; los círculos de las criaturas ondulan; el kit de DRUM-X más liviano.

## V10.8.54 — RESOUND y la biblioteca de proyectos de Studio (2026-11-26, beta)

- **RESOUND** (GLO + A4): sonidos nuevos para todo el tema, con las notas intactas; GLO + G4 los devuelve.
- La biblioteca de proyectos de Studio (comandos del editor 95–97: listar, renombrar, copiar, mover, borrar). Más carteles; la ayuda de OCT+ al pie.

## V10.8.53 — SEQ EDIT (2026-11-26, beta)

- **SEQ EDIT** (SEQ mantenido): KNOB 1 / 2 la selección, KNOB 3 la ACTION, KNOB 4 su cantidad, OCT+ la hace, F#5 UNDO / REDO; **GENERATE** (GEN en pantalla) y **RANDOM** entre las acciones.
- Los gráficos con un solo motor compartido (más livianos); se fue la cara de números grandes, la cuenta regresiva es una línea.

## V10.8.52 — SAVE pregunta antes (2026-11-26, beta)

- **OVERWRITE A?** antes de guardar sobre una parte con música; GLO + G4 deshace el guardado. Un borrador del generador guardado es ese proyecto; RESTORE LAST lo sigue. ARRANGE avisa ROW DUPLICATED.

## V10.8.51 — proyectos viejos a Studio, la matriz a ±200 % (2026-11-26, beta)

- Proyectos de antes de V10.7: **OLD PROJECT: OPEN IN STUDIO** (ya no se convierten en el FM-1).
- AMOUNT de la matriz MOD de −200 a +198 %; el generador nunca pasa de −1 dBFS; STRETCH / SQUEEZE / REPEAT sobre el rango mantenido.

## V10.8.50 — DUP y borrar un rango (2026-11-26, beta)

- SEQ TOOLS C5 **DUP**; teclas de paso mantenidas + EDIT borran el rango; COPY / PASTE / DUP / CLEAR dicen los pasos.

## V10.8.49 — vuelven STRETCH, SQUEEZE, REPEAT y NUDGE (2026-11-26, beta)

- SEQ TOOLS C4 STRETCH x2, D4 SQUEEZE /2, E4 REPEAT x2; C#5 / D#5 NUDGE < / >. Un solo GAIN en DRUM-X (el de LEVEL). Se fueron las líneas AUDIO LOAD de ABOUT y la curva de RAMP.

## V10.8.48 — envolventes reales en el generador (2026-11-25)

- El generador da a cada parte una envolvente según su rol (ninguna con sustain al máximo salvo órganos y drones); los leads con poco sustain y release largo.
- Las partes generadas usan tipos de filtro variados (pasabanda y pasaaltos con KEY TRK 100) y el GAIN de la pista compensa el nivel.

## V10.8.47 — nombres de las partes (2026-11-25, beta)

- PART SLOTS: la KNOB 2 es **PLAY/EDIT** (si está sonando, entra en el próximo compás). Capa SAVE: **SAVE A … D** (antes STORE). El modo de PLAY es **PART** (antes LOOP) y el fin de canción **REPEAT** (antes LOOP).
- Los cuadros A … D muestran **n BARS** y **PLAYING**; JAM y TAKE dicen **PART** y **SWITCH**. Hats de jazz a la mitad.

## V10.8.46 — el generador evoluciona dentro de cada sección (2026-11-25, beta)

- LFO lentos y libres sobre filtro, forma y paneo; envolventes por rol; phonk solo con drift. MENU › ABOUT vuelve a mostrar LAST CRASH.

## V10.8.45 — ARP en la grilla, secciones más cortas (2026-11-25, beta)

- El ARP corre en la grilla del transporte y se graba cuantizado.
- La carga del encabezado es un número (0 … 99); ya no hay diagnóstico de velocidad (la página web de velocidad queda para versiones viejas).
- Las secciones del generador duran la mitad y no vuelven idénticas; RADIO cambia cada 16, 8 o 4 compases.

## V10.8.44 — GATE en reverb y delay, página LEVEL (2026-11-25, beta)

- **GATE** en FX › REVERB y FX › DLY (OCT+ mantenido + KNOB 4): 0 apagado, 16 una semicorchea, 64 una negra, 127 dos negras; corta la cola cuando vence. Se guarda con el proyecto.
- Página **LEVEL** después de las de EDIT en todos los motores: GAIN (0 … 12 dB), LEVEL, PAN. GAIN ya no está en MORE de ANALOG y PHASE.

## V10.8.43 — STOP de RADIO, HARMONY respetada (2026-11-25, beta)

- STOP en el último compás detiene RADIO; el generador respeta SCL › HARMONY; las partes de acordes sin el vibrato de los leads.

## V10.8.42 — generador: hard bass con donk, dream pop con dos arreglos (2026-11-25)

- Solo el generador: HARD BASS con bajo donk, DREAM POP con dos arreglos (órgano o tipo guitarra) y más lento, los acentos se conservan, IDM AMBIENT desde 76 BPM. Ninguna página ni gesto cambia.

## V10.8.41 — el generador, género por género (2026-11-24, beta)

- El generador fue retocado género por género (jazz, IDM GLITCH, baile funk, phonk, dubstep, cumbia, reggaetón, house, hard bass, shoegaze, dream pop, techno, EXPLORE).
- El género **FUGA** ya no existe: quedan 29 géneros.
- **MOOD** progresivo: CALM es liviano hasta −25 y la batería se va cerca de −50; DANCE respeta el medio tiempo; en EXPLORE mueve el tempo.

## V10.8.40 — tempo exacto, pistas siempre en fase, RESYNC (2026-11-24, beta)

- **Arreglo**: el tempo ya no se adelanta (era hasta unos 11 ms por minuto a 174 BPM, más en 1/32) y las pistas ya no quedan desfasadas después de cambiar LEN, DIV, los STEPS de EUCLID, MUTATE, una variación o SWING: cada pista toma su lugar del transporte. Siguen libres a propósito los cabezales de LIVE, JUMP, el reloj propio de FIT y un LEN impar con SWING.
- **RESYNC**: SEQ mantenido + PLAY mientras suena vuelve a enganchar todas las pistas desde su paso 1 en el próximo compás, sin frenar. GLO + PLAY sigue siendo el reinicio inmediato.
- **MOOD** actúa sobre la batería: CALM la baja y la apaga, DANCE la sube.

## V10.8.39 — RADIO y MOOD en el generador (2026-11-24, beta)

- **GENERATOR 4, KNOB 3 RADIO** (ON / OFF): al terminar la última fila de una canción, o a los 16 compases de un loop (32 a más de 110 BPM), genera la pieza siguiente y entra en la barra de compás respetando ENTRY. Solo avanza mientras suena un borrador del generador; no actúa con MY LOOP; se arranca con OCT+.
- **GENERATOR 4, KNOB 4 MOOD** (de CALM a DANCE): mueve la energía; con GENRE en RANDOM también inclina la elección de géneros. Ni RADIO ni MOOD se guardan con el proyecto.
- Cada género con sus rasgos propios, IDM GLITCH mucho más extremo, y el bombo afinado a la tonalidad.

## V10.8.38 — DJ FILTER en el MIXER, NOTE y TRANS de vuelta, GAIN en todos los motores (2026-11-24, beta)

- Se fueron las páginas SEQ › BAR, SEQ › PHRASES y GLO › SYSTEM 2.
- **DJ FILTER** otra vez en el equipo: en GLO › MIXER, un toque corto de OCT+ cambia la KNOB 4 entre BPM y DJ FILT.
- **SEQ › NOTE** vuelve a la cadena, después de STEP (17 páginas en SEQ). **TRANS** está en SCL › CHORD, KNOB 4.
- **GAIN** de 0 a 12 dB en todos los motores: en la primera página de EDIT, OCT+ mantenido + KNOB 4.
- **KEY TRK NOTE** afinado.
- **SWARM**: WAVE (SWARM 2, KNOB 4: ocho fórmulas FLOAT), una etiqueta ALONE / AIR n / PROX n / AIR OFF, y MODE >T1 … >T6: SWARM como fuente de notas de esa pista.

## V10.8.37 — MUTATE sin página, KEY TRK en FILTER, sonidos de fábrica retocados (2026-11-24, beta)

- **MUTATE**: su página se fue. EVERY (OFF, 1, 2, 4, 8 compases) es una etiqueta en el dibujo de EUCLID ("EVERY 4") y se cambia con OCT+ mantenido + KNOB 4 en EUCLID. OCT+ solo muta al soltarlo; OCT− vuelve al ancla.
- **KEY TRK** (EDIT › FILTER): OCT+ mantenido + KNOB 2 (la de CUT) elige OFF / 50 / 100 / NOTE, con una etiqueta sobre la curva. En 50 y 100 el corte sigue a la tecla (100: un semitono por semitono, alrededor de C4) en todos los tipos, los peines también; en NOTE el corte final cae en semitonos (MOD SEQ › CUT toca resonancias afinadas). Por pista, se guarda con el proyecto, OFF por defecto.
- **Sonidos de fábrica**: envíos según el rol (bajos secos, leads con más delay que reverb, pads con más reverb), vibrato tardío en los leads, cuerdas punteadas más oscuras al tocar suave, GONG y MATH BELL más brillantes al golpear fuerte, y movimiento en los sonidos que no lo tenían (kits, ANIMAL, los golpeados y los bajos de WEST). Los INIT y EXT quedan como estaban.

## V10.8.36 — NOISE en DIST, MIX en CHORUS, CLOUD arranca con la nota (2026-11-24, beta)

- **FX › DIST, KNOB 4: NOISE** (0–127, por pista): un ruido que mueve la ganancia y el tono dentro de la distorsión, grano pegado a la nota; el silencio sigue en silencio. No actúa en el tipo AMP. Un proyecto anterior abre con NOISE 0.
- **FX › CHORUS, KNOB 4: MIX** (0–100 %, global): en 0 el chorus de siempre; hacia 100 el seco de cada pista baja según su envío a CHORUS y queda una sola voz modulada en el centro: un vibrato.
- **Reverb CLOUD**: arranca con la nota; la mitad de los granos lee pegado al presente y los demás 1, 2 o 3 semicorcheas atrás según el tempo; la cola más baja (con SIZE alto recortaba).
- **Generador**: la mezcla por género (lead y arpegio más arriba donde quedaban tapados, menos reverb en los stabs de club, DUCK del bombo más marcado), cada tema con su propio color, y EXPLORE con el diálogo lead / arpegio.

## V10.8.35 — MUTATE y LIVE de vuelta, compactos (2026-11-24, beta)

- **SEQ › MUTATE** volvió con una sola perilla, **EVERY** (OFF, 1, 2, 4, 8 compases): el patrón de EUCLID muta desde el ancla, tanto como diga VARY. En EUCLID o MUTATE, **OCT+** muta ahora y **OCT−** vuelve al ancla; en MODES, OCT+ / OCT− siguen siendo variación nueva / la de antes.
- **LIVE** volvió en las **teclas negras 1–9 de SEQ › STEP FX**, sobre la pista elegida: RATE x2, x3/2, x2/3, REVERSE, PING-PONG, RANDOM y THIN mantenidas (entran en el 1/16; al soltar, la pista vuelve en fase), GIRO − / + con un toque.
- **EUCLID**: en una pista melódica la KNOB 4 es **ROLE** (MELODY, CHORDS, BASS, ARP) y la página MODES se llama **MELODY**, con VARY. El dibujo es un solo anillo de puntos.
- **Quitado para hacer lugar**: los tipos de filtro **MS20** y **LP24** (un sonido que los usaba abre con LP; el bajo EBM del generador usa un LP con resonancia) y la página **ENV › STAGE** (LOOP y los destinos ya estaban en ENV DEST).

## V10.8.34 — el generador de temas, etapa 1 (2026-11-24, beta)

- Doce progresiones más (dos por familia de armonía), la sección de contraste con su propia progresión y cada sección con su propio registro.
- El motivo del lead con un salto característico (una quinta o una sexta), cuatro células sincopadas más, más pregunta y respuesta (las respuestas arriba de la pregunta) y un diálogo: el arpegio calla donde habla el lead y contesta en sus huecos.

## V10.8.33 — el FM-1 le dice a JIANT Studio en qué página estás (2026-11-24, beta)

- El editor recibe la sección, la página y la capa que muestra la pantalla (push 43): la guía en vivo de JIANT Studio las sigue.
- FX › PUNCH IN ya no dibuja el carril (el carril sigue: lo usan REC y el generador).

## V10.8.32 — DRUM-X: las fórmulas MATH como moduladores, limpias (2026-11-24, beta)

- Las fórmulas MATH usadas como moduladores de FM en DRUM-X ya no suenan rotas ni con escalones.

## V10.8.31 — DRONE CLAY: las teclas (2026-11-24, beta)

- Con CLAY ON, las teclas blancas golpean un gesto sobre el MOD elegido (OCT elige el grupo: 0 golpes, +1 tablas, +2 gestos, −1 notas, −2 FM) y las últimas siete teclas eligen el grado del drone en la escala. En una pista DRUM las blancas son los pads.
- CLAY TIME › **RUN**: SONG, FREE, **SONG NOKEY**, **FREE NOKEY** (con NOKEY las teclas tocan notas como siempre).

## V10.8.30 — DRONE CLAY: AMOUNT 0 no golpea (2026-11-24, beta)

- Un modulador con AMOUNT 0 ya no golpea ni vuelve a atacar el drone; con RATE HOLD el drone nunca se vuelve a atacar.

## V10.8.29 — DRONE CLAY: las barras de los moduladores (2026-11-24, beta)

- Debajo del osciloscopio, una barra fina por modulador muestra lo que suma ahora; la del MOD que editan las perillas, en el color de la pista.

## V10.8.28 — WEST: DUST nuevo y METAL (2026-11-24, beta)

- **DUST 1–95**: ruido blanco que entra al plegador con el núcleo (se pliega y pasa la compuerta con él); desde 48, una parte directo a la compuerta. Ya no crepita. **DUST 96–127: METAL**, un tono metálico afinado a la nota.
- Los proyectos y presets hechos con el motor NOISE vuelven a mapearse a WEST; los presets WIND, RAIN, METAL, SEA, HISS PAD, INIT NOISE y TAPE AIR se rehicieron para el DUST nuevo.

## V10.8.27 — DRONE CLAY como en JIANT BYTE (2026-11-24, beta)

- Cada modulador con su propio **RATE** (1/64 … 4BAR, con puntillo, tresillos y polirritmos), **PITCH** −24 … +36, los golpes una batería en cualquier motor, y cuatro páginas: DRONE CLAY, CLAY MOD, CLAY RHYTHM, CLAY TIME.
- Se fue la página PUNCH LANE (el carril de punch-in sigue).

## V10.8.26 — el espejo de pantalla, más fluido (2026-11-24, beta)

- El espejo de pantalla manda solo las filas que cambiaron.

## V10.8.25 — el emulador como entrada en JIANT Studio (2026-11-24)

- En JIANT Studio › Grabar, el emulador puede ser la entrada: sus 8 stems (como los manda USB STEMS: las seis pistas y la vuelta de FX) y su MIDI OUT. El firmware es el de V10.8.24.

## V10.8.24 — el emulador en JIANT Studio (2026-11-23)

- El emulador responde todo el protocolo del editor: JIANT Studio y el editor web editan el emulador, graban su salida y eligen su entrada MIDI. El firmware es el de V10.8.23.

## V10.8.23 — espejo de pantalla y nombres completos en la MOD MATRIX (2026-11-23)

- Espejo de pantalla: el editor web y JIANT Studio muestran la pantalla del FM-1 en vivo (protocolo 78/79).
- MOD MATRIX: al girar SRC o DEST de un slot se ve la ruta con nombres completos (por ej. "LFO > FILTER CUTOFF", "MOD WHEEL"), aunque HELP esté apagado; E1..E8 con los nombres del motor actual (V10.8.22).
- SEQ > STEP FX: la ayuda "HOLD A KEY" ya no tapa los pasos.
- El sonido no cambió desde V10.8.21.

## V10.8.21 — modo canción, DRONE CLAY, componentes de paso que se tocan y las pantallas redibujadas (2026-11-23)

Incluye las betas V10.8.1 a V10.8.20. Si venís de V10.7.81, esto es todo lo nuevo.

**Notas de compatibilidad**: los proyectos de V10.7.81 abren; los ajustes de STRETCH, MUTATE, GLOBAL COMP y de las páginas quitadas se conservan pero no hacen nada. SEQ + SELECT ahora recorre las páginas (se fue el dado de secuencia; EDIT + SELECT sigue sorteando el sonido).

- **Modo canción** (HOME › JAM · TAKE · ARRANGE): tocás en vivo las cuatro secuencias A–D de cada pista (F3–B3 eligen
  A–D en todas, OCT+ GO, OCT− STOP, CAMBIO dice cuándo entra el cambio). **REC** graba la toma; **K4 LOCK** la
  reproduce y lo que tocás encima queda marcado **YOU**; con una pista elegida, **REC** rehace esa pista una vuelta y
  **OCT−** la deshace. **TAKE** edita los cambios (K1 elegir, K2 mover, K3 secuencia, K4 compases, OCT+ nuevo, OCT−
  borrar). Una línea de ayuda en JAM y TAKE dice qué hacer (MENU › DISPLAY › HELP OFF la oculta). GLO › LIVE se fue: JAM
  toca las secuencias en vivo.
- **Componentes de paso que se tocan** (SEQ › STEP FX): el **knob PRESETS elige el paso**; las 16 teclas blancas tocan
  componentes mientras las mantenés — STUTTER, STUTTER /2, /4, RATCHET x2 x3 x4 x8, ARP UP / DOWN / UP-DOWN, OCTAVE UP /
  DOWN, RANDOM, TRANSPOSE +2, CHORD, MUTE — y con **REC** se escriben en el paso con su valor y su duración (en COMP, o
  en COMP 2 si COMP está ocupado). Un **cartel** grande dice qué tecla es y qué hace mientras la mantenés (también en los
  punch-ins del FX layer).
- **DRONE CLAY** (SEQ › CLAY, de JIANT BYTE): un secuenciador por pista — un drone muy grave con la voz de la pista (RATE
  lo vuelve a atacar con el transporte, o lo sostiene) y cuatro moduladores (forma, euclidiano, cantidad, caída, gestos)
  sobre cualquier parámetro de la pista; los gestos de nota (ARP, CHORD, HIT) tocan sobre la escala. En MONO / LEGATO
  cede la voz a los pasos; un punch-in de TIEMPO o PITCH lo reinicia desde su primer golpe.
- **Siempre sabés en qué pista estás**: una barra arriba dice **TRACK N / ENGINE** con el color de la pista (T1 amarillo,
  T2 naranja, T3 rojo, T4 magenta, T5 violeta, T6 azul); los mismos colores en el mixer, los seres, JAM y TAKE.
- **Macros como destinos**: LFO › MACROS — KNOB 1 elige la macro y sus destinos se suman (16 rutas en total); en la
  matriz MOD, M1–M4 son destinos, no fuentes.
- **Pantallas rediseñadas**: FX con estilo HUD (los ecos del DELAY como un túnel, REVERB en celdas, la órbita L/R del
  CHORUS, SLICER, MASTER, DIST); FX › SENDS en columnas; GLO › MIXER por canales; ENV en capas de las últimas notas; LFO
  como un satélite que escribe su onda; EDIT › FOCUS una barra térmica horizontal con el nombre completo del parámetro y
  su modulación; ARRANGE y GENERATOR como partitura viva (secciones tan anchas como sus compases, un carril por pista);
  SCL › KEY el nombre completo de la escala, sus notas y grados; SCL › CHORD el acorde que suena de verdad (D MIN7…),
  sus notas e intervalos y los acordes de los siete grados. Nombres completos donde entran (ECOSYSTEM, GENERATOR,
  MIXER, MODULATION…).
- **Encendido**: el inicio «Seis hilos» con la firma suavizada y la versión a la vista; se fue el **click al encender**
  (la salida se abre cuando el audio ya arrancó y sube de a poco).
- **Quitado para hacer lugar**: GLO › LIVE, SEQ › STRETCH, MUTATE, el dado de secuencia (SEQ + SELECT; el de sonido
  sigue), GLO › GLOBAL COMP, ENV › TRACKS y las ayudas de enseñanza de una sola vez. Los proyectos viejos abren: sus
  ajustes se conservan y se ignoran.

## V10.7.81 — DRUM-X MATH, el editor de punch-in, HARMONY y una capa FX más clara (2026-11-21)

Incluye las betas V10.7.59 a V10.7.80. Si venís de la V10.7.58, esto es todo lo nuevo.

**Performance (FX)**
- **La capa FX vuelve a ser un mapa de celdas con nombre**: mantené FX y cada efecto tiene su nombre (RPT 1/8 · 1/16 · 1/32, REVERSE, FREEZE, OCT− / OCT+, 1/2 TEMPO, DEC− / DEC+, LOOP 3, TAPE STOP, STUT 1/8 · 1/16, PITCH UP / DN, ATK+, ARP, RANDOM, STRETCH, CLR AUTO), los cuatro macros M1–M4 arriba y los mutes T1–T6 abajo.
- **El editor de punch-in** (OCT+ en FX › PUNCH IN, o FX + OCT+): cada tecla QUÉ (un efecto o un PARAM: M1–M4, CUT, PITCH, TIMBRE, VOLUME, PAN, DIST, CHORUS, DELAY, REVERB, VIBRATO en cualquier pista), CÓMO (HOLD, LATCH, QUANT; un PARAM HOLD, RAMP UP / DN, SINE, STUTTER, S&H), CANTIDAD y TIEMPO (1/16 … 8 compases); dos slots, A y B.
- Punch-ins REVERSE, FREEZE, TAPE STOP, PITCH UP / DOWN y STRETCH; las perillas de la capa FX son los cuatro MACROS; FX › SENDS vuelve a tener DIST.

**DRUM-X**
- **Fórmulas MATH como FM de un sonido**: WAVE de SOUND 3 sigue después de SINE FM METAL BELL con **F01–F48**, una fórmula MATH usada como wavetable (suave, no áspera), con su forma dibujada en pantalla; **RATIO** (24 valores, ¼ … 16 y los inarmónicos entre medio) y **MOD AMT** (en lugar de COLOR). Se guarda con el proyecto.
- **Dos kits de fórmulas**: **GLITCH FM** (cortos, ratios altos) y **MATH LAB** (los sonidos de DRUM-X, cada uno una tabla).
- **DICE** le da a la mitad de los sonidos una fórmula y un ratio propios.
- DRUM-X en 8 páginas (KIT, KIT 2, SOUND 1–4, CROSS MOD, FILTER); **BODY** (la resonancia del parche) en lugar de FOLD; **GAIN** hasta +12 dB, limpio.

**MATH**
- **MORPH entre dos fórmulas**: ALGO B donde estaba CHIP y MORPH de ALGO a ALGO B, liviano para la CPU. Las fórmulas de MATH se calculan más rápido.

**Armonía y secuencias**
- **SCL › HARMONY**, con pestaña propia: PROG, LENGTH, EVOLVE, SKIP; cada secuencia melódica sigue una progresión. Los acordes en números romanos, en color, el que suena encendido. La página **CHORD** se queda (sets POP, JAZZ, SOUL, DREAM, QUART).
- **EUCLID › ROLE** (MELODY, CHORDS, BASS, ARP) sigue la armonía de las otras pistas, si no la escala de SCL; la melodía de EUCLID tiene CONTOUR, RANGE, MOTIF y CHORD.
- Step component **FILL** (en lugar de LOCK); RAMP termina en BACK, HOLD o PING.

**GEN**
- Semillas **fusionadas** (A+B en el nombre), nunca una sola tal cual: más variedad entre tiradas; GEN espera al final del compás mientras suena; GENE 4: KEY NEW / KEEP.
- **DUBSTEP** (el rate del wobble cambia cada medio compás, bajos MATH, kits con fórmulas), **SHOEGAZE**, **METALCORE**, **CUMBIA villera**; cada género su estilo de FX; MATH, WEST y STRING más seguido; ocho progresiones más.

**Pantallas y ajustes**
- **EDIT › FOCUS con colores térmicos** (el arco y E1–E8 del color de su valor); **MORE va antes de PLAY**.
- **GLO › GLOBAL** y **SYSTEM** muestran el osciloscopio en lugar de barras decorativas.
- **MENU › DISPLAY › PRESETS**: **SCROLL** (la perilla carga el sonido siguiente, como siempre) o **MENU** (primero abre la lista de PRESETS).
- El significado de una perilla en la cabecera (MENU › HELP) donde no es obvio; PRESETS avanza de a un compás en SEQ.
- **LIFE** (HOME › LIFE): las pistas se mueven entre sí, liviano para la CPU.

**Compatibilidad**
- Nuevos valores por defecto, una vez: LARGE apagado, el click al grabar (REC) y COUNT-IN de 1 compás. Se cambian en MENU.
- Los kits que usaban FOLD, FEEDBACK o el BP del bus suenan un poco distinto (BODY, GAIN).

## V10.7.58 — más motores a media frecuencia, reverbs más livianas (2026-11-19)

Incluye la V10.7.57 (beta).

**Voces**
- **STRING, WEST y VOICE (vocales)** también bajan a media frecuencia (22 kHz) cuando falta CPU, en vez de cortar notas. VOICE con palabras (WORDS) y ANIMAL siguen a frecuencia completa por ahora.
- La media frecuencia se decide **al empezar la nota** cuando la carga prevista pasa el 80 %, sin esperar a que el procesador se sature: menos picos cuando entra un acorde.

**Reverbs más livianas**
- **ROOM con MOD o WIDE** y **CLOUD** a 22 kHz: ROOM con MOD/WIDE gasta casi la mitad, CLOUD un cuarto menos. Se pierde lo que está por encima de 11 kHz de la cola, como en el ROOM simple.
- Los granos de CLOUD calculan su ventana una vez al nacer (sin una división por muestra).

Probada en el FM-1: 6 pistas con CLOUD a fondo en DRUM-X, 60 % de CPU.

## V10.7.56 — seis pistas sin glitches ni notas perdidas, de vuelta sobre la base de la V10.7.23 (2026-11-19)

Hecha sobre la V10.7.23, la versión más estable, con WEST y la edición de la V10.7.55 (escuchar la nota de un paso con todo parado, menús más grandes).

**Voces: ninguna pista le saca a otra**
- Una pista ya no pierde notas por culpa de otra. Las reglas: la **pista de acordes** (se detecta sola: la que tiene pasos de tres notas o más en su secuencia, o la primera que sostiene tres notas) y la **pista que tocás** mantienen su polifonía; las **demás pistas melódicas son mono** (la nota y la cola de la anterior); DRUM-X mantiene su kit completo. Hasta 16 voces juntas.
- Cuando falta CPU no se corta nada: las voces bajan a **media frecuencia de muestreo** (22 kHz, interpolada), primero las colas y después pista por pista, y **FM6 hasta un cuarto** (11 kHz) si hace falta. ANALOG, FM6, PHASE, WHEEL, ADD y MATH lo hacen afinados; STRING, WEST, VOICE y ANIMAL todavía no.
- Las colas no dejan piso de ruido: las de media frecuencia van con un pasabajos, y las que bajan de -60 dB se apagan con un fade.
- LOAD ECO sigue con su presupuesto compartido de 6 voces, como antes.

**Más liviana**
- La reverb **ROOM** siempre a 22 kHz: mismo tamaño y caída, la mitad de CPU.
- **GEN** arma canciones dentro de la CPU (FM6 una vez, CLOUD pasa a SHIMMER, colas de acordes más cortas cuando una canción pesa demasiado).

**Otros**
- VOICE canta el inglés con sus reglas de letras (se sacó el diccionario de inglés para hacer lugar a estos cambios).
- CC74 / CC71 de WEST: FOLD y RES.

## V10.7.45 — chau LIFE, copiar y pegar pasos con OCT (2026-11-17)

**Estabilidad y procesador**
- **LIFE sale por ahora:** podía colgar el equipo y subía mucho el procesador sin un cambio que se note. HOME ya no tiene su página y no corre nada de LIFE en el audio. Vuelve rehecho en una próxima beta. Los proyectos guardados abren igual.
- **El punch-in de A#4 (era LIFE MAX)** ahora toca DLY ALL (layout 1), LPF (layout 2) o REV ALL (layout 3).

**Secuenciador** (un usuario, Eugen)
- **Mantené teclas de paso y apretá OCT+ para copiarlas; mantené un paso y apretá OCT− para pegar ahí.** La octava no cambia. REC con un paso apretado sigue pegando.
- **Mantené un paso y girá SELECT** para recorrer las páginas que bloquean sus KNOB 1–4 ("LOCK · página"), como en la 0.9.12.

**Compatibilidad**
- Proyectos y presets cargan como en la V10.7.44. Un punch-in que tenía LIFE MAX vuelve al efecto de su layout.
- Los reportes de cuelgues ahora van al Discord de JIANT (los issues de GitHub están cerrados); el README lo dice.

## V10.7.44 — tus propios punch-ins, vuelven los mutes (2026-11-17)

**Para tocar en vivo**
- **Elegí qué hace cada tecla de punch-in:** mantené FX, apretá una tecla y girá SELECT para elegir su efecto: cualquiera de los de ahora, MUTE T1–T6, LOCK, DEC−/DEC+, LPF/HPF o nada.
- **Tres layouts de punch-in**, que cambiás con **FX + OCT+**, y quedan guardados al apagar.
- **El layout de fábrica trae los mutes de vuelta:** MUTE T1–T4 en las teclas, FREEZE en G4, REV ALL en D#4.
- **El FILTER de FX se abre de golpe:** un giro rápido hacia el centro (o cruzándolo) abre el filtro del todo al instante, para transiciones rápidas.
- **GLITCH suena como antes** (ratchets, reverse, octavas, gates, saltos, un crush más suave) y gasta menos procesador.

**Rendimiento**
- **Voces de DRUM-X:** EDIT › VOICES 2 › VOICES ahora también limita las voces de un kit para ahorrar procesador (nunca corta kick, snare ni clap).
- **HOME › TRACKS más liviano:** solo redibuja lo que cambia y se frena si la carga es alta.

**Compatibilidad**
- Proyectos y presets cargan como en la V10.7.43. Los layouts de punch-in arrancan en el nuevo de fábrica.

## V10.7.43 — más liviana y estable: más pistas sin glitches (2026-11-17)

**Rendimiento**
- **Mucho más liviana para el procesador.** Una canción cargada de 4 pistas ahora gasta menos que en la V10.7.23, la versión que muchos recuerdan como la más estable; con 6 pistas vuelve a haber margen. Los proyectos que glitcheaban en la V10.7.38–42 deberían sonar limpios.
- El silencio casi no gasta nada, así que queda más margen para sumar partes en vivo.

**Sonido**
- **Finales más limpios:** los golpes de batería y los sonidos punteados se apagan suaves; se fue el granito tipo "bitcrush" de las colas.
- **LIFE ahora es una sola perilla:** las pistas se modulan entre sí (FM entre pistas). En valores bajos suma movimiento sutil; arriba se vuelve un lavado salvaje y ruidoso. En 0 está apagado.
- **EROSION más simple:** dos modos, NOISE y METAL, y no gasta nada en 0.
- **Se sacó BALANCE** (el EQ automático de la mezcla). Gastaba mucho procesador; más adelante puede volver una versión liviana.

**Al tocar**
- **Presets como antes:** girás PRESETS y cada sonido carga al toque, sin confirmar. **EDIT + PRESETS** salta al siguiente motor. La lista sigue en SAVE › PRESETS.
- **PANIC** (mantener PLAY) ahora también corta la reverb, el delay, el chorus, el FREEZE y cualquier punch-in trabado, y te recuerda cómo empezar una canción vacía (SAVE › TOOLS › CLEAR PROJECT).

**Arreglos**
- Un click que LIFE podía hacer en ataques fuertes.
- Los proyectos viejos con rutas de LIFE en la matriz cargan bien.
- Arreglos chicos de pantalla y mensajes.

**Compatibilidad**
- Proyectos y presets cargan como antes. Los que usaban BALANCE, las opciones viejas de LIFE o los modos SOFT/STEP/BREAK/DUST de EROSION cargan bien; esos ajustes se ignoran o pasan al más parecido.

## V10.7.42 — FREEZE arreglado, silencio más liviano (2026-11-15)

- **Al soltar FREEZE las pistas vuelven a la frecuencia completa.** En la V10.7.41, después de un FREEZE todas las pistas seguían a mitad de frecuencia (agudos más apagados) hasta el siguiente punch-in. Arreglado.
- **CPU:** un bloque en silencio se saltea la cadena del master (en reposo gasta menos que la V10.7.23), los seguidores de LIFE son más livianos y FREEZE ya no divide en cada muestra. El sonido es idéntico bit a bit. Se midieron todas las versiones desde la V10.7.23: lo que sumó es BALANCE (prendido desde la V10.7.33, +3,3 %) y LIFE (+4,2 %).

**Notas de compatibilidad**
- Proyectos, presets y ajustes cargan y suenan como en la V10.7.41.

## V10.7.41 — FM6 más liviano bajo carga, WEST con RES arreglado, FREEZE más liviano (2026-11-15)

Incluye la beta V10.7.40.

- **FM6 ya no llega al glitch**: con mucha carga, las voces sostenidas de la pista que más gasta (primero FM6: a mitad de frecuencia gasta el 60 %) pasan a mitad de frecuencia apenas la carga se mantiene arriba del 75 % (ECO: 55 %), y no recién cuando salta el guard al 85 %; vuelven a la frecuencia completa debajo del 55 %. Con poca carga no cambia nada.
- **WEST con RES alto ya no rompe en los picos**: desde RES ~43 la entrada del gate baja con la resonancia (x0,25 en 127); debajo de eso no cambia nada.
- **FREEZE más liviano**: mientras congela, las pistas de abajo suenan a mitad de frecuencia donde se puede.

**Notas de compatibilidad**
- Los proyectos cargan como antes. De los sonidos de fábrica solo WIND, RAIN, HISS PAD, BONGO y RUBBER BASS de WEST (RES alto) suenan un poco distinto.

## V10.7.39 — GEN dentro del CPU, Bluetooth MIDI más robusto, MIDI BASE CH, voces por pista (2026-11-15)

- **GEN mantiene sus canciones dentro del CPU del FM-1.** Con ENERGY y cantidades al máximo, algunas piezas (dos pistas de FM6, la reverb CLOUD, EXPLORE) gastaban hasta un 23 % más que la canción de SAVE › TOOLS › CPU TEST y hacían glitches cerca del 90 % de CPU. Ahora GEN estima el costo de cada pieza al generarla y, solo si se pasa, la rehace con FM6 en una sola pista (o en ninguna) y SHIMR en lugar de CLOUD; los pasos y la mezcla quedan iguales.
- **Bluetooth MIDI más robusto**, a partir de un reporte de cuelgues con un teclado BLE: un paquete muy cargado de aftertouch, pitch bend o un CC ya no desborda la entrada MIDI ni corta todas las notas sostenidas; si se corta el Bluetooth con notas apretadas, se sueltan; una pista VOICE que cambia LANG en medio de una frase ya no lee fuera de su plantilla de palabras.
- **MIDI BASE CH** (MENU › SYSTEM, 1–11): la pista *n* escucha y manda en BASE + *n* − 1, así dos FM-1 comparten un mismo bus MIDI (uno en 1, el otro en 7).
- **Las voces de cada pista, a mano**: EDIT › VOICES 2 › **VOICES** (KNOB 4): AUTO o de 1 a 8, y la página muestra **ALL n/8**.

**Notas de compatibilidad**
- Proyectos y ajustes cargan como antes (VOICES abre en AUTO, MIDI BASE CH en 1). Algunos resultados del GEN a full ahora salen más livianos (FM6 en menos pistas, SHIMR en lugar de CLOUD).

## V10.7.38 — LIFE, WEST COAST, el HOME nuevo, punch-ins de FX, EROSION, el emulador habla con el FM-1 (2026-11-15)

Incluye las betas V10.7.24 … V10.7.38.

- **HOME es la canción y la banda**: LIFE · MACROS · LIVE MIX · TRACKS · TIMELINE · ARRANGE · PARTS · GEN. **LIFE**: las voces vivas, las pistas moviéndose entre sí (pasado el 25 % sigue creciendo, hasta ×4 en 100 %). **TRACKS**: cada pista un carril (LEVEL, PAN, REV, mute y solo). **PARTS** es una sola grilla (una columna la parte, una celda su pista). SELECT en MACROS pasa de página; HOME + SELECT ahí tira los dados de los macros.
- **WEST COAST reemplaza a NOISE** (motor 11): un núcleo senoidal, FM, un plegador de onda y un **low-pass gate de vactrol** (un golpe rápido y una cola larga que se oscurece), al estilo Buchla / Serge, dibujado en EDIT como su circuito. 20 presets: plucks, BONGO, MARIMBA, campanas, FOLD BASS, drones.
- **Punch-ins de FX nuevos** (FX apretado + una tecla): REVERSE, TAPE STOP, WOBBLE, DLY 1/16, COMB; PITCH UP / DN, **FREEZE** (congela la mezcla como un drone), REV ALL, DLY ALL, RING, LIFE MAX y un **GLITCH** nuevo. Con REC armado, mantener un FX avisa **REC FX AUTOM** (REC + FX lo borra).
- **EDIT, primero el sonido**: EDIT 1 · EDIT 2 · las páginas del motor, después FILTER · **EROSION** (un modulador de ruido sobre el corte y la afinación: SOFT STEP METAL BREAK DUST) · TONE, y al final VOICES. **ALLOC** es automático (VOICES 2: UNISON · VEL · IMAGE).
- **DRUM-X** en doce páginas, con su propio EROSION; su sonido revisado (la velocidad abrillanta los acentos, redoblante más seco, toms con más cuerpo, el DECAY del kit de un quinto a cinco veces el de cada sonido).
- **Filtros**: un solo LP24 con DRIVE (se fue el MS20), seguimiento de teclado KEY; distorsiones arregladas.
- **VOICE canta fonemas** (las letras del editor web; las consonantes se adelantan para que la vocal caiga en el paso); **STRING** suma un arco de verdad (VIOLIN, VIOLA, CELLO) y una guitarra eléctrica en un ampli (FEEDBACK).
- **DRONE** (VOICES › POLY = DRONE): las notas siguen sonando al soltar la tecla; la misma nota otra vez la suelta.
- **MATH › RETRIG › TIME**: NOTE (como antes) o un valor de tempo de 1/1 a 1/32 y tresillos. **PROX** (Bluetooth): SLEW 0–100 % y SENS 0–7.
- **GEN**: una estructura por semilla (FORM SONG y PARTS), baterías más oscuras, usa más del sintetizador.
- **Interfaz**: PRESETS abre una lista (letra más grande), HELP (HOME + OCT+), MENU en cuatro filas grandes, REC y SAVE apretados como baldosas grandes, EDIT apretado sin mapa, BPM en MACROS, SWING global en MIXER.
- **El emulador habla con el FM-1**: SEND TO FM-1, GET FROM FM-1, DOWNLOAD BACKUP e IMPORT BACKUP por USB MIDI.

**Notas de compatibilidad**
- Hacé un backup primero (con el editor o el instalador).
- Los proyectos con NOISE abren como WEST en un patch de DUST (los mismos números de PROGRAM CHANGE). Los filtros MS20 abren como LP24, lo más parecido posible.
- Ya no están GLO › KEY SPLIT, ENV › STAGE ni ENV › TRACKS; los proyectos que los usaban cargan igual. ALLOC se ignora. El latch de teclas viejo abre como DRONE.
- Los proyectos de la V10.7.30 que usaban METAL, BREAK o DUST de FILTER 2 cargan con los mismos valores y suenan distinto (ahora modulan).

## V10.7.23 — tarjetas con contorno, una sola piel, nombres más claros, AFTERTOUCH 1–10 (2026-11-13)

- **Tarjetas con contorno, sin caja gris**: cada tarjeta va sobre el fondo con una línea fina del color de su valor (la perilla que girás: 2 px).
- **COLORS es la única piel**: AIR y MENU › DISPLAY › SKIN ya no están (AIR guardada carga como COLORS).
- **Nombres y páginas ordenados**: las partes A–D se llaman PART en todos lados (SECTIONS es PART SLOTS, al lado de PROJECTS); el punch-in de FX es PUNCH IN; INIT SYSTEM salió del MENU (SAVE › TOOLS › CLEAR PROJECT); RHYTHM de SEQ deja SPAN y FIT (el grupo es PATTERN; GENERATE es TRACK GEN); VOICE / VOICE 2 de EDIT son PLAY / PLAY 2 (POLY, GL MODE, UNISON; IMAGE pasó ahí); los DETUNE de FM6 con nombres distintos; MANO / RIELES de GLO son KEYS / RAILS; la KNOB 3 del MIXER es MUTE; COMPS es G.COMP.
- **AFTERTOUCH 1 … 10** (MENU › CONTROL): cuánta presión hace falta para llegar al aftertouch máximo; los viejos LOW / MID / HIGH son 3 / 5 / 8.

**Notas de compatibilidad**
- Proyectos, presets y ajustes cargan como antes; solo cambiaron nombres y lugares de páginas (el manual dice dónde está cada cosa). El editor web sigue leyendo las librerías con los nombres viejos.

## V10.7.22 — paletas, letra más grande, animaciones fluidas, menos voces cortadas (2026-11-13)

Incluye las betas V10.7.18 … V10.7.22.

**Sonido**
- **ROOM** es una red de retardos con realimentación: colas densas que terminan en silencio.
- **Menos voces cortadas bajo carga**: las notas soltadas aceleran su release después de bajar 20 dB, los patches de FM6 con release infinito ya no retienen una voz, y las colas de ANALOG / FM6 suenan a media frecuencia de muestreo (interpolada) cuando falta CPU. **Bombo, caja y clap** de un kit **no se cortan nunca**.
- **OCT+ / OCT−** son fuentes de la matriz MOD: sin asignar hacen el bend y el vibrato de siempre; asignadas, OCT+ barre y OCT− hace vibrato del destino.
- **La VEL de la matriz sigue la fuerza con que tocás**, sea cual sea la VEL de EDIT › VOICE 2: con VEL 0 % todas las notas suenan igual y la VEL igual modula.

**Pantalla**
- **Siete paletas propias de JIANT** (JIANT, SELVA, CONTRAST, BRASA, ABISAL, HUESO, NEON); solo los skins **AIR** y **COLORS**; STYLE retirado (FLAT).
- **Letra más grande**: números de las tarjetas a 14 px, la letra chica a 9 px, LARGE alto en FX y SEQ.
- **Las animaciones van con el reloj**: bajo carga mantienen la velocidad con menos cuadros en vez de congelarse (se congelan solo por encima de 85 % de CPU); solo se manda a la pantalla lo que cambió.

**Páginas**
- **SAVE**: TOOLS primero, con **CLEAR PROJECT** (la música vuelve a como al encender; el proyecto guardado queda). SAVE SONG AS ya no existe: PROJECTS elige un proyecto con KNOB 1, LOAD / ERASE / SAVE actúan sobre él, SONG o LOOP con la KNOB 3 de la pantalla del nombre.
- **PRESETS**: LIST **USER** (solo tus presets, se conserva al apagar); un tipo de sonido vuelve a ALL al encender. La perilla PRESETS carga sonidos en todas las páginas menos las de SEQ, también en GEN (el GENRE de GEN es la KNOB 1 de GEN 1).
- **ANALOG**: una sola página de filtro; EDIT 1 es WAVE · DETUNE · MIX · INT (SAW3 / PLS3: WAVE · INT · INT 3 · DETUNE); NOISE y MIX en FOCUS.

**Arreglos**
- Si falta la **parte Bluetooth** (también tiene GEN y el guardado de canciones), se avisa en pantalla completa al encender, y el instalador web la verifica al terminar y la vuelve a grabar si hace falta. El instalador ya no ofrece el archivo del firmware para otras herramientas.
- HOME de AIR: las criaturas ya no tapan el encabezado al encender. SAVE FORMAT ERROR dice qué control rechazó el guardado.

**Notas de compatibilidad**
- Proyectos, presets y ajustes cargan como antes. SAVE SONG AS pasó a PROJECTS (arriba). En ANALOG ya no está EDIT 2 (sus perillas están en FILTER y EDIT 1).
- Los presets que usan VEL en la matriz ahora responden a la fuerza tocada cuando la VEL del sonido está por debajo de 100 %.

## V10.7.17 — estabilidad de MY LOOP (2026-11-10)

- MY LOOP ya no se bloquea cuando una pista melódica conserva golpes de DRUM-X sin notas.
- TRACKS 4 excluye T5/T6 ocultas de la detección del loop, el análisis tonal y la asignación de roles. Cambiar la cantidad de pistas activas reinicia la reutilización del loop.
- La publicación pública ejecuta las regresiones de MY LOOP, generación de canciones, borradores y GEN antes del despliegue.

---

## Problemas conocidos en la V10.7.16

- **Velocity en la fila de arriba.** Las teclas C#5..G5 no tienen sensor de presión. Tocan con el promedio de lo que
  venís tocando y no tienen aftertouch. Velocity y aftertouch funcionan en F3..C5.
- **AIR es ruidoso.** Como fuente de modulación y para SWARM, AIR (los dispositivos Bluetooth que hay alrededor) salta
  más que PROX. Si podés, usá **PROX** (tu propio celular, calibrado con FAR / NEAR).
- **VEL en proyectos viejos.** El ajuste nuevo VEL (EDIT > VOICE 2, KNOB 3) se guarda donde MUTATE guardaba su
  configuración. Un proyecto que todavía tenga ajustes viejos de MUTATE puede abrir con **VEL por debajo del 100 %** en
  algunas pistas. Cuando abras un proyecto viejo, revisá VEL en cada pista. Si una pista suena más plana que antes,
  volvé a ponerla en 100 %.
- **Instalar desde Android se puede trabar.** Si podés, instalá desde Chrome o Edge en una computadora. Con un celular
  y un cable OTG puede andar, pero con la compu vas más seguro.
- **GLO > SYSTEM 2 solo muestra valores.** No se editan ahí. La página te dice dónde se cambian (MENU > BLUETOOTH).

---

## V10.7.16 — 2026-11-10 — pública

Todo lo nuevo desde la V10.7.6 (incluye las betas V10.7.7 … V10.7.15).

- **GENE › FORM MY LOOP**: tu loop hecho canción entera. Queda como está (el drop); GEN escucha su tonalidad y sus
  acordes (seis modos, también los carriles con nota de DRUM-X), rearmoniza cada semilla con acordes que contienen tus
  notas, agrega bajo, acordes y contramelodía solo en pistas vacías, y el género arma las otras secciones (su batería con
  tu kit, su bajo y sus partes). OCT+ otra vez para otra canción, UNDO vuelve al loop. EXPLORE elige un género por semilla.
- **Se acabaron las notas colgadas**: teclas, teclas de SCENE, LATCH, el arpegio y las notas MIDI entrantes apagan
  siempre lo que encendieron. **PÁNICO**: mantené PLAY unos 0,7 s.
- **VOICE** con palabras más claras y fluidas (consonantes, vocales abiertas, sin pozos de volumen).
- **Step components: TRIG** (trig condition estilo Elektron: TRIG 4:4 suena solo en la 4.ª vuelta).
- **Kits de DRUM-X secos** (sin envíos por defecto), las teclas FX de EXTENDED ya no fuerzan delay / reverb; pre-delay
  del reverb sin aliasing (ROOM / SPRING con PRE > 0).
- Sonidos al prender: ACOUSTIC, ANALOG PLUCK, PHASE INIT SAW, FM BASS, CHANT, WHISTLE (secos).
- Arreglos pedidos por usuarios: REC y PLAY graban el loop después de una canción de GEN; el EQ y el TAPE del master se
  guardan en todas las secciones; audio USB en macOS 13–15; la perilla PRESETS dice LIST <tipo> si hay filtro; el scope
  de KEY SPLIT ya no se congela; la espera del velocity tope 2,2 ms (ninguna en baterías); BLUETOOTH dice MISSING (antes
  NO SEG) con aviso para reinstalar.
- GENE: güiro y kit LATIN PERC, CUMBIA RKT, REGGAETON más duro, BAILE FUNK minimal, EBM / MINIMAL TECHNO / PHONK según
  temas de referencia. EDIT › SOUND sin la lista de parámetros al costado; barras térmicas en PROX y SWARM.

**Compatibilidad**
- Los proyectos en los formatos más viejos (JIANT 0.1–0.5, Felucca 1.0/1.1) ya no se leen: abrilos y guardalos de nuevo
  con la V10.7.15 o anterior antes de actualizar. Los presets de usuario muy viejos cargan tal cual; un motor retirado en
  una pista carga como ANALOG.
- ADD muestra la criatura genérica.
- Un proyecto con TRIG abierto en un firmware anterior toca ese paso al revés (no rompe nada).

## V10.7.6 — 2026-11-09 — pública

**Arreglado**
- SEQ > STRETCH > NUDGE (OCT+ dos veces, el paso): una nota sostenida se mueve con sus ligaduras y la vecina conserva su
  largo; en el paso 1 y en LEN el paso queda quieto (las ligaduras no dan la vuelta). Locks y automatización lo
  acompañan; UNDO lo devuelve.
- SEQ > COMP: la tarjeta MOVE se lee entera ("-63 ST").
- Editor web: los tiempos de delay incluyen los con puntillo (1/4D 1/8D 1/16D) en el orden correcto.
- Las pruebas automáticas vuelven a correr hasta el final (desde el 8/11 se cortaban antes), así los errores vuelven a aparecer.

---

## V10.7.5 — 2026-11-09 — beta

**Nuevo**
- GENE **CUMBIA** rehecha a partir de la referencia del autor y de sus propios loops:
  - Bajos sincopados: la tónica en el 1, la quinta anticipando el 3 y un cierre con cuarta o séptima.
  - Bombo en 1 y 3, acentos de llamador y conga, y el cencerro en el 2 (y en el 4).
- El güiro va en la "y" en las tiradas sonideras (como en los loops del autor) y en el tiempo en las villeras y
  digitales.
- Una canción de cumbia generada tiene un corte en su compás de fill.

## V10.7.4 — 2026-11-09 — beta

**Cambiado**
- SEQ > STRETCH, NUDGE tiene un tercer modo: apretando OCT+ otra vez movés el paso seleccionado un paso a la izquierda
  o a la derecha. Quedan así:
  - OCT- mueve toda la secuencia.
  - OCT+ mueve el MICRO del paso.
  - OCT+ otra vez mueve el paso.

## V10.7.3 — 2026-11-09 — beta

**Nuevo**
- **VEL** es cuánto le afecta la velocity a cada sonido (EDIT > VOICE 2, KNOB 3, 0..100 %). En 0 % todas las notas
  suenan a nivel fijo y los acentos siguen andando.

**Cambiado**
- Los bajos de fábrica quedan con VEL en 0 %, a nivel parejo. Los bajos de GENE quedan en 75 %.

**Compatibilidad**
- Los proyectos viejos abren con VEL en 100 % y suenan como antes. La excepción está en "VEL en proyectos viejos"
  (Problemas conocidos).

## V10.7.2 — 2026-11-08 — beta

**Cambiado**
- GENE junta la variedad de la V10.6z10 (abajo) con la mezcla de la V10.7 y las reglas de los géneros latinos.
- Las tiradas de cada género latino:
  - **CUMBIA**: sonidera, villera o digital.
  - **REGGAETON**: clásico, romántico o perreo.
  - **DEMBOW**: clásico o rápido.
- Cada estilo sigue sus reglas: güiro, bajo tónica-quinta, el riddim de dembow, el 808 en tresillo y los chops.

## V10.6z10 — 2026-11-08 — beta (hecha en paralelo, incluida en la V10.7.2)

**Cambiado**
- GENE: si tirás dos veces el mismo género, ya no sale la misma canción.
  - El estilo de bajo y los riffs cambian en cada tirada. JAZZ tiene un tercer estilo de walking bass.
  - Hay más variedad de sonidos: un tercio de las veces sale otro preset del mismo tipo. Nunca repite opción y nunca
    usa un preset INIT. Drive, chorus y detune se abren un poco más. Phonk y baile funk siempre usan el 808 COWBELL.
  - El tempo se mueve dentro de un tercio del rango del género, alrededor del punto que marca ENERGY.
  - Hay más variedad de batería:
    - Los bombos extra propios de cada género y la percusión euclidiana.
    - Ghost notes en el redoblante y un primer compás un poco variado.
    - Dos breaks más para IDM: FUNKY y THINK.
  - Las progresiones salen de una familia de armonías. Un tercio de las veces es la del propio género.
  - Las secciones que siguen desarrollan la primera en vez de repetirla: varían el bajo, los acordes, el arpegio y el
    motivo del lead.
  - OCT+ nunca repite una de las últimas ocho canciones del género. La misma semilla sigue dando la misma canción.

## V10.7.1 — 2026-11-08 — beta

**Arreglado**
- Velocity y aftertouch vuelven a funcionar como en la V10.6z9. La velocity más pareja de la V10.7 dejaba mudos los
  golpes fuertes y el aftertouch quedaba débil. La mezcla de GENE y los manuales nuevos de la V10.7 siguen.

## V10.7 — 2026-11-08 — beta (preparada como versión pública, reemplazada por la V10.7.1)

**Nuevo**
- Las canciones de GENE salen mezcladas como un disco:
  - Niveles de cada parte según el género y ajuste de nivel de cada sonido.
  - Ancho estéreo y sonidos que no cambian solos.
- DnB tiene el break Amen y un loop de cuatro acordes. Los géneros de club tienen ganchos de arpegio.
- Manuales nuevos (inglés y español), README y machetes.

**Cambiado**
- La velocity es más pareja y la fila de arriba sigue tu dinámica. *(Se deshizo en la V10.7.1.)*
- GENE reemplaza SOFT PAD y BRASS, y ya no toca al azar los ajustes de lista.

## V10.6z9 — 2026-11-08 — beta

**Arreglado**
- DRUM-X vuelve a tener pegada:
  - Los bombos recuperan el cuerpo de antes de la V10.6q. NOISE viene apagado y, si lo subís, agrega un golpe corto.
  - Los hi-hats vuelven a ser brillantes: LOFI DUST, HIP HOP, 808, ACOUSTIC, DUB ROOTS, los kits suaves de GENE y el
    ride de JAZZ.
  - Redoblantes, palmas y cencerros no cambian.

## V10.6z8 — 2026-11-08 — beta

**Cambiado**
- Si cambiás un sonido mientras suena una canción, la canción respeta tu cambio. La pista lo mantiene hasta una tirada
  nueva de GENE, una carga, un salto o EDIT > RECALL. Las secciones siguen cambiando los pasos, la mezcla y los mutes.
- La calibración de PROX (FAR / NEAR) ahora toma la lectura del medio de 2,5 segundos. Quedate quieto con el celular
  mientras mide.
- AIR está suavizado y salta menos.
- GLO > SYSTEM 2 te dice dónde se editan sus valores.

## V10.6z7 — 2026-11-08 — beta

**Nuevo**
- **Velocity en las teclas.** F3..C5 suenan según la fuerza con que tocás y se calibran solas mientras tocás.
  - MENU > CONTROL > VELOCITY elige la curva: SOFT, NORMAL o HARD. Con OFF todas las notas suenan a 100, como antes.
  - VEL MIN pone el nivel mínimo.
  - La fila de arriba toca con tu promedio reciente.
- **Aftertouch.** Si apretás más fuerte una tecla que ya está sostenida, sirve como fuente de modulación (AT) y sale
  por MIDI. Los sonidos nuevos traen el aftertouch abriendo el filtro.
- MENU > CONTROL > AFTERTOUCH y VEL LEARN.
- En el editor web se ve la velocity en vivo.

## V10.6z6 — 2026-11-08 — beta

**Nuevo**
- SWARM toca una melodía según tu cercanía (primero PROX, después AIR), a tempo y en la escala de la pista. Con la
  escala cromática toca blues con blue notes.
- SWARM tiene un morph FAR / NEAR como DRUM-X: RATE, MOVE, TONE, NOISE y MOD de cada lado (EDIT > SWARM / SWARM 2).
- Cada dispositivo Bluetooth cercano suma modulación. CHAOS pone el máximo.

## V10.6z5 — 2026-11-08 — beta

**Nuevo**
- Un modo de prueba de velocity en las teclas, apagado de fábrica (el primer paso hacia la V10.6z7). En el editor web
  se ve en vivo.

**Cambiado**
- Más espacio libre en el firmware para lo que viene. No cambia ningún sonido.

## V10.6z4 — 2026-11-07 — beta

**Nuevo**
- Con una nota sonando:
  - Si mantenés **OCT-**, suena vibrato y entra de a poco, como una rueda de modulación.
  - Si mantenés **OCT+**, la nota sube con un bend.
- MENU > AUDIO > OCT BEND elige el rango: OFF, 1, 2, 3, 4, 5, 7 o 12 semitonos (2 de fábrica).
- Los dos efectos se graban y salen con MIDI OUT ALL.

**Cambiado**
- REC respeta cómo tocaste:
  - Guarda el largo de cada nota y graba el legato como SLIDE.
  - Pone a tiempo las notas en legato que entraron tarde.
  - Graba la velocity sin acentos falsos y pone la primera nota en el paso 1.
- Las pistas nuevas arrancan con GATE en 100 %.

## V10.6z3 — 2026-11-07 — beta

**Nuevo**
- Una conexión estable para las apps compañeras (versión 1.0). Las apps pueden preguntar qué versión tiene el equipo y
  seguir el transporte, los efectos punch-in y los mutes.
- Todos los parámetros automatizables de pista y los globales se controlan por MIDI de alta resolución (NRPN) y se
  graban. Con MIDI OUT ALL, mover una perilla manda NRPN.

## V10.6z2 — 2026-11-07 — **PÚBLICA**

**Arreglado**
- Algunos equipos se colgaban con el Bluetooth prendido. Ahora el segundo núcleo del procesador arranca solo con la
  alimentación normal, y no después de un SAFE START.

## V10.6z — 2026-11-07 — beta

**Arreglado**
- Los **FM-1 más nuevos** (vendidos desde fines de 2026, con el logo en el frente) traen otro chip de memoria. En esos
  equipos no andaban el guardado, GENE ni las actualizaciones. Ahora sí andan.

**Compatibilidad**
- Si tenés uno de los equipos nuevos, instalá la V10.6z o una posterior. En las anteriores no vas a poder guardar.

## V10.6y — 2026-11-07 — beta

**Arreglado**
- VOICE ya no distorsiona en vocales abiertas como "AH". Su nivel queda a la par de ANALOG.

**Nuevo**
- WORDS, KNOB 3 **CONS**: largo de las consonantes, de 50 a 400 %. Con LANG prendido, POS pasa a EDIT 1.

## V10.6x — 2026-11-07 — beta

**Cambiado**
- GENE JAZZ va en cualquier tempo, de balada a bebop según la energía de la tirada. El swing se endereza a medida que
  sube el tempo. La pantalla muestra la mitad del tempo que se siente.

## V10.6w — 2026-11-07 — beta

**Nuevo**
- GENE **HIP HOP**: cada tirada sale trap, drill, pluggnb, boom bap o lofi.
- GENE **JAZZ**: el patrón del ride y hi-hat en 2 y 4, walking bass, séptimas ii–V–I, comping de piano Charleston y
  swing.
- GENE **TECHNO ROCK**: sale rock o synth ochentoso.

**Cambiado**
- Baterías más brillantes y un 808 menos oscuro.
- El piano roll, las miniaturas de compás y los rieles de LIVE se pintan por nota, en los colores térmicos.

## V10.6v — 2026-11-07 — beta

**Nuevo**
- El componente de paso **RAMP**: desde un paso, un parámetro va deslizando hasta un destino durante 1–32 pasos o 1–16
  compases. La curva se elige: LIN, EXP, LOG, S, STEPS o ZIGZAG. Al final, y con STOP, vuelve deslizando a lo que marca
  la perilla.
- SWARM:
  - La mitad de arriba de OCTAVE camina por la escala.
  - Cada dispositivo Bluetooth nuevo cambia el timbre y tiene el suyo propio.
  - Perilla nueva **CHAOS** (reemplaza a SELF).

**Quitado**
- El componente de paso JUMP (lo reemplaza RAMP).

## V10.6u — 2026-11-07 — beta

**Cambiado**
- Los géneros de GENE se basan en los loops de referencia del autor:
  - CUMBIA a 76–92 BPM, con el güiro en la "y" y un kit más brillante.
  - EBM tiene una tirada a medio tiempo (148–156) con bajo en semicorcheas sin parar.
  - BAILE FUNK tiene sus palmas, el tamborzão y el mandelão (128–136).
  - PHONK tiene una tirada de phonk brasileño (130–156).
  - HOUSE, DEEP HOUSE y TECH HOUSE van más rápido.

## V10.6t — 2026-11-07 — beta

**Arreglado**
- Las canciones de GENE vuelven a sonar llenas:
  - Las intros tienen más partes.
  - Vuelven el giro y los hi-hats de DnB y breakbeat.
  - EXPLORE vuelve a ser aventurero.
- Los bombos de DRUM-X tienen más cuerpo.
- Se emparejó el volumen de los presets que sonaban muy fuerte (INIT SAW/PWM, ORGAN, TINE EP, WHISTLE, OCARINA y otros).

## V10.6s — 2026-11-07 — beta

**Nuevo**
- **SAVE > SONG > CLIPS** es una grilla de 6 pistas × 4 partes.
  - KNOB 1 elige la pista y KNOB 2 la parte.
  - OCT+ lanza esa celda en el compás siguiente y OCT- para la pista.
  - F3..B3 lanzan una parte entera.
  - REC graba cada lanzamiento como una fila de la canción.

**Compatibilidad**
- **Se retiraron formatos viejos.**
  - Los proyectos de las primeras versiones de JIANT (anteriores al formato 1.0.3) se rechazan y quedan sin tocar.
  - Los sonidos viejos PHYS MODEL, PERC y de batería GM ya no se convierten.
  - Un sonido DIGITAL carga como FM6 INIT.

## V10.6r — 2026-11-07 — beta

**Nuevo**
- DRUM-X **KEY MAP EXTENDED** viene de fábrica.
  - OCT +1 toca fills de verdad: redobles, bajadas de toms, flams, 3-3-2 y un crash en el próximo tiempo fuerte.
  - OCT -1 toca cualquier sonido cromático: KEY MAP 2..9 y BELL para melodías de cencerro.
- SCL > SCENE **DRUM GEN**: GENE escribe la parte del kit según el género. Cada tecla toca BASE, DENSE, BREAK o FILL.

## V10.6q — 2026-11-07 — beta

**Cambiado**
- DRUM-X suena mejor, sin funciones nuevas: ruido más limpio, menos aliasing, mejor palma 808 y perillas más suaves.
- Un cencerro clásico, estilo analógico.

## V10.6p — 2026-11-07 — beta

**Cambiado**
- GENE **PHONK**, **BAILE FUNK** y **EBM** reescritos para que suenen como los géneros de verdad:
  - Phonk: el preset nuevo **808 COWBELL** y sus riffs.
  - Baile funk: el tamborzão.
  - EBM: bajos analógicos en semicorcheas y baterías pesadas.

**Compatibilidad**
- **6 canciones en vez de 8.** Las canciones 7 y 8 quedan reservadas para un futuro banco de samples de batería. Un
  proyecto guardado en la 7 o la 8 abre en la 6. Si tenían música, te avisa una sola vez.
- **Hacé un backup antes de instalar.** El instalador ahora te pide el backup primero. El backup lee 8 o 6
  canciones. Al restaurar, te dice qué canciones quedaron en el archivo.

## V10.6o — 2026-11-07 — beta

**Nuevo**
- **SAVE > SONG > TIMELINE** muestra tu canción como bloques de colores.
  - Abrís una fila pista por pista: MUTE, FROM otra parte y su variación.
  - PLAY repite la fila y otro PLAY sigue la canción desde ahí.
  - OCT+ copia la fila y OCT- la borra.
- **SAVE > SONG > PARTS** muestra las cuatro partes como tarjetas. Elegís una para repetirla desde el compás siguiente.
  KNOB 4 cambia entre LOOP y SONG.

**Arreglado**
- Un STRUM largo grabado se reproducía demasiado rápido.

**Quitado**
- DRUM-X ACOUST.

## V10.6n — 2026-11-07 — beta

**Cambiado**
- La lista de géneros de GENE la armó el autor: 25 géneros, más EXPLORE y RANDOM. Los nuevos son HARD BASS, TRIBAL,
  CUMBIA, REGGAETON, DEMBOW, IDM GLITCH / AMBIENT / WEIRD, FUGA, ELECTRO METAL, TECHNO ROCK, DREAM POP, PHONK y BAILE
  FUNK.
- EXPLORE hace música más rara, pero musical.
- El dado de SCL > SCENE elige una tonalidad (casi siempre modos menores).

**Quitado**
- Los géneros que no quedaron en la lista nueva.

## V10.6m — 2026-11-06 — beta

**Cambiado**
- Los géneros de GENE mantienen su propia batería. EBM tiene muchos más patrones y bajos. Los fills van solo al final
  de una frase.
- Los géneros de club se arman como los toca un DJ:
  - Intro y groove.
  - Un break y un build de 4 compases (redoble, riser, high-pass y crash).
  - El drop.

**Nuevo**
- SCL > SCENE, patrón **GEN** de BASS / LEAD: GENE le escribe a la pista una línea en la tonalidad, y cada acorde la
  mueve.

## V10.6l — 2026-11-06 — beta

**Nuevo**
- Un logo nuevo "jiant fm" al encender, escrito en el mismo orden en que lo escribe a mano el autor.

**Arreglado**
- La primera vez que apretabas GENE después de encender salía siempre la misma canción. Ahora sale una nueva.

**Cambiado**
- EXPLORE se mueve (el filtro respira) en vez de tirar pasos para cualquier lado.

## V10.6k — 2026-11-06 — beta

**Cambiado**
- Más espacio libre para GENE. No cambia ningún sonido.
- El patrón BASS / LEAD y el estilo DRUM de SCL > SCENE se guardan con el proyecto.

**Compatibilidad**
- Los proyectos viejos abren con el primer patrón y el primer estilo.

## V10.6j — 2026-11-06 — beta

**Nuevo**
- Cada nota tiene su color en KEY, CHORD, ARP y SCENE: C es la más fría y B la más caliente.
- SCL > SCENE:
  - BASS y LEAD tocan un patrón sobre el acorde (KNOB 4).
  - El rol DRUM escribe un ritmo por tecla (KNOB 4 STYLE).

## V10.6i — 2026-11-06 — beta

**Cambiado**
- Se rehicieron los presets de fábrica de todos los motores para que se muevan: LFOs, ENV 2, modulación y filtro. El
  navegador muestra primero los sonidos normales, después los experimentales y al final los INIT.
- ANIMAL queda con 29 presets.

**Compatibilidad**
- Los números de preset se mantienen: los proyectos conservan sus sonidos y PROGRAM CHANGE sigue andando.
- Al cargar un sonido ya no se mantienen los slots de modulación viejos de MUTATE.

## V10.6h — 2026-11-06 — beta

**Nuevo**
- FX > DLY 3 TYPE **REVERSE**: cada repetición toca al revés lo último que sonó.

**Arreglado**
- Los números de PROGRAM CHANGE vuelven a ser los de antes de que existiera MATH.
- Las pistas viejas LOFI PULSE LD cargan como un órgano ANALOG.
- Los sonidos chip convertidos conservan su filtro.
- CC74 / CC71 mueven la página FILTER en los motores que no tienen su propio control de brillo.
- SWARM ya no confunde su propia voz con un dispositivo.

## V10.6g / V10.6f — 2026-11-06 — beta

**Cambiado**
- Se ahorró espacio dentro del firmware. Las palabras, los sonidos y los dibujos son iguales que antes.

## V10.6e — 2026-11-06 — beta

**Cambiado**
- **LOFI ahora es MATH**, solo con fórmulas (BYTE, FLOAT). Los sonidos MATH arrancan quietos y afinados.
- La banda nueva al encender: DRUM-X ACOUSTIC, ANALOG FAT BASS, PHASE GLASS PAD, FM6 TINE EP, VOICE CHOIR AAH y ANIMAL
  WHISTLE.
- Las voces tonales de ANIMAL tocan la nota que apretás.

**Compatibilidad**
- Un sonido chip viejo de LOFI, sea de un proyecto o de un preset de usuario, carga como el sonido ANALOG más
  parecido.

## V10.6d — 2026-11-06 — beta (incluye las versiones de desarrollo de la V10.6c de abajo)

**Nuevo**
- **SWARM**: si no hay nada enchufado al motor INPUT y BLUETOOTH AIR está escuchando, cada dispositivo que hay alrededor
  se vuelve una voz (hasta ocho). SOURCE elige entre SWARM y la entrada de audio, y los dos pueden sonar a la vez en
  dos pistas.
- INPUT pasa a llamarse **EXT**.
- GEN pasa a llamarse **GENE**, y su página muestra una doble hélice girando.
- De las versiones de desarrollo de la V10.6c (4 y 5 de noviembre):
  - **SAVE SONG AS**: copia una canción entera (A–D y el arreglo) a otro proyecto.
  - **FIT / SPAN** (SEQ > LENGTH > RHYTHM): metés cualquier cantidad de pasos en el largo de un loop, por ejemplo 18
    pasos contra 16.
  - **KEY SPLIT** (GLO > SYSTEM > KEY SPLIT): dos pistas en el teclado y en el MIDI externo.
  - Borrador y borrado:
    - Las canciones generadas quedan en un borrador hasta que las guardás como SONG o LOOP.
    - **ERASE** borra un proyecto o una sección.
  - Modulación:
    - Fuentes nuevas: envolventes de pista y seguidores.
    - Destinos más claros.
  - Mapa **EXTENDED** de DRUM-X: un fill por tecla, bombo y tom cromáticos, y efectos por golpe.
  - VOICE en más idiomas.
  - Los presets USER guardan la letra de VOICE.

**Quitado**
- La consola serie de desarrollo. El puerto USB ahora funciona como MENU > USB STEREO.

## V10.6c — 2026-11-03 — **PÚBLICA**

**Arreglado**
- La entrada de audio por USB (USB > HOST con una interfaz de audio, o USB IN+OUT) anda bien. Se arreglaron dos errores
  en cómo se recibía y remuestreaba el audio que entra. Se probó en el equipo.

**Cambiado** (de la V10.61, incluido acá)
- La página PROX:
  - KNOB 1 **MIN** y KNOB 2 **MAX** achican el campo, así no tenés que alejar tanto el celular.
  - KNOB 3 **SPEED** (1–5) elige qué tan rápido responde PROX.

---

## Versiones anteriores (resumen)

- **V10.47 – V10.61 (2 y 3 de noviembre de 2026)**:
  - El motor **INPUT** (audio por USB en una pista) y la fuente FOLLOW. USB HOST acepta interfaces de audio, también a
    48 kHz.
  - STEREO IMAGE en los sintes, con su propia página, y DLY R TIME.
  - El roll sigue al cursor de reproducción y REPEAT anda en tempos lentos.
  - El EQ y el TAPE del master ya no se resetean solos.
  - Un SAFE START para los equipos que quedaban sin imagen después de instalar.
  - Los sonidos de GEN se arreglaron después del cambio de presets.
- **V10.20 – V10.46 (1 y 2 de noviembre)**:
  - USB HOST para teclados MIDI.
  - Emparejamiento de Bluetooth MIDI que anda en Windows y Mac.
  - Clock MIDI de salida estable y BLUETOOTH AIR.
  - LFO DRIFT, ENV 2, el filtro LP24 y los intervalos de ANALOG PLS3 / SAW3.
  - Kit nuevo de DRUM-X HIP HOP.
  - Presets de fábrica más distintos entre sí.
  - Muchas páginas con dibujos que muestran qué hace cada una.
  - PROX más suave.
- **V10.1 – V10.19 (30 y 31 de octubre)**:
  - Llega el Bluetooth: BLE-MIDI de entrada y salida, y **PROX**, la distancia de tu celular como fuente de modulación.
  - SEQ > EUCLID y MODES reemplazan al primer MUTATE.
  - ERASE de secciones.
  - El aspecto del TIMELINE y el orden del menú SAVE.
- **V10 (30 de octubre)**:
  - Base nueva: TIMELINE, VAR y el motor ADD.
  - Se puede ir y volver al firmware oficial V15 / V16 de M-VAVE.
- **0.9.x (17 al 26 de octubre)**:
  - Los motores STRING y ADD.
  - El EQ de 4 bandas del master y TAPE.
  - El generador de canciones rediseñado y VOICE.
  - Stems por USB limpios, y la app JIANT Stems.
- **0.7 – 0.8 (15 y 16 de octubre)**: stems multipista por USB, mejoras en el secuenciador y en REC, y los machetes.
- **0.6.x (10 al 15 de octubre)**:
  - Seis pistas, SLICER, MUTATE y los componentes de paso.
  - MIDI OUT y PROGRAM CHANGE.
  - Audio en dos núcleos.
  - INIT SYSTEM (arrancar de cero al encender) y FM6 editable.
- **0.3 – 0.5 (9 de octubre)**:
  - DRUM-X FM, efectos punch-in, reverb y grain delay.
  - Los macros de HOME y el dado de SELECT.
  - El nivelador del master y un filtro en cada motor.
- **Antes de la 0.3 (2 al 8 de octubre)**: las betas de Felucca (0.4 – 1.1.5), el instalador web y el editor web.
