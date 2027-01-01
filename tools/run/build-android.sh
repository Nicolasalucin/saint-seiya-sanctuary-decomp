#!/usr/bin/env bash
# El juego para telefonos Android, en un .apk que se instala directo. Sin ABI, el de 64 bits (arm64-v8a); con ABI=armeabi-v7a, el de 32. Cada uno con su carpeta de salida.
#   ANDROID_HOME=<sdk> ANDROID_NDK=<ndk r28> [ABI=armeabi-v7a] tools/run/build-android.sh <SS_RUNTIME> <C++ del juego> <carpeta de salida> [trabajos] [-- argumentos de build_apk.py]
# SS_RUNTIME: el motor (tools/run/setup-runtime.sh). C++ del juego: el que genera prepare-game.sh. Hacen falta tambien, con sus variables:
#   WGPU_ANDROID   wgpu-native para Android y esa ABI, de la misma version que la de Windows (include/ y lib/libwgpu_native.a)
#   SDL3_ANDROID   el .aar de SDL3 descomprimido
#   JAVA_HOME      un JDK 17
# Deja todo en la carpeta de salida; no toca las compilaciones de Windows.
set -euo pipefail
[ $# -ge 3 ] || { sed -n '2,9p' "$0"; exit 2; }
win() { if command -v cygpath > /dev/null; then cygpath -m "$1"; else echo "$1"; fi; }
here=$(win "$(cd "$(dirname "$0")/../.." && pwd)"); rt=$(win "$(cd "$1" && pwd)"); gen=$(win "$(cd "$2" && pwd)"); mkdir -p "$3"; out=$(win "$(cd "$3" && pwd)"); shift 3
jobs=8; if [ $# -gt 0 ] && [ "$1" != -- ]; then jobs=$1; shift; fi; [ "${1:-}" = -- ] && shift
: "${ANDROID_HOME:?}" "${ANDROID_NDK:?}" "${WGPU_ANDROID:?}" "${SDL3_ANDROID:?}"
abi=${ABI:-arm64-v8a}
case $abi in
  arm64-v8a) tag=arm64; api=29; cpu="-march=armv8-a+simd+crc -mtune=cortex-a73" ;;
  armeabi-v7a) tag=arm32; api=21; cpu="-mthumb -march=armv7-a -mfpu=neon -mtune=cortex-a53" ;;
  *) echo "ABI: arm64-v8a o armeabi-v7a" >&2; exit 2 ;;
esac
ndk=$(win "$ANDROID_NDK"); llvm=$(ls -d "$ndk"/toolchains/llvm/prebuilt/*/ | head -1)bin; exe=; [ -e "$llvm/llvm-profdata.exe" ] && exe=.exe
mkdir -p "$out/rt/third_party" "$out/perfil"
for d in runtime host; do
  [ -e "$out/rt/$d" ] || if command -v cygpath > /dev/null; then MSYS2_ARG_CONV_EXCL='*' cmd /c mklink /J "$(cygpath -w "$out/rt/$d")" "$(cygpath -w "$rt/$d")" > /dev/null; else ln -s "$rt/$d" "$out/rt/$d"; fi
done
[ -e "$out/rt/third_party/wgpu-native" ] || cp -r "$WGPU_ANDROID" "$out/rt/third_party/wgpu-native"
# -ffp-contract=off y -fsigned-char: las cuentas y los textos dan lo mismo que en la PC
flags="$cpu -ffp-contract=off -fsigned-char -fvisibility=hidden -fno-stack-protector"
common=(-G Ninja -DCMAKE_BUILD_TYPE=Release "-DCMAKE_TOOLCHAIN_FILE=$ndk/build/cmake/android.toolchain.cmake" -DANDROID_ABI=$abi -DANDROID_PLATFORM=android-$api -DANDROID_STL=c++_static
  "-DCMAKE_CXX_FLAGS_RELEASE=-O3 -DNDEBUG" "-DPS2_WGPU_DIR=$out/rt/third_party/wgpu-native")
engine="$out/rt/build/runtime-native-$tag"; game="$out/rt/build/native-saintseiya"
cmake -S "$rt" -B "$engine" "${common[@]}" "-DCMAKE_CXX_FLAGS=$flags" "-DPS2_PROFDATA=$llvm/llvm-profdata$exe"
ninja -C "$engine" -j"$jobs" ps2runtime
# lo que mas se usa del juego en una pelea, medido en un telefono de cada clase (config/pgo/juego_arm64.proftext y juego_arm32.proftext)
"$llvm/llvm-profdata$exe" merge -o "$out/perfil/juego.profdata" "$here/config/pgo/juego_$tag.proftext"
use=" -fprofile-use=$out/perfil/juego.profdata -mllvm -static-func-full-module-prefix=false -Wno-profile-instr-unprofiled -Wno-profile-instr-out-of-date"
if [ $tag = arm64 ]; then use="$use -fsplit-machine-functions"; fi
cmake -S "$rt" -B "$game" "${common[@]}" "-DCMAKE_CXX_FLAGS=$flags$use" "-DPS2_GENERATED=$gen" "-DPS2_RUNTIME_LIB=$engine/libps2runtime.a"
ninja -C "$game" -j"$jobs" ps2game
python "$here/tools/android/build_apk.py" --abi "$abi" --runtime "$out/rt" --sdl "$(win "$SDL3_ANDROID")" --out "$out/apk" --jobs "$jobs" "$@"
