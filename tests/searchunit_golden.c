/* Golden de searchUnit @0x491e4 + searchUnitByPos @0x49220 +
 * setGameReadyStatus @0x479e0 (contract_unidades §2, u536).
 *
 * CLI: searchunit <seed>
 * Llena el pool (40 records de 0x1e0) con tipos y posiciones LCG
 * deterministas (algunos tipo <= 0xe = vacios), busca por tipo y por
 * posicion para todas las claves presentes + ausentes, y escribe el
 * byte de estado. Dump: FIND/FINDPOS/READY. Espejo independiente:
 * tests/searchunit_test.py.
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

static unsigned char su_units[0x28 * 0x1e0];
static unsigned char su_ready;

int main(int argc, char **argv)
{
    unsigned int seed = 1;
    int i;
    UnitPoolEnv penv;

    if (argc > 1)
        seed = (unsigned int)strtoul(argv[1], 0, 0);
    lcg = seed;

    memset(su_units, 0, sizeof su_units);
    for (i = 0; i < 0x28; i++) {
        unsigned char *u = su_units + i * 0x1e0;

        u[0] = (unsigned char)i;
        *(short *)(u + 2) = (short)(rnd() % 0x40);
        *(short *)(u + 0x92) = (short)(rnd() % 0x280);
        *(short *)(u + 0x94) = (short)(rnd() % 0x280);
    }

    memset(&penv, 0, sizeof penv);
    penv.units = su_units;
    penv.gplay_ready_status = &su_ready;

    printf("FIND");
    for (i = 0; i < 0x40; i++) {
        unsigned char *r = unitpool_search_unit(&penv, i);

        printf(" %d", r ? (int)(r - su_units) / 0x1e0 : -1);
    }
    printf("\nFINDPOS");
    for (i = 0; i < 0x18; i++) {
        unsigned char *r = unitpool_search_unit_by_pos(&penv,
                                                       i - 4, i / 2);

        printf(" %d", r ? (int)(r - su_units) / 0x1e0 : -1);
    }
    printf("\n");
    unitpool_set_game_ready_status(&penv, 0x7f);
    unitpool_set_game_ready_status(&penv, 0x180);
    printf("READY %d\n", su_ready);
    return 0;
}
