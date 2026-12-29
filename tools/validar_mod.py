#!/usr/bin/env python3
"""Revisa un mod de la carpeta mods/ antes de publicarlo. Solo lee: no cambia nada.

Uso:  python tools/validar_mod.py mods/mi_mod [mods/otro_mod ...] [--assets <carpeta assets del juego>]

Con varios mods avisa cuales pisan los mismos archivos. Con --assets comprueba ademas que cada ruta exista en el juego y que los textos no
crezcan. Sale con 0 si no hay errores, 1 si los hay y 2 si no se pudo empezar. Las reglas son las de src/mods/ (docs/MODS_V091.md).
"""
from __future__ import annotations

import argparse
import json
import re
import struct
import sys
from pathlib import Path

VERSION = (1, 0, 0)
RENDERERS = {"any", "vulkan", "d3d12", "dx12", "opengl", "gl", "gl33", "gdi", "gl1", "gl11"}
CATEGORIES = {"audio", "text", "textures", "graphics", "gameplay_visual", "performance", "video", "bundle"}
NEEDED = {"id": 64, "name": 80, "version": 32, "author": 80, "description": 400, "game_version": 64, "category": 32}
KNOWN = set(NEEDED) | {"priority", "requires_renderer", "locks_resolution_1x", "online_safe", "provides", "capabilities", "conflict_group"}
KINDS = ("audio/", "text/", "textures/", "video/")
BOOLEANS = {"brillo_armaduras", "danio_armaduras", "sangre", "efectos_ligeros", "audio_hd", "placa_bajo_consumo"}
NUMBERS = {"brillo_intensidad": 100, "danio_intensidad": 100, "disco_en_ram_mb": 1024}
SCALES = {"1x", "1.5x", "2x", "3x", "4x"}
TEXTS = {".json", ".md", ".txt", ".ini", ".wgsl", ".url", ".csv"}
HELP = {".txt", ".md", ".json", ".ini", ".url", ".jpg"}
BLOWS = {"impacto", "pesado", "aguja", "rayo", "fuego", "hielo", "corte", "mental"}
PRIVATE = re.compile(r"(?<![A-Za-z0-9])[A-Za-z]:[\\/](?![\\/])|\\\\[A-Za-z0-9_.$-]+\\|(?<![\w.:/])/(?:home|Users|mnt|media|tmp)/|[\\/]Users[\\/]", re.I)
FORBIDDEN = {".iso", ".cue", ".elf", ".irx", ".afs", ".ps2", ".state", ".exe", ".bat", ".cmd", ".ps1", ".log", ".patch", ".diff"}


class Report:
    def __init__(self, name: str) -> None:
        self.name, self.errors, self.warnings = name, [], []

    def error(self, text: str) -> None:
        self.errors.append(text)

    def warn(self, text: str) -> None:
        self.warnings.append(text)


def once(pairs: list) -> dict:
    out = {}
    for key, value in pairs:
        if key in out:
            raise ValueError(f"clave repetida: {key}")
        out[key] = value
    return out


def no_constant(name: str) -> None:
    raise ValueError(f"valor que no se entiende: {name}")


def read_json(file: Path, report: Report, name: str, most: int = 64 << 10):
    try:
        data = file.read_bytes()
        if len(data) > most:
            raise ValueError("demasiado grande (mas de 64 KB)")
        return json.loads(data.decode("utf-8-sig"), object_pairs_hook=once, parse_constant=no_constant)
    except (OSError, ValueError, RecursionError) as e:
        report.error(f"{name}: {e}")
        return None


def is_whole(v, least: int, most: int) -> bool:
    return isinstance(v, (int, float)) and not isinstance(v, bool) and least <= v <= most and v == int(v)


def version(text: str):
    if not re.fullmatch(r"\d{1,5}(\.\d{1,5}){0,2}", text):
        return None
    parts = [int(p) for p in text.split(".")]
    return tuple(parts + [0] * (3 - len(parts)))


def version_fits(wanted: str):
    """True o False; None si la condicion no se entiende."""
    parts = re.findall(r"([<>=]*) *([^\s,<>=]*)", wanted)
    fits, some = True, False
    for op, number in parts:
        if not op and not number:
            continue
        v = version(number)
        if v is None or op not in ("", "=", "==", ">", ">=", "<", "<="):
            return None
        some = True
        fits = fits and {"": VERSION == v, "=": VERSION == v, "==": VERSION == v, ">": VERSION > v, ">=": VERSION >= v, "<": VERSION < v, "<=": VERSION <= v}[op]
    return fits if some else None


def check_manifest(root: Path, report: Report):
    file = root / "mod.json"
    if not file.is_file():
        report.error("falta mod.json: el juego trata la carpeta como una de la v0.9")
        return None
    m = read_json(file, report, "mod.json")
    if m is None:
        return None
    if not isinstance(m, dict):
        report.error("mod.json: tiene que empezar con {")
        return None
    for key, most in NEEDED.items():
        v = m.get(key)
        if not isinstance(v, str) or not v:
            report.error(f"mod.json: falta {key} o no es un texto")
        elif len(v.encode()) > most and key != "id":
            report.warn(f"mod.json: {key} se corta en {most} bytes")
    if isinstance(m.get("id"), str) and not re.fullmatch(r"[A-Za-z0-9_.-]{1,64}", m["id"]):
        report.error("mod.json: id lleva solo letras sin tilde, numeros, punto, guion y guion bajo (hasta 64)")
    if isinstance(m.get("game_version"), str) and m["game_version"]:
        fits = version_fits(m["game_version"])
        if fits is None:
            report.error("mod.json: game_version no se entiende; por ejemplo \">=0.9.1\"")
        elif not fits:
            report.warn(f"mod.json: game_version {m['game_version']} deja afuera a la 1.0")
    if "priority" in m and not is_whole(m["priority"], 0, 1000):
        report.error("mod.json: priority va de 0 a 1000, sin decimales")
    for key in ("locks_resolution_1x", "online_safe"):
        if key in m and not isinstance(m[key], bool):
            report.error(f"mod.json: {key} tiene que ser true o false")
    for key in ("requires_renderer", "provides", "capabilities"):
        if key in m and not (isinstance(m[key], list) and len(m[key]) <= 32 and all(isinstance(x, str) for x in m[key])):
            report.error(f"mod.json: {key} tiene que ser una lista de textos")
        elif key == "requires_renderer":
            for r in m.get(key, []):
                if r.lower() not in RENDERERS:
                    report.error(f"mod.json: requires_renderer no conoce \"{r}\"")
    if m.get("conflict_group") is not None and not isinstance(m["conflict_group"], str):
        report.error("mod.json: conflict_group tiene que ser un texto")
    if isinstance(m.get("category"), str) and m["category"] and m["category"] not in CATEGORIES:
        report.warn(f"mod.json: category \"{m['category']}\" no es de las habituales ({', '.join(sorted(CATEGORIES))})")
    for key in m:
        if key not in KNOWN:
            report.warn(f"mod.json: \"{key}\" no se usa")
    return m


def check_audio(data: bytes, ext: str) -> str:
    if ext == ".ogg":
        if data[:4] != b"OggS":
            return "no es un OGG"
        return "" if b"\x01vorbis" in data[:4096] else "es OGG pero no Vorbis (Opus no sirve)"
    if ext == ".flac":
        return "" if data[:4] == b"fLaC" else "no es un FLAC"
    if data[:4] != b"RIFF" or data[8:12] != b"WAVE":
        return "no es un WAV"
    at, fmt, sound = 12, None, 0
    while at + 8 <= len(data):
        size = struct.unpack_from("<I", data, at + 4)[0]
        if data[at:at + 4] == b"fmt " and size >= 16 and at + 24 <= len(data):
            fmt = struct.unpack_from("<HHIIHH", data, at + 8)
        elif data[at:at + 4] == b"data":
            sound = min(size, len(data) - at - 8)
        at += 8 + size + (size & 1)
    if not fmt:
        return "WAV sin formato"
    if fmt[0] not in (1, 3, 0xFFFE) or fmt[5] not in (16, 24, 32):
        return "el WAV tiene que ser de 16, 24 o 32 bits sin comprimir"
    return "" if sound else "WAV sin sonido"


def check_png(data: bytes) -> str:
    if data[:8] != b"\x89PNG\r\n\x1a\n" or len(data) < 33 or data[12:16] != b"IHDR":
        return "no es un PNG"
    w, h = struct.unpack_from(">II", data, 16)
    if not (0 < w <= 8192 and 0 < h <= 8192):
        return f"mide {w} x {h}: el tope es 8192 x 8192"
    if data[28]:
        return "es entrelazado: guardalo sin entrelazar"
    at = 8
    while at + 12 <= len(data):
        size, kind = struct.unpack_from(">I", data, at)[0], data[at + 4:at + 8]
        at += 12 + size
        if kind == b"IEND":
            return "" if at <= len(data) else "esta cortado"
    return "esta cortado"


def check_preset(v, report: Report, name: str) -> None:
    if not isinstance(v, dict):
        report.error(f"{name}: tiene que empezar con {{")
        return
    for key, value in v.items():
        good = True
        if key in BOOLEANS:
            good = isinstance(value, bool)
        elif key in NUMBERS:
            good = is_whole(value, 0, NUMBERS[key])
        elif key == "escala":
            good = value in SCALES
        elif key != "comentario":
            report.warn(f"{name}: \"{key}\" no es una opcion conocida; no se usa")
        if not good:
            report.error(f"{name}: el valor de {key} no sirve")


def check_bba(v, report: Report, name: str) -> None:
    attacks = v.get("attacks") if isinstance(v, dict) else None
    if not isinstance(attacks, list) or not 0 < len(attacks) <= 180:
        report.error(f"{name}: falta la lista attacks")
        return
    seen = set()
    for n, a in enumerate(attacks, 1):
        where = f"{name}: ataque {n}: "
        if not isinstance(a, dict) or not is_whole(a.get("character"), 0, 59) or not is_whole(a.get("attack"), 0, 2):
            report.error(where + "character va de 0 a 59 y attack de 0 a 2")
            continue
        key = (a["character"], a["attack"])
        if key in seen:
            report.error(where + "repetido")
        seen.add(key)
        beats = a.get("beats")
        if not isinstance(beats, list) or not 1 <= len(beats) <= 11:
            report.error(where + "beats lleva de 1 a 11 momentos")
            continue
        last = (0, 0, 0)
        for b in beats:
            if not isinstance(b, dict) or not isinstance(b.get("at"), (int, float)) or isinstance(b["at"], bool) or not 0.1 <= b["at"] <= 5000 or not is_whole(b.get("damage"), 1, 64) or not is_whole(b.get("marks"), 0, 64):
                report.error(where + "cada momento lleva at (0.1 a 5000), damage (1 a 64) y marks (0 a 64)")
                break
            now = (b["at"], b["damage"], b["marks"])
            if now[0] <= last[0] or now[1] <= last[1] or now[2] < last[2]:
                report.error(where + "los momentos tienen que avanzar en at y damage, y marks no puede bajar")
                break
            last = now
        else:
            if last[1:] != (64, 64):
                report.error(where + "el ultimo momento tiene que ser damage 64 y marks 64")
    report.warn(f"{name}: la 1.0 lee estos tiempos pero su motor todavia no los usa")


def check_character(text: str, report: Report, name: str) -> None:
    ids = 0
    for n, line in enumerate(text.splitlines(), 1):
        line = re.split(r"[#;]", line)[0].strip()
        if not line:
            continue
        key, _, value = (p.strip() for p in line.partition("="))
        good = bool(value)
        if key == "id":
            ids += 1
            good = value.isdigit() and int(value) <= 59
        elif key in ("normal", "tecnica", "bba1", "bba2", "bba3"):
            w = value.split()
            good = len(w) == 5 and w[0] in BLOWS and all(x.isdigit() and int(x) <= top for x, top in zip(w[1:], (15, 15, 1, 96)))
        elif key not in ("base", "voz", "nombre", "metal"):
            good = False
        if not good:
            report.error(f"{name}: linea {n} que no se entiende: {line}")
    if not ids:
        report.error(f"{name}: falta id")


def target(path: str) -> str:
    """Que cambia ese archivo, para comparar entre mods; "" si nada. Igual que mods::target_of."""
    key = path.lower()
    name = key.rsplit("/", 1)[-1]
    ext = name[name.rfind("."):] if "." in name else ""
    if key.startswith("plugins/") or not name or name[0] == "." or name in ("thumbs.db", "desktop.ini"):
        return ""
    if key.startswith(("shaders/", "config/", "latino/")):
        return "" if ext in (".txt", ".md") else key
    if not ext or ext in HELP:
        return ""
    key = strip(key)
    for prefix in ("assets/", "data/afsdata/"):
        key = key.removeprefix(prefix)
    if ext in (".wav", ".ogg", ".flac"):
        key = key[:-len(ext)]
        key += "" if key.endswith(".adx") else ".adx"
    return key


def strip(path: str) -> str:
    low = path.lower()
    return next((path[len(k):] for k in KINDS if low.startswith(k)), path)


def game_files(assets: Path) -> dict:
    out = {}
    for line in (assets / "disc_manifest.tsv").read_text(encoding="utf-8", errors="replace").splitlines():
        p = line.split("\t")
        if len(p) > 5 and p[0] == "FILE":
            key = p[5].replace("\\", "/").lower()
            out[key] = out[key.removeprefix("data/afsdata/")] = int(p[3]) if p[3].isdigit() else 0
    return out


def in_game(key: str, game: dict) -> bool:
    if key in game:
        return True
    if key.endswith(".adx") and re.search(r"/se_battlevoice_\d+/\d+\.adx$", key):  # una muestra de un banco de gritos
        return key.rsplit("/", 1)[0] + ".bin" in game
    if key.endswith(".png"):
        stem = key[:-4]
        for s in (stem, re.sub(r"\.\d{1,5}$", "", stem)):
            if s in game or s + ".tpl" in game or s + ".tm2" in game:
                return True
    return False


def validate(root: Path, game=None):
    report = Report(root.name)
    check_manifest(root, report)
    targets = set()
    files = sorted(p for p in root.rglob("*") if p.is_file())
    if len(files) <= 1:
        report.warn("no trae ningun archivo ademas de mod.json")
    for p in files:
        name = p.relative_to(root).as_posix()
        low, ext = name.lower(), p.suffix.lower()
        if p.is_symlink():
            report.error(f"{name}: es un enlace; el juego no lo sigue")
            continue
        if ext in FORBIDDEN or re.match(r"(sles|slus|slps|scus|sces|slpm)_", p.name, re.I):
            report.error(f"{name}: no puede ir en un mod (programas, imagenes del disco, partidas y registros)")
            continue
        if ext in TEXTS:
            text = p.read_bytes().decode("utf-8", errors="replace")
            for n, line in enumerate(text.splitlines(), 1):
                if PRIVATE.search(line):
                    report.error(f"{name}: linea {n} con una ruta de una PC: {line.strip()[:80]}")
        if name == "mod.json":
            continue
        if low.startswith("plugins/"):
            if ext not in HELP:
                report.warn(f"{name}: la 1.0 no carga programas; no se usa")
            continue
        if low.startswith("config/"):
            if low in ("config/graphics.json", "config/performance.json", "config/bba_timings.json"):
                v = read_json(p, report, name)
                if v is not None:
                    (check_bba if low.endswith("bba_timings.json") else check_preset)(v, report, name)
            elif low.startswith("config/characters/") and ext == ".ini":
                check_character(p.read_bytes().decode("utf-8", errors="replace"), report, name)
            elif ext not in (".txt", ".md"):
                report.warn(f"{name}: no se usa; en config/ van graphics.json, performance.json, bba_timings.json y characters/*.ini")
        elif low.startswith("shaders/"):
            if low in ("shaders/gs.wgsl", "shaders/blit.wgsl"):
                text = p.read_bytes().decode("utf-8", errors="replace")
                entry = "@compute" if low.endswith("gs.wgsl") else "@fragment"
                if entry not in text:
                    report.error(f"{name}: no tiene ningun {entry}")
                elif low.endswith("gs.wgsl"):
                    report.warn(f"{name}: apaga ONLINE mientras este en uso")
            elif ext not in HELP:
                report.warn(f"{name}: no se usa; en shaders/ van gs.wgsl y blit.wgsl")
        elif low.startswith("latino/"):
            if ext not in HELP and ext != ".bin":
                report.warn(f"{name}: no se usa")
        elif ext in (".wav", ".ogg", ".flac"):
            if why := check_audio(p.read_bytes(), ext):
                report.error(f"{name}: {why}")
        elif ext == ".png":
            if why := check_png(p.read_bytes()):
                report.error(f"{name}: {why}")
        elif ext in (".mp3", ".m4a", ".opus", ".wma", ".aac"):
            report.error(f"{name}: ese formato no sirve; convertilo a .ogg (Vorbis), .wav o .flac")
        elif ext in (".adx", ".sfd"):
            with p.open("rb") as f:
                head = f.read(4)
            if not (head[:2] == b"\x80\x00" and len(head) == 4 if ext == ".adx" else head == b"\x00\x00\x01\xba"):
                report.error(f"{name}: no es un {ext[1:].upper()}")
        elif ext not in HELP and not p.stat().st_size:
            report.error(f"{name}: esta vacio")
        if key := target(name):
            targets.add(key)
            if game is not None and not low.startswith(("shaders/", "config/", "latino/")):
                if not in_game(key, game):
                    report.error(f"{name}: el juego no tiene un archivo con esa ruta")
                elif ext == ".bin" and key in game and p.stat().st_size > game[key]:
                    report.warn(f"{name}: es mas grande que el original ({p.stat().st_size} contra {game[key]} bytes); si es un texto puede no entrar en la memoria del juego: probalo")
    return report, targets


def main(argv=None) -> int:
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("mods", nargs="+", type=Path, help="carpeta de cada mod")
    a.add_argument("--assets", type=Path, help="la carpeta assets del juego instalado")
    o = a.parse_args(argv)
    game = None
    if o.assets:
        try:
            game = game_files(o.assets)
        except OSError as e:
            print(f"no se puede leer la instalacion: {e.strerror}", file=sys.stderr)
            return 2
    owners, ids, failed = {}, {}, False
    for root in o.mods:
        if not root.is_dir():
            print(f"{root.name}: no es una carpeta", file=sys.stderr)
            return 2
        report, targets = validate(root.resolve(), game)
        try:
            mod_id = str(json.loads((root / "mod.json").read_text(encoding="utf-8-sig"))["id"]).lower()
            if mod_id in ids:
                report.error(f"el id {mod_id} ya lo usa {ids[mod_id]}")
            ids.setdefault(mod_id, report.name)
        except (OSError, ValueError, KeyError, TypeError, RecursionError):
            pass
        shared = {}
        for t in targets:
            if t in owners:
                shared.setdefault(owners[t], []).append(t)
            else:
                owners[t] = report.name
        for other, list_ in sorted(shared.items()):
            report.warn(f"cambia {len(list_)} de los mismos archivos que {other} (por ejemplo {min(list_)}): gana el que este mas arriba en el launcher")
        failed = failed or bool(report.errors)
        print(f"{report.name}: {'CON ERRORES' if report.errors else 'bien'} ({len(targets)} archivos que cambian algo)")
        for text in report.errors:
            print("  error: " + text)
        for text in report.warnings:
            print("  aviso: " + text)
    return 1 if failed else 0


if __name__ == "__main__":
    for stream in (sys.stdout, sys.stderr):
        if hasattr(stream, "reconfigure"):
            stream.reconfigure(encoding="utf-8", errors="replace")
    sys.exit(main())
