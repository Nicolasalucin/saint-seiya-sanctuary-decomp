# Mods por carpeta: soltar una carpeta y listo

El sistema es el de la v0.9.1 (de ahí el nombre del archivo) y los mods hechos para esa versión siguen funcionando. Lo que se sumó en la 0.2.1 (mapas de
metal y de luz, colores de la imagen, datos de la pelea para los sombreadores, música para las peleas) está en [NATIVE_MODS_GUIDE.md](NATIVE_MODS_GUIDE.md).

Un mod es una carpeta dentro de `mods/`, con un archivo `mod.json` o `mod.toml` adentro. No se recompila nada y nunca se modifica `assets/` ni la imagen del
disco. Con `mods/` vacía, o con todos apagados, el juego usa solo los archivos de tu disco.

## Instalar un mod

1. Descomprimí la carpeta del mod dentro de `mods/`, al lado de `saintseiya.exe`. Tiene que quedar `mods/mi_mod/mod.json`.
2. Abrí `launcher.exe`, pestaña **Audio y Mods**, y encendé su interruptor. Los mods nuevos llegan apagados, salvo que su autor haya puesto `"enabled": true`.
3. Si dos mods cambian lo mismo, gana el que está más arriba: movelo con las flechas.
4. Pulsá **JUGAR**. Los cambios valen al volver a abrir el juego.

**Abrir carpeta mods** lleva a la carpeta y **Actualizar lista** vuelve a leerla. Para desinstalar, apagá el mod o borrá su carpeta.

| Estado | Qué significa |
|---|---|
| Compatible | Encendido y en uso |
| Desactivado | Apagado |
| Requiere Vulkan o Direct3D 12 | No carga con el renderizador elegido (GL 3.3, GL 2.1 o GL 1.1). Vuelve solo al cambiarlo |
| Pide la versión... | Es para otra versión del juego |
| Conflicto | Otro mod encendido cambia los mismos archivos. Dice cuál gana; los dos siguen en uso |
| No se puede usar | `mod.json` roto o con un `id` repetido. Dice el motivo; el resto de los mods carga igual |

El orden y el estado quedan en `saves/mods_config.json`. Si ese archivo se rompe, se avisa y no se usa. Lo que hizo cada mod queda en
`saves/saintseiya.log`, en las líneas `[mods]`.

Todo esto vale igual para `saintseiya.exe` (AVX2) y `saintseiya_sse41.exe` (SSE4.1).

## Qué funciona con solo soltar la carpeta

| Carpeta | Qué lleva | v1.0 |
|---|---|---|
| `audio/` | Voces, música y efectos: `.ogg` (Vorbis), `.wav` (16, 24 o 32 bits) o `.flac`. También gritos de combate (`SE/SE_BATTLEVOICE_NN/<n>.ogg`) | Sí |
| `text/` | Archivos de texto del juego (`.BIN`), enteros | Sí. Uno más grande que el original puede no entrar en la memoria del juego: probalo |
| `latino/` | Paquete del idioma Latino (`tools/latino/build.py`) | Sí. Se usa al elegir Latino en la pantalla de idiomas |
| `textures/` | Imágenes `.png`, al tamaño original o a 2x, 4x u 8x. Al lado, mapas `_m`, `_r` y `_e` ([guía](NATIVE_MODS_GUIDE.md#2-mapas-de-material)) | Sí, menos las que no traen sus colores (fuentes) |
| `shaders/blit.wgsl` | Último paso de la imagen, hasta la ventana | Sí, con Vulkan o Direct3D 12 |
| `shaders/gs.wgsl` | Dibujo del juego entero | Sí, con Vulkan o Direct3D 12. **Apaga ONLINE**. Con `--renderer=native` no se usa: avisa y el resto del mod carga igual |
| `config/graphics.json`, `config/performance.json` | Opciones de gráficos y rendimiento | Sí |
| `config/characters/*.ini` | Qué marca deja cada golpe ([MODDING_PERSONAJES.md](MODDING_PERSONAJES.md)) | Sí. También con `--renderer=native`, en Mejorado |
| `video/` | Otro video de apertura (`DATA/GX_JP.SFD`) | Solo `.SFD`. El cargador admite otro largo de archivo, pero otra resolución **no está probada**. Un MP4 no sirve |
| `config/bba_timings.json` | Tiempos de Big Bang Attack | **Se lee y se valida, pero el motor todavía no los usa** |
| `plugins/` | Programas (DLL) | No se carga nada. Ver [MODS_API_V091.md](MODS_API_V091.md) |

**Siguen necesitando un `.patch` y recompilar:** el daño progresivo y el trasero en Big Bang, el sombreador de brillo y heridas, y cualquier lógica nueva.

## Si un archivo falta o está dañado

Cada archivo se busca en los mods encendidos, de arriba hacia abajo. Si no está o está dañado, vale el del mod siguiente y, al final, el original
del disco. Una voz que falta suena en japonés: no hay silencios ni cierres. Un sombreador se prueba antes de usarlo; si falla, queda el del programa.

El daño que se detecta: sonidos que no se pueden abrir, archivos vacíos, `.ADX`, `.SFD` y textos que no son de ese tipo, y `.png` inválidos. Un `.BIN`
con el tipo correcto pero mal armado por dentro no se detecta.

## `mod.json`

Alcanza con `id`, `name` y `version`. Lo mismo se puede escribir en un `mod.toml` ([formato](NATIVE_MODS_GUIDE.md#1-el-manifiesto)). Un ejemplo más completo:

```json
{
  "id": "mi_mod",
  "name": "Mi mod",
  "version": "1.0.0",
  "author": "Tu nombre",
  "description": "Qué hace, en una frase.",
  "game_version": ">=0.9.1",
  "category": "audio"
}
```

| Campo | Obligatorio | Qué es |
|---|---|---|
| `id` | Sí | Único y sin espacios: letras sin tilde, números, `.`, `-` y `_` (hasta 64) |
| `name`, `version` | Sí | Lo que muestra el launcher |
| `author`, `description` | No | Lo mismo. La v1.1 y las anteriores los piden |
| `enabled` | No (`false`) | Con `true`, el mod llega prendido. Después manda el jugador |
| `features` | No | Qué trae, para avisar si algo no se ve con la placa del jugador ([lista](NATIVE_MODS_GUIDE.md#1-el-manifiesto)) |
| `game_version` | No | `">=0.9.1"`, o varias condiciones: `">=0.9.1, <2.0"`. La v0.2.1 del juego cuenta como `1.1` para los mods (la numeración volvió a 0.x después de la v1.1, la de los mods no): un mod que pida `>=0.9.1` carga y uno que pida `<1.1`, no |
| `category` | No | `audio`, `text`, `textures`, `graphics`, `gameplay_visual`, `performance`, `video` o `bundle`. Solo informa. La v1.1 y las anteriores piden este campo y el anterior |
| `priority` | No (100) | De 0 a 1000. El más alto entra más arriba en la lista, hasta que el jugador la ordene |
| `requires_renderer` | No (`["any"]`) | `vulkan`, `d3d12`, `opengl`, `gdi`, `gl1` o `any`. Con el renderizador en Auto carga si están `vulkan` y `d3d12` |
| `locks_resolution_1x` | No (`false`) | Deja la resolución interna en 1x y lo avisa |
| `online_safe` | No (`true`) | Con `false`, ONLINE queda apagado mientras el mod esté en uso |
| `provides` (o `capabilities`) | No | Qué carpetas toca. Solo informa |
| `conflict_group` | No | Dos mods encendidos del mismo grupo muestran el aviso de conflicto |

El JSON es estricto: sin comentarios, sin comas de más y sin claves repetidas. Un campo desconocido no molesta.

## Armar un mod

1. Copiá una plantilla de `mods_ejemplos/` dentro de `mods/` y cambiá el nombre de la carpeta y el `id`.
2. `saintseiya.exe --export-mod-base` escribe en `mod_templates/` los sonidos y las imágenes de tu copia, para ver rutas y nombres. **No los publiques.**
3. Poné solo tus archivos, con la misma ruta y nombre: `audio/BGM/B01.ogg` reemplaza `BGM/B01.ADX`.
4. Revisalo antes de publicarlo:

```bash
python tools/validar_mod.py mods/mi_mod --assets assets
```

El validador revisa `mod.json`, los formatos, los textos más grandes que el original y las rutas de tu PC. Con varios mods en la misma orden avisa cuáles
chocan. No cambia nada y no necesita instalar nada además de Python.

### `config/graphics.json` y `config/performance.json`

Los dos admiten las mismas claves. Lo que fija un mod vale mientras esté en uso y le gana a la opción del launcher, que no se modifica.

| Clave | Valor |
|---|---|
| `brillo_armaduras`, `danio_armaduras` | `true` o `false`. Necesitan Vulkan o Direct3D 12 |
| `sangre` | `0` (no), `1` (sutil) o `2` (intensa). Se ve con el brillo o el daño encendidos. `false` vale como `0` y `true`, como `2` |
| `brillo_intensidad`, `danio_intensidad` | De 0 a 100 |
| `bba_colores` | `true` o `false`: la luz de cada Big Bang Attack con el color de su personaje. Va con el brillo ([guía](NATIVE_MODS_GUIDE.md)) |
| `escala` | `"1x"`, `"1.5x"`, `"2x"`, `"3x"` o `"4x"` |
| `bloom`, `contraste`, `saturacion`, `tonos`, `parametros` | Con `--renderer=native` ([valores](NATIVE_MODS_GUIDE.md#3-la-imagen-final-sin-programar)) |
| `particulas` | `"todas"`, `"menos"` o `"pocas"`: cuánto polvo, humo y escombros se dibuja. La clave vieja `efectos_ligeros: true` vale como `"menos"` |
| `audio_hd` | Mezcla de mayor calidad |
| `disco_en_ram_mb` | De 0 a 1024: memoria para los archivos del combate (`1` equivale a 256) |
| `placa_bajo_consumo` | `true` elige la placa integrada si hay dos |

### `config/bba_timings.json`

```json
{"version": 1, "attacks": [
  {"character": 10, "attack": 2, "beats": [{"at": 214, "damage": 44, "marks": 64}, {"at": 373, "damage": 64, "marks": 64}]}
]}
```

`character` es el id del personaje, `attack` cuál de sus tres (0 a 2) y `beats`, de 1 a 11 momentos. `at` es el reloj de la cinemática; `damage` y `marks`
son la parte del daño ya visible, sobre 64. Tienen que avanzar y terminar los dos en 64.

### `shaders/`

`blit.wgsl` necesita las entradas `vs` y `fs`, con un `storage` de solo lectura en el binding 0 y un `uniform` en el 1: 32 bytes, o hasta 128 si usa los datos de la pelea ([el bloque entero](NATIVE_MODS_GUIDE.md#4-shadersblitwgsl)). `gs.wgsl` tiene que
conservar todas las entradas del original, que está en el código del motor (`runtime/src/gs/gpu/`). La primera vez que se usa un `gs.wgsl` el juego
tarda unos segundos más, porque lo prueba en otro proceso.

## ONLINE

Los dos jugadores necesitan los mismos mods de sonido, texto o archivos, y los mismos `config/characters`; si no, no se emparejan. Las texturas, los presets y
`blit.wgsl` pueden ser distintos. `gs.wgsl` y los mods con `online_safe: false` apagan ONLINE.

## Pasar los mods actuales a este formato

| Mod | Qué hacer |
|---|---|
| 01 Gráficos (brillo, daño y sangre) | Ya viene en el programa. Para compartir una configuración: `mods_ejemplos/preset_armaduras` |
| 02 HD 630 | Es un parche del código. Lo que sí se puede soltar: `mods_ejemplos/rendimiento_basico` |
| 03 Audio latino | Ver abajo |
| 04 Big Bang progresivo o trasero | `mods_ejemplos/bba_tiempos` deja lista la tabla. Hace falta un motor que la use |

**Audio latino.** Instalado como en la v0.9 (`mods/Latino` y `latino/` junto al programa) sigue funcionando igual. Para pasarlo al formato nuevo:

1. Renombrá `mods/Latino` a `mods/audio_latino` y poné adentro un `mod.json` con `"id": "audio_latino"`.
2. Mové la carpeta `latino/` adentro: `mods/audio_latino/latino/`.
3. Encendelo en el launcher. En el juego, elegí **Opciones → Sonido → Voz → Latino**, como antes.

El archivo `VOZ_LATINA` tiene que seguir en la raíz del mod.

Las carpetas **sin** `mod.json` siguen con las reglas de la v0.9: se activan desde el mismo lugar del launcher o con la clave `mods` de
`saves/saintseiya.ini`, y van después de los mods nuevos. En ellas las carpetas `audio/`, `text/`, etc. no tienen un significado especial.
