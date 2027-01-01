"""Prueba el APK en un telefono conectado por adb: instala, abre, junta registro, capturas, memoria, placa y temperatura.

    python tools/android/adb_diag.py instala <apk>
    python tools/android/adb_diag.py corre <etiqueta> <segundos> [--env A=1;B=2] [--foto 20,40] [--perfil 30:10] -- <argumentos del juego>
    python tools/android/adb_diag.py para

Solo toca el paquete propio y su carpeta (getExternalFilesDir). No reinicia el telefono, no cambia ajustes, no pide root y no mira otras
carpetas. Si el telefono se calienta (estado termico 2 o mas) corta la corrida y avisa. Al terminar cierra el juego.
Los argumentos llegan a la app solo si existe `permitir_pruebas` en su carpeta: lo crea y lo borra este programa.
Salidas en --out (de fabrica $ANDROID_DIAG o una carpeta android_diag en la de temporales, y adentro <etiqueta>): juego.log, logcat.txt, fotos y resumen.json.
"""
import argparse
import json
import os
import pathlib
import re
import statistics
import subprocess
import sys
import tempfile
import time

CODE = "com.nicolasalucin.saintseiya"
PACKAGE = os.environ.get("ANDROID_PACKAGE", CODE)  # una copia de prueba instalada al lado: build_apk.py --id
FILES = f"/sdcard/Android/data/{PACKAGE}/files"
HOT = 2  # THERMAL_STATUS_MODERATE


def sdk():
    return pathlib.Path(os.environ["ANDROID_HOME"])


def adb(*command, check=False, raw=False, timeout=120):
    done = subprocess.run([str(sdk() / "platform-tools/adb"), *command], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, timeout=timeout)
    if check and done.returncode:
        sys.exit(done.stdout.decode("utf8", "replace"))
    return done.stdout if raw else done.stdout.decode("utf8", "replace").replace("\r\n", "\n")


def shell(line, **kw):
    return adb("shell", line, **kw)


def heat():
    text = shell("dumpsys thermalservice; dumpsys battery | grep temperature")
    status = re.search(r"Thermal Status: (\d)", text)
    parts = {n: float(v) for v, n in re.findall(r"Temperature\{mValue=([\d.]+), mType=\d+, mName=(\w+)", text.split("Current temperatures from HAL")[-1])}
    battery = re.search(r"temperature: (\d+)", text)
    return int(status.group(1)) if status else -1, int(battery.group(1)) / 10 if battery else 0.0, parts


def quoted(text):
    return "'" + text.replace("'", "'\\''") + "'"


def stop():
    shell(f"am force-stop {PACKAGE}")


def install(apk):
    print(adb("install", "-r", str(apk), timeout=300).strip().splitlines()[-1])


def frames(log):
    """Lo que escribe el juego cada 2 s: [window] cuadro N: X por segundo, Y imagenes por segundo..."""
    return [(int(a), float(b), float(c)) for a, b, c in re.findall(r"\[window\] cuadro (\d+): ([\d.]+) por segundo, ([\d.]+) im", log)]


SAMPLER = "while :; do echo @; cat /sys/devices/system/cpu/cpu*/cpufreq/scaling_cur_freq; cat /sys/class/kgsl/kgsl-3d0/gpubusy; sleep 1; done & top -H -b -d 2 -m 24 -s 9 -p $(pidof " + PACKAGE + ")"


def telemetry(text):
    """Por hilo (% de un nucleo, media y maximo), frecuencia media de cada grupo de nucleos y ocupacion de la placa."""
    threads, freqs, busy = {}, [], []
    lines = text.splitlines()
    tops = max(1, sum("%cpu" in x and "%idle" in x for x in lines) - 1)
    seen = 0
    for i, x in enumerate(lines):
        if x == "@":
            numbers = [int(v) for v in lines[i + 1 : i + 9] if v.strip().isdigit()]
            if len(numbers) == 8:
                freqs.append(numbers)
            pair = re.fullmatch(r"\s*(\d+)\s+(\d+)\s*", lines[i + 9]) if i + 9 < len(lines) else None
            if pair and int(pair[2]):
                busy.append(100 * int(pair[1]) / int(pair[2]))
        elif "%cpu" in x and "%idle" in x:
            seen += 1
        elif seen > 1 and (m := re.match(r"\s*(\d+) \S+\s+-?\S+\s+-?\d+\s+\S+\s+\S+\s+\S+\s+\S\s*([\d.]+)\s+[\d.]+\s+[\d:.]+\s+(.+?)\s{1,}com\.", x)):
            threads.setdefault(f"{m[3]}#{m[1]}", []).append(float(m[2]))
    table = sorted(((n, round(sum(v) / tops, 1), max(v)) for n, v in threads.items()), key=lambda x: -x[1])
    return {"hilos": [x for x in table if x[1] >= 0.5], "mhz": [round(statistics.mean(f[k] for f in freqs) / 1000) for k in (0, 4)] if freqs else [],
            "placa_pct": round(statistics.mean(busy), 1) if busy else None}


def run(a):
    out = a.out / a.tag
    out.mkdir(parents=True, exist_ok=True)
    status, battery, _ = heat()
    if status >= HOT:
        sys.exit(f"el telefono esta caliente (estado {status}, bateria {battery}): esperar")
    stop()
    shell(f"touch {FILES}/permitir_pruebas; rm -f {FILES}/saves/saintseiya.log")
    adb("logcat", "-c")
    extras = f"--es args {quoted(' '.join(a.game))}" if a.game else ""
    a.env = "PS2_TELEMETRY=1" + (";" + a.env if a.env else "")
    if a.env:
        extras += f" --es env {quoted(a.env)}"
    started = time.time()
    print(shell(f"am start -W -n {PACKAGE}/{CODE}.JuegoActivity {extras}").strip().splitlines()[-2:])
    photos, series, hot = sorted(float(x) for x in a.foto.split(",") if x), [], False
    profile = [float(x) for x in a.perfil.split(":")] if a.perfil else None
    recorder = sampler = None
    while (now := time.time() - started) < a.seconds:
        time.sleep(max(0.0, min(1.0, a.seconds - now)))
        now = time.time() - started
        pid = shell(f"pidof {PACKAGE}").split()
        if not pid:
            print(f"termino solo a los {now:.0f} s")
            break
        if sampler is None and a.hilos and now >= a.hilos:
            sampler = subprocess.Popen([str(sdk() / "platform-tools/adb"), "shell", SAMPLER], stdout=open(out / "hilos.txt", "wb"), stderr=subprocess.STDOUT)
        if photos and now >= photos[0]:
            (out / f"foto_{int(photos.pop(0)):03d}.png").write_bytes(adb("exec-out", "screencap", "-p", raw=True))
        if profile and recorder is None and now >= profile[0]:
            recorder = subprocess.Popen([str(sdk() / "platform-tools/adb"), "shell", f"simpleperf record --app {PACKAGE} -e cpu-clock:u -f 1000 --call-graph fp --duration {profile[1]:.0f} -o /data/local/tmp/ss_perf.data"],
                                        stdout=subprocess.DEVNULL, stderr=subprocess.STDOUT)
        if not series or now - series[-1]["s"] >= a.cada:
            status, battery, parts = heat()
            mem = shell(f"dumpsys meminfo -s {PACKAGE}")
            pss, graphics = re.search(r"TOTAL PSS:\s+(\d+)", mem), re.search(r"Graphics:\s+(\d+)", mem)
            series.append({"s": round(now, 1), "termico": status, "bateria": battery, "partes": parts, "pss_mb": int(pss.group(1)) // 1024 if pss else 0, "graficos_mb": int(graphics.group(1)) // 1024 if graphics else 0})
            if status >= HOT:
                hot = True
                print(f"estado termico {status} a los {now:.0f} s: se corta")
                break
    if sampler:
        sampler.terminate()
        shell("pkill -u shell top")
    if recorder:
        recorder.wait()
        adb("pull", "/data/local/tmp/ss_perf.data", str(out / "perf.data"))
        shell("rm -f /data/local/tmp/ss_perf.data")
    log = shell(f"cat {FILES}/saves/saintseiya.log")
    (out / "juego.log").write_text(log, encoding="utf8", newline="\n")
    lines = adb("logcat", "-d", "-v", "threadtime", "SaintSeiya:V", "SDL:V", "SDL/APP:V", "AndroidRuntime:E", "DEBUG:V", "libc:F", "wgpu:W", "vulkan:W", "Adreno:W", "AAudio:W", "AudioTrack:W", "*:S")
    (out / "logcat.txt").write_text(lines, encoding="utf8", newline="\n")
    if "backtrace:" in lines and a.symbols:
        stack = next(iter(sorted((sdk() / "ndk").iterdir()))) / ("ndk-stack.cmd" if os.name == "nt" else "ndk-stack")
        text = subprocess.run([str(stack), "-sym", str(a.symbols), "-dump", str(out / "logcat.txt")], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True).stdout
        (out / "caida.txt").write_text(text, encoding="utf8")
        print("CAIDA:\n" + text[:3000])
    if not a.sigue:
        stop()
        shell(f"rm -f {FILES}/permitir_pruebas")
    w = [x for x in frames(log) if a.desde <= x[0]]
    result = {"etiqueta": a.tag, "logica_fps": round(statistics.median(x[1] for x in w), 1) if w else None, "logica_min": min((x[1] for x in w), default=None), "pantalla_fps": round(statistics.median(x[2] for x in w), 1) if w else None,
              "ultimo_cuadro": w[-1][0] if w else None, "pss_mb": max((x["pss_mb"] for x in series), default=0), "graficos_mb": max((x["graficos_mb"] for x in series), default=0),
              "bateria": [series[0]["bateria"], series[-1]["bateria"]] if series else [], "termico": max((x["termico"] for x in series), default=-1), "caida": "backtrace:" in lines or "FATAL EXCEPTION" in lines, "caliente": hot}
    if sampler:
        result.update(telemetry((out / "hilos.txt").read_text(encoding="utf8", errors="replace").replace("\r", "")))
    if pace := [m for m in re.findall(r"\[ritmo\] cuadro (\d+): (\d+) imagenes, p50 ([\d.]+) ms, p95 ([\d.]+) ms, p99 ([\d.]+) ms, maximo ([\d.]+) ms, (\d+) lentas, cortes de sonido (\d+)", log) if int(m[0]) >= a.desde]:
        result.update(p50_ms=statistics.median(float(m[2]) for m in pace), p95_ms=statistics.median(float(m[3]) for m in pace), peor_ms=max(float(m[5]) for m in pace), lentas=sum(int(m[6]) for m in pace), cortes_sonido=int(pace[-1][7]) - int(pace[0][7]))
    (out / "resumen.json").write_text(json.dumps({**result, "serie": series}, indent=1), encoding="utf8")
    print(json.dumps(result))


def main():
    argv, game = sys.argv[1:], []
    if "--" in argv:
        argv, game = argv[: argv.index("--")], argv[argv.index("--") + 1 :]
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = p.add_subparsers(dest="what", required=True)
    sub.add_parser("instala").add_argument("apk", type=pathlib.Path)
    sub.add_parser("para")
    r = sub.add_parser("corre")
    r.add_argument("tag")
    r.add_argument("seconds", type=float)
    r.add_argument("--env", default="")
    r.add_argument("--foto", default="")
    r.add_argument("--perfil", default="", help="segundo:duracion de simpleperf")
    r.add_argument("--cada", type=float, default=10)
    r.add_argument("--desde", type=int, default=0, help="primer cuadro que cuenta para los FPS")
    r.add_argument("--hilos", type=float, default=0, help="desde que segundo se mide procesador por hilo, frecuencias y placa")
    r.add_argument("--sigue", action="store_true", help="no cierra el juego al terminar")
    r.add_argument("--symbols", type=pathlib.Path, help="carpeta con libmain.so sin recortar")
    r.add_argument("--out", type=pathlib.Path, default=pathlib.Path(os.environ.get("ANDROID_DIAG") or pathlib.Path(tempfile.gettempdir()) / "android_diag"))
    a = p.parse_args(argv)
    if a.what == "instala":
        install(a.apk)
    elif a.what == "para":
        stop()
        shell(f"rm -f {FILES}/permitir_pruebas")
    else:
        a.game = game
        run(a)


if __name__ == "__main__":
    main()
