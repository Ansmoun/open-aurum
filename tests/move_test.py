#!/usr/bin/env python3
"""Test del movimiento del lider (unitWarMove @0x64808 + moveMap @0x69cc8;
docs/contract_move.md) via el modo CLI `move`:

    paperdoll <assets_root> move <mapId> <dirstring>

Invariants verificadas contra el mapa 0 real (heroe charIdx 0 en el tile
(10,10); la velocidad sale de u[0x83] = 8 via setMyStat, no hay constante
inventada en el modulo):
  - recto (dir 0): 8 px/frame exactos; px constante (sin drift).
  - diagonal (dir 1): speed*7/10 con trunc entero -> 5 px/frame por eje.
  - centering vertical (moveMap LAB_00069de6): al pasar a dir 0/4 el x cae
    en la banda [tile*18+6, tile*18+12] (184 -> 186).
  - ida y vuelta (0 luego 4): regreso exacto al pixel de partida.
  - parada en borde: la posicion deja de cambiar y putEvent(2,0) deja de
    dispararse (EV solo en frames con movimiento real).
"""
import os
import re
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

START = (189, 189)   # tile (10,10) centro: 10*18+9
SPEED = 8


def trace(dirsteps):
    out = subprocess.run([BIN, ASSETS, "move", "0", dirsteps],
                         capture_output=True, text=True)
    if out.returncode != 0:
        raise SystemExit("move fallo: %s %s" % (out.stdout, out.stderr))
    spd = None
    start = None
    frames = []
    evs = []
    for line in out.stdout.splitlines():
        if line.startswith("SPD "):
            spd = int(line.split()[1])
        elif line.startswith("START "):
            _, x, y = line.split()
            start = (int(x), int(y))
        elif line.startswith("F "):
            _, f, x, y = line.split()
            frames.append((int(f), int(x), int(y)))
        elif line.startswith("EV "):
            _, x, y = line.split()
            evs.append((int(x), int(y)))
    return spd, start, frames, evs


fails = []


def check(name, cond, detail=""):
    if cond:
        print("ok  %s" % name)
    else:
        fails.append(name)
        print("FALLA %s %s" % (name, detail))


spd, start, frames, evs = trace("0" * 20)
check("velocidad real u[0x83]=8 (no la 9 inventada)", spd == SPEED, "SPD %s" % spd)
check("START = centro del tile (10,10)", start == START, "%s" % (start,))
ok = all(x == START[0] for _, x, _ in frames)
check("recto: px constante", ok, "%s" % frames[:4])
ok = all(y == START[1] + SPEED * (f + 1) for f, _, y in frames)
check("recto: 8 px/frame exactos", ok, "%s" % frames[:4])

spd, start, frames, evs = trace("1" * 10)
diag = SPEED * 7 // 10
ok = all(x == START[0] - diag * (f + 1) and y == START[1] + diag * (f + 1)
         for f, x, y in frames)
check("diagonal: trunc %d px/frame por eje" % diag, ok, "%s" % frames[:4])

spd, start, frames, evs = trace("14444")
check("centering vertical: x 184 -> 186", frames[1][1] == 186,
      "%s" % (frames[1],))
ok = all(y == frames[0][2] - SPEED * f for f, _, y in frames[1:])
check("vertical tras diagonal: 8 px/frame", ok, "%s" % frames[1:])

spd, start, frames, evs = trace("04")
check("ida y vuelta: regreso exacto al pixel", frames[1][1:] == START,
      "%s" % (frames,))

spd, start, frames, evs = trace("2" * 28)
tail = [(x, y) for _, x, y in frames[-4:]]
check("borde: parada (posicion congelada)", len(set(tail)) == 1,
      "%s" % tail)
moved = sum(1 for i in range(1, len(frames))
            if frames[i][1:] != frames[i - 1][1:])
moved += 1 if frames and frames[0][1:] != START else 0
check("EV por frame con movimiento (y ninguno parado)", len(evs) == moved,
      "EV=%d movidos=%d" % (len(evs), moved))

print()
if fails:
    print("move_test: %d fallos" % len(fails))
    sys.exit(1)
print("move_test: todo verde")
