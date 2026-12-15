#!/usr/bin/env python3
"""Golden de setSelectedButtonType @ELF 0x29b7c..0x29b84 y
getSelectedButtonType @ELF 0x29b8c..0x29b94 (u144). Espejo Python
INDEPENDIENTE del port port/src/ingamemenu.c
(ingamemenu_set_selected_button_type / ingamemenu_get_selected_button_type).
Compila tests/ingamemenu_golden.c + port/src/ingamemenu.c con el modo sbt.

Fuente: desensamblado capstone insn a insn (u144).

@0x29b7c: ldr r3,[pc,#8] @0x29b7c (lit @0x29b88 = 0x4fb06) + add r3,pc
(pc = 0x29b82) -> GOT 0x79688 + ldr r3,[r3] @0x29b80 -> 0x10eb00 + str
r0,[r3] @0x29b82 + bx lr @0x29b84: store plano de 32 bits de arg0 en el
global 0x10eb00 (SIN doc en globals.md; campo nuevo selected_button_type
del InGameMenu del port).

@0x29b8c: ldr r3,[pc,#8] @0x29b8c (lit @0x29b98 = 0x4faf6) + add r3,pc
(pc = 0x29b92) -> MISMO GOT 0x79688 + ldr r0,[r3] @0x29b90 + bx lr
@0x29b92: lectura plana del mismo 0x10eb00.

El espejo replica el store/load plano (32 bits, con signo) sobre una
variable propia y compara con la salida del golden (set=<v> get=<v>).
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/ingamemenu_sbt_golden_bin"

checks = 0
FAILS = []

cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                     "-I" + SRC,
                     os.path.join(TESTS, "ingamemenu_golden.c"),
                     os.path.join(SRC, "ingamemenu.c"), "-o", BIN],
                    capture_output=True, text=True)
if cc.returncode != 0:
    print(cc.stderr)
    sys.exit(1)
if cc.stderr.strip():
    print("WARNINGS:", cc.stderr)
    sys.exit(1)


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


def run_c(v):
    out = subprocess.run([BIN, "sbt", str(v)],
                         capture_output=True, text=True)
    if out.returncode != 0:
        FAILS.append(f"run {v} rc={out.returncode}: {out.stderr[:200]}")
        return None
    d = {}
    for ln in out.stdout.splitlines():
        k, _, val = ln.partition("=")
        d[k.replace("set=", "set").split()[0]] = val
    return out.stdout.strip()


def mirror(v):
    # store plano de 32 bits + load plano (comportamiento 1:1 del binario)
    g = v & 0xFFFFFFFF
    if g >= 0x80000000:
        g -= 0x100000000
    return f"set={g} get={g}"


CASES = [0, 1, 3, 5, 0x12, 0x1b, 0x30, 0x35, -1, -5, 0x7FFFFFFF,
         -0x80000000, 0x10000, 0xFFFF, 255, 1024]
for v in CASES:
    got = run_c(v)
    eq(f"sbt({v})", mirror(v), got)

# ------------------------------------------------------------ resumen
print(f"checks: {checks}, fallos: {len(FAILS)}")
for f in FAILS:
    print("FAIL", f)
sys.exit(1 if FAILS else 0)
