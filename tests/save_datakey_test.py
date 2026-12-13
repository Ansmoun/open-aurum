#!/usr/bin/env python3
# save_datakey_test.py — espejo independiente de encodeDataWithKey
# @ELF 0x6e7bc..0x6e7ec, decodeDataWithKey @0x6e878..0x6e8a8,
# getStartDataP @0x6b3a0 y MyReadFile @0x6b030..0x6b04e (u121).
# Compila tests/u121_datakey_golden.c + port/src/save.c y compara
# contra la formula recalculada en Python desde el asm, sin llamar
# al C.
#
# Algoritmo del asm (verificado 1:1, u121):
# par XOR (cuerpo identico @0x6e7d2-ea y @0x6e88e-a6): klen =
# strlen(key) via PLT 0x1acf8 @0x6e7ca/0x6e886 (idx 8); para i en
# [start, start+len): buf[i] ^= key[k]; k++; si k == klen -> k = 0
# (idioma subs/subs/sbcs/rsbs/ands @0x6e7dc-e4). Sin callers bl
# directos (los bl @0x6e812/0x6e92c salen de rutinas de red OMITIDA
# @0x6e7f0/@0x6e8ac).
# getStartDataP @0x6b3a0: return *(void**)0x79e2c @0x6b3a4. Callers
# bl: 0x29f9e, 0x29faa.
# MyReadFile @0x6b030: si len != 0 @0x6b034-6: dst[i] =
# stream[*cursor + offset + i] @0x6b03a-44; *cursor += len
# @0x6b046-4a; return len @0x6b04c. Sin callers bl directos.
import os
import random
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u121_datakey_bin"

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u121_datakey_golden.c"),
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


class Model:
    def __init__(self):
        self.work = bytearray(0x100)
        self.stream = bytearray(0x100)
        self.stream_n = 0
        self.sd = 0

    def data_with_key(self, start, ln, key, encrypt=True):
        # XOR ciclico; involutivo, encrypt/decode identicos.
        klen = len(key)
        k = 0
        for i in range(start, start + ln):
            self.work[i] ^= key[k]
            k += 1
            if k == klen:
                k = 0

    def my_read(self, off, ln):
        src = self.stream[self.sd + off: self.sd + off + ln]
        dst = bytearray(ln)
        dst[:len(src)] = src
        self.sd += ln
        return bytes(dst)


def hx(data):
    return "D" + "".join(" %02x" % b for b in data)


def bx(data):
    return "B" + "".join(" %02x" % b for b in data)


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

    # S1: encode basico con key de 3 bytes sobre 6 bytes (dos ciclos
    # exactos) + lectura del buffer.
    m = Model()
    plain = bytes.fromhex("010203040506")
    key = b"KEY"
    m.work[0:6] = plain
    m.data_with_key(0, 6, key)
    exp = [hx(bytes(m.work[0:8]))]
    ok &= scenario("S1 encode 2 ciclos", [
        ["init"],
        ["wb", "0"] + ["%02x" % b for b in plain] + ["end"],
        ["enc", "0", "6"] + ["%02x" % b for b in key] + ["end"],
        ["rd", "0", "8"],
    ], exp, m)

    # S2: decode es el inverso exacto (roundtrip), key de 3.
    m = Model()
    rnd = random.Random(7)
    buf = bytes(rnd.randrange(256) for _ in range(0x20))
    key = b"KEY"
    m.work[0:0x20] = buf
    m.data_with_key(0, 0x20, key)
    m.data_with_key(0, 0x20, key)
    exp = [hx(bytes(m.work[0:0x20]))]
    ok &= scenario("S2 roundtrip", [
        ["init"],
        ["wb", "0"] + ["%02x" % b for b in buf] + ["end"],
        ["enc", "0", "32"] + ["%02x" % b for b in key] + ["end"],
        ["dec", "0", "32"] + ["%02x" % b for b in key] + ["end"],
        ["rd", "0", "32"],
    ], exp, m)

    # S3: start != 0 y longitudes no multiplo de keylen (el reinicio
    # del indice k empieza en 0 SIEMPRE, no en start%klen).
    m = Model()
    buf = bytes.fromhex("ffffffffffffffffffff")
    key = bytes.fromhex("a1b2c3d4")
    m.work[2:12] = buf
    m.data_with_key(2, 10, key)
    exp = [hx(bytes(m.work[0:14]))]
    ok &= scenario("S3 start 2 len 10 key 4", [
        ["init"],
        ["wb", "2"] + ["%02x" % b for b in buf] + ["end"],
        ["enc", "2", "10"] + ["%02x" % b for b in key] + ["end"],
        ["rd", "0", "14"],
    ], exp, m)

    # S4: keys de longitud 1, 2 y 0x20 con datos aleatorios; encode
    # y decode encadenados tres veces (involucion par/impar).
    rnd = random.Random(11)
    for klen in (1, 2, 0x20):
        m = Model()
        buf = bytes(rnd.randrange(256) for _ in range(0x40))
        key = bytes(rnd.randrange(1, 256) for _ in range(klen))
        m.work[0:0x40] = buf
        m.data_with_key(0, 0x40, key)
        m.data_with_key(0, 0x40, key)
        m.data_with_key(0, 0x40, key)
        exp = [hx(bytes(m.work[0:0x40]))]
        kh = ["%02x" % b for b in key]
        ok &= scenario("S4 klen %d" % klen, [
            ["init"],
            ["wb", "0"] + ["%02x" % b for b in buf] + ["end"],
            ["enc", "0", "64"] + kh + ["end"],
            ["dec", "0", "64"] + kh + ["end"],
            ["enc", "0", "64"] + kh + ["end"],
            ["rd", "0", "64"],
        ], exp, m)

    # S5: getStartDataP devuelve el valor del slot 0x79e2c.
    m = Model()
    exp = []
    cmds = [["init"]]
    for v in (0, 1, 0x1234, -1):
        m.sd = v & 0xffffffffffffffff
        cmds.append(["sdset", str(v)])
        cmds.append(["gsdp"])
        exp.append("R %d" % v)
    ok &= scenario("S5 getStartDataP", cmds, exp, m)

    # S6: MyReadFile — copia desde base+offset, cursor += len,
    # retorna len; dos lecturas secuenciales y offset != 0.
    m = Model()
    m.stream_n = 8
    stream = bytes.fromhex("aabbccddeeff0011")
    m.stream[0:8] = stream
    d1 = m.my_read(2, 4)
    d2 = m.my_read(0, 2)
    exp = [
        "R 4", hx(d1), "P 4", bx(stream),
        "R 2", hx(d2), "P 6", bx(stream),
    ]
    ok &= scenario("S6 MyReadFile", [
        ["init"],
        ["mbase"] + ["%02x" % b for b in stream] + ["end"],
        ["mrf", "2", "4"],
        ["mrf", "0", "2"],
    ], exp, m)

    # S7: MyReadFile con len 0 -> retorno 0 sin tocar el cursor.
    m = Model()
    m.stream_n = 8
    stream7 = bytes.fromhex("0102030405060708")
    m.stream[0:8] = stream7
    exp = ["R 0", "P 0", bx(stream7)]
    ok &= scenario("S7 len 0", [
        ["init"],
        ["mbase", "0102030405060708", "end"],
        ["mrf", "0", "0"],
    ], exp, m)

    print("save_datakey_test: %d checks OK" % checks if ok
          else "save_datakey_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
