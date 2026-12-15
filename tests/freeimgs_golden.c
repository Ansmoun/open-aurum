/* Golden de la familia free*Imgs (u287): freePlayingImgs 0x60454 (74),
 * freeCombatEffectImgs 0x604d0 (17), freeItemIconImgs 0x605c0 (7),
 * freeSkillIconImgs 0x60638 (3), freeTmpImgs 0x6066c (5). Espejo
 * trivial desde el asm. Compila tests/freeimgs_golden.c + zone.c +
 * unitstatus.c + rng.c.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

#define NMAX 74

static unsigned int slots[NMAX];
static unsigned int counter;
static ZoneFreeImgsEnv env;

static void dtor(unsigned int tex) { (void)tex; }

static void dump(const char *tag, int n)
{
    int i;

    printf("%s|", tag);
    for (i = 0; i < env.log_n; i++)
        printf(i ? ",%u" : "%u", env.log[i]);
    printf("|%u|", counter);
    for (i = 0; i < n; i++)
        printf(i ? ",%u" : "%u", slots[i]);
    printf("\n");
}

int main(int argc, char **argv)
{
    int i, n, pat;

    if (argc != 3)
        return 2;
    pat = (int)strtol(argv[1], 0, 0);
    n = (int)strtol(argv[2], 0, 0);
    if (n < 1 || n > NMAX)
        return 2;
    memset(&env, 0, sizeof env);
    env.destroy_texture = dtor;
    for (i = 0; i < n; i++) {
        int v = ((i * 7 + pat * 13) % 5 == 0) ? 0 : (i * 11 + pat);

        slots[i] = (unsigned int)v;
    }
    counter = 0x1234;
    switch (pat) {
    case 0: zone_free_playing_imgs(slots, &counter, &env); break;
    case 1: zone_free_combat_effect_imgs(slots, &counter, &env); break;
    case 2: zone_free_item_icon_imgs(slots, &counter, &env); break;
    case 3: zone_free_skill_icon_imgs(slots, &counter, &env); break;
    case 4: zone_free_tmp_imgs(slots, &counter, &env); break;
    default: return 2;
    }
    dump("x", n);
    return 0;
}
