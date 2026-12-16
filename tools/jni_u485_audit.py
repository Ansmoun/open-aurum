#!/usr/bin/env python3
# u485: getFileSize confirma el modelo (contract_jni §49)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
lit6 = u32(((0x1C306 + 4) & ~3) + (u16(0x1C306) & 0xFF) * 4)
check((0x1C30E + lit6) & 0xFFFFFFFF == 0x1062D8, "struct != 0x1062D8")
lit5 = u32(((0x1C312 + 4) & ~3) + (u16(0x1C312) & 0xFF) * 4)
check((0x1C31C + lit5) & 0xFFFFFFFF == 0x791EC, "env2 != 0x791EC")
litn = u32(((0x1C32A + 4) & ~3) + (u16(0x1C32A) & 0xFF) * 4)
check((0x1C33A + litn) & 0xFFFFFFFF == 0x7484B, "nombre != getFileSize")
lits = u32(((0x1C32C + 4) & ~3) + (u16(0x1C32C) & 0xFF) * 4)
check((0x1C33C + lits) & 0xFFFFFFFF == 0x747E9, "firma != (Ljava/lang/String;)I")
litm = u32(((0x1C33C + 4) & ~3) + (u16(0x1C33C) & 0xFF) * 4)
check((0x1C344 + litm) & 0xFFFFFFFF == 0x791F0, "mid slot != 0x791F0")
check(u16(0x1C344) == 0x6020, f"str r0,[r4]: {u16(0x1C344):#x}")
print(f"u485: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
