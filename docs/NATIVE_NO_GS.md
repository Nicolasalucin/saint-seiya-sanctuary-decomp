# El dibujador nuevo: el juego dibujado sin emular el GS (`--renderer=native`)

Al día con la 0.2.1 (2026-12-31). Lo que no dice otra cosa se midió ese día, en 16:9, en una PC (Ryzen 5 6600U con Radeon integrada, Windows 11) y en un teléfono (Motorola Moto G32: Snapdragon 680, Adreno 610, 4 GB, Android 13).

El emulador del chip de video de la consola (GS) no arranca: no recibe paquetes, no tiene sus 4 MB, no carga paletas y no dibuja nada. Los modelos se leen de los programas del VU1 antes de correrlos; las formas 2D, las texturas y los
materiales, de la lista de dibujo del juego. La placa los dibuja con programas propios o, si es muy vieja, sin programas. Lo que no se conoce **no se dibuja y se cuenta**: nada vuelve al GS.

Desde la 0.2.1 es el único que usa el juego. El de antes (`ref`, y su camino corto `fast`) queda escondido para las pruebas: es la referencia contra la que se compara todo, y pasa 450 de 450.

## Cómo se elige

| Dónde | Opción |
|---|---|
| `launcher.exe`, pestaña **Video** | **Renderizador**: con qué API (Auto / Vulkan / DX12 / GL 3.3 / GL 2.1 / GL 1.1) |
| `saves/saintseiya.ini` | `graficos = auto`, `vulkan`, `dx12`, `opengl`, `gl2` o `gl1` |
| Para una sola vez | `saintseiya.exe --native-backend=auto`, `vulkan`, `d3d12`, `gl3`, `gl2` o `gl1` (en Android, `vulkan`, `gles3`, `gles2` o `gles1`) |
| Para comparar | `--renderer=ref` o `--renderer=fast`: solo por línea de órdenes, sin opción en el launcher ni en el teléfono |

**`auto`, el valor de fábrica,** prueba Vulkan o Direct3D 12 y, si la placa no tiene ninguna, OpenGL 3.3, 2.1 y 1.1 (en Android, ES 3, 2 y 1.1): sección 6. Las claves `dibujador` y `mezcla_en_placa` de versiones anteriores se leen y no hacen nada.

## 1. ZERO GS

`native/guard.hpp`: cada entrada del emulador (subidas, paletas, copias, lecturas, lectura de paquetes, triángulos, cada pase de cómputo y de dibujo) llama a `touch()`. Cuenta con los tres dibujadores, para poder comprobar que cuenta, y con `native`
es un error: corta en Debug o con `SS_NATIVE_STRICT=1`, y en Release se anota y se dice una vez por lugar. Al salir se imprime la cuenta.

| 700 cuadros desde el arranque | gs_calls | gs_draws | gs_passes | errores |
|---|---|---|---|---|
| `ref` | 57.217 | 3.679 | 2.837 | — |
| `native` | 0 | 0 | 0 | 0 |

Con `native`, en todos los niveles de la sección 6, todas las corridas terminaron en `gs_calls 0, gs_draws 0, gs_passes 0, errors 0`. Lo comprueban solas `native_no_gs_test` y `native_ladder_test` (sección 11).

**Qué quiere decir y qué no.** Las formas 2D, las texturas y los materiales vienen del juego escritos con las etiquetas de paquete de la PS2: no hay otra fuente. `native` las lee como datos (esta textura, esta mezcla, estas esquinas), sin registros que
se ejecuten, sin direcciones ni páginas de memoria de video. Siguen existiendo, porque los usa el programa del juego y no el dibujo: los registros que el EE lee y escribe (señales, fin de lista, reloj de pantalla) y el orden de los envíos.
Tres programas chicos del VU1 que solo multiplican matrices siguen corriendo como C++ compilado.

## 2. De dónde sale cada cosa

El corte está en el hilo del VU1, antes del GS:

- **Modelos y efectos:** cuando el juego pide un programa del VU1, `native/scene.cpp` lo reconoce por el hash de su código y toma los datos de entrada (vértices, normales, colores, huesos de cada esquina, matrices, luces, niebla) en lugar de correrlo.
- **Lista de dibujo:** texturas, paletas, materiales, HUD, menús y texto (`scene::packet`).
- **Mallas:** se guardan una vez en la placa, por hash de sus datos. En una partida completa, 2.662.025 dibujos salieron de mallas ya guardadas y 4.638 de mallas nuevas. El hash se calcula en cada imagen: es una comprobación, no una lectura nueva.
- **Texturas:** cada par de imagen y paleta se convierte una vez a RGBA8. De 366.391 subidas del juego salieron 333 texturas (57,9 MB). Dos imágenes en el mismo lugar (la cara de un luchador) se apilan, y las que llegan en tiras (las películas) se juntan en una sola.

| Programa del VU1 | Qué es | Pipeline |
|---|---|---|
| `1D0BFF0970085067` | arena y cielo | estático |
| `0284B2EEA31261D6` | arena | estático |
| `3F30F16EC18C55F2` | arena con luces | estático |
| `DABCEE13A099B50F` | luchador, un hueso por esquina | con huesos |
| `5883F7119141451D` | luchador, dos huesos por esquina, y siluetas | con huesos |
| `58C69C99B194DBB5`, `C18DAD1B6B5464EC` | reflejo de la armadura | con huesos |
| `48220D876E39A752`, `527385B8302EA055` | sombras proyectadas | estático, con la silueta como textura |
| `36956763E3D41C39` | arena con luces, en otros escenarios | estático |
| `C6428DEDD17285E5`, `8905FEA37D15FDE7` | el cuerpo entero de un color (un destello) | con huesos |
| `826BBF8C83A09D2C` | cosmo y destellos | efectos |
| `CFB142F7383AF199` | rayos y estelas | efectos |
| `6D76010AD8CB62C2`, `AD85F93035545AE6` | partículas y chispas (siempre de frente a la cámara) | efectos |
| lista de dibujo | HUD, menús, texto, películas, pantallas de brillo | 2D |

Otros nueve programas solo preparan los datos del siguiente: se hace en el programa de la placa. `DEF947F9349C3D29` no dibuja nada.

**Lo que nadie ve no se dibuja.** Se descartan las piezas de la arena y las partes de los luchadores que quedan fuera de la imagen. `SS_NATIVE_CHECK_CULL=1` las dibuja igual, encima de todo: las imágenes salen idénticas byte a byte.

**El reflejo de la armadura va junto con su base.** El juego dibuja el cuerpo entero y después todos los reflejos, con las mismas esquinas. Con Vulkan y Direct3D 12 van de una vez; contra dibujarlos por separado (`SS_NATIVE_JOIN=0`) hay como mucho 2 niveles de diferencia. Con las dos cosas, la misma cinta de pelea
pasó de 225 a 101 dibujos por imagen.

**El borde de la pantalla.** Los programas del juego miran si un triángulo se sale de su pantalla de 4096 o queda a menos de 1 de la cámara. Se leyeron todos: tres (`0284B2EEA31261D6`, `3F30F16EC18C55F2`, `48220D876E39A752`) lo cortan en ese borde y los demás lo descartan
entero. `native` hace lo mismo (`native/cut.hpp`): si no, falta piso o sobra humo cuando la cámara se acerca.

**Contra la memoria del juego.** Las matrices que llegan en los paquetes se compararon con las de `[0x4EE03C]+0x100` (cámara), `luchador+0x1E0` y los 51 huesos de `[luchador+1060]` (`+0x40`), con una foto de la memoria por V-blank, en 300 imágenes de pelea: la
cámara aparece en las 300; la matriz propia del luchador, en 480 de 600 (dos luchadores); huesos, 41 y 33 de 51 por imagen. Los que faltan no tienen malla dibujada. El dibujo y la interpolación usan las matrices de los paquetes, no las de la memoria: el hilo
del dibujo va detrás del juego y leer la memoria desde ahí mezclaría cuadros.

## 3. Cobertura

Un paquete es un modelo o una tanda 2D. Partida completa: menú, selección, presentación y pelea de Milo contra Aldebaran (7.683 imágenes). Menús: el recorrido de siempre (3.315).

| | Partida completa: paquetes | esquinas | Menús: paquetes | esquinas |
|---|---|---|---|---|
| Luchadores | 753.636 (22,0 %) | 24,6 % | 132.467 (25,2 %) | 32,4 % |
| Escenario y cielo | 2.094.720 (61,2 %) | 71,4 % | 252.532 (48,1 %) | 54,8 % |
| Efectos | 186.830 (5,5 %) | 3,3 % | 95.024 (18,1 %) | 12,1 % |
| HUD, menús y texto | 385.635 (11,3 %) | 0,7 % | 45.113 (8,6 %) | 0,7 % |
| **Sin dibujar (`unmapped_packets`)** | **0** | **0** | **0** | **0** |

**El barrido.** Las mismas cuentas en 29 corridas desde el arranque: los 24 personajes contra rivales y escenarios distintos, tres duelos más, los primeros 36.000 cuadros de la historia (12 minutos) y 30.000 del título y sus demostraciones. Las 29 terminaron con
**`unmapped_packets 0`**. El barrido encontró lo que una sola pelea no mostraba: cuatro programas del VU1, texturas de 4 bits, películas en tiras, una suma que se hace una sola vez por píxel y el cuadro usado como su propia textura. Con la 0.2 se repitieron los 24 personajes en Vulkan,
OpenGL 3.3, 2.1 y 1.1 (312 corridas) y los 36.000 cuadros de la historia: 0 en todas.

No es una prueba de que no falte nada: la historia no se recorrió hasta el final y no se probaron todas las técnicas de cada personaje. Lo que no se conoce se omite y queda anotado con su hash. Todavía sin equivalente, por si aparecen: líneas y puntos 2D, texturas que
repiten una parte de sí mismas, subidas parciales de imágenes con paleta y otras pruebas del alfa del cuadro. Ninguno apareció.

## 4. La imagen contra `ref`

**Que no falten paquetes no quiere decir que la imagen esté bien.** Con `unmapped_packets` en 0 llegaron a faltar el título sobre las demostraciones, el desenfoque de algunas cinemáticas y una luz: lo mostró comparar imágenes en cada corrida. Mismos cuadros, PS2 fiel, 512x512:

| Escena (imágenes) | Vulkan, Direct3D 12, OpenGL 3.3 y 2.1: peor PSNR | a más de 32 niveles | OpenGL 1.1: peor PSNR | OpenGL 1.1 sin extensiones |
|---|---|---|---|---|
| Pelea (21) | 39,0 dB | 0,0006 % | 36,0 dB | — |
| BBA de Aldebaran (13) | 40,9 dB | 0,0003 % | 34,1 dB | 32,7 dB |
| Un choque de dos BBA, con rayos y estelas (24) | 33,1 dB | 0,0002 % | 32,4 dB | 28,7 dB |
| BBA de Milo (23) | 35,8 dB | 0,0001 % | 32,3 dB | 30,9 dB |
| Menú principal (18) | 40,1 dB | 0,0036 % | 36,5 dB | 33,3 dB |

Las cuatro API de la primera columna dan contra `ref` lo mismo. Entre ellas, contra Vulkan: Direct3D 12, 91 dB o más; OpenGL 3.3, 60 o más; OpenGL 2.1, 57 o más, y 53 si los huesos los mueve el procesador. En recorridos largos (historia, demostraciones y cinco duelos) quedó **1 cuadro de 843** por debajo de 35 dB: el del sol.

No es bit a bit, y no puede serlo: los bordes de los triángulos y el filtro de las texturas los redondea la placa. Lo que se ve si se comparan los cuadros:

- **El destello del sol y de las antorchas, una imagen tarde cuando algo los tapa.** El juego pregunta si la luz está tapada leyendo la profundidad; `native` contesta con la respuesta anterior para no frenar (F-0279). Es también la única diferencia en la memoria del juego: pocos
  bytes, un turno. Los ciclos del EE son los mismos.
- **Dos superficies a la misma altura** (una marca pegada al piso, un piso roto): también parpadean en el original, y acá puede ganar la otra.
- En los modelos, la prueba de alfa de dos pasadas se hace por tanda y no triángulo por triángulo. En lo 2D va en orden.
- Suavizado de bordes de las siluetas de `5883F7119141451D`: no se hace.

Lo que hubo que copiar del original para llegar a esto: los colores de cada esquina son números enteros (127,99 vale 127, y una prueba de alfa lo nota); los vértices van a la grilla de 1/16 de píxel (F-0278); una profundidad de más de 24 bits es la más cercana; y un alfa mayor que `0x80`
resta del cuadro lo que le sobra (la barra de cosmo llena), en tres pasos con la mezcla de la placa.

**Mejorado** (brillo, daño y sangre) da la misma imagen que con `ref`, salvo dos errores del dibujador viejo que acá no están (F-0278). El daño se sortea entre hilos: dos corridas iguales ponen alguna marca en otro lado, también con `ref`.

## 5. Cuadros intermedios

`native/tween.hpp`. No se empareja ningún triángulo: se vuelve a dibujar la imagen nueva con sus matrices a mitad de camino.

- **Modelos:** se reconocen por el hash de su malla y el orden en que aparecen. Los 51 huesos y la matriz del luchador son los de los paquetes, iguales a los de la memoria del juego (sección 2).
- **Huesos:** el giro va por el arco (cuaterniones) y el lugar, en línea recta.
- **Cámara:** se mezclan el lugar y el giro del ojo, no la matriz. También las matrices de las sombras.
- **Cortes:** más de 20 grados o de 60 unidades entre dos imágenes y no hay camino. Un hueso que salta más de 30 unidades queda en su lugar nuevo y los demás siguen.
- **Lo 2D no se mezcla:** se ve el HUD de la imagen nueva.

El final del camino contra la imagen real da 63,1 dB de media en PS2 fiel y 60,1 en Mejorado (peor cuadro, 55,4 y 54,6). Buscar los modelos cuesta un paso por modelo, sin triángulos, y desaparece el búfer doble que `ref` usa para mezclar. Si la placa se atrasa, las intermedias ceden primero.

## 6. La escalera: con qué placas anda

Todos los niveles comparten la escena, las mallas, las texturas, los mods y el guardián de ZERO GS. Cambia solo la capa que le habla a la placa. En `auto` se prueban de arriba hacia abajo: si uno no abre, el registro dice por qué en un renglón (`cannot use OpenGL 3.3: ...`) y sigue el próximo.

- **Windows:** Vulkan, Direct3D 12, OpenGL 3.3, 2.1, 1.1 y, si no hay ninguna placa, Vulkan o Direct3D 12 por procesador.
- **Android:** Vulkan, OpenGL ES 3.0, 2.0 y 1.1.
- Si se pide uno por su nombre, se empieza ahí y solo se baja. Si no anda ninguno, el programa avisa y termina: no vuelve al GS en silencio.

### Qué pide y qué da cada nivel

| Nivel | Pide | Sombreadores | Los 51 huesos | Aspecto | Imágenes intermedias | De fábrica |
|---|---|---|---|---|---|---|
| **1.** `vulkan` | Vulkan | WGSL | en la placa | PS2 fiel y **Mejorado** | sí | 60 pasos por segundo en PC, 50 en Android |
| **1.** `d3d12` | Direct3D 12 | WGSL | en la placa | PS2 fiel y **Mejorado** | sí | 60 |
| **2.** `gl3`, `gles3` | OpenGL 3.3 u OpenGL ES 3.0 | GLSL 3.30 y ES 3.00 | en la placa, leídos de una textura | PS2 fiel | sí | 50 |
| **3.** `gl2`, `gles2` | OpenGL 2.1 con `framebuffer_object`, u OpenGL ES 2.0 | GLSL 1.20 y ES 1.00 | en una PC, `mat4`, `mat4x3` o procesador, según la placa; en un teléfono, procesador | PS2 fiel | apagadas; F8 las prende | 50 |
| **4.** `gl1`, `gles1` | OpenGL 1.1 u OpenGL ES 1.1, con profundidad de 16 bits | ninguno | procesador | PS2 fiel, aproximado | no hay | 50 |

Con OpenGL no hay brillo ni `blit.wgsl`, y se avisa al arrancar. El daño y la sangre de Mejorado se dibujan en una versión económica (F-0303); lo demás es la imagen de PS2 fiel. En los teléfonos, el `.apk` de 64 bits pide Android 10 y el de 32, Android 5 (sección 8).

**Los 51 huesos.** Un modelo usa hasta 51. Una placa vieja promete solo 128 números de cuatro para sus programas; 51 matrices enteras son 204 y recortadas a tres filas, 153. Se le pregunta cuántos tiene: con 236 o más van enteras (`mat4`); con 185 o más, recortadas (`mat4x3`); si no, las esquinas las mueve
el procesador, que sirve en cualquier placa. En un teléfono con ES 2 los mueve siempre el procesador: ahí cada llamada a la placa cuesta unos 45 microsegundos y los huesos piden una por tira (F-0306). No se pide nada que OpenGL 2.1 y ES 2.0 no garanticen: ni búferes de uniformes, ni `VAO`, ni `texelFetch`, ni cuentas de bits. Las texturas de tamaño libre pasan a potencia de dos si la placa no las acepta.

**El nivel sin sombreadores.** Alcanza con OpenGL 1.1 a secas. Las sombras, los desenfoques y las estelas salen copiando pedazos de la imagen a una textura. Lo que no puede igualar:

- Queda entre 1,6 y 2,6 niveles más claro, parejo: la consola tira los decimales en cada capa y la placa redondea.
- Los destellos con muchas chispas, algo más claros. Un alfa mayor que 1 (la barra de cosmo llena) no se puede mezclar.
- En OpenGL ES 1.1 no se puede leer la profundidad: el sol no brilla.
- De los filtros de pantalla, `nitida` y `suave` son el mismo.

**Los bordes.** Cada OpenGL decide qué píxel entra cuando un borde pasa justo por el centro. Al abrir se dibuja un cuadrado de prueba; si la placa no elige los del juego, las esquinas van 1/32 de píxel antes (F-0280).

### Qué se probó y dónde

**Hardware real** quiere decir con el controlador de esa API en un equipo que la trae. **Contexto forzado** es pedirle a una placa moderna que se comporte como una vieja: prueba que el código no usa nada de más y que la imagen está bien, pero **no** dice a qué velocidad iría la placa vieja.

| Nivel | Hardware real | Contexto forzado |
|---|---|---|
| `vulkan` | Radeon integrada (PC) y Adreno 610 (Moto G32), en 64 y en 32 bits | — |
| `d3d12` | Radeon integrada | — |
| `gl3` / `gles3` | OpenGL ES 3 en el Moto G32, en 64 y en 32 bits | OpenGL 3.3 en la Radeon |
| `gl2` / `gles2` | OpenGL ES 2 en el Moto G32, en 64 y en 32 bits | OpenGL 2.1 en la Radeon; en los dos, también con la placa declarando 128 uniformes, para ejercitar el procesador |
| `gl1` / `gles1` | OpenGL ES 1.1 en el Moto G32, y `GDI Generic`, el OpenGL 1.1 por procesador de Windows | OpenGL 1.1 en la Radeon, con y sin extensiones |

**No se probó** en una PC de verdad vieja (una placa que solo tenga OpenGL 2.1 o 1.4), ni en un Moto E20, ni en placas Intel o NVIDIA. De las Mali, solo la T720 del Galaxy J2 Prime, con OpenGL ES (sección 8). Por lo que declaran sus fabricantes, a Intel HD 2000 y 3000 y a GMA 4500 les tocaría OpenGL 2.1; a GMA 900 y 950, el
nivel sin sombreadores. Además, el programa pide Windows 10 y un procesador con SSE4.1.

**Sin controlador de la placa, Windows ofrece `GDI Generic`:** OpenGL 1.1 dibujado por el procesador. Es lo que suele haber detrás de un «OpenGL 1.1» en una PC moderna. Anda, con 6 a 8 imágenes por segundo; lo que corresponde es instalar el controlador. Tiene tres defectos propios que el programa esquiva (F-0285).

### Una placa que no llega no frena el juego

El juego espera al dibujo. Con una placa lenta eso lo ponía en cámara lenta y cortaba el sonido. Con ventana, si una imagen está por salir y ya hay otra completa esperando, la primera se saltea; el juego puede ir hasta 30 refrescos adelante. Y cuando el juego va atrasado, deja de esperar las respuestas
sobre las luces tapadas y usa la última (F-0279, F-0283).

| 16:9, en ventana | Antes | Ahora |
|---|---|---|
| Vulkan con 100 ms por imagen a propósito, pelea | 19,0 pasos por segundo | 60,0, con 9,7 imágenes por segundo |
| Lo mismo en el menú principal | 10 pasos por segundo | 60, con 10 imágenes por segundo |
| `GDI Generic`, del encendido a la pelea (8.200 cuadros) | 18,9 pasos por segundo | 50,0, sin ningún tramo lento |
| Moto G32 con 100 ms por imagen a propósito | 17,6 a 18,2 pasos por segundo, 376 cortes de sonido | 50, 9 imágenes por segundo, 0 cortes |

Lo que se ve: en el menú principal, que se apoya en la imagen anterior, puede quedar una estela de esa imagen.

### Perder la placa

Android quita la placa al salir de la aplicación y un controlador se la puede quitar a cualquiera. Las texturas y las mallas se guardan también en la memoria del programa y se mandan otra vez. Quitándosela cada 90 imágenes, el Moto vuelve en 46 a 65 ms (ES 3), 35 a 40 (ES 2) y 38 a 43 (ES 1.1), a 50 pasos y sin cortes
de sonido. En la PC, 54 de 54 veces en cada nivel. Salir de la aplicación 3 y 8 segundos y volver anda en Vulkan, ES 3, ES 2 y ES 1.1. Una cinemática que se apoya en la imagen anterior puede verse más oscura un momento.

## 7. Medidas

### Antes y después, en la PC

«Antes» es la versión del 2026-12-30 (`1e54c05`), corrida al lado, alternando. La cinta son 50 cuadros de consola grabados que se repiten sin el juego: mide el dibujo, no lo que se ve al jugar.

| Sin ventana y sin tope, imágenes por segundo | Antes | 0.2 |
|---|---|---|
| Pelea, PS2 fiel | 413 a 416 | **483 a 491** |
| Pelea, Mejorado | 385 a 390 | **442 a 446** |
| BBA, Mejorado | 419 a 420 | **460 a 471** |
| La cinta de pelea del documento anterior | 424 | **498** |
| La cinta del menú del documento anterior | 892 | **1.169** |

En la cinta de pelea, el hilo de dibujo pasó de 0,48 a 0,40 ms por imagen, el que lee la lista, de 2,41 a 2,04 y la placa, de 0,93 a 0,75. Hoy manda el que lee la lista.

### El juego en ventana, por nivel (PC)

Pelea, PS2 fiel, tope de 120 imágenes por segundo, 1280x720. La media y el máximo de CPU son sobre un núcleo.

| | Imágenes por segundo | CPU, % | Placa, % | RAM, MB | VRAM, MB |
|---|---|---|---|---|---|
| Vulkan | 120,0 | 54 / 69 | 38 / 39 | 498 | 392 |
| Vulkan, Mejorado | 120,0 | 54 / 66 | 38 / 41 | 507 | 394 |
| Direct3D 12 | 120,0 | 60 / 66 | 39 / 41 | 501 | 375 |
| OpenGL 3.3 (forzado) | 119,9 | 60 / 72 | 31 / 35 | 364 a 375 | 113 a 121 |
| OpenGL 2.1 (forzado, intermedias prendidas) | 120,0 | 72 / 84 | 31 / 44 | 371 a 383 | 119 a 127 |
| OpenGL 2.1, huesos por procesador (forzado, intermedias prendidas) | 120,0 | 66 / 78 | 28 / 30 | 362 a 374 | 110 a 118 |
| OpenGL 1.1 (forzado) | 25, las del juego | 36 / 39 | 5 / 6 | 377 | 113 |
| OpenGL 1.1 sin extensiones (forzado) | 24,8 | 36 / 42 | 6 | 370 | 121 |

En el juego sin tope manda el hilo que hace de procesador de la consola. **Cinco minutos seguidos** de pelea en Mejorado a 120: 50,0 pasos y 118,1 imágenes por segundo; la memoria sube de 639 a 654 MB en los primeros tres minutos y ahí se queda; la de video, de 388 a 395 MB. Del arranque a la primera imagen de la pelea: 1,5 s (Direct3D
12, 2,1 s).

**El clásico contra el nuevo**, la misma pelea en ventana, 16:9 y tope 120, una corrida de cada uno, seguidas:

| | Imágenes por segundo | CPU, % de un núcleo (media / máxima) | Placa, % (media / máxima) | RAM, MB | VRAM, MB |
|---|---|---|---|---|---|
| Clásico, PS2 fiel | 77 a 101 | 177 / 209 | 85 / 89 | 694 | 457 |
| **Nuevo, PS2 fiel** | **120** | 54 / 63 | 38 / 40 | 494 | 388 |
| Clásico, Mejorado | 69 a 96 | 216 / 263 | 67 / 74 | 1.016 | 906 |
| **Nuevo, Mejorado** | **120** | 54 / 66 | 38 / 42 | 511 | 397 |

**Una PC sin Vulkan ni Direct3D 12**, la misma pelea:

| | Pasos por segundo | Imágenes por segundo | CPU, % de un núcleo | RAM, MB |
|---|---|---|---|---|
| El dibujador clásico, por procesador (lo que había) | 13,2 a 13,8: cámara lenta y sonido cortado | — | 110 | 147 |
| El nuevo con OpenGL 2.1 (forzado) | 50,0 | 25 | 33 | 367 |
| El nuevo con `GDI Generic` (real, sin placa) | 50,0 | 6,3 a 8,0 | 124 | 221 |
| El nuevo con Direct3D 12 por procesador (WARP) | 20 | 1,7 | — | — |

### El Moto G32

Desenchufado, 16:9, 26 a 28 °C, estado térmico 0 y ningún corte de sonido en estas corridas; siempre 50 pasos por segundo. El tope de fábrica es 60.

| Pelea | Antes, tope 60 | 0.2, tope 60 | 0.2, tope 120 | Mediana y 95 % con tope 60, ms | RAM, MB |
|---|---|---|---|---|---|
| Vulkan, PS2 fiel | 60,0 | 59,8 | 114 a 119 | 16,5 / 22,6 | 273 a 298 |
| Vulkan, Mejorado | 50,6 a 54,4 | **59,8** | 71 a 86 | 16,7 / 21,9 | 279 a 291 |
| Un BBA en Mejorado | 58,9 a 59,4 | 59,6 | 111 | 16,7 / 23,3 | 291 |
| La pelea que sigue a ese BBA, en Mejorado, con daño y sangre | — | 56,8 | 63 | 16,7 / 23,3 | 291 |
| OpenGL ES 3 | no existía | 59,7 | 77 | 16,5 / 21,9 | 247 a 260 |
| OpenGL ES 2 | no existía | 25, las del juego | 25 | 40,0 / 42,7 | 241 a 259 |
| OpenGL ES 1.1 | no existía | 25, las del juego | 25 | 39,9 / 45,1 | 251 a 276 |

**Con las armaduras rotas de la 0.2.1** (Mejorado, tope 60, 31 °C, el teléfono solo y ya caliente; antes = la primera versión de las roturas nuevas; F-0296):

| | Antes | Ahora | Placa por imagen, mediana y 95 %, ms |
|---|---|---|---|
| Pelea, sin daño | 58,6 | 58,6 | 9,6 / 17,1 |
| Pelea, las dos en Crítica | 42 | **59,0** | 9,3 / 16,4 |
| Un BBA, sin daño | — | 59,2 | 6,4 / 19,8 |
| Un BBA, las dos en Crítica | — | **57,5** | 10,1 / 20,6 |

RAM: 310 a 351 MB. En ese BBA hay un plano de unos 2 segundos con las dos armaduras ocupando la pantalla: la placa tarda 16,4 ms por imagen y se ven 43. Lo demás va de 54 a 60.

**Con la v0.2.1 terminada (F-0305), el daño y la sangre caen dentro del BBA.** Tres vueltas de cada una, en imágenes por segundo: pelea sana 59,3 a 59,8; en Crítica 59,7 a 59,8; BBA sano 57,0 a 58,1; BBA en Crítica 56,5 a 56,8; la Aguja Escarlata de Milo entera, 57,2 a 57,6, y sus planos más cercanos, 55,1 a 56,9. Siempre a 50 pasos, con 333 a 372 MB y 28 °C.

En el menú principal: Vulkan, 57 a 60; ES 3, 57 a 60; ES 2 y ES 1.1, 48 a 50. Antes daba 2 con Vulkan y cortaba el sonido (F-0279).

**El primer arranque.** La placa compila los programas de dibujo la primera vez, y eso trababa el juego unos 2 segundos. Ahora los conocidos se compilan de fondo desde que se abre la aplicación, se guardan, y mientras el exacto no está se dibuja con uno general que da la misma imagen. El mismo recorrido, de abrir
la aplicación a la pelea, en Mejorado y con tope 60:

| | Imágenes a más de 50 ms | Por el juego, que está cargando | Por compilar programas | Mediana y 95 %, ms |
|---|---|---|---|---|
| Recién instalada, sin nada guardado | 28 de 8.350 | 19 | 1, de 168 ms | 17,1 / 21,4 |
| La segunda vez | 21 de 8.353 | 20 | 0 | 17,0 / 21,5 |

La peor de cada una, 1,0 y 1,3 s, aparece apenas se abre, mientras el juego carga. Los cortes de sonido (71 y 46) también eran del arranque y las cargas; desde que una cola vacía se rearma (F-0300) son 8 y 9, y los que se oyen, 3 y 4.

**Cinco minutos seguidos** en Mejorado: 57,3 imágenes por segundo con el registro prendido, 329 MB sin crecer, 28,0 °C de punta a punta.

## 8. Teléfonos de 32 bits y Android mínimo

El juego y el motor compilan para `armeabi-v7a` y corren **en el Moto G32 con un `.apk` de 32 bits**: la misma pelea con las mismas teclas da los mismos 36 MB de memoria del juego, sin un byte distinto, y los mismos ciclos que en 64 bits (F-0282). Pide un procesador con NEON.

| | 64 bits | 32 bits |
|---|---|---|
| `libmain.so` / `.apk` | 93,2 / 33,6 MB | 64,3 / 31,5 MB |
| Hilo del juego, ms de los 20 que dura cada paso | 13,8 a 14,8 | 17,0 a 17,7 |
| Vulkan, tope 60 y tope 120 | 59,8 y 114 a 119 | 59,9 y 116 |
| Mejorado, tope 60 y tope 120 | 59,8 y 71 a 86 | 59,8 y 69 |
| OpenGL ES 3, tope 60 y tope 120 | 59,7 y 77 | 59,8 y 75 |
| OpenGL ES 2 y ES 1.1 | 25, las del juego | 25, las del juego |
| RAM | 241 a 298 MB | 231 a 324 MB |

Le queda poco margen al procesador: en un teléfono más lento que el Moto G32 el juego puede no llegar a los 50 pasos. Un Moto E20 real no se probó.

**El mínimo: Android 10 el de 64 bits, Android 5 el de 32 (`minSdkVersion` 29 y 21).** El 21 es lo más bajo que aceptan el compilador (NDK r28) y SDL3. Lo que falta en un Android viejo se busca al arrancar o se reemplaza (F-0288). Se temía que las variables por hilo, que antes de Android 10 se emulan, frenaran
el juego: en el Moto G32 la de Android 5 ocupa 88 % de un núcleo y la de Android 10, medida unas horas antes, entre 85 y 88 %. Un teléfono de 64 bits con Android 5 a 9 usa el de 32.

**Un teléfono de 2016 de verdad.** Galaxy J2 Prime (Cortex-A53 a 1,4 GHz, Mali-T720, 1,44 GB, Android 6.0.1), con OpenGL ES 3 y PS2 fiel:

| Dónde | Pasos por segundo (de 50) | Imágenes por segundo |
|---|---|---|
| Idiomas | 50 | 50 |
| Menú principal | 35 a 50 | 10 a 22 |
| Selección de personajes | 24 a 43 | 8 a 28 |
| Pelea | 17 a 19 | 11 a 12 |

Usa 240 MB en la pelea (367 como mucho en los menús) y queda en 32 °C. El menú andaba a 0,2 imágenes por segundo hasta que se encontró por qué (F-0287). Con ES 2 y ES 1.1 la pelea daba 8 a 9 imágenes.

**Esa tabla es de antes de saltear imágenes (F-0290).** Al hilo del juego no le alcanzaba un núcleo entero y todo iba en cámara lenta. Ahora la misma pelea va a 50 pasos por segundo, la velocidad normal, con 9,6 a 10,2 imágenes: se juega, pero no se ve fluida.

**Y eso también quedó viejo (F-0304).** Con la imagen a la mitad de tamaño y el código de 32 bits rehecho, la pelea da 24,2 imágenes por segundo, 21,4 en el peor segundo, y la cinemática de la Aguja Escarlata con daño y sangre, 24,6. El juego hace 25: no hay mucho más para ganar sin imágenes agregadas.

**Con OpenGL ES 2.0 forzado (`--native-backend=gles2`) da casi lo mismo** (F-0306): 24,4 en la pelea y 24,7 en la cinemática, con 218 MB en lugar de 248. Sin ninguna extensión, con 128 uniformes y precisión media (`SS_NATIVE_GL_BARE=1`), 24,7 en las dos, con algunos puntos sueltos alrededor de los resplandores. Es ES 2.0 sobre una placa que soporta ES 3.1: un teléfono que tenga solo ES 2.0 no se probó.

## 9. Mods

Los mismos archivos de siempre: no hay que rehacer nada. Lo que se agregó después de la 0.2 (manifiesto corto, mapas de material, `bloom` y los demás ajustes de la imagen, datos de la pelea en `blit.wgsl`) está en [NATIVE_MODS_GUIDE.md](NATIVE_MODS_GUIDE.md). Un mod de texturas se reconoce por el contenido de la imagen (tamaño, puntos y paleta), y `native` tiene esos tres datos antes de crear la textura.

| Qué trae el mod | Vulkan y Direct3D 12 | OpenGL, los tres niveles | Prueba |
|---|---|---|---|
| `textures/*.png` | Anda | Anda | Con 4.782 imágenes iguales a las del juego, las mismas imágenes que sin mod en los cuatro niveles; con colores invertidos y a 4x cambian los mismos cuadros en los cuatro |
| Un `.png` de otra pantalla | No cuesta nada | Lo mismo | Los mismos MB subidos por imagen que sin mod. Moto G32: 113,3 y 113,6 imágenes por segundo sin él y con él (ES 3, 73,1 y 73,0) |
| Mapas `_m`, `_r`, `_e` | Andan en Mejorado | No se cargan | En PS2 fiel, las mismas imágenes byte a byte y 0 mapas cargados; Vulkan y Direct3D 12 se diferencian en 1 nivel como mucho |
| `shaders/blit.wgsl` | Anda | Se ignora, con aviso | En ventana, puesto y sacado. Uno roto se rechaza y queda el de fábrica |
| `shaders/gs.wgsl` | Se ignora, con aviso | Se ignora, con aviso | Es el programa del GS, que acá no existe. El resto del mod sigue |
| `audio/`, `text/`, Latino | Andan | Andan | El sonido del chip es igual byte a byte al de `ref` en todos los niveles |
| `config/graphics.json` (brillo, daño, sangre) | Anda | Queda apagado, con aviso | Vulkan los aplica; con OpenGL la imagen no cambia |
| `config/characters/*.ini` | Se aplica en Mejorado | Se lee y no se ve | Probado con uno de Hyoga |

Un mod que pide `vulkan` o `d3d12` en su `mod.json` no se carga con OpenGL y lo dice.

En el Moto G32, un paquete completo de 4.782 `.png` da 114,4 y 114,7 imágenes por segundo, contra 103,8 y 114,9 sin mod (tope 120, corridas alternadas), siempre a 50 pasos y sin cortes. En la v0.2 eran 93 contra 113: de una imagen del mod no se sabía que no tenía nada transparente y sus dibujos no se podían juntar (F-0286). En la PC, un mod de tamaño original no cuesta nada medible y uno a 4x, 0,5 ms de placa por imagen. Hay lugar para 256 MB de imágenes: al llenarse sale la que hace más que no se usa.

## 10. El juego a 60 Hz

`frecuencia = 60` da los pasos de la versión japonesa: 30 imágenes del juego por segundo en lugar de 25, cada una con menos tiempo adentro.

**El reloj de la ronda, arreglado.** Bajaba una unidad cada 2,00 s a 60 y cada 1,67 a 50: una ronda de 90 duraba 180 s y no 150. El programa original divide dos veces por la frecuencia del video (F-0277). Ahora divide siempre por la del disco: 150,03 s a 60 y 149,99 a 50. A 50 nada cambió: 450 de 450.

Menús, video de apertura, golpes, un BBA, el QTE de Atenea y 4 minutos de historia se corrieron a 50 y a 60 con las teclas en el mismo segundo: la misma velocidad, los mismos daños y la voz a menos de 0,1 s de la imagen, también con el mod Latino. No se encontró una escena que falle. Lo distinto: algunos cambios de pantalla tardan 0,3
a 0,4 s menos.

**De fábrica, `frecuencia = auto`:** 60 en una PC, con ventana y Vulkan o Direct3D 12 en una placa de verdad; 50 en lo demás (OpenGL, Android). `50` o `60` en `saves/saintseiya.ini` y `--hz` mandan. Quien viene de la v1.1 tiene `frecuencia = 50` escrito y sigue en 50. ONLINE va siempre a 60.

## 11. Pruebas y cómo repetir las medidas

- **`native_no_gs_test`** (en `ctest`, sin el juego): paquetes inventados por la misma entrada que los reales. ZERO GS con lo conocido y con 400 cuadros al azar, y el corte con `SS_NATIVE_STRICT=1`; texturas de 32, 24, 16, 8 y 4 bits, apiladas y en tiras; materiales, profundidad y alfa fuera de rango; el orden de lo 2D; lo
  desconocido, afuera y contado; la mezcla de cámara y 51 huesos; y los mods de imágenes y `blit.wgsl`.
- **`native_ladder_test`** (en `ctest`, 16 corridas por ejecutable): el dibujo con píxeles exactos y ZERO GS en Vulkan, Direct3D 12, `gl3`, `gl2` con `mat4`, con `mat4x3` y con 128 uniformes (procesador), `gl1`, `gl1` sin extensiones y `GDI Generic`; la caída
  desde cada nivel al siguiente, y qué pasa si no hay ninguno; y, sin placa, el orden de la lista, quién mueve los huesos según lo que declare y los tamaños de textura.
- **`ss_manifest_test`** y **`ss_platform_test`**: `gs.wgsl` queda afuera solo con `native`; la frecuencia, el nivel que se elige y lo que manda `saintseiya.ini`.
- **`tests/test_native_no_gs.py`**: las entradas del emulador llevan el guardián, el código de `native` no llama a ninguna función del GS y `native` solo se prende si se pide.

- **ONLINE**, a mano: dos copias en la PC con `native`, 3.000 cuadros con 30 ms de demora y 1 % de pérdida simulados: las 30 sumas de la memoria del juego iguales en los dos lados, 60 pasos por segundo. Y una PC contra el Moto G32, por el Wi-Fi de una casa, con `native` y Vulkan en los dos: 3.000 cuadros con la PC de anfitriona y otros 3.000 con el teléfono, las 150 sumas iguales en cada una y 60 pasos por segundo en los dos lados. En una de las dos la red hizo esperar 172 ms y el sonido del teléfono se cortó 3 veces; en la otra, ninguna.

Un renglón por imagen (qué dibujó, cuánto tardó cada parte, qué se salteó): `SS_NATIVE_DIARY=<archivo>` y `python tools/perf/native_diary.py <archivo>`. Anda en Windows y en Android.

| Variable | Para qué |
|---|---|
| `SS_NATIVE_BACKEND`, `SS_NATIVE_WITHOUT=vulkan,d3d12,...` | la API, y hacer de cuenta que algunas no están |
| `SS_NATIVE_GL_UNIFORMS=128`, `SS_NATIVE_GL_BONES=cpu\|mat4x3\|mat4\|fetch` | una placa con pocos uniformes; quién mueve los huesos |
| `SS_NATIVE_GL_BARE=1`, `SS_NATIVE_GL_GENERIC=1` | OpenGL sin extensiones (con ES 2, además, 128 uniformes y precisión media en los píxeles); el `GDI Generic` de Windows |
| `SS_NATIVE_GL_LOSE=n`, `SS_NATIVE_SLOW=<ms>`, `SS_NATIVE_SKIP=0` | perder la placa cada `n` imágenes; una placa lenta; sin saltear imágenes |
| `SS_NATIVE_BEHIND` | cuántas imágenes puede deber la placa antes de saltear intermedias |
| `SS_NATIVE_STRICT=1`, `SS_NATIVE_VERIFY=1`, `SS_NATIVE_CHECK_CULL=1`, `SS_NATIVE_CHECK_WOUNDS=1`, `SS_NATIVE_JOIN=0` | cortar en el primer contacto con el GS; matrices contra la memoria; lo descartado; las heridas por parte contra el programa completo; sin juntar reflejo y base |
| `SS_NATIVE_CENSUS=<carpeta>`, `SS_NATIVE_CENSUS_FRAMES=<primero>,<cuántos>`, `SS_NATIVE_DEBUG_MISSING` | qué dibujó cada programa; qué quedó afuera |
| `SS_NATIVE_MIX=<desde>,<cuadros>,<carpeta>` | cuadros intermedios (`tools/perf/native_mix.py`) |
| `SS_BENCH=<cuadro>,<cuadros>[,<calentar>]` con `SS_PROF_COARSE=1`, `SS_PROF_FRAMES=1000`, `PS2_DEPTH_TRIP=0` | la cinta sin tope |

En Android las variables valen solo si la aplicación tiene el archivo `permitir_pruebas`, que ponen y sacan las herramientas de diagnóstico.

## 12. Qué falta

1. **Un equipo viejo de verdad:** una PC con una placa de OpenGL 2.1 o 1.4. De los teléfonos, solo está probado el Galaxy J2 Prime (sección 8).
2. La historia hasta el final y todas las técnicas de cada personaje, buscando `unmapped_packets` y comparando imágenes.
3. Mejorado en OpenGL. La escena ya trae las normales y las marcas: harían falta los programas.
4. Necesita sus hilos: con `PS2_THREADS=0` no dibuja.
5. Los estados guardados son de prueba: andan entre todos los niveles y con `ref`, pero `saintseiya.exe` corre siempre con el código reescrito y esos estados no se pueden retomar (F-0115); el jugador no tiene una tecla para guardarlos. Las marcas de daño no viajan en el estado.
6. En Linux y macOS, solo Vulkan.
