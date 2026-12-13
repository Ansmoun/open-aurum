#!/usr/bin/env python3
"""Golden de getItemUseDataType @ELF 0x630f8..0x63122 y
getItemUseDataIdx @ELF 0x63124..0x6314a (Ghidra 0x730f8 / 0x73124).

Espejo Python INDEPENDIENTE del port port/src/inventory.c
(inven_get_item_use_data_type / inven_get_item_use_data_idx). Cada
caso corre el CLI `inven udata <id>` y compara type= e idx=.

Fuente: desensamblado capstone.
getItemUseDataType @0x630f8: push {r4,r5,lr}; r3 = *(GOT 0x79d70) =
0xe7ab2 (add r3,pc @0x630fe pc 0x63102 + W 0x16c6e @0x63120); loop r2
= 0..0x21 (34): r1 = tabla + r2*8 (lsls #3 @0x63102-4); r4 = (s16)
rec[0] (ldrsh [r1,r5], r5 = 0 @0x63108); r4 != id -> siguiente (bne
@0x6310c); match -> r0 = (u8)rec[+2] (ldrb [r1,#2] @0x6310e); agotado
-> r0 = 0xff @0x63118. Retorno (s8) (lsls/asrs @0x6311a-c).
getItemUseDataIdx @0x63124: push {r4,lr}; r2 = *(GOT 0x79d70) (add
r2,pc @0x6312a pc 0x6312e + W 0x16c42 @0x6314c); loop r3 = 0..0x21
(u8): r1 = (s16)*(r2 + 0) con r2 += 8 (ldrsh [r2,r4], r4 = 0
@0x63130); match -> devuelve r3; agotado -> r3 = 0xff @0x63142.
Retorno (s8) @0x63144-6.

Tabla use-item @0xe7ab2 (.data del binario, 34 records de 8 bytes: id
s16, type u8), volcada con PT_LOAD va 0x790c4 filesz 0x8d210.
Callers: useItem bl @0x631a0/@0x631a8 (useItem @0x63150 FALTANTE) y
handlePressButton bl @0x349de (@0x3477c FALTANTE) - wiring PENDIENTE.
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

# Tabla use-item @0xe7ab2 (.data del binario): (id, type).
USE_ITEM_TAB = [
    (768, 0), (769, 0), (770, 0), (771, 2), (772, 2), (773, 2), (774, 4),
    (775, 4), (776, 4), (777, 5), (778, 6), (779, 6), (780, 6), (781, 6),
    (782, 6), (783, 6), (786, 12), (788, 11), (789, 10), (790, 7),
    (791, 8), (792, 9), (793, 15), (794, 20), (795, 16), (796, 17),
    (797, 13), (798, 14), (799, 18), (800, 19), (801, 19), (802, 19),
    (803, 19), (804, 19),
]


def s8(v):
    return v - 256 if v > 127 else v


def mirror(id_):
    """El asm compara r4 = (s16)rec[0] con r0 completo (cmp r4, r0):
    match solo si el (s16)del record == (int)id (igualdad exacta de 32
    bits; id 0x1FFFF con record -1 NO matchea porque -1 != 0x1FFFF)."""
    for i, (rid, t) in enumerate(USE_ITEM_TAB):
        if rid == id_:
            return (t, i)
    return (-1, -1)


def run_c(id_):
    out = subprocess.run([BIN, "x", "inven", "udata", str(id_)],
                         capture_output=True, text=True).stdout
    got = {}
    for tok in out.split():
        k, _, v = tok.partition("=")
        got[k] = int(v)
    return (got["type"], got["idx"])


CASES = [
    ("first", 768),
    ("last", 804),
    ("mid", 777),
    ("type0", 769),
    ("type2", 772),
    ("type4", 775),
    ("type5", 777),
    ("type6", 781),
    ("type12_gap", 786),
    ("skip_787", 787),
    ("skip_785", 785),
    ("type20", 794),
    ("type19_first", 800),
    ("type19_repeat", 803),
    ("nomatch_low", 767),
    ("nomatch_high", 805),
    ("nomatch_zero", 0),
    ("nomatch_neg", -1),
    ("id_65535", 65535),
    ("id_0x1ffff", 0x1FFFF),
    ("id_0x10300_hi", 0x10300),
    ("id_minus1", -1),
]


def main():
    fails = 0
    for name, id_ in CASES:
        want = mirror(id_)
        got = run_c(id_)
        ok = got == want
        print(f"{'OK  ' if ok else 'FAILA'} {name}: want={want} got={got}")
        if not ok:
            fails += 1
    total = len(CASES)
    print(f"{total - fails}/{total} casos verdes")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
