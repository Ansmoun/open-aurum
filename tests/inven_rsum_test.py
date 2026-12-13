#!/usr/bin/env python3
"""Golden de resetSlotSumItemId @ELF 0x28548..0x2857a + resetSlotSum
@ELF 0x284cc..0x28528 (Ghidra 0x38548 / 0x384cc).

Espejo Python INDEPENDIENTE del port port/src/inventory.c
(inven_reset_slot_sum_item_id / inven_reset_copy_sum). Cada caso corre
el CLI `inven rsum` y compara sum= (los 8 valores (s16) de rec[4] de la
copy tab @0x10ff9e tras la llamada).

Fuente: desensamblado capstone.
resetSlotSumItemId @0x28548: push {r4,lr}; r3 = *(GOT 0x795c4) =
0x10ff9e (W 0x51072 @0x2857c; add r3,pc @0x2854e pc = 0x28552). Loop
r2 = 0..7 (u8, cmp #8 @0x28574): t = (s8)rec[0] (movs r1,#0 @0x28552 +
ldrsb @0x28554); t == 3 -> siguiente (beq @0x28558); rid = (s16)rec[2]
(movs r4,#2 + ldrsh [r3,r4] @0x2855a-c); rid != id -> siguiente (bne
@0x28560); MATCH -> resetSlotSum((s8)i) bl 0x284cc @0x28566 (r0 =
(s8)r2, lsls/asrs @0x28562-4) y SALIDA (b @0x2856a).

resetSlotSum @0x284cc: push {r4-r6,lr}; GOT base r4 = add r4,pc
@0x284d4 (pc = 0x284d8) + W 0x519dc @0x28528 = 0x79eb4; rec = tab +
idx*0xa (muls r2=0xa @0x284d6; r6 = r3+r0 @0x284da). Gates: t =
(s8)rec[0] (ldrsb @0x284dc) == 3 (beq @0x284e0-2) -> rec[4] = 0 (strh
@0x284ec); si no id = (s16)rec[2] (ldrh @0x284de; lsls/asrs
@0x284e4-6) y (s16)id < 0 (bpl @0x284e8) -> rec[4] = 0. Si no cat =
getItemInvenType(id) bl 0x62930 @0x284f2: 1 -> stuff (array *(GOT
0x7961c) = 0x122e08, cur *(GOT 0x794ac) = 0x122e07) @0x2850a-e; 2 ->
card (0x120646 / 0x120645) @0x28512-6; 0 -> main (0x123b4a / 0x123b49)
@0x28502-6; OTRO -> salida SIN escribir (bne @0x28500 -> 0x28526).
Comun @0x28518-24: rec[4] = (u16)getItemTotalCount(array, (s8)*cur,
id) bl 0x65018 @0x28520 (suma de counts u16 con wrap de los slots con
(s16)id == id, limitada a (s8)i < (s8)cur).

Callers: inven_put_item bl @0x6529e/@0x652fe (id); 
inven_remove_item_use_idx bl @0x62ffc (rid); save loadData bl @0x5ded4
((s8)i por cada record leido).
ITEM usados (type): 706 (0x14 -> cat 0 main), 713 (0x1C -> cat 1
stuff), 644 (0x12 -> cat 2 card), 700 (0x16 -> cat 0) - ITEM_DATA
@0xeeaf0 leido del binario.
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

# (type, b5) de los items usados, leidos del binario (ITEM_DATA @0xeeaf0).
ITEM = {706: (0x14, 0), 713: (0x1C, 0), 644: (0x12, 0), 7: (0x00, 0),
        700: (0x16, 0), 999: (0x00, 0)}
CAT_TAB = [2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def cat_of(item_id):
    typ = ITEM[item_id][0] if item_id in ITEM else 0
    d = (typ - 0x12) & 0xFF
    return s8(CAT_TAB[d]) if d <= 0xA else 0


def mirror_reset_copy_sum(ctab, inv, idx):
    """resetSlotSum @0x284cc. ctab: lista de 8 dicts con type,val,sum.
    inv: {cat: [(id,cnt) por slot lleno]}; cur del cat = len(slots)."""
    rec = ctab[idx]
    t = s8(rec["type"])
    rid = s16(rec["val"])
    if t == 3 or rid < 0:                       # beq @0x284e2 / bpl @0x284e8
        rec["sum"] = 0                          # strh 0 @0x284ec
        return
    cat = cat_of(rid)                           # bl 0x62930 @0x284f2
    if cat not in (0, 1, 2):                    # bne @0x28500
        return                                  # sin escribir
    slots = inv.get(cat, [])                    # cur = (s8)numero de llenos
    total = 0
    for i in range(0x100):                      # (s8)i < (s8)cur @0x65038-3e
        if i >= len(slots):
            break
        sid, cnt = slots[i]
        if s16(sid) == rid:                     # ldrsh == r2 @0x65024-6
            total = (total + (cnt & 0xFFFF)) & 0xFFFF   # ldrh/adds @0x65028-2e
    rec["sum"] = total                          # strh @0x28524


def mirror_rsum(ctab, inv, item_id):
    """resetSlotSumItemId @0x28548: primer record con t != 3 y
    (s16)rec[2] == id -> resetCopySum(i); salida."""
    for i in range(8):
        rec = ctab[i]
        if s8(rec["type"]) == 3:                # beq @0x28558
            continue
        if s16(rec["val"]) != s16(item_id):     # bne @0x28560
            continue
        mirror_reset_copy_sum(ctab, inv, i)     # bl 0x284cc @0x28566
        return                                  # b @0x2856a


def run_c(ct_spec, inv_spec, item_id):
    args = [BIN, "x", "inven", "rsum", f"id={item_id}"]
    if ct_spec:
        args.append("ct=" + ",".join(f"{t}:{v}@{i}"
                                     for i, t, v in ct_spec))
    for cat in (0, 1, 2):
        slots = inv_spec.get(cat, [])
        if slots:
            args.append(f"m{cat}={len(slots) + 1}")
            args.append(f"s{cat}=" + ",".join(f"{a}:{b}"
                                              for a, b in slots))
    out = subprocess.run(args, capture_output=True, text=True).stdout
    for line in out.splitlines():
        k, _, v = line.partition("=")
        if k == "sum":
            return [int(x) for x in v.split(",")]
    return None


CASES = [
    # (nombre, ct [(rec,type,val)], inv {cat: slots}, id)
    ("match_main_two_slots",
     [(0, 0, 706), (1, 0, 706)],
     {0: [(706, 3), (706, 2), (700, 1)]}, 706),
    ("first_match_only",
     [(0, 0, 706), (1, 0, 706)],
     {0: [(706, 3)]}, 706),
    ("type3_skipped_in_scan",
     [(0, 3, 706), (1, 0, 706)],
     {0: [(706, 9)]}, 706),
    ("type3_record_zeroed",
     [(0, 0, 706), (1, 3, 706)],
     {0: [(706, 4)]}, 706),
    ("nomatch_id",
     [(0, 0, 706)], {0: [(706, 5)]}, 999),
    ("nomatch_empty_tab", [], {0: [(706, 5)]}, 706),
    ("neg_val_not_matched",
     [(0, 0, -1), (1, 0, 713)],
     {1: [(713, 4), (713, 1)]}, 713),
    ("match_stuff",
     [(0, 0, 713)], {1: [(713, 4), (713, 1)]}, 713),
    ("match_card",
     [(7, 0, 644)], {2: [(644, 2), (644, 5)]}, 644),
    ("card_last_record",
     [(7, 0, 644), (0, 0, 644)], {2: [(644, 1)]}, 644),
    ("sum_zero_cur0",
     [(0, 0, 706)], {}, 706),
    ("other_id_in_slots",
     [(0, 0, 706)], {0: [(700, 5)]}, 706),
    ("neg_id_target",
     [(0, 0, 706)], {0: [(706, 5)]}, -1),
    ("wrap_sum",
     [(0, 0, 706)], {0: [(706, 0xFFFF), (706, 2)]}, 706),
    ("cat_mismatch_worker_writes_zero",
     [(0, 1, 706)], {}, 706),
    ("unknown_item_cat_minus1",
     [(0, 0, 999)], {0: [(999, 3)]}, 999),
    ("item7_cat0",
     [(0, 0, 7)], {0: [(7, 6), (706, 1)]}, 7),
    ("mixed_records",
     [(0, 3, 706), (1, 0, 706), (2, 0, -5), (3, 0, 706), (4, 2, 706)],
     {0: [(706, 2)], 2: [(706, 7)]}, 706),
]


def main():
    fails = 0
    for name, ct_spec, inv_spec, item_id in CASES:
        ctab = [{"type": 0, "val": 0, "sum": 0} for _ in range(8)]
        for i, t, v in ct_spec:
            ctab[i]["type"] = t
            ctab[i]["val"] = v
        mirror_rsum(ctab, inv_spec, item_id)
        want = [s16(r["sum"]) for r in ctab]
        got = run_c(ct_spec, inv_spec, item_id)
        ok = got == want
        print(f"{'OK  ' if ok else 'FAILA'} {name}: want={want} got={got}")
        if not ok:
            fails += 1
    total = len(CASES)
    print(f"{total - fails}/{total} casos verdes")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
