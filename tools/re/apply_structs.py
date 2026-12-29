#!/usr/bin/env python3
"""Pase determinista e idempotente: nombres de campo de docs/re/STRUCTS.json en el codigo, solo donde el puntero base esta comprobado.

De donde sale que una expresion es un puntero a la estructura (cada una con su comprobante en "evidencia"):
  "bases": {"ADDR": "<expresion C++>"}      medida en RAM (propagate_structs.py)
  "bases_flujo": {"ADDR": [k, ...]}         registro s<k> con un solo valor en la funcion (type_flow.py): savedK o reg(c, sK)
  "parametros_flujo": {"ADDR": ["a0"]}      parametro de entrada, hasta que se reescribe o hay una llamada
  "devuelta_por" / "devuelta_flujo"         funciones que devuelven un puntero a la estructura: v0 lo tiene despues de llamarlas
  "globales" / "punteros" / "incrustadas"   palabra global que guarda el puntero, campo que apunta a otra estructura, subestructura interna;
                                            con eso se siguen los registros temporales dentro del tramo recto
Variables locales: en el codigo automatico, la copia de un registro con un solo tipo en toda la funcion se llama como su estructura:
`saved1` pasa a `s1_modo_historia` y `arg0` a `a0_luchador` (se conserva el registro, que es lo que dice de donde sale). Antes de trabajar se vuelve a
los nombres de origen, asi que si una funcion pierde el tipo, pierde tambien el nombre.
En esas funciones `(EXPR + N)` pasa a `(EXPR + estructura::campo)` (o `estructura::campo + K` dentro de un Vec4/Mat4, o
`estructura::subestructura + sub::campo`). Los nombres son `constexpr std::uint32_t` en un bloque generado de overrides.cpp (entre las marcas
STRUCTS). Aplicarlo dos veces no cambia nada y no cambia ninguna operacion (mismos numeros): lo prueba el ensamblador identico y el comparador.
Uso: python tools/re/apply_structs.py [--check]    (--check: solo informa cuantos reemplazos faltan)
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
BEGIN, END = "// STRUCTS-BEGIN (generado por tools/re/apply_structs.py desde docs/re/STRUCTS.json; no editar a mano)", "// STRUCTS-END"
GP = 0x4F51F0   # gp del arranque (tools/re/eedis.py, find_gp)
REG = r"(?:v[01]|a[0-3]|t[0-9]|s[0-7]|at)"
BASE = rf"(?:(?:static_cast<std::uint32_t>|u32)\(\w+\)|reg\(c, \w+\)|c\.r\[\w+\]\.w\[0\]|(?<![\w:.\])] )(?<![\w:.])[a-z]\w*(?![\w:(.\[]))"
NAME = r"\w+::\w+"
OFFSET = rf"(?:\d+u|{NAME}(?: \+ {NAME})?(?: \+ \d+u)?)"
ACCESS = re.compile(rf"({BASE}) \+ ({OFFSET})(?![\w:]| \*| <<)")
CALLS = re.compile(r"co_await|\bCALL\w*\(|\bcall\w*\(|\btail\w*\(|\bTAIL\w*\(|dispatch\(|g\.loop|g\.invoke")
TARGET = re.compile(r"(?:invoke|CALL\w*)\((?:0x|fn::\w+_)([0-9A-F]{8})u?\b")
LOAD = re.compile(rf"(?:set32\(c\.r\[({REG})\]|li\(c, ({REG})), (?:ld32|g\.read32)\(\(?(.+?)\)?\)\)$")
LOCAL = re.compile(r"(?:(const) )?(?:std::uint(?:32|64)_t|u32|u64|auto) (\w+) = (.+)$")   # variable local: vale lo que se le asigna al declararla
VALUE = re.compile(rf"(?:c\.r\[(\w+)\]\.[dw]\[0\]|g\.arg\((\d)\)|(?:ld32|g\.read32)\((.+)\)|({BASE})(?: \+ ({OFFSET}))?)$")
ADDRESS = re.compile(rf"(?:set32\(c\.r\[({REG})\]|li\(c, ({REG})), ({BASE})(?: \+ ({OFFSET}))?\)$")
MOVE = re.compile(rf"(?:c\.r\[|move\(c, )({REG})(?:\]\.d\[0\] = |, )(?:(?:c\.r\[)?(?!saved)(\w+)(?:\]\.d\[0\]|\))|saved(\d))(?: \+ 0ull)?$")
ARG0 = re.compile(r"\barg0 = (?:c\.r\[a0\]\.[wd]\[0\]|reg\(c, a0\));")
GLOBAL = re.compile(r"\(*(?:reg\(c, gp\)|c\.r\[gp\]\.w\[0\]) - (?:(\d+)u|gp_::(\w+))\)*")
GOTO = re.compile(r"\bgoto (L_\w+)")
ZERO = re.compile(r"(?:const bool t = |if \()c\.r\[(\w+)\]\.d\[0\] ([!=])= 0ull[;)]")
ALWAYS = re.compile(r"(?:goto \w+;|return\b|RETURN_FRAME\(|break;|continue;)|\{ const bool t = 0ull == 0ull;.* if \(t\) \{ goto \w+; \} \}$")
BLOCK = re.compile(r"^(?://@ ([0-9A-F]{8}) .*\n|(?:bool \w+?_([0-9A-Fa-f]{6,8})\(Cpu &c(?:, std::uint32_t depth)?\)|Task \w+?_([0-9A-Fa-f]{6,8})\(Guest &g\)) \{\n)", re.M)


class Tables:
    def __init__(self, data):
        self.s = {e["nombre"]: e for e in data}
        self.fields = {n: {int(k): v for k, v in e["campos"].items()} for n, e in self.s.items()}
        self.span = {}
        for n, e in self.s.items():
            for k, v in e["campos"].items():
                t = e.get("tipos", {}).get(k, "")
                self.span[(n, int(k))] = 64 if t.startswith("Mat4") else 16 if t.startswith("Vec4") and not t.startswith("Vec4[") else 1
        self.value = {f"{n}::{v}": k for n, f in self.fields.items() for k, v in f.items()}
        self.globals = {int(g, 16): n for n, e in self.s.items() for g in e.get("globales", [])}
        self.gp_names = {}
        path = ROOT / "docs/re/DATOS.tsv"
        if path.is_file():   # nombres de las variables globales (tools/re/datos.py)
            for row in path.read_text(encoding="utf-8").split("\n")[1:]:
                if row:
                    self.gp_names[row.split("\t")[1]] = GP - int(row.split("\t")[0], 16)
        self.used = [n for n, e in self.s.items() if any(e.get(k) for k in ("bases", "bases_flujo", "parametros_flujo", "globales", "devuelta_por", "devuelta_flujo"))]
        for n in self.used:   # tambien las que se alcanzan por un puntero o estan incrustadas
            for m in list(self.s[n].get("punteros", {}).values()) + list(self.s[n].get("incrustadas", {}).values()):
                if m not in self.used:
                    self.used.append(m)
        self.returns = {f.upper().zfill(8): n for n, e in self.s.items() for f in e.get("devuelta_por", []) + e.get("devuelta_flujo", [])}
        self.funcs = {}
        for n, e in self.s.items():
            for a, x in e.get("bases", {}).items():
                self.func(a)["expr"][x] = n
            for a, ks in e.get("bases_flujo", {}).items():
                for k in ks:
                    self.func(a)["s"][k] = n
            for a, rs in e.get("parametros_flujo", {}).items():
                for r in rs:
                    self.func(a)["param"][r] = n

    def func(self, a):
        return self.funcs.setdefault(a.upper().zfill(8), {"expr": {}, "s": {}, "param": {}})

    def number(self, off):
        return sum(int(p[:-1]) if p.endswith("u") and p[:-1].isdigit() else self.value[p] for p in off.split(" + "))

    def render(self, n, off):
        """Nombre del desplazamiento, o None si no se conoce."""
        for sub, name in sorted(((int(k), v) for k, v in self.s[n].get("incrustadas", {}).items()), reverse=True):
            if off > sub and off not in self.fields[n] and sub in self.fields[n]:
                inner = self.render(name, off - sub)
                return f"{n}::{self.fields[n][sub]} + {inner}" if inner else None
        if off in self.fields[n]:
            return f"{n}::{self.fields[n][off]}"
        for k in self.fields[n]:
            if k < off < k + self.span[(n, k)]:
                return f"{n}::{self.fields[n][k]} + {off - k}u"
        return None

    def pointer(self, n, off):
        for sub, name in self.s[n].get("incrustadas", {}).items():
            if off > int(sub) and self.pointer(name, off - int(sub)):
                return self.pointer(name, off - int(sub))
        return self.s[n].get("punteros", {}).get(str(off))


def plain_locals(text, names):
    """Deshace los nombres con estructura de las variables locales."""
    any_name = "|".join(sorted(names, key=len, reverse=True))
    return re.sub(rf"\ba0_(?:{any_name})\b", "arg0", re.sub(rf"\bs(\d)_(?:{any_name})\b", r"saved\1", text))


def named_locals(body, info):
    """saved<k> y arg0 con el nombre de su estructura, si la variable no guarda otra cosa en toda la funcion."""
    for k, n in info["s"].items():
        if single_value(body, k):
            body = re.sub(rf"\bsaved{k}\b", f"s{k}_{n}", body)
    owner = info["expr"].get("arg0") or info["param"].get("a0")
    if owner and len(ARG0.findall(body)) == len(re.findall(r"\barg0 =", body)) == 1:
        body = re.sub(r"\barg0\b", f"a0_{owner}", body)
    return body


def single_value(body, k):
    """True si la variable saved<k> recibe un solo valor (sin contar la copia de la entrada)."""
    defs = [re.sub(r"^.*?saved\d = ", "", x) for x in re.findall(rf"^\s*(?:\{{ .*)?\bsaved{k} = [^;]+", body, re.M)]
    return len(set(defs)) <= 1


def rewrite(body, info, tab):
    """Cuerpo de una funcion con los desplazamientos conocidos nombrados."""
    return named_locals(rewrite_fields(plain_locals(body, tab.s), info, tab), info)


def merge(states):
    """Tipos que valen igual por todos los caminos: [(tipos, registros que por ese camino valen 0)]. Un puntero en 0 no contradice a los demas."""
    out = {}
    for r in set().union(*(t for t, _ in states)):
        kinds = {t.get(r) for t, empty in states if r not in empty}
        if len(kinds) == 1 and None not in kinds:
            out[r] = kinds.pop()
    return out


def openings(code):
    """Llaves que el renglon deja abiertas: "if", "else", "suelta" o "bucle" (cualquier otra)."""
    stack, start = [], 0
    for i, ch in enumerate(code):
        if ch == "{":
            head = code[start:i].strip()
            stack.append("if" if re.match(r"(?:else )?if \(", head) else "else" if head == "else" else "bucle" if head else "suelta")
        elif ch == "}" and stack:
            stack.pop()
        if ch in "{};" and not (ch == ";" and re.match(r"\s*for \(", code[start:i])):
            start = i + 1
    return stack


def rewrite_fields(body, info, tab):
    fixed = dict(info["expr"])
    for k, n in info["s"].items():
        if single_value(body, k):
            fixed.setdefault(f"u32(saved{k})", n)
        fixed.setdefault(f"reg(c, s{k})", n)
    if "a0" in info["param"] and len(ARG0.findall(body)) == len(re.findall(r"\barg0 =", body)) == 1:     # copia de a0 hecha en la entrada
        fixed.setdefault("arg0", info["param"]["a0"])
        fixed.setdefault("u32(arg0)", info["param"]["a0"])
    temps = {k: v for k, v in info["param"].items()}

    def kind(expr):
        expr = expr.replace("static_cast<std::uint32_t>", "u32")
        if expr in fixed:
            return fixed[expr]
        m = re.fullmatch(r"reg\(c, (\w+)\)|c\.r\[(\w+)\]\.w\[0\]", expr)
        r = m and (m.group(1) or m.group(2))
        return (fixed.get(f"reg(c, {r})") or temps.get(r)) if r else None

    def name(m):
        n = kind(m.group(1))
        if not n:
            return m.group(0)
        new = tab.render(n, tab.number(m.group(2)))
        return f"{m.group(1)} + {new}" if new else m.group(0)

    def loaded(src):
        """La estructura a la que apunta la palabra guardada en `src`."""
        g = GLOBAL.fullmatch(src)
        a = ACCESS.fullmatch(src)
        if g:
            return tab.globals.get(GP - (int(g.group(1)) if g.group(1) else tab.gp_names.get(g.group(2), 0)))
        if a:
            return tab.pointer(kind(a.group(1)), tab.number(a.group(2))) if kind(a.group(1)) else None
        return tab.pointer(kind(src), 0) if re.fullmatch(BASE, src) and kind(src) else None

    def valued(expr):
        """La estructura a la que apunta el valor de una variable local."""
        v = VALUE.fullmatch(expr)
        if not v:
            return None
        if v.group(1) or v.group(2):
            return kind(f"reg(c, {v.group(1) or 'a' + v.group(2)})")
        if v.group(3):
            return loaded(v.group(3))
        n = kind(v.group(4))
        return n and (tab.s[n].get("incrustadas", {}).get(str(tab.number(v.group(5)))) if v.group(5) and tab.number(v.group(5)) else n)

    jumps = collections.Counter(x for line in body.split("\n") if not line.strip().startswith("case ") for x in GOTO.findall(line.split("//")[0]))
    came = collections.defaultdict(list)      # etiqueta -> estados de los saltos ya leidos
    blocks, live, origin, out = [], True, None, []      # bloques abiertos: (clase, estado al entrar, estado al final del "si")
    for line in body.split("\n"):
        code = line.split("//")[0].strip()
        if code.startswith("}"):
            kind_, before, then = blocks.pop() if blocks else ("bucle", None, None)
            ends = [(dict(temps), ())] if live else []
            if kind_ == "if" and code.startswith("} else"):
                blocks.append(("else", None, ends + [before] if code.startswith("} else if") else ends))
                temps, live = merge([before]), True
            else:
                if kind_ == "if":
                    ends.append(before)
                elif kind_ == "else":
                    ends += then
                if kind_ == "bucle" or code.startswith("} else"):
                    temps, live = {}, True
                else:
                    temps, live = merge(ends) if ends else {}, bool(ends)
                code = code[1:].strip()
                while code.startswith("}"):      # "} }": no se sigue
                    blocks and blocks.pop()
                    temps, live, code = {}, True, code[1:].strip()
        m = re.match(r"(L_\w+):", code)
        if m:
            states = came[m.group(1)] + ([(dict(temps), ())] if live else [])
            temps = merge(states) if states and len(came[m.group(1)]) == jumps[m.group(1)] else {}
            live, origin = True, None
        elif re.match(r"case |default:|do \{|for \(|while \(", code):
            temps, live = {}, live or not code.startswith("case 0x")
        parts = line.split(";")
        zero = ZERO.search(code)
        empty = set()
        if zero:
            empty = {zero.group(1)} | {a or b for a, b in re.findall(rf"(?:c\.r\[({REG})\]\.d\[0\] = |move\(c, ({REG}), )(?:c\.r\[)?{zero.group(1)}(?:\]\.d\[0\];|\))", code)}
        for i, part in enumerate(parts):
            parts[i] = part = ACCESS.sub(name, part)
            stmt = part.strip().lstrip("{ ").strip()
            gain = None
            m = LOAD.search(stmt)
            if m:
                src = m.group(3).strip("()") if m.group(3).startswith("(") and m.group(3).endswith(")") else m.group(3)
                gain = (m.group(1) or m.group(2), loaded(src))
            else:
                m = ADDRESS.search(stmt)
                if m:
                    n = kind(m.group(3))
                    off = tab.number(m.group(4)) if m.group(4) else 0
                    gain = (m.group(1) or m.group(2), (n if off == 0 else tab.s[n].get("incrustadas", {}).get(str(off))) if n else None)
                else:
                    m = MOVE.search(stmt)
                    if m:
                        src = f"u32(saved{m.group(3)})" if m.group(3) else f"reg(c, {m.group(2)})"
                        gain = (m.group(1), kind(src))
            m = LOCAL.search(stmt)
            if m and not re.match(r"saved\d|arg0", m.group(2)):
                v = m.group(2)
                got = valued(m.group(3)) if m.group(1) or not re.search(rf"\b{v} (?:[-+|&^*]|<<|>>)?= ", body.replace(m.group(0), "", 1)) else None
                fixed.pop(v, None)
                fixed.pop(f"u32({v})", None)
                if got:
                    fixed[v] = fixed[f"u32({v})"] = got
            for r in list(temps):
                if re.search(rf"c\.r\[{r}\](?:\.\w+\[0\])? (?:=|\+=|-=|\|=|&=)(?!=)|c\.r\[{r}\](?!\.(?:w|d|sd|f)\[0\])|\b(?:li|lw|move)\(c, {r},", part):
                    del temps[r]
            if gain and gain[1]:
                temps[gain[0]] = gain[1]
            if re.search(r"c\.r\[a0\](?:\.\w+\[0\])? = |\b(?:li|lw|move)\(c, a0,|set32\(c\.r\[a0\]", part):
                m = MOVE.search(stmt)
                origin = m.group(2) if m and m.group(1) == "a0" and re.fullmatch(r"s\d", m.group(2) or "") else None
            elif origin and re.search(rf"c\.r\[{origin}\]\.\w+\[0\] = |\b(?:li|lw|move)\(c, {origin},|set32\(c\.r\[{origin}\]", part):
                origin = None
            if CALLS.search(part):
                temps = {r: n for r, n in temps.items() if r[0] == "s"}
                called = TARGET.findall(part)
                n = tab.returns.get(called[-1]) if called else None
                if n:                                        # v0 queda con lo que devuelve; si devuelve su a0, es un constructor
                    temps["v0"] = n
                    if origin and tab.funcs.get(called[-1], {"param": {}})["param"].get("a0") == n:
                        temps.setdefault(origin, n)
                origin = None
            for x in GOTO.findall(part) if not code.startswith("case ") else ():
                came[x].append((dict(temps), empty if zero and zero.group(2) == "=" else ()))
        if ALWAYS.match(code):
            live = False
        for x in openings(code[len("}"):] if code.startswith("} else") else code):
            if x == "if" and not code.startswith("} else"):
                skip = zero and ("!=" in code and "if (c.r" in code or "if (!t)" in code)
                blocks.append(("if", (dict(temps), empty if skip else ()), None))
            elif x == "bucle":
                blocks.append(("bucle", None, None))
                temps = {}
            elif x == "suelta":
                blocks.append(("suelta", None, None))
        out.append(";".join(parts))
    return "\n".join(out)


def constants(tab):
    out = [BEGIN]
    for n in tab.used:
        e = tab.s[n]
        out.append(f"namespace {n} {{")
        for off, name in sorted(e["campos"].items(), key=lambda kv: int(kv[0])):
            out.append(f"constexpr std::uint32_t {name} = {int(off)}u;  // {e.get('tipos', {}).get(off, '')}")
        out.append("}  // namespace " + n)
    out.append(END)
    return "\n".join(out)


def rewrite_text(text, tab):
    """(texto nuevo, lineas cambiadas). Recorre todos los cuerpos; los que usan una global se revisan aunque no tengan base propia."""
    marks = [f"- {GP - g}u" for g in tab.globals] + [f"gp_::{n}" for n, d in tab.gp_names.items() if GP - d in tab.globals]
    named = re.compile(rf"\b(?:a0|s\d)_(?:{'|'.join(tab.s)})\b")
    out, pos, changed = [], 0, 0
    for m in BLOCK.finditer(text):
        if m.start() < pos:
            continue
        end = text.find("\n}\n", m.end())
        if end < 0:
            continue
        end += 3
        body = text[m.start():end]
        info = tab.funcs.get(m.group(1) or (m.group(2) or m.group(3)).upper().zfill(8))
        if not info and not any(x in body for x in marks) and not any(x in tab.returns for x in TARGET.findall(body)) and not named.search(body):
            continue
        new = rewrite(body, info or {"expr": {}, "s": {}, "param": {}}, tab)
        if new != body:
            changed += sum(1 for x, y in zip(body.split("\n"), new.split("\n")) if x != y)
            out += [text[pos:m.start()], new]
            pos = end
    out.append(text[pos:])
    return "".join(out), changed


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true")
    a = ap.parse_args()
    tab = Tables(json.loads((ROOT / "docs/re/STRUCTS.json").read_text(encoding="utf-8")))
    done, texts = 0, {}
    for f in override_sources(ROOT):
        new, n = rewrite_text(f.read_text(encoding="utf-8"), tab)
        done += n
        if n:
            texts[f] = new
    cpp = ROOT / "src/overrides/overrides.cpp"
    src = texts.get(cpp) or cpp.read_text(encoding="utf-8")
    block = constants(tab)
    if BEGIN in src:
        new = re.sub(re.escape(BEGIN) + r".*?" + re.escape(END), lambda m: block, src, flags=re.S)
    else:
        new = src.replace('#include "overrides_auto.inc"', block + '\n\n#include "overrides_auto.inc"', 1)
    if a.check:
        print(f"lineas por cambiar: {done}" + ("" if new == src else "; constantes desactualizadas"))
        return
    if new != src:
        texts[cpp] = new
    for f, text in texts.items():
        f.write_text(text, encoding="utf-8", newline="\n")
    print(f"lineas cambiadas: {done}")


if __name__ == "__main__":
    main()
