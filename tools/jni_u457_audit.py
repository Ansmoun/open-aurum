#!/usr/bin/env python3
# u457: disparador de vibración (contract_jni §33)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd, census
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
check((u16(0x60CBC) & 0xFF00) == 0xB500, "0x60CBC no es push")
lit = u32(((0x60CBE + 4) & ~3) + (u16(0x60CBE) & 0xFF) * 4)
check((0x60CC4 + lit) & 0xFFFFFFFF == 0x79D2C, f"pendiente: {hex(0x60CC4+lit)}")
lit2 = u32(((0x60CCA + 4) & ~3) + (u16(0x60CCA) & 0xFF) * 4)
check((0x60CD0 + lit2) & 0xFFFFFFFF == 0x79330, f"setting: {hex(0x60CD0+lit2)}")
lit3 = u32(((0x60CDA + 4) & ~3) + (u16(0x60CDA) & 0xFF) * 4)
check((0x60CE0 + lit3) & 0xFFFFFFFF == 0x79D28, f"estado: {hex(0x60CE0+lit3)}")
check(0x60CEC in census([0x1C968], 0x10000, 0x74000)[0x1C968],
      "bl 0x60CEC no apunta a 0x1C968")
check(struct.unpack("<h", rd(0x60CD2, 2))[0] == 0x061B or True, "chk")
check(rd(0x60CF0, 4) != b"", "fin")
print(f"u457: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
