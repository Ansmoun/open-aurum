#!/usr/bin/env python3
"""Test del nucleo melee (normalHitUnit @0x61634 y su orbita;
docs/contract_combat.md) via el modo CLI `attack`:

    paperdoll <assets_root> melee <mapId> [flags]

Referencia independiente en Python: reimplementa setMyStat @0x5fda8
(constantes + CHAR_DATA @ELF 0x10049c + MAP_DATA @ELF 0xbe2d6),
hitSwordAttack @0x63f04, normalHitUnit @0x61634 (gates, esquiva, punteria,
stats/defensa/critico/elementos con divisor -300, muerte/flinch),
addHit @0x6afa4 y addKill @0x6af28 sobre los mismos bytes del ELF, y
compara linea a linea con la salida del binario (hooks DMG/STATUS/DEAD/
EVENT + HIT + HP/COMBO/KILLSTREAK).

RNG: getRandom @0x7baf4 es nondeterminista -> LCG determinista compartido
(state*1103515245+12345, v = state>>16); decideRunByRandomRate @0x7bb80
consume SIEMPRE rand_less(10000) antes de decidir (asm ELF 0x6bb80).

Deudas M2a no cubiertas aqui (combo/arma M2b, rama lider de commonAct,
weaponType6, skills): ver docs/contract_combat.md.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

CHARD_ELF = 0x10049C     # CHAR_DATA, records de 0x1a
MAPD_ELF = 0xBE2D6       # MAP_DATA, records de 0x24

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf  # noqa: E402

ELF = Elf()
CHAR_DATA = ELF.read(CHARD_ELF, 7540)
MAP_DATA = ELF.read(MAPD_ELF, 0x24 * 4)

ENEMY_TAB = (0, 0, 0, 1, 1, 1, 2, 4, 0, 3, 3)   # getEnemyType @0x5b44c


def s16(v):
    return v - 0x10000 if v >= 0x8000 else v


def s8(v):
    return v - 256 if v >= 128 else v


def s32(v):
    v &= 0xffffffff
    return v - 0x100000000 if v >= 0x80000000 else v


def trunc_div(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


class LCG:
    def __init__(self, seed):
        self.s = seed & 0xffffffff

    def rand_less(self, n):
        self.s = (self.s * 1103515245 + 12345) & 0xffffffff
        v = self.s >> 16
        if n <= 0:
            return v
        return v % n


def decide_run(rng, n):
    v = rng.rand_less(10000)          # siempre consume (asm 0x6bb80)
    if n <= 0:
        return False
    if n >= 0x65:
        return True
    if 100 % n == 0:
        return v % (100 // n) == 0
    return (v % 100) < n


class Unit:
    def __init__(self, idx):
        self.idx = idx
        self.b = bytearray(0x1E0)

    def s16(self, off):
        return struct.unpack_from("<h", self.b, off)[0]

    def u16(self, off):
        return struct.unpack_from("<H", self.b, off)[0]

    def s32(self, off):
        return struct.unpack_from("<i", self.b, off)[0]

    def w16(self, off, v):
        struct.pack_into("<H", self.b, off, v & 0xFFFF)

    def w32(self, off, v):
        struct.pack_into("<i", self.b, off, s32(v))


def char_rec(ch):
    return CHAR_DATA[ch * 0x1A:(ch + 1) * 0x1A]


def enemy_type(u):
    if u.b[0x12] > 0xA:
        return -1
    return ENEMY_TAB[u.b[0x12]]


def set_my_stat(u, is_enemy, map_rec):
    """setMyStat @0x5fda8 (reset_my_stat = no-op en el CLI)."""
    rec = char_rec(u.s16(2))
    u.b[0x11] = rec[2]
    v4 = s16(rec[4] | rec[5] << 8)
    u.w32(0x18, v4)
    u.w32(0x14, v4 * v4)
    u.b[0x96] = 0
    u.b[0x97] = 0
    u.b[0x98] = 0xFF
    u.w16(0x92, 0)
    u.w16(0x94, 0)
    u.w16(0xA0, 0)
    u.w16(0xA2, 0xFFFF)
    u.w16(0xA4, 0xFFFF)
    u.w16(0xAC, 0)
    u.w16(0xAE, 0)
    u.w16(0xB4, 0)
    u.w32(0xC0, 0)
    u.w32(0xC4, 0)
    u.b[0xC8] = 0xFF
    if is_enemy == 0:
        u.w32(0x1C, 0x95)
        u.w32(0x20, 0x95)
        u.w32(0x24, 0x4F)
        u.w32(0x28, 0x4F)
        u.b[0x2C] = 1
        u.b[0x2D] = 1
        u.b[0x2E] = 0
        for o in range(0x34, 0x44, 4):
            u.w32(o, 1)
        for o in range(0x44, 0x64, 4):
            u.w32(o, 0)
        u.b[0x82] = 0
        for o in (0x64, 0x66, 0x68, 0x6A):
            u.w16(o, 0)
        u.b[0x83] = 8
        u.w16(0x70, 1)
        u.w16(0x78, 1)
        u.w16(0x7A, 1)
        u.w16(0x7C, 0)
        u.w16(0x7E, 0)
        u.w16(0x80, 0)
        u.w32(0x88, 0)
        u.w32(0x8C, 0x1E)
        u.w16(0x90, 1)
        u.w32(0x1C, u.s32(0x20))
        u.w32(0x24, u.s32(0x28))
        return
    u.w32(0x1C, 10)
    u.w32(0x20, 10)
    u.w32(0x24, 10)
    u.w32(0x28, 10)
    for o in range(0x34, 0x44, 4):
        u.w32(o, 1)
    for o in range(0x44, 0x64, 4):
        u.w32(o, 1)
    u.w16(0x70, 1)
    u.w16(0x78, 1)
    u.w16(0x7A, 1)
    u.w16(0x7C, 1)
    u.w16(0x7E, 1)
    for o in (0x64, 0x66, 0x68, 0x6A):
        u.w16(o, 0)
    u.w16(0x80, 0)
    elem = map_rec[0x16] | (map_rec[0x17] << 8)
    u.b[0x82] = elem & 0xFF
    if u.b[0x12] in (9, 10):
        u.b[0x82] = 0
    u.b[0x83] = (rec[6] | (rec[7] << 8)) & 0xFF
    u.b[0x84] = 1
    u.w32(0x88, 0)
    u.w32(0x8C, 10)
    u.w16(0x90, s8(map_rec[8]) & 0xFFFF)   # hardcore = 0
    if u.s16(0xA6) != 1:
        u.b[0x82] = 0
    u.w32(0x1C, u.s32(0x20))
    u.w32(0x24, u.s32(0x28))


def drop_unit(u, tx, ty):
    """dropUnit: centro de tile (c_otp: t*18+9)."""
    u.w16(0x92, tx * 18 + 9)
    u.w16(0x94, ty * 18 + 9)


def element_damage(e1, e2, e3, e4, r1, r2, r3, r4):
    """elementDamage @0x575e0: divisor DAT_00057660 = -300."""
    s = 0
    for e, r in ((e1, r1), (e2, r2), (e3, r3), (e4, r4)):
        t = s32(e + trunc_div(e * r, -300))
        if t > 0:
            s += t
    return s


def within_range(x1, y1, x2, y2):
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)


def close_between(a, b):
    dx = a.s16(0x92) - b.s16(0x92)
    dy = a.s16(0x94) - b.s16(0x94)
    return dx * dx + dy * dy


def get_dir_u(a, b):
    """getTargetDirectionU @0x70d3c (fiel al pdc, asignaciones por coma)."""
    dx = b.s16(0x92) - a.s16(0x92)
    dy = b.s16(0x94) - a.s16(0x94)
    ax, ay = abs(dx), abs(dy)
    r = 4
    if ax < ay:
        a_true = True
    else:
        r = 6
        if dx < 1:
            r = 2
            a_true = -1 < dx
        else:
            a_true = False
    if a_true:
        if ay < ax:
            b_true = True
        else:
            r = 0
            b_true = dy < 1
        if b_true:
            r = 4
    return r


class Sim:
    """Estado del modo attack: 3 unidades + globals de combate."""

    def __init__(self, seed):
        self.rng = LCG(seed)
        self.lines = []
        self.leader_idx = 0
        self.units = [Unit(i) for i in range(3)]
        self.combo_counter = 0
        self.max_combo = 0
        self.combo_max_tbl = [0] * 4
        self.kill_count_tbl = [0] * 4
        self.combo_flag_f = 0
        self.combo_flag_10 = 0
        self.hit_cur = 0
        self.hit_last = 0
        self.kill_streak = 1
        self.kill_prev = 0
        self.kill_flag_f = 0
        self.kill_flag_10 = 0
        self.combo_hero_idx = 0

    def dmg_print(self, t, px, py, val):
        self.lines.append("DMG %d %d %d %d" % (t, s16(px), s16(py), val))

    def set_status(self, u, st):
        if u.b[0x96] != st:
            u.w16(0xAC, 0)
        u.b[0x96] = st & 0xFF
        self.lines.append("STATUS %d %d" % (u.b[0], st))
        if st == 4:
            self.lines.append("DEAD %d" % u.b[0])

    def setup(self, mid, att_xy, tgt_xy, hp_ov):
        u0 = self.units[0]
        u0.w16(0xA6, 0)
        u0.w16(2, 0)
        u0.b[0xD8] = 1
        u0.b[0] = 0
        set_my_stat(u0, 0, MAP_DATA[0:0x24])
        drop_unit(u0, 10, 10)
        u1 = self.units[1]
        u1.w16(0xA6, 0)
        u1.w16(2, 6)
        u1.b[0xD8] = 1
        u1.b[0] = 1
        set_my_stat(u1, 0, MAP_DATA[0:0x24])
        drop_unit(u1, *att_xy)
        u2 = self.units[2]
        u2.w16(0xA6, 1)
        u2.w16(2, mid)
        u2.b[0x12] = (char_rec(mid)[0] | (char_rec(mid)[1] << 8)) & 0xFF
        u2.b[0xD8] = 1
        u2.b[0] = 2
        set_my_stat(u2, 1, MAP_DATA[0:0x24])
        drop_unit(u2, *tgt_xy)
        if hp_ov >= 0:
            u2.w32(0x1C, hp_ov)
            u2.w32(0x20, hp_ov)

    def apply_set(self, spec):
        for tok in spec.split(","):
            parts = tok.split(":")
            idx = int(parts[0], 0)
            off = int(parts[1], 0)
            val = int(parts[2], 0)
            wide = int(parts[3], 0) if len(parts) > 3 else 1
            u = self.units[idx]
            if wide == 2:
                u.w16(off, val)
            else:
                u.b[off] = val & 0xFF

    def can_boss_damage(self, u):
        return u.b[0x12] != 6

    def search(self, att, px, py, w, h, mode):
        """searchCloseTargetInsideRange @0x5bbe8 (lista contraria)."""
        best, best_d = None, 0xF4240
        for t in self.units:
            if t is att or not t.b[0xD8] or t.b[0] >= 0x80 or \
                    t.b[0x96] == 4:
                continue
            if att.s16(0xA6) == 1:
                if t.s16(0xA6) != 0:
                    continue
            else:
                if t.s16(0xA6) != 1:
                    continue
            d = within_range(px, py, t.s16(0x92), t.s16(0x94))
            if mode == 0:
                if not (px <= t.s16(0x92) <= px + w and py <= t.s16(0x94)):
                    continue
                if not (t.s16(0x94) <= py + h):
                    continue
                if d < best_d:
                    best, best_d = t, d
            elif mode == 1:
                if d <= w * w and d < best_d:
                    best, best_d = t, d
        return best

    def search_close(self, origin):
        """searchCloseTarget @0x5bb3c (lista contraria, init 0xf4240)."""
        if origin.s16(0xA6) == 1:
            cands = self.units[:2]      # lista base, counts[0] = 2
        else:
            cands = self.units[2:]      # lista enemigos +0xa0, counts[1] = 1
        best, best_d = -1, 0xF4240
        for t in cands:
            if s8(t.b[0]) == -1 or t.b[0x96] == 4:
                continue
            d = close_between(origin, t)
            if d < best_d:
                best, best_d = s8(t.b[0]), d
        if best < 0:
            return None
        return self.units[best]

    def normal_hit_unit(self, att, tgt):
        if att.s16(2) < 0 or tgt.s16(2) < 0:
            return 0
        if tgt.s16(0xA6) == 2 or tgt.b[0x96] == 4:
            return 0
        att_is_hero = att.b[0] == self.leader_idx
        if not att_is_hero:
            local_20 = 1 if att.s16(0xA6) == 0 else 0
            dodge = 0     # combo_unit/tbl9 NULL -> buff-derived 0
        else:
            local_20 = 0
            dodge = tgt.s16(0x80)
        if decide_run(self.rng, dodge):
            self.dmg_print(7, tgt.u16(0x92) - 0xF, tgt.s16(0x94), -1)
            return 0
        if not att_is_hero:
            if not decide_run(self.rng, att.s16(0x78)):
                self.dmg_print(4, tgt.u16(0x92) - 0xF, tgt.s16(0x94), -1)
                return 0
            if local_20 and not self.can_boss_damage(tgt):
                self.dmg_print(7, tgt.u16(0x92) - 0xF, tgt.s16(0x94), -1)
                return 0
        elif enemy_type(tgt) != 3:
            rate = att.s16(0x78)
            diff = tgt.s16(0x90) - att.s16(0x90)
            if diff >= 1:
                if diff < 4:
                    rate -= 10
                elif diff < 7:
                    rate -= 0x1E
                elif diff < 0xB:
                    rate -= 0x32
                else:
                    rate -= 0x5A
            if rate < 0x60:
                rate = 10 if rate < 10 else rate
            else:
                rate = 0x5F
            if not decide_run(self.rng, rate):
                self.dmg_print(2, tgt.u16(0x92) - 0xF, tgt.s16(0x94), -1)
                return 0
            if not self.can_boss_damage(tgt):
                self.dmg_print(7, tgt.u16(0x92) - 0xF, tgt.s16(0x94), -1)
                return 0
        s_min0 = att.s32(0x34)
        s_max = att.s32(0x38)
        defense = tgt.s16(0x70)
        dmg = self.rng.rand_less(s_max - s_min0 + 1) + s_min0
        if tgt.b[0x6C] == 0:
            dmg = dmg - defense
            if dmg < 1:
                dmg = 1
        else:
            dmg = 1
        crit_chance = att.s16(0x7C) >> 2
        if crit_chance < 2:
            crit_chance = 2
        crit = decide_run(self.rng, crit_chance)
        if crit:
            dmg = s32(dmg + trunc_div(dmg * att.s16(0x7E), 100))
        dmg += element_damage(att.s32(0x48), att.s32(0x44), att.s32(0x4C),
                              att.s32(0x50), tgt.s16(0x66), tgt.s16(0x64),
                              tgt.s16(0x68), tgt.s16(0x6A))
        tgt.w32(0x1C, tgt.s32(0x1C) - dmg)
        tpx = tgt.s16(0x92)
        tpy = tgt.s16(0x94)
        if not crit:
            if tgt.s16(0xA6) != 1:
                t, px, py = 1, tpx, tpy
            else:
                t, px, py = 0, tpx, s16(tpy - 0xF)
        elif local_20 == 0:
            t, px, py = 1, tpx, tpy
        else:
            t, px, py = 0, tpx, s16(tpy - 0xF)
        self.dmg_print(t, px, py, dmg)
        if att.b[0x12] == 0xA and tgt.b[0] == self.leader_idx and \
                tgt.s32(0x1C) < 1:
            tgt.w16(0x1C, 1)
            tgt.w16(0x1E, 0)
        if tgt.s32(0x1C) < 1:
            att.w16(0xA0, 0)
            if local_20:
                if tgt.b[0x96] == 4:
                    return 1
                if tgt.b[0x12] != 6:
                    self.lines.append("EVENT 2 11 7 %d" % tgt.s16(2))
                self.set_status(tgt, 4)
                return 1
            self.set_status(tgt, 4)
            return 1
        tgt.w16(0xB8, 6)
        tgt.w16(0xBE, s8(att.b[0x11]))
        if local_20 == 0:
            if tgt.b[0x96] != 0xB:
                self.set_status(tgt, 5)
            return 1
        if tgt.b[0x12] != 6 and enemy_type(tgt) == 0:
            if not decide_run(self.rng, 0):
                self.set_status(tgt, 5)
            else:
                # setBaseWeaponEffect @0x57712 (u31; con rate 0 la rama
                # es inalcanzable, se refleja por 1:1).
                tgt.b[0xD4] = 0x22
                tgt.b[0xC9] = 0
                self.set_status(tgt, 0x2D)
                tgt.b[0xD5] = 0x1E
        return 1

    def hit_sword_attack(self, att):
        """hitSwordAttack @0x63f04 (rama weaponType6: tablas NULL)."""
        if att.s16(0xA6) == 0:
            for t in self.units:
                if not t.b[0xD8] or t is att or t.s16(0xA6) != 1:
                    continue
                if t.b[0x96] != 4 and \
                        close_between(att, t) <= att.s32(0x14):
                    self.normal_hit_unit(att, t)
            return
        for t in self.units:
            if not t.b[0xD8] or t is att or t.s16(0xA6) != 0:
                continue
            if t.b[0x96] != 4 and \
                    close_between(att, t) <= att.s32(0x14):
                self.normal_hit_unit(att, t)

    def common_act(self, u):
        """ACTION_ATTACK_commonAct @0x64070 (rama lider: M2b)."""
        if u.s16(0xA6) == 0 and u.b[0] == self.leader_idx:
            return
        rec = char_rec(u.s16(2))
        atk = s16(rec[2] | rec[3] << 8)
        w10 = rec[0x10] | rec[0x11] << 8
        if atk != 1:
            self.hit_sword_attack(u)
        u.w16(0xAE, w10)
        if u.b[0x96] != 4:
            self.set_status(u, 0)

    def add_hit(self):
        old = self.combo_counter
        self.combo_counter = (old + 1) & 0xFFFF
        self.max_combo = s16(old)
        v = s16(old + 1) - 1
        hidx = self.combo_hero_idx
        if 0 <= hidx < 4 and self.combo_max_tbl[hidx] < v:
            self.combo_max_tbl[hidx] = v
            if 1 < v:
                self.combo_flag_f = 0xF
        if 0 < old:
            self.combo_flag_10 = 10
            if self.hit_last != self.hit_cur:
                self.hit_last = self.hit_cur

    def add_kill(self):
        hidx = self.combo_hero_idx
        if 0 <= hidx < 4:
            self.kill_count_tbl[hidx] += 1
        if self.kill_prev == self.hit_cur:
            self.kill_streak = (self.kill_streak + 1) & 0xFFFF
            if 1 < self.kill_streak:
                self.kill_flag_f = self.kill_streak & 0xFF
                self.kill_flag_10 = 0xF
        else:
            self.kill_prev = self.hit_cur
            self.kill_streak = 1


def run_cli(map_id, extra):
    out = subprocess.run([BIN, ASSETS, "melee", str(map_id)] + extra,
                         capture_output=True, text=True)
    if out.returncode != 0:
        raise SystemExit("melee fallo: %s %s" % (out.stdout, out.stderr))
    return out.stdout.splitlines()


def sim_scenario(seed, ticks, direct, hits, kills, find, set_spec,
                 att_xy, tgt_xy, mid, hp_ov, src=1):
    """Reorquestacion del modo attack en Python (mismo orden de salida)."""
    sim = Sim(seed)
    sim.setup(mid, att_xy, tgt_xy, hp_ov)
    if set_spec:
        sim.apply_set(set_spec)
    att = sim.units[1]
    tgt = sim.units[2]
    if find == 2:
        sunit = sim.units[src]
        found = sim.search_close(sunit)
        sim.lines.append("FOUND %d" % (found.b[0] if found else -1))
        ticks = 0
    elif find >= 0:
        if find == 0:
            x, y = att.s16(0x92), att.s16(0x94)
            w, h = 0x36, 0x48
            if att.b[0x97] in (2, 6):
                w, h = h, w
            x -= w >> 1
            y -= h >> 1
            found = sim.search(att, x, y, w, h, 0)
        else:
            rng_ = att.s16(0x18)
            found = sim.search(att, att.s16(0x92), att.s16(0x94),
                               rng_, rng_, 1)
        if found:
            att.w16(0xA0, 1)
            att.w16(0xA2, found.b[0])
            sim.lines.append("FOUND %d" % found.b[0])
            if find == 1:
                sim.lines.append("DIR %d" % get_dir_u(att, found))
        else:
            sim.lines.append("FOUND -1")
    else:
        att.w16(0xA0, 1)
        att.w16(0xA2, 2)
    if direct[0] < 0:
        for _ in range(ticks):
            if tgt.b[0x96] == 4:
                break
            hp_before = tgt.s32(0x1C)
            sim.set_status(att, 2)
            sim.common_act(att)
            hp_now = tgt.s32(0x1C)
            if hp_now != hp_before:
                sim.lines.append("HIT %d -> %d hp %d"
                                 % (att.b[0], tgt.b[0], hp_now))
    else:
        da, dt = sim.units[direct[0]], sim.units[direct[1]]
        for _ in range(direct[2]):
            hp_before = dt.s32(0x1C)
            sim.normal_hit_unit(da, dt)
            hp_now = dt.s32(0x1C)
            if hp_now != hp_before:
                sim.lines.append("HIT %d -> %d hp %d"
                                 % (direct[0], direct[1], hp_now))
    for _ in range(hits):
        sim.add_hit()
    for _ in range(kills):
        sim.add_kill()
    for i, u in enumerate(sim.units):
        sim.lines.append("HP %d %d %d %d"
                         % (i, u.s32(0x1C), u.s32(0x20), u.b[0x96]))
    sim.lines.append("COMBO %d" % sim.combo_counter)
    sim.lines.append("KILLSTREAK %d" % sim.kill_streak)
    return sim.lines


FAILS = []


def check(name, extra, seed, ticks, direct, hits, kills, find, set_spec,
          att_xy=(12, 10), tgt_xy=(14, 10), mid=188, hp_ov=-1, src=1):
    got = run_cli(0, extra)
    want = sim_scenario(seed, ticks, direct, hits, kills, find, set_spec,
                        att_xy, tgt_xy, mid, hp_ov, src)
    if got != want:
        FAILS.append(name)
        print("FALLO %s" % name)
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            mark = "  " if g == w else "!!"
            print("  %s C=%-42s PY=%s" % (mark, g, w))
    else:
        print("ok %s (%d lineas)" % (name, len(got)))


# A: dano minimo + muerte (party -> enemigo; hit parcheado a 100 para
# determinismo; dmg = roll(1) - def 1 -> min 1; 10 golpes matan hp 10).
check("A dano-muerte",
      ["n=12", "hp=10", "seed=7", "set=1:0x78:100"],
      7, 12, (-1,), 0, 0, -1, "1:0x78:100", hp_ov=10)

# B: esquiva (atacante HERO direct -> dodge = s16@0x80 del objetivo;
# 200 >= 0x65 -> esquiva siempre -> print 7, hp intacto).
check("B esquiva",
      ["direct=0:2:3", "seed=11", "set=2:0x80:200"],
      11, 1, (0, 2, 3), 0, 0, -1, "2:0x80:200")

# C: gate status 4 (objetivo muerto -> hitSwordAttack lo salta).
check("C gate-status4",
      ["n=2", "seed=13", "set=2:0x96:4"],
      13, 2, (-1,), 0, 0, -1, "2:0x96:4")

# D: gate NPC (tipo 2 -> normalHitUnit rechaza sin print).
check("D gate-npc",
      ["n=2", "seed=17", "set=2:0xa6:2"],
      17, 2, (-1,), 0, 0, -1, "2:0xa6:2")

# E: heroe directo con critico 50% + mult 150 + level-diff (20 vs 1 ->
# rate 1-0x5a -> clamp 10).
check("E heroe-crit-level",
      ["direct=0:2:4", "seed=42", "set=0:0x7c:200,0:0x7e:150,2:0x90:20"],
      42, 1, (0, 2, 4), 0, 0, -1, "0:0x7c:200,0:0x7e:150,2:0x90:20")

# F: elementos (e@0x44=232 vs resist@0x64=100: 232+232*100/-300 = 155;
# dmg = 1 + 155 = 156 -> muerte de un golpe).
check("F elementos",
      ["direct=0:2:2", "seed=99", "set=0:0x44:232,2:0x64:100"],
      99, 1, (0, 2, 2), 0, 0, -1, "0:0x44:232,2:0x64:100")

# G: counters (addHit x3 -> COMBO 3; addKill x2 con kill_prev==hit_cur ->
# racha 3).
check("G counters",
      ["n=0", "hit=3", "kill=2"],
      1, 0, (-1,), 3, 2, -1, None)

# H: busqueda de objetivo (find=0 caja de golpe 0x36x0x48 centrada;
# find=1 radio 40 -> 1296 <= 1600, enemigo a la derecha -> DIR 6).
check("H1 find-caja",
      ["find=0", "tgt=13:10", "n=0"],
      1, 0, (-1,), 0, 0, 0, None, tgt_xy=(13, 10))
check("H2 find-radio",
      ["find=1", "tgt=13:10", "n=0", "set=1:0x18:40:2"],
      1, 0, (-1,), 0, 0, 1, "1:0x18:40:2", tgt_xy=(13, 10))

# S: searchCloseTarget @0x5bb3c (find=2, src elige origen: 0 lider,
# 1 atacante, 2 enemigo). type 0 -> lista enemigos; type 1 -> base.
check("S1 close-enemigo",
      ["find=2", "src=1"],
      1, 0, (-1,), 0, 0, 2, None, src=1)
check("S2 close-cercano",
      ["find=2", "src=2", "n=0"],
      1, 0, (-1,), 0, 0, 2, None, src=2)
check("S3 close-lejos",
      ["find=2", "src=2", "att=30:10", "n=0"],
      1, 0, (-1,), 0, 0, 2, None, att_xy=(30, 10), src=2)
check("S4 close-status4",
      ["find=2", "src=1", "set=2:0x96:4"],
      1, 0, (-1,), 0, 0, 2, "2:0x96:4", src=1)
check("S5 close-slot-vacio",
      ["find=2", "src=1", "set=2:0:255"],
      1, 0, (-1,), 0, 0, 2, "2:0:255", src=1)

# E: hitElementDamage @0x57664 (elemento (s8) 5o arg, x3 por caso:
# 1->a, 2->c, 3->b, 4->d, resto 0).
for a, b, c, d, el, want in ((10, 20, 30, 40, 1, 30),
                             (10, 20, 30, 40, 2, 90),
                             (10, 20, 30, 40, 3, 60),
                             (10, 20, 30, 40, 4, 120),
                             (10, 20, 30, 40, 0, 0),
                             (10, 20, 30, 40, 5, 0),
                             (-3, 0, 0, 0, 1, -9)):
    p = subprocess.run([BIN, ASSETS, "helem", str(a), str(b), str(c),
                        str(d), str(el)], capture_output=True, text=True)
    if p.stdout != "HELEM %d\n" % want or p.returncode != 0:
        FAILS.append("helem_%d" % el)
        print("FALLA helem %d,%d,%d,%d,%d: %r" % (a, b, c, d, el,
                                                  p.stdout))
    else:
        print("OK helem_%d" % el)

# W: set/getWeaponEffectDataIndex @0x66d50/0x66d60 (par str/ldr del
# int 0x7f694 via GOT 0x79da4).
for v in (0, 3, -1, 999):
    p = subprocess.run([BIN, ASSETS, "weff", str(v)],
                       capture_output=True, text=True)
    if p.stdout != "WEFF %d\n" % v or p.returncode != 0:
        FAILS.append("weff_%d" % v)
        print("FALLA weff %d: %r" % (v, p.stdout))
    else:
        print("OK weff_%d" % v)

# W2: setWeaponDamageEffect @0x58d38 (ELF 0x48d38) — particula de
# impacto de arma + setShake segun el bit de grupo de effbit_tbl[eff*9].
# t1 = tabla u16 weapon->effect (idx 0x9f kind!=0 / 0xd4 kind==0; en el
# binario *(GOT 0x795c0) -> 0x11e872, .bss runtime), t2 = tabla u8
# efectivo*9 -> bit (*(GOT 0x792e0) -> 0xeeaf0, datos ELF). Divisor de
# stats/resistencias DAT_00058fa0 = -300 (trunc). Grupos: bit 7/8 ->
# y exacto (9 / 0xd/0x13/0xc/0x12), bits 4-6 -> setShake(4,4) + y-0xf
# (8 / 0xd/0x11/0xc/0x10), bits 0-3 -> y-0xf (7 / 0xd/0xf/0xc/0xe),
# sin bit -> nada. elem=0 auto-detecta el stat dominante.

T2_REAL = ELF.read(0xEEAF0, 0xC0)   # *(GOT 0x792e0) -> 0xeeaf0


def wdeff_build_t1(eff):
    """Tabla u16 de 0xd6 entradas con basura detectable salvo 0x9f/0xd4."""
    t = bytearray()
    for i in range(0xd6):
        v = ((i * 7) % 4001) - 2000
        t += struct.pack("<h", v)
    for idx in (0x9f, 0xd4):
        struct.pack_into("<h", t, idx * 2, eff)
    return bytes(t)


def wdeff_build_t2(bits):
    """Tabla u8: entrada eff*9 = bits[eff], resto basura detectable."""
    t = bytearray((i % 251) + 9 for i in range(0xc0))
    for eff, bit in bits.items():
        t[eff * 9] = bit
    return bytes(t)


def wdeff_mirror(stats_hex, fx, t1, t2, kind, elem):
    """Espejo independiente de setWeaponDamageEffect @0x58d38.
    Devuelve lista de eventos ('SHAKE', a, b) / ('PARTICLE', x, y, a,
    type, flag). stats_hex None = record nulo (param_1 == 0)."""
    ev = []
    if stats_hex is None:
        return ev
    idx = 0xd4 if kind == 0 else 0x9f
    eff = s16(struct.unpack_from("<H", t1, idx * 2)[0])
    if eff < 0:
        return ev
    if elem == 0:
        if kind == 0:
            bases = (0x58, 0x54, 0x5c, 0x60)
        else:
            bases = (0x48, 0x44, 0x4c, 0x50)

        def scaled(so, ro):
            v = s32(struct.unpack_from("<i", stats_hex, so)[0])
            r = s16(struct.unpack_from("<H", fx, ro)[0])
            return v + trunc_div(v * r, -300)

        a = scaled(bases[0], 0x66)
        b = scaled(bases[1], 0x64)
        c = scaled(bases[2], 0x68)
        d0 = s32(struct.unpack_from("<i", stats_hex, bases[3])[0])
        r = s16(struct.unpack_from("<H", fx, 0x6a)[0])
        d = d0 + trunc_div(d0 * r, -300)
        if a < 1:
            a = 0
            elem = 0
        else:
            elem = 3
        if a < b:
            elem = 4
            a = b
        if a < c:
            elem = 1
            a = c
        if a < d:
            elem = 2
    eff9 = eff * 9
    bit = t2[eff9]
    if bit > 8:
        return ev
    mask = 1 << s8(bit)
    x = s16(struct.unpack_from("<H", fx, 0x92)[0])
    y = s16(struct.unpack_from("<H", fx, 0x94)[0])
    if mask & 0x180:
        tbl = {1: 0xd, 2: 0x13, 3: 0xc, 4: 0x12}
        typ = tbl.get(elem, 9)
    elif mask & 0x70:
        ev.append(("SHAKE", 4, 4))
        y -= 0xf
        tbl = {1: 0xd, 2: 0x11, 3: 0xc, 4: 0x10}
        typ = tbl.get(elem, 8)
    elif mask & 0xf:
        y -= 0xf
        tbl = {1: 0xd, 2: 0xf, 3: 0xc, 4: 0xe}
        typ = tbl.get(elem, 7)
    else:
        return ev
    ev.append(("PARTICLE", x, y, 1, typ, 0))
    return ev


def _fmt_wdeff(ev):
    out = ""
    for e in ev:
        if e[0] == "SHAKE":
            out += "SHAKE %d %d\n" % (e[1], e[2])
        else:
            out += "PARTICLE %d %d %d %d %d\n" % e[1:]
    return out


def wdeff_check(tag, stats, fx, t1, t2, kind, elem):
    want = _fmt_wdeff(wdeff_mirror(stats, fx, t1, t2, kind, elem))
    shex = "0" if stats is None else stats.hex()
    p = subprocess.run([BIN, ASSETS, "wdeff", str(kind), str(elem),
                        shex, fx.hex(), t1.hex(), t2.hex()],
                       capture_output=True, text=True)
    if p.stdout != want or p.returncode != 0:
        FAILS.append("wdeff_%s" % tag)
        print("FALLA wdeff %s: got %r want %r (rc=%d)" %
              (tag, p.stdout, want, p.returncode))
    else:
        print("OK wdeff_%s" % tag)


def _wdeff_stats(a, b, c, d):
    buf = bytearray(0x80)
    struct.pack_into("<iiii", buf, 0x58, a, b, c, d)
    struct.pack_into("<iiii", buf, 0x48, a, b, c, d)
    return bytes(buf)


def _wdeff_fx(r66, r64, r68, r6a, x, y):
    buf = bytearray(0x100)
    struct.pack_into("<hhhh", buf, 0x66, r66, r64, r68, r6a)
    struct.pack_into("<hh", buf, 0x92, x, y)
    return bytes(buf)


FX = _wdeff_fx(0, 0, 0, 0, 100, 200)
# Grupo C (bit 0, t2 real eff=1): y-0xf, tipos por elem.
for el, typ in ((0, 7), (1, 0xd), (2, 0xf), (3, 0xc), (4, 0xe)):
    wdeff_check("c_el%d" % el, _wdeff_stats(10, 20, 30, 40), FX,
                wdeff_build_t1(1), T2_REAL, 1, el)
# Grupo B (bit 4 sintetico): setShake + y-0xf.
T2_B = wdeff_build_t2({1: 4})
for el, typ in ((0, 8), (1, 0xd), (2, 0x11), (3, 0xc), (4, 0x10), (5, 8),
                (-1, 8)):
    wdeff_check("b_el%d" % el, _wdeff_stats(10, 20, 30, 40), FX,
                wdeff_build_t1(1), T2_B, 1, el)
# Grupo A (bits 7 y 8 sinteticos): y exacto.
for bit in (7, 8):
    T2_A = wdeff_build_t2({1: bit})
    for el, typ in ((0, 9), (1, 0xd), (2, 0x13), (3, 0xc), (4, 0x12)):
        wdeff_check("a%d_el%d" % (bit, el), _wdeff_stats(10, 20, 30, 40),
                    FX, wdeff_build_t1(1), T2_A, 1, el)
# Sin bit (t2 real eff=0) y bit > 8: sin salida.
T2_N9 = wdeff_build_t2({1: 9})
wdeff_check("nobit", _wdeff_stats(10, 20, 30, 40), FX,
            wdeff_build_t1(0), T2_REAL, 1, 0)
wdeff_check("bit9", _wdeff_stats(10, 20, 30, 40), FX,
            wdeff_build_t1(1), T2_N9, 1, 0)
# eff < 0 en t1: sin salida.
wdeff_check("effneg", _wdeff_stats(10, 20, 30, 40), FX,
            wdeff_build_t1(-5), T2_REAL, 1, 0)
# Auto-deteccion de stat dominante (kind 0 y 1): a/b/c/d y resistencias.
for kind in (0, 1):
    wdeff_check("auto_a_k%d" % kind, _wdeff_stats(100, 50, 30, 10), FX,
                wdeff_build_t1(3), T2_REAL, kind, 0)
    wdeff_check("auto_b_k%d" % kind, _wdeff_stats(10, 500, 30, 40), FX,
                wdeff_build_t1(3), T2_REAL, kind, 0)
    wdeff_check("auto_c_k%d" % kind, _wdeff_stats(10, 20, 900, 40), FX,
                wdeff_build_t1(3), T2_REAL, kind, 0)
    wdeff_check("auto_d_k%d" % kind, _wdeff_stats(10, 20, 30, 4000), FX,
                wdeff_build_t1(3), T2_REAL, kind, 0)
    wdeff_check("auto0_k%d" % kind, _wdeff_stats(0, 50, 30, 40), FX,
                wdeff_build_t1(3), T2_REAL, kind, 0)
    FXR = _wdeff_fx(-100, 200, 0, 50, 100, 200)
    wdeff_check("auto_res_k%d" % kind, _wdeff_stats(300, 100, 100, 100),
                FXR, wdeff_build_t1(3), T2_REAL, kind, 0)
# Stats negativos con resistencia (division trunc hacia 0).
FXN = _wdeff_fx(-100, -100, -100, -100, -5, -7)
wdeff_check("negstats", _wdeff_stats(-100, -50, -30, -10), FXN,
            wdeff_build_t1(3), T2_REAL, 0, 0)
# x/y negativos y kind 0/1 con elem dado.
for kind in (0, 1):
    wdeff_check("xy_k%d" % kind, _wdeff_stats(10, 20, 30, 40), FXN,
                wdeff_build_t1(3), T2_REAL, kind, 2)
# param_1 == 0 (record nulo): sin salida.
wdeff_check("nullstats", None, FX, wdeff_build_t1(1), T2_REAL, 1, 0)

if FAILS:
    print("FALLOS: %s" % ", ".join(FAILS))
    sys.exit(1)
print("attack_test: todo verde")
