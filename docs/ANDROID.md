# Saint Seiya Recomp en Android

El mismo juego que en Windows, para teléfonos con Android 5 o más nuevo. No es un emulador: el programa de la consola está traducido a C++ y corre como una
aplicación nativa.

No trae el juego. Hace falta tu imagen de la versión europea (`SLES-53201`), en `.iso` o `.bin`.

| Archivo | Para |
|---|---|
| `SaintSeiya_Recomp_v0.2.1_Android_arm64.apk` | Teléfonos de 64 bits con Android 10 o más nuevo: casi todos |
| `SaintSeiya_Recomp_v0.2.1_Android_arm32.apk` | Los demás: Android 5 a 9, o de 32 bits. Pide un procesador ARM con NEON |

Con Vulkan anda todo. Sin Vulkan, la aplicación pasa sola a OpenGL ES 3, 2 o 1.1, en PS2 fiel.

Que se instale no quiere decir que se vea fluido: ver [Teléfonos viejos](#teléfonos-viejos).

## Instalar

1. Copiá la imagen del juego al teléfono, a cualquier carpeta (por ejemplo, Descargas).
2. Abrí el `.apk`. Android pide permiso para instalar aplicaciones de ese origen.
3. Al abrir el juego por primera vez, elegí la imagen. La aplicación la lee con el selector de archivos del sistema, sin permisos sobre el resto del teléfono, y copia lo que necesita (1,7 GB). La imagen
   original no se toca; después de instalar se puede borrar.

Las partidas, las opciones y los mods quedan en la carpeta de la aplicación. **Al desinstalarla se borran.**

## Jugar

- **Controles en la pantalla.** Aparecen al tocar. En el menú (el botón de arriba o el gesto de atrás), **Controles** permite mover cada botón, cambiarle el tamaño y la transparencia, o elegir un modelo.
- **Mando.** Con uno Bluetooth o USB conectado, los botones de la pantalla se esconden solos, y vuelven al desconectarlo. Probado con uno de Xbox por Bluetooth en un Galaxy J2 Prime.
- **El menú pausa el juego**, salvo en una pelea ONLINE.
- **La música de la pelea** se elige en la selección de escenario, con las flechas de la franja de abajo: un toque pasa una pista y dejar apretado, diez. Con un mando, `L1` y `R1` de a una, `L2` y `R2` de a diez. Se escucha en el momento. Mientras está la franja, `Select` y `Start` se esconden.

| Opción | Qué hace |
|---|---|
| Fluidez | `60 FPS` agrega imágenes entre las del juego, que dibuja 25 o 30. Suma unos 5 centésimos de segundo de demora. `Original` muestra solo las suyas. Con 60 pasos por segundo, y en ONLINE, va siempre `Original`: el teléfono no llega a las dos cosas. |
| FPS objetivo | `Automático`, de fábrica, busca 60 imágenes por segundo. Si durante unos 4 segundos se ven menos de 41, deja de agregar imágenes intermedias y, en la pelea, pasa a 25 parejas: una cada dos pasos del juego. Vuelve a 60 cuando sobra margen, o al empezar o terminar una pelea; si enseguida no alcanza otra vez, espera cada vez más antes de volver a probar. `25` lo deja fijo en la pelea y es lo que menos gasta. Los menús y las cargas nunca se frenan: van hasta 50. En un teléfono de 32 bits la pelea va siempre a 25, y las imágenes agregadas quedan para los menús. En todos los casos el juego va a la misma velocidad. |
| Pasos por segundo | `50` es lo del disco europeo. Con `60` el juego va a la misma velocidad y contesta antes, sin imágenes agregadas. ONLINE va siempre a 60. |
| Proporción | 16:9 abre el escenario; 4:3 es la de la consola. `Automática` es 16:9 en los menús y toda la pantalla en la pelea, hasta 21:9. En una pantalla casi cuadrada, como la de un plegable abierto, las tres quedan en 4:3 con franjas arriba y abajo. |
| Partículas | Polvo, humo, escombros y resplandores. `Menos` dibuja la mitad de cada nube y `Pocas`, una de cada cuatro; las dos dejan afuera las que casi no se ven y parten otra vez a la mitad, hasta dos veces, las nubes que tapan mucha pantalla. `Automática`, de fábrica, dibuja todas, salvo en un teléfono con 2 GB de RAM o menos, o que solo tenga OpenGL ES 2 o 1.1. |
| Ahorro | Para un teléfono viejo. `Medio` arma la imagen a 3/4 de tamaño y dibuja menos partículas; `Máximo`, a la mitad, con pocas partículas y 25 imágenes por segundo. Achicar la imagen vale solo sin Vulkan. `Automático`, de fábrica: nada con Vulkan, la mitad de tamaño en un teléfono de 32 bits o con ES 1.1, y `Medio` con OpenGL ES 2 en uno de 64. Si la última pelea no fue fluida, al abrir el juego la aplicación propone el nivel que sigue; si decís que no, no vuelve a preguntar por ese. Vale al volver a abrir el juego. |
| Gráficos mejorados | Brillo, daño en las armaduras y sangre. Apagados de fábrica: el teléfono trabaja y se calienta más. Piden Vulkan. |
| Si el teléfono no llega | `Saltear imágenes`, de fábrica: el juego sigue a su velocidad y se ven menos imágenes. `Todas` las muestra todas, aunque vaya en cámara lenta. Vale al volver a abrir el juego. |
| Modo juego | Solo en Android 5 a 10. Ver [Teléfonos viejos](#teléfonos-viejos). |

## Teléfonos viejos

- **Menos imágenes en lugar de cámara lenta.** Cuando el procesador no llega a dibujar todo, el juego saltea imágenes y sigue a su velocidad, con el sonido entero. En un Galaxy J2 Prime de 2016 (Android 6.0.1, 1,5 GB de RAM) la pelea va a 50 pasos por segundo,
  la velocidad justa, y se ven unas 24 imágenes por segundo de las 25 que hace el juego; en el momento más cargado, 21. El título y el menú principal, de 35 a 50; los menús con luchadores en 3D, unas 25. Antes de ese cambio la pelea iba a 20 pasos, o sea a menos de la mitad de la velocidad.
- **Modo juego.** En un teléfono con poca memoria, la aplicación pregunta la primera vez si lo usa. Cierra lo que otras aplicaciones dejaron andando en segundo plano (en el J2 Prime, mientras se juega quedan libres entre 568 y 608 MB en lugar de entre 494 y 511) y le da prioridad al juego. **Mientras jugás, los mensajes
  y los avisos de otras aplicaciones pueden no llegar o llegar tarde**, y se corta la música que estuviera sonando. Las llamadas entran igual. Al terminar vuelve todo solo; si alguna aplicación sigue sin avisar, hay que abrirla una vez. No sube las imágenes por segundo:
  evita que el sistema cierre el juego por falta de memoria.
- **Sin Vulkan** de fábrica se ve en PS2 fiel. Si se elige Mejorado, el daño y la sangre van en una versión económica (los mismos agujeros, cortes, grietas y gotas, sin relieve) y no hay brillo.

## ONLINE

Se juega entre teléfonos, entre PC, y entre un teléfono y una PC. Los dos tienen que usar la **misma versión** y la misma imagen del juego. La primera vez, el juego prepara un estado común; en un teléfono
tarda entre dos y cuatro minutos.

- **En la misma red:** `QUICK MATCH` en los dos.
- **Con un código** (por internet o en la misma casa): uno entra a `LOBBY` y manda el código (en el teléfono, confirmar sobre el código abre la lista de aplicaciones para compartirlo). El otro lo copia y entra a `JOIN`: el código copiado ya
  aparece escrito. Sirve copiar el mensaje entero.
- **Revancha:** al terminar la pelea los dos vuelven a la misma sala. Hay que confirmar otra vez (READY y START), y el anfitrión puede cambiar las reglas.
- **Reglas de la sala:** 1 contra 1 o equipos de 3, hasta 3 resurrecciones por jugador, límite de tiempo y retraso de los botones. Las elige el anfitrión.
- Con una VPN encendida, el código puede llevar la dirección de la VPN y no dejar entrar al otro.
- Si se corta la conexión, la pelea espera hasta 12 segundos y sigue sola. Lo mismo si salís a otra aplicación y volvés enseguida.

## Mods

**Mods → Agregar un mod** recibe un `.zip` o una carpeta con su `mod.json` (ver [`MODDING_PERSONAJES.md`](MODDING_PERSONAJES.md) y [`MODS_API_V091.md`](MODS_API_V091.md)). Son los mismos que en Windows. Se
encienden, se ordenan y se borran desde ahí.

Un paquete completo de 4.782 imágenes va a 50 pasos por segundo y sin cortes de sonido en el Moto G32.

## Qué se midió

Se probó en dos teléfonos:

- **Motorola Moto G32** (Snapdragon 680, Adreno 610, 4 GB, Android 13), con los dos `.apk`. Los números están en [`NATIVE_NO_GS.md`](NATIVE_NO_GS.md), sección 7. Con el `.apk` de 32 bits el
  procesador trabaja entre un 20 y un 35 % más que con el de 64.
- **Samsung Galaxy J2 Prime** (4 Cortex-A53 a 1,4 GHz, Mali-T720, 1,5 GB, Android 6.0.1), con el de 32 bits: los números de arriba.

El `.apk` de 32 bits acepta Android 5.0, pero el teléfono más viejo donde se probó es el J2 Prime, con 6.0.1.

## Compilar

`tools/run/build-android.sh` arma el `.apk` sin Gradle: motor, juego y aplicación. Con `ABI=armeabi-v7a` sale el de 32 bits. Las herramientas que pide y sus variables están en el comienzo del archivo. Sin una llave propia (`--keystore` y `--password-file`) queda firmado con
una de prueba: Android no deja actualizar una aplicación con otra firma, hay que desinstalar la anterior.

`tools/android/adb_diag.py` instala, corre y mide en un teléfono conectado por USB (cuadros por segundo, memoria, temperatura, registro). Solo toca la carpeta de la aplicación.
