#!/usr/bin/env python3
"""Golden de releaseAllEffectObjects 0x66b80 + clearAllUiEffects
0x4b4b4 (u305). Espejo independiente del asm:
- clearAllUiEffects: orden fijo initDamagePrint(0x46b80) ->
  clearMissile(0x4b494) -> setShake(0x48124) con (0,0) ->
  releaseAllEffectObjects(0x66b80) -> releaseAllSkillObjects(0x6b928);
  sin pool/GOT propia.
- releaseAllEffectObjects: 32 records de 0x2c: [rec+8] = -1 (rsbs),
  tab[i] = 0 (stm r5=0), count = 0, sort_flag byte = 0; los demas bytes
  de los records INTACTOS (str de 4 B en +8)."""
import os
import subprocess

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/clrui_golden_bin"

NREC = 32
REC = 0x2C
UD = 0x1234ABCD
checks = 0


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "clrui_golden.c"),
                         os.path.join(SRC, "zone.c"),
                         os.path.join(SRC, "unitstatus.c"),
                         os.path.join(SRC, "rng.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "question.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    for scen in range(2):
        r = subprocess.run([BIN, str(scen)], capture_output=True,
                           text=True)
        assert r.returncode == 0, (scen, r.stderr)
        lines = r.stdout.strip().split("\n")
        order = [int(x) for x in lines[0][2:].split()]
        assert order == [1, 2, 3, 4, 5], (scen, order)
        checks += 1
        ud, a, b = lines[1][3:].split()
        if scen == 0:
            assert ud == str(UD) and a == "0" and b == "0", (scen, lines[1])
        else:
            # hooks NULL: set_shake nunca se llama (queda el init -1)
            assert ud == "0" and a == "-1" and b == "-1", (scen, lines[1])
        checks += 1
        recs_ok = [int(x) for x in lines[2].split()]
        assert recs_ok == [1] * NREC, (scen, "recs +8 != -1")
        checks += 1
        tab_ok = [int(x) for x in lines[3].split()]
        assert tab_ok == [1] * NREC, (scen, "tab != 0")
        checks += 1
        cnt, flag = lines[4].replace("C:", "").replace("F:", "").split()
        assert cnt == "0" and flag == "0", (scen, lines[4])
        checks += 1
    print("OK %d checks" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
