#!/usr/bin/env python3
"""Junta los comentarios `// MOD-HOOK:` de src/, launcher/ y los parches del motor en docs/v2/MOD_HOOKS.md.

Un gancho marca el lugar donde un mod que recompila puede cambiar algo sin entender el resto. Uso: python tools/re/ganchos.py [--check]
"""
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "docs/v2/MOD_HOOKS.md"
PATCH = "patches/ps2-native-recomp/pc2-v2-ganchos.patch"
NAME = re.compile(r"^\s*(?:template <[^>]*>\s*)?(?:static |inline |constexpr |consteval |const |\[\[[^\]]*\]\] )*[\w:<>*& ,]*?[ *&](\w+)(?:\(|\[| =|\{| \{)")


def subject(lines, i):
    """Que nombra el gancho: lo definido en el mismo renglon, en los siguientes o, dentro de una funcion, la funcion que lo contiene."""
    here = lines[i].split("//")[0]
    m = NAME.match(here) if here.strip() else None
    if m:
        return m.group(1)
    if not lines[i].startswith(" "):
        for line in lines[i + 1:i + 6]:
            if line.lstrip().startswith("//") or not line.strip():
                continue
            m = NAME.match(line)
            return m.group(1) if m else ""
    for line in reversed(lines[:i]):
        if line[:1].isalpha() and line.rstrip().endswith("{"):
            m = NAME.match(line)
            return m.group(1) if m and m.group(1) != "namespace" else ""
    return ""


def hooks(path, lines):
    i = 0
    while i < len(lines):
        if "MOD-HOOK:" not in lines[i]:
            i += 1
            continue
        first, text = i, []
        while i < len(lines) and "MOD-HOOK:" in lines[i]:
            text.append(lines[i].split("MOD-HOOK:", 1)[1].strip())
            i += 1
            while i < len(lines) and re.match(r"\s*// (?!MOD-HOOK)", lines[i]) and not lines[first].split("//")[0].strip():
                text.append(lines[i].strip()[3:])
                i += 1
        yield path, first + 1, subject(lines, first), " ".join(text)


def render():
    files = subprocess.run(["git", "-C", str(ROOT), "ls-files", "src", "launcher/src"], capture_output=True, text=True, encoding="utf-8", check=True).stdout.split()
    found = {}
    for f in files:
        if f.endswith((".cpp", ".hpp", ".h", ".inc")):
            got = list(hooks(f, (ROOT / f).read_text(encoding="utf-8").split("\n")))
            if got:
                found[f] = got
    engine, name, at = {}, "", 0
    for line in (ROOT / PATCH).read_text(encoding="utf-8").split("\n"):
        if line.startswith("+++ b/"):
            name = line[6:]
        elif line.startswith("@@"):
            at = int(re.search(r"\+(\d+)", line).group(1)) - 1
        elif line[:1] in " +":
            at += 1
            if line.startswith("+") and "MOD-HOOK:" in line:
                engine.setdefault(name, []).append((name, at, "", line.split("MOD-HOOK:", 1)[1].strip()))
    out = ["# Lista de ganchos `MOD-HOOK`", "", "Generada por `tools/re/ganchos.py`: no editar a mano. Cómo usarlos: `MODDING_GUIDE.md`.", ""]
    total = 0
    for title, group in (("## Juego, programa, mods, red y launcher", found), (f"## Motor (dentro del runtime; los agrega `{PATCH}`)", engine)):
        out += [title, ""]
        for f, got in sorted(group.items()):
            out += [f"### `{f}`", ""]
            for _, line, what, text in got:
                out.append(f"- **{line}**{f' `{what}`' if what else ''}: {text}")
                total += 1
            out.append("")
    return "\n".join(out), total


def main():
    text, total = render()
    if "--check" in sys.argv:
        same = OUT.is_file() and OUT.read_text(encoding="utf-8") == text
        print(total, "ganchos;", "al dia" if same else "docs/v2/MOD_HOOKS.md desactualizado")
        return 0 if same else 1
    OUT.write_text(text, encoding="utf-8", newline="\n")
    print(total, "ganchos")
    return 0


if __name__ == "__main__":
    sys.exit(main())
