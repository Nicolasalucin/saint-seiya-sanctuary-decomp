# Ejemplos de mods

Plantillas sin material del juego. Copiá la carpeta que te sirva dentro de `mods/`, cambiale el nombre y el `id` de `mod.json`, y activala en el
launcher, pestaña **Audio y Mods**. La guía está en `docs/MODS_V091.md`.

| Carpeta | Qué muestra |
|---|---|
| `preset_armaduras` | Brillo, daño y sangre desde un archivo |
| `rendimiento_basico` | Opciones de rendimiento |
| `bba_tiempos` | Tiempos de Big Bang Attack (se leen, pero la 0.9.1 todavía no los usa) |
| `plantilla_audio` | Voces, música, efectos y textos |
| `plantilla_texturas` | Imágenes |

Antes de publicar un mod: `python tools/validar_mod.py mods/tu_mod`
