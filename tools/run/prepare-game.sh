#!/usr/bin/env bash
# De la ISO del usuario al juego listo para jugar, en un solo comando (lo que corre el boton "Preparar el juego" del launcher):
#   1. runtime: clona ps2-native-recomp y aplica los parches si $SS_ROOT no lo tiene (tools/run/setup-runtime.sh)
#   2. extrae SLES_532.01 de la ISO a extracted/ si falta (tools/iso/extract.py)
#   3. escribe games/saintseiya/entries.txt con la tabla de constructores del ejecutable (tools/re/ctor_table.py)
#   4. traduce y compila (tools/run/ss-port.sh -> scripts/port.sh), con una corrida de exploracion hasta una pelea
#   5. compila el ejecutable nativo (CMakeLists.txt) y deja saintseiya(.exe) en la carpeta del paquete, junto a mods/
# Uso (Git Bash):  SS_ISO=/c/ruta/imagen.iso [SS_ROOT=/c/ruta/ps2-native-recomp] bash tools/run/prepare-game.sh
# Salida: saintseiya(.exe) en esta carpeta, $SS_ROOT/build/native-saintseiya/ps2run(.exe) y $SS_ROOT/games/saintseiya/. Tarda decenas de minutos la primera vez.
# Todo lo generado queda fuera del repo (extracted/ esta ignorado por git); nada de esto se versiona ni se comparte.
set -euo pipefail
: "${SS_ISO:?definí SS_ISO con la ruta de tu imagen (formato /c/...)}"
here="$(cd "$(dirname "$0")/../.." && pwd)"
export SS_ROOT="${SS_ROOT:-/c/ss-port/ps2-native-recomp}"
[ -f "$SS_ISO" ] || { echo "no existe la imagen: $SS_ISO" >&2; exit 1; }
win() { if command -v cygpath >/dev/null 2>&1; then cygpath -m "$1"; else printf '%s' "$1"; fi; }
PY="${SS_PYTHON:-python}"
command -v "$PY" >/dev/null 2>&1 || PY=python3
# clang: el proyecto solo compila con clang. Si no esta en el PATH, se busca el llvm-mingw instalado con winget.
if ! command -v clang++ >/dev/null 2>&1 && [ -n "${LOCALAPPDATA:-}" ]; then
  for d in "$(cygpath -u "$LOCALAPPDATA" 2>/dev/null)"/Microsoft/WinGet/Packages/MartinStorsjo.LLVM-MinGW.UCRT_*/llvm-mingw-*/bin; do
    [ -x "$d/clang++.exe" ] && export PATH="$d:$PATH" && echo "[prepare] clang++ de $d" && break
  done
fi
for tool in git cmake ninja clang++; do
  command -v "$tool" >/dev/null 2>&1 || { echo "[prepare] falta $tool: instalalo y ponelo en el PATH (ver README.md; clang++ es winget install --id MartinStorsjo.LLVM-MinGW.UCRT)" >&2; exit 1; }
done
t0=$(date +%s)
step() { echo "[prepare] $(( $(date +%s) - t0 )) s - paso $1"; }

step "1/5: runtime"
bash "$here/tools/run/setup-runtime.sh"
# decodificador Ogg Vorbis para --custom-audio (version fija, SHA-256). Si no se puede bajar, se sigue: solo faltarian los .ogg
"$PY" -I "$here/tools/audio/fetch_stb.py" --root "$(win "$SS_ROOT")" || echo "[prepare] sin stb_vorbis: --custom-audio no podra leer .ogg (si .wav y .adx)"

step "2/5: ejecutable extraido"
elf="$here/extracted/SLES_532.01"
if [ -f "$elf" ]; then
  echo "[prepare] ya esta $elf"
else
  "$PY" -I "$here/tools/iso/extract.py" --iso "$(win "$SS_ISO")"
  [ -f "$elf" ] || { echo "la extraccion no dejo $elf" >&2; exit 1; }
fi

step "3/5: tabla de entradas"
mkdir -p "$SS_ROOT/games/saintseiya"
"$PY" -I "$here/tools/re/ctor_table.py" --elf "$(win "$elf")" --start 0x4B9530 --end 0x4B9610 --entries-out "$(win "$SS_ROOT/games/saintseiya/entries.txt")"
# entradas extra versionadas (config/entries_extra.txt, F-0137): sin los comentarios, que el traductor no lee
grep -v '^#' "$here/config/entries_extra.txt" >> "$SS_ROOT/games/saintseiya/entries.txt"

# ss-run.sh y el propio ps2run esperan la imagen en games/saintseiya/disc.iso (sin ella el IOP no carga modulos: "0 submits").
# Enlace duro si el volumen lo permite; si no, copia. No pisa una imagen que ya este.
if [ ! -f "$SS_ROOT/games/saintseiya/disc.iso" ]; then
  ln "$SS_ISO" "$SS_ROOT/games/saintseiya/disc.iso" 2>/dev/null || cp "$SS_ISO" "$SS_ROOT/games/saintseiya/disc.iso"
  echo "[prepare] imagen dejada en $SS_ROOT/games/saintseiya/disc.iso"
fi

step "4/5: traduccion y compilacion"
presses=()
while IFS= read -r line; do
  case "$line" in ''|'#'*) continue ;; esac
  presses+=(--press "$line")
done < "$here/config/explore_presses.txt"
bash "$here/tools/run/ss-port.sh" --rounds "${SS_ROUNDS:-1}" --frames "${SS_EXPLORE_FRAMES:-9000}" "${presses[@]}"

step "5/5: ejecutable nativo (saintseiya)"
# Si falla, se avisa y se sale con codigo 3: ps2run ya quedo compilado, y volver a correr este script retoma desde aca casi directo.
native() {
  case "$(uname -s)" in
    MINGW*|MSYS*)
      [ -f "$here/build/sdl3/lib/cmake/SDL3/SDL3Config.cmake" ] || "$PY" -I "$here/tools/setup/fetch_sdl3.py" || return 1
      ;;
  esac
  local b="$here/build/native"
  cmake -S "$(win "$here")" -B "$(win "$b")" -G Ninja -DCMAKE_CXX_COMPILER=clang++ -DSS_RUNTIME="$(win "$SS_ROOT")" || return 1
  cmake --build "$(win "$b")" --target saintseiya --parallel "${PS2_JOBS:-$(nproc 2>/dev/null || echo 4)}" || return 1
  local f
  for f in saintseiya.exe saintseiya SDL3.dll dxcompiler.dll dxil.dll; do
    if [ -f "$b/$f" ] && { [ "$f" != saintseiya ] || [ ! -f "$b/saintseiya.exe" ]; }; then cp -f "$b/$f" "$here/$f" || return 1; fi
  done
  # en Windows no abre sin SDL3.dll al lado
  if [ -f "$here/saintseiya.exe" ]; then [ -f "$here/SDL3.dll" ] || { echo "[prepare] falta SDL3.dll en $b" >&2; return 1; }
  else [ -f "$here/saintseiya" ]; fi
}
native_ok=1
native || native_ok=0
echo "[prepare] $(( $(date +%s) - t0 )) s - listo"
if [ "$native_ok" = 1 ]; then
  echo "[prepare] saintseiya: $here (abrilo con doble clic; las opciones estan en README.md)"
else
  echo "[prepare] no se pudo compilar saintseiya (mira el error de arriba; si esta abierto, cerralo). ps2run quedo listo igual" >&2
fi
for exe in "$SS_ROOT/build/native-saintseiya/ps2run.exe" "$SS_ROOT/build/native-saintseiya/ps2run"; do
  [ -f "$exe" ] && echo "[prepare] ps2run: $exe" && exit $(( native_ok ? 0 : 3 ))
done
echo "[prepare] no encuentro ps2run en $SS_ROOT/build/native-saintseiya" >&2
exit 1
