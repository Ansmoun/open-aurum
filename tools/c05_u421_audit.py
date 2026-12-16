#!/usr/bin/env python3
"""u421 / c05 §100.3: oráculo del censo case_uqi.
Verifica byte a byte contra el .so: helper 0x6E990, tablas 0x4A8F8 y
0x228A0, targets computados y 14 insn clave; y re-verifica las otras
tablas case_uqi/uhi citadas en el doc (regla target = lr + 2*entrada)."""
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

# 1) helper __gnu_thumb1_case_uqi 0x6E990 (10 halfwords, 20 B)
helper = [u16(0x6E990 + 2*i) for i in range(10)]
check("helper case_uqi", helper,
      [0xB402, 0x4671, 0x0849, 0x0049, 0x5C09, 0x0049, 0x448E, 0xBC02, 0x4770, 0x46C0])

# 2) tablas crudas
check("tabla setGameStatusGamePlaying @0x4A8F8", list(read(0x4A8F8, 13)),
      [0x1d, 0x09, 0x70, 0x07, 0x07, 0x40, 0x07, 0x07, 0x07, 0x07, 0x3a, 0x4a, 0x62])
check("tabla setLoadType @0x228A0", list(read(0x228A0, 4)), [0x02, 0x06, 0x1a, 0x36])

# 3) targets computados (lr + 2*byte)
gs = 0x4A8F8
exp_gs = {0: 0x4A932, 1: 0x4A90A, 2: 0x4A9D8, 5: 0x4A978, 10: 0x4A96C, 11: 0x4A98C, 12: 0x4A9BC}
for c, t in exp_gs.items():
    check(f"target case {c} setGameStatusGamePlaying", gs + 2*read(gs, 13)[c], t)
for c, t in {0: 0x228A4, 1: 0x228AC, 2: 0x228D4, 3: 0x2290C}.items():
    check(f"target case {c} setLoadType", 0x228A0 + 2*read(0x228A0, 4)[c], t)

# 4) insn clave byte a byte: (addr, halfword esperado, etiqueta)
KEY = [
    (0x4A8C4, 0xB5F8, "push {r3-r7,lr}"),
    (0x4A8E0, 0x2501, "movs r5,#1"),
    (0x4A8EE, 0x2D0C, "cmp r5,#0xC"),
    (0x4A8F0, 0xD809, "bhi 0x4A906"),
    (0x4A906, 0x700D, "strb r5,[r1]"),
    (0x4A908, 0xE034, "b 0x4A974"),
    (0x4A90E, 0x2001, "movs r0,#1"),
    (0x4A910, 0x7008, "strb r0,[r1]"),
    (0x4A936, 0x2000, "movs r0,#0"),
    (0x4A93C, 0x2208, "movs r2,#8"),
    (0x4A96C, 0x200A, "movs r0,#0xA"),
    (0x4A96E, 0x2E03, "cmp r6,#3"),
    (0x4A970, 0xD0B6, "beq 0x4A8E0"),
    (0x4A972, 0x7008, "strb r0,[r1]"),
    (0x4A97C, 0x2005, "movs r0,#5"),
    (0x4A982, 0x221E, "movs r2,#0x1E"),
    (0x4A990, 0x200B, "movs r0,#0xB"),
    (0x4A9C0, 0x200C, "movs r0,#0xC"),
    (0x4A9D8, 0x2002, "movs r0,#2"),
    (0x228A6, 0x2208, "movs r2,#8 (setLoadType c0)"),
    (0x228AE, 0x2501, "movs r5,#1 (setLoadType c1)"),
    (0x2290E, 0x2206, "movs r2,#6 (setLoadType c3)"),
]
for a, hw, name in KEY:
    check(name, u16(a), hw)

# 5) otras tablas del doc: targets = lr + 2*entrada deben caer donde el doc dice
# paintGame2 @0x22EDE [26 02 05 08] -> 0x22F2A/0x22EE2/0x22EE8/0x22EEE
t = read(0x22EDE, 4)
check("paintGame2 c0", 0x22EDE + 2*t[0], 0x22F2A)
check("paintGame2 c1", 0x22EDE + 2*t[1], 0x22EE2)
check("paintGame2 c2", 0x22EDE + 2*t[2], 0x22EE8)
check("paintGame2 c3", 0x22EDE + 2*t[3], 0x22EEE)
# u283 @0x60888 [05 29 29 0b 29 11 17 1d 23]
t = read(0x60888, 9)
for i, want in [(0, 0x60892), (1, 0x608DA), (2, 0x608DA), (3, 0x6089E),
                (4, 0x608DA), (5, 0x608AA), (6, 0x608B6), (7, 0x608C2), (8, 0x608CE)]:
    check(f"u283 style {i}", 0x60888 + 2*t[i], want)
# strip @0x5f8fe [07 23 20 03 23 0b] (idx = slot-1)
t = read(0x5F8FE, 6)
for i, want in [(0, 0x5F90C), (1, 0x5F944), (2, 0x5F93E), (3, 0x5F904),
                (4, 0x5F944), (5, 0x5F914)]:
    check(f"strip case {i}", 0x5F8FE + 2*t[i], want)
# setLoadType >3: bhi @0x2289A, imm8=0x3B positivo -> target = 0x2289E + 0x3B*2
check("setLoadType bhi", u16(0x2289A), 0xD83B)  # bhi 0x22914
check("bhi dest", 0x2289A + 4 + 0x3B * 2, 0x22914)

# case_uhi §96 (comprobación de regla): helper 0x6E9A4: target = lr + 2*halfword
# tabla @0x29ED6 (lr del bl @0x29ED2); halfwords del doc: locale 1 -> 0x29F04
check("case_uhi tabla[0]", u32(0x29ED6) & 0xFFFF, 0x0017)  # doc: 0017
check("case_uhi target loc1", 0x29ED6 + 2 * 0x0017, 0x29F04)

if fails:
    print("DIVERGENCIAS:")
    for x in fails:
        print(" -", x)
    raise SystemExit(1)
print("u421 audit: TODO CONFORME (helper, 2 tablas, targets, 22 insn, 5 tablas del doc)")
