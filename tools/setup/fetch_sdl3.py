#!/usr/bin/env python3
"""Baja SDL3 (paquete de desarrollo para mingw) y, con --dxc, el compilador de sombreadores de Microsoft. Solo Windows: en Linux y macOS
SDL3 sale del sistema (libsdl3-dev, brew install sdl3).

Uso: python tools/setup/fetch_sdl3.py [--out build/sdl3] [--dxc]
Comprueba el SHA-256 antes de descomprimir. No versiona nada: build/ esta ignorada por git.
"""
import argparse
import hashlib
import io
import shutil
import sys
import urllib.request
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
SDL3 = ("https://github.com/libsdl-org/SDL/releases/download/release-3.4.22/SDL3-devel-3.4.22-mingw.zip",
        "18ae5d4d6fd5ee3d2f1b1333d317f849a3e0ac4dc1c607e2d8adc20a652ad24f")
DXC = ("https://github.com/microsoft/DirectXShaderCompiler/releases/download/v1.9.2609/dxc_2026_09_29.zip",
       "ad31b1fc8443175d204f77a611fdb3ef2ec42759bdc2f1167368de24a4a7e7f1")


def unpack(data, sha256, prefix, out):
    """Descomprime en `out` lo que esta bajo `prefix` (sin el prefijo). Rechaza otro contenido y rutas que salgan de `out`."""
    got = hashlib.sha256(data).hexdigest()
    if got != sha256:
        raise ValueError(f"SHA-256 {got}, se esperaba {sha256}")
    out = Path(out).resolve()
    count = 0
    with zipfile.ZipFile(io.BytesIO(data)) as z:
        for info in z.infolist():
            name = info.filename.replace("\\", "/")
            if name.endswith("/") or not name.startswith(prefix):
                continue
            target = (out / name[len(prefix):]).resolve()
            if out not in target.parents:
                raise ValueError(f"ruta fuera de la carpeta: {name}")
            target.parent.mkdir(parents=True, exist_ok=True)
            with z.open(info) as src, open(target, "wb") as dst:
                shutil.copyfileobj(src, dst)
            count += 1
    if not count:
        raise ValueError(f"el paquete no tiene {prefix}")
    return count


def fetch(url):
    with urllib.request.urlopen(url, timeout=120) as r:
        return r.read()


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--out", default=str(ROOT / "build" / "sdl3"))
    ap.add_argument("--dxc", action="store_true", help="bajar tambien dxc.exe a build/dxc (solo para cambiar sombreadores)")
    args = ap.parse_args(argv)
    print(f"SDL3 3.4.22: {unpack(fetch(SDL3[0]), SDL3[1], 'SDL3-3.4.22/x86_64-w64-mingw32/', args.out)} archivos en {args.out}")
    if args.dxc:
        out = ROOT / "build" / "dxc"
        print(f"DXC: {unpack(fetch(DXC[0]), DXC[1], 'bin/x64/', out)} archivos en {out}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
