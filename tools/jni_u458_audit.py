#!/usr/bin/env python3
# u458: refs a claves y etiquetas de red (contract_jni §34)
# checks: escáner patrón §29 (ldr-lit + add rd,pc, reg = hw & 7)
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
r4 = refs_de(0x74D79)
check((0x1D7A6, 0x1D7AC) in r4, "KEY_STR_4 sin ref 0x1D7AC")
check((0x296EE, 0x296F6) in r4, "KEY_STR_4 sin ref 0x296F6")
check(len(r4) == 2, f"KEY_STR_4 refs inesperadas: {[(hex(x),hex(y)) for x,y in r4]}")
check(refs_de(0x74E33) == [], "KEY_STR_68 tiene refs inesperadas")
r5 = refs_de(0x74E59)
check((0x1E784, 0x1E78A) in r5, "UPLOAD sin ref 0x1E78A")
r6 = refs_de(0x74F66)
check((0x1EA88, 0x1EA90) in r6, "DOWN sin ref 0x1EA90")
print(f"u458: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
