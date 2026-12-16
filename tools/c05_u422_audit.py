#!/usr/bin/env python3
"""u422 / c05 §101.4: oráculo de checkEvent 0x24891.
Byte a byte contra el .so: tabla uhi de tipos (32 h), 4 tablas uqi de
operadores, targets, y 12 insn clave."""
from elftools.elf.elffile import ELFFile

SO = "extracted/lib/armeabi/libGameNDKLIB.so"
f = open(SO, "rb")
elf = ELFFile(f)
segs = [(s["p_vaddr"], s["p_filesz"], s.data()) for s in elf.iter_segments() if s["p_type"] == "PT_LOAD"]

def read(a, n):
    for b, sz, d in segs:
        if b <= a < b + sz:
            o = a - b
            return d[o:o+n].ljust(n, b"\x00")
    raise ValueError(hex(a))

def u16(a): return int.from_bytes(read(a, 2), "little")
def u32(a): return int.from_bytes(read(a, 4), "little")

fails = []
def check(name, got, want):
    if got != want:
        fails.append(f"{name}: got {got} want {want}")

# tabla uhi de tipos @0x248D8 (32 halfwords)
UHI = [0x0043, 0x0020, 0x0215, 0x006c, 0x0215, 0x014e, 0x0215, 0x0215,
       0x0215, 0x0215, 0x0215, 0x0215, 0x0215, 0x0215, 0x0084, 0x01a5,
       0x0215, 0x0215, 0x0215, 0x01ce, 0x0215, 0x0215, 0x01fa, 0x00a4,
       0x00b2, 0x0215, 0x0215, 0x0215, 0x0215, 0x0215, 0x0215, 0x01e4]
tbl = [u16(0x248D8 + 2*i) for i in range(32)]
check("tabla uhi tipos", tbl, UHI)
for i, want in [(0, 0x2495E), (1, 0x24918), (3, 0x249B0), (5, 0x24B74),
                (14, 0x249E0), (15, 0x24C22), (19, 0x24C74), (22, 0x24CCC),
                (23, 0x24A20), (24, 0x24A3C), (31, 0x24CA0), (2, 0x24D02)]:
    check(f"target tipo {i+3:#x}", 0x248D8 + 2*tbl[i], want)

# tablas uqi de operadores
check("uqi @0x24940", list(read(0x24940, 6)), [0x03, 0x05, 0x0d, 0x0b, 0x09, 0x07])
check("uqi @0x2497A", list(read(0x2497A, 6)), [0x03, 0x07, 0x17, 0x13, 0x0f, 0x0b])
check("uqi @0x24B90", list(read(0x24B90, 12)),
      [0x06, 0xB9, 0xB9, 0xB9, 0x13, 0xB9, 0xB9, 0xB9, 0xB9, 0xB9, 0x28, 0x36])
check("uqi @0x24BB2", list(read(0x24BB2, 4)), [0x52, 0x4f, 0x58, 0x55])
check("uqi @0x24C4A", list(read(0x24C4A, 6)), [0x0f, 0x12, 0x0c, 0x09, 0x06, 0x03])

# targets de operadores (lr + 2*b)
for lr, idx, want in [(0x24940, 0, 0x24946), (0x24940, 5, 0x2494E),
                      (0x2497A, 0, 0x24980), (0x2497A, 5, 0x24990),
                      (0x24B90, 0, 0x24B9C), (0x24B90, 4, 0x24BB6),
                      (0x24B90, 10, 0x24BE0), (0x24B90, 11, 0x24BFC),
                      (0x24B90, 1, 0x24D02), (0x24BB2, 0, 0x24C56),
                      (0x24BB2, 3, 0x24C5C), (0x24C4A, 0, 0x24C68),
                      (0x24C4A, 5, 0x24C50)]:
    check(f"op target lr={lr:#x} idx={idx}", lr + 2*read(lr, 16)[idx], want)

# insn clave
KEY = [
    (0x24890, 0xB5F0, "push {r4-r7,lr}"),
    (0x248A0, 0x0209, "lsls r1,r1,#8"),
    (0x248BC, 0x220C, "movs r2,#0xC"),
    (0x248BE, 0x5E99, "ldrsh r1,[r3,r2]"),
    (0x248C6, 0x3B0E, "subs r3,#0xE"),
    (0x248CC, 0x3803, "subs r0,#3"),
    (0x248CE, 0x281F, "cmp r0,#0x1F"),
    (0x2492C, 0x2805, "cmp r0,#5"),
    (0x24C50, 0x4293, "cmp r3,r2"),
    (0x24C52, 0xDB56, "blt 0x24D02"),
    (0x24D02, 0x9A02, "ldr r2,[sp,#8]"),
    (0x24D1C, 0x2701, "movs r7,#1"),
    (0x24D20, 0x2700, "movs r7,#0"),
    (0x24D26, 0xBDF0, "pop {r4-r7,pc}"),
]
for a, hw, name in KEY:
    check(name, u16(a), hw)

# GOTs citadas
R4 = 0x79EB4
for lit, slot, ptr in [(0x24B48, 0x79494, 0x106A36), (0x24B4C, 0x79498, 0x110C6E),
                       (0x24B50, 0x7949C, 0x110DAE), (0x24B54, 0x794A0, 0x10FFF0),
                       (0x24B5C, 0x792F8, 0x123B48), (0x24B60, 0x792E4, 0x123B49),
                       (0x24B64, 0x794A8, 0x122E06), (0x24B68, 0x794AC, 0x122E07),
                       (0x24B6C, 0x79310, 0x120644), (0x24B70, 0x794B0, 0x120645),
                       (0x24D28, 0x79380, 0x110AEC), (0x24D2C, 0x79318, 0x11181C),
                       (0x24D30, 0x794B4, 0x11BBC4), (0x24D34, 0x794B8, 0x110C50),
                       (0x24D38, 0x794BC, 0x1164FC), (0x24D3C, 0x794C0, 0x10E9A5)]:
    w = u32(lit)
    off = w - 0x100000000 if w >= 0x80000000 else w
    check(f"GOT lit@{lit:#x}", (R4 + off) & 0xFFFFFFFF, slot)
    check(f"ptr *{slot:#x}", u32(slot), ptr)

if fails:
    print("DIVERGENCIAS:")
    for x in fails:
        print(" -", x)
    raise SystemExit(1)
print("u422 audit: TODO CONFORME (uhi 32h, 5 tablas uqi, targets, 14 insn, 16 GOTs)")
