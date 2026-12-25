# Saint Seiya: The Sanctuary — port nativo para PC · v0.9.1

Agrega **mods por carpeta**. Sin mods, el juego se comporta igual que la v0.9. Requisitos, instalación paso a paso, controles, opciones y límites
conocidos son los de la [v0.9](RELEASE_v0.9.md); el archivo ahora es `SaintSeiya_Recomp_v0.9.1.zip`.

## Novedades

- **Soltar y encender:** poné la carpeta de un mod en `mods/` y encendela en el launcher, pestaña **Audio y Mods**. No se recompila nada.
- **Orden:** si dos mods cambian lo mismo, gana el de más arriba. El launcher avisa del conflicto y dice cuál se usa.
- **Respaldo:** si un archivo falta o está dañado, vale el del mod siguiente y, al final, el original del disco.
- **Qué puede cambiar un mod:** sonidos, textos, imágenes, opciones de gráficos y rendimiento, marcas de cada personaje y sombreadores.
- **Para quien hace mods:** plantillas en `mods_ejemplos/` y un validador, `tools/validar_mod.py`.

Guía completa: [`MODS_V091.md`](MODS_V091.md).

## Actualizar desde la v0.9

Descomprimí la v0.9.1 en una carpeta nueva y copiá tus carpetas `assets/`, `saves/` y `mods/` (y `latino/`, si la usás). Los mods que ya tenías
siguen funcionando sin cambios.

## Límites

- Los tiempos de Big Bang Attack (`config/bba_timings.json`) se leen y se validan, pero el motor todavía no los usa.
- No se cargan programas (DLL) de los mods.
- En ONLINE los dos jugadores necesitan los mismos mods de sonido y de texto. Un mod con `shaders/gs.wgsl` apaga ONLINE.
- Un video de apertura con otra resolución no está probado.
- El online se probó solo entre dos copias en una misma PC, y todo el juego en una sola PC (Ryzen 5 6600U con Radeon integrada, Windows 11).
