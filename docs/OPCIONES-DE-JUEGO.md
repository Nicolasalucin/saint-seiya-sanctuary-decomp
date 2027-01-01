# Opciones de juego: modo gráfico y límite de cuadros

> Este documento es para desarrollo (`ps2run`, que no viene en el paquete). Para jugar, las opciones están en el launcher: ver «Cómo jugar» en `README.md`.

El ejecutable (`ps2run`) tiene dos opciones independientes. Al arrancar, el log dice cuál combinación está activa:
`[play] Modo: normal | FPS: native`.

| Opción | Valores | Por defecto | Qué hace |
|---|---|---|---|
| `--mode` | `normal`, `fast` | `normal` | `normal`: imagen idéntica bit a bit a la referencia (si no hay variables `PS2_FAST_*` sueltas en el entorno: con alguna, el log dice `Modo: custom`). `fast`: perfil rápido (`PS2_FAST_GFX=1`), **no exacto**: texturas sin mipmaps ni filtro y sin lectura de la GPU para el punto del sol (el destello de lente se ve siempre). |
| `--fps` | `native`, `50`, `60`, `120`, `180`, `240`, `unlimited` | `native` | Límite de cuadros. Solo cambia algo con ventana. Ver abajo. |

Una opción dada en la línea de comandos manda sobre la variable de entorno equivalente (`PS2_FAST_GFX`, `PS2_NO_LIMIT`, `PS2_FPS_CAP`) y sobre `switches.txt`. Sin la opción valen las variables, como antes. `ps2run --help` muestra este resumen.

## Bajones al romperse un pilar en la 940MX (F-0108)

En la GeForce 940MX de pruebas, las rupturas de pilares con mucho polvo bajan los cuadros porque la placa no alcanza a
dibujarlas. **`--mode fast`** (en el launcher, «Modo gráfico») mejora la fluidez a cambio de menor precisión visual. Medido
en esa PC, en ventana, con entrada automática en el mapa de Tauro: el peor tramo pasó de 31 a 39 cuadros por segundo y otro de 43 a 50.
Fue una corrida por caso; no siempre llega a 50. No se midió en otras placas (con una de entrada vale la pena probarlo) ni se comparó la imagen en esos tramos.

## Equipos de gama baja: `particulas`, y la opción vieja `--light-particles` (F-0110)

Desde la v0.2.1 se elige con `particulas` (`auto`, `todas`, `menos` o `pocas`), en el launcher o en el menú del teléfono; `auto` mira la placa y la memoria.

Lo que sigue es de `--light-particles`, la opción anterior, que solo vale para el dibujador viejo (`ref` y `fast`). En tandas con una masa de partículas translúcidas sueltas (el polvo de una
ruptura, y también la transición previa a la pelea) dibuja una de cada dos. **No es exacto**: se ve menos polvo, menos rocas y menos chispas. La mejora es chica. Medido en una i7-7500U,
en ventana y con entrada automática, en el mapa de Tauro (940MX en la primera ruptura: dos corridas; el resto, una):

| Cuadros por segundo | apagada | encendida |
|---|---|---|
| 940MX, ruptura de pilar | 31 | 34 |
| 940MX, otra ruptura en Tauro | 43 | 43 |
| Intel HD 620, ruptura de pilar | 12,5 | 14 |
| Intel HD 620, otra ruptura en Tauro | 20 | 20 |

No mejora menús ni selección (en la HD 620 siguen en unos 17). No se probó en otras PC ni se miró la imagen en movimiento. Para la 940MX,
`--mode fast` (arriba) rindió más en las rupturas.

**Placa integrada Intel: probar `PS2_GPU_HW=1` (F-0201).** Es una variable de entorno, no una opción, y sigue apagada por defecto. En una HD 620
(driver 24.20.100.6292), en la pelea de Tauro y sin tope, dio 74 a 77 cuadros por segundo; el camino por defecto no terminó la misma prueba en 180 s.
Si `PS2_GPU_HW=1` falla, `gl1` (OpenGL 1.1) dio 66, con una imagen menos fiel. `gdi`, unos 6: solo como último recurso. En la 940MX con ventana
el camino por defecto fue algo más rápido (82 contra 77): ahí no hace falta cambiar nada. Con Vulkan y un driver Intel viejo el programa apaga solo una función
de la placa que se relacionó con una caída; el log lo dice (`dual-source blending off`).

## Niveles de `--fps`

| Valor | Qué hace | Variable que fija |
|---|---|---|
| `native` | El reloj nativo de la PS2 (50 o 60 Hz) con el sonido que lo ajusta. Es lo que pasa al abrirlo sin opciones. | `PS2_NO_LIMIT=0`, `PS2_FPS_CAP=0` |
| `50`, `60`, `120`, `180`, `240` | Tope fijo a ese valor, con el reloj como único ritmo: un cuadro cada 1/n s. Un tope igual al nativo del juego (50 en PAL, 60 en NTSC) cuenta como `native`. Con otro valor el sonido sale desfasado (como en `unlimited`). Si el equipo no llega al tope, el tope no sube nada. | `PS2_NO_LIMIT=0`, `PS2_FPS_CAP=<n>` |
| `unlimited` | Sin límite. También se acepta `unlocked`. El sonido sale desfasado. | `PS2_NO_LIMIT=1`, `PS2_FPS_CAP=0` |

Con un tope por encima de 60 la presentación pasa a modo inmediato en Direct3D 12 (como con `unlimited`), porque en modo buzón la ventana puede esperar al refresco del monitor. En un monitor de 60 Hz eso puede dar cortes en la imagen (tearing; no se comprobó).

**Lo medido en la PC de desarrollo (i7-7500U, ventana, pantalla de título, 1500 cuadros, F-0089; una consulta WMI informó 60 Hz de refresco):** `native` 50,0 a 50,2 f/s; `50` 50,0 a 50,1 (igual al nativo de ese juego PAL: usa el camino nativo); `60` **60,0** (el tope aplicado por el reloj); `120`, `180`, `240` y `unlimited` dieron todos **60,0 en régimen**: el hilo de ventana queda ocupado el 100 % del tiempo y la emulación espera por él, así que en esa PC el techo con ventana no es el tope (el hilo de ventana está saturado; la causa no se comprobó: ¿la presentación a 60 Hz?, ¿el límite de la GPU?). Por eso **los topes de 120, 180 y 240 no se pudieron verificar** (necesitan un monitor de más de 60 Hz); la lógica es la misma que la del tope de 60, que sí se midió exacto. Sin ventana (`PS2_THREADS=1`) `unlimited` pasa de 100 f/s: ese techo es solo de la ventana. La causa del techo de 60 con ventana (¿el refresco del monitor?) no se comprobó.

## Las cuatro combinaciones habituales

| Combinación | Para quién |
|---|---|
| `normal` + `native` | El juego tal cual, a su velocidad original. Es lo que pasa al abrirlo sin opciones. |
| `normal` + `unlimited` | Equipo moderno que sobra velocidad: medido más de 100 cuadros por segundo sin perder exactitud en una i7-7500U sin ventana (headless); en otros equipos puede variar. |
| `fast` + `native` | Pensado para PC modestas: el perfil rápido rindió +25 % en la i7-7500U, pero **no se probó en una PC modesta real** (2 núcleos, Intel HD 4000). |
| `fast` + `unlimited` | La máxima velocidad; pruebas de rendimiento. |

## Variables sueltas del perfil rápido (para pruebas)

`PS2_FAST_GFX=1` activa las cuatro piezas. Cada una se puede forzar aparte (`1` enciende, `0` apaga):
`PS2_FAST_LVL0` (solo el nivel 0 de mipmap), `PS2_FAST_NOWRAP` (sin modo de borde de textura),
`PS2_FAST_NEAREST` (`0` apagado, `1` texel bajo el punto, `2` primer tap) y `PS2_FAST_SKIP8X8` (no leer el rectángulo 8×8 de profundidad del sol).
Con alguna de ellas en `1` y sin `--mode fast`, el log dice `Modo: custom`: no es exacto.


## Opciones de imagen y sonido (F-0098)

Todas están **apagadas por defecto en `ps2run`**: sin ellas, el juego es idéntico a lo de siempre (450/450 capturas, mismos ciclos, mismo sonido bit a bit).

| Opción | Valores | Variable | Qué hace |
|---|---|---|---|
| `--widescreen` | (sin valor) | | Pantalla ancha 16:9 de verdad: se ve más arena a los lados y los modelos, el marcador y los menús conservan su proporción (F-0159). Hasta el 2026-12-10 solo estiraba la imagen. La pelea es la misma que en 4:3. |
| `--res-scale` | `1`, `2`, `3`, `4` | `PS2_SCALE` | Resolución interna: 1x es la de la PS2. Más alto da bordes más finos y cuesta mucha GPU. **En la GeForce 940MX de pruebas, 2x y 3x perdieron el dispositivo gráfico en la pelea de Hyoga (fotograma ~6380 y ~6840) y la imagen se quedó negra**: pensado para una GPU potente. |
| `--audio-hd` | (sin valor) | `PS2_AUDIO_HD=1` | Audio HD: lo que llega al altavoz se mezcla en `float32` con interpolación Catmull-Rom (en vez de la línea recta del chip) y un limitador suave en lugar del recorte de 16 bits. El chip de sonido de la consola (voces, envolventes, reverb, memoria de sonido, avisos al juego) no se toca: el juego ve lo mismo. **No es idéntico a la PS2.** |
| `--light-particles` | (sin valor) | `PS2_LIGHT_PARTICLES=1` | Partículas livianas: filtra parte del polvo y los escombros que dibuja el juego (menos relleno de pantalla). Mejora los f/s en placas de video viejas (F-0110: GeForce 940MX 31.1 a 34.4, Intel HD 620 12.5 a 14.0 en el pilar de Tauro). Solo para el dibujador viejo; con `native` se usa `--particles`. `efectos_ligeros = si`, en un `saintseiya.ini` de antes, vale como `particulas = menos`. |
| `--particles` (`saintseiya.exe`) | `auto`, `todas`, `menos`, `pocas` | `PS2_PARTICLES=auto`, `0`, `1` o `2` | Cuánto polvo, humo, escombros y resplandores se dibuja; `particulas` en `saintseiya.ini`, y en el launcher y el menú del teléfono. `menos` es la mitad de cada nube y `pocas`, una de cada cuatro, y las que quedan se ven más fuertes; las dos dejan afuera las más chicas que tres cuartos de píxel (o uno y cuarto) y, si lo que queda de una nube tapa más de tres cuartos de pantalla (o cuatro décimas), se parte otra vez a la mitad, hasta dos veces. Las sueltas (menos de ocho juntas) quedan todas. `auto`, de fábrica, dibuja todas con Vulkan, Direct3D 12, OpenGL 3.3 y ES 3, `menos` con OpenGL 2.1 y ES 2 y `pocas` con 1.1; en un teléfono con poca memoria, `menos`. |
| `--fps-counter` | (sin valor) | `PS2_FPS_COUNTER=1` | Contador de cuadros por segundo arriba a la izquierda de la ventana, una vez por segundo. Por lectura del código (no probado en pantalla), se esconde mientras el menú rápido (F1) o un aviso están abiertos. |

**El launcher** (v0.8) guarda en `saintseiya.ini` el contador de FPS (apagado por defecto; `contador_fps`), la resolución interna 1x-4x, 50/60 FPS y el audio HD; no tiene perfiles. Con el contador encendido la imagen no es idéntica en píxeles a la referencia.

## Gráficos mejorados: brillo, daño y sangre (`saintseiya.exe`, F-0261, F-0268)

Es parte del juego: no necesita ningún mod ni archivos aparte. Qué cuesta y en qué placas anda: [`NATIVE_NO_GS.md`](NATIVE_NO_GS.md). En el launcher, pestaña **Gráficos mejorados**, el selector **Aspecto** tiene dos posiciones:

- **PS2 fiel** (de fábrica): la imagen original. Apaga el brillo, el daño y la sangre, y el juego no recibe ninguna variable de este apartado.
- **Mejorado**: enciende el brillo (70 %), el daño (100 %) y la sangre (intensa). Después se puede cambiar cada parte por separado.

Para volver a la imagen original: **PS2 fiel** en el launcher, o `brillo_armaduras` y `danio_armaduras` en `no`: la sangre sola no se dibuja. Todo vale al volver a abrir el
juego, no a mitad de una pelea.

| Launcher | `saintseiya.ini` | Línea de órdenes | Qué hace |
|---|---|---|---|
| Brillo de las armaduras | `brillo_armaduras = si` | `--brillo on` | Reflejo metálico. Solo toca las armaduras: ni el marcador ni el escenario. |
| Intensidad del brillo | `brillo_intensidad = 0..100` | `--brillo 0..100` | Cuánto de ese reflejo se pone sobre el del juego; 0 lo apaga. |
| Daño de las armaduras | `danio_armaduras = si` | `--danio on` | Raspones desde la primera vida perdida; al 25, 60 y 90 % perdido, grietas, metal sin baño y pedazos que faltan. La marca de cada golpe fuerte, chispas, esquirlas y pedazos que se sueltan. |
| Intensidad del daño | `danio_intensidad = 0..100` | `--danio 0..100` | Cuánto se notan el desgaste, las grietas y las marcas; 0 lo apaga. |
| Colores del Big Bang Attack | `bba_colores = si` o `no` | | De fábrica, `si`. La luz de cada ataque lleva el color de quien lo hace y el blanco queda para el centro. Va con el brillo, y solo con `native`. Un mod los cambia con `config/bba_palettes.json` |
| Sangre: No / Sutil / Intensa | `sangre = 0`, `1` o `2` | `--sangre 0`, `1` o `2` | De fábrica, `2`. Heridas y gotas de sangre en los golpes fuertes, el Big Bang Attack y cuando la armadura está rota. Se ve con el brillo o el daño encendidos. Los valores de antes siguen valiendo: `no` es `0` y `si`, `2`. |

- **Brillo**: los destellos no titilan cuando la armadura se curva dentro de un píxel, las luces fuertes se doblan antes de llegar al blanco, los degradados no
  hacen escalones y el reflejo toma el color de la luz de la escena. No hay resplandor de pantalla completa: tocaría el marcador y el escenario.
- **Daño**: antes de la primera grieta el metal se opaca por zonas según la vida perdida, y cada escalón nuevo crece en medio segundo en lugar de aparecer
  de golpe. Las formas se calculan en el momento: no hay texturas nuevas ni archivos del juego en el repositorio.
- Necesitan Vulkan o Direct3D 12. Con OpenGL quedan apagados y el registro lo dice.
- La resolución interna del launcher vale también con ellos encendidos.
- Son solo dibujo: no cambian la pelea ni la memoria del juego.

## Texturas HD y vista nítida (F-0099)

| Opción | Variable | Qué hace |
|---|---|---|
| `--sharp-upscale` | `PS2_LOOK=sharp_edges` (`PS2_SHARP_UPSCALE` no la lee nadie) | Fuerza para la corrida la vista «Sharp + smooth edges» de la ventana (agranda con cúbica Catmull-Rom, afila bordes y suaviza escaleras). **Ya es la vista por defecto**; la opción solo sirve para fijarla por encima de `keys.ini`. F2 en el juego cambia de vista. |
| `--dump-textures <carpeta>` | `PS2_TEX_DUMP=<carpeta>` | Escribe cada textura la primera vez que se dibuja, como `<clave>.png` más `textures_index.tsv`. Seguro: no cambia la emulación. |
| `--load-textures <carpeta>` | `PS2_TEX_OVERRIDES=<carpeta>` | Carga los `.png` de esa carpeta **cuyo tamaño o fecha difieren de los del índice** (los que editaste), a 1x o agrandados 2x, 4x u 8x. `PS2_TEX_HOT_RELOAD=1` vuelve a mirar cada 120 cuadros. |

En el launcher: «Texturas personalizadas» (pestaña Audio y Mods) carga `mods/textures`. Volcar texturas y la nitidez de ventana quedan solo en `ps2run`.

**Pasos rápidos para mejorar texturas sin saber de 3D:**
1. Corre `ps2run ... --dump-textures textures`, juega las escenas que quieras mejorar y cierra. Aparecen los `.png` (en las pruebas, 564 en una partida de 9000 cuadros).
2. Pasa los `.png` que quieras mejorar por Upscayl o chaiNNer (escala 2x o 4x; se acepta 2x, 4x u 8x). **Conserva el nombre del archivo** (la clave de contenido) y el formato PNG RGBA. Se probó la carga a 2x con un agrandado propio; no se probó ninguna de esas dos herramientas.
3. Deja en la carpeta **solo los archivos que editaste** además del `textures_index.tsv`: cargar un `.png` sin cambios no siempre reproduce la imagen original (en una prueba, 11 archivos sin editar cambiaron 70 de 180 capturas).
4. Marca «Cargar texturas» (o `--load-textures textures`). Se pueden usar las dos casillas a la vez.

**Límites:** los nombres son las claves de contenido de este runtime; **no sirven los packs de PCSX2** (otros hashes). Las capturas de pantalla y las páginas de texto dinámico no se deben editar. Para música y voces propias ver «Voces y música propias» más abajo.

## Voces: francés o japonés (F-0105)

No es una opción de `ps2run`: la tiene el juego. Para quitar las voces en francés: `Options -> Sound -> Voice Selection -> Japanese`
(`French` es lo que vino por defecto en la prueba). Comprobado en la pantalla del propio juego corriendo en el port; no se comprobó si
queda guardado. **El disco original no trae doblaje oficial en español.** `--language` es el idioma de la consola y no tiene relación
demostrada con las voces.

## Voces y música propias: `--custom-audio` (F-0106)

| Opción | Variable | Qué hace |
|---|---|---|
| `--custom-audio <carpeta>` | `PS2_CUSTOM_AUDIO=<carpeta>` | Cada archivo `<id>.wav`, `<id>.ogg`, `<id>.flac` o `<id>.adx` de la carpeta reemplaza a la entrada `<id>` de `DATA/AFSDATA.AFS`. Apagada por defecto. |
| — | `PS2_AFS_LOG=<archivo>` | Anota el id de cada entrada que el juego lee del disco (una línea cada vez que cambia). Sirve para saber qué audio reemplazar. |

En el launcher: casilla «Audio propio»; la carpeta es `audio` junto a la memory card.

- Los id salen de `python tools/re/audio_map.py --iso <imagen>` (columna `id` de `build/audio_map.csv`). Los nombres de archivo del disco
  se repiten entre carpetas; el id no.
- `.wav`: PCM de 8, 16, 24 o 32 bits o flotante de 32. `.ogg`: Vorbis (no Opus); la preparación baja el decodificador `stb_vorbis`, y
  sin él solo sirven `.wav` y `.adx`. `.adx`: se usa tal cual y debe tener los mismos canales que el original.
- `.wav` y `.ogg` se convierten a ADX con los canales y la frecuencia del original (la conversión de frecuencia es lineal, sin filtro).
  ADX comprime con pérdida. En un `.adx` propio la frecuencia y el bucle son los del archivo.
- `.flac`: 8 a 24 bits, se trata igual que un `.wav`. Lo aceptan `ps2run --custom-audio` (F-0208), el ejecutable nativo
  (`saintseiya.exe`, con `PS2_CUSTOM_AUDIO` o la carpeta `mods/audio` junto a los datos) y la cascada de mods. En `ps2run` hay que usar
  la opción: con la variable sola, el `.flac` no se lee.
- Si dos archivos nombran el mismo id se usa uno (primero `.adx`, después `.wav`, después `.ogg`, después `.flac`) y se avisa; si ese falla, no se
  prueba con el otro.
- Puede ser más largo o más corto que el original. No comprobamos que las escenas esperen al final de una voz más larga: conviene
  respetar la duración original.
- Si el original está en bucle, un reemplazo `.wav` u `.ogg` se repite entero (no hay forma de marcar una introducción en `.wav`/`.ogg`). El juego repitió
  un bucle de 18 s y no uno de 4 s, así que lo que dure menos de 20 s se escribe varias veces seguidas.
- Los reemplazos se convierten al arrancar y quedan en memoria (unos 3,2 MB por minuto en estéreo a 48 kHz). Límites: 256 MB por
  archivo, 20 minutos por reemplazo (`.wav` y `.ogg`) y 1 GB entre todos.
- **Estados guardados** (`--save-state`, guardado rápido) y grabaciones: usalos con la misma configuración de audio propio con la que
  se crearon. El juego puede tener en memoria las posiciones del archivo reordenado; mezclar configuraciones no se probó.
- Con la opción apagada no cambia nada. Con ella encendida, el archivo de datos se le presenta al juego reordenado: **no cuenta como
  modo exacto**.
- Un archivo que no se puede usar se avisa en el registro (líneas `[audio-files]`) y suena el del disco.

## FPS suavizados: `--smooth-fps` (F-0100)

Sin esta opción, `--fps 60` (o más) **acelera el juego**: cada cuadro emulado es un VBlank. Medido con una pelea Hyoga contra Hyoga: la RAM completa del juego a los 6200 fotogramas es idéntica con `--fps native` y con `--fps 60`; solo cambia el tiempo de pared. Con `--fps 60` el sonido tuvo 97 cortes y 5,43 s de silencio.

| Opción | Variable | Qué hace |
|---|---|---|
| `--smooth-fps` | `PS2_SMOOTH_FPS=1` | En `ps2run` está apagada por defecto. Con `--fps 60`, `120`, `180`, `240` o `unlimited`: el juego, el sonido y los controles siguen al reloj de la consola (1x). La ventana muestra los cuadros que hace el juego. **No sube los cuadros por segundo en pantalla.** Con `native` o `50` no hace nada (lo avisa en el registro). Solo en ventana. |

- Con `--fps-counter`, el contador muestra las imágenes nuevas por segundo y, entre paréntesis, los fotogramas del juego. En partes de la pelea el juego cambia la imagen menos de 50 veces por segundo.
- `PS2_SMOOTH_LOG=1` escribe una línea por segundo con esas dos cifras.
- **QTE:** en el de resurrección de Atena (pelea Hyoga contra Hyoga), con entrada scriptada, el juego responde igual con y sin la opción (RAM idéntica). No mide la reacción de una persona. No se probaron otros QTE.
- **Bajones que esta opción no arregla** (pasan igual en nativo en la PC de pruebas, GeForce 940MX; mejora pendiente, ver el roadmap del README): pilar destruido 27–35 f/s (con cuadros de hasta ~80–100 ms), menú principal 35–42, selección de personaje 40–42, título 36–38.
- **No verificado:** topes de 120 Hz o más en pantalla (el monitor de pruebas es de 60 Hz) y la combinación con `--res-scale 2` o más.

## `PS2_DISC_RAM`: los archivos de los luchadores en memoria (`saintseiya.exe`, F-0236)

Variable de entorno, apagada por defecto. `1` = tope de 256 MB; un número mayor = ese tope en MB (hasta 1024). Guarda en RAM los archivos chicos
que el juego lee y, en 3V3, trae los de los seis luchadores en otro hilo apenas se conocen los equipos. En ONLINE la puede usar un lado solo.
`PS2_DISC_STATS=1` escribe una línea `[disco] tanda:` por cada grupo de lecturas; `2`, además, una por lectura del disco.
