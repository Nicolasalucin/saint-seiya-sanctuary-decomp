# Ejemplos de mods

Plantillas sin material del juego. Copiá la carpeta que te sirva dentro de `mods/`, cambiale el nombre y el `id` de `mod.json`, y activala en el
launcher, pestaña **Audio y Mods**. La guía está en `docs/MODS_V091.md`;
lo que se sumó en la 0.2.1, en `docs/NATIVE_MODS_GUIDE.md`.

| Carpeta | Qué muestra |
|---|---|
| `preset_armaduras` | Brillo, daño y sangre desde un archivo |
| `rendimiento_basico` | Opciones de rendimiento |
| `bba_tiempos` | Tiempos de Big Bang Attack (se leen, pero la 1.0 todavía no los usa) |
| `plantilla_audio` | Voces, música, efectos y textos |
| `plantilla_texturas` | Imágenes |
| `mapas_de_material` | Qué partes de una imagen son metal, ásperas o dan luz (`_m`, `_r`, `_e`), con `mod.toml` |
| `imagen_final` | Bloom, contraste, saturación y tonos, sin escribir un sombreador |
| `colores_de_ataques` | Otros colores para dos Big Bang Attack (`config/bba_palettes.json`) |
| `musica_propia` | Temas para la franja de música de la selección de escenario (`bgm/tracks.json`; los archivos los ponés vos) |
| `borde_con_golpes` | Un `shaders/blit.wgsl` que lee los golpes, el Big Bang Attack y los números que elige el mod |

Antes de publicar un mod: `python tools/validar_mod.py mods/tu_mod`
