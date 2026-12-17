#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""Golden u-BM5.89: updateAllSkillObject @0x6b990 (contract_combate
§8.1). Espejo Python independiente del binario (trazado insn a insn
@0x6b990..0x6ba5c):
- tick: bound = contador VIVO re-leido en cada chequeo; slot NULL ->
  return de la funcion entera; rec[0x28]++ y updateSkill (hook CSE
  con el cnt ya incrementado, capturado una vez); si rec[0x28] >=
  rec[0x2c] -> rec[0] = -1 y flag = 1.
- flag == 0 -> return; si no flag = 0.
- sort: burbujeo estable ascendente por rec[0] con bound = el ultimo
  contador vivo del tick (NO el snapshot); swap si rec_i[0] <
  rec_j[0] re-leyendo el slot i en cada paso.
- compact con bound = SNAPSHOT del contador al inicio: slot con
  rec[0] < 0 -> m_pstSkill[i] = i (el INDICE, errata del contrato
  que decia NULL) y contador--.
El binario manda; el espejo replica la semantica exacta."""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.dirname(os.path.abspath(__file__))
BIN = os.path.join(TESTS, "updateallskill_golden")

SRCS = ("blade.c", "skill.c", "combat.c", "move.c",
        "unitpool.c", "event.c", "paperdoll.c", "unitstat.c",
        "unitstatus.c", "rng.c", "atlas.c", "raster.c",
        "datfile.c", "boot.c", "grp.c", "uitext.c",
        "strtable.c", "effectstate.c")

N_REC = 6
N_SLOT = 8


class Estado(object):
    def __init__(self):
        self.recs = [{"d0": 0, "skill": 0, "cnt": 0, "dur": 0}
                     for _ in range(N_REC)]
        self.slots = [None] * N_SLOT
        self.active = 0
        self.flag = 0

    def mk(self, i, skill, dur):
        r = self.recs[i]
        r["d0"] = i
        r["skill"] = skill
        r["cnt"] = -1
        r["dur"] = dur

    def d0(self, slot):
        if slot is None:
            return None
        if isinstance(slot, int):
            raise AssertionError("deref de slot crudo %r" % (slot,))
        return self.recs[slot[1]]["d0"]


def upd(st):
    out = []
    snapshot = st.active
    i = 0
    while True:
        live = st.active
        if i >= live:
            break
        s = st.slots[i]
        if s is None:
            return out, "return"
        rec = st.recs[s[1]]
        rec["cnt"] += 1
        out.append("CSE %d" % rec["cnt"])
        if rec["cnt"] >= rec["dur"]:
            rec["d0"] = -1
            st.flag = 1
        i += 1
    if not st.flag:
        return out, "fin"
    st.flag = 0
    for i in range(live):
        if st.d0(st.slots[i]) >= 0:
            continue
        pi = st.slots[i]
        for j in range(i + 1, live):
            pj = st.slots[j]
            if st.d0(pi) < st.d0(pj):
                st.slots[j] = pi
                st.slots[i] = pj
                pi = pj
    for i in range(snapshot):
        if st.d0(st.slots[i]) < 0:
            st.slots[i] = i
            st.active -= 1
    return out, "fin"


def dump(st):
    lines = ["C %d" % st.active, "F %d" % st.flag]
    for i in range(N_SLOT):
        s = st.slots[i]
        if s is None:
            v = 0
        elif isinstance(s, int):
            v = s
        else:
            v = s[1]
        lines.append("S %d %d" % (i, v))
    for j in range(N_REC):
        r = st.recs[j]
        lines.append("R %d %d %d %d %d" %
                     (j, r["d0"], r["skill"], r["cnt"], r["dur"]))
    return lines


def construir(cmds):
    st = Estado()
    for c in cmds.split("\n"):
        p = c.split()
        if not p:
            continue
        if p[0] == "mk":
            st.mk(int(p[1], 0), int(p[2], 0), int(p[3], 0))
        elif p[0] == "cnt":
            st.active = int(p[1], 0)
        elif p[0] == "flag":
            st.flag = int(p[1], 0)
        elif p[0] == "slot":
            v = p[2]
            if v.startswith("p"):
                st.slots[int(p[1], 0)] = ("R", int(v[1:], 0))
            else:
                st.slots[int(p[1], 0)] = int(v, 0)
                if int(v, 0) == 0:
                    st.slots[int(p[1], 0)] = None
        elif p[0] == "rec":
            campo = ("cnt" if int(p[2], 0) == 0x28 else
                     ("dur" if int(p[2], 0) == 0x2c else
                      ("d0" if int(p[2], 0) == 0 else "skill")))
            v = int(p[3], 0)
            if v >= 0x80000000:
                v -= 0x100000000
            st.recs[int(p[1], 0)][campo] = v
        elif p[0] == "upd":
            out, _ = upd(st)
            st.salida = out
        elif p[0] == "dump":
            st.dump = dump(st)
    return st


def run_case(name, cmds, checks):
    st = construir(cmds)
    st.dump = dump(st)
    inp = cmds + "\ndump\n"
    p = subprocess.run([BIN], input=inp, capture_output=True,
                       text=True, timeout=60)
    lineas = [x for x in p.stdout.strip().split("\n") if x]
    esperado = st.salida + st.dump
    if lineas != esperado:
        print("FALLO %s:" % name)
        print("  esperado: %r" % (esperado,))
        print("  obtenido: %r" % (lineas,))
        if p.stderr.strip():
            print("  stderr: %s" % p.stderr.strip()[:400])
        return False
    checks[0] += 1
    return True


def cases(binp):
    checks = [0]

    def rc(name, cmds):
        old = BIN
        globals()["BIN"] = binp
        ok = run_case(name, cmds, checks)
        globals()["BIN"] = old
        return ok

    ok = rc("tick_normal", "\n".join([
        "mk 0 3 100", "mk 1 5 100",
        "slot 0 p0", "slot 1 p1", "cnt 2", "flag 0",
        "rec 0 0x28 40", "rec 1 0x28 60", "upd",
    ])) and rc("frame_fin", "\n".join([
        "mk 0 3 50", "mk 1 5 90", "mk 2 7 90",
        "slot 0 p0", "slot 1 p1", "slot 2 p2", "cnt 3", "flag 0",
        "rec 0 0x28 48", "rec 1 0x28 30", "rec 2 0x28 89", "upd",
    ])) and rc("slot_null_corta", "\n".join([
        "mk 1 5 90",
        "slot 0 0", "slot 1 p1", "cnt 2", "flag 1",
        "rec 1 0x28 30", "upd",
    ])) and rc("flag_en_0_no_sort", "\n".join([
        "mk 0 3 100", "mk 1 5 100",
        "slot 0 p0", "slot 1 p1", "cnt 2", "flag 0",
        "rec 0 0 0xffffffff", "rec 0 0x28 10",
        "rec 1 0x28 20", "upd",
    ])) and rc("sort_estable", "\n".join([
        "mk 0 3 100", "mk 1 5 100", "mk 2 7 100", "mk 3 9 100",
        "slot 0 p0", "slot 1 p1", "slot 2 p2", "slot 3 p3",
        "cnt 4", "flag 1",
        "rec 1 0 0xffffffff", "rec 3 0 0xffffffff",
        "rec 0 0x28 1", "rec 1 0x28 1", "rec 2 0x28 1",
        "rec 3 0x28 1", "rec 0 0x2c 90", "rec 1 0x2c 90",
        "rec 2 0x2c 90", "rec 3 0x2c 90", "upd",
    ])) and rc("compact_snapshot", "\n".join([
        "mk 0 3 100", "mk 1 5 100", "mk 2 7 100",
        "slot 0 p0", "slot 1 p1", "slot 2 p2", "cnt 3", "flag 1",
        "rec 0 0 0xffffffff", "rec 1 0 0xffffffff",
        "rec 0 0x28 1", "rec 1 0x28 1", "rec 2 0x28 1",
        "rec 0 0x2c 90", "rec 1 0x2c 90", "rec 2 0x2c 90", "upd",
    ]))
    print("updateallskill golden: %d casos OK" % checks[0]
          if ok else "updateallskill golden: FALLO")
    return ok


def main():
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        binp = BIN + ("_san" if "sanitize" in " ".join(flags) else "")
        srcs = [os.path.join(SRC, nom) for nom in SRCS]
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS,
                                         "updateallskill_golden.c")] +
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
    print("updateallskill golden: OK en 2 configs")
    return 0


if __name__ == "__main__":
    sys.exit(main())
