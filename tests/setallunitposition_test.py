#!/usr/bin/env python3
"""Espejo del golden setAllUnitPosition + loadFieldEnemy (u531).

Reimplementa en python, sin mirar el C, el flujo del driver
(tests/setallunitposition_golden.c): board 10x10, LCG 1103515245/12345,
grupos 1/2 con posiciones variadas, loadFieldEnemy (30 halfwords a
+0x523e) y setAllUnitPosition (grupo 2 -> grupo 1 -> checkGatePos ->
dropUnit con fallback (s8)board[0x5155]>>1 -> putEvent releyendo
+0x92/+0x94). setUnitMapObjPosition/dropUnit usan el Sim de
unitpool_test (espejo independiente ya validado). Compara el dump
completo (FLD/COUNTS/INDEX/UNITS/BOARD) contra el binario C.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

sys_path = os.path.join(ROOT, "tests")

import sys  # noqa: E402

sys.path.insert(0, sys_path)

import unitpool_test  # noqa: E402

BIN = "/tmp/setallunitposition_golden_bin"
SRC = os.path.join(ROOT, "port", "src")

s8 = unitpool_test.s8
s16 = unitpool_test.s16


def c_pto(px):
    return int(px / 0x12)


class Ref:
    """Espejo del driver C: mismas tablas LCG, mismos hooks, mismo orden."""

    def __init__(self, seed, n_enemies, n_npcs, hero_neg):
        self.lcg = seed & 0xFFFFFFFF
        self.sim = unitpool_test.Sim(10, 10, 0,
                                     unitpool_test.load_char_data())
        self.log = []
        sim = self.sim
        sim.counts[0] = 1
        sim.unit_index[0] = 0
        sim.u16(sim.units[0], 0x92, 0xFFF4 if hero_neg else 99)
        sim.u16(sim.units[0], 0x94, 0xFFF4 if hero_neg else 99)
        for i in range(min(n_enemies, 0x27)):
            u = sim.units[1 + i]
            sim.counts[1] = i + 1
            sim.unit_index[0x28 + i] = 1 + i
            sim.u16(u, 0x92, self.rnd() % 0x280)
            sim.u16(u, 0x94, self.rnd() % 0x280)
        for i in range(min(n_npcs, 0x27)):
            u = sim.units[0x27 - i]
            sim.counts[2] = i + 1
            sim.unit_index[0x50 + i] = 0x27 - i
            sim.u16(u, 0x92, self.rnd() % 0x280)
            sim.u16(u, 0x94, self.rnd() % 0x280)
            if i == 0:
                sim.u16(u, 0x92, 0xFFE8)
        for i in range(0, 0x12C, 2):
            sim.board[0x523E + i] = 0xA5
            sim.board[0x523F + i] = 0x5A

    def rnd(self):
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        return self.lcg >> 16

    def run(self):
        sim = self.sim
        for i in range(0, 0x12C, 0xA):
            sim.board[0x523E + i] = 0
            sim.board[0x523F + i] = 0
        self.log.append("FLD" + "".join(" %02x%02x" % tuple(
            sim.board[0x523E + i:0x523F + i + 1])
            for i in range(0, 0x12C, 0xA)))
        for typ, base in ((2, 0x50), (1, 0x28)):
            for i in range(0, s8(sim.counts[typ])):
                u = sim.units[sim.unit_index[base + i]]
                sim.set_map_obj_pos(
                    c_pto(s16(sim.rd16(u, 0x92))),
                    c_pto(s16(sim.rd16(u, 0x94))), s8(u[0]), 1)
        hero = sim.units[sim.unit_index[0]]
        self.log.append("G %d" % hero[0])
        if s16(sim.rd16(hero, 0x92)) >= 0:
            x = c_pto(s16(sim.rd16(hero, 0x92)))
            y = c_pto(s16(sim.rd16(hero, 0x94)))
        else:
            x = s8(sim.board[0x5155]) >> 1
            y = s8(sim.board[0x5156]) >> 1
        sim.drop_unit(x, y, s8(hero[0]), 1)
        self.log.append("E %d %d %d %d" % (
            2, 0, c_pto(s16(sim.rd16(hero, 0x92))),
            c_pto(s16(sim.rd16(hero, 0x94)))))

    def dump(self):
        out = list(self.log)
        out.append("COUNTS %d %d %d" % tuple(self.sim.counts[:3]))
        out.append("INDEX" + "".join(
            " %d" % self.sim.unit_index.get(i, 0) for i in range(3 * 0x28)))
        out.append("UNITS" + "".join("%02x" % b
                                     for u in self.sim.units for b in u))
        out.append("BOARD" + "".join("%02x" % b for b in self.sim.board))
        return out


def build():
    srcs = ["setallunitposition_golden.c"] + [
        "unitpool.c", "paperdoll.c", "unitstat.c", "atlas.c", "raster.c",
        "datfile.c"]
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC] +
                        [os.path.join(ROOT, "tests", srcs[0])] +
                        [os.path.join(SRC, s) for s in srcs[1:]] +
                        ["-lm", "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    return 0


def run_case(name, seed, n_enemies, n_npcs, hero_neg):
    ref = Ref(seed, n_enemies, n_npcs, hero_neg)
    ref.run()
    exp = ref.dump()
    p = subprocess.run([BIN, str(seed), str(n_enemies), str(n_npcs),
                        str(hero_neg)], capture_output=True, text=True)
    assert p.returncode == 0, "%s: rc=%d %s" % (name, p.returncode,
                                                p.stderr[:200])
    got = p.stdout.splitlines()
    if got != exp:
        for i, (g, e) in enumerate(zip(got, exp)):
            if g != e:
                if g.startswith(("UNITS", "BOARD")):
                    tag = g[:5]
                    for j in range(0, len(e), 2):
                        if g[5 + j:7 + j] != e[5 + j:7 + j]:
                            raise AssertionError(
                                "%s: %s byte %#x C=%s ref=%s" %
                                (name, tag, j // 2, g[5 + j:7 + j],
                                 e[5 + j:7 + j]))
                raise AssertionError("%s: linea %d\n C  : %s\n ref: %s" %
                                     (name, i, g[:160], e[:160]))
        raise AssertionError("%s: %d lineas C vs %d ref" %
                             (name, len(got), len(exp)))
    return 1


def main():
    checks = 0
    if build():
        return 1
    for seed in (1, 12345, 0xBEEF):
        checks += run_case("vacio_%d" % seed, seed, 0, 0, 0)
        checks += run_case("grupos_%d" % seed, seed, 3, 2, 0)
        checks += run_case("hero_neg_%d" % seed, seed, 3, 2, 1)
        checks += run_case("lleno_%d" % seed, seed, 0x27, 0x27, 0)
    print("setallunitposition: %d casos OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
