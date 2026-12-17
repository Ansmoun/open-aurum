#!/usr/bin/env python3
"""Golden de DUNGEONS ESPECIALES (u-BM5.78): drawPowerDungeonMenu
@0x403c4 + drawSetDungeonMenu @0x40254 + powerDungeonMenuTouch @0x4000c
+ setDungeonMenuTouch @0x400e0 (GEMELAS) + saveUseFreePowerDungeon
@0x49fd8 + freePigDungeonInfo @0x261dc.

Espejo Python INDEPENDIENTE del port port/src/zone.c: replica el ASM
insn a insn (trazado capstone fresco; erratas §7.16.1/§7.16.5 y
removeQuestReceiveData(0xa5) de §7.16 corregidas, ver port/src/zone.h)
y compara la linea inv= (log de tokens en orden de llamada) y las
lineas ft=/st= (estado final) contra tests/zone_dmenu_golden.c en 2
configs (cc base + ASAN+UBSan).

Tokens (emitidos por el port en el campo log): D=drawDarkBackground
bl 0x401b4, U=drawGameUIBox bl 0x61670, c=GRP_SetColor bl 0x69228,
F=GL_SetFontType bl 0x6c278, d=GL_DrawString bl 0x6c414, T=drawSimpleText
bl 0x622ac, B=GRP_DrawBox bl 0x69468, W=drawGameUIWidthBox bl 0x61964,
X=drawCancelButton bl 0x60bdc, E=getTouchEvent bl 0x22e24, R=readyTouchPress
bl 0x22d60 (retorno), P=setPopupInfo bl 0x2b334, S=setGamePlayStatus
bl 0x22850, G=setGameStatusGamePlaying bl 0x4a8c4, L=play bl 0x58a20,
t=getCurrentTime bl 0x47d28, s=saveJoypad2File bl 0x49d3c, u=setUnitStatus
bl 0x58df0, q=removeQuestReceiveData bl 0x46ca4 (0xa5), e=endEvenPlayTime
bl 0x261c8, m=setGameStatusGameMenu bl 0x29e14.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")

checks = 0

CX, CY, SCRW = 500, 300, 480
CT = [111, 222, 333]
MAPSRC, POSX, POSY = 0x1234, 0x5A5A, 0x6B6B
LOC = {"KEY_STR_60": "P%d", "KEY_STR_1540": "K1540"}


def s8(v):
    return ((v & 0xff) ^ 0x80) - 0x80 if (v & 0xff) > 0x7f else v & 0xff


def mirror_draw(titulo, cuerpo, pie, w_pie, a3d, a3c, inv):
    """Esqueleto común de los 2 draws (0x403c4 / 0x40254)."""
    inv.append("D")
    inv.append("U%d,%d,%d,%d,0,0" % (CX - 0x8C, CY - 0x78, 0x118, 0xF0))
    inv.append("c%d" % 0xDED7DE)
    inv.append("F3")
    inv.append("d[%s]%d,%d,1" % (titulo, CX, CY - 0x6E))
    inv.append("F1")
    inv.append("T[%s]%d,%d,%d,2,0,%d" % (cuerpo, CX - 0x6E, CY - 0x50,
                                         0xDC, 0xC9AB76))
    inv.append("F2")
    inv.append("c%d" % 0xAAAAAA)
    inv.append("B%d,%d,%d,%d,0,2" % (CX - 0x6E, CY + 0xF, 0xDC, 0x32))
    inv.append("c%d" % 0xC9AB76)
    line1 = LOC["KEY_STR_60"] % s8(a3d)
    inv.append("d[%s]%d,%d,1" % (line1, CX, CY + 0x14))
    line2 = "%s: %d" % (LOC["KEY_STR_1540"], s8(a3c))
    inv.append("d[%s]%d,%d,1" % (line2, CX, CY + 0x28))
    inv.append("W%d,%d,%d,1,15" % (CX, CY + 0x4B, w_pie))
    inv.append("c%d" % 0xDED7DE)
    inv.append("F3")
    inv.append("d[%s]%d,%d,1" % (pie, CX, CY + 0x50))
    inv.append("F2")
    inv.append("X")


def mirror_touch(rtp, t0, t4, a3d, a3c, hit, inv):
    """powerDungeonMenuTouch / setDungeonMenuTouch (gemelas)."""
    inv.append("E")
    inv.append("R%d" % rtp)
    if rtp != 0:
        return
    if hit == 1:
        v = s8(a3d)
        if v > 0:
            inv.append("P0,-1,[KEY_STR_61],%d,-1,4" % 0xFFF9D7)
        elif s8(a3c) > 0:
            inv.append("P0,-1,[KEY_STR_62],%d,-1,4" % 0xFFF9D7)
        else:
            inv.append("P0,-1,[KEY_STR_63],%d,-1,4" % 0xFFF9D7)
    elif hit == 2:
        inv.append("S2")
        inv.append("G1")
        inv.append("L27,35")


def mirror_saveuse(inv):
    """saveUseFreePowerDungeon @0x49fd8 (ERRATA §7.16.5: la fuente de
    la copia es 0x10fff0 current_time, no questData)."""
    inv.append("t")
    inv.append("s")
    return "ft=%d,%d,%d,0" % (CT[0], CT[1], CT[2])


def mirror_freepig(inv):
    """freePigDungeonInfo @0x261dc (ERRATA §7.16: q = 0xa5 = 165)."""
    inv.append("u")
    inv.append("q165")
    inv.append("e")
    inv.append("m0")
    inv.append("p2")
    inv.append("g0")
    return "st=%d,%d,%d,0,0,%d" % (MAPSRC, POSX, POSY, 0xA5)


TOUCH_CASES = [(0, 436, 370, 3, -4, 1),
               (1, 0, 0, 0, 0, 0),
               (0, 0, 0, 0, 0, 1),
               (0, 0, 0, 0, 2, 1),
               (0, 0, 0, 3, 0, 2)]

RUNS = ([["power"], ["setd"]] +
        [["touch", str(r), str(t0), str(t4), str(a3d), str(a3c),
          str(hit)] for r, t0, t4, a3d, a3c, hit in TOUCH_CASES] +
        [["saveuse"], ["freepig"]])


def expected(run):
    inv = []
    if run[0] == "power":
        mirror_draw("KEY_STR_242", "KEY_STR_58", "KEY_STR_59", 0xC8,
                    3, -4, inv)
        return ("".join(inv), None)
    if run[0] == "setd":
        mirror_draw("KEY_STR_2046", "KEY_STR_2047", "KEY_STR_2048",
                    0xF0, 3, -4, inv)
        return ("".join(inv), None)
    if run[0] == "touch":
        inv1, inv2 = [], []
        mirror_touch(*[int(v) for v in run[1:]], inv1)
        mirror_touch(*[int(v) for v in run[1:]], inv2)
        return ("".join(inv1) + "".join(inv2), None)
    if run[0] == "saveuse":
        st = mirror_saveuse(inv)
        return ("".join(inv), st)
    st = mirror_freepig(inv)
    return ("".join(inv), st)


def main():
    global checks
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        binp = "/tmp/zone_dmenu_bin" + ("_san" if "sanitize" in
                                        " ".join(flags) else "")
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS, "zone_dmenu_golden.c"),
                            os.path.join(SRC, "zone.c"),
                            os.path.join(SRC, "unitstatus.c"),
                            os.path.join(SRC, "rng.c"), "-o", binp],
                            capture_output=True, text=True)
        assert cc.returncode == 0, cc.stderr
        assert cc.stderr == "", cc.stderr
        for run in RUNS:
            r = subprocess.run([binp] + run, capture_output=True,
                               text=True)
            assert r.returncode == 0, (run, r.stderr)
            got_inv, got_st = None, None
            for line in r.stdout.splitlines():
                if line.startswith("inv="):
                    got_inv = line[4:]
                elif line.startswith(("ft=", "st=")):
                    got_st = line
            want_inv, want_st = expected(run)
            assert got_inv == want_inv, (flags, run,
                                         "\n got %s\nwant %s" %
                                         (got_inv, want_inv))
            if want_st is not None:
                assert got_st == want_st, (flags, run, got_st,
                                           want_st)
            checks += 1
    print("OK %d checks" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
