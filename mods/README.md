# Carpeta de mods

Cada mod va en su propia carpeta: `mods/<Nombre>/`. Los que estén en la clave `mods` de `saves/saintseiya.ini` se usan, y el primero tiene
prioridad:

```ini
mods = DoblajeLatino, TexturasHD
```

Dentro de un mod, cada archivo va con **la misma ruta** que tiene en `assets/`. Lo que no esté en ningún mod sale de `assets/`.

- **Sonidos** (voces, música, efectos): `.wav` u `.ogg` con el nombre del `.ADX` que reemplazan.
- **Imágenes**: `.png` con el nombre de la imagen que reemplazan, al tamaño original o a 2x, 4x u 8x.
- Cualquier otro archivo del juego: con su nombre original.

La carpeta `characters/` es distinta: lleva un `.ini` por personaje. Ver `docs/MODDING_PERSONAJES.md`.

Para ver las rutas y los nombres, `saintseiya.exe --export-mod-base` escribe en `mod_templates/` todos los sonidos en `.wav` y todas las
imágenes en `.png`, sacados de **tu** copia del juego (unos 4 GB). Es material del juego: usalo para trabajar y **no lo publiques**. En un mod
van solo los archivos que hiciste vos.

Los límites están en el `README.md` del proyecto, sección «Mods».
