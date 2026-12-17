/* Golden de drawDropItem @0x4eb48 (contract_unidades §7, u538).
 *
 * CLI: dropdraw <caso>   Casos: near, far, blinkskip, animframe.
 * drop_array sintetico (oro/cupon/item/blink/wrap/frame) con hooks que
 * logean tokens (IMG/SUB/SETC/SETA/FILL/STR/GISC/LOC). Espejo
 * independiente: tests/dropdrawitem_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "drop.h"

static unsigned char dd_field[0x5200];
static unsigned char dd_hero[0x100];
static unsigned char dd_item_data[0x40];
static unsigned int dd_counter;
static void *dd_gpi[0x48];
static void *dd_icons[8];
static void *dd_shadow = (void *)0x2000;
static char dd_tmp[0x80];
static DropDrawEnv dd_env;

static const char *hk_loc(const char *key)
{
    printf("LOC %s\n", key);
    return "MENS190";
}

static int hk_len(const char *s)
{
    return (int)strlen(s);
}

static void hk_img(void *img, int x, int y, int a3, int a4)
{
    if (img == dd_shadow)
        printf("IMG shadow %d %d %d %d\n", x, y, a3, a4);
    else
        printf("IMG %d %d %d %d %d\n",
               (int)((unsigned long)img - 0x1000UL), x, y, a3, a4);
}

static void hk_sub(int x, int y, int w, int h, void *img, int sub_y,
                   int a7, int a8, int a9)
{
    printf("SUB %d %d %d %d img=%d suby=%d %d %d %d\n", x, y, w, h,
           (int)((unsigned long)img - 0x3000UL), sub_y, a7, a8, a9);
}

static void hk_setc(int c)
{
    printf("SETC %d\n", c);
}

static void hk_seta(int a)
{
    printf("SETA %d\n", a);
}

static void hk_fill(int x, int y, int w, int h, int a5, int a6)
{
    printf("FILL %d %d %d %d %d %d\n", x, y, w, h, a5, a6);
}

static void hk_str(const char *s, int x, int y, int flag)
{
    printf("STR %s %d %d %d\n", s, x, y, flag);
}

static int hk_gisc(int c)
{
    printf("GISC %d\n", c);
    return 0x40 + c;
}

static int hk_wr(int x1, int y1, int x2, int y2)
{
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

static void set_rec(int i, short id, unsigned px, unsigned py,
                    unsigned count, int f10, unsigned f14, unsigned f18,
                    const char *name)
{
    DropRecord *r = &drop_array[i];
    memset(r, 0, sizeof *r);
    r->id = id;
    r->px = px;
    r->py = py;
    r->count = count;
    r->f10 = (unsigned char)f10;
    r->f14 = f14;
    r->f18 = f18;
    strcpy(r->name, name);
}

static void setup(void)
{
    int i;
    memset(drop_array, 0, sizeof drop_array);
    for (i = 0; i < DROP_ARRAY_SLOTS; i++)
        drop_array[i].id = -1;
    set_rec(1, -2, 100, 50, 250, 0, 0x19, 0xf0, "gold");
    set_rec(2, 0x311, 200, 60, 1, 7, 5, 0xf0, "cupon_x");
    set_rec(3, 7, 300, 70, 1, 3, 2, 0xf0, "sword01");
    set_rec(4, 5, 400, 80, 1, 2, 9, 0x10, "potion");
    set_rec(5, 5, 410, 85, 1, 2, 0, 0xf0, "potion2");
    set_rec(6, 9, 420, 90, 1, 1, 1, 0xf0, "ring09");

    memset(dd_item_data, 0, sizeof dd_item_data);
    dd_item_data[5 * 9 + 3] = 2;
    dd_item_data[5 * 9 + 8] = 0;
    dd_item_data[7 * 9 + 3] = 1;
    dd_item_data[7 * 9 + 8] = 2;
    dd_item_data[9 * 9 + 3] = 0;
    dd_item_data[9 * 9 + 8] = 1;

    memset(dd_field, 0x11, sizeof dd_field);
    *(short *)(dd_field + 0x519e) = 30;
    *(short *)(dd_field + 0x51a0) = 40;

    for (i = 0; i < 0x48; i++)
        dd_gpi[i] = (void *)(unsigned long)(0x1000UL + (unsigned long)i);
    for (i = 0; i < 8; i++)
        dd_icons[i] = (void *)(unsigned long)(0x3000UL + (unsigned long)i);

    memset(&dd_env, 0, sizeof dd_env);
    dd_env.field_map = dd_field;
    dd_env.game_playing_img = dd_gpi;
    dd_env.item_shadow = dd_shadow;
    dd_env.item_icon_img = dd_icons;
    dd_env.item_data = dd_item_data;
    dd_env.tmp_buffer = dd_tmp;
    dd_env.game_counter = &dd_counter;
    dd_env.key_str_190 = "KEY_STR_190";
    dd_env.gold_fmt = "%d %s";
    dd_env.loc_str = hk_loc;
    dd_env.get_image_string_length = hk_len;
    dd_env.grp_draw_image = hk_img;
    dd_env.grp_draw_subimage = hk_sub;
    dd_env.grp_set_color = hk_setc;
    dd_env.grp_set_alpha = hk_seta;
    dd_env.grp_fill_box = hk_fill;
    dd_env.gl_draw_string = hk_str;
    dd_env.get_item_str_color = hk_gisc;
    dd_env.within_range = hk_wr;
}

static void put_hero(int x, int y)
{
    *(short *)(dd_hero + 0x92) = (short)x;
    *(short *)(dd_hero + 0x94) = (short)y;
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "near";

    setup();
    if (!strcmp(cs, "near")) {
        dd_counter = 1;
        put_hero(100, 50);
    } else if (!strcmp(cs, "far")) {
        dd_counter = 1;
        put_hero(9999, 9999);
    } else if (!strcmp(cs, "blinkskip")) {
        dd_counter = 0;
        put_hero(100, 50);
    } else if (!strcmp(cs, "animframe")) {
        dd_counter = 1;
        put_hero(420, 90);
    } else {
        return 2;
    }
    drop_draw_item(dd_hero, &dd_env);
    return 0;
}
