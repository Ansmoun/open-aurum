#!/usr/bin/env python3
# u472: isPlayingBGM confirma el modelo (contract_jni §43)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
lit6 = u32(((0x1C4E2 + 4) & ~3) + (u16(0x1C4E2) & 0xFF) * 4)
check((0x1C4E8 + lit6) & 0xFFFFFFFF == 0x1062D8, "struct != 0x1062D8")
lit5 = u32(((0x1C4EC + 4) & ~3) + (u16(0x1C4EC) & 0xFF) * 4)
check((0x1C4F6 + lit5) & 0xFFFFFFFF == 0x791EC, "env2 != 0x791EC")
litn = u32(((0x1C506 + 4) & ~3) + (u16(0x1C506) & 0xFF) * 4)
check((0x1C512 + litn) & 0xFFFFFFFF == 0x74896, "nombre != isPlayingBGM")
lits = u32(((0x1C508 + 4) & ~3) + (u16(0x1C508) & 0xFF) * 4)
check((0x1C516 + lits) & 0xFFFFFFFF == 0x748A3, "firma != ()Z")
litm = u32(((0x1C51E + 4) & ~3) + (u16(0x1C51E) & 0xFF) * 4)
check((0x1C526 + litm) & 0xFFFFFFFF == 0x791F0, "mid slot != 0x791F0")
check(u16(0x1C50C) == 0x21E2, f"movs r1,#0xE2: {u16(0x1C50C):#x}")
check(u16(0x1C52E) == 0x23EA, f"movs r3,#0xEA: {u16(0x1C52E):#x}")
print(f"u472: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
