/* Golden del cluster HUD de combate (u-BM5.81): drawDamagePrint
 * @0x467c8, drawCriticalPrint @0x48c50, drawGrenade @0x4b5a8,
 * drawMissile @0x4b620 (hud.c) y getElementDamageType @0x47698
 * (combat.c). Driver stdin-driven: el test python compara el log de
 * hooks contra un espejo independiente (semantica del asm trazado con
 * capstone).
 *
 * Comandos:
 *   dm <i> <tipo> <x> <y> <sub> <val>   record de damagePrint (0xc)
 *   cm <i> <tipo> <x> <y> <sub> <val>   record de criticalPrint
 *   gr <i> <a0> <a1> <x6> <y8>          record de grenade (0x24)
 *   ms <i> <id> <x> <y> <tile>          record de missile (0x14)
 *   cell <tile> <v>                     s16 de directPoint celda+2
 *   scroll <x> <y>                      fieldMap +0x519e/+0x51a0 (u16)
 *   gcnt <v>                            g_nGameCounter
 *   pi <slot> <id>                      handle en playing_imgs[slot]
 *   ci <idx> <id>                       handle en combat_imgs[idx]
 *   ei <i> <id>                         handle en effect_imgs[i]
 *   ed <d1> <d2> <d3> <d4> <elem>       getElementDamageType -> ED v
 *   call d|c|g|m                        hud_draw_{damage_print,
 *                                       critical_print,grenade,missile}
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "hud.h"
#include "combat.h"

static unsigned char dmg_buf[0xf0];
static unsigned char crit_buf[0x78];
static unsigned char gren_buf[0x48];
static unsigned char miss_buf[0x14 * 10];
static unsigned char cell_buf[0x1e0 * 4 + 0xa4 + 4];
static unsigned char field_buf[0x51a4];
static int game_counter_val;
static unsigned char playing_buf[512];
static unsigned char combat_buf[128];
static unsigned char effect_buf[512];
static void *playing_handles[0x40];
static void *combat_handles[0x10];
static void *effect_handles[0x50];

static void h_scale(int s)
{
    printf("SC %d\n", s);
}

static void h_alpha(int a)
{
    printf("A %d\n", a);
}

static void h_color(unsigned int c)
{
    printf("C %u\n", c);
}

static void h_shake(int a, int b)
{
    printf("SH %d %d\n", a, b);
}

static void h_particle(int x, int y, int a2, int a3, int a4)
{
    printf("P %d %d %d %d %d\n", x, y, a2, a3, a4);
}

static int handle_id(const void *p)
{
    return (int)(long)p;
}

static void h_number(unsigned int v, int x, int y, int a3, int s4,
                     int s5, int s6, int s7)
{
    printf("N %u %d %d %d %d %d %d %d\n", v, x, y, a3, s4, s5, s6,
           s7);
}

static void h_sub(int x, int y, int a2, int a3, const void *img,
                  int s4, int s5, int s6, int s7)
{
    printf("SI %d %d %d %d %d %d %d %d %d\n", x, y, a2, a3,
           handle_id(img), s4, s5, s6, s7);
}

static void h_sub_ex(int x, int y, int a2, int a3, const void *img,
                     int s4, int s5, int s6, int s7, int s8)
{
    printf("SX %d %d %d %d %d %d %d %d %d %d\n", x, y, a2, a3,
           handle_id(img), s4, s5, s6, s7, s8);
}

static void h_image(const void *img, int x, int y, int a3, int s4)
{
    printf("I %d %d %d %d %d\n", handle_id(img), x, y, a3, s4);
}

static void h_ex(const void *img, int x, int y, int a3, int s4, int s5)
{
    printf("X %d %d %d %d %d %d\n", handle_id(img), x, y, a3, s4, s5);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

/* stubs de enlazado (boot.c exige simbolos de openimgs/audio/uitext). */
#include "uitext.h"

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

static void poke_rec(unsigned char *base, int stride, int i, int tipo,
                     int x, int y, int sub, unsigned int val)
{
    unsigned char *rec = base + (size_t)i * stride;

    rec[0] = (unsigned char)tipo;
    *(short *)(rec + 2) = (short)x;
    *(short *)(rec + 4) = (short)y;
    rec[6] = (unsigned char)sub;
    *(unsigned int *)(rec + 8) = val;
}

int main(void)
{
    HudCombatDrawEnv env;
    char line[512];

    memset(dmg_buf, 0, sizeof(dmg_buf));
    memset(crit_buf, 0, sizeof(crit_buf));
    memset(gren_buf, 0, sizeof(gren_buf));
    memset(miss_buf, 0, sizeof(miss_buf));
    memset(cell_buf, 0, sizeof(cell_buf));
    memset(field_buf, 0, sizeof(field_buf));
    memset(playing_buf, 0, sizeof(playing_buf));
    memset(combat_buf, 0, sizeof(combat_buf));
    memset(effect_buf, 0, sizeof(effect_buf));
    env.dmg_pool = dmg_buf;
    env.crit_pool = crit_buf;
    env.grenades = gren_buf;
    env.missiles = miss_buf;
    env.field_map = field_buf;
    env.game_counter = &game_counter_val;
    env.effect_imgs = (const void *const *)effect_buf;
    env.combat_imgs = (const void *const *)combat_buf;
    env.playing_imgs = (const void *const *)playing_buf;
    env.direct_point = cell_buf;
    env.set_scale = h_scale;
    env.set_alpha = h_alpha;
    env.set_color = h_color;
    env.set_shake = h_shake;
    env.create_particle = h_particle;
    env.draw_image_number = h_number;
    env.draw_sub_image = h_sub;
    env.draw_sub_image_ex = h_sub_ex;
    env.draw_image = h_image;
    env.draw_image_ex = h_ex;

    while (fgets(line, sizeof(line), stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (strcmp(c, "dm") == 0) {
            int i = atoi(tok());
            int tipo = (int)strtol(tok(), 0, 0);
            int x = (int)strtol(tok(), 0, 0);
            int y = (int)strtol(tok(), 0, 0);
            int sub = atoi(tok());
            unsigned int val = (unsigned int)strtol(tok(), 0, 0);

            poke_rec(dmg_buf, 0xc, i, tipo, x, y, sub, val);
        } else if (strcmp(c, "cm") == 0) {
            int i = atoi(tok());
            int tipo = (int)strtol(tok(), 0, 0);
            int x = (int)strtol(tok(), 0, 0);
            int y = (int)strtol(tok(), 0, 0);
            int sub = atoi(tok());
            unsigned int val = (unsigned int)strtol(tok(), 0, 0);

            poke_rec(crit_buf, 0xc, i, tipo, x, y, sub, val);
        } else if (strcmp(c, "gr") == 0) {
            int i = atoi(tok());
            int a0 = atoi(tok());
            int a1 = atoi(tok());
            int x = (int)strtol(tok(), 0, 0);
            int y = (int)strtol(tok(), 0, 0);
            unsigned char *rec = gren_buf + (size_t)i * 0x24;

            rec[0] = (unsigned char)a0;
            rec[1] = (unsigned char)a1;
            *(short *)(rec + 6) = (short)x;
            *(short *)(rec + 8) = (short)y;
        } else if (strcmp(c, "ms") == 0) {
            int i = atoi(tok());
            int id = (int)strtol(tok(), 0, 0);
            int x = (int)strtol(tok(), 0, 0);
            int y = (int)strtol(tok(), 0, 0);
            int tile = (int)strtol(tok(), 0, 0);
            unsigned char *rec = miss_buf + (size_t)i * 0x14;

            *(short *)(rec + 0) = (short)id;
            *(short *)(rec + 2) = (short)x;
            *(short *)(rec + 4) = (short)y;
            *(short *)(rec + 0xa) = (short)tile;
        } else if (strcmp(c, "cell") == 0) {
            int tile = (int)strtol(tok(), 0, 0);
            int v = (int)strtol(tok(), 0, 0);

            *(short *)(cell_buf + (size_t)tile * 0x1e0 + 0xa4 + 2) =
                (short)v;
        } else if (strcmp(c, "scroll") == 0) {
            *(unsigned short *)(field_buf + 0x519e) =
                (unsigned short)strtol(tok(), 0, 0);
            *(unsigned short *)(field_buf + 0x51a0) =
                (unsigned short)strtol(tok(), 0, 0);
        } else if (strcmp(c, "gcnt") == 0) {
            game_counter_val = (int)strtol(tok(), 0, 0);
        } else if (strcmp(c, "pi") == 0) {
            int slot = (int)strtol(tok(), 0, 0);
            int id = atoi(tok());

            playing_handles[id] = playing_buf + (size_t)slot * 8;
            *(void **)(playing_buf + (size_t)slot * 8) =
                (void *)(long)(id + 1);
        } else if (strcmp(c, "ci") == 0) {
            int idx = (int)strtol(tok(), 0, 0);
            int id = atoi(tok());

            combat_handles[id] = combat_buf + (size_t)idx * 8;
            *(void **)(combat_buf + (size_t)idx * 8) =
                (void *)(long)(id + 1);
        } else if (strcmp(c, "ei") == 0) {
            int i = (int)strtol(tok(), 0, 0);
            int id = atoi(tok());

            effect_handles[id] = effect_buf + (size_t)i * 8;
            *(void **)(effect_buf + (size_t)i * 8) =
                (void *)(long)(id + 1);
        } else if (strcmp(c, "ed") == 0) {
            int d1 = (int)strtol(tok(), 0, 0);
            int d2 = (int)strtol(tok(), 0, 0);
            int d3 = (int)strtol(tok(), 0, 0);
            int d4 = (int)strtol(tok(), 0, 0);
            int el = (int)strtol(tok(), 0, 0);
            int v = combat_get_element_damage_type(d1, d2, d3, d4, el);

            printf("ED %d\n", v);
        } else if (strcmp(c, "call") == 0) {
            char w = tok()[0];

            if (w == 'd')
                hud_draw_damage_print(&env);
            else if (w == 'c')
                hud_draw_critical_print(&env);
            else if (w == 'g')
                hud_draw_grenade(&env);
            else if (w == 'm')
                hud_draw_missile(&env);
        }
    }
    return 0;
}
