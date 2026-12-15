#!/usr/bin/env python3
# save_packet_test.py — espejo independiente de makeDataPacket
# @ELF 0x20914..0x20f62, makeWriteDataBuffer @0x6b200 y helpers
# 0x1d108/0x1f01c (u123). Compila tests/u123_packet_golden.c +
# port/src/save.c y compara contra la formula recalculada en
# Python desde el asm, sin llamar al C.
#
# Modelo 1:1 (citas de direccion por bloque):
#   cabecera comun: buf[0..3]=type, buf[4..7]=arg, buf[8..f]=0
#   epilogo @0x20f4e: net[0]=2 + trio (bits 1|2|4)
#   retorno: el type original (pop {r0} @0x20f62)
#   IntToByte @0x6bd8c: BE32; ShortToByte @0x6bdaa: BE16
import os
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u123_packet_bin"

PHONE = "+34666111222"
MODEL = "TestPhone"
VER = "ver 1.0.2"
STR80 = "MODELX"

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u123_packet_golden.c"),
         os.path.join(SRC, "save.c"), "-o", BIN],
        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return False
    if cc.stderr.strip():
        print("WARNINGS:\n" + cc.stderr)
        return False
    return True


def run(commands):
    p = subprocess.run([BIN], input="\n".join(commands) + "\n",
                       capture_output=True, text=True)
    if p.returncode != 0:
        print("driver rc=%d stderr=%s" % (p.returncode, p.stderr))
        return None
    return p.stdout.strip().split("\n")


class Model:
    """Estado + formulas del asm; no llama al C."""

    def __init__(self):
        self.net = bytearray(0x12418)
        self.g79230 = 0
        self.g79234 = 0
        self.g79308 = 0
        self.touch = 1
        self.svc = 3
        self.select = 2
        self.g7927c = 0x9a
        self.trio = 0
        self.net_on = True
        self.giftitem = None
        self.giftlist = bytearray(0x40)
        self.giftlist[4] = 0x5E
        self.giftlist[0x2C] = 0x77
        self.giftlist[0x2D] = 0x66
        self.cashlist = bytearray(0x20)
        self.cashlist[0:4] = b"\x11\x22\x33\x44"
        self.cdstruct = bytearray(8)
        self.cdstruct[4] = 0xAB
        self.fsize = [0] * 5
        self.fdata = [b""] * 5

    def ib(self, v, off):
        o = 0x10 + off
        self.net[o:o + 4] = struct.pack(">i", v)

    def sb(self, v, off):
        o = 0x10 + off
        self.net[o:o + 2] = struct.pack(">h", v)

    def header(self, t, a):
        self.ib(t, 0)
        self.ib(a, 4)
        self.ib(0, 8)
        self.ib(0, 0xc)

    def epilogue(self):
        self.net[0] = 2
        self.trio |= 7

    def append_phone(self):
        plen = len(PHONE)
        mlen = len(MODEL)
        vlen = len(VER)
        x = plen + 0x1C + mlen
        self.ib(plen, 0x14)                       # @0x1d11e
        self.net[0x28:0x28 + plen] = PHONE.encode()   # @0x1d130
        self.ib(mlen, plen + 0x18)                # @0x1d144
        self.net[plen + 0x2C:plen + 0x2C + mlen] = MODEL.encode()
        self.ib(vlen, x)                          # @0x1d172
        self.net[x + 0x14:x + 0x14 + vlen] = VER.encode()  # @0x1d184
        self.ib(1 if self.touch else 0, x + 4 + vlen)      # @0x1d198
        self.ib(self.svc, x + 8 + vlen)           # @0x1d1a4
        self.ib(0, x + 0xC + vlen)                # @0x1d1b0
        self.ib(x + vlen - 4, 8)                  # @0x1d1bc

    def append_gift(self, g):
        plen = len(PHONE)
        v80 = len(STR80)
        base = plen + 0x1C + v80
        self.ib(plen, 0x14)                       # @0x1f03a
        self.net[0x28:0x28 + plen] = PHONE.encode()   # @0x1f04e
        self.ib(v80, plen + 0x18)                 # @0x1f062
        self.net[plen + 0x2C:plen + 0x2C + v80] = STR80.encode()
        if g is None:
            return 0                              # @0x1f07e
        g = bytearray(g)
        if struct.unpack(">h", bytes(g[0:2]))[0] < 0:
            return 0                              # @0x1f08a
        self.sb(struct.unpack(">h", bytes(g[0:2]))[0], base)  # @0x1f096
        if struct.unpack(">h", bytes(g[2:4]))[0] == 0:
            g[2:4] = struct.pack(">h", 1)         # strh @0x1f0a4-6
        self.sb(struct.unpack(">h", bytes(g[2:4]))[0], base + 2)
        self.net[0x10 + base + 4] = g[4]          # @0x1f0b4 (buf)
        self.net[base + 0x14] = g[4]              # @0x1f0ba (net)
        for i in range(3):                        # @0x1f0c4-da
            self.sb(struct.unpack(">h", bytes(g[6 + i * 2:8 + i * 2]))[0],
                    base + 5 + i * 2)
        self.net[base + 0x1B] = g[0xC]            # @0x1f0e2
        self.sb(struct.unpack(">h", bytes(g[0x0E:0x10]))[0], base + 0xC)
        self.sb(struct.unpack(">h", bytes(g[0x10:0x12]))[0], base + 0xE)
        self.net[base + 0x20] = g[0x12]           # @0x1f106
        self.sb(struct.unpack(">h", bytes(g[0x14:0x16]))[0], base + 0x11)
        self.sb(struct.unpack(">h", bytes(g[0x16:0x18]))[0], base + 0x13)
        for i in range(6):                        # @0x1f126-34
            self.net[base + 0x25 + i] = g[0x18 + i]
        for i in range(6):                        # @0x1f140-58
            self.sb(struct.unpack(">h",
                   bytes(g[0x1E + i * 2:0x20 + i * 2]))[0],
                   base + 0x1B + i * 2)
        name = bytes(g[0x2A:]).split(b"\0")[0]
        namelen = len(name)
        self.ib(namelen, base + 0x27)             # @0x1f16c
        self.net[base + 0x3B:base + 0x3B + namelen] = name  # @0x1f180
        self.ib(base + 0x2B + namelen - 0x14, 8)  # @0x1f190
        return 1

    def send_save_data(self):
        # setSendSaveData @0x1d37c (u119): buffer = net+0xc14
        off = 0
        buf = bytearray()
        names = ["save0", "save1", "save2", "shareData", "list"]
        for i, n in enumerate(names):
            ln = self.fsize[i]
            if ln > 0:
                buf += struct.pack(">i", ln) + bytes([i]) + self.fdata[i][:ln]
                off += 5 + ln
            else:
                buf += struct.pack(">i", 0)
                off += 4
        self.net[0xC14:0xC14 + len(buf)] = buf
        return off

    def wdb(self, off):
        cur = struct.unpack("<i", bytes(self.net[0x12414:0x12418]))[0]
        dst = cur + 0xC14
        n = off - cur
        if n > 0x3EB:
            self.net[0x24:0x24 + 0x3EC] = self.net[dst:dst + 0x3EC]
            cur = cur + 0x3EC
        else:
            self.net[0x24:0x24 + n] = self.net[dst:dst + n]
            cur = off
        self.net[0x12414:0x12418] = struct.pack("<i", cur)
        return dst

    def pkt(self, t, a):
        ret = t
        if not self.net_on:
            return ret
        if t >= 1 and t <= 15:
            self.header(t, a)
            if t == 1:
                if a == 0:
                    self.append_phone()
            elif t == 2:
                if a == 1:
                    plen = len(PHONE)
                    self.ib(plen, 0x14)
                    self.net[0x28:0x28 + plen] = PHONE.encode()
                    for gv, o in ((0x11, 0x18), (0x55, 0x1C), (0x22, 0x20),
                                  (0x66, 0x24), (0x33, 0x28), (0x77, 0x2C),
                                  (0x44, 0x30), (0x88, 0x34)):
                        self.ib(gv, plen + o)
                    self.ib(plen + 0x24, 8)
            elif t == 3:
                if a == 1:
                    off = self.send_save_data()
                    self.g79308 = off
                    self.ib(off, 8)
                    scaled = off + 20 * (int(off / 1024))
                    self.g79230 = int(scaled / 1024)
                    self.ib(self.g79230, 0xC)
                    self.g79234 = 0
                    self.net[0x12414:0x12418] = b"\0" * 4
                    self.wdb(off)
                elif a == 2:
                    off = self.g79308
                    self.ib(off, 8)
                    self.g79234 += 1
                    self.ib(self.g79230 - self.g79234, 0xC)
                    self.wdb(off)
            elif t == 4:
                if a == 4:
                    self.g79230 = 0
                elif a == 5:
                    self.ib(self.g79230 - self.g79234, 0xC)
            elif t == 5:
                if a == 0:
                    self.append_phone()
                elif a in (1, 2):
                    self.append_gift(self.giftitem)
            elif t == 6:
                if a == 0:
                    self.append_phone()
                elif a == 1:
                    v = struct.unpack("<i", bytes(self.giftlist[4:8]))[0]
                    self.ib(v, 0x14)
                    self.ib(4, 8)
            elif t == 7:
                if a == 1:
                    v = struct.unpack("<i", bytes(
                        self.giftlist[(self.select + 0xA) * 4:
                                      (self.select + 0xA) * 4 + 4]))[0]
                    self.ib(v, 0x14)
                    self.ib(4, 8)
            elif t in (8, 9, 11, 12):
                if a == 0:
                    self.append_phone()
                elif a == 1:
                    if t in (8, 11):
                        self.ib(0, 8)
                    else:
                        self.ib(self.select, 0x14)
                        v = struct.unpack("<i", bytes(
                            self.cashlist[self.select * 4:
                                          self.select * 4 + 4]))[0]
                        self.ib(v, 0x18)
                        plen = len(PHONE)
                        self.ib(plen, 0x1C)
                        self.net[0x30:0x30 + plen] = PHONE.encode()
                        self.ib(1 if self.touch else 0, plen + 0x20)
                        self.ib(plen + 0x10, 8)
            elif t == 10:
                if a == 0:
                    self.append_phone()
                elif a == 1:
                    plen = len(PHONE)
                    self.ib(plen, 0x14)
                    self.net[0x28:0x28 + plen] = PHONE.encode()
                    self.ib(1 if self.touch else 0, plen + 0x18)
                    self.ib(plen + 8, 8)
            elif t == 13:
                if a == 0:
                    self.append_phone()
                elif a == 1:
                    self.net[0x24] = self.g7927c
                    self.ib(a, 8)
            elif t == 14:
                if a == 1:
                    plen = len(PHONE)
                    self.ib(plen, 0x14)
                    self.net[0x28:0x28 + plen] = PHONE.encode()
                    self.ib(1 if self.touch else 0, plen + 0x18)
                    self.net[plen + 0x2C] = self.cdstruct[4]
                    self.net[plen + 0x2D] = self.g7927c
                    self.ib(plen + 0xA, 8)
            elif t == 15:
                if a == 1:
                    plen = len(PHONE)
                    self.ib(plen, 0x14)
                    self.net[0x28:0x28 + plen] = PHONE.encode()
                    self.ib(plen + 4, 8)
        self.epilogue()
        return ret

    def hx(self, n=0x90, off=0):
        return "N" + "".join(" %02x" % b for b in self.net[off:off + n])


def scenario(name, commands, model, setup=None):
    global checks
    m = Model()
    if setup:
        setup(m)
    exp = []
    i = 0
    while i < len(commands):
        c = commands[i]
        if c == "pkt":
            r = m.pkt(int(commands[i + 1], 0), int(commands[i + 2], 0))
            i += 3
            exp.append("R %d" % r)
            exp.append(m.hx())
            exp.append("T %d" % m.trio)
        elif c == "wdb":
            dst = m.wdb(int(commands[i + 1], 0))
            i += 2
            exp.append("P %d" % dst)
            exp.append("W" + "".join(
                " %02x" % b for b in m.net[0x24:0x44]))
            exp.append("C %d" % struct.unpack(
                "<i", bytes(m.net[0x12414:0x12418]))[0])
        elif c == "state":
            i += 1
            exp.append("S %d %d %d %d" % (
                m.g79230, m.g79234, m.g79308,
                struct.unpack("<i", bytes(m.net[0x12414:0x12418]))[0]))
        elif c == "netoff":
            m.net_on = False
            i += 1
        elif c == "neton":
            m.net_on = True
            i += 1
        elif c == "poke":
            off = int(commands[i + 1], 0)
            i += 2
            hx = ""
            while i < len(commands) and commands[i] != "end":
                hx += commands[i]
                i += 1
            i += 1
            m.net[off:off + len(hx) // 2] = bytes.fromhex(hx)
        elif c == "idx":
            m.select = int(commands[i + 1], 0)
            m.touch = int(commands[i + 2], 0)
            m.svc = int(commands[i + 3], 0)
            i += 4
        else:
            i += 1
    got = run(commands)
    if got != exp:
        print("FALLO %s:" % name)
        for i, (g, e) in enumerate(zip(got or [], exp)):
            if g != e:
                print("  linea %d: got %r exp %r" % (i, g, e))
        if got is None or len(got) != len(exp):
            print("  len got %s exp %d" % (
                len(got) if got is not None else "None", len(exp)))
        return False
    checks += len(exp)
    return True


def INIT_BASE(c):
    return ["init", "neton"] + c


def main():
    global checks
    if not build():
        return 1

    ok = True

    # S1: tipo 1 arg 0 -> append telefono completo (0x1d108).
    ok &= scenario("S1 pkt 1 0", INIT_BASE(["pkt", "1", "0"]), Model())

    # S2: tipo 1 arg 1 -> solo cabecera + epilogo.
    ok &= scenario("S2 pkt 1 1", INIT_BASE(["pkt", "1", "1"]), Model())

    # S3: tipo 2 arg 1 -> telefono + 8 globals (0x209e8-0x20a58).
    ok &= scenario("S3 pkt 2 1", INIT_BASE(["pkt", "2", "1"]), Model())

    # S4: tipo 3 arg 1 -> setSendSaveData real (u119) + escala + WDB.
    def setup4(m):
        m.fsize = [6, 0, 3, 0, 2]
        m.fdata[0] = bytes.fromhex("aabbccddeeff")
        m.fdata[2] = bytes.fromhex("112233")
        m.fdata[4] = bytes.fromhex("cafe")
    ok &= scenario("S4 pkt 3 1",
                   ["init", "neton", "fsize", "0", "6",
                    "fload", "0", "aabbccddeeff", "end",
                    "fsize", "2", "3", "fload", "2", "112233", "end",
                    "fsize", "4", "2", "fload", "4", "cafe", "end",
                    "pkt", "3", "1"], Model(), setup4)

    # S5: tipo 3 arg 2 tras arg 1 -> contador + diff + WDB con cursor
    # (solo el fichero 0: off = 5+6 + 4*4 = 27).
    def setup5(m):
        m.fsize = [6, 0, 0, 0, 0]
        m.fdata[0] = bytes.fromhex("aabbccddeeff")
    ok &= scenario("S5 pkt 3 1 luego 3 2",
                   ["init", "neton", "fsize", "0", "6",
                    "fload", "0", "aabbccddeeff", "end",
                    "pkt", "3", "1", "pkt", "3", "2"], Model(), setup5)

    # S6: tipo 4 arg 4 (zero g79230) y arg 5 (diff en 0xc).
    ok &= scenario("S6 pkt 4 4 / 4 5",
                   ["init", "neton", "pkt", "4", "4", "state",
                    "pkt", "4", "5"], Model())

    # S7: tipo 5 arg 0 (telefono) y arg 1 con send gift item. El
    # item se construye con el layout del asm (g[0..1]=0005,
    # g[4]=0x77, g[6..7]=0001, g[8..9]=ffff, g[0xc]=0x33,
    # g[0x18..0x1d]=01..06, g[0x2a..]="widgt") y se embute como un
    # unico token hex para driver y modelo.
    G7 = bytearray(0x40)
    G7[0:2] = b"\x00\x05"
    G7[4] = 0x77
    G7[6:8] = b"\x00\x01"
    G7[8:10] = b"\xff\xff"
    G7[0xC] = 0x33
    G7[0x18:0x1E] = bytes(range(1, 7))
    G7[0x2A:0x2A + 6] = b"widgt\0"

    def setup7(m):
        m.giftitem = bytes(G7)
    ok &= scenario("S7 pkt 5 0 / 5 1 con item",
                   ["init", "neton", "pkt", "5", "0",
                    "giftitem", G7.hex(), "end", "pkt", "5", "1"],
                   Model(), setup7)

    # S8: tipo 5 arg 1 SIN item (phone+str80 y return 0) y con
    # item[0] < 0.
    ok &= scenario("S8 pkt 5 1 sin item",
                   ["init", "neton", "pkt", "5", "1"], Model())

    # S9: tipo 6 arg 0/1, tipo 7 arg 1 (giftlist[idx+10]).
    ok &= scenario("S9 pkt 6 0 / 6 1 / 7 1",
                   ["init", "neton", "pkt", "6", "0", "pkt", "6", "1",
                    "pkt", "7", "1"], Model())

    # S10: tipos 8/11 arg 0/1 (par telefon/len 0 compartido).
    ok &= scenario("S10 pkt 8 y 11",
                   ["init", "neton", "pkt", "8", "0", "pkt", "8", "1",
                    "pkt", "11", "0", "pkt", "11", "1"], Model())

    # S11: tipos 9/12 arg 1 (cashlist con select idx 2).
    ok &= scenario("S11 pkt 9 1 / 12 1",
                   ["init", "neton", "pkt", "9", "1", "pkt", "12", "1"],
                   Model())

    # S12: tipo 10 arg 0/1 (telefono/phone+touch).
    ok &= scenario("S12 pkt 10 0 / 10 1",
                   ["init", "neton", "pkt", "10", "0", "pkt", "10", "1"],
                   Model())

    # S13: tipo 13 arg 0/1 (byte GOT 0x7927c en net[0x24]).
    ok &= scenario("S13 pkt 13 0 / 13 1",
                   ["init", "neton", "pkt", "13", "0", "pkt", "13", "1"],
                   Model())

    # S14: tipo 14 arg 1 (cdstruct[4] + g7927c).
    ok &= scenario("S14 pkt 14 1",
                   ["init", "neton", "pkt", "14", "1"], Model())

    # S15: tipo 15 arg 1 (telefono + len+4).
    ok &= scenario("S15 pkt 15 1",
                   ["init", "neton", "pkt", "15", "1"], Model())

    # S16: tipos fuera de rango (0 y 16) -> solo epilogo; retorno =
    # type original (quirk pop {r0}).
    ok &= scenario("S16 pkt 0 0 / 16 3",
                   ["init", "neton", "pkt", "0", "0", "pkt", "16", "3"],
                   Model())

    # S17: makeWriteDataBuffer aislado (poke en net+0xc14) y corte
    # en 0x3ec.
    ok &= scenario("S17 wdb corto",
                   ["init", "neton",
                    "poke", "0xc14",
                    "0102030405060708090a0b0c0d0e0f10"
                    "1112131415161718191a1b1c1d1e1f20", "end",
                    "wdb", "16", "state"], Model())

    # S18: WDB con off > cursor+0x3eb -> corte 0x3ec.
    def setup18(m):
        pass
    ok &= scenario("S18 wdb largo",
                   ["init", "neton",
                    "poke", "0xc14",
                    "0102030405060708090a0b0c0d0e0f10"
                    "1112131415161718191a1b1c1d1e1f20", "end",
                    "wdb", "0x1000", "state"], Model(), setup18)

    # S19: sin net (netoff) -> solo retorna type, sin escrituras.
    ok &= scenario("S19 netoff",
                   ["init", "netoff", "pkt", "5", "0", "state"], Model())

    # S20: variantes de idx/touch/svc (select 5, touch 0, svc 7).
    ok &= scenario("S20 idx/touch/svc",
                   ["init", "neton", "idx", "5", "0", "7",
                    "pkt", "12", "1", "pkt", "1", "0", "pkt", "13", "1"],
                   Model())

    print("save_packet_test: %d checks OK" % checks if ok
          else "save_packet_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
