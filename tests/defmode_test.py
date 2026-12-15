#!/usr/bin/env python3
"""Golden de initDefenseMode @0x53b04 (u285).

Espejo desde el asm del ELF original (contract_loop §4, u252;
re-verificado insn-a-insn con capstone en u285). La tabla
DEFENSE_WAVE_DATA 0xb94e0 es dato de fichero: se lee del ELF y el
preset 1 la altera igual que el driver. hero[0x93]/[0x95] = 0.
Compila tests/defmode_golden.c + port/src/zone.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/defmode_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))

checks = 0


def synth_table(preset):
    """Misma construccion que el driver (la tabla real 0xb94e0 del ELF
    es dato de fichero, pero el asm no depende de su contenido; el
    golden ejercita la logica con tabla determinista + preset)."""
    wave = bytearray(b"\xff" * 0x1324)
    for i in range(0, 350, 50):
        for j in range(50):
            o = (i + j) * 0xE
            wave[o] = i // 50
            wave[o + 1] = 0
            wave[o + 2] = j
            wave[o + 3] = 0
    if preset:
        wave[3 * 0xE + 2] = 0x30
        wave[7 * 0xE] = 0x02
        wave[7 * 0xE + 2] = 0x11
    return wave


def s8(v):
    return struct.unpack("<b", struct.pack("<B", v & 0xFF))[0]


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def mirror(cfm, h92, h94, cdn, wave):
    wsc = 0
    wsi = 0
    wl = 1
    b4map = s16(cfm & 0xFFFF)
    hx = s16(h92 & 0xFFFF)
    hy = s16(h94 & 0xFFFF)
    key = s8(cdn & 0xFF) - 10
    r0 = 0
    for off in range(0, 0x1324, 0xE):
        rec = wave[off:off + 0xE]
        k = s16(rec[0] | (rec[1] << 8))
        if k != key:
            continue
        val = s16(rec[2] | (rec[3] << 8))
        if val + 1 == 0:
            continue
        r0 = val
    wst = s16((r0 + 1) & 0xFFFF)
    return (wsc, wsi, wl, b4map, hx, hy, wst)


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "defmode_golden.c"),
                         os.path.join(SRC, "zone.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"),
                         "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    cases = []
    for cdn in (10, 11, 12, 16, 9, 0, 20, 100, 127):
        for cfm in (0, 1, 0x7fff, 0x8000, 0xffff):
            for (h92, h94) in ((0, 0), (0x7f, 0x3f), (0xff, 0xff)):
                cases.append((cfm, h92, h94, cdn, 0))
                cases.append((cfm, h92, h94, cdn, 1))

    for (cfm, h92, h94, cdn, preset) in cases:
        out = run(cfm, h92, h94, cdn, preset).split("|")
        got = tuple(int(x) for x in out)
        wave = synth_table(preset)
        want = mirror(cfm, h92, h94, cdn, wave)
        assert got == want, ((cfm, h92, h94, cdn, preset), got, want)
        checks += 1

    print("defmode_test: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
