/* Golden de sortAllItemInven 0x65b78 (u304). Compila con el set de
 * dropaloot_test.py; inven_sort_all_item_inven + inven_sort_item_inven
 * + inven_gather_overlap_item REALES del port. Uso:
 * sortall_golden <escenario>. Dump: 4 lineas "M:/S:/C:/K: ids... cur=N"
 * (main / stuff / card / stash). Todos los ids usados en main/stuff/
 * card son NO apilables (ITEM_DATA[id*9+5] = 1 verificado contra la DB
 * real para 0, 1, 5..9 y 0x312) -> gatherOverlapItem(arr, n) no colecta
 * nada (fase 1, predicado b5 == 0) y sale por r4 == 0 @0x659d0-2: el
 * gather es no-op demostrable y el espejo no lo modela. El stash
 * (kind 3) ademas NUNCA llama gather (beq @0x65a64); el escenario 2
 * usa ids apilables 0x2c2 en el stash para discriminar ese gate a
 * traves de la composicion (si el port llamara gather, el merge via
 * put_item escribiria en inven_main).
 * Escenarios:
 *  0: with_stash=1: main [0x312(1),9(2),5(3),0x312(4)] ->
 *     [5,9,0x312,0x312]; stuff [9(1),1(2),5(3)] -> [1,5,9];
 *     card [0x312(2),9(1)] -> [9,0x312]; stash [4(1),1(2)] -> [1,4]
 *  1: with_stash=0, mismos datos -> stash SIN TOCAR
 *  2: with_stash=1, stash [0x2c2(1),4(2),0x2c2(3)] (apilable) ->
 *     SIN gather (kind 3): stash [4,0x2c2,0x2c2] y main VACIO intacto
 *  3: with_stash=1, main cur=0x80 ((s8)=-128, ldrsb en caller y
 *     callee) -> main sin tocar, cur=0x80
 * Los curs no cambian en ningun escenario (el sort no escribe globals;
 * gather no-op).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gamedata.h"
#include "inventory.h"

#define NSLOT 8

static void dump(const char *tag, const unsigned char *arr, int cur)
{
    int i;

    printf("%s", tag);
    for (i = 0; i < NSLOT; i++) {
        int id = (short)((unsigned)arr[i * INVEN_RECORD_STRIDE] |
                         ((unsigned)arr[i * INVEN_RECORD_STRIDE + 1] << 8));
        int cnt = (unsigned short)(
            arr[i * INVEN_RECORD_STRIDE + 2] |
            (arr[i * INVEN_RECORD_STRIDE + 3] << 8));

        printf("%d %d ", id, cnt);
    }
    printf("cur=%d\n", cur);
}

int main(int argc, char **argv)
{
    int scen = argc > 1 ? atoi(argv[1]) : 0;
    int with_stash = 1;

#define SET(a, slot, id, cnt)                       \
    do {                                            \
        unsigned char *p_ = &a[0][0];               \
        p_[(slot) * INVEN_RECORD_STRIDE] =          \
            (unsigned char)((id) & 0xFF);           \
        p_[(slot) * INVEN_RECORD_STRIDE + 1] =      \
            (unsigned char)(((id) >> 8) & 0xFF);    \
        p_[(slot) * INVEN_RECORD_STRIDE + 2] =      \
            (unsigned char)((cnt) & 0xFF);          \
        p_[(slot) * INVEN_RECORD_STRIDE + 3] =      \
            (unsigned char)(((cnt) >> 8) & 0xFF);   \
    } while (0)

    memset(inven_main, 0, sizeof(inven_main));
    memset(inven_stuff, 0, sizeof(inven_stuff));
    memset(inven_card, 0, sizeof(inven_card));
    memset(inven_unk_11ebc4, 0, sizeof(inven_unk_11ebc4));
    inven_main_cur_size = 0;
    inven_stuff_cur_size = 0;
    inven_card_cur_size = 0;
    inven_unk_11ebc3_cur = 0;

    switch (scen) {
    case 0:
    case 1:
        SET(inven_main, 0, 0x312, 1);
        SET(inven_main, 1, 9, 2);
        SET(inven_main, 2, 5, 3);
        SET(inven_main, 3, 0x312, 4);
        inven_main_cur_size = 4;
        SET(inven_stuff, 0, 9, 1);
        SET(inven_stuff, 1, 1, 2);
        SET(inven_stuff, 2, 5, 3);
        inven_stuff_cur_size = 3;
        SET(inven_card, 0, 0x312, 2);
        SET(inven_card, 1, 9, 1);
        inven_card_cur_size = 2;
        SET(inven_unk_11ebc4, 0, 4, 1);
        SET(inven_unk_11ebc4, 1, 1, 2);
        inven_unk_11ebc3_cur = 2;
        break;
    case 2:
        SET(inven_unk_11ebc4, 0, 0x2c2, 1);
        SET(inven_unk_11ebc4, 1, 4, 2);
        SET(inven_unk_11ebc4, 2, 0x2c2, 3);
        inven_unk_11ebc3_cur = 3;
        break;
    case 3:
        SET(inven_main, 0, 9, 1);
        SET(inven_main, 1, 1, 2);
        inven_main_cur_size = 0x80;
        break;
    default:
        break;
    }

    if (scen == 1)
        with_stash = 0;
    inven_sort_all_item_inven(with_stash);

    dump("M:", &inven_main[0][0], inven_main_cur_size);
    dump("S:", &inven_stuff[0][0], inven_stuff_cur_size);
    dump("C:", &inven_card[0][0], inven_card_cur_size);
    dump("K:", &inven_unk_11ebc4[0][0], inven_unk_11ebc3_cur);
    return 0;
}
