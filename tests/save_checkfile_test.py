#!/usr/bin/env python3
# save_checkfile_test.py — espejo independiente de checkSaveFile
# @ELF 0x606d4..0x60726 y getLoadType @0x22840..0x2284a (u120).
# Compila tests/u120_checkfile_golden.c + port/src/save.c y compara
# contra la formula recalculada en Python desde el asm, sin llamar
# al C.
#
# Algoritmo del asm (verificado 1:1, u120):
# checkSaveFile @0x606d4: canary *(GOT 0x792f4) @0x606dc-ea (blx
# 0x1ad40 __stack_chk_fail @0x6071e, ABI pura); memset(name,0,0xa)
# PLT 0x1ad10 @0x606ec; bucle i = 0..2 @0x606f4-0x6070e:
# sprintf(name, "save%d", i) blx 0x1ad34 @0x606fa (fmt @0x77150);
# MC_fsIsExist(name,1) bl 0x6c00e @0x60702 (0 iff existe): si existe
# -> return 1 @0x60714; agotados los 3 -> return 0 @0x60710.
# Callers bl: 0x1e8a8, 0x1e994, 0x1eb50.
# getLoadType @0x22840: ldr literal @0x2284c -> GOT 0x793cc;
# return *(int32_t*)*(GOT 0x793cc) @0x22844-6. Sin callers bl
# directos (escaneo de encodings BL).
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u120_checkfile_bin"

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u120_checkfile_golden.c"),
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
        self.exist = [0, 0, 0]
        self.load_type = 0

    def csf(self):
        for i in range(3):
            if self.exist[i]:
                return 1
        return 0

    def glt(self):
        return self.load_type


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

    # S1: los tres existen -> 1 (sale en el primero).
    m = Model()
    m.exist = [1, 1, 1]
    exp = ["R %d" % m.csf()]
    ok &= scenario("S1 todos existen", [
        ["init"],
        ["exist", "0", "1"], ["exist", "1", "1"], ["exist", "2", "1"],
        ["csf"],
    ], exp, m)

    # S2: ninguno existe -> 0.
    m = Model()
    exp = ["R %d" % m.csf()]
    ok &= scenario("S2 ninguno existe", [
        ["init"],
        ["csf"],
    ], exp, m)

    # S3: solo save1 existe -> 1 (el orden save0/save1/save2 importa).
    m = Model()
    m.exist = [0, 1, 0]
    exp = ["R %d" % m.csf()]
    ok &= scenario("S3 solo save1", [
        ["init"],
        ["exist", "1", "1"],
        ["csf"],
    ], exp, m)

    # S4: solo save2 existe -> 1.
    m = Model()
    m.exist = [0, 0, 1]
    exp = ["R %d" % m.csf()]
    ok &= scenario("S4 solo save2", [
        ["init"],
        ["exist", "2", "1"],
        ["csf"],
    ], exp, m)

    # S5: getLoadType refleja el valor almacenado (varios valores).
    m = Model()
    exp = []
    cmds = [["init"]]
    for v in (0, 1, 2, 3, -1, 0x7fffffff):
        m.load_type = v
        cmds.append(["lt", str(v)])
        cmds.append(["glt"])
        exp.append("R %d" % m.glt())
    ok &= scenario("S5 getLoadType", cmds, exp, m)

    # S6: combinacion csf + glt en la misma sesion.
    m = Model()
    m.exist = [0, 0, 1]
    m.load_type = 5
    exp = ["R %d" % m.csf(), "R %d" % m.glt()]
    ok &= scenario("S6 combinado", [
        ["init"],
        ["exist", "2", "1"],
        ["lt", "5"],
        ["csf"],
        ["glt"],
    ], exp, m)

    print("save_checkfile_test: %d checks OK" % checks if ok
          else "save_checkfile_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
