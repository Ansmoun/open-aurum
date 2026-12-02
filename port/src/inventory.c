#include "inventory.h"
#include "item.h"
#include "gamedata.h"
#include "rng.h"
#include <string.h>
#include <stdlib.h>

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

/* Puntero al record seleccionado @ELF 0x10ea58 (u32): escrito por
 * moveItemInvenToStash @0x65768, moveItemStashToInven @0x65398 y por los
 * handlers de shop/menu (docs/contract_shop.md); leido como fuente del
 * record en los paths de setItem/memcpy de las dos move. */
unsigned char *inven_sel_rec_ptr;       /* 0x10ea58 */

/* getRandom @0x7baf4: el asm llama directo a la funcion global; el port
 * usa el puntero (default rng_get de rng.c) para poder inyectar un stub
 * determinista en los golden (convencion boss.h/enemyai.h). */
int (*inven_rng)(int n) = rng_get;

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

/* searchEmptyIdx @0x627ae (ELF, Thumb, verificado con capstone): primer
 * slot con id (s16) < 0 en [0, max); -1 si no hay. */
int inven_find_empty(unsigned char *arr, int max)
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

/* searchItemFromStash @0x65708 (ELF, Thumb, verificado con capstone):
 *   r3 = *(0x65712 + 0x14116) = *(0x79828) = stashInvenMaxSize (0x11ebc2)
 *   r3 = *(0x6571c + 0x14060) = *(0x7977c) = stashItemInven (0x11ebc4)
 *   loop i en [0, (s8)max): rec = arr + i*0x6a; si (s16)rec[0] == id ->
 *   return rec; no encontrado -> NULL. */
unsigned char *inven_search_item_from_stash(int id)
{
    unsigned char i;
    signed char max = (signed char)inven_stash_max_size;

    for (i = 0; (signed char)i < max; i++) {
        unsigned char *rec = inven_stash[i];
        short rid = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
        if (rid == (short)id)
            return rec;
    }
    return 0;
}

/* removeStashItem @0x627d8 (ELF, Thumb, verificado con capstone):
 *   loop (0x62802..0x62818): mientras idx + i < (s8)*cur - 1,
 *     memcpy(slot[idx+i], slot[idx+i+1], 0x6a)   (blx 0x1ad04)
 *   if ((s8)*cur > 0) (0x6281a):
 *     slot[cur-1].id = -1 (strh 0xFFFF @0x6282a; solo el halfword de id)
 *     *cur = *cur - 1 (strb @0x6282e) */
void inven_remove_stash_item(int idx)
{
    signed char cur = (signed char)inven_stash_cur_size;
    int i;

    for (i = 0; idx + i < cur - 1; i++)
        memcpy(inven_stash[idx + i], inven_stash[idx + i + 1],
               INVEN_RECORD_STRIDE);
    if (cur > 0) {
        inven_stash[cur - 1][0] = 0xFF;
        inven_stash[cur - 1][1] = 0xFF;
        inven_stash_cur_size = (unsigned char)(cur - 1);
    }
}

/* moveItemInvenToStash @0x65750 (ELF, Thumb, verificado con capstone).
 * r0 = base del array de categoria (main/stuff/card), r1 = idx del record.
 * DESVIOS (el asm lee/escribe fuera de array cuando no hay hueco):
 * 1. caso apilable con pila existente (0x658a4): si fn_65144 devuelve -1,
 *    el asm lee arr[-0x6a] (0x11eb5a, dentro de equip[7]) y escribe ahi;
 *    el port omite la iteracion (solo incrementa el contador).
 * 2. fn_627ae == -1 con escritura OOB (0x658ba): el port omite el
 *    setItem/cur++ y sigue el bucle.
 * 3. caso apilable sin pila (0x657fa): el asm escribe idx+k sin acotar;
 *    el port omite escrituras con idx+k >= 64 (fuera de stashItemInven)
 *    pero mantiene el cur++. */
int inven_move_item_to_stash(const unsigned char *arr, int idx)
{
    unsigned char *rec = (unsigned char *)arr + idx * INVEN_RECORD_STRIDE;
    short id;
    int count;
    signed char b5;
    signed char plus;

    inven_sel_rec_ptr = rec;                    /* str [0x10ea58] @0x65768 */
    id = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
    count = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
    if (id < 0)
        return 1;                               /* r4 = 1 @0x65764 */
    if (inven_check_full_stash(id, count) != 2)
        return 0;                               /* bl 0x65644 @0x65782 */
    b5 = (signed char)ITEM_DATA[id * 9 + 5];
    plus = (signed char)inven_sel_rec_ptr[0x12];
    if (b5 == 0) {
        int per_u16 = (unsigned short)item_max_num;     /* ldrh @0x657ac */
        unsigned char *found = inven_search_item_from_stash(id);

        if (!found) {
            int q = (signed char)(count / (short)per_u16);
            int rem;

            if (q > 0) {                        /* cmp ble @0x657d6 */
                int idx_e = inven_find_empty(&inven_stash[0][0],
                                             (signed char)inven_stash_max_size);
                int k;

                if (idx_e < 0)                  /* bpl @0x657fe */
                    return 0;
                for (k = 0; k < q; k++) {
                    if (idx_e + k < 64) {
                        item_set(inven_stash[idx_e + k], id, plus);
                        inven_stash[idx_e + k][2] =
                            (unsigned char)((unsigned short)item_max_num);
                        inven_stash[idx_e + k][3] =
                            (unsigned char)((unsigned short)item_max_num >> 8);
                    }
                    inven_stash_cur_size++;     /* ldrb/adds/strb @0x65830 */
                }
            }
            rem = count % (short)per_u16;       /* idivmod @0x65844 */
            rem = (short)(rem & 0xFFFF);
            if (rem > 0) {                      /* cmp bgt @0x65854 */
                int idx_e = inven_find_empty(&inven_stash[0][0],
                                             (signed char)inven_stash_max_size);

                if (idx_e < 0)
                    return 0;                   /* r4 = 0 @0x6585e */
                item_set(inven_stash[idx_e], id, plus);
                inven_stash[idx_e][2] = (unsigned char)(rem & 0xFFFF);
                inven_stash[idx_e][3] = (unsigned char)((rem & 0xFFFF) >> 8);
                inven_stash_cur_size++;
            }
            return 1;                           /* movs r4,#1 @0x6593a */
        }
        {
            int done = 0;                       /* sp+4 = b5 = 0 */

            while ((short)done < count) {       /* cmp blt @0x658f2 */
                int slot = inven_find_stack_or_empty(&inven_stash[0][0],
                                                     (signed char)inven_stash_max_size,
                                                     id);

                if (slot >= 0) {
                    short rid = (short)((unsigned)inven_stash[slot][0] |
                                        ((unsigned)inven_stash[slot][1] << 8));
                    if (rid >= 0) {             /* merge: count++ @0x658dc */
                        unsigned cnt = (unsigned)inven_stash[slot][2] |
                                       ((unsigned)inven_stash[slot][3] << 8);
                        cnt = (cnt + 1) & 0xFFFFu;
                        inven_stash[slot][2] = (unsigned char)cnt;
                        inven_stash[slot][3] = (unsigned char)(cnt >> 8);
                    } else {                    /* vacio: setItem + cur++ */
                        int idx_e = inven_find_empty(&inven_stash[0][0],
                                                     (signed char)inven_stash_max_size);
                        if (idx_e >= 0) {
                            item_set(inven_stash[idx_e], id, plus);
                            inven_stash_cur_size++;
                        }
                    }
                }
                done++;                         /* sp+4 += 1 @0x658e4 */
            }
            return 1;
        }
    }
    {
        int idx_e = inven_find_empty(&inven_stash[0][0],
                                     (signed char)inven_stash_max_size);

        if (idx_e < 0)
            return 0;                           /* blt @0x6590c */
        item_set(inven_stash[idx_e], id, plus);
        memcpy(inven_stash[idx_e], inven_sel_rec_ptr,
               INVEN_RECORD_STRIDE);            /* blx 0x1ad04 @0x6592c */
        inven_stash_cur_size++;
        return 1;
    }
}

/* moveItemStashToInven @0x6537c (ELF, Thumb, verificado con capstone).
 * r0 = idx del record en stash. El record de stash NO se modifica aqui
 * (el llamador hace removeStashItem despues). La categoria del item
 * decide el array destino (switch @0x653bc..0x65402 = inven_pick). */
int inven_move_item_from_stash(int idx)
{
    unsigned char *rec;
    short id;
    int count;

    if (idx < 0)
        return 0;                               /* cmp r0,r5 @0x653a2 */
    rec = inven_stash[idx];
    inven_sel_rec_ptr = rec;                    /* str [0x10ea58] @0x65398 */
    id = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
    count = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));
    if (id < 0)
        return 0;                               /* cmp bge @0x653ae */
    {
        int cat = inven_get_item_inven_type(id);
        unsigned char *maxp, *curp, *arr;

        inven_pick(cat, &maxp, &curp, &arr);
        if (!maxp)
            return 0;                           /* cat != 0/1/2 @0x6549e */
        if (inven_check_full(id, count) != 2)   /* bl 0x65074 @0x65416 */
            return 0;
        if ((signed char)ITEM_DATA[id * 9 + 5] == 0) {
            int r = inven_put_item(id, count, 0);   /* bl 0x65178 @0x65438 */

            return (r == 0) ? 1 : 0;            /* rsbs/adcs @0x6543c */
        }
        {
            int idx_e = inven_find_empty(arr, (signed char)*maxp);

            if (idx_e < 0)
                return 0;                       /* blt @0x65450 */
            item_set(arr + idx_e * INVEN_RECORD_STRIDE, id,
                     (signed char)rec[0x12]);
            memcpy(arr + idx_e * INVEN_RECORD_STRIDE, rec,
                   INVEN_RECORD_STRIDE);        /* blx 0x1ad04 @0x65472 */
            *curp = (unsigned char)(*curp + 1); /* (u8) wrap @0x6547a */
            return 1;
        }
    }
}

/* getSetItemTypeId @0x639f0 (ELF, Thumb, verificado con capstone).
 * r2 = id*9 (lsls #3 + adds @0x639f4); categoria = (s8)ITEM_DATA[id*9+1]
 * (ldrsb @0x63a00); != 3 -> -1 (r3 = 0xff @0x63a02). Tabla de rangos
 * SET_ITEM_DATA @0xe7a3e (29 entradas de base s16 + len s16, ldrsh
 * @0x63a16/@0x63a1e, avance r1 += 4 hasta 0x74): contador u8 r3
 * (lsls/lsrs #0x18 @0x63a28); base > id -> siguiente (bgt @0x63a1a);
 * id < base+len -> return contador (blt @0x63a24); agotada -> 0
 * (movs r3,#0 @0x63a32). Return (s8) (lsls/asrs #0x18 @0x63a34).
 * id < 0: el asm indexa ITEM_DATA con id*9+1 negativo (bytes previos,
 * todos != 3 en el ELF); el port devuelve -1 directo (ver DESVIO en
 * inventory.h). */
int inven_get_set_item_type_id(int id)
{
    int i, cnt;

    if (id < 0)
        return -1;
    if ((signed char)ITEM_DATA[id * 9 + 1] != 3)
        return -1;                              /* bne @0x63a06 */
    cnt = 0;                                    /* movs r1,#0 @0x63a0a */
    for (i = 0; i < 29; i++) {
        int base = (short)((unsigned)SET_ITEM_DATA[i * 4] |
                           ((unsigned)SET_ITEM_DATA[i * 4 + 1] << 8));
        int len = (short)((unsigned)SET_ITEM_DATA[i * 4 + 2] |
                          ((unsigned)SET_ITEM_DATA[i * 4 + 3] << 8));

        if (base <= id && id < base + len)      /* bgt/blt @0x63a1a/a24 */
            return (signed char)cnt;
        cnt = (unsigned char)(cnt + 1);
    }
    return 0;                                   /* movs r3,#0 @0x63a32 */
}

/* equipSetItemTypeCount @0x65d30 (ELF, Thumb, verificado con capstone).
 * Bucle de 8 records (stride 0x6a, fin r4 == base+0x350 @0x65d64):
 * (s8)rec[0x12] == 3 (ldrsb @0x65d48) y getSetItemTypeId((s16)rec[0])
 * (ldrsh @0x65d50, bl 0x639f0 @0x65d52) == set_type -> count++ (u8).
 * Bloque de manos (0x65d68): lh = (s16)+0x1a8 ([4].id, ldrsh @0x65d6c),
 * rh = (s16)+0x13e ([3].id, ldrsh @0x65d72); lh == rh (cmp @0x65d74) y
 * getSetItemTypeId(lh) == set_type dos veces (bl @0x65d78 y @0x65d82,
 * ldrsh repetido @0x65d80: llamada duplicada reproducida 1:1) y
 * (s8)[+0x150] == 3 ([3].f_12, ldrsb @0x65d8e) -> count-- (u8 wrap
 * @0x65d94). Return (s8)count (lsls/asrs #0x18 @0x65d9a). */
int inven_equip_set_item_type_count(int set_type)
{
    unsigned char count = 0;                    /* movs r5,#0 @0x65d3e */
    int slot;

    for (slot = 0; slot < 8; slot++) {
        const unsigned char *rec = inven_equip[slot];

        if ((signed char)rec[0x12] != 3)        /* cmp r3,#3 @0x65d4a */
            continue;
        if (inven_get_set_item_type_id(
                (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8))) ==
            set_type)
            count = (unsigned char)(count + 1); /* adds/lsls/lsrs @0x65d5a */
    }
    {
        short lh = (short)((unsigned)inven_equip[4][0] |
                           ((unsigned)inven_equip[4][1] << 8));
        short rh = (short)((unsigned)inven_equip[3][0] |
                           ((unsigned)inven_equip[3][1] << 8));

        if (lh == rh &&
            inven_get_set_item_type_id(lh) == set_type &&   /* @0x65d78 */
            inven_get_set_item_type_id(lh) == set_type &&   /* @0x65d82 */
            (signed char)inven_equip[3][0x12] == 3)         /* @0x65d8e */
            count = (unsigned char)(count - 1); /* subs/lsls/lsrs @0x65d94 */
    }
    return (signed char)count;
}

/* equiplimitvalue @0x66afc (ELF, Thumb, verificado con capstone).
 * lvl < 0 -> 0 (blt @0x66b02); lvl <= 0x63 -> (s16)(u16)ldrh
 * ITEM_OPTION_DATA[id*0x1a + 2] (muls @0x66b0c, ldrh @0x66b14). Resto:
 * type = (s8)ITEM_DATA[id*9] (ldrsb @0x66b24); r0 = (lvl-1)<<2
 * (subs @0x66b22, lsls #2 @0x66b26); q = r0/3 (idivmod 0x6e9b8, cociente
 * en r0); type != 9 -> q + 0xa (@0x66b34); type == 9 -> (q+0xa)/3 + 1
 * (idivmod @0x66b38, adds #0xa @0x66b3e, idivmod @0x66b40, adds #1
 * @0x66b44). Return (s16) (lsls/asrs #0x10 @0x66b4a). */
int inven_equip_limit_value(int id, int lvl)
{
    int q;

    if (lvl < 0)
        return 0;                               /* blt @0x66b02 */
    if (lvl <= 0x63)                            /* bgt @0x66b06 */
        return (short)(unsigned short)
            ((unsigned)ITEM_OPTION_DATA[id * 0x1a + 2] |
             ((unsigned)ITEM_OPTION_DATA[id * 0x1a + 3] << 8));
    q = ((lvl - 1) << 2) / 3;                   /* idivmod @0x66b2e */
    if ((signed char)ITEM_DATA[id * 9] != 9)    /* cmp r3,#9 @0x66b2a */
        return (short)(unsigned short)(q + 0xa);
    return (short)(unsigned short)((q + 0xa) / 3 + 1);
}

/* getEquipGroupItemId @0x64cec (ELF, Thumb, verificado con capstone).
 * Bucle 1 (0x64d02, rec r5 += 9 hasta ITEM_DATA+0x1e84 @0x64d2c):
 * checkEquipItem((u8)rec[0]) (bl 0x63b3c @0x64d06; el callee hace
 * lsls/lsrs #0x18 = zero-extend, pasar rec[0] directo es bit-exacto),
 * (s8)rec[1] == group (ldrsb/cmp @0x64d10) y (s8)rec[2] == param2
 * (ldrsb/cmp @0x64d18) -> count++ (u16). count == 0 -> -1 (0x64d88).
 * n = inven_rng((s16)count) (lsls/asrs #0x10 @0x64d32, bl 0x6baf4
 * @0x64d36); objetivo = n+1 (str [sp] @0x64d3e).
 * Bucle 2 (0x64d42, indice u16 r5 hasta 0xd9<<2 = 0x364 @0x64d84):
 * checkEquipItem; group >= 0 exige (s8)rec[1] == group (cmp r7,#0 blt
 * @0x64d4e salta el chequeo); si pasa, (s8)rec[2] == param2 -> count2++
 * (u16) y el chequeo (s16)count2 == objetivo corre en ambos caminos
 * (@0x64d6a, tras el bne de rec[2]); cumple -> return (s16)indice
 * actual (0x64d8a usa r5 ANTES de incrementar). Agotado -> -1. */
int inven_get_equip_group_item_id(int group, int param2)
{
    unsigned short count = 0;                   /* movs r6,#0 @0x64cfa */
    int idx, target, count2;

    for (idx = 0; idx < 868; idx++) {
        const unsigned char *rec = ITEM_DATA + idx * 9;

        if (!item_check_equip(rec[0]))          /* bl 0x63b3c @0x64d06 */
            continue;                           /* beq @0x64d0c */
        if ((signed char)rec[1] == group &&     /* cmp r3,r7 @0x64d12 */
            (signed char)rec[2] == param2)      /* cmp r3,r2 @0x64d1c */
            count = (unsigned short)(count + 1);
    }
    if (count == 0)
        return -1;                              /* beq @0x64d30 */
    target = inven_rng((short)count) + 1;       /* bl 0x6baf4 @0x64d36 */
    count2 = 0;                                 /* movs r6,#0 @0x64d3a */
    for (idx = 0; ; idx++) {
        const unsigned char *rec = ITEM_DATA + idx * 9;
        int pass = item_check_equip(rec[0]) != 0;

        if (pass && group >= 0)                 /* blt @0x64d4e */
            pass = ((signed char)rec[1] == group);  /* bne @0x64d58 */
        if (pass) {
            if ((signed char)rec[2] == param2)  /* cmp @0x64d60 */
                count2 = (unsigned short)(count2 + 1);
            if ((short)count2 == target)        /* cmp @0x64d70 */
                return (short)idx;              /* beq @0x64d72 */
        }
        if (idx == 867)                         /* cmp r3,0x364 @0x64d84 */
            break;
    }
    return -1;                                  /* r5 = 0xffff @0x64d88 */
}

/* Tabla de posicion de equipo por weapon type @ELF 0x77a0e (17 B,
 * GOT 0x639dc+0x14008+0x26 = 0x77a0e; ldrb @0x639e0). */
static const signed char EQUIP_POS_TAB[17] = {
    3, 3, 3, 3, 3, 3, 3, 3, 3, 4, 6, 1, 7, 5, 0, 2, 2,
};

/* getEquipItemPosFromInvenItem @0x639c4 (ELF, Thumb, verificado con
 * capstone). id = (s16)it[0] (ldrsh @0x639c8); type = (u8)ITEM_DATA[id*9]
 * (lsls #3 + adds @0x639d0, ldrb @0x639d4); type > 0x10 -> -1
 * (movs r0,#0xff @0x639ca, bhi @0x639d8); si no EQUIP_POS_TAB[type].
 * Return (s8) (lsls/asrs #0x18 @0x639e2). id < 0: ver DESVIO en
 * inventory.h (ITEM_DATA_PRE cubre 0xeead0..0xeeaf0). */
int inven_get_equip_item_pos_from_inven_item(const unsigned char *it)
{
    signed char pos = -1;                       /* movs r0,#0xff @0x639ca */
    int id = (short)((unsigned)it[0] | ((unsigned)it[1] << 8));
    unsigned char type;

    if (id < 0) {
        if (id < -3)
            return -1;                          /* fuera de ITEM_DATA_PRE */
        type = ITEM_DATA_PRE[32 + id * 9];
    } else {
        type = ITEM_DATA[id * 9];               /* ldrb @0x639d4 */
    }
    if (type <= 0x10)                           /* bhi @0x639d8 */
        pos = EQUIP_POS_TAB[type];              /* ldrb @0x639e0 */
    return pos;
}

/* getEquipItemWithEnemyLevel @0x64a34 (ELF, Thumb, verificado con
 * capstone). Ver contrato en inventory.h; aqui se reproducen los casts
 * u16/s16 y los idivmod (trunc toward zero) del asm. */
int inven_get_equip_item_with_enemy_level(int level, int param)
{
    unsigned int lo, hi, r7;
    int upper, group, flag, matches, count2, idx, target;
    int q = level / 10;                         /* idivmod @0x64a3e */
    unsigned int r4 = (unsigned short)level;    /* lsls/lsrs @0x64a42 */
    unsigned int r6 = (unsigned int)level;      /* adds r6,r0,#0 @0x64a3c */

    if (q == 0) {                               /* beq @0x64a4c */
        lo = (unsigned short)(r4 - 2);          /* subs @0x64a54 */
        r4 = r4 + 3;                            /* adds @0x64a5a */
    } else if (q == 1) {                        /* bne @0x64a50 */
        lo = (unsigned short)(r4 - 2);          /* subs @0x64a5e */
        r4 = r4 + 4;                            /* adds @0x64a64 */
    } else {
        int q2 = level / -40;                   /* idivmod @0x64a6e */

        lo = (unsigned short)(r4 - 1);          /* subs @0x64a74 */
        lo = (unsigned short)(lo + (unsigned int)q2);   /* adds @0x64a78 */
        r4 = r4 + 1 + (level >> 3);             /* asrs #3 @0x64a80 */
    }
    hi = r4;                                    /* (u16) @0x64a8e */
    hi = (unsigned short)hi;
    if ((unsigned short)((unsigned short)level - 100) <= 9) {
        hi = (unsigned short)((unsigned short)level + 1 + (level >> 3));
        lo = (unsigned int)level;               /* adds r5,r6,#0 @0x64aa4 */
    } else {                                    /* bhi @0x64a98 */
        if ((short)(unsigned short)lo > 99)     /* cmp #0x63 @0x64aac */
            lo = (unsigned short)(lo - 100);    /* subs @0x64ab0 */
        if ((short)hi > 99)                     /* cmp @0x64aba */
            hi = (unsigned short)(hi - 100);    /* subs @0x64abe */
    }
    if ((short)(unsigned short)lo >= 0)         /* mvns/asrs mask @0x64ac8 */
        lo = (unsigned short)lo;
    else
        lo = 0;
    if ((short)lo > (short)hi) {                /* bgt @0x64adc */
        r7 = 1;                                 /* movs r7,#1 @0x64ae6 */
        upper = 100;                            /* movs r0,#0x64 @0x64ae4 */
    } else {
        r7 = lo;                                /* adds @0x64ade */
        upper = (int)hi;                        /* str r4,[sp,#0xc] */
    }
    if (param == 3) {                           /* cmp r1,#3 @0x64aee */
        unsigned int lv = (unsigned short)level;

        lo = (unsigned short)(lv - 0x16);       /* subs @0x64af6 */
        upper = (int)(unsigned short)(lv + 0xd);        /* adds @0x64af8 */
        if ((short)lo <= 0) {                   /* ble @0x64b0a */
            r6 = (unsigned int)upper;           /* ldr [sp,#0xc] @0x64b48 */
            r7 = 1;                             /* movs @0x64b4a */
            lo = 1;                             /* adds r5,r7,#0 @0x64b4c */
        } else if ((short)upper <= 100) {       /* ble @0x64b14 */
            r7 = (unsigned short)(lv - 0x7a);   /* subs @0x64b3a */
            r6 = (unsigned short)(lv - 0x57);   /* subs @0x64b3c */
        } else {
            int t = (short)lo;                  /* (s16)r5 @0x64b04 */
            int bits = ((unsigned int)t >> 31) +
                       ((unsigned)100 >= (unsigned)t);  /* adcs @0x64b1e */

            if ((unsigned char)bits == 0) {     /* beq @0x64b26 */
                r7 = (unsigned short)(lv - 0x7a);
                r6 = (unsigned short)(lv - 0x57);
            } else {
                r6 = (unsigned short)(lv - 0x57);   /* @0x64b28 */
                r7 = 1;                             /* movs @0x64b30 */
                upper = 100;                        /* str r1 @0x64b32 */
            }
        }
    }
    group = ((unsigned char)(param - 1) <= 1) ? 0 : param;  /* @0x64b54 */
    {
        int rnd = inven_rng(100);               /* movs r0,#0x64 @0x64b62 */

        flag = (unsigned char)(((unsigned int)rnd >> 31) +
                               ((unsigned)39 >= (unsigned)rnd));
    }                                           /* adcs @0x64b70 */
    matches = 0;                                /* str r3,[sp,#4] @0x64b7c */
    for (idx = 0; idx < 868; idx++) {           /* cmp 0xd9<<2 @0x64c20 */
        const unsigned char *rec = ITEM_DATA + idx * 9;
        const unsigned char *opt = ITEM_OPTION_DATA + idx * 0x1a;
        int opt0;

        if (!item_check_equip(rec[0]))          /* bl 0x63b3c @0x64b9c */
            continue;                           /* beq @0x64ba2 */
        if ((signed char)rec[1] != (signed char)group)   /* @0x64bae */
            continue;
        if ((signed char)rec[2] == -1)          /* adds #1, beq @0x64bba */
            continue;
        if (item_get_weapon_type((short)idx) != /* bl 0x63894 @0x64bc2 */
            (signed char)flag)
            continue;                           /* bne @0x64bce */
        opt0 = (short)((unsigned)opt[0] | ((unsigned)opt[1] << 8));
        if (opt0 >= (short)(unsigned short)lo &&/* cmp @0x64bda */
            opt0 <= (short)upper) {             /* ble @0x64be6 */
            matches = (unsigned short)(matches + 1);    /* @0x64bfc */
        } else if (opt0 >= (short)(unsigned short)r7 && /* @0x64bea */
                   opt0 <= (short)(unsigned short)r6) {  /* bgt @0x64bf6 */
            matches = (unsigned short)(matches + 1);
        }
    }
    if (matches == 0)
        return -1;                              /* beq @0x64c28 */
    target = inven_rng((short)matches) + 1;     /* bl 0x6baf4 @0x64c2e */
    count2 = 0;                                 /* str r2,[sp,#8] @0x64c38 */
    for (idx = 0; idx < 868; idx++) {
        const unsigned char *rec = ITEM_DATA + idx * 9;
        const unsigned char *opt = ITEM_OPTION_DATA + idx * 0x1a;
        int opt0;

        if (!item_check_equip(rec[0]))          /* bl @0x64c40 */
            continue;                           /* beq @0x64c46 */
        if ((signed char)rec[1] != group)       /* cmp @0x64c4e */
            continue;                           /* bne @0x64c50 */
        if ((signed char)rec[2] == -1)          /* adds #1, beq @0x64c58 */
            continue;
        if (item_get_weapon_type((short)idx) != /* bl @0x64c60 */
            (signed char)flag)
            continue;                           /* bne @0x64c6c */
        opt0 = (short)((unsigned)opt[0] | ((unsigned)opt[1] << 8));
        if (opt0 >= (short)(unsigned short)lo &&/* cmp @0x64c78 */
            opt0 <= (short)upper) {             /* ble @0x64c84 */
            count2 = (unsigned short)(count2 + 1);      /* @0x64c96 */
        } else if (opt0 >= (short)(unsigned short)r7 && /* @0x64c86 */
                   opt0 <= (short)(unsigned short)r6) {  /* @0x64c8e */
            count2 = (unsigned short)(count2 + 1);
        }
        if ((short)count2 == target)            /* cmp @0x64ca8 */
            return (short)idx;                  /* beq @0x64caa */
    }
    return -1;                                  /* 0xffff @0x64cca */
}

int inven_cooltime_counter;                     /* 0x110198 */
unsigned char inven_cooltime[10][0xa];          /* 0x10ff9e */

/* Lectura 1:1 del type byte ITEM_DATA[id*9] para los cooltime (ldrsb en
 * el asm). id < 0: el asm indexa ITEM_DATA con id*9 negativo; los bytes
 * @0xeead0..0xeeaf0 estan en gamedata.h como ITEM_DATA_PRE y el port los
 * usa para id in [-3,-1] (bit-exacto con el asm, ver DESVIO en
 * inventory.h); id <= -4 leeria fuera de ITEM_DATA_PRE (ids imposibles)
 * -> 0xff: nunca iguala un type real ni 0x1a. */
static unsigned char inven_item_type_byte(int id)
{
    if (id >= 0)
        return ITEM_DATA[id * 9];
    if (id < -3)
        return 0xff;
    return ITEM_DATA_PRE[32 + id * 9];
}

/* setInvenCooltimeCounter @0x4f204 (ELF, Thumb, verificado con
 * capstone). */
void inven_set_cooltime_counter(int v)
{
    inven_cooltime_counter = v;                 /* str [r3] @0x4f20a */
}

/* getInvenCooltimeCounter @0x4f214 (ELF, Thumb, verificado con
 * capstone). */
int inven_get_cooltime_counter(void)
{
    return inven_cooltime_counter;              /* ldr [r3] @0x4f21a */
}

/* checkInvenItemUse @0x4f224 (ELF, Thumb, verificado con capstone).
 * Recorre los 10 records x 0xa (fin r3+0x50 @0x4f234): cat == 3 ->
 * siguiente (ldrsb/cmp @0x4f238); type distinto -> siguiente
 * (ldrsb id*9 y rec[2]*9 @0x4f250/52); (s16)rec[6] > 0 -> 0
 * (ldrsh @0x4f246, bgt @0x4f25e). Agotado: (s8)ITEM_DATA[id*9] != 0x1a
 * -> 1 (@0x4f272); si no 1 solo si counter <= 0 ((c | (c-1)) >> 31
 * logico @0x4f27a..e). */
int inven_check_item_use(int id)
{
    int rec;

    for (rec = 0; rec < 10; rec++) {
        const unsigned char *p = inven_cooltime[rec];
        int rid = (short)((unsigned)p[2] | ((unsigned)p[3] << 8));

        if ((signed char)p[0] == 3)             /* beq @0x4f23c */
            continue;
        if ((signed char)inven_item_type_byte(id) !=
            (signed char)inven_item_type_byte(rid))     /* bne @0x4f256 */
            continue;
        if ((short)((unsigned)p[6] | ((unsigned)p[7] << 8)) > 0)
            return 0;                           /* bgt @0x4f25e */
    }
    if ((signed char)inven_item_type_byte(id) != 0x1a)  /* @0x4f272 */
        return 1;
    {
        int c = inven_get_cooltime_counter();   /* bl 0x4f214 @0x4f276 */

        return (int)(((unsigned)(c | (c - 1))) >> 31);  /* @0x4f27a..e */
    }
}

/* setInvenSameGroupTypeCooltime @0x4f294 (ELF, Thumb, verificado con
 * capstone). found = 0; recorre los 10 records x 0xa: cat == 3 ->
 * siguiente (@0x4f2b2); type distinto -> siguiente (@0x4f2cc);
 * (s16)rec[6] > 0 -> siguiente (@0x4f2d4); si no rec[6] = rec[8] = 0x3c
 * (strh @0x4f2d8/da) y found = 1. found -> return (@0x4f2ea);
 * (s8)ITEM_DATA[id*9] != 0x1a -> return (@0x4f2f6); counter != 0 ->
 * return (@0x4f2fe); si no setInvenCooltimeCounter(0x3c) (@0x4f302). */
void inven_set_same_group_type_cooltime(int id)
{
    int found = 0;                              /* movs r1,#0 @0x4f2ac */
    int rec;

    for (rec = 0; rec < 10; rec++) {
        unsigned char *p = inven_cooltime[rec];
        int rid = (short)((unsigned)p[2] | ((unsigned)p[3] << 8));

        if ((signed char)p[0] == 3)             /* beq @0x4f2b4 */
            continue;
        if ((signed char)inven_item_type_byte(id) !=
            (signed char)inven_item_type_byte(rid))     /* bne @0x4f2ce */
            continue;
        if ((short)((unsigned)p[6] | ((unsigned)p[7] << 8)) > 0)
            continue;                           /* bgt @0x4f2d6 */
        p[6] = 0x3c;                            /* strh [r3,#6] @0x4f2d8 */
        p[7] = 0;
        p[8] = 0x3c;                            /* strh [r3,#8] @0x4f2da */
        p[9] = 0;
        found = 1;                              /* movs r1,#1 @0x4f2dc */
    }
    if (found)                                  /* bne @0x4f2ea */
        return;
    if ((signed char)inven_item_type_byte(id) != 0x1a)  /* @0x4f2f6 */
        return;
    if (inven_get_cooltime_counter() != 0)      /* bl/cmp @0x4f2fa */
        return;
    inven_set_cooltime_counter(0x3c);           /* movs r0,#0x3c @0x4f302 */
}

unsigned char inven_char_set_data[0x100];   /* 0x11c4f2; tabla runtime de
 * charsets, stride 8 (+0 setAnim s16, +2 head s8, +4 body s16); la llena
 * changeSetAnim (no portado). Tamano reservado sin determinar: el asm no
 * comprueba limites. */
unsigned char inven_cur_weapon_type;        /* 0x7d040 */

/* stripItemInven @0x5f874 (ELF, Thumb, verificado con capstone).
 * Switch via __gnu_thumb1_case_uqi @0x6e990, tabla uqi @0x5f8fe. */
int inven_strip_item(void *unit, int idx, const InvenStripEnv *env)
{
    int dst = inven_find_empty((unsigned char *)inven_main,
                               (signed char)inven_main_max_size);
    int ret = 1;

    if (idx < 0)                                /* cmp/bge @0x5f898 */
        return 1;                               /* r3 = 1 @0x5f896 */
    {
        const unsigned char *src = inven_equip[idx];   /* [sp+4] @0x5f8a4 */
        short sid = (short)((unsigned)src[0] | ((unsigned)src[1] << 8));

        if (sid < 0)                            /* ldrsh/blt @0x5f8aa..b0 */
            return 1;
        if ((signed char)inven_main_cur_size >=
            (signed char)inven_main_max_size)   /* cmp/bge @0x5f8c6 */
            return 1;
        ret = 0;                                /* movs r3,#0 @0x5f8be */
        if (dst >= 0) {
            unsigned char *drec = inven_main[dst];   /* [sp+0xc] @0x5f8d4 */

            item_set(drec, sid, (signed char)src[0x12]);  /* bl 0x64230 */
            memcpy(drec, src, INVEN_RECORD_STRIDE);       /* blx @0x5f8e8 */
        }
        /* DESVIO: dst == -1 -> el asm copia a main[-1] (OOB); omitido. */
        inven_main_cur_size++;                  /* ldrb/add/strb @0x5f8f0 */
        switch (idx) {                          /* case_uqi @0x5f8fa */
        case 1:
            env->free_my_helmet(unit);          /* bl 0x58f28 @0x5f90e */
            break;
        case 3:
            env->free_my_sword(unit);           /* bl 0x59030 @0x5f940 */
            break;
        case 4:
            env->free_my_shield(unit);          /* bl 0x59084 @0x5f906 */
            break;
        case 6:
            env->change_armor(unit, 0);         /* @0x5f918 */
            env->change_righthand(unit, 0);     /* @0x5f920 */
            env->change_lefthand(unit, 0);      /* @0x5f928 */
            env->change_boots(unit, 0);         /* @0x5f930 */
            env->change_etc_layer(unit, 0);     /* @0x5f938 */
            break;
        default:
            break;                              /* idx 2/5 -> 0x5f944 */
        }
        {
            unsigned char *erec = inven_equip[idx];

            erec[0] = 0xFF;                     /* strh -1 @0x5f94e */
            erec[1] = 0xFF;
        }
        {
            int cs = env->get_char_set_type();  /* bl 0x5b19c @0x5f950 */

            if (cs < 0)                         /* cmp/blt @0x5f956..58 */
                return 0;
            {
                const unsigned char *tab = inven_char_set_data + cs * 8;

                env->change_head(unit, (signed char)tab[2]);          /* @0x5f968 */
                env->change_body(unit,
                    (short)((unsigned)tab[4] | ((unsigned)tab[5] << 8))); /* @0x5f970 */
                env->change_set_anim(unit,
                    (short)((unsigned)tab[0] | ((unsigned)tab[1] << 8))); /* @0x5f97c */
            }
            inven_cur_weapon_type =
                (unsigned char)env->get_current_weapon_type(); /* @0x5f982 */
            env->reset_my_stat(unit);           /* bl 0x5d174 @0x5f98e */
            ret = 1;                            /* movs r3,#1 @0x5f992 */
        }
    }
    return ret;
}

short *inven_main_sel_ptr;              /* 0x10eafc */
int inven_gem_count;                    /* 0x110ae8 */

/* getMainInvenItemIndex @0x28334 (ELF, Thumb, verificado con capstone):
 * ldrsh (s16) del puntero @0x10eafc. */
int inven_get_main_item_index(void)
{
    return (int)*inven_main_sel_ptr;    /* ldrsh [r3,#0] @0x2833c */
}

/* addGem @0x49cd0 (ELF, Thumb, verificado con capstone). */
void inven_add_gem(int v)
{
    int sum = v + inven_gem_count;      /* adds @0x49cd8 */

    inven_gem_count = sum;              /* str @0x49cdc */
    if (sum > 1000)                     /* cmp 0x3e8/ble @0x49ce0 */
        inven_gem_count = 1000;         /* str @0x49ce4 */
}

unsigned char inven_hero_class;             /* 0x11c5a1 */
unsigned char inven_wear_flags[0x45];       /* 0x11c37f */
unsigned char *inven_hero_unit;             /* el asm: *(int*)0x11181c */
unsigned char inven_job_allow[0x20];        /* 0x11c4e1 */
unsigned short inven_wear_min_lvl[4];       /* 0x11c59e/98/92/8c */

/* checkWearItem @0x2b888 (ELF, Thumb, verificado con capstone).
 * Mensajes .rodata del asm: 1 = 0x75d24 (x4 rutas), 2 = 0x75d31,
 * 3..6 = 0x75d3e/0x75d4b/0x75d58/0x75d65 (grupos 0x19..0x1c). */
int inven_check_wear_item(const unsigned char *rec, int param_2,
                          const InvenWearCheckEnv *env)
{
    int id = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
    int wt, type, cls, lvl_arg;

    if (id < 0)                             /* bge @0x2b89a */
        return 0;
    wt = item_get_weapon_type(id);          /* bl 0x63894 @0x2b8a2 */
    type = ITEM_DATA[id * 9];               /* ldrb @0x2b8bc */
    cls = inven_hero_class;                 /* ldrb @0x2b8b2 */
    lvl_arg = (wt != 0) ? param_2 : cls;    /* r1 heredado @0x2b9be */
    if (wt == 0) {
        if (cls == 2) {
            if ((unsigned char)(type - 7) > 1) {    /* bls @0x2b8c6 */
                env->set_popup_info(0, -1, 1, 0xf03300, -1, 1);
                return 0;
            }
            goto common;
        }
        if ((unsigned char)(type - 7) <= 1) {       /* bhi @0x2b8d6 */
            env->set_popup_info(0, -1, 1, 0xf03300, -1, 1);
            return 0;
        }
        if (param_2 != 4)                   /* bne @0x2b8f4 */
            goto common;
        if (cls == 0) {
            if ((signed char)inven_wear_flags[0x42] > 0 &&  /* ble @0x2b908 */
                inven_equip_slot_id(3) >= 0 &&              /* blt @0x2b916 */
                (unsigned char)(type - 4) <= 2) {           /* bhi @0x2b91c */
                env->set_popup_info(0, -1, 1, 0xf03300, -1, 1);
                return 0;
            }
            goto common;
        }
        if (cls == 1) {                     /* cmp r2,#1 @0x2b928 */
            if ((signed char)inven_wear_flags[0x44] > 0 &&  /* ble @0x2b93a */
                inven_equip_slot_id(3) >= 0 &&              /* blt @0x2b948 */
                (unsigned char)type <= 3) {                 /* bhi @0x2b94c */
                env->set_popup_info(0, -1, 1, 0xf03300, -1, 1);
                return 0;
            }
        }
        goto common;
    }
common:
    {
        short req = (short)((unsigned)rec[0x10] |
                            ((unsigned)rec[0x11] << 8));

        if (req > 0) {                      /* ble @0x2b95e */
            short herolvl = (short)(((unsigned)inven_hero_unit[0x90]) |
                ((unsigned)inven_hero_unit[0x91] << 8));    /* ldrsh @0x2b96a */

            if (herolvl < req) {            /* bge @0x2b96e */
                env->set_popup_info(0, -1, 2, 0xf03300, -1, 1);
                return 0;
            }
        }
    }
    if (inven_job_allow[(signed char)type] == 0)    /* beq @0x2b98e */
        return 1;
    {
        short group = (short)((unsigned)ITEM_OPTION_DATA[id * 0x1a] |
            ((unsigned)ITEM_OPTION_DATA[id * 0x1a + 1] << 8));
        int min_lvl = 0;                    /* movs r5,#0 @0x2b992 */
        int limit;

        if ((unsigned short)(group - 0x19) <= 3)    /* bhi @0x2b9a0 */
            min_lvl = inven_wear_min_lvl[group - 0x19]; /* ldrh @0x2b9ba */
        limit = inven_equip_limit_value(id, lvl_arg);   /* bl 0x66afc; r5=1 @0x2b9c6 */
        if ((short)min_lvl >= limit)        /* bge @0x2b9ca */
            return 1;
        if (group == -1)                    /* adds #1/bne @0x2b9d2 */
            return 1;
        if ((unsigned short)(group - 0x19) <= 3) {  /* @0x2ba04..0a */
            env->set_popup_info(0, -1, 3 + (group - 0x19), 0xf03300, -1, 1);
            return 0;
        }
        return 0;
    }
}

/* ===== SS9 - u9: sortInventory @0x629d8 ===== */

short inven_sort_main[INVEN_MAIN_SLOTS];    /* 0x11cb62 */
short inven_sort_stuff[INVEN_STUFF_SLOTS];  /* 0x11cb22 */
short inven_sort_card[96];                  /* 0x11ca62 */
short inven_sort_stash[64];                 /* 0x11c9e2 */
short inven_sort_aux3[3];                   /* 0x11c9dc */
unsigned char inven_aux3_cur_size;          /* 0x11e731 */
unsigned char inven_aux3[3][INVEN_RECORD_STRIDE]; /* 0x11e732 */

static int inven_sort_key(const unsigned char *recs, int idx)
{
    int off = idx * 0x6a;                       /* muls rX,rX,#0x6a */

    return (short)((unsigned)recs[off] |
                   ((unsigned)recs[off + 1] << 8));  /* ldrsh @0x62aaa */
}

void inven_sort_inventory(int mode)
{
    const unsigned char *recs;
    short *arr;
    int count, start, bound;
    unsigned outer;
    int i;

    switch (mode) {                             /* case_uhi @0x629e6 */
    case 0:                                     /* 0x62a4e */
        arr = inven_sort_main;
        recs = (const unsigned char *)inven_main;
        count = (signed char)inven_main_cur_size;
        start = 1;
        bound = 0;
        break;
    case 1:                                     /* 0x62a38 */
        arr = inven_sort_stuff;
        recs = (const unsigned char *)inven_stuff;
        count = (signed char)inven_stuff_cur_size;
        start = 2;
        bound = 1;
        break;
    case 2:                                     /* 0x62a22 */
        arr = inven_sort_card;
        recs = (const unsigned char *)inven_card;
        count = (signed char)inven_card_cur_size;
        start = 2;
        bound = 1;
        break;
    case 3:                                     /* 0x62a0c */
        arr = inven_sort_stash;
        recs = (const unsigned char *)inven_stash;
        count = (signed char)inven_stash_cur_size;
        start = 2;
        bound = 1;
        break;
    case 5:                                     /* 0x629f6 */
        arr = inven_sort_aux3;
        recs = (const unsigned char *)inven_aux3;
        count = (signed char)inven_aux3_cur_size;
        start = 2;
        bound = 1;
        break;
    default:                                    /* mode 4 / >5 -> 0x62d5a */
        return;
    }
    for (i = 0; (short)i < count; i++)          /* init @0x62a64 */
        arr[i] = (short)i;
    outer = (unsigned short)(count - 1);        /* subs @0x62a76 */
    while ((short)outer > bound) {              /* cmp/bgt @0x62ae6 */
        for (i = start; (short)i != (short)outer; i++) {  /* @0x62ad6 */
            short a = arr[i];                   /* ldrh [r3,#2]/[r3,#4] */
            short b = arr[i + 1];
            int ka = inven_sort_key(recs, a);
            int kb = inven_sort_key(recs, b);

            if (ka > kb) {                      /* cmp/ble @0x62ab2 */
                arr[i] = b;                     /* strh @0x62ac2 */
                arr[i + 1] = a;                 /* strh @0x62ac4 */
            }
        }
        outer = (unsigned short)(outer - 1);    /* subs @0x62ae0 */
    }
}

/* ===== SS10 - u10: gather/sortItem/sortAll @0x65964/0x65a40/0x65b78 ===== */

void inven_mc_knl_free(void *p)                 /* MC_knlFree @0x7bfc4 */
{
    if (p != 0)                                 /* @0x7bfca */
        free(p);                                /* bl free @0x7bfce */
}

static signed char inven_item_stackable_byte(int id)
{
    if (id >= 0)
        return (signed char)ITEM_DATA[id * 9 + 5];   /* ldrb @0x659a0 */
    if (id < -4)
        return -1;                  /* bajo ITEM_DATA_PRE: fuera de mapa */
    return (signed char)ITEM_DATA_PRE[32 + id * 9 + 5];
}

void inven_gather_overlap_item(unsigned char *recs, int count,
                               const InvenGatherEnv *env)
{
    unsigned char *ents;
    int i;
    int n = 0;

    if (count <= 0)                             /* ble @0x6596a */
        return;
    ents = malloc((unsigned)count * 6);         /* blx malloc @0x65974 */
    memset(ents, -1, (unsigned)count * 6);      /* blx memset @0x65980 */
    for (i = 0; (unsigned short)i != count; i++) {   /* @0x659c6 */
        const unsigned char *rec = recs + i * 0x6a;
        int id = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));

        if (inven_item_stackable_byte(id) == 0) {    /* bne @0x659a6 */
            unsigned char *e = ents + (unsigned short)n * 6;

            e[0] = (unsigned char)(i & 0xFF);        /* strh @0x659b2 */
            e[1] = (unsigned char)((i >> 8) & 0xFF);
            e[2] = rec[0];                           /* strh id @0x659ba */
            e[3] = rec[1];
            e[4] = rec[2];                           /* strh cnt @0x659c0 */
            e[5] = rec[3];
            n = (unsigned short)(n + 1);             /* @0x659b6 */
        }
    }
    if (n != 0) {                               /* beq @0x659d2 */
        int k;

        for (k = n - 1; k >= 0; k--) {          /* inverso @0x659f0 */
            const unsigned char *e = ents + (unsigned short)k * 6;
            int id = (short)((unsigned)e[2] | ((unsigned)e[3] << 8));
            int cnt = (short)((unsigned)e[4] | ((unsigned)e[5] << 8));
            int idx8 = (signed char)e[0];        /* ldrb+sext @0x659fa */

            env->remove_item_from_inven_use_idx(id, cnt, idx8);
        }
        for (k = 0; (unsigned short)k < (unsigned short)n; k++) {
            const unsigned char *e = ents + (unsigned short)k * 6;
            int id = (short)((unsigned)e[2] | ((unsigned)e[3] << 8));
            int cnt = (short)((unsigned)e[4] | ((unsigned)e[5] << 8));

            env->put_item_to_inven(id, cnt, 0);  /* @0x65a24 */
        }
    }
    inven_mc_knl_free(ents);                    /* @0x65a34 */
}

void inven_sort_item_inven(unsigned char *recs, int count_caller, int maxn,
                           int kind, const InvenGatherEnv *env)
{
    unsigned char tmp[INVEN_RECORD_STRIDE];     /* sp+0x20 */
    int count;
    short *idx;
    int i, j;

    memset(tmp, 0, sizeof(tmp));                /* @0x65a5e */
    if (kind != 3)                              /* beq @0x65a66 */
        inven_gather_overlap_item(recs, count_caller, env);  /* @0x65a6c */
    switch (kind) {                             /* case_uqi @0x65a78 */
    case 0:
        count = (signed char)inven_main_cur_size;    /* @0x65a80 */
        break;
    case 1:
        count = (signed char)inven_stuff_cur_size;   /* @0x65a84 */
        break;
    case 2:
        count = (signed char)inven_card_cur_size;    /* @0x65a88 */
        break;
    case 3:
        count = (signed char)inven_stash_cur_size;   /* @0x65a8c */
        break;
    default:
        count = 0;                              /* bhi @0x65a74 */
        break;
    }
    idx = malloc((unsigned)maxn << 1);          /* blx malloc @0x65a98 */
    for (i = 0; i < count; i++)                 /* strh @0x65aa4 */
        idx[i] = (short)i;
    for (i = 0; i < count; i++) {               /* cmp blt @0x65b42 */
        int s4 = i + 1;                         /* sp+0xc @0x65b34 */
        unsigned char *pi = recs + i * 0x6a;    /* r7 @0x65b32 */
        unsigned char *pj = recs + s4 * 0x6a;   /* r6 @0x65ac8 */

        for (j = 0; j + s4 < count; j++) {      /* @0x65b26 */
            int id_i = (short)((unsigned)pi[0] |
                               ((unsigned)pi[1] << 8));  /* ldrsh @0x65ad6 */
            int id_j = (short)((unsigned)pj[0] |
                               ((unsigned)pj[1] << 8));  /* ldrsh @0x65ada */

            if (id_i > id_j) {                  /* cmp ble @0x65ade */
                short t;

                memcpy(tmp, pj, INVEN_RECORD_STRIDE);   /* @0x65ae6 */
                memcpy(pj, pi, INVEN_RECORD_STRIDE);   /* @0x65af0 */
                memcpy(pi, tmp, INVEN_RECORD_STRIDE);   /* @0x65afa */
                t = idx[s4 + j];                /* @0x65b08 */
                idx[s4 + j] = idx[i];           /* @0x65b14 */
                idx[i] = t;                     /* @0x65b1c */
            }
            pj += 0x6a;                         /* @0x65b20 */
        }
    }
    inven_mc_knl_free(idx);                     /* @0x65b48 */
}

void inven_sort_all_item_inven(int with_stash, const InvenGatherEnv *env)
{
    if (with_stash != 0)                        /* beq @0x65b80 */
        inven_sort_item_inven((unsigned char *)inven_stash,
                              (signed char)inven_stash_cur_size, 0x40, 3,
                              env);             /* @0x65b92 */
    inven_sort_item_inven((unsigned char *)inven_main,
                          (signed char)inven_main_cur_size, 0x70, 0,
                          env);                 /* @0x65ba6 */
    inven_sort_item_inven((unsigned char *)inven_stuff,
                          (signed char)inven_stuff_cur_size, 0x20, 1,
                          env);                 /* @0x65bba */
    inven_sort_item_inven((unsigned char *)inven_card,
                          (signed char)inven_card_cur_size, 0x60, 2,
                          env);                 /* @0x65bce */
}

/* ===================== SS11 (u11): removeItem chain ===================== */

unsigned char inven_autoloot_state;         /* 0x1101e1 (ptr GOT 0x79af4) */
unsigned char inven_main_autosort_flag;     /* 0x10673c (GOT 0x7934c) */

/* setAutoLootState @0x4edcc (ELF, Thumb, verificado con capstone):
 *   r3 = *(GOT 0x79af4) = 0x1101e1; *(u8*)r3 = (u8)r0. */
void inven_set_auto_loot_state(int v)
{
    inven_autoloot_state = (unsigned char)v;    /* strb @0x4edd2 */
}

/* resetSlotSum @0x284cc (ELF, Thumb, verificado con capstone):
 *   rec = cooltime + slot*0xa; cat = (s8)rec[0]; itemId = (s16)rec[2]
 *   (ldrh + sext @0x284de); cat == 3 || itemId < 0 -> rec[4] = 0
 *   (strh @0x284ec, 2 bytes); si no cat2 = getItemInvenType(itemId)
 *   (r0 = itemId @0x284f2) y rec[4] = (u16)getItemTotalCount(recs,
 *   (s8)*count_ptr, itemId) (bl 0x65018 @0x28520); cat2 fuera de
 *   0/1/2 -> return sin escribir. */
void inven_reset_slot_sum(int slot)
{
    unsigned char *rec = &inven_cooltime[slot][0];      /* @0x284d8..da */
    int cat = (signed char)rec[0];                      /* ldrsb @0x284dc */
    int item_id = (short)((unsigned)rec[2] |
                          ((unsigned)rec[3] << 8));     /* ldrh+sext @0x284de */

    if (cat == 3 || item_id < 0) {                      /* @0x284e0..e8 */
        rec[4] = 0;                                     /* strh @0x284ec */
        rec[5] = 0;
        return;                                         /* b 0x28526 */
    }
    {
        unsigned char *max, *cur, *arr;
        int cat2 = inven_get_item_inven_type(item_id);  /* bl 0x62930 */

        inven_pick(cat2, &max, &cur, &arr);
        if (arr == 0)                                   /* bne 0x28526 */
            return;
        {
            int count = (signed char)*cur;              /* ldrsb @0x2851e */
            int total = inven_get_item_total_count(arr, count, item_id);

            rec[4] = (unsigned char)(total & 0xff);     /* strh @0x28524 */
            rec[5] = (unsigned char)((total >> 8) & 0xff);
        }
    }
}

/* resetSlotSumItemId @0x28548 (ELF, Thumb, verificado con capstone):
 *   loop slot = 0..7 (r2 u8): si (s8)rec[0] != 3 && (s16)rec[2] == id
 *   -> resetSlotSum((s8)slot) y return; primer match gana. */
void inven_reset_slot_sum_item_id(int id)
{
    int slot;                                           /* r2 @0x2854c */

    for (slot = 0; slot < 8; slot++) {                  /* @0x28552..76 */
        const unsigned char *rec = &inven_cooltime[slot][0];
        int cid = (short)((unsigned)rec[2] | ((unsigned)rec[3] << 8));

        if ((signed char)rec[0] != 3 && cid == (short)id) {
            inven_reset_slot_sum((signed char)slot);    /* bl 0x284cc */
            return;
        }
    }
}

/* removeCopyItem @0x62d60 (ELF, Thumb, verificado con capstone; ver
 * contrato SS11 en inventory.h). */
void inven_remove_copy_item(int id, int idx)
{
    unsigned char *max, *cur, *arr;
    int cat = inven_get_item_inven_type(id);            /* bl 0x62930 @0x62d68 */
    int count, j, s;
    unsigned char *dst;

    inven_pick(cat, &max, &cur, &arr);
    if (arr == 0)                                       /* b 0x62f5a @0x62d7e */
        return;
    count = (signed char)*cur;                          /* ldrb @0x62d84 */

    if (id == 0x312)                                    /* lit@062f7c @0x62da6 */
        inven_set_auto_loot_state(0);                   /* bl 0x4edcc @0x62dae */

    for (s = 0; s < 8; s++) {                           /* @0x62db6..e56 */
        unsigned char *cr = &inven_cooltime[s][0];
        int cid = (short)((unsigned)cr[2] | ((unsigned)cr[3] << 8));

        if ((signed char)cr[0] == cat && cid >= 0 && cid == (short)idx) {
            cr[2] = 0xff;                               /* strh -1 @0x62dd6 */
            cr[3] = 0xff;
        }
    }

    dst = arr + idx * INVEN_RECORD_STRIDE;              /* sp[0xc] @0x62e0c..16 */
    for (j = idx + 1; j < count; j++) {                 /* cabecera @0x62f08 */
        for (s = 0; s < 8; s++) {
            unsigned char *cr = &inven_cooltime[s][0];
            int cid = (short)((unsigned)cr[2] | ((unsigned)cr[3] << 8));

            if ((signed char)cr[0] == cat && cid >= 0 && cid == (short)j) {
                int v = (short)(j - 1);                 /* adds r7,r6 @0x62e5e */

                cr[2] = (unsigned char)(v & 0xff);      /* strh @0x62e80 */
                cr[3] = (unsigned char)((v >> 8) & 0xff);
            }
        }
        memcpy(dst, dst + INVEN_RECORD_STRIDE, INVEN_RECORD_STRIDE); /* @0x62efa */
        dst += INVEN_RECORD_STRIDE;                     /* @0x62ef8 */
    }

    if (count > 0) {                                    /* ble 0x62f24 @0x62f16 */
        unsigned char *last = arr + (count - 1) * INVEN_RECORD_STRIDE;

        last[0] = 0xff;                                 /* strh 0xffff @0x62f22 */
        last[1] = 0xff;
    }
    *cur = (unsigned char)(count - 1);                  /* strb @0x62f44 */

    if (cat == 0 && inven_main_autosort_flag != 0)      /* @0x62f46..52 */
        inven_sort_inventory(0);                        /* bl 0x629d8 @0x62f56 */
}

/* removeItemFromInvenUseIdx @0x62f88 (ELF, Thumb, verificado con
 * capstone; ver contrato SS11 en inventory.h). */
int inven_remove_item_from_inven_use_idx(int id, int n, int idx)
{
    unsigned char *max, *cur, *arr;
    unsigned char *rec;
    int id_at;

    if (idx < 0 || id < 0)                              /* @0x62f8e..94 */
        return 0;
    {
        int cat = inven_get_item_inven_type(id);        /* bl 0x62930 @0x62f96 */

        inven_pick(cat, &max, &cur, &arr);
        if (arr == 0)                                   /* bne 0x63004 */
            return 0;
    }
    rec = arr + idx * INVEN_RECORD_STRIDE;              /* @0x62fb6..bc */
    id_at = (short)((unsigned)rec[0] |
                    ((unsigned)rec[1] << 8));           /* ldrsh @0x62fc0 */
    if (id_at != (short)id)                             /* cmp/bne @0x62fc4 */
        return 0;

    if (inven_item_stackable_byte(id) == 0) {           /* ldrsb/bne @0x62fd6..da */
        int c = (unsigned)(((unsigned)rec[2] |
                            ((unsigned)rec[3] << 8)) - (unsigned)n) & 0xffffu;

        rec[2] = (unsigned char)(c & 0xff);             /* strh @0x62fe6 */
        rec[3] = (unsigned char)((c >> 8) & 0xff);
        if ((short)c > 0) {                             /* bgt 0x62ffa @0x62fee */
            inven_reset_slot_sum_item_id(id_at);        /* bl 0x28548 @0x62ffc */
            return 1;                                   /* @0x63000 */
        }
        rec[2] = 0;                                     /* strh r1=0 @0x62ff0 */
        rec[3] = 0;
    }
    inven_remove_copy_item(id, idx);                    /* bl 0x62d60 @0x62ff6 */
    inven_reset_slot_sum_item_id(id_at);                /* bl 0x28548 @0x62ffc */
    return 1;
}

/* ===================== SS12 (u12): busqueda y getSortIndex ============== */

/* searchItemIdx @0x62784 (ELF, Thumb, verificado con capstone):
 *   loop i (s8) mientras (s8)i < count: if (s16)rec[i*0x6a][0] == id
 *   -> return (s8)i; agotado -> -1. */
int inven_search_item_idx(const unsigned char *recs, int count, int id)
{
    int i;

    for (i = 0; (signed char)i < count; i++) {          /* @0x6279e..a4 */
        const unsigned char *rec = recs + i * INVEN_RECORD_STRIDE;
        int rid = (short)((unsigned)rec[0] |
                          ((unsigned)rec[1] << 8));     /* ldrsh @0x62792 */

        if (rid == id)                                  /* cmp/beq @0x62794 */
            return (signed char)i;                      /* sext @0x627a8 */
    }
    return -1;                                          /* movs #0xff @0x627a6 */
}

/* removeItemFromInven @0x6301c (ELF, Thumb, verificado con capstone):
 *   if (id < 0) return 0 (@0x63028). cat = getItemInvenType(id)
 *   (r0 = id @0x6302c; el pdc perdio el argumento). records via GOT
 *   (0x792e8/0x7961c/0x79314) y count = (s8)**ptr de MAX (0x792f8 ->
 *   0x123b48 main_max, 0x794a8 -> 0x122e06 stuff_max, 0x79310 ->
 *   0x120644 card_max: busca sobre MAX, no sobre cur). idx =
 *   searchItemIdx(recs, count, id) (bl 0x62784 @0x63062); idx < 0 ->
 *   return 0. Si (s8)ITEM_DATA[id*9+5] == 0 (stackable, GOT 0x792e0):
 *   c = (u16)((u16)rec[idx][2] - n), strh ANTES de decidir (@0x63092);
 *   (s16)c > 0 -> return 1 (sin eliminar, SIN resetSlotSumItemId);
 *   c <= 0 -> rec[2] = 0 y removeCopyItem(id, idx). No stackable ->
 *   removeCopyItem(id, idx). Return 1 en ambos. A diferencia de
 *   removeItemFromInvenUseIdx @0x62f88, aqui NO se llama a
 *   resetSlotSumItemId y el campo count de busqueda es max_size. */
int inven_remove_item_from_inven(int id, int n)
{
    unsigned char *max, *cur, *arr;
    int cat, idx;

    if (id < 0)                                         /* @0x63028 */
        return 0;
    cat = inven_get_item_inven_type(id);                /* bl 0x62930 @0x6302c */
    inven_pick(cat, &max, &cur, &arr);
    if (arr == 0)                                       /* bne 0x630ae */
        return 0;
    idx = inven_search_item_idx(arr, (signed char)*max, id); /* @0x63062 */
    if (idx < 0)                                        /* blt @0x6306c */
        return 0;

    if (inven_item_stackable_byte(id) == 0) {           /* ldrsb/bne @0x6307a */
        unsigned char *rec = arr + idx * INVEN_RECORD_STRIDE;
        int c = (unsigned)(((unsigned)rec[2] |
                            ((unsigned)rec[3] << 8)) - (unsigned)n) & 0xffffu;

        rec[2] = (unsigned char)(c & 0xff);             /* strh @0x63092 */
        rec[3] = (unsigned char)((c >> 8) & 0xff);
        if ((short)c > 0)                               /* bgt @0x6309a */
            return 1;                                   /* r7 = 1 @0x6308a */
        rec[2] = 0;                                     /* strh r2=0 @0x6309c */
        rec[3] = 0;
        inven_remove_copy_item(id, idx);                /* bl 0x62d60 @0x630a0 */
        return 1;                                       /* r7 = 1 */
    }
    inven_remove_copy_item(id, idx);                    /* bl 0x62d60 @0x630a8 */
    return 1;                                           /* movs r7,#1 @0x630ac */
}

/* getSortIndex @0x630d4 (ELF, Thumb, verificado con capstone):
 *   gate = *(u8*)*(u32*)GOT 0x7934c -> byte 0x10673c (el MISMO byte
 *   que gatea sortInventory(0) en removeCopyItem @0x62f4a). Si
 *   gate != 0: idx = (u16)inven_sort_main[(u32)idx] (lsls #1 +
 *   ldrh @0x630e2..e8; arr via GOT 0x79d6c -> 0x11cb62). Return
 *   (s16)idx. */
int inven_get_sort_index(int idx)
{
    if (inven_main_autosort_flag != 0)                  /* @0x630dc..de */
        idx = (unsigned short)inven_sort_main[(unsigned int)idx];
    return (short)idx;                                  /* @0x630ea..ec */
}

/* ===================== SS13 (u13): checkUseStatInit ==================== */

unsigned char inven_use_stat_sel;            /* 0x11c5a1 (GOT 0x794a4) */
short *inven_use_stat_cur;                   /* 0x100460 (GOT 0x79a9c) */
short *inven_use_req3;                       /* 0x11c58a (GOT 0x79720) */
short *inven_use_req2;                       /* 0x11c590 (GOT 0x79718) */
short *inven_use_req1;                       /* 0x11c596 (GOT 0x79710) */
short *inven_use_req0;                       /* 0x11c59c (GOT 0x79708) */

/* checkUseStatInit @0x635b4 (ELF, Thumb, verificado con capstone):
 *   sel = (s8)*(u8*)0x11c5a1; cur = (short*)((char*)*(0x100460) +
 *   sel*0xc) (muls r2,#0xc @0x635ce). Comparaciones en orden:
 *   (s16)*req0 @0x11c59c > cur[0] -> return 1 (@0x635d8); (s16)*req1
 *   @0x11c596 > cur[1] -> 1 (@0x635ea); (s16)*req2 @0x11c590 >
 *   cur[2] -> 1 (@0x635fa); (s16)*req3 @0x11c58a > cur[3] -> 1
 *   (@0x6360a); si no -> 0 (@0x6360e). Return truncado a u8.
 *   Tabla: entrada de 12 bytes = 4 shorts (cur0..cur3) por slot. */
int inven_check_use_stat_init(void)
{
    int sel = (signed char)inven_use_stat_sel;          /* @0x635c4..cc */
    const short *cur = (const short *)((const char *)inven_use_stat_cur
                                        + sel * 0xc);

    if ((short)*inven_use_req0 > cur[0])                /* @0x635d8..da */
        return 1;
    if ((short)*inven_use_req1 > cur[1])                /* @0x635ea..ec */
        return 1;
    if ((short)*inven_use_req2 > cur[2])                /* @0x635fa..fc */
        return 1;
    if ((short)*inven_use_req3 > cur[3])                /* @0x6360a..0c */
        return 1;
    return 0;                                           /* @0x6360e */
}

/* ===================== SS14 (u14): getFoodGroupItemId =================== */

short inven_current_field_map;               /* 0x110efe (GOT ELF 0x79324) */

/* getFoodGroupItemId @0x63a44 (ELF, Thumb, verificado con capstone).
 * Ver contrato SS14 en inventory.h: bucle 1 cuenta items tipo 0x12 con
 * la logica odd/even/else sobre (s8)rec[2]; bucle 2 recorre tipo 0x19
 * (el pdc dice 0x12 en ambos bucles: mal) y devuelve el (s16)indice del
 * item objetivo = getRandom((s16)count)+1-esimo match. */
int inven_get_food_group_item_id(void)
{
    int fm = (short)inven_current_field_map;            /* ldrsh @0x63a56 */
    const unsigned char *ment = MAP_DATA + fm * 0x24;   /* muls @0x63a5c */
    int food_id = (int)(ment[0xc] | (ment[0xd] << 8));  /* ldrh @0x63a60 */
    int fid = (short)food_id;                           /* asrs #0x10 @0x63a72 */
    int odd = food_id & 1;                              /* ands @0x63a6a */
    unsigned short count = 0;                           /* movs r0,#0 @0x63a6e */
    int idx, target, ordinal;

    for (idx = 0; idx < 868; idx++) {                   /* r7 = base+0x1e84 */
        const unsigned char *rec = ITEM_DATA + idx * 9;
        int m;

        if ((signed char)rec[0] != 0x12)                /* ldrsb/cmp @0x63a78 */
            continue;                                   /* bne @0x63a7c */
        m = fid - 1;                                    /* subs @0x63a7e */
        if ((unsigned)m <= 0xe) {                       /* cmp #0xe/bhi @0x63a80 */
            if (odd == 1) {                             /* cmp r6,#1 @0x63a86 */
                if ((signed char)rec[2] != fid)         /* cmp @0x63a8e */
                    continue;                           /* bne @0x63ab0 */
            } else {
                if ((signed char)rec[2] != m)           /* cmp @0x63a98 */
                    continue;                           /* bne @0x63ab0 */
            }
        } else {
            if (fid < 0)                                /* cmp/blt @0x63a9e */
                return -1;                              /* -> 0x63b20 */
            if ((signed char)rec[2] == -1)              /* adds #1/beq @0x63aa6 */
                continue;                               /* beq @0x63ab0 */
        }
        count = (unsigned short)(count + 1);            /* adds/lsls/lsrs @0x63aaa */
    }
    if (count == 0)
        return -1;                                      /* beq @0x63ab8 */
    target = inven_rng((short)count) + 1;               /* bl 0x6baf4 @0x63abe */
    ordinal = 0;                                        /* movs r3,#0 @0x63ac6 */
    for (idx = 0; idx < 868; idx++) {                   /* 0xd9<<2 @0x63b14 */
        const unsigned char *rec = ITEM_DATA + idx * 9;
        int m;

        if ((signed char)rec[0] != 0x19)                /* ldrsb/cmp @0x63ad2 */
            continue;                                   /* bne @0x63b0c */
        m = fid - 1;                                    /* subs @0x63ad8 */
        if ((unsigned)m <= 0xe) {                       /* cmp/bhi @0x63ada */
            if (odd == 1) {                             /* cmp r5,#1 @0x63ade */
                if ((signed char)rec[2] != fid)         /* cmp @0x63ae6 */
                    goto check;                         /* bne @0x63b04 */
            } else {
                if ((signed char)rec[2] != m)           /* cmp @0x63af0 */
                    goto check;                         /* bne @0x63b04 */
            }
        } else {
            if ((signed char)rec[2] == -1)              /* adds #1/beq @0x63afa */
                goto check;                             /* beq @0x63b04 */
        }
        ordinal = (unsigned short)(ordinal + 1);        /* adds @0x63afe */
check:
        if (target == (short)ordinal)                   /* lsls/asrs/cmp @0x63b04 */
            return (short)idx;                          /* beq @0x63b0a (r2) */
    }
    return -1;                                          /* 0x63b20 */
}

/* =================== SS15 (u15): getCrystalSocketCount ================== */

/* getCrystalSocketCount @0x6436c (ELF, Thumb, verificado con capstone).
 * Ver contrato SS15 en inventory.h: rec = puntero a record de sockets
 * de cristal (short*); cuenta los slots (s16) >= 0 entre rec[3..]. */
int inven_get_crystal_socket_count(const short *rec)
{
    int i, n, count;

    if (rec == 0)                                   /* subs/beq @0x6436e */
        return -1;                                  /* movs/rsbs @0x643a8 */
    if (!item_check_equip(ITEM_DATA[rec[0] * 9]))   /* ldrsh id @0x64376,
                                                     * ldrsb tipo @0x64380,
                                                     * bl 0x63b3c @0x64382 */
        return -1;                                  /* beq @0x64388 */
    n = (signed char)rec[2];                        /* ldrsb [r4,#4] @0x6438e */
    count = 0;                                      /* adds r0,r3,#0 @0x64390 */
    for (i = 0; i < n; i++) {                       /* cmp/blt @0x643a2 */
        if ((short)rec[3 + i] >= 0)                 /* ldrsh [r4,#6] @0x64396,
                                                     * mvns/lsrs #0x1f: bit=1
                                                     * sii (s16)v >= 0 */
            count++;                                /* adds r0,r0,r1 @0x643a0 */
    }
    return count;                                   /* pop @0x643ac */
}

/* ============ SS16 (u16): isRecipeAll + isCardAll ======================= */

unsigned char inven_recipe_slot_used[30];    /* 0x110c50 (GOT ELF 0x794b8) */

/* isRecipeAll @0x64fc0 (ELF, Thumb, verificado con capstone): recorre
 * 30 bytes de 0x110c50 (ldrb @0x64fc8); el PRIMER byte == 0 devuelve 0
 * (beq @0x64fcc -> bx lr con r0 = 0); si agota los 30 -> 1 (movs
 * @0x64fd4). */
int inven_is_recipe_all(void)
{
    int i;                                          /* movs r2,#0 @0x64fc2 */

    for (i = 0; i < 30; i++) {                      /* cmp #0x1e @0x64fd0 */
        if (inven_recipe_slot_used[i] == 0)         /* ldrb @0x64fc8 */
            return 0;                               /* beq @0x64fcc */
    }
    return 1;                                       /* movs r0,#1 @0x64fd4 */
}

/* isCardAll @0x64fdc (ELF, Thumb, verificado con capstone): recorre
 * inven_card (GOT 0x79314 -> 0x120646) con paso 0x6a mientras
 * r2 != 0x9f<<6 = 0x27c0 = 96*0x6a: OJO, son 96 records, no los 104
 * slots del array (los slots 96..103 NO se escanean). Si algun
 * (s16)card[i][0] < 0 (ldrsh @0x64fea, blt @0x64fee) -> 0 (movs
 * @0x64ffa); si todos >= 0 -> 1 (movs @0x64ff6). */
int inven_is_card_all(void)
{
    int i;                                          /* movs r2,#0 @0x64fe2 */

    for (i = 0; i < 96; i++) {                      /* 0x27c0/0x6a = 96 */
        if ((short)(inven_card[i][0] |
                    (inven_card[i][1] << 8)) < 0)   /* ldrsh/blt @0x64fea */
            return 0;                               /* movs r0,#0 @0x64ffa */
    }
    return 1;                                       /* movs r0,#1 @0x64ff6 */
}

/* ============ SS17 (u17): initUsingCrystalSlotInfo ====================== */

short inven_using_crystal_sel[2];            /* 0x11c914 (GOT ELF 0x79d84) */

/* initUsingCrystalSlotInfo @0x65004 (ELF, Thumb, verificado con
 * capstone): r3 = *(GOT 0x79d84) = 0x11c914; r2 = -1 (movs/rsbs
 * @0x65006..08); strh r2,[r3] @0x6500e y strh r2,[r3,#2] @0x65010.
 * Sin retorno (bx lr). */
void inven_init_using_crystal_slot_info(void)
{
    inven_using_crystal_sel[0] = -1;                /* strh @0x6500e */
    inven_using_crystal_sel[1] = -1;                /* strh [r3,#2] @0x65010 */
}

/* ============ SS18 (u18): checkCardItem ================================= */

/* checkCardItem @0x64a20 (ELF, Thumb, verificado con capstone): 6
 * instrucciones, sin globals. r3 = (u8)(id - 0x11) (subs @0x64a22,
 * lsls/lsrs #0x18 @0x64a24); cmp r2(1), r3 + adcs r0,r0 @0x64a2c:
 * devuelve el carry de cmp 1, r3 = 1 sii (u8)(id-0x11) <= 1 (ids
 * 0x11/0x12 modulo 256; p.ej. id 0x111 tambien da 1). Nota: el carry
 * de cmp r2,r3 es r2 >= r3 sin signo. */
int inven_check_card_item(int id)
{
    unsigned int d = ((unsigned)id - 0x11) & 0xFF;  /* subs+zx @0x64a22 */

    return d <= 1;                                  /* cmp/adcs @0x64a2c */
}

/* ============ SS19 (u19): getMeltingResutItemId ========================= */

/* MELTING_RESULT_TAB @ELF 0x77a60 (6 u16; el asm limita el indice a
 * <= 5 con bhi @0x65d0e, el resto de la tabla es inalcanzable). */
static const unsigned char MELTING_RESULT_TAB[12] = {
    0xc2, 0x02, 0xc3, 0x02, 0xc4, 0x02, 0xc5, 0x02, 0xc6, 0x02, 0xc7, 0x02
};

/* getMeltingResutItemId @0x65d04 (ELF, Thumb, verificado con
 * capstone): d = (u16)(id - 778) (adds r0, 0xfffffcf6 @0x65d06 +
 * zero-extend lsls/lsrs #0x10 @0x65d08..0a); d > 5 -> -1 (bhi
 * @0x65d0e, lit 0xffff + asrs = (s16)-1); si no r0 = (u16)ldrh
 * [0x77a60 + d*2] (lsls #1 @0x65d12, tabla via pc-rel 0x65d18 +
 * 0x11cd0 = 0x779e8, adds #0x78 @0x65d16) y return (s16) @0x65d1e. */
int inven_get_melting_result_item_id(int id)
{
    unsigned int d = ((unsigned)id + 0xfffffcf6u) & 0xFFFF;  /* @0x65d06 */

    if (d > 5)                                      /* cmp/bhi @0x65d0c */
        return -1;                                  /* (s16)-1 @0x65d1c */
    return (short)(unsigned short)(MELTING_RESULT_TAB[d * 2] |
                                   (MELTING_RESULT_TAB[d * 2 + 1] << 8));
}

/* ============ SS20 (u20): getItemInfoTotalLine ========================== */

int inven_item_info_total_line;              /* 0x10eaf4 (GOT ELF 0x79780) */

/* getItemInfoTotalLine @0x2d968 (ELF, Thumb, verificado con capstone):
 * 5 instrucciones: r3 = *(GOT 0x79780) = &0x10eaf4; return *(u32*)r3
 * (ldr @0x2d96e). Getter puro del contador de lineas de info de item. */
int inven_get_item_info_total_line(void)
{
    return inven_item_info_total_line;              /* ldr @0x2d96e */
}

/* ============ SS21 (u21): getDrawItemInfoStartY + setItemInfoTotalLine == */

int inven_draw_item_info_start_y;            /* 0x10eaf8 (GOT ELF 0x79694) */

/* getDrawItemInfoStartY @0x2cb90 (ELF, Thumb, verificado con
 * capstone): getter puro de 5 instrucciones: r3 = *(GOT 0x79694) =
 * &0x10eaf8; return *(u32*)r3 (ldr @0x2cb96). */
int inven_get_draw_item_info_start_y(void)
{
    return inven_draw_item_info_start_y;            /* ldr @0x2cb96 */
}

/* setItemInfoTotalLine @0x2d958 (ELF, Thumb, verificado con
 * capstone): setter de 5 instrucciones: r3 = *(GOT 0x79780) =
 * &0x10eaf4; *(u32*)r3 = r0 (str @0x2d95e). Par writer de
 * getItemInfoTotalLine @0x2d968 (u20). */
void inven_set_item_info_total_line(int v)
{
    inven_item_info_total_line = v;                 /* str @0x2d95e */
}
