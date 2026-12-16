#!/usr/bin/env python3
# Golden espejo de updateAllParticleObject @0x67d14 (B-M5.2).
# Espejo independiente de la semantica del asm trazado insn a insn en
# esta unidad (fase0_efectos_particulas.md §10/§36.28-§36.44 +
# correcciones B-M5.2): dispatcher 18 casos por container[0] con gate
# (s8)sub[0], expiracion clave -1 + dirty flag, Z-sort de dos pasadas.
# Ejecuta el mismo guion de comandos contra el driver C
# (tests/particle_golden.c) y compara TODAS las respuestas.

import struct
import subprocess
import sys

OBJ = 0x660
SUB = 0x28
SUBS_OFF = 0x20

DIAG_DEFAULT = [1, 1, 1, -1, -1, 1, -1, -1]   # @vaddr 0x7EEC0 (A-V7)
FAN_DEFAULT = [-1, -1, 0, -1, 1, -1]          # @vaddr 0x7EEA8 (A-V7)


def s32(v):
    return struct.unpack('<i', struct.pack('<I', v & 0xffffffff))[0]


def tdiv(a, b):
    """sdiv ARM: truncamiento hacia cero (el // de Python va al piso)."""
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


class Pool:
    def __init__(self):
        self.pst = [0] * 24
        self.pool = bytearray(24 * OBJ)
        for i in range(24):
            struct.pack_into('<I', self.pool, i * OBJ + 0xc, 0xffffffff)
        self.sort_flag = 0
        self.count = 0
        self.images = [0] * 37
        self.data = None
        self.free_memory = 0x1234abcd
        self.camera_x = self.camera_y = 0
        self.disp_x = self.disp_y = 0
        self.screen_w = self.screen_h = 0
        self.game_counter = 0
        self.diag_in = None
        self.fan_in = None
        self.rng_q = []
        self.rate_q = []
        self.graphic_option = 0
        self.image_table = None
        self.image_data = None
        self.dlog = []
        self.create_image_count = 0
        self.destroy_count = 0

    def obj(self, idx):
        return self.pool[idx * OBJ:(idx + 1) * OBJ]

    def ld(self, buf, off):
        return struct.unpack_from('<I', buf, off)[0]

    def st(self, off, v):
        struct.pack_into('<I', self.pool, off, v & 0xffffffff)

    def rnd(self, n):
        if n == 0:
            return 0
        if self.rng_i >= len(self.rng_q):
            return 0
        v = self.rng_q[self.rng_i]
        self.rng_i += 1
        return v % n if n > 0 else 0

    def decide(self, n):
        if self.rate_i >= len(self.rate_q):
            return 0
        v = self.rate_q[self.rate_i]
        self.rate_i += 1
        return v

    # --- helpers del dispatcher (transliteracion del asm) ---

    def rsign(self, n):                    # randSigned 0x6bbd4
        if n == 0:
            return 0
        r = self.rnd(n) + 1
        if self.decide(0x32):
            r = -r
        return r

    def math_sqrt(self, n):                # 0x6bbf2
        r6 = n << 14
        if r6 <= 0:
            return -1
        r4, r5 = 0x8000, 0
        while True:
            q = int(r6 / r4) if r4 else 0  # truncado como __divsi3
            q = s32(q)
            r4 = s32((r4 + q) >> 1)
            if r5 == r4 or r5 == r4 - 1:
                break
            r5 = r4
        return r4 >> 7

    def def_img(self, rec):
        row = self.ld(self.pool, rec + 4)
        data = self.data if self.data is not None else DEFAULT_DATA
        return data[row * 7 + self.rnd(4)]

    def sel_diag(self, j):
        return j & 3

    def diag_table(self):
        return self.diag_in if self.diag_in is not None else DIAG_DEFAULT

    def fan_table(self):
        return self.fan_in if self.fan_in is not None else FAN_DEFAULT

    def chase_step(self, rec, j):
        sb = SUBS_OFF + j * SUB
        vel = s32(self.ld(self.pool, rec + sb + 0x14))
        x = s32(self.ld(self.pool, rec + sb + 4))
        y = s32(self.ld(self.pool, rec + sb + 8))
        # sdiv ARM trunca hacia cero; el // de Python redondea al piso
        x = s32(x + tdiv(s32(self.ld(self.pool, rec + sb + 0xc)) - x, vel))
        y = s32(y + tdiv(s32(self.ld(self.pool, rec + sb + 0x10)) - y, vel))
        self.st(rec + sb + 4, x)
        self.st(rec + sb + 8, y)

    def arrived(self, delta):
        return (delta + 9) & 0xffffffff <= 0x12

    def tick(self, rec, j):
        sb = SUBS_OFF + j * SUB
        self.st(rec + sb + 0x20, self.ld(self.pool, rec + sb + 0x20) + 1)

    def drift_gate(self, rec, j):
        sb = SUBS_OFF + j * SUB
        if self.pool[rec + sb + 0x18] != 0:
            return 0
        if self.game_counter & 1:
            return 0
        self.st(rec + sb + 4, s32(self.ld(self.pool, rec + sb + 4))
                + s32(self.ld(self.pool, rec + sb + 0xc)))
        return 1

    def wave_reset(self, rec):
        n = self.ld(self.pool, rec + 0x1c)
        for k in range(n):
            off = rec + k * SUB - 8
            if off >= 0:
                self.pool[off] = 2

    def arrival_tail(self, rec, j, nsubs):
        sb = SUBS_OFF + j * SUB
        arg6 = self.pool[rec + 0x19]
        if arg6 != 0:
            self.pool[rec + sb] = 2
            self.tick(rec, j)
            return
        self.pool[rec + sb] = arg6
        if j == nsubs - 1:
            self.pool[rec + 0x18] = 1
        self.tick(rec, j)

    def rain_arrival_tail(self, rec, j, nsubs):
        sb = SUBS_OFF + j * SUB
        if self.pool[rec + 0x19] == 0:
            self.arrival_tail(rec, j, nsubs)
            return
        self.st(rec + sb + 0x20, 0)
        self.pool[rec + sb] = 1
        self.tick(rec, j)

    def wave_chain(self, rec, j, nsubs):
        sb = SUBS_OFF + j * SUB
        self.pool[rec + sb] = 0
        if j != nsubs - 1:
            return
        if self.pool[rec + 0x19] == 0:
            self.pool[rec + 0x18] = 1
            return
        self.wave_reset(rec)

    # --- updateAllParticleObject 0x67d14 ---

    def update_all(self):
        i = 0
        while i < self.count:
            rec = self.lst_get(i)
            if rec is None:
                return
            j = 0
            while j < s32(self.ld(self.pool, rec + 0x1c)):
                sb = SUBS_OFF + j * SUB
                tipo = self.ld(self.pool, rec)
                estado = struct.unpack_from('<b', self.pool, rec + sb)[0]
                nsubs = self.ld(self.pool, rec + 0x1c)
                ox = s32(self.ld(self.pool, rec + 0x10))
                oy = s32(self.ld(self.pool, rec + 0x14))
                sub = rec + sb
                if tipo > 0x11:
                    j += 1
                    continue
                self.case(tipo, estado, rec, j, sub, nsubs, ox, oy)
                j += 1
            if self.pool[rec + 0x18] != 0:
                self.st(rec + 0xc, 0xffffffff)
                self.pool[rec + 0x18] = 0
                self.sort_flag = 1
            i += 1
        if self.sort_flag:
            count = self.count
            self.sort_flag = 0
            for a in range(count):
                for b in range(a + 1, count):
                    va = s32(self.ld(self.pool, self.lst_get(a) + 0xc))
                    vb = s32(self.ld(self.pool, self.lst_get(b) + 0xc))
                    if va < vb:
                        tmp = self.lst_get(a)
                        self.lst_set(a, self.lst_get(b))
                        self.lst_set(b, tmp)
            n = 0
            for a in range(count):
                p = self.lst_get(a)
                if p is not None and s32(self.ld(self.pool, p + 0xc)) >= 0:
                    n += 1
            self.count = n
            for a in range(n):
                for b in range(a + 1, n):
                    va = s32(self.ld(self.pool, self.lst_get(a) + 0xc))
                    vb = s32(self.ld(self.pool, self.lst_get(b) + 0xc))
                    if va > vb:
                        tmp = self.lst_get(a)
                        self.lst_set(a, self.lst_get(b))
                        self.lst_set(b, tmp)

    def lst_get(self, i):
        if i < 24:
            return self.pst[i]
        v = struct.unpack_from('<I', self.pool, (i - 24) * 4)[0]
        return v if v != 0 else None

    def lst_set(self, i, p):
        if i < 24:
            self.pst[i] = p
        else:
            struct.pack_into('<I', self.pool, (i - 24) * 4, p & 0xffffffff)

    # --- los 18 casos ---

    def case(self, tipo, estado, rec, j, sub, nsubs, ox, oy):
        sb = sub
        if tipo == 0:
            if estado == 2:
                self.case(4, 2, rec, j, sub, nsubs, ox, oy)
            elif estado == 3:
                self.case(16, 3, rec, j, sub, nsubs, ox, oy)
            return
        if tipo == 1:
            if estado != 2:
                if estado == 3:
                    self.case(16, 3, rec, j, sub, nsubs, ox, oy)
                return
            self.st(sb + 0x20, 0)
            self.st(sb + 0x1c, self.def_img(rec))
            self.st(sb + 0x24, 0xff)
            self.st(sb + 4, ox)
            self.st(sb + 8, oy)
            sel = self.sel_diag(j)
            r = self.rnd(0x64)
            self.st(sb + 0xc, ox + s32(self.diag_table()[sel * 2]) * (r + 0x1e))
            r = self.rnd(0x64)
            self.st(sb + 0x10, oy + s32(self.diag_table()[sel * 2 + 1])
                    * self.rnd(0x50))
            self.st(sb + 0x14, self.rnd(5) + 5)
            self.pool[sb] = 3
            return
        if tipo == 2:
            if estado == 2:
                self.st(sb + 0x20, 0)
                self.st(sb + 0x1c, self.def_img(rec))
                self.st(sb + 0x24, 0xff)
                sel = self.sel_diag(j)
                r = self.rnd(0x3c)
                x = s32(ox + s32(self.diag_table()[sel * 2]) * r)
                dx = abs(s32(ox - x))
                s = self.math_sqrt(s32(0xe10 - dx * dx))
                self.st(sb + 4, x)
                self.st(sb + 8, oy + s32(self.diag_table()[sel * 2 + 1]) * s)
                self.st(sb + 0xc, ox)
                self.st(sb + 0x10, oy)
                self.st(sb + 0x14, 5)
                self.pool[sb] = 3
                return
            if estado != 3:
                return
            self.chase_step(rec, j)
            self.st(sb + 0x24, s32(self.ld(self.pool, sb + 0x24)) - 0xf)
            if not self.arrived(s32(self.ld(self.pool, sb + 4))
                                - s32(self.ld(self.pool, sb + 0xc))):
                self.tick(rec, j)
                return
            if not self.arrived(s32(self.ld(self.pool, sb + 8))
                                - s32(self.ld(self.pool, sb + 0x10))):
                self.tick(rec, j)
                return
            self.wave_chain(rec, j, nsubs)
            self.tick(rec, j)
            return
        if tipo == 3:
            if estado == 2:
                self.st(sb + 0x20, 0)
                self.st(sb + 0x1c, self.def_img(rec))
                self.st(sb + 0x24, 0xff)
                self.st(sb + 4, ox)
                self.st(sb + 8, oy)
                sel = self.sel_diag(j)
                r = self.rnd(0x3c)
                self.st(sb + 0xc, ox + s32(self.diag_table()[sel * 2]) * r)
                dx = abs(s32(ox - s32(self.ld(self.pool, sb + 0xc))))
                s = self.math_sqrt(s32(0xe10 - dx * dx))
                self.st(sb + 0x10, oy + s32(self.diag_table()[sel * 2 + 1]) * s)
                self.st(sb + 0x14, 5)
                self.pool[sb] = 3
                return
            if estado != 3:
                return
            self.chase_step(rec, j)
            self.st(sb + 0x24, s32(self.ld(self.pool, sb + 0x24)) - 0xf)
            if s32(self.ld(self.pool, sb + 0x20)) <= 0xa:
                self.tick(rec, j)
                return
            self.pool[sb] = 0
            if j != nsubs - 1:
                self.tick(rec, j)
                return
            if self.pool[rec + 0x19] == 0:
                self.pool[rec + 0x18] = 1
                self.tick(rec, j)
                return
            self.wave_reset(rec)
            self.tick(rec, j)
            return
        if tipo == 4:
            if estado != 2:
                if estado == 3:
                    self.orbit(rec, j, sub, ox, oy)
                return
            self.st(sb + 0x20, 0)
            self.st(sb + 0x1c, self.def_img(rec))
            self.st(sb + 0x24, 0xff)
            sel = self.sel_diag(j)
            r = self.rnd(0x50)
            self.st(sb + 4, ox + s32(self.diag_table()[sel * 2]) * r)
            r = self.rnd(0x50)
            self.st(sb + 8, oy + s32(self.diag_table()[sel * 2 + 1]) * r)
            self.st(sb + 0xc, ox)
            self.st(sb + 0x10, oy)
            self.st(sb + 0x14, self.rnd(5) + 5)
            self.pool[sb] = 3
            return
        if tipo == 5:
            if estado == 2:
                self.case(13, 2, rec, j, sub, nsubs, ox, oy)
                return
            if estado != 3:
                return
            self.orbit(rec, j, sub, ox, oy)
            return
        if tipo == 6:
            if estado == 2:
                ox = self.camera_x + self.disp_x
                oy = self.camera_y + self.disp_y
                self.st(rec + 0x10, ox)
                self.st(rec + 0x14, oy)
                self.st(sb + 0x20, 0)
                self.st(sb + 0x1c, self.def_img(rec))
                self.st(sb + 0x24, 0xff)
                self.st(sb + 4, ox)
                self.st(sb + 8, oy)
                self.st(sb + 0xc, self.rnd(self.screen_w))
                self.st(sb + 0x10, self.rnd(self.screen_h))
                self.st(sb + 0x14, self.rnd(5) + 5)
                self.pool[sb] = 3
                return
            if estado != 3:
                return
            self.chase_step(rec, j)
            if self.decide(0x4b):
                self.st(sb + 0x24, 0xff)
            else:
                self.st(sb + 0x24, 0x7d)
            if not self.arrived(s32(self.ld(self.pool, sb + 4))
                                - s32(self.ld(self.pool, sb + 0xc))):
                self.tick(rec, j)
                return
            if not self.arrived(s32(self.ld(self.pool, sb + 8))
                                - s32(self.ld(self.pool, sb + 0x10))):
                self.tick(rec, j)
                return
            if self.pool[rec + 0x19] == 0:
                self.pool[sb] = 0
                if j == nsubs - 1:
                    self.pool[rec + 0x18] = 1
                self.tick(rec, j)
                return
            self.st(sb + 0xc, self.rnd(self.screen_w))
            self.st(sb + 0x10, self.rnd(self.screen_h))
            self.st(sb + 0x14, self.rnd(5) + 5)
            self.tick(rec, j)
            return
        if tipo == 7 or tipo == 8:
            if estado == 2:
                self.st(sb + 0x20, 0)
                self.st(sb + 0x1c, self.def_img(rec))
                self.st(sb + 0x24, 0xff)
                if tipo == 7:
                    self.st(sb + 4, ox + self.rsign(0x14))
                    self.st(sb + 8, oy + self.rsign(0xa))
                    self.st(sb + 0xc, self.rsign(1))
                    self.st(sb + 0x10, oy - 0x32)
                    self.st(sb + 0x14, self.rnd(3) + 1)
                else:
                    self.st(sb + 4, ox + self.rsign(9))
                    self.st(sb + 8, oy + self.rsign(0xa))
                    self.st(sb + 0xc, self.rsign(1))
                    self.st(sb + 0x10, oy - 0x12)
                    self.st(sb + 0x14, self.rnd(3) + 1)
                self.st(sb + 0x18, self.rnd(estado))
                self.pool[sb] = 3
                return
            if estado == 3:
                self.drift_gate(rec, j)
                self.st(sb + 8, s32(self.ld(self.pool, sb + 8))
                        - s32(self.ld(self.pool, sb + 0x14)))
                self.st(sb + 0x24, s32(self.ld(self.pool, sb + 0x24)) - 0xa)
                if s32(self.ld(self.pool, sb + 8)) \
                        >= s32(self.ld(self.pool, sb + 0x10)):
                    self.tick(rec, j)
                    return
                self.arrival_tail(rec, j, nsubs)
                return
            if estado != 1 or tipo != 7:
                return
            self.st(sb + 0x20, 0)
            self.st(sb + 0x1c, self.def_img(rec))
            self.st(sb + 0x24, 0xff)
            self.st(sb + 4, ox + self.rsign(0x19))
            self.st(sb + 8, oy - self.rnd(0x32))
            self.st(sb + 0xc, self.rsign(estado))
            self.st(sb + 0x10, oy - 0x32)
            self.st(sb + 0x14, self.rnd(3) + 1)
            self.st(sb + 0x18, self.rnd(estado))
            self.pool[sb] = 3
            return
        if tipo == 9 or tipo == 10:
            if estado < 0 or estado > 3:
                return
            if estado == 1:
                self.st(rec + 0x10, self.camera_x + self.disp_x)
                if tipo == 10:
                    self.st(rec + 0x14,
                            self.camera_y + (self.disp_y >> 1))
                else:
                    self.st(rec + 0x14, self.camera_y + self.disp_y)
                self.st(sb + 0x20, 0)
                self.st(sb + 0x14, self.rnd(0x32) + 1)
                self.pool[sb] = 0
                return
            if estado == 2:
                self.st(sb + 0x20, 0)
                self.st(sb + 0x1c, self.def_img(rec))
                self.st(sb + 0x24, 0xff)
                self.st(sb + 4, s32(self.ld(self.pool, rec + 0x10))
                        + self.rsign(self.disp_x))
                if tipo == 10:
                    self.st(sb + 8, s32(self.ld(self.pool, rec + 0x14))
                            + self.rsign(self.disp_y >> 1))
                else:
                    self.st(sb + 8, s32(self.ld(self.pool, rec + 0x14))
                            + self.rsign(self.disp_y))
                self.st(sb + 0xc, self.rsign(1))
                if tipo == 9:
                    self.st(sb + 0x10, s32(self.ld(self.pool, sb + 8))
                            - self.rnd(0xa) - 0x28)
                else:
                    self.st(sb + 0x10, s32(self.ld(self.pool, sb + 8))
                            + self.disp_y + self.rnd(self.disp_y))
                if tipo == 9:
                    self.st(sb + 0x14, self.rnd(3) + 2)
                else:
                    self.st(sb + 0x14, self.rnd(3) + 3)
                self.st(sb + 0x18, self.rnd(2))
                self.pool[sb] = 3
                return
            if estado == 3:
                self.drift_gate(rec, j)
                if tipo == 9:
                    self.st(sb + 8, s32(self.ld(self.pool, sb + 8))
                            - s32(self.ld(self.pool, sb + 0x14)))
                    self.st(sb + 0x24,
                            s32(self.ld(self.pool, sb + 0x24)) - 0xa)
                    if s32(self.ld(self.pool, sb + 8)) \
                            < s32(self.ld(self.pool, sb + 0x10)):
                        self.rain_arrival_tail(rec, j, nsubs)
                        return
                else:
                    self.st(sb + 8, s32(self.ld(self.pool, sb + 8))
                            + s32(self.ld(self.pool, sb + 0x14)))
                    self.st(sb + 0x24,
                            s32(self.ld(self.pool, sb + 0x24)) - 5)
                    if s32(self.ld(self.pool, sb + 8)) \
                            > s32(self.ld(self.pool, sb + 0x10)):
                        self.rain_arrival_tail(rec, j, nsubs)
                        return
                self.tick(rec, j)
                return
            self.tick(rec, j)
            if s32(self.ld(self.pool, sb + 0x20)) \
                    > s32(self.ld(self.pool, sb + 0x14)):
                self.pool[sb] = 2
            return
        if tipo == 11 or tipo == 12:
            if estado == 1:
                self.st(sb + 0x20, 0)
                self.st(sb + 0x1c, self.def_img(rec))
                self.st(sb + 0x24, 0xff)
                self.st(sb + 4, s32(self.ld(self.pool, rec + 0x10))
                        + self.rsign(self.disp_x))
                if tipo == 11:
                    self.st(sb + 8, s32(self.ld(self.pool, rec + 0x14))
                            + self.rnd(self.screen_h))
                else:
                    self.st(sb + 8, s32(self.ld(self.pool, rec + 0x14))
                            + self.rsign(self.disp_y))
                self.st(sb + 0xc, self.rsign(estado))
                if tipo == 11:
                    self.st(sb + 0x10, 0xfffffff6)
                else:
                    self.st(sb + 0x10, self.screen_h + 0xa)
                self.st(sb + 0x14, self.rnd(3) + 3)
                self.st(sb + 0x18, self.rnd(2))
                self.pool[sb] = 3
                return
            if estado == 2:
                self.st(sb + 0x20, 0)
                self.st(sb + 0x1c, self.def_img(rec))
                self.st(sb + 0x24, 0xff)
                self.st(sb + 4, s32(self.ld(self.pool, rec + 0x10))
                        + self.rsign(self.disp_x))
                if tipo == 11:
                    self.st(sb + 8, s32(self.ld(self.pool, rec + 0x14))
                            + self.rnd(0x32))
                else:
                    self.st(sb + 8, s32(self.ld(self.pool, rec + 0x14))
                            + self.rsign(self.disp_y))
                self.st(sb + 0xc, self.rsign(1))
                if tipo == 11:
                    self.st(sb + 0x10, 0xfffffff6)
                else:
                    self.st(sb + 0x10, self.screen_h + 0xa)
                self.st(sb + 0x14, self.rnd(3) + 3)
                self.st(sb + 0x18, self.rnd(estado))
                self.pool[sb] = 3
                return
            if estado != 3:
                return
            self.drift_gate(rec, j)
            if tipo == 11:
                self.st(sb + 8, s32(self.ld(self.pool, sb + 8))
                        - s32(self.ld(self.pool, sb + 0x14)))
                if s32(self.ld(self.pool, sb + 8)) \
                        < s32(self.ld(self.pool, sb + 0x10)):
                    self.arrival_tail(rec, j, nsubs)
                    return
            else:
                self.st(sb + 8, s32(self.ld(self.pool, sb + 8))
                        + s32(self.ld(self.pool, sb + 0x14)))
                if s32(self.ld(self.pool, sb + 8)) \
                        > s32(self.ld(self.pool, sb + 0x10)):
                    self.arrival_tail(rec, j, nsubs)
                    return
            self.tick(rec, j)
            return
        if tipo in (13, 14, 15, 16):
            if estado not in (2, 3):
                return
            if estado == 2:
                self.st(sb + 0x20, 0)
                self.st(sb + 0x1c, self.def_img(rec))
                self.st(sb + 0x24, 0xff)
                self.st(sb + 4, ox)
                self.st(sb + 8, oy)
                if tipo in (13, 15, 16):
                    sel = self.sel_diag(j)
                    tbl = self.diag_table()
                else:
                    sel = j % 3
                    tbl = self.fan_table()
                if tipo == 13:
                    self.st(sb + 0xc, ox + s32(tbl[sel * 2])
                            * self.rnd(0x50))
                    self.st(sb + 0x10, oy + s32(tbl[sel * 2 + 1])
                            * self.rnd(0x50))
                    self.st(sb + 0x14, self.rnd(5) + 5)
                elif tipo == 14:
                    self.st(sb + 0xc, ox + s32(tbl[sel * 2])
                            * self.rnd(0x50))
                    self.st(sb + 0x10, oy + s32(tbl[sel * 2 + 1])
                            * self.rnd(0x50))
                    self.st(sb + 0x14, self.rnd(5) + 5)
                elif tipo == 15:
                    self.st(sb + 0xc, ox + s32(tbl[sel * 2])
                            * (self.rnd(0x1e) + 0x14))
                    self.st(sb + 0x10, oy + s32(tbl[sel * 2 + 1])
                            * (self.rnd(0x1e) + 0x14))
                    self.st(sb + 0x14, self.rnd(2) + 3)
                else:
                    self.st(sb + 0xc, ox + s32(tbl[sel * 2])
                            * (self.rnd(0x3c) + 0x14))
                    self.st(sb + 0x10, oy + s32(tbl[sel * 2 + 1])
                            * (self.rnd(0x3c) + 0x14))
                    self.st(sb + 0x14, self.rnd(3) + 6)
                self.pool[sb] = 3
                return
            self.chase_step(rec, j)
            self.st(sb + 0x24, s32(self.ld(self.pool, sb + 0x24))
                    - (0x19 if tipo == 15 else 0xf))
            if not self.arrived(s32(self.ld(self.pool, sb + 4))
                                - s32(self.ld(self.pool, sb + 0xc))):
                self.tick(rec, j)
                return
            if not self.arrived(s32(self.ld(self.pool, sb + 8))
                                - s32(self.ld(self.pool, sb + 0x10))):
                self.tick(rec, j)
                return
            if tipo in (15, 16):
                self.arrival_tail(rec, j, nsubs)
                return
            if s32(self.ld(self.pool, sb + 0x20)) <= 0x14:
                self.tick(rec, j)
                return
            self.pool[sb] = 0
            if j != nsubs - 1:
                self.tick(rec, j)
                return
            if self.pool[rec + 0x19] == 0:
                self.pool[rec + 0x18] = 1
                self.tick(rec, j)
                return
            self.wave_reset(rec)
            self.tick(rec, j)
            return
        # caso 17
        if estado not in (2, 3):
            return
        if estado == 2:
            self.st(sb + 0x20, 0)
            self.st(sb + 0x1c, self.def_img(rec))
            self.st(sb + 0x24, 0xff)
            self.st(sb + 4, ox)
            self.st(sb + 8, oy)
            sel = j % 3
            self.st(sb + 0xc, ox + s32(self.fan_table()[sel * 2])
                    * self.rnd(0x32))
            self.st(sb + 0x10, oy + s32(self.fan_table()[sel * 2 + 1])
                    * self.rnd(0x32))
            self.st(sb + 0x14, self.rnd(3) + 5)
            self.pool[sb] = 3
            return
        self.chase_step(rec, j)
        self.st(sb + 0x24, s32(self.ld(self.pool, sb + 0x24)) - 0xf)
        if not self.arrived(s32(self.ld(self.pool, sb + 4))
                            - s32(self.ld(self.pool, sb + 0xc))):
            self.tick(rec, j)
            return
        if not self.arrived(s32(self.ld(self.pool, sb + 8))
                            - s32(self.ld(self.pool, sb + 0x10))):
            self.tick(rec, j)
            return
        if s32(self.ld(self.pool, sb + 0x20)) <= 0x14:
            self.tick(rec, j)
            return
        self.pool[sb] = 0
        if j != nsubs - 1:
            self.tick(rec, j)
            return
        if self.pool[rec + 0x19] == 0:
            self.pool[rec + 0x18] = 1
            self.tick(rec, j)
            return
        self.wave_reset(rec)
        self.tick(rec, j)

    def draw_object(self, rec):                # 0x68d74
        tipo = self.ld(self.pool, rec + 4)
        if tipo != 4 and tipo != 6 and self.graphic_option == 2:
            return
        n = self.ld(self.pool, rec + 0x1c)
        for j in range(n):
            sb = rec + 0x20 + j * SUB
            if struct.unpack_from('<b', self.pool, sb)[0] != 3:
                continue
            img = self.ld(self.pool, sb + 0x1c)
            imgptr = self.image_table[img]
            if not imgptr:
                continue
            e = self.image_data[img * 4:(img + 1) * 4]
            w = s32(e[0])
            mod = s32(e[2])
            timer = s32(self.ld(self.pool, sb + 0x20))
            vida = s32(self.ld(self.pool, sb + 0x24))
            if mod != 0:
                q = abs(timer) // abs(mod)
                if (timer < 0) != (mod < 0):
                    q = -q
                rem = timer - q * mod
            else:
                rem = 0
            off = w * rem
            p9 = 7 if (e[3] & 0xff) != 0 else 0
            x = s32(self.ld(self.pool, sb + 4)) - self.camera_x
            y = s32(self.ld(self.pool, sb + 8)) - self.camera_y
            self.dlog.append('AL %d' % vida)
            self.dlog.append('DL %d %d %d %d %d %d %d %d %d %d'
                             % (x, y, w, s32(e[1]), imgptr - 0x1000,
                                off, 0, 4, p9, img))

    def orbit(self, rec, j, sub, ox, oy):
        sb = sub
        dx = s32(self.ld(self.pool, sb + 4)) - ox
        dy = s32(self.ld(self.pool, sb + 8)) - oy
        self.st(sb + 4, ox + s32((1008 * dx - 178 * dy) >> 10))
        self.st(sb + 8, oy + s32((178 * dx + 1008 * dy) >> 10))
        dx = s32(self.ld(self.pool, sb + 0xc)) - ox
        dy = s32(self.ld(self.pool, sb + 0x10)) - oy
        self.st(sb + 0xc, ox + s32((1008 * dx - 178 * dy) >> 10))
        self.st(sb + 0x10, oy + s32((178 * dx + 1008 * dy) >> 10))
        self.chase_step(rec, j)
        self.st(sb + 0x24, s32(self.ld(self.pool, sb + 0x24)) - 0xa)
        if not self.arrived(s32(self.ld(self.pool, sb + 4))
                            - s32(self.ld(self.pool, sb + 0xc))):
            self.tick(rec, j)
            return
        if not self.arrived(s32(self.ld(self.pool, sb + 8))
                            - s32(self.ld(self.pool, sb + 0x10))):
            self.tick(rec, j)
            return
        self.arrival_tail(rec, j, self.ld(self.pool, rec + 0x1c))


DEFAULT_DATA = None


class Golden:
    def __init__(self):
        self.m = Pool()

    def run(self, script):
        out = []
        for cmd in script:
            res = self.do(cmd)
            out.extend(res)
        return out

    def do(self, cmd):
        m = self.m
        p = cmd.split()
        c = p[0]
        v = [int(x, 0) for x in p[1:]]
        if c == 'init':
            self.m = Pool()
        elif c == 'dinit':
            global DEFAULT_DATA
            DEFAULT_DATA = list(DATA_DEFAULT)
            m.data = list(DATA_DEFAULT)
            m.image_table = [0] * 37
            m.image_data = [0] * 148
            m.dlog = []
        elif c == 'pdw':
            m.data[v[0]] = v[1] & 0xffffffff
        elif c == 'create':
            idx = self.create(v[0], v[1], v[2], v[3], v[4])
            return ['CR %d' % idx]
        elif c == 'ss':
            m.st(v[0] * OBJ + 0xc, v[1])
        elif c == 'ct':
            m.count = v[0]
        elif c == 'sf':
            m.sort_flag = v[0]
        elif c == 'slot':
            return ['SL %u' % m.ld(m.pool, v[0] * OBJ + 0xc)]
        elif c == 'killb':
            return ['KB %u' % m.pool[v[0] * OBJ + 0x18]]
        elif c == 'head':
            o = v[0] * OBJ
            return ['HD %u %u %u %u %u %u %u' % (
                m.ld(m.pool, o), m.ld(m.pool, o + 4), m.pool[o + 8],
                m.ld(m.pool, o + 0x10), m.ld(m.pool, o + 0x14),
                m.pool[o + 0x19], m.ld(m.pool, o + 0x1c))]
        elif c == 'cls':
            off = v[0] * OBJ + v[1] * SUB - 8
            if off < 0:
                return ['CB 0']
            return ['CB %u' % m.pool[off]]
        elif c == 'freep':
            if v[0] * OBJ + 0x18 < len(m.pool):
                m.pool[v[0] * OBJ + 0x18] = 1
            return ['FP']
        elif c == 'release':
            for i in range(24):
                m.pool[i * OBJ + 0x18] = 0
                m.st(i * OBJ + 0xc, 0xffffffff)
                m.pst[i] = 0
            m.count = 0
            m.sort_flag = 0
            return ['RL']
        elif c == 'count':
            return ['CT %d' % m.count]
        elif c == 'list':
            p2 = m.lst_get(v[0])
            return ['LI %d' % (p2 // OBJ if p2 is not None else -1)]
        elif c == 'env':
            m.camera_x, m.camera_y, m.disp_x, m.disp_y = v[0:4]
            m.screen_w, m.screen_h, m.game_counter = v[4:7]
        elif c == 'diagw':
            m.diag_in = list(v)
        elif c == 'fanw':
            m.fan_in = list(v)
        elif c == 'rngq':
            m.rng_q = list(v)
            m.rng_i = 0
        elif c == 'rateq':
            m.rate_q = list(v)
            m.rate_i = 0
        elif c == 'sp':
            m.st(v[0] * OBJ + SUBS_OFF + v[1] * SUB + v[2], v[3])
        elif c == 'spb':
            m.pool[v[0] * OBJ + SUBS_OFF + v[1] * SUB + v[2]] = v[3] & 0xff
        elif c == 'op':
            m.st(v[0] * OBJ + v[1], v[2])
        elif c == 'opb':
            m.pool[v[0] * OBJ + v[1]] = v[2] & 0xff
        elif c == 'upd':
            m.update_all()
            return ['UP']
        elif c == 'subd':
            sb = v[0] * OBJ + SUBS_OFF + v[1] * SUB
            return ['SD %d %d %d %d %d %d %u %u %u %d' % (
                struct.unpack_from('<b', m.pool, sb)[0],
                s32(m.ld(m.pool, sb + 4)), s32(m.ld(m.pool, sb + 8)),
                s32(m.ld(m.pool, sb + 0xc)), s32(m.ld(m.pool, sb + 0x10)),
                s32(m.ld(m.pool, sb + 0x14)), m.pool[sb + 0x18],
                m.ld(m.pool, sb + 0x1c), m.ld(m.pool, sb + 0x20),
                s32(m.ld(m.pool, sb + 0x24)))]
        elif c == 'objd':
            o = v[0] * OBJ
            return ['OD %u %u %d %d %d %u %u %u' % (
                m.ld(m.pool, o), m.ld(m.pool, o + 4),
                s32(m.ld(m.pool, o + 0xc)), s32(m.ld(m.pool, o + 0x10)),
                s32(m.ld(m.pool, o + 0x14)), m.pool[o + 0x18],
                m.pool[o + 0x19], m.ld(m.pool, o + 0x1c))]
        elif c == 'order':
            r = 'OR'
            for i in range(m.count):
                p2 = m.lst_get(i)
                r += ' %d' % (p2 // OBJ if p2 is not None else -1)
            return [r]
        elif c == 'gent':
            i = v[0]
            m.image_data[i * 4:i * 4 + 4] = [x & 0xffffffff for x in v[1:5]]
        elif c == 'gimg':
            m.image_table[v[0]] = 0x1000 + v[0] if v[1] else 0
        elif c == 'gopt':
            m.graphic_option = v[0]
        elif c == 'drw':
            m.draw_object(v[0] * OBJ)
            return ['DW']
        elif c == 'dlogclr':
            m.dlog = []
        elif c == 'dlog':
            return list(m.dlog)
        elif c == 'dump':
            return ['count %d' % m.count, 'sort %u' % m.sort_flag,
                    'imgs %u' % m.create_image_count]
        return []

    def create(self, a, b, cc, tipo, flag):
        m = self.m
        data = m.data if m.data is not None else list(DATA_DEFAULT)
        if m.data is None:
            m.data = list(DATA_DEFAULT)
            data = m.data
        idx = 0
        while idx < 24:
            if s32(m.ld(m.pool, idx * OBJ + 0xc)) < 0:
                break
            idx += 1
        if idx == 24:
            return -1
        base = idx * OBJ
        m.st(base + 0xc, idx)
        old = m.count
        if old < 0:
            return -1
        if old < 24:
            m.pst[old] = base
        else:
            struct.pack_into('<I', m.pool, (old - 24) * 4, base)
        m.count = old + 1
        if old + 1 > 0x18:
            return -1
        fila = data[tipo * 7:(tipo + 1) * 7]
        def10 = fila[4]
        nsubs = fila[5]
        m.st(base + 0x00, def10)
        m.st(base + 0x04, tipo)
        m.pool[base + 8] = cc & 0xff
        m.st(base + 0x10, a)
        m.st(base + 0x14, b)
        m.st(base + 0x1c, nsubs)
        m.pool[base + 0x19] = flag & 0xff
        clase = 1 if (def10 <= 0xc and ((1 << def10) & 0x1e80)) else 2
        for k in range(nsubs):
            off = base + k * SUB - 8
            if off >= 0:
                m.pool[off] = clase
        return idx


DATA_DEFAULT = [
    4, 5, 6, 7, 1, 30, 0,
    9, 10, 11, 12, 8, 5, 1,
    21, 22, 23, 24, 8, 5, 1,
    0, 0, 0, 0, 14, 10, 0,
    4, 5, 6, 7, 9, 40, 1,
    13, 14, 15, 16, 7, 20, 1,
    0, 1, 0, 1, 10, 40, 1,
    6, 7, 12, 9, 15, 10, 0,
    10, 12, 18, 7, 16, 15, 0,
    26, 27, 28, 0, 17, 14, 0,
    4, 5, 6, 7, 7, 40, 0,
    4, 5, 6, 7, 15, 40, 0,
    29, 30, 19, 20, 7, 10, 0,
    31, 32, 31, 32, 7, 6, 0,
    33, 34, 33, 34, 15, 10, 0,
    35, 36, 35, 36, 15, 10, 0,
    33, 34, 33, 34, 16, 15, 0,
    35, 36, 35, 36, 16, 15, 0,
    33, 34, 33, 34, 17, 14, 0,
    35, 36, 35, 36, 17, 14, 0,
]


def run_case(name, script):
    g = Golden()
    expect = g.run(script)
    inp = '\n'.join(script) + '\n'
    r = subprocess.run(['/tmp/pgolden'], input=inp, capture_output=True,
                       text=True, timeout=30)
    got = r.stdout.split()
    exp = []
    for line in expect:
        exp.extend(line.split())
    if got != exp:
        print('FALLO %s' % name)
        print('  script:', script)
        print('  esperado:', exp)
        print('  obtenido:', got)
        if r.stderr:
            print('  stderr:', r.stderr.strip()[:300])
        return False
    print('OK %s' % name)
    return True


def main():
    cc = subprocess.run(['cc', '-O2', '-std=c99', '-Wall', '-Wextra',
                         '-Iport/src', 'tests/particle_golden.c',
                         'port/src/particle.c', '-o', '/tmp/pgolden'],
                        capture_output=True, text=True)
    if cc.returncode != 0 or cc.stderr.strip():
        print('BUILD FALLO:\n' + cc.stderr)
        return 1
    ok = True
    base = ['init', 'dinit', 'pdw 4 2', 'pdw 5 1',
            'env 400 300 30 40 480 320 0']

    # T1: caso 2 — spawn circular (mathSqrt) + persecucion + kill
    ok &= run_case('c2_spawn', base + [
        'create 100 200 0 0 0',
        'spb 0 0 0 2',
        'rngq 2 5 7 0 3 1 1', 'rateq 0 0 0',
        'upd', 'subd 0 0',
        'upd', 'subd 0 0', 'count', 'order', 'dump',
    ])

    # T2: caso 9 — ciclo 0 -> 2 -> 3 -> llegada -> 1 -> 0
    ok &= run_case('c9_ciclo', ['init', 'dinit', 'pdw 4 9', 'pdw 5 1',
                                'env 400 300 30 40 480 320 0',
                                'create 100 200 0 0 1',
                                'upd', 'subd 0 0',
                                'rngq 2 5 7 0 3 1 1', 'rateq 0 1 0',
                                'upd', 'subd 0 0',
                                'spb 0 0 0x10 185',
                                'upd', 'subd 0 0',
                                'upd', 'subd 0 0', 'objd 0',
                                'rngq 4', 'upd', 'objd 0', 'subd 0 0',
                                'count'])

    # T3: caso 13 — spawn (2 subs, sel j&3) + persecucion + reset oleada
    ok &= run_case('c13_oleada', ['init', 'dinit', 'pdw 4 13', 'pdw 5 2',
                                  'env 0 0 0 0 480 320 0',
                                  'diagw 10 -20 30 40 -50 60 70 80',
                                  'create 100 200 0 0 1',
                                  'spb 0 0 0 2', 'spb 0 1 0 2',
                                  'rngq 1 5 6 7 8 9 2 3 4 5',
                                  'rateq 0',
                                  'upd', 'subd 0 0', 'subd 0 1',
                                  'sp 0 0 0x10 100', 'sp 0 0 4 200',
                                  'sp 0 0 8 200', 'sp 0 0 0x14 50',
                                  'sp 0 1 0x10 100', 'sp 0 1 4 200',
                                  'sp 0 1 8 200', 'sp 0 1 0x14 50',
                                  'sp 0 0 0x24 100', 'sp 0 1 0x24 100',
                                  'sp 0 0 0x20 30', 'sp 0 1 0x20 30',
                                  'spb 0 0 0 3', 'spb 0 1 0 3',
                                  'upd', 'subd 0 0', 'subd 0 1',
                                  'count', 'order'])

    # T4: caso 5 (orbita) — rotacion determinista
    ok &= run_case('c5_orbita', ['init', 'dinit', 'pdw 4 5', 'pdw 5 1',
                                 'env 0 0 0 0 480 320 0',
                                 'create 100 200 0 0 0',
                                 'spb 0 0 0 3',
                                 'sp 0 0 4 164', 'sp 0 0 8 200',
                                 'sp 0 0 0xc 164', 'sp 0 0 0x10 200',
                                 'sp 0 0 0x14 32', 'sp 0 0 0x24 50',
                                 'upd', 'subd 0 0', 'count'])

    # T5: Z-sort — 3 containers, uno con kill-request
    ok &= run_case('zsort', ['init', 'dinit', 'pdw 4 2', 'pdw 5 1',
                             'pdw 11 2', 'pdw 12 1', 'pdw 18 2',
                             'pdw 19 1',
                             'env 0 0 0 0 480 320 0',
                             'create 0 0 0 0 0',      # obj 0
                             'create 0 0 0 1 0',      # obj 1
                             'create 0 0 0 2 0',      # obj 2
                             'ss 0 5', 'ss 1 -3', 'ss 2 1',
                             'freep 1',
                             'order', 'count',
                             'upd',
                             'order', 'count', 'dump',
                             'slot 0', 'slot 1', 'slot 2'])

    # T6: caso 7 variante A + drift (frame par/impar)
    ok &= run_case('c7_drift', ['init', 'dinit', 'pdw 4 7', 'pdw 5 1',
                                'env 0 0 0 0 480 320 1',
                                'create 100 200 0 0 0',
                                'spb 0 0 0 1',
                                'rngq 2 5 3 0 4 1 1', 'rateq 0 1 0',
                                'upd', 'subd 0 0',
                                'spb 0 0 0x18 0',
                                'sp 0 0 0xc 7',
                                'env 0 0 0 0 480 320 2',
                                'upd', 'subd 0 0',
                                'env 0 0 0 0 480 320 3',
                                'upd', 'subd 0 0'])

    # T7: caso 6 — spawn centro-pantalla + respawn destino
    ok &= run_case('c6_respawn', ['init', 'dinit', 'pdw 4 6', 'pdw 5 1',
                                  'env 50 60 10 20 480 320 0',
                                  'create 0 0 0 0 1',
                                  'spb 0 0 0 2',
                                  'rngq 3 100 200 2 3 4 5 6',
                                  'rateq 0',
                                  'upd', 'subd 0 0', 'objd 0',
                                  'sp 0 0 4 100', 'sp 0 0 8 100',
                                  'sp 0 0 0xc 100', 'sp 0 0 0x10 100',
                                  'sp 0 0 0x14 5',
                                  'spb 0 0 0 3',
                                  'sp 0 0 0x20 30',
                                  'upd', 'subd 0 0', 'count'])

    # T8: caso 12 — spawn estado 1 (SCRHEIGHT+10) y estado 2
    ok &= run_case('c12_spawn', ['init', 'dinit', 'pdw 4 12', 'pdw 5 1',
                                 'env 0 0 10 20 480 320 0',
                                 'create 100 200 0 0 0',
                                 'spb 0 0 0 1',
                                 'rngq 2 5 7 0 1 1', 'rateq 0 0 0',
                                 'upd', 'subd 0 0',
                                 'spb 0 0 0 2',
                                 'rngq 2 5 7 0 1 1', 'rateq 0 0 0',
                                 'upd', 'subd 0 0'])

    # T9: casos 14/17 — fan idivmod (j%3) con 4 subs
    ok &= run_case('c17_fan', ['init', 'dinit', 'pdw 4 17', 'pdw 5 4',
                               'env 0 0 0 0 480 320 0',
                               'fanw 1 2 3 4 5 6',
                               'create 100 200 0 0 0',
                               'spb 0 0 0 2', 'spb 0 1 0 2',
                               'spb 0 2 0 2', 'spb 0 3 0 2',
                               'rngq 1 10 2 11 3 12 4 13 1 2 3 4 1 2 3 4 1 2 3 4',
                               'rateq 0',
                               'upd', 'subd 0 0', 'subd 0 1',
                               'subd 0 2', 'subd 0 3'])

    # T10: gates — tipo > 0x11 y estado desconocido no hacen nada
    ok &= run_case('gates', ['init', 'dinit', 'pdw 4 18', 'pdw 5 1',
                             'pdw 11 2', 'pdw 12 1',
                             'env 0 0 0 0 480 320 0',
                             'create 100 200 0 0 0',
                             'create 100 200 0 1 0',
                             'spb 1 0 0 7',
                             'upd', 'subd 0 0', 'subd 1 0', 'count'])

    # T11: gates de dibujo — tipo 4/6 siempre; resto con opt 2 no
    ok &= run_case('draw_gates', ['init', 'dinit',
                                  'pdw 32 4', 'pdw 33 1',
                                  'pdw 18 2', 'pdw 19 1',
                                  'gent 1 64 32 3 1', 'gimg 1 1',
                                  'gopt 2',
                                  'env 400 300 0 0 480 320 0',
                                  'create 0 0 0 4 0',     # obj 0 tipo 4
                                  'create 0 0 0 2 0',     # obj 1 tipo 2
                                  'spb 0 0 0 3', 'spb 1 0 0 3',
                                  'sp 0 0 0x1c 1', 'sp 1 0 0x1c 1',
                                  'sp 0 0 4 450', 'sp 0 0 8 350',
                                  'sp 1 0 4 450', 'sp 1 0 8 350',
                                  'sp 0 0 0x20 7', 'sp 1 0 0x20 7',
                                  'sp 0 0 0x24 200', 'sp 1 0 0x24 200',
                                  'drw 0', 'dlog',
                                  'drw 1', 'dlog',
                                  'gopt 0', 'drw 1', 'dlog',
                                  'gopt 2',
                                  'op 0 4 6', 'drw 0', 'dlog'])

    # T12: skips — estado != 3 y slot de imagen NULL
    ok &= run_case('draw_skips', ['init', 'dinit',
                                  'pdw 4 2', 'pdw 5 2',
                                  'gent 0 32 16 2 0',
                                  'gimg 0 1',
                                  'gopt 0',
                                  'env 0 0 0 0 480 320 0',
                                  'create 100 200 0 0 0',
                                  'spb 0 0 0 3', 'spb 0 1 0 3',
                                  'sp 0 0 0x1c 0', 'sp 0 1 0x1c 0',
                                  'sp 0 0 4 110', 'sp 0 0 8 210',
                                  'sp 0 1 4 120', 'sp 0 1 8 220',
                                  'sp 0 0 0x20 5', 'sp 0 1 0x20 5',
                                  'sp 0 0 0x24 100', 'sp 0 1 0x24 90',
                                  'spb 0 0 0 2',
                                  'drw 0', 'dlog',
                                  'spb 0 0 0 3',
                                  'drw 0', 'dlog',
                                  'gimg 0 0',
                                  'drw 0', 'dlog',
                                  'gimg 0 1',
                                  'drw 0', 'dlog'])

    # T13: matematica — resto de idivmod (incl. timer negativo), p9, camara
    ok &= run_case('draw_math', ['init', 'dinit',
                                 'pdw 4 2', 'pdw 5 1',
                                 'gent 2 64 32 3 1',
                                 'gent 3 100 50 4 0',
                                 'gimg 2 1', 'gimg 3 1',
                                 'gopt 0',
                                 'env 400 300 0 0 480 320 0',
                                 'create 0 0 0 0 0',
                                 'spb 0 0 0 3',
                                 'sp 0 0 4 450', 'sp 0 0 8 350',
                                 'sp 0 0 0x24 123',
                                 'sp 0 0 0x1c 2',
                                 'sp 0 0 0x20 7',
                                 'drw 0', 'dlog',
                                 'sp 0 0 0x20 0xffffffff',
                                 'drw 0', 'dlog',
                                 'sp 0 0 0x1c 3',
                                 'sp 0 0 0x20 0xfffffff9',
                                 'drw 0', 'dlog',
                                 'sp 0 0 0x20 9',
                                 'drw 0', 'dlog'])

    # T14: multiples subs — orden AL antes que DL, saltos mezclados
    ok &= run_case('draw_subs', ['init', 'dinit',
                                 'pdw 4 2', 'pdw 5 3',
                                 'gent 0 32 16 2 1',
                                 'gent 5 20 10 7 0',
                                 'gimg 0 1', 'gimg 5 1',
                                 'gopt 0',
                                 'env 10 20 0 0 480 320 0',
                                 'create 100 200 0 0 0',
                                 'spb 0 0 0 3', 'spb 0 1 0 2',
                                 'spb 0 2 0 3',
                                 'sp 0 0 0x1c 0', 'sp 0 2 0x1c 5',
                                 'sp 0 0 4 110', 'sp 0 0 8 220',
                                 'sp 0 2 4 130', 'sp 0 2 8 240',
                                 'sp 0 0 0x20 3', 'sp 0 2 0x20 8',
                                 'sp 0 0 0x24 240', 'sp 0 2 0x24 17',
                                 'drw 0', 'dlog'])

    print('SUITE B-M5.2: %s' % ('OK' if ok else 'FALLOS'))
    return 0 if ok else 1


if __name__ == '__main__':
    sys.exit(main())
