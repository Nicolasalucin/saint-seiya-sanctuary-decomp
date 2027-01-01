# Guía de modding del código

Para quien quiere cambiar el juego **recompilando**. Si alcanza con soltar una carpeta (voces, música, textos, texturas, colores del daño), no hace
falta nada de esto: ver [docs/MODS_V091.md](docs/MODS_V091.md) y [docs/NATIVE_MODS_GUIDE.md](docs/NATIVE_MODS_GUIDE.md).

## Qué camino usar

| Quiero cambiar | Alcanza con una carpeta en `mods/` | Hay que recompilar |
|---|---|---|
| Voces, música, efectos | Sí: `audio/` | Solo para otros formatos o volúmenes |
| Textos | Sí: `text/`, `latino/` | No |
| Texturas y menús | Sí: `textures/` | No |
| Último paso de la imagen (color, filtros) | Sí: `shaders/blit.wgsl` | No |
| Marcas, sangre y pedazos por personaje | Sí: `config/characters/*.ini` | Para formas nuevas |
| Brillo, daño visible y sangre (encender o apagar) | Sí: `config/graphics.json` | No |
| Fórmula de daño, vida, cosmo, medidor | No | Sí |
| Inteligencia de la máquina, cámara, rondas | No | Sí |
| Relojes de Big Bang Attack | Se lee `config/bba_timings.json`, pero todavía no se usa | Sí |

Las rutas de la segunda columna son dentro de la carpeta del mod. Un mod de carpeta sirve para los dos ejecutables y no se rompe al actualizar. Preferilo siempre que se pueda.

**Un gancho no se carga desde `mods/`.** Los comentarios `MOD-HOOK` marcan lugares del código: para usarlos hay que recompilar. Tampoco se cargan programas (DLL): `plugins/` se ignora
y el registro lo dice.

### Menús y selección de personajes, sin recompilar

| Se puede | Cómo |
|---|---|
| Cambiar botones, retratos, nombres dibujados, banderas y fondos planos | `textures/TITLE/`, `textures/CHARSEL/` y las demás carpetas que escribe `--export-mod-base`. Los textos grandes de los menús son imágenes, una por idioma (`_UK`, `_SP`...) |
| Cambiar textos sueltos | `text/`, con el archivo entero y la misma ruta: `TITLE/MENU.BIN` (descripción de cada modo), `TITLE/MSG_OPTION.BIN` (opciones) y `SYSTEM/MCARD.BIN` (avisos de la tarjeta). El texto va en UTF-16; conservá el largo de cada frase |
| Cambiar la música y las voces de esas pantallas | `audio/`, con el nombre del original |

No se puede, sin recompilar: agregar un personaje a la grilla, mover botones, crear pantallas u opciones, ni cambiar las fuentes. Los modelos 3D y las animaciones se pueden reemplazar enteros con su
nombre original, pero no hay herramientas para crearlos.

### Orden cuando hay varios mods

Gana el de más arriba en la lista del launcher (`saves/mods_config.json`). `priority` (0 a 1000, el más alto arriba) solo decide dónde entra un mod nuevo. Si a un mod le falta un archivo, vale el del siguiente y,
al final, el del disco. Las opciones de un mod le ganan a las del launcher mientras esté encendido, y no modifican `saintseiya.ini`.

## Mapa de carpetas

| Carpeta | Qué hay |
|---|---|
| `src/overrides/game/<módulo>/` | El juego original en C++ (qué parte ya es C++ común: ver [Las dos formas del código](#las-dos-formas-del-código)): `fighter` y `combat` (pelea), `ai_cpu`, `camera`, `hud`, `audio`, `dialogue`, `ui_menu`, `mode_select`, `stage`, `story_map`, `scene_objects` (efectos), `formats_io`, `core_engine`, `graphics_vu`, `math3d` |
| `src/overrides/*.inc` | Agregados del port: pantalla ancha (`aspect.inc`), menú ONLINE, 3 contra 3 (`team_battle.inc`), voz latina |
| `src/app/` | `saintseiya.exe`: opciones, ventana, instalación, elección del procesador |
| `src/mods/` | Lectura de `mods/`: manifiesto, sonidos, imágenes, personajes, presets |
| `src/net/`, `src/online/` | Red por UDP y pantalla ONLINE |
| `launcher/` | El launcher |
| `patches/ps2-native-recomp/` | El motor, como serie de parches sobre un proyecto aparte. Ahí están los gráficos (Vulkan y Direct3D 12 en `gs/gpu/`, OpenGL 1.1 en `gs/gl1.cpp`), el brillo, el daño y la sangre |
| `config/symbols/`, `docs/re/` | Nombres, estructuras, datos y hallazgos |

Los nombres viven en tablas, y el código se reescribe a partir de ellas:

| Tabla | Qué nombra | Cómo se ve en el código |
|---|---|---|
| `config/symbols/*.csv` | funciones | `fn::fighter_compute_damage_002A5AF0` |
| `docs/re/STRUCTS.json` (índice legible: `docs/GLOSARIO_ESTRUCTURAS.md`) | campos de objetos y valores de estado | `luchador::id_personaje`, `fase_combate::pelea` |
| `docs/re/DATOS.tsv` | variables y tablas fijas | `gp_::puntero_combate`, `dato::tabla_ids_personaje_seleccion` |
| `docs/v2/symbols_v2.tsv` | todo lo renombrado, con el nombre viejo | |

El paquete para jugar trae la guía, la lista de ganchos y el glosario. Las tablas `config/symbols/`, `docs/re/` y `docs/v2/`, y las herramientas de [Nombres](#editar), están en el repositorio:
<https://github.com/Nicolasalucin/saint-seiya-sanctuary-decomp>. Las marcas `F-0000` y las citas a `FINDINGS.md` son de un registro de trabajo que no se publica: dicen de dónde salió un dato y no hacen falta para usarlo.

## Las dos formas del código

| Módulos | Forma | Qué se puede esperar |
|---|---|---|
| `fighter`, `combat`, `camera`, `ai_cpu`, `hud` | **C++ común**, función por función | Constantes, listas y condiciones con nombre. Es donde conviene empezar |
| `ui_menu`, `mode_select`, `stage`, `story_map`, `scene_objects`, `dialogue`, `audio`, `formats_io`, `core_engine`, `graphics_vu` | **Traducción registro por registro**, en parte a mano y en parte automática (`*_auto.inc`) | Tiene nombres y ganchos, pero se lee como ensamblador. El `*_auto.inc` no se publica: lo genera la preparación desde tu disco |

Una función con gancho tiene una de estas firmas. Conservá la firma, el nombre con su dirección y lo que devuelve:

```cpp
bool nombre_00XXXXXX(Cpu &c);              // *_clean.cpp: corre de una vez y no puede esperar a otro cuadro
Task nombre_00XXXXXX(Guest &g);            // *_tasks.cpp: puede llamar a otras y esperar (co_await)
bool nombre_00XXXXXX(Cpu &c, std::uint32_t depth);   // *_manual.cpp y *_auto.inc: la traducción por registros
```

## Cómo leer el código del juego

Es una traducción fiel del programa de PS2: cada función conserva su dirección al final del nombre y trabaja sobre los registros de la consola.

| En el código | Significa |
|---|---|
| `c.r[a0].w[0]`, `reg(c, a0)` | Primer argumento. `a0` a `a3` son enteros o punteros; `c.f[12]` en adelante, decimales |
| `c.r[v0]`, `c.f[0]` | Lo que devuelve la función |
| `ld32(p + luchador::vida)`, `st32(...)`, `g.read32(...)` | Leer o escribir la memoria del juego |
| `f32(1.0f)` | Un decimal guardado como entero |
| `fp::ee::mul(...)`, `fpu_compare(...)` | Cuentas con el redondeo de la PS2. No las cambies por `*` o `<` |
| `co_await g.invoke(fn::x, dirección)`, `CALL(fn::x, ...)` | Llamar a otra función |
| `c.budget -= 7`, `g.cycles(7)` | Lo que tardaba en la consola. **Tiene que quedar igual**, o cambia el ritmo del juego |
| `YIELD_AT`, `RETURN_FRAME` | Dejar correr a otros hilos y salir de la función |
| `// dato x` al final del renglón | El renglón lee o escribe ese dato en dos pasos |
| `maybe_` en un nombre | Nombre probable, sin confirmar |

En un luchador, `luchador::estado_vida` es la vida de 0 a 100 y `luchador::estado` lo que está haciendo. La lista completa está en el glosario.

## Ganchos `MOD-HOOK`

Un comentario `// MOD-HOOK:` marca un lugar donde se puede cambiar algo sin entender el resto. Dice qué decide, en qué unidades y qué más se ve afectado.

```bash
grep -rn "MOD-HOOK" src launcher patches/ps2-native-recomp/pc2-v2-ganchos.patch
```

La lista completa, con archivo y línea, está en [docs/v2/MOD_HOOKS.md](docs/v2/MOD_HOOKS.md). Los más pedidos:

| Tema | Función | Módulo |
|---|---|---|
| Fórmula del daño | `fighter_compute_damage_002A5AF0` | fighter |
| Golpe recibido: vida, cosmo, daño devuelto, daño de Big Bang Attack | `fighter_take_hit_002A5430` | fighter |
| Qué contactos se atienden | `fighter_check_hits_002A40E0` | fighter |
| Qué pasa al recibir un contacto, según el estado de la víctima | `fighter_receive_contact_002A4200` | fighter |
| Golpe contra la guardia | `fighter_guard_contact_002A4740` | fighter |
| Si el golpe se bloquea, es guardia justa o rompe la guardia | `fighter_guard_impact_0029B1C0` | fighter |
| Qué da una guardia justa (cosmo, freno, invulnerabilidad) | `fighter_enter_just_guard_0111_0029B590`, `dato::guardia_justa_*` | fighter |
| Ventana y pausa de la guardia justa | `fighter_enter_guard_010F_0029B740`, `fighter_tick_just_guard_timers_002A4B90`, `dato::guardia_justa_ventana` y `_pausa` | fighter |
| Qué termina la guardia | `fighter_update_guard_010F_0029AFA0` | fighter |
| Cuánto duran un golpe en guardia y una guardia justa | `fighter_update_guard_hit_0110_0029AE20`, `fighter_update_just_guard_0111_0029ACB0` | fighter |
| Guardia rota: entrada, invulnerabilidad y recuperación | `fighter_enter_guard_break_0112_0029ABC0`, `fighter_update_guard_break_0112_0029AB00` | fighter |
| Aturdimiento de cada golpe | `fighter_start_hit_reaction_002A5C80` | fighter |
| Cuánto dura un tambaleo y cómo termina | `fighter_update_stagger_002998B0` (el desplome, `fighter_update_stagger_0308_002999A0`) | fighter |
| Qué lanzamiento da cada código de ataque | `fighter_start_airborne_reaction_00299430`, tabla `kAirborneReactions` | fighter |
| Impulso e invulnerabilidad al salir despedido | `fighter_enter_airborne_00299340`, `fighter_enter_airborne_0406_00299050` | fighter |
| Choque contra la pared: cuánto queda pegado, daño, rebote | `fighter_enter_airborne_wall_hit_0403_00298C10`, `fighter_update_airborne_wall_hit_0403_00298670` | fighter |
| Aterrizaje y temblor de cámara de cada lanzamiento | `airborne_update_with_falling_motion`, `airborne_update_with_camera`, `dato::temblor_aterrizaje_*` | fighter |
| Golpe contra el suelo y rebote | `fighter_update_ground_hit_00297490`, `fighter_enter_ground_hit_0502_00297640` | fighter |
| Recuperarse de pie al caer | `fighter_try_ground_recovery_00298100`, `dato::tiempo_accion_recuperacion` | fighter |
| Cuánto queda tendido y cómo se levanta | `fighter_update_lying_00297160`, `dato::tiempo_tendido_*` | fighter |
| Cómo queda la víctima de un Big Bang Attack | `fighter_apply_bba_hit_reaction_00297940`, tabla `BbaHitReaction::kStaggers` | fighter |
| Cómo sale despedido quien se queda sin vida | `fighter_dispatch_heavy_hit_reaction_0029A7B0` | fighter |
| Daño al bloquear | `fighter_take_chip_damage_002A4F80` | fighter |
| Tope y piso de la vida | `fighter_add_hp_002A5340` | fighter |
| Ganancia y niveles de cosmo | `fighter_update_cosmo_002B43A0` | fighter |
| Medidor | `fighter_status_add_gauge_002B3D70` | fighter |
| Cuándo entra un Big Bang Attack | `battle_check_bba_hits_00281080` | fighter |
| Gravedad, aterrizaje y velocidad | `fighter_airborne_fall_002989C0`, `fighter_move_by_status_speed_scale_002936B0` | fighter |
| Rondas, reloj y K.O. | `match_state_04_prepare_round_002783C0`, `match_check_round_end_00279EF0` | combat |
| Agresividad de la máquina | `ai_control_try_attack_0033C4D0`, `ai_control_update_0033EB70` | ai_cpu |
| Qué prefiere hacer la máquina | las listas `DecisionList` de `ai_cpu_tasks.cpp` (el orden de `options`) | ai_cpu |
| Dificultad | `ai_control_load_parameters_0033A6E0`, tabla `dato::tabla_parametros_ia` | ai_cpu |
| Distancia y temblor de la cámara | `fight_camera_compute_eye_target_pair_002873A0`, `fight_camera_compute_single_eye_target_00288000`, `fight_camera_commit_00288C00`, `fight_camera_shake_00288D30` | camera |
| Qué suena y a qué volumen | `sound_bank_play_001CC8C0`, `stream_set_volume_scaled_001CE930` | audio |
| Voces y música de las escenas | `scene_command_15_play_voice_001C3190`, `scene_command_18_play_music_001C2FC0` | dialogue |
| Decorado y carga de escenarios | `stage_create_scenery_00166320`, `set_entry_168540` | stage |

En el motor (dentro del parche `pc2-v2-ganchos.patch`; editá el árbol del motor ya preparado):

| Tema | Archivo |
|---|---|
| Qué deja cada golpe (marcas, sangre, pedazos) por personaje | `runtime/src/gs/armor_damage_types.hpp`, tabla `kKnights` |
| Cuánta vida perdida hace falta para cada escalón de daño | el mismo archivo |
| Aspecto de la sangre, gravedad y duración de los pedazos | `runtime/src/vu_wounds.inc` |
| Nivel del brillo de las armaduras | `runtime/src/gs/sheen.hpp`; el dibujo, en `gs/gpu/hwdraw.wgsl` (`material`) |
| Escala interna, proporción y sincronía vertical en Vulkan y Direct3D 12 | `runtime/src/gs/gpu/gpu.cpp` |
| Mezclas y texturas en OpenGL 1.1 | `runtime/src/gs/gl1.cpp` |
| Límite de cuadros e imágenes intermedias | `runtime/src/gs/gpu/motion.cpp` |

## Compilar

Hace falta Windows de 64 bits, Git para Windows, CMake, Ninja, Python 3 y llvm-mingw (clang), además de tu propia imagen del disco europeo. La instalación
de las herramientas está en [docs/SETUP-WINDOWS.md](docs/SETUP-WINDOWS.md). En Git Bash, desde la carpeta del repositorio:

```bash
export SS_ROOT=/c/ruta/motor SS_ISO=/c/ruta/tu_disco.iso
bash tools/run/setup-runtime.sh     # una vez: baja el motor y aplica los parches
bash tools/run/ss-port.sh           # traduce el juego y compila el motor con src/overrides
python tools/setup/fetch_sdl3.py    # una vez: deja SDL3 en build/sdl3, donde CMake lo busca
cmake -S . -B build/native -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DSS_RUNTIME=C:/ruta/motor
cmake --build build/native          # saintseiya.exe (AVX2) y sus pruebas
bash tools/run/build-sse41.sh "$SS_ROOT" build/sse41 8    # saintseiya_sse41.exe
```

- `ss-port.sh` copia `src/overrides` dentro del motor. **Después de cada cambio en `src/overrides` hay que volver a correrlo.**
- **Siempre se compilan los dos.** `saintseiya.exe` abre `saintseiya_sse41.exe` cuando el procesador no tiene AVX2 (`src/app/cpu_check.cpp`). Si uno queda
  viejo, quien juega recibe otro mod según su PC. Código nuevo dentro de `#if defined(__AVX2__)` necesita su versión general afuera.
- El launcher se compila con `scripts/build-windows.ps1`.
- Los cambios del motor se guardan como un parche nuevo al final de `patches/ps2-native-recomp/SERIES`, con rutas que empiecen en `runtime/src/`.

## Editar

**Daño, vida y cosmo.** Buscá la función en la tabla de ganchos y cambiá la constante que dice el comentario. Muchos valores no están en el código sino en el
ejecutable del disco: por ejemplo `dato::danio_factor_ataque_cosmo` es una tabla de decimales en `0x46FA30`. Para cambiarlos sin tocar tu disco, reemplazá
la lectura por tu valor en la función que la usa.

**Las notas y los puntos de la ronda.** `combat_compute_round_result_scores_003B4390` (`combat_round_clean.cpp`) sigue leyendo sus escalones del ejecutable: `dato::puntaje_*` (cada parcial),
`dato::limites_nota_*` (cada nota), `dato::puntos_por_nota` y `dato::puntos_por_nota_global`. Menos es mejor: 0 es la mejor nota y 5 la peor.

**Tablas de saltos que ya no se leen de los datos.** Algunas funciones elegían el camino con una tabla del ejecutable, y ahora la decisión está en el código: cambiar esos bytes no hace nada.
`0x46F280` y `0x46F260` (si un luchador ya está quieto para cerrar la ronda) son `is_settled`, en `combat_round_clean.cpp`. `0x46F630` es qué tambaleo da cada código del 9 al 17 al final de un Big Bang Attack.
`0x46F390` es qué función atiende cada fase del combate: ahora es `kPhases`, en `battle_dispatch_phase_00281640` (`combat_round_clean.cpp`).
`0x46F200` son los pasos del festejo del ganador: ahora es el `switch` de `match_state_09_win_or_lose_00276E20` (`combat_round_clean.cpp`).
`0x479170` es qué hace cada instrucción del guion de la carrera: ahora es `EventScript::run_one`, en `event_script_run_00332530` (`combat_event_clean.cpp`).
`0x46F450` es qué hace cada comando del guion de un movimiento: las 119 entradas (0 a 118) ahora son `ScriptCommand::run` (`fighter_command_clean.cpp`).
`0x480A60` es desde dónde se mira el primer plano de un ataque: las ocho entradas hacían lo mismo, y ahora es una cuenta en `fight_camera_start_closeup_003C1280` (`camera_fight_clean.cpp`). Los ángulos se siguen leyendo: `dato::camara_primer_plano_direcciones`.
`0x46F3C0` es qué función atiende cada modo de la cámara de la pelea: ahora es el `switch` de `fight_camera_dispatch_mode_00289550` (`camera_fight_clean.cpp`). Otras
tablas de saltos, con sus entradas: `docs/v2/pelea_tablas_saltos.md`, en el repositorio.

**La cámara de la pelea.** `fight_camera_update_002896C0` (`camera_fight_clean.cpp`) corre un cuadro entero: ahí se agrega un ajuste propio del ojo o del objetivo, antes de entregarlos. La distancia, la altura y cuánto se
aleja en un salto son las constantes de `PairView`, y con un solo luchador, las de `fight_camera_compute_single_eye_target_00288000`. Negativo es hacia arriba. Un modo nuevo va en `fight_camera_dispatch_mode_00289550`.
Qué tan rápido sigue la pelea sale de `FightView` (los márgenes de la pantalla y cuánto aprieta el paso) y de `dato::camara_rapidez_*`. El choque con el escenario está en `fight_camera_avoid_stage_00288D40`, y durante la pelea está apagado: para prenderlo, ver el gancho de esa función.
Los otros planos: la entrada es `EntranceShot` (distancia y alturas) y `fight_camera_update_rising_entrance_shot_002886C0` (desde cuánto más arriba baja y en cuántos cuadros); el medidor lleno, `GaugeFullShot` y `dato::camara_medidor_*` (cuánto dura,
cuánto gira, distancia y alturas, y cuánto se frena el rival); el plano fijo de los dos, `fight_camera_mode_10_00284BA0`. Los `dato::` están en los datos del juego: se cambian ahí o se reemplaza la lectura.
El primer plano de un ataque sale de `luchador::primer_plano_id` y los campos que siguen: su número dice, cifra por cifra, qué punto del cuerpo, cuánto más arriba, a quién y desde dónde (ver `fight_camera_start_closeup_003C1280`); el encuadre es `CloseupFrame`, y el corte de cámara al terminar, `object_dispatch_by_state_value_00289400`.
La cámara del Big Bang Attack es `BigBangShot` (de qué costado se para, cuánto dura cada paso, cuánto se frena el mundo y cuánto oscurece la pantalla), y lo que se vuelve transparente si tapa a los luchadores, `BlockerFade`: `dato::escenario_opacidad_si_tapa` y `dato::escenario_opacidad_rapidez`. Las dos en `camera_fight_clean.cpp`.
La lente de todas las cámaras sale de `focal_distance`; las cámaras animadas (entradas, técnicas, escenas) se tocan en `camera_rig_sample_animation_00158CA0` y su velocidad en `camera_rig_advance_animation_001588C0`; y el último lugar donde cambiar hacia dónde mira cualquiera es `camera_rig_look_at_001597F0`.
La sombra de los luchadores tiene su propia cámara: `object_resolve_via_table_and_build_matrices_002750C0`. Todas en `camera_clean.cpp`, menos la velocidad, que está en `camera_tasks.cpp`.

**Cómo decide la máquina.** Según lo que esté haciendo su luchador se recorre una lista (`DecisionList`, en `ai_cpu_tasks.cpp`) hasta que una opción sale: quieto, `ai_control_decide_0033A5E0`; caminar y correr, `decide_full_list_0033A4C0`; guardia, `decide_charge_revive_attack_cosmo_0033A1F0`;
carrera, `decide_charge_revive_attack_guard_0033A2F0`; embestida, `decide_revive_attack_guard_dash_0033A3C0`; guardia justa, `decide_walk_revive_attack_sidestep_0033A120`; atacando, `try_bab0_special_revive_0033A0A0`. Para cambiar la preferencia se mueve el renglón entero de la opción.
Las probabilidades salen de los 14 parámetros del nivel (`dato::tabla_parametros_ia`) y los sorteos por tiempo dan lo mismo a cualquier velocidad. Todos los números salen de un solo generador: pedir uno de más o de menos cambia el resto de la pelea, y ONLINE dejan de coincidir los que tengan versiones distintas.
Qué tan buena es: `kEasiest` y `kHardest` (los dos extremos, en `ai_cpu_tasks.cpp`) y `dato::tabla_parametros_ia`; `ai_blend_level_parameters_by_difficulty_0033F290` los mezcla según la dificultad. Las acciones: `ai_control_try_cosmo_0033B530` y `ai_control_try_charge_cosmo_0033E760` (juntar cosmo),
`ai_roll_chance_to_trigger_special_0033BAB0` (encadenar golpes), `ai_control_try_special_0033B880` (rematar con una técnica; la lista es `dato::tecnicas_al_azar_ia`), `ai_control_try_dash_0033D720` (correr) y `ai_control_try_walk_0033E630` (caminar).
El ritmo (cuánto espera entre una decisión y otra): `ai_control_update_0033EB70`. Cómo cambia al perder vida: `ai_control_load_parameters_0033A6E0`. Qué ataque prefiere según la distancia y la amenaza: `ai_control_pick_attack_0033BE90`. Cada cuánto busca el Big Bang Attack y cuándo se arrepiente: `ai_control_try_big_bang_attack_0033AE50`. Resucitar: `ai_control_try_revive_0033B190`.
Cuánto ataca: `ai_control_try_attack_0033C4D0`. Cuánto se cubre, cuándo busca la guardia justa y con qué contesta: `ai_control_try_guard_0033CFA0`. Qué le parece peligroso y qué una ocasión: las tablas `dato::peligro_por_estado` y `dato::ocasion_por_estado` (con sus `_por_variante`), que leen `ai_score_danger_00338D60` y `ai_score_opening_00338890`.
Cuánto y hacia dónde se mueve: `ai_control_try_sidestep_0033DA80`. **La dificultad de cada nivel** son los números de `src/overrides/game/ai_cpu/ai_cpu_levels.inc`: 45 juegos de parámetros y, en `kParametersOfLevel`, cuál usa cada uno de los 75 niveles.
Los botones de los minijuegos están en `decide_by_parameter_chance_003397E0` (forcejeo), `decide_by_counter_and_chance_00339950` (contestar un Big Bang Attack) y `decide_by_times_revived_003396E0` (resucitar). Los niveles 43 a 69 van de a tres a las clases 0, 1 y 2 (`ai_classify_code_into_three_classes_0033F240`).

**Lo que un luchador hace en cada cuadro.** `fighter_update_0029FC50` (`fighter_update_clean.cpp`) corre sus fases en el orden de `FighterUpdate::run_frame`: ahí se agrega una nueva o se saca una. El orden importa: cada fase puede
leer lo que escribió la anterior. El veneno y las curaciones, el cosmo que sube con el medidor alto y el apuro del reloj del Big Bang Attack salen del ejecutable: `dato::vida_*_por_segundo_efecto_*`, `dato::medidor_da_cosmo_*` y
`dato::bba_reloj_factor_efecto_7`.

**Lo que trae un ataque.** El guion de cada movimiento es una lista de comandos, y `ScriptCommand` (`fighter_command_clean.cpp`) dice qué hace cada uno: `damage` (daño), `knockback` (empuje), `hit_stop` (freno), `part_hits` (qué parte
pega), `closeup` (primer plano) y `effect_at_*` (efectos). Cambiar uno ahí cambia todos los ataques que lo usan. También
están `cosmo` (lo que cuesta o da), `open_window` (ventanas de botones), `push_priority` (atravesar al rival o no ceder), `ailment` (estado alterado), `time_scale` (cámara lenta) y `random_voice`. El golpe de lo que se lanza se arma aparte,
con los comandos `kThrown*`: llenan `luchador::parametros_guion`, y cada proyectil se lo lleva al salir. Un comando propio usa un número desde 119.
Un número de efecto nuevo hay que agregarlo en `kEffectIndices` (`fighter_clean.cpp`), si no el juego no lo encuentra; agregarlo o cambiar el orden cambia los ciclos.

**Un personaje, una acción o una fase en particular.** Los valores con nombre están entre `VALORES-BEGIN` y `VALORES-END` en `src/overrides/overrides.cpp`:
`personaje::shun`, `accion_luchador::aura_cosmo`, `fase_combate::pelea`. Buscá ese nombre en `src/overrides/game` para ver dónde se decide. El comentario de
cada grupo dice en qué campos se guarda. Los números de personaje 24 a 28 siguen sin nombre porque no se comprobó quiénes son. Para agregar un valor, sumá la
línea ahí y corré `valores_con_nombre.py`.

**Gráficos.** El último paso de la imagen es un mod de carpeta (`blit.wgsl`). El brillo, las grietas y la sangre están en el motor. Con OpenGL 1.1 no hay
sombreadores: el programa apaga ahí el brillo, el daño y la sangre, y cualquier efecto nuevo tiene que hacer lo mismo (`armor_switches` en
`src/app/settings.cpp`).

**Audio y textos.** Van por carpeta. Un texto más grande que el original puede no entrar en la memoria reservada; `tools/validar_mod.py` lo avisa.

**Nombres.** Si entendiste una función o un campo, agregalo a la tabla que corresponda y pasá las herramientas, en este orden:

```bash
python tools/re/apply_names.py && python tools/re/legible.py && python tools/re/apply_structs.py
python tools/re/campos_por_huella.py && python tools/re/valores_con_nombre.py && python tools/re/datos.py
python tools/re/campos_en_comentarios.py && python tools/re/ganchos.py
```

Con `--check` ninguna escribe. La primera vez que corras `legible.py` en el repositorio, saca de `fn_names.inc` los nombres que solo usa el código automático (que no se publica): es normal y no cambia el juego. `game/fn_names.inc`, `game/datos.inc` y el bloque `STRUCTS` de `overrides.cpp` se generan: no los edites a mano.

## Comprobar un cambio

| Quiero saber | Cómo | Tarda |
|---|---|---|
| Que los nombres y las tablas siguen de acuerdo | las herramientas de arriba con `--check` (con `PYTHONUTF8=1`) | segundos |
| Las pruebas nativas | `ctest` dentro de `build/native` y `build/launcher` | 1 min |
| Que la pelea sigue idéntica | la misma pelea con el programa de antes y con el tuyo, sin ventana (`--headless`, `--press`; ver `saintseiya.exe --help`), y comparar las capturas | unos minutos |

- Las capturas de referencia se hacen **en la misma PC**, con el programa sin tu cambio: dos placas de video pueden diferir en un tono.
- Un mod que cambia el daño **tiene que** dar distinto en la puerta de combate. Compará entonces dos corridas de tu versión entre sí.
- Probá los dos ejecutables. Para forzar el de reserva: `PS2_CPU_CHECK=sse41`.

## ONLINE

Las dos PC calculan la pelea por su cuenta y tienen que llegar a lo mismo. Un cambio en `src/overrides` solo sirve en línea si los dos lo tienen: subí
`kProtocol` en `src/net/session.cpp` para que las versiones distintas no se emparejen. Nada que solo se ve (sangre, marcas) puede cambiar la memoria del juego ni
usar su generador de azar.

## Relación con la carpeta `mods/`

`src/mods/manifest.cpp` lee `mod.json`, `cascade.cpp` arma la lista de archivos por orden, `src/app/mods_host.cpp` se
los pasa al motor. Si tu cambio puede ser una opción de `mod.json` o de `config/`, agregala ahí (`src/mods/presets.cpp`) en vez de fijarla en el código: así
otros la combinan con sus mods. Los programas dentro de un mod (`plugins/`) todavía no existen; el diseño está en
[docs/MODS_API_V091.md](docs/MODS_API_V091.md).

## Lo que no se publica

La imagen del disco, sus archivos, tu carpeta `assets/`, las capturas y lo que exporta `--export-mod-base`. Un mod lleva solo lo que hiciste vos.
