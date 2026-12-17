/* Golden de resetMapBoard @0x2366c + clearUnitPosition @0x23624
 * (contract_unidades §2 / contract_combate §12.2, u537).
 *
 * CLI: resetmap <caso>
 * Casos: clear3x2, clear0, clearneg, reset5x7.
 * Board sintetico de 0x5160 bytes; dump de la zona de ocupacion
 * (0x472c..) y de los bytes de coord (0x5155..0x515b). Espejo
 * independiente: tests/resetmapboard_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "move.h"

static unsigned char board[0x5160];

static void dump_occ(int n)
{
    int i;
    for (i = 0; i < n; i++)
        printf("OCC %d=%d\n", i, board[0x472c + i]);
}

static void dump_coord(void)
{
    int i;
    for (i = 0x5155; i <= 0x515b; i++)
        printf("B %d=%d\n", i, board[i]);
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "clear3x2";

    memset(board, 0x11, sizeof board);
    memset(board + 0x472c, 0x77, 0x33 * 8 + 8);

    if (!strcmp(cs, "clear3x2")) {
        board[0x5155] = 3;
        board[0x5156] = 2;
        move_clear_unit_position(board);
        dump_occ(0x33 * 3 + 2);
        dump_coord();
    } else if (!strcmp(cs, "clear0")) {
        board[0x5155] = 0;
        board[0x5156] = 4;
        move_clear_unit_position(board);
        dump_occ(4);
    } else if (!strcmp(cs, "clearneg")) {
        board[0x5155] = 0xff;
        board[0x5156] = 3;
        move_clear_unit_position(board);
        dump_occ(0x33 + 3);
    } else if (!strcmp(cs, "reset5x7")) {
        board[0x5155] = 2;
        board[0x5156] = 1;
        move_reset_map_board(board, 5, 7);
        dump_occ(0x33 * 5 + 7);
        dump_coord();
    } else {
        return 2;
    }
    return 0;
}
