#!/usr/bin/env python3
"""u435 / contract_jni §14: cableado del pump de audio + censo bl (byte-crudo).

Verifica sobre extracted/lib/armeabi/libGameNDKLIB.so:

- Decodificador bl/blx halfword-crudo CORRECTO (S, J1, J2 → I1/I2,
  offset 25 bits con signo). El censo anterior (u435 preliminar, no
  commiteado) sin J-bits daba subcuentas (0x589e4/0x58a12 faltaban).
- Censo de llamadas en .text 0x1000-0x77a9c:
  play 132, play2 1 (solo 0x22f66), stop 13 (12 externos + 0x58c30
  interno de play2), soundSetting 3 (0x4f122 init, 0x589e4 volumeDown,
  0x58a12 volumeUp), runSound 1 (0x22d12), startSound 1 (0x58af0).
- runSound corre cada TICK: dentro de 0x22d0c (push {r3,lr}, bl 0x6b7d4,
  bl runSound @0x22d12, bl 0x60cbc, bl 0x67930) y luego el switch de
  estado *(slot 0x793D0, lit 0x566ac): ==2 → bl 0x55718, ==3 →
  bl 0x22b90 (coincide con dispatcher de §8).
- play2 corre en la cola del dispatcher de render: bl 0x22e6c @0x22f5e,
  bl 0x22e50 @0x22f62, bl play2 @0x22f66, pop {r4,pc}."""
import struct
import sys

sys.path.insert(0, "tools")

fails = []
N = 0


def check(name, got, want):
    global N
    N += 1
    if got != want:
        fails.append(f"{name}: got {got} want {want}")


SO = "extracted/lib/armeabi/libGameNDKLIB.so"
data = open(SO, "rb").read()
segs = []
e_phoff, = struct.unpack_from("<I", data, 0x1C)
eps, epn = struct.unpack_from("<HH", data, 0x2A)
for i in range(epn):
    o = e_phoff + i * eps
    t, off, va, _, fsz, _ = struct.unpack_from("<6I", data, o)
    if t == 1:
        segs.append((va, off, fsz))


def rd(a, n=4):
    for va, off, sz in segs:
        if va <= a < va + sz:
            return data[off + a - va:off + a - va + n]
    raise ValueError(f"dirección {a:#x} fuera de segmentos")


def u16(a):
    return int.from_bytes(rd(a, 2), "little")


def u32(a):
    return int.from_bytes(rd(a, 4), "little")


def census(targets, lo=0x1000, hi=0x77A9C):
    blob = rd(lo, hi - lo)
    hits = {t: [] for t in targets}
    for i in range(0, len(blob) - 2, 2):
        hw = int.from_bytes(blob[i:i + 2], "little")
        if (hw & 0xF800) != 0xF000:
            continue
        hw2 = int.from_bytes(blob[i + 2:i + 4], "little")
        if (hw2 & 0xD000) != 0xD000:
            continue
        s = (hw >> 10) & 1
        j1 = (hw2 >> 13) & 1
        j2 = (hw2 >> 11) & 1
        i1 = 1 - (j1 ^ s)
        i2 = 1 - (j2 ^ s)
        off = (s << 24) | (i1 << 23) | (i2 << 22) | ((hw & 0x3FF) << 12) | \
              ((hw2 & 0x7FF) << 1)
        if s:
            off -= 1 << 25
        tgt = (lo + i + 4 + off) & 0xFFFFFFFF
        if tgt in targets:
            hits[tgt].append(lo + i)
    return hits


# --- 1. decodificador: bl conocidos ---
check("bl volumeDown→soundSetting @0x589e4",
      0x589E4 in census([0x58948])[0x58948], True)
check("bl volumeUp→soundSetting @0x58a12",
      0x58A12 in census([0x58948])[0x58948], True)

# --- 2. censo completo ---
hits = census([0x58A20, 0x58B64, 0x58B48, 0x58948, 0x58AD0, 0x58A94])
check("censo play = 132", len(hits[0x58A20]), 132)
check("censo play2 = 1 @0x22f66", (len(hits[0x58B64]), hits[0x58B64]),
      (1, [0x22F66]))
check("censo stop = 13", len(hits[0x58B48]), 13)
check("censo stop: 12 externos + 0x58c30 (play2)",
      sorted(hits[0x58B48]),
      sorted([0x25674, 0x4A94A, 0x4F5FE, 0x4F66E, 0x4F6B0, 0x4F932,
              0x4F982, 0x4F9C0, 0x4FE4E, 0x4FE9E, 0x4FEDC, 0x568A0,
              0x58C30]))
check("censo soundSetting = 3", (len(hits[0x58948]), sorted(hits[0x58948])),
      (3, sorted([0x4F122, 0x589E4, 0x58A12])))
check("censo runSound = 1 @0x22d12", (len(hits[0x58AD0]), hits[0x58AD0]),
      (1, [0x22D12]))
check("censo startSound = 1 @0x58af0",
      (len(hits[0x58A94]), hits[0x58A94]), (1, [0x58AF0]))

# --- 3. tick 0x22d0c: runSound antes del switch de estado ---
check("tick push {r3,lr}", u16(0x22D0C), 0xB508)
seq = [(0x22D0E, 0x6B7D4), (0x22D12, 0x58AD0), (0x22D16, 0x60CBC),
       (0x22D1A, 0x67930), (0x22D30, 0x55718), (0x22D36, 0x22B90)]
for a, tgt in seq:
    hw1, hw2 = u16(a), u16(a + 2)
    s = (hw1 >> 10) & 1
    j1, j2 = (hw2 >> 13) & 1, (hw2 >> 11) & 1
    off = (s << 24) | ((1 - (j1 ^ s)) << 23) | ((1 - (j2 ^ s)) << 22) | \
          ((hw1 & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
    if s:
        off -= 1 << 25
    check(f"tick bl {tgt:#x} @ {a:#x}", (a + 4 + off) & 0xFFFFFFFF, tgt)
check("tick estado lit 0x566ac @0x22d3c", u32(0x22D3C), 0x566AC)
check("tick base add @0x22d20 → slot 0x793D0",
      (0x22D20 + 4 + 0x566AC) & 0xFFFFFFFF, 0x793D0)
check("tick estado == 2 → 0x55718 (beq)", u16(0x22D28), 0xD002)
check("tick estado == 3 sino bne", u16(0x22D2C), 0xD105)

# --- 4. render: play2 al final ---
for a, tgt in ((0x22F5E, 0x22E6C), (0x22F62, 0x22E50), (0x22F66, 0x58B64)):
    hw1, hw2 = u16(a), u16(a + 2)
    s = (hw1 >> 10) & 1
    j1, j2 = (hw2 >> 13) & 1, (hw2 >> 11) & 1
    off = (s << 24) | ((1 - (j1 ^ s)) << 23) | ((1 - (j2 ^ s)) << 22) | \
          ((hw1 & 0x3FF) << 12) | ((hw2 & 0x7FF) << 1)
    if s:
        off -= 1 << 25
    check(f"render bl {tgt:#x} @ {a:#x}", (a + 4 + off) & 0xFFFFFFFF, tgt)
check("render pop {r4,pc} tras play2", u16(0x22F6A), 0xBD10)

print(f"u435: {N} checks")
if fails:
    for f in fails:
        print("FALLA:", f)
    sys.exit(1)
print("TODO CONFORME")
