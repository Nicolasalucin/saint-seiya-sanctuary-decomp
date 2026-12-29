# Cambios

Versión europea de *Saint Seiya: The Sanctuary* (`SLES-53201`) para Windows x64. Cada versión enlaza sus notas completas.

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
