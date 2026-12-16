#!/usr/bin/env python3
# u454: censo region JNI extendida (contract_jni §31)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd
fails = []; n = 0
def check(c, m):
    global n; n += 1
    if not c: fails.append(m)
def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def cstr(a):
    out = b""
    while True:
        c = rd(a, 1)
        if c == b"\x00": break
        out += c; a += 1
        if len(out) > 80: break
    return out.decode("latin1")
def u32(a): return struct.unpack("<I", rd(a, 4))[0]
check(cstr(0x74AB8) == "com/oddyarts/AurumBladeEXNative/Natives", "clase")
check(cstr(0x74B40) == "requestPurchaseItem", "nombre rPI")
check(cstr(0x74B54) == "(Ljava/lang/String;I)V", "firma rPI")
check(cstr(0x74B6B) == "startVibrator", "startVibrator")
check(cstr(0x74B79) == "stopVibrator", "stopVibrator")
check(cstr(0x74B86) == "createBitmapBuffer", "cBB")
check(cstr(0x74B99) == "(II)Landroid/graphics/Bitmap;", "firma cBB")
check(cstr(0x74D79) == "KEY_STR_4", "KEY_STR_4")
check(cstr(0x74E33) == "KEY_STR_68", "KEY_STR_68")
check(rd(0x74AB0, 7) == b"IDAQAB\x00"[:6] or b"IDAQAB" in rd(0x74A80, 0x40), "cola RSA")
# slots JNIEnv de los wrappers
check(u16(0x1C9B4) == 0x238D and u16(0x1C9B6) == 0x009B, "startVibrator slot 0x234")
check(u16(0x1CC36) == 0x23E4 and u16(0x1CC38) == 0x005B, "cBB slot 0x1C8")
check(u16(0x1C92E) == 0x24E4, f"rPI movs r4,#0xE4: {u16(0x1C92E):#x}")
check(u16(0x1C930) == 0x40B4, f"rPI lsls r4,r6: {u16(0x1C930):#x}")
# patrón §29 en los 4 wrappers (ldr-lit nombre + add)
for ldr, add, t, nm in [(0x1C8F0, 0x1C8FC, 0x74B40, "rPI"),
                        (0x1C98E, 0x1C996, 0x74B6B, "startVib"),
                        (0x1C9FC, 0x1CA06, 0x74B79, "stopVib"),
                        (0x1CC06, 0x1CC0E, 0x74B86, "cBB")]:
    hw = u16(add)
    check((hw & 0xFF78) == 0x4478, f"{nm}: add no es add rd,pc")
    lit = u32(((ldr + 4) & ~3) + (u16(ldr) & 0xFF) * 4)
    check((add + 4 + lit) & 0xFFFFFFFF == t, f"{nm}: target no cuadra")
print(f"u454: {n} checks")
if fails:
    for f in fails: print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
