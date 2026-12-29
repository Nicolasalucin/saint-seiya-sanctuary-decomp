#!/usr/bin/env python3
"""Nombres de los datos fijos del juego (docs/re/DATOS.tsv) puestos en src/overrides.

  - `reg(c, gp) - 28968u` -> `reg(c, gp) - gp_::puntero_combate`: la variable global se nombra por su distancia a gp (0x004F51F0);
  - `0x004EE0C8u` suelto -> `dato::puntero_combate`;
  - una direccion armada en dos pasos (lui 0x00470000 y despues `- 1872u`) no se puede nombrar sin cambiar la cuenta: al final del renglon
    que la usa queda un comentario `// dato mezcla_reposo_ia`.
Las constantes se generan en src/overrides/game/datos.inc. Mismo codigo maquina (tools/re/same_code.py).
Uso: python tools/re/datos.py [--check | --usos <salida.tsv>]     --usos lista cada direccion con sus renglones, para poder nombrarla.
"""
import argparse
import csv
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from source_tree import override_sources  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
TABLE = ROOT / "docs/re/DATOS.tsv"
OUT = "src/overrides/game/datos.inc"
GP = 0x004F51F0
FIRST, LAST = 0x003E0000, 0x00530000
GPREF = re.compile(r"((?:reg\(c, gp\)|c\.r\[gp\]\.w\[0\]|\bgp0?) - )(?:(\d+)u|gp_::(\w+))")
WHOLE = re.compile(r"\b0x(00[3-5][0-9A-F]{5})u\b|\bdato::(\w+)")
LUI = re.compile(r"(?:c\.r\[(\w+)\]\.sd\[0\] = i32\(|li\(c, (\w+), |set32\(c\.r\[(\w+)\], )0x(00[345][0-9A-F]0000)u\)?;")
WRITE = re.compile(r"(?:c\.r\[(\w+)\]\.(?:sd|d|w|sw)\[0\] = |\b(?:li|lw|move)\(c, (\w+), |set32\(c\.r\[(\w+)\], |ld128\([^;]*, c\.r\[(\w+)\]\))")
USE = re.compile(r"(?:c\.r\[(\w+)\]\.w\[0\]|reg\(c, (\w+)\)) ([+-]) (\d+)u")
BARRIER = re.compile(r"^\s*(?:L_[0-9A-F]{8}:|case |default:)|\b(?:CALL|CALL_PTR|VCALL|invoke)\(|^\}")
NOTE = re.compile(r"\s*// dato [a-z0-9_, ]+$")


def table():
    out = {}
    with TABLE.open(encoding="utf-8", newline="") as f:
        for row in csv.DictReader(f, delimiter="\t"):
            out[int(row["direccion"], 16)] = row["nombre"]
    assert len(set(out.values())) == len(out), "nombres repetidos en DATOS.tsv"
    assert all(re.fullmatch(r"[a-z][a-z0-9_]*", n) for n in out.values()), "nombre con caracteres raros en DATOS.tsv"
    return out


def refs(lines):
    """(numero de renglon, direccion, forma) de cada uso de un dato fijo."""
    held = {}
    for i, line in enumerate(lines):
        code = line.split("//")[0]
        if BARRIER.search(code):
            held = {}
        for m in GPREF.finditer(code):
            if m.group(2):
                yield i, GP - int(m.group(2)), "gp"
        lui = LUI.search(code)
        if held:
            for m in USE.finditer(code):
                r = m.group(1) or m.group(2)
                if r in held:
                    yield i, held[r] + (int(m.group(4)) if m.group(3) == "+" else -int(m.group(4))), "dos"
        for m in WRITE.finditer(code):
            held.pop(next(g for g in m.groups() if g), None)
        if lui:
            held[lui.group(1) or lui.group(2) or lui.group(3)] = int(lui.group(4), 16)
            continue
        for m in WHOLE.finditer(code):
            if m.group(1) and FIRST <= int(m.group(1), 16) < LAST and not m.group(1).endswith("0000"):
                yield i, int(m.group(1), 16), "entera"


def pass_text(text, names, used):
    back = {n: a for a, n in names.items()}
    # solo los que siguen a `gp - `, que son los que se vuelven a nombrar abajo; uno en una tabla o en from_gp(c, gp_::x) queda como esta
    text = GPREF.sub(lambda m: f"{m.group(1)}{GP - back[m.group(3)]}u" if m.group(3) in back else m.group(0), text)
    lines = [NOTE.sub("", x) for x in text.split("\n")]
    notes = {}
    for i, addr, how in list(refs(lines)):
        if addr not in names:
            continue
        name = names[addr]
        if how == "dos":
            notes.setdefault(i, []).append(name)
            continue
        code, sep, tail = lines[i].partition("//")
        if how == "gp":
            code = re.sub(rf"((?:reg\(c, gp\)|c\.r\[gp\]\.w\[0\]|\bgp0?) - ){GP - addr}u\b", rf"\g<1>gp_::{name}", code)
        else:
            code = re.sub(rf"\b0x{addr:08X}u\b", f"dato::{name}", code)
        lines[i] = code + sep + tail
        used.add(addr)
    for i, got in notes.items():
        if "//" not in lines[i]:
            lines[i] += "  // dato " + ", ".join(dict.fromkeys(got))
    return "\n".join(lines)


def header(names):
    out = ["// GENERADO por tools/re/datos.py a partir de docs/re/DATOS.tsv: no editar a mano.",
           "// dato::x = direccion fija de un dato del juego; gp_::x = lo que se le resta al registro gp para llegar a ese dato.", "namespace dato {"]
    out += [f"inline constexpr std::uint32_t {n} = 0x{a:08X}u;" for a, n in sorted(names.items())]
    out += ["}  // namespace dato", "namespace gp_ {"]
    out += [f"inline constexpr std::uint32_t {n} = {GP - a}u;" for a, n in sorted(names.items()) if 0 < GP - a <= 32768]
    return "\n".join(out + ["}  // namespace gp_", ""])


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    ap.add_argument("--usos")
    a = ap.parse_args()
    names = table()
    files = [p for p in override_sources() if p.name not in ("datos.inc", "fn_names.inc")]
    if a.usos:
        found = {}
        for p in files:
            lines = p.read_text(encoding="utf-8").split("\n")
            for i, addr, how in refs(lines):
                found.setdefault(addr, []).append(f"{p.relative_to(ROOT).as_posix()}:{i + 1}")
        with open(a.usos, "w", encoding="utf-8", newline="\n") as f:
            for addr, where in sorted(found.items(), key=lambda x: -len(x[1])):
                f.write(f"0x{addr:08X}\t{names.get(addr, '')}\t{len(where)}\t{' '.join(where[:12])}\n")
        print(len(found), "direcciones,", sum(map(len, found.values())), "usos")
        return 0
    dirty, used = [], set()
    want = {ROOT / OUT: header(names)}
    for p in files:
        old = p.read_text(encoding="utf-8")
        new = pass_text(old, names, used)
        if new != old:
            want[p] = new
    for p, new in want.items():
        if not p.is_file() or p.read_text(encoding="utf-8") != new:
            dirty.append(p)
            if not a.check:
                p.write_text(new, encoding="utf-8", newline="\n")
    print(f"{len(names)} datos con nombre; {len(dirty)} archivos {'por cambiar' if a.check else 'cambiados'}")
    return 1 if a.check and dirty else 0


if __name__ == "__main__":
    sys.exit(main())
