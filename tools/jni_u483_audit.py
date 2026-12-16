#!/usr/bin/env python3
# u483: getLocalizedStr confirma modelo + log NOVM (contract_jni §48)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
def cstr(a):
    out = b""
    while True:
        c = rd(a, 1)
        if c == b"\x00": break
        out += c; a += 1
        if len(out) > 80: break
    return out.decode("latin1")
lit5 = u32(((0x1CC76 + 4) & ~3) + (u16(0x1CC76) & 0xFF) * 4)
check((0x1CC80 + lit5) & 0xFFFFFFFF == 0x1062D8, "struct != 0x1062D8")
lit6 = u32(((0x1CC98 + 4) & ~3) + (u16(0x1CC98) & 0xFF) * 4)
check((0x1CCA2 + lit6) & 0xFFFFFFFF == 0x791EC, "env2 != 0x791EC")
litf = u32(((0x1CC86 + 4) & ~3) + (u16(0x1CC86) & 0xFF) * 4)
check((0x1CC90 + litf) & 0xFFFFFFFF == 0x74BB7, "fmt NOVM != 0x74BB7")
check(b"JNI-NOVM" in cstr(0x74BB7).encode("latin1"), "texto NOVM ausente")
check(u16(0x1CC88) == 0x2004, f"log INFO r0=4: {u16(0x1CC88):#x}")
print(f"u483: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
