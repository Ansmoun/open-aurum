#!/usr/bin/env python3
# save_list_test.py — espejo independiente de loadList
# @ELF 0x49acc..0x49bf2 (u118). Compila tests/u118_list_golden.c +
# port/src/save.c y compara contra la formula recalculada en Python
# desde el asm, sin llamar al C.
#
# Algoritmo del asm (verificado 1:1, u118): MC_fsIsExist("list",1)
# bl 0x6c00e @0x49ada (0 iff existe). NO existe -> bl saveList
# 0x494b4 @0x49bec (hook save_list_fn) y return arg (pop {r0,...}
# @0x49bf0: el push {r0,r1,r2} inicial solo reserva pila).
# Existe -> malloc(0x3e8) @0x49ae8, *buf @0x49af4, *pos = 0 @0x49afc,
# FILE_LoadNSData @0x49afe; bucle 1 (r5 = 0,2,4 @0x49b06-36):
# ls_cnt[i] = (u16)(readShort - 13) @0x49b0c-16 con QUIRK: si > 0xc8
# -> 1 @0x49b18-1e; ls_bytes[i] = readByte @0x49b20-4; ls_x[i] =
# readShort @0x49b26-30. Bucle 2: 15 readDataInt -> 0x1109d0[0..14]
# @0x49b44-56. Bucle 3: ls_a[i], ls_b[i] @0x49b5e-76. Bucle 4
# @0x49b7a-c4: ls_c[i] = int - 3237 (lit 0xfffff367 @0x49c1c), <0
# fallo; ls_d[i] = int - 0xb1 - 0xff; lee ls_e[i] ACTUAL y si <0
# fallo @0x49ba0-4; ls_e[i] = int - 0x45 - 0xff, <0 fallo; ls_f[i] =
# int - 0x52c (lit 0xfffffad4 @0x49c30), <0 fallo. Fallo
# @0x49bc6-ce: setGamePlayStatus(1) bl 0x22850 +
# setGameStatusGameMenu(0x18) bl 0x29eac, se salta el byte final.
# Exito: ls_flag = readByte @0x49bda-2. Comun: free @0x49be6,
# return arg.
import os
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u118_list_bin"

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u118_list_golden.c"),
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
        self.ls_cnt = [0] * 3
        self.ls_bytes = [0] * 3
        self.ls_x = [0] * 3
        self.ls_ints = [0] * 15
        self.ls_a = [0] * 3
        self.ls_b = [0] * 3
        self.ls_c = [0] * 3
        self.ls_d = [0] * 3
        self.ls_e = [0] * 3
        self.ls_f = [0] * 3
        self.ls_flag = [0]
        self.fexist = 0
        self.fload = b""
        self.savelist_calls = 0
        self.play_status = 0
        self.menu_status = 0

    def sll(self, arg):
        if not self.fexist:
            self.savelist_calls += 1
            return arg
        buf = bytearray(0x3e8)
        buf[0:len(self.fload)] = self.fload
        pos = 0
        for i in range(3):
            v = struct.unpack("<h", buf[pos:pos + 2])[0]
            pos += 2
            w = (v - 13) & 0xffff
            self.ls_cnt[i] = 1 if w > 0xc8 else w
            self.ls_bytes[i] = buf[pos]
            pos += 1
            self.ls_x[i] = struct.unpack("<h", buf[pos:pos + 2])[0]
            pos += 2
        for i in range(15):
            self.ls_ints[i] = struct.unpack("<i", buf[pos:pos + 4])[0]
            pos += 4
        for i in range(3):
            self.ls_a[i] = struct.unpack("<i", buf[pos:pos + 4])[0]
            pos += 4
            self.ls_b[i] = struct.unpack("<i", buf[pos:pos + 4])[0]
            pos += 4
        fail = False
        for i in range(3):
            v = struct.unpack("<i", buf[pos:pos + 4])[0] - 3237
            pos += 4
            self.ls_c[i] = v
            if v < 0:
                fail = True
                break
            v = struct.unpack("<i", buf[pos:pos + 4])[0] - 0xb1 - 0xff
            pos += 4
            self.ls_d[i] = v
            if self.ls_e[i] < 0:
                fail = True
                break
            v = struct.unpack("<i", buf[pos:pos + 4])[0] - 0x45 - 0xff
            pos += 4
            self.ls_e[i] = v
            if v < 0:
                fail = True
                break
            v = struct.unpack("<i", buf[pos:pos + 4])[0] - 0x52c
            pos += 4
            self.ls_f[i] = v
            if v < 0:
                fail = True
                break
        if fail:
            self.play_status = 1
            self.menu_status = 0x18
        else:
            self.ls_flag[0] = buf[pos]
        return arg


def dumps(m):
    return [
        "A %d %d %d | %d %d %d | %d %d %d" % (
            m.ls_cnt[0], m.ls_cnt[1], m.ls_cnt[2],
            m.ls_bytes[0], m.ls_bytes[1], m.ls_bytes[2],
            m.ls_x[0], m.ls_x[1], m.ls_x[2]),
        "B" + "".join(" %d" % v for v in m.ls_ints),
        "C %d %d %d | %d %d %d" % (
            m.ls_a[0], m.ls_a[1], m.ls_a[2],
            m.ls_b[0], m.ls_b[1], m.ls_b[2]),
        "D %d %d %d | %d %d %d | %d %d %d | %d %d %d | %d" % (
            m.ls_c[0], m.ls_c[1], m.ls_c[2],
            m.ls_d[0], m.ls_d[1], m.ls_d[2],
            m.ls_e[0], m.ls_e[1], m.ls_e[2],
            m.ls_f[0], m.ls_f[1], m.ls_f[2],
            m.ls_flag[0]),
        "M %d %d %d" % (m.savelist_calls, m.play_status, m.menu_status),
    ]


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

    # S1: carga completa correcta.
    m = Model()
    m.fexist = 1
    p = bytearray()
    for i in range(3):
        p += struct.pack("<h", 13 + 5 + i)
        p += bytes([10 + i])
        p += struct.pack("<h", -100 - i)
    for i in range(15):
        p += struct.pack("<i", 1000 + i)
    for i in range(3):
        p += struct.pack("<i", 200 + i)
        p += struct.pack("<i", 300 + i)
    for i in range(3):
        p += struct.pack("<i", 3237 + 7 + i)
        p += struct.pack("<i", 434 + 8 + i)
        p += struct.pack("<i", 320 + 9 + i)
        p += struct.pack("<i", 1324 + 10 + i)
    p += bytes([77])
    m.fload = bytes(p)
    m.sll(42)
    exp = ["I", "L 148", "R 42"] + dumps(m)
    ok &= scenario("S1 carga completa", [
        ["init"],
        ["fexist", "1"],
        ["arg", "42"],
        ["fload"] + ["%02x" % b for b in p] + ["end"],
        ["sll"],
        ["ls1dump"],
        ["ls2dump"],
        ["ls3dump"],
        ["ls4dump"],
        ["stats"],
    ], exp, m)

    # S2: quirk del clamp (u16)(v-13) > 0xc8 -> 1.
    m = Model()
    m.fexist = 1
    p = bytearray()
    for v in (0xd + 0xc8, 0xd + 0xc9, 0xd + 0xffff):
        p += struct.pack("<h", v & 0xffff)
        p += bytes([0, 0, 0])
    for i in range(15 + 6 + 12):
        p += struct.pack("<i", 1)
    p += bytes([3])
    m.fload = bytes(p)
    m.sll(0)
    exp = ["I", "L 148", "R 0"] + dumps(m)
    ok &= scenario("S2 clamp 0xc8", [
        ["init"],
        ["fexist", "1"],
        ["fload"] + ["%02x" % b for b in p] + ["end"],
        ["sll"],
        ["ls1dump"],
        ["ls2dump"],
        ["ls3dump"],
        ["ls4dump"],
        ["stats"],
    ], exp, m)

    # S3: fallo en ls_c[i] < 0 (int - 3237 < 0) -> play 1, menu 0x18,
    # se salta el resto (ls_e sin escribir, flag sin escribir).
    m = Model()
    m.fexist = 1
    p = bytearray()
    for i in range(3):
        p += struct.pack("<h", 20)
        p += bytes([1, 1, 1])
    for i in range(15 + 6):
        p += struct.pack("<i", 1)
    p += struct.pack("<i", 3237 - 5)
    p += struct.pack("<i", 9999)
    p += struct.pack("<i", 9999)
    p += struct.pack("<i", 9999)
    p += struct.pack("<i", 9999)
    p += struct.pack("<i", 1)
    p += struct.pack("<i", 1)
    p += struct.pack("<i", 1)
    p += struct.pack("<i", 1)
    p += bytes([9])
    m.fload = bytes(p)
    m.sll(7)
    exp = ["I", "L 136", "R 7"] + dumps(m)
    ok &= scenario("S3 fallo ls_c negativo", [
        ["init"],
        ["fexist", "1"],
        ["arg", "7"],
        ["fload"] + ["%02x" % b for b in p] + ["end"],
        ["sll"],
        ["ls1dump"],
        ["ls2dump"],
        ["ls3dump"],
        ["ls4dump"],
        ["stats"],
    ], exp, m)

    # S4: fallo por ls_e[i] ACTUAL < 0 (pre-inyectado por el harness).
    m = Model()
    m.fexist = 1
    m.ls_e = [-1, -1, -1]
    p = bytearray()
    for i in range(3):
        p += struct.pack("<h", 20)
        p += bytes([1, 1, 1])
    for i in range(15 + 6):
        p += struct.pack("<i", 1)
    for i in range(3):
        p += struct.pack("<i", 3237 + 1)
        p += struct.pack("<i", 434 + 1)
        p += struct.pack("<i", 999)
        p += struct.pack("<i", 1324 + 1)
    p += bytes([9])
    m.fload = bytes(p)
    m.sll(3)
    exp = ["I", "L 148", "R 3"] + dumps(m)
    ok &= scenario("S4 fallo ls_e actual negativo", [
        ["init"],
        ["fexist", "1"],
        ["arg", "3"],
        ["lse", "0", "-1"], ["lse", "1", "-1"], ["lse", "2", "-1"],
        ["fload"] + ["%02x" % b for b in p] + ["end"],
        ["sll"],
        ["ls1dump"],
        ["ls2dump"],
        ["ls3dump"],
        ["ls4dump"],
        ["stats"],
    ], exp, m)

    # S5: rama no-existe -> save_list_fn y retorno del argumento.
    m = Model()
    m.fexist = 0
    m.sll(-5)
    exp = ["I", "R -5", "M 1 0 0"]
    ok &= scenario("S5 no existe", [
        ["init"],
        ["arg", "-5"],
        ["sll"],
        ["stats"],
    ], exp, m)

    print("save_list_test: %d checks OK" % checks if ok
          else "save_list_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
