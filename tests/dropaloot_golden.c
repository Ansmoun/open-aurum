/* Golden de checkAutoLootItem 0x4f070 + setAutoLootState 0x4edcc (u300).
 * Compila con el set de droptick_test.py (inventory.c + drop.c +
 * question.c + item.c + unitstatus.c + rng.c); getItemTotalCount
 * 0x65018 REAL via inven_get_item_total_count y globals REALES del
 * port (inven_main 0x123b4a, inven_main_cur_size 0x123b49,
 * drop_auto_loot 0x1101e1). Uso: dropaloot_golden <escenario>.
 * Dump: <drop_auto_loot> (m_bAutoLoot tras la llamada).
 * Escenarios:
 *   0: size 0 (inventario vacio)              -> 0
 *   1: 1x record id 0x312 count 1, size 1     -> 1
 *   2: id 0x312 count 0, size 1               -> 0 (qty 0)
 *   3: id 0x312 count 5 en slot 3, size 8     -> 1
 *   4: 2x id 0x312 counts 3+2, size 5         -> 1 (suma 5)
 *   5: id 0x312 count 0x100, size 1           -> 1 (u16, no u8)
 *   6: size byte 0x80 ((s8) negativo)         -> 0 (ldrsb)
 *   7: id vecino 0x311 count 9, size 1        -> 0
 *   8: id 0x312 fuera de cur (size 2, slot 5) -> 0
 *   9: pre-set m_bAutoLoot=7 y count 0        -> 0 (setter siempre escribe)
 *  10: 2x id 0x312 counts 1+0x2ff (=0x300 u16)-> 1
 *  11: inven_set_auto_loot_state(0xff) directo -> 0xff (strb byte)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"
#include "drop.h"

static void gl_set_auto_loot(int v)
{
    drop_auto_loot = (unsigned char)v;
}

int main(int argc, char **argv)
{
    int scen = argc > 1 ? atoi(argv[1]) : 0;
    inven_hook_auto_loot_state = gl_set_auto_loot;   /* wiring 0x4edcc */
    memset(inven_main, 0, sizeof(inven_main));
    inven_main_cur_size = 0;
    drop_auto_loot = 0;
    switch (scen) {
    case 0:
        break;
    case 1:
        inven_main_cur_size = 1;
        inven_main[0][0] = 0x12; inven_main[0][1] = 0x03;
        inven_main[0][2] = 1;
        break;
    case 2:
        inven_main_cur_size = 1;
        inven_main[0][0] = 0x12; inven_main[0][1] = 0x03;
        break;
    case 3:
        inven_main_cur_size = 8;
        inven_main[3][0] = 0x12; inven_main[3][1] = 0x03;
        inven_main[3][2] = 5;
        break;
    case 4:
        inven_main_cur_size = 5;
        inven_main[1][0] = 0x12; inven_main[1][1] = 0x03;
        inven_main[1][2] = 3;
        inven_main[4][0] = 0x12; inven_main[4][1] = 0x03;
        inven_main[4][2] = 2;
        break;
    case 5:
        inven_main_cur_size = 1;
        inven_main[0][0] = 0x12; inven_main[0][1] = 0x03;
        inven_main[0][2] = 0x00; inven_main[0][3] = 0x01;
        break;
    case 6:
        inven_main_cur_size = 0x80;
        inven_main[0][0] = 0x12; inven_main[0][1] = 0x03;
        inven_main[0][2] = 4;
        break;
    case 7:
        inven_main_cur_size = 1;
        inven_main[0][0] = 0x11; inven_main[0][1] = 0x03;
        inven_main[0][2] = 9;
        break;
    case 8:
        inven_main_cur_size = 2;
        inven_main[5][0] = 0x12; inven_main[5][1] = 0x03;
        inven_main[5][2] = 2;
        break;
    case 9:
        drop_auto_loot = 7;
        inven_main_cur_size = 1;
        inven_main[0][0] = 0x12; inven_main[0][1] = 0x03;
        break;
    case 10:
        inven_main_cur_size = 3;
        inven_main[0][0] = 0x12; inven_main[0][1] = 0x03;
        inven_main[0][2] = 1;
        inven_main[2][0] = 0x12; inven_main[2][1] = 0x03;
        inven_main[2][2] = 0xff; inven_main[2][3] = 0x02;
        break;
    case 11:
        inven_set_auto_loot_state(0xff);
        printf("%d\n", (int)drop_auto_loot);
        return 0;
    }
    inven_check_auto_loot_item();
    printf("%d\n", (int)drop_auto_loot);
    return 0;
}
