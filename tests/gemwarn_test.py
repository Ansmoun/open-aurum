#!/usr/bin/env python3
"""Espejo golden de showGemDataChangeWarning @0x6c0c4 (u554).
Independiente del driver C (tests/gemwarn_golden.c); compara tokens
linea a linea. El asm: msg = getLocalizedString("KEY_STR_2042" @0x774c2);
return callSystemPopup(msg) (jboolean cruza el pop sin tocar)."""

import os
import subprocess
import sys

KEY = "KEY_STR_2042"

CASES = []


def case(name, cmds, pret=1, lstr=KEY):
    CASES.append((name, cmds, pret, lstr))


case("default", ["call"])
case("popup_0", ["pret 0", "call"], pret=0)
case("msg_custom", ["lstr AVISO_GEMAS", "call"], lstr="AVISO_GEMAS")
case("msg_empty", ["lstr -", "call"], lstr="")
case("ret_neg", ["pret -3", "call"], pret=-3)
case("two_calls", ["two"])


def sim_run(cmds, pret, lstr):
    out = []
    for line in cmds:
        t = line.split(None, 1)
        if t[0] == "call":
            out.append("LOC " + KEY)
            out.append("POP " + lstr)
            out.append("R %d" % pret)
        elif t[0] == "two":
            for p in (1, 0):
                out.append("LOC " + KEY)
                out.append("POP " + lstr)
                out.append("R %d" % p)
    return out


def main():
    here = os.path.dirname(os.path.abspath(__file__))
    binp = os.path.join(here, "gemwarn_golden")
    if not os.path.exists(binp):
        src = os.path.join(here, "gemwarn_golden.c")
        inc = os.path.join(here, "..", "port", "src")
        cmd = ["gcc", "-Wall", "-Wextra", "-O1", "-o", binp, src,
               os.path.join(here, "..", "port", "src", "save.c"),
               os.path.join(here, "..", "port", "src", "inventory.c"),
               os.path.join(here, "..", "port", "src", "item.c"),
               os.path.join(here, "..", "port", "src", "question.c"),
               os.path.join(here, "..", "port", "src", "rng.c"),
               "-I", inc, "-lm"]
        subprocess.run(cmd, check=True)
    fails = 0
    for name, cmds, pret, lstr in CASES:
        inp = "\n".join(cmds) + "\n"
        got = subprocess.run([binp], input=inp, capture_output=True,
                             text=True).stdout.splitlines()
        want = sim_run(cmds, pret, lstr)
        if got != want:
            fails += 1
            print("FALLO %s" % name)
            for i in range(max(len(got), len(want))):
                g = got[i] if i < len(got) else "<falta>"
                w = want[i] if i < len(want) else "<falta>"
                if g != w:
                    print("  C   %s" % g)
                    print("  PY  %s" % w)
        else:
            print("OK %s (%d tokens)" % (name, len(got)))
    if fails:
        sys.exit(1)
    print("gemwarn: %d casos OK" % len(CASES))


if __name__ == "__main__":
    main()
