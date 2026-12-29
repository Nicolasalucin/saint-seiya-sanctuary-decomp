# Las constantes que faltan en pelea

Leídas del ejecutable del disco (`SLES_532.01`) el 2026-12-27. Son 61 direcciones menos las cinco tablas de saltos, que están en `docs/v2/pelea_tablas_saltos.md`: quedan 56.
Las siete funciones que las leen ya están convertidas: sus valores tienen el nombre definitivo en `docs/re/DATOS.tsv`. Los usos salen de la traducción; lo que no se pudo confirmar lo dice.

De una lista o una tabla se anota el tamaño y para qué sirve, no el contenido.

## Decimales: 17

| Dirección | Valor | Función | Para qué |
|---|---|---|---|
| `0x46F710` | 40 | `27E360` | golpe que alcanza al resto del equipo (`combat_apply_area_hit_to_team_fighters_0027BA70`): primer decimal, `f12` |
| `0x46F718` | 40 | `27E360` | el mismo, con una de las variantes de la escena |
| `0x46F720` | 20 | `27E360` | segundo decimal, `f13`; el original le cambia el signo |
| `0x46F728` | 10 | `27E360` | el mismo, con la variante `variante_bba::reubica_escenario` |
| `0x46F730` | 1 | `27E360` | tercer decimal, `f14` |
| `0x46F738` | 1 | `27E360` | cuarto, `f15` |
| `0x46F740` | 0,4 | `27E360` | quinto, `f16` |
| `0x46F748` | 1,2 | `27E360` | sexto, `f17` |
| `0x46F7E0` | 1 | `27E360` | factor de la escena según el cosmo que tenía el atacante al empezar: con 0 |
| `0x46F7E8` | 1,15 | `27E360` | el mismo factor, con 200. En el medio, en proporción |
| `0x46F7F0` | 1 | `27D300` | factor según el cosmo que tenía el que se levanta (la víctima del Big Bang Attack) al empezar la escena: con 0. Es de él y no del rival: va a `fuerza_primero` |
| `0x46F7F8` | 1,66 | `27D300` | el mismo factor, con 200 de cosmo. En el medio, en proporción |
| `0x46FE50` | 1,33 | `27E360` | multiplica el daño que recibe la víctima (`fighter_take_direct_hit_002A51D0`) en una de las dos ramas |
| `0x46FE68` | 0,66 | `27E360` | escala del tiempo al empezar el cuadro lento |
| `0x46FE70` | 0,13 | `27E360` | escala del tiempo al terminarlo. Baja en línea recta |
| `0x470038` | 90 | `277400` | límite de `partida::espera_fin`, con un luchador caído |
| `0x470180` | 30 | `27D300` | duración de un fundido: el original usa 1/30 (`object_reset_rows_update_float_diffs_and_notify_00188CB0`) |

`0x46F7E0` a `0x46F7F8` se duplican si ese mismo luchador tiene el efecto de estado 9 (visto en `27D300`): en `0x46F7E0` y `0x46F7E8`, el atacante; en `0x46F7F0` y `0x46F7F8`, el que se levanta.

## Enteros: 5 de 16 bits y 2 de 32

| Dirección | Tipo | Valor | Función | Para qué |
|---|---|---|---|---|
| `0x46F880` | `u16` | 8 | `29E7C0` | ya es `dato::medidor_lleno_mezcla_reposo` |
| `0x46F890` | `u16` | 8 | `29E7C0` | ya es `dato::aterrizaje_mezcla_reposo` |
| `0x46FE78` | `u16` | 30 | `27E360` | cuadros que dura el cuadro lento de arriba |
| `0x480708` | `u16` | 8 | `27E360` | lo que se suma al registro de la víctima (`combat_stats_add_to_valid_total_003B5340`) |
| `0x480718` | `u16` | 10 | `27D300` | lo mismo, en la otra escena |
| `0x3DFED8` | `u32` | puntero a `0x468280` | `277400` | lista de textos de `hud::mensaje_tutorial` (+84) |
| `0x3DFEFC` | `u32` | puntero a `0x468430` | `277400` | la otra lista, según una condición |

## Relativas a `gp`: 21

`gp` vale `0x4F51F0`. Todas tienen valor en el disco. En 17 el original pasa la dirección y el valor lo lee quien la recibe.

| Dirección | `gp-` | Valor | Función | Quién la recibe |
|---|---|---|---|---|
| `0x4ED56C` | 31876 | 0 | `1D4490` | `scene_create_character_motion_data_001B6F00`, del atacante (`a1`) |
| `0x4ED570` | 31872 | 0 | `1D4490` | la misma (`a2`) |
| `0x4ED574` | 31868 | 1 | `1D4490` | la misma, del rival (`a1`) |
| `0x4ED578` | 31864 | 1 | `1D4490` | la misma, del rival (`a2`) |
| `0x4ED57C` | 31860 | 0,0 | `1D4490` | se lee ahí: valor de +180 de la escena cuando no lo da el archivo |
| `0x4ED600` | 31728 | 1000,0 | `1D9A50` | se lee ahí: `sprite_set_depth_0014C5F0` |
| `0x4ED950` | 30880 | 1 | `27C640`, `27E360` | `sprite_fade_start_with_repeat_0015A210` (`a2`) |
| `0x4ED95C` | 30868 | 1 | `27C640`, `27E360` | `combat_load_scene_coroutine_001D4490` (`t1`): la lee como el modo de la escena. Con 1 el rival puede contestar el Big Bang Attack; con 2 la duración sale del archivo |
| `0x4ED968` | 30856 | 7 | `27C640` | número de mensaje (`hud_tutorial_message_create_if_needed_001C7420`) |
| `0x4ED96C` | 30852 | 6 | `27C640` | lo mismo |
| `0x4ED970` | 30848 | 5 | `27C640` | lo mismo |
| `0x4ED974` | 30844 | 4 | `27C640` | lo mismo |
| `0x4ED98C` | 30820 | 1,0 | `27E360` | opacidad del atacante (método +212) |
| `0x4ED990` | 30816 | 1,0 | `27E360` | opacidad de la víctima (método +212) |
| `0x4ED994` | 30812 | 0,01 | `27E360` | `sprite_fade_start_with_repeat_0015A210` (`a1`), sin reubicar el escenario |
| `0x4ED998` | 30808 | 1,0 | `27E360` | la misma, cuando lo reubica |
| `0x4ED99C` | 30804 | 0,05 | `27E360` | la misma, en otro momento de la escena |
| `0x4ED9A4` | 30796 | 3 | `27C640` | se lee ahí: `escena_cinematica_combate::indice_entrada_forzado` |
| `0x4ED9A8` | 30792 | 0,01 | `27C640` | `sprite_fade_start_with_repeat_0015A210` (`a1`) |
| `0x4ED9B0` | 30784 | 0,0 | `27E360` | opacidad (método +212): lo hace invisible |
| `0x4ED9B8` | 30776 | 1,0 | `27C640`, `27E360` | se lee ahí: `set_float_at_12_0015F010` del velo |

## Listas y tablas: 7 con contenido en el disco

| Dirección | Función | Qué es |
|---|---|---|
| `0x3DFF20` | `1D50F0`, `1D4490` y `1D3940` | 29 punteros, uno por personaje (ids 0 a 28), a listas de 160 bytes que empiezan en `0x4686E0`. **Las tres la leen:** `1D50F0` toma la primera palabra de la lista, el archivo de las escenas del personaje (0: no tiene); `1D4490`, las voces: +12 la de cada tipo de escena (0 a 2) y +24 la de entrada; `1D3940`, otras palabras (+4, +8, desde +40). Después siguen otras tablas |
| `0x3E00D0` | `1D9A50` | siete `s16`, entre -3 y 3, uno por idioma. Los lee la propia `1D9A50`: los copia a la pila y suma el del idioma al archivo 2765 (`LoadingScreen::kLanguageTable`). Desde el 2026-12-28, `archivo_corrimiento_por_idioma` |
| `0x469A00` | `1D4490` | tabla de identificadores de archivo; la recibe `file_id_variant_00154200`. Grande: sin volcar |
| `0x46A2E0` | `1D9A50` | 29 `u16`: qué entrada del paquete va en cada lugar de `tabla_escenas` (0 a 28). Los lee la propia `1D9A50`, siete por vuelta y el último aparte (`LoadingScreen::kPictureIds`) |
| `0x46A320` | `1D9A50` | 20 `s16` y un -1 al final. Se recorre hasta el -1 |
| `0x4BFD60` | `1D9A50` | tabla virtual (`tarea_base::tabla_virtual_terciaria`, +56 de la tarea que crea). En +36 va `0x4BFD74` (`dato::tv_tarea_carga_archivos_4bfd74`) |
| `0x4BFD68` | `1D9A50` | tabla virtual (`tarea_base::tabla_virtual_secundaria`, +20 de la misma tarea) |

## Solo en la memoria: 4

En el disco valen 0. El contenido se arma al correr el juego, y no se puede leer de acá.

| Dirección | Función | Qué es |
|---|---|---|
| `0x408800`, `0x408810`, `0x408820` | `27C640`, `27E360` | filas 1 a 3 de `dato::matriz_identidad_cacheada` (`0x4087F0`). La primera vez que hacen falta las escriben `27C640` y `27E360` con `set_matrix_from_sixteen_floats_00322D30`, y prenden `gp_::bandera_matriz_estatica_iniciada` |
| `0x48CAA0` | `27C640` | luces por escenario; las arma `static_init_light_preset_table_b_004A6F90` al arrancar |

## Las del lote 4 de pelea

No estaban entre las 61. Aparecieron al convertir las acciones del luchador.

| Dirección | Tipo | Valor | Función | Para qué |
|---|---|---|---|---|
| `0x46F900`, `0x46F908` | `u16` | 4 y 4 | `297E70`, `297DE0` | cuadros que le quedan al movimiento de recuperarse cuando vuelve a quieto |
| `0x46F910`, `0x46F918` | decimal | 8 y 8 | `297E70`, `297DE0` | cuadros de mezcla con el reposo |
| `0x470058` | decimal | 2 | las diez entradas al tambaleo (`299BC0` a `29A680`) | cuadros invulnerable; 0 lo borra |
| `0x4EDA9C` (`gp-30548`) | decimal | π | `29F2E0` | el giro para mirar al revés que el rival; lo lee `mat4_pre_rotate_a_00137D00` |
| `0x4EDA98` (`gp-30552`) | decimal | 0 | `29F410` | lo que va en lugar de la altura al buscar al rival |
| `0x4EDAA0` (`gp-30544`) | decimal | 1 | `29E440` | la opacidad que se repone con cada acción nueva |
| `0x4EDAB0` a `0x4EDABC` (`gp-30528` a `gp-30516`) | `u16` | `0x103` a `0x106` | `29D630`, `29D580`, `29D4D0`, `29D420` | la acción de cada paso, para no empezarlo dos veces |

Las cinco primeras ya tienen nombre en `docs/re/DATOS.tsv`. Ahí se corrigió el tipo de `0x470018`: es un `u16` (24), no un decimal.

## Las del lote 5 de pelea

Tampoco estaban entre las 61.

| Dirección | Tipo | Valor | Función | Para qué |
|---|---|---|---|---|
| `0x4EDA84` (`gp-30572`) | decimal | 0 | `2A24B0` | altura que se le pone al nodo del luchador al medir hasta dónde llega el cuerpo |
| `0x4EDA88` (`gp-30568`) | decimal | 0 | `2A24B0` | lo mismo, a los tres huesos. Con las dos en 0, se mide visto desde arriba |

Las dos tienen nombre en `docs/re/DATOS.tsv` (`alcance_altura_propia` y `alcance_altura_hueso`). `2A24B0` lee además `escala_tiempo_efecto_10`, `_11` y `_15`, que ya lo tenían. Las otras ocho del lote no leen ninguna constante del disco.

## Las de las seis funciones grandes

Son 27 direcciones y 13 tablas virtuales. Todas están en el ejecutable y tienen nombre en `docs/re/DATOS.tsv`.

### `1D7190`, los elementos de la escena: 16, todas relativas a `gp`

| Dirección | `gp-` | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x4ED518`, `0x4ED528` | 31960, 31944 | `u32` | 1 y 1 | textura de los elementos 0 y 1 |
| `0x4ED51C`, `0x4ED52C` | 31956, 31940 | `u32` | 384 y 384 | su `x` |
| `0x4ED520`, `0x4ED530` | 31952, 31936 | `u32` | 0 y 0 | su `y` |
| `0x4ED524`, `0x4ED534` | 31948, 31932 | `u32` | 16776960 y 16776960 | su `z`. Los dos elementos son iguales |
| `0x4ED538` | 31928 | `u32` | 2 | textura de los que van centrados |
| `0x4ED53C` | 31924 | `u32` | 16776956 | `z` de los que van centrados |
| `0x4ED540` | 31920 | `u32` | 3 | textura de los elementos 6 y 7 |
| `0x4ED544` | 31916 | `u32` | 312 | `x` del elemento 7 |
| `0x4ED548` | 31912 | `u32` | 184 | `x` del elemento 6 |
| `0x4ED54C` | 31908 | `u32` | 48 | `y` de los dos |
| `0x4ED550` | 31904 | `u32` | 16776960 | `z` de los dos |

`0x4ED554` (`gp-31900`) es un decimal, 0,9: la opacidad del velo cuando tapa del todo. El prototipo lo tomaba por un tiempo.

### `283FA0`, las piezas que saltan: 3

| Dirección | `gp-` | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x4ED9BC` | 30772 | decimal | 0 | lo que va en lugar de la altura al empujar la pieza |
| `0x4ED9C0`, `0x4ED9C4` | 30768, 30764 | decimal | 0 y 1 | dos números al lado del giro en `x` y en `z`. La caída (`283900`) no los lee |

### `2A8C00`, `281ED0` y `27C070`: 8

| Dirección | Tipo | Valor | Función | Para qué |
|---|---|---|---|---|
| `0x408780` | `u32` por escenario | 26 valores y después 0 | `281ED0` | el archivo de flujo de cada escenario, parece la música. Está escrito en el disco: no se arma al arrancar |
| `0x470120`, `0x470128` | decimal | 50 y 400 | `281ED0` | los dos números de la cámara de pelea |
| `0x4ED9AC` (`gp-30788`) | `u32` | 1024 | `27C070` | el botón que saltea la charla |
| `0x46F270` | `u32` por escenario | solo valen las filas 16 a 25 | `27C070` | el texto de la charla de cada escenario |
| `0x4791A0` | `u32` por escenario | solo valen las filas 16 a 25 | `27C070` | su voz |
| `0x46F2E0` | pares de `u32` | 10 pares y 0, 0 | `27C070` | un archivo de voz y su otra versión. Ninguno es de una charla de la carrera |
| `0x479150` | cuatro decimales | 0 | `27C070` | el lugar de la ventana de texto. La usan también las del menú y la historia |

Las dos primeras tablas de la charla se indexan con el número de escenario (`combate::indice_archivo_guion`, +2242), no con un número de charla. Antes de la fila 16 hay datos de otras tablas.

### Tablas virtuales: 13

Todas empiezan con dos palabras en 0; los métodos van desde +8.

| Dirección | Nombre | Métodos |
|---|---|---|
| `0x4BF9E0` | `tv_luz_con_lugar` | `1D7130`, `329CD0` y `1D79B0` |
| `0x4CB3D8`, `0x4CB434`, `0x4CB47C`, `0x4CB49C`, `0x4CB52C` y `0x4CB55C` | `tabla_virtual_luchador_base_*` | las de la clase base del luchador. `2A8C00` las escribe y enseguida las cambia por las definitivas |
| `0x4CAFFC`, `0x4CB008` | miembros 2 y 3 de `tv_tarea_banco_sonido_tablas` | `283600`; `283610` y los que siguen |
| `0x4CAFF4` | miembro 4 | ninguno |
| `0x4CB07C`, `0x4CB088` | miembros 2 y 3 de `tv_tarea_banco_sonido` | `2835D0`; `2835E0` y los que siguen |
| `0x4CB074` | miembro 4 | ninguno |

Las tres últimas son las de la clase base: también se escriben y se pisan enseguida.

### La contradicción de `0x48A2C0`

Es un byte por escenario. En el disco vale **1 en los escenarios 0 a 15 y 26, y 0 en los 16 a 25 y 27 a 31**. 1 es pelea común y 0 la carrera entre casas, que es la que corre la charla de la fase 5 (`27C070`).
`STRUCTS.json` (`combate::sin_entrada`) y F-0152 estaban bien; `DATOS.tsv` lo decía al revés. Se corrigió y el dato pasó de `charla_previa_por_escenario` a `es_pelea_comun_por_escenario`.
El nombre viejo pudo salir de otra charla: con 1, `2791C0` carga `partida::tarea_charla`, que es probable que sea la de los dos luchadores antes de pelear.

## Las del lote 6 de pelea

| Dirección | Tipo | Valor | Función | Para qué |
|---|---|---|---|---|
| `0x48A2E0` | `i16[6]` por escenario | 27 filas (0 a 26) | `2A3200` | hasta dónde se puede estar: `x` mínimo y máximo, un -100 que esta función no lee, la altura a la que se lo da por caído (casi siempre 6), `z` mínimo y máximo |
| `0x4EDB60` (`gp-30352`) | `u16` | 0 | `2B0A90` | con qué empieza `luchador::codigo_vigente` |
| `0x4EDB64` (`gp-30348`) | `u16` | 0 | `2B0A90` | con qué empieza `luchador::codigo_pendiente` |

Los límites de `x` y `z` son -1000 y 1000 casi siempre: a los bordes de verdad los pone el choque con las paredes. Las excepciones son el escenario 22 (`x` desde -2000) y el 25 (`z` desde -1500).
`2A4E20` lee además `limites_vida_al_resucitar` (5, 40, 5 y 30) y `factor_vida_por_resurreccion` (0,9; 0,6; 0,4 y 0,2), que ya tenían nombre. Las otras siete no leen constantes del disco sin nombre.

## Las de las últimas tres funciones grandes (`1D50F0`, `279C50` y `278730`)

| Dirección | `gp-` | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x4ED568` | 31880 | `u32` | 0 | en qué lugar del paquete de las escenas está el archivo del personaje (`1D50F0`) |
| `0x4ED944` | 30892 | `u32` | 3 | el cartel del final de la partida (estado 11 de `278730`) si terminó en empate |
| `0x4ED948` | 30888 | `u32` | 2 | el mismo cartel en los demás casos |
| `0x4BF9F8` | no | tabla virtual | 0, 0 y un solo método, `1D3540` en +8 (el destructor) | los datos de una escena, que arma `1D50F0` |

La tabla de saltos de `279C50` (`0x46F220`) tiene 15 destinos, los estados 0 a 14. **Con un estado de 15 o más no queda sin hacer nada:** hace lo mismo que con 0, vuelve a crear el combate.

## Las del lote 7 de pelea

| Dirección | Función | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x46F430` | `2A6B00` | tres filas de 4 bytes: `u8` y, en +2, `u16` | 255 y 6; 128 y 10; 192 y 19 | la vibración del mando al quejarse de un golpe: fuerza y cuadros |
| `0x46F8E0` | `2B1D90` | decimal | 0 | cuánto le saca al tiempo tendido cada botón que se aprieta. **Con 0, apretar botones no levanta antes** |
| `0x4CB660` y `0x4CB678` | `2B0C50` | tablas virtuales | empiezan con 0 y 0 | las de lo que tiene todo participante de una pelea antes de ser un luchador: en +12 y en +76 |

De las que ya tenían nombre:

- `0x46F980`, el medidor inicial (`2B37B0`), 24 valores: 0 los personajes 0 a 4; 500 del 5 al 13; 750 el 14; 500 el 15; 250 el 16 y el 17; 500 el 18; 333 el 19; 250 el 20, y 0 del 21 al 23.
- `0x4700C8`, los umbrales del cosmo (`2B4580`): 0, 70, 140, 201 y 999. El cosmo no pasa de 200, así que con él solo se llega al nivel 3. Al 4 se llega con el medidor lleno.
- `0x470190` (`2B38A0`) es una tabla de saltos: por cuánto se multiplica lo que se suma al medidor en los escenarios 16 a 25. Los números están en el código: 0,24 (16 a 18), 0,21, 0,2, 0,15, 0,18, 0,2 y 0,15 (24 y 25).

## Las de las tres funciones y el lote 11

| Dirección | `gp-` | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x4ED94C` | 30884 | `u16` | `0x0C00` | la acción del luchador que camina por el recorrido de la entrada. El estado 5 de la partida (`277F60`) espera a que salga de ella |
| `0x4EDA3C` | 30644 | decimal | 1 | cuarta componente del punto de contacto cuando queda en la parte del cuerpo (`28CF10` y las demás de `fighter_contact_clean.cpp`) |
| `0x4EDA40` | 30640 | decimal | 1 | lo mismo cuando queda en el golpe |
| `0x4BB0E0` | no | tabla virtual | ver abajo | la de `colision_por_distancia`, la base de los objetos que se tocan |
| `0x4CB240` | no | tabla virtual | ver abajo | la de `objeto_golpe` en +336. Quien hereda de él pone después la suya |

Métodos de esas dos tablas (los dos primeros lugares son 0):

- `0x4BB0E0`: +8 `16AF10` (prepara), +12 `16AE70` (prueba por distancia), +16 `28CC40`, +20 `16A2D0`, +40 `16AFE0`. Más o menos desde +44 ya es otra tabla.
- `0x4CB240`: +8 `16AF10`, +12 `16AE70`, +16 `28CC30`, +20 `1FE8D0`, +24 `28DEE0` (el destructor), +28 a +60 funciones chicas entre `27B4F0` y `27B570`, +64 `28CA20` (la prueba de contacto). Ahí termina: `28F1E0`, que se había anotado en +80, es el método de la tabla que sigue, `0x4CB288`.

## Las del lote 8 de pelea

| Dirección | Función | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x470030` | `2B1F30` | `u16` | 16 | cuadros que hay que sostener el botón en la técnica 3 para que valga como un acierto en su ventana: más de este valor |
| `0x4EDBB0` (`gp-30272`) | `2B3860` | `u16[4]` | 0, 50, 100, 300 | el medidor que se regala al resucitar gratis, según las veces que ya resucitó |
| `0x46FA10` | `2B3750` | decimal[7] | 1; 1,16; 1,33; 1,5; 1,66; 1,83; 2 | por cuánto se multiplica el cosmo que se gana, según el nivel del medidor. Tenía el nombre `tabla_cosmo_sin_nombre` |
| `0x4CB5A8` | `2A8330` y `2A85D0` | tabla virtual | +8 `2A95B0`, +40 `2AFCD0` | la segunda de `luchador_peticiones`, para la base en +36 (va en +56) |
| `0x4CAF18` | `2A92D0` | tabla virtual | +8 `27B5E0`, +24 `27B680`, +40 `27B6E0` | la de las dos listas de lo que lleva encima un participante de la pelea |
| `0x4CAF08` | `2A92D0` | tabla virtual | +8 `27B580` | la de cada una de esas listas |

De las que ya tenían nombre:

- `0x46FA50` (`2B3710`), el daño que recibe la víctima por nivel de cosmo: 1; 0,95; 0,9; 0,85 y 0,8. `0x46FA30` (`2B3730`), el que hace el atacante: 1; 1,1; 1,25; 1,5 y 2.
- `0x46F9B0` (`2B3770`), por cuánto se multiplica el medidor que gana cada personaje, 24 valores: 1 del 0 al 4; 0,3 del 5 al 13; 0,15 el 14; 0,3 el 15; 0,66 el 16 y el 17; 0,3 el 18; 1 el 19; 0,66 el 20, y 0,5 del 21 al 23. Del 24 en adelante, 1.
- `0x46FEF0` (`2B3810`), 11 filas de 12 bytes, los tambaleos `0x300` a `0x30A`: el código de la reacción, la velocidad horizontal y la de subida.
- `0x470120` y `0x470128` (`2A85D0`), hasta qué distancia se oyen los sonidos de un luchador: 50 en una pelea común y 400 en la carrera.
- `0x512E80`, los botones de cada mando, no está en el disco: la llena `2AC4B0` en memoria (sus columnas, en las del lote 9).

## Las de los lotes 12 y 13

| Dirección | Función | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x4CB288` | `28F8A0` | tabla virtual | +8 `28F1E0` (los dos primeros lugares son 0) | la de los sucesos del movimiento (`tv_eventos_movimiento`), con un solo método. En `0x4CB298` ya empieza otra |
| `0x48E1F0` | `28D730` | 38 × 14 × 32 bytes | 0 en el disco | `cajas_golpe_por_personaje`: por personaje y parte del cuerpo, una esquina y el tamaño, de cuatro decimales cada uno. La llena `4AB5D0` al arrancar el juego |
| `0x46F3F0` | `28D450`, `28D570` y `28D730` | `u16[14]` | 4, 3, 5, 6, 8, 9, 11, 12, 15, 16, 0, 0, 0, 0 | `nodo_por_parte_golpe`: de qué nodo cuelga cada parte: cabeza, torso, brazo y antebrazo izquierdos, los derechos, muslo y pierna izquierdos, los derechos, y cuatro veces la raíz |
| `0x3DFFA0` | `28D450`, `28D570` y `28D730` | puntero a texto[24] | ver abajo | `nombres_nodo_esqueleto`: el nombre de cada nodo; el último es 0 |

Los 23 nombres, desde el 0: `h_ske_root`; `h_jnt_` con `waist`, `lbody`, `ubody`, `head`, `luarm`, `llarm`, `lhand`, `ruarm`, `rlarm`, `rhand`, `luleg`, `llleg`, `lfoot`, `ltoe`, `ruleg`, `rlleg`, `rfoot` y `rtoe`; `h_ik_l1`, `h_ik_l2`, `h_ik_r1` y `h_ik_r2`.

Corrección: cada parte del cuerpo ocupa **560 bytes** dentro del luchador, no 1.680. El comentario viejo de `28D450` tenía ese otro número.

## Las del lote 9 de pelea

| Dirección | Función | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x4EDB24` (`gp-30412`) | `2AA6B0` | decimal[6] | -45 y 45; -45 y -135; 45 y 135 grados, en radianes | `limites_cuarto_de_vuelta`: los límites de adelante, del lado negativo y del positivo. Lo que queda es atrás |
| `0x4EDB3C` (`gp-30388`) y `0x4EDB40` (`gp-30384`) | las cuatro de la cruz | decimal | 0 y 0 | z y x del punto desde el que se mide hacia dónde mira la cámara |
| `0x4EDB44` (`gp-30380`) | las cuatro de la cruz | decimal | 0 | la altura que se le pone a la dirección de la cámara para no contarla |
| `0x4EDB48` (`gp-30376`) y `0x4EDB4C` (`gp-30372`) | `2A9E10` | decimal | 1 y -1 | los topes del coseno antes de sacar el ángulo |
| `0x46FFF8` | `2AFA30` | decimal | 40 | `distancia_inicial_equipos`: a qué distancia empiezan los dos equipos en una pelea común |

De las que ya tenían nombre:

- `0x4B97A0` se llamaba `tv_sprites_escala_unitaria_en_100` y es la tabla virtual de un ángulo (`tv_angulo`): +8 `137F20` lo da y +12 `137E70` lo guarda, siempre entre -π y π. Las funciones que construyen esos objetos tenían un ángulo en +100.
- `0x48B360` (`vectores_por_escenario`, 28 bytes por fila): en los escenarios de pelea común, el centro (x, y, z en +0) y el giro de la línea donde empiezan los dos (decimal en +24); en los de la carrera, dónde empieza cada equipo (+0 y +6). Las filas 0 a 26 tienen datos.
- `0x512E80` (`tabla_mandos_luchador`, 24 bytes por mando): qué botones dan cada orden: +2 y +4 resucitar 1 y 2, +6 guardia, +8 técnica, +10 siguiente rival, +12 soltar rival, +14 embestida, y de +16 a +22 los cuatro botones que dan varias a la vez.

## Las del lote 7 de la auditoría

| Dirección | Función | Tipo | Valor | Para qué |
|---|---|---|---|---|
| `0x4ED9B4` (`gp-30780`) | `27BA70` | `u16` | 8 | `estado_sin_dano_onda`: el código de estado (`luchador +16816`) en el que la onda no le pega a un luchador. Leído del disco |

## Las del lote 23 de la auditoría

No trae constantes nuevas del disco. Trae los campos de tres objetos que no tenían nombre.

**`toma_camara_pelea`**, la toma que pide un guion (va en +784 del reparto):

| Campo | Tipo | Qué es |
|---|---|---|
| +0 | `u16` | la clase: 0 ninguna, 1 quieta entre dos puntos, 2 quieta mirando a un luchador |
| +52 | decimal | cuántos cuadros le quedan |

**`resultado_ronda_combate`**, el registro de la pelea:

| Campo | Tipo | Qué es |
|---|---|---|
| +0 | `u8` | si se anota (0: no se anota nada) |
| +48 y +52 | decimal | el tiempo cubierto y sin cubrir |
| +56 y +58 | `u16` | las embestidas hacia atrás y hacia adelante |
| +60 y +64 | decimal | el tiempo retrocediendo, y el resto |

**El reparto de los rivales de la carrera** (`combate +1988`, `RivalDirector` en el código). Se llamaba «efectos de los luchadores», y no tiene nada que ver con efectos:

| Campo | Tipo | Qué es |
|---|---|---|
| +0 | `u16` | cuántos atacan a la vez |
| +2 | `u16` | cuántos rivales hay en pie |
| +16 | 16 lugares de 48 bytes | uno por rival: +0 su control (puntero), +16 dónde está, +32 la distancia al jugador al cuadrado (decimal) y +36 si ya tiene nivel (`u8`) |
| +784 | `toma_camara_pelea` | la toma que pidió el guion |
| +848 | tabla virtual | `0x4CAFC8` (`tv_reparto_rivales`, antes `tv_tablas_de_efectos`): un solo método, +8 `282FD0` |

## Las del lote 10 de pelea

Siete tablas virtuales. Cinco no tenían nombre.

| Dirección | Función | Métodos | De qué |
|---|---|---|---|
| `0x4CB218` (`tv_luchador_compuesto_base_virtual`) | `28DA90` y `28AA80` | +8 `28E450`, +12 `28E440`, +16 `139370`, +20 `139380`, +24 `28E430`, +28 `28E420` | la base virtual del modelo de un luchador |
| `0x4C1B20` (`tv_destructor_de_tablas_base_virtual`) | `28AA80` | +8 `1FBD30`, +12 `1FBD20`, +16 `139370`, +20 `139380`, +24 `1FBD10`, +28 `1FBD00` | la misma base, en el modelo de cualquier personaje |
| `0x4CB2B0` (`tv_gestor_efectos`) | `290360` | ninguno en sus primeras palabras | el gestor de efectos (`combate::gestor_efectos`), en +56 |
| `0x4CB2B8` (`tv_gestor_efectos_en_20`) | `290360` | +8 `292080` | lo mismo, en +20 |
| `0x4CB2C4` (`tv_tarea_con_modelos`) | `290360` | ya tenía nombre | lo mismo, en +36 |
| `0x4CB300` (`tv_gestor_efectos_en_72`) | `290360` | +8 `2920A0`, +12 `13F6E0`, +16 `13F770`, +20 `13F4B0`, +24 `1847F0`, +28 `184480` | lo mismo, en +72 |
| `0x4B99F0` (`tv_objeto_base_desmontable`) | `28AA80` | ya tenía nombre | la que queda en la base virtual justo antes de soltarla |

Otros campos y tablas que se leen en el lote:

- La tabla de contactos (`camara_pelea::tabla_efectos`): 202 punteros, diez para los cuadrados y 192 para los demás, y en +808 cuántos hay (`u16`). Cada `objeto_golpe` guarda su lugar en +494 (`u16`).
- `objeto_golpe +498` y `+500` (`u16`): la reacción que provoca, parado y en el aire. `+450` (`u8`): lo enciende `28DBD0`.
- Las formas de un golpe (método +16 de su tabla virtual): 0 esfera, 1 la que barre desde el cuadro anterior y 2 cuadrado. El método +20 da la parte con la que se lo puede tocar.
- La pista de sucesos (`estado_luchador::eventos_linea_tiempo`): +0 las listas del personaje, +4 el luchador, +8 la primera clave, +12 la que viene y +16 el reloj. Cada clave ocupa 24 bytes: cuadro, tipo (1 paso, 2 sonido común, 3 sonido propio, 4 comando de guion y 5 voz del rival) y cinco decimales.
- El gestor de efectos: +528 (`u16`) qué juego cargó (0xFFFF, ninguno), y +532, que se pone en 0 y no se sabe quién lo lee.

## Las de los lotes 8 y 9 de la auditoría

Ningún dato nuevo del disco. Lo que se lee del combate y de las piezas:

| Campo | Tipo | Qué es |
|---|---|---|
| `combate +2229` | `u8` | prohíbe el medidor lleno. `278B00` lo pone en 1 al armar el tutorial y la carrera; en una pelea común queda en 0 |
| `configuracion_partida +2` (`clase_control`, antes `presente`) | `u16` | quién maneja a ese participante: 1 la máquina, 2 un control que ya viene dado, cualquier otro un jugador |
| `configuracion_partida +4` y `+10` | puntero y `u16` | el control ya dado, y el mando del jugador |

**Tres structs que son el mismo registro.** `efecto_piezas_rotas`, `escenario_rotura_piezas` y `pieza_escenario_inicial` (en `docs/re/STRUCTS.json`) describen las piezas rompibles del escenario desde tres funciones distintas. Hoy no se juntan: hay que comparar campo por campo, y unirlos cambia nombres en `stage`, que todavía no pasó a C++ común.

## Las del lote 11 de pelea

Once datos nuevos en `DATOS.tsv`, y uno corregido (`umbrales_rango_puntaje`: son cinco escalones, no seis).

**La pelea de demostración** (`0x407190`, `peleas_demostracion`), filas de tres `u16`:

| Fila | Escenario | Primer equipo | Segundo equipo | Cuándo entra en el sorteo |
|---|---|---|---|---|
| 0 a 3 | 1, 2, 6, 13 | 0, 3, 2, 1 | 5, 6, 12, 7 | siempre |
| 4 a 9 | 4, 5, 7, 9, 10, 11 | 0, 4, 2, 1, 2, 3 | 8, 9, 10, 11, 12, 13 | con algo de progreso guardado (`contador_byte_progreso_guardado`) |
| 10 | 14 | 0 | 1 | con el bit 1 de `banderas_progreso_guardadas` |

La fila que salió la vez pasada queda en `0x4EE228` (`gp-28616`) y no se repite.

**La nota de estilo** (`3B4C50`), cada una con cinco escalones:

| Dirección | Escalones | De qué |
|---|---|---|
| `0x4807F8` (`puntaje_medidor_final`) | 1000, 900, 700, 500, 300 | el medidor que quedó |
| `0x480808` (`puntaje_cosmo_ganado`) | 2000, 1500, 1000, 500, 100 | el cosmo ganado |
| `0x480820` (`puntaje_tiempo_en_guardia`) | 0,05 a 0,5 | el tiempo cubierto. Se calcula y no se suma |
| `0x480840` (`puntaje_impulsos_atras`) | 0,05 a 0,5 | los impulsos hacia atrás. Vale doble |
| `0x480860` (`puntaje_retroceso`) | 0,05 a 0,5 | el tiempo retrocediendo |
| `0x480878` (`umbrales_rango_puntaje`) | 5, 11, 17, 23, 29 | la suma, y con eso la nota |

**Relativas a `gp`:** `0x4ED954` (`velo_margen`, 16), `0x4ED9A0` (`velo_transparente`, 0) y `0x4EDE90` (`estado_que_hace_esperar`, 3: atacando).

**Tabla virtual `0x4CE280`** (`tv_pelea_demostracion`): +16 `352F00`, +28 `352F10`, +32 `137960`, +36 `137970`, +40 `137980`, +44 `352830` (la destruye), +48 `352810`, +52 `352820`, +56 `136690`, +60 `136700`, +64 `136780`, +68 `352DB0` (su cuadro), +72 `136670` y +76 `136680`. La de la lista de técnicas de la pausa es `0x4D0AD0`, que ya tenía nombre (`tv_objeto_luchador_activo`): +68 es `3B2BF0`.

Otros campos:

- El reparto de los rivales (`combate +1988`): +4 (`u16`), cuántos de los rivales en pie son de la clase más difícil.
- El combate: +140, 32 punteros, el efecto de entrada de cada lugar. `efecto_creado_primero` y `_segundo` (+268 y +272) son las dos marcas de la carrera: los efectos 38 y 44 del juego que cargó el gestor. El de entrada es el 15.
- La tarea de la demostración: +60 (`u16`) el paso, +64 (`u16`) cómo se elige la pelea, +68 la partida, +72 (decimal) un reloj que baja y que ahí nadie mira, y +76 (`u8`) si apretaron Start.
- La lista de técnicas: +68 (`u8`) dice que la ventana es de otro, y entonces no la suelta.

## Las de las últimas funciones limpias de la auditoría

Cuatro nombres nuevos en `DATOS.tsv`:

| Dirección | Nombre | Función | Qué es |
|---|---|---|---|
| `0x3E00D0` | `archivo_corrimiento_por_idioma` | `1DABA0` y `1D9A50` | siete `s16`: 0, 3, 2, -1, -3, -2, 1. Lo que se suma al número de un archivo comprimido en cada idioma |
| `0x46A170` | `bba_variantes_por_personaje_salto` | `1D8620` | 24 direcciones de código. Los destinos, en `pelea_tablas_saltos.md` |
| `0x46A1E0` | `archivos_comprimidos_por_personaje` | `1DABA0` | **24 filas** de dos `u32`, una por personaje de base: 2427, 2434... hasta 2756, de siete en siete. Con los corrimientos de arriba, cada número es el del medio de sus siete archivos |
| `0x4ED5D8` (`gp-31768`) | `escena_animacion_comienzo` | `1D1880` | un decimal: **0**. Se pasa por dirección a `scene_cast_update_animation_entries_001B7E60` |

`0x4CD218` no necesita nombre: cae dentro de `tv_objeto_con_sprites` (`0x4CD210`), en +8, su primer método. Los demás: +8 `1D3620` (lo destruye), +24 `331040`, +28 `1D4100`, +32 `331010`, +36 `330FE0` y +40 `330FB0`.

**Dos structs que son el mismo objeto.** `escenario_elementos` y `cargador_escenario` (en `docs/re/STRUCTS.json`) comparten +308, +312, +332 y +336: dos cuentas y sus dos tablas. El primero sale solo de `2AEE90`. Hoy no se juntan: unirlos cambia nombres en `stage`, que todavía no pasó a C++ común.

| Desplazamiento | `escenario_elementos` | `cargador_escenario` |
|---|---|---|
| +308 | `cuenta_elementos` | `cantidad_grupo_1` |
| +312 | `tabla_nodos` | `registros_grupo_1` |
| +332 | `cuenta_entradas_con_nombre` | `cantidad_grupo_matrices` |
| +336 | `tabla_entradas_con_nombre` | `registros_grupo_matrices` |

## Las del lote 12 de pelea

Dos tablas virtuales nuevas en `DATOS.tsv`, las de un equipo:

- `0x4CB0F0` (`tv_equipo`, en +12): +8 `276660` lo destruye, +12 `13F6E0`, +16 `13F770` y +20 `13F4B0` lo descuelga.
- `0x4CB108` (`tv_equipo_en_56`, en +56): +8 `28AA10`, +12 `28A430` carga los modelos, +16 `28A3A0` los suelta y +20 `28A300` pregunta si ya están.

**La del luchador** (`0x4CB3C0`), lo que el equipo le pide a cada uno: +48 si ya se cargó, +52 entra a la pelea, +76 se mueve, +80 `28A2F0` anota dónde está, +84 se actualiza, +88 el golpe cercano, +92 si todavía cuenta (vivo o recién caído) y +96 si está vivo.

**Un equipo** (132 bytes; hay dos, desde `combate +276`):

| Campo | Tipo | Qué es |
|---|---|---|
| +0, +4 y +8 | punteros | de qué cuelga, el que le sigue y el primero de los suyos |
| +16 a +40 | | su tiempo propio, como el de un luchador |
| +44 | lista | hasta 1.024 listas de mensajes de salida, una por luchador |
| +60 | `u16` | 0 o 1 |
| +64 | 16 punteros | sus luchadores |
| +128 | `u16` | el lugar del que pelea; 65535, nadie |

**Un mensaje** entre luchadores (36 bytes): +0 clase (65535, libre), +2 un segundo número, +4 el lugar del destinatario, +6 dieciséis bytes de datos, +24 un decimal, +28 cuándo vence y +32 cuándo se envió. Cada luchador lleva dos listas: +44 los que recibió y +60 los que mandó.

**El guion de la carrera** (`guion_eventos_combate`): de su archivo, +16 cuántas instrucciones trae y +28 la primera. De una instrucción, +0 la clase (9 espera al grupo, 11 termina) y +2 cuánto ocupa.

## Las de la escena de un Big Bang Attack (`281080`)

Las dos salen del ejecutable.

| Dirección | Nombre | Tipo | Valor | Qué es |
|---|---|---|---|---|
| `0x4ED984` (`gp-30828`) | `escena_accion_primera` | `u16` | **2048** (`0x800`) | `accion_luchador::big_bang_attack` |
| `0x4ED988` (`gp-30824`) | `escena_accion_segunda` | `u16` | **512** (`0x200`) | `accion_luchador::ataque`. El agarre es su variante 5 |

La segunda **no** es otra acción de Big Bang Attack, como se creía: es la de un ataque común. `281080` abre la escena si quien conectó sigue en una de las dos.

## Las del lote 13 de pelea

Tres tablas virtuales nuevas en `DATOS.tsv`. Cada una es la primera de cuatro que van seguidas: la de +56, y a 8, 20 y 80 bytes las de los otros tres lugares del objeto.

| Dirección | Nombre | De qué clase |
|---|---|---|
| `0x4CAF50` | `tv_combate_en_56` | el combate. Sus otros lugares son +20, +36 y +76 |
| `0x4CB5C0` | `tv_escenario_de_pelea` | el escenario entero, con piezas rompibles. Los otros, +20, +36 y +208 |
| `0x4CD170` | `tv_escenario_con_grupos` | la clase de la que sale; la de más abajo es `tv_tarea_con_archivo` (`0x4BAC50`) |

**La niebla de cada escenario** está en `tabla_parametros_camara` (`0x48B660`), 16 bytes por escenario. `282760` se la pone a las dos cámaras.

| Bytes | Tipo | Qué es | Escenario 0 | Escenario 1 | Escenario 2 |
|---|---|---|---|---|---|
| +0 y +4 | 2 decimales | desde dónde y hasta dónde | 260 y 100000 | 130 y 100000 | 100 y 7560 |
| +8 | 4 bytes | color y alfa | 48, 66, 87, 128 | 165, 185, 190, 128 | 0, 20, 20, 128 |
| +12 y +13 | 2 bytes | cuánto tapa en cada punta | 128 y 255 | 0 y 255 | 0 y 255 |

**Lo que cuelga del combate**, y con qué método de su tabla virtual se destruye (`282B40`):

| Campo de `combate` | Qué es | Tabla | Método |
|---|---|---|---|
| +112 y +124 | las dos cámaras | +176 | +8 |
| +116 y +120 | las dos vistas de la cámara | +144 | +8 |
| +128 | el velo de la pantalla | +12 | +8 |
| +132 | el velo de atrás | +80 | +8 |
| +136 | el banco de sonidos | +68 | +8 |
| +1152 | dos texturas de 256 x 256 | +12 | +8 |
| +1156, +1160 y +1976 | el HUD, el escenario y el gestor de efectos | +56 | +44 |
| +1980 | la escena | +192 | +20 |
| +1988 | el reparto de los rivales de la carrera | +848 | +8 |
| +2248 | un pedido de archivo | `peticion_archivo` | +8 |
| +2256 | la ventana de la charla | `ventana_de_dialogo` | +156 |
| +1984, +2252 y +2260 | el guion y dos bloques de memoria | | se liberan |

## Las del lote 14 de pelea

Seis datos nuevos en `DATOS.tsv`: cinco tablas virtuales y una de números.

| Dirección | Nombre | Qué es |
|---|---|---|
| `0x4CAE60` | `tv_partida_en_56` | la partida, para su base en +56: +44 la destruye (`222960`), +68 su cuadro (`279C50`), +80 enciende el combate (`2761E0`), +84 lo apaga (`276230`), +88 `27A540` |
| `0x4BFD10` | `tv_carga_de_combate_en_56` | la pantalla de carga: +44 la destruye (`1DAA90`), +68 su cuadro (`1D9A50`) |
| `0x4BFD60` | `tv_carga_archivos_en_56` | la tarea que trae los dibujos de un luchador: +44 la destruye (`1DADF0`), +68 su cuadro (`1DABA0`) |
| `0x4CAF28` | `tv_lista_de_lugares` | la lista de lugares del combate y de cada equipo: +8 la destruye (`27B680`) |
| `0x4CAF38` | `tv_camara_pelea` | la cámara de pelea: +8 la destruye (`27B6E0`) |
| `0x46A2A0` | `personaje_de_los_dibujos_de_carga` | 29 `u16`: de quién son los dibujos de la pantalla de carga. Los personajes 0 a 23 usan los suyos; los 24 a 28, los de 0 a 4 |

En las tres primeras van seguidas las otras dos tablas del objeto: a 8 bytes la de su lugar +20, y a 20 la de +36.

## Las del lote 15 de pelea

Tres tablas virtuales nuevas en `DATOS.tsv`:

| Dirección | Nombre | Qué es |
|---|---|---|
| `0x4C36B0` | `tv_registro_combate` | el registro de la pelea que lleva un `estado_luchador`: +8 lo destruye (`222B60`) |
| `0x4CE2D0` | `tv_dibujo_que_brilla_en_56` | el dibujo que brilla y se apaga (demostración y menú de idiomas), para su base en +56: +44 lo destruye (`27AA20`), +108 dice si terminó de cargar (`353720`) |
| `0x4CE3B0` | `tv_dibujo_con_textura_en_56` | la clase de la que hereda ese dibujo |

En las dos últimas van seguidas las otras dos tablas del objeto: a 8 bytes la de su lugar +20, y a 20 la de +36.

**Métodos de `escena_combate`** (tabla `0x4BFDB0`, en +192) que usa la presentación de los dos luchadores: +20 la destruye (`1DF1D0`), +52 su cuadro (`1DCBE0`, 0 cuando terminó), +56 la abre (`1DE0F0`), +60 la cierra (`1DDE70`), +68 si ya se puede borrar (`1DDD10`).

## Las del lote 16 de pelea

Dos datos nuevos en `DATOS.tsv`, los dos del duelo de botones del Big Bang Attack:

| Dirección | Nombre | Valor | Qué es |
|---|---|---|---|
| `0x4ED560` | `forcejeo_camara_paso` | 0,0 | cuánto avanza sola la animación de la cámara en cada cuadro: nada, el cuadro lo pone la barra |
| `0x4ED564` | `forcejeo_giro_segundo` | pi | cuánto se gira el modelo del segundo luchador, para que quede de frente al otro |

**Métodos de `grupo_sprites_combate`** (tabla `tv_grupo_sprites_combate`, `0x4BFA10`): +8 lo destruye (`1D37F0`), +12 pone los modelos en su lugar (`1D6A00`), +16 esconde todo (`1D68D0`), +20 dice si ya no queda nada a la vista (`1D6AA0`).

**Métodos de lo que reproduce las escenas** (tabla `tv_combate_miembros_archivo`, `0x4BF990`): +20 lo destruye (`1D57C0`), +24 `1D3490`, +36 `1D3CF0`, +60 `1D4150`, +68 `1D3F50`. Los cuatro últimos son de los lotes 1 y 2.

**Esconder un modelo** (`1D6000`) es el método +184 de tres tablas de modelos: figura a +80 de `0x4C1A98`, `0x4CB188` y `0x4CB49C`, que son las tablas que cada una lleva más adelante en el objeto.

## Las del lote 17 de pelea

Doce datos nuevos en `DATOS.tsv`, todos de las escenas y de la resurrección:

| Dirección | Nombre | Valor | Qué es |
|---|---|---|---|
| `0x4ED504` y `0x4ED508` | `escena_dibujos_opcion_a` y `_b` | 0 y 0 | lo que se pasa al crear los dibujos de las escenas; no se sabe qué eligen |
| `0x4ED510` | `aviso_textura` | 0 | qué textura del paquete usan los dibujos del aviso del botón |
| `0x4ED580` y `0x4ED584` | `resurreccion_movimiento_nombre_a` y `_b` | 0 y 0 | lo que se pasa al crear el movimiento del caído; no se sabe qué eligen |
| `0x4ED588` | `escenas_lugar_archivo_propio_a` | 1 | en qué lugar del paquete va el primer archivo extra del personaje |
| `0x4ED58C` | `escenas_lugar_archivo_propio_b` | 3 | el del segundo, el de su resurrección |
| `0x4ED590` | `escenas_lugar_archivo_contra_rival` | 2 | el del que depende del rival |
| `0x4ED5F0` | `escena_texto_z` | 1024,0 | profundidad de la ventana de texto |
| `0x4ED5F4`, `0x4ED5F8` y `0x4ED5FC` | `resurreccion_objetos_paso`, `_camara_paso` y `_actores_paso` | 0,0 | cuánto avanza solo cada uno por cuadro: nada, el cuadro lo ponen los botones |

**Métodos de lo que reproduce las escenas** (tabla `tv_combate_miembros_archivo`, `0x4BF990`), la lista completa: +8 `1B0930`, +12 `1B0600`, +16 `1B0400`, +20 `1D57C0`, +24 `1D3490`, +28 `1B5D20`, +32 `1B5700`, +36 `1D3CF0`, +40 `1B5320`, +44 `1B20F0`, +48 `1B1F60`, +52 `1B0DF0`, +56 `1AFFD0`, +60 `1D4150`, +64 `16AFD0` y +68 `1D3F50`.

**Quién destruye a cada uno**, en +8 de su tabla salvo donde se dice otra cosa:

| Tabla | Objeto | Función |
|---|---|---|
| `0x4BF9F8` | datos que comparten las escenas | `1D3540` |
| `0x4BFA10` | grupo de dibujos de las escenas | `1D37F0` |
| `0x4CD210` | objeto con dibujos (+12 `331280`, +16 `331240`) | `1D3620` |
| `0x4CAF08` | lista | `27B580` |
| `0x4CAF28` | lista de lugares | `27B680` |
| `0x4CAF38` | cámara de la pelea | `27B6E0` |
| `0x4BF9E0` | luz con lugar | `1D7130` |
| `0x4CB298` | historial de entradas | `28FCA0` |
| `0x4CAEC0` | objeto golpe | `27ADC0`, en +24 |
| `0x4CB240` | base del objeto golpe | `28DEE0`, en +24 |
| `0x4CB364` | reloj y barras de la pantalla | `2832D0`, en +24 |
| `0x4BFD10` | pantalla de carga | `1DAA90`, en +44 |

**Control de una persona** (`tv_control_peleador_base_2`): +88 `2B2210`, +160 `2B35A0`, +184 `2B1D40`, +188 `2B1D00` y +192 `2B1CC0`.
