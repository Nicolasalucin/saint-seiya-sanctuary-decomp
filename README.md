# Saint Seiya: The Sanctuary — port nativo para PC y Android (v0.2.1)

> **Avance de la decompilación a C++20:** 6991 de 10786 funciones escritas a mano en C++ (64,8 %); el resto corre traducido automáticamente. El registro anterior queda en [saint-seiya-sanctuary-decomp-archivo](https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp-archivo) (archivado).

Recompilación estática de la versión europea (PAL) de *Saint Seiya: The Sanctuary* (PlayStation 2, `SLES-53201`) a un programa nativo
de Windows, construida sobre [`ps2-native-recomp`](https://github.com/exoteric33/ps2-native-recomp).

**Port nativo por recompilación estática.** Corren como código nativo el combate, la inteligencia de la máquina, la cámara, el marcador, los menús, la historia y los 75 programas de geometría (VU1) del juego. No
usa ni pide una BIOS. **Lo demás sigue reproduciendo el hardware de la PS2:** el procesador de periféricos (IOP: sonido, mandos, memory card y lectura del disco) corre en un intérprete, y el mezclador de sonido (SPU2), por
software. **El chip gráfico (GS) ya no se imita:** el juego se dibuja directamente con la placa, desde Vulkan hasta OpenGL 1.1 ([`docs/NATIVE_NO_GS.md`](docs/NATIVE_NO_GS.md)). La imitación queda escondida, para comparar en las pruebas.

Código fuente y descargas: <https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp>

**Se puede jugar, pero falta probarla en muchos equipos.** La v0.2.1 es más nueva que la v1.1: la numeración volvió atrás para decir mejor en qué estado está. Novedades y problemas conocidos: [`docs/RELEASE_V021_NOTES.md`](docs/RELEASE_V021_NOTES.md). Instalación en Windows, paso a paso: [`docs/RELEASE_v1.0.md`](docs/RELEASE_v1.0.md). En un teléfono: [`docs/ANDROID.md`](docs/ANDROID.md).
Cambios de todas las versiones: [`CHANGELOG.md`](CHANGELOG.md). Ver también el [roadmap](#roadmap).

## Modos de juego

| Modo | Dónde | Notas |
|---|---|---|
| **Historia** | Menú principal | La campaña del disco, con sus escenas. |
| **Versus** | Batalla de los 1000 Días | 1P vs CPU, 1P vs 2P y CPU vs CPU. Para 1P vs 2P con un solo mando, `saintseiya.exe --teclado-2p`. |
| **3v3 Team Battle** | ONLINE, regla **BATTLE 3V3** | Cada jugador elige tres personajes; el caído deja paso al siguiente sin recargar el escenario. Regla **REVIVES** OFF/1/2/3. |
| **Online** | Batalla de los 1000 Días → **ONLINE** | QUICK MATCH (red local), LOBBY y JOIN con código, sin servidor. Ver [ONLINE](#online). |

## Aviso legal

- Este repositorio y sus paquetes **no incluyen los datos del juego**: ni la imagen del disco, ni sus módulos, texturas, audio, video o
  capturas. Necesitás tu propio disco original y la imagen que saques de él; el launcher copia esos datos a `assets/` desde **tu** imagen.
- **Desde la v0.8 el paquete trae `saintseiya.exe` ya compilado.** Ese programa contiene el código de máquina del ejecutable del disco
  (`SLES_532.01`) traducido a tu procesador: es una obra derivada del juego. No trae ningún dato del disco y no arranca sin tu imagen
  verificada (SHA-256, SHA-1 y MD5), pero tenelo en cuenta antes de volver a compartirlo. `ps2run.exe` no se distribuye.
- Las carpetas `assets/` y `mod_templates/` son material de tu disco: no las compartas.
- *Saint Seiya: The Sanctuary* pertenece a sus titulares. Este proyecto no está afiliado a ellos ni respaldado por ellos.

## La imagen que hace falta

| Dato | Valor |
|---|---|
| Versión | Europa (En, Fr, De, Es, It), `SLES-53201` |
| Tamaño | 1 743 847 424 bytes |
| CRC32 de la imagen | `fbd339fb` |
| SHA-1 de la imagen | `919baf4e53ed2838181d1ee9de88be9ef51ee8e7` |
| CRC del juego que muestra PCSX2 | `BE2213F9` |

Los valores de referencia están en `config/reference.json`. Otras versiones del juego no sirven.

## Requisitos

- Windows 10 u 11 de 64 bits y un procesador con **SSE4.1** (Intel desde 2008, AMD desde 2011). `saintseiya.exe` usa AVX2 y, si tu procesador no lo tiene,
  abre solo `saintseiya_sse41.exe`: los dos tienen que quedar en la misma carpeta. `saintseiya_sse41.exe` se validó en una PC con AVX2; falta probarlo en un procesador que de verdad no lo tenga.
- Una placa de video con alguna de estas opciones:
  - **Direct3D 12 o Vulkan:** lo recomendado. Es lo único que admite los gráficos mejorados completos (brillo, daño y sangre).
  - **OpenGL 3.3, 2.1 o 1.1:** para placas viejas, en PS2 fiel. En **Auto** se llega solo. Con 2.1 y 1.1 se ven las 25 imágenes por segundo del juego; con 1.1 la imagen es algo menos fiel. Se probaron pidiéndole esas
    versiones a una placa moderna y en un teléfono: **falta probarlas en una PC vieja de verdad**.
  - **Sin controlador de video**, Windows dibuja con el procesador. Se puede jugar, con 6 a 8 imágenes por segundo. Conviene instalar el controlador.
- Unos 2 GB libres para los archivos del juego que se copian de tu imagen (`assets/`, una sola vez).
- Nada más: ni Git, ni Python, ni compiladores, ni conexión a internet (solo ONLINE la usa).

El paquete trae **los dos ejecutables juntos** porque `saintseiya.exe` (AVX2) abre solo `saintseiya_sse41.exe` si el procesador no tiene AVX2.

La v0.2.1 se probó en una sola PC (Ryzen 5 6600U con Radeon integrada y Windows 11) y en dos teléfonos ([`docs/ANDROID.md`](docs/ANDROID.md)).

## Cómo jugar

1. Descomprimí el paquete en una carpeta con permisos de escritura (por ejemplo `D:\SaintSeiya`).
2. Abrí **`launcher.exe`**.
3. La primera vez: arrastrá tu imagen `.iso` a la ventana o pulsá **«Seleccionar ISO (SLES_532.01)»**. El launcher comprueba que sea la
   correcta, copia sus archivos con una barra de avance y pasa solo a la pantalla principal. Después ya no necesita la imagen.
4. Pulsá **Jugar**. El launcher se oculta mientras jugás y vuelve al cerrar el juego.

Las opciones se guardan en `saves/saintseiya.ini` en cuanto las cambiás, y el juego las usa también si lo abrís directamente:

| Pestaña | Opciones |
|---|---|
| **Video** | Modo (Ventana / Pantalla completa), relación de aspecto (4:3 Original / 16:9 Panorámico), resolución interna (1x Nativa / 2x / 3x / 4x), velocidad (50 FPS Original / 60 FPS), renderizador (Auto / Vulkan / DX12 / GL 3.3 / GL 2.1 / GL 1.1), pasos por segundo (Auto / 50 / 60), partículas (Auto / Todas / Menos / Pocas), saltear imágenes si la PC no llega, mostrar contador de FPS |
| **Gráficos mejorados** | Aspecto (PS2 fiel, el de fábrica / Mejorado); brillo y daño de las armaduras, cada uno con su intensidad, sangre y colores del Big Bang Attack |
| **Audio y Mods** | Audio HD, los mods de `mods/` (encender, ordenar, conflictos) y las carpetas sin `mod.json` |
| **Controles** | Indica si hay un mando conectado, la tabla de teclas del jugador 1 (pulsá una fila y después la tecla nueva) y «Jugador 2 en teclado» |

Con «Jugador 2 en teclado» y un mando conectado, el mando es el jugador 1 y el teclado el jugador 2 (para 1P vs 2P en una sola PC). `W` `A`
`S` `D` son siempre la palanca izquierda y `F6`–`F11` las teclas del juego, así que no se pueden asignar a botones.

**Aspecto: PS2 fiel o Mejorado.** Está en el launcher, pestaña **Gráficos mejorados**. **PS2 fiel** es el de fábrica y muestra la imagen original. **Mejorado** agrega brillo
metálico (70 %) y daño (100 %) a las armaduras, cada uno con su intensidad, y sangre intensa; las tres cosas se cambian por separado.

- **Brillo:** solo el metal de las armaduras, en la pelea, en las presentaciones y también durante los Big Bang Attack. No cambia el marcador ni el escenario.
- **Daño:** la armadura se rompe por etapas según la vida perdida: raspones, grietas y, cerca del final, pedazos que faltan, con el grosor de la placa a la vista. También llega a la ropa y la piel, con raspaduras. Los golpes fuertes dejan su marca y sacan chispas y esquirlas.
- **Sangre** (`sangre`: `0` nada, `1` sutil, `2` intensa): salpica en los golpes fuertes y deja manchas en el piso. Con la armadura en el último escalón, además, baja en hilos por las placas y caen gotas.
- **Colores del Big Bang Attack** (interruptor aparte, prendido de fábrica): la luz de cada ataque lleva el color de su personaje. Va con el brillo: en PS2 fiel los ataques se ven como en la consola.
- **Para cambiarlo, también para volver a «PS2 fiel», hay que cerrar el juego y volver a abrirlo.**
- Mejorado completo necesita Vulkan o Direct3D 12, y anda con cualquier resolución interna. Con OpenGL (cualquiera de sus niveles, también en un teléfono) el daño y la sangre van en una versión económica, sin el brillo.
- **Cuesta poco en la PC de pruebas:** sin tope, entre 442 y 446 imágenes por segundo contra 483 a 491 de PS2 fiel, con casi la misma memoria de video. Se midió antes de los colores del Big Bang Attack y de las roturas nuevas; con todo eso, en la PC sigue llegando a 120. En un Moto G32, con las dos armaduras rotas del todo, 59,0 imágenes por segundo de las 60 que busca.

Si el juego se cierra con un error, el launcher lo avisa; el registro queda en `saves/saintseiya.log`.

**Renderizador.** En Auto el juego usa Direct3D 12 o Vulkan y, si la placa no tiene ninguna de las dos, prueba OpenGL 3.3, 2.1 y 1.1 en ese orden. Se puede forzar desde el launcher, con
`saintseiya.exe --backend auto|vulkan|dx12|opengl|gl2|gl1`, con la variable `PS2_GPU_BACKEND` o con `graficos = ...` en `saves/saintseiya.ini`.

**Si la PC no llega**, el juego muestra menos imágenes en lugar de ir en cámara lenta, y el sonido sigue entero. Se apaga en el launcher, **Video**, **Saltear imágenes si la PC no llega**.

## `saintseiya.exe`

La primera vez busca tu imagen `.iso` al lado del programa (o te pregunta dónde está), comprueba que sea la correcta y copia sus archivos a
`assets/` (1,7 GB, una sola vez). Después ya no necesita la imagen. La memory card y las opciones quedan en `saves/`.

| Tecla | Qué hace |
|---|---|
| Flechas | Cruceta |
| `W` `A` `S` `D` | Palanca izquierda |
| `K` / `L` / `J` / `I` | Cruz / Círculo / Cuadrado / Triángulo |
| `Q` / `E` / `1` / `3` | L1 / R1 / L2 / R2 |
| `Z` / `C` | L3 / R3 |
| `Intro` / `Retroceso` | Start / Select |
| `F6` | Imagen: nítida (por omisión), píxeles o suave |
| `F7` | Límite de FPS: vsync, 50, 60, 120, 144 o ilimitado |
| `F8` | Interpolación: imágenes intermedias entre las del juego |
| `F9` | Menús en 16:9 completo o en 4:3 clásico |
| `F10` | Aspecto 16:9 o 4:3 |
| `F11` o `Alt+Intro` | Pantalla completa o ventana |

Con `--teclado-2p` el jugador 2 queda siempre enchufado: con un mando conectado, el mando es el jugador 1 y el teclado el jugador 2
(sin mando, el jugador 2 queda quieto).

También reconoce mandos, aunque con mandos físicos se probó poco. Todo lo de `F6` a `F11` se guarda en `saves/saintseiya.ini` (lo escribe también el launcher), junto con:

| Clave | Valores |
|---|---|
| `escala` | `1x` (por omisión), `1.5x`, `2x`, `3x`, `4x`: resolución interna (`1.5x` es `2x`). Es para placas con margen: no acelera a las modestas |
| `imagen` | `nitida` (por omisión: agranda con una cúbica y afila bordes y letras), `pixeles`, `suave`. Con `escala = 2x` los textos de los menús salen nítidos |
| `mods` | Carpetas de `mods/` en uso, separadas por comas; ver [Mods](#mods) |
| `graficos` | `auto` (por omisión), `vulkan`, `dx12`, `opengl` (3.3), `gl2`, `gl1` |
| `frecuencia` | `auto` (por omisión), `50`, `60`: pasos del juego por segundo, a la misma velocidad. `auto` es 60 en PC con Vulkan o Direct3D 12, y 50 en el resto |
| `fps_objetivo` | `auto` (por omisión), `60`, `50`, `25`: imágenes por segundo que se buscan. `60` es lo que diga el límite elegido; `50`, hasta 50; `25`, una pareja cada dos pasos del juego, lo que menos gasta. `auto` busca 60 y, solo en un teléfono o con OpenGL, baja a 25 mientras no alcance; en un teléfono de 32 bits la pelea va siempre a 25. Las 25 valen solo en la pelea: los menús y las cargas siguen hasta 50. El juego va siempre a la misma velocidad |
| `aspecto` | `16:9` (por omisión: la forma de la ventana, hasta 21:9), `4:3`, `auto` (en un teléfono largo, toda la pantalla durante la pelea) |
| `particulas` | `auto` (por omisión: menos en los equipos viejos), `todas`, `menos`, `pocas`: polvo, humo y escombros |
| `ahorro` | `auto` (por omisión), `no`, `medio`, `maximo`: para un equipo viejo. `medio` arma la imagen a 3/4 de tamaño (solo con OpenGL) y dibuja menos partículas; `maximo`, a la mitad, con pocas partículas y 25 imágenes por segundo. `auto` lo elige según la placa: nada con Vulkan o Direct3D 12, y la mitad de tamaño en un teléfono de 32 bits |
| `saltar_imagenes` | `auto` (por omisión: menos imágenes si el equipo no llega), `no` (todas, aunque vaya en cámara lenta) |
| `pista` | La última música elegida en la selección de escenario: `escenario` (por omisión), `azar`, `disco:B09`, `mi-mod:pista` |
| `bgm_show_all` | `0` (por omisión): 16 temas del disco y los de los mods. `1`: las 173 pistas del disco, también escenas y fanfarrias. Los títulos se cambian en `mods/bgm_titulos.json` |
| `contador_fps`, `audio_hd`, `teclado_2p` | `si` / `no`: contador de FPS arriba a la izquierda, Audio HD, jugador 2 en teclado |
| `tecla_<boton>` | Tecla del jugador 1 con el nombre de SDL (`tecla_cruz = K`); botones: `arriba`, `abajo`, `izquierda`, `derecha`, `cruz`, `circulo`, `cuadrado`, `triangulo`, `l1`, `r1`, `l2`, `r2`, `l3`, `r3`, `start`, `select` |
| `online_puerto`, `online_direccion`, `online_retraso` | Ver [ONLINE](#online) |

`saintseiya.exe --help` muestra las mismas opciones por línea de comandos.

La interpolación no cambia la velocidad del juego, los golpes ni el reloj. En las peleas el juego dibuja 25 imágenes por segundo; en la PC de
pruebas (Ryzen 5 6600U con gráficos integrados) con ella se llega al tope de 120. No se midió en una placa modesta.

El teclado del jugador 1 se reasigna desde la pestaña **Controles** del launcher. El idioma Latino de textos sigue siendo cosa de `ps2run`.

### ONLINE

En **Batalla de los 1000 Días**, debajo de `CPU vs CPU`, está la opción **ONLINE**:

- **QUICK MATCH**: busca una sala en la **red local** y entra; si no hay ninguna, abre una y espera (si dos abren a la vez, una se pasa a la
  otra). Empieza sola cuando llega el otro.
- **LOBBY**: abre una sala y muestra su **código** de 11 caracteres (por ejemplo `6B01-RGFE-316`), que se copia con Equis (o Intro).
- **JOIN**: si copiaste el código del otro, o el mensaje donde te lo mandó, ya aparece escrito: alcanza con confirmar. Si no, se escribe el código o su
  dirección (`192.168.0.10` o `IP:puerto`). Con el teclado también se pega (Ctrl+V);
  con el mando, izquierda y derecha eligen la letra y arriba y abajo la cambian. El mismo código sirve por Internet y en la misma casa.

En la sala se ven los dos jugadores con su ping, el código y las reglas que elige el que la abrió: **BATTLE** (`1V1` o `3V3`), **REVIVES** (cuántas veces puede volver un caído: `OFF` o de 1 a 3 por jugador), **TIME LIMIT** (sin límite, 5, 10, 15 o
30 minutos de sesión, contados desde la selección de personaje; al cumplirse, el juego corta en los dos lados en el mismo cuadro y vuelve
a la sala) e **INPUT DELAY** (`AUTO` según el ping, o de 0 a 8 cuadros). El que se une marca
**READY** y el que abrió la sala aprieta **START**.

**Revancha:** al terminar la pelea los dos vuelven solos a la misma sala, también después de QUICK MATCH. No hace falta otro código: se confirma otra vez con
READY y START, y el anfitrión puede cambiar las reglas antes. Círculo sale de la sala.

**No hay servidor:** el código es la dirección pública de la sala (IP y puerto) escrita en letras. Para conocerla, el juego pregunta a dos
servidores STUN públicos (`stun.l.google.com` y `stun.cloudflare.com`), que solo ven esa consulta (una cada 15 segundos mientras la sala espera, para que el router no la olvide). Si el router del que abre la sala no deja
pasar al otro, el anfitrión escribe en el renglón de los jugadores el código que le muestra el otro (**YOUR CODE**) y las dos PC se abren paso
(*hole punching*). Si aun así no conectan, el que abre la sala tiene que abrir el puerto UDP `47201` en su router. No hay contraseña: **entra el
primero que llegue con el mismo juego**, así que pasale el código solo a quien corresponda. Los dos necesitan la misma versión del programa, la
misma edición del disco y los mismos mods de sonido o de archivos (las texturas pueden ser distintas).

Por la red viajan solo los botones y sumas de control. El juego aplica los botones unos cuadros después para que las dos PC calculen lo mismo.
**Si se corta la conexión**, la pelea se detiene con un aviso y sigue sola cuando vuelve, también si el router le dio otro puerto al otro. A los 12 segundos sin
noticias termina y el menú ONLINE lo dice en español.
La pelea va a 60 pasos por segundo en los dos lados, y cada uno elige cuántas imágenes ve. **Se probó entre una PC y un teléfono en la misma red Wi-Fi, con cada uno de anfitrión.** Entre dos PC y por Internet faltan reportes.

**Idioma:** en ONLINE la voz es siempre la de fábrica del juego (`French`) y los textos van en inglés, aunque hayas elegido otra cosa en las
opciones. Cada PC reproduce su propio sonido desde sus archivos. Un mod de doblaje se usa también ahí si los dos tienen activo el mismo; tiene que
reemplazar los sonidos que se usan con la voz francesa.

### Mods

`mods/` carga **textos, texturas, sombreadores, audio y configuraciones** con soltar una carpeta, sin recompilar. Los ganchos `MOD-HOOK` son otra cosa: marcan lugares del código C++ y **para usarlos hay que recompilar**. Son 621:
608 están en el código que se publica (lista en [`docs/v2/MOD_HOOKS.md`](docs/v2/MOD_HOOKS.md)) y 13, en funciones traducidas automáticamente que no se publican. Guía de código: [`MODDING_GUIDE.md`](MODDING_GUIDE.md).

Los mods de carpeta no tocan `assets/` ni la imagen, y son para `saintseiya.exe`.

Alcanza con soltar en `mods/` la carpeta de un mod con `mod.json` y encenderlo en el launcher, pestaña **Audio y Mods**, donde también se
elige cuál tiene prioridad. Guía y formato: [docs/MODS_V091.md](docs/MODS_V091.md); lo que se sumó en la 0.2.1 (metal, brillo y resplandor en las imágenes, música para las peleas), en [docs/NATIVE_MODS_GUIDE.md](docs/NATIVE_MODS_GUIDE.md). Plantillas: `mods_ejemplos/`. Lo que sigue vale para las carpetas sin
`mod.json`, que funcionan como antes.

**Instalar uno:**

1. Descomprimilo en `mods/`, al lado del programa: `mods/DoblajeLatino/...`.
2. En el launcher, pestaña **Audio y Mods**, activá «Texturas personalizadas» (carpeta `mods/textures`) o «Audio y subtítulos
   personalizados» (las demás carpetas). A mano: en `saves/saintseiya.ini` escribí su nombre. Con varios, separados por comas, el primero tiene prioridad:

   ```ini
   mods = DoblajeLatino, TexturasHD
   ```

Cada archivo del juego se busca primero en esos mods y, si no está, se usa el de `assets/`. Para sacar un mod alcanza con borrar su nombre.

**Hacer uno:** `saintseiya.exe --export-mod-base` escribe en `mod_templates/` los sonidos de tu copia en `.wav` y las imágenes en `.png` (unos
4 GB). Poné en `mods/<TuMod>/`, **con la misma ruta y el mismo nombre**, solo lo que hayas hecho vos:

| Original | En el mod |
|---|---|
| Sonido `.ADX` (voces, música, efectos) | `.wav` (16, 24 o 32 bits) u `.ogg` (Vorbis) |
| Imagen | `.png`, al tamaño original o a 2x, 4x u 8x (hasta 8192 x 8192, sin entrelazar) |
| Cualquier otro archivo del juego | Con su nombre original |

La plantilla es material del juego: usala para trabajar, **no la publiques**.

**Límites:**

- Las imágenes que no traen sus propios colores (las fuentes del texto y algunas más) no se pueden reemplazar con un `.png`.
- Dos imágenes idénticas en el disco comparten el reemplazo.
- Las texturas se suavizan donde el juego lo pide (filtro bilineal); no hay filtro anisotrópico ni mipmaps. La primera vez que aparece una imagen puede
  verse la original por un instante. Se usan hasta 256 MB de memoria de video.
- Los sonidos se convierten a los canales y la frecuencia del original y pasan por el mezclador del juego, así respetan volumen, pausa y online.
  La música repite desde el mismo punto que la original.

## Solo con `ps2run` (desarrollo, no viene en el paquete)

`ps2run.exe` es el programa de pruebas del port: se compila desde el código fuente con `tools/run/prepare-game.sh` y tu imagen. El launcher
de la v0.8 ya no lo usa. Lo que sigue es solo para él.

### Español Latino (v0.6)

El botón «Crear archivos de Latino» del launcher agrega una cuarta opción **Latino** a la pantalla de idiomas, armada en tu PC desde tu
imagen. Cambia textos en español (sin una planilla propia, solo «Atenea» por «Athena»). **No es un doblaje**: las voces no cambian.
Detalles en [`docs/formats/latino.md`](docs/formats/latino.md).

### Voces (francés o japonés)

El disco europeo trae las voces en francés y en **japonés**; en la prueba (memory card nueva, textos en inglés) venían en **francés**.
Para quitar las voces en francés, dentro del juego: `Options -> Sound -> Voice Selection -> Japanese`. No comprobamos todavía si la
elección queda guardada al volver a abrir el juego (guardá la partida desde **Options → Save/Load**).
**El disco original no trae doblaje oficial en español.**

### Voces y música propias (`--custom-audio`)

Podés reemplazar audios del juego por archivos tuyos, por ejemplo un doblaje casero en español latino o tu propia música. La ISO no se
modifica y este proyecto no distribuye ningún audio.

1. Sacá la lista de audios de **tu** disco (necesita Python): `python tools/re/audio_map.py --iso <tu-imagen.iso>`. Escribe
   `build/audio_map.csv` con el número (`id`), el idioma según la carpeta, canales, duración y ruta de cada audio.
2. Poné tus archivos en una carpeta `audio` junto a la memory card, con el **id como nombre**: `3312.wav`, `61.ogg` (también `.adx`).
3. `ps2run ... --custom-audio <carpeta>`.

Lo que no tenga archivo suena como en el disco. Los `.wav` y `.ogg` se convierten al arrancar a los canales y la frecuencia del
original. La voz francesa y la japonesa de una misma escena tienen id distintos: reemplazá la del idioma que tengas elegido en el juego. Detalles y
límites en [`docs/OPCIONES-DE-JUEGO.md`](docs/OPCIONES-DE-JUEGO.md).

### Opciones de `ps2run`

Modo `normal` (idéntico bit a bit a la referencia del port) o `fast` (no exacto), Audio HD, 16:9, resolución interna, volcado y carga de
texturas (`--dump-textures`, `--load-textures`), `--smooth-fps`. Guía completa: [`docs/OPCIONES-DE-JUEGO.md`](docs/OPCIONES-DE-JUEGO.md).

## Equipos de gama baja / Intel HD

En `ps2run`, `--light-particles` viene apagada y no es exacta. En tandas con muchas partículas translúcidas sueltas (el polvo de una ruptura, y también la transición previa a la pelea) dibuja una de
cada dos. La mejora es chica. Medido solo en una i7-7500U, en ventana y con entrada automática, en el mapa de Tauro: una ruptura de pilar pasó
de 31 a 34 cuadros por segundo en la GeForce 940MX (dos corridas) y de 12,5 a 14 en la Intel HD 620 (una corrida); en otra ruptura no mejoró.
En la HD 620 los menús 3D siguen en unos 17. Detalle en [docs/OPCIONES-DE-JUEGO.md](docs/OPCIONES-DE-JUEGO.md).

## Problemas conocidos (v0.2.1)

- **Micro-tirones al romperse los pilares del escenario.** Se vieron con el dibujo anterior, que hacía el polvo y los trozos con el procesador. Con el de ahora los dibuja la placa y no se volvió a medir. En `ps2run` y en placas de entrada ayuda el modo `fast` o `--light-particles` (ver arriba).
- Los de esta versión, en [`docs/RELEASE_V021_NOTES.md`](docs/RELEASE_V021_NOTES.md#problemas-conocidos); los que siguen de antes, en [`docs/RELEASE_v1.1.md`](docs/RELEASE_v1.1.md#problemas-conocidos) y [`docs/RELEASE_v1.0.md`](docs/RELEASE_v1.0.md#problemas-conocidos-known-issues).

## Alcance y limitaciones

- Las pruebas manuales se hicieron solo en parte.

- Lo que sigue se midió con `ps2run`, salvo donde dice otra cosa.
- **Windows x64** y **Android** de 64 y 32 bits ([`docs/ANDROID.md`](docs/ANDROID.md)); se probó en dos teléfonos.
- Probado casi siempre con entrada automática (guiones). Hay muy poco juego de una persona registrado (dos corridas, unos 15 minutos en total). No está probado el
  juego completo.
- La instalación desde el paquete (ISO → `assets/`) se probó en la PC de desarrollo, con el modo de prueba del launcher y sin
  herramientas de desarrollo en el PATH; en otras PC no. Los clics en la ventana nueva del launcher no se probaron a mano.
- El registro del juego muestra `Ssd-IOP: Function error -19`, de causa desconocida. El audio y las voces no se compararon con la consola.
- **Resolución interna 2x y 3x:** en la GeForce 940MX de pruebas se perdió el dispositivo gráfico durante las peleas y la imagen quedó
  negra. La causa no se investigó y no se probó en otra GPU. 4x tampoco está probado en una pelea.
- **Bajones en la PC de pruebas** (también a velocidad nativa): al romperse un pilar, unos 27–35 f/s; menús 3D y selección de personaje,
  unos 35–42; título, unos 36–38. Al romperse el pilar hay además cuadros sueltos de hasta unos 100 ms. En el tramo de pelea medido antes del
  pilar el juego va a 50 fotogramas por segundo, aunque en pantalla cambia la imagen menos veces (unas 32 de media).
  **Con una placa de entrada como la 940MX**, si al romperse un pilar con mucho polvo bajan los cuadros, probá el modo `fast`: mejora
  la fluidez a cambio de menor precisión visual. Medido solo en la 940MX, con entrada automática en Tauro y una corrida: el peor tramo
  pasó de 31 a 39 cuadros por segundo (no llega a 50). En otras placas no se midió.
- `--smooth-fps` en pantallas de más de 60 Hz no se pudo medir.
- La comparación con PCSX2 es parcial.
- **Linux y macOS: todavía no hay versión.**

## Roadmap

El orden puede cambiar y no hay fechas comprometidas.

**Hecho (v0.2.1)**
- [x] El juego se dibuja siempre sin imitar el chip de video.
- [x] Música de la pelea a elección en la selección de escenario, con las pistas del disco y las de los mods; también ONLINE.
- [x] Mods con metal, brillo propio y colores de la imagen.
- [x] Armaduras que se rompen por etapas y Big Bang Attack con el color de cada personaje.
- [x] En un equipo que no llega, menos imágenes en lugar de cámara lenta; modo juego y ahorro de partículas para teléfonos viejos.

**Hecho (v0.2, no se publicó)**
- [x] Dibujo que no imita el chip de video: menos trabajo para la placa y el procesador.
- [x] OpenGL 3.3, 2.1 y 1.1 (y OpenGL ES 3, 2 y 1.1) para placas viejas; teléfonos sin Vulkan y de 32 bits.
- [x] La ronda dura lo mismo a 60 pasos por segundo que a 50.

**Hecho (v1.0)**
- [x] Selector de aspecto en el launcher: PS2 fiel (de fábrica) o Mejorado, con intensidad para el brillo y para el daño.
- [x] El código del juego se puede leer y modificar: nombres, guía ([`MODDING_GUIDE.md`](MODDING_GUIDE.md)) y lista de ganchos ([`docs/v2/MOD_HOOKS.md`](docs/v2/MOD_HOOKS.md)).
- [x] Menos trabajo por cuadro en peleas y en la selección de personajes.

**Hecho (v0.9.1)**
- [x] Mods por carpeta: se sueltan en `mods/` y se encienden y ordenan en el launcher.

**Hecho (v0.9)**
- [x] Funciona en procesadores sin AVX2 (SSE4.1) y suma OpenGL 1.1, experimental, para placas muy viejas.
- [x] Brillo y daño de las armaduras, y sangre, como opciones del launcher.

**Hecho (v0.8.1)**
- [x] OpenGL 3.3/4.0 como respaldo con dibujo por software y selector de renderizador en el launcher.

**Hecho (v0.8)**
- [x] Modo Historia jugable, Versus con 1P vs 2P (`--teclado-2p`), ONLINE con sala por código y 3v3 Team Battle.
- [x] Extractor que comprueba SHA-256, SHA-1 y MD5 de `SLES_532.01` antes de copiar nada.

**Próxima**
- [ ] Probar en una PC vieja de verdad.
- [ ] Volver a medir los tirones al romperse los pilares, ahora que el polvo lo dibuja la placa.

**Hecho (v0.5.0)**
- [x] El juego corre en Windows x64 desde tu propia copia, con launcher y preparación desde la ISO.
- [x] Modo `normal` comparado bit a bit contra la referencia del propio port, y modo `fast`.
- [x] Audio HD, 16:9, remapeo de controles, volcado y carga de texturas, `--smooth-fps`.

**Estabilidad en Windows, pendiente**
- [ ] Probar el juego completo con personas, no solo con entrada automática.
- [ ] Probar la preparación en una PC limpia y en otros equipos.
- [ ] Mejorar los bajones al romperse un pilar, en menús 3D y en la selección de personaje.
- [ ] Investigar la pérdida del dispositivo gráfico con resolución interna 2x y 3x.
- [ ] Probar mandos físicos y el guardado de partidas.
- [ ] Ampliar la comparación con PCSX2 (imagen, audio y voces) y revisar el aviso `Ssd-IOP: Function error -19`.
- [x] La compilación automática de GitHub (CI: launcher y pruebas, sin datos del juego) pasa.

**Después**
- [ ] Soporte de la versión NTSC a 60 Hz.
- [x] Voces y música propias (`--custom-audio`).
- [x] Opción de idioma «Latino» (textos).
- [ ] Linux.
- [ ] macOS.
- [x] Android, probado en dos teléfonos.
- [x] Juego en línea 1 contra 1 (`saintseiya.exe`), probado en una sola PC.
- [ ] Probar el juego en línea entre dos PC y por Internet.
- [x] Interpolación, 16:9 completo y mods de doblaje y texturas (`saintseiya.exe`).

## Código fuente, compilar y probar (desarrollo)

El paquete incluye el código fuente del launcher (`launcher/`, `scripts/build-windows.ps1`, `tools/launcher/fetch_imgui.py`), el de
`saintseiya.exe` (`src/`, `CMakeLists.txt`) y los parches del runtime. El repositorio <https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp> suma las tablas de nombres (`config/symbols/`), de estructuras y
de datos (`docs/re/`), los formatos del disco (`docs/formats/`) y las herramientas de nombres. Cómo compilar el juego y hacer un mod de código: [`MODDING_GUIDE.md`](MODDING_GUIDE.md). El launcher:

```powershell
python tools/launcher/fetch_imgui.py
powershell -ExecutionPolicy Bypass -File scripts/build-windows.ps1 -Sdl2 <carpeta de SDL2> -SkipPython
```

## Licencias

- Este repositorio: **GPL-3.0** (ver `LICENSE` y `NOTICE`).
- Base del runtime: **`ps2-native-recomp`**, licencia **MIT** (exoteric33; copyright original de Samir Nuri). Los parches de
  `patches/` se aplican sobre ese proyecto.
- `saintseiya.exe` lleva enlazados el runtime de `ps2-native-recomp` (MIT), **wgpu-native** (MIT/Apache-2.0) y **stb_vorbis** (MIT/dominio
  público), y usa **SDL3** (zlib) y `dxcompiler.dll`/`dxil.dll` de Microsoft (LLVM/MIT y licencia de Microsoft); todos van en el paquete.
- El launcher usa **Dear ImGui** (MIT) y **SDL2** (zlib), y el paquete lleva `libc++`/`libunwind` (LLVM) y el runtime MinGW-w64. Los
  textos de esas licencias van en `THIRD-PARTY-LICENSES.txt` del paquete. Créditos en `docs/CONTRIBUTORS.md`.

---

## English summary

Native Windows x64 port of the European (PAL) release of *Saint Seiya: The Sanctuary* (PS2, `SLES-53201`) by static recompilation, built on
`ps2-native-recomp` (MIT). Game logic (combat, AI, camera, HUD, menus, story) and the 75 VU1 geometry programs run as native code, with no BIOS; the I/O processor still runs in an interpreter, the sound mixer in software,
and the GS is not emulated at all: the game is drawn directly with Vulkan, Direct3D 12, OpenGL 3.3, 2.1 or 1.1 (`docs/NATIVE_NO_GS.md`). **No game data is included or distributed.** Since v0.8 the package ships a prebuilt `saintseiya.exe`, which contains the disc's executable
translated to x86-64 (a derivative of the game); it needs your own verified disc image (PCSX2 CRC `BE2213F9`), from which `launcher.exe`
copies the game data in one step. Requires a CPU with SSE4.1: `saintseiya.exe` uses AVX2 and opens `saintseiya_sse41.exe` by itself on CPUs without it. Direct3D 12 or Vulkan is recommended; older cards fall back to OpenGL 3.3, 2.1 or 1.1 by themselves (tested by asking a modern card for those versions and on a phone, not yet on a really old PC). No developer tools are needed.
`saintseiya.exe` adds frame interpolation (`F8`, frame cap `F7`), 16:9 everywhere (`F9` menus, `F10` aspect, `F11` fullscreen), 1v1 **ONLINE** inside
the Thousand Days Battle menu (direct connection, UDP port 47201, no room password; tested between a PC and a phone on the same Wi-Fi) and a `mods/` folder for
voice packs (`.wav`, `.ogg`) and HD textures (`.png`); `--export-mod-base` writes templates from your own copy. The launcher has four tabs (Video, Enhanced graphics, Audio & Mods, Controls with keyboard remapping).
`ps2run.exe` (developer build, not shipped) has a `normal` mode that is bit-exact against this port's own reference captures (comparison with PCSX2 is only partial) and a non-exact `fast` mode, HD audio,
16:9, texture dump/replacement, custom audio, an optional Latin American Spanish text option, and `--smooth-fps`, which keeps gameplay and audio at original speed with frame caps of 60 or higher
(it does not add displayed frames). v0.2.1 is newer than v1.1 (the numbering went back to match the state of the project) and playable (Story, Versus with `--teclado-2p` for 1P vs 2P on one gamepad, 3v3 Team Battle and Online); micro-stutters when stage pillars break were seen with the previous renderer and have not been measured again. Windows x64 and Android, 64 and 32 bits (`docs/ANDROID.md`, tested on two phones); no Linux or macOS builds and lightly tested; known slowdowns on low-end GPUs. See the roadmap above. Licensed under GPL-3.0.
In the **Enhanced graphics** tab, `PS2 fiel` (default) keeps the original picture and `Mejorado` adds shine (70 %) and damage (100 %) to the armours, which break in stages, and tints the light of each Big Bang Attack with its character's colour (it can be turned off). Changing it, in either direction, requires closing and reopening the
game. The whole of `Mejorado` needs Vulkan or Direct3D 12; on OpenGL the damage and the blood are drawn in a cheaper way, without the shine. Mod guides: `docs/MODS_V091.md` and `docs/NATIVE_MODS_GUIDE.md` (folder mods) and `MODDING_GUIDE.md` (code).
The documentation is written in Spanish.
