# Cambios

Versión europea de *Saint Seiya: The Sanctuary* (`SLES-53201`) para Windows x64 y, desde la v1.1, Android. Cada versión enlaza sus notas completas.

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
