#!/usr/bin/env python3
"""Golden del cluster boss-AI u295a — setBossTargetArea @0x5cb34,
moveBoss2Target @0x5cc30 y checkPositionMoveBoss @0x23810 (ELF).

El espejo se calcula desde el ASM, no desde el C del port:

- checkPositionMoveBoss @0x23810 insn a insn: bounds (s8 en +0x5155/
  +0x5156), occ = (s8)board[x*0x33+y+0x472c]; bloque de margen SOLO si
  occ s8 en [0,0x7e] (@0x23848 beq / @0x2384a mvns+bpl) y el tipo de
  unit_idx (@0x23864, s16 @units+idx*0x1e0+0xa6) es 1 -> exige
  y>0/x>0/x<w-1/y<h-1 (@0x2386a..80); occ==-1 -> 1 (@0x23884 adds+beq);
  occ==unit_idx -> 1 (@0x2388c); occ==0x7f -> 0 (@0x23892); tipo de occ
  (@0x238a6) == 2 -> 0 (@0x238aa); COLA CORREGIDA en u542: el sbcs
  @0x238b0 usa el carry del subs r3,r0,#1 previo (@0x238ae, C = dir!=0),
  que pisa el carry del cmp tipo,#2 -> retorno (strict != 0); el tipo
  solo veta por igualdad (beq). La hipotesis u295a "(u32)tipo > 2" era
  incorrecta. El unico caller (moveBoss2Target @0x5cca4) pasa 0.
  Corrige el QUIRK del pdc (contract_combate §15.2: occ==0x7f -> 0, y
  las lecturas son unit_idx/occ, no y*480). occ < -1 lee la guardia a
  cero previa al pool (units+occ*0x1e0+0xa6 con occ negativo en el
  binario): tipo 0, no vetado -> cola (strict != 0).
- setBossTargetArea @0x5cb34: e = bossArea + bossAreaIndex*4; x=e[0],
  y=e[1]; x += getRandom(e[2]) @0x5cb58, y += getRandom(e[3])
  @0x5cb60; setNewTarget(u, 2, (s16)x, (s16)y, -1) @0x5cb78.
- moveBoss2Target @0x5cc30: moveFieldUnitToTarget(u,1) @0x5cc36
  (espejo eai_mft de combo_test.py, golden u70); llegada modo 2
  @0x5cc44..0x5cc6c -> 1; frame (s16)u[0xac] @0x5cc74: >0x45 -> 1,
  <=0x1d -> 0; resto checkPositionMoveBoss(fieldMap, cPtO(u[0xa2]),
  cPtO(u[0xa4]), (s8)u[0], 0) @0x5cc82..a4 y rsbs/adcs @0x5cca8:
  1 si el check devuelve <= 0.

Compila tests/bosstgt_golden.c + port/src/{boss,bossanim,enemyai,
unitpool}.c (driver stdin-driven). El getRandom del motor @0x6baf4 se
modela con el mismo LCG en ambos lados (state*1103515245+12345, v =
state>>16, n<=0 -> v, sino v%n) y cada llamada se compara (lineas RNG).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/bosstgt_golden_bin"

sys.path.insert(0, TESTS)
import combo_test as ct  # noqa: E402  (espejo eai_mft/setNewTarget, u70)

BOSS_IDX = 7

FAILS = []


def s8(v):
    return ct.s8(v)


def s16(v):
    return ct.s16(v)


def rd16(buf, off):
    return s16(struct.unpack_from("<H", buf, off)[0])


def wr16(buf, off, v):
    struct.pack_into("<H", buf, off, v & 0xFFFF)


class BossRng:
    """getRandom @0x6baf4 modelado con el LCG del driver."""

    def __init__(self, log):
        self.state = 0x1234
        self.log = log

    def __call__(self, n):
        self.state = (self.state * 1103515245 + 12345) & 0xFFFFFFFF
        v = self.state >> 16
        r = v if n <= 0 else v % n
        self.log.append("RNG %d %d" % (n, r))
        return r


def boss_check_pos(board, units, x, y, unit_idx, strict=0):
    """checkPositionMoveBoss @0x23810 (desde el ASM)."""
    if y < 0 or x < 0:
        return 0
    w = s8(board[0x5155])
    if x >= w:
        return 0
    h = s8(board[0x5156])
    if y >= h:
        return 0
    occ = s8(board[x * 0x33 + y + 0x4728 + 4])
    if occ != 0x7F and occ >= 0:
        if rd16(units[unit_idx], 0xA6) == 1:
            if y <= 0 or x <= 0 or x >= w - 1 or y >= h - 1:
                return 0
    if occ == -1:
        return 1
    if occ == unit_idx:
        return 1
    if occ == 0x7F:
        return 0
    if occ < -1:
        return 1 if strict else 0    # guardia a cero: tipo 0, no vetado
    t = rd16(units[occ], 0xA6)
    if t == 2:
        return 0
    return 1 if strict else 0


def boss_sta(env, u, area, aidx, rng):
    """setBossTargetArea @0x5cb34 (desde el ASM)."""
    e = area[aidx * 4:aidx * 4 + 4]
    x = e[0] + rng(e[2])
    y = e[1] + rng(e[3])
    env.eai_set_new_target(u, 2, s16(x & 0xFFFF), s16(y & 0xFFFF), -1)


def boss_m2t(env, u, rng):
    """moveBoss2Target @0x5cc30 (desde el ASM; mft via espejo u70)."""
    env.eai_mft(u, 1)
    if rd16(u, 0xA0) == 2:
        if rd16(u, 0x92) == rd16(u, 0xA2) and \
                rd16(u, 0xA4) == rd16(u, 0x94):
            return 1
        f = rd16(u, 0xAC)
        if f > 0x45:
            return 1
        if f <= 0x1D:
            return 0
        tx = ct.c_div(rd16(u, 0xA2), 18)
        ty = ct.c_div(rd16(u, 0xA4), 18)
        ok = boss_check_pos(env.board, env.units, tx, ty, s8(u[0]), 0)
        return 1 if ok <= 0 else 0
    return 1


class BossEnv(ct.ComboEnv):
    """ComboEnv + log de RNG compartido (driver usa un solo LCG)."""

    def __init__(self):
        super().__init__()
        self.rnglog = []
        self._rng = BossRng(self.rnglog)
        self.units[BOSS_IDX][0] = BOSS_IDX

    def eai_rand_less(self, n):
        return self._rng(n)


def dump_mirror(env):
    u = env.units[BOSS_IDX]
    return "U a0=%d a2=%d a4=%d x=%d y=%d ac=%d b4=%d" % (
        rd16(u, 0xA0), rd16(u, 0xA2), rd16(u, 0xA4), rd16(u, 0x92),
        rd16(u, 0x94), rd16(u, 0xAC), rd16(u, 0xB4))


def run(scenario):
    """scenario: lista de comandos del driver (strings)."""
    r = subprocess.run([BIN], input="\n".join(scenario) + "\n",
                       capture_output=True, text=True)
    assert r.returncode == 0, (scenario, r.stderr)
    return r.stdout.splitlines()


def mirror(scenario):
    """Aplica los mismos comandos al espejo y devuelve las lineas."""
    env = BossEnv()
    out = []
    area = [315, 0x78, 0x46, 0x46] * 4
    aidx = -1
    for line in scenario:
        p = line.split()
        cmd, args = p[0], [int(a, 0) for a in p[1:]]
        if cmd == "map":
            env.board[0x5155] = args[0] & 0xFF
            env.board[0x5156] = args[1] & 0xFF
        elif cmd == "occ":
            env.board[args[0] * 0x33 + args[1] + 0x472C] = args[2] & 0xFF
        elif cmd == "walk":
            env.board[args[0] * 0x33 + args[1] + 0xD] = args[2] & 0xFF
        elif cmd == "u8":
            env.units[args[0]][args[1]] = args[2] & 0xFF
        elif cmd == "u16":
            wr16(env.units[args[0]], args[1], args[2])
        elif cmd == "area":
            area = args
        elif cmd == "aidx":
            aidx = args[0]
        elif cmd == "rngseed":
            env._rng.state = args[0]
        elif cmd == "sta":
            boss_sta(env, env.units[BOSS_IDX], area, aidx, env._rng)
            out.extend(env.rnglog)
            del env.rnglog[:]
            u = env.units[BOSS_IDX]
            out.append("STA %d %d %d" % (rd16(u, 0xA0), rd16(u, 0xA2),
                                         rd16(u, 0xA4)))
        elif cmd == "m2t":
            r = boss_m2t(env, env.units[BOSS_IDX], env._rng)
            out.extend(env.rnglog)
            del env.rnglog[:]
            out.append("M2T %d" % r)
        elif cmd == "cm":
            out.append("CM %d" % boss_check_pos(env.board, env.units,
                                                args[0], args[1], args[2],
                                                args[3] if len(args) > 3
                                                else 0))
        elif cmd == "dump":
            out.append(dump_mirror(env))
        out.extend(env.rnglog)
        del env.rnglog[:]
    return out


def check(name, scenario):
    got = run(scenario)
    want = mirror(scenario)
    if got != want:
        FAILS.append(name)
        print("FALLO %s" % name)
        print("  cmd: %s" % " ; ".join(scenario))
        for i, (g, w) in enumerate(zip(got + [None] * len(want),
                                       want + [None] * len(got))):
            if g != w:
                print("  linea %d: C=%r espejo=%r" % (i, g, w))
        return False
    print("ok %s" % name)
    return True


def main():
    global checks
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
         os.path.join(TESTS, "bosstgt_golden.c"),
         os.path.join(SRC, "boss.c"), os.path.join(SRC, "bossanim.c"),
         os.path.join(SRC, "enemyai.c"), os.path.join(SRC, "unitpool.c"),
         "-o", BIN], capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    # --- 1. checkPositionMoveBoss @0x23810 ---
    check("cm_free", ["cm 5 5 7 0"])
    check("cm_free_strict", ["cm 5 5 7 1"])
    check("cm_origen", ["cm 0 0 7 0", "cm 5 0 7 0", "cm 0 5 7 0"])
    check("cm_wall", ["occ 5 5 0x7f", "cm 5 5 7 0"])
    check("cm_self", ["occ 5 5 7", "cm 5 5 7 0"])
    check("cm_npc", ["u16 3 0xa6 2", "occ 5 5 3", "cm 5 5 7 0"])
    check("cm_tipo3", ["u16 3 0xa6 3", "occ 5 5 3", "cm 5 5 7 0"])
    check("cm_tipo0", ["u16 3 0xa6 0", "occ 5 5 3", "cm 5 5 7 1"])
    check("cm_tipo_neg", ["u16 3 0xa6 -1", "occ 5 5 3", "cm 5 5 7 0"])
    check("cm_obj_solido", ["occ 5 5 0x80", "cm 5 5 7 0"])
    check("cm_occ_neg2", ["occ 5 5 0xfe", "cm 5 5 7 0"])
    check("cm_bordes", ["cm -1 5 7 0", "cm 5 -1 7 0", "cm 32 5 7 0",
                        "cm 5 32 7 0", "cm 31 31 7 0"])
    for st in (0, 1):
        check("cm_map%d" % st,
              ["map 10 8", "cm 9 7 7 %d" % st, "cm 10 3 7 %d" % st,
               "cm 3 8 7 %d" % st, "cm 9 8 7 %d" % st])
    # margen interior solo con tipo 1
    m1 = ["u16 7 0xa6 1", "cm 1 1 7 0", "cm 0 5 7 0", "cm 5 0 7 0",
          "cm 31 5 7 0", "cm 5 31 7 0", "cm 30 30 7 0"]
    check("cm_margin_t1", m1)
    check("cm_margin_t0", ["cm 1 1 7 0", "cm 0 5 7 0", "cm 31 5 7 0"])
    check("cm_margin_self", ["u16 7 0xa6 1", "occ 1 1 7", "cm 1 1 7 0"])
    check("cm_margin_wall", ["u16 7 0xa6 1", "occ 1 1 0x7f", "cm 1 1 7 0"])
    # occ==unit_idx con tipo 1 en el borde (margin ok -> occ==idx -> 1)
    check("cm_self_border", ["u16 7 0xa6 1", "occ 1 30 7", "cm 1 30 7 0"])

    # --- 2. setBossTargetArea @0x5cb34 ---
    # area por defecto {315,0x78,0x46,0x46}x4, aidx 0..3: entrada idx*4.
    for aidx in range(4):
        check("sta_a%d" % aidx, ["aidx %d" % aidx, "sta", "dump"])
    # rngseed distinto -> target distinto (mismas RNG lines).
    check("sta_seed2", ["aidx 1", "rngseed 2", "sta", "dump"])
    check("sta_seed0", ["aidx 1", "rngseed 0", "sta", "dump"])
    # area custom + early-return de setNewTarget (rx=ry=1 -> rand=0):
    # la 2a sta con el mismo aidx no toca nada (idempotencia @0x5a8ba).
    custom = [10, 20, 1, 1, 30, 40, 1, 1, 50, 60, 1, 1, 70, 80, 1, 1]
    check("sta_idem", ["area " + " ".join(str(v) for v in custom),
                       "aidx 2", "sta", "sta", "dump"])
    # b4 se pone a 0 en el camino no-idempotente (setNewTarget cola).
    check("sta_b4", ["aidx 0", "u16 7 0xb4 5", "sta", "dump"])
    # a0 distinto de 2 -> no early-return aunque a2/a4 coincidan.
    check("sta_modo0", ["area " + " ".join(str(v) for v in custom),
                        "aidx 2", "u16 7 0xa0 0", "u16 7 0xa2 50",
                        "u16 7 0xa4 60", "sta", "dump"])
    # rand con rango grande (rx=1000) y rngseed fijo.
    big = [100, 200, 1000, 1000, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
    check("sta_rx1000", ["area " + " ".join(str(v) for v in big),
                         "aidx 0", "rngseed 7", "sta", "dump"])
    # rx=0: getRandom(0) devuelve 0 (cmp/ble @0x6bb54).
    zero = [100, 200, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0]
    check("sta_rx0", ["area " + " ".join(str(v) for v in zero),
                      "aidx 0", "sta", "dump"])

    # --- 3. moveBoss2Target @0x5cc30 ---
    # modo 0: mft paso directo por dir (u[0x97]=0), luego return 1.
    check("m2t_modo0", ["u8 7 0x83 18", "u16 7 0x92 189",
                        "u16 7 0x94 189", "m2t", "dump"])
    # modo 2 en ruta, frame <= 0x1d: mueve y devuelve 0.
    check("m2t_ruta_lejos", ["u8 7 0x83 18", "u16 7 0x92 189",
                             "u16 7 0x94 189", "u16 7 0xa0 2",
                             "u16 7 0xa2 300", "u16 7 0xa4 300",
                             "u16 7 0xac 0", "m2t", "dump"])
    # modo 2 llegada exacta: 1 sin probe.
    check("m2t_llegada", ["u8 7 0x83 18", "u16 7 0x92 200",
                          "u16 7 0x94 200", "u16 7 0xa0 2",
                          "u16 7 0xa2 200", "u16 7 0xa4 200", "m2t"])
    # x igual, y distinto: frame 0x20 (en rango) -> probe target libre:
    # check 1 -> rsbs/adcs -> 0.
    check("m2t_probe_libre", ["u8 7 0x83 18", "u16 7 0x92 200",
                              "u16 7 0x94 200", "u16 7 0xa0 2",
                              "u16 7 0xa2 200", "u16 7 0xa4 238",
                              "u16 7 0xac 0x20", "m2t"])
    # target con muro: check 0 -> 1.
    check("m2t_probe_muro", ["u8 7 0x83 18", "u16 7 0x92 200",
                             "u16 7 0x94 200", "u16 7 0xa0 2",
                             "u16 7 0xa2 200", "u16 7 0xa4 238",
                             "u16 7 0xac 0x20", "occ 11 13 0x7f", "m2t"])
    # target ocupado por el propio boss: check 1 -> 0.
    check("m2t_probe_self", ["u8 7 0x83 18", "u16 7 0x92 200",
                             "u16 7 0x94 200", "u16 7 0xa0 2",
                             "u16 7 0xa2 200", "u16 7 0xa4 238",
                             "u16 7 0xac 0x20", "occ 11 13 7", "m2t"])
    # frame fuera de rango: <=0x1d -> 0; >0x45 -> 1 (sin probe).
    base = ["u8 7 0x83 18", "u16 7 0x92 200", "u16 7 0x94 200",
            "u16 7 0xa0 2", "u16 7 0xa2 200", "u16 7 0xa4 238"]
    check("m2t_f0x1d", base + ["u16 7 0xac 0x1d", "m2t"])
    check("m2t_f0x1e", base + ["u16 7 0xac 0x1e", "m2t"])
    check("m2t_f0x45", base + ["u16 7 0xac 0x45", "m2t"])
    check("m2t_f0x46", base + ["u16 7 0xac 0x46", "m2t"])
    check("m2t_fneg", base + ["u16 7 0xac -1", "m2t"])
    # modo 2, x distinto y en rango de frames: probe del tile target.
    check("m2t_xdif", ["u8 7 0x83 18", "u16 7 0x92 200", "u16 7 0x94 200",
                       "u16 7 0xa0 2", "u16 7 0xa2 238", "u16 7 0xa4 200",
                       "u16 7 0xac 0x30", "occ 13 11 0x7f", "m2t"])
    # ruta bloqueada: rama wall del mft consume getRandom (0x32) del LCG.
    wall = list(base)
    wall += ["u16 7 0xac 0x30", "occ 11 12 0x7f", "occ 12 11 0x7f",
             "m2t", "dump"]
    check("m2t_wall_ruta", wall)

    print("%d fallos" % len(FAILS))
    return 1 if FAILS else 0


if __name__ == "__main__":
    sys.exit(main())
