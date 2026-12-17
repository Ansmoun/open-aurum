/* Golden de hud_draw_touch_effect (drawTouchEffect @0x22e6c ELF).
 * Driver stdin-driven: el test python compara el log de hooks contra
 * un espejo independiente (semantica del asm trazado con capstone en
 * u-BM5.80).
 *
 * Comandos:
 *   gs <v>              game status *(0x106758) = v (int)
 *   cnt <v>             *(int*)(touch + 0x14) = v (contador de press)
 *   txy <x> <y>         *(int*)touch = x; *(int*)(touch + 4) = y
 *   img <i30> <i34> <i38>   imgs de *(GOT 0x792bc) @0x30/0x34/0x38
 *   call                hud_draw_touch_effect(&env)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hud.h"

static int game_status_val;
static unsigned char touch_buf[0x20];
static unsigned char draw_buf[0x40];

static void h_alpha(int a)
{
    printf("A %d\n", a);
}

static void h_dex(int img, int x, int y, int p3, int flip, int flag)
{
    printf("DX %u %d %d %d %d %d\n", (unsigned)img, x, y, p3, flip,
           flag);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

int main(void)
{
    HudTouchEnv env;
    char line[512];

    memset(touch_buf, 0, sizeof(touch_buf));
    memset(draw_buf, 0, sizeof(draw_buf));
    env.game_status = &game_status_val;
    env.touch = touch_buf;
    env.draw = draw_buf;
    env.grp_set_alpha = h_alpha;
    env.grp_draw_image_ex = h_dex;

    while (fgets(line, sizeof(line), stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (strcmp(c, "gs") == 0) {
            game_status_val = atoi(tok());
        } else if (strcmp(c, "cnt") == 0) {
            *(int *)(touch_buf + 0x14) = (int)strtol(tok(), 0, 0);
        } else if (strcmp(c, "txy") == 0) {
            *(int *)(touch_buf + 0) = (int)strtol(tok(), 0, 0);
            *(int *)(touch_buf + 4) = (int)strtol(tok(), 0, 0);
        } else if (strcmp(c, "img") == 0) {
            *(int *)(draw_buf + 0x30) = (int)strtol(tok(), 0, 0);
            *(int *)(draw_buf + 0x34) = (int)strtol(tok(), 0, 0);
            *(int *)(draw_buf + 0x38) = (int)strtol(tok(), 0, 0);
        } else if (strcmp(c, "call") == 0) {
            hud_draw_touch_effect(&env);
        }
    }
    return 0;
}
