#!/usr/bin/env python3
# save_recovery_test.py — espejo independiente de setSendSaveData
# @ELF 0x1d37c..0x1d412 y makeRecoverySaveData @0x1d42c..0x1d4ae
# (u119). Compila tests/u119_recovery_golden.c + port/src/save.c y
# compara contra la formula recalculada en Python desde el asm, sin
# llamar al C.
#
# Algoritmo del asm (verificado 1:1, u119): ambas usan la base del
# struct de red (getNetworkStruct @0x6b070, hook) y el buffer
# base+0xc14. setSendSaveData: bucle i = 0..4 (r6 @0x1d3c0-0x1d40a)
# sobre los nombres ["save0","save1","save2","shareData","list"]
# (literales 0x65766173/0x72616873/0x74614465/0x7473696c +
# 0x30/0x31/0x32/0x61, construidos en pila @0x1d392-0x1d3bc):
#   len = getFileSize(nombre) bl 0x6be34 @0x1d3ca (JNI_GetDataSize
#   @0x1c304); len > 0 @0x1d3d0 -> UTIL_IntToByte(len, buf, off)
#   bl 0x6bd8c @0x1d3d8 (4 bytes BIG-endian @0x6bd8c-9c),
#   buf[off+4] = i strb @0x1d3e6, FILE_LoadNSData(nombre, buf+off+5,
#   len) bl 0x6c220 @0x1d3f0 (retorno descartado), off += 5 + len
#   @0x1d3f4-f6; len <= 0 -> UTIL_IntToByte(0, buf, off) @0x1d3fc-400
#   y off += 4 @0x1d404. Retorna off (adds r0, r5 @0x1d40e).
# makeRecoverySaveData: bucle fijo de 5 iteraciones (r6 = 5..1
# @0x1d45e, 0x1d4a4-a8): len = UTIL_ByteToInt(buf, off) bl 0x6bd74
# @0x1d474 (BE32 con signo, ldrsb @0x6bd74-7a); len > 0 -> idx =
# (s8)buf[off+4] ldrsb @0x1d486-8 (byte escrito por setSendSaveData),
# FILE_SaveNSData(nombre[idx], buf+off+5, len) bl 0x6c214 @0x1d498
# (retorno descartado), off += 5 + len @0x1d49c-9e; len <= 0 ->
# off += 4 @0x1d4a2. Sin retorno observable (r0 basura).
import os
import random
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u119_recovery_bin"

NAMES = ["save0", "save1", "save2", "shareData", "list"]

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u119_recovery_golden.c"),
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
    p = subprocess.run([BIN], input="\n".join(" ".join(c) for c in commands) + "\n",
                       capture_output=True, text=True)
    if p.returncode != 0:
        print("driver rc=%d stderr=%s" % (p.returncode, p.stderr))
        return None
    return p.stdout.strip().split("\n")


def hx(data):
    return "B" + "".join(" %02x" % b for b in data)


class Model:
    def __init__(self):
        self.net = bytearray(0x1000)
        self.fsize = [0] * 5
        self.fdata = [b""] * 5
        self.netoff = False
        self.saved = []

    def poke(self, off, data):
        self.net[0xc14 + off:0xc14 + off + len(data)] = data

    def snd(self):
        if self.netoff:
            return 0
        off = 0
        for i in range(5):
            ln = self.fsize[i]
            if ln > 0:
                self.net[0xc14 + off:0xc14 + off + 4] = struct.pack(">i", ln)
                self.net[0xc14 + off + 4] = i
                self.net[0xc14 + off + 5:0xc14 + off + 5 + ln] = \
                    self.fdata[i][:ln]
                off += 5 + ln
            else:
                self.net[0xc14 + off:0xc14 + off + 4] = struct.pack(">i", 0)
                off += 4
        return off

    def rec(self):
        self.saved = []
        if self.netoff:
            return []
        off = 0
        for _ in range(5):
            ln = struct.unpack(
                ">i", bytes(self.net[0xc14 + off:0xc14 + off + 4]))[0]
            if ln > 0:
                idx = self.net[0xc14 + off + 4]
                if idx >= 128:
                    idx -= 256
                if 0 <= idx < 5:
                    self.saved.append(
                        (idx, NAMES[idx],
                         bytes(self.net[0xc14 + off + 5:0xc14 + off + 5 + ln])))
                off += 5 + ln
            else:
                off += 4
        return self.saved

    def snd_lines(self):
        r = self.snd()
        out = ["R %d" % r]
        if r > 0:
            out.append(hx(bytes(self.net[0xc14:0xc14 + r])))
        return out

    def rec_lines(self):
        self.rec()
        return ["S %d %s %s" % (i, n, hx(d)) for (i, n, d) in self.saved]


def scenario(name, commands, expected, model):
    global checks
    got = run(commands)
    exp = list(expected)
    if got != exp:
        print("FALLO %s:" % name)
        for i, (g, e) in enumerate(zip(got, exp)):
            if g != e:
                print("  linea %d: got %r exp %r" % (i, g, e))
        if len(got) != len(exp):
            print("  len got %d exp %d" % (len(got), len(exp)))
        return False
    checks += len(exp)
    assert model is not None
    return True


def main():
    if not build():
        return 1

    ok = True

    # S1: setSendSaveData con mezcla de ficheros presentes y ausentes +
    # makeRecoverySaveData re-grabando solo los presentes (orden del
    # buffer) + segunda rec sin nada (el buffer no cambia).
    m = Model()
    m.fsize = [6, 0, 3, 0, 4]
    m.fdata[0] = bytes.fromhex("deadbeefcafe")
    m.fdata[2] = bytes.fromhex("010203")
    m.fdata[4] = bytes.fromhex("ffffff00")
    exp = m.snd_lines() + m.rec_lines()
    ok &= scenario("S1 mezcla presente/ausente", [
        ["init"],
        ["gsize", "0", "6"],
        ["fload", "0"] + ["%02x" % b for b in m.fdata[0]] + ["end"],
        ["gsize", "2", "3"],
        ["fload", "2"] + ["%02x" % b for b in m.fdata[2]] + ["end"],
        ["gsize", "4", "4"],
        ["fload", "4"] + ["%02x" % b for b in m.fdata[4]] + ["end"],
        ["snd"],
        ["rec"],
    ], exp, m)

    # S2: los 5 ficheros ausentes -> 5 entradas BE32 0 (off = 20) y
    # rec sin grabs.
    m = Model()
    exp = m.snd_lines() + m.rec_lines()
    ok &= scenario("S2 todos ausentes", [
        ["init"],
        ["snd"],
        ["rec"],
    ], exp, m)

    # S3: roundtrip completo con payloads grandes y bytes 0x00/0xff.
    m = Model()
    rnd = random.Random(7)
    for i in range(5):
        n = 0x40
        m.fsize[i] = n
        m.fdata[i] = bytes(rnd.randrange(256) for _ in range(n))
    exp = m.snd_lines() + m.rec_lines()
    ok &= scenario("S3 roundtrip grande", [
        ["init"],
        ["gsize", "0", "64"], ["fload", "0"] + ["%02x" % b for b in m.fdata[0]] + ["end"],
        ["gsize", "1", "64"], ["fload", "1"] + ["%02x" % b for b in m.fdata[1]] + ["end"],
        ["gsize", "2", "64"], ["fload", "2"] + ["%02x" % b for b in m.fdata[2]] + ["end"],
        ["gsize", "3", "64"], ["fload", "3"] + ["%02x" % b for b in m.fdata[3]] + ["end"],
        ["gsize", "4", "64"], ["fload", "4"] + ["%02x" % b for b in m.fdata[4]] + ["end"],
        ["snd"],
        ["rec"],
    ], exp, m)

    # S4: entrada con tamano negativo (BE32 ffffffff = -1) pre-pokeada
    # en el buffer -> rec la salta (off += 4) y sigue con la siguiente.
    m = Model()
    m.fsize = [0, 5, 0, 0, 0]
    m.fdata[1] = bytes.fromhex("1122334455")
    exp = m.snd_lines()
    m.poke(0, struct.pack(">i", -1))
    exp += m.rec_lines()
    ok &= scenario("S4 len negativo", [
        ["init"],
        ["gsize", "1", "5"],
        ["fload", "1"] + ["%02x" % b for b in m.fdata[1]] + ["end"],
        ["snd"],
        ["poke", "0", "ffffffff", "end"],
        ["rec"],
    ], exp, m)

    # S5: hook get_network_struct NULL -> snd 0 y rec sin grabs
    # (convencion no-op del port).
    m = Model()
    m.netoff = True
    exp = ["R 0"] + m.rec_lines()
    ok &= scenario("S5 hook NULL", [
        ["init"],
        ["netoff", "1"],
        ["snd"],
        ["rec"],
    ], exp, m)

    # S6: el indice de re-grabacion sale del PROPIO buffer: tras snd
    # con 2 ficheros, se pokean ambos bytes de indice a 0 -> rec
    # escribe las dos entradas al nombre save0.
    m = Model()
    m.fsize = [4, 4, 0, 0, 0]
    m.fdata[0] = bytes.fromhex("aabbccdd")
    m.fdata[1] = bytes.fromhex("01020304")
    exp = m.snd_lines()
    m.poke(9 + 4, b"\x00")
    exp += m.rec_lines()
    ok &= scenario("S6 indice del buffer", [
        ["init"],
        ["gsize", "0", "4"], ["fload", "0"] + ["%02x" % b for b in m.fdata[0]] + ["end"],
        ["gsize", "1", "4"], ["fload", "1"] + ["%02x" % b for b in m.fdata[1]] + ["end"],
        ["snd"],
        ["poke", "13", "00", "end"],
        ["rec"],
    ], exp, m)

    # S7: 12 rondas aleatorias (semilla 7) de snd->rec con tamanos
    # 0..0x20 y payloads aleatorios.
    rnd = random.Random(7)
    cmds = [["init"]]
    exp = []
    for _ in range(12):
        m2 = Model()
        m2.fsize = [rnd.choice([0, 0, rnd.randrange(1, 0x21)])
                    for _ in range(5)]
        for i in range(5):
            cmds.append(["gsize", str(i), str(m2.fsize[i])])
            if m2.fsize[i] > 0:
                m2.fdata[i] = bytes(rnd.randrange(256)
                                    for _ in range(m2.fsize[i]))
                cmds.append(["fload", str(i)] +
                            ["%02x" % b for b in m2.fdata[i]] + ["end"])
        cmds.append(["snd"])
        exp += m2.snd_lines()
        cmds.append(["rec"])
        exp += m2.rec_lines()
    ok &= scenario("S7 aleatorio", cmds, exp, Model())

    print("save_recovery_test: %d checks OK" % checks if ok
          else "save_recovery_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
