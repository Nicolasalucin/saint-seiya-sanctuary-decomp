#!/usr/bin/env bash
# saintseiya_sse41.exe: el mismo juego que saintseiya.exe, compilado con SSE4.1 en vez de AVX2, para procesadores sin AVX2 (issue #1).
# Va al lado de saintseiya.exe, que lo abre solo cuando hace falta (src/app/cpu_check.cpp). Hace falta haber compilado antes el normal.
#   tools/run/build-sse41.sh <SS_RUNTIME> <carpeta de salida> [trabajos]
# Deja todo en la carpeta de salida y no toca el build normal: rt/ (enlaces al motor y su build propio) y native/saintseiya_sse41.exe.
set -euo pipefail
[ $# -ge 2 ] || { sed -n '2,6p' "$0"; exit 2; }
here=$(cd "$(dirname "$0")/../.." && pwd); win() { if command -v cygpath > /dev/null; then cygpath -m "$1"; else echo "$1"; fi; }
rt=$(win "$(cd "$1" && pwd)"); mkdir -p "$2"; out=$(win "$(cd "$2" && pwd)"); jobs=${3:-8}
old="$rt/build/native-saintseiya/CMakeCache.txt"
[ -f "$old" ] || { echo "falta $old: compila antes el juego normal (tools/run/ss-port.sh)" >&2; exit 2; }
value() { sed -n "s/^$1:[A-Z]*=//p" "$2" | head -1; }
flags="-msse4.1 -ffp-contract=off"   # -ffp-contract=off como el normal: las cuentas tienen que dar lo mismo
common=(-G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_CXX_COMPILER=$(value CMAKE_CXX_COMPILER "$old")" "-DCMAKE_CXX_FLAGS=$flags" "-DPS2_WGPU_DIR=$rt/third_party/wgpu-native")
main=$(ls -d "$rt"/build/runtime-native-*/ | head -1)
engine="$out/rt/build/runtime-native-sse41"; game="$out/rt/build/native-saintseiya"
cmake -S "$rt" -B "$engine" "${common[@]}" "-DPS2_PROFDATA=$(value PS2_PROFDATA "${main}CMakeCache.txt")"
ninja -C "$engine" -j"$jobs" ps2runtime
cmake -S "$rt" -B "$game" "${common[@]}" "-DPS2_GENERATED=$(value PS2_GENERATED "$old")" "-DPS2_RUNTIME_LIB=$engine/libps2runtime.a" "-DSDL2_DIR=$(value SDL2_DIR "$old")"
ninja -C "$game" -j"$jobs" ps2game
# CMakeLists.txt busca el motor, sus cabeceras y sus bibliotecas dentro de SS_RUNTIME
for d in runtime host third_party; do
  [ -e "$out/rt/$d" ] || if command -v cygpath > /dev/null; then MSYS2_ARG_CONV_EXCL='*' cmd /c mklink /J "$(cygpath -w "$out/rt/$d")" "$(cygpath -w "$rt/$d")" > /dev/null; else ln -s "$rt/$d" "$out/rt/$d"; fi
done
normal=$(win "$here")/build/native/CMakeCache.txt
cmake -S "$(win "$here")" -B "$out/native" -G Ninja "-DCMAKE_CXX_COMPILER=$(value CMAKE_CXX_COMPILER "$normal")" "-DSDL3_DIR=$(value SDL3_DIR "$normal")" "-DSS_RUNTIME=$out/rt"
ninja -C "$out/native" -j"$jobs" saintseiya
echo "listo: $out/native/saintseiya_sse41.exe"
