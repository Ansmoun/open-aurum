#!/usr/bin/env python3
# u468: slot mid compartido 0x791F0 y doble env (contract_jni §41)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
lit4 = u32(((0x1C0BE + 4) & ~3) + (u16(0x1C0BE) & 0xFF) * 4)
check((0x1C0C8 + lit4) & 0xFFFFFFFF == 0x1062D8, "saveData struct != 0x1062D8")
lit5 = u32(((0x1C0D2 + 4) & ~3) + (u16(0x1C0D2) & 0xFF) * 4)
check((0x1C0DC + lit5) & 0xFFFFFFFF == 0x791EC, "saveData env2 != 0x791EC")
lit7 = u32(((0x1C100 + 4) & ~3) + (u16(0x1C100) & 0xFF) * 4)
check((0x1C108 + lit7) & 0xFFFFFFFF == 0x791F0, "saveData mid slot != 0x791F0")
check(u16(0x1C108) == 0x6038, f"str r0,[r7]: {u16(0x1C108):#x}")
check(u16(0x1C110) == 0x23A7 and u16(0x1C112) == 0x009B, "NewStringUTF 0x29C")
print(f"u468: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
