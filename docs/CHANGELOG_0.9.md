# Cambios de la v0.9

Cada mod se enciende y se apaga por separado.

## Incluido y verificado

**Mod de gráficos** (apagado de fábrica; launcher, pestaña **Mod de gráficos**, o `saves/saintseiya.ini`)

- **Brillo de las armaduras**, con intensidad de 0 a 100. En 63 cuadros de tres escenas, el peor pasó a blanco pleno el 0,23 % de la
  imagen al 100 y el 0,07 % al 60; la luminancia media cambió menos de un nivel. En los tres cuadros revisados píxel a píxel solo
  cambian las armaduras: ni el marcador, ni los subtítulos, ni el escenario.
- **Daño de las armaduras**: grietas que se acumulan, una marca propia para cada golpe fuerte y pedazos que se sueltan.
- **Sangre** en los ataques que hacen sangrar.
- Contra seis rivales (Shiryu, Ikki, Shura, Camus, Mu y Shaka): 66 cruces en un hilo y 132 corridas con hilos, sin marcas en los pies ni
  a más de 2,0 del casco. Las 13 escenas aprobadas antes, con Mu y Shaka desvaneciéndose, dieron 501 de 501 cuadros idénticos.
- Con los tres apagados, el juego dibuja igual que antes.

**Procesadores sin AVX2** (issue #1)

- La v0.8.1 se cerraba en ellos con el código `-1073741795` (instrucción ilegal), antes de la primera imagen y sin explicación. Ahora
  `saintseiya.exe` abre solo `saintseiya_sse41.exe`, el mismo juego compilado con SSE4.1. Si tampoco hay SSE4.1, lo dice y sale.
- El segundo programa dio las mismas 450 capturas de Hyoga y 450 de Shun que el principal, con los mismos ciclos.

**Intro**

- El video de apertura (`DATA/GX_JP.SFD`, 80 s) se reproduce entero dentro del juego, con el audio del disco y con el latino, sin que
  el sonido se separe de la imagen.

**Voces en latino** (mod aparte: el paquete público no lleva audio)

- Una voz que falta, está dañada o está vacía suena en **japonés**, a tiempo y sin silencios ni cierres. Se probó borrando y dañando
  archivos en una copia del mod.

## Parcial o con límite conocido

- **Voces en latino: 1344 de 3033 líneas (44,3 %).** Otras 1688 suenan en japonés y una es un silencio puesto a propósito. La historia
  está al 62,1 %, los gritos de combate al 15,7 %; el anunciador, el tutorial y el Patriarca siguen en japonés.
- **12 de los 56 archivos de texto en latino no se usan** porque ocupan más que el del disco que reemplazan: esas escenas muestran el
  texto en español del disco. Ya pasaba antes de esta versión; el registro los nombra (`[latino] ... mas grande que la entrada`).
- **La voz latina se elige en el juego** (Opciones → Sonido → Voz, con el mod activado) y vale desde el arranque siguiente. Mientras
  esté elegida, el mod se carga aunque no figure en `mods =`.
- **Con brillo, daño o sangre encendidos, la resolución interna queda en 1x**, aunque se elija 2x o más. El launcher lo avisa.
- **Marcas tapadas:** cuando dos huesos vecinos quedan muy juntos, la marca de uno puede tapar la del otro. En los 1000 cuadros que
  siguen al golpe pasó en el rival en **14 de los 66 cruces** y en el que ataca en 36.
- Los triángulos entre dos huesos no llevan grietas.
- Con el mod de gráficos, un destello de pantalla completa de la técnica de Saga sale algo más claro en `saintseiya.exe` que en
  `saintseiya_sse41.exe`: 2 de los 501 cuadros comparados. El segundo es el que coincide con el dibujo sin atajos.
- **No hay más videos para mejorar.** El disco trae uno solo, el de apertura; las escenas de la historia son 3D en tiempo real. La
  versión en alta de la apertura existe como video suelto y no está dentro del juego.
- Los micro-tirones al romperse los pilares siguen: pasar a la GPU los 39 microprogramas de VU1 estaba anunciado para esta versión y
  no se hizo.

## Pendiente de prueba manual

- **ONLINE en una red real entre dos PC.** Solo se probó con dos copias en la misma PC.
- **Una PC sin AVX2 y una placa que solo tenga OpenGL 1.1.** Lo primero se probó en una PC con AVX2, con todas las instrucciones AVX
  cambiadas por ilegales; lo segundo, en una placa moderna que también acepta OpenGL 1.1.
- **Intel HD 630.** Nada de esto se midió en esa placa. El kit para hacerlo es local: `b4n/kit_hd630/`.
- **Decidir sobre `b4n/propuesta_hd630.diff`**, que saltea antes el cálculo de las marcas que no llegan al píxel. No está aplicado.
