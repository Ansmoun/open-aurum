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

# ==== skhit: skillHitUnit @0x62818 (ELF 0x52818) ==========================
# Driver CLI: paperdoll <assets> skhit <skill> <base> [flags]. Pool crudo
# de 3 records 0x1e0 (u[0] = idx), globals del CombatEnv por flags hex.

SKH_EFF = 0x1A8   # combo_unit[eff] (s16), el mismo slot que u43


class SkhitSim:
    """Estado del modo skhit: 3 records + globals del CombatEnv."""

    def __init__(self, seed):
        self.rng = LCG(seed)
        self.lines = []
        self.units = [Unit(i) for i in range(3)]
        for i, u in enumerate(self.units):
            u.b[0] = i
        self.att = 1
        self.tgt = 2
        self.leader = 0
        self.herostat = 0
        self.missgate = 0
        self.spmode = 0
        self.kindbyte = 0
        self.pick = 0
        self.gate = 0
        self.mapid = 1
        self.maptype = None
        self.range2 = 0x3E04
        self.sets = []
        self.maxdmg = [0] * 64
        self.tbl9 = bytearray(0x400)
        self.combo = bytearray(0x200)
        self.skilluse = bytearray(0x62 * 0x1A)
        self.bidx = bytearray(8)
        self.mapdata = bytearray(0x400)
        self.st = bytearray(98 * 0x1A)
        self.ad = bytearray(0x3F * 0xE)
        self.pd = bytearray(0x23 * 5)
        self.my = bytearray(98)
        self.adl = bytearray(98)
        self.bt = bytearray(6 * 10)
        self.lv = bytearray(16)
        self.sl = bytearray(48)
        self.bn = bytearray(48)

    def dmg_print(self, t, px, py, val):
        self.lines.append("DMG %d %d %d %d" % (t, px, py, val))

    def set_status(self, u, st):
        if u.b[0x96] != st:
            u.w16(0xAC, 0)
        u.b[0x96] = st & 0xFF
        self.lines.append("STATUS %d %d" % (u.b[0], st))
        if st == 4:
            self.lines.append("DEAD %d" % u.b[0])

    def skill_effect(self, px, py, a, d, t):
        self.lines.append("FRAME %d" % t)
        self.lines.append("EFFECT %d %d %d %d %d %d" %
                          (px, py, a, s8(d), t, 0x10))

    def px_miss(self, u):
        return s16((u.u16(0x92) - 0xF) & 0xFFFF)


def skhit_check_buff(sim, u, skill):
    """checkActivatedSkillBuff @0x677ec: kind = s8 tbl[skill*0x1a+4];
    idx = matches previos del mismo kind; kind 1 -> u[idx*0xc+0x160],
    kind 2 -> u[idx*0xc+0xdc]."""
    kind = s8(sim.skilluse[skill * 0x1A + 4])
    if kind == 0:
        return 0
    matches = 0
    for i in range(0x62):
        if s16(struct.unpack_from("<H", sim.skilluse, i * 0x1A + 4)[0]) == kind:
            if i == skill:
                off = 0x160 if kind == 1 else 0xDC
                return u.b[matches * 0xC + off]
            matches += 1
    return u.b[-0xC + (0x160 if kind == 1 else 0xDC)]


def skhit_affected_idx(sim, skill):
    """getUnitAffectedBuffIndex @0x66a84: bidx[skill-0x37] (s8) si
    0x37..0x3d, si no -1."""
    if 0x37 <= skill <= 0x3D:
        return s8(sim.bidx[skill - 0x37])
    return -1


def skhit_buff_lvl(sim, kind, use_lvl):
    if not use_lvl:
        return 1
    return s8(sim.my[kind]) + s8(sim.adl[kind])


def skhit_detail(sim, idx, base):
    """getSkillDetailDataValue @0x6757c: tipo 0 -> active (base*v3+v2),
    tipo 1 -> passive (base*v3+v2), resto 0."""
    t = s8(sim.st[idx * 0x1A])
    if t == 0:
        for i in range(0x3F):
            if s16(struct.unpack_from("<H", sim.ad, i * 0xE)[0]) == idx:
                row = i * 0xE
                v3 = s16(struct.unpack_from("<h", sim.ad, row + 6)[0])
                v2 = s16(struct.unpack_from("<h", sim.ad, row + 8)[0])
                return base * v3 + v2
        return 0
    if t == 1:
        for i in range(0x23):
            if s8(sim.pd[i * 5]) == idx:
                return base * s8(sim.pd[i * 5 + 1]) + s8(sim.pd[i * 5 + 2])
        return 0
    return 0


def skhit_blade4(sim):
    """getBladeSkillValue(4) @0x684cc: v = getBladeDataValue(4, 2)
    (lvl<=0 -> -1; slot sum tipo 2 + 1), type = s16 bt[4*10+8];
    tipo 2/5 -> v*5."""
    lvl = s8(sim.lv[4])
    if lvl <= 0:
        v = -1
    else:
        acc = 0
        for k in range(3):
            if s8(sim.sl[4 * 3 + k]) == 2:
                acc = (acc + sim.bn[4 * 3 + k]) & 0xFF
        v = s8(acc) + 1
    t = s16(struct.unpack_from("<H", sim.bt, 4 * 10 + 8)[0])
    if (t & 0xFFFF) > 5:
        return 0
    if t == 2 or t == 5:
        return v * 5
    if t == 0:
        return v * 2 + 5
    if t == 1:
        return (v + 1) * 5
    return v * 10


def skhit_fluct(sim, n):
    """getfluctuantNumber @0x6bbd4: n==0 -> 0 sin RNG; si no 1+get(n),
    negado si decide(0x32)."""
    if n == 0:
        return 0
    r = sim.rng.rand_less(n) + 1
    if decide_run(sim.rng, 0x32):
        r = -r
    return r


def skhit_search_tgt(sim, u):
    """Hook SEARCHTGT del driver: pool de 3 records, listas ours/enemigos
    = [0,1,2]; searchAndSetEnemyTarget @0x57b80 modo 1."""
    a6 = u.s16(0xA6)
    lst = (0, 1, 2) if a6 == 0 or a6 == 1 else None
    best = 0xF4240
    bi = -1
    if lst:
        for i in lst:
            t = sim.units[i]
            if t.b[0x96] == 4:
                continue
            d2 = close_between(u, t)
            if d2 < best:
                best = d2
                bi = i
    if best > sim.range2 or bi < 0:
        return 0
    u.w16(0xA0, 1)
    u.w16(0xA2, sim.units[bi].b[0])
    u.w16(0xB4, 0)
    if a6 == 1:
        return 0 if enemy_type(u) == 4 else 1
    return 1


def skhit_mirror(sim, skill, base):
    """Espejo independiente de skillHitUnit @0x62818 (docs/contract_combat.md
    12.11). Deja en sim.lines la salida esperada y muta los records."""
    L = sim.lines
    rng = sim.rng
    u1 = sim.units[sim.att]
    u2 = sim.units[sim.tgt]

    if u1.s16(2) < 0 or u2.s16(2) < 0:
        return
    if u2.s16(0xA6) == 2 or s8(u2.b[0x96]) == 4:
        return

    hero = 1 if u1.b[0] == sim.leader else 0
    nonhero = 1 - hero

    if nonhero:
        local_28 = 1 if u1.s16(0xA6) == 0 else 0
        if sim.missgate > 0:
            sim.dmg_print(7, sim.px_miss(u2), u2.s16(0x94), -1)
            return
        rate = 0
        eff = s16(struct.unpack_from("<H", sim.combo, SKH_EFF)[0])
        if eff >= 0 and sim.tbl9[eff * 9] == 9:
            rate = trunc_div(u2.s16(0x80), 2)
    else:
        local_28 = 0
        rate = 0
    if decide_run(rng, rate):
        sim.dmg_print(7, sim.px_miss(u2), u2.s16(0x94), -1)
        return

    local_2c = (local_28 | hero) & 0xFF

    if local_2c != 0 and enemy_type(u2) != 3:
        diff = u2.s16(0x90) - u1.s16(0x90)
        acc = u1.s16(0x78)
        if diff >= 1:
            acc = (acc - 10) if diff < 4 else ((acc - 0x1E) if diff < 7
                else ((acc - 0x32) if diff < 0xB else acc - 0x5A))
        if acc > 0x5F:
            acc = 0x5F
        elif acc < 5:
            acc = 5
        if decide_run(rng, acc):
            # canBossDamage @0x57734: boss_damage_status NULL -> 1
            pass
        else:
            sim.dmg_print(2, sim.px_miss(u2), u2.s16(0x94), -1)
            return

    local_40 = u1.s32(0x34)
    local_38 = u2.s16(0x70)
    iVar13 = u1.s32(0x38)

    for kind in (0x2F, 0x31, 0x35):
        if not skhit_check_buff(sim, u1, kind):
            continue
        lvl = skhit_buff_lvl(sim, kind, hero)
        v = skhit_detail(sim, kind, lvl)
        iVar13 = s32(iVar13 + trunc_div(iVar13 * v, 100))
        local_40 = s32(local_40 + trunc_div(local_40 * v, 100))

    idx = skhit_affected_idx(sim, 0x37)
    if u1.b[idx * 0xC + 0x1A8] != 0:
        lvl = skhit_buff_lvl(sim, 0x37, nonhero)
        v = skhit_detail(sim, 0x37, lvl)
        iVar13 = s32(iVar13 + trunc_div(iVar13 * v, -100))
        local_40 = s32(local_40 + trunc_div(local_40 * v, -100))

    if hero:
        lvl = skhit_buff_lvl(sim, 0x51, 1)
        if lvl > 0 and u1.s32(0x1C) < trunc_div(u1.s32(0x20) * 40, 100):
            v = skhit_detail(sim, 0x51, lvl)
            iVar13 = s32(iVar13 + trunc_div(iVar13 * v, 100))
            local_40 = s32(local_40 + trunc_div(local_40 * v, 100))

    for kind in (0x30, 0x32):
        if not skhit_check_buff(sim, u2, kind):
            continue
        lvl = skhit_buff_lvl(sim, kind, nonhero)
        v = skhit_detail(sim, kind, lvl)
        local_38 = s32(local_38 + trunc_div(local_38 * v, 100))

    idx = skhit_affected_idx(sim, 0x38)
    if u2.b[idx * 0xC + 0x1A8] != 0:
        lvl = skhit_buff_lvl(sim, 0x38, hero)
        v = skhit_detail(sim, 0x38, lvl)
        local_38 = s32(local_38 + trunc_div(local_38 * v, -100))

    idx = skhit_affected_idx(sim, 0x3C)
    if u2.b[idx * 0xC + 0x1A8] != 0:
        bs = skhit_blade4(sim)
        if bs > 0:
            local_38 = s32(local_38 + trunc_div(local_38 * bs, -100))

    if nonhero:
        lvl = 1
        skip52 = False
        if u2.b[0] == sim.leader:
            lvl = skhit_buff_lvl(sim, 0x52, 1)
            if lvl <= 0:
                skip52 = True
        if not skip52 and u2.s32(0x1C) <= trunc_div(u2.s32(0x20) * 40, 100):
            v = skhit_detail(sim, 0x52, lvl)
            local_38 = s32(local_38 + trunc_div(local_38 * v, 100))

    if skhit_check_buff(sim, u1, 0x2D):
        lvl = skhit_buff_lvl(sim, 0x2D, hero)
        v = skhit_detail(sim, 0x2D, lvl)
        if decide_run(rng, v):
            local_3c = iVar13
        else:
            local_3c = s32(iVar13 + local_40) >> 1
    else:
        local_3c = s32(iVar13 + local_40) >> 1

    v = skhit_detail(sim, skill, base)
    local_40 = s32(trunc_div(local_3c * v, 100))

    if hero:
        r4 = sim.herostat
        lvl = skhit_buff_lvl(sim, 0x53, 1)
        if lvl > 0 and u1.s32(0x1C) < trunc_div(u1.s32(0x20) * 40, 100):
            v = skhit_detail(sim, 0x53, lvl)
            r4 = s32(r4 + trunc_div(r4 * v, 100))
        local_40 = s32(local_40 + trunc_div(local_40 * r4, 500))

    dmg = 1
    if u2.b[0x6C] == 0:
        dmg = s32(local_40 + skhit_fluct(sim, trunc_div(local_40, 20))
                  - local_38)
        if dmg <= 0:
            dmg = 1

    if sim.spmode == 0:
        e1, e2, e3, e4 = (u1.s32(0x48), u1.s32(0x44), u1.s32(0x4C),
                          u1.s32(0x50))
    else:
        e1, e2, e3, e4 = (u1.s32(0x58), u1.s32(0x54), u1.s32(0x5C),
                          u1.s32(0x60))
    sp10 = s32(dmg + element_damage(e1, e2, e3, e4, u2.s16(0x66),
                                    u2.s16(0x64), u2.s16(0x68),
                                    u2.s16(0x6A)))

    if skhit_check_buff(sim, u2, 0x34):
        lvl = skhit_buff_lvl(sim, 0x34, nonhero)
        v = skhit_detail(sim, 0x34, lvl)
        if decide_run(rng, v):
            u1.w32(0x1C, s32(u1.s32(0x1C) - sp10))
            sim.dmg_print(1 if hero else 0, u1.s16(0x92), u1.s16(0x94),
                          sp10)
            if u1.s32(0x1C) <= 0 and s8(u1.b[0x96]) != 4:
                if hero:
                    if sim.mapid != 1:
                        L.append("GAMESTATUS 5")
                elif u1.b[0x12] != 6:
                    L.append("REWARD %d" % u1.b[0])
                    L.append("EVENT 2 11 7 %d" % u1.s16(2))
                sim.set_status(u1, 4)
            sim.skill_effect(u2.s16(0x92), u2.s16(0x94), 1, s8(u2.b[0x97]),
                             0xB0)
            return

    barrier = 0
    if skhit_check_buff(sim, u2, 0x36) and u2.s32(0x24) > 0:
        lvl = skhit_buff_lvl(sim, 0x36, nonhero)
        v = skhit_detail(sim, 0x36, lvl)
        barrier = 1 if decide_run(rng, v) else 0
        if barrier:
            if u2.s32(0x24) > sp10:
                u2.w32(0x24, s32(u2.s32(0x24) - sp10))
            else:
                u2.w32(0x24, 0)
                barrier = 0
            sim.skill_effect(u2.s16(0x92), u2.s16(0x94), 1, s8(u2.b[0x97]),
                             0xB2)

    if not barrier:
        u2.w32(0x1C, s32(u2.s32(0x1C) - sp10))
        if hero:
            k = s8(sim.kindbyte)
            if sim.maxdmg[k * 4] < sp10:
                sim.maxdmg[k * 4] = sp10
    print_type = 0 if hero else (0 if local_28 else 1)
    sim.dmg_print(print_type, u2.s16(0x92), u2.s16(0x94), sp10)

    if u2.s32(0x1C) <= 0:
        u1.w16(0xA0, 0)
        if local_2c == 0:
            if u2.b[0] == sim.leader and sim.mapid != 1:
                L.append("GAMESTATUS 5")
            sim.set_status(u2, 4)
            return
        if s8(u2.b[0x96]) != 4:
            if u2.b[0x12] != 6:
                L.append("REWARD %d" % u2.b[0])
                L.append("EVENT 2 11 7 %d" % u2.s16(2))
            sim.set_status(u2, 4)
    else:
        u2.w16(0xB8, 6)
        u2.w16(0xBE, s8(u1.b[0x11]) & 0xFFFF)
        if local_2c == 0:
            if s8(u2.b[0x96]) == 0xB:
                return
            sim.set_status(u2, 5)
            return
        if u2.b[0x12] != 6:
            if enemy_type(u2) == 0:
                sim.set_status(u2, 5)
            if (s16(struct.unpack_from("<h", sim.mapdata,
                                       sim.mapid * 0x24)[0]) == 6 and
                    enemy_type(u2) == 4):
                ret = skhit_search_tgt(sim, u2)
                L.append("SEARCHTGT %d" % ret)
                if ret:
                    sim.set_status(u2, 3)
        sfx = s16(struct.unpack_from("<H", sim.skilluse,
                                     skill * 0x1A + 0xA)[0])
        if sfx >= 0:
            L.append("SFX %d" % sfx)

    if not hero:
        return
    skip = False
    if s8(sim.pick & 0xFF) < 0:
        if s8(u2.b[0x96]) == 4:
            skip = True
    else:
        ru = sim.units[sim.pick & 0xFF]
        if ru.b[0x96] != 4 and enemy_type(ru) == 1:
            skip = True
    if not skip:
        sim.pick = u2.b[0]
    if (sim.pick & 0xFF) < 0x80:
        sim.gate = 0x14


def skhit_apply_sets(sim):
    for tok in sim.sets:
        parts = tok.split(":")
        idx = int(parts[0], 0)
        off = int(parts[1], 0)
        val = int(parts[2], 0)
        wide = int(parts[3], 0) if len(parts) > 3 else 1
        u = sim.units[idx]
        if wide == 2:
            u.w16(off, val)
        else:
            u.b[off] = val & 0xFF


def skhit_case(tag, skill, base, sim):
    skhit_apply_sets(sim)
    if sim.maptype is not None:
        struct.pack_into("<h", sim.mapdata, sim.mapid * 0x24, sim.maptype)
    flags = ["a=%d" % sim.att, "t=%d" % sim.tgt,
             "seed=%d" % sim.rng.s, "leader=%d" % sim.leader,
             "spmode=%d" % sim.spmode, "mapid=%d" % sim.mapid]
    if sim.herostat:
        flags.append("herostat=%d" % sim.herostat)
    if sim.missgate:
        flags.append("missgate=%d" % sim.missgate)
    if sim.kindbyte:
        flags.append("kindbyte=%d" % sim.kindbyte)
    if sim.pick:
        flags.append("pick=%d" % sim.pick)
    if sim.range2 != 0x3E04:
        flags.append("range2=%d" % sim.range2)
    if sim.maptype is not None:
        flags.append("mtype=%d" % sim.maptype)
    if sim.sets:
        flags.append("set=" + ",".join(sim.sets))
    for name, buf in (("t9", sim.tbl9), ("combo", sim.combo),
                      ("skilluse", sim.skilluse), ("bidx", sim.bidx),
                      ("my", sim.my), ("adl", sim.adl), ("st", sim.st),
                      ("ad", sim.ad), ("pd", sim.pd), ("bt", sim.bt),
                      ("lv", sim.lv), ("sl", sim.sl), ("bn", sim.bn)):
        if any(buf):
            flags.append("%s=%s" % (name, bytes(buf).hex()))
    p = subprocess.run([BIN, ASSETS, "skhit", str(skill), str(base)] + flags,
                       capture_output=True, text=True)
    skhit_mirror(sim, skill, base)
    want = list(sim.lines)
    for i in range(3):
        u = sim.units[i]
        want.append("U %d %d %d %d %d %d %d" %
                    (i, u.s32(0x1C), u.s32(0x20), u.b[0x96], u.u16(0xA0),
                     u.u16(0xB8), u.s16(0xBE)))
    want.append("BARR %d" % sim.units[sim.tgt].s32(0x24))
    want.append("PICK %d %d" % (sim.pick, sim.gate))
    want.append("MAXDMG %d %d %d %d" % (sim.maxdmg[0], sim.maxdmg[4],
                                        sim.maxdmg[8], sim.maxdmg[12]))
    if p.stdout.splitlines() != want or p.returncode != 0:
        FAILS.append("skhit_%s" % tag)
        print("FALLA skhit %s (rc=%d)" % (tag, p.returncode))
        got = p.stdout.splitlines()
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            if g != w:
                print("  linea %d: got %r want %r" % (i, g, w))
    else:
        print("OK skhit_%s" % tag)


def skhit_std(seed=7, att=1, tgt=2, a6a=0, a6t=1, hp=1000, mx=1000,
              atk=200, mgc=300, acc=60, dfn=50, ax=100, tx=120,
              ay=100, ty=100, kind=None, u11=3, dirv=3):
    sim = SkhitSim(seed)
    sim.att = att
    sim.tgt = tgt
    s = sim.sets
    s += ["%d:0x34:%d:2" % (att, atk & 0xFFFF),
          "%d:0x36:%d:2" % (att, (atk >> 16) & 0xFFFF),
          "%d:0x38:%d:2" % (att, mgc & 0xFFFF),
          "%d:0x3a:%d:2" % (att, (mgc >> 16) & 0xFFFF),
          "%d:0x78:%d:2" % (att, acc & 0xFFFF),
          "%d:0x92:%d:2" % (att, ax & 0xFFFF),
          "%d:0x94:%d:2" % (att, ay & 0xFFFF),
          "%d:0x11:%d" % (att, u11),
          "%d:0x97:%d" % (att, dirv),
          "%d:0xa6:%d:2" % (att, a6a & 0xFFFF),
          "%d:0x70:%d:2" % (tgt, dfn & 0xFFFF),
          "%d:0x1c:%d:2" % (tgt, hp & 0xFFFF),
          "%d:0x1e:%d:2" % (tgt, (hp >> 16) & 0xFFFF),
          "%d:0x20:%d:2" % (tgt, mx & 0xFFFF),
          "%d:0x22:%d:2" % (tgt, (mx >> 16) & 0xFFFF),
          "%d:0x92:%d:2" % (tgt, tx & 0xFFFF),
          "%d:0x94:%d:2" % (tgt, ty & 0xFFFF),
          "%d:0xa6:%d:2" % (tgt, a6t & 0xFFFF)]
    if kind is not None:
        s.append("%d:0x12:%d" % (tgt, kind))
    return sim


def skhit_set_adrow(sim, idx, v3, v2, row=0):
    off = row * 0xE
    struct.pack_into("<h", sim.ad, off, idx)
    struct.pack_into("<h", sim.ad, off + 6, v3)
    struct.pack_into("<h", sim.ad, off + 8, v2)


def skhit_set_kind(sim, skill, kind, slot):
    """skilluse[skill*0x1a+4] = kind y enciende el byte de buff del
    record slot (u[0x160] kind 1 / u[0xdc] kind 2) segun matches."""
    sim.skilluse[skill * 0x1A + 4] = kind
    matches = 0
    for i in range(0x62):
        if i == skill:
            break
        if s16(struct.unpack_from("<H", sim.skilluse, i * 0x1A + 4)[0]) == kind:
            matches += 1
    off = 0x160 if kind == 1 else 0xDC
    sim.sets.append("%d:0x%x:%d" % (sim.att if kind == 1 else sim.tgt,
                                    matches * 0xC + off, 1))


# --- gates (4): sin salida ---------------------------------------------
sim = skhit_std(); sim.sets.append("1:2:65535:2")
skhit_case("gate_att_chridx", 5, 0, sim)
sim = skhit_std(); sim.sets.append("2:2:65535:2")
skhit_case("gate_tgt_chridx", 5, 0, sim)
sim = skhit_std(); sim.sets.append("2:0xa6:2:2")
skhit_case("gate_tgt_npc", 5, 0, sim)
sim = skhit_std(); sim.sets.append("2:0x96:4")
skhit_case("gate_tgt_dead", 5, 0, sim)

# --- miss-gate global y esquiva ----------------------------------------
sim = skhit_std(); sim.missgate = 5
skhit_case("missgate", 5, 0, sim)
sim = skhit_std(a6a=1)
sim.combo[0] = 9   # eff 0 -> tbl9[0] = 9
skhit_case("dodge_none", 5, 0, sim)
sim = skhit_std(a6a=1)
sim.combo[0] = 9
sim.sets.append("2:0x80:202:2")   # rate = 101 >= 0x65 -> esquiva fija
skhit_case("dodge_always", 5, 0, sim)
sim = skhit_std(a6a=1)
struct.pack_into("<H", sim.combo, SKH_EFF, 0xFFFF)  # eff < 0 -> sin rate
sim.sets.append("2:0x80:202:2")
skhit_case("dodge_effneg", 5, 0, sim)
sim = skhit_std(a6a=1)
sim.combo[0] = 9
sim.sets.append("2:0x80:9:2")     # rate = 4 (trunc de 9/2), trunca hacia 0
skhit_case("dodge_trunc", 5, 0, sim)

# --- heroe consume RNG con rate 0; punteria ----------------------------
sim = skhit_std(att=0)
skhit_case("hero_punteria", 5, 0, sim)
sim = skhit_std()
sim.leader = 5
skhit_case("punteria_ladder", 5, 0, sim)
sim = skhit_std()
sim.leader = 5
sim.sets.append("2:0x92:300:2")   # diff 200 >= 0xb -> acc 60-0x5a = 6
skhit_case("punteria_far", 5, 0, sim)
sim = skhit_std(att=0)
sim.sets.append("0:0x78:0:2")     # acc clamp bajo -> 5
skhit_case("punteria_clamp", 5, 0, sim)

# --- dano base, invulnerable, clamp 1, elementos -----------------------
sim = skhit_std(kind=9)             # et 3 -> sin punteria
skhit_set_adrow(sim, 5, 100, 0)     # detalle skill 5: v = base*100
skhit_case("dmg_basic", 5, 10, sim)
sim = skhit_std(kind=9)
skhit_set_adrow(sim, 5, 100, 0)
sim.sets.append("2:0x6c:1")        # invulnerable -> dano 1
skhit_case("dmg_invuln", 5, 10, sim)
sim = skhit_std(kind=9)
skhit_set_adrow(sim, 5, 100, 0)
sim.sets.append("2:0x70:10000:2")  # defensa enorme -> clamp a 1
skhit_case("dmg_clamp1", 5, 10, sim)
sim = skhit_std(kind=9)
skhit_set_adrow(sim, 5, 100, 0)
sim.sets += ["1:0x48:100:2", "2:0x66:100:2"]
skhit_case("elem_pos", 5, 10, sim)
sim = skhit_std(kind=9)
skhit_set_adrow(sim, 5, 100, 0)
sim.sets += ["1:0x48:100:2", "2:0x66:65436:2"]  # -100 -> +33
skhit_case("elem_neg", 5, 10, sim)
sim = skhit_std(kind=9)
sim.spmode = 1
skhit_set_adrow(sim, 5, 100, 0)
sim.sets += ["1:0x58:80:2", "1:0x54:40:2", "2:0x66:100:2", "2:0x64:200:2"]
skhit_case("elem_spmode1", 5, 10, sim)
sim = skhit_std(kind=9)
sim.sets += ["1:0x34:65486:2", "1:0x36:65535:2",   # atk -50
             "1:0x38:65486:2", "1:0x3a:65535:2"]  # mag -50
skhit_set_adrow(sim, 5, 100, 0)
sim.sets.append("2:0x70:90:2")
skhit_case("dmg_neg_fluct", 5, 10, sim)

# --- buffs de ataque 0x2f/0x31/0x35 (heroe) ----------------------------
sim = skhit_std(att=0)
skhit_set_kind(sim, 0x2F, 1, 0)
sim.my[0x2F] = 2
skhit_set_adrow(sim, 0x2F, 50, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
sim.kindbyte = 1
skhit_case("buff_2f", 5, 10, sim)
sim = skhit_std(att=0)
skhit_set_kind(sim, 0x31, 1, 0)
skhit_set_kind(sim, 0x35, 1, 0)
sim.my[0x31] = 1
sim.my[0x35] = 3
skhit_set_adrow(sim, 0x31, 20, 0)
skhit_set_adrow(sim, 0x35, 10, 0, row=1)
skhit_set_adrow(sim, 5, 100, 0, row=2)
skhit_case("buff_31_35", 5, 10, sim)

# --- 0x37 (byte idx, no-heroe, divisor -100) ---------------------------
sim = skhit_std()
sim.bidx[0] = 1
sim.sets.append("1:0x1b4:1")
sim.my[0x37] = 1
sim.st[0x37 * 0x1A] = 1
sim.pd[0] = 0x37
sim.pd[1] = 0xCE                   # -50
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("buff_37", 5, 10, sim)

# --- 0x51 (heroe, hp<40%) y 0x30/0x32 (defensa objetivo) ----------------
sim = skhit_std(att=0)
sim.sets.append("0:0x1c:300:2")
sim.my[0x51] = 1
skhit_set_adrow(sim, 0x51, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("buff_51", 5, 10, sim)
sim = skhit_std(att=0)
sim.sets.append("0:0x1c:500:2")   # hp >= 40% -> sin buff
sim.my[0x51] = 1
skhit_set_adrow(sim, 0x51, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("buff_51_gate", 5, 10, sim)
sim = skhit_std(att=0)
skhit_set_kind(sim, 0x30, 2, 0)
skhit_set_kind(sim, 0x32, 2, 0)
skhit_set_adrow(sim, 0x30, 20, 0)
skhit_set_adrow(sim, 0x32, 50, 0, row=1)
skhit_set_adrow(sim, 5, 100, 0, row=2)
skhit_case("buff_30_32", 5, 10, sim)

# --- 0x38 (byte u2, heroe, -100) y 0x3c (blade skill 4) ----------------
sim = skhit_std(att=0)
sim.bidx[1] = 2
sim.sets.append("2:0x1c0:1")
sim.st[0x38 * 0x1A] = 1
sim.pd[5] = 0x38
sim.pd[6] = 50
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("buff_38", 5, 10, sim)
sim = skhit_std(att=0)
sim.bidx[5] = 3
sim.sets.append("2:0x1cc:1")
sim.lv[4] = 1
sim.bt[4 * 10 + 8] = 2             # tipo 2 -> v*5 = 5
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("buff_3c", 5, 10, sim)

# --- 0x52 (atacante no-heroe, objetivo heroe) ---------------------------
sim = skhit_std()
sim.leader = 2                     # el objetivo (record 2) es heroe
sim.my[0x52] = 2
sim.sets.append("2:0x1c:350:2")
skhit_set_adrow(sim, 0x52, 50, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("buff_52", 5, 10, sim)
sim = skhit_std()
sim.leader = 2
sim.sets.append("2:0x1c:350:2")   # lvl 0 -> skip
skhit_set_adrow(sim, 0x52, 50, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("buff_52_skip", 5, 10, sim)

# --- 0x2d (decide -> puro o media >>1) ----------------------------------
sim = skhit_std(kind=9)
skhit_set_kind(sim, 0x2D, 1, 0)
sim.my[0x2D] = 1
skhit_set_adrow(sim, 0x2D, 100, 0)   # decide(100) fija -> puro
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("buff_2d_puro", 5, 10, sim)
sim = skhit_std(kind=9)
skhit_set_kind(sim, 0x2D, 1, 0)
sim.my[0x2D] = 0                     # lvl 0 -> v 0 -> decide(0) falsa
skhit_set_adrow(sim, 0x2D, 100, 5)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("buff_2d_media", 5, 10, sim)

# --- 0x53 (heroe, skill_party_stat / 500) -------------------------------
sim = skhit_std(att=0)
sim.herostat = 500
sim.sets.append("0:0x1c:300:2")
sim.my[0x53] = 1
skhit_set_adrow(sim, 0x53, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("buff_53", 5, 10, sim)
sim = skhit_std(att=0)
sim.herostat = 500
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("buff_53_sinstats", 5, 10, sim)

# --- 0x34 ABSORBE --------------------------------------------------------
sim = skhit_std(kind=9)
skhit_set_kind(sim, 0x34, 2, 0)
sim.my[0x34] = 1
skhit_set_adrow(sim, 0x34, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("absorb", 5, 10, sim)
sim = skhit_std(att=0, kind=9)
sim.sets.append("0:0x1c:5:2")
skhit_set_kind(sim, 0x34, 2, 0)
sim.my[0x34] = 1
skhit_set_adrow(sim, 0x34, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("absorb_death_hero", 5, 10, sim)
sim = skhit_std(att=0, kind=9)
sim.mapid = 2
sim.sets.append("0:0x1c:5:2")
skhit_set_kind(sim, 0x34, 2, 0)
sim.my[0x34] = 1
skhit_set_adrow(sim, 0x34, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("absorb_death_mapid", 5, 10, sim)
sim = skhit_std(a6a=1, kind=9)
sim.sets.append("1:0x1c:5:2")
skhit_set_kind(sim, 0x34, 2, 0)
sim.my[0x34] = 1
skhit_set_adrow(sim, 0x34, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("absorb_death_enemy", 5, 10, sim)

# --- 0x36 BARRERA ---------------------------------------------------------
sim = skhit_std(kind=9)
sim.sets += ["2:0x24:34464:2", "2:0x26:1:2"]   # 100000
skhit_set_kind(sim, 0x36, 2, 0)
sim.my[0x36] = 1
skhit_set_adrow(sim, 0x36, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("barrier_partial", 5, 10, sim)
sim = skhit_std(kind=9)
sim.sets.append("2:0x24:5:2")     # barrera < dano -> se rompe
skhit_set_kind(sim, 0x36, 2, 0)
sim.my[0x36] = 1
skhit_set_adrow(sim, 0x36, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("barrier_break", 5, 10, sim)
sim = skhit_std(kind=9)
sim.sets.append("2:0x24:5:2")
skhit_set_kind(sim, 0x36, 2, 0)
sim.my[0x36] = 0                   # lvl 0 -> v 0 -> decide(0) falsa
skhit_set_adrow(sim, 0x36, 100, 0)
skhit_set_adrow(sim, 5, 100, 0, row=1)
skhit_case("barrier_decide0", 5, 10, sim)

# --- muerte / survive / flinch / mapa tipo 6 / SFX -----------------------
sim = skhit_std()
sim.sets.append("2:2:77:2")
sim.sets.append("2:0x1c:3:2")
skhit_case("kill", 5, 10, sim)
sim = skhit_std(att=0, a6t=1)
sim.leader = 2
sim.mapid = 2
sim.sets.append("2:0x1c:3:2")
skhit_case("kill_hero_tgt", 5, 10, sim)
sim = skhit_std()
sim.sets.append("2:0x1c:3:2")
sim.sets.append("2:0x12:6")       # boss: sin REWARD/EVENT
skhit_case("kill_boss", 5, 10, sim)
sim = skhit_std()
sim.sets.append("2:0x1c:900:2")   # sobrevive -> flinch
skhit_case("flinch", 5, 10, sim)
sim = skhit_std(a6a=1)
sim.sets.append("2:0x96:11")      # status 0xb -> return sin status 5
sim.sets.append("2:0x1c:900:2")
skhit_case("survive_statusB", 5, 10, sim)
sim = skhit_std(a6a=1)
sim.sets.append("2:0x1c:900:2")
skhit_case("survive_enemy_att", 5, 10, sim)
sim = skhit_std()
sim.maptype = 6
sim.sets.append("2:0x12:7")       # et 4 + mapa tipo 6 -> search
sim.sets.append("2:0x1c:900:2")
skhit_case("map6_et4_a6_1", 5, 10, sim)
sim = skhit_std(a6t=0)
sim.maptype = 6
sim.sets.append("2:0x12:7")
sim.sets.append("2:0x1c:900:2")
skhit_case("map6_et4_a6_0", 5, 10, sim)
sim = skhit_std()
sim.skilluse[5 * 0x1A + 0xA] = 0x23
sim.skilluse[5 * 0x1A + 0xB] = 0x01   # sfx 0x123 = 291
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("sfx", 5, 10, sim)
sim = skhit_std()
sim.skilluse[5 * 0x1A + 0xA] = 0xFF
sim.skilluse[5 * 0x1A + 0xB] = 0xFF   # sfx -1 -> silencio
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("sfx_neg", 5, 10, sim)

# --- tail del heroe (pick byte + gate 0x14) ------------------------------
sim = skhit_std(att=0)
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("tail_write", 5, 10, sim)
sim = skhit_std(att=0)
sim.pick = 2
sim.sets.append("2:0x12:3")       # roster unit 2 vivo y et 1 -> skip
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("tail_skip", 5, 10, sim)
sim = skhit_std(att=0)
sim.pick = 255                    # (s8)-1 y objetivo muerto -> skip
sim.sets.append("2:0x1c:3:2")
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("tail_neg_dead", 5, 10, sim)
sim = skhit_std(att=0)
sim.kindbyte = 2                  # maxdmg[(s8)2*4] = maxdmg[8]
skhit_set_adrow(sim, 5, 100, 0)
skhit_case("maxdmg", 5, 10, sim)

# ==== usk: useSkill @0x67674 (ELF 0x57674, u45) ============================
# Driver CLI: paperdoll <assets> useskill <skill> [flags]. Sin RNG.


class UskSim:
    def __init__(self):
        self.u = Unit(0)
        self.u.b[0] = 0
        self.skilluse = bytearray(0x62 * 0x1A)
        self.my = bytearray(98)
        self.adl = bytearray(98)
        self.st = bytearray(98 * 0x1A)
        self.ad = bytearray(0x3F * 0xE)
        self.leader = 0
        self.pick = 0
        self.gatea = 0
        self.gateb = 0
        self.sets = []

    def set(self, off, val, wide=1):
        self.sets.append("0:0x%x:%d%s" % (off, val,
                                          ":2" if wide == 2 else ""))


def usk_require_mp(sim, sid, lvl):
    """getActiveSkillRequireMp @0x675f0 (via BladeEnv del driver)."""
    ty = s8(sim.st[sid * 0x1A])
    if ty == 1:
        return 0
    idx = -1
    for i in range(0x3F):
        if s16(struct.unpack_from("<H", sim.ad, i * 0xE)[0]) == sid:
            idx = i
            break
    if idx < 0:
        return 0
    row = idx * 0xE
    mp = s16(struct.unpack_from("<h", sim.ad, row + 2)[0]) * lvl + \
        s16(struct.unpack_from("<h", sim.ad, row + 4)[0])
    if s8(sim.my[0x4C]) > 0:
        lvl4c = s8(sim.my[0x4C]) + s8(sim.adl[0x4C])
        i = -1
        for k in range(0x3F):
            if s16(struct.unpack_from("<H", sim.ad, k * 0xE)[0]) == 0x4C:
                i = k
                break
        if i >= 0:
            r = i * 0xE
            v3 = s16(struct.unpack_from("<h", sim.ad, r + 6)[0])
            v2 = s16(struct.unpack_from("<h", sim.ad, r + 8)[0])
            v = lvl4c * v3 + v2
        else:
            v = 0
        mp += trunc_div(mp * v, -100)
    return mp


def usk_mirror(sim, skill):
    """Espejo independiente de useSkill @0x67674."""
    L = []
    u = sim.u
    if s8(u.b[0x96]) == 0xB:
        return L, 0
    if s16(struct.unpack_from("<H", sim.skilluse,
                              skill * 0x1A + 4)[0]) == 1:
        return L, 0
    hero = u.b[0] == sim.leader
    if hero:
        lvl = s8(sim.my[skill]) + s8(sim.adl[skill])
        mp = usk_require_mp(sim, skill, lvl)
        if mp > u.s32(0x24):
            return L, 0
        rest = u.s32(0x24) - mp
        u.w32(0x24, rest if rest >= 0 else 0)
    u.b[0x98] = skill & 0xFF
    sim.pick = u.b[0]
    if not hero:
        return L, 0
    if s8(sim.gatea) != 8:
        sim.gatea = 8
        sim.gateb = 8
    if u.b[0x96] != 0xB:
        u.w16(0xAC, 0)
    u.b[0x96] = 0xB
    L.append("STATUS %d 11" % u.b[0])
    L.append("SKILLEFFECT %d" % (skill & 0xFF))
    return L, 1


def usk_case(tag, skill, sim):
    for tok in sim.sets:
        parts = tok.split(":")
        off = int(parts[1], 0)
        val = int(parts[2], 0)
        wide = int(parts[3], 0) if len(parts) > 3 else 1
        if wide == 2:
            sim.u.w16(off, val)
        else:
            sim.u.b[off] = val & 0xFF
    flags = ["leader=%d" % sim.leader]
    if sim.pick:
        flags.append("pick=%d" % sim.pick)
    if sim.gatea:
        flags.append("gatea=%d" % sim.gatea)
    if sim.gateb:
        flags.append("gateb=%d" % sim.gateb)
    if sim.sets:
        flags.append("set=" + ",".join(sim.sets))
    for name, buf in (("skilluse", sim.skilluse), ("my", sim.my),
                      ("adl", sim.adl), ("st", sim.st), ("ad", sim.ad)):
        if any(buf):
            flags.append("%s=%s" % (name, bytes(buf).hex()))
    p = subprocess.run([BIN, ASSETS, "useskill", str(skill)] + flags,
                       capture_output=True, text=True)
    lines, ret = usk_mirror(sim, skill)
    u = sim.u
    want = list(lines)
    want.append("RC %d" % ret)
    want.append("MP %d" % u.s32(0x24))
    want.append("U98 %d" % u.b[0x98])
    want.append("PICK %d" % sim.pick)
    want.append("GATES %d %d" % (sim.gatea, sim.gateb))
    if p.stdout.splitlines() != want or p.returncode != 0:
        FAILS.append("usk_%s" % tag)
        print("FALLA usk %s (rc=%d)" % (tag, p.returncode))
        got = p.stdout.splitlines()
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            if g != w:
                print("  linea %d: got %r want %r" % (i, g, w))
    else:
        print("OK usk_%s" % tag)


def usk_adrow(sim, idx, cost, flat, v3=None, v2=None, row=0):
    off = row * 0xE
    struct.pack_into("<h", sim.ad, off, idx)
    struct.pack_into("<h", sim.ad, off + 2, cost)
    struct.pack_into("<h", sim.ad, off + 4, flat)
    if v3 is not None:
        struct.pack_into("<h", sim.ad, off + 6, v3)
        struct.pack_into("<h", sim.ad, off + 8, v2 or 0)


# --- gates ---------------------------------------------------------------
sim = UskSim(); sim.set(0x96, 11)
usk_case("gate_casting", 5, sim)
sim = UskSim(); sim.skilluse[5 * 0x1A + 4] = 1
usk_case("gate_kind1", 5, sim)

# --- MP del heroe --------------------------------------------------------
sim = UskSim(); sim.set(0x24, 10, 2)
usk_adrow(sim, 5, 50, 20)
usk_case("mp_insuf", 5, sim)
sim = UskSim(); sim.set(0x24, 200, 2)
usk_adrow(sim, 5, 50, 20)
usk_case("mp_ok", 5, sim)
sim = UskSim(); sim.set(0x24, 20, 2)
usk_adrow(sim, 5, 50, 20)
usk_case("mp_exacto", 5, sim)
sim = UskSim(); sim.set(0x24, 200, 2)
usk_adrow(sim, 5, 50, 20)
sim.my[5] = 2
usk_case("mp_lvl2", 5, sim)
sim = UskSim(); sim.set(0x24, 200, 2)
usk_adrow(sim, 5, 50, 20)
usk_adrow(sim, 0x4C, 0, 0, v3=50, v2=0, row=1)
sim.my[0x4C] = 1
usk_case("mp_desc_4c", 5, sim)

# --- no-heroe y pick/gates ------------------------------------------------
sim = UskSim(); sim.leader = 5
sim.set(0x24, 200, 2)
usk_adrow(sim, 5, 50, 20)
usk_case("nonhero", 5, sim)
sim = UskSim(); sim.set(0x24, 200, 2)
usk_adrow(sim, 5, 50, 20)
sim.gatea = 2
sim.gateb = 3
usk_case("gates_set", 5, sim)
sim = UskSim(); sim.set(0x24, 200, 2)
usk_adrow(sim, 5, 50, 20)
sim.gatea = 8
sim.gateb = 3
usk_case("gates_ya8", 5, sim)
sim = UskSim(); sim.set(0x24, 200, 2)
usk_adrow(sim, 5, 50, 20)
sim.pick = 7
usk_case("pick_previo", 5, sim)

# --- u46: makeSkillEffect @0x66cd0 (skeff_*) -------------------------------

MO_REAL = bytes.fromhex(
    "050008007b007c00" "250008004c00ffff"
    "280008007b007c00" "2b0008009600ffff")
MV_ROWS = [(0x00,3,0x0a,0,0xff),(0x02,3,0x14,2,0xff),(0x03,3,0x16,1,0xff),
           (0x05,7,0x19,0,0xff),(0x12,5,0x37,1,0xff),(0x14,0x0c,0x32,3,0xff),
           (0x15,7,0x32,4,0xff),(0x18,7,0xff,5,0xff),(0x1a,4,0x0a,0,0xff),
           (0x1b,4,0x0f,0,0xff),(0x1c,4,0x14,0,0xff),(0x07,2,0x0f,6,0xff),
           (0x08,9,0x0f,6,0xff),(0x12,3,0x0f,6,0xff),(0x1d,3,0x0a,7,0xff),
           (0x1e,0,0xff,5,0xff),(0x1f,0,0x32,8,0xff),(0x22,0,0xff,9,0xff),
           (0x24,2,0x32,1,0xff),(0x25,0,0x19,0x0a,0xff),(0x26,0,0x0a,7,0xff),
           (0x27,5,0x0a,7,0xff),(0x28,0x12,0x19,0,0xff),(0x29,7,0x32,4,0xff),
           (0x2a,6,0x32,3,0xff),(0x2b,0x14,0x19,0,0xff)]
MV_REAL = b"".join(bytes(r) for r in MV_ROWS)
BDT_REAL = bytes([0,1,255,1,255,0,255,255,0,255,1,255,1,0,1,1,
                  0,0,0,1,255,0,0,255,1,0,0,0,50,0,0,0])


class SkeffSim:
    def __init__(self):
        self.pool = [bytearray(0x5C) for _ in range(50)]
        for rec in self.pool:
            struct.pack_into("<i", rec, 0, -1)
        self.counts = [0] * 50
        self.active = 0
        self.u = Unit(0)
        self.u.b[0] = 0
        self.skd = bytearray(0x62 * 0x1A)
        self.mo = None
        self.mv = None
        self.t12 = None
        self.bdt = None
        self.busy = 0
        self.cnt = 0
        self.sets = []

    def set(self, off, val, wide=1):
        self.sets.append("0:0x%x:%d%s" % (off, val,
                                          ":2" if wide == 2 else ""))


def skeff_get_object(sim):
    for i in range(50):
        if struct.unpack_from("<i", sim.pool[i], 0)[0] < 0:
            struct.pack_into("<i", sim.pool[i], 0, i)
            return i
    return None


def skeff_multi_object_count(sim, skill):
    # getMultiObjectCount @0x66a28 (skill_multi_object_count)
    if sim.mo is None:
        return 1
    for i in range(4):
        if s16(struct.unpack_from("<H", sim.mo, i * 8)[0]) == skill:
            return s16(struct.unpack_from("<H", sim.mo, i * 8 + 2)[0])
    return 1


def skeff_moving_index(sim, skill):
    if sim.mv is None:
        return -1
    for i in range(0x1A):
        if s8(sim.mv[i * 5]) == skill:
            return i
    return -1


def skeff_divide_direction(d, count, idx):
    # getDivideDirection @0x70e16 (skill_divide_direction)
    if count == 3:
        d = (d + 1) & 0xFF
        step = 3
    else:
        step = trunc_div(8, count)
    d += (idx if idx >= 0 else 0) * step
    while True:
        d &= 0xFF
        c = s8(d)
        if c > 7:
            d -= 8
            continue
        if c >= 0:
            break
        d += 8
    return d


def skeff_create_object(sim, x, y, d, skill, caster, p6):
    ri = skeff_get_object(sim)
    if ri is None:
        return None
    if sim.active < 0:
        return None
    ptr = 0x1E8B04 + ri * 0x5C
    if sim.active < 50:
        sim.counts[sim.active] = ptr
    else:
        struct.pack_into("<I", sim.pool[0], 0, ptr & 0xFFFFFFFF)
    sim.active += 1
    if sim.active > 0x32:
        return None
    rec = sim.pool[ri]
    struct.pack_into("<i", rec, 8, caster)
    rec[0x30] = 0
    struct.pack_into("<i", rec, 4, skill)
    struct.pack_into("<i", rec, 0x10, x)
    struct.pack_into("<i", rec, 0x14, y)
    struct.pack_into("<i", rec, 0x20, x)
    struct.pack_into("<i", rec, 0x24, y)
    rec[0xC] = d & 0xFF
    rec[0xD] = 0
    struct.pack_into("<i", rec, 0x28, -1)
    struct.pack_into("<i", rec, 0x2C, p6)
    for j in range(0, 0x28, 4):
        struct.pack_into("<i", rec, 0x34 + j, -1)
    return ri


def skeff_boomerang(sim, ri, d):
    dd = d + 1
    while dd > 7:
        dd -= 8
    while dd < 0:
        dd += 8
    step = 0x69 if dd < 0 else 0x96
    rec = sim.pool[ri]
    x = struct.unpack_from("<i", rec, 0x10)[0]
    y = struct.unpack_from("<i", rec, 0x14)[0]
    dx = s8(sim.bdt[dd * 2])
    dy = s8(sim.bdt[dd * 2 + 1])
    struct.pack_into("<i", rec, 0x18, x + step * dx)
    struct.pack_into("<i", rec, 0x1C, y + step * dy)


def skeff_mirror(sim, skill):
    L = []
    sb = s8(skill & 0xFF)
    count = skeff_multi_object_count(sim, sb)
    midx = skeff_moving_index(sim, sb)
    sfx = s16(struct.unpack_from("<H", sim.skd, sb * 0x1A + 8)[0])
    if sfx >= 0:
        L.append("SFX %d" % sfx)
    dirbase = s8(sim.u.b[0x97])
    x = s16(struct.unpack_from("<H", sim.u.b, 0x92)[0])
    y = s16(struct.unpack_from("<H", sim.u.b, 0x94)[0])
    caster = s8(sim.u.b[0])
    for i in range(count):
        d = skeff_divide_direction(dirbase, count, i)
        p6 = (s16(struct.unpack_from("<H", sim.t12, sb * 0x12)[0])
              if sim.t12 is not None else 0)
        ri = skeff_create_object(sim, x, y, d, sb, caster, p6)
        if ri is None:
            break
        sim.pool[ri][0xD] = i & 0xFF
        if midx >= 0 and sim.mv is not None and sim.mv[midx * 5 + 3] == 2:
            skeff_boomerang(sim, ri, d)
    L.append("CNT %d" % sim.active)
    for i in range(50):
        if struct.unpack_from("<i", sim.pool[i], 0)[0] >= 0:
            L.append("REC %d %s" % (i, bytes(sim.pool[i][4:]).hex()))
    return L


def skeff_case(tag, skill, sim):
    for tok in sim.sets:
        parts = tok.split(":")
        off = int(parts[1], 0)
        val = int(parts[2], 0)
        wide = int(parts[3], 0) if len(parts) > 3 else 1
        if wide == 2:
            sim.u.w16(off, val)
        else:
            sim.u.b[off] = val & 0xFF
    for i in range(sim.busy):
        struct.pack_into("<i", sim.pool[i], 0, i)
    sim.active = sim.cnt
    flags = []
    if sim.sets:
        flags.append("set=" + ",".join(sim.sets))
    if sim.busy:
        flags.append("busy=%d" % sim.busy)
    if sim.cnt:
        flags.append("cnt=%d" % sim.cnt)
    for name, buf in (("skd", sim.skd), ("mo", sim.mo), ("mv", sim.mv),
                      ("t12", sim.t12), ("bdt", sim.bdt)):
        if buf is not None:
            flags.append("%s=%s" % (name, bytes(buf).hex()))
    p = subprocess.run([BIN, ASSETS, "skilleffect", str(skill)] + flags,
                       capture_output=True, text=True)
    want = skeff_mirror(sim, skill)
    got = p.stdout.splitlines()
    if got != want or p.returncode != 0:
        FAILS.append("skeff_%s" % tag)
        print("FALLA skeff %s (rc=%d)" % (tag, p.returncode))
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            if g != w:
                print("  linea %d: got %r want %r" % (i, g, w))
    else:
        print("OK skeff_%s" % tag)


sim = SkeffSim()
skeff_case("basic", 1, sim)

sim = SkeffSim(); sim.mo = MO_REAL; sim.set(0x97, 2)
skeff_case("multiobj5", 5, sim)

sim = SkeffSim(); sim.mo = MO_REAL
skeff_case("multiobj_fallback", 9, sim)

sim = SkeffSim(); sim.mo = struct.pack("<hhhh", 7, 3, 0, 0); sim.set(0x97, 5)
skeff_case("count3", 7, sim)

sim = SkeffSim(); sim.set(0x97, 255)
skeff_case("negdir", 1, sim)

sim = SkeffSim(); sim.mo = struct.pack("<hhhh", 7, 3, 0, 0)
sim.set(0x97, 255)
skeff_case("negdir3", 7, sim)

sim = SkeffSim(); sim.skd = bytearray(0x62 * 0x1A)
struct.pack_into("<h", sim.skd, 3 * 0x1A + 8, -1)
skeff_case("sfx_neg", 3, sim)

sim = SkeffSim(); sim.mv = MV_REAL; sim.bdt = BDT_REAL
sim.set(0x97, 3); sim.set(0x92, 100, 2); sim.set(0x94, 50, 2)
skeff_case("boom", 2, sim)

sim = SkeffSim(); sim.mv = MV_REAL; sim.bdt = BDT_REAL
sim.set(0x97, 6); sim.set(0x92, -5, 2); sim.set(0x94, 9, 2)
skeff_case("boom_dir7", 2, sim)

sim = SkeffSim(); sim.mv = MV_REAL; sim.set(0x97, 2)
skeff_case("noboom", 5, sim)

sim = SkeffSim(); sim.busy = 50
skeff_case("pool_full", 1, sim)

sim = SkeffSim(); sim.cnt = 0x32
skeff_case("cnt50", 1, sim)

sim = SkeffSim(); sim.busy = 2; sim.mo = MO_REAL; sim.set(0x97, 1)
skeff_case("busy_partial", 5, sim)

sim = SkeffSim(); sim.set(0, 0x80); sim.set(0x92, -3, 2); sim.set(0x94, -7, 2)
skeff_case("neg_xy_caster", 1, sim)

sim = SkeffSim(); sim.t12 = bytearray(0x62 * 0x12)
struct.pack_into("<h", sim.t12, 9 * 0x12, 23)
skeff_case("p6", 9, sim)

# --- u47: movers de objetos de skill (skmv_*) -------------------------------

BDT_PRE = bytes([4, 3, 248, 248, 243, 253, 13, 3, 4, 12, 252, 245, 8, 247, 248, 9])
RH_REAL = bytes([2] + [0] * 21 + [3])
DEL_REAL = bytes([12] + [0] * 15 + [15, 18, 0, 12])

COS_REAL = [
    1024, 1023, 1023, 1022, 1021, 1020, 1018, 1016, 1014, 1011, 1008,
    1005, 1001, 997, 993, 989, 984, 979, 973, 968, 962, 955, 949, 942,
    935, 928, 920, 912, 904, 895, 886, 877, 868, 858, 848, 838, 828,
    817, 806, 795, 784, 772, 760, 748, 736, 724, 711, 698, 685, 671,
    658, 644, 630, 616, 601, 587, 572, 557, 542, 527, 512, 496, 480,
    464, 448, 432, 416, 400, 383, 366, 350, 333, 316, 299, 282, 265,
    247, 230, 212, 195, 177, 160, 142, 124, 107, 89, 71, 53, 35, 17, 0,
    -17, -35, -53, -71, -89, -107, -124, -142, -160, -177, -195, -212,
    -230, -247, -265, -282, -299, -316, -333, -350, -366, -383, -400,
    -416, -432, -448, -464, -480, -496, -512, -527, -542, -557, -572,
    -587, -601, -616, -630, -644, -658, -671, -685, -698, -711, -724,
    -736, -748, -760, -772, -784, -795, -806, -817, -828, -838, -848,
    -858, -868, -877, -886, -895, -904, -912, -920, -928, -935, -942,
    -949, -955, -962, -968, -973, -979, -984, -989, -993, -997, -1001,
    -1005, -1008, -1011, -1014, -1016, -1018, -1020, -1021, -1022,
    -1023, -1023, -1024, -1023, -1023, -1022, -1021, -1020, -1018,
    -1016, -1014, -1011, -1008, -1005, -1001, -997, -993, -989, -984,
    -979, -973, -968, -962, -955, -949, -942, -935, -928, -920, -912,
    -904, -895, -886, -877, -868, -858, -848, -838, -828, -817, -806,
    -795, -784, -772, -760, -748, -736, -724, -711, -698, -685, -671,
    -658, -644, -630, -616, -601, -587, -572, -557, -542, -527, -512,
    -496, -480, -464, -448, -432, -416, -400, -383, -366, -350, -333,
    -316, -299, -282, -265, -247, -230, -212, -195, -177, -160, -142,
    -124, -107, -89, -71, -53, -35, -17, 0, 17, 35, 53, 71, 89, 107,
    124, 142, 160, 177, 195, 212, 230, 247, 265, 282, 299, 316, 333,
    350, 366, 383, 400, 416, 432, 448, 464, 480, 496, 512, 527, 542,
    557, 572, 587, 601, 616, 630, 644, 658, 671, 685, 698, 711, 724,
    736, 748, 760, 772, 784, 795, 806, 817, 828, 838, 848, 858, 868,
    877, 886, 895, 904, 912, 920, 928, 935, 942, 949, 955, 962, 968,
    973, 979, 984, 989, 993, 997, 1001, 1005, 1008, 1011, 1014, 1016,
    1018, 1020, 1021, 1022, 1023, 1023]

SIN_REAL = [
    0, 17, 35, 53, 71, 89, 107, 124, 142, 160, 177, 195, 212, 230, 247,
    265, 282, 299, 316, 333, 350, 366, 383, 400, 416, 432, 448, 464,
    480, 496, 512, 527, 542, 557, 572, 587, 601, 616, 630, 644, 658,
    671, 685, 698, 711, 724, 736, 748, 760, 772, 784, 795, 806, 817,
    828, 838, 848, 858, 868, 877, 886, 895, 904, 912, 920, 928, 935,
    942, 949, 955, 962, 968, 973, 979, 984, 989, 993, 997, 1001, 1005,
    1008, 1011, 1014, 1016, 1018, 1020, 1021, 1022, 1023, 1023, 1024,
    1023, 1023, 1022, 1021, 1020, 1018, 1016, 1014, 1011, 1008, 1005,
    1001, 997, 993, 989, 984, 979, 973, 968, 962, 955, 949, 942, 935,
    928, 920, 912, 904, 895, 886, 877, 868, 858, 848, 838, 828, 817,
    806, 795, 784, 772, 760, 748, 736, 724, 711, 698, 685, 671, 658,
    644, 630, 616, 601, 587, 572, 557, 542, 527, 512, 496, 480, 464,
    448, 432, 416, 400, 383, 366, 350, 333, 316, 299, 282, 265, 247,
    230, 212, 195, 177, 160, 142, 124, 107, 89, 71, 53, 35, 17, 0, -17,
    -35, -53, -71, -89, -107, -124, -142, -160, -177, -195, -212, -230,
    -247, -265, -282, -299, -316, -333, -350, -366, -383, -400, -416,
    -432, -448, -464, -480, -496, -512, -527, -542, -557, -572, -587,
    -601, -616, -630, -644, -658, -671, -685, -698, -711, -724, -736,
    -748, -760, -772, -784, -795, -806, -817, -828, -838, -848, -858,
    -868, -877, -886, -895, -904, -912, -920, -928, -935, -942, -949,
    -955, -962, -968, -973, -979, -984, -989, -993, -997, -1001, -1005,
    -1008, -1011, -1014, -1016, -1018, -1020, -1021, -1022, -1023,
    -1023, -1024, -1023, -1023, -1022, -1021, -1020, -1018, -1016,
    -1014, -1011, -1008, -1005, -1001, -997, -993, -989, -984, -979,
    -973, -968, -962, -955, -949, -942, -935, -928, -920, -912, -904,
    -895, -886, -877, -868, -858, -848, -838, -828, -817, -806, -795,
    -784, -772, -760, -748, -736, -724, -711, -698, -685, -671, -658,
    -644, -630, -616, -601, -587, -572, -557, -542, -527, -512, -496,
    -480, -464, -448, -432, -416, -400, -383, -366, -350, -333, -316,
    -299, -282, -265, -247, -230, -212, -195, -177, -160, -142, -124,
    -107, -89, -71, -53, -35, -17]


def skm_math(tbl, a):
    if a < 0:
        a += 359
    elif a > 359:
        a -= 360
    return tbl[a]


def cmod(a, b):
    return a - trunc_div(a, b) * b


class SkmSim:
    def __init__(self, op):
        self.op = op
        self.rec = bytearray(0x5C)
        struct.pack_into("<i", self.rec, 0x2C, 0x64)
        struct.pack_into("<i", self.rec, 0x34, -1)
        self.eo = bytearray(4 * 0x2C)
        for i in range(4):
            struct.pack_into("<i", self.eo, i * 0x2C + 8, -1)
        self.speed = 0
        self.delay = 0
        self.arg = 0
        self.sets = []

    def set(self, off, val, wide=1):
        self.sets.append("0x%x:%d%s" % (off, val, ":2" if wide == 2 else ""))


def skm_free_eo(eo, idx):
    o = idx * 0x2C
    w28 = struct.unpack_from("<i", eo, o + 0x28)[0]
    struct.pack_into("<i", eo, o + 0x24, w28 - 1)


def skm_delete(sim, rec, eo):
    skill = struct.unpack_from("<i", rec, 4)[0]
    if ((skill - 0x15) & 0xFFFFFFFF) > 0x14:
        return
    d = s8(DEL_REAL[skill - 0x15])
    if d == 0 or struct.unpack_from("<i", rec, 0x28)[0] != d:
        return
    idx = struct.unpack_from("<i", rec, 0x34)[0]
    if idx < 0:
        return
    if struct.unpack_from("<i", eo, idx * 0x2C + 8)[0] >= 0:
        skm_free_eo(eo, idx)


def skm_step(sim, rec, speed, absolute=False):
    d = s8(rec[0xC])
    sp = trunc_div(speed * 0x46, 100) if rec[0xC] & 1 else speed
    idx = d * 2
    dx = s8((BDT_PRE + BDT_REAL)[16 + idx])
    dy = s8((BDT_PRE + BDT_REAL)[16 + idx + 1])
    if absolute:
        struct.pack_into("<i", rec, 0x20,
                         struct.unpack_from("<i", rec, 0x10)[0] + sp * dx)
        struct.pack_into("<i", rec, 0x24,
                         struct.unpack_from("<i", rec, 0x14)[0] + sp * dy)
    else:
        struct.pack_into("<i", rec, 0x20,
                         struct.unpack_from("<i", rec, 0x20)[0] + sp * dx)
        struct.pack_into("<i", rec, 0x24,
                         struct.unpack_from("<i", rec, 0x24)[0] + sp * dy)


def skm_base(sim, rec, eo, speed):
    # updateBaseMovingPos @0x66d80 (skill_update_base_moving_pos)
    if (struct.unpack_from("<i", rec, 4)[0] == 0x1B and
            struct.unpack_from("<i", rec, 0x2C)[0] - 4 <=
            struct.unpack_from("<i", rec, 0x28)[0] and
            struct.unpack_from("<i", rec, 0x34)[0] >= 0):
        skm_free_eo(eo, struct.unpack_from("<i", rec, 0x34)[0])
        return
    skm_step(sim, rec, speed)


def skm_sp(sim, rec, eo, delay, speed):
    # updateStraightPauseMovingPos @0x66ddc (skill_update_straight_pause_moving_pos)
    r = cmod(struct.unpack_from("<i", rec, 0x28)[0] - delay, 3)
    if r > 0:
        return
    if struct.unpack_from("<i", rec, 0x28)[0] >= \
            struct.unpack_from("<i", rec, 0x2C)[0] - 3:
        return
    skm_step(sim, rec, speed)


def skm_rh(sim, rec, eo, delay, speed):
    # updateRighthandRotationMovingPos @0x66e34 (skill_update_righthand_rotation_moving_pos)
    skill = struct.unpack_from("<i", rec, 4)[0]
    d = 0
    if 0 <= skill - 0x14 <= 0x16:
        d = s8(RH_REAL[skill - 0x14])
    x28 = struct.unpack_from("<i", rec, 0x28)[0]
    r = cmod(x28 - delay, d) if d != 0 else 0
    if r > 0:
        return
    if x28 >= struct.unpack_from("<i", rec, 0x2C)[0] - d:
        return
    skm_step(sim, rec, speed, absolute=True)
    nd = s8(rec[0xC]) + 1
    while nd > 7:
        nd -= 8
    while nd < 0:
        nd += 8
    rec[0xC] = nd & 0xFF


def skm_boom(sim, rec, eo):
    dy = struct.unpack_from("<i", rec, 0x1C)[0] - \
        struct.unpack_from("<i", rec, 0x14)[0]
    dx = struct.unpack_from("<i", rec, 0x18)[0] - \
        struct.unpack_from("<i", rec, 0x10)[0]
    c = skm_math(COS_REAL, -10)
    s = skm_math(SIN_REAL, -10)
    nx = struct.unpack_from("<i", rec, 0x10)[0] + ((dx * c - dy * s) >> 10)
    struct.pack_into("<i", rec, 0x18, nx)
    ny = struct.unpack_from("<i", rec, 0x14)[0] + ((s * dx + c * dy) >> 10)
    struct.pack_into("<i", rec, 0x1C, ny)
    p20 = struct.unpack_from("<i", rec, 0x20)[0]
    struct.pack_into("<i", rec, 0x20, p20 + trunc_div(nx - p20, 10))
    p24 = struct.unpack_from("<i", rec, 0x24)[0]
    struct.pack_into("<i", rec, 0x24, p24 + trunc_div(ny - p24, 10))


def skm_met(sim, rec, eo, delay, speed):
    d = struct.unpack_from("<i", rec, 0x28)[0] - delay
    if d > 4:
        return
    if d == 0:
        idx = s8(rec[0xC]) * 2
        bdt = BDT_PRE + BDT_REAL
        dx = s8(bdt[16 + idx])
        dy = s8(bdt[16 + idx + 1])
        x = struct.unpack_from("<i", rec, 0x10)[0]
        y = struct.unpack_from("<i", rec, 0x14)[0]
        struct.pack_into("<i", rec, 0x18, x + speed * dx)
        struct.pack_into("<i", rec, 0x20, x + speed * dx + 0xAA)
        struct.pack_into("<i", rec, 0x1C, y + speed * dy)
        struct.pack_into("<i", rec, 0x24, y + speed * dy - 0x8C)
    else:
        struct.pack_into("<i", rec, 0x20,
                         struct.unpack_from("<i", rec, 0x20)[0] +
                         (-(d * 16) - d))
        struct.pack_into("<i", rec, 0x24,
                         struct.unpack_from("<i", rec, 0x24)[0] + d * 14)
        skm_delete(sim, rec, eo)


def skm_dump(rec, eo):
    L = ["R dir=%d p10=%d p14=%d p18=%d p1c=%d p20=%d p24=%d p28=%d "
         "p2c=%d p34=%d" % (
             rec[0xC],
             struct.unpack_from("<i", rec, 0x10)[0],
             struct.unpack_from("<i", rec, 0x14)[0],
             struct.unpack_from("<i", rec, 0x18)[0],
             struct.unpack_from("<i", rec, 0x1C)[0],
             struct.unpack_from("<i", rec, 0x20)[0],
             struct.unpack_from("<i", rec, 0x24)[0],
             struct.unpack_from("<i", rec, 0x28)[0],
             struct.unpack_from("<i", rec, 0x2C)[0],
             struct.unpack_from("<i", rec, 0x34)[0])]
    for i in range(4):
        L.append("EO %d w8=%d w24=%d" % (
            i, struct.unpack_from("<i", eo, i * 0x2C + 8)[0],
            struct.unpack_from("<i", eo, i * 0x2C + 0x24)[0]))
    return L


def skm_mirror(sim, rec, eo):
    if sim.op == "sin":
        return ["VAL %d" % skm_math(SIN_REAL, sim.arg)]
    if sim.op == "cos":
        return ["VAL %d" % skm_math(COS_REAL, sim.arg)]
    if sim.op == "geteo":
        # getEffectObjectUsingIndex @0x66bcc (skill_get_effect_object)
        return ["EO8 %d" % struct.unpack_from("<i", eo,
                                              sim.arg * 0x2C + 8)[0]]
    if sim.op == "freeeo":
        skm_free_eo(eo, sim.arg)
        return skm_dump(rec, eo)
    if sim.op == "del":
        skm_delete(sim, rec, eo)
        return skm_dump(rec, eo)
    if sim.op == "base":
        skm_base(sim, rec, eo, sim.speed)
    elif sim.op == "sp":
        skm_sp(sim, rec, eo, sim.delay, sim.speed)
    elif sim.op == "rh":
        skm_rh(sim, rec, eo, sim.delay, sim.speed)
    elif sim.op == "boom":
        skm_boom(sim, rec, eo)
    else:
        skm_met(sim, rec, eo, sim.delay, sim.speed)
    return skm_dump(rec, eo)


SKM_DEFREC = bytearray(0x5C)
struct.pack_into("<i", SKM_DEFREC, 0x2C, 0x64)
struct.pack_into("<i", SKM_DEFREC, 0x34, -1)
SKM_DWORDS = (4, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28,
              0x2C, 0x34)


def skm_case(tag, sim):
    rec = bytearray(sim.rec)
    eo = bytearray(sim.eo)
    for tok in sim.sets:
        parts = tok.split(":")
        off = int(parts[0], 0)
        val = int(parts[1], 0)
        wide = int(parts[2], 0) if len(parts) > 2 else 1
        if wide == 2:
            struct.pack_into("<H", rec, off, val & 0xFFFF)
        else:
            rec[off] = val & 0xFF
    sets = []
    sets.extend(sim.sets)
    for off in SKM_DWORDS:
        v = struct.unpack_from("<i", rec, off)[0]
        if v != struct.unpack_from("<i", SKM_DEFREC, off)[0]:
            sets.append("0x%x:%d:4" % (off, v))
    if rec[0xC] != SKM_DEFREC[0xC]:
        sets.append("0xc:%d" % rec[0xC])
    flags = []
    if sets:
        flags.append("set=" + ",".join(sets))
    if sim.speed:
        flags.append("speed=%d" % sim.speed)
    if sim.delay:
        flags.append("delay=%d" % sim.delay)
    if sim.arg:
        flags.append("a=%d" % sim.arg)
    flags.append("bdt=%s" % BDT_REAL.hex())
    flags.append("cos=%s" % struct.pack("<360h", *COS_REAL).hex())
    flags.append("sin=%s" % struct.pack("<360h", *SIN_REAL).hex())
    flags.append("rh=%s" % RH_REAL.hex())
    flags.append("del=%s" % DEL_REAL.hex())
    flags.append("eo=%s" % eo.hex())
    p = subprocess.run([BIN, ASSETS, "skmove", sim.op] + flags,
                       capture_output=True, text=True)
    want = skm_mirror(sim, rec, eo)
    got = p.stdout.splitlines()
    if got != want or p.returncode != 0:
        FAILS.append("skmv_%s" % tag)
        print("FALLA skmv %s (rc=%d)" % (tag, p.returncode))
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            if g != w:
                print("  linea %d: got %r want %r" % (i, g, w))
    else:
        print("OK skmv_%s" % tag)


def skm_rec_sim(op, **kw):
    sim = SkmSim(op)
    for k, v in kw.items():
        if k == "skill":
            struct.pack_into("<i", sim.rec, 4, v)
        elif k == "dir":
            sim.rec[0xC] = v & 0xFF
        elif k == "cnt":
            struct.pack_into("<i", sim.rec, 0x28, v)
        elif k == "lim":
            struct.pack_into("<i", sim.rec, 0x2C, v)
        elif k == "idx":
            struct.pack_into("<i", sim.rec, 0x34, v)
        elif k == "x10":
            struct.pack_into("<i", sim.rec, 0x10, v)
        elif k == "y14":
            struct.pack_into("<i", sim.rec, 0x14, v)
        elif k == "x18":
            struct.pack_into("<i", sim.rec, 0x18, v)
        elif k == "y1c":
            struct.pack_into("<i", sim.rec, 0x1C, v)
        elif k == "p20":
            struct.pack_into("<i", sim.rec, 0x20, v)
        elif k == "p24":
            struct.pack_into("<i", sim.rec, 0x24, v)
        elif k == "speed":
            sim.speed = v
        elif k == "delay":
            sim.delay = v
        elif k == "arg":
            sim.arg = v
    return sim


# base: dir par (escala 100) e impar (escala 70, diagonales)
skm_case("base_par", skm_rec_sim("base", dir=0, speed=10))
skm_case("base_impar", skm_rec_sim("base", dir=1, speed=10))
skm_case("base_dir7", skm_rec_sim("base", dir=7, speed=33, p20=-5, p24=-9))
skm_case("base_speed_neg", skm_rec_sim("base", dir=2, speed=-10, p20=7))
# base: gate skill 0x1b con free del effect object y return sin mover
sim = skm_rec_sim("base", skill=0x1B, cnt=96, lim=100, idx=0, speed=10)
struct.pack_into("<i", sim.eo, 0x28, 5)
skm_case("base_free_gate", sim)
# base: skill 0x1b pero ventana no alcanzada -> si mueve
skm_case("base_no_gate", skm_rec_sim("base", skill=0x1B, cnt=95, lim=100,
                                     idx=0, speed=10))
# base: skill 0x1b, ventana OK, pero idx < 0 -> mueve
skm_case("base_idx_neg", skm_rec_sim("base", skill=0x1B, cnt=96, lim=100,
                                     idx=-1, speed=10))
# straightPause: residuo (cnt-delay) % 3 > 0 out; ventana out; move
skm_case("sp_residuo", skm_rec_sim("sp", dir=3, speed=10, delay=1, cnt=2))
skm_case("sp_ventana", skm_rec_sim("sp", dir=3, speed=10, delay=0, cnt=98,
                                   lim=100))
skm_case("sp_move", skm_rec_sim("sp", dir=3, speed=10, delay=0, cnt=97,
                                lim=100))
skm_case("sp_neg", skm_rec_sim("sp", dir=0, speed=10, delay=7, cnt=-8))
# righthand: d = rh_tbl[skill-0x14]; % d; ventana; absoluto + giro dir+1
skm_case("rh_residuo", skm_rec_sim("rh", skill=0x14, dir=2, speed=10,
                                   delay=1, cnt=1, lim=100))
skm_case("rh_ventana", skm_rec_sim("rh", skill=0x14, dir=2, speed=10,
                                   delay=0, cnt=99, lim=100))
skm_case("rh_skill2a", skm_rec_sim("rh", skill=0x2A, dir=7, speed=10,
                                   delay=0, cnt=97, lim=100, p20=-3))
skm_case("rh_fuerarango", skm_rec_sim("rh", skill=0x30, dir=0, speed=10,
                                      cnt=97, lim=99, delay=0))
# boomerang: rotacion con cos(-10)/sin(-10) reales + aproximacion /10
skm_case("boom", skm_rec_sim("boom", x10=100, y14=100, x18=110, y1c=130,
                             p20=108, p24=121))
skm_case("boom_neg", skm_rec_sim("boom", x10=-40, y14=25, x18=-52, y1c=17,
                                 p20=-49, p24=19))
# meteor: d==0 init (+0xaa/-0x8c); 0<d<=4 caida -17d/+14d + delete
skm_case("met_init", skm_rec_sim("met", dir=1, speed=8, delay=0, cnt=0))
skm_case("met_init_dir5", skm_rec_sim("met", dir=5, speed=8, delay=2,
                                      cnt=2))
skm_case("met_caida", skm_rec_sim("met", delay=9, cnt=12, p20=200,
                                  p24=300, skill=0x15, idx=1))
sim = skm_rec_sim("met", delay=9, cnt=12, p20=200, p24=300, skill=0x15,
                  idx=1)
struct.pack_into("<i", sim.eo, 0x2C + 8, 4)
struct.pack_into("<i", sim.eo, 0x2C + 0x28, 9)
skm_case("met_caida_free", sim)
skm_case("met_gate", skm_rec_sim("met", delay=0, cnt=6, p20=1, p24=2))
skm_case("met_neg", skm_rec_sim("met", delay=10, cnt=8, p20=1, p24=2,
                                skill=0x15, idx=0))
# mathSin/mathCos: wrap negativo (+359) y > 359 (-360)
skm_case("sin_neg", skm_rec_sim("sin", arg=-10))
skm_case("cos_neg", skm_rec_sim("cos", arg=-1))
skm_case("sin_360", skm_rec_sim("sin", arg=360))
skm_case("cos_wrap", skm_rec_sim("cos", arg=400))
skm_case("sin_rango", skm_rec_sim("sin", arg=90))
# get/freeEffectObjectUsingIndex y deleteMovingEffectObject directos
skm_case("geteo", skm_rec_sim("geteo", arg=2))
skm_case("freeeo", skm_rec_sim("freeeo", arg=1))
sim = skm_rec_sim("freeeo", arg=3)
struct.pack_into("<i", sim.eo, 3 * 0x2C + 0x28, 7)
skm_case("freeeo_w28", sim)
sim = skm_rec_sim("del", skill=0x15, cnt=12, idx=0)
struct.pack_into("<i", sim.eo, 0x28, 3)
skm_case("del_s15", sim)
skm_case("del_fuerarango", skm_rec_sim("del", skill=0x14, cnt=12, idx=0))
skm_case("del_delay_distinto", skm_rec_sim("del", skill=0x19, cnt=12,
                                           idx=0))
skm_case("del_idx_neg", skm_rec_sim("del", skill=0x15, cnt=12, idx=-1))
sim = skm_rec_sim("del", skill=0x25, cnt=15, idx=2)
struct.pack_into("<i", sim.eo, 2 * 0x2C + 8, 0)
skm_case("del_s25", sim)

# ---- u48: movers con pool (skmove ops 10-15) ----
# updateMovingToEnemyPos @0x56f28, updateUnitMovingForward @0x56f88,
# updateChaseEnemyPos @0x570b0, updateRandomRotationMovingPos @0x571d0,
# updateGolemCanonPos @0x57268, updateShurikenAttakPos @0x57354,
# shuffle @0x6bd4a + getRandom @0x6baf4 (hook LCG; n <= 0 -> 0,
# @0x6bb50/54). Pool: 3 unidades de 0x1e0, listas de 4 B (nuestras
# +0, enemigas +0xa0), board 0x5600 (w/h en 0x5155/6, ocupantes
# x*0x33+y+0x472c, flags +0xd). Tabla de pares = BDT_REAL (0x7d8c0).

SKM48_RR = [0, 1, 2, 3, 4, 5, 6, 7]      # tabla randrot @0x7d114 (dwords)
SKM48_RR_CNT = [0]                        # contador @0x11bbe8


class Skm48Pool:
    def __init__(self):
        self.units = [bytearray(0x1E0) for _ in range(3)]
        for i in range(3):
            self.units[i][0] = i
        self.counts = [0, 0]
        self.lists = [[], []]
        self.board = bytearray(0x5600)
        self.board[0x5155] = 20
        self.board[0x5156] = 20
        for x in range(20):
            for y in range(20):
                self.board[x * 0x33 + y + 0x472C] = 0xFF
        self.leader = 0
        self.range = 0
        self.range2 = 0
        self.rng = LCG(0x1234)
        self.uw = []        # (idx, off, val, wide)
        self.occ = []       # (x, y, v)
        self.flg = []       # (x, y, v)
        self.seed = None

    def uw_set(self, i, off, val, wide=1):
        self.uw.append((i, off, val, wide))
        u = self.units[i]
        if wide == 4:
            struct.pack_into("<I", u, off, val & 0xFFFFFFFF)
        elif wide == 2:
            struct.pack_into("<H", u, off, val & 0xFFFF)
        else:
            u[off] = val & 0xFF

    def occ_set(self, x, y, v):
        self.occ.append((x, y, v))
        self.board[x * 0x33 + y + 0x472C] = v & 0xFF

    def flg_set(self, x, y, v):
        self.flg.append((x, y, v))
        self.board[x * 0x33 + y + 0xD] = v & 0xFF

    def ucnt(self, t, n):
        self.counts[t] = n

    def ulst(self, t, vals):
        self.lists[t] = list(vals)


class Skm48Sim:
    def __init__(self, op):
        self.op = op
        self.rec = bytearray(SKM_DEFREC)
        self.eo = bytearray(4 * 0x2C)
        for i in range(4):
            struct.pack_into("<i", self.eo, i * 0x2C + 8, -1)
        self.speed = 0
        self.delay = 0
        self.unit = 0
        self.repeat = 1
        self.pool = Skm48Pool()


def skm48_c_pto(px):
    v = trunc_div(px, 0x12)
    v &= 0xFFFF
    return s16(v)


def skm48_check_pos(pool, x, y, idx, strict):
    b = pool.board
    if y < 0 or x < 0:
        return 0
    w = s8(b[0x5155])
    if x >= w:
        return 0
    h = s8(b[0x5156])
    if y >= h:
        return 0
    occ = s8(b[x * 0x33 + y + 0x472C])
    if occ != 0x7F and not (occ & 0x80):
        u = pool.units[idx]
        if struct.unpack_from("<h", u, 0xA6)[0] == 1:
            if y < 1 or x < 1:
                return 0
            if x >= w - 1:
                return 0
            if y >= h - 1:
                return 0
    kind = s8(pool.units[idx][0x12])
    if kind != 6 and s8(b[x * 0x33 + y + 0xD]) != 0:
        return 0
    if occ == -1:
        return 1
    if occ == idx:
        return 1
    if occ == 0x7F:
        return 0
    if struct.unpack_from("<h", pool.units[occ], 0xA6)[0] == 2:
        return 0
    return 1 if strict else 0


def skm48_set_map_pos(pool, x, y, idx, force):
    b = pool.board
    if (x < s8(b[0x5155]) and y < s8(b[0x5156]) and
            (force or s8(b[x * 0x33 + y + 0x472C]) == -1)):
        b[x * 0x33 + y + 0x472C] = idx & 0xFF
        return 1
    return 0


def skm48_remove_pos(pool, tx, ty, idx):
    b = pool.board
    if tx < 0 or ty < 0 or tx >= s8(b[0x5155]) or ty >= s8(b[0x5156]):
        return
    cell = tx * 0x33 + ty + 0x472C
    if b[cell] == (idx & 0xFF):
        b[cell] = 0xFF


def skm48_search(pool, attacker, px, py, rng):
    if struct.unpack_from("<h", attacker, 0xA6)[0] == 1:
        lst, n = pool.lists[0], pool.counts[0]
    else:
        lst, n = pool.lists[1], pool.counts[1]
    best, best_d = -1, 0xF4240
    for k in range(n):
        u = pool.units[lst[k]]
        if u[0] >= 0x80 or u[0x96] == 4:
            continue
        ux = struct.unpack_from("<h", u, 0x92)[0]
        uy = struct.unpack_from("<h", u, 0x94)[0]
        d = (px - ux) * (px - ux) + (py - uy) * (py - uy)
        if d <= rng * rng and d < best_d:
            best, best_d = u[0], d
    return pool.units[best] if best >= 0 else None


def skm48_target_direction(x1, y1, x2, y2):
    dy = y2 - y1
    if x2 == x1:
        return (dy >> 31) << 2
    if x2 - x1 < 1:
        if dy < 1:
            return 3 - (1 if dy == 0 else 0)
        return 1
    if dy < 1:
        return 6 - (1 if dy != 0 else 0)
    return 7


def skm48_shuffle(tbl, n, rng):
    for i in range(n - 1, -1, -1):
        j = rng.rand_less(i) if i > 0 else 0
        tbl[i], tbl[j] = tbl[j], tbl[i]


def skm48_upos(u):
    return (struct.unpack_from("<h", u, 0x92)[0],
            struct.unpack_from("<h", u, 0x94)[0])


def skm48_pool_unit(pool, rec):
    idx = struct.unpack_from("<i", rec, 8)[0] & 0xFFFFFFFF
    assert idx < 3
    return pool.units[idx]


def skm48_mvenemy(pool, rec, delay):
    unit = skm48_pool_unit(pool, rec)
    rng = 100
    if unit[0] != pool.leader:
        rng = pool.range
    if struct.unpack_from("<i", rec, 0x28)[0] - delay > 0:
        return
    t = skm48_search(pool, unit,
                     struct.unpack_from("<i", rec, 0x20)[0],
                     struct.unpack_from("<i", rec, 0x24)[0], rng)
    if t:
        struct.pack_into("<i", rec, 0x20,
                         struct.unpack_from("<h", t, 0x92)[0])
        struct.pack_into("<i", rec, 0x24,
                         struct.unpack_from("<h", t, 0x94)[0])


def skm48_uforward(pool, rec, speed):
    unit = skm48_pool_unit(pool, rec)
    d2 = s8(rec[0xC]) * 2
    px, py = skm48_upos(unit)
    dx = s8(BDT_REAL[d2])
    dy = s8(BDT_REAL[d2 + 1])
    nx = px + speed * dx
    ny = py + speed * dy
    nnx = skm48_c_pto(nx)
    nny = skm48_c_pto(ny)
    if not skm48_check_pos(pool, nnx, nny, s8(unit[0]), 0):
        return
    skm48_remove_pos(pool, skm48_c_pto(px), skm48_c_pto(py), s8(unit[0]))
    struct.pack_into("<H", unit, 0x92, nx & 0xFFFF)
    struct.pack_into("<H", unit, 0x94, ny & 0xFFFF)
    ux, uy = skm48_upos(unit)
    skm48_set_map_pos(pool, skm48_c_pto(ux), skm48_c_pto(uy),
                      unit[0], 0)
    ux, uy = skm48_upos(unit)
    struct.pack_into("<i", rec, 0x20, ux)
    struct.pack_into("<i", rec, 0x24, uy)


def skm48_chase(sim, rec, eo, speed):
    pool = sim.pool
    unit = skm48_pool_unit(pool, rec)
    rng = 100
    if unit[0] != pool.leader:
        rng = pool.range
    t = skm48_search(pool, unit,
                     struct.unpack_from("<i", rec, 0x20)[0],
                     struct.unpack_from("<i", rec, 0x24)[0], rng)
    px = struct.unpack_from("<i", rec, 0x20)[0]
    py = struct.unpack_from("<i", rec, 0x24)[0]
    if t:
        d = skm48_target_direction(px, py,
                                   struct.unpack_from("<h", t, 0x92)[0],
                                   struct.unpack_from("<h", t, 0x94)[0])
        if d & 1:
            speed = trunc_div(speed * 0x46, 100)
        idx = d * 2
        struct.pack_into("<i", rec, 0x20,
                         px + speed * s8(BDT_REAL[idx]))
        struct.pack_into("<i", rec, 0x24,
                         py + speed * s8(BDT_REAL[idx + 1]))
    skm_delete(sim, rec, eo)


def skm48_randrot(pool, rec, delay, speed):
    x28 = struct.unpack_from("<i", rec, 0x28)[0]
    if x28 == 0:
        SKM48_RR_CNT[0] = 0
        skm48_shuffle(SKM48_RR, 8, pool.rng)
    if x28 - delay < 0:
        return
    x = x28 & 0x80000001
    if x < 0x80000000:
        if x != 0:
            return
    else:
        y = ((((x - 1) & 0xFFFFFFFF) | 0xFFFFFFFE) + 1) & 0xFFFFFFFF
        if y != 0:
            return
    if x28 > 0xF:
        return
    d = SKM48_RR[SKM48_RR_CNT[0]] & 0xFF
    SKM48_RR_CNT[0] += 1
    if d & 1:
        speed = trunc_div(speed * 0x46, 100)
    idx = s8(d) * 2
    struct.pack_into("<i", rec, 0x20,
                     struct.unpack_from("<i", rec, 0x10)[0] +
                     speed * s8(BDT_REAL[idx]))
    struct.pack_into("<i", rec, 0x24,
                     struct.unpack_from("<i", rec, 0x14)[0] +
                     speed * s8(BDT_REAL[idx + 1]))


def skm48_golem(pool, rec, delay):
    unit = skm48_pool_unit(pool, rec)
    cnt = struct.unpack_from("<i", rec, 0x28)[0] - delay
    if cnt == 0:
        px, py = skm48_upos(unit)
        struct.pack_into("<i", rec, 0x20, px + 0x5A * s8(BDT_REAL[8]))
        struct.pack_into("<i", rec, 0x24,
                         py + s8(BDT_REAL[9]) * 0x5A)
        return
    if cnt == 6:
        px, py = skm48_upos(unit)
        rng = 100
        if unit[0] != pool.leader:
            rng = pool.range
        t = skm48_search(pool, unit, px, py, rng)
        if t:
            px = struct.unpack_from("<h", t, 0x92)[0]
            py = struct.unpack_from("<h", t, 0x94)[0]
        struct.pack_into("<i", rec, 0x18, px)
        if not t:
            struct.pack_into("<i", rec, 0x1C, py)
        struct.pack_into("<i", rec, 0x24, py)
        struct.pack_into("<i", rec, 0x20, px)
        struct.pack_into("<i", rec, 0x24, py)
        return
    if cnt == 0xA:
        struct.pack_into("<i", rec, 0x20,
                         struct.unpack_from("<i", rec, 0x18)[0])
        struct.pack_into("<i", rec, 0x24,
                         struct.unpack_from("<i", rec, 0x1C)[0] -
                         pool.range2)
        rec[0xC] = 0
        return
    cnt -= 0xB
    if 0 <= cnt <= 5:
        struct.pack_into("<i", rec, 0x24,
                         struct.unpack_from("<i", rec, 0x24)[0] +
                         trunc_div(pool.range2, 6))


def skm48_shuriken(pool, rec, delay, speed):
    unit = skm48_pool_unit(pool, rec)
    cnt = struct.unpack_from("<i", rec, 0x28)[0] - delay
    if cnt == 8 or cnt == 0:
        px, py = skm48_upos(unit)
        struct.pack_into("<i", rec, 0x20, px + 0x32)
        struct.pack_into("<i", rec, 0x24, py - 0x64)
        return
    if cnt == 3:
        px, py = skm48_upos(unit)
        struct.pack_into("<i", rec, 0x20, px)
        struct.pack_into("<i", rec, 0x24, py + 0x3C)
        return
    cnt -= 9
    if cnt < 0 or cnt > 8:
        return
    d = rec[0xC]
    if d & 1:
        speed = trunc_div(speed * 0x46, 100)
    idx = s8(d) * 2
    struct.pack_into("<i", rec, 0x20,
                     struct.unpack_from("<i", rec, 0x20)[0] +
                     speed * s8(BDT_REAL[idx]))
    struct.pack_into("<i", rec, 0x24,
                     struct.unpack_from("<i", rec, 0x24)[0] +
                     speed * s8(BDT_REAL[idx + 1]))


def skm48_flags(sim):
    flags = []
    sets = []
    for off in SKM_DWORDS:
        v = struct.unpack_from("<i", sim.rec, off)[0]
        if v != struct.unpack_from("<i", SKM_DEFREC, off)[0]:
            sets.append("0x%x:%d:4" % (off, v))
    if sim.rec[0xC] != SKM_DEFREC[0xC]:
        sets.append("0xc:%d" % sim.rec[0xC])
    if sets:
        flags.append("set=" + ",".join(sets))
    if sim.unit:
        flags.append("unit=%d" % sim.unit)
    if sim.speed:
        flags.append("speed=%d" % sim.speed)
    if sim.delay:
        flags.append("delay=%d" % sim.delay)
    flags.append("bdt=%s" % BDT_REAL.hex())
    flags.append("cos=%s" % struct.pack("<360h", *COS_REAL).hex())
    flags.append("sin=%s" % struct.pack("<360h", *SIN_REAL).hex())
    flags.append("rh=%s" % RH_REAL.hex())
    flags.append("del=%s" % DEL_REAL.hex())
    flags.append("eo=%s" % sim.eo.hex())
    p = sim.pool
    for (i, off, val, wide) in p.uw:
        flags.append("uw=%d:0x%x:%d%s" % (i, off, val,
                                          ":2" if wide == 2 else ""))
    for (x, y, v) in p.occ:
        flags.append("occ=%d:%d:%d" % (x, y, v))
    for (x, y, v) in p.flg:
        flags.append("flg=%d:%d:%d" % (x, y, v))
    if p.counts[0]:
        flags.append("ucnt=0:%d" % p.counts[0])
    if p.counts[1]:
        flags.append("ucnt=1:%d" % p.counts[1])
    for t in (0, 1):
        if p.lists[t]:
            flags.append("ulst=%d:%s" % (
                t, ":".join(str(v) for v in p.lists[t])))
    if p.leader:
        flags.append("ldr=%d" % p.leader)
    if p.range:
        flags.append("rng=%d" % p.range)
    if p.range2:
        flags.append("rng2=%d" % p.range2)
    if p.seed is not None:
        flags.append("seed=%d" % p.seed)
    if sim.repeat != 1:
        flags.append("n=%d" % sim.repeat)
    return flags


def skm48_mirror(sim, rec, eo):
    pool = sim.pool
    for rep in range(sim.repeat):
        if sim.op == "mvenemy":
            skm48_mvenemy(pool, rec, sim.delay)
        elif sim.op == "uforward":
            skm48_uforward(pool, rec, sim.speed)
        elif sim.op == "chase":
            skm48_chase(sim, rec, eo, sim.speed)
        elif sim.op == "randrot":
            skm48_randrot(pool, rec, sim.delay, sim.speed)
        elif sim.op == "golem":
            skm48_golem(pool, rec, sim.delay)
        else:
            skm48_shuriken(pool, rec, sim.delay, sim.speed)
        if rep + 1 < sim.repeat:
            struct.pack_into("<i", rec, 0x28,
                             struct.unpack_from("<i", rec, 0x28)[0] + 1)
    L = skm_dump(rec, eo)
    for i in range(3):
        u = pool.units[i]
        L.append("U %d p92=%d p94=%d" % (
            i, struct.unpack_from("<h", u, 0x92)[0],
            struct.unpack_from("<h", u, 0x94)[0]))
    return L


def skm48_case(tag, sim):
    SKM48_RR[:] = [0, 1, 2, 3, 4, 5, 6, 7]
    SKM48_RR_CNT[0] = 0
    rec = bytearray(sim.rec)
    eo = bytearray(sim.eo)
    p = subprocess.run([BIN, ASSETS, "skmove", sim.op] + skm48_flags(sim),
                       capture_output=True, text=True)
    want = skm48_mirror(sim, rec, eo)
    got = p.stdout.splitlines()
    if got != want or p.returncode != 0:
        FAILS.append("skmv48_%s" % tag)
        print("FALLA skmv48 %s (rc=%d)" % (tag, p.returncode))
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            if g != w:
                print("  linea %d: got %r want %r" % (i, g, w))
    else:
        print("OK skmv48_%s" % tag)


def skm48_rec(op, **kw):
    sim = Skm48Sim(op)
    for k, v in kw.items():
        if k == "dir":
            sim.rec[0xC] = v & 0xFF
        elif k == "cnt":
            struct.pack_into("<i", sim.rec, 0x28, s32(v))
        elif k == "x10":
            struct.pack_into("<i", sim.rec, 0x10, s32(v))
        elif k == "y14":
            struct.pack_into("<i", sim.rec, 0x14, s32(v))
        elif k == "x18":
            struct.pack_into("<i", sim.rec, 0x18, s32(v))
        elif k == "y1c":
            struct.pack_into("<i", sim.rec, 0x1C, s32(v))
        elif k == "p20":
            struct.pack_into("<i", sim.rec, 0x20, s32(v))
        elif k == "p24":
            struct.pack_into("<i", sim.rec, 0x24, s32(v))
        elif k == "skill":
            struct.pack_into("<i", sim.rec, 4, s32(v))
        elif k == "idx":
            struct.pack_into("<i", sim.rec, 0x34, s32(v))
        elif k == "unit":
            sim.unit = v
        elif k == "speed":
            sim.speed = v
        elif k == "delay":
            sim.delay = v
        elif k == "n":
            sim.repeat = v
        elif k == "seed":
            sim.pool.seed = v
            sim.pool.rng = LCG(v)
        elif k == "ldr":
            sim.pool.leader = v
        elif k == "rng":
            sim.pool.range = v
        elif k == "rng2":
            sim.pool.range2 = v
    return sim


# mvenemy @0x56f28: heroe (R=100 ignora rng=1) / gate cnt>0 /
# no-heroe con rng / lista vacia
s = skm48_rec("mvenemy", cnt=5, delay=7, rng=1, unit=0,
              p20=100, p24=100)
s.pool.ucnt(0, 1)
s.pool.ulst(0, [1])
s.pool.uw_set(0, 0xA6, 1, 2)
s.pool.uw_set(1, 0x92, 120, 2)
s.pool.uw_set(1, 0x94, 150, 2)
skm48_case("mve_hero", s)
skm48_case("mve_gate", skm48_rec("mvenemy", cnt=5, delay=3, rng=100,
                                 unit=0, p20=100, p24=100))
s = skm48_rec("mvenemy", cnt=5, delay=7, rng=100, unit=1, ldr=0,
              p20=100, p24=100)
s.pool.ucnt(1, 1)
s.pool.ulst(1, [2])
s.pool.uw_set(1, 0xA6, 2, 2)
s.pool.uw_set(2, 0x92, 110, 2)
s.pool.uw_set(2, 0x94, 110, 2)
skm48_case("mve_enemy_list", s)
skm48_case("mve_notarget", skm48_rec("mvenemy", cnt=5, delay=7,
                                     rng=100, unit=1, p20=7, p24=9))

# uforward @0x56f88: movimiento / bloqueo por flag / ocupacion /
# margen de nuestros (occ simple) / sin margen para el resto / dir
# negativa / speed negativo
s = skm48_rec("uforward", dir=0, speed=18, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("ufwd_move", s)
s = skm48_rec("uforward", dir=0, speed=18, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
s.pool.flg_set(9, 10, 1)
skm48_case("ufwd_flag", s)
s = skm48_rec("uforward", dir=0, speed=18, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
s.pool.occ_set(9, 10, 1)
skm48_case("ufwd_occ", s)
s = skm48_rec("uforward", dir=6, speed=36, unit=0)
s.pool.uw_set(0, 0xA6, 1, 2)
s.pool.uw_set(0, 0x92, 45, 2)
s.pool.uw_set(0, 0x94, 45, 2)
s.pool.occ_set(2, 0, 0)
skm48_case("ufwd_margin", s)
s = skm48_rec("uforward", dir=6, speed=36, unit=0)
s.pool.uw_set(0, 0xA6, 2, 2)
s.pool.uw_set(0, 0x92, 45, 2)
s.pool.uw_set(0, 0x94, 45, 2)
s.pool.occ_set(2, 0, 0)
skm48_case("ufwd_no_margin", s)
s = skm48_rec("uforward", dir=6, speed=18, unit=0)
s.pool.uw_set(0, 0x92, 45, 2)
s.pool.uw_set(0, 0x94, 45, 2)
skm48_case("ufwd_dir_neg", s)
s = skm48_rec("uforward", dir=2, speed=-18, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("ufwd_speed_neg", s)

# chase @0x570b0: escala diagonal / recto / sin objetivo (delete
# siempre) / delete real con skill 0x15
s = skm48_rec("chase", speed=30, unit=0, p20=171, p24=171)
s.pool.ucnt(0, 1)
s.pool.ulst(0, [1])
s.pool.uw_set(0, 0xA6, 1, 2)
s.pool.uw_set(1, 0x92, 180, 2)
s.pool.uw_set(1, 0x94, 180, 2)
skm48_case("chase_scaled", s)
s = skm48_rec("chase", speed=30, unit=0, p20=171, p24=171)
s.pool.ucnt(0, 1)
s.pool.ulst(0, [1])
s.pool.uw_set(0, 0xA6, 1, 2)
s.pool.uw_set(1, 0x92, 180, 2)
skm48_case("chase_straight", s)
s = skm48_rec("chase", speed=30, unit=0, p20=171, p24=171, idx=0)
skm48_case("chase_notarget", s)
s = skm48_rec("chase", speed=30, unit=0, p20=171, p24=171, skill=0x15,
              cnt=12, idx=0)
struct.pack_into("<i", s.eo, 0x28, 5)
skm48_case("chase_delete", s)

# randrot @0x571d0: secuencia con n= (pares mueven, impares out) /
# mask 0x80000001: bit31+bit0 claro (mueve) y bit0 puesto (out) /
# delay < 0 / x28 > 0xf / init con delay
s = skm48_rec("randrot", speed=20, x10=1000, y14=1000, cnt=0, n=9,
              seed=7)
skm48_case("rr_seq", s)
s = skm48_rec("randrot", speed=20, x10=100, y14=100, cnt=0x80000002,
              seed=7)
skm48_case("rr_neg_even", s)
s = skm48_rec("randrot", speed=20, x10=100, y14=100, cnt=0x80000001,
              seed=7)
skm48_case("rr_neg_odd", s)
s = skm48_rec("randrot", speed=20, x10=100, y14=100, cnt=1, delay=2)
skm48_case("rr_delay", s)
s = skm48_rec("randrot", speed=20, x10=100, y14=100, cnt=0x10)
skm48_case("rr_max", s)
s = skm48_rec("randrot", speed=20, x10=100, y14=100, cnt=0, delay=3,
              seed=7)
skm48_case("rr_init_delay", s)

# golem @0x57268: r7 0 (offset tabla) / 6 con y sin objetivo / 0xa /
# 0xb..0x10 / fuera de ventanas
s = skm48_rec("golem", cnt=0, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("gol_r0", s)
s = skm48_rec("golem", cnt=6, unit=0)
s.pool.ucnt(0, 1)
s.pool.ulst(0, [1])
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
s.pool.uw_set(1, 0x92, 200, 2)
s.pool.uw_set(1, 0x94, 180, 2)
s.pool.range = 100
skm48_case("gol_r6_t", s)
s = skm48_rec("golem", cnt=6, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("gol_r6_nt", s)
s = skm48_rec("golem", cnt=0xA, x18=100, y1c=200, rng2=54)
skm48_case("gol_rA", s)
s = skm48_rec("golem", cnt=0xC, p24=300, rng2=40)
skm48_case("gol_rC", s)
skm48_case("gol_out", skm48_rec("golem", cnt=1, p24=300, rng2=40))

# shuriken @0x57354: r1 0/8/3 / ventana 9..17 par e impar / fuera
s = skm48_rec("shuriken", cnt=0, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("shu_r0", s)
s = skm48_rec("shuriken", cnt=8, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("shu_r8", s)
s = skm48_rec("shuriken", cnt=3, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("shu_r3", s)
s = skm48_rec("shuriken", cnt=9, dir=6, speed=10, unit=0, p20=100,
              p24=100)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("shu_win_even", s)
s = skm48_rec("shuriken", cnt=10, dir=3, speed=10, unit=0, p20=100,
              p24=100)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm48_case("shu_win_odd", s)
skm48_case("shu_out", skm48_rec("shuriken", cnt=18, dir=6, speed=10,
                                unit=0, p20=100, p24=100))
skm48_case("shu_neg", skm48_rec("shuriken", cnt=-1, dir=6, speed=10,
                                unit=0, p20=100, p24=100))

# ---- u49: dispatcher updateSkill @0x57bc4 (skmove op 16 updskill) ----
# Tablas reales del ELF: MOVING_SKILL_DATA 0xdd00c (26 filas de 5 B:
# skill s8, delay s8, speed s8, op s8, sound s8), SKILL_DESC_TABLE
# 0xd9a66 (121 filas de 0x12: delay s16 @+2, arg u16 @+4) y SKILL_DATA
# 0xe339e (s16 kind @skill*0x1a+4 para el gate de setSkillBuff).
# Hooks impresos: CSE <cnt> (createSkillEffect), PLAY <id>,
# SBUFF <skill>, ATK (attackEnemyUsingSkill). Los overrides mvh=/
# t12h=/skdh= inyectan HEX en lugar de las tablas reales.

SKM49_MV = ELF.read(0xDD00C, 130)
SKM49_T12 = ELF.read(0xD9A66, 121 * 0x12)
SKM49_SKD = ELF.read(0xE339E, 0x62 * 0x1A)


class Skm49Sim(Skm48Sim):
    def __init__(self):
        Skm48Sim.__init__(self, "updskill")
        self.mv = SKM49_MV
        self.t12 = SKM49_T12
        self.skd = SKM49_SKD


def skm49_update(sim, rec, eo, out):
    pool = sim.pool
    skill = struct.unpack_from("<i", rec, 4)[0]
    cnt = struct.unpack_from("<i", rec, 0x28)[0]
    unit = skm48_pool_unit(pool, rec)
    if sim.t12 is not None:
        delay = s16(struct.unpack_from("<H", sim.t12, skill * 0x12 + 2)[0])
        arg = struct.unpack_from("<H", sim.t12, skill * 0x12 + 4)[0]
    else:
        delay = 0
        arg = 0
    mv = skeff_moving_index(sim, skill)
    out.append("CSE %d" % cnt)
    if mv < 0:
        if unit is not None:
            struct.pack_into("<i", rec, 0x20, skm48_upos(unit)[0])
            struct.pack_into("<i", rec, 0x24, skm48_upos(unit)[1])
    else:
        row = sim.mv[mv * 5:mv * 5 + 5]
        mdelay = s8(row[1])
        speed = s8(row[2])
        op = s8(row[3])
        if cnt >= mdelay:
            if cnt == mdelay and s8(row[4]) >= 0:
                out.append("PLAY %d" % s8(row[4]))
            if 0 <= op <= 10:
                if op == 0:
                    skm_base(sim, rec, eo, speed)
                elif op == 1:
                    skm_sp(sim, rec, eo, mdelay, speed)
                elif op == 2:
                    skm_boom(sim, rec, eo)
                elif op == 3:
                    skm_rh(sim, rec, eo, mdelay, speed)
                elif op == 4:
                    skm_met(sim, rec, eo, mdelay, speed)
                elif op == 5:
                    skm48_mvenemy(pool, rec, mdelay)
                elif op == 6:
                    skm48_uforward(pool, rec, speed)
                elif op == 7:
                    skm48_chase(sim, rec, eo, speed)
                elif op == 8:
                    skm48_randrot(pool, rec, mdelay, speed)
                elif op == 9:
                    skm48_golem(pool, rec, mdelay)
                else:
                    skm48_shuriken(pool, rec, mdelay, speed)
    i = 0
    while i < s8(rec[0x30]):
        slot = struct.unpack_from("<i", rec, 0x34 + 4 * i)[0]
        if slot < 0:
            break
        if struct.unpack_from("<i", eo, slot * 0x2C + 8)[0] >= 0:
            if unit is not None:
                struct.pack_into("<i", eo, slot * 0x2C + 0xC,
                                 struct.unpack_from("<i", rec, 0x20)[0])
                struct.pack_into("<i", eo, slot * 0x2C + 0x10,
                                 struct.unpack_from("<i", rec, 0x24)[0])
                struct.pack_into("<i", eo, slot * 0x2C + 0x1C,
                                 skm48_upos(unit)[0])
                struct.pack_into("<i", eo, slot * 0x2C + 0x20,
                                 skm48_upos(unit)[1])
        else:
            count = s8(rec[0x30])
            for j in range(i, count - 1):
                struct.pack_into("<i", rec, 0x34 + 4 * j,
                                 struct.unpack_from(
                                     "<i", rec, 0x34 + 4 * (j + 1))[0])
            struct.pack_into("<i", rec, 0x34 + 4 * (count - 1), -1)
            rec[0x30] = (count - 1) & 0xFF
        i += 1
    if (cnt == struct.unpack_from("<i", rec, 0x2C)[0] and
            sim.skd is not None and
            s16(struct.unpack_from("<H", sim.skd,
                                   skill * 0x1A + 4)[0]) != 0):
        out.append("SBUFF %d" % skill)
    if delay > 0 and cnt >= delay:
        a16 = s16(arg)
        if a16 > 0:
            if cmod(cnt - delay, a16) == 0:
                out.append("ATK")
        elif cnt == delay:
            out.append("ATK")


def skm49_flags(sim):
    flags = skm48_flags(sim)
    extra = []
    for off in (0x30, 0x38, 0x3C):
        v = struct.unpack_from("<i", sim.rec, off)[0]
        if v != struct.unpack_from("<i", SKM_DEFREC, off)[0]:
            extra.append("0x%x:%d:4" % (off, v))
    if extra:
        for i, fl in enumerate(flags):
            if fl.startswith("set="):
                flags[i] = fl + "," + ",".join(extra)
                break
        else:
            flags.append("set=" + ",".join(extra))
    if sim.mv != SKM49_MV:
        flags.append("mvh=" + sim.mv.hex())
    if sim.t12 != SKM49_T12:
        flags.append("t12h=" + sim.t12.hex())
    if sim.skd != SKM49_SKD:
        flags.append("skdh=" + sim.skd.hex())
    return flags


def skm49_mirror(sim, rec, eo):
    out = []
    for rep in range(sim.repeat):
        skm49_update(sim, rec, eo, out)
        if rep + 1 < sim.repeat:
            struct.pack_into("<i", rec, 0x28,
                             struct.unpack_from("<i", rec, 0x28)[0] + 1)
    L = out + skm_dump(rec, eo)
    for i in range(4):
        L.append("EOS %d c=%d x10=%d x1c=%d x20=%d" % (
            i, struct.unpack_from("<i", eo, i * 0x2C + 0xC)[0],
            struct.unpack_from("<i", eo, i * 0x2C + 0x10)[0],
            struct.unpack_from("<i", eo, i * 0x2C + 0x1C)[0],
            struct.unpack_from("<i", eo, i * 0x2C + 0x20)[0]))
    pool = sim.pool
    for i in range(3):
        u = pool.units[i]
        L.append("U %d p92=%d p94=%d" % (
            i, struct.unpack_from("<h", u, 0x92)[0],
            struct.unpack_from("<h", u, 0x94)[0]))
    return L


def skm49_case(tag, sim):
    SKM48_RR[:] = [0, 1, 2, 3, 4, 5, 6, 7]
    SKM48_RR_CNT[0] = 0
    rec = bytearray(sim.rec)
    eo = bytearray(sim.eo)
    p = subprocess.run([BIN, ASSETS, "skmove", sim.op] + skm49_flags(sim),
                       capture_output=True, text=True)
    want = skm49_mirror(sim, rec, eo)
    got = p.stdout.splitlines()
    if got != want or p.returncode != 0:
        FAILS.append("skmv49_%s" % tag)
        print("FALLA skmv49 %s (rc=%d)" % (tag, p.returncode))
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<falta>"
            if g != w:
                print("  linea %d: got %r want %r" % (i, g, w))
    else:
        print("OK skmv49_%s" % tag)


def skm49_rec(**kw):
    sim = Skm49Sim()
    for k, v in kw.items():
        if k == "dir":
            sim.rec[0xC] = v & 0xFF
        elif k == "cnt":
            struct.pack_into("<i", sim.rec, 0x28, s32(v))
        elif k == "x10":
            struct.pack_into("<i", sim.rec, 0x10, s32(v))
        elif k == "y14":
            struct.pack_into("<i", sim.rec, 0x14, s32(v))
        elif k == "x18":
            struct.pack_into("<i", sim.rec, 0x18, s32(v))
        elif k == "y1c":
            struct.pack_into("<i", sim.rec, 0x1C, s32(v))
        elif k == "p20":
            struct.pack_into("<i", sim.rec, 0x20, s32(v))
        elif k == "p24":
            struct.pack_into("<i", sim.rec, 0x24, s32(v))
        elif k == "skill":
            struct.pack_into("<i", sim.rec, 4, s32(v))
        elif k == "lim":
            struct.pack_into("<i", sim.rec, 0x2C, s32(v))
        elif k == "unit":
            sim.unit = v
            struct.pack_into("<i", sim.rec, 8, s32(v))
        elif k == "n":
            sim.repeat = v
        elif k == "seed":
            sim.pool.seed = v
            sim.pool.rng = LCG(v)
        elif k == "ldr":
            sim.pool.leader = v
        elif k == "rng":
            sim.pool.range = v
    return sim


# mv = -1 (skill sin fila en MOVING_SKILL_DATA): copia la posicion de
# la unidad a rec[0x20]/[0x24]; gate de ataque con resto != 0 (skip)
s = skm49_rec(skill=1, cnt=11, unit=1, p20=7, p24=9)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
skm49_case("no_moving", s)

# skill 0: fila 0 (delay 3, op 0 base, speed 10); cnt == mdelay ->
# mueve; gate de ataque cnt=3 < delay 5 -> nada
s = skm49_rec(skill=0, cnt=3, dir=0, p20=1000, p24=1000, unit=1)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
skm49_case("base", s)

# gate de ataque con modulo: skill 1 (delay 10, arg 2), cnt = 10 ->
# (10-10) % 2 == 0 -> ATK; mv = -1
s = skm49_rec(skill=1, cnt=10, unit=1, p20=7, p24=9)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
skm49_case("atk_mod", s)

# gate de ataque con arg 0: skill 24 (delay 8, arg 0), cnt == 8 ->
# ATK; fila 4 (18,5,55,op 1 sp): cnt >= mdelay 5 pero cnt >=
# rec[0x2c]-3 -> sp sin paso
s = skm49_rec(skill=24, cnt=8, dir=2, unit=1, p20=7, p24=9)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
skm49_case("atk_eq", s)

# skill 2: fila 1 (2,3,20,op 2 boom) + gate (5,1): cnt 7 -> (7-5)%1
# == 0 -> ATK tras el boom
s = skm49_rec(skill=2, cnt=7, dir=2, x10=2000, y14=1000, x18=2100,
              y1c=900, p20=2000, p24=1000, unit=1)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
skm49_case("boom_atk", s)

# chase (op 7): fila 14 (29,3,10,7,255); gate (1,3): (3-1)%3 != 0
s = skm49_rec(skill=29, cnt=3, unit=0, p20=171, p24=171)
s.pool.ucnt(0, 1)
s.pool.ulst(0, [1])
s.pool.uw_set(0, 0xA6, 1, 2)
s.pool.uw_set(1, 0x92, 180, 2)
s.pool.uw_set(1, 0x94, 180, 2)
skm49_case("chase", s)

# golem (op 9): fila 17 (34,0,255,9,255); gate (16,10): cnt 16 ->
# ATK tras el golem
s = skm49_rec(skill=34, cnt=16, unit=0)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm49_case("golem_atk", s)

# shuriken (op 10): fila 19 (37,0,25,10,255); gate (9,3): cnt 9 ->
# ATK; ventana 9..17 con dir 6
s = skm49_rec(skill=37, cnt=9, dir=6, unit=0, p20=100, p24=100)
s.pool.uw_set(0, 0x92, 171, 2)
s.pool.uw_set(0, 0x94, 171, 2)
skm49_case("shuriken_atk", s)

# gate setSkillBuff: skill 44 con cnt == rec[0x2c] y kind s16
# SKILL_DATA[44*0x1a+4] != 0 -> SBUFF 44
s = skm49_rec(skill=44, cnt=5, lim=5, unit=1, p20=7, p24=9)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
skm49_case("sbuff", s)

# gate setSkillBuff negativo: skill 0 (kind 0) con cnt == rec[0x2c]
skm49_case("sbuff_neg", skm49_rec(skill=0, cnt=5, lim=5, unit=1,
                                  p20=7, p24=9))

# purga de effect objects: slots [0,1,2] con eo0 w8=-1 y eo1 w8=-1 ->
# remove de 0 desplaza [1,2,-1] y el quirk (i++ tras el shift) deja
# el slot 1, ahora en la posicion 0, sin procesar; la posicion 1 (slot
# 2, w8=0) si se sincroniza; i=2 no cumple 2 < 2 -> fin
s = skm49_rec(skill=1, cnt=11, unit=1)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
struct.pack_into("<i", s.rec, 0x30, 3)
struct.pack_into("<i", s.rec, 0x34, 0)
struct.pack_into("<i", s.rec, 0x38, 1)
struct.pack_into("<i", s.rec, 0x3C, 2)
struct.pack_into("<i", s.eo, 2 * 0x2C + 8, 0)
skm49_case("removal_skip", s)

# sync de effect object: slot 0 con eo0 w8=0 -> copia rec[0x20]/[0x24]
# y la posicion de la unidad a eo 0xc/0x10/0x1c/0x20
s = skm49_rec(skill=1, cnt=11, unit=1)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
struct.pack_into("<i", s.rec, 0x30, 1)
struct.pack_into("<i", s.rec, 0x34, 0)
struct.pack_into("<i", s.eo, 0 * 0x2C + 8, 0)
skm49_case("sync", s)

# slot -1: sale del bucle sin procesar nada (los gates corren igual)
s = skm49_rec(skill=1, cnt=11, unit=1)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
struct.pack_into("<i", s.rec, 0x30, 1)
skm49_case("slot_neg", s)

# gate PLAY: tabla moving inyectada (mvh=) con sound >= 0 en la fila
# del skill 0 (0,3,10,op 1,sound 5); cnt == mdelay 3 -> PLAY 5 + sp
s = skm49_rec(skill=0, cnt=3, dir=2, p20=1000, p24=1000, unit=1)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
s.mv = bytes([0, 3, 10, 1, 5]) + bytes(125)
skm49_case("play_gate", s)

# repeticion n=5 sobre el skill 0: CSE 0..4, solo cnt == 3 mueve
s = skm49_rec(skill=0, cnt=0, dir=0, p20=1000, p24=1000, unit=1,
              n=5)
s.pool.uw_set(1, 0x92, 100, 2)
s.pool.uw_set(1, 0x94, 200, 2)
skm49_case("rep5", s)


if FAILS:
    print("FALLOS: %s" % ", ".join(FAILS))
    sys.exit(1)
print("attack_test: todo verde")
