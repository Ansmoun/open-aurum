#!/usr/bin/env python3
# save_readdata_test.py — espejo independiente de handleReadData
# @ELF 0x21360..0x2251c + helpers 0x1d018 (parse_gift_list),
# 0x1fb74 (package_popup), 0x6b24c (makeTempDataBuffer),
# makeRecoverySaveData @0x1d42c (u119) (u124). Compila
# tests/u124_readdata_golden.c + port/src/save.c y compara contra
# la formula recalculada en Python desde el asm, sin llamar al C.
# Reutiliza el modelo u123 de makeDataPacket (save_packet_test.py,
# ya verificado 1:1) porque handleReadData llama a makeDataPacket
# directamente (via wrappers 0x2249e/0x224a0/0x2249c).
#
# Traza de hooks u124: cada hook instrumentado del driver imprime
# una linea "H ..." en orden de llamada; el modelo las recalcula.
# Strings: tabla save_net_strings[] extraida del ELF
# (0x7549c..0x7590f; los contenidos son datos del binario).
import os
import struct
import subprocess
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from save_packet_test import Model as M123

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u124_readdata_bin"

STRS = {
    0x7549c: b"\xeb\xb2\x84\xec\xa0\x84\xec\x9d\xb4\x20\xeb\xa7\x9e\xec\xa7\x80\xec\x95\x8a\xec\x95\x84\x20\xec\x9d\xb4\x20\xea\xb8\xb0\xeb\x8a\xa5\xec\x9d\x84\x20\xec\x9d\xb4\xec\x9a\xa9\xed\x95\x98\xec\x8b\xa4\xec\x88\x98\x20\xec\x97\x86\xec\x8a\xb5\xeb\x8b\x88\xeb\x8b\xa4\x21\x0a\xec\x83\x88\xeb\xa1\x9c\xec\x9a\xb4\x20\xeb\xb2\x84\xec\xa0\x84\xec\x9c\xbc\xeb\xa1\x9c\x20\xec\x97\x85\xeb\x8d\xb0\xec\x9d\xb4\xed\x8a\xb8\xed\x95\xb4\xec\xa3\xbc\xec\x84\xb8\xec\x9a\x94\x21",
    0x75510: b"\xea\xb3\xa0\xea\xb0\x9d\xeb\x8b\x98\xec\x9d\x80\x20\xeb\xb8\x94\xeb\x9e\x99\xeb\xa6\xac\xec\x8a\xa4\xed\x8a\xb8\xec\x97\x90\x20\xeb\x93\xb1\xeb\xa1\x9d\xeb\x90\x98\xec\x96\xb4\x20\xec\x9d\xb4\x20\xea\xb8\xb0\xeb\x8a\xa5\xec\x9d\x84\x20\xec\x9d\xb4\xec\x9a\xa9\xed\x95\x98\xec\x8b\xa4\xec\x88\x98\x20\xec\x97\x86\xec\x8a\xb5\xeb\x8b\x88\xeb\x8b\xa4\x21",
    0x75569: b"\xea\xb3\xb5\xec\xa7\x80\xec\x82\xac\xed\x95\xad",
    0x75576: b"\xeb\x9e\xad\xed\x82\xb9\x20\xec\xa0\x95\xeb\xb3\xb4\x20\xec\x97\x85\xeb\x8d\xb0\xec\x9d\xb4\xed\x8a\xb8\x20\xec\x8b\xa4\xed\x8c\xa8\x21",
    0x75599: b"\xeb\x8d\xb0\xec\x9d\xb4\xed\x84\xb0\x20\xeb\xb0\xb1\xec\x97\x85\x20\xec\x84\xb1\xea\xb3\xb5\x21",
    0x755b2: b"\xeb\x8d\xb0\xec\x9d\xb4\xed\x84\xb0\x20\xeb\xb3\xb5\xea\xb5\xac\x20\xec\x84\xb1\xea\xb3\xb5\x21",
    0x755cb: b"\xec\x84\xa0\xeb\xac\xbc\x20\xeb\xb3\xb4\xeb\x82\xb4\xea\xb8\xb0\x20\xec\x84\xb1\xea\xb3\xb5\x21\x0a\xeb\xb3\xb4\xeb\x82\xb4\xea\xb8\xb0\x20\xed\x9a\x9f\xec\x88\x98\xeb\x8a\x94\x20\xec\x84\xa0\xeb\xac\xbc\xed\x95\xa8\xec\x9d\xb4\x20\xeb\xb9\x84\xec\x9b\x8c\xec\xa7\x88\xeb\x95\x8c\xeb\xa7\x88\xeb\x8b\xa4\x20\xeb\x8b\xa4\xec\x8b\x9c\x20\xec\xa6\x9d\xea\xb0\x80\xed\x95\xa9\xeb\x8b\x88\xeb\x8b\xa4\x2e",
    0x75630: b"\xec\x84\xa0\xeb\xac\xbc\x20\xeb\xb3\xb4\xeb\x82\xb4\xea\xb8\xb0\x20\xec\x84\xb1\xea\xb3\xb5\x21\x0a\xec\x95\x9e\xec\x9c\xbc\xeb\xa1\x9c\x20\x25\x64\xeb\xb2\x88\xec\x9d\x98\x20\xec\x84\xa0\xeb\xac\xbc\xec\x9d\x84\x20\xeb\x8d\x94\x20\xeb\xb3\xb4\xeb\x82\xbc\x20\xec\x88\x98\x20\xec\x9e\x88\xec\x8a\xb5\xeb\x8b\x88\xeb\x8b\xa4\x21\x0a\xeb\xb3\xb4\xeb\x82\xb4\xea\xb8\xb0\x20\xed\x9a\x9f\xec\x88\x98\xeb\x8a\x94\x20\xec\x84\xa0\xeb\xac\xbc\xed\x95\xa8\xec\x9d\xb4\x20\xeb\xb9\x84\xec\x9b\x8c\xec\xa7\x88\xeb\x95\x8c\xeb\xa7\x88\xeb\x8b\xa4\x20\xeb\x8b\xa4\xec\x8b\x9c\x20\xec\xa6\x9d\xea\xb0\x80\xed\x95\xa9\xeb\x8b\x88\xeb\x8b\xa4\x2e",
    0x756cf: b"\xeb\x8d\x94\x20\xec\x9d\xb4\xec\x83\x81\x20\xec\x84\xa0\xeb\xac\xbc\xec\x9d\x84\x20\xeb\xb3\xb4\xeb\x82\xbc\x20\xec\x88\x98\x20\xec\x97\x86\xec\x8a\xb5\xeb\x8b\x88\xeb\x8b\xa4\x21\x0a\xeb\xb3\xb4\xeb\x82\xb4\xea\xb8\xb0\x20\xed\x9a\x9f\xec\x88\x98\xeb\x8a\x94\x20\xec\x84\xa0\xeb\xac\xbc\xed\x95\xa8\xec\x9d\xb4\x20\xeb\xb9\x84\xec\x9b\x8c\xec\xa7\x88\xeb\x95\x8c\xeb\xa7\x88\xeb\x8b\xa4\x20\xeb\x8b\xa4\xec\x8b\x9c\x20\xec\xa6\x9d\xea\xb0\x80\xed\x95\xa9\xeb\x8b\x88\xeb\x8b\xa4\x2e",
    0x75749: b"\xeb\xb0\x9b\xec\x9d\x84\x20\xec\x84\xa0\xeb\xac\xbc\xec\x9d\xb4\x20\xec\x97\x86\xec\x8a\xb5\xeb\x8b\x88\xeb\x8b\xa4\x21",
    0x75768: b"\xec\x84\xa0\xeb\xac\xbc\xeb\xb0\x9b\xea\xb8\xb0\x20\xec\x84\xb1\xea\xb3\xb5\x21",
    0x7577d: b"\xec\x95\x84\xec\x9d\xb4\xed\x85\x9c\x20\xea\xb5\xac\xeb\xa7\xa4\x20\xec\x84\xb1\xea\xb3\xb5\x21",
    0x75796: b"\xec\x95\x84\xec\x9d\xb4\xed\x85\x9c\x20\xea\xb5\xac\xeb\xa7\xa4\xec\x97\x90\x20\xec\x8b\xa4\xed\x8c\xa8\xed\x95\x98\xec\x98\x80\xec\x8a\xb5\xeb\x8b\x88\xeb\x8b\xa4\x2e\x0a\xec\x9e\xa0\xec\x8b\x9c\xed\x9b\x84\xec\x97\x90\x20\xeb\x8b\xa4\xec\x8b\x9c\x20\xec\x8b\x9c\xeb\x8f\x84\xed\x95\xb4\xec\xa3\xbc\xec\x84\xb8\xec\x9a\x94\x21",
    0x757e9: b"\xec\xa0\x95\xeb\xb3\xb4\xeb\xa3\x8c\x20\xec\x83\x81\xed\x95\x9c\xec\x95\x8c\x20\xeb\x98\x90\xeb\x8a\x94\x20\xec\x84\xa0\xeb\xb6\x88\x20\xec\x9e\x94\xec\x95\xa1\xec\x9d\xb4\x20\xeb\xb6\x80\xec\xa1\xb1\xed\x95\x98\xec\x97\xac\x20\xea\xb5\xac\xeb\xa7\xa4\xed\x95\x98\xec\x8b\xa4\x20\xec\x88\x98\x20\xec\x97\x86\xec\x8a\xb5\xeb\x8b\x88\xeb\x8b\xa4",
    0x75840: b"\xea\xb3\xa0\xea\xb0\x9d\xeb\x8b\x98\xec\x9d\x80\x20\xec\x9b\x94\x20\xea\xb5\xac\xeb\xa7\xa4\xed\x95\x9c\xeb\x8f\x84\xeb\xa1\x9c\x20\xec\x9d\xb8\xed\x95\xb4\x20\xed\x98\x84\xec\x9e\xac\x20\xec\x82\xac\xec\x9a\xa9\xec\x9d\xb4\x20\xeb\xb6\x88\xea\xb0\x80\xed\x95\x98\xeb\x8b\x88\x2c\x20\xeb\x8b\xa4\xec\x9d\x8c\xeb\x8b\xac\xec\x97\x90\x20\xeb\x8b\xa4\xec\x8b\x9c\x20\xec\x9d\xb4\xec\x9a\xa9\xed\x95\x98\xec\x8b\x9c\xea\xb8\xb0\x20\xeb\xb0\x94\xeb\x9e\x8d\xeb\x8b\x88\xeb\x8b\xa4",
    0x758b8: b"\x4c\x47\x54\xec\x9e\x84\xec\xa7\x81\xec\x9b\x90\xec\x9d\x80\x20\xec\x82\xac\xec\x9a\xa9\xec\x9d\xb4\x20\xeb\xb6\x88\xea\xb0\x80\xed\x95\xa8\xec\x9d\x84\x20\xec\x96\x91\xed\x95\xb4\xeb\xb0\x94\xeb\x9e\x8d\xeb\x8b\x88\xeb\x8b\xa4\x2e\xeb\xac\xb8\xec\x9d\x98\xec\xb2\x98\x20\x7a\x6f\x75\x40\x67\x61\x76\x61\x70\x6c\x75\x73\x2e\x63\x6f\x2e\x6b\x72",
    0x7590f: b"\xec\x95\x8c\x20\xec\x88\x98\x20\xec\x97\x86\xeb\x8a\x94\x20\xeb\xac\xb8\xec\xa0\x9c\x20\xeb\xb0\x9c\xec\x83\x9d\x21\x21\x21",
}

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u124_readdata_golden.c"),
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


def hx(b):
    return "".join(" %02x" % x for x in b)


def sx8(v):
    return ((v + 128) & 0xff) - 128


def s16(v):
    return ((v + 0x8000) & 0xffff) - 0x8000


class M(M123):
    """Estado + formulas del asm (u124); no llama al C."""

    def __init__(self):
        M123.__init__(self)
        self.giftlist = bytearray(0x100)
        self.giftlist[4] = 0x5E
        self.giftlist[0x2C] = 0x77
        self.giftlist[0x2D] = 0x66
        self.cashlist = bytearray(0x400)
        self.cashlist[0:4] = b"\x11\x22\x33\x44"
        self.cdstruct = bytearray(0x10)
        self.cdstruct[4] = 0xAB
        self.g79238 = 0
        self.cnt79274 = [0, 0, 0, 0]
        self.g79304 = 0
        self.s8_792f8 = 0
        self.s8_79310 = 0
        self.g7931c = 0
        self.g79320 = 0
        self.msg = bytearray(0x100)
        self.inv = bytearray(0x200)
        self.inv2 = bytearray(0x200)
        self.unit = bytearray(0xa0)
        self.ranking = bytearray(0x180)
        self.play = bytearray(0x20)
        self.cis = 0x1234
        self.u16t = 0
        self.pkglist = [0] * 0x80
        self.giftitem = None
        self.gitem = bytearray(0x40)
        self.v_iit = 0
        self.v_sei = 0
        self.v_iufi = 0
        self.v_useit = 0
        self.v_ckpkg = 0
        self.v_pkgidx = 0
        self.v_cotp = 0
        self.v_sgi = 0
        self.v_pti = 0
        self.c_closes = 0
        self.c_nssd = 0
        self.c_up = 0
        self.c_down = 0
        self.c_sgr = 0
        self.c_ccil = 0
        self.c_cpi = 0
        self.c_fcdi = 0
        self.c_cimc = 0
        self.c_fcds = 0
        self.c_ccds = 0
        self.c_hcdq = 0
        self.tr = []

    def bi(self, off):
        return int.from_bytes(bytes(self.net[off:off + 4]), "big",
                              signed=True)

    def b2s(self, off):
        return (sx8(self.net[off]) << 8) | self.net[off + 1]

    def rle(self, off):
        return struct.unpack("<i", bytes(self.net[off:off + 4]))[0]

    def wle(self, off, v):
        self.net[off:off + 4] = struct.pack("<i", v)

    def t_close(self):
        self.c_closes += 1
        self.tr.append("H close")

    def t_pinfo(self, a, b, s, c, d, e):
        self.tr.append("H pinfo %d %d%s %d %d %d" % (a, b, hx(s), c, d, e))

    def t_pinfo_str(self, a, b, addr, c, d, e):
        self.t_pinfo(a, b, STRS[addr], c, d, e)

    def t_pinfo_msg(self, a, b, n, c, d, e):
        self.t_pinfo(a, b, bytes(self.msg[0:n]), c, d, e)

    def comun(self, off0, off4, offc):
        self.wle(4, off0)
        self.wle(8, off4)
        self.wle(0xc, offc)
        self.trio |= 7

    def temp(self, off):
        # makeTempDataBuffer @0x6b24c
        cur = self.rle(0x12414)
        dst = cur + 0xc18
        n = off - cur
        if n > 0x3eb:
            self.net[dst:dst + 0x3ec] = self.net[0x424:0x424 + 0x3ec]
            self.net[0x12414:0x12418] = struct.pack("<i", cur + 0x3ec)
        else:
            self.net[dst:dst + n] = self.net[0x424:0x424 + n]
            self.net[0x12414:0x12418] = struct.pack("<i", off)

    def recovery(self):
        # makeRecoverySaveData @0x1d42c (u119)
        off = 0
        for _ in range(5):
            ln = int.from_bytes(bytes(self.net[0xc14 + off:0xc18 + off]),
                                "big", signed=True)
            if ln > 0:
                idx = sx8(self.net[0xc18 + off])
                if 0 <= idx < 5:
                    self.fdata[idx] = bytearray(
                        self.net[0xc19 + off:0xc19 + off + ln])
                    self.flen[idx] = ln
                off += 5 + ln
            else:
                off += 4

    def save_both(self):
        # saveData((s8)*0x7927c) + saveList
        self.tr.append("H sdata %d" % sx8(self.g7927c))
        self.tr.append("H slist")

    def parse_gift_list(self, dest, cursor):
        # helper sin nombre @0x1d018
        off = cursor

        def wi(o, v):
            dest[o:o + 4] = struct.pack("<i", v)

        wi(8, self.bi(0x410 + off))
        cnt = self.bi(0x410 + off + 4)
        wi(0xc, cnt)
        off += 8
        for i in range(cnt):
            wi(0x28 + 4 * i, self.bi(0x410 + off))
            ln = self.bi(0x410 + off + 4)
            dest[0x10 + 5 * i:0x10 + 5 * i + ln] = \
                self.net[0x418 + off:0x418 + off + ln]
            dest[0x10 + 5 * i + ln] = 0
            off = off + 8 + ln
            wi(0x3c + 4 * i, self.bi(0x410 + off))
            wi(0x50 + 4 * i, self.bi(0x410 + off + 4))
            ln2 = self.bi(0x410 + off + 8)
            dest[0x68 + 32 * i:0x68 + 32 * i + ln2] = \
                self.net[0x41c + off:0x41c + off + ln2]
            dest[0x68 + 32 * i + ln2] = 0
            off = off + 0xc + ln2
        return off

    def package_popup(self):
        # helper sin nombre @0x1fb74
        idx = self.select
        cash = self.cashlist

        def ci(i):
            return struct.unpack("<i", bytes(cash[i * 4:i * 4 + 4]))[0]

        pkg = ci(idx * 4)
        itemv = ci((idx + 0x1e) * 4)
        item = bytearray(0x6a)
        self.tr.append("H ckpkg %d -> %d" % (pkg, self.v_ckpkg))
        if self.v_ckpkg == 0:
            itemv = struct.unpack(
                "<h", bytes(cash[(idx + 0x1e) * 4:(idx + 0x1e) * 4 + 2]))[0]
            self.tr.append("H pti %d %d %d" % (s16(pkg), itemv, 0))
            return
        item[0:2] = struct.pack("<H", pkg & 0xffff)
        item[2:4] = struct.pack("<H", itemv & 0xffff)
        o = (idx + 0xf) * 32
        name = bytes(cash[o:o + 0x40].split(b"\0")[0])
        item[0x2a:0x2a + len(name) + 1] = name + b"\0"
        self.tr.append("H pkgidx %d -> %d" % (pkg, self.v_pkgidx))
        n = self.v_pkgidx
        pkg_a = [4, 0xE, 0x18, 0x22, 0x2C]
        pkg_b = [0xA, 0x14, 0x1E, 0x28, 0x32]
        for i in range(5):
            va = self.pkglist[(n + pkg_a[i]) * 4 + 4]
            vb = self.pkglist[(n + pkg_b[i]) * 4]
            self.tr.append("H spi %d %d %d" % (i, va, vb))
        hud = sx8(self.s8_792f8)
        self.tr.append("H sei %d -> %d" % (hud, self.v_sei))
        slot = self.v_sei
        self.tr.append("H pti %d %d %d" % (s16(pkg), s16(itemv), 0))
        self.inv[slot * 0x6a:slot * 0x6a + 0x6a] = item

    def read_cash_packages(self):
        # cuerpo comun cases 8/11 off4==4 @0x21b30..0x21d4e
        self.tr.append("H ccil")
        self.g79304 = self.bi(0x424)
        base = 0x18
        cash = self.cashlist

        def wc(off, v):
            cash[off:off + 4] = struct.pack("<i", v)

        for i in range(self.g79304):
            wc(i * 16, self.bi(0x410 + base))
            wc((i + 0x1E) * 16, self.bi(0x410 + base + 4))
            wc((i + 0x3C) * 16, self.bi(0x410 + base + 8))
            wc((i + 0x5A) * 16, self.bi(0x410 + base + 0xC))
            ln = self.bi(0x410 + base + 0x10)
            o = (i + 0xF) * 32
            cash[o:o + ln] = self.net[0x424 + base:0x424 + base + ln]
            cash[o + ln] = 0
            base += 0x14 + ln
        cash_end = base
        self.tr.append("H cpi")
        pk = [0, 4, 8, 0xC, 0x10, 0x14, 0x18, 0x1C, 0x20, 0x24, 0x28]
        for j in range(5):
            for k in range(11):
                self.pkglist[j + 5 * k] = self.bi(0x410 + base + pk[k])
            base += 0x2C
        a = self.bi(0x410 + cash_end + 0xDC)
        if a == 0xD or a == 0xE:
            self.t_close()
            self.t_pinfo_str(0, -1, 0x7549C if a == 0xD else 0x75510,
                             0xF03300, -1, 1)

    def case7_pop(self):
        # etiqueta 0x21ade
        self.t_pinfo_str(0, -1, 0x75768, 0xFFF9D7, -1, 1)
        self.giftlist[4:8] = struct.pack("<i", 0)
        self.tr.append("H sel 0")
        self.save_both()

    def read_data(self):
        # handleReadData @0x21360..0x2251c
        self.tr = []
        if not self.net_on:
            return
        if self.rle(0x810) <= 0x3FF:
            return
        off0 = self.bi(0x810)
        off4 = self.bi(0x814)
        off8 = self.bi(0x818)
        offc = self.bi(0x81C)
        if (self.rle(4) >= 0 and self.rle(4) == off0 and
                self.rle(8) == off4 and self.rle(0xC) == offc):
            return
        if off0 < 1 or off0 > 15:
            self.comun(off0, off4, offc)
            return
        if off0 == 1:
            if off4 == 4:
                aa = self.bi(0x424)
                bb = self.bi(0x428)
                if aa == 0xD or aa == 0xE:
                    s = STRS[0x7549C if aa == 0xD else 0x75510]
                    self.t_close()
                    self.msg[0:len(s)] = s
                    self.t_pinfo_msg(0, -1, len(s), 0xF03300, -1, 1)
                self.tr.append("H nssd %d" % (1 if bb <= 0 else 0))
                self.pkt(1, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            aa = self.bi(0x424)
            self.msg[0:aa] = self.net[0x428:0x428 + aa]
            self.msg[aa] = 0
            self.t_pinfo_msg(0x75569, 0xFFF9D7, aa, 0x1A, 0xFFAD33, -1)
            self.tr.append("H gsmenu 16")
            self.tr.append("H sel 0")
            self.net[0] = 0
            self.comun(off0, off4, offc)
            return
        if off0 == 2:
            if off4 == 4:
                self.pkt(2, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            aa = self.bi(0x424)
            self.tr.append("H sgr %d" % aa)
            if aa != 5:
                self.t_pinfo_str(0, -1, 0x75576, 0xF03300, -1, 1)
                self.net[0] = 0
                self.comun(off0, off4, offc)
                return
            rk = self.ranking
            for fila in range(4):
                for col in range(8):
                    cell = fila * 0x80 + 0x18 + col * 0x10
                    v = self.bi(0x410 + cell)
                    v2 = self.bi(0x410 + cell + 8)
                    v3 = self.bi(0x410 + cell + 0xC)
                    o = 0xA0 + fila * 0x20 + col * 4
                    rk[o:o + 4] = struct.pack("<i", v)
                    no = fila * 0x28 + col * 5
                    rk[no:no + 4] = self.net[0x414 + cell:0x418 + cell]
                    rk[no + 4] = 0
                    rk[o + 0x120:o + 0x124] = struct.pack("<i", v2)
                    rk[o + 0x140:o + 0x144] = struct.pack("<i", v3)
            self.tr.append("H ptype 0")
            self.tr.append("H gsmenu 20")
            self.net[0] = 0
            self.comun(off0, off4, offc)
            return
        if off0 == 3:
            if off4 == 5:
                self.pkt(3, 2)
                self.comun(off0, off4, offc)
                return
            if off4 == 4:
                self.pkt(3, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            self.tr.append("H up")
            self.t_pinfo_str(0, -1, 0x75599, 0xFFF9D7, -1, 1)
            self.tr.append("H pnext 0")
            self.net[0] = 0
            self.comun(off0, off4, offc)
            return
        if off0 == 4:
            if off4 == 1:
                self.g79234 = 0
                self.g79238 = offc
                self.net[0x12414:0x12418] = b"\0" * 4
                self.temp(off8)
                self.pkt(4, 5)
                self.comun(off0, off4, offc)
                return
            if off4 == 2:
                self.g79234 += 1
                self.temp(off8)
                if offc != 0:
                    self.pkt(4, 5)
                    self.comun(off0, off4, offc)
                    return
                self.recovery()
                self.pkt(4, 6)
                self.comun(off0, off4, offc)
                return
            if off4 == 3:
                self.tr.append("H down")
                self.t_pinfo_str(0, -1, 0x755B2, 0xFFF9D7, -1, 1)
                self.tr.append("H pnext 0")
                self.net[0] = 0
                self.comun(off0, off4, offc)
                return
            self.comun(off0, off4, offc)
            return
        if off0 == 5:
            item = self.gitem if self.giftitem else None
            if off4 == 4:
                aa = self.bi(0x424)
                if aa == 0xD or aa == 0xE:
                    self.t_close()
                    self.t_pinfo_str(0, -1,
                                     0x7549C if aa == 0xD else 0x75510,
                                     0xF03300, -1, 1)
                self.pkt(5, 1)
                self.comun(off0, off4, offc)
                return
            if off4 == 5:
                aa = self.bi(0x424)
                if aa == 0xA:
                    idv = struct.unpack("<H", bytes(item[0:2]))[0] \
                        if item else 0
                    idv = s16(idv)
                    self.tr.append("H rmiu %d 1 %d" %
                                   (idv, sx8(self.v_sgi & 0xff)))
                self.pkt(5, 2)
                self.comun(off0, off4, offc)
                return
            if off4 == 6:
                aa = self.bi(0x424)
                self.t_close()
                if aa >= 0:
                    self.tr.append("H sgi -1")
                    if aa == 0:
                        buf = STRS[0x755CB]
                    else:
                        buf = STRS[0x75630].replace(b"%d",
                                                    str(aa).encode())
                    self.t_pinfo(0, -1, buf, 0xFFF9D7, -1, 1)
                else:
                    self.t_pinfo_str(0, -1, 0x756CF, 0xF03300, -1, 1)
                self.comun(off0, off4, offc)
                return
            self.comun(off0, off4, offc)
            return
        if off0 == 6:
            gift = self.giftlist
            if off4 == 4:
                aa = self.bi(0x424)
                if aa == 0xD or aa == 0xE:
                    self.t_close()
                    self.t_pinfo_str(0, -1,
                                     0x7549C if aa == 0xD else 0x75510,
                                     0xF03300, -1, 1)
                self.pkt(6, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            cursor = self.parse_gift_list(gift, 0x14)
            b = self.bi(0x410 + cursor)
            cursor += 4
            self.msg[0:b] = self.net[0x414 + cursor - 4:
                                     0x414 + cursor - 4 + b]
            self.msg[b] = 0
            self.t_pinfo_msg(0x75569, 0xFFF9D7, b, 0x1A, 0xFFAD33, -1)
            if gift[0] == 0:
                self.tr.append("H ptype 0")
            if struct.unpack("<i", bytes(gift[8:12]))[0] <= 0:
                self.t_pinfo_str(0, -1, 0x75749, 0xF03300, -1, 1)
                self.t_close()
            self.tr.append("H menu 13 1")
            self.net[0] = 0
            self.comun(off0, off4, offc)
            return
        if off0 == 7:
            gift = self.giftlist
            if off4 == 4:
                self.pkt(7, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            cursor = self.parse_gift_list(gift, 0x14)
            item = bytearray(0x6A)
            idv = self.b2s(0x410 + cursor)
            item[0:2] = struct.pack("<H", idv & 0xffff)
            if idv < 0:
                self.case7_pop()
                self.comun(off0, off4, offc)
                return
            lvl = self.b2s(0x410 + cursor + 2)
            item[2:4] = struct.pack("<H", lvl & 0xffff)
            item[4] = self.net[0x414 + cursor]
            for k in range(3):
                v = self.b2s(0x410 + cursor + 5 + 2 * k)
                item[6 + 2 * k:8 + 2 * k] = struct.pack("<H", v & 0xffff)
            item[0xC] = self.net[0x41B + cursor]
            item[0xE:0x10] = struct.pack(
                "<H", self.b2s(0x410 + cursor + 0xC) & 0xffff)
            item[0x10:0x12] = struct.pack(
                "<H", self.b2s(0x410 + cursor + 0xE) & 0xffff)
            item[0x12] = self.net[0x420 + cursor]
            item[0x14:0x16] = struct.pack(
                "<H", self.b2s(0x410 + cursor + 0x11) & 0xffff)
            item[0x16:0x18] = struct.pack(
                "<H", self.b2s(0x410 + cursor + 0x13) & 0xffff)
            for k in range(6):
                item[0x18 + k] = self.net[0x425 + cursor + k]
            for k in range(6):
                v = self.b2s(0x410 + cursor + 0x1B + 2 * k)
                item[0x1E + 2 * k:0x20 + 2 * k] = \
                    struct.pack("<H", v & 0xffff)
            ln = self.bi(0x410 + cursor + 0x27)
            item[0x2A:0x2A + ln] = self.net[0x43B + cursor:
                                            0x43B + cursor + ln]
            item[0x2A + ln] = 0
            self.tr.append("H iit %d -> %d" % (idv, self.v_iit))
            idx = self.v_iit
            if idx == 0:
                inv = self.inv
                hud = sx8(self.s8_792f8)
            elif idx == 2:
                inv = self.inv2
                hud = sx8(self.s8_79310)
            else:
                self.case7_pop()
                self.comun(off0, off4, offc)
                return
            self.tr.append("H sei %d -> %d" % (hud, self.v_sei))
            slot = self.v_sei
            it12 = sx8(item[0x12])
            self.tr.append("H pti %d %d %d" % (idv, lvl, it12))
            inv[slot * 0x6A:slot * 0x6A + 0x6A] = item
            self.case7_pop()
            self.comun(off0, off4, offc)
            return
        if off0 in (8, 11):
            if off4 == 4:
                self.read_cash_packages()
                self.pkt(off0, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            aa = self.bi(0x424)
            self.msg[0:aa] = self.net[0x428:0x428 + aa]
            self.msg[aa] = 0
            self.t_pinfo_msg(0x75569, 0xFFF9D7, aa, 0x1A, 0xFFAD33, -1)
            self.tr.append("H menu %d 1" % (0xE if off0 == 8 else 0x10))
            self.net[0] = 0
            self.comun(off0, off4, offc)
            return
        if off0 == 9:
            aa = self.bi(0x424)
            if aa < 0 or aa > 4:
                self.net[0] = 0
                self.comun(off0, off4, offc)
                return
            if aa == 0:
                self.package_popup()
                self.t_pinfo_str(0, -1, 0x7577D, 0xFFF9D7, -1, 1)
                self.save_both()
            else:
                addr = {1: 0x75796, 2: 0x757E9,
                        3: 0x75840, 4: 0x758B8}[aa]
                self.t_pinfo_str(0, -1, addr, 0xF03300, -1, 1)
            self.net[0] = 0
            self.comun(off0, off4, offc)
            return
        if off0 == 10:
            if off4 == 4:
                aa = self.bi(0x424)
                if aa == 0xD or aa == 0xE:
                    self.t_close()
                    self.t_pinfo_str(0, -1,
                                     0x7549C if aa == 0xD else 0x75510,
                                     0xF03300, -1, 1)
                self.pkt(0xA, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            aa = self.bi(0x424)
            if aa < 0 or aa > 4:
                self.t_close()
                self.comun(off0, off4, offc)
                return
            if aa == 0:
                self.tr.append("H ptype 0")
                u = self.unit
                u[0x1C:0x20] = u[0x20:0x24]
                u[0x24:0x28] = u[0x28:0x2C]
                self.tr.append("H ustat 0")
                self.g7931c = 0x12
                self.g79320 = 0x1E
                self.tr.append("H playst 2")
                self.tr.append("H playing 1")
            else:
                addr = {1: 0x75796, 2: 0x757E9,
                        3: 0x75840, 4: 0x758B8}[aa]
                self.t_pinfo_str(0, -1, addr, 0xF03300, -1, 1)
            self.t_close()
            self.comun(off0, off4, offc)
            return
        if off0 == 12:
            aa = self.bi(0x424)
            if off4 == 4:
                self.pkt(0xC, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            if aa != 0 and aa != 1:
                self.net[0] = 0
                self.comun(off0, off4, offc)
                return
            if aa == 1:
                self.t_pinfo_str(0, -1, 0x75796, 0xF03300, -1, 1)
                self.net[0] = 0
                self.comun(off0, off4, offc)
                return
            cash = self.cashlist
            cnt = struct.unpack(
                "<i", bytes(cash[(self.select + 0x3C) * 16:
                                (self.select + 0x3C) * 16 + 4]))[0]
            for _ in range(cnt):
                hud = sx8(self.s8_792f8)
                self.tr.append("H iufi %d 785 -> %d" %
                               (hud, self.v_iufi))
                r = self.v_iufi
                self.tr.append("H useit 785 %d -> %d" %
                               (r, self.v_useit))
                if self.v_useit == 0:
                    self.t_pinfo_str(0, -1, 0x7590F, 0xF03300, -1, 1)
                    self.net[0] = 0
                    self.comun(off0, off4, offc)
                    return
            self.package_popup()
            self.t_pinfo_str(0, -1, 0x7577D, 0xFFF9D7, -1, 1)
            self.save_both()
            self.net[0] = 0
            self.comun(off0, off4, offc)
            return
        if off0 == 13:
            if off4 == 4:
                aa = self.bi(0x424)
                if aa == 0xD or aa == 0xE:
                    self.t_close()
                    self.t_pinfo_str(0, -1,
                                     0x7549C if aa == 0xD else 0x75510,
                                     0xF03300, -1, 1)
                self.pkt(0xD, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            self.tr.append("H ccds")
            cd = self.cdstruct
            cd[2] = self.net[0x424]
            cd[3] = self.net[0x425]
            cd[0] = self.net[0x426]
            cd[1] = self.net[0x427]
            cd[8:12] = struct.pack("<i", self.bi(0x428))
            self.tr.append("H menu 18 1")
            self.tr.append("H hcdq")
            self.net[0] = 0
            self.comun(off0, off4, offc)
            return
        if off0 == 14:
            play = self.play
            if off4 == 4:
                self.pkt(0xE, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            aa = self.bi(0x424)
            if aa < 0 or aa > 4:
                self.t_close()
                self.comun(off0, off4, offc)
                return
            if aa == 0:
                bb = self.bi(0x428)
                self.msg[0:bb] = self.net[0x42C:0x42C + bb]
                self.msg[bb] = 0
                self.t_pinfo_msg(0x75569, 0xFFF9D7, bb, 0x1A,
                                 0xFFAD33, -1)
                cd = self.cdstruct
                if sx8(cd[4]) == 2:
                    self.tr.append("H rmi 787 1")
                self.save_both()
                play[2:4] = struct.pack("<H", self.cis & 0xffff)
                u = self.unit
                play[4:6] = u[0x92:0x94]
                play[6:8] = u[0x94:0x96]
                play[0] = 1
                self.u16t = 0xC7
                self.tr.append("H cotp 27 -> %d" % self.v_cotp)
                u[0x92:0x94] = struct.pack("<H", self.v_cotp & 0xffff)
                self.tr.append("H cotp 46 -> %d" % self.v_cotp)
                u[0x94:0x96] = struct.pack("<H", self.v_cotp & 0xffff)
                self.tr.append("H ustat 0")
                self.tr.append("H cimc")
                self.tr.append("H playst 2")
                self.tr.append("H playing 0")
                self.tr.append("H fcds")
            else:
                addr = {1: 0x75796, 2: 0x757E9,
                        3: 0x75840, 4: 0x758B8}[aa]
                self.t_pinfo_str(0, -1, addr, 0xF03300, -1, 1)
            self.t_close()
            self.comun(off0, off4, offc)
            return
        if off0 == 15:
            if off4 == 4:
                self.pkt(0xF, 1)
                self.comun(off0, off4, offc)
                return
            if off4 != 6:
                self.comun(off0, off4, offc)
                return
            self.t_close()
            self.tr.append("H fcdi")
            self.cnt79274[sx8(self.g7927c)] += 1
            self.comun(off0, off4, offc)
            return


def dumps(m):
    out = []
    out.append("N0" + hx(m.net[0:0x10]))
    out.append("T %d" % m.trio)
    out.append("S %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d"
               " %d %d %d" % (
                   m.g79234, m.g79238, m.g79304, m.g7931c, m.g79320,
                   m.v_sgi,
                   m.c_closes, m.c_nssd, m.c_up, m.c_down, m.c_sgr,
                   m.c_ccil, m.c_cpi, m.c_fcdi, m.c_cimc,
                   m.c_fcds, m.c_ccds, m.c_hcdq,
                   m.cnt79274[0], m.cnt79274[1], m.cnt79274[2]))
    out.append("M" + hx(m.msg[0:0x20]))
    out.append("IV" + hx(m.inv[0:0x14]))
    out.append("I2" + hx(m.inv2[0:0x14]))
    out.append("U1" + hx(m.unit[0x18:0x2C]))
    out.append("U2" + hx(m.unit[0x90:0x98]))
    out.append("GT" + hx(m.giftlist[0:0x10]))
    out.append("CS" + hx(m.cashlist[0:0x40]))
    out.append("CN" + hx(m.cashlist[0x1E0:0x220]))
    out.append("PK" + hx(struct.pack("<16i", *m.pkglist[0:16])))
    out.append("RK" + hx(m.ranking[0:0x30]))
    out.append("R2" + hx(m.ranking[0xA0:0xD0]))
    out.append("CD" + hx(m.cdstruct[0:0xC]))
    out.append("PL" + hx(m.play[0:0x10]))
    out.append("W" + hx(m.net[0xC14:0xC34]))
    out.append("C %d" % m.rle(0x12414))
    return out


def scenario(name, commands, setup=None):
    global checks
    m = M()
    if setup:
        setup(m)
    exp = []
    i = 0
    while i < len(commands):
        c = commands[i]
        if c == "init":
            m = M()
            if setup:
                setup(m)
            i += 1
        elif c == "neton":
            m.net_on = True
            i += 1
        elif c == "netoff":
            m.net_on = False
            i += 1
        elif c == "poke":
            off = int(commands[i + 1], 0)
            i += 2
            h = ""
            while commands[i] != "end":
                h += commands[i]
                i += 1
            i += 1
            m.net[off:off + len(h) // 2] = bytes.fromhex(h)
        elif c == "ipoke":
            off = int(commands[i + 1], 0)
            m.net[off:off + 4] = struct.pack("<i", int(commands[i + 2], 0))
            i += 3
        elif c == "pkt":
            r = m.pkt(int(commands[i + 1], 0), int(commands[i + 2], 0))
            i += 3
            exp.append("R %d" % r)
            exp.append("N" + hx(m.net[0:0x90]))
            exp.append("T %d" % m.trio)
        elif c == "wdb":
            dst = m.wdb(int(commands[i + 1], 0))
            i += 2
            exp.append("P %d" % dst)
            exp.append("W" + hx(m.net[0x24:0x44]))
            exp.append("C %d" % m.rle(0x12414))
        elif c == "rd":
            m.read_data()
            i += 1
            exp += m.tr + dumps(m)
        elif c == "state":
            i += 1
            exp += dumps(m)
        elif c == "idx":
            m.select = int(commands[i + 1], 0)
            i += 2
        elif c == "g7927c":
            m.g7927c = int(commands[i + 1], 0) & 0xff
            i += 2
        elif c == "cis":
            m.cis = int(commands[i + 1], 0)
            i += 2
        elif c == "iit":
            m.v_iit = int(commands[i + 1], 0)
            i += 2
        elif c == "sei":
            m.v_sei = int(commands[i + 1], 0)
            i += 2
        elif c == "iufi":
            m.v_iufi = int(commands[i + 1], 0)
            i += 2
        elif c == "useit":
            m.v_useit = int(commands[i + 1], 0)
            i += 2
        elif c == "ckpkg":
            m.v_ckpkg = int(commands[i + 1], 0)
            i += 2
        elif c == "pkgidx":
            m.v_pkgidx = int(commands[i + 1], 0)
            i += 2
        elif c == "cotp":
            m.v_cotp = int(commands[i + 1], 0)
            i += 2
        elif c == "pti":
            m.v_pti = int(commands[i + 1], 0)
            i += 2
        elif c == "g79234":
            m.g79234 = int(commands[i + 1], 0)
            i += 2
        elif c == "g79238":
            m.g79238 = int(commands[i + 1], 0)
            i += 2
        elif c == "cnt":
            m.cnt79274[int(commands[i + 1], 0)] = int(commands[i + 2], 0)
            i += 3
        elif c == "g792f8":
            m.s8_792f8 = int(commands[i + 1], 0)
            i += 2
        elif c in ("cdpoke", "playpoke", "giftpoke", "rankpoke",
                   "unitpoke", "caspoke"):
            buf = {"cdpoke": m.cdstruct, "playpoke": m.play,
                   "giftpoke": m.giftlist, "rankpoke": m.ranking,
                   "unitpoke": m.unit, "caspoke": m.net}[c]
            off = int(commands[i + 1], 0)
            i += 2
            h = ""
            while commands[i] != "end":
                h += commands[i]
                i += 1
            i += 1
            buf[off:off + len(h) // 2] = bytes.fromhex(h)
        elif c == "pkgpoke":
            m.pkglist[int(commands[i + 1], 0)] = int(commands[i + 2], 0)
            i += 3
        elif c == "giftitem":
            i += 1
            h = ""
            while commands[i] != "end":
                h += commands[i]
                i += 1
            i += 1
            n = len(h) // 2
            m.gitem[0:n] = bytes.fromhex(h)
            m.giftitem = True
        else:
            i += 1
    got = run(commands)
    if got != exp:
        print("FALLO %s:" % name)
        for i, (g, e) in enumerate(zip(got or [], exp)):
            if g != e:
                print("  linea %d: got %r" % (i, g))
                print("            exp %r" % e)
        if got is None or len(got) != len(exp):
            print("  len got %s exp %d" % (
                len(got) if got is not None else "None", len(exp)))
        return False
    checks += len(exp)
    return True


def INIT(c):
    return ["init", "neton"] + c


def RD(off0, off4, off8=0, offc=0):
    return ["ipoke", "0x810", str(off0),
            "ipoke", "0x814", str(off4),
            "ipoke", "0x818", str(off8),
            "ipoke", "0x81c", str(offc),
            "rd"]


def main():
    global checks
    if not build():
        return 1

    ok = True

    # S1: netoff -> no-op total (get_network_struct NULL).
    ok &= scenario("S1 netoff", ["init", "netoff"] +
                   RD(1, 4) + ["state", "neton"] + RD(0, 0), None)

    # S2: tamano net[0x810] <= 0x3ff -> epilogo directo sin salida comun.
    ok &= scenario("S2 corto", INIT(["ipoke", "0x810", "1023"] +
                                    RD(1, 4)), None)

    # S3: anti-duplicado (net[4/8/0xc] ya iguales) -> epilogo directo.
    ok &= scenario("S3 antidup", INIT(["ipoke", "0x810", "1024",
                                       "ipoke", "0x814", "7"] +
                                      RD(7, 9, 0, 5) +
                                      ["state"] +
                                      RD(7, 9, 0, 5)), None)

    # S4: off0 fuera de rango (0 y 16) -> solo salida comun.
    ok &= scenario("S4 rango", INIT(RD(0, 4) + RD(16, 4)), None)

    # S5: case 1 off4==4 con aa=0xd/0xe/otro y bb<=0/>0.
    ok &= scenario("S5 case1 aa d", INIT(RD(1, 4, 0, 7) +
                                         ["poke", "0x424",
                                          "0000000d", "end"] +
                                         ["poke", "0x428", "00000000",
                                          "end"]), None)
    ok &= scenario("S5 case1 aa e", INIT(RD(1, 4, 0, 7) +
                                         ["poke", "0x424",
                                          "0000000e", "end"] +
                                         ["poke", "0x428", "00000005",
                                          "end"]), None)
    ok &= scenario("S5 case1 aa otro", INIT(RD(1, 4, 0, 7) +
                                            ["poke", "0x424",
                                             "00000003", "end"] +
                                            ["poke", "0x428",
                                             "00000005", "end"]), None)

    # S6: case 1 off4==6 (nota compartida con case 2) y off4==5.
    ok &= scenario("S6 case1 nota", INIT(RD(1, 6, 0, 7) +
                                         ["poke", "0x424",
                                          "00000009", "end"] +
                                         ["poke", "0x428",
                                          "41424344", "end"]), None)
    ok &= scenario("S6 case1 off4=5", INIT(RD(1, 5)), None)

    # S7: case 2 ranking (a==5) / fallo (a!=5).
    ok &= scenario("S7 case2 ok", INIT(RD(2, 6, 0, 7) +
                                       ["poke", "0x424", "00000005",
                                        "end"] +
                                       ["poke", "0x438",
                                        "0000002a", "end"]), None)
    ok &= scenario("S7 case2 fail", INIT(RD(2, 6, 0, 7) +
                                         ["poke", "0x424", "00000006",
                                          "end"]), None)

    # S8: case 3 off4 = 4/5/6/otro.
    ok &= scenario("S8 case3", INIT(RD(3, 4) + RD(3, 5) + RD(3, 7) +
                                    RD(3, 6)), None)

    # S9: case 4 ==1 (sin recovery ni popup) y ==2 con offc != 0.
    ok &= scenario("S9 case4 1", INIT(RD(4, 1, 64, 7) +
                                      ["poke", "0x424",
                                       "00112233445566778899",
                                       "end"]), None)
    ok &= scenario("S9 case4 2 nz", INIT(RD(4, 2, 64, 9) +
                                         ["poke", "0x424",
                                          "00112233445566778899",
                                          "end"]), None)

    # S10: case 4 ==2 con offc == 0 (recovery + pkt 4,6).
    ok &= scenario("S10 case4 2 cero", INIT(RD(4, 2, 64, 0) +
                                            ["poke", "0x424",
                                             "00112233445566778899",
                                             "end"]), None)

    # S11: case 4 ==3 (descarga) y off4 otro.
    ok &= scenario("S11 case4 3", INIT(RD(4, 3, 64, 7) + RD(4, 9)),
                   None)

    # S12: case 5 off4 = 4 (aa d/e/otro).
    ok &= scenario("S12 case5 4d", INIT(RD(5, 4, 0, 7) +
                                        ["poke", "0x424", "0000000d",
                                         "end"]), None)
    ok &= scenario("S12 case5 4x", INIT(RD(5, 4, 0, 7) +
                                        ["poke", "0x424", "00000002",
                                         "end"]), None)

    # S13: case 5 off4 == 5 con aa == 0xa (removeItemFromInvenUseIdx
    # 0x62f88) y aa otro; con y sin gift item.
    ok &= scenario("S13 case5 5a", INIT(RD(5, 5, 0, 7) +
                                        ["poke", "0x424", "0000000a",
                                         "end"]), None)
    ok &= scenario("S13 case5 5b", INIT(RD(5, 5, 0, 7) +
                                        ["poke", "0x424", "0000000b",
                                         "end"] +
                                        ["giftitem", "2a01", "end"] +
                                        ["ipoke", "0x414", "-2"]), None)

    # S14: case 5 off4 == 6 con sprintf (aa 0 / aa 3 / aa negativo).
    ok &= scenario("S14 case5 6a", INIT(RD(5, 6, 0, 7) +
                                        ["poke", "0x424", "00000000",
                                         "end"]), None)
    ok &= scenario("S14 case5 6b", INIT(RD(5, 6, 0, 7) +
                                        ["poke", "0x424", "00000003",
                                         "end"]), None)
    ok &= scenario("S14 case5 6c", INIT(RD(5, 6, 0, 7) +
                                        ["poke", "0x424", "fffffff2",
                                         "end"]), None)

    # S15: case 6 off4 = 4 (aa d / otro) y off4 otro.
    ok &= scenario("S15 case6 4d", INIT(RD(6, 4, 0, 7) +
                                        ["poke", "0x424", "0000000d",
                                         "end"]), None)
    ok &= scenario("S15 case6 4x", INIT(RD(6, 4, 0, 7) +
                                        ["poke", "0x424", "00000001",
                                         "end"]), None)
    ok &= scenario("S15 case6 7", INIT(RD(6, 7)), None)

    # S16: case 6 off4 == 6 con parse_gift_list (0x1d018):
    # gift vacio (count 0) y gift con 2 entradas.
    ok &= scenario("S16 case6 vacio", INIT(RD(6, 6, 0, 7) +
                                           ["poke", "0x424",
                                            "00000004", "end"] +
                                           ["poke", "0x428",
                                            "00000000", "end"]), None)
    ok &= scenario("S16 case6 full", INIT(RD(6, 6, 0, 7) +
                                          ["poke", "0x424",
                                           "00000004", "end"] +
                                          ["poke", "0x428",
                                           "00000002", "end"] +
                                          ["poke", "0x430",
                                           "0000006100000002",
                                           "4142", "end"] +
                                          ["poke", "0x43c",
                                           "00000003", "end"] +
                                          ["poke", "0x440",
                                           "00000004", "end"] +
                                          ["poke", "0x444",
                                           "00000002", "end"] +
                                          ["poke", "0x448",
                                           "4344", "end"]), None)

    # S17: case 7 off4 = 4 / off4 otro.
    ok &= scenario("S17 case7 4", INIT(RD(7, 4) + RD(7, 7)), None)

    # S18: case 7 off4 == 6 con id < 0 (popup directo).
    ok &= scenario("S18 case7 neg", INIT(RD(7, 6, 0, 7) +
                                         ["poke", "0x424",
                                          "00000004", "end"] +
                                         ["poke", "0x428",
                                          "00000000", "end"] +
                                         ["poke", "0x430",
                                          "ffff0002", "end"]), None)

    # S19: case 7 exito con iit=0 (inven principal) y datos completos.
    ok &= scenario("S19 case7 ok", INIT(RD(7, 6, 0, 7) +
                                        ["iit", "0", "sei", "1",
                                         "poke", "0x424",
                                         "00000004", "end"] +
                                        ["poke", "0x428",
                                         "00000000", "end"] +
                                        ["poke", "0x430",
                                         "0015000200010003000400",
                                         "05", "end"] +
                                        ["poke", "0x43c",
                                         "0000000200000003", "end"] +
                                        ["poke", "0x448",
                                         "0000000400000005000600",
                                         "07", "end"] +
                                        ["poke", "0x454",
                                         "0000000200000008", "end"] +
                                        ["poke", "0x45c",
                                         "0000000300000004000500",
                                         "06", "end"] +
                                        ["poke", "0x468",
                                         "0000000200000009", "end"]), None)

    # S20: case 7 con iit=2 (inven secundario) e iit=3 (popup).
    ok &= scenario("S20 case7 iit2", INIT(RD(7, 6, 0, 7) +
                                          ["iit", "2", "sei", "0",
                                           "poke", "0x424",
                                           "00000004", "end"] +
                                          ["poke", "0x428",
                                           "00000000", "end"] +
                                          ["poke", "0x430",
                                           "0016000200010003000400",
                                           "05", "end"] +
                                          ["poke", "0x43c",
                                           "0000000200000003", "end"] +
                                          ["poke", "0x448",
                                           "0000000400000005000600",
                                           "07", "end"] +
                                          ["poke", "0x454",
                                           "0000000200000008", "end"] +
                                          ["poke", "0x45c",
                                           "0000000300000004000500",
                                           "06", "end"] +
                                          ["poke", "0x468",
                                           "0000000200000009", "end"]),
                   None)
    ok &= scenario("S20 case7 iit3", INIT(RD(7, 6, 0, 7) +
                                          ["iit", "3",
                                           "poke", "0x424",
                                           "00000004", "end"] +
                                          ["poke", "0x428",
                                           "00000000", "end"] +
                                          ["poke", "0x430",
                                           "0017000200010003000400",
                                           "05", "end"]), None)

    # S21: case 8 off4 == 4 (cash loop stride variable + paquetes).
    ok &= scenario("S21 case8 4", INIT(RD(8, 4, 0, 7) +
                                       ["poke", "0x424",
                                        "000000020000000a", "end"] +
                                       ["poke", "0x428",
                                        "000000010000000200000003",
                                        "00000004000000024142", "end"] +
                                       ["poke", "0x440",
                                        "000000050000000600000007",
                                        "00000008000000034343", "end"] +
                                       ["poke", "0x45c",
                                        "000000110000001200000013",
                                        "000000140000001500000016",
                                        "000000170000001800000019",
                                        "0000001a0000001b0000001c",
                                        "end"] +
                                       ["poke", "0x488",
                                        "000000210000002200000023",
                                        "000000240000002500000026",
                                        "000000270000002800000029",
                                        "0000002a0000002b0000002c",
                                        "end"] +
                                       ["poke", "0x4b4",
                                        "000000310000003200000033",
                                        "000000340000003500000036",
                                        "000000370000003800000039",
                                        "0000003a0000003b0000003c",
                                        "end"] +
                                       ["poke", "0x4e0",
                                        "000000410000004200000043",
                                        "000000440000004500000046",
                                        "000000470000004800000049",
                                        "0000004a0000004b0000004c",
                                        "end"] +
                                       ["poke", "0x50c",
                                        "000000510000005200000053",
                                        "000000540000005500000056",
                                        "000000570000005800000059",
                                        "0000005a0000005b0000005c",
                                        "end"] +
                                       ["poke", "0x5f0", "0000000d",
                                        "end"]), None)

    # S22: case 8 off4 == 6 (nota + menu 0xe).
    ok &= scenario("S22 case8 6", INIT(RD(8, 6, 0, 7) +
                                       ["poke", "0x424", "00000005",
                                        "end"] +
                                       ["poke", "0x428", "414243",
                                        "end"]), None)

    # S23: case 11 off4 == 4 y off4 == 6 (menu 0x10).
    ok &= scenario("S23 case11 4", INIT(RD(11, 4, 0, 7) +
                                        ["poke", "0x424",
                                         "000000010000000b", "end"] +
                                        ["poke", "0x428",
                                         "000000010000000200000003",
                                         "00000004000000034445", "end"] +
                                        ["poke", "0x444",
                                         "000000110000001200000013",
                                         "000000140000001500000016",
                                         "000000170000001800000019",
                                         "0000001a0000001b0000001c",
                                         "end"] +
                                        ["poke", "0x470",
                                         "000000210000002200000023",
                                         "000000240000002500000026",
                                         "000000270000002800000029",
                                         "0000002a0000002b0000002c",
                                         "end"] +
                                        ["poke", "0x49c",
                                         "000000310000003200000033",
                                         "000000340000003500000036",
                                         "000000370000003800000039",
                                         "0000003a0000003b0000003c",
                                         "end"] +
                                        ["poke", "0x4c8",
                                         "000000410000004200000043",
                                         "000000440000004500000046",
                                         "000000470000004800000049",
                                         "0000004a0000004b0000004c",
                                         "end"] +
                                        ["poke", "0x4f4",
                                         "000000510000005200000053",
                                         "000000540000005500000056",
                                         "000000570000005800000059",
                                         "0000005a0000005b0000005c",
                                         "end"] +
                                        ["poke", "0x5e0", "0000000e",
                                         "end"]), None)
    ok &= scenario("S23 case11 6", INIT(RD(11, 6, 0, 7) +
                                        ["poke", "0x424", "00000004",
                                         "end"] +
                                        ["poke", "0x428", "5859",
                                         "end"]), None)

    # S24: case 9 con a = 0..4 y a fuera de rango.
    ok &= scenario("S24 case9 0", INIT(RD(9, 6, 0, 7) +
                                       ["ckpkg", "7", "pkgidx", "3",
                                        "poke", "0x424", "00000000",
                                        "end"]), None)
    for av in (1, 2, 3, 4, 9, -1):
        ok &= scenario("S24 case9 a%d" % av,
                       INIT(RD(9, 6, 0, 7) +
                            ["poke", "0x424",
                             "%08x" % (av & 0xffffffff), "end"]), None)

    # S25: case 10 off4 == 4 (aa d/otro) y off4 == 6 a=0 (unit).
    ok &= scenario("S25 case10 4", INIT(RD(10, 4, 0, 7) +
                                        ["poke", "0x424", "0000000e",
                                         "end"]), None)
    ok &= scenario("S25 case10 4x", INIT(RD(10, 4, 0, 7) +
                                          ["poke", "0x424", "00000001",
                                           "end"]), None)
    ok &= scenario("S25 case10 0", INIT(RD(10, 6, 0, 7) +
                                        ["unitpoke", "0x1c",
                                         "0a0b0c0d0e0f1011", "end"] +
                                        ["unitpoke", "0x20",
                                         "1a1b1c1d1e1f2021", "end"] +
                                        ["poke", "0x424", "00000000",
                                         "end"]), None)
    ok &= scenario("S25 case10 fail", INIT(RD(10, 6, 0, 7) +
                                           ["poke", "0x424", "00000002",
                                            "end"]), None)
    ok &= scenario("S25 case10 raro", INIT(RD(10, 6, 0, 7) +
                                            ["poke", "0x424", "00000007",
                                             "end"]), None)

    # S26: case 12 off4 == 4 / aa == 1 / aa otro.
    ok &= scenario("S26 case12 4", INIT(RD(12, 4)), None)
    ok &= scenario("S26 case12 1", INIT(RD(12, 6, 0, 7) +
                                        ["poke", "0x424", "00000001",
                                         "end"]), None)
    ok &= scenario("S26 case12 raro", INIT(RD(12, 6, 0, 7) +
                                            ["poke", "0x424", "00000002",
                                             "end"]), None)

    # S27: case 12 aa == 0 con useItem fallo (popup 0x7590f).
    ok &= scenario("S27 case12 fallo", INIT(RD(12, 6, 0, 7) +
                                             ["useit", "0",
                                              "poke", "0x424",
                                              "00000000", "end"] +
                                             ["cashpoke", "0x3e0",
                                              "02000000", "end"]), None)

    # S28: case 12 aa == 0 con useItem OK (loop completo +
    # package_popup via 0x224e0).
    ok &= scenario("S28 case12 ok", INIT(RD(12, 6, 0, 7) +
                                         ["useit", "1", "ckpkg", "0",
                                          "poke", "0x424", "00000000",
                                          "end"] +
                                         ["cashpoke", "0x3e0",
                                          "02000000", "end"] +
                                         ["cashpoke", "0x20",
                                          "2b000000", "end"] +
                                         ["cashpoke", "0x200",
                                          "16000000", "end"]), None)

    # S29: case 13 off4 = 4 (aa d/otro) y off4 == 6 (5 getters +
    # handleCashDungeonQuestion).
    ok &= scenario("S29 case13 4", INIT(RD(13, 4, 0, 7) +
                                        ["poke", "0x424", "0000000e",
                                         "end"]), None)
    ok &= scenario("S29 case13 4x", INIT(RD(13, 4, 0, 7) +
                                         ["poke", "0x424", "00000001",
                                          "end"]), None)
    ok &= scenario("S29 case13 6", INIT(RD(13, 6, 0, 7) +
                                        ["poke", "0x424",
                                         "aabbccdd", "end"] +
                                        ["poke", "0x428", "0000002a",
                                         "end"]), None)
    ok &= scenario("S29 case13 7", INIT(RD(13, 7)), None)

    # S30: case 14 off4 == 4 y off4 == 6 a=0 (secuencia larga).
    ok &= scenario("S30 case14 4", INIT(RD(14, 4) + RD(14, 7)), None)
    ok &= scenario("S30 case14 0", INIT(RD(14, 6, 0, 7) +
                                        ["poke", "0x424", "00000000",
                                         "end"] +
                                        ["poke", "0x428", "00000004",
                                         "end"] +
                                        ["poke", "0x42c", "41424344",
                                         "end"] +
                                        ["cdpoke", "4", "02", "end"] +
                                        ["unitpoke", "0x92", "3c00",
                                         "end"] +
                                        ["unitpoke", "0x94", "4600",
                                         "end"] +
                                        ["cotp", "1234", "cis", "4321",
                                         "playpoke", "8", "beef",
                                         "end"]), None)
    ok &= scenario("S30 case14 fail", INIT(RD(14, 6, 0, 7) +
                                           ["poke", "0x424", "00000003",
                                            "end"]), None)
    ok &= scenario("S30 case14 raro", INIT(RD(14, 6, 0, 7) +
                                            ["poke", "0x424", "00000005",
                                             "end"]), None)

    # S31: case 15 off4 = 4/6/otro (contador cnt_79274 con slot
    # (s8)*0x7927c negativo).
    ok &= scenario("S31 case15", INIT(RD(15, 4) + RD(15, 7) +
                                      RD(15, 6) + ["state"] +
                                      RD(15, 6) + ["state"]), None)
    ok &= scenario("S31 case15 neg", INIT(["g7927c", "254"] +
                                          RD(15, 6) + ["state"]), None)

    # S32: variantes con g79234/g79238/cnt pre-cargados (case 4 ==1
    # los resetea; case 15 los incrementa).
    ok &= scenario("S32 pre", INIT(["g79234", "5", "g79238", "9",
                                    "cnt", "1", "77"] +
                                   RD(4, 1, 32, 3) +
                                   ["poke", "0x424",
                                    "aabbccddeeff0011", "end"] +
                                   ["state", "rd", "state"] +
                                   RD(15, 6) + ["state"]), None)

    print("save_readdata_test: %d checks OK" % checks if ok
          else "save_readdata_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
