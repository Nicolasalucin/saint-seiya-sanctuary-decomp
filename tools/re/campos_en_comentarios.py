#!/usr/bin/env python3
"""Pase determinista e idempotente: en los comentarios, `objeto+276` pasa a `objeto+276 (modelo)` cuando el campo tiene nombre.

Solo si el codigo de esa misma funcion usa ese desplazamiento con UN solo nombre de campo, y ningun otro acceso suelto lo usa como numero.
`luchador+N`, `combate+N`, `partida+N` y `control+N` (ia_luchador) salen directo de docs/re/STRUCTS.json. No toca codigo.
Uso: python tools/re/campos_en_comentarios.py [--check]
"""
import argparse
import json
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from source_tree import override_sources  # noqa: E402

ROOT = Path(__file__).resolve().parents[2]
HEAD = re.compile(r"^(?:static |inline )?(?:Task|bool|void|int|float|std::\w+|u32|auto) \w+\(.*\{\s*$")
FIELD = re.compile(r"\b([a-z]\w+)::([a-z]\w*)\b")
RAW = re.compile(r"(?<![\w.])(\d+)u\b")
MENTION = re.compile(r"\b(objeto|self|luchador|combate|partida|control)\+(\d{1,5})\b(?!\.\.|\*| ?\()")
WIDTH = 160
GLUED = re.compile(r"(\+\d+) \((\w+)\)")
FRESH = re.compile(r"MOD-HOOK|FUN_|- |\w+_[0-9A-F]{8}:")
DIRECT = {"luchador": "luchador", "combate": "combate", "partida": "partida", "control": "ia_luchador"}


def wrap(run):
    """Los renglones de comentario que pasan el ancho empujan lo que sobra al siguiente del mismo parrafo."""
    out, carry = [], ""
    for i, line in enumerate(run):
        pad, body = line[:line.index("//")] + "// ", line[line.index("//") + 2:].strip()
        if carry and FRESH.match(body):   # empieza otra cosa: lo que sobraba queda en su propio renglon
            out.append(pad + carry)
            carry = ""
        words, cur, carry = GLUED.sub("\\1\0(\\2)", f"{carry} {body}".strip()).split(" "), "", ""
        for k, word in enumerate(words):
            if cur and len(pad) + len(cur) + 1 + len(word) > WIDTH:
                carry = " ".join(words[k:]).replace("\0", " ")
                break
            cur = f"{cur} {word}" if cur else word
        out.append(pad + cur.replace("\0", " "))
        while carry and i == len(run) - 1:
            out.append(pad + carry) if len(pad) + len(carry) <= WIDTH else out.extend(wrap([pad + carry]))
            carry = ""
    return out


def blocks(lines):
    """(primera linea de comentario, fin) de cada funcion, con el comentario que lleva encima."""
    i = 0
    while i < len(lines):
        if HEAD.match(lines[i]):
            end = next((k for k in range(i, len(lines)) if lines[k][:1] == "}"), i)
            top = i
            while top and (lines[top - 1].startswith("//") or lines[top - 1].startswith("template")):
                top -= 1
            yield top, end
            i = end
        i += 1


def pass_text(text, structs):
    offsets = {f"{n}::{v}": int(k) for n, e in structs.items() for k, v in e.items()}
    lines, count, out = text.split("\n"), 0, {}
    for top, end in blocks(lines):
        names, raw = {}, set()
        for line in lines[top:end]:
            code = line.split("//")[0]
            for m in FIELD.finditer(code):
                if m.group(0) in offsets:
                    names.setdefault(offsets[m.group(0)], set()).add(m.group(2))
            raw |= {int(x) for x in re.findall(r"\+ (\d+)u\b", code)}

        def name(m):
            n = int(m.group(2))
            if m.group(1) in DIRECT:
                f = structs.get(DIRECT[m.group(1)], {}).get(str(n))
            else:
                f = next(iter(names[n])) if len(names.get(n, ())) == 1 and n not in raw else None
            return f"{m.group(0)} ({f})" if f else m.group(0)
        i = top
        while i < end:   # un grupo de renglones de comentario seguidos, o el comentario al final de una linea de codigo
            cut = lines[i].find("//")
            last = i + 1
            if cut < 0 or lines[i].lstrip().startswith("//@") or "#line" in lines[i]:
                i += 1
                continue
            alone = not lines[i][:cut].strip()
            while alone and last < end and lines[last].startswith(lines[i][:cut] + "//") and not lines[last].lstrip().startswith("//@"):
                last += 1
            run = lines[i:last]
            seen, said = set(), "\n".join(x[cut:] for x in run)

            def once(m):   # en un mismo comentario alcanza con decirlo una vez
                if m.group(0) in seen or f"{m.group(0)} (" in said:
                    return m.group(0)
                seen.add(m.group(0))
                return name(m)
            new = [x[:cut] + MENTION.sub(once, x[cut:]) for x in run]
            if new != run:
                count += sum(x != y for x, y in zip(run, new))
                out[i] = (last, wrap(new) if alone else new)
            i = last
    for i, (last, new) in sorted(out.items(), reverse=True):
        lines[i:last] = new
    return "\n".join(lines), count


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--check", action="store_true", help="solo cuenta")
    a = ap.parse_args()
    structs = {e["nombre"]: e["campos"] for e in json.loads((ROOT / "docs/re/STRUCTS.json").read_text(encoding="utf-8"))}
    total = 0
    for f in override_sources(ROOT):
        if "game" not in f.parts or f.name in ("fn_names.inc", "datos.inc"):
            continue
        text = f.read_text(encoding="utf-8")
        new, n = pass_text(text, structs)
        total += n
        if n and not a.check:
            f.write_text(new, encoding="utf-8", newline="\n")
    print(f"comentarios {'por completar' if a.check else 'completados'}: {total}")


if __name__ == "__main__":
    main()
