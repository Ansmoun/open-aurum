#!/usr/bin/env python3
"""u437 / contract_jni §16: capa de serialización de opciones (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Primitivas de stream (no "storage"): fetch_sbyte 0x49A2C (ldrb
  r0,[r2,r1] 0x5C50, cursor++ 0x3101, sext lsls/asrs #0x18 0x0600/0x1600,
  bx lr 0x4770), fetch_s16 0x49A50 (adds r0,r1,r2 0x1888, ldrb r0,[r0,#1]
  0x7840, ldrb r1,[r1,r2] 0x5C89, lsls #8 0x0200, orrs 0x4308, cursor+=2
  0x601A), emit_i32 0x49470 (strb r0,[r4,r1] 0x5460 + asrs 8/16 y strb +1/+2,
  0x1204/0x704C/0x1404/0x708C), emit_byte 0x49404 (strb r0,[r1,r2] 0x5488,
  cursor++ 0x3201/0x601A), emit_bool 0x498EC (cmp #1 0x2801, beq 0xD000,
  movs 0 0x2000, strb 0x5488).
- Estado de stream (ptr-ptr): buffer @slot 0x7945C, cursor @slot 0x79460,
  verificado por aritmética pc-rel en las 5 primitivas
  (0x49A34+0x2FA2C=0x79460, 0x49A36+0x2FA26=0x7945C, 0x4940A+0x30052=0x7945C,
  0x49412+0x3004E=0x79460, 0x498F4+0x2FB68=0x7945C, 0x498F6+0x2FB6A=0x79460).
- Serializador de opciones 0x49914: push 0xB5F8, movs r0,#0x64 0x2064,
  bl malloc 0x1ACB0 @0x49918; buffer/cursor init vía anchor 0x79EB4
  (lit 0x3058E) y slots 0x7945C/0x79460 (0xFFFFF5A8/0xFFFFF5AC);
  cabecera emit_i32 desde slot 0x799D0 (0xFFFFFB1C) @0x49936;
  secuencia de emits (bl census): 0x49940 bool 0x799D4 (0xFFFFFB20),
  0x4994C byte 0x79330 (0xFFFFF47C), 0x49958 byte 0x79338 (mute),
  0x49964 byte 0x79340, 0x4996E bool 0x79344 (B), 0x49978 bool 0x79348 (A),
  0x49982 bool 0x7934C, 0x4998E byte 0x79350, 0x49998 bool 0x799D8,
  0x499A2 bool 0x79354 (0xFFFFF4A0), bl 0x1D33C @0x499A6, 0x499AA bool,
  0x499B4 bool 0x793C8 (0xFFFFF514), 0x499BE bool 0x79358 (0xFFFFF4A4),
  0x499CA byte 0x799DC (0xFFFFFB28); cola: ldr r1,[r5] 0x6829,
  ldr r2,[r6] 0x6832, ldr r0,[r4,r3] 0x58E0 (key @slot 0x799E0 vía
  0xFFFFFB2C → slot 0x799E0), bl 0x6C214 @0x499D6, adds r0,r7,#0 0x1C38,
  bl free 0x6BFC4 @0x499DC, pop 0xBDF8.
- Puente JNI saveData 0x1C0BC: vm slot 0x1062D8, env 0x791EC,
  mid 0x791F0, GetStaticMethodID [env+0x1C4] (0x21E2/0x0049), name
  "saveData" @0x747FF, sig "(Ljava/lang/String;[BI)Z" @0x74808, blx a
  env+0x29C/0x2C0/0x340/0x3A8 (índices crudos 0xA7/0xB0/0xD0/0xEA <<2).
- Llamadores del serializador: census bl 0x49914 = 0x2D7A4, 0x362DA,
  0x4F1B6.
- dex: Natives.saveData ZLLI, Natives.loadData LL, Natives.removeData ZL
  estáticos (acc 9); strings "loadData" @0x74821,
  "(Ljava/lang/String;)[B" @0x747C2, "removeData" @0x7482A,
  "(Ljava/lang/String;)Z" @0x74835.

Corrección honesta: §15.3/§15.4 fueron descritas como "getter/setter de
storage" (0x49A2C/0x49C38 get, 0x49404/0x498EC set): las primitivas son
de stream serializado (fetch/emit con cursor), no acceso a storage. El
bloque 0x4F142 es deserializador (carga) y 0x49950 forma parte del
serializador 0x49914; la persistencia real cruza a Java vía
Natives.saveData/loadData. Los datos byte-crudo de §15 siguen válidos;
cambia la semántica, no los bytes."""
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
        out.append((a + i, (a + i + 4 + off) & 0xFFFFFFFF))
    return out


def slot_of(lit):
    return (0x79EB4 + lit) & 0xFFFFFFFF


# --- 1. primitivas: fetch_sbyte 0x49A2C ---
check("fsb ldrb r0,[r2,r1]", u16(0x49A3C), 0x5C50)
check("fsb cursor++", u16(0x49A3E), 0x3101)
check("fsb sext lsls", u16(0x49A42), 0x0600)
check("fsb sext asrs", u16(0x49A44), 0x1600)
check("fsb bx lr", u16(0x49A46), 0x4770)
check("fsb lit cursor", u32(0x49A48), 0x2FA2C)
check("fsb slot cursor = 0x79460", (0x49A34 + 0x2FA2C) & 0xFFFFFFFF, 0x79460)
check("fsb lit buffer", u32(0x49A4C), 0x2FA26)
check("fsb slot buffer = 0x7945C", (0x49A36 + 0x2FA26) & 0xFFFFFFFF, 0x7945C)

# --- 2. fetch_s16 0x49A50 ---
check("fs16 adds r0,r1,r2", u16(0x49A60), 0x1888)
check("fs16 ldrb r0,[r0,#1]", u16(0x49A62), 0x7840)
check("fs16 ldrb r1,[r1,r2]", u16(0x49A64), 0x5C89)
check("fs16 lsls #8", u16(0x49A6C), 0x0200)
check("fs16 orrs", u16(0x49A6E), 0x4308)
check("fs16 cursor+=2", u16(0x49A70), 0x601A)

# --- 3. emit_i32 0x49470 ---
check("e32 strb r0,[r4,r1]", u16(0x49482), 0x5460)
check("e32 asrs r4,#8", u16(0x4948A), 0x1204)
check("e32 strb +1", u16(0x4948C), 0x704C)
check("e32 asrs r4,#16", u16(0x49494), 0x1404)
check("e32 strb +2", u16(0x49496), 0x708C)
check("e32 lit buffer", u32(0x49420), 0x30052)
check("e32 slot buffer = 0x7945C", (0x4940A + 0x30052) & 0xFFFFFFFF, 0x7945C)
check("e32 lit cursor", u32(0x49424), 0x3004E)
check("e32 slot cursor = 0x79460", (0x49412 + 0x3004E) & 0xFFFFFFFF, 0x79460)

# --- 4. emit_byte 0x49404 ---
check("eby strb r0,[r1,r2]", u16(0x49414), 0x5488)
check("eby ldr r2,[r3]", u16(0x49416), 0x681A)
check("eby cursor++", u16(0x49418), 0x3201)
check("eby str cursor", u16(0x4941A), 0x601A)
check("eby bx lr", u16(0x4941C), 0x4770)

# --- 5. emit_bool 0x498EC ---
check("eb cmp r0,#1", u16(0x498FC), 0x2801)
check("eb beq", u16(0x498FE), 0xD000)
check("eb movs r0,#0", u16(0x49900), 0x2000)
check("eb strb r0,[r1,r2]", u16(0x49902), 0x5488)
check("eb cursor++", u16(0x49906), 0x3201)
check("eb str cursor", u16(0x49908), 0x601A)
check("eb bx lr", u16(0x4990A), 0x4770)
check("eb lit buffer", u32(0x4990C), 0x2FB68)
check("eb slot buffer = 0x7945C", (0x498F4 + 0x2FB68) & 0xFFFFFFFF, 0x7945C)
check("eb lit cursor", u32(0x49910), 0x2FB6A)
check("eb slot cursor = 0x79460", (0x498F6 + 0x2FB6A) & 0xFFFFFFFF, 0x79460)

# --- 6. serializador 0x49914: prologo y estado ---
check("ser push", u16(0x49914), 0xB5F8)
check("ser movs r0,#0x64", u16(0x49916), 0x2064)
t = blxs(0x49914, 0x30)
check("ser blx malloc @0x49918", t, [(0x49918, 0x1ACB0)])
check("ser lit anchor", u32(0x499E4), 0x3058E)
check("ser anchor = 0x79EB4", (0x49926 + 0x3058E) & 0xFFFFFFFF, 0x79EB4)
check("ser lit buffer", u32(0x499E8), 0xFFFFF5A8)
check("ser slot buffer = 0x7945C", slot_of(0xFFFFF5A8) & 0xFFFFFFFF, 0x7945C)
check("ser lit cursor", u32(0x499EC), 0xFFFFF5AC)
check("ser slot cursor = 0x79460", slot_of(0xFFFFF5AC) & 0xFFFFFFFF, 0x79460)
check("ser movs r3,#0", u16(0x4992C), 0x2300)
check("ser str r3,[r6]", u16(0x4992E), 0x6033)

# --- 7. serializador: secuencia de emits ---
SER = (
    (0x49936, 0x49470, 0x499F0, 0xFFFFFB1C, 0x799D0),
    (0x49940, 0x498EC, 0x499F4, 0xFFFFFB20, 0x799D4),
    (0x4994C, 0x49404, 0x499F8, 0xFFFFF47C, 0x79330),
    (0x49958, 0x49404, 0x499FC, 0xFFFFF484, 0x79338),
    (0x49964, 0x49404, 0x49A00, 0xFFFFF48C, 0x79340),
    (0x4996E, 0x498EC, 0x49A04, 0xFFFFF490, 0x79344),
    (0x49978, 0x498EC, 0x49A08, 0xFFFFF494, 0x79348),
    (0x49982, 0x498EC, 0x49A0C, 0xFFFFF498, 0x7934C),
    (0x4998E, 0x49404, 0x49A10, 0xFFFFF49C, 0x79350),
    (0x49998, 0x498EC, 0x49A14, 0xFFFFFB24, 0x799D8),
    (0x499A2, 0x498EC, 0x49A18, 0xFFFFF4A0, 0x79354),
    (0x499B4, 0x498EC, 0x49A1C, 0xFFFFF514, 0x793C8),
    (0x499BE, 0x498EC, 0x49A20, 0xFFFFF4A4, 0x79358),
    (0x499CA, 0x49404, 0x49A24, 0xFFFFFB28, 0x799DC),
)
t = census([x[1] for x in SER] + [0x1D33C, 0x6C214, 0x6BFC4],
           0x49914, 0x499E2)
for ba, tgt, lita, lit, slot in SER:
    check(f"ser bl {tgt:#x} @ {ba:#x}", ba in t[tgt], True)
    check(f"ser lit slot {slot:#x}", u32(lita), lit & 0xFFFFFFFF)
    check(f"ser slot = {slot:#x}", slot_of(lit), slot)
check("ser bl 0x1d33c @0x499a6", t[0x1D33C], [0x499A6])

# --- 8. serializador: cola (save + free) ---
check("ser ldr r1,[r5]", u16(0x499D0), 0x6829)
check("ser ldr r2,[r6]", u16(0x499D2), 0x6832)
check("ser ldr r0,[r4,r3]", u16(0x499D4), 0x58E0)
check("ser lit key", u32(0x49A28), 0xFFFFFB2C & 0xFFFFFFFF)
check("ser slot key = 0x799E0", slot_of(0xFFFFFB2C), 0x799E0)
check("ser bl 0x6c214 @0x499d6", t[0x6C214], [0x499D6])
check("ser adds r0,r7,#0", u16(0x499DA), 0x1C38)
check("ser bl free @0x499dc", t[0x6BFC4], [0x499DC])
check("ser pop", u16(0x499E0), 0xBDF8)

# --- 9. puente JNI saveData 0x1c0bc ---
check("save lit vm", u32(0x1C17C), 0xEA210)
check("save slot vm = 0x1062d8", (0x1C0C8 + 0xEA210) & 0xFFFFFFFF, 0x1062D8)
check("save lit env", u32(0x1C180), 0x5D110)
check("save slot env = 0x791ec", (0x1C0DC + 0x5D110) & 0xFFFFFFFF, 0x791EC)
check("save GetStaticMethodID movs", u16(0x1C0F2), 0x21E2)
check("save GetStaticMethodID lsls", u16(0x1C0F4), 0x0049)
check("save lit mid", u32(0x1C18C), 0x5D0E8)
check("save slot mid = 0x791f0", (0x1C108 + 0x5D0E8) & 0xFFFFFFFF, 0x791F0)
check("save lit name", u32(0x1C184), 0x58703)
check("save name = 0x747ff", (0x1C0FC + 0x58703) & 0xFFFFFFFF, 0x747FF)
check("save string name", cstr(0x747FF), "saveData")
check("save lit sig", u32(0x1C188), 0x58708)
check("save sig = 0x74808", (0x1C100 + 0x58708) & 0xFFFFFFFF, 0x74808)
check("save string sig", cstr(0x74808), "(Ljava/lang/String;[BI)Z")
check("save blx 0xa7<<2", (u16(0x1C110), u16(0x1C112)), (0x23A7, 0x009B))
check("save blx 0xb0<<2", (u16(0x1C120), u16(0x1C122)), (0x23B0, 0x009B))
check("save blx 0xd0<<2", (u16(0x1C132), u16(0x1C136)), (0x22D0, 0x0092))
check("save blx 0xea<<2", (u16(0x1C156), u16(0x1C158)), (0x24EA, 0x0064))

# --- 10. llamadores del serializador ---
t = census([0x49914], 0x1000, 0x77A9C)
check("ser llamadores", t[0x49914], [0x2D7A4, 0x362DA, 0x4F1B6])

# --- 11. dex: saveData/loadData/removeData estáticos ---
import dexread
CLS = "Lcom/oddyarts/AurumBladeEXNative/Natives;"
check("dex: clase existe", CLS in dexread.CLASSES, True)
DEX = {"saveData": "ZLLI", "loadData": "LL", "removeData": "ZL"}
methods = {}
for idx, nm, shorty, acc, off, kind in dexread.class_methods(CLS):
    methods[nm] = (shorty, acc)
for nm, shorty in DEX.items():
    check(f"dex: {nm}{shorty} estático",
          methods.get(nm, (None, None)), (shorty, 9))

# --- 12. strings de la familia de persistencia ---
check("string loadData", cstr(0x74821), "loadData")
check("string sig loadData", cstr(0x747C2), "(Ljava/lang/String;)[B")
check("string removeData", cstr(0x7482A), "removeData")
check("string sig removeData", cstr(0x74835), "(Ljava/lang/String;)Z")

print(f"u437: {N} checks")
if fails:
    print("FALLAS:", len(fails))
    sys.exit(1)
print("TODO CONFORME")
