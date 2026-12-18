/* Golden de drawNewGame @0x3af70 (u-D9; trazado en mainmenu.h y
 * docs/c05_fase2_retrazado.md §107).
 *
 * CLI: newgame <caso>
 * Casos: full, empty1, hl2.
 * Stubs que LOGEAN la secuencia; espejo independiente:
 * tests/newgame_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "mainmenu.h"

void audio_play_sfx(Audio *a, int id) { (void)a; (void)id; }
void audio_play_bgm(Audio *a, int id) { (void)a; (void)id; }

static void hk_box(void *ud, int x, int y, int w, int a4, int stack)
{
    (void)ud;
    printf("WBOX %d %d %d %d %d\n", x, y, w, a4, stack);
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

static void hk_uibox(void *ud, int x, int y, int w, int h, int s1, int s2)
{
    (void)ud;
    printf("UIBOX %d %d %d %d %d %d\n", x, y, w, h, s1, s2);
}

static void hk_slot(void *ud, int x, int y, int slot)
{
    (void)ud;
    printf("SAVE_SLOT %d %d %d\n", x, y, slot);
}

static void hk_img(void *ud, void *img, int x, int y, int align)
{
    (void)ud;
    printf("DRAW_IMG %d %d %d %d\n", img != NULL, x, y, align);
}

static void hk_cancel(void *ud)
{
    (void)ud;
    puts("CANCEL_BUTTON");
}

static unsigned char g_10edf1;
static struct {
    char pad[0x18];
    void *img;
} g_base;

static void run(const char *cs, int cx, int cy, const short *sp,
                unsigned char hl)
{
    MainMenuNewGameState st;
    MainMenuNewGameEnv env;
    int i;

    memset(&st, 0, sizeof st);
    memset(&env, 0, sizeof env);
    st.cx = cx;
    st.cy = cy;
    for (i = 0; i < 3; i++)
        st.save_pos[i] = sp[i];
    g_10edf1 = hl;
    st.p_10edf1 = &g_10edf1;
    g_base.img = (void *)0x1234;
    st.base_img = &g_base;
    env.draw_game_ui_width_box = hk_box;
    env.grp_set_color = hk_color;
    env.gl_set_font_type = hk_font;
    env.gl_draw_string = hk_str;
    env.draw_game_ui_box = hk_uibox;
    env.draw_save_slot = hk_slot;
    env.grp_draw_image = hk_img;
    env.draw_cancel_button = hk_cancel;
    mainmenu_paint_new_game_1to1(&st, &env);
    printf("STATE %s hl=%d\n", cs, g_10edf1);
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "full";
    short full[3] = {5, 12, 30};
    short empty1[3] = {5, -1, 30};

    if (!strcmp(cs, "full"))
        run(cs, 480, 320, full, 0);
    else if (!strcmp(cs, "empty1"))
        run(cs, 480, 320, empty1, 1);
    else if (!strcmp(cs, "hl2"))
        run(cs, 480, 320, empty1, 2);
    else {
        fprintf(stderr, "caso desconocido: %s\n", cs);
        return 2;
    }
    return 0;
}
