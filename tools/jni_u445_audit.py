#!/usr/bin/env python3
"""u445 / contract_jni §23: records shareGData y joypadData.

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Helper acumulador 0x49CD0–0x49CE6: r3 = *(lit 0x2F72A+pc → 0x79400);
  *P += r0; clamp a 0x3E8 (1000) si excede (movs #0xFA + lsls #2).
- Save shareGData 0x49CEC–0x49D28 (1 llamador 0x4CE64): malloc 0x3E8
  blx 0x1ACB0 @0x49CF2; cursor = 4 (*(*(0x79460))); buffer a
  *(*(0x7945C)); emit_i32 0x49470 del acumulador [*(0x79400)]
  @0x49D12; saveData 0x6C214 @0x49D1E con key 0x76EA8 (lit
  0x2D188+pc), buffer, cursor; free 0x6BFC4. Record: 4 B reservados +
  1 i32.
- Save joypadData 0x49D3C–0x49E1A (5 llamadores: 0x4273C, 0x49E62,
  0x49FAA, 0x49FFA, 0x5039E): malloc 0x3E8; cursor = 4; 24 × emit_i32
  0x49470 desenrollados desde struct *(slot 0x796D4) (lit
  0x2F980+pc), offsets 0x00–0x5C; memcpy 0x1AD04 de 16 B desde
  *(slot 0x799E4) (lit 0x2FBEA+pc) al buffer+cursor; cursor += 0x10;
  saveData @0x49E0E con key 0x76EB3 (lit 0x2D0A3+pc); free.
- Load joypadData 0x49E30–0x49F3E (4 llamadores: 0x42742, 0x49F6A,
  0x49FBE, 0x4FB46): key = 0x76EB3 (lit 0x2D077+pc, dirección
  directa); exists 0x6C00E @0x49E3C; existe → malloc 0x3E8, cursor 4,
  loadData 0x6C220 @0x49E88, 24 × fetch_i32 0x49A94 a struct
  *(0x796D4), memcpy 16 B inverso a *(0x799E4), cursor += 0x10, free,
  retorna 1; ausente → bl 0x47D28 @0x49E4A, init del blob: 3 words
  desde *(slot 0x794A0) + word 1 a *(0x799E4), bl 0x49D3C @0x49E62
  (persiste defaults), retorna 0."""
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


def blx_target(a):
    hw1, hw2 = u16(a), u16(a + 2)
    s_ = (hw1 >> 10) & 1
    j1 = (hw2 >> 13) & 1
    j2 = (hw2 >> 11) & 1
    i1 = 1 - (j1 ^ s_)
    i2 = 1 - (j2 ^ s_)
    off = (s_ << 24) | (i1 << 23) | (i2 << 22) | ((hw1 & 0x3FF) << 12) | \
          ((hw2 & 0x7FF) << 1)
    if s_:
        off -= 1 << 25
    return ((a + 4) & ~3) + off


def b_target(a):
    return (a + 4 + (struct.unpack("<b", struct.pack("<B", u16(a) & 0xFF))[0]) * 2) & 0xFFFFFFFF


def bcc_target(a):
    return (a + 4 + (struct.unpack("<b", struct.pack("<B", u16(a) & 0xFF))[0]) * 2) & 0xFFFFFFFF


# --- 1. helper acumulador 0x49cd0 ---
check("helper lit 0x79400", u32(0x49CE8), 0x0002F72A)
check("helper pc-base", 0x2F72A + 0x49CD6, 0x79400)
check("helper add r3,pc", u16(0x49CD2), 0x447B)
check("helper ldr r3,[r3]", u16(0x49CD4), 0x681B)
check("helper adds r0,r0,r2", u16(0x49CD8), 0x1880)
check("helper movs r2,#0xfa", u16(0x49CDA), 0x22FA)
check("helper str r0,[r3]", u16(0x49CDC), 0x6018)
check("helper lsls r2,#2 (0x3e8)", u16(0x49CDE), 0x0092)
check("helper cmp r0,r2", u16(0x49CE0), 0x4290)
check("helper ble", u16(0x49CE2), 0xDD00)
check("helper clamp str r2,[r3]", u16(0x49CE4), 0x601A)
check("helper bx lr", u16(0x49CE6), 0x4770)

# --- 2. save shareGData 0x49cec ---
check("A push", u16(0x49CEC), 0xB570)
check("A movs #0xfa", u16(0x49CEE), 0x20FA)
check("A lsls #2 (0x3e8)", u16(0x49CF0), 0x0080)
check("A blx malloc hw1", u16(0x49CF2), 0xF7D0)
check("A blx malloc -> 0x1acb0", blx_target(0x49CF2), 0x1ACB0)
check("A lit 0x79460", u32(0x49D2C), 0x0002F760)
check("A pc-base 79460", 0x2F760 + 0x49D00, 0x79460)
check("A lit 0x7945c", u32(0x49D30), 0x0002F758)
check("A pc-base 7945c", 0x2F758 + 0x49D04, 0x7945C)
check("A lit 0x79400", u32(0x49D34), 0x0002F6F0)
check("A pc-base 79400", 0x2F6F0 + 0x49D10, 0x79400)
check("A lit key 0x76ea8", u32(0x49D38), 0x0002D188)
check("A pc-base key", 0x2D188 + 0x49D20, 0x76EA8)
check("A str cursor=4", u16(0x49D04), 0x602B)
check("A adds r6,r0,#0", u16(0x49D08), 0x1C06)
check("A str buffer", u16(0x49D0A), 0x6020)
check("A ldr r0,[r3]", u16(0x49D10), 0x6818)
check("A ldr r2,[r5] cursor", u16(0x49D18), 0x682A)
check("A ldr r1,[r4] buffer", u16(0x49D1A), 0x6821)
check("A add r0,pc", u16(0x49D1C), 0x4478)
check("A adds r0,r6,#0", u16(0x49D22), 0x1C30)
check("A pop", u16(0x49D28), 0xBD70)
t = census([0x49470, 0x6C214, 0x6BFC4], 0x49CEC, 0x49D28)
check("A bl emit_i32 @0x49d12", t[0x49470], [0x49D12])
check("A bl saveData @0x49d1e", t[0x6C214], [0x49D1E])
check("A bl free @0x49d24", t[0x6BFC4], [0x49D24])

# --- 3. save joypadData 0x49d3c ---
check("B push", u16(0x49D3C), 0xB5F8)
check("B lit 0x7945c", u32(0x49E1C), 0x0002F70C)
check("B pc-base 7945c", 0x2F70C + 0x49D50, 0x7945C)
check("B lit 0x79460", u32(0x49E20), 0x0002F70E)
check("B pc-base 79460", 0x2F70E + 0x49D52, 0x79460)
check("B lit 0x796d4", u32(0x49E24), 0x0002F980)
check("B pc-base 796d4", 0x2F980 + 0x49D54, 0x796D4)
check("B movs r3,#4", u16(0x49D58), 0x2304)
check("B str cursor=4", u16(0x49D5A), 0x602B)
check("B adds r7,r0,#0", u16(0x49D5C), 0x1C07)
check("B str buffer", u16(0x49D5E), 0x6030)
check("B ldr r0,[r4] primer word", u16(0x49D60), 0x6820)
check("B last ldr r0,[r4,#0x5c]", u16(0x49DEA), 0x6DE0)
check("B lit blob 0x799e4", u32(0x49E28), 0x0002FBEA)
check("B pc-base blob", 0x2FBEA + 0x49DFA, 0x799E4)
check("B ldr r3,[r5] cursor", u16(0x49DF2), 0x682B)
check("B ldr r0,[r6] buffer", u16(0x49DF4), 0x6830)
check("B ldr r1,[r1] blob", u16(0x49DF8), 0x6809)
check("B adds r0,r0,r3", u16(0x49DFA), 0x18C0)
check("B movs r2,#0x10", u16(0x49DFC), 0x2210)
check("B blx memcpy -> 0x1ad04", blx_target(0x49DFE), 0x1AD04)
check("B ldr r2,[r5]", u16(0x49E02), 0x682A)
check("B lit key 0x76eb3", u32(0x49E2C), 0x0002D0A3)
check("B pc-base key", 0x2D0A3 + 0x49E10, 0x76EB3)
check("B adds r2,#0x10", u16(0x49E08), 0x3210)
check("B str cursor+0x10", u16(0x49E0A), 0x602A)
check("B add r0,pc", u16(0x49E0C), 0x4478)
check("B movs r0,#1", u16(0x49E18), 0x2001)
check("B pop", u16(0x49E1A), 0xBDF8)
t = census([0x49470, 0x6C214, 0x6BFC4], 0x49D3C, 0x49E1A)
check("B bl emit_i32 x24", t[0x49470],
      [0x49D62 + 6 * i for i in range(24)])
check("B bl saveData @0x49e0e", t[0x6C214], [0x49E0E])
check("B bl free @0x49e14", t[0x6BFC4], [0x49E14])

# --- 4. load joypadData 0x49e30 ---
check("C push", u16(0x49E30), 0xB5F7)
check("C lit key 0x76eb3", u32(0x49F40), 0x0002D077)
check("C pc-base key", 0x2D077 + 0x49E3C, 0x76EB3)
check("C add r6,pc", u16(0x49E38), 0x447E)
check("C lit blob slot 0x799e4", u32(0x49F48), 0xFFFFFB30)
check("C slot blob", (0x79EB4 + 0xFFFFFB30) & 0xFFFFFFFF, 0x799E4)
check("C ldr r5,[r4,r3]", u16(0x49E44), 0x58E5)
check("C beq existe -> 0x49e6a", bcc_target(0x49E48), 0x49E6A)
check("C bl 0x47d28 (ausente)", u16(0x49E4A), 0xF7FD)
check("C lit 0x794a0", u32(0x49F4C), 0xFFFFF5EC)
check("C slot 0x794a0", (0x79EB4 + 0xFFFFF5EC) & 0xFFFFFFFF, 0x794A0)
check("C ldr r2,[r3] w0", u16(0x49E52), 0x681A)
check("C str r2,[r5] w0", u16(0x49E54), 0x602A)
check("C ldr r2,[r3,#4] w1", u16(0x49E56), 0x685A)
check("C ldr r3,[r3,#8] w2", u16(0x49E58), 0x689B)
check("C str r2,[r5,#4]", u16(0x49E5A), 0x606A)
check("C str r3,[r5,#8]", u16(0x49E5C), 0x60AB)
check("C movs r3,#1", u16(0x49E5E), 0x2301)
check("C str r3,[r5,#0xc] w3=1", u16(0x49E60), 0x60EB)
check("C movs r0,#0", u16(0x49E66), 0x2000)
check("C b pop", u16(0x49E68), 0xE068)
check("C b -> 0x49f3c", b_target(0x49E68), 0x49F3C)
check("C movs r0,#0xfa", u16(0x49E6A), 0x20FA)
check("C lsls #2", u16(0x49E6C), 0x0080)
check("C blx malloc -> 0x1acb0", blx_target(0x49E6E), 0x1ACB0)
check("C lit 0x7945c", u32(0x49F50), 0xFFFFF5A8)
check("C slot 0x7945c", (0x79EB4 + 0xFFFFF5A8) & 0xFFFFFFFF, 0x7945C)
check("C str r0,[sp]", u16(0x49E74), 0x9000)
check("C ldr r1,[sp]", u16(0x49E76), 0x9900)
check("C str buffer", u16(0x49E7A), 0x6018)
check("C str r3,[sp,#4]", u16(0x49E7C), 0x9301)
check("C lit 0x79460", u32(0x49F54), 0xFFFFF5AC)
check("C slot 0x79460", (0x79EB4 + 0xFFFFF5AC) & 0xFFFFFFFF, 0x79460)
check("C ldr r7,[r4,r3]", u16(0x49E82), 0x58E7)
check("C movs r3,#4", u16(0x49E84), 0x2304)
check("C str cursor=4", u16(0x49E86), 0x603B)
check("C lit 0x796d4", u32(0x49F58), 0xFFFFF820)
check("C slot 0x796d4", (0x79EB4 + 0xFFFFF820) & 0xFFFFFFFF, 0x796D4)
check("C ldr r4,[r4,r3]", u16(0x49E92), 0x58E4)
check("C str first [r4]", u16(0x49E94), 0x6020)
check("C last str [r4,#0x5c]", u16(0x49F20), 0x65E0)
check("C ldr r2,[sp,#4]", u16(0x49F1E), 0x9A01)
check("C ldr r4,[r7] cursor", u16(0x49F22), 0x683C)
check("C ldr r1,[r2] buffer", u16(0x49F24), 0x6811)
check("C adds r0,r5,#0 blob", u16(0x49F26), 0x1C28)
check("C movs r2,#0x10", u16(0x49F28), 0x2210)
check("C adds r1,r1,r4", u16(0x49F2A), 0x1909)
check("C adds r4,#0x10", u16(0x49F2C), 0x3410)
check("C blx memcpy -> 0x1ad04", blx_target(0x49F2E), 0x1AD04)
check("C ldr r0,[sp]", u16(0x49F32), 0x9800)
check("C str cursor+0x10", u16(0x49F34), 0x603C)
check("C movs r0,#1", u16(0x49F3A), 0x2001)
check("C pop", u16(0x49F3C), 0xBDFE)
t = census([0x6C00E, 0x6C220, 0x49A94, 0x49D3C, 0x47D28, 0x6BFC4],
           0x49E30, 0x49F3E)
check("C bl exists @0x49e3c", t[0x6C00E], [0x49E3C])
check("C bl 0x47d28 @0x49e4a", t[0x47D28], [0x49E4A])
check("C bl 0x49d3c (ausente) @0x49e62", t[0x49D3C], [0x49E62])
check("C bl loadData @0x49e88", t[0x6C220], [0x49E88])
check("C bl fetch_i32 x24", t[0x49A94],
      [0x49E8C] + [0x49E96 + 6 * i for i in range(23)])
check("C bl free @0x49f36", t[0x6BFC4], [0x49F36])

# --- 5. censo global de llamadores ---
t = census([0x49CEC, 0x49D3C, 0x49E30, 0x49CD0], 0x10000, 0x74000)
check("census llamadores shareGData save", t[0x49CEC], [0x4CE64])
check("census llamadores joypad save (5)", t[0x49D3C],
      [0x4273C, 0x49E62, 0x49FAA, 0x49FFA, 0x5039E])
check("census llamadores joypad load (4)", t[0x49E30],
      [0x42742, 0x49F6A, 0x49FBE, 0x4FB46])

# --- resumen ---
print(f"u445: {N} checks")
if fails:
    print(f"CONFORME PARCIAL: {len(fails)} fallas")
    sys.exit(1)
print("TODO CONFORME")
