#!/usr/bin/env python3
# save_wlong_test.py — espejo independiente de save_write_data_long
# (writeDataLong @ELF 0x496b8..0x498de, u116). Compila
# tests/u116_wlong_golden.c + port/src/save.c y compara contra la
# formula recalculada en Python desde el asm, sin llamar al C.
#
# Algoritmo del asm (verificado 1:1, u116): para i = 0..7,
#   buf[pos+i] = (u8)(v / (1 << (8*i)))
# con v = (s64) del par r0:r1 y division CON TRUNCADO hacia cero (no
# floor): cada bloque re-deriva sext64(v) de [sp]/[sp,#4] y aplica la
# correccion v + 2^(8i)-1 para v < 0 (S = v_hi >> 31):
#   +0xff  @0x496e8-fa, +0xffff @0x4975c-66, +0xffffff @0x497a4-e,
#   +0xffffffff @0x497ea-f0, +0xffffffffff @0x4982e-3a,
#   +0xffffffffffff @0x49876-86, +0xffffffffffffff @0x498c2-d0
# (el ORR con K = 0xffffff00, literal @0x498e8, + 1 es no-op sobre el
# byte guardado). byte0 = v & 0xff sin dependencia de v_hi. Stores
# directos @0x49708/0x4974e/0x49796/0x497da/0x4981e/0x4986a/0x498b6/
# 0x498d4; pos += 8 UNA vez @0x498da. QUIRK: para -2^32 < v < 0 los
# bytes 4..7 salen 0 (writeDataLong(-1) = ff 00 00 00 00 00 00 00, NO
# sext64 LE). Sin callers bl/b.w en .text 0x1ad00..0x6f000: unidad
# aislada portada por Fase 0.
import os
import random
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/u116_wlong_bin"

checks = 0


def build():
    if os.path.exists(BIN) and not os.environ.get("FORCE_BUILD"):
        return True
    cc = subprocess.run(
        ["cc", "-O2", "-std=c99", "-Wall", "-Wextra", "-I", SRC,
         os.path.join(ROOT, "tests", "u116_wlong_golden.c"),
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


def c_div_trunc(a, b):
    q = abs(a) // b
    return -q if a < 0 else q


def model(v):
    return bytes(c_div_trunc(v, 1 << (8 * i)) & 0xff for i in range(8))


def scenario(name, commands, expected):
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
    return True


def long_case(name, v):
    m = model(v).hex()
    return scenario(name, [
        ["init"],
        ["long", str(v)],
        ["dump", "8"],
    ], ["P 0", "P 8", "D " + m])


def main():
    if not build():
        return 1

    ok = True

    # Quirk central: para -2^32 < v < 0 los bytes 4..7 son 0.
    ok &= long_case("q0 -1", -1)
    ok &= long_case("q1 -2", -2)
    ok &= long_case("q2 -255", -255)
    ok &= long_case("q3 -256", -256)
    ok &= long_case("q4 -65535", -65535)
    ok &= long_case("q5 -65536", -65536)
    ok &= long_case("q6 -16777215", -16777215)
    ok &= long_case("q7 -16777216", -16777216)
    ok &= long_case("q8 -0x7fffffff", -0x7fffffff)
    ok &= long_case("q9 -0x80000000", -0x80000000)
    ok &= long_case("q10 -2147483649", -2147483649)
    ok &= long_case("q11 -4294967295", -4294967295)
    ok &= long_case("q12 -4294967296", -4294967296)  # borde: -2^32

    # Positivos y cero.
    ok &= long_case("p0 0", 0)
    ok &= long_case("p1 1", 1)
    ok &= long_case("p2 255", 255)
    ok &= long_case("p3 256", 256)
    ok &= long_case("p4 65535", 65535)
    ok &= long_case("p5 65536", 65536)
    ok &= long_case("p6 0x7fffffff", 0x7fffffff)
    ok &= long_case("p7 0x80000000", 0x80000000)
    ok &= long_case("p8 0xffffffff", 0xffffffff)
    ok &= long_case("p9 4294967296", 4294967296)
    ok &= long_case("p10 0x123456789", 0x123456789)
    ok &= long_case("p11 0x7fffffffffffffff", 0x7fffffffffffffff)

    # Bajo LLONG_MIN: el driver lee con %lld; -9223372036854775808 es
    # representable en long long.
    ok &= long_case("p12 llong_min", -9223372036854775808)
    ok &= long_case("p13 -0x123456789", -0x123456789)
    ok &= long_case("p14 -4294967297", -4294967297)

    # pos offset: escribir en mitad del buffer.
    m = model(-123456789).hex()
    ok &= scenario("pos5", [
        ["init"],
        ["pos", "5"],
        ["long", "-123456789"],
        ["dump", "13"],
    ], ["P 0", "P 5", "P 13", "D 0000000000" + m])

    m = model(305419896).hex()
    ok &= scenario("pos4080", [
        ["init"],
        ["pos", "4080"],
        ["long", "305419896"],
        ["dump", "4088"],
    ], ["P 0", "P 4080", "P 4088", "D " + "00" * 4080 + m])

    # Secuencia: dos longs consecutivos.
    ok &= scenario("secuencia", [
        ["init"],
        ["long", "-1"],
        ["long", "258"],
        ["dump", "16"],
    ], ["P 0", "P 8", "P 16",
        "D " + model(-1).hex() + model(258).hex()])

    # Aleatorios con semilla fija: 300 valores en todo el rango s64.
    rng = random.Random(7)
    cmds = [["init"]]
    exp = ["P 0"]
    for i in range(300):
        v = rng.randint(-2**63, 2**63 - 1)
        cmds.append(["long", str(v)])
        exp.append("P %d" % (8 * (i + 1)))
    cmds.append(["dump", "2400"])
    exp.append("D " + b"".join(
        model(rng_vals) for rng_vals in ()).hex() if False else None)
    # recomputar con los mismos valores:
    rng = random.Random(7)
    blob = bytearray()
    for _ in range(300):
        v = rng.randint(-2**63, 2**63 - 1)
        blob += model(v)
    exp[-1] = "D " + blob.hex()
    ok &= scenario("random300", cmds, exp)

    print("save_wlong_test: %d checks OK" % checks if ok
          else "save_wlong_test: FALLOS")
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
