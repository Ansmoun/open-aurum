#!/usr/bin/env python3
"""Test del movimiento del lider (unitWarMove @0x64808 + moveMap @0x69cc8;
docs/contract_move.md) via el modo CLI `move`:

    paperdoll <assets_root> move <mapId> <dirstring>

Invariants verificadas contra el mapa 0 real (heroe charIdx 0 en el tile
(10,10); la velocidad sale de u[0x83] = 8 via setMyStat, no hay constante
inventada en el modulo). Los flags de colision se RECOMPUTAN aqui de forma
independiente (loadMap @0x35b6c footprints capa3 + loadTile @0x33358
tileSets) a partir de mapData_0.dat y tileSet_*.dat, sin usar el C:
  - recto (dir 0): 8 px/frame exactos mientras el tile destino esta libre;
    el muro (10,13) flags=2 frena la rama directa (nunca (189,237)).
  - diagonal (dir 1): speed*7/10 con trunc entero -> 5 px/frame por eje.
  - centering vertical (moveMap LAB_00069de6): al pasar a dir 0/4 el x cae
    en la banda [tile*18+6, tile*18+12] (184 -> 186).
  - ida y vuelta (0 luego 4): regreso exacto al pixel de partida.
  - colision real: ninguna frame termina sobre un tile con flags != 0,
    salvo el corner-clip diagonal documentado (8,13): el probe frontal
    (checkNextFieldMovePos) usa u[0x83] crudo y moveMap trunca a *7/10,
    asi que el tile sondeado difiere del destino en diagonales.
  - EV: putEvent(2,0) en la rama directa dispara CADA frame (el EV que
    precede a una F debe coincidir con el tile de esa F); el slide de la
    rama bloqueada solo dispara EV si move_map cambio de tile
    (retflag=0 -> changed).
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


def compute_flags():
    """Flags de colision del mapa 0, recomputados de los .dat (independiente
    del C): escritor 1 = footprints capa3 (loadMap), escritor 2 = tileSets
    (loadTile)."""
    src = open(os.path.join(ROOT, "port", "src", "tables.h")).read()
    m = re.search(r"tileinfo_bytes\[725\] = \{(.*?)\};", src, re.S)
    vals = [int(x, 0) for x in m.group(1).replace("\n", " ").split(",")
            if x.strip()]

    def read(p):
        return bytearray(open(p, "rb").read())

    d = read(os.path.join(ASSETS, "mapData", "mapData_0.dat"))
    p = 0
    p += 3                                   # id, w, h
    w, h = d[1], d[2]
    wh = w * h
    p += 3
    vv = d[p]
    p += 1
    capa1 = d[p:p + wh]
    p += wh + 3
    id2 = d[p]
    p += 1
    capa2 = d[p:p + wh]
    p += wh + 3
    capa3 = [d[p + i * 2] | (d[p + i * 2 + 1] << 8) for i in range(wh)]
    flags = [0] * wh
    for x in range(w):
        for y in range(h):
            v = capa3[x * h + y]
            if v >= 0x91:
                continue
            fp = vals[v * 5]
            if fp >= 128:
                fp -= 256
            if vals[v * 5 + 4] != 0 or fp <= 0:
                continue
            half = (fp >> 1) - 1
            for cx in range(x - half, x + fp - half):
                if 0 <= cx < w:
                    flags[cx * h + y] = 2
    n1 = read(os.path.join(ASSETS, "tileSet", "tileSet_%d.dat" % vv))[0]
    n2 = read(os.path.join(ASSETS, "tileSet", "tileSet_%d.dat" % id2))[0]
    for i in range(wh):
        v2 = capa2[i] - 256 if capa2[i] > 127 else capa2[i]
        if capa1[i] >= n1 or v2 >= n2:
            flags[i] = 1
    return w, h, flags


W, H, FLAGS = compute_flags()


def tile_free(x, y):
    return FLAGS[(x // 18) * H + (y // 18)] == 0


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
ok = all(x == START[0] and y == START[1] + SPEED * (f + 1)
         for f, x, y in frames[:4])
check("recto: 8 px/frame exactos mientras el destino es libre", ok,
      "%s" % frames[:4])
check("recto: F4 ultimo frame libre (189,229)", frames[4][1:] == (189, 229),
      "%s" % (frames[4],))
ok = not any(x == 189 and y == 237 for _, x, y in frames)
check("recto: el muro (10,13) flags=2 frena la rama directa", ok,
      "%s" % frames[4:8])

spd, start, frames, evs = trace("1" * 10)
diag = SPEED * 7 // 10
ok = all(x == START[0] - diag * (f + 1) and y == START[1] + diag * (f + 1)
         for f, x, y in frames)
check("diagonal: trunc %d px/frame por eje" % diag, ok, "%s" % frames[:4])

spd, start, frames, evs = trace("14444")
check("centering vertical: x 184 -> 186", frames[1][1] == 186,
      "%s" % (frames[1],))
ok = all(y == frames[1][2] for _, _, y in frames[1:])
check("vertical tras diagonal: centering y muro (10,9) frena el avance", ok,
      "%s" % frames[1:])

spd, start, frames, evs = trace("04")
check("ida y vuelta: regreso exacto al pixel", frames[1][1:] == START,
      "%s" % (frames,))

# Colision real: ninguna frame sobre tile bloqueado, salvo el corner-clip
# diagonal documentado (8,13): el probe frontal usa u[0x83] crudo y moveMap
# trunca speed*7/10, asi que en diagonales el tile sondeado difiere del
# tile destino (quirk del original, __aeabi_idiv trunca hacia 0).
CLIP_OK = {(8, 13)}
bad = []
for ds in ["0" * 20, "1" * 10, "14444", "04", "2" * 28, "7" * 10]:
    _, _, fr, _ = trace(ds)
    for _, x, y in fr:
        if not tile_free(x, y) and (x // 18, y // 18) not in CLIP_OK:
            bad.append((ds, (x, y), (x // 18, y // 18)))
check("colision real: nunca termina sobre tile bloqueado "
      "(salvo corner-clip (8,13))", not bad, "%s" % bad[:4])

# EV: cada EV se emite con el tile del frame que lo dispara (orden
# consistente; la rama bloqueada sin cambio de tile no dispara putEvent, asi
# que puede haber huecos y el emparejamiento es greedy en orden).
bad = []
for ds in ["0" * 20, "1" * 10, "2" * 28]:
    _, _, fr, evs = trace(ds)
    j = 0
    prev = None
    for ex, ey in evs:
        while j < len(fr) and (fr[j][1] // 18, fr[j][2] // 18) != (ex, ey):
            j += 1
        if j >= len(fr):
            bad.append((ds, "EV sin frame", (ex, ey)))
            break
        if prev is not None and fr[j][1:] == prev:
            bad.append((ds, "EV en frame parado", fr[j]))
        prev = fr[j][1:]
        j += 1
check("EV: tile del frame movido, en orden, y solo con movimiento real",
      not bad, "%s" % bad[:4])

print()
if fails:
    print("move_test: %d fallos" % len(fails))
    sys.exit(1)
print("move_test: todo verde")
