# Personajes por manifiesto

Un archivo `mods/characters/<nombre>.ini` por personaje. Sirve para cambiar la fila de daño de uno de los 24 originales y para reservar la de
uno nuevo. **Es la puerta, no el importador**: la pantalla de selección sigue mostrando solo los 24, y un id nuevo todavía no se puede elegir.
Sin archivos, todo funciona igual que siempre.

```ini
; mods/characters/milo_electrico.ini
nombre  = Milo electrico
id      = 10                  ; 0-23 reemplaza a un original, 24-59 es nuevo
base    = 10                  ; 0-23, de quien hereda (obligatorio desde 24)
voz     = 10                  ; banco SE_BATTLEVOICE_NN
metal   = 214 178 82          ; color de los pedazos de armadura
normal  = impacto 1 1 0 0
tecnica = rayo    2 2 0 4
bba1    = rayo    4 4 1 24
bba2    = rayo    6 4 1 48
bba3    = pesado  8 6 1 96
```

## Claves

| Clave | Valor |
|---|---|
| `id` | obligatoria. Los 24 originales son 0 a 23; los nuevos, **desde 24** hasta 59 |
| `base` | 0 a 23. De ese original sale todo lo que no se escriba |
| `voz` | 0 a 99: número del banco de voces |
| `nombre` | solo para leer; no cambia el resumen de la red |
| `metal` | rojo, verde y azul, de 0 a 255 |
| `normal`, `tecnica`, `bba1`, `bba2`, `bba3` | `<etiqueta> <suma 0-15> <marcas 0-15> <sangra 0-1> <pedazos 0-96>` |

Etiquetas: `impacto`, `pesado`, `aguja`, `rayo`, `fuego`, `hielo`, `corte` y `mental` (no deja marca). `#` y `;` empiezan un comentario.
Un golpe que no se escribe conserva el de `base`, también su forma y su lugar (puños, casco quebrado, corte recto). Uno escrito lleva la forma común de su etiqueta, en el torso.

Un archivo con un error, o con un `id` que ya usó otro, **no se usa**, y la consola dice por qué en una línea `[personajes]`.
Las marcas y los pedazos se ven con `PS2_ARMOR_DAMAGE=1`, y la sangre con `PS2_BBA_BLOOD=1` (sutil) o `2` (intensa).
El agarre no tiene clave: es igual para todos (`pesado 2 1 0 3`: una abolladura y tres pedazos, sin sangre). Como todo golpe, suelta más pedazos si la vida cruza el 25, 60 o 90 % perdido.

## Dónde van los archivos del personaje

En un mod común (`mods/<Nombre>/`), con la misma ruta que en `assets/`; `NN` es el id con dos cifras:

- `DATA/AFSDATA/SAINT/{MODEL,MOTION,COMBO}/NN*`: modelo, animaciones y golpes.
- `DATA/AFSDATA/SE/SE_BATTLE_NN.BIN`: efectos.
- `DATA/AFSDATA/SE/SE_BATTLEVOICE_NN.BIN` y la copia de `SE/FR/`: voces. Van en **las dos** carpetas. El 19 no existe en el juego.

`voz` hoy solo queda anotada y entra en el resumen de la red: el juego sigue abriendo el banco de su propio id.

## Lo que se hereda y no se puede cambiar desde acá

Colisiones, alcance, vida, velocidad y cuadros de cada golpe (frame data) salen de `base`: están en el código y en los datos del juego.
El manifiesto cambia **cómo se ve** el golpe, no cuánto saca.

## Online

Los dos lados se mandan un resumen de los personajes cargados (0 si no hay ninguno). Si es distinto, no se entra a la sala y sale el aviso
**OTHER CHARACTERS**, en vez de una pelea que se separa. Comentarios, orden de las líneas y nombre del archivo no cambian el resumen.
