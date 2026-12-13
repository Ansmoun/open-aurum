#!/usr/bin/env python3
# save_lzma_test.py — espejo independiente de decodeLZMAImage
# @ELF 0x6b050 (u122). Compila tests/u122_lzma_golden.c +
# port/src/save.c y compara contra el modelo en Python, que NO
# llama al C: el binario es un stub vacio (bx lr @0x6b050, sin
# callers bl en .text 0x1ad00..0x6f000), luego el unico efecto
# observable es el marcador "Z" y la memoria permanece intacta.
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u122_lzma_bin"

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u122_lzma_golden.c"),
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


def hx_pattern(n, off=0):
    # patron determinista del driver: work[i] = (i*7+3) & 0xff
    return "D" + "".join(
        " %02x" % ((i * 7 + 3) & 0xFF) for i in range(off, off + n))


def main():
    global checks
    if not build():
        return 1

    ok = True

    # S1: llamada simple + memoria intacta (patron completo).
    exp = ["Z", hx_pattern(0x40)]
    got = run(["init", "lzma", "rd", "0", "64"])
    if got != exp:
        print("FALLO S1: got %r exp %r" % (got, exp))
        ok = False
    else:
        checks += len(exp)

    # S2: tres llamadas seguidas siguen sin efecto (idempotente).
    exp = ["Z", "Z", "Z", hx_pattern(0x40)]
    got = run(["init", "lzma", "lzma", "lzma", "rd", "0", "64"])
    if got != exp:
        print("FALLO S2: got %r exp %r" % (got, exp))
        ok = False
    else:
        checks += len(exp)

    # S3: ventana parcial del buffer, tambien intacta.
    exp = ["Z", hx_pattern(9, 5)]
    got = run(["init", "lzma", "rd", "5", "9"])
    if got != exp:
        print("FALLO S3: got %r exp %r" % (got, exp))
        ok = False
    else:
        checks += len(exp)

    print("save_lzma_test: %d checks OK" % checks if ok
          else "save_lzma_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
