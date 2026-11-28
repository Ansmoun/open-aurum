#!/usr/bin/env python3
"""Golden del HUD: drawHPMPGage @0x37de2 (Ghidra 0x47de2).

El asm pinta el fill del gauge con slices de GRP_DrawSubImage desde
gamePlayingImg[0xfc] (playing_63.png):
  - width = 0x43 (HP, type 0) / 0x4a (MP, type 1)
  - fill = value * width / max (__aeabi_idiv)
  - srcy = 0xb (HP) / 5 (MP)
  - fill > 2: fill -= 2; segs = fill >> 1; odd = fill & 1
      segs slices de 2px en x + i*2, slice impar de 1px, cap final de 2px
      desde (0x17, srcy) -> total = fill px
  - fill in 1..2: segs = odd = 0, solo el cap en x+2 (literal del asm)
  - fill <= 0: nada
El test recomputa la geometria en Python independiente y la compara con el
run del binario (modo CLI 'gage', que imprime los tramos ROW y0 x0 x1).
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")
ROOT = os.path.join(os.path.dirname(__file__), "..", "extracted", "assets", "res")

X0 = 4  # x del gauge en el modo CLI


def expected_fill(value, maxv, type_):
    width = 0x4A if type_ else 0x43
    if maxv == 0:
        return set()
    fill = value * width // maxv
    if fill <= 0:
        return set()
    painted = set()
    if fill > 2:
        fill -= 2
        odd = fill & 1
        segs = fill >> 1
        for i in range(segs):
            painted.update(range(X0 + i * 2, X0 + i * 2 + 2))
        cx = X0 + (segs - 1) * 2 + 2 if segs > 0 else X0 + 2
        if odd:
            painted.add(cx)
            cx += 1
        painted.update(range(cx, cx + 2))
    else:
        painted.update(range(X0 + 2, X0 + 4))
    return painted


def run_c(value, maxv, type_):
    out = subprocess.run(
        [BIN, ROOT, "gage", str(value), str(maxv), str(type_)],
        capture_output=True, text=True).stdout
    got = set()
    for line in out.splitlines():
        if line.startswith("ROW "):
            _, y, a, b = line.split()
            if y == "3":  # fila central del fill (srcy 0/6 tiles se cortan)
                pass
            got.update(range(int(a), int(b) + 1))
    return got


CASES = [
    (149, 149, 0),   # HP lleno (setMyStat heroe: 0x95)
    (149, 298, 0),   # mitad exacta, fill impar (33)
    (74, 149, 0),    # ~medio
    (1, 149, 0),     # fill 0 -> nada
    (2, 149, 0),     # fill 2 -> quirk: solo cap en x+2
    (3, 149, 0),     # fill 3 -> segs 0 + odd
    (79, 79, 1),     # MP lleno (0x4f)
    (40, 79, 1),     # MP ~mitad
    (0, 149, 0),     # vacio
    (149, 0, 0),     # max 0: idiv colgaria; el port no pinta
]


def main():
    fails = 0
    for value, maxv, type_ in CASES:
        want = expected_fill(value, maxv, type_)
        got = run_c(value, maxv, type_)
        tag = "HP" if type_ == 0 else "MP"
        if want != got:
            fails += 1
            print(f"FAIL {tag} {value}/{maxv}: want {sorted(want)} got {sorted(got)}")
        else:
            n = len(got)
            print(f"OK   {tag} {value}/{maxv}: fill {n}px "
                  f"{min(got)}..{max(got)}" if got else f"OK   {tag} {value}/{maxv}: vacio")
    if fails:
        print(f"\n{fails} fallos")
        return 1
    print("\ntodos los casos coinciden con el asm")
    return 0


if __name__ == "__main__":
    sys.exit(main())
