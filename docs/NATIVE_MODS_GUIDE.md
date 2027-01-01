# Mods en la 0.2.1: qué suma el dibujador `native`

Todo lo que ya se podía hacer sigue igual: carpetas dentro de `mods/`, sin recompilar nada y sin tocar la imagen del disco. Cómo se instala un mod y qué lleva cada carpeta está en [MODS_V091.md](MODS_V091.md). Acá está lo que se sumó con `native`, el único dibujador del juego desde la 0.2.1, con el formato exacto de cada archivo.

| Quiero... | Sección | Ejemplo para copiar |
|---|---|---|
| Presentar el mod: nombre, orden, qué trae | [1](#1-el-manifiesto) | cualquiera de `mods_ejemplos/` |
| Que una parte de una imagen sea metal, mate o dé luz | [2](#2-mapas-de-material) | `mapas_de_material` |
| Cambiar brillo, contraste y colores sin programar | [3](#3-la-imagen-final-sin-programar) | `imagen_final` |
| Escribir el último paso de la imagen | [4](#4-shadersblitwgsl) | `borde_con_golpes` |
| Saber qué se ve en cada placa | [5](#5-qué-se-ve-en-cada-placa) | |
| Sumar música a la selección de escenario | [6](#6-música-propia-bgm) | `musica_propia` |

Antes de publicar: `python tools/validar_mod.py mods/tu_mod`. Revisa todo lo de esta guía y dice qué está mal y en qué archivo.

## 1. El manifiesto

Un archivo `mod.json` o `mod.toml` en la carpeta del mod. Si están los dos, vale `mod.json`. Alcanza con tres datos:

```toml
id = "armaduras_de_oro"
name = "Armaduras de oro"
version = "1.0.0"
```

| Campo | Qué es | Si falta |
|---|---|---|
| `id` | Único y sin espacios: letras sin tilde, números, `.`, `-` y `_` (hasta 64) | El mod no se usa, y dice por qué |
| `name`, `version` | Lo que muestra el launcher | Lo mismo |
| `author`, `description` | Quién lo hizo y qué hace, en una frase | Vacío |
| `priority` | De 0 a 1000. El más alto entra más arriba en la lista | 100 |
| `enabled` | `true`: el mod llega prendido. Manda solo la primera vez que el juego lo ve; después vale lo que elija el jugador | Apagado |
| `features` | Lista de lo que trae: `textures`, `material_maps`, `graphics`, `screen_shader`, `armor_damage`, `bba_palettes`, `soundtrack`, `audio`, `voice`, `text`, `video`, `performance` | Se carga igual, sin avisos |
| `game_version` | `">=1.1"`, por ejemplo ([los números de versión](MODS_V091.md#modjson)) | Cualquier versión |
| `category`, `requires_renderer`, `online_safe`, `conflict_group`... | Como en [MODS_V091.md](MODS_V091.md#modjson) | |

**`features` sirve para avisar.** Si el mod trae algo que solo se ve con Vulkan o Direct3D 12 y la placa usa OpenGL, el launcher y `saves/saintseiya.log` lo dicen y el resto del mod se usa igual. `requires_renderer` es más fuerte: con otra API el mod entero no carga.

**`mod.toml`** admite comentarios (`#`), `clave = valor`, una tabla `[asi]`, textos de un renglón, números, `true` y `false`, y listas, también en varios renglones. Fechas, claves con punto, `[[tablas]]` y textos de varios renglones no.

**El orden.** Primero la lista del launcher (pestaña **Audio y Mods**, con las flechas), que se guarda en `saves/mods_config.json`. Un mod nuevo entra según su `priority`. Si dos traen el mismo archivo, gana el de más arriba. Prender, apagar y mover vale al volver a abrir el juego.

**Un `.zip` no se lee en la PC.** Hay que sacarlo a una carpeta dentro de `mods/`; si el juego encuentra uno suelto, lo avisa. En el teléfono sí: «Agregar un mod» acepta una carpeta o un `.zip` y lo descomprime. Las carpetas sin manifiesto siguen andando como siempre.

## 2. Mapas de material

Hasta tres `.png` al lado de la imagen que el juego usa, con el mismo nombre y un final:

| Archivo | Qué dice | Colores |
|---|---|---|
| `X_m.png` | Cuánto de cada parte es metal | Se mira el rojo: blanco, metal pulido; negro, tela, piel o piedra |
| `X_r.png` | Cuán áspero es ese metal | Se mira el rojo: negro, espejo; blanco, mate |
| `X_e.png` | La luz que da | El color de la luz. Se suma, aunque la parte esté a oscuras: vetas de cosmo, ojos, gemas |

- **Lo transparente queda como en el juego.** Para tocar solo el borde de una hombrera, el resto del archivo va transparente.
- La imagen `X.png` es opcional: los mapas también van sobre la del juego.
- El tamaño es libre, con la proporción de la imagen. Se achican o agrandan solos.
- Van en `textures/`, con la misma ruta que la imagen. `saintseiya.exe --export-mod-base` escribe las de tu disco en `mod_templates/`, para ver los nombres. **No las publiques.**
- Cada mapa se busca por separado en los mods prendidos: uno puede traer la imagen y otro los mapas.

**Dónde se ven.** En `Mejorado` (el brillo de armaduras prendido), con Vulkan o Direct3D 12. `_m` y `_r` valen en lo que recibe luz: los luchadores, sus armaduras y algunos objetos. Los escenarios llegan con la luz ya pintada y no tienen para dónde miran: ahí solo vale `_e`. Las grietas y el daño van encima.

**No hay mapa de normales (`_n`).** Los modelos del juego traen una normal por esquina y no dicen cómo está girada la imagen sobre la superficie; hacerlo bien pide un dato nuevo por vértice.

**Costo.** Sin mapas, ninguno: en PS2 fiel no se carga ni un archivo. Con tres juegos de mapas en una pelea, en la PC (Radeon integrada, sin tope), de 442 a 424 imágenes por segundo en el peor caso.

## 3. La imagen final sin programar

`config/graphics.json`, en `Mejorado`:

```json
{"brillo_armaduras": true, "bloom": 0.35, "contraste": 1.05, "saturacion": 1.1, "tonos": 0.3}
```

| Clave | Valor | Neutro |
|---|---|---|
| `bloom` | 0 a 1: el resplandor alrededor de lo más claro | 0 |
| `contraste` | 0.5 a 1.5 | 1 |
| `saturacion` | 0 a 2; 0 es blanco y negro | 1 |
| `tonos` | 0 a 1: una curva de película, con más detalle en lo claro y negros firmes | 0 |
| `parametros` | cuatro números para el sombreador del mod (sección 4) | 0, 0, 0, 0 |

Además valen las de siempre: `brillo_armaduras`, `brillo_intensidad`, `danio_armaduras`, `danio_intensidad`, `sangre`... ([lista completa](MODS_V091.md#configgraphicsjson-y-configperformancejson)). Con todo en neutro, o en PS2 fiel, esta pasada no existe y la imagen es la misma byte a byte.

### Los colores de los Big Bang Attack: `config/bba_palettes.json`

En Mejorado, la luz de cada Big Bang Attack lleva el color de quien lo hace, y el blanco queda para el centro. Un mod cambia los que quiera; los demás siguen con los de fábrica.

```json
{"attacks": [
  {"character": 0, "color": "#ff3030", "core": "#fff0d0", "dark": "#200000"},
  {"character": 3, "attack": 1, "color": "#40ffb0", "strength": 60}
]}
```

| Clave | Qué es | Si falta |
|---|---|---|
| `character` | el número del personaje, de 0 a 23 ([lista](MODS_V091.md)) | obligatoria |
| `attack` | 0, 1 o 2: cuál de sus tres ataques | los tres |
| `color` | la luz de alrededor | el de fábrica |
| `core` | el centro de la luz | el de fábrica |
| `dark` | hacia dónde se oscurece el fondo | el de fábrica |
| `strength` | 0 a 100; con 0 el ataque se ve como en la consola | 100 |

De fábrica: Seiya, azul cielo con centro dorado; Shiryu, verde jade; Hyoga, cian; Shun, magenta; Ikki, naranja fuego; los Dorados, ámbar; Saga y Géminis misterioso, violeta; los de Plata y los de Acero, celeste plateado. Se apagan con `bba_colores = no` en `saintseiya.ini`, en el launcher o en
`config/graphics.json`. Un `shaders/blit.wgsl` recibe el color en `tint`.

No hay opción de filtrado anisotrópico: las imágenes del juego son chicas y no traen versiones reducidas, así que no tendría entre qué elegir.

## 4. `shaders/blit.wgsl`

El último paso, de la imagen del juego a la ventana, escrito en WGSL. Vale con Vulkan y Direct3D 12. Se prueba antes de usarlo: si no compila, queda el de fábrica y se avisa.

Entradas `vs` y `fs`; `@group(0) @binding(0)`, la imagen como `array<u32>` de solo lectura (un `RGBA` de 8 bits por punto); `@binding(1)`, este bloque de 128 bytes:

```wgsl
struct Blit {
    width: u32, height: u32,          // la imagen del juego, en pixeles
    current: u32, previous: u32,      // donde empieza en `pixels` la imagen de ahora y la anterior
    blend: u32,                       // 0 a 256: cuanto entra de la anterior
    out_width: u32, out_height: u32,  // el tamaño con el que se muestra
    options: u32,                     // lo que eligio el jugador en Video: 1 bordes suaves, 2 filtro suave, 4 nitida
    time: f32,                        // segundos, contados por el juego
    improved: f32,                    // 1 en Mejorado, 0 en PS2 fiel
    attack: f32,                      // 0 a 1: hay un Big Bang Attack en pantalla; sube y baja en un cuarto de segundo
    impact: f32,                      // 1 cuando un golpe acaba de sacar vida; llega a 0 en un tercio de segundo
    tint: vec4<f32>,                  // el color del Big Bang Attack (alfa 0: ninguno)
    stage: vec4<f32>,                 // el color de la niebla del escenario
    user: vec4<f32>,                  // "parametros" de config/graphics.json
    look: vec4<f32>,                  // bloom, contraste, saturacion y tonos pedidos
    fight: vec4<f32>,                 // vida de cada luchador (0 a 1) y su numero de personaje (255: nadie)
}
```

- **Un sombreador viejo sigue andando.** Los primeros 32 bytes son los de siempre; el que declara solo esos no nota nada.
- **Los datos nuevos los llena `native`.** En la v1.1 y anteriores no existen, y al empezar valen 0: hay que escribir el sombreador de modo que 0 no rompa nada.
- **Reemplaza la pasada de la sección 3.** Con un `blit.wgsl` en uso, `bloom`, `contraste`, `saturacion` y `tonos` no se aplican solos: llegan en `look`, por si el sombreador los quiere usar. El registro lo dice.
- Todo sale de mirar la memoria del juego una vez por imagen. Nada vuelve al juego, así que no cambia la pelea ni ONLINE.

**`shaders/gs.wgsl` ya no tiene lugar.** Era el programa del chip de video de la consola, que `native` no emula. Se ignora con un aviso y el resto del mod carga igual. Lo que se hacía con él, ahora: colores y resplandor, sección 3; efectos sobre la imagen, sección 4; metal y luz propia, sección 2.

## 5. Qué se ve en cada placa

| Qué trae el mod | Vulkan y Direct3D 12 | OpenGL |
|---|---|---|
| `textures/*.png` | Sí | Sí |
| Mapas `_m`, `_r`, `_e` | En Mejorado | No se cargan |
| `config/graphics.json`: brillo, daño, sangre, `bloom`... | En Mejorado | No, con aviso |
| `config/bba_palettes.json` | En Mejorado | No |
| `shaders/blit.wgsl` | Sí | No, con aviso |
| `shaders/gs.wgsl` | No, con aviso | No, con aviso |
| `audio/`, `text/`, Latino, `config/characters/*.ini` | Sí | Sí (las marcas del `.ini` se ven en Mejorado) |
| `bgm/` | Sí | Sí |

**Lo que cuesta un paquete grande de `.png`.** El Moto G32 con las 4.782 imágenes del juego reemplazadas, tope de 120, en corridas alternadas: 114,4 y 114,7 imágenes por segundo con el mod, 103,8 y 114,9 sin él. En la v0.2 eran 93 contra 113: cada imagen del mod se dibujaba como si tuviera partes transparentes, aunque no las tuviera, y eso impedía juntar dibujos.

## 6. Música propia: `bgm/`

Los temas de esta carpeta se suman a la franja de la selección de escenario, detrás de los del disco. No reemplazan nada: para cambiar una música del juego por otra se usa `audio/BGM/` ([MODS_V091.md](MODS_V091.md)).

```
mods/musica_propia/
  mod.json
  bgm/
    tracks.json      opcional
    final.ogg
    salon.flac
```

**Alcanza con los archivos.** Sirven `.ogg` (Vorbis), `.flac`, `.wav` y los `.adx` del juego; `.mp3`, `.m4a` y Opus no. Sin `tracks.json`, cada archivo es una pista con su nombre y vuelve a empezar al terminar. Con `tracks.json` aparecen solo las que nombra, en ese orden:

```json
{"tracks": [
  {"id": "final", "title": "El final", "file": "final.ogg", "loop_start": 12.5, "loop_end": 96.2, "volume": 0.9},
  {"file": "salon.flac"}
]}
```

| Campo | Qué es | Si falta |
|---|---|---|
| `file` | El archivo, dentro de `bgm/` (puede estar en una subcarpeta) | La pista no se usa y el registro lo dice |
| `id` | Con qué se la reconoce: letras sin tilde, números, espacios, `.`, `-` y `_` (hasta 64). Una vez publicado, no conviene cambiarlo | El nombre del archivo |
| `title` | Lo que se lee en la franja | El `id` |
| `loop_start`, `loop_end` | En segundos, hasta 1200: al llegar al segundo vuelve al primero. Entre los dos, un segundo o más | Todo el archivo |
| `volume` | De 0.05 a 2 | Se iguala solo al nivel de la música del disco |

- Hasta 500 pistas por mod. El teléfono usa los primeros minutos de un tema muy largo, según la memoria que tenga, y lo anota en el registro.
- **Cambiar los nombres de las pistas**, también las del disco: `mods/bgm_titulos.json`, suelto en `mods/`, con `{"B18": "Mi título", "musica_propia:final": "Otro"}`.
- **La lista normal muestra 16 temas del disco**: los que tienen vuelta y duran 45 segundos o más. `bgm_show_all = 1` en `saves/saintseiya.ini` agrega el resto (escenas, fanfarrias y cortes). `--list-tracks` escribe todas con su nombre.
- **ONLINE:** elige el anfitrión y viaja solo el nombre (`musica_propia:final`), nunca el sonido. Si el otro no tiene ese tema, a él le suena el del escenario, con un aviso, y la pelea sigue igual. `bgm/` no cuenta para «mismos mods».
- **Antes de publicar**, que la música sea tuya o tenga una licencia que lo permita.

## 7. Lo que viene (v0.3, sin hacer)

Es una propuesta para discutir: nada de esto existe todavía.

**Modelos 3D en glTF sobre el esqueleto del juego**

- Un luchador tiene 51 huesos. `native` recibe la matriz de cada uno, ya calculada por el juego, en los mismos paquetes que la malla (`native/scene.cpp`). El reemplazo no necesita tocar las animaciones: alcanza con dibujar otra malla con esas matrices.
- **Archivo:** `models/<id>/modelo.glb` y `modelo.json`. En el `.glb`, una piel de 51 articulaciones con los nombres `h00` a `h50`, en la pose de reposo del original; hasta 4 huesos por vértice, contra los 2 de la consola. En el `.json`, qué mallas del original esconde.
- **Reconocer qué se reemplaza:** las mallas ya se identifican por el hash de sus datos. Una herramienta exporta el modelo del disco del jugador con esos números puestos, y el mod nombra números, no archivos del juego.
- **Lo que hay que resolver:** la tela y el pelo que el juego mueve por su cuenta, las armaduras que cambian en una cinemática, la silueta de la sombra (sale de la misma malla) y un tope de vértices para los teléfonos. En OpenGL 2.1 y ES 2 quedaría el modelo original.
- **ONLINE:** es solo imagen. No entra en la comparación de mods.

**Modo foto y cámara libre**

- La cámara llega en cada paquete como una matriz de vista y otra de proyección. Para una cámara libre, `native` cambia solo la vista al dibujar; el juego sigue con la suya.
- Con la pelea en pausa se vuelve a dibujar la última imagen guardada: ya se hace para las imágenes intermedias (`native/tween.hpp`).
- **Lo que hay que resolver:** el juego no manda lo que su cámara no ve, así que por los costados faltan cosas; los carteles 2D de humo y chispas miran a la cámara original; el marcador va aparte y se puede esconder.
- **ONLINE:** solo después de la pelea, para no dar ventaja ni frenar al otro.
