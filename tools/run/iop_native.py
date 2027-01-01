#!/usr/bin/env python3
"""Traduce a C++ el codigo de modulos IRX del IOP, para ejecutarlo sin interprete (PS2_NATIVE_IOP=ssd; docs/C1_NATIVO_SSD.md).

Uso:  python tools/run/iop_native.py <salida.cpp> <grupo>=<modulo.IRX>[,<modulo.IRX>...] [<grupo>=...]

La salida es codigo derivado de los modulos del juego del usuario: se genera en su PC, junto al runtime, y no se versiona.
Cada funcion del modulo queda como una funcion de C++ con los mismos bloques, la misma cuenta de ciclos y los mismos accesos a
memoria que el interprete (runtime/src/iop/cpu.cpp). Las bibliotecas del sistema y los registros de hardware de HARDWARE se
atienden desde aca (SYSTEM, HLOAD, HSTORE). Lo que no se puede traducir (syscall, COP0, otro registro de hardware) sale al
interprete, que ejecuta esa instruccion y vuelve a entrar.
"""
import struct
import sys
from pathlib import Path

MAX_BLOCK = 60  # el interprete corta en 64: asi un bloque traducido nunca es mas largo que el suyo

SPECIAL = {0: 'sll', 2: 'srl', 3: 'sra', 4: 'sllv', 6: 'srlv', 7: 'srav', 8: 'jr', 9: 'jalr', 0xC: 'syscall', 0xD: 'break', 0xF: 'nop',
           0x10: 'mfhi', 0x11: 'mthi', 0x12: 'mflo', 0x13: 'mtlo', 0x18: 'mult', 0x19: 'multu', 0x1A: 'div', 0x1B: 'divu',
           0x20: 'addu', 0x21: 'addu', 0x22: 'subu', 0x23: 'subu', 0x24: 'and', 0x25: 'or', 0x26: 'xor', 0x27: 'nor',
           0x2A: 'slt', 0x2B: 'sltu'}
TO_RD = {'sll', 'srl', 'sra', 'sllv', 'srlv', 'srav', 'mfhi', 'mflo', 'addu', 'subu', 'and', 'or', 'xor', 'nor', 'slt', 'sltu'}
OPCODES = {1: 'regimm', 2: 'j', 3: 'jal', 4: 'beq', 5: 'bne', 6: 'blez', 7: 'bgtz', 8: 'addiu', 9: 'addiu', 0xA: 'slti', 0xB: 'sltiu',
           0xC: 'andi', 0xD: 'ori', 0xE: 'xori', 0xF: 'lui', 0x20: 'lb', 0x21: 'lh', 0x22: 'lwl', 0x23: 'lw', 0x24: 'lbu', 0x25: 'lhu',
           0x26: 'lwr', 0x28: 'sb', 0x29: 'sh', 0x2A: 'swl', 0x2B: 'sw', 0x2E: 'swr', 0x2F: 'nop'}
ENDS = {'jr', 'jalr', 'regimm', 'j', 'jal', 'beq', 'bne', 'blez', 'bgtz'}
OUT = {'syscall', 'break', 'cop0', 'bad'}


def decode(w):
    op = w >> 26
    if op == 0:
        name = SPECIAL.get(w & 63, 'bad')
        return 'nop' if name in TO_RD and not (w >> 11) & 31 else name
    if op == 0x10:
        return 'cop0'
    name = OPCODES.get(op, 'bad')
    return 'nop' if 8 <= op <= 0xF and not (w >> 16) & 31 else name


def sext(v):
    return v - 0x10000 if v & 0x8000 else v


def fnv(data):
    h = 0xCBF29CE484222325
    for b in data:
        h = ((h ^ b) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
    return h


# Instrucciones que en el juego tocan siempre un registro de hardware (direccion adentro del modulo), contadas del arranque a la pelea: se hacen sin
# salir al interprete (HLOAD, HSTORE). Una que falte, o un modulo de otra edicion, anda igual: sale, como todas las demas.
HARDWARE = {
    'libsd': (0x130, 0x1D4, 0x204, 0x234, 0x264, 0x294, 0x2C4, 0x2F4, 0x324, 0x610, 0x63C, 0xC14, 0xF68, 0xF88, 0xFFC, 0x1040, 0x10A0, 0x1114, 0x1574, 0x1594,
              0x15D0, 0x1614, 0x1660, 0x167C, 0x16A0, 0x17E0, 0x1EA8, 0x1EBC, 0x1F08, 0x1F34, 0x1F94, 0x200C, 0x2080, 0x220C, 0x2220, 0x223C, 0x2290, 0x22C4,
              0x2390, 0x2834, 0x285C, 0x2884, 0x2AA8, 0x2BA0, 0x2BDC, 0x2D38, 0x2D74, 0x2DB8, 0x2DFC, 0x36B8, 0x3710, 0x373C, 0x37CC, 0x37E4, 0x3AF4, 0x3B98,
              0x3BE8, 0x4058, 0x409C, 0x40D0, 0x414C, 0x4178, 0x4244, 0x4284, 0x42C0, 0x4454),
    'sio2man': (0x8, 0x1C, 0x30, 0x48, 0x78, 0xA4, 0xBC, 0xE8, 0x148, 0x158, 0x16C, 0x180),
}


class Module:
    def __init__(self, path, group):
        self.group = group
        self.tag = ''.join(ch if ch.isalnum() else '_' for ch in Path(path).stem.lower())
        d = Path(path).read_bytes()
        u32 = lambda o: struct.unpack_from('<I', d, o)[0]
        u16 = lambda o: struct.unpack_from('<H', d, o)[0]
        if d[:4] != b'\x7fELF':
            sys.exit(f'{path}: no es un modulo ELF')
        if u16(16) != 0xFF80:
            sys.exit(f'{path}: tipo de modulo 0x{u16(16):X} no soportado')
        iopmod = load = None
        for i in range(u16(44)):
            ph = u32(28) + i * u16(42)
            if u32(ph) == 0x70000080:
                iopmod = u32(ph + 4)
            if u32(ph) == 1 and load is None:
                load = (u32(ph + 4), u32(ph + 16))
        off, size = load
        self.hash = fnv(d[off:off + size])
        self.hardware = set(HARDWARE.get(self.tag, ()))
        self.size = size
        self.entry = u32(iopmod + 4)
        self.text = u32(iopmod + 12)
        image = d[off:off + size]
        self.words = [struct.unpack_from('<I', image, i)[0] for i in range(0, size & ~3, 4)]
        self.reloc = {}
        starts = {self.entry}
        hi = None
        for i in range(u16(48)):
            sh = u32(32) + i * u16(46)
            if u32(sh + 4) != 9:
                continue
            for k in range(u32(sh + 20) // 8):
                at, info = u32(u32(sh + 16) + k * 8), u32(u32(sh + 16) + k * 8 + 4)
                kind = info & 255
                if at + 4 > size:
                    continue
                if at < self.text:
                    self.reloc[at] = kind
                w = self.words[at >> 2]
                if kind == 2:
                    starts.add(w)
                elif kind == 4:
                    starts.add((w & 0x3FFFFFF) << 2)
                elif kind == 5:
                    hi = w
                elif kind == 6 and hi is not None:
                    starts.add((((hi & 0xFFFF) << 16) + sext(w & 0xFFFF)) & 0xFFFFFFFF)
        self.starts = {s for s in starts if s < self.text and not s & 3}
        # tablas de importacion: pares de palabras (salto al enlazar) tras la cabecera 0x41E00000 + siguiente, version, nombre[8]
        self.stubs = set()
        i = 0
        while i < self.text // 4:
            if self.words[i] == 0x41E00000:
                j = i + 5
                while self.words[j] == 0x03E00008 and self.words[j + 1] >> 16 == 0x2400:
                    self.stubs.add(j * 4)
                    j += 2
                i = j
            else:
                i += 1

    def build(self):
        text = self.text
        ops = [decode(w) for w in self.words[:text // 4]]
        heads = set(self.starts) | self.stubs
        for i, op in enumerate(ops):
            at = i * 4
            if op in ENDS:
                heads.add(at + 8)
                if op in ('beq', 'bne', 'blez', 'bgtz', 'regimm'):
                    heads.add(at + 4 + (sext(self.words[i] & 0xFFFF) << 2))
            elif op in OUT:
                heads.add(at + 4)
        work = sorted(h for h in heads if 0 <= h < text)
        heads = set(work)
        self.blocks = {}  # comienzo -> (cantidad, termina en salto)
        while work:
            at = work.pop()
            if at in self.blocks:
                continue
            if at in self.stubs:
                self.blocks[at] = (2, 'stub')
                continue
            n, end = 0, 'fall'
            while True:
                i = at // 4 + n
                if i >= len(ops) or ops[i] in OUT or (n and i * 4 in self.stubs):
                    end = 'fall' if n else 'none'
                    break
                if n and i * 4 in heads:
                    break
                if ops[i] in ENDS:
                    if i + 1 < len(ops) and ops[i + 1] not in OUT and ops[i + 1] not in ENDS:
                        n, end = n + 2, 'jump'
                    elif not n:
                        end = 'none'
                    break
                n += 1
                if n >= MAX_BLOCK:
                    if i * 4 + 4 not in heads:
                        heads.add(i * 4 + 4)
                        work.append(i * 4 + 4)
                    break
            if end != 'none':
                self.blocks[at] = (n, end)
        self.order = sorted(self.blocks)
        self.number = {at: k for k, at in enumerate(self.order)}
        # funciones: de un comienzo conocido al siguiente; un salto a otra funcion es una llamada final
        self.owner, self.func = {}, {}
        current = None
        for at in self.order:
            if at in self.starts or at in self.stubs or current is None:
                current = at
                self.func[current] = []
            self.owner[at] = current
            self.func[current].append(at)
        self.slot = {at: k for blocks in self.func.values() for k, at in enumerate(blocks)}

    # --- texto

    def go(self, here, target):
        """seguir en la direccion del modulo `target`"""
        if target not in self.blocks:
            return f'OUT(B + 0x{target & 0xFFFFFFFF:X}u, kBlock);'
        if self.owner[target] == here:
            return f'goto L_{target:X};'
        return f'[[clang::musttail]] return f_{self.owner[target]:X}(c, budget, {self.slot[target]}u);'

    def imm(self, i):
        if self.reloc.get(i * 4) == 6:
            return f'SL({i})'
        return f'0x{sext(self.words[i] & 0xFFFF) & 0xFFFFFFFF:X}u'

    def plain(self, i, left, pc, npc):
        """una instruccion que no salta; `left` = las del bloque que faltan contando esta"""
        direct = i * 4 in self.hardware
        w, op = self.words[i], decode(self.words[i])
        rs, rt, rd, sa = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31, (w >> 6) & 31
        r = lambda n: f'r[{n}]' if n else '0u'
        give = f'GIVE({left}, {pc}, {npc})'
        if op == 'nop':
            return ''
        two = {'addu': '+', 'subu': '-', 'and': '&', 'or': '|', 'xor': '^'}
        if op in two:
            return f'r[{rd}] = {r(rs)} {two[op]} {r(rt)};'
        if op == 'nor':
            return f'r[{rd}] = ~({r(rs)} | {r(rt)});'
        if op == 'slt':
            return f'r[{rd}] = I({r(rs)}) < I({r(rt)});'
        if op == 'sltu':
            return f'r[{rd}] = {r(rs)} < {r(rt)};'
        if op in ('sll', 'srl'):
            return f'r[{rd}] = {r(rt)} {"<<" if op == "sll" else ">>"} {sa};'
        if op == 'sra':
            return f'r[{rd}] = U(I({r(rt)}) >> {sa});'
        if op in ('sllv', 'srlv'):
            return f'r[{rd}] = {r(rt)} {"<<" if op == "sllv" else ">>"} ({r(rs)} & 31u);'
        if op == 'srav':
            return f'r[{rd}] = U(I({r(rt)}) >> ({r(rs)} & 31u));'
        if op in ('mfhi', 'mflo'):
            return f'r[{rd}] = c.{op[2:]};'
        if op in ('mthi', 'mtlo'):
            return f'c.{op[2:]} = {r(rs)};'
        if op in ('mult', 'multu', 'div', 'divu'):
            return f'{op}_(c, {r(rs)}, {r(rt)});'
        if op == 'lui':
            return f'r[{rt}] = S[{i}] << 16;' if self.reloc.get(i * 4) == 5 else f'r[{rt}] = 0x{(w & 0xFFFF) << 16:X}u;'
        if op in ('andi', 'ori', 'xori'):
            value = f'(S[{i}] & 0xFFFFu)' if self.reloc.get(i * 4) == 6 else f'0x{w & 0xFFFF:X}u'
            return f'r[{rt}] = {r(rs)} {dict(andi="&", ori="|", xori="^")[op]} {value};'
        if op == 'addiu':
            return f'r[{rt}] = {r(rs)} + {self.imm(i)};'
        if op == 'slti':
            return f'r[{rt}] = I({r(rs)}) < I({self.imm(i)});'
        if op == 'sltiu':
            return f'r[{rt}] = {r(rs)} < {self.imm(i)};'
        a = f'{r(rs)} + {self.imm(i)}'
        loads = {'lb': 'std::int8_t', 'lbu': 'std::uint8_t', 'lh': 'std::int16_t', 'lhu': 'std::uint16_t', 'lw': 'std::uint32_t'}
        if op in loads:
            out = f'r[{rt}] = U(std::int32_t(v));' if op in ('lb', 'lh') else f'r[{rt}] = v;'
            if direct:
                return f'HLOAD({loads[op]}, {a}, {left}, {npc}, {give}, {out if rt else "(void)v;"});'
            return f'{{ LOAD({loads[op]}, {a}, {give}); {out if rt else "(void)v;"} }}'
        stores = {'sb': 'std::uint8_t', 'sh': 'std::uint16_t', 'sw': 'std::uint32_t'}
        if op in stores:
            return f'{"HSTORE" if direct else "STORE"}({stores[op]}, {a}, {r(rt)}, {give}{f", {left}, {npc}" if direct else ""});'
        if op in ('lwl', 'lwr'):
            return f'{{ const std::uint32_t a = {a}; LOAD(std::uint32_t, a & ~3u, {give}); {f"r[{rt}] = {op}_(a, v, r[{rt}]);" if rt else "(void)v;"} }}'
        if op in ('swl', 'swr'):
            return f'{{ const std::uint32_t a = {a}; LOAD(std::uint32_t, a & ~3u, {give}); STORE(std::uint32_t, a & ~3u, {op}_(a, v, {r(rt)}), {give}); }}'
        raise ValueError(op)

    def block(self, here, at):
        n, end = self.blocks[at]
        k = self.number[at]
        lines = [f'L_{at:X}:']
        if end == 'stub':
            i = at // 4
            lines.append(f'    if ((S[{i}] >> 26) == kHleOpcode) SYSTEM({k}, S[{i}], 0x{at:X}u);')
            lines.append(f'    if ((S[{i}] >> 26) != 2u || S[{i + 1}]) OUT(B + 0x{at:X}u, kStep);')
            lines.append(f'    HEAD({k}, 2, 0x{at:X}u);')
            lines.append(f'    JUMP((S[{i}] & 0x3FFFFFFu) << 2);')
            return lines
        lines.append(f'    HEAD({k}, {n}, 0x{at:X}u);')
        lines.append(f'    #define OWN(q, size) OWN_(q, size, 0x{at:X}u, {n * 4}u)')
        first = at // 4
        body = n - 2 if end == 'jump' else n
        for j in range(body):
            i = first + j
            text = self.plain(i, n - j, f'B + 0x{i * 4:X}u', f'B + 0x{i * 4 + 4:X}u')
            if text:
                lines.append('    ' + text)
        if end == 'jump':
            i = first + body
            w, op = self.words[i], decode(self.words[i])
            rs, rt, rd = (w >> 21) & 31, (w >> 16) & 31, (w >> 11) & 31
            r = lambda q: f'r[{q}]' if q else '0u'
            near = i * 4 + 4 + (sext(w & 0xFFFF) << 2)
            link = f'B + 0x{i * 4 + 8:X}u'
            slot = lambda npc: ('        ' + self.plain(i + 1, 1, f'B + 0x{i * 4 + 4:X}u', npc)).rstrip()
            lines.append('    {')
            if op in ('jr', 'jalr'):
                lines.append(f'        const std::uint32_t t = {r(rs)};')
                if op == 'jalr' and rd:
                    lines.append(f'        r[{rd}] = {link};')
                lines += [slot('t'), '        JUMP(t);']
            elif op in ('j', 'jal'):
                target = (w & 0x3FFFFFF) << 2
                if self.reloc.get(i * 4) != 4:
                    raise SystemExit(f'{self.tag}: salto sin reubicar en 0x{i * 4:X}')
                if op == 'jal':
                    lines.append(f'        r[31] = {link};')
                lines += [slot(f'B + 0x{target:X}u'), '        ' + self.go(here, target)]
            else:
                if op == 'regimm':
                    cond = f'I({r(rs)}) {">=" if rt & 1 else "<"} 0'
                else:
                    cond = {'beq': f'{r(rs)} == {r(rt)}', 'bne': f'{r(rs)} != {r(rt)}', 'blez': f'I({r(rs)}) <= 0',
                            'bgtz': f'I({r(rs)}) > 0'}[op]
                if op == 'beq' and rs == rt:
                    cond = 'true'
                lines.append(f'        const bool taken = {cond};')
                if op == 'regimm' and (rt & 0x1E) == 0x10:
                    lines.append(f'        r[31] = {link};')
                lines.append(slot(f'taken ? B + 0x{near & 0xFFFFFFFF:X}u : B + 0x{i * 4 + 8:X}u'))
                lines.append(f'        if (taken) {{ {self.go(here, near)} }}')
                lines.append(f'        {self.go(here, i * 4 + 8)}')
            lines.append('    }')
        else:
            lines.append(f'    {self.go(here, at + n * 4)}')
        lines.append('    #undef OWN')
        return lines

    def emit(self):
        self.build()
        out = [f'// {self.tag}: {len(self.func)} funciones, {len(self.order)} bloques', f'namespace {self.tag} {{', 'namespace {',
               f'std::uint32_t B, S[{len(self.words)}];', f'std::uint64_t E[{len(self.order)}];',
               f'extern const Block kBlocks[{len(self.order)}];', '']
        out += [f'void f_{f:X}(Cpu &__restrict c, Budget budget, std::uint32_t k);' for f in sorted(self.func)]
        out.append('')
        for f in sorted(self.func):
            blocks = self.func[f]
            out.append(f'void f_{f:X}(Cpu &__restrict c, Budget budget, std::uint32_t k) {{')
            out.append('    std::uint32_t *const r = c.r;')
            if len(blocks) > 1:
                out.append('    switch (k) {')
                out += [f'    case {j}: goto L_{at:X};' for j, at in enumerate(blocks)]
                out.append('    default: __builtin_unreachable();')
                out.append('    }')
            else:
                out.append('    (void)k;')
            for at in blocks:
                out += self.block(f, at)
            out.append('}')
        out.append(f'const Block kBlocks[{len(self.order)}] = {{')
        out += [f'    {{0x{at:X}u, {self.blocks[at][0]}u, {self.slot[at]}u, f_{self.owner[at]:X}}},' for at in self.order]
        out.append('};')
        out += ['}', f'const Module kModule{{"{self.group}", "{self.tag}", 0x{self.hash:016X}ull, 0x{self.size:X}u, {len(self.order)}u, '
                f'kBlocks, &B, S, E}};', '}', '']
        return out


HEADER = r'''// Generado por tools/run/iop_native.py a partir de los modulos del juego de esta PC: no se versiona ni se publica.
#include "native.hpp"

#include <cstring>

#pragma clang diagnostic ignored "-Wunused-label"
#pragma clang diagnostic ignored "-Wunused-variable"
#pragma clang diagnostic ignored "-Wunused-function"
#pragma clang diagnostic ignored "-Wunused-value"

namespace ps2::iop::native {
namespace {
inline std::int32_t I(std::uint32_t v) { return static_cast<std::int32_t>(v); }
inline std::uint32_t U(std::int32_t v) { return static_cast<std::uint32_t>(v); }
inline void mult_(Cpu &c, std::uint32_t a, std::uint32_t b) {
    const auto v = static_cast<std::uint64_t>(std::int64_t{I(a)} * I(b));
    c.lo = static_cast<std::uint32_t>(v), c.hi = static_cast<std::uint32_t>(v >> 32);
}
inline void multu_(Cpu &c, std::uint32_t a, std::uint32_t b) {
    const auto v = std::uint64_t{a} * b;
    c.lo = static_cast<std::uint32_t>(v), c.hi = static_cast<std::uint32_t>(v >> 32);
}
inline void div_(Cpu &c, std::uint32_t a, std::uint32_t b) {
    if (!b) c.lo = I(a) < 0 ? 1u : 0xFFFFFFFFu, c.hi = a;
    else if (a == 0x80000000u && b == 0xFFFFFFFFu) c.lo = a, c.hi = 0;
    else c.lo = U(I(a) / I(b)), c.hi = U(I(a) % I(b));
}
inline void divu_(Cpu &c, std::uint32_t a, std::uint32_t b) {
    if (!b) c.lo = 0xFFFFFFFFu, c.hi = a;
    else c.lo = a / b, c.hi = a % b;
}
inline std::uint32_t lwl_(std::uint32_t a, std::uint32_t mem, std::uint32_t rt) {
    const std::uint32_t s = (3u - (a & 3u)) * 8u;
    return (mem << s) | (s ? rt & ((1u << s) - 1u) : 0u);
}
inline std::uint32_t lwr_(std::uint32_t a, std::uint32_t mem, std::uint32_t rt) {
    const std::uint32_t s = (a & 3u) * 8u;
    return (mem >> s) | (s ? rt & ~(0xFFFFFFFFu >> s) : 0u);
}
inline std::uint32_t swl_(std::uint32_t a, std::uint32_t mem, std::uint32_t rt) {
    const std::uint32_t s = (3u - (a & 3u)) * 8u;
    return (rt >> s) | (s ? mem & ~(0xFFFFFFFFu >> s) : 0u);
}
inline std::uint32_t swr_(std::uint32_t a, std::uint32_t mem, std::uint32_t rt) {
    const std::uint32_t s = (a & 3u) * 8u;
    return (rt << s) | (s ? mem & ((1u << s) - 1u) : 0u);
}
}

#define SL(i) (static_cast<std::uint32_t>(static_cast<std::int32_t>(static_cast<std::int16_t>(S[i]))))
// salir al interprete en `at`: kStep = ejecuta una instruccion; kBlock = busca el bloque que sigue
#define OUT(at, how) do { const std::uint32_t o_ = (at); leave(c, o_, o_ + 4u, budget, how); return; } while (0)
// la instruccion toca hardware o su propio bloque: la ejecuta el interprete, con los ciclos que aun no se usaron
#define GIVE(left, pc, npc) do { leave(c, pc, npc, budget + (left), kStep); return; } while (0)
#define HEAD(k, n, at) \
    do { \
        if (budget < (n)) [[unlikely]] OUT(B + (at), kStep); \
        if (E[k] != g_epoch) [[unlikely]] { \
            if (!check(B, S, E, kBlocks[k], k)) OUT(B + (at), kBlock); \
        } \
        budget -= (n); \
    } while (0)
#define JUMP(to) \
    do { \
        const std::uint32_t j_ = (to); \
        if (j_ < kRamSize && !(j_ & 3u)) [[likely]] { \
            if (const std::uint32_t s_ = g_at[j_ >> 2]) [[likely]] { \
                const Target &g_ = g_targets[s_]; \
                [[clang::musttail]] return g_.run(c, budget, g_.k); \
            } \
        } \
        OUT(j_, kBlock); \
    } while (0)
#define OWN_(q, size, at, bytes) ((q) - (B + (at)) + ((size) - 1u) < (bytes) + ((size) - 1u))
#define LOAD(type, where, give) \
    const std::uint32_t p_ = phys(where); \
    if (p_ >= 0x00800000u) [[unlikely]] give; \
    type v; \
    std::memcpy(&v, g_ram + (p_ & (kRamSize - 1)), sizeof v)
#define STORE(type, where, value, give) \
    do { \
        const std::uint32_t ps_ = phys(where), q_ = ps_ & (kRamSize - 1); \
        if (ps_ >= 0x00800000u) [[unlikely]] give; \
        const bool code_ = code_line(q_) || code_line((q_ + sizeof(type) - 1) & (kRamSize - 1)); \
        if (code_ && OWN(q_, std::uint32_t{sizeof(type)})) [[unlikely]] give; \
        const type v_ = static_cast<type>(value); \
        std::memcpy(g_ram + q_, &v_, sizeof v_); \
        if (code_) [[unlikely]] ++g_epoch; \
    } while (0)
// Una funcion de las bibliotecas del sistema, que son C++: lo mismo que hace el interprete (op_hle), un ciclo, y se sigue en r31
#define SYSTEM(k, word, at) \
    do { \
        if (budget < 1 || !g_direct) [[unlikely]] OUT(B + (at), kStep); \
        if (E[k] != g_epoch && !check(B, S, E, kBlocks[k], k)) [[unlikely]] OUT(B + (at), kBlock); \
        budget -= 1; \
        system_call(c, (word) & 0x03FFFFFFu); \
        if (g_after != kGoOn) [[unlikely]] { leave(c, c.pc, c.npc, budget, g_after); return; } \
        JUMP(c.pc); \
    } while (0)
// Los lugares de HARDWARE (mas abajo): ahi el juego siempre toca un registro, y se lo toca desde aca (native.hpp, hardware_load)
#define HARDWARE_DONE(left) if (g_after != kGoOn) [[unlikely]] { leave(c, c.pc, c.npc, budget + (left) - 1, g_after); return; }
#define HLOAD(type, where, left, npc, give, out) \
    do { \
        const std::uint32_t a_ = (where), p_ = phys(a_); \
        if (p_ < 0x00800000u) [[unlikely]] { \
            type v; \
            std::memcpy(&v, g_ram + (p_ & (kRamSize - 1)), sizeof v); \
            out \
            break; \
        } \
        if (!g_direct) [[unlikely]] give; \
        const type v = static_cast<type>(hardware_load(c, a_, sizeof(type), npc)); \
        out \
        HARDWARE_DONE(left) \
    } while (0)
#define HSTORE(type, where, value, give, left, npc) \
    do { \
        const std::uint32_t a_ = (where); \
        if (phys(a_) < 0x00800000u || !g_direct) [[unlikely]] { STORE(type, a_, value, give); break; } \
        hardware_store(c, a_, static_cast<type>(value), sizeof(type), npc); \
        HARDWARE_DONE(left) \
    } while (0)
'''



def main():
    if len(sys.argv) < 3:
        sys.exit(__doc__)
    modules = []
    for item in sys.argv[2:]:
        group, _, paths = item.partition('=')
        modules += [Module(p, group) for p in paths.split(',')]
    out = [HEADER]
    for m in modules:
        out += m.emit()
    out += ['const Module *const kModules[] = {' + ', '.join(f'&{m.tag}::kModule' for m in modules) + '};',
            f'const std::uint32_t kModuleCount = {len(modules)};', '}', '']
    text = '\n'.join(out)
    target = Path(sys.argv[1])
    if not target.exists() or target.read_text(encoding='utf-8') != text:
        target.write_text(text, encoding='utf-8', newline='\n')
    for m in modules:
        n = sum(b[0] for b in m.blocks.values())
        print(f'{m.group} {m.tag}: {len(m.func)} funciones, {len(m.order)} bloques, {n} instrucciones de {m.text // 4} palabras, {len(m.stubs)} importadas')


if __name__ == '__main__':
    main()
