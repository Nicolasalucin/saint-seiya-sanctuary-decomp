# Lista de ganchos `MOD-HOOK`

Generada por `tools/re/ganchos.py`: no editar a mano. Cómo usarlos: `MODDING_GUIDE.md`.

## Juego, programa, mods, red y launcher

### `launcher/src/core.cpp`

- **54** `game_exe`: nombre del ejecutable del juego que lanza el launcher (tiene que estar en la misma carpeta).
- **80** `choose_look`: lo que enciende «Mejorado».
- **145** `read_options`: claves y valores del ini que entiende el launcher; una opción nueva va acá, en write_options y en Options::operator==.
- **247** `active_mods`: orden de carga de las carpetas sin mod.json en la clave "mods" del ini (la de texturas va siempre al final).
- **321** `reserved_key`: teclas que no se pueden asignar a un botón (nombres de SDL): teclas F y sistema del juego, y WASD (palanca izquierda).
- **344** `install_percent`: formato de las líneas de avance que imprime el juego al instalar; si cambia allá, cambia acá.

### `launcher/src/main.cpp`

- **46** `kGold`: colores del texto (acento dorado, apagado, error, correcto); el dorado de los botones está repetido como ImVec4 más abajo.
- **171** `setup_style`: fuentes y tamaños (px) de la ventana; si falta la regular se usa la incorporada de ImGui.
- **446** `tab_video`: las imagenes por segundo que se buscan; valores, etiquetas y lo que acepta read_options van juntos.
- **452** `tab_video`: renderizadores ofrecidos; valores, etiquetas, el tope 6 del bucle y lo que acepta read_options van juntos.
- **460** `tab_video`: pasos del juego por segundo; valores, etiquetas y lo que acepta read_options van juntos.
- **466** `tab_video`: el ahorro para una PC vieja; valores, etiquetas y lo que acepta read_options van juntos.
- **472** `tab_video`: cuantas particulas se dibujan; valores, etiquetas y lo que acepta read_options van juntos.
- **632** `tab_controls`: las tablas indexan kButtons de 0 a 2 * kKeysPerColumn - 1; si cambia la cantidad de botones hay que ajustar esto.
- **681** `draw_main`: pestañas de la pantalla principal y su orden; cada una dibuja con una función tab_*.
- **757** `main`: tamaño inicial de la ventana (px); el mínimo se fija más abajo.

### `src/app/cpu_check.cpp`

- **73** `run`: nombre del ejecutable de reserva, junto a este; debe coincidir con el que genera la compilacion.

### `src/app/fps_goal.hpp`

- **21** `FpsGoal`: cuando se baja a 25 (menos de kLow imagenes por segundo durante kLowFor segundos) y cuando se vuelve a subir: con la placa libre (una imagen del juego y las intermedias entran en kRoom del tiempo) durante kClearFor segundos, o al cambiar de escena.

### `src/app/main.cpp`

- **182** `show_text`: la letra del contador (3x5, fila por fila, 1 = pixel encendido), su tamanio, colores (0xAABBGGRR) y posicion.
- **220** `Pace`: cuanto sonido se busca tener en cola; mas cola aguanta mejor los tirones y atrasa el sonido.
- **1073** `run_window`: el dibujador de fabrica, con y sin ventana. Los de antes, solo a pedido (--renderer=ref|fast o SS_RENDERER) y en las corridas del banco del VU1, que los miden.
- **1128** `run_window`: que opciones puede fijar un preset de mod y quien gana frente a la linea de ordenes y a las variables de entorno.
- **1179** `run_window`: orden de carga de personajes: config/characters de los mods activos y al final mods/characters.

### `src/app/mods_host.cpp`

- **77** `decode`: los formatos de sonido son los decodificadores registrados en custom_audio; add_flac muestra como sumar otro.
- **339** `use_pictures`: solo se reemplazan imagenes RGBA8888 o indexadas con paleta RGBA8888.
- **393** `latino_voice`: un mod se reconoce como doblaje latino por tener un archivo VOZ_LATINA en su raiz.

### `src/app/mods_host.hpp`

- **34** `use_pictures`: la preparacion de sonidos, bancos de gritos e imagenes de los mods esta en mods_host.cpp. Le pasa a la GPU las imágenes .png de los mods. Antes de ps2::init_graphics().

### `src/app/pacer.hpp`

- **40** `Pacer`: cuanto atraso seguido hace falta para empezar a saltear (unos 6 refrescos muy tarde en poco tiempo, o tiempo perdonado varias veces con menos de dos segundos entre una y otra) y cuanto tarda en dejar de hacerlo (5 segundos a tiempo).

### `src/app/saving_advice.hpp`

- **15** `SavingAdvice`: cuándo se dice que no alcanza: menos de kFew imágenes por segundo o menos de kSlow de la velocidad del juego, en kEnough segundos de pelea.

### `src/app/settings.cpp`

- **29** `kLimits`: un limite, escala o modo de imagen nuevo va aqui, en su enum y en limit_rate / scale_code / look_code.
- **80** `kLittle`: los telefonos vendidos como de 2 GB dicen entre 1.800 y 2.000
- **176** `picture_aspect`: proporcion minima y maxima en 16:9; subir kWidest abre mas campo visual en monitores ultra anchos. Un telefono queda en 16:9: en 20:9 los menus no llegan a los bordes y se ve lo que el juego deja fuera de cuadro; en las franjas de los lados caen los controles tactiles. En la pelea nada de eso molesta.
- **196** `parse_settings`: claves que acepta saintseiya.ini; una nueva suma su rama aqui y su linea en settings_text.

### `src/app/settings.hpp`

- **51** `Settings`: valores de fabrica de cada opcion; rigen cuando saintseiya.ini no existe o no trae la clave. Una opcion nueva se agrega aca y en parse_settings / settings_text (settings.cpp).
- **61** `Settings`: la frecuencia de fabrica. Pasos de la consola por segundo: 50 el disco europeo, 60 el japones. El juego cuenta el tiempo con ellos: la velocidad es la misma, con mas pasos. 0 es `auto`: lo decide steps_per_second().
- **72** `skip_pictures`: de fabrica de fabrica; que quiere decir en cada equipo: particles_variable() de fabrica
- **78** `Settings`: el valor de fabrica de cada uno; sin brillo ni danio el juego se dibuja como en la consola («PS2 fiel», F-0261, F-0268). Necesitan dibujar por la placa: no andan con opengl, gdi ni gl1.
- **143** `most_refreshes`: con 6 un telefono de 2016 pelea a velocidad normal con 9 o 10 imagenes por segundo; el juego original no pasa de unos 3 y ahi se vuelve lento (F-0290). `asked`: PS2_FOLLOW.

### `src/app/setup.cpp`

- **19** `kTitle`: titulo de las ventanas de instalacion y avance.
- **93** `bar`: colores y medidas de la barra de avance (fondo, marco, hueco y relleno, en ese orden).
- **123** `small_window`: tamano en pixeles de la ventana de instalacion y avance.

### `src/app/shader_check.cpp`

- **21** `kMostShader`: tamano maximo en bytes de un .wgsl de mod (4 MiB).
- **94** `Card`: lo que un blit.wgsl de mod puede usar: binding 0 = storage de solo lectura, 1 = uniform (ambos en fragment), entradas "vs" y "fs", salida BGRA8. Cambiarlo exige cambiar tambien el paso de la ventana del motor.
- **156** `usable_gs_shader`: la prueba de gs.wgsl: cuantos cuadros corre (--frames) y cuanto se espera (1200 vueltas de 50 ms = 60 s).

### `src/app/track_bar.cpp`

- **22** `bar_picture`: el tamaño y el lugar de la franja: centrada, abajo, en el lugar que dejan el cartel y el marco de la vista (kRoom, en src/overrides/aspect.inc), al ancho de la imagen de 4:3.

### `src/app/track_bar.hpp`

- **14** `TrackKeys`: qué botones cambian la pista y a qué ritmo se repiten.

### `src/app/viewer.cpp`

- **41** `projection`: planos de recorte cercano y lejano del visor, en unidades del juego; half_fov en radianes.
- **139** `platform_main`: color y cajas de cada luchador (cuerpo, cabeza y nariz) en el visor.

### `src/mods/adx.cpp`

- **22** `adx_head`: formas de ADX que se aceptan (canales y Hz)
- **63** `loop_points`: tramo minimo que tiene que quedar para repetir desde el punto original (rate muestras = 1 s)

### `src/mods/cascade.cpp`

- **29** `kMostScanned`: tope de bytes de un archivo en el que export_base busca imagenes; subirlo hace exportar mas lento
- **55** `kReadme`: texto del LEEME.txt que queda junto a la carpeta exportada
- **199** `take_group`: carpetas cuyas tomas un doblaje puede repetir para completar las que no trae
- **321** `plan`: lo que un mod con mod.json trae y no reemplaza archivos del juego
- **332** `plan`: formatos de sonido que se aceptan como reemplazo
- **364** `plan`: los mapas que acompañan a una imagen, por el final de su nombre. Una imagen del juego que se llama asi es antes ella misma.

### `src/mods/characters.cpp`

- **18** `kOriginals`: ids de personaje: 0 a 23 son los del juego, los nuevos llegan hasta kMostId
- **40** `blow`: etiquetas de golpe (su posicion es el numero que va en la tabla) y el maximo de cada valor
- **62** `parse`: claves de golpe del .ini y su columna en la tabla

### `src/mods/characters.hpp`

- **17** `read_characters`: un personaje nuevo o cambiado se agrega como .ini en la carpeta, sin recompilar. Los .ini de la carpeta, por nombre. Uno con un error no se usa entero y deja una nota; sin la carpeta, vacio.

### `src/mods/flac.cpp`

- **146** `decode`: frecuencias (Hz) y bits por muestra que se aceptan en un reemplazo FLAC

### `src/mods/image.cpp`

- **14** `kMostSide`: lado maximo, en pixeles, de una imagen del juego que se reconoce
- **28** `read_image`: formatos de pixel de TIM2/TIM3 que se entienden

### `src/mods/manifest.cpp`

- **18** `kMostJsonDepth`: topes de lo que admite un mod.json o un nombre de carpeta; los mensajes de error repiten algunos de estos numeros.
- **330** `renderer_id`: alias de renderizador que acepta requires_renderer y la opcion de graficos.
- **462** `parse_manifest`: claves de texto de mod.json: clave, destino, tope en bytes (se corta lo que sobra) y si es obligatoria.
- **525** `Feature`: los nombres que se pueden poner en features; `card`: hace falta Vulkan o Direct3D 12 (y casi todo eso, tambien los graficos mejorados).
- **687** `target_of`: que carpetas y extensiones de un mod cuentan para los conflictos; .wav, .ogg y .flac compiten con el .adx del mismo nombre.

### `src/mods/manifest.hpp`

- **16** `kModsVersion`: la version que ven los mods en game_version; subirla deja afuera a los que piden otro rango. La numeracion del juego volvio a 0.x despues de la v1.1. La de los mods sigue la cuenta de antes: comparado con 0.2, uno que pide ">=0.9.1" no cargaria.

### `src/mods/presets.cpp`

- **22** `read_preset`: las claves que admiten config/graphics.json y config/performance.json, con sus rangos.
- **121** `read_bba`: rangos de cada momento (at, damage, marks).
- **171** `read_palettes`: claves y rangos de config/bba_palettes.json.
- **198** `read_extras`: archivos de preset de un mod, en orden: graphics.json manda sobre performance.json.

### `src/mods/presets.hpp`

- **41** `kMostBeats`: momentos por ataque en bba_timings.json; el mensaje de error de read_bba repite el 11.

### `src/mods/swdm.cpp`

- **60** `parse`: maximo de muestras por banco que se acepta (4096)
- **135** `stretch`: el + 8 es la cola, en tics, que se deja sonar despues del final de la muestra
- **218** `resample`: calidad del cambio de frecuencia: mas lobulos, corte mas fino y mas lento; 0.96 es la fraccion de la banda que pasa
- **268** `bank_replace`: orden de entrada de las muestras cuando no entran todas en `limit`

### `src/music/tracks.cpp`

- **25** `Named`: las pistas del disco que se ven en la lista, en orden, y cómo se llaman. Las ocho primeras llevan el escenario donde suenan (la tabla 0x408780 del juego); de las otras no se sabe el nombre. Son las que tienen puntos de repetición, duran 45 segundos o más y no son copia de otra.

### `src/music/tracks.hpp`

- **26** `of_a_fight`: cuáles se cambian por la pista elegida; las escenas, los finales, el título y los menús quedan como son.

### `src/net/code.cpp`

- **7** `kDigits`: el alfabeto y el formato del codigo de sala; los dos lados tienen que usar el mismo.

### `src/net/lobby.cpp`

- **12** `kVersion`: subir kVersion al cambiar cualquier paquete; kAuto es el byte de "retraso segun el ping".

### `src/net/lobby.hpp`

- **24** `kMostDelay`: topes de las reglas; subirlos amplia lo que el anfitrion puede elegir (cambiar tambien Lobby::kVersion en lobby.cpp).
- **33** `Lobby`: paciencia y frecuencia de envios de la sala.

### `src/net/session.cpp`

- **13** `kProtocol`: subir kProtocol al cambiar cualquier paquete o los bytes de Input.
- **271**: como reacciona el retraso automatico a las esperas (kMostLate, kForgetLateAfter, kShrinkAfter).

### `src/net/session.hpp`

- **37** `Session`: tope del retraso de entrada; mas alto tolera peor conexion a costa de respuesta.
- **39** `Session`: segundos sin noticias antes de dar la pelea por perdida (kTimeout) o la sala por inexistente (kJoinTimeout).

### `src/net/socket.hpp`

- **24** `Link`: otro transporte (relay, otra red) se agrega derivando de Link; Lobby, Seeker y Session no cambian.

### `src/online/art.cpp`

- **14** `kPlaque`: de que imagenes de CHARSELPARTS salen el marco, el fondo y las letras de las placas.
- **176**: la palabra ONLINE se arma con estos recortes {imagen, columna inicial, ancho} en pixeles.
- **205**: la franja, en pixeles del juego: el alto total, el del filo de piedra, el ancho de los postes, el alto de una mayuscula, el de una flecha y el de un boton.
- **207**: de que lugar de las imagenes sale cada parte {columna, fila, ancho, alto}.
- **250**: los colores de las letras, arriba, en el medio y abajo: el titulo, el numero de pista y la letra de un boton.
- **422**: colores del texto (degrade, atenuado, caracter en edicion y su subrayado).

### `src/online/play.cpp`

- **40** `kMinutes`: limites de tiempo elegibles en la sala, en minutos (0: sin limite).
- **59** `kRoad`: entrada programada "cuadro:boton[:cuadros]" del estado comun; si cambia, subir kProtocol y revisar kStartFrame.
- **157**: que esta desbloqueado en las peleas online.

### `src/online/play.hpp`

- **32** `kDefaultPort`: puerto UDP de las salas; Quick Match solo encuentra salas en este mismo puerto.
- **58** `Options`: servidores STUN, "nombre:puerto"; se prueban en este orden.

### `src/overrides/aspect.inc`

- **38** `kMostZoom`: tope del agrandado de las imagenes a pantalla completa; mas alto recorta mas arriba y abajo.
- **42** `kTitleZoom`: subirlo acerca los personajes al centro y tapa mas el logo.
- **46** `kMenuZoom`: zoom del menu principal; se limita a 1/k (ver menu_zoom).
- **48** `kRoom`: la seleccion de escenario: cuanto suben el cartel y el marco, y desde que altura un dibujo es de los de abajo (en pixeles de 512x512; el marco termina en 497).
- **208** `sprite_packet`: rectangulo del muñeco de carga, en pixeles de 512x512.
- **250** `sprite_packet`: rectangulos del marco VS; una textura con otra geometria no se reconoce y se trata como sprite comun.

### `src/overrides/game/ai_cpu/ai_cpu_clean.cpp`

- **32** `ai_choose_parameter_row_0033EF60`: que nivel usa la maquina: control+180 (nivel) = u16 de la tabla 0x4795B0 [control+188][a1][control+190]. Cambiar esos u16 cambia la fila de parametros que mezcla ai_control_load_parameters_0033A6E0.
- **277** `ai_control_try_special_0033B880`: cuando remata la maquina: kReachFactor, los dos estados del rival y probabilidad_tecnica_cercana (parametro 12 del nivel). Repetir un codigo en la tabla lo hace mas probable.
- **482** `ai_control_try_dash_0033D720`: cuanto corre la maquina: kDashShare por probabilidad_carrera (parametro 7 del nivel). La lista tiene ocho lugares y el juego usa dos: el 0 es correr; el 1, no.
- **550** `ai_control_try_walk_0033E630`: cada cuanto camina la maquina: kChance de kOutOf. La distancia es la misma que usan el limite entre los luchadores y el encuadre de la camara: para cambiar solo esto, cambiar `limit`.
- **613** `ai_control_pick_attack_0033BE90`: que fila de ataques prefiere la maquina: kStep es lo que suma cada motivo. Cerca (menos de kNear veces el alcance), las filas 1 y 4; a distancia de golpe (menos de kReach veces), 3, 4 y 6; mas lejos, 6. Si lo amenazan, la 2 y la 4 (mucho) o la 1. Tras una guardia justa, la 1; contra un rival que ataca, la 1 con probabilidad_reaccionar; contra uno que se cubre cerca, la 5.
- **743** `ai_control_try_big_bang_attack_0033AE50`: cada cuanto busca la maquina el Big Bang Attack: kReachFactor, probabilidad_iniciativa (por tiempo) y dato::umbral_nivel_cosmo_pulso_y_bba, que tambien gobierna el pulso del HUD. Se arrepiente con probabilidad_iniciativa por la amenaza y con probabilidad_reaccionar por la guardia justa.
- **872** `ai_control_load_parameters_0033A6E0`: como cambia la maquina al perder vida: kMiddle (la mitad) y kFullLife. Los personajes 29 a 37 usan siempre la dificultad kMiddle, no la del control. con menos de la mitad la mezcla se multiplica por kMiddle y no por 2: llega solo a un cuarto de la fila media y en la mitad pega un salto (lo mismo que ai_blend_level_parameters_by_difficulty_0033F290).
- **1303** `ai_control_try_guard_0033CFA0`: cuanto se cubre la maquina: probabilidad_defenderse (de cerca) y probabilidad_iniciativa (de lejos); kLittle y kMost, el reparto entre cubrirse y no. Ojo: de cerca, cuando no se alerto, probabilidad_defenderse tambien sortea NO cubrirse. Con que contesta: la fila kCounterRow de luchador::tabla_sorteo_ia y probabilidad_reaccionar. La guardia justa: probabilidad_tipo_guardia.
- **1430** `ai_score_danger_00338D60`: cuan prudente es la maquina: dato::peligro_por_estado, dato::peligro_por_variante y los cuatro valores de 0x4EDC40. Con mas peligro que ocasion se cubre y esquiva.
- **1439** `ai_score_opening_00338890`: cuan agresiva es la maquina: dato::ocasion_por_estado, dato::ocasion_por_variante y los cuatro valores de 0x4EDC50. Con mas ocasion que peligro ataca.
- **1860** `ai_control_try_sidestep_0033DA80`: cuanto se mueve la maquina: probabilidad_carrera (por tiempo) y probabilidad_esquive (cuando corre peligro). Los pesos: kMost y kSome, la embestida y el paso; kLittle, kHalf y kComing, lo demas. kLongestReach es el tope del alcance; kFar, desde donde embiste sin sortear; kStillTime, desde cuando deja de preferir el costado. Ojo: weigh_far multiplica el paso por probabilidad_carrera y la embestida por lo que falta para 1, asi que subirla hace que embista menos.

### `src/overrides/game/ai_cpu/ai_cpu_levels.inc`

- **8** `kLevelParameters`: la dificultad de cada nivel del juego: estos numeros. Para que un nivel use otro juego, cambiar su lugar en kParametersOfLevel; los niveles 6, 9, 10 y 12, por ejemplo, comparten el juego 6.

### `src/overrides/game/ai_cpu/ai_cpu_tasks.cpp`

- **69** `choose_zero_one_two_003395D0`: gasta uno, dos o tres numeros del generador segun lo que vaya saliendo.
- **107** `decide_by_counter_and_chance_00339950`: kCommon y kRich son las probabilidades, de 16.
- **148** `decide_by_parameter_chance_003397E0`: cuan rapido aprieta la maquina en el forcejeo: kBase (de 16) es el piso y kSteps cuanto le suma el parametro. Con 0,85 pega un salto (kBonus contra kPenalty).
- **190** `decide_by_times_revived_003396E0`: gasta dos numeros del generador, o tres en esos cuatro niveles. El primero no se usa (el juego pide el resto de dividirlo por 1).
- **222** `Option`: que prefiere hacer la maquina: el orden de `options`. Las direcciones van con su funcion: al mover una opcion se mueve el renglon entero. Cada opcion que se prueba gasta numeros del generador, asi que cambiar el orden cambia tambien lo que sale despues.
- **495** `refresh_control_state_0033EE00`: ventaja de la maquina: en los escenarios comunes (combate::sin_entrada), el danio que hace y el que recibe se multiplican por los parametros 1 y 2 de su nivel. Si llegar aca cada cuadro los multiplica una y otra vez depende de quien repone los valores base (estado +276 y +280), que aca solo se leen.
- **577** `ai_control_throw_attack_0033BD80`: que tecnica es cada numero: el 2 es la tecnica 1, el 3 la 2 y asi; el 1 (que caeria en el Big Bang Attack) tambien da la 5, como el 6. 0xFFFF = nada elegido.
- **618** `ai_control_return_to_idle_0033D8B0`: soltar al rival y volver a quieto: kLongEnough es cuanto tiene que durar la accion; kBlend, los cuadros de mezcla de la animacion.
- **682** `decide_idle_or_cosmo_00339C00`: hasta cuando carga cosmo la maquina: kLongEnough y kPlenty.
- **756** `pick_table_value_0033CB00`: que ataques usa la maquina: cada fila tiene 16 bytes, cuantos hay y la lista; repetir un numero lo hace mas probable. El descarte es contra probabilidad_defenderse y, con el nivel de cosmo alto (dato::umbral_nivel_cosmo), al reves: el parametro de +160 es la probabilidad de quedarse con la tecnica.
- **816** `decide_release_by_target_state_0033CD20`: cuanto aguanta la guardia la maquina: probabilidad_defenderse (0 a 1) y ese tiempo minimo. kBlend, los cuadros de mezcla al volver a quieto.
- **916** `ai_control_try_charge_cosmo_0033E760`: juntar cosmo con el rival en el suelo: kEnough, y kRarer divide probabilidad_reaccionar. El golpe 7 sale con probabilidad_especial (parametro 13 del nivel).
- **1009** `ai_roll_chance_to_trigger_special_0033BAB0`: cuanto encadena golpes la maquina: kShare (mas alto, cadenas mas largas). Gasta entre uno y cinco numeros del generador.
- **1103** `ai_control_try_cosmo_0033B530`: cada cuanto junta cosmo la maquina: kEnough es hasta cuanto le interesa, y kRarer divide probabilidad_iniciativa en los dos sorteos (mas chico, mas seguido).
- **1231** `ai_blend_level_parameters_by_difficulty_0033F290`: que tan buena es la maquina: kEasiest y kHardest (los extremos) y dato::tabla_parametros_ia (cada nivel, 168 bytes). Las dos primeras se arman una sola vez por partida. por debajo de kMiddle la mezcla llega solo hasta un cuarto del nivel (kMiddle por la dificultad), y en kMiddle pega un salto y es el nivel justo; para que fuera parejo habria que multiplicar por 2.
- **1294** `ai_control_try_revive_0033B190`: cada cuanto intenta resucitar la maquina: kRarer y kBeaten. Los cuatro sorteos son por tiempo: salen igual de seguido a cualquier velocidad.
- **1412** `ai_control_update_0033EB70`: ritmo de la maquina: entre kShortest y kShortest + kSpread, multiplicado por 1 - probabilidad_no_atacar (o sea que ese parametro, cuanto mas alto, mas rapida la hace). Con los personajes 29 a 37, si su dificultad no es kMiddle, manda ella: entre kBossShortest y kBossShortest + kBossSpread, por 1 - dificultad, y gasta otro numero del generador.
- **1544** `ai_control_try_attack_0033C4D0`: cuanto ataca la maquina: las tres probabilidades de arriba y probabilidad_especial. Lo que la frena es probabilidad_no_atacar, que se sortea hasta cuatro veces (la ultima, por kHalf): lejos es a mas de kFar veces el alcance. Todas van de 0 a 1. Gasta de 0 a 10 numeros del generador, y los dos primeros siempre juntos.

### `src/overrides/game/audio/audio_tasks.cpp`

- **159** `set_voice_volume_1cc650`: volumen de una voz de banco: f12 va de 0 a 1 y se escala por 127.0 (0x42FE0000), tope 127. a1 = (voz << 16) | sonido.
- **239** `stream_set_volume_scaled_001CE930`: volumen de una pista en streaming (la usa la musica de escenas): f12 (0..1) * factor de opciones sound_percent_to_volume_75_100_00359280 * factor de sound_get_entry_volume_factor_001CCFF0. a1 = indice de pista (entradas de 40 bytes); el resultado queda en la entrada +28.
- **344** `sound_bank_play_at_0021F580`: efecto con posicion sin atenuacion: volumen fijo 127; balance = 63 + 63 * x / [a0+140] (0..127). a1 = numero de sonido.
- **1128** `sound_bank_play_001CC8C0`: punto para tocar un efecto de banco: a0 = banco, a1 = numero de sonido (0 = nada), a2 = volumen 0..127, a3 = balance 0..127. cambiar a1 aca cambia que efecto suena. Devuelve a1 | (voz << 16), o 0 si no hay banco o sonido.
- **1337** `voice_play_1cc520`: tope de efectos por cuadro (u16 en banco+26) y volumen final = a3 * factor de efectos de las opciones (sound_compute_clamped_volume_scale_003592E0). si la palabra +8 del bloque de opciones vale 1, el balance se fuerza a 63 (centro).
- **2730** `sound_compute_volume_pan_from_position_0021F650`: atenuacion 3D: volumen = (1 - min(dist_yz / [a0+140], 1)) * 127 con piso 10.0; cambiar el piso o la escala +140 (distancia). balance = 63 + 63 * x / [a0+140], recortado a 0..127 (salidas: *a2 volumen, *a3 balance).

### `src/overrides/game/camera/camera_clean.cpp`

- **19** `fight_camera_shake_00288D30`: todo temblor de la camara de pelea entra por aqui: f12 = amplitud (unidades de mundo), f13 = caida. Escalar f12 aqui sube o baja el temblor de golpes, choques y tecnicas a la vez.
- **225** `camera_rig_sample_animation_00158CA0`: camaras animadas (entradas, tecnicas, escenas): aca se conoce el ojo y el objetivo de cada cuadro antes de usarlos. controlador_camara::origen corre el plano entero; la division por kTwo es porque la animacion guarda el angulo de vision entero y la camara usa la mitad.
- **293** `camera_rig_look_at_001597F0`: ultimo lugar donde cambiar hacia donde mira cualquier camara: el ojo y el objetivo estan en controlador_camara y `giro`, en radianes, la inclina hacia un costado.
- **343** `focal_distance`: lente de todas las camaras: a menor distancia, mas angular. Una pantalla ancha de verdad cambia aca el ancho y no el angulo.
- **360** `mat4_from_six_floats_0031A480`: matriz de proyeccion de todas las vistas: el primer valor es la escala horizontal y el sexto la vertical.
- **421** `camera_apply_fov_via_method_0015E340`: campo visual de la camara (F-0160): sale de camara::medio_fov (ver focal_distance). kPixelShape corrige que los puntos de la pantalla no son cuadrados: cambiarlo estira la imagen solo a lo alto.
- **454** `camera_view_set_display_rectangle_0015E4C0`: donde dibuja una camara: pantalla dividida, un recuadro o el ancho entero. La lente se calcula antes de recortar, asi un recuadro que se asoma por un borde no se deforma.
- **533** `camera_build_view_0031A3D0`: la vista de las camaras que se manejan por angulos (los menus): las de la pelea y las animadas usan camera_rig_look_at_001597F0.
- **602** `object_resolve_via_table_and_build_matrices_002750C0`: la sombra de los luchadores: kIsOn la prende (sin ella, no hay sombra), kTexture es la silueta y camara_compuesta::matriz_segunda dice donde cae.

### `src/overrides/game/camera/camera_fight_clean.cpp`

- **71** `fight_camera_dispatch_mode_00289550`: un modo de camara nuevo va en este switch: su funcion recibe la camara y deja camara_pelea::ojo y camara_pelea::objetivo.
- **139** `fight_camera_commit_00288C00`: aplica el temblor: suma +-amplitud (alterna por fotograma) a la Y de ojo y objetivo; amplitud -= amplitud*caida*dt; <= 0,1 se apaga. despues entrega ojo y objetivo al controlador de camara del combate.
- **207** `fight_camera_update_002896C0`: el orden de un cuadro de la camara de pelea: modo, distancia minima, escenario, temblor y entrega, y esconder lo que tapa la vista. Un ajuste propio del ojo o del objetivo va entre fight_camera_avoid_stage_00288D40 y fight_camera_commit_00288C00.
- **278** `fight_camera_avoid_stage_00288D40`: choque de la camara con el escenario: kEyeRadius, a que distancia de una pared para; kFloorReach, desde cuan arriba del ojo se busca el piso; kAboveFloor, a que altura del piso queda. Para que choque tambien en la pelea, no apagar la bandera en fight_camera_mode_04_pair_002868F0.
- **348** `BlockerFade`: lo que se vuelve transparente si tapa: dato::escenario_opacidad_si_tapa, cuanto se ve (0,3); dato::escenario_opacidad_rapidez, que parte de lo que falta cambia por cuadro (0,4); kVeryNear, a que parte de la distancia del luchador mas cercano la pieza desaparece del todo; kOpaqueFrom, desde que opacidad vuelve a dibujarse como opaca. keeps_solid: que clases de pieza no se vuelven transparentes por tapar.
- **537** `object_check_pair_and_update_state_00286490`: kWaitAfterSwap: cuantos cuadros vale un cambio de lado antes de poder cambiar otra vez.
- **668** `PairView`: encuadre con dos luchadores. Lo usan la pelea y el Big Bang Attack. Todo sale de estas constantes: kHeadRoom, cuanto aire queda sobre las cabezas; kLeash, cuanto se puede mover un luchador sin que la camara lo siga; kArmPerGap, que tan lejos se para segun la separacion; kHeightGain, cuanto se aleja si uno salta; kLongestArm, el tope de esa distancia (por dato::distancia_maxima_al_rival); kEyeRaise, cuanto sube el ojo; kFar, kEyeRisePerUnit y kTargetRisePerUnit, cuanto sube todo cuando la camara queda lejos.
- **955** `fight_camera_compute_single_eye_target_00288000`: encuadre con un solo luchador (la carrera y la entrada): kBehind, distancia; kEyeRaise y kTargetRaise, alturas (negativo es arriba); kLeastDistance, lo minimo entre el ojo y el luchador; kSpeedUp y kSlowDown, cuanto tarda la camara en apurarse y en calmarse.
- **1173** `FightView`: que tan rapido sigue la camara a la pelea. La rapidez comun y las dos metas son dato::camara_rapidez_*; aca estan kSidestepGain y kOffScreenGain, cuanto se acerca por cuadro a esas metas; kSpeedAtStart, la rapidez fija del comienzo; kSideMargin y kTopMargin, a cuantos puntos del borde se esta saliendo; kEyeStays, desde que separacion se mueve el ojo; kLeastDistance, lo mas cerca que queda el ojo de cada uno.
- **1677** `EntranceShot`: encuadre de la entrada: kArm, a que distancia del luchador se para la camara; kEyeRaise y kTargetRaise, cuanto mas arriba quedan el ojo y el objetivo.
- **1741** `fight_camera_update_rising_entrance_shot_002886C0`: la bajada de la camara en la entrada: kDescent, desde cuanto mas arriba; kDescentTime, en cuantos cuadros.
- **1779** `fight_camera_mode_02_002884B0`: kShare: que parte de lo que falta recorren el ojo y el objetivo por cuadro en la entrada.
- **1818** `fight_camera_start_gauge_full_00285340`: donde empieza el plano de medidor lleno y se saca el control: combate::control_bloqueado.
- **1858** `GaugeFullShot`: plano de medidor lleno. Cuanto dura: dato::camara_medidor_duracion (200 cuadros). El recorrido, de ..._desde a ..._hasta: dato::camara_medidor_ojo_altura_*, camara_medidor_objetivo_altura_* y camara_medidor_distancia_*; camara_medidor_giro, cuanto gira, y camara_medidor_giro_inicial, desde donde. kRivalSpeed, a que velocidad queda el rival mientras tanto (0,05); dato::camara_medidor_velo_opacidad, cuanto tapa el velo.
- **2002** `BigBangShot`: la camara del Big Bang Attack. Donde se para: kBeside, a que distancia al costado, y kEyeRaise, a que altura (negativo es arriba); kTargetRaise, a que altura del luchador mira. Cuanto dura cada paso: kApproachTime (en cuadros a media velocidad), kHitTime (cuadro de la accion), dato::camara_bba_espera_final y kReturnTime. Cuanto se frena el mundo: kWorldAlmostStill y kWorldSlow. Que parte de lo que falta recorre por cuadro: kApproachShare, kWaitShare, kMiddleShare y kReturnShare. dato::camara_bba_velo_opacidad, cuanto oscurece.
- **2302** `fight_camera_mode_05_002860B0`: la orbita: kTurnPerFrame, cuanto gira por cuadro (en radianes); kBehind, a que distancia; kEyeRaise y kExtraRaise, a que altura va el ojo, y kTargetRaise, el objetivo (negativo es arriba); kShare, que parte de lo que falta recorre el objetivo por cuadro.
- **2399** `fight_camera_mode_10_00284BA0`: el plano fijo: kEyeRaise y kTargetRaise, alturas (negativo es arriba); kReach, a cuantas separaciones del medio se para el ojo; dato::camara_plano_fijo_giro, cuanto se corre al costado (0,278 radianes).
- **2473** `object_dispatch_by_state_value_00289400`: corte de camara: un modo nuevo que tambien pueda cortar en vez de acercarse va en este switch, con la funcion que dice donde querria estar.
- **2553** `fight_camera_start_closeup_003C1280`: pedido de primer plano: kCommonTime, cuantos cuadros duran los que no dicen (30); kLiftPerStep, cuanto sube el encuadre cada centena del numero; dato::camara_primer_plano_direcciones y camara_primer_plano_cabeceo, desde donde se mira, en radianes.
- **2689** `object_fill_and_copy_64_bytes_by_kind_003C1150`: que punto del cuerpo mira un primer plano: uno nuevo va en este switch y se pide con los miles del numero (hoy 3 o mas usa el 2; ver fight_camera_start_closeup_003C1280).
- **2733** `CloseupFrame`: encuadre del primer plano: kArmLength, cuantas unidades mide el brazo por cada unidad de closeup::distance; kEyeLevel, cuanto mas arriba del punto del cuerpo se mira (negativo es arriba); dato::camara_primer_plano_codigo_media_vuelta, con que codigo_vigente se ve desde el otro lado.

### `src/overrides/game/camera/camera_fight_tasks.cpp`

- **20** `fight_camera_set_mode_002897F0`: transicion de la camara a un modo cualquiera (modo_camara): empieza de cero, esconde el velo y devuelve el tiempo a lo normal.
- **155** `fight_camera_mode_01_wait_003C09A0`: kLeastWait: cuantos cuadros se queda quieta la camara, como minimo, antes de volver a seguir la pelea.
- **191** `fight_camera_request_closeup_003C1AD0`: pedido de primer plano: sacar la segunda llamada quita la camara lenta y deja el plano; con kAllowsCloseups en 0 no hay ninguna de las dos.

### `src/overrides/game/camera/camera_tasks.cpp`

- **354** `camera_rig_advance_animation_001588C0`: velocidad de las camaras animadas: kGameFramesPerKey, cuantos cuadros del juego dura uno de la animacion.
- **862** `fight_camera_mode_03_single_00287D60`: suavizado de la camara de un solo luchador: razon por paso 0.05 (ojo) y 0.2 (objetivo); 0.04 y 0.18 en las acciones 257 y 258. mas alto = la camara sigue mas rapido. El 19.0 es el argumento de push_apart entre ojo y otro punto.

### `src/overrides/game/combat/combat_cutscene_tasks.cpp`

- **37** `PromptSprites`: donde estan los cuadros en la textura: button_piece y other_piece.
- **83** `cutscene_create_prompt_sprites_001D01C0`: donde va cada dibujo: kPlaces (los dos primeros son del primer luchador).
- **146** `cutscene_open_text_001D04D0`: donde va el texto: kBelow, cuanto mas abajo que las demas ventanas (dato::ventana_texto_lugar).

### `src/overrides/game/combat/combat_demo_tasks.cpp`

- **99** `demo_fight_watch_003528D0`: que corta la demostracion: `ends`. El reloj kTimeLeft baja pero nadie lo mira: para que dure un tiempo fijo, compararlo con 0 aca.
- **169** `demo_fight_start_00352A00`: que peleas se ven en la demostracion: dato::peleas_demostracion; cuantas filas entran en el sorteo segun lo que se gano: kRowsAtFirst, kRowsLater y kRowsWithAll. el nivel con el que pelea cada uno: kFirstDemoLevel mas el numero del personaje.

### `src/overrides/game/combat/combat_event_clean.cpp`

- **437** `event_script_run_00332530`: que hace cada instruccion: EventScript::run_one. Una nueva: un numero desde kInstructions y su caso; lo que hace al llegar a ella va en hud_clock_update_for_fighter_00333520. que rival aparece y como: EventScript::set_up (lugar, angulo, vida, factores de danio y los tres datos de la maquina) y give_order (cae, salta, corre o aterriza). cuando sigue la carrera: wait_down, wait_few_left, wait_none_left y wait_time; con `return advance...` directo no espera. kWaitForGroup no se destraba aca. la camara de la carrera: camera_shot (fija, siguiendo a un rival o deslizandose) y glide; los cuadros que dura estan en la propia instruccion (+8). el veneno del escenario 25: drain_life. kDrainingStage dice cual es, y dato::carrera_vida_perdida_por_cuadro, cuanto.
- **730** `battle_phase_event_script_0027C070`: con que boton se saltea: kSkipButton (los de pad_get_pressed_0013B180). Para que no se pueda, dejar `pressed` en false. que textos y que voz van con cada charla: kTextFiles y kVoiceFiles. Donde va la ventana: kWindowPlace y kWindowDepth.

### `src/overrides/game/combat/combat_event_tasks.cpp`

- **58** `event_script_skip_group_00333410`: para saltear de una vez todos los grupos, no detenerse en kWaitForGroup.

### `src/overrides/game/combat/combat_fighters_tasks.cpp`

- **50** `combat_reset_veil_time_and_sound_0027E220`: cuanto tarda en apagarse la voz: dato::duracion_fundido_audio_un_tercio (segundos).
- **177** `combat_create_entrance_effects_0027FA90`: que efecto acompania la entrada de un luchador: kEntranceEffect; y las dos marcas de la carrera: kMarks. Son numeros del juego de efectos que cargo el gestor.
- **286** `combat_push_every_pair_apart_0027FE40`: para que los companeros no se empujen entre ellos, saltear la llamada cuando `team` es `other_team`.

### `src/overrides/game/combat/combat_hud_tasks.cpp`

- **25** `hud_construct_gauge_loader_task_00292550`: la vida con la que nace dibujada cada barra: kFirstLife. el tamano de las texturas del HUD, solo si no son prestadas: kTextureSide.
- **93** `hud_create_clock_and_life_bars_when_ready_00292240`: que objetos tiene el HUD de la pelea. Uno nuevo se crea y se cuelga con task_add_child_00137320 antes de pasar a kStepReady. los segundos con los que nace el reloj: dato::reloj_segundos_iniciales (99).
- **189** `hud_update_life_and_cosmo_gauges_00280A10`: lo que muestra cada barra; cambiar aca un valor no cambia al luchador. lo que SI cambia la pelea es la suma al medidor: `stage_factor` y fighter_status_add_gauge_002B3D70. desde cuantos golpes seguidos se muestra el contador: dato::golpes_minimos_contador_hud (3).
- **352** `duel_update_001D6720`: hasta donde hay que empujar: kFull (0,99) para un lado y menos de 0 para el otro. Si se acaba el tiempo gana el segundo, aunque vaya perdiendo. cuanto dura: grupo_sprites_combate::tiempo; lo que se dibuja sale de duel_draw_time_left_001D6BD0.
- **436** `duel_draw_time_left_001D6BD0`: el tamano de la barra de tiempo: kHalfWidth y kHalfHeight. kFullTime tiene que ser el tiempo con el que empieza el forcejeo.
- **467** `duel_play_ending_001D62F0`: a que velocidad se resuelve: el paso de `step_at`. Lo da quien llama (combat_run_camera_intro_sequence_001D2980).
- **569** `combat_step_file_load_state_machine_003B27A0`: que archivo usa cada personaje: dato::archivos_lista_tecnicas, por su id de base (una variante usa la del original). cuantos renglones se ven (kVisibleEntries) y cuantos baja cada pulsacion (kEntriesPerRow, una tecnica entera). Como se reparten los textos: technique_text.
- **748** `hud_show_002924D0`: una pelea sin reloj en pantalla: aca, no mostrar hud_reloj_y_barras::reloj (el tiempo corre igual).
- **845** `hud_release_members_00292670`: un objeto nuevo del HUD se destruye aca: una fila mas en kMembers.

### `src/overrides/game/combat/combat_match_tasks.cpp`

- **92** `participant_copy_0027AFE0`: un dato nuevo de un participante que tenga que llegar a la partida se copia aca.
- **129** `match_construct_0027B330`: con cuanta vida y que factores de danio queda un lugar que nadie toca: kFullLife y clean::kOne.
- **173** `match_copy_settings_0027AEB0`: con que empieza cualquier partida, sea del modo que sea.
- **204** `match_state_00_create_battle_00279A20`: que personajes pueden tener charla previa: los de menos de kTalkers.
- **281** `match_state_02_introduce_fighters_00278E90`: saltear siempre la presentacion: MatchLoad::leave_state. MOD-HOOK: los botones que la cortan: kSkipButtons.
- **500** `match_check_pause_button_input_00277D20`: el boton de la pausa: kPauseButton. Quien la puede poner: `is_machine`.
- **604** `match_after_result_00276D50`: ofrecer continuar en cualquier modo: `offers_continue`.
- **643** `match_state_12_continue_002768F0`: continuar sin preguntar: `goes_on` siempre en true.

### `src/overrides/game/combat/combat_race_tasks.cpp`

- **106** `rival_director_one_attacks_at_a_time_00388D00`: cuantos rivales pueden atacar a la vez en la carrera: comparar `attacking` con ese numero en vez de con 0.
- **157** `rival_director_start_free_entries_00389010`: con que nivel pelean los que atacan en la carrera: kAttackRow (fila de ai_choose_parameter_row_0033EF60).

### `src/overrides/game/combat/combat_round_clean.cpp`

- **35** `match_active_fighters_settled_for_finish_0027A340`: que hay que esperar antes de cerrar la ronda: is_settled, por estado. Para cortar en el acto, que devuelva siempre true.
- **126** `battle_start_run_end_phase_0027C5A0`: para saltear la charla del final de la carrera, prender aca combate::fin_fase_6.
- **138** `battle_set_winner_and_loser_0027D250`: quien posa y quien queda en el piso: combate::ganador y combate::perdedor. El resultado de la partida no cambia (partida::tipo_fin).
- **169** `hud_clock_update_for_fighter_00333520`: como termina una carrera: kScriptEnd prende combate::saltar_entrada, que es lo que match_check_round_end_00279EF0 toma como haber llegado. el tiempo de la carrera: kSetClock, con los segundos en la propia instruccion (+8).
- **280** `battle_update_00281200`: el orden de un cuadro de pelea. Algo que tenga que ver el golpe de este cuadro va despues de combat_resolve_hit_objects_vs_fighters_0028B2A0. el Big Bang Attack abre su escena en battle_check_bba_hits_00281080; sin esa llamada pega sin escena.
- **482** `battle_dispatch_phase_00281640`: las fases del combate: kPhases, en el orden de fase_combate. Una fase nueva se agrega al final; con un numero de mas el combate no hace nada en ese cuadro. que hay que esperar para empezar a pelear: `pending`. Una carga nueva suma 1 mientras no termine.
- **615** `combat_reset_fighters_for_round_00280420`: donde empieza cada uno: stage_get_fighter_start_position_002AFA30, por escenario y equipo. Todos los de un equipo salen del mismo punto.
- **971** `match_state_09_win_or_lose_00276E20`: que musica suena al final segun el tipo de partida y quien juega: `duel` y `choose_winner` de VictoryPose (kWinMusic o kFailMusic). la pausa entre el festejo y el fundido: kPauseFrames (30 cuadros).
- **1257** `combat_compute_round_result_scores_003B4390`: que tan dificil es cada parcial: las tablas dato::puntaje_* (cinco escalones cada una). que suma da cada nota: dato::limites_nota_ataque, dato::limites_nota_defensa y dato::limites_nota_global. los puntos que da cada nota: dato::puntos_por_nota (30 a 1) y dato::puntos_por_nota_global (500 a 10).
- **1644** `match_state_01_load_002791C0`: que escenarios son de pelea comun y cuales de la carrera: la tabla dato::es_pelea_comun_por_escenario. MOD-HOOK: con cuanta vida empieza cada uno, hasta 200: `apply_settings`. quien puede compartir los modelos de otro: `find_twin`.
- **1787** `match_update_00279C50`: que pasa despues de una pelea sin ganador: `end_message`. MOD-HOOK: los carteles del estado 11: kMessage y kMessageOther (0 a 10, los de hud_tutorial_message_create_if_needed).
- **2050** `match_state_03_presentation_00278730`: cuanto se espera antes de mostrar el combate: kPauseFrames (2 cuadros). MOD-HOOK: el angulo de la camara: dato::semiangulo_camara_combate.
- **2582** `RivalLevels`: cuantos rivales pelean con el nivel del medio: kMiddleShare.
- **2666** `RivalFade`: que tan transparentes: kNearShare y kLeastOpacity. Desde donde: kMargin.
- **2903** `object_call_virtual_with_vec4_or_default_00280E30`: cuanto mas arriba del rival va la marca: kAbove (la altura crece hacia abajo).
- **3149** `match_build_combat_and_add_fighters_00278B00`: cuantos pelean y quien maneja a cada uno: los participantes de la partida (hasta kPlaces) y configuracion_partida::clase_control. la dificultad de la maquina: set_difficulty. El medidor lleno prohibido en el tutorial y la carrera: kGaugeFullForbidden.

### `src/overrides/game/combat/combat_round_tasks.cpp`

- **26** `match_check_round_end_00279EF0`: que es un K.O.: `everyone_down`, por equipo. Un equipo sin nadie tambien cuenta como caido. el tiempo agotado: `time_up`. Para jugar sin limite de tiempo, dejarlo siempre en false. Quien gana se decide en match_resolve_round_end_type_0027A0F0.
- **141** `match_resolve_round_end_type_0027A0F0`: quien gana cada pelea: `result`. El empate por tiempo es `score == 0`; el doble K.O., los dos sin vida. una regla para la carrera (llegar con menos vida, por ejemplo) va en la condicion de `reached_the_end`.
- **265** `match_record_round_end_result_values_00276B40`: lo que cuenta para el puntaje de la ronda: cosmo, danio recibido, veces que resucito y medidor del primer luchador, en ese orden.
- **323** `match_state_07_round_end_00277230`: la pausa entre el ultimo golpe y el resultado: dato::fin_ronda_espera (60). Cuenta desde que los dos estan quietos. adonde va la partida segun el resultado (pose del ganador, repetir, tiempo agotado): `next`, en el paso kStepFinish.
- **434** `match_set_winner_loser_from_teams_0027D160`: que musica suena al final: `a2`, que queda en combate::voz_final (1 WIN.ADX, 0 FAIL.ADX). La elige el estado 9 de la partida (match_state_09_win_or_lose_00276E20).
- **462** `combat_update_timer_with_periodic_sound_0027DFB0`: cuanto dura la camara lenta y que tan lenta es: dato::camara_lenta_duracion (180 cuadros) y dato::camara_lenta_escala (0,1). el velo: entre que cuadros aparece (dato::camara_lenta_velo_desde y camara_lenta_velo_hasta, 10 y 80) y cuanto tapa (camara_lenta_velo_opacidad, 0,65). el sonido: cada cuanto (dato::camara_lenta_sonido_cada, 20) y el volumen, que baja de 127 a la mitad (`volume`).
- **574** `match_state_04_prepare_round_002783C0`: el tiempo de la ronda: partida::tiempo, en segundos; con 0 el reloj se esconde y no hay limite. con que vida, cosmo y medidor empieza cada participante: su configuracion (kCosmo, kGauge, configuracion_partida::vida_inicial). La vida no pasa de kMaxLife. ventajas por participante: kDamageDealt y kDamageTaken son los factores de danio con los que empieza la ronda.
- **738** `match_step_end_fade_and_state_14_00276730`: salir sin anotar nada: no llamar a match_record_round_end_result_values_00276B40. El tiempo del fundido: dato::paso_fundido_pantalla.
- **849** `match_step_teardown_by_state_420_00276280`: lo que un mod haya creado para la pelea se suelta en kAnnounce (el combate todavia existe) o en kDeleteParts.
- **1015** `battle_phase_run_end_talk_0027BCB0`: que dice cada personaje: dato::voces_fin_carrera, un archivo por id. Solo hay cuatro (0 a 3): para que corra otro hay que elegirle voz aca. la linea de texto que se muestra: kLine. Con que se oscurece la imagen: dato::paso_fundido_pantalla.
- **1191** `battle_start_reborn_scene_0027DDB0`: a quien se le ofrece resucitar con la escena: `may_revive`. Hoy, a los ids menores que 29 que no tengan kNoScene. Sin escena: devolver 0 antes de escribir nada.
- **1238** `battle_start_bba_scene_0027F7B0`: aca empieza la escena de un Big Bang Attack (y de los agarres). Para que pegue sin escena, volver antes de escribir nada, como con kNoScenes. el danio con el que sale la escena: combate::escena_danio. De el sale tambien el medidor que gana el que ataca.
- **1349** `match_state_06_fight_00277400`: quien puede resucitar: `outcome`. Con Outcome::finish en lugar de los dos offer_*, nadie resucita. que nadie pierda, como en el tutorial: `is_tutorial` siempre en true. la velocidad de toda la pelea: el kOne de set_fight_time en los pasos 11 y 30.
- **1769** `match_state_05_entrance_00277F60`: pelear sin entrada: en el paso 0, dejar partida::paso en subpaso_partida::cierra_entrada sin mirar el recorrido. que recorrido se usa: camara_pelea::indice_colocacion_escena, el numero que recibe stage_build_point_array_from_table_entry_002ACED0.
- **2019** `combat_rate_fighting_style_003B4C50`: que se premia: dato::puntaje_medidor_final, puntaje_cosmo_ganado, puntaje_impulsos_atras y puntaje_retroceso; hasta que suma llega cada nota: dato::umbrales_rango_puntaje.

### `src/overrides/game/combat/combat_scene_clean.cpp`

- **550** `combat_run_camera_intro_sequence_001D2980`: cuanto dura el duelo y donde empieza la barra: BigBangStruggle::kDuelTime (300 cuadros; cambiar tambien kFullTime en duel_draw_time_left_001D6BD0) y kMiddle. cuanto vale apretar: BigBangStruggle::kPush por la fuerza de cada luchador (escena_cinematica_combate::fuerza_primero y fuerza_segundo). kWarmUp: lo que tardan en llegar a toda su fuerza. que cuenta como apretar: el metodo 208 del control; en first_pushes y second_pushes se puede cambiar por otra cosa (un ritmo, un boton solo, la maquina). el final: kResolveTime (cuanto se ve el golpe antes de tapar), kShakeUp y kShakeDown (el temblor de la camara) y kSlowMotion. el velo: kCoverSpeed, kUncoverSpeed y kLastCoverSpeed. Los sonidos: dato::forcejeo_sonido_comienzo, forcejeo_sonido_duelo y forcejeo_sonido_definido.
- **1092** `scene_reborn_run_sequence_001D0700`: cuanto tiempo hay para levantarse: RebornScene::kLongTime y kShortTime (cuadros). kHopeless: con cuantas resurrecciones encima ya no se puede (para que siempre se pueda, un numero enorme). cuanto vale cada boton: kPress y kPressHelp, por escena_cinematica_combate::fuerza_primero (sale del cosmo) y por dato::resurreccion_ayuda_por_vez. kFastest: el tope. que cuenta como apretar: el metodo 212 del control, o kButtons sin control propio; en read_buttons se puede cambiar por otra cosa. saltear la escena: escena_cinematica_combate::cancelada en 1 la termina en el acto (cuenta como que no se levanto, si forcejeo_en_curso esta en 0). musica y voces: kMusic, kFallenVoice, kUpVoice y las tablas dato::resurreccion_voces_* y resurreccion_frases_*. El velo: kCoverSpeed, kUncoverSpeed, kUpCoverSpeed y kDownCoverSpeed.
- **1558** `battle_phase_win_lose_scene_0027C640`: la musica del final: VictoryScene::kWinMusic y kFailMusic (numeros de archivo). Cual suena lo decide VictoryPose, con combate::voz_final. el cartel que sale: kFailSign, kWinSign, kPerfectSign (el ganador no recibio ningun golpe) y kPlainSign, en `celebrate`.
- **2282** `battle_phase_bba_scene_0027E360`: quien recibe el golpe y cuanto: `hit_after_struggle` y `hit_plain` (combate::escena_danio es el danio; kWonDamage, el factor si gano el que ataca). cuanto empuja cada uno en el forcejeo: `set_pushes`. MOD-HOOK: saltear la escena: el byte kSkipScene del combate (lo prende el tutorial). cuantos cuadros quedan a salvo al volver: kSafeTime. La camara lenta: kSlowFrom, kSlowTo y kSlowFrames.
- **2892** `combat_loading_screen_task_update_001D9A50`: cuanto tarda en aparecer: LoadingScreen::kFadeInTime (3 cuadros). MOD-HOOK: cuanto dura como minimo: kSoundsTime (240). los sonidos y sus ecos: la lista kSoundTable, kEchoes, kEchoDelay y kEchoFade. MOD-HOOK: los archivos: kPackFile (mas el idioma) y kNodesFile.
- **3302** `battle_phase_reborn_scene_0027D300`: cuanto cuenta cada boton: `set_push` (kPushFrom, kPushTo) y dato::resurreccion_ayuda_por_vez. MOD-HOOK: cuantas veces se cuenta como mucho: kMostTimes. los puntos por levantarse: kGetUpScore. MOD-HOOK: que pasa al volver segun se haya levantado o no: `place_fighters`.
- **3588** `scene_build_sprites_and_fades_001D7190`: el color del fondo: create_shade (naranja a amarillo). Cuanto lo oscurece el plano: kPlaneAlpha. Las luces: kAmbientLight y kLampLight. que textura usa cada elemento y donde va: choose_spot. Un elemento mas necesita agrandar kElements (el original pide memoria para ocho).
- **3770** `team_collect_fighters_nearest_to_point_0027FF80`: a quien se considera mas cerca: `distance_squared` (cuenta tambien la altura) y, para dejar afuera a alguno, `collect`.
- **3852** `combat_apply_area_hit_to_team_fighters_0027BA70`: a quien alcanza una onda: `visit`; que le hace: `strike` y `knock`.
- **3957** `fighter_reset_vectors_and_play_motion_0027B7C0`: donde queda cada uno al volver de una escena: `saved`, antes de copiar la matriz.
- **4203** `combat_update_cutscene_and_play_events_0027F5B0`: los sonidos y las voces de una escena: `play_sound`. La camara de una escena: `follow_view`.
- **4223** `object_reset_child_and_notify_0027B9C0`: el color del destello: kFlash y kGone.

### `src/overrides/game/combat/combat_scene_tasks.cpp`

- **64** `PromptPlace`: el lugar del aviso, kCentreX y kCentreY, y lo que mide al final, kSmallest.
- **83** `bba_prompt_missed_001D6D00`: cuanto dura: kShown y kFading.
- **853** `combat_update_cutscene_step_machine_001D1BB0`: cuando se puede contestar un Big Bang Attack: BigBangScene::kWindowTime (12 cuadros desde que lo marca el archivo de la escena) y kEarliest (desde cuando apretar lo pierde). quien contesta y con que: ask_rival, el metodo 204 del control (circulo; la maquina lo sortea). Para que nadie conteste, no llamarla; para que siempre haya duelo, go_to(next). que pasa segun quien gane el duelo: `rival_won`, en duel. kAttack sigue el ataque; kLoadTurn hace que el rival lo devuelva, con las escenas kTurnScene (se da vuelta) y kReturnScene (el ataque). que boton saltea una escena con voz: kSkipButtons. Los sonidos del aviso: dato::bba_aviso_sonido_antes y bba_aviso_sonido_a_tiempo. el final de la escena: en play, cuando pasa a kRelease. Los velos: dato::bba_sigue_velo_paso, bba_devuelve_velo_paso y bba_devuelve_velo_opacidad.
- **1351** `combat_load_scene_coroutine_001D4490`: que frase dice un personaje al entrar: choose_phrase, o escena_cinematica_combate::indice_entrada_forzado. No saltear el sorteo. cuando se puede contestar un Big Bang Attack: `may_answer` y `allowed`, en begin_attack. Cuanto dura la escena: set_duration. las voces de un personaje: voices, la tabla kVoicesByCharacter.
- **1688** `combat_construct_battle_from_params_00281ED0`: el angulo de la camara: dato::semiangulo_camara_combate, en set_cameras. El archivo de flujo de cada escenario (parece la musica): kMusicByStage, en finish. hasta que distancia se oyen los sonidos comunes, y cuanto se van a un costado (el divisor de audio_tasks.cpp, 21F410 y 21F580): kReachFight y kReachRace, en load_sound_bank.
- **1960** `combat_load_scene_files_coroutine_001D50F0`: que archivo de escenas usa un personaje: `file_of`, la primera palabra de su lista en kFilesByCharacter. MOD-HOOK: los archivos comunes: kSpritesFile y kDataFile.
- **1973** `cutscene_request_character_files_001D3940`: que archivos usa: en la lista de cada personaje (dato::archivos_escena_por_personaje), +4 y +8, y desde +40, uno por cada personaje que tenga enfrente (la lista es la del rival).
- **2254** `combat_restart_stream_from_file_00281900`: que musica suena en cada pelea: camara_pelea::archivo_flujo; lo pone combat_construct_battle_from_params_00281ED0. El volumen y la entrada: las dos ultimas llamadas de restart.
- **2267** `combat_create_sound_bank_00282630`: hasta donde se oyen los sonidos comunes: dato::sonidos_alcance_pelea y dato::sonidos_alcance_carrera.
- **2869** `combat_create_cameras_00282760`: la niebla de cada escenario: dato::tabla_parametros_camara (set_fog). El angulo de la camara: dato::semiangulo_camara_combate.

### `src/overrides/game/combat/combat_screens_tasks.cpp`

- **40** `loading_screen_open_001DA960`: que dibujos usa cada personaje: dato::personaje_de_los_dibujos_de_carga. Un personaje nuevo necesita que kCharacters sea mayor.
- **318** `duel_place_models_001D6A00`: la pose con la que empieza el duelo: kDuelMotion.
- **349** `duel_follow_bar_001D64B0`: que movimiento hace cada uno y desde donde esta por perder: kPushing, kLosing, kFirstLosing y kSecondLosing. cuanto se corren la camara y los luchadores: kMiddleFrame (el cuadro con la barra en el medio) y kFrames; el efecto del choque: kClashReach.
- **430** `duel_update_flash_001D6050`: el tamanio y el ritmo: kQuarter y kBeatLength (que tiene que ser el de duel_update_001D6720). Los efectos: kEffectNumbers.
- **850** `reborn_create_speaker_image_001D5A00`: donde va y de que tamanio: kRightEdge y kScale.
- **1033** `reborn_advance_stand_up_001CFD00`: cuanto cuesta levantarse: kHard (desde donde frena mas), kDragHard, kDragEasy y kFastestFall. Pasado kUp ya no frena. el aura crece en los cuadros de kAuraSteps.

### `src/overrides/game/combat/combat_stage_clean.cpp`

- **12** `broken_stage_piece_update_fall_and_land_00283900`: cuanto se hunde floja: kSink, por cuadro; cuanto dura asi: efecto_piezas_rotas::tiempo_restante (en 0, cae en el acto). como cae: velocidad, aceleracion y giro de la pieza, que se sortean al romperla; kDrag es cuanto conserva por cuadro del empuje de costado. donde termina: kFloor (la altura crece hacia abajo). Para que rebote, dar vuelta ahi la velocidad en vez de pasar a kGone. El ruido: kLandSound.
- **374** `stage_break_matching_pieces_random_motion_00283FA0`: con que fuerza sale: kPush. Cuanto tarda en caer: kReach y kPerUnit (mas cerca en altura del golpe, mas tarda). Cuanto se tuerce y gira: kTiltSpread y kSpinSpread. que efecto la acompania: kFallEffect. Para que no se rompa nada, volver al entrar.
- **411** `stage_get_fighter_start_position_002AFA30`: a que distancia empiezan: dato::distancia_inicial_equipos (40, de uno al otro). El centro y el giro de cada escenario: dato::vectores_por_escenario (28 bytes por fila).
- **480** `broken_piece_emit_periodic_random_effect_00283680`: cada cuanto sale la nube: kEvery (kPeriod es lo que se le descuenta al reloj). Cuanto se corre: kSide, kSideSpread y kRise. Que efecto es: kDust.

### `src/overrides/game/core_engine/core_engine_tasks.cpp`

- **6086** `maybe_FrameEndWait`: el hilo que hace las imagenes, que es el que espera cuando el equipo no llega (F-0290)
- **6125** `maybe_FrameEndWait`: lo mas que avanza el mundo en una imagen, en sesentavos de segundo. El juego usa 4; con un equipo que no llega y hace menos imagenes, lo que duran esos refrescos, para que no vaya mas lento (F-0290).

### `src/overrides/game/dialogue/dialogue_tasks.cpp`

- **709** `scene_volume_command`: volumen de voz (orden 0x23) y de musica (orden 0x22) en escenas: f12 = argumento del guion, 1.0 si no trae ninguno. cambiar ese 1.0 o multiplicar f12 antes de llamar sube o baja todas las escenas.
- **1968** `scene_command_14_play_sound_effect_001C3490`: efecto de sonido de una escena (orden 0x14): argumentos del guion = sonido (0), volumen (127 si falta) y balance (64 si falta).
- **2110** `scene_command_18_play_music_001C2FC0`: musica de una escena (orden 0x18): nombre de la pista (pasa a id con file_id_by_name_00154A70), modo (0 si falta) y fundido en segundos. cambiar el id que se pasa a scene_music_crossfade_to_new_track_001BA420 cambia que musica suena; el modo se guarda en reproductor+832.
- **6405** `scene_voice_play_on_alternate_channel_001BA270`: toca la voz de una escena: *a1 = id de archivo, que file_id_variant_00154200 cambia segun la voz elegida (gp-28964, tabla 0x4662D0). usa dos canales alternados (objeto+838); la voz anterior se funde y el volumen sale de objeto+860.
- **6958** `dialogue_char_width_lookup_001442E0`: letra (a1, 16 bits) -> glifo por busqueda binaria en la tabla 0x40B9C0 (0x40D120 si el bit 0 de a0+408 esta puesto). f0 = mitad del u16 +36 del registro del glifo (ancho usado en el texto); tocar aca cambia letras y separacion.

### `src/overrides/game/fighter/fighter_action_tasks.cpp`

- **15** `fighter_enter_attack_0200_00296E60`: empezar cualquier ataque comun: aca. Que cueste cosmo, que no gire hacia el rival (kFullTurn) o que arranque protegido van en esta funcion.
- **50** `fighter_enter_technique_00295510`: quien puede usar una tecnica: el grupo del personaje, su casilla en kTechniqueSlots (distinta de 0; la llena la carga del personaje) y luchador::tecnicas_bloqueadas. Un costo de cosmo o de medidor va despues de esas tres preguntas.
- **127** `TechniqueReturns`: las tecnicas quitan vida aunque se bloqueen: ataque_quita_vida_en_guardia se pone en 1 en cada cuadro. En 0, se bloquean como un golpe comun.
- **172** `fighter_enter_bba_0800_00292B50`: quien puede lanzarlo: luchador::bba_personaje distinto de -1, luchador::tecnicas_bloqueadas en 0 y que la camara no este ya en otro Big Bang Attack. Lo que cuesta no se cobra aca; se anota el cosmo que tenia en estado_luchador::cosmo_al_iniciar_bba.
- **262** `fighter_enter_vanish_0B00_00293E80`: quien se desvanece en lugar de quedar en el piso lo decide quien la llama; lo que se borra al empezar esta en fighter_reset_after_vanish_00293EE0.
- **389** `fighter_dispatch_action_0029E7C0`: que rutina atiende cada accion: kActionRoutes. Una accion que no esta en la tabla no hace nada: para agregar una, ponerla al final.
- **501** `bba_charge_tick_00292D80`: que tan rapido se carga: f13 (la pone fighter_update_0029FC50; con el efecto 7, mas rapido), y los segundos de cada nivel en dato::bba_segundos_por_nivel. que la carga no se pierda al soltar el boton: no llamar a clear_charge cuando vence kChargeReleased.
- **576** `fighter_reset_after_vanish_00293EE0`: que pasa cuando uno de los que se desvanecen ya no esta: aca, al final. kEndsRace es lo que cierra la carrera.
- **628** `fighter_update_vanish_0B00_00293DB0`: cuanto tarda en desvanecerse: kFrames.
- **669** `fighter_can_cancel_technique_00296EF0`: quien puede cortar una tecnica: sin la pregunta del medidor, todos. Las acciones que se pueden cortar son la lista de is_one_of.
- **699** `fighter_set_action_0029E440`: enterarse de que un luchador cambia de accion: aca, con la vieja en luchador::accion (antes de `is_attack`) y la nueva en `action`. lo que una accion nueva reinicia: la lista de abajo. Para que algo dure entre acciones, sacarlo de ahi.

### `src/overrides/game/fighter/fighter_clean.cpp`

- **323** `fighter_status_reset_hit_stop`: valores de fabrica del freno del golpe (hit stop): escala en 0x4700A0 y duracion en 0x4700A8; lo deja apagado. un ataque puede fijar luego otros valores en estado_luchador::ataque_freno_escala y ataque_freno_duracion.
- **512** `fighter_starting_gauge_002B37B0`: el medidor inicial de cada personaje: dato::medidor_inicial_por_personaje (0 los de bronce, 500 los dorados, 750 Saga, 333 Sagitario, 250 Marin, Shaina y el 20, y 0 del 21 al 23).
- **530** `gauge_factor_by_stage_002B38A0`: que tan rapido se llena el medidor en la carrera: kFactors, uno por escenario.
- **960** `StatusCopy`: lo que un luchador conserva al pasar de un estado a otro. Un dato nuevo del estado que tenga que viajar con el va aca.
- **1338** `fighter_status_reset_attack_002B4D00`: valores de fabrica de un ataque: lo que un golpe no define queda asi (write_default_attack).
- **1351** `fighter_status_initialize_fields_and_gauges_002B4BD0`: vida maxima con la que nace un luchador (100.0).
- **1402** `fighter_status_dead_time_below_limit`: cuanto tiempo hay para resucitar: dato::limite_tiempo_sin_vida.
- **1418** `fighter_status_gauge_will_fill`: cuando se da por lleno el medidor: dato::medidor_maximo (1000), el mismo que mira fighter_status_gauge_is_full_002B3D40.
- **1436** `fighter_status_cosmo_level_reaches_470050`: nivel de cosmo que se pide: dato::umbral_nivel_cosmo. Es un decimal: 1.5 pide lo mismo que 2.
- **1449** `fighter_status_set_effect_002B3CE0`: duracion de cualquier efecto: f12. Una duracion negativa lo deja puesto hasta que alguien lo apague (fighter_status_clear_effect_002B3C30).
- **1469** `step_effect_timers`: cuantos efectos de estado hay: kEffects (la tabla estado_luchador::efectos llega justo hasta factor_danio_infligido). Un efecto dura mientras la cuenta no baje de 0.
- **1509** `step_timer_288`: para que el medidor suba en el acto, que devuelva 1 siempre que medidor_pendiente no sea 0.
- **1598** `fighter_status_set_cosmo_002B4580`: el tope del cosmo: kMost (200).
- **1647** `defense_factor_by_cosmo_level_002B3710`: cuanto pesa el cosmo en el danio: las tablas dato::danio_factor_defensa_cosmo y dato::danio_factor_ataque_cosmo, un decimal por nivel (de 0 a 4).
- **1651** `cosmo_gain_by_gauge_level_002B3750`: que el cosmo suba mas rapido con el medidor cargado: la tabla dato::cosmo_factor_por_nivel_medidor, un decimal por nivel (de 0 a 6).
- **1655** `gauge_factor_by_character_002B3770`: que tan rapido llena el medidor cada personaje: la tabla dato::factor_medidor_por_personaje, un decimal por personaje.
- **1707** `free_revive_gauge_002B3860`: el premio de resucitar gratis: los cuatro numeros de gp_::medidor_por_revivir.
- **1772** `fighter_status_set_gauge_count_levels_002B40B0`: fija el medidor en un valor exacto (0 a dato::medidor_maximo) sin factores.
- **2013** `bba_charge_set_held_00292F80`: poder retomar la carga despues de soltar el boton: no mirar kChargeReleased.
- **2035** `fighter_is_not_being_hit_00292AA0`: hasta cuando sigue un combo en pantalla: aca, sacar o agregar un estado.

### `src/overrides/game/fighter/fighter_command_clean.cpp`

- **788** `ScriptCommand`: que hace cada comando: ScriptCommand::run. Un comando propio va ahi, con un numero desde 119 (hoy hacen lo mismo que el 0). el danio que trae cada golpe del guion: damage. dato::cosmo_por_intentar_golpe es el cosmo que da atacar aunque no conecte (hoy 0). empuje, tambaleo y freno del golpe: knockback y hit_stop. Que un golpe pase la guardia: part_hits (kUnblockableHit). cuanto alcanza cada parte que pega: part_size (escala) y part_place (desplazamiento). en que situaciones se puede atacar: attack_on_input e input_and_count (las listas de estado_accion). destello, sonidos y estado alterado de un golpe: hit_spark, kHitSound, kHitFighterSound y ailment. el golpe de lo que se lanza (danio, empuje, tamanio, guardia): los comandos kThrown*, que llenan luchador::parametros_guion. que un ataque siga distinto si conecto o no: jump_if (kJumpIfHit y kJumpIfMissed). camara lenta de un ataque: time_scale. Opacidad del luchador: opacity. primeros planos y temblores de los ataques: closeup, closeup_slowdown, closeup_value y camera_shake. ventanas de botones dentro de un ataque: open_window. Que con cosmo se acierten solas: dato::umbral_nivel_cosmo y kCosmoWindow. cuanto cosmo cuesta o da un ataque: cosmo (y el efecto que lo abarata, kHalfCosmoCost). que un movimiento atraviese al rival o no ceda: push_priority. voces y sonidos de los ataques: voice, random_voice, fighter_sound y sound. que efecto sale y donde: effect_at_fighter, effect_at_body y effect_at_point (kPoints: un punto del cuerpo por comando).

### `src/overrides/game/fighter/fighter_contact_clean.cpp`

- **202** `fighter_guard_contact_002A4740`: guardia: cada tipo de bloqueo es una funcion de GuardContact; vida que se pierde al bloquear en chip_damage; el efecto 17 (kEffectNoGuard) hace que solo sirva la guardia justa; que se bloquea, se rompe o es justa lo decide fighter_guard_impact_0029B1C0.
- **400** `fighter_start_hit_reaction_002A5C80`: aturdimiento: que tambaleo da cada codigo de golpe en HitReaction::kByCode, y segun la parte tocada en kByPart. destello en spark, sonidos en sounds, freno del tiempo de la victima en slow_time.
- **696** `fighter_receive_contact_002A4200`: reglas de impacto: resolve_by_state decide que pasa en cada estado de la victima; un estado nuevo o una inmunidad van aca. a quien se puede agarrar, en grab_by_state; que golpes hacen volar a alguien en el aire, en kLaunching.
- **738** `fighter_dispatch_heavy_hit_reaction_0029A7B0`: golpe fuerte: a cada tambaleo (acciones 0x300 a 0x30A) la tabla dato::tabla_filas_ids_768 le da un codigo y las dos velocidades; que hace cada codigo esta en kThrownReactions. Un codigo que no este ahi (0 en el disco) es el desplome.
- **859** `fighter_update_guard_hit_0110_0029AE20`: cuanto dura el golpe en guardia: tiempo_sin_control, que carga fighter_guard_impact_0029B1C0 con dato::guardia_tiempo_sin_control (16). aca no se mira ningun ataque ni salto: cancelar el bloqueo antes de tiempo se agrega antes de comprobar `stunned`.
- **889** `fighter_update_just_guard_0111_0029ACB0`: contraataque: lo unico que corta la guardia justa es fighter_enter_bba_0800_00292B50. Otro ataque se agrega al lado, al principio. cuanto dura la accion: kDuration. El tiempo sin control es aparte: dato::guardia_justa_tiempo_sin_control (8).
- **1368** `combat_resolve_hit_objects_vs_fighters_0028B2A0`: que pega con que: `cross_pair` (dos golpes con el cuerpo no se cruzan). MOD-HOOK: que reaccion provoca un golpe: kStandingCode y kAirCode del objeto que pega. golpes de varios toques: `already_touched` es lo que impide que el mismo objeto pegue dos veces en un cuadro.
- **1578** `collision_resolve_object_clash_by_level_0028AE40`: quien le gana a quien cuando chocan dos tecnicas: las comparaciones de as_weak, as_medium y as_strong.

### `src/overrides/game/fighter/fighter_contact_tasks.cpp`

- **30** `fighter_check_hits_002A40E0`: filtro de contactos: aca se decide si el luchador puede recibir (tiempo_invulnerable) y que partes cuentan (kPartsThatReceive).
- **85** `fighter_try_receive_contact_from_source_002A3E70`: golpes sueltos: filtro de contacto (invulnerable, parte o clase que no recibe) y empuje que se le copia a la victima.
- **152** `fighter_copy_position_and_set_status_002A3FC0`: empuje y estado alterado del golpe cuerpo a cuerpo: aca pasan del ataque a la victima (take_push).
- **204** `fighter_apply_contact_cosmo_time_scale_0029F7F0`: cosmo por pegar: dato::cosmo_por_golpe y dato::cosmo_por_tecnica (parte del danio base; se bloquee o no el golpe). guardia justa: medidor que gana la victima y freno del atacante (dato::guardia_justa_freno_*).
- **341** `fighter_hit_window_00295680`: que una ventana se acierte con cualquier suceso: `expected` siempre en true.
- **612** `combat_register_object_in_kind_slot_0028BD40`: que algo no pegue ni reciba golpes: no anotarlo aca (y no llamar despues a remove_object_from_202_table_0028BCE0).
- **633** `combat_register_object_and_set_fields_0028CCD0`: el tamanio de los golpes sueltos: `radius`.
- **734** `collision_dispatch_pair_by_kind_0028CA20`: la prueba de contacto entre dos golpes, o entre un golpe y un cuerpo: contestar 0 para que se atraviesen.

### `src/overrides/game/fighter/fighter_control_clean.cpp`

- **105** `fighter_control_check_command_request_002B2030`: lectura de comandos para encadenar golpes y tecnicas: que comandos se prueban y en que orden, dato::lista_comandos_control (15 de 16 bits). Que cuenta como cada uno, kCommands (fighter_control_tasks.cpp).
- **137** `pad_apply_shortcut_button_combos_002AC340`: que da cada boton combinado: kGives.

### `src/overrides/game/fighter/fighter_control_tasks.cpp`

- **49** `fighter_control_can_accept_input_002B14F0`: cuando un luchador le hace caso al control, jugador o maquina: el tiempo sin control es luchador::tiempo_sin_control. Para dejar quieto a uno solo, control_luchador_base::bloqueado.
- **96** `fighter_control_process_input_002B3380`: botones de cada jugador, en el orden en que se atienden: soltar al rival, cambiar de rival, resucitar (los dos de `button::kRevive*` a la vez y sin guardia), la accion en curso, y cortar una tecnica con el medidor lleno. Un boton nuevo que valga siempre va antes de la accion en curso.
- **255** `fighter_control_update_pad_and_ai_002B13F0`: quien maneja a cada luchador: kUpdate es fighter_control_process_input_002B3380 en el control del jugador y otra en el de la maquina. Para darle un luchador a otro (red, repeticion, maquina propia), cambiar aca que metodo se llama. Para llenar un mando, antes de esa llamada.
- **353** `fighter_control_dispatch_by_fighter_action_002B0F20`: que se puede hacer durante cada accion: kActionInputs. Para que una accion nueva le haga caso al control, agregarla ahi con el metodo de otra que responda igual. Los metodos salen de la tabla virtual de cada control: el del jugador es dato::tv_control_peleador y la maquina tiene la suya.
- **424** `fighter_control_check_command_input_002AC690`: que cuenta como cada comando: kCommands. Un comando nuevo va ahi con una de las reglas; sus bits, en `command`.
- **567** `fighter_control_try_technique_input_002B2AB0`: que comando saca cada tecnica: boton sostenido, 0x803; guardia + boton, 0x802; adelante + boton, 0x804; boton solo, 0x805. El orden es la prioridad. Cuanto hay que sostenerlo: dato::tecnica_boton_sostenido (128 cuadros). La 0x801 sale de la embestida y la carrera.
- **677** `fighter_control_try_dash_input_002B2CE0`: entrada a la embestida: que direccion lleva a cual (kDashes); con ninguna de las tres, o sin rival, es hacia adelante. Cada fighter_enter_dash_* decide si puede. Para prohibirla, control_peleador::impulso_bloqueado.
- **764** `fighter_control_try_step_input_002B2EB0`: entrada a los pasos: que direccion lleva a cual (`steps`). La accion de `current` esta en los datos y la que se pone, en cada fighter_enter_step_*: si se cambia una sola, el paso vuelve a empezar en cada cuadro. kBlend es la mezcla al soltar la palanca.
- **1010** `fighter_control_guard_or_idle_input_002B2250`: soltar la guardia: dato::guardia_tiempo_minimo (10 cuadros) es lo menos que dura. Lo miran igual el jugador y la maquina.
- **1015** `fighter_control_handle_aura_guard_idle_002B28A0`: prioridad de lo que se puede hacer de pie: el orden de los pasos de guard_or_idle. El primero que sale anula los demas.
- **1095** `fighter_control_guard_and_step_input_002B26C0`: con que se corta un paso: el orden de guard_then_move. Los pasos los elige fighter_control_try_step_input_002B2EB0.
- **1112** `fighter_control_handle_run_input_chain_002B2530`: entrada a la carrera: exige haber embestido hacia adelante y mas de dato::embestida_cuadros_hasta_carrera (10), tanto de accion como de boton sostenido. Tecnica de la embestida (0x801): cuanto dura la oportunidad lo dice dato::umbral_tiempo_accion_corto.
- **1216** `fighter_control_handle_run_stop_input_002B23D0`: frenada: se frena al soltar el boton de la embestida. Para que la carrera termine sola, preguntar aca por luchador::tiempo_accion.
- **1305** `fighter_control_try_enter_revive_002B1B30`: entrada a resucitar: sin la guardia, los dos botones apretados y por lo menos uno recien apretado; el luchador tiene que tener luchador::puede_resucitar. La misma condicion esta en fighter_control_process_input_002B3380: si se cambia una, cambiar la otra.
- **1360** `fighter_control_try_enter_idle_002B1E60`: cuando se deja de cargar cosmo: ese tiempo minimo y la mezcla con la que vuelve a quieto, dato::mezcla_reposo_ia (8 cuadros).
- **1390** `fighter_control_apply_camera_relative_move_002B30E0`: movimiento libre relativo a la camara: kDeadZone es cuanto hay que mover la palanca para que cuente. El giro de este cuadro lo pone quien llama (1,0 = de una vez, como en la embestida sin rival). Para controles fijos, reemplazar `camera_angle` por un angulo constante.
- **1561** `fighter_control_consume_pending_event_002B1860`: que hace sin mando un luchador al encadenar golpes: control_eventos_base::accion_pendiente (1 y 2: los dos botones de `command`) y control_eventos_base::evento_pendiente (0xFFFF = ninguno). Con anotarlos alcanza: el guion los pide solo.
- **1611** `player_control_free_move_002B3260`: control del movimiento libre: que accion corresponde a cada inclinacion de la palanca. dato::umbral_palanca (0,8) separa caminar de correr: con 0 corre siempre; con mas de 1, camina siempre. Hacia donde va lo pone fighter_control_apply_camera_relative_move_002B30E0.
- **1706** `control_take_fighter_002B1670`: cambiar quien maneja a un luchador (jugador o maquina) en medio de la pelea: llamarla con el control nuevo.
- **1749** `fighter_control_lying_input_002B1D90`: levantarse antes apretando botones: dato::tendido_acorta_por_boton, en cuadros por cada vez que se aprieta (0 en el juego).
- **1802** `player_control_take_fighter_002B35C0`: que otro mando maneje a un luchador: llamarla con el numero de mando en a2.
- **1858** `player_control_attack_input_002B2190`: con que se puede cortar un golpe normal: las dos preguntas de aca, en ese orden.
- **1897** `player_control_technique_3_input_002B1F30`: que pide la version cargada de la tecnica 3: el nivel de cosmo y dato::tecnica_3_boton_sostenido.
- **1926** `player_control_ask_recovery_002B1C60`: con que se pide recuperarse al caer: los comandos que miran las dos funciones a las que llama, con el boton de la embestida.
- **1949** `player_control_vibrate_002B1C00`: apagar o cambiar la vibracion de la pelea: aca pasa toda la que pide un luchador.

### `src/overrides/game/fighter/fighter_damage_tasks.cpp`

- **34** `fighter_compute_damage_002A5AF0`: formula del danio; la usan el golpe normal, el directo y el bloqueado, y el cosmo que ganan los dos sale de este resultado. los numeros estan en dato::danio_* (combos: danio_factor_golpe_seguido y danio_piso_golpes_seguidos).
- **112** `fighter_take_chip_damage_002A4F80`: danio al bloquear: la parte de vida es dato::vida_perdida_en_guardia; el cosmo del defensor, dato::cosmo_por_danio_en_guardia.
- **236** `fighter_take_direct_hit_002A51D0`: golpe directo: cosmo de la victima en dato::cosmo_por_danio_directo; danio que vuelve al atacante en dato::danio_devuelto_efecto_5.
- **306** `fighter_add_hp_002A5340`: suma y quita de vida (f12, en % de vida): tope en kMaxLife y piso opcional en kLeastLife; tambien lleva el danio acumulado.
- **369** `fighter_status_set_effects_from_bits_002A7940`: que bandera enciende cada efecto (1 a 14) esta en la tabla kFlags; el 5 y el 8 los miran las funciones de danio.
- **418** `fighter_apply_gauge_gain_002940A0`: medidor que gana el que pega; f14 multiplica lo que se suma a medidor_pendiente.
- **450** `fighter_update_cosmo_002B43A0`: toda ganancia y gasto de cosmo pasa por aqui (tope en kMaxCosmo; niveles en dato::umbrales_nivel_cosmo).
- **513** `fighter_status_add_gauge_002B3D70`: llenado del medidor (factores en gauge_factor_by_character_002B3770; escalones en dato::umbrales_nivel_medidor).
- **597** `fighter_status_initialize_gauges_002B49A0`: valores con los que empieza cada ronda (vida, cosmo, medidor y factores de danio).
- **671** `advance_timer_002A6580`: cada cuanto suena el aura del medidor lleno: kPeriod. Que sonido: kAuraSound.
- **726** `fighter_tick_effect_status_scaled_dt_002A6E50`: cuanto frenan los efectos 10, 11 y 15: dato::escala_tiempo_efecto_*. El 11 le gana al 10 y el 15 se suma a cualquiera de los dos.
- **783** `fighter_empty_cosmo_after_bba_00292CA0`: cuanto cosmo le queda a la victima de un Big Bang Attack: 0, o kHalfCosmo con el efecto 4.

### `src/overrides/game/fighter/fighter_effects_clean.cpp`

- **69** `fighter_spawn_effect_at_matrix_002A1750`: un efecto en el lugar que uno quiera: llamar a esta con una matriz (ver fighter_spawn_ground_impact_002A0FD0). a2 es el indice, no el numero de los ataques (kEffectIndices).
- **106** `fighter_spawn_ground_impact_002A0FD0`: que tan grande es la onda segun el personaje: kLarge para los de siempre (ids 0 a 28), kSmall para los que siguen. Es solo dibujo.
- **156** `fighter_spawn_effect_at_point_002A1320`: que efecto sale lo dice el comando (kCommandEffect); de que punto, quien llama (ScriptRun::effect_at_point, en fighter_command_clean.cpp).
- **288** `fighter_spawn_node_contact_effect_002A18F0`: que chispa deja cada golpe no se elige aca sino en el ataque (estado_luchador::ataque_efecto); aca, donde queda.

### `src/overrides/game/fighter/fighter_ground_clean.cpp`

- **12** `fighter_enter_ground_hit_0502_00297640`: impacto fuerte contra el suelo: movimiento (kMotion), sonido (kSound), voz (kVoice) y vibracion (dato::vibracion_golpe_suelo_fuerte). Un danio al caer va al principio, llamando a change_life_method con f12 negativo. Para que rebote, poner vel_y negativo en lugar de la velocidad en cero.
- **156** `fighter_update_lying_00297160`: cuanto queda en el piso: luchador::tiempo_tendido, que suman los golpes (dato::tiempo_tendido_por_danio, tiempo_tendido_por_distancia y tiempo_tendido_maximo, 40 cuadros). Los efectos que frenan al luchador no lo alargan: corre con luchador::dt. pegarle en el piso: quitar la llamada a protect(). Levantarse antes con un boton: poner `over` en verdadero despues de count_down. levantarse: get_up() elige accion, movimiento y voces; una proteccion al levantarse va ahi (luchador::tiempo_invulnerable).
- **364** `fighter_apply_bba_hit_reaction_00297940`: final de un Big Bang Attack: que codigo da que reaccion esta en kAirborneReactions (fighter_stagger_airborne_tasks.cpp, codigos 1 a 8, 21 y 22) y en BbaHitReaction::kStaggers (codigos 9 a 17). Para cambiar el impulso de todos, set_speed().
- **398** `fighter_enter_standing_defeat_0602_0029E250`: perder de pie: movimiento kMotionDefeat, con kBlend cuadros de mezcla. Una segunda oportunidad (seguir con un poco de vida) va antes de preguntar `alive`.
- **466** `fighter_get_ground_point_or_origin_002A3190`: donde aparecen los efectos que van en el piso (polvo, ondas): este punto.
- **576** `fighter_snap_ground_update_matrices_002A3B70`: desde donde y hasta donde busca el piso: kAbove (30 arriba) y kBelow (100 abajo). Con plataformas una encima de otra, buscar la mas cercana en land_on_first_floor. a que altura queda: land(). Para que flote, restarle a la altura de kHit (la altura crece hacia abajo).
- **600** `fighter_update_ground_shadow_transform_002A14D0`: el tamanio de la sombra: kSmallest, kLargest y kUnit (la separacion que da el tamanio 1). Cuanto se levanta del piso: kLift.
- **963** `fighter_update_foot_ground_ik_002A1CD0`: que tan rapido acompania el piso: kFollow (0,17 de lo que falta por cuadro). Hasta que escalon: kMaxRaise (4). desde donde y hasta donde busca el piso cada pie: kAbove y kBelow. A que distancia cuenta como apoyado (pasos, polvo): kNear2, al cuadrado. que personajes lo usan: `group`. Un modelo nuevo tiene que tener las piernas en los huesos de dato::huesos_de_las_piernas. kHold2 clavaria el pie donde piso, pero no hace nada: kHeldPoint se borra al empezar cada cuadro (feet_forget_ground_002A2460).
- **1201** `fighter_collide_stage_cell_triangles_002A36F0`: que tan rapido toma la luz del escenario: kLightShare. Hasta donde se busca el piso para la sombra y los efectos: kDownTo.
- **1421** `fighter_update_stage_cell_collision_002A3200`: hasta donde se puede caminar en cada escenario y a que altura se lo da por caido: la tabla dato::limites_por_escenario. En el disco x y z van de -1000 a 1000 casi siempre: a los bordes de verdad los pone el choque con las paredes. que tan rapido baja al dejar de pisar: kFallPerFrame y kFastestFall. Para un escenario con precipicios, cambiar rescue_from_above y put_at_start.
- **1502** `fighter_spawn_dust_cloud_00299570`: cuanto polvo levanta: kPuffs; que tan repartido: kSpread. A que distancia rompe el escenario: kBreakRadius.
- **1718** `fighter_solve_two_joint_ccd_ik_002B4DB0`: cuando se da por vencida: kFarAway. Los intentos, la tolerancia y los limites los pone quien llama (FeetOnGround::bend_leg).

### `src/overrides/game/fighter/fighter_ground_tasks.cpp`

- **18**: quedar tendido: aca empieza. Para que se levante enseguida, poner luchador::tiempo_tendido en 0; para que quede mas, subirlo.
- **44** `fighter_update_ground_hit_00297490`: proteccion en el golpe contra el suelo: kInvulnerable se renueva en cada cuadro, menos en el 0x504, que se puede seguir pegando. rebote contra el suelo: va cuando `finished` es verdadero, en lugar de quedar tendido.
- **95** `fighter_try_ground_recovery_00298100`: recuperacion al caer: bajar dato::tiempo_accion_recuperacion permite recuperarse antes; vale para jugador y maquina. para que cueste cosmo o medidor, mirarlo donde se compara `asked`, antes de entrar a la recuperacion.
- **156**: proteccion al recuperarse: dato::recuperacion_1_tiempo_invulnerable y recuperacion_2_tiempo_invulnerable (10 cuadros cada una). Solo la sube: si ya tenia mas, queda la que tenia. En 0, la borra.
- **194**: cuanto dura la recuperacion: con dato::recuperacion_1_cuadros_al_terminar y recuperacion_2_cuadros_al_terminar mas altos termina antes.

### `src/overrides/game/fighter/fighter_guard_tasks.cpp`

- **68** `fighter_enter_guard_010F_0029B740`: entrada a la guardia: cuanto dura la ventana de la guardia justa (dato::guardia_justa_ventana, 16 cuadros) y la pausa hasta poder abrir otra (dato::guardia_justa_pausa, 8). Los descuenta fighter_tick_just_guard_timers_002A4B90. Quien no puede cubrirse: kEffectNoGuard.
- **133** `fighter_update_guard_010F_0029AFA0`: sosten de la guardia: que la termina (control bloqueado, reloj en cero, Big Bang Attack, falta de suelo) y con que mezcla vuelve a quieto. el tiempo cubierto se suma al registro de la pelea ya frenado por los efectos 10, 11 y 15 (dato::escala_tiempo_efecto_*).
- **248** `fighter_try_enter_just_guard_0029B410`: quien puede hacer guardia justa: el grupo 0 son los ids menores que 29. Las condiciones estan en JustGuardCheck.
- **299** `fighter_enter_just_guard_0111_0029B590`: lo que da una guardia justa: freno, tiempo sin control, invulnerabilidad, cosmo y puntos, en dato::guardia_justa_*, cosmo_por_guardia_justa y puntos_por_guardia_justa. Con guardia_justa_ventana_repetir mayor que 0, los golpes que siguen son guardia justa sin volver a apretar.
- **352** `fighter_guard_impact_0029B1C0`: resultado de un golpe contra la guardia: que tipo de bloqueo la rompe (kBreaksGuard) y el efecto que la hace irrompible. el empuje al bloquear lo recorta scale_horizontal_velocity_after_002A61C0_002A6150; el tiempo sin control es dato::guardia_tiempo_sin_control. el medidor y el danio al bloquear no se tocan aca: los da fighter_take_chip_damage_002A4F80 (lo llama GuardContact::chip_damage).
- **446** `fighter_enter_guard_break_0112_0029ABC0`: guardia rota: sonido, movimiento (kMotion) y cuanto queda invulnerable (dato::guardia_rota_tiempo_invulnerable, 2 cuadros). Pasado ese tiempo se le puede pegar hasta que termine el movimiento. Que ataques la rompen lo decide fighter_guard_impact_0029B1C0.
- **486** `fighter_update_guard_break_0112_0029AB00`: recuperacion de la guardia rota: dura lo que dura su movimiento (animacion_terminada), no hay un tiempo aparte ni boton que la corte. La mezcla con el movimiento de quieto es dato::guardia_rota_mezcla_reposo.
- **530** `fighter_tick_just_guard_timers_002A4B90`: relojes de la guardia justa: la ventana corre siempre; la pausa se queda quieta mientras se cubre y se borra al recibir un golpe en guardia. los efectos 10, 11 y 15 los hacen correr mas lento (dato::escala_tiempo_efecto_*): al frenado le dura mas la ventana.

### `src/overrides/game/fighter/fighter_hit_clean.cpp`

- **357** `fighter_take_hit_002A5430`: resolucion del golpe normal: cada paso es una funcion de TakeHit y se puede cambiar por separado. tiempo tendido en dato::tiempo_tendido_*; danio de cada Big Bang Attack en dato::danio_bba_por_personaje (base y uno por variante).

### `src/overrides/game/fighter/fighter_input_tasks.cpp`

- **143** `fighter_check_input_level_reaches_13_002A9B10`: con cuanta fuerza hay que apretar para que valga: kEnough.
- **311** `fighter_read_stick_or_dpad_vector_002AAAE0`: que la cruz mueva como la palanca: kDirections.
- **372**: controles fijos, sin mirar la camara: contestar siempre con facing_right y facing_left.
- **502** `fighter_scan_command_list_with_masks_002A9910`: que tan atras se perdona un comando: ButtonsWanted::kFrames (20 cuadros, lo que guarda el historial: solo se puede bajar).
- **767** `combat_init_pad_button_bit_maps_002AC4B0`: cambiar los botones de la pelea: despues de esta, la fila de cada mando se puede escribir a gusto (24 bytes; las columnas, en clean::pad_column).

### `src/overrides/game/fighter/fighter_movement_clean.cpp`

- **12** `fighter_enter_idle_0100_0029DE50`: lo que se reinicia al quedar quieto: la velocidad, el tiempo tendido, la duracion del tambaleo, los golpes seguidos y los apoyos. Para conservar el envion al soltar la palanca, no copiar la velocidad en cero (kStill).
- **96** `near_target`: a que distancia frenan los ids 29 en adelante, corriendo libre y en la carrera: kNearSquared, el cuadrado de 30 unidades, fijo en el codigo.
- **217** `fighter_update_free_run_0102_0029D6E0`: velocidad de carrera: FreeMovement::begin deja luchador::escala_tiempo en 1 en cada cuadro. Es el tiempo propio del luchador: con otro valor despues de esa llamada todo lo suyo corre mas rapido o mas lento, la carrera incluida.
- **263** `fighter_update_step_0029D0A0`: velocidad del paso: FreeMovement::begin deja luchador::escala_tiempo en 1 en cada cuadro. Es el tiempo propio del luchador: con otro valor despues de esa llamada todo lo suyo corre mas rapido o mas lento, el paso incluido. seguir al rival durante el paso: la ultima llamada lo gira. Sin ella, el paso no corrige hacia donde mira. esquivar: aca no se da invulnerabilidad. Para darla, subir luchador::tiempo_invulnerable (clean::extend_invulnerable).
- **479** `fighter_enter_dash_forward_0107_0029CCA0`: velocidad de la embestida: aca no hay ninguna; el movimiento es el 50, y lo que avanza parece salir de esa animacion. luchador::escala_tiempo queda en 1 al entrar (reset_time_scale) y no se vuelve a tocar: con otro valor despues de esa llamada, toda la embestida corre mas rapido o mas lento. invulnerable al embestir hacia adelante: no tiene. Para darsela, llenar `sideways.invulnerable_time` y `sideways.protection`. cada cuanto se puede embestir: dato::tiempo_minimo_de_embestida, 32 cuadros para cada direccion.
- **493** `fighter_enter_dash_back_0108_0029CA60`: esquivar hacia atras: dato::embestida_atras_tiempo_invulnerable (8 cuadros). El movimiento es el 60.
- **504** `fighter_enter_dash_side_down_0109_0029C5E0`: esquivar hacia un costado: dato::embestida_lateral_tiempo_invulnerable (8 cuadros), el mismo para los dos lados. El movimiento es el 80.
- **528** `fighter_enter_run_010B_0029BF40`: velocidad de la carrera: aca no hay ninguna; el movimiento es kMotionRun (51) o kMotionFreeRun (90), y lo que avanza parece salir de esa animacion. cuanto gira hacia el rival al empezar: kFull, de una vez, si el coseno con el rival llega a kMinimumCosine (0,25).
- **612** `fighter_update_run_010B_0029BC30`: velocidad de la carrera: reset_time_scale deja luchador::escala_tiempo en 1 en cada cuadro. Es el tiempo propio del luchador: con otro valor despues de esa llamada todo lo suyo corre mas rapido o mas lento, la carrera incluida. que frena la carrera: cada brake_if. Para que dure un tiempo maximo, agregar uno con luchador::tiempo_accion.
- **732** `fighter_velocity_rotate_toward_rival_002A61C0`: direccion y fuerza de todo empuje: kBackwards x luchador::velocidad_horizontal. Con 1,0 los golpes atraen en vez de alejar; con 0,5 empujan la mitad.
- **793** `fighter_integrate_velocity_002A62C0`: cuanto patina quien recibe un empuje: luchador::frenado_horizontal, lo que pierde de velocidad por unidad de tiempo. Mas alto, se detiene antes. camara lenta de un estado: los efectos 10, 11 y 15 achican el paso del cuadro (dato::escala_tiempo_efecto_*: 0,9, 0,8 y 0,5). rebotar en la pared: la rama de luchador::choque_escenario borra la velocidad de los costados; invertirla ahi hace que rebote.
- **974** `fighter_limit_rival_distance_002A2DA0`: que tan lejos pueden estar los dos luchadores: dato::distancia_maxima_al_rival (70). La camara y las tecnicas a distancia cuentan con ese limite.
- **1066** `fighter_enter_fall_010D_0029BA40`: caerse de un borde: kMotionFall con kBlend cuadros de mezcla. El envion se pierde aca (stand_still): para que caiga hacia adelante, quitar esa llamada.
- **1098** `fighter_enter_landing_010E_0029B970`: aterrizar: sonido kSound y movimiento kMotionLanding, sin mezcla. Un danio por caida va aca, al principio.
- **1152** `fighter_dash_can_become_run_0029C2C0`: que otra embestida pueda pasar a carrera: gp_::accion_gp_30480 es la unica accion que sirve (0x107, hacia adelante).
- **1165** `fighter_may_dash_again_0029CE40`: encadenar embestidas: el tiempo de cada direccion esta en kDashes.
- **1281** `fighter_pick_near_rival_0029F140`: como se elige el rival: aca. Los dos mas cercanos quedan en `candidates`, en orden.
- **1388** `fighter_turn_to_rival_0029F410`: que los ataques busquen menos al rival: dato::coseno_minimo_giro_al_rival, hoy -1.0 (gira siempre). Con 0.0 solo gira hacia lo que tiene adelante.
- **1639** `fighter_update_motion_002A24B0`: atravesar las paredes: que stop_at_stage no haga nada (o luchador::bandera_choque_escenario_activo en 0). A que distancia choca: kStageRadius, que pone cada accion. que tan rapido gira la figura al cambiar de lado: kTurnPart. Un giro inmediato: luchador::suavizar_orientacion en 0.
- **1708** `object_setup_entry_with_offset_0028D450`: el alcance de un golpe del cuerpo: `size` agranda la caja sin tocar el modelo.
- **1771** `effect_entry_setup_with_scaled_offset_0028D730`: el tamanio de las cajas de un personaje: `scale`, o la tabla kBoxes.

### `src/overrides/game/fighter/fighter_movement_tasks.cpp`

- **38** `fighter_update_idle_0100_0029DC70`: mientras esta quieto: lo unico que corta la accion aca es fighter_enter_bba_0800_00292B50. Caminar, cubrirse y atacar los pide el control. movimiento de reposo: kMotionIdle, con kBlend cuadros de mezcla. Un gesto por estar mucho tiempo quieto va ahi (luchador::tiempo_accion).
- **133** `fighter_reset_idle_set_flags_0029E380`: como empieza parado un luchador cada ronda: despues de fighter_enter_idle_0100_0029DE50 se puede poner otro movimiento.
- **165** `fighter_set_capped_value_enter_idle_002A6870`: con cuanta vida arranca: f12. kMaxLife es el tope, y esta en el codigo, no en los datos. Los factores de danio de un modo facil o dificil van aca (estado_luchador::factor_danio_infligido y factor_danio_recibido).
- **209** `fighter_enter_walk_0101_0029DBF0`: como camina: el movimiento es kMotionWalk y la mezcla, kMoveBlend. No hay una velocidad de caminata en estas funciones; ver fighter_update_walk_0101_0029DA40.
- **235** `fighter_update_walk_0101_0029DA40`: velocidad de caminata: clean::reset_time_scale deja luchador::escala_tiempo en 1 en cada cuadro. Es el tiempo propio del luchador: con otro valor despues de esa llamada todo lo suyo corre mas rapido o mas lento, la caminata incluida. que corta la caminata: el fin del reloj y fighter_enter_bba_0800_00292B50. Lo demas lo pide el control (player_control_free_move_002B3260).
- **322** `fighter_enter_ai_walk_0113_0029CFF0`: desde que estados puede caminar la maquina: can_walk. El movimiento es el mismo que el del jugador (kMotionWalk).
- **353** `fighter_update_ai_walk_0113_0029CEF0`: cuanto camina la maquina de una vez: kMinimumTime (10 cuadros), fijo en el codigo. La mezcla con quieto es dato::caminar_maquina_mezcla_reposo (8).
- **401** `fighter_enter_free_run_0102_0029D9A0`: como corre: el movimiento es kMotionFreeRun y la mezcla, kMoveBlend. Tampoco hay una velocidad aca; ver fighter_update_free_run_0102_0029D6E0.
- **432** `fighter_move_by_status_speed_scale_002936B0`: velocidad de avance por guion: luchador::velocidad_avance_guion x tiempo del cuadro. La vertical (velocidad_vertical_guion) cambia con aceleracion_vertical_guion. escala por estado: los efectos 10, 11 y 15 frenan el tiempo del cuadro (dato::escala_tiempo_efecto_*: 0,9, 0,8 y 0,5). Las mismas escalas las usan la caida, la gravedad y las ventanas de guardia justa: para frenar solo el avance, multiplicar `ahead`.
- **504** `fighter_play_motion_002A6AA0`: aca pasan todos los movimientos de un luchador, con su numero en a1: para cambiar uno por otro sin tocar cada accion.
- **527** `fighter_turn_to_free_rival_002A5FC0`: que la embestida persiga siempre al rival: sacar kMovingActions. Que tan rapido gira: kTurnShare.
- **571** `fighter_update_dash_0029C340`: cuanto dura la embestida: lo que dure su movimiento, menos kFramesLeft (8 cuadros). Para cortarla antes, preguntar aca por luchador::tiempo_accion. que la embestida doble hacia el rival: fighter_turn_to_free_rival_002A5FC0 en la de adelante, y el giro completo (kOne) en las de costado.
- **688** `fighter_enter_run_stop_010C_0029BAF0`: cuanto hay que correr para poder frenar: dato::carrera_tiempo_minimo_frenada (4 cuadros). Antes de eso, la carrera sigue. cuanto patina al frenar: aca no hay una velocidad ni una distancia; el movimiento es kMotionBrake, sin mezcla (0), y lo que avanza parece salir de esa animacion. Cuanto dura lo decide fighter_update_dash_0029C340, que tambien atiende la frenada.
- **767** `update_velocity_002A60C0`: altura y distancia de un lanzamiento: luchador::velocidad_subida y velocidad_horizontal, que las trae el ataque. Para escalarlas en todos, multiplicarlas aca. limite de los golpes en el aire: cada lanzamiento seguido sube dato::caida_extra_por_lanzamiento (0,15) menos, si el ataque conserva la caida (estado_luchador::ataque_conserva_caida). En 0, todos suben igual. con luchador::frenar_empuje, el empuje de los costados vale dato::factor_frenar_empuje (0,36) una sola vez.
- **798** `scale_horizontal_velocity_after_002A61C0`: cuanto retrocede quien bloquea: dato::factor_velocidad_xz (0,5 de lo que trae el ataque). En 0 la guardia no se mueve.
- **823** `fighter_update_fall_010D_0029B870`: que pasa mientras cae: aca, en cada cuadro. Una caida mas rapida se logra dandole luchador::vel_y en la entrada (positiva es hacia abajo).
- **904** `fighter_play_motion_if_action_falling_002985C0`: cuando cambia de postura al bajar: la comparacion con vel_y, y dato::lanzamiento_mezcla_caida (8 cuadros de mezcla).
- **962** `fighter_motion_events_coroutine_0028E7F0`: un tipo de registro propio: otra rama antes de "los demas", que avance el indice y no corte. la velocidad con que pasan los sucesos: `elapsed`. No cambia la de la animacion. que cualquier registro guardado se dispare en la ventana: `fires` en true.
- **1380**: el movimiento de cada paso esta en la tabla de abajo; la velocidad sale del propio movimiento (fighter_update_motion_002A24B0).
- **1423** `fighter_turn_angle_and_rebuild_matrix_0029F570`: que tan rapido gira: kTurnSpeed (0,3 media vuelta por cuadro), para todas las acciones que giran de a poco.
- **1607** `fighter_timeline_send_typed_event_packet_003BC180`: cambiar o saltear lo que un movimiento dispara en un cuadro: `number` y los campos del comando, antes de la llamada.

### `src/overrides/game/fighter/fighter_push_clean.cpp`

- **216** `BodyPush`: cuanto aire queda entre dos luchadores pegados: kMargin (0,1 en cada uno), fijo en el codigo.
- **273** `BodyPush`: arrastrar al rival al correr contra el: kHalf, en slide_together, es que parte del movimiento que falta hacen los dos juntos. Con 1,0 lo empuja sin perder velocidad; con 0,0 los dos se quedan donde se chocaron.
- **372** `fighter_pair_push_apart_bodies_002AFD80`: atravesar a los rivales: con luchador::prioridad_empuje en 0 a un luchador no lo empuja ningun rival, ni el empuja a otro. personajes que no se dejan correr: con prioridad_empuje en 1 contra uno que tiene 2, se mueve solo el que tiene 2. tamano del cuerpo: luchador::radio_cuerpo. La distancia minima entre dos luchadores es la suma de los dos.
- **447** `fighter_update_push_priority_002A2CF0`: que atacar no lo haga ceder: sacar la comparacion con estado_accion::ataque. Un personaje que nadie corre: devolverle siempre BodyPush::kStands.

### `src/overrides/game/fighter/fighter_scene_tasks.cpp`

- **17** `object_enter_private_3d_scene_003310F0`: en que lista del mundo va un objeto segun su capa (0, 1 o 2): kLayers. Se agrega siempre al final (kListCount). Que cambia en pantalla no se probo.

### `src/overrides/game/fighter/fighter_script_clean.cpp`

- **37** `fighter_enter_scripted_0D00_00293A10`: poses de un guion: el movimiento de cada una es el tercer dato de su ScriptedPose.
- **52** `fighter_enter_scripted_0D02_00293830`: salto de un guion: las tres velocidades las trae el guion y quedan en luchador::velocidad_avance_guion, velocidad_vertical_guion y aceleracion_vertical_guion; escalarlas aca cambia todos esos saltos.
- **88** `fighter_enter_scripted_0D03_002931D0`: a donde corre en una escena: el vector de a1. Que no atraviese paredes: quitar la escritura de luchador::bandera_choque_escenario_activo.
- **142** `fighter_enter_follow_curve_0C00_00293CD0`: entrada por una curva: la curva es a1 y el movimiento, kMotionFreeRun. Cuanto falta: longitud_curva y distancia_recorrida_curva (estado_luchador).
- **184** `fighter_enter_aura_0900_00295120`: empezar a juntar cosmo: movimiento kMotionAura con kBlend cuadros de mezcla. Tamanio del aura del suelo: kAuraWidth. Cuanto cosmo da no se decide aca.
- **445** `fighter_update_aura_0900_00294A50`: cuanto cosmo junta: gain_cosmo. Lo que da por cuadro es |dato::aura_cosmo_resta_a - dato::aura_cosmo_resta_b| (0,66) por la vida que le falta (de 0,1 a 0,8). que juntar cosmo no dependa de la vida: `scale` fijo en gain_cosmo.
- **492** `fighter_enter_revive_0901_00294800`: condicion para resucitar: `paid`. Otro costo, un limite de veces (luchador::veces_resucitado) o prohibirlo van ahi. El cosmo: dato::revivir_cosmo_necesario. premio de resucitar gratis: el medidor que da free_revive_gauge_002B3860 segun las veces que ya resucito (0, 50, 100 y 300). proteccion al resucitar: dato::revivir_tiempo_invulnerable (36 cuadros; 0 la quita).
- **798** `fighter_update_revive_0901_002941E0`: cuanto cosmo cuesta resucitar: ReviveWave::pay (todo, o la mitad con el efecto 4). la onda expansiva: cuando empieza y termina (dato::revivir_onda_inicio y revivir_onda_fin), medida (revivir_onda_medida, y _carrera), danio pagando (revivir_onda_danio, 3) y como lanza (revivir_onda_velocidad_*). Resucitar sin onda: volver antes de set_hit_zone. Curar al resucitar: en `launch`.
- **836** `fighter_restore_life_after_revive_002A4E20`: cuanta vida da resucitar: dato::limites_vida_al_resucitar y dato::factor_vida_por_resurreccion. Para que vuelva siempre con lo mismo, escribir `life` con un numero fijo.
- **910** `fighter_update_scripted_0D03_00292FF0`: a que distancia puede dar por terminada la carrera de una escena: kNear.
- **1096** `fighter_update_scripted_0D02_002933E0`: los movimientos de cada parte del salto: ScriptedJump::kMotionRise, kMotionFall y kMotionLand. Una quinta parte va en el switch, con su paso en fase_salto_guion.
- **1122** `fighter_update_follow_curve_0C00_00293AA0`: que tan adelante mira al doblar: kAhead. Cuanto sigue corriendo al final: kAfterTheEnd.

### `src/overrides/game/fighter/fighter_setup_clean.cpp`

- **78** `fighter_initialize_state_and_gauges_002A80B0`: con que empieza un luchador. La vida, el cosmo y el medidor se cambian despues de la primera llamada; un campo nuevo que haya que borrar en cada pelea va en clear_fight_marks.
- **153** `fighter_enter_gauge_full_0005_0029E030`: que pasa al llenarse el medidor: movimiento (kMotion), sonido (kSound), puntos (dato::puntos_por_medidor_lleno) y la camara. Un efecto propio va antes del final.
- **225** `reset_hit_object`: reaccion de fabrica de un golpe suelto: kStandingReaction y kAirReaction. Quien lo lanza las cambia despues.
- **283** `fighter_prepare_for_scene_002929E0`: que se le saca a un luchador antes de una escena: kEffectsAway.
- **505** `fighter_construct_002A8C00`: las dos luces propias del luchador (color y direccion): kShade y kMain; la que recibe del ambiente: kAmbientTone. valores con los que arranca todo luchador (velocidades, escala de la animacion, si puede resucitar): clear_fight y clear_attack. El personaje los puede pisar despues.
- **617** `fighter_set_body_sphere_002B0A00`: que tan ancho es un personaje al chocar con otro: kCharacterPlaces (fighter_clean.cpp).
- **674** `fighter_place_at_002A66C0`: llevar a un luchador a cualquier lugar del escenario: llamarla con un Vec4 y un angulo en radianes.
- **783** `hit_object_construct_matrices_and_fields_0028DF30`: cuanto tambalea de fabrica un golpe suelto: dato::ataque_tambaleo_de_fabrica. La reaccion de fabrica: reset_hit_object.

### `src/overrides/game/fighter/fighter_setup_tasks.cpp`

- **127** `fighter_start_loading_002A8950`: quien es cada luchador: cambiar aca a1 o a2 lo cambia en toda la pelea, tambien en los relevos.
- **165** `fighter_create_resource_load_objects_002A85D0`: de que archivos salen los sonidos de cada personaje: dato::tabla_bancos_luchador, fighter_get_load_entry_from_variant_table_001587B0 (las voces) y dato::tabla_archivos_luchador_por_voz (las pistas, por idioma). Hasta que distancia se oyen: dato::sonidos_alcance_pelea y dato::sonidos_alcance_carrera.
- **347** `fighter_finish_load_build_id_tables_002A7DD0`: con que ataques cuenta un personaje: su lista (kAttacks). Los lugares 2 a 6 son las tecnicas 1 a 5: sin guion, la tecnica no sale. Lo que elige la maquina: kMachineRow.
- **467** `fighter_set_starting_status_002A7C20`: con que empieza un personaje: despues de estas tres llamadas ya esta todo puesto y se puede cambiar.
- **926** `fighter_parts_fit_factory_boxes_0028D970`: el alcance de todos los golpes del cuerpo de un luchador: la escala, kOne.

### `src/overrides/game/fighter/fighter_sound_clean.cpp`

- **58** `fighter_play_voice_002A7080`: cambiar o callar una voz de un personaje: aca pasan todas las que no se sortean, con su numero en a1.
- **131** `fighter_play_random_voice_002A6CA0`: las voces que se sortean (golpes, quejidos, levantarse): que se diga menos, o que no se repita la anterior, va donde se elige `chosen`.
- **187** `fighter_play_own_sound_002A71D0`: cambiar o callar los golpes y las tecnicas de un personaje: aca pasan los sonidos propios que no se sostienen, con su numero en a1.
- **227** `fighter_play_common_sound_002A74B0`: cambiar o callar los sonidos comunes: aca pasan todos los de un luchador que no se sostienen, con su numero en a1.

### `src/overrides/game/fighter/fighter_sound_tasks.cpp`

- **11** `fighter_cry_out_002A6B00`: que voces dice al recibir un golpe: kVoices (12 a 14, 15 a 17 y 18). MOD-HOOK: la vibracion del mando de cada una: dato::vibracion_por_quejido (fuerza y cuadros).
- **126** `fighter_dispatch_timeline_sound_event_003BBF80`: que sonido hace cada momento de una accion: `number`, antes de cada llamada.
- **201** `fighter_advance_timeline_events_003BC620`: que los sonidos de una accion vayan a otra velocidad que la animacion: `elapsed`.

### `src/overrides/game/fighter/fighter_stagger_airborne_clean.cpp`

- **12** `fighter_enter_stagger_0308_00299AA0`: entrada al desplome: a quien le toca lo decide la tabla del golpe fuerte (kThrownReactions, fighter_contact_clean.cpp). Aca estan su movimiento (kMotion), su voz (kVoice) y que la victima quede clavada: para que se deslice, no poner la velocidad en cero.
- **172** `fighter_airborne_fall_002989C0`: gravedad: vel_y += dato::gravedad_de_caida (0,028) x dt, con vel_y positivo hacia abajo. Mas alta, los lanzamientos son mas cortos. Los efectos 10, 11 y 15 la frenan: apply_gravity. La velocidad inicial la pone fighter_enter_airborne_00299340. aterrizaje: land(). Que pasa despues lo decide quien llama (fighter_update_airborne_*): ahi va un rebote. Solo se aterriza bajando. choque contra la pared: try_wall(). Solo se mira mientras sube.
- **227** `fighter_enter_airborne_040A_00298420`: entrada a 0x40A: para que el golpe suelto la despida, poner vel_x, vel_y y vel_z (negativo es subir) en lugar de la velocidad en cero.
- **453** `fighter_enter_airborne_wall_hit_0403_00298C10`: choque contra la pared: no quita vida. Un danio va en WallHit::stop_and_shake, llamando a change_life_method con f12 negativo. La proteccion es dato::lanzado_tiempo_invulnerable (3 cuadros) y cuanto queda pegado, kStuck en fighter_update_airborne_wall_hit_0403_00298670. rotura del escenario: WallHit::break_pieces rompe las piezas tocadas; el sonido es kBreakSound.

### `src/overrides/game/fighter/fighter_stagger_airborne_tasks.cpp`

- **18** `fighter_update_stagger_002998B0`: cuanto dura el tambaleo: duracion_tambaleo, que cada ataque trae en ataque_duracion_tambaleo (dato::ataque_tambaleo_de_fabrica, 20 cuadros). Un valor mas grande lo alarga. El tope es el largo del movimiento. salida del tambaleo: dato::tambaleo_mezcla_reposo (8 cuadros) es la mezcla con quieto. Aca se agrega cualquier otra forma de salir antes.
- **75** `fighter_update_stagger_0308_002999A0`: el desplome (0x308): kInvulnerable es la proteccion, que se renueva en cada cuadro. Dura lo que dura su movimiento (1150), sin otro reloj. transicion al piso: para que se recupere de pie, llamar aca a fighter_enter_idle_0100_0029DE50 en lugar de poner la accion tendido_sin_vida.
- **138** `fighter_start_airborne_reaction_00299430`: que lanzamiento corresponde a cada codigo de ataque: kAirborneReactions. Un lanzamiento nuevo es una fila mas.
- **159** `fighter_enter_airborne_00299340`: impulso inicial: lo pone update_velocity_002A60C0 con velocidad_horizontal y velocidad_subida, que trae el ataque. Para cambiarlo en todos los lanzamientos, modificar vel_x, vel_y y vel_z despues de esa llamada (vel_y negativo es subir). proteccion al salir despedido: dato::lanzado_tiempo_invulnerable (3 cuadros). Pasados esos cuadros se le puede volver a pegar en el aire.
- **195** `fighter_enter_airborne_0406_00299050`: el lanzamiento 0x406: voz (kVoiceType), movimiento (kMotion) y la misma proteccion que los demas (dato::lanzado_tiempo_invulnerable). El impulso tambien sale de update_velocity_002A60C0. Para que sea un lanzamiento comun, llamar a la entrada comun con esta accion y movimiento.
- **250**: aterrizaje de 0x400, 0x401, 0x402 y 0x407: enter_ground elige el golpe contra el suelo (0x402 usa el mas fuerte, 0x502) y shake el temblor de la camara (dato::temblor_aterrizaje_*). Un rebote va en la rama de `landed`, antes de enter_ground.
- **291**: aterrizaje de 0x405, 0x408 y 0x409: golpe contra el suelo comun (0x500) y temblor de la camara (dato::temblor_aterrizaje_*).
- **321** `fighter_update_airborne_0404_00298820`: aterrizaje de 0x404: kShortest es lo minimo que dura el lanzamiento. El golpe 0x504 es el unico en el que se le puede pegar (ver fighter_update_ground_hit_00297490).
- **347** `fighter_update_airborne_wall_hit_0403_00298670`: choque contra la pared: kStuck es cuanto queda pegado (35 cuadros). Para que rebote hacia adentro, poner vel_x, vel_y y vel_z cuando se cumple en lugar de prender kHalf16964, y volver a una accion de lanzamiento comun.
- **402** `fighter_update_airborne_040A_002981F0`: lanzamiento 0x40A: kInvulnerable es la proteccion, que se renueva en cada cuadro. La gravedad es la de todos (dato::gravedad_de_caida), frenada por los efectos 10, 11 y 15. aterrizaje de 0x40A: el golpe contra el suelo y el temblor (dato::amplitud_temblor_golpe_suelo) estan en la rama de `grounded`; ahi va un rebote.
- **515**: caer de pie: fighter_try_ground_recovery_00298100. 0x504 no lo intenta; con un `back_recover` propio no alcanza, porque ese punto no existe en el original. cuanto resbala despues del golpe: kSlide. La vibracion: dato::vibracion_golpe_suelo_fuerte.
- **567** `fighter_update_get_up_00296FE0`: proteccion al levantarse: kInvulnerable en cada cuadro y dato::levantarse_tiempo_invulnerable al quedar de pie (4 cuadros; 0 la quita).
- **627** `fighter_spawn_dust_puff_00299750`: el color del polvo: kDust (rojo, verde, azul y opacidad). Su medida: kSize. El brillo al azar va de kDarkest a kDarkest + kRange.
- **668**: el movimiento o la voz de un lanzamiento: su fila, mas abajo.
- **748**: proteccion entre un golpe y el siguiente: dato::tambaleo_tiempo_invulnerable (2 cuadros), la misma para todos. Solo la sube: si ya tenia mas, queda la que tenia. En 0, la borra. el movimiento de cada tambaleo esta en la tabla de abajo; cuanto dura, en luchador::duracion_tambaleo.

### `src/overrides/game/fighter/fighter_tasks.cpp`

- **78** `fighter_turn_to_rival_usual_angle_0029F3F0`: hasta que angulo se da vuelta: dato::coseno_minimo_giro_al_rival.
- **312** `battle_reserve_objects_0028FEC0`: cuantos objetos de cada clase puede haber a la vez: kQuick (sin entrada) y kUsual, {clase, cuantos}.

### `src/overrides/game/fighter/fighter_team_tasks.cpp`

- **138** `team_add_fighter_0028A570`: que el que entra pelee de inmediato aunque ya haya otro: quitar la condicion de kTeamActiveSlot (kNoSlot es que no hay nadie).
- **200** `team_remove_all_slots_and_unlink_0028A6D0`: sacar a UN luchador en medio de la pelea: repetir el cuerpo del primer bucle para su lugar, como hace leave_team en team_battle.inc.
- **315** `fighters_set_control_bytes_or_mark_2235_002807B0`: que se puede hacer mientras los controles estan frenados (por ejemplo, cubrirse): las cuatro lineas de lock_control, solo en peleas sin entrada.
- **359** `fighters_clear_control_bytes_65_to_68_002806F0`: cuando se vuelve a aceptar el mando lo deciden quienes la llaman: los estados de la partida (combat_round_tasks.cpp) y los guiones de historia (story_map_auto.inc).
- **397** `fighters_setup_status_all_slots_0027FD70`: con que vida, cosmo o medidor empieza cada ronda: cambiarlo despues de la llamada, luchador por luchador.
- **429** `fighters_enter_vanish_and_reset_status_0027FCF0`: terminar una pelea sacando al rival: es esta, llamada desde la partida (combat_round_tasks.cpp).
- **457** `combat_trigger_if_gauge_full_0027DE90`: cuanto tapa el velo: dato::opacidad_velo_medidor_lleno (0,5). Para que no aparezca, no llamarla (combat_round_tasks.cpp).
- **726** `team_give_message_to_fighter_00289EA0`: para que un mensaje con lugar 65535 llegue a todo el equipo, que es lo que el original queria hacer, repetir lo de abajo en los 16 lugares.
- **827** `fighter_allocate_message_lists_00338360`: cuantos mensajes puede tener pendientes un luchador: a1, que lo pone fighter_subobject_construct_with_matrix_002B0C50.
- **960** `teams_give_missing_rivals_00280320`: a quien mira cada luchador en una pelea de varios: el rival que recibe fighter_set_rival_002B0A80.
- **1041** `teams_set_time_scale_00280950`: camara lenta o rapida para los luchadores y no para el resto: es esta escala, que cada uno guarda en luchador::escala_tiempo.
- **1106** `battle_check_bba_hits_00281080`: que un Big Bang Attack no abra su escena: no llamar a battle_start_bba_scene_0027F7B0. Que la abran tambien otras acciones: opens_scene. que variante recibe y cuanto danio hace: luchador::bba_recibido y luchador::bba_danio del alcanzado, que se pasan ahi.

### `src/overrides/game/fighter/fighter_update_clean.cpp`

- **779** `FighterUpdate`: el orden de las fases: FighterUpdate::run_frame. Una fase nueva va ahi, entre dos de estas; tiene que devolver false si una llamada no vuelve. cuanto dura un cuadro para este luchador (camara lenta propia): own_step, con los efectos 10, 11 y 15. la accion, los golpes recibidos y el movimiento: act. Lo que cada accion hace esta en fighter_dispatch_action_0029E7C0. la velocidad de la animacion: step_animation (luchador::escala_animacion). Los sonidos de la accion van con ella. el color del luchador: tint. kGaugeGlow es el brillo con el medidor lleno; kFadeSpeed, que parte del camino recorre por cuadro. el tamano del aura: set_aura. Cuando se festeja el medidor lleno: celebrate_full_gauge (acciones y camaras que lo permiten). el cosmo que sube solo con el medidor alto: gauge_gives_cosmo; desde donde y cuanto, dato::medidor_da_cosmo_desde, _minimo y _maximo. el Big Bang Attack pedido: step_big_bang (reloj y sonido) y big_bang_effect (que efecto larga y cada cuanto). veneno y curacion (efectos 12, 13 y 14): step_life; cuanto por segundo, en dato::vida_perdida_por_segundo_efecto_12 y las dos vida_ganada_por_segundo. cuanto protege haber recibido un Big Bang Attack: shield_big_bang_victim (kBigBangInvulnerable).
- **799** `fighter_take_stage_lights_002928E0`: con que luz se ve a los luchadores en una escena: dato::luces_por_escenario, o cambiar el color antes de cada llamada.

### `src/overrides/game/formats_io/formats_io_manual.cpp`

- **1922** `lzss_decompress_00189300`: descompresor LZSS: a0 = entrada, a1 = salida, a2 = bytes de salida. Ventana 4096 en 0x70001000, inicio 4078, copias de 3 a 18 bytes, bit de control 1 = literal. Un recompresor de mods tiene que respetar esto.

### `src/overrides/game/formats_io/formats_io_tasks.cpp`

- **554** `afs_open_001546F0`: abre el AFS de datos (ruta en 0x0045B550) con 8310 entradas. Para agregar archivos hay que subir ese 8310 y tambien el limite 8311 y la tabla de nombres que usa file_id_by_name_00154A70.
- **2749** `file_id_by_name_00154A70`: nombre de archivo (a0) a numero: tabla de punteros a nombres en 0x003D7A90, sin distinguir mayusculas; a1 = por donde empezar a buscar. Devuelve 0 si no esta (igual que la entrada 0). Cambiar un puntero redirige ese nombre.

### `src/overrides/game/graphics_vu/graphics_vu_manual.cpp`

- **8828** `li`: la espera de un equipo que hace menos imagenes no le quita tiempo a la carga (F-0308)

### `src/overrides/game/hud/hud_clean.cpp`

- **29** `hud_life_bar_set_life_001C9000`: la vida mas alta que muestra: kMaxLife. Es solo lo que se dibuja, no la vida del luchador.
- **71** `clock_expired`: de esto depende que la ronda termine por tiempo: kStopped (el bit que lo para) y el segundo que tiene que quedar.

### `src/overrides/game/hud/hud_elements_tasks.cpp`

- **99** `hud_request_gauge_files_001C6600`: que archivos usan el reloj y las barras: kCommon y kFirstTexts (mas dato::hud_textos_por_idioma), y dato::hud_retratos_por_juego.
- **133** `hud_tutorial_message_create_if_needed_001C7420`: que voces suenan con cada mensaje: kMessages (cada lista: cuando empieza, en cuadros, y que voz; termina en -1).
- **207** `hud_voice_sequence_update_001C7100`: que voces suenan y cuando: las listas de hud_tutorial_message_create_if_needed_001C7420.
- **391** `hud_clock_place_hidden_001C6D50`: donde va ese dibujo (los numeros de `place`) y que pedazo de la textura es (kLeft y kWidth).
- **429** `hud_clock_update_digits_001C6790`: que tan rapido corre: dato::reloj_velocidad (0 lo detiene). No baja de 1 segundo: ahi hud_clock_expired_001C6D00 dice que se acabo. Lo mas que muestra: kMost. El tiempo del comienzo lo pone hud_create_clock_001C6080. En cuanto aparece o desaparece: kFadeStep, por cuadro.
- **557** `hud_create_textured_sprite_001C9CF0`: donde va: dato::posiciones_elemento_hud_por_lado; que textura usa: gp_::medidor_textura.
- **604** `hud_bars_construct_sprites_001C90C0`: la vida que muestra al empezar: kFullLife. Las texturas: gp_::barra_textura_* (cual del paquete).
- **757** `hud_bars_setup_portrait_hp_sprites_001C7E70`: donde va cada dibujo de la barra y que pedazo de su textura muestra: los numeros de cada caso (el primero es el lado 1, a la izquierda). La profundidad: kFrontDepth.
- **814** `hud_number_construct_three_sprites_001C98A0`: donde van: los numeros de `place` y `write` (kX: el primero es el lado 1).
- **964** `hud_message_animate_zoom_phases_001CAEE0`: cuanto dura: Zoom::kFrames y kGrowSpeed; cuanto gira: Zoom::kTurn.
- **1067** `hud_update_hp_bar_001C8330`: solo lo que se dibuja, no la vida del luchador. Los colores: dato::barra_color_vida_1_llena, _vacia, dato::barra_color_vida_2_llena y _vacia; el ancho: dato::barra_ancho.

### `src/overrides/game/hud/hud_tasks.cpp`

- **1009** `hud_set_portrait_texture_by_index_001C8170`: retrato del HUD: a1 = personaje (255 = ninguno) elige la textura; posicion x = 24.0 (lado 1) o 488.0 - ancho, y = 48.0. el 4099.0 es la profundidad del sprite.
- **1580** `hud_life_bar_update_001C7A30`: estela de dano: +104 baja hasta +100 a velocidad +108 = diferencia/60.0 (0x42700000) por paso de tiempo; bajar el 60 la acelera. 0x3D088889 (1/30) es la velocidad del fundido de la barra (+112).
- **2044** `hud_life_bar_animate_fade_pulse_001C9EE0`: pulso del medidor de la barra: aparece si +42 > u16 en 0x470140; escala entre 1.0 y 1.8 (0x3FE66666) a 0x3D4CCCCD (0,05) por paso. fundido +0,1 / -0,15. El umbral 0x470140 tambien decide el BBA de la maquina (ai_control_try_big_bang_attack_0033AE50).

### `src/overrides/game/scene_objects/scene_objects_manual.cpp`

- **19539** `effect_hit_apply_damage_and_gauge_001FBFB0`: golpe de un efecto: a0+0 acumula f12; al pasar el float 0x480B88 aplica una vez el danio base (float 0x480BB8) de a0+8 a a0+12 y reparte cosmo: danio por float 0x46FA90 (a a0+12) y por 0x46FAA8 (a a0+8). Luego hay eventos en 0x480B98 y BA0.

### `src/overrides/game/scene_objects/scene_objects_tasks.cpp`

- **46614** `particle_advance_timer_fade_in_out_001E31C0`: vida de una particula de efecto: duracion +16, edad +20 (+= f12); alfa maximo 48.0, sube el primer 0.2 de la vida y despues baja (resto 0.8); la altura +4 crece 0.01 por unidad de f12. Cambiar esas constantes cambia el aspecto.
- **51435** `particle_array_randomize_color_between_001EF1F0`: color de particulas: mezcla al azar entre dos RGBA float 0..1 (a1 y a2, se multiplican por 255) para cada una de las u16 a0+672 particulas. Cambiar lo que pasa quien la llama recolorea ese efecto.

### `src/overrides/game/stage/stage_manual.cpp`

- **14519** `stage_sprite_buffer_init_random_particles_00341E30`: particulas al azar del escenario: cantidad = u16 en *a1; f12 = semitamano del sprite; x y z en +-f14; y entre f13-f12 y f13. Color inicial 128,128,128,128 y fase al azar de 0 a 120 en +16 de cada una.

### `src/overrides/game/stage/stage_tasks.cpp`

- **4556** `set_entry_168540`: que archivos carga un escenario: a1 = numero de escenario, fila en 0x45C1A0 + a1*60 (48 filas), queda en a0+300. la carga pide las palabras +16 a +52 de la fila. setup_entry_168420 usa la misma tabla.
- **20164** `particle_wrap_around_point_and_sway_00341920`: zona donde viven esas particulas: x y z se envuelven en un cuadrado de lado f12 centrado en a3; el alfa va de 0 a 32 (32.0 por un factor segun la distancia al centro) y el vaiven usa la fase +16 sobre 120.0.

### `src/overrides/game/story_map/story_map_tasks.cpp`

- **10388** `story_after_battle_scene_0034E5D0`: escena despues de la pelea: guion en la palabra +12 de *(0x479FF0+cap*16); si es 0 no hay escena y pasa al estado 9. despues de la escena va al estado 9, o al 10 en el capitulo 20. Tambien marca desbloqueos (tabla 0x47A150).
- **15862** `story_chapter_unlocks_0034F710`: que capitulos desbloquean algo al terminar: lista kCapitulos (10 numeros); el desbloqueo pide el byte +14640 distinto de 0. cada uno suma un bit (kMascara) al u16 0x527BF8; al llegar a 1023 (los 10) se da el desbloqueo extra de gp-29848.
- **16005** `story_battle_scene_load_0034F250`: guion de la escena previa al combate de cada capitulo: palabra +8 de *(0x479FF0+cap*16), se carga con scene_player_load_script_001BE290. Cambiar esa palabra cambia la escena de ese capitulo.
- **18825** `story_battle_result_0034E280`: si tras un capitulo sale la pantalla de resultado: fila 0x479FF0+cap*16 con combate, desbloqueo pendiente o carrera. salvo en el capitulo 1, el byte +60 del resultado pasa a con_carrera (si se juega la proxima carrera entre casas).
- **19042** `story_battle_run_0034E7C0`: pelea de cada capitulo: datos = *(0x479FF4+cap*16): u16 +0 escenario, +2 luchador del jugador, +4 rival; u8 +6, +7 y u16 +8 van a campos +400/+402/+404 del rival. Tiempo = 0. Capitulo 1 = tutorial; capitulo 20: 200.0 de cosmo a los dos.

### `src/overrides/game/ui_menu/ui_menu_clean.cpp`

- **254** `set_global_u16_pair_002B5740`: valores de arranque: voz (gp-28964) = 1, que es frances (0 = japones), e idioma de textos (gp-28960) = 2.
- **784** `percent_to_64_100_00359220`: curva del volumen de voces en streaming: 0.64 + 0.36 * opcion/100 (opcion en a0+20); con 0 queda mudo.
- **806** `percent_to_75_100_00359280`: curva del volumen de musica: 0.75 + 0.25 * opcion/100 (opcion en a0+12); si la opcion no pasa de 0.1 queda 0.
- **927** `percent_factor_3592e0`: curva del volumen de efectos de banco: 0.05 + 0.95 * opcion/100 (opcion en a0+16), tope 1.0; con 0 queda mudo.

### `src/overrides/game/ui_menu/ui_menu_manual.cpp`

- **7251** `save_data_collection_percent_003957A0`: porcentaje de coleccion = 100 * contados / total de las 6 listas (tamanos en 0x47BFD0); si da entre 0 y 1 muestra 1. cuenta los elementos sin bit 0; con a1 distinto de 0 suma ademas los que tienen bit 0 y bit 1.

### `src/overrides/game/ui_menu/ui_menu_tasks.cpp`

- **9212** `store_settings_35e2c0`: aplica Opciones: 0x527B9C = musica, 0x527BA0 = efectos, 0x527BA4 = voces (porcentajes), 0x527B98 = salida (1 = balance centrado). la voz elegida se reduce a 0 o 1 antes de SetVoice; una tercera voz no llega al motor.

### `src/overrides/online_menu.hpp`

- **15** `View`: cantidad de renglones del menu; online_menu.inc dimensiona con esto las placas y sus imagenes.

### `src/overrides/online_menu.inc`

- **23** `kFirst`: altura de la primera placa y separacion entre renglones; kPitch tambien fija cuanto se achican.
- **26** `kRowAt`: kImageSize es el maximo en bytes de cada imagen TIM de placa; una mas grande no se copia.
- **209** `cursor`: que boton manda cada tecla al submenu online y con que sonido.

### `src/overrides/overrides.cpp`

- **673** `kStep`: de a 64 bytes, hasta 2 KB; lo mas grande va al sistema
- **12662** `accion_luchador`: buscar aca el nombre de una accion o fase y despues sus usos.
- **18275** `Quick`: puntos que se atienden aunque ninguna funcion los reemplace; lo que miren aspect, online_menu, team_battle o voice_latino va aca.

### `src/overrides/team_battle.inc`

- **89** `release_buffers`: offsets de los buffers del luchador que se liberan en cada relevo; si falta uno el monticulo se llena.
- **283** `entry`: orden de los personajes que completan el equipo cuando no hay elecciones (se saltea el titular).
- **338** `sf`: vida con la que queda el ganador de un doble K.O. con reserva

### `src/overrides/voice_latino.inc`

- **16** `kJapanese`: lineas de MSG_OPTION.BIN que se muestran como opciones de voz; kLatino es la etiqueta agregada.
- **27** `choice_file`: archivo donde se guarda la voz elegida; lo lee el programa al arrancar para ordenar los mods de doblaje.

### `src/platform/sound_queue.hpp`

- **12** `SoundQueue`: cuanto se junta antes de volver a sonar, y cuanto sonido puede esperar antes de tirar lo que llega (el juego viene adelantado).

## Motor (dentro del runtime; los agrega `patches/ps2-native-recomp/pc2-v2-ganchos.patch`)

### `runtime/src/custom_audio.cpp`

- **31**: size limits of the replacement files, in bytes (the messages printed below name 256 MB and 1 GB)
- **192**: kinds of sound file read, by magic; add one with add_decoder. The order is the preference between files of one entry (.adx first).
- **374**: load order: sounds (<id>.adx/.wav/...), then story texts (<id>.bin, never over a sound), then the Latino overlays on top
- **572**: <PS2_LATINO>/siempre/<id>.bin is always applied, <PS2_LATINO>/<id>.bin only when chosen; neither may be larger than the entry

### `runtime/src/custom_audio_flac.cpp`

- **150**: accepted sample rates (Hz) and bits per sample; `most` is the longest length in seconds

### `runtime/src/gs/armor_damage_types.hpp`

- **29**: life lost (of 100) that starts each step; lower values break the armour sooner (update the static_assert below too).
- **67**: the shared blows, as {type, grows, marks, bleeds, sheds, zone, shape, many}; a change here reaches every row that uses the name.
- **77**: one row per character: {id, {r, g, b} from 0 to 1, pad blow, technique, {Big Bang Attack 1, 2, 3}}. An unknown id uses the first.
- **133**: the most that PS2_CHARACTERS may ask for: grows 15, marks 15, bleeds 1, sheds 96
- **152**: the V-blanks under which two blows share one mark (needles are exempt); lower leaves more marks in a flurry.
- **258**: kOthers is how many marks that are not needles a fighter keeps; kWords must follow (static_assert) and so must hwdraw.wgsl.

### `runtime/src/gs/gl1.cpp`

- **302**: bytes of textures kept on the card; raise it for fewer uploads, at the cost of video memory
- **362**: the texels are decoded here into g_texels before glTexImage2D: the place to filter or replace a texture in this renderer
- **529**: change a case to change how that GS blend mode looks here

### `runtime/src/gs/gpu/gpu.cpp`

- **80**: batches with more shapes than this decode their textures
- **118**: width / height of the picture on screen
- **5914**: internal resolution (PS2_SCALE: 1, 1.5, 2, 3 or 4); limits also in known_scale
- **7045**: vsync mode

### `runtime/src/gs/gpu/hwdraw.cpp`

- **974**: the routing limits below are set in live_init (and by PS2_GPU_HW_INDEP_MAX, _INDEP_PIXELS, _SWITCH_MIN); they decide card or painter.
- **3304**: how long a tall picture height is remembered (longer: fewer regrowths, more card memory)
- **4230**: add a condition here to force a kind of set-up to the painter (slower on the card path, but exact).
- **5448**: default smallest batch (in shapes) that may move from the painter to the card.

### `runtime/src/gs/gpu/light.hpp`

- **22**: particle count above which a batch is thinned; lower thins more batches (faster, more visible).
- **28**: which materials count as a droppable particle.
- **96**: the share of lone particles that is dropped (here every second one).

### `runtime/src/gs/gpu/motion.cpp`

- **53**: limits of a recorded picture; over them it is shown as usual, with nothing drawn between
- **158**: g_rate is the default pictures a second (set_rate changes it; 0 or less: no limit). g_allowed: the cap mind_the_pace lowers.
- **527**: below this share of paired primitives it is a scene cut and nothing is drawn between the two pictures

### `runtime/src/gs/gpu/motion_match.hpp`

- **114**: how hard pairs are searched for; larger values find faster moving pieces but cost time and may pair the wrong ones
- **328**: the limits below (in pixels) drop a pair that would move unlike its neighbours; that piece is then not blended
- **366**: the weights of the cost (distance, change of shape, drawing order, colour) decide which candidate wins; lowest is best

### `runtime/src/gs/gpu/overlay.hpp`

- **11**: give your own picture here (menu, HUD); it shows over the game's picture without touching the game or its captures.

### `runtime/src/gs/sheen.hpp`

- **25**: the mode without PS2_ARMOR_SHEEN; material() in hwdraw.wgsl reads it
- **34**: change the last value of the expression below to pick another default level.

### `runtime/src/texture_mods.cpp`

- **17**: largest width or height of a replacement PNG, in pixels (the error text below names it too)
- **198**: the PNG kinds accepted: every colour type, 1 to 16 bits (16 keeps the high byte), no interlacing
- **288**: the resize filter (colours are weighted by alpha, so clear texels do not tint their neighbours)

### `runtime/src/vu_wounds.inc`

- **116**: how many drops, stains and pieces can be alive (the oldest is reused) and the V-blanks stains and resting pieces last.
- **118**: kGravity, in world units per second squared, makes pieces and blood fall faster.
- **175**: the look of the blood: share of each kind (60% mist, 34% trails, 6% heavy), speeds, sizes and lives (in V-blanks).
- **355**: pieces that fall on reaching each step; 26 is also tested below (8 pieces for a mental blow that reaches the last step).
- **465**: in V-blanks, how long later hits still belong to a Big Bang Attack (100) and to a technique (120).
- **625**: the least distance, in world units, between two needle holes; higher spreads them more.
- **647**: the radius of a mark, in hundredths of a unit: 10 for a hole, 60 to 120 for the rest.
- **803**: V-blanks of blood from where the blow landed; more gives a longer spurt
