/* Golden u-BM5.86: halo y unidad alpha (contract_combate §13.2/§13.3).
 * Port 1:1 de drawUnitHalo @0x46eb8 y drawAlphaUnit @0x5ca54 (combat.c,
 * combat_draw_unit_halo / combat_draw_alpha_unit). Driver stdin:
 *   gc <v> | img <i> <handle> | sx <v> | sy <v>
 *   ub <idx> <off> <v> | uw <idx> <off> <v>
 *   call halo <idx> <x> <y> | call alpha <idx> | dump
 * Hooks: SA <alpha> (GRP_SetAlpha @0x69230), DIEX <img> <x> <y> <a3> <a4>
 * <a5> (GRP_DrawImageEX @0x69736), DU <u0> <c9> <x> <y> <mode> (drawUnit
 * @0x5c83c; emite el byte u[0xc9] para verificar el orden: 3 dentro de la
 * llamada, 0 al volver). Regla del driver: strtol(tok(), 0, 0) en locales
 * con nombre. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "combat.h"

static int game_counter_buf;
static void *imgs_buf[16];
static short scroll_x_buf;
static short scroll_y_buf;
static uint8_t units_buf[2 * 0x1e0];

static unsigned char *unit_at(int idx)
{
    return units_buf + (size_t)idx * 0x1e0;
}

static void h_sa(void *ud, int a)
{
    (void)ud;
    printf("SA %d\n", a);
}

static void h_diex(void *ud, const void *img, int x, int y, int a3,
                   int a4, int a5)
{
    (void)ud;
    printf("DIEX %d %d %d %d %d %d\n", (int)(intptr_t)img, x, y, a3,
           a4, a5);
}

static void h_du(void *ud, unsigned char *u, int x, int y, int mode)
{
    (void)ud;
    printf("DU %d %d %d %d %d\n", u[0], u[0xc9], x, y, mode);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static int num(void)
{
    return (int)strtol(tok(), 0, 0);
}

const unsigned char *openimgs_get(int i, int *w, int *h)
{
    (void)i;
    *w = 0;
    *h = 0;
    return 0;
}

void openimgs_load(const char *assets_root)
{
    (void)assets_root;
}

void audio_play_bgm(void *a, int id)
{
    (void)a;
    (void)id;
}

void audio_play_sfx(void *a, int id)
{
    (void)a;
    (void)id;
}

int main(void)
{
    CombatUnitDrawEnv env;
    char line[512];

    memset(units_buf, 0, sizeof(units_buf));
    memset(&env, 0, sizeof(env));
    env.game_counter = &game_counter_buf;
    env.combat_imgs = (const void *const *)imgs_buf;
    env.scroll_x = &scroll_x_buf;
    env.scroll_y = &scroll_y_buf;
    env.set_alpha = h_sa;
    env.draw_image_ex = h_diex;
    env.draw_unit = h_du;
    while (fgets(line, sizeof(line), stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (strcmp(c, "gc") == 0) {
            game_counter_buf = num();
        } else if (strcmp(c, "img") == 0) {
            int i = num();

            imgs_buf[i] = (void *)(intptr_t)num();
        } else if (strcmp(c, "sx") == 0) {
            scroll_x_buf = (short)num();
        } else if (strcmp(c, "sy") == 0) {
            scroll_y_buf = (short)num();
        } else if (strcmp(c, "ub") == 0) {
            int idx = num();
            int off = num();

            unit_at(idx)[off] = (uint8_t)num();
        } else if (strcmp(c, "uw") == 0) {
            int idx = num();
            int off = num();

            *(uint16_t *)(unit_at(idx) + off) = (uint16_t)num();
        } else if (strcmp(c, "call") == 0) {
            char *w = tok();

            if (strcmp(w, "halo") == 0) {
                int idx = num();
                int x = num();

                combat_draw_unit_halo(&env, unit_at(idx), x, num());
            } else if (strcmp(w, "alpha") == 0) {
                combat_draw_alpha_unit(&env, unit_at(num()));
            }
        } else if (strcmp(c, "dump") == 0) {
            int i;

            printf("G %d %d %d\n", game_counter_buf, scroll_x_buf,
                   scroll_y_buf);
            printf("U");
            for (i = 0; i < 2; i++) {
                int cc = *(int *)(unit_at(i) + 0xcc);

                printf(" %d/%d", unit_at(i)[0xc9], cc);
            }
            printf("\n");
        }
    }
    return 0;
}
