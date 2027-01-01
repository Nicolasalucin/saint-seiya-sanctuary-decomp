#!/usr/bin/env python3
"""Arma src/overrides/direct_calls.inc: de las direcciones de config/direct_calls.txt (las funciones del juego a las que más se llama en una pelea), cuál es
la función de C++ que la reemplaza, con la misma expresión que tiene en run(), run_clean(), run_manual() o run_auto(), en ese orden.

Para qué: en un procesador de 32 bits, llegar de una función a otra por el despacho común cuesta más que lo que hacen muchas de ellas (F-0299). Con la tabla,
ps2::call() salta directo. No agrega ni cambia ningún reemplazo: los casos salen del código, y los tests miran que el archivo esté al día.

Uso: direct_calls.py            escribe el archivo
     direct_calls.py --check    dice si está al día (1 = no)
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
LIST = ROOT / "config/direct_calls.txt"
OUT = "src/overrides/direct_calls.inc"
# (archivo, comienzo de la función) en el orden en que pregunta run()
SWITCHES = (("overrides.cpp", "bool run(Cpu &c, "), ("overrides_clean.cpp", "bool run_clean(Cpu *c, "),
            ("overrides_manual.cpp", "bool run_manual(Cpu &c, "), ("overrides_auto.inc", "static bool run_auto(Cpu &c, "))
CASE = re.compile(r"^\s*case (0x[0-9A-F]{8})u: (?:return (.+?);|CLEAN\((.+)\);)\s*(?://.*)?$")
# Los puntos que mira aspect.inc al entrar (Quick::kAlways): van por looked(), que hace esa visita.
LOOKED = ("0x00322740", "0x00322CE0", "0x00325720", "0x00325650", "0x003191A0", "0x0032CD40", "0x0014BAE0", "0x0031E060", "0x003178A0")
# Los demás de esa lista se siguen visitando siempre.
NEVER = ("0x00317A00", "0x0031A3D0", "0x0018BEE0", "0x0018BCE0", "0x0018C0C0", "0x00198F80", "0x00279C50", "0x00360640", "0x00361BC0", "0x002B5730",
         "0x0035E2C0", "0x002B5720", "0x00355780", "0x00135C4C")


def cases(root):
    found = {}
    for name, start in SWITCHES:
        text = (root / "src/overrides" / name).read_text(encoding="utf-8")
        assert text.count("\n" + start) >= 1, f"{name}: falta {start}"
        at = next(m.start() for m in re.finditer("\n" + re.escape(start) + r"[^;{]*\{", text))
        for line in text[at + 1:text.index("\n}", at)].split("\n"):
            m = CASE.match(line)
            if not m:
                assert not re.match(r"^\s*case 0x", line), f"{name}: caso sin forma conocida: {line.strip()[:160]}"
                continue
            found.setdefault(m[1], m[2] if m[2] else re.sub(r"\*c\b", "c", m[3]))
    return found


def wanted():
    return [f"0x{w.upper()}" for w in re.findall(r"^([0-9A-Fa-f]{8})\b", LIST.read_text(encoding="utf-8"), re.M)]


def text(root=ROOT):
    """El archivo para las fuentes de `root`: en el árbol público no está el código automático y quedan solo las escritas a mano."""
    found, lines = cases(root), []
    for pc in sorted(set(wanted())):
        if pc in NEVER or pc not in found:
            continue
        lines.append(f"{'LOOKED' if pc in LOOKED else 'DIRECT'}({pc}u, {found[pc]})")
    return ("// Generado por tools/re/direct_calls.py desde config/direct_calls.txt y los cases de run(), run_clean(), run_manual() y run_auto(): no editar.\n"
            "// Dirección de una función del juego y qué la reemplaza, en orden; LOOKED, las que además mira aspect.inc. Lo usa direct_call() (overrides.cpp).\n" + "\n".join(lines) + "\n")


def main():
    new = text()
    out = ROOT / OUT
    old = out.read_text(encoding="utf-8") if out.exists() else ""
    if "--check" in sys.argv[1:]:
        print("direct_calls.inc:", "al día" if new == old else "VIEJO: correr tools/re/direct_calls.py")
        return new != old
    out.write_text(new, encoding="utf-8", newline="\n")
    print(f"{new.count('(0x')} direcciones de {len(set(wanted()))}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
