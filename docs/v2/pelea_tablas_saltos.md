# Tablas de saltos de pelea

Leídas del ejecutable del disco (`SLES_532.01`) el 2026-12-27. Son direcciones de código de la función que usa cada tabla, y todas existen como etiqueta en su traducción. Ninguna entrada cae fuera de su función.

## `0x46A170`, 24 entradas: `bba_variant_count_001D8620`

Se elige con el id de personaje de base (0 a 23). El destino es la cantidad de variantes del Big Bang Attack.

| Destino | Contesta | Índices |
|---|---|---|
| `0x1D8660` | 3 | 0, 1, 2, 3, 9, 10, 12, 13, 15, 18, 19 |
| `0x1D8668` | 2 | 4, 8, 11, 14, 16 |
| `0x1D8670` | 1 | 5, 6, 7, 17, 20, 21, 22, 23 |

`0x1D8674` (contesta 0) no está en la tabla: ahí van los ids de 24 en adelante. Coincide con F-0153 en los 24 personajes.

## `0x46F220`, 15 entradas: `match_update_00279C50` (`dato::tabla_estados_partida`)

Se elige con el estado de la partida. Sin repetidos.

| Índice | Destino | Índice | Destino | Índice | Destino |
|---|---|---|---|---|---|
| 0 | `0x279C88` | 5 | `0x279CD8` | 10 | `0x279DBC` |
| 1 | `0x279C98` | 6 | `0x279CE8` | 11 | `0x279E10` |
| 2 | `0x279CA8` | 7 | `0x279CF8` | 12 | `0x279EB0` |
| 3 | `0x279CB8` | 8 | `0x279D08` | 13 | `0x279EC0` |
| 4 | `0x279CC8` | 9 | `0x279DAC` | 14 | `0x279ED0` |

Los estados 0 a 7, 9 y 12 llaman a su `match_state_NN`; 13, a `match_step_end_fade_and_state_14_00276730`; 14, a `match_step_teardown_by_state_420_00276280`.

## `0x470190`, 10 entradas: `func_002B38A0` (`dato::tabla_saltos_ids_16`)

Se elige con `a0 - 16` (ids 16 a 25). Van en orden y sin repetidos. El factor es el que deja cada destino en la traducción.

| Índice | Id | Destino | Factor |
|---|---|---|---|
| 0 | 16 | `0x2B38D8` | 0,24 |
| 1 | 17 | `0x2B38EC` | 0,24 |
| 2 | 18 | `0x2B3900` | 0,24 |
| 3 | 19 | `0x2B3914` | 0,21 |
| 4 | 20 | `0x2B3928` | 0,2 |
| 5 | 21 | `0x2B393C` | 0,15 |
| 6 | 22 | `0x2B3950` | 0,18 |
| 7 | 23 | `0x2B3964` | 0,2 |
| 8 | 24 | `0x2B3978` | 0,15 |
| 9 | 25 | `0x2B398C` | 0,15 |

## `0x46A000`, 8 entradas: `scene_build_sprites_and_fades_001D7190`

Se elige con el número de elemento de la escena. **Hay repetidos:** 2 y 4 van al mismo lugar, y 3 y 5 también.

| Índice | Destino |
|---|---|
| 0 | `0x1D7428` |
| 1 | `0x1D7458` |
| 2 y 4 | `0x1D7490` |
| 3 y 5 | `0x1D7488` |
| 6 | `0x1D75A0` |
| 7 | `0x1D7598` |

`0x1D7488` solo pone `s0` en 1 y sigue en `0x1D7490`; `0x1D7598` hace lo mismo y sigue en `0x1D75A0`.

## `0x46F370`, 7 entradas: `battle_phase_win_lose_scene_0027C640`

Se elige con el paso de la escena. Sin repetidos.

| Índice | Destino |
|---|---|
| 0 | `0x27C688` |
| 1 | `0x27C834` |
| 2 | `0x27CB6C` |
| 3 | `0x27CB98` |
| 4 | `0x27CBD8` |
| 5 | `0x27CC74` |
| 6 | `0x27CCD4` |

## Dos datos de `fighter_dispatch_action_0029E7C0`

No son listas: la función lee **un solo `u16`** de cada dirección, siempre el mismo. Los pasa a decimal y son los cuadros de mezcla que recibe `fighter_enter_idle_0100_0029DE50`.

| Dirección | Valor | Se lee en |
|---|---|---|
| `0x46F880` | 8 | `0x29EBBC` |
| `0x46F890` | 8 | `0x29ECDC` |

La misma función lee también `0x46F870` (`dato::carrera_mezcla_reposo`, 8) en `0x29EC74`.
`29E7C0` ya está convertida: los tres valores tienen nombre en `docs/re/DATOS.tsv`. Los demás datos de pelea están en `docs/v2/pelea_constantes_disco.md`.
