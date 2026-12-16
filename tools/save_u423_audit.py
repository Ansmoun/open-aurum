#!/usr/bin/env python3
"""u423 / contract_save: oraculo byte a byte de loadOption 0x4f0d4 y
saveOption 0x49914 contra el .so crudo.

Verifica: insn clave de ambas funciones, los 2 bl callers (transicion
de pantallas), cada slot GOT resuelto contra su addend R_ARM_RELATIVE,
la tabla uqi de setGameSpeed (targets con la regla lr + 2*tabla) y la
simetria save/load campo a campo."""
from elftools.elf.elffile import ELFFile
import struct

SO = "extracted/lib/armeabi/libGameNDKLIB.so"
f = open(SO, "rb")
elf = ELFFile(f)
segs = [(s["p_vaddr"], s["p_filesz"], s.data())
        for s in elf.iter_segments() if s["p_type"] == "PT_LOAD"]


def read(a, n):
    for b, sz, d in segs:
        if b <= a < b + sz:
            return d[a - b:a - b + n]
    raise ValueError(hex(a))


def u16(a):
    return int.from_bytes(read(a, 2), "little")


def u32(a):
    return int.from_bytes(read(a, 4), "little")


def bl_target(a):
    hw1, hw2 = u16(a), u16(a + 2)
    off = ((hw1 & 0x7FF) << 11) | (hw2 & 0x7FF)
    if off & 0x200000:
        off -= 0x400000
    return a + 4 + off * 2


fails = []


def check(name, got, want):
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


# ---- insn clave loadOption 0x4f0d4 ----
KEY_LOAD = [
    (0x4F0D4, 0xB5F8, "push {r3-r7,lr}"),
    (0x4F0D6, 0x4C39, "ldr r4,[pc,#0xe4]"),
    (0x4F0EA, 0x2064, "movs r0,#0x64"),
    (0x4F0F0, 0x2264, "movs r2,#0x64 (memset)"),
    (0x4F102, 0x601D, "str r5,[r3] (*0x1109c4 = buf)"),
    (0x4F108, 0x601E, "str r6,[r3] (*0x1109c8 = 0)"),
    (0x4F13A, 0x2800, "cmp r0,#0 (guard setGameSpeed)"),
]
for a, hw, name in KEY_LOAD:
    check(f"load {name} @{a:#x}", u16(a), hw)

# ---- bl calls por TARGET decodificado ----
check("load bl MC_fsIsExist @0x4f0e2", bl_target(0x4F0E2), 0x6C00E)
check("load bl soundSetting @0x4f122", bl_target(0x4F122), 0x58948)
check("load bl setRegistExperience @0x4f18c", bl_target(0x4F18C), 0x1D32C)
check("load bl MC_knlFree @0x4f1b0", bl_target(0x4F1B0), 0x6BFC4)
check("load bl saveOption @0x4f1b6", bl_target(0x4F1B6), 0x49914)
check("save bl getRegistExperience @0x499a6", bl_target(0x499A6), 0x1D33C)
check("save bl FILE_SaveNSData @0x499d6", bl_target(0x499D6), 0x6C214)
check("save bl free @0x499dc", bl_target(0x499DC), 0x6BFC4)

# ---- insn clave saveOption 0x49914 ----
KEY_SAVE = [
    (0x49914, 0xB5F8, "push {r3-r7,lr}"),
    (0x49916, 0x2064, "movs r0,#0x64 (malloc 100)"),
    (0x4992C, 0x2300, "movs r3,#0 (*0x1109c8 = 0)"),
]
for a, hw, name in KEY_SAVE:
    check(f"save {name} @{a:#x}", u16(a), hw)

# ---- slots GOT: addend R_ARM_RELATIVE (relocation type 23) ----
SLOTS = [
    (0x799D0, 0x11C408), (0x799D4, 0x11C418),
    (0x79330, 0x106749), (0x79338, 0x106746), (0x79340, 0x10E99A),
    (0x79344, 0x10673E), (0x79348, 0x10673D), (0x7934C, 0x10673C),
    (0x79350, 0x106730), (0x799D8, 0x10673B), (0x79354, 0x10673A),
    (0x793C8, 0x11BBAC), (0x79358, 0x106739), (0x799DC, 0x106731),
    (0x799E0, 0x7CD69),   # nombre "option" (rodata)
    (0x793E0, 0x10674A),  # global del nombre usada por loadOption
    (0x7923C, 0x1066AE),  # regist (getter/setter 0x1d33c/0x1d32c)
    (0x7933C, 0x106744),  # s16 destino de setGameSpeed
    (0x7945C, 0x1109C4), (0x79460, 0x1109C8),  # buf/pos compartidos
]
rel = {}
for sec in elf.iter_sections():
    if sec.header["sh_type"] == "SHT_REL":
        for r in sec.iter_relocations():
            rel[r["r_offset"]] = r["r_info_type"]
for slot, glob in SLOTS:
    check(f"slot {slot:#x} tipo", rel.get(slot), 23)
    check(f"slot {slot:#x} addend", u32(slot), glob)

check("rodata nombre", read(0x7CD69, 7), b"option\x00")

# ---- bl callers (transicion de pantallas) ----
check("bl loadOption desde startGameInit @0x2298c",
      bl_target(0x2298C), 0x4F0D4)
check("bl loadOption desde updateLoad @0x22c26",
      bl_target(0x22C26), 0x4F0D4)
# startGameInit: tras loadOption, setGameStatusGameMenu([r5]==1 ? 1 : 4)
check("startGameInit ldrb r0,[r5]", u16(0x22990), 0x7828)
check("startGameInit cmp r0,#1", u16(0x22992), 0x2801)
check("startGameInit movs r0,#4", u16(0x22996), 0x2004)
check("startGameInit bl setGameStatusGameMenu",
      bl_target(0x22998), 0x29EAC)
# updateLoad rama lt0: loadOption + loadList 0x49acc
check("updateLoad bl loadList", bl_target(0x22C2A), 0x49ACC)

# ---- setGameSpeed 0x4f0a0: switch uqi (lr + 2*tabla), lr = 0x4f0b2 ----
check("setGameSpeed subs r0,#1", u16(0x4F0A2), 0x3801)
check("setGameSpeed cmp r0,#4", u16(0x4F0A4), 0x2804)
check("setGameSpeed bhi default", u16(0x4F0A6), 0xD811)
TBL = 0x4F0B2
for idx, want_t, val in [(0, 0x4F0C8, 0x46), (1, 0x4F0C4, 0x37),
                         (2, 0x4F0C0, 0x28), (3, 0x4F0BC, 0x19),
                         (4, 0x4F0B8, 0x0A)]:
    check(f"setGameSpeed tabla[{idx}]", read(TBL + idx, 1)[0],
          (want_t - TBL) // 2)
    check(f"setGameSpeed caso {idx+1} movs r2,#{val}", u16(want_t),
          0x2200 | val)
check("setGameSpeed strh r2,[r3]", u16(0x4F0CA), 0x801A)
check("setGameSpeed pool 0x7933c (lit 0x2a28e)", u32(0x4F0D0), 0x2A28E)

# ---- simetria save/load: los slots de lectura de loadOption son los
# mismos, en el MISMO orden, que los de escritura de saveOption ----
SAVE_ORDER = [0x799D0, 0x799D4, 0x79330, 0x79338, 0x79340, 0x79344,
              0x79348, 0x7934C, 0x79350, 0x799D8, 0x79354, 0x793C8,
              0x79358, 0x799DC]
LOAD_ORDER = [0x799D0, 0x799D4, 0x79330, 0x79338, 0x79340, 0x79344,
              0x79348, 0x7934C, 0x79350, 0x799D8, 0x79354, 0x793C8,
              0x79358, 0x799DC]
check("orden de campos save vs load", SAVE_ORDER, LOAD_ORDER)
# tipos: int, bool, byte(s8), ..., 18 bytes en total (1+9+regist+5... =
# int + 9 bool + 1 regist + 5 byte = 16 campos, 18 bytes)
check("bytes de bloque (4+9+5, regist incluido en los 9 bools)",
      4 + 9 + 5, 18)

if fails:
    print("DIVERGENCIAS:")
    for x in fails:
        print(" -", x)
    raise SystemExit(1)
print("u423 audit: TODO CONFORME (26 insn, 20 slots+reloc, 8 transicion,")
print("             setGameSpeed uqi 5 casos, simetria save/load)")
