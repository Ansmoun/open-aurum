#include "inventory.h"
#include "item.h"
#include "gamedata.h"
#include "question.h"        /* question_sort_flag 0x10673c (u110) */
#include <string.h>          /* memcpy blx 0x1ad04 @0x62efa (u110) */
#include <stdlib.h>          /* malloc blx 0x1acb0 / free bl 0x6bfc4 (u137) */
#include "rng.h"             /* getRandom 0x6baf4 (bl @0x63abe, u142) */
#include <stdio.h>           /* sprintf blx 0x1ad34 @0x6356a (u143) */
#include <stddef.h>          /* ptrdiff_t (base de nombres + id*0x2d, u143) */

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

unsigned char inven_hook_byte_1101e1;   /* 0x1101e1 */

/* fn_627ae @0x627ae (ELF, Thumb, verificado con capstone): primer slot
 * con id (s16) < 0 en [0, max); -1 si no hay. */
int inven_find_empty(unsigned char *arr, int max)   /* exportada u106
                                                     * (searchEmptyIdx,
                                                     * bl 0x627ae
                                                     * @0x65588) */
{
    unsigned char i;
    for (i = 0; (signed char)i < max; i++) {
        unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
        if (rid < 0)
            return i;
    }
    return -1;
}

/* itemCountPlusIdx @0x65144 (ELF, Thumb, verificado con capstone): primer
 * slot con id == id y count (s16) <= 0x31 en [0, max); si no, fallback
 * fn_627ae @0x6516c con r0 = array base intacto (r0 no se toca en el
 * bucle del asm; busca en el MISMO array y tope, no en .bss adyacente
 * como decia el DESVIO 1 anterior, corregido contra el binario). */
int inven_item_count_plus_idx(unsigned char *arr, int max, int id)
{
    unsigned char i;
    for (i = 0; (signed char)i < max; i++) {
        unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
        if (rid == (short)id) {
            short cnt = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
            if (cnt <= 0x31)
                return i;
        }
    }
    return inven_find_empty(arr, max);
}

/* putItemToInven @0x65178 (ELF, Thumb, verificado con capstone). */
int inven_put_item(int id, int count, int param_2)
{
    unsigned char *maxp, *curp, *arr;
    unsigned char cur;
    unsigned short restante = 0;
    int max, cat, b5, total;

    if (id < 0)
        return 1;                       /* 0x65188..8c */
    cat = inven_get_item_inven_type(id);
    inven_pick(cat, &maxp, &curp, &arr);
    max = maxp ? (signed char)*maxp : 0;
    cur = curp ? *curp : 0;

    if (inven_check_full(id, count) != 2)   /* bl 0x65074 @0x651de; r4 = ret */
        return 3;                       /* 0x651e4..e8: solo puede ser 3 */

    if (id == 0x312)                    /* 0x651ea..f2 */
        inven_hook_byte_1101e1 = 1;     /* bl 0x4edcc(1) */

    b5 = (signed char)ITEM_DATA[id * 9 + 5];   /* 0x65202 */
    total = count;                      /* [sp] = count (0x65182) */
    if (b5 != 0) {
        /* camino no apilable 0x652a8..d2 */
        int idx = inven_find_empty(arr, max);      /* bl 0x627ae */
        unsigned char *rec;
        if (idx < 0)
            return 1;                   /* 0x652b0..b4 */
        rec = arr + idx * INVEN_RECORD_STRIDE;
        cur = (unsigned char)(cur + 1); /* 0x652be */
        item_set(rec, id, param_2);     /* bl 0x64230 @0x652c6 */
        rec[2] = (unsigned char)(count & 0xFF);        /* 0x652cc..d2 */
        rec[3] = (unsigned char)((count >> 8) & 0xFF);
    } else {
        /* camino apilable 0x65210..7c: r4 = count (u16) */
        restante = (unsigned short)count;
        for (;;) {
            int idx = inven_item_count_plus_idx(arr, max, id);
            unsigned char *rec;
            if (idx < 0)
                break;                  /* DESVIO 2: el asm leería arr[-0x6a] */
            rec = arr + idx * INVEN_RECORD_STRIDE;
            {
                short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
                if (rid >= 0) {
                    /* merge 0x65258..72 */
                    unsigned old = (unsigned)rec[2] | ((unsigned)rec[3] << 8);
                    unsigned sum = (restante + old) & 0xFFFFu;
                    rec[2] = (unsigned char)(sum & 0xFF);
                    rec[3] = (unsigned char)(sum >> 8);
                    if ((short)sum <= 0x31) {
                        restante = 0;
                        break;          /* 0x6530e */
                    }
                    restante = (unsigned short)((sum - 0x32) & 0xFFFF);
                    rec[2] = 0x32;
                    rec[3] = 0;
                } else {
                    /* slot vacio 0x65232..56 */
                    item_set(rec, id, param_2);    /* bl 0x64230 */
                    if (restante > 0x31) {
                        restante = (unsigned short)((restante - 0x32) & 0xFFFF);
                        rec[2] = 0x32;
                        rec[3] = 0;
                    } else {
                        rec[2] = (unsigned char)(restante & 0xFF);
                        rec[3] = (unsigned char)(restante >> 8);
                        restante = 0;
                    }
                    cur = (unsigned char)(cur + 1);    /* 0x65250 */
                }
            }
            if ((short)restante <= 0)      /* 0x65274 */
                break;
        }
        total = inven_get_item_total_count(arr, (signed char)cur, id);
    }

    if (b5 == 0 && (short)restante > 0) {
        /* 0x65290..a6: parcial — *cur NO se actualiza, el sobrante se pierde */
        if (total != 0) {
            inven_check_quest_item_num(id, total);
                                            /* r0 = id (adds r0,r6
                                             * @0x65298), r1 = total
                                             * (adds r1,r0 @0x6528c);
                                             * bl 0x63634 @0x6529a */
        }
        inven_reset_slot_sum_item_id(id);   /* bl 0x28548 @0x6529e (u113) */
        return 1;
    }
    /* bloque comun 0x652d4..304 */
    if (curp)
        *curp = cur;                    /* strb r7 @0x652ee */
    if (total != 0) {
        inven_check_quest_item_num(id, total);
                                            /* r0 = id (adds r0,r6
                                             * @0x652f6), r1 = total
                                             * (adds r1,r3 @0x652f8);
                                             * bl 0x63634 @0x652fa */
    }
    inven_reset_slot_sum_item_id(id);   /* bl 0x28548 @0x652fe (u113) */
    return 0;
}

/* removeItemFromInvenUseIdx @ELF 0x62f88..0x6300a (Thumb, verificado con
 * capstone + pdc/removeItemFromInvenUseIdx.c; port u108). push {r0,r1,r2,
 * r4-r7,lr} usado como aloca ([sp]=id, [sp,#4]=n, [sp,#8]=idx) y pop
 * {r1,r2,r3,r4-r7,pc} @0x6300a que los restaura.
 *   - idx < 0 (subs/blt @0x62f8e-90) o id < 0 (lsrs r4,r0,#0x1f; bne
 *     @0x62f92-4) -> return 0 @0x63008.
 *   - t = getItemInvenType(id) bl 0x62930 @0x62f96; switch @0x62f9a-b6:
 *     0 -> array = *(GOT 0x792e8) (ldr [pc,#0x64] @0x62fa6 -> W 0x1633c
 *     @0x6300c + pc 0x62fac; add r3,pc @0x62fa8); 1 -> *(GOT 0x7961c)
 *     (W 0x16664 @0x63014 + pc 0x62fb8 @0x62fb2-4); 2 -> *(GOT 0x79314)
 *     (W 0x16362 @0x63010 + pc 0x62fb2 @0x62fae-b0); otro -> return
 *     (id>>31) = 0 (r4 ya 0: id >= 0) @0x63004-6.
 *   - rec = array + idx*0x6a (muls @0x62fb6-8; ldr r3,[r3] @0x62fba).
 *   - rid = (s16)rec[0] (ldrsh @0x62fc0); rid != id -> return 0
 *     @0x62fc4-6.
 *   - b5 = (s8)ITEM_DATA[id*9 + 5] @0x62fc8-d6 (ldr r2,[pc,#0x4c] ->
 *     W 0x1630e @0x63018 + pc 0x62fd2 @0x62fce = GOT 0x792e0 ITEM_DATA;
 *     lsls id*8 + adds id = id*9; ldrsb [r2,#5]).
 *   - b5 == 0 (cmp r1,r0; bne @0x62fd8-da): cnt = (u16)rec[2] (ldrh
 *     @0x62fdc); r2 = (u16)(cnt - n) (ldr [sp,#4] @0x62fde; subs/lsls/
 *     lsrs @0x62fe0-4); strh @0x62fe6; (s16) (lsls/asrs @0x62fe8-a);
 *     > 0 -> sigue en 0x62ffa; si no -> rec[2] = 0 (strh r1, r1 = b5 = 0
 *     @0x62ff0) y CAE al removeCopyItem. b5 != 0 -> removeCopyItem.
 *   - removeCopyItem(id, idx) bl 0x62d60 @0x62ff6 (adds r0,r5 @0x62ff2;
 *     adds r1,r6 @0x62ff4) — u110 REAL inven_remove_copy_item.
 *   - resetSlotSumItemId(rid) bl 0x28548 @0x62ffc (adds r0,r7 @0x62ffa;
 *     rid = (s16)rec[0] ORIGINAL) — u113 REAL inven_reset_slot_sum_item_id.
 *   - return 1 @0x63000. El asm NO toca cur del inventario (verificado:
 *     ninguna strb a los slots cur en 0x62f88..0x6300a). */
int inven_remove_item_use_idx(int id, int n, int idx)
{
    unsigned char *arr;
    unsigned char *rec;
    short rid;
    signed char b5;

    if (idx < 0 || id < 0)              /* @0x62f8e-94 */
        return 0;                       /* @0x63008 */
    switch (inven_get_item_inven_type(id)) {    /* bl 0x62930 @0x62f96 */
    case 0:
        arr = &inven_main[0][0];        /* *(GOT 0x792e8) @0x62fa6-ba */
        break;
    case 1:
        arr = &inven_stuff[0][0];       /* *(GOT 0x7961c) @0x62fb2-ba */
        break;
    case 2:
        arr = &inven_card[0][0];        /* *(GOT 0x79314) @0x62fae-ba */
        break;
    default:
        return 0;                       /* @0x63004-6 */
    }
    rec = arr + (unsigned)idx * INVEN_RECORD_STRIDE;    /* @0x62fb6-c2 */
    rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
                                            /* ldrsh @0x62fc0 */
    if (rid != (short)id)               /* cmp/bne @0x62fc4-6 */
        return 0;
    b5 = (signed char)ITEM_DATA[id * 9 + 5];    /* ldrsb @0x62fd6 */
    if (b5 == 0) {                      /* @0x62fd8-da */
        short cnt = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
                                            /* ldrh @0x62fdc */
        short rest = (short)((unsigned)(cnt - n) & 0xFFFFu);
                                            /* subs/lsls/lsrs @0x62fe0-4 */
        rec[2] = (unsigned char)(rest & 0xFF);      /* strh @0x62fe6 */
        rec[3] = (unsigned char)((rest >> 8) & 0xFF);
        if (rest <= 0) {                /* cmp/bgt @0x62fec-ee */
            rec[2] = 0;                 /* strh r1 (=0) @0x62ff0 */
            rec[3] = 0;
            inven_remove_copy_item(id, idx);    /* bl 0x62d60 @0x62ff6 */
        }
    } else {
        inven_remove_copy_item(id, idx);        /* bl 0x62d60 @0x62ff6 */
    }
    inven_reset_slot_sum_item_id(rid);  /* bl 0x28548 @0x62ffc (u113) */
    return 1;                           /* @0x63000 */
}

/* searchItemIdx @ELF 0x62784..0x627ae (Thumb, verificado con capstone;
 * port u109). push {r4,r5,lr}. r3 = 0 @0x62786; head @0x6279e-a4:
 * r4 = (s8)r3, cmp r4,r1 (r1 = max s8) blt cuerpo; agotado -> r3 = -1
 * @0x627a6. Cuerpo @0x6278a-96: r4 = r0 + 0x6a; r4 -= 0x6a (rec = arr +
 * i*0x6a en dos pasos); rid = (s16)rec[0] (ldrsh [r4,r5], r5 = 0
 * @0x62790-2); cmp r4,r2 (r2 = id) beq -> found @0x627a8; i = (u8)(i+1)
 * @0x62798-c. Retorno (s8) @0x627a8-ac. */
int inven_search_item_idx(const unsigned char *arr, int max, int id)
{
    int i;

    for (i = 0; (signed char)i < (signed char)max; i++) {
        const unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));

        if (rid == (short)id)
            return i;                   /* @0x627a8-ac */
    }
    return -1;                          /* @0x627a6 */
}

/* removeItemFromInven @ELF 0x6301c..0x630b0 (Thumb, verificado con
 * capstone + pdc/removeItemFromInven.c; port u109). push {r0,r1,r2,
 * r4-r7,lr} como aloca ([sp]=id, [sp,#4]=n, [sp,#8]=idx residual), pop
 * {r1,r2,r3,r4-r7,pc} @0x630b0 restaura; retorno r0 = r7.
 *   - id < 0 (cmp r0,r7; blt @0x63028-2a) -> return 0 @0x630ae (r7 = 0
 *     @0x63020).
 *   - t = getItemInvenType(id) bl 0x62930 @0x6302c (r0 = id intacto);
 *     switch @0x63030-6: MAX = *(u8*)*(GOT) (ldrb [r3] @0x63040/4a/54:
 *     el ldrb cae en el START/max_size, NO en cur) y array = *(GOT):
 *     0 -> max *(GOT 0x792f8 = 0x123b48) (ldr [pc,#0x78] @0x6303c -> W
 *     0xfffff444 @0x630b8 + base r4 = W 0x16e8c @0x630b4 + pc 0x63028
 *     @0x63024 = GOT base 0x79eb4), array *(GOT 0x792e8) (W 0xfffff434
 *     @0x630bc @0x63042); 1 -> max *(GOT 0x794a8 = 0x122e06) (W
 *     0xfffff5f4 @0x630c0 @0x63046), array *(GOT 0x7961c) (W 0xfffff768
 *     @0x630c4 @0x6304c); 2 -> max *(GOT 0x79310 = 0x120644) (W
 *     0xfffff45c @0x630c8 @0x63050), array *(GOT 0x79314) (W 0xfffff460
 *     @0x630cc @0x63056); otro -> return 0 @0x6303a-ae.
 *   - max = (s8)MAX (lsls/asrs @0x6305a-c); e = searchItemIdx(array,
 *     max, id) bl 0x62784 @0x63062 (r0 = array @0x6305e, r1 = max,
 *     r2 = id @0x63060); e < 0 (cmp r0,r7; blt @0x6306a-c) -> 0.
 *   - b5 = (s8)ITEM_DATA[id*9 + 5] @0x6306e-7a (ldr [pc,#0x60] ->
 *     W 0xfffff42c @0x630d0 = GOT 0x792e0; lsls id*8 + adds id @0x63072-4;
 *     ldrsb [r3,#5] @0x63078-a).
 *   - b5 != 0 (cmp r2,r7; bne @0x6307c-e) -> removeCopyItem(id) bl
 *     0x62d60 @0x630a8 (adds r0,r5 @0x630a6; r1 = e residual) y r7 = 1
 *     @0x630ac -> return 1.
 *   - b5 == 0: rec = array + e*0x6a (muls @0x63080-4); cnt = (u16)rec[2]
 *     ldrh @0x63086; n = [sp,#4] @0x63088; r7 = 1 YA @0x6308a; rec[2] =
 *     (u16)(cnt - n) (subs/lsls/lsrs/strh @0x6308c-92); (s16) > 0 ->
 *     return 1 @0x63098-ae; si no -> rec[2] = 0 (strh r2, r2 = b5 = 0
 *     @0x6309c) + removeCopyItem(id) bl 0x62d60 @0x630a0 -> return 1.
 *   - removeCopyItem(id, e) @0x62d60 — u110 REAL inven_remove_copy_item
 *     (r1 = e residual del asm, mismo valor).
 *   - El asm NO toca cur (verificado 0x6301c..0x630b0). */
int inven_remove_item(int id, int n)
{
    unsigned char *arr;
    unsigned char max;
    int e;
    signed char b5;

    if (id < 0)                         /* @0x63028-2a */
        return 0;                       /* r7 = 0 @0x63020 */
    switch (inven_get_item_inven_type(id)) {    /* bl 0x62930 @0x6302c */
    case 0:
        max = inven_main_max_size;      /* *(GOT 0x792f8) @0x6303c-40 */
        arr = &inven_main[0][0];        /* *(GOT 0x792e8) @0x63042-58 */
        break;
    case 1:
        max = inven_stuff_max_size;     /* *(GOT 0x794a8) @0x63046-4a */
        arr = &inven_stuff[0][0];       /* *(GOT 0x7961c) @0x6304c-58 */
        break;
    case 2:
        max = inven_card_max_size;      /* *(GOT 0x79310) @0x63050-4 */
        arr = &inven_card[0][0];        /* *(GOT 0x79314) @0x63056-58 */
        break;
    default:
        return 0;                       /* @0x6303a-ae */
    }
    e = inven_search_item_idx(arr, (signed char)max, id);
                                            /* bl 0x62784 @0x63062 */
    if (e < 0)                          /* cmp/blt @0x6306a-c */
        return 0;
    b5 = (signed char)ITEM_DATA[id * 9 + 5];    /* ldrsb @0x6307a */
    if (b5 != 0) {                      /* cmp/bne @0x6307c-e */
        inven_remove_copy_item(id, e);  /* bl 0x62d60 @0x630a8 */
        return 1;                       /* movs r7,#1 @0x630ac */
    }
    {
        unsigned char *rec = arr + (unsigned)e * INVEN_RECORD_STRIDE;
        short cnt = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
        short rest = (short)((unsigned)(cnt - n) & 0xFFFFu);
                                            /* @0x63086-92 */
        rec[2] = (unsigned char)(rest & 0xFF);      /* strh @0x63092 */
        rec[3] = (unsigned char)((rest >> 8) & 0xFF);
        if (rest <= 0) {                /* cmp/bgt @0x63098-a */
            rec[2] = 0;                 /* strh r2 (=0) @0x6309c */
            rec[3] = 0;
            inven_remove_copy_item(id, e);      /* bl 0x62d60 @0x630a0 */
        }
    }
    return 1;                           /* r7 = 1 @0x6308a */
}

/* Tab de copias de items de la tienda @0x10ff9e (GOT 0x795c4 -> W
 * 0xfffff710 @0x62f80 resuelto con PT_LOAD: *(GOT) = 0x10ff9e; 8
 * records de 0xa: +0 tipo (0/1/2), +2 s16 slot index; .bss -> ceros). */
unsigned char inven_copy_tab[0x50];

/* removeCopyItem @ELF 0x62d60..0x62f5c (Thumb, verificado con capstone
 * + pdc/removeCopyItem.c; port u110). push {r4-r7,lr}; sub sp,#0x1c.
 * r7 = id, r6 = idx @0x62d64-6; t = getItemInvenType(id) bl 0x62930
 * @0x62d68 (r0 = id intacto); GOT base r4 = W 0x17140 @0x62f60 + pc
 * 0x62d74 @0x62d70 = 0x79eb4. cur = *(u8*)*(GOT cur del cat) (cat0:
 * ldr [pc,#0x1e0] @0x62d80 -> W 0xfffff430 @0x62f64 = GOT 0x792e4 ->
 * 0x123b49; cat1: W 0xfffff5f8 @0x62f6c = GOT 0x794ac -> 0x122e07;
 * cat2: W 0xfffff5fc @0x62f74 = GOT 0x794b0 -> 0x120645; ldrb [r3]
 * @0x62d84/8e/98); array = *(GOT 0x792e8/0x7961c/0x79314) (W
 * 0xfffff434/0xfffff768/0xfffff460 @0x62f68/70/78) -> [sp,#4]; t otro
 * -> return @0x62d7e-f5a.
 *   - id == 0x312 (ldr [pc,#0x1d4] @0x62da6 -> W 0x312 @0x62f7c) ->
 *     setAutoLootState(0) bl 0x4edcc @0x62dac-ae (movs r0,#0 @0x62dac)
 *     -> byte 0x1101e1 = 0 (mismo patron que inven_put_item bl
 *     0x4edcc(1) @0x651ea-f2).
 *   - FASE 1 tab @0x62db2-e0c (tres copias cat 0/1/2 @0x62db6/62de4/
 *     62e2e): tab = *(GOT 0x795c4) = 0x10ff9e (W 0xfffff710 @0x62f80
 *     @0x62db6); for (r3 = tab; r3 != tab + 0x50; r3 += 0xa): (s8)r3[0]
 *     == t (cmp @0x62dc6/df4/e3e) && (s16)r3[2] >= 0 (ldrsh [r3,#2]
 *     @0x62dcc/dfa/e44; blt) && == idx (cmp r2,r6 @0x62dd2/dfc/e4a) ->
 *     r3[2..3] = 0xffff (strh r1 = -1 [r3,#2] @0x62dd6/e04/e4e; movs
 *     r1,#1 + rsbs r1,r1,#0 @0x62db8-ba).
 *   - FASE 2 compactar @0x62e0c-10: [sp,#0xc] = array + idx*0x6a (muls
 *     @0x62e0c-e; ldr [sp,#4] @0x62e10); [sp,#0x10] = (s8)cur (lsls/
 *     asrs @0x62e18-e); [sp] = idx+1 @0x62e1c-22; [sp,#0x14] = (s8)cur-1
 *     @0x62e20-4; r7 = 0 @0x62e26. Head @0x62f08-10: while ((s16)([sp]-1)
 *     < (s8)cur-1) (ldr [sp]; subs #1; cmp [sp,#0x14]; blt @0x62e58):
 *     FASE 2 tab (cat 0 @0x62e5c-88, cat 1 @0x62e8e-ba, cat 2 @0x62ec0-ee):
 *     (s8)r3[0] == t && (s16)r3[2] >= 0 && == [sp] (el slot siguiente)
 *     -> r3[2] = (s16)(r7 + idx) (adds r1,r7,r6 @0x62e5e-60; mov ip;
 *     strh ip @0x62e7e-80); memcpy([sp,#0xc], [sp,#0xc]+0x6a, 0x6a) blx
 *     0x1ad04 @0x62efa (dst = [sp,#0xc] @0x62eec-f2; src = +0x6a
 *     @0x62ef4-6); [sp,#0xc] += 0x6a @0x62ef8; r7 = (u16)(r7+1)
 *     @0x62ef0-f02; [sp] += 1 @0x62efe-f06.
 *   - Cola @0x62f12-22: si (s8)cur > 0 (ldr [sp,#0x10]; cmp; ble
 *     @0x62f14-6) -> *(u16*)(array + (cur-1)*0x6a) = 0xffff (muls r2 =
 *     [sp,#0x14] * 0x6a @0x62f18-1a; strh r2 = -1 [r3,r7] @0x62f22).
 *   - cur = (u8)(cur-1) @0x62f24-2c; store al cur del cat (switch: cat0
 *     W 0xfffff430 @0x62f64 @0x62f38-42; cat1 0x794ac; cat2 0x794b0;
 *     strb @0x62f44).
 *   - cat == 0: flag = *(u8*)*(GOT 0x7934c -> 0x10673c) (W 0xfffff498
 *     @0x62f84 @0x62f4a-c); != 0 -> sortInventory(0) bl 0x629d8
 *     @0x62f54-6 — SIN port real (hook Shop sort_inventory en el juego
 *     de la venta, shop.c:2063); no-op PENDIENTE aqui.
 *   - return (add sp,#0x1c; pop @0x62f5a-c). */
void inven_remove_copy_item(int id, int idx)
{
    unsigned char *arr;
    unsigned char cur;
    int t = inven_get_item_inven_type(id);      /* bl 0x62930 @0x62d68 */
    int shift, i;

    switch (t) {                        /* @0x62d72-d8 */
    case 0:
        cur = inven_main_cur_size;      /* *(GOT 0x792e4) @0x62d80-6 */
        arr = &inven_main[0][0];        /* *(GOT 0x792e8) @0x62d88-a2 */
        break;
    case 1:
        cur = inven_stuff_cur_size;     /* *(GOT 0x794ac) @0x62d8c-96 */
        arr = &inven_stuff[0][0];       /* *(GOT 0x7961c) @0x62d94-a2 */
        break;
    case 2:
        cur = inven_card_cur_size;      /* *(GOT 0x794b0) @0x62d98-a0 */
        arr = &inven_card[0][0];        /* *(GOT 0x79314) @0x62da0-a2 */
        break;
    default:
        return;                         /* @0x62d7e-f5a */
    }
    if (id == 0x312) {                  /* cmp r7,r3 @0x62da8-aa */
        inven_hook_byte_1101e1 = 0;     /* bl 0x4edcc(0) @0x62dac-ae */
    }
    {
        int j;

        for (j = 0; j < 8; j++) {       /* fase 1: r3 += 0xa hasta +0x50 */
            unsigned char *rec = inven_copy_tab + j * 0xa;
            short slot = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));

            if ((signed char)rec[0] == t && slot >= 0 &&
                slot == (short)idx) {
                rec[2] = 0xff;          /* strh -1 @0x62dd6/e04/e4e */
                rec[3] = 0xff;
            }
        }
    }
    for (i = idx, shift = 0; i < (signed char)cur - 1; i++) {
                                            /* head @0x62f08-10 */
        int j;

        for (j = 0; j < 8; j++) {       /* fase 2 tab @0x62e5c-ee */
            unsigned char *rec = inven_copy_tab + j * 0xa;
            short slot = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));

            if ((signed char)rec[0] == t && slot >= 0 &&
                slot == (short)(i + 1)) {
                short nv = (short)(shift + idx);
                                            /* adds r1,r7,r6 @0x62e5e */

                rec[2] = (unsigned char)(nv & 0xFF);
                rec[3] = (unsigned char)((nv >> 8) & 0xFF);
            }
        }
        memcpy(arr + (size_t)(idx + shift) * INVEN_RECORD_STRIDE,
               arr + (size_t)(idx + shift + 1) * INVEN_RECORD_STRIDE,
               INVEN_RECORD_STRIDE);    /* blx 0x1ad04 @0x62efa */
        shift = (unsigned short)(shift + 1);    /* @0x62ef0-f02 */
    }
    if ((signed char)cur > 0) {         /* @0x62f14-6 */
        unsigned char *last = arr +
            (size_t)((signed char)cur - 1) * INVEN_RECORD_STRIDE;

        last[0] = 0xff;                 /* strh -1 @0x62f22 */
        last[1] = 0xff;
    }
    cur = (unsigned char)(cur - 1);     /* @0x62f24-2c */
    switch (t) {                        /* @0x62f2c-44 */
    case 0:
        inven_main_cur_size = cur;      /* strb @0x62f44 */
        break;
    case 1:
        inven_stuff_cur_size = cur;
        break;
    case 2:
        inven_card_cur_size = cur;
        break;
    }
    if (t == 0 && question_sort_flag != 0) {
                                            /* ldrb [0x10673c] @0x62f4e-52 */
        inven_sort_inventory(0);            /* movs r0,#0 @0x62f54;
                                             * bl 0x629d8 @0x62f56 */
    }
}

/* ---- sortInventory @0x629d8 (u111) -------------------------------- */

unsigned char inven_unk_11ebc3_cur;     /* 0x11ebc3 */
unsigned char inven_unk_11ebc4[64][INVEN_RECORD_STRIDE];      /* 0x11ebc4 */
unsigned char inven_unk_11e731_cur;     /* 0x11e731 */
unsigned char inven_unk_11e732[3][INVEN_RECORD_STRIDE];       /* 0x11e732 */

unsigned short inven_sort_tab_11c9dc[3];      /* 0x11c9dc */
unsigned short inven_sort_tab_11c9e2[64];     /* 0x11c9e2 */
unsigned short inven_sort_tab_11ca62[96];     /* 0x11ca62 */
unsigned short inven_sort_tab_11cb22[32];     /* 0x11cb22 */

/* Despacho verificado contra la tabla uhi @0x629ea (6 entradas, helper
 * __gnu_thumb1_case_uhi @0x6e9a4: target = 0x629eb + 2*off):
 *   0 -> 0x62a4e, 1 -> 0x62a38, 2 -> 0x62a22, 3 -> 0x62a0c,
 *   4 -> 0x62d5a (salida, no hace nada), 5 -> 0x629f6.
 * GOT base r3 = add r3,pc @0x629de (pc = insn+4 = 0x629e2) + W 0x174d2
 * @0x62cfc = 0x629e2 + 0x174d2 = 0x79eb4.
 * Literales por caso (W @pool 0x62cfc-0x62d3b):
 *   c0: cur W 0xfffff430 @0x62d20 -> GOT 0x792e4 -> 0x123b49; temp W
 *       0xfffffeb8 @0x62d24 -> GOT 0x79d6c -> 0x11cb62; arr W 0xfffff434
 *       @0x62d28 -> GOT 0x792e8 -> 0x123b4a; inner r1 = 1 @0x62ad2,
 *       umbral cmp #0 @0x62aea; pares [r3,#2]/[r3,#4].
 *   c1: cur W 0xfffff5f8 @0x62d18 -> GOT 0x794ac -> 0x122e07; temp W
 *       0xfffffeb4 @0x62d1c -> GOT 0x79d68 -> 0x11cb22; arr W 0xfffff768
 *       @0x62d2c -> GOT 0x7961c -> 0x122e08; inner r1 = 2 @0x62b5c,
 *       umbral cmp #1 @0x62b74; pares [r3,#4]/[r3,#6].
 *   c2: cur W 0xfffff5fc @0x62d10 -> GOT 0x794b0 -> 0x120645; temp W
 *       0xfffffeb0 @0x62d14 -> GOT 0x79d64 -> 0x11ca62; arr W 0xfffff460
 *       @0x62d30 -> GOT 0x79314 -> 0x120646; inner r1 = 2 @0x62be8,
 *       umbral cmp #1 @0x62c00.
 *   c3: cur W 0xfffff9d8 @0x62d08 -> GOT 0x7988c -> 0x11ebc3; temp W
 *       0xfffffeac @0x62d0c -> GOT 0x79d60 -> 0x11c9e2; arr W 0xfffff8c8
 *       @0x62d34 -> GOT 0x7977c -> 0x11ebc4; inner r1 = 2 @0x62c72,
 *       umbral cmp #1 @0x62c8a.
 *   c5: cur W 0xfffffccc @0x62d00 -> GOT 0x79b80 -> 0x11e731; temp W
 *       0xfffffea8 @0x62d04 -> GOT 0x79d5c -> 0x11c9dc; arr W 0xfffffcd4
 *       @0x62d38 -> GOT 0x79b88 -> 0x11e732; inner r1 = 2 @0x62d3e,
 *       umbral cmp #1 @0x62d56.
 * INIT @0x62a64-74 (x6): for r1 = 0; (s16)r1 < (s8)cur; strh r1, r1 =
 * (u16)(r1+1), r0 += 2. Bubble @0x62a76-ec (c0) / @0x62b02-78 (c1) /
 * @0x62b8c-c04 (c2) / @0x62c18-8e (c3) / @0x62ca2-d5a (c5): outer r2 =
 * (u16)((s8)cur - 1) @0x62a76-7a; head @0x62ae6-ec: (s16)r2 > umbral ->
 * [sp,#4] = (s16)r2 @0x62ad4 (limit), r5 = 0, r1 = inner; cuerpo:
 * i = (u16)temp[r1] (ldrh [r3,pairOff]), j = (u16)temp[r1+1]; id_i =
 * (s16)arr[(s16)i*0x6a] (muls 0x6a @0x62a9c; ldrsh [r6,r7] @0x62aaa);
 * id_j igual; cmp id_i,id_j; ble skip @0x62ab4; swap strh [r3,pairOff]
 * = j, [r3,pairOff+2] = i @0x62ac2-4; r1 = (u16)(r1+1) @0x62ac6-8;
 * r5 += 2 @0x62acc; hasta (s16)r1 == limit @0x62adc-e; outer = (u16)
 * (outer-1) @0x62ae0-4. Los records NO se mueven: solo la tabla. */
void inven_sort_inventory(int a)
{
    const unsigned char *curp;
    unsigned char *arr;
    unsigned short *temp;
    int inner, thresh;
    int cur, i, outer, r1;

    if ((unsigned)a > 5u)               /* cmp #5; bls @0x629e0-2 */
        return;                         /* b 0x62d5a @0x629e4 */
    switch (a) {                        /* tabla uhi @0x629ea */
    case 0:
        curp = &inven_main_cur_size;    /* *(GOT 0x792e4) @0x62a4e-52 */
        arr = &inven_main[0][0];        /* *(GOT 0x792e8) @0x62a88 */
        temp = question_sort_tab;       /* *(GOT 0x79d6c) = 0x11cb62 */
        inner = 1;                      /* movs r1,#1 @0x62ad2 */
        thresh = 0;                     /* cmp #0 @0x62aea; pairoff =
                                         * 2*inner = 2: ldrh [r3,#2]/
                                         * [r3,#4] @0x62a84-6 */
        break;
    case 1:
        curp = &inven_stuff_cur_size;   /* *(GOT 0x794ac) @0x62a38-3c */
        arr = &inven_stuff[0][0];       /* *(GOT 0x7961c) @0x62b18 */
        temp = inven_sort_tab_11cb22;   /* *(GOT 0x79d68) = 0x11cb22 */
        inner = 2;                      /* movs r1,#2 @0x62b5c */
        thresh = 1;                     /* cmp #1 @0x62b74 */
        break;
    case 2:
        curp = &inven_card_cur_size;    /* *(GOT 0x794b0) @0x62a22-6 */
        arr = &inven_card[0][0];        /* *(GOT 0x79314) @0x62b9e */
        temp = inven_sort_tab_11ca62;   /* *(GOT 0x79d64) = 0x11ca62 */
        inner = 2;                      /* movs r1,#2 @0x62be8 */
        thresh = 1;                     /* cmp #1 @0x62c00 */
        break;
    case 3:
        curp = &inven_unk_11ebc3_cur;   /* *(GOT 0x7988c) @0x62a0c-10 */
        arr = &inven_unk_11ebc4[0][0];  /* *(GOT 0x7977c) @0x62c2e */
        temp = inven_sort_tab_11c9e2;   /* *(GOT 0x79d60) = 0x11c9e2 */
        inner = 2;                      /* movs r1,#2 @0x62c72 */
        thresh = 1;                     /* cmp #1 @0x62c8a */
        break;
    case 4:
        return;                         /* tabla uhi caso 4 -> 0x62d5a */
    default:                            /* case 5 */
        curp = &inven_unk_11e731_cur;   /* *(GOT 0x79b80) @0x629f6-fa */
        arr = &inven_unk_11e732[0][0];  /* *(GOT 0x79b88) @0x62cb4 */
        temp = inven_sort_tab_11c9dc;   /* *(GOT 0x79d5c) = 0x11c9dc */
        inner = 2;                      /* movs r1,#2 @0x62d3e */
        thresh = 1;                     /* cmp #1 @0x62d56 */
        break;
    }
    cur = (signed char)*curp;           /* ldrb/lsls/asrs @0x62a00-8 */
    for (i = 0; (short)i < cur; i++)    /* INIT @0x62a64-74 (x6) */
        temp[i] = (unsigned short)i;    /* strh r1,[r0] @0x62a64 */
    outer = (unsigned short)(cur - 1);  /* subs/u16 @0x62a76-7a */
    while ((short)outer > thresh) {     /* head @0x62ae6-ec (x6) */
        int limit = (short)outer;       /* str [sp,#4] @0x62ad4 */
        int off = 0;                    /* r5 = 0 @0x62ad0 */

        r1 = inner;                     /* r3 = temp + r5; r5 = 2*(r1
                                         * - inner): [r3,pairoff] =
                                         * temp[r1] (pairoff = 2*inner) */
        while ((short)r1 != limit) {    /* @0x62ad6-e (x6) */
            unsigned ti = temp[r1];     /* ldrh [r3,pairoff] */
            unsigned tj = temp[r1 + 1]; /* ldrh [r3,pairoff+2] */
            const unsigned char *rec_i = arr + (size_t)(int)(short)ti *
                                        INVEN_RECORD_STRIDE;
            const unsigned char *rec_j = arr + (size_t)(int)(short)tj *
                                        INVEN_RECORD_STRIDE;
            short id_i = (short)(rec_i[0] | (rec_i[1] << 8));
            short id_j = (short)(rec_j[0] | (rec_j[1] << 8));

            if (id_i > id_j) {          /* cmp/ble @0x62ab2-4 */
                temp[r1] = (unsigned short)tj;
                temp[r1 + 1] = (unsigned short)ti;
                                            /* strh swap @0x62ac2-4 */
            }
            r1 = (unsigned short)(r1 + 1);      /* @0x62ac6-8 */
            off += 2;                   /* adds r5,#2 @0x62acc */
        }
        outer = (unsigned short)(outer - 1);    /* @0x62ae0-4 */
    }
}

/* ---- checkQuestItemNum @0x63634 (u112) ---------------------------- */

/* Tabla quest-item @0xcb820 (.data, leida del binario con PT_LOAD; 38
 * records de 6 bytes: +0 qidx (s16) indice en questTypeTable, +2 item
 * id (s16), +4 req (s16)). El scan del asm recorre r2 = 0..0xe4 paso 6
 * @0x6369a-a4 (cmp #0xe4). */
static const short QUEST_ITEM_TAB[38][3] = {
    {9, 728, 1}, {16, 729, 1}, {35, 734, 1}, {46, 735, 1},
    {48, 736, 1}, {50, 737, 1}, {51, 739, 30}, {101, 731, 1},
    {102, 731, 1}, {103, 731, 1}, {104, 732, 20}, {106, 733, 1},
    {111, 723, 20}, {112, 741, 1}, {113, 720, 20}, {114, 742, 1},
    {115, 743, 1}, {116, 744, 30}, {117, 745, 10}, {118, 746, 1},
    {120, 747, 1}, {122, 748, 20}, {125, 749, 1}, {132, 750, 15},
    {135, 751, 1}, {138, 752, 15}, {140, 753, 15}, {141, 754, 1},
    {142, 755, 1}, {143, 756, 1}, {144, 757, 1}, {145, 757, 1},
    {146, 757, 1}, {147, 757, 1}, {148, 757, 1}, {149, 757, 1},
    {150, 757, 1}, {151, 757, 1},
};

/* Globals del toast de quest (referenciados tambien por reward.c via
 * RewardEnv; aqui storage canonico para el port en solitario):
 * 0x110af6 flag u8 (GOT 0x79d74), 0x110af8 activo u16 (GOT 0x79808),
 * 0x110afa count u16 (GOT 0x79814), 0x110afc quest u16 (GOT 0x79810),
 * 0x110afe timer u16 (GOT 0x79a34). 0x10ea54 (GOT 0x79734) es un u16
 * de estado de popup; Shop lleva una copia (g_10ea54) PREGUNTA ref:
 * rayapp.c para unificar el storage con el wiring del juego. */
unsigned char quest_toast_flag_110af6;  /* 0x110af6 */
unsigned short quest_toast_active_110af8;       /* 0x110af8 */
unsigned short quest_toast_count_110afa;        /* 0x110afa */
unsigned short quest_toast_quest_110afc;        /* 0x110afc */
unsigned short quest_toast_timer_110afe;        /* 0x110afe */
unsigned short inven_hook_10ea54;       /* 0x10ea54 */

/* questTypeTable @0x110dae (GOT 0x7949c; s16 x 167 = 0xa7; .bss ->
 * ceros). rayapp.c mantiene SU PROPIA copia estatica (g_quest_type_tab)
 * para el wiring del juego; PREGUNTA ref: rayapp.c si se unifica. */
short inven_quest_type_tab[0xa7];

/* checkQuestItemNum @ELF 0x63634..0x636e2 (Thumb, verificado con
 * capstone; port u112; SUBSISTEMAS lo marcaba PORTADA en entrada
 * stale, sin cuerpo real en inventory.c). push {r4-r7,lr}; sub
 * sp,#0x14. GOT base r4 = add r4,pc @0x6363c (pc = 0x63640) + W
 * 0x16874 @0x636e4 = 0x79eb4. Scan @0x63642-a4: r3 = indice, r2 =
 * offset byte 0..0xe4 paso 6 (38 records de 6 en la tabla @0xcb820,
 * r5 = *(GOT 0x79818) = 0xcb820 @0x63638-40): item = (s16)rec[2]
 * (ldrsh [r5,#2] @0x6364e); item != id (r0 = [sp,#4]) -> siguiente
 * (bne @0x63654); qv = (s16)questTypeTable[(s16)rec[0]] (ldrsh [r5]
 * @0x6365e; lsls #1 + ldrsh en 0x110dae @0x63662-4); qv != 2 ->
 * siguiente (cmp/bne @0x63666-8); req = (s16)rec[4] (ldrsh [r5,#4]
 * @0x6366c); count (r1) > req -> siguiente (cmp/bgt @0x6366e-70).
 * MATCH @0x63672-8a (UNO solo: el match salta a 0x636a6):
 *   *0x110af8 = qv (strh r6 @0x63678; r2 = *(GOT 0x79808) @0x63672-6);
 *   *0x110afe = 0x14 (strh r0 @0x6367e; r0 = 0x14 @0x63674; r2 = *(GOT
 *   0x79a34) @0x6367a-c); *0x110afc = r3 (strh @0x63684; r2 = *(GOT
 *   0x79810) @0x63680-2); *0x110afa = count (strh r1 @0x6368a; r3 =
 *   *(GOT 0x79814) @0x63686-8).
 *   count >= req (cmp/blt @0x6368c-e) -> questEmoticonCheck bl
 *   0x24e74 @0x63694 con r0 = *(GOT 0x79420) = 0x116508 (EventEnv
 *   board), r1 = count, r2/r3 residuales (ptrs 0x110afc/0x110afa) -
 *   SIN port directo aqui (requiere EventEnv+QuestEmoticonEnv; el
 *   port real vive en questemoti.c y se invoca via hooks de
 *   zone.c/quest.c): PENDIENTE (no-op).
 * Cola @0x636a6-e0 (SIEMPRE, con o sin match): st = (u16)*0x10ea54
 * (r3 = *(GOT 0x79734) @0x636a6-8; ldrh @0x636aa); si (u16)(st - 0x17)
 * <= 1 (subs/lsls/lsrs/cmp/bls @0x636ac-b4; estados 0x17/0x18) O
 * *(u8*)0x110af6 != 0 (r3 = *(GOT 0x79d74) @0x636b6-8; ldrb/cmp/beq
 * @0x636ba-e): si (s16)*0x110afe > 0 (r3 = *(GOT 0x79a34) @0x636c0-2;
 * ldrsh/cmp/ble @0x636c4-ca) -> *0x110afe = 0xffff (movs/rsbs/strh
 * @0x636cc-d0); si *(u8*)0x110af6 != 0 (ldrb/cmp/beq @0x636d6-e0) ->
 * *0x110af6 = 0 (strb @0x636de).
 * Callers: inven_put_item bl @0x6529a y @0x652fa (r0 = id, r1 =
 * total). */
void inven_check_quest_item_num(int id, int count)
{
    int i;

    for (i = 0; i < 38; i++) {          /* r2 = 0..0xe4 paso 6 */
        short item = QUEST_ITEM_TAB[i][1];      /* ldrsh [r5,#2] */
        short qidx = QUEST_ITEM_TAB[i][0];      /* ldrsh [r5] */
        short req = QUEST_ITEM_TAB[i][2];       /* ldrsh [r5,#4] */
        short qv;

        if (item != (short)id)          /* cmp r7,r0 @0x63652-4 */
            continue;
        qv = inven_quest_type_tab[qidx];        /* ldrsh @0x63662-4 */
        if (qv != 2)                    /* cmp #2 @0x63666-8 */
            continue;
        if (count > req)                /* cmp r1,r5 @0x6366e-70 */
            continue;
        quest_toast_active_110af8 = (unsigned short)qv;
                                            /* strh r6 @0x63678 */
        quest_toast_timer_110afe = 0x14;        /* strh r0 @0x6367e */
        quest_toast_quest_110afc = (unsigned short)i;
                                            /* strh r3 @0x63684 */
        quest_toast_count_110afa = (unsigned short)(short)count;
                                            /* strh r1 @0x6368a */
        if (count >= req) {             /* cmp/blt @0x6368c-e */
            /* bl 0x24e74 @0x63694 - questEmoticonCheck PENDIENTE
             * (no-op; r0 = EventEnv 0x116508) */
        }
        break;                          /* b 0x636a6 @0x63698 */
    }
    {                                   /* cola @0x636a6-e0 */
        unsigned short st = inven_hook_10ea54;  /* ldrh @0x636aa */

        if ((unsigned short)(st - 0x17) <= 1u ||
            quest_toast_flag_110af6 != 0) {
            if ((short)quest_toast_timer_110afe > 0)
                quest_toast_timer_110afe = 0xFFFFu;
                                            /* rsbs/strh @0x636cc-d0 */
            if (quest_toast_flag_110af6 != 0)
                quest_toast_flag_110af6 = 0;    /* strb @0x636de */
        }
    }
}

/* ---- resetSlotSum @0x284cc + resetSlotSumItemId @0x28548 (u113) ---- */

/* resetSlotSum @ELF 0x284cc..0x28528 (Thumb, verificado con capstone;
 * port u113; SUBSISTEMAS lo marcaba FALTANTE). push {r4-r6,lr}. GOT
 * base r4 = add r4,pc @0x284d4 (pc = 0x284d8) + W 0x519dc @0x28528 =
 * 0x79eb4. rec = tab + idx*0xa (muls r2=0xa @0x284d6; r6 = r3+r0
 * @0x284da; tab = *(GOT 0x795c4) = 0x10ff9e = inven_copy_tab, la MISMA
 * tabla que removeCopyItem u110). Gates: t = (s8)rec[0] (ldrsb
 * [r0,r3] @0x284dc) == 3 (cmp/beq @0x284e0-2) -> rec[4] = 0 (strh r3=0
 * [r6,#4] @0x284ec); si no id = (s16)rec[2] (ldrh @0x284de; lsls/asrs
 * @0x284e4-6) y (s16)id < 0 (bpl @0x284e8 NO tomado) -> rec[4] = 0.
 * Si no, cat = getItemInvenType(id) bl 0x62930 @0x284f2: case 1 ->
 * r0 = *(GOT 0x7961c) = 0x122e08 (stuff), r3 = *(GOT 0x794ac) =
 * 0x122e07 (cur) @0x2850a-e; case 2 -> r0 = *(GOT 0x79314) = 0x120646
 * (card), r3 = *(GOT 0x794b0) = 0x120645 @0x28512-6; case 0 -> r0 =
 * *(GOT 0x792e8) = 0x123b4a (main), r3 = *(GOT 0x792e4) = 0x123b49
 * @0x28502-6; OTRO -> salida SIN escribir (bne @0x28500 -> 0x28526).
 * Comun @0x28518-24: r1 = (s8)*cur (ldrsb @0x2851e), r2 = id, bl
 * 0x65018 getItemTotalCount (ya portada: inven_get_item_total_count);
 * rec[4] = (u16)retorno (strh @0x28524). */
void inven_reset_copy_sum(int idx)
{
    unsigned char *rec = &inven_copy_tab[idx * 0xa];
                                            /* muls 0xa @0x284d6 */
    signed char t = (signed char)rec[0];    /* ldrsb @0x284dc */
    short id = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
                                            /* ldrh @0x284de */
    unsigned char *arr;
    unsigned char *curp;

    if (t == 3 || id < 0) {                 /* beq @0x284e2 / bpl @0x284e8 */
        rec[4] = 0;                         /* strh r3=0 [r6,#4] @0x284ec */
        rec[5] = 0;
        return;
    }
    switch (inven_get_item_inven_type(id)) {    /* bl 0x62930 @0x284f2 */
    case 0:
        arr = &inven_main[0][0];        /* *(GOT 0x792e8) @0x28504 */
        curp = &inven_main_cur_size;    /* *(GOT 0x792e4) @0x28508 */
        break;
    case 1:
        arr = &inven_stuff[0][0];       /* *(GOT 0x7961c) @0x2850c */
        curp = &inven_stuff_cur_size;   /* *(GOT 0x794ac) @0x2850e */
        break;
    case 2:
        arr = &inven_card[0][0];        /* *(GOT 0x79314) @0x28514 */
        curp = &inven_card_cur_size;    /* *(GOT 0x794b0) @0x28516 */
        break;
    default:
        return;                         /* @0x28526 sin escribir */
    }
    {
        short sum = (short)inven_get_item_total_count(
            arr, (signed char)*curp, id);       /* bl 0x65018 @0x28520 */
        rec[4] = (unsigned char)(sum & 0xFF);   /* strh @0x28524 */
        rec[5] = (unsigned char)((sum >> 8) & 0xFF);
    }
}

/* resetSlotSumItemId @ELF 0x28548..0x2857a (Thumb, verificado con
 * capstone; port u113; SUBSISTEMAS lo marcaba FALTANTE). push {r4,lr}.
 * r3 = *(GOT 0x795c4) = 0x10ff9e (W 0x51072 @0x2857c; add r3,pc
 * @0x2854e pc = 0x28552). Loop r2 = 0..7 (u8, cmp #8 @0x28574):
 *   t = (s8)rec[0] (movs r1,#0 @0x28552 + ldrsb @0x28554); t == 3 ->
 *   siguiente (beq @0x28558); rid = (s16)rec[2] (movs r4,#2 + ldrsh
 *   [r3,r4] @0x2855a-c); rid != id -> siguiente (bne @0x28560);
 *   MATCH -> resetSlotSum((s8)i) bl 0x284cc @0x28566 (r0 = (s8)r2,
 *   lsls/asrs @0x28562-4) y SALIDA (b @0x2856a).
 * Callers: inven_put_item bl @0x6529e / @0x652fe (id), y
 * inven_remove_item_use_idx bl @0x62ffc (rid = (s16)rec[0] original). */
void inven_reset_slot_sum_item_id(int id)
{
    int i;

    for (i = 0; i < 8; i++) {               /* r2 = 0..7 @0x2856c-76 */
        const unsigned char *rec = &inven_copy_tab[i * 0xa];
        signed char t = (signed char)rec[0];        /* ldrsb @0x28554 */
        short rid;

        if (t == 3)                         /* beq @0x28558 */
            continue;
        rid = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
                                            /* ldrsh @0x2855c */
        if (rid != (short)id)               /* bne @0x28560 */
            continue;
        inven_reset_copy_sum((signed char)i);       /* bl @0x28566 */
        return;                             /* b 0x28578 @0x2856a */
    }
}

/* ---- getItemUseDataType @0x630f8 + getItemUseDataIdx @0x63124
 * (u114) -------------------------------------------------------- */

/* Tabla use-item @0xe7ab2 (.data, leida del binario con PT_LOAD; 34
 * records de 8 bytes: +0 id (s16), +2 type (u8), +4 min (s16), +6 max
 * (s16). u114 volcó {id, type}; u143 (useItem) consume además min/max
 * del record idx: r7 = min + getRandom(max - min) @0x631b8-c8). Ambas
 * lectoras comparten el GOT 0x79d70: en 0x630f8 r3 = 0x63102 + W 0x16c6e
 * @0x63120 = 0x79d70; en 0x63124 r2 = 0x6312e + W 0x16c42 @0x6314c =
 * 0x79d70; en useItem r3 = 0x631b0 + W 0xfffffebc @0x631ac-b2 (GOT base
 * 0x79eb4) = 0x79d70. */
static const short INVEN_USE_ITEM_TAB[34][4] = {
    {768,0,400,400}, {769,0,1000,1000}, {770,0,2000,2000}, {771,2,200,200},
    {772,2,400,400}, {773,2,1000,1000}, {774,4,20,20}, {775,4,45,45},
    {776,4,70,70}, {777,5,-1,0}, {778,6,-1,0}, {779,6,-1,0},
    {780,6,-1,0}, {781,6,-1,0}, {782,6,-1,0}, {783,6,-1,0},
    {786,12,-1,0}, {788,11,-1,0}, {789,10,-1,0}, {790,7,-1,0},
    {791,8,-1,0}, {792,9,-1,0}, {793,15,-1,0}, {794,20,-1,0},
    {795,16,-1,0}, {796,17,-1,0}, {797,13,-1,0}, {798,14,-1,0},
    {799,18,-1,0}, {800,19,-1,0}, {801,19,-1,0}, {802,19,-1,0},
    {803,19,-1,0}, {804,19,-1,0},
};

/* getItemUseDataType @ELF 0x630f8..0x63122 (Thumb, verificado con
 * capstone; port u114; SUBSISTEMAS lo marcaba FALTANTE). push
 * {r4,r5,lr}. r3 = *(GOT 0x79d70) = 0xe7ab2; loop r2 = 0..0x21 (34):
 * r4 = (s16)rec[r2*8 + 0] (ldrsh [r1,r5], r5 = 0 @0x63108); r4 != id
 * (r0) -> siguiente (bne @0x6310c); match -> r0 = (u8)rec[+2] (ldrb
 * [r1,#2] @0x6310e); agotado -> r0 = 0xff @0x63118. Retorno (s8)
 * (lsls/asrs @0x6311a-c). Callers: useItem bl @0x631a8 (useItem
 * @0x63150 FALTANTE) y handlePressButton bl @0x349de (@0x3477c
 * FALTANTE): wiring PENDIENTE hasta portar esos. */
int inven_get_item_use_data_type(int id)
{
    int i;

    for (i = 0; i < 34; i++) {          /* r2 = 0..0x21 cmp @0x63114 */
        if (INVEN_USE_ITEM_TAB[i][0] == id)     /* ldrsh + cmp @0x63108-a */
            return (signed char)INVEN_USE_ITEM_TAB[i][1];
                                            /* ldrb [r1,#2] @0x6310e */
    }
    return -1;                          /* movs r0,#0xff @0x63118 */
}

/* getItemUseDataIdx @ELF 0x63124..0x6314a (Thumb, verificado con
 * capstone; port u114; SUBSISTEMAS lo marcaba FALTANTE). push {r4,lr}.
 * r2 = *(GOT 0x79d70) = 0xe7ab2; loop r3 = 0..0x21 (u8): r1 = (s16)
 * *(r2 + 0) con r2 avanzando 8 por iteracion (ldrsh [r2,r4], r4 = 0
 * @0x63130); r1 == id -> r3 = indice (b @0x63144); agotado -> r3 =
 * 0xff @0x63142. Retorno (s8) (lsls/asrs @0x63144-6). Caller: useItem
 * bl @0x631a0 (FALTANTE): wiring PENDIENTE. */
int inven_get_item_use_data_idx(int id)
{
    int i;

    for (i = 0; i < 34; i++) {          /* r3 = 0..0x21 cmp @0x6313e */
        if (INVEN_USE_ITEM_TAB[i][0] == id)     /* ldrsh + cmp @0x63130-4 */
            return (signed char)i;      /* movs r3 = i / 0xff */
    }
    return -1;                          /* movs r3,#0xff @0x63142 */
}

/* ---- stash @0x11ebc2/0x11ebc3/0x11ebc4 + stack max @0x11c934 (u134) -- */

unsigned char inven_unk_11ebc2_count;   /* 0x11ebc2 (GOT 0x79828) */

/* Tamano maximo de pila (u16). initGamePlaying @0x5388e-96: ldr r1,[pc]
 * -> W 0xfffff6f8 @pool 0x53a98 -> GOT 0x795ac -> 0x11c934; strh r0 con
 * r0 = 0x32 @0x53896 (init 50). runResult @0x27092-b0 lo lee para
 * clampear apilado: si count + qty > (s16)*0x11c934 -> qty =
 * *0x11c934 - count. checkFullStashInven lo usa como divisor. */
unsigned short inven_stack_max_11c934 = 0x32;   /* 0x11c934 (GOT 0x795ac) */

/* searchItemFromStash @ELF 0x65708..0x65750 (Thumb, verificado con
 * capstone y literales crudos; SUBSISTEMAS fila 0x65708 FALTANTE).
 * push {r4-r6,lr}. r6 = (s8)*0x11ebc2: ldr r3,[pc,#0x3c] -> W 0x14116
 * @pool 0x65748; add r3,pc @0x6570e (pc = 0x65712) = 0x79828; ldr r3
 * -> 0x11ebc2; ldrb + lsls/asrs #0x18 @0x65712-1c. r4 = *(GOT 0x7977c)
 * = 0x11ebc4: W 0x14060 @pool 0x6574c + pc 0x6571c @0x65718. Loop
 * (entrada b 0x6573a): check (s8)i < (s8)count @0x6573a-40 (lsls/asrs
 * r2 #0x18; cmp r1,r6); cuerpo: r1 = ldrh [r3] (id u16 del record) +
 * extension (s16) @0x65728-2c; r5 = i; r3 += 0x6a; i += 1 @0x65724-2a;
 * cmp r1, id @0x6572e; match -> return r4 + 0x6a*r5 (muls r0,r5,#0x6a
 * @0x65732-6, word completo); agotado -> movs r0,#0 @0x65742. */
const unsigned char *inven_search_item_from_stash(int id)
{
    const unsigned char *arr = &inven_unk_11ebc4[0][0];
    signed char count = (signed char)inven_unk_11ebc2_count;
    int i;

    for (i = 0; (signed char)i < count; i++) {  /* @0x6573a-40 */
        const unsigned char *rec = arr + (size_t)i * INVEN_RECORD_STRIDE;
        short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));

        if (rid == (short)id)           /* cmp r1,r0 @0x6572e */
            return arr + (size_t)i * INVEN_RECORD_STRIDE;
    }
    return 0;                           /* movs r0,#0 @0x65742 */
}

/* checkFullStashInven @ELF 0x65644..0x65708 (Thumb, verificado con
 * capstone y literales crudos; SUBSISTEMAS fila 0x65644 FALTANTE).
 * push {r4-r7,lr}; sub sp,#0x14. GOT base r5: ldr r5,[pc,#0xa8] -> W
 * 0x14864 @pool 0x656f0 + add r5,pc @0x6564c (pc = 0x65650) = 0x79eb4.
 * ITEM_DATA = *(GOT 0x792e0): W 0xfffff42c @pool 0x656f4; b5 = (s8)
 * ITEM_DATA[id*9+5] @0x65650-66 (ldrb [r3,#5] + lsls/asrs #0x18).
 * ptr 0x11ebc3 -> [sp,#4]: W 0xfffff9d8 @pool 0x656f8 @0x65662; ptr
 * 0x11ebc2 -> [sp,#0xc]: W 0xfffff974 @pool 0x656fc @0x6566a.
 * b5 != 0 -> 0x656d4 (bne @0x6566c): a = (s8)*0x11ebc3 (ldrsb
 * @0x656da), b = (s8)*0x11ebc2 (ldrsb @0x656de); idioma de comparacion
 * con signo @0x656e0-e8: asrs r0,a,#31 + lsrs r1,b,#31 + cmp a,b +
 * adcs r0,r1 + adds r0,#2 -> r0 = 2 + (a<0) + (b<0) + carry, con
 * carry = (u32)a >= (u32)b (a == b -> carry 1 -> 3).
 * b5 == 0: ptr 0x11c934 -> [sp,#8]: W 0xfffff6f8 @pool 0x65700
 * @0x6566e-72 (GOT 0x795ac); cap0 = ldrh [r3] @0x65674; bl
 * searchItemFromInven 0x6295c @0x65676 (r0 = id); r0 == 0 -> r5 =
 * (s16)cap0 (lsls/asrs @0x6567e-80); r0 != 0 -> 0x65684: r0 = *(GOT
 * 0x7977c) = 0x11ebc4 (W 0xfffff8c8 @pool 0x65704), r1 = (s8)*0x11ebc3
 * (ldrsb @0x6568c), r2 = id; bl getItemTotalCount 0x65018 @0x65690;
 * r0 (resultado) NUNCA se lee en el ASM; r5 = ldrsh [0x11c934]
 * @0x65694-8. Division: r1 = r5, r0 = n; blx __divsi3 0x6e9b8
 * @0x6569e (q = n/r5, trunc); blx __aeabi_idivmod 0x6ea94 @0x656a8 (r1
 * = resto); r4 = (u8)q (lsls/lsrs @0x656a4/ac); resto != 0 -> r4 =
 * (u8)(q+1) @0x656b2-b6; r4 = (s8)r4 (lsls/asrs @0x656bc-c2); r4 =
 * (s8)*0x11ebc3 + r4 (ldrsb @0x656be + adds @0x656c4); return
 * (s8)*0x11ebc2 >= ... : cmp r4,r3 (b = (s8)*0x11ebc2, ldrsb
 * @0x656c8); bgt @0x656ce -> movs r0,#3 @0x656ca; si no movs r0,#2
 * @0x656d0. */
int inven_check_full_stash(int id, int n)
{
    unsigned char *curp = &inven_unk_11ebc3_cur;    /* [sp,#4] @0x65662 */
    unsigned char *cntp = &inven_unk_11ebc2_count;  /* [sp,#0xc] @0x6566a */
    signed char b5 = (signed char)ITEM_DATA[id * 9 + 5];

    if (b5 != 0) {                          /* bne 0x656d4 @0x6566c */
        int a = (signed char)*curp;         /* ldrsb @0x656da */
        int b = (signed char)*cntp;         /* ldrsb @0x656de */

        return 2 + (a < 0) + (b < 0) +
               ((unsigned int)a >= (unsigned int)b);
    }
    unsigned cap0 = inven_stack_max_11c934; /* ldrh @0x65674 */
    short cap;

    if (inven_search_item_from_inven(id) != 0) {    /* bl 0x6295c @0x65676 */
        (void)inven_get_item_total_count(&inven_unk_11ebc4[0][0],
                                         (signed char)*curp, id);
                                            /* bl 0x65018 @0x65690;
                                             * r0 descartado en el ASM */
    }
    cap = (short)cap0;                      /* ldrsh/lsls+asrs @0x6567e-80
                                             * y @0x65698 */
    {
        int q = n / cap;                    /* blx 0x6e9b8 @0x6569e */
        int rem = n - q * cap;              /* blx 0x6ea94 @0x656a8 */
        int r4 = (unsigned char)q;          /* lsls/lsrs @0x656a4/ac */
        int total;

        if (rem != 0)                       /* lsls/beq @0x656ae-b0 */
            r4 = (unsigned char)(q + 1);    /* adds/lsls/lsrs @0x656b2-b6 */
        r4 = (signed char)r4;               /* lsls/asrs @0x656bc-c2 */
        total = (signed char)*curp + r4;    /* ldrsb + adds @0x656be-c4 */
        if (total > (signed char)*cntp)     /* cmp/bgt @0x656cc-ce */
            return 3;                       /* movs r0,#3 @0x656ca */
        return 2;                           /* movs r0,#2 @0x656d0 */
    }
}

/* removeStashItem @ELF 0x627d8..0x62840 (Thumb, size 104 en symtab;
 * verificado con capstone y literales crudos; SUBSISTEMAS fila 0x627d8
 * FALTANTE). push {r0-r2,r4-r7,lr} (alloca 12). GOT base r4: ldr r4,
 * [pc,#0x50] -> W 0x176ca @pool 0x62834 + add r4,pc @0x627e6 (pc =
 * 0x627ea) = 0x79eb4. [sp,#4] = 0x6a*idx (muls @0x627da-e0); r7 = idx.
 * Control ANTES del cuerpo (b 0x62802): ip = idx + n (r6, empieza 0);
 * r3 = *0x11ebc3 (ldrb @0x6280e); cmp ip, (s8)r3 - 1 (lsls/asrs
 * @0x62810-12, subs @0x62814); blt 0x627ee -> cuerpo con r5 = 0x6a*(n+1)
 * (r5 += 0x6a @0x6280c antes de volver): r1 = *(GOT 0x7977c) = 0x11ebc4
 * (W 0xfffff8c8 @pool 0x62838) + [sp,#4] + r5 @0x627ee-f8; r0 = r1 -
 * 0x6a @0x627fa-fc; blx memcpy 0x1ad04 @0x627fe (GOT 0x79ee4 = memcpy;
 * 0x1ad10 = free) -> rec[idx+n] = rec[idx+n+1] (0x6a bytes). Cola
 * @0x6281a-2e: si (s8)*0x11ebc3 > 0 (cmp/ble) -> r2 = (s8)*0x11ebc3 - 1
 * (del ultimo pase de control), *(u16*)(0x11ebc4 + 0x6a*r2) = 0xffff
 * (strh r4=-1 @0x6282a; SOLO el id, el count del record conserva su
 * valor); strb con r3 = byte crudo - 1 @0x6282c-e (*0x11ebc3 =
 * (u8)(byte-1); con byte 0 -> 0xff). Sin callers BL directos en
 * 0x10000..0x77a00 (llegan via blx/veneer). */
void inven_remove_stash_item(int idx)
{
    unsigned char *arr = &inven_unk_11ebc4[0][0];   /* *(GOT 0x7977c) */
    unsigned char *curp = &inven_unk_11ebc3_cur;    /* *(GOT 0x7988c) */
    int n = 0;

    while (idx + n < (signed char)*curp - 1) {      /* @0x62802-18 */
        memcpy(arr + (size_t)(idx + n) * INVEN_RECORD_STRIDE,
               arr + (size_t)(idx + n + 1) * INVEN_RECORD_STRIDE,
               INVEN_RECORD_STRIDE);        /* blx 0x1ad04 @0x627fe */
        n++;                                /* r6 += 1 @0x6280a */
    }
    if ((signed char)*curp > 0) {           /* cmp/ble @0x6281a-1c */
        unsigned char *last = arr +
            (size_t)((signed char)*curp - 1) * INVEN_RECORD_STRIDE;

        last[0] = 0xff;                     /* strh -1 @0x6282a */
        last[1] = 0xff;
    }
    *curp = (unsigned char)(*curp - 1);     /* subs/strb @0x6282c-e */
}

/* ---- moveItemInvenToStash @0x65750..0x65965 (u135) ------------------- */

unsigned char *inven_sel_rec_10ea58;    /* 0x10ea58 (GOT 0x79624) */

/* moveItemInvenToStash @ELF 0x65750..0x65965 (Thumb, size 532 en symtab;
 * verificado con capstone y literales crudos; SUBSISTEMAS fila 0x65750
 * FALTANTE). push {r4-r7,lr}; sub sp,#0x24. GOT base r5: ldr r5,[pc,
 * #0x1f0] -> W 0x14750 @pool 0x65948 + add r5,pc @0x65760 (pc = 0x65764)
 * = 0x79eb4. r1 = 0x6a*idx (muls @0x65752-4); rec = arr + r1 -> [sp,#8]
 * @0x6575a-e. ptr 0x10ea58: W 0xfffff770 @pool 0x6594c -> GOT 0x79624;
 * r3 = *(0x79624) = 0x10ea58 -> [sp,#0xc] @0x65762-6; *(0x10ea58) = rec
 * @0x65768. id = (s16)ldrsh [rec] @0x6576e; count = (s16)ldrh [rec,#2]
 * @0x6576a/78-80 ([sp,#0x10]). r6 = [sp,#0xc] = 0x10ea58 @0x65770.
 *   - id < 0 -> return 1 (r4 = 1 @0x65764; b 0x65940 @0x65776).
 *   - bl checkFullStashInven 0x65644 @0x65782 (r0 = id, r1 = count);
 *     r4 = 0 @0x65786; != 2 -> return 0 @0x65788-c.
 *   - b5 = (s8)ITEM_DATA[id*9+5] (W 0xfffff42c @pool 0x65950 -> GOT
 *     0x792e0) @0x6578e-9e -> [sp,#4]; b5 != 0 -> 0x658f8 @0x657a0-a4.
 *   Stackable (b5 == 0) @0x657a6: r4 = *(GOT 0x795ac) = 0x11c934;
 *     stackmax = ldrh [r4] -> [sp,#8] @0x657ac-ae (sobrescribe rec);
 *     bl searchItemFromStash 0x65708 @0x657b0 -> [sp,#0x14] @0x657b6;
 *     [sp,#0x1c] = 0x11c934 @0x657b8; [sp,#0xc] = 0x6a @0x657ba-b6.
 *     hit != 0 -> merge @0x658ea: k = [sp,#4] (= b5 = 0); while (s16)k <
 *     count @0x658ea-f4: e = itemCountPlusIdx(stash 0x11ebc4 (W
 *     0xfffff8c8 @pool 0x65958), (s8)*0x11ebc2 (W 0xfffff974 @pool
 *     0x6595c), id) bl 0x65144 @0x658a4; r0 = 0x6a*e ([sp,#0xc])
 *     @0x658a8-aa; rid = (s16)ldrsh [r0 + stash] @0x658ac; rid >= 0 ->
 *     @0x658dc: count = (u16)(ldrh [rec,#2] + 1) strh @0x658de-82; si no
 *     -> @0x658b2: empty = fn_627ae @0x658ba; setItem(rec_empty, id,
 *     (s8)(*0x10ea58)[0x12]) bl 0x64230 @0x658cc; *0x11ebc3 += 1 (byte)
 *     @0x658d0-d8; k++ @0x658e4-8; fin -> movs r4,#1 @0x6593a.
 *     hit == 0 -> @0x657c2: q = (s8)(count / (s16)stackmax) blx __divsi3
 *     0x6e9b8 @0x657cc (sx @0x657d0-4) -> [sp,#0x18]; q <= 0 -> 0x65840.
 *     Bucle de pilas llenas @0x657da: empty = fn_627ae @0x657ea (UNA vez;
 *     [sp,#0xc] = empty @0x657f6, [sp,#0x14] = 0x6a*empty @0x657f8; el
 *     registro r4 = [sp,#0x14] = resultado de searchItemFromStash = 0 en
 *     esta rama, y el bucle lo reusa como contador j @0x65826): check
 *     adds r0,r4,r1 = j + empty; bpl @0x657fc-fe (negativo -> 0x6593e
 *     return 0); setItem(rec[empty+j], id, (s8)(*0x10ea58)[0x12]) bl
 *     0x64230 @0x65812 (r0 = 0x6a*(j+empty) muls @0x65804); *(u16*)
 *     (rec[empty+j]+2) = stackmax (ldrh [0x11c934] @0x65828 + strh
 *     @0x6582a; r3 = stash + 0x6a*empty + j*0x6a @0x65816-24); *0x11ebc3
 *     += 1 @0x6582c-34; j++; while (s8)j < q @0x65836-3c.
 *     Resto @0x65840: rem = __aeabi_idivmod(count, (s16)stackmax) blx
 *     0x6ea94 @0x65844 -> r1 = rem; rem = (u16)rem @0x65848-4a ->
 *     [sp,#4]; (s16)rem <= 0 -> return 1 (r4 = 1 @0x65852; b @0x65858).
 *     Si no @0x6585a: empty2 = fn_627ae @0x6586c; < 0 -> return 0 (cmp
 *     r0,r4=0; blt @0x65870-2); setItem(rec[empty2], id, (s8)(*0x10ea58)
 *     [0x12]) bl 0x64230 @0x65886; *(u16*)(rec[empty2]+2) = rem strh
 *     @0x6588e; b 0x65930: *0x11ebc3 += 1 @0x65930-8; return 1.
 *   NO stackable @0x658f8: empty = fn_627ae @0x65906; < 0 -> return 0
 *     (blt @0x6590c; r4 = 0); setItem(rec[empty], id, (s8)(*0x10ea58)
 *     [0x12]) bl 0x64230 @0x65922; memcpy(rec[empty], rec_inven, 0x6a)
 *     blx PLT 0x1ad04 @0x6592c ([sp,#8] = rec de entrada intacto en esta
 *     rama) — el memcpy SOBREESCRIBE todo el record; *0x11ebc3 += 1
 *     @0x65930-8; return 1 (movs r4,#1 @0x6593a).
 *   DESVIO documentado: setItem con items weapon (getWeaponItemType != -1)
 *     llama setItemLevel @0x73bb0 (portado en u279: item_set_level); en el
 *     binario escribe level/refs. Los goldens usan ids no-weapon (el
 *     setItem queda tapado por el memcpy en ambos casos). */
int inven_move_item_inven_to_stash(const unsigned char *arr, int idx)
{
    unsigned char *rec = (unsigned char *)arr +
        (size_t)idx * INVEN_RECORD_STRIDE;      /* [sp,#8] @0x65752-e0 */
    unsigned char *curp = &inven_unk_11ebc3_cur;
    unsigned char *stash = &inven_unk_11ebc4[0][0];
    int id, count, b5;

    inven_sel_rec_10ea58 = rec;                 /* str r1,[r3] @0x65768 */
    id = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
    count = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
    if (id < 0)                                 /* @0x65772-6 */
        return 1;                               /* r4 = 1 @0x65764 */
    if (inven_check_full_stash(id, count) != 2) /* bl 0x65644 @0x65782 */
        return 0;                               /* r4 = 0 @0x65786 */
    b5 = (signed char)ITEM_DATA[id * 9 + 5];    /* @0x6578e-9e */
    if (b5 != 0) {                              /* bne 0x658f8 @0x657a2 */
        int empty = inven_find_empty(stash, (signed char)*curp);
                                                    /* bl 0x627ae @0x65906 */
        if (empty < 0)                              /* blt @0x6590c */
            return 0;
        item_set(stash + (size_t)empty * INVEN_RECORD_STRIDE, id,
                 (signed char)inven_sel_rec_10ea58[0x12]);
                                                    /* bl 0x64230 @0x65922 */
        memcpy(stash + (size_t)empty * INVEN_RECORD_STRIDE, rec,
               INVEN_RECORD_STRIDE);                /* blx 0x1ad04 @0x6592c */
        *curp = (unsigned char)(*curp + 1);         /* @0x65930-8 */
        return 1;                                   /* movs r4,#1 @0x6593a */
    }
    {                       /* stackable @0x657a6 */
        unsigned short stackmax = inven_stack_max_11c934;
                                                    /* ldrh [0x11c934] @0x657ac */
        const unsigned char *hit = inven_search_item_from_stash(id);
                                                    /* bl 0x65708 @0x657b0 */
        if (hit != 0) {                             /* merge @0x658ea */
            int k = 0;                              /* [sp,#4] = b5 = 0 */
            while ((short)k < count) {              /* @0x658ea-f4 */
                int e = inven_item_count_plus_idx(stash,
                                                  (signed char)*curp, id);
                                                    /* bl 0x65144 @0x658a4 */
                unsigned char *r = stash +
                    (size_t)e * INVEN_RECORD_STRIDE;
                short rid = (short)((unsigned)r[0] |
                                    ((unsigned)r[1] << 8));
                                                    /* ldrsh @0x658ac */
                if (rid >= 0) {                     /* bge 0x658dc @0x658b0 */
                    unsigned cnt = (unsigned)r[2] | ((unsigned)r[3] << 8);
                    cnt = (cnt + 1) & 0xFFFFu;      /* adds @0x658e0 */
                    r[2] = (unsigned char)cnt;      /* strh @0x658e2 */
                    r[3] = (unsigned char)(cnt >> 8);
                } else {                            /* @0x658b2 */
                    int empty = inven_find_empty(stash,
                                                 (signed char)*curp);
                                                    /* bl 0x627ae @0x658ba */
                    item_set(stash + (size_t)empty * INVEN_RECORD_STRIDE,
                             id, (signed char)inven_sel_rec_10ea58[0x12]);
                                                    /* bl 0x64230 @0x658cc */
                    *curp = (unsigned char)(*curp + 1);
                                                    /* @0x658d0-d8 */
                }
                k++;                                /* @0x658e4-8 */
            }
            return 1;                               /* movs r4,#1 @0x6593a */
        }
        {                                           /* hit == 0 @0x657c2 */
            int q = (signed char)(count / (short)stackmax);
                                                    /* blx 0x6e9b8 @0x657cc */
            if (q > 0) {                            /* ble 0x65840 @0x657d8 */
                int empty = inven_find_empty(stash, (signed char)*curp);
                                                    /* bl 0x627ae @0x657ea */
                int j = 0;                          /* r4 = [sp,#0x14] = 0 */
                for (;;) {
                    if (empty + j < 0)              /* adds/bpl @0x657fc-fe */
                        return 0;                   /* 0x6593e: r4 = 0 */
                    item_set(stash +
                             (size_t)(empty + j) * INVEN_RECORD_STRIDE,
                             id, (signed char)inven_sel_rec_10ea58[0x12]);
                                                    /* bl 0x64230 @0x65812 */
                    {
                        unsigned char *r = stash +
                            (size_t)(empty + j) * INVEN_RECORD_STRIDE;
                                                    /* @0x65816-24 */
                        r[2] = (unsigned char)stackmax;     /* strh @0x6582a */
                        r[3] = (unsigned char)(stackmax >> 8);
                    }
                    *curp = (unsigned char)(*curp + 1);
                                                    /* @0x6582c-34 */
                    j++;                            /* adds r4,#1 @0x65826 */
                    if ((signed char)j >= q)        /* cmp/blt @0x65838-3c */
                        break;
                }
            }
            {                                       /* resto @0x65840 */
                int rem = count % (short)stackmax;  /* blx 0x6ea94 @0x65844 */
                rem = (unsigned short)rem;          /* lsls/lsrs @0x65848-4a */
                if ((short)rem <= 0)                /* cmp/bgt @0x65852-6 */
                    return 1;                       /* r4 = 1 @0x65852 */
                {
                    int empty2 = inven_find_empty(stash,
                                                  (signed char)*curp);
                                                    /* bl 0x627ae @0x6586c */
                    if (empty2 < 0)                 /* cmp/blt @0x65870-2 */
                        return 0;
                    item_set(stash +
                             (size_t)empty2 * INVEN_RECORD_STRIDE, id,
                             (signed char)inven_sel_rec_10ea58[0x12]);
                                                    /* bl 0x64230 @0x65886 */
                    {
                        unsigned char *r = stash +
                            (size_t)empty2 * INVEN_RECORD_STRIDE;
                        r[2] = (unsigned char)rem;  /* strh @0x6588e */
                        r[3] = (unsigned char)(((unsigned)rem) >> 8);
                    }
                    *curp = (unsigned char)(*curp + 1);     /* 0x65930-8 */
                    return 1;
                }
            }
        }
    }
}

/* moveItemStashToInven @0x6537c..0x654dc (ELF, Thumb, verificado con
 * capstone; literales verificados desde halfwords crudos, GOT base
 * 0x79eb4). u136:
 *   rec = stash(0x11ebc4) + 0x6a*idx (muls r2,r0,#0x6a @0x65386; adds
 *   r3,r2,r3 @0x6538e; str [sp,#8] @0x65390); *0x10ea58 = rec (str @0x65398,
 *   GOT 0x79624) — ANTES de los gates; id = (u16)ldrh [rec] @0x6539a;
 *   count = (u16)ldrh [rec,#2] -> [sp] @0x6539c-a0.
 *   idx < 0 -> 0 (cmp r0,r5=0 / bge @0x653a2-6; r5 = 0 inicial @0x6538c).
 *   id = (s16)r6 (lsls/asrs @0x653a8-aa); r5 = 1 @0x653ac; id < 0 -> 1
 *   (cmp/bge @0x653ae-b2).
 *   cat = getItemInvenType(id) bl 0x62930 @0x653b6 -> r7 (ITEM_DATA[id*9]
 *   via GOT 0x792e0, tabla @0x779e8). Switch r7: ==1 @0x653bc->0x653de
 *   (A=byte 0x122e06 via GOT 0x794a8, B=0x122e07 via 0x794ac,
 *   P=arr 0x122e08 via 0x7961c); ==2 @0x653c0->0x653f2 (A=0x120644 via
 *   0x79310, B=0x120645 via 0x794b0, P=0x120646 via 0x79314); r5 = 0
 *   @0x653c4 y r7 != 0 -> 0 @0x653c6-8; ==0 @0x653ca (A=0x123b48 via
 *   0x792f8, B=0x123b49 via 0x792e4, P=0x123b4a via 0x792e8). Triplos
 *   identicos a inven_pick (u- port).
 *   Comun @0x65404: [sp,#4] = P; r0 = id; r5 = 0 @0x65408; count = (s16)
 *   ([sp] sx @0x6540c-14); bl checkFullInven 0x65074 @0x65416; != 2 -> 0
 *   (cmp/bne @0x6541a-1c).
 *   b5 = (s8)ITEM_DATA[id*9+5] @0x6541e-2e (r3 = id*8+id @0x65422-6).
 *   b5 == 0 (apilable) @0x65432: r2 = 0; bl putItemToInven 0x65178
 *   @0x65438 (id, count, 0); rsbs r5,r0,#0 + adcs r5,r0 @0x6543c-3e ->
 *   r5 = (ret == 0); return r5 (0 o 1) @0x654a0-a4.
 *   b5 != 0 @0x65442: empty = fn_627ae(P, (s8)A) bl 0x627ae @0x6544a
 *   (r0 = [sp,#4], r1 = (s8)[sp,#0xc]); < 0 -> 0 (cmp/blt @0x6544e-50);
 *   r5 = 0x6a*empty @0x65452-6; dest = P + 0x6a*empty @0x65458-5c;
 *   item_set(dest, id, (s8)(*0x10ea58)[0x12]) bl 0x64230 @0x65468
 *   (r3 = [r2] con r2 = [sp,#0x14] = &0x10ea58, ldrsb +0x12 @0x6545e-66);
 *   memcpy(dest, rec, 0x6a) blx PLT 0x1ad04 @0x65472 — SOBREESCRIBE el
 *   record completo (el setItem queda tapado, tal cual u135);
 *   b = (u8)(B + 1) @0x65476-7c; switch r7 @0x6547e-9c: 1 -> *0x122e07 = b
 *   (strb @0x65494), 2 -> *0x120645 = b (@0x6549c), 0 -> *0x123b49 = b
 *   (@0x6549a via literal @0x654b8), otro (3) -> sin incrementar
 *   @0x65486-8; r5 = 1 @0x6549e; return 1. */
int inven_move_item_stash_to_inven(int idx)
{
    unsigned char *stash = &inven_unk_11ebc4[0][0];
    unsigned char *rec = stash + (size_t)idx * INVEN_RECORD_STRIDE;
    unsigned char *max, *cur, *arr;
    int id, count, cat, b5, empty, ret;

    inven_sel_rec_10ea58 = rec;                 /* str @0x65398 */
    id = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
    count = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
    if (idx < 0)                                /* @0x653a2-6 */
        return 0;
    if (id < 0)                                 /* @0x653ae-b2 */
        return 1;
    cat = inven_get_item_inven_type(id);        /* bl 0x62930 @0x653b6 */
    if (cat == 1) {
        max = &inven_stuff_max_size;            /* GOT 0x794a8 */
        cur = &inven_stuff_cur_size;            /* GOT 0x794ac */
        arr = &inven_stuff[0][0];               /* GOT 0x7961c */
    } else if (cat == 2) {
        max = &inven_card_max_size;             /* GOT 0x79310 */
        cur = &inven_card_cur_size;             /* GOT 0x794b0 */
        arr = &inven_card[0][0];                /* GOT 0x79314 */
    } else if (cat == 0) {
        max = &inven_main_max_size;             /* GOT 0x792f8 */
        cur = &inven_main_cur_size;             /* GOT 0x792e4 */
        arr = &inven_main[0][0];                /* GOT 0x792e8 */
    } else {
        return 0;                               /* r5 = 0 @0x653c4-8 */
    }
    if (inven_check_full(id, count) != 2)       /* bl 0x65074 @0x65416 */
        return 0;
    b5 = (signed char)ITEM_DATA[id * 9 + 5];    /* @0x6541e-2e */
    if (b5 == 0) {                              /* bne 0x65442 @0x65430 */
        ret = inven_put_item(id, count, 0);     /* bl 0x65178 @0x65438 */
        return ret == 0 ? 1 : 0;                /* rsbs/adcs @0x6543c-3e */
    }
    empty = inven_find_empty(arr, (signed char)*max);
                                                /* bl 0x627ae @0x6544a */
    if (empty < 0)                              /* cmp/blt @0x6544e-50 */
        return 0;
    {
        unsigned char *dest = arr +
            (size_t)empty * INVEN_RECORD_STRIDE;

        item_set(dest, id,
                 (signed char)inven_sel_rec_10ea58[0x12]);
                                                /* bl 0x64230 @0x65468 */
        memcpy(dest, rec, INVEN_RECORD_STRIDE); /* blx 0x1ad04 @0x65472 */
    }
    {
        unsigned char b = (unsigned char)(*cur + 1);
                                                /* @0x65476-7c */

        if (cat == 1)
            inven_stuff_cur_size = b;           /* strb @0x65494 */
        else if (cat == 2)
            inven_card_cur_size = b;            /* strb @0x6549c */
        else if (cat == 0)
            inven_main_cur_size = b;            /* strb @0x6549a */
    }
    return 1;                                   /* @0x6549e */
}

/* gatherOverlapItem @0x65964..0x65a3c (ELF, Thumb, verificado con
 * capstone; literales verificados desde halfwords crudos, GOT base
 * 0x79eb4). u137:
 *   r5 = n; n <= 0 -> return @0x65968-6a. entries = malloc(6*n) blx
 *   0x1acb0 = MC_knlMalloc @0x65974; memset(entries, 0xff, 6*n) blx
 *   0x1ad10 = memset @0x65980 (r1 = -1 via rsbs @0x65978-7c).
 *   Fase 1 @0x65984-ce: para i en [0, n) con rec = arr + 0x6a*i (r2 +=
 *   0x6a @0x659c4): id = (s16)ldrsh [rec] @0x65992; b5 = (s8)ITEM_DATA
 *   [id*9+5] @0x65996-a4 (ITEM_DATA via GOT 0x792e0: literal W 0x13948
 *   @0x65a3c + pc 0x65998 = 0x792e0); b5 != 0 -> saltar @0x659a6; b5 == 0
 *   (apilable): e = entries + 6*(s16)r4 @0x659a8-b0; *(u16*)(e) = i
 *   (r0 = (u16)i del cmp @0x659c8-ca; strh @0x659b2); *(u16*)(e+2) =
 *   (u16)rec[0] (ldrh @0x659b4; strh @0x659ba); *(u16*)(e+4) = (u16)
 *   rec[2] (ldrh @0x659bc; strh @0x659c0); r4 = (u16)(r4+1) @0x659b6-be.
 *   r4 == 0 -> MC_knlFree bl 0x6bfc4 @0x65a34 y return @0x659d0-2.
 *   Fase 2 @0x659d4-a2 (DESCENDENTE): r6 = (u16)(r4-1); [sp,#4] = -6*r4
 *   (lsls/subs @0x659da-e0: r3 = r6 - 4*r6 = -3*r6, lsls #1 -> -6*r6,
 *   subs #6 -> -6*(r6+1) = -6*r4); base = entries + 6*(s16)(r4-1)
 *   @0x659e2-ee; bucle r5 = 0, -6, ..., -6*(r4-1) (subs #6 @0x659fc;
 *   cmp r5,[sp,#4] bne @0x65a08-a): id = (s16)ldrsh [e+2] @0x659f4;
 *   count = (s16)ldrsh [e+4] @0x659f8; idx = (s8)ldrb [e] @0x659fa-a0;
 *   removeItemFromInvenUseIdx(id, count, idx) bl 0x62f88 @0x65a02 (opera
 *   sobre la array de la CATEGORIA del id, no sobre arr, tal cual).
 *   Fase 3 @0x65a0c-30 (ASCENDENTE): para k en [0, r4): id = (s16)e[2..3],
 *   count = (s16)e[4..5]; putItemToInven(id, count, 0) bl 0x65178 @0x65a24
 *   (r2 = 0 @0x65a22); r5 cuenta 1..r4 (adds #1 @0x65a14; cmp r3,r4 blt
 *   @0x65a2e-30).
 *   Cola @0x65a32-4: MC_knlFree(entries) bl 0x6bfc4; return.
 *   Efecto neto: quita todos los apilables y los re-inserta para que
 *   putItemToInven los fusione. */
void inven_gather_overlap_item(unsigned char *arr, int n)
{
    unsigned char *ent;
    const unsigned char *rec;
    int i, r4, k;

    if (n <= 0)                                 /* @0x65968-6a */
        return;
    ent = malloc((size_t)n * 6);                /* blx 0x1acb0 @0x65974 */
    memset(ent, 0xff, (size_t)n * 6);           /* blx 0x1ad10 @0x65980 */
    r4 = 0;                                     /* @0x65988 */
    rec = arr;
    for (i = 0; i != n; i++, rec += INVEN_RECORD_STRIDE) {
        int id = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
        signed char b5 = (signed char)ITEM_DATA[id * 9 + 5];
        unsigned short v;

        if (b5 != 0)                            /* bne @0x659a6 */
            continue;
        {
            unsigned char *e = ent +
                (size_t)(short)r4 * 6;          /* @0x659a8-b0 */

            e[0] = (unsigned char)i;            /* strh @0x659b2 */
            e[1] = (unsigned char)(((unsigned)i >> 8) & 0xFF);
            v = (unsigned short)((unsigned)rec[0] |
                                 ((unsigned)rec[1] << 8));
            e[2] = (unsigned char)v;            /* strh @0x659ba */
            e[3] = (unsigned char)(v >> 8);
            v = (unsigned short)((unsigned)rec[2] |
                                 ((unsigned)rec[3] << 8));
            e[4] = (unsigned char)v;            /* strh @0x659c0 */
            e[5] = (unsigned char)(v >> 8);
        }
        r4 = (unsigned short)(r4 + 1);          /* @0x659b6-be */
    }
    if (r4 == 0) {                              /* @0x659d0-2 */
        free(ent);                              /* bl 0x6bfc4 @0x65a34 */
        return;
    }
    for (k = r4 - 1; k >= 0; k--) {             /* @0x659d4-a2 */
        const unsigned char *e = ent + (size_t)k * 6;
        int id = (short)((unsigned)e[2] | ((unsigned)e[3] << 8));
        int count = (short)((unsigned)e[4] | ((unsigned)e[5] << 8));
        int idx = (signed char)e[0];            /* @0x659fa-a0 */

        inven_remove_item_use_idx(id, count, idx);
                                                /* bl 0x62f88 @0x65a02 */
    }
    for (k = 0, rec = ent; k < r4; k++, rec += 6) {
                                                /* @0x65a0c-30 */
        int id = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
        int count = (short)((unsigned)rec[4] |
                            ((unsigned)rec[5] << 8));

        inven_put_item(id, count, 0);           /* bl 0x65178 @0x65a24 */
    }
    free(ent);                                  /* bl 0x6bfc4 @0x65a34 */
}

/* --- u303: sortItemInven @ELF 0x65a40..0x65b5c ---------------------- *
 * Ver trazado completo en inventory.h. Prologo @0x65a40-62: push
 * {r4-r7,lr}; sub sp,#0x94; ancla GOT r5 = W(0x65b60) + pc 0x65a52 =
 * 0x14462 + 0x65a52 = 0x79eb4; memset(tmp, 0, 0x6a) blx 0x1ad10
 * @0x65a5e (r0 = sp+0x20); r6 = arg3 (kind) @0x65a44; r7 = arg1
 * @0x65a52 (solo para gather, SOBREESCRITO con arr @0x65ab6); [sp,8] =
 * arg2 (maxn) @0x65a4c; [sp,0x18] = arr @0x65a4a; canario [sp,0x8c] =
 * *(GOT 0x792f4) @0x65a56-5c (omitido). */
void inven_sort_item_inven(unsigned char *arr, int gather_n, int maxn,
                           int kind)
{
    unsigned char tmp[INVEN_RECORD_STRIDE];
    unsigned short *indices;
    int count, m, i, j;
    unsigned char *curp;

    memset(tmp, 0, INVEN_RECORD_STRIDE);        /* blx 0x1ad10 @0x65a5e */
    if (kind != 3)                              /* beq @0x65a64-6 */
        inven_gather_overlap_item(arr, gather_n);
                                                /* bl 0x65964 @0x65a6c */
    count = 0;                                  /* movs r4,#0 @0x65a70 */
    if ((unsigned)kind <= 3u) {                 /* cmp/bhi @0x65a72-4 */
        switch (kind) {                         /* jt uqi @0x6e990, identidad */
        case 0:
            curp = &inven_main_cur_size;        /* GOT 0x792e4 @0x65a80 */
            break;
        case 1:
            curp = &inven_stuff_cur_size;       /* GOT 0x794ac @0x65a84 */
            break;
        case 2:
            curp = &inven_card_cur_size;        /* GOT 0x794b0 @0x65a88 */
            break;
        default:
            curp = &inven_unk_11ebc3_cur;       /* GOT 0x7988c @0x65a8c */
            break;
        }
        count = (signed char)*curp;             /* ldrsb @0x65a92 */
    }

    indices = malloc((size_t)maxn * 2);         /* lsls#1/blx 0x1acb0 */
    for (i = 0; i < count; i++)                 /* @0x65aa2-b0 */
        indices[i] = (unsigned short)i;         /* strh @0x65aa4 */

    for (m = 0; m < count; m++) {               /* @0x65b40-4 */
        i = (unsigned short)(m + 1);            /* [sp,0xc] u16 @0x65ab2 */
        {
            unsigned char *pa = arr + (size_t)m * INVEN_RECORD_STRIDE;
                                                /* r7 @0x65ab6/65b32 */
            unsigned char *pb = arr +
                (size_t)(short)i * INVEN_RECORD_STRIDE;
                                                /* r6 @0x65ac4-ce */
            j = 0;                              /* [sp,0x14] @0x65ad0 */
            while (i + j < count) {             /* @0x65b26-2c */
                int ia = (short)((unsigned)pa[0] |
                                 ((unsigned)pa[1] << 8));
                int ib = (short)((unsigned)pb[0] |
                                 ((unsigned)pb[1] << 8));

                if (ia > ib) {                  /* @0x65adc-de */
                    unsigned short t;

                    memcpy(tmp, pb, INVEN_RECORD_STRIDE);
                                                /* blx 0x1ad04 @0x65ae6 */
                    memcpy(pb, pa, INVEN_RECORD_STRIDE);
                                                /* @0x65af0 */
                    memcpy(pa, tmp, INVEN_RECORD_STRIDE);
                                                /* @0x65afa */
                    t = indices[i + j];         /* ldrh @0x65b08 */
                    indices[i + j] = indices[m];
                                                /* @0x65b0c-14 */
                    indices[m] = t;             /* @0x65b16-1c */
                }
                pb += INVEN_RECORD_STRIDE;      /* @0x65b20 */
                j++;                            /* @0x65b22-4 */
            }
        }
    }
    free(indices);                              /* bl 0x6bfc4 @0x65b48 */
}

/* --- u304: sortAllItemInven @ELF 0x65b78..0x65bd2 ------------------- *
 * (symtab 0x5a B). Prologo @0x65b78-7c: push {r4,lr}; ancla GOT r4 =
 * W(0x65bd4) + pc 0x65b80 = 0x14334 + 0x65b80 = 0x79eb4 (misma ancla).
 * Gate @0x65b7e-80: arg0 != 0 -> sort del stash ANTES de los otros 3.
 * Las 4 llamadas a sortItemInven bl 0x65a40 (@0x65b92/65ba6/65bba/
 * 65bce) comparten patron: r0 = *(GOT slot) = base del array, r1 =
 * (s8)*(GOT slot de count) via ldrsb [r3, r1] con r1 = 0 (@0x65b8e/
 * 65ba2/65bb6/65bca — OJO: el gather_n del sort es el BYTE COUNT
 * ACTUAL con signo, NO 0; corrige la nota de u303), r2 = maxn, r3 =
 * kind: stash (arr GOT 0x7977c -> 0x11ebc4, count GOT 0x7988c ->
 * 0x11ebc3, maxn 0x40, kind 3, pool 0x65bd8 = 0xfffff8c8 y 0x65bdc =
 * 0xfffff9d8); main (0x792e8 -> 0x123b4a, 0x792e4 -> 0x123b49, 0x70,
 * 0, pools 0x65be0 = 0xfffff434 / 0x65be4 = 0xfffff430); stuff
 * (0x7961c -> 0x122e08, 0x794ac -> 0x122e07, 0x20, 1, pools 0x65be8 =
 * 0xfffff768 / 0x65bec = 0xfffff5f8); card (0x79314 -> 0x120646,
 * 0x794b0 -> 0x120645, 0x60, 2, pools 0x65bf0 = 0xfffff460 / 0x65bf4
 * = 0xfffff5fc). Cola @0x65bd2: pop {r4, pc}. Callers (XREFS pdc):
 * 0x35684/0x35df6/0x37426/0x3772e/0x3c71a/0x3caf6 — en el port, hook
 * m->sort_all_item_inven (ingamemenu.c). */
void inven_sort_all_item_inven(int with_stash)
{
    if (with_stash != 0)                        /* beq @0x65b7e-80 */
        inven_sort_item_inven(&inven_unk_11ebc4[0][0],
                              (signed char)inven_unk_11ebc3_cur,
                              0x40, 3);         /* bl 0x65a40 @0x65b92 */
    inven_sort_item_inven(&inven_main[0][0],
                          (signed char)inven_main_cur_size,
                          0x70, 0);             /* @0x65ba6 */
    inven_sort_item_inven(&inven_stuff[0][0],
                          (signed char)inven_stuff_cur_size,
                          0x20, 1);             /* @0x65bba */
    inven_sort_item_inven(&inven_card[0][0],
                          (signed char)inven_card_cur_size,
                          0x60, 2);             /* @0x65bce */
}

/* --- u139: itemUseFirstIdx @ELF 0x65344..0x6537a ------------------- *
 * r0 = arr (base de records 0x6a), r1 = count, r2 = id buscado.
 *   Prologo @0x65344-4e: r4 = 0 (desplazamiento negativo acumulado),
 *   r6 = 0x6a*r1 (muls @0x6534c), r3 = 0 (contador k), b 0x6536a (el
 *   bucle es while, chequea condicion ANTES de la 1a iteracion).
 *   Cuerpo @0x65350-8: r4 -= 0x6a; rec = arr + 0x6a*r1 + r4, es decir
 *   el record de indice count-1-k (barrido DESCENDENTE); rid =
 *   (s16)ldrsh [rec] @0x65354; si rid == r2 @0x65356-8: r1 -= 1
 *   @0x6535a, ret = (u8)(r1 - k) @0x6535c-60 y return (s8)ret via
 *   lsls 24/asrs 24 @0x65374-6 -> devuelve el INDICE del record
 *   encontrado (el de id igual mas cercano al final).
 *   No match: k = (u8)(k+1) @0x65364-8; condicion @0x6536a-70:
 *   (s8)k < r1 (count) -> otra vuelta; agotado -> r3 = 0xff
 *   @0x65372 y return -1 @0x65374-6. Sin llamadas ni globals: pura. */
int inven_item_use_first_idx(const unsigned char *arr, int count, int id)
{
    int k;

    for (k = 0; (signed char)k < count; k++) {  /* @0x6536a-70 */
        const unsigned char *rec = arr +
            (size_t)(count - 1 - k) * INVEN_RECORD_STRIDE;
        int rid = (short)((unsigned)rec[0] |
                          ((unsigned)rec[1] << 8));

        if (rid == id) {                        /* @0x65356-8 */
            return (signed char)(unsigned char)
                (count - 1 - k);                /* @0x6535a-62 */
        }
    }
    return -1;                                  /* @0x65372-6 */
}

/* getFoodGroupItemId @0x63a44..0x63b3a (u142, 1:1). map_data = el
 * puntero del mapData cargado (el asm lo lee de la var @0xbe2d6 via
 * GOT 0x79508: ldr r3,[pc] @0x63a48 + add r3,pc @0x63a50 + ldr r3,[r3]
 * @0x63a52; CORRECCION al trazado u138: NO es GOT 0x79308/0x106480);
 * cur_map = &currentFieldMap 0x110efe (GOT 0x79324). db = ITEM_DATA
 * (el asm lo carga del GOT 0x792e0 -> 0xeeaf0, igual que shop.c lo
 * modela como inv_itemdb). rng_get = getRandom 0x6baf4 (bl @0x63abe,
 * rng.c). @0x63a44-0x63b26:
 *   idx = (s16)*cur_map (ldrsh @0x63a56); entry = map_data + 0x24*idx
 *   (movs r1,#0x24 + muls @0x63a58-5c + adds @0x63a5e); group =
 *   (u16)ldrh [entry+0xc] @0x63a60 (r5), s16 en r2 @0x63a68-72;
 *   r6 = group & 1 (ands @0x63a6a) -> [sp,#4].
 *   Barrido 1 @0x63a76-0x63ab4 (ITEM_DATA .. +0x1e84 = 868*9, literal
 *   @0x63b34): por item, t = (s8)item[0] @0x63a78; t == 0x12 (cmp/bne
 *   @0x63a7a-c) -> g = (s16)group - 1 @0x63a7e; (unsigned)g <= 0xe
 *   (cmp/bhi @0x63a80-2): (group&1)==1 (ldr [sp,#4] + cmp @0x63a84-8) ->
 *   match (s8)item[2] == (s16)group @0x63a8a-90; resto -> match
 *   (s8)item[2] == g @0x63a94-9a; fuera de rango: (s16)group < 0 ->
 *   return -1 (cmp/blt @0x63a9e-a0 -> 0x63b20, literal 0xffff @0x63b38);
 *   group >= 0 -> match (s8)item[2] != -1 (adds #1 + beq @0x63aa2-a8;
 *   CORRECCION u138: match es != -1, no == -1). match -> count++ u16
 *   @0x63aaa-ae. count == 0 -> return -1 @0x63ab6-b8.
 *   n = (s16)count @0x63aba-c; pick = getRandom(n) + 1 (bl 0x6baf4
 *   @0x63abe-c2 + adds @0x63ac8).
 *   Barrido 2 @0x63ac4-0x63b1e: MISMA estructura pero con tipo 0x19
 *   (cmp/bne @0x63ad4-6; CORRECCION u138: NO es el mismo 0x12) y SIN el
 *   check group<0; match -> ord++ u16 @0x63afe-802; tras el predicado de
 *   cada 0x19, si pick == (s16)ord (lsls/asrs + cmp/beq @0x63b04-0a) ->
 *   return (s16)id (contador de items u16 @0x63b0c-10, retornado via
 *   lsls/asrs @0x63b22-4). Los no-0x19 saltan directos al avance
 *   (bne 0x63b0c) sin check de ordinal. Limite del barrido: (s16)id
 *   != 0xd9*4 = 868 (movs r7,#0xd9 + lsls #2 @0x63b14-1a, cmp/bne
 *   @0x63b1c-e). Agotado -> return -1 (cae en 0x63b20).
 *   Si #matches(0x12) != #matches(0x19), pick puede no alcanzarse:
 *   el binario devuelve -1 tal cual (conducta conservada). */
int inven_get_food_group_item_id(const unsigned char *map_data,
                                 const short *cur_map,
                                 const unsigned char *db)
{
    const unsigned char *it, *end;
    int idx, group, gs, g, v, count, n, pick, ord, id;

    if (!map_data || !cur_map || !db)
        return -1;                          /* sustitucion: NULL no
                                             * dereferenceable */
    idx = *cur_map;                         /* ldrsh r2,[r2] @0x63a56 */
    group = (int)(unsigned short)
        (*(const unsigned short *)(map_data + 0x24 * (size_t)idx + 0xc));
                                            /* muls @0x63a5c + adds
                                             * @0x63a5e + ldrh [r3,#0xc]
                                             * @0x63a60 (r5, u16) */
    gs = (short)group;                      /* lsls/asrs #16 @0x63a68-72
                                             * (r2, s16; el asm compara
                                             * con esta vista: cmp r2,#0
                                             * @0x63a9e y cmp r1,r2
                                             * @0x63a8e) */
    end = db + 0x1e84;                      /* ldr lit 0x1e84 @0x63a64-6c
                                             * + adds r7,r4,r3 @0x63a6c */
    count = 0;                              /* movs r0,#0 @0x63a6e */
    it = db;                                /* ldr r4,[r4] @0x63a62 */
    do {
        if ((int)(signed char)*it == 0x12) {/* ldrsb @0x63a78 + cmp/bne
                                             * @0x63a7a-c */
            v = (int)(signed char)it[2];    /* ldrsb [r3,#2] @0x63a8c/a96 */
            g = group - 1;                  /* subs r1,r2,#1 @0x63a7e */
            if ((unsigned)g <= 0xe) {       /* cmp/bhi @0x63a80-2 */
                if ((group & 1) == 1) {     /* ldr [sp,#4] + cmp #1
                                             * @0x63a84-8 */
                    if (v != gs)            /* cmp r1,r2 (r2 = (s16)
                                             * group); bne @0x63a8e */
                        goto next1;
                } else {
                    if (v != g)             /* cmp r6,r1; bne @0x63a98 */
                        goto next1;
                }
            } else {
                if (gs < 0)                 /* cmp r2,#0; blt 0x63b20
                                             * @0x63a9e-a0 */
                    return -1;
                if (v == -1)                /* adds #1 + beq @0x63aa6-8 */
                    goto next1;
            }
            count = (unsigned short)(count + 1);
                                            /* adds r0,#1 + lsls/lsrs
                                             * @0x63aaa-ae */
        }
next1:
        it += 9;                            /* adds r3,#9 @0x63ab0 */
    } while (it != end);                    /* cmp r3,r7; bne @0x63ab2-4 */
    if (count == 0)                         /* cmp/beq @0x63ab6-b8 */
        return -1;
    n = (short)count;                       /* lsls/asrs #16 @0x63aba-c */
    pick = rng_get(n) + 1;                  /* bl 0x6baf4 @0x63abe-c2 +
                                             * movs r6,#1 @0x63ac2 + adds
                                             * r0,#1 @0x63ac8 */
    gs = (short)group;                      /* lsls/asrs r1,r5,#16
                                             * @0x63ac4-cc (releido) */
    ord = 0;                                /* movs r3,#0 @0x63ac6 */
    id = 0;                                 /* adds r2,r3(0),#0 @0x63aca */
    it = db;
    do {
        if ((int)(signed char)*it == 0x19) {/* ldrsb @0x63ad2 + cmp/bne
                                             * @0x63ad4-6 */
            v = (int)(signed char)it[2];    /* ldrsb [r4,#2] @0x63ae4/aee */
            g = group - 1;                  /* subs r6,r1,#1 @0x63ad8 */
            if ((unsigned)g <= 0xe) {       /* cmp/bhi @0x63ada-0 */
                if ((group & 1) == 1) {     /* ands r5,r6 @0x63ace +
                                             * cmp r5,#1 @0x63ade-e0 */
                    if (v != gs)            /* cmp r6,r1 (r1 = (s16)
                                             * group); bne @0x63ae6 */
                        goto check2;
                } else {
                    if (v != g)             /* cmp r7,r6; bne @0x63af0 */
                        goto check2;
                }
            } else {
                if (v == -1)                /* adds #1 + beq @0x63afa-c */
                    goto check2;
            }
            ord = (unsigned short)(ord + 1);
                                            /* adds r3,#1 + lsls/lsrs
                                             * @0x63afe-802 */
check2:
            if (pick == (short)ord)         /* lsls/asrs r6 + cmp r0,r6
                                             * + beq @0x63b04-0a */
                return (short)id;           /* 0x63b22-4 (r2 = id) */
        }
        id = (unsigned short)(id + 1);      /* adds r2,#1 + lsls/lsrs
                                             * @0x63b0c-10 */
        it += 9;                            /* adds r4,#9 @0x63b16 */
    } while ((short)id != 0xd9 * 4);        /* movs r7,#0xd9 + lsls #2
                                             * @0x63b14-1a + cmp/bne
                                             * @0x63b1c-e */
    return -1;                              /* 0x63b20: literal 0xffff
                                             * @0x63b38 */
}

/* ---- useItem @0x63150..0x635b2 (u143) -------------------------------- */

/* useItem @ELF 0x63150..0x635b2 (Thumb, verificado con capstone; port
 * u143; SUBSISTEMAS lo marcaba FALTANTE y era el caller pendiente de las
 * tablas u114). push {r4-r7,lr}; r5 = GOT base 0x79eb4 (ldr [pc,#0x340]
 * @0x63152 -> W 0x16d58 @0x63494 + add r5,pc @0x63158, pc = 0x6315c).
 * Canary via *(GOT 0x792f4) (str @0x6315a-0x63168, cmp/blx __stack_chk_fail
 * @0x63580-8a): artefacto del host, omitido como en el resto del port.
 *   - r6 = arg3 slot (adds @0x6315e); r4 = arg2 unit (adds @0x63164);
 *     r7 = 0 (return value). id (arg1) < 0 (cmp/bge @0x6316a-e) ->
 *     return 0 (b 0x6357e con r7 = 0).
 *   - idx_use ([sp,0x14] = r7 en la cola) = slot (str @0x63174). it =
 *     getItemInvenType(id) bl 0x62930 @0x63170 (r0 = id). it == 0
 *     (cmp r0,r7; bne @0x63176-8) y slot < 0 (cmp/bge @0x6317a-c) ->
 *     idx_use = (s8)getSortIndex((s8)*sort_idx_10ea51) (movs r0,#0 +
 *     ldrsb @0x63180-4, *(GOT 0x796cc) = 0x10ea51; bl 0x630d4 @0x63186;
 *     lsls/asrs #0x18 @0x6318a-c). it != 0 y slot < 0 (cmp r6,#0; bge
 *     @0x63192-4) -> idx_use = (u8)*select_pocket (ldrb @0x6319a,
 *     *(GOT 0x796ec) = 0x10ea50).
 *   - idx = getItemUseDataIdx(id) bl 0x63124 @0x631a0 (u114); type =
 *     getItemUseDataType(id) bl 0x630f8 @0x631a8 (u114) -> [sp,0x10].
 *   - rec = *(GOT 0x79d70) = 0xe7ab2 + idx*8 (ldr [pc,#0x2f4] @0x631ac
 *     -> W 0xfffffebc @0x634a4; ldr @0x631b2; lsls #3 @0x631b0 + adds
 *     @0x631b4). r7 = (s16)rec[+4] + getRandom((s16)rec[+6] - (s16)
 *     rec[+4]) (ldrsh [r3,#4] @0x631b8, ldrsh [r3,#6] @0x631bc, subs
 *     @0x631be, bl 0x6baf4 @0x631c0, adds r7,r6,r0 @0x631c6; rng_get
 *     retorna 0 si n <= 0 y n.aleatorio % n si n > 0).
 *   - bonus pasivo (r6): base = (s8)my_skill[0x4d] (ldr r1 = *(GOT
 *     0x795ec) = 0x11c37f @0x631ca; adds r3,#0x4d @0x631ce; ldrb
 *     @0x631d0; lsls r2 = (s8)base @0x631d4). Si base > 0 (cmp r2,r6;
 *     ble 0x63204 @0x631d6-8): sum = (u8)(add_skill[0x4d] + base)
 *     (ldr r2 = *(GOT 0x797ec) = 0x11c31d @0x631dc-e2; adds r6,r6,r3
 *     @0x631e4; el truncado (u8) ocurre DESPUES del bl, en @0x631f2-4);
 *     pi = getPassiveSkillDetailDataIndex(0x4d) bl 0x569e0 @0x631e6
 *     (movs r0,#0x4d @0x631dc); fila = *(GOT 0x797f8) = 0xdd0ee + pi*5
 *     (lsls r2,r0,#2 + adds r0,r2,r0 @0x631ec-ee + adds @0x631f6);
 *     bonus = (u8)(fila[1] * sum + fila[2]) (ldrb/muls @0x631f8-fa +
 *     ldrb/adds @0x631fc-fe + lsls/lsrs @0x63200-2). base <= 0 ->
 *     bonus = 0 (r6 = 0 @0x631c8).
 *   - Switch type ([sp,0x10], u8): type > 0x14 (cmp #0x14; bhi
 *     0x63530 @0x63206-a) -> default; si no bl 0x6e9a4
 *     (__gnu_thumb1_case_uhi) @0x6320e, tabla u16 INLINE en 0x63212
 *     (lr tras el bl = 0x63212; destino = 0x63212 + (s16)tabla[type]*2):
 *     0->0x6323c, 1->0x6325e, 2->0x63290, 3->0x632aa, 4->0x632c2,
 *     5->0x63324, 6->0x6337e, 13->0x633a6, 14->0x63448, 15->0x634f8,
 *     18->0x6350a, 20->0x634fc; 7-12/16/17/19 -> 0x63530 (entry
 *     0x018f = default). Los casos 1 y 3 existen en el switch pero
 *     NINGUN item real de la tabla los alcanza (type 1 y 3 ausentes),
 *     igual que en el binario.
 *
 * Casos sobre la unit (r4; campos s32 +0x1c/+0x20 y +0x24/+0x28 =
 * cur/max, word +0xc0, acumulador s32 +0xc4; r6 = flag popup):
 *   T0 @0x6323c: r0 = r7 * (s8)bonus (lsls/asrs + muls @0x6323c-40);
 *     r0 /= 100 (movs r1,#0x64 + blx 0x6e9b8 __divsi3 @0x63242-4);
 *     r7 += r0 (adds @0x6324a) + cur[0x1c] (ldr @0x63248 + adds
 *     @0x6324e); [0x1c] = r7 (str @0x63252); r6 = 0 (movs @0x6324c);
 *     r7 > max[0x20] (ldr @0x63250 + cmp/bgt @0x63254-a) -> [0x1c] =
 *     max (str @0x6325a).
 *   T1 @0x6325e (sin item real): a = max[0x20] * r7 / 100 (ldr @0x6325e
 *     + adds r0,r7 + muls r0,r3,r0 @0x63262-4 + idiv @0x63268); r7 = a
 *     (adds @0x6326c); r0 = (s8)bonus * r7 / 100 (@0x6326e-76); r7 +=
 *     r0 + cur[0x1c] (@0x6327e-80); [0x1c] = r7 (str @0x63282); r6 = 0
 *     (@0x63284); r7 > max (cmp r7,r1 con r1 = [sp,0x10] = max guardado
 *     @0x63266; bgt @0x63286-c) -> [0x1c] = max.
 *   T2 @0x63290: r0 = (s8)bonus * r7 / 100 (@0x63290-98); r7 += r0 +
 *     cur[0x24] (ldr @0x6329c + adds @0x6329e/a2); [0x24] = r7 (str
 *     @0x632a4); r6 = 0 (@0x632a0); r7 > max[0x28] (ldr @0x632a6; via
 *     0x6331a: cmp r7,r3; bgt 0x63320) -> [0x24] = max.
 *   T3 @0x632aa (sin item real): a = max[0x28] * r7 / 100 (ldr @0x632aa
 *     + muls @0x632b0 + idiv @0x632b4); r7 = a (@0x632b8); r0 = (s8)
 *     bonus * r7 / 100 (@0x632ba-be; idiv via 0x63308-a); r7 += r0 +
 *     cur[0x24] (@0x63310-14); [0x24] = r7 (str @0x63318); r6 = 0
 *     (@0x63312); r7 > max (cmp con r3 = [sp,0x10] @0x63316/1a) ->
 *     [0x24] = max (0x63320).
 *   T4 @0x632c2: max1 = [0x20] (ldr @0x632c2); sb = (s8)bonus (lsls/asrs
 *     @0x632c4-6); a = max1 * r7 / 100 (muls r0,r1,r0 @0x632cc + idiv
 *     @0x632d0); b = sb * a / 100 (adds r0,r6 + muls r0,r2,r0 @0x632da-c
 *     + idiv @0x632de); add = a + b (ldr r3,[sp,0x18] + adds r0,r3,r0
 *     @0x632e2-e6); cur[0x1c] += add (ldr @0x632e8 + adds @0x632ea + str
 *     @0x632ec); cur > max1 (cmp r3,r1; ble 0x632f4 @0x632ee-f2) ->
 *     [0x1c] = max1; max2 = [0x28] (ldr @0x632f4); c = max2 * r7 / 100
 *     (muls @0x632fa + idiv @0x632fe); r7 = c (adds @0x63302); d = sb *
 *     r7 / 100 (@0x63304-a); r7 += d + cur[0x24] (@0x63310-14); [0x24]
 *     = r7 (str @0x63318); r6 = 0 (@0x63312); r7 > max2 (0x6331a-22) ->
 *     [0x24] = max2.
 *   T5 @0x63324 (volver al pueblo): *(u16*)0x106986 = currentFieldMap
 *     (ldr r2 = *(GOT 0x79324) = 0x110efe @0x6332a + ldrh/strh
 *     @0x63330-2; r6 = 0 @0x63328); X = *(u32*)0x11181c (ldr r4 = *(GOT
 *     0x79318) @0x63338 + ldr r3,[r4] @0x6333c); *(u16*)0x106984 = X[0x92]
 *     (ldrh @0x63342 + strh @0x63346); *(u16*)0x106982 = X[0x94] (ldrh
 *     @0x6334a + strh @0x6334e); *(u8*)0x106980 = 1 (gate byte id 0x30,
 *     strb @0x63356); *(u16*)0x110efc = 0 (nextFieldMap, strh r6 @0x6335c);
 *     X[0x92] = cOtP(0x19) (bl 0x60d04 @0x6335e + strh @0x63362; cOtP =
 *     (s16)(t*18+9), precedentes drop.c) y X[0x94] = cOtP(0x1e) (bl
 *     @0x63368 + strh @0x6336e); setGamePlayStatus(2) bl 0x22850
 *     @0x63372; setGameStatusGamePlaying() bl 0x4a8c4 @0x63378 (r0 = 0);
 *     -> post con r6 = 0.
 *   T6 @0x6337e: *(u8*)0x10e9d1 = 5 (strb @0x63386; *(GOT 0x79558));
 *     setGamePlayStatus(4) bl 0x22850 @0x63388; changeInGameMenu(0x16,1)
 *     bl 0x2cbb0 @0x63390; *(u32*)0x10e9cc = (s32)(s16)*(u16*)(*(u32*)
 *     0x10ea58) (ldr r2 = *(GOT 0x79624) @0x63398 + ldr r2,[r2]
 *     @0x6339c + ldrsh [r2,r6] @0x633a0 + str r2,[r3] @0x633a2 con r3 =
 *     *(GOT 0x7985c) = 0x10e9cc); -> b 0x6352c: r7 = 1 y return SIN
 *     remover item ni popup.
 *   T13 @0x633a6 (pergamino de warp): lvl = (s8)*t13_lvl (ldrb @0x633b2,
 *     *(GOT 0x794a4) = 0x11c5a1); wr = 0x100460 + lvl*0xc (movs r1,#0xc
 *     + muls @0x633aa-ba; *(GOT 0x79a9c) = 0x100460); w0..w3 = wr[0..3]
 *     (ldrh [r3,r2] @0x633bc + [r3,#2]/#4/#6 @0x633c0-8 -> [sp,0x10/0x18/
 *     0x20]); pos = *(u32*)(unit+0xc0) (ldr r2,[r6] @0x633da, r6 = unit);
 *     pos += (s16)*m1 - (s16)w0 (ldr r1 = *(GOT 0x79708) = 0x11c59c
 *     @0x633ce + ldrsh @0x633d2 + lsls/asrs w0 @0x633d4-6 + subs/adds
 *     @0x633d8-dc) + (s16)*m2 - (s16)w1 (0x11c596: ldr @0x633de-e4 +
 *     ldrsh @0x633ea + subs @0x633f2 + add ip @0x633f4) + (s16)*m3 -
 *     (s16)w2 (0x11c590: ldr @0x633ee-f6 + ldrsh @0x633fa + subs
 *     @0x63406-8) + (s16)*m4 - (s16)w3 (0x11c58a: ldr @0x6340c-e + ldrsh
 *     @0x63418 + subs @0x63424); *(u32*)(unit+0xc0) = pos (str @0x6342a);
 *     *m1 = w0 (strh @0x63410), *m2 = w1 (strh @0x63436), *m3 = w2 (strh
 *     @0x63442), *m4 = w3 (strh @0x63444); resetMyStat(unit) bl 0x5d174
 *     @0x6348e; -> r6 = 1 (via 0x63506).
 *   T14 @0x63448: sum = *(u32*)(unit+0xc4) (ldr @0x6344c); loop k = 0..
 *     0x61 (cmp r3,#0x62; bne @0x63460-2): old = (s8)my_skill[k] (ldrsb
 *     @0x63458, r1 = [sp,0x18] = 0x11c37f guardado @0x631d2); my_skill[k]
 *     = (u8)k (strb r0 @0x6345c); sum += old (adds @0x6345e);
 *     *(u32*)(unit+0xc4) = sum (str @0x63468); loop p = 0x10ff9e ..
 *     +0x50 paso 0xa (ldr r3 = *(GOT 0x795c4) @0x6346a-70 + adds
 *     r0,#0x50 @0x63476 + cmp/bne @0x63488-a; 8 records): (s8)*p == 3
 *     (ldrsb @0x6347a + cmp #3 @0x6347c) -> *p = 0 (strb @0x63480),
 *     *(u16*)(p+2) = 0xffff (rsbs r1,#1 @0x63472 + strh @0x63482),
 *     *(u16*)(p+6) = 0 (strh @0x63484); resetMyStat(unit); -> r6 = 1.
 *   T15 @0x634f8 / T20 @0x634fc (cola compartida @0x634fe): ctr = *(GOT
 *     0x792f8) = 0x123b48 (T15) / *(GOT 0x79828) = 0x11ebc2 (T20); *ctr
 *     += 0x10 (ldrb @0x63500 + adds @0x63502 + strb @0x63504); r6 = 1
 *     (movs @0x63506); -> post.
 *   T18 @0x6350a: *(u8*)0x10e9d1 = 0 (strb @0x63514); setGamePlayStatus(4)
 *     bl 0x22850 @0x63516; changeInGameMenu(0x16,1) bl 0x2cbb0 @0x6351e;
 *     *(u8*)0x10ea51 = (u8)idx_use (ldrb [r1(0x14),r7(sp)] @0x63526 + strb
 *     @0x6352a); -> b 0x6352c: r7 = 1 y return SIN remover item ni popup.
 *   default (7-12/16/17/19 y > 0x14) @0x63530: r6 = 0; -> post.
 *
 * Post (0x63532, salvo T6/T18): inven_remove_item_use_idx(id, 1,
 * (s8)idx_use) bl 0x62f88 @0x6353c (ldr r7 = [sp,0x14] @0x63532; ldr
 * r0 = [sp,0x1c] @0x63534; movs r1,#1 @0x63536; lsls/asrs #0x18
 * @0x63538-a); r7 = 1 (movs @0x63540). Si r6 != 0 (cmp/beq @0x63542-4;
 * casos 13/14/15/20): popup con nombre del item: s1 =
 * getLocalizedString(0xf69ad + id*0x2d) (ldr r6 = [sp,0x1c] @0x63546;
 * movs r0,#0x2d + muls @0x6354a-c; ldr r3 = *(GOT 0x792fc) = 0xf69ad
 * @0x6354e-0; bl 0x1cc74 @0x63552); s2 = getLocalizedString("KEY_STR_1962")
 * (ldr r0 = W 0x13e78 + add r0,pc @0x63558-5a = 0x773d6; bl @0x6355c);
 * sprintf(sp+0x34, "%s %s" @0x75d7e (ldr r1 = W 0x12814 + add r1,pc
 * @0x63560-6), s1, s2) blx 0x1ad34 @0x6356a; setPopupInfo(0, -1, buf,
 * 0xfff9d7, -1, 1) bl 0x2b334 @0x6357a (rsbs r1,r7,#0 @0x6356e con
 * r7 = 1; movs r0,#0 @0x63570; r2 = sp+0x34 @0x63572; ldr r3 = W 0xfff9d7
 * @0x63574 (literal @0x635b0); [sp] = -1 (str @0x63576); [sp,#4] = 1 (str
 * @0x63578)). Return r7 (0 si id < 0; 1 en otro caso). */
int inven_use_item(int id, void *unit, int slot, InvenUseItemEnv *env)
{
    unsigned char *u = (unsigned char *)unit;   /* r4 */
    int idx_use;                                /* [sp,0x14] / r7 */
    int r6 = 0;                                 /* flag popup */
    int ret = 0;                                /* r7 */
    const short *tab;
    int idx, type, rmin, rmax, rnd, bonus;

    if (id < 0)                                 /* cmp r0,r7; bge
                                                 * @0x6316a-e */
        return 0;                               /* b 0x6357e */

    idx_use = slot;                             /* str r6,[sp,#0x14]
                                                 * @0x63174 */
    if (inven_get_item_inven_type(id) == 0) {   /* bl 0x62930 @0x63170;
                                                 * cmp/bne @0x63176-8 */
        if (slot < 0)                           /* cmp r6,r7; bge
                                                 * @0x6317a-c */
            idx_use = (signed char)question_get_sort_index(
                (signed char)env->sort_idx_10ea51[0]);
                                                /* movs r0,#0 + ldrsb
                                                 * @0x63180-4 + bl 0x630d4
                                                 * @0x63186 + lsls/asrs
                                                 * #0x18 @0x6318a-c */
    } else {
        if (slot < 0)                           /* cmp r6,#0; bge
                                                 * @0x63192-4 */
            idx_use = env->select_pocket[0];    /* ldrb @0x6319a */
    }

    idx = inven_get_item_use_data_idx(id);      /* bl 0x63124 @0x631a0 */
    type = inven_get_item_use_data_type(id);    /* bl 0x630f8 @0x631a8 */

    tab = env->use_tab ? env->use_tab
                       : (const short *)INVEN_USE_ITEM_TAB;
                                                /* ldr r3 = *(GOT 0x79d70)
                                                 * @0x631b2 */
    rmin = tab[idx * 4 + 2];                    /* ldrsh [r3,#4] @0x631b8 */
    rmax = tab[idx * 4 + 3];                    /* ldrsh [r3,#6] @0x631bc */
    rnd = rng_get(rmax - rmin);                 /* subs @0x631be + bl
                                                 * 0x6baf4 @0x631c0 */
    ret = rmin + rnd;                           /* adds r7,r6,r0
                                                 * @0x631c6 */

    bonus = 0;                                  /* movs r6,#0 @0x631c8 */
    {
        int base = (signed char)env->my_skill[0x4d];
                                                /* ldr r1 @0x631ca + adds
                                                 * #0x4d @0x631ce + ldrb
                                                 * @0x631d0 + lsls/asrs
                                                 * @0x631d4 */
        if (base > 0) {                         /* cmp r2,r6; ble
                                                 * @0x631d6-8 */
            int sum = env->add_skill[0x4d] + base;
                                                /* ldr r2 @0x631dc-e2 +
                                                 * adds r6,r6,r3 @0x631e4 */
            int pi = env->get_passive_skill_detail_index(0x4d);
                                                /* bl 0x569e0 @0x631e6 */
            const uint8_t *row = env->passive_detail + pi * 5;
                                                /* lsls #2 + adds @0x631ec-ee
                                                 * + adds @0x631f6 */
            bonus = (uint8_t)((unsigned)sum & 0xFFu);
                                                /* lsls/lsrs #0x18
                                                 * @0x631f2-4 (tras el bl) */
            bonus = (uint8_t)((unsigned)row[1] * (unsigned)bonus +
                              (unsigned)row[2]);
                                                /* ldrb/muls @0x631f8-fa +
                                                 * ldrb/adds @0x631fc-fe +
                                                 * lsls/lsrs @0x63200-2 */
        }
    }

    if (type > 0x14) {                          /* cmp #0x14; bhi
                                                 * @0x63206-a */
        r6 = 0;                                 /* 0x63530 */
    } else {
        switch (type) {                         /* case_uhi, tabla u16
                                                 * inline @0x63212 */
        case 0: {                               /* 0x6323c */
            int addv = ret * (int)(signed char)bonus;
                                                /* lsls/asrs r0 @0x6323c-e
                                                 * + muls r0,r7,r0 @0x63240 */
            addv /= 100;                        /* movs r1,#0x64 + blx
                                                 * 0x6e9b8 @0x63242-4 */
            ret += addv;                        /* adds r7,r7,r0
                                                 * @0x6324a */
            ret += *(int32_t *)(u + 0x1c);      /* ldr r3,[r4,#0x1c]
                                                 * @0x63248 + adds @0x6324e */
            *(int32_t *)(u + 0x1c) = (int32_t)ret;
                                                /* str @0x63252 */
            r6 = 0;                             /* movs r6,#0 @0x6324c */
            if (ret > *(int32_t *)(u + 0x20))   /* ldr r3,[r4,#0x20]
                                                 * @0x63250 + cmp/bgt
                                                 * @0x63254-a */
                *(int32_t *)(u + 0x1c) = *(int32_t *)(u + 0x20);
                                                /* str @0x6325a */
            break;
        }
        case 1: {                               /* 0x6325e (sin item
                                                 * real) */
            int max1 = *(int32_t *)(u + 0x20);  /* ldr r3,[r4,#0x20] */
            int a = max1 * ret / 100;           /* adds r0,r7 + muls
                                                 * r0,r3,r0 @0x63262-4 +
                                                 * idiv @0x63268 */
            int b;
            ret = a;                            /* adds r7,r0,#0
                                                 * @0x6326c */
            b = (int)(signed char)bonus * ret / 100;
                                                /* lsls/asrs + muls
                                                 * @0x6326e-72 + idiv
                                                 * @0x63276 */
            ret += b;                           /* adds r7,r7,r0
                                                 * @0x6327e */
            ret += *(int32_t *)(u + 0x1c);      /* ldr r3,[r4,#0x1c]
                                                 * @0x6327a + adds @0x63280 */
            *(int32_t *)(u + 0x1c) = (int32_t)ret;
                                                /* str @0x63282 */
            r6 = 0;                             /* movs r6,#0 @0x63284 */
            if (ret > max1)                     /* cmp r7,r1 ([sp,0x10] =
                                                 * max1 guardado @0x63266);
                                                 * bgt @0x63286-c */
                *(int32_t *)(u + 0x1c) = max1;  /* str @0x6328c */
            break;
        }
        case 2: {                               /* 0x63290 */
            int addv = ret * (int)(signed char)bonus / 100;
                                                /* lsls/asrs + muls
                                                 * @0x63290-4 + idiv
                                                 * @0x63298 */
            int max2 = *(int32_t *)(u + 0x28);  /* ldr r3,[r4,#0x28]
                                                 * @0x632a6 */
            ret += addv;                        /* adds r7,r7,r0
                                                 * @0x6329e */
            ret += *(int32_t *)(u + 0x24);      /* ldr r3,[r4,#0x24]
                                                 * @0x6329c + adds @0x632a2 */
            *(int32_t *)(u + 0x24) = (int32_t)ret;
                                                /* str @0x632a4 */
            r6 = 0;                             /* movs r6,#0 @0x632a0 */
            if (ret > max2)                     /* 0x6331a-0x63322 */
                *(int32_t *)(u + 0x24) = max2;
            break;
        }
        case 3: {                               /* 0x632aa (sin item
                                                 * real) */
            int max2 = *(int32_t *)(u + 0x28);  /* ldr r2,[r4,#0x28] */
            int a = max2 * ret / 100;           /* muls r0,r2,r0 @0x632b0
                                                 * + idiv @0x632b4 */
            int b;
            ret = a;                            /* adds r7,r0,#0
                                                 * @0x632b8 */
            b = (int)(signed char)bonus * ret / 100;
                                                /* muls @0x632be + idiv via
                                                 * 0x63308-a */
            ret += b;                           /* adds r7,r7,r0
                                                 * @0x63310 */
            ret += *(int32_t *)(u + 0x24);      /* ldr r3,[r4,#0x24]
                                                 * @0x6330e + adds @0x63314 */
            *(int32_t *)(u + 0x24) = (int32_t)ret;
                                                /* str @0x63318 */
            r6 = 0;                             /* movs r6,#0 @0x63312 */
            if (ret > max2)                     /* cmp r7,r3 ([sp,0x10] =
                                                 * max2 guardado @0x632b2);
                                                 * 0x6331a-22 */
                *(int32_t *)(u + 0x24) = max2;
            break;
        }
        case 4: {                               /* 0x632c2 */
            int max1 = *(int32_t *)(u + 0x20);  /* ldr r1,[r4,#0x20] */
            int sb = (int)(signed char)bonus;   /* lsls/asrs r6
                                                 * @0x632c4-6 */
            int a = max1 * ret / 100;           /* adds r0,r7 + muls
                                                 * r0,r1,r0 @0x632cc + idiv
                                                 * @0x632d0 */
            int b = sb * a / 100;               /* adds r0,r6 + muls
                                                 * r0,r2,r0 @0x632da-c +
                                                 * idiv @0x632de */
            int addv = a + b;                   /* ldr r3,[sp,#0x18] +
                                                 * adds r0,r3,r0 @0x632e2-e6 */
            int cur = *(int32_t *)(u + 0x1c);   /* ldr r3,[r4,#0x1c]
                                                 * @0x632e8 */
            int max2, c, cur2;
            cur += addv;                        /* adds r3,r0,r3
                                                 * @0x632ea */
            *(int32_t *)(u + 0x1c) = (int32_t)cur;
                                                /* str @0x632ec */
            if (cur > max1)                     /* cmp r3,r1; ble
                                                 * @0x632ee-f2 */
                *(int32_t *)(u + 0x1c) = max1;  /* str @0x632f2 */
            max2 = *(int32_t *)(u + 0x28);      /* ldr r2,[r4,#0x28]
                                                 * @0x632f4 */
            c = max2 * ret / 100;               /* adds r0,r7 + muls
                                                 * r0,r2,r0 @0x632fa + idiv
                                                 * @0x632fe */
            ret = c;                            /* adds r7,r0,#0
                                                 * @0x63302 */
            ret += sb * ret / 100;              /* adds r0,r6 + muls
                                                 * r0,r7,r0 @0x63304-6 +
                                                 * idiv @0x6330a + adds
                                                 * r7,r7,r0 @0x63310 */
            cur2 = *(int32_t *)(u + 0x24);      /* ldr r3,[r4,#0x24]
                                                 * @0x6330e */
            ret += cur2;                        /* adds r7,r7,r3
                                                 * @0x63314 */
            *(int32_t *)(u + 0x24) = (int32_t)ret;
                                                /* str @0x63318 */
            r6 = 0;                             /* movs r6,#0 @0x63312 */
            if (ret > max2)                     /* 0x6331a-22 */
                *(int32_t *)(u + 0x24) = max2;
            break;
        }
        case 5: {                               /* 0x63324 */
            uintptr_t X;
            *env->t5_106986 = *env->t5_cur_map;
                                                /* ldr r2 = *(GOT 0x79324)
                                                 * @0x6332a + ldrh/strh
                                                 * @0x63330-2 */
            X = (uintptr_t)*env->t5_leader_ptr; /* ldr r4 = *(GOT 0x79318)
                                                 * @0x63338 + ldr r3,[r4]
                                                 * @0x6333c */
            *env->t5_106984 = *(const uint16_t *)(X + 0x92);
                                                /* ldrh @0x63342 + strh
                                                 * @0x63346 */
            *env->t5_106982 = *(const uint16_t *)(X + 0x94);
                                                /* ldrh @0x6334a + strh
                                                 * @0x6334e */
            *env->t5_106980 = 1;                /* strb @0x63356 */
            *env->t5_next_map = 0;              /* strh r6 @0x6335c */
            *(uint16_t *)(X + 0x92) =
                (uint16_t)(int16_t)(0x19 * 18 + 9);
                                                /* cOtP(0x19): bl 0x60d04
                                                 * @0x6335e + strh @0x63362 */
            *(uint16_t *)(X + 0x94) =
                (uint16_t)(int16_t)(0x1e * 18 + 9);
                                                /* cOtP(0x1e): bl @0x63368
                                                 * + strh @0x6336e */
            env->gps_count++;                   /* bl 0x22850 @0x63372 */
            env->last_gps = 2;
            if (env->set_game_play_status)
                env->set_game_play_status(2);
            env->gsgp_count++;                  /* bl 0x4a8c4 @0x63378 */
            if (env->set_game_status_game_playing)
                env->set_game_status_game_playing();
            r6 = 0;
            break;
        }
        case 6:                                 /* 0x6337e */
            *env->t6_10e9d1 = 5;                /* strb @0x63386 */
            env->gps_count++;                   /* bl 0x22850 @0x63388 */
            env->last_gps = 4;
            if (env->set_game_play_status)
                env->set_game_play_status(4);
            env->cigm_count++;                  /* bl 0x2cbb0 @0x63390 */
            env->last_cigm_state = 0x16;
            env->last_cigm_init = 1;
            if (env->change_in_game_menu)
                env->change_in_game_menu(0x16, 1);
            {
                const uint16_t *rp = *env->t6_rec_ptr;
                *env->t6_used_id = (uint32_t)(int32_t)(int16_t)*rp;
            }
                                                /* ldr r2,[r2] @0x6339c +
                                                 * ldrsh @0x633a0 + str
                                                 * @0x633a2 */
            return 1;                           /* b 0x6352c: movs r7,#1
                                                 * @0x6352c + b 0x6357e */
        case 13: {                              /* 0x633a6 */
            int lvl = (int)(signed char)env->t13_lvl[0];
                                                /* ldrb @0x633b2 + lsls/asrs
                                                 * @0x633b6-8 */
            const uint16_t *wr = env->t13_tab + (size_t)lvl * 6;
                                                /* movs r1,#0xc + muls
                                                 * @0x633aa-ba */
            int w0 = wr[0], w1 = wr[1], w2 = wr[2], w3 = wr[3];
                                                /* ldrh [r3,r2] @0x633bc +
                                                 * [r3,#2]/#4/#6 @0x633c0-8 */
            int32_t pos = *(int32_t *)(u + 0xc0);
                                                /* ldr r2,[r6] @0x633da */
            pos += (int)(int16_t)*env->t13_m1 - (int)(int16_t)w0;
                                                /* ldrsh @0x633d2 + subs/
                                                 * adds @0x633d8-dc */
            pos += (int)(int16_t)*env->t13_m2 - (int)(int16_t)w1;
                                                /* 0x633ea-f4 */
            pos += (int)(int16_t)*env->t13_m3 - (int)(int16_t)w2;
                                                /* 0x633fa-0x63408 */
            pos += (int)(int16_t)*env->t13_m4 - (int)(int16_t)w3;
                                                /* 0x63418-0x63428 */
            *(int32_t *)(u + 0xc0) = pos;       /* str @0x6342a */
            *env->t13_m1 = (uint16_t)w0;        /* strh @0x63410 */
            *env->t13_m2 = (uint16_t)w1;        /* strh @0x63436 */
            *env->t13_m3 = (uint16_t)w2;        /* strh @0x63442 */
            *env->t13_m4 = (uint16_t)w3;        /* strh @0x63444 */
            env->rms_count++;                   /* bl 0x5d174 @0x6348e */
            env->last_rms_unit = unit;
            if (env->reset_my_stat)
                env->reset_my_stat(unit);
            r6 = 1;                             /* via 0x63506 */
            break;
        }
        case 14: {                              /* 0x63448 */
            int32_t sum = *(int32_t *)(u + 0xc4);
                                                /* ldr r2,[r3] @0x6344c */
            int k;
            for (k = 0; k < 0x62; k++) {        /* cmp r3,#0x62; bne
                                                 * @0x63460-2 */
                int old = (signed char)env->my_skill[k];
                                                /* ldrsb @0x63458 */
                env->my_skill[k] = (uint8_t)k;  /* strb r0 @0x6345c */
                sum += old;                     /* adds r2,r2,r6 @0x6345e */
            }
            *(int32_t *)(u + 0xc4) = sum;       /* str @0x63468 */
            {
                uint8_t *p = env->t14_tab;      /* ldr r3 = *(GOT 0x795c4)
                                                 * @0x6346a-70 */
                uint8_t *end = p + 0x50;        /* adds r0,#0x50 @0x63476 */
                for (; p != end; p += 0xa) {    /* cmp r3,r0; bne
                                                 * @0x63488-a */
                    if ((signed char)*p == 3) { /* ldrsb @0x6347a + cmp #3
                                                 * @0x6347c */
                        *p = 0;                 /* strb r2 @0x63480 */
                        *(uint16_t *)(p + 2) = 0xffff;
                                                /* rsbs r1,#1 @0x63472 +
                                                 * strh @0x63482 */
                        *(uint16_t *)(p + 6) = 0;
                                                /* strh @0x63484 */
                    }
                }
            }
            env->rms_count++;                   /* bl 0x5d174 @0x6348e */
            env->last_rms_unit = unit;
            if (env->reset_my_stat)
                env->reset_my_stat(unit);
            r6 = 1;                             /* via 0x63506 */
            break;
        }
        case 15:                                /* 0x634f8 */
            *env->t15_ctr += 0x10;              /* ldrb/adds/strb
                                                 * @0x63500-4 */
            r6 = 1;                             /* movs r6,#1 @0x63506 */
            break;
        case 18:                                /* 0x6350a */
            *env->t6_10e9d1 = 0;                /* strb @0x63514 */
            env->gps_count++;                   /* bl 0x22850 @0x63516 */
            env->last_gps = 4;
            if (env->set_game_play_status)
                env->set_game_play_status(4);
            env->cigm_count++;                  /* bl 0x2cbb0 @0x6351e */
            env->last_cigm_state = 0x16;
            env->last_cigm_init = 1;
            if (env->change_in_game_menu)
                env->change_in_game_menu(0x16, 1);
            *env->sort_idx_10ea51 = (uint8_t)idx_use;
                                                /* ldrb [r1,r7] @0x63526 +
                                                 * strb @0x6352a */
            return 1;                           /* movs r7,#1 @0x6352c +
                                                 * b 0x6357e */
        case 20:                                /* 0x634fc */
            *env->t20_ctr += 0x10;              /* cola compartida
                                                 * @0x634fe-0x63504 */
            r6 = 1;
            break;
        default:                                /* 7-12/16/17/19 y
                                                 * > 0x14 */
            r6 = 0;                             /* movs r6,#0 @0x63530 */
            break;
        }
    }

    inven_remove_item_use_idx(id, 1, (signed char)idx_use);
                                                /* bl 0x62f88 @0x6353c:
                                                 * r0 = id, r1 = 1,
                                                 * r2 = (s8)[sp,0x14] */
    ret = 1;                                    /* movs r7,#1 @0x63540 */
    if (r6 != 0) {                              /* cmp r6,#0; beq
                                                 * @0x63542-4 */
        const char *s1, *s2;
        char buf[128];
        s1 = env->get_localized_string
            ? env->get_localized_string(
                  (const char *)(uintptr_t)(INVEN_USE_STR_BASE +
                                (ptrdiff_t)id * 0x2d))
            : (const char *)(uintptr_t)(INVEN_USE_STR_BASE +
                            (ptrdiff_t)id * 0x2d);
                                                /* muls @0x6354a + ldr
                                                 * *(GOT 0x792fc) @0x6354e
                                                 * + adds @0x63550 + bl
                                                 * 0x1cc74 @0x63552 */
        s2 = env->get_localized_string
            ? env->get_localized_string(
                  (const char *)(uintptr_t)INVEN_USE_STR_1962)
            : (const char *)(uintptr_t)INVEN_USE_STR_1962;
                                                /* ldr r0 = 0x13e78 + add
                                                 * r0,pc @0x63558-5a + bl
                                                 * @0x6355c */
        sprintf(buf, "%s %s", s1, s2);          /* ldr r1 = "%s %s"
                                                 * @0x63560-6 + blx
                                                 * 0x1ad34 @0x6356a */
        env->popup_count++;                     /* bl 0x2b334 @0x6357a */
        env->popup_a = 0;
        env->popup_b = -1;                      /* rsbs r1,r7,#0 @0x6356e */
        env->popup_str = (uintptr_t)buf;
        env->popup_c = (int)0xfff9d7;           /* literal @0x635b0 */
        env->popup_d = -1;                      /* [sp] @0x63576 */
        env->popup_e = 1;                       /* [sp,#4] @0x63578 */
        if (env->set_popup_info)
            env->set_popup_info(0, -1, buf, (int)0xfff9d7, -1, 1);
    }
    return ret;                                 /* adds r0,r7,#0
                                                 * @0x6357e */
}

/* checkUseStatInit @ELF 0x635b4..0x63614 (u145): r2 = (s8)*lvl
 * (ldrb @0x635c4 + asrs @0x635ca), wr = warp_tab + lvl*0xc
 * (muls r2,r4 @0x635ce), y cuatro checks espejo vs warp con cmp+bgt
 * (ldrsh @0x635d2/0x635e2/0x635f0/0x63600 vs [wr+0/2/4/6]); el primer
 * espejo > warp retorna 1 (r0 = 1 @0x635d6, bgt @0x635d8/0x635e8/
 * 0x635f6/0x63610), si no movs r0,#0 @0x6360e -> 0. */
int inven_check_use_stat_init(const uint8_t *lvl, const uint16_t *m1,
                              const uint16_t *m2, const uint16_t *m3,
                              const uint16_t *m4,
                              const uint16_t *warp_tab)
{
    const uint16_t *wr = warp_tab + (ptrdiff_t)(signed char)*lvl * 6;
    const uint16_t *m[4];                       /* espejos m1..m4 */
    int i;

    m[0] = m1;
    m[1] = m2;
    m[2] = m3;
    m[3] = m4;
    for (i = 0; i < 4; i++) {                   /* checks @0x635d2..0x6360c */
        if ((int16_t)*m[i] > (int16_t)wr[i])
            return 1;                           /* bgt -> r0 = 1 */
    }
    return 0;                                   /* movs r0,#0 @0x6360e */
}

/* ---- Clúster cooltime de quickSlot + pos de equip + set id (u280) ----- */

/* m_nInvenCooltimeCounter @0x110198 (GOT 0x79af8). */
int inven_cooltime_counter;             /* 0x110198 (.bss -> 0) */

/* setInvenCooltimeCounter @0x4f204: *(u32*)0x110198 = v. */
void inven_set_cooltime_counter(int v)
{
    inven_cooltime_counter = v;         /* str @0x4f20a */
}

/* getInvenCooltimeCounter @0x4f214. */
int inven_get_cooltime_counter(void)
{
    return inven_cooltime_counter;      /* ldr @0x4f21a */
}

/* checkInvenItemUse @ELF 0x4f224..0x4f286 (Thumb, verificado con
 * capstone; contract_inventario §2.5, u172). r0 = itemIdx.
 * GOT base r2 = 0x2ac84 + pc(0x4f22e) = 0x79eb4; tab = *(GOT 0x795c4)
 * = 0x10ff9e (lit 0xfffff710 @0x4f28c) = inven_copy_tab; ITEM_DATA via
 * GOT 0x792e0 (lit 0xfffff42c @0x4f290). Loop 8 records de 0xa:
 *   (s8)rec[0] == 3 -> siguiente (@0x4f23a-c);
 *   slotItem = (s16)rec[2] (ldrsh [r3,#2] @0x4f246);
 *   (s8)ITEM_DATA[9*itemIdx] != (s8)ITEM_DATA[9*slotItem] -> siguiente
 *   (ldrsb cmp bne @0x4f250-6);
 *   (s16)rec[6] > 0 -> return 0 (bgt @0x4f25e -> movs r0,#0 @0x4f282).
 * Tras el loop: group = (s8)ITEM_DATA[9*itemIdx] @0x4f26e; != 0x1a ->
 * return 1 (movs r0,#1 @0x4f270). == 0x1a: c = getInvenCooltimeCounter()
 * bl 0x4f214 @0x4f276; r0 = (u32)(c | (c-1)) >> 31 (LSRS LOGICO
 * @0x4f27e) = 1 sii c <= 0. */
int inven_check_item_use(int item_idx)
{
    const unsigned char *rec = inven_copy_tab;
    const unsigned char *end = inven_copy_tab + 0x50;
    int group;

    for (; rec != end; rec += 0xa) {    /* @0x4f236-0x4f264 */
        int slot_item, cool;

        if ((signed char)rec[0] == 3)   /* ldrsb cmp beq @0x4f238-c */
            continue;
        slot_item = (short)(rec[2] | (rec[3] << 8));
        if ((signed char)ITEM_DATA[item_idx * 9] !=
            (signed char)ITEM_DATA[slot_item * 9])
            continue;                   /* ldrsb cmp bne @0x4f250-6 */
        cool = (short)(rec[6] | (rec[7] << 8));
        if (cool > 0)                   /* ldrsh cmp bgt @0x4f25a-e */
            return 0;
    }
    group = (signed char)ITEM_DATA[item_idx * 9];
    if (group != 0x1a)                  /* cmp #0x1a; bne @0x4f272-4 */
        return 1;                       /* movs r0,#1 @0x4f270 */
    {
        int c = inven_get_cooltime_counter();
        return (unsigned)(c | (c - 1)) >> 31;   /* orrs + LSRS #0x1f */
    }
}

/* setInvenSameGroupTypeCooltime @ELF 0x4f294..0x4f30a (Thumb, verificado
 * con capstone; contract_inventario §2.6, u172, CON CORRECCION binaria:
 * el set del contador 0x3c ocurre cuando NO se encontro ningun slot
 * (cmp r1,#0 / bne @0x4f2e8-ea salta si found != 0), no "si found").
 * Mismo tab/GOT que checkInvenItemUse. Loop 8 records de 0xa:
 *   (s8)rec[0] == 3 -> siguiente (@0x4f2b2-4);
 *   (s8)ITEM_DATA[9*(s16)rec[2]] != (s8)ITEM_DATA[9*itemIdx] -> sig.;
 *   (s16)rec[6] > 0 -> siguiente (@0x4f2d4-6);
 *   rec[6] = 0x3c; rec[8] = 0x3c (strh x2 @0x4f2d8-da); found = 1.
 * Tras el loop: found == 0 Y (s8)ITEM_DATA[9*itemIdx] == 0x1a Y
 * getInvenCooltimeCounter() == 0 -> setInvenCooltimeCounter(0x3c)
 * (@0x4f2e8-0x4f304). */
void inven_set_same_group_type_cooltime(int item_idx)
{
    unsigned char *rec = inven_copy_tab;
    unsigned char *end = inven_copy_tab + 0x50;
    int found = 0;

    for (; rec != end; rec += 0xa) {    /* @0x4f2ae-0x4f2e4 */
        int slot_item, cool;

        if ((signed char)rec[0] == 3)
            continue;
        slot_item = (short)(rec[2] | (rec[3] << 8));
        if ((signed char)ITEM_DATA[slot_item * 9] !=
            (signed char)ITEM_DATA[item_idx * 9])
            continue;
        cool = (short)(rec[6] | (rec[7] << 8));
        if (cool > 0)
            continue;
        rec[6] = 0x3c;                  /* strh @0x4f2d8 (halfword: +6 y +7) */
        rec[7] = 0;
        rec[8] = 0x3c;                  /* strh @0x4f2da (halfword: +8 y +9) */
        rec[9] = 0;
        found = 1;                      /* movs r1,#1 @0x4f2dc */
    }
    if (found != 0)                     /* cmp r1,#0; bne @0x4f2e8-ea */
        return;
    if ((signed char)ITEM_DATA[item_idx * 9] != 0x1a)
        return;                         /* cmp #0x1a; bne @0x4f2f6-8 */
    if (inven_get_cooltime_counter() != 0)
        return;                         /* cmp #0; bne @0x4f2fe-0x4f300 */
    inven_set_cooltime_counter(0x3c);   /* movs r0,#0x3c + bl @0x4f302-4 */
}

/* getEquipItemPosFromInvenItem @ELF 0x639c4..0x639e8 (Thumb, verificado
 * con capstone; contract_inventario §3.2, u173). id = (s16)pItem[0];
 * type = (u8)ITEM_DATA[9*id]; > 0x10 -> return -1 (movs r0,#0xff
 * @0x639ca + lsls/asrs @0x639e2-4); si no POS_TABLE[type] (s8), tabla
 * @0x77a0e (anchor add r3,pc @0x639dc = 0x639e0 + 0x14008 + 0x26). */
static const signed char EQUIP_POS_TABLE[17] = {
    3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 6, 1, 7, 5, 0, 2, 2,
};

int inven_get_equip_item_pos(const unsigned char *pitem)
{
    int id = (short)(pitem[0] | (pitem[1] << 8));   /* ldrsh @0x639c8 */
    unsigned char type = ITEM_DATA[id * 9];         /* ldrb @0x639d4 */

    if (type > 0x10)                    /* cmp/bhi @0x639d6-8 */
        return -1;
    return EQUIP_POS_TABLE[type];       /* ldrb + (s8) @0x639e0-4 */
}

/* getSetItemTypeId @ELF 0x639f0..0x639ea (Thumb, verificado con
 * capstone; contract_inventario §3.1, u173). type = (s8)ITEM_DATA[9*id+1]
 * (ldrsb [r3,#1] @0x63a00); != 3 -> return -1 (movs r3,#0xff @0x63a02).
 * Loop SET_ITEM_DATA (0xe7a3e via GOT 0x79798, lit 0x15d86 @0x63a40;
 * 29 entradas de 4: {s16 start, s16 count}; r1 += 4 hasta 0x74):
 * start = (s16)[r5]; start > id -> siguiente (bgt @0x63a1a);
 * id < start + (s16)[r5+2] -> return indice (r3) @0x63a24 blt.
 * Agotado -> return 0 (movs r3,#0 @0x63a32). QUIRK: 0 es
 * indistinguible del set 0. */
int inven_get_set_item_type_id(int item_id)
{
    int i;

    if ((signed char)ITEM_DATA[item_id * 9 + 1] != 3)
        return -1;                      /* movs r3,#0xff @0x63a02 */
    for (i = 0; i < 29; i++) {          /* r1 += 4; cmp #0x74 @0x63a2e */
        int start = (short)(SET_ITEM_DATA[i * 4] |
                            (SET_ITEM_DATA[i * 4 + 1] << 8));
        int count = (short)(SET_ITEM_DATA[i * 4 + 2] |
                            (SET_ITEM_DATA[i * 4 + 3] << 8));

        if (start > item_id)            /* cmp/bgt @0x63a18-1a */
            continue;
        if (item_id < start + count)    /* cmp/blt @0x63a22-4 */
            return i;                   /* r3 = indice */
    }
    return 0;                           /* movs r3,#0 @0x63a32 */
}

/* ---- Clúster equip-group + equiplimitvalue (u281) --------------------- */

/* checkEquipGroupTypeItem @ELF 0x5d0c0..0x5d108 (Thumb, verificado con
 * capstone; contract_inventario §2.1, u172). equip_inven = 0x11e872
 * (GOT 0x795c0), 8 records de 0x6a; mano derecha = +0x13e, izquierda =
 * +0x1a8. rh = (s16)[+0x13e] (ldrsh @0x5d0ce); rh >= 0 y
 * (s8)ITEM_DATA[9*rh] == type -> 1 (@0x5d0e4-8). Si no: lh =
 * (s16)[+0x1a8] (ldrh @0x5d0d4 + lsls/asrs #16 @0x5d0ea-ee); lh < 0 ->
 * 0; si no (s8)ITEM_DATA[9*lh] == type (rsbs/adcs @0x5d100-2). */
int inven_check_equip_group_type_item(const unsigned char *equip_inven,
                                      int type)
{
    int rh = (short)(equip_inven[0x13e] | (equip_inven[0x13f] << 8));
    int lh;

    if (rh >= 0 &&
        (signed char)ITEM_DATA[rh * 9] == (signed char)type)
        return 1;                       /* movs r1,#1 @0x5d0e4 */
    lh = (short)(equip_inven[0x1a8] | (equip_inven[0x1a9] << 8));
    if (lh < 0)                         /* cmp/blt @0x5d0f0-2 */
        return 0;
    return (signed char)ITEM_DATA[lh * 9] == (signed char)type;
}

/* checkRighthandEquipGroupTypeItem @ELF 0x5d114..0x5d13c (Thumb,
 * verificado con capstone; §2.2). rh = (s16)[+0x13e] (ldrsh @0x5d11e);
 * rh < 0 -> 0; si no (s8)ITEM_DATA[9*rh] == type (rsbs/adcs
 * @0x5d134-6). */
int inven_check_righthand_equip_group_type_item(
    const unsigned char *equip_inven, int type)
{
    int rh = (short)(equip_inven[0x13e] | (equip_inven[0x13f] << 8));

    if (rh < 0)                         /* cmp/blt @0x5d122-4 */
        return 0;
    return (signed char)ITEM_DATA[rh * 9] == (signed char)type;
}

/* checkLefthandEquipGroupTypeItem @ELF 0x5d144..0x5d16c (Thumb,
 * verificado con capstone; §2.3). lh = (s16)[+0x1a8] (ldrsh @0x5d14e);
 * misma lógica que §2.2. */
int inven_check_lefthand_equip_group_type_item(
    const unsigned char *equip_inven, int type)
{
    int lh = (short)(equip_inven[0x1a8] | (equip_inven[0x1a9] << 8));

    if (lh < 0)                         /* cmp/blt @0x5d152-4 */
        return 0;
    return (signed char)ITEM_DATA[lh * 9] == (signed char)type;
}

/* getEquipGroupItemId @ELF 0x64cec..0x64d90 (Thumb, verificado con
 * capstone; contract_inventario §2.4, u172, CON 2 CORRECCIONES
 * binarias: (a) count == 0 -> return -1 (0xffff, beq @0x64d2e ->
 * 0x64d88 ldr 0xffff), no 0 como dice el contrato; (b) en la pasada 2,
 * group < 0 es comodín (cmp r7,#0 / blt @0x64d4e-50 salta la
 * comparación de grupo). Pasada 1 (stride 9 hasta ITEM_DATA+0x1e84):
 * cuenta (u32) los items con checkEquipItem(item[0]) != 0 (ldrsb +
 * bl 0x63b3c @0x64d04-6), (s8)item[1] == group y (s8)item[2] == sub.
 * pick = getRandom(count) + 1 (bl 0x6baf4 @0x64d36). Pasada 2 (índice
 * u16 r5, while r5 != 0x364): mismo match (con grupo comodín si
 * group < 0); el pick-ésimo match devuelve su índice (s16). Agotado ->
 * 0xffff (-1). */
int inven_get_equip_group_item_id(int group, int sub)
{
    int count = 0, pick, i;

    for (i = 0; i < 868; i++) {         /* r5 stride 9 hasta +0x1e84 */
        const unsigned char *rec = ITEM_DATA + i * 9;

        if (item_check_equip((unsigned char)(signed char)rec[0]) == 0)
            continue;                   /* beq @0x64d0c */
        if ((signed char)rec[1] != (signed char)group)
            continue;                   /* cmp/bne @0x64d12-4 */
        if ((signed char)rec[2] != (signed char)sub)
            continue;                   /* cmp/bne @0x64d1c-e */
        count = (unsigned short)(count + 1);    /* lsls/lsrs #16 */
    }
    if (count == 0)
        return -1;                      /* beq 0x64d88 -> 0xffff */
    pick = rng_get(count) + 1;          /* bl 0x6baf4 + adds #1 */
    count = 0;
    for (i = 0; i != 0x364; i++) {      /* r5 u16, cmp 0xd9<<2 @0x64d84 */
        const unsigned char *rec = ITEM_DATA + i * 9;

        if (item_check_equip((unsigned char)(signed char)rec[0]) == 0)
            continue;
        if (group >= 0 &&
            (signed char)rec[1] != (signed char)group)
            continue;                   /* comodín group < 0 */
        if ((signed char)rec[2] != (signed char)sub)
            continue;
        count = (unsigned short)(count + 1);
        if ((short)count == pick)
            return (short)i;            /* beq @0x64d72 -> return r5 */
    }
    return -1;                          /* 0xffff @0x64d88 */
}

/* equiplimitvalue @ELF 0x66afc..0x66b50 (Thumb, verificado con
 * capstone; contract_inventario §3.5, u173). kind < 0 -> 0; kind <=
 * 0x63 -> (s16)(u16)ITEM_OPTION_DATA[id*0x1a + 2] (ldrh [r3,#2]
 * @0x66b14 + lsls/lsrs/asrs #0x10 @0x66b46-c); kind >= 100: req =
 * (s8)ITEM_DATA[id*9] (ldrsb @0x66b24); base = (kind-1)*4/3 (idiv
 * @0x66b2e); req == 9 -> base = (base + 0xa)/3 + 1 (idiv @0x66b40,
 * el +0xa va ANTES del /3); si no base += 0xa. Return (s16)(u16)base. */
int inven_equip_limit_value(int item_id, int kind)
{
    int r;

    if (kind < 0)                       /* cmp/blt @0x66b00-2 */
        return 0;
    if (kind <= 0x63) {                 /* cmp/bgt @0x66b04-6 */
        r = ITEM_OPTION_DATA[item_id * 0x1a + 2] |
            (ITEM_OPTION_DATA[item_id * 0x1a + 3] << 8);
        return (short)r;
    }
    {
        int req = (signed char)ITEM_DATA[item_id * 9];
        int base = 4 * (kind - 1) / 3;  /* lsls #2 + idiv 3 */

        if (req == 9)                   /* cmp/beq @0x66b2a-c */
            r = (base + 0xa) / 3 + 1;
        else
            r = base + 0xa;
        return (short)(r & 0xffff);
    }
}

/* checkQuickSlotItem @ELF 0x299a4..0x299e2 (Thumb, verificado con
 * capstone en u282; contract_hud §17.0). Scan de 8 records de 0xa:
 * item (t==0): ldrsh (s16)rec[2] vs id @0x299b8-be -> 1 @0x299da; skill
 * ((s8)t==1): ldrsh (s16)rec[2] vs id @0x299c8-ce, y el return
 * @0x299de es adds r0,r2,#0 con r2=(s8)rec[0]=1 -> TAMBIEN 1 (el
 * contrato anterior decia "devuelve el id": incorrecto). Tipos 2/3
 * ignorados; sin match -> 0 @0x299d6. */
int inven_check_quickslot_item(int id, const unsigned char *quickslot)
{
    const unsigned char *rec = quickslot;
    const unsigned char *end = quickslot + 0x50;

    while (rec != end) {                    /* @0x299b0-0x299d4 */
        int t = rec[0];

        if (t == 0) {                       /* rama item @0x299b6-be */
            int v = (short)(rec[2] | (rec[3] << 8));

            if (v == id)
                return 1;
        } else if ((signed char)t == 1) {   /* rama skill @0x299c0-ce */
            int v = (short)(rec[2] | (rec[3] << 8));

            if (v == id)
                return 1;                   /* (s8)rec[0] @0x299de */
        }
        rec += 0xa;
    }
    return 0;
}

/* checkRegistQuickSlotSkill @ELF 0x29974..0x2999c (Thumb, verificado
 * insn-a-insn con capstone en u543; contract_combate §2.1). Scan de 8
 * records de 0xa sobre la MISMA tabla 0x106f0c (GOT 0x795c4) que
 * checkQuickSlotItem: (s8)rec[0] == 3 (u543: ldrsb, signo importa para
 * el cmp #3) y (s16)rec[2] == skillId -> 1; resto de tipos ignorado;
 * sin match (offset 0x50) -> 0. Caller: getActionPopupType @0x29a68. */
int inven_check_regist_quickslot_skill(int skill_id,
                                       const unsigned char *quickslot)
{
    const unsigned char *rec = quickslot;
    const unsigned char *end = quickslot + 0x50;

    while (rec != end) {                    /* @0x29990-0x29994 */
        if ((signed char)rec[0] == 3 &&     /* ldrsb @0x29982 + cmp @0x29984 */
            (short)(rec[2] | (rec[3] << 8)) == skill_id)
            return 1;                       /* @0x2999a */
        rec += 0xa;
    }
    return 0;                               /* @0x29996 */
}

/* ---- u284: stripItemInven 0x5f874 + stripItem 0x5f9b8 ----------------- */

static void strip_log(InvenStripEnv *env, int code,
                      void (*fn)(const void *), const void *unit)
{
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = (unsigned char)code;
    if (fn)
        fn(unit);
}

static void strip_log2(InvenStripEnv *env, int code,
                       void (*fn)(const void *, int), const void *unit,
                       int v)
{
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = (unsigned char)code;
    if (fn)
        fn(unit, v);
}

static int strip_common(void *unit, InvenStripEnv *env)
{
    int cs;
    const unsigned char *hc;

    /* tramo comun @0x5f950 (inven) / @0x5fa20 (item) */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 13;        /* getCharSetType */
    cs = env->get_char_set_type ? env->get_char_set_type(unit) : -1;
    if (cs < 0)
        return cs;
    hc = env->hero_charset + 8 * cs;
    strip_log2(env, 9, env->change_head, unit,
               (signed char)hc[2]);         /* ldrsb [r4,#2] @0x5f968 */
    strip_log2(env, 10, env->change_body, unit,
               (short)(hc[4] | (hc[5] << 8)));  /* ldrsh [r4,#4] */
    strip_log2(env, 11, env->change_set_anim, unit,
               (short)(hc[0] | (hc[1] << 8)));  /* ldrsh [r7,r4] */
    if (env->log_n < (int)sizeof env->log)
        env->log[env->log_n++] = 14;        /* getCurrentWeaponType */
    env->current_weapon_type[0] = (unsigned char)
        (env->get_current_weapon_type ? env->get_current_weapon_type(unit)
                                      : 0);
    strip_log(env, 12, env->reset_my_stat, unit);   /* bl 0x5d174 */
    return cs;
}

int inven_strip_item_inven(void *unit, int slot, InvenStripEnv *env)
{
    int empty, off, cur, max;
    unsigned char *rec, *dst;

    empty = inven_find_empty(env->main_item_inven,
                             (signed char)env->main_max_size[0]);
    if (slot < 0)                       /* cmp/bge @0x5f898-9c */
        return 1;
    off = 0x6a * slot;
    rec = env->equip_inven + off;
    if ((short)(rec[0] | (rec[1] << 8)) < 0)    /* ldrsh/blt @0x5f8aa-b0 */
        return 1;
    cur = (signed char)env->main_cur_size[0];   /* @0x5f8bc */
    max = (signed char)env->main_max_size[0];   /* @0x5f8c4 */
    if (cur >= max)                     /* bge @0x5f8c6-c8 */
        return 1;
    dst = env->main_item_inven + 0x6a * empty;
    item_set(dst, off, (signed char)rec[0x12]); /* QUIRK: id = 0x6a*slot
                                                 * @0x5f8de */
    memcpy(dst, rec, 0x6a);             /* blx memcpy @0x5f8e8 */
    env->main_cur_size[0] = (unsigned char)(env->main_cur_size[0] + 1);
    switch (slot) {                     /* case_uqi @0x5f8fa, tabla
                                         * 0x5f8fe {07,23,20,03,23,0b} */
    case 1:
        strip_log(env, 1, env->free_my_helmet, unit);   /* 0x58f28 */
        break;
    case 3:
        strip_log(env, 2, env->free_my_sword, unit);    /* 0x59030 */
        break;
    case 4:
        strip_log(env, 3, env->free_my_shield, unit);   /* 0x59084 */
        break;
    case 6:
        strip_log2(env, 4, env->change_armor, unit, 0); /* 0x59884 */
        strip_log2(env, 5, env->change_righthand, unit, 0);
        strip_log2(env, 6, env->change_lefthand, unit, 0);
        strip_log2(env, 7, env->change_boots, unit, 0);
        strip_log2(env, 8, env->change_etclayer, unit, 0);
        break;
    default:
        break;                          /* slots 2/5 y >6: nada */
    }
    rec[0] = 0xff;                      /* strh -1 @0x5f94e */
    rec[1] = 0xff;
    if (strip_common(unit, env) < 0)
        return 0;                       /* blt @0x5f956-8 */
    return 1;
}

void inven_strip_item(void *unit, int slot, InvenStripEnv *env)
{
    int off;
    unsigned char *rec;

    if (slot < 0)                       /* cmp/blt @0x5f9bc-be */
        return;
    off = 0x6a * slot;
    rec = env->equip_inven + off;
    if ((short)(rec[0] | (rec[1] << 8)) < 0)    /* ldrsh/blt @0x5f9ca-ce */
        return;
    switch (slot) {                     /* case_uqi @0x5f9d6, tabla
                                         * 0x5f9da {07,23,20,03,23,0b} */
    case 1:
        strip_log(env, 1, env->free_my_helmet, unit);   /* 0x58f28 */
        break;
    case 3:
        strip_log(env, 2, env->free_my_sword, unit);    /* 0x59030 */
        break;
    case 4:
        strip_log(env, 3, env->free_my_shield, unit);   /* 0x59084 */
        break;
    case 6:
        strip_log2(env, 4, env->change_armor, unit, 0); /* 0x59884 */
        strip_log2(env, 5, env->change_righthand, unit, 0);
        strip_log2(env, 6, env->change_lefthand, unit, 0);
        strip_log2(env, 7, env->change_boots, unit, 0);
        strip_log2(env, 8, env->change_etclayer, unit, 0);
        break;
    default:
        break;                          /* slots 2/5 y default: nada */
    }
    strip_common(unit, env);
}

/* --- setAutoLootState 0x4edcc + checkAutoLootItem 0x4f070 (u300) ---
 * Verificados insn a insn con capstone (u300). Port en inventory.c
 * (contrato SS11 ya planeaba el nombre inven_set_auto_loot_state aqui;
 * checkAutoLootItem NO estaba trazado: el slot 0x792e4 NO es
 * bKey/keyCode — hipotesis descartada; los slots guardan punteros
 * directos a globals .bss, nombres de symtab validados).
 * SUSTITUCION DOCUMENTADA (patron hook del repo, cf. drop_hook_*):
 * el asm escribe el byte compartido m_bAutoLoot 0x1101e1 via
 * *(u8*)*(GOT 0x79af4); en el port el estado vive en drop.c desde u290
 * (drop_auto_loot) y los sets de link de inventory/drop son
 * disjuntos, asi que la escritura va por hook global
 * inven_hook_auto_loot_state (NULL = no-op neutro). El wiring real
 * (hook -> drop_auto_loot) se hace en la capa de integracion
 * (golden dropaloot; rayapp.c del COORD despues). */

void (*inven_hook_auto_loot_state)(int v);   /* wiring 0x4edcc */

/* setAutoLootState @0x4edcc (ELF, Thumb, 4 insns + pool):
 *   ldr r3,[pc,#8] @0x4edcc (pool 0x4edd8 = 0x2ad22) + add r3,pc
 *   @0x4edce (pc = insn+4 sin alinear = 0x4edd2) -> ancla GOT 0x79af4
 *   (R_ARM_RELATIVE type 23 sym 0, word 0x1101e1 = m_bAutoLoot);
 *   ldr r3,[r3] @0x4edd0; strb r0,[r3] @0x4edd2; bx lr @0x4edd4. */
void inven_set_auto_loot_state(int v)
{
    if (inven_hook_auto_loot_state)
        inven_hook_auto_loot_state(v);
}

/* checkAutoLootItem @0x4f070 (ELF, Thumb, 11 insns + pool 0x4f094..9f,
 * fin 0x4f092; symof: inicio de funcion nueva tras updateDrawWar
 * @0x4eec5 size 0x1ac):
 *   ldr r3,[pc,#0x20] @0x4f072 (pool 0x4f094 = 0x2a268) + add r3,pc
 *     @0x4f078 (pc = 0x4f07c) -> GOT 0x792e4 (R_ARM_RELATIVE) ->
 *     &currentMainInvenSize 0x123b49;
 *   ldr r0,[pc,#0x20] @0x4f074 (pool 0x4f098 = 0x2a268) + add r0,pc
 *     @0x4f07c (pc = 0x4f080) -> GOT 0x792e8 (R_ARM_RELATIVE) ->
 *     mainItemInven 0x123b4a;
 *   movs r1,#0 @0x4f076; ldr r3,[r3] @0x4f07a; ldr r2,[pc,#0x1c]
 *     @0x4f07e (pool 0x4f09c = 0x312, item fijo 786); ldrsb r1,[r3,r1]
 *     @0x4f080 -> r1 = (s8)currentMainInvenSize; ldr r0,[r0] @0x4f082
 *     -> r0 = base del array;
 *   bl getItemTotalCount 0x65018 @0x4f084 (ya portada:
 *   inven_get_item_total_count);
 *   (r0 != 0) ? 1 : 0: asrs r3,r0,#0x1f @0x4f088 / subs r0,r3,r0
 *     @0x4f08a / lsrs r0,r0,#0x1f @0x4f08c;
 *   bl setAutoLootState 0x4edcc @0x4f08e; pop {r3,pc} @0x4f092.
 * Caller: updateDrawWar paso 8 @0x559d4 (zone.c hook
 * check_auto_loot_item, NULL en el demo — rayapp.c del COORD). */
void inven_check_auto_loot_item(void)
{
    int total = inven_get_item_total_count(&inven_main[0][0],
                                           (signed char)inven_main_cur_size,
                                           0x312);
    inven_set_auto_loot_state(total != 0 ? 1 : 0);
}

/* ---- useSlot @0x4f450..0x4f582 (u520) ---------------------------------- */

/* Trazado capstone insn a insn (contract_events §24.3 re-verificado;
 * correcciones binarias 1 y 2 documentadas en inventory.h). Salidas
 * tempranas SIN resetSlotSum: @0x4f474 (status 4), @0x4f484/48a
 * (slot 9), @0x4f492 (t<0), @0x4f49c (cooltime>0), @0x4f4b0
 * (count<=0). Todo el resto cae al reset @0x4f57a-7c. */
void inven_use_slot(void *unit, int slot, InvenUseSlotEnv *env)
{
    const unsigned char *rec;
    int t, type, count, cool, idx, ok;
    unsigned char *rw;

    if ((signed char)((const unsigned char *)unit)[0x96] == 4)
        return;                                     /* @0x4f46e-74 */

    rec = env->quickslot + slot * 0xa;              /* @0x4f45c-66 */

    if (slot == 9) {                                /* @0x4f476-8a */
        if (*env->g_b_spawn_unit == 0)
            *env->g_b_spawn_unit = 1;
        return;
    }

    t = (short)(rec[2] | (rec[3] << 8));            /* ldrh+sxth @0x4f468-90 */
    if (t < 0)
        return;                                     /* @0x4f490-92 */
    if ((short)(rec[6] | (rec[7] << 8)) > 0)        /* ldrsh @0x4f494-9a */
        return;                                     /* @0x4f49c */

    type = (signed char)rec[0];                     /* @0x4f4a0-a4 */

    if (type == 3) {                                /* skill @0x4f4a8 */
        env->ccusm_count++;
        if (!env->check_can_use_skill_map()) {      /* bl 0x4f440 @0x4f548 */
            env->rss_count++;                       /* cola @0x4f57a */
            env->last_rss_slot = slot;
            env->reset_slot_sum(slot);
            return;
        }
        env->us_count++;
        env->last_us_skill = t;
        ok = env->use_skill(unit, t);               /* bl 0x57674 @0x4f554 */
        env->last_us_ret = ok;
        if (ok == 0) {
            env->rss_count++;
            env->last_rss_slot = slot;
            env->reset_slot_sum(slot);
            return;
        }
        cool = (unsigned)(env->skill_data[0x1a * t + 6] |
                          (env->skill_data[0x1a * t + 7] << 8)) * 0xa;
        cool &= 0xffff;                             /* u16 @0x4f570-2 */
        rw = (unsigned char *)(env->quickslot + slot * 0xa);
        rw[6] = (unsigned char)(cool & 0xff);       /* strh @0x4f576 */
        rw[7] = (unsigned char)(cool >> 8);
        rw[8] = (unsigned char)(cool & 0xff);       /* strh @0x4f578 */
        rw[9] = (unsigned char)(cool >> 8);
        env->rss_count++;
        env->last_rss_slot = slot;
        env->reset_slot_sum(slot);
        return;
    }

    count = (short)(rec[4] | (rec[5] << 8));        /* ldrsh @0x4f4ac */
    if (count <= 0)
        return;                                     /* @0x4f4b0 */

    if (type != 0) {                                /* @0x4f4b2-b8 */
        env->rss_count++;
        env->last_rss_slot = slot;
        env->reset_slot_sum(slot);
        return;
    }

    if ((signed char)env->item_data[9 * t] == 0x18) {   /* scroll @0x4f4bc-c8 */
        env->cis_count++;
        env->last_cis = env->can_i_save();          /* bl 0x34614 @0x4f4ca */
        if (t == 0x309 && *env->current_field_map == 0) {   /* @0x4f4ce-de */
            env->ssi_count++;
            env->last_ssi = INVEN_USESLOT_STR_1996; /* @0x4f510-42 */
            env->set_simple_info(env->last_ssi);
            env->rss_count++;
            env->last_rss_slot = slot;
            env->reset_slot_sum(slot);
            return;
        }
        if (env->last_cis == 0) {                   /* @0x4f4e0-2 */
            env->ssi_count++;
            env->last_ssi = INVEN_USESLOT_STR_1996;
            env->set_simple_info(env->last_ssi);
            env->rss_count++;
            env->last_rss_slot = slot;
            env->reset_slot_sum(slot);
            return;
        }
        env->ufi_count++;
        env->last_ufi_max = (signed char)*env->inven_size;
        env->last_ufi_id = t;
        idx = env->item_use_first_idx(env->inven_base,   /* bl 0x65344 @0x4f4f2 */
                                      env->last_ufi_max, t);
        env->last_ufi_ret = idx;
        env->ui_count++;
        env->last_ui_id = t;
        env->last_ui_n = -1;                        /* rsbs @0x4f4fe */
        ok = env->use_item(t, *env->unit_index, -1); /* bl 0x63150 @0x4f502 */
        env->last_ui_ret = ok;
        if (ok != 0) {                              /* @0x4f506-8 */
            env->sqc_count++;
            env->last_sqc_slot = slot;
            env->set_quickslot_cooltime(slot);      /* bl 0x4f318 @0x4f538 */
        } else {
            env->ssi_count++;
            env->last_ssi = INVEN_USESLOT_STR_1994; /* @0x4f50a-e */
            env->set_simple_info(env->last_ssi);
        }
        env->rss_count++;
        env->last_rss_slot = slot;
        env->reset_slot_sum(slot);
        return;
    }

    env->ufi_count++;                               /* generica @0x4f516-24 */
    env->last_ufi_max = (signed char)*env->inven_size;
    env->last_ufi_id = t;
    idx = env->item_use_first_idx(env->inven_base, env->last_ufi_max, t);
    env->last_ufi_ret = idx;
    env->ui_count++;
    env->last_ui_id = t;
    env->last_ui_n = idx;
    ok = env->use_item(t, unit, idx);               /* r1 = ctx @0x4f528-2e */
    env->last_ui_ret = ok;
    if (ok != 0) {                                  /* @0x4f532-6 */
        env->sqc_count++;
        env->last_sqc_slot = slot;
        env->set_quickslot_cooltime(slot);
    } else {
        env->ssi_count++;
        env->last_ssi = INVEN_USESLOT_STR_FAIL;     /* @0x4f53e-40 */
        env->set_simple_info(env->last_ssi);
    }
    env->rss_count++;                               /* cola @0x4f57a */
    env->last_rss_slot = slot;
    env->reset_slot_sum(slot);
}

/* getSetBonusIdx @ELF 0x65da4..0x65dc8 (contract_inventario §7).
 * 1:1 con el ASM verificado con capstone: busca id (s16) en el campo [0]
 * de cada entry de 8 B de la tabla (107 entradas); retorna el índice
 * (s8) o -1 si no encuentra. */
signed char inven_get_set_bonus_idx(short id, const unsigned char *set_bonus_table)
{
    int i;
    for (i = 0; i < 0x6b; i++) {                   /* cmp r3,#0x6b @0x65dbe */
        short entry_id = (short)(set_bonus_table[i * 8] |
                                 (set_bonus_table[i * 8 + 1] << 8)); /* ldrsh @0x65db0 */
        if (entry_id == id) {                      /* cmp r1,r0 / beq @0x65db2..0x65db4 */
            return (signed char)i;                 /* lsls24/asrs24 @0x65dc4..0x65dc6 */
        }
    }
    return (signed char)0xff;                      /* movs r3,#0xff @0x65dc2 -> -1 */
}

/* getSetBonusValue @ELF 0x62654..0x626e6 (contract_inventario §8.1).
 * 1:1 con el ASM verificado con capstone. Retorna el valor base del set
 * más el incremento según statId, solo si level > 99 y statId válido. */
short inven_get_set_bonus_value(short set_idx, short level,
                                const unsigned char *set_bonus_table)
{
    const unsigned char *rec;
    short stat_id, base;
    int increment = 0;

    if (set_idx < 0) return 0;                     /* cmp r0,r3 / blt @0x62658..0x6265a */

    rec = set_bonus_table + 8 * set_idx;           /* lsls #3 @0x6265e; adds r4,r3,r2 @0x62664 */
    stat_id = (short)(rec[4] | (rec[5] << 8));     /* ldrsh [r4,#4] @0x62668 */

    if (stat_id == 0x1d) {                         /* cmp #0x1d / beq @0x6266a..0x6266c */
        return (short)(rec[6] | (rec[7] << 8));    /* default path @0x626de..0x626e2 */
    }
    if (level <= 0x63) {                           /* cmp #0x63 / ble @0x6266e..0x62670 */
        return (short)(rec[6] | (rec[7] << 8));    /* QUIRK: bonus solo con level > 99 */
    }

    base = (short)(rec[6] | (rec[7] << 8));        /* ldrsh [r4,#6] @0x62674 */
    if ((unsigned short)stat_id > 0x21) {          /* cmp #0x21 / bhi @0x62676..0x62678 */
        return base;
    }

    /* Switch sobre statId (jumptable 0x22 bytes @0x6267e via 0x6e990):
     *incrementos verificados insn a insn en los bloques 0x626a0..0x626dc. */
    switch (stat_id) {
    case 0:  increment = 1000; break;              /* movs #0xfa; lsls #2 @0x626a0..0x626a4 */
    case 1:  increment = 500;  break;              /* adds #0xf5; adds #0xff @0x626a8..0x626aa */
    case 4:  increment = 43;   break;              /* adds #0x2b @0x626ba */
    case 5: case 6: case 7: case 8:
    case 9: case 10: case 11: case 12:
             increment = 150; break;               /* adds #0x96 @0x626d2 */
    case 13: increment = 8;    break;              /* adds #8 @0x626be */
    case 14: case 17:
             increment = 30;   break;              /* adds #0x1e @0x626c6 */
    case 15: increment = 100;  break;              /* adds #0x64 @0x626ce */
    case 16: increment = 55;   break;              /* adds #0x37 @0x626c2 */
    case 20: increment = 80;   break;              /* adds #0x50 @0x626ca */
    case 22: increment = 19;   break;              /* adds #0x13 @0x626d6 */
    case 23: case 27:
             increment = 50;   break;              /* adds #0x32 @0x626da */
    case 25: increment = 15;   break;              /* adds #0xf @0x626ae */
    case 26: increment = 20;   break;              /* adds #0x14 @0x626b2 */
    case 28: increment = 12;   break;              /* adds #0xc @0x626b6 */
    default: increment = 0;    break;              /* cases 2,3,18,19,21,24,29-32 -> +0 */
    }

    return (short)(base + increment);              /* adds r0,r3,#0 @0x626e4 */
}

/* getLegendBonusValue @ELF 0x626ec..0x62782 (contract_inventario §8.2).
 * 1:1 con el ASM verificado con capstone. Gemela de getSetBonusValue
 * con incrementos distintos; recibe base directamente (arg0). */
short inven_get_legend_bonus_value(short base, short level, short stat_id)
{
    int increment = 0;

    if (level <= 0x63) return base;                /* cmp #0x63 / ble @0x626f0..0x626f2 */
    if ((unsigned short)stat_id > 0x21) return base; /* cmp #0x21 / bhi @0x626f4..0x626f6 */

    /* Switch sobre statId (jumptable 0x22B via 0x6e990): incrementos
     * verificados insn a insn en los bloques 0x62720..0x6277e. */
    switch (stat_id) {
    case 0:  increment = 200; break;               /* adds #0xc8 @0x62722 */
    case 1:  increment = 300; break;               /* movs #0x96; lsls #1 @0x62726..0x62728 */
    case 2:  increment = 12;  break;               /* adds #0xc @0x62730 */
    case 3:  increment = 15;  break;               /* adds #0xf @0x62736 */
    case 4: case 14: case 18: case 19: case 28:
             increment = 8;    break;              /* adds #8 @0x6273c */
    case 5: case 6: case 7: case 8:
             increment = 30;   break;              /* adds #0x1e @0x62742 */
    case 9: case 10: case 11: case 12: case 16:
             increment = 5;    break;              /* adds #5 @0x62746 */
    case 13: increment = 10;   break;              /* adds #0xa @0x6274c */
    case 17: increment = 72;   break;              /* adds #0x48 @0x62752 */
    case 20: increment = 100;  break;              /* adds #0x64 @0x62758 */
    case 21: increment = 40;   break;              /* adds #0x28 @0x6275e */
    case 22: increment = 60;   break;              /* adds #0x3c @0x62764 */
    case 23: case 25:
             increment = 98;   break;              /* adds #0x62 @0x6276a */
    case 26: case 27:
             increment = 35;   break;              /* adds #0x23 @0x62770 */
    case 30: case 33:
             increment = 11;   break;              /* adds #0xb @0x62776 */
    default: increment = 0;    break;              /* 15/24/29/31/32 y resto -> +0 */
    }

    return (short)(base + increment);              /* adds r0,r3,#0 @0x62780 */
}

/* setItemSelectIndex @ELF 0x282f8..0x28316 (contract_inventario §3.6).
 * 1:1 con el ASM verificado con capstone. */
void inven_set_item_select_index(int idx, InvenSelectIndexEnv *env)
{
    *env->temp_select_index = (short)idx;          /* strh r0,[r3] @0x282fe */
    {
        unsigned char *dptr = *env->idx_dptr;      /* ldr r2,[r3] @0x28306 */
        if (dptr != 0) {                           /* cmp r2,#0 / beq @0x28308..0x2830a */
            signed char v = (signed char)dptr[idx]; /* ldrsb r2,[r2,r0] @0x2830e */
            *env->main_select_index = (short)v;    /* strh r2,[r3] @0x28314 */
        }
    }
}

/* getMainInvenItemIndex @ELF 0x28334..0x2833e (contract_inventario §3.7).
 * 1:1 con el ASM verificado con capstone: retorna (s16)*main_select_index. */
short inven_get_main_inven_item_index(const InvenSelectIndexEnv *env)
{
    return *env->main_select_index;                /* ldrsh r0,[r3,r2] @0x2833c */
}

/* getEquipPosX @ELF 0x30e90 (contract_inventario §3.3).
 * Switch sobre kind (u8), tabla Thumb1 via 0x6e990. */
int inven_get_equip_pos_x(int base_x, int w, int kind)
{
    switch (kind & 0xff) {
    case 0: case 1: return base_x + (w >> 1);      /* @0x30ea4 */
    case 2:         return base_x - 7;             /* @0x30eaa */
    case 3:         return base_x + w + 7;         /* @0x30eae */
    default:        return 0;                      /* cmp #3 / bhi -> 0 */
    }
}

/* getEquipPosY @ELF 0x30eb4 (contract_inventario §3.3).
 * Switch sobre kind (u8), tabla Thumb1 via 0x6e990. */
int inven_get_equip_pos_y(int base_y, int w, int kind)
{
    switch (kind & 0xff) {
    case 0:         return base_y - 7;             /* @0x30ec8 */
    case 1:         return base_y + w + 7;         /* @0x30ecc */
    case 2: case 3: return base_y + (w >> 1);      /* @0x30ed2 */
    default:        return 0;                      /* cmp #3 / bhi -> 0 */
    }
}

/* equipSetItemTypeCount @ELF 0x65d30..0x65d9a (contract_inventario §3.4).
 * 1:1 con el ASM verificado con capstone. Cuenta records del set
 * equipados con quirk de arma doble (count-- si misma arma ambas manos). */
signed char inven_equip_set_item_type_count(short set_type_id,
                                            InvenEquipSetCountEnv *env)
{
    const unsigned char *base = env->equip_base;
    const unsigned char *end = base + 0x350;       /* 8 records x 0x6a */
    const unsigned char *rec;
    int count = 0;                                 /* movs r5,#0 @0x65d3e */

    for (rec = base; rec < end; rec += 0x6a) {     /* adds #0x6a @0x65d62 */
        if ((signed char)rec[0x12] == 3) {         /* ldrsb @0x65d48; cmp #3 @0x65d4a */
            short item_id = (short)(rec[0] | (rec[1] << 8)); /* ldrsh @0x65d50 */
            if (env->get_set_type_id(item_id) == set_type_id) /* bl 0x639f0 @0x65d52 */
                count = (count + 1) & 0xff;        /* adds #1; lsls24/lsrs24 @0x65d5a..0x65d5e */
        }
    }

    /* Caso arma doble @0x65d68: misma arma en AMBAS manos -> count-- */
    {
        const unsigned char *u = env->unit_base;
        short left_id  = (short)(u[0x1a8] | (u[0x1a9] << 8)); /* ldrsh @0x65d6c */
        short right_id = (short)(u[0x13e] | (u[0x13f] << 8)); /* ldrsh @0x65d72 */
        if (left_id == right_id) {                 /* cmp r0,r3 / bne @0x65d74..0x65d76 */
            if (env->get_set_type_id(left_id) == set_type_id &&
                env->get_set_type_id(left_id) == set_type_id && /* re-check @0x65d78..0x65d88 */
                (signed char)u[0x150] == 3) {      /* ldrsb @0x65d8e (flag mano derecha) */
                count = (count - 1) & 0xff;        /* QUIRK: solo flag derecha */
            }
        }
    }

    return (signed char)count;                     /* retorno (s8) */
}
