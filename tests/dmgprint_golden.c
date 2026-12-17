/* Golden de drawDamagePrint @0x467c8 (u545). Driver stdin-driven; el
 * test python compara contra el espejo del ASM (tests/dmgprint_test.py).
 *
 * Comandos:
 *   cam <x> <y>              fieldMap +0x519e/+0x51a0 (u16)
 *   rec <i> <tipo> <x> <y> <sub> <val>   record i (0..19)
 *   end                      procesa
 *
 * Salida: tokens en orden (SETCOLOR/SETSCALE/SETALPHA/NUM/IMGEX/SUB/
 * SUBEX/IMG) + END + una linea R <i> <y_raw> por record (verifica la
 * mutacion strh rec[4] -= 6 del caso 0).
 */
#include <stdio.h>
#include <string.h>

#include "combat.h"

static unsigned char damage_print[0xf0];
static unsigned char field_map[0x5200];
static void *gpi_tab[8];
static void *cei_tab[16];

static void h_color(int c)
{
    printf("SETCOLOR %d\n", c);
}

static void h_scale(int n)
{
    printf("SETSCALE %d\n", n);
}

static void h_alpha(int a)
{
    printf("SETALPHA %d\n", a);
}

static void h_num(unsigned int v, int x, int y, int a4, int a5, int a6,
                  int a7, int a8)
{
    printf("NUM %u %d %d %d %d %d %d %d\n", v, x, y, a4, a5, a6, a7, a8);
}

static void h_sub_ex(int x, int y, int w, int h, void *img, int srcx,
                     int srcy, int p8, int p9, int p10)
{
    printf("SUBEX %d %d %d %d %ld %d %d %d %d %d\n", x, y, w, h,
           (long)(img - (void *)0), srcx, srcy, p8, p9, p10);
}

static void h_sub(int x, int y, int w, int h, void *img, int srcy, int a7,
                  int a8, int a9)
{
    printf("SUB %d %d %d %d %ld %d %d %d %d\n", x, y, w, h,
           (long)(img - (void *)0), srcy, a7, a8, a9);
}

static void h_img(void *img, int x, int y, int a4, int a5)
{
    printf("IMG %ld %d %d %d %d\n", (long)(img - (void *)0), x, y, a4, a5);
}

static void h_img_ex(void *img, int x, int y, int a4, int a5, int a6)
{
    printf("IMGEX %ld %d %d %d %d %d\n", (long)(img - (void *)0), x, y,
           a4, a5, a6);
}

int main(void)
{
    static DamagePrintEnv env;
    char line[256];
    int x, y;

    memset(damage_print, 0, sizeof damage_print);
    memset(field_map, 0, sizeof field_map);
    for (int i = 0; i < 8; i++)
        gpi_tab[i] = (void *)(long)(0x1000 + i * 0x10);
    for (int i = 0; i < 16; i++)
        cei_tab[i] = (void *)(long)(0x2000 + i * 0x10);
    env.damage_print = damage_print;
    env.field_map = field_map;
    env.game_playing_img = gpi_tab;
    env.combat_effect_img = cei_tab;
    env.grp_set_color = h_color;
    env.grp_set_scale = h_scale;
    env.grp_set_alpha = h_alpha;
    env.draw_image_number = h_num;
    env.grp_draw_sub_image_ex = h_sub_ex;
    env.grp_draw_subimage = h_sub;
    env.grp_draw_image = h_img;
    env.grp_draw_image_ex = h_img_ex;

    while (fgets(line, sizeof line, stdin)) {
        if (sscanf(line, "cam %d %d", &x, &y) == 2) {
            *(unsigned short *)(field_map + 0x519e) = (unsigned short)x;
            *(unsigned short *)(field_map + 0x51a0) = (unsigned short)y;
        } else if (strncmp(line, "rec", 3) == 0) {
            int i, tipo, sub;
            int rx, ry;
            unsigned int val;

            if (sscanf(line, "rec %d %d %d %d %d %u", &i, &tipo, &rx, &ry,
                       &sub, &val) == 6 && i >= 0 && i < 20) {
                unsigned char *rec = damage_print + i * 0xc;

                rec[0] = (unsigned char)tipo;
                *(short *)(rec + 2) = (short)rx;
                *(short *)(rec + 4) = (short)ry;
                rec[6] = (unsigned char)sub;
                *(unsigned int *)(rec + 8) = val;
            }
        } else if (line[0] == 'e') {
            combat_draw_damage_print(&env);
            printf("END\n");
            for (int i = 0; i < 20; i++)
                printf("R %d %d\n", i,
                       *(unsigned short *)(damage_print + i * 0xc + 4));
        }
    }
    return 0;
}
