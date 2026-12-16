#!/usr/bin/env python3
# u463: KEY_STR_4 sin uso criptográfico (contract_jni §38)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd, census
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
lit = u32(((0x1D7A6 + 4) & ~3) + (u16(0x1D7A6) & 0xFF) * 4)
check((0x1D7B0 + lit) & 0xFFFFFFFF == 0x74D79, "ref 0x1D7AC no apunta a KEY_STR_4")
check(u16(0x1D7A8) == 0x214B and u16(0x1D7AA) == 0x221E and u16(0x1D7AE) == 0x2304,
      "args de dibujo (0x4B,0x1E,4) no cuadran")
r = census([0x6C414, 0x61964, 0x69228, 0x6C278], 0x10000, 0x74000)
check(0x1D7B0 in r[0x6C414], "sub_6C414 no llamado desde 0x1D7B0")
check(0x1D796 in r[0x61964], "bladeLevel no llamado desde 0x1D796")
check(0x1D79C in r[0x69228], "sub_69228 no llamado desde 0x1D79C")
check(0x1D7A2 in r[0x6C278] and 0x1D7B6 in r[0x6C278], "sub_6C278 sin 2 llamadas")
print(f"u463: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
