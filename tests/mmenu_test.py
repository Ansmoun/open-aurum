#!/usr/bin/env python3
"""Golden de mainMenuKey 0x2a324 + mainMenuTouch 0x2a3d0 (u321): espejo
independiente del asm (teclas -1/-2/-5/-0x10 + 0x30/0x32/0x38/0x35;
touch: 4 cajas (w-0xe2, CY-0x5b+i*0x32, 200, 0x20), zona back
(w-0x24, 4, 0x1f, 0x1f) -> estado 6 + cursor 0, zona gotoFaceBook sin
efecto). Canvas default del port: 480x320 (CY = h/2)."""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/mmenu_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()

from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)
md.skipdata = True

W, H = 480, 320
DEST = [8, 9, 10, 11, 12]


def close_point_to_rect(px, py, x, y, w, h):
    return x <= px <= x + w and y <= py <= y + h


def mirror_key(key, cursor):
    """mainMenuKey 0x2a324 insn a insn. Devuelve (cursor, pending, sfx)."""
    if key == 0:
        return cursor, 0, 0
    if key == -1 or key == 0x32:                 # arriba @0x2a366
        return (3 if cursor == 0 else cursor - 1), 0, 0
    if key == -2 or key == 0x38:                 # abajo @0x2a378
        return (0 if cursor == 3 else cursor + 1), 0, 0
    if key == -0x10 or key == 0x30:              # back @0x2a3b2
        return cursor, 6, 0
    if key == -5 or key == 0x35:                 # confirmar @0x2a390
        return cursor, (DEST[cursor] if cursor <= 4 else 0), 1
    return cursor, 0, 0


def mirror_touch(tx, ty, cursor):
    """mainMenuTouch 0x2a3d0 insn a insn. Devuelve (cursor, pending, sfx)."""
    y = H // 2 - 0x5B
    for i in range(4):
        if close_point_to_rect(tx, ty, W - 0xE2, y, 200, 0x20):
            return i, DEST[i], 1
        y += 0x32
    if close_point_to_rect(tx, ty, W - 0x24, 4, 0x1F, 0x1F):
        return 0, 6, 0                           # zona back @0x2a448
    return cursor, 0, 0                          # gotoFaceBook: sin efecto


KEYS = [-1, -2, -5, -0x10, 0x30, 0x32, 0x38, 0x35, 0, 7]
PTS = [(354, 85), (354, 117), (354, 149), (354, 181), (100, 100),
       (459, 19), (30, 290), (254, 69), (453, 34), (476, 35)]


def main():
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
         os.path.join(ROOT, "tests", "mmenu_golden.c"),
         os.path.join(SRC, "mainmenu.c"), os.path.join(SRC, "grp.c"),
         os.path.join(SRC, "openimgs.c"), os.path.join(SRC, "raster.c"),
         os.path.join(SRC, "rng.c"), os.path.join(SRC, "uitext.c"),
         os.path.join(SRC, "datfile.c"), os.path.join(SRC, "atlas.c"), os.path.join(SRC, "strtable.c"),
         "-o", BIN, "-lm"],
        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    r = subprocess.run([BIN], capture_output=True, text=True)
    assert r.returncode == 0, r.stderr or r.stdout

    lines = r.stdout.strip().splitlines()
    checks = 0
    for i, line in enumerate(lines[:len(KEYS)]):
        tag, key, cur, pend, sfx = line.split()
        assert tag == "K"
        ec, ep, es = mirror_key(int(key), i % 4)
        assert (int(cur), int(pend), int(sfx)) == (ec, ep, es), \
            (key, cur, pend, sfx, ec, ep, es)
        checks += 1
    for i, line in enumerate(lines[len(KEYS):]):
        tag, tx, ty, cur, pend, sfx = line.split()
        assert tag == "T"
        ec, ep, es = mirror_touch(int(tx), int(ty), 2)
        assert (int(cur), int(pend), int(sfx)) == (ec, ep, es), \
            (tx, ty, cur, pend, sfx, ec, ep, es)
        checks += 1
    assert checks == len(KEYS) + len(PTS), checks

    # ------------------------------------- drawMainMenu 0x29338 (u328)
    # Espejo capstone insn a insn: geometria SCRWIDTH/CY, loop x4,
    # color 0xded7de, claves "KEY_STR_0..4" (la 5a preparada y nunca
    # dibujada), flag drawCancelButton, icono Facebook (omitido en port).
    code = elf.read(0x29338, 276)
    insns = {ins.address: ins for ins in md.disasm(code, 0x29338)}

    def mnem(addr, m, ops=None):
        nonlocal checks
        ins = insns[addr]
        assert ins.mnemonic == m, (hex(addr), ins.mnemonic, ins.op_str)
        if ops is not None:
            assert ins.op_str == ops, (hex(addr), ins.op_str)
        checks += 1

    # GOT slots: x = *(GOT 0x791F8) - 0xe2 ; y0 = *(GOT 0x79214) - 0x5b
    assert struct.unpack("<I", elf.read(0x29438, 4))[0] == 0x4FE46
    assert struct.unpack("<I", elf.read(0x2943C, 4))[0] == 0x4FE50
    assert elf.word(0x4FE46 + 0x293B2) == 0x1EC190, "SCRWIDTH"  # x = -0xe2
    assert elf.word(0x4FE50 + 0x293C4) == 0x1EC184, "CY"        # y0 = -0x5b
    checks += 4
    mnem(0x293BA, "subs", "r3, #0xe2")
    mnem(0x293CA, "subs", "r4, #0x5b")

    # 5 structs de 0x20 en stack: "KEY_" + "STR_" + id 0x30..0x34
    assert struct.unpack("<I", elf.read(0x29430, 4))[0] == 0x5F59454B
    assert struct.unpack("<I", elf.read(0x29434, 4))[0] == 0x5F525453
    for i, off in enumerate((0x2934A, 0x2935C, 0x2936E, 0x29380, 0x29392)):
        mnem(off, "movs", f"r3, #0x3{i}")
    mnem(0x293E0, "lsls", "r0, r5, #5")     # stride 0x20
    checks += 2

    # GL_SetFontType(3) antes del loop, (1) despues
    mnem(0x293AC, "movs", "r0, #3")
    mnem(0x293C6, "bl", None)
    assert insns[0x293C6].op_str.startswith("#0x6c278")
    mnem(0x293FC, "movs", "r0, #1")
    mnem(0x293FE, "bl", None)
    assert insns[0x293FE].op_str.startswith("#0x6c278")

    # loop x4 (cmp r5,#4), step 0x32
    mnem(0x293F6, "adds", "r4, #0x32")
    mnem(0x293F8, "cmp", "r5, #4")
    mnem(0x293FA, "bne", None)
    assert insns[0x293FA].op_str.startswith("#0x293cc")

    # drawGameUIWidthBox 0x61964(r0=x, r1=y, r2=0xc8, r3=0, [sp]=0xf)
    mnem(0x293CE, "movs", "r2, #0xc8")
    mnem(0x293B4, "movs", "r7, #0xf")
    mnem(0x293D6, "bl", None)
    assert insns[0x293D6].op_str.startswith("#0x61964")

    # GRP_SetColor 0x69228(0xded7de)
    assert struct.unpack("<I", elf.read(0x29440, 4))[0] == 0xDED7DE
    mnem(0x293DC, "bl", None)
    assert insns[0x293DC].op_str.startswith("#0x69228")

    # GL_DrawString 0x6c414(clave, x=SCRWIDTH-0x7e, y=y+0x10, align 4)
    mnem(0x293EA, "subs", "r1, #0x7e")
    mnem(0x293EC, "adds", "r2, #0x10")
    mnem(0x293EE, "movs", "r3, #4")
    mnem(0x293F2, "bl", None)
    assert insns[0x293F2].op_str.startswith("#0x6c414")

    # flag sub_691b4 = *(u8*)m_bTouchPhone 0x1d640c -> drawCancelButton
    assert elf.word(0x79DD8) == 0x1D640C, "m_bTouchPhone"
    mnem(0x293A4, "bl", None)
    assert insns[0x293A4].op_str.startswith("#0x691b4")
    mnem(0x29404, "cmp", "r3, #0")
    mnem(0x29406, "beq", None)
    mnem(0x29408, "bl", None)
    assert insns[0x29408].op_str.startswith("#0x60bdc")

    # icono Facebook: GRP_DrawImage(*(gameOpenImg 0x11c798 + 0x18), 0x28,
    #                               SCRHEIGHT - 0x28, 4)  (omitido en port)
    assert struct.unpack("<I", elf.read(0x29444, 4))[0] == 0x50250
    assert struct.unpack("<I", elf.read(0x29448, 4))[0] == 0x4FDE4
    assert elf.word(0x50250 + 0x29414) == 0x11C798, "gameOpenImg"
    assert elf.word(0x4FDE4 + 0x2941C) == 0x1EC18C, "SCRHEIGHT"
    mnem(0x29414, "ldr", "r0, [r3, #0x18]")
    mnem(0x2940E, "movs", "r1, #0x28")
    mnem(0x29422, "subs", "r2, #0x28")
    mnem(0x29424, "movs", "r3, #4")
    mnem(0x29426, "bl", None)
    assert insns[0x29426].op_str.startswith("#0x6964a")
    checks += 10

    print(f"OK {checks} checks")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
