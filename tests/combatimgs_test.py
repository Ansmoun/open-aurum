#!/usr/bin/env python3
"""Espejo del golden imagenes de combate + getElementDamageType (u541).

Reimplementa en python, sin mirar el C: getElementDamageType @0x47698
(mapeo cruzado elem->indice->tipo), freeCombatEffectImgs @0x604d0 (17
entradas, destroy si != 0 y slot = 0, *free_memory = 0),
freeSkillIconImgs @0x60638 (3 entradas) y loadSkillIconImgs @0x605f4
(i 0..2, sprintf skillicon_%d.png si slot vacio, createImage(&slot)).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = "/tmp/combatimgs_golden_bin"
SRC = os.path.join(ROOT, "port", "src")

FMT = "res/img/skillicon/skillicon_%d.png"


def get_element_damage_type(d1, d2, d3, d4, elem):
    e = ((elem & 0xFF) ^ 0x80) - 0x80  # (s8)elem
    if e == 1:
        return 3 if d1 > 0 else 0
    if e == 2:
        return 1 if d3 > 0 else 0
    if e == 3:
        return 4 if d2 > 0 else 0
    if e == 4:
        return 2 if d4 > 0 else 0
    return 0


def elem_case():
    vecs = [[-5, 7, -3, 9], [5, -7, 3, -9], [0, 0, 0, 0], [1, 2, 3, 4],
            [-1, -2, -3, -4]]
    out = []
    for v in vecs:
        r = [get_element_damage_type(v[0], v[1], v[2], v[3], e)
             for e in (1, 2, 3, 4, 9)]
        out.append("E %d %d %d %d %d" % tuple(r))
    return out


def free_ce():
    out = []
    ce = [0x1000 if i % 3 == 0 else 0 for i in range(17)]
    for i, h in enumerate(ce):
        if h:
            out.append("DST %d" % h)
    return out + ["FM 0"]


def free_skill():
    out = []
    for h in (0, 0x1001, 0x1002):
        if h:
            out.append("DST %d" % h)
    return out + ["FM 0"]


def load_skill():
    si = {0: 0x1001}
    out = []
    for i in range(3):
        if si.get(i, 0) == 0:
            path = FMT % i
            out.append("CRT %d %s" % (i, path))
    return out


def build():
    srcs = ["combatimgs_golden.c", "combat.c", "skill.c", "move.c",
            "event.c", "unitpool.c", "paperdoll.c", "unitstat.c", "atlas.c",
            "raster.c", "datfile.c", "blade.c", "unitstatus.c", "rng.c",
            "item.c", "question.c", "effectstate.c"]
    seen = []
    for s in srcs:
        if s not in seen:
            seen.append(s)
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC] +
                        [os.path.join(ROOT, "tests", seen[0])] +
                        [os.path.join(SRC, s) for s in seen[1:]] +
                        ["-lm", "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    return 0


def main():
    if build():
        return 1
    checks = 0
    cases = [("elem", elem_case()), ("freece", free_ce()),
             ("freeskill", free_skill()), ("loadskill", load_skill())]
    for name, exp in cases:
        p = subprocess.run([BIN, name], capture_output=True, text=True)
        assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                    p.stderr[:300])
        got = p.stdout.splitlines()
        assert got == exp, "%s:\n C  : %s\n ref: %s" % (
            name, "\n C  : ".join(got[:10]), "\n ref: ".join(exp[:10]))
        checks += 1
    print("combatimgs: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
