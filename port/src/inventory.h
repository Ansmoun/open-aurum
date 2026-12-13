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

#endif
