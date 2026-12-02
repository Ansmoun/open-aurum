# Contrato BRAVO — INVENTARIO/EQUIPO (lane B2)

Convencion: Ghidra addr = ELF addr + 0x10000. Todas las direcciones de esta
doc son ELF salvo indicacion. Fuente: desensamble capstone de
`extracted/lib/armeabi/libGameNDKLIB.so` + `docs/pseudocode_pdc.txt`.
Nombres de globals: `docs/pseudocode_pdc.txt` (obj.*). Binario > docs.

## 1. checkEquipGroupTypeItem + manos + sockets + stash llena (B2 u1)

Portado en `port/src/inventory.{h,c}` (convencion real-globals, funciones
`inven_*`). Golden: `tests/inventory_golden.c` (modos eqgroup/eqrh/eqlh/
blksock/emptysock/stash) + `tests/inventory_test.py` (espejo independiente
desde ELF: ITEM_DATA @0xeeaf0, ITEM_OPTION_DATA @0xe7bc2).

### Globals nuevos (region .bss contigua, nombres de pdc)

| C | addr | tipo | init (initGamePlaying @0x53700+) |
|---|---|---|---|
| inven_equip_max_size | 0x11e870 | u8 | 8 (@0x53830) |
| inven_equip_cur_size | 0x11e871 | u8 | 0 (@0x53824) |
| inven_equip[8][0x6a] | 0x11e872 | records | ids -1 (@0x538a4+) |
| inven_stash_max_size | 0x11ebc2 | u8 | 0x10 (@0x53808) |
| inven_stash_cur_size | 0x11ebc3 | u8 | 0 (@0x53800) |
| inven_stash[64][0x6a] | 0x11ebc4 | records | ids -1 (@0x53810+) |
| item_max_num (itemMaxNum) | 0x11c934 | s16 | 0x32 = 50 (@0x53894) |

Regiones verificadas por tamano: equip 0x11e872..0x11ebc2 = 0x350 = 8x0x6a
(limitado por stashInvenMaxSize); stash 0x11ebc4..0x120644 = 0x1a80 = 64x0x6a
(limitado por cardInvenMaxSize @0x120644). Slots de equipo: mano derecha =
equipItemInven[3] (+0x13e = 0x6a*3; asm: r1=0x9f, lsls #1 -> 0x13e), mano
izquierda = equipItemInven[4] (+0x1a8 = 0x6a*4; r1=0xd4, lsls #1). Layout de
record: +0 id s16, +2 count u16, +4 plus s8, +6/+8/+0xa sockets s16.

### checkEquipGroupTypeItem @0x5d0c0 (Ghidra 0x6d0c0) — `inven_check_equip_group_type`

GOT base r5 = 0x5d0cc + 0x1cde8 = 0x79eb4. Slots: equip ptr = *(0x795c0) ->
0x11e872; ITEM_DATA = *(0x792e0) -> 0xeeaf0.

```
rh = (s16)ldrsh [equip + 0x13e]        // [3].id
lh_u16 = (u16)ldrh [equip + 0x1a8]     // [4].id
if (rh >= 0 && (s8)ITEM_DATA[rh*9] == group) return 1;   // cmp/beq @0x5d0e6
lh = (s16)lh_u16;                      // lsls/asrs @0x5d0ea
if (lh < 0) return 0;
return ((s8)ITEM_DATA[lh*9] == group); // subs/rsbs/adcs @0x5d0fe = igualdad
```

### checkRighthandEquipGroupTypeItem @0x5d114 — `inven_check_righthand_equip_group_type`

Slots directos (anchor insn+4 sin align4): 0x5d11e + 0x1c4a2 = 0x795c0;
0x5d130 + 0x1c1b0 = 0x792e0. `rh = (s16)[3].id; return rh >= 0 &&
(s8)ITEM_DATA[rh*9] == group;`

### checkLefthandEquipGroupTypeItem @0x5d144 — `inven_check_lefthand_equip_group_type`

Igual con offset 0x1a8 ([4]); slots 0x5d14e + 0x1c472 = 0x795c0,
0x5d160 + 0x1c180 = 0x792e0.

### checkBlockSocketItem @0x642d0 — `inven_check_block_socket(const unsigned char *it)`

Slots: 0x642e2 + 0x14ffe = 0x792e0 (ITEM_DATA); 0x642fe + 0x152f2 = 0x795f0
(ITEM_OPTION_DATA -> 0xe7bc2).

```
if (it == 0) return 0;
id = (s16)ldrsh [it];
if (checkEquipItem((u8)ITEM_DATA[id*9]) == 0) return 0;   // bl 0x63b3c
return (s8)ldrsb [it+4] < (s16)ldrsh [ITEM_OPTION_DATA + id*0x1a + 0x18];
```

### checkEmptySocketItem @0x64320 — `inven_check_empty_socket(const unsigned char *it)`

```
if (it == 0) return 0;
id = (s16)ldrsh [it]; if (id < 0) return 0;               // @0x6432e
if (checkEquipItem((u8)ITEM_DATA[id*9]) == 0) return 0;
count = (s8)ldrsb [it+4];
for (i = 0; i < count; i++)                               // cmp/blt @0x6435a
    if ((s16)ldrsh [it + 6 + 2*i] < 0) return 1;          // @0x64354
return 0;
```

Sockets en +6/+8/+0xa, coherente con ItemRefFull (f_06/f_08/f_0a = -1 por
defecto en setItem @0x74230).

### checkFullStashInven @0x65644 (Ghidra 0x75644) — `inven_check_full_stash(id, count)`

GOT base r5 = 0x65650 + 0x14864 = 0x79eb4. Slots (pool 0x656f0..0x65704):
ITEM_DATA = 0x792e0; cur = *(0x7988c) = 0x11ebc3; max = *(0x79828) = 0x11ebc2;
per = *(0x795ac) = 0x11c934 (itemMaxNum); arr = *(0x7977c) = 0x11ebc4.

```
b5 = (s8)ITEM_DATA[id*9 + 5];
per_u16 = (u16)*per;                                  // ldrh @0x65674
if (b5 == 0) {
    if (searchItemFromInven(id) != 0) {               // bl 0x6295c
        getItemTotalCount(arr, (s8)*cur, id);         // bl 0x6518; r0 DESCARTADO
        per = (s16)*per;                              // ldrsh @0x65698
    } else per = (s16)per_u16;
    q = count / per; rem = count % per;               // idivmod x2 (0x6e9b8/0x6ea94)
    needed = (u8)q; if ((u8)rem != 0) needed = (u8)(needed + 1);
    total = (s8)*cur + (s8)needed;
    return total > (s8)*max ? 3 : 2;                  // cmp/bgt @0x656cc
} else {
    a = (s8)*cur; b = (s8)*max;
    return 2 + (a >> 31) + ((u32)b >> 31) + ((u32)a >= (u32)b ? 1 : 0);
    // asrs/lsrs/adcs @0x656e0..0x656e8: = 3 si a >= b, 2 si no (a,b >= 0)
}
```

Quemas replicadas:
- **r0 de getItemTotalCount se descarta** (0x6569c `adds r0, r7, #0`
  recarga count antes del idivmod): la llamada se conserva en el port
  (1:1) pero el total no afecta al resultado; `per` es itemMaxNum en ambos
  caminos del search (u16-snapshot vs ldrsh fresco, mismo valor).
- Divisiones por idivmod con `per = 0` colgarian en el original; no
  cubiertas en tests (itemMaxNum init = 50).
- Comparacion final con (s8) en cur/max/needed y `bgt` firmado.

### Cobertura golden (39 checks nuevos; total suite 947 en inventory_test)

eqgroup: rh match / lh match / ambos vacios (-1) / ambos mismatch / mixtos /
grupo distinto / lh = -2. eqrh + eqlh: match / mismatch / id -1.
blksock: plus < limite (1), plus == limite (0), plus > limite (0), plus 0,
no equipable (0), NULL (0). emptysock: socket -1 (1), todos >= 0 (0),
count 0 (0), multiples negativos (1), id < 0 (0), no equipable (0), NULL
(0). stash: apilable con/sin id en inventario principal, counts 100/101/50,
cur 0/14/15 con rounding de remainder; no apilable cur == max (3) y cur <
max (2).

### Verificacion

- `python3 tests/inventory_test.py` -> 947 checks OK.
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.
