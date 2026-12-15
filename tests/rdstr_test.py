#!/usr/bin/env python3
"""Espejo del golden de readDataString @0x59c60 (dialog.c).

readDataString @0x59c60 copia count bytes del buffer global del dialogo
(buf + cursor *pos) a dst avanzando el cursor, y escribe el NUL en
dst[count]. Con count < 0 el bucle no corre y el indice del NUL es 0
(count & ((int)~count >> 31) del asm: el cast (int) liga antes que el
shift aritmetico, ~count >= 0 -> >>31 = 0). Sin comprobacion de bordes
(1:1 del original). El driver expone la op combo rdstr (rcnt=, rbuf=,
rpos=) con dst sintetico de 16 bytes prefijado 0xaa; este espejo replica
la semantica y compara la linea RDS <hex16> <pos> del binario.
"""
import os
import subprocess
import sys

BIN = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                   "..", "port", "build", "paperdoll")
ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                    "..", "extracted", "assets", "res")


def ref_read_data_string(count, buf, pos):
    dst = [0xaa] * 16
    p = pos
    for i in range(count):
        dst[i] = buf[p]
        p += 1
    dst[0 if count < 0 else count] = 0
    return dst, p


CASES = [
    (5, "001122334455", 0),
    (0, "aabbccdd", 1),
    (-3, "aabbccdd", 2),
    (-1, "ff", 0),
    (12, "000102030405060708090a0b0c0d", 0),
    (4, "68656c6c6f776f72", 3),
    (13, "ff00fe01fd02fc03fb04fa05f607", 0),
    (1, "7f", 0),
]


def main():
    fails = 0
    for count, bufhex, pos in CASES:
        buf = [int(bufhex[i:i + 2], 16)
               for i in range(0, len(bufhex), 2)]
        exp_dst, exp_pos = ref_read_data_string(count, buf, pos)
        exp = "RDS " + "".join("%02x" % b for b in exp_dst) + \
            " %d" % exp_pos
        out = subprocess.run(
            [BIN, ROOT, "combo", "rdstr", "rcnt=%d" % count,
             "rbuf=%s" % bufhex, "rpos=%d" % pos],
            capture_output=True, text=True).stdout
        got = next((l for l in out.splitlines() if l.startswith("RDS ")),
                   "<sin linea RDS>")
        if got == exp:
            print("OK rdstr cnt=%d pos=%d" % (count, pos))
        else:
            fails += 1
            print("FALLA rdstr cnt=%d pos=%d" % (count, pos))
            print("  esperado '%s'" % exp)
            print("  obtenido '%s'" % got)
    print("---")
    if fails:
        print("FALLAS: %d" % fails)
        return 1
    print("TODO OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
