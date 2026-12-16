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

## 2. Stash: busqueda, borrado y movimiento stash <-> inventario (B2 u2)

Portado en `port/src/inventory.{h,c}`. Golden: modos `sstash`/`rstash`/
`tostash`/`tostash2`/`fromstash` en `tests/inventory_golden.c` + espejos
`mirror_tostash`/`mirror_fromstash` en `tests/inventory_test.py`
(25 checks nuevos; total 972).

### Global nuevo

`inven_sel_rec_ptr` @ELF 0x10ea58 (u32 en el ELF): puntero al record
seleccionado; escrito por moveItemInvenToStash @0x65768 y
moveItemStashToInven @0x65398 (`*(int*)0x10ea58 = base + idx*0x6a`), y por
los handlers de shop/menu (docs/contract_shop.md). Leido como fuente del
record en los paths setItem/memcpy de ambas move.

### searchItemFromStash @0x65708 — `inven_search_item_from_stash(id)`

Slots: 0x79828 -> stashInvenMaxSize (0x11ebc2); 0x7977c -> stashItemInven
(0x11ebc4). `for i en [0, (s8)max): si (s16)stash[i].id == id return rec;`
NULL si no.

### removeStashItem @0x627d8 — `inven_remove_stash_item(idx)`

```
while (idx + i < (s8)*cur - 1) memcpy(slot[idx+i], slot[idx+i+1], 0x6a);
    // blx 0x1ad04 (memcpy, dst=r0 src=r1 n=r2) @0x627fe
if ((s8)*cur > 0) {                       // @0x6281a
    slot[cur-1].id = -1;                  // strh 0xFFFF @0x6282a (solo id)
    *cur -= 1;                            // strb @0x6282e
}
```

### moveItemInvenToStash @0x65750 — `inven_move_item_to_stash(arr, idx)`

`rec = arr + idx*0x6a; *0x10ea58 = rec; id = (s16)rec[0]; count = (s16)rec[2];`
- id < 0 -> **1** (r4=1 @0x65764).
- `checkFullStashInven(id, count) != 2` -> **0** (bl 0x65644 @0x65782).
- b5 = (s8)ITEM_DATA[id*9+5] (slot 0x792e0 @0x65790).
- **b5 == 0 (apilable)**: per_u16 = (u16)itemMaxNum (slot 0x795ac @0x657aa);
  found = searchItemFromStash(id) (bl 0x65708 @0x657b0).
  - found == 0: q = (s8)(count / per) (idivmod @0x657cc); si q > 0:
    idx_e = fn_627ae(stash, (s8)*max) UNA vez (bl 0x627ae @0x657ea; -1 ->
    **0** via bpl @0x657fe); por k en [0,q): setItem(stash[idx_e+k], id,
    (s8)rec[0x12]) (bl 0x64230 @0x65812), stash[idx_e+k].count = per
    (strh @0x6582a), (*cur)++ (0x65830). Luego rem = (u16)(count % per)
    (idivmod @0x65844); si (s16)rem > 0: idx_e = fn_627ae (-1 -> **0**
    @0x65872, tras haber escrito los slots llenos), setItem,
    count = rem (strh @0x6588e), (*cur)++; -> **1**.
  - found != 0 (b 0x658ea): bucle `while ((s16)done < count)` (done
    empieza en b5 = 0 en sp+4): slot = fn_65144(stash, (s8)*max, id)
    (bl 0x65144 @0x658a4); si (s16)slot.id >= 0 -> slot.count++ (u16,
    0x658dc); si no -> idx_e = fn_627ae, setItem + (*cur)++ (0x658cc);
    done++. -> **1**.
- **b5 != 0**: idx_e = fn_627ae (bl @0x65906; -1 -> **0** @0x6590c);
  setItem(dst, id, (s8)rec[0x12]) (0x65922); memcpy(dst, rec, 0x6a)
  (blx 0x1ad04 @0x6592c, machaca el setItem); (*cur)++; -> **1**.

### moveItemStashToInven @0x6537c — `inven_move_item_from_stash(idx)`

`rec = stash + idx*0x6a; *0x10ea58 = rec; id = (s16)rec[0]; count = (s16)rec[2];`
- idx < 0 -> **0** (@0x653a2); id < 0 -> **0** (@0x653ae).
- switch getItemInvenType(id) (bl 0x62930 @0x653b6): cat 0/1/2 eligen
  max/cur/arr via slots 0x792f8/0x792e4/0x792e8 (main: 0x123b48/49/4a),
  0x794a8/0x794ac/0x7961c (stuff: 0x122e06/07/08), 0x79310/0x794b0/0x79314
  (card: 0x120644/45/46) = la tabla de inven_pick; otra cat -> **0**.
- `checkFullInven(id, count) != 2` -> **0** (bl 0x65074 @0x65416).
- **b5 == 0**: ret = putItemToInven(id, count, 0) (bl 0x65178 @0x65438);
  return (ret == 0) (rsbs/adcs @0x6543c). El record de stash NO se toca.
- **b5 != 0**: idx_e = fn_627ae(arr, (s8)*max) (bl @0x6544a; -1 -> **0**
  @0x65450); setItem(dst, id, (s8)rec[0x12]) (0x65468); memcpy(dst, rec,
  0x6a) (blx 0x1ad04 @0x65472); *cur = (u8)(*cur + 1) (0x6547a, escritura
  por el switch de cat); -> **1**.

### DESVIOS documentados (escrituras OOB del asm, omitidas en el port)

1. Caso apilable con pila (0x658a4): si fn_65144 devuelve -1 el asm lee
   `arr[-0x6a]` = 0x11eb5a (dentro de equip[7]) y escribría ahi; el port
   omite la iteracion (solo done++).
2. fn_627ae == -1 dentro del bucle merge (0x658ba): el asm escribe en
   arr[-0x6a] y hace cur++; el port omite ambos.
3. Caso apilable sin pila (0x657fa): el asm escribe stash[idx_e+k] sin
   acotar; el port omite escrituras con idx_e+k >= 64 (fuera de
   stashItemInven) pero mantiene el cur++ (fiel al asm).

### Cobertura golden

sstash: encontrado/pos 0/16 llenas/otra id. rstash: desplazamiento con
idx 0/ultimo, cur 0 (sin cambio), 16 slots con idx 7. tostash: sin pila
(count 100/101/30/0), idx vacio, con pila (merge 120; 75 llena dos
stacks), stash llena sin pila (q>0 sin hueco -> 0; count 0 -> 1 no-op),
no apilable (copia completa; llena -> 0). fromstash: apilable a main
vacia (3 slots de 50/50/20), con merge previo, no apilable (copia
completa del record con count de stash), sin hueco (0), checkFull 3
(libre 0), idx -1 (0).

### Verificacion

- `python3 tests/inventory_test.py` -> 972 checks OK.
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## SS3 - B2 u3: sets de equipo y limites de upgrade (2026-12-02, BRAVO)

4 funciones nuevas 1:1 (ELF, Thumb, verificadas con capstone):

### getSetItemTypeId @0x639f0 (Ghidra 0x739f0)

Port: `inven_get_set_item_type_id` (inventory.c). Set-type de un item
equipable: `if ((s8)ITEM_DATA[id*9+1] != 3) return -1` (ldrsb @0x63a00);
tabla de rangos SET_ITEM_DATA @0xe7a3e (GOT 0x63a12+0x15d86 = 0x79798,
29 entradas de base s16 + len s16, ids de sets 571..644 y 805..868):
primer i con base <= id < base+len -> return (s8)i (contador u8);
agotada -> 0 (movs r3,#0 @0x63a32).
DESVIO id<0: el asm indexa ITEM_DATA con id*9+1 negativo (bytes previos
en .rodata @0xeeae8 = 0); verificado que dan != 3 para todo id negativo
razonable, el port devuelve -1 directo; solo id = -364/-452 leerian
basura == 3 en el asm (ids imposibles: los ids de item son 0..867 o -1).

### equipSetItemTypeCount @0x65d30 (Ghidra 0x75d30)

Port: `inven_equip_set_item_type_count` (inventory.c). Cuenta (u8) cuantos
de los 8 records de equipItemInven (GOT 0x65d3c+0x13884 = 0x795c0 ->
0x11e872) cumplen (s8)rec[0x12] == 3 (ldrsb @0x65d48) y
getSetItemTypeId((s16)rec[0]) == set_type (bl @0x65d52). Bloque de manos
(0x65d68): si (s16)equip[4].id (ldrsh +0x1a8) == (s16)equip[3].id
(ldrsh +0x13e) y getSetItemTypeId(lh) == set_type y
getSetItemTypeId(lh) == set_type (DOS llamadas duplicadas @0x65d78 y
@0x65d82 con ldrsh repetido @0x65d80, reproducidas 1:1 en el port) y
(s8)equip[3][0x12] == 3 (ldrsb +0x150) -> count-- (u8 wrap @0x65d94).
Devuelve (s8)count.

### equiplimitvalue @0x66afc (Ghidra 0x76afc)

Port: `inven_equip_limit_value` (inventory.c). Limite de upgrade:
lvl < 0 -> 0 (blt @0x66b02); lvl <= 0x63 -> (s16)(u16)ldrh
ITEM_OPTION_DATA[id*0x1a + 2] (GOT 0x66b12+0x12ade = 0x795f0 -> 0xe7bc2,
muls 0x1a @0x66b0c); si no: q = ((lvl-1)<<2)/3 (__aeabi_idivmod @0x6e9b8;
(lvl-1)<<2 >= 400 positivo: cociente C == cociente idivmod) y
(s8)ITEM_DATA[id*9] != 9 (ldrsb @0x66b24, cmp #9 @0x66b2a) -> q + 0xa;
== 9 -> ((q+0xa)/3)+1 (idivmod @0x66b40, adds @0x66b44). Devuelve (s16)
(lsls/asrs #0x10 @0x66b4a).

### getEquipGroupItemId @0x64cec (Ghidra 0x74cec)

Port: `inven_get_equip_group_item_id` (inventory.c). Sorteo de un item de
grupo. Bucle 1 (0x64d02, stride 9 hasta ITEM_DATA + 0x1e84 @0x64d2c):
count (u16) de items con checkEquipItem((u8)rec[0]) (bl 0x63b3c @0x64d06;
el callee hace lsls/lsrs #0x18 = zero-extend, pasar rec[0] directo es
bit-exacto), (s8)rec[1] == group (ldrsb @0x64d10) y (s8)rec[2] == param2
(ldrsb @0x64d18). count == 0 -> -1 (0x64d88). n = getRandom((s16)count)
(lsls/asrs #0x10 @0x64d32, bl 0x6baf4 @0x64d36); objetivo = n+1
(str [sp] @0x64d3e). Bucle 2 (0x64d42, indice u16 hasta 0xd9<<2 = 868
@0x64d84): checkEquipItem; group >= 0 exige (s8)rec[1] == group (cmp r7,#0
blt @0x64d4e salta el chequeo con group < 0); si pasa, (s8)rec[2] ==
param2 -> count2++ (u16) y el chequeo (s16)count2 == objetivo corre en
ambos caminos (@0x64d6a, tras el bne de rec[2]; equivalente: count2 solo
cambia en los match, donde el chequeo corre siempre) -> return (s16)
indice actual (0x64d8a usa r5 ANTES de incrementar). Agotado -> -1.

### RNG inyectable (convencion)

getRandom @0x7baf4 es time-seeded (no determinista, rng.c). El asm llama
directo; el port expone `int (*inven_rng)(int n) = rng_get` (inventory.c)
y los golden inyectan un stub determinista (mismo en espejo), igual que
boss.h rng / enemyai.h rand_less.

### Cobertura golden (tests/inventory_golden.c + inventory_test.py)

settype: 871 casos (todos los ids + -1/-2/-100). setcount: 13 escenarios
de 8 pares id/f12 (sets reales de las 2 gamas, f12 != 3, manos
duplicadas con/sin decremento, wrap, id -1 via DESVIO). limitval: 60
casos (lvl -1..100 por 5 ids, 101..50000 con/sin type 9, truncado s16).
grpid: 42 casos (7 pares (group,param2) x 6 seeds de RNG). Total test:
1958 checks OK.

### Verificacion

- `python3 tests/inventory_test.py` -> 1958 checks OK.
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## SS4 - B2 u4: posicion de equipo y sorteo por nivel de enemigo (2026-12-02, BRAVO)

2 funciones nuevas 1:1 (ELF, Thumb, verificadas con capstone):

### getEquipItemPosFromInvenItem @0x639c4 (Ghidra 0x739c4)

Port: `inven_get_equip_item_pos_from_inven_item` (inventory.c). id =
(s16)it[0] (ldrsh @0x639c8); type = (u8)ITEM_DATA[id*9] (ldrb @0x639d4,
slot 0x639d0+0x15910 = 0x792e0); type > 0x10 -> -1 (movs r0,#0xff
@0x639ca, bhi @0x639d8); si no EQUIP_POS_TAB[type], tabla 17 B @0x77a0e
(GOT 0x639dc+0x14008+0x26; el anchor 0x639e0 + 0x14008 = 0x779e8, la zona
de INVEN_CAT_TAB/WEAPON_TYPE_TAB): {3,3,3,3,3,3,3,3,3,4,6,1,7,5,0,2,2}.
DESVIO id<0: el asm lee ITEM_DATA[id*9] con indice negativo; los bytes
@0xeead0..0xeeaf0 estan en gamedata.h como ITEM_DATA_PRE (cola del string
"KEY_STR_104" + ceros) y el port los usa para id in [-3,-1] (id=-1/-2 ->
type 0 -> pos 3, id=-3 -> type 0x59 -> -1, identico al asm); id <= -4
leeria fuera de ITEM_DATA_PRE (ids imposibles) -> -1.

### getEquipItemWithEnemyLevel @0x64a34 (Ghidra 0x74a34)

Port: `inven_get_equip_item_with_enemy_level` (inventory.c). Sortea un
item equipable cercano al nivel del enemigo; usa getRandom x2 (inyectable
inven_rng) y getWeaponItemType @0x63894 (ya port en item.c).

Fase 1 (0x64a3a..0x64ae8), q = level/10 (idivmod signed):
- q == 0: lo = (u16)(level-2), hi = (u16)(level+3) (@0x64a54).
- q == 1: lo = (u16)(level-2), hi = (u16)(level+4) (@0x64a5e).
- resto: lo = (u16)((u16)(level-1) + level/-40) (idivmod trunc @0x64a6e),
  hi = (u16)(level+1+level/8) (asr #3 @0x64a80).
- (u16)(level-100) <= 9 (@0x64a96): hi = (u16)(level+1+level/8), lo =
  level (@0x64a9a).
- si no: (s16)lo > 99 -> lo -= 100 (@0x64ab0); (s16)hi > 99 -> hi -= 100
  (@0x64abe).
- lo < 0 (s16) -> lo = 0 (mvns/asrs mask @0x64ac8).
- (s16)lo > (s16)hi -> r7 = 1, upper = 100 (@0x64ae4); si no r7 = lo,
  upper = hi.
- r6 = level (se mantiene desde la entrada; en param==3 se reasigna).

param == 3 (0x64af2..0x64b4c): lo = (u16)(level-0x16), upper =
(u16)(level+0xd); (s16)lo <= 0 -> r6 = upper, r7 = 1, lo = 1 (@0x64b48);
(s16)upper <= 100 -> r7 = (u16)(level-0x7a), r6 = (u16)(level-0x57)
(@0x64b36); si no bits = signbit((s16)lo) + carry((u32)100 >= (u32)(s16)lo)
(adcs @0x64b1e) y (u8)bits == 0 -> r7 = (u16)(level-0x7a),
r6 = (u16)(level-0x57), si no r6 = (u16)(level-0x57), r7 = 1, upper = 100.

group = ((u8)(param-1) <= 1) ? 0 : param (@0x64b54: param 1/2 -> 0).
flag = (u8)(signbit(getRandom(100)) + carry(39 >= rnd)) (@0x64b64/b70;
para rnd en [0,99] = rnd <= 39).

Bucle 1 (0x64b96, 868 items, ITEM_OPTION_DATA itera +0x1a): match si
checkEquipItem((u8)rec[0]) (bl 0x63b3c @0x64b9c), (s8)rec[1] == (s8)group
(@0x64bae), (s8)rec[2] != -1 (adds #1 beq @0x64bba),
getWeaponItemType((s16)idx) == (s8)flag (bl 0x63894 @0x64bc2) y
(s16)ITEM_OPTION_DATA[idx*0x1a] en [(s16)lo, (s16)upper] (@0x64bda/be6)
o en [(s16)r7, (s16)r6] (@0x64bea/bf6) -> matches++ (u16).
matches == 0 -> -1 (@0x64cd0). n = getRandom((s16)matches) @0x64c2e;
objetivo = n+1. Bucle 2 (0x64c3c, mismas condiciones): count2++ (u16) y
(s16)count2 == objetivo -> return (s16)idx (@0x64caa/cd4); agotado -> -1.
QUIRK: en 0x64c8c/0x64c94 el fallo del 2o rango salta al chequeo de
objetivo (0x64ca0) sin incrementar; como count2 no cambia y objetivo >= 1,
es equivalente a saltar el item (reproducido en el port).

### Cobertura golden (tests/inventory_golden.c + inventory_test.py)

eqpos: 873 casos (868 ids + -1..-5; cubre el DESVIO ITEM_DATA_PRE).
eqlev: 432 casos (24 niveles x 6 params x 3 seeds; cubre q 0/1/resto,
ventana level-100, ramas param==3 completas, truncado u16, ambos rangos,
objetivo > matches -> -1). RNG stub encadenado identico en C y espejo.
Total test: 3263 checks OK.

### Verificacion

- `python3 tests/inventory_test.py` -> 3263 checks OK.
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.
---

## SS5 - B2 u5: cooltime de uso de items (2026-12-02, BRAVO)

Funciones: setInvenCooltimeCounter @0x4f204, getInvenCooltimeCounter
@0x4f214, checkInvenItemUse @0x4f224, setInvenSameGroupTypeCooltime
@0x4f294.

### Globals

- `inven_cooltime_counter` @0x110198 (s32 via str/ldr; GOT slot 0x79af8).
- `inven_cooltime` @0x10ff9e: 10 records x 0xa (GOT 0x795c4). Record:
  +0 categoria s8 (3 = record invalido, se salta), +2 itemId s16,
  +6 cooltime s16, +8 max s16.

### Semantica asm

setInvenCooltimeCounter / getInvenCooltimeCounter: str/ldr directo del
s32 @0x110198.

checkInvenItemUse @0x4f224: bucle de 10 records step 0xa; salta el
record si (s8)rec[0] == 3 (@0x4f238/23c); salta si
(s8)ITEM_DATA[id*9] != (s8)ITEM_DATA[(s16)rec[2]*9] (ldrsb
@0x4f250/52, bne @0x4f256); si (s16)rec[6] > 0 (ldrsh @0x4f246,
bgt @0x4f25e) -> return 0. Tras el bucle: si (s8)ITEM_DATA[id*9] !=
0x1a -> return 1 (@0x4f272); si no, con c = getInvenCooltimeCounter():
return (int)(((unsigned)(c | (c-1))) >> 31) (@0x4f276..e), es decir 1
iff c <= 0.

setInvenSameGroupTypeCooltime @0x4f294: found = 0; mismo bucle con las
mismas condiciones de salto; el match con (s16)rec[6] <= 0 escribe
rec[6] = 0x3c; rec[8] = 0x3c (strh @0x4f2d8/da) y found = 1. found ->
return (@0x4f2ea); tipo != 0x1a -> return (@0x4f2f6); counter != 0 ->
return (@0x4f2fe); si no setInvenCooltimeCounter(0x3c) (@0x4f302).

### DESVIO documentado (id < 0)

checkInvenItemUse y setInvenSameGroupTypeCooltime leen
ITEM_DATA[id*9] con ldrsb sin validar id; con id negativo el asm lee
bytes previos a ITEM_DATA. El port usa `inven_item_type_byte`:
id >= 0 -> ITEM_DATA[id*9]; id en [-3,-1] -> ITEM_DATA_PRE (bytes
@0xeead0..0xeeaf0, ya en gamedata.h, bit-exacto con el asm); id <= -4
-> 0xff (bytes fuera del ELF mapeado, ids imposibles). Ambos caminos
reproducen el asm para todo id alcanzable. ITEMS del asm comparan el
byte con signo (ldrsb): 0xff se lee como -1 y nunca iguala un tipo
real.

### Cobertura golden (tests/inventory_golden.c + inventory_test.py)

Modo `ct <use|same> <id> <counter> <n> <4*n vals>`: 21 escenarios
cubren tabla vacia, cat==3 skipped, type match/no-match, c6>0 bloquea
use y salta same, tipo no-0x1a, counter>0/0/<0 con tipo 0x1a (truco
c|(c-1)), same escribe 0x3c en todos los matches y ruta counter=60.
Total test: 3284 checks OK (3263 previos + 21).

### Verificacion

- `python3 tests/inventory_test.py` -> 3284 checks OK.
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.
---

## SS6 - B2 u6: stripItemInven @0x5f874 (2026-12-02, BRAVO)

Funcion: stripItemInven @0x5f874 (Ghidra 0x6f874). Reutilizados sin
tocar: searchEmptyIdx @0x627ae (antes fn_627ae, ahora publico en
inventory.c como inven_find_empty) y setItem @0x64230 (item_set).

### Globals

- main max/cur/records: 0x123b48 / 0x123b49 / 0x123b4a (slots GOT
  0x792f8 / 0x792e4 / 0x792e8).
- equip records @0x11e872 (slot 0x795c0).
- Tabla de charsets @0x11c4f2 (stride 8: +0 setAnim s16, +2 head s8,
  +4 body s16; slot 0x79974), escrita por changeSetAnim (no portado).
- Byte weapon-type actual @0x7d040 (slot 0x799a4).

### Semantica asm

searchEmptyIdx(main, (s8)max) se llama SIEMPRE, antes de los checks
(@0x5f892). Retorno r3: 1 si idx < 0 (@0x5f898), id (s16) rec[0] < 0
(@0x5f8ae/b0) o (s8)cur >= (s8)max (@0x5f8c6/c8). Cuerpo: setItem(dst,
id, (s8)src[0x12]) @0x5f8de + memcpy(dst, src, 0x6a) @0x5f8e8 (el
memcpy machca el setItem; reproducido 1:1), cur++ u8 (@0x5f8f0),
switch via __gnu_thumb1_case_uqi @0x6e990 con tabla uqi @0x5f8fe =
{7,0x23,0x20,0x03,0x23,0x0b}: idx 1 -> freeMyHelmet @0x5f90e (0x58f28),
idx 3 -> freeMySword @0x5f940 (0x59030), idx 4 -> freeMyShield @0x5f906
(0x59084), idx 6 -> changeArmor/Righthand/Lefthand/Boots/Etclayer(0)
@0x5f918..38, idx 2/5 -> sin efecto; bhi @0x5f8f8 para idx-1 > 5.
Luego (u16)equip[idx].id = -1 (strh @0x5f94e); cs = getCharSetType()
@0x5f950; cs < 0 -> 0. Si no: tab = 0x11c4f2 + cs*8; changeHead((s8)
tab[2]) @0x5f968, changeBody((s16)tab[4]) @0x5f970,
changeSetAnim((s16)tab[0]) @0x5f97c, *(u8*)0x7d040 = (u8)
getCurrentWeaponType() @0x5f982/a, resetMyStat @0x5f98e (0x5d174),
return 1 (@0x5f992).

### DESVIO documentado

Si searchEmptyIdx devuelve -1 el asm copia a main[-1] (escritura OOB
en 0x123ae0, mismo patron que el DESVIO 2 de moveItemInvenToStash en
SS2); el port omite esa escritura (setItem + memcpy) y sigue con cur++
y el resto del flujo, igual que en SS2.

### Callbacks inyectadas

freeMy*/change* (unit/render, no portadas), getCharSetType @0x6b19c y
getCurrentWeaponType @0x6b338 (no portadas, lados unit/render) van via
InvenStripEnv (convencion LevelupEnv); el cableado real se hara en el
merge/wiring. La logica de records/retorno/tabla es 1:1 y se verifica.

### Cobertura golden (tests/inventory_golden.c + inventory_test.py)

Modo `strip <idx> <max> <cur> <cs> <id> <p12> <nocc>`: 20 escenarios
(idx 1..6 x cs {0,-1} para el switch completo, idx 0/7 sin calls,
idx -1, id<0, cur>=max, DESVIO sin hueco, charset con tabla
desplazada por cs, weapon byte). El log de stubs verifica orden y
argumentos (H/B/A + tabla, weapon 0x57, R). Total test: 3304 checks OK
(3284 previos + 20).

### Verificacion

- `python3 tests/inventory_test.py` -> 3304 checks OK.
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.
---

## SS7 - B2 u7: getMainInvenItemIndex @0x28334 + addGem @0x49cd0 (2026-12-02, BRAVO)

### Globals

- 0x10eafc (GOT 0x7960c): puntero al s16 con el indice del item
  seleccionado del inventario main (lo escriben los handlers de menu).
- 0x110ae8 (GOT 0x79400): contador de gems (s32).

### Semantica asm

getMainInvenItemIndex @0x28334: return (s16)del puntero @0x10eafc
(doble deref, ldrsh @0x2833c); si el puntero no esta inicializado el
asm tambien fallaria (sin gate, reproducido).

addGem @0x49cd0: sum = v + *0x110ae8 (adds @0x49cd8); store @0x49cdc;
si sum > 1000 signed (cmp 0x3e8/ble @0x49ce0) -> store 1000. Logica
local pura; los callers de compra (cash shop) estan OMITIDOS (regla
19 de ORDENES.md).

### Cobertura golden

Modos `miidx <v>` (7 valores, incluye extremos s16) y `addgem <cur>
<v>` (10 casos: cap 1000, suma exacta 1001, negativos, cruce de 600+
401). Total test: 3321 checks OK (3304 previos + 17).

### Verificacion

- `python3 tests/inventory_test.py` -> 3321 checks OK.
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.
---

## SS8 - B2 u8: checkWearItem @0x2b888 (2026-12-02, BRAVO)

Funcion: checkWearItem @0x2b888 (Ghidra 0x3b888). Reutilizados:
getWeaponItemType (item.c item_get_weapon_type), equiplimitvalue
(inven_equip_limit_value, u3).

### Globals (todas runtime .bss)

- 0x11c5a1 (GOT 0x794a4): clase del heroe (u8; 0/1/2).
- 0x11c37f (GOT 0x795ec): flags de desbloqueo; usados +0x42 y +0x44 (s8).
- unidad del heroe: el asm va via doble puntero (GOT 0x79318 ->
  0x11181c -> unit); nivel = (s16)unit[0x90].
- 0x11c4e1 (GOT 0x795a4): tabla job-allow (u8, indexada por (s8)type;
  tamano sin determinar).
- min-lvl por grupo: el asm llega via 4 slots de punteros (0x795f4 ->
  0x11c59e grupo 0x19, 0x795f8 -> 0x11c598 g 0x1a, 0x795fc -> 0x11c592
  g 0x1b, 0x79600 -> 0x11c58c g 0x1c); port = inven_wear_min_lvl[4].

### Semantica asm (msg = punteros de string .rodata, aqui como ids)

id < 0 -> 0. wt = getWeaponItemType(id); type = (u8)ITEM_DATA[id*9].
wt == 0: cls==2 y (u8)(type-7) > 1 -> popup(msg 1 = 0x75d24) -> 0;
cls!=2 y (u8)(type-7) <= 1 -> popup(1) -> 0; param_2 != 4 -> common;
cls==0: (s8)flag[0x42] > 0 y equip[3].id >= 0 y (u8)(type-4) <= 2 ->
popup(1) -> 0; cls==1: (s8)flag[0x44] > 0 y equip[3].id >= 0 y
type <= 3 -> popup(1) -> 0.
common: req = (s16)rec[0x10]; req > 0 y (s16)unit[0x90] < req ->
popup(msg 2 = 0x75d31) -> 0. (s8)joballow[(s8)type] == 0 -> 1.
group = (s16)ITEM_OPTION_DATA[id*0x1a]; (u16)(group-0x19) <= 3 ->
min = min_lvl[group-0x19], si no 0.
limit = equiplimitvalue(id, r1) con r1 HEREDADO del asm: param_2 si
wt != 0, cls si wt == 0 (@0x2b9be; Ghidra muestra 1 arg, el asm pasa
r1 sin tocar: DESVIO-quirk documentado, no sustitucion).
(s16)min >= limit -> 1. QUIRK: group == -1 -> 1 (adds #1/beq @0x2b9d2
con r5 = 1 de 0x2b9c6; Ghidra lo pierde). (u16)(group-0x19) <= 3 ->
popup(msg 3..6 = 0x75d3e/4b/58/65) -> 0; si no 0.
setPopupInfo(0, -1, msg, 0xf03300, -1, 1) via env (UI no portada).
NOTA datos: en el ELF solo existen grupos -1 y 0x19..0x1c (el camino
default del 2o switch es inalcanzable con datos reales).

### Cobertura golden

Modo `wearchk` (25 casos): id<0, rama wt==0 completa (cls 0/1/2 x
flags x rhid x type 7/8 y 0..3/4..6), nivel (req>herolvl y req<=lvl),
joballow 0/1, grupos 0x19..0x1c con min_lvl >=/< limit, group -1
(quirk -> 1). El espejo elige los ids dinamicamente desde el ELF.
Total test: 3346 checks OK (3321 previos + 25).

### Verificacion

- `python3 tests/inventory_test.py` -> 3346 checks OK.
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## SS9 - B2 u9: sortInventory @0x629d8 (2026-12-02, BRAVO)

`void sortInventory(int mode)` - ELF 0x629d8 (Ghidra 0x729d8, 154 lineas).

Port: `inven_sort_inventory(int mode)` en `port/src/inventory.c`; arrays y
aux3 en el mismo fichero; prototipos y contract en `port/src/inventory.h`.

Descubrimientos:
- Switch de entrada: `cmp r0,#5; bls` @0x629e0 + `bl __gnu_thumb1_case_uhi`
  @0x6e9a4; tabla uhi en lr = 0x629ea (6 entradas: 50, 39, 28, 17, 440, 6
  -> 0x62a4e main, 0x62a38 stuff, 0x62a22 card, 0x62a0c stash, 0x62d5a
  ret, 0x629f6 aux3). Ghidra decarto el bloque del caso aux3.
- Cada modo ordena un array de indices s16 (sort-arr) ascendente por el
  id s16 (offset 0) del record apuntado, con burbuja de contadores u16:
  init `arr[i] = i` para `i < (s8)count`; `outer = (u16)(count-1)`;
  mientras `(s16)outer > bound`: for `(i = start; (short)i != (s16)outer;
  i++)` comparando `key(arr[i]) > key(arr[i+1])` -> swap; `outer--`.
- Mode 0 (main): bound 0, start 1. Modes 1/2/3/5: bound 1, start 2 ->
  QUIRK: posiciones 0 (y 1) del arr quedan fijas (arr[0]=0, arr[1]=1).
- QUIRK card: el sort-arr de card @0x11ca62 solo tiene 96 s16 hasta el
  sort-arr de stuff @0x11cb22, aunque cardInvenMaxSize = 104. Con
  card_cur > 96 el asm original invadiria el arr de stuff. El port
  declara 96; los golden no prueban card cur > 96.
- Globals nuevas (todas .bss, ver docs/globals.md): 5 sort-arrs
  (0x11cb62/0x11cb22/0x11ca62/0x11c9e2/0x11c9dc), inventario aux3 de 3
  records (count 0x11e731 init 0 @0x53824; records 0x11e732, 3x0x6a,
  cierra exacto en equipMaxSize 0x11e870). Escritor de aux3_cur_size no
  localizado en el ELF (solo se lee aqui).
- Callers: removeCopyItem @0x72d60 y deleteMultiItemPopupKey llaman con
  mode 0 (main). getSortIndex @0x730d4 (lector del sort-arr) NO portado
  en esta unidad.

Golden: modo `sort <mode> <id_0..id_n-1>` (escribe ids en offset 0 de
cada record, cur = n, imprime el sort-arr resultante); 30 casos (5 modos
x escenarios con duplicados/negativos/bordes + passthrough de modes
4/6/-1). Espejo Python independiente con la misma burbuja u16.

Verificacion:

- `python3 tests/inventory_test.py` -> 3376 checks OK (3346+30).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## SS10 - B2 u10: gatherOverlapItem + sortItemInven + sortAllItemInven (2026-12-02, BRAVO)

- `gatherOverlapItem` ELF 0x65964 (Ghidra 0x75964, 59 lineas) ->
  `inven_gather_overlap_item(recs, count, env)`.
- `sortItemInven` ELF 0x65a40 (Ghidra 0x75a40, 70 lineas) ->
  `inven_sort_item_inven(recs, count_caller, maxn, kind, env)`.
- `sortAllItemInven` ELF 0x65b78 (Ghidra 0x75b78, 15 lineas) ->
  `inven_sort_all_item_inven(with_stash, env)`.
- `MC_knlFree` ELF 0x7bfc4 (Ghidra 0x8bfc4, 10 lineas) ->
  `inven_mc_knl_free(p)`.

Descubrimientos:
- El retorno r0:r1 de gatherOverlapItem (Ghidra undefined8) no lo usa
  ningun caller -> port como void (documentado).
- Switch de kind en sortItemInven: case_uqi @0x6e990 con tabla uqi
  @0x65a7c = {02,04,06,08} -> counts main 0x123b49 / stuff 0x122e07 /
  card 0x120645 / stash 0x11ebc3; kind > 3 (unsigned) -> count = 0.
  Ghidra decarto la tabla. El count del sort se RELEE de los globals,
  no es el param_2 (ese solo va a gatherOverlapItem).
- gatherOverlapItem: colecta records stackables ((s8)ITEM_DATA[id*9+5]
  == 0, GOT 0x792e0) en entries {idx s16, id s16, count s16}; los
  removeItemFromInvenUseIdx en ORDEN INVERSO y putItemToInven en directo
  (efecto: re-apilar). idx se pasa como (s8) (ldrb+sext @0x659fa).
  Para id < 0 el byte sale de ITEM_DATA_PRE[32+id*9+5] (id -1..-4
  bit-exacto; id <= -5 sentinel 0xff). Un slot vacio (-1) lee PRE[28]=0
  -> se colecta: comportamiento real del asm.
- sortAllItemInven: stash (0x40, kind 3, sin gather) solo si flag != 0;
  main 0x70/0, stuff 0x20/1, card 0x60/2 siempre. param_3 de
  card = 0x60 = 96, coherente con el quirk del sort-arr de card (SS9).
- Stack-protector del asm de sortItemInven omitido (artefacto).
- Callers: deleteMultiItemPopupKey llama sortAllItemInven; el env
  inyecta removeItemFromInvenUseIdx @0x62f88 (NO portado, depende de
  getItemInvenType + removeCopyItem + resetSlotSumItemId; unidad
  futura) y putItemToInven (ya portado como inven_put_item).
- Sin globals nuevas (usa counts/records ya documentados).

Golden: modos `gather <count> <id cnt...>` (9 casos, log R/P +
hex records), `sitem <kind> <maxn> <id cnt...>` (9 casos, incluye
kind 7 -> count 0) y `sall <flag> <nmain> <nstuff> <ncard> <nstash>`
(4 casos con ids LCG seed 1 y ITEM_DATA real). Espejo Python
independiente.

Verificacion:

- `python3 tests/inventory_test.py` -> 3398 checks OK (3376+22).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 11. SS11 (u11): cadena de eliminacion de items

Funciones (ELF; forma Ghidra +0x10000):

- removeItemFromInvenUseIdx @0x62f88 -> inven_remove_item_from_inven_use_idx
  (id, n, idx): if (idx < 0 || id < 0) return 0. cat =
  getItemInvenType(id) (r0 = id; el pdc perdio el argumento). cat
  0/1/2 -> records via GOT (0x792e8/0x7961c/0x79314); otro -> 0.
  rec = base + idx*0x6a SIN checar contra cur; id_at = (s16)rec[0]
  (ldrsh); id_at != id -> 0. Si (s8)ITEM_DATA[id*9+5] == 0
  (stackable): c = (u16)((u16)rec[2] - n) y strh ANTES de decidir;
  (s16)c > 0 -> NO elimina pero SI resetSlotSumItemId(id_at) y
  return 1; c <= 0 -> rec[2] = 0 y removeCopyItem(id, idx). No
  stackable -> removeCopyItem directo. Siempre resetSlotSumItemId
  (r7 = id_at). Return 1. El pdc declara undefined8 (CONCAT44 con
  id en r1, basura de retorno); callers usan r0 -> port int.
- removeCopyItem @0x62d60 -> inven_remove_copy_item (id, idx):
  cat = getItemInvenType(id); count = (s8)*count_ptr (0x792e4/
  0x794ac/0x794b0); recs (0x792e8/0x7961c/0x79314); cat fuera ->
  return. QUIRK id == 0x312 (786) -> setAutoLootState(0)
  (@0x62da6..ae, GOT 0x79af4 -> byte 0x1101e1). Barrido tabla
  cooltime (GOT 0x795c4, 8 records de 0xa): (s8)rec[0] == cat &&
  (s16)rec[2] >= 0 && == idx -> rec[2] = -1. BUG-COMPATIBLE:
  compara el itemId del record de cooltime contra el INDICE del
  slot eliminado. Shift loop j = idx+1..count-1 (cabecera
  @0x62f08: (j-1) < (s8)count-1 en words): cooltime rec[2] == j ->
  rec[2] = j-1 (counter u16 + idx, strh); SIEMPRE memcpy(dst,
  dst+0x6a, 0x6a) por iteracion (@0x1ad04). Si count > 0:
  *(u16*)(recs + (count-1)*0x6a) = 0xffff (solo 2 bytes, cnt
  intacto). *count_ptr = (u8)(count-1). if (cat == 0 &&
  (s8)*(GOT 0x7934c -> byte 0x10673c) != 0) sortInventory(0).
- resetSlotSumItemId @0x28548 -> inven_reset_slot_sum_item_id (id):
  slot = 0..7 (r2 u8): (s8)rec[0] != 3 && (s16)rec[2] == id ->
  resetSlotSum((s8)slot) y return; primer match gana.
- resetSlotSum @0x284cc -> inven_reset_slot_sum (slot): cat =
  (s8)rec[0]; itemId = (s16)rec[2] (ldrh+sext). cat == 3 ||
  itemId < 0 -> rec[4] = 0 (strh, 2 bytes: subfield +4 del record
  de cooltime). Si no: cat2 = getItemInvenType(itemId) (r0 =
  itemId); cat2 0/1/2 -> rec[4] = (u16)getItemTotalCount(recs_cat2,
  (s8)*count_ptr_cat2, itemId) (bl 0x65018; ya portado como
  inven_get_item_total_count); cat2 otro -> return sin escribir.
- setAutoLootState @0x4edcc -> inven_set_auto_loot_state (v):
  *(u8*)*(u32*)GOT 0x79af4 = (u8)v -> byte 0x1101e1.

Globals nuevas/actualizadas (ver docs/globals.md): 0x1101e1
(estado autoloot, nueva), 0x10673c (byte gate de sortInventory(0)
tras eliminar en main; NO es shadow_type 0x106730, hallazgos 20.7;
lector tambien removeItemFromInven @0x630d4; escritor no localizado
en esta unidad).

Golden: modos `rmi <cat> <id> <n> <idx> <asf> <npairs> <id cnt...>
<nct> <cat id sum cool max...>` (12 casos: stackable parcial y
agotamiento, no-stackable, id 0x312 autoloot, asf=1 con
sortInventory(0) observable en sort-arr de main, idx fuera de cur,
id negativo, idx negativo, cat mismatch, cooltime cat 3 skip),
`rss <slot> <nmain> <nstuff> <ncard> <nct> ...` (6) y `rssi <id>
...` (5, inventarios LCG seed 1), `aloot <v>` (5). Espejo Python
independiente (mk_ct/ct_hex/mirror_rm/mirror_rss).

Verificacion:

- `python3 tests/inventory_test.py` -> 3426 checks OK (3398+28).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 12. SS12 (u12): searchItemIdx + removeItemFromInven + getSortIndex

Funciones (ELF; forma Ghidra +0x10000):

- searchItemIdx @0x62784 -> inven_search_item_idx (recs, count, id):
  loop i (s8) mientras (s8)i < count; (s16)rec[i*0x6a][0] == id ->
  return (s8)i; agotado -> -1.
- removeItemFromInven @0x6301c -> inven_remove_item_from_inven
  (id, n): if (id < 0) return 0. cat = getItemInvenType(id) (r0 =
  id @0x6302c; el pdc perdio el argumento). DIFERENCIA clave con
  removeItemFromInvenUseIdx @0x62f88: el count de busqueda es el
  MAX, no el cur (slots 0x792f8 -> 0x123b48 main_max, 0x794a8 ->
  0x122e06 stuff_max, 0x79310 -> 0x120644 card_max; records si por
  cur-style 0x792e8/0x7961c/0x79314). idx = searchItemIdx(recs,
  (s8)max, id); idx < 0 -> 0. Stackable: c = (u16)((u16)rec[idx][2]
  - n), strh ANTES de decidir (@0x63092); (s16)c > 0 -> return 1
  SIN eliminar y SIN resetSlotSumItemId; c <= 0 -> rec[2] = 0 +
  removeCopyItem(id, idx). No stackable -> removeCopyItem. Return 1
  en ambos. SIN resetSlotSumItemId en ninguna rama (a diferencia
  del UseIdx). El pdc declara undefined8 (CONCAT44, r1 = basura);
  port int.
- getSortIndex @0x630d4 -> inven_get_sort_index (idx): gate = byte
  0x10673c (GOT 0x7934c, el MISMO byte que gatea sortInventory(0)
  en removeCopyItem @0x62f4a: confirmado que es el flag global de
  "sort activo"). Si gate != 0 -> idx = (u16)inven_sort_main[(u32)
  idx] (lsls #1 + ldrh @0x630e2..e8; GOT 0x79d6c -> 0x11cb62).
  Return (s16)idx.

getItemUseDataType @0x630f8 y getItemUseDataIdx @0x63124 ya estaban
portados en save.c (save_get_item_use_data_type/idx, tablas
0xe7ab2/0x110af6). Sin globals nuevas (slots ya documentados).

Golden: modos `sidx <count> <npairs> <id cnt...> <id>` (7),
`rmi2 <cat> <id> <n> <asf> <max> <cur> <npairs> <pairs...> <nct>
<ct...>` (8: parcial, agotado sin resetSlotSumItemId observable,
stuff/card, no-encontrado, found-beyond-cur con max 3, id<0,
asf=1 con sort) y `gsi <gate> <narr> <vals...> <nidx> <idx...>`
(4: gate 0 con truncado s16, gate 1 con arr, negativos). Espejo
Python independiente.

Verificacion:

- `python3 tests/inventory_test.py` -> 3445 checks OK (3426+19).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 13. SS13 (u13): checkUseStatInit

Funcion (ELF; forma Ghidra +0x10000):

- checkUseStatInit @0x635b4 -> inven_check_use_stat_init (void):
  sel = (s8)CLASE DEL HEROE 0x11c5a1 (GOT 0x794a4, ya documentada);
  cur = CLASS_BASE_STAT_DATA 0x100460 (GOT 0x79a9c, ya documentada,
  short*) + clase*0xc (muls #0xc @0x635ce; entrada de 4 shorts de
  stats base por clase). Devuelve 1 si ALGUNO de los 4
  requerimientos (s16 en 0x11c59c/0x11c596/0x11c590/0x11c58a, GOTs
  0x79708/0x79710/0x79718/0x79720; fuentes del espejo del menu
  in-game 0x11c580-86) es > cur[0..3] (comparaciones en orden con
  salida temprana @0x635d8/0x635ea/0x635fa/0x6360a); 0 si no
  (@0x6360e). Return truncado a u8. Sin globals nuevas: todas ya
  estaban en docs/globals.md (se actualizo su lector).
Golden: modo `usinit <sel> <nentries> <4 shorts x entry> <req0..3>`
(11 casos: entra por cada uno de los 4 reqs, frontera ==, sel que
indexa la tabla, negativos). Espejo Python independiente.

Verificacion:

- `python3 tests/inventory_test.py` -> 3456 checks OK (3445+11).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 14. SS14 (u14): getFoodGroupItemId

Funcion (ELF; forma Ghidra +0x10000):

- getFoodGroupItemId @0x63a44 -> inven_get_food_group_item_id (void;
  r0-r2 push solo alinean stack): sel = (s16)currentFieldMap
  0x110efe (ldrsh @0x63a56 via GOT 0x79324, global nueva
  inven_current_field_map); entry = MAP_DATA 0xbe2d6 (GOT 0x79508)
  + sel*0x24 (muls @0x63a5c); foodId = (u16)ldrh [entry+0xc]
  (@0x63a60); fid = (s16)foodId (@0x63a72); odd = foodId & 1
  (@0x63a6a). Bucle 1 (rec += 9 hasta base+0x1e84 = 868*9): cuenta
  items tipo 0x12 con match (s8)rec[2]: fid en [1,15] -> odd==1
  exige rec[2]==fid, odd==0 exige rec[2]==fid-1; si no: fid<0 ->
  return -1 DENTRO del bucle (@0x63a9e..a0), rec[2]==-1 -> skip.
  count==0 -> -1; target = getRandom((s16)count)+1 (bl 0x6baf4
  @0x63abe). Bucle 2 (indice u16 hasta 0x364): tipo 0x19 (EL PDC
  MIENTE: dice 0x12 en ambos bucles), misma logica de match pero SIN
  el return fid<0; ordinal++ (u16) en match; el chequeo
  target == (s16)ordinal @0x63b04..0a corre para TODO item 0x19
  haya hecho match o no (ambos bne caen ahi); cumple -> return
  (s16)indice (r2 antes de incrementar); agotado -> -1.

Datos reales (verificado desde el ELF): las 278 entradas de MAP_DATA
valen 0xFFFF en +0xc (fid = -1 < 0) y NO existe ningun item tipo
0x19 en ITEM_DATA -> con datos del juego la funcion SIEMPRE devuelve
-1 por el early-return fid<0 del bucle 1. Port 1:1 igualmente fiel a
todo el asm (ramas muertas incluidas y documentadas).

Golden: modo `food <sel> <seed>` (42 casos: 14 sels x 3 seeds; RNG
inyectado test_rng convencion grpid). El espejo Python lee foodId
del MAP_DATA del ELF y aplica la logica completa. Los caminos de
match odd/even y del bucle 2 son inalcanzables con datos reales
(no verificables contra el ELF ni por el binario original).

Verificacion:

- `python3 tests/inventory_test.py` -> 3498 checks OK (3456+42).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 15. SS15 (u15): getCrystalSocketCount

Funcion (ELF; forma Ghidra +0x10000):

- getCrystalSocketCount @0x6436c -> inven_get_crystal_socket_count
  (const short *rec): rec == 0 -> -1 (@0x6436e..70; -1 via
  movs+rsbs @0x643a8..aa). id = (s16)rec[0] (ldrsh @0x64376);
  checkEquipItem((u8)ITEM_DATA[id*9]) (bl 0x63b3c @0x64382, ITEM_DATA
  via GOT 0x792e0) falla -> -1 (@0x64388). n = (s8)rec[2] (ldrsb
  [r4,#4] @0x6438e: byte bajo del short 2). Loop i = 0..n-1
  (@0x643a2): v = (s16)rec[3+i] (ldrsh [r4,#6], r4 += 2 por
  iteracion @0x64396..9a); bit = (~v) >> 31 logico (mvns/lsrs
  #0x1f @0x6439c..9e) = 1 sii v >= 0; count += bit (@0x643a0).
  n <= 0 -> 0. Sin globals nuevas.

Golden: modo `csk <nvals> <shorts...>` (12 casos: NULL (nvals=0),
n=0, n con sockets vacios 0xFFFF / 0 / positivos / 0x8000, n negativo
(0x80, 0xFF), item no equipable, rec[1] irrelevante). Espejo Python
independiente sobre ITEM_DATA del ELF.

Verificacion:

- `python3 tests/inventory_test.py` -> 3510 checks OK (3498+12).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 16. SS16 (u16): isRecipeAll + isCardAll

Funciones (ELF; forma Ghidra +0x10000):

- isRecipeAll @0x64fc0 -> inven_is_recipe_all (void): recorre 30
  bytes de la global nueva 0x110c50 (GOT ELF 0x794b8,
  inven_recipe_slot_used[30], lector unico conocido hasta ahora);
  ldrb @0x64fc8, el PRIMER byte == 0 -> 0 (beq @0x64fcc -> bx lr con
  r0 = 0); agota 30 -> 1 (movs @0x64fd4).
- isCardAll @0x64fdc -> inven_is_card_all (void): recorre inven_card
  (GOT 0x79314 -> 0x120646) con paso 0x6a mientras r2 != 0x9f<<6 =
  0x27c0: 96 records, NO los 104 slots del array (los slots 96..103
  no se escanean; cubierto en golden). (s16)card[i][0] < 0 (ldrsh
  @0x64fea, blt @0x64fee) -> 0; todos >= 0 -> 1.

Golden: `rcpall <30 bytes>` (6 casos) y `cardall <n> <ids...>` (8
casos: vacio, -1 en 0/95/96/103, -32768, -2 en medio). Espejo Python
independiente.

Verificacion:

- `python3 tests/inventory_test.py` -> 3524 checks OK (3510+14).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 17. SS17 (u17): initUsingCrystalSlotInfo

Funcion (ELF; forma Ghidra +0x10000):

- initUsingCrystalSlotInfo @0x65004 -> inven_init_using_crystal_slot_info
  (void): escribe -1 (movs/rsbs @0x65006..08) en los 2 shorts de la
  global nueva 0x11c914 (GOT ELF 0x79d84,
  inven_using_crystal_sel[2]): strh @0x6500e y strh [r3,#2]
  @0x65010. Sin retorno.

Golden: modo `icsi <a> <b>` (4 casos: siembra valores distintos y
verifica que quedan -1 -1). Espejo trivial independiente.

Verificacion:

- `python3 tests/inventory_test.py` -> 3528 checks OK (3524+4).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 18. SS18 (u18): checkCardItem

Funcion (ELF; forma Ghidra +0x10000):

- checkCardItem @0x64a20 -> inven_check_card_item (int id): 6
  instrucciones, sin globals. r3 = (u8)(id - 0x11) (subs @0x64a22 +
  zero-extend lsls/lsrs #0x18 @0x64a24); cmp r2(1), r3 + adcs r0,r0
  @0x64a2c -> devuelve 1 sii (u8)(id-0x11) <= 1 (id & 0xFF en
  {0x11, 0x12}; p.ej. id 0x111 tambien da 1). Puro, sin efectos.

Golden: modo `cardit <id>` (15 casos: fronteras 0x10/0x11/0x12/0x13,
0, 1, alias 0x111/0x110/0x100/0x101/0x11+0x200, negativos -1/-2/
-0x11, 0xFF). Espejo trivial independiente.

Verificacion:

- `python3 tests/inventory_test.py` -> 3543 checks OK (3528+15).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 19. SS19 (u19): getMeltingResutItemId

Funcion (ELF; forma Ghidra +0x10000):

- getMeltingResutItemId @0x65d04 -> inven_get_melting_result_item_id
  (int id): d = (u16)(id - 778) (adds r0, 0xfffffcf6 @0x65d06 =
  -778, zero-extend lsls/lsrs #0x10 @0x65d08..0a); d > 5 -> -1
  (bhi @0x65d0e; retorno (s16)-1 via lit 0xffff @0x65d1c); si no
  (u16)ldrh [0x77a60 + d*2] (lsls #1 @0x65d12; tabla via pc-rel
  0x65d18 + 0x11cd0 = 0x779e8 + 0x78 = 0x77a60) y return (s16)
  @0x65d1e..20. Tabla nueva MELTING_RESULT_TAB (6 u16 = 706..711,
  extraida del ELF; indices > 5 inalcanzables por el bhi). Pura,
  sin globals BSS.

Golden: modo `melt <id>` (15 casos: 777..784, 788, -1, aliases
mod 0x10000 en ambos sentidos, 0, 100000). Espejo Python lee la
tabla del ELF (0x77a60, 12 bytes).

Verificacion:

- `python3 tests/inventory_test.py` -> 3558 checks OK (3543+15).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 20. SS20 (u20): getItemInfoTotalLine

Funcion (ELF; forma Ghidra +0x10000):

- getItemInfoTotalLine @0x2d968 -> inven_get_item_info_total_line
  (void): 5 instrucciones, getter puro: return *(u32*)0x10eaf4
  (ldr r3,[GOT 0x79780] = &global @0x2d96c; ldr r0,[r3]
  @0x2d96e). Global nueva inven_item_info_total_line (u32 BSS),
  contador de lineas de info de item (lectores de HUD pendientes
  de cablear).

Golden: modo `itline <v>` (5 casos: 0, 1, 42, -7, 0x7FFFFFFF).
Espejo trivial independiente.

Verificacion:

- `python3 tests/inventory_test.py` -> 3563 checks OK (3558+5).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 21. SS21 (u21): getDrawItemInfoStartY + setItemInfoTotalLine

Funciones (ELF; forma Ghidra +0x10000):

- getDrawItemInfoStartY @0x2cb90 -> inven_get_draw_item_info_start_y
  (void): 5 instrucciones, getter puro: return *(u32*)0x10eaf8
  (ldr r3,[GOT 0x79694] = &global @0x2cb94; ldr r0,[r3]
  @0x2cb96). Global nueva inven_draw_item_info_start_y (u32 BSS),
  coordenada Y inicial de dibujo de info de item.
- setItemInfoTotalLine @0x2d958 -> inven_set_item_info_total_line
  (int): 5 instrucciones, setter puro, par de SS20:
  *(u32*)0x10eaf4 = (u32)v (ldr r3,[GOT 0x79780] @0x2d95a;
  str r0,[r3] @0x2d95e). Sin retorno.

NOTA (defer): getDrawItemInfoStartY2 @0x2d948 (lee 0x10eaf0) queda
FALTANTE: su writer setDrawItemInfoStartY2 @0x2cba0 ya esta PORTADA
modelado como campo de InGameMenu (m->scroll_start_y2,
ingamemenu.c:43-46), no como global compartida; portearlo exige
refactor cruzado ingamemenu/shop, fuera de alcance u21 (ver nota en
inventory.h SS21).

Golden: modos `diy <v>` + `sitl <v>` (5+5 casos: 0, 1, 62, -3,
0x7FFFFFFF). Espejo trivial independiente.

Verificacion:

- `python3 tests/inventory_test.py` -> 3573 checks OK (3563+10).
- Suite completa: 68 tests, 0 fallas.
- `make all` + `make rayapp` rc=0, 0 warnings.

## 22. u303: sortItemInven 0x65a40 PORTADO 1:1 + golden (2026-12-16, ALFA)

CORRECCION DE METADATA: la seccion SS10 (u10, 2026-12-02, pipeline
viejo) documentaba `inven_sort_item_inven(recs, count_caller, maxn,
kind, env)` y goldens `sitem`, pero ESE CODIGO NO ESTA EN EL ARBOL
(grep sin resultados en port/src y tests/); la fila 0x65a40 de
ASM-VERIFICACION decia "1:1 | -" apuntando a shop.c/shop.h inexistentes.
El sort real nunca habia sido portado en la metodologia actual. Esta
unidad lo porta de verdad.

- `sortItemInven` ELF 0x65a40..0x65b5c (symtab 0x138 B) ->
  `inven_sort_item_inven(unsigned char *arr, int gather_n, int maxn,
  int kind)` en inventory.c/inventory.h. El RETRAZADO insn-a-insn
  CONFIRMA los descubrimientos de SS10 que siguen validos: tabla uqi
  @0x6e990 con lr=0x65a7c y bytes {02,04,06,08} -> targets
  0x65a80/84/88/8c, IDENTIDAD 0..3; el count del sort SE RELEE de los
  globals (kind 0 -> (s8)*inven_main_cur_size 0x123b49 via pool
  0x65b68=0xfffff430 -> GOT 0x792e4; 1 -> 0x122e07 via 0x65b6c ->
  0x794ac; 2 -> 0x120645 via 0x65b70 -> 0x794b0; 3 -> 0x11ebc3 via
  0x65b74=0xfffff9d8 -> 0x7988c; (unsigned)kind > 3 -> count = 0 por
  bhi @0x65a74); param_2 (gather_n) SOLO va a gatherOverlapItem
  @0x65a6c; stack-protector omitido (canario GOT 0x792f4, pool 0x65b64,
  __stack_chk_fail blx 0x1ad40 @0x65b56).
- NUEVO verificado hoy: ancla GOT r5 = W(0x65b60) + pc 0x65a52 =
  0x14462 + 0x65a52 = 0x79eb4 (misma ancla de u25/u302). PLT resuelto
  POR RELOC JUMP_SLOT (type 22) esta jornada: 0x1ad04=memcpy,
  0x1ad10=memset, 0x1acb0=malloc, 0x1ad40=__stack_chk_fail (los
  nombres por-uso usados desde u137 quedan confirmados).
- Algoritmo @0x65ab2-b44: selection sort ASCENDENTE sobre (s16)rec[0]
  (ldrsh @0x65ad6/da): para m en [0, count): i = (u16)(m+1) ([sp,0xc]),
  barrido de elem_ij = arr + (m+1+j)*0x6a (r6 @0x65ac4-ce/65b20)
  mientras (i+j) < count @0x65b26-2c; swap de records 0x6a (triple
  memcpy blx 0x1ad04 @0x65ae6/af0/afa con buf tmp 0x6a memset 0
  @0x65a5e) cuando elem_m > elem_ij SIGNED (cmp/ble @0x65adc-de), mas
  swap paralelo indices[i+j] <-> indices[m] @0x65afe-b1c (u16);
  indices = malloc(maxn*2) blx 0x1acb0 @0x65a98, indices[i] = (u16)i
  @0x65aa2-b0, free(indices) bl 0x6bfc4 @0x65b48. OJO: el fill y los
  swaps de indices acotan por count, NO por maxn (el asm desborda el
  heap si maxn < count; los callers reales pasan maxn = capacidad
  >= count).
- Firma del port SIN env: gatherOverlapItem es real (u137,
  inven_gather_overlap_item) y se llama directo; sin hooks nuevos.
- Caller real: sortAllItemInven 0x65b78 (pseudocode_pdc.txt:73630):
  (0x11ebc4, 0, 0x40, 3) si flag != 0; (0x123b4a, 0, 0x70, 0),
  (0x122e08, (s8)cur_stuff, 0x20, 1), (0x120646, (s8)cur_card,
  0x60, 2) siempre. CORRECION u304: gather_n NO es 0 — sortAllItemInven
  pasa (s8)byte count ACTUAL de cada global via ldrsb @0x65b8e/65ba2/
  65bb6/65bca (u303 lo documento mal como 0).

Golden: `tests/sortinv_golden.c` + `tests/sortinv_test.py` —
11 escenarios x 2 checks (records 0x6a + count byte) = 22 VERDE, espejo
Python independiente del asm. Los escenarios del sort usan gather_n
arbitrario no apilable (no-op demostrable), no la semantica del caller
real (ver u304). Cubre: los 4 kinds con su global propia
(incl. kind 3 = stash 0x11ebc4/0x11ebc3 CON gather_n=3 y ids apilables
0x2c2 -> SIN gather, discrimina el gate beq @0x65a64); kind 7 -> count
0 sin tocar; count 0x80 -> (s8) -128 sin tocar; ids negativos (0xfffe,
0xffff) antes que positivos; duplicados sin swap (solo >); slots
vacios (id 0) primero; count SE RELEE (arr de 5 records, cur=3,
gather_n=5 con ids 5..9 no apilables ITEM_DATA[id*9+5]=1 verificado ->
gather no-op demostrable -> solo ordena los 3 primeros); single.
Los internos de gatherOverlapItem NO se re-modelan (golden propio
u137); el escenario con gather real (merge de apilables) queda fuera
porque exigiria re-modelar remove_use_idx/remove_copy_item/put_item.

NOTA para BRAVO: la fila 0x65b78 (sortAllItemInven) de
ASM-VERIFICACION tambien cita goldens del pipeline viejo; el sort real
solo existe como hook m->sort_all_item_inven en ingamemenu.c (sin fn).
Pendiente de unidad propia.

Verificacion:

- `python3 tests/sortinv_test.py` -> OK 22 checks.
- Suite completa: 156 tests (ver /tmp/suite5.log al cierre de u303).
- `make all` rc=0, 0 warnings.

## 23. u304: sortAllItemInven 0x65b78 PORTADO 1:1 + golden (2026-12-16, ALFA)

Cierra el abierto de u303. `sortAllItemInven` ELF 0x65b78..0x65bd2
(symtab 0x5a B) -> `inven_sort_all_item_inven(int with_stash)` en
inventory.c/inventory.h. Trazado insn a insn:
- Prologo @0x65b78-7c: push {r4,lr}; ancla GOT r4 = W(0x65bd4) + pc
  0x65b80 = 0x14334 + 0x65b80 = 0x79eb4 (misma ancla u25/u302/u303).
- Gate @0x65b7e-80: arg0 != 0 -> sort del stash ANTES de los otros 3.
- 4 llamadas sortItemInven bl 0x65a40 (@0x65b92/65ba6/65bba/65bce)
  con patron comun: r0 = *(GOT slot) = base del array, r1 = (s8)*
  (GOT slot count) via ldrsb [r3,r1] con r1=0, r2 = maxn, r3 = kind:
  stash (arr GOT 0x7977c -> 0x11ebc4, count 0x7988c -> 0x11ebc3,
  0x40, 3; pools 0x65bd8 = 0xfffff8c8, 0x65bdc = 0xfffff9d8); main
  (0x792e8 -> 0x123b4a, 0x792e4 -> 0x123b49, 0x70, 0; pools 0x65be0 =
  0xfffff434, 0x65be4 = 0xfffff430); stuff (0x7961c -> 0x122e08,
  0x794ac -> 0x122e07, 0x20, 1; pools 0x65be8 = 0xfffff768, 0x65bec =
  0xfffff5f8); card (0x79314 -> 0x120646, 0x794b0 -> 0x120645, 0x60,
  2; pools 0x65bf0 = 0xfffff460, 0x65bf4 = 0xfffff5fc). Cola pop
  {r4,pc} @0x65bd2.
- CORRECION sobre u303: el gather_n de las llamadas NO es 0 — es el
  (s8)byte count ACTUAL de la categoria (ldrsb @0x65b8e/65ba2/65bb6/
  65bca). Documentado mal en u303 y corregido alli (contract §22,
  c05_fase2 §27). Consecuencia: para main/stuff/card el gather SI
  corre con los apilables reales del inventario (merge); para el
  stash kind 3 el callee lo salta (beq @0x65a64).
- Callers (XREFS pdc): 0x35684/0x35df6/0x37426/0x3772e/0x3c71a/
  0x3caf6. En el port sigue el hook m->sort_all_item_inven
  (ingamemenu.c); el fn real queda disponible.

Golden: `tests/sortall_golden.c` + `tests/sortall_test.py` —
4 escenarios x 8 checks (4 arrays x records+cur) = 32 VERDE. Todos
los ids de main/stuff/card no apilables (ITEM_DATA[id*9+5]=1
verificado para 0, 1, 5..9, 0x312) -> gather no-op demostrable (el
espejo no lo modela); escenario 2 con ids APILABLES 0x2c2 en el
stash -> discrimina el gate kind 3 por composicion (si el port
llamara gather, el merge de put_item escribiria en inven_main y el
check del main vacio fallaria); escenario 1 with_stash=0 -> stash sin
tocar; escenario 3 cur=0x80 -> (s8) en caller y callee -> sin tocar.
Curs inmutables (verificados).

Verificacion:

- `python3 tests/sortall_test.py` -> OK 32 checks.
- Suite completa: ver /tmp/suite6.log.
- `make all` rc=0, 0 warnings.
