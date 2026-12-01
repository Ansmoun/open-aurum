#!/usr/bin/env python3
"""Golden de save.c unidad 1 (M8, BRAVO): primitivas writeData*
(writeDataByte @0x49404, writeDataShort @0x49428, writeDataInt @0x49470,
writeDataBoolean @0x498ec, writeDataQuickSlot @0x49458, writeDataBuff
@0x677bc, writeDataUnit @0x6a8f6, writeDataItem @0x7370c), canISave
@0x34614 y encapData @0x4cd5c (+ intToByte @0x6bdf6 inlined).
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


class Model:
    def __init__(self):
        self.buf = bytearray(0x1000)
        self.pos = 0
        self.rand = [1, 2]
        self.cis_arr = [0] * 0x81
        self.cis_one = 0
        self.rec = bytearray(0x1D8)
        self.fexist = [0, 0, 0]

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

    print("save_test: %d checks %s" % (checks, "OK" if ok else "FALLO"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
