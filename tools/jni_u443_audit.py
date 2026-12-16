#!/usr/bin/env python3
"""u443 / contract_jni §21: record settings-UI (segundo record de la familia).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Carga del record 0x49AD0+: key = *(slot 0x799CC) (la misma del save
  0x495C6, §18.4), exists 0x6C00E @0x49ADA, malloc 0x3E8 (movs #0xFA +
  lsls #2) @0x49AE8, buffer/cursor a slots 0x7945C/0x79460, loadData
  0x6C220 @0x49AFE.
- Decodifica: fetch_s16 de versión @0x49B06 con control subs #0xD y
  clamp: si versión > 0xC8 guarda 1 (strh a tabla vía lit 0xFFFFF9BC →
  slot 0x79870); bucle de 6: fetch_sbyte (strb [r6]) + fetch_s16
  (strh a tabla vía lit 0xFFFFF3C4 → slot 0x79278, paso 2, cmp #6);
  doble bucle de tabla: filas desde *(lit 0xFFFFF9B4 → slot 0x79868),
  5 × fetch_i32 por fila (cmp r6,#0x14) × 3 filas (fila += 0x14, hasta
  base+0x3C) = 15 i32.
- Save (cola verificada 0x495A0+): 3 × emit_i32 (loop adds r5,#4 /
  cmp #0xC), 1 × emit_byte (ldrsb [sp,8]), bl 0x6C214 @0x495C6 con
  key/buffer/cursor. El espejo completo del save (versión+6+15) queda
  pendiente de unidad siguiente (solo cola verificada)."""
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


def slot_of(lit):
    return (0x79EB4 + lit) & 0xFFFFFFFF


# --- 1. prologo de carga 0x49ad0 ---
check("rec2 lit key", u32(0x49BF8), 0xFFFFFB18)
check("rec2 slot key = 0x799cc", slot_of(0xFFFFFB18), 0x799CC)
check("rec2 movs r1,#1", u16(0x49AD2), 0x2101)
t = census([0x6C00E], 0x49AD0, 0x49AE4)
check("rec2 bl exists @0x49ada", t[0x6C00E], [0x49ADA])
check("rec2 movs r0,#0xfa", u16(0x49AE4), 0x20FA)
check("rec2 lsls #2 (0x3e8)", u16(0x49AE6), 0x0080)
check("rec2 blx malloc @0x49ae8",
      struct.unpack("<H", rd(0x49AE8, 2))[0] & 0xF800 == 0xF000
      and struct.unpack("<H", rd(0x49AEA, 2))[0] & 0xD000 == 0xC000, True)
check("rec2 lit buffer", u32(0x49BFC), 0xFFFFF5A8)
check("rec2 slot buffer = 0x7945c", slot_of(0xFFFFF5A8), 0x7945C)
check("rec2 lit cursor", u32(0x49C00), 0xFFFFF5AC)
check("rec2 slot cursor = 0x79460", slot_of(0xFFFFF5AC), 0x79460)
t = census([0x6C220], 0x49AF0, 0x49B06)
check("rec2 bl loadData @0x49afe", t[0x6C220], [0x49AFE])

# --- 2. version s16 y clamp ---
check("rec2 bl fetch_s16 @0x49b06", u16(0x49B06) & 0xF800, 0xF000)
check("rec2 subs r0,#0xd", u16(0x49B0C), 0x380D)
check("rec2 lsls #16", u16(0x49B0E), 0x0400)
check("rec2 lsrs #16", u16(0x49B12), 0x0C00)
check("rec2 strh r0,[r3]", u16(0x49B16), 0x8018)
check("rec2 cmp r0,#0xc8", u16(0x49B18), 0x28C8)
check("rec2 bls", u16(0x49B1A), 0xD901)
check("rec2 movs r2,#1", u16(0x49B1C), 0x2201)
check("rec2 strh r2,[r3]", u16(0x49B1E), 0x801A)
check("rec2 lit tabla version", u32(0x49C08), 0xFFFFF9BC)
check("rec2 slot = 0x79870", slot_of(0xFFFFF9BC), 0x79870)

# --- 3. bucle de 6: sbyte + s16 ---
t = census([0x49A2C, 0x49A50], 0x49B06, 0x49B38)
check("rec2 bl fetch_sbyte @0x49b20", t[0x49A2C], [0x49B20])
check("rec2 strb r0,[r6]", u16(0x49B24), 0x7030)
check("rec2 bl fetch_s16 @0x49b26", 0x49B26 in t[0x49A50], True)
check("rec2 adds r6,#1", u16(0x49B2C), 0x3601)
check("rec2 strh r0,[r3,r5]", u16(0x49B30), 0x5358)
check("rec2 adds r5,#2", u16(0x49B32), 0x3502)
check("rec2 cmp r5,#6", u16(0x49B34), 0x2D06)
check("rec2 bne loop", u16(0x49B36), 0xD1E6)
check("rec2 lit tabla s16", u32(0x49C0C), 0xFFFFF3C4)
check("rec2 slot = 0x79278", slot_of(0xFFFFF3C4), 0x79278)

# --- 4. doble bucle de 15 i32 ---
check("rec2 lit base tabla", u32(0x49C10), 0xFFFFF9B4)
check("rec2 slot = 0x79868", slot_of(0xFFFFF9B4), 0x79868)
check("rec2 adds r3,#0x3c", u16(0x49B3E), 0x333C)
t = census([0x49A94], 0x49B40, 0x49B5C)
check("rec2 bl fetch_i32 @0x49b44", t[0x49A94], [0x49B44])
check("rec2 str r0,[r5,r6]", u16(0x49B48), 0x51A8)
check("rec2 adds r6,#4", u16(0x49B4A), 0x3604)
check("rec2 cmp r6,#0x14", u16(0x49B4C), 0x2E14)
check("rec2 adds r5,#0x14", u16(0x49B52), 0x3514)
check("rec2 cmp r5,r2", u16(0x49B54), 0x4295)
check("rec2 movs r6,#0", u16(0x49B58), 0x2600)

# --- 5. cola del save 0x495a0+ ---
t = census([0x49470, 0x49404, 0x6C214], 0x495A0, 0x495CC)
check("rec2 save bl emit_i32 @0x495a8", t[0x49470], [0x495A8])
check("rec2 save cmp r5,#0xc", u16(0x495AC), 0x2D0C)
check("rec2 save bne loop", u16(0x495AE), 0xD1E2)
check("rec2 save bl emit_byte @0x495b6", t[0x49404], [0x495B6])
check("rec2 save ldrsb [sp,8]", u16(0x495B4), 0x5618)
check("rec2 save bl 0x6c214 @0x495c6", t[0x6C214], [0x495C6])

print(f"u443: {N} checks")
if fails:
    print("FALLAS:", len(fails))
    sys.exit(1)
print("TODO CONFORME")
