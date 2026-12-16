#!/usr/bin/env python3
# u467: init JNI / JNI_OnLoad (contract_jni §40)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd, census
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
check((u16(0x1C81C) & 0xFF00) == 0xB500, "0x1C81C no es push")
check(u16(0x1C828) == 0x23DB and u16(0x1C82C) == 0x009B, "GetEnv slot 0x36C")
lit = u32(((0x1C838 + 4) & ~3) + (u16(0x1C838) & 0xFF) * 4)
check((0x1C842 + lit) & 0xFFFFFFFF == 0x74AB8, "FindClass no usa la clase Natives")
check(u16(0x1C83C) == 0x699B, f"ldr r3,[r3,#0x18]: {u16(0x1C83C):#x}")
check(u16(0x1C848) == 0x6D5B, f"ldr r3,[r3,#0x54]: {u16(0x1C848):#x}")
lit5 = u32(((0x1C81E + 4) & ~3) + (u16(0x1C81E) & 0xFF) * 4)
check((0x1C82E + lit5) & 0xFFFFFFFF == 0x1062D8, "struct familia != 0x1062D8")
check(u16(0x1C850) == 0x6068, f"str r0,[r5,#4]: {u16(0x1C850):#x}")
r = census([0x1C81C], 0x10000, 0x74000)
check(len(r[0x1C81C]) == 0, "JNI_OnLoad con llamadores bl inesperados")
r2 = census([0x1C778], 0x10000, 0x74000)
check(0x1C87A in r2[0x1C778], "setSecurityKey no llamado desde init")
print(f"u467: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
