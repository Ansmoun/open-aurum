#!/usr/bin/env python3
"""Golden test de setUnitStatus @0x68df0 + updateUnitActionCount @0x68ecc +
spawnBossMonster @0x6ccb4.

Referencia independiente en Python traducida del pseudocodigo
(extracted/pdc/setUnitStatus.c, updateUnitActionCount.c,
spawnBossMonster.c). Compara la traza completa contra el modo CLI
`unitstat` del port C.

Notas verificadas contra asm:
- El frame (u16 @0xac) se incrementa y se resetea a 0 si supera 0x752f.
- setUnitStatus resetea el frame SOLO si el status cambia.
- El byte de pausa (global doble-deref @0x893A0) se escribe a 0 cuando una
  unidad heroe entra en status 4 o 0xb; updateUnitActionCount solo
  decrementa los timers si ese byte es 0 y unit[0xa6] != 2.
- spawnMonster recibe 3 args reales (unit, evento s16, cantidad); los
  arg4/5 del pdc son basura de registro (hallazgos 20.8).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

TINT_NONE = 0xFFFFFF


class LCG:
    def __init__(self, seed):
        self.s = seed & 0xFFFFFFFF

    def rng(self, n):
        self.s = (self.s * 1103515245 + 12345) & 0xFFFFFFFF
        if n <= 0:
            return self.s >> 16
        return (self.s >> 16) % n


def unit_set_status(u, status, rng, pause):
    """Traduccion de setUnitStatus @0x68df0. pause = [byte]."""
    if u["st"] != status:
        u["fr"] = 0
    u["st"] = status if status < 128 else status - 256

    if status == 5:
        if u["fr"] == 0:
            b = u["c9"]
            if b != 2 and b != 4:
                u["ca"] = b
                u["d0"] = u["cc"]
                if b < 8:
                    mask = 1 << b
                    if mask & 0xB9 == 0:
                        if mask & 6 == 0:
                            return
                        u["c9"] = 2
                        tint = 10
                    else:
                        u["c9"] = 4
                        tint = TINT_NONE
                    u["cc"] = tint
        return
    if status < 6:
        if status != 4:
            return
    elif status != 0xB:
        if status != 0x2D:
            return
        if u["cc"] == TINT_NONE:
            u["c9"] = 0
        return
    # status 4 o 0xb: heroe -> pause = 0
    pause[0] = 0
    if u["st"] == 4 and u["f12"] == 10 and rng(0x5A):
        u["f14"] = 0


def unit_update_action_count(u, pause_byte):
    u["fr"] = (u["fr"] + 1) & 0xFFFF
    if 0x752F < u["fr"]:
        u["fr"] = 0
    if pause_byte == 0 and u["a6"] != 2:
        if u["ae"] > 0:
            u["ae"] -= 1
        if u["b8"] > 0:
            u["b8"] -= 1


def boss_spawn_monster(boss_id, gate71):
    if boss_id == 0x71:
        if gate71 not in (0, 1, 2):
            return None
        return (0xEA, 4)
    if boss_id == 0x70:
        return (0xEA, 3)
    if boss_id == 0x6F:
        return (0x91, 3)
    return (0xEA, 5)


def simulate(statuses, updates, seed, a6, pause_init, c9, cc, f12, boss_id,
             gate71):
    u = {"st": 0, "fr": 0, "ae": 0, "b8": 0, "c9": c9, "ca": 0, "cc": cc,
         "d0": 0, "a6": a6, "f12": f12, "f14": 7}
    pause = [pause_init]
    rng_lcg = LCG(seed)
    out = ["INIT st=%d fr=%d ae=%d b8=%d c9=%d ca=%d cc=%d d0=%d pause=%d"
           % (u["st"], u["fr"], u["ae"], u["b8"], u["c9"], u["ca"], u["cc"],
              u["d0"], pause[0])]
    for st in statuses:
        unit_set_status(u, st, rng_lcg.rng, pause)
        out.append("SET st=%d fr=%d c9=%d ca=%d cc=%d d0=%d pause=%d"
                   % (u["st"], u["fr"], u["c9"], u["ca"], u["cc"], u["d0"],
                      pause[0]))
        for _ in range(updates):
            unit_update_action_count(u, pause[0])
            out.append("UPD fr=%d ae=%d b8=%d" % (u["fr"], u["ae"], u["b8"]))
    sp = boss_spawn_monster(boss_id, gate71)
    if sp is not None:
        out.append("SPAWN %d %d" % sp)
    return out


def run_cli(statuses, updates, seed, a6, pause, c9, cc, f12, boss_id, gate71):
    cmd = [BIN, "x", "unitstat", ",".join(str(s) for s in statuses),
           str(updates), str(seed), str(a6), str(pause), str(c9), hex(cc),
           str(f12), hex(boss_id), str(gate71)]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        return ["CLI-ERROR rc=%d %s" % (r.returncode, r.stderr.strip())]
    return r.stdout.strip().split("\n")


def main():
    statuses_pool = [5, 4, 0xB, 0x2D, 2, 7, 10, 0x10]
    tints = [0xFFFFFF, 10, 0x87D2EE, 0]
    modes = [0, 1, 2, 3, 4, 5, 6, 7, 8]
    bosses = [0x6F, 0x70, 0x71, 0x72, 0x6E]
    cases = 0
    fails = 0
    for seed in (1, 7, 12345):
        for a6 in (0, 2):
            for pause in (0, 1):
                for mode in modes:
                    for tint in (0xFFFFFF, 0):
                        for f12 in (0, 10):
                            for boss_id, gate in ((b, g) for b in bosses
                                                  for g in (0, 1, 2, 3)):
                                # frame wrap: 3 updates desde fr=0 no alcanza
                                # el cap; cubrir el wrap con updates grandes
                                sts = statuses_pool[: (cases % 4) + 4]
                                c = run_cli(sts, 3, seed, a6, pause, mode,
                                            tint, f12, boss_id, gate)
                                ref = simulate(sts, 3, seed, a6, pause, mode,
                                               tint, f12, boss_id, gate)
                                cases += 1
                                if c != ref:
                                    fails += 1
                                    if fails <= 3:
                                        print("FALLA seed=%d a6=%d pause=%d "
                                              "mode=%d tint=%x f12=%d boss=%x "
                                              "gate=%d"
                                              % (seed, a6, pause, mode, tint,
                                                 f12, boss_id, gate))
                                        for i, (a, b) in enumerate(
                                                zip(c, ref)):
                                            if a != b:
                                                print("  linea %d:\n    C     : %s\n"
                                                      "    py ref: %s"
                                                      % (i, a, b))
                                                break
    # caso de wrap del frame (cap 29999)
    for fr0, ups in ((0, 30001), (29995, 10)):
        c = run_cli([2], ups, 3, 0, 1, 0, 0xFFFFFF, 0, 0x6F, 0)
        ref = simulate([2], ups, 3, 0, 1, 0, 0xFFFFFF, 0, 0x6F, 0)
        cases += 1
        if c != ref:
            fails += 1
            print("FALLA wrap fr0=%d ups=%d" % (fr0, ups))
            for i, (a, b) in enumerate(zip(c, ref)):
                if a != b:
                    print("  linea %d:\n    C     : %s\n    py ref: %s"
                          % (i, a, b))
                    break
    print("unitstat_test: %d checks ok, %d casos fallidos (de %d)"
          % (cases - fails, fails, cases))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
