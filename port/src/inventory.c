#include "inventory.h"
#include "item.h"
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
 *     adds r1,r6 @0x62ff4) — FALTANTE (hook Shop remove_copy_item;
 *     no-op aqui, precedentes @0x63634/@0x28548 en inven_put_item).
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
            /* bl 0x62d60(id, idx) @0x62ff6 — removeCopyItem PENDIENTE */
        }
    } else {
        /* bl 0x62d60(id, idx) @0x62ff6 — removeCopyItem PENDIENTE */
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
 *   - removeCopyItem @0x62d60 FALTANTE -> no-op (precedente u108).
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
        /* bl 0x62d60(id, e) @0x630a8 — removeCopyItem PENDIENTE */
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
            /* bl 0x62d60(id, e) @0x630a0 — removeCopyItem PENDIENTE */
        }
    }
    return 1;                           /* r7 = 1 @0x6308a */
}
