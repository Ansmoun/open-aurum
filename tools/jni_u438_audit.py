#!/usr/bin/env python3
"""u438 / contract_jni §17: puente JNI loadData y carga del registro.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Puente JNI loadData 0x1C190 (symétrico del saveData §16.5): Attach
  [vtbl+0x10] (ldr 0x691B), env 0x791EC (lit 0x5D040), jclass 0x1062DC,
  GetStaticMethodID [env+0x1C4] (0x21E2/0x0049) con name "loadData"
  @0x74821 y sig "(Ljava/lang/String;)[B" @0x747C2, mid slot 0x791F0
  (lit 0x5D016); luego NewStringUTF [env+0x29C] (índice crudo), blx
  [env+0x390] (llamada estática que devuelve el byte[]), DeleteLocalRef
  [vtbl+0x5C] del jstring (0x6DDB), GetByteArrayElements? [env+0x2E0],
  GetArrayLength? [env+0x2AC], memcpy 0x1AD04 al buffer de salida,
  Release<type>ArrayElements [env+0x300] con mode 2 (JNI_ABORT),
  DeleteLocalRef del byte[]; add sp 0xB005, pop 0xBDF0. Nomenclatura JNI
  de los offsets 0x390/0x2E0/0x2AC/0x300: HIPÓTESIS, índices crudos
  verificados.
- Wrapper 0x6C220: push 0xB508, bl 0x1C190 @0x6C222, pop 0xBD08.
  Llamadores (census): 0x1D3F0, 0x49AFE, 0x49E88, 0x4D552, 0x4D614,
  0x4D6AA, 0x4D9EC, 0x4F10A.
- fetch_i32 0x49A94 (symétrico de emit_i32 0x49470): 4 bytes LE con
  cursor+=4; slots buffer 0x7945C / cursor 0x79460 (pc-rel).
- fetch_bool 0x49C38: ldrsb del stream, cursor++, truco
  subs/rsbs/adcs (normalización a 0/1; mapa exacto: HIPÓTESIS).
- Carga del registro 0x4F0D4: key = *(slot 0x799E0) (la misma del
  serializador §16.4), bl 0x6C00E (check existencia vía puente 0x1C304)
  @0x4F0E2; si existe → malloc 0x64 + memset 0 + buffer/cursor a slots
  0x7945C/0x79460 + bl 0x6C220 (loadData) @0x4F10A; fetch_i32 → slot
  0x799D0 (cabecera), fetch_bool → 0x799D4, bl soundSetting 0x58948
  (aplica), fetch_sbyte → 0x79330 y 0x79338 (mute; si >0 → bl presets
  0x4F0A0 @0x4F13E); después el bloque de fetches 0x4F142+ (§15.3) y
  bl serializador 0x49914 @0x4F1B6 (persistencia inmediata)."""
import struct
import sys

sys.path.insert(0, "tools")
from jni_u435_audit import rd, census

N = 0
fails = []


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(name)
        print(f"FALLA: {name}: got {got} want {want}")


def u16(a):
    return struct.unpack("<H", rd(a, 2))[0]


def u32(a):
    return struct.unpack("<I", rd(a, 4))[0]


def cstr(a):
    out = b""
    while True:
        c = rd(a, 1)[0]
        if c == 0:
            return out.decode()
        out += bytes([c])
        a += 1


def blxs(a, n):
    blob = rd(a, n)
    out = []
    for i in range(0, len(blob) - 2, 2):
        hw = int.from_bytes(blob[i:i + 2], "little")
        if (hw & 0xF800) != 0xF000:
            continue
        hw2 = int.from_bytes(blob[i + 2:i + 4], "little")
        if (hw2 & 0xD000) != 0xC000:
            continue
        s_ = (hw >> 10) & 1
        j1 = (hw2 >> 13) & 1
        j2 = (hw2 >> 11) & 1
        i1 = 1 - (j1 ^ s_)
        i2 = 1 - (j2 ^ s_)
        off = (s_ << 24) | (i1 << 23) | (i2 << 22) | ((hw & 0x3FF) << 12) | \
              ((hw2 & 0x7FF) << 1)
        if s_:
            off -= 1 << 25
        tgt = (a + i + 4 + off) & 0xFFFFFFFF
        if (hw2 & 0x1000) == 0:
            tgt &= ~3
        out.append((a + i, tgt))
    return out


# --- 1. puente JNI loadData 0x1c190 ---
check("load push", u16(0x1C190), 0xB5F0)
check("load sub sp", u16(0x1C194), 0xB085)
check("load lit vm", u32(0x1C258), 0xEA13C)
check("load slot vm = 0x1062d8", (0x1C19C + 0xEA13C) & 0xFFFFFFFF, 0x1062D8)
check("load lit env", u32(0x1C25C), 0x5D040)
check("load slot env = 0x791ec", (0x1C1AC + 0x5D040) & 0xFFFFFFFF, 0x791EC)
check("load attach ldr [vtbl+0x10]", u16(0x1C1AC), 0x691B)
check("load GetStaticMethodID movs", u16(0x1C1BE), 0x21E2)
check("load GetStaticMethodID lsls", u16(0x1C1C2), 0x0049)
check("load lit name", u32(0x1C260), 0x58659)
check("load name = 0x74821", (0x1C1C8 + 0x58659) & 0xFFFFFFFF, 0x74821)
check("load string name", cstr(0x74821), "loadData")
check("load lit sig", u32(0x1C264), 0x585F0)
check("load sig = 0x747c2", (0x1C1D2 + 0x585F0) & 0xFFFFFFFF, 0x747C2)
check("load string sig", cstr(0x747C2), "(Ljava/lang/String;)[B")
check("load lit mid", u32(0x1C268), 0x5D016)
check("load slot mid = 0x791f0", (0x1C1DA + 0x5D016) & 0xFFFFFFFF, 0x791F0)
check("load blx 0x29C", (u16(0x1C1E2), u16(0x1C1E4)), (0x23A7, 0x009B))
check("load blx 0x390", (u16(0x1C1F4), u16(0x1C1F8)), (0x24E4, 0x0064))
check("load blx 0x2E0", (u16(0x1C210), u16(0x1C212)), (0x23B8, 0x009B))
check("load blx 0x2AC", (u16(0x1C222), u16(0x1C224)), (0x23AB, 0x009B))
check("load blx 0x300", (u16(0x1C23A), u16(0x1C23C)), (0x23C0, 0x009B))
check("load DeleteLocalRef jstring", u16(0x1C20A), 0x6DDB)
check("load DeleteLocalRef array", u16(0x1C250), 0x6DDB)
check("load memcpy blx", (0x1C234, 0x1AD04) in blxs(0x1C234, 4), True)
check("load add sp", u16(0x1C254), 0xB005)
check("load pop", u16(0x1C256), 0xBDF0)

# --- 2. wrapper 0x6c220 ---
check("wrap push", u16(0x6C220), 0xB508)
t = census([0x1C190], 0x6C220, 0x6C230)
check("wrap bl 0x1c190 @0x6c222", t[0x1C190], [0x6C222])
check("wrap pop", u16(0x6C226), 0xBD08)
t = census([0x6C220], 0x1000, 0x77A9C)
check("wrap llamadores (8)",
      t[0x6C220],
      [0x1D3F0, 0x49AFE, 0x49E88, 0x4D552, 0x4D614, 0x4D6AA, 0x4D9EC,
       0x4F10A])

# --- 3. fetch_i32 0x49a94 ---
check("f32 ldrsb r0,[r1,r0]", u16(0x49AAA), 0x5608)
check("f32 ldrb r4,[r4,r2]", u16(0x49AAC), 0x5CA4)
check("f32 cursor+=4", u16(0x49AAE), 0x3204)
check("f32 sext lsls", u16(0x49AB0), 0x0600)
check("f32 orrs r0,r4", u16(0x49AB2), 0x4320)
check("f32 ldrb +1", u16(0x49AB4), 0x784C)
check("f32 ldrb +2", u16(0x49AB6), 0x7889)
check("f32 str cursor", u16(0x49AB8), 0x601A)
check("f32 lsls #8", u16(0x49ABA), 0x0224)
check("f32 lsls #16", u16(0x49ABE), 0x0409)
check("f32 orrs final", u16(0x49AC0), 0x4308)
check("f32 pop", u16(0x49AC2), 0xBD10)
check("f32 lit buffer", u32(0x49AC4), 0x2F9BE)
check("f32 slot buffer = 0x7945c", (0x49A9E + 0x2F9BE) & 0xFFFFFFFF, 0x7945C)
check("f32 lit cursor", u32(0x49AC8), 0x2F9BA)
check("f32 slot cursor = 0x79460", (0x49AA6 + 0x2F9BA) & 0xFFFFFFFF, 0x79460)

# --- 4. fetch_bool 0x49c38 ---
check("fb cursor++", u16(0x49C40), 0x1C51)
check("fb str cursor", u16(0x49C42), 0x6019)
check("fb ldrsb r0,[r3,r2]", u16(0x49C4C), 0x5698)
check("fb subs r0,#1", u16(0x49C4E), 0x3801)
check("fb rsbs r3,r0,#0", u16(0x49C50), 0x4243)
check("fb adcs r0,r3", u16(0x49C52), 0x4158)
check("fb bx lr", u16(0x49C54), 0x4770)
check("fb lit cursor", u32(0x49C58), 0x2F822)
check("fb slot cursor = 0x79460", (0x49C3E + 0x2F822) & 0xFFFFFFFF, 0x79460)
check("fb lit buffer", u32(0x49C5C), 0x2F812)
check("fb slot buffer = 0x7945c", (0x49C4A + 0x2F812) & 0xFFFFFFFF, 0x7945C)

# --- 5. carga del registro 0x4f0d4 ---
check("rec push", u16(0x4F0D4), 0xB5F8)
check("rec movs r1,#1", u16(0x4F0DA), 0x2101)
check("rec lit anchor", u32(0x4F1BC), 0x2ADD4)
check("rec anchor = 0x79eb4", (0x4F0E0 + 0x2ADD4) & 0xFFFFFFFF, 0x79EB4)
check("rec lit key", u32(0x4F1C0), 0xFFFFFB2C)
check("rec slot key = 0x799e0", (0x79EB4 + 0xFFFFFB2C) & 0xFFFFFFFF, 0x799E0)
t = census([0x6C00E, 0x6C220, 0x49A94, 0x49C38, 0x58948, 0x49A2C, 0x4F0A0,
            0x49914], 0x4F0D4, 0x4F1BC)
check("rec bl 0x6c00e @0x4f0e2", t[0x6C00E], [0x4F0E2])
check("rec blx malloc @0x4f0ec", (0x4F0EC, 0x1ACB0) in blxs(0x4F0EC, 4), True)
check("rec blx memset @0x4f0f6", (0x4F0F6, 0x1AD10) in blxs(0x4F0F6, 4), True)
check("rec lit buffer", u32(0x4F1C4), 0xFFFFF5A8)
check("rec slot buffer = 0x7945c", (0x79EB4 + 0xFFFFF5A8) & 0xFFFFFFFF,
      0x7945C)
check("rec lit cursor", u32(0x4F1C8), 0xFFFFF5AC)
check("rec slot cursor = 0x79460", (0x79EB4 + 0xFFFFF5AC) & 0xFFFFFFFF,
      0x79460)
check("rec bl 0x6c220 (loadData) @0x4f10a", 0x4F10A in t[0x6C220], True)
check("rec bl fetch_i32 @0x4f10e", t[0x49A94], [0x4F10E])
check("rec lit cabecera", u32(0x4F1CC), 0xFFFFFB1C)
check("rec slot cabecera = 0x799d0", (0x79EB4 + 0xFFFFFB1C) & 0xFFFFFFFF,
      0x799D0)
check("rec bl fetch_bool @0x4f118", 0x4F118 in t[0x49C38], True)
check("rec lit 0x799d4", u32(0x4F1D0), 0xFFFFFB20)
check("rec slot = 0x799d4", (0x79EB4 + 0xFFFFFB20) & 0xFFFFFFFF, 0x799D4)
check("rec bl soundSetting @0x4f122", t[0x58948], [0x4F122])
check("rec bl fetch_sbyte @0x4f126", 0x4F126 in t[0x49A2C], True)
check("rec lit 0x79330", u32(0x4F1D4), 0xFFFFF47C)
check("rec slot = 0x79330", (0x79EB4 + 0xFFFFF47C) & 0xFFFFFFFF, 0x79330)
check("rec bl fetch_sbyte @0x4f130", 0x4F130 in t[0x49A2C], True)
check("rec lit mute 0x79338", u32(0x4F1D8), 0xFFFFF484)
check("rec slot mute = 0x79338", (0x79EB4 + 0xFFFFF484) & 0xFFFFFFFF,
      0x79338)
check("rec bl presets 0x4f0a0 @0x4f13e", t[0x4F0A0], [0x4F13E])
check("rec bl serializador @0x4f1b6", t[0x49914], [0x4F1B6])

print(f"u438: {N} checks")
if fails:
    print("FALLAS:", len(fails))
    sys.exit(1)
print("TODO CONFORME")
