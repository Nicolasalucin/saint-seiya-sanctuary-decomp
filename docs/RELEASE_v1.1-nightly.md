# Saint Seiya Recomp v1.1 Nightly (2026-12-29)

**Versión de prueba.** La estable y recomendada sigue siendo la [v1.0](https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp/releases/tag/v1.0). Bajá esta si querés probar lo nuevo y contar cómo te fue.

No trae el juego: hace falta tu imagen de la versión europea (`SLES-53201`), igual que en la v1.0.

## Qué cambia desde la v1.0

- **Mejorado a 60 FPS ya no baja a unos 40.** El juego confundía un cuadro tardío con falta de velocidad y bajaba el tope solo.
- **Mezcla en placa (experimental), apagada de fábrica.** Está en el launcher, pestaña **Gráficos mejorados**. Con Mejorado a 120 FPS, en una Radeon integrada (Ryzen 5 6600U), da 112,5
  imágenes por segundo; la v1.0 daba 75,5 y esta versión sin la opción, unas 90. Puede usar hasta 1,8 GB de memoria de video en peleas de dorados (1,3 sin la opción), y hay que reabrir el juego para que valga. No cambia nada en PS2 fiel ni a 60 FPS.
- **ONLINE aguanta cortes.** Si se corta la conexión, la pelea se detiene con un aviso y sigue sola cuando vuelve. A los 12 segundos termina y dice por qué, en español.
- **Pantalla ancha.** En 16:9, los adornos de piedra de la pantalla VS rodean los dos lados enteros, también antes de las peleas de la historia. El Seiya de las pantallas de carga queda en su esquina.

Los mods de la v1.0 siguen valiendo: para ellos el juego se presenta como `1.0`.

## Qué nos sirve que pruebes

1. **Mezcla en placa en otras placas** (NVIDIA, Intel, AMD dedicadas). Solo se midió en una Radeon integrada. Contanos la placa, los FPS y si ves algo roto.
2. **ONLINE entre dos PC de verdad.** Hasta ahora se probó con dos copias en la misma PC, con demora y pérdida simuladas. Los dos tienen que usar esta misma versión.
3. **Un procesador sin AVX2.** El paquete trae las dos variantes (`saintseiya.exe` y `saintseiya_sse41.exe`) y el juego abre solo la que corresponde. La segunda se validó en una PC con AVX2, no en una que no lo tenga.

Para reportar: [Issues](https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp/issues), con el archivo `saves/saintseiya.log`.

## Qué no cambia

El comportamiento de la partida es el de la v1.0. El sonido, los mandos y la memory card siguen corriendo en el intérprete del procesador de periféricos: la versión nativa (`PS2_NATIVE_IOP`) sigue apagada.

## Instalar

Descomprimí el `.zip` en una carpeta nueva y abrí `launcher.exe`. Si venís de la v1.0, copiá tus carpetas `assets/`, `saves/` y `mods/`; no hace falta la imagen otra vez. `SHA256SUMS.txt` trae la suma del `.zip`.
