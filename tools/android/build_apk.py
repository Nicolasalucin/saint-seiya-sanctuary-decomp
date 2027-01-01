"""Compila libmain.so y arma el APK, sin Gradle: cmake + ninja, javac, d8, aapt2, zipalign y apksigner.

    python tools/android/build_apk.py --runtime <motor compilado para el mismo --abi> --sdl <aar de SDL3 descomprimido> --out <carpeta>

Usa ANDROID_HOME (platforms/android-35, build-tools, ndk) y JAVA_HOME. --keystore/--password-file firman con una clave propia; sin ellos se
crea una de prueba en --out. La clave de las versiones publicadas no esta en el repositorio.
"""
import argparse
import os
import pathlib
import re
import shutil
import subprocess
import sys
import zipfile

ROOT = pathlib.Path(__file__).resolve().parents[2]
SOURCES = ROOT / "android"
TARGET_SDK = 35
ABIS = {"arm64-v8a": "arm64", "armeabi-v7a": "arm32"}  # como se llama el .apk
# El Android mas viejo donde se instala. 21 (Android 5.0) es lo minimo del NDK r28 y de SDL3. Antes del 29 el sistema no tiene variables por hilo y el compilador las imita, mas
# lentas: el de 64 bits pide Android 10, y un telefono de 64 bits mas viejo usa el de 32.
MIN_SDKS = {"arm64-v8a": 29, "armeabi-v7a": 21}
EXE = ".exe" if os.name == "nt" else ""


def run(command, **kw):
    done = subprocess.run([str(c) for c in command], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, encoding="utf8", errors="replace", **kw)
    if done.returncode:
        sys.exit(f"fallo ({done.returncode}): {pathlib.Path(str(command[0])).name}\n{done.stdout[-6000:]}")
    return done.stdout


def newest(folder):
    return max(folder.iterdir(), key=lambda p: [int(n) for n in re.findall(r"\d+", p.name)])


def version_code(name):
    """El numero que Android compara: solo deja actualizar a uno mayor. La v1.1 salio con 10100 y despues la numeracion volvio a 0.2, asi que se cuenta desde 20000."""
    a, b, c = (re.findall(r"\d+", name) + ["0", "0", "0"])[:3]
    return (int(a) + 2) * 10000 + int(b) * 100 + int(c)


def icon(folder):
    """Una estrella dorada de cinco puntas sobre azul noche. Dibujo propio: el paquete no lleva nada del juego."""
    out = folder / "drawable"
    out.mkdir(parents=True, exist_ok=True)
    import math
    points = []
    for i in range(10):
        r, a = (38, 16)[i % 2], math.pi * (i / 5 - 0.5)
        points.append(f"{54 + r * math.cos(a):.2f},{56 + r * math.sin(a):.2f}")
    (out / "icono.xml").write_text(
        '<vector xmlns:android="http://schemas.android.com/apk/res/android" android:width="108dp" android:height="108dp" android:viewportWidth="108" android:viewportHeight="108">\n'
        '    <path android:fillColor="#FF101A3C" android:pathData="M20,0 H88 A20,20 0 0 1 108,20 V88 A20,20 0 0 1 88,108 H20 A20,20 0 0 1 0,88 V20 A20,20 0 0 1 20,0 Z" />\n'
        f'    <path android:fillColor="#FFF0CD6E" android:strokeColor="#FF8C6420" android:strokeWidth="2" android:pathData="M{" L".join(points)} Z" />\n'
        "</vector>\n", encoding="utf8", newline="\n")


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--runtime", type=pathlib.Path, required=True)
    p.add_argument("--sdl", type=pathlib.Path, required=True)
    p.add_argument("--out", type=pathlib.Path, required=True)
    p.add_argument("--version", default="0.2.1")
    p.add_argument("--abi", choices=ABIS, default="arm64-v8a", help="armeabi-v7a es para telefonos de 32 bits")
    p.add_argument("--jobs", type=int, default=max(1, (os.cpu_count() or 2) - 1))
    p.add_argument("--keystore", type=pathlib.Path)
    p.add_argument("--password-file", type=pathlib.Path)
    p.add_argument("--notices", type=pathlib.Path, help="licencias de terceros que van dentro del APK")
    p.add_argument("--id", help="otro nombre de paquete: queda instalada al lado de la app publicada, con sus propios datos (para probar)")
    a = p.parse_args()
    min_sdk = MIN_SDKS[a.abi]
    sdk = pathlib.Path(os.environ["ANDROID_HOME"])
    java = pathlib.Path(os.environ["JAVA_HOME"]) / "bin"
    tools, ndk = newest(sdk / "build-tools"), newest(sdk / "ndk")
    platform = sdk / "platforms" / f"android-{TARGET_SDK}" / "android.jar"
    strip = next(ndk.glob("toolchains/llvm/prebuilt/*/bin/llvm-strip" + EXE))
    out = a.out.resolve()
    work = out / "apk"
    shutil.rmtree(work, ignore_errors=True)
    for name in ("clases", "dex", "res", f"lib/{a.abi}"):
        (work / name).mkdir(parents=True)

    native = out / "native"
    run(["cmake", "-S", ROOT, "-B", native, "-G", "Ninja", f"-DCMAKE_TOOLCHAIN_FILE={(ndk / 'build/cmake/android.toolchain.cmake').as_posix()}", f"-DANDROID_ABI={a.abi}",
         f"-DANDROID_PLATFORM=android-{min_sdk}", "-DANDROID_STL=c++_static", "-DCMAKE_BUILD_TYPE=Release", "-DCMAKE_CXX_FLAGS_RELEASE=-O3 -DNDEBUG", f"-DSS_RUNTIME={a.runtime.resolve().as_posix()}",
         f"-DSS_SDL3_AAR={a.sdl.resolve().as_posix()}"])
    run(["cmake", "--build", native, "--target", "saintseiya", "-j", a.jobs])
    libraries = {"libmain.so": native / "libmain.so", "libSDL3.so": a.sdl / f"prefab/modules/SDL3-shared/libs/android.{a.abi}/libSDL3.so"}
    for name, source in libraries.items():
        run([strip, "--strip-unneeded", "-o", work / "lib" / a.abi / name, source])

    sources = sorted(str(f) for f in (SOURCES / "java").rglob("*.java"))
    run([java / f"javac{EXE}", "-encoding", "UTF-8", "--release", "11", "-Xlint:-options", "-nowarn", "-cp", os.pathsep.join([str(platform), str(a.sdl / "classes.jar")]), "-d", work / "clases", *sources])
    classes = sorted(str(f) for f in (work / "clases").rglob("*.class"))
    run([java / f"java{EXE}", "-cp", tools / "lib/d8.jar", "com.android.tools.r8.D8", "--release", "--min-api", min_sdk, "--lib", platform, "--output", work / "dex", a.sdl / "classes.jar", *classes])

    shutil.copytree(SOURCES / "res", work / "res", dirs_exist_ok=True)
    icon(work / "res")
    run([tools / f"aapt2{EXE}", "compile", "--dir", work / "res", "-o", work / "res.zip"])
    raw = work / "sin_firma.apk"
    run([tools / f"aapt2{EXE}", "link", "-I", platform, "--manifest", SOURCES / "AndroidManifest.xml", "--min-sdk-version", min_sdk, "--target-sdk-version", TARGET_SDK, "--version-code", version_code(a.version),
         "--version-name", a.version, *(["--rename-manifest-package", a.id] if a.id else []), "-o", raw, work / "res.zip"])
    with zipfile.ZipFile(raw, "a", zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        z.write(work / "dex/classes.dex", "classes.dex")
        for name in libraries:
            z.write(work / "lib" / a.abi / name, f"lib/{a.abi}/{name}")
        for name in ("programas.txt", "programas_mejorado.txt"):
            z.write(SOURCES / "assets" / name, "assets/" + name)
        for file in (ROOT / "LICENSE", a.notices):
            if file and file.is_file():
                z.write(file, f"assets/licencias/{file.name}")

    keystore, password = a.keystore, a.password_file
    if not keystore:
        keystore, password = out / "prueba.p12", out / "prueba.txt"
        if not keystore.exists():
            password.write_text("prueba", encoding="ascii")
            run([java / f"keytool{EXE}", "-genkeypair", "-keystore", keystore, "-storetype", "PKCS12", "-storepass:file", password, "-alias", "juego", "-keyalg", "RSA", "-keysize", "3072", "-validity", "10950", "-dname",
                 "CN=SaintSeiya Recomp (prueba)"])
    apk = out / f"SaintSeiya_Recomp_v{a.version}_Android_{ABIS[a.abi]}.apk"
    aligned = work / "alineado.apk"
    run([tools / f"zipalign{EXE}", "-f", "-P", "16", "4", raw, aligned])
    signer = tools / "lib/apksigner.jar"
    run([java / f"java{EXE}", "-jar", signer, "sign", "--ks", keystore, "--ks-pass", f"file:{password}", "--v4-signing-enabled", "false", "--out", apk, aligned])
    run([java / f"java{EXE}", "-jar", signer, "verify", "--min-sdk-version", min_sdk, apk])
    print(f"{apk} {apk.stat().st_size / 1e6:.1f} MB")


if __name__ == "__main__":
    main()
