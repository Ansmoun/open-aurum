#!/usr/bin/env python3
# u479: 0x791EC solo lecturas (contract_jni §45bis)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
strs = 0; ldrs = 0
for a in range(0x10000, 0x74000, 2):
    hw = u16(a)
    if (hw & 0xFF78) != 0x4478: continue
    reg = hw & 7
    for b in range(max(0x10000, a - 0x10), a, 2):
        hw2 = u16(b)
        if (hw2 & 0xF800) == 0x4800 and ((hw2 >> 8) & 7) == reg:
            lit = ((b + 4) & ~3) + (hw2 & 0xFF) * 4
            t = (a + 4 + u32(lit)) & 0xFFFFFFFF
            if t == 0x791EC:
                found = False
                for k in range(2, 18, 2):
                    v = u16(a + k)
                    if (v & 0xF800) in (0x6000, 0x6800) and ((v >> 3) & 7) == reg:
                        if (v & 0xF800) == 0x6000: strs += 1
                        else: ldrs += 1
                        found = True
                        break
                if not found: strs += 1
            break
check(strs == 0, f"escrituras inesperadas a 0x791EC: {strs}")
check(ldrs == 42, f"lecturas: {ldrs} != 42")
print(f"u479: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
