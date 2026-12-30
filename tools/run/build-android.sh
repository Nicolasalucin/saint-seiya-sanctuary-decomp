#!/usr/bin/env bash
# El juego para telefonos Android (arm64-v8a), en un .apk que se instala directo.
#   ANDROID_HOME=<sdk> ANDROID_NDK=<ndk r28> tools/run/build-android.sh <SS_RUNTIME> <C++ del juego> <carpeta de salida> [trabajos] [-- argumentos de build_apk.py]
# SS_RUNTIME: el motor (tools/run/setup-runtime.sh). C++ del juego: el que genera prepare-game.sh. Hacen falta tambien, con sus variables:
#   WGPU_ANDROID   wgpu-native para Android arm64, de la misma version que la de Windows (include/ y lib/libwgpu_native.a)
#   SDL3_ANDROID   el .aar de SDL3 descomprimido
#   JAVA_HOME      un JDK 17
# Deja todo en la carpeta de salida; no toca las compilaciones de Windows.
set -euo pipefail
[ $# -ge 3 ] || { sed -n '2,9p' "$0"; exit 2; }
win() { if command -v cygpath > /dev/null; then cygpath -m "$1"; else echo "$1"; fi; }
here=$(win "$(cd "$(dirname "$0")/../.." && pwd)"); rt=$(win "$(cd "$1" && pwd)"); gen=$(win "$(cd "$2" && pwd)"); mkdir -p "$3"; out=$(win "$(cd "$3" && pwd)"); shift 3
jobs=8; if [ $# -gt 0 ] && [ "$1" != -- ]; then jobs=$1; shift; fi; [ "${1:-}" = -- ] && shift
: "${ANDROID_HOME:?}" "${ANDROID_NDK:?}" "${WGPU_ANDROID:?}" "${SDL3_ANDROID:?}"
ndk=$(win "$ANDROID_NDK"); llvm=$(ls -d "$ndk"/toolchains/llvm/prebuilt/*/ | head -1)bin; exe=; [ -e "$llvm/llvm-profdata.exe" ] && exe=.exe
mkdir -p "$out/rt/third_party" "$out/perfil"
for d in runtime host; do
  [ -e "$out/rt/$d" ] || if command -v cygpath > /dev/null; then MSYS2_ARG_CONV_EXCL='*' cmd /c mklink /J "$(cygpath -w "$out/rt/$d")" "$(cygpath -w "$rt/$d")" > /dev/null; else ln -s "$rt/$d" "$out/rt/$d"; fi
done
[ -e "$out/rt/third_party/wgpu-native" ] || cp -r "$WGPU_ANDROID" "$out/rt/third_party/wgpu-native"
# -ffp-contract=off y -fsigned-char: las cuentas y los textos dan lo mismo que en la PC
flags="-march=armv8-a+simd+crc -mtune=cortex-a73 -ffp-contract=off -fsigned-char -fvisibility=hidden -fno-stack-protector"
common=(-G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_TOOLCHAIN_FILE=$ndk/build/cmake/android.toolchain.cmake" -DANDROID_ABI=arm64-v8a -DANDROID_PLATFORM=android-29 -DANDROID_STL=c++_static
  "-DCMAKE_CXX_FLAGS_RELEASE=-O3 -DNDEBUG" "-DPS2_WGPU_DIR=$out/rt/third_party/wgpu-native")
engine="$out/rt/build/runtime-native-arm64"; game="$out/rt/build/native-saintseiya"
cmake -S "$rt" -B "$engine" "${common[@]}" "-DCMAKE_CXX_FLAGS=$flags" "-DPS2_PROFDATA=$llvm/llvm-profdata$exe"
ninja -C "$engine" -j"$jobs" ps2runtime
# lo que mas se usa del juego en una pelea, medido en un telefono (config/pgo/juego_arm64.proftext)
"$llvm/llvm-profdata$exe" merge -o "$out/perfil/juego.profdata" "$here/config/pgo/juego_arm64.proftext"
use="-fprofile-use=$out/perfil/juego.profdata -mllvm -static-func-full-module-prefix=false -Wno-profile-instr-unprofiled -Wno-profile-instr-out-of-date"
cmake -S "$rt" -B "$game" "${common[@]}" "-DCMAKE_CXX_FLAGS=$flags $use -fsplit-machine-functions" "-DPS2_GENERATED=$gen" "-DPS2_RUNTIME_LIB=$engine/libps2runtime.a"
ninja -C "$game" -j"$jobs" ps2game
python "$here/tools/android/build_apk.py" --runtime "$out/rt" --sdl "$(win "$SDL3_ANDROID")" --out "$out/apk" --jobs "$jobs" "$@"
