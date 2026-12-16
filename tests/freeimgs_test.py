#!/usr/bin/env python3
"""Golden de la familia free*Imgs (u287). Espejo desde el asm: scan de
n slots word, tex != 0 -> destroy + slot = 0; counter = 0. n por
funcion: 74/17/7/3/5."""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/freeimgs_golden_bin"

NS = {"0": 74, "1": 17, "2": 7, "3": 3, "4": 5}

checks = 0


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def mirror(pat, n):
    log = []
    slots = []
    for i in range(n):
        v = 0 if (i * 7 + pat * 13) % 5 == 0 else (i * 11 + pat)
        if v != 0:
            log.append(v)
        slots.append(0)
    return (log, 0, slots)


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "freeimgs_golden.c"),
                         os.path.join(SRC, "zone.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for pat, n in NS.items():
        n = int(n)
        out = run(pat, n).split("|")
        assert out[0] == "x"
        got_log = [int(x) for x in out[1].split(",")] if out[1] else []
        got_cnt = int(out[2])
        got_slots = [int(x) for x in out[3].split(",")] if out[3] else []
        want_log, want_cnt, want_slots = mirror(int(pat), n)
        assert got_log == want_log, (pat, n, got_log, want_log)
        assert got_cnt == want_cnt, (pat, n)
        assert got_slots == want_slots, (pat, n)
        checks += 3

    print("freeimgs_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
