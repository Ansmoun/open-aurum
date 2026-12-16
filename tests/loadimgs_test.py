#!/usr/bin/env python3
"""Golden de la familia load*Imgs (u288). Espejo desde el asm
(contract_map §6.6 + capstone u288): loop i, slot==0 -> sprintf(fmt, i)
+ createImage; loadPlayingImgs: 74 slots, fmts K/J para i=0x49/0x46
segun *0x106978; cola resetJoyPadTouchdata4iPad."""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/loadimgs_golden_bin"

FMTS = {
    0: (74, "res/img/playing/playing_%d.png", 0),
    1: (17, "res/img/effects/effects_%d.png", 0),
    2: (9, "res/img/emot/emot_%d.png", 0),
    3: (7, "res/img/itemicon/itemicon_%d.png", 0),
    4: (3, "res/img/skillicon/skillicon_%d.png", 0),
    5: (74, "res/img/playing/playing_%d.png", 1),
    6: (74, "res/img/playing/playing_%d.png", 2),
}

checks = 0


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def mirror(pat, n):
    _, base_fmt, dev = FMTS[pat]
    log = []
    slots = []
    for i in range(n):
        if (i * 3 + pat) % 4 == 0:
            slots.append(0x77)
            continue
        fmt = base_fmt
        if pat in (0, 5, 6) and i in (0x49, 0x46):
            if dev == 1:
                fmt = "res/img/playing/playing_%dK.png"
            elif dev == 2:
                fmt = "res/img/playing/playing_%dJ.png"
        log.append(fmt % i)
        slots.append(0x1000 + len(log))
    return (log, slots)


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "loadimgs_golden.c"),
                         os.path.join(SRC, "zone.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for pat, (n, _, _) in FMTS.items():
        out = run(pat, n).split("|")
        assert out[0] == "x"
        got_n = int(out[1])
        got_names = out[2].split(",") if out[2] else []
        got_slots = [int(x) for x in out[3].split(",")] if out[3] else []
        want_log, want_slots = mirror(pat, n)
        assert got_n == len(want_log), (pat, got_n, len(want_log))
        assert got_names == want_log, (pat, got_names[:3], want_log[:3])
        assert got_slots == want_slots, (pat,)
        checks += 3

    print("loadimgs_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
