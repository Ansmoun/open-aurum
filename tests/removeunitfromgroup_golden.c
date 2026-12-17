/* Golden de removeUnitFromGroup @0x47d78 (contract_unidades §2, u533).
 *
 * CLI: rmunit <seed> <group> <slot> <do_return>
 * Monta los 3 grupos con counts/indices LCG deterministas y llama
 * unitpool_remove_unit_from_group con hook return_unit_to_pool
 * (R <entrada del indice>). Dump: R/COUNTS/INDEX. Espejo
 * independiente: tests/removeunitfromgroup_test.py.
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

static unsigned char rufg_units[0x28 * 0x1e0];
static unsigned char rufg_counts[4];
static unsigned int rufg_index[3 * 0x28];

static void hk_return(unsigned char *rec)
{
    printf("R %u\n", (unsigned)(rec - rufg_units) / 0x1e0);
}

int main(int argc, char **argv)
{
    unsigned int seed = 1;
    int group = 0;
    int slot = 0;
    int do_return = 1;
    int i;
    UnitPoolEnv penv;

    if (argc > 1)
        seed = (unsigned int)strtoul(argv[1], 0, 0);
    if (argc > 2)
        group = atoi(argv[2]);
    if (argc > 3)
        slot = atoi(argv[3]);
    if (argc > 4)
        do_return = atoi(argv[4]);
    lcg = seed;

    memset(rufg_units, 0, sizeof rufg_units);
    memset(rufg_index, 0, sizeof rufg_index);
    for (i = 0; i < 0x28; i++)
        rufg_units[i * 0x1e0] = (unsigned char)i;
    rufg_counts[0] = (unsigned char)(rnd() % 8);
    rufg_counts[1] = (unsigned char)(rnd() % 8);
    rufg_counts[2] = (unsigned char)(rnd() % 8);
    for (i = 0; i < 3 * 0x28; i++)
        rufg_index[i] = rnd() % 0x28;

    memset(&penv, 0, sizeof penv);
    penv.unit_counts = rufg_counts;
    penv.unit_index = (unsigned char *)rufg_index;
    penv.units = rufg_units;
    unitpool_remove_unit_from_group(&penv, group, slot, do_return,
                                    hk_return);

    printf("COUNTS %d %d %d\n", rufg_counts[0], rufg_counts[1],
           rufg_counts[2]);
    printf("INDEX");
    for (i = 0; i < (int)(3 * 0x28); i++)
        printf(" %u", rufg_index[i]);
    printf("\n");
    return 0;
}
