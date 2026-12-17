#!/usr/bin/env python3
"""Golden del cluster BUFFS (u-BM5.79): initUnitUseBuff @0x56948 +
initUnitUseSummon @0x56964 + initUnitAffectedBuff @0x56982 +
setSkillAffectedBuff @0x57838 + setSkillAllAffectedBuff @0x57958 +
setSkillBuff @0x57b18 + getPlusAbilityByBuf @0x58018 +
drawHeroBuffIcon @0x57e50 + drawMonsterBuffIcon @0x57f20 +
setSummonAffectedBuff @0x5867c + setSummonBuff @0x586b8 (combat.c) y
createBackBuffer @0x6e33c + deleteBackBuffer @0x6e180 +
deleteTempBuffer @0x6e1b8 (boot.c).

Espejo Python INDEPENDIENTE del port port/src/combat.c y port/src/boot.c:
replica el ASM insn a insn (trazado capstone fresco) y compara la linea
inv= (tokens en orden de llamada), ret= (getPlusAbilityByBuf) y ft=
(estado final) contra tests/buffs_golden.c en 2 configs (cc base +
ASAN+UBSan).

Tokens: E=createEffectObject bl 0x66c64, F=getEffectTotalFrame bl
0x66b58, D=GRP_DrawSubImage bl 0x69618, J=JNI_CreateBitmapImage,
M=GL_MakeTexture, T=GL_DestroyTexture, GF/GR=glGenFramebuffers/
RenderbuffersOES, BF/BR=glBind*OES, FT=glFramebufferTexture2DOES,
CS=glCheckFramebufferStatusOES, DR/DF=glDeleteRenderbuffers/
FramebuffersOES, CL=glClear, L=__android_log_print, SC=GL_SetCurrentBuffer.

Erratas verificadas contra el ASM (compartidas con combat.h):
  - §7.3: caster (arg1) solo alimenta isHeroUnit; writes/coords sobre
    arg2 (target).
  - §7.5: setSkillBuff con rec[0] == 1 SALE (beq al epilogo).
  - §7.4: setSkillAllAffectedBuff tipo 1 con modo >= 2: sin loop.
  - §10.5: drawHeroBuffIcon dibuja en COLUMNA (x=2, y=0x41+0x14*drawn).
  - §11.1: el bl de getBladeSkill en setSummonBuff es 0x58608 y su
    resultado se descarta en setSummonAffectedBuff.
  - §11.2: el record fijo de setSummonBuff esta en el offset 0x3f6 de
    skill_tbl0x12 (alcance u16 @0x3f6, modo @0x3f8, w s16 @0x3fa, h
    @0x3fc, tipo @0x3fe; literales 0x58874/5887c/58880), NO en
    85*0x12 = 0x5fa como decia el contrato.
"""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")

UNIT_STRIDE = 0x1e0
POOL_SLOTS = 0x88
SKILL_ROWS, SKILL_STRIDE = 98, 0x1a
ACTIVE_ROWS, ACTIVE_STRIDE = 0x3f, 0xe
HIT_STRIDE = 0x12
RANGE2_INIT = 0xF4240

MYLVL = [(i * 7) % 9 - 4 for i in range(SKILL_ROWS)]
ADDLVL = [(i * 3) % 5 - 2 for i in range(SKILL_ROWS)]
BUFFIDX = [2, 1, 3, 0, 2, 1, 0]          # 0x37..0x3d
POS = [0x37 + i for i in range(22)]
DIRRES = [1, 2, 3, -1, -2, 4, 5, -5, 0, 1, 2, 2, -3, 3, 4, -4]
EFF_FRAMES = 0x21
IMG_HANDLE = 0x5150

TYPES = {0x37: 3, 0x38: 3, 0x39: 3, 0x3a: 3, 0x2c: 2, 0x30: 2, 0x32: 2,
         0x35: 2, 0x2f: 1, 0x31: 1, 0x51: 1, 0x52: 1, 0x53: 1}
ACTIVE_IDS = [0x37, 0x38, 0x39, 0x3a, 0x3b, 0x3c, 0x3d,
              0x2c, 0x35, 0x51]

LEADER = 5
SLOTS_DUMP = [5, 6, 7, 0x85]

checks = 0


def s8(v):
    return ((v & 0xff) ^ 0x80) - 0x80 if (v & 0xff) > 0x7f else v & 0xff


def s16(v):
    v &= 0xffff
    return v - 0x10000 if v > 0x7fff else v


def s32(v):
    v &= 0xffffffff
    return v - 0x100000000 if v > 0x7fffffff else v


def cdiv(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


class Mirror(object):
    def __init__(self):
        self.skill = bytearray(SKILL_ROWS * SKILL_STRIDE)
        for sid, t in TYPES.items():
            self.skill[sid * SKILL_STRIDE + 4] = t
        self.active = bytearray(ACTIVE_ROWS * ACTIVE_STRIDE)
        for sid in ACTIVE_IDS:
            row = (sid % ACTIVE_ROWS) * ACTIVE_STRIDE
            self.active[row] = sid & 0xff
            self.active[row + 1] = (sid >> 8) & 0xff
            self.active[row + 6] = 2            # v3 s16
            self.active[row + 8] = 5            # v2 s16
            self.active[row + 0xa] = 3          # cnt mult s16
            self.active[row + 0xc] = 7          # cnt add s16
        self.hit = bytearray(SKILL_ROWS * HIT_STRIDE)
        self.units = bytearray(POOL_SLOTS * UNIT_STRIDE)
        self.counts = bytearray([2, 3])
        self.idx = [0] * 64
        self.leader_idx = LEADER
        for slot, (px, py, st, dr, a6) in {5: (100, 50, 0, 2, 1),
                                           6: (130, 50, 0, 4, 1),
                                           7: (160, 90, 4, 0, 0),
                                           0x85: (200, 80, 0, 6, 0)}.items():
            u = self.unit(slot)
            u[0] = slot & 0xff
            u[0x92] = px & 0xff
            u[0x94] = py & 0xff
            u[0x96] = st
            u[0x97] = dr
            u[0xa6] = a6
        self.units[5 * UNIT_STRIDE + 0x1c] = 30       # hp cur del lider
        self.units[5 * UNIT_STRIDE + 0x20] = 100      # hp max
        self.units[2 * UNIT_STRIDE + 2] = 0x99        # charIdx unit1
        self.idx[0], self.idx[1] = 5, 6
        self.idx[40], self.idx[41], self.idx[42] = 6, 0x85, 7
        self.blade_tbl = bytearray(60)
        self.blade_tbl[5 * 10 + 2] = 0x99
        self.blade_tbl[5 * 10 + 8] = 4
        self.lvl_tbl = bytearray(6)
        self.lvl_tbl[5] = 1
        self.scroll_x = 0
        self.scroll_y = 0
        self.rb = [0, 0, 0, 0]
        self.inv = []

    def unit(self, slot):
        o = slot * UNIT_STRIDE
        return memoryview(self.units)[o:o + UNIT_STRIDE]

    def wu(self, slot, off, data):
        o = slot * UNIT_STRIDE + off
        self.units[o:o + len(data)] = data

    # ---- lectura/escritura de la unidad (region 0x1e0) ----
    def r16(self, u, off):
        return s16(u[off] | (u[off + 1] << 8))

    def r16a(self, u, off):
        return s16(u[off] | (u[off + 1] << 8))

    def r32(self, u, off):
        return s32(u[off] | (u[off + 1] << 8) | (u[off + 2] << 16) |
                   (u[off + 3] << 24))

    def w32(self, buf, off, v):
        buf[off:off + 4] = bytearray(int(v & 0xffffffff)
                                     .to_bytes(4, "little"))

    # ---- helpers del asm ----
    def is_hero(self, u):
        return u[0] == self.leader_idx

    def use_index(self, kind, skill):
        matches = 0
        for i in range(0x62):
            if s16(self.skill[i * SKILL_STRIDE + 4]) == kind:
                if i == skill:
                    return matches
                matches += 1
        return -1

    def activated(self, u, skill):
        kind = s8(self.skill[skill * SKILL_STRIDE + 4])
        if kind == 0:
            return 0
        i = self.use_index(kind, skill)
        if kind == 1:
            return u[i * 0xc + 0x160]
        if kind == 2:
            return u[i * 0xc + 0xdc]
        return 0

    def affected_index(self, skill):
        if 0x37 <= skill < 0x3e:
            return BUFFIDX[skill - 0x37]
        return -1

    def skill_lvl(self, skill):
        return s8(MYLVL[skill]) + s8(ADDLVL[skill])

    def active_detail_index(self, sid):
        for i in range(ACTIVE_ROWS):
            if s16(self.active[i * ACTIVE_STRIDE]) == sid:
                return i
        return -1

    def detail_value(self, sid, base):
        tipo = s8(self.skill[sid * SKILL_STRIDE])
        if tipo == 0:
            i = self.active_detail_index(sid)
            if i < 0:
                return 0
            row = i * ACTIVE_STRIDE
            v3 = s16(self.active[row + 6])
            v2 = s16(self.active[row + 8])
            return base * v3 + v2
        return 0                     # tipo 1: passive_tbl NULL -> 0

    def total_counter(self, skill, lvl):
        flag = self.skill[skill * SKILL_STRIDE + 4]
        if flag == 0:
            return 0
        if s8(self.skill[skill * SKILL_STRIDE]) == 1:
            return 0
        i = self.active_detail_index(skill)
        if i < 0:
            return 0
        row = i * ACTIVE_STRIDE
        cnt = s16(self.active[row + 0xa]) * lvl + s16(self.active[row + 0xc])
        if flag != 1:
            return cnt
        my = s8(MYLVL[0x4e])
        if my > 0:
            add = s8(ADDLVL[0x4e])
            v = self.detail_value(0x4e, my + add)
            cnt += cdiv(cnt * v, -100)
        return cnt

    def effect(self, px, py, a, dr, etype):
        self.inv.append("F%d" % etype)
        self.inv.append("E%d,%d,%d,%d,%d,%d" % (px, py, a, dr, etype,
                                                EFF_FRAMES))

    def hit_new_pos(self, x, y, w, h, dr):
        if dr in (2, 6):
            w, h = h, w
        return x - (w >> 1), y - (h >> 1), w, h

    def close_point(self, px, py, w, h, ux, uy):
        if px <= ux and ux <= px + w and py <= uy:
            return (((((py + h) >> 31) - (uy >> 31)) +
                     (1 if uy <= ((py + h) & 0xffffffff) else 0)) & 0xff)
        return 0

    def within(self, x1, y1, x2, y2):
        return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)

    def search_close(self, unit, x, y, w, h, mode):
        if self.r16(unit, 0xa6) == 1:
            base, n = 0, self.counts[0]
        else:
            base, n = 40, self.counts[1]
        best, best_d = -1, RANGE2_INIT
        for i in range(n):
            pidx = self.idx[base + i]
            u = self.unit(pidx)
            if u[0] >= 0x80 or u[0x96] == 4:
                continue
            ux, uy = self.r16(u, 0x92), self.r16(u, 0x94)
            d = self.within(x, y, ux, uy)
            if mode == 0:
                if not self.close_point(x, y, w, h, ux, uy):
                    continue
                if d < best_d:
                    best, best_d = u[0], d
            elif mode == 1:
                if d <= w * w and d < best_d:
                    best, best_d = u[0], d
            else:
                return None
        return None if best < 0 else best

    # ---- funciones espejo ----
    def set_skill_affected(self, caster, target, skill):
        i = self.affected_index(skill)
        if i < 0:
            return
        lvl = self.skill_lvl(skill) if self.is_hero(caster) else 1
        total = self.total_counter(skill, lvl)
        off = 0x1a8 + 0xc * i
        target[off] = 1
        self.w32(target, off + 4, -1)
        self.w32(target, off + 8, total)
        if skill in (0x37, 0x38):
            px, py = self.r16(target, 0x92), self.r16(target, 0x94)
            dr = s8(target[0x97])
            self.effect(px, py, 0xc * i, dr, 0xb4)
            self.effect(px, py, 0xc * i, dr, 0xb5 if skill == 0x37 else 0xb6)

    def set_skill_all(self, unit, skill):
        rec = self.hit[skill * HIT_STRIDE:(skill + 1) * HIT_STRIDE]
        mult = s16(rec[6] | (rec[7] << 8))
        modo = rec[8]
        w = s16(rec[0xa] | (rec[0xb] << 8))
        h = s16(rec[0xc] | (rec[0xd] << 8))
        tipo = s16(rec[0xe] | (rec[0xf] << 8))
        dr = unit[0x97]
        x = self.r16(unit, 0x92)
        if mult != 0:
            x += mult * s8(DIRRES[dr * 2])
        y = self.r16(unit, 0x94)
        if mult != 0:
            y += mult * s8(DIRRES[dr * 2 + 1])
        if modo == 0:
            x, y, w, h = self.hit_new_pos(x, y, w, h, s8(dr))
        if tipo == 0:
            t = self.search_close(unit, x, y, w, h, s8(modo))
            if t is not None:
                self.set_skill_affected(unit, self.unit(t), skill)
        elif tipo == 1:
            if self.r16(unit, 0xa6) == 1:
                base, n = 0, self.counts[0]
            else:
                base, n = 40, self.counts[1]
            if modo not in (0, 1):
                return
            for i in range(n):
                u = self.unit(self.idx[base + i])
                if u[0] > 0x7f or s8(u[0x96]) == 4:
                    continue
                ux, uy = self.r16(u, 0x92), self.r16(u, 0x94)
                if modo == 0:
                    if self.close_point(x, y, w, h, ux, uy):
                        self.set_skill_affected(unit, u, skill)
                elif self.within(x, y, ux, uy) <= w * w:
                    self.set_skill_affected(unit, u, skill)

    def set_skill_buff(self, unit, skill):
        gate = self.skill[skill * SKILL_STRIDE]
        tipo = s8(self.skill[skill * SKILL_STRIDE + 4])
        slot = self.use_index(tipo, skill)
        if gate == 1:
            return
        if tipo == 0:
            return
        lvl = self.skill_lvl(skill) if self.is_hero(unit) else 1
        total = self.total_counter(skill, lvl)
        if tipo == 3:
            self.set_skill_all(unit, skill)
        elif tipo == 1:
            off = 0x160 + 0xc * slot
            unit[off] = tipo & 0xff
            self.w32(unit, off + 4, -1)
            self.w32(unit, off + 8, total)
        elif tipo == 2:
            off = 0xdc + 0xc * slot
            unit[off] = 1
            self.w32(unit, off + 4, -1)
            self.w32(unit, off + 8, total)

    def plus_ability(self, u, buf):
        lvl = 1
        if self.is_hero(u):
            lvl = self.skill_lvl(buf)
            if lvl <= 0:
                return 0
        if buf == 0x35 or buf == 0x2c or 0x2f <= buf <= 0x32:
            if self.activated(u, buf) == 0:
                return 0
        elif 0x51 <= buf <= 0x53:
            if self.r32(u, 0x1c) > cdiv(0x28 * self.r32(u, 0x20), 0x64):
                return 0
        else:
            return 0
        return self.detail_value(buf, lvl)

    def hero_icon(self, u):
        drawn = 0
        for i in range(22):
            skill = POS[i]
            tipo = s8(self.skill[skill * SKILL_STRIDE + 4])
            if tipo == 3:
                draw = u[0x1a8 + 0xc * self.affected_index(skill)] != 0
            elif 1 <= tipo <= 2:
                draw = self.activated(u, skill) != 0
            else:
                draw = (self.skill_lvl(skill) > 0 and
                        self.r32(u, 0x1c) <=
                        cdiv(0x28 * self.r32(u, 0x20), 0x64))
            if draw:
                self.inv.append("D2,%d,18,18,%d,0,0,0" %
                                (0x41 + 0x14 * drawn, IMG_HANDLE))
                drawn += 1

    def monster_icon(self, u):
        x0 = self.r16(u, 0x92) - self.scroll_x
        y0 = self.r16(u, 0x94) - self.scroll_y
        kept = []
        for i in range(22):
            skill = POS[i]
            tipo = s8(self.skill[skill * SKILL_STRIDE + 4])
            if tipo == 3:
                keep = u[0x1a8 + 0xc * self.affected_index(skill)] != 0
            elif 1 <= tipo <= 2:
                keep = self.activated(u, skill) != 0
            else:
                keep = False
            if keep:
                kept.append(i)
        x0 = x0 + 1 - 9 * len(kept)
        y0 = y0 - 0x3c
        for i in kept:
            self.inv.append("D%d,%d,18,18,%d,%d,0,0" %
                            (x0 + 0x14 * i, y0, IMG_HANDLE, 0x12 * i))

    def blade_skill(self, tipe):
        uid = s16(self.units[2 * UNIT_STRIDE + 2] |
                  (self.units[2 * UNIT_STRIDE + 3] << 8))
        idx = -1
        for r in range(6):
            if s16(self.blade_tbl[r * 10 + 2]) == uid:
                idx = r
        if idx < 0:
            return 0
        if s16(self.blade_tbl[idx * 10 + 8]) != tipe:
            return 0
        lvl = s8(self.lvl_tbl[idx])
        v = 0 if lvl <= 0 else 1      # slot_tbl NULL -> bonus 0; caso 2: +1
        return v * 10                 # tipo 4 -> v*10

    def set_summon_affected(self, target, total):
        i = self.affected_index(0x3c)
        if i < 0:
            return
        self.blade_skill(4)           # resultado sin uso (errata §11.1)
        off = 0x1a8 + 0xc * i
        target[off] = 1
        self.w32(target, off + 4, -1)
        self.w32(target, off + 8, total)

    def set_summon_buff(self, total):
        rec = self.hit[0x3f6:0x3f6 + 0xa]
        hero = self.unit(self.idx[0])
        skill = self.blade_skill(4)
        if skill <= 0:
            return
        dr = hero[0x97]
        alcance = rec[0] | (rec[1] << 8)
        modo = rec[2] | (rec[3] << 8)
        w = s16(rec[4] | (rec[5] << 8))
        h = s16(rec[6] | (rec[7] << 8))
        tipo = rec[8] | (rec[9] << 8)
        x = self.r16(hero, 0x92)
        if alcance != 0:
            x += alcance * s8(DIRRES[dr * 2])
        y = self.r16(hero, 0x94)
        y += alcance * s8(DIRRES[dr * 2 + 1])
        if modo & 0xff == 0:
            x, y, w, h = self.hit_new_pos(x, y, w, h, s8(dr))
        if tipo == 0:
            t = self.search_close(hero, x, y, w, h, s8(modo))
            if t is not None:
                self.set_summon_affected(self.unit(t), total)
        elif tipo == 1:
            if self.r16(hero, 0xa6) == 1:
                base, n = 0, self.counts[0]
            else:
                base, n = 40, self.counts[1]
            if modo not in (0, 1):
                return
            for i in range(n):
                u = self.unit(self.idx[base + i])
                if u[0] > 0x7f or s8(u[0x96]) == 4:
                    continue
                ux, uy = self.r16(u, 0x92), self.r16(u, 0x94)
                if modo == 0:
                    if self.close_point(x, y, w, h, ux, uy):
                        self.set_summon_affected(u, total)
                elif self.within(x, y, ux, uy) <= w * w:
                    self.set_summon_affected(u, total)

    # ---- boot render (createBackBuffer / delete*Buffer) ----
    def create_back(self, ok):
        self.inv.append("J480,320")
        self.inv.append("M%d" % 0x1234)
        self.inv.append("GF1,%d" % 0xa1)
        self.inv.append("BF%d,%d" % (0x8d40, 0xa1))
        self.inv.append("GR1,%d" % 0xb2)
        self.inv.append("BR%d,%d" % (0x8d41, 0xb2))
        self.inv.append("FT%d,%d,%d,%d,%d" % (0x8d40, 0x8ce0, 0xde1,
                                              0x1234, 0))
        self.inv.append("CS%d" % 0x8d40)
        if ok:
            self.inv.append("CL%d" % (0x82 << 7))
            self.inv.append("SC2,480,320")
        else:
            self.inv.append("L4,KEY_STR_1940,"
                            "\uBC84\uD37C \uC0DD\uC131 \uC2E4\uD328!!!\n")
        return [0xb2, 0xa1, 0x33, 0x44]

    def delete_pair(self, cells, arg, base):
        if arg == 0:
            return cells
        self.inv.append("T%d" % arg)
        self.inv.append("DR1,%d" % cells[base])
        self.inv.append("DF1,%d" % cells[base + 1])
        cells = list(cells)
        cells[base] = 0
        cells[base + 1] = 0
        return cells

    # ---- volcado ft= ----
    def dump_regions(self, ui):
        out = []
        u = self.unit(ui)
        for off, cnt in ((0xdc, 11), (0x160, 6), (0x1a8, 4)):
            for i in range(cnt):
                b = off + i * 0xc
                act, tim, tot = u[b], self.r32(u, b + 4), self.r32(u, b + 8)
                if act != 0 or tim != -1 or tot != 0:
                    out.append("B%d,%d,%d,%d,%d,%d" %
                               (ui, off, i, act, tim, tot))
        return out

    def dump(self, flags):
        out = []
        if flags & 1:
            out += self.dump_regions(0)
        if flags & 4:
            for slot in SLOTS_DUMP:
                out += self.dump_regions(slot)
        if flags & 2:
            out.append("RB%d,%d,%d,%d" % tuple(self.rb))
        return out


def init_case(m):
    m.units[0:0x220] = b"\xcd" * 0x220
    for off, cnt in ((0xdc, 11), (0x160, 6), (0x1a8, 4)):
        for i in range(cnt):
            b = off + i * 0xc
            m.units[b] = 0
            m.w32(m.units, b + 4, -1)
            m.w32(m.units, b + 8, 0)
    return 1, None


def sab_case(m, skill, ishero, px, py, dr):
    tgt = m.unit(6)
    caster = m.unit(5 if ishero else 7)
    m.wu(6, 0x92, bytes([px & 0xff]))
    m.wu(6, 0x94, bytes([py & 0xff]))
    m.wu(6, 0x97, bytes([dr & 0xff]))
    m.set_skill_affected(caster, tgt, skill)
    return 4, None


def saa_case(m, skill, mult, modo, w, h, tipo, dr, a6):
    hit = m.hit
    o = skill * HIT_STRIDE
    hit[o + 6] = mult & 0xff
    hit[o + 7] = (mult >> 8) & 0xff
    hit[o + 8] = modo & 0xff
    hit[o + 0xa] = w & 0xff
    hit[o + 0xb] = (w >> 8) & 0xff
    hit[o + 0xc] = h & 0xff
    hit[o + 0xd] = (h >> 8) & 0xff
    hit[o + 0xe] = tipo & 0xff
    hit[o + 0xf] = (tipo >> 8) & 0xff
    u = m.unit(5)
    u[0x97] = dr & 0xff
    u[0xa6] = a6 & 0xff
    m.set_skill_all(u, skill)
    return 4, None


def sb_case(m, gate, tipo, skill, ishero):
    m.skill[skill * SKILL_STRIDE] = gate & 0xff
    m.skill[skill * SKILL_STRIDE + 4] = tipo & 0xff
    m.leader_idx = LEADER if ishero else 6
    m.set_skill_buff(m.unit(5), skill)
    return 4, None


def gpab_case(m, buf, ishero, hp):
    u = m.unit(5)
    u[0xdc] = 1
    u[0xdc + 3 * 0xc] = 1
    m.w32(u, 0x1c, hp)
    m.leader_idx = LEADER if ishero else 6
    return 0, "%d" % m.plus_ability(u, buf)


def heroicon_case(m):
    m.hero_icon(m.unit(5))
    return 4, None


def monicon_case(m, sx, sy):
    u = m.unit(6)
    u[0xdc] = 1
    u[0xdc + 0xc] = 1
    u[0x160] = 1
    for idx in (2, 1, 3, 0):
        u[0x1a8 + 0xc * idx] = 1
    m.scroll_x, m.scroll_y = sx, sy
    m.monster_icon(u)
    return 4, None


def summon_case(m, alcance, modo, w, h, tipo, total):
    hit = m.hit
    hit[0x3f6] = alcance & 0xff
    hit[0x3f7] = (alcance >> 8) & 0xff
    hit[0x3f8] = modo & 0xff
    hit[0x3f9] = (modo >> 8) & 0xff
    hit[0x3fa] = w & 0xff
    hit[0x3fb] = (w >> 8) & 0xff
    hit[0x3fc] = h & 0xff
    hit[0x3fd] = (h >> 8) & 0xff
    hit[0x3fe] = tipo & 0xff
    hit[0x3ff] = (tipo >> 8) & 0xff
    m.set_summon_buff(total)
    return 4, None


def render_case(m, mode):
    cells = [0x11, 0x22, 0x33, 0x44]
    if mode == 0:
        cells = m.create_back(True)
    elif mode == 1:
        cells = m.create_back(False)
    elif mode == 2:
        cells = m.delete_pair(cells, 1, 0)
    elif mode == 3:
        cells = m.delete_pair(cells, 1, 2)
    elif mode == 4:
        cells = m.delete_pair(m.delete_pair(cells, 1, 0), 1, 2)
    elif mode == 5:
        pass
    m.rb = cells
    return 2, None


def expected(run):
    m = Mirror()
    case = run[0]
    args = [int(v, 0) for v in run[1:]]
    if case == "init":
        flags, ret = init_case(m)
    elif case == "sab":
        flags, ret = sab_case(m, *args)
    elif case == "saa":
        flags, ret = saa_case(m, *args)
    elif case == "sb":
        flags, ret = sb_case(m, *args)
    elif case == "gpab":
        flags, ret = gpab_case(m, *args)
    elif case == "heroicon":
        flags, ret = heroicon_case(m)
    elif case == "monicon":
        flags, ret = monicon_case(m, *args)
    elif case == "summon":
        flags, ret = summon_case(m, *args)
    else:
        flags, ret = render_case(m, args[0])
    want_inv = "".join(t + ";" for t in m.inv)
    want_ft = "".join(t + ";" for t in m.dump(flags))
    return want_inv, want_ft, ret


RUNS = [["init"],
        ["sab", "0x37", "1", "140", "60", "3"],
        ["sab", "0x38", "0", "140", "60", "3"],
        ["sab", "0x39", "1", "140", "60", "3"],
        ["sab", "0x3a", "0", "140", "60", "3"],
        ["saa", "0x37", "2", "0", "40", "40", "0", "2", "1"],
        ["saa", "0x37", "2", "1", "40", "40", "1", "2", "1"],
        ["saa", "0x37", "5", "2", "40", "40", "1", "2", "1"],
        ["saa", "0x37", "0", "0", "60", "40", "0", "0", "0"],
        ["sb", "0", "3", "0x37", "1"],
        ["sb", "1", "3", "0x37", "1"],
        ["sb", "0", "2", "0x30", "0"],
        ["sb", "0", "1", "0x2f", "1"],
        ["gpab", "0x51", "0", "30"],
        ["gpab", "0x51", "1", "30"],
        ["gpab", "0x51", "0", "100"],
        ["gpab", "0x2c", "0", "30"],
        ["gpab", "0x2c", "1", "30"],
        ["gpab", "0x35", "0", "30"],
        ["gpab", "0x52", "0", "30"],
        ["heroicon"],
        ["monicon", "5", "10"],
        ["summon", "2", "0", "40", "40", "0", "7"],
        ["summon", "2", "1", "40", "40", "1", "7"],
        ["summon", "25", "0", "40", "40", "0", "7"],
        ["render", "0"], ["render", "1"], ["render", "2"],
        ["render", "3"], ["render", "4"], ["render", "5"]]


def main():
    global checks
    for flags in (["-O2", "-std=c99", "-Wall", "-Wextra"],
                  ["-O1", "-g", "-fsanitize=address,undefined",
                   "-fno-sanitize-recover=all"]):
        srcs = ["combat.c", "blade.c", "move.c", "skill.c", "unitpool.c",
                "event.c", "paperdoll.c", "unitstat.c", "unitstatus.c",
                "rng.c", "atlas.c", "raster.c", "datfile.c", "boot.c",
                "effectstate.c"]
        binp = "/tmp/buffs_bin" + ("_san" if "sanitize" in
                                   " ".join(flags) else "")
        cc = subprocess.run(["cc"] + flags + ["-I", SRC,
                            os.path.join(TESTS, "buffs_golden.c")] +
                            [os.path.join(SRC, s) for s in srcs] +
                            ["-lm", "-o", binp],
                            capture_output=True, text=True)
        assert cc.returncode == 0, cc.stderr
        assert cc.stderr == "", cc.stderr
        for run in RUNS:
            r = subprocess.run([binp] + run, capture_output=True,
                               text=True)
            assert r.returncode == 0, (run, r.stderr)
            body = r.stdout[:-1]
            got_ret = None
            if body.startswith("ret="):
                got_ret, body = body.split("\n", 1)[0][4:], \
                    body.split("\n", 1)[1]
            assert body.startswith("inv="), (run, body)
            body = body[4:]
            k = body.index("ft=")
            got_inv, got_ft = body[:k], body[k + 3:]
            want_inv, want_ft, want_ret = expected(run)
            assert got_inv == want_inv, (flags, run,
                                         "\n got %s\nwant %s" %
                                         (got_inv, want_inv))
            assert got_ft == want_ft, (flags, run,
                                       "\n got %s\nwant %s" %
                                       (got_ft, want_ft))
            if want_ret is not None:
                assert got_ret == want_ret, (flags, run, got_ret,
                                             want_ret)
            checks += 1
    print("OK %d checks" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
