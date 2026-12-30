# Saint Seiya Recomp en Android

El mismo juego que en Windows, compilado para teléfonos de 64 bits (arm64-v8a) con Android 10 o más nuevo y Vulkan. No es un emulador: el programa de la consola está traducido a C++ y corre como una
aplicación nativa.

No trae el juego. Hace falta tu imagen de la versión europea (`SLES-53201`), en `.iso` o `.bin`.

## Instalar

1. Copiá la imagen del juego al teléfono, a cualquier carpeta (por ejemplo, Descargas).
2. Abrí `SaintSeiya_Recomp_v1.1_Android_arm64.apk`. Android pide permiso para instalar aplicaciones de ese origen.
3. Al abrir el juego por primera vez, elegí la imagen. La aplicación la lee con el selector de archivos del sistema, sin permisos sobre el resto del teléfono, y copia lo que necesita (1,7 GB). La imagen
   original no se toca; después de instalar se puede borrar.

Las partidas, las opciones y los mods quedan en la carpeta de la aplicación. **Al desinstalarla se borran.**

## Jugar

- **Controles en la pantalla.** Aparecen al tocar. En el menú (el botón de arriba o el gesto de atrás), **Controles** permite mover cada botón, cambiarle el tamaño y la transparencia, o elegir un modelo.
- **Mando.** Con uno Bluetooth o USB conectado, los botones de la pantalla se esconden solos.
- **El menú pausa el juego**, salvo en una pelea ONLINE.

| Opción | Qué hace |
|---|---|
| Fluidez | `60 FPS` agrega imágenes entre las del juego, que dibuja 25 o 30. Suma unos 5 centésimos de segundo de demora. `Original` muestra solo las suyas. Con 60 pasos por segundo, y en ONLINE, va siempre `Original`: el teléfono no llega a las dos cosas. |
| Pasos por segundo | `50` es lo del disco europeo. Con `60` el juego va a la misma velocidad y contesta antes, sin imágenes agregadas. ONLINE va siempre a 60. |
| Proporción | 16:9 abre el escenario; 4:3 es la de la consola. |
| Gráficos mejorados | Brillo, daño en las armaduras y sangre. Apagados de fábrica: el teléfono trabaja y se calienta más. |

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

**Los mods que cambian texturas andan mal en el teléfono por ahora.** Se ven bien, pero el juego va mucho más lento: con uno que cambia el título, el menú bajó a entre 4 y 17 pasos por segundo. Si el juego se traba, apagalos en **Mods**. Los que cambian solo textos o ajustes de personajes no lo frenan. Queda para una próxima versión. En Windows no pasa.

## Qué se midió

Solo se probó en un Motorola Moto G32 (Snapdragon 680, Adreno 610, 4 GB). Los números están en las [notas de la v1.1](RELEASE_v1.1.md).

## Compilar

`tools/run/build-android.sh` arma el `.apk` sin Gradle: motor, juego y aplicación. Las herramientas que pide y sus variables están en el comienzo del archivo. Sin una llave propia (`--keystore` y `--password-file`) queda firmado con
una de prueba: Android no deja actualizar una aplicación con otra firma, hay que desinstalar la anterior.

`tools/android/adb_diag.py` instala, corre y mide en un teléfono conectado por USB (cuadros por segundo, memoria, temperatura, registro). Solo toca la carpeta de la aplicación.
