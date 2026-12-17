/* Golden del bloque §1 experiencia + auto-loot (contract_unidades
 * §1, u534): initDropItem @0x4eddc, setAutoLootState @0x4edcc,
 * setRegistExperience @0x1d32c, getRegistExperience @0x1d33c,
 * checkExperienceNotRegist @0x1d34c.
 *
 * CLI: initdrop <seed>
 * Ensucia drop_array (0x4ec bytes LCG), drop_auto_loot y
 * m_bRegistExperience, llama drop_init_drop_item y los getters/setters.
 * Dump: DROP/LOOT/REG/CHK. Espejo independiente:
 * tests/initdropitem_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "drop.h"
#include "save.h"

static unsigned int lcg;

static unsigned int rnd(void)
{
    lcg = lcg * 1103515245u + 12345u;
    return lcg >> 16;
}

int main(int argc, char **argv)
{
    unsigned int seed = 1;
    int i;
    unsigned char *raw = (unsigned char *)drop_array;

    if (argc > 1)
        seed = (unsigned int)strtoul(argv[1], 0, 0);
    lcg = seed;

    for (i = 0; i < 0x4ec; i++)
        raw[i] = (unsigned char)(rnd() % 256);
    drop_set_auto_loot_state((int)(rnd() % 256));
    save_set_regist_experience((int)(rnd() % 256));

    drop_init_drop_item();
    printf("DROP");
    for (i = 0; i < 0x4ec; i++)
        printf("%02x", raw[i]);
    printf("\nLOOT %d\n", drop_auto_loot);
    printf("REG %d\n", save_get_regist_experience());
    printf("CHK %d\n", save_check_experience_not_regist());
    return 0;
}
