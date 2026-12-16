#!/usr/bin/env python3
# u480: sin init de 0x791EC en 0x74000-0x77A9C (contract_jni §47)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
hits = 0
try:
    for a in range(0x74000, 0x77A9C, 2):
        hw = u16(a)
        if (hw & 0xFF78) != 0x4478: continue
        reg = hw & 7
        for b in range(max(0x74000, a - 0x10), a, 2):
            hw2 = u16(b)
            if (hw2 & 0xF800) == 0x4800 and ((hw2 >> 8) & 7) == reg:
                lit = ((b + 4) & ~3) + (hw2 & 0xFF) * 4
                t = (a + 4 + u32(lit)) & 0xFFFFFFFF
                if t in (0x791EC, 0x791F0, 0x1062D8): hits += 1
                break
except ValueError:
    pass
check(hits == 0, f"hits inesperados en cola del binario: {hits}")
print(f"u480: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
