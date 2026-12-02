#!/usr/bin/env python3
"""Golden test del bucle de AI de boss (updateBossUnit @ELF 0x5cd68).

Referencia independiente en Python de la maquina de estados, replicando:

  updateBossUnit     @ELF 0x5cd68   (estados unit[0x96]: 0,1,3,0xb,0xc,0xd,0xe,4)
  setBossNextPattern @ELF 0x5cb88   (caso 0: patrones + flag83 + repeats)
  setBossDifficultiy @ELF 0x5c078   (fase por HP + timer=5 incondicional)
  useBossSkill       @ELF 0x5cd00   (anim-set, duracion, flag83=data[idx1])
  getBossDataValue   @ELF 0x5becc   (tablas re-derivadas del ELF)
  skillDescTable     @ELF 0xd9a66   (duraciones i16, 18 B por entrada)

Contra el port C (modo CLI `bossai`). Ambos lados usan el mismo LCG
determinista inyectado (el getRandom del motor @0x6baf4 re-seedea con
time(NULL) en cada llamada con n>0, asi que no es reproducible: el rng
queda como dependencia inyectada, ver docs/contract_boss.md).

Convencion de tick (igual en C y Python): boss_update() y despues
frame++ con cap 0x752f (updateUnitActionCount @0x68ecc).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
BIN = os.path.join(ROOT, "port", "build", "paperdoll")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")

data = open(SO, "rb").read()
_phoff = struct.unpack_from("<I", data, 0x1C)[0]
_phentsize, _phnum = struct.unpack_from("<HH", data, 0x2A)
_segs = []
for _i in range(_phnum):
    _o = _phoff + _i * _phentsize
    _t, _off, _va, _, _fsz, _msz = struct.unpack_from("<6I", data, _o)
    if _t == 1:
        _segs.append((_off, _va, _fsz, _msz))


def _v2o(v):
    for off, va, fsz, msz in _segs:
        if va <= v < va + fsz:
            return off + (v - va)
    raise ValueError("vaddr 0x%x fuera de PT_LOAD" % v)


def s8(v):
    return struct.unpack("<b", bytes([v & 0xFF]))[0]


def i16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


# --- getBossDataValue @0x5becc: tablas por boss (ELF, slots .data.rel.ro) ---
BOSS_TABLES = {0x6F: 0xD9075, 0x70: 0xD90E7, 0x71: 0xD9120,
               0x72: 0xD90AE, 0x73: 0xD903C, 0x74: 0xD9003}
BOSS_ROW = 19
SKILL_DESC = 0xD9A66
SKILL_DESC_STRIDE = 0x12


def boss_data_value(boss, phase, idx):
    if idx < 0 or boss not in BOSS_TABLES:
        return -1
    return s8(data[_v2o(BOSS_TABLES[boss] + phase * BOSS_ROW + idx)])


def skill_desc_duration(skill):
    if skill == 0x78:
        return 10
    return i16(struct.unpack_from("<H", data, _v2o(SKILL_DESC + skill * SKILL_DESC_STRIDE))[0])


def boss_phase_of(hp, hp_max):
    if hp <= hp_max * 3 // 10:
        return 2
    if hp <= hp_max * 7 // 10:
        return 1
    return 0


# --- LCG determinista identico al del modo CLI `bossai` ---
class Lcg:
    def __init__(self, seed):
        self.state = seed & 0xFFFFFFFF

    def rng(self, n):
        self.state = (self.state * 1103515245 + 12345) & 0xFFFFFFFF
        v = self.state >> 16
        if n <= 0:
            return v
        return v % n


# --- useBossSkill @0x5cd00 ---
def use_skill(b, log):
    skill = boss_data_value(b["id"], b["phase"], b["atk_pat"] * 3 + 7)
    b["anim_set"] = skill
    if skill == 0x78:
        b["timer"] = 10
    else:
        b["timer"] = skill_desc_duration(skill)
    b["flag83"] = boss_data_value(b["id"], b["phase"], 1)


def set_status(b, st):
    if b["st"] != st:
        b["frame"] = 0
    b["st"] = st


def refresh_phase(b):
    b["phase"] = boss_phase_of(b["hp"], b["hp_max"])
    b["timer"] = 5


def next_pattern(b, rng):
    # setBossNextPattern @0x5cb88
    if boss_data_value(b["id"], b["phase"], 5) == 1:
        b["move_pat"] = rng.rng(4)
    else:
        b["move_pat"] = 0 if b["move_pat"] == 3 else b["move_pat"] + 1
    guard = 0
    while guard < 64:
        guard += 1
        if boss_data_value(b["id"], b["phase"], 6) == 1:
            b["atk_pat"] = rng.rng(4)
        else:
            b["atk_pat"] = 0 if b["atk_pat"] == 3 else b["atk_pat"] + 1
        if boss_data_value(b["id"], b["phase"], b["atk_pat"] * 3 + 7) >= 0:
            break


# --- updateBossUnit @0x5cd68 (hooks: move siempre llega, resto no-op) ---
def boss_update(b, rng, log):
    if b["guard_off"]:
        b["guard_off"] = 0
        set_status(b, 0xD)

    st = b["st"]
    if st == 0:
        refresh_phase(b)
        next_pattern(b, rng)
        b["flag83"] = boss_data_value(b["id"], b["phase"], 0)
        b["repeats"] = boss_data_value(b["id"], b["phase"], 2)
        set_status(b, 3)
    elif st == 1:
        if b["frame"] >= b["timer"]:
            set_status(b, 0)
    elif st == 3:
        b["timer"] = boss_data_value(b["id"], b["phase"], 3)
        set_status(b, 0xC)
    elif st == 0xC:
        if b["frame"] >= b["timer"]:
            set_status(b, 0xB)
            use_skill(b, log)
    elif st == 0xB:
        if b["frame"] < b["timer"]:
            if b["anim_set"] == 0x23 and (b["frame"] & 1) == 0:
                return
            return
        if b["anim_set"] != 0x78 and b["repeats"] > 0:
            b["repeats"] -= 1
            b["timer"] = 0
            set_status(b, 0xC)
            return
        set_status(b, 0xD)
        if b["id"] == 0x6F:
            set_status(b, 0)
    elif st == 0xD:
        set_status(b, 0xE)
        b["timer"] = boss_data_value(b["id"], b["phase"], 4)
        b["mode_c9"] = 5
        b["tint_cc"] = 0x87D2EE
    elif st == 0xE:
        if b["frame"] < b["timer"]:
            return
        b["flag83"] = boss_data_value(b["id"], b["phase"], 0)
        if b["flag83"] <= 0 or rng.rng(0x32) == 0:
            set_status(b, 0)
        else:
            set_status(b, 1)
            b["timer"] = rng.rng(10) + 0x1E - b["phase"] * 5
        b["mode_c9"] = 0
        if b["id"] == 0x6F:
            log.append("EV boss %d evento 0x%x" % (b["id"], 0x11))
    elif st == 4:
        if b["frame"] >= 0x1E:
            b["hp"] = 0
            log.append("EV boss %d evento 0x%x" % (b["id"], 0xF))


def simulate(boss, hp, hp_max, n_ticks, seed, st0=0, guard0=0):
    b = {"id": boss, "hp": hp, "hp_max": hp_max, "frame": 0, "st": st0,
         "anim_set": 0, "flag83": 0, "mode_c9": 0, "tint_cc": 0,
         "phase": 0, "timer": 0, "repeats": 0, "move_pat": 0, "atk_pat": 0,
         "guard_off": guard0}
    rng = Lcg(seed)
    log = []
    refresh_phase(b)
    lines = []
    for t in range(n_ticks):
        boss_update(b, rng, log)
        lines.extend(log)
        log.clear()
        lines.append(
            "T %d st %d fr %d anim %d atk %d mov %d tm %d rep %d f83 %d c9 %d cc %d ph %d"
            % (t, b["st"], b["frame"], b["anim_set"], b["atk_pat"], b["move_pat"],
               b["timer"], b["repeats"], b["flag83"], b["mode_c9"],
               b["tint_cc"], b["phase"]))
        b["frame"] += 1
        if b["frame"] > 29999:
            b["frame"] = 0
    return lines


def check_guard_pair():
    """setBossGuardOff @0x5bf3c (strb de 0x11c43f) + getBossStatusGuardOff
    @0x5c068 (ldrb de 0x11c43f): par set/get sobre el mismo byte."""
    fails = 0
    for v in (0, 1, 5, 200, 255):
        out = subprocess.run([BIN, "x", "bguard", str(v)],
                             capture_output=True, text=True)
        want = "BG %d\n" % (v & 0xff)
        if out.stdout != want or out.returncode != 0:
            fails += 1
            print("FALLA bguard v=%d: %r" % (v, out.stdout))
    print("boss_test bguard: %s" % ("OK" if not fails else
                                    "%d fallos" % fails))
    return fails


def main():
    fail = check_guard_pair()
    ok = 0
    cases = []
    for boss in (0x6F, 0x70, 0x71, 0x72, 0x73, 0x74):
        for hp, hp_max in ((1000, 1000), (500, 1000), (100, 1000), (0, 1000)):
            for seed in (1, 0xBEEF, 0xCAFE):
                cases.append((boss, hp, hp_max, 3000, seed, 0, 0))
    # estados iniciales especiales: muerte (4) y guard_off
    for boss in (0x6F, 0x72, 0x74):
        cases.append((boss, 1, 1000, 120, 5, 4, 0))
        cases.append((boss, 1000, 1000, 120, 9, 3, 1))
        cases.append((boss, 1000, 1000, 120, 9, 0, 1))
    for boss, hp, hp_max, n, seed, st0, g0 in cases:
        ref = simulate(boss, hp, hp_max, n, seed, st0, g0)
        out = subprocess.run(
            [BIN, "x", "bossai", hex(boss), str(hp), str(hp_max), str(n),
             hex(seed), str(st0), str(g0)],
            capture_output=True, text=True)
        got = out.stdout.strip().split("\n")
        if got == ref:
            ok += len(ref)
            continue
        fail += 1
        print("FALLA boss=0x%x hp=%d/%d seed=%s: %d lineas vs %d"
              % (boss, hp, hp_max, hex(seed), len(got), len(ref)))
        for i, (a, b_) in enumerate(zip(got, ref)):
            if a != b_:
                print("  primera diferencia en linea %d:\n    C      : %s\n    py ref : %s"
                      % (i, a, b_))
                break
        else:
            print("  longitudes distintas; cola C: %r | cola ref: %r"
                  % (got[len(ref):][:2], ref[len(got):][:2]))
    print("boss_test: %d checks ok, %d casos fallidos (de %d casos x ~600 lineas)"
          % (ok, fail, len(cases)))
    return 1 if (fail or ok == 0) else 0


if __name__ == "__main__":
    sys.exit(main())
