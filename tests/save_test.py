#!/usr/bin/env python3
"""Golden de save.c unidad 1 (M8, BRAVO): primitivas writeData*
(writeDataByte @0x49404, writeDataShort @0x49428, writeDataInt @0x49470,
writeDataBoolean @0x498ec, writeDataQuickSlot @0x49458, writeDataBuff
@0x677bc, writeDataUnit @0x6a8f6, writeDataItem @0x7370c), canISave
@0x34614 y encapData @0x4cd5c (+ intToByte @0x6bdf6 inlined).
Unidad 2: readData* (@0x49a2c/@0x49a50/@0x49a94/@0x49c38/@0x49a7c/
0x677d4/0x6aace/0x737e4), decapData @0x4d4a0 y checkSaveFile @0x606d4.
Unidad 3: saveData @0x5cfb8 (base GOT r5 = 0x79eb4 ELF, ~46 slots del
pool 0x4d214-0x4d2b4 + 0x4d2b8-0x4d49c, metadata del slot, encapData y
FILE_SaveNSData @0x6c214).
El espejo recalcula TODO en Python desde el asm/pdc (independiente del C).
Compila tests/save_golden.c + port/src/save.c.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/save_golden_bin"

checks = 0


def s8(v):
    v &= 0xFF
    return v - 0x100 if v >= 0x80 else v


def s16le(b):
    v = b[0] | (b[1] << 8)
    return v - 0x10000 if v >= 0x8000 else v


def s32le(b):
    v = b[0] | (b[1] << 8) | (b[2] << 16) | (b[3] << 24)
    return v - 0x100000000 if v >= 0x80000000 else v


def le16(v):
    return bytes((v & 0xFF, (v >> 8) & 0xFF))


def le32(v):
    return bytes((v & 0xFF, (v >> 8) & 0xFF, (v >> 16) & 0xFF,
                  (v >> 24) & 0xFF))


class _LoadFail(Exception):
    pass


# saveData: tamano del CONTENIDO de cada slot GOT (orden 1:1 del asm,
# indices de refs_tbl en save_golden.c):
#   0 unit 0x1d8 | 1 b_794a4 | 2 b_79a8c | 3-10 obf (2 c/u) |
#   11-15 s16 (2 c/u) | 16-18 i32 (4 c/u) | 19 b11 0x11 | 20 b2 2 |
#   21 it70 0x70*0x6a | 22 it20 0x20*0x6a | 23 it30 0x60*0x6a |
#   24 it8 8*0x6a | 25 by62 0x62 | 26 by6 6 | 27 rec3 0x12 |
#   28 b_7958c | 29 b22 0x22 | 30 s16a7 0x14e | 31 cnt 2 | 32 cntd 0x40 |
#   33 qs8 0x50 | 34 s16a0 0x140 | 35 b1e 0x1e | 36 b_79360 | 37 b9 9 |
#   38-40 s3 (2 c/u) | 41 bl_7957c | 42 b_796c4 | 43 b_79a98 |
#   44 bl_794bc | 45 map 2
REF_SIZES = [
    0x1D8, 1, 1,
    2, 2, 2, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2,
    4, 4, 4,
    0x11, 2,
    0x70 * 0x6A, 0x20 * 0x6A, 0x60 * 0x6A, 8 * 0x6A,
    0x62, 6, 0x12, 1,
    0x22, 0x14E, 2, 0x40,
    0x50, 0x140, 0x1E, 1,
    9, 2, 2, 2,
    1, 1, 1, 1,
    2,
]

# constantes de ofuscacion de los 8 shorts (idx 3-10, asm 0x5d00e-90)
OBF_KEYS = (0x7B, 0x141, 0xDE, 0x6F, 0x14D, 0xD3, 0x138, 0x70)


class Model:
    def __init__(self):
        self.buf = bytearray(0x1000)
        self.pos = 0
        self.rand = [1, 2]
        self.cis_arr = [0] * 0x81
        self.cis_one = 0
        self.rec = bytearray(0x1D8)
        self.fexist = [0, 0, 0]
        self.rtbl = [bytearray(sz) for sz in REF_SIZES]
        self.share = 1
        self.meta = [bytearray(8), bytearray(16), bytearray(16),
                     bytearray(4), bytearray(8)]
        self.arena = bytearray(0x4E20)
        self.trace = []
        self.lx = {
            "map2": bytearray(2), "flag": bytearray(1),
            "sums": [bytearray(2) for _ in range(4)],
            "cnt70": bytearray(1), "cnt20": bytearray(1),
            "cnt30": bytearray(1), "cnt8": bytearray(1),
            "cnt22": bytearray(1),
        }
        self.file_blob = b""
        self.file_size = 0
        self.share2 = 1
        # celdas de opciones en ORDEN DE FICHERO (u423):
        # 0=vol 1=0x11c418 2=0x106749 3=0x106746 4=0x10e99a 5=0x10673e
        # 6=0x10673d 7=0x10673c 8=0x106730 9=0x10673b 10=0x10673a
        # 11=regist 12=0x11bbac 13=0x106739 14=0x106731
        self.opt_cells = bytearray(15)
        self.opt_vol = 0
        self.opt_ready = False
        self.opt_exist = 0
        self.opt_blob = b""

    def reset(self):
        self.buf = bytearray(0x1000)
        self.pos = 0

    # ---- formulas 1:1 (asm) ----
    def w_byte(self, v):
        self.buf[self.pos] = v & 0xFF
        self.pos += 1

    def w_short(self, v):
        self.buf[self.pos] = v & 0xFF
        self.buf[self.pos + 1] = (v >> 8) & 0xFF  # asrs #8 (mismo byte bajo)
        self.pos += 2

    def w_int(self, v):
        v &= 0xFFFFFFFF
        self.buf[self.pos] = v & 0xFF
        self.buf[self.pos + 1] = (v >> 8) & 0xFF
        self.buf[self.pos + 2] = (v >> 16) & 0xFF
        self.buf[self.pos + 3] = (v >> 24) & 0xFF
        self.pos += 4

    def w_bool(self, v):
        self.buf[self.pos] = 1 if v == 1 else 0  # cmp #1 @0x498fc
        self.pos += 1

    def w_qs(self, b, s):
        self.w_byte(b)
        self.w_short(s)

    def w_buff(self, b0, i4, i8):
        self.w_bool(b0)
        self.w_int(i4)
        self.w_int(i8)

    def w_item(self):
        r = self.rec
        # secuencia 1:1: short h0, short h1, byte bajo h2 (+4), short h3,
        # short h4, short h5, byte bajo h6 (+0xc), short h7, short h8,
        # byte bajo h9 (+0x12), short hA, short hB, byte bajo hC (+0x18),
        # byte crudo +0x19, byte bajo hD (+0x1a), byte crudo +0x1b,
        # byte bajo hE (+0x1c), byte crudo +0x1d, shorts hF..h14, 32 bytes.
        seq = (
            [r[0], r[1], r[2], r[3]] +          # h0, h1
            [r[4]] +                            # byte h2 low
            [r[6], r[7], r[8], r[9], r[0xA], r[0xB]] +  # h3, h4, h5
            [r[0xC]] +                          # byte h6 low
            [r[0xE], r[0xF], r[0x10], r[0x11]] +        # h7, h8
            [r[0x12]] +                         # byte h9 low
            [r[0x14], r[0x15], r[0x16], r[0x17]] +      # hA, hB
            [r[0x18], r[0x19]] +                # byte hC low, byte crudo
            [r[0x1A], r[0x1B]] +                # byte hD low, byte crudo
            [r[0x1C], r[0x1D]] +                # byte hE low, byte crudo
            [r[0x1E], r[0x1F], r[0x20], r[0x21], r[0x22], r[0x23],
             r[0x24], r[0x25], r[0x26], r[0x27], r[0x28], r[0x29]] +
            list(r[0x2A:0x4A])
        )
        for b in seq:
            self.buf[self.pos] = b
            self.pos += 1

    def w_unit(self):
        r = self.rec
        seq = []

        def s16(k):
            seq.extend([r[k * 2], r[k * 2 + 1]])

        def b(off):
            seq.append(r[off])

        def i32(off):
            seq.extend([r[off], r[off + 1], r[off + 2], r[off + 3]])

        s16(1)   # +2
        s16(2)   # +4
        b(6)
        b(7)
        s16(4)   # +8
        for off in (0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10, 0x11):
            b(off)
        i32(0x1C)
        i32(0x20)
        i32(0x24)
        i32(0x28)
        b(0x2C)
        b(0x2D)
        b(0x2E)
        s16(0x18)  # +0x30
        for k in range(0x37, 0x41):  # +0x6e..+0x80
            s16(k)
        b(0x82)
        b(0x83)
        b(0x84)
        i32(0x88)
        i32(0x8C)
        s16(0x48)  # +0x90
        s16(0x49)  # +0x92
        s16(0x4A)  # +0x94
        b(0x96)
        b(0x97)
        i32(0xC0)
        i32(0xC4)
        # buffs: 11 @0xdc, 6 @0x160, 4 @0x1a8 (stride 0xc, 9 bytes c/u)
        for base, n in ((0xDC, 0xB), (0x160, 6), (0x1A8, 4)):
            for i in range(n):
                o = base + i * 0xC
                seq.append(r[o] if r[o] == 1 else 0)  # boolean
                seq.extend([r[o + 4], r[o + 5], r[o + 6], r[o + 7]])
                seq.extend([r[o + 8], r[o + 9], r[o + 0xA], r[o + 0xB]])
        for x in seq:
            self.buf[self.pos] = x
            self.pos += 1

    # ---- unidad 2 ----
    def r_byte(self):
        v = s8(self.buf[self.pos])
        self.pos += 1
        return v

    def r_short(self):
        v = self.buf[self.pos] | (self.buf[self.pos + 1] << 8)
        if v >= 0x8000:
            v -= 0x10000
        self.pos += 2
        return v

    def r_int(self):
        v = (self.buf[self.pos] | (self.buf[self.pos + 1] << 8) |
             (self.buf[self.pos + 2] << 16) | (self.buf[self.pos + 3] << 24))
        v &= 0xFFFFFFFF
        self.pos += 4
        return v

    def r_bool(self):
        v = 1 if self.buf[self.pos] == 1 else 0
        self.pos += 1
        return v

    def r_qs(self):
        b = self.r_byte()
        h = self.r_short()
        self.rec[0] = b & 0xFF
        self.rec[2] = h & 0xFF
        self.rec[3] = (h >> 8) & 0xFF
        self.rec[6] = 0
        self.rec[7] = 0

    def r_buff(self, off):
        b = self.r_bool()
        i4 = self.r_int()
        i8 = self.r_int()
        self.rec[off] = b & 0xFF
        for k in range(4):
            self.rec[off + 4 + k] = (i4 >> (8 * k)) & 0xFF
            self.rec[off + 8 + k] = (i8 >> (8 * k)) & 0xFF

    # (id hook, offset del campo, ancho 1=s16 / 0=s8) en el ORDEN del asm
    LMY_FIELDS = ((0, 4, 1), (1, 8, 1), (2, 7, 0), (3, 6, 0), (4, 0xA, 0),
                  (5, 0xB, 0), (6, 0xC, 0), (7, 0xD, 0), (8, 0xE, 0),
                  (9, 0xF, 0), (10, 0x10, 0))

    def r_unit(self):
        r = self.rec

        def s16(off):
            v = self.r_short()
            r[off] = v & 0xFF
            r[off + 1] = (v >> 8) & 0xFF
            return v

        def b(off):
            v = self.r_byte()
            r[off] = v & 0xFF
            return v

        vals = {}
        s16(2)
        vals[4] = s16(4)
        vals[6] = b(6)
        vals[7] = b(7)
        vals[8] = s16(8)
        for off in (0xA, 0xB, 0xC, 0xD, 0xE, 0xF, 0x10):
            vals[off] = b(off)
        calls = []
        for lid, off, wide in self.LMY_FIELDS:
            v = vals[off]
            if wide and v >= 0x8000:
                v -= 0x10000
            elif not wide and v >= 0x80:
                v -= 0x100
            if v != -1:
                calls.append(lid)
        b(0x11)
        for off in (0x1C, 0x20, 0x24, 0x28):
            i = self.r_int()
            for k in range(4):
                r[off + k] = (i >> (8 * k)) & 0xFF
        for off in (0x2C, 0x2D, 0x2E):
            b(off)
        s16(0x30)
        for off in (0x6E, 0x70, 0x72, 0x74, 0x76, 0x78, 0x7A, 0x7C, 0x7E,
                    0x80):
            s16(off)
        for off in (0x82, 0x83, 0x84):
            b(off)
        for off in (0x88, 0x8C):
            i = self.r_int()
            for k in range(4):
                r[off + k] = (i >> (8 * k)) & 0xFF
        for off in (0x90, 0x92, 0x94):
            s16(off)
        for off in (0x96, 0x97):
            b(off)
        for off in (0xC0, 0xC4):
            i = self.r_int()
            for k in range(4):
                r[off + k] = (i >> (8 * k)) & 0xFF
        for base, n in ((0xDC, 0xB), (0x160, 6), (0x1A8, 4)):
            for i in range(n):
                self.r_buff(base + i * 0xC)
        return calls

    def r_item(self):
        r = self.rec

        def s16(k):
            v = self.r_short()
            r[k * 2] = v & 0xFF
            r[k * 2 + 1] = (v >> 8) & 0xFF

        def b8(off):
            r[off] = self.r_byte() & 0xFF

        s16(0)
        s16(1)
        b8(4)
        s16(3)
        s16(4)
        s16(5)
        b8(0xC)
        s16(7)
        s16(8)
        b8(0x12)
        s16(0xA)
        s16(0xB)
        for off in (0x18, 0x19, 0x1A, 0x1B, 0x1C, 0x1D):
            b8(off)
        for k in (0xF, 0x10, 0x11, 0x12, 0x13, 0x14):
            s16(k)
        for i in range(0x20):
            r[0x2A + i] = self.r_byte() & 0xFF
        r[0x49] = 0

    def decap(self, size):
        if size <= 7:
            return 0
        p = self.buf
        hi = ((p[4] | (p[5] << 8) | (p[6] << 16) | (p[7] << 24)) &
              0xFFFFFFFF)
        total = p[0] + ((hi * 0x100) & 0xFFFFFFFF)
        if total != size:
            return 0
        acc = 0
        for i in range(4, total):
            b = (p[i] ^ (i & 0xFF) ^ p[i % 3]) & 0xFF
            p[i] = b
            acc ^= b
        return 1 if p[3] == acc else 0

    def can_i_save(self):
        return 0 if self.cis_one in self.cis_arr else 1

    # ---- unidad 3: saveData @0x5cfb8 (ELF) ----
    def save_data(self, slot):
        self.trace = []
        tr = self.trace
        rt = self.rtbl
        tr.append("A 20000")               # malloc 0x4e20 @0x5cfcc
        out = bytearray(8)                 # pos = 8 @0x5cfde

        def wb(v):
            out.append(v & 0xFF)

        def ws(v):
            out.append(v & 0xFF)
            out.append((v >> 8) & 0xFF)

        def wi(v):
            v &= 0xFFFFFFFF
            out.extend(le32(v))

        def wbool(v):
            out.append(1 if v == 1 else 0)

        sc = Model()

        def ser(src, writer):
            sc.rec[0:len(src)] = src
            sc.pos = 0
            writer()
            return bytes(sc.buf[:sc.pos])

        ws(s16le(rt[45]))                  # cur_map @0x5cfe2
        out += ser(rt[0], sc.w_unit)       # writeDataUnit @0x5cfec
        wb(rt[1][0])                       # b_794a4 @0x5cff6
        wb(rt[2][0])                       # b_79a8c @0x5d002
        for k in range(8):                 # ofuscados u16+K @0x5d00e-90
            ws((rt[3 + k][0] | (rt[3 + k][1] << 8)) + OBF_KEYS[k] & 0xFFFF)
        for idx in range(11, 16):          # 5 shorts @0x5d096-d0
            ws(s16le(rt[idx]))
        wi(s32le(rt[16]) + 0xC34)          # @0x5d0d4
        wi(s32le(rt[17]) + 0x10E5)         # @0x5d0e2
        wi(s32le(rt[18]) + 0x4DA)          # @0x5d0ee
        for i in range(0x11):              # @0x5d0fc
            wbool(rt[19][i])
        wbool(rt[20][0])                   # @0x5d10c
        wbool(rt[20][1])                   # @0x5d112
        for i in range(0x70):              # items @0x5d11e
            out += ser(rt[21][i * 0x6A:(i + 1) * 0x6A], sc.w_item)
        for i in range(0x20):              # @0x5d12e
            out += ser(rt[22][i * 0x6A:(i + 1) * 0x6A], sc.w_item)
        for i in range(0x30):              # @0x5d146
            out += ser(rt[23][i * 0x6A:(i + 1) * 0x6A], sc.w_item)
        for i in range(8):                 # @0x5d160
            out += ser(rt[24][i * 0x6A:(i + 1) * 0x6A], sc.w_item)
        for i in range(0x62):              # @0x5d17e
            wb(rt[25][i])
        for i in range(6):                 # @0x5d190
            wb(rt[26][i])
        for i in range(6):                 # 6 registros de 3 @0x5d1a2
            wb(rt[27][i * 3])
            wb(rt[27][i * 3 + 1])
            wb(rt[27][i * 3 + 2])
        wb(rt[28][0])                      # @0x5d1cc
        for i in range(0x22):              # @0x5d1da
            wbool(rt[29][i])
        for i in range(0xA7):              # @0x5d1ea
            ws(s16le(rt[30][2 * i:2 * i + 2]))
        cnt = s16le(rt[31])
        ws(cnt)                            # count @0x5d204
        for i in range(cnt):               # loop @0x5d2b8
            ws(s16le(rt[32][2 * i:2 * i + 2]))
        for i in range(8):                 # quickslots @0x5d2ce
            q = rt[33][i * 0xA:i * 0xA + 4]
            wb(q[0])
            ws(s16le(q[2:4]))
        for i in range(0xA0):              # @0x5d2ea
            ws(s16le(rt[34][2 * i:2 * i + 2]))
        for i in range(0x1E):              # @0x5d304
            wbool(rt[35][i])
        wb(rt[36][0])                      # @0x5d316
        for i in range(9):                 # @0x5d324
            wbool(rt[37][i])
        ws(s16le(rt[38]))                  # @0x5d334
        ws(s16le(rt[39]))                  # @0x5d340
        ws(s16le(rt[40]))                  # @0x5d34c
        wbool(rt[41][0])                   # @0x5d35a
        wb(rt[42][0])                      # @0x5d364
        wb(rt[43][0])                      # @0x5d370
        wbool(rt[44][0])                   # @0x5d37c
        wb(1)                              # constante @0x5d386
        for i in range(0x30, 0x60):        # cola de items @0x5d38c
            out += ser(rt[23][i * 0x6A:(i + 1) * 0x6A], sc.w_item)

        # metadata del slot @0x5d39e-3e4
        u = rt[0]
        sv = s16le(u[0x90:0x92])
        self.meta[0][2 * slot:2 * slot + 2] = u[0x90:0x92]
        self.meta[1][4 * slot:4 * slot + 4] = le32(sv & 0xFFFFFFFF)
        self.meta[2][4 * slot:4 * slot + 4] = u[0x88:0x8C]
        self.meta[3][slot] = rt[1][0] & 0xFF
        self.meta[4][2 * slot:2 * slot + 2] = rt[45][0:2]

        # encapData @0x5d3f6-fc (formula de @0x4cd5c, verde en S9/S10)
        r1 = self.rand[0]
        tr.append("G %d" % r1)
        self.rand = [self.rand[1], 0]
        r2 = self.rand[0]
        tr.append("G %d" % r2)
        self.rand = [self.rand[1], 0]
        size = len(out)
        b0 = size & 0x800000FF
        if b0 & 0x80000000:
            b0 = ((b0 - 1) | 0xFFFFFF00) + 1
        out[0] = b0 & 0xFF
        out[1] = (r1 + 1) & 0xFF
        out[2] = (r2 + 1) & 0xFF
        v = (size & 0xFFFFFFFF) >> 8
        out[4] = v & 0xFF
        out[5] = (v >> 8) & 0xFF
        out[6] = (v >> 16) & 0xFF
        out[7] = (v >> 24) & 0xFF
        acc = 0
        for i in range(4, size):
            b = out[i]
            acc ^= s8(b)
            out[i] = (out[i % 3] ^ b ^ (i & 0xFF)) & 0xFF
        out[3] = acc & 0xFF

        self.arena[0:size] = out
        self.pos = size
        tr.append("S save%d %d" % (slot, size))   # FILE_SaveNSData @0x5d406
        tr.append("F")                            # MC_knlFree @0x5d40c
        tr.append("M")                            # saveGemData @0x5d410
        tr.append("H %d" % self.share)            # shareSaveData @0x5d41a
        return size

    # ---- unidad 4: loadData @0x5d9b0 (ELF) ----
    @staticmethod
    def _first_free(arr, cap, cnt):
        for i in range(cap):
            if s16le(arr[i * 0x6A:i * 0x6A + 2]) == -1:
                cnt[0] = i
                return

    def load_data(self, slot):
        self.trace = []
        tr = self.trace
        rt = self.rtbl
        lx = self.lx
        tr.append("A 20000")               # malloc+memset @0x5d9b6-c4
        blob = bytearray(0x4E20)
        blob[0:len(self.file_blob)] = self.file_blob
        tr.append("O save%d" % slot)       # sprintf+FILE_LoadNSData @0x5d9dc-ec
        m2 = Model()
        m2.buf = blob
        m2.pos = 0
        try:
            if m2.decap(self.file_size) == 0:   # @0x5d9fc
                raise _LoadFail()
            v = m2.r_short()               # @0x5da06
            lx["map2"][0:2] = le16(v & 0xFFFF)
            rt[45][0:2] = le16(v & 0xFFFF)
            lx["flag"][0] = 1
            tr.append("U")                 # getUnitFromPool @0x5da1e
            m2.rec = memoryview(rt[0])[0:0x1D8]
            for lid in m2.r_unit():        # readDataUnit @0x5da28
                tr.append("L %d" % lid)
            rt[1][0] = m2.r_byte() & 0xFF  # @0x5da34
            rt[2][0] = m2.r_byte() & 0xFF  # @0x5d03e
            for k in range(4):             # 4 pares des-ofuscados
                a = (m2.r_short() - OBF_KEYS[2 * k]) & 0xFFFF
                rt[3 + 2 * k][0:2] = le16(a)
                if a > 0x190:
                    raise _LoadFail()
                b = (m2.r_short() - OBF_KEYS[2 * k + 1]) & 0xFFFF
                rt[4 + 2 * k][0:2] = le16(b)
                if b > 0x3E7:
                    raise _LoadFail()
                lx["sums"][k][0:2] = le16((a + b) & 0xFFFF)
            for idx in range(11, 16):      # 5 shorts @0x5db3c-6c
                rt[idx][0:2] = le16(m2.r_short() & 0xFFFF)
            for idx, k, lim in ((16, -0xC34, 0x1869F),
                                (17, -0x10E5, 0x1869F),
                                (18, -0x4DA, 0x77359400)):
                val = (m2.r_int() + k) & 0xFFFFFFFF
                rt[idx][0:4] = le32(val)
                if val > lim:
                    raise _LoadFail()
            for i in range(0x11):          # @0x5dbd2-e0
                rt[19][i] = m2.r_bool()
            rt[20][0] = m2.r_bool()        # @0x5dbe2
            rt[20][1] = m2.r_bool()        # @0x5dbec
            lx["cnt70"][0] = 0x70          # @0x5dbf4
            for i in range(0x70):          # items @0x5dc04
                m2.rec = memoryview(rt[21])[i * 0x6A:(i + 1) * 0x6A]
                m2.r_item()
            self._first_free(rt[21], 0x70, lx["cnt70"])
            lx["cnt20"][0] = 0x20          # @0x5dc34
            for i in range(0x20):          # @0x5dc44
                m2.rec = memoryview(rt[22])[i * 0x6A:(i + 1) * 0x6A]
                m2.r_item()
            self._first_free(rt[22], 0x20, lx["cnt20"])
            lx["cnt30"][0] = 0x30          # @0x5dc72
            for i in range(0x30):          # @0x5dc84
                m2.rec = memoryview(rt[23])[i * 0x6A:(i + 1) * 0x6A]
                m2.r_item()
            self._first_free(rt[23], 0x30, lx["cnt30"])
            f1c = s32le(rt[0][0x1C:0x20])  # salva +0x1c/20/24/28 @0x5dd70
            f20 = s32le(rt[0][0x20:0x24])
            f24 = s32le(rt[0][0x24:0x28])
            f28 = s32le(rt[0][0x28:0x2C])
            lx["cnt8"][0] = 8              # @0x5dd86
            for i in range(8):             # equipados + wearItemWithData
                m2.rec = memoryview(rt[24])[i * 0x6A:(i + 1) * 0x6A]
                m2.r_item()
                iid = s16le(rt[24][i * 0x6A:i * 0x6A + 2])
                if iid >= 0:
                    tr.append("E %d %d" % (i, iid))  # @0x5ddbc
            self._first_free(rt[24], 8, lx["cnt8"])
            for i in range(0x62):          # @0x5dde4
                rt[25][i] = m2.r_byte() & 0xFF
            for i in range(6):             # @0x5ddf4
                rt[26][i] = m2.r_byte() & 0xFF
            for i in range(6):             # 6 registros de 3
                rt[27][i * 3] = m2.r_byte() & 0xFF
                rt[27][i * 3 + 1] = m2.r_byte() & 0xFF
                rt[27][i * 3 + 2] = m2.r_byte() & 0xFF
            rt[28][0] = m2.r_byte() & 0xFF  # @0x5de26
            if s32le(rt[0][0x1C:0x20]) < f1c and \
                    f20 == s32le(rt[0][0x20:0x24]):
                rt[0][0x1C:0x20] = le32(f1c & 0xFFFFFFFF)  # @0x5de48
            if s32le(rt[0][0x24:0x28]) < f24 and \
                    f28 == s32le(rt[0][0x28:0x2C]):
                rt[0][0x24:0x28] = le32(f24 & 0xFFFFFFFF)  # @0x5de5a
            lx["cnt22"][0] = 0             # @0x5de5e
            for i in range(0x22):          # @0x5de64
                v = m2.r_bool()
                rt[29][i] = v
                if v != 0:
                    lx["cnt22"][0] += 1
            for i in range(0xA7):          # @0x5de7e
                rt[30][2 * i:2 * i + 2] = le16(m2.r_short() & 0xFFFF)
            cnt = m2.r_short()             # count @0x5de94
            rt[31][0:2] = le16(cnt & 0xFFFF)
            for i in range(cnt):           # @0x5dea2
                rt[32][2 * i:2 * i + 2] = le16(m2.r_short() & 0xFFFF)
            for i in range(8):             # quickslots @0x5deb8
                m2.rec = memoryview(rt[33])[i * 0xA:(i + 1) * 0xA]
                m2.r_qs()
                tr.append("Q %d" % i)      # resetSlotSum @0x5ded4
            for i in range(0xA0):          # @0x5dedc
                rt[34][2 * i:2 * i + 2] = le16(m2.r_short() & 0xFFFF)
            for i in range(0x1E):          # @0x5def2
                rt[35][i] = m2.r_bool()
            rt[36][0] = m2.r_byte() & 0xFF  # @0x5df04
            for i in range(9):             # @0x5df10
                rt[37][i] = m2.r_bool()
            rt[38][0:2] = le16(m2.r_short() & 0xFFFF)  # @0x5df20
            rt[39][0:2] = le16(m2.r_short() & 0xFFFF)  # @0x5df2a
            rt[40][0:2] = le16(m2.r_short() & 0xFFFF)  # @0x5df34
            rt[41][0] = m2.r_bool()        # @0x5df3e
            rt[42][0] = m2.r_byte() & 0xFF  # @0x5df48
            rt[43][0] = m2.r_byte() & 0xFF  # @0x5df52
            rt[44][0] = m2.r_bool()        # @0x5df5c
            v = m2.r_byte()                # @0x5df66
            if v == 1:                     # cmp #1 @0x5df6a
                lx["cnt30"][0] = 0x60      # @0x5df6e
                for i in range(0x30, 0x60):  # cola @0x5df7e
                    m2.rec = memoryview(rt[23])[i * 0x6A:(i + 1) * 0x6A]
                    m2.r_item()
                self._first_free(rt[23], 0x60, lx["cnt30"])
        except _LoadFail:
            tr.append("S 1")               # setGamePlayStatus(1) @0x5dbc0
            tr.append("T 24")              # setGameStatusGameMenu(0x18)
            tr.append("F")                 # MC_knlFree @0x5dbca
            self.pos = 8 + m2.pos
            return 0
        tr.append("M")                     # resetMyStat @0x5dfae
        tr.append("F")                     # MC_knlFree @0x5dfb6
        tr.append("J")                     # loadGemDataFromFile @0x5dfbc
        tr.append("H %d" % self.share2)    # shareLoadData @0x5dfc0
        self.pos = 8 + m2.pos
        return 1 if self.share2 != 0 else 0

    def encap(self, size):
        b0 = size & 0x800000FF
        if b0 & 0x80000000:
            b0 = ((b0 - 1) | 0xFFFFFF00) + 1
        p = self.buf
        p[0] = b0 & 0xFF
        r1 = self.rand[0]
        r2 = self.rand[1]
        p[1] = (r1 + 1) & 0xFF
        p[2] = (r2 + 1) & 0xFF
        v = (size & 0xFFFFFFFF) >> 8
        v &= 0xFFFFFFFF
        p[4] = v & 0xFF
        p[5] = (v >> 8) & 0xFF
        p[6] = (v >> 16) & 0xFF
        p[7] = (v >> 24) & 0xFF
        acc = 0
        for i in range(4, size):
            b = p[i]
            acc ^= s8(b)
            p[i] = (p[i % 3] ^ b ^ (i & 0xFF)) & 0xFF
        p[3] = acc & 0xFF


def hexs(data, n):
    return "D " + " ".join("%02x" % b for b in data[:n])


def run_script(m, script):
    """Alimenta el driver y genera la salida esperada con el modelo."""
    expected = []
    for parts in script:
        cmd = parts[0]
        if cmd == "init":
            m.reset()
        elif cmd == "pos":
            m.pos = int(parts[1])
        elif cmd == "setb":
            m.buf[int(parts[1])] = int(parts[2]) & 0xFF
        elif cmd == "byte":
            m.w_byte(int(parts[1]))
            expected.append("P %d" % m.pos)
        elif cmd == "short":
            m.w_short(int(parts[1]))
            expected.append("P %d" % m.pos)
        elif cmd == "int":
            m.w_int(int(parts[1]))
            expected.append("P %d" % m.pos)
        elif cmd == "bool":
            m.w_bool(int(parts[1]))
            expected.append("P %d" % m.pos)
        elif cmd == "qs":
            m.w_qs(int(parts[1]), int(parts[2]))
            expected.append("P %d" % m.pos)
        elif cmd == "buff":
            m.w_buff(int(parts[1]), int(parts[2]), int(parts[3]))
            expected.append("P %d" % m.pos)
        elif cmd == "recitem":
            off = int(parts[1])
            blob = bytes.fromhex(parts[2])
            m.rec[off:off + len(blob)] = blob
        elif cmd == "recunit":
            off = int(parts[1])
            blob = bytes.fromhex(parts[2])
            m.rec[off:off + len(blob)] = blob
        elif cmd == "item":
            m.w_item()
            expected.append("P %d" % m.pos)
        elif cmd == "unit":
            m.w_unit()
            expected.append("P %d" % m.pos)
        elif cmd == "cisset":
            m.cis_arr[int(parts[1])] = int(parts[2]) & 0xFFFF
            if m.cis_arr[int(parts[1])] >= 0x8000:
                m.cis_arr[int(parts[1])] -= 0x10000
        elif cmd == "cisone":
            v = int(parts[1]) & 0xFFFF
            m.cis_one = v - 0x10000 if v >= 0x8000 else v
        elif cmd == "cis":
            expected.append("R %d" % m.can_i_save())
        elif cmd == "rand":
            m.rand = [int(parts[1]), int(parts[2])]
        elif cmd == "encap":
            size = int(parts[1])
            expected.append("G %d" % m.rand[0])
            expected.append("G %d" % m.rand[1])
            m.encap(size)
            expected.append(hexs(m.buf, size))
        elif cmd == "dump":
            expected.append(hexs(m.buf, int(parts[1])))
        elif cmd == "recdump":
            expected.append(hexs(m.rec, int(parts[1])))
        elif cmd == "rbyte":
            expected.append("R %d" % m.r_byte())
        elif cmd == "rshort":
            expected.append("R %d" % m.r_short())
        elif cmd == "rint":
            expected.append("R %d" % m.r_int())
        elif cmd == "rbool":
            expected.append("R %d" % m.r_bool())
        elif cmd == "rqs":
            m.r_qs()
            expected.append("P %d" % m.pos)
        elif cmd == "rbuff":
            m.r_buff(int(parts[1]))
            expected.append("P %d" % m.pos)
        elif cmd == "ritem":
            m.r_item()
            expected.append("P %d" % m.pos)
        elif cmd == "runit":
            for lid in m.r_unit():
                expected.append("L %d" % lid)
            expected.append("P %d" % m.pos)
        elif cmd == "decap":
            size = int(parts[1])
            expected.append("R %d" % m.decap(size))
            expected.append(hexs(m.buf, size))
        elif cmd == "fexist":
            m.fexist = [int(parts[1]), int(parts[2]), int(parts[3])]
        elif cmd == "csf":
            expected.append("R %d" % (1 if any(m.fexist) else 0))
        elif cmd == "rpat":
            idx = int(parts[1])
            mult = int(parts[2])
            add = int(parts[3])
            ln = min(int(parts[4]), len(m.rtbl[idx]))
            for i in range(ln):
                m.rtbl[idx][i] = (mult * i + add) & 0xFF
        elif cmd == "share":
            m.share = int(parts[1])
        elif cmd == "sd":
            m.save_data(int(parts[1]))
            expected.extend(m.trace)
            expected.append("P %d" % m.pos)
        elif cmd == "adump":
            expected.append(hexs(m.arena, m.pos))
        elif cmd == "metadump":
            for mbuf, n in ((m.meta[0], 8), (m.meta[1], 16), (m.meta[2], 16),
                            (m.meta[3], 4), (m.meta[4], 8)):
                expected.append(hexs(mbuf, n))
        elif cmd == "sdfile":
            with open(parts[1], "wb") as f:
                f.write(bytes(m.arena[:m.pos]))
            expected.append("W %d" % m.pos)
        elif cmd == "ldfile":
            with open(parts[1], "rb") as f:
                m.file_blob = f.read()
            m.file_size = len(m.file_blob)
        elif cmd == "fsize":
            m.file_size = int(parts[1])
        elif cmd == "fset":
            o = int(parts[1])
            m.file_blob = (m.file_blob[:o] +
                           bytes((int(parts[2]) & 0xFF,)) +
                           m.file_blob[o + 1:])
        elif cmd == "uset":
            m.rtbl[0][int(parts[1])] = int(parts[2]) & 0xFF
        elif cmd == "share2":
            m.share2 = int(parts[1])
        elif cmd == "ld":
            ret = m.load_data(int(parts[1]))
            expected.extend(m.trace)
            expected.append("V %d" % ret)
            expected.append("P %d" % m.pos)
        elif cmd == "ldump":
            expected.append(hexs(m.lx["map2"], 2))
            expected.append(hexs(m.lx["flag"], 1))
            for s in m.lx["sums"]:
                expected.append(hexs(s, 2))
            for k in ("cnt70", "cnt20", "cnt30", "cnt8", "cnt22"):
                expected.append(hexs(m.lx[k], 1))
        elif cmd == "optinit":
            m.opt_cells = bytearray(15)
            m.opt_vol = 0
            m.opt_ready = True
        elif cmd == "optexist":
            m.opt_exist = int(parts[1])
        elif cmd == "optset":
            cell = int(parts[1])
            raw = int(parts[2])
            if cell == 0:
                v = raw & 0xFFFFFFFF
                m.opt_vol = v - 0x100000000 if v >= 0x80000000 else v
            else:
                m.opt_cells[cell] = raw & 0xFF
        elif cmd == "optfile":
            m.opt_blob = bytes(m.buf)
        elif cmd == "opt":
            if not m.opt_ready:
                raise ValueError("opt sin optinit")
            expected.extend(mirror_opt_save(m))
            expected.append("P %d" % m.pos)
        elif cmd == "optload":
            if not m.opt_ready:
                raise ValueError("opt sin optinit")
            if m.opt_exist:
                expected.extend(mirror_opt_load_exist(m))
            else:
                # rama no-existe (fsIsExist != 0): bl saveOption
                # @0x4f1b6 con los defaults ya instalados
                expected.extend(mirror_opt_save(m))
            expected.append("P %d" % m.pos)
        elif cmd == "optget":
            cell = int(parts[1])
            if cell == 0:
                expected.append("V %d" % m.opt_vol)
            else:
                expected.append("V %d" % m.opt_cells[cell])
        elif cmd == "optdump":
            expected.append("D " + "".join("%02x" % b for b in m.buf[:int(parts[1])]))
        else:
            raise ValueError(cmd)
    return expected


def scenario(name, script):
    global checks
    m = Model()
    expected = run_script(m, script)
    stdin = "\n".join(" ".join(str(x) for x in parts) for parts in script) + "\n"
    out = subprocess.run([BIN], input=stdin, capture_output=True, text=True)
    if out.returncode != 0:
        print("FALLO %s: exit %d\n%s" % (name, out.returncode, out.stderr))
        return False
    got = out.stdout.strip().split("\n")
    exp = [e for e in expected]
    if got != exp:
        print("FALLO %s:" % name)
        for i, (g, e) in enumerate(zip(got, exp)):
            if g != e:
                print("  linea %d: got %r exp %r" % (i, g, e))
        if len(got) != len(exp):
            print("  len got %d exp %d" % (len(got), len(exp)))
        return False
    checks += len(exp)
    return True


def mirror_opt_save(m):
    """saveOption @0x49914: orden REAL intercalado (u423), 18 bytes.

    c: 1=0x11c418 2=0x106749 3=0x106746 4=0x10e99a 5=0x10673e
    6=0x10673d 7=0x10673c 8=0x106730 9=0x10673b 10=0x10673a
    11=regist(getter) 12=0x11bbac 13=0x106739 14=0x106731.
    wrBool quirk ==1; wrByte guarda el byte bajo del (s8)."""
    c = m.opt_cells
    v = m.opt_vol & 0xFFFFFFFF
    out = bytearray()
    out.append(v & 0xFF)
    out.append((v >> 8) & 0xFF)          # asrs #8 @0x4948a
    out.append((v >> 16) & 0xFF)         # asrs #0x10 @0x49494
    out.append((v >> 24) & 0xFF)         # lsrs #0x18 @0x4949c
    out.append(1 if c[1] == 1 else 0)    # wrBool @0x49940
    out.append(c[2] & 0xFF)              # wrByte @0x4994c
    out.append(c[3] & 0xFF)              # wrByte @0x49958
    out.append(c[4] & 0xFF)              # wrByte @0x49964
    out.append(1 if c[5] == 1 else 0)    # wrBool @0x4996e
    out.append(1 if c[6] == 1 else 0)    # wrBool @0x49978
    out.append(1 if c[7] == 1 else 0)    # wrBool @0x49982
    out.append(c[8] & 0xFF)              # wrByte @0x4998e
    out.append(1 if c[9] == 1 else 0)    # wrBool @0x49998
    out.append(1 if c[10] == 1 else 0)   # wrBool @0x499a2
    out.append(1 if c[11] == 1 else 0)   # wrBool(getter) @0x499a6+aa
    out.append(1 if c[12] == 1 else 0)   # wrBool @0x499b4
    out.append(1 if c[13] == 1 else 0)   # wrBool @0x499be
    out.append(c[14] & 0xFF)             # wrByte @0x499ca
    start = m.pos
    m.buf[start:start + len(out)] = out
    m.pos = start + len(out)
    return ["S option %d" % m.pos]


def mirror_opt_load_exist(m):
    """loadOption @0x4f0d4 rama existe: lectura en el orden de
    saveOption; hooks sound/speed/regist scripteados como el golden."""
    # scripted_file_load copia file_size bytes (FILE_LoadNSData 1:1);
    # el resto de buf se conserva
    m.buf[0:len(m.opt_blob)] = m.opt_blob
    m.pos = 0
    exp = ["O option"]
    v = (s8(m.buf[3]) << 24) | m.buf[0] | (m.buf[1] << 8) | (m.buf[2] << 16)
    v &= 0xFFFFFFFF
    m.opt_vol = v - 0x100000000 if v >= 0x80000000 else v
    m.pos = 4
    exp.append("N sound")                # soundSetting @0x4f122
    c = m.opt_cells
    c[1] = 1 if m.buf[4] == 1 else 0     # @0x4f118
    c[2] = m.buf[5]                      # @0x4f126
    c[3] = m.buf[6]                      # @0x4f130
    sp = s8(m.buf[6])                    # 0x106746 (mismo byte)
    c[4] = m.buf[7]                      # 0x10e99a @0x4f142
    if sp > 0:
        exp.append("G %d" % sp)          # setGameSpeed @0x4f13e
    c[5] = 1 if m.buf[8] == 1 else 0     # @0x4f14c
    c[6] = 1 if m.buf[9] == 1 else 0     # @0x4f156
    c[7] = 1 if m.buf[10] == 1 else 0    # @0x4f160
    c[8] = m.buf[11]                     # @0x4f16a
    c[9] = 1 if m.buf[12] == 1 else 0    # @0x4f174
    c[10] = 1 if m.buf[13] == 1 else 0   # @0x4f17e
    rv = 1 if m.buf[14] == 1 else 0      # @0x4f188
    c[11] = rv
    exp.append("R %d" % rv)              # setRegistExperience @0x4f18c
    c[12] = 1 if m.buf[15] == 1 else 0   # @0x4f190
    c[13] = 1 if m.buf[16] == 1 else 0   # @0x4f19a
    c[14] = m.buf[17]                    # @0x4f1a4
    m.pos = 18
    return exp


def main():
    if not os.path.exists(BIN) or os.environ.get("FORCE_BUILD"):
        cc = subprocess.run(
            ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
             os.path.join(ROOT, "tests", "save_golden.c"),
             os.path.join(SRC, "save.c"), "-o", BIN],
            capture_output=True, text=True)
        if cc.returncode != 0:
            print(cc.stderr)
            return 1
        if cc.stderr.strip():
            print("WARNINGS:\n" + cc.stderr)
            return 1

    ok = True

    # S1: writeDataByte (truncamientos y negativos)
    ok &= scenario("S1 byte", [
        ["init"],
        ["byte", "0"], ["byte", "127"], ["byte", "255"],
        ["byte", "256"], ["byte", "-1"], ["byte", "128"],
        ["dump", "6"],
        ["init"], ["pos", "4090"], ["byte", "7"], ["dump", "10"],
    ])

    # S2: writeDataShort / writeDataInt
    ok &= scenario("S2 short/int", [
        ["init"],
        ["short", "0"], ["short", "4660"], ["short", "-2"], ["short", "32768"],
        ["int", "3735928559"], ["int", "1"], ["int", "-1"],
        ["dump", "20"],
    ])

    # S3: writeDataBoolean (quirk: solo 1 -> 1)
    ok &= scenario("S3 bool", [
        ["init"],
        ["bool", "1"], ["bool", "0"], ["bool", "2"], ["bool", "255"],
        ["bool", "-1"],
        ["dump", "5"],
    ])

    # S4: writeDataQuickSlot
    ok &= scenario("S4 quickslot", [
        ["init"],
        ["qs", "-3", "4660"], ["qs", "127", "-32768"], ["qs", "0", "0"],
        ["dump", "9"],
    ])

    # S5: writeDataBuff
    ok &= scenario("S5 buff", [
        ["init"],
        ["buff", "1", "287454020", "-456"],
        ["buff", "0", "0", "2147483647"],
        ["buff", "2", "-1", "-2147483648"],
        ["dump", "27"],
    ])

    # S6: writeDataItem (record 0x6a con patron)
    rec_blob = "".join("%02x" % ((i * 37 + 11) & 0xFF) for i in range(0x6A))
    ok &= scenario("S6 item", [
        ["init"],
        ["recitem", "0", rec_blob],
        ["item"],
        ["dump", "71"],
        ["recitem", "1", "ff"],
        ["init"], ["item"], ["dump", "71"],
    ])

    # S7: writeDataUnit (record 0x1d8 con patron)
    unit_blob = "".join("%02x" % ((i * 53 + 7) & 0xFF) for i in range(0x1D8))
    ok &= scenario("S7 unit", [
        ["init"],
        ["recunit", "0", unit_blob],
        ["unit"],
        ["dump", "273"],
        ["init"], ["unit"], ["dump", "273"],
    ])

    # S8: canISave
    ok &= scenario("S8 canISave", [
        ["cisone", "5"], ["cisset", "0", "5"], ["cis"],
        ["cisset", "0", "0"], ["cis"],
        ["cisset", "128", "5"], ["cis"],
        ["cisone", "6"], ["cis"],
        ["cisset", "80", "-1"], ["cisone", "-1"], ["cis"],
        ["cisone", "-32768"], ["cisset", "81", "32768"], ["cis"],
    ])

    # S9: encapData (16 bytes, patron con bit alto)
    pat = "".join("%02x" % ((0x80 + i) & 0xFF) for i in range(16))
    ok &= scenario("S9 encap", [
        ["init"],
        ["setb", "0", "170"], ["setb", "1", "187"], ["setb", "2", "204"],
        ["setb", "3", "221"], ["setb", "4", "238"], ["setb", "5", "0"],
        ["setb", "6", "127"], ["setb", "7", "128"], ["setb", "8", "255"],
        ["setb", "9", "1"], ["setb", "10", "64"], ["setb", "11", "32"],
        ["setb", "12", "16"], ["setb", "13", "8"], ["setb", "14", "4"],
        ["setb", "15", "2"],
        ["rand", "65", "127"],
        ["encap", "16"],
        ["rand", "0", "126"],
        ["encap", "16"],
    ])

    # S10: encapData borde (size 4: sin loop; size 12 con overflow de acc)
    ok &= scenario("S10 encap edge", [
        ["init"],
        ["rand", "1", "2"],
        ["encap", "4"],
        ["init"],
        ["setb", "4", "255"], ["setb", "5", "128"], ["setb", "6", "129"],
        ["setb", "7", "127"], ["setb", "8", "0"], ["setb", "9", "1"],
        ["setb", "10", "254"], ["setb", "11", "2"],
        ["rand", "127", "1"],
        ["encap", "12"],
    ])

    # S11: readData byte/short/int/bool (roundtrip de S1/S2)
    ok &= scenario("S11 read primitives", [
        ["init"],
        ["byte", "7"], ["byte", "200"], ["short", "4660"],
        ["short", "-2"], ["int", "3735928559"], ["int", "1"],
        ["bool", "1"], ["bool", "2"],
        ["pos", "0"],
        ["rbyte"], ["rbyte"], ["rshort"], ["rshort"],
        ["rint"], ["rint"], ["rbool"], ["rbool"],
    ])

    # S12: readDataQuickSlot + readDataBuff
    ok &= scenario("S12 read qs/buff", [
        ["init"],
        ["qs", "-3", "4660"],
        ["pos", "0"], ["rqs"], ["recdump", "8"],
        ["buff", "1", "287454020", "-456"],
        ["pos", "3"], ["rbuff", "32"], ["recdump", "40"],
    ])

    # S13: writeDataItem -> readDataItem roundtrip + re-encode
    rec_blob = "".join("%02x" % ((i * 37 + 11) & 0xFF) for i in range(0x6A))
    ok &= scenario("S13 item roundtrip", [
        ["init"],
        ["recitem", "0", rec_blob],
        ["item"],
        ["pos", "0"],
        ["recitem", "0", "00" * 0x6A],
        ["ritem"], ["recdump", "74"],
        ["pos", "0"],
        ["item"], ["dump", "71"],
    ])

    # S14: writeDataUnit -> readDataUnit roundtrip (con hooks loadMy)
    unit_blob = "".join("%02x" % ((i * 53 + 7) & 0xFF) for i in range(0x1D8))
    ok &= scenario("S14 unit roundtrip", [
        ["init"],
        ["recunit", "0", unit_blob],
        ["unit"],
        ["pos", "0"],
        ["recunit", "0", "00" * 0x1D8],
        ["runit"], ["recdump", "16"],
        ["pos", "0"],
        ["unit"], ["dump", "32"],
        # todos los campos de capa a -1: sin hooks L
        ["init"],
        ["recunit", "4", "ffff"], ["recunit", "6", "ffffffffffff"],
        ["recunit", "8", "ffff"],
        ["recunit", "10", "ffffffffffffffffff"],
        ["unit"], ["pos", "0"], ["runit"],
    ])

    # S15: encap -> decap roundtrip + corrupcion + size corto
    ok &= scenario("S15 decap", [
        ["init"],
        ["setb", "4", "1"], ["setb", "5", "2"], ["setb", "6", "3"],
        ["setb", "7", "4"], ["setb", "8", "5"], ["setb", "9", "6"],
        ["setb", "10", "7"], ["setb", "11", "8"],
        ["rand", "9", "77"],
        ["encap", "12"],
        ["decap", "12"],
        # size < 8
        ["init"],
        ["decap", "4"],
        # checksum invalido: corromper p[3]
        ["init"],
        ["setb", "4", "1"], ["setb", "5", "2"], ["setb", "6", "3"],
        ["rand", "5", "50"],
        ["encap", "8"],
        ["setb", "3", "0"],
        ["decap", "8"],
    ])

    # S16: checkSaveFile
    ok &= scenario("S16 checkSaveFile", [
        ["fexist", "0", "0", "0"], ["csf"],
        ["fexist", "0", "1", "0"], ["csf"],
        ["fexist", "1", "0", "0"], ["csf"],
        ["fexist", "0", "0", "1"], ["csf"],
        ["fexist", "1", "1", "1"], ["csf"],
    ])

    # S17: saveData slot 1 - TODOS los refs con patron, count = 3
    # (rpat 31 con len 1: bytes [3,0] -> count LE 3, dentro de cntd 0x40)
    pat17 = [["init"]]
    pats = {
        0: (53, 7), 1: (1, 1), 2: (2, 2), 3: (5, 11), 4: (7, 13),
        5: (9, 15), 6: (11, 17), 7: (13, 19), 8: (15, 21), 9: (17, 23),
        10: (19, 25), 11: (21, 27), 12: (23, 29), 13: (25, 31),
        14: (27, 33), 15: (29, 35), 16: (31, 37), 17: (33, 39),
        18: (35, 41), 19: (1, 1), 20: (3, 1), 21: (7, 11), 22: (5, 3),
        23: (13, 9), 24: (29, 2), 25: (11, 4), 26: (17, 6), 27: (23, 8),
        28: (1, 1), 29: (19, 1), 30: (7, 3), 31: (0, 3), 32: (5, 1),
        33: (13, 2), 34: (3, 7), 35: (21, 5), 36: (1, 2), 37: (31, 4),
        38: (6, 1), 39: (6, 2), 40: (6, 3), 41: (1, 1), 42: (1, 3),
        43: (1, 5), 44: (1, 7), 45: (4, 2),
    }
    for idx in sorted(pats):
        mult, add = pats[idx]
        ln = 1 if idx == 31 else REF_SIZES[idx]
        pat17.append(["rpat", str(idx), str(mult), str(add), str(ln)])
    pat17 += [
        ["rand", "9", "77"],
        ["sd", "1"],
        ["adump"],
        ["metadump"],
    ]
    ok &= scenario("S17 saveData", pat17)

    # S18: saveData slot 0 - patron parcial (resto a 0), share 0,
    # count = 2 con datos negativos (0xffff)
    ok &= scenario("S18 saveData slot 0", [
        ["init"],
        ["rpat", "0", "53", "7", "480"],
        ["rpat", "19", "0", "1", "17"],
        ["rpat", "21", "1", "1", "4420"],
        ["rpat", "31", "0", "2", "1"],
        ["rpat", "32", "255", "0", "4"],
        ["rpat", "33", "1", "128", "80"],
        ["rpat", "45", "0", "0", "2"],
        ["rand", "5", "66"],
        ["share", "0"],
        ["sd", "0"],
        ["metadump"],
    ])

    # S19: saveData slot 2 - count = 0, dos sd seguidos (metadata del
    # slot 2 se sobreescribe; arena persiste)
    ok &= scenario("S19 saveData slot 2", [
        ["init"],
        ["rpat", "0", "11", "3", "480"],
        ["rpat", "31", "0", "0", "2"],
        ["rand", "3", "200"],
        ["sd", "2"],
        ["metadump"],
        ["rpat", "0", "29", "5", "480"],
        ["rpat", "1", "0", "7", "1"],
        ["rand", "8", "9"],
        ["sd", "2"],
        ["metadump"],
        ["adump"],
    ])

    # S20: roundtrip completo save -> load -> save (mismo rand): el
    # segundo fichero debe ser IDENTICO al primero. Items a 0 (el quirk
    # it[0x49]=0 de readDataItem pisa el ultimo byte; con patron no
    # lineal a 0 el roundtrip de items no es identidad). Guardas de
    # load respetadas: obf pares primeros <= 0x190 (len 1), segundos
    # <= 0x3e7, ints <= 0x1869f (len 2).
    pat20 = [["init"]]
    pats20 = {
        0: (53, 7), 1: (1, 1), 2: (2, 2), 3: (0, 100), 4: (0, 3),
        5: (0, 101), 6: (0, 4), 7: (0, 102), 8: (0, 5), 9: (0, 103),
        10: (0, 6), 11: (21, 27), 12: (23, 29), 13: (25, 31),
        14: (27, 33), 15: (29, 35), 16: (1, 5), 17: (1, 7), 18: (1, 9),
        19: (1, 1), 20: (3, 1), 25: (11, 4), 26: (17, 6), 27: (23, 8),
        28: (1, 1), 29: (19, 1), 30: (7, 3), 31: (0, 3), 32: (5, 1),
        33: (13, 2), 34: (3, 7), 35: (21, 5), 36: (1, 2), 37: (31, 4),
        38: (6, 1), 39: (6, 2), 40: (6, 3), 41: (1, 1), 42: (1, 3),
        43: (1, 5), 44: (1, 7), 45: (4, 2),
    }
    for idx in sorted(pats20):
        mult, add = pats20[idx]
        ln = 1 if idx == 31 else REF_SIZES[idx]
        pat20.append(["rpat", str(idx), str(mult), str(add), str(ln)])
    pat20 += [
        ["rand", "9", "77"],
        ["sd", "1"],
        ["adump"],
        ["sdfile", "/tmp/s20.bin"],
        ["ldfile", "/tmp/s20.bin"],
        ["ld", "1"],
        ["ldump"],
        ["rand", "9", "77"],
        ["sd", "1"],
        ["adump"],
    ]
    ok &= scenario("S20 load roundtrip", pat20)

    # S21: decap falla (fsize no cuadra con la cabecera) ->
    # setGamePlayStatus(1) + setGameStatusGameMenu(0x18) + free, ret 0
    ok &= scenario("S21 load decap fail", [
        ["init"],
        ["rpat", "0", "53", "7", "480"],
        ["rand", "5", "66"],
        ["sd", "1"],
        ["sdfile", "/tmp/s21.bin"],
        ["ldfile", "/tmp/s21.bin"],
        ["fsize", "100"],
        ["ld", "1"],
    ])

    # S22: guarda del primer obfuscado falla (0x191 > 0x190) tras
    # consumir mapa+unidad+2 bytes+1 short (pos = 287)
    ok &= scenario("S22 load guard fail", [
        ["init"],
        ["rpat", "0", "53", "7", "480"],
        ["rpat", "3", "256", "145", "2"],
        ["rand", "3", "200"],
        ["sd", "1"],
        ["sdfile", "/tmp/s22.bin"],
        ["ldfile", "/tmp/s22.bin"],
        ["ld", "1"],
    ])

    # S23: byte de cola != 1 (fset en el offset del writeDataByte(1),
    # 15429 con count = 0) -> cola 0x30..0x5f omitida; primer slot
    # libre hallado en el item 0 (id -1) -> cnt30 = 0
    ok &= scenario("S23 load no cola", [
        ["init"],
        ["rpat", "0", "53", "7", "480"],
        ["rpat", "3", "0", "100", "1"], ["rpat", "4", "0", "3", "2"],
        ["rpat", "5", "0", "101", "1"], ["rpat", "6", "0", "4", "2"],
        ["rpat", "7", "0", "102", "1"], ["rpat", "8", "0", "5", "2"],
        ["rpat", "9", "0", "103", "1"], ["rpat", "10", "0", "6", "2"],
        ["rpat", "16", "1", "5", "2"], ["rpat", "17", "1", "7", "2"],
        ["rpat", "18", "1", "9", "2"],
        ["rpat", "23", "0", "255", "2"],
        ["rpat", "24", "29", "2", "544"],
        ["rpat", "31", "0", "0", "2"],
        ["rand", "6", "55"],
        ["sd", "1"],
        ["sdfile", "/tmp/s23.bin"],
        ["ldfile", "/tmp/s23.bin"],
        ["fset", "15429", "0"],
        ["ld", "1"],
        ["ldump"],
    ])

    # S24: restore condicional del unit: saved +0x1c (0x7fffffff via
    # uset) > stream +0x1c y saved +0x20 == actual -> +0x1c restaurado;
    # el segundo save escribe ff ff ff 7f en el offset 0x2a del stream
    ok &= scenario("S24 load unit restore", [
        ["init"],
        ["rpat", "0", "53", "7", "480"],
        ["rand", "3", "200"],
        ["sd", "1"],
        ["sdfile", "/tmp/s24.bin"],
        ["uset", "28", "255"], ["uset", "29", "255"],
        ["uset", "30", "255"], ["uset", "31", "127"],
        ["ldfile", "/tmp/s24.bin"],
        ["ld", "1"],
        ["rand", "3", "200"],
        ["sd", "1"],
        ["adump"],
    ])

    # S25: saveOption patron (vol=7, bools=1, bytes impares) con el
    # orden REAL u423 (intercalado, 18 bytes): 07 00 00 00 | 01 |
    # 01 03 05 | 01 01 01 | 07 | 01 01 | 01 | 01 01 | 09
    ok &= scenario("S25 saveOption patron", [
        ["init"],
        ["optinit"],
        ["optset", "0", "7"],
        ["optset", "1", "1"],
        ["optset", "2", "1"], ["optset", "3", "3"], ["optset", "4", "5"],
        ["optset", "5", "1"], ["optset", "6", "1"], ["optset", "7", "1"],
        ["optset", "8", "7"],
        ["optset", "9", "1"], ["optset", "10", "1"],
        ["optset", "11", "1"],
        ["optset", "12", "1"], ["optset", "13", "1"],
        ["optset", "14", "9"],
        ["opt"],
        ["optdump", "18"],
    ])

    # S26: quirk boolean (solo 1 escribe 1; 2/255/100 -> 0) + byte crudo
    ok &= scenario("S26 saveOption quirk bool", [
        ["init"],
        ["optinit"],
        ["optset", "1", "2"], ["optset", "5", "255"], ["optset", "6", "0"],
        ["optset", "7", "1"], ["optset", "9", "2"], ["optset", "10", "100"],
        ["optset", "11", "2"],
        ["optset", "2", "200"], ["optset", "3", "128"],
        ["optset", "8", "70"], ["optset", "14", "42"],
        ["opt"],
        ["optdump", "18"],
    ])

    # S27: volumen negativo (s32): bytes LE de -1 = ff ff ff ff
    ok &= scenario("S27 saveOption vol negativo", [
        ["init"],
        ["optinit"],
        ["optset", "0", "-1"],
        ["opt"],
        ["optdump", "18"],
    ])

    # S28: 2 saves seguidos (buf/pos compartidos NO se resetean entre
    # llamadas 1:1 con el binario: cada saveOption escribe desde pos)
    ok &= scenario("S28 saveOption encadenado", [
        ["init"],
        ["optinit"],
        ["optset", "0", "1"], ["optset", "7", "1"],
        ["opt"],
        ["optset", "0", "258"],
        ["opt"],
        ["optdump", "36"],
    ])

    # S29: volumen negativo y quirk boolean combinados
    ok &= scenario("S29 vol -1 + bool quirk", [
        ["init"],
        ["optinit"],
        ["optset", "0", "-1"],
        ["optset", "7", "2"],
        ["opt"],
        ["optdump", "18"],
    ])

    # S30: loadOption @0x4f0d4 rama existe: lectura en el orden de
    # saveOption; soundSetting SIEMPRE (N), setGameSpeed solo si el
    # byte 0x106746 > 0 (G 4), setRegistExperience (R) con el bool.
    ok &= scenario("S30 loadOption existe", [
        ["init"],
        ["optinit"],
        ["setb", "0", "7"], ["setb", "1", "0"], ["setb", "2", "0"],
        ["setb", "3", "0"],
        ["setb", "4", "1"],
        ["setb", "5", "200"],
        ["setb", "6", "4"],
        ["setb", "7", "128"],
        ["setb", "8", "1"], ["setb", "9", "0"], ["setb", "10", "1"],
        ["setb", "11", "70"],
        ["setb", "12", "1"], ["setb", "13", "0"],
        ["setb", "14", "1"],
        ["setb", "15", "0"], ["setb", "16", "1"],
        ["setb", "17", "42"],
        ["optexist", "1"],
        ["optload"],
        ["optget", "0"], ["optget", "1"], ["optget", "2"],
        ["optget", "3"], ["optget", "4"], ["optget", "5"],
        ["optget", "6"], ["optget", "7"], ["optget", "8"],
        ["optget", "9"], ["optget", "10"], ["optget", "11"],
        ["optget", "12"], ["optget", "13"], ["optget", "14"],
    ])

    # S31: loadOption con 0x106746 == 0: SIN setGameSpeed
    ok &= scenario("S31 loadOption speed 0", [
        ["init"],
        ["optinit"],
        ["setb", "6", "0"],
        ["optexist", "1"],
        ["optload"],
    ])

    # S32: loadOption con 0x106746 == 0xff (s8 = -1): SIN setGameSpeed
    ok &= scenario("S32 loadOption speed negativo", [
        ["init"],
        ["optinit"],
        ["setb", "6", "255"],
        ["optexist", "1"],
        ["optload"],
    ])

    # S33: loadOption rama NO existe (fsIsExist != 0) -> saveOption con
    # los defaults ya instalados (bl 0x49914 @0x4f1b6)
    ok &= scenario("S33 loadOption defaults", [
        ["init"],
        ["optinit"],
        ["optexist", "0"],
        ["optload"],
        ["optdump", "18"],
    ])

    # S34: round-trip completo save -> optfile -> load -> optget
    ok &= scenario("S34 options round-trip", [
        ["init"],
        ["optinit"],
        ["optset", "0", "7"],
        ["optset", "1", "1"],
        ["optset", "2", "1"], ["optset", "3", "3"], ["optset", "4", "5"],
        ["optset", "5", "1"], ["optset", "6", "1"], ["optset", "7", "1"],
        ["optset", "8", "7"],
        ["optset", "9", "1"], ["optset", "10", "1"],
        ["optset", "11", "1"],
        ["optset", "12", "1"], ["optset", "13", "1"],
        ["optset", "14", "9"],
        ["opt"],
        ["optfile"],
        ["pos", "0"],
        ["optexist", "1"],
        ["optload"],
        ["optget", "0"], ["optget", "1"], ["optget", "2"],
        ["optget", "3"], ["optget", "4"], ["optget", "5"],
        ["optget", "6"], ["optget", "7"], ["optget", "8"],
        ["optget", "9"], ["optget", "10"], ["optget", "11"],
        ["optget", "12"], ["optget", "13"], ["optget", "14"],
    ])

    print("save_test: %d checks %s" % (checks, "OK" if ok else "FALLO"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
