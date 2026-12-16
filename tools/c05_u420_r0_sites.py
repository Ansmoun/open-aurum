#!/usr/bin/env python3
"""u420 / c05 §99: valor exacto de r0 (id de pantalla) en cada site nuevo de
bl setGameStatusGameMenu 0x29EAD del re-censo §98.6 (39 bl / 32 fns).
Lee insn a insn con capstone Thumb sobre extracted/lib/armeabi/libGameNDKLIB.so.
"""
import sys
from elftools.elf.elffile import ELFFile
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB

SO = "extracted/lib/armeabi/libGameNDKLIB.so"
TARGET = 0x29EAD

# sites nuevos de §98.6 (site, función que encierra)
SITES = [
    (0x2A18A, "rankingInfoTouch+0x52"),
    (0x2A210, "mainMenuHelpKey+0x64"),
    (0x2A2F4, "mainMenuHelpTouch+0xBC"),
    (0x2A3B4, "mainMenuKey+0x90"),
    (0x2A432, "mainMenuTouch+0x62"),
    (0x2A462, "mainMenuTouch+0x92"),
    (0x2A4C4, "gameTitleKey+0x18"),
    (0x2A4E2, "gameTitleTouch+0x12"),
    (0x2A7BE, "drawPublishLogo+0x2D6"),
    (0x2A84A, "drawViolence+0x5A"),
    (0x2B450, "loadGameTouch+0xB4"),
    (0x2B4EE, "newGameTouch+0x5E"),
    (0x2B542, "newGameTouch+0xB2"),
    (0x2B62E, "loadGameKey+0xAE"),
    (0x2B6F0, "newGameKey+0x88"),
    (0x2B71C, "newGameKey+0xB4"),
    (0x2D3FA, "changeInGameMenu+0x84A"),
    (0x2D78A, "optionDataKey+0x12A"),
    (0x33D78, "inGameMenuQuestBookTouch+0x124"),
    (0x3A90C, "selectHeroTouch+0x15C"),
    (0x3AA3E, "selectWeaponKey+0x106"),
    (0x40DB0, "openPaint+0xE4"),
    (0x40FAA, "openPaint+0x2DE"),
    (0x49BCE, "loadList+0x102"),
    (0x4D634, "loadTempGemFile+0x5C"),
    (0x4D6CA, "shareLoadData+0x62"),
    (0x4DB9A, "loadData+0x1EA"),
    (0x4DBC6, "loadData+0x216"),
]

f = open(SO, "rb")
elf = ELFFile(f)
segs = []
for seg in elf.iter_segments():
    if seg["p_type"] == "PT_LOAD":
        segs.append((seg["p_vaddr"], seg["p_filesz"], seg.data()))

def read(addr, n):
    for base, size, data in segs:
        if base <= addr < base + size:
            off = addr - base
            chunk = data[off:off + n]
            if len(chunk) < n:
                chunk += b"\x00" * (n - len(chunk))
            return chunk
    raise ValueError(f"addr {addr:#x} fuera de PT_LOAD")

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.detail = False

def dis(addr, n):
    ins = []
    for i in md.disasm(read(addr, n), addr):
        ins.append(i)
    return ins

def bl_target(site):
    code = read(site, 4)
    hw1 = int.from_bytes(code[0:2], "little")
    hw2 = int.from_bytes(code[2:4], "little")
    if (hw1 & 0xF800) != 0xF000 or (hw2 & 0xF800) != 0xF800:
        return None
    s = (hw1 >> 10) & 1
    imm10 = hw1 & 0x3FF
    j1 = (hw2 >> 13) & 1
    j2 = (hw2 >> 11) & 1
    imm11 = hw2 & 0x7FF
    i1 = (~(j1 ^ s)) & 1
    i2 = (~(j2 ^ s)) & 1
    off = (s << 24) | (i1 << 23) | (i2 << 22) | (imm10 << 12) | (imm11 << 1)
    if s:
        off -= 1 << 25
    pc = site + 4
    return (pc + off) & 0xFFFFFFFF

def r0_setup(site):
    """Última escritura de r0 en las ~14 insn previas al bl; devuelve (addr, texto)."""
    ins = dis(site - 0x38, 0x38)
    for i in reversed(ins):
        m = i.mnemonic
        # writes r0 as first operand (registro completo), no r0-likes
        ops = i.op_str.split(", ")
        if ops and ops[0] == "r0" and m not in ("cmp", "cmn", "tst", "teq", "b", "bl", "blx", "cbz", "cbnz", "str", "strb", "strh"):
            return i.address, f"{m} {i.op_str}"
    return None, None

results = []
for site, fn in SITES:
    tgt = bl_target(site)
    ok = (tgt == TARGET)
    a, txt = r0_setup(site)
    # contexto: 4 insn previas a la escritura de r0 + la propia bl
    ctx = dis(site - 0x14, 0x14 + 4)
    ctxtxt = "; ".join(f"{i.address:#x}:{i.mnemonic} {i.op_str}" for i in ctx)
    results.append((site, fn, tgt, ok, a, txt, ctxtxt))

for site, fn, tgt, ok, a, txt, ctxtxt in results:
    print(f"== {site:#06x} {fn}  bl-> {tgt:#x} {'OK' if ok else 'MISMATCH'}")
    print(f"   r0 <- {txt}" if a else "   r0 <- ??? (no hallado en ventana)")
    print(f"   ctx: {ctxtxt}")
