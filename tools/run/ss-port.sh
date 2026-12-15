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
# Funciones reescritas a mano: lista de enganches y codigo (apagado al correr salvo PS2_OVERRIDES; parche function-overrides)
# El paquete publicado no los trae: sin ellos queda la version vacia del parche.
if [ -f "$here/src/overrides/overrides.cpp" ]; then
  cp "$here/config/overrides.txt" games/saintseiya/overrides.txt
  cp "$here/src/overrides/overrides.cpp" runtime/src/overrides.cpp
  rm -f runtime/src/overrides_auto*.inc && rm -rf runtime/src/game   # restos de un reparto anterior
  cp "$here"/src/overrides/overrides_auto*.inc "$here/src/overrides/aspect.inc" "$here"/src/overrides/online_menu.{hpp,inc} \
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
fi
exec bash scripts/port.sh saintseiya "$SS_ISO" --native-only "$@"
