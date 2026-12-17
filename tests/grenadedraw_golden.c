/* Golden de drawGrenade @0x4b5a8 (u546). Driver stdin-driven; espejo en
 * tests/grenadedraw_test.py.
 *
 * Comandos:
 *   cam <x> <y>                fieldMap +0x519e/+0x51a0 (s16)
 *   cnt <u32>                  g_nGameCounter
 *   grec <i> <act> <tipo> <x> <y>   record i (0..1): +0 act u8, +1 tipo
 *                              u8, +6 x s16, +8 y s16
 *   end                        procesa
 *
 * Salida: "IMG <img> <x> <y> 4 1" por record dibujado + "END".
 */
#include <stdio.h>
#include <string.h>

#include "combat.h"

static unsigned char grenade_slot[0x48];
static unsigned char field_map[0x5200];
static unsigned int game_counter;
static void *effect_image[64];

static void h_img(void *img, int x, int y, int a4, int a5)
{
    printf("IMG %ld %d %d %d %d\n", (long)(img - (void *)0), x, y, a4, a5);
}

int main(void)
{
    static GrenadeDrawEnv env;
    char line[256];
    int x, y;

    memset(grenade_slot, 0, sizeof grenade_slot);
    memset(field_map, 0, sizeof field_map);
    for (int i = 0; i < 64; i++)
        effect_image[i] = (void *)(long)(0x3000 + i * 0x10);
    env.grenade_slot = grenade_slot;
    env.field_map = field_map;
    env.game_counter = &game_counter;
    env.effect_image = effect_image;
    env.grp_draw_image = h_img;

    while (fgets(line, sizeof line, stdin)) {
        if (sscanf(line, "cam %d %d", &x, &y) == 2) {
            *(short *)(field_map + 0x519e) = (short)x;
            *(short *)(field_map + 0x51a0) = (short)y;
        } else if (strncmp(line, "cnt", 3) == 0) {
            unsigned int c;

            if (sscanf(line, "cnt %u", &c) == 1)
                game_counter = c;
        } else if (strncmp(line, "grec", 4) == 0) {
            int i, act, tipo, rx, ry;

            if (sscanf(line, "grec %d %d %d %d %d", &i, &act, &tipo, &rx,
                       &ry) == 5 && i >= 0 && i < 2) {
                unsigned char *rec = grenade_slot + i * 0x24;

                rec[0] = (unsigned char)act;
                rec[1] = (unsigned char)tipo;
                *(short *)(rec + 6) = (short)rx;
                *(short *)(rec + 8) = (short)ry;
            }
        } else if (line[0] == 'e') {
            combat_draw_grenade(&env);
            printf("END\n");
            memset(grenade_slot, 0, sizeof grenade_slot);
        }
    }
    return 0;
}
