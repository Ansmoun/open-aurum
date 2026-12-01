#!/usr/bin/env python3
"""Test de habilidades de blade (M2b unidad 4; docs/contract_combat.md 12)
via el modo CLI `blade`:

    paperdoll <assets_root> blade <fn> [k=v ...]

Referencia independiente en Python: reimplementa getBladeDataValue
@0x6809c (prologo + caso 2), getBladeSkillValue @0x684cc,
setBladeSkillEffect @0x68518 (busqueda de fila, tipos 2/5 con clamp en
el lider, tipo 1 con isBoss/getEnemyType/decideRunByRandomRate),
getActiveSkillDetailDataIndex @0x669b8, getPassiveSkillDetailDataIndex
@0x669e0 y getSkillDetailDataValue @0x6757c, y compara linea a linea
con el binario (hooks RUN/BSTATUS/BWE/DMGP + resultado y volcado LDR).

Los casos 0-1/3-9 de getBladeDataValue no estan portados (deuda, contract
12): el golden solo ejercita el camino alcanzable desde getBladeSkillValue.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

BT_ROWS, BT_STRIDE = 6, 10
ST_STRIDE = 0x1A
AD_ROWS, AD_STRIDE = 0x3F, 0x0E
PD_ROWS, PD_STRIDE = 0x23, 5


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def s8s(v):
    return v - 0x100 if v >= 0x80 else v


def u16(v):
    return v & 0xFFFF


def hexwrap(spec, size):
    b = bytearray(size)
    raw = bytes.fromhex(spec)
    b[:len(raw)] = raw
    return b


def i32(rec, off):
    return int.from_bytes(rec[off:off + 4], "little", signed=True)


def wr32(rec, off, v):
    rec[off:off + 4] = (v & 0xFFFFFFFF).to_bytes(4, "little")


class BladeEnv:
    def __init__(self):
        self.blade_tbl = bytearray(BT_ROWS * BT_STRIDE)
        self.skill_type = bytearray(8 * ST_STRIDE)
        self.active = bytearray(AD_ROWS * AD_STRIDE)
        self.passive = bytearray(PD_ROWS * PD_STRIDE)
        self.lvl = bytearray(16)
        self.slot = bytearray(48)
        self.bonus = bytearray(48)
        self.leader = bytearray(0x98)
        self.boss = 0
        self.etype = 0
        self.run = 0
        self.lines = []

    def blade_data_value_lvl(self, idx):
        if idx < 0:
            return -1
        if s8s(self.lvl[idx]) <= 0:
            return -1
        acc = 0
        for k in range(3):
            if self.slot[idx * 3 + k] == 2:
                acc = (acc + self.bonus[idx * 3 + k]) & 0xFF
        return s8s(acc) + 1

    def blade_skill_value(self, idx):
        if idx < 0:
            return 0
        v = self.blade_data_value_lvl(idx)
        ty = u16(int.from_bytes(self.blade_tbl[idx * 10 + 8:
                                            idx * 10 + 10], "little"))
        if ty > 5:
            return 0
        if ty == 0:
            return v * 2 + 5
        if ty == 1:
            return (v + 1) * 5
        if ty in (2, 5):
            return v * 5
        return v * 10

    def apply_gain(self, v, off, cap_off, dp_type):
        cur = i32(self.leader, off)
        cap = i32(self.leader, cap_off)
        cur = v + cur
        wr32(self.leader, off, cur)
        if cur > cap:
            wr32(self.leader, off, cap)
        px = s16(int.from_bytes(self.leader[0x92:0x94], "little"))
        py = s16(u16(int.from_bytes(self.leader[0x94:0x96], "little")) - 0xF)
        self.lines.append("DMGP %d %d %d %d" % (dp_type, px, py, v))

    def set_blade_skill_effect(self, rec, target, p3):
        match = -1
        rid = s16(int.from_bytes(rec[2:4], "little"))
        for i in range(BT_ROWS):
            bid = s16(int.from_bytes(self.blade_tbl[i * 10 + 2:
                                                i * 10 + 4], "little"))
            if bid == rid:
                match = i
        if match < 0:
            return
        ty = u16(int.from_bytes(self.blade_tbl[match * 10 + 8:
                                               match * 10 + 10], "little"))
        v = self.blade_skill_value(match)
        if ty == 2:
            self.apply_gain(v, 0x24, 0x28, 0xE)
            return
        if ty == 5:
            self.apply_gain(v, 0x1C, 0x20, 0xF)
            return
        if ty != 1:
            return
        if self.boss:
            return
        if self.etype:
            return
        self.lines.append("RUN %d" % v)
        if self.run == 0:
            self.lines.append("BSTATUS 5")
        else:
            self.lines.append("BWE %d" % 0x22)

    def active_index(self, sid):
        for i in range(AD_ROWS):
            v = s16(int.from_bytes(self.active[i * 14:i * 14 + 2], "little"))
            if v == sid:
                return i
        return -1

    def passive_index(self, sid):
        for i in range(PD_ROWS):
            if s8s(self.passive[i * 5]) == sid:
                return i
        return -1

    def skill_detail_data_value(self, idx, base):
        if idx < 0:
            return 0
        ty = s8s(self.skill_type[idx * ST_STRIDE])
        if ty == 0:
            i = self.active_index(idx)
            if i < 0:
                return 0
            row = i * 14
            v3 = s16(int.from_bytes(self.active[row + 6:row + 8], "little"))
            v2 = s16(int.from_bytes(self.active[row + 8:row + 10], "little"))
            return base * v3 + v2
        if ty == 1:
            i = self.passive_index(idx)
            if i < 0:
                return 0
            row = i * 5
            v3 = s8s(self.passive[row + 1])
            v2 = s8s(self.passive[row + 2])
            return base * v3 + v2
        return 0


def run_cli(fn, args):
    p = subprocess.run([BIN, ASSETS, "blade", fn] + args,
                       capture_output=True, text=True)
    if p.returncode != 0:
        raise RuntimeError("blade %s rc=%d: %s" % (fn, p.returncode,
                                                   p.stderr.strip()))
    return p.stdout.splitlines()


FAILS = []


def make_rec(rid):
    r = bytearray(4)
    r[2:4] = (rid & 0xFFFF).to_bytes(2, "little")
    return r


def tbl_args(env, keys=("bt", "st", "ad", "pd", "lv", "sl", "bn", "ld")):
    m = {"bt": env.blade_tbl, "st": env.skill_type, "ad": env.active,
         "pd": env.passive, "lv": env.lvl, "sl": env.slot,
         "bn": env.bonus, "ld": env.leader}
    return ["%s=%s" % (k, bytes(m[k]).hex()) for k in keys if k in m]


def check(name, fn, env, idx=0, base=0, extra=None):
    args = ["idx=%d" % idx]
    if base:
        args.append("base=%d" % base)
    if extra:
        args += extra
    expected = []
    if fn == "eff":
        rid = 0
        for a in extra or ():
            if a.startswith("recid="):
                rid = int(a[6:], 0)
        env.set_blade_skill_effect(make_rec(rid), None, 0)
        expected = env.lines + ["LDR %d %d %d %d" % (
            i32(env.leader, 0x24), i32(env.leader, 0x28),
            s16(int.from_bytes(env.leader[0x92:0x94], "little")),
            u16(int.from_bytes(env.leader[0x94:0x96], "little")))]
        env.lines = []
    elif fn == "bdv":
        expected.append("BDV %d" % env.blade_data_value_lvl(idx))
    elif fn == "bsv":
        expected.append("BSV %d" % env.blade_skill_value(idx))
    elif fn == "sdv":
        expected.append("SDV %d" % env.skill_detail_data_value(idx, base))
    elif fn == "gai":
        expected.append("GAI %d" % env.active_index(idx))
    elif fn == "gpi":
        expected.append("GPI %d" % env.passive_index(idx))
    got = run_cli(fn, args)
    if got != expected:
        FAILS.append(name)
        print("FALLA %s\n  esp=%s\n  ob =%s" % (name, expected, got))
    else:
        print("OK %s" % name)


def main():
    # 1. bdv: idx<0 -> -1.
    e = BladeEnv()
    check("bdv_neg", "bdv", e, idx=-1)

    # 2. bdv: nivel 0 -> -1.
    e = BladeEnv()
    check("bdv_lvl0", "bdv", e, idx=0, extra=tbl_args(e, ("lv",)))

    # 3. bdv: nivel > 0 sin mejoras tipo 2 -> 1.
    e = BladeEnv()
    e.lvl[0] = 3
    check("bdv_base", "bdv", e, idx=0, extra=tbl_args(e, ("lv",)))

    # 4. bdv: dos mejoras tipo 2 (bonus 3+4) -> 1+7 = 8; la tipo 5 se ignora.
    e = BladeEnv()
    e.lvl[1] = 1
    e.slot[3:6] = bytes([2, 5, 2])
    e.bonus[3:6] = bytes([3, 9, 4])
    check("bdv_upg", "bdv", e, idx=1, extra=tbl_args(e, ("lv", "sl", "bn")))

    # 5. bdv: saturacion u8 -> (s8)200 + 1 = -55 (quirk del asm @0x681a8).
    e = BladeEnv()
    e.lvl[0] = 1
    e.slot[0:3] = bytes([2, 2, 2])
    e.bonus[0:3] = bytes([100, 60, 40])
    check("bdv_satur", "bdv", e, idx=0, extra=tbl_args(e, ("lv", "sl", "bn")))

    # 6. bsv tipo 0: v*2+5 (con bdv = 1+5+3 = 9 -> 23).
    e = BladeEnv()
    e.lvl[0] = 2
    e.slot[0:3] = bytes([2, 1, 2])
    e.bonus[0:3] = bytes([5, 9, 3])
    e.blade_tbl[8:10] = (0).to_bytes(2, "little")
    check("bsv_t0", "bsv", e, idx=0,
          extra=tbl_args(e, ("bt", "lv", "sl", "bn")))

    # 7. bsv tipo 1: (v+1)*5 con caida al caso *5.
    e = BladeEnv()
    e.lvl[0] = 4
    e.blade_tbl[8:10] = (1).to_bytes(2, "little")
    check("bsv_t1", "bsv", e, idx=0, extra=tbl_args(e, ("bt", "lv")))

    # 8. bsv tipos 2/5 -> v*5; 3/4 -> v*10; 6 -> 0; 0xffff -> 0.
    for ty in (2, 5, 3, 4, 6, 0xFFFF):
        e = BladeEnv()
        e.lvl[0] = 3
        e.blade_tbl[8:10] = (ty & 0xFFFF).to_bytes(2, "little")
        check("bsv_t%d" % ty, "bsv", e, idx=0,
              extra=tbl_args(e, ("bt", "lv")))

    # 9. eff sin match en blade_tbl -> LDR sin cambios ni hooks.
    e = BladeEnv()
    e.blade_tbl[2:4] = (0x11).to_bytes(2, "little")
    e.blade_tbl[8:10] = (2).to_bytes(2, "little")
    check("eff_nomatch", "eff", e, extra=tbl_args(e, ("bt", "lv")))

    # 10. eff tipo 2: leader+0x24 += v (clamp a +0x28) + DMGP(0xe, ...).
    e = BladeEnv()
    e.blade_tbl[2:4] = (0x11).to_bytes(2, "little")
    e.blade_tbl[8:10] = (2).to_bytes(2, "little")
    e.lvl[0] = 5
    wr32(e.leader, 0x24, 90)
    wr32(e.leader, 0x28, 95)
    e.leader[0x92:0x94] = (100).to_bytes(2, "little")
    e.leader[0x94:0x96] = (40).to_bytes(2, "little")
    check("eff_t2", "eff", e,
          extra=["recid=17"] + tbl_args(e, ("bt", "lv", "ld")))

    # 11. eff tipo 5: igual con 0x1c/0x20 y DMGP(0xf, ...).
    e = BladeEnv()
    e.blade_tbl[2:4] = (0x20).to_bytes(2, "little")
    e.blade_tbl[8:10] = (5).to_bytes(2, "little")
    e.lvl[0] = 2
    wr32(e.leader, 0x1C, 7)
    wr32(e.leader, 0x20, 100)
    e.leader[0x92:0x94] = (-3 & 0xFFFF).to_bytes(2, "little")
    e.leader[0x94:0x96] = (0xFFFF).to_bytes(2, "little")
    check("eff_t5", "eff", e,
          extra=["recid=32"] + tbl_args(e, ("bt", "lv", "ld")))

    # 12. eff tipo 1 con boss -> nada.
    e = BladeEnv()
    e.blade_tbl[2:4] = (7).to_bytes(2, "little")
    e.blade_tbl[8:10] = (1).to_bytes(2, "little")
    e.lvl[0] = 1
    e.boss = 1
    check("eff_t1_boss", "eff", e,
          extra=["recid=7", "boss=1"] + tbl_args(e, ("bt", "lv", "ld")))

    # 13. eff tipo 1 con enemy_type != 0 -> nada.
    e = BladeEnv()
    e.blade_tbl[2:4] = (7).to_bytes(2, "little")
    e.blade_tbl[8:10] = (1).to_bytes(2, "little")
    e.lvl[0] = 1
    e.etype = 3
    check("eff_t1_etype", "eff", e,
          extra=["recid=7", "etype=3"] + tbl_args(e, ("bt", "lv", "ld")))

    # 14. eff tipo 1, run == 0 -> BSTATUS 5.
    e = BladeEnv()
    e.blade_tbl[2:4] = (7).to_bytes(2, "little")
    e.blade_tbl[8:10] = (1).to_bytes(2, "little")
    e.lvl[0] = 1
    check("eff_t1_run0", "eff", e,
          extra=["recid=7", "run=0"] + tbl_args(e, ("bt", "lv", "ld")))

    # 15. eff tipo 1, run != 0 -> BWE 0x22.
    e = BladeEnv()
    e.blade_tbl[2:4] = (7).to_bytes(2, "little")
    e.blade_tbl[8:10] = (1).to_bytes(2, "little")
    e.lvl[0] = 1
    e.run = 1
    check("eff_t1_run1", "eff", e,
          extra=["recid=7", "run=1"] + tbl_args(e, ("bt", "lv", "ld")))

    # 16. eff tipo 3 -> return sin nada.
    e = BladeEnv()
    e.blade_tbl[2:4] = (9).to_bytes(2, "little")
    e.blade_tbl[8:10] = (3).to_bytes(2, "little")
    e.lvl[0] = 1
    check("eff_t3", "eff", e,
          extra=["recid=9"] + tbl_args(e, ("bt", "lv", "ld")))

    # 17. eff: el ULTIMO match gana (el loop no corta).
    e = BladeEnv()
    e.blade_tbl[2:4] = (5).to_bytes(2, "little")
    e.blade_tbl[8:10] = (2).to_bytes(2, "little")
    e.blade_tbl[12:14] = (5).to_bytes(2, "little")
    e.blade_tbl[18:20] = (5).to_bytes(2, "little")
    e.lvl[1] = 1
    e.lvl[2] = 2
    wr32(e.leader, 0x24, 0)
    wr32(e.leader, 0x28, 99)
    check("eff_lastmatch", "eff", e,
          extra=["recid=5"] + tbl_args(e, ("bt", "lv", "ld")))

    # 18. gai: activo en fila 0 / 62 (borde, el loop llega a 0x3e) /
    #     fila 63 NO se alcanza -> -1 / no presente -> -1.
    e = BladeEnv()
    e.active[0:2] = (0x2F).to_bytes(2, "little")
    check("gai_first", "gai", e, idx=0x2F, extra=tbl_args(e, ("ad",)))
    e = BladeEnv()
    e.active[62 * 14:62 * 14 + 2] = (0x51).to_bytes(2, "little")
    check("gai_last", "gai", e, idx=0x51, extra=tbl_args(e, ("ad",)))
    e = BladeEnv()
    e.active[63 * 14:63 * 14 + 2] = (0x52).to_bytes(2, "little")
    check("gai_out", "gai", e, idx=0x52, extra=tbl_args(e, ("ad",)))
    e = BladeEnv()
    check("gai_miss", "gai", e, idx=0x33, extra=tbl_args(e, ("ad",)))

    # 19. gpi: pasivo en fila 0 / no presente -> -1.
    e = BladeEnv()
    e.passive[0] = 0x10
    check("gpi_first", "gpi", e, idx=0x10, extra=tbl_args(e, ("pd",)))
    e = BladeEnv()
    check("gpi_miss", "gpi", e, idx=0x10, extra=tbl_args(e, ("pd",)))

    # 20. sdv tipo 0: base*s16@6 + s16@8; indice -1 -> 0.
    e = BladeEnv()
    e.skill_type[0 * 0x1A] = 0
    e.skill_type[1 * 0x1A] = 0
    e.active[0 + 2:0 + 4] = (2).to_bytes(2, "little")
    e.active[6:8] = (3).to_bytes(2, "little")
    e.active[8:10] = (-2 & 0xFFFF).to_bytes(2, "little")
    check("sdv_t0", "sdv", e, idx=2, base=7,
          extra=tbl_args(e, ("st", "ad")))
    e = BladeEnv()
    e.skill_type[0] = 0
    check("sdv_t0_noidx", "sdv", e, idx=2, base=7,
          extra=tbl_args(e, ("st", "ad")))

    # 21. sdv tipo 1: base*s8@1 + s8@2 (con negativos).
    e = BladeEnv()
    e.skill_type[3 * 0x1A] = 1
    e.passive[0] = 3
    e.passive[1] = 0xFB  # -5
    e.passive[2] = 0x03
    check("sdv_t1", "sdv", e, idx=3, base=4,
          extra=tbl_args(e, ("st", "pd")))

    # 22. sdv tipo 2 (y tipo negativo) -> 0.
    e = BladeEnv()
    e.skill_type[4 * 0x1A] = 2
    check("sdv_t2", "sdv", e, idx=4, base=9,
          extra=tbl_args(e, ("st",)))
    e = BladeEnv()
    e.skill_type[5 * 0x1A] = 0x80  # -128
    check("sdv_tneg", "sdv", e, idx=5, base=9,
          extra=tbl_args(e, ("st",)))

    print("---")
    if FAILS:
        print("FALLAS: %d -> %s" % (len(FAILS), ", ".join(FAILS)))
        return 1
    print("TODO OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
