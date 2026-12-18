#!/usr/bin/env python3
"""Espejo del golden packColorFields @ELF 0x6cb1c (u-D11).

Reimplementa en python, sin mirar el C, el trazado insn a insn de
0x6cb1c..0x6cb50 (capstone): r6=r0, r4=r1, r0=r2; tres lecturas de campo
JNI (blx 0x6f5cc/0x6f9c0) devuelven f3->r5, f2->r0, f1->r0; luego
r4 = f2<<8 @0x6cb3e, r4 = r5|r4 @0x6cb4a (f3 | f2<<8), r0 = f1<<16
@0x6cb4c, r0 = r0|r4 @0x6cb4e. Resultado: (f1<<16)|(f2<<8)|f3 en 32 bits,
SIN mascaras de 8 bits: los desbordes se OR-an (quirk; OR no suma).

Casos de desborde verificados contra el C compilado en 2 configs
(-O2 y ASAN+UBSan).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/texturecluster_golden_bin"
M32 = 0xFFFFFFFF


def mirror(f1, f2, f3):
    return (((f1 << 16) & M32) | ((f2 << 8) & M32) | (f3 & M32)) & M32


CASES = {
    "negro": (0, 0, 0),
    "blanco": (0xFF, 0xFF, 0xFF),
    "rojo": (0xFF, 0, 0),
    "verde": (0, 0xFF, 0),
    "azul": (0, 0, 0xFF),
    "arbitra": (0x12, 0x34, 0x56),
    "desborde_g": (0, 0x1FF, 0),
    "desborde_b": (0, 0, 0x123),
    "desborde_r": (0x1FF, 0, 0),
    "or_mezcla": (0x1, 0x100, 0x10000),
}


def run_case(bin_path, name, args):
    exp = "%08x" % mirror(*args)
    r = subprocess.run([bin_path, name], capture_output=True, text=True)
    got = r.stdout.strip()
    if got != exp or r.returncode != 0:
        print("%s FALLO\n  esperado: %s\n  obtenido: %s (rc=%d)" %
              (name, exp, got, r.returncode))
        return 1
    print("%s OK (%s)" % (name, got))
    return 0


def main():
    fails = 0
    for extra in (["-O2"], ["-O1", "-g", "-fsanitize=address,undefined"]):
        bin_i = BIN + ("asan" if any("fsanitize" in e for e in extra) else "")
        subprocess.run(["cc", "-std=c99", "-Wall", "-Wextra", "-I" + SRC,
                        os.path.join(ROOT, "tests",
                                     "texturecluster_golden.c"),
                        os.path.join(SRC, "uitext.c"),
                        os.path.join(SRC, "raster.c"),
                        "-o", bin_i, "-lm"] + extra, check=True)
        fails += sum(run_case(bin_i, name, args)
                     for name, args in CASES.items())
    print("texturecluster: %d/%d casos OK x2 configs" %
          (len(CASES) * 2 - fails, len(CASES) * 2))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
