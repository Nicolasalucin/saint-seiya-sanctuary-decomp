#!/usr/bin/env python3
"""Pase determinista e idempotente de legibilidad sobre src/overrides: mismos numeros, escritos con su nombre.

  - destinos de llamada: CALL(0x00137CA0u, ...) -> CALL(fn::mat4_copy_00137CA0, ...). Los nombres salen de config/symbols/*.csv y, si ahi no
    esta, del identificador de la tabla de despacho; la lista queda en src/overrides/game/fn_names.inc (generada). Lo que no tiene
    nombre propio (FUN_, a_, vec_func_...) sigue como direccion.
  - floats guardados como enteros: 0x3F800000u o 1065353216u -> f32(1.0f). Un lui a medio armar (sigue un `| N`) no se toca; al terminar
    de armarlo se anota el valor en un comentario.
  - en los comentarios, las direcciones de funciones con nombre (FUN_0021F9E0 o 0021F9E0) pasan a su nombre.
  - restos de la traduccion: CALL_PTR y YIELD_AT en lugar de su texto, u32(x) por static_cast<std::uint32_t>(x), parentesis dobles, `0u + 4u`, `(x) & ~15u` (align16), `0ull + 0ull`, `X + 0ull` y el epilogo repetido (RETURN_FRAME).
`{ const bool t = X;  if (t) { goto L; } }` se deja: escribirlo como `if (X) goto L;` cambia el codigo que elige el compilador. Lo mismo pasa
con pasar `c.r[v0].w[0]`, `set32(c.r[v0], x)` o la copia de 64 bits a reg(), li() y move(): por eso conviven las dos formas.
No cambia ninguna operacion: se comprueba con tools/re/same_code.py (mismo codigo maquina).
Uso: python tools/re/legible.py [--check]
"""
import argparse
import csv
import re
import struct
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from source_tree import automatic_sources, override_sources  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
NAMES = "src/overrides/game/fn_names.inc"
UNCALLED = {0x001D3490, 0x001D3540, 0x001D37F0, 0x001D3CF0, 0x001D3F50, 0x001D4150, 0x001D6000, 0x001D68D0, 0x001D6A00, 0x001D6AA0, 0x0027A540, 0x0027AA20, 0x0027AAE0, 0x0027AE20, 0x0027B5E0, 0x002761E0, 0x00276230, 0x00222960, 0x00276500, 0x001DADF0, 0x00281A50, 0x00281BD0, 0x00281CB0, 0x00282560, 0x0028A930, 0x00276660, 0x0028A210, 0x0028A2F0, 0x00280F90, 0x00330FB0, 0x00330FE0}  # van en la lista aunque ninguna llamada del codigo las nombre
CASE = re.compile(r"case 0x([0-9A-F]{8})u:\s*return\s+(?:start\(c, depth, \d+, )?(\w+)")
WEAK = re.compile(r"^(?:FUN_|Thunk_|entry_|a_|vec_func_|func_|m_|sub_)[0-9A-Fa-f]{6,8}|^(?:start|true|false|run|run_auto|run_manual|run_clean|override_run)$")
CALL = re.compile(r"\b((?:CALL|TAIL|invoke|call|call_game|tail|jal)\((?:c, depth, |c, |g, )?)(?:0x([0-9A-F]{8})u|fn::(\w+_([0-9A-F]{8})))(?=[,)])")
IN_TABLE = re.compile(r"\bfn::\w+_([0-9A-F]{8})\b")  # tambien los que se nombran en una tabla de funciones y no en una llamada
FLOAT_AT = re.compile(r"((?:static_cast<std::int32_t>|\bi32)\(|\bsx\(|\bli\(c, \w+, |\bset32\(c\.r\[\w+\], |\bc\.f\[\d+\] = |\bst32\([^;]*, |\bg\.write32\([^;]*, )"
                      r"(0x[0-9A-F]{8}|\d{9,10})u(?=\)|;)")
OR = re.compile(r"(?:c\.r\[(\w+)\]\.d\[0\] = c\.r\[(\w+)\]\.d\[0\] \| (\d+)ull;|li\(c, (\w+), reg\(c, (\w+)\) \| (\d+)u\);)")
TARGET = re.compile(r"c\.r\[(\w+)\]\.sd\[0\] = |li\(c, (\w+), |set32\(c\.r\[(\w+)\], ")
MENTION = re.compile(r"(?<![\w:])(?:FUN_)?(00[1-4][0-9A-F]{5})\b(?!:)")
SIMPLE = [
    (re.compile(r"(li\(c, \w+, )0u \+ (0x[0-9A-F]+u|\d+u)\);"), r"\1\2);"),
    (re.compile(r"= 0ull \+ 0ull;"), "= 0ull;"),
    (re.compile(r"= (c\.r\[\w+\]\.d\[0\]) \+ 0ull;"), r"= \1;"),
    (re.compile(r"\{ const std::uint32_t to = reg\(c, ra\); li\(c, sp, reg\(c, sp\) \+ (\d+)u\);  c\.pc = to; return true; \}"), r"RETURN_FRAME(\1);"),
    (re.compile(r"\{ const std::uint32_t t = c\.r\[ra\]\.w\[0\]; set32\(c\.r\[sp\], c\.r\[sp\]\.w\[0\] \+ (\d+)u\);  c\.pc = t; return true; \}"), r"RETURN_FRAME(\1);"),
    (re.compile(r"\bif \(c\.budget < 0 && preempt\(c\)\) \{ c\.pc = (0x[0-9A-F]{8}u) \| kUnwind; return true; \}"), r"YIELD_AT(\1);"),
    (re.compile(r"\{ const std::uint32_t t = c\.r\[(\w+)\]\.w\[0\]; +(?:([^;{}]+);)? *if \(!jal\(c, t, (0x[0-9A-F]{8}u), depth\)\) return true; \}"),
     lambda m: f"CALL_PTR({m.group(1)}, {m.group(3)}" + (f", {m.group(2)}" if m.group(2) else "") + ");"),
    (re.compile(r"\b0ull \+ static_cast<std::uint64_t>\((\d+)ll\)"), r"\1ull"),
    (re.compile(r"\b0ull \+ (static_cast<std::uint64_t>\(-\d+ll\))"), r"\1"),
    (re.compile(r"(?<![\w>])\((c\.r\[\w+\]\.w\[0\]|reg\(c, \w+\)|\w+)((?: [+-] [\w:]+)*)\) & ~15u"), r"align16(\1\2)"),
    (re.compile(r"(?<=[(,=] )(c\.r\[\w+\]\.w\[0\]|reg\(c, \w+\)) & ~15u|(?<=\()(c\.r\[\w+\]\.w\[0\]|reg\(c, \w+\)) & ~15u"),
     lambda m: f"align16({m.group(1) or m.group(2)})"),
    (re.compile(r"\bstatic_cast<std::uint(8|16|32|64)_t>\("), r"u\1("),
    (re.compile(r"\bstatic_cast<std::int(8|16|32|64)_t>\("), r"i\1("),
]


def as_float(bits, any_value=False):
    """Texto del float si `bits` es un valor que alguien escribiria a mano; si no, None."""
    exp = bits >> 23 & 0xFF
    if not (0x74 <= exp <= 0x96):   # de 0,0005 a 16 millones
        return None
    v = struct.unpack("<f", struct.pack("<I", bits))[0]
    for digits in range(1, 9 if any_value else 6):
        s = f"{v:.{digits}g}"
        if struct.pack("<f", float(s)) == struct.pack("<I", bits):
            s = repr(float(s))
            return None if "e" in s else s + "f"
    return None


JUMPS = re.compile(r"(\s*)(\{.*switch \(t\) \{) ((?:case 0x[0-9A-F]{8}u: goto L_[0-9A-F]{8}(?:; )?)+); (default: break; \} return tail\(c, t, depth\); \})\s*$")
DOUBLE = re.compile(r"\b((?:ld|st|g\.read|g\.write)(?:8|16|32|64|128)\()\(")


def single_parens(code):
    """ld32((x + 4u)) -> ld32(x + 4u): el parentesis de adentro abarca un argumento entero."""
    at = 0
    while m := DOUBLE.search(code, at):
        depth, i = 1, m.end()
        while i < len(code) and depth:
            depth += {"(": 1, ")": -1}.get(code[i], 0)
            i += 1
        if not depth and code[i:i + 1] in (")", ","):
            code = code[:m.end() - 1] + code[m.end():i - 1] + code[i:]
        at = m.end() - 1 if not depth and code[i - 2:i - 1] in (")", ",") else m.end()
    return code


def names(texts):
    """{direccion: nombre con la direccion al final}"""
    out = {}
    for p in sorted((ROOT / "config/symbols").glob("*.csv")):
        for r in csv.DictReader(p.open(encoding="utf-8")):
            if r["kind"] == "function" and r["name"] and not WEAK.match(r["name"]):
                out.setdefault(int(r["address"], 16), r["name"])
    # en el arbol publicado falta el codigo automatico, de donde salen algunos nombres: valen los de la lista ya generada
    if not automatic_sources(ROOT) and (ROOT / NAMES).exists():
        for n, a in re.findall(r"std::uint32_t (\w+) = 0x([0-9A-F]{8})u;", (ROOT / NAMES).read_text(encoding="utf-8")):
            out.setdefault(int(a, 16), n)
    users = {}
    for t in texts.values():
        for m in CASE.finditer(t):
            users.setdefault(m.group(2), set()).add(int(m.group(1), 16))
    for ident, addrs in users.items():
        if len(addrs) == 1 and not WEAK.match(ident):
            out.setdefault(next(iter(addrs)), ident)
    done = {}
    for a, n in out.items():
        if not n.endswith("_%08X" % a):
            n = re.sub(r"_?(?:FUN_)?0*%X$" % a, "", n, flags=re.I) + "_%08X" % a
        done[a] = n
    return done


def overwrites(line, reg):
    return re.search(rf"c\.r\[{reg}\]\.(?:s?d|u?w)\[0\] = |\b(?:set32|ld128)\(c\.r\[{reg}\],|\b(?:li|move|lw)\(c, {reg},|\bV?CALL\(|\binvoke\(", line) is not None


def pass_text(text, table, used):
    def call(m):
        a = int(m.group(2) or m.group(4), 16)
        if a not in table:
            return m.group(1) + "0x%08Xu" % a
        used.add(a)
        return m.group(1) + "fn::" + table[a]
    lines = text.split("\n")
    block = False   # el bloque STRUCTS de overrides.cpp lo escribe apply_structs.py
    for i, line in enumerate(lines):
        block = "STRUCTS-BEGIN" in line or block and "STRUCTS-END" not in line
        if block:
            continue
        cut = line.find("//")
        code, rest = (line, "") if cut < 0 else (line[:cut], line[cut:])
        if rest and not rest.startswith("//@") and "#line" not in rest:
            rest = MENTION.sub(lambda m: table.get(int(m.group(1), 16), m.group(0)), rest)
            lines[i] = code + rest
        if not code.strip() or '"' in code:
            continue
        for rx, new in SIMPLE:
            code = rx.sub(new, code)
        code = single_parens(code)
        code = CALL.sub(call, code)
        used.update(a for a in (int(x, 16) for x in IN_TABLE.findall(code)) if a in table)

        def number(m):
            bits = int(m.group(2), 0)
            direct = m.group(1).startswith("c.f[")
            s = as_float(bits, direct)
            t = TARGET.search(code)
            if t and not direct:   # lui a medio armar: el `| N` viene en las lineas siguientes
                reg = next(x for x in t.groups() if x)
                for nxt in lines[i + 1:i + 9]:
                    o = OR.search(nxt)
                    if o and reg in (o.group(2), o.group(5)):
                        full = as_float(bits | int(o.group(3) or o.group(6)), True)
                        if full and "//" not in nxt:
                            k = lines.index(nxt, i + 1)
                            lines[k] = nxt + "  // = " + full
                        return m.group(0)
                    if overwrites(nxt, reg):   # el registro ya tiene otra cosa: este numero estaba completo
                        break
            if s is None or m.group(1).count("(") > 1 and re.search(r"static_cast<std::uint|\bu\d+\(", m.group(1)):
                return m.group(0)
            return m.group(1) + f"f32({s})"
        code = FLOAT_AT.sub(number, code)
        if len(code) > 150 and (m := JUMPS.match(code)):   # tabla de saltos: cuatro destinos por renglon
            cases = m.group(3).split("; ")
            pad = m.group(1) + "    "
            code = "\n".join([m.group(1) + m.group(2)] + [pad + "; ".join(cases[k:k + 4]) + ";" for k in range(0, len(cases), 4)] + [pad + m.group(4)])
        lines[i] = code + rest
    return "\n".join(lines)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true", help="solo cuenta las lineas que cambiarian")
    a = ap.parse_args()
    out = ROOT / NAMES
    texts = {f: f.read_text(encoding="utf-8") for f in override_sources(ROOT) if f != out}
    table, changed = names(texts), 0
    used = UNCALLED & table.keys()
    for f, t in texts.items():
        new = pass_text(t, table, used)
        if new != t:
            changed += sum(x != y for x, y in zip(t.split("\n"), new.split("\n")))
            if not a.check:
                f.write_text(new, encoding="utf-8", newline="\n")
    body = ("// Generado por tools/re/legible.py desde config/symbols y la tabla de despacho: no editar a mano.\n"
            "// Direccion en el ejecutable de PS2 de cada funcion que el codigo llama (y de las de UNCALLED), con su nombre. `maybe_` = nombre probable, sin confirmar.\n"
            "namespace fn {\n" + "".join(f"inline constexpr std::uint32_t {table[x]} = 0x{x:08X}u;\n" for x in sorted(used)) + "}  // namespace fn\n")
    if (out.read_text(encoding="utf-8") if out.exists() else "") != body:
        changed += 1
        if not a.check:
            out.write_text(body, encoding="utf-8", newline="\n")
    print(f"{len(used)} funciones llamadas por nombre; lineas {'por cambiar' if a.check else 'cambiadas'}: {changed}")


if __name__ == "__main__":
    main()
