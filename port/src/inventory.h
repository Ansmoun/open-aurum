#include <stdint.h>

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

/* fn_627ae @0x627ae (ELF, Thumb): primer slot con id (s16) < 0 en
 * [0, max); -1 si no hay. searchEmptyIdx del asm (r0 = base del array,
 * r1 = (s8)max); llamado por moveItemShopToInven @0x65588 (u106). */
int inven_find_empty(unsigned char *arr, int max);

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

/* itemCountPlusIdx @0x65144: primer slot con id == itemId y count (s16)
 * <= 0x31 en [0, max); si no, fn_627ae (fallback con r0 = array base:
 * mismo array y tope, primer slot con id (s16) < 0; -1 si no hay). */
int inven_item_count_plus_idx(unsigned char *arr, int max, int id);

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

/* removeItemFromInvenUseIdx @0x62f88 (u108): resta n del count (u16) del
 * slot idx del inventario del tipo del item; slot vacio/id distinto/
 * idx < 0/id < 0/tipo invalido -> 0; si no, 1. b5 != 0 o count que llega
 * a <= 0 -> removeCopyItem(id, idx) @0x62d60 (u110, real) y count a 0.
 * resetSlotSumItemId @0x28548 (PENDIENTE, no-op). El asm NO toca cur
 * ANTES del removeCopyItem (este si lo decrementa). */
int inven_remove_item_use_idx(int id, int n, int idx);

/* searchItemIdx @0x62784 (u109): primer slot de [0, max) con id (s16)
 * igual a id; -1 si no hay. */
int inven_search_item_idx(const unsigned char *arr, int max, int id);

/* removeItemFromInven @0x6301c (u109): busca el item con searchItemIdx
 * sobre [0, max) del inventario de su tipo y resta n del count (u16);
 * b5 != 0 o count que llega a <= 0 -> removeCopyItem(id, e) @0x62d60
 * (u110, real) y count a 0. id < 0 / tipo invalido / no esta ->
 * 0; si no, 1. El asm NO toca cur ANTES del removeCopyItem (este si lo
 * decrementa). */
int inven_remove_item(int id, int n);

/* removeCopyItem @0x62d60 (u110): elimina el slot idx del inventario de
 * su tipo (fase 1: marca en la tab de copias @0x10ff9e el record con
 * (s8)type == t y (s16)slot == idx -> 0xffff; fase 2: compacta los
 * slots [idx, cur-1) con memcpy de 0x6a y renumera la tab; cola: ultimo
 * slot = 0xffff y cur = (u8)(cur-1)); id == 0x312 -> setAutoLootState(0)
 * @0x4edcc (byte 0x1101e1 = 0); cat == 0 y *(u8*)0x10673c != 0 ->
 * sortInventory @0x629d8 (PENDIENTE, no-op). */
void inven_remove_copy_item(int id, int idx);

/* Tab de copias de items @0x10ff9e (GOT 0x795c4; 8 records de 0xa:
 * +0 tipo (s8), +2 slot (s16); .bss -> ceros). */
extern unsigned char inven_copy_tab[0x50];

/* sortInventory @0x629d8 (u111): rellena la tabla de indices u16 del
 * cat con temp[i] = i (INIT) y la ordena ASCENDENTE por (s16)id del
 * record con bubble sort; NO mueve records. Switch por arg (u8)arg > 5
 * -> return @0x62d5a; caso 4 -> return sin tocar nada (@0x62d5a por
 * tabla uhi @0x629ea, helper __gnu_thumb1_case_uhi @0x6e9a4: target =
 * 0x629eb + 2*off). Casos: 0 main (cur 0x123b49, arr 0x123b4a, temp
 * 0x11cb62, inner 1, umbral 0); 1 stuff (0x122e07/0x122e08/0x11cb22);
 * 2 card (0x120645/0x120646/0x11ca62); 3 inv 0x11ebc4 (cur 0x11ebc3,
 * temp 0x11c9e2); 5 inv 0x11e732 (cur 0x11e731, temp 0x11c9dc); 1/2/3/
 * 5 con inner 2 y umbral 1. INIT: for i < (s8)cur: temp[i] = (u16)i.
 * Bubble: outer = (u16)(cur-1); while ((s16)outer > umbral): limit =
 * (s16)outer, r1 = inner; while ((s16)r1 != limit): id_i = (s16)arr[
 * (s16)temp[r1]*0x6a], id_j = id de temp[r1+1]; id_i > id_j -> swap;
 * r1 = (u16)(r1+1); outer = (u16)(outer-1). Callers REALES: solo
 * arg 0 (bl @0x2c714 shop sell, @0x3a75c region sin port, @0x62f56
 * removeCopyItem). */
void inven_sort_inventory(int a);

/* Inventarios .bss de los casos 3 y 5 (ceros al cargar): */
extern unsigned char inven_unk_11ebc3_cur;      /* 0x11ebc3 */
extern unsigned char inven_unk_11ebc4[64][INVEN_RECORD_STRIDE];
extern unsigned char inven_unk_11e731_cur;      /* 0x11e731 */
extern unsigned char inven_unk_11e732[3][INVEN_RECORD_STRIDE];

/* Tablas de indices u16 del sort (0x11cb62 = question_sort_tab en
 * question.c). Tamanos delimitados por la variable vecina en .bss:
 * 0x11c9dc (3 u16 hasta 0x11c9e2), 0x11c9e2 (64 hasta 0x11ca62),
 * 0x11ca62 (96 hasta 0x11cb22), 0x11cb22 (32 hasta 0x11cb62). */
extern unsigned short inven_sort_tab_11c9dc[3];
extern unsigned short inven_sort_tab_11c9e2[64];
extern unsigned short inven_sort_tab_11ca62[96];
extern unsigned short inven_sort_tab_11cb22[32];

/* checkQuestItemNum @0x63634 (u112): busca en la tabla quest-item
 * @0xcb820 (38 records de 6: +0 qidx s16, +2 item id s16, +4 req s16)
 * un record con item == id, questTypeTable[qidx] == 2 y count <= req;
 * al match escribe el toast (0x110af8 = qv, 0x110afe = 0x14, 0x110afc =
 * indice del record, 0x110afa = count) y con count >= req llama
 * questEmoticonCheck @0x24e74 (PENDIENTE no-op, EventEnv 0x116508).
 * Cola SIEMPRE: st = (u16)*0x10ea54; si (u16)(st-0x17) <= 1 o
 * *0x110af6 != 0: timer (s16) > 0 -> 0xffff, flag != 0 -> 0.
 * Callers: inven_put_item bl @0x6529a / @0x652fa. */
void inven_check_quest_item_num(int id, int count);

/* Globals del toast de quest (reward.c los lee via RewardEnv; storage
 * canonico en inventory.c): */
extern unsigned char quest_toast_flag_110af6;   /* 0x110af6 (GOT 0x79d74) */
extern unsigned short quest_toast_active_110af8;        /* 0x110af8 (GOT 0x79808) */
extern unsigned short quest_toast_count_110afa; /* 0x110afa (GOT 0x79814) */
extern unsigned short quest_toast_quest_110afc; /* 0x110afc (GOT 0x79810) */
extern unsigned short quest_toast_timer_110afe; /* 0x110afe (GOT 0x79a34) */
extern unsigned short inven_hook_10ea54;        /* 0x10ea54 (GOT 0x79734; Shop tiene copia g_10ea54) */

/* questTypeTable @0x110dae (GOT 0x7949c; s16 x 0xa7; .bss -> ceros;
 * rayapp.c tiene copia propia g_quest_type_tab, PREGUNTA ref:
 * rayapp.c para unificar). */
extern short inven_quest_type_tab[0xa7];

/* resetSlotSum @0x284cc (u113): rec = inven_copy_tab[idx*0xa] (idx s8);
 * si (s8)rec[0] == 3 o (s16)rec[2] < 0 -> rec[4] = 0; si no cat =
 * getItemInvenType((s16)rec[2]) bl 0x62930 @0x284f2 elige
 * (array, cur) del inventario (0 main 0x123b4a/0x123b49, 1 stuff
 * 0x122e08/0x122e07, 2 card 0x120646/0x120645; OTRO -> sin escribir) y
 * rec[4] = (u16)getItemTotalCount(array, (s8)*cur, id) bl 0x65018
 * @0x28520. */
void inven_reset_copy_sum(int idx);

/* resetSlotSumItemId @0x28548 (u113): recorre inven_copy_tab (8 records
 * de 0xa); salta records con (s8)rec[0] == 3; con (s16)rec[2] == id
 * llama inven_reset_copy_sum((s8)i) y SALE (solo el primer match).
 * Callers: inven_put_item bl @0x6529e/@0x652fe (id);
 * inven_remove_item_use_idx bl @0x62ffc (rid). */
void inven_reset_slot_sum_item_id(int id);

/* Tabla use-item @0xe7ab2 (GOT 0x79d70; 34 records de 8: +0 id s16,
 * +2 type u8). Los ids 768..804 son los items de uso del juego. */
#define INVEN_USE_ITEM_N 34

/* getItemUseDataType @0x630f8 (u114): tipo (u8) del record con
 * (s16)id == id, o -1 (0xff) si no esta. Callers: useItem @0x63150
 * (FALTANTE) y handlePressButton @0x3477c (FALTANTE). */
int inven_get_item_use_data_type(int id);

/* getItemUseDataIdx @0x63124 (u114): indice 0..33 del record con
 * (s16)id == id, o -1 (0xff). Caller: useItem @0x63150 (FALTANTE). */
int inven_get_item_use_data_idx(int id);

/* Stash (u134): byte 0x11ebc2 (GOT 0x79828) = count/size del stash;
 * 0x11ebc3 (GOT 0x7988c) = cursor (inven_unk_11ebc3_cur, ya declarado);
 * 0x11ebc4 (GOT 0x7977c) = array de records de 0x6a (ya declarado). */
extern unsigned char inven_unk_11ebc2_count;    /* 0x11ebc2 */

/* Tamano maximo de pila (u16) @0x11c934 (GOT 0x795ac). initGamePlaying
 * @0x5388e-96 escribe 0x32; runResult @0x27092-b0 clampea apilado con
 * el; checkFullStashInven @0x65644 lo usa como divisor. */
extern unsigned short inven_stack_max_11c934;   /* 0x11c934 */

/* searchItemFromStash @0x65708..0x65750 (u134): primer record del stash
 * (0x11ebc4, count = (s8)*0x11ebc2) con (s16)id == id -> puntero al
 * record (arr + 0x6a*i); agotado -> 0. */
const unsigned char *inven_search_item_from_stash(int id);

/* checkFullStashInven @0x65644..0x65708 (u134): b5 = (s8)
 * ITEM_DATA[id*9+5]. b5 != 0 -> 2 + (a<0) + (b<0) + ((u32)a>=(u32)b)
 * con a = (s8)*0x11ebc3, b = (s8)*0x11ebc2 (idioma adcs @0x656e0-e8;
 * a == b -> 3). b5 == 0 -> cap = (s16)*0x11c934 (tras bl
 * searchItemFromInven 0x6295c @0x65676 y bl getItemTotalCount 0x65018
 * @0x65690 con resultado descartado, tal cual el ASM); slots = (s8)(u8)
 * (n/cap + ((n%cap) != 0)) (__divsi3 0x6e9b8 / __aeabi_idivmod 0x6ea94);
 * return (slots + (s8)*0x11ebc3 > (s8)*0x11ebc2) ? 3 : 2. */
int inven_check_full_stash(int id, int n);

/* removeStashItem @0x627d8..0x62840 (u134): compacta el stash hacia la
 * izquierda con memcpy 0x6a (PLT 0x1ad04) mientras (idx+n) <
 * (s8)*0x11ebc3 - 1; si (s8)*0x11ebc3 > 0 pone id = 0xffff en el
 * record ((s8)*0x11ebc3 - 1) sin tocar su count; *0x11ebc3 = (u8)(byte
 * - 1) siempre (byte 0 -> 0xff). */
void inven_remove_stash_item(int idx);

/* Record seleccionado (u135): puntero global @0x10ea58 (GOT 0x79624);
 * moveItemInvenToStash @0x65768 escribe en el el record de entrada y el
 * propio port lo relee en [0x12] para el 3er arg de setItem. */
extern unsigned char *inven_sel_rec_10ea58;     /* 0x10ea58 */

/* moveItemInvenToStash @0x65750..0x65965 (u135): rec = arr + 0x6a*idx;
 * *0x10ea58 = rec @0x65768; id = (s16)rec[0] @0x6576e; count =
 * (s16)rec[2] @0x65778-80; id < 0 -> 1 @0x65772-6; checkFullStashInven
 * bl 0x65644 @0x65782 != 2 -> 0; b5 = (s8)ITEM_DATA[id*9+5] @0x6578e-9e.
 * b5 != 0 (no apilable) @0x658f8: empty = fn_627ae @0x65906; < 0 -> 0;
 * setItem(rec[empty], id, (s8)(*0x10ea58)[0x12]) bl 0x64230 @0x65922;
 * memcpy(rec[empty], rec_inven, 0x6a) blx PLT 0x1ad04 @0x6592c (el
 * memcpy SOBREESCRIBE todo el record); *0x11ebc3 += 1 @0x65930-8; -> 1.
 * b5 == 0 (apilable) @0x657a6: stackmax = (u16)*0x11c934 @0x657ac;
 * hit = searchItemFromStash bl 0x65708 @0x657b0. hit != 0 (merge)
 * @0x658ea: k = 0; mientras (s16)k < count: e = itemCountPlusIdx bl
 * 0x65144 @0x658a4; rid = (s16)ldrsh [stash + 0x6a*e] @0x658ac; rid >=
 * 0 -> *(u16*)(rec+2) += 1 @0x658de-82; si no -> empty2 = fn_627ae
 * @0x658ba, setItem(rec[empty2], id, (s8)(*0x10ea58)[0x12]) bl 0x64230
 * @0x658cc, *0x11ebc3 += 1 @0x658d0-d8; k++; -> 1 @0x6593a. hit == 0
 * @0x657c2: q = (s8)(count / (s16)stackmax) blx 0x6e9b8 @0x657cc; q > 0
 * -> empty = fn_627ae @0x657ea UNA vez; j = 0; mientras (s8)j < q:
 * setItem(rec[empty+j], id, ...) bl 0x64230 @0x65812; *(u16*)(rec
 * [empty+j]+2) = stackmax @0x6582a; *0x11ebc3 += 1 @0x6582c-34; j++
 * @0x65826; empty + j < 0 -> 0 @0x657fc-fe (bpl). Resto @0x65840: rem =
 * __aeabi_idivmod(count, (s16)stackmax) blx 0x6ea94 @0x65844; rem =
 * (u16)rem @0x65848-4a; (s16)rem <= 0 -> 1 @0x65852; empty2 = fn_627ae
 * @0x6586c; < 0 -> 0; setItem(rec[empty2], id, ...) bl 0x64230 @0x65886;
 * *(u16*)(rec[empty2]+2) = rem @0x6588e; *0x11ebc3 += 1 @0x65930-8; -> 1.
 * DESVIO: setItem weapon (getWeaponItemType != -1) llama setItemLevel
 * @0x73bb0 (PENDIENTE, no-op en el port); goldens con ids no-weapon. */
int inven_move_item_inven_to_stash(const unsigned char *arr, int idx);

/* moveItemStashToInven @0x6537c..0x654dc (u136): inverso de la anterior.
 * rec = stash + 0x6a*idx; *0x10ea58 = rec @0x65398 ANTES de los gates;
 * id = (s16)rec[0], count = (s16)rec[2] @0x6539a-a0; idx < 0 -> 0
 * @0x653a2-6; id < 0 -> 1 @0x653ae-b2; cat = getItemInvenType bl 0x62930
 * @0x653b6; cat 1 -> (max 0x122e06, cur 0x122e07, arr 0x122e08), cat 2 ->
 * (0x120644/0x120645/0x120646), cat 0 -> (0x123b48/0x123b49/0x123b4a);
 * otro -> 0 @0x653c6-8. checkFullInven bl 0x65074 @0x65416 != 2 -> 0.
 * b5 = (s8)ITEM_DATA[id*9+5] @0x6541e-2e: b5 == 0 -> ret = putItemToInven
 * (id, count, 0) bl 0x65178 @0x65438 y return (ret == 0) (rsbs/adcs
 * @0x6543c-3e); b5 != 0 -> empty = fn_627ae(arr, (s8)max) bl 0x627ae
 * @0x6544a, < 0 -> 0; setItem(rec[empty], id, (s8)(*0x10ea58)[0x12]) bl
 * 0x64230 @0x65468; memcpy(rec[empty], rec_stash, 0x6a) blx PLT 0x1ad04
 * @0x65472 SOBREESCRIBE; *cur = (u8)(*cur + 1) @0x65476-9c solo en la cat
 * elegida (0/1/2); return 1 @0x6549e. DESVIO: setItem weapon llama
 * setItemLevel @0x73bb0 (PENDIENTE, no-op); goldens ids no-weapon. */
int inven_move_item_stash_to_inven(int idx);

/* gatherOverlapItem @0x65964..0x65a3c (u137): arr = array de records
 * 0x6a, n = numero de records. n <= 0 -> return @0x65968-6a. entries =
 * malloc(6*n) blx 0x1acb0 @0x65974 + memset 0xff blx 0x1ad10 @0x65980.
 * Fase 1 @0x65984-ce: recolecta los records con b5 = (s8)ITEM_DATA
 * [id*9+5] == 0 en entries de 6 bytes (idx u16, id u16, count u16);
 * r4 = numero recolectado. r4 == 0 -> MC_knlFree bl 0x6bfc4 @0x65a34 y
 * return. Fase 2 @0x659d4-a2 DESCENDENTE: removeItemFromInvenUseIdx(id,
 * count, idx) bl 0x62f88 @0x65a02 (opera sobre la array de la CATEGORIA
 * del id, no sobre arr). Fase 3 @0x65a0c-30 ASCENDENTE: putItemToInven
 * (id, count, 0) bl 0x65178 @0x65a24. Cola: MC_knlFree. Efecto neto:
 * quita los apilables y los re-inserta para fusionarlos. */
void inven_gather_overlap_item(unsigned char *arr, int n);

/* u303: sortItemInven @ELF 0x65a40..0x65b5c (symtab 0x138 B). arr = base
 * de records 0x6a, gather_n = arg1 (SOLO va a gatherOverlapItem), maxn =
 * arg2 (capacidad, solo tamano del malloc del array de indices), kind =
 * arg3 (0 main / 1 stuff / 2 card / 3 stash). Si kind != 3 llama
 * gatherOverlapItem(arr, gather_n) bl 0x65964 @0x65a6c. El count del sort
 * NO es un parametro: se RELEE de los globals via selector jt uqi @0x6e990
 * (lr 0x65a7c, tabla bytes {02,04,06,08} en 0x65a7c -> targets 0x65a80/84/
 * 88/8c, identidad 0..3): kind 0 -> (s8)*inven_main_cur_size 0x123b49 (pool
 * 0x65b68 = 0xfffff430 -> GOT 0x792e4), 1 -> 0x122e07 (0x65b6c -> 0x794ac),
 * 2 -> 0x120645 (0x65b70 -> 0x794b0), 3 -> 0x11ebc3 (0x65b74 -> 0x7988c);
 * (unsigned)kind > 3 -> count = 0 (bhi @0x65a74). indices = malloc(maxn*2)
 * blx 0x1acb0 @0x65a98 (lsls #1); indices[i] = (u16)i para i < count
 * @0x65aa2-b0. SELECTION SORT ASCENDENTE @0x65ab2-b44 sobre (s16)rec[0]
 * (ldrsh @0x65ad6/da, swap si elem_m > elem_ij @0x65adc-de, signed): para
 * m en [0, count): i = (u16)(m+1) ([sp,0xc] @0x65ab2/65b34-3a), barrido
 * j con elem_ij = arr + (m+1+j)*0x6a (r6 @0x65ac4-ce/65b20) mientras
 * (i+j) < count @0x65b26-2c; swap triple memcpy 0x6a (blx 0x1ad04
 * @0x65ae6/af0/afa, buf tmp 0x6a memset 0 @0x65a5e) + swap paralelo
 * indices[i+j] <-> indices[m] @0x65afe-b1c (u16). Cola: free(indices)
 * bl 0x6bfc4 @0x65b48. Stack-protector (canario GOT 0x792f4, pool
 * 0x65b64, __stack_chk_fail blx 0x1ad40 @0x65b56) omitido (artefacto,
 * patron previo). Caller: sortAllItemInven 0x65b78 (arr = global+1,
 * gather_n = 0, maxn = 0x70/0x20/0x60/0x40, kind = 0/1/2/3). */
void inven_sort_item_inven(unsigned char *arr, int gather_n, int maxn,
                           int kind);

/* u304: sortAllItemInven @ELF 0x65b78..0x65bd2 (symtab 0x5a B).
 * with_stash != 0 -> sort del stash ANTES de los otros 3 (beq
 * @0x65b7e-80). Orden: stash, main, stuff, card (bl 0x65a40 @0x65b92/
 * 65ba6/65bba/65bce). Cada llamada: r0 = base del array via GOT
 * (stash 0x7977c -> 0x11ebc4; main 0x792e8 -> 0x123b4a; stuff 0x7961c
 * -> 0x122e08; card 0x79314 -> 0x120646), gather_n = (s8)byte count
 * ACTUAL de la categoria via ldrsb (GOT 0x7988c/0x792e4/0x794ac/
 * 0x794b0 -> 0x11ebc3/0x123b49/0x122e07/0x120645 — el gather_n es el
 * count actual con signo, NO 0), maxn = 0x40/0x70/0x20/0x60, kind =
 * 3/0/1/2. Ancla GOT r4 = W(0x65bd4) + pc 0x65b80 = 0x14334 + 0x65b80
 * = 0x79eb4. Callers (XREFS): 0x35684/0x35df6/0x37426/0x3772e/0x3c71a/
 * 0x3caf6; en el port, hook m->sort_all_item_inven (ingamemenu.c). */
void inven_sort_all_item_inven(int with_stash);

/* u139: itemUseFirstIdx @ELF 0x65344..0x6537a. r0 = arr (base de
 * records 0x6a), r1 = count, r2 = id buscado. Barrido DESCENDENTE de
 * arr[count-1] hacia arr[0] (r4 -= 0x6a desde 0x6a*r1 @0x65350-4):
 * rid = (s16)rec[0] @0x65354; al primer rid == id @0x65356-8 devuelve
 * (s8)(u8)(count-1-k) @0x6535c-62 (el INDICE del record hallado, el
 * de id igual mas cercano al final); bucle while con condicion
 * (s8)k < count ANTES de iterar @0x6536a-70; agotado -> -1 (r3=0xff
 * @0x65372, sign-extend @0x65374-6). Sin llamadas ni globals. */
int inven_item_use_first_idx(const unsigned char *arr, int count, int id);

/* u142: getFoodGroupItemId @ELF 0x63a44..0x63b3a. map_data = el puntero
 * del mapData cargado (el asm lo lee de la var @0xbe2d6 via GOT
 * 0x79508; corrige el trazado u138 que citaba GOT 0x79308/0x106480);
 * cur_map = &currentFieldMap 0x110efe (GOT 0x79324); db = ITEM_DATA
 * (GOT 0x792e0). Dos barridos de
 * ITEM_DATA (868*9, literal 0x1e84 @0x63b34): barrido 1 cuenta items
 * tipo 0x12 con predicado sobre (s8)item[2] y group = (u16)ldrh
 * [map_data + 0x24*idx + 0xc]: group in [1,15] -> (group&1)==1 ? v ==
 * group : v == group-1; group >= 0 fuera de rango -> v != -1;
 * group < 0 -> return -1 directo (cmp/blt @0x63a9e-a0). count == 0 ->
 * -1 @0x63ab6-b8. pick = getRandom(n) + 1 (bl 0x6baf4 @0x63abe-c2).
 * Barrido 2 con tipo 0x19 (cmp @0x63ad4, NO 0x12 como decia u138) y
 * sin check group<0: devuelve el (s16)id del pick-esimo match
 * (cmp/beq @0x63b04-0a, ret (s16)r2 @0x63b22-4); agotado -> -1. Si
 * #matches(0x12) != #matches(0x19) el binario puede devolver -1. */
int inven_get_food_group_item_id(const unsigned char *map_data,
                                 const short *cur_map,
                                 const unsigned char *db);

/* ---- u143: useItem @ELF 0x63150..0x635b2 ---------------------------- */

/* Entorno de inven_use_item: globals del juego (punteros inyectables
 * para el golden, replican los GOT del asm) + hooks a sistemas externos
 * (patron ingamemenu.h/shop.h). Los contadores son registro para el
 * golden; el hook externo, si esta instalado, sigue siendo el efecto
 * real. Los punteros de globals se desreferencian sin check (el asm
 * tampoco lo hace). */
typedef struct InvenUseItemEnv {
    /* globals leidas */
    uint8_t *sort_idx_10ea51;     /* *(GOT 0x796cc) = 0x10ea51: leido como
                                   * (s8) en slot<0 y getItemInvenType==0
                                   * (ldrsb @0x63184); T18 escribe
                                   * (u8)idx_use (strb @0x6352a) */
    const uint8_t *select_pocket; /* *(GOT 0x796ec) = 0x10ea50: (u8) en
                                   * slot<0 y tipo!=0 (ldrb @0x6319a) */
    const short *use_tab;         /* *(GOT 0x79d70) = 0xe7ab2: records de
                                   * 8 bytes, min (s16) @+4 / max (s16)
                                   * @+6 del record idx (ldrsh
                                   * @0x631b8/bc); NULL ->
                                   * INVEN_USE_ITEM_TAB */
    uint8_t *my_skill;            /* *(GOT 0x795ec) = 0x11c37f: byte +0x4d
                                   * (s8) del bonus pasivo (ldr @0x631ce);
                                   * T14 recorre 0x62 bytes (loop
                                   * @0x63452-62) */
    const uint8_t *add_skill;     /* *(GOT 0x797ec) = 0x11c31d: byte +0x4d
                                   * (ldrb @0x631e2) */
    const uint8_t *passive_detail;/* *(GOT 0x797f8) = 0xdd0ee: filas de 5
                                   * bytes (+1 mul u8, +2 add u8), indice
                                   * getPassiveSkillDetailDataIndex(0x4d)
                                   * * 5 (lsls #2 + adds @0x631ec-ee) */
    int (*get_passive_skill_detail_index)(int id);
                                  /* getPassiveSkillDetailDataIndex
                                   * @0x569e0 (bl @0x631e6, r0 = 0x4d;
                                   * PORTADA en blade.c con su propia
                                   * tabla; hook aqui) */
    /* tipo 5 (volver al pueblo) @0x63324 */
    uint16_t *t5_106986;          /* *(GOT 0x79580) = 0x106986: = current
                                   * field map (strh @0x63332) */
    uint16_t *t5_106984;          /* *(GOT 0x79584) = 0x106984: = lider
                                   * [0x92] viejo (strh @0x63346) */
    uint16_t *t5_106982;          /* *(GOT 0x79588) = 0x106982: = lider
                                   * [0x94] viejo (strh @0x6334e) */
    uint8_t *t5_106980;           /* *(GOT 0x7957c) = 0x106980: gate byte
                                   * id 0x30 = 1 (strb @0x63356) */
    const void *const *t5_leader_ptr;
                                  /* *(GOT 0x79318) = 0x11181c: ptr a la
                                   * unit lider (ldr r3,[r4] @0x6333c;
                                   * slot que contiene el ptr) */
    uint16_t *t5_next_map;        /* *(GOT 0x79328) = 0x110efc
                                   * (nextFieldMap) = 0 (strh @0x6335c) */
    const uint16_t *t5_cur_map;   /* *(GOT 0x79324) = 0x110efe
                                   * (currentFieldMap, ldrh @0x63330) */
    /* tipo 6 @0x6337e / tipo 18 @0x6350a */
    uint8_t *t6_10e9d1;           /* *(GOT 0x79558) = 0x10e9d1: byte de
                                   * estado, 5 en T6 (strb @0x63386) y 0
                                   * en T18 (strb @0x63514) */
    const uint16_t *const *t6_rec_ptr;
                                  /* *(GOT 0x79624) = 0x10ea58: ptr al
                                   * record inven actual (ldr r2,[r2]
                                   * @0x6339c; slot que contiene el
                                   * ptr al record) */
    uint32_t *t6_used_id;         /* *(GOT 0x7985c) = 0x10e9cc: = (s32)
                                   * (s16)*record (ldrsh @0x633a0 + str
                                   * @0x633a2) */
    /* tipo 13 (pergamino de warp) @0x633a6 */
    const uint8_t *t13_lvl;       /* *(GOT 0x794a4) = 0x11c5a1: byte (s8)
                                   * selector del record x0xc (ldrb
                                   * @0x633b2) */
    const uint16_t *t13_tab;      /* *(GOT 0x79a9c) = 0x100460: records de
                                   * 6 u16, usa +0..+6 (ldrh
                                   * @0x633bc-0x633c8) */
    uint16_t *t13_m1;             /* *(GOT 0x79708) = 0x11c59c */
    uint16_t *t13_m2;             /* *(GOT 0x79710) = 0x11c596 */
    uint16_t *t13_m3;             /* *(GOT 0x79718) = 0x11c590 */
    uint16_t *t13_m4;             /* *(GOT 0x79720) = 0x11c58a */
    /* tipo 14 @0x63448 */
    uint8_t *t14_tab;             /* *(GOT 0x795c4) = 0x10ff9e (.bss): 8
                                   * records de 0xa (end = base+0x50
                                   * @0x63476); byte==3 -> {0,-1,0}
                                   * (@0x6347c-84) */
    /* tipo 15 @0x634f8 / tipo 20 @0x634fc (cola compartida @0x634fe) */
    uint8_t *t15_ctr;             /* *(GOT 0x792f8) = 0x123b48: += 0x10
                                   * (ldrb/adds/strb @0x63500-4) */
    uint8_t *t20_ctr;             /* *(GOT 0x79828) = 0x11ebc2 (stash):
                                   * += 0x10 */
    /* hooks de efecto */
    void (*set_game_play_status)(int status);
                                  /* setGamePlayStatus @0x22850 (bl
                                   * @0x63372: 2 en T5; @0x63388/@0x63516:
                                   * 4 en T6/T18) */
    void (*set_game_status_game_playing)(void);
                                  /* setGameStatusGamePlaying @0x4a8c4
                                   * (bl @0x63378, r0 = 0, solo T5) */
    void (*change_in_game_menu)(int state, int init);
                                  /* changeInGameMenu @0x2cbb0 (bl
                                   * @0x63390/@0x6351e: 0x16, 1) */
    void (*reset_my_stat)(const void *unit);
                                  /* resetMyStat @0x5d174 (bl
                                   * @0x6348e, r0 = unit; T13/T14) */
    const char *(*get_localized_string)(const char *key);
                                  /* getLocalizedString @0x1cc74 (bl
                                   * @0x63552/@0x6355c; patron shop.h) */
    void (*set_popup_info)(int a, int b, const char *str,
                           int c, int d, int e);
                                  /* setPopupInfo @0x2b334 (bl @0x6357a;
                                   * a=0, b=-1 (rsbs @0x6356e), c=0xfff9d7
                                   * (literal @0x635b0), d=sp[0]=-1,
                                   * e=sp[4]=1) */
    /* registro para golden */
    int gps_count, last_gps;
    int gsgp_count;
    int cigm_count, last_cigm_state, last_cigm_init;
    int rms_count;
    const void *last_rms_unit;
    int popup_count;
    int popup_a, popup_b, popup_c, popup_d, popup_e;
    uintptr_t popup_str;
} InvenUseItemEnv;

/* Strings rodata del popup (pc-rel verificadas): base de nombres
 * "KEY_STR_753" (0xf69ad + id*0x2d, muls @0x6354a + adds @0x63550),
 * "KEY_STR_1962" @0x773d6 y formato "%s %s" @0x75d7e. */
#define INVEN_USE_STR_BASE 0xf69ad
#define INVEN_USE_STR_1962 0x773d6

/* useItem @ELF 0x63150..0x635b2 (u143): usa el item id sobre la unit
 * (arg2; campos s32 +0x1c/+0x20 y +0x24/+0x28 cur/max, word +0xc0 y
 * acumulador s32 +0xc4) con slot (arg3; <0 -> idx por seleccion). El
 * switch del type (u8 de la tabla use-item, u114) aplica el efecto;
 * tipos sin caso (7-12/16/17/19) y > 0x14 no hacen nada. Tras el caso
 * (salvo 6 y 18, que retornan 1 sin consumir) remueve 1 del slot de uso
 * (inven_remove_item_use_idx(id, 1, (s8)idx_use), bl @0x6353c) y si el
 * caso marco r6 != 0 (13/14/15/20) muestra el popup con el nombre del
 * item. Return 0 si id < 0, 1 en otro caso. */
int inven_use_item(int id, void *unit, int slot, InvenUseItemEnv *env);

/* checkUseStatInit @ELF 0x635b4..0x63614 (u145, caso anidado 13 del
 * handlePressButton): llama el caller con los globals del pergamino warp
 * inyectados: lvl = (s8)*(GOT 0x796cc = 0x10ea51), espejos m1..m4 =
 * (u16 en 0x11c59c/0x11c596/0x11c590/0x11c58a) y tabla warp =
 * (GOT 0x79a9c = 0x100460, records de 6 u16). Compara cada espejo
 * (s16) contra wr = tabla + lvl*0xc en offsets +0/+2/+4/+6
 * (ldrsh [r0,r4]/[r2,r1] @0x635d2..0x63608) y retorna 1 en el primer
 * espejo > warp (bgt @0x635d8/0x635e8/0x635f6/0x63610), 0 si todos son
 * <= (movs r0,#0 @0x6360e). */
int inven_check_use_stat_init(const uint8_t *lvl, const uint16_t *m1,
                              const uint16_t *m2, const uint16_t *m3,
                              const uint16_t *m4,
                              const uint16_t *warp_tab);

/* ---- u280: clúster cooltime de quickSlot + pos de equip + set id ----- */

/* m_nInvenCooltimeCounter @0x110198 (GOT 0x79af8). En el binario la tab
 * quickSlot @0x10ff9e (8 records de 0xa: +0 s8 tipo, +2 s16 item,
 * +6 s16 cooltime, +8 s16) ES inven_copy_tab (el juego reutiliza el
 * mismo buffer; ver u110 y contract_inventario §2.5/§2.6). */

/* setInvenCooltimeCounter @0x4f204 / getInvenCooltimeCounter @0x4f214. */
void inven_set_cooltime_counter(int v);
int inven_get_cooltime_counter(void);

/* checkInvenItemUse @0x4f224 (contract_inventario §2.5, u172; asm
 * re-verificado con capstone en u280): 0 si algun slot del mismo grupo
 * de ITEM_DATA[itemIdx*9] esta en cooltime ((s16)rec[+6] > 0); si no 1,
 * excepto grupo 0x1a: (u32)(c | (c-1)) >> 31 (= 1 sii contador <= 0). */
int inven_check_item_use(int item_idx);

/* setInvenSameGroupTypeCooltime @0x4f294 (§2.6; CORRECCION binaria
 * u280: el contador se pone a 0x3c cuando NO se encontro ningun slot
 * del grupo, no "si found" — bne @0x4f2e8). */
void inven_set_same_group_type_cooltime(int item_idx);

/* getEquipItemPosFromInvenItem @0x639c4 (§3.2): (s8)POS_TABLE de 17
 * entradas @0x77a0e sobre (u8)ITEM_DATA[(s16)pItem[0]*9], -1 si > 0x10. */
int inven_get_equip_item_pos(const unsigned char *pitem);

/* getSetItemTypeId @0x639f0 (§3.1): -1 si (s8)ITEM_DATA[id*9+1] != 3;
 * si no indice en SET_ITEM_DATA (29x4 @0xe7a3e) o 0 si fuera de rango
 * (QUIRK: 0 indistinguible del set 0). */
int inven_get_set_item_type_id(int item_id);

/* ---- u281: clúster equip-group + equiplimitvalue --------------------- */

/* checkEquipGroupTypeItem @0x5d0c0 (§2.1): 1 si mano derecha (+0x13e)
 * o izquierda (+0x1a8) de equip_inven (0x11e872, 8x0x6a) tiene un item
 * con (s8)ITEM_DATA[id*9] == type. */
int inven_check_equip_group_type_item(const unsigned char *equip_inven,
                                      int type);

/* checkRighthandEquipGroupTypeItem @0x5d114 (§2.2): solo mano derecha. */
int inven_check_righthand_equip_group_type_item(
    const unsigned char *equip_inven, int type);

/* checkLefthandEquipGroupTypeItem @0x5d144 (§2.3): solo mano izquierda. */
int inven_check_lefthand_equip_group_type_item(
    const unsigned char *equip_inven, int type);

/* getEquipGroupItemId @0x64cec (§2.4; CORRECCIONES binarias u281:
 * count == 0 -> -1, y group < 0 es comodin en la pasada 2). Item
 * equipable aleatorio del grupo (group, sub) via getRandom; -1 si no
 * hay. Llama a rng_get. */
int inven_get_equip_group_item_id(int group, int sub);

/* equiplimitvalue @0x66afc (§3.5): kind < 0 -> 0; kind <= 0x63 ->
 * (s16)ITEM_OPTION_DATA[id*0x1a+2]; kind >= 100 -> req escalado
 * ((kind-1)*4/3 + 0xa, o ((...)+0xa)/3+1 si (s8)ITEM_DATA[id*9] == 9). */
int inven_equip_limit_value(int item_id, int kind);

/* ---- u282: checkQuickSlotItem ----------------------------------------- */

/* checkQuickSlotItem @0x299a4 (contract_hud §17.0; asm re-verificado con
 * capstone en u282): scan de los 8 records de 0xa de quickSlot
 * (0x10ff9e = inven_copy_tab, GOT 0x4fc18; inyectado como param).
 * (u8)rec[0]==0 (item) y (s16)rec[2]==id -> 1; (s8)rec[0]==1 (skill) y
 * (s16)rec[2]==id -> 1 TAMBIEN (QUIRK CORREGIDO u282: el asm hace
 * adds r0,r2,#0 @0x299de con r2=(s8)rec[0]=1; el contrato anterior
 * decia "skill devuelve el id" — binario manda). Sin match -> 0. */
int inven_check_quickslot_item(int id, const unsigned char *quickslot);

/* checkRegistQuickSlotSkill @0x29974 (u543, contract_combate §2.1): scan
 * de 8 records de 0xa de la tabla 0x106f0c; 1 si existe rec con
 * (s8)rec[0] == 3 y (s16)rec[2] == skill_id. */
int inven_check_regist_quickslot_skill(int skill_id,
                                       const unsigned char *quickslot);

/* ---- u284: stripItemInven + stripItem --------------------------------- */

/* Entorno de los strip (globals del juego + hooks de la capa visual,
 * patron InvenUseItemEnv). log registra el ORDEN de hooks (codes
 * 1 freeMyHelmet, 2 freeMySword, 3 freeMyShield, 4 changeArmor,
 * 5 changeRighthand, 6 changeLefthand, 7 changeBoots, 8 changeEtclayer,
 * 9 changeHead, 10 changeBody, 11 changeSetAnim, 12 resetMyStat) para
 * el golden; NULL en un hook = solo log (el asm siempre los llama). */
typedef struct InvenStripEnv {
    unsigned char *equip_inven;     /* 0x11e872 (GOT 0x795c0) */
    unsigned char *main_item_inven; /* 0x123b4a */
    uint8_t *main_cur_size;         /* 0x123b49 */
    uint8_t *main_max_size;         /* 0x123b48 */
    const unsigned char *hero_charset; /* 0x110024 (records 8 B) */
    uint8_t *current_weapon_type;   /* 0x11c448 */
    int (*get_char_set_type)(const void *unit);       /* 0x5b19c */
    int (*get_current_weapon_type)(const void *unit); /* 0x5b338 */
    void (*free_my_helmet)(const void *unit);         /* 0x58f28 */
    void (*free_my_sword)(const void *unit);          /* 0x59030 */
    void (*free_my_shield)(const void *unit);         /* 0x59084 */
    void (*change_armor)(const void *unit, int v);    /* 0x59884 */
    void (*change_righthand)(const void *unit, int v);/* 0x598a2 */
    void (*change_lefthand)(const void *unit, int v); /* 0x598c0 */
    void (*change_boots)(const void *unit, int v);    /* 0x598de */
    void (*change_etclayer)(const void *unit, int v); /* 0x598fc */
    void (*change_head)(const void *unit, int v);     /* 0x59864 */
    void (*change_body)(const void *unit, int v);     /* 0x597e4 */
    void (*change_set_anim)(const void *unit, int v); /* 0x59804 */
    void (*reset_my_stat)(const void *unit);          /* 0x5d174 */
    unsigned char log[64];
    int log_n;
} InvenStripEnv;

/* stripItemInven @0x5f874 (contract_inventario §4.2; asm re-verificado
 * con capstone en u284): searchEmptyIdx ANTES de los guards (pura);
 * slot<0 / (s16)equip[0x6a*slot]<0 / (s8)cur >= (s8)max -> 1;
 * setItem(dst, 0x6a*slot, (s8)rec[0x12]) QUIRK 2º arg @0x5f8de +
 * memcpy(dst, rec, 0x6a); cur++; refresh visual por slot (case_uqi
 * tabla 0x5f8fe {07,23,20,03,23,0b}); equip[0x6a*slot] = -1;
 * getCharSetType < 0 -> return 0 (unico camino con 0); si no
 * changeHead((s8)hc[+2])/changeBody((s16)hc[+4])/changeSetAnim((s16)
 * hc[+0]) + currentWeaponType = (u8)getCurrentWeaponType + resetMyStat
 * -> 1. */
int inven_strip_item_inven(void *unit, int slot, InvenStripEnv *env);

/* stripItem @0x5f9b8 (contract_items §6.1, u223; asm re-verificado con
 * capstone en u284): void; slot<0 o (s16)equip[0x6a*slot]<0 -> return;
 * case_uqi tabla 0x5f9da {07,23,20,03,23,0b}: slot 1 helmet, 3 sword,
 * 4 shield, 6 armor+righthand+lefthand+boots+etclayer (todos r1=0),
 * 2/5 y default nada; tramo comun igual que stripItemInven (sin
 * strh -1). */
void inven_strip_item(void *unit, int slot, InvenStripEnv *env);

#endif

/* ---- u300: setAutoLootState + checkAutoLootItem ------------------------ */

/* setAutoLootState @0x4edcc (contract_combate §16.5; contract_inventory
 * SS11): strb r0 -> *(ancla GOT 0x79af4) = m_bAutoLoot 0x1101e1.
 * Patron hook del repo (cf. drop_hook_*): el estado real vive en
 * drop.c (drop_auto_loot, u290); wiring en la capa de integracion;
 * NULL = no-op neutro. */
extern void (*inven_hook_auto_loot_state)(int v);
void inven_set_auto_loot_state(int v);

/* checkAutoLootItem @0x4f070 (ELF, Thumb, 11 insns + pool 0x4f094..9f;
 * u300, verificado capstone insn a insn): m_bAutoLoot =
 * (getItemTotalCount @0x65018(mainItemInven 0x123b4a,
 * (s8)currentMainInvenSize 0x123b49, 0x312) != 0). Item fijo 0x312
 * (786) del pool literal 0x4f09c; bool via asrs #31/subs/lsrs #31
 * (@0x4f088..8c); bl setAutoLootState @0x4f08e. Los slots GOT 0x792e4/
 * 0x792e8 guardan punteros directos a los globals (NO son
 * bKey/keyCode). Caller: updateDrawWar paso 8 @0x559d4. */
void inven_check_auto_loot_item(void);

/* ---- u520: useSlot @ELF 0x4f450..0x4f582 ------------------------------ */

/* Entorno de inven_use_slot (patron InvenUseItemEnv): globals del juego
 * inyectables para el golden + hooks a sistemas externos + registro de
 * llamadas. Slots GOT medidos insn a insn (u520): quickSlot
 * *(0x795c4) = 0x10ff9e (stride 0xa), ITEM_DATA *(0x792e0) = 0xeeaf0
 * (9 B/id), SKILL_DATA *(0x795cc) = 0xe339e (stride 0x1a, cooltime u16
 * @+6), g_bSpawnUnit *(0x79450) = 0x10fedc, currentFieldMap *(0x79324)
 * = 0x110efe (s16), unitIndex *(0x79318) = 0x11181c (solo rama scroll),
 * mainItemInven *(0x792e8) = 0x123b4a y su byte de tamaño bajo la MISMA
 * celda *(0x792f8) = 0x123b48 ((s8) leido). */
typedef struct InvenUseSlotEnv {
    const unsigned char *quickslot;    /* records de 0xa: +0 tipo, +2 id,
                                        * +4 count, +6/+8 cooltime u16 */
    const unsigned char *item_data;    /* ITEM_DATA: kind = (s8)[9*id] */
    const unsigned char *skill_data;   /* SKILL_DATA: cooltime u16 @+6 */
    unsigned char *g_b_spawn_unit;     /* toggle del slot 9 */
    const int16_t *current_field_map;  /* rama scroll: mapa == 0 */
    const void *const *unit_index;     /* rama scroll: useItem recibe
                                        * **unit_index (QUIRK del asm:
                                        * la rama generica recibe ctx) */
    const void *inven_base;            /* mainItemInven (records 0x6a) */
    const unsigned char *inven_size;   /* (s8)*ptr = max slot */
    int (*can_i_save)(void);                       /* @0x34614 */
    int (*check_can_use_skill_map)(void);          /* @0x4f440 */
    int (*use_skill)(void *unit, int skill);       /* @0x57674 */
    int (*item_use_first_idx)(const void *inven,   /* @0x65344 */
                              int max, int id);
    int (*use_item)(int id, const void *unit, int n); /* @0x63150 */
    void (*set_quickslot_cooltime)(int slot);      /* @0x4f318 */
    void (*set_simple_info)(const char *msg);      /* @0x4bf24 */
    void (*reset_slot_sum)(int slot);              /* @0x284cc */
    /* registro para golden (en orden de llamada) */
    int cis_count, last_cis;                       /* canISave */
    int ccusm_count, last_ccusm;                   /* checkCanUseSkillMap */
    int us_count, last_us_skill, last_us_ret;      /* useSkill */
    int ufi_count, last_ufi_max, last_ufi_id, last_ufi_ret;
    int ui_count, last_ui_id, last_ui_n, last_ui_ret; /* useItem */
    int sqc_count, last_sqc_slot;                  /* setQuickSlotCooltime */
    int ssi_count;                                 /* setSimpleInfo */
    const char *last_ssi;
    int rss_count, last_rss_slot;                  /* resetSlotSum */
} InvenUseSlotEnv;

/* Strings rodata citadas por setSimpleInfo (pc-rel verificadas u520):
 * KEY_STR_1994 @0x76183 (fallo de uso del scroll), KEY_STR_1996
 * @0x76143 (canISave==0 o mapa 0 con el scroll 0x309) y el literal
 * coreano "- 사용 실패 -" @0x7717c (fallo generico, pool 0x4f5b0). */
#define INVEN_USESLOT_STR_1994  "KEY_STR_1994"
#define INVEN_USESLOT_STR_1996  "KEY_STR_1996"
#define INVEN_USESLOT_STR_FAIL  "- \xec\x82\xac\xec\x9a\xa9 \xec\x8b\xa4\xed\x8c\xa8 -"

/* useSlot @ELF 0x4f450..0x4f582 (u520, capstone insn a insn; contract
 * events §24.3 con DOS correcciones binarias): gate (s8)unit[0x96]==4;
 * slot 9 = toggle g_bSpawnUnit; t = (s16)rec[2] < 0 o cooltime
 * (s16)rec[6] > 0 -> salida temprana SIN resetSlotSum; type 3 = skill
 * (checkCanUseSkillMap + useSkill + cooltime rec[6]=rec[8]=
 * SKILL_DATA[0x1a*t+6]*0xa); type 0 = item (kind = (s8)ITEM_DATA[9*t]:
 * 0x18 scroll con canISave/mapa/KEY_STR_1994/1996 y useItem(t,
 * **unit_index, -1); resto useItem(t, unit, idx)); otros tipos solo
 * resetSlotSum. CORRECCION 1 al contrato: itemUseFirstIdx @0x65344
 * recibe (inven base, (s8)max, id), no (t, max). CORRECCION 2: la rama
 * generica llama useItem(t, ctx=unit, idx) @0x4f528-2e, no *unitIndex. */
void inven_use_slot(void *unit, int slot, InvenUseSlotEnv *env);

/* getSetBonusIdx @ELF 0x65da4..0x65dc8 (contract_inventario §7, u196
 * CERRADO trazado 1:1 sin port) — búsqueda de id de set en la tabla de
 * bonuses. ASM verificado insn a insn con capstone: push {r4,lr}; literal
 * @0x65dcc = 0x139e6 -> add pc @0x65daa = GOT slot 0x79794; ldr r2,[r2] =
 * *(0x79794) = 0xe76e6 (rodata, 107 entradas × 8 B). Loop: ldrsh r1,[r2]
 * (campo [0] s16 de cada entry) cmp r0; si no match: r3++ (u8 trunc
 * lsls24/lsrs24), r2 += 8, cmp r3,#0x6b (107) bne loop; agotado ->
 * movs r3,#0xff. Retorno: lsls24/asrs24 -> (s8)r3 (idx o -1). Callers:
 * 0x2e608, 0x2ef3e (drawItemInfo popup), 0x5e566. */
signed char inven_get_set_bonus_idx(short id, const unsigned char *set_bonus_table);

/* getSetBonusValue @ELF 0x62654..0x626e6 (contract_inventario §8.1,
 * u200 CERRADO trazado 1:1 sin port) — valor de bonus de set según
 * statId y nivel. ASM verificado insn a insn con capstone: gate setIdx
 * < 0 -> 0; rec = *(GOT 0x79794) + 8*setIdx (misma tabla que
 * getSetBonusIdx); statId = (s16)rec[+4]; si statId == 0x1d (29) o
 * level <= 0x63 (99) -> return (s16)rec[+6] (valor base, QUIRK: bonus
 * solo con level > 99); base = (s16)rec[+6]; si (unsigned)statId > 0x21
 * -> return base; switch (jumptable 0x22 bytes) sobre statId con
 * incrementos: 0:+1000, 1:+500, 4:+43, 5-12:+150, 13:+8, 14/17:+30,
 * 15:+100, 16:+55, 20:+80, 22:+19, 23/27:+50, 25:+15, 26:+20, 28:+12,
 * resto:+0. Callers: 0x2e68c, 0x2efc2, 0x5e592. */
short inven_get_set_bonus_value(short set_idx, short level,
                                const unsigned char *set_bonus_table);

/* getLegendBonusValue @ELF 0x626ec..0x62782 (contract_inventario §8.2,
 * u200 CERRADO trazado 1:1 sin port) — bonificación de leyenda sobre
 * valor base según statId y nivel. Gemela de getSetBonusValue pero con
 * incrementos DISTINCTOS y sin tabla (recibe base directamente).
 * ASM verificado insn a insn con capstone: push {lr}; r3 = base (arg0);
 * si level <= 0x63 (99) -> return base; si (unsigned)statId > 0x21 ->
 * return base; switch (jumptable 0x22B via 0x6e990) sobre statId con
 * incrementos: 0:+200, 1:+300, 2:+12, 3:+15, 4/14/18/19/28:+8,
 * 5-8:+30, 9-12/16:+5, 13:+10, 15/24/29/31/32:+0, 17:+72, 20:+100,
 * 21:+40, 22:+60, 23/25:+98, 26/27:+35, 30/33:+11, default:+0.
 * Callers: 0x63cee, 0x63d00 (setItemLevel paso Legend). */
short inven_get_legend_bonus_value(short base, short level, short stat_id);

/* setItemSelectIndex @ELF 0x282f8..0x28316 (contract_inventario §3.6,
 * u173 CERRADO trazado 1:1 sin port) — escribe el índice de selección
 * de item temporal y actualiza el índice principal si hay dptr.
 * ASM verificado insn a insn con capstone: strh r0,[*(GOT 0x79604)]
 * (m_nTempItemSelectIndex 0x10eafe); dptr = *(*(GOT 0x79608)) =
 * tmpItemInvenIdxDptr 0x11c93c; si dptr != 0: *(*(GOT 0x7960c)) =
 * (s16)(s8)dptr[idx] (m_nMainItemSelectIndex 0x10eafc, ldrsb con signo).
 * Callers: itemSelectPopupKey @0x2dc1c, itemSelectPopupTouch
 * @0x2dc6c/0x2dd64, itemSelectPopupTouch2 @0x2ded0/0x2dfae. */
typedef struct InvenSelectIndexEnv {
    short *temp_select_index;   /* *(GOT 0x79604) -> 0x10eafe */
    unsigned char **idx_dptr;   /* *(GOT 0x79608) -> 0x11c93c */
    short *main_select_index;   /* *(GOT 0x7960c) -> 0x10eafc */
} InvenSelectIndexEnv;

void inven_set_item_select_index(int idx, InvenSelectIndexEnv *env); /* 0x282f8 */

/* getMainInvenItemIndex @ELF 0x28334..0x2833e (contract_inventario §3.7,
 * u173) — retorna (s16)m_nMainItemSelectIndex (0x10eafc) vía slot
 * 0x7960c (literal 0x512d2 @0x28340). Trivial. Callers:
 * crystalExtractSelect @0x2b756, crystalEquipPopupSelect @0x2b7d2,
 * handleItemInvenPopup +0xd6, gameMenuPaint +0x852. */
short inven_get_main_inven_item_index(const InvenSelectIndexEnv *env); /* 0x28334 */

/* getEquipPosX @ELF 0x30e90 / getEquipPosY @ELF 0x30eb4
 * (contract_inventario §3.3, u173 CERRADO trazado 1:1 sin port) —
 * posición del icono de equipo según kind (cuadrante). Switch uqi via
 * 0x6e990 (cmp kind,3; bhi -> 0). getEquipPosX: kind 0/1 -> baseX +
 * (w>>1); kind 2 -> baseX-7; kind 3 -> baseX+w+7. getEquipPosY: kind 0
 * -> baseY-7; kind 1 -> baseY+w+7; kind 2/3 -> baseY+(w>>1). kind>3 -> 0.
 * Caller único: drawInGameMenuEquipItem @0x31660/0x3166e (w=0x18). */
int inven_get_equip_pos_x(int base_x, int w, int kind);  /* 0x30e90 */
int inven_get_equip_pos_y(int base_y, int w, int kind);  /* 0x30eb4 */

/* equipSetItemTypeCount @ELF 0x65d30..0x65d9a (contract_inventario §3.4,
 * u173 CERRADO trazado 1:1 sin port) — cuenta records del set equipados.
 * ASM verificado insn a insn con capstone: itera 8 records de 0x6a
 * (equipItemInven 0x11e872 via GOT, fin base+0x350); si (s8)rec[+0x12]==3
 * (equipado) y getSetItemTypeId((s16)rec[+0])==setTypeId -> count++ (u8
 * wrap lsls24/lsrs24). Caso arma doble: si (s16)base[+0x1a8]==(s16)base[
 * +0x13e] (misma arma ambas manos) y getSetItemTypeId(base[+0x1a8])==
 * setTypeId y (s8)base[+0x150]==3 -> count-- ( QUIRK: solo chequea flag
 * mano derecha). Retorno (s8)count. Callers: drawItemSimpleInfo
 * @0x2e6a6, drawItemSimpleInfo2 @0x2efdc, resetMyStat @0x5e558. */
typedef struct InvenEquipSetCountEnv {
    const unsigned char *equip_base;    /* *(GOT) equipItemInven 0x11e872 */
    const unsigned char *unit_base;     /* base unit (0x11e872 layout) */
    int (*get_set_type_id)(short item_id); /* getSetItemTypeId 0x639f0 */
} InvenEquipSetCountEnv;

signed char inven_equip_set_item_type_count(short set_type_id,
                                            InvenEquipSetCountEnv *env); /* 0x65d30 */
