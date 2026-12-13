#!/usr/bin/env python3
"""Golden de checkQuestItemNum @ELF 0x63634..0x636e2 (Ghidra 0x73634).

Espejo Python INDEPENDIENTE del port port/src/inventory.c
(inven_check_quest_item_num). Cada caso corre el CLI `inven cqin` y
compara act= (0x110af8), q= (0x110afc), cnt= (0x110afa), tim= (0x110afe
leido como s16) y fl= (0x110af6 tras la cola).

Fuente: desensamblado capstone. push {r4-r7,lr}; sub sp,#0x14; GOT base
r4 = add r4,pc @0x6363c (pc 0x63640) + W 0x16874 @0x636e4 = 0x79eb4.
Scan @0x63642-a4: r3 = indice de record, r2 = offset byte 0..0xe4 paso
6 (38 records de 6 en la tabla quest-item @0xcb820 (.data, leida del
binario con PT_LOAD), r5 = *(GOT 0x79818) = 0xcb820 @0x63638-40).
Gates (en orden):
  item = (s16)rec[2] (ldrsh [r5,#2] @0x6364e); != id ([sp,#4]) ->
    siguiente (bne @0x63654)
  qv = (s16)questTypeTable[(s16)rec[0]] (ldrsh [r5] @0x6365e; lsls #1 +
    ldrsh @0x63662-4 en 0x110dae, GOT 0x7949c); != 2 (cmp/bne
    @0x63666-8) -> siguiente
  req = (s16)rec[4] (ldrsh [r5,#4] @0x6366c); count (r1) > req (cmp/bgt
    @0x6366e-70) -> siguiente
MATCH @0x63672-8a (UNO solo: salta a 0x636a6): *0x110af8 = qv (strh
@0x63678), *0x110afe = 0x14 (strh @0x6367e), *0x110afc = r3 (strh
@0x63684), *0x110afa = count (strh r1 @0x6368a). count >= req (cmp/blt
@0x6368c-e) -> questEmoticonCheck bl 0x24e74 @0x63694 (r0 = EventEnv
0x116508) PENDIENTE no-op.
Cola @0x636a6-e0 (SIEMPRE): st = (u16)*0x10ea54 (ldrh @0x636aa, GOT
0x79734); si (u16)(st - 0x17) <= 1 (subs/lsls/lsrs/cmp/bls
@0x636ac-b4: estados 0x17 y 0x18) O *(u8*)0x110af6 != 0 (ldrb/cmp/beq
@0x636b6-e): si (s16)*0x110afe > 0 (ldrsh/cmp/ble @0x636c4-ca) ->
*0x110afe = 0xffff (rsbs/strh @0x636cc-d0); si flag != 0 -> flag = 0
(strb @0x636de).
Callers: inven_put_item bl @0x6529a y @0x652fa (r0 = id del item, r1 =
total sumado).
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

# Tabla quest-item @0xcb820 (.data del binario, 38 records de 6 bytes:
# qidx, item, req). Volcada con PT_LOAD va 0x790c4 filesz 0x8d210.
QUEST_ITEM_TAB = [
    (9, 728, 1), (16, 729, 1), (35, 734, 1), (46, 735, 1),
    (48, 736, 1), (50, 737, 1), (51, 739, 30), (101, 731, 1),
    (102, 731, 1), (103, 731, 1), (104, 732, 20), (106, 733, 1),
    (111, 723, 20), (112, 741, 1), (113, 720, 20), (114, 742, 1),
    (115, 743, 1), (116, 744, 30), (117, 745, 10), (118, 746, 1),
    (120, 747, 1), (122, 748, 20), (125, 749, 1), (132, 750, 15),
    (135, 751, 1), (138, 752, 15), (140, 753, 15), (141, 754, 1),
    (142, 755, 1), (143, 756, 1), (144, 757, 1), (145, 757, 1),
    (146, 757, 1), (147, 757, 1), (148, 757, 1), (149, 757, 1),
    (150, 757, 1), (151, 757, 1),
]


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


def mirror_cqin(item_id, count, tt, st, fl):
    """Espejo 1:1 de checkQuestItemNum. tt = {qidx: val} de la
    questTypeTable @0x110dae (s16 x 0xa7, .bss -> ceros). Devuelve
    (act, q, cnt, tim, fl)."""
    act = q = cnt = tim = 0
    for i, (qidx, item, req) in enumerate(QUEST_ITEM_TAB):
        if item != s16(item_id):                # bne @0x63654
            continue
        qv = s16(tt.get(qidx, 0))               # ldrsh @0x63662-4
        if qv != 2:                             # bne @0x63666-8
            continue
        if count > req:                         # bgt @0x6366e-70
            continue
        act = qv & 0xFFFF                       # strh r6 @0x63678
        tim = 0x14                              # strh @0x6367e
        q = i & 0xFFFF                          # strh r3 @0x63684
        cnt = s16(count) & 0xFFFF               # strh r1 @0x6368a
        if count >= req:                        # blt @0x6368c-e
            pass                                # questEmoticonCheck no-op
        break                                   # b 0x636a6 @0x63698
    # Cola @0x636a6-e0 (SIEMPRE)
    if (st - 0x17) & 0xFFFF <= 1 or fl != 0:
        if s16(tim) > 0:
            # movs r2,#1; rsbs r2,r2,#0 @0x636cc-e = constante 0xffff
            tim = 0xFFFF
        if fl != 0:
            fl = 0                              # strb @0x636de
    return (act, q, cnt, s16(tim), fl)


def run_c(item_id, count, tt, st, fl):
    args = [BIN, "x", "inven", "cqin", f"id={item_id}", f"n={count}",
            f"st={st}", f"fl={fl}"]
    if tt:
        args.append("tt=" + ",".join(f"{k}:{v}" for k, v in sorted(tt.items())))
    out = subprocess.run(args, capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            got[k] = v
    return (int(got["act"]), int(got["q"]), int(got["cnt"]),
            int(got["tim"]), int(got["fl"]))


CASES = [
    # (nombre, id, count, tt, st, fl)
    ("nomatch_id", 999, 5, {9: 2}, 0x84, 0),
    ("nomatch_tt0", 728, 1, {}, 0x84, 0),
    ("nomatch_tt_ne2", 728, 1, {9: 1}, 0x84, 0),
    ("count_gt_req", 739, 31, {51: 2}, 0x84, 0),
    ("count_eq_req", 739, 30, {51: 2}, 0x84, 0),
    ("count_lt_req", 739, 5, {51: 2}, 0x84, 0),
    ("match_rec0", 728, 1, {9: 2}, 0x84, 0),
    ("match_first_only", 731, 1, {101: 2, 102: 2, 103: 2}, 0x84, 0),
    ("match_757_first", 757, 1, {144: 2, 145: 2, 146: 2, 147: 2,
                                 148: 2, 149: 2, 150: 2, 151: 2}, 0x84, 0),
    ("tail_cancel_st17", 728, 1, {9: 2}, 0x17, 0),
    ("tail_cancel_st18", 728, 1, {9: 2}, 0x18, 0),
    ("tail_cancel_fl1", 728, 1, {9: 2}, 0x84, 1),
    ("tail_st18_fl1", 728, 1, {9: 2}, 0x18, 1),
    ("tail_nocancel", 728, 1, {9: 2}, 0x84, 0),
    ("tail_st16_nocancel", 728, 1, {9: 2}, 0x16, 0),
    ("tail_st19_nocancel", 728, 1, {9: 2}, 0x19, 0),
    ("tail_cancel_tim0", 999, 0, {}, 0x17, 1),
    ("nomatch_fl_reset", 999, 0, {}, 0x84, 1),
    ("count_zero_match", 728, 0, {9: 2}, 0x84, 0),
    ("big_count_wrap", 728, 0x10000, {9: 2}, 0x84, 0),
]


def main():
    fails = 0
    for name, item_id, count, tt, st, fl in CASES:
        want = mirror_cqin(item_id, count, tt, st, fl)
        got = run_c(item_id, count, tt, st, fl)
        ok = got == want
        print(f"{'OK  ' if ok else 'FAILA'} {name}: want={want} got={got}")
        if not ok:
            fails += 1
    total = len(CASES)
    print(f"{total - fails}/{total} casos verdes")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
