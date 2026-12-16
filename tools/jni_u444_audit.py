#!/usr/bin/env python3
"""u444 / contract_jni §22: espejo completo del save del record settings-UI.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Save completo 0x494B4–0x495D2 (push/pop {r4,r5,r6,r7,pc}, sub/add
  sp,#0x1C): índice sbyte en *(slot 0x7927C) @0x494CA, copia de 5 words
  (0x14 B) desde *(slot 0x794A0) a *(slot 0x79868)+idx*0x14 (muls
  #0x14 @0x494D0), malloc 0x3E8 blx 0x1ACB0 @0x494F0, buffer a
  *(*(0x7945C)) @0x494FC y cursor 0 a *(*(0x79460)) @0x49504.
- Serialización espejo del load §21.1: bucle 3× (emit_s16 0x49428 con
  +0xD desde array *(0x79870); emit_byte 0x49404 desde *(0x792A8);
  emit_s16 desde array *(0x79278)); 15 × emit_i32 0x49470 (3 filas × 5,
  base *(0x79868), fila += 0x14, límite base+0x3C); bucle 3×2 i32
  (arrays *(0x79264)/ *(0x79260)); bucle 3×4 i32 con codificación
  +0xC99 (lit 0x0C99), +0x1B0 (adds #0xB1+#0xFF), +0x144 (adds
  #0x45+#0xFF), +0x52C (lit 0x052C) sobre arrays *(0x79268)/
  *(0x7926C)/ *(0x79270)/ *(0x79274); emit_byte final (ldrsb [sp,8] =
  *(0x7927C)); bl 0x6C214 @0x495C6 con (key=*(0x799CC), buffer,
  cursor); free 0x6BFC4. Total 148 B.
- Carga 0x49ACC–0x49BF0 completada: exists==0 (existe) → carga; si no,
  bl 0x494B4 @0x49BEC (persiste el estado actual). Decodificación
  simétrica: −0xC99 (lit 0xFFFFF367), −0x1B0 (subs #0xB1+#0xFF),
  −0x144 (subs #0x45+#0xFF), −0x52C (lit 0xFFFFFAD4); guardia: valor
  decodificado < 0 → bl 0x22850(1) + bl 0x29EAC(0x18) (HIPÓTESIS:
  ruta de corrupción); fetch_sbyte final → *(0x7927C); free.
- Censo: 22 llamadores de 0x494B4 (persistencia global), 2 de
  0x49ACC (0x1D4CC, 0x22C2A).

CORRECCIÓN HONESTA a §21: los pasos 1-2 de §21.1 eran en realidad UN
bucle de 3 iteraciones (paso r5+=2, cmp #6) con 3 fetches por
iteración (s16 con −0xD + clamp → array *(0x79870); sbyte →
*(0x792A8); s16 → array *(0x79278)): el back-edge bne 0x49B36 apunta
al fetch_s16 @0x49B06, no hay "versión" separada ni "bucle de 6". El
espejo del save es 3×(s16+byte+s16) + 15 + 6 + 12 + 1, no
"versión + 6 + 15"."""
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


# --- 1. helpers de emision: slots de stream compartidos ---
check("emit_byte lit buf", u32(0x49420), 0x00030052)
check("emit_byte lit cur", u32(0x49424), 0x0003004E)
check("emit_byte slots 7945c/79460",
      (0x30052 + 0x4940A, 0x3004E + 0x49412), (0x7945C, 0x79460))
check("emit_byte bx lr", u16(0x4941C), 0x4770)
check("emit_s16 push", u16(0x49428), 0xB510)
check("emit_s16 lit buf", u32(0x49450), 0x0003002A)
check("emit_s16 lit cur", u32(0x49454), 0x0003002C)
check("emit_s16 slots 7945c/79460",
      (0x3002A + 0x49432, 0x3002C + 0x49434), (0x7945C, 0x79460))
check("emit_s16 asrs #8", u16(0x49440), 0x1200)
check("emit_s16 adds #2", u16(0x49448), 0x3202)
check("emit_s16 pop", u16(0x4944C), 0xBD10)
check("emit_i32 lit buf", u32(0x494AC), 0x0002FFE2)
check("emit_i32 lit cur", u32(0x494B0), 0x0002FFE4)
check("emit_i32 slots 7945c/79460",
      (0x2FFE2 + 0x4947A, 0x2FFE4 + 0x4947C), (0x7945C, 0x79460))
check("emit_i32 asrs #8", u16(0x4948A), 0x1204)
check("emit_i32 asrs #16", u16(0x49494), 0x1404)
check("emit_i32 lsrs #24", u16(0x4949C), 0x0E00)
check("emit_i32 adds #4", u16(0x494A4), 0x3204)

# --- 2. save 0x494b4: prologo, indice y copia de record ---
check("save push", u16(0x494B4), 0xB5F0)
check("save sub sp,#0x1c", u16(0x494B6), 0xB087)
check("save lit got", u32(0x495D4), 0x000309F0)
check("save r4 = 0x79eb4", 0x309F0 + 0x494C4, 0x79EB4)
check("save add r4,pc", u16(0x494C0), 0x447C)
check("save lit 0x7927c", u32(0x495D8), 0xFFFFF3C8)
check("save slot 0x7927c", slot_of(0xFFFFF3C8), 0x7927C)
check("save lit 0x79868", u32(0x495DC), 0xFFFFF9B4)
check("save slot 0x79868", slot_of(0xFFFFF9B4), 0x79868)
check("save ldrsb idx @0x494ca", u16(0x494CA), 0x56FB)
check("save muls x0x14 @0x494d0", u16(0x494D0), 0x435A)
check("save lit 0x794a0", u32(0x495E0), 0xFFFFF5EC)
check("save slot 0x794a0", slot_of(0xFFFFF5EC), 0x794A0)
check("save blx malloc hw1", u16(0x494F0), 0xF7D1)
hw1, hw2 = u16(0x494F0), u16(0x494F2)
s_ = (hw1 >> 10) & 1
j1 = (hw2 >> 13) & 1
j2 = (hw2 >> 11) & 1
i1 = 1 - (j1 ^ s_)
i2 = 1 - (j2 ^ s_)
off = (s_ << 24) | (i1 << 23) | (i2 << 22) | ((hw1 & 0x3FF) << 12) | \
      ((hw2 & 0x7FF) << 1)
if s_:
    off -= 1 << 25
check("save blx malloc -> 0x1acb0", (0x494F0 + 4 + off) & 0xFFFFFFFF, 0x1ACB0)
check("save lit 0x7945c", u32(0x495E4), 0xFFFFF5A8)
check("save slot 0x7945c", slot_of(0xFFFFF5A8), 0x7945C)
check("save str buffer @0x494fc", u16(0x494FC), 0x6010)
check("save lit 0x79460", u32(0x495E8), 0xFFFFF5AC)
check("save slot 0x79460", slot_of(0xFFFFF5AC), 0x79460)
check("save str cursor=0 @0x49504", u16(0x49504), 0x601D)

# --- 3. save: bucle 3x (s16+0xd, sbyte, s16) ---
check("save lit 0x79870", u32(0x495EC), 0xFFFFF9BC)
check("save slot 0x79870", slot_of(0xFFFFF9BC), 0x79870)
check("save ldr r7 @0x4950c", u16(0x4950C), 0x58E7)
check("save lsls r6,r5,#1 @0x4950e", u16(0x4950E), 0x006E)
check("save ldrh [r7,r6] @0x49510", u16(0x49510), 0x5BB8)
check("save adds #0xd @0x49512", u16(0x49512), 0x300D)
check("save sxth @0x49514", u16(0x49514), 0x0400)
check("save lit 0x792a8", u32(0x495F0), 0xFFFFF3F4)
check("save slot 0x792a8", slot_of(0xFFFFF3F4), 0x792A8)
check("save ldrsb [r3,r5] @0x49520", u16(0x49520), 0x5758)
check("save lit 0x79278", u32(0x495F4), 0xFFFFF3C4)
check("save slot 0x79278", slot_of(0xFFFFF3C4), 0x79278)
check("save ldrsh [r3,r6] @0x4952c", u16(0x4952C), 0x5F98)
check("save adds r5,#1 @0x49528", u16(0x49528), 0x3501)
check("save cmp r5,#3 @0x49532", u16(0x49532), 0x2D03)
check("save bne backedge -> 0x4950e", u16(0x49534) & 0xFF00, 0xD100)
check("save backedge 3x", (0x49534 + 4 + (struct.unpack("<b", struct.pack("<B", u16(0x49534) & 0xFF))[0]) * 2) & 0xFFFFFFFF, 0x4950E)

# --- 4. save: 15 x emit_i32 (3 filas x 5, base 0x79868) ---
check("save ldr r5,[sp,#0xc] @0x49536", u16(0x49536), 0x9D03)
check("save adds r7,r5,#0 @0x49538", u16(0x49538), 0x1C2F)
check("save adds r7,#0x3c @0x4953a", u16(0x4953A), 0x373C)
check("save ldr r0,[r5,r6] @0x4953e", u16(0x4953E), 0x59A8)
check("save adds r6,#4 @0x49540", u16(0x49540), 0x3604)
check("save cmp r6,#0x14 @0x49546", u16(0x49546), 0x2E14)
check("save adds r5,#0x14 @0x4954a", u16(0x4954A), 0x3514)
check("save cmp r5,r7 @0x4954c", u16(0x4954C), 0x42BD)
check("save movs r6,#0 @0x49550", u16(0x49550), 0x2600)

# --- 5. save: bucle 3x2 i32 (arrays 0x79264 / 0x79260) ---
check("save lit 0x79264", u32(0x495F8), 0xFFFFF3B0)
check("save slot 0x79264", slot_of(0xFFFFF3B0), 0x79264)
check("save ldr r0,[r6,r5] @0x4955a", u16(0x4955A), 0x5970)
check("save lit 0x79260", u32(0x495FC), 0xFFFFF3AC)
check("save slot 0x79260", slot_of(0xFFFFF3AC), 0x79260)
check("save ldr r0,[r3,r5] @0x49564", u16(0x49564), 0x5958)
check("save adds r5,#4 @0x49566", u16(0x49566), 0x3504)
check("save cmp r5,#0xc @0x4956c", u16(0x4956C), 0x2D0C)

# --- 6. save: bucle 3x4 i32 con codificacion +const ---
check("save lit 0x79268", u32(0x49600), 0xFFFFF3B4)
check("save slot 0x79268", slot_of(0xFFFFF3B4), 0x79268)
check("save lit +0xc99", u32(0x49604), 0x00000C99)
check("save adds r0,r0,r3 @0x4957a", u16(0x4957A), 0x18C0)
check("save lit 0x7926c", u32(0x49608), 0xFFFFF3B8)
check("save slot 0x7926c", slot_of(0xFFFFF3B8), 0x7926C)
check("save adds #0xb1 @0x49586", u16(0x49586), 0x30B1)
check("save adds #0xff @0x49588", u16(0x49588), 0x30FF)
check("save lit 0x79270", u32(0x4960C), 0xFFFFF3BC)
check("save slot 0x79270", slot_of(0xFFFFF3BC), 0x79270)
check("save adds #0x45 @0x49594", u16(0x49594), 0x3045)
check("save adds #0xff @0x49596", u16(0x49596), 0x30FF)
check("save lit 0x79274", u32(0x49610), 0xFFFFF3C0)
check("save slot 0x79274", slot_of(0xFFFFF3C0), 0x79274)
check("save lit +0x52c", u32(0x49614), 0x0000052C)
check("save ldr r0,[r3,r5] @0x495a2", u16(0x495A2), 0x5958)
check("save adds r5,#4 @0x495a4", u16(0x495A4), 0x3504)
check("save adds r0,r0,r2 @0x495a6", u16(0x495A6), 0x1880)
check("save cmp r5,#0xc @0x495ac", u16(0x495AC), 0x2D0C)

# --- 7. save: byte final, saveData, free, epilogo ---
check("save ldr r3,[sp,#8] @0x495b0", u16(0x495B0), 0x9B02)
check("save ldrsb [r3,#0] @0x495b4", u16(0x495B4), 0x5618)
check("save lit 0x799cc", u32(0x49618), 0xFFFFFB18)
check("save slot key 0x799cc", slot_of(0xFFFFFB18), 0x799CC)
check("save ldr r1,[r2] buffer @0x495c2", u16(0x495C2), 0x6811)
check("save ldr r2,[r3] cursor @0x495c4", u16(0x495C4), 0x681A)
check("save add sp,#0x1c @0x495d0", u16(0x495D0), 0xB007)
check("save pop @0x495d2", u16(0x495D2), 0xBDF0)

t = census([0x47D28, 0x49404, 0x49428, 0x49470, 0x6C214, 0x6BFC4],
           0x494B4, 0x495D2)
check("save bl 0x47d28 @0x494ba", t[0x47D28], [0x494BA])
check("save bl emit_byte", t[0x49404], [0x49522, 0x495B6])
check("save bl emit_s16", t[0x49428], [0x49518, 0x4952E])
check("save bl emit_i32 x7", t[0x49470],
      [0x49542, 0x4955C, 0x49568, 0x4957C, 0x4958A, 0x49598, 0x495A8])
check("save bl saveData @0x495c6", t[0x6C214], [0x495C6])
check("save bl free @0x495cc", t[0x6BFC4], [0x495CC])

# --- 8. load 0x49acc: rama ausente -> save, decodificacion, guardia ---
check("load push", u16(0x49ACC), 0xB5F7)
check("load lit got", u32(0x49BF4), 0x000303DC)
check("load r4 = 0x79eb4", 0x303DC + 0x49AD8, 0x79EB4)
check("load bl exists hw1 @0x49ada", u16(0x49ADA), 0xF022)
check("load beq (existe->carga) @0x49ae0", u16(0x49AE0), 0xD000)
check("load b 0x49bec (ausente->save) @0x49ae2",
      (0x49AE2 + 4 + ((u16(0x49AE2) & 0x7FF) << 1)) & 0xFFFFFFFF, 0x49BEC)
check("load subs #0xd @0x49b0c", u16(0x49B0C), 0x380D)
check("load cmp #0xc8 @0x49b18", u16(0x49B18), 0x28C8)
check("load bls (clamp) @0x49b1a", u16(0x49B1A), 0xD901)
check("load strh 1 @0x49b1e", u16(0x49B1E), 0x801A)
check("load cmp r5,#6 @0x49b34", u16(0x49B34), 0x2D06)
check("load lit -0xc99", u32(0x49C1C), 0xFFFFF367)
check("load adds r0,r0,r3 @0x49b80", u16(0x49B80), 0x18C0)
check("load lit 0x79268", u32(0x49C20), 0xFFFFF3B4)
check("load slot 0x79268", slot_of(0xFFFFF3B4), 0x79268)
check("load subs #0xb1 @0x49b92", u16(0x49B92), 0x38B1)
check("load lit 0x7926c", u32(0x49C24), 0xFFFFF3B8)
check("load slot 0x7926c", slot_of(0xFFFFF3B8), 0x7926C)
check("load lit 0x79270", u32(0x49C28), 0xFFFFF3BC)
check("load slot 0x79270", slot_of(0xFFFFF3BC), 0x79270)
check("load subs #0x45 @0x49baa", u16(0x49BAA), 0x3845)
check("load lit 0x79274", u32(0x49C2C), 0xFFFFF3C0)
check("load slot 0x79274", slot_of(0xFFFFF3C0), 0x79274)
check("load lit -0x52c", u32(0x49C30), 0xFFFFFAD4)
check("load adds r0,r0,r2 @0x49bbe", u16(0x49BBE), 0x1880)
check("load blt guardia @0x49bc4", u16(0x49BC4), 0xDA06)
check("load strb idx *(0x7927c) @0x49be2", u16(0x49BE2), 0x7018)
check("load pop @0x49bf0", u16(0x49BF0), 0xBDF7)

t = census([0x6C00E, 0x6C220, 0x49A50, 0x49A2C, 0x49A94, 0x494B4,
            0x6BFC4, 0x22850, 0x29EAC], 0x49ACC, 0x49BF0)
check("load bl exists", t[0x6C00E], [0x49ADA])
check("load bl loadData @0x49afe", t[0x6C220], [0x49AFE])
check("load bl fetch_s16 (cabeza de bucle 3x)", t[0x49A50], [0x49B06, 0x49B26])
check("load bl fetch_sbyte", t[0x49A2C], [0x49B20, 0x49BDA])
check("load bl fetch_i32 x7", t[0x49A94],
      [0x49B44, 0x49B5E, 0x49B68, 0x49B7A, 0x49B8C, 0x49BA6, 0x49BB4])
check("load bl 0x494b4 (ausente) @0x49bec", t[0x494B4], [0x49BEC])
check("load bl free", t[0x6BFC4], [0x49BE6])
check("load bl 0x22850 (guardia)", t[0x22850], [0x49BC8])
check("load bl 0x29eac (guardia)", t[0x29EAC], [0x49BCE])

# --- 9. censo global de llamadores ---
t = census([0x494B4, 0x49ACC], 0x10000, 0x74000)
check("census llamadores save (22)", len(t[0x494B4]), 22)
check("census save incluye load @0x49bec", 0x49BEC in t[0x494B4], True)
check("census llamadores load", t[0x49ACC], [0x1D4CC, 0x22C2A])

# --- resumen ---
print(f"u444: {N} checks")
if fails:
    print(f"CONFORME PARCIAL: {len(fails)} fallas")
    sys.exit(1)
print("TODO CONFORME")
