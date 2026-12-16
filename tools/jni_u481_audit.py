#!/usr/bin/env python3
# u481: sin movw/movt para 0x791EC (contract_jni §47bis)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
hits = 0
try:
    for a in range(0x10000, 0x77A9A, 2):
        if u16(a) == 0xF649 and ((u16(a + 2) >> 8) & 0xF) == 1 and (u16(a + 2) & 0xFF) == 0xEC:
            hits += 1
except ValueError:
    pass
check(hits == 0, f"movw 0x91EC inesperado: {hits}")
print(f"u481: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
