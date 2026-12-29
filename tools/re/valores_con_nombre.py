#!/usr/bin/env python3
"""Pase determinista e idempotente: pone nombre a los valores de los campos de estado (accion del luchador, fase del combate, modo de camara...).

Los nombres salen del bloque VALORES de overrides.cpp (`namespace x {  // estructura::campo[, otra::campo]`). Solo toca un literal cuando se ve de donde sale:
  - se compara con un registro que en el mismo tramo se cargo de ese campo (directo, o por otro registro cargado con el literal);
  - se guarda en ese campo (a la vista, o en un registro que no se usa para nada mas);
  - es el tercer argumento (a2) de fighter_set_action, que lo guarda en luchador::accion.
Uso: python tools/re/valores_con_nombre.py [--check]      (mismo codigo maquina: tools/re/same_code.py)
"""
import argparse
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from source_tree import override_sources  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
WINDOW = 30
FIELD = re.compile(r"(?:c\.r\[(\w+)\]\.d\[0\] = |set32\(c\.r\[(\w+)\], |li\(c, (\w+), )(?:g\.read|ld)(?:8|16|32)\([^;]*?\+ (\w+::\w+)\)+;")
CONST = re.compile(r"(li\(c, (\w+), |set32\(c\.r\[(\w+)\], |c\.r\[(\w+)\]\.d\[0\] = )(\d+)(u|ull)?(\)?;)")
DIRECT = re.compile(r"(c\.r\[(\w+)\]\.d\[0\] [!=]= )(\d+)(ull|u)\b")
PAIR = re.compile(r"c\.r\[(\w+)\]\.d\[0\] [!=]= c\.r\[(\w+)\]\.d\[0\]")
WRITE = re.compile(r"\bli\(c, (\w+),|set32\(c\.r\[(\w+)\],|move\(c, (\w+),|\blw\(c, (\w+),|c\.r\[(\w+)\]\.s?d\[0\] = ")
SET_ACTION = re.compile(r"fn::fighter_set_action_0029E440\b")
STORE = re.compile(r"\b(?:g\.write|st)(?:8|16|32)\([^;]*? \+ (\w+::\w+)\)*, ((?:std::uint\d+_t|u\d+)?\(*)(?:(\d+)u?|c\.r\[(\w+)\]\.u?w\[0\])(\)+;)")
STOP = re.compile(r"^\}|^L_\w+:")


def tables(src):
    block = src[src.index("// VALORES-BEGIN"):src.index("// VALORES-END")]
    out = {}
    for m in re.finditer(r"^namespace (\w+) \{  // (\w+::\w+(?:, \w+::\w+)*)\n(.*?)^\}", block, re.M | re.S):
        values = {int(v, 0): f"{m.group(1)}::{n}" for n, v in re.findall(r"^constexpr std::uint32_t (\w+) = (\w+);", m.group(3), re.M)}
        out.update(dict.fromkeys(m.group(2).split(", "), values))
    return out


def written(line):
    return {next(x for x in m.groups() if x) for m in WRITE.finditer(line)}


def name_const(lines, k, reg, table):
    """Nombra el literal que la linea k carga en `reg`. True si cambio."""
    def sub(m):
        if reg not in m.groups()[1:4] or int(m.group(5)) not in table:
            return m.group(0)
        return m.group(1) + table[int(m.group(5))] + m.group(7)
    new = CONST.sub(sub, lines[k])
    changed, lines[k] = new != lines[k], new
    return changed


def only_use(lines, k, i, reg):
    """El literal que la linea k deja en `reg` solo se usa en la linea i: ni antes, ni despues hasta que se pisa."""
    use = re.compile(rf"\[{reg}\]|\b{reg}\b")
    if any(use.search(x) for x in lines[k + 1:i]) or len(use.findall(lines[i])) != 1:
        return False
    for x in lines[i + 1:i + 1 + WINDOW]:
        if reg in written(x):
            return len(use.findall(x)) == 1
        if STOP.match(x):
            return False
        if use.search(x) or re.search(r"\bgoto\b|\breturn\b|CALL\(|invoke\(|\bjal\(|^\s*\}", x):
            return False
    return False


def pass_text(text, tab):
    lines, count, holds, consts, depth = text.split("\n"), 0, {}, {}, 0
    for i, line in enumerate(lines):
        if line.startswith("//"):
            continue
        low = depth
        for ch in line.split("//")[0]:   # al salir de un bloque (tambien por `} else {`) se olvida lo que se leyo adentro
            depth += (ch == "{") - (ch == "}")
            low = min(low, depth)
        if low < 0 or line[:1] == "}":
            depth = low = 0
        holds = {r: h for r, h in holds.items() if h[1] <= low}
        if STOP.match(line):
            holds, consts = {}, {}
        for m in PAIR.finditer(line):
            for a, b in (m.groups(), m.groups()[::-1]):
                if a in holds and b in consts and i - consts[b] <= WINDOW:
                    count += name_const(lines, consts[b], b, holds[a][0])

        def direct(m):
            h = holds.get(m.group(2))
            v = int(m.group(3))
            return m.group(1) + h[0][v] if h and v in h[0] else m.group(0)
        new = DIRECT.sub(direct, lines[i])
        count += new != lines[i]
        lines[i] = new
        m = STORE.search(line)
        if m and m.group(1) in tab:
            if m.group(3) and int(m.group(3)) in tab[m.group(1)]:
                lines[i] = line[:m.start(3)] + tab[m.group(1)][int(m.group(3))] + line[m.start(5):]
                count += 1
            elif m.group(4) in consts and i - consts[m.group(4)] <= WINDOW and only_use(lines, consts[m.group(4)], i, m.group(4)):
                count += name_const(lines, consts[m.group(4)], m.group(4), tab[m.group(1)])
        if SET_ACTION.search(line) and not re.match(r"Task |bool ", line):
            for k in range(i, max(-1, i - 14), -1):
                if "a2" in written(lines[k]):
                    count += name_const(lines, k, "a2", tab["luchador::accion"])
                    break
                if k < i and (STOP.match(lines[k]) or re.search(r"CALL\(|invoke\(|^\s*\}", lines[k])):
                    break
        for r in written(line):
            holds.pop(r, None)
            consts.pop(r, None)
        for m in CONST.finditer(line):
            consts[next(x for x in m.groups()[1:4] if x)] = i
        for m in FIELD.finditer(line):
            if m.group(4) in tab:
                holds[next(x for x in m.groups()[:3] if x)] = (tab[m.group(4)], depth)
        if re.search(r"\bV?CALL\(|invoke\(|\bjal\(", line):   # una llamada pisa los temporales
            holds = {r: h for r, h in holds.items() if r[0] == "s"}
            consts = {r: k for r, k in consts.items() if r[0] == "s"}
    return "\n".join(lines), count


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true", help="solo cuenta")
    a = ap.parse_args()
    tab, total = tables((ROOT / "src/overrides/overrides.cpp").read_text(encoding="utf-8")), 0
    for f in override_sources(ROOT):
        if "game" not in f.parts or f.name == "fn_names.inc":
            continue
        text = f.read_text(encoding="utf-8")
        new, n = pass_text(text, tab)
        total += n
        if n and not a.check:
            f.write_text(new, encoding="utf-8", newline="\n")
    print(f"valores {'por nombrar' if a.check else 'nombrados'}: {total}")


if __name__ == "__main__":
    main()
