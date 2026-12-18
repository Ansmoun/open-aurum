#!/usr/bin/env python3
"""Espejo independiente del golden tests/objscene_golden.c (u563).

Reimplementa en Python el asm de los objetos de escena básicos
(contract_paperdoll §7, trazado insn a insn):

  newGameObject 0x45d46: obj[0] = id (str r1,[r0]; bx lr).
  freeImageGameObject 0x45e14: if (obj[1]) -> GL_DestroyTexture
      (bl 0x6cc84 @0x45e1e) y obj[1] = 0.
  drawObjectEffect 0x466a0: stub original (bx lr), no-op.

Uso: objscene_test.py
"""
import os
import subprocess
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
GOLDEN_SRC = os.path.join(HERE, "objscene_golden.c")
STUB2_SRC = os.path.join(HERE, "objscene_stubs.c")
PORT_SRC = [os.path.join(HERE, "..", "port", "src", "map.c"),
            os.path.join(HERE, "..", "port", "src", "raster.c")]
BIN = "/tmp/objscene_golden"


def espejo(lines):
    obj = [0, 0, 0, 0]
    out = []
    for ln in lines:
        t = ln.split()
        if not t:
            continue
        op = t[0]
        if op == "n":
            obj[0] = int(t[1]) & 0xFFFFFFFF
            out.append("N %d" % obj[0])
        elif op == "t":
            obj[1] = int(t[1]) & 0xFFFFFFFF
        elif op == "f":
            if obj[1]:
                out.append("DT %d" % obj[1])
                obj[1] = 0
            out.append("S %d" % obj[1])
        elif op == "e":
            out.append("NOOP")
    return out


def build_and_run(input_text):
    if not os.path.exists(BIN) or os.path.getmtime(GOLDEN_SRC) > os.path.getmtime(BIN):
        subprocess.run(
            ["gcc", "-Wall", "-Wextra", "-O0", "-Iport/src",
             GOLDEN_SRC] + [STUB2_SRC] + PORT_SRC + ["-o", BIN, "-lm"],
            cwd=os.path.join(HERE, ".."), check=True)
    p = subprocess.run([BIN], input=input_text, capture_output=True, text=True)
    if p.returncode != 0:
        raise RuntimeError("golden rc=%d: %s" % (p.returncode, p.stderr))
    return p.stdout.splitlines()


def main():
    casos = []
    for oid in (0, 1, 0x90, 0xFFFFFFFF, 0x1234):
        casos.append("n %d" % oid)
        casos.append("t %d" % (0x1000 + oid))
        casos.append("f")
        casos.append("f")
    casos += ["n 7", "f", "e", "e", "n 0", "t 0", "f"]
    input_text = "\n".join(casos) + "\n"

    got = build_and_run(input_text)
    want = espejo(input_text.splitlines())
    fails = 0
    for i, (g, w) in enumerate(zip(got, want)):
        if g != w:
            print("FAIL linea %d: golden=%r espejo=%r" % (i + 1, g, w))
            fails += 1
    if len(got) != len(want):
        print("FAIL longitud: golden=%d espejo=%d" % (len(got), len(want)))
        fails += 1
    print("objscene_test: %d/%d OK" % (len(want) - fails, len(want)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
