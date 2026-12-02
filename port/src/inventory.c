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
unsigned char inven_equip_max_size;     /* 0x11e870 */
unsigned char inven_equip_cur_size;     /* 0x11e871 */
unsigned char inven_equip[8][INVEN_RECORD_STRIDE];    /* 0x11e872 */
unsigned char inven_stash_max_size;     /* 0x11ebc2 */
unsigned char inven_stash_cur_size;     /* 0x11ebc3 */
unsigned char inven_stash[64][INVEN_RECORD_STRIDE];   /* 0x11ebc4 */
short item_max_num;                     /* 0x11c934 */

/* Lecturas 1:1 de los slots de equipo (equipItemInven @0x11e872):
 * mano derecha = +0x13e ([3].id, ldrsh), mano izquierda = +0x1a8
 * ([4].id, ldrh/ldrsh). La comparacion final es la secuencia
 * subs/rsbs/adcs del asm = igualdad exacta (0 o 1). */
static short inven_equip_slot_id(int slot)
{
    const unsigned char *rec = inven_equip[slot];
    return (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
}

/* checkEquipGroupTypeItem @0x5d0c0 (ELF, Thumb, verificado con capstone). */
int inven_check_equip_group_type(int group)
{
    short rh = inven_equip_slot_id(3);            /* ldrsh [eq+0x13e] */
    unsigned lh_u16 = (unsigned)inven_equip_slot_id(4);   /* ldrh [eq+0x1a8] */
    int ret = 0;

    if (rh >= 0) {
        signed char t = (signed char)ITEM_DATA[rh * 9];   /* ldrsb */
        if (t == group)                            /* cmp/beq @0x5d0e6 */
            return 1;                              /* r1 = 1 @0x5d0e4 */
    }
    {
        short lh = (short)(lh_u16 & 0xFFFFu);      /* lsls/asrs @0x5d0ea */
        if (lh >= 0) {
            signed char t = (signed char)ITEM_DATA[lh * 9];
            ret = (t == group) ? 1 : 0;            /* subs/rsbs/adcs */
        }
    }
    return ret;
}

/* checkRighthandEquipGroupTypeItem @0x5d114 (ELF, Thumb, verificado). */
int inven_check_righthand_equip_group_type(int group)
{
    short rh = inven_equip_slot_id(3);

    if (rh < 0)
        return 0;                                  /* r3 = 0 @0x5d120 */
    {
        signed char t = (signed char)ITEM_DATA[rh * 9];
        return (t == group) ? 1 : 0;               /* subs/rsbs/adcs */
    }
}

/* checkLefthandEquipGroupTypeItem @0x5d144 (ELF, Thumb, verificado). */
int inven_check_lefthand_equip_group_type(int group)
{
    short lh = inven_equip_slot_id(4);

    if (lh < 0)
        return 0;
    {
        signed char t = (signed char)ITEM_DATA[lh * 9];
        return (t == group) ? 1 : 0;
    }
}

/* checkBlockSocketItem @0x642d0 (ELF, Thumb, verificado con capstone). */
int inven_check_block_socket(const unsigned char *it)
{
    short id, limit;
    signed char plus;

    if (!it)
        return 0;                                  /* subs r0,#0/beq */
    id = (short)((unsigned)it[0] | ((unsigned)it[1] << 8));   /* ldrsh */
    if (!item_check_equip(ITEM_DATA[id * 9]))       /* bl 0x63b3c */
        return 0;
    limit = (short)((unsigned)ITEM_OPTION_DATA[id * 0x1a + 0x18] |
                    ((unsigned)ITEM_OPTION_DATA[id * 0x1a + 0x19] << 8));
    plus = (signed char)it[4];                     /* ldrsb [it+4] */
    return (plus < limit) ? 1 : 0;                 /* cmp/blt @0x6430a */
}

/* checkEmptySocketItem @0x64320 (ELF, Thumb, verificado con capstone). */
int inven_check_empty_socket(const unsigned char *it)
{
    short id;
    signed char count;
    int i;

    if (!it)
        return 0;
    id = (short)((unsigned)it[0] | ((unsigned)it[1] << 8));
    if (id < 0)                                    /* cmp/blt @0x6432e */
        return 0;
    if (!item_check_equip(ITEM_DATA[id * 9]))
        return 0;
    count = (signed char)it[4];
    for (i = 0; i < count; i++) {                  /* cmp/blt @0x6435a */
        short s = (short)((unsigned)it[6 + i * 2] |
                          ((unsigned)it[7 + i * 2] << 8));
        if (s < 0)                                 /* cmp/blt @0x64354 */
            return 1;
    }
    return 0;
}

/* checkFullStashInven @0x65644 (ELF, Thumb, verificado con capstone). */
int inven_check_full_stash(int id, int count)
{
    unsigned char *cur = &inven_stash_cur_size;
    unsigned char *maxp = &inven_stash_max_size;
    signed char b5 = (signed char)ITEM_DATA[id * 9 + 5];
    unsigned per_u16 = (unsigned short)item_max_num;   /* ldrh @0x65674 */

    if (b5 == 0) {
        int per;
        int q, rem;
        unsigned char nq;
        int total;

        if (inven_search_item_from_inven(id) != 0) {   /* bl 0x6295c */
            (void)inven_get_item_total_count(&inven_stash[0][0],
                                             (signed char)*cur, id);
            per = item_max_num;                        /* ldrsh @0x65698 */
        } else {
            per = (short)(per_u16 & 0xFFFFu);          /* lsls/asrs */
        }
        q = count / per;                               /* idivmod @0x6e9b8 */
        rem = count % per;                             /* idivmod @0x6ea94 */
        nq = (unsigned char)q;                         /* lsls/lsrs #0x18 */
        if ((unsigned char)rem != 0)
            nq = (unsigned char)(nq + 1);              /* adds/lsrs @0x656b2 */
        total = (signed char)*cur + (signed char)nq;   /* ldrsb/adds */
        return total > (signed char)*maxp ? 3 : 2;     /* cmp/bgt @0x656cc */
    }
    {
        int a = (signed char)*cur;                     /* ldrsb @0x656da */
        int b = (signed char)*maxp;                    /* ldrsb @0x656de */
        int c = ((unsigned int)a >= (unsigned int)b) ? 1 : 0;  /* cmp/adcs */

        return (a >> 31) + ((int)((unsigned int)b >> 31)) + c + 2;
    }
}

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
static int inven_find_empty(unsigned char *arr, int max)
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

/* fn_65144 @0x65144 (ELF, Thumb, verificado con capstone): primer slot
 * con id == id y count (s16) <= 0x31 en [0, max); si no, primer vacio.
 * DESVIO 1: el fallback del asm (0x6516c) llama a fn_627ae con
 * r0 = array + max*0x6a (busca en .bss adyacente, fuera del array); el
 * port busca solo en [0, max) y devuelve -1. */
static int inven_find_stack_or_empty(unsigned char *arr, int max, int id)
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
            int idx = inven_find_stack_or_empty(arr, max, id);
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
