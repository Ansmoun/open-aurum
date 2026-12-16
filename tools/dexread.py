#!/usr/bin/env python3
"""Lector DEX mínimo (u426 / A4): sustituto de jadx en el sandbox.

Suficiente para: inventario de clases, strings, field/method ids,
class_data con code offsets y desensamblado Dalvik básico.
Uso:
  python3 tools/dexread.py clases [filtro]   # lista de clases
  python3 tools/dexread.py str <texto>       # strings que contienen texto
  python3 tools/dexread.py metodos <clase>   # métodos con code offsets
"""
import struct
import sys

DEX = "extracted/classes.dex"
D = open(DEX, "rb").read()


def u32(o):
    return struct.unpack_from("<I", D, o)[0]


def u16(o):
    return struct.unpack_from("<H", D, o)[0]


def uleb(o):
    r, s = 0, 0
    while True:
        b = D[o]
        o += 1
        r |= (b & 0x7F) << s
        if not b & 0x80:
            return r, o
        s += 7


N_STR = u32(0x38)
O_STR = u32(0x3C)
O_TYPE = u32(0x44)
O_PROTO = u32(0x4C)
N_FIELD = u32(0x50)
O_FIELD = u32(0x54)
N_METH = u32(0x58)
O_METH = u32(0x5C)
O_CLASS = u32(0x64)


def get_str(i):
    off = u32(O_STR + 4 * i)
    n, o = uleb(off)
    return D[o:o + n].decode("utf-8", "replace")


def get_type(i):
    return get_str(u32(O_TYPE + 4 * i))


def get_field(i):
    o = O_FIELD + 8 * i
    return get_type(u16(o)), get_str(u32(o + 4)), get_type(u16(o + 2))


def get_meth(i):
    o = O_METH + 8 * i
    proto = u16(o + 2)
    shorty = get_str(u32(O_PROTO + 12 * proto))
    return get_type(u16(o)), get_str(u32(o + 4)), shorty


def class_data(cls):
    """[(method_idx, name, shorty, acc, code_off, kind)] con idx absolutos."""
    o = u32(O_CLASS + 32 * [c for c in ()] and 0)  # placeholder no usado


CLASSES = {}
for _i in range(u32(0x60)):
    _o = O_CLASS + 32 * _i
    CLASSES[get_type(u32(_o))] = u32(_o + 24)


def class_methods(cls):
    """[(idx, name, shorty, acc, code_off, kind)] o [] si no hay datos."""
    cd = CLASSES.get(cls)
    if not cd:
        return []
    o = cd
    sf, o = uleb(o)
    inf, o = uleb(o)
    dm, o = uleb(o)
    vm, o = uleb(o)
    for _ in range(sf + inf):
        _, o = uleb(o)
        _, o = uleb(o)
    out = []
    for cnt, kind in ((dm, "direct"), (vm, "virtual")):
        prev = 0
        for _ in range(cnt):
            d, o = uleb(o)
            a, o = uleb(o)
            co, o = uleb(o)
            prev += d
            mi = get_meth(prev)
            out.append((prev, mi[1], mi[2], a, co, kind))
    return out


def code_of(code_off):
    """(registers, insns_bytes) del code_item."""
    regs = u16(code_off)
    size = u32(code_off + 12)
    return regs, D[code_off + 16:code_off + 16 + size * 2]


def insns_size(code_off):
    return u32(code_off + 12)


if __name__ == "__main__":
    cmd = sys.argv[1]
    if cmd == "clases":
        f = sys.argv[2] if len(sys.argv) > 2 else ""
        for c in sorted(CLASSES):
            if f in c:
                print(c)
    elif cmd == "str":
        t = sys.argv[2].lower()
        for i in range(N_STR):
            s = get_str(i)
            if t in s.lower():
                print(i, repr(s))
    elif cmd == "metodos":
        for idx, nm, shorty, a, co, kind in class_methods(sys.argv[2]):
            print(f"{kind:8s} {nm:30s} {shorty:20s} acc={a:#x} code={co:#x}")
