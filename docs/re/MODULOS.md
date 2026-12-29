# Modulos de src/overrides

Generado con criterio de direcciones: el enlazador del juego deja juntas las funciones de cada archivo fuente, asi que un rango delimitado por
funciones ya identificadas se asigna entero. El mapa con la evidencia de cada rango es `config/modules.csv`; lo que no cae en un rango con
evidencia, ni se puede ubicar por las reglas de abajo, queda en `unclassified` (no es un modulo del juego: es "todavia no se sabe").

```
src/overrides/
  overrides.cpp            unica unidad de compilacion: ayudantes, pantalla de idiomas, STRUCTS y override_run
  overrides_manual.cpp     indice a mano: tipos Vec4/Mat4, #include de los modulos, despacho run_manual
  overrides_auto.inc       indice automatico: #include de los modulos, retornos, despacho run_auto
  game/<modulo>/<modulo>_manual[_NN].cpp    a mano (se publican)
  game/<modulo>/<modulo>_auto[_NN].inc      pasaje automatico (NUNCA se publica)
```

**Reparto (2026-12-10, F-0153):**

| Modulo | A mano | Automaticas | Total | Antes (F-0150) | Confianza baja antes |
|---|---|---|---|---|---|
| `ai_cpu` | 6 | 80 | 86 (1.2 %) | 79 | 0 |
| `audio` | 1 | 191 | 192 (2.6 %) | 185 | 0 |
| `camera` | 33 | 54 | 87 (1.2 %) | 76 | 0 |
| `combat` | 46 | 247 | 293 (4.0 %) | 446 | 178 |
| `core_engine` | 15 | 346 | 361 (5.0 %) | 1286 | 1085 |
| `dialogue` | 18 | 317 | 335 (4.6 %) | 179 | 0 |
| `fighter` | 96 | 416 | 512 (7.1 %) | 533 | 0 |
| `formats_io` | 16 | 131 | 147 (2.0 %) | 111 | 0 |
| `graphics_vu` | 127 | 827 | 954 (13.1 %) | 474 | 0 |
| `hud` | 3 | 72 | 75 (1.0 %) | 77 | 0 |
| `math3d` | 70 | 37 | 107 (1.5 %) | 53 | 0 |
| `mode_select` | 37 | 142 | 179 (2.5 %) | 192 | 76 |
| `scene_objects` | 323 | 1673 | 1996 (27.5 %) | 2139 | 272 |
| `stage` | 101 | 522 | 623 (8.6 %) | 433 | 0 |
| `story_map` | 64 | 313 | 377 (5.2 %) | 369 | 72 |
| `ui_menu` | 45 | 887 | 932 (12.8 %) | 591 | 28 |
| `unclassified` | 0 | 0 | 0 (0.0 %) | 33 | 0 |
| **Total** | 1001 | 6255 | 7256 | 7256 | 1711 |

No queda ninguna en `unclassified` ni con confianza baja. 3603 (50 %) tienen confianza alta, 3647 (50 %) media y 6 van a `math3d` por su nombre. Media no es
certeza: en los rangos quiere decir que se leyeron las funciones que definen el bloque, no todas las que tiene adentro.

**Como se ubica cada una.** Primero, los rangos de `config/modules.csv`. Fuera de ellos, `config/module_functions.csv`: una fila por funcion, con la regla
y la evidencia. Lo genera `tools/re/classify.py` desde el ejecutable, los rangos, `docs/re/STRUCTS.json`, los hechos de `config/module_seeds.csv` y las
trazas por modo (`config/mode_trace.csv` y `config/dynamic_calls.csv`, de `tools/re/mode_trace.py`).

| Regla | Que prueba | Funciones | Acierto medido | Confianza |
|---|---|---|---|---|
| `fabrica` | metodo de clases que solo instala una fabrica identificada | 1102 | | alta |
| `unidad` | mismo archivo fuente (orden de las constantes, en `.sdata` y en dos tramos de `.rodata`) | 803 | 777 de 777 | alta |
| `vecina` | entre dos ubicadas por hechos en el mismo modulo, a menos de 8 KB | 500 | 351 de 356 (ocultando el grupo de evidencia entero) | alta |
| `clase` | metodo de una sola tabla virtual | 233 | 400 de 410 (406 con la pelea como una sola cosa) | alta o media |
| `archivo` | pide archivos de un subsistema, o fue leida | 176 | | la de la semilla |
| `tipo`, `hardware` | recibe una estructura tipada; toca registros graficos | 27 | | alta o media |
| `cadena` | solo se llega a ella desde ese modulo y no corrio fuera de sus modos | 236 | 372 de 498 (397) | media |
| `inicial` | inicializador estatico | 56 | | media |
| `metodo` | todas sus tablas virtuales las instala el mismo modulo | 18 | 137 de 152 (143) | media |
| `utilidad` | hoja chica sin datos propios que nombran tres subsistemas o mas | 8 | 1 de 4 (muestra chica) | media |
| `comun`, `modo`, `motor`, `cercana` | solo donde corre o junto a que esta | 0 | 66 de 113, 64 de 246, 34 de 537 | baja |

Las de confianza baja siguen en la herramienta para avisar: si una funcion nueva cae ahi, hay que leerla.

`scene_objects` es el mas grande porque ahi estan las 388 clases que crea `0016C000`: objetos y efectos que usan igual el titulo, la historia y la pelea
(F-0149). `core_engine` junta el arranque, el secuenciador de modos, los mandos, los numeros
al azar, el modo de video y las utilidades de biblioteca. Bajo de 1286 a 361 porque casi todo lo que "corria en todos lados" resulto ser de graficos, menus y textos.

Las 75 funciones de `overrides.cpp` (pantalla de idiomas y 0x315040..0x316040) no se reparten: 1001 + 6255 + 75 = 7331, el total reemplazado.

Reglas:
- El despacho sigue siendo por direccion (`run_manual` y `run_auto`): mover una funcion de modulo no cambia que se ejecuta.
- Una operacion de vectores o matrices confirmada por caja negra (F-0140, nombre `mat4_*` / `vec*_*` con direccion) va a `math3d` este donde este.
- Las funciones a mano que comparten plantillas o ayudantes viajan juntas; si sus direcciones caen en modulos distintos, el grupo queda en
  `unclassified`, salvo que sean todas plantillas de vectores y matrices (`mat4_*`, `vec*_*`, `set_vec*_*`): esas van a `math3d` (4 grupos, 12 funciones).
- Ningun archivo pasa de 4 MB (el hook rechaza mas de 5).

Para cambiar el reparto: editar `config/modules.csv` o `config/module_seeds.csv` (con su evidencia), correr `python tools/re/classify.py --write` y despues
`python tools/re/modules.py`. `classify.py --explain DIRECCION` dice por que una funcion esta donde esta y `--pending N` muestra los bloques sin ubicar. `--check` dice si el arbol esta al
dia y `--report` da la tabla de arriba. Las herramientas no conocen las rutas: las piden a `tools/re/source_tree.py`. `batch_recomp.py` y
`add_manual_block.py` ya escriben en el modulo que corresponde.

El codigo automatico se reconoce por su contenido (`//@ DIRECCION tipo ...`), no por el nombre del archivo: `package.py` y `public_tree.py` lo
rechazan o lo borran aunque cambie de lugar.
