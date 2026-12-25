# Saint Seiya: The Sanctuary — port nativo para PC · v0.9 (Beta)

Recompilación estática de la versión europea de *Saint Seiya: The Sanctuary* (PlayStation 2, `SLES-53201`) a un programa nativo de
Windows x64. **El paquete no trae los datos del juego**: ni la imagen del disco, ni audio, texturas o video; el launcher los copia desde
tu propia imagen. **Sí trae `saintseiya.exe` ya compilado**, con el código de máquina de `SLES_532.01` traducido a x86-64 (una obra
derivada del juego): no arranca sin tu imagen verificada. No hace falta instalar herramientas de desarrollo.

## Requisitos

- Windows 10 u 11 de 64 bits y procesador con **SSE4.1** (Intel desde 2008, AMD desde 2011). `saintseiya.exe` usa AVX2 y, si tu procesador no lo tiene,
  abre solo `saintseiya_sse41.exe`: los dos tienen que quedar en la misma carpeta.
- Placa de video:
  - **Direct3D 12 o Vulkan:** lo recomendado. Es lo único que admite el mod de gráficos (brillo, daño y sangre).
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

1. Descomprimí `SaintSeiya_Recomp_v0.9.zip` en una carpeta con permiso de escritura, por ejemplo `D:\SaintSeiya`.
2. Abrí `launcher.exe`.
3. Arrastrá tu imagen `.iso` a la ventana o pulsá **«Seleccionar ISO (SLES_532.01)»**. El launcher **comprueba el SHA-256, el SHA-1 y el
   MD5 de `SLES_532.01`** y el manifiesto de los archivos del disco antes de escribir nada, copia los archivos a `assets/` (1,7 GB) con
   una barra de avance y pasa solo a la pantalla principal. Si la imagen no es la correcta lo dice y no copia nada.
4. Pulsá **Jugar**. Las opciones (pestañas **Video**, **Mod de gráficos**, **Audio y Mods** y **Controles**) se guardan solas en `saves/saintseiya.ini`.

Sin ventana: `saintseiya.exe --headless --install-only --iso <imagen>` hace lo mismo que el paso 3.

## Novedades de la v0.9

- **Mod de gráficos**, con tres interruptores independientes y apagados de fábrica (launcher, pestaña **Mod de gráficos**): brillo de las armaduras
  con intensidad de 0 a 100, daño de las armaduras y sangre. Necesita Vulkan o Direct3D 12. Detalle en `docs/OPCIONES-DE-JUEGO.md`.
- **Funciona en procesadores sin AVX2** (issue #1): ahí la v0.8.1 se cerraba con el código `-1073741795`.
- Qué quedó verificado, qué es parcial y qué falta probar: [`docs/CHANGELOG_0.9.md`](CHANGELOG_0.9.md).

## Mods: activar, desactivar y volver atrás

Cada uno es independiente. Todos los cambios valen al volver a abrir el juego.

| Mod | Activar | Desactivar |
|---|---|---|
| Brillo de las armaduras | Launcher, **Mod de gráficos**, o `brillo_armaduras = si` en `saves/saintseiya.ini` | El mismo interruptor, o `no` |
| Daño de las armaduras | Launcher, **Mod de gráficos**, o `danio_armaduras = si` | El mismo interruptor, o `no` |
| Sangre | Launcher, **Mod de gráficos**, o `sangre = si` | El mismo interruptor, o `no` |
| Voces en latino (no viene en este paquete) | Copiar la carpeta a `mods/Latino`, encender «Audio y subtítulos personalizados» en el launcher (**Audio y Mods**; o `mods = Latino` en el `.ini`), abrir el juego, elegir **Latino** en Opciones → Sonido → Voz y volver a abrirlo | Elegir otra voz en ese menú y quitar el mod de la lista |

- **Textos en latino** (aparte de las voces, tampoco vienen en este paquete): copiar la carpeta `latino/` al lado de `saintseiya.exe` y elegir
  **Latino** en la pantalla de idiomas, que sale en cada arranque. Para dejarlos, elegir otro idioma ahí.
- La voz Latino solo aparece en el menú con el mod activado. Una vez elegida, el mod se carga aunque lo quites de la lista. Una voz que no trae, o que está dañada, suena en japonés.
- **Volver a la v0.8:** cerrá el juego y usá la carpeta de la v0.8 con tu misma carpeta `saves/`. Las opciones nuevas del `.ini` no
  estorban: la v0.8 las anota en el registro y sigue.

## Modos de juego

| Modo | Dónde | Notas |
|---|---|---|
| **Historia** | Menú principal | La campaña del disco con sus escenas. |
| **Versus** | Batalla de los 1000 Días | 1P vs CPU, 1P vs 2P y CPU vs CPU. 1P vs 2P con un solo mando: `--teclado-2p`. |
| **3v3 Team Battle** | ONLINE, regla **BATTLE 3V3** | Tres personajes por jugador; el caído deja paso al siguiente sin recargar el escenario. Regla **REVIVES** OFF/1/2/3. |
| **Online** | Batalla de los 1000 Días → **ONLINE** | QUICK MATCH (red local), LOBBY y JOIN con un código de 11 caracteres. Sin servidor: STUN para conocer la dirección pública y puerto UDP `47201`. |

El online se probó con dos copias en una misma PC; entre dos PC y por Internet, todavía no.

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
| `--brillo on\|off\|0..100`, `--danio on\|off`, `--sangre on\|off` | Mod de gráficos: brillo de las armaduras y su intensidad, daño y sangre |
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

En el repositorio completo, además: `python -m unittest discover -s tests` (pruebas de Python) y `ctest --test-dir build/native`.

## Problemas conocidos (Known Issues)

- **Con brillo, daño o sangre encendidos, la resolución interna queda en 1x**, aunque se elija 2x o más.
- **Micro-tirones al romperse los pilares del escenario.** Diagnosticados: los causan los **39 microprogramas de VU1** que el juego usa
  para el polvo y los trozos de la ruptura, que se ejecutan en el procesador. La v0.8 anunciaba que la v0.9 los
  pasaría a la GPU: **no se hizo y sigue pendiente**. Mientras tanto, en placas de entrada ayuda bajar la resolución interna a 1x.
- Resolución interna 2x/3x con `ps2run`: en una GeForce 940MX se perdió el dispositivo gráfico en peleas (sin investigar).
- Online: probado solo entre dos copias en una misma PC. En 3v3 el marcador muestra el nombre del primer luchador y la pantalla VS un
  retrato por lado.
- Mandos físicos probados poco; el registro muestra `Ssd-IOP: Function error -19` (causa desconocida, sin efecto visible).
- Solo Windows x64: no hay versión de Linux, macOS ni Android.

## Qué no trae el paquete

Ni `.iso`, `.bin`, `.elf`, `.adx`, `.wav`, `.ogg`, `.png`, `.tm2`, ni carpetas de mods con material del juego, ni `ps2run.exe`.
`tools/release/package.py --check <zip>` lo verifica: rechaza extensiones y nombres del juego, archivos enteros del disco (por su hash),
programas fuera de la lista o más grandes que su tope, y rutas personales. `saintseiya.exe` va sin símbolos de depuración.

## Licencias

GPL-3.0 (este proyecto), MIT (`ps2-native-recomp`), zlib (SDL2/SDL3), MIT (Dear ImGui), MIT/Apache-2.0 (wgpu-native), MIT/dominio
público (stb_vorbis), LLVM/MIT y licencia de Microsoft (DirectX Shader Compiler: `dxcompiler.dll`, `dxil.dll`), Apache-2.0 con
excepción LLVM (`libc++`, `libunwind`) y avisos de MinGW-w64; textos en `THIRD-PARTY-LICENSES.txt`. *Saint Seiya: The Sanctuary* pertenece a sus titulares; este
proyecto no está afiliado a ellos.
