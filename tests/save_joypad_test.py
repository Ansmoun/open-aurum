#!/usr/bin/env python3
# save_joypad_test.py — espejo independiente de saveJoypad2File
# @ELF 0x49d3c..0x49e28 y loadJoypadFromFile @0x49e30..0x49f3c (u117).
# Compila tests/u117_joypad_golden.c + port/src/save.c y compara contra
# la formula recalculada en Python desde el asm, sin llamar al C.
#
# Algoritmo del asm (verificado 1:1, u117):
#   saveJoypad2File @0x49d3c: malloc(0x3e8) @0x49d42; *buf = malloc
#   @0x49d5e; *pos = 4 @0x49d58-5a (QUIRK: buf[0..3] NO se escriben);
#   28 writeDataInt(jp[i]) bl 0x49470 @0x49d62-98; memcpy(buf+pos,
#   dt_11bbb0, 0x10) @0x49dfe; *pos += 0x10 @0x49e02-0a;
#   FILE_SaveNSData("joypadData" @0x76eb3, buf, pos) bl 0x6c214
#   @0x49e0e con retorno DESCARTADO; free @0x49e14; return 1.
#   loadJoypadFromFile @0x49e30: MC_fsIsExist @0x6c00e == 0 ?
#   -> existe: bl 0x47d28 getCurrentTime @0x49e4a; dt = {cur[0..2], 1}
#   @0x49e50-60; bl saveJoypad2File @0x49e62; return 0 @0x49e66.
#   -> no existe: malloc(0x3e8) @0x49e6e; *buf @0x49e7a; *pos = 4
#   @0x49e84-6; FILE_LoadNSData @0x49e88 (retorno ignorado); 28
#   readDataInt bl 0x49a94 @0x49e8c-0x49f1e -> jp (0x10fe1c, GOT
#   0x796d4); memcpy(dt_11bbb0, buf+pos, 0x10) @0x49f2e; *pos += 0x10
#   @0x49f2c-34; free @0x49f36; return 1 @0x49f3a.
# readDataInt @0x49a94 = LE u32 (el ldrsb+lsls #0x18 del byte 3 no
# cambia el patron de bits); writeDataInt @0x49470 = LE u32.
import os
import struct
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u117_joypad_bin"

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u117_joypad_golden.c"),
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
    """Estado del conductor: jp/dt/cur + hooks con trazas."""

    def __init__(self):
        self.jp = [0] * 28
        self.dt = [0] * 4
        self.cur = [0] * 5
        self.fexist = 0
        self.fload = b""
        self.allocs = 0
        self.frees = 0
        self.gct_calls = 0
        self.save_name = ""
        self.save_snap = b""

    def sj(self):
        buf = bytearray(0x3e8)
        self.allocs += 1
        pos = 4
        for v in self.jp:
            buf[pos:pos + 4] = struct.pack("<i", v)
            pos += 4
        buf[pos:pos + 16] = struct.pack("<4i", *self.dt)
        pos += 16
        self.save_name = "joypadData"
        self.save_snap = bytes(buf[:pos])
        self.frees += 1
        return 1

    def lj(self):
        if self.fexist:
            self.gct_calls += 1
            self.dt = [self.cur[0], self.cur[1], self.cur[2], 1]
            r = self.sj()
            return 0 if r == 1 else r
        buf = bytearray(0x3e8)
        self.allocs += 1
        buf[0:len(self.fload)] = self.fload
        pos = 4
        jp = []
        for _ in range(28):
            jp.append(struct.unpack("<i", buf[pos:pos + 4])[0])
            pos += 4
        self.jp = jp
        self.dt = list(struct.unpack("<4i", buf[pos:pos + 16]))
        pos += 16
        self.frees += 1
        return 1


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


def model_snapshot(m):
    out = ["N " + m.save_name, "S " + m.save_snap.hex()]
    return out


def jp_cmd(m):
    return ["J " + " ".join(str(v) for v in m.jp)]


def main():
    if not build():
        return 1

    ok = True

    # S1: sj basico con quirk de cabecera y fecha al final.
    m = Model()
    m.jp[0] = 100
    m.jp[1] = -200
    m.jp[27] = 999
    m.dt = [2026, 12, 13, 1]
    m.sj()
    exp = ["I", "R 1"] + model_snapshot(m) + ["M 1 1 0"] + jp_cmd(m)
    ok &= scenario("S1 sj basico", [
        ["init"],
        ["jp", "0", "100"], ["jp", "1", "-200"], ["jp", "27", "999"],
        ["dt", "2026", "12", "13", "1"],
        ["sj"],
        ["savedump"],
        ["stats"],
        ["jpdump"],
    ], exp, m)
    assert len(m.save_snap) == 132

    # S2: sj con todos los slots y negativos LE.
    m = Model()
    for i in range(28):
        m.jp[i] = (i * 37 - 300)
    m.dt = [1999, 1, 2, 0]
    m.sj()
    exp = (["I"] + ["R 1"] + model_snapshot(m) + ["M 1 1 0"] +
           ["T 1999 1 2 0"])
    cmds = [["init"]]
    for i in range(28):
        cmds.append(["jp", str(i), str(i * 37 - 300)])
    cmds.append(["dt", "1999", "1", "2", "0"])
    cmds += [["sj"], ["savedump"], ["stats"], ["dtdump"]]
    ok &= scenario("S2 sj 28 slots", cmds, exp, m)

    # S3: lj rama no-existe: lee 28 ints + dt desde el payload fload.
    m = Model()
    payload = bytearray(b"\x00\x00\x00\x04")
    vals = [(i * 11 + 3) if i % 2 else -(i * 13 + 7) for i in range(28)]
    for v in vals:
        payload += struct.pack("<i", v)
    payload += struct.pack("<4i", 2025, 6, 15, 1)
    m.fload = bytes(payload)
    m.lj()
    exp = (["I", "L 132", "R 1"] + jp_cmd(m) +
           ["T 2025 6 15 1", "M 1 1 0"])
    ok &= scenario("S3 lj no-existe", [
        ["init"],
        ["fload"] + ["%02x" % b for b in payload] + ["end"],
        ["lj"],
        ["jpdump"],
        ["dtdump"],
        ["stats"],
    ], exp, m)

    # S4: roundtrip sj -> lj (no-existe, payload = snapshot de S1).
    m1 = Model()
    m1.jp[3] = -1
    m1.jp[10] = 0x7fffffff
    m1.jp[26] = -0x80000000
    m1.dt = [7, 8, 9, 1]
    m1.sj()
    m2 = Model()
    m2.fload = m1.save_snap
    m2.lj()
    exp = (["I", "L 132", "R 1"] + jp_cmd(m2) +
           ["T 7 8 9 1", "M 1 1 0"])
    ok &= scenario("S4 roundtrip", [
        ["init"],
        ["jp", "3", "-1"], ["jp", "10", "2147483647"],
        ["jp", "26", "-2147483648"],
        ["dt", "7", "8", "9", "1"],
        ["fload"] + ["%02x" % b for b in m2.fload] + ["end"],
        ["lj"],
        ["jpdump"],
        ["dtdump"],
        ["stats"],
    ], exp, m2)

    # S5: lj rama existe: dt = {cur[0..2], 1}, gct con/sin hook,
    # re-grabado y return 0.
    m = Model()
    m.fexist = 1
    m.cur = [3000, 11, 31, 23, 59]
    m.jp[0] = 5
    m.dt = [1, 2, 3, 0]
    m.lj()
    exp = (["I", "G 1", "R 0"] + model_snapshot(m) +
           ["T 3000 11 31 1", "M 1 1 1"])
    ok &= scenario("S5 lj existe con gct", [
        ["init"],
        ["fexist", "1"],
        ["gcton"],
        ["cur", "3000", "11", "31", "23", "59"],
        ["jp", "0", "5"],
        ["lj"],
        ["savedump"],
        ["dtdump"],
        ["stats"],
    ], exp, m)
    assert len(m.save_snap) == 132

    # S6: rama existe SIN hook gct (NULL -> no-op, cur queda tal cual).
    m = Model()
    m.fexist = 1
    m.cur = [2024, 2, 29, 0, 0]
    m.dt = [9, 9, 9, 9]
    m.lj()
    exp = (["I", "R 0"] + model_snapshot(m) +
           ["T 2024 2 29 1", "M 1 1 0"])
    ok &= scenario("S6 lj existe sin gct (hook NULL)", [
        ["init"],
        ["fexist", "1"],
        ["cur", "2024", "2", "29", "0", "0"],
        ["dt", "9", "9", "9", "9"],
        ["lj"],
        ["savedump"],
        ["dtdump"],
        ["stats"],
    ], exp, m)

    # S7: dt con valores grandes/flags y sj repetido (reutiliza hooks).
    m = Model()
    m.jp[5] = 0x1234
    m.dt = [-1, 0x7fffffff, -0x80000000, 255]
    m.sj()
    m.sj()
    exp = (["I", "R 1", "R 1"] + model_snapshot(m) + ["M 2 2 0"])
    ok &= scenario("S7 sj doble", [
        ["init"],
        ["jp", "5", "4660"],
        ["dt", "-1", "2147483647", "-2147483648", "255"],
        ["sj"],
        ["sj"],
        ["savedump"],
        ["stats"],
    ], exp, m)

    print("save_joypad_test: %d checks OK" % checks if ok
          else "save_joypad_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
