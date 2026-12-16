#!/usr/bin/env python3
"""Golden de kill.c (addKill @0x5af28 + resetKill @0x5aeb4 + updateKill
@0x5b078 + drawKill @0x5b11c + cash dungeon @0x25ad0..0x25b66). El espejo
se calcula desde el ELF (CASH_DUNGEON_TABLE @0xc357e) y la semantica del
asm verificada con capstone; compila tests/kill_golden.c + kill.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/kill_golden_bin"

sys.path.insert(0, TESTS)
sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
CASH_TABLE = elf.read(0xC357E, 22 * 0x18)


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def u8(v):
    return v & 0xFF


def u16(v):
    return v & 0xFFFF


def cash_entry_byte(i):
    return CASH_TABLE[i * 0x18 + 2]


class Mirror:
    def __init__(self):
        self.raw_kind = 0                 # 0x110a20
        self.counters = {}                # 0x10ee48 (indices con signo)
        self.frame = 0                    # 0x1ea100
        self.last = 0                     # 0x11c438
        self.streak = 0                   # 0x11c432 (u16)
        self.st = [0] * 0x14              # cluster 0x11c428..
        self.cash = [0] * 0x17            # 0x10e958

    def line(self, s):
        self.out.append(s)

    def cmd(self, tokens):
        c = tokens[0]
        if c == "kind":
            self.raw_kind = int(tokens[1], 0) & 0xFF
        elif c == "frame":
            self.frame = int(tokens[1], 0)
        elif c == "st":
            self.st[int(tokens[1], 16)] = int(tokens[2], 0) & 0xFF
        elif c == "st16":
            off = int(tokens[1], 16)
            v = int(tokens[2], 0) & 0xFFFF
            self.st[off] = v & 0xFF
            self.st[off + 1] = (v >> 8) & 0xFF
        elif c == "add":
            self.add()
        elif c == "reset":
            self.reset()
        elif c == "update":
            self.update()
        elif c == "tick":
            self.frame += 1
            if self.frame > 0xF4240:
                self.frame = 0
        elif c == "cashinit":
            self.cash = [0] * 0x17
            for i in range(22):
                self.cash[i + 1] = cash_entry_byte(i)
        elif c == "cashidx":
            idx = -1
            for i in range(22):
                if s16(int.from_bytes(CASH_TABLE[i * 0x18:i * 0x18 + 2],
                                      "little")) == int(tokens[1]):
                    idx = i
            self.out.append("IDX %d" % idx)
        elif c == "cashtotal":
            idx = -1
            for i in range(22):
                if s16(int.from_bytes(CASH_TABLE[i * 0x18:i * 0x18 + 2],
                                      "little")) == int(tokens[1]):
                    idx = i
            self.cash[0] = idx & 0xFF
            self.out.append("TOT %d" % s8(self.cash[idx + 1]))
        elif c == "cashupd":
            kind = s8(self.cash[0])
            v = self.cash[kind + 1]
            if s8(v) > 0:
                self.cash[kind + 1] = u8(v - 1)
        elif c == "draw":
            cbyte = int(tokens[1])
            csign = s8(cbyte)
            x = 0x1A0
            sc = 10 if (csign > 7 and csign < 10) else -1
            y = (-10 + 0xF) if sc == 10 else 0xF
            if csign > 0:
                num = s16(self.st[6] | (self.st[7] << 8))
                self.out.append("DRAW sc=%d num=%d x=%d y=%d img=%d "
                                "ix=%d iy=%d" % (sc, num, x - 0x28, y,
                                                 0x777, x - 0x1E, 10))
            else:
                self.out.append("DRAW sc=%d num=%d x=%d y=%d img=%d "
                                "ix=%d iy=%d" % (sc, -1, -1, -1, -1, -1, -1))
        elif c == "dump":
            cnt = [self.counters.get(i, 0) for i in range(-4, 30)]
            last = int.from_bytes(bytes(self.st[16:20]), "little",
                                  signed=True)
            self.out.append(
                "K f=%d last=%d streak=%u f428=%u t429=%u sa=%u ff=%u "
                "q42c=%u t42d=%u ui=%u n430=%u kind=%d %s" % (
                    self.frame, last,
                    u16(self.st[10] | (self.st[11] << 8)),
                    self.st[0], self.st[1], self.st[2], self.st[3],
                    self.st[4], self.st[5],
                    u16(self.st[6] | (self.st[7] << 8)),
                    u16(self.st[8] | (self.st[9] << 8)),
                    s8(self.raw_kind), " ".join(str(v) for v in cnt)))

    def add(self):
        # updateCashDungeonMonsterTotalCount inline (kill_cash_update_total)
        kind_cash = s8(self.cash[0])
        v = self.cash[kind_cash + 1]
        if s8(v) > 0:
            self.cash[kind_cash + 1] = u8(v - 1)
        kind = s8(self.raw_kind)
        self.counters[kind] = self.counters.get(kind, 0) + 1
        cur = self.frame
        last = int.from_bytes(bytes(self.st[16:20]), "little", signed=True)
        if cur != last:
            last = cur
            streak = 1
        else:
            streak = u16(u16(self.st[10] | (self.st[11] << 8)) + 1)
            if s16(streak) > 1:
                self.st[2] = streak & 0xFF
                self.st[0] = 0xF
        self.st[10] = streak & 0xFF
        self.st[11] = (streak >> 8) & 0xFF
        self.st[16] = last & 0xFF
        self.st[17] = (last >> 8) & 0xFF
        self.st[18] = (last >> 16) & 0xFF
        self.st[19] = (last >> 24) & 0xFF

    def reset(self):
        self.last = 0
        self.streak = 0
        self.st = [0] * 0x14
        self.st[4] = 0x38       # quirk: strb del byte bajo de 0x11c438
        self.st[3] = 0x38

    def update(self):
        n = s16(self.st[8] | (self.st[9] << 8))
        if n > 0:
            t = u8(self.st[5] - 1)
            self.st[5] = t
            if s8(t) <= 0:
                self.st[5] = 0
                ui = u16(n - 1)
                self.st[6] = ui & 0xFF
                self.st[7] = (ui >> 8) & 0xFF
                self.st[8] = self.st[9] = 0
        ui = s16(self.st[6] | (self.st[7] << 8))
        if ui <= 0:
            self.st[3] = 0xFF
        for idx in (1, 0, 4, 3):
            if s8(self.st[idx]) > 0:
                self.st[idx] = u8(self.st[idx] - 1)


def run_case(name, script, mirror_cmds):
    with open("/tmp/kill_case.txt", "w") as f:
        f.write("\n".join(script) + "\n")
    r = subprocess.run([BIN], stdin=open("/tmp/kill_case.txt"),
                       capture_output=True, text=True)
    got = [l for l in r.stdout.splitlines()]
    m = Mirror()
    m.out = []
    for toks in mirror_cmds:
        m.cmd(toks)
    want = m.out
    ok = got == want
    if not ok:
        print("FALLO %s" % name)
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            mark = " " if g == w else "*"
            print(" %s got: %s" % (mark, g))
            if g != w:
                print("  want: %s" % w)
    return ok


CC = os.environ.get("CC", "cc")


def compile_bin():
    subprocess.run([CC, "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
                    os.path.join(TESTS, "kill_golden.c"),
                    os.path.join(SRC, "kill.c"),
                    os.path.join(SRC, "grp.c"),
                    os.path.join(SRC, "raster.c"), "-o", BIN],
                   check=True, stdout=subprocess.DEVNULL)


def main():
    compile_bin()
    checks = 0
    fails = 0

    cases = []

    # 1. kills en frames distintos: racha siempre 1.
    script = ["frame 1", "kind 3", "add", "tick", "add", "tick", "add",
              "dump"]
    cmds = [["frame", "1"], ["kind", "3"], ["add"], ["tick"], ["add"],
            ["tick"], ["add"], ["dump"]]
    cases.append(("kills frames distintos", script, cmds))

    # 2. dos kills en el MISMO frame: racha 2 -> copia + flag 0xf.
    script = ["frame 5", "kind 2", "add", "add", "dump", "tick", "add",
              "dump"]
    cmds = [["frame", "5"], ["kind", "2"], ["add"], ["add"], ["dump"],
            ["tick"], ["add"], ["dump"]]
    cases.append(("multi-kill mismo frame", script, cmds))

    # 3. racha: last == frame -> misma racha; 0xfe + 1 y + 2 (u16/s16).
    script = ["frame 9", "st16 0x10 9", "st16 0xa 0xfe", "kind 1", "add",
              "add", "dump"]
    cmds = [["frame", "9"], ["st16", "0x10", "9"], ["st16", "0xa", "0xfe"],
            ["kind", "1"], ["add"], ["add"], ["dump"]]
    cases.append(("racha u16 wrap", script, cmds))

    # 4. kind negativo (bytes 0xff y 0xfc): contadores en indices -1 y -4.
    script = ["kind 0xff", "frame 2", "add", "dump", "kind 0xfc", "add",
              "dump"]
    cmds = [["kind", "0xff"], ["frame", "2"], ["add"], ["dump"],
            ["kind", "0xfc"], ["add"], ["dump"]]
    cases.append(("kind negativo", script, cmds))

    # 5. reset: zeros + quirk 0x38 en 0x11c42b/0x11c42c.
    script = ["frame 3", "kind 4", "add", "add", "reset", "dump"]
    cmds = [["frame", "3"], ["kind", "4"], ["add"], ["add"], ["reset"],
            ["dump"]]
    cases.append(("reset + quirk 0x38", script, cmds))

    # 6. updateKill: N>0 con timer que expira -> transferencia a ui.
    script = ["st16 0x8 5", "st 0x5 3", "update", "update", "update",
              "dump", "update", "dump"]
    cmds = [["st16", "0x8", "5"], ["st", "0x5", "3"], ["update"],
            ["update"], ["update"], ["dump"], ["update"], ["dump"]]
    cases.append(("updateKill transferencia", script, cmds))

    # 7. updateKill: ui <= 0 -> auto_ff = 0xff y decae.
    script = ["update", "dump", "update", "dump"]
    cmds = [["update"], ["dump"], ["update"], ["dump"]]
    cases.append(("updateKill auto_ff", script, cmds))

    # 8. updateKill: timer que NO expira (t alto).
    script = ["st16 0x8 3", "st 0x5 0xfe", "update", "dump"]
    cmds = [["st16", "0x8", "3"], ["st", "0x5", "0xfe"], ["update"],
            ["dump"]]
    cases.append(("updateKill timer 0xfe", script, cmds))

    # 9. cash init: counts = 15 x 21 y 1 (ultima entrada).
    script = ["cashinit", "cashtotal 199", "cashtotal 220", "cashupd",
              "cashtotal 199", "cashidx 210", "cashidx 999",
              "cashtotal 12345"]
    cmds = [["cashinit"], ["cashtotal", "199"], ["cashtotal", "220"],
            ["cashupd"], ["cashtotal", "199"], ["cashidx", "210"],
            ["cashidx", "999"], ["cashtotal", "12345"]]
    cases.append(("cash init/update/idx", script, cmds))

    # 10. cash: id inexistente -> idx -1 -> counts[0]=0xff, total -1;
    #     luego cashupd con kind=-1 no decrementa nada.
    script = ["cashinit", "cashtotal 1", "cashupd", "cashtotal 199"]
    cmds = [["cashinit"], ["cashtotal", "1"], ["cashupd"],
            ["cashtotal", "199"]]
    cases.append(("cash id invalido", script, cmds))

    # 11. frame wrap: 0xf4240 -> tick -> 0.
    script = ["frame 0xf4240", "tick", "dump"]
    cmds = [["frame", "0xf4240"], ["tick"], ["dump"]]
    cases.append(("frame wrap", script, cmds))

    # 12. draw: c=8 -> scale 10 y y=5; c=5 -> sin scale y=15; c=0 nada;
    #     c=0xff (s8 -1) nada; c=9 igual que 8.
    for cbyte in (8, 9, 5, 0, 0xFF, 10):
        script = ["st16 0x6 7", "draw %d" % cbyte, "draw %d" % cbyte]
        cmds = [["st16", "0x6", "7"], ["draw", str(cbyte)],
                ["draw", str(cbyte)]]
        cases.append(("draw c=%d" % cbyte, script, cmds))

    for name, script, cmds in cases:
        if run_case(name, script, cmds):
            checks += 1
        else:
            fails += 1

    print("kill golden: %d casos OK, %d fallos" % (checks, fails))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
