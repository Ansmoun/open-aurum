/* Golden de sortItemInven 0x65a40 (u303). Compila con el set de
 * dropaloot_test.py (inventory.c + question.c + item.c + unitstatus.c +
 * rng.c + drop.c); inven_sort_item_inven REAL del port, globals REALES
 * (inven_main 0x123b4a / inven_main_cur_size 0x123b49 / inven_stuff
 * 0x122e08 / inven_stuff_cur_size 0x122e07 / inven_card 0x120646 /
 * inven_card_cur_size 0x120645 / inven_unk_11ebc4 0x11ebc4 /
 * inven_unk_11ebc3_cur 0x11ebc3). Uso: sortinv_golden <escenario>.
 * Dump: linea "ids..." (id s16 cnt u16 x 8 slots del arr de la
 * categoria) y linea "cur=<byte>" (count global tras la llamada).
 * gather_n arbitrario no apilable (gather no-op demostrable) en los
 * escenarios de orden; NOTA u304: el caller real sortAllItemInven
 * 0x65b78 pasa (s8)count actual, no 0. El gate kind==3 (sin gather)
 * se discrimina en el escenario 3 con ids apilables 0x2c2. Los internos
 * de gatherOverlapItem NO se re-modelan aqui (golden propio en u137).
 * Escenarios:
 *  0: k0 n=5 ids [5,-2,5,0,3]          -> [-2,0,3,5,5] cnts [2,4,5,1,3]
 *  1: k1 n=3 ids [9,1,9]               -> [1,9,9]
 *  2: k2 n=2 ids [7,-1]                -> [-1,7]
 *  3: k3 n=3 ids [0x2c2,4,0x2c2] gather_n=3 -> SIN gather (kind==3):
 *     [4,0x2c2,0x2c2], stuff/main intactos
 *  4: kind 7 (bhi)                     -> sin tocar, cur=3
 *  5: k0 cur=0x80 ((s8)=-128)          -> sin tocar, cur=0x80
 *  6: k0 n=4 ids [2,3,2,1]             -> [1,2,2,3] (iguales: solo >)
 *  7: k0 n=4, solo slot 2 = id 7       -> vacios id 0 primero
 *  8: k0 arr 5 records, cur=3, gather_n=5 -> count SE RELEE (3): solo
 *     ordena los 3 primeros
 *  9: k0 n=1                           -> sin cambio
 * 10: k0 n=5 ids todos 0x2c2           -> sin swaps (comparacion >)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gamedata.h"
#include "inventory.h"

#define NSLOT 8

static unsigned short ids[NSLOT];
static unsigned short cnts[NSLOT];

static void dump(const unsigned char *arr, int cur)
{
    int i;

    for (i = 0; i < NSLOT; i++) {
        ids[i] = (unsigned short)(arr[i * INVEN_RECORD_STRIDE] |
                                  (arr[i * INVEN_RECORD_STRIDE + 1] << 8));
        cnts[i] = (unsigned short)(arr[i * INVEN_RECORD_STRIDE + 2] |
                                   (arr[i * INVEN_RECORD_STRIDE + 3] << 8));
    }
    for (i = 0; i < NSLOT; i++)
        printf("%d %d ", (short)ids[i], cnts[i]);
    printf("\ncur=%d\n", cur);
}

int main(int argc, char **argv)
{
    int scen = argc > 1 ? atoi(argv[1]) : 0;
    unsigned char *pm = &inven_main[0][0];
    unsigned char *ps = &inven_stuff[0][0];
    unsigned char *pc = &inven_card[0][0];
    unsigned char *pk = &inven_unk_11ebc4[0][0];
    unsigned char *arr = pm;
    int kind = 0;
    int gather_n = 0;
    int maxn = 0x70;

    memset(inven_main, 0, sizeof(inven_main));
    memset(inven_stuff, 0, sizeof(inven_stuff));
    memset(inven_card, 0, sizeof(inven_card));
    memset(inven_unk_11ebc4, 0, sizeof(inven_unk_11ebc4));
    inven_main_cur_size = 0;
    inven_stuff_cur_size = 0;
    inven_card_cur_size = 0;
    inven_unk_11ebc3_cur = 0;

#define SET(a, slot, id, cnt)                       \
    do {                                            \
        (a)[(slot) * INVEN_RECORD_STRIDE] =         \
            (unsigned char)((id) & 0xFF);           \
        (a)[(slot) * INVEN_RECORD_STRIDE + 1] =     \
            (unsigned char)(((id) >> 8) & 0xFF);    \
        (a)[(slot) * INVEN_RECORD_STRIDE + 2] =     \
            (unsigned char)((cnt) & 0xFF);          \
        (a)[(slot) * INVEN_RECORD_STRIDE + 3] =     \
            (unsigned char)(((cnt) >> 8) & 0xFF);   \
    } while (0)

    switch (scen) {
    case 0:
        SET(pm, 0, 5, 1);
        SET(pm, 1, 0xfffe, 2);
        SET(pm, 2, 5, 3);
        SET(pm, 3, 0, 4);
        SET(pm, 4, 3, 5);
        inven_main_cur_size = 5;
        break;
    case 1:
        arr = &inven_stuff[0][0];
        kind = 1;
        maxn = 0x20;
        SET(ps, 0, 9, 1);
        SET(ps, 1, 1, 2);
        SET(ps, 2, 9, 3);
        inven_stuff_cur_size = 3;
        break;
    case 2:
        arr = &inven_card[0][0];
        kind = 2;
        maxn = 0x60;
        SET(pc, 0, 7, 1);
        SET(pc, 1, 0xffff, 2);
        inven_card_cur_size = 2;
        break;
    case 3:
        arr = &inven_unk_11ebc4[0][0];
        kind = 3;
        maxn = 0x40;
        gather_n = 3;
        SET(pk, 0, 0x2c2, 1);
        SET(pk, 1, 4, 2);
        SET(pk, 2, 0x2c2, 3);
        inven_unk_11ebc3_cur = 3;
        break;
    case 4:
        kind = 7;
        SET(pm, 0, 9, 1);
        SET(pm, 1, 1, 2);
        SET(pm, 2, 5, 3);
        inven_main_cur_size = 3;
        break;
    case 5:
        SET(pm, 0, 9, 1);
        inven_main_cur_size = 0x80;
        break;
    case 6:
        SET(pm, 0, 2, 1);
        SET(pm, 1, 3, 2);
        SET(pm, 2, 2, 3);
        SET(pm, 3, 1, 4);
        inven_main_cur_size = 4;
        break;
    case 7:
        SET(pm, 2, 7, 9);
        inven_main_cur_size = 4;
        break;
    case 8:
        SET(pm, 0, 9, 1);
        SET(pm, 1, 8, 2);
        SET(pm, 2, 7, 3);
        SET(pm, 3, 6, 4);
        SET(pm, 4, 5, 5);
        inven_main_cur_size = 3;
        gather_n = 5;
        break;
    case 9:
        SET(pm, 0, 4, 2);
        inven_main_cur_size = 1;
        break;
    case 10:
        SET(pm, 0, 0x2c2, 1);
        SET(pm, 1, 0x2c2, 2);
        SET(pm, 2, 0x2c2, 3);
        SET(pm, 3, 0x2c2, 4);
        SET(pm, 4, 0x2c2, 5);
        inven_main_cur_size = 5;
        break;
    default:
        break;
    }

    inven_sort_item_inven(arr, gather_n, maxn, kind);

    switch (kind) {
    case 1:
        dump(arr, inven_stuff_cur_size);
        break;
    case 2:
        dump(arr, inven_card_cur_size);
        break;
    case 3:
        dump(arr, inven_unk_11ebc3_cur);
        break;
    default:
        dump(arr, inven_main_cur_size);
        break;
    }
    return 0;
}
