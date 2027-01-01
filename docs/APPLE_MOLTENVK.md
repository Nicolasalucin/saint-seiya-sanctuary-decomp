# macOS e iOS: Metal y MoltenVK (EXPERIMENTAL)

> **EXPERIMENTAL: preparado en código, sin probar en hardware macOS o iOS real.** Todo esto se escribió en una PC con Windows. Nada se compiló con Xcode, no se enlazó contra MoltenVK
> y no se abrió nunca en una Mac, un iPhone, un iPad ni un simulador. No hay descargas para Apple. Los comandos de abajo son el camino previsto, no uno comprobado.

## 1. En pocas palabras

- El dibujador `native` no habla con Vulkan directamente: usa **wgpu-native v29.0.1.1** (wgpu 29.0.3). Esa biblioteca crea la instancia y el dispositivo, y traduce los sombreadores, que están escritos en WGSL.
- En Apple, wgpu trae su propio **Metal**. Es el camino recomendado y el que se usa si no se pide nada: menos capas y es lo que traen las bibliotecas ya compiladas.
- **MoltenVK** (Vulkan sobre Metal) queda como segundo camino, apagado de fábrica: `-DPS2_MOLTENVK=ON` al compilar y `SS_NATIVE_BACKEND=vulkan` al jugar. Si no abre, el juego sigue con Metal.
- **Hoy MoltenVK no puede dibujar con el wgpu-native publicado.** Le faltan cambios que son de esa biblioteca (sección 3).
- El juego está **recompilado de antemano** (el código de la consola ya es C++ compilado): **no necesita JIT en iOS**. Solo hace falta firmar la aplicación e instalarla por fuera de la tienda (*sideloading*).

## 2. Qué quedó preparado en nuestro código

| Qué | Dónde (motor) |
|---|---|
| Orden de las API en Apple: Metal; con `vulkan` pedido por su nombre, MoltenVK y después Metal | `runtime/src/native/gl/ladder.hpp`, `chain` y `System::Apple` |
| Apertura de Metal o de MoltenVK por separado | `runtime/src/gs/gpu/gpu.cpp`, `open_device_only`, dentro de `__APPLE__` |
| Qué extensiones y banderas de portabilidad van en la instancia y en el dispositivo, como funciones puras | `runtime/src/native/portability.hpp`, `of_instance` y `of_device` |
| Aviso `EXPERIMENTAL` en el registro y, con MoltenVK, una consulta de lo que ofrece: crea una instancia con `VK_KHR_portability_enumeration` y su bandera si existen, mira si la placa tiene `VK_KHR_portability_subset` y la suelta | `runtime/src/native/apple.cpp`, que solo se compila en Apple |
| Superficie desde un `CAMetalLayer`, que da SDL3 (`SDL_Metal_CreateView`, `SDL_Metal_GetLayer`) | `runtime/src/native/view.cpp` y, en el repo, `src/platform/platform.cpp`. Ya estaba |
| Opciones de CMake `PS2_MOLTENVK` (apagada), `PS2_MOLTENVK_DIR` (de fábrica, `VULKAN_SDK`) y `PS2_MOLTENVK_LIBRARY` | `CMakeLists.txt` del motor; el del repo enlaza los *frameworks* de Apple y esa biblioteca |
| Prueba sin placa, en cualquier sistema | `tests/native/portability_test.cpp` (`portability` en `ctest`) y las cadenas de Apple en `native_ladder_test` |

En Windows, Linux y Android no cambia lo que se pide a la placa: `of_instance` fuera de Apple no pide nada y `apple.cpp` no se compila.

La consulta de `apple.cpp` es solo para el registro. La instancia y el dispositivo **que dibujan** los hace wgpu.

## 3. Qué hace la biblioteca, y qué le falta

Mirado en el código público de `gfx-rs/wgpu` v29.0.3 y `gfx-rs/wgpu-native` v29.0.1.1:

| Tema | Archivo y línea | Estado |
|---|---|---|
| `VK_KHR_portability_enumeration` y `VK_EXT_metal_surface` | `wgpu-hal/src/vulkan/instance.rs:262-266` | Los pide, **solo en macOS** (`target_os = "macos"`) |
| `ENUMERATE_PORTABILITY_KHR` | `wgpu-hal/src/vulkan/instance.rs:775-777` | La pone si la extensión existe |
| `VK_KHR_portability_subset` | `wgpu-hal/src/vulkan/adapter.rs:1324-1326` | La pide siempre en Apple |
| MoltenVK declarado como no conforme | `wgpu-hal/src/vulkan/adapter.rs:2169` | Lo acepta igual |
| **Vulkan en Apple** | `wgpu-native/Cargo.toml:62` | **Falta.** `vulkan-portability` apunta a `wgc/vulkan`, que es de Windows, Linux y Android; tendría que ser `wgc/vulkan-portability`. Además no está entre las opciones de fábrica: las bibliotecas publicadas para Apple solo traen Metal |
| **Superficie de Vulkan desde un `CAMetalLayer`** | `wgpu-native/src/lib.rs`, `wgpuInstanceCreateSurface`; `wgpu-core/src/instance.rs:367-398` | **Falta.** Solo la crea para Metal. Con Vulkan solo da un error que **cierra el programa**. `wgpu-hal` sabe hacerla, desde una `NSView` o `UIView` (`instance.rs:906-920`), pero la interfaz en C no lo ofrece |
| **MoltenVK en iOS** | `wgpu-hal/src/vulkan/instance.rs:262` | **Falta** pedir `VK_EXT_metal_surface` también en iOS |
| **Cómo encuentra Vulkan** | `ash` 0.38, `src/entry.rs:79-80` | Solo abre `libvulkan.dylib`. En iOS habría que enlazarlo de otra forma |

Por eso `PS2_MOLTENVK` viene apagada. Prenderla con una biblioteca que tenga Vulkan pero no la superficie cierra el juego al abrir la ventana; con la publicada, avisa que no hay adaptador y sigue con Metal.

## 4. Auditoría de lo que MoltenVK no soporta o restringe

Líneas del motor en la v0.2.1; pueden correrse unas pocas con cambios posteriores.

| Tema | En el dibujador `native` | Resultado |
|---|---|---|
| Sombreadores de geometría y teselación | No hay: solo `@vertex`, `@fragment` y un `@compute` (`look.wgsl:6`) | Sin problema |
| `fillModeNonSolid`, `logicOp`, líneas anchas, puntos | No se usan. Todo es `TriangleList` (`card.cpp:243, 270, 322`) | Sin problema |
| Abanicos de triángulos (no están en el subconjunto) | No se usan | Sin problema |
| Formatos | `RGBA8Unorm` y `Depth32Float` (`card.cpp:63`), los dos obligatorios en WebGPU. No hay `D24S8` ni *stencil* | Sin problema |
| Mezcla con constante | Color constante (`card.cpp:286-287, 1097`), que wgpu pasa como `CONSTANT_COLOR` y no como `CONSTANT_ALPHA`, el caso que el subconjunto restringe | Sin problema |
| *Push constants* | No se usan: los datos van en *buffers* | Sin problema |
| Límites de descriptores | Hasta 1 uniforme y 4 *storage* por etapa (`scene.wgsl:16-20`), 3 imágenes y 2 *samplers* (`scene.wgsl:21-24`, `armour.wgsl:244`) | Dentro de los límites base de WebGPU |
| *Swizzle* de vistas, sesgo de LOD, *samplers* de comparación, arreglos multimuestra | No se usan | Sin problema |
| Relojes de la placa | Se piden solo si el adaptador los ofrece (`gpu.cpp`, `g_timestamps`; `card.cpp:837`) | Ya tenía guarda |
| Doble fuente de mezcla | Solo en el dibujador viejo, y si el adaptador la ofrece | Ya tenía guarda |
| Forma de presentar | `Mailbox` e `Immediate` solo si la ventana los ofrece; si no, `Fifo` (`card.cpp:617`) | Ya tenía guarda |
| `VkPipelineCache` | El nuestro es solo de Android (`src/platform/vk_cache.cpp`, con `--wrap=dlsym`, que el enlazador de Apple no tiene) | **Pendiente:** con MoltenVK se compilarían los programas en cada arranque |
| `@invariant` (`scene.wgsl:30, 257`; `armour.wgsl:117, 262, 319`) y matemática rápida de Metal | Las pasadas de una misma malla comparan la profundidad por igual | **A mirar en una Mac:** si parpadean las armaduras, es esto |
| Imagen `Depth32Float` leída desde `@compute` (`look.wgsl:2, 11`) | Permitido en Metal | **A mirar en una Mac:** los destellos detrás de un luchador |

No hizo falta cambiar ningún sombreador.

### Lo que falta fuera de la placa

| Archivo y línea | Qué pasa en Apple |
|---|---|
| Repo `src/online/process.cpp:133-145` | ONLINE prepara la pelea abriendo otra copia del programa con `posix_spawn`. Vale en macOS; **iOS no lo permite**, hace falta otro camino |
| Repo `src/platform/platform.cpp`, `ask_for_iso` | SDL 3.2 tiene cuadro para elegir archivos en macOS y **no en iOS**: habría que copiar la ISO con la aplicación Archivos o hacer un selector propio |
| Repo `src/platform/main.cpp:21` y `src/app/main.cpp:805` | Datos y partidas van junto al programa. Dentro de un `.app` firmado **no se puede escribir**: usar `--assets` y `--saves`, o pasar a `Application Support` (macOS) y `Documents` (iOS) |
| Repo `src/platform/main.cpp`, `log_to` | Sin rama para Apple: el registro solo sale por la consola |
| Repo `src/app/settings.hpp:36` y `src/platform/platform.hpp:16` | `kPhone` es solo Android: en iOS valdrían los ajustes de PC, sin controles táctiles |
| Repo `src/app/main.cpp:499, 560` | La pausa en segundo plano es solo de Android. iOS **cierra** la aplicación que use la placa en segundo plano |
| Repo `src/app/settings.cpp:150` | `frecuencia = auto` conoce `vulkan` y `d3d12`, no `metal`: en Apple quedaría en 50 Hz |
| Motor `runtime/src/native/card.cpp:405-411` | Los hilos que preparan programas no llevan nombre ni prioridad baja en Apple |
| Motor `runtime/src/gs/queue.cpp:131` y `gs/gpu/tiles.cpp:415` | Sin `futex`: usa `std::atomic::wait`, que alcanza pero puede despertar más tarde |
| Motor `runtime/src/disc_bundle.cpp:256` | Usa `/proc/self/exe`. Solo es para `ps2run`, no para este juego |
| Motor `CMakeLists.txt`, bloque `if(APPLE)` | Enlaza `IOKit` también en iOS: comprobar que el SDK lo tenga y, si no, sacarlo de la lista |

A favor: el motor ya compila para arm64 (Android), con NEON en lugar de AVX2 y SSE4.1, y usa el mismo camino en un chip de Apple. Las páginas de memoria de 16 KB ya se tienen en cuenta en el `.apk` de 64 bits.

## 5. Cómo se compilaría (sin comprobar)

### macOS

1. Instalar Xcode, y con Homebrew: `bash` (4 o más nuevo), `cmake`, `ninja`, `python`, `coreutils` y `sdl3`.
2. Preparar el motor y traducir el juego con **tu** disco. Las rutas de fábrica de los guiones son de Windows, así que hay que darlas:

   ```sh
   export SS_ROOT="$HOME/ss/motor" SS_ISO="$HOME/ss/juego.iso"
   bash tools/run/setup-runtime.sh
   (cd "$SS_ROOT" && bash scripts/fetch_wgpu.sh)
   bash tools/run/ss-port.sh --rounds 1
   ```

3. Compilar el juego:

   ```sh
   cmake -S . -B build/native -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DSS_RUNTIME="$SS_ROOT" -DSDL3_DIR="$(brew --prefix sdl3)/lib/cmake/SDL3"
   cmake --build build/native
   ctest --test-dir build/native -R "portability|native_ladder_test"
   ./build/native/saintseiya --renderer native --aspect 16:9
   ```

   El registro tiene que decir `EXPERIMENTAL: Metal on Apple`.

4. MoltenVK, solo para quien quiera investigar: instalar el Vulkan SDK, compilar un wgpu-native con los cambios de la sección 3, y configurar **el motor** con
   `-DPS2_MOLTENVK=ON -DPS2_MOLTENVK_DIR="$VULKAN_SDK"`. Jugar con `SS_NATIVE_BACKEND=vulkan`.

### iOS

No hay proyecto de Xcode ni guion: falta armarlo. Los pasos previstos:

1. Traducir el juego en una Mac como arriba: el C++ generado sirve para los dos sistemas.
2. Bajar `wgpu-ios-aarch64` de la misma versión de wgpu-native y SDL3 como `xcframework`.
3. Configurar el motor y el juego con `-G Xcode -DCMAKE_SYSTEM_NAME=iOS -DCMAKE_OSX_ARCHITECTURES=arm64 -DCMAKE_OSX_DEPLOYMENT_TARGET=16.0`, y pasar `PS2_WGPU_DIR` y `SDL3_DIR` con esas carpetas.
4. Agregar un `Info.plist` con pantalla apaisada y `UIFileSharingEnabled`, para copiar la ISO desde Archivos.
5. Firmar con una cuenta de Apple e instalar con Xcode u otra herramienta de *sideloading*. Con una cuenta gratuita la firma vence a los 7 días.
6. Con MoltenVK: enlazar `MoltenVK.xcframework`, además de los cambios de la sección 3. Para iOS no se recomienda: Metal hace lo mismo con una capa menos.

**No hace falta JIT** ni un permiso especial para tenerlo: el programa no escribe código mientras corre.

## 6. Memoria en un iPhone

- En un teléfono con Android el juego usa entre 230 y 330 MB en una pelea (medido en un Moto G32). **En un iPhone no se midió nada**; ahí la placa comparte la memoria y cuenta en el total.
- iOS cierra sin aviso a la aplicación que pasa su tope. El tope depende del modelo y Apple no lo publica como un número fijo. Los equipos con 2 o 3 GB son los de más riesgo.
- Lo que más suma: los paquetes grandes de texturas y una imagen interna más grande. Para empezar: sin mods y con la imagen al tamaño original.
- El hilo del juego reserva 64 MB de pila. Es espacio de direcciones: solo cuenta lo que se toca.

## 7. Qué falta validar en un equipo real

1. Que compile y enlace con Xcode, en macOS y en iOS.
2. Que abra con Metal, y la imagen contra las capturas de Windows: profundidad, transparencias, armaduras rotas y destellos.
3. `ZERO GS: gs_calls 0, gs_draws 0, gs_passes 0` al cerrar, y `ctest` entero.
4. Velocidad, calor y memoria en 15 minutos de pelea.
5. Sonido, mandos, pantalla completa y pantallas Retina o de 120 Hz.
6. ONLINE entre una Mac y una PC, con las sumas de la memoria iguales en los dos lados.
7. En iOS: instalación, segundo plano, llamadas, elección de la ISO y guardado.
8. MoltenVK, si se arregla la biblioteca: lo mismo, más el tiempo de armado de programas en cada arranque.

Si probás algo de esto, contalo con el modelo, la versión del sistema y el registro completo.
