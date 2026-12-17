/* Golden del clúster contract_combate §12 (u540):
 * checkAndRemoveWarUnitToTarget @0x47088, destroyMonster @0x49338,
 * closeUnitBetweenO @0x47b22 / closeUnitBetweenUP @0x47cd0.
 *
 * CLI: cluster12 <caso>  Casos: war3, war0, warneg, dm4, dm0, close.
 * Hooks que logean R <idx> / S <idx> <st>; close imprime O/UP por
 * llamada. Espejo independiente: tests/cluster12_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "unitpool.h"
#include "combat.h"

static unsigned char c12_counts[4];
static unsigned int c12_index[3 * 0x28];
static unsigned char c12_units[0x28 * 0x1e0];
static UnitPoolEnv c12_pool;

static void hk_return(unsigned char *rec)
{
    printf("R %u\n", (unsigned)(rec - c12_units) / 0x1e0);
}

static void hk_status(unsigned char *u, int st)
{
    printf("S %u %d\n", (unsigned)(u - c12_units) / 0x1e0, st);
}

static void setup_pool(void)
{
    memset(c12_counts, 0, sizeof c12_counts);
    memset(c12_index, 0, sizeof c12_index);
    memset(c12_units, 0, sizeof c12_units);
    memset(&c12_pool, 0, sizeof c12_pool);
    c12_pool.unit_counts = c12_counts;
    c12_pool.unit_index = (unsigned char *)c12_index;
    c12_pool.units = c12_units;
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "war3";
    int i;

    setup_pool();
    if (!strcmp(cs, "war3")) {
        c12_counts[1] = 3;
        c12_index[0x28] = 5;
        c12_index[0x29] = 7;
        c12_index[0x2a] = 9;
        unitpool_check_and_remove_war_unit_to_target(&c12_pool, hk_return);
        printf("CNT %d\n", c12_counts[1]);
    } else if (!strcmp(cs, "war0")) {
        unitpool_check_and_remove_war_unit_to_target(&c12_pool, hk_return);
        printf("CNT %d\n", c12_counts[1]);
    } else if (!strcmp(cs, "warneg")) {
        c12_counts[1] = 0xff;
        unitpool_check_and_remove_war_unit_to_target(&c12_pool, hk_return);
        printf("CNT %d\n", c12_counts[1]);
    } else if (!strcmp(cs, "dm4")) {
        c12_counts[1] = 4;
        for (i = 0; i < 4; i++)
            c12_index[0x28 + i] = (unsigned)(i + 1);
        unitpool_destroy_monster(&c12_pool, hk_status);
    } else if (!strcmp(cs, "dm0")) {
        unitpool_destroy_monster(&c12_pool, hk_status);
    } else if (!strcmp(cs, "close")) {
        static const int args[5][3] = {
            {100, 50, 10}, {110, 50, 10}, {100, 50, 0},
            {80, 60, 25}, {300, 300, 1}
        };
        unsigned char u[0x100];

        memset(u, 0, sizeof u);
        *(short *)(u + 0x92) = 100;
        *(short *)(u + 0x94) = 50;
        for (i = 0; i < 5; i++) {
            printf("O %u\n",
                   combat_close_unit_between_o(u, args[i][0], args[i][1],
                                               args[i][2]));
            printf("UP %u\n",
                   combat_close_unit_between_up(u, args[i][0], args[i][1],
                                                args[i][2]));
        }
    } else {
        return 2;
    }
    return 0;
}
