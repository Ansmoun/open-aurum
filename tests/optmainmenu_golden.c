/* Golden de drawMainMenuOption @0x2d8bc (u-D8; trazado en optionsmenu.h
 * y docs/c05_fase2_retrazado.md §106).
 *
 * CLI: optmainmenu <caso>
 * Casos: depth1, depth0, neg_arg.
 * Stubs que LOGEAN la secuencia; espejo independiente:
 * tests/optmainmenu_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "optionsmenu.h"
#include "settings.h"

static Settings g_settings;

const Settings *settings_get(void) { return &g_settings; }
Settings *settings_mut(void) { return &g_settings; }
void settings_save(void) { }
const char *strtable_get(int i) { (void)i; return NULL; }
int strtable_get_lang(void) { return 0; }
void strtable_set_lang(int l) { (void)l; }
const char *sa_key_name(int k) { (void)k; return "KEY"; }
void audio_stop_bgm(Audio *a) { (void)a; }
int audio_get_last_bgm(Audio *a) { (void)a; return -1; }
void audio_play_bgm(Audio *a, int id) { (void)a; (void)id; }
void audio_play_sfx(Audio *a, int id) { (void)a; (void)id; }
void grp_set_color(uint32_t c) { (void)c; }
void grp_fill_box(Canvas *v, int x, int y, int w, int h, int align, int c)
{
    (void)v; (void)x; (void)y; (void)w; (void)h; (void)align; (void)c;
}
void grp_ui_box(Canvas *v, const uint8_t *img, int iw, int ih, int x, int y,
                int w, int h, int align, int fill, int alpha)
{
    (void)v; (void)img; (void)iw; (void)ih; (void)x; (void)y; (void)w;
    (void)h; (void)align; (void)fill; (void)alpha;
}
void grp_ui_width_box_case(Canvas *v, const uint8_t *img, int iw, int ih,
                           int x, int y, int w, int h)
{
    (void)v; (void)img; (void)iw; (void)ih; (void)x; (void)y; (void)w;
    (void)h;
}
uint8_t *image_load_png(const char *path, int *w, int *h)
{
    (void)path; (void)w; (void)h;
    return NULL;
}
void uitext_push(UiTextList *l, const char *text, int x, int y, int align,
                 uint32_t color)
{
    (void)l; (void)text; (void)x; (void)y; (void)align; (void)color;
}

static void hk_box(void *ud, int x, int y, int w, int a4, int stack)
{
    (void)ud;
    printf("BOX %d %d %d %d %d\n", x, y, w, a4, stack);
}

static void hk_color(void *ud, int color)
{
    (void)ud;
    printf("COLOR %#x\n", color);
}

static void hk_font(void *ud, int type)
{
    (void)ud;
    printf("FONT %d\n", type);
}

static void hk_str(void *ud, const char *s, int x, int y, int a4)
{
    (void)ud;
    printf("STR %s %d %d %d\n", s, x, y, a4);
}

static void hk_cancel(void *ud)
{
    (void)ud;
    puts("CANCEL_BUTTON");
}

static void hk_optdata(void *ud, int x, int y, int sel)
{
    (void)ud;
    printf("OPT_DATA %d %d %d\n", x, y, sel);
}

static void hk_touch(void *ud, unsigned char *g)
{
    (void)ud;
    printf("OPT_TOUCH ptr=%d val=%d\n", g != NULL, *g);
}

static void hk_key(void *ud, unsigned char *g)
{
    (void)ud;
    printf("OPT_KEY ptr=%d val=%d\n", g != NULL, *g);
}

static void run(const char *cs, unsigned char depth, int cx, int cy,
                unsigned char arg)
{
    OptMainMenu1State st;
    OptMainMenu1Env env;

    memset(&st, 0, sizeof st);
    memset(&env, 0, sizeof env);
    st.depth = depth;
    st.cx = cx;
    st.cy = cy;
    st.loader_arg = arg;
    env.draw_game_ui_width_box = hk_box;
    env.grp_set_color = hk_color;
    env.gl_set_font_type = hk_font;
    env.gl_draw_string = hk_str;
    env.draw_cancel_button = hk_cancel;
    env.draw_option_data = hk_optdata;
    env.option_data_touch = hk_touch;
    env.option_data_key = hk_key;
    opt_paint_main_menu_1to1(&st, &env);
    printf("STATE %s depth=%d\n", cs, st.depth);
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "depth1";

    if (!strcmp(cs, "depth1"))
        run(cs, 1, 480, 320, 2);
    else if (!strcmp(cs, "depth0"))
        run(cs, 0, 480, 320, 2);
    else if (!strcmp(cs, "neg_arg"))
        run(cs, 1, 480, 320, 0xfb);
    else {
        fprintf(stderr, "caso desconocido: %s\n", cs);
        return 2;
    }
    return 0;
}
