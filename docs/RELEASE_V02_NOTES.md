# Saint Seiya: The Sanctuary Recomp v0.2 (borrador, sin publicar)

> No llegó a salir: la reemplaza la [v0.2.1](RELEASE_V021_NOTES.md), que trae todo esto y cambia algunas cosas (hay un solo dibujador, sin opción para elegirlo).

Para que el juego ande en más equipos, también viejos. **No trae el juego:** hace falta tu imagen de la versión europea (`SLES-53201`).

| Archivo | Para |
|---|---|
| `SaintSeiya_Recomp_v0.2_Windows_x64.zip` | Windows 10 u 11 de 64 bits |
| `SaintSeiya_Recomp_v0.2_Android_arm64.apk` | Android 10 o más nuevo, 64 bits. Es el que va en casi todos los teléfonos |
| `SaintSeiya_Recomp_v0.2_Android_arm32.apk` | Android 5 a 9, o teléfonos que solo son de 32 bits |

## Por qué se llama 0.2

Es **más nueva** que la v1.1. Los números 1.0 y 1.1 prometían un trabajo terminado y todavía no lo es: hay código de la consola sin traducir a mano, muchos equipos sin probar y partes del juego sin recorrer. Desde acá la numeración dice eso. Las versiones ya publicadas quedan como están.

- En Android se instala encima de la v1.1 y conserva las partidas.
- Para los mods sigue contando como `1.1`: los que piden `>=1.0` andan igual.

## Qué cambia

- **Dibujador nuevo, en prueba.** El clásico imita el chip de video de la consola; el nuevo dibuja el juego directamente con la placa y le pide mucho menos al equipo. Se elige en el launcher (**Video → Dibujador**) o en el menú del teléfono. De fábrica queda en **Auto**: el clásico donde anda, el nuevo donde el clásico no puede.
- **Placas viejas.** Con el dibujador nuevo el juego anda con Vulkan, Direct3D 12, OpenGL 3.3, 2.1 y hasta 1.1 en Windows, y con Vulkan u OpenGL ES 3, 2 y 1.1 en Android. En Auto prueba de la más nueva a la más vieja y se queda con la primera que abre.
- **Teléfonos sin Vulkan y de 32 bits.** Antes no se podía ni empezar.
- **Una placa lenta ya no pone el juego en cámara lenta.** Se ven menos imágenes, pero la pelea va a su velocidad y el sonido no se corta.
- **60 pasos por segundo, arreglado.** Con `frecuencia = 60` la ronda duraba 180 segundos en lugar de 150. Ahora dura lo mismo que a 50. En PC, el dibujador nuevo con Vulkan o Direct3D 12 usa 60 de fábrica; el resto queda en 50.
- **Los mods de texturas en el teléfono** ya no lo frenan con el dibujador nuevo: un paquete completo de 4.782 imágenes va a 50 pasos por segundo sin cortes.

## Con qué equipo, qué esperar

| Equipo | Qué usa | Qué se ve |
|---|---|---|
| PC con Vulkan o Direct3D 12 | Lo de siempre; el dibujador nuevo si se elige | Todo, también los gráficos mejorados |
| PC vieja con OpenGL 3.3 | El dibujador nuevo, solo | PS2 fiel, con imágenes intermedias |
| PC más vieja, con OpenGL 2.1 (desde 2006, más o menos) | El dibujador nuevo, solo | PS2 fiel, las 25 imágenes por segundo del juego; F8 agrega las intermedias |
| PC muy vieja, con OpenGL 1.1 a 1.4 | El dibujador nuevo, solo | PS2 fiel algo menos exacto, 25 imágenes por segundo |
| PC sin controlador de video | El OpenGL por procesador de Windows | Se puede jugar, con 6 a 8 imágenes por segundo. Conviene instalar el controlador |
| Teléfono de 64 bits con Vulkan | Lo de siempre; el dibujador nuevo si se elige | Todo |
| Teléfono sin Vulkan o de 32 bits | El dibujador nuevo, solo | PS2 fiel con OpenGL ES; con Vulkan, también los mejorados |

Los gráficos mejorados (brillo, daño y sangre) siguen pidiendo Vulkan o Direct3D 12. El programa pide Windows 10 y un procesador con SSE4.1 (Intel desde 2008, AMD desde 2011), o Android 5 (Android 10 el de 64 bits) y un procesador ARM con NEON.

## Qué se probó de verdad y qué no

- **En una PC** (Ryzen 5 6600U, Radeon integrada): Vulkan y Direct3D 12. OpenGL 3.3, 2.1 y 1.1 se probaron **pidiéndole a esa placa moderna que se comporte como una vieja**: dice que el programa no usa nada de más y que la imagen está bien, no a qué velocidad va una placa de 2006. El OpenGL por procesador de Windows sí es el real.
- **En un teléfono** (Moto G32, 4 GB): Vulkan y OpenGL ES 3, 2 y 1.1, con el `.apk` de 64 bits y con el de 32. En el de 32 bits la partida es exactamente la misma, pero el procesador trabaja entre un 20 y un 35 % más.
- **Falta probar:** una PC con una placa vieja de verdad, un procesador sin AVX2, un teléfono de gama baja como el Moto E20, y placas NVIDIA, Intel y Mali. Si tenés uno, contanos cómo te fue en [Issues](https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp/issues), con el archivo `saves/saintseiya.log`.

Cifras, imágenes comparadas y la tabla completa de compatibilidad: [`docs/NATIVE_NO_GS.md`](NATIVE_NO_GS.md).

## ONLINE

Anda también con el dibujador nuevo, siempre a 60 pasos por segundo. Dos copias en una misma PC jugaron 3.000 cuadros, con 30 ms de demora y 1 % de pérdida simulados, sin una sola diferencia entre las dos.

- **Los dos jugadores necesitan la v0.2.** Con la v1.1 no conecta, y lo dice.
- **Una PC y un teléfono** (Moto G32), por el mismo Wi-Fi, jugaron 3.000 cuadros con cada uno de anfitrión: idénticos en los dos lados y a 60 pasos por segundo.
- **Falta probar** la v0.2 entre dos casas, por Internet.

## Para después

- La rotura de las armaduras mejorada: no entra en esta versión.
- Los gráficos mejorados con OpenGL.
- Que el dibujador nuevo sea el de fábrica en todos los equipos.

## Problemas conocidos

- Con una placa muy lenta, en el menú principal puede quedar una estela de la imagen anterior.
- Con OpenGL 1.1 la imagen queda apenas más clara, y en un teléfono con OpenGL ES 1.1 el sol no brilla.
- El brillo del sol y de las antorchas puede aparecer una imagen tarde cuando algo los tapa.
- Con OpenGL, los mods de brillo, daño, sangre y `blit.wgsl` se ignoran con un aviso.
- Siguen los de la [v1.1](RELEASE_v1.1.md#problemas-conocidos).

## Instalar

**Windows:** descomprimí el `.zip` en una carpeta nueva y abrí `launcher.exe`. Si venís de otra versión, copiá tus carpetas `assets/`, `saves/` y `mods/`. Si tu `saves/saintseiya.ini` dice `frecuencia = 50`, el juego sigue en 50.

**Android:** instalá el `.apk` encima de la versión anterior. Si es la primera vez, copiá antes la imagen del juego al teléfono: la aplicación la pide al abrirse.
