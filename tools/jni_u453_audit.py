#!/usr/bin/env python3
# u453: callWebView (contract_jni §30)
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
check(cstr(0x74BFD) == "callWebView", "0x74BFD")
check(cstr(0x74C09) == "(ILjava/lang/String;)Z", "0x74C09")
check((u16(0x1CE82) & 0xF800) == 0x4800, "0x1CE82 no es ldr-lit")
lit_n = u32(((0x1CE86) & ~3) + (u16(0x1CE82) & 0xFF) * 4)
check((0x1CE92 + lit_n) & 0xFFFFFFFF == 0x74BFD, "nombre callWebView no cuadra")
check((u16(0x1CE84) & 0xF800) == 0x4800, "0x1CE84 no es ldr-lit")
lit_s = u32(((0x1CE88) & ~3) + (u16(0x1CE84) & 0xFF) * 4)
check((0x1CE94 + lit_s) & 0xFFFFFFFF == 0x74C09, "firma callWebView no cuadra")
check((u16(0x1CE58) & 0xFF00) == 0xB500, "0x1CE58 no es push")
check(u16(0x1CE88) == 0x24E2, f"movs r4,#0xE2 @0x1CE88: {u16(0x1CE88):#x}")
lit_c = u32(((0x1CE5A + 4) & ~3) + (u16(0x1CE5A) & 0xFF) * 4)
check((0x1CE64 + lit_c) & 0xFFFFFFFF == 0x1062D8, "clase cacheada != 0x1062D8")
print(f"u453: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
