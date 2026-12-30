# Saint Seiya: The Sanctuary Recomp v1.1 (2026-12-30)

Trae el juego a los teléfonos con Android y permite jugar ONLINE entre un teléfono y una PC. **No trae el juego:** hace falta tu imagen de la versión europea (`SLES-53201`).

| Archivo | Para |
|---|---|
| `SaintSeiya_Recomp_v1.1_Windows_x64.zip` | Windows 10 u 11 de 64 bits |
| `SaintSeiya_Recomp_v1.1_Android_arm64.apk` | Android 10 o más nuevo, 64 bits, con Vulkan |

## Qué cambia

- **Android.** El mismo programa que en Windows, no un emulador. Controles en la pantalla que se mueven y se agrandan, mandos Bluetooth y USB, 16:9, mods y tarjeta de memoria. Instalación y opciones: [`docs/ANDROID.md`](https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp/blob/v1.1/docs/ANDROID.md).
- **ONLINE entre un teléfono y una PC**, con cualquiera de los dos de anfitrión, en `1V1` o `3V3`, con o sin resurrecciones.
- **Revancha sin salir de la sala.** Al terminar la pelea, los dos vuelven a la misma sala sin mandar otro código. Se confirma con READY y START, y el anfitrión puede cambiar las reglas antes de empezar.
- **Entrar a una sala es más fácil.** Copiá el código, o el mensaje entero donde te lo mandaron, y entrá a **JOIN**: ya aparece escrito. En el teléfono, confirmar sobre el código lo comparte con la aplicación que elijas.
- **ONLINE a 60 pasos por segundo**, antes 50. La velocidad es la misma; los botones contestan antes. Fuera de ONLINE se puede elegir con `frecuencia = 60` en `saves/saintseiya.ini`.
- Todo lo de la nightly: Mejorado a 60 FPS sin caídas, mezcla en placa a 120 FPS (experimental, apagada de fábrica), ONLINE que aguanta cortes de hasta 12 segundos y pantalla VS completa en 16:9.

## Qué se arregló

- Dos PC con placas de video distintas podían terminar una pelea ONLINE en `PARTIDA DESINCRONIZADA`, por cómo cada placa redondea el destello del sol. Ahora lo decide el anfitrión.
- No se podía entrar a la sala de una PC conectada por cable y por Wi-Fi a la vez.
- Con los dos en la misma casa, entrar con el código podía dar `NO ROOM FOUND`. Ahora JOIN busca esa sala también en la red local.

## Qué se midió en Android

Un solo teléfono: Motorola Moto G32 (Snapdragon 680, Adreno 610, 4 GB).

| Pelea | Pasos por segundo | Imágenes por segundo | Tiempo entre imágenes (mediana / 95 % / 99 %) | Placa | Memoria |
|---|---|---|---|---|---|
| PS2 fiel, opciones de fábrica | 50,0 | 59,4 | 16,7 / 16,8 / 16,9 ms | 69 % | 395 MB |
| Gráficos mejorados (brillo, daño y sangre) | 50,0 | 59,4 | 16,7 / 16,8 / 16,9 ms | 75 % | 437 MB |
| PS2 fiel con 60 pasos por segundo, 9 minutos seguidos | 60,0 (mínimo 53) | 30 | 33,3 / 35,4 ms / - | - | 411 MB |

Con 60 pasos por segundo el teléfono muestra solo las imágenes del juego, sin agregar otras. Lo mismo en ONLINE, que usó entre 535 y 564 MB. En esas corridas la batería no pasó de 33 °C y Android no dio aviso de temperatura.

El menú principal va a 50 imágenes por segundo, con bajones a 42, y la selección de personajes, entre 33 y 47 pasos por segundo. Con los gráficos mejorados, después de unos minutos el teléfono baja la velocidad del
procesador: a 50 pasos por segundo aguanta, con algún corte de sonido; a 60 cae a unos 50.

## Problemas conocidos

- **Los mods que cambian texturas andan mal en el teléfono por ahora.** Se ven bien, pero el juego va mucho más lento: con uno que cambia el título, el menú bajó a entre 4 y 17 pasos por segundo. Si el juego se traba, apagalos en **Mods**. Los que cambian solo textos o ajustes de personajes no lo frenan. Queda para una próxima versión. En Windows no pasa.
- **ONLINE pide la v1.1 en los dos lados:** no conecta con la v1.0 ni con la nightly.
- La primera vez que se entra a ONLINE en un teléfono, preparar la partida tarda unos cuatro minutos.
- El sonido del teléfono puede cortarse al cargar una pantalla y, en peleas largas con los gráficos mejorados, alguna vez durante la pelea.
- Entre dos PC y por Internet, ONLINE no se probó. Con una VPN encendida, el código puede llevar una dirección que no deja entrar al otro.
- En otros teléfonos, sobre todo con otra placa de video (Mali, Xclipse), no se probó. Tampoco se probó con un mando de verdad conectado al teléfono.
- `saintseiya_sse41.exe` se validó en una PC con AVX2; falta un procesador que de verdad no lo tenga.
- Siguen los de la [v1.0](https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp/blob/v1.1/docs/RELEASE_v1.0.md#problemas-conocidos-known-issues).

## Instalar

**Windows:** descomprimí el `.zip` en una carpeta nueva y abrí `launcher.exe`. Si venís de otra versión, copiá tus carpetas `assets/`, `saves/` y `mods/`.

**Android:** copiá la imagen del juego al teléfono, instalá el `.apk` y elegí la imagen al abrirlo. Al desinstalar la aplicación se borran sus partidas.

`SHA256SUMS.txt` trae la suma de los dos archivos. Los mods de la v1.0 siguen valiendo, salvo los que pidan `<1.1`.
