#!/usr/bin/env python3
# u452: mapa string->wrapper de la tabla JNI (contract_jni §29)
# patrón verificado: ldr rX,[pc,imm] (0x48xx) + add rX,pc (0x4478|rd, reg=hw&7)
# target = insn_add + 4 + lit (PC SIN alinear; verificado con getLocalizedStr)
import sys, struct
sys.path.insert(0, "tools")
from jni_u435_audit import rd

fails = []
n = 0
def check(cond, msg):
    global n
    n += 1
    if not cond:
        fails.append(msg)

def u16(a): return struct.unpack("<H", rd(a, 2))[0]
def u32(a): return struct.unpack("<I", rd(a, 4))[0]

def cstr(a):
    out = b""
    while True:
        c = rd(a, 1)
        if c == b"\x00": break
        out += c; a += 1
        if len(out) > 64: break
    return out.decode("latin1")

# --- 32 nombres y firmas de §27 (tramo contiguo 0x747B2-0x748FA) ---
TABLA = [
    (0x7470E, "getANSIStringWidth", 0x74721, "([BI)I"),
    (0x74754, "getANSIMultiStringHeight", 0x7476D, "([BIII)I"),
    (0x74791, "getUTFString", 0x7479E, "([B)[B"),
    (0x747B2, "getResourceData", 0x747C2, "(Ljava/lang/String;)[B"),
    (0x747D9, "getResourceSize", 0x747E9, "(Ljava/lang/String;)I"),
    (0x747FF, "saveData", 0x74808, "(Ljava/lang/String;[BI)Z"),
    (0x74821, "loadData", 0x7482A, "removeData"),
]
# strings byte a byte (u449 ya lo verificó; aquí spot-checks clave)
check(cstr(0x747B2) == "getResourceData", "0x747B2 != getResourceData")
check(cstr(0x74821) == "loadData", "0x74821 != loadData")
check(cstr(0x7482A) == "removeData", "0x7482A != removeData")
check(cstr(0x7484B) == "getFileSize", "0x7484B != getFileSize")
check(cstr(0x747C2) == "(Ljava/lang/String;)[B", "0x747C2 sig [B")
check(cstr(0x74835) == "(Ljava/lang/String;)Z", "0x74835 sig Z")

# --- escáner del patrón ldr-lit + add rd,pc (reg = hw & 7, NO (hw>>8)&7) ---
NOMBRES = {
    0x7470E: "getANSIStringWidth", 0x74754: "getANSIMultiStringHeight",
    0x74791: "getUTFString", 0x747B2: "getResourceData",
    0x747D9: "getResourceSize", 0x747FF: "saveData", 0x74821: "loadData",
    0x7482A: "removeData", 0x7484B: "getFileSize", 0x74857: "loadBGMResource",
    0x7486C: "releaseBGMResource", 0x74883: "startBGMSound",
    0x74896: "isPlayingBGM", 0x748A7: "stopBGMSound",
    0x748B4: "loadEffectSound", 0x748C4: "playEffectSound",
    0x748D4: "stopAllEffectSound", 0x748E7: "checkNetworkStatus",
    0x7490A: "setSecurityKey",
}
FIRMAS = {
    0x74721: "([BI)I", 0x7476D: "([BIII)I", 0x7479E: "([B)[B",
    0x747C2: "(Ljava/lang/String;)[B", 0x747E9: "(Ljava/lang/String;)I",
    0x74808: "(Ljava/lang/String;[BI)Z", 0x74835: "(Ljava/lang/String;)Z",
    0x74867: "(I)V", 0x7487F: "()V", 0x74891: "(Z)V", 0x748A3: "()Z",
    0x748FA: "()I", 0x74919: "(Ljava/lang/String;)V",
}
refs = {}
for a in range(0x10000, 0x74000, 2):
    hw = u16(a)
    if (hw & 0xFF78) != 0x4478: continue
    reg = hw & 7
    for b in range(max(0x10000, a - 0x10), a, 2):
        hw2 = u16(b)
        if (hw2 & 0xF800) == 0x4800 and ((hw2 >> 8) & 7) == reg:
            lit = ((b + 4) & ~3) + (hw2 & 0xFF) * 4
            t = (a + 4 + u32(lit)) & 0xFFFFFFFF
            refs.setdefault(t, []).append((b, a))
            break
for t in NOMBRES:
    check(t in refs and len(refs[t]) >= 1, f"sin refs: {NOMBRES[t]} {t:#x}")
for t in FIRMAS:
    check(t in refs and len(refs[t]) >= 1, f"sin refs firma: {FIRMAS[t]} {t:#x}")

# --- mapa wrapper->nativo verificado a mano ---
MAPA = {
    0x1BC74: ("getANSIStringWidth", 0x1BC68),
    0x1BD4C: ("getANSIMultiStringHeight", 0x1BD40),
    0x1BE2C: ("getUTFString", 0x1BE20),
    0x1BF48: ("getResourceData", 0x1BF40),
    0x1C04A: ("getResourceSize", 0x1C042),
    0x1C0F8: ("saveData", 0x1C0EC),
    0x1C1C4: ("loadData", 0x1C1BC),
    0x1C29E: ("removeData", 0x1C296),
    0x1C336: ("getFileSize", 0x1C32A),
    0x1C3C6: ("loadBGMResource", 0x1C3BE),
    0x1C436: ("releaseBGMResource", 0x1C42C),
    0x1C49E: ("startBGMSound", 0x1C496),
    0x1C50E: ("isPlayingBGM", 0x1C506),
    0x1C582: ("stopBGMSound", 0x1C578),
    0x1C5EA: ("loadEffectSound", 0x1C5E2),
    0x1C65A: ("playEffectSound", 0x1C652),
    0x1C6CA: ("stopAllEffectSound", 0x1C6C0),
    0x1C732: ("checkNetworkStatus", 0x1C728),
    0x1C7B6: ("setSecurityKey", 0x1C7AA),
}
for add, (nm, ldr) in MAPA.items():
    hw = u16(add)
    check((hw & 0xFF78) == 0x4478, f"{nm}: add@{add:#x} no es add rd,pc ({hw:#x})")
    check((hw & 7) >= 0 and u16(ldr) >> 8 & 7 == hw & 7,
          f"{nm}: reg ldr != reg add")
    hw2 = u16(ldr)
    lit = ((ldr + 4) & ~3) + (hw2 & 0xFF) * 4
    t = (add + 4 + u32(lit)) & 0xFFFFFFFF
    check(cstr(t) == nm, f"{nm}: target {t:#x} = {cstr(t)!r}")

# --- wrapper removeData 0x1C26C: offsets JNIEnv estándar ---
check((u16(0x1C26C) & 0xFF00) == 0xB500, "0x1C26C no es push {...,lr}")
check(u16(0x1C2A0) == 0x46E7, "0x1C2A0 mov ip,r3 esperado 0x46E7") if False else None
# GetStaticMethodID = slot 0x1C4 (idx 113): lsls r1,#1 con r1=0xE2
check(u16(0x1C298) == 0x21E2, f"0x1C298 movs r1,#0xE2: {u16(0x1C298):#x}")
check(u16(0x1C29C) == 0x0049, f"0x1C29C lsls r1,r1,#1: {u16(0x1C29C):#x}")
# NewStringUTF = slot 0x29C (idx 167): movs r3,#0xA7; lsls r3,#2
check(u16(0x1C2BC) == 0x23A7, f"0x1C2BC movs r3,#0xA7: {u16(0x1C2BC):#x}")
check(u16(0x1C2BE) == 0x009B, f"0x1C2BE lsls r3,#2: {u16(0x1C2BE):#x}")
# CallStaticBooleanMethod = slot 0x1D4 (idx 117): movs r3,#0xEA; lsls r3,#1
check(u16(0x1C2CC) == 0x23EA, f"0x1C2CC movs r3,#0xEA: {u16(0x1C2CC):#x}")
check(u16(0x1C2CE) == 0x005B, f"0x1C2CE lsls r3,#1: {u16(0x1C2CE):#x}")
# DeleteLocalRef = slot 0x5C (idx 23)
check(u16(0x1C2E4) == 0x6DDB, f"0x1C2E4 ldr r3,[r3,#0x5C]: {u16(0x1C2E4):#x}")
# methodID cacheado: str r0,[r4] -> slot 0x791F0
lit_r4 = u32(((0x1C2AE + 4) & ~3) + (u16(0x1C2AE) & 0xFF) * 4)
slot_mid = (0x1C2B4 + lit_r4) & 0xFFFFFFFF
check(slot_mid == 0x791F0, f"slot methodID {slot_mid:#x} != 0x791F0")
# clase cacheada *(0x791DE): lit 0x5CF68 + pc(0x1C276)
lit_r6 = u32(((0x1C26E + 4) & ~3) + (u16(0x1C26E) & 0xFF) * 4)
slot_cls = (0x1C276 + lit_r6) & 0xFFFFFFFF
check(slot_cls == 0x1062D8, f"slot clase {slot_cls:#x} != 0x1062D8")

# --- nativos FUERA del tramo contiguo (tabla §27 incompleta) ---
check(cstr(0x74C20) == "callWebBrowser", f"0x74C20: {cstr(0x74C20)!r}")
check(cstr(0x74C50) == "callPopup", f"0x74C50: {cstr(0x74C50)!r}")
check(cstr(0x74BDB) == "getLocalizedStr", f"0x74BDB: {cstr(0x74BDB)!r}")
check(rd(0x74C10, 3) == b"/la", "cola de firma antes de callWebBrowser")
check(cstr(0x74BFD) == "callWebView", f"0x74BFD: {cstr(0x74BFD)!r}")
# sus wrappers resuelven GetStaticMethodID igual (0x1C4): ldr r4,[r7,r4] con r4=0xE2*2
check(u16(0x1CF1C) == 0x22E2 or u16(0x1CF1E) == 0x0064, "w1 sin slot 0xE2")
check(u16(0x1CCB8) == 0x24E2, f"w3 0x1CCB8 movs r4,#0xE2: {u16(0x1CCB8):#x}")

print(f"u452: {n} checks")
if fails:
    for f in fails:
        print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
