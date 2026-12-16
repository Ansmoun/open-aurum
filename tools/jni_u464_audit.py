#!/usr/bin/env python3
# u464: refs de save0/save1/save2/option (contract_jni §39)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
def refs_de(target):
    out = []
    for a in range(0x10000, 0x74000, 2):
        hw = u16(a)
        if (hw & 0xFF78) != 0x4478: continue
        reg = hw & 7
        for b in range(max(0x10000, a - 0x10), a, 2):
            hw2 = u16(b)
            if (hw2 & 0xF800) == 0x4800 and ((hw2 >> 8) & 7) == reg:
                lit = ((b + 4) & ~3) + (hw2 & 0xFF) * 4
                t = (a + 4 + u32(lit)) & 0xFFFFFFFF
                if t == target: out.append((b, a))
                break
    return out
r = refs_de(0x74DFB)
check((0x1DC30, 0x1DC32) in r, "save0 sin ref 0x1DC32")
check(len(r) == 1, f"save0 refs inesperadas: {[(hex(x),hex(y)) for x,y in r]}")
check(refs_de(0x74E01) == [], "save1 tiene refs inesperadas")
check(refs_de(0x74E07) == [], "save2 tiene refs inesperadas")
check(refs_de(0x74E17) == [], "option tiene refs inesperadas")
print(f"u464: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
