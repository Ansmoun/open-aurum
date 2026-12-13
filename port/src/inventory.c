#include "inventory.h"
#include "item.h"
#include "gamedata.h"
#include "question.h"        /* question_sort_flag 0x10673c (u110) */
#include <string.h>          /* memcpy blx 0x1ad04 @0x62efa (u110) */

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
            /* bl 0x63634(id, total) @0x6529a — PENDIENTE (no-op) */
        }
        /* bl 0x28548(id) @0x6529e — PENDIENTE (no-op) */
        return 1;
    }
    /* bloque comun 0x652d4..304 */
    if (curp)
        *curp = cur;                    /* strb r7 @0x652ee */
    if (total != 0) {
        /* bl 0x63634(id, total) @0x652fa — PENDIENTE (no-op) */
    }
    /* bl 0x28548(id) @0x652fe — PENDIENTE (no-op) */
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
 *     adds r1,r6 @0x62ff4) — u110 REAL inven_remove_copy_item
 *     (precedentes @0x63634/@0x28548 en inven_put_item siguen no-op).
 *   - resetSlotSumItemId(rid) bl 0x28548 @0x62ffc (adds r0,r7 @0x62ffa;
 *     rid = (s16)rec[0] ORIGINAL) — FALTANTE, no-op (precedente
 *     inventory.c @0x6529e/@0x652fe).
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
    /* bl 0x28548(rid) @0x62ffc — resetSlotSumItemId PENDIENTE (no-op) */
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
