# Saint Seiya: The Sanctuary — port nativo para PC · v1.0

Recompilación estática de la versión europea de *Saint Seiya: The Sanctuary* (PlayStation 2, `SLES-53201`) a un programa nativo de
Windows x64. **El paquete no trae los datos del juego**: ni la imagen del disco, ni audio, texturas o video; el launcher los copia desde
tu propia imagen. **Sí trae `saintseiya.exe` ya compilado**, con el código de máquina de `SLES_532.01` traducido a x86-64 (una obra
derivada del juego): no arranca sin tu imagen verificada. No hace falta instalar herramientas de desarrollo.

**Port nativo por recompilación estática.** Corren como código nativo el combate, la inteligencia de la máquina, la cámara, el marcador, los menús, la historia y los 75 programas de geometría (VU1) del juego. No
usa ni pide una BIOS. **Lo demás sigue reproduciendo el hardware de la PS2:** el procesador de periféricos (IOP: sonido, mandos, memory card y lectura del disco) corre en un intérprete; el mezclador de sonido (SPU2), por
software; y el chip gráfico (GS), con un programa de cómputo en la placa, o en el procesador con OpenGL 3.3 y GDI. Con el aspecto `Mejorado`, la placa dibuja los triángulos directamente.

## Requisitos

- Windows 10 u 11 de 64 bits y procesador con **SSE4.1** (Intel desde 2008, AMD desde 2011). `saintseiya.exe` usa AVX2 y, si tu procesador no lo tiene,
  abre solo `saintseiya_sse41.exe`: por eso el paquete trae los dos, y tienen que quedar en la misma carpeta. `saintseiya_sse41.exe` se validó en una PC con AVX2; falta probarlo en un procesador que de verdad no lo tenga.
- Placa de video:
  - **Direct3D 12 o Vulkan:** lo recomendado. Es lo único que admite los gráficos mejorados (brillo, daño y sangre).
  - **OpenGL 3.3 o GDI:** el procesador dibuja todo, mucho más lento.
  - **OpenGL 1.1** (launcher, **Video**, Renderizador **GL 1.1**): experimental, para placas muy viejas. Dibuja la placa, con una imagen
    menos fiel. Hay que elegirlo a mano: **Auto** no llega hasta ahí. No se probó en una placa que solo tenga OpenGL 1.1.
- Tu imagen `.iso` de la versión europea, sacada de tu disco original:

  | Dato | Valor |
  |---|---|
  | Versión | Europa (En, Fr, De, Es, It), `SLES-53201` |
  | Tamaño de la imagen | 1 743 847 424 bytes |
  | SHA-1 de la imagen | `919baf4e53ed2838181d1ee9de88be9ef51ee8e7` |
  | Ejecutable dentro de la imagen | `SLES_532.01` (4 121 136 bytes) |
  | SHA-1 de `SLES_532.01` | `af4b63489436ef6c84b0c5610a6c5081a34d9552` |
  | MD5 de `SLES_532.01` | `1c438b041720a1264a8c741e83224ffc` |
  | SHA-256 de `SLES_532.01` | `e5f23e88561f7f5175589eae873366f1f8eee74a4c2da19e57e44a0a6840eb53` |

  Otras versiones (NTSC, otras regiones, imágenes modificadas) no sirven. Los valores están en `config/reference.json`.
- Unos 2 GB libres para los archivos que se copian de tu imagen.

## Instalación, paso a paso

1. Descomprimí `SaintSeiya_Recomp_v1.0.zip` en una carpeta con permiso de escritura, por ejemplo `D:\SaintSeiya`.
2. Abrí `launcher.exe`.
3. Arrastrá tu imagen `.iso` a la ventana o pulsá **«Seleccionar ISO (SLES_532.01)»**. El launcher **comprueba el SHA-256, el SHA-1 y el
   MD5 de `SLES_532.01`** y el manifiesto de los archivos del disco antes de escribir nada, copia los archivos a `assets/` (1,7 GB) con
   una barra de avance y pasa solo a la pantalla principal. Si la imagen no es la correcta lo dice y no copia nada.
4. Pulsá **Jugar**. Las opciones (pestañas **Video**, **Gráficos mejorados**, **Audio y Mods** y **Controles**) se guardan solas en `saves/saintseiya.ini`.

Sin ventana: `saintseiya.exe --headless --install-only --iso <imagen>` hace lo mismo que el paso 3.

## Novedades de la v1.0

- **Aspecto: PS2 fiel o Mejorado** (launcher, pestaña **Gráficos mejorados**). PS2 fiel es el de fábrica y muestra la imagen original. Mejorado agrega brillo metálico (70 %) y daño a las
  armaduras (100 %), cada uno con su intensidad; la sangre se enciende aparte. No cambia las auras ni los efectos de los Big Bang Attack. Ver [Gráficos mejorados](#gráficos-mejorados).
- **Menos trabajo por cuadro:** entre 2,5 y 23,5 % menos de tiempo en las siete mediciones hechas (peleas, presentación y selección de personajes, sin tope de cuadros), contra el mismo código antes
  de ese cambio. A la velocidad normal, el juego va a los mismos 50 cuadros por segundo de siempre.
- **El código se puede leer y modificar:** las funciones del juego tienen nombre, y hay una guía ([`MODDING_GUIDE.md`](../MODDING_GUIDE.md)) y una lista de lugares pensados para cambiar cosas
  ([`v2/MOD_HOOKS.md`](v2/MOD_HOOKS.md)). El juego se comporta igual que antes: mismos ciclos y mismas imágenes en las peleas de control.
- **Mods:** se sueltan en `mods/` sin recompilar, y siguen valiendo los de la v0.9.1. El juego ahora se presenta como `1.0` en `game_version`.

## Actualizar desde la v0.9.1

Descomprimí la v1.0 en una carpeta nueva y copiá tus carpetas `assets/`, `saves/` y `mods/` (y `latino/`, si la usás). No hace falta la imagen otra vez. Un mod que pida
`<1.0` en `game_version` no carga: hay que pedirle a quien lo hizo que lo actualice.

## Gráficos mejorados

Launcher, pestaña **Gráficos mejorados**, selector **Aspecto**. **PS2 fiel** es el de fábrica: la imagen original. **Mejorado** enciende el brillo al 70 % y el daño al 100 %; la sangre queda aparte. Qué cambia y qué no:

- **Brillo:** solo el metal de las armaduras, en la pelea, en las presentaciones y también durante los Big Bang Attack. **No cambia las auras, el cosmo ni los rayos, fuegos y explosiones** de las técnicas o de un Big Bang
  Attack, ni el marcador ni el escenario, y no hay resplandor de pantalla completa.
- **Daño:** desgaste y grietas según la vida perdida, la marca de cada golpe fuerte (también las que deja un Big Bang Attack) y pedazos que se sueltan.
- **Sangre** (interruptor aparte): gotas y manchas en los ataques que hacen sangrar, Big Bang Attack incluidos.
- **No hay un control separado para los efectos de Big Bang Attack ni para las auras:** se ven como en el juego original (la única
  diferencia vista: un destello de pantalla completa de la técnica de Saga puede salir algo más claro).

| Opción | En `saves/saintseiya.ini` |
|---|---|
| Brillo de las armaduras y su intensidad | `brillo_armaduras = si`, `brillo_intensidad = 0..100` |
| Daño de las armaduras y su intensidad | `danio_armaduras = si`, `danio_intensidad = 0..100` |
| Sangre | `sangre = si` |

- **Los cambios valen al cerrar el juego y volver a abrirlo**, también para volver a PS2 fiel.
- Necesita Vulkan o Direct3D 12. Con OpenGL 3.3, GDI u OpenGL 1.1 queda apagado.
- La resolución interna queda en 1x.
- **Usa más memoria de video:** entre 160 y 242 MB más que PS2 fiel en las dos peleas de caballeros dorados medidas; en la de Tauro con Hyoga, lo mismo. Con una placa integrada o con poca memoria,
  conviene PS2 fiel.

## Mods

Soltá la carpeta de un mod en `mods/`, abrí el launcher, pestaña **Audio y Mods**, y encendelo. Los mods nuevos llegan apagados, y los cambios valen al volver a abrir el juego. Para sacar uno, apagalo o borrá su
carpeta: el juego vuelve a lo original.

`mods/` carga **textos, texturas, sombreadores, audio y configuraciones** con soltar una carpeta, sin recompilar. Los ganchos `MOD-HOOK` son otra cosa: marcan lugares del código C++ y **para usarlos hay que recompilar**. Son 593:
580 están en el código que se publica (lista en [`v2/MOD_HOOKS.md`](v2/MOD_HOOKS.md)) y 13, en funciones traducidas automáticamente que no se publican. Guía de código: [`MODDING_GUIDE.md`](../MODDING_GUIDE.md).

Guía de mods por carpeta: [`MODS_V091.md`](MODS_V091.md). Este paquete no trae ningún mod encendido ni voces en latino.

## Modos de juego

| Modo | Dónde | Notas |
|---|---|---|
| **Historia** | Menú principal | La campaña del disco con sus escenas. |
| **Versus** | Batalla de los 1000 Días | 1P vs CPU, 1P vs 2P y CPU vs CPU. 1P vs 2P con un solo mando: `--teclado-2p`. |
| **3v3 Team Battle** | ONLINE, regla **BATTLE 3V3** | Tres personajes por jugador; el caído deja paso al siguiente sin recargar el escenario. Regla **REVIVES** OFF/1/2/3. |
| **Online** | Batalla de los 1000 Días → **ONLINE** | QUICK MATCH (red local), LOBBY y JOIN con un código de 11 caracteres. Sin servidor: STUN para conocer la dirección pública y puerto UDP `47201`. |

El online está incluido, pero hasta ahora se probó con dos copias en una misma PC; entre dos PC y por Internet, todavía no. Faltan reportes de partidas reales.

## Controles

| Tecla | Qué hace |
|---|---|
| Flechas | Cruceta |
| `W` `A` `S` `D` | Palanca izquierda |
| `K` / `L` / `J` / `I` | Cruz / Círculo / Cuadrado / Triángulo |
| `Q` / `E` / `1` / `3` | L1 / R1 / L2 / R2 |
| `Z` / `C` | L3 / R3 |
| `Intro` / `Retroceso` | Start / Select |
| `F6` | Imagen: nítida, píxeles o suave |
| `F7` | Límite de FPS: vsync, 50, 60, 120, 144 o ilimitado |
| `F8` | Interpolación de cuadros |
| `F9` | Menús 16:9 o 4:3 clásico |
| `F10` | Aspecto 16:9 o 4:3 |
| `F11` / `Alt+Intro` | Pantalla completa o ventana |

Los mandos se reconocen solos (SDL3). Con «Jugador 2 en teclado» (launcher, pestaña **Controles**) o `--teclado-2p` y un mando conectado,
el mando es el jugador 1 y el teclado el jugador 2. Las teclas del jugador 1 se reasignan en esa misma pestaña.

## Opciones de arranque (`saintseiya.exe`)

| Opción | Qué hace |
|---|---|
| `--iso <archivo>` | Imagen para la primera instalación (si no, se busca al lado del programa o se pregunta) |
| `--assets <carpeta>`, `--saves <carpeta>` | Dónde van los archivos del juego y la memory card (por omisión, al lado del programa) |
| `--install-only` | Instalar desde la imagen y salir |
| `--teclado-2p` | Jugador 2 siempre enchufado; con un mando, el teclado es el jugador 2 |
| `--fullscreen`, `--windowed` | Pantalla completa sin bordes (por omisión) o ventana |
| `--aspect 16:9\|4:3`, `--menus completa\|clasico` | Aspecto de la pelea y de los menús |
| `--interpolation on\|off`, `--fps-limit <límite>` | Cuadros intermedios y tope de FPS |
| `--scale 1x\|1.5x\|2x\|3x\|4x`, `--look nitida\|pixeles\|suave` | Resolución interna y cómo se agranda la imagen |
| `--brillo on\|off\|0..100`, `--danio on\|off\|0..100`, `--sangre on\|off` | Gráficos mejorados: brillo de las armaduras y su intensidad, daño y sangre |
| `--mods <nombre,nombre>` | Carpetas de `mods/` en uso (la primera tiene prioridad) |
| `--export-mod-base [carpeta]` | Escribir plantillas de sonido (WAV) e imagen (PNG) de tu copia y salir (no se publican) |
| `--online-port`, `--online-address`, `--online-delay` | Puerto, código o IP y retraso de entrada del online |
| `--online-battle 1v1\|3v3`, `--online-revives off\|1\|2\|3` | Reglas con las que abre la sala |

`saintseiya.exe --help` muestra la lista completa. Lo que se elige con `F6`–`F11` queda en `saves/saintseiya.ini`.

## Compilar desde el código fuente

El paquete trae el código del launcher (`launcher/`), el de `saintseiya.exe` (`src/`, `CMakeLists.txt`) y los parches del runtime.

```powershell
# launcher
python tools/launcher/fetch_imgui.py
cmake -S launcher -B build/launcher -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_CXX_COMPILER=clang++ -DCMAKE_PREFIX_PATH=<carpeta de SDL2>
cmake --build build/launcher
ctest --test-dir build/launcher
```

```bash
# runtime, ps2run.exe y saintseiya.exe (desde tu imagen; Git Bash)
SS_ISO=<imagen.iso> bash tools/run/prepare-game.sh
# saintseiya_sse41.exe, para procesadores sin AVX2 (despues del anterior)
bash tools/run/build-sse41.sh <carpeta de ps2-native-recomp> <carpeta de salida>
```

Las pruebas nativas: `ctest --test-dir build/native`. Para compilar un cambio propio, paso a paso: [`MODDING_GUIDE.md`](../MODDING_GUIDE.md#compilar).

## Problemas conocidos (Known Issues)

- **Con brillo, daño o sangre encendidos, la resolución interna queda en 1x**, aunque se elija 2x o más.
- **Micro-tirones al romperse los pilares del escenario.** Diagnosticados: los causan los **39 microprogramas de VU1** que el juego usa
  para el polvo y los trozos de la ruptura, que se ejecutan en el procesador. Pasarlos a la GPU
  sigue pendiente. Mientras tanto, en placas de entrada ayuda bajar la resolución interna a 1x.
- Los tiempos de Big Bang Attack de un mod (`config/bba_timings.json`) se leen, pero el motor todavía no los usa. Tampoco se cargan programas (DLL) de los mods.
- Con Mejorado, un destello de pantalla completa de la técnica de Saga puede salir algo más claro en `saintseiya.exe`.
- Probado en una sola PC (Ryzen 5 6600U con Radeon integrada, Windows 11). Falta probar el juego completo a mano, `saintseiya_sse41.exe` en un procesador sin AVX2 y una placa que solo tenga OpenGL 1.1.
- Resolución interna 2x/3x con `ps2run`: en una GeForce 940MX se perdió el dispositivo gráfico en peleas (sin investigar).
- Online: probado solo entre dos copias en una misma PC, pendiente de reportes de partidas reales. En 3v3 el marcador muestra el nombre del primer luchador y la pantalla VS un
  retrato por lado.
- Mandos físicos probados poco; el registro muestra `Ssd-IOP: Function error -19` (causa desconocida, sin efecto visible).
- Solo Windows x64: no hay versión de Linux, macOS ni Android.

## Qué no trae el paquete

Ni `.iso`, `.bin`, `.elf`, `.adx`, `.wav`, `.ogg`, `.png`, `.tm2`, ni carpetas de mods con material del juego, ni `ps2run.exe`.
Al armarlo, un control lo verifica: rechaza extensiones y nombres del juego, archivos enteros del disco (por su hash),
programas fuera de la lista o más grandes que su tope, y rutas personales. `saintseiya.exe` va sin símbolos de depuración.

## Licencias

GPL-3.0 (este proyecto), MIT (`ps2-native-recomp`), zlib (SDL2/SDL3), MIT (Dear ImGui), MIT/Apache-2.0 (wgpu-native), MIT/dominio
público (stb_vorbis), LLVM/MIT y licencia de Microsoft (DirectX Shader Compiler: `dxcompiler.dll`, `dxil.dll`), Apache-2.0 con
excepción LLVM (`libc++`, `libunwind`) y avisos de MinGW-w64; textos en `THIRD-PARTY-LICENSES.txt`. *Saint Seiya: The Sanctuary* pertenece a sus titulares; este
proyecto no está afiliado a ellos.
