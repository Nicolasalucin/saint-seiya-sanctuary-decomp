# Saint Seiya: The Sanctuary Recomp v0.2.1

El juego se dibuja siempre sin imitar el chip de video de la consola, y se suman música a elección, armaduras que se rompen y más opciones para mods. **No trae el juego ni su música:** hace falta tu imagen de la versión europea (`SLES-53201`).

| Archivo | Para |
|---|---|
| `SaintSeiya_Recomp_v0.2.1_Windows_x64.zip` | Windows 10 u 11 de 64 bits, con un procesador con SSE4.1 (Intel desde 2008, AMD desde 2011) |
| `SaintSeiya_Recomp_v0.2.1_Android_arm64.apk` | Android 10 o más nuevo, 64 bits. Es el que va en casi todos los teléfonos |
| `SaintSeiya_Recomp_v0.2.1_Android_arm32.apk` | Android 5 a 9, o teléfonos que solo son de 32 bits, con NEON |

Es **más nueva** que la v1.1: la numeración volvió atrás para decir mejor en qué estado está el proyecto. La v0.2 no llegó a salir; todo lo suyo está acá.

## Qué trae

- **Un solo dibujador, `native`, de fábrica en todos lados.** Ya no hay nada que elegir. El anterior queda escondido, para comprobar que la imagen sea la correcta.
- **Prueba solo lo que tu placa tenga.** En Windows: Vulkan o Direct3D 12, y si no, OpenGL 3.3, 2.1 o 1.1. En Android: Vulkan, y si no, OpenGL ES 3, 2 o 1.1.
- **60 pasos por segundo, arreglado.** La ronda duraba 180 segundos en lugar de 150. En PC con Vulkan o Direct3D 12 vienen de fábrica 60; en Android y con OpenGL, 50. Se cambia con `frecuencia`. La velocidad del juego es la misma.
- **La ventana entra entera en pantallas chicas** (1280x720, 1366x768) y conserva el 16:9. Antes se abría siempre en 1280x720 y quedaba cortada abajo.
- **Si el equipo no llega, menos imágenes en lugar de cámara lenta.** El sonido sigue entero.
- **Teléfonos viejos.** Desde Android 5.0, con menos partículas en los que tienen poca memoria y un **modo juego** (Android 5 a 10) que libera memoria. Mientras está prendido, los avisos de otras aplicaciones pueden llegar tarde.
- **Música a elección** en la selección de escenario: una franja con el estilo del juego, que suena mientras elegís. Trae 16 temas de pelea de tu disco, más los que sumes con un mod. `bgm_show_all = 1` muestra el resto.
- **Armaduras que se rompen por etapas**, con raspones, grietas, pedazos que faltan, chispas y esquirlas. El daño pasa a la ropa y la piel y, en el último escalón, caen gotas de sangre. Se elige: `sangre = 0` (nada), `1` (sutil) o `2` (intensa, la que viene con «Mejorado»).
- **El daño cae durante la cinemática, golpe por golpe.** Cada ataque especial marca la armadura y salpica en el momento de cada golpe, y lo mismo queda al volver a la pelea. Las agujas de Milo atraviesan la armadura de lado a lado. Una revancha o un asalto nuevo empiezan limpios. En los ataques sin tabla propia la hora de cada golpe es aproximada.
- **Imágenes parejas en un equipo lento.** Con `fps_objetivo = auto`, si no llega a 60, la pelea pasa a 25 imágenes regulares por segundo en lugar de ir a los saltos, sin ir más lenta. Los menús y las cargas siguen hasta 50. También se puede fijar: `60`, `50` o `25`.
- **Ahorro para equipos viejos.** `ahorro = medio` arma la imagen a 3/4 y `maximo` a la mitad (con OpenGL), con menos partículas. De fábrica lo decide según la placa. Si la última pelea no fue fluida, el launcher o la aplicación del teléfono proponen el nivel que sigue; nada cambia sin que lo aceptes.
- **La resolución interna funciona** ([#2](https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp/issues/2)). En la v1.1, elegir 2x, 3x o 4x no cambiaba la imagen. Ahora, con 3x la escena se dibuja a 1536x1536 en lugar de 512x512, con Vulkan, Direct3D 12 y OpenGL 3.3.
- **Cada Big Bang Attack con el color de su personaje.** Se apaga con `bba_colores = no`.
- **Mods:** un `mod.json` o `mod.toml` de tres líneas, prioridad, partes de metal o con luz propia (`_m`, `_r`, `_e`), colores de la imagen, sombreadores que conocen la pelea y música propia ([guía](NATIVE_MODS_GUIDE.md)). Los de antes siguen andando.
- **ONLINE:** la música que elige el anfitrión suena en los dos lados. Viaja solo el nombre: si al otro le falta ese tema, le suena el del escenario.

Armaduras, sangre y colores se ven con el aspecto **Mejorado**, que pide Vulkan o Direct3D 12. Con OpenGL, Mejorado dibuja el daño y la sangre en una versión económica, sin el brillo ni los colores. De fábrica viene **PS2 fiel**.

## Qué se probó de verdad

| Equipo | Resultado |
|---|---|
| PC: Ryzen 5 6600U, Radeon integrada, Windows 11 | Vulkan y Direct3D 12, con tope de 120: 120 imágenes por segundo en la pelea, también con las dos armaduras en el último escalón, y unas 113 durante un Big Bang Attack. OpenGL 3.3, 2.1 y 1.1, **pidiéndole a esa placa que se comporte como una vieja**: la imagen está bien, pero no dice a qué velocidad va una placa vieja |
| Moto G32 (Android 13, 4 GB) | Mejorado, con tope de 60: 59,7 imágenes por segundo en la pelea, también con la armadura en el último escalón. Durante un Big Bang Attack, con los golpes y la sangre cayendo en la escena, de 56,5 a 58,1; en la Aguja Escarlata de Milo, de 57,2 a 57,6, y de 55,1 a 56,9 en los planos más cercanos. El sonido se corta 8 o 9 veces mientras carga, desde que se abre la aplicación; en ONLINE, de 12 a 17 |
| Galaxy J2 Prime (Android 6.0.1, 1,44 GB) | La pelea pasó de unos 20 pasos por segundo a 50, la velocidad normal, y se ven unas 24 imágenes por segundo de las 25 que hace el juego (21 en el momento más cargado), con la imagen armada a la mitad de tamaño. Con el teléfono caliente (34 °C) el procesador baja de velocidad y quedan unas 20; el juego sigue a velocidad normal. Usa OpenGL ES 3, lo que viene de fábrica; forzado a ES 2, casi lo mismo |
| ONLINE | Dos copias en una PC y una PC con el Moto G32 por Wi-Fi, como anfitrión y como invitado. Con opciones distintas en cada lado (Mejorado o PS2 fiel, sangre prendida o apagada, 25 o 60 imágenes, y una pista de música que al otro le falta): la partida, idéntica en los dos |

## Qué falta probar

- **Android 5.0 y un teléfono que tenga solo OpenGL ES 2:** el `.apk` de 32 bits los acepta (`minSdkVersion 21`), pero lo más viejo donde se probó es Android 6.0.1, con ES 2 forzado sobre una placa que soporta ES 3. Con ES 2 sin ninguna función opcional se ven puntos y rayas sueltas alrededor de los resplandores.
- **Diez de los 72 Big Bang Attacks, dentro de su cinemática:** el tercero de Shaka y los de Sho, Daichi y Ushio. El daño de los otros 62 se miró en la escena real.
- **Una PC vieja de verdad** y un procesador sin AVX2.
- **Placas NVIDIA e Intel**, y las Mali que no sean la del J2 Prime. También el Moto E20.
- **ONLINE entre dos casas**, por Internet.
- **Windows 7 y 8:** no se probaron. El programa usa funciones que Windows 7 no trae, así que ahí no se espera que abra.
- **macOS y iPhone (EXPERIMENTAL):** el código quedó preparado para dibujar con Metal y, apagado de fábrica, con MoltenVK. **Nunca se compiló ni se probó en un equipo de Apple** y no hay nada para descargar. MoltenVK, además, necesita cambios en la biblioteca gráfica que usamos ([detalle](APPLE_MOLTENVK.md)).

Si tenés uno de esos equipos, contanos cómo te fue en [Issues](https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp/issues), con el archivo `saves/saintseiya.log`.

## Problemas conocidos

- **Mejorado con Direct3D 12:** la primera vez, los programas de la placa tardan unos 37 segundos en estar listos. Se arman en segundo plano y mientras tanto se juega con uno general; con Vulkan es menos de un segundo.
- En la Aguja Escarlata hay un tirón de una décima de segundo en un cambio de plano. Es una carga del juego: está también sin sangre.
- Con una placa muy lenta, en el menú principal puede quedar una estela de la imagen anterior.
- Con OpenGL 2.1 y 1.1 se ven las 25 imágenes por segundo del juego; con 1.1, además, la imagen queda apenas más clara.
- Con OpenGL se ignoran, con un aviso, los mods de brillo, daño, sangre y `blit.wgsl`. Los de texturas, sonido y música andan.
- No se conoce el nombre de 8 de los 16 temas del disco: aparecen como «Tema 15», por ejemplo. Se cambian en `mods/bgm_titulos.json`.
- Siguen los de la [v1.1](RELEASE_v1.1.md#problemas-conocidos).

## Instalar

**Windows:** descomprimí el `.zip` en una carpeta nueva y abrí `launcher.exe`. Si venís de otra versión, copiá tus carpetas `assets/`, `saves/` y `mods/`. Si tu `saves/saintseiya.ini` dice `frecuencia = 50`, el juego sigue en 50.

**Android:** instalá el `.apk` encima de la versión anterior: conserva las partidas. Si es la primera vez, copiá antes la imagen del juego al teléfono; la aplicación la pide al abrirse. Más en [`ANDROID.md`](ANDROID.md).

**ONLINE:** los dos jugadores necesitan la v0.2.1. Con la v1.1 no conecta.

**La música no viene incluida**, ni la del juego ni la de otros juegos o series. Los temas del juego salen de tu disco. Los que sumes van en `mods/<tu mod>/bgm/` ([cómo](NATIVE_MODS_GUIDE.md#6-música-propia-bgm)): antes de compartirlos, fijate que la música sea tuya o que su licencia lo permita.
