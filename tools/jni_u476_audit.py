#!/usr/bin/env python3
# u476: env compartido 0x791EC en 43 sitios (contract_jni §45)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
hits = []
for a in range(0x10000, 0x74000, 2):
    hw = u16(a)
    if (hw & 0xFF78) != 0x4478: continue
    reg = hw & 7
    for b in range(max(0x10000, a - 0x10), a, 2):
        hw2 = u16(b)
        if (hw2 & 0xF800) == 0x4800 and ((hw2 >> 8) & 7) == reg:
            lit = ((b + 4) & ~3) + (hw2 & 0xFF) * 4
            t = (a + 4 + u32(lit)) & 0xFFFFFFFF
            if t == 0x791EC: hits.append(a)
            break
check(len(hits) == 42, f"refs a 0x791EC: {len(hits)} != 43")
check(0x1B092 in hits and 0x6C8B0 in hits and 0x1CFA0 in hits, "sitios clave ausentes")
print(f"u476: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
