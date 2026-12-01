#!/usr/bin/env python3
"""Golden de rng.c (getRandom @0x6baf4 ELF, urand @0x6bace,
decideRunByRandomRate @0x6bb80, getfluctuantNumber @0x6bbd4). El espejo
implementa lrand48 (LCG 48 bit XSI) + el xorshift desde el asm, con
time() = 1000000 constante (el driver C interpone time).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = "/tmp/rng_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
STATE0 = list(struct.unpack("<16I", elf.read(0xB777C, 64)))
TIME_CONST = 1000000

checks = 0

M48 = (1 << 48) - 1
A48 = 0x5DEECE66D
C48 = 0xB


class Lcg:
    def __init__(self):
        self.x = 0

    def srand48(self, seed):
        self.x = ((seed & 0xFFFFFFFF) << 16 | 0x330E) & M48

    def lrand48(self):
        self.x = (A48 * self.x + C48) & M48
        return self.x >> 17


lcg = Lcg()


class Rng:
    def __init__(self):
        self.tab = list(STATE0)
        self.idx = 0

    def urand(self):
        a = lcg.lrand48()
        b = lcg.lrand48()
        c = lcg.lrand48()
        return ((c & 0x7F) << 24) | ((b & 0xFFF) << 12) | (a & 0xFFF)

    def get(self, n):
        i = self.idx
        a = self.tab[i]
        b = self.tab[(i + 13) & 15]
        a = (a ^ ((a << 16) & 0xFFFFFFFF) ^ b) & 0xFFFFFFFF
        r6 = ((b << 15) ^ a) & 0xFFFFFFFF
        b = (b ^ (b >> 11)) & 0xFFFFFFFF
        t = (b ^ r6) & 0xFFFFFFFF
        j = (i + 15) & 15
        self.tab[i] = t
        self.idx = j
        tj = self.tab[j]
        out = ((tj << 2) ^ tj ^ r6 ^ t ^ ((b << 28) & 0xFFFFFFFF) ^
               (((t << 5) & 0xFFFFFFFF) & 0xDA442D20) ^ ((r6 << 18) & 0xFFFFFFFF)) & 0xFFFFFFFF
        self.tab[j] = out
        if n > 0:
            self.urand()
            lcg.srand48((TIME_CONST + out) & 0xFFFFFFFF)
            r = self.urand()
            return r % n
        return 0

    def decide(self, rate):
        v = self.get(10000)
        if rate <= 0:
            return 0
        if rate > 0x64:
            return 1
        if 100 % rate != 0:
            return 1 if v % (100 // rate) == 0 else 0
        return 1 if v % 100 < rate else 0

    def fluct(self, n):
        if n == 0:
            return 0
        r = self.get(n) + 1
        if self.decide(0x32) != 0:
            r = -r
        return r


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def rng_seed(tab, idx):
    """Siembra xorshift (el driver C no tiene modo seed: cada ejecucion
    arranca del estado de archivo, idx 0 — el espejo igual)."""
    m = Rng()
    m.tab = list(tab) if tab else list(STATE0)
    m.idx = idx if idx is not None else 0
    return m


def mirror_get(m, n):
    return m.get(n)


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "rng_golden.c"),
                         os.path.join(SRC, "rng.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    m = Rng()

    got = int(run("raw").split()[0])
    want = mirror_get(m, 0)
    assert got == want == 0, (got, want)
    checks += 1

    parts = run("raw").split()
    m2 = Rng()
    want = mirror_get(m2, 0)
    assert int(parts[0]) == want == 0, (parts[0], want)
    got_idx, got_tab = parts[1], parts[2:]
    want_idx, want_tab = str(m2.idx), [str(x) for x in m2.tab]
    assert got_idx == want_idx and got_tab == want_tab, (got_idx, want_idx)
    checks += 1

    for n in (1, 2, 3, 7, 10, 100, 1000, 10000, 0x7fffffff):
        for _ in range(8):
            m = Rng()
            got = int(run("get", n))
            want = mirror_get(m, n)
            assert got == want, ("get", n, got, want)
            checks += 1

    got = int(run("raw").split()[0])
    want = mirror_get(m, 0)
    assert got == want == 0, (got, want)
    checks += 1
    parts = run("raw").split()
    m2 = Rng()
    want = mirror_get(m2, 0)
    assert int(parts[0]) == want == 0, (parts[0], want)
    got_idx, got_tab = parts[1], parts[2:]
    want_idx, want_tab = str(m2.idx), [str(x) for x in m2.tab]
    assert got_idx == want_idx and got_tab == want_tab, (got_idx, want_idx)
    checks += 1

    m = Rng()
    got = run("seq", 12, 100).split()
    want = [str(mirror_get(m, 100)) for _ in range(12)]
    assert got == want, ("seq", got, want)
    checks += 1

    for rate in (0, -3, 1, 2, 4, 5, 7, 10, 25, 33, 50, 99, 100, 101, 0x19,
                 0x1e, 0x28, 0x32, 0x64):
        for _ in range(6):
            m2 = Rng()
            got = int(run("decide", rate))
            want = m2.decide(rate)
            assert got == want, ("decide", rate, got, want)
            checks += 1

    m = Rng()
    got = run("seqdecide", 16, 25).split()
    want = [str(m.decide(25)) for _ in range(16)]
    assert got == want, ("seqdecide", got, want)
    checks += 1

    for n in (0, 1, 2, 5, 9, 100):
        for _ in range(8):
            m3 = Rng()
            got = int(run("fluct", n))
            want = m3.fluct(n)
            assert got == want, ("fluct", n, got, want)
            checks += 1

    got_lines = run("seqraw", 20).strip().split("\n")
    m4 = Rng()
    for _ in range(20):
        r0 = m4.get(0)
        want_line = str(r0) + " " + str(m4.idx) + "".join(" " + str(x) for x in m4.tab)
        assert got_lines[_] == want_line, ("seqraw", _, got_lines[_], want_line)
        checks += 1

    print("rng golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
