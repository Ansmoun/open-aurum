/* Golden de freeCutSceneImage @0x471d8 (u308). Espejo independiente del
 * asm: 6 slots word de cutSceneImage 0x110008; slot != 0 ->
 * GL_DestroyTexture + slot = 0; luego *(0x79458) = 0 (tick 0x10670c). */
#include <stdio.h>
#include <string.h>

#include "zone.h"

static unsigned int destroy_log[16];
static int destroy_n;

static void destroy_tex(unsigned int tex)
{
    if (destroy_n < 16)
        destroy_log[destroy_n++] = tex;
}

int main(void)
{
    ZoneFreeImgsEnv env;
    unsigned int slots[6];
    unsigned int tick;
    int fails = 0;
    int i;

    memset(&env, 0, sizeof env);
    env.destroy_texture = destroy_tex;

    /* caso 1: slots mixtos (0, t1, 0, t2, t3, 0) — orden y ceros. */
    memset(slots, 0, sizeof slots);
    slots[1] = 0x11;
    slots[3] = 0x22;
    slots[4] = 0x33;
    tick = 0xdeadbeef;
    destroy_n = 0;
    zone_free_cutscene_imgs(slots, &tick, &env);
    if (destroy_n != 3 || destroy_log[0] != 0x11 || destroy_log[1] != 0x22 ||
        destroy_log[2] != 0x33) {
        printf("FALLO orden-mixto: n=%d\n", destroy_n);
        fails++;
    }
    for (i = 0; i < 6; i++)
        if (slots[i] != 0) {
            printf("FALLO slot%d no zero: %x\n", i, slots[i]);
            fails++;
        }
    if (tick != 0) {
        printf("FALLO tick: %x\n", tick);
        fails++;
    }

    /* caso 2: slots vacios — sin destroys, tick a 0 igualmente. */
    memset(slots, 0, sizeof slots);
    tick = 7;
    destroy_n = 0;
    zone_free_cutscene_imgs(slots, &tick, &env);
    if (destroy_n != 0 || tick != 0) {
        printf("FALLO vacio: n=%d tick=%x\n", destroy_n, tick);
        fails++;
    }

    /* caso 3: 6 slots llenos — se destruyen los 6 en orden. */
    for (i = 0; i < 6; i++)
        slots[i] = (unsigned)(0xa0 + i);
    tick = 1;
    destroy_n = 0;
    zone_free_cutscene_imgs(slots, &tick, &env);
    if (destroy_n != 6) {
        printf("FALLO llenos: n=%d\n", destroy_n);
        fails++;
    }
    for (i = 0; i < 6; i++)
        if (destroy_log[i] != (unsigned)(0xa0 + i)) {
            printf("FALLO llenos[%d]: %x\n", i, destroy_log[i]);
            fails++;
        }

    /* caso 4: hooks NULL (solo log + ceros). */
    memset(&env, 0, sizeof env);
    slots[0] = 0x99;
    tick = 5;
    zone_free_cutscene_imgs(slots, &tick, &env);
    if (env.log_n != 1 || env.log[0] != 0x99 || slots[0] != 0 || tick != 0) {
        printf("FALLO null-hooks: n=%d\n", env.log_n);
        fails++;
    }

    if (fails) {
        printf("FALLOS: %d\n", fails);
        return 1;
    }
    printf("OK 8 checks\n");
    return 0;
}
