#!/usr/bin/env python3
"""Golden u-BM5.87: skill effects (contract_combate §7.1/§7.2).

Espejo Python INDEPENDIENTE de combat_create_skill_screen_effect /
combat_create_skill_effect (combat.c): 1:1 con el trazado capstone fresco
(ELF 0x56ad8..0x56b3c y 0x56b5c..0x56c78). Construye el driver C en 2
configs (cc -O2 base + ASAN/UBSan) y compara la salida hook a hook.

Confirmaciones del trazado fresco (erratas/notas sobre el contrato §7):
- §7.1: setScreenEffect se llama con r0 = 0 y r1 = 0 (2 primeros args a
  0, no documentados en el contrato); color = fx_color_set[(s8)fx_color_
  tbl[fila*5+f]] (colorSet indexado por el byte de COLOR_DATA, no al
  revés); un byte de start < 0 aborta TODA la búsqueda (pop directo).
- §7.2: tipo 0x7b exige bit0 de unit[0xc] EN 0 y tipo 0x7c en 1
  (condiciones opuestas, @0x56bd6-da / @0x56be4-e8); dur para
  moving <= 1 = (s16)hit_data[skill*9] - (s8)frame_data[...];
  handle < 0 corta el bucle; bit0 de moving_data impide guardar;
  contador con wrap 9 -> 1 y store en unit + (cnt+0xc)*4 + 4.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TESTS = os.path.join(ROOT, "tests")
SRC = os.path.join(ROOT, "port", "src")
BIN = os.path.join(TESTS, "skillfx_golden")

SRCS = ("unitpool.c", "unitstat.c", "blade.c", "skill.c", "combat.c",
        "move.c", "event.c", "paperdoll.c", "unitstatus.c", "rng.c",
        "atlas.c", "raster.c", "datfile.c", "boot.c", "grp.c",
        "uitext.c", "strtable.c", "effectstate.c")


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


class Mirror:
    def __init__(self):
        self.fd = [0] * (8 * 0x28)
        self.ty = [0] * (8 * 0x28)
        self.mv = [0] * (8 * 0x28)
        self.vw = [0] * (8 * 0x28)
        self.hit = [0] * (8 * 9)
        self.srow = [0] * 3
        self.sst = [0] * 15
        self.cset = [0] * 8
        self.cidx = [0] * 15
        self.alpha = [0] * 15
        self.ftot = [0] * 15
        self.skip = [0] * 16
        self.u = [[0] * 0x1E0, [0] * 0x1E0]
        self.hnd = -1
        self.etf = 0x66
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "call":
            if t[1] == "se":
                self.screen_effect(self.u[int(t[2], 0)],
                                   int(t[3], 0))
            elif t[1] == "ce":
                self.create_effect(self.u[int(t[2], 0)],
                                   int(t[3], 0))
            return
        n = [int(x, 0) for x in t[1:]]
        if c == "fxb":
            self.fd[n[0] * 0x28 + n[1]] = n[2] & 0xFF
        elif c == "tyb":
            self.ty[n[0] * 0x28 + n[1]] = s16(n[2])
        elif c == "mvb":
            self.mv[n[0] * 0x28 + n[1]] = n[2] & 0xFF
        elif c == "vwb":
            self.vw[n[0] * 0x28 + n[1]] = n[2] & 0xFF
        elif c == "hit":
            self.hit[n[0] * 9] = s16(n[1])
        elif c == "srow":
            self.srow[n[0]] = n[1] & 0xFF
        elif c == "sst":
            self.sst[n[0] * 5 + n[1]] = n[2] & 0xFF
        elif c == "cidx":
            self.cidx[n[0]] = s8(n[1])
        elif c == "cset":
            self.cset[n[0]] = n[1]
        elif c == "alpha":
            self.alpha[n[0]] = s16(n[1])
        elif c == "ftot":
            self.ftot[n[0]] = s8(n[1])
        elif c == "skip":
            self.skip[n[0] * 4] = s16(n[1])
            self.skip[n[0] * 4 + 3] = s16(n[2])
        elif c == "hnd":
            self.hnd = n[0]
        elif c == "etf":
            self.etf = n[0]
        elif c == "ub":
            self.u[n[0]][n[1]] = n[2] & 0xFF
        elif c == "uw":
            u = self.u[n[0]]
            u[n[1]] = n[2] & 0xFF
            u[n[1] + 1] = (n[2] >> 8) & 0xFF
        elif c == "dump":
            u = self.u[0]
            line = "C %d" % u[0x30]
            for j in range(4):
                off = 0x34 + j * 4
                v = u[off] | (u[off + 1] << 8) | (u[off + 2] << 16) | \
                    (u[off + 3] << 24)
                if v >= 0x80000000:
                    v -= 0x100000000
                line += " %d" % v
            self.out.append(line)

    def screen_effect(self, u, frame):
        skill = u[4] | (u[5] << 8) | (u[6] << 16) | (u[7] << 24)
        for row in range(3):
            if s8(self.srow[row]) != skill:
                continue
            hit = False
            abort = False
            for f in range(5):
                sf = s8(self.sst[row * 5 + f])
                if sf < 0:
                    abort = True
                    break
                if sf != frame:
                    continue
                idx = row * 5 + f
                color = self.cset[self.cidx[idx]]
                self.out.append("SE 0 0 %d %d %d"
                                % (color, self.alpha[idx],
                                   self.ftot[idx]))
                hit = True
                break
            if hit or abort:
                return

    def skipped(self, skill, frame):
        """skipMakeEffect @0x56a9c (port real effectstate): la ULTIMA
        entrada con id == skill gana; frame == entry[3] -> 0; si no,
        (frame - entry[2]) != 0; sin match -> 0."""
        res = 0
        for j in range(4):
            if self.skip[j * 4] == skill:
                if frame == self.skip[j * 4 + 3]:
                    res = 0
                else:
                    res = 1 if frame != self.skip[j * 4 + 2] else 0
        return res

    def create_effect(self, u, frame):
        skill = u[4] | (u[5] << 8) | (u[6] << 16) | (u[7] << 24)
        cnt = u[0x30]
        self.screen_effect(u, frame)
        if skill == 3 or skill == 0x14:
            cnt = 0
        base = skill * 0x28
        for i in range(0x28):
            f = s8(self.fd[base + i])
            if f < 0:
                break
            if f != frame:
                continue
            tipo = self.ty[base + i]
            if s8(u[0xD]) > 0 and self.skipped(skill, tipo):
                continue
            if tipo == 0x7B and (u[0xC] & 1):
                continue
            if tipo == 0x7C and not (u[0xC] & 1):
                continue
            if s8(self.mv[base + i]) <= 1:
                dur = self.hit[skill * 9] - f
            else:
                self.out.append("ETF %d" % tipo)
                dur = self.etf
            a1 = u[0x20] | (u[0x21] << 8) | (u[0x22] << 16) | \
                (u[0x23] << 24)
            a2 = u[0x24] | (u[0x25] << 8) | (u[0x26] << 16) | \
                (u[0x27] << 24)
            if a1 >= 0x80000000:
                a1 -= 0x100000000
            if a2 >= 0x80000000:
                a2 -= 0x100000000
            self.out.append("CEO %d %d %d %d %d %d"
                            % (a1, a2, self.vw[base + i], s8(u[0xC]),
                               tipo, dur))
            if self.hnd < 0:
                break
            if self.mv[base + i] & 1:
                continue
            off = (s8(cnt) + 0xC) * 4 + 4
            h = self.hnd & 0xFFFFFFFF
            u[off] = h & 0xFF
            u[off + 1] = (h >> 8) & 0xFF
            u[off + 2] = (h >> 16) & 0xFF
            u[off + 3] = (h >> 24) & 0xFF
            cnt = 0 if s8(cnt) == 9 else (cnt + 1) & 0xFF
            u[0x30] = cnt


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
                                         "skillfx_golden.c")] +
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
    print("skillfx golden: OK en 2 configs")
    return 0


def cases(binp):
    checks = [0]

    def rc(name, lines):
        old = BIN
        globals()["BIN"] = binp
        ok = run_case(name, lines, checks)
        globals()["BIN"] = old
        return ok

    # S1: createSkillScreenEffect — acierto en fila 0 (frame 2), fallo de
    # skill, fallo de frame y abort por terminador < 0.
    ok = rc("screen-hit", [
        "srow 0 5", "srow 1 6", "sst 0 2 2", "sst 0 3 -1",
        "cidx 2 1", "cset 1 0x1234", "alpha 2 0x60", "ftot 2 0x14",
        "uw 0 4 5",
        "call se 0 2", "call se 0 3",
        "uw 0 4 7", "call se 0 2",
        "sst 1 0 1", "uw 0 4 6", "call se 0 2",
        "sst 1 0 -1", "call se 0 1", "dump"])
    if not ok:
        return False

    # S2: createSkillEffect básico — 1 efecto con dur = hit - f, store en
    # unit+0x34, contador 0 -> 1; SE emitido antes del CEO.
    ok = rc("ce-basico", [
        "uw 0 4 5", "ub 0 0x30 0", "uw 0 0x20 0x1111", "uw 0 0x22 2",
        "uw 0 0x24 0x2222", "uw 0 0x26 3",
        "fxb 5 1 3", "tyb 5 1 0x18", "mvb 5 1 0", "vwb 5 1 7",
        "hit 5 0x50", "hnd 0x33",
        "call ce 0 3", "dump"])
    if not ok:
        return False

    # S3: wrap del contador 9 -> 1 (store en unit+0x64) y f < 0 corta.
    ok = rc("ce-wrap9", [
        "uw 0 4 5", "ub 0 0x30 9", "hnd 0x44",
        "fxb 5 0 1", "tyb 5 0 0x20", "mvb 5 0 0", "hit 5 9",
        "fxb 5 1 -1", "fxb 5 2 1", "tyb 5 2 0x20",
        "call ce 0 1", "dump"])
    if not ok:
        return False

    # S4: skipMakeEffect (unit[0xd] > 0) salta el efecto; con unit[0xd]=0
    # no salta; con unit[0xd]>0 y tipo fuera de la tabla tampoco.
    ok = rc("ce-skip", [
        "uw 0 4 5", "hnd 0x33", "hit 5 0x30",
        "fxb 5 0 1", "tyb 5 0 0x18", "mvb 5 0 0",
        "fxb 5 1 1", "tyb 5 1 0x19", "mvb 5 1 0",
        "skip 0 5 0x18",
        "ub 0 0xd 5", "call ce 0 1", "dump",
        "ub 0 0xd 0", "ub 0 0x30 0", "call ce 0 1", "dump"])
    if not ok:
        return False

    # S5: gates 0x7b/0x7c con bit0 de unit[0xc] (condiciones opuestas) y
    # dur por effectTotalFrame (mov > 1) con bit0 de moving que impide
    # guardar.
    ok = rc("ce-gates", [
        "uw 0 4 5", "hnd 0x55", "etf 0x2c",
        "fxb 5 0 1", "tyb 5 0 0x7b", "mvb 5 0 0",
        "fxb 5 1 1", "tyb 5 1 0x7c", "mvb 5 1 0",
        "ub 0 0xc 1", "call ce 0 1", "dump",
        "ub 0 0xc 0", "ub 0 0x30 0", "call ce 0 1", "dump",
        "fxb 5 2 1", "tyb 5 2 0x33", "mvb 5 2 2",
        "fxb 5 3 1", "tyb 5 3 0x34", "mvb 5 3 3",
        "ub 0 0x30 0", "call ce 0 1", "dump"])
    if not ok:
        return False

    # S6: handle < 0 corta el bucle; skills 3/0x14 resetean el contador;
    # frame sin match no hace nada.
    ok = rc("ce-neg-reset", [
        "hnd -1", "etf 0x10",
        "fxb 3 0 1", "tyb 3 0 0x40", "mvb 3 0 2",
        "fxb 3 1 1", "tyb 3 1 0x41", "mvb 3 1 2",
        "uw 0 4 3", "ub 0 0x30 5", "call ce 0 1", "dump",
        "hnd 0x66", "ub 0 0x30 5", "call ce 0 9", "dump"])
    if not ok:
        return False

    print("skillfx golden: %d casos OK" % checks[0])
    return True


if __name__ == "__main__":
    sys.exit(main())
