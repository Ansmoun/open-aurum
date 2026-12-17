/* Golden de drawMissile @0x4b620 (u547). Driver stdin-driven; espejo en
 * tests/missiledraw_test.py.
 *
 * Comandos:
 *   cam <x> <y>                fieldMap +0x519e/+0x51a0 (s16)
 *   mrec <i> <id> <x> <y> <t>  record i (0..14): +0 id s16, +2 x s16,
 *                              +4 y s16, +0xa tile s16
 *   cel <t> <r6>               directPoint: s16 en base + t*0x1e0 + 0xa6
 *   end                        procesa
 *
 * Salida: "SETC 16711680" + "SUB <img> <x> <y> 16 16 <a6> <a7> <a8>
 * <a9>" por record dibujado + "END". game_playing_img[i] = 0x4000 +
 * i*0x20; img = indice 0xe8/4 = 0x3a -> 0x4740.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "combat.h"

static unsigned char missile_data[0x140];
static unsigned char direct_buf[0x200000];
static unsigned char *direct_base = direct_buf + 0x100000;
static unsigned char field_map[0x5200];
static void *game_playing_img[128];

static void h_set_color(int c)
{
    printf("SETC %d\n", c);
}

static void h_sub(int x, int y, int w, int h, void *img, int a6, int a7,
                  int a8, int a9)
{
    printf("SUB %ld %d %d %d %d %d %d %d %d\n", (long)(img - (void *)0),
           x, y, w, h, a6, a7, a8, a9);
}

int main(void)
{
    static MissileDrawEnv env;
    char line[256];
    int x, y;

    memset(missile_data, 0, sizeof missile_data);
    memset(direct_buf, 0, sizeof direct_buf);
    memset(field_map, 0, sizeof field_map);
    for (int i = 0; i < 128; i++)
        game_playing_img[i] = (void *)(long)(0x4000 + i * 0x20);
    env.missile_data = missile_data;
    env.direct_point = direct_base;
    env.field_map = field_map;
    env.game_playing_img = game_playing_img;
    env.grp_set_color = h_set_color;
    env.grp_draw_subimage = h_sub;

    while (fgets(line, sizeof line, stdin)) {
        if (sscanf(line, "cam %d %d", &x, &y) == 2) {
            *(short *)(field_map + 0x519e) = (short)x;
            *(short *)(field_map + 0x51a0) = (short)y;
        } else if (strncmp(line, "mrec", 4) == 0) {
            int i, id, rx, ry, t;

            if (sscanf(line, "mrec %d %d %d %d %d", &i, &id, &rx, &ry,
                       &t) == 5 && i >= 0 && i < 10) {
                unsigned char *rec = missile_data + i * 0x14;

                *(short *)(rec + 0) = (short)id;
                *(short *)(rec + 2) = (short)rx;
                *(short *)(rec + 4) = (short)ry;
                *(short *)(rec + 0xa) = (short)t;
            }
        } else if (strncmp(line, "cel", 3) == 0) {
            int t, r6;

            if (sscanf(line, "cel %d %d", &t, &r6) == 2)
                *(short *)(direct_base + ((t << 4) - t) * 0x20 + 0xa6) =
                    (short)r6;
        } else if (line[0] == 'e') {
            combat_draw_missile(&env);
            printf("END\n");
            memset(missile_data, 0, sizeof missile_data);
        }
    }
    return 0;
}
