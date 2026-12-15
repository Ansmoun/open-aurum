#!/usr/bin/env python3
"""Golden de sortInventory @ELF 0x629d8..0x62d5c (Ghidra 0x729d8).

Espejo Python INDEPENDIENTE del port port/src/inventory.c
(inven_sort_inventory). Cada caso corre el CLI `inven sort` y compara
tab= (los primeros cur valores de la tabla de indices u16; lo unico
que el sort toca).

Fuente: desensamblado capstone. Dispatch: cmp #5; bls @0x629e0-2, si
no -> salida @0x62d5a; tabla uhi @0x629ea con helper
__gnu_thumb1_case_uhi @0x6e9a4 (target = 0x629eb + 2*off):
  0 -> 0x62a4e (main: cur 0x123b49, arr 0x123b4a, temp 0x11cb62,
       inner 1, umbral 0, pares [r3,#2]/[r3,#4])
  1 -> 0x62a38 (stuff: 0x122e07/0x122e08/0x11cb22, inner 2, umbral 1)
  2 -> 0x62a22 (card: 0x120645/0x120646/0x11ca62, inner 2, umbral 1)
  3 -> 0x62a0c (inv 0x11ebc4: cur 0x11ebc3, temp 0x11c9e2)
  4 -> 0x62d5a (NO hace nada: salida directa)
  5 -> 0x629f6 (inv 0x11e732: cur 0x11e731, temp 0x11c9dc)
INIT @0x62a64-74 (x6): temp[i] = (u16)i para (s16)i < (s8)cur.
Bubble @0x62a76-ec (c0) / 0x62b02-78 (c1) / 0x62b8c-c04 (c2) /
0x62c18-8e (c3) / 0x62ca2-d5a (c5): outer = (u16)(cur-1); mientras
(s16)outer > umbral: limit = (s16)outer; para r1 = inner mientras
(s16)r1 != limit: id_i = (s16)arr[(s16)temp[r1]*0x6a], id_j = id de
temp[r1+1]; id_i > id_j -> swap temp[r1]/temp[r1+1]; r1 = (u16)(r1+1).
Quirk 1:1: temp[0] (= slot 0 en c0; slots 0 y 1 en c1-c5) NUNCA se
compara -> el/los primeros slots quedan SIEMPRE en su posicion.
Callers reales: SOLO arg 0 (bl @0x2c714 shop sell, @0x3a75c region
sin port, @0x62f56 removeCopyItem).
ITEM usados (type, b5): 706 (0x14), 713 (0x1C), 644 (0x12), 7 (0x00),
700 (0x16) - el sort SOLO mira el (s16)id.
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


# (cat: cap_tabla, cap_inventario, cur_byte)
CASES = {0: (256, 112), 1: (32, 32), 2: (96, 104), 3: (64, 64),
         5: (3, 3)}


def mirror_sort(cat, cur, slots):
    """Devuelve la tabla (lista de cur valores) tras sortInventory; None
    si el caso no toca la tabla (arg > 5, caso 4, cat sin tabla)."""
    if cat not in CASES:
        return None
    cap, inv_cap = CASES[cat]
    temp = [0] * cap
    cur = cur & 0xFF if cur < 0x80 else cur - 0x100  # (s8)cur
    ids = [(slots[i][0] if i < len(slots) else -1) for i in range(inv_cap)]
    for i in range(max(0, cur)):            # INIT @0x62a64-74
        if i < cap:
            temp[i] = i
    if cat == 4:
        return None                         # caso 4: salida directa
    inner = 1 if cat == 0 else 2
    thresh = 0 if cat == 0 else 1
    outer = (cur - 1) & 0xFFFF
    while s16(outer) > thresh:              # head @0x62ae6-ec
        limit = s16(outer)
        r1 = inner
        while s16(r1) != limit:             # cuerpo @0x62a80-ce
            ti = temp[r1] if r1 < cap else 0
            tj = temp[r1 + 1] if r1 + 1 < cap else 0
            id_i = s16(ids[ti] if ti < inv_cap else -1)
            id_j = s16(ids[tj] if tj < inv_cap else -1)
            if id_i > id_j:                 # cmp/ble @0x62ab2-4
                temp[r1] = tj
                temp[r1 + 1] = ti
            r1 = (r1 + 1) & 0xFFFF
        outer = (outer - 1) & 0xFFFF
    return temp[:max(0, cur)]


def run_c(cat, cur, slots):
    args = [BIN, "x", "inven", "sort", f"cat={cat}", f"cur={cur}"]
    if slots:
        args.append("s=" + ",".join(f"{a}:{b}@{i}"
                                    for i, (a, b) in enumerate(slots)))
    out = subprocess.run(args, capture_output=True, text=True).stdout
    for line in out.splitlines():
        k, _, v = line.partition("=")
        if k == "tab":
            return [int(x) for x in v.split(",") if x != ""] if v else []
    return []


FAILS = []


def check(name, cat, cur, slots):
    exp = mirror_sort(cat, cur, list(slots))
    got = run_c(cat, cur, slots)

    if exp is None:
        want = []
    else:
        want = exp
    if want != got:
        FAILS.append(f"{name}: esperado {want} obtenido {got}")


# ---- guards ----------------------------------------------------------
check("cat9", cat=9, cur=3, slots=[(706, 1)])
check("cat4_nop", cat=4, cur=3, slots=[(706, 1), (7, 1), (700, 1)])
check("neg_cat", cat=-1, cur=3, slots=[(706, 1)])

# ---- caso 0 (main; el unico alcanzable en el juego) --------------------
check("c0_orden", cat=0, cur=4,
      slots=[(7, 1), (706, 3), (706, 5), (700, 2)])
check("c0_cur0", cat=0, cur=0, slots=[(706, 1)])
check("c0_cur1", cat=0, cur=1, slots=[(706, 1)])
check("c0_slot0_fijo", cat=0, cur=3,
      slots=[(700, 1), (7, 1), (706, 1)])
check("c0_igual_id", cat=0, cur=4,
      slots=[(706, 1), (706, 2), (706, 3), (7, 1)])
check("c0_ya_orden", cat=0, cur=4,
      slots=[(7, 1), (700, 1), (706, 1), (713, 1)])

# ---- caso 1 (stuff; inner 2, umbral 1) ---------------------------------
check("c1_no_sort_cur3", cat=1, cur=3,
      slots=[(713, 1), (7, 1), (713, 2)])
check("c1_sort", cat=1, cur=4,
      slots=[(713, 1), (7, 1), (700, 2), (706, 3)])
check("c1_slots01_fijos", cat=1, cur=5,
      slots=[(700, 1), (706, 1), (713, 1), (7, 1), (706, 2)])

# ---- caso 2 (card) ------------------------------------------------------
check("c2_sort", cat=2, cur=4,
      slots=[(644, 1), (706, 1), (7, 1), (700, 2)])

# ---- caso 3 (inv 0x11ebc4) ----------------------------------------------
check("c3_sort", cat=3, cur=4,
      slots=[(7, 2), (706, 1), (700, 3), (706, 9)])
check("c3_cur0", cat=3, cur=0, slots=[(706, 1)])

# ---- caso 5 (inv 0x11e732, tabla de 3) ----------------------------------
check("c5_no_sort_cur3", cat=5, cur=3,
      slots=[(700, 2), (7, 1), (706, 3)])
check("c5_cur0", cat=5, cur=0, slots=[(700, 2)])

print(f"inven_sort: {len(FAILS)} fallos")
for f in FAILS:
    print("FALLA", f)
sys.exit(1 if FAILS else 0)
