# Cambios

Versión europea de *Saint Seiya: The Sanctuary* (`SLES-53201`) para Windows x64 y, desde la v1.1, Android. Cada versión enlaza sus notas completas.

## v0.2.1

Notas: [`docs/RELEASE_V021_NOTES.md`](docs/RELEASE_V021_NOTES.md). Trae todo lo de la v0.2, que no llegó a salir.

**Nuevo**
- **Música a elección** en la selección de escenario, con temas del disco y de los mods: `pista`, `bgm_show_all`, `--track` ([guía](docs/NATIVE_MODS_GUIDE.md#6-música-propia-bgm)).
- **Armaduras que se rompen por etapas**, con chispas y esquirlas, y sangre en tres niveles (`sangre = 0`, `1` o `2`). El daño cae durante la cinemática de cada Big Bang Attack, golpe por golpe; las agujas de Milo atraviesan la armadura.
- **Big Bang Attack con el color de cada personaje:** `bba_colores` y `config/bba_palettes.json`.
- **Mods:** `mod.json` o `mod.toml` cortos, prioridad, mapas `_m`, `_r` y `_e`, ajustes de la imagen final y datos de la pelea en `blit.wgsl`.
- **Android 5 a 9** con el `.apk` de 32 bits (probado en 6.0.1), modo juego y proporción automática.
- `particulas = auto|todas|menos|pocas`, `saltar_imagenes = auto|no` y `ahorro = auto|no|medio|maximo`, para equipos viejos.
- `fps_objetivo = auto|60|50|25`. Las 25 valen solo en la pelea: los menús y las cargas siguen hasta 50.

**Mejorado**
- Un equipo que no llega muestra menos imágenes en lugar de ir en cámara lenta. En un Galaxy J2 Prime, la pelea pasó de unos 20 pasos por segundo a 50, y se ven unas 24 imágenes por segundo de las 25 que hace el juego.
- La resolución interna del launcher vale también con el dibujador nuevo.
- ONLINE comparte el nombre de la pista elegida y no se corta si un lado va a 25 imágenes por segundo y el otro a 60.

**Cambia**
- El dibujador nuevo (`native`) es el único para jugar. `dibujador` y `mezcla_en_placa` se leen y no hacen nada; `efectos_ligeros` vale como `particulas`.

## v0.2 (no se publicó)

Notas: [`docs/RELEASE_V02_NOTES.md`](docs/RELEASE_V02_NOTES.md). Es más nueva que la v1.1: la numeración volvió atrás para decir mejor en qué estado está el proyecto.

**Nuevo**
- **Dibujador nuevo, en prueba**, que no imita el chip de video de la consola: `dibujador = auto|clasico|nuevo`, también en el launcher (**Video**) y en el menú del teléfono ([`docs/NATIVE_NO_GS.md`](docs/NATIVE_NO_GS.md)).
- **Placas viejas:** con él el juego anda con OpenGL 3.3, 2.1 y 1.1 en Windows y con OpenGL ES 3, 2 y 1.1 en Android. En Auto se llega solo.
- **Teléfonos de 32 bits** (`armeabi-v7a`) y sin Vulkan.
- `frecuencia = auto`: 60 pasos por segundo en PC con el dibujador nuevo y Vulkan o Direct3D 12; 50 en el resto.

**Mejorado**
- El dibujador nuevo, contra el del 30 de diciembre: un 17 % más de imágenes sin tope en la PC y, en un Moto G32 con gráficos mejorados, de 50-54 a 60 imágenes por segundo en una pelea.
- En el teléfono, la primera vez que se abre ya no se traba 2 segundos al compilar los programas de la placa.
- Una placa lenta muestra menos imágenes en lugar de poner el juego en cámara lenta.
- Los mods de texturas van bien en el teléfono con el dibujador nuevo.

**Arreglado**
- A 60 pasos por segundo la ronda duraba 180 segundos en lugar de 150.
- Con el dibujador nuevo, el menú principal iba a 2 imágenes por segundo en el teléfono.

**Cambia**
- ONLINE no conecta con la v1.1: los dos necesitan la v0.2.
- Los mods la ven como `1.1`: los que andaban con la v1.1 siguen andando.
- Sin Vulkan ni Direct3D 12, en Auto ya no dibuja el procesador: dibuja la placa con OpenGL.

**Problema conocido**
- No se probó en una PC vieja de verdad ni en un teléfono de gama baja de 32 bits.

## v1.1 (2026-12-30)

Notas: [`docs/RELEASE_v1.1.md`](docs/RELEASE_v1.1.md). Trae todo lo de la nightly.

**Nuevo**
- **El juego en Android** (arm64), con la misma partida que en Windows: controles en la pantalla que se pueden mover, mandos, mods, 16:9 y la imagen del juego elegida desde el teléfono ([`docs/ANDROID.md`](docs/ANDROID.md)).
- **ONLINE entre un teléfono y una PC**, con cualquiera de los dos de anfitrión.
- **Revancha sin salir de la sala:** al terminar una pelea ONLINE los dos vuelven a la misma sala, sin otro código, y se pueden cambiar las reglas.
- El código de una sala copiado (o el mensaje entero) ya aparece escrito al entrar a **JOIN**. En el teléfono, el código se comparte con la aplicación que elijas.

**Mejorado**
- ONLINE va a 60 pasos por segundo en lugar de 50: la velocidad es la misma y los botones contestan antes.
- `frecuencia = 60` en `saves/saintseiya.ini` hace lo mismo fuera de ONLINE.

**Arreglado**
- Dos PC con placas de video distintas podían terminar en `PARTIDA DESINCRONIZADA` por el destello del sol.
- No se podía entrar a la sala de una PC conectada por cable y por Wi-Fi a la vez.
- Con los dos en la misma casa, JOIN con el código daba `NO ROOM FOUND` si el router no deja volver a entrar por la dirección pública. Ahora busca esa sala también en la red local.

**Cambia**
- ONLINE no conecta con la v1.0 ni con la nightly: los dos necesitan la v1.1.
- Los mods la ven como `1.1`.

**Problema conocido**
- Los mods que cambian texturas andan muy lentos en el teléfono por ahora. En Windows, no.

## v1.1 Nightly (2026-12-29, pre-release)

Notas: [`docs/RELEASE_v1.1-nightly.md`](docs/RELEASE_v1.1-nightly.md).

Versión de prueba; la recomendada sigue siendo la v1.0. Los mods la ven como `1.0`.

- Mejorado a 60 FPS ya no baja a unos 40: el regulador confundía un cuadro tardío con falta de velocidad.
- **Mezcla en placa (experimental)**, apagada de fábrica: Mejorado a 120 FPS da 112,5 imágenes por segundo en una Radeon integrada (la v1.0 daba 75,5), con hasta 1,8 GB de memoria de video.
- ONLINE aguanta cortes de hasta 12 segundos con un aviso en pantalla, reconoce al otro si vuelve con otra dirección y dice en español por qué terminó la pelea.
- En 16:9, los adornos de piedra de la pantalla VS rodean los dos lados enteros, también antes de las peleas de la historia, y el Seiya de las pantallas de carga queda en su esquina.

## v1.0 (2026-12-28)

Notas: [`docs/RELEASE_v1.0.md`](docs/RELEASE_v1.0.md).

**Nuevo**
- Selector **Aspecto** en el launcher: PS2 fiel (de fábrica) o Mejorado, con intensidad para el brillo y para el daño de las armaduras. No cambia las auras ni los efectos de los Big Bang Attack.
- Los destellos de las armaduras no titilan ni se queman, y el daño aparece de a poco en lugar de golpe.
- El repositorio trae el código C++ con nombres, y las tablas de funciones, estructuras y datos.
- Guía para modificar el código ([`MODDING_GUIDE.md`](MODDING_GUIDE.md)) y lista de ganchos ([`docs/v2/MOD_HOOKS.md`](docs/v2/MOD_HOOKS.md)).

**Mejorado**
- Entre 2,5 y 23,5 % menos de tiempo por cuadro en las siete mediciones hechas, sin tope de cuadros.
- El launcher avisa que para cambiar el aspecto hay que reabrir el juego, y cuánta memoria de video suma Mejorado.

**Cambia para quien hace mods**
- El juego se presenta como `1.0` en `game_version`. `">=0.9.1"` sigue valiendo; un mod que pida `<1.0` no carga.

**Sigue igual**
- El comportamiento del juego: mismos ciclos y mismas imágenes en las peleas de control.

## v0.9.1 (2026-12-25)

Notas: [`docs/RELEASE_v0.9.1.md`](docs/RELEASE_v0.9.1.md).

- Mods por carpeta con `mod.json`: se sueltan en `mods/` y se encienden y ordenan en el launcher.

## v0.9 (2026-12-24)

Notas: [`docs/RELEASE_v0.9.md`](docs/RELEASE_v0.9.md) y [`docs/CHANGELOG_0.9.md`](docs/CHANGELOG_0.9.md).

- Brillo y daño de las armaduras, y sangre, apagados de fábrica.
- Funciona en procesadores sin AVX2 (`saintseiya_sse41.exe`).
- OpenGL 1.1, experimental, para placas muy viejas.

## v0.8 y v0.8.1

Notas: [`docs/RELEASE_v0.8.md`](docs/RELEASE_v0.8.md).

- `saintseiya.exe` ya compilado, instalador desde la imagen del disco, 1P vs 2P, ONLINE y 3v3.
- v0.8.1: OpenGL 3.3 como respaldo y selector de renderizador.
