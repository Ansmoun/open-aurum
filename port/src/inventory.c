#include "inventory.h"
#include "gamedata.h"

unsigned char inven_main_max_size;      /* 0x123b48 */
unsigned char inven_main_cur_size;      /* 0x123b49 */
unsigned char inven_main[INVEN_MAIN_SLOTS][INVEN_RECORD_STRIDE];      /* 0x123b4a */
unsigned char inven_stuff_max_size;     /* 0x122e06 */
unsigned char inven_stuff_cur_size;     /* 0x122e07 */
unsigned char inven_stuff[INVEN_STUFF_SLOTS][INVEN_RECORD_STRIDE];    /* 0x122e08 */
unsigned char inven_card_max_size;      /* 0x120644 */
unsigned char inven_card_cur_size;      /* 0x120645 */
unsigned char inven_card[INVEN_CARD_SLOTS][INVEN_RECORD_STRIDE];      /* 0x120646 */

/* INVEN_CAT_TAB @ELF 0x779e8 (11 B, verificada con elfread): indexada por
 * (u8)(ITEM_DATA[id*9] - 0x12); tipo 0x12 -> 2 (card), tipo 0x1c -> 1
 * (stuff), resto -> 0 (main). Nota: 0x779e8 + 0xb = 0x779f3, la tabla de
 * getWeaponItemType (item.c). */
static const unsigned char INVEN_CAT_TAB[11] = {
    2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1,
};

/* getItemInvenType @0x62930 (ELF, Thumb, verificado con capstone):
 *   r2 = id*9 (lsls #3 + adds); r3 = *(GOT ELF 0x792e0) = ITEM_DATA
 *   r3 = ITEM_DATA[id*9]; r0 = 0
 *   r3 = (u8)(r3 - 0x12); if (r3 <= 0xa) r0 = INVEN_CAT_TAB[r3]
 *   return (s8)r0 */
int inven_get_item_inven_type(int id)
{
    unsigned char type = ITEM_DATA[id * 9];
    unsigned char d = (unsigned char)(type - 0x12);
    int ret = 0;
    if (d <= 0xa)
        ret = INVEN_CAT_TAB[d];
    return (signed char)ret;
}

/* getItemTotalCount @0x65018 (ELF, Thumb, verificado con capstone):
 *   r3 = 0; r4 = 0
 *   loop: r5 = (s16)rec[r4*0x6a + 0]      (ldrsh)
 *         if (r5 == id) r3 = (u16)(r3 + (u16)rec[+2])   (ldrh)
 *         r4 = (u8)(r4 + 1); while ((s8)r4 < size)
 *   return (short)r3 */
int inven_get_item_total_count(const unsigned char *arr, int size, int id)
{
    unsigned int total = 0;
    unsigned char i;
    for (i = 0; (signed char)i < size; i++) {
        const unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
        if (rid == (short)id) {
            unsigned cnt = (unsigned)rec[2] | ((unsigned)rec[3] << 8);
            total = (total + cnt) & 0xFFFFu;
        }
    }
    return (short)total;
}

/* getItemTotalNum @0x65046 (ELF, Thumb, verificado con capstone):
 * igual al anterior pero suma 1 por slot con id. */
int inven_get_item_total_num(const unsigned char *arr, int size, int id)
{
    unsigned int num = 0;
    unsigned char i;
    for (i = 0; (signed char)i < size; i++) {
        const unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
        if (rid == (short)id)
            num = (num + 1) & 0xFFFFu;
    }
    return (short)num;
}

/* Eleccion de tabla por categoria (secuencia exacta de los switches de
 * checkFullInven @0x65074 y searchItemFromInven @0x6295c):
 *   cat 0 -> max @0x123b48, cur @0x123b49, array @0x123b4a
 *   cat 1 -> max @0x122e06, cur @0x122e07, array @0x122e08
 *   cat 2 -> max @0x120644, cur @0x120645, array @0x120646
 *   otro  -> 0, 0, NULL (inaccesible con la INVEN_CAT_TAB actual) */
static void inven_pick(int cat, unsigned char **max, unsigned char **cur,
                       unsigned char **arr)
{
    switch (cat) {
    case 0:
        *max = &inven_main_max_size;
        *cur = &inven_main_cur_size;
        *arr = &inven_main[0][0];
        break;
    case 1:
        *max = &inven_stuff_max_size;
        *cur = &inven_stuff_cur_size;
        *arr = &inven_stuff[0][0];
        break;
    case 2:
        *max = &inven_card_max_size;
        *cur = &inven_card_cur_size;
        *arr = &inven_card[0][0];
        break;
    default:
        *max = 0;
        *cur = 0;
        *arr = 0;
        break;
    }
}

/* searchItemFromInven @0x6295c (ELF, Thumb, verificado con capstone):
 *   cat = getItemInvenType(id); pick(max, array)
 *   r1 = (s8)*max; loop i = 0..: rec id (s16) == id -> return rec
 *   (itera MAX slots, incluidos los vacios); no encontrado -> NULL */
unsigned char *inven_search_item_from_inven(int id)
{
    unsigned char *max, *cur, *arr;
    inven_pick(inven_get_item_inven_type(id), &max, &cur, &arr);
    if (!arr)
        return 0;
    {
        unsigned char i;
        for (i = 0; (signed char)i < (signed char)*max; i++) {
            unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
            short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
            if (rid == (short)id)
                return rec;
        }
    }
    return 0;
}

/* checkFullInven @0x65074 (ELF, Thumb, verificado con capstone):
 *   cat = getItemInvenType(id); pick(max, cur, array)
 *   b5 = (s8)ITEM_DATA[id*9 + 5]      (pool GOT 0x792e0 @0x650c6)
 *   if (b5 == 0) {
 *       r0 = 2; if (cur != max) return 2
 *       num = getItemTotalNum(array, max, id)   (0x650ec; ligado a max,
 *               igual a cur por la guarda anterior)
 *       cnt = getItemTotalCount(array, max, id) (0x650f8)
 *       libre = 0x32*num - cnt                  (0x650fe..0x65102)
 *       if (libre < count) return 3 else return 2
 *   } else {
 *       if (cur + count > max) return 3 else return 2
 *   } */
int inven_check_full(int id, int count)
{
    unsigned char *max, *cur, *arr;
    signed char b5 = (signed char)ITEM_DATA[id * 9 + 5];
    int cap, used;

    inven_pick(inven_get_item_inven_type(id), &max, &cur, &arr);
    if (!max) {
        cap = 0;
        used = 0;
    } else {
        cap = (signed char)*max;
        used = (signed char)*cur;
    }
    if (b5 == 0) {
        int num, cnt, libre;
        if (used != cap)
            return 2;
        num = inven_get_item_total_num(arr, cap, id);
        cnt = inven_get_item_total_count(arr, cap, id);
        libre = 0x32 * num - cnt;
        if (libre < count)
            return 3;
        return 2;
    }
    if (used + count > cap)
        return 3;
    return 2;
}
