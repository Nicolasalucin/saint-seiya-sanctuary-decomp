#!/usr/bin/env python3
"""Pase determinista e idempotente de nombres con la direccion: config/symbols/*.csv -> identificadores de src/overrides.

Cada fila `kind=function` cuyo nombre termina en su direccion (`fighter_update_cosmo_002B43A0`) se aplica; las filas sin ese sufijo (nombres
viejos y maybe_) se dejan como estan, y las funciones que no tienen reemplazo (bibliotecas) solo se cuentan. El identificador
actual se lee de la tabla de despacho (`case 0xADDRu: return [start(c, depth, N, ]IDENT...`) y se cambia, como palabra completa, en
todos los .inc/.cpp de src/overrides. Si el identificador lo comparten varias direcciones no se toca (se avisa). Solo cambia nombres:
el objeto compilado queda igual (se comprueba comparando .text/.rdata/.data).
Uso: python tools/re/apply_names.py [--check]
"""
import argparse
import collections
import csv
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from source_tree import override_sources  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
SYMBOLS = ROOT / "config/symbols"
CASE = re.compile(r"case 0x([0-9A-F]{8})u:\s*return\s+(?:start\(c, depth, \d+, )?(\w+)")


def suffixed_rows(folder):
    """[(direccion, nombre)] de las filas de funcion cuyo nombre termina en _DIRECCION, sin repetidos."""
    out = {}
    for p in sorted(Path(folder).glob("*.csv")):
        for r in csv.DictReader(p.open(encoding="utf-8")):
            addr = int(r["address"], 16)
            if r["kind"] != "function" or not re.search(r"_[0-9A-F]{8}$", r["name"]) or r["name"].startswith(("Thunk_", "FUN_")):
                continue
            if not r["name"].endswith("_%08X" % addr):
                sys.exit(f"{p.name}: {r['name']} debe terminar en _{addr:08X}")
            if addr in out:
                sys.exit(f"{p.name}: {addr:08X} tiene dos nombres ({out[addr]}, {r['name']})")
            out[addr] = r["name"]
    return sorted(out.items())


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    texts = {f: f.read_text(encoding="utf-8") for f in override_sources(ROOT)}
    rows = suffixed_rows(SYMBOLS)
    # {direccion: identificadores}: una sola pasada por las tablas de despacho
    table = collections.defaultdict(set)
    for t in texts.values():
        for m in CASE.finditer(t):
            table[int(m.group(1), 16)].add(m.group(2))
    users = collections.defaultdict(set)
    for addr, ids in table.items():
        for x in ids:
            users[x].add(addr)
    rename, absent = {}, 0
    for addr, new in rows:
        found = table.get(addr, set())
        if not found:
            absent += 1
            continue
        if len(found) != 1:
            print(f"{addr:08X}: {len(found)} identificadores en la tabla de despacho ({sorted(found)}), se omite")
            continue
        old = next(iter(found))
        if old == new:
            continue
        if users[old] != {addr}:
            print(f"{addr:08X}: {old} lo usan tambien {['%08X' % x for x in sorted(users[old] - {addr})]}, se omite")
            continue
        rename[old] = new
    changed = 0
    if rename:
        word = re.compile(r"\b(?:" + "|".join(map(re.escape, sorted(rename, key=len, reverse=True))) + r")\b")
        for f, t in list(texts.items()):
            texts[f], n = word.subn(lambda m: rename[m.group(0)], t)
            changed += n
            if not n:
                del texts[f]
    else:
        texts = {}
    print(f"{len(rows)} nombres con direccion; {absent} sin reemplazo en src/overrides")
    if a.check:
        print(f"ocurrencias por cambiar: {changed}")
        return
    for f, t in texts.items():
        f.write_text(t, encoding="utf-8", newline="\n")
    print(f"ocurrencias cambiadas: {changed}")


if __name__ == "__main__":
    main()
