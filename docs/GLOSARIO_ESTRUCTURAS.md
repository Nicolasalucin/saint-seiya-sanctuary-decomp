# Glosario de estructuras

Generado desde `docs/re/STRUCTS.json` (la fuente; la evidencia completa está ahí). `confirmado` = confianza "alta"; `probable` = media, baja o sin marcar.
Los desplazamientos son constantes (`estructura::campo`), no `struct` de C++ superpuestos sobre la memoria de PS2: por eso no hay `static_assert(offsetof(...))`.

## `gestor_315240`

Funciones: 0x00315100, 0x00315190, 0x00315240

| Desplazamiento | Campo | Estado |
|---|---|---|
| +160 | `frecuencia` | probable |

## `pantalla_idiomas`

Funciones: 0x00355780, 0x00355C80, 0x00356340

| Desplazamiento | Campo | Estado |
|---|---|---|
| +72 | `mascara_filas` | probable |
| +76 | `mascara_columnas` | probable |
| +88 | `texturas` | probable |
| +92 | `sprites` | probable |
| +96 | `cursor` | probable |
| +108 | `fondo` | probable |

## `escritor_paquetes`

Funciones: 0x00325650, 0x00325720

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `puntero_escritura` | probable |

## `lista_de_vectores`

Funciones: 0x0031C370, 0x0031C430

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `vectores` | probable |
| +213 | `cantidad` | probable |

## `objeto_vec672`

Funciones: 0x0015CF20, 0x001B8B80

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `vector_672` | probable |

## `estado_luchador`

Funciones: 0x002B43A0

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `ataque_danio` | confirmado |
| +4 | `ataque_velocidad_horizontal` | probable |
| +8 | `ataque_frenado_horizontal` | probable |
| +12 | `ataque_velocidad_subida` | probable |
| +16 | `ataque_duracion_tambaleo` | probable |
| +20 | `ataque_efecto` | probable |
| +22 | `ataque_sonido` | probable |
| +24 | `ataque_sonido_banco2` | probable |
| +32 | `ataque_vector` | probable |
| +48 | `ataque_freno_escala` | probable |
| +52 | `ataque_freno_duracion` | probable |
| +56 | `ataque_freno_activo` | probable |
| +58 | `ataque_id_objeto_adjunto` | probable |
| +60 | `ataque_estado_alterado` | probable |
| +64 | `ataque_estado_duracion` | probable |
| +68 | `ataque_tipo_bloqueo` | probable |
| +70 | `ataque_quita_vida_en_guardia` | probable |
| +71 | `ataque_conserva_caida` | probable |
| +82 | `nivel_cosmo` | probable |
| +86 | `nivel_medidor` | confirmado |
| +88 | `vida_max` | probable |
| +92 | `vida` | confirmado |
| +96 | `cosmo` | confirmado |
| +100 | `cosmo_al_iniciar_bba` | probable |
| +104 | `medidor` | confirmado |
| +108 | `medidor_anterior` | probable |
| +112 | `danio_acumulado` | confirmado |
| +124 | `efectos` | confirmado |
| +268 | `factor_danio_infligido` | probable |
| +272 | `factor_danio_recibido` | probable |
| +292 | `medidor_pendiente` | probable |
| +302 | `contador_veces_victima` | probable |
| +304 | `tiempo_sin_vida` | probable |
| +308 | `registro_combate` | probable |
| +312 | `tabla_virtual_registro` | probable |
| +400 | `eventos_linea_tiempo` | probable |
| +416 | `objeto_vector_luz` | probable |
| +464 | `filtros_vector_celda` | probable |
| +676 | `ventana_repetir_guardia` | probable |
| +748 | `marca_golpe_bba` | probable |
| +763 | `marca_contacto_recibido` | probable |
| +766 | `escala_tiempo_activa` | probable |
| +784 | `longitud_curva` | probable |
| +788 | `distancia_recorrida_curva` | probable |
| +800 | `posicion_previa_curva_x` | probable |
| +804 | `posicion_previa_curva_y` | probable |
| +808 | `posicion_previa_curva_z` | probable |
| +812 | `posicion_previa_curva_w` | probable |
| +858 | `bandera_luz_por_celda` | probable |
| +864 | `posicion_suelo` | probable |
| +884 | `ajuste_limite_inferior` | probable |
| +917 | `indice_choque_primero` | probable |
| +918 | `indice_choque_segundo` | probable |
| +992 | `apoyo_a_bandera_inicial` | probable |
| +993 | `apoyo_a_bandera_segunda` | probable |
| +1056 | `apoyo_a_reloj` | probable |
| +1072 | `apoyo_b_bandera_inicial` | probable |
| +1073 | `apoyo_b_bandera_segunda` | probable |
| +1136 | `apoyo_b_reloj` | probable |
| +1254 | `ventana_conserva_cuadro` | probable |
| +1260 | `ventana_cuadro_al_fallar` | probable |
| +1414 | `recibe_contraataque` | probable |
| +1424 | `ultima_posicion_libre` | probable |
| +1472 | `paso_escena_guion` | probable |
| +1588 | `reloj_medidor_lleno` | probable |
| +1600 | `nodo_propio` | probable |
| +1664 | `objeto_base_virtual` | probable |

## `barra_vida_hud`

Funciones: 0x001C8330

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `vida` | confirmado |
| +4 | `vida_retrasada` | confirmado |
| +8 | `ritmo_bajada` | confirmado |

## `luchador`

Funciones: 0x0029B590

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `tabla_virtual` | confirmado |
| +20 | `escala_tiempo` | probable |
| +24 | `dt` | confirmado |
| +32 | `escala_tiempo_aplicada` | probable |
| +36 | `escala_tiempo_pedida` | probable |
| +40 | `duracion_escala_tiempo` | probable |
| +44 | `par_de_arreglos_a` | probable |
| +56 | `tabla_virtual_arreglo_a` | probable |
| +60 | `par_de_arreglos_b` | probable |
| +72 | `tabla_virtual_arreglo_b` | probable |
| +76 | `tabla_virtual_base_1` | probable |
| +80 | `puntero_nodo` | confirmado |
| +88 | `puntero_equipo` | probable |
| +96 | `rival` | confirmado |
| +100 | `cuerpos_en_contacto` | probable |
| +108 | `codigo_vigente` | probable |
| +110 | `codigo_pendiente` | probable |
| +112 | `pos_x` | confirmado |
| +116 | `pos_y` | probable |
| +120 | `pos_z` | confirmado |
| +124 | `pos_w` | confirmado |
| +128 | `delta_x` | confirmado |
| +132 | `delta_y` | probable |
| +136 | `delta_z` | confirmado |
| +140 | `delta_w` | probable |
| +160 | `radio_cuerpo` | probable |
| +164 | `prioridad_empuje` | probable |
| +166 | `medir_si_esta_quieto` | probable |
| +192 | `modelo` | probable |
| +448 | `puntero_base_virtual` | probable |
| +468 | `tabla_virtual_base_2` | probable |
| +480 | `matriz_mundo` | confirmado |
| +624 | `tabla_virtual_base_3` | probable |
| +896 | `reproductor_movimiento` | probable |
| +924 | `datos_movimiento_actual` | probable |
| +952 | `tabla_virtual_base_4` | probable |
| +960 | `datos_accion_actual` | probable |
| +1024 | `animacion_terminada` | probable |
| +1056 | `indice_nodo_contacto` | probable |
| +1072 | `puntero_nodo_copia` | probable |
| +1078 | `id_personaje` | confirmado |
| +1736 | `id_movimiento_actual` | probable |
| +7136 | `partes_golpeables` | probable |
| +15008 | `parametros_guion` | probable |
| +15104 | `pistas_movimiento` | probable |
| +15108 | `bandera_pistas_movimiento` | probable |
| +16216 | `tabla_virtual_base_5` | probable |
| +16224 | `estado` | confirmado |
| +16232 | `frenado_horizontal` | probable |
| +16306 | `estado_nivel_cosmo` | probable |
| +16312 | `estado_vida_max` | probable |
| +16316 | `estado_vida` | confirmado |
| +16320 | `estado_cosmo` | confirmado |
| +16336 | `estado_danio_acumulado` | confirmado |
| +16340 | `marcado_por_bba` | probable |
| +16524 | `veces_resucitado` | probable |
| +16532 | `registro_combate` | probable |
| +16612 | `banco_sonidos` | probable |
| +16616 | `banco_voces` | probable |
| +16620 | `control` | confirmado |
| +16628 | `bufer_sonido` | probable |
| +16632 | `peticion_sonido` | probable |
| +16816 | `estado_accion` | confirmado |
| +16818 | `accion` | confirmado |
| +16820 | `variante` | confirmado |
| +16824 | `angulo_orientacion` | probable |
| +16828 | `tabla_virtual_valor_nodo` | probable |
| +16838 | `banderas_guion` | probable |
| +16848 | `vel_x` | probable |
| +16852 | `vel_y` | confirmado |
| +16856 | `vel_z` | probable |
| +16860 | `vel_w` | probable |
| +16864 | `velocidad_caida` | probable |
| +16868 | `tiempo_accion` | confirmado |
| +16872 | `tiempo_invulnerable` | confirmado |
| +16876 | `tiempo_sin_control` | probable |
| +16880 | `tiempo_tendido` | probable |
| +16884 | `duracion_tambaleo` | probable |
| +16892 | `ventana_guardia_justa` | confirmado |
| +16896 | `pausa_guardia_justa` | confirmado |
| +16904 | `id_objeto_adjunto` | probable |
| +16908 | `objeto_adjunto` | probable |
| +16912 | `golpe_por_cerrar` | probable |
| +16920 | `reloj_efecto` | probable |
| +16924 | `revivir_onda_lanzada` | probable |
| +16925 | `revivir_onda_terminada` | probable |
| +16928 | `puede_resucitar` | probable |
| +16932 | `velocidad_horizontal` | probable |
| +16936 | `velocidad_subida` | probable |
| +16940 | `temporizador_ranuras` | probable |
| +16955 | `marca_golpe_conectado` | probable |
| +16956 | `marca_golpe_suelto_conectado` | probable |
| +16957 | `contacto_atendido` | probable |
| +16958 | `codigo_golpe_en_aire` | probable |
| +16961 | `suavizar_orientacion` | probable |
| +16962 | `bba_variante` | confirmado |
| +16966 | `ataque_agarrable` | probable |
| +16968 | `escala_animacion` | probable |
| +16985 | `rival_contra_la_pared` | probable |
| +16986 | `movimiento_suspendido` | probable |
| +16988 | `chocan_bba` | probable |
| +16989 | `tiene_golpe_activo` | probable |
| +16992 | `bba_atacante` | confirmado |
| +16996 | `bba_recibido` | confirmado |
| +17000 | `bba_danio` | confirmado |
| +17004 | `curva_seguida` | probable |
| +17041 | `bandera_revivir_sin_cosmo` | probable |
| +17072 | `detectar_suelo` | probable |
| +17073 | `bandera_choque_escenario_activo` | probable |
| +17080 | `toca_suelo` | confirmado |
| +17088 | `punto_triangulo_celda` | probable |
| +17108 | `ajuste_limite_inferior` | probable |
| +17112 | `ajuste_limite_superior` | probable |
| +17120 | `choque_escenario` | probable |
| +17200 | `tiempo_acumulado_movimiento` | probable |
| +17216 | `apoyo_a` | probable |
| +17217 | `apoyo_a_marca` | probable |
| +17218 | `apoyo_a_en_suelo` | probable |
| +17296 | `apoyo_b` | probable |
| +17297 | `apoyo_b_marca` | probable |
| +17298 | `apoyo_b_en_suelo` | probable |
| +17376 | `vector_celda` | probable |
| +17392 | `normal_celda` | probable |
| +17408 | `sobre_celda` | probable |
| +17424 | `lejos_del_rival` | probable |
| +17428 | `primer_plano_id` | probable |
| +17430 | `primer_plano_duracion` | probable |
| +17432 | `primer_plano_pedido` | probable |
| +17436 | `primer_plano_parametro_f12` | probable |
| +17440 | `primer_plano_parametro_f13` | probable |
| +17444 | `primer_plano_dur_escala` | probable |
| +17448 | `primer_plano_escala_tiempo` | probable |
| +17452 | `primer_plano_corte_final` | probable |
| +17456 | `primer_plano_parametro_f16` | probable |
| +17460 | `primer_plano_giro_b` | probable |
| +17464 | `primer_plano_vel_distancia` | probable |
| +17468 | `primer_plano_vel_altura` | probable |
| +17472 | `bba_al_impactar` | probable |
| +17476 | `ventana_tipo` | probable |
| +17480 | `ventana_tiempo` | probable |
| +17488 | `ventana_acertada` | probable |
| +17489 | `ventana_recien_abierta` | probable |
| +17492 | `tabla_sorteo_ia` | probable |
| +17621 | `aviso_para_ia` | probable |
| +17630 | `golpes_seguidos` | confirmado |
| +17632 | `tiempo_golpes_seguidos` | probable |
| +17636 | `golpes_seguidos_dados` | probable |
| +17648 | `posicion_previa` | probable |
| +17664 | `posicion_buscada` | probable |
| +17684 | `reloj_efecto_bba` | probable |
| +17688 | `frenar_empuje` | probable |
| +17712 | `velocidad_avance_guion` | probable |
| +17716 | `velocidad_vertical_guion` | probable |
| +17720 | `aceleracion_vertical_guion` | probable |
| +17728 | `distancia_previa_guion` | probable |
| +17744 | `bba_personaje` | confirmado |
| +17756 | `tecnicas_bloqueadas` | probable |
| +17758 | `bba_pedido` | confirmado |
| +17776 | `color_luz_ambiente` | probable |
| +17792 | `color_tinte_efecto` | probable |
| +17808 | `bandera_fin_carrera` | probable |

## `reloj_combate`

Funciones: 0x001C6790, 0x001C6D00

| Desplazamiento | Campo | Estado |
|---|---|---|
| +66 | `banderas` | probable |
| +76 | `dibujos` | probable |
| +80 | `segundos` | confirmado |
| +84 | `transcurridos` | probable |
| +88 | `opacidad` | probable |

## `combate`

Funciones: 0x00281200, 0x00283420

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `fase` | confirmado |
| +20 | `tabla_virtual_base_1` | probable |
| +36 | `tabla_virtual_base_2` | probable |
| +56 | `tabla_virtual_base_3` | probable |
| +60 | `paso` | confirmado |
| +64 | `control_escala_tiempo` | probable |
| +68 | `enlace_lista_siguiente` | probable |
| +76 | `tabla_virtual_base_4` | probable |
| +84 | `escala_tiempo` | probable |
| +88 | `dt` | confirmado |
| +96 | `escala_tiempo_aplicada` | probable |
| +100 | `escala_tiempo_pedida` | probable |
| +104 | `duracion_escala_tiempo` | probable |
| +112 | `camara_vista` | probable |
| +124 | `camara` | confirmado |
| +136 | `banco_sonidos` | probable |
| +268 | `efecto_creado_primero` | probable |
| +272 | `efecto_creado_segundo` | probable |
| +276 | `equipos` | confirmado |
| +404 | `indice_activo_equipo_1` | probable |
| +408 | `equipo_segundo` | probable |
| +536 | `indice_activo_equipo_2` | probable |
| +544 | `camara_pelea` | confirmado |
| +1156 | `hud` | confirmado |
| +1160 | `escenario` | probable |
| +1976 | `gestor_efectos` | probable |
| +1980 | `escena` | probable |
| +1984 | `guion` | probable |
| +1992 | `escena_atacante` | confirmado |
| +1996 | `escena_victima` | confirmado |
| +2000 | `escena_variante` | confirmado |
| +2004 | `escena_danio` | probable |
| +2008 | `ganador` | confirmado |
| +2012 | `perdedor` | confirmado |
| +2016 | `voz_final` | probable |
| +2017 | `fin_escena_victoria` | confirmado |
| +2018 | `fin_fase_6` | confirmado |
| +2204 | `voz_charla` | probable |
| +2208 | `tiempo_acumulado` | probable |
| +2228 | `golpes_anulados` | confirmado |
| +2234 | `sin_entrada` | confirmado |
| +2235 | `control_bloqueado` | confirmado |
| +2237 | `entrada_pendiente` | confirmado |
| +2238 | `saltar_entrada` | probable |
| +2252 | `bufer_propio_1` | probable |
| +2256 | `ventana_charla` | probable |
| +2260 | `bufer_propio_2` | probable |

## `hud`

Funciones: 

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `barra_vida_1` | confirmado |
| +80 | `barra_vida_2` | confirmado |
| +84 | `reloj` | confirmado |
| +96 | `mensaje_tutorial` | probable |

## `camara`

Funciones: 0x0031A3D0, 0x0015E490

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `vista` | confirmado |
| +64 | `proyeccion` | confirmado |
| +128 | `ojo` | confirmado |
| +144 | `angulos` | confirmado |
| +160 | `direccion` | confirmado |
| +176 | `tabla_virtual` | probable |
| +192 | `area_pantalla` | probable |
| +196 | `tabla_virtual_secundaria` | probable |
| +256 | `vista_presentada` | probable |
| +320 | `proyeccion_presentada` | probable |
| +672 | `gestor_tareas` | probable |
| +784 | `controlador` | confirmado |
| +916 | `medio_fov` | confirmado |

## `controlador_camara`

Funciones: 0x001597F0, 0x00158BA0, 0x00158CA0, 0x001588C0

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `camara` | confirmado |
| +16 | `ojo` | confirmado |
| +32 | `objetivo` | confirmado |
| +48 | `giro` | confirmado |
| +64 | `animacion` | confirmado |
| +68 | `claves_ojo` | confirmado |
| +72 | `claves_objetivo` | confirmado |
| +76 | `claves_giro` | confirmado |
| +80 | `claves_fov` | confirmado |
| +96 | `origen` | confirmado |
| +112 | `tiempo` | confirmado |
| +116 | `tiempo_retenido` | probable |
| +120 | `retenido` | probable |
| +124 | `tabla_virtual` | probable |

## `camara_pelea`

Funciones: 0x00288C00, 0x00288D30, 0x00289550, 0x002896C0, 0x00288D40, 0x00288F70

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `reloj_modo` | confirmado |
| +4 | `espera_cambio_de_lado` | confirmado |
| +8 | `luchador` | confirmado |
| +12 | `paso_modo` | probable |
| +16 | `tiempo_modo` | probable |
| +64 | `animacion` | probable |
| +72 | `interpolador_guinada` | probable |
| +76 | `tabla_virtual_interpolador_a` | probable |
| +80 | `interpolador_b` | probable |
| +84 | `tabla_virtual_interpolador_b` | probable |
| +88 | `rapidez_seguimiento` | confirmado |
| +96 | `posicion_previa_a_x` | probable |
| +100 | `posicion_previa_a_y` | probable |
| +104 | `posicion_previa_a_z` | probable |
| +112 | `posicion_previa_b` | probable |
| +128 | `temblor` | confirmado |
| +132 | `temblor_caida` | confirmado |
| +136 | `bandera_recien_iniciada` | probable |
| +228 | `modo` | confirmado |
| +232 | `dt` | confirmado |
| +240 | `ojo` | confirmado |
| +256 | `objetivo` | confirmado |
| +272 | `ojo_anterior` | probable |
| +288 | `la_mueve_otro` | confirmado |
| +304 | `copia_respaldo_camara` | probable |
| +620 | `tabla_efectos` | probable |
| +1488 | `colocacion_atacante` | probable |
| +1568 | `colocacion_victima` | probable |
| +1652 | `archivo_flujo` | probable |
| +1656 | `id_flujo` | probable |
| +1660 | `flujo_reproducido` | probable |
| +1668 | `reloj_sonido_periodico` | probable |
| +1687 | `bandera_escena_llamada` | probable |
| +1692 | `leccion_terminada` | probable |
| +1695 | `guion_pide_fin_combate` | probable |
| +1696 | `entrada_en_curso` | probable |
| +1698 | `indice_archivo_guion` | probable |
| +1700 | `indice_colocacion_escena` | probable |
| +1712 | `ventana_dialogo` | probable |

## `peticion_archivo`

Funciones: 0x00154C20, 0x00154B70, 0x001549B0, 0x00154140, 0x00154790, 0x001547D0

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `activa` | confirmado |
| +1 | `terminada` | confirmado |
| +4 | `id_archivo` | confirmado |
| +8 | `destino` | confirmado |
| +12 | `ranura` | confirmado |
| +16 | `tabla_virtual` | probable |

## `juego`

Funciones: 0x00136040

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `camara_principal` | probable |
| +16 | `banco_sonidos` | confirmado |
| +20 | `reproductor_flujos` | confirmado |
| +24 | `tareas` | confirmado |
| +28 | `carga_en_curso` | probable |
| +32 | `vblank_inicial` | probable |

## `secuenciador`

Funciones: 0x0013A520, 0x0013A8C0, 0x0013A400, 0x0013A250, 0x0013A160, 0x00139D60

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `paso` | confirmado |
| +60 | `modo` | confirmado |
| +64 | `pantalla` | confirmado |
| +70 | `demostraciones` | probable |

## `pantalla`

Funciones: 0x00136ED0

| Desplazamiento | Campo | Estado |
|---|---|---|
| +40 | `lista_tareas` | probable |
| +48 | `estado` | confirmado |
| +56 | `tabla_virtual` | confirmado |
| +60 | `paso` | confirmado |

## `modo_historia`

Funciones: 0x0034C310, 0x003519A0, 0x00351870, 0x00350030, 0x0034FBD0, 0x0034F710

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `estado` | confirmado |
| +20 | `tabla_virtual_base_comun` | probable |
| +36 | `tabla_virtual_hija` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `paso` | confirmado |
| +68 | `capitulo` | confirmado |
| +72 | `bandera` | confirmado |
| +73 | `con_carrera` | confirmado |
| +74 | `termino` | confirmado |
| +76 | `creditos` | probable |
| +84 | `tarea_tarjeta_memoria` | probable |
| +88 | `archivos_mapa` | confirmado |
| +92 | `datos_mapa_comprimidos` | probable |
| +96 | `datos_mapa_descomprimidos` | probable |
| +104 | `menu_mapa` | confirmado |
| +108 | `ventana_texto` | confirmado |
| +112 | `textos_mapa` | probable |
| +116 | `ventana_inicial` | probable |
| +132 | `menu_pausa` | probable |
| +136 | `opcion_menu_vista` | probable |
| +140 | `textura_mapa` | probable |
| +144 | `fundido` | probable |
| +152 | `camara_mapa` | probable |
| +156 | `decorado_mapa` | probable |
| +160 | `voz_mapa` | confirmado |
| +168 | `canal_voz_narracion` | probable |
| +172 | `tiempo_espera` | probable |
| +176 | `filas_menu` | probable |
| +197 | `ventana_inicial_cerrada` | probable |
| +200 | `registro_historia` | probable |
| +212 | `recorrido_palacio` | probable |
| +224 | `participantes` | confirmado |
| +14580 | `tutorial` | confirmado |
| +14588 | `reproductor` | confirmado |
| +14632 | `resultado` | confirmado |
| +14636 | `paso_mapa` | confirmado |

## `configuracion_partida`

Funciones: 0x00351870

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `personaje` | confirmado |
| +2 | `clase_control` | confirmado |
| +8 | `equipo` | confirmado |
| +408 | `vida_inicial` | probable |
| +412 | `vida_maxima` | probable |
| +14336 | `escenario` | confirmado |
| +14338 | `tiempo` | confirmado |
| +14352 | `participante_a_cargar` | probable |
| +14372 | `bandera_recorrido` | probable |

## `partida`

Funciones: 0x00279C50, 0x00279A20, 0x002791C0, 0x00278E90, 0x00278730, 0x002783C0, 0x00277CB0, 0x00277CC0

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `estado` | confirmado |
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `etapa_inicio` | probable |
| +64 | `hubo_continuar` | probable |
| +65 | `tiempo_agotado` | probable |
| +66 | `va_a_continuar` | probable |
| +68 | `tipo_fin` | confirmado |
| +112 | `vida_final_1` | probable |
| +116 | `veces_resucitado_1` | probable |
| +120 | `vida_final_2` | probable |
| +124 | `veces_resucitado_2` | probable |
| +128 | `tipo_partida` | confirmado |
| +136 | `escena_combate_136` | probable |
| +140 | `combate` | confirmado |
| +144 | `tarea_charla` | probable |
| +148 | `lista_de_tecnicas` | probable |
| +152 | `objeto_escenario` | probable |
| +156 | `continuar` | probable |
| +416 | `id_charla_1` | probable |
| +418 | `id_charla_2` | probable |
| +420 | `paso` | confirmado |
| +422 | `pedido_estado_13` | probable |
| +423 | `congela_al_salir` | probable |
| +424 | `revisa_boton_pausa` | probable |
| +425 | `admite_pausa` | confirmado |
| +426 | `mando_pausa` | confirmado |
| +431 | `permite_continuar` | probable |
| +432 | `pasa_a_estado_14` | probable |
| +435 | `marca_salida_a_estado_7` | probable |
| +448 | `participantes` | confirmado |
| +14784 | `escenario` | confirmado |
| +14786 | `tiempo` | confirmado |
| +14804 | `espera` | probable |
| +14808 | `espera_fin` | probable |
| +14816 | `recorrido` | confirmado |
| +14824 | `dibujo_demostracion_1` | probable |
| +14828 | `dibujo_demostracion_2` | probable |

## `reproductor_escena`

Funciones: 0x001BED40, 0x001BE3B0, 0x001BE290, 0x001BE640, 0x001C3780, 0x001C4270

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `paso` | confirmado |
| +20 | `tabla_virtual_base_comun` | probable |
| +36 | `tabla_virtual_hija` | probable |
| +56 | `tabla_virtual` | probable |
| +72 | `tabla_virtual_partes` | probable |
| +108 | `activo` | confirmado |
| +124 | `linea_visual` | confirmado |
| +128 | `linea_mensajes` | confirmado |
| +220 | `archivo` | confirmado |
| +240 | `guion` | confirmado |
| +276 | `textos` | confirmado |
| +732 | `efectos` | confirmado |
| +856 | `volumen_musica` | confirmado |
| +860 | `volumen_voz` | confirmado |
| +1024 | `capas` | probable |
| +1032 | `sin_saltar` | probable |
| +1056 | `imagenes` | confirmado |
| +1312 | `imagenes_listas` | confirmado |
| +1616 | `paginas` | confirmado |
| +1808 | `pagina_actual` | confirmado |

## `lista_menu`

Funciones: 0x00255CC0, 0x00255B20

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +106 | `parte_activa` | probable |
| +108 | `flechas_tipo_1` | probable |
| +112 | `flechas_tipo_2` | probable |
| +116 | `ancho_maximo` | probable |
| +132 | `desplazamiento_x` | probable |
| +136 | `desplazamiento_y` | probable |
| +140 | `arreglo_sprites` | probable |
| +144 | `cantidad_entradas` | probable |
| +146 | `indice_primera_entrada` | probable |
| +148 | `entradas_desde_tabla` | probable |
| +152 | `cursor` | probable |
| +156 | `animacion_flechas` | probable |
| +160 | `mando` | confirmado |
| +162 | `con_cursor` | probable |
| +163 | `recibe_mando` | confirmado |
| +164 | `total_filas` | probable |
| +166 | `filas_visibles` | probable |
| +168 | `opcion` | confirmado |
| +170 | `primera_fila_visible` | probable |
| +174 | `filas_por_pulsacion` | probable |
| +176 | `elegida` | confirmado |
| +177 | `no_confirma` | confirmado |
| +178 | `no_cancela` | confirmado |
| +180 | `resultado` | confirmado |
| +184 | `habilitadas` | confirmado |

## `ventana_lista`

Funciones: 0x002568F0, 0x00256830, 0x002569B0, 0x002569C0

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `total` | confirmado |
| +2 | `visibles` | confirmado |
| +4 | `actual` | confirmado |
| +6 | `primera_visible` | confirmado |
| +8 | `da_la_vuelta` | confirmado |

## `ia_luchador`

Funciones: 0x0033EB70, 0x0033E630, 0x0033A5E0, 0x0033A4C0, 0x0033A6E0, 0x0033AE50

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `luchador` | confirmado |
| +64 | `anulado` | confirmado |
| +65 | `ya_decidio` | confirmado |
| +76 | `accion_anotada` | probable |
| +84 | `objetivo` | confirmado |
| +108 | `peligro` | confirmado |
| +112 | `ocasion` | confirmado |
| +120 | `parametros` | confirmado |
| +132 | `probabilidad_no_atacar` | probable |
| +136 | `probabilidad_iniciativa` | probable |
| +140 | `probabilidad_reaccionar` | probable |
| +144 | `probabilidad_defenderse` | probable |
| +148 | `probabilidad_carrera` | probable |
| +156 | `probabilidad_esquive` | probable |
| +164 | `probabilidad_tipo_guardia` | probable |
| +168 | `probabilidad_tecnica_cercana` | probable |
| +172 | `probabilidad_especial` | probable |
| +176 | `maximo_tabla_efectos` | probable |
| +178 | `ataque_elegido` | probable |
| +180 | `nivel` | probable |
| +184 | `dificultad` | probable |
| +196 | `espera_decision` | confirmado |

## `progreso`

Funciones: 0x003938B0, 0x00393A50

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `firma` | confirmado |
| +4 | `suma_verificacion` | probable |
| +16 | `datos_guardados` | probable |
| +116 | `historia_terminada` | confirmado |
| +117 | `historia_bandera` | confirmado |
| +118 | `con_carrera` | confirmado |
| +122 | `capitulo` | confirmado |
| +124 | `lista_0` | confirmado |
| +180 | `lista_1` | confirmado |
| +239 | `lista_2` | confirmado |
| +365 | `lista_3` | confirmado |
| +405 | `lista_4` | confirmado |
| +448 | `lista_5` | confirmado |
| +692 | `demon_fist` | probable |
| +828 | `version_bloque_final` | probable |

## `orden_guion`

Funciones: 

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `marca` | probable |
| +4 | `siguiente` | confirmado |
| +12 | `funcion` | confirmado |
| +16 | `categoria` | confirmado |
| +20 | `argumentos` | confirmado |

## `ventana_texto`

Funciones: 0x00140A90, 0x00140930, 0x00140D50, 0x00142380, 0x00142400, 0x00142430

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `glifos` | probable |
| +24 | `tabla_virtual_glifos` | probable |
| +424 | `banderas_estado` | probable |
| +432 | `posicion_x` | probable |
| +436 | `posicion_y` | probable |
| +452 | `desplazamiento_y_base` | probable |
| +456 | `desplazamiento_y` | probable |
| +464 | `desplazamiento_x` | probable |
| +504 | `banderas` | probable |
| +505 | `banderas_extra` | probable |
| +508 | `cursor_texto` | confirmado |
| +512 | `tabla_lineas` | confirmado |
| +532 | `contador_cuadros` | probable |
| +536 | `tiempo_espera` | probable |
| +542 | `cantidad_entradas` | probable |
| +604 | `estado` | confirmado |
| +606 | `paso_estado` | probable |
| +608 | `puntero_posicion_marcada` | probable |
| +612 | `glifos_tramo_1` | probable |
| +616 | `ancho_tramo_1` | probable |
| +620 | `glifos_tramo_2` | probable |
| +624 | `ancho_tramo_2` | probable |
| +632 | `tiempo` | probable |
| +644 | `parametro_escalado` | probable |
| +764 | `cajas_opciones` | probable |
| +768 | `tabla_virtual` | confirmado |
| +772 | `activa` | confirmado |
| +773 | `visibilidad_glifos` | probable |
| +808 | `opcion_elegida` | probable |
| +810 | `indice_mando` | probable |

## `mandos`

Funciones: 0x0013BA40, 0x0013B120, 0x0013B180, 0x0013B1E0, 0x0013B240

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `puerto_conectado` | probable |
| +3 | `puerto_listo` | probable |
| +4 | `puerto_palanca_como_cruz` | probable |
| +6 | `puerto_apretados` | probable |
| +8 | `puerto_recien_apretados` | probable |
| +10 | `puerto_recien_soltados` | probable |
| +12 | `puerto_con_repeticion` | probable |
| +60 | `puerto_0` | probable |
| +66 | `apretados` | confirmado |
| +68 | `recien_apretados` | confirmado |
| +70 | `recien_soltados` | confirmado |
| +72 | `con_repeticion` | probable |
| +134 | `puerto_indice_historial` | probable |
| +136 | `puerto_palanca_izquierda_x` | probable |
| +140 | `puerto_palanca_izquierda_y` | probable |
| +144 | `puerto_palanca_derecha_x` | probable |
| +148 | `puerto_palanca_derecha_y` | probable |
| +168 | `puerto_direcciones_palanca` | probable |
| +169 | `puerto_direcciones_nuevas` | probable |
| +172 | `puerto_cuenta_repeticion` | probable |
| +320 | `puerto_tiempo_vibracion_1` | probable |
| +324 | `puerto_tiempo_vibracion_2` | probable |
| +328 | `puerto_actuador` | probable |
| +402 | `apretados_1` | confirmado |
| +404 | `recien_apretados_1` | confirmado |
| +406 | `recien_soltados_1` | confirmado |
| +408 | `con_repeticion_1` | probable |

## `tareas_base`

Funciones: 

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `mandos` | confirmado |
| +4 | `secuenciador` | confirmado |
| +8 | `cargador` | probable |

## `tutorial`

Funciones: 0x00376CE0, 0x00376670, 0x003759E0, 0x00375910, 0x00375470, 0x003752B0

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_base_comun` | probable |
| +36 | `tabla_virtual_hija` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `paso` | confirmado |
| +64 | `participantes` | probable |
| +68 | `partida` | confirmado |
| +72 | `cargador_archivos` | probable |
| +76 | `bufer_archivo` | probable |
| +80 | `lista_archivos_textos` | probable |
| +84 | `ventana_texto` | confirmado |
| +92 | `menu_opciones` | probable |
| +96 | `tarea_menu` | probable |
| +100 | `indice_voz` | probable |
| +104 | `texto_actual` | probable |
| +106 | `texto_final` | probable |
| +108 | `leccion_en_curso` | probable |
| +109 | `ir_a_cierre` | probable |
| +112 | `valor_fijado_por_leccion` | probable |
| +114 | `indice_mensaje` | probable |
| +116 | `contador_leccion` | probable |
| +118 | `cursor_menu` | probable |
| +120 | `leccion_superada` | confirmado |
| +121 | `cierre_directo` | probable |
| +122 | `contador_llego_a_siete` | probable |
| +124 | `reloj_leccion` | probable |
| +152 | `cuenta_atras` | probable |
| +156 | `cuenta_atras_vencida` | probable |
| +158 | `leccion` | confirmado |
| +160 | `paso_leccion` | confirmado |

## `recursos_luchador`

Funciones: 

| Desplazamiento | Campo | Estado |
|---|---|---|
| +885 | `copia_prestada` | probable |
| +886 | `id_personaje` | probable |
| +900 | `buffer_900` | probable |
| +904 | `buffer_904` | probable |
| +928 | `buffer_928` | probable |
| +932 | `buffer_932` | probable |
| +948 | `objeto_948` | probable |
| +960 | `archivo_personaje` | confirmado |
| +964 | `buffer_964` | probable |
| +968 | `objeto_968` | probable |
| +972 | `objeto_972` | probable |
| +976 | `tiene_900` | probable |
| +977 | `tiene_904` | probable |
| +978 | `tiene_928` | probable |
| +979 | `tiene_932` | probable |
| +980 | `tiene_960` | probable |
| +1520 | `objeto_1520` | probable |
| +1524 | `objeto_1524` | probable |
| +1528 | `objeto_1528` | probable |
| +1536 | `buffer_1536` | probable |

## `sprite_con_textura_base`

F-0266: Base de sprite con rectangulo, color y par de texturas (tabla virtual 0x4B9A80, metodos compartidos por 11 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +48 | `paquete_mezcla_alfa` | probable |
| +56 | `tabla_virtual_sprite_gs` | probable |
| +144 | `lista_destino` | probable |
| +148 | `texturas_liberadas` | probable |
| +160 | `par_texturas` | probable |
| +192 | `color` | probable |

## `ventana_dialogo_base`

F-0266: Ventana de dialogo que interpreta un guion de texto (tabla virtual 0x4B9BDC, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `glifos` | probable |
| +24 | `tabla_virtual_glifos` | probable |
| +408 | `ancho_caja` | probable |
| +412 | `alto_caja` | probable |
| +424 | `bandera_fuente_alterna` | probable |
| +432 | `posicion_x` | probable |
| +436 | `posicion_y` | probable |
| +464 | `desplazamiento_x` | probable |
| +504 | `bandera_fin_texto` | probable |
| +505 | `banderas_control_extra` | probable |
| +508 | `lector_guion` | probable |
| +512 | `tabla_lineas` | probable |
| +532 | `contador_cuadros` | probable |
| +536 | `tiempo_espera` | probable |
| +542 | `profundidad_pila` | probable |
| +604 | `estado` | probable |
| +606 | `paso_estado` | probable |
| +608 | `puntero_posicion_marcada` | probable |
| +612 | `glifos_tramo_1` | probable |
| +616 | `ancho_tramo_1` | probable |
| +620 | `glifos_tramo_2` | probable |
| +624 | `ancho_tramo_2` | probable |
| +632 | `posicion_x_maxima` | probable |
| +644 | `parametro_escalado` | probable |
| +652 | `caja_opciones_x` | probable |
| +656 | `caja_opciones_y` | probable |
| +660 | `caja_opciones_x_fin` | probable |
| +664 | `caja_opciones_y_fin` | probable |
| +668 | `tabla_lineas_caja_1` | probable |
| +672 | `tabla_lineas_caja_2` | probable |
| +732 | `linea_caja_1` | probable |
| +734 | `linea_caja_2` | probable |
| +764 | `cajas_opciones` | probable |
| +768 | `tabla_virtual` | probable |
| +808 | `opcion_elegida` | probable |

## `sprite_vertices_girados`

F-0266: Sprite que transforma sus vertices en varios bucles (tabla virtual 0x4B9F30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +32 | `posicion_x` | probable |
| +36 | `posicion_y` | probable |
| +40 | `posicion_z` | probable |
| +160 | `puntero_vertices_base` | probable |
| +168 | `cantidad_vertices` | probable |
| +172 | `angulo_giro` | probable |
| +180 | `empaquetador_vertices` | probable |

## `modelo_apuntado_a_objetivo`

F-0266: Objeto con matriz propia y modelo incrustado que apunta a un objetivo (tabla virtual 0x4BA250). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `nodo_enlazado` | probable |
| +12 | `tabla_virtual` | probable |
| +16 | `matriz_local` | probable |
| +80 | `base_virtual` | probable |
| +112 | `modelo` | probable |
| +368 | `tarea_asociada_modelo` | probable |
| +388 | `tabla_virtual_modelo` | probable |
| +400 | `nodo_raiz_modelo` | probable |

## `modelo_partes_base`

F-0266: Base de modelo con lista de partes y materiales (tabla virtual 0x4BA2A4, metodos compartidos por 28 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +260 | `modelo_origen` | probable |
| +264 | `cantidad_partes` | probable |
| +268 | `opacidad` | probable |
| +272 | `lista_partes` | probable |

## `modelo_con_movimiento`

F-0266: Modelo que tiene un control de movimiento (tabla virtual 0x4BA3D0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `lista_hijos` | probable |
| +256 | `puntero_base_virtual` | probable |
| +276 | `tabla_virtual` | probable |
| +288 | `nodo_raiz` | probable |
| +304 | `matriz_nodo_fila_1` | probable |
| +320 | `matriz_nodo_fila_2` | probable |
| +336 | `posicion_nodo` | probable |
| +432 | `tabla_virtual_nodo` | probable |
| +704 | `control_movimiento` | probable |
| +760 | `tabla_virtual_movimiento` | probable |
| +892 | `base_virtual` | probable |

## `modelo_base`

F-0266: Modelo base con lista de partes (tabla virtual 0x4BA490). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `lista_hijos` | probable |
| +256 | `tarea_asociada` | probable |
| +260 | `modelo_origen` | probable |
| +264 | `cantidad_partes` | probable |
| +266 | `bandera_byte_partes` | probable |
| +268 | `factor_modelo` | probable |
| +272 | `lista_partes` | probable |
| +276 | `tabla_virtual` | probable |
| +280 | `nodo_desmontable` | probable |
| +288 | `nodo_raiz` | probable |
| +296 | `tabla_virtual_nodo_desmont` | probable |
| +432 | `tabla_virtual_nodo` | probable |
| +448 | `miembro_incrustado_primero` | probable |
| +1040 | `grupo_sprites_segundo` | probable |
| +1632 | `grupo_sprites_tercero` | probable |
| +2224 | `conjunto_movimientos` | probable |
| +2228 | `escena_vinculada` | probable |
| +2236 | `objeto_base_virtual` | probable |

## `modelo_cargado_por_flujo`

F-0266: Modelo con movimiento que carga y libera sus archivos (tabla virtual 0x4BA700). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `tarea_asociada` | probable |
| +276 | `tabla_virtual` | probable |
| +288 | `nodo_raiz` | probable |
| +432 | `tabla_virtual_nodo` | probable |
| +704 | `control_movimiento` | probable |
| +760 | `tabla_virtual_movimiento` | probable |
| +886 | `numero_modelo` | probable |
| +916 | `tabla_movimientos` | probable |
| +948 | `tabla_movimientos_extra` | probable |
| +952 | `entrada_movimiento` | probable |
| +956 | `datos_movimiento` | probable |
| +960 | `arreglo_propio_primero` | probable |
| +964 | `arreglo_propio_segundo` | probable |
| +968 | `modelo_adjunto` | probable |
| +972 | `modelo_adjunto_secundario` | probable |
| +976 | `carga_primera_activa` | probable |
| +977 | `carga_segunda_activa` | probable |
| +978 | `carga_tercera_activa` | probable |
| +979 | `carga_cuarta_activa` | probable |
| +980 | `carga_quinta_activa` | probable |
| +981 | `carga_sexta_activa` | probable |
| +984 | `tareas_carga` | probable |
| +1514 | `banderas_paquete_textura` | probable |
| +1532 | `tabla_entradas_mezcla` | probable |
| +1536 | `codigos_entradas_mezcla` | probable |
| +1540 | `cantidad_entradas` | probable |

## `modelo_de_personaje`

F-0266: Modelo que se construye desde datos de movimiento con tareas de carga hijas (tabla virtual 0x4BA768). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `tarea_asociada` | probable |
| +264 | `cantidad_partes` | probable |
| +272 | `lista_partes` | probable |
| +276 | `tabla_virtual` | probable |
| +288 | `nodo_raiz` | probable |
| +432 | `tabla_virtual_nodo` | probable |
| +864 | `indice_parte_principal` | probable |
| +886 | `numero_modelo` | probable |
| +916 | `tabla_archivos` | probable |
| +948 | `tabla_archivos_extra` | probable |
| +952 | `entrada_archivo_principal` | probable |
| +956 | `textura_elegida` | probable |
| +960 | `datos_carga_quinta` | probable |
| +964 | `datos_carga_sexta` | probable |
| +968 | `modelo_adjunto` | probable |
| +972 | `modelo_adjunto_secundario` | probable |
| +976 | `carga_primera_activa` | probable |
| +977 | `carga_segunda_activa` | probable |
| +978 | `carga_tercera_activa` | probable |
| +979 | `carga_cuarta_activa` | probable |
| +980 | `carga_quinta_activa` | probable |
| +981 | `carga_sexta_activa` | probable |
| +984 | `tarea_carga_primera` | probable |
| +1044 | `destino_carga_primera` | probable |
| +1048 | `peticion_carga_primera` | probable |
| +1064 | `metodos_carga_primera` | probable |
| +1068 | `carga_primera_marca` | probable |
| +1072 | `tarea_carga_segunda` | probable |
| +1132 | `destino_carga_segunda` | probable |
| +1136 | `peticion_carga_segunda` | probable |
| +1152 | `metodos_carga_segunda` | probable |
| +1156 | `carga_segunda_marca` | probable |
| +1160 | `tarea_carga_tercera` | probable |
| +1220 | `destino_carga_tercera` | probable |
| +1224 | `peticion_carga_tercera` | probable |
| +1240 | `metodos_carga_tercera` | probable |
| +1244 | `carga_tercera_marca` | probable |
| +1248 | `tarea_carga_cuarta` | probable |
| +1308 | `destino_carga_cuarta` | probable |
| +1312 | `peticion_carga_cuarta` | probable |
| +1328 | `metodos_carga_cuarta` | probable |
| +1332 | `carga_cuarta_marca` | probable |
| +1336 | `tarea_carga_quinta` | probable |
| +1396 | `destino_carga_quinta` | probable |
| +1400 | `peticion_carga_quinta` | probable |
| +1416 | `metodos_carga_quinta` | probable |
| +1420 | `carga_quinta_marca` | probable |
| +1424 | `tarea_carga_sexta` | probable |
| +1484 | `destino_carga_sexta` | probable |
| +1488 | `peticion_carga_sexta` | probable |
| +1504 | `metodos_carga_sexta` | probable |
| +1508 | `carga_sexta_marca` | probable |
| +1532 | `lista_movimientos` | probable |
| +1536 | `claves_movimientos` | probable |
| +1540 | `cantidad_movimientos` | probable |
| +1580 | `indice_parte_giro` | probable |

## `modelo_nodos_base`

F-0266: Base de modelo que enlaza movimiento y clona nodos y partes (tabla virtual 0x4BA768, metodos compartidos por 7 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +288 | `nodo_raiz` | probable |
| +512 | `vector_guardado` | probable |
| +704 | `control_movimiento` | probable |
| +864 | `indice_parte_principal` | probable |
| +866 | `cantidad_nodos` | probable |
| +868 | `lista_nodos` | probable |

## `modelo_desde_archivo_base`

F-0266: Base de modelo que carga un archivo y construye sus objetos (tabla virtual 0x4BA768, metodos compartidos por 5 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +864 | `indice_parte_principal` | probable |
| +866 | `cantidad_nodos` | probable |
| +868 | `lista_nodos` | probable |
| +886 | `numero_modelo` | probable |
| +916 | `tabla_archivos` | probable |
| +952 | `entrada_archivo_principal` | probable |
| +960 | `entrada_archivo_movimientos` | probable |
| +968 | `modelo_adjunto` | probable |
| +972 | `modelo_adjunto_secundario` | probable |
| +1514 | `bits_modo_paquete` | probable |
| +1532 | `lista_movimientos` | probable |
| +1536 | `codigos_movimientos` | probable |
| +1540 | `cantidad_movimientos` | probable |
| +1580 | `indice_parte_giro` | probable |

## `modelo_acoplado_base`

F-0266: Base de modelo acoplado que sigue una matriz y gira un hueso (tabla virtual 0x4BA768, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +288 | `matriz_mundo` | probable |
| +704 | `control_movimiento` | probable |
| +768 | `datos_movimiento` | probable |
| +848 | `posicion_previa_x` | probable |
| +852 | `posicion_previa_y` | probable |
| +856 | `posicion_previa_z` | probable |
| +864 | `indice_parte_principal` | probable |
| +866 | `cantidad_nodos` | probable |
| +868 | `lista_nodos` | probable |
| +880 | `matriz_padre` | probable |
| +916 | `tabla_archivos` | probable |
| +972 | `modelo_adjunto_secundario` | probable |
| +1580 | `indice_parte_giro` | probable |
| +1664 | `giro_hueso_x` | probable |
| +1668 | `giro_hueso_y` | probable |
| +1672 | `giro_hueso_z` | probable |

## `objeto_escena_con_modelo`

F-0266: Objeto de escena con modelo incrustado y textura (tabla virtual 0x4BA8B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `puntero_base_virtual` | probable |
| +8 | `sprite_fundido` | probable |
| +16 | `paquete_gs_test` | probable |
| +84 | `subobjeto_desmontable` | probable |
| +112 | `modelo` | probable |
| +368 | `puntero_base_virtual_modelo` | probable |
| +388 | `tabla_virtual_modelo` | probable |
| +400 | `nodo_raiz_modelo` | probable |

## `sprite_dialogo`

F-0266: Sprite de dialogo con posicion, color y vertices (tabla virtual 0x4BAA70). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `avance_fundido` | probable |
| +16 | `posicion_destino_x` | probable |
| +20 | `posicion_destino_y` | probable |
| +24 | `posicion_destino_z` | probable |
| +32 | `posicion_x` | probable |
| +36 | `posicion_y` | probable |
| +48 | `color` | probable |
| +76 | `alfa` | probable |
| +80 | `tabla_virtual` | probable |
| +96 | `sprite_base` | probable |
| +100 | `lista_vertices` | probable |

## `camara_2`

F-0266: Camara con gestor de tareas de dibujo y vista (tabla virtual 0x4BABC0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `tabla_virtual` | probable |
| +196 | `tabla_virtual_secundaria` | probable |
| +228 | `bandera_activa` | probable |
| +560 | `arreglo_punteros` | probable |
| +672 | `gestor_tareas_dibujo` | probable |
| +736 | `tabla_virtual_gestor` | probable |
| +784 | `controlador` | probable |
| +800 | `controlador_ojo` | probable |
| +816 | `controlador_objetivo` | probable |
| +832 | `controlador_giro` | probable |
| +912 | `partes_sprite_vista` | probable |
| +928 | `vista` | probable |
| +1072 | `tabla_virtual_vista` | probable |

## `tarea_carga_escenario_base`

F-0266: Base de tarea que carga un escenario dentro de un tiempo limite (tabla virtual 0x4BAC64, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `nodo_raiz` | probable |
| +224 | `lector_archivo` | probable |
| +228 | `bufer_archivo` | probable |
| +232 | `bufer_lectura` | probable |
| +236 | `objeto_cabecera` | probable |
| +240 | `bufer_descomprimido` | probable |
| +244 | `indice_columna` | probable |
| +246 | `indice_fila` | probable |
| +248 | `paso_carga` | probable |
| +250 | `esperar_otro_cuadro` | probable |
| +256 | `tamano_celda` | probable |
| +260 | `origen_rejilla_x` | probable |
| +264 | `origen_rejilla_z` | probable |
| +268 | `columnas_tabla` | probable |
| +270 | `filas_tabla` | probable |
| +272 | `cantidad_texturas` | probable |
| +274 | `numero_escenario` | probable |
| +276 | `rejilla_indices` | probable |
| +280 | `celdas_rejilla` | probable |
| +284 | `bufer_archivo_extra` | probable |
| +292 | `lista_texturas` | probable |
| +300 | `descriptor_carga` | probable |
| +304 | `archivo_en_espera` | probable |
| +308 | `cantidad_grupo_primero` | probable |
| +312 | `registros_grupo_primero` | probable |
| +316 | `objetos_grupo_primero` | probable |
| +320 | `cantidad_grupo_segundo` | probable |
| +324 | `registros_grupo_segundo` | probable |
| +328 | `objetos_grupo_segundo` | probable |
| +332 | `cantidad_grupo_tercero` | probable |
| +336 | `arreglo_grupo_tercero` | probable |
| +344 | `cantidad_grupo_cuarto` | probable |
| +348 | `arreglo_grupo_cuarto` | probable |
| +352 | `cantidad_grupo_quinto` | probable |
| +356 | `arreglo_grupo_quinto` | probable |
| +360 | `instancia_modelo` | probable |
| +364 | `modelo_construido` | probable |
| +368 | `contenedor_modelos_368` | probable |
| +372 | `contenedor_con_texturas` | probable |

## `tarea_con_archivo_secundaria`

F-0266: Tarea cargadora de escenario que libera todos sus recursos (tabla virtual 0x4BAC64). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_carga` | probable |
| +36 | `tabla_virtual_secundaria` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `lista_hijos` | probable |
| +208 | `tabla_virtual_cargador` | probable |
| +224 | `lector_archivo` | probable |
| +228 | `bufer_archivo` | probable |
| +250 | `esperar_otro_cuadro` | probable |
| +251 | `soltar_sin_borrar` | probable |
| +268 | `columnas_tabla` | probable |
| +270 | `filas_tabla` | probable |
| +272 | `cantidad_objetos` | probable |
| +274 | `numero_escenario` | probable |
| +276 | `tabla_bidimensional` | probable |
| +280 | `celdas_rejilla` | probable |
| +292 | `lista_objetos_primera` | probable |
| +296 | `lista_objetos_segunda` | probable |
| +300 | `descriptor_carga` | probable |
| +304 | `archivo_en_espera` | probable |
| +308 | `cantidad_grupo_primero` | probable |
| +316 | `lista_grupo_primero` | probable |
| +320 | `cantidad_grupo_segundo` | probable |
| +328 | `lista_grupo_segundo` | probable |

## `cargador_escenario`

F-0266: Carga por pasos los archivos de un escenario y actualiza y dibuja sus objetos (tabla virtual 0x4BACA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +64 | `nodo_raiz` | probable |
| +244 | `indice_columna` | probable |
| +246 | `indice_fila` | probable |
| +268 | `ancho_rejilla` | probable |
| +270 | `alto_rejilla` | probable |
| +274 | `numero_escenario` | probable |
| +280 | `celdas_rejilla` | probable |
| +300 | `fila_archivos` | probable |
| +308 | `cantidad_grupo_1` | probable |
| +312 | `registros_grupo_1` | probable |
| +316 | `objetos_grupo_1` | probable |
| +320 | `cantidad_grupo_2` | probable |
| +324 | `registros_grupo_2` | probable |
| +328 | `objetos_grupo_2` | probable |
| +332 | `cantidad_grupo_matrices` | probable |
| +336 | `registros_grupo_matrices` | probable |
| +340 | `objetos_grupo_matrices` | probable |
| +360 | `modelo_hijo_1` | probable |
| +364 | `modelo_hijo_2` | probable |
| +368 | `modelo_hijo_3` | probable |
| +372 | `modelo_hijo_4` | probable |
| +380 | `grupos_de_objetos` | probable |
| +392 | `decorado` | probable |

## `base_cargador_escenario`

F-0266: Base del escenario con rejilla, grupos de modelos y objetos hijos (tabla virtual 0x4BACA0, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +64 | `nodo_raiz` | probable |
| +244 | `indice_columna` | probable |
| +246 | `indice_fila` | probable |
| +268 | `ancho_rejilla` | probable |
| +270 | `alto_rejilla` | probable |
| +274 | `numero_escenario` | probable |
| +280 | `celdas_rejilla` | probable |
| +284 | `objeto_arranque_diferido` | probable |
| +300 | `fila_archivos` | probable |
| +308 | `cantidad_grupo_1` | probable |
| +312 | `registros_grupo_1` | probable |
| +316 | `objetos_grupo_1` | probable |
| +320 | `cantidad_grupo_2` | probable |
| +324 | `registros_grupo_2` | probable |
| +328 | `objetos_grupo_2` | probable |
| +332 | `cantidad_grupo_matrices` | probable |
| +336 | `registros_grupo_matrices` | probable |
| +340 | `objetos_grupo_matrices` | probable |
| +360 | `modelo_hijo_1` | probable |
| +364 | `modelo_hijo_2` | probable |
| +368 | `modelo_hijo_3` | probable |
| +372 | `modelo_hijo_4` | probable |
| +378 | `valor_para_hijos` | probable |
| +380 | `tarea_modelos_objetos` | probable |
| +392 | `decorado` | probable |

## `contenedor_modelos`

F-0266: Objeto con lista de modelos y subobjetos que destruye y sigue su carga (tabla virtual 0x4BADF0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `puntero_base_virtual` | probable |
| +12 | `tabla_virtual` | probable |
| +16 | `lista_modelos` | probable |
| +24 | `miembro_incrustado` | probable |
| +48 | `modelo` | probable |
| +304 | `tarea_asociada_modelo` | probable |
| +336 | `nodo_raiz_modelo` | probable |

## `recargador_modelos`

F-0266: Pide archivos y recarga modelos, con posicion y estado de carga (tabla virtual 0x4BAF40). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `matriz` | probable |
| +48 | `matriz_fila_1` | probable |
| +64 | `matriz_fila_2` | probable |
| +80 | `posicion` | probable |
| +208 | `cargador_archivos` | probable |
| +268 | `bufer_archivo` | probable |
| +272 | `paso_principal` | probable |
| +274 | `paso_pedido` | probable |
| +276 | `estado_carga` | probable |
| +280 | `peticion_archivo` | probable |
| +288 | `lista_objetos` | probable |
| +292 | `cantidad_objetos` | probable |
| +320 | `modelo` | probable |

## `tarea_de_escena`

F-0266: Tarea que arranca los componentes de una escena y espera que esten listos (tabla virtual 0x4BB10C). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `capa_primera` | probable |
| +12 | `capa_segunda` | probable |
| +16 | `camara_escena` | probable |
| +20 | `sprite_pantalla` | probable |
| +24 | `vista_primera` | probable |
| +28 | `vista_segunda` | probable |
| +32 | `puede_continuar` | probable |
| +36 | `par_de_texturas` | probable |
| +40 | `tabla_virtual` | probable |
| +44 | `escena` | probable |
| +244 | `sprite_capas` | probable |
| +248 | `camara_adicional` | probable |
| +256 | `capa_adicional` | probable |
| +276 | `paso_actual` | probable |

## `tablas_de_escena`

F-0266: Base que carga y arma las tablas de entradas y sprites de una escena (tabla virtual 0x4BB10C, metodos compartidos por 5 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +60 | `argumento_efecto` | probable |
| +68 | `datos_archivo` | probable |
| +100 | `efecto` | probable |
| +104 | `entradas_tipo_1` | probable |
| +108 | `entradas_tipo_2` | probable |
| +112 | `tarea_modelos` | probable |
| +124 | `tabla_reparto` | probable |
| +128 | `banderas` | probable |
| +130 | `cantidad_tipo_1` | probable |
| +132 | `cantidad_tipo_2` | probable |
| +134 | `cantidad_tipo_3` | probable |
| +136 | `cantidad_tipo_4` | probable |
| +138 | `cantidad_tipo_5` | probable |
| +140 | `cantidad_tipo_6` | probable |
| +142 | `cantidad_tipo_7` | probable |
| +144 | `cantidad_tipo_8` | probable |
| +152 | `entradas_tipo_3` | probable |
| +156 | `entradas_tipo_8` | probable |
| +160 | `entradas_tipo_4` | probable |
| +164 | `entradas_tipo_5` | probable |
| +168 | `entradas_tipo_6` | probable |
| +172 | `entradas_tipo_7` | probable |
| +180 | `paso_animacion` | probable |
| +186 | `tablas_cargadas` | probable |
| +189 | `bandera_efecto` | probable |

## `camara_de_escena`

F-0266: Base que arranca la camara y los efectos de una escena (tabla virtual 0x4BB10C, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `argumento_por_defecto` | probable |
| +60 | `argumento_efecto` | probable |
| +64 | `camara_vista` | probable |
| +76 | `animacion_inicial` | probable |
| +80 | `rig_camara` | probable |
| +100 | `efecto` | probable |
| +104 | `entradas_tipo_1` | probable |
| +108 | `entradas_tipo_2` | probable |
| +124 | `elenco` | probable |
| +130 | `cantidad_tipo_1` | probable |
| +132 | `cantidad_tipo_2` | probable |
| +180 | `paso_tiempo` | probable |
| +189 | `bandera_efecto` | probable |
| +190 | `bandera_al_arrancar` | probable |
| +192 | `tabla_virtual` | probable |

## `base_tablas_modelo`

F-0266: Base que carga archivos y reserva tablas de modelos (tabla virtual 0x4BB234, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +104 | `cargador_archivos` | probable |
| +128 | `peticion_archivo` | probable |
| +142 | `indice_escena` | probable |
| +144 | `cantidad_modelos` | probable |
| +148 | `tabla_punteros_modelos` | probable |
| +512 | `cantidad_grupos` | probable |
| +516 | `grupos_objetos` | probable |

## `base_modelos_combate`

F-0266: Base con reserva de objetos y grupos de modelos del combate (tabla virtual 0x4BB270, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `enlace_lista` | probable |
| +64 | `enlace_siguiente` | probable |
| +104 | `cargador_archivos` | probable |
| +128 | `peticion_archivo` | probable |
| +136 | `textura_reservada` | probable |
| +140 | `textura_propia` | probable |
| +141 | `reserva_hecha` | probable |
| +142 | `indice_registro` | probable |
| +144 | `cantidad_modelos` | probable |
| +148 | `tabla_punteros_modelos` | probable |
| +152 | `tabla_destinos_modelos` | probable |
| +512 | `cantidad_grupos` | probable |
| +516 | `grupos_objetos` | probable |

## `caja_ventana`

F-0266: Caja de ventana que interpola valores y reenvia llamadas al hijo (tabla virtual 0x4BD310). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `color_actual_r` | probable |
| +52 | `color_actual_g` | probable |
| +56 | `color_actual_b` | probable |
| +60 | `color_actual_a` | probable |
| +64 | `rectangulo_hijo` | probable |
| +72 | `tabla_virtual` | probable |
| +76 | `tarea_asociada` | probable |
| +96 | `posicion_x` | probable |
| +100 | `posicion_y` | probable |
| +304 | `diferencia_x` | probable |
| +308 | `diferencia_y` | probable |
| +320 | `color_rectangulo` | probable |
| +368 | `origen_x` | probable |
| +372 | `origen_y` | probable |
| +376 | `destino_x` | probable |
| +380 | `destino_y` | probable |
| +388 | `tabla_virtual_base` | probable |

## `ventana_dialogo`

F-0266: Caja de texto de dialogo con estados (tabla virtual 0x4BD640). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +504 | `banderas` | probable |
| +505 | `banderas_byte_alto` | probable |
| +768 | `tabla_virtual` | probable |
| +812 | `rectangulo_hijo` | probable |
| +816 | `posicion_x` | probable |
| +820 | `posicion_y` | probable |
| +824 | `posicion_fin_x` | probable |
| +828 | `posicion_fin_y` | probable |
| +832 | `profundidad` | probable |
| +940 | `estado` | probable |

## `pantalla_modo_fundido`

F-0266: Pantalla de seleccion de modo con fundido y mandos (tabla virtual 0x4BD774). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `contexto_menu` | probable |
| +148 | `lista_activa` | probable |
| +152 | `bandera_deslizando` | probable |
| +156 | `indice_cursor` | probable |
| +200 | `hijo_ventana_1` | probable |
| +204 | `hijo_ventana_2` | probable |

## `menu_seleccion_modo`

F-0266: Menu de seleccion de modo con sprites animados (tabla virtual 0x4BD804). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual` | probable |
| +36 | `tabla_virtual_secundaria` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +64 | `opcion_actual` | probable |
| +68 | `tabla_opciones` | probable |
| +80 | `posicion_x` | probable |
| +84 | `posicion_y` | probable |
| +88 | `profundidad` | probable |
| +100 | `sprite_principal` | probable |
| +112 | `sprite_secundario` | probable |
| +484 | `movimiento_pendiente` | probable |
| +496 | `efecto_marco` | probable |

## `menu_texturas_mezcladas`

F-0266: Pantalla de menu con texturas barajadas y vista previa de modo (tabla virtual 0x4BD854). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual` | probable |
| +36 | `tabla_virtual_secundaria` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +60 | `fila_elegida` | probable |
| +64 | `indice_elegido` | probable |
| +68 | `contexto_menu` | probable |
| +72 | `textura_sprites` | probable |
| +76 | `grupo_sprites` | probable |
| +80 | `alfa_vista_previa` | probable |
| +84 | `estado_vista_previa` | probable |
| +128 | `profundidad_tarjeta_1` | probable |
| +132 | `profundidad_tarjeta_2` | probable |
| +136 | `profundidad_tarjeta_3` | probable |
| +140 | `profundidad_tarjeta_4` | probable |
| +144 | `profundidad_tarjeta_5` | probable |
| +148 | `orden_tarjeta_1` | probable |
| +152 | `orden_tarjeta_2` | probable |
| +156 | `orden_tarjeta_3` | probable |
| +160 | `orden_tarjeta_4` | probable |
| +164 | `orden_tarjeta_5` | probable |
| +180 | `imagen_entrante_cargada` | probable |
| +184 | `copia_indice_imagen` | probable |
| +188 | `fase_giro_tarjetas` | probable |
| +196 | `caja_ventana` | probable |
| +300 | `arreglo_texturas` | probable |
| +304 | `indice_imagen_forzada` | probable |
| +308 | `usar_imagen_forzada` | probable |
| +312 | `indice_imagen_mostrada` | probable |

## `menu_crea_sprites`

F-0266: Menu que crea, usa y destruye sprites por estados (tabla virtual 0x4BD8A4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual` | probable |
| +36 | `tabla_virtual_secundaria` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +60 | `contexto_menu` | probable |
| +72 | `alfa_sprite` | probable |
| +76 | `opcion_mostrada` | probable |
| +80 | `opcion_pedida` | probable |
| +104 | `textura_sprite` | probable |
| +108 | `sprite` | probable |
| +112 | `caja_ventana` | probable |

## `menu_con_submenus`

F-0266: Pantalla de menu con sprites, mandos y submenus (tabla virtual 0x4BD8F4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual` | probable |
| +36 | `tabla_virtual_secundaria` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +60 | `indice_elegido` | probable |
| +72 | `indice_jugador` | probable |
| +80 | `contexto_menu` | probable |
| +88 | `ruleta_activa` | probable |
| +92 | `indice_ruleta` | probable |
| +96 | `tiempo_espera` | probable |
| +100 | `textura_sprite` | probable |
| +104 | `sprite_menu` | probable |
| +108 | `alfa_sprite` | probable |
| +112 | `modo_fundido` | probable |
| +128 | `animacion_color` | probable |
| +130 | `modo_animacion_color` | probable |
| +212 | `tiempo_sostenido` | probable |
| +216 | `submenu_primero` | probable |
| +220 | `submenu_segundo` | probable |
| +224 | `botones_pulsados` | probable |
| +226 | `botones_sostenidos` | probable |

## `menu_seleccion_deslizante`

F-0266: Pantalla de seleccion con cursor, deslizamiento y animaciones de color (tabla virtual 0x4BD944). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual` | probable |
| +36 | `tabla_virtual_secundaria` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +60 | `capa_jugador_1` | probable |
| +64 | `capa_jugador_2` | probable |
| +84 | `opcion_anterior` | probable |
| +88 | `estado_deslizamiento` | probable |
| +89 | `sentido_deslizamiento` | probable |
| +96 | `velocidad_deslizamiento` | probable |
| +100 | `limite_deslizamiento` | probable |
| +104 | `valor_deslizamiento` | probable |
| +108 | `textura_sprite_compuesto` | probable |
| +112 | `sprite_compuesto_1` | probable |
| +132 | `sprite_compuesto_2` | probable |
| +140 | `contexto_menu` | probable |
| +144 | `panel_activo` | probable |
| +148 | `opcion_elegida` | probable |
| +152 | `indice_jugador` | probable |
| +164 | `paso_intercambio` | probable |
| +176 | `animacion_color_1` | probable |
| +178 | `animacion_color_1_curva` | probable |
| +256 | `animacion_color_2` | probable |
| +258 | `animacion_color_2_curva` | probable |
| +336 | `animacion_color_3` | probable |
| +338 | `animacion_color_3_curva` | probable |
| +428 | `objeto_angulo_1` | probable |
| +432 | `tabla_virtual_angulo_1` | probable |
| +436 | `objeto_angulo_2` | probable |
| +440 | `tabla_virtual_angulo_2` | probable |
| +448 | `posicion_elemento` | probable |
| +464 | `color_alfa` | probable |
| +480 | `paso` | probable |
| +496 | `animacion_color_4` | probable |
| +498 | `animacion_color_4_curva` | probable |
| +512 | `punto_calculado_x` | probable |
| +516 | `punto_calculado_y` | probable |
| +520 | `punto_calculado_z` | probable |
| +576 | `sprite_fundido` | probable |
| +580 | `caja_ventana` | probable |
| +584 | `capas_sprites` | probable |
| +588 | `punteros_bloque_textura` | probable |

## `pantalla_seleccion_personaje`

F-0266: Pantalla de seleccion de personaje (tabla virtual 0x4BD9E4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `bandera_resultado` | probable |
| +68 | `contexto_menu` | probable |
| +72 | `indice_jugador` | probable |
| +76 | `peticion_archivo` | probable |
| +92 | `tabla_virtual` | probable |
| +96 | `buffer_archivo_temporal` | probable |
| +100 | `cargador_archivos` | probable |
| +108 | `datos_descomprimidos_a` | probable |
| +112 | `datos_descomprimidos_b` | probable |
| +120 | `fundido_pantalla` | probable |

## `escena_matriz_aleatoria`

F-0266: Objeto de escena con matriz y parametros aleatorios (tabla virtual 0x4BE1F8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_fila_2` | probable |
| +32 | `matriz_fila_3` | probable |
| +48 | `matriz_fila_4` | probable |
| +352 | `tiempo_transcurrido` | probable |

## `escena_matrices_hijas`

F-0266: Escena que escala y rota matrices de sus hijos (tabla virtual 0x4BE268). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `tiempo_transcurrido` | probable |
| +356 | `escala_aleatoria` | probable |
| +360 | `velocidad_caida` | probable |
| +364 | `velocidad_giro` | probable |
| +368 | `angulo_aleatorio` | probable |
| +384 | `modelo_hijo` | probable |
| +564 | `puntero_matriz_destino` | probable |

## `conjunto_ocho_modelos`

F-0266: Escena con un conjunto de ocho modelos (tabla virtual 0x4BE578). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `modelo_parte_1` | probable |
| +400 | `tabla_virtual_modelo_1` | probable |
| +1872 | `numero_recurso_modelo_1` | probable |
| +1920 | `modelo_parte_2` | probable |
| +1936 | `tabla_virtual_modelo_2` | probable |
| +3296 | `matriz_modelo_2_fila_1` | probable |
| +3312 | `matriz_modelo_2_fila_2` | probable |
| +3328 | `matriz_modelo_2_fila_3` | probable |
| +3344 | `matriz_modelo_2_fila_4` | probable |
| +3408 | `id_recurso_modelo_2` | probable |
| +3456 | `modelo_parte_3` | probable |
| +3472 | `tabla_virtual_modelo_3` | probable |
| +4832 | `matriz_modelo_3_fila_1` | probable |
| +4848 | `matriz_modelo_3_fila_2` | probable |
| +4864 | `matriz_modelo_3_fila_3` | probable |
| +4880 | `matriz_modelo_3_fila_4` | probable |
| +4944 | `id_recurso_modelo_3` | probable |
| +4992 | `modelo_parte_4` | probable |
| +5008 | `tabla_virtual_modelo_4` | probable |
| +6368 | `matriz_modelo_4_fila_1` | probable |
| +6384 | `matriz_modelo_4_fila_2` | probable |
| +6400 | `matriz_modelo_4_fila_3` | probable |
| +6416 | `matriz_modelo_4_fila_4` | probable |
| +6480 | `id_recurso_modelo_4` | probable |
| +6528 | `modelo_parte_5` | probable |
| +7872 | `modelo_parte_6` | probable |
| +7888 | `tabla_virtual_modelo_6` | probable |
| +9216 | `modelo_parte_7` | probable |
| +9232 | `tabla_virtual_modelo_7` | probable |
| +10560 | `modelo_parte_8` | probable |
| +10576 | `tabla_virtual_modelo_8` | probable |
| +11904 | `arreglo_particulas` | probable |
| +12592 | `matriz_particulas_fila_1` | probable |
| +12608 | `matriz_particulas_fila_2` | probable |
| +12624 | `matriz_particulas_fila_3` | probable |
| +12640 | `matriz_particulas_fila_4` | probable |

## `conjunto_cuatro_modelos`

F-0266: Escena con un conjunto de cuatro modelos (tabla virtual 0x4BE5E8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `modelo_parte_1` | probable |
| +400 | `tabla_virtual_modelo_1` | probable |
| +1760 | `matriz_modelo_1_fila_1` | probable |
| +1776 | `matriz_modelo_1_fila_2` | probable |
| +1792 | `matriz_modelo_1_fila_3` | probable |
| +1808 | `matriz_modelo_1_fila_4` | probable |
| +1920 | `modelo_parte_2` | probable |
| +1936 | `tabla_modelo_2` | probable |
| +3296 | `matriz_modelo_2_fila_1` | probable |
| +3312 | `matriz_modelo_2_fila_2` | probable |
| +3328 | `matriz_modelo_2_fila_3` | probable |
| +3344 | `matriz_modelo_2_fila_4` | probable |
| +3408 | `recurso_modelo_2` | probable |
| +3456 | `modelo_parte_3` | probable |
| +3472 | `tabla_modelo_3` | probable |
| +4800 | `modelo_parte_4` | probable |
| +4816 | `tabla_modelo_4` | probable |
| +6144 | `arreglo_particulas` | probable |
| +6832 | `matriz_particulas_fila_1` | probable |
| +6848 | `matriz_particulas_fila_2` | probable |
| +6864 | `matriz_particulas_fila_3` | probable |
| +6880 | `matriz_particulas_fila_4` | probable |

## `efecto_fundido`

F-0266: Efecto que avanza un fundido por proporcion (tabla virtual 0x4BEFB8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `tabla_virtual_secundaria` | probable |
| +180 | `tabla_virtual_parte` | probable |
| +208 | `centro` | probable |
| +224 | `medio_ancho` | probable |
| +228 | `medio_alto` | probable |
| +272 | `tiempo_fundido` | probable |
| +276 | `magnitud_base` | probable |
| +280 | `tope_fundido` | probable |
| +288 | `color_rojo` | probable |
| +292 | `color_verde` | probable |
| +296 | `color_azul` | probable |
| +300 | `color_alfa` | probable |

## `bufer_doble_sprites`

F-0266: Base de buferes de sprites que se alternan (tabla virtual 0x4BF108, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `indice_bufer_activo` | probable |
| +8 | `vertices_por_bufer` | probable |
| +12 | `arreglo_vertices` | probable |
| +16 | `arreglo_de_8_bytes` | probable |
| +24 | `colores_por_bufer` | probable |
| +28 | `arreglo_colores` | probable |

## `modelo_materiales_escenario`

F-0266: Modelo de escenario con materiales (tabla virtual 0x4BF4F0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +264 | `cantidad_elementos` | probable |
| +272 | `arreglo_elementos` | probable |
| +276 | `tabla_virtual_modelo` | probable |
| +288 | `parte_enlazada` | probable |
| +448 | `arreglo_grupos_sprites` | probable |
| +1040 | `grupo_sprites_segundo` | probable |
| +1632 | `grupo_sprites_tercero` | probable |
| +2224 | `conjunto_movimientos` | probable |
| +2228 | `escena_vinculada` | probable |

## `modelo_de_escenario`

F-0266: Modelo de un escenario (tabla virtual 0x4BF538). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +264 | `cantidad_elementos` | probable |
| +276 | `tabla_virtual` | probable |
| +288 | `nodo_raiz` | probable |
| +448 | `grupo_sprites_base` | probable |
| +1040 | `grupo_sprites_bit_4` | probable |
| +1632 | `grupo_sprites_bit_1` | probable |
| +2224 | `conjunto_movimientos` | probable |
| +2228 | `escena_vinculada` | probable |
| +2232 | `banderas_elementos` | probable |
| +2234 | `bandera_materiales` | probable |

## `grupo_sprites`

F-0266: Grupo con arreglo de elementos sprite (tabla virtual 0x4BF590). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +320 | `tabla_virtual_secundaria` | probable |
| +416 | `capacidad_elementos` | probable |
| +418 | `cantidad_elementos` | probable |
| +420 | `arreglo_elementos` | probable |
| +432 | `paquete_gs_test` | probable |
| +440 | `tabla_virtual_miembro_1` | probable |
| +480 | `paquete_gs_mezcla` | probable |
| +488 | `tabla_virtual_miembro_2` | probable |
| +576 | `banderas` | probable |
| +578 | `oculto` | probable |

## `reproductor_escena_2`

F-0266: Reproductor de escena con lista de nodos (tabla virtual 0x4BF5E4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +60 | `lista_nodos` | probable |
| +72 | `tabla_virtual_cuarta` | probable |
| +84 | `float_para_objeto_controlado` | probable |
| +124 | `linea_visual` | probable |
| +128 | `linea_mensajes` | probable |
| +132 | `cursor_visual` | probable |
| +136 | `cursor_mensajes` | probable |
| +156 | `bandera_sin_actualizar_obj` | probable |
| +160 | `capas_dialogo` | probable |
| +220 | `peticion_archivo` | probable |
| +240 | `bufer_guion` | probable |
| +252 | `ventana_secundaria` | probable |
| +276 | `textos_escena` | probable |
| +281 | `bandera_detener_guion` | probable |
| +288 | `fundido_pantalla` | probable |
| +352 | `miembro_incrustado_segundo` | probable |
| +676 | `tabla_virtual_caja_ventana` | probable |
| +688 | `imagen_superpuesta` | probable |
| +712 | `estado_imagen` | probable |
| +716 | `opacidad_imagen` | probable |
| +728 | `puntero_liberable` | probable |
| +836 | `indice_flujo` | probable |
| +1024 | `lista_nodos_activos` | probable |
| +1034 | `cierre_pagina_pendiente` | probable |
| +1040 | `bandera_avance_en_curso` | probable |
| +1052 | `bandera_pasar_estado` | probable |
| +1812 | `indice_entrada_activa` | probable |
| +1816 | `estado` | probable |

## `barra_vida_hud_2`

F-0266: Barra de vida del HUD (tabla virtual 0x4BF7E4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +60 | `reparto_ancho` | probable |
| +64 | `id_personaje` | probable |
| +66 | `banderas` | probable |
| +68 | `lado_jugador` | probable |
| +72 | `tabla_virtual_cuarta` | probable |
| +76 | `arreglo_partes_a` | probable |
| +80 | `arreglo_tramos_vida` | probable |
| +84 | `medidor_pulso` | probable |
| +88 | `medidor_creciente` | probable |
| +92 | `mensaje_con_zoom` | probable |
| +96 | `numero_golpes` | probable |
| +100 | `vida_objetivo` | probable |
| +104 | `vida_mostrada` | probable |
| +108 | `velocidad_bajada` | probable |
| +112 | `progreso_aparicion` | probable |
| +116 | `cantidad_partes_grupo_1` | probable |
| +118 | `cantidad_partes_grupo_2` | probable |
| +120 | `bajada_activa` | probable |

## `grupo_sprites_combate`

F-0266: Grupo de sprites y modelos de combate (tabla virtual 0x4BFA10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `dibujos` | probable |
| +16 | `sprite_primero` | probable |
| +20 | `hijo_rectangulo` | probable |
| +24 | `modelo_primero` | probable |
| +28 | `modelo_segundo` | probable |
| +32 | `luces` | probable |
| +40 | `creador_de_efectos` | probable |
| +44 | `efecto_del_choque` | probable |
| +48 | `argumento_colocacion` | probable |
| +52 | `camara` | probable |
| +56 | `nodo_que_se_desvanece` | probable |
| +64 | `vector_colocacion` | probable |
| +80 | `tiempo` | probable |
| +84 | `valor_objetivo` | probable |
| +88 | `valor_suavizado` | probable |
| +92 | `reloj_del_destello` | probable |
| +96 | `reloj_del_latido` | probable |

## `tarea_carga_archivos`

F-0266: Tarea que carga y descomprime dos pedidos (tabla virtual 0x4BFD74). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +72 | `bufer_comprimido` | probable |
| +76 | `bufer_descompresion` | probable |
| +80 | `pedido_archivo_a` | probable |
| +84 | `pedido_archivo_b` | probable |

## `escena_combate`

F-0266: Escena que carga y corre un combate con fundidos (tabla virtual 0x4BFDB0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual_peticion` | probable |
| +80 | `controlador_camara_80` | probable |
| +100 | `efecto_escenario` | probable |
| +124 | `reparto_activo` | probable |
| +128 | `banderas` | probable |
| +130 | `cantidad_entradas_tipo_1` | probable |
| +144 | `cantidad_animaciones` | probable |
| +152 | `arreglo_modelos` | probable |
| +156 | `arreglo_animaciones` | probable |
| +192 | `tabla_virtual` | probable |
| +216 | `datos_entrada_a` | probable |
| +220 | `datos_entrada_b` | probable |
| +224 | `tarea_escenario_224` | probable |
| +228 | `banco_sonidos` | probable |
| +232 | `tabla_entradas` | probable |
| +236 | `reparto_escena` | probable |
| +240 | `fundido_pantalla_240` | probable |
| +248 | `ventana_dialogo_248` | probable |
| +252 | `bufer_propio` | probable |
| +256 | `luchador_a` | probable |
| +260 | `luchador_b` | probable |
| +264 | `id_voz_a` | probable |
| +268 | `id_voz_b` | probable |
| +272 | `indice_luchador_activo` | probable |
| +274 | `paso` | probable |
| +276 | `id_escenario` | probable |
| +278 | `id_personaje_a` | probable |
| +280 | `id_personaje_b` | probable |
| +282 | `codigo_personaje_a` | probable |
| +284 | `codigo_personaje_b` | probable |
| +286 | `bandera_cambio_bando` | probable |
| +304 | `bloque_vec4_secundario` | probable |
| +336 | `tabla_virtual_secundaria` | probable |
| +352 | `bloque_vec4_principal_a` | probable |
| +384 | `tabla_virtual_principal_a` | probable |
| +400 | `vector_principal_a` | probable |
| +416 | `bloque_vec4_principal_b` | probable |
| +448 | `tabla_virtual_principal_b` | probable |
| +464 | `vector_principal_b` | probable |
| +484 | `id_flujo_a` | probable |
| +488 | `id_flujo_b` | probable |
| +492 | `escenario_demon_fist` | probable |
| +504 | `temporizador` | probable |

## `efecto_particulas_modelo`

F-0266: Efecto con arreglo de particulas y modelo (tabla virtual 0x4BFEF0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +600 | `nodo_padre` | probable |
| +672 | `arreglo_particulas` | probable |
| +676 | `modelo` | probable |
| +680 | `cantidad_particulas` | probable |
| +684 | `activo` | probable |

## `efecto_proyectado`

F-0266: Efecto dibujado proyectado en pantalla (tabla virtual 0x4BFFE0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +656 | `posicion_x` | probable |
| +660 | `posicion_y` | probable |
| +664 | `posicion_z` | probable |
| +688 | `destello` | probable |
| +700 | `selector_alterno` | probable |
| +704 | `fundido_visibilidad` | probable |

## `efecto_estela_aleatoria`

F-0266: Estela de puntos con movimiento aleatorio (tabla virtual 0x4C0118). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +176 | `matriz_local` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +576 | `objeto_seguido` | probable |
| +580 | `tira_sprites` | probable |
| +584 | `tiempo_transcurrido` | probable |
| +592 | `posicion_x` | probable |
| +596 | `posicion_y` | probable |
| +600 | `posicion_z` | probable |
| +604 | `posicion_w` | probable |
| +608 | `tiempo_acumulado` | probable |
| +612 | `tiempo_limite` | probable |

## `efecto_cuadro_pantalla`

F-0266: Efecto que proyecta y dibuja un cuadro (tabla virtual 0x4C01F0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `bloque_directo_80` | probable |
| +128 | `bloque_directo_32` | probable |
| +344 | `objeto_dibujado_al_final` | probable |

## `particulas_reaparicion`

F-0266: Particulas que reaparecen al azar y se funden (tabla virtual 0x4C0278). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `arreglo_particulas` | probable |
| +676 | `bufer_sprites` | probable |
| +680 | `cantidad_particulas` | probable |
| +682 | `contador_particulas` | probable |
| +684 | `activo` | probable |
| +688 | `tiempo_acumulado` | probable |
| +692 | `intervalo_emision` | probable |
| +704 | `dispersion_posicion` | probable |

## `emisor_sprites_con_nodo`

F-0266: Emisor de sprites que sigue la matriz de un nodo (tabla virtual 0x4C0308). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +176 | `matriz` | probable |
| +192 | `matriz_fila_1` | probable |
| +208 | `matriz_fila_2` | probable |
| +224 | `matriz_fila_3` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `tiempo_emision` | probable |
| +684 | `intervalo_emision` | probable |
| +688 | `dispersion` | probable |
| +692 | `factor_gravedad` | probable |
| +696 | `duracion_particula` | probable |
| +700 | `cantidad_particulas` | probable |
| +702 | `indice_siguiente` | probable |
| +704 | `emitiendo` | probable |
| +720 | `duracion_emision` | probable |
| +724 | `tiempo_total` | probable |
| +728 | `nodo_ancla` | probable |

## `emisor_sprites_aleatorio`

F-0266: Emisor de sprites con posiciones al azar y fundido (tabla virtual 0x4C0398). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `tiempo_emision` | probable |
| +684 | `intervalo_emision` | probable |
| +688 | `dispersion` | probable |
| +692 | `factor_gravedad` | probable |
| +696 | `duracion_particula` | probable |
| +700 | `cantidad_particulas` | probable |
| +702 | `indice_siguiente` | probable |
| +704 | `emitiendo` | probable |
| +720 | `duracion_emision` | probable |
| +724 | `tiempo_total` | probable |
| +728 | `nodo_ancla` | probable |
| +736 | `posicion_anterior` | probable |
| +740 | `posicion_anterior_y` | probable |
| +744 | `posicion_anterior_z` | probable |

## `emisor_mallas_matrices`

F-0266: Emisor de elementos de 80 bytes con posicion y velocidad al azar (tabla virtual 0x4C04B8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `cantidad_particulas` | probable |
| +682 | `indice_siguiente` | probable |
| +684 | `emitiendo` | probable |
| +688 | `tiempo_emision` | probable |
| +692 | `intervalo_emision` | probable |
| +696 | `detener_tras_vuelta` | probable |
| +700 | `nodo_ancla` | probable |
| +704 | `azar_minimo` | probable |
| +708 | `azar_maximo` | probable |
| +712 | `tiempo_transcurrido` | probable |
| +716 | `duracion_emision` | probable |
| +720 | `dispersion_posicion` | probable |
| +724 | `dispersion_posicion_y` | probable |
| +728 | `dispersion_posicion_z` | probable |
| +736 | `dispersion_velocidad` | probable |
| +740 | `dispersion_velocidad_y` | probable |
| +744 | `dispersion_velocidad_z` | probable |

## `emisor_mallas_ejes`

F-0266: Emisor de elementos de 80 bytes con ejes de signo al azar (tabla virtual 0x4C0548). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `cantidad_particulas` | probable |
| +682 | `indice_siguiente` | probable |
| +684 | `emitiendo` | probable |
| +688 | `tiempo_emision` | probable |
| +692 | `intervalo_emision` | probable |
| +696 | `detener_tras_vuelta` | probable |
| +700 | `nodo_ancla` | probable |

## `objeto_escena_compuesto`

F-0266: Objeto de escena con muchos subobjetos que se destruyen (tabla virtual 0x4C0640). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_parte_1` | probable |
| +136 | `tabla_virtual_parte_2` | probable |
| +176 | `puntero_base_virtual` | probable |
| +180 | `puntero_base_virtual_2` | probable |
| +188 | `tabla_virtual_parte_3` | probable |
| +192 | `subobjeto_con_tabla_1` | probable |
| +236 | `tabla_virtual_parte_4` | probable |
| +240 | `subobjeto_con_tabla_2` | probable |
| +312 | `tabla_virtual_parte_5` | probable |
| +320 | `tabla_virtual_parte_7` | probable |
| +432 | `subobjeto_desmontable` | probable |
| +448 | `tabla_virtual_parte_8` | probable |
| +464 | `modelo` | probable |
| +720 | `puntero_base_virtual_3` | probable |
| +740 | `tabla_virtual_parte_6` | probable |

## `emisor_sprites_fundido_30`

F-0266: Emisor de sprites con fundido y nodo ancla (tabla virtual 0x4C0938). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `tiempo_emision` | probable |
| +684 | `intervalo_emision` | probable |
| +688 | `dispersion` | probable |
| +692 | `gravedad` | probable |
| +700 | `cantidad_particulas` | probable |
| +702 | `indice_siguiente` | probable |
| +704 | `emitiendo` | probable |
| +720 | `nodo_ancla` | probable |
| +736 | `posicion_anterior` | probable |
| +740 | `posicion_anterior_y` | probable |
| +744 | `posicion_anterior_z` | probable |

## `emisor_gris_desfase_15`

F-0266: Emisor de sprites grises con desfases (tabla virtual 0x4C09C8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `tiempo_emision` | probable |
| +684 | `intervalo_emision` | probable |
| +688 | `dispersion` | probable |
| +692 | `velocidad_vertical` | probable |
| +696 | `cantidad_particulas` | probable |
| +698 | `indice_siguiente` | probable |
| +700 | `emitiendo` | probable |
| +704 | `tiempo_total` | probable |
| +720 | `posicion_emision` | probable |
| +724 | `posicion_emision_y` | probable |
| +728 | `posicion_emision_z` | probable |

## `emisor_gris_azar_60`

F-0266: Emisor de sprites grises con azar (tabla virtual 0x4C0A58). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `tiempo_emision` | probable |
| +684 | `intervalo_emision` | probable |
| +688 | `dispersion` | probable |
| +692 | `velocidad_vertical` | probable |
| +696 | `cantidad_particulas` | probable |
| +698 | `indice_siguiente` | probable |
| +700 | `emitiendo` | probable |

## `emisor_sprites_fundido_azar`

F-0266: Emisor de sprites con fundido al azar (tabla virtual 0x4C0AE8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `tiempo_emision` | probable |
| +684 | `intervalo_emision` | probable |
| +688 | `dispersion` | probable |
| +692 | `factor_gravedad` | probable |
| +696 | `duracion_particula` | probable |
| +700 | `cantidad_particulas` | probable |
| +702 | `indice_siguiente` | probable |
| +704 | `emitiendo` | probable |

## `escena_miembros_graficos`

F-0266: Objeto de escena con miembros graficos que se destruyen (tabla virtual 0x4C0BF0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_parte_1` | probable |
| +136 | `tabla_virtual_parte_2` | probable |
| +448 | `puntero_base_virtual` | probable |
| +468 | `tabla_virtual_parte_3` | probable |
| +624 | `tabla_virtual_parte_4` | probable |
| +952 | `tabla_virtual_parte_5` | probable |
| +1116 | `tabla_virtual_parte_6` | probable |
| +1180 | `tabla_virtual_parte_7` | probable |
| +1256 | `tabla_virtual_parte_8` | probable |
| +1416 | `tabla_virtual_parte_9` | probable |
| +1456 | `miembro_grafico_1` | probable |
| +1552 | `miembro_grafico_2` | probable |
| +1600 | `miembro_grafico_3` | probable |
| +1664 | `tabla_virtual_parte_10` | probable |

## `efecto_tiras_color`

F-0266: Efecto de tiras con colores emitidas por intervalo (tabla virtual 0x4C0D88). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +592 | `particulas` | probable |
| +596 | `sprites` | probable |
| +600 | `intervalo_emision` | probable |
| +604 | `tiempo_emision` | probable |
| +608 | `cantidad_particulas` | probable |
| +610 | `indice_siguiente` | probable |
| +612 | `emitiendo` | probable |

## `emisor_sprites_alfa_base`

F-0266: Emisor de sprites con fundido de alfa base (tabla virtual 0x4C0E38). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +596 | `sigue_nodo_ancla` | probable |
| +672 | `particulas` | probable |
| +676 | `sprites` | probable |
| +680 | `tiempo_emision` | probable |
| +684 | `intervalo_emision` | probable |
| +688 | `cantidad_particulas` | probable |
| +690 | `indice_siguiente` | probable |
| +692 | `emitiendo` | probable |
| +696 | `nodo_ancla` | probable |

## `efecto_proyeccion_pantalla`

F-0266: Efecto que proyecta matrices a pantalla con la camara (tabla virtual 0x4C0F80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `bloque_directo_80` | probable |
| +128 | `bloque_directo_32` | probable |
| +240 | `matriz_objeto` | probable |
| +256 | `matriz_objeto_fila_1` | probable |
| +272 | `matriz_objeto_fila_2` | probable |
| +288 | `matriz_objeto_fila_3` | probable |
| +344 | `nodo_hijos` | probable |
| +448 | `matriz_mundo` | probable |
| +464 | `matriz_mundo_fila_1` | probable |
| +480 | `matriz_mundo_fila_2` | probable |
| +496 | `matriz_mundo_fila_3` | probable |
| +512 | `matriz_fuente_primera` | probable |
| +576 | `matriz_fuente_segunda` | probable |
| +648 | `hijo` | probable |
| +656 | `matriz_proyeccion` | probable |
| +672 | `matriz_proyeccion_fila_1` | probable |
| +688 | `matriz_proyeccion_fila_2` | probable |
| +704 | `matriz_proyeccion_fila_3` | probable |

## `efecto_pulso_senoidal`

F-0266: Efecto temporizado que pulsa valores con seno (tabla virtual 0x4C1378). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +624 | `vector_pulsado` | probable |
| +640 | `duracion` | probable |
| +644 | `tiempo` | probable |
| +648 | `hijo` | probable |
| +656 | `color_base_r` | probable |
| +660 | `color_base_g` | probable |
| +664 | `color_base_b` | probable |
| +668 | `alfa_base` | probable |
| +672 | `escala_hijo_x` | probable |

## `efecto_escala_temporizada`

F-0266: Efecto que actualiza una matriz de escala con tiempo (tabla virtual 0x4C14D8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_parte_1` | probable |
| +136 | `tabla_virtual_parte_2` | probable |
| +320 | `tabla_virtual_parte_3` | probable |
| +512 | `matriz` | probable |
| +560 | `matriz_fila_posicion` | probable |
| +640 | `duracion` | probable |
| +644 | `tiempo` | probable |
| +648 | `factor_escala` | probable |
| +656 | `velocidad` | probable |
| +672 | `posicion` | probable |
| +676 | `posicion_y` | probable |
| +680 | `posicion_z` | probable |
| +688 | `color_r` | probable |
| +692 | `color_g` | probable |
| +696 | `color_b` | probable |
| +700 | `color_alfa` | probable |

## `combatiente_con_adjuntos`

F-0266: Combatiente con tareas y particulas adjuntas (tabla virtual 0x4C1950). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +276 | `tabla_virtual_parte_1` | probable |
| +432 | `tabla_virtual_parte_2` | probable |
| +760 | `tabla_virtual_parte_3` | probable |
| +880 | `puntero_base_virtual_2` | probable |
| +1808 | `particulas_aura` | probable |
| +3328 | `tarea_adjunta` | probable |
| +3332 | `subobjeto_con_partes` | probable |
| +3344 | `tabla_virtual_parte_4` | probable |
| +3472 | `tabla_virtual_parte_5` | probable |

## `combatiente_aura`

F-0266: Combatiente con particulas de aura (tabla virtual 0x4C19B8, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +880 | `puntero_matriz_mundo` | probable |
| +1808 | `particulas_aura` | probable |
| +1812 | `indice_punto_emision` | probable |
| +1816 | `emite_particulas_extra` | probable |
| +1848 | `tiempo_emision` | probable |
| +1852 | `intervalo_emision` | probable |
| +3328 | `tarea_adjunta` | probable |

## `personaje_combate_base`

F-0266: Clase base de personaje que crea su objeto interno (tabla virtual 0x4C1A98, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +886 | `numero_personaje` | probable |
| +1808 | `particulas_aura` | probable |
| +3392 | `personaje_creado` | probable |

## `efecto_par_modelos`

F-0266: Efecto con par de modelos cargados de archivo (tabla virtual 0x4C1B70, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `dueno` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `cargador_archivo` | probable |
| +192 | `tabla_virtual_cargador` | probable |
| +196 | `memoria_archivo` | probable |
| +200 | `partes_visibles` | probable |
| +208 | `instancia_modelo` | probable |
| +220 | `tabla_virtual_partes` | probable |

## `efecto_seis_partes_tiempo`

F-0266: Efecto de seis partes temporizadas con manijas (tabla virtual 0x4C1DF0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `dueno` | probable |
| +48 | `efecto_primero` | probable |
| +80 | `tabla_virtual_parte_1` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_virtual_parte_2` | probable |
| +164 | `datos_origen` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `parte_principal` | probable |
| +624 | `tabla_virtual_parte_3` | probable |
| +880 | `lista_partes` | probable |
| +5104 | `manija_efecto` | probable |
| +5112 | `manija_efecto_2` | probable |
| +5120 | `ranuras_objetos` | probable |
| +5124 | `primera_ranura_objetos` | probable |
| +5188 | `fin_ranuras_objetos` | probable |

## `efecto_veinte_ranuras`

F-0266: Efecto con 20 ranuras de parte y una extra (tabla virtual 0x4C1E60). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `dueno` | probable |
| +48 | `efecto_primero` | probable |
| +80 | `tabla_virtual_parte_1` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_virtual_parte_2` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `indice_siguiente` | probable |
| +192 | `lista_partes` | probable |
| +12672 | `ranura_extra` | probable |
| +12680 | `modelo_efecto_extra` | probable |
| +12684 | `luchador_ranura_extra` | probable |
| +12688 | `golpe_ranura_extra` | probable |
| +13024 | `tabla_virtual_parte_3` | probable |
| +13248 | `tiempo_emisor` | probable |
| +13252 | `reloj_emision` | probable |
| +13256 | `duracion_emisor` | probable |
| +13260 | `indice_ranura_emisor` | probable |
| +13264 | `dueno_aparicion` | probable |
| +13288 | `efecto_ligado` | probable |
| +13552 | `manija_efecto` | probable |

## `efecto_parte_unica`

F-0266: Efecto de una parte con manijas (tabla virtual 0x4C1ED0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `dueno` | probable |
| +48 | `efecto_primero` | probable |
| +80 | `tabla_virtual_parte_1` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_virtual_parte_2` | probable |
| +164 | `datos_origen` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `grupo_partes` | probable |
| +240 | `lista_partes` | probable |
| +10592 | `manija_efecto` | probable |
| +10600 | `ranuras_objetos` | probable |
| +10604 | `primera_ranura_objetos` | probable |
| +10668 | `fin_ranuras_objetos` | probable |

## `efecto_seis_partes_manijas`

F-0266: Efecto que lanza seis partes y avisa a una manija (tabla virtual 0x4C1FB0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `dueno` | probable |
| +164 | `datos_origen` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `parte_principal` | probable |
| +180 | `tiempo_restante` | probable |
| +196 | `modelo_efecto` | probable |
| +288 | `golpe` | probable |
| +768 | `golpe_activo` | probable |
| +784 | `impactos_golpe` | probable |
| +5104 | `manija_efecto` | probable |
| +5112 | `manija_efecto_2` | probable |
| +5120 | `ranuras_objetos` | probable |
| +5124 | `primera_ranura_objetos` | probable |
| +5188 | `fin_ranuras_objetos` | probable |

## `efecto_disparo_dirigido`

F-0266: Efecto lanzado con direccion y cadenas de modelos (tabla virtual 0x4C2020, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `dueno` | probable |
| +176 | `grupo_modelos` | probable |
| +192 | `efecto_apuntado` | probable |
| +212 | `modelo_efecto` | probable |
| +224 | `golpe` | probable |
| +864 | `manija_efecto` | probable |
| +872 | `ranuras_objetos` | probable |

## `efecto_partes_escaladas`

F-0266: Efecto con partes escaladas y modelos (tabla virtual 0x4C2220). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `dueno` | probable |
| +48 | `efecto_primero` | probable |
| +80 | `tabla_virtual_parte_1` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_virtual_parte_2` | probable |
| +164 | `datos_origen` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `grupo_partes` | probable |
| +180 | `modelos_preparados` | probable |
| +240 | `lista_partes` | probable |
| +10496 | `recurso_modelo` | probable |
| +10592 | `partes_secundarias` | probable |
| +12512 | `ranuras_modelo` | probable |

## `efecto_dieciseis_entradas`

F-0266: Efecto que actualiza 16 entradas (tabla virtual 0x4C2290). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `portador_hijo_1` | probable |
| +80 | `tabla_virtual_parte_1` | probable |
| +112 | `portador_hijo_2` | probable |
| +144 | `tabla_virtual_parte_2` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `parte_principal` | probable |
| +184 | `efecto_principal` | probable |
| +272 | `objeto_golpe` | probable |
| +608 | `tabla_virtual_parte_3` | probable |
| +848 | `lista_entradas` | probable |
| +5552 | `entradas_activas` | probable |
| +5648 | `parametros_golpe` | probable |
| +5744 | `entrada_con_tiempo` | probable |
| +5760 | `lista_partes` | probable |
| +16000 | `especial_activo` | probable |
| +16004 | `tiempo_especial` | probable |
| +16008 | `objeto_especial` | probable |
| +16016 | `matriz_especial` | probable |

## `efecto_base_listas`

F-0266: Base de efecto con listas y arreglos que se destruyen (tabla virtual 0x4C25A0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `efecto_primero` | probable |
| +80 | `tabla_virtual_parte_1` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_virtual_parte_2` | probable |
| +160 | `arreglo_reservado` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `cargador_archivo` | probable |
| +208 | `puntero_base_virtual` | probable |
| +212 | `puntero_base_virtual_2` | probable |
| +220 | `tabla_virtual_parte_3` | probable |
| +976 | `arreglo_modelos` | probable |

## `efecto_principal_unico`

F-0266: Efecto con una parte principal y una manija (tabla virtual 0x4C2610). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `efecto_primero` | probable |
| +80 | `tabla_virtual_parte_1` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_virtual_parte_2` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `parte_principal` | probable |
| +184 | `efecto_visual` | probable |
| +288 | `golpe` | probable |
| +624 | `tabla_virtual_parte_3` | probable |
| +848 | `tabla_virtual_parte_4` | probable |
| +864 | `manija_efecto` | probable |

## `modelo_orientado_hijos`

F-0266: Modelo que orienta las matrices de sus hijos (tabla virtual 0x4C28C0, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +480 | `matriz_base` | probable |
| +544 | `matriz_mundo` | probable |
| +560 | `matriz_mundo_fila_1` | probable |
| +576 | `matriz_mundo_fila_2` | probable |
| +592 | `matriz_mundo_fila_3` | probable |
| +620 | `banderas` | probable |
| +720 | `matriz_copia` | probable |
| +736 | `matriz_copia_fila_1` | probable |
| +752 | `matriz_copia_fila_2` | probable |
| +768 | `matriz_copia_fila_3` | probable |
| +1312 | `matriz_previa_rumbo` | probable |

## `modelo_apuntado_variante`

F-0266: Modelo variante que rota huesos para apuntar (tabla virtual 0x4C2A20, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +480 | `matriz_base` | probable |
| +496 | `matriz_base_fila_1` | probable |
| +512 | `matriz_base_fila_2` | probable |
| +528 | `matriz_base_fila_3` | probable |
| +544 | `matriz_mundo` | probable |
| +560 | `matriz_mundo_fila_1` | probable |
| +576 | `matriz_mundo_fila_2` | probable |
| +592 | `matriz_mundo_fila_3` | probable |
| +620 | `banderas` | probable |
| +720 | `matriz_copia` | probable |
| +736 | `matriz_copia_fila_1` | probable |
| +752 | `matriz_copia_fila_2` | probable |
| +768 | `matriz_copia_fila_3` | probable |
| +1312 | `matriz_ajuste_base` | probable |
| +1376 | `matriz_ajuste_apuntado` | probable |
| +1440 | `apuntado_activo` | probable |
| +1456 | `eje_giro` | probable |

## `escena_variante_matrices`

F-0266: Objeto de escena variante con matrices reiniciables (tabla virtual 0x4C2BE0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_parte_1` | probable |
| +136 | `tabla_virtual_parte_2` | probable |
| +176 | `puntero_base_virtual` | probable |
| +180 | `puntero_base_virtual_2` | probable |
| +188 | `tabla_virtual_parte_3` | probable |
| +192 | `subobjeto_con_tabla_1` | probable |
| +236 | `tabla_virtual_parte_4` | probable |
| +240 | `subobjeto_con_tabla_2` | probable |
| +312 | `tabla_virtual_parte_5` | probable |
| +352 | `matriz_primera` | probable |
| +416 | `matriz_segunda` | probable |
| +496 | `vector_reiniciado_1` | probable |
| +512 | `vector_reiniciado_2` | probable |
| +528 | `subobjeto_desmontable` | probable |
| +544 | `tabla_virtual_parte_6` | probable |
| +560 | `modelo` | probable |
| +816 | `puntero_base_virtual_modelo` | probable |
| +836 | `tabla_virtual_parte_7` | probable |

## `escena_compuesta`

F-0266: Escena compuesta de varios subobjetos, vista por su destructor (tabla virtual 0x4C2D40). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `paquete_gs_alpha` | probable |
| +40 | `tabla_virtual_movimiento` | probable |
| +128 | `paquete_gs_test` | probable |
| +136 | `tabla_virtual_instancia` | probable |
| +176 | `puntero_base_virtual` | probable |
| +180 | `puntero_base_virtual_2` | probable |
| +188 | `tabla_virtual_instancia_2` | probable |
| +192 | `contenedor_archivos` | probable |
| +236 | `tabla_virtual_archivos` | probable |
| +240 | `parte_matriz` | probable |
| +312 | `tabla_virtual_parte_matriz` | probable |
| +352 | `matriz` | probable |
| +416 | `base_virtual_desmontable` | probable |
| +432 | `tabla_virtual_desmontable` | probable |
| +448 | `base_virtual_modelo` | probable |
| +704 | `puntero_base_virtual_modelo` | probable |
| +724 | `tabla_virtual_base_campos` | probable |
| +736 | `base_virtual_nodo` | probable |

## `escena_dibujable_compuesta`

F-0266: Objeto de escena dibujable con subobjetos, visto por su destructor (tabla virtual 0x4C31F0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `paquete_gs_alpha` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +128 | `paquete_gs_test` | probable |
| +136 | `tabla_virtual_dibujable` | probable |
| +192 | `instancia_modelo` | probable |
| +448 | `puntero_base_virtual` | probable |
| +468 | `tabla_virtual_movimiento` | probable |
| +624 | `tabla_virtual_instancia_2` | probable |
| +952 | `tabla_virtual_instancia_3` | probable |
| +1072 | `datos_movimiento` | probable |
| +1116 | `tabla_virtual_tabla_objetos` | probable |
| +1136 | `tabla_archivos` | probable |
| +1180 | `tabla_virtual_archivos` | probable |
| +1184 | `parte_matriz` | probable |
| +1256 | `tabla_virtual_parte_matriz` | probable |
| +1296 | `vector_x` | probable |
| +1300 | `vector_y` | probable |
| +1304 | `vector_z` | probable |
| +1308 | `vector_w` | probable |
| +1312 | `base_virtual` | probable |
| +1316 | `base_virtual_variante_2` | probable |
| +1328 | `tabla_virtual_desmontable` | probable |
| +1376 | `matriz` | probable |
| +1488 | `base_virtual_variante_3` | probable |

## `objeto_hijo_con_matriz`

F-0266: Objeto hijo de escena con matriz (tabla virtual 0x4C3350). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `paquete_gs_alpha` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +128 | `paquete_gs_test` | probable |
| +136 | `tabla_virtual_jerarquia` | probable |
| +176 | `nodo_con_hijos` | probable |
| +320 | `tabla_virtual_hijo` | probable |
| +512 | `matriz` | probable |
| +576 | `matriz_secundaria` | probable |

## `nodo_dibujo_con_hijos`

F-0266: Nodo que actualiza sus miembros e hijos y se dibuja en la escena (tabla virtual 0x4C3554). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `capa_dibujo` | probable |
| +8 | `bandera_pendiente` | probable |
| +16 | `tabla_virtual` | probable |
| +32 | `nodo_dibujo` | probable |
| +176 | `tabla_virtual_nodo_dibujo` | probable |
| +448 | `cantidad_hijos` | probable |
| +452 | `arreglo_hijos` | probable |
| +464 | `modelo_archivo_dibujo` | probable |
| +472 | `tabla_virtual_componente_1` | probable |
| +560 | `modelo_cargado_dibujo` | probable |
| +568 | `tabla_virtual_componente_2` | probable |
| +608 | `escena` | probable |
| +612 | `lista_destino` | probable |

## `menu_carga_archivos`

F-0266: Menu de carga de partidas con sus ventanas hijas (tabla virtual 0x4C3674). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_tarea_base` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_capa` | probable |
| +60 | `paso` | probable |
| +64 | `bandera_al_reiniciar` | probable |
| +65 | `reiniciar_tras_liberar` | probable |
| +66 | `cursor_inicial_lista` | probable |
| +68 | `hijo_menu` | probable |
| +72 | `hijo_ventana` | probable |
| +88 | `indice_elegido_leido` | probable |
| +90 | `clave_primera_leida` | probable |
| +92 | `clave_segunda_leida` | probable |
| +96 | `hijo_partida` | probable |
| +100 | `peticion_archivo` | probable |
| +104 | `bufer_archivo` | probable |
| +108 | `tabla_textos` | probable |
| +112 | `menu_cuatro_opciones` | probable |
| +116 | `menu_tres_opciones` | probable |
| +120 | `victorias_barra_1` | probable |
| +122 | `victorias_barra_2` | probable |
| +124 | `respuesta_es_dos` | probable |
| +126 | `clave_primera` | probable |
| +128 | `clave_segunda` | probable |

## `grupo_seis_partes_escalonado`

F-0266: Grupo de seis partes hijas iniciadas con valores escalonados (tabla virtual 0x4C4058). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_virtual_parte_2` | probable |
| +3072 | `parte_3` | probable |
| +3088 | `tabla_virtual_parte_3` | probable |
| +4416 | `parte_4` | probable |
| +4432 | `tabla_virtual_parte_4` | probable |
| +5760 | `parte_5` | probable |
| +5776 | `tabla_virtual_parte_5` | probable |
| +7104 | `parte_6` | probable |
| +7120 | `tabla_virtual_parte_6` | probable |

## `escena_modelos_con_hijo`

F-0266: Escena con modelos y un objeto hijo, vista por su destructor (tabla virtual 0x4C4820). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +352 | `escena_interna` | probable |
| +368 | `tabla_virtual_dibujo` | probable |
| +392 | `tabla_virtual_movimiento` | probable |
| +488 | `tabla_virtual_instancia` | probable |
| +528 | `puntero_base_virtual` | probable |
| +532 | `puntero_base_virtual_2` | probable |
| +540 | `tabla_virtual_instancia_2` | probable |
| +588 | `tabla_virtual_archivos` | probable |
| +664 | `tabla_virtual_parte_matriz` | probable |
| +784 | `base_virtual_desmontable` | probable |
| +816 | `base_virtual_modelo` | probable |
| +1104 | `base_virtual_nodo` | probable |
| +1536 | `objeto_hijo` | probable |
| +1552 | `tabla_virtual_hijo_1` | probable |
| +1576 | `tabla_virtual_hijo_2` | probable |
| +1672 | `tabla_virtual_hijo_3` | probable |
| +1856 | `tabla_virtual_hijo_4` | probable |

## `cruz_cuatro_partes`

F-0266: Cuatro partes hijas orientadas en ejes cruzados (tabla virtual 0x4C4C28). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1760 | `matriz1_fila0` | probable |
| +1776 | `matriz1_fila1` | probable |
| +1792 | `matriz1_fila2` | probable |
| +1808 | `matriz1_fila3` | probable |
| +1872 | `numero_parte_1` | probable |
| +1920 | `parte_2` | probable |
| +3296 | `matriz2_fila0` | probable |
| +3312 | `matriz2_fila1` | probable |
| +3328 | `matriz2_fila2` | probable |
| +3344 | `matriz2_fila3` | probable |
| +3408 | `numero_parte_2` | probable |
| +3456 | `parte_3` | probable |
| +4832 | `matriz3_fila0` | probable |
| +4848 | `matriz3_fila1` | probable |
| +4864 | `matriz3_fila2` | probable |
| +4880 | `matriz3_fila3` | probable |
| +4944 | `numero_parte_3` | probable |
| +4992 | `parte_4` | probable |
| +6368 | `matriz4_fila0` | probable |
| +6384 | `matriz4_fila1` | probable |
| +6400 | `matriz4_fila2` | probable |
| +6416 | `matriz4_fila3` | probable |
| +6480 | `numero_parte_4` | probable |

## `grupo_seis_partes_lista`

F-0266: Grupo de seis partes hijas agregadas a la lista (tabla virtual 0x4C51D8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_virtual_parte_2` | probable |
| +3072 | `parte_3` | probable |
| +3088 | `tabla_virtual_parte_3` | probable |
| +4416 | `parte_4` | probable |
| +5760 | `parte_5` | probable |
| +7248 | `codigo_parte_5` | probable |
| +7296 | `parte_6` | probable |

## `escena_muchas_subpartes`

F-0266: Escena con muchas subpartes, vista por su destructor (tabla virtual 0x4C53F0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `parte_1` | probable |
| +1876 | `subobjeto_compuesto_1` | probable |
| +1920 | `objeto_hijo` | probable |
| +1936 | `tabla_virtual_hijo_1` | probable |
| +1960 | `tabla_virtual_hijo_2` | probable |
| +2056 | `tabla_virtual_hijo_3` | probable |
| +2240 | `tabla_virtual_hijo_4` | probable |
| +2560 | `parte_2` | probable |
| +4052 | `subobjeto_compuesto_2` | probable |

## `efecto_hijos_rectangulo`

F-0266: Tres partes hijas con efecto de rectangulo (tabla virtual 0x4C5408). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +1668 | `bandera_parte_1` | probable |
| +1760 | `matriz1_fila0` | probable |
| +1776 | `matriz1_fila1` | probable |
| +1792 | `matriz1_fila2` | probable |
| +1808 | `matriz1_fila3` | probable |
| +1872 | `indice_recurso_parte_1` | probable |
| +1920 | `parte_2` | probable |
| +1936 | `tabla_virtual_parte_2` | probable |
| +2560 | `parte_3` | probable |
| +2576 | `tabla_virtual_parte_3` | probable |
| +3844 | `bandera_parte_3` | probable |
| +3936 | `matriz3_fila0` | probable |
| +3952 | `matriz3_fila1` | probable |
| +3968 | `matriz3_fila2` | probable |
| +3984 | `matriz3_fila3` | probable |
| +4048 | `indice_recurso_parte_3` | probable |

## `escena_modelos_con_tabla`

F-0266: Escena con modelos y objeto con tabla, vista por su destructor (tabla virtual 0x4C5930). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +352 | `escena_interna` | probable |
| +368 | `tabla_virtual_dibujo` | probable |
| +392 | `tabla_virtual_movimiento` | probable |
| +488 | `tabla_virtual_instancia` | probable |
| +528 | `puntero_base_virtual` | probable |
| +532 | `puntero_base_virtual_2` | probable |
| +540 | `tabla_virtual_instancia_2` | probable |
| +544 | `objeto_con_tabla` | probable |
| +588 | `tabla_virtual_archivos` | probable |
| +592 | `parte_matriz` | probable |
| +664 | `tabla_virtual_parte_matriz` | probable |
| +768 | `base_virtual_desmontable` | probable |
| +800 | `base_virtual_modelo` | probable |
| +1088 | `base_virtual_2` | probable |

## `efecto_cinco_partes_render`

F-0266: Cinco partes hijas con estados de dibujo propios (tabla virtual 0x4C5BE8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +512 | `render_parte_1` | probable |
| +1668 | `bandera_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_virtual_parte_2` | probable |
| +1856 | `render_parte_2` | probable |
| +3012 | `bandera_parte_2` | probable |
| +3072 | `parte_3` | probable |
| +3088 | `tabla_virtual_parte_3` | probable |
| +3200 | `render_parte_3` | probable |
| +4356 | `bandera_parte_3` | probable |
| +4416 | `parte_4` | probable |
| +4432 | `tabla_virtual_parte_4` | probable |
| +5700 | `bandera_parte_4` | probable |
| +5760 | `parte_5` | probable |
| +5776 | `tabla_virtual_parte_5` | probable |
| +5792 | `estado_mezcla_alfa` | probable |
| +5888 | `dibujo_textura` | probable |

## `efecto_base_cruzada`

F-0266: Partes hijas orientadas con una base de productos cruzados (tabla virtual 0x4C5D38). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +416 | `estado_mezcla_alfa` | probable |
| +512 | `parametros_dibujo_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +3104 | `matriz2_fila0` | probable |
| +3120 | `matriz2_fila1` | probable |
| +3136 | `matriz2_fila2` | probable |
| +3152 | `matriz2_fila3` | probable |
| +3168 | `bandera_parte_2` | probable |
| +3184 | `eje_vertical_parte_2` | probable |
| +3200 | `eje_lateral_parte_2` | probable |
| +3216 | `numero_parte_2` | probable |
| +3264 | `parte_3` | probable |
| +4640 | `matriz3_fila0` | probable |
| +4656 | `matriz3_fila1` | probable |
| +4672 | `matriz3_fila2` | probable |
| +4688 | `matriz3_fila3` | probable |
| +4704 | `bandera_parte_3` | probable |
| +4720 | `eje_vertical_parte_3` | probable |
| +4736 | `eje_lateral_parte_3` | probable |
| +4752 | `numero_parte_3` | probable |
| +4800 | `parte_4` | probable |

## `escena_paquetes_graficos`

F-0266: Escena de modelos con paquetes graficos, vista por su destructor (tabla virtual 0x4C63B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_paquetes` | probable |
| +424 | `tabla_virtual_mixto` | probable |
| +520 | `tabla_virtual_partes_mov` | probable |
| +832 | `puntero_base_virtual` | probable |
| +852 | `tabla_virtual_movimiento` | probable |
| +1008 | `tabla_virtual_instancia_2` | probable |
| +1336 | `tabla_virtual_instancia_3` | probable |
| +1500 | `tabla_virtual_tabla_objetos` | probable |
| +1564 | `tabla_virtual_archivos` | probable |
| +1640 | `tabla_virtual_parte_matriz` | probable |
| +1700 | `base_virtual` | probable |

## `grupo_siete_partes_matriz`

F-0266: Grupo de partes hijas que reciben matrices copiadas (tabla virtual 0x4C6588). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1728 | `parte_2` | probable |
| +3072 | `parte_3` | probable |
| +4416 | `parte_4` | probable |
| +4432 | `tabla_virtual_parte_4` | probable |
| +5760 | `parte_5` | probable |
| +5776 | `tabla_virtual_parte_5` | probable |
| +7104 | `parte_6` | probable |
| +7120 | `tabla_virtual_parte_6` | probable |
| +8448 | `parte_7` | probable |

## `efecto_cinco_modelos`

F-0266: Cinco modelos hijos orientados con ejes cruzados y escalados (tabla virtual 0x4C65F8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +352 | `parte_1` | probable |
| +768 | `matriz1_fila0` | probable |
| +784 | `matriz1_fila1` | probable |
| +800 | `matriz1_fila2` | probable |
| +816 | `matriz1_fila3` | probable |
| +832 | `bandera_parte_1` | probable |
| +848 | `eje_parte_1` | probable |
| +864 | `eje_lateral_parte_1` | probable |
| +1632 | `parte_2` | probable |
| +2048 | `matriz2_fila0` | probable |
| +2064 | `matriz2_fila1` | probable |
| +2080 | `matriz2_fila2` | probable |
| +2096 | `matriz2_fila3` | probable |
| +2112 | `bandera_parte_2` | probable |
| +2128 | `eje_parte_2` | probable |
| +2144 | `eje_lateral_parte_2` | probable |
| +2912 | `parte_3` | probable |
| +2928 | `tabla_virtual_parte_3` | probable |
| +5632 | `parte_4` | probable |
| +6048 | `matriz4_fila0` | probable |
| +6064 | `matriz4_fila1` | probable |
| +6080 | `matriz4_fila2` | probable |
| +6096 | `matriz4_fila3` | probable |
| +6112 | `bandera_parte_4` | probable |
| +6128 | `eje_parte_4` | probable |
| +6144 | `eje_lateral_parte_4` | probable |
| +6912 | `parte_5` | probable |
| +7328 | `matriz5_fila0` | probable |
| +7344 | `matriz5_fila1` | probable |
| +7360 | `matriz5_fila2` | probable |
| +7376 | `matriz5_fila3` | probable |
| +7392 | `bandera_parte_5` | probable |
| +7408 | `eje_parte_5` | probable |
| +7424 | `eje_lateral_parte_5` | probable |

## `base_cinco_modelos`

F-0266: Clase base que reinicia las matrices de los modelos hijos (tabla virtual 0x4C65F8, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +768 | `matriz1_fila0` | probable |
| +784 | `matriz1_fila1` | probable |
| +800 | `matriz1_fila2` | probable |
| +816 | `matriz1_fila3` | probable |
| +2048 | `matriz2_fila0` | probable |
| +2064 | `matriz2_fila1` | probable |
| +2080 | `matriz2_fila2` | probable |
| +2096 | `matriz2_fila3` | probable |
| +2912 | `parte_3` | probable |
| +2928 | `tabla_virtual_parte_3` | probable |
| +5472 | `matriz3_fila0` | probable |
| +5488 | `matriz3_fila1` | probable |
| +5504 | `matriz3_fila2` | probable |
| +5520 | `matriz3_fila3` | probable |
| +6048 | `matriz4_fila0` | probable |
| +6064 | `matriz4_fila1` | probable |
| +6080 | `matriz4_fila2` | probable |
| +6096 | `matriz4_fila3` | probable |
| +7328 | `matriz5_fila0` | probable |
| +7344 | `matriz5_fila1` | probable |
| +7360 | `matriz5_fila2` | probable |
| +7376 | `matriz5_fila3` | probable |

## `base_cinco_partes`

F-0266: Clase base de cinco partes con color y temporizador (tabla virtual 0x4C67B8, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `tiempo` | probable |
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_virtual_parte_2` | probable |
| +3072 | `parte_3` | probable |
| +3088 | `tabla_virtual_parte_3` | probable |
| +4416 | `parte_4` | probable |
| +4432 | `tabla_virtual_parte_4` | probable |
| +5760 | `parte_5` | probable |
| +5776 | `tabla_virtual_parte_5` | probable |

## `efecto_cuatro_modelos_render`

F-0266: Cuatro modelos hijos con estados de dibujo propios (tabla virtual 0x4C74D8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +512 | `render_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_virtual_parte_2` | probable |
| +1856 | `render_parte_2` | probable |
| +3072 | `parte_3` | probable |
| +3088 | `tabla_virtual_parte_3` | probable |
| +3200 | `render_parte_3` | probable |
| +4416 | `parte_4` | probable |
| +4432 | `tabla_virtual_parte_4` | probable |
| +4544 | `render_parte_4` | probable |

## `efecto_modelos_escalados`

F-0266: Modelos hijos orientados y escalados con ejes cruzados (tabla virtual 0x4C78C8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `parte_1` | probable |
| +368 | `tabla_virtual_parte_1` | probable |
| +768 | `matriz1_fila0` | probable |
| +784 | `matriz1_fila1` | probable |
| +800 | `matriz1_fila2` | probable |
| +816 | `matriz1_fila3` | probable |
| +832 | `bandera_parte_1` | probable |
| +848 | `eje_parte_1` | probable |
| +864 | `eje_lateral_parte_1` | probable |
| +1632 | `parte_2` | probable |
| +1648 | `tabla_virtual_parte_2` | probable |
| +2048 | `matriz2_fila0` | probable |
| +2064 | `matriz2_fila1` | probable |
| +2080 | `matriz2_fila2` | probable |
| +2096 | `matriz2_fila3` | probable |
| +2112 | `bandera_parte_2` | probable |
| +2128 | `eje_parte_2` | probable |
| +2144 | `eje_lateral_parte_2` | probable |
| +2912 | `parte_3` | probable |
| +2928 | `tabla_virtual_parte_3` | probable |
| +3328 | `matriz3_fila0` | probable |
| +3344 | `matriz3_fila1` | probable |
| +3360 | `matriz3_fila2` | probable |
| +3376 | `matriz3_fila3` | probable |
| +3392 | `bandera_parte_3` | probable |
| +3408 | `eje_parte_3` | probable |
| +3424 | `eje_lateral_parte_3` | probable |
| +4224 | `parte_4` | probable |

## `escena_arreglo_paquetes`

F-0266: Escena con arreglo de partes y modelos, vista por su destructor (tabla virtual 0x4C7920). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `parte_compuesta` | probable |
| +400 | `tabla_virtual_paquetes` | probable |
| +424 | `tabla_virtual_mixto` | probable |
| +520 | `tabla_virtual_partes_mov` | probable |
| +832 | `puntero_base_virtual` | probable |
| +852 | `tabla_virtual_movimiento` | probable |
| +1008 | `tabla_virtual_instancia_2` | probable |
| +1336 | `tabla_virtual_instancia_3` | probable |
| +1500 | `tabla_virtual_tabla_objetos` | probable |
| +1564 | `tabla_virtual_archivos` | probable |
| +1640 | `tabla_virtual_parte_matriz` | probable |
| +1876 | `base_virtual` | probable |
| +1920 | `arreglo_partes_2` | probable |

## `efecto_dos_partes_fundido`

F-0266: Dos partes que arrancan en cuadro al azar y se desvanecen (tabla virtual 0x4C7E08). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +352 | `fundido_activo` | probable |
| +356 | `tiempo_restante` | probable |
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +1668 | `bandera_parte_1` | probable |
| +1872 | `numero_parte_1` | probable |
| +1920 | `parte_2` | probable |
| +1936 | `tabla_virtual_parte_2` | probable |
| +3204 | `bandera_parte_2` | probable |
| +3408 | `numero_parte_2` | probable |

## `escena_modelos_base_cruzada`

F-0266: escena que crea cuatro modelos y arma sus bases (tabla virtual 0x4C8348). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `modelo_1` | probable |
| +400 | `tabla_virtual_modelo_1` | probable |
| +416 | `estado_mezcla_alfa` | probable |
| +512 | `parametros_dibujo` | probable |
| +1728 | `modelo_2` | probable |
| +3104 | `base_a_fila_0` | probable |
| +3120 | `base_a_fila_1` | probable |
| +3136 | `base_a_fila_2` | probable |
| +3152 | `base_a_fila_3` | probable |
| +3168 | `bandera_base_a` | probable |
| +3184 | `base_a_arriba` | probable |
| +3200 | `base_a_lateral` | probable |
| +3216 | `numero_modelo_2` | probable |
| +3264 | `modelo_3` | probable |
| +4640 | `base_b_fila_0` | probable |
| +4656 | `base_b_fila_1` | probable |
| +4672 | `base_b_fila_2` | probable |
| +4688 | `base_b_fila_3` | probable |
| +4704 | `bandera_base_b` | probable |
| +4720 | `base_b_arriba` | probable |
| +4736 | `base_b_lateral` | probable |
| +4752 | `numero_modelo_3` | probable |
| +4800 | `modelo_4` | probable |

## `modelo_compuesto_destruible`

F-0266: objeto compuesto cuyo destructor restaura las tablas de sus partes (tabla virtual 0x4C86B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_paquetes` | probable |
| +424 | `tv_modelo_paquetes_grafico` | probable |
| +520 | `tv_modelo_mixto` | probable |
| +832 | `puntero_base_virtual` | probable |
| +852 | `tv_modelo_partes_movimiento` | probable |
| +1008 | `tabla_virtual_instancia_2` | probable |
| +1336 | `tabla_virtual_instancia_3` | probable |
| +1500 | `tabla_virtual_tabla_objetos` | probable |
| +1564 | `tabla_virtual_archivos` | probable |
| +1640 | `tabla_virtual_parte_matriz` | probable |
| +1700 | `base_virtual` | probable |

## `escena_modelos_base_desplaz`

F-0266: escena que crea cuatro modelos con bases desplazadas (tabla virtual 0x4C8888). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `modelo_1` | probable |
| +1728 | `modelo_2` | probable |
| +3104 | `base_a_fila_0` | probable |
| +3120 | `base_a_fila_1` | probable |
| +3136 | `base_a_fila_2` | probable |
| +3152 | `base_a_fila_3` | probable |
| +3168 | `bandera_base_a` | probable |
| +3184 | `base_a_vector_1` | probable |
| +3200 | `base_a_eje_normal` | probable |
| +3216 | `numero_modelo_2` | probable |
| +3264 | `modelo_3` | probable |
| +4640 | `base_b_fila_0` | probable |
| +4656 | `base_b_fila_1` | probable |
| +4672 | `base_b_fila_2` | probable |
| +4688 | `base_b_fila_3` | probable |
| +4704 | `bandera_base_b` | probable |
| +4720 | `base_b_vector_1` | probable |
| +4736 | `base_b_eje_normal` | probable |
| +4752 | `numero_modelo_3` | probable |
| +4800 | `modelo_4` | probable |
| +4816 | `tabla_virtual_modelo_4` | probable |

## `escena_ocho_modelos`

F-0266: escena que inicia ocho modelos y los agrega a su lista (tabla virtual 0x4C8968). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `modelo_1` | probable |
| +400 | `tabla_virtual_modelo_1` | probable |
| +1728 | `modelo_2` | probable |
| +1744 | `tabla_virtual_modelo_2` | probable |
| +3072 | `modelo_3` | probable |
| +3088 | `tabla_virtual_modelo_3` | probable |
| +4416 | `modelo_4` | probable |
| +4432 | `tabla_virtual_modelo_4` | probable |
| +5760 | `modelo_5` | probable |
| +7104 | `modelo_6` | probable |
| +7120 | `tabla_virtual_modelo_6` | probable |
| +8448 | `modelo_7` | probable |
| +8464 | `tabla_virtual_modelo_7` | probable |
| +9792 | `modelo_8` | probable |
| +9808 | `tabla_virtual_modelo_8` | probable |

## `escena_matrices_escaladas`

F-0266: escena con modelos cuyas matrices escala cada cuadro (tabla virtual 0x4C8CE8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `modelo_1` | probable |
| +768 | `matriz_modelo_1_fila_0` | probable |
| +784 | `matriz_modelo_1_fila_1` | probable |
| +800 | `matriz_modelo_1_fila_2` | probable |
| +816 | `matriz_modelo_1_fila_3` | probable |
| +1632 | `modelo_2` | probable |
| +2048 | `matriz_modelo_2_fila_0` | probable |
| +2064 | `matriz_modelo_2_fila_1` | probable |
| +2080 | `matriz_modelo_2_fila_2` | probable |
| +2096 | `matriz_modelo_2_fila_3` | probable |
| +2912 | `modelo_3` | probable |
| +2928 | `tabla_virtual_modelo_3` | probable |
| +4096 | `modelo_4` | probable |
| +5584 | `numero_modelo_4` | probable |
| +5632 | `modelo_5` | probable |
| +6048 | `matriz_modelo_5_fila_0` | probable |
| +6064 | `matriz_modelo_5_fila_1` | probable |
| +6080 | `matriz_modelo_5_fila_2` | probable |
| +6096 | `matriz_modelo_5_fila_3` | probable |
| +6912 | `modelo_6` | probable |
| +7328 | `matriz_modelo_6_fila_0` | probable |
| +7344 | `matriz_modelo_6_fila_1` | probable |
| +7360 | `matriz_modelo_6_fila_2` | probable |
| +7376 | `matriz_modelo_6_fila_3` | probable |

## `escena_seis_modelos`

F-0266: escena que inicia varios modelos y los agrega a su lista (tabla virtual 0x4C8D58). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `modelo_1` | probable |
| +400 | `tabla_virtual_modelo_1` | probable |
| +1728 | `modelo_2` | probable |
| +1744 | `tabla_virtual_modelo_2` | probable |
| +3072 | `modelo_3` | probable |
| +3088 | `tabla_virtual_modelo_3` | probable |
| +4416 | `modelo_4` | probable |
| +4432 | `tabla_virtual_modelo_4` | probable |
| +5760 | `modelo_5` | probable |
| +7104 | `modelo_6` | probable |

## `menu_lista_de_sprites`

F-0266: clase base de menus en lista con sprites (tabla virtual 0x4C9880, metodos compartidos por 6 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +106 | `modo_lista` | probable |
| +108 | `ventana_nueve_cortes` | probable |
| +112 | `panel_mueve_sprites` | probable |
| +116 | `ancho_maximo` | probable |
| +132 | `desplazamiento_x` | probable |
| +136 | `desplazamiento_y` | probable |
| +140 | `arreglo_sprites` | probable |
| +144 | `cantidad_entradas` | probable |
| +146 | `indice_primera_entrada` | probable |
| +148 | `entradas_desde_tabla` | probable |
| +152 | `cursor` | probable |
| +156 | `animacion_color` | probable |
| +160 | `mando` | probable |
| +162 | `con_cursor` | probable |
| +164 | `total_filas` | probable |
| +166 | `filas_visibles` | probable |
| +168 | `opcion` | probable |
| +170 | `primera_fila_visible` | probable |
| +174 | `pasos_por_pulsacion` | probable |
| +176 | `elegida` | probable |
| +184 | `habilitadas` | probable |

## `menu_lista_reconstruible`

F-0266: metodos base para reconstruir entradas de un menu en lista (tabla virtual 0x4C9880, metodos compartidos por 7 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +116 | `ancho_maximo` | probable |
| +132 | `desplazamiento_x` | probable |
| +136 | `desplazamiento_y` | probable |
| +140 | `arreglo_sprites` | probable |
| +144 | `cantidad_entradas` | probable |
| +146 | `indice_primera_entrada` | probable |
| +148 | `arreglo_externo` | probable |

## `menu_lista_liberable`

F-0266: menu en lista cuyo destructor libera sus buffers (tabla virtual 0x4C9A14). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `buffer_propio` | probable |
| +20 | `tabla_virtual_base_1` | probable |
| +36 | `tabla_virtual_base_2` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `subobjeto_base_3` | probable |
| +72 | `tabla_virtual_base_3` | probable |
| +106 | `modo_lista` | probable |
| +108 | `parte_modo_1` | probable |
| +112 | `parte_modo_2` | probable |
| +140 | `arreglo_sprites` | probable |
| +144 | `cantidad_entradas` | probable |
| +148 | `entradas_desde_tabla` | probable |
| +152 | `cursor` | probable |
| +156 | `animacion` | probable |
| +184 | `banderas_por_entrada` | probable |

## `menu_textura_y_ventana`

F-0266: menu que carga un archivo y crea textura y ventana (tabla virtual 0x4C9D3C). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `ancho` | probable |
| +20 | `alto` | probable |
| +48 | `estado_carga` | probable |
| +68 | `cabecera_tim` | probable |
| +72 | `buffers_textura` | probable |
| +76 | `textura` | probable |
| +80 | `panel_1` | probable |
| +88 | `tabla_virtual_panel_1` | probable |
| +92 | `hijo_panel_1` | probable |
| +464 | `panel_2` | probable |
| +472 | `tabla_virtual_panel_2` | probable |
| +476 | `hijo_panel_2` | probable |
| +848 | `textura_prestada` | probable |
| +864 | `sprite` | probable |

## `menu_nueve_elementos`

F-0266: menu con nueve sprites repartidos en dos paneles (tabla virtual 0x4C9DAC). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `estado_carga` | probable |
| +56 | `bandera_elementos` | probable |
| +68 | `cabecera_tim` | probable |
| +72 | `bloques_vram` | probable |
| +76 | `textura` | probable |
| +80 | `panel_1` | probable |
| +88 | `tabla_virtual_panel_1` | probable |
| +92 | `hijo_panel_1` | probable |
| +464 | `panel_2` | probable |
| +472 | `tabla_virtual_panel_2` | probable |
| +476 | `hijo_panel_2` | probable |
| +864 | `arreglo_elementos` | probable |

## `nodos_compartidos_destructor`

F-0266: objeto con dos nodos cuyo destructor restaura tablas (tabla virtual 0x4C9E60). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +276 | `tabla_virtual_secundaria` | probable |
| +288 | `subobjeto_primero` | probable |
| +432 | `tabla_virtual_tercera` | probable |
| +704 | `subobjeto_segundo` | probable |
| +760 | `tabla_virtual_cuarta` | probable |
| +884 | `nodo_primero` | probable |
| +888 | `nodo_segundo` | probable |
| +892 | `base_virtual_compartida` | probable |
| +908 | `tabla_virtual_desmontable` | probable |

## `modelo_con_entradas_copiadas`

F-0266: modelo que copia entradas de un origen y crea dos nodos (tabla virtual 0x4C9EC8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `tarea_carga` | probable |
| +264 | `cantidad_entradas` | probable |
| +272 | `arreglo_entradas` | probable |
| +880 | `origen_compartido` | probable |
| +884 | `nodo_primero` | probable |
| +888 | `nodo_segundo` | probable |

## `panel_menu_animado`

F-0266: panel de menu con sprites y animaciones de color (tabla virtual 0x4CA3A8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `vector_posicion` | probable |
| +80 | `puntero_base_virtual` | probable |
| +92 | `puntero_objeto_seguido` | probable |
| +96 | `estado` | probable |
| +104 | `tabla_virtual` | probable |
| +108 | `lista_animaciones` | probable |
| +128 | `animaciones_w_vertices` | probable |
| +448 | `animacion_escala` | probable |
| +464 | `valor_escala` | probable |
| +528 | `animacion_rotacion` | probable |
| +544 | `valor_rotacion` | probable |
| +608 | `objeto_hijo` | probable |
| +612 | `textura_base` | probable |
| +620 | `puntero_base_compacta` | probable |
| +672 | `tabla_virtual_secundaria` | probable |
| +676 | `banderas_carga_volteo` | probable |
| +688 | `animaciones_xyz_vertices` | probable |
| +1648 | `animacion_u_origen` | probable |
| +1664 | `valor_u_origen` | probable |
| +1728 | `animacion_v_origen` | probable |
| +1744 | `valor_v_origen` | probable |
| +1808 | `animacion_ancho_uv` | probable |
| +1824 | `valor_ancho_uv` | probable |
| +1888 | `animacion_alto_uv` | probable |
| +1904 | `valor_alto_uv` | probable |
| +1968 | `animacion_ancho_panel` | probable |
| +2048 | `animacion_alto_panel` | probable |
| +2128 | `sprite_textura` | probable |
| +2292 | `puntero_posiciones_sprite` | probable |
| +2316 | `puntero_coord_textura` | probable |
| +2320 | `base_alternativa` | probable |
| +2328 | `puntero_base_alternativa` | probable |

## `efecto_partes_aleatorias`

F-0266: efecto que genera partes con modelos al azar y las dibuja (tabla virtual 0x4CA9B8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `nodo_escena` | probable |
| +448 | `estado_mezcla_alfa` | probable |
| +544 | `estado_pruebas_gs` | probable |
| +608 | `escala` | probable |
| +672 | `objeto_hijo` | probable |
| +688 | `modelo_origen` | probable |
| +692 | `buffer_sprites` | probable |
| +696 | `arreglo_entradas_partes` | probable |
| +700 | `maximo_sprites` | probable |
| +702 | `cantidad_sprites` | probable |

## `escena_modelo_con_movimiento`

F-0266: carga un archivo y aplica mezcla de movimiento a un modelo (tabla virtual 0x4CA9E0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `cargador_archivo` | probable |
| +192 | `tabla_virtual_cargador` | probable |
| +196 | `buffer_archivo` | probable |
| +256 | `modelo` | probable |
| +532 | `tabla_virtual_modelo` | probable |
| +960 | `mezcla_movimiento` | probable |
| +1104 | `vector_movimiento` | probable |
| +1280 | `datos_movimiento` | probable |

## `escena_modelos_por_ranura`

F-0266: escena con bloques de 960 bytes activados por mascara (tabla virtual 0x4CAB00). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `cargador_archivo` | probable |
| +192 | `tabla_virtual_cargador` | probable |
| +196 | `buffer_archivo` | probable |
| +256 | `modelos_ranura` | probable |
| +2176 | `movimientos_ranura` | probable |
| +2304 | `mascara_ranuras` | probable |

## `pantalla_seleccion_modo`

F-0266: pantalla de seleccion de modo manejada con el mando (tabla virtual 0x4CAB84). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `datos_archivo_primero` | probable |
| +64 | `datos_archivo_segundo` | probable |
| +68 | `datos_archivo_tercero` | probable |
| +72 | `peticion_recursos` | probable |
| +76 | `arreglo_seis_objetos` | probable |
| +100 | `objeto_con_animaciones` | probable |
| +104 | `objeto_con_arreglos` | probable |
| +108 | `camara` | probable |
| +112 | `capa_dibujo_primera` | probable |
| +116 | `capa_dibujo_segunda` | probable |
| +120 | `arreglo_pares_textura` | probable |
| +124 | `par_texturas` | probable |
| +128 | `arreglo_texturas_primero` | probable |
| +200 | `arreglo_texturas_segundo` | probable |
| +270 | `cantidad_matrices` | probable |
| +272 | `arreglo_matrices` | probable |
| +280 | `caja_ventana_280` | probable |
| +284 | `contexto_peticion_recursos` | probable |
| +288 | `contexto_par_texturas` | probable |
| +296 | `contexto_texturas_primero` | probable |
| +300 | `contexto_texturas_segundo` | probable |
| +304 | `contexto_camara` | probable |
| +308 | `contexto_capa_primera` | probable |
| +312 | `contexto_capa_segunda` | probable |
| +316 | `contexto_fase_inicial` | probable |
| +320 | `contexto_datos_segundo` | probable |
| +328 | `fase_inicial` | probable |
| +344 | `peticion_archivo_344` | probable |

## `tarea_menu_con_capa`

F-0266: tarea de menu que despacha metodos y libera sus recursos (tabla virtual 0x4CADA4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_base_1` | probable |
| +36 | `tabla_virtual_base_2` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `selector_metodo` | probable |
| +76 | `referencia_liberable` | probable |
| +80 | `arreglo_entradas` | probable |
| +84 | `arreglo_texturas` | probable |

## `hud_reloj_y_barras`

F-0266: hud que crea el reloj y las barras de vida (tabla virtual 0x4CB364). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `par_texturas` | probable |
| +64 | `texturas_prestadas` | probable |
| +72 | `carga_archivos` | probable |
| +76 | `barra_vida_1` | probable |
| +80 | `barra_vida_2` | probable |
| +84 | `reloj` | probable |
| +88 | `valor_barra_1` | probable |
| +92 | `valor_barra_2` | probable |
| +96 | `mensaje` | probable |

## `grupo_escenario`

F-0266: escenario que actualiza, dibuja y reproduce sonidos (tabla virtual 0x4CB610). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +64 | `matriz_fila_0` | probable |
| +80 | `matriz_fila_1` | probable |
| +96 | `matriz_fila_2` | probable |
| +112 | `matriz_fila_3` | probable |
| +268 | `cantidad_columnas` | probable |
| +280 | `arreglo_elementos` | probable |
| +308 | `cantidad_efectos` | probable |
| +480 | `arreglo_piezas_rotas` | probable |
| +484 | `tiempo_restante` | probable |

## `control_peleador`

F-0266: lee el mando y decide las acciones del peleador (tabla virtual 0x4CB8C0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_base_1` | probable |
| +36 | `tabla_virtual_base_2` | probable |
| +56 | `tabla_virtual` | probable |
| +65 | `control_bloqueado` | probable |
| +66 | `guardia_bloqueada` | probable |
| +67 | `aura_bloqueada` | probable |
| +68 | `impulso_bloqueado` | probable |
| +76 | `indice_mando` | probable |
| +80 | `historial_entradas` | probable |

## `menu_texto_con_audio`

F-0266: menu que abre una ventana de texto y reproduce un flujo (tabla virtual 0x4CBBE4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `contador_fase` | probable |
| +68 | `ventana_texto` | probable |
| +76 | `tiempo` | probable |
| +80 | `opacidad_ventana` | probable |
| +84 | `tiempo_limite` | probable |
| +96 | `entrada_flujo` | probable |

## `textura_con_paquetes`

F-0266: textura copiada con sus paquetes de transferencia (tabla virtual 0x4CC710). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +128 | `bloque_vram` | probable |
| +132 | `copia_colores` | probable |
| +136 | `formato_color` | probable |
| +140 | `tipo_paleta` | probable |
| +144 | `modo_clut` | probable |
| +148 | `banderas` | probable |

## `malla_por_lotes`

F-0266: malla que se dibuja por lotes con cuatro flujos (tabla virtual 0x4CC980). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `banderas_arreglos_propios` | probable |
| +8 | `arreglo_flujo_1` | probable |
| +12 | `arreglo_flujo_2` | probable |
| +16 | `arreglo_flujo_3` | probable |
| +20 | `arreglo_flujo_4` | probable |
| +24 | `arreglo_flujo_5` | probable |
| +28 | `cantidad_elementos` | probable |
| +40 | `tamano_elemento_posicion` | probable |
| +42 | `tamano_elemento_uv` | probable |
| +43 | `tamano_elemento_color` | probable |
| +48 | `etiqueta_gif` | probable |
| +56 | `registros_etiqueta_gif` | probable |
| +64 | `tabla_virtual_secundaria` | probable |
| +80 | `elementos_por_lote` | probable |

## `grupo_escenario_2`

F-0266: Grupo de escenario que actualiza celdas y subpartes y mueve la camara (tabla virtual 0x4CD1C0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +268 | `cantidad_columnas` | probable |
| +270 | `cantidad_filas` | probable |
| +280 | `celdas` | probable |
| +402 | `cantidad_vistas` | probable |
| +432 | `direccion_camara` | probable |

## `objeto_con_sprites`

Funciones: 0x00330FB0

F-0266: Objeto de combate que destruye sus sprites y miembros (tabla virtual 0x4CD210). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `puntero_modelo` | probable |
| +8 | `puntero_nodo` | probable |
| +12 | `escena_3d` | probable |
| +16 | `tabla_virtual` | probable |
| +20 | `objeto_base_incrustado` | probable |
| +36 | `tabla_virtual_36` | probable |
| +48 | `sprite_incrustado_b` | probable |
| +416 | `modelo_incrustado` | probable |
| +672 | `puntero_base_virtual` | probable |
| +692 | `tabla_virtual_692` | probable |
| +704 | `nodo_incrustado` | probable |

## `objeto_flujo_e_hijo`

F-0266: Objeto que libera un flujo y un hijo propio (tabla virtual 0x4CD340). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +276 | `tabla_virtual` | probable |
| +432 | `tabla_virtual_432` | probable |
| +760 | `tabla_virtual_760` | probable |
| +916 | `tabla_archivos` | probable |
| +984 | `tareas_carga` | probable |
| +1696 | `hijo_listo` | probable |
| +1697 | `bandera_tiene_hijo` | probable |
| +1700 | `hijo_propio` | probable |
| +1704 | `cargador_modelo` | probable |
| +1724 | `tabla_virtual_1724` | probable |
| +1740 | `tabla_virtual_1740` | probable |
| +1760 | `tabla_virtual_1760` | probable |
| +1792 | `memoria_archivo` | probable |
| +1888 | `tabla_virtual_1888` | probable |

## `modelo_hijo_indexado`

F-0266: Objeto que crea un modelo hijo por indice y libera su arreglo (tabla virtual 0x4CD3A8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1696 | `hijo_listo` | probable |
| +1697 | `bandera_tiene_hijo` | probable |
| +1700 | `modelo_hijo` | probable |
| +1704 | `cargador_modelo` | probable |
| +1784 | `tabla_virtual_miembro` | probable |
| +1792 | `memoria_archivo` | probable |

## `ventana_de_dialogo`

F-0266: Ventana de texto de dialogo que se activa y se muestra (tabla virtual 0x4CD46C). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `texto_dialogo` | probable |
| +24 | `tabla_virtual_24` | probable |
| +28 | `puntero_base_virtual` | probable |
| +232 | `tabla_virtual_232` | probable |
| +236 | `tabla_virtual_236` | probable |
| +504 | `banderas_principales` | probable |
| +505 | `banderas` | probable |
| +768 | `tabla_virtual` | probable |
| +812 | `interfaz_animacion` | probable |
| +832 | `tabla_virtual_832` | probable |
| +848 | `tabla_virtual_848` | probable |
| +868 | `tabla_virtual_868` | probable |
| +884 | `tabla_virtual_884` | probable |
| +928 | `estado_ventana` | probable |
| +932 | `icono_animado` | probable |
| +940 | `objeto_base_virtual` | probable |
| +956 | `tabla_virtual_956` | probable |

## `ventana_menu_con_mando`

F-0266: Ventana de menu con corrutina que lee el mando (tabla virtual 0x4CD654). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +56 | `tabla_virtual_56` | probable |
| +68 | `bandera_recurso_ajeno` | probable |
| +76 | `ventana` | probable |
| +80 | `peticion_cabecera` | probable |
| +84 | `cabecera_archivo` | probable |

## `particulas_cerca_camara`

F-0266: Particulas de escenario generadas al azar cerca de la camara (tabla virtual 0x4CDAD8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `entradas` | probable |
| +676 | `recurso_particula` | probable |
| +680 | `cantidad_entradas` | probable |
| +682 | `indice_entrada` | probable |
| +684 | `emision_activa` | probable |
| +752 | `velocidad_deriva` | probable |

## `particulas_con_fundido`

F-0266: Particulas de escenario que reaparecen y actualizan su fundido (tabla virtual 0x4CDC88). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `entradas` | probable |
| +676 | `recurso_particula` | probable |
| +680 | `acumulador_tiempo` | probable |
| +684 | `intervalo_aparicion` | probable |
| +692 | `aceleracion_vertical` | probable |
| +696 | `cantidad_entradas` | probable |
| +698 | `indice_entrada` | probable |
| +700 | `emision_activa` | probable |

## `particulas_por_intervalo`

F-0266: Emisor que crea particulas al azar cada cierto intervalo (tabla virtual 0x4CDD18). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `entradas` | probable |
| +676 | `objeto_sprites` | probable |
| +680 | `acumulador_tiempo` | probable |
| +684 | `intervalo_aparicion` | probable |
| +692 | `velocidad_vertical` | probable |
| +696 | `cantidad_entradas` | probable |
| +698 | `indice_entrada` | probable |

## `destello_de_escenario`

F-0266: Destello de lente que se engancha a la escena y pone luces (tabla virtual 0x4CDD94). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +192 | `lector_profundidad` | probable |
| +208 | `escena` | probable |
| +276 | `sprite_resplandor` | probable |

## `efecto_por_entradas`

F-0266: Efecto de escenario con arreglos de entradas de particulas (tabla virtual 0x4CDE20). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `matriz_desplazamiento_1` | probable |
| +12 | `matriz_desplazamiento_2` | probable |
| +16 | `matriz_desplazamiento_3` | probable |
| +20 | `cantidad_entradas` | probable |
| +24 | `entradas` | probable |

## `efecto_tres_listas`

F-0266: Efecto con tres listas de objetos enlazadas por nombre (tabla virtual 0x4CE030). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tabla_virtual` | probable |
| +80 | `animacion_uv_a` | probable |
| +152 | `tabla_virtual_lista_a` | probable |
| +160 | `animacion_uv_b` | probable |
| +232 | `tabla_virtual_lista_b` | probable |
| +240 | `animacion_uv_c` | probable |
| +312 | `tabla_virtual_lista_c` | probable |

## `cartel_mapa_historia`

F-0266: Secuencia de cartel del mapa del modo historia (tabla virtual 0x4CE244). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +56 | `tabla_virtual_56` | probable |
| +60 | `peticion_archivo` | probable |
| +76 | `tabla_virtual_peticion` | probable |
| +96 | `sprite` | probable |
| +104 | `tabla_virtual_sprite` | probable |
| +256 | `puntero_a_textura` | probable |
| +480 | `textura` | probable |
| +548 | `datos_comprimidos` | probable |
| +552 | `datos_descomprimidos` | probable |
| +556 | `ventana_texto` | probable |
| +560 | `tabla_textos` | probable |
| +564 | `opacidad` | probable |
| +572 | `flujo_fijo` | probable |
| +576 | `indice_cartel` | probable |

## `pantalla_opciones`

F-0266: Pantalla de opciones que carga archivos y arma el menu (tabla virtual 0x4CE6C4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +76 | `buffers_textura` | probable |
| +80 | `arreglo_texturas` | probable |
| +88 | `puntero_datos_textos` | probable |
| +92 | `ventana_dialogo` | probable |
| +96 | `submenu_actual` | probable |
| +100 | `tarea_hija` | probable |
| +104 | `fundido_pantalla` | probable |
| +108 | `tabla_recursos` | probable |
| +112 | `camara_vista` | probable |
| +116 | `opcion_elegida` | probable |
| +118 | `bandera_carga_lista` | probable |

## `menu_seis_listas`

F-0266: Pantalla de menu que arma seis listas de entradas (tabla virtual 0x4CE790). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `lista_opciones` | probable |
| +20 | `selector_fila_0` | probable |
| +24 | `selectores_filas_1_a_3` | probable |
| +28 | `selector_fila_4` | probable |

## `tarea_menu_ajustes`

F-0266: Tarea de menu que pide un archivo y aplica ajustes (tabla virtual 0x4CE7C0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `lista_opciones` | probable |
| +12 | `menu` | probable |
| +16 | `tabla_virtual` | probable |
| +24 | `tarea_tarjeta_memoria` | probable |
| +32 | `copia_ajustes_pendiente` | probable |

## `menu_lista_de_items`

F-0266: Pantalla de menu con listas y arreglo de items (tabla virtual 0x4CE7F0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `lista_items` | probable |
| +20 | `vista_lista` | probable |

## `escena_menu_giratoria`

F-0266: Escena de menu que rota nodos y luego se destruye (tabla virtual 0x4CE9F4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +56 | `tabla_virtual_56` | probable |
| +60 | `arreglo_buffers_textura` | probable |
| +64 | `lista_nodos` | probable |
| +68 | `arreglo_texturas` | probable |
| +72 | `modelo` | probable |
| +76 | `peticion_archivo` | probable |
| +80 | `angulo_giro` | probable |
| +84 | `tabla_virtual_incrustada` | probable |

## `pantalla_resultados`

F-0266: Pantalla de resultados con mando y musica (tabla virtual 0x4CEA94). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `paso` | probable |
| +68 | `voz_o_flujo` | probable |
| +72 | `arreglo_sprites` | probable |
| +76 | `buferes_textura` | probable |
| +80 | `arreglo_texturas` | probable |
| +88 | `fundido_pantalla` | probable |
| +92 | `tarea_hija` | probable |
| +96 | `ventana` | probable |
| +108 | `panel_segun_caso` | probable |
| +152 | `indice_mando` | probable |

## `menu_con_fundido`

F-0266: Menu con lista de hijos, fundido de color y sonido (tabla virtual 0x4CEBD0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +332 | `contador_cuadros` | probable |
| +340 | `indice_hijo_mostrado` | probable |
| +344 | `lista_hijos` | probable |
| +348 | `animacion_color` | probable |
| +352 | `hijo_primero` | probable |
| +356 | `ventana_dialogo` | probable |
| +360 | `arreglo_reservado` | probable |

## `estado_menu_con_texto`

F-0266: Estado de menu que arma ventanas de texto (tabla virtual 0x4CEC10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `contador_estado` | probable |
| +12 | `tarea_duena` | probable |
| +20 | `ventana_texto_a` | probable |
| +24 | `ventana_texto_b` | probable |
| +28 | `cadena_texto_a` | probable |
| +32 | `cadena_texto_b` | probable |
| +36 | `modo` | probable |

## `panel_de_menu`

F-0266: Panel de menu con filas de sprites (tabla virtual 0x4CEC90). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo_en_estado` | probable |
| +8 | `ventana` | probable |
| +12 | `tarea_duena` | probable |
| +24 | `cantidad_elementos` | probable |
| +40 | `sprites` | probable |

## `escena_historia`

F-0266: Escena de historia que ejecuta efectos y desbloqueos (tabla virtual 0x4CEF84). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +56 | `tabla_virtual_56` | probable |
| +60 | `caja_texto` | probable |
| +64 | `tarea_menu_guardado` | probable |
| +68 | `tarea_unidades` | probable |
| +72 | `tarea_preparar_combate` | probable |
| +80 | `pantalla_resultados_80` | probable |
| +84 | `registro_historia` | probable |
| +86 | `indice_capitulo` | probable |
| +90 | `indice_en_capitulo` | probable |
| +100 | `valor_tabla_escena` | probable |
| +104 | `numero_escena` | probable |
| +108 | `mapa_de_bits` | probable |
| +115 | `banderas` | probable |
| +124 | `vida_inicial` | probable |
| +220 | `recursos` | probable |
| +224 | `reproductor_escena_224` | probable |

## `modo_patriarca`

F-0266: Modo del patriarca que carga archivos y se actualiza por mando (tabla virtual 0x4CF024). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +60 | `mapa_historia_60` | probable |
| +68 | `control_mapa` | probable |
| +76 | `menu_crea_ventanas_76` | probable |
| +80 | `banco_sonido_80` | probable |
| +84 | `paso_carga` | probable |
| +88 | `peticion_archivo_88` | probable |
| +136 | `memoria_archivo` | probable |
| +144 | `par_texturas` | probable |
| +148 | `arreglo_pantallas` | probable |
| +156 | `indice_flujo` | probable |

## `mapa_historia_con_camara`

F-0266: Escena que carga escenarios y el soporte de camara (tabla virtual 0x4CF074). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual_56` | probable |
| +60 | `buferes_textura` | probable |
| +64 | `escenario` | probable |
| +72 | `peticion_archivo_72` | probable |
| +80 | `soporte_camara` | probable |
| +88 | `memoria_archivo` | probable |
| +92 | `paso_carga` | probable |
| +96 | `objetivo_camara` | probable |
| +112 | `ojo_camara` | probable |
| +128 | `objetivo_base_camara` | probable |
| +144 | `ojo_base_camara` | probable |
| +176 | `animacion_objetivo` | probable |
| +256 | `animacion_ojo` | probable |
| +336 | `cuadro_camara` | probable |

## `lista_texto_con_cursor`

F-0266: Menu de lista de texto leida de archivo con cursor (tabla virtual 0x4CF1D4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +76 | `ventana_lista` | probable |
| +88 | `objeto_audio` | probable |
| +92 | `sonido_en_curso` | probable |
| +96 | `sonido_elegido` | probable |
| +100 | `indice_entrada` | probable |

## `tarea_item_menu`

F-0266: Tarea de item del menu principal con fundido (tabla virtual 0x4CF854). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `contador_cuadros` | probable |
| +72 | `estado` | probable |
| +80 | `tiempo` | probable |
| +96 | `grupos_paneles` | probable |
| +100 | `paneles_menu` | probable |
| +104 | `indice_panel` | probable |
| +108 | `canal_flujo` | probable |

## `pantalla_festividad`

F-0266: Pantalla por estados de dia festivo con fundido (tabla virtual 0x4CFA14). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +56 | `tabla_virtual_56` | probable |
| +68 | `fundido_pantalla` | probable |
| +100 | `arreglo_reservado` | probable |

## `dialogo_mapa_historia`

F-0266: Flujo de dialogo del mapa del modo historia (tabla virtual 0x4CFA64). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual_56` | probable |
| +60 | `ventana_dialogo` | probable |
| +76 | `peticion_archivo` | probable |
| +100 | `indice_archivo_emergente` | probable |
| +102 | `indice_voz` | probable |
| +105 | `modo` | probable |

## `aviso_emergente_historia`

F-0266: Ventana emergente de historia manejada por estados (tabla virtual 0x4CFAB4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual_56` | probable |
| +68 | `sprite` | probable |
| +72 | `datos_textura` | probable |
| +76 | `cargador_archivo` | probable |
| +92 | `tabla_virtual_cargador` | probable |
| +96 | `opacidad` | probable |
| +100 | `profundidad_sprite` | probable |

## `menu_anillo_historia`

F-0266: Menu en anillo del mapa de historia (tabla virtual 0x4CFC14). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +56 | `tabla_virtual_56` | probable |
| +60 | `elementos` | probable |
| +64 | `duracion` | probable |
| +68 | `tiempo` | probable |
| +76 | `posiciones_por_vuelta` | probable |
| +78 | `cantidad_elementos` | probable |
| +80 | `animacion_color` | probable |
| +96 | `angulo_inicial` | probable |

## `cargador_por_estados`

F-0266: Objeto que carga archivos y arreglos por estados (tabla virtual 0x4CFC64). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual_56` | probable |
| +60 | `cargador_archivo` | probable |
| +76 | `tabla_virtual_cargador` | probable |
| +80 | `memoria_archivo` | probable |
| +84 | `par_entradas_capitulo` | probable |

## `escena_dialogo_con_mando`

F-0266: Escena de dialogo que responde al mando (tabla virtual 0x4CFCB4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_20` | probable |
| +36 | `tabla_virtual_36` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual_56` | probable |
| +60 | `dialogo_mapa` | probable |
| +64 | `aviso_emergente` | probable |
| +68 | `escena_mapa` | probable |
| +90 | `contador_pasos` | probable |
| +104 | `tarea_mensaje` | probable |
| +112 | `menu_eleccion` | probable |

## `escena_mapa_historia`

F-0266: escena del mapa del modo historia movida por maquina de estados (tabla virtual 0x4CFD04). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `peticion_archivo` | probable |
| +76 | `tabla_virtual_peticion` | probable |
| +80 | `memoria_archivo` | probable |
| +88 | `arreglo_sprites` | probable |
| +92 | `progreso_fundido` | probable |
| +96 | `sentido_avance` | probable |
| +98 | `indice_actual` | probable |
| +112 | `animacion_giro` | probable |
| +192 | `ventana` | probable |
| +204 | `sprites_seleccion_actual` | probable |
| +208 | `ventana_lanzada` | probable |
| +210 | `fase_animacion` | probable |
| +212 | `opacidad_seleccion` | probable |
| +216 | `copia_opacidad_seleccion` | probable |
| +224 | `animacion_deslizamiento` | probable |
| +304 | `tarea_anillo` | probable |
| +354 | `cantidad_sprites` | probable |
| +364 | `progreso_espera` | probable |

## `sprites_escala_unitaria`

F-0266: grupo de sprites con puntos proyectados por matrices (tabla virtual 0x4CFD40). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `punto_proyectado` | probable |
| +48 | `lista_sprites` | probable |
| +60 | `distancia_camara` | probable |
| +72 | `cantidad_sprites` | probable |
| +96 | `proyector` | probable |
| +100 | `tabla_virtual_proyector` | probable |

## `ventana_mensaje_historia`

F-0266: tarea que muestra un mensaje en ventana durante la historia (tabla virtual 0x4CFDB4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `ventana` | probable |
| +64 | `ventana_texto` | probable |
| +72 | `indice_mando` | probable |

## `escena_historia_dialogo`

F-0266: escena de historia por estados con dos ventanas (tabla virtual 0x4CFE04). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `ventana` | probable |
| +64 | `menu_opciones` | probable |
| +80 | `textos_opciones` | probable |
| +84 | `indice_texto_ventana` | probable |
| +86 | `opcion_inicial` | probable |

## `escena_fundido_voz_camara`

F-0266: escena que carga un bloque y maneja fundido, voz y camara (tabla virtual 0x4CFEC4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `archivo_paquete` | probable |
| +64 | `memoria_archivo` | probable |
| +72 | `ventanas_dialogo` | probable |
| +76 | `buferes_textura` | probable |
| +80 | `arreglo_texturas` | probable |
| +84 | `vista_3d` | probable |
| +92 | `nodo_menu` | probable |
| +96 | `descriptor_nodo` | probable |
| +100 | `peticion_archivo` | probable |
| +116 | `tabla_virtual_peticion` | probable |
| +144 | `fundido_pantalla` | probable |
| +208 | `sprites_fundido` | probable |
| +216 | `tabla_virtual_miembro` | probable |
| +532 | `tabla_virtual_caja` | probable |
| +544 | `flujo_audio_secundario` | probable |
| +548 | `flujo_voz` | probable |
| +552 | `tiempo_restante` | probable |
| +560 | `cantidad_entradas` | probable |
| +562 | `indice_entrada` | probable |
| +564 | `indice_ventana_activa` | probable |
| +568 | `recursos_cargados` | probable |

## `control_mapa_historia`

F-0266: tarea por estados que lee el mando y crea menu y panel del mapa (tabla virtual 0x4CFF14). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `estado_tarea` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `grupo_cargas` | probable |
| +64 | `panel_mapa` | probable |
| +68 | `menu_sprites` | probable |
| +72 | `ventana_confirmar_salida` | probable |
| +88 | `menu_guardar` | probable |
| +96 | `temporizador_espera` | probable |
| +100 | `indice_escena` | probable |
| +102 | `codigo_salida` | probable |
| +104 | `bandera_salida` | probable |

## `menu_seleccion_sprites`

F-0266: menu de sprites animados que se elige con el mando (tabla virtual 0x4D0024). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `opacidad_ventana` | probable |
| +64 | `animacion_color` | probable |
| +80 | `posicion_x` | probable |
| +84 | `posicion_y` | probable |
| +88 | `posicion_z` | probable |
| +144 | `ventana` | probable |
| +152 | `seleccion_hecha` | probable |
| +153 | `animacion_activa` | probable |

## `panel_mapa_historia`

F-0266: panel del mapa de historia con sprites y colores animados (tabla virtual 0x4D0074). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `ventana_texto` | probable |
| +64 | `progreso_fundido` | probable |
| +80 | `animacion_color` | probable |
| +96 | `posicion_x` | probable |
| +100 | `posicion_y` | probable |
| +104 | `posicion_z` | probable |
| +160 | `panel_visible` | probable |
| +164 | `primer_sprite` | probable |
| +172 | `segundo_sprite` | probable |
| +180 | `grupo_sprites_180` | probable |
| +184 | `arreglo_entradas` | probable |
| +192 | `temporizador_ciclo` | probable |

## `panel_ranuras_historia`

F-0266: panel de ranuras de historia con listas de sprites y texturas (tabla virtual 0x4D00C4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `cuadro_color` | probable |
| +64 | `datos_panel` | probable |
| +68 | `sprites_fijos` | probable |
| +72 | `texturas_fijas` | probable |
| +76 | `arreglo_paneles` | probable |
| +80 | `posicion_base` | probable |
| +112 | `sprites_ranuras` | probable |
| +116 | `texturas_ranuras` | probable |
| +120 | `cantidad_ranuras` | probable |
| +128 | `posicion_origen` | probable |
| +144 | `progreso_cuadro` | probable |
| +148 | `ventana_hija` | probable |
| +152 | `progreso_animacion` | probable |
| +160 | `animacion_color` | probable |
| +176 | `posicion_animada_x` | probable |
| +180 | `posicion_animada_y` | probable |
| +184 | `posicion_animada_z` | probable |
| +240 | `posicion_destino` | probable |
| +256 | `modo_vista` | probable |

## `preparacion_combate`

F-0266: tarea que arma los luchadores y carga archivos del combate (tabla virtual 0x4D0114). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +60 | `paso_escena` | probable |
| +76 | `bufer_datos` | probable |
| +92 | `miembro_incrustado` | probable |

## `escena_historia_fundidos`

F-0266: escena de historia que actualiza tareas y fundidos (tabla virtual 0x4D01D4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +48 | `estado` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `dialogo_mapa` | probable |
| +64 | `cargador_hijo` | probable |
| +68 | `ventana_mensaje` | probable |
| +72 | `entrada_unidad` | probable |

## `modelo_efecto_historia`

F-0266: objeto compuesto usado como elemento de los efectos de historia (tabla virtual 0x4D0370). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +276 | `tabla_virtual` | probable |
| +432 | `tabla_virtual_parte_1` | probable |
| +760 | `tabla_virtual_parte_2` | probable |
| +924 | `tabla_virtual_parte_3` | probable |
| +988 | `tabla_virtual_contenedor` | probable |
| +992 | `base_virtual` | probable |

## `revelado_historia`

F-0266: efecto de historia que revela con marcas de fuego y modelos (tabla virtual 0x4D0594). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +61 | `marcas_activas` | probable |
| +64 | `tiempo_marcas` | probable |
| +68 | `tiempo_marcas_previo` | probable |
| +72 | `indice_marcas` | probable |
| +88 | `recurso_movimiento` | probable |
| +112 | `arreglo_modelos_efecto` | probable |
| +124 | `tiempo_transcurrido` | probable |

## `efecto_historia_tres_sonidos`

F-0266: efecto de historia con modelos y tres sonidos (tabla virtual 0x4D05E4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +61 | `inicio_hecho` | probable |
| +84 | `recurso_movimiento_alterno` | probable |
| +88 | `recurso_movimiento` | probable |
| +112 | `arreglo_modelos_efecto` | probable |
| +120 | `tiempo_transcurrido` | probable |
| +124 | `tiempo_previo` | probable |
| +128 | `segundo_hijo` | probable |
| +208 | `primer_hijo` | probable |

## `efecto_historia_aleatorio`

F-0266: efecto de historia con movimiento y posiciones al azar (tabla virtual 0x4D0634). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +68 | `recurso_movimiento` | probable |
| +96 | `arreglo_modelos_efecto` | probable |
| +108 | `tiempo_transcurrido` | probable |
| +112 | `cuenta_regresiva` | probable |

## `efecto_historia_secuencia`

F-0266: efecto de historia que carga y corre una secuencia de modelos (tabla virtual 0x4D0684). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +61 | `inicio_hecho` | probable |
| +88 | `recurso_movimiento` | probable |
| +112 | `arreglo_modelos_efecto` | probable |
| +120 | `tiempo_transcurrido` | probable |
| +124 | `datos_comprimidos` | probable |
| +128 | `datos_modelo` | probable |
| +144 | `contador_cuadros` | probable |
| +148 | `animacion_color` | probable |
| +168 | `cantidad_modelos` | probable |
| +172 | `arreglo_modelos` | probable |
| +176 | `datos_movimiento` | probable |
| +180 | `arreglo_movimientos` | probable |
| +204 | `luz_ambiente` | probable |
| +208 | `luz_direccional` | probable |
| +212 | `temporizador_fundido` | probable |
| +216 | `bufer_descomprimido_primero` | probable |
| +220 | `bufer_descomprimido_segundo` | probable |
| +224 | `indice_secuencia` | probable |
| +240 | `animacion_color_final` | probable |
| +242 | `paso_color_final` | probable |
| +256 | `posicion_x` | probable |
| +260 | `posicion_y` | probable |
| +264 | `posicion_z` | probable |

## `menu_crea_ventanas`

F-0266: escena de menu que crea ventanas segun el mando (tabla virtual 0x4D0724). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +48 | `estado` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `indice_entrada` | probable |
| +62 | `bandera_abre_mensaje` | probable |
| +64 | `ventana_dialogo` | probable |
| +68 | `cinematica_efectos` | probable |
| +72 | `ventana_mensaje` | probable |
| +76 | `panel_animado` | probable |
| +80 | `panel_fijo` | probable |
| +84 | `tipo_efecto` | probable |
| +96 | `valor_destino` | probable |
| +100 | `valor_animado` | probable |
| +104 | `progreso_transicion` | probable |
| +108 | `factor_panel` | probable |
| +112 | `desplazamiento_sacudida` | probable |
| +116 | `paridad_sacudida` | probable |

## `cinematica_historia_efectos`

F-0266: cinematica de historia que crea y actualiza efectos (tabla virtual 0x4D0774). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +48 | `estado` | probable |
| +56 | `tabla_virtual` | probable |
| +62 | `indice_tabla_datos` | probable |
| +64 | `peticion_archivo_64` | probable |
| +80 | `tabla_virtual_peticion` | probable |
| +84 | `cantidad_efectos` | probable |
| +88 | `arreglo_efectos` | probable |
| +92 | `tabla_efectos` | probable |
| +96 | `indice_efecto` | probable |
| +100 | `arreglo_archivos_efecto` | probable |
| +104 | `capa_camara` | probable |
| +112 | `tabla_indices_textura` | probable |
| +116 | `arreglo_archivos_textura` | probable |
| +120 | `cantidad_texturas` | probable |
| +122 | `indice_textura` | probable |
| +124 | `arreglo_texturas` | probable |
| +132 | `indice_posicion` | probable |
| +136 | `escena_hija` | probable |
| +140 | `bandera_continuar` | probable |

## `menu_con_descripcion`

F-0266: menu con mando que muestra la descripcion de la opcion (tabla virtual 0x4D07C4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `progreso_apertura` | probable |
| +64 | `animacion_color` | probable |
| +66 | `modo_animacion_color` | probable |
| +80 | `posicion_x` | probable |
| +84 | `posicion_y` | probable |
| +88 | `posicion_z` | probable |
| +144 | `lista_opciones` | probable |
| +148 | `textos_opciones` | probable |
| +152 | `ventana_descripcion` | probable |
| +157 | `ventana_visible` | probable |
| +158 | `resultado_menu` | probable |
| +160 | `opcion_confirmada` | probable |
| +164 | `indice_opcion_salir` | probable |
| +166 | `descripcion_pendiente` | probable |
| +168 | `descripcion_actual` | probable |
| +172 | `temporizador_espera` | probable |
| +176 | `costo_elegido` | probable |

## `seleccion_ranuras_historia`

F-0266: escena que construye ranuras de historia y las elige con mando (tabla virtual 0x4D0844). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `opcion_elegida` | probable |
| +64 | `arreglo_texturas` | probable |
| +68 | `arreglo_sprites` | probable |
| +72 | `progreso_ranuras` | probable |
| +76 | `ventanas_visibles` | probable |
| +80 | `ranura_unica` | probable |
| +84 | `arreglo_ranuras` | probable |
| +88 | `capitulo_ranura_1` | probable |
| +90 | `capitulo_ranura_2` | probable |
| +92 | `capitulo_ranura_3` | probable |
| +94 | `capitulo_ranura_4` | probable |
| +96 | `capitulo_ranura_5` | probable |
| +100 | `progreso_animacion` | probable |
| +104 | `ranuras_construidas` | probable |
| +106 | `cantidad_ranuras` | probable |
| +108 | `tarea_hija` | probable |

## `menu_abre_ventana`

F-0266: menu con mando que abre una ventana (tabla virtual 0x4D0B34). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `progreso_fundido` | probable |
| +64 | `animacion_color` | probable |
| +66 | `modo_animacion_color` | probable |
| +80 | `posicion_x` | probable |
| +84 | `posicion_y` | probable |
| +88 | `posicion_z` | probable |
| +144 | `bloque_estado_mapa` | probable |
| +148 | `ventana` | probable |
| +152 | `arreglo_opciones` | probable |
| +156 | `ventana_dialogo` | probable |
| +161 | `ventana_visible` | probable |
| +162 | `cantidad_opciones` | probable |
| +164 | `opcion_elegida` | probable |
| +166 | `opcion_mostrada` | probable |

## `menu_historia_por_pasos`

F-0266: menu de historia por pasos con dialogo y voz (tabla virtual 0x4D0C44). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `arreglo_texturas` | probable |
| +68 | `arreglo_sprites` | probable |
| +76 | `ventana_dialogo` | probable |
| +84 | `conjunto_recursos` | probable |
| +92 | `paso_actual` | probable |
| +112 | `flujo_voz` | probable |

## `menu_guardar_mapa`

F-0266: menu de guardado desde el mapa de historia (tabla virtual 0x4D0CE4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `ventana` | probable |
| +64 | `cuadro_sprite` | probable |
| +68 | `dialogo_confirmacion` | probable |
| +72 | `tarea_tarjeta_memoria` | probable |
| +76 | `textos_opciones` | probable |
| +84 | `opcion_elegida` | probable |
| +86 | `estado_retorno` | probable |
| +88 | `cursor_recordado` | probable |

## `escena_panel_dialogo`

F-0266: escena de panel con dialogo que libera sus objetos al salir (tabla virtual 0x4D0D34). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `ventana_dialogo` | probable |
| +68 | `conjunto_recursos` | probable |

## `camara_de_vista`

F-0266: Camara de vista con miembros incrustados que se destruyen (tabla virtual 0x4B9650). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +240 | `tabla_virtual_miembro` | probable |
| +244 | `miembro_destruible` | probable |
| +272 | `miembro_con_tabla` | probable |

## `tarea_base`

F-0266: Tarea base con destructor, enlace en arbol y arreglo propio (tabla virtual 0x4B96A4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `arreglo_propio` | probable |
| +20 | `tabla_virtual_secundaria` | probable |
| +24 | `enlace_arbol` | probable |
| +36 | `tabla_virtual` | probable |
| +44 | `clase_tarea` | probable |
| +48 | `estado_ejecucion` | probable |
| +56 | `tabla_virtual_terciaria` | probable |
| +208 | `tabla_virtual_cargador` | probable |

## `tarea_en_arbol`

F-0266: Base de tarea enlazada como arbol de padres e hijos (tabla virtual 0x4B96A4, metodos compartidos por 128 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +24 | `tarea_padre` | probable |
| +28 | `hermano_siguiente` | probable |
| +32 | `primer_hijo` | probable |

## `tarea_rig_camara`

F-0266: Tarea que rota una camara y la orienta leyendo el mando (tabla virtual 0x4B9744). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_terciaria` | probable |
| +64 | `camara` | probable |
| +80 | `ojo_x` | probable |
| +84 | `ojo_y` | probable |
| +88 | `ojo_z` | probable |
| +96 | `angulo_rotacion_a` | probable |
| +100 | `tabla_virtual_miembro` | probable |
| +104 | `angulos_prerotacion` | probable |

## `objeto_con_miembro_4b97b0`

F-0266: Objeto con un miembro incrustado que se destruye (tabla virtual 0x4B97B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `puntero_base_virtual` | probable |
| +16 | `tabla_virtual` | probable |
| +20 | `base_virtual_primera` | probable |
| +36 | `tabla_virtual_miembro` | probable |
| +48 | `base_virtual_compartida` | probable |

## `nodo_con_partes_enlazadas`

F-0266: Nodo que se actualiza y recorre partes enlazadas (tabla virtual 0x4B97F8, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +308 | `lista_partes` | probable |

## `tarea_derivada_4b9894`

F-0266: Tarea derivada que solo llama al destructor base (tabla virtual 0x4B9894). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_terciaria` | probable |

## `tarea_derivada_4b98e4`

F-0266: Tarea derivada con destructor vacio previo (tabla virtual 0x4B98E4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_terciaria` | probable |

## `tarea_lectura_de_mandos`

F-0266: Tarea que lee los dos puertos de mando (tabla virtual 0x4B99A4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_terciaria` | probable |
| +60 | `arreglo_mandos` | probable |

## `objeto_base_desmontable`

F-0266: Objeto base que espera a terminar y limpia su estado (tabla virtual 0x4B99F0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `paso_espera` | probable |
| +12 | `cuadro_de_referencia` | probable |
| +16 | `tabla_virtual` | probable |
| +32 | `nodo_incrustado` | probable |
| +176 | `tabla_virtual_secundaria` | probable |
| +224 | `paquete_registro_fijo` | probable |
| +448 | `cantidad_partes` | probable |
| +452 | `partes` | probable |
| +464 | `objeto_mezcla_alfa` | probable |
| +472 | `tabla_virtual_mezcla` | probable |
| +544 | `paquete_registro_gs` | probable |
| +552 | `tabla_virtual_anclaje` | probable |
| +560 | `paquete_prueba_pixel` | probable |
| +568 | `tabla_virtual_profundidad` | probable |

## `ventana_de_texto_4b9a80`

F-0266: Objeto compuesto de ventana de texto y su destructor (tabla virtual 0x4B9A80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +216 | `tabla_virtual_secundaria` | probable |
| +220 | `tabla_virtual_terciaria` | probable |
| +492 | `ancho_texto` | probable |
| +496 | `base_virtual` | probable |
| +512 | `tabla_virtual_miembro` | probable |

## `glifos_dialogo_avance`

F-0266: Grupo de glifos que actualiza cada entrada de texto (tabla virtual 0x4B9A80, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `puntero_base_virtual` | probable |
| +464 | `hay_glifos` | probable |
| +472 | `cantidad_glifos` | probable |
| +480 | `arreglo_glifos` | probable |

## `glifos_dialogo_posicion`

F-0266: Grupo de glifos que coloca y refresca cada caracter (tabla virtual 0x4B9A80, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `puntero_base_virtual` | probable |
| +32 | `posicion` | probable |
| +204 | `color_alfa` | probable |
| +464 | `glifos_creados` | probable |
| +468 | `tabla_caracteres` | probable |
| +472 | `cantidad_glifos` | probable |
| +480 | `arreglo_glifos` | probable |
| +484 | `entradas_glifos` | probable |

## `glifos_dialogo_visibles`

F-0266: Grupo de glifos que aplica valor y visibilidad (tabla virtual 0x4B9AC4, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `puntero_base_virtual` | probable |
| +464 | `hay_glifos` | probable |
| +472 | `cantidad_glifos` | probable |
| +480 | `arreglo_glifos` | probable |
| +484 | `entradas_glifos` | probable |

## `glifos_dialogo_consulta`

F-0266: Grupo de glifos que consulta si todos cumplen (tabla virtual 0x4B9AC4, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `puntero_base_virtual` | probable |
| +464 | `hay_glifos` | probable |
| +472 | `cantidad_glifos` | probable |
| +480 | `arreglo_glifos` | probable |

## `tabla_de_caracteres`

F-0266: Busca caracteres de dialogo por busqueda binaria (tabla virtual 0x4B9B60, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |

## `ventana_dialogo_buferes`

F-0266: Ventana de dialogo que libera sus buferes (tabla virtual 0x4B9BDC). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +508 | `bufer_propio` | probable |
| +608 | `bufer_secundario` | probable |

## `ventana_de_texto_activa`

F-0266: Ventana de texto que se activa y muestra sus glifos (tabla virtual 0x4B9BDC, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `glifos` | probable |
| +772 | `activa` | probable |
| +773 | `visibles_al_desactivar` | probable |

## `ventana_dialogo_sprites`

F-0266: Ventana de dialogo que destruye sprites y texturas (tabla virtual 0x4B9C80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +172 | `u_inicial` | probable |
| +176 | `v_inicial` | probable |
| +180 | `u_final` | probable |
| +184 | `v_final` | probable |
| +216 | `tabla_virtual_secundaria` | probable |
| +220 | `tabla_virtual_terciaria` | probable |
| +356 | `textura` | probable |
| +416 | `tabla_virtual_miembro` | probable |
| +420 | `buffers_textura_externos` | probable |
| +424 | `fase_animacion` | probable |
| +432 | `posicion_x` | probable |
| +436 | `posicion_y` | probable |
| +440 | `posicion_z` | probable |
| +444 | `posicion_w` | probable |
| +448 | `miembro_desmontable` | probable |
| +464 | `tabla_virtual_desmontable` | probable |

## `ventana_de_texto_4b9d30`

F-0266: Ventana de texto con destructor y miembro incrustado (tabla virtual 0x4B9D30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +216 | `tabla_virtual_secundaria` | probable |
| +220 | `tabla_virtual_terciaria` | probable |
| +488 | `miembro_incrustado` | probable |
| +504 | `tabla_virtual_miembro` | probable |

## `gestor_con_lista_tareas`

F-0266: Gestor que actualiza su lista de hijos y quita marcados (tabla virtual 0x4B9E10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `puntero_base_virtual` | probable |
| +8 | `primer_nodo` | probable |
| +16 | `lista_hijos` | probable |
| +24 | `tabla_virtual_lista` | probable |
| +64 | `tabla_virtual` | probable |
| +100 | `tabla_virtual_miembro` | probable |

## `escena_de_cuatro_partes`

F-0266: Dibuja cuatro partes cuando estan cargadas (tabla virtual 0x4B9F30, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +48 | `parte_dibujable` | probable |
| +56 | `tabla_virtual_parte` | probable |
| +180 | `tarea_hija` | probable |
| +184 | `textura` | probable |

## `texto_de_sprites`

F-0266: Texto con sprites que libera arreglos y un hijo (tabla virtual 0x4B9F30, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +160 | `arreglo_liberable_1` | probable |
| +180 | `tarea_hija` | probable |
| +188 | `arreglo_liberable_2` | probable |

## `grupo_de_sprites_dibujo`

F-0266: Grupo de sprites que se dibuja cuando esta cargado (tabla virtual 0x4B9F90). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +32 | `posicion_x` | probable |
| +36 | `posicion_y` | probable |
| +40 | `posicion_z` | probable |
| +48 | `parte_dibujable` | probable |
| +56 | `tabla_virtual_parte` | probable |
| +160 | `grupo_sprites` | probable |
| +240 | `ancho` | probable |
| +244 | `alto` | probable |
| +256 | `color` | probable |

## `grupo_de_sprites`

F-0266: Base de grupo de sprites con color, rect y mezcla (tabla virtual 0x4B9F90, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `mezcla_alfa_gs` | probable |

## `sprite_compuesto`

F-0266: Sprite con varios miembros incrustados (tabla virtual 0x4BA0D0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +32 | `posicion_x` | probable |
| +36 | `posicion_y` | probable |
| +160 | `puntero_textura` | probable |
| +164 | `ancho` | probable |
| +168 | `alto` | probable |
| +172 | `recorte_x` | probable |
| +176 | `recorte_y` | probable |
| +180 | `recorte_ancho` | probable |
| +184 | `recorte_alto` | probable |
| +192 | `color` | probable |
| +204 | `color_alfa` | probable |
| +224 | `tabla_virtual_miembro` | probable |

## `modelo_con_partes`

F-0266: Modelo que reenvia llamadas a sus partes (tabla virtual 0x4BA2A4, metodos compartidos por 27 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +264 | `cantidad_partes` | probable |
| +272 | `arreglo_partes` | probable |

## `instancia_modelo_color`

F-0266: Instancia de modelo con color y su lista base (tabla virtual 0x4BA310). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `puntero_base_virtual` | probable |
| +12 | `tabla_virtual` | probable |
| +16 | `lista_modelos` | probable |
| +32 | `tabla_virtual_miembro` | probable |
| +48 | `modelo` | probable |
| +304 | `tarea_asociada_modelo` | probable |
| +324 | `tabla_virtual_campos` | probable |
| +336 | `nodo_raiz_modelo` | probable |

## `modelo_movimiento_liberable`

F-0266: Modelo que libera su movimiento y sus partes (tabla virtual 0x4BA3D0, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `tarea_carga` | probable |
| +288 | `nodo_modelo` | probable |
| +704 | `reproductor_movimiento` | probable |
| +868 | `lista_nodos` | probable |
| +876 | `escena_enlazada` | probable |

## `modelo_movimiento_por_tipo`

F-0266: Modelo que cambia de movimiento segun un tipo (tabla virtual 0x4BA3D0, metodos compartidos por 10 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `tarea_carga` | probable |
| +288 | `nodo_raiz` | probable |
| +876 | `escena` | probable |

## `modelo_movimiento_al_cargar`

F-0266: Modelo que conecta el movimiento cuando termina de cargar (tabla virtual 0x4BA3D0, metodos compartidos por 12 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `tarea_carga` | probable |
| +288 | `nodo_modelo` | probable |
| +876 | `escena_enlazada` | probable |

## `modelo_movimiento_estado`

F-0266: Modelo que consulta su carga y guarda un vector (tabla virtual 0x4BA3D0, metodos compartidos por 5 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `tarea_carga` | probable |
| +512 | `vector_guardado` | probable |

## `nodo_con_lista_hijos`

F-0266: Base que recorre y borra su lista de hijos (tabla virtual 0x4BA500, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +36 | `lista_hijos` | probable |

## `emisor_de_paquete`

F-0266: Arma y emite un paquete grafico (tabla virtual 0x4BA500, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `datos_paquete` | probable |
| +32 | `objeto_a_llamar` | probable |

## `ventana_texto_con_sprite`

F-0266: Ventana de texto con sprite que libera recursos (tabla virtual 0x4BA550). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +216 | `tabla_virtual_secundaria` | probable |
| +220 | `tabla_virtual_terciaria` | probable |
| +356 | `bandera_liberar` | probable |
| +388 | `puntero_omite_liberacion` | probable |
| +408 | `base_virtual` | probable |
| +424 | `tabla_virtual_miembro` | probable |

## `tarea_derivada_4ba614`

F-0266: Tarea derivada que solo llama al destructor base (tabla virtual 0x4BA614). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_terciaria` | probable |

## `tarea_lector`

F-0266: Tarea lectora que libera tres buferes (tabla virtual 0x4BA694). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_terciaria` | probable |
| +68 | `lector_archivo` | probable |
| +72 | `bufer_destino` | probable |
| +76 | `nodo_peticion` | probable |

## `cargador_de_modelo`

F-0266: Tarea que pide un archivo y carga un modelo (tabla virtual 0x4BA844). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_terciaria` | probable |
| +60 | `datos_pedido` | probable |
| +64 | `peticion_archivo` | probable |
| +80 | `tabla_virtual_peticion` | probable |
| +84 | `carga_completada` | probable |

## `ejecutor_de_dos_llamadas`

F-0266: Llama el metodo 12 de dos miembros (tabla virtual 0x4BA890). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +24 | `tabla_virtual_primero` | probable |
| +28 | `segundo_miembro` | probable |
| +52 | `tabla_virtual_segundo` | probable |
| +56 | `bandera_al_terminar` | probable |

## `sprite_con_cuadros`

F-0266: Sprite que elige cuadro por indice global (tabla virtual 0x4BA960). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +216 | `tabla_virtual_secundaria` | probable |
| +220 | `tabla_virtual_terciaria` | probable |
| +320 | `cuadro_elegido` | probable |
| +356 | `arreglo_texturas` | probable |
| +360 | `arreglo_secundario` | probable |
| +364 | `invertir_indice_textura` | probable |
| +384 | `tabla_virtual_miembro` | probable |

## `contenedor_de_sprites`

F-0266: Contenedor que libera tres objetos de sprite (tabla virtual 0x4BAA00). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `objeto_sprite_segundo` | probable |
| +8 | `objeto_sprite_tercero` | probable |
| +12 | `bandera_cargado` | probable |
| +16 | `tabla_virtual` | probable |

## `objeto_con_gestor`

F-0266: Objeto que destruye un gestor de tareas incrustado (tabla virtual 0x4BAA50). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tabla_virtual` | probable |
| +64 | `gestor_tareas` | probable |

## `objeto_con_menu`

F-0266: Objeto con menu y lista de hijos incrustados (tabla virtual 0x4BAB50). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `menu` | probable |
| +176 | `tabla_virtual_miembro` | probable |

## `escenario_tres_modelos`

F-0266: Base de escenario que crea y actualiza tres modelos (tabla virtual 0x4BAB74, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `cuadro_de_cierre` | probable |
| +32 | `enlace_propio` | probable |
| +204 | `escena_contenedora` | probable |

## `escena_con_matrices`

F-0266: Escena que actualiza matrices y dibuja hijos (tabla virtual 0x4BABD0, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `tabla_virtual` | probable |
| +228 | `activa` | probable |
| +236 | `paquete_alternativo` | probable |
| +320 | `matriz_vista_pantalla` | probable |
| +560 | `lista_hijos` | probable |

## `camara_con_matrices`

F-0266: Camara que arma las matrices de vista y pantalla (tabla virtual 0x4BABD0, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `matriz_proyeccion` | probable |
| +320 | `matriz_combinada` | probable |
| +448 | `matriz_pantalla` | probable |

## `camara_de_television`

F-0266: Camara con marco y soporte que se destruyen juntos (tabla virtual 0x4BAC10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `tabla_virtual` | probable |
| +196 | `tabla_virtual_marco` | probable |
| +784 | `soporte_camara` | probable |

## `particulas_escenario`

F-0266: Nodo de escenario con cuatro partes que oscila con coseno (tabla virtual 0x4BACF0, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `parte_primera` | probable |
| +12 | `parte_segunda` | probable |
| +16 | `parte_tercera` | probable |
| +20 | `parte_cuarta` | probable |

## `escenario_recursos_liberables`

F-0266: Objeto de escenario con varias tablas y buffers que libera (tabla virtual 0x4BAEC0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +176 | `tabla_virtual_secundaria` | probable |
| +208 | `tarea_hija` | probable |
| +212 | `arreglo_tarea_hija` | probable |
| +228 | `tabla_virtual_tercera` | probable |
| +244 | `tabla_virtual_cuarta` | probable |
| +264 | `tabla_virtual_quinta` | probable |
| +268 | `bufer_segundo` | probable |
| +276 | `estado` | probable |
| +288 | `lista_entradas` | probable |
| +292 | `cantidad_entradas` | probable |
| +320 | `modelo_fusionado` | probable |

## `grupo_tres_modelos`

F-0266: Crea tres modelos de escenario y los fusiona con su matriz (tabla virtual 0x4BAEE4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `matriz` | probable |
| +48 | `matriz_fila_2` | probable |
| +64 | `matriz_fila_3` | probable |
| +80 | `matriz_fila_4` | probable |
| +192 | `recurso_modelo` | probable |
| +276 | `estado` | probable |
| +288 | `lista_entradas` | probable |
| +292 | `cantidad_entradas` | probable |
| +304 | `posicion` | probable |
| +320 | `modelo_fusionado` | probable |
| +324 | `bandera_crear_fusionado` | probable |

## `tarea_escenario_tres_hijos`

F-0266: Tarea de escenario que agrupa tres modelos hijos (tabla virtual 0x4BAFA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +176 | `tabla_virtual_secundaria` | probable |

## `objeto_con_arreglo`

F-0266: Objeto que libera un arreglo y pone en cero su contador (tabla virtual 0x4BB010). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +36 | `arreglo_elementos` | probable |
| +40 | `elementos_usados` | probable |

## `caja_ventana_2`

F-0266: Ventana de dialogo que dibuja segun su modo (tabla virtual 0x4BB040, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `datos_ventana` | probable |
| +104 | `metodo_modo_0` | probable |
| +108 | `metodo_modo_1` | probable |
| +112 | `metodo_modo_2` | probable |
| +120 | `metodo_modo_4` | probable |

## `componentes_escena`

F-0266: Arranca los componentes de una escena cuando estan listos (tabla virtual 0x4BB10C, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `argumento_por_defecto` | probable |
| +60 | `argumento_efecto` | probable |
| +100 | `conjunto_efectos` | probable |
| +104 | `tabla_entradas` | probable |
| +124 | `elenco` | probable |
| +130 | `cantidad_entradas` | probable |
| +189 | `bandera_efecto` | probable |
| +190 | `bandera_al_arrancar` | probable |
| +192 | `tabla_virtual` | probable |

## `objeto_con_base_virtual`

F-0266: Destructor con base virtual y arreglo de dos elementos (tabla virtual 0x4BB180). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +168 | `tabla_virtual_secundaria` | probable |
| +172 | `tabla_virtual_tercera` | probable |
| +272 | `arreglo_dos_elementos` | probable |
| +464 | `base_desmontable` | probable |
| +480 | `tabla_base_desmontable` | probable |

## `tarea_modelos_combate`

F-0266: Tarea de los modelos de combate que libera buffers e hijos (tabla virtual 0x4BB270). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `lista_contenedora` | probable |
| +64 | `siguiente_en_lista` | probable |
| +104 | `cargador_archivos` | probable |
| +128 | `hijo_primero` | probable |
| +136 | `hijo_segundo` | probable |
| +140 | `bandera_borrar_hijo` | probable |
| +144 | `cantidad_textos` | probable |
| +148 | `lista_textos` | probable |
| +152 | `arreglo_texturas` | probable |
| +160 | `nodo_interno` | probable |
| +512 | `estado_carga` | probable |
| +516 | `arreglo_modelos` | probable |

## `contenedor_con_hijo`

F-0266: Contenedor de hijos con un primer hijo incrustado (tabla virtual 0x4BB2E8, metodos compartidos por 60 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +332 | `cantidad_hijos` | probable |
| +336 | `recurso_asociado` | probable |
| +340 | `bandera_en_marcha` | probable |
| +384 | `primer_hijo` | probable |
| +1728 | `parametro_primer_hijo` | probable |

## `nodo_escena`

F-0266: Nodo con matriz, hijos y avance por cuadro (tabla virtual 0x4BB2E8, metodos compartidos por 339 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_fila_2` | probable |
| +32 | `matriz_fila_3` | probable |
| +48 | `matriz_fila_4` | probable |
| +140 | `banderas_nodo` | probable |
| +144 | `tabla_virtual_nodo` | probable |
| +184 | `paso_avance` | probable |
| +332 | `cantidad_hijos` | probable |
| +340 | `bandera_en_marcha` | probable |

## `nodo_desenlazable`

F-0266: Libera sus hijos y se quita de la lista que lo contiene (tabla virtual 0x4BB2E8, metodos compartidos por 338 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +160 | `lista_contenedora` | probable |
| +164 | `siguiente_en_lista` | probable |
| +332 | `cantidad_hijos` | probable |
| +336 | `recurso_asociado` | probable |
| +340 | `bandera_en_marcha` | probable |

## `nodo_avanza_hijos`

F-0266: Avanza cada uno de sus hijos con un valor (tabla virtual 0x4BB2E8, metodos compartidos por 330 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +332 | `cantidad_hijos` | probable |

## `contenedor_tabla_hijos`

F-0266: Limpia la tabla de hijos y prepara un hijo incrustado (tabla virtual 0x4BB358, metodos compartidos por 9 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +332 | `cantidad_hijos` | probable |
| +336 | `recurso_asociado` | probable |
| +340 | `bandera_en_marcha` | probable |
| +384 | `primer_hijo` | probable |
| +1872 | `codigo_primer_hijo` | probable |
| +1920 | `codigo_hijo_origen` | probable |

## `objeto_escena_base`

F-0266: Base de objeto de escena con dos partes incrustadas (tabla virtual 0x4BB3B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `parte_primera` | probable |
| +40 | `tabla_parte_primera` | probable |
| +128 | `parte_segunda` | probable |
| +136 | `tabla_parte_segunda` | probable |
| +320 | `tabla_nodo_jerarquia` | probable |
| +512 | `matriz` | probable |

## `destructor_nodo_hijo_a`

F-0266: Nodo con un hijo incrustado que se destruye (tabla virtual 0x4BB870). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_nodo` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `primer_hijo` | probable |

## `destructor_nodo_hijo_b`

F-0266: Nodo con un hijo incrustado que se destruye (tabla virtual 0x4BC440). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_nodo` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `primer_hijo` | probable |

## `destructor_nodo_hijo_c`

F-0266: Nodo con un hijo incrustado que se destruye (tabla virtual 0x4BD080). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_nodo` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `primer_hijo` | probable |

## `dibujo_ventana_dialogo`

F-0266: Corrutina que dibuja la ventana de dialogo (tabla virtual 0x4BD320). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `posicion_x` | probable |
| +8 | `posicion_y` | probable |
| +12 | `posicion_fin_x` | probable |
| +16 | `posicion_fin_y` | probable |
| +20 | `profundidad` | probable |
| +100 | `tabla_virtual` | probable |
| +200 | `paso` | probable |

## `ventana_dialogo_compuesta`

F-0266: Ventana de dialogo con base virtual y subobjetos (tabla virtual 0x4BD40C). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +24 | `tabla_virtual` | probable |
| +28 | `puntero_base_virtual` | probable |
| +232 | `tabla_virtual_secundaria` | probable |
| +236 | `tabla_virtual_tercera` | probable |
| +768 | `tabla_virtual_cuarta` | probable |
| +812 | `tabla_virtual_quinta` | probable |
| +948 | `base_desmontable` | probable |
| +964 | `tabla_base_desmontable` | probable |
| +972 | `subobjeto_base_virtual` | probable |

## `objeto_poseedor_pasos`

F-0266: Ejecuta pasos y destruye el objeto que posee (tabla virtual 0x4BDA34). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual` | probable |
| +36 | `tabla_virtual_secundaria` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +60 | `objeto_poseido` | probable |
| +88 | `clave_primera` | probable |
| +90 | `clave_segunda` | probable |

## `destructor_nodo_compuesto`

F-0266: Destruye un nodo con varios subobjetos (tabla virtual 0x4BDA70). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_nodo` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +352 | `primer_subobjeto` | probable |
| +368 | `tabla_virtual_subobjeto` | probable |
| +392 | `tabla_virtual_sub_secundaria` | probable |
| +488 | `tabla_virtual_tercera` | probable |
| +672 | `tabla_virtual_cuarta` | probable |

## `contenedor_un_hijo`

F-0266: Contenedor que inicia y agrega un hijo (tabla virtual 0x4BDAF8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `primer_hijo` | probable |
| +1668 | `bandera_primer_hijo` | probable |

## `escena_hijo_vectores`

F-0266: Fija los vectores de su hijo incrustado (tabla virtual 0x4BDB68). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `primer_hijo` | probable |
| +400 | `tabla_primer_hijo` | probable |

## `dos_hijos_giro_azar`

F-0266: Dos hijos con rotacion aleatoria (tabla virtual 0x4BDC48). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `primer_hijo` | probable |
| +400 | `tabla_primer_hijo` | probable |
| +1760 | `matriz_primer_hijo` | probable |
| +1776 | `matriz_primer_hijo_fila_2` | probable |
| +1792 | `matriz_primer_hijo_fila_3` | probable |
| +1808 | `matriz_primer_hijo_fila_4` | probable |
| +1872 | `codigo_primer_hijo` | probable |
| +1920 | `segundo_hijo` | probable |
| +3296 | `matriz_segundo_hijo` | probable |
| +3312 | `matriz_segundo_hijo_fila_2` | probable |
| +3328 | `matriz_segundo_hijo_fila_3` | probable |
| +3344 | `matriz_segundo_hijo_fila_4` | probable |
| +3408 | `codigo_segundo_hijo` | probable |

## `dos_hijos_con_banderas`

F-0266: Inicia dos hijos y marca sus banderas (tabla virtual 0x4BDD28). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `primer_hijo` | probable |
| +400 | `tabla_primer_hijo` | probable |
| +1668 | `bandera_primer_hijo` | probable |
| +1872 | `codigo_primer_hijo` | probable |
| +1920 | `segundo_hijo` | probable |
| +3204 | `bandera_segundo_hijo` | probable |
| +3408 | `codigo_segundo_hijo` | probable |

## `hijo_con_modo_render`

F-0266: Un hijo con modo de dibujo configurado (tabla virtual 0x4BDD98). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `primer_hijo` | probable |
| +512 | `modo_render_primer_hijo` | probable |
| +1668 | `bandera_primer_hijo` | probable |

## `emisor_alfa_a`

F-0266: Objeto con elementos, mezcla alfa y parametros de dibujo (tabla virtual 0x4BDE08). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `arreglo_elementos` | probable |
| +384 | `mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `emisor_alfa_b`

F-0266: Objeto con elementos, mezcla alfa y parametros de dibujo (tabla virtual 0x4BDE78). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `arreglo_elementos` | probable |
| +384 | `mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `emisor_alfa_c`

F-0266: Objeto con elementos, mezcla alfa y parametros de dibujo (tabla virtual 0x4BDEE8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `arreglo_elementos` | probable |
| +384 | `mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `emisor_alfa_d`

F-0266: Objeto con elementos, mezcla alfa y parametros de dibujo (tabla virtual 0x4BE038). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_nodo` | probable |
| +172 | `tabla_virtual` | probable |
| +352 | `arreglo_elementos` | probable |
| +384 | `mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `emisor_alfa_e`

F-0266: Emisor con elementos, mezcla alfa y parametros de dibujo (tabla virtual 0x4BE0A8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `arreglo_elementos` | probable |
| +384 | `mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `dos_hijos_codigo`

F-0266: Contenedor de dos hijos incrustados (tabla virtual 0x4BE2D8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `primer_hijo` | probable |
| +1728 | `segundo_hijo` | probable |
| +3216 | `codigo_segundo_hijo` | probable |

## `emisor_alfa_cien`

F-0266: Cien elementos con mezcla alfa y parametros de dibujo (tabla virtual 0x4BE3B8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `arreglo_elementos` | probable |
| +384 | `mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `dos_hijos_iniciados`

F-0266: Inicia dos hijos con sus codigos (tabla virtual 0x4BE428). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `primer_hijo` | probable |
| +1872 | `codigo_primer_hijo` | probable |
| +1920 | `segundo_hijo` | probable |
| +1936 | `tabla_segundo_hijo` | probable |
| +3408 | `codigo_segundo_hijo` | probable |

## `destructor_arreglo_cinco`

F-0266: Destruye un nodo con un arreglo de cinco subobjetos (tabla virtual 0x4BE5D0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_nodo` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +6144 | `quinto_subobjeto` | probable |

## `modelo_dos_piezas`

F-0266: Conjunto escalado de dos piezas de modelo (tabla virtual 0x4BE738). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `primer_hijo` | probable |
| +400 | `tabla_primer_hijo` | probable |
| +1728 | `segundo_hijo` | probable |
| +1744 | `tabla_segundo_hijo` | probable |

## `creador_hijo_704`

F-0266: Crea y borra un hijo de 704 bytes (tabla virtual 0x4BE888). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `hijo_creado` | probable |

## `generador_emisor_60`

F-0266: Genera un emisor con tiempo cercano a 60 (tabla virtual 0x4BE8F8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `emisor` | probable |

## `generador_emisor_90`

F-0266: Genera un emisor con tiempo cercano a 90 (tabla virtual 0x4BE968). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `emisor` | probable |

## `cuatro_sprites_a`

F-0266: Contenedor de cuatro hijos de sprites temporizados (tabla virtual 0x4BED58). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `primer_hijo` | probable |
| +1008 | `segundo_hijo` | probable |
| +1664 | `tercer_hijo` | probable |
| +2256 | `cuarto_hijo` | probable |

## `cuatro_sprites_b`

F-0266: Contenedor de cuatro hijos de sprites temporizados (tabla virtual 0x4BEDC8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `primer_hijo` | probable |
| +1008 | `segundo_hijo` | probable |
| +1664 | `tercer_hijo` | probable |
| +2256 | `cuarto_hijo` | probable |

## `tres_sprites`

F-0266: Contenedor de tres hijos de sprites (tabla virtual 0x4BEE38). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `primer_hijo` | probable |
| +1008 | `segundo_hijo` | probable |
| +1600 | `tercer_hijo` | probable |

## `bufer_sprites_derivado`

F-0266: Destructor por niveles de buffers de sprites (tabla virtual 0x4BEEE0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `tabla_virtual_secundaria` | probable |
| +172 | `bufer_vertices` | probable |
| +176 | `bufer_elementos` | probable |
| +180 | `tabla_virtual_bufer` | probable |
| +188 | `bufer_colores` | probable |
| +196 | `bufer_pares_secundario` | probable |
| +200 | `cantidad_segmentos` | probable |
| +204 | `bufer_nivel_tres` | probable |

## `sprite_con_bufer`

F-0266: Objeto que incrusta un bufer de sprites (tabla virtual 0x4BEF30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `tabla_virtual_secundaria` | probable |
| +160 | `bufer_sprites` | probable |
| +172 | `bufer_vertices` | probable |
| +176 | `bufer_elementos` | probable |
| +180 | `tabla_virtual_bufer` | probable |

## `sprite_base_bufer_doble`

F-0266: Base que alterna y envia bufers de sprites (tabla virtual 0x4BEFB8, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `indice_bufer` | probable |
| +8 | `vertices_por_bufer` | probable |
| +12 | `bufer_vertices` | probable |

## `sprite_rectangulo`

F-0266: Base de sprite con medio tamano, uvs y colores (tabla virtual 0x4BEFB8, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +224 | `semiancho` | probable |
| +228 | `semialto` | probable |

## `sprite_bufer_y_bloque`

F-0266: Sprite con bufer incrustado y un bloque propio (tabla virtual 0x4BF0D0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `tabla_virtual_secundaria` | probable |
| +160 | `bufer_sprites` | probable |
| +172 | `bufer_vertices` | probable |
| +176 | `bufer_elementos` | probable |
| +180 | `tabla_virtual_bufer` | probable |
| +188 | `bloque_propio` | probable |

## `sprite_abanico_radial`

F-0266: Sprite de segmentos que arma cuadrilateros radiales (tabla virtual 0x4BF108). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +212 | `cantidad_segmentos` | probable |
| +224 | `centro` | probable |
| +228 | `centro_y` | probable |
| +232 | `centro_z` | probable |
| +240 | `radio_x` | probable |
| +244 | `radio_y` | probable |

## `objeto_cinco_bloques`

F-0266: Destructor que libera varios bloques propios (tabla virtual 0x4BF380). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `vertices_por_bufer` | probable |
| +12 | `bufer_vertices` | probable |
| +16 | `bufer_elementos` | probable |
| +20 | `tabla_virtual` | probable |
| +28 | `bufer_colores` | probable |
| +32 | `cantidad_vertices` | probable |
| +36 | `bufer_pares_secundario` | probable |

## `objeto_tres_bloques`

F-0266: Destructor de bufer con un bloque propio extra (tabla virtual 0x4BF390). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `vertices_por_bufer` | probable |
| +12 | `bufer_vertices` | probable |
| +16 | `bufer_elementos` | probable |
| +20 | `tabla_virtual` | probable |
| +24 | `colores_por_bufer` | probable |
| +28 | `bufer_colores` | probable |

## `bufer_sprites_doble`

F-0266: Bufer doble de sprites que se envia al destino (tabla virtual 0x4BF3A0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `indice_bufer` | probable |
| +8 | `vertices_por_bufer` | probable |
| +12 | `bufer_vertices` | probable |
| +16 | `bufer_elementos` | probable |
| +20 | `tabla_virtual` | probable |

## `escena_componentes`

F-0266: Contenedor de modelos, efectos y ranuras de escena (tabla virtual 0x4BF3B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual_peticion` | probable |
| +88 | `contenedor_entradas` | probable |
| +100 | `conjunto_efectos` | probable |
| +112 | `modelo_primero` | probable |
| +116 | `modelo_segundo` | probable |
| +120 | `modelo_tercero` | probable |
| +124 | `lista_ranuras` | probable |
| +187 | `modelos_activos` | probable |
| +189 | `efectos_activos` | probable |
| +192 | `tabla_virtual` | probable |

## `escena_con_movimiento`

F-0266: Crea datos de movimiento y los aplica (tabla virtual 0x4BF410). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `datos_movimiento` | probable |
| +16 | `tabla_virtual` | probable |
| +20 | `modelo` | probable |

## `creador_modelo_instancia`

F-0266: Crea un miembro de modelo (tabla virtual 0x4BF450). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `modelo` | probable |

## `creador_modelo_con_fundido`

F-0266: Crea un miembro y su sprite de fundido (tabla virtual 0x4BF4B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `modelo` | probable |

## `lista_enlazada_escena`

F-0266: Destructor de una lista enlazada de escena (tabla virtual 0x4BF640). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +20 | `primer_nodo` | probable |

## `imagen_escena`

F-0266: Imagen de escena que actualiza cuadrilatero y fondo (tabla virtual 0x4BF660). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `posicion_x` | probable |
| +36 | `posicion_y` | probable |
| +172 | `angulo_giro` | probable |
| +200 | `profundidad` | probable |
| +204 | `ancho` | probable |
| +208 | `alto` | probable |
| +260 | `color_r` | probable |
| +264 | `color_g` | probable |
| +268 | `color_b` | probable |
| +272 | `color_a` | probable |
| +300 | `tabla_virtual_base` | probable |

## `archivo_textura_hud`

F-0266: Pide, descomprime y carga una textura del hud (tabla virtual 0x4BF6C0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `datos_archivo` | probable |
| +16 | `tabla_virtual` | probable |
| +34 | `media_palabra_secundaria` | probable |
| +36 | `objeto_hijo` | probable |

## `tarea_arreglo_hud`

F-0266: Tarea con varias tablas y un arreglo propio (tabla virtual 0x4BF724). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +72 | `tabla_virtual_cuarta` | probable |
| +76 | `arreglo_sprites` | probable |

## `tarea_secuencia_voces`

F-0266: Tarea del hud que avanza una secuencia de voces (tabla virtual 0x4BF784). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +72 | `tabla_virtual_cuarta` | probable |
| +80 | `lista_voces` | probable |
| +84 | `archivos_voces` | probable |
| +88 | `nodo_mensaje` | probable |
| +92 | `entradas_mensaje` | probable |
| +104 | `flujo_voz` | probable |
| +108 | `reloj_voz` | probable |

## `banco_sonido`

F-0266: Banco de sonido que se libera al destruirse (tabla virtual 0x4BF930). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `ranura_sonido` | probable |
| +8 | `datos_banco` | probable |
| +12 | `peticion_archivo` | probable |
| +22 | `voz_base` | probable |
| +24 | `indice_voz` | probable |
| +26 | `cantidad_voces` | probable |
| +28 | `ultimo_cuadro` | probable |
| +30 | `contador_sonidos_cuadro` | probable |
| +64 | `mascara_voces` | probable |
| +65 | `omitir_liberacion` | probable |
| +68 | `tabla_virtual` | probable |

## `tabla_archivos_escena`

F-0266: Contenedor de la tabla de archivos de escena (tabla virtual 0x4BF970). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +44 | `tabla_virtual` | probable |

## `combate_miembros_archivo`

F-0266: Libera miembros y archivos del combate (tabla virtual 0x4BF990). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual_secundaria` | probable |
| +192 | `tabla_virtual` | probable |
| +337 | `bandera_limpiada_al_liberar` | probable |

## `combate_base`

F-0266: Base del combate que carga y libera sus partes (tabla virtual 0x4BF990, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `camara` | probable |
| +224 | `contenedor_partes` | probable |

## `emisor_particulas_doble`

F-0266: Emite particulas al azar con dos arreglos (tabla virtual 0x4BFA48). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `particulas_primarias` | probable |
| +1072 | `particulas_secundarias` | probable |

## `efecto_base_dos_tablas`

F-0266: Destructor de objeto con dos tablas virtuales (tabla virtual 0x4BFAA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `rafaga_color_azar`

F-0266: Emite una rafaga de particulas de color al azar (tabla virtual 0x4BFAB8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `particulas_primarias` | probable |
| +1072 | `particulas_secundarias` | probable |

## `efecto_particulas_destructor`

F-0266: Destructor de efecto con dos arreglos de particulas (tabla virtual 0x4BFB10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +352 | `particulas_primarias` | probable |
| +1072 | `particulas_secundarias` | probable |

## `tarea_con_hijo`

F-0266: Tarea con varias tablas, un bloque y un hijo (tabla virtual 0x4BFCB4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_tercera` | probable |
| +72 | `tabla_virtual_cuarta` | probable |
| +120 | `objeto_hijo` | probable |

## `sprite_destructor_simple`

F-0266: Destructor de sprite con dos tablas (tabla virtual 0x4BFE30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `tabla_virtual_secundaria` | probable |
| +180 | `tabla_virtual_bufer` | probable |

## `sprite_cuatro_esquinas`

F-0266: Sprite con color y esquinas reiniciables (tabla virtual 0x4BFE68). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +208 | `centro` | probable |
| +224 | `semiancho` | probable |
| +228 | `semialto` | probable |

## `sprite_con_arreglo`

F-0266: Sprite con bufer y un arreglo contado (tabla virtual 0x4BFEA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `tabla_virtual_secundaria` | probable |
| +160 | `bufer_sprites` | probable |
| +180 | `tabla_virtual_bufer` | probable |
| +204 | `arreglo_elementos` | probable |
| +224 | `cantidad_elementos` | probable |

## `efecto_dos_hijos`

F-0266: Efecto que libera dos hijos enlazados (tabla virtual 0x4BFF80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +344 | `nodo_hijos` | probable |
| +640 | `vector_inicial_x` | probable |
| +644 | `vector_inicial_y` | probable |
| +648 | `vector_inicial_z` | probable |
| +672 | `hijo_primario` | probable |
| +688 | `hijo_secundario` | probable |

## `objeto_recurso_liberable`

F-0266: Base que libera recursos tras cargar (tabla virtual 0x4BFF80, metodos compartidos por 22 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `cuadro_de_referencia` | probable |
| +176 | `modelo` | probable |
| +336 | `contexto_escena` | probable |
| +340 | `nodo_padre` | probable |

## `objeto_recurso_asignable`

F-0266: Base que guarda un recurso y su dato asociado (tabla virtual 0x4BFFB8, metodos compartidos por 22 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +348 | `recurso_asignado` | probable |
| +384 | `dato_recurso_cacheado` | probable |

## `efecto_escala_azar`

F-0266: Efecto que crece una matriz de escala al azar (tabla virtual 0x4BFFB8, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +512 | `matriz_escala` | probable |
| +640 | `tiempo` | probable |
| +644 | `tiempo_limite` | probable |
| +648 | `escala_base` | probable |

## `objeto_pide_recurso`

F-0266: Base que pide un recurso y reenvia llamadas (tabla virtual 0x4BFFE0, metodos compartidos por 22 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `nodo_escena` | probable |
| +336 | `contexto_escena` | probable |
| +340 | `nodo_padre` | probable |
| +344 | `nodo_hijos` | probable |

## `efecto_estela_matriz`

F-0266: Reconstruye una estela y actualiza matrices (tabla virtual 0x4C0140). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +240 | `matriz_origen` | probable |
| +256 | `matriz_origen_fila_1` | probable |
| +272 | `matriz_origen_fila_2` | probable |
| +288 | `matriz_origen_fila_3` | probable |
| +580 | `estela` | probable |

## `efecto_libera_modelo`

F-0266: Efecto que libera un modelo y un hijo (tabla virtual 0x4C0190). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +344 | `nodo_hijos` | probable |
| +640 | `modelo_hijo` | probable |
| +648 | `objeto_hijo` | probable |

## `efecto_escala_limitada`

F-0266: Efecto que crece una escala con tope (tabla virtual 0x4C01C8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +512 | `matriz_escala` | probable |
| +644 | `tiempo_crecimiento` | probable |

## `objeto_recurso_cacheado`

F-0266: Base que guarda un recurso en otro hueco (tabla virtual 0x4C0278, metodos compartidos por 21 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +604 | `recurso_asignado` | probable |
| +640 | `dato_recurso_cacheado` | probable |

## `objeto_escena_partes`

F-0266: Base de escena que actualiza partes y lista (tabla virtual 0x4C02A0, metodos compartidos por 18 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `bloque_gs_inicial` | probable |
| +128 | `bloque_gs_corto` | probable |
| +176 | `modelo` | probable |
| +320 | `tabla_virtual_modelo` | probable |
| +484 | `lista_nodos` | probable |
| +604 | `textura` | probable |

## `objeto_pide_recurso_parte`

F-0266: Base que pide un recurso para su parte (tabla virtual 0x4C02A0, metodos compartidos por 21 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `modelo` | probable |
| +592 | `listas_dibujo` | probable |
| +596 | `escena` | probable |

## `particulas_azar_fijas`

F-0266: Actualiza particulas de sprite al azar (tabla virtual 0x4C0428). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +672 | `arreglo_particulas` | probable |
| +676 | `bufer_sprites` | probable |
| +680 | `cantidad_particulas` | probable |
| +682 | `contador_particulas` | probable |
| +684 | `activo` | probable |

## `particulas_base`

F-0266: Base que actualiza particulas de 80 bytes (tabla virtual 0x4C0428, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `arreglo_particulas` | probable |
| +676 | `bufer_sprites` | probable |
| +680 | `cantidad_particulas` | probable |

## `particulas_azar_deriva`

F-0266: Actualiza particulas de sprite con deriva al azar (tabla virtual 0x4C05E8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `arreglo_particulas` | probable |
| +676 | `bufer_sprites` | probable |
| +680 | `cantidad_particulas` | probable |
| +682 | `contador_particulas` | probable |
| +684 | `activo` | probable |

## `objeto_modelo_en_carga`

F-0266: Base que espera la carga y engancha animacion (tabla virtual 0x4C0640, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `cuadro_carga` | probable |
| +176 | `modelo` | probable |
| +324 | `listas_dibujo` | probable |

## `efecto_orientado_temporizado`

F-0266: Orienta vectores de un objeto hasta agotar tiempo (tabla virtual 0x4C0678). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +180 | `objeto_origen` | probable |
| +416 | `posicion_anterior` | probable |
| +420 | `posicion_anterior_y` | probable |
| +424 | `posicion_anterior_z` | probable |

## `objeto_con_datos_enlazados`

F-0266: Base que enlaza datos a modelo y movimiento (tabla virtual 0x4C0678, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `modelo` | probable |
| +192 | `movimiento` | probable |

## `objeto_compone_matrices`

F-0266: Base que compone matrices y vacia hijos (tabla virtual 0x4C06E0, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +180 | `nodo_destino` | probable |
| +352 | `matriz_local` | probable |

## `objeto_modelo_con_movimiento`

F-0266: Base que carga y reproduce un movimiento (tabla virtual 0x4C06E0, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `modelo` | probable |
| +324 | `listas_dibujo` | probable |

## `efecto_estela_seguimiento`

F-0266: Estela que sigue un objeto y se reinicia (tabla virtual 0x4C07D8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +576 | `objeto_seguido` | probable |
| +580 | `estela` | probable |
| +584 | `tiempo` | probable |

## `efecto_estela_matrices`

F-0266: Fija matrices y agrega puntos a la estela (tabla virtual 0x4C0800). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +240 | `matriz_origen` | probable |
| +256 | `matriz_origen_fila_1` | probable |
| +272 | `matriz_origen_fila_2` | probable |
| +288 | `matriz_origen_fila_3` | probable |
| +576 | `objeto_seguido` | probable |
| +580 | `estela` | probable |

## `efecto_libera_dos_modelos`

F-0266: Efecto que libera dos modelos hijos (tabla virtual 0x4C0850). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +344 | `nodo_padre` | probable |
| +512 | `matriz` | probable |
| +576 | `modelo_hijo` | probable |
| +580 | `modelo_hijo_secundario` | probable |

## `efecto_movimiento_circular`

F-0266: Avanza pasos de un movimiento circular (tabla virtual 0x4C0888). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +576 | `estela` | probable |
| +580 | `objeto_hijo` | probable |
| +584 | `tiempo` | probable |
| +590 | `contador_pasos` | probable |

## `efecto_cinta_y_cuadro`

F-0266: Copia matrices a una cinta y un sprite orientado (tabla virtual 0x4C08B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +240 | `matriz_origen` | probable |
| +256 | `matriz_origen_fila_1` | probable |
| +272 | `matriz_origen_fila_2` | probable |
| +288 | `matriz_origen_fila_3` | probable |
| +576 | `estela` | probable |
| +580 | `sprite_orientado` | probable |

## `arreglo_particulas_base`

F-0266: base de arreglo de particulas que se oculta y arranca (tabla virtual 0x4C0A58, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `arreglo_particulas` | probable |
| +676 | `bufer_sprites` | probable |
| +696 | `cantidad_particulas` | probable |

## `efecto_20_partes`

F-0266: efecto con arreglo de 20 partes que se liberan (tabla virtual 0x4C0B40). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |
| +344 | `lista_hijos` | probable |
| +640 | `arreglo_partes` | probable |

## `efecto_20_partes_desfasadas`

F-0266: efecto de 20 partes con relojes escalonados y desvanecido (tabla virtual 0x4C0B78). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +640 | `arreglo_partes` | probable |
| +724 | `factor_desvanecido` | probable |

## `dibujo_proyectado_base`

F-0266: base de dibujo texturizado con matriz proyectada (tabla virtual 0x4C0BA0, metodos compartidos por 8 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `bloque_gs_inicial` | probable |
| +128 | `bloque_gs_corto` | probable |
| +240 | `matriz_objeto` | probable |
| +344 | `nodo_hijos` | probable |
| +448 | `matriz_proyectada` | probable |

## `parte_reinicio_1312`

F-0266: parte que reinicia sus campos hasta el desplazamiento 1312 (tabla virtual 0x4C0BF0, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1284 | `animacion_en_bucle` | probable |
| +1285 | `ejecutar_metodo_hijos` | probable |
| +1296 | `vector_inicial_unos` | probable |

## `parte_con_bandera_hijo`

F-0266: base que expone un byte y lo pasa a un hijo (tabla virtual 0x4C0BF0, metodos compartidos por 7 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `bandera_propagada` | probable |
| +448 | `objeto_hijo` | probable |

## `sprite_estado_gs`

F-0266: sprite que arma bloques de estado de dibujo (tabla virtual 0x4C0C28). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `bloque_gs_inicial` | probable |
| +128 | `bloque_gs_pruebas` | probable |
| +192 | `modelo` | probable |

## `parte_animada_con_retardo`

F-0266: base de parte que espera un retardo y avanza animacion (tabla virtual 0x4C0C28, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +192 | `partes_modelo` | probable |
| +1184 | `interpolador_vector` | probable |
| +1272 | `valor_partes_modelo` | probable |
| +1280 | `reloj_retardo` | probable |
| +1284 | `animacion_en_bucle` | probable |

## `parte_con_recurso`

F-0266: base de parte que pide un recurso y se muestra con retardo (tabla virtual 0x4C0CF0, metodos compartidos por 7 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +192 | `partes_modelo` | probable |
| +480 | `objeto_escena` | probable |
| +1264 | `bloque_recurso` | probable |
| +1268 | `escena_3d` | probable |
| +1276 | `retardo` | probable |
| +1280 | `reloj_retardo` | probable |

## `objeto_escena_reinicia_matriz`

F-0266: base que reinicia la matriz y marca el nodo sucio (tabla virtual 0x4C0CF0, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +480 | `matriz_local` | probable |

## `efecto_dos_arreglos`

F-0266: efecto que libera dos arreglos de partes (tabla virtual 0x4C0D50). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +344 | `nodo_hijo` | probable |
| +592 | `arreglo_partes_primero` | probable |
| +596 | `arreglo_partes_segundo` | probable |
| +608 | `cantidad_partes` | probable |

## `efecto_cintas`

F-0266: objeto que construye tiras de cinta con matrices (tabla virtual 0x4C0DB0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +240 | `matriz_objeto` | probable |
| +596 | `arreglo_cintas` | probable |
| +608 | `cantidad_cintas` | probable |

## `particulas_con_modelo_600`

F-0266: base que libera modelo y arreglos de particulas (tabla virtual 0x4C0E90, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +600 | `nodo_padre` | probable |
| +672 | `cantidad_particulas` | probable |
| +676 | `arreglo_particulas` | probable |
| +680 | `arreglo_sprites` | probable |

## `efecto_sprites_desvanecidos`

F-0266: buffer de sprites cuyas entradas se desvanecen (tabla virtual 0x4C0EC8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_parte_1` | probable |
| +136 | `tabla_virtual_parte_2` | probable |
| +320 | `tabla_virtual_parte_3` | probable |
| +596 | `usa_posicion_origen` | probable |
| +672 | `cantidad_particulas` | probable |
| +676 | `arreglo_particulas` | probable |
| +680 | `bufer_sprites` | probable |
| +736 | `posicion_origen` | probable |

## `efecto_tres_partes`

F-0266: efecto que libera tres partes y un hijo (tabla virtual 0x4C0F20). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +344 | `nodo_hijos` | probable |
| +640 | `arreglo_partes` | probable |
| +648 | `objeto_hijo` | probable |

## `efecto_crece_y_rota`

F-0266: efecto que crece, rota y escala su matriz (tabla virtual 0x4C0F58). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +512 | `matriz` | probable |
| +644 | `tiempo` | probable |

## `efecto_cuadros_al_azar`

F-0266: efecto que elige un cuadro al azar y lo anima (tabla virtual 0x4C1008). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +576 | `tiempo` | probable |
| +624 | `cuadro_actual` | probable |

## `efecto_cuadros_animados`

F-0266: efecto que anima cuadros desde un reloj (tabla virtual 0x4C1168). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +640 | `tiempo` | probable |
| +688 | `cuadro_actual` | probable |

## `efecto_desvanece_con_hijo`

F-0266: efecto con hijo que se desvanece en la segunda mitad (tabla virtual 0x4C1218). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +576 | `duracion` | probable |
| +580 | `tiempo` | probable |
| +584 | `objeto_hijo` | probable |
| +592 | `color_rojo` | probable |
| +596 | `color_verde` | probable |
| +600 | `color_azul` | probable |
| +604 | `color_alfa` | probable |

## `dibujo_pantalla_por_camara`

F-0266: compone la matriz de pantalla del objeto y lo dibuja (tabla virtual 0x4C13A0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `bloque_gs_inicial` | probable |
| +128 | `bloque_gs_corto` | probable |
| +240 | `matriz_objeto` | probable |
| +344 | `nodo_hijos` | probable |
| +448 | `matriz_proyectada` | probable |
| +512 | `matriz_fuente_primera` | probable |
| +576 | `matriz_fuente_segunda` | probable |

## `efecto_crece_y_desvanece`

F-0266: efecto que crece y se desvanece con reloj (tabla virtual 0x4C1778). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +512 | `matriz` | probable |
| +640 | `duracion` | probable |
| +644 | `tiempo` | probable |
| +648 | `escala_maxima` | probable |

## `efecto_giro_al_azar`

F-0266: efecto de angulo al azar que crece, rota y se apaga (tabla virtual 0x4C1828). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +512 | `matriz` | probable |
| +640 | `duracion` | probable |
| +644 | `tiempo` | probable |
| +648 | `angulo` | probable |

## `particulas_con_modelo_684`

F-0266: libera modelo y arreglos de particulas (tabla virtual 0x4C18B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `bloque_gs_inicial` | probable |
| +40 | `tabla_virtual_parte_1` | probable |
| +128 | `bloque_gs_corto` | probable |
| +136 | `tabla_virtual_parte_2` | probable |
| +320 | `tabla_virtual_parte_3` | probable |
| +600 | `nodo_padre` | probable |
| +672 | `arreglo_particulas` | probable |
| +676 | `grupo_sprites` | probable |
| +684 | `cantidad_particulas` | probable |

## `particulas_grises`

F-0266: arreglo de particulas grises que avisa al terminar (tabla virtual 0x4C18E8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `arreglo_particulas` | probable |
| +676 | `grupo_sprites` | probable |
| +684 | `cantidad_particulas` | probable |
| +688 | `mantener_activo` | probable |

## `combatiente_base`

F-0266: base de combatiente que revisa si sus hijos estan listos (tabla virtual 0x4C1950, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +3328 | `objeto_hijo` | probable |

## `combatiente_con_tabla`

F-0266: combatiente que carga una tabla segun el personaje (tabla virtual 0x4C19B8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +886 | `id_personaje` | probable |
| +1808 | `particulas_aura` | probable |
| +3328 | `objeto_hijo` | probable |

## `destructor_de_tablas`

F-0266: objeto compuesto que destruye sus tablas (tabla virtual 0x4C1A30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_desmontable` | probable |
| +276 | `tabla_virtual` | probable |
| +432 | `tabla_virtual_secundaria` | probable |
| +760 | `tabla_virtual_terciaria` | probable |
| +880 | `puntero_base_virtual` | probable |

## `objeto_destructible_168`

F-0266: objeto con destructor y tabla virtual en 168 (tabla virtual 0x4C1B70). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +168 | `tabla_virtual` | probable |

## `cadena_de_modelo`

F-0266: base de simulacion de cadena de nodos del modelo (tabla virtual 0x4C1B70, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo` | probable |
| +168 | `tabla_virtual` | probable |

## `par_de_efectos`

F-0266: dos efectos con vibracion aleatoria (tabla virtual 0x4C1BE0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `cantidad_elementos` | probable |
| +4 | `duenio` | probable |
| +16 | `vibracion_x` | probable |
| +20 | `vibracion_y` | probable |
| +48 | `efecto_primero` | probable |
| +80 | `tabla_efecto_primero` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_efecto_segundo` | probable |
| +160 | `arreglo_elementos` | probable |
| +168 | `tabla_virtual` | probable |

## `colision_por_distancia`

F-0266: objeto que prueba colision de esferas por distancia (tabla virtual 0x4C1CC0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_primera` | probable |
| +64 | `posicion` | probable |
| +80 | `matriz_segunda` | probable |
| +144 | `radio` | probable |
| +336 | `tabla_virtual` | probable |
| +352 | `bandera_ataque_activo` | probable |
| +368 | `estado_ataque` | probable |
| +464 | `vector_reiniciado` | probable |
| +512 | `extremo_segmento` | probable |
| +528 | `punto_resultado` | probable |

## `par_manejadores_efecto`

F-0266: objeto que libera un par de manejadores de efecto (tabla virtual 0x4C1D10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `efecto_primero` | probable |
| +112 | `efecto_segundo` | probable |
| +160 | `arreglo_elementos` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `manija_efecto` | probable |
| +184 | `manija_efecto_2` | probable |

## `efecto_dos_grupos_de_4`

F-0266: efecto que crea y libera dos grupos de cuatro partes (tabla virtual 0x4C1D80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `combatiente` | probable |
| +164 | `datos_origen` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `grupo_partes_primero` | probable |
| +2992 | `grupo_partes_segundo` | probable |
| +5884 | `ranura_efecto` | probable |
| +5892 | `grupo_ranuras` | probable |
| +5896 | `arreglo_manijas` | probable |
| +5960 | `fin_ranuras_objetos` | probable |

## `efecto_doble_con_modelo_a`

F-0266: destructor de dos efectos y bloque de modelo (tabla virtual 0x4C2020). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `combatiente` | probable |
| +48 | `efecto_primero` | probable |
| +80 | `tabla_efecto_primero` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_efecto_segundo` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `bloque_modelo` | probable |
| +784 | `matriz_modelo` | probable |
| +872 | `registro_ranuras` | probable |
| +876 | `primera_ranura_objetos` | probable |
| +940 | `fin_ranuras_objetos` | probable |

## `efecto_doble_con_modelo_b`

F-0266: clase derivada con dos efectos y bloque de modelo (tabla virtual 0x4C20D0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `efecto_primero` | probable |
| +80 | `tabla_efecto_primero` | probable |
| +112 | `efecto_segundo` | probable |
| +144 | `tabla_efecto_segundo` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `bloque_modelo` | probable |

## `rafagas_pareadas`

F-0266: efecto que crea rafagas por pares (tabla virtual 0x4C2140). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `objeto_origen` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `ranuras_efectos` | probable |
| +14096 | `ranura_rafaga` | probable |
| +14784 | `ranura_efecto` | probable |
| +14792 | `anillo_efectos` | probable |
| +14796 | `primera_ranura_objetos` | probable |
| +14860 | `fin_ranuras_objetos` | probable |

## `rafagas_pareadas_variante`

F-0266: variante del efecto de rafagas por pares (tabla virtual 0x4C2300). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `objeto_origen` | probable |
| +168 | `tabla_virtual` | probable |
| +176 | `ranuras_efectos` | probable |
| +14096 | `registro_rafagas` | probable |
| +14784 | `ranura_efecto` | probable |
| +14792 | `anillo_efectos` | probable |
| +14796 | `primera_ranura_objetos` | probable |
| +14860 | `fin_ranuras_objetos` | probable |

## `contenedor_de_modelos`

F-0266: objeto que destruye arreglos de modelos (tabla virtual 0x4C2530). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +168 | `tabla_virtual` | probable |
| +176 | `peticion_archivo` | probable |
| +208 | `modelo_principal` | probable |
| +976 | `arreglo_modelos` | probable |

## `lista_de_subobjetos`

F-0266: objeto que inicia subobjetos y los agrega a lista (tabla virtual 0x4C2718). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `hijo_cuadro_sprite` | probable |

## `despacho_por_jugador`

F-0266: llama metodos segun el indice global de jugador (tabla virtual 0x4C2780). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +160 | `subobjeto_comun` | probable |
| +168 | `tabla_subobjeto_comun` | probable |
| +172 | `tabla_virtual` | probable |

## `objeto_destructible_64`

F-0266: objeto con tabla virtual en 64 (tabla virtual 0x4C27A0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `tabla_virtual` | probable |

## `parte_reinicio_1296`

F-0266: parte que reinicia sus campos hasta el desplazamiento 1296 (tabla virtual 0x4C27C0, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1284 | `animacion_en_bucle` | probable |
| +1285 | `ejecutar_metodo_hijos` | probable |
| +1296 | `vector_inicial_unos` | probable |

## `objeto_escena_con_partes`

F-0266: base que actualiza partes y arreglo de hijos (tabla virtual 0x4C28C0, metodos compartidos por 6 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `bloque_gs_inicial` | probable |
| +128 | `bloque_gs_corto` | probable |
| +456 | `cantidad_hijos` | probable |
| +464 | `lista_hijos` | probable |
| +480 | `objeto_incrustado` | probable |
| +624 | `tabla_objeto_incrustado` | probable |
| +1285 | `ejecutar_metodo_hijos` | probable |

## `parte_compuesta_dos_matrices`

F-0266: base que reinicia dos matrices y una bandera (tabla virtual 0x4C2920, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1312 | `matriz_primera` | probable |
| +1376 | `matriz_segunda` | probable |
| +1440 | `bandera_matrices` | probable |

## `movimiento_con_reloj`

F-0266: base que reinicia un movimiento y mide su duracion (tabla virtual 0x4C2C18, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +192 | `movimiento` | probable |
| +240 | `interpolador_vector` | probable |
| +328 | `duracion` | probable |
| +332 | `tiempo` | probable |

## `huesos_con_apuntado`

F-0266: actualiza la rotacion de apuntado de los huesos (tabla virtual 0x4C2C80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +180 | `nodo_hueso` | probable |
| +352 | `matriz_primera` | probable |
| +416 | `matriz_segunda` | probable |
| +480 | `modo_apuntado` | probable |
| +496 | `eje_de_giro` | probable |
| +512 | `direccion_referencia` | probable |

## `objeto_escena_con_hijo`

F-0266: objeto de escena que libera un hijo apuntado (tabla virtual 0x4C2EA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `paquete_gs_alpha` | probable |
| +40 | `tabla_virtual_movimiento` | probable |
| +128 | `paquete_gs_test` | probable |
| +136 | `tabla_virtual_instancia` | probable |
| +176 | `nodo_contenedor` | probable |
| +320 | `tabla_virtual_hijo` | probable |
| +600 | `hijo` | probable |
| +608 | `nodo_dibujo` | probable |
| +684 | `color_rgba` | probable |

## `contenedor_de_subobjetos`

F-0266: objeto cuyo destructor destruye varios objetos incrustados (tabla virtual 0x4C2F30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_secundaria` | probable |
| +136 | `tabla_virtual_dibujable` | probable |
| +192 | `instancia_modelo` | probable |
| +448 | `puntero_base_virtual` | probable |
| +468 | `tabla_virtual_movimiento` | probable |
| +624 | `tabla_virtual_instancia_2` | probable |
| +952 | `tabla_virtual_instancia_3` | probable |
| +1072 | `datos_movimiento` | probable |
| +1116 | `tabla_virtual_tabla_objetos` | probable |
| +1136 | `tabla_archivos` | probable |
| +1180 | `tabla_virtual_archivos` | probable |
| +1184 | `parte_matriz` | probable |
| +1256 | `tabla_virtual_parte_matriz` | probable |
| +1312 | `base_virtual_interna` | probable |
| +1384 | `base_virtual` | probable |
| +1396 | `tabla_virtual_base` | probable |

## `objeto_hijo_con_matriz_2`

F-0266: clase base que destruye un hijo apuntado (tabla virtual 0x4C3350, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +344 | `hijo` | probable |

## `flujo_con_tarea`

F-0266: flujo con varias tablas virtuales, tarea interna y ranuras (tabla virtual 0x4C34B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +68 | `tabla_virtual_1` | probable |
| +72 | `tarea_interna` | probable |
| +92 | `tabla_virtual_3` | probable |
| +108 | `tabla_virtual_4` | probable |
| +128 | `tabla_virtual_2` | probable |
| +132 | `cantidad_voces` | probable |
| +136 | `arreglo_voces` | probable |

## `ranuras_de_voces`

F-0266: base que recorre ranuras y copia o detiene voces (tabla virtual 0x4C34D8, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `mascara_ranuras` | probable |
| +132 | `cantidad_ranuras` | probable |
| +136 | `lista_ranuras` | probable |

## `modelo_con_archivo`

F-0266: objeto que destruye un archivo de modelo, un modelo cargado y un arreglo (tabla virtual 0x4C3530). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `miembro_incrustado` | probable |
| +176 | `tabla_virtual_secundaria` | probable |
| +448 | `cantidad_arreglo` | probable |
| +452 | `arreglo_dinamico` | probable |
| +464 | `archivo_modelo` | probable |
| +472 | `tabla_archivo_modelo` | probable |
| +560 | `modelo_cargado` | probable |
| +568 | `tabla_modelo_cargado` | probable |

## `parte_de_modelo`

F-0266: parte de modelo que suelta sus enlaces de material (tabla virtual 0x4C3590). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `cantidad_enlaces` | probable |
| +52 | `enlaces_material` | probable |
| +64 | `miembro_incrustado` | probable |

## `instancia_de_modelo`

F-0266: instancia de modelo con varias tablas virtuales (tabla virtual 0x4C35B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +276 | `tabla_virtual_2` | probable |
| +432 | `tabla_virtual_3` | probable |
| +760 | `tabla_virtual_4` | probable |
| +884 | `base_virtual` | probable |
| +900 | `tabla_virtual_base` | probable |
| +1216 | `base_virtual_efecto` | probable |

## `modelo_de_partes`

F-0266: modelo construido con una parte o fusionando varias (tabla virtual 0x4C3618). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +264 | `cantidad_partes` | probable |
| +272 | `lista_partes` | probable |
| +880 | `puntero_fuente` | probable |

## `tarea_hija_de_pantallas`

F-0266: tarea hija usada por las pantallas (tabla virtual 0x4C36D4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_tarea_base` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_capa` | probable |
| +60 | `paso_secundario` | probable |
| +64 | `ventana_lista` | probable |

## `efecto_dos_hijos_copia`

F-0266: efecto con dos hijos que copia dos vectores (tabla virtual 0x4C3808). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1668 | `bandera_hijo_1` | probable |
| +1728 | `hijo_efecto_2` | probable |
| +1744 | `tabla_hijo_2` | probable |
| +3012 | `bandera_hijo_2` | probable |
| +3216 | `indice_recurso_hijo_2` | probable |

## `efecto_un_hijo_recurso_10`

F-0266: efecto con un hijo de recurso 10 (tabla virtual 0x4C3878). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |

## `efecto_dos_hijos_copia_alt`

F-0266: variante de efecto que copia dos vectores a dos hijos (tabla virtual 0x4C3AA8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1728 | `hijo_efecto_2` | probable |
| +1744 | `tabla_hijo_2` | probable |

## `contenedor_seis_elementos`

F-0266: objeto que destruye seis subobjetos (tabla virtual 0x4C3D30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +7680 | `ultimo_subobjeto` | probable |

## `efecto_vector_cuatro_unos`

F-0266: efecto de un hijo que copia un vector y pasa cuatro unos (tabla virtual 0x4C3F08). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |

## `efecto_vector_cuatro_unos_b`

F-0266: segunda variante del efecto de cuatro unos (tabla virtual 0x4C3F78). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |

## `objeto_dos_tablas_con_hijo`

F-0266: objeto con dos tablas virtuales y un miembro destruible (tabla virtual 0x4C4270). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `hijo_modelo_animado` | probable |

## `efecto_giro_azar`

F-0266: efecto de un hijo con rotacion al azar (tabla virtual 0x4C42F8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +1760 | `hijo_1_matriz_fila_0` | probable |
| +1776 | `hijo_1_matriz_fila_1` | probable |
| +1792 | `hijo_1_matriz_fila_2` | probable |
| +1808 | `hijo_1_matriz_fila_3` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |

## `efecto_par_girado`

F-0266: efecto de dos hijos con giro (tabla virtual 0x4C4368). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1728 | `hijo_efecto_2` | probable |
| +1744 | `tabla_hijo_2` | probable |
| +3104 | `hijo_2_matriz_fila_0` | probable |
| +3120 | `hijo_2_matriz_fila_1` | probable |
| +3136 | `hijo_2_matriz_fila_2` | probable |
| +3152 | `hijo_2_matriz_fila_3` | probable |
| +3216 | `indice_recurso_hijo_2` | probable |

## `contenedor_once_elementos`

F-0266: objeto que destruye once subobjetos (tabla virtual 0x4C47B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +14016 | `ultimo_subobjeto` | probable |

## `efecto_con_nueve_hijos`

F-0266: efecto con dos hijos y un arreglo de nueve (tabla virtual 0x4C47C8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |
| +1920 | `hijo_efecto_2` | probable |
| +1936 | `tabla_hijo_2` | probable |
| +3264 | `arreglo_hijos_efecto` | probable |

## `efecto_dos_emisores_copia`

F-0266: efecto de dos hijos en 352 y 1536 que copia vectores (tabla virtual 0x4C4838). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `hijo_efecto_1` | probable |
| +368 | `tabla_hijo_1` | probable |
| +1536 | `hijo_efecto_2` | probable |
| +1552 | `tabla_hijo_2` | probable |

## `efecto_tres_hijos_recursos`

F-0266: efecto de tres hijos con recursos 11 a 13 (tabla virtual 0x4C4B48). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |
| +1920 | `hijo_efecto_2` | probable |
| +3408 | `indice_recurso_hijo_2` | probable |
| +3456 | `hijo_efecto_3` | probable |
| +4944 | `indice_recurso_hijo_3` | probable |

## `efecto_rafaga_particulas`

F-0266: efecto que genera una rafaga de particulas (tabla virtual 0x4C4D08). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `arreglo_particulas` | probable |

## `efecto_giro_azar_b`

F-0266: segunda variante del efecto con rotacion al azar (tabla virtual 0x4C4EC8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +1760 | `hijo_1_matriz_fila_0` | probable |
| +1776 | `hijo_1_matriz_fila_1` | probable |
| +1792 | `hijo_1_matriz_fila_2` | probable |
| +1808 | `hijo_1_matriz_fila_3` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |

## `efecto_par_girado_b`

F-0266: segunda variante de dos hijos con giro (tabla virtual 0x4C4F38). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1728 | `hijo_efecto_2` | probable |
| +1744 | `tabla_hijo_2` | probable |
| +3104 | `hijo_2_matriz_fila_0` | probable |
| +3120 | `hijo_2_matriz_fila_1` | probable |
| +3136 | `hijo_2_matriz_fila_2` | probable |
| +3152 | `hijo_2_matriz_fila_3` | probable |
| +3216 | `indice_recurso_hijo_2` | probable |

## `efecto_tres_hijos_lista`

F-0266: efecto que agrega tres hijos a la lista (tabla virtual 0x4C4FA8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1728 | `hijo_efecto_2` | probable |
| +3072 | `hijo_efecto_3` | probable |

## `efecto_dos_hijos_bandera`

F-0266: efecto de dos hijos con bandera y recurso 7 y 8 (tabla virtual 0x4C5018). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1760 | `bandera_hijo_1` | probable |
| +1764 | `indice_recurso_hijo_1` | probable |
| +1792 | `hijo_efecto_2` | probable |
| +1808 | `tabla_hijo_2` | probable |
| +3168 | `bandera_hijo_2` | probable |
| +3172 | `indice_recurso_hijo_2` | probable |

## `efecto_par_hijos_girado`

F-0266: efecto que crea un par de hijos con giro (tabla virtual 0x4C52B8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +1760 | `hijo_1_matriz_fila_0` | probable |
| +1776 | `hijo_1_matriz_fila_1` | probable |
| +1792 | `hijo_1_matriz_fila_2` | probable |
| +1808 | `hijo_1_matriz_fila_3` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |
| +1920 | `hijo_efecto_2` | probable |

## `efecto_hijo_matriz_girada`

F-0266: efecto de un hijo con matriz rotada (tabla virtual 0x4C5638). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +1760 | `hijo_1_matriz_fila_0` | probable |
| +1776 | `hijo_1_matriz_fila_1` | probable |
| +1792 | `hijo_1_matriz_fila_2` | probable |
| +1808 | `hijo_1_matriz_fila_3` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |

## `efecto_tres_modelos`

F-0266: efecto que crea tres modelos y compone matrices (tabla virtual 0x4C5718). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1728 | `hijo_efecto_2` | probable |
| +1744 | `tabla_hijo_2` | probable |
| +3072 | `hijo_efecto_3` | probable |
| +3088 | `tabla_hijo_3` | probable |

## `efecto_tres_hijos_recurso_21`

F-0266: efecto de tres hijos con recursos 21 y 22 (tabla virtual 0x4C58D8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |
| +1920 | `hijo_efecto_2` | probable |
| +3264 | `hijo_efecto_3` | probable |
| +3280 | `tabla_hijo_3` | probable |

## `efecto_con_modelo_mezcla`

F-0266: efecto con hijo, mezcla alfa y modelo (tabla virtual 0x4C5948). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `hijo_efecto_1` | probable |
| +368 | `tabla_hijo_1` | probable |
| +384 | `estado_mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |
| +528 | `modelo` | probable |

## `efecto_hijos_tres_y_cuatro`

F-0266: efecto que coloca matrices en dos hijos lejanos (tabla virtual 0x4C59B8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +3072 | `hijo_efecto_3` | probable |
| +3088 | `tabla_hijo_3` | probable |
| +4416 | `hijo_efecto_4` | probable |
| +4432 | `tabla_hijo_4` | probable |

## `efecto_particulas_64`

F-0266: efecto de particulas con cuenta 64 (tabla virtual 0x4C5E88). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +352 | `arreglo_particulas` | probable |
| +384 | `estado_mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `efecto_particulas_32_a`

F-0266: efecto de particulas con cuenta 32 y valor 0.66 (tabla virtual 0x4C6048). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `arreglo_particulas` | probable |
| +384 | `estado_mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `efecto_particulas_32_b`

F-0266: efecto de particulas con cuenta 32 y valor 1 (tabla virtual 0x4C60B8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `arreglo_particulas` | probable |
| +384 | `estado_mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `efecto_particulas_32_c`

F-0266: tercera variante de particulas con cuenta 32 (tabla virtual 0x4C6128). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +352 | `arreglo_particulas` | probable |
| +384 | `estado_mezcla_alfa` | probable |
| +480 | `parametros_dibujo` | probable |

## `efecto_modelos_particulas`

F-0266: efecto de dos modelos y un arreglo de particulas (tabla virtual 0x4C6278). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `hijo_efecto_1` | probable |
| +368 | `tabla_hijo_1` | probable |
| +1520 | `hijo_efecto_2` | probable |
| +1536 | `tabla_hijo_2` | probable |
| +1936 | `hijo_2_matriz_fila_0` | probable |
| +1952 | `hijo_2_matriz_fila_1` | probable |
| +1968 | `hijo_2_matriz_fila_2` | probable |
| +1984 | `hijo_2_matriz_fila_3` | probable |
| +2800 | `arreglo_particulas` | probable |
| +2832 | `estado_mezcla_alfa` | probable |
| +2928 | `parametros_dibujo` | probable |
| +3484 | `bandera_corrutina` | probable |

## `efecto_particulas_movidas`

F-0266: efecto de modelos y particulas con traslacion (tabla virtual 0x4C6438). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `hijo_efecto_1` | probable |
| +368 | `tabla_hijo_1` | probable |
| +1520 | `hijo_efecto_2` | probable |
| +1536 | `tabla_hijo_2` | probable |
| +1936 | `hijo_2_matriz_fila_0` | probable |
| +1952 | `hijo_2_matriz_fila_1` | probable |
| +1968 | `hijo_2_matriz_fila_2` | probable |
| +1984 | `hijo_2_matriz_fila_3` | probable |
| +2800 | `arreglo_particulas` | probable |
| +2832 | `estado_mezcla_alfa` | probable |
| +2928 | `parametros_dibujo` | probable |
| +3484 | `bandera_corrutina` | probable |

## `efecto_cinco_hijos`

F-0266: efecto con un arreglo de cinco hijos (tabla virtual 0x4C6518). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `arreglo_hijos_efecto` | probable |

## `efecto_copia_vector`

F-0266: base que copia un vector a su hijo (tabla virtual 0x4C6748, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |

## `objeto_dos_tablas`

F-0266: objeto con dos tablas virtuales (tabla virtual 0x4C67A0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `efecto_orientado_y_modelo`

F-0266: efecto con un hijo orientado y luego un modelo (tabla virtual 0x4C69E8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1824 | `hijo_1_bandera_orientacion` | probable |
| +1840 | `hijo_1_vector_arriba` | probable |
| +1856 | `hijo_1_vector_lateral` | probable |
| +1872 | `indice_recurso_hijo_1` | probable |
| +1920 | `hijo_efecto_2` | probable |
| +1936 | `tabla_hijo_2` | probable |

## `efecto_vector_y_escalar`

F-0266: efecto de un hijo que recibe vector y flotante (tabla virtual 0x4C6AC8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |

## `efecto_vector_y_escalar_b`

F-0266: segunda variante de vector y flotante (tabla virtual 0x4C6BA8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |

## `efecto_modelo_y_orientado`

F-0266: efecto con un modelo y luego un hijo orientado (tabla virtual 0x4C6C18). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `hijo_efecto_1` | probable |
| +400 | `tabla_hijo_1` | probable |
| +1728 | `hijo_efecto_2` | probable |
| +1744 | `tabla_hijo_2` | probable |
| +3168 | `hijo_2_bandera_orientacion` | probable |
| +3184 | `hijo_2_vector_arriba` | probable |
| +3200 | `hijo_2_eje_lateral` | probable |
| +3216 | `indice_recurso_hijo_2` | probable |

## `escena_cuatro_partes`

F-0266: Escena que inicializa cuatro partes incrustadas (tabla virtual 0x4C6DD8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `tira_sprites_1` | probable |
| +976 | `tira_sprites_2` | probable |
| +1600 | `tira_sprites_3` | probable |
| +2224 | `tira_sprites_4` | probable |

## `escena_dos_modelos_escala`

F-0266: Escena que crea dos modelos escalados (tabla virtual 0x4C6E48). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +2144 | `matriz_parte_2_fila_0` | probable |
| +2160 | `matriz_parte_2_fila_1` | probable |
| +2176 | `matriz_parte_2_fila_2` | probable |
| +2192 | `matriz_parte_2_fila_3` | probable |

## `escena_modelo_compuesto`

F-0266: Escena que crea un modelo y un hijo y compone matrices (tabla virtual 0x4C7078). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +3104 | `matriz_parte_2_fila_0` | probable |
| +3120 | `matriz_parte_2_fila_1` | probable |
| +3136 | `matriz_parte_2_fila_2` | probable |
| +3152 | `matriz_parte_2_fila_3` | probable |
| +3216 | `id_parte_2` | probable |

## `efecto_oculta_a_los_2s`

F-0266: Efecto que acumula tiempo y oculta una parte a los 2 segundos (tabla virtual 0x4C7158). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `tiempo` | probable |
| +384 | `parte_1` | probable |
| +400 | `tabla_virtual_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_virtual_parte_2` | probable |

## `escena_par_rotado`

F-0266: Escena con un par de hijos rotados (tabla virtual 0x4C7318). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1760 | `matriz_parte_1_fila_0` | probable |
| +1776 | `matriz_parte_1_fila_1` | probable |
| +1792 | `matriz_parte_1_fila_2` | probable |
| +1808 | `matriz_parte_1_fila_3` | probable |
| +1872 | `id_parte_1` | probable |
| +1920 | `parte_2` | probable |

## `objeto_ocho_partes_a`

F-0266: Objeto cuyo destructor recorre ocho partes incrustadas (tabla virtual 0x4C7450). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_2` | probable |
| +9792 | `ultima_parte` | probable |

## `escena_tres_hijos_rotados`

F-0266: Escena que crea tres hijos y los rota (tabla virtual 0x4C7628). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1728 | `parte_2` | probable |
| +3216 | `id_parte_2` | probable |
| +3264 | `parte_3` | probable |
| +4640 | `matriz_parte_3_fila_0` | probable |
| +4656 | `matriz_parte_3_fila_1` | probable |
| +4672 | `matriz_parte_3_fila_2` | probable |
| +4688 | `matriz_parte_3_fila_3` | probable |
| +4752 | `id_parte_3` | probable |

## `escena_parte_id_23`

F-0266: Escena que prepara una parte con identificador 23 (tabla virtual 0x4C7778). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +3072 | `parte_3` | probable |
| +4560 | `id_parte_3` | probable |

## `escena_partes_15_y_16`

F-0266: Escena con dos partes de identificadores 15 y 16 (tabla virtual 0x4C7858). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1728 | `parte_2` | probable |
| +3216 | `id_parte_2` | probable |

## `escena_hijos_giro_azar`

F-0266: Escena cuyos hijos reciben un giro al azar (tabla virtual 0x4C7938). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1872 | `id_parte_1` | probable |

## `escena_partes_6_a_8`

F-0266: Escena con partes de identificadores 6 a 8 (tabla virtual 0x4C79A8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1728 | `parte_2` | probable |
| +3216 | `id_parte_2` | probable |
| +3264 | `parte_3` | probable |
| +4608 | `parte_4` | probable |
| +4624 | `tabla_parte_4` | probable |

## `escena_partes_3_y_4`

F-0266: Escena con dos partes de identificadores 3 y 4 (tabla virtual 0x4C7A18). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1872 | `id_parte_1` | probable |
| +1920 | `parte_2` | probable |
| +3408 | `id_parte_2` | probable |

## `escena_modelo_rotado`

F-0266: Escena con un modelo rotado y escalado (tabla virtual 0x4C7BD8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `modelo` | probable |
| +400 | `tabla_modelo` | probable |

## `escena_tres_modelos`

F-0266: Escena que crea tres modelos y compone matrices (tabla virtual 0x4C7E78). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_parte_2` | probable |
| +3072 | `parte_3` | probable |
| +3088 | `tabla_parte_3` | probable |

## `escena_partes_10_a_12`

F-0266: Escena con partes de identificadores 10 a 12 (tabla virtual 0x4C8578). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_parte_2` | probable |
| +3072 | `parte_3` | probable |
| +3088 | `tabla_parte_3` | probable |
| +4416 | `parte_4` | probable |

## `escena_dos_partes_id_8`

F-0266: Escena con dos partes de identificador 8 (tabla virtual 0x4C8658). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_parte_2` | probable |

## `escena_vec4_cuarto`

F-0266: Escena que copia un vector a la parte y usa su tabla (tabla virtual 0x4C86C8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_parte_1` | probable |

## `escena_dos_partes_id_4`

F-0266: Escena con dos partes de identificador 4 (tabla virtual 0x4C8818). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +400 | `tabla_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_parte_2` | probable |

## `escena_hijo_matriz_rotada`

F-0266: Escena con un hijo y su matriz rotada (tabla virtual 0x4C88F8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1760 | `matriz_parte_1_fila_0` | probable |
| +1776 | `matriz_parte_1_fila_1` | probable |
| +1792 | `matriz_parte_1_fila_2` | probable |
| +1808 | `matriz_parte_1_fila_3` | probable |
| +1872 | `id_parte_1` | probable |

## `objeto_ocho_partes_b`

F-0266: Otro objeto cuyo destructor recorre ocho partes (tabla virtual 0x4C8950). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_2` | probable |
| +9792 | `ultima_parte` | probable |

## `escena_dos_hijos_ejes`

F-0266: Escena con dos hijos rotados en ejes cruzados (tabla virtual 0x4C8AB8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1872 | `id_parte_1` | probable |
| +1920 | `parte_2` | probable |
| +3296 | `matriz_parte_2_fila_0` | probable |
| +3312 | `matriz_parte_2_fila_1` | probable |
| +3328 | `matriz_parte_2_fila_2` | probable |
| +3344 | `matriz_parte_2_fila_3` | probable |
| +3408 | `id_parte_2` | probable |

## `escena_parte_con_60`

F-0266: Escena con una parte configurada con el valor 60 (tabla virtual 0x4C8C78). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `emisor_particulas` | probable |
| +368 | `tabla_emisor` | probable |

## `objeto_seis_partes_a`

F-0266: Objeto cuyo destructor recorre seis partes (tabla virtual 0x4C8CD0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_2` | probable |
| +6912 | `ultima_parte` | probable |

## `objeto_seis_partes_b`

F-0266: Otro objeto cuyo destructor recorre seis partes (tabla virtual 0x4C8D40). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_2` | probable |
| +384 | `primera_parte` | probable |
| +832 | `puntero_base_virtual` | probable |
| +7104 | `ultima_parte` | probable |

## `objeto_dos_tablas_2`

F-0266: Objeto con destructor y dos tablas virtuales (tabla virtual 0x4C8DB0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_2` | probable |
| +384 | `primera_parte` | probable |
| +832 | `puntero_base_virtual` | probable |
| +2176 | `puntero_base_virtual_2` | probable |
| +8448 | `ultima_parte` | probable |

## `escena_siete_partes`

F-0266: Escena que compone matrices en varias partes (tabla virtual 0x4C8DC8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4416 | `parte_4` | probable |
| +4432 | `tabla_parte_4` | probable |
| +5760 | `parte_5` | probable |
| +5776 | `tabla_parte_5` | probable |
| +8448 | `parte_7` | probable |

## `objeto_cinco_partes`

F-0266: Objeto cuyo destructor recorre cinco partes (tabla virtual 0x4C8FE0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +160 | `subobjeto_partes` | probable |
| +172 | `tabla_virtual_2` | probable |
| +5760 | `ultima_parte` | probable |

## `escena_partes_13_a_16`

F-0266: Escena con partes de identificadores 13 a 16 (tabla virtual 0x4C9228). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +384 | `parte_1` | probable |
| +1872 | `id_parte_1` | probable |
| +1920 | `parte_2` | probable |
| +3408 | `id_parte_2` | probable |
| +3456 | `parte_3` | probable |
| +4944 | `id_parte_3` | probable |
| +4992 | `parte_4` | probable |
| +6480 | `id_parte_4` | probable |

## `escena_hijo_giro_azar`

F-0266: Escena con un hijo de rotacion aleatoria (tabla virtual 0x4C96F8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `parte_1` | probable |
| +1760 | `matriz_parte_1_fila_0` | probable |
| +1776 | `matriz_parte_1_fila_1` | probable |
| +1792 | `matriz_parte_1_fila_2` | probable |
| +1808 | `matriz_parte_1_fila_3` | probable |
| +1872 | `id_parte_1` | probable |

## `escena_par_rotado_w4`

F-0266: Escena con un par de partes rotadas (tabla virtual 0x4C9768). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |
| +384 | `parte_1` | probable |
| +400 | `tabla_parte_1` | probable |
| +1728 | `parte_2` | probable |
| +1744 | `tabla_parte_2` | probable |
| +3104 | `matriz_parte_2_fila_0` | probable |
| +3120 | `matriz_parte_2_fila_1` | probable |
| +3136 | `matriz_parte_2_fila_2` | probable |
| +3152 | `matriz_parte_2_fila_3` | probable |
| +3216 | `id_parte_2` | probable |

## `nodo_de_lista_con_duenio`

F-0266: Base que se desenlaza de la lista de su duenio (tabla virtual 0x4C9844, metodos compartidos por 9 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `lista_duenia` | probable |
| +64 | `siguiente_enlace` | probable |

## `tarea_panel_historia`

F-0266: Tarea del panel del modo historia (tabla virtual 0x4C9844). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +72 | `tabla_virtual_4` | probable |

## `menu_lista_de_sprites_2`

F-0266: Base de menu que construye elementos con sprites (tabla virtual 0x4C9880, metodos compartidos por 9 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +104 | `estado` | probable |
| +106 | `parte_activa` | probable |
| +108 | `elemento_1` | probable |
| +112 | `elemento_2` | probable |

## `menu_lista_reparto`

F-0266: Base de menu que reparte llamadas a sus elementos (tabla virtual 0x4C9880, metodos compartidos por 5 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +106 | `elemento_activo` | probable |
| +108 | `elemento_1` | probable |
| +112 | `elemento_2` | probable |
| +140 | `arreglo_entradas` | probable |
| +144 | `cantidad_entradas` | probable |
| +152 | `cursor` | probable |
| +162 | `con_cursor` | probable |

## `objeto_con_arreglo_2`

F-0266: Objeto que destruye un arreglo y sus miembros (tabla virtual 0x4C9AC0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +64 | `arreglo_propio` | probable |

## `menu_lista_destructible`

F-0266: Menu de lista con destructor de elementos y arreglos (tabla virtual 0x4C9B44). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `arreglo_propio` | probable |
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `subobjeto_incrustado` | probable |
| +72 | `tabla_virtual_4` | probable |
| +106 | `parte_activa` | probable |
| +108 | `elemento_1` | probable |
| +112 | `elemento_2` | probable |
| +124 | `texto_entrada` | probable |
| +140 | `arreglo_entradas` | probable |
| +144 | `cantidad_entradas` | probable |

## `menu_lista_consulta`

F-0266: Menu de lista que consulta a sus elementos (tabla virtual 0x4C9B80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +106 | `parte_activa` | probable |
| +108 | `elemento_1` | probable |
| +112 | `elemento_2` | probable |
| +140 | `arreglo_entradas` | probable |
| +144 | `cantidad_entradas` | probable |

## `menu_lista_variante`

F-0266: Menu de lista con un miembro extra y destructor (tabla virtual 0x4C9C04). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `buffer` | probable |
| +20 | `tabla_virtual_2` | probable |
| +36 | `tabla_virtual_3` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `subobjeto_partes` | probable |
| +72 | `tabla_virtual_4` | probable |
| +106 | `parte_activa` | probable |
| +108 | `elemento_1` | probable |
| +112 | `elemento_2` | probable |

## `menu_lista_con_fundido`

F-0266: Menu de lista con fundido de entrada y salida (tabla virtual 0x4C9C40). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +84 | `velocidad_fundido` | probable |
| +104 | `estado` | probable |

## `panel_mueve_sprites`

F-0266: Panel que copia su posicion a los sprites (tabla virtual 0x4C9D10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +864 | `nueve_sprites` | probable |

## `ventana_menu_onda`

F-0266: Ventana de menu con alfa en onda (tabla virtual 0x4C9D3C, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +36 | `tabla_virtual` | probable |
| +849 | `centrado_horizontal` | probable |

## `ventana_nueve_cortes`

F-0266: Ventana dibujada con nueve sprites (tabla virtual 0x4C9D80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `posicion_x` | probable |
| +4 | `posicion_y` | probable |
| +8 | `profundidad` | probable |
| +16 | `ancho` | probable |
| +20 | `alto` | probable |
| +24 | `ancho_borde` | probable |
| +28 | `alto_borde` | probable |
| +32 | `alfa` | probable |
| +36 | `tabla_virtual` | probable |
| +48 | `objeto_incrustado` | probable |
| +64 | `tabla_virtual_incrustada` | probable |
| +80 | `sprite_primero` | probable |
| +92 | `objeto_sprite_primero` | probable |
| +464 | `sprite_segundo` | probable |
| +476 | `objeto_sprite_segundo` | probable |
| +849 | `ancho_pantalla_completo` | probable |
| +864 | `nueve_sprites` | probable |

## `elemento_dos_sprites`

F-0266: Elemento de menu con dos sprites incrustados (tabla virtual 0x4C9DF0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +36 | `tabla_virtual` | probable |
| +48 | `archivo` | probable |
| +64 | `tabla_virtual_2` | probable |
| +80 | `sprite_1` | probable |
| +464 | `sprite_2` | probable |

## `elemento_espera_archivo`

F-0266: Elemento que comprueba si sus recursos estan listos (tabla virtual 0x4C9E1C). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `archivo` | probable |
| +92 | `tabla_sprite_1` | probable |
| +476 | `tabla_sprite_2` | probable |

## `panel_menu_animado_2`

F-0266: Panel de menu con varias animaciones de color (tabla virtual 0x4CA188). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +676 | `banderas` | probable |
| +1648 | `animacion_color_1` | probable |
| +1728 | `animacion_color_2` | probable |
| +1808 | `animacion_color_3` | probable |
| +1888 | `animacion_color_4` | probable |
| +1968 | `animacion_color_5` | probable |
| +2048 | `animacion_color_6` | probable |

## `panel_menu_rejilla`

F-0266: Base de panel de menu con posicion y rejilla (tabla virtual 0x4CA188, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `posicion_x` | probable |
| +20 | `posicion_y` | probable |
| +24 | `posicion_z` | probable |

## `envoltorio_menu_thunk`

F-0266: Base que reenvia llamadas a un subobjeto en +8 (tabla virtual 0x4CA258, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `subobjeto_delegado` | probable |

## `objeto_compuesto_tablas`

F-0266: Objeto compuesto con varias tablas y miembros (tabla virtual 0x4CA960). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +176 | `tabla_virtual_2` | probable |
| +456 | `tabla_virtual_3` | probable |
| +552 | `tabla_virtual_4` | probable |

## `anclaje_recurso_base`

F-0266: Base que vincula un recurso a un destino en la escena (tabla virtual 0x4CA9B8, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tipo_anclaje` | probable |
| +676 | `escena` | probable |

## `modelo_compuesto`

F-0266: Objeto con instancia de modelo y subobjetos que se destruyen (tabla virtual 0x4CAA50). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +276 | `tabla_virtual_secundaria` | probable |
| +288 | `subobjeto_primero` | probable |
| +432 | `tabla_virtual_tercera` | probable |
| +704 | `subobjeto_segundo` | probable |
| +760 | `tabla_virtual_cuarta` | probable |
| +944 | `subobjeto_desmontable` | probable |
| +960 | `tabla_virtual_desmontable` | probable |

## `tarea_con_estado`

F-0266: Tarea con tres tablas virtuales y actualizacion por estado (tabla virtual 0x4CABD4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `subpaso` | probable |
| +80 | `fundido_pantalla` | probable |

## `camara_compuesta`

F-0266: Camara con controlador y objetos incrustados (tabla virtual 0x4CAE20). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `tabla_virtual` | probable |
| +196 | `tabla_virtual_secundaria` | probable |
| +784 | `controlador_camara` | probable |
| +928 | `paquete_grafico` | probable |
| +1040 | `grupo_sprites` | probable |
| +1216 | `matriz_proyeccion` | probable |
| +1280 | `matriz_segunda` | probable |

## `vista_camara`

F-0266: Vista de camara que arma la matriz de proyeccion (tabla virtual 0x4CAE30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `tabla_virtual` | probable |
| +240 | `vista_x` | probable |
| +244 | `vista_y` | probable |
| +248 | `vista_ancho` | probable |
| +252 | `vista_alto` | probable |
| +916 | `angulo_vision` | probable |
| +1216 | `matriz_proyeccion` | probable |

## `tarea_banco_sonido_tablas`

F-0266: Tarea con banco de sonido y tres tablas (tabla virtual 0x4CAFE0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +68 | `tabla_virtual_miembro_1` | probable |
| +72 | `base_tarea` | probable |
| +92 | `tabla_virtual_miembro_2` | probable |
| +108 | `tabla_virtual_miembro_3` | probable |
| +128 | `tabla_virtual_miembro_4` | probable |

## `tarea_banco_sonido`

F-0266: Tarea con un miembro de banco de sonido (tabla virtual 0x4CB060). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +68 | `tabla_virtual_miembro_1` | probable |
| +72 | `base_tarea` | probable |
| +92 | `tabla_virtual_miembro_2` | probable |
| +108 | `tabla_virtual_miembro_3` | probable |
| +128 | `tabla_virtual_miembro_4` | probable |

## `luchador_compuesto`

F-0266: Objeto de luchador con arreglo y subobjetos que se destruyen (tabla virtual 0x4CB120). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +256 | `puntero_base_virtual` | probable |
| +276 | `tabla_virtual_secundaria` | probable |
| +432 | `tabla_virtual_tercera` | probable |
| +760 | `tabla_virtual_cuarta` | probable |
| +880 | `puntero_matriz_compartida` | probable |
| +6928 | `tabla_virtual_arreglo` | probable |
| +6944 | `objetos_golpe` | probable |
| +14912 | `matriz_compartida` | probable |
| +14976 | `subobjeto_desmontable` | probable |
| +14992 | `tabla_virtual_desmontable` | probable |

## `tarea_con_modelos`

F-0266: Tarea con miembros de modelo (tabla virtual 0x4CB2C4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +60 | `tarea_incrustada` | probable |
| +72 | `tabla_virtual_cuarta` | probable |
| +104 | `registro_seis_campos` | probable |

## `luchador_peticiones`

F-0266: Miembros de peticion de archivo del luchador (tabla virtual 0x4CB580). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +36 | `base_carga_recursos` | probable |
| +56 | `tabla_virtual_secundaria` | probable |

## `tarea_escenario`

F-0266: Tarea que libera los recursos del escenario (tabla virtual 0x4CB5D4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `matriz_escenario` | probable |
| +80 | `matriz_escenario_fila_1` | probable |
| +96 | `matriz_escenario_fila_2` | probable |
| +112 | `matriz_escenario_fila_3` | probable |
| +208 | `tabla_virtual_cuarta` | probable |
| +224 | `peticion_archivo` | probable |
| +228 | `buffer_archivo_segundo` | probable |
| +232 | `buffer_archivo_primero` | probable |
| +236 | `peticion_con_cabecera` | probable |
| +244 | `columna_actual` | probable |
| +246 | `fila_actual` | probable |
| +250 | `carga_en_curso` | probable |
| +268 | `cantidad_columnas` | probable |
| +270 | `cantidad_filas` | probable |
| +272 | `cantidad_texturas` | probable |
| +276 | `arreglo_palabras_celda` | probable |
| +280 | `arreglo_celdas` | probable |
| +288 | `bufer_liberado_al_salir` | probable |
| +292 | `arreglo_texturas` | probable |
| +300 | `descriptor_archivos` | probable |
| +352 | `cantidad_vectores_camara` | probable |
| +356 | `puntero_vectores_camara` | probable |
| +432 | `vector_camara` | probable |
| +448 | `id_escenario` | probable |

## `tarea_control`

F-0266: Tarea base de control con tres tablas virtuales (tabla virtual 0x4CB6F4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |

## `control_luchador_base`

F-0266: Base del control de un luchador por mando o IA (tabla virtual 0x4CB6F4, metodos compartidos por 6 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +60 | `luchador` | probable |
| +64 | `bloqueado` | probable |

## `tarea_control_luchador`

F-0266: Tarea de control de luchador (tabla virtual 0x4CB7D0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |

## `control_eventos_base`

F-0266: Base de control que consume eventos pendientes (tabla virtual 0x4CB7E4, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `evento_pendiente` | probable |
| +78 | `accion_pendiente` | probable |

## `escena_cinematica_combate`

F-0266: Objeto con tabla de objetos de archivo (tabla virtual 0x4CB9B0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +36 | `entrada_archivo_escena` | probable |
| +64 | `camara_escena` | probable |
| +80 | `controlador_camara_80` | probable |
| +112 | `gestor_efectos` | probable |
| +124 | `copia_reparto_escena` | probable |
| +138 | `cantidad_actores` | probable |
| +148 | `cantidad_entradas` | probable |
| +164 | `arreglo_actores` | probable |
| +176 | `arreglo_entradas` | probable |
| +192 | `tabla_virtual` | probable |
| +196 | `duracion_resurreccion` | probable |
| +200 | `reparto_escena` | probable |
| +204 | `tabla_escenas` | probable |
| +208 | `banco_sonido_208` | probable |
| +212 | `arreglo_sprites` | probable |
| +216 | `ventana_texto_216` | probable |
| +220 | `bufer_liberado_al_salir` | probable |
| +224 | `datos_escena` | probable |
| +228 | `sprite_fundido` | probable |
| +232 | `fundido_pantalla_232` | probable |
| +236 | `archivo_descomprimido` | probable |
| +240 | `conjunto_sprites_escena` | probable |
| +244 | `luchador_principal` | probable |
| +248 | `luchador_rival` | probable |
| +252 | `fuerza_primero` | probable |
| +256 | `fuerza_segundo` | probable |
| +272 | `ultimo_tipo_escena` | probable |
| +274 | `indice_entrada` | probable |
| +276 | `vista_camara_combate` | probable |
| +280 | `camara_combate` | probable |
| +284 | `flujo_sonido_primero` | probable |
| +288 | `flujo_sonido_segundo` | probable |
| +292 | `paso` | probable |
| +296 | `paso_intro_camara` | probable |
| +300 | `indice_entrada_forzado` | probable |
| +304 | `reloj_levantarse` | probable |
| +308 | `progreso_paso` | probable |
| +312 | `tiempo_resurreccion` | probable |
| +316 | `empuje_giro` | probable |
| +320 | `tiempo_transcurrido` | probable |
| +324 | `velocidad_temblor` | probable |
| +328 | `contador_cuadro_sprite` | probable |
| +330 | `manija_sonido` | probable |
| +332 | `sonido_activo` | probable |
| +334 | `forcejeo_en_curso` | probable |
| +337 | `cancelada` | probable |
| +340 | `progreso_intro` | probable |
| +344 | `objeto_externo_primero` | probable |
| +348 | `objeto_externo_segundo` | probable |
| +352 | `cantidad_sprites` | probable |

## `tarea_tablas_derivada`

F-0266: Tarea derivada que restaura tablas al destruirse (tabla virtual 0x4CBA64). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |

## `tarea_tablas_base`

F-0266: Tarea base que restaura tablas al destruirse (tabla virtual 0x4CBAC4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |

## `tarea_con_hija`

F-0266: Tarea por estados que agrega una tarea hija (tabla virtual 0x4CBB24). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `subpaso` | probable |
| +68 | `tarea_hija` | probable |

## `menu_lista_hijos`

F-0266: Objeto de menu con lista de hijos (tabla virtual 0x4CBC30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `matriz` | probable |
| +128 | `menu_padre` | probable |
| +132 | `lista_hijos` | probable |
| +144 | `tabla_virtual` | probable |

## `valor_en_cache`

F-0266: Objeto que crea una vez y guarda un valor (tabla virtual 0x4CBC90). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `valor_cacheado` | probable |
| +8 | `tabla_virtual` | probable |

## `menu_con_visor`

F-0266: Menu que crea su visor si falta (tabla virtual 0x4CBEB0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tabla_virtual` | probable |
| +44 | `visor` | probable |
| +112 | `flujo_base` | probable |
| +256 | `tabla_virtual_incrustada_a` | probable |
| +260 | `tabla_virtual_incrustada_b` | probable |
| +272 | `configuracion_pantalla` | probable |

## `lista_elementos_menu`

F-0266: Lista de elementos de menu (tabla virtual 0x4CBF10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tabla_virtual` | probable |
| +8 | `lista_elementos` | probable |
| +12 | `almacen_elementos` | probable |
| +36 | `activo` | probable |

## `objeto_menu_compuesto`

F-0266: Objeto con varios miembros incrustados (tabla virtual 0x4CBF20). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `tabla_virtual` | probable |
| +196 | `tabla_virtual_secundaria` | probable |

## `nodo_transformacion`

F-0266: Nodo de escena que compone su matriz de mundo (tabla virtual 0x4CBFA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `matriz_mundo` | probable |
| +132 | `lista_hijos` | probable |
| +140 | `banderas` | probable |
| +160 | `escala` | probable |
| +176 | `rotacion` | probable |
| +192 | `posicion` | probable |

## `duenio_lista_nodos`

F-0266: Dueno de una lista de nodos (tabla virtual 0x4CC030). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +208 | `lista_nodos` | probable |
| +212 | `almacen_nodos` | probable |
| +240 | `bloque_lista_incrustado` | probable |
| +272 | `objeto_incrustado_enlazado` | probable |

## `empaquetador_cuadpalabras`

F-0266: Escribe cuadpalabras empaquetadas en un paquete (tabla virtual 0x4CC274). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +16 | `buffer_alineado` | probable |
| +36 | `paquete_actual` | probable |
| +44 | `textura` | probable |
| +52 | `cantidad_elementos` | probable |
| +54 | `reserva_entradas` | probable |

## `lote_sprites`

F-0266: Lote que empaqueta vertices y colores (tabla virtual 0x4CC2A0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `bits_punto_fijo` | probable |
| +8 | `tabla_virtual` | probable |
| +16 | `buffer_alineado` | probable |
| +36 | `puntero_escritura` | probable |
| +44 | `arreglo_vertices` | probable |
| +48 | `cantidad_vertices` | probable |
| +50 | `con_arreglo_propio` | probable |

## `cartel_orientado`

F-0266: Sprite orientado que arma su matriz y paquete (tabla virtual 0x4CC2E0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `bits_punto_fijo` | probable |
| +8 | `tabla_virtual` | probable |
| +16 | `cabecera_paquete` | probable |
| +80 | `vertice_primero` | probable |
| +104 | `vertice_segundo` | probable |
| +128 | `vertice_tercero` | probable |
| +152 | `vertice_cuarto` | probable |
| +176 | `escala` | probable |
| +196 | `objeto_asociado` | probable |

## `sprite_desplazable`

F-0266: Sprite que desplaza coordenadas y agrega su paquete (tabla virtual 0x4CC320). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `bits_punto_fijo` | probable |
| +8 | `tabla_virtual` | probable |
| +12 | `tabla_virtual_secundaria` | probable |
| +16 | `cabecera_paquete` | probable |
| +80 | `vertice_primero` | probable |
| +104 | `vertice_segundo` | probable |
| +128 | `x_inicial` | probable |
| +132 | `y_inicial` | probable |
| +136 | `ancho` | probable |
| +140 | `alto` | probable |

## `grupo_sprites_2`

F-0266: Grupo de sprites que agrega su paquete de dibujo (tabla virtual 0x4CC360). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `tabla_virtual_secundaria` | probable |
| +16 | `bloque_paquete` | probable |

## `pantalla_envio_base`

F-0266: Base que envia el paquete de pantalla y avisa (tabla virtual 0x4CC760, metodos compartidos por 2 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +160 | `paquete` | probable |
| +168 | `tabla_virtual_paquete` | probable |

## `contenedor_paquetes`

F-0266: Objeto con varios miembros graficos incrustados (tabla virtual 0x4CC780). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +52 | `tabla_virtual` | probable |
| +64 | `paquete_test_primero` | probable |
| +112 | `paquete_test_segundo` | probable |
| +160 | `paquete_recorte` | probable |
| +208 | `sprite_cuadro` | probable |

## `textura_grafica`

F-0266: Textura con sus buffers y subida a memoria de video (tabla virtual 0x4CC7C0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `alto` | probable |
| +4 | `ancho_buffer_textura` | probable |
| +6 | `ancho_subida` | probable |
| +10 | `ancho_buffer_subida` | probable |
| +12 | `modo_pixel_gs` | probable |
| +20 | `tabla_virtual` | probable |
| +32 | `registro_textura` | probable |
| +112 | `transferencia_imagen` | probable |
| +240 | `bloque_vram` | probable |
| +244 | `paleta` | probable |
| +252 | `banderas` | probable |

## `envio_datos_por_trozos`

F-0266: Envia datos grandes en trozos dentro de paquetes (tabla virtual 0x4CC840). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +16 | `cabecera_paquete` | probable |
| +40 | `registro_bitbltbuf` | probable |
| +56 | `registro_trxpos` | probable |
| +72 | `registro_trxreg` | probable |
| +88 | `registro_trxdir` | probable |
| +96 | `etiqueta_gif` | probable |
| +112 | `datos_origen` | probable |
| +116 | `tamano_datos` | probable |

## `vertices_con_normales`

F-0266: Arreglos de vertices para calcular normales (tabla virtual 0x4CC9E0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `arreglo_secundario` | probable |
| +8 | `cantidad_elementos` | probable |
| +12 | `posee_arreglos` | probable |
| +16 | `tabla_virtual` | probable |

## `nodo_dibujo_con_hijos_2`

F-0266: Nodo que llama a sus hijos y arma un paquete (tabla virtual 0x4CCA00). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `hijo_opcional_32` | probable |
| +36 | `lista_hijos` | probable |
| +48 | `tabla_virtual` | probable |

## `paquete_vu_doble`

F-0266: Objeto que corre paquetes VU con dos tablas (tabla virtual 0x4CCAC0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `etiqueta_gif` | probable |
| +56 | `registros_etiqueta_gif` | probable |
| +64 | `tabla_virtual_secundaria` | probable |

## `malla_tiras_solapadas`

F-0266: Malla dibujada en tandas de tira con solape (tabla virtual 0x4CCB80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `cantidad_vertices` | probable |
| +40 | `vectores_por_vertice` | probable |
| +43 | `colores_por_vertice` | probable |
| +48 | `etiqueta_gif` | probable |
| +56 | `registros_etiqueta_gif` | probable |
| +64 | `tabla_virtual_secundaria` | probable |
| +80 | `maximo_vertices_por_tanda` | probable |

## `malla_tiras_color_base`

F-0266: Base de malla en tiras con bytes de color (tabla virtual 0x4CCEC0, metodos compartidos por 3 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `cantidad_vertices` | probable |
| +40 | `vectores_32_por_vertice` | probable |
| +41 | `vectores_16_por_vertice` | probable |
| +48 | `etiqueta_gif` | probable |
| +80 | `vertices_por_lote` | probable |

## `malla_tiras_preparada`

F-0266: Malla que se prepara y dibuja por tandas (tabla virtual 0x4CD000). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `etiqueta_gif` | probable |
| +56 | `registros_etiqueta_gif` | probable |
| +64 | `tabla_virtual_secundaria` | probable |

## `reenvio_paquete`

F-0266: Objeto que reenvia a un miembro de paquete (tabla virtual 0x4CD040). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +208 | `bloque_paquete` | probable |
| +304 | `bloque_externo` | probable |

## `modelo_archivo_base`

F-0266: Modelo cargado desde archivo con sus anclajes (tabla virtual 0x4CD060). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `miembro_incrustado_a` | probable |
| +176 | `tabla_virtual_accesorio` | probable |
| +448 | `archivo_modelo` | probable |
| +456 | `tabla_virtual_anclaje` | probable |
| +544 | `modelo_cargado` | probable |
| +552 | `tabla_virtual_552` | probable |
| +608 | `miembro_incrustado_c` | probable |

## `anclaje_escena_recurso`

F-0266: Anclaje de un recurso en la escena (tabla virtual 0x4CD0B8). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `nodo_con_partes` | probable |
| +448 | `bloque_directo_largo` | probable |
| +544 | `bloque_directo_corto` | probable |
| +592 | `objeto_enlazado` | probable |
| +676 | `escena` | probable |

## `tarea_con_menu`

F-0266: Tarea que contiene un menu (tabla virtual 0x4CD184). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `menu` | probable |
| +208 | `tabla_virtual_cuarta` | probable |

## `ventana_texto_dialogo`

F-0266: Ventana de texto de dialogo animada (tabla virtual 0x4CD530). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +505 | `banderas` | probable |
| +812 | `interfaz_animacion` | probable |
| +916 | `fase_animacion` | probable |
| +928 | `estado_ventana` | probable |
| +932 | `hijo_animado` | probable |
| +936 | `animacion_habilitada` | probable |

## `tarea_con_arreglos`

F-0266: Tarea que libera varios arreglos propios (tabla virtual 0x4CD5D4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_secundaria` | probable |
| +36 | `tabla_virtual_terciaria` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `peticion_archivo_64` | probable |
| +84 | `bufer_datos_combate` | probable |
| +96 | `datos_combate` | probable |
| +100 | `partida` | probable |
| +104 | `peticion_archivo_textos` | probable |
| +108 | `bufer_textos` | probable |
| +112 | `envoltorio_textos` | probable |
| +116 | `menu_opciones` | probable |

## `escenario_particulas_nombres`

F-0266: Efecto de escenario que arma partes de particulas a partir de nombres (tabla virtual 0x4CD610). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `parte_primera` | probable |
| +12 | `parte_segunda` | probable |
| +16 | `parte_tercera` | probable |

## `sprite_con_textura`

F-0266: Sprite con textura incrustada y destructor con herencia virtual (tabla virtual 0x4CD690). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +12 | `puntero_base_virtual` | probable |
| +216 | `tabla_virtual_segunda` | probable |
| +220 | `tabla_virtual_tercera` | probable |
| +356 | `textura` | probable |
| +416 | `tabla_virtual_cuarta` | probable |
| +436 | `objeto_base_virtual` | probable |
| +452 | `tabla_virtual_miembro` | probable |

## `efecto_sprites_con_curva`

F-0266: Efecto de escenario que crea sprites y una curva (tabla virtual 0x4CDA40). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |
| +12 | `anclaje_modelo` | probable |
| +16 | `curva` | probable |

## `efecto_once_sprites_a`

F-0266: Efecto de escenario con once sprites, variante a (tabla virtual 0x4CDA70). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |

## `escenario_tablas_a`

F-0266: Objeto de escenario con cuatro tablas virtuales, variante a (tabla virtual 0x4CDAA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_segunda` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |

## `emisor_libera_hijo_a`

F-0266: Objeto que suelta su enlace e hijo actual, variante a (tabla virtual 0x4CDB30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +600 | `enlace` | probable |
| +672 | `hijo_actual` | probable |

## `particulas_alfa_aleatorio`

F-0266: Particulas cuyo alfa se sortea cada cierto tiempo (tabla virtual 0x4CDB68). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `objeto_sprites` | probable |
| +676 | `temporizador` | probable |
| +680 | `cantidad_particulas` | probable |
| +684 | `color_base` | probable |
| +688 | `alfa_minimo` | probable |
| +689 | `rango_alfa` | probable |

## `emisor_libera_hijo_b`

F-0266: Objeto que suelta su enlace e hijo actual, variante b (tabla virtual 0x4CDBC0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +600 | `enlace` | probable |
| +672 | `bloque_reservado` | probable |
| +676 | `hijo_actual` | probable |

## `particulas_con_vaiven`

F-0266: Particulas de escenario que dan la vuelta y oscilan (tabla virtual 0x4CDC20). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `bandera_sin_actualizar` | probable |
| +672 | `lista_particulas` | probable |
| +676 | `sprites_particulas` | probable |
| +684 | `cantidad_particulas` | probable |
| +692 | `lado_caja_envoltura` | probable |

## `emisor_libera_hijo_c`

F-0266: Objeto que suelta su enlace e hijo actual, variante c (tabla virtual 0x4CDC50). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `paquete_gs_registros` | probable |
| +40 | `tabla_virtual_dibujo` | probable |
| +128 | `paquete_gs_test` | probable |
| +136 | `tabla_virtual_136` | probable |
| +176 | `nodo_raiz` | probable |
| +320 | `tabla_virtual_320` | probable |
| +600 | `nodo_padre` | probable |
| +608 | `nodo_dibujo` | probable |
| +672 | `arreglo_elementos` | probable |
| +676 | `hijo_actual` | probable |

## `escenario_tablas_b`

F-0266: Objeto de escenario con cuatro tablas virtuales, variante b (tabla virtual 0x4CDCE0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +40 | `tabla_virtual_segunda` | probable |
| +136 | `tabla_virtual_tercera` | probable |
| +320 | `tabla_virtual_cuarta` | probable |

## `escenario_once_elementos`

F-0266: Objeto de escenario que desengancha y reinicia once elementos (tabla virtual 0x4CDD70). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `lista_hijos` | probable |
| +176 | `tabla_virtual_segunda` | probable |
| +224 | `modelo` | probable |
| +232 | `tabla_virtual_modelo` | probable |
| +272 | `tabla_elementos` | probable |
| +276 | `elemento_final` | probable |

## `efecto_nodos_circulares`

F-0266: Efecto de nodos en movimiento circular con sprites (tabla virtual 0x4CDDC0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `nodo_primero` | probable |
| +12 | `nodo_segundo` | probable |
| +36 | `hijo` | probable |

## `efecto_once_sprites_b`

F-0266: Efecto de escenario con once sprites, variante b (tabla virtual 0x4CDE50). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |

## `efecto_media_escala_a`

F-0266: Efecto de escenario a media escala, variante a (tabla virtual 0x4CDE80). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |

## `efecto_media_escala_b`

F-0266: Efecto de escenario a media escala, variante b (tabla virtual 0x4CDEB0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |

## `particulas_cinco_partes`

F-0266: Efecto de particulas con cinco partes (tabla virtual 0x4CDEE0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `parte_primera` | probable |
| +12 | `parte_segunda` | probable |
| +16 | `parte_tercera` | probable |
| +20 | `parte_cuarta` | probable |

## `efecto_fundido_coseno`

F-0266: Efecto de escenario con fundido ciclico por coseno (tabla virtual 0x4CDF10). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `nodo_fundido` | probable |
| +12 | `particulas_sprite` | probable |
| +16 | `temporizador_ciclo` | probable |

## `efecto_valor_en_entradas`

F-0266: Efecto que aplica un float a las entradas que coinciden (tabla virtual 0x4CDF40). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `parte_primera` | probable |
| +12 | `particulas_camara` | probable |

## `efecto_nodo_y_sprites`

F-0266: Efecto de escenario con un nodo y sprites (tabla virtual 0x4CDF70). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `nodo_matriz` | probable |
| +12 | `grupo_sprites` | probable |

## `efecto_once_sprites_c`

F-0266: Efecto de escenario con once sprites, variante c (tabla virtual 0x4CE060). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |

## `efecto_fundido_distancias`

F-0266: Efecto con fundido ciclico y distancias en entradas con nombre (tabla virtual 0x4CE0C0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `fundido_primero` | probable |
| +12 | `fundido_segundo` | probable |
| +16 | `particulas` | probable |
| +20 | `temporizador_fundido` | probable |

## `efecto_media_escala_c`

F-0266: Efecto de escenario a media escala, variante c (tabla virtual 0x4CE120). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |

## `efecto_media_escala_d`

F-0266: Efecto de escenario a media escala, variante d (tabla virtual 0x4CE150). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |

## `particulas_dos_partes_a`

F-0266: Efecto de particulas con dos partes, variante a (tabla virtual 0x4CE180). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `conjunto_particulas` | probable |
| +12 | `bloque_matrices` | probable |

## `tarea_sprite_con_textura`

F-0266: Tarea que configura un sprite con su textura (tabla virtual 0x4CE2E4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +60 | `profundidad` | probable |
| +72 | `textura` | probable |
| +76 | `sprite` | probable |

## `menu_hijo_con_mando`

F-0266: Menu que crea un menu hijo y atiende el mando (tabla virtual 0x4CE674). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `estado` | probable |
| +56 | `tabla_virtual` | probable |
| +64 | `indice_opcion` | probable |
| +68 | `menu_hijo` | probable |
| +72 | `nodo_hijo_anadido` | probable |

## `pantalla_cinco_listas`

F-0266: Pantalla de menu que arma cinco listas de entradas (tabla virtual 0x4CE820). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `lista_entradas` | probable |

## `menu_opciones`

F-0266: Menu de opciones (tabla virtual 0x4CE850). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `objeto_poseido` | probable |
| +16 | `tabla_virtual` | probable |

## `estado_con_arreglos`

F-0266: Objeto con estados de hijos y arreglos propios (tabla virtual 0x4CE954). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `hijo_primero` | probable |
| +64 | `hijo_segundo` | probable |
| +68 | `hijo_tercero` | probable |
| +76 | `vista_camara_primera` | probable |
| +80 | `vista_camara_segunda` | probable |
| +84 | `arreglo_primero` | probable |
| +88 | `primer_arreglo_prestado` | probable |
| +92 | `arreglo_segundo` | probable |
| +96 | `segundo_arreglo_prestado` | probable |
| +100 | `objeto_con_piezas` | probable |

## `seleccion_modo_flotante`

F-0266: Seleccion de modo con sprites flotantes (tabla virtual 0x4CE9A4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +60 | `menu_asociado` | probable |

## `panel_base`

F-0266: Clase base de paneles que se construyen por piezas (tabla virtual 0x4CEC10, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `ventana_texto` | probable |

## `tarea_cuatro_unidades`

F-0266: Tarea que maneja cuatro unidades (tabla virtual 0x4CEFD4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +60 | `tarea_modo_patriarca` | probable |
| +64 | `camara_escena` | probable |
| +68 | `vista_camara_a` | probable |
| +72 | `vista_camara_b` | probable |
| +76 | `resultado_modo_patriarca` | probable |

## `tarea_hija_menu`

F-0266: Tarea hija de un menu (tabla virtual 0x4CF114). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |

## `tarea_panel_menu_secundaria`

F-0266: Tarea secundaria del panel de menu (tabla virtual 0x4CF174). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |

## `menu_lista_por_fases`

F-0266: Clase base de menus con lista que avanzan por fases (tabla virtual 0x4CF1D4, metodos compartidos por 7 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +60 | `subpaso` | probable |
| +72 | `fase` | probable |
| +76 | `lista_menu` | probable |
| +80 | `ultimo_codigo_opcion` | probable |

## `menu_lista_con_sonido`

F-0266: Menu con lista que carga y reproduce audio (tabla virtual 0x4CF264). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +76 | `lista_menu` | probable |
| +88 | `bandera_sonido_pedido` | probable |
| +92 | `objeto_audio` | probable |
| +96 | `sonido_en_curso` | probable |
| +100 | `indice_elegido` | probable |

## `menu_lista_desbloqueables`

F-0266: Menu de lista con entradas bloqueadas o desbloqueadas (tabla virtual 0x4CF644). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +76 | `lista_menu` | probable |
| +80 | `id_aviso` | probable |

## `menu_lista_de_archivo`

F-0266: Clase base de menus con lista leida de un archivo (tabla virtual 0x4CF644, metodos compartidos por 4 tablas). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `tabla_virtual` | probable |
| +60 | `subpaso` | probable |
| +72 | `fase` | probable |
| +76 | `lista_menu` | probable |
| +86 | `indice_desplazamiento` | probable |

## `carga_objeto_nuevo_fiesta`

F-0266: Carga de un objeto nuevo por fecha festiva (tabla virtual 0x4CF8B4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `subpaso` | probable |
| +72 | `fase` | probable |
| +80 | `elemento_lista` | probable |

## `tarea_arreglo_elementos`

F-0266: Tarea que crea y destruye un arreglo de elementos (tabla virtual 0x4CFB04). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +60 | `arreglo_elementos` | probable |
| +68 | `tiempo_transcurrido` | probable |

## `sprites_escala_unitaria_2`

F-0266: Conjunto de sprites proyectados a escala unitaria (tabla virtual 0x4CFD70). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +32 | `posicion_x` | probable |
| +36 | `posicion_y` | probable |
| +40 | `posicion_z` | probable |
| +44 | `posicion_w` | probable |
| +48 | `arreglo_sprites` | probable |
| +56 | `profundidad_tope` | probable |
| +60 | `distancia_camara` | probable |
| +64 | `progreso_animacion` | probable |
| +72 | `cantidad_elementos` | probable |
| +76 | `escala_tamano` | probable |

## `tarea_tarjeta_memoria`

F-0266: Tarea con varios miembros incrustados que despacha por estado (tabla virtual 0x4CFE54). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +60 | `peticion_tarjeta` | probable |
| +1112 | `ruta_archivo` | probable |
| +1168 | `tipo_tarjeta` | probable |
| +1172 | `tarjeta_formateada` | probable |
| +1176 | `espacio_libre_tarjeta` | probable |
| +1180 | `puerto_tarjeta` | probable |
| +1196 | `estado_operacion` | probable |
| +1200 | `resultado_operacion` | probable |
| +1204 | `tabla_virtual_miembro` | probable |
| +1208 | `peticion_archivo` | probable |
| +1224 | `tabla_virtual_segundo` | probable |
| +1248 | `menu_opciones` | probable |
| +1252 | `ventana_dialogo` | probable |
| +1260 | `bufer_datos_guardado` | probable |
| +1264 | `tabla_lineas_guardada` | probable |
| +1268 | `temporizador_mensaje` | probable |
| +1272 | `paso` | probable |
| +1274 | `paso_anterior` | probable |
| +1276 | `modo_operacion` | probable |
| +1278 | `subpaso` | probable |
| +1280 | `contador_cuadros_mensaje` | probable |
| +1282 | `espera_actual` | probable |
| +1284 | `mensaje_mostrado` | probable |
| +1286 | `indice_archivo` | probable |
| +1290 | `ventana_prestada` | probable |
| +1291 | `pedir_subpaso_cien` | probable |

## `tarea_cuatro_tablas`

F-0266: Tarea con cuatro tablas virtuales (tabla virtual 0x4CFF64). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +72 | `tabla_virtual_cuarta` | probable |

## `anillo_tres_efectos`

F-0266: Anillo con tres ranuras de efectos (tabla virtual 0x4D0150). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2144 | `manejador_efecto` | probable |
| +2152 | `ranuras_efecto` | probable |
| +2156 | `ranuras_anillo` | probable |

## `unidad_con_caja`

F-0266: Unidad del mapa con caja de colision (tabla virtual 0x4D0334). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |

## `tarea_escena_por_pasos`

F-0266: Tarea de escena que avanza por pasos (tabla virtual 0x4D06D4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +64 | `subpaso` | probable |
| +76 | `fundido_pantalla` | probable |
| +80 | `objetivo_camara` | probable |
| +96 | `ojo_camara` | probable |

## `objeto_espera_partes`

F-0266: Objeto que espera a que sus partes esten listas (tabla virtual 0x4D0800). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +36 | `lista_partes` | probable |
| +40 | `cantidad_partes` | probable |

## `estado_tarjeta_memoria`

F-0266: Consulta del estado de la tarjeta de memoria (tabla virtual 0x4D0890). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1132 | `codigo_tarjeta` | probable |
| +1136 | `estado_tarjeta` | probable |
| +1140 | `codigo_error` | probable |

## `menu_treinta_elementos`

F-0266: Menu con treinta elementos que carga con una textura (tabla virtual 0x4D0AA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `bandera_visibles` | probable |
| +16 | `tabla_virtual` | probable |
| +24 | `lista_elementos` | probable |

## `efecto_once_sprites_d`

F-0266: Efecto de escenario con once sprites, variante d (tabla virtual 0x4D0DA0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `grupo_sprites` | probable |

## `particulas_grupo_unico`

F-0266: Efecto de particulas con un solo grupo de partes (tabla virtual 0x4D0E30). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `conjunto_particulas` | probable |

## `anillo_dieciseis_efectos`

F-0266: Anillo con dieciseis ranuras de efectos (tabla virtual 0x4D0E60). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +10672 | `manejador_efecto` | probable |
| +10680 | `ranuras_efecto` | probable |
| +10684 | `ranuras_anillo` | probable |

## `tarea_reemplaza_hijo`

F-0266: Tarea que reemplaza su hijo cuando termina (tabla virtual 0x4D0FA4). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `hijo_actual` | probable |

## `menu_hijos_con_mando`

F-0266: Menu con varios hijos que atiende el mando por estados (tabla virtual 0x4D1094). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `hijo_primero` | probable |
| +64 | `par_de_hijos` | probable |
| +68 | `hijo_tercero` | probable |
| +72 | `estado_menu` | probable |

## `tarea_con_miembro_estado`

F-0266: Tarea con cuatro tablas virtuales y comprobacion de estado (tabla virtual 0x4D1134). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_caja` | probable |
| +36 | `tabla_virtual` | probable |
| +56 | `tabla_virtual_unidad` | probable |
| +72 | `tabla_virtual_cuarta` | probable |
| +104 | `estado` | probable |
| +106 | `tipo_dialogo` | probable |
| +164 | `cursor_lista` | probable |
| +178 | `marca_carga_lista` | probable |
| +180 | `opcion_elegida` | probable |
| +192 | `textura` | probable |

## `particulas_dos_partes_b`

F-0266: Efecto de particulas con dos partes, variante b (tabla virtual 0x4D11E0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `conjunto_particulas` | probable |
| +12 | `bloque_matrices` | probable |

## `texto_dialogo`

F-0266: Texto de dialogo que crea su textura y sprites (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +472 | `cantidad_elementos` | probable |
| +476 | `textura` | probable |
| +480 | `arreglo_sprites` | probable |
| +484 | `arreglo_registros` | probable |

## `sprite_rotado`

F-0266: Sprite cuyos vertices se rotan con seno y coseno (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `centro_x` | probable |
| +36 | `centro_y` | probable |
| +40 | `centro_z` | probable |
| +48 | `sprite_base` | probable |
| +160 | `arreglo_puntos_base` | probable |
| +168 | `cantidad_vertices` | probable |
| +172 | `angulo` | probable |
| +180 | `sprite_ligado` | probable |

## `tabla_ranuras_sprite`

F-0266: Tabla de ranuras de sprite con sus buferes de vertices (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `sprite_base` | probable |
| +160 | `bufer_primero` | probable |
| +164 | `colores_ranuras` | probable |
| +168 | `cantidad_ranuras` | probable |
| +180 | `buferes_paquetes` | probable |

## `lector_cuadro_movimiento`

F-0266: Objeto que obtiene el cuadro de un movimiento (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `datos_movimiento` | probable |

## `marco_caja_sprite`

F-0266: Marco de ejes y punto para construir quads de sprite (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `vertice_tercero` | probable |
| +48 | `normal` | probable |

## `modelo_con_mezcla`

F-0266: Modelo que arranca un movimiento con pistas de mezcla (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +704 | `pistas_mezcla` | probable |
| +880 | `matriz_padre` | probable |
| +916 | `tabla_movimientos` | probable |
| +952 | `entrada_movimiento` | probable |
| +956 | `datos_movimiento` | probable |
| +1532 | `tabla_entradas_mezcla` | probable |
| +1536 | `lista_codigos_mezcla` | probable |
| +1542 | `indice_movimiento` | probable |
| +1544 | `codigo_movimiento` | probable |

## `modelo_seleccion_mezcla`

F-0266: Modelo que elige las entradas de mezcla de movimiento (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +704 | `pistas_mezcla` | probable |
| +916 | `tabla_movimientos` | probable |
| +952 | `entrada_movimiento` | probable |
| +956 | `datos_movimiento` | probable |
| +1532 | `tabla_entradas_mezcla` | probable |
| +1536 | `lista_codigos_mezcla` | probable |
| +1542 | `indice_entrada_mezcla` | probable |
| +1544 | `codigo_movimiento` | probable |

## `grupo_sprites_dialogo`

F-0266: Grupo de sprites de dialogo con sus arreglos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +80 | `tabla_virtual` | probable |
| +100 | `arreglo_tablas_sprite` | probable |

## `tarea_escenario_destruccion`

F-0266: Tarea de escenario que destruye sus miembros y se libera (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_virtual_tablas_modelo` | probable |
| +36 | `tabla_virtual_modelos` | probable |
| +56 | `tabla_virtual_escenario` | probable |
| +304 | `tabla_virtual_ranuras_hijas` | probable |

## `solucion_escena_vec3`

F-0266: Objeto de escena que resuelve con productos punto (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `posicion` | probable |

## `cadena_matrices_nodos`

F-0266: Cadena de matrices para los nodos de una escena (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_primera` | probable |
| +80 | `matriz_segunda` | probable |
| +160 | `vectores_nodos` | probable |
| +304 | `punto_primero` | probable |
| +320 | `punto_segundo` | probable |

## `puntos_transformados_escena`

F-0266: Puntos transformados y origenes de matrices de escena (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +160 | `punto_transformado_1` | probable |
| +176 | `punto_transformado_2` | probable |
| +192 | `punto_transformado_3` | probable |
| +208 | `punto_transformado_4` | probable |
| +224 | `punto_transformado_5` | probable |
| +240 | `punto_transformado_6` | probable |
| +256 | `punto_transformado_7` | probable |
| +272 | `punto_transformado_8` | probable |
| +288 | `eje_x_matriz` | probable |
| +304 | `eje_y_matriz` | probable |
| +320 | `eje_z_matriz` | probable |

## `dialogo_con_pedido_archivo`

F-0266: Dialogo que se destruye junto con su pedido de archivo (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +40 | `tabla_virtual` | probable |
| +44 | `pedido_archivo` | probable |
| +236 | `tabla_virtual_miembro` | probable |

## `objeto_modelo_y_sprite`

F-0266: Objeto con modelo y sprite que se destruye por partes (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `puntero_base_virtual` | probable |
| +8 | `puntero_base_virtual_segundo` | probable |
| +404 | `tabla_virtual_caja_ventana` | probable |
| +436 | `tabla_virtual_base` | probable |
| +704 | `tarea_asociada_modelo` | probable |
| +724 | `tabla_virtual_modelo` | probable |

## `fundido_pantalla`

F-0266: Fundido de pantalla que se actualiza cada cuadro (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `color_destino` | probable |
| +48 | `color_actual` | probable |
| +64 | `sprite_fundido` | probable |
| +72 | `tabla_virtual_sprite` | probable |
| +96 | `sprite_x` | probable |
| +100 | `sprite_y` | probable |
| +304 | `sprite_ancho` | probable |
| +308 | `sprite_alto` | probable |
| +320 | `color_sprite` | probable |
| +368 | `rect_izquierda` | probable |
| +372 | `rect_arriba` | probable |
| +376 | `rect_derecha` | probable |
| +380 | `rect_abajo` | probable |

## `fundido_pantalla_inicio`

F-0266: Fundido de pantalla al arrancar sus colores (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `color_destino` | probable |
| +32 | `color_origen` | probable |
| +48 | `color_actual` | probable |

## `sprites_de_menu`

F-0266: Sprites y texturas de un menu al construirse (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `sprite_primero` | probable |
| +16 | `posicion` | probable |
| +56 | `sprite_segundo` | probable |

## `sprites_de_menu_posicion`

F-0266: Sprites de menu a los que se fija posicion y profundidad (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `sprite_primero` | probable |
| +16 | `posicion` | probable |
| +32 | `color_sprites` | probable |
| +48 | `escala_sprites` | probable |
| +56 | `sprite_segundo` | probable |

## `menu_orden_profundidad`

F-0266: Sprites de menu acomodados segun profundidad (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `posicion_x` | probable |
| +36 | `posicion_y` | probable |

## `menu_entradas_en_angulo`

F-0266: Entradas de menu colocadas por angulo (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +152 | `indice_disposicion` | probable |

## `nodo_menu_rotado`

F-0266: Nodo de menu que arma su rotacion con angulos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1332 | `tabla_entradas` | probable |

## `cinta_de_camara`

F-0266: Cinta de sprites construida mirando a la camara (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +200 | `capacidad_puntos` | probable |
| +204 | `arreglo_puntos` | probable |
| +224 | `cantidad_puntos_usados` | probable |

## `cinta_variante`

F-0266: Variante de la cinta de sprites (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +200 | `cantidad_puntos` | probable |
| +204 | `arreglo_puntos` | probable |
| +208 | `ancho` | probable |

## `malla_de_onda`

F-0266: Cinta de sprites con malla en forma de onda (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +200 | `arreglo_vertices` | probable |

## `efecto_con_archivo`

F-0266: Tarea de efecto que carga y libera su archivo (sin tabla virtual conocida: 5 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `matriz_efecto` | probable |
| +128 | `bufer_archivo` | probable |
| +148 | `registro_colocacion` | probable |
| +156 | `tarea_con_archivo` | probable |
| +164 | `tarea_retenida` | probable |
| +168 | `id_archivo` | probable |
| +172 | `lector_archivo` | probable |
| +188 | `tabla_virtual_lector` | probable |

## `reparto_de_escena`

F-0266: Escena que prepara el movimiento de sus actores (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `cantidad_actores` | probable |

## `escena_efecto_sonido`

F-0266: Corrutina de escena que reproduce un efecto de sonido (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +728 | `banco_sonido` | probable |

## `escena_de_paginas`

F-0266: Escena que muestra paginas por comando (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +160 | `pagina` | probable |

## `carga_imagen_escena`

F-0266: Corrutina que carga una imagen de escena (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `imagen` | probable |
| +16 | `contador_pasos` | probable |
| +370 | `ancho_pedido` | probable |
| +372 | `alto_pedido` | probable |
| +374 | `ancho_imagen` | probable |
| +376 | `alto_imagen` | probable |

## `nodo_escena_por_tramos`

F-0266: Nodo de escena animado por tramos con tiempo (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `nodo_destino` | probable |
| +34 | `contador_pasos` | probable |
| +36 | `limite_pasos` | probable |
| +168 | `tiempo_siguiente_paso` | probable |
| +204 | `posicion_x` | probable |
| +208 | `posicion_y` | probable |
| +224 | `posicion_origen` | probable |
| +240 | `posicion_destino` | probable |
| +256 | `posicion_en_curso` | probable |
| +276 | `escala_x` | probable |
| +280 | `escala_y` | probable |
| +288 | `escala_origen` | probable |
| +304 | `escala_destino` | probable |
| +320 | `escala_en_curso` | probable |
| +348 | `alfa_actual` | probable |
| +352 | `alfa_origen` | probable |
| +356 | `alfa_destino` | probable |
| +368 | `alfa_en_curso` | probable |

## `grupo_sprites_de_escena`

F-0266: Crea un grupo de sprites para una imagen de escena. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +370 | `ancho` | probable |
| +372 | `alto` | probable |

## `datos_nodo_de_escena`

F-0266: Datos de un nodo de escena que liberan sus punteros al destruirse. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `bufer_primero` | probable |
| +8 | `bufer_segundo` | probable |
| +12 | `id_recurso_compartido` | probable |
| +20 | `bufer_cuarto` | probable |
| +28 | `bufer_de_elementos` | probable |
| +378 | `primero_es_prestado` | probable |
| +396 | `indice_ranura_escena` | probable |

## `comando_pagina_quad`

F-0266: Comando de escena que arma el quad de una pagina. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +132 | `puntero_lista_nodos` | probable |
| +1051 | `byte_del_comando` | probable |

## `tarea_carga_de_combate`

F-0266: Carga y descomprime los recursos del combate. (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +68 | `tabla_escenas` | probable |
| +96 | `gestor_nodos_menu` | probable |
| +100 | `tabla_nodos_menu` | probable |
| +104 | `bufer_comprimido` | probable |
| +108 | `archivo_descomprimido` | probable |
| +128 | `particulas_activas` | probable |
| +132 | `fundido_pantalla` | probable |
| +136 | `tiempo_acumulado` | probable |

## `cadena_de_articulaciones`

F-0266: Resuelve un paso de una cadena de articulaciones. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `posicion_x` | probable |
| +20 | `posicion_y` | probable |
| +24 | `posicion_z` | probable |
| +48 | `velocidad_x` | probable |
| +52 | `velocidad_y` | probable |
| +56 | `velocidad_z` | probable |
| +68 | `fraccion_en_cadena` | probable |

## `cadena_de_puntos`

F-0266: Desplaza los puntos de una cadena segun su distancia. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `posicion_x` | probable |
| +20 | `posicion_y` | probable |
| +24 | `posicion_z` | probable |
| +48 | `velocidad_x` | probable |
| +52 | `velocidad_y` | probable |
| +56 | `velocidad_z` | probable |
| +68 | `factor_empuje_xz` | probable |

## `estela_con_gravedad`

F-0266: Estela aleatoria que cae con gravedad. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `tabla_virtual` | probable |
| +176 | `matriz_local` | probable |
| +224 | `posicion` | probable |
| +580 | `tira_de_sprites` | probable |
| +592 | `posicion_punta_x` | probable |
| +596 | `posicion_punta_y` | probable |
| +600 | `posicion_punta_z` | probable |
| +608 | `acumulador_paso` | probable |
| +612 | `tiempo_limite` | probable |
| +616 | `fuerza_al_centro` | probable |

## `emisor_punto_de_estela`

F-0266: Emite un punto aleatorio de una estela. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +580 | `tira_de_sprites` | probable |
| +592 | `punto_emitido` | probable |

## `ajuste_flotante_720`

F-0266: Objeto de escena con un setter de un flotante en 720. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +720 | `duracion_emision` | probable |

## `ajuste_flotante_684`

F-0266: Objeto de escena con un setter de un flotante en 684. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +684 | `intervalo_emision` | probable |

## `particula_quad_aleatoria`

F-0266: Particula que se mueve y escribe un quad en un bufer de sprites. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `posicion_y` | probable |
| +8 | `posicion_z` | probable |
| +16 | `velocidad_x` | probable |
| +20 | `velocidad_y` | probable |
| +24 | `velocidad_z` | probable |
| +32 | `aceleracion_x` | probable |
| +36 | `aceleracion_y` | probable |
| +40 | `aceleracion_z` | probable |
| +48 | `tiempo_de_vida` | probable |
| +52 | `tiempo_transcurrido` | probable |
| +56 | `espera_nueva_aceleracion` | probable |

## `ajuste_flotante_648`

F-0266: Objeto de escena con un setter de un flotante en 648. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +648 | `factor_escala` | probable |

## `direcciones_aleatorias`

F-0266: Efecto que sortea las direcciones de sus puntos. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +672 | `cantidad_puntos` | probable |
| +676 | `arreglo_puntos` | probable |

## `efecto_matrices_movimiento`

F-0266: Efecto que actualiza las matrices de sus partes hijas. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `matriz_mundo` | probable |
| +140 | `arreglo_partes` | probable |
| +160 | `arreglo_hijos` | probable |
| +208 | `cantidad_nodos` | probable |
| +214 | `cantidad_hijos` | probable |
| +216 | `tiempo` | probable |

## `efecto_compuesto_con_carga`

F-0266: Efecto por corrutina que carga datos y arma sus arreglos. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +132 | `objeto_para_hijos` | probable |
| +136 | `arreglo_hijos` | probable |
| +140 | `arreglo_elementos` | probable |
| +144 | `tabla_asignaciones` | probable |
| +160 | `arreglo_copias` | probable |
| +172 | `solicitud_de_carga` | probable |
| +188 | `tabla_virtual_solicitud` | probable |
| +192 | `tabla_desplazamientos` | probable |
| +196 | `base_datos_recursos` | probable |
| +204 | `cantidad_entradas` | probable |
| +208 | `cantidad_elementos` | probable |
| +210 | `cantidad_hijos` | probable |
| +212 | `cantidad_asignaciones` | probable |
| +214 | `cantidad_copias` | probable |

## `modelo_de_luchador_con_aura`

F-0266: Actualiza las partes y el aura del modelo de un luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +886 | `id_personaje` | probable |

## `punto_de_parte_luchador`

F-0266: Transforma un punto de una parte del cuerpo del luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +886 | `identificador_modelo` | probable |
| +3408 | `registros_partes` | probable |

## `bloque_de_vectores_de_efecto`

F-0266: Inicializa vectores de efecto con w igual a uno. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +128 | `tabla_virtual` | probable |

## `ajuste_objeto_asociado`

F-0266: Objeto con un setter de una palabra en 164. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +164 | `luchador_propietario` | probable |

## `reenvio_de_golpe`

F-0266: Reenvia un golpe de efecto a la rutina que lo aplica. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `luchador_primero` | probable |
| +164 | `luchador_calculo_dano` | probable |
| +9456 | `datos_de_golpe` | probable |
| +9564 | `luchador_frenado` | probable |

## `golpe_dano_y_medidor`

F-0266: Aplica el dano y el medidor de un golpe de efecto. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `luchador_emisor` | probable |
| +8 | `luchador_atacante` | probable |
| +12 | `luchador_objetivo` | probable |
| +16 | `matriz_golpe` | probable |
| +80 | `banderas` | probable |

## `golpe_matriz_de_parte`

F-0266: Arma la matriz de la parte del luchador para un golpe. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `luchador_emisor` | probable |
| +8 | `luchador_atacante` | probable |
| +12 | `luchador_objetivo` | probable |
| +16 | `matriz_golpe` | probable |
| +80 | `banderas` | probable |

## `ranura_efecto_con_colision`

F-0266: Ranura de efecto que actualiza su colision y sus sonidos. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `golpe_pendiente` | probable |
| +2 | `impacto_detectado` | probable |
| +4 | `efecto_hijo` | probable |
| +8 | `tiempo` | probable |
| +12 | `tiempo_de_repeticion` | probable |
| +16 | `longitud_actual` | probable |
| +32 | `matriz` | probable |
| +80 | `posicion_inicial` | probable |
| +96 | `colision` | probable |
| +432 | `tabla_virtual_colision` | probable |
| +560 | `punto_local_colision` | probable |
| +576 | `colision_activa` | probable |
| +592 | `estado_golpe` | probable |
| +624 | `punto_impacto` | probable |

## `ranura_efecto_en_parte`

F-0266: Lanza una ranura de efecto en una parte del luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `golpe_pendiente` | probable |
| +2 | `impacto_detectado` | probable |
| +4 | `efecto_hijo` | probable |
| +8 | `tiempo` | probable |
| +12 | `tiempo_de_repeticion` | probable |
| +16 | `longitud_actual` | probable |
| +32 | `matriz` | probable |
| +80 | `posicion_inicial` | probable |
| +96 | `colision` | probable |
| +432 | `tabla_virtual_colision` | probable |
| +560 | `punto_local_colision` | probable |
| +608 | `posicion_golpe` | probable |

## `lanzador_ranuras_de_efecto`

F-0266: Lanza o reemplaza ranuras de efecto al azar o por distancia. (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `luchador` | probable |
| +164 | `objeto_asociado` | probable |
| +176 | `grupo_ranuras` | probable |
| +9552 | `ranura_reemplazable` | probable |

## `ranuras_aleatorias_corrutina`

F-0266: Corrutina que actualiza ranuras de efecto al azar. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8528 | `bandera_activa` | probable |
| +8532 | `tiempo` | probable |
| +8536 | `contador_ranuras` | probable |
| +8544 | `matriz_base` | probable |
| +8608 | `componente_z_vector` | probable |

## `reinicio_de_ranuras`

F-0266: Reinicia el ciclo de ranuras de efecto y sus matrices. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8528 | `bandera_activa` | probable |
| +8532 | `tiempo` | probable |
| +8536 | `contador_ranuras` | probable |
| +8544 | `matriz_base` | probable |
| +8608 | `distancia` | probable |

## `parte_de_grupo_con_estela`

F-0266: Parte de un grupo de efectos que se guia y deja estela. (sin tabla virtual conocida: 4 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `colision` | probable |
| +352 | `tabla_virtual_colision` | probable |
| +480 | `punto_local_colision` | probable |
| +528 | `posicion_anterior` | probable |
| +576 | `tiempo` | probable |
| +592 | `matriz` | probable |
| +640 | `posicion` | probable |
| +656 | `velocidad` | probable |
| +692 | `efecto_al_extinguir` | probable |
| +694 | `efecto_choque_escenario` | probable |
| +704 | `objetivo` | probable |
| +708 | `tiempo_ciclo_guiado` | probable |

## `efecto_parte_grupo_lanzado`

F-0266: Parte de un grupo de efectos que se crea y registra con su golpe. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `golpe` | probable |
| +464 | `clase_golpe` | probable |
| +480 | `punto_local_golpe` | probable |
| +528 | `posicion_golpe` | probable |
| +576 | `tiempo` | probable |
| +592 | `matriz` | probable |
| +640 | `posicion` | probable |
| +656 | `velocidad` | probable |
| +672 | `posicion_inicial` | probable |
| +688 | `luchador` | probable |
| +692 | `efecto_al_golpear` | probable |
| +694 | `efecto_choque_escenario` | probable |
| +704 | `objetivo` | probable |
| +708 | `reloj_guiado` | probable |

## `efecto_parte_grupo_reinicio`

F-0266: Parte de un grupo de efectos cuyos campos y matriz se reinician. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `golpe` | probable |
| +576 | `tiempo` | probable |
| +592 | `matriz` | probable |
| +656 | `velocidad` | probable |
| +672 | `posicion_inicial` | probable |
| +688 | `luchador` | probable |
| +692 | `efecto_al_extinguir` | probable |
| +694 | `efecto_choque_escenario` | probable |
| +704 | `objetivo` | probable |
| +708 | `reloj_guiado` | probable |

## `efecto_ranura_con_sonidos`

F-0266: Ranura de efecto que actualiza su matriz y reproduce sonidos. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `modelo_efecto` | probable |
| +12 | `luchador` | probable |
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +512 | `impactos_golpe` | probable |

## `efecto_ranura_registrado`

F-0266: Ranura de efecto que se registra y fija su matriz. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `modelo_efecto` | probable |
| +12 | `luchador` | probable |
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |

## `efecto_orbita_estela`

F-0266: Efecto que orbita, deja estela y luego avanza con velocidad. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +512 | `impactos_golpe` | probable |
| +576 | `duracion` | probable |
| +580 | `tiempo_fin_impulso` | probable |
| +584 | `tiempo` | probable |
| +592 | `posicion` | probable |
| +608 | `velocidad` | probable |

## `efecto_orbita_lanzado`

F-0266: Efecto de ranura que se crea con duracion, posicion y velocidad. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +576 | `duracion` | probable |
| +580 | `tiempo_fin_impulso` | probable |
| +584 | `tiempo` | probable |
| +592 | `posicion` | probable |
| +608 | `velocidad` | probable |

## `conjunto_reinicio_dano`

F-0266: Conjunto de efectos cuyos campos de dano se reinician. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +800 | `posicion_dano` | probable |
| +820 | `luchador_objetivo` | probable |

## `conjunto_inicio_dano`

F-0266: Conjunto de efectos que prepara el dano sobre un luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +800 | `posicion_dano` | probable |
| +820 | `luchador_objetivo` | probable |

## `entrada_efecto_con_sonidos`

F-0266: Entrada de efecto que avanza, actualiza matriz y suena. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `activo` | probable |
| +8 | `modelo_efecto` | probable |
| +12 | `luchador` | probable |
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +512 | `impactos_golpe` | probable |
| +576 | `tiempo` | probable |
| +592 | `posicion` | probable |
| +608 | `velocidad` | probable |
| +624 | `sonido_comun` | probable |
| +628 | `sonido_banco_2` | probable |

## `entrada_efecto_apuntado`

F-0266: Entrada de efecto lanzada apuntando y con colision. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `activo` | probable |
| +4 | `escala_velocidad` | probable |
| +8 | `modelo_efecto` | probable |
| +12 | `luchador` | probable |
| +16 | `golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +576 | `tiempo` | probable |
| +592 | `posicion` | probable |
| +608 | `velocidad` | probable |

## `entrada_efecto_reinicio`

F-0266: Entrada de efecto cuyos campos se reinician. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `golpe` | probable |
| +576 | `tiempo` | probable |
| +592 | `posicion` | probable |
| +608 | `velocidad` | probable |
| +624 | `sonido_primero` | probable |
| +628 | `sonido_segundo` | probable |

## `entrada_efecto_escenario`

F-0266: Entrada de efecto lanzada en el escenario desde un luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +496 | `marca_contacto_golpe` | probable |
| +576 | `tiempo` | probable |

## `conjunto_efectos_por_estado`

F-0266: Conjunto que crea entradas de efecto segun un estado. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `luchador` | probable |
| +176 | `entrada_ligada` | probable |
| +192 | `entrada_escenario` | probable |

## `conjunto_efectos_corrutina`

F-0266: Conjunto de efectos actualizado por una corrutina. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +178 | `entrada_ligada_activa` | probable |
| +180 | `modelo_ligado` | probable |
| +184 | `tiempo_ligado` | probable |
| +192 | `proyectil_activo` | probable |
| +196 | `modelo_escenario` | probable |
| +208 | `golpe_escenario` | probable |
| +768 | `tiempo_escenario` | probable |
| +784 | `control_dano` | probable |

## `conjunto_efectos_personaje`

F-0266: Conjunto de efectos construido para un personaje. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +168 | `tabla_virtual` | probable |
| +176 | `entrada_ligada` | probable |
| +178 | `entrada_ligada_activa` | probable |
| +180 | `modelo_ligado` | probable |
| +184 | `tiempo_ligado` | probable |
| +192 | `entrada_escenario` | probable |
| +196 | `modelo_escenario` | probable |
| +208 | `golpe_escenario` | probable |
| +768 | `tiempo_escenario` | probable |
| +784 | `control_dano` | probable |
| +800 | `posicion_dano` | probable |
| +820 | `luchador_objetivo` | probable |
| +832 | `entradas_apuntadas` | probable |

## `efecto_partes_temporizadas`

F-0266: Efecto de partes con tiempo que actualiza sus matrices. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo` | probable |
| +12 | `modelo_efecto` | probable |
| +80 | `posicion` | probable |
| +96 | `angulo_giro` | probable |
| +112 | `golpe` | probable |
| +448 | `tabla_virtual_golpe` | probable |
| +576 | `desplazamiento_golpe` | probable |
| +608 | `impactos_golpe` | probable |
| +676 | `sonido_comun` | probable |
| +680 | `sonido_banco_2` | probable |

## `efecto_seis_partes_lanzado`

F-0266: Efecto de seis partes que se crea con colision. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `modelo_efecto` | probable |
| +16 | `luchador` | probable |
| +32 | `matriz` | probable |
| +96 | `rumbo` | probable |
| +112 | `golpe` | probable |
| +576 | `desplazamiento_golpe` | probable |
| +672 | `identificador_efecto` | probable |

## `efecto_seis_partes_escalado`

F-0266: Efecto de seis partes que cambia de escala y suena. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo_restante` | probable |
| +8 | `acumulador_golpe` | probable |
| +12 | `intervalo_golpe` | probable |
| +16 | `fase` | probable |
| +20 | `modelo_efecto` | probable |
| +24 | `luchador` | probable |
| +32 | `matriz` | probable |
| +80 | `posicion` | probable |
| +96 | `longitud` | probable |
| +112 | `golpe` | probable |
| +448 | `tabla_virtual_golpe` | probable |
| +576 | `desplazamiento_golpe` | probable |
| +592 | `golpe_activo` | probable |
| +608 | `impactos_golpe` | probable |
| +676 | `velocidad_longitud` | probable |
| +680 | `longitud_para_modelo` | probable |
| +684 | `sonido_comun` | probable |
| +688 | `sonido_banco_2` | probable |

## `efecto_colision_en_hueso`

F-0266: Efecto con colision creado en un nodo hijo del luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tiempo` | probable |
| +16 | `fase` | probable |
| +20 | `modelo_efecto` | probable |
| +24 | `luchador` | probable |
| +32 | `matriz` | probable |
| +80 | `posicion` | probable |
| +96 | `longitud` | probable |
| +112 | `golpe` | probable |
| +448 | `tabla_virtual_golpe` | probable |
| +560 | `clase_golpe` | probable |
| +576 | `desplazamiento_golpe` | probable |
| +624 | `posicion_golpe` | probable |
| +672 | `identificador_efecto` | probable |
| +680 | `longitud_para_modelo` | probable |

## `cadena_nodos_modelo`

F-0266: Cadena de nodos que se orienta entre dos partes de un modelo. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `indice_parte_inicio` | probable |
| +6 | `indice_parte_fin` | probable |
| +16 | `nodo_raiz` | probable |

## `efecto_tres_matrices`

F-0266: Efecto que actualiza tres matrices rotadas. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `tiempo_restante` | probable |
| +20 | `modelo_efecto` | probable |
| +24 | `luchador` | probable |
| +32 | `golpe` | probable |
| +368 | `tabla_virtual_golpe` | probable |
| +496 | `desplazamiento_golpe` | probable |
| +592 | `matriz` | probable |
| +640 | `posicion` | probable |
| +656 | `velocidad` | probable |

## `efecto_apuntado_con_golpe`

F-0266: Efecto lanzado apuntando desde un luchador con golpe. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `modelo_efecto` | probable |
| +24 | `luchador` | probable |
| +32 | `golpe` | probable |
| +368 | `tabla_virtual_golpe` | probable |
| +496 | `desplazamiento_golpe` | probable |
| +592 | `matriz_orientacion` | probable |
| +640 | `posicion` | probable |
| +656 | `velocidad` | probable |

## `modelo_carga_partes`

F-0266: Modelo que carga un archivo y construye sus objetos de partes. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `nodo_padre_primero` | probable |
| +44 | `tabla_virtual_primeras` | probable |
| +800 | `nodo_padre_segundo` | probable |
| +812 | `tabla_virtual_segundas` | probable |

## `modelo_busqueda_partes`

F-0266: Modelo que busca sus partes y construye objetos con ellas. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `nodo_padre_primero` | probable |
| +44 | `tabla_virtual_primeras` | probable |
| +800 | `nodo_padre_segundo` | probable |
| +812 | `tabla_virtual_segundas` | probable |

## `efecto_grupo_con_sonidos`

F-0266: Ranura de grupo que actualiza matrices y sonidos. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +528 | `posicion_golpe` | probable |
| +576 | `duracion` | probable |
| +580 | `tiempo` | probable |
| +640 | `posicion` | probable |
| +656 | `velocidad` | probable |

## `efecto_golpe_desde_luchador`

F-0266: Ranura de efecto que crea un golpe desde un luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `golpe` | probable |
| +464 | `clase_golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +528 | `posicion_golpe` | probable |
| +592 | `matriz` | probable |
| +640 | `posicion` | probable |
| +656 | `velocidad` | probable |

## `proyectil_matriz_escalada`

F-0266: Proyectil que calcula su matriz con escala. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `matriz` | probable |
| +64 | `posicion` | probable |
| +80 | `velocidad` | probable |

## `proyectil_lee_origen`

F-0266: Proyectil que toma su origen de una matriz. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz` | probable |
| +64 | `posicion` | probable |
| +80 | `velocidad` | probable |

## `efecto_colision_registrada`

F-0266: Ranura de efecto que registra colision y matriz. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +496 | `marca_contacto_golpe` | probable |
| +576 | `tiempo` | probable |
| +592 | `matriz` | probable |
| +640 | `posicion` | probable |
| +656 | `luchador` | probable |

## `efecto_grupo_creciente`

F-0266: Ranura de grupo que crece con el tiempo y suena. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +480 | `vector_local_golpe` | probable |
| +576 | `tiempo` | probable |
| +592 | `matriz_efecto` | probable |
| +656 | `velocidad` | probable |

## `efecto_golpe_escalado`

F-0266: Ranura de efecto que crea un golpe escalado. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_efecto` | probable |
| +16 | `golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +576 | `tiempo` | probable |
| +592 | `matriz` | probable |
| +640 | `posicion` | probable |
| +656 | `velocidad` | probable |

## `control_conjunto_ranuras`

F-0266: Conjunto de ranuras de efecto manejado por una corrutina. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `luchador` | probable |
| +1536 | `ranura_con_colision` | probable |
| +13744 | `ranura_objeto_reemplazable` | probable |

## `conjunto_ranuras_personaje`

F-0266: Conjunto de ranuras de efecto construido para un personaje. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +168 | `tabla_virtual` | probable |
| +192 | `par_de_ranuras_golpe` | probable |
| +1536 | `ranura_con_colision_activa` | probable |
| +1552 | `golpe_ranura` | probable |
| +2128 | `matriz_ranura` | probable |
| +2992 | `partes_de_grupo` | probable |
| +13744 | `ranura_objeto_reemplazable` | probable |

## `parte_efecto_temporizada`

F-0266: Parte de efecto con golpe que vive hasta agotar sus tiempos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `efecto_en_tabla` | probable |
| +8 | `tiempo` | probable |
| +12 | `tiempo_limite` | probable |
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +496 | `golpe_marcado` | probable |
| +512 | `impactos_golpe` | probable |
| +640 | `efecto_visual` | probable |

## `parte_efecto_entre_matrices`

F-0266: Parte de efecto creada entre dos matrices (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `dueno_efecto` | probable |
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +464 | `codigo_golpe` | probable |
| +480 | `vector_local_golpe` | probable |
| +496 | `golpe_marcado` | probable |
| +576 | `matriz_orientacion` | probable |
| +592 | `matriz_fila_1` | probable |
| +608 | `matriz_fila_2` | probable |
| +624 | `matriz_fila_3` | probable |
| +640 | `efecto_visual` | probable |

## `parte_efecto_perseguidora`

F-0266: Parte de efecto que persigue al objetivo y suena (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `fundido_tardio` | probable |
| +4 | `tiempo` | probable |
| +8 | `efecto_visual` | probable |
| +12 | `luchador_objetivo` | probable |
| +16 | `posicion_objetivo` | probable |
| +32 | `posicion` | probable |
| +36 | `posicion_y` | probable |
| +40 | `posicion_z` | probable |
| +48 | `velocidad` | probable |
| +52 | `velocidad_y` | probable |
| +56 | `velocidad_z` | probable |
| +64 | `golpe` | probable |
| +400 | `tabla_virtual_golpe` | probable |
| +528 | `vector_local_golpe` | probable |
| +576 | `posicion_golpe` | probable |
| +624 | `sonido_comun` | probable |
| +628 | `sonido_banco_2` | probable |

## `parte_efecto_azar`

F-0266: Parte de efecto lanzada en direccion aleatoria (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `lanzamiento_directo` | probable |
| +4 | `tiempo` | probable |
| +8 | `efecto_visual` | probable |
| +12 | `luchador_objetivo` | probable |
| +16 | `posicion_objetivo` | probable |
| +24 | `posicion_objetivo_z` | probable |
| +32 | `posicion` | probable |
| +40 | `posicion_z` | probable |
| +48 | `velocidad` | probable |
| +52 | `velocidad_y` | probable |
| +56 | `velocidad_z` | probable |
| +60 | `velocidad_w` | probable |
| +64 | `golpe` | probable |
| +512 | `codigo_golpe` | probable |
| +528 | `vector_local_golpe` | probable |
| +576 | `posicion_golpe` | probable |

## `parte_efecto_reinicio`

F-0266: Parte de efecto cuyos vectores y sonidos se reinician (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `posicion_objetivo` | probable |
| +32 | `posicion` | probable |
| +48 | `velocidad` | probable |
| +64 | `golpe` | probable |
| +624 | `sonido_primero` | probable |
| +628 | `sonido_segundo` | probable |

## `conjunto_partes_golpe`

F-0266: Conjunto de partes que carga datos de golpe desde u16 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `activo` | probable |
| +20 | `objeto_origen` | probable |
| +32 | `posicion_origen` | probable |
| +10320 | `datos_golpe` | probable |
| +10368 | `vector_datos_golpe` | probable |

## `arreglo_partes_efecto`

F-0266: Arreglos de partes que se reinician entrada por entrada (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `posicion_origen` | probable |
| +10320 | `datos_golpe` | probable |

## `entrada_efecto_caida`

F-0266: Entrada de efecto que cae girando y suena (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `luchador` | probable |
| +8 | `efecto_visual` | probable |
| +16 | `matriz_orientacion` | probable |
| +64 | `posicion` | probable |
| +80 | `direccion_caida` | probable |
| +96 | `golpe` | probable |
| +432 | `tabla_virtual_golpe` | probable |
| +560 | `vector_local_golpe` | probable |
| +576 | `golpe_activo` | probable |
| +592 | `estado_golpe` | probable |
| +608 | `posicion_previa_golpe` | probable |
| +656 | `distancia_caida` | probable |
| +660 | `velocidad_caida` | probable |
| +664 | `cuenta_atras_activa` | probable |
| +668 | `cuenta_atras` | probable |

## `entrada_efecto_golpe`

F-0266: Entrada de efecto que registra un golpe del luchador (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `luchador` | probable |
| +8 | `efecto_visual` | probable |
| +16 | `matriz_orientacion` | probable |
| +32 | `matriz_fila_1` | probable |
| +48 | `matriz_fila_2` | probable |
| +64 | `posicion` | probable |
| +80 | `direccion` | probable |
| +96 | `golpe` | probable |
| +432 | `tabla_virtual_golpe` | probable |
| +560 | `vector_local_golpe` | probable |
| +608 | `posicion_previa_golpe` | probable |
| +656 | `distancia_recorrida` | probable |
| +660 | `rapidez` | probable |
| +664 | `cuenta_atras_activa` | probable |
| +668 | `cuenta_atras` | probable |

## `efecto_dispersion_entradas`

F-0266: Siete entradas de efecto repartidas al azar (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4704 | `activo` | probable |
| +4708 | `indice_entrada` | probable |
| +4712 | `tiempo` | probable |
| +4720 | `matriz_origen` | probable |
| +4784 | `personaje` | probable |
| +4800 | `datos_golpe` | probable |

## `efecto_entradas_reinicio`

F-0266: Inicio y reinicio de las entradas y sus datos de golpe (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4704 | `activo` | probable |
| +4708 | `indice_entrada` | probable |
| +4712 | `tiempo` | probable |
| +4720 | `matriz_origen` | probable |
| +4736 | `matriz_origen_fila_1` | probable |
| +4752 | `matriz_origen_fila_2` | probable |
| +4768 | `matriz_origen_fila_3` | probable |
| +4784 | `personaje` | probable |
| +4800 | `datos_golpe` | probable |
| +4848 | `vector_datos_golpe` | probable |

## `ranuras_efecto_origen`

F-0266: Ranuras de efecto iniciadas desde un origen escalado (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `matriz_origen` | probable |
| +48 | `matriz_origen_fila_1` | probable |
| +64 | `matriz_origen_fila_2` | probable |
| +80 | `matriz_origen_fila_3` | probable |
| +96 | `matriz_actual` | probable |
| +112 | `matriz_actual_fila_1` | probable |
| +128 | `matriz_actual_fila_2` | probable |
| +144 | `matriz_actual_fila_3` | probable |

## `ranura_efecto_movil`

F-0266: Ranura de efecto que avanza su matriz y suena (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `golpe` | probable |
| +352 | `tabla_virtual_golpe` | probable |
| +480 | `desplazamiento_golpe` | probable |
| +512 | `estado_golpe` | probable |
| +528 | `posicion_previa_golpe` | probable |
| +576 | `velocidad` | probable |
| +580 | `velocidad_y` | probable |
| +584 | `velocidad_z` | probable |
| +592 | `posicion` | probable |
| +596 | `posicion_y` | probable |
| +600 | `posicion_z` | probable |
| +608 | `matriz_orientacion` | probable |
| +624 | `matriz_fila_1` | probable |
| +640 | `matriz_fila_2` | probable |
| +656 | `matriz_fila_3` | probable |
| +672 | `sonido_comun` | probable |
| +676 | `sonido_banco_2` | probable |

## `ranura_efecto_azar`

F-0266: Ranura de efecto lanzada al azar con golpe (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `golpe` | probable |
| +464 | `clase_golpe` | probable |
| +480 | `vector_local_golpe` | probable |
| +528 | `posicion_golpe` | probable |
| +576 | `velocidad` | probable |
| +588 | `velocidad_w` | probable |
| +592 | `posicion` | probable |
| +608 | `matriz_orientacion` | probable |
| +624 | `matriz_fila_1` | probable |
| +640 | `matriz_fila_2` | probable |
| +656 | `matriz_fila_3` | probable |

## `ranura_efecto_reinicio`

F-0266: Ranura de efecto cuyos campos y matriz se reinician (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `golpe` | probable |
| +576 | `velocidad` | probable |
| +592 | `posicion` | probable |
| +608 | `matriz_orientacion` | probable |
| +672 | `sonido_primero` | probable |
| +676 | `sonido_segundo` | probable |

## `conjunto_efecto_20_ranuras`

F-0266: Constructor de efecto de personaje con 20 ranuras (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +168 | `tabla_virtual` | probable |
| +176 | `conjunto_ranuras` | probable |
| +14096 | `ranura_extra` | probable |
| +14112 | `golpe_ranura_extra` | probable |
| +14672 | `velocidad_ranura_extra` | probable |
| +14688 | `posicion_ranura_extra` | probable |
| +14704 | `matriz_ranura_extra` | probable |
| +14768 | `sonido_primero` | probable |
| +14772 | `sonido_segundo` | probable |
| +14792 | `registro_ocho_ranuras` | probable |
| +14796 | `almacen_efectos` | probable |

## `ranura_triple_impacto`

F-0266: Ranura de efecto triple con sonidos de impacto (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `segunda_fase` | probable |
| +4 | `tiempo_retardo` | probable |
| +16 | `posicion` | probable |
| +20 | `posicion_y` | probable |
| +24 | `posicion_z` | probable |
| +48 | `golpe` | probable |
| +384 | `tabla_virtual_golpe` | probable |
| +512 | `vector_local_golpe` | probable |
| +528 | `golpe_activo` | probable |
| +544 | `estado_golpe` | probable |
| +560 | `posicion_golpe` | probable |

## `ranura_triple_escenario`

F-0266: Ranura triple que crea un golpe sobre el escenario (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo` | probable |
| +16 | `posicion` | probable |
| +20 | `posicion_y` | probable |
| +24 | `posicion_z` | probable |
| +48 | `golpe` | probable |
| +496 | `codigo_golpe` | probable |
| +512 | `vector_local_golpe` | probable |
| +528 | `golpe_marcado` | probable |
| +544 | `impactos_golpe` | probable |
| +560 | `posicion_golpe` | probable |

## `conjunto_efecto_arreglos`

F-0266: Constructor de efecto de personaje con arreglos grandes (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +168 | `tabla_virtual` | probable |
| +176 | `arreglo_ranuras_golpe` | probable |

## `conjunto_efecto_pequeno`

F-0266: Constructor por pasos de un efecto pequeno (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +168 | `tabla_virtual` | probable |
| +188 | `registro_ocho_ranuras` | probable |
| +192 | `almacen_efectos` | probable |

## `efecto_principal_caida`

F-0266: Efecto principal que cae y suena (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo` | probable |
| +8 | `efecto_visual` | probable |
| +16 | `matriz_orientacion` | probable |
| +32 | `matriz_fila_1` | probable |
| +48 | `matriz_fila_2` | probable |
| +64 | `matriz_fila_3` | probable |
| +80 | `posicion_referencia` | probable |
| +84 | `posicion_referencia_y` | probable |
| +88 | `posicion_referencia_z` | probable |
| +96 | `direccion_lanzamiento` | probable |
| +104 | `velocidad_z` | probable |
| +112 | `golpe` | probable |
| +448 | `tabla_virtual_golpe` | probable |
| +576 | `vector_local_golpe` | probable |
| +624 | `posicion_golpe` | probable |

## `efecto_principal_lanzado`

F-0266: Efecto principal que lanza un golpe hacia el luchador (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo` | probable |
| +8 | `efecto_visual` | probable |
| +16 | `matriz_orientacion` | probable |
| +32 | `matriz_fila_1` | probable |
| +48 | `matriz_fila_2` | probable |
| +64 | `matriz_fila_3` | probable |
| +80 | `posicion_referencia` | probable |
| +96 | `direccion_lanzamiento` | probable |
| +112 | `golpe` | probable |
| +448 | `tabla_virtual_golpe` | probable |
| +560 | `codigo_golpe` | probable |
| +576 | `vector_local_golpe` | probable |
| +624 | `posicion_golpe` | probable |

## `objeto_fija_valor`

F-0266: Objeto al que se le asigna un valor en 64 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `datos_animacion` | probable |

## `objeto_borra_valor`

F-0266: Objeto al que se le pone a cero el valor en 64 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `datos_animacion` | probable |

## `objeto_limpia_valor`

F-0266: Objeto al que se le pone a cero una palabra en 324 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +324 | `valor_reiniciable` | probable |

## `escena_ejes_cruzados`

F-0266: Calcula un eje normalizado y su producto cruz (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +496 | `eje_entrada` | probable |
| +512 | `eje_cruzado` | probable |

## `menu_desde_estado_juego`

F-0266: Menu que se arma segun el estado del juego (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `objeto_hijo` | probable |

## `modelo_busca_parte`

F-0266: Modelo de escena que guarda la matriz de una parte (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +288 | `nodo_modelo` | probable |
| +880 | `matriz_parte` | probable |
| +896 | `matriz_parte_fila_1` | probable |
| +912 | `matriz_parte_fila_2` | probable |
| +928 | `matriz_parte_fila_3` | probable |

## `panel_seleccion_modo`

F-0266: Panel de seleccion de modo con paneles y texto (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `conjunto_sprites` | probable |
| +8 | `sprites_paneles` | probable |
| +20 | `estado` | probable |
| +24 | `progreso_fundido` | probable |
| +28 | `temporizador_estado` | probable |
| +32 | `sentido_retroceso` | probable |
| +36 | `fase_ciclo` | probable |
| +40 | `opcion_elegida` | probable |
| +44 | `cantidad_opciones` | probable |
| +52 | `ventana_texto` | probable |
| +60 | `icono_animado` | probable |
| +84 | `base_tabla_opciones` | probable |
| +88 | `mensaje_mostrado` | probable |
| +89 | `sonido_reproducido` | probable |

## `intro_modo_secuencia`

F-0266: Estados de la intro del menu de modo con dos sistemas de particulas (sin tabla virtual conocida: 4 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `origen_x` | probable |
| +20 | `origen_y` | probable |
| +24 | `origen_z` | probable |
| +68 | `particulas_b` | probable |
| +72 | `cantidad_particulas_b` | probable |
| +80 | `sprites_particulas_b` | probable |
| +84 | `particulas_a` | probable |
| +88 | `cantidad_particulas_a` | probable |
| +96 | `sprites_particulas_a` | probable |
| +116 | `contador_pasos` | probable |
| +124 | `estado_secuencia` | probable |

## `intro_modo_construccion`

F-0266: Construccion de submenus y sprites de la intro del menu de modo (sin tabla virtual conocida: 4 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `posicion` | probable |
| +100 | `arreglo_submenus` | probable |
| +108 | `capa_sprites` | probable |
| +116 | `contador_pasos` | probable |
| +124 | `estado_secuencia` | probable |
| +126 | `contador_avance` | probable |

## `menu_seleccion_modo_anillo`

F-0266: Seleccion de modo con anillo de modelos y particulas (sin tabla virtual conocida: 5 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modelo_desbloqueado` | probable |
| +8 | `datos_movimiento` | probable |
| +12 | `modelo_bloqueado` | probable |
| +16 | `modelo_ranura_0` | probable |
| +20 | `modelo_ranura_1` | probable |
| +24 | `modelo_ranura_2` | probable |
| +28 | `modelo_ranura_3` | probable |
| +32 | `modelo_ranura_4` | probable |
| +36 | `modelo_ranura_5` | probable |
| +40 | `modelo_ranura_6` | probable |
| +44 | `modelo_ranura_7` | probable |
| +48 | `modelo_ranura_8` | probable |
| +52 | `modelo_ranura_9` | probable |
| +56 | `modelo_ranura_10` | probable |
| +60 | `modelo_ranura_11` | probable |
| +64 | `modelo_ranura_12` | probable |
| +176 | `tabla_movimientos` | probable |
| +180 | `indice_propio` | probable |
| +184 | `angulo_anillo` | probable |
| +192 | `indice_seleccionado` | probable |
| +204 | `angulo_nodos` | probable |
| +208 | `posicion_base` | probable |
| +224 | `posicion_actual` | probable |
| +228 | `posicion_actual_y` | probable |
| +232 | `posicion_actual_z` | probable |
| +240 | `desbloqueado` | probable |
| +244 | `animador_1` | probable |
| +248 | `tabla_virtual_animador_1` | probable |
| +252 | `animador_2` | probable |
| +256 | `tabla_virtual_animador_2` | probable |
| +260 | `animar_modelos` | probable |
| +264 | `paso` | probable |
| +272 | `animacion_giro` | probable |
| +288 | `giro_animado_x` | probable |
| +292 | `giro_animado_y` | probable |
| +296 | `giro_animado_z` | probable |
| +356 | `sprites_particulas` | probable |
| +360 | `cantidad_particulas` | probable |
| +364 | `particulas` | probable |
| +368 | `tiempo_emision` | probable |
| +369 | `emitir_particulas` | probable |
| +372 | `velocidad_particulas` | probable |
| +376 | `tiempo_espera` | probable |
| +380 | `intro_modo` | probable |

## `camara_menu_con_control`

F-0266: Camara de menu movida por el control con animaciones de punto y color (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `camara` | probable |
| +12 | `nodo_movido_1` | probable |
| +24 | `nodo_movido_2` | probable |
| +28 | `nodo_movido_3` | probable |
| +32 | `nodo_movido_4` | probable |
| +36 | `nodo_movido_5` | probable |
| +92 | `angulo_giro_1` | probable |
| +96 | `tabla_virtual_animador_1` | probable |
| +100 | `angulo_giro_2` | probable |
| +104 | `tabla_virtual_animador_2` | probable |
| +108 | `angulo_giro_3` | probable |
| +112 | `tabla_virtual_animador_3` | probable |
| +128 | `posicion_camara_base` | probable |
| +144 | `objetivo_camara_base` | probable |
| +160 | `animacion_posicion_camara` | probable |
| +176 | `posicion_camara_animada` | probable |
| +240 | `animacion_objetivo_camara` | probable |
| +256 | `objetivo_camara_animado` | probable |
| +260 | `objetivo_camara_animado_y` | probable |
| +264 | `objetivo_camara_animado_z` | probable |
| +328 | `paso` | probable |

## `escena_menu_capas`

F-0266: Construye las capas y modelos de una escena de menu (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `modelo_primero` | probable |
| +32 | `modelo_segundo` | probable |
| +36 | `modelo_tercero` | probable |
| +92 | `animador_1` | probable |
| +96 | `tabla_virtual_animador_1` | probable |
| +100 | `animador_2` | probable |
| +104 | `tabla_virtual_animador_2` | probable |
| +108 | `animador_3` | probable |
| +112 | `tabla_virtual_animador_3` | probable |
| +116 | `sprite_fundido` | probable |
| +328 | `paso` | probable |

## `efecto_temblor_matrices`

F-0266: Calcula transformaciones con temblor para las piezas de un efecto (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `desplazamiento_x` | probable |
| +36 | `desplazamiento_y` | probable |
| +40 | `desplazamiento_z` | probable |
| +48 | `velocidad_x` | probable |
| +52 | `velocidad_y` | probable |
| +56 | `velocidad_z` | probable |
| +96 | `amortiguacion` | probable |
| +120 | `cantidad_piezas` | probable |
| +122 | `banderas` | probable |

## `efecto_copia_matrices`

F-0266: Copia matrices de las entradas de un efecto (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +96 | `vector_base` | probable |

## `colocacion_luchador`

F-0266: Matriz y movimiento con que se reinicia un luchador (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_fila_1` | probable |
| +32 | `matriz_fila_2` | probable |
| +48 | `matriz_fila_3` | probable |
| +64 | `id_movimiento` | probable |

## `efecto_piezas_rotas`

F-0266: Lanza piezas rotadas con azar y sonido (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `estado` | probable |
| +4 | `escenario` | probable |
| +16 | `id_grupo` | probable |
| +18 | `id_grupo_secundario` | probable |
| +112 | `efecto_de_caida` | probable |
| +128 | `velocidad` | probable |
| +132 | `velocidad_y` | probable |
| +136 | `velocidad_z` | probable |
| +144 | `aceleracion` | probable |
| +152 | `aceleracion_z` | probable |
| +160 | `giro_x` | probable |
| +168 | `giro_z` | probable |
| +192 | `tiempo_restante` | probable |

## `escenario_rotura_piezas`

F-0266: Rompe piezas de un grupo del escenario con movimiento al azar (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `escenario` | probable |
| +16 | `id_grupo` | probable |
| +18 | `id_grupo_secundario` | probable |
| +128 | `velocidad` | probable |
| +144 | `aceleracion` | probable |
| +148 | `aceleracion_y` | probable |
| +152 | `aceleracion_z` | probable |
| +192 | `tiempo_restante` | probable |

## `pieza_escenario_inicial`

F-0266: Inicia matriz y vectores de una entrada del escenario (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `banderas` | probable |
| +4 | `escenario` | probable |
| +16 | `id_grupo` | probable |
| +18 | `id_grupo_secundario` | probable |
| +32 | `matriz_fila_0` | probable |
| +48 | `matriz_fila_1` | probable |
| +64 | `matriz_fila_2` | probable |
| +80 | `matriz_fila_3` | probable |

## `colision_matriz_primera`

F-0266: Prueba de forma de colision, primera variante con matriz (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `posicion` | probable |
| +144 | `radio` | probable |
| +336 | `tabla_virtual` | probable |
| +528 | `punto_contacto` | probable |

## `colision_matriz_segunda`

F-0266: Prueba de forma de colision, segunda variante con matriz (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `posicion` | probable |
| +336 | `tabla_virtual` | probable |
| +512 | `posicion_anterior` | probable |
| +528 | `punto_contacto` | probable |

## `caja_colision_puntos`

F-0266: Recibe la caja de colision armada al transformar puntos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `vertice_segundo` | probable |
| +32 | `vertice_tercero` | probable |
| +48 | `normal_caja` | probable |

## `colision_par_puntos`

F-0266: Prueba de colision entre dos formas con puntos de matriz (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `posicion` | probable |
| +144 | `radio` | probable |
| +336 | `tabla_virtual` | probable |
| +512 | `posicion_anterior` | probable |
| +528 | `punto_contacto` | probable |

## `objeto_golpe`

F-0266: Objeto de golpe que se inicia junto con su estado de ataque (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_primera` | probable |
| +80 | `matriz_segunda` | probable |
| +336 | `tabla_virtual` | probable |
| +352 | `bandera_ataque_activo` | probable |
| +368 | `estado_ataque` | probable |
| +464 | `desplazamiento_efecto` | probable |
| +480 | `efecto_activo` | probable |
| +484 | `luchador_propio` | probable |
| +488 | `luchador_que_toco` | probable |
| +492 | `indice_parte` | probable |
| +496 | `clase` | probable |
| +502 | `codigo_reaccion` | probable |
| +504 | `codigo_reaccion_aerea` | probable |
| +508 | `contacto_pendiente` | probable |
| +512 | `posicion_anterior` | probable |
| +528 | `punto_contacto` | probable |

## `objeto_golpe_reinicio`

F-0266: Reinicia campos y estado de ataque de un objeto de golpe (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +368 | `estado_ataque` | probable |
| +464 | `desplazamiento_efecto` | probable |

## `escenario_elementos`

F-0266: Escenario que reserva e inicia sus elementos y los enlaza. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +308 | `cuenta_elementos` | probable |
| +312 | `tabla_nodos` | probable |
| +332 | `cuenta_entradas_con_nombre` | probable |
| +336 | `tabla_entradas_con_nombre` | probable |
| +480 | `elementos` | probable |

## `pantalla_logo_aviso`

F-0266: Pantalla de titulo que carga el logo y el aviso. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `tarea_hija` | probable |
| +64 | `conjunto_recursos` | probable |
| +68 | `par_texturas` | probable |
| +72 | `arreglo_texturas` | probable |
| +76 | `tipo_tarea_hija` | probable |

## `bufer_sonido`

F-0266: Bufer de sonido que copia cabeceras de bloque y despierta hilos. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +168 | `hilo_a_despertar` | probable |
| +908 | `puntero_bloque_origen` | probable |
| +1024 | `cabecera_bloque` | probable |
| +1026 | `cabecera_bloque_marca` | probable |

## `decodificador_audio`

F-0266: Estado de un flujo de audio al leer su cabecera. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `estado` | probable |
| +13 | `bits_por_muestra` | probable |
| +14 | `numero_canales` | probable |
| +80 | `numero_canales_copia` | probable |
| +156 | `es_de_8_bits` | probable |

## `decodificador_adx_ab`

F-0266: Flujo de audio que decodifican las variantes a y b segun su modo (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `estado` | probable |
| +8 | `decodificador` | probable |
| +14 | `cantidad_canales` | probable |
| +72 | `bloque_salida` | probable |
| +104 | `posicion_escritura` | probable |
| +108 | `espacio_libre` | probable |
| +112 | `salida_pedir_buffer` | probable |
| +120 | `funcion_pedir_buffer` | probable |
| +124 | `contexto_pedir_buffer` | probable |
| +128 | `funcion_avisar_escrito` | probable |
| +132 | `contexto_avisar_escrito` | probable |
| +144 | `muestras_decodificadas` | probable |
| +148 | `bytes_decodificados` | probable |

## `cabecera_flujo_adx`

F-0266: Flujo de audio que recibe los datos leidos de la cabecera (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `tipo_codificacion` | probable |
| +13 | `bits_por_muestra` | probable |
| +14 | `cantidad_canales` | probable |
| +15 | `tamano_bloque` | probable |

## `decodificador_adx_c`

F-0266: Flujo de audio que decodifica la variante c (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `fase_decodificacion` | probable |
| +8 | `decodificador` | probable |
| +14 | `cantidad_canales` | probable |
| +72 | `info_decodificacion` | probable |
| +104 | `posicion_escritura` | probable |
| +108 | `espacio_libre` | probable |
| +120 | `funcion_pedir_buffer` | probable |
| +124 | `contexto_pedir_buffer` | probable |
| +128 | `funcion_avisar_escrito` | probable |
| +132 | `contexto_avisar_escrito` | probable |
| +144 | `muestras_decodificadas` | probable |
| +148 | `bytes_decodificados` | probable |

## `decodificador_adx_d`

F-0266: Flujo de audio que decodifica la variante d (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `fase_decodificacion` | probable |
| +8 | `decodificador` | probable |
| +14 | `cantidad_canales` | probable |
| +72 | `info_decodificacion` | probable |
| +104 | `posicion_escritura` | probable |
| +108 | `espacio_libre` | probable |
| +120 | `funcion_pedir_buffer` | probable |
| +124 | `contexto_pedir_buffer` | probable |
| +128 | `funcion_avisar_escrito` | probable |
| +132 | `contexto_avisar_escrito` | probable |
| +144 | `muestras_decodificadas` | probable |
| +148 | `bytes_decodificados` | probable |

## `decodificador_adx_e`

F-0266: Flujo de audio que decodifica la variante e (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `fase_decodificacion` | probable |
| +8 | `decodificador` | probable |
| +14 | `cantidad_canales` | probable |
| +72 | `info_decodificacion` | probable |
| +104 | `posicion_escritura` | probable |
| +108 | `espacio_libre` | probable |
| +120 | `funcion_pedir_buffer` | probable |
| +124 | `contexto_pedir_buffer` | probable |
| +128 | `funcion_avisar_escrito` | probable |
| +132 | `contexto_avisar_escrito` | probable |
| +144 | `muestras_decodificadas` | probable |
| +148 | `bytes_decodificados` | probable |

## `gestor_flujos_destruccion`

F-0266: Gestor de flujos al destruirse, restaura tablas virtuales (sin tabla virtual conocida: 4 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +84 | `tabla_virtual_secundaria` | probable |
| +88 | `tabla_virtual_terciaria` | probable |
| +144 | `tabla_virtual_cuarta` | probable |
| +148 | `tabla_virtual_quinta` | probable |

## `gestor_flujos_construccion`

F-0266: Gestor de flujos al construirse, instala tablas virtuales (sin tabla virtual conocida: 5 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +84 | `tabla_virtual_secundaria` | probable |
| +88 | `tabla_virtual_terciaria` | probable |
| +144 | `tabla_virtual_cuarta` | probable |
| +148 | `tabla_virtual_quinta` | probable |

## `objeto_copia_vec4_escalado`

F-0266: Objeto que recibe copias escaladas de vectores (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +214 | `indice_vector` | probable |

## `sprite_cuatro_vertices`

F-0266: Sprite que escribe posiciones y color de sus vertices (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +72 | `color_vertice_1` | probable |
| +96 | `color_vertice_2` | probable |
| +120 | `color_vertice_3` | probable |
| +144 | `color_vertice_4` | probable |

## `sprite_campos_96_100`

F-0266: Sprite al que se le cambian las palabras 96 y 100 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +96 | `color` | probable |

## `control_cambio_cuadro`

F-0266: Cambia el cuadro cuando las rutas graficas estan libres (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +112 | `cola_peticiones` | probable |
| +368 | `peticion_pendiente` | probable |

## `config_previa_flujos`

F-0266: Valores iniciales previos al gestor de flujos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `tabla_virtual` | probable |
| +24 | `ancho_pantalla` | probable |
| +28 | `alto_pantalla` | probable |

## `planificador_quitar_nodo`

F-0266: Cola de corrutinas de la que se quita un nodo con bloqueo (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `lista_peticiones` | probable |
| +80 | `id_hilo` | probable |
| +132 | `prioridad_actual` | probable |

## `planificador_encolar`

F-0266: Cola de corrutinas que inserta peticiones por prioridad (sin tabla virtual conocida: 5 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +80 | `id_hilo` | probable |
| +132 | `prioridad_actual` | probable |

## `buffer_vram_con_formato`

F-0266: Buffer de video dimensionado segun su formato (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |

## `paquete_grafico_constantes_a`

F-0266: Paquete grafico que se llena con registros constantes (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |

## `paquete_grafico_doble`

F-0266: Paquete grafico doble con cabecera constante (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |

## `paquete_grafico_constantes_b`

F-0266: Otro paquete grafico con registros constantes (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |

## `combate_bandera_1697`

F-0266: Combate al que se le fija un byte de bandera (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1697 | `bandera_tiene_hijo` | probable |

## `ventana_menu_principal`

F-0266: Ventana de menu con su bucle principal (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `camara` | probable |
| +20 | `lista_opciones` | probable |
| +24 | `opcion_anterior` | probable |
| +36 | `paso` | probable |
| +44 | `tiempo_acumulado` | probable |
| +48 | `elementos_cargados` | probable |
| +52 | `objeto_dialogo` | probable |
| +56 | `dialogo_activo` | probable |
| +60 | `identificador_flujo` | probable |
| +64 | `archivo_flujo` | probable |

## `elementos_menu_cargados`

F-0266: Elementos cargados de un menu que se actualizan y dibujan (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `tarea_asociada` | probable |
| +32 | `posicion` | probable |
| +424 | `conjunto_sprites` | probable |
| +428 | `fase_menu` | probable |
| +430 | `transicion_terminada` | probable |
| +432 | `alfa_fundido` | probable |

## `nodo_escenario_aleatorio`

F-0266: Nodo de escenario que se sortea y orienta su matriz (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_local` | probable |
| +192 | `matriz_giro_fila_1` | probable |

## `nodo_escenario_direccional`

F-0266: Nodo de escenario que se orienta hacia una direccion (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_local` | probable |
| +80 | `matriz_orientacion` | probable |
| +144 | `rotacion_cuaternion` | probable |
| +176 | `matriz_auxiliar` | probable |

## `nodo_escenario_circular`

F-0266: Nodo de escenario que se coloca sobre un circulo (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_local` | probable |
| +80 | `tiempo_vuelta` | probable |

## `pelea_demostracion`

F-0266: Pelea de demostracion con cuenta regresiva y salto (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +68 | `partida` | probable |

## `menu_registro_global`

F-0266: Menu que crea y registra un objeto global (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +172 | `objeto_registrado` | probable |

## `escena_modelos_menu`

F-0266: Escena de menu que carga modelos y camara (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `instancia_modelo` | probable |
| +64 | `arreglo_pares_textura` | probable |
| +72 | `angulo_giro` | probable |
| +76 | `tabla_virtual_incrustado` | probable |
| +80 | `origen_recursos` | probable |
| +84 | `camara_84` | probable |

## `ventana_dialogo_menu`

F-0266: Ventana de dialogo que muestra ocho renglones de texto (sin tabla virtual conocida: 4 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `ventana_lista` | probable |
| +52 | `paso` | probable |
| +68 | `paso_creacion` | probable |
| +72 | `ventana_dialogo_72` | probable |

## `pantalla_menu_parpadeo`

F-0266: Pantalla de menu con parpadeo y animacion de color (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `paneles_parpadeo` | probable |
| +28 | `texto` | probable |
| +48 | `animacion_color` | probable |

## `menu_cursor_desplazable`

F-0266: Menu de dos sprites con desplazamiento y cursor animado (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +224 | `tabla_elementos` | probable |

## `escena_menu_camara`

F-0266: Escena de menu con camara y modelos animados (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +64 | `posicion_camara` | probable |
| +80 | `objetivo_camara` | probable |
| +128 | `posicion_modelo` | probable |
| +4960 | `factor_velocidad_animacion` | probable |

## `menu_entrada_mando`

F-0266: Menu que lee el mando con fundido y cursor (sin tabla virtual conocida: 4 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +328 | `salida_inmediata` | probable |
| +344 | `lista_elementos` | probable |
| +348 | `animacion_color` | probable |
| +352 | `panel_fundido` | probable |
| +356 | `sprite_animado` | probable |
| +368 | `tabla_virtual` | probable |
| +372 | `paso` | probable |
| +388 | `indice_mando` | probable |

## `pantalla_panel_estadisticas`

F-0266: Pantalla de menu que arma paneles y elementos de datos (sin tabla virtual conocida: 5 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +344 | `lista_elementos` | probable |
| +408 | `umbral_siguiente` | probable |
| +412 | `velocidad_conteo` | probable |
| +420 | `panel_menu` | probable |

## `menu_conteo_con_sonido`

F-0266: Corrutina de menu que avanza un valor hasta un limite y reproduce sonidos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +344 | `lista_elementos` | probable |
| +400 | `paso_conteo` | probable |
| +404 | `valor_acumulado` | probable |
| +408 | `valor_final` | probable |

## `modelo_piezas_unidas`

F-0266: Modelo que arma una pieza unida a partir de varias piezas (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +264 | `cantidad_piezas` | probable |
| +272 | `lista_piezas` | probable |
| +276 | `tabla_virtual` | probable |
| +866 | `cantidad_nodos` | probable |
| +868 | `lista_nodos` | probable |
| +976 | `estado_prueba_pixel` | probable |
| +1024 | `estado_mezcla_alfa` | probable |

## `efecto_672_movimiento`

F-0266: Actualizacion de movimiento y sonido de un efecto de ranura 672 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo` | probable |
| +8 | `temporizador_emision` | probable |
| +12 | `efecto_visual` | probable |
| +16 | `luchador` | probable |
| +32 | `matriz` | probable |
| +80 | `posicion` | probable |
| +112 | `golpe` | probable |
| +448 | `tabla_virtual_efecto` | probable |
| +576 | `vector_local_golpe` | probable |

## `efecto_672_creacion`

F-0266: Creacion para un luchador de un efecto de ranura 672 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo` | probable |
| +8 | `tiempo_fase` | probable |
| +12 | `modelo_efecto` | probable |
| +16 | `luchador` | probable |
| +32 | `matriz` | probable |
| +80 | `posicion` | probable |
| +112 | `golpe` | probable |
| +576 | `direccion_golpe` | probable |

## `personaje_reservas_efecto`

F-0266: Construye los arreglos de ranuras de efecto de un personaje (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `reserva_efectos` | probable |
| +2872 | `registro_efectos` | probable |
| +2876 | `almacen_efectos` | probable |

## `menu_ventana_emergente`

F-0266: Menu con cursor que crea ventanas hijas emergentes (sin tabla virtual conocida: 9 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +80 | `hijo_ventana_uno` | probable |
| +84 | `hijo_ventana_dos` | probable |
| +140 | `sprite` | probable |

## `pantalla_menu_lista`

F-0266: Pantalla de menu que construye una lista de opciones (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `contador_pasos` | probable |
| +112 | `total_ventana_primera` | probable |
| +116 | `posicion_ventana_primera` | probable |
| +122 | `total_ventana_segunda` | probable |
| +126 | `posicion_ventana_segunda` | probable |
| +132 | `par_texturas` | probable |
| +140 | `sprite` | probable |

## `datos_guardado_desbloqueo`

F-0266: Datos de partida que se desbloquean segun un evento (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +108 | `banderas_por_evento` | probable |
| +813 | `banderas_ids_00_07` | probable |
| +814 | `banderas_ids_08_15` | probable |
| +815 | `banderas_ids_16_23` | probable |
| +819 | `banderas_ids_48_55` | probable |

## `efecto_tres_anillos`

F-0266: Actualizacion del efecto de tres anillos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo_vida` | probable |
| +8 | `tiempo_animacion` | probable |
| +12 | `tiempo_golpe` | probable |
| +16 | `modelo_efecto` | probable |
| +20 | `luchador` | probable |
| +32 | `matriz` | probable |
| +80 | `posicion` | probable |
| +96 | `golpe` | probable |
| +432 | `tabla_virtual_efecto` | probable |
| +560 | `direccion_golpe` | probable |
| +576 | `golpe_activo` | probable |
| +592 | `estado_golpe` | probable |
| +608 | `posicion_golpe` | probable |

## `efecto_tres_anillos_creacion`

F-0266: Creacion del efecto de tres anillos para un luchador (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo_transcurrido` | probable |
| +8 | `tiempo_emision` | probable |
| +12 | `tiempo_golpe` | probable |
| +16 | `efecto_visual` | probable |
| +20 | `luchador` | probable |
| +32 | `matriz` | probable |
| +80 | `posicion` | probable |
| +96 | `golpe` | probable |
| +432 | `tabla_virtual_efecto` | probable |
| +560 | `vector_local_golpe` | probable |
| +608 | `posicion_previa_golpe` | probable |

## `efecto_historia_movimiento`

F-0266: Efecto de historia que mueve modelos con sonido (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `inicio_permitido` | probable |
| +61 | `inicio_hecho` | probable |
| +88 | `lista_entradas` | probable |
| +112 | `lista_modelos` | probable |
| +120 | `tiempo` | probable |
| +124 | `tiempo_anterior` | probable |
| +128 | `animacion_color` | probable |
| +144 | `desplazamiento` | probable |
| +208 | `sprite` | probable |

## `efecto_historia_sprite`

F-0266: Creacion de efecto de historia con movimiento y un sprite (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `tabla_recursos` | probable |
| +96 | `posicion` | probable |
| +112 | `lista_modelos` | probable |
| +120 | `tiempo` | probable |
| +124 | `tiempo_anterior` | probable |
| +128 | `animacion_color` | probable |
| +208 | `sprite` | probable |

## `efecto_coloca_escala_20`

F-0266: Efecto que coloca modelos a lo largo de una direccion con escala 20 (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +112 | `lista_modelos` | probable |

## `efecto_historia_dos_motions`

F-0266: Creacion de efecto de historia con dos movimientos y un sprite (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `tabla_recursos` | probable |
| +96 | `posicion` | probable |
| +112 | `lista_modelos` | probable |
| +120 | `tiempo` | probable |
| +124 | `tiempo_anterior` | probable |
| +128 | `animacion_color` | probable |
| +208 | `variante_tabla` | probable |
| +210 | `cantidad_modelos` | probable |
| +212 | `sprite` | probable |

## `efecto_coloca_escala_6`

F-0266: Efecto que coloca modelos a lo largo de una direccion con escala 6 (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +112 | `lista_modelos` | probable |

## `efecto_historia_lista`

F-0266: Creacion de efecto de historia con modelos y lista de movimientos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `tabla_recursos` | probable |
| +88 | `lista_entradas` | probable |
| +96 | `posicion` | probable |
| +112 | `lista_modelos` | probable |
| +124 | `tiempo` | probable |
| +128 | `tiempo_anterior` | probable |
| +132 | `hijo_efecto` | probable |

## `efecto_historia_desfase_30`

F-0266: Efecto de historia con movimiento y sonido, colocacion con desfase 30 (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `inicio_permitido` | probable |
| +61 | `inicio_hecho` | probable |
| +88 | `lista_entradas` | probable |
| +112 | `lista_modelos` | probable |
| +128 | `tiempo` | probable |
| +132 | `tiempo_anterior` | probable |
| +136 | `cantidad_modelos` | probable |
| +138 | `variante_tabla` | probable |
| +140 | `sprite` | probable |

## `efecto_historia_sprite_138`

F-0266: Creacion de efecto de historia con movimiento y sprite, variante 138 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `tabla_recursos` | probable |
| +96 | `posicion` | probable |
| +112 | `lista_modelos` | probable |
| +128 | `tiempo` | probable |
| +132 | `tiempo_anterior` | probable |
| +136 | `cantidad_modelos` | probable |
| +140 | `sprite` | probable |

## `efecto_historia_desfase_50`

F-0266: Efecto de historia con movimiento y sonido, colocacion con desfase 50 (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `inicio_permitido` | probable |
| +61 | `inicio_hecho` | probable |
| +88 | `lista_entradas` | probable |
| +112 | `lista_modelos` | probable |
| +132 | `tiempo` | probable |
| +136 | `tiempo_anterior` | probable |
| +140 | `sprite` | probable |

## `efecto_historia_sprite_140`

F-0266: Creacion de efecto de historia con movimiento y sprite, variante 140 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `tabla_recursos` | probable |
| +96 | `posicion` | probable |
| +112 | `lista_modelos` | probable |
| +132 | `tiempo` | probable |
| +136 | `tiempo_anterior` | probable |
| +140 | `sprite` | probable |

## `efecto_liga_motions`

F-0266: Liga bloques de movimiento a modelos y los aplica (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `tabla_recursos` | probable |
| +96 | `posicion` | probable |
| +112 | `lista_modelos` | probable |
| +124 | `tiempo` | probable |

## `efecto_historia_dos_sprites`

F-0266: Creacion de efecto de historia con modelos y dos sprites (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `tabla_recursos` | probable |
| +88 | `lista_entradas` | probable |
| +96 | `posicion` | probable |
| +112 | `lista_modelos` | probable |
| +120 | `tiempo` | probable |
| +124 | `tiempo_anterior` | probable |
| +128 | `sprite` | probable |
| +208 | `hijo_efecto` | probable |

## `efecto_liga_motions_arreglo`

F-0266: Liga bloques de movimiento a un arreglo de modelos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `tabla_recursos` | probable |
| +80 | `posicion` | probable |
| +96 | `lista_modelos` | probable |
| +108 | `tiempo` | probable |

## `efecto_liga_motions_224`

F-0266: Liga bloques de movimiento a modelos, variante del campo 224 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `tabla_recursos` | probable |
| +96 | `posicion` | probable |
| +112 | `lista_modelos` | probable |
| +120 | `tiempo` | probable |

## `sprite_cuadro_profundidad`

F-0266: Crea un sprite rectangular y fija su profundidad (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +76 | `sprite_interno` | probable |

## `texto_en_sprites`

F-0266: Construye sprites a partir de una cadena de texto (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `tabla_glifos` | probable |
| +36 | `arreglo_sprites` | probable |
| +40 | `cantidad_sprites` | probable |
| +48 | `posicion_x` | probable |
| +52 | `posicion_y` | probable |
| +56 | `profundidad` | probable |
| +80 | `color` | probable |

## `panel_menu_texturado`

F-0266: Panel de menu que construye sprites con textura (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +80 | `ancho` | probable |
| +84 | `alto` | probable |

## `carga_flujo_y_textura`

F-0266: Carga un recurso y luego reproduce un flujo y muestra textura (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +112 | `flujo_sonido` | probable |

## `efecto_dieciseis_anillos`

F-0266: Actualizacion del efecto de dieciseis anillos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `fase` | probable |
| +4 | `tiempo` | probable |
| +8 | `objeto_anclaje` | probable |
| +16 | `matriz` | probable |
| +80 | `efecto_hijo` | probable |
| +416 | `tabla_virtual_efecto` | probable |
| +544 | `desplazamiento_efecto` | probable |
| +560 | `efecto_encendido` | probable |
| +576 | `estado_golpe` | probable |
| +640 | `velocidad_avance` | probable |
| +644 | `tiempo_restante` | probable |

## `efecto_16_anillos_creacion`

F-0266: Creacion del efecto de dieciseis anillos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `fase` | probable |
| +4 | `tiempo` | probable |
| +8 | `objeto_anclaje` | probable |
| +16 | `matriz` | probable |
| +80 | `efecto_hijo` | probable |
| +544 | `punto_efecto` | probable |
| +640 | `velocidad_avance` | probable |
| +644 | `tiempo_restante` | probable |

## `personaje_reservas_anillo`

F-0266: Construye las ranuras de efecto de anillo de un personaje (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +176 | `ranura_efecto` | probable |
| +184 | `registro_efectos` | probable |
| +188 | `almacen_efectos` | probable |

## `menu_con_arreglos`

F-0266: Menu que destruye sus arreglos, actualiza rectangulo y arma sprite (sin tabla virtual conocida: 4 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `contador_pasos` | probable |
| +65 | `conserva_hijo_segundo` | probable |
| +68 | `accion_pendiente` | probable |
| +76 | `hijo_primero` | probable |
| +80 | `hijo_segundo` | probable |
| +84 | `arreglo_elementos` | probable |

## `reproductor_flujo_fundido`

F-0266: Tarea que reproduce un flujo de sonido con fundido (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +60 | `contador_pasos` | probable |
| +68 | `flujo_sonido` | probable |
| +72 | `pista_actual` | probable |
| +76 | `pista_pedida` | probable |

## `ventana_dialogo_archivo`

F-0266: Ventana de dialogo creada desde un archivo (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +68 | `datos_dialogo` | probable |

## `reserva_de_memoria`

F-0266: Objeto del asignador que busca bloques libres recorriendo entradas. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `cantidad_entradas` | probable |

## `nodo_de_tarea`

F-0266: Nodo del arbol de tareas que se actualiza recursivamente. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `primer_hijo` | probable |
| +56 | `tabla_virtual` | probable |

## `matriz_de_nodo`

F-0266: Matriz 4x4, en los nodos seguida de banderas, escala y rotacion. (sin tabla virtual conocida: 41 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `eje_x_y` | probable |
| +8 | `eje_x_z` | probable |
| +16 | `eje_y` | probable |
| +20 | `eje_y_y` | probable |
| +24 | `eje_y_z` | probable |
| +32 | `eje_z` | probable |
| +36 | `eje_z_y` | probable |
| +40 | `eje_z_z` | probable |
| +48 | `traslacion` | probable |
| +52 | `traslacion_y` | probable |
| +140 | `banderas` | probable |
| +160 | `escala` | probable |
| +176 | `rotacion_quat_o_angulos` | probable |
| +192 | `posicion` | probable |

## `objeto_desmontable`

F-0266: Objeto con miembros incrustados que se desenlazan al destruirlo. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `base_virtual_primera` | probable |
| +28 | `tabla_virtual` | probable |
| +48 | `base_virtual_segunda` | probable |

## `triangulo_de_colision`

F-0266: Triangulo con normal contra el que se prueba un segmento. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `vertice_a_y` | probable |
| +8 | `vertice_a_z` | probable |
| +16 | `vertice_b_x` | probable |
| +20 | `vertice_b_y` | probable |
| +24 | `vertice_b_z` | probable |
| +32 | `vertice_c_x` | probable |
| +36 | `vertice_c_y` | probable |
| +40 | `vertice_c_z` | probable |
| +48 | `normal` | probable |
| +52 | `normal_y` | probable |
| +56 | `normal_z` | probable |

## `marco_de_caja`

F-0266: Matriz de orientacion de una caja armada con productos cruz. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `normal` | probable |

## `cabecera_reubicable`

F-0266: Cabecera cuyos desplazamientos se convierten en punteros. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `seccion_reubicada_1` | probable |
| +32 | `seccion_reubicada_2` | probable |
| +36 | `seccion_reubicada_3` | probable |
| +40 | `seccion_reubicada_4` | probable |
| +44 | `seccion_reubicada_5` | probable |
| +48 | `seccion_reubicada_6` | probable |

## `sprite_con_profundidad`

F-0266: Sprite que guarda su profundidad y marca cuando cambia. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +24 | `profundidad_cambiada` | probable |
| +40 | `profundidad` | probable |

## `modelo_con_hijos`

F-0266: Objeto de modelo que destruye su lista de hijos al cerrarse. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `lista_hijos` | probable |
| +56 | `tabla_virtual` | probable |

## `datos_de_animacion`

F-0266: Datos de movimiento cuyas entradas se liberan al destruirlo. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +44 | `tabla_virtual` | probable |

## `sprite_superpuesto`

F-0266: Sprite rectangular usado como capa de color de la camara. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `color` | probable |
| +52 | `coordenada_q` | probable |

## `escenario_con_modelos`

F-0266: Objeto de escenario que crea tres modelos y fija su matriz. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `matriz` | probable |
| +304 | `posicion` | probable |

## `presentador_de_dialogo`

F-0266: Objeto que crea y configura el sprite de un dialogo. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +240 | `sprite_dialogo` | probable |
| +278 | `banderas_sprite` | probable |

## `efecto_particulas_simple`

F-0266: Efecto de particulas creado por la fabrica de objetos. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_secundaria` | probable |
| +172 | `tabla_virtual` | probable |

## `efecto_particulas_doble`

F-0266: Efecto de particulas con dos bloques de partes. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_secundaria` | probable |
| +172 | `tabla_virtual` | probable |

## `efecto_particulas_tipo_a`

F-0266: Variante A de efecto de particulas. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_secundaria` | probable |
| +172 | `tabla_virtual` | probable |

## `efecto_particulas_tipo_c`

F-0266: Variante C de efecto de particulas. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_secundaria` | probable |
| +172 | `tabla_virtual` | probable |

## `efecto_particulas_tipo_d`

F-0266: Variante D de efecto de particulas. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_secundaria` | probable |
| +172 | `tabla_virtual` | probable |

## `efecto_particulas_con_hijo`

F-0266: Efecto de particulas con un objeto hijo incrustado. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual_secundaria` | probable |
| +172 | `tabla_virtual` | probable |

## `escena_tres_partes`

F-0266: objeto de escena creado por la fabrica, con tres partes desde 384 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `escena_subobjeto_352`

F-0266: objeto de escena de fabrica con un subobjeto en 352 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `escena_parte_384_variante_e`

F-0266: objeto de escena de fabrica, variante e de parte en 384 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `escena_partes_384_1920_3264`

F-0266: objeto de escena de fabrica con partes en 384, 1920 y 3264 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `escena_parte_384_con_valor`

F-0266: objeto de escena de fabrica con parte en 384 que recibe un valor (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `escena_parte_384_comun`

F-0266: objeto de escena de fabrica con parte en 384, el mas usado (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `escena_parte_384_variante_f`

F-0266: objeto de escena de fabrica, variante f de parte en 384 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +144 | `tabla_virtual` | probable |
| +172 | `tabla_virtual_secundaria` | probable |

## `tira_de_sprites`

F-0266: tira de sprites con vertices, color y uv (sin tabla virtual conocida: 44 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +24 | `tabla_entradas` | probable |
| +208 | `ancho` | probable |
| +212 | `alto` | probable |
| +220 | `coseno_giro` | probable |
| +224 | `seno_giro` | probable |

## `efecto_extension_caja`

F-0266: efecto con las medidas de una caja (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +288 | `posicion_azar_x` | probable |
| +292 | `posicion_azar_z` | probable |
| +300 | `posicion_azar_y` | probable |

## `escena_avance_movimiento`

F-0266: objeto que avanza su movimiento y actualiza su matriz (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `movimiento` | probable |
| +20 | `movimiento_medio_paso` | probable |
| +32 | `destino_matriz` | probable |

## `reproductor_voz_escena`

F-0266: escena que reproduce voces en canales alternos (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +838 | `indice_canal_voz` | probable |

## `hud_sprite_texturizado`

F-0266: elemento del hud que crea un sprite con textura (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +6 | `banderas` | probable |
| +8 | `variante_posicion` | probable |
| +16 | `sprite` | probable |

## `canal_animacion_sonido`

F-0266: canal que muestrea pistas con claves y aplica sus valores (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +36 | `tiempo_actual` | probable |

## `escena_sprites_y_fundidos`

F-0266: escena que crea sus sprites y el fundido (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `recurso_texturas` | probable |
| +12 | `arreglo_elementos` | probable |
| +16 | `sprite_plano` | probable |
| +20 | `sprite_degradado` | probable |
| +56 | `sprite_fundido` | probable |

## `particula_profundidad`

F-0266: Particula con sprite que avanza en profundidad, se proyecta a pantalla y reaparece al azar (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `sprite` | probable |
| +12 | `velocidad_z` | probable |
| +32 | `posicion_x` | probable |
| +36 | `posicion_y` | probable |
| +40 | `posicion_z` | probable |
| +48 | `pantalla_x` | probable |
| +52 | `pantalla_y` | probable |

## `objeto_puesto_en_cero`

F-0266: Objeto cuyo constructor pone sus campos en cero e instala la tabla virtual (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `tabla_virtual` | probable |

## `elemento_hijo_28_bytes`

F-0266: Elemento de 28 bytes construido por pares, con tabla virtual al final. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +24 | `tabla_virtual` | probable |

## `elemento_vector_color`

F-0266: Elemento con vector inicial (0,0,0,1) y cuatro bytes de color a 128. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `vector_inicial_y` | probable |
| +8 | `vector_inicial_z` | probable |
| +12 | `vector_inicial_w` | probable |
| +32 | `color_r` | probable |
| +33 | `color_g` | probable |
| +34 | `color_b` | probable |
| +35 | `color_a` | probable |

## `particula_32_bytes`

F-0266: Elemento de particula de 32 bytes con vector inicial y una marca. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `vector_inicial_y` | probable |
| +8 | `vector_inicial_z` | probable |
| +12 | `vector_inicial_w` | probable |
| +24 | `marca_inicial_cero` | probable |

## `particula_rafaga_48_bytes`

F-0266: Elemento de 48 bytes del arreglo de particulas en rafaga. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `vector_inicial_y` | probable |
| +8 | `vector_inicial_z` | probable |
| +12 | `vector_inicial_w` | probable |
| +36 | `marca_inicial_cero` | probable |

## `particula_tira_sprite`

F-0266: Particula que avanza su posicion y desvanece el color de una tira de sprite. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `posicion_y` | probable |
| +8 | `posicion_z` | probable |
| +16 | `color_r` | probable |
| +20 | `color_g` | probable |
| +24 | `color_b` | probable |
| +28 | `color_a` | probable |
| +32 | `duracion` | probable |
| +36 | `tiempo` | probable |
| +40 | `factor_velocidad` | probable |
| +44 | `activa` | probable |

## `particula_color_48_bytes`

F-0266: Elemento de particula con posicion, color, tres flotantes en cero y una marca. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `posicion_y` | probable |
| +8 | `posicion_z` | probable |
| +12 | `posicion_w` | probable |
| +16 | `color_r` | probable |
| +20 | `color_g` | probable |
| +24 | `color_b` | probable |
| +28 | `color_a` | probable |
| +44 | `activa` | probable |

## `elemento_efecto_color`

F-0266: Elemento de efecto con vector inicial, color a 128 y campos en cero. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `vector_inicial_y` | probable |
| +8 | `vector_inicial_z` | probable |
| +12 | `vector_inicial_w` | probable |
| +16 | `color_r` | probable |
| +17 | `color_g` | probable |
| +18 | `color_b` | probable |
| +19 | `color_a` | probable |

## `particula_color_bytes`

F-0266: Elemento de particula de 48 bytes con dos vectores iniciales y color a 128. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `vector_inicial_y` | probable |
| +8 | `vector_inicial_z` | probable |
| +16 | `vector_secundario_x` | probable |
| +20 | `vector_secundario_y` | probable |
| +24 | `vector_secundario_z` | probable |
| +28 | `vector_secundario_w` | probable |
| +32 | `color_r` | probable |
| +33 | `color_g` | probable |
| +34 | `color_b` | probable |
| +35 | `color_a` | probable |

## `elemento_aura`

F-0266: Elemento de aura con vector inicial, dos flotantes en uno y una marca. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `vector_inicial_y` | probable |
| +8 | `vector_inicial_z` | probable |
| +12 | `vector_inicial_w` | probable |
| +44 | `marca_inicial_cero` | probable |

## `registro_ocho_ranuras`

F-0266: Bloque de ocho ranuras de palabra y byte que se limpian juntas. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `ranura_1_manija` | probable |
| +8 | `ranura_1_marca` | probable |
| +12 | `ranura_2_manija` | probable |
| +16 | `ranura_2_marca` | probable |
| +20 | `ranura_3_manija` | probable |
| +24 | `ranura_3_marca` | probable |
| +28 | `ranura_4_manija` | probable |
| +32 | `ranura_4_marca` | probable |
| +36 | `ranura_5_manija` | probable |
| +40 | `ranura_5_marca` | probable |
| +44 | `ranura_6_manija` | probable |
| +48 | `ranura_6_marca` | probable |
| +52 | `ranura_7_manija` | probable |
| +56 | `ranura_7_marca` | probable |
| +60 | `ranura_8_manija` | probable |
| +64 | `ranura_8_marca` | probable |

## `efecto_trece_ranuras`

F-0266: Conjunto de efectos derivado de par_de_efectos con trece ranuras y matrices. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `cantidad_elementos` | probable |
| +4 | `duenio` | probable |
| +32 | `marca_efecto_primero` | probable |
| +48 | `efecto_primero` | probable |
| +96 | `marca_efecto_segundo` | probable |
| +112 | `efecto_segundo` | probable |
| +160 | `arreglo_elementos` | probable |

## `efecto_ranuras_aleatorias`

F-0266: Efecto que coloca al azar hijos en ranuras cada cierto tiempo. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `reloj_emision` | probable |
| +8 | `duracion` | probable |
| +12 | `indice_ranura` | probable |
| +16 | `luchador_efectos` | probable |
| +20 | `objeto_seguido` | probable |
| +40 | `efecto_adicional` | probable |

## `efecto_danio_luchador`

F-0266: Entrada de efecto que aplica danio a un luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `tiempo_acumulado` | probable |
| +16 | `posicion` | probable |
| +32 | `atacante` | probable |
| +36 | `victima` | probable |

## `efecto_rafaga_luchador`

F-0266: Efecto de rafaga de elementos alrededor de un luchador. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `id_efecto_periodico` | probable |
| +6 | `id_efecto_elemento` | probable |
| +8 | `reloj_primero` | probable |
| +12 | `reloj_elementos` | probable |
| +16 | `reloj_efecto_periodico` | probable |
| +20 | `contador_elementos` | probable |
| +24 | `luchador` | probable |
| +32 | `matriz` | probable |
| +96 | `matriz_elementos` | probable |

## `modelo_partes_unidas`

F-0266: Modelo de partes unidas al que se le arman materiales. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `cantidad_materiales` | probable |
| +52 | `arreglo_materiales` | probable |

## `menu_lista_sprites`

F-0266: Lista de menu que fija la profundidad de los sprites de sus items. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +56 | `sprite_panel` | probable |

## `ventana_menu_fundido_a`

F-0266: Ventana de menu con fundido trigonometrico, variante a. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +36 | `tabla_virtual` | probable |

## `ventana_menu_fundido_b`

F-0266: Ventana de menu con fundido trigonometrico, variante b. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +36 | `tabla_virtual` | probable |

## `cargador_arreglos_menu`

F-0266: Objeto que carga el archivo 6058 y construye arreglos. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `lector_archivo` | probable |
| +44 | `buffer_archivo` | probable |

## `menu_nodos_tipados`

F-0266: Menu que crea nodos tipados en una corrutina. (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `nodo_menu` | probable |
| +32 | `cantidad_nodos` | probable |

## `menu_titulo`

F-0266: Menu de titulo que carga sus archivos. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `bufer_primer_archivo` | probable |
| +24 | `objeto_menu` | probable |
| +28 | `bufer_archivo_idioma` | probable |
| +32 | `paso` | probable |

## `eventos_movimiento_luchador`

F-0266: Objeto que procesa en corrutina los eventos de movimiento. (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1112 | `tabla_virtual` | probable |

## `objeto_con_vector`

F-0266: Objeto con tabla virtual que se construye a partir de un vec4 (sin tabla virtual conocida: 5 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `marca_de_constructor` | probable |
| +32 | `tabla_virtual` | probable |
| +48 | `vector_inicial` | probable |

## `bloque_datos_sonido`

F-0266: Datos que se envian a la cola de sonido con el comando 32 (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +50 | `identificador_sonido` | probable |

## `analizador_picos_audio`

F-0266: Flujos de audio por canal cuyos buferes y contadores se ponen a cero (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `estado` | probable |
| +2 | `cantidad_canales` | probable |
| +4 | `flujos_muestras` | probable |
| +12 | `flujos_picos` | probable |
| +20 | `muestra_inicio_bloque` | probable |
| +44 | `contador_bloques` | probable |

## `conversor_picos_audio`

F-0266: Flujos de audio cuyas muestras se recorren por bloques para hallar el pico (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `flujos_muestras` | probable |
| +12 | `flujos_picos` | probable |
| +20 | `muestra_inicio_bloque` | probable |
| +32 | `frecuencia_muestreo` | probable |
| +36 | `duracion_bloque` | probable |
| +44 | `contador_bloques` | probable |

## `cola_cuadros_pelicula`

F-0266: Trae cuadros de video y encola su dibujo (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `cuadros_leidos` | probable |
| +48 | `fuente_cuadros` | probable |
| +56 | `cuadros_encolados` | probable |

## `reloj_animacion`

F-0266: Avanza el tiempo de una animacion con vuelta al pasar el final (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `tiempo_actual` | probable |
| +36 | `tiempo_reinicio_bucle` | probable |
| +40 | `cuadro_final` | probable |
| +42 | `en_bucle` | probable |

## `despacho_virtual_en_cola`

F-0266: Busca en cola y llama a metodos virtuales (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +72 | `peticion_mando_pendiente` | probable |

## `mando`

F-0266: Puerto de mando: consulta su modo y crea el controlador (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `modo_mando` | probable |
| +8 | `modo_extendido` | probable |
| +12 | `estado_apertura_puerto` | probable |
| +16 | `tipo_controlador` | probable |
| +44 | `puerto` | probable |
| +48 | `ranura` | probable |
| +52 | `controlador` | probable |

## `matriz_rigida`

F-0266: Matriz que se invierte como transformacion rigida (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `fila_segunda` | probable |
| +32 | `fila_tercera` | probable |
| +48 | `fila_traslacion` | probable |

## `matriz_desde_angulos`

F-0266: Matriz construida a partir de angulos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `fila_traslacion` | probable |

## `escritor_paquete_pantalla`

F-0266: Crea la pantalla y escribe en su paquete grafico (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `puntero_paquete` | probable |

## `nodo_lista_paquete`

F-0266: Nodo de lista que escribe en un paquete grafico (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `puntero_paquete` | probable |

## `superficie_vram`

F-0266: Superficie de memoria de video con su paquete de registros (sin tabla virtual conocida: 3 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +16 | `etiqueta_gif` | probable |
| +24 | `registros_gif` | probable |
| +32 | `dato_registro` | probable |
| +40 | `direccion_registro` | probable |

## `reserva_bloques_vram`

F-0266: Reparte bloques de memoria de video para texturas (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `ancho_pedido` | probable |
| +12 | `alto_pedido` | probable |

## `paquete_color_sprite`

F-0266: Cabecera de paquete grafico para el color de un sprite (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +16 | `etiqueta_gif` | probable |
| +24 | `registros_gif` | probable |
| +32 | `dato_registro` | probable |
| +40 | `direccion_registro` | probable |

## `paquete_vertices_sprite`

F-0266: Copia desplazamientos a los vertices de un sprite (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `registro_bitbltbuf` | probable |
| +48 | `registro_trxpos` | probable |
| +64 | `registro_trxreg` | probable |

## `paquete_registro_fijo`

F-0266: Paquete grafico iniciado con valores constantes (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +16 | `etiqueta_gif` | probable |
| +24 | `registros_gif` | probable |
| +32 | `dato_registro` | probable |
| +40 | `direccion_registro` | probable |

## `paquete_capa_pantalla`

F-0266: Cabecera de paquete grafico de una capa de pantalla (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +16 | `etiqueta_gif` | probable |
| +24 | `registros_gif` | probable |
| +32 | `dato_registro` | probable |
| +40 | `direccion_registro` | probable |

## `ajuste_textura`

F-0266: Modifica bits del registro de textura y lo sube (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +48 | `registro_textura` | probable |

## `paquete_grafico_global`

F-0266: Cabecera de un paquete grafico global (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `tabla_virtual` | probable |
| +16 | `etiqueta_gif` | probable |
| +24 | `registros_gif` | probable |
| +32 | `dato_registro` | probable |
| +40 | `direccion_registro` | probable |

## `guion_eventos_combate`

F-0266: Ejecuta las instrucciones de un guion de eventos en combate (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +0 | `archivo` | probable |
| +4 | `instruccion_actual` | probable |
| +8 | `tiempo_guion` | probable |
| +12 | `detenido` | probable |
| +14 | `contador_resoluciones` | probable |
| +16 | `indice_equipo` | probable |
| +18 | `instrucciones_leidas` | probable |
| +20 | `luchadores_pendientes` | probable |
| +22 | `luchadores_resueltos` | probable |
| +32 | `ojo_inicial` | probable |
| +36 | `ojo_inicial_y` | probable |
| +40 | `ojo_inicial_z` | probable |
| +48 | `objetivo_inicial` | probable |
| +52 | `objetivo_inicial_y` | probable |
| +56 | `objetivo_inicial_z` | probable |

## `dialogo_voz_menu`

F-0266: Ventana de menu que muestra frases al azar con su voz (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `ventana_texto` | probable |
| +28 | `fila_frases` | probable |
| +30 | `grupo_frases` | probable |
| +32 | `paso` | probable |
| +36 | `tiempo_paso` | probable |
| +40 | `frase_elegida` | probable |
| +42 | `frase_anterior` | probable |
| +44 | `tiempo_frase` | probable |
| +52 | `flujo_voz` | probable |
| +56 | `archivo_voz` | probable |

## `camara_escena_menu`

F-0266: Prepara la camara sobre un luchador en el menu (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `desplazamiento_camara` | probable |

## `entrada_escenario_aleatoria`

F-0266: Entrada de escenario que copia una matriz y sortea un valor entre cero y un limite (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `matriz_fila_0` | probable |
| +32 | `matriz_fila_1` | probable |
| +48 | `matriz_fila_2` | probable |
| +64 | `matriz_fila_3` | probable |
| +80 | `valor_sorteado` | probable |

## `nodo_escenario_giratorio`

F-0266: Nodo de escenario que compone una matriz con giro ciclico y desplazamiento (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +32 | `objeto_destino` | probable |
| +36 | `tiempo_ciclo_giro` | probable |

## `modelo_nodos_archivo`

F-0266: Modelo que arma las matrices de sus nodos a partir de un archivo cargado (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +2 | `cantidad_nodos` | probable |
| +8 | `tabla_indices_nodos` | probable |
| +12 | `datos_archivo` | probable |
| +24 | `lista_nodos` | probable |

## `pantalla_listas_archivos`

F-0266: Pantalla de menu que arma listas y ventanas a partir de archivos (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +4 | `ventana_lista` | probable |
| +48 | `cursor_lista` | probable |

## `pantalla_disposicion_marcos`

F-0266: Pantalla que acomoda los sprites de sus ventanas (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +12 | `sprite_fondo` | probable |
| +16 | `sprite_secundario` | probable |
| +20 | `ventana` | probable |

## `pantalla_texto_dos_sprites`

F-0266: Pantalla de texto desplazable con dos sprites (sin tabla virtual conocida: 9 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +24 | `indice_entrada` | probable |
| +28 | `par_sprites` | probable |
| +224 | `ventanas_texto` | probable |

## `menu_animacion_cuadros`

F-0266: Menu que avanza una animacion por cuadros (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +352 | `ventana_anclaje` | probable |

## `panel_con_sprites`

F-0266: Menu que construye un panel y sus sprites (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +28 | `sprite_panel` | probable |

## `indicador_digitos`

F-0266: Sprites que muestran un numero por digitos (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +24 | `cantidad_digitos` | probable |
| +36 | `ancho_digito` | probable |
| +38 | `alto_digito` | probable |

## `toma_camara_pelea`

F-0266: Datos de toma para apuntar la camara a un luchador de un equipo (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `posicion_ojo` | probable |
| +32 | `posicion_objetivo` | probable |
| +48 | `indice_luchador` | probable |

## `ventana_marco_posiciones`

F-0266: Ventana que posiciona los sprites de su marco (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `cantidad_sprites` | probable |
| +16 | `lista_sprites` | probable |
| +32 | `posicion` | probable |

## `ventana_marco_reserva`

F-0266: Ventana que reserva los sprites de su marco (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +8 | `cantidad_sprites` | probable |
| +16 | `lista_sprites` | probable |
| +32 | `posicion` | probable |

## `efecto_sprites_escalonados`

F-0266: Sprites de menu que se escalan y apagan con desfase entre si (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +16 | `lista_sprites` | probable |
| +24 | `cantidad_sprites` | probable |
| +32 | `tiempo_transcurrido` | probable |
| +36 | `duracion` | probable |
| +40 | `escala_extra` | probable |
| +48 | `desfase_por_sprite` | probable |

## `menu_sprites_aleatorios`

F-0266: Menu que crea una tanda de sprites al azar (sin tabla virtual conocida: 1 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +20 | `cantidad_sprites` | probable |
| +24 | `lista_sprites` | probable |
| +52 | `orden_sprites` | probable |

## `resultado_ronda_combate`

F-0266: Datos de una ronda con los que se calculan puntajes y rango (sin tabla virtual conocida: 2 funciones lo reciben en a0). Campos por lectura del codigo que los usa; sin prueba en RAM.

| Desplazamiento | Campo | Estado |
|---|---|---|
| +1 | `pelea_interrumpida` | probable |
| +8 | `puntos` | probable |
| +12 | `cosmo` | probable |
| +16 | `golpes_acertados` | probable |
| +18 | `golpes_cubiertos_por_rival` | probable |
| +20 | `mejor_serie` | probable |
| +24 | `mejor_golpe` | probable |
| +28 | `danio_recibido` | probable |
| +30 | `veces_resucitado` | probable |
| +32 | `golpes_recibidos` | probable |
| +34 | `golpes_cubiertos` | probable |
| +36 | `guardias_justas` | probable |
| +38 | `ataques_del_rival` | probable |
| +40 | `ultimo_ataque` | probable |
| +42 | `medidor` | probable |
