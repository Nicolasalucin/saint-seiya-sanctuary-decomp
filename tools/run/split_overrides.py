#!/usr/bin/env python3
"""Parte overrides.cpp (una sola unidad de ~730 mil lineas, ~28 min en un hilo) en N unidades que se compilan en paralelo.

Transformacion de compilacion: no cambia las fuentes. Arma el texto completo (incluye en linea los .inc/.cpp locales) y:
  - cabecera (lo de overrides.cpp antes de los includes pesados): cada definicion queda en todas las unidades como inline
    (static -> inline; variables no constantes -> inline), asi se siguen expandiendo en linea y comparten estado;
  - zona pesada (overrides_auto.inc, overrides_manual.cpp, overrides_clean.cpp y los *_tasks.cpp): cada definicion de
    funcion va a una sola unidad; en las demas queda su declaracion. static se quita (enlace externo dentro del espacio
    de nombres) y "namespace {" pasa a "inline namespace ovr {" (mismo alcance, pero visible entre unidades);
  - cola (run, override_run, aspect.inc...): solo en la unidad 0.
Plantillas, structs, constexpr e inline quedan enteros en todas.

Uso: split_overrides.py <dir de src/overrides> <dir de salida> [N]   (escribe overrides.cpp y overrides_part_K.cpp)
"""
import os
import re
import sys

HEAVY_FIRST = '#include "overrides_auto.inc"'


def inline_includes(path, root, out, seen):
    here = os.path.dirname(path)
    with open(path, encoding='utf-8') as f:
        lines = f.read().split('\n')
    if lines and lines[-1] == '':
        lines.pop()
    rel = os.path.relpath(path, root).replace('\\', '/')
    out.append(f'#line 1 "{rel}"')
    for n, line in enumerate(lines, 1):
        m = re.match(r'\s*#\s*include\s+"([^"]+)"\s*$', line)
        if m and m.group(1).endswith(('.inc', '.cpp')):
            sub = None
            for base in (here, root):
                p = os.path.normpath(os.path.join(base, m.group(1)))
                if os.path.isfile(p):
                    sub = p
                    break
            if sub:
                inline_includes(sub, root, out, seen)
                out.append(f'#line {n + 1} "{rel}"')
                continue
        out.append(line)


class Scan:
    """Recorre el texto a nivel de espacio de nombres y lo corta en piezas (tipo, texto)."""

    def __init__(self, text):
        self.t = text
        self.n = len(text)

    def skip_lit(self, i):
        """Si en i empieza un comentario/cadena/caracter, devuelve el indice despues; si no, None."""
        t = self.t
        c = t[i]
        if c == '/' and i + 1 < self.n:
            if t[i + 1] == '/':
                j = t.find('\n', i)
                return self.n if j < 0 else j
            if t[i + 1] == '*':
                j = t.find('*/', i + 2)
                return self.n if j < 0 else j + 2
        if c == '"' or c == "'":
            j = i + 1
            while j < self.n and t[j] != c:
                if t[j] == '\\':
                    j += 1
                elif t[j] == '\n':
                    break
                j += 1
            return j + 1
        return None

    def match_brace(self, i):
        """t[i] == '{': devuelve el indice despues de su '}'."""
        t = self.t
        depth = 0
        while i < self.n:
            k = self.skip_lit(i)
            if k is not None:
                i = k
                continue
            c = t[i]
            if c == '#' and self.at_line_start(i):
                i = self.pp_end(i)
                continue
            if c == '{':
                depth += 1
            elif c == '}':
                depth -= 1
                if depth == 0:
                    return i + 1
            i += 1
        raise SystemExit('llave sin cerrar')

    def at_line_start(self, i):
        j = i - 1
        while j >= 0 and self.t[j] in ' \t':
            j -= 1
        return j < 0 or self.t[j] == '\n'

    def pp_end(self, i):
        t = self.t
        while True:
            j = t.find('\n', i)
            if j < 0:
                return self.n
            if t[j - 1] == '\\' or (t[j - 1] == '\r' and t[j - 2] == '\\'):
                i = j + 1
                continue
            return j + 1


def strip_comments(s):
    s = re.sub(r'/\*.*?\*/', ' ', s, flags=re.S)
    s = re.sub(r'//[^\n]*', ' ', s)
    return s


def depth0(s, ch):
    d = 0
    for c in s:
        if c == ch and d == 0:
            return True
        if c in '(<[':
            d += 1
        elif c in ')>]':
            d -= 1
    return False


def has_eq0(s):
    d = 0
    for k, c in enumerate(s):
        if c in '([':
            d += 1
        elif c in ')]':
            d -= 1
        elif c == '=' and d == 0 and s[k + 1:k + 2] != '=' and s[k - 1:k] not in '<>!=':
            return True
    return False


SPEC = re.compile(r'^(\s*(?:\[\[[^\]]*\]\]\s*)*)')


def code_start(piece):
    """Indice donde empieza el codigo (despues de comentarios y blancos iniciales)."""
    i = 0
    while True:
        m = re.match(r'\s*(//[^\n]*|/\*.*?\*/)', piece[i:], flags=re.S)
        if not m:
            break
        i += m.end()
    m = re.match(r'\s*', piece[i:])
    return i + m.end()


def respec(piece, mode):
    """mode: 'drop' quita static inicial; 'inline' lo cambia por inline (o agrega inline)."""
    k = code_start(piece)
    head = piece[k:]
    m = re.match(r'((?:\[\[[^\]]*\]\]\s*)*)static\s+', head)
    if m:
        rest = head[m.end():]
        if mode == 'inline' and not re.match(r'(inline|constexpr)\b', rest):
            rest = 'inline ' + rest
        return piece[:k] + m.group(1) + rest
    if mode == 'inline' and not re.match(r'(?:\[\[[^\]]*\]\]\s*)*(inline|constexpr|template|extern|consteval)\b', head):
        a = re.match(r'(?:\[\[[^\]]*\]\]\s*)*', head).end()
        return piece[:k] + head[:a] + 'inline ' + head[a:]
    return piece


def main():
    src, outdir = sys.argv[1], sys.argv[2]
    nparts = int(sys.argv[3]) if len(sys.argv) > 3 else 10
    root = os.path.abspath(src)
    with open(os.path.join(root, 'overrides.cpp'), encoding='utf-8') as f:
        main_lines = f.read().split('\n')
    first = main_lines.index(HEAVY_FIRST)
    last = first
    while main_lines[last + 1].startswith('#include "'):
        last += 1
    # Texto completo con los includes en linea, marcando las zonas.
    whole = []
    inline_includes(os.path.join(root, 'overrides.cpp'), root, whole, set())
    # Ubicar zonas: la linea #line que sigue a la ultima inclusion pesada.
    rel = 'overrides.cpp'
    start_mark = None
    end_mark = None
    for k, line in enumerate(whole):
        if line == f'#line {first + 1} "{rel}"' and start_mark is None:
            pass
        if start_mark is None and line == '#line 1 "overrides_auto.inc"':
            start_mark = k
        if line == f'#line {last + 2} "{rel}"':
            end_mark = k
    assert start_mark is not None and end_mark is not None, (start_mark, end_mark)
    text = '\n'.join(whole) + '\n'
    off_heavy = len('\n'.join(whole[:start_mark])) + 1
    off_tail = len('\n'.join(whole[:end_mark])) + 1

    def region(i):
        return 'header' if i < off_heavy else ('heavy' if i < off_tail else 'tail')

    sc = Scan(text)
    pieces = []  # (kind, region, text, extra)
    report = []
    i = 0
    stmt = 0
    ns_depth_at = {}  # nada
    stack = []
    n = sc.n
    depth_tail = None
    while i < n:
        if depth_tail is None and stmt >= off_tail:
            depth_tail = len(stack)
        c = text[i]
        k = sc.skip_lit(i)
        if k is not None:
            i = k
            continue
        if c == '#' and sc.at_line_start(i) and not strip_comments(text[stmt:i]).strip():
            e = sc.pp_end(i)
            pieces.append(('keep', region(stmt), text[stmt:e], None))
            i = stmt = e
            continue
        if c == ';':
            body = text[stmt:i + 1]
            pieces.append(('decl', region(stmt), body, None))
            i = stmt = i + 1
            continue
        if c == '}':
            # cierre de espacio de nombres
            pieces.append(('keep', region(stmt), text[stmt:i + 1], None))
            stack.pop()
            i = stmt = i + 1
            continue
        if c == '{':
            head = strip_comments(text[stmt:i]).strip()
            if re.match(r'^(inline\s+)?namespace\b', head) or re.match(r'^extern\s+"C"', head):
                piece = text[stmt:i + 1]
                if re.match(r'^namespace$', head):
                    piece = piece[:code_start(piece)] + 'inline namespace ovr {'
                pieces.append(('keep', region(stmt), piece, None))
                stack.append(head)
                i = stmt = i + 1
                continue
            e = sc.match_brace(i)
            if re.match(r'^template\b', head) or re.match(r'^(typedef\s+)?(struct|class|union|enum)\b', head) or has_eq0(head):
                # sigue hasta el ';' (o queda como parte de la declaracion)
                if re.match(r'^template\b', head):
                    m = re.match(r'\s*;', text[e:])
                    if m:
                        e += m.end()
                    pieces.append(('keep', region(stmt), text[stmt:e], None))
                    i = stmt = e
                else:
                    i = e
                continue
            if '(' in head:
                body = text[i:e]
                pieces.append(('func', region(stmt), text[stmt:i], body))
                i = stmt = e
                continue
            report.append('desconocido: ' + head[:120])
            pieces.append(('keep', region(stmt), text[stmt:e], None))
            i = stmt = e
            continue
        i += 1
    tailtxt = text[stmt:]
    pieces.append(('keep', 'tail', tailtxt, None))
    joined = "".join(p[2] + (p[3] or "") for p in pieces).replace("inline namespace ovr {", "namespace {")
    if joined != text:
        k = next(j for j in range(min(len(joined), len(text))) if joined[j] != text[j])
        raise SystemExit(f"desfase en {k}: {text[k-200:k+100]!r} || {joined[k-50:k+100]!r}")

    # Reparto de las funciones pesadas por tamano.
    heavy = [k for k, p in enumerate(pieces) if p[0] == 'func' and p[1] == 'heavy']
    total = sum(len(pieces[k][3]) for k in heavy)
    owner = {}
    acc = 0
    for k in heavy:
        owner[k] = min(nparts - 1, acc * nparts // total)
        acc += len(pieces[k][3])

    def is_keep_func(sig):
        h = strip_comments(sig).strip()
        return bool(re.match(r'^(?:\[\[[^\]]*\]\]\s*)*(static\s+)?(inline|constexpr|consteval|auto)\b', h))

    variables = []
    outs = [[] for _ in range(nparts)]
    for k, (kind, reg, txt, extra) in enumerate(pieces):
        if kind == 'keep':
            for p in range(nparts):
                if reg == 'tail' and p != 0:
                    continue
                outs[p].append(txt)
            continue
        if kind == 'decl':
            h = strip_comments(txt).strip()
            if h == ';':
                for p in range(nparts):
                    if reg != 'tail' or p == 0:
                        outs[p].append(txt)
                continue
            fdecl = depth0(h, '(') and not has_eq0(h) and not re.match(r'^(using|typedef|static_assert|friend|template|struct|class|enum|union)\b', h)
            isconst = re.search(r'\b(const|constexpr|constinit)\b', h.split('(')[0].split('=')[0]) or re.match(r'^(using|typedef|static_assert|extern|template|struct|class|enum|union|inline)\b', h)
            if fdecl:
                new = respec(txt, 'drop')
                for p in range(nparts):
                    if reg == 'tail' and p != 0:
                        continue
                    outs[p].append(new)
                continue
            if isconst:
                for p in range(nparts):
                    if reg == 'tail' and p != 0:
                        continue
                    outs[p].append(txt)
                continue
            variables.append((reg, h[:140]))
            if reg == 'header':
                new = respec(txt, 'inline')
                for p in range(nparts):
                    outs[p].append(new)
            elif reg == 'tail':
                outs[0].append(txt)
            else:
                raise SystemExit('variable en zona pesada (sin tratar): ' + h[:200])
            continue
        # funciones
        if reg == 'header':
            new = respec(txt, 'inline') + extra
            for p in range(nparts):
                outs[p].append(new)
        elif reg == 'tail':
            outs[0].append(txt + extra)
        elif is_keep_func(txt):
            new = respec(txt, 'inline') + extra
            for p in range(nparts):
                outs[p].append(new)
        else:
            sig = respec(txt, 'drop')
            defs = ''.join(m.group(0) for m in re.finditer(r'(?m)^[ \t]*#[ \t]*(define|undef)\b[^\n]*(\\\n[^\n]*)*\n', extra))
            for p in range(nparts):
                if p == owner[k]:
                    outs[p].append(sig + extra)
                else:
                    outs[p].append(sig.rstrip() + ';' + ('\n' + defs if defs else ''))
    depth_at_tail = depth_tail
    os.makedirs(outdir, exist_ok=True)
    for p in range(nparts):
        name = 'overrides.cpp' if p == 0 else f'overrides_part_{p}.cpp'
        body = ''.join(outs[p])
        if p:
            body += '\n' + '}\n' * depth_at_tail
        # A call from a coroutine to a fixed function: INVOKE (overrides.cpp) is the same text on a PC and the short way in on 32-bit ARM.
        body = re.sub(r'\bg\.invoke\((fn::\w+), ', r'g.INVOKE(\1) ', body)
        with open(os.path.join(outdir, name), 'w', encoding='utf-8', newline='\n') as f:
            f.write('// Generado por split_overrides.py desde overrides.cpp: no editar.\n' + body)
    print(f'{len(heavy)} funciones pesadas en {nparts} unidades; espacios abiertos al final de la zona pesada: {depth_at_tail}')
    for v in variables:
        print('variable', v)
    for r in report:
        print(r)


if __name__ == '__main__':
    main()
