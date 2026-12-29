# Reemplazar los gritos de combate (`SE_BATTLEVOICE`)

Un mod puede cambiar **una muestra suelta** de los bancos de gritos de combate (esfuerzos, golpes recibidos, ataques especiales que no
son Big Bang) con un `.flac`, `.ogg` o `.wav` propio. Sin esos archivos no cambia nada: el juego lee el banco del disco tal cual.

## Donde van los archivos

```
mods/<Mod>/SE/SE_BATTLEVOICE_05/12.ogg        muestra 12 del banco de Aldebaran
mods/<Mod>/SE/FR/SE_BATTLEVOICE_05/12.ogg     la misma, para el juego de voces frances
```

- La carpeta lleva el nombre del banco sin `.BIN`; el archivo, el **numero de muestra** desde 0 (valen ceros adelante: `03.wav`).
- Si estan las tres extensiones vale este orden: `.flac`, `.ogg`, `.wav`. Cualquier frecuencia y cantidad de canales: se pasa a mono y
  a la frecuencia propia de la muestra que reemplaza (ver abajo).
- Entre mods gana el de mayor prioridad, muestra por muestra. Un mod que trae el `.BIN` entero tapa las muestras de los mods de menos
  prioridad, y las de mas prioridad se ponen encima de ese `.BIN`.
- Los originales del juego no se tocan: el banco armado se guarda en `saves/cache/audio` y se rehace solo si cambia algun archivo.

### `SE/` o `SE/FR/`

El juego tiene dos juegos completos de bancos y elige con la palabra `0x4EE0CC`:

- `SE/` (japones): cuando las voces estan en japones, y **con el doblaje latino activo** (`voice_latino.inc` la pone en 0).
- `SE/FR/` (frances): cuando esa palabra vale 1. Es el caso de una tarjeta nueva, sin partida guardada.

Para que el grito suene siempre, el mod tiene que traer la muestra en las dos carpetas. `mods/Latino` hoy no trae ninguna de las dos.

## Muestra y sonido no son lo mismo

El banco es un contenedor `FJF` con dos partes: `seds` (62 sonidos: cada uno es un programa corto de notas) y `swdm` (las muestras, ADPCM
de PS2, mono). El combate pide `(banco << 16) | sonido` por el RPC `0x900` de `SSD.IRX` y el `seds` decide que muestra suena. El
archivo del mod se nombra por **muestra**. Regla general: el sonido `n` (1 a 28 y 30 a 35) toca la muestra `n - 1`; el 29 y los que
faltan estan vacios. Los sonidos 46 a 51 son el grupo aparte de 3 a 6 gritos por personaje, y algunos (el 48 en casi todos) tocan su
muestra en tres pistas a la vez: **los ataques especiales son los candidatos**. Que movimiento usa cada sonido no esta comprobado uno
por uno.

Columnas: `s21`, `s27`, `s28` y `s61` = muestras que tocan esos sonidos, que son los que mas rompen la regla (en el banco 03, ademas, los sonidos 30 a 35
tocan las muestras 30 a 35; en 02, 04, 07, 12, 14 y 16 cambia alguno entre el 30 y el 36). `46+` = muestras de los sonidos 46 a 51. `libre` = cuanto puede crecer el banco en total, en ms a 18000 Hz (ver abajo).

| banco | personaje | muestras | vacias | s21 | s27 | s28 | 46+ | s61 | libre `SE/` | muestras `FR/` | libre `FR/` |
|---|---|---|---|---|---|---|---|---|---|---|---|
| 00 | Seiya | 0–38 | — | 20 | 26 | 27 | 35–38 | 28 | 6377 ms | 39 | 8710 ms |
| 01 | Shiryu | 0–40 | — | 20 | 26 | 27 | 36–40 | 28 | 5959 ms | 41 | 8683 ms |
| 02 | Hyoga | 0–41 | — | 20 | 26 | 27 | 35–40 | 28 | 0 ms | 42 † | 5114 ms |
| 03 | Shun | 0–39 | — | 20+21 | 27 | 29 | 36–39 | 28 | 5865 ms | 40 | 7566 ms |
| 04 | Ikki | 0–39 | — | 20 | 26 | 27 | 35–38 | 28 | 1898 ms | 40 | 2234 ms |
| 05 | Aldebaran | 0–37 | — | 20 | 26 | 27 | 34–37 | 28 | 323 ms | 38 | 0 ms |
| 06 | ??? | 0–40 | 27, 28 | 20 | 26 | 39+40 | 35–38 | 21 | 189 ms | **40** † | 392 ms |
| 07 | Deathmask | 0–40 | — | 20 | 26 | 28 | 35–38 | 27 | 0 ms | **40** † | 3306 ms |
| 08 | Aioria | 0–40 | — | 20 | 26 | 27+28 | 35–39 | 40 | 1413 ms | **43** † | 685 ms |
| 09 | Shaka | 0–38 | — | 20 | 26 | 28 | 34–38 | 27 | 3154 ms | 39 | 5873 ms |
| 10 | Milo | 0–41 | 28 | 40+41 | 26 | 27 | 35–39 | 20 | 328 ms | **41** † | 0 ms |
| 11 | Shura | 0–39 | — | 20 | 26 | 28 | 35–39 | 27 | 2165 ms | 40 | 3325 ms |
| 12 | Camus | 0–39 | — | 20 | 26 | 28 | 35–38 | 27 | 6889 ms | 40 | 5559 ms |
| 13 | Afrodita | 0–41 | 28 | 40+41 | 26 | 27 | 35–39 | 20 | 283 ms | **41** † | 920 ms |
| 14 | Saga | 0–41 | 29 | 20 | 26 | 28 | 35–39 | 27 | 595 ms | **43** † | 741 ms |
| 15 | Mu | 0–38 | — | 20 | 26 | 27 | 35–38 | 28 | 5 ms | 39 | 1680 ms |
| 16 | Marin | 0–40 | 32 | 20 | 26 | 28 | 35–38 | 27 | 4858 ms | 41 | 6271 ms |
| 17 | Shaina | 0–38 | — | 20 | 26 | 27 | 35–38 | 28 | 6255 ms | 39 | 8518 ms |
| 18 | Dohko | 0–39 | — | 20 | 26 | 28 | 35–39 | 27 | 29 ms | 40 | 299 ms |
| 20 | Misty | 0–37 | — | 20 | 26 | 28 | 35–37 | 27 | 8582 ms | 38 | 9673 ms |
| 21 | Sho | 0–37 | — | 20 | 26 | 27 | 35–37 | 28 | 4140 ms | 38 | 6543 ms |
| 22 | Daichi | 0–37 | — | 20 | 26 | 28 | 35–37 | 27 | 12637 ms | 38 | 12211 ms |
| 23 | Ushio | 0–37 | — | 20 | 26 | 27 | 35–37 | 28 | 2663 ms | 38 | 6343 ms |

No hay banco 19 (Seiya de Sagitario). En `FR/`, negrita = otra cantidad de muestras; † = algun sonido usa otra muestra que en `SE/`.
Una muestra vacia no se puede reemplazar.

Para escuchar las originales y elegir: `tools/extract/se_bank_to_ogg.py` (o `tools/latino/swdm.py`).

## Frecuencia

Cada registro del `swdm` trae la suya: s16 en `+0x0A`, en 1/256 de semitono respecto de los 48000 Hz del SPU
(`Hz = 48000 * 2^(v / 3072)`). No es uniforme: en los 46 bancos (japones y frances) hay 1788 muestras de
18000 Hz, 27 de 15000, 10 de 10000, 2 de 17000 y 10 registros sin sonido. Por eso se lee muestra por muestra.

## Duracion y espacio

- **Mas corta que la original**: suena y termina; el resto de la nota queda en silencio.
- **Mas larga**: la nota del `seds` corta la voz a su duracion (192 tics por segundo), asi que se alarga la nota junto con la muestra.
- **Tope**: los bancos viven en los 2 MB de la RAM de sonido, que ya esta casi llena. Un banco no puede pasar del mas grande de su
  carpeta, ni el par gritos + golpes (`SE_BATTLE_NN`) del par mas grande. Por eso Hyoga (02) y Deathmask (07) en `SE/` no pueden crecer nada: ahi
  lo nuevo tiene que durar lo mismo o menos, o compensar acortando otra muestra del mismo banco.
- Si no entra todo, se ponen primero las muestras que menos crecen. Cada rechazada queda con la original y sale en el registro, con
  los milisegundos que sobran (`no entra en el banco: sobran N bytes (M ms)`).

## Como funciona

1. `src/mods/cascade.cpp` reconoce `SE_BATTLEVOICE_NN/<numero>.<ext>` y arma `Plan::banks` (banco de origen, tope y muestras).
   `ss_mods plan` los lista como `banco <clave> <muestra> <archivo>`.
2. `src/app/mods_host.cpp`, `convert(Plan::Bank)`: decodifica, remuestrea a la frecuencia de cada muestra y llama a `bank_replace` (`src/mods/swdm.cpp`), que codifica en
   ADPCM, reacomoda el `swdm` y corrige el `seds`.
3. El juego lee el banco armado en lugar del suyo. Desde ahi todo es el camino original (RPC, `SSD.IRX` o `PS2_NATIVE_IOP=ssd`,
   mezcla): mismo volumen, paneo, prioridad y eco.

Diferencia con `--custom-audio`: ese reemplaza pistas **ADX** por numero de AFS (musica, voces de historia, Big Bang). Los gritos no pasan
por ahi. En linea, los dos jugadores tienen que tener los mismos mods, como con cualquier otro archivo reemplazado.

### FLAC

`src/mods/flac.cpp` es un decodificador propio, sin bibliotecas: 8 a 24 bits, hasta 8 canales, con comprobacion de CRC. Vale para todo
lo que reemplaza sonido en un mod y queda registrado en el gancho `ps2::custom_audio::add_decoder`, asi que `--custom-audio` tambien lo acepta.

## Comprobado

- Los 46 bancos, leidos y vueltos a armar sin cambios, salen identicos byte a byte.
- Mod de prueba (tonos de 0,3 s, uno por muestra, alternando WAV, OGG y FLAC) en la pelea de Hyoga: 1837 muestras pedidas en 46 bancos, el
  juego lee el banco armado, se reconocen en la mezcla los tonos de las muestras 0, 1, 2, 3 y 5, y la pelea llega a 450/450.
- Sin el mod: mismos ciclos del EE que antes del cambio y misma imagen.
- La prueba de arriba no alcanzaba: `SSD.IRX` rechazaba el banco armado (`Function error : -3`) porque la suma de control de la
  cabecera quedaba vieja, y no sonaba ninguna muestra del banco cambiado. `build()` ahora la rehace (ver FORMATOS.md, SEDS / SWDM).
- Medicion 1:1 en la pelea de Hyoga (tonos de prueba menos la misma pelea con el banco en silencio; WAV de 44100, OGG de 22050 y FLAC de
  48000 sobre muestras de 18000 Hz): 45 tonos medidos, error de frecuencia de 0,03 % como maximo. El largo da con error de 0,1 % o menos en las que suenan
  una sola vez y enteras; en 7 el juego corta la voz o la repite encima, y ahi el largo medido no es el del archivo.
- Despues de probar un banco cambiado, buscar `[iop-tty] Ssd-IOP : Function error` en el log: tiene que dar 0 lineas.
- `ss_mods_test`: 67 comprobaciones.
