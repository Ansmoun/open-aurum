#!/usr/bin/env python3
"""Test de habilidades de blade (M2b unidad 4; docs/contract_combat.md 12)
via el modo CLI `blade`:

    paperdoll <assets_root> blade <fn> [k=v ...]

Referencia independiente en Python: reimplementa getBladeDataValue
@0x6809c (prologo + dispatcher COMPLETO casos 0-9 via tabla de
halfwords @0x680dc; helper 0x6e9b8 = __aeabi_idiv, division con
signo truncando a cero), getBladeSkillValue @0x684cc,
setBladeSkillEffect @0x68518 (busqueda de fila, tipos 2/5 con clamp en
el lider, tipo 1 con isBoss/getEnemyType/decideRunByRandomRate),
getActiveSkillDetailDataIndex @0x669b8, getPassiveSkillDetailDataIndex
@0x669e0 y getSkillDetailDataValue @0x6757c, y compara linea a linea
con el binario (hooks RUN/BSTATUS/BWE/DMGP + resultado y volcado LDR).

Tablas nuevas del dispatcher completo: rec *(0x8956c) (registro
(0x14*idx + lvl - 1) stride 0x10, tipo u16 @0xe), c4 *(0x8958c) (byte 0
= id de skill para la recursion del caso 4) y c6 *(0x899b8) (sub-regs
stride 0x1a: +4 s16 caso 6, +6 s16 caso 7, indexados por el id de
blade_tbl @2).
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


def tdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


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
        self.rec = bytearray(0x14 * 16 * 0x10)
        self.c4 = bytearray(16)
        self.c6 = bytearray(16 * 0x1A)
        self.moving = bytearray(130)
        self.my_lvl = bytearray(98)
        self.add_lvl = bytearray(98)
        self.unit1 = bytearray(0x10)
        self.unit_count = 0
        self.leader = bytearray(0x98)
        self.boss = 0
        self.etype = 0
        self.run = 0
        self.lines = []

    def slot_sum(self, idx, slotval):
        acc = 0
        for k in range(3):
            if s8s(self.slot[idx * 3 + k]) == slotval:
                acc = (acc + self.bonus[idx * 3 + k]) & 0xFF
        return acc

    def blade_data_value(self, idx, which):
        if idx < 0:
            return -1
        lvl = s8s(self.lvl[idx])
        if lvl <= 0:
            return -1
        rec = self.rec[(0x14 * idx + lvl - 1) << 4:]
        ty = int.from_bytes(rec[0xE:0x10], "little")
        if which > 9:
            return 0
        if which == 0:
            r3 = s16(ty) * 10 + 0x2FC
            return r3 + s8s(self.slot_sum(idx, 0)) * 0x190
        if which == 1:
            return s8s(self.slot_sum(idx, 1))
        if which == 2:
            return s8s(self.slot_sum(idx, 2)) + 1
        if which == 3:
            acc = s8s(self.slot_sum(idx, 3))
            x = s16((acc + ty) & 0xFFFF)
            r6 = tdiv(x * 27, 10)
            b = s16(tdiv(x, 30))
            c = s16(tdiv(x, 5))
            r6 += b * c + x * 3
            r4 = tdiv(r6 * 18 + 0x69 + 0xFF, 10)
            return r4 + tdiv(r4 * 30, 100)
        if which == 4:
            base = self.blade_data_value(s8s(self.c4[0]), 3)
            base = tdiv(base << 2, 10) + 5
            return base + s8s(self.slot_sum(idx, 4)) * 5
        if which == 5:
            acc = s8s(self.slot_sum(idx, 5))
            v = s16((acc + ty) & 0xFFFF)
            return tdiv(18 * (v + 2) * (v + 2), 10) + 0x64
        if which in (6, 7):
            bid = s16(int.from_bytes(self.blade_tbl[idx * 10 + 2:
                                                idx * 10 + 4], "little"))
            sub = self.c6[bid * 0x1A:]
            off = 4 if which == 6 else 6
            base = s16(int.from_bytes(sub[off:off + 2], "little"))
            r = base + s8s(self.slot_sum(idx, which)) * 10
            cap = 0xC8 if which == 6 else 0xF
            return r if r <= cap else cap
        if which == 8:
            v = s16(int.from_bytes(self.blade_tbl[idx * 10 + 4:
                                                idx * 10 + 6], "little"))
            r2 = lvl - 1
            return v + r2 * 0x10 - r2
        return s16(ty)

    def blade_data_value_lvl(self, idx):
        return self.blade_data_value(idx, 2)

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

    def skill_level(self, tbl, sid):
        return s8s(tbl[sid])

    def require_mp(self, sid, lvl):
        ty = s8s(self.skill_type[sid * ST_STRIDE])
        if ty == 1:
            return 0
        i = self.active_index(sid)
        if i < 0:
            return 0
        row = i * 14
        mp = s16(int.from_bytes(self.active[row + 2:row + 4], "little")) * lvl \
            + s16(int.from_bytes(self.active[row + 4:row + 6], "little"))
        my = self.skill_level(self.my_lvl, 0x4C)
        if my > 0:
            add = self.skill_level(self.add_lvl, 0x4C)
            v = self.skill_detail_data_value(0x4C, my + add)
            mp += tdiv(mp * v, -100)
        return mp

    def total_counter(self, sid, lvl):
        flag = self.skill_type[sid * ST_STRIDE + 4]
        if flag == 0:
            return 0
        ty = s8s(u16(int.from_bytes(
            self.skill_type[sid * ST_STRIDE:sid * ST_STRIDE + 2], "little")))
        if ty == 1:
            return 0
        i = self.active_index(sid)
        if i < 0:
            return 0
        row = i * 14
        cnt = s16(int.from_bytes(self.active[row + 10:row + 12], "little")) * lvl \
            + s16(int.from_bytes(self.active[row + 12:row + 14], "little"))
        if flag != 1:
            return cnt
        my = self.skill_level(self.my_lvl, 0x4E)
        if my > 0:
            add = self.skill_level(self.add_lvl, 0x4E)
            v = self.skill_detail_data_value(0x4E, my + add)
            cnt += tdiv(cnt * v, -100)
        return cnt

    def moving_index(self, sid):
        for i in range(0x1A):
            if s8s(self.moving[i * 5]) == sid:
                return i
        return -1

    def blade_skill(self, ty):
        if self.unit_count <= 1:
            return 0
        uid = s16(int.from_bytes(self.unit1[2:4], "little"))
        idx = -1
        for i in range(BT_ROWS):
            if s16(int.from_bytes(
                    self.blade_tbl[i * 10 + 2:i * 10 + 4], "little")) == uid:
                idx = i
        if idx < 0:
            return 0
        if s16(int.from_bytes(
                self.blade_tbl[idx * 10 + 8:idx * 10 + 10], "little")) != ty:
            return 0
        return s16(self.blade_skill_value(idx) & 0xFFFF)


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


def tbl_args(env, keys=("bt", "st", "ad", "pd", "lv", "sl", "bn",
                        "rt", "c4", "c6", "mv", "my", "adl", "u1", "ld")):
    m = {"bt": env.blade_tbl, "st": env.skill_type, "ad": env.active,
         "pd": env.passive, "lv": env.lvl, "sl": env.slot,
         "bn": env.bonus, "rt": env.rec, "c4": env.c4, "c6": env.c6,
         "mv": env.moving, "my": env.my_lvl, "adl": env.add_lvl,
         "u1": env.unit1, "ld": env.leader}
    return ["%s=%s" % (k, bytes(m[k]).hex()) for k in keys if k in m]


def check(name, fn, env, idx=0, base=0, extra=None, which=2):
    args = ["idx=%d" % idx]
    if which != 2:
        args.append("which=%d" % which)
    if base:
        args.append("base=%d" % base)
    if extra:
        args += extra
    lvl = 0
    for a in extra or ():
        if a.startswith("lvl="):
            lvl = int(a[4:], 0)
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
        expected.append("BDV %d" % env.blade_data_value(idx, which))
    elif fn == "bsv":
        expected.append("BSV %d" % env.blade_skill_value(idx))
    elif fn == "sdv":
        expected.append("SDV %d" % env.skill_detail_data_value(idx, base))
    elif fn == "gai":
        expected.append("GAI %d" % env.active_index(idx))
    elif fn == "gpi":
        expected.append("GPI %d" % env.passive_index(idx))
    elif fn == "arm":
        expected.append("ARM %d" % env.require_mp(idx, lvl))
    elif fn == "atc":
        expected.append("ATC %d" % env.total_counter(idx, lvl))
    elif fn == "gmi":
        expected.append("GMI %d" % env.moving_index(idx))
    elif fn == "bsk":
        expected.append("BSK %d" % env.blade_skill(idx))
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

    # 7. bdv caso 0 @0x680f0: (s16)type*10 + 0x2fc + (s8)acc*0x190; slot
    #    0x80 ((s8)-1) NO casa con 0.
    e = BladeEnv()
    e.lvl[0] = 3
    e.rec[(0 << 4) + 0x2E:(0 << 4) + 0x30] = (0x0102).to_bytes(2, "little")
    e.slot[0:3] = bytes([0, 0x80, 0])
    e.bonus[0:3] = bytes([5, 9, 7])
    check("bdv_c0", "bdv", e, idx=0, which=0,
          extra=tbl_args(e, ("lv", "sl", "bn", "rt")))

    # 8. bdv caso 1 @0x681b0: (s8)acc sin +1; 200+1+3 = 204 -> -52.
    e = BladeEnv()
    e.lvl[0] = 1
    e.slot[0:3] = bytes([1, 1, 1])
    e.bonus[0:3] = bytes([200, 1, 3])
    check("bdv_c1", "bdv", e, idx=0, which=1,
          extra=tbl_args(e, ("lv", "sl", "bn")))

    # 9. bdv caso 3 @0x68206: x = (s16)((s8)acc + type) NEGATIVO ejercita
    #    la truncacion a cero de __aeabi_idiv (tdiv, no floor).
    e = BladeEnv()
    e.lvl[0] = 2
    e.rec[(0 << 4) + 0x2E:(0 << 4) + 0x30] = (0xFFF0).to_bytes(2, "little")
    e.slot[0:3] = bytes([3, 3, 3])
    e.bonus[0:3] = bytes([0x40, 0x40, 0x7F])
    check("bdv_c3_neg", "bdv", e, idx=0, which=3,
          extra=tbl_args(e, ("lv", "sl", "bn", "rt")))

    # 10. bdv caso 3 con x positivo y acc parcial (slot 4 no casa).
    e = BladeEnv()
    e.lvl[1] = 1
    e.rec[((0x14 * 1 + 0) << 4) + 0x2E:((0x14 * 1 + 0) << 4) + 0x30] = \
        (0x00C8).to_bytes(2, "little")
    e.slot[3:6] = bytes([3, 4, 3])
    e.bonus[3:6] = bytes([10, 50, 20])
    check("bdv_c3_pos", "bdv", e, idx=1, which=3,
          extra=tbl_args(e, ("lv", "sl", "bn", "rt")))

    # 11. bdv caso 4 @0x682ac: recursion getBladeDataValue((s8)c4[0], 3);
    #     base = (res*4)/10 + 5 (tdiv); acc*5. c4[0] = 2 (lvl[2] = 5 con
    #     su propio type en rec).
    e = BladeEnv()
    e.lvl[2] = 5
    e.lvl[3] = 4
    rec_off = ((0x14 * 2 + 4) << 4) + 0x2E
    e.rec[rec_off:rec_off + 2] = (0x0064).to_bytes(2, "little")
    e.c4[0] = 2
    e.slot[9:12] = bytes([4, 4, 4])
    e.bonus[9:12] = bytes([2, 3, 4])
    check("bdv_c4_rec", "bdv", e, idx=3, which=4,
          extra=tbl_args(e, ("lv", "sl", "bn", "rt", "c4")))

    # 12. bdv caso 4 con c4[0] = 0xFF -> id = -1 -> base = (-1<<2)/10 + 5
    #     = 0 + 5 = 5 (truncacion hacia cero del idiv, NO floor).
    e = BladeEnv()
    e.lvl[1] = 1
    e.c4[0] = 0xFF
    check("bdv_c4_negid", "bdv", e, idx=1, which=4,
          extra=tbl_args(e, ("lv", "c4")))

    # 13. bdv caso 5 @0x6831e: (18*(v+2)^2)/10 + 100 con v negativo.
    e = BladeEnv()
    e.lvl[0] = 1
    e.rec[0x0E:0x10] = (0xFFFB).to_bytes(2, "little")
    e.slot[0:3] = bytes([5, 5, 5])
    e.bonus[0:3] = bytes([0xFF, 1, 2])
    check("bdv_c5", "bdv", e, idx=0, which=5,
          extra=tbl_args(e, ("lv", "sl", "bn", "rt")))

    # 14. bdv caso 6 @0x683a4: base = (s16)c6[id*0x1a + 4] con id de
    #     blade_tbl @2; acc*10; clamp a 0xc8 (por encima).
    e = BladeEnv()
    e.lvl[0] = 1
    e.blade_tbl[2:4] = (3).to_bytes(2, "little")
    e.c6[3 * 0x1A + 4:3 * 0x1A + 6] = (0x00C0).to_bytes(2, "little")
    e.slot[0:3] = bytes([6, 6, 6])
    e.bonus[0:3] = bytes([5, 5, 5])
    check("bdv_c6_clamp", "bdv", e, idx=0, which=6,
          extra=tbl_args(e, ("lv", "sl", "bn", "bt", "c6")))

    # 15. bdv caso 6 sin clamp (base + acc*10 <= 0xc8).
    e = BladeEnv()
    e.lvl[0] = 1
    e.blade_tbl[2:4] = (3).to_bytes(2, "little")
    e.c6[3 * 0x1A + 4:3 * 0x1A + 6] = (0x0020).to_bytes(2, "little")
    e.slot[0:3] = bytes([6, 0x7F, 6])
    e.bonus[0:3] = bytes([5, 9, 5])
    check("bdv_c6_free", "bdv", e, idx=0, which=6,
          extra=tbl_args(e, ("lv", "sl", "bn", "bt", "c6")))

    # 16. bdv caso 7 @0x68420: base = (s16)c6[id*0x1a + 6]; clamp a 0xf.
    e = BladeEnv()
    e.lvl[0] = 1
    e.blade_tbl[2:4] = (1).to_bytes(2, "little")
    e.c6[1 * 0x1A + 6:1 * 0x1A + 8] = (0x000A).to_bytes(2, "little")
    e.slot[0:3] = bytes([7, 7, 7])
    e.bonus[0:3] = bytes([1, 2, 3])
    check("bdv_c7_free", "bdv", e, idx=0, which=7,
          extra=tbl_args(e, ("lv", "sl", "bn", "bt", "c6")))

    # 17. bdv caso 7 con clamp a 0xf.
    e = BladeEnv()
    e.lvl[0] = 1
    e.blade_tbl[2:4] = (1).to_bytes(2, "little")
    e.c6[1 * 0x1A + 6:1 * 0x1A + 8] = (0x0064).to_bytes(2, "little")
    e.slot[0:3] = bytes([7, 7, 7])
    e.bonus[0:3] = bytes([1, 1, 1])
    check("bdv_c7_clamp", "bdv", e, idx=0, which=7,
          extra=tbl_args(e, ("lv", "sl", "bn", "bt", "c6")))

    # 18. bdv caso 8 @0x68498: (s16)blade_tbl[idx*10+4] + (lvl-1)*15.
    e = BladeEnv()
    e.lvl[2] = 7
    e.blade_tbl[2 * 10 + 4:2 * 10 + 6] = (0x8001).to_bytes(2, "little")
    check("bdv_c8", "bdv", e, idx=2, which=8,
          extra=tbl_args(e, ("lv", "bt")))

    # 19. bdv caso 9 @0x684b0: (s16)type del registro de rec_tbl.
    e = BladeEnv()
    e.lvl[1] = 2
    rec_off = ((0x14 * 1 + 1) << 4) + 0x2E
    e.rec[rec_off:rec_off + 2] = (0x8765).to_bytes(2, "little")
    check("bdv_c9", "bdv", e, idx=1, which=9,
          extra=tbl_args(e, ("lv", "rt")))

    # 20. bdv: which fuera de rango (10 y -1) -> 0 @0x680d0-d4 (cmp bls).
    e = BladeEnv()
    e.lvl[0] = 1
    check("bdv_c10", "bdv", e, idx=0, which=10,
          extra=tbl_args(e, ("lv",)))
    check("bdv_cneg", "bdv", e, idx=0, which=-1,
          extra=tbl_args(e, ("lv",)))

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

    # 23. arm @0x675f0: tipo s8 @0 == 1 -> 0; mp = s16 active@2 * lvl +
    #     s16 @4; sin nivel de la skill 0x4c (my=0) sin descuento.
    e = BladeEnv()
    e.skill_type[0 * 0x1A] = 1
    e.active[0:2] = (5).to_bytes(2, "little")
    e.active[2:4] = (20).to_bytes(2, "little")
    e.active[4:6] = (10).to_bytes(2, "little")
    check("arm_tipo1", "arm", e, idx=0, extra=["lvl=3"] +
          tbl_args(e, ("st", "ad")))
    e = BladeEnv()
    e.active[0:2] = (5).to_bytes(2, "little")
    e.active[2:4] = (20).to_bytes(2, "little")
    e.active[4:6] = (10).to_bytes(2, "little")
    check("arm_basico", "arm", e, idx=5, extra=["lvl=3"] +
          tbl_args(e, ("st", "ad")))

    # 24. arm con descuento: my[0x4c]=2 + adl[0x4c]=1 -> v =
    #     sdv(0x4c, 3) con fila active id 0x4c (v3=50, v2=0) = 150;
    #     mp = 70 + tdiv(70*150, -100) = 70 - 105 = -35.
    e = BladeEnv()
    e.skill_type = bytearray(98 * ST_STRIDE)
    e.active[0:2] = (5).to_bytes(2, "little")
    e.active[2:4] = (20).to_bytes(2, "little")
    e.active[4:6] = (10).to_bytes(2, "little")
    e.active[14:16] = (0x4C).to_bytes(2, "little")
    e.active[14 + 6:14 + 8] = (50).to_bytes(2, "little")
    e.my_lvl[0x4C] = 2
    e.add_lvl[0x4C] = 1
    check("arm_desc", "arm", e, idx=5, extra=["lvl=3"] +
          tbl_args(e, ("st", "ad", "my", "adl")))

    # 25. atc @0x6772c: flag u8 st@4 == 0 -> 0; flag == 1: cnt =
    #     s16 active@0xa * lvl + s16 @0xc; my[0x4e] = 0 -> sin descuento.
    e = BladeEnv()
    e.skill_type[0 * 0x1A] = 2
    check("atc_flag0", "atc", e, idx=7, extra=["lvl=2"] +
          tbl_args(e, ("st", "ad")))
    e = BladeEnv()
    e.skill_type[0 * 0x1A] = 2
    e.skill_type[0 * 0x1A + 4] = 1
    e.active[0:2] = (7).to_bytes(2, "little")
    e.active[10:12] = (30).to_bytes(2, "little")
    e.active[12:14] = (5).to_bytes(2, "little")
    check("atc_basico", "atc", e, idx=7, extra=["lvl=2"] +
          tbl_args(e, ("st", "ad")))

    # 26. atc con descuento: my[0x4e]=1 + adl[0x4e]=2 -> v =
    #     sdv(0x4e, 3) = 3*40 = 120; cnt = 65 + tdiv(65*120, -100) =
    #     65 - 78 = -13.
    e = BladeEnv()
    e.skill_type = bytearray(98 * ST_STRIDE)
    e.skill_type[0] = 2
    e.skill_type[4] = 1
    e.active[0:2] = (7).to_bytes(2, "little")
    e.active[10:12] = (30).to_bytes(2, "little")
    e.active[12:14] = (5).to_bytes(2, "little")
    e.active[14:16] = (0x4E).to_bytes(2, "little")
    e.active[14 + 6:14 + 8] = (40).to_bytes(2, "little")
    e.my_lvl[0x4E] = 1
    e.add_lvl[0x4E] = 2
    check("atc_desc", "atc", e, idx=7, extra=["lvl=2"] +
          tbl_args(e, ("st", "ad", "my", "adl")))

    # 27. gmi @0x66a04: busca id s8 en 26 filas x 5; fila 3 = 7 -> 3;
    #     ausente -> -1.
    e = BladeEnv()
    e.moving[3 * 5] = 7
    check("gmi_ok", "gmi", e, idx=7, extra=tbl_args(e, ("mv",)))
    e = BladeEnv()
    check("gmi_miss", "gmi", e, idx=7, extra=tbl_args(e, ("mv",)))

    # 28. bsk @0x68608: (s8)*unitIndexCount <= 1 -> 0.
    e = BladeEnv()
    e.unit_count = 1
    check("bsk_count1", "bsk", e, idx=3,
          extra=["uc=1"] + tbl_args(e, ("bt", "u1")))

    # 29. bsk match: fila 2 con id 0x14, tipo @8 = 3; unit1 charIdx
    #     s16 @2 = 0x14; type = 3 -> (s16)bsv(2) (lvl[2] = 0 -> v = -1,
    #     tipo 3 -> -1*10 = -10).
    e = BladeEnv()
    e.unit_count = 2
    e.blade_tbl[2 * 10 + 2:2 * 10 + 4] = (0x14).to_bytes(2, "little")
    e.blade_tbl[2 * 10 + 8:2 * 10 + 10] = (3).to_bytes(2, "little")
    e.unit1[2:4] = (0x14).to_bytes(2, "little")
    check("bsk_match", "bsk", e, idx=3,
          extra=["uc=2"] + tbl_args(e, ("bt", "u1")))

    # 30. bsk tipo distinto -> 0.
    check("bsk_tipo", "bsk", e, idx=4,
          extra=["uc=2"] + tbl_args(e, ("bt", "u1")))

    # 31. bsk sin match -> 0.
    e = BladeEnv()
    check("bsk_miss", "bsk", e, idx=3,
          extra=["uc=2"] + tbl_args(e, ("bt", "u1")))

    # 32. bsk: el ULTIMO match gana (filas 0 y 3 con el mismo id; usa
    #     la fila 3, tipo 0 -> (v*2+5) con v = -1 -> -2 + 5 = 3... v*2+5
    #     con v = -1: -2 + 5 = 3).
    e = BladeEnv()
    e.unit_count = 2
    e.blade_tbl[0 * 10 + 2:0 * 10 + 4] = (0x20).to_bytes(2, "little")
    e.blade_tbl[0 * 10 + 8:0 * 10 + 10] = (3).to_bytes(2, "little")
    e.blade_tbl[3 * 10 + 2:3 * 10 + 4] = (0x20).to_bytes(2, "little")
    e.blade_tbl[3 * 10 + 8:3 * 10 + 10] = (0).to_bytes(2, "little")
    e.unit1[2:4] = (0x20).to_bytes(2, "little")
    check("bsk_last", "bsk", e, idx=0,
          extra=["uc=2"] + tbl_args(e, ("bt", "u1")))

    print("---")
    if FAILS:
        print("FALLAS: %d -> %s" % (len(FAILS), ", ".join(FAILS)))
        return 1
    print("TODO OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
