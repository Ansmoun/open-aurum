#!/usr/bin/env python3
"""Golden de drawGemShop @0x3fc30 + drawGameUIGemItemBoxIphone @0x3fb10
+ drawCrystalEqupInvenQuestionPopup @0x28078 (u-BM5.76).

Espejo Python INDEPENDIENTE del port port/src/shop.c: replica el ASM
insn a insn (trazado capstone fresco; erratas (a)(b)(c) de §30/§31
corregidas, ver port/src/shop.h) y compara la linea inv= (log de
tokens de los hooks, en orden de llamada) contra
tests/shop_gemdraw_golden.c en 2 configs (cc base + ASAN+UBSan).

Tokens: U=drawGameUIBox bl 0x61670, W=drawGameUIWidthBox bl 0x61964,
A=drawGameUIActiveBox(6 args) bl 0x617a4, c=GRP_SetColor bl 0x69228,
a=GRP_SetAlpha bl 0x69230, s=GRP_SetScale bl 0x69240, f=GRP_FillBox
bl 0x69370, d=GL_DrawString bl 0x6c414 (con el string real, que viene
del sprintf sobre inv_namebuf o de getLocalizedString), F=
GL_SetFontType bl 0x6c278, t=drawThickString bl 0x61e82, X=
GRP_DrawImageEX bl 0x69736, I=GRP_DrawImage bl 0x6964a, B=GRP_DrawBox
bl 0x69468, C=drawCancelButton bl 0x60bdc, H=getStrHalfHeight
bl 0x62622 (retorno 7), T=drawSimpleText bl 0x622ac.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")

checks = 0

T_GEMS = [10, 22, 35, 62, 125, 260]
T_PRICES = ["0.99", "1.99", "2.99", "4.99", "9.99", "19.99"]
ATLAS = 0x777
ICON_GEM = 0x555
ICON_CURSOR = 0x444
ICON_POPUP = 0x333
GEMS = 1234
GEM_TXT = "GEMA"
POP_TXT = "Crystal Equip?"
POP_COLOR = 0x5A5A5A
GSHH = 7

BIN_W, BIN_H, BIN_X, BIN_Y = 400, 300, 100, 50
P_W, P_H, P_X0, P_Y0, P_G, P_PITCH = 90, 70, 110, 90, 20, 80
A = [0, 10, 20, 30, 40, 200, 0, 0, 60, 70, 80, 90, 100, 110]


def mirror_box(x, y, w, h, idx, inv):
    """drawGameUIGemItemBoxIphone @0x3fb10 (x,y,w,h; idx 6º arg NO se
    lee). idx fuera de 0..5 (bhi unsigned @0x3fb1e) -> sin tokens."""
    if not 0 <= idx <= 5:
        return
    inv.append("U%d,%d,%d,%d,0,11" % (x, y, w, h))
    inv.append("c%d" % 0xD3F39)
    inv.append("f%d,%d,18,18,0,2" % (x + 3, y + 3))
    inv.append("I%d,%d,%d,0,0" % (ATLAS, x + 2, y + 2))
    inv.append("c%d" % 0xFFBE31)
    inv.append("d[%d Gems]%d,%d,3" % (T_GEMS[idx], x + 0x28, y + 0xC))
    inv.append("c%d" % 0x27887C)
    inv.append("f%d,%d,%d,16,0,2" % (x + 3, y + h - 0x13, w - 6))
    inv.append("c%d" % 0xD3F39)
    inv.append("d[Price]%d,%d,3" % (x + 0xA, y + h - 0x1E))
    inv.append("c%d" % 0xFFBE31)
    inv.append("d[$ %s]%d,%d,5" % (T_PRICES[idx], x + w - 0x12,
                                   y + h - 0x1E))


def mirror_shop(flag, sel, inv):
    """drawGemShop @0x3fc30."""
    bx, by, bw, bh = BIN_X, BIN_Y, BIN_W, BIN_H
    cx = bx + (bw >> 1)
    inv.append("U%d,%d,%d,%d,0,9" % (bx, by, bw, bh))
    inv.append("U%d,%d,%d,%d,0,10" % (bx + 5, by + 0x2D, bw - 0xA,
                                      bh - 0x49))
    inv.append("F2")
    inv.append("W%d,%d,180,0,17" % (bx + 4, by + 8))
    inv.append("s3")
    inv.append("X%d,%d,%d,4,0,0" % (ATLAS, bx + 0x12, by + 0x11))
    inv.append("c%d" % 0xADC6BD)
    inv.append("t[Gem Shop]%d,%d,4" % (bx + 0x69, by + 0x12))
    for i in range(6):
        cellx = P_X0 + (i & 1) * (P_W + (P_G >> 1))
        celly = P_Y0 + (i >> 1) * P_PITCH
        mirror_box(cellx, celly, P_W, P_H, i, inv)
        if i == sel:
            inv.append("A%d,%d,%d,%d,0,12" % (cellx - 2, celly - 2,
                                              P_W + 4, P_H + 4))
    inv.append("C")
    inv.append("a150")
    inv.append("c%d" % 0x709F70)
    inv.append("B%d,%d,200,26,1,2" % (cx + 0x50, by + 0xC))
    inv.append("c%d" % 0xFFBE31)
    cnt = "%s: %d" % (GEM_TXT, GEMS)
    if flag == 0:
        inv.append("d[%s]%d,%d,0" % (cnt, cx - 0xA, by + 0x11))
        inv.append("I%d,%d,%d,2,0" % (ICON_GEM, cx + 0xAA, by + 0xF))
    else:
        inv.append("d[%s]%d,%d,1" % (cnt, cx, by + 0x11))


def mirror_pop(cursor, qnull, inv):
    """drawCrystalEqupInvenQuestionPopup @0x28078. Q NULL -> sin
    tokens (sustitucion documentada; el asm crasheria)."""
    if qnull:
        return
    inv.append("U%d,%d,%d,%d,0,1" % (A[2], A[3], A[4], A[5]))
    inv.append("I%d,%d,%d,0,1" % (ICON_POPUP, A[2] + A[4] - 0x19,
                                  A[3] + 8))
    inv.append("H%d" % GSHH)
    inv.append("T[%s]%d,%d,%d,3,1,%d" % (POP_TXT,
                                         A[1] - (A[5] >> 3) - GSHH,
                                         A[4] - 0x28, A[4] - 0x28,
                                         POP_COLOR))
    inv.append("W%d,%d,%d,0,16" % (A[8], A[9], A[12]))
    inv.append("W%d,%d,%d,0,16" % (A[10], A[11], A[12]))
    inv.append("c%d" % 0xCCCCCC)
    inv.append("d[KEY_STR_8]%d,%d,4" % (A[8] + (A[12] >> 1),
                                        A[9] + (A[13] >> 1)))
    inv.append("d[KEY_STR_9]%d,%d,4" % (A[10] + (A[12] >> 1),
                                        A[11] + (A[13] >> 1)))
    if cursor == 0:
        inv.append("I%d,%d,%d,0,0" % (ICON_CURSOR,
                                      A[8] + A[12] - 0x14,
                                      A[9] + A[13] - 0xA))
    else:
        inv.append("I%d,%d,%d,0,0" % (ICON_CURSOR,
                                      A[10] + A[12] - 0x14,
                                      A[11] + A[13] - 0xA))


CASES = [
    ("box", [], None),
    ("shop", [0, 2], None),
    ("shop", [1, 5], None),
    ("shop", [0, 99], None),
    ("shop", [1, -1], None),
    ("pop", [0, 0], None),
    ("pop", [1, 0], None),
    ("pop", [0, 1], None),
]


def expected(case, args):
    inv = []
    if case == "box":
        for idx in list(range(6)) + [-1, 6]:
            mirror_box(10, 20, 100, 60, idx, inv)
    elif case == "shop":
        mirror_shop(args[0], args[1], inv)
    else:
        mirror_pop(args[0], args[1], inv)
    return ";".join(inv) + ";" if inv else ""


def main():
    global checks
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        binp = "/tmp/shop_gemdraw_bin" + ("_san" if "sanitize" in
                                          " ".join(flags) else "")
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                             os.path.join(TESTS, "shop_gemdraw_golden.c"),
                             os.path.join(SRC, "shop.c"),
                             os.path.join(SRC, "item.c"),
                             os.path.join(SRC, "inventory.c"),
                             os.path.join(SRC, "question.c"),
                             os.path.join(SRC, "rng.c"), "-o", binp],
                            capture_output=True, text=True)
        assert cc.returncode == 0, cc.stderr
        assert cc.stderr == "", cc.stderr
        for case, args, _ in CASES:
            r = subprocess.run([binp, case] + [str(a) for a in args],
                               capture_output=True, text=True)
            assert r.returncode == 0, (case, args, r.stderr)
            got = None
            for line in r.stdout.splitlines():
                if line.startswith("inv="):
                    got = line[4:]
            assert got is not None, (case, args)
            want = expected(case, args)
            assert got == want, (flags, case, args,
                                 "\n got %s\nwant %s" % (got, want))
            checks += 1
    print("OK %d checks" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
