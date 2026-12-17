#!/usr/bin/env python3
"""Golden u-BM5.85: cluster unidades en campo (contract_combate §12).

Espejo Python INDEPENDIENTE de unitpool_* (unitpool.c): 1:1 con el
trazado capstone fresco (ELF 0x47088/0x23624/0x47b22/0x47cd0/0x49338).
Construye el driver C en 2 configs (cc -O2 base + ASAN/UBSan) y
compara la salida hook a hook.

Confirmaciones del trazado fresco:
- §12.1: lista tipo 1 en unitIndex+0xa0, contador unitIndexCount[1];
  slots = indices de unidad en el host (convencion addNewUnit).
- §12.2: QUIRK del pdc CONFIRMADO: el bucle exterior corre DOS veces
  (r2 = 2, pasada identica); filas leidas una vez (+0x5155), columnas
  por fila (+0x5156), avance 0x33/fila, buffer +0x472c.
- §12.3/§12.4: cuerpos identicos byte a byte (alias historico).
- §12.5: arg1 sin uso (r0 no se toca); entradas 1..count-1 con estado
  4 via setUnitStatus (port real).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
TESTS = os.path.join(ROOT, "tests")
SRC = os.path.join(ROOT, "port", "src")
BIN = os.path.join(TESTS, "fieldunits_golden")

SRCS = ("unitpool.c", "unitstat.c", "blade.c", "skill.c", "combat.c",
        "move.c", "event.c", "paperdoll.c", "unitstatus.c", "rng.c",
        "atlas.c", "raster.c", "datfile.c", "boot.c", "grp.c",
        "uitext.c", "strtable.c",
        "effectstate.c")


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


class Mirror:
    def __init__(self):
        self.cnt = [0] * 4
        self.lst = [0] * 0x50
        self.u = [[0] * 0x1E0 for _ in range(4)]
        self.b = [0] * 0x5200
        self.out = []

    def cmd(self, t):
        c = t[0]
        if c == "cnt":
            self.cnt[int(t[1], 0)] = int(t[2], 0) & 0xFF
        elif c == "ent":
            self.lst[int(t[1], 0) * 0xA0 // 4 + int(t[2], 0)] = \
                int(t[3], 0)
        elif c == "uw":
            u = self.u[int(t[1], 0)]
            off = int(t[2], 0)
            v = int(t[3], 0)
            u[off] = v & 0xFF
            u[off + 1] = (v >> 8) & 0xFF
        elif c == "ub":
            self.u[int(t[1], 0)][int(t[2], 0)] = int(t[3], 0) & 0xFF
        elif c == "rows":
            self.b[0x5155] = int(t[1], 0) & 0xFF
        elif c == "cols":
            self.b[0x5156] = int(t[1], 0) & 0xFF
        elif c == "cell":
            self.b[0x472C + 0x33 * int(t[1], 0) + int(t[2], 0)] = \
                int(t[3], 0) & 0xFF
        elif c == "call":
            w = t[1][0]
            if w == "c":
                self.check_remove()
            elif w == "p":
                self.clear_pos()
            elif w == "o":
                r = self.close_impl(int(t[2], 0), int(t[3], 0),
                                    int(t[4], 0), int(t[5], 0))
                self.out.append("O %d" % r)
            elif w == "u":
                r = self.close_impl(int(t[2], 0), int(t[3], 0),
                                    int(t[4], 0), int(t[5], 0))
                self.out.append("UP %d" % r)
            elif w == "m":
                self.destroy_monster()
        elif c == "dump":
            self.out.append("C %d %d %d %d" % tuple(self.cnt))
            self.out.append("L " + " ".join(
                str(self.lst[0xA0 // 4 + j]) for j in range(4)))
            self.out.append("U " + " ".join(
                "%d/%d" % (self.u[j][0x96], self.u[j][0xD8])
                for j in range(4)))
            self.out.append("B " + " ".join(
                str(self.b[0x472C + j]) for j in range(4)))

    def check_remove(self):
        n = s8(self.cnt[1])
        for i in range(n):
            idx = self.lst[0xA0 // 4 + i]
            self.out.append("RET %d" % self.u[idx][0])
            self.u[idx][0xD8] = 0
        self.cnt[1] = 0

    def clear_pos(self):
        rows = s8(self.b[0x5155])
        for _ in range(2):
            for i in range(rows):
                cols = s8(self.b[0x5156])
                base = 0x472C + i * 0x33
                for j in range(cols):
                    self.b[base + j] = 0xFF

    def close_impl(self, idx, x, y, radio):
        u = self.u[idx]
        dx = u[0x92] | (u[0x93] << 8)
        dy = u[0x94] | (u[0x95] << 8)
        dx = dx - 0x10000 if dx >= 0x8000 else dx
        dx -= x
        dy = dy - 0x10000 if dy >= 0x8000 else dy
        dy -= y
        d2 = dx * dx + dy * dy
        d1 = radio * radio
        r = (d2 >> 31) + (d1 >> 31)
        if (d1 & 0xFFFFFFFF) >= (d2 & 0xFFFFFFFF):
            r += 1
        return r & 0xFF

    def destroy_monster(self):
        n = s8(self.cnt[1])
        for i in range(1, n):
            idx = self.lst[0xA4 // 4 + i - 1]
            u = self.u[idx]
            if u[0x96] != 4:
                u[0xAC] = 0
                u[0xAD] = 0
            u[0x96] = 4 & 0xFF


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
                                         "fieldunits_golden.c")] +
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
    print("fieldunits golden: OK en 2 configs")
    return 0


def cases(binp):
    checks = [0]

    def rc(name, lines):
        old = BIN
        globals()["BIN"] = binp
        ok = run_case(name, lines, checks)
        globals()["BIN"] = old
        return ok

    # U1: checkAndRemoveWarUnitToTarget — 3 unidades, RET en orden y
    # contador a 0; con contador 0 no emite nada.
    ok = rc("check-remove", [
        "cnt 1 3", "ent 1 0 1", "ent 1 1 2", "ent 1 2 3",
        "ub 1 0 1", "ub 2 0 2", "ub 3 0 3",
        "ub 2 0xd8 1", "ub 3 0xd8 1",
        "call c", "dump",
        "call c", "dump"])
    if not ok:
        return False

    # U2: clearUnitPosition — dos pasadas (idempotente), filas/columnas
    # con tablero parcialmente ocupado.
    ok = rc("clear-position", [
        "rows 3", "cols 4",
        "cell 0 0 1", "cell 1 2 7", "cell 2 3 9", "cell 0 3 0xff",
        "call p", "dump",
        "cell 1 1 5", "call p", "dump"])
    if not ok:
        return False

    # U3: closeUnitBetweenO/UP — dentro, fuera, borde exacto y radio
    # negativo (d1<0).
    ok = rc("close-between", [
        "uw 1 0x92 10", "uw 1 0x94 10",
        "call o 1 12 10 3", "call o 1 300 10 5",
        "call o 1 10 10 0", "call o 1 11 10 1",
        "call up 1 12 10 3", "call up 1 300 10 5",
        "call o 1 14 10 4"])
    if not ok:
        return False

    # U4: destroyMonster — entradas 1..n-1 con estado 4, la entrada 0
    # intacta; contador 0/1 no hace nada; arg ignorado.
    ok = rc("destroy-monster", [
        "cnt 1 3", "ent 1 0 0", "ent 1 1 1", "ent 1 2 2",
        "ub 1 0 1", "ub 2 0 2",
        "ub 1 0x96 2", "uw 1 0xac 0x1234",
        "call m 7", "dump",
        "cnt 1 1", "call m 0", "dump",
        "cnt 1 0", "call m 0", "dump"])
    if not ok:
        return False

    print("fieldunits golden: %d casos OK" % checks[0])
    return True


if __name__ == "__main__":
    sys.exit(main())
