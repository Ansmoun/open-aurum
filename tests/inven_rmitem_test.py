#!/usr/bin/env python3
"""Golden de removeItemFromInven @ELF 0x6301c..0x630b0 + searchItemIdx
@0x62784..0x627ae + removeCopyItem @0x62d60..0x62f5c (Ghidra
0x7301c/0x73784/0x72d60).

Espejo Python INDEPENDIENTE del port port/src/inventory.c
(inven_remove_item / inven_search_item_idx / inven_remove_copy_item).
Cada caso corre el CLI `inven rmitem` y compara ret= y out0/1/2=.

Fuente: desensamblado capstone + pdc/removeItemFromInven.c +
pdc/removeCopyItem.c.
Modelo:
  - id < 0 -> 0 @0x63028-2a.
  - cat = getItemInvenType(id): (s8)0 si (u8)(type-0x12) > 0xa, si no
    INVEN_CAT_TAB[(u8)(type-0x12)] @0x62930. cat 0/1/2 -> inven_main/
    stuff/card; otro -> 0.
  - max = (s8)MAX del cat (start @0x123b48/0x122e06/0x120644, NO cur).
  - e = searchItemIdx @0x62784: primer slot de [0, max) con id (s16);
    -1 -> 0 @0x6306a-c.
  - b5 = (s8)ITEM_DATA[id*9+5]. b5 != 0 -> removeCopyItem(id, e)
    @0x630a8 y return 1 SIN tocar count @0x6307c-e/ac.
  - b5 == 0: rec[2] = (u16)(cnt - n) @0x6308c-92; (s16) > 0 -> 1; si no
    rec[2] = 0 @0x6309c + removeCopyItem(id, e) @0x630a0 -> 1.
removeCopyItem @0x62d60 (u110; cur = cur_size del cat):
  - id == 0x312 -> byte 0x1101e1 = 0 (setAutoLootState bl 0x4edcc
    @0x62dac; no observable en out).
  - fase 1 tab @0x62db2-e0c: marca en la tab de copias @0x10ff9e
    (.bss -> ceros) el record con (s8)type == t y (s16)slot == idx ->
    0xffff (no observable en out; con tab en ceros solo cuadra si
    t == 0 && idx == 0).
  - fase 2 @0x62e0c-f06: para i en [idx, cur-1): memcpy 0x6a de
    arr[i+1] -> arr[i] (blx 0x1ad04 @0x62efa) y renumera la tab.
  - cola @0x62f12-2c: si (s8)cur > 0 -> *(u16*)(arr + (cur-1)*0x6a) =
    0xffff (strh @0x62f22); cur = (u8)(cur-1) (strb @0x62f44).
  - cat == 0 && *(u8*)0x10673c != 0 -> sortInventory bl 0x629d8
    @0x62f56 (PENDIENTE, no-op; flag 0 en el CLI).
ITEM usados (type, b5): 706 = (0x14, 0) cat 0; 713 = (0x1C, 0) cat 1;
644 = (0x12, 1) cat 2; 7 = (0x00, 1) -> cat (s8)0 = 0 (fuera de tabla
-> 0, NO invalido: getItemInvenType inicializa r0 = 0 @0x62930) y b5=1
-> camino removeCopyItem sin tocar count; 700 = (0x16, 1) cat 0.
El CLI fija cur_size = nº de slots llenos (precondicion del juego:
removeCopyItem solo es alcanzable con idx < cur).
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

# (type, b5) de los items usados, leidos del binario (ITEM_DATA @0xeeaf0).
ITEM = {706: (0x14, 0), 713: (0x1C, 0), 644: (0x12, 1), 7: (0x00, 1),
        700: (0x16, 1)}
CAT_TAB = [2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]


def s8(v):
    return v - 256 if v > 127 else v


def cat_of(item_id):
    typ = ITEM[item_id][0] if item_id in ITEM else 0
    d = (typ - 0x12) & 0xFF
    return s8(CAT_TAB[d]) if d <= 0xA else 0


def mirror_remove_copy_item(slots, t, idx, cur):
    """removeCopyItem @0x62d60: compacta y decrementa cur. slots[t] es
    la lista de pares (id, cnt) de las posiciones 0..len-1; las
    posiciones siguientes son vacias (-1)."""
    cur = s8(cur)
    i = idx
    while i < cur - 1:                      # head @0x62f08-10
        nxt = slots[t][i + 1] if i + 1 < len(slots[t]) else (-1, 0)
        if i < len(slots[t]):               # memcpy 0x6a @0x62efa
            slots[t][i] = nxt
        i += 1
    if cur > 0:                             # @0x62f14-6
        last = cur - 1
        if last < len(slots[t]):
            slots[t][last] = (-1, 0xFFFF)   # strh -1 @0x62f22
    return (cur - 1) & 0xFF                 # strb @0x62f44


def mirror_rmitem(rid, rn, m, s):
    o = {"ret": 0, "out": [[], [], []]}
    slots = [list(s[0]), list(s[1]), list(s[2])]
    cur = [len(slots[0]), len(slots[1]), len(slots[2])]
    if rid < 0:
        o["out"] = slots
        return o
    cat = cat_of(rid)
    if cat not in (0, 1, 2):
        o["out"] = slots
        return o
    maxv = s8(m[cat])
    e = -1
    for i in range(maxv & 0xFF):
        rid_i = slots[cat][i][0] if i < len(slots[cat]) else -1
        if rid_i == rid:
            e = i
            break
    if e >= 0:
        b5 = ITEM[rid][1]
        if b5 != 0:
            o["ret"] = 1           # @0x6307c-e/ac: removeCopyItem(id, e)
            cur[cat] = mirror_remove_copy_item(slots, cat, e, cur[cat])
        else:
            cnt = slots[cat][e][1] if e < len(slots[cat]) else 0
            rest = (cnt - rn) & 0xFFFF
            srest = rest - 0x10000 if rest >= 0x8000 else rest
            o["ret"] = 1           # r7 = 1 @0x6308a
            slots[cat][e] = (rid, rest if srest > 0 else 0)
            if srest <= 0:         # @0x63098-a: removeCopyItem(id, e)
                cur[cat] = mirror_remove_copy_item(slots, cat, e,
                                                   cur[cat])
    # out = slots con id >= 0 (pares id:cnt), igual que el CLI
    for c in range(3):
        out = []
        for i in range(s8(m[c]) & 0xFF):
            if i < len(slots[c]) and slots[c][i][0] >= 0:
                out.append(slots[c][i])
        o["out"][c] = out
    return o


def run_c(rid, rn, m, s):
    args = [BIN, "x", "inven", "rmitem", f"id={rid}", f"n={rn}"]
    for c in range(3):
        if m[c]:
            args.append(f"m{c}={m[c]}")
    for c in range(3):
        if s[c]:
            args.append(f"s{c}=" + ",".join(f"{a}:{b}" for a, b in s[c]))
    out = subprocess.run(args, capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        k, _, v = line.partition("=")
        got[k] = v
    return got


FAILS = []


def check(name, rid, rn, m=(0, 0, 0), s=([], [], [])):
    exp = mirror_rmitem(rid, rn, list(m), [list(x) for x in s])
    got = run_c(rid, rn, m, s)

    def eq(what, e, a):
        if e != a:
            FAILS.append(f"{name}: {what} esperado {e} obtenido {a}")

    eq("ret", exp["ret"], int(got["ret"]))
    for c in range(3):
        want = ",".join(f"{a}:{b}" for a, b in exp["out"][c])
        eq(f"out{c}", want, got[f"out{c}"])


# ---- guards ----------------------------------------------------------
check("neg_id", rid=-1, rn=1, m=(4, 0, 0), s=([(7, 3)], [], []))
check("empty_notfound", rid=706, rn=1, m=(4, 0, 0))
check("max0", rid=706, rn=1, m=(0, 0, 0), s=([(706, 5)], [], []))

# ---- b5 == 0 (apilable, cat 0) ----------------------------------------
check("partial", rid=706, rn=2, m=(4, 0, 0), s=([(706, 5), (706, 9)], [], []))
check("to_zero", rid=706, rn=1, m=(4, 0, 0), s=([(706, 1)], [], []))
check("wrap_neg", rid=706, rn=5, m=(4, 0, 0), s=([(706, 0)], [], []))
check("cat0_b5ne", rid=7, rn=1, m=(4, 0, 0), s=([(7, 3)], [], []))

# ---- compaction removeCopyItem (u110) ----------------------------------
check("compact_mid", rid=706, rn=1, m=(4, 0, 0),
      s=([(706, 1), (706, 3), (706, 2)], [], []))
check("compact_b5", rid=700, rn=3, m=(4, 0, 0),
      s=([(700, 2), (7, 1)], [], []))
check("compact_tail", rid=706, rn=1, m=(4, 0, 0),
      s=([(7, 2), (706, 1)], [], []))
check("compact_cat1", rid=713, rn=2, m=(0, 4, 0),
      s=([], [(713, 2), (713, 5)], []))

# ---- cat 1 (stuff, type 0x1C) ------------------------------------------
check("cat1_partial", rid=713, rn=1, m=(0, 3, 0), s=([], [(713, 3)], []))

# ---- b5 != 0 (count sin tocar) -----------------------------------------
check("b5_ne_cat2", rid=644, rn=1, m=(0, 0, 3), s=([], [], [(644, 2)]))
check("b5_ne_cat0", rid=700, rn=3, m=(4, 0, 0), s=([(700, 2)], [], []))

print(f"inven_rmitem: {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
