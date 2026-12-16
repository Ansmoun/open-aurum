/* Golden de freeGamePlayingImgs @0x606b8 (u286). Espejo trivial desde
 * el asm: 5 bl en orden fijo a los load*. Compila
 * tests/gpi_golden.c + port/src/zone.c.
 */
#include <stdio.h>
#include <string.h>

#include "zone.h"

static ZoneLoadImgsEnv env;

static void l1(void) {}
static void l2(void) {}
static void l3(void) {}
static void l4(void) {}
static void l5(void) {}

int main(void)
{
    int i;

    memset(&env, 0, sizeof env);
    env.load_playing_imgs = l1;
    env.load_combat_effect_imgs = l2;
    env.load_emoticon_imgs = l3;
    env.load_item_icon_imgs = l4;
    env.load_skill_icon_imgs = l5;
    zone_free_game_playing_imgs(&env);
    for (i = 0; i < env.log_n; i++)
        printf(i ? ",%d" : "%d", env.log[i]);
    printf("\n");
    return 0;
}
