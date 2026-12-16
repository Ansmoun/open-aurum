#!/usr/bin/env python3
"""Golden de mainMenuKey 0x2a324 + mainMenuTouch 0x2a3d0 (u321): espejo
independiente del asm (teclas -1/-2/-5/-0x10 + 0x30/0x32/0x38/0x35;
touch: 4 cajas (w-0xe2, CY-0x5b+i*0x32, 200, 0x20), zona back
(w-0x24, 4, 0x1f, 0x1f) -> estado 6 + cursor 0, zona gotoFaceBook sin
efecto). Canvas default del port: 480x320 (CY = h/2)."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/mmenu_golden_bin"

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

    print(f"OK {checks} checks")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
