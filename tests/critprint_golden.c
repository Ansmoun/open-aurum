/* Golden de drawCriticalPrint @0x48c50 (u544). Driver stdin-driven:
 * el test python compara contra un espejo independiente calculado desde
 * el ASM (tests/critprint_test.py).
 *
 * Comandos:
 *   cam <x> <y>            fieldMap +0x519e/+0x51a0 (u16)
 *   rec <i> <tipo> <x> <y> <sub> <val>   record i (0..9), x/y s16
 *   end                    procesa y cierra
 *
 * Salida por record dibujado (orden de ejecucion, tokens):
 *   SHAKE 7 5
 *   PART <x> <y> 1 0 0
 *   SCALE <n>
 *   ALPHA 150          (solo si scale > 6)
 *   ICON <img> <x> <y> 4 0 0
 *   SCALE 5
 *   ALPHA 150          (solo si scale > 6)
 *   NUM <val> <x> <y> 4 0 0 3 0
 */
#include <stdio.h>
#include <string.h>

#include "combat.h"

static unsigned char critical_print[0x78];
static unsigned char field_map[0x5200];
static void *combat_effect_img[4];
static int icon_draws;

static void h_shake(int a, int b)
{
    printf("SHAKE %d %d\n", a, b);
}

static void h_particle(int x, int y, int a3, int a4, int a5)
{
    printf("PART %d %d %d %d %d\n", x, y, a3, a4, a5);
}

static void h_scale(int n)
{
    printf("SCALE %d\n", n);
}

static void h_alpha(int a)
{
    printf("ALPHA %d\n", a);
}

static void h_draw_ex(void *img, int x, int y, int a4, int a5, int a6)
{
    printf("ICON %ld %d %d %d %d %d\n", (long)(img - (void *)0), x, y,
           a4, a5, a6);
    icon_draws++;
}

static void h_num(unsigned int v, int x, int y, int a4, int a5, int a6,
                  int a7, int a8)
{
    printf("NUM %u %d %d %d %d %d %d %d\n", v, x, y, a4, a5, a6, a7, a8);
}

int main(void)
{
    static CombatPrintEnv env;
    char line[256];
    int x, y;

    memset(critical_print, 0, sizeof critical_print);
    memset(field_map, 0, sizeof field_map);
    combat_effect_img[0] = (void *)0x1000;
    combat_effect_img[1] = (void *)0x2000;
    env.field_map = field_map;
    env.critical_print = critical_print;
    env.combat_effect_img = combat_effect_img;
    env.set_shake = h_shake;
    env.create_particle = h_particle;
    env.grp_set_scale = h_scale;
    env.grp_set_alpha = h_alpha;
    env.grp_draw_image_ex = h_draw_ex;
    env.draw_image_number = h_num;

    while (fgets(line, sizeof line, stdin)) {
        if (sscanf(line, "cam %d %d", &x, &y) == 2) {
            *(unsigned short *)(field_map + 0x519e) = (unsigned short)x;
            *(unsigned short *)(field_map + 0x51a0) = (unsigned short)y;
        } else if (strncmp(line, "rec", 3) == 0) {
            int i, tipo, sub;
            int rx, ry;
            unsigned int val;

            if (sscanf(line, "rec %d %d %d %d %d %u", &i, &tipo, &rx, &ry,
                       &sub, &val) == 6 && i >= 0 && i < 10) {
                unsigned char *rec = critical_print + i * 0xc;

                rec[0] = (unsigned char)tipo;
                *(short *)(rec + 2) = (short)rx;
                *(short *)(rec + 4) = (short)ry;
                rec[6] = (unsigned char)sub;
                *(unsigned int *)(rec + 8) = val;
            }
        } else if (line[0] == 'e') {
            combat_draw_critical_print(&env);
            printf("END %d\n", icon_draws);
            icon_draws = 0;
        }
    }
    return 0;
}
