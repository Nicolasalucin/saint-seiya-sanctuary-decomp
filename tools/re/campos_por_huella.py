#!/usr/bin/env python3
"""Pase determinista e idempotente: nombra campos por huella, donde apply_structs.py no llega (corrutinas, ayudas y registros temporales).

apply_structs.py exige haber seguido el puntero. Aca la prueba es otra: dentro de una funcion, la misma expresion base se usa con varios
desplazamientos que solo tiene esa estructura. `luchador` mide mas de 17.000 bytes: alcanzan 2 campos conocidos distintos de +16224 en adelante
(1 en los modulos de la pelea) y ninguno mas alla de su tamano; probado eso, se nombran tambien los de +15000 (solos no prueban nada: un conjunto
de efectos tambien llega a +16000). `combate` pide 3 distintos y uno de esos modulos.
Solo cambia el numero por su nombre (mismo codigo maquina: tools/re/same_code.py). Los nombres salen de docs/re/STRUCTS.json.
Uso: python tools/re/campos_por_huella.py [--check]
"""
import argparse
import collections
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from source_tree import override_sources  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
FIGHT = {"fighter", "combat", "ai_cpu"}
# estructura: (primer desplazamiento distintivo, primero que se nombra, tamano, cuantos distintos hacen falta, cuantos en los modulos de la pelea)
MARKS = {"luchador": (16224, 15000, 18000, 2, 1), "combate": (1150, 1150, 2400, 99, 3)}
BODY = re.compile(r"^(?!//|namespace|#)[^\n;]*\([^\n;]*\{\n(?:.*\n)*?\}\n", re.M)
ACCESS = re.compile(r"((?:static_cast<std::uint32_t>|\bu32)\(\w+\)|c\.r\[\w+\]\.w\[0\]|reg\(c, \w+\)|\b(?!0x)[A-Za-z_]\w*) \+ (?:(\d+)u|(\w+)::(\w+))(?![\w:]| \+)")
WORD = re.compile(r"\b(lw\(c, \w+, )(\w+), (?:(\d+)u?|(\w+)::(\w+))\)")   # lw(c, destino, base, desplazamiento)
NOT_BASE = re.compile(r"\b(?:sp0?|gp)\b")


def key(base):
    """La misma base escrita de varias formas: reg(c, s1) y c.r[s1].w[0]; u32(self) y self."""
    m = re.fullmatch(r"(?:static_cast<std::uint32_t>|u32)\((\w+)\)", base)
    if m:
        return m.group(1)
    m = re.fullmatch(r"reg\(c, (\w+)\)", base)
    return f"c.r[{m.group(1)}].w[0]" if m else base


def rename(text, module, fields, value):
    count = 0

    def function(m):
        nonlocal count
        body, seen = m.group(0), collections.defaultdict(set)
        for x in ACCESS.finditer(body):
            n = int(x.group(2)) if x.group(2) else value.get(f"{x.group(3)}::{x.group(4)}")
            if n is not None and not NOT_BASE.search(x.group(1)):
                seen[key(x.group(1))].add(n)
        for x in WORD.finditer(body):
            n = int(x.group(3)) if x.group(3) else value.get(f"{x.group(4)}::{x.group(5)}")
            if n is not None and not NOT_BASE.search(x.group(2)):
                seen[f"c.r[{x.group(2)}].w[0]"].add(n)
        owner = {}
        for base, offsets in seen.items():
            for name, (first, _, size, need, near) in MARKS.items():
                hits = {n for n in offsets if n >= first and n in fields[name]}
                if len(hits) >= (near if module in FIGHT else need) and max(offsets) < size:
                    owner.setdefault(base, name)

        def field(x):
            nonlocal count
            name = owner.get(key(x.group(1)))
            if not name or not x.group(2) or int(x.group(2)) < MARKS[name][1] or int(x.group(2)) not in fields[name]:
                return x.group(0)
            count += 1
            return f"{x.group(1)} + {name}::{fields[name][int(x.group(2))]}"

        def word(x):
            nonlocal count
            name = owner.get(f"c.r[{x.group(2)}].w[0]")
            if not name or not x.group(3) or int(x.group(3)) < MARKS[name][1] or int(x.group(3)) not in fields[name]:
                return x.group(0)
            count += 1
            return f"{x.group(1)}{x.group(2)}, {name}::{fields[name][int(x.group(3))]})"
        return WORD.sub(word, ACCESS.sub(field, body))
    return BODY.sub(function, text), count


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true", help="solo cuenta")
    a = ap.parse_args()
    data = json.loads((ROOT / "docs/re/STRUCTS.json").read_text(encoding="utf-8"))
    fields = {e["nombre"]: {int(k): v for k, v in e["campos"].items()} for e in data}
    value = {f"{n}::{v}": k for n, f in fields.items() for k, v in f.items()}
    total = 0
    for f in override_sources(ROOT):
        if "game" not in f.parts or f.name == "fn_names.inc":
            continue
        text = f.read_text(encoding="utf-8")
        new, n = rename(text, f.parent.name, fields, value)
        total += n
        if n and not a.check:
            f.write_text(new, encoding="utf-8", newline="\n")
    print(f"campos {'por nombrar' if a.check else 'nombrados'}: {total}")


if __name__ == "__main__":
    main()
