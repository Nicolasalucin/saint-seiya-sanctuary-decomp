#!/usr/bin/env bash
# Traduce el ejecutable del juego a C++ y compila el port con ps2-native-recomp (pasos 1 a 6 de su scripts/port.sh).
# Uso (desde Git Bash):  SS_ISO=/c/ruta/a/la/imagen.iso bash tools/run/ss-port.sh [argumentos extra de port.sh]
#   SS_ISO   (obligatoria) ruta a TU imagen verificada, en formato de Git Bash (/c/...).
#   SS_ROOT  (opcional)    carpeta de ps2-native-recomp; por defecto /c/ss-port/ps2-native-recomp (fuera de este repo).
# Todo lo generado queda en $SS_ROOT (generated/, build/, games/): NO se versiona ni se comparte.
# Un argumento comun: --rounds N (rondas de exploracion). Con las entradas de config/symbols/entry_points.csv ya cargadas
# (python tools/re/ctor_table.py ... --entries-out $SS_ROOT/games/saintseiya/entries.txt) basta 1 ronda.
set -euo pipefail
: "${SS_ISO:?definí SS_ISO con la ruta de tu imagen (formato /c/...)}"
SS_ROOT="${SS_ROOT:-/c/ss-port/ps2-native-recomp}"
[ -f "$SS_ISO" ] || { echo "no existe la imagen: $SS_ISO" >&2; exit 1; }
[ -d "$SS_ROOT" ] || { echo "no existe $SS_ROOT (clonar exoteric33/ps2-native-recomp, commit 998cbc1 + patches/ps2-native-recomp/)" >&2; exit 1; }
here="$(cd "$(dirname "$0")/../.." && pwd)"
cd "$SS_ROOT"
# Sondas de la traducción (eerecomp --probes; runtime/src/probe_hooks.cpp del parche defer-8x8): la lista versionada manda
mkdir -p games/saintseiya
cp "$here/config/probes.txt" games/saintseiya/probes.txt
# Perfil del runtime (clang lo usa para ordenar el codigo; CMakeLists.txt del parche pc2-pgo; PS2_PGO=0 compila sin el)
if [ -f "$here/config/pgo/runtime.proftext" ]; then
  mkdir -p runtime/pgo && cp "$here/config/pgo/runtime.proftext" runtime/pgo/runtime.proftext
fi
# El de los telefonos de 32 bits, medido en un Galaxy J2 Prime (lo usa solo la compilacion armeabi-v7a)
if [ -f "$here/config/pgo/runtime_arm32.proftext" ]; then
  mkdir -p runtime/pgo && cp "$here/config/pgo/runtime_arm32.proftext" runtime/pgo/runtime_arm32.proftext
fi
# Funciones reescritas a mano: lista de enganches y codigo (apagado al correr salvo PS2_OVERRIDES; parche function-overrides)
# El paquete publicado no los trae: sin ellos queda la version vacia del parche.
if [ -f "$here/src/overrides/overrides.cpp" ]; then
  cp "$here/config/overrides.txt" games/saintseiya/overrides.txt
  cp "$here/src/overrides/overrides.cpp" runtime/src/overrides.cpp
  rm -f runtime/src/overrides_auto*.inc && rm -rf runtime/src/game   # restos de un reparto anterior
  cp "$here"/src/overrides/overrides_auto*.inc "$here"/src/overrides/{aspect,direct_calls}.inc "$here"/src/overrides/online_menu.{hpp,inc} \
    "$here"/src/overrides/team_battle.inc "$here"/src/overrides/voice_latino.inc runtime/src/
  # Funciones limpias (F-0188): overrides.cpp incluye overrides_clean.cpp; sus modulos game/<modulo>/*_clean.cpp van con game/
  if [ -f "$here/src/overrides/overrides_clean.cpp" ]; then cp "$here/src/overrides/overrides_clean.cpp" runtime/src/; fi
  # Modulos (tools/re/modules.py): los incluyen overrides_manual.cpp y overrides_auto.inc con ruta game/<modulo>/...
  if [ -d "$here/src/overrides/game" ]; then cp -r "$here/src/overrides/game" runtime/src/game; fi
  # Rama feat/manual-structs: funciones vectoriales a mano (overrides.cpp las incluye) y sus enganches
  if [ -f "$here/src/overrides/overrides_manual.cpp" ]; then
    cp "$here/src/overrides/overrides_manual.cpp" runtime/src/
    if [ -f "$here/config/overrides_manual.txt" ]; then
      cat "$here/config/overrides.txt" "$here/config/overrides_manual.txt" | awk '!seen[$0]++' > games/saintseiya/overrides.txt
    fi
  fi
  # overrides.cpp partido en 10 unidades (parche overrides-split, ~28 min -> ~2 min con 10 hilos):
  # overrides.cpp queda como la unidad 0 y overrides_part_*.cpp como las demas
  rm -f runtime/src/overrides_part_*.cpp
  PYTHONUTF8=1 python "$here/tools/run/split_overrides.py" "$here/src/overrides" runtime/src 10
fi
# Sonido del IOP traducido a C++ en esta PC (docs/C1_NATIVO_SSD.md): se usa solo al correr con PS2_NATIVE_IOP=<grupos>
# (ssd, cri_adxi, pad, mc, o all). Es codigo derivado de los modulos del disco: no se versiona. PS2_NATIVE_IOP_BUILD=0 compila
# sin el; si falta algo, tambien.
iop=games/saintseiya/iop/MODULES
if [ "${PS2_NATIVE_IOP_BUILD:-1}" != 0 ] && [ -f runtime/src/iop/native.hpp ] \
  && PYTHONUTF8=1 python -I scripts/disc.py extract "$SS_ISO" games/saintseiya/iop \
    MODULES/{LIBSD,SSD,RSSD,CRI_ADXI,PADMAN,SIO2MAN,SIO2D,DBCMAN,MC2/MC2_D}.IRX >/dev/null \
  && PYTHONUTF8=1 python "$here/tools/run/iop_native.py" runtime/src/iop/native_modules.cpp \
    "ssd=$iop/LIBSD.IRX,$iop/SSD.IRX,$iop/RSSD.IRX" "cri_adxi=$iop/CRI_ADXI.IRX" \
    "pad=$iop/PADMAN.IRX,$iop/SIO2MAN.IRX,$iop/SIO2D.IRX,$iop/DBCMAN.IRX" "mc=$iop/MC2/MC2_D.IRX"; then :
else
  echo "[ss-port] sin modulos del IOP traducidos: PS2_NATIVE_IOP no tendra efecto" >&2
  rm -f runtime/src/iop/native_modules.cpp
fi
exec bash scripts/port.sh saintseiya "$SS_ISO" --native-only "$@"
