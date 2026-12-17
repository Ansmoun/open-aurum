#!/usr/bin/env python3
"""Golden de los draws del MENU IN-GAME (u-BM5.77): drawInGameMenuHelp
@0x3eb28 + drawGameInfo @0x3ea84 + drawInGameMenuLostMemory @0x3cd6c +
drawInGameMenuSelect @0x40534 + drawInGameMenuSetSystem @0x41f80.

Espejo Python INDEPENDIENTE del port port/src/ingamemenu.c: replica el
ASM insn a insn (trazado capstone fresco; erratas §13.1/§13.2/§13.5/§14
del contrato corregidas, ver port/src/ingamemenu.h) y compara la linea
inv= (log de tokens de los hooks, en orden de llamada) contra
tests/ingamemenu_draw_golden.c en 2 configs (cc base + ASAN+UBSan).

Tokens: U=drawGameUIBox bl 0x61670, W=drawGameUIWidthBox bl 0x61964,
c=GRP_SetColor bl 0x69228, a=GRP_SetAlpha bl 0x69230, f=GRP_FillBox
bl 0x69370, B=GRP_DrawBox bl 0x69468, I=GRP_DrawImage bl 0x6964a,
S=GRP_DrawSubImage bl 0x69618, F=GL_SetFontType bl 0x6c278, d=GL_DrawString
bl 0x6c414, T=drawSimpleText bl 0x622ac, t=drawThickString bl 0x61e82,
C=drawCancelButton bl 0x60bdc, D=drawDarkBackground bl 0x401b4.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")

checks = 0

SA, SB, SW, SH = 500, 300, 480, 320
GP_B0, GP_B4, GP_B8 = 0x111, 0x222, 0x333
GP_CC, GP_FC, GP_114 = 0x444, 0x555, 0x666
F4, F8, F9, F26, F27 = 0x5A5, 0x515, 0x525, 0x598, 0x59C
GOLD = 777
GEM_TXT = "GEMA"


def k211(i):
    return "K%03d" % i


def hexp(i):
    return "E%03d" % i


def lname(i):
    return "N%03d" % i


def ldesc(i):
    return "D%03d" % i


def cname(i):
    return "C%02d" % i


def mirror_gi(cx, y, inv):
    """drawGameInfo @0x3ea84: (cx, y)."""
    inv.append("c%d" % 0x249200)
    inv.append("f%d,%d,%d,%d,0,0" % (cx - 0x82, y, 0x104, 0x73))
    for i in range(6):
        inv.append("c%d" % 0xFFFFFF)
        inv.append("B%d,%d,%d,%d,0,0" % (cx - 0x82, y, 0x87, 0x13))
        inv.append("B%d,%d,%d,%d,0,0" % (cx + 5, y, 0x7D, 0x13))
        inv.append("c0")
        inv.append("d[L%02d]%d,%d,1" % (i, cx - 0x3F, y + 2))
        inv.append("d[R%02d]%d,%d,1" % (i, cx + 0x43, y + 2))
        y += 0x13


def mirror_help(idx2, flag, inv):
    """drawInGameMenuHelp @0x3eb28."""
    cx, cy = SA, SB
    inv.append("U%d,%d,%d,%d,0,1" % (cx - 0x8C, cy - 0x5D, 0x118, 0xD8))
    inv.append("c%d" % 0xFFBA00)
    inv.append("F2")
    inv.append("d[KEY_STR_3]%d,%d,0" % (cx - 0x82, cy - 0x48))
    inv.append("F1")
    inv.append("c%d" % 0xFF5000)
    inv.append("d[%s]%d,%d,2" % (k211(idx2), cx + 0x82, cy - 0x48))
    if idx2 == 0x24:
        mirror_gi(cx, cy - 0x2F, inv)
    else:
        x = cx if idx2 == 0x23 else cx - 0x78
        inv.append("T[%s]%d,%d,%d,3,%d,%d" % (hexp(idx2), x, cy - 0x2F,
                                              0xF0, 1 if idx2 == 0x23
                                              else 0, 0xF4BD85))
    inv.append("c%d" % 0x7BA8D0)
    total = 0x25 if flag == 1 else 0x24
    inv.append("d[%d / %d]%d,%d,1" % (idx2 + 1, total, cx + 2,
                                      cy + 0x61))
    inv.append("I%d,%d,%d,0,0" % (F8, cx - 0x2B, cy + 0x61))
    inv.append("I%d,%d,%d,0,0" % (F9, cx + 0x1D, cy + 0x61))
    inv.append("C")


def mirror_lm(idx2, fpage, fsel, inv):
    """drawInGameMenuLostMemory @0x3cd6c. fpage = flags de la pagina
    (row0+i, con flags[idx2]=fsel escrito al final -> la fila cur ve
    fsel)."""
    row0 = 6 * (idx2 // 6)
    cur = idx2 - row0
    w, h = SW, SH
    cx, cy = SA, SB
    x0, y0 = cx - w // 2, cy - h // 2
    inv.append("U%d,%d,%d,%d,0,2" % (x0, y0, w, h))
    inv.append("W%d,%d,%d,0,17" % (x0 + 4, y0 + 4, 0x8C))
    inv.append("c%d" % 0xDED7DE)
    inv.append("F2")
    inv.append("t[KEY_STR_239]%d,%d,4" % (x0 + 0x4A, y0 + 0xE))
    inv.append("F1")
    y = 0x3A
    for i in range(6):
        abs_idx = row0 + i
        flag = fsel if i == cur else fpage[i]
        inv.append("c%d" % 0x233145)
        inv.append("f%d,%d,%d,%d,0,2" % (0x14, y - 3, 0xDC, 0x15))
        if i == cur:
            inv.append("c%d" % 0x4263A6)
            inv.append("f%d,%d,%d,%d,0,2" % (0x14, y - 3, 0xDC, 0x15))
        if flag != 0:
            inv.append("c%d" % (0xFFC000 if i == cur else 0x298AD9))
            inv.append("d[%s]%d,%d,1" % (lname(abs_idx), 0x82, y))
        else:
            inv.append("c%d" % (0xFFC000 if i == cur else 0xAE9C9C))
            inv.append("d[KEY_STR_191]%d,%d,1" % (0x8C, y))
            inv.append("I%d,%d,%d,0,0" % (GP_CC, 0x18, y - 2))
        y += 0x25
    inv.append("c%d" % 0x313958)
    inv.append("f%d,%d,%d,%d,0,2" % (cx + 0xA, 0x28, w // 2 - 0x14,
                                     h - 0x41))
    if idx2 <= 0x1D:
        flag = fsel
        if flag == 1:
            inv.append("T[%s]%d,%d,%d,5,1,%d" % (lname(idx2),
                                                 cx + cx // 2, 0x3C,
                                                 w // 2 - 0x50, 0xFFC000))
            inv.append("T[%s]%d,%d,%d,5,1,%d" % (ldesc(idx2),
                                                 cx + cx // 2, 0x64,
                                                 w // 2 - 0x50, 0xFFF9D7))
        else:
            inv.append("c%d" % 0xFFF9D7)
            inv.append("d[KEY_STR_191]%d,%d,1" % (cx + cx // 2, cy))
    q = idx2 // 6
    for j in range(5):
        inv.append("S%d,%d,%d,%d,%d,%d,0,0,1" % (0x6E + 10 * j, 0x11B,
                                                 6, 6, F4,
                                                 0 if j == q else 6))
    inv.append("I%d,%d,%d,4,1" % (F26, 0x1E, 0x11E))
    inv.append("I%d,%d,%d,4,1" % (F27, 0xEB, 0x11E))
    inv.append("C")


def sel_name(i, flag, cansave, cash, a16):
    """Nombre de celda del Select @0x405ec-77e."""
    if i == 7:
        if cash is not None and cash != 0:
            return "Y_STR_15"
        if a16 == 2:
            return "STR_15"
        return None
    if i == 6:
        return None if cansave else "KEY_STR_2035"
    return None


def mirror_sel(flag, cansave, cash, a16, c1, c2, gv, inv):
    """drawInGameMenuSelect @0x40534. cash<0 = hook NULL."""
    cash = None if cash < 0 else cash
    cx, cy = SA, SB
    x0, y0 = cx - 0x6E, cy - 0x50
    inv.append("D")
    inv.append("U%d,%d,%d,%d,0,0" % (cx - 0xA0, cy - 0x78, 0x140, 0xF0))
    inv.append("c%d" % 0xC9AB76)
    inv.append("F1")
    for i in range(9):
        col, row = i % 3, i // 3
        cellx = x0 + 0x6E * col
        rowy = y0 + 0x46 * row
        inv.append("S%d,%d,%d,%d,%d,%d,%d,%d,%d" % (cellx, rowy, 0x24,
                                                    0x24, GP_B0,
                                                    col * 0x24,
                                                    row * 0x24, 4, 0))
        name = sel_name(i, flag, cansave, cash, a16)
        if not name:
            name = cname(i)
        inv.append("d[%s]%d,%d,1" % (name, cellx, cy - 0x3C + 0x46 * row))
    img = 0
    if flag == 1:
        img = GP_B4
    elif flag == 2:
        img = GP_B8
    if img:
        inv.append("I%d,%d,%d,4,0" % (img, cx - 0x6E, cy - 0x50))
    rem = gv % 6
    if c1 > 0 and rem <= 2:
        inv.append("S%d,%d,%d,%d,%d,%d,0,0,0" % (cx - 0x5C, cy - 0x60,
                                                 8, 0x1E, GP_FC, 0x1E))
    if c2 > 0 and rem <= 2:
        inv.append("S%d,%d,%d,%d,%d,%d,8,0,0" % (cx - 0x5C, cy - 0x1A,
                                                 8, 0x1E, GP_FC, 0x1E))
    inv.append("a%d" % 0x96)
    inv.append("c%d" % 0x709F70)
    inv.append("f%d,%d,%d,%d,0,2" % (5, SH - 0x1E, 0x96, 0x1A))
    inv.append("a%d" % 0x96)
    inv.append("c%d" % 0x709F70)
    inv.append("B%d,%d,%d,%d,0,2" % (5, SH - 0x1E, 0x96, 0x1A))
    inv.append("I%d,%d,%d,0,0" % (GP_114, 0xA, SH - 0x1B))
    inv.append("c%d" % 0xADC6BD)
    inv.append("d[%s: %d]%d,%d,0" % (GEM_TXT, GOLD, 0x23, SH - 0x19))
    inv.append("C")


def mirror_ss(inv):
    """drawInGameMenuSetSystem @0x41f80."""
    bx, by, bw, bh = 100, 50, 300, 200
    ybase = 90 + 8
    rows = ["KEY_STR_187", "KEY_STR_2", "KEY_STR_3", "KEY_STR_188"]
    inv.append("D")
    inv.append("U%d,%d,%d,%d,0,2" % (bx, by, bw, bh))
    inv.append("U%d,%d,%d,%d,0,3" % (bx + 0x27, by + 0x29, bw - 0x4E,
                                     bh - 0x42))
    inv.append("W%d,%d,%d,0,17" % (bx + 4, by + 4, 0x55))
    inv.append("c%d" % 0x94A6C4)
    inv.append("F2")
    inv.append("t[KEY_STR_2]%d,%d,4" % (bx + 0x2E, by + 0xE))
    for i in range(4):
        y = ybase + i * 40
        inv.append("W%d,%d,%d,0,16" % (110, y, 0x60))
        inv.append("c%d" % 0xDED7DE)
        inv.append("d[%s]%d,%d,4" % (rows[i], 20, 10 + ybase + i * 40))
    inv.append("F1")


HELP_CASES = [(0, 0), (0x23, 0), (0x24, 0), (0x24, 1), (5, 1)]
LM_CASES = [(0, [0] * 6, 0),
            (7, [0, 1, 2, 1, 0, 0], 1),
            (0x1D, [1, 0, 0, 0, 0, 1], 2),
            (0x24, [0] * 6, 0),
            (2, [2, 2, 2, 2, 2, 2], 1)]
SEL_CASES = [(0, 0, -1, 0, 0, 0, 3),
             (1, 0, -1, 0, 5, 7, 8),
             (2, 1, 1, 0, 0, 0, 9),
             (1, 1, 3, 2, 1, 1, 14),
             (0, 0, -1, 2, 2, 2, 8)]


def expected(case, args):
    inv = []
    if case == "help":
        mirror_help(args[0], args[1], inv)
    elif case == "lm":
        mirror_lm(args[0], args[1], args[2], inv)
    elif case == "sel":
        mirror_sel(*args, inv)
    else:
        mirror_ss(inv)
    return ";".join(inv) + ";" if inv else ""


def main():
    global checks
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        binp = "/tmp/ingamemenu_draw_bin" + ("_san" if "sanitize" in
                                             " ".join(flags) else "")
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS,
                                         "ingamemenu_draw_golden.c"),
                            os.path.join(SRC, "ingamemenu.c"),
                            "-o", binp],
                            capture_output=True, text=True)
        assert cc.returncode == 0, cc.stderr
        assert cc.stderr == "", cc.stderr
        runs = ([["help", str(a), str(b)] for a, b in HELP_CASES] +
                [["lm", str(idx)] + [str(v) for v in fpage] +
                 [str(fsel)] for idx, fpage, fsel in LM_CASES] +
                [["sel"] + [str(v) for v in args] for args in SEL_CASES] +
                [["ss"]])
        wants = (HELP_CASES + [(idx, fpage, fsel)
                               for idx, fpage, fsel in LM_CASES] +
                 SEL_CASES + [None])
        for run, want in zip(runs, wants):
            r = subprocess.run([binp] + run, capture_output=True,
                               text=True)
            assert r.returncode == 0, (run, r.stderr)
            got = None
            for line in r.stdout.splitlines():
                if line.startswith("inv="):
                    got = line[4:]
            assert got is not None, run
            if case_of(run) == "help":
                w = expected("help", want)
            elif case_of(run) == "lm":
                w = expected("lm", want)
            elif case_of(run) == "sel":
                w = expected("sel", want)
            else:
                w = expected("ss", None)
            assert got == w, (flags, run,
                              "\n got %s\nwant %s" % (got, w))
            checks += 1
    print("OK %d checks" % checks)
    return 0


def case_of(run):
    return run[0]


if __name__ == "__main__":
    raise SystemExit(main())
