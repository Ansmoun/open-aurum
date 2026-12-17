/* Golden de setAllUnitPosition @0x474a0 + loadFieldEnemy @0x47ab8
 * (contract_unidades §3, u531).
 *
 * CLI: setallunit <seed> <n_enemies> <n_npcs> <hero_neg>
 * Monta un board 10x10 (0xff + walkable 0 en [x*0x33+y+0xd]), tablas
 * LCG deterministas, grupos 1/2 con posiciones variadas (incluidos
 * halfwords negativos) y llama unitpool_load_field_enemy + (despues de
 * ensuciar la region) unitpool_set_all_unit_position con hooks
 * check_gate_pos (G) y put_event (E). setUnitMapObjPosition/dropUnit
 * corren REALES: mutan board y units; el dump captura el efecto.
 * Dump: FLD/COUNTS/INDEX/UNITS/BOARD.
 * Espejo independiente: tests/setallunitposition_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unitpool.h"

static unsigned int lcg;

static unsigned int rnd(void)
{
    lcg = lcg * 1103515245u + 12345u;
    return lcg >> 16;
}

static unsigned char saup_units[0x28 * 0x1e0];
static unsigned char saup_counts[4];
static unsigned int saup_index[3 * 0x28];
static unsigned char saup_board[0x6000];

static void noop_u_i(unsigned char *u, int v)
{
    (void)u;
    (void)v;
}

static void hk_gate(unsigned char *hero)
{
    printf("G %d\n", hero[0]);
}

static void hk_put(void *board, int p1, int p2, int x, int y)
{
    (void)board;
    printf("E %d %d %d %d\n", p1, p2, x, y);
}

int main(int argc, char **argv)
{
    unsigned int seed = 1;
    int n_enemies = 0;
    int n_npcs = 0;
    int hero_neg = 0;
    int i;
    UnitPoolEnv penv;
    SetAllUnitPositionEnv aenv;

    if (argc > 1)
        seed = (unsigned int)strtoul(argv[1], 0, 0);
    if (argc > 2)
        n_enemies = atoi(argv[2]);
    if (argc > 3)
        n_npcs = atoi(argv[3]);
    if (argc > 4)
        hero_neg = atoi(argv[4]);
    lcg = seed;

    memset(saup_board, 0xff, sizeof saup_board);
    saup_board[0x5155] = 10;
    saup_board[0x5156] = 10;
    for (i = 0; i < 10; i++) {
        int j;

        for (j = 0; j < 10; j++)
            saup_board[i * 0x33 + j + 0xd] = 0;
    }
    for (i = 0; i < 0x28; i++)
        saup_units[i * 0x1e0] = (unsigned char)i;
    memset(saup_index, 0, sizeof saup_index);
    saup_counts[0] = 1;
    saup_index[0] = 0;
    *(short *)(saup_units + 0x92) = hero_neg ? -12 : 99;
    *(short *)(saup_units + 0x94) = hero_neg ? -12 : 99;
    for (i = 0; i < n_enemies && i < 0x27; i++) {
        unsigned char *u = saup_units + (unsigned)(1 + i) * 0x1e0;

        saup_counts[1] = (unsigned char)(i + 1);
        saup_index[0x28 + i] = 1u + (unsigned)i;
        *(short *)(u + 0x92) = (short)(rnd() % 0x280);
        *(short *)(u + 0x94) = (short)(rnd() % 0x280);
    }
    for (i = 0; i < n_npcs && i < 0x27; i++) {
        unsigned char *u = saup_units + (unsigned)(0x27 - i) * 0x1e0;

        saup_counts[2] = (unsigned char)(i + 1);
        saup_index[0x50 + i] = 0x27u - (unsigned)i;
        *(short *)(u + 0x92) = (short)(rnd() % 0x280);
        *(short *)(u + 0x94) = (short)(rnd() % 0x280);
        if (i == 0)
            *(short *)(u + 0x92) = -24;
    }

    memset(&penv, 0, sizeof penv);
    penv.unit_counts = saup_counts;
    penv.unit_index = (unsigned char *)saup_index;
    penv.units = saup_units;
    penv.field_map = saup_board;
    penv.set_my_stat = noop_u_i;

    for (i = 0; i < 0x12c; i += 2) {
        saup_board[0x523e + i] = 0xa5;
        saup_board[0x523f + i] = 0x5a;
    }
    unitpool_load_field_enemy(saup_board);
    printf("FLD");
    for (i = 0; i < 0x12c; i += 0xa)
        printf(" %02x%02x", saup_board[0x523e + i],
               saup_board[0x523f + i]);
    printf("\n");

    memset(&aenv, 0, sizeof aenv);
    aenv.pool = &penv;
    aenv.board = saup_board;
    aenv.check_gate_pos = hk_gate;
    aenv.put_event = hk_put;
    unitpool_set_all_unit_position(&aenv);

    printf("COUNTS %d %d %d\n", saup_counts[0], saup_counts[1],
           saup_counts[2]);
    printf("INDEX");
    for (i = 0; i < (int)(3 * 0x28); i++)
        printf(" %u", saup_index[i]);
    printf("\nUNITS");
    for (i = 0; i < (int)sizeof saup_units; i++)
        printf("%02x", saup_units[i]);
    printf("\nBOARD");
    for (i = 0; i < (int)sizeof saup_board; i++)
        printf("%02x", saup_board[i]);
    printf("\n");
    return 0;
}
