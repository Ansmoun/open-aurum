#!/usr/bin/env python3
"""Golden de eventtime.c (cluster de play-time de eventos @0x261a8,
0x261c8, 0x2771c, 0x2778c, 0x2779c, 0x277ac). El espejo replica el asm
(capstone 0x2771c..0x2777a, 0x261a8..0x261c2) con reloj falso;
eventtime_current_ms (@0x6c050, gettimeofday) se valida por plausibilidad
contra el reloj del host. Compila tests/eventtime_golden.c + eventtime.c.
"""
import os
import subprocess
import sys
import time

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/eventtime_golden_bin"


def u32(v):
    return v & 0xFFFFFFFF


class Mirror:
    def __init__(self):
        self.st = [0] * 0x14
        self.cash = 0
        self.u16 = 0
        self.put_n = 0
        self.put_p = [0, 0, 0, 0]
        self.fake = 0

    def rd32(self, off):
        return self.st[off] | (self.st[off + 1] << 8) \
            | (self.st[off + 2] << 16) | (self.st[off + 3] << 24)

    def wr32(self, off, v):
        for k in range(4):
            self.st[off + k] = (v >> (8 * k)) & 0xFF

    def cmd(self, tokens):
        c = tokens[0]
        if c == "fake":
            self.fake = u32(int(tokens[1])) | (u32(int(tokens[2])) << 32)
        elif c == "s8":
            off, v = int(tokens[1], 16), int(tokens[2], 0)
            self.st[off] = v & 0xFF
        elif c == "s32":
            off, v = int(tokens[1], 16), int(tokens[2], 0)
            self.wr32(off, v)
        elif c == "start":
            n = int(tokens[1])
            self.st[0] = 1
            self.wr32(4, n)
            self.wr32(0x10, n)
            self.wr32(8, self.fake & 0xFFFFFFFF)
            self.wr32(0xC, (self.fake >> 32) & 0xFFFFFFFF)
        elif c == "end":
            self.st[0] = 0
            self.wr32(4, 0)
        elif c == "get":
            self.out.append("GET %d" % self.rd32(4))
        elif c == "gettotal":
            self.out.append("GETTOTAL %d" % self.rd32(0x10))
        elif c == "getdraw":
            self.out.append("GETDRAW %d" % self.st[0])
        elif c == "upd":
            ms = u32(int(tokens[1])) | (u32(int(tokens[2])) << 32) \
                if len(tokens) > 2 else u32(int(tokens[1]))
            self.upd(ms)
        elif c == "dump":
            self.out.append(
                "ST flag=%d t=%d lo=%u hi=%u total=%d"
                % (self.st[0], self.rd32(4), self.rd32(8), self.rd32(0xC),
                   self.rd32(0x10)))
            self.out.append(
                "CB put=%d p1=%d p2=%d p3=%d p4=%d cash=%d u16=%d"
                % (self.put_n, self.put_p[0], self.put_p[1], self.put_p[2],
                   self.put_p[3], self.cash, self.u16))

    def upd(self, ms):
        if self.st[0] == 0:
            self.out.append("UPD %u %u" % (u32(ms), u32(ms >> 32)))
            return
        now = self.fake
        ts = self.rd32(8) | (self.rd32(0xC) << 32)
        el = (now - ts) & 0xFFFFFFFFFFFFFFFF
        el_lo, el_hi = u32(el), u32(el >> 32)
        # asm: cmp r1,#0; bgt tick; bne skip; r3=999; cmp r0,r3; bls skip
        if el_hi >= 0x80000000:
            tick = False
        elif el_hi > 0:
            tick = True
        else:
            tick = el_lo > 999
        if not tick:
            self.out.append("UPD %u %u" % (u32(ms), u32(ms >> 32)))
            return
        now2 = self.fake
        count = self.rd32(4)
        self.wr32(8, now2 & 0xFFFFFFFF)
        self.wr32(0xC, (now2 >> 32) & 0xFFFFFFFF)
        count = (count - 1) & 0xFFFFFFFF
        self.wr32(4, count)
        if count >= 0x80000000 or count == 0:
            pass
        else:
            self.out.append("UPD %u %u" % (u32(ms), u32(ms >> 32)))
            return
        self.put_n += 1
        self.put_p = [2, 0x10, 0x12, 0]
        self.st[0] = 0
        self.wr32(4, 0)
        self.cash = 0
        self.u16 = 0
        self.out.append("UPD 0 %u" % u32(ms >> 32))


def run_case(name, lines, m, checks):
    inp = "\n".join(lines) + "\ndump\n"
    r = subprocess.run([BIN], input=inp, capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode, r.stderr))
        return False
    exp = []
    m.out = exp
    for ln in lines:
        m.cmd(ln.split())
    m.cmd(["dump"])
    got = [l for l in r.stdout.splitlines() if l.strip()]
    if got != exp:
        print("FALLO %s:\n  esperado: %s\n  obtenido: %s" % (name, exp, got))
        return False
    checks[0] += 1
    return True


def main():
    checks = [0]

    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(TESTS, "eventtime_golden.c"),
                         os.path.join(SRC, "eventtime.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return 1

    # Reloj real: plausibilidad contra el host.
    r = subprocess.run([BIN], input="now\n", capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO now: %s" % r.stderr)
        return 1
    got = int(r.stdout.split()[1])
    host = int(time.time() * 1000)
    if abs(got - host) > 2000:
        print("FALLO now: driver=%d host=%d" % (got, host))
        return 1
    checks[0] += 1

    # S1: start(5) con reloj falso T.
    m = Mirror()
    if not run_case("start", [
            "fake 1000000 0", "start 5", "get", "gettotal", "getdraw"], m,
            checks):
        return 1

    # S2: end borra flag y t, pero el total queda.
    m = Mirror()
    if not run_case("end", [
            "fake 1000000 0", "start 5", "end", "get", "gettotal",
            "getdraw"], m, checks):
        return 1

    # S3: upd con flag=0 -> passthrough.
    m = Mirror()
    if not run_case("upd_idle", [
            "fake 1000000 0", "upd 1100000 0"], m, checks):
        return 1

    # S4: elapsed 500 y 999 -> sin tick.
    m = Mirror()
    if not run_case("upd_no_tick_500", [
            "fake 1000000 0", "start 5", "fake 1000500 0", "upd 1000500 0"],
            m, checks):
        return 1

    m = Mirror()
    if not run_case("upd_no_tick_999", [
            "fake 1000000 0", "start 5", "upd 1000999 0"], m, checks):
        return 1

    # S5: elapsed 1000 -> tick: t 5->4, ts = now del tick.
    m = Mirror()
    if not run_case("upd_tick_1000", [
            "fake 1000000 0", "start 5", "fake 1001000 0",
            "upd 1001000 0"], m, checks):
        return 1

    # S6: ticks encadenados hasta terminar -> putEvent(2,0x10,0x12,0),
    # end, cash=0, u16=0, ret lo=0.
    m = Mirror()
    if not run_case("upd_finish", [
            "fake 1000000 0", "start 3",
            "fake 1001000 0", "upd 1001000 0",
            "fake 1002000 0", "upd 1002000 0",
            "fake 1003000 0", "upd 1003000 0"], m, checks):
        return 1

    # S7: t=1 -> un tick termina; -1 (t=0 con tick) tambien termina.
    m = Mirror()
    if not run_case("upd_t1", [
            "fake 1000000 0", "start 1", "fake 1001000 0",
            "upd 1001000 0"], m, checks):
        return 1

    m = Mirror()
    if not run_case("upd_t0", [
            "fake 1000000 0", "start 1", "s32 4 0", "fake 1001000 0",
            "upd 1001000 0"], m, checks):
        return 1

    # S8: ts en el futuro (hi distinto) -> elapsed negativo -> sin tick.
    m = Mirror()
    if not run_case("upd_future", [
            "fake 1000000 0", "start 5",
            "s32 8 0", "s32 c 1",
            "upd 1001000 0"], m, checks):
        return 1

    # S9: tick con salto de hi (ms = 2^32) -> tick por hi > 0.
    m = Mirror()
    if not run_case("upd_hi", [
            "fake 0 0", "start 5", "fake 0 1", "upd 0 1"], m, checks):
        return 1

    print("eventtime_test: %d checks OK" % checks[0])
    return 0


if __name__ == "__main__":
    sys.exit(main())
