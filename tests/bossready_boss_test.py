#!/usr/bin/env python3
"""Golden u-BM5.88: efecto de preparación de ataque del boss (§10.1).

Espejo Python INDEPENDIENTE de boss_call_ready_attack_effect (boss.c):
1:1 con el trazado capstone fresco (ELF 0x5caa0..0x5cb2e). Construye el
driver C en 2 configs (cc -O2 base + ASAN/UBSan) y compara hook a hook.

Confirmaciones del trazado fresco:
- getBossDataValue se llama con (boss, 3*skillNum + 7) y boss[+2] se
  compara con 0x72 ANTES de usar v0; boss_id = (s16)boss[2].
- Rama 0x23 (arg2 == 1): total = effectTotalFrame(0x14) ANTES de
  y += 0x3c; createEffectObject(x, y+0x3c, 0, (s8)boss[0x97], 0x14,
  total).
- Rama 0x24 (arg2 ∈ {5, 2}): total = effectTotalFrame(0x5b) ANTES de
  x -= 0x3c / y -= 0x73; createEffectObject(x-0x3c, y-0x73, 1, dir,
  0x5b, total).
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TESTS = os.path.join(ROOT, "tests")
SRC = os.path.join(ROOT, "port", "src")
BIN = os.path.join(TESTS, "bossready_golden")

SRCS = ("boss.c", "bossanim.c", "enemyai.c", "unitpool.c", "unitstat.c", "blade.c",
        "skill.c", "combat.c", "move.c", "event.c", "paperdoll.c",
        "unitstatus.c", "rng.c", "atlas.c", "raster.c", "datfile.c",
        "boot.c", "grp.c", "uitext.c", "strtable.c", "effectstate.c")

BOSS_ID_BASE = 0x6F
BOSS_PHASE_ROW = 19


def load_boss_data():
    txt = open(os.path.join(SRC, "bossanim_tables.h")).read()
    txt = re.sub(r"/\*.*?\*/", "", txt, flags=re.S)
    m = re.search(r"boss_data\[6\]\[6 \* BOSS_PHASE_ROW\] = \{(.*?)\};",
                  txt, re.S)
    return [int(x) for x in re.findall(r"-?\d+", m.group(1))]


BOSS_DATA = load_boss_data()


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def s32(u, off):
    v = u[off] | (u[off + 1] << 8) | (u[off + 2] << 16) | \
        (u[off + 3] << 24)
    return v - 0x100000000 if v >= 0x80000000 else v


def boss_data_value(boss_id, phase, idx):
    if idx < 0:
        return -1
    if boss_id < BOSS_ID_BASE or boss_id > BOSS_ID_BASE + 5:
        return -1
    if phase < 0 or phase > 2:
        phase = 0
    return BOSS_DATA[(boss_id - BOSS_ID_BASE) * (6 * BOSS_PHASE_ROW)
                     + phase * BOSS_PHASE_ROW + idx]


class Mirror:
    def __init__(self):
        self.skn = 0
        self.ph = 0
        self.u = [[0] * 0x1E0, [0] * 0x1E0]
        self.etf = 0x30
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "skn":
            self.skn = int(t[1], 0)
        elif c == "ph":
            self.ph = s8(int(t[1], 0))
        elif c == "etf":
            self.etf = int(t[1], 0)
        elif c == "ub":
            self.u[int(t[1], 0)][int(t[2], 0)] = int(t[3], 0) & 0xFF
        elif c == "uw":
            u = self.u[int(t[1], 0)]
            off = int(t[2], 0)
            v = int(t[3], 0)
            u[off] = v & 0xFF
            u[off + 1] = (v >> 8) & 0xFF
        elif c == "call":
            self.ready_attack(self.u[int(t[1], 0)], int(t[2], 0))
        elif c == "dump":
            self.out.append("D %d %d %d %d"
                            % (self.skn, self.ph,
                               s32(self.u[0], 0x20),
                               s32(self.u[0], 0x24)))

    def ready_attack(self, boss, arg2):
        boss_id = s16(boss[2] | (boss[3] << 8))
        v0 = boss_data_value(boss_id, self.ph, self.skn * 3 + 7)
        if boss_id != 0x72:
            return
        x = s16(boss[0x92] | (boss[0x93] << 8))
        y = s16(boss[0x94] | (boss[0x95] << 8))
        d = s8(boss[0x97])
        if v0 == 0x23 and arg2 == 1:
            self.out.append("ETF %d" % 0x14)
            self.out.append("CEO %d %d %d %d %d %d"
                            % (x, y + 0x3C, 0, d, 0x14, self.etf))
        elif v0 == 0x24 and arg2 in (5, 2):
            self.out.append("ETF %d" % 0x5B)
            self.out.append("CEO %d %d %d %d %d %d"
                            % (x - 0x3C, y - 0x73, 1, d, 0x5B,
                               self.etf))


def run_case(name, lines, checks):
    r = subprocess.run([BIN], input="\n".join(lines) + "\n",
                       capture_output=True, text=True)
    if r.returncode != 0:
        print("FALLO %s: driver rc=%d\n%s" % (name, r.returncode,
                                              r.stderr))
        return False
    mir = Mirror()
    exp = []
    mir.out = exp
    for ln in lines:
        t = ln.split()
        if t:
            mir.cmd(t)
    got = [x for x in r.stdout.splitlines() if x.strip()]
    if got != exp:
        for i, (a, b) in enumerate(zip(exp, got)):
            if a != b:
                print("FALLO %s (linea %d):\n  esperado: %s\n"
                      "  obtenido: %s" % (name, i, a, b))
                break
        else:
            print("FALLO %s: longitud %d vs %d" % (name, len(exp),
                                                   len(got)))
        return False
    checks[0] += 1
    return True


def main():
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        binp = BIN + ("_san" if "sanitize" in " ".join(flags) else "")
        srcs = [os.path.join(SRC, s) for s in SRCS]
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS,
                                         "bossready_boss_golden.c")] +
                            srcs + ["-lm", "-o", binp],
                            capture_output=True, text=True)
        if cc.returncode != 0:
            print(cc.stderr)
            return 1
        if cc.stderr.strip():
            print("WARNINGS:\n" + cc.stderr)
            return 1
        if not cases(binp):
            return 1
    print("bossready golden: OK en 2 configs")
    return 0


def cases(binp):
    checks = [0]

    def rc(name, lines):
        old = BIN
        globals()["BIN"] = binp
        ok = run_case(name, lines, checks)
        globals()["BIN"] = old
        return ok

    base = ["uw 0 2 0x72", "uw 0 0x92 0x1c2", "uw 0 0x94 0xd4",
            "ub 0 0x97 4"]

    # B1: rama 0x23 (fase 0, skn 12) con arg2 == 1; arg2 != 1 no hace
    # nada; skillNum distinto (v0 != 0x23) tampoco.
    ok = rc("ready-0x23", base + [
        "ph 0", "skn 12", "etf 0x2c", "call 0 1",
        "call 0 2", "skn 11", "call 0 1", "dump"])
    if not ok:
        return False

    # B2: rama 0x24 (fase 0, skn 13) con arg2 = 5 y 2; arg2 = 1 no hace
    # nada; offsets -0x3c/-0x73 y flag 1.
    ok = rc("ready-0x24", base + [
        "ph 0", "skn 13", "etf 0x88", "call 0 5", "call 0 2",
        "call 0 1", "dump"])
    if not ok:
        return False

    # B3: boss != 0x72 no hace nada; boss fuera de tabla (0x60) tampoco
    # (getBossDataValue -> -1); boss 0x6f (id 0, sin entradas) igual.
    ok = rc("ready-no", [
        "uw 0 2 0x71", "ph 0", "skn 12", "call 0 1", "dump",
        "uw 0 2 0x60", "call 0 1", "dump",
        "uw 0 2 0x6f", "call 0 1", "dump"])
    if not ok:
        return False

    # B4: fase 1 (skn 12 -> 0x23 en fase 1) y fase fuera de rango (se
    # fija a 0 por el port real de getBossDataValue).
    ok = rc("ready-fases", base + [
        "skn 12", "ph 1", "etf 0x2c", "call 0 1",
        "ph 5", "call 0 1", "dump"])
    if not ok:
        return False

    print("bossready golden: %d casos OK" % checks[0])
    return True


if __name__ == "__main__":
    sys.exit(main())
