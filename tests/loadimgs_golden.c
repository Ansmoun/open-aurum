/* Golden de la familia load*Imgs (u288). Espejo desde el asm
 * (contract_map §6.6 + capstone u288). Compila tests/loadimgs_golden.c
 * + zone.c + unitstatus.c + rng.c.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

#define NMAX 74

static unsigned int slots[NMAX];
static unsigned char dev;
static char name_buf[64];
static ZoneLoadImgEnv env;

static int ci(unsigned int *slot, const char *name)
{
    (void)name;
    *slot = 0x1000u + (unsigned int)env.log_n;
    return 1;
}

static void rjp(void) {}

static void dump(const char *tag, int n)
{
    int i;

    printf("%s|%d|", tag, env.log_n);
    for (i = 0; i < env.log_n; i++)
        printf(i ? ",%s" : "%s", env.names[i]);
    printf("|");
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
    env.create_image = ci;
    env.device_byte = &dev;
    env.name_buf = name_buf;
    if (pat == 5)
        env.reset_joy_pad = rjp;
    dev = (unsigned char)(pat == 5 ? 1 : (pat == 6 ? 2 : 0));
    for (i = 0; i < n; i++)
        slots[i] = ((i * 3 + pat) % 4 == 0) ? 0x77u : 0u;
    switch (pat) {
    case 0: case 5: case 6:
        zone_load_playing_imgs(slots, &env);
        break;
    case 1: zone_load_combat_effect_imgs(slots, &env); break;
    case 2: zone_load_emoticon_imgs(slots, &env); break;
    case 3: zone_load_item_icon_imgs(slots, &env); break;
    case 4: zone_load_skill_icon_imgs(slots, &env); break;
    default: return 2;
    }
    dump("x", n);
    return 0;
}
