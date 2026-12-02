/* Subsistema de inventario principal (main/stuff/card).
 *
 * Globals .bss del ELF (cero-init; los max-size quedan en 0 hasta que corra
 * la inicializacion original, pendiente de portear):
 *   mainInvenMaxSize      @ELF 0x123b48 (u8)
 *   currentMainInvenSize  @ELF 0x123b49 (u8)
 *   mainItemInven         @ELF 0x123b4a (0x2e60 = 112 records x 0x6a)
 *   stuffInvenMaxSize     @ELF 0x122e06 (u8)
 *   currentStuffInvenSize @ELF 0x122e07 (u8)
 *   stuffItemInven        @ELF 0x122e08 (0xd40 = 32 records x 0x6a)
 *   cardInvenMaxSize      @ELF 0x120644 (u8)
 *   currentCardInvenSize  @ELF 0x120645 (u8)
 *   cardItemInven         @ELF 0x120646 (0x27c0 = 104 records x 0x6a)
 *
 * Record de inventario (0x6a = 106 B; el ItemRefFull de setItem @0x74230
 * ocupa los primeros 0x57):
 *   +0x00 id (s16)   +0x02 count (u16)   +0x57..0x69 sin mapear todavia.
 *
 * Funciones porteadas 1:1 (Thumb, verificado con capstone):
 *   getItemInvenType    @ELF 0x62930 (Ghidra 0x72930)
 *   searchItemFromInven @ELF 0x6295c
 *   getItemTotalCount   @ELF 0x65018
 *   getItemTotalNum     @ELF 0x65046
 *   checkFullInven      @ELF 0x65074
 */
#ifndef INVENTORY_H
#define INVENTORY_H

#define INVEN_RECORD_STRIDE 0x6a
#define INVEN_MAIN_SLOTS 112
#define INVEN_STUFF_SLOTS 32
#define INVEN_CARD_SLOTS 104

extern unsigned char inven_main_max_size;      /* 0x123b48 */
extern unsigned char inven_main_cur_size;      /* 0x123b49 */
extern unsigned char inven_main[INVEN_MAIN_SLOTS][INVEN_RECORD_STRIDE];
extern unsigned char inven_stuff_max_size;     /* 0x122e06 */
extern unsigned char inven_stuff_cur_size;     /* 0x122e07 */
extern unsigned char inven_stuff[INVEN_STUFF_SLOTS][INVEN_RECORD_STRIDE];
extern unsigned char inven_card_max_size;      /* 0x120644 */
extern unsigned char inven_card_cur_size;      /* 0x120645 */
extern unsigned char inven_card[INVEN_CARD_SLOTS][INVEN_RECORD_STRIDE];

/* getItemInvenType @0x62930: categoria de inventario del item id.
 * type = ITEM_DATA[id*9]; if ((u8)(type - 0x12) <= 0xa)
 * cat = INVEN_CAT_TAB[type - 0x12] (11 B @ELF 0x779e8:
 * {2,0,0,0,0,0,0,0,0,0,1}); si no cat = 0.
 * 0 = main, 1 = stuff (materiales), 2 = card. */
int inven_get_item_inven_type(int id);

/* getItemTotalCount @0x65018: suma de count (u16, saturado a 0xffff)
 * de los slots con id, iterando size slots. Devuelve (short). */
int inven_get_item_total_count(const unsigned char *arr, int size, int id);

/* getItemTotalNum @0x65046: numero de slots con id (u16). (short). */
int inven_get_item_total_num(const unsigned char *arr, int size, int id);

/* searchItemFromInven @0x6295c: puntero al primer record con id en la
 * tabla de su categoria (itera MAX slots, incluidos los vacios con id 0;
 * buscar id 0 devuelve el primer slot vacio), NULL si no esta. */
unsigned char *inven_search_item_from_inven(int id);

/* checkFullInven @0x65074: 2 = cabe, 3 = lleno (0/1 no se producen).
 * b5 = (s8)ITEM_DATA[id*9+5]:
 *   b5 == 0 (apilable): si cur != max -> 2 (hay slot libre); si cur == max,
 *     libre = 50*num_slots_con_id - total_count; libre < count -> 3.
 *   b5 != 0: cur + count > max -> 3, si no 2.
 * Categoria no manejada (no ocurre con la tabla actual): max=cur=arr=0. */
int inven_check_full(int id, int count);

/* Byte global @ELF 0x1101e1 (.bss): escrito por el hook del item 0x312
 * (setter @0x4edcc, llamado por putItemToInven con r0=1). */
extern unsigned char inven_hook_byte_1101e1;

/* putItemToInven @0x65178 (ELF, Thumb, verificado con capstone):
 * id<0 -> 1; checkFullInven != 2 -> devuelve su codigo (3); hook del item
 * 0x312 (*0x1101e1 = 1); b5 != 0: primer slot vacio (id s16 < 0) via
 * fn_627ae @0x627ae, setItem + count, cur++ -> 0; b5 == 0: bucle con
 * fn_65144 @0x65144 (slot apilable id==id con count<=0x31, si no vacio):
 * merge count en u16 con reparto 50/slot (0x32) o setItem en vacio,
 * hasta agotar count; al final *cur = cur y total = getItemTotalCount;
 * devuelve 0 si cupo todo, 1 si sobro (parcial: *cur NO se actualiza y
 * el sobrante se pierde; el asm original llama hooks @0x63634 (id,total)
 * y @0x28548 (id) — efectos de misiones/UI pendientes, no-op aqui).
 *
 * DESVIOS documentados (regiones fuera del array en el ELF):
 * 1. fn_65144: el fallback del asm busca vacios desde array[max]
 *    (0x6516c: r0 = array + max*0x6a, leeria .bss adyacente tras
 *    mainItemInven); el port devuelve -1 en ese caso.
 * 2. Bucle de put: si fn_65144 devuelve -1, el asm leería arr[-0x6a]
 *    (basura previa al array, 0x6522c); el port corta el bucle.
 * 3. Hooks @0x63634 y @0x28548: pendientes (no-op). */
int inven_put_item(int id, int count, int param_2);

/* Equipo y almacen (stash), region .bss contigua:
 *   equipInvenMaxSize      @ELF 0x11e870 (u8; init 8 en initGamePlaying
 *                          @0x53830)
 *   currentEquipInvenSize  @ELF 0x11e871 (u8; init 0 @0x53824)
 *   equipItemInven         @ELF 0x11e872 (0x350 = 8 records x 0x6a;
 *                          limitado por stashInvenMaxSize @0x11ebc2)
 *   stashInvenMaxSize      @ELF 0x11ebc2 (u8; init 0x10 @0x53808)
 *   currentStashInvenSize  @ELF 0x11ebc3 (u8; init 0 @0x53800)
 *   stashItemInven         @ELF 0x11ebc4 (0x1a80 = 64 records x 0x6a;
 *                          limite de cardInvenMaxSize @0x120644)
 *   itemMaxNum             @ELF 0x11c934 (s16; init 0x32 = 50 @0x53894)
 * Records con el mismo layout 0x6a que el inventario principal:
 *   +0 id (s16), +2 count (u16), +4 plus (s8), +6/+8/+0xa sockets (s16).
 * Slots de equipo (getitemWeaponStyle: weapon@0x9f*2=0x13e,
 * shield@0xd4*2=0x1a8): mano derecha = equipItemInven[3] (+0x13e),
 * mano izquierda = equipItemInven[4] (+0x1a8). */
extern unsigned char inven_equip_max_size;     /* 0x11e870 */
extern unsigned char inven_equip_cur_size;     /* 0x11e871 */
extern unsigned char inven_equip[8][INVEN_RECORD_STRIDE];    /* 0x11e872 */
extern unsigned char inven_stash_max_size;     /* 0x11ebc2 */
extern unsigned char inven_stash_cur_size;     /* 0x11ebc3 */
extern unsigned char inven_stash[64][INVEN_RECORD_STRIDE];   /* 0x11ebc4 */
extern short item_max_num;                     /* 0x11c934 */

/* checkEquipGroupTypeItem @0x5d0c0 (Ghidra 0x6d0c0; GOT base 0x79eb4,
 * equip ptr slot 0x795c0 -> 0x11e872, ITEM_DATA slot 0x792e0):
 * rh = (s16)equipItemInven[3].id; lh_u16 = (u16)equipItemInven[4].id;
 * if (rh >= 0 && (s8)ITEM_DATA[rh*9] == group) return 1;
 * lh = (s16)lh_u16; if (lh < 0) return 0;
 * return ((s8)ITEM_DATA[lh*9] == group) (subs/rsbs/adcs = igualdad). */
int inven_check_equip_group_type(int group);

/* checkRighthandEquipGroupTypeItem @0x5d114 (slots directos: 0x5d11e+
 * 0x1c4a2 = 0x795c0, 0x5d130+0x1c1b0 = 0x792e0):
 * rh = (s16)equipItemInven[3].id;
 * return rh >= 0 && (s8)ITEM_DATA[rh*9] == group. */
int inven_check_righthand_equip_group_type(int group);

/* checkLefthandEquipGroupTypeItem @0x5d144 (slots: 0x5d14e+0x1c472 =
 * 0x795c0, 0x5d160+0x1c180 = 0x792e0): igual con offset 0x1a8 ([4]). */
int inven_check_lefthand_equip_group_type(int group);

/* checkBlockSocketItem @0x642d0 (ITEM_DATA slot 0x642e2+0x14ffe = 0x792e0,
 * ITEM_OPTION_DATA slot 0x642fe+0x152f2 = 0x795f0):
 * it == NULL -> 0; id = (s16)it[0];
 * if (checkEquipItem((u8)ITEM_DATA[id*9]) == 0) return 0;   (bl 0x63b3c)
 * return (s8)it[+4] < (s16)ITEM_OPTION_DATA[id*0x1a + 0x18]. */
int inven_check_block_socket(const unsigned char *it);

/* checkEmptySocketItem @0x64320 (ITEM_DATA slot 0x6433c+0x14fa4 = 0x792e0):
 * it == NULL -> 0; id = (s16)it[0]; id < 0 -> 0;
 * checkEquipItem((u8)ITEM_DATA[id*9]) == 0 -> 0;
 * count = (s8)it[+4]; for i in 0..count-1:
 *   if ((s16)it[+6 + 2*i] < 0) return 1;   (sockets s16 en +6/+8/+0xa)
 * return 0. */
int inven_check_empty_socket(const unsigned char *it);

/* checkFullStashInven @0x65644 (Ghidra 0x75644; GOT base 0x79eb4):
 *   ITEM_DATA slot 0x792e0; cur = *(0x7988c) = 0x11ebc3;
 *   max = *(0x79828) = 0x11ebc2; per = *(0x795ac) = 0x11c934 (itemMaxNum);
 *   arr = *(0x7977c) = 0x11ebc4 (stashItemInven).
 * b5 = (s8)ITEM_DATA[id*9+5];
 * b5 == 0 (apilable):
 *   per_u16 = (u16)*per;                      (ldrh @0x65674)
 *   if (searchItemFromInven(id) != 0) {       (bl 0x6295c)
 *       getItemTotalCount(arr, (s8)*cur, id);  (bl 0x65018; r0 descartado
 *           en 0x6569c: adds r0, r7, #0 recarga count)
 *       per = (s16)*per;                       (ldrsh @0x65698)
 *   } else per = (s16)per_u16;
 *   q = count / per; rem = count % per;       (idivmod x2: 0x6e9b8/0x6ea94)
 *   needed = (u8)q; if ((u8)rem != 0) needed = (u8)(needed + 1);
 *   total = (s8)*cur + (s8)needed;
 *   return total > (s8)*max ? 3 : 2;
 * b5 != 0: a = (s8)*cur; b = (s8)*max;
 *   return 2 + (a >> 31) + ((u32)b >> 31) + ((u32)a >= (u32)b ? 1 : 0)
 *   (= 3 si a >= b, 2 si no, con a/b no negativos; forma bit-exacta).
 * per == 0 division por cero en el original; no se cubre en tests. */
int inven_check_full_stash(int id, int count);

/* Puntero al record seleccionado @ELF 0x10ea58 (u32 en el ELF; los
 * handlers de shop/menu y las dos move lo escriben con la base + idx). */
extern unsigned char *inven_sel_rec_ptr;      /* 0x10ea58 */

/* searchItemFromStash @0x65708 (Ghidra 0x75708): primer record de
 * stashItemInven con id (s16) == id en [0, (s8)stashInvenMaxSize);
 * NULL si no esta. */
unsigned char *inven_search_item_from_stash(int id);

/* removeStashItem @0x627d8 (Ghidra 0x727d8): desplaza los records
 * [idx+1, cur) una posicion abajo con memcpy de 0x6a y deja el ultimo
 * slot con id = -1 (solo el halfword); *cur -= 1 si cur > 0. */
void inven_remove_stash_item(int idx);

/* moveItemInvenToStash @0x65750 (Ghidra 0x75750): mueve el record
 * arr[idx] al stash; escribe *0x10ea58 = rec. id < 0 -> 1;
 * checkFullStashInven(id, count) != 2 -> 0.
 *   b5 == 0 (apilable): si no hay pila de id en stash: q = (s8)(count/per)
 *   slots nuevos con count = per (setItem + cur++ por slot; el primer
 *   hueco se busca UNA vez con fn_627ae), y si (s16)rem > 0 un slot
 *   parcial con count = rem (fn_627ae de nuevo; -1 -> 0 tras haber
 *   escrito los slots llenos). Si hay pila: bucle count veces con
 *   fn_65144 (pila con count <= 0x31 -> count++; vacio -> setItem +
 *   cur++); devuelve 1.
 *   b5 != 0: fn_627ae; -1 -> 0; setItem + memcpy completo del record
 *   (0x6a, machaca el setItem) + cur++; devuelve 1.
 * DESVIOS 1:1 documentados en inventory.c (escrituras OOB del asm
 * omitidas). */
int inven_move_item_to_stash(const unsigned char *arr, int idx);

/* moveItemStashToInven @0x6537c (Ghidra 0x7537c): mueve stash[idx] al
 * inventario de su categoria; escribe *0x10ea58 = rec. idx < 0 o
 * id < 0 -> 0; checkFullInven(id, count) != 2 -> 0.
 *   b5 == 0: putItemToInven(id, count, 0); devuelve (ret == 0).
 *   b5 != 0: fn_627ae en el array destino; -1 -> 0; setItem + memcpy
 *   completo (0x6a) + cur++ con wrap u8; devuelve 1.
 * El record de stash no se toca (el llamador hace removeStashItem). */
int inven_move_item_from_stash(int idx);

/* getRandom @0x7baf4 (port real: rng_get en rng.c, tabla u32[16]
 * @0xb777c + indice @0x1e9cfc). El asm lo llama directo; el port pasa por
 * puntero inyectable para tests golden (convencion boss.h rng / enemyai.h
 * rand_less: el original es time-seeded y no determinista). */
extern int (*inven_rng)(int n);

/* getSetItemTypeId @0x639f0 (Ghidra 0x739f0; ITEM_DATA via slot
 * 0x639fc+0x158e4 = 0x792e0 -> 0xeeaf0; tabla de rangos via slot
 * 0x63a12+0x15d86 = 0x79798 -> 0xe7a3e = SET_ITEM_DATA, 29 entradas de
 * 2 s16 base/len, ids de sets 571..644 y 805..868):
 *   if ((s8)ITEM_DATA[id*9+1] != 3) return -1;
 *   for i in 0..28 (contador u8 r3): base = (s16)T[i*4],
 *     len = (s16)T[i*4+2]; si base <= id < base+len -> return (s8)i;
 *   sin rango -> return 0 (movs r3,#0 @0x63a32).
 * DESVIO id<0: el asm lee ITEM_DATA[id*9+1] con indice negativo (bytes
 * previos a la tabla en .rodata); verificado que dan != 3 para todo
 * id negativo razonable (los bytes son 0), el port devuelve -1 directo;
 * solo id = -364/-452 leerian basura == 3 en el asm (ids imposibles:
 * los ids de item son 0..867 o -1 vacio). */
int inven_get_set_item_type_id(int id);

/* equipSetItemTypeCount @0x65d30 (Ghidra 0x75d30; equipItemInven via
 * slot 0x65d3c+0x13884 = 0x795c0 -> 0x11e872): cuenta (u8) cuantos de los
 * 8 records de equipItemInven cumplen (s8)rec[0x12] == 3 y
 * getSetItemTypeId((s16)rec[0]) == set_type (bl 0x639f0 @0x65d52). Despues
 * (0x65d68): si (s16)equip[4].id (ldrsh +0x1a8) == (s16)equip[3].id
 * (ldrsh +0x13e) y getSetItemTypeId(lh) == set_type (dos llamadas
 * duplicadas @0x65d78/@0x65d82, reproducidas) y (s8)equip[3][0x12] == 3
 * (ldrsb +0x150 = 0x13e+0x12) -> count-- (wrap u8). Devuelve (s8)count. */
int inven_equip_set_item_type_count(int set_type);

/* equiplimitvalue @0x66afc (Ghidra 0x76afc; ITEM_OPTION_DATA via slot
 * 0x66b12+0x12ade = 0x795f0 -> 0xe7bc2, ITEM_DATA via slot
 * 0x66b22+0x127be = 0x792e0 -> 0xeeaf0): limite de upgrade del item id a
 * nivel lvl.
 *   lvl < 0 -> 0;
 *   lvl <= 0x63 -> (s16)(u16)ITEM_OPTION_DATA[id*0x1a + 2] (ldrh);
 *   si no: q = ((lvl-1)*4)/3 (__aeabi_idivmod 0x6e9b8; (lvl-1)<<2 >= 400
 *   positivo, cociente C == cociente idivmod) y
 *     (s8)ITEM_DATA[id*9] != 9 -> q + 0xa;
 *     == 9 -> ((q + 0xa)/3) + 1 (segundo idivmod @0x66b40).
 *   Devuelve (s16) (lsls/asrs #0x10 @0x66b4a). */
int inven_equip_limit_value(int id, int lvl);

/* getEquipGroupItemId @0x64cec (Ghidra 0x74cec; ITEM_DATA via slot
 * 0x64cf8+0x145e8 = 0x792e0 -> 0xeeaf0): sortea el id de un item del grupo.
 * Bucle 1 (0x64d02): count (u16) de items con checkEquipItem((u8)rec[0])
 * (bl 0x63b3c, zero-extend dentro del callee), (s8)rec[1] == group y
 * (s8)rec[2] == param2. count == 0 -> -1 (0x64d88).
 * n = getRandom((s16)count) (bl 0x6baf4 @0x64d36); objetivo = n+1
 * (str [sp] @0x64d3e).
 * Bucle 2 (0x64d42, indice u16 r5 hasta 0xd9<<2 = 868): checkEquipItem;
 * si group >= 0 exige (s8)rec[1] == group (0x64d4e: blt salta el chequeo
 * con group < 0); si pasa, (s8)rec[2] == param2 -> count2++ (u16) y se
 * chequea (s16)count2 == objetivo -> return (s16)indice actual.
 * Bucle agotado -> -1. */
int inven_get_equip_group_item_id(int group, int param2);

/* getEquipItemPosFromInvenItem @0x639c4 (Ghidra 0x739c4; ITEM_DATA via
 * slot 0x639d0+0x15910 = 0x792e0 -> 0xeeaf0): posicion de equipo del item
 * de un record. id = (s16)it[0] (ldrsh); type = (u8)ITEM_DATA[id*9]
 * (ldrb); type > 0x10 -> -1 (movs r0,#0xff); si no
 * EQUIP_POS_TAB[type] (tabla 17 B @0x77a0e, GOT 0x639dc+0x14008+0x26;
 * {3,3,3,3,3,3,3,3,3,4,6,1,7,5,0,2,2}). Devuelve (s8).
 * DESVIO id<0: el asm lee ITEM_DATA[id*9] con indice negativo; los bytes
 * @0xeead0..0xeeaf0 estan en gamedata.h como ITEM_DATA_PRE (cola del
 * string "KEY_STR_104" + ceros) y el port los usa para id in [-3,-1]
 * (id=-1/-2 -> type 0 -> pos 3, id=-3 -> type 0x59 -> -1, identico al
 * asm); id <= -4 leeria fuera de ITEM_DATA_PRE (ids imposibles) -> -1. */
int inven_get_equip_item_pos_from_inven_item(const unsigned char *it);

/* getEquipItemWithEnemyLevel @0x64a34 (Ghidra 0x74a34; ITEM_DATA via slot
 * 0x64b84+0x1475c = 0x792e0 -> 0xeeaf0, ITEM_OPTION_DATA via slot
 * 0x64b82+0x14a6e = 0x795f0 -> 0xe7bc2; +6 al opt en sp+0x1c/0x20):
 * sortea un item equipable cercano al nivel del enemigo.
 * Fase 1 (0x64a3a..0x64ae8) con q = level/10 (idivmod):
 *   q == 0 -> lo = (u16)(level-2), hi = (u16)(level+3);
 *   q == 1 -> lo = (u16)(level-2), hi = (u16)(level+4);
 *   resto  -> lo = (u16)((u16)(level-1) + level/-40) (idivmod, trunc),
 *             hi = (u16)(level+1+level/8 (asr #3));
 *   si (u16)(level-100) <= 9 -> hi = (u16)(level+1+level/8), lo = level;
 *   si no: (s16)lo > 99 -> lo -= 100; (s16)hi > 99 -> hi -= 100;
 *   lo < 0 (s16) -> lo = 0 (mvns/asrs mask);
 *   (s16)lo > (s16)hi -> r7 = 1, upper = 100; si no r7 = lo, upper = hi.
 * param == 3 (0x64af2..0x64b4c): lo = (u16)(level-0x16),
 *   upper = (u16)(level+0xd); (s16)lo <= 0 -> r6 = upper, r7 = 1,
 *   lo = 1; (s16)upper <= 100 -> r7 = (u16)(level-0x7a),
 *   r6 = (u16)(level-0x57); si no bits = signbit((s16)lo) +
 *   ((u32)(s16)lo <= 100 cmp carry) y (u8)bits == 0 -> r7 =
 *   (u16)(level-0x7a), r6 = (u16)(level-0x57), si no r6 =
 *   (u16)(level-0x57), r7 = 1, upper = 100.
 * group = ((u8)(param-1) <= 1) ? 0 : param (0x64b54).
 * flag = (u8)(getRandom(100) <= 39) (0x64b64, adcs; signbit + carry).
 * Bucle 1 (0x64b96, 868 items): match si checkEquipItem((u8)rec[0])
 * (bl 0x63b3c), (s8)rec[1] == (s8)group, (s8)rec[2] != -1 (adds #1 beq),
 * getWeaponItemType((s16)idx) == (s8)flag (bl 0x63894 @0x64bc2) y
 * (s16)ITEM_OPTION_DATA[idx*0x1a] en [(s16)lo, (s16)upper] o en
 * [(s16)r7, (s16)r6] -> matches++ (u16).
 * matches == 0 -> -1 (0x64cd0). n = getRandom((s16)matches) @0x64c2e;
 * objetivo = n+1. Bucle 2 (0x64c3c, mismas condiciones): count2++
 * (u16) y (s16)count2 == objetivo -> return (s16)idx; agotado -> -1.
 * (En 0x64c8c/0x64c94 el fallo del 2o rango salta al chequeo de objetivo
 * sin incrementar: count2 no cambia y objetivo >= 1, equivalente a
 * saltar el item.) */
int inven_get_equip_item_with_enemy_level(int level, int param);

/* Cooltime de uso de items (region .bss contigua):
 *   cooltimeCounter @ELF 0x110198 (s32; GOT slot 0x79af8;
 *   str/ldr 32 bit en set/get @0x4f20a/@0x4f21a)
 *   cooltime array  @ELF 0x10ff9e (10 records x 0xa; GOT slot 0x795c4;
 *   fin = base + 0x50 en check/same @0x4f234/@0x4f2a6)
 * Record 0xa: +0 cat (s8; 3 = slot invalido, se salta), +2 itemId (s16),
 * +6 cooltime (s16), +8 max (s16; se escribe junto a +6). */
extern int inven_cooltime_counter;              /* 0x110198 */
extern unsigned char inven_cooltime[10][0xa];   /* 0x10ff9e */

/* setInvenCooltimeCounter @0x4f204: *0x110198 = v (str 32 bit). */
void inven_set_cooltime_counter(int v);

/* getInvenCooltimeCounter @0x4f214: return *0x110198 (ldr 32 bit). */
int inven_get_cooltime_counter(void);

/* checkInvenItemUse @0x4f224 (Ghidra 0x5f224; ITEM_DATA via GOT base
 * 0x79eb4 - 0xbd4 = 0x792e0): 1 = usable, 0 = en cooltime.
 * Recorre los 10 records de 0x10ff9e: salta cat == 3 (ldrsb @0x4f238) y
 * los que no igualen el type del item ((s8)ITEM_DATA[id*9] vs
 * (s8)ITEM_DATA[(s16)rec[2]*9], ldrsb @0x4f250/52); si (s16)rec[6] > 0
 * (ldrsh @0x4f246) -> return 0. Agotado: si (s8)ITEM_DATA[id*9] != 0x1a
 * -> 1 (@0x4f272); si no 1 solo si cooltimeCounter <= 0
 * ((c | (c-1)) >> 31 logico @0x4f27a..e).
 * DESVIO id<0 / rec[2]<0: el asm indexa ITEM_DATA[id*9] negativo; el
 * port usa el helper inven_item_type_byte (ver inventory.c): id in
 * [-3,-1] via ITEM_DATA_PRE (bit-exacto), id <= -4 -> 0xff (ids
 * imposibles: nunca iguala un type ni 0x1a). */
int inven_check_item_use(int id);

/* setInvenSameGroupTypeCooltime @0x4f294 (Ghidra 0x5f294): marca
 * cooltime 0x3c en TODOS los records de 0x10ff9e con cat != 3, type del
 * item igual ((s8)ITEM_DATA[id*9] vs (s8)ITEM_DATA[(s16)rec[2]*9]) y
 * (s16)rec[6] <= 0: rec[6] = rec[8] = 0x3c (strh @0x4f2d8/da); found ->
 * return. Sin match: si (s8)ITEM_DATA[id*9] != 0x1a -> return
 * (@0x4f2f6); si cooltimeCounter != 0 -> return (@0x4f2fe); si no
 * setInvenCooltimeCounter(0x3c) (@0x4f302). */
void inven_set_same_group_type_cooltime(int id);

/* searchEmptyIdx @0x627ae (Ghidra 0x727ae): primer slot con id (s16) < 0
 * en [0, max); -1 si no hay. */
int inven_find_empty(unsigned char *arr, int max);

/* stripItemInven @0x5f874 (Ghidra 0x6f874): desequipa el slot idx de
 * equipItemInven (8x0x6a @0x11e872) y lo pasa al inventario main
 * (112x0x6a @0x123b4a; max u8 @0x123b48, cur u8 @0x123b49, slots GOT
 * 0x795c0/0x792e8/0x792f8/0x792e4).
 * Retorno del asm (r3): 1 si idx < 0 (@0x5f898), id (s16) rec[0] < 0
 * (@0x5f8ae/b0) o (s8)cur >= (s8)max (@0x5f8c6/c8); 0 si movio el record
 * y getCharSetType() < 0 (@0x5f950/58); 1 tras el camino charset
 * (@0x5f992).
 * Cuerpo 1: searchEmptyIdx(main, (s8)max) se llama SIEMPRE (@0x5f892,
 * antes de los checks). setItem(dst, id, (s8)src[0x12]) @0x5f8de y
 * memcpy(dst, src, 0x6a) @0x5f8e8 (el memcpy machaca el setItem:
 * reproducido 1:1); dst = encontrado*0x6a + main.
 * DESVIO: si searchEmptyIdx devuelve -1 el asm copia a main[-1]
 * (escritura OOB en 0x123ae0, mismo patron que el DESVIO 2 de
 * moveItemInvenToStash); el port omite esa escritura y sigue.
 * Luego cur++ con wrap u8 (@0x5f8f0..f4).
 * Switch via __gnu_thumb1_case_uqi @0x6e990 con tabla uqi @0x5f8fe =
 * {7,0x23,0x20,0x03,0x23,0x0b} sobre idx-1 (bhi @0x5f8f8 para idx-1 > 5):
 * idx 1 -> freeMyHelmet @0x5f90e (0x58f28); idx 3 -> freeMySword @0x5f940
 * (0x59030); idx 4 -> freeMyShield @0x5f906 (0x59084); idx 6 ->
 * changeArmor/changeRighthand/changeLefthand/changeBoots/changeEtclayer
 * con arg 0 (@0x5f918..38); idx 2/5 -> sin efecto.
 * Tras el switch: (u16)equip[idx].id = -1 (strh @0x5f94e);
 * cs = getCharSetType() @0x5f950; cs < 0 -> 0. Si no, con tab =
 * 0x11c4f2 + cs*8 (GOT 0x79974): changeHead((s8)tab[2]) @0x5f968,
 * changeBody((s16)tab[4]) @0x5f970, changeSetAnim((s16)tab[0]) @0x5f97c,
 * curWeaponType byte @0x7d040 (GOT 0x799a4) = (u8)getCurrentWeaponType()
 * @0x5f982/a, resetMyStat @0x5f98e (0x5d174), return 1.
 * Las callbacks de unidad van inyectadas (convencion LevelupEnv);
 * getCharSetType @0x6b19c y getCurrentWeaponType @0x6b338 no estan
 * portadas (lados unit/render). */
typedef struct {
    void (*free_my_helmet)(void *u);
    void (*free_my_sword)(void *u);
    void (*free_my_shield)(void *u);
    void (*change_armor)(void *u, int v);
    void (*change_righthand)(void *u, int v);
    void (*change_lefthand)(void *u, int v);
    void (*change_boots)(void *u, int v);
    void (*change_etc_layer)(void *u, int v);
    void (*change_head)(void *u, int v);
    void (*change_body)(void *u, int v);
    void (*change_set_anim)(void *u, int v);
    void (*reset_my_stat)(void *u);
    int (*get_char_set_type)(void);
    int (*get_current_weapon_type)(void);
} InvenStripEnv;

extern unsigned char inven_char_set_data[0x100];    /* 0x11c4f2 */
extern unsigned char inven_cur_weapon_type;         /* 0x7d040 */

int inven_strip_item(void *unit, int idx, const InvenStripEnv *env);

/* getMainInvenItemIndex @0x28334 (Ghidra 0x38334): devuelve (s16) del
 * puntero @0x10eafc (GOT slot 0x7960c) = indice del item seleccionado del
 * inventario main (lo fijan los handlers de menu). Doble deref 1:1: si el
 * puntero no esta inicializado el asm tambien fallaria. */
extern short *inven_main_sel_ptr;   /* 0x10eafc */
int inven_get_main_item_index(void);

/* addGem @0x49cd0 (Ghidra 0x59cd0): contador de gems (s32) @0x110ae8
 * (GOT slot 0x79400): sum += v; si sum > 1000 (cmp signed @0x49ce0 con
 * 0x3e8) -> 1000. Logica local pura; los callers de compra (cash shop)
 * estan OMITIDOS (regla 19). */
extern int inven_gem_count;         /* 0x110ae8 */
void inven_add_gem(int v);

/* checkWearItem @0x2b888 (Ghidra 0x3b888): 1 = se puede equipar, 0 =
 * bloqueado (y entonces llama a setPopupInfo con el mensaje del bloqueo).
 * rec = record del item (solo lee +0 id s16 y +0x10 reqLvl s16);
 * param_2 = slot de equipo pedido (solo se compara con 4 en la rama
 * weapon-type 0).
 * Globals (todas runtime, .bss):
 *   inven_hero_class @0x11c5a1 (u8; GOT 0x794a4): 0/1/2 = clase.
 *   inven_wear_flags @0x11c37f: +0x42 y +0x44 (s8) (GOT 0x795ec).
 *   inven_hero_unit: el asm lo toma via doble puntero (GOT 0x79318 ->
 *   0x11181c -> unit); nivel = (s16)unit[0x90].
 *   inven_job_allow @0x11c4e1 (u8[], indexado por (s8)type; GOT 0x795a4;
 *   tamano sin determinar, el asm no comprueba limites).
 *   inven_wear_min_lvl[4] = *(u16*)0x11c59e/0x11c598/0x11c592/0x11c58c
 *   (grupos 0x19..0x1c; el asm llega via 4 slots de punteros
 *   0x795f4..0x79600).
 * Flujo 1:1 (msg = ids de los punteros de string .rodata del asm):
 *   id < 0 -> 0 (@0x2b89a). wt = getWeaponItemType(id) @0x2b8a2;
 *   type = (u8)ITEM_DATA[id*9] @0x2b8bc.
 *   wt == 0: cls == 2 -> (u8)(type-7) > 1 bloquea (msg 1 @0x75d24);
 *     cls != 2 y (u8)(type-7) <= 1 bloquea (msg 1); param_2 != 4 ->
 *     common; cls == 0: (s8)flag[0x42] > 0 y equip[3].id >= 0 y
 *     (u8)(type-4) <= 2 -> bloquea (msg 1); cls == 1: (s8)flag[0x44] > 0
 *     y equip[3].id >= 0 y type <= 3 -> bloquea (msg 1).
 *   common @0x2b958: req = (s16)rec[0x10]; req > 0 y
 *     (s16)unit[0x90] < req -> bloquea (msg 2 @0x75d31).
 *   (s8)joballow[(s8)type] == 0 -> 1 (@0x2b98e).
 *   group = (s16)ITEM_OPTION_DATA[id*0x1a] @0x2b99a; si
 *   (u16)(group-0x19) <= 3 -> min = inven_wear_min_lvl[...], si no min = 0.
 *   limit = equiplimitvalue(id, r1) con r1 HEREDADO del asm: param_2 si
 *   wt != 0, cls si wt == 0 (@0x2b9be; Ghidra lo omite). (s16)min >=
 *   limit -> 1 (@0x2b9ca).
 *   QUIRK: group == -1 -> 1 (adds #1 beq @0x2b9d2/d6 con r5 = 1 de
 *   0x2b9c6; Ghidra lo pierde).
 *   (u16)(group-0x19) <= 3 -> bloquea (msg 3..6 @0x75d3e/4b/58/65);
 *   si no 0. setPopupInfo siempre (0, -1, msg, 0xf03300, -1, 1) — via
 *   env (UI, no portada). */
typedef struct {
    void (*set_popup_info)(int a, int b, int msg, int color, int e, int f);
} InvenWearCheckEnv;

extern unsigned char inven_hero_class;              /* 0x11c5a1 */
extern unsigned char inven_wear_flags[0x45];        /* 0x11c37f */
extern unsigned char *inven_hero_unit;              /* *(0x11181c) */
extern unsigned char inven_job_allow[0x20];         /* 0x11c4e1 */
extern unsigned short inven_wear_min_lvl[4];        /* 0x11c59e.. */

int inven_check_wear_item(const unsigned char *rec, int param_2,
                          const InvenWearCheckEnv *env);

/* ===== SS9 - u9: sortInventory @ELF 0x629d8 (Ghidra 0x729d8) =====
 *
 * void sortInventory(int mode)
 *
 * Ordena el array de indices de orden (short[]) de uno de los 5
 * inventarios, ascendente por el campo id (s16 en offset 0) del record
 * apuntado por cada indice. Switch de entrada: cmp r0,#5; bls @0x629e0
 * + bl __gnu_thumb1_case_uhi @0x6e9a4 (tabla uhi en lr = 0x629ea,
 * entradas {50,39,28,17,440,6} -> targets 0x62a4e(main), 0x62a38(stuff),
 * 0x62a22(card), 0x62a0c(stash), 0x62d5a(ret), 0x629f6(aux3);
 * Ghidra descarto el bloque de la tabla). Cada modo carga un triple
 * (count u8, arr short*, records u8*) via 2-3 slots GOT (base 0x79eb4):
 *   mode 0 main : count 0x123b49 (GOT 0x792e4), arr 0x11cb62
 *                 (GOT 0x79d6c), records 0x123b4a (GOT 0x792e8);
 *                 inner i desde 1, outer mientras (s16)r2 > 0.
 *   mode 1 stuff: count 0x122e07 (GOT 0x794ac), arr 0x11cb22
 *                 (GOT 0x79d68), records 0x122e08 (GOT 0x7961c);
 *                 inner i desde 2, outer mientras (s16)r2 > 1.
 *   mode 2 card : count 0x120645 (GOT 0x794b0), arr 0x11ca62
 *                 (GOT 0x79d64), records 0x120646 (GOT 0x79314);
 *                 inner 2, outer > 1.
 *   mode 3 stash: count 0x11ebc3 (GOT 0x7988c), arr 0x11c9e2
 *                 (GOT 0x79d60), records 0x11ebc4 (GOT 0x7977c);
 *                 inner 2, outer > 1.
 *   mode 5 aux3 : count 0x11e731 (GOT 0x79b80), arr 0x11c9dc
 *                 (GOT 0x79d5c), records 0x11e732 (GOT 0x79b88);
 *                 inner 2, outer > 1.
 *   mode 4 y >5: retorno sin efecto (0x62d5a).
 *
 * Fases 1:1 (todas las comparaciones firmadas, contadores u16):
 *   1) init: for (i = 0; (short)i < count; i++) arr[i] = (short)i
 *      (strh/lsls-asrs cmp blt @0x62a64..0x62a74 y equivalentes).
 *   2) outer = (u16)(count - 1) (subs @0x62a76); mientras
 *      (s16)outer > bound:
 *        for (i = start; (short)i != (s16)outer; i++) {
 *          a = arr[i]; b = arr[i+1];
 *          ka = (s16)records[a*0x6a + 0]; kb = (s16)records[b*0x6a + 0]
 *          (ldrsh @0x62aaa/0x62aae); si ka > kb (cmp/ble @0x62ab2)
 *          swap arr[i] <-> arr[i+1] (strh @0x62ac2/4).
 *        }
 *        outer = (u16)(outer - 1) (subs @0x62ae0).
 *
 * QUIRK: en main la posicion 0 del arr queda fija (0) y solo se ordena
 * 1..count-1; en stuff/card/stash/aux3 las posiciones 0 y 1 quedan
 * fijas y se ordena 2..count-1 (arr[0]=0 y arr[1]=1 siempre).
 *
 * QUIRK: el arr de card @0x11ca62 solo tiene 96 s16 hasta el arr de
 * stuff @0x11cb22 (gap 0xc0) aunque cardInvenMaxSize = 104: con
 * card_cur > 96 el asm original invadiria las 8 primeras entradas del
 * arr de stuff. El port declara 96 (misma geometria); los golden no
 * prueban card cur > 96.
 *
 * Globals nuevas: 5 arrays de orden + el inventario aux3 de 3 records
 * (0x11e731 count u8 init 0 @0x53824 via GOT 0x79b80; 0x11e732 records
 * 3x0x6a; 0x11e732 + 3*0x6a = 0x11e870 = equipMaxSize, geometria
 * exacta). El escritor de aux3_cur_size no se localizo en el ELF
 * (solo sortInventory modo 5 lo lee; init a 0 en initGamePlaying).
 *
 * NOTA: el asm carga count via DOBLE puntero (slot -> ptr al byte);
 * el port usa los globals directos (convencion ya documentada).
 * getSortIndex @0x730d4 (accesor de lectura del arr ordenado) NO esta
 * portado en esta unidad.
 */
extern short inven_sort_main[INVEN_MAIN_SLOTS];    /* 0x11cb62 */
extern short inven_sort_stuff[INVEN_STUFF_SLOTS];  /* 0x11cb22 */
extern short inven_sort_card[96];                  /* 0x11ca62 */
extern short inven_sort_stash[64];                 /* 0x11c9e2 */
extern short inven_sort_aux3[3];                   /* 0x11c9dc */
extern unsigned char inven_aux3_cur_size;          /* 0x11e731 */
extern unsigned char inven_aux3[3][INVEN_RECORD_STRIDE]; /* 0x11e732 */

void inven_sort_inventory(int mode);

#endif

/* ===== SS10 - u10: gatherOverlapItem @ELF 0x65964 (Ghidra 0x75964) +
 * sortItemInven @ELF 0x65a40 (Ghidra 0x75a40) +
 * sortAllItemInven @ELF 0x65b78 (Ghidra 0x75b78) =====
 *
 * void gatherOverlapItem(unsigned char *recs, int count)
 *   (Ghidra declara short* y undefined8 de retorno; el par r0:r1 de
 *   vuelta no lo usa ningun caller -> port como void.)
 *   Si count > 0: entries = malloc(count*6) + memset -1; recorre los
 *   records (stride 0x6a, contador u16 mientras (u16)i != count,
 *   @0x659c6): si (s8)ITEM_DATA[id*9 + 5] == 0 (stackable, ldrb+sext
 *   @0x659a0; ITEM_DATA via GOT 0x792e0) -> guarda entry {s16 idx, s16
 *   id, s16 count} (strh @0x659b2/ba/c0). Si n > 0: recorre las entries
 *   EN ORDEN INVERSO (puntero -6 desde la ultima, fin en -6n,
 *   @0x659f0..0x65a0a) llamando removeItemFromInvenUseIdx(entry.id,
 *   entry.count, (s8)entry.idx -- ldrb+sext @0x659fa) y luego en orden
 *   directo putItemToInven(entry.id, entry.count, 0) (@0x65a14..a24).
 *   Siempre MC_knlFree(entries) al salir (tambien con n == 0,
 *   @0x65a32; con count <= 0 retorna sin alloc).
 *   NOTA: para id < 0 el byte sale de ITEM_DATA_PRE[32 + id*9 + 5]
 *   (id -1..-4 cae dentro de la tabla PRE de 32 bytes, bit-exacto);
 *   id <= -5 apuntaria bajo la tabla -> sentinel 0xff (convention
 *   inven_item_type_byte). Ids vacios (-1) leen PRE[28] = 0 -> se
 *   recogeria tambien un slot vacio: comportamiento real del asm.
 *
 * void sortItemInven(unsigned char *recs, int count_caller, int maxn,
 *                    int kind)
 *   memset(tmp,0,0x6a) @0x65a5e; si kind != 3 ->
 *   gatherOverlapItem(recs, count_caller) @0x65a6c; count = (s8)*ptr
 *   del inventario segun kind via switch case_uqi @0x6e990 (tabla uqi
 *   @0x65a7c = {02,04,06,08} -> 0x65a80 main 0x123b49, 0x65a84 stuff
 *   0x122e07, 0x65a88 card 0x120645, 0x65a8c stash 0x11ebc3; Ghidra
 *   decarto la tabla); kind > 3 (unsigned) -> count = 0 (@0x65a94).
 *   idx = malloc(maxn*2) @0x65a96; idx[i] = i para i < count (strh,
 *   cmp blt firmado @0x65aaa); seleccion/burbuja ascendente por id s16
 *   (ldrsh @0x65ad6/da, cmp ble @0x65ade): for i in 0..count-1,
 *   sVar4 = i+1, for j = sVar4..count-1: si id[rec_i] > id[rec_j] ->
 *   swap de records (3x memcpy 0x6a via tmp en pila @0x65ae6..fa) y
 *   swap idx[j] <-> idx[i] (@0x65afe..1c). MC_knlFree(idx) @0x65b48.
 *   (El stack-protector del asm se omite: artefacto del compilador.)
 *
 * void sortAllItemInven(int with_stash)
 *   if (with_stash != 0) sortItemInven(stashRecs, (s8)stashCur, 0x40, 3)
 *   (@0x65b82..92, GOT 0x7977c/0x7988c); luego siempre main
 *   (0x70, 0; GOT 0x792e8/0x792e4), stuff (0x20, 1; GOT 0x7961c/
 *   0x794ac), card (0x60, 2; GOT 0x79314/0x794b0) @0x65b96..ce.
 *   Los counts aqui se leen de los globals (doble puntero en el asm).
 *
 * Env (callbacks no portados en esta unidad):
 *   remove_item_from_inven_use_idx = removeItemFromInvenUseIdx
 *   @ELF 0x62f88 (Ghidra 0x72f88, 51 lineas; depende de getItemInvenType
 *   + removeCopyItem @0x72d60 que llama sortInventory(0) + resetSlotSumItemId;
 *   se portara en su propia unidad).
 *   put_item_to_inven = putItemToInven @ELF 0x65178 (Ghidra 0x75178),
 *   ya portado como inven_put_item.
 * MC_knlFree @ELF 0x7bfc4 (Ghidra 0x8bfc4): free(p) si p != 0; portado
 * como inven_mc_knl_free.
 */
typedef struct {
    void (*remove_item_from_inven_use_idx)(int id, int n, int idx);
    void (*put_item_to_inven)(int id, int n, int flag);
} InvenGatherEnv;

void inven_mc_knl_free(void *p);
void inven_gather_overlap_item(unsigned char *recs, int count,
                               const InvenGatherEnv *env);
void inven_sort_item_inven(unsigned char *recs, int count_caller, int maxn,
                           int kind, const InvenGatherEnv *env);
void inven_sort_all_item_inven(int with_stash, const InvenGatherEnv *env);

/* ------------------------------------------------------------------ */
/* SS11 (u11): removeItemFromInvenUseIdx @0x62f88 + removeCopyItem
 * @0x62d60 + resetSlotSumItemId @0x28548 + resetSlotSum @0x284cc +
 * setAutoLootState @0x4edcc (ELF; forma Ghidra +0x10000).
 *
 * int removeItemFromInvenUseIdx(int id, int n, int idx)
 *   if (idx < 0 || id < 0) return 0 (@0x62f8e..94: subs/blt +
 *   lsrs r4,r0,#31/bne). cat = getItemInvenType(id) (bl 0x62930 con
 *   r0 = id @0x62f96; el pdc perdio el argumento). cat 0/1/2 ->
 *   records via GOT (cat0 0x792e8, cat1 0x7961c, cat2 0x79314);
 *   otro -> return 0. rec = base + idx*0x6a; id_at = (s16)rec[0]
 *   (ldrsh @0x62fc0); if (id_at != id) return 0.
 *   Si (s8)ITEM_DATA[id*9+5] == 0 (stackable, ldrsb @0x62fd6; GOT
 *   0x792e0): c = (u16)((u16)rec[2] - n); strh @0x62fe6; si
 *   (s16)c > 0 -> salta la eliminacion (bgt 0x62ffa) pero SI pasa
 *   por resetSlotSumItemId; si c <= 0 -> rec[2] = 0 (strh r1, r1 = 0
 *   del compare @0x62ff0) y cae en removeCopyItem(id, idx).
 *   No stackable -> removeCopyItem(id, idx) directo (@0x62ff2).
 *   Siempre resetSlotSumItemId(id_at) (@0x62ffc, r7). Return 1
 *   (@0x63000). El pdc declara undefined8 (CONCAT44(param_1, uVar4)):
 *   r1 = id de basura de retorno; los callers usan solo r0 -> port
 *   como int.
 *
 * void removeCopyItem(int id, int idx)
 *   cat = getItemInvenType(id) (r0 = id @0x62d68). count = (s8)*ptr
 *   (cat0 0x792e4, cat1 0x794ac, cat2 0x794b0); recs = *(GOT)
 *   (0x792e8/0x7961c/0x79314); cat fuera de 0/1/2 -> return.
 *   QUIRK: if (id == 0x312) setAutoLootState(0) (@0x62da6..ae;
 *   0x312 = 786).
 *   Barrido tabla cooltime (GOT 0x795c4 -> 0x10ff9e, 8 records de
 *   0xa, @0x62db6..e56): si (s8)rec[0] == cat && (s16)rec[2] >= 0
 *   && (s16)rec[2] == idx -> rec[2] = -1 (strh 0xffff). BUG-
 *   COMPATIBLE: compara el campo itemId de cooltime contra el INDICE
 *   de slot eliminado (no contra id); el binario gana.
 *   Shift loop (@0x62e0c..f10): para j = idx+1 .. count-1 (cabecera
 *   @0x62f08: while ((s16)(j-1) < (s16)(count-1))): barrido cooltime
 *   (mismo filtro cat) si rec[2] == j -> rec[2] = (s16)(counter +
 *   idx) = j-1 (adds r1,r7,r6 con r7 = counter u16, ip); counter++
 *   (u16 @0x62f00); memcpy(rec_dst, rec_dst+0x6a, 0x6a) @0x1ad04;
 *   dst += 0x6a. El memcpy ocurre SIEMPRE por iteracion.
 *   Si count > 0: *(u16*)(recs + (count-1)*0x6a) = 0xffff (solo 2
 *   bytes en offset 0, @0x62f12..22). *count_ptr = (u8)(count-1)
 *   (@0x62f24..44; saltado si cat no 0/1/2, LAB_0x62f46).
 *   if (cat == 0 && (s8)**(GOT 0x7934c -> byte 0x10673c) != 0)
 *   sortInventory(0) (@0x62f46..56; bl 0x629d8). El byte 0x10673c
 *   NO es shadow_type (0x106730, hallazgos 20.7); lector tambien
 *   removeItemFromInven @0x630d4; escritor no localizado aqui.
 *
 * void resetSlotSumItemId(int id)
 *   Tabla cooltime (GOT 0x795c4). Loop slot = 0..7 (r2 u8,
 *   @0x28548..78): si (s8)rec[0] != 3 && (s16)rec[2] == id ->
 *   resetSlotSum((s8)slot) y return. Primer match gana; sin match
 *   no hace nada.
 *
 * void resetSlotSum(int slot)
 *   rec = cooltime + slot*0xa. cat = (s8)rec[0]; itemId = (s16)
 *   rec[2] (ldrh + sext @0x284de). Si cat == 3 || itemId < 0 ->
 *   rec[4] = 0 (strh @0x284ec; CAMPO +4 de 2 bytes, subfield sum
 *   del record de cooltime). Si no: cat2 = getItemInvenType(itemId)
 *   (r0 = itemId @0x284f2); cat2 0/1/2 -> rec[4] = (u16)
 *   getItemTotalCount(records_cat2, (s8)*count_ptr_cat2, itemId)
 *   (bl 0x65018 @0x28520; records 0x792e8/0x7961c/0x79314, counts
 *   0x792e4/0x794ac/0x794b0); cat2 otro -> return sin escribir.
 *   getItemTotalCount @0x65018 ya portado (inven_get_item_total_count).
 *
 * void setAutoLootState(int v)
 *   *(u8*)*(u32*)GOT 0x79af4 = (u8)v (@0x4edcc..d4; ptr -> byte
 *   global 0x1101e1).
 */

extern unsigned char inven_autoloot_state;      /* 0x1101e1 (ptr GOT 0x79af4) */
extern unsigned char inven_main_autosort_flag;  /* 0x10673c (GOT 0x7934c) */

void inven_set_auto_loot_state(int v);
void inven_reset_slot_sum(int slot);
void inven_reset_slot_sum_item_id(int id);
void inven_remove_copy_item(int id, int idx);
int inven_remove_item_from_inven_use_idx(int id, int n, int idx);

/* ------------------------------------------------------------------ */
/* SS12 (u12): searchItemIdx @0x62784 + removeItemFromInven @0x6301c +
 * getSortIndex @0x630d4 (ELF; forma Ghidra +0x10000).
 *
 * int searchItemIdx(recs, count, id): loop i (s8) mientras (s8)i <
 *   count: (s16)rec[i*0x6a][0] == id -> return (s8)i; agotado -> -1.
 *
 * int removeItemFromInven(id, n): if (id < 0) return 0. cat =
 *   getItemInvenType(id) (r0 = id; el pdc perdio el argumento). count
 *   de busqueda = (s8)**ptr de MAX (slots 0x792f8 -> main_max
 *   0x123b48, 0x794a8 -> stuff_max 0x122e06, 0x79310 -> card_max
 *   0x120644): busca sobre MAX, no sobre cur. idx = searchItemIdx;
 *   idx < 0 -> 0. Stackable ((s8)ITEM_DATA[id*9+5] == 0): c =
 *   (u16)((u16)rec[idx][2] - n) con strh ANTES de decidir; (s16)c > 0
 *   -> return 1 SIN eliminar y SIN resetSlotSumItemId; c <= 0 ->
 *   rec[2] = 0 + removeCopyItem(id, idx). No stackable ->
 *   removeCopyItem(id, idx). Return 1. El pdc declara undefined8
 *   (CONCAT44, r1 = basura); port int. A diferencia de
 *   removeItemFromInvenUseIdx @0x62f88: SIN resetSlotSumItemId y
 *   busqueda sobre max_size.
 *
 * int getSortIndex(idx): gate = byte 0x10673c (GOT 0x7934c, el mismo
 *   byte que gatea sortInventory(0) en removeCopyItem). Si gate != 0
 *   -> idx = (u16)inven_sort_main[(u32)idx] (GOT 0x79d6c -> 0x11cb62).
 *   Return (s16)idx.
 */
int inven_search_item_idx(const unsigned char *recs, int count, int id);
int inven_remove_item_from_inven(int id, int n);
int inven_get_sort_index(int idx);

/* ------------------------------------------------------------------ */
/* SS13 (u13): checkUseStatInit @0x635b4 (ELF; forma Ghidra +0x10000).
 *
 * int checkUseStatInit(void): sel = (s8)byte 0x11c5a1 (GOT 0x794a4);
 *   cur = tabla 0x100460 (GOT 0x79a9c) + sel*0xc (entrada de 4
 *   shorts). Devuelve 1 si ALGUNO de los 4 requerimientos (s16 en
 *   0x11c59c/0x11c596/0x11c590/0x11c58a, GOT 0x79708/0x79710/
 *   0x79718/0x79720) supera al stat actual cur[0..3]; 0 si no.
 */
extern unsigned char inven_use_stat_sel;      /* 0x11c5a1 */
extern short *inven_use_stat_cur;             /* 0x100460 */
extern short *inven_use_req0;                 /* 0x11c59c */
extern short *inven_use_req1;                 /* 0x11c596 */
extern short *inven_use_req2;                 /* 0x11c590 */
extern short *inven_use_req3;                 /* 0x11c58a */
int inven_check_use_stat_init(void);

/* ------------------------------------------------------------------ */
/* SS14 (u14): getFoodGroupItemId @0x63a44 (ELF; forma Ghidra +0x10000).
 *
 * int getFoodGroupItemId(void): sin argumentos (r0-r2 push solo para
 *   alinear el stack). sel = (s16)currentFieldMap (ldrsh @0x63a56 via
 *   GOT 0x79324 -> 0x110efe); entry = MAP_DATA (GOT 0x79508 ->
 *   0xbe2d6) + sel*0x24 (muls @0x63a5c); foodId = (u16)ldrh
 *   [entry+0xc] (@0x63a60); fid = (s16)foodId (asrs @0x63a72); odd =
 *   foodId & 1 (@0x63a6a, guardado en sp[4]).
 *
 *   Bucle 1 (0x63a76, rec r3 += 9 desde ITEM_DATA (GOT 0x792e0 ->
 *   0xeeaf0) hasta base+0x1e84 = 868*9 @0x63a6c): (s8)rec[0] != 0x12
 *   -> skip. m = fid-1 (subs @0x63a7e); si (u32)m <= 0xe (cmp/bhi
 *   @0x63a80, es decir fid en [1,15]): odd==1 exige (s8)rec[2]==fid
 *   (@0x63a8e), odd==0 exige (s8)rec[2]==fid-1 (@0x63a98); si no:
 *   fid < 0 -> return -1 DENTRO del bucle (@0x63a9e..a0, solo si
 *   aparece un item tipo 0x12); (s8)rec[2] == -1 -> skip (adds #1;
 *   beq @0x63aa6). Match -> count++ (u16 @0x63aaa..ae).
 *
 *   count == 0 -> -1 (@0x63ab6..b8). target = getRandom((s16)count)
 *   + 1 (bl 0x6baf4 @0x63abe, adds @0x63ac8).
 *
 *   Bucle 2 (0x63ad0, indice u16 r2 hasta 0xd9<<2 = 0x364 = 868
 *   @0x63b14): OJO el pdc miente: aqui el tipo es 0x19 (@0x63ad4),
 *   NO 0x12. Misma logica de match, pero SIN el return fid<0 (el
 *   camino else @0x63af6 solo salta rec[2]==-1). Si match ->
 *   ordinal++ (u16 r3 @0x63afe). El chequeo target == (s16)ordinal
 *   (@0x63b04..0a) corre para TODO item tipo 0x19 haya hecho match o
 *   no (ambos bne caen en 0x63b04); cumple -> return (s16)indice
 *   actual (r2 ANTES de incrementar). Agotado -> -1 (0x63b20).
 *   Return (s16) (lsls/asrs #0x10 @0x63b22); r1 basura (pdc
 *   CONCAT44); port int.
 *
 *   Con los datos del ELF la funcion es camino muerto: las 278
 *   entradas de MAP_DATA valen 0xFFFF en +0xc (fid = -1 < 0) y no
 *   existe ningun item tipo 0x19 en ITEM_DATA (verificado), asi que
 *   SIEMPRE devuelve -1 por el early-return fid<0 del bucle 1. Los
 *   golden verifican el camino de lectura (sel -> entrada 0x24 ->
 *   +0xc -> s16) y el early-return sobre datos reales.
 */
extern short inven_current_field_map;         /* 0x110efe (GOT 0x79324) */
int inven_get_food_group_item_id(void);

/* ------------------------------------------------------------------ */
/* SS15 (u15): getCrystalSocketCount @0x6436c (ELF; forma Ghidra
 * +0x10000).
 *
 * int getCrystalSocketCount(short *rec): rec == 0 -> -1 (@0x6436e..70;
 *   retorno -1 = movs r0,#1 + rsbs @0x643a8..aa). id = (s16)rec[0]
 *   (ldrsh @0x64376); checkEquipItem((u8)ITEM_DATA[id*9]) (bl 0x63b3c
 *   @0x64382, ITEM_DATA via GOT 0x792e0) falla -> -1 (@0x64388).
 *   n = (s8)rec[2] (ldrsb [r4,#4] @0x6438e, byte bajo del short 2).
 *   Loop r3 = 0..n-1 (@0x643a2): v = (s16)rec[3+i] (ldrsh [r4,#6] con
 *   r4 += 2 por iteracion @0x64396..9a); bit = (~v) >> 31 logico
 *   (mvns/lsrs #0x1f @0x6439c..9e) = 1 sii v >= 0; count += bit.
 *   n <= 0 -> 0. Return count (int).
 *
 *   Sin globals nuevas. Los golden construyen el record por argv
 *   (nvals=0 -> puntero NULL para cubrir el primer retorno).
 */
int inven_get_crystal_socket_count(const short *rec);

/* ------------------------------------------------------------------ */
/* SS16 (u16): isRecipeAll @0x64fc0 + isCardAll @0x64fdc (ELF; forma
 * Ghidra +0x10000).
 *
 * int isRecipeAll(void): recorre 30 bytes de 0x110c50 (GOT ELF
 *   0x794b8, global nueva inven_recipe_slot_used[30]); el primer byte
 *   == 0 -> 0 (beq @0x64fcc -> bx lr con r0 = 0); agota 30 -> 1
 *   (movs @0x64fd4).
 *
 * int isCardAll(void): recorre inven_card (GOT 0x79314 -> 0x120646)
 *   con paso 0x6a mientras r2 != 0x9f<<6 = 0x27c0 = 96*0x6a: 96
 *   records (los slots 96..103 del array de 104 NO se escanean).
 *   Algun (s16)card[i][0] < 0 (ldrsh @0x64fea, blt @0x64fee) -> 0;
 *   todos >= 0 -> 1.
 */
extern unsigned char inven_recipe_slot_used[30];   /* 0x110c50 */
int inven_is_recipe_all(void);
int inven_is_card_all(void);

/* ------------------------------------------------------------------ */
/* SS17 (u17): initUsingCrystalSlotInfo @0x65004 (ELF; forma Ghidra
 * +0x10000).
 *
 * void initUsingCrystalSlotInfo(void): escribe -1 (movs/rsbs
 *   @0x65006..08) en los 2 shorts de la global nueva 0x11c914 (GOT
 *   ELF 0x79d84, inven_using_crystal_sel[2]): strh @0x6500e y
 *   strh [r3,#2] @0x65010. Sin retorno.
 */
extern short inven_using_crystal_sel[2];       /* 0x11c914 */
void inven_init_using_crystal_slot_info(void);

/* ------------------------------------------------------------------ */
/* SS18 (u18): checkCardItem @0x64a20 (ELF; forma Ghidra +0x10000).
 *
 * int checkCardItem(int id): 6 instrucciones, sin globals. Devuelve
 *   el carry de cmp #1, (u8)(id-0x11) (subs @0x64a22 + zero-extend
 *   lsls/lsrs #0x18; adcs r0,r0 @0x64a2c) = 1 sii (u8)(id-0x11) <= 1,
 *   es decir id & 0xFF en {0x11, 0x12}.
 */
int inven_check_card_item(int id);


/* ------------------------------------------------------------------ */
/* SS19 (u19): getMeltingResutItemId @0x65d04 (ELF; forma Ghidra
 * +0x10000).
 *
 * int getMeltingResutItemId(int id): d = (u16)(id - 778) (adds
 *   0xfffffcf6 @0x65d06, zero-extend @0x65d08..0a); d > 5 -> -1
 *   (bhi @0x65d0e); si no (u16)ldrh MELTING_RESULT_TAB[d] @0x77a60
 *   (pc-rel 0x65d18 + 0x11cd0 + 0x78, lsls #1 @0x65d12) y return
 *   (s16) @0x65d1e..20. Tabla nueva 6 u16 (706..711), solo indices
 *   0..5 alcanzables. Pura, sin globals BSS.
 */
int inven_get_melting_result_item_id(int id);

/* ------------------------------------------------------------------ */
/* SS20 (u20): getItemInfoTotalLine @0x2d968 (ELF; forma Ghidra
 * +0x10000).
 *
 * int getItemInfoTotalLine(void): 5 instrucciones, getter puro:
 *   return *(u32*)0x10eaf4 (ldr r3,[GOT 0x79780] = &global; ldr
 *   r0,[r3] @0x2d96e). Global nueva inven_item_info_total_line.
 */
extern int inven_item_info_total_line;         /* 0x10eaf4 */
int inven_get_item_info_total_line(void);

/* ------------------------------------------------------------------ */
/* SS21 (u21): getDrawItemInfoStartY @0x2cb90 + setItemInfoTotalLine
 * @0x2d958 (ELF; forma Ghidra +0x10000).
 *
 * int getDrawItemInfoStartY(void): getter puro de 5 instrucciones:
 *   return *(u32*)0x10eaf8 (GOT 0x79694). Global nueva
 *   inven_draw_item_info_start_y.
 *
 * void setItemInfoTotalLine(int v): setter de 5 instrucciones:
 *   *(u32*)0x10eaf4 = v (GOT 0x79780; par writer del getter
 *   getItemInfoTotalLine @0x2d968, u20).
 *
 * NOTA: getDrawItemInfoStartY2 @0x2d948 lee 0x10eaf0, cuya escritura
 * (setDrawItemInfoStartY2 @0x2cba0, PORTADA) vive modelada como
 * campo de InGameMenu (ingamemenu.c scroll_start_y2), no como global
 * compartida: portear el getter exige refactor cruzado de
 * ingamemenu/shop; queda FALTANTE anotado.
 */
extern int inven_draw_item_info_start_y;       /* 0x10eaf8 */
int inven_get_draw_item_info_start_y(void);
void inven_set_item_info_total_line(int v);
