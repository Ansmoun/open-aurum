#!/usr/bin/env python3
# u462: ref 0x296F6 de KEY_STR_4 es dibujo de texto (contract_jni §37)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd, census
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
lit = u32(((0x296EE + 4) & ~3) + (u16(0x296EE) & 0xFF) * 4)
check((0x296FA + lit) & 0xFFFFFFFF == 0x74D79, "ref no apunta a KEY_STR_4")
check(u16(0x296F0) == 0x214B, f"movs r1,#0x4B: {u16(0x296F0):#x}")
check(u16(0x296F2) == 0x221E, f"movs r2,#0x1E: {u16(0x296F2):#x}")
check(u16(0x296F4) == 0x2304, f"movs r3,#4: {u16(0x296F4):#x}")
r = census([0x6C414], 0x10000, 0x74000)
check(0x296F8 in r[0x6C414], "sub_6C414 no llamado desde 0x296F8")
print(f"u462: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
