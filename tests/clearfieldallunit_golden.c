/* Golden de clearFieldAllUnit @0x47a54 (contract_unidades §3, u532).
 *
 * CLI: clearfield <seed> <mode>
 * Monta los 3 grupos con counts e indices LCG deterministas, spawnUnit
 * pre-cargado, y llama unitpool_clear_field_all_unit con hook
 * return_unit_to_pool (R <entrada del indice>). Dump: R/COUNTS/INDEX/
 * SPAWN. Espejo independiente: tests/clearfieldallunit_test.py.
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

static unsigned char cfau_units[0x28 * 0x1e0];
static unsigned char cfau_counts[4];
static unsigned int cfau_index[3 * 0x28];
static unsigned char *cfau_spawn = (unsigned char *)0x1234;

static void hk_return(unsigned char *rec)
{
    printf("R %u\n", (unsigned)(rec - cfau_units) / 0x1e0);
}

int main(int argc, char **argv)
{
    unsigned int seed = 1;
    int mode = 0;
    int i;
    UnitPoolEnv penv;

    if (argc > 1)
        seed = (unsigned int)strtoul(argv[1], 0, 0);
    if (argc > 2)
        mode = atoi(argv[2]);
    lcg = seed;

    memset(cfau_units, 0, sizeof cfau_units);
    memset(cfau_index, 0, sizeof cfau_index);
    for (i = 0; i < 0x28; i++)
        cfau_units[i * 0x1e0] = (unsigned char)i;
    for (i = 0; i < 3; i++) {
        int j;

        cfau_counts[i] = (unsigned char)(rnd() % 6);
        for (j = 0; j < cfau_counts[i]; j++)
            cfau_index[i * 0x28 + j] = rnd() % 0x28;
    }

    memset(&penv, 0, sizeof penv);
    penv.unit_counts = cfau_counts;
    penv.unit_index = (unsigned char *)cfau_index;
    penv.units = cfau_units;
    penv.spawn_unit_out = &cfau_spawn;
    unitpool_clear_field_all_unit(mode, &penv, hk_return);

    printf("COUNTS %d %d %d\n", cfau_counts[0], cfau_counts[1],
           cfau_counts[2]);
    printf("INDEX");
    for (i = 0; i < (int)(3 * 0x28); i++)
        printf(" %u", cfau_index[i]);
    printf("\nSPAWN %u\n", (unsigned)(size_t)cfau_spawn);
    return 0;
}
