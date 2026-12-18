/* Golden de GameMainInit @0x23098 (u-D7; trazado en boot.h y
 * docs/c05_fase2_retrazado.md §105).
 *
 * CLI: gamemaininit <caso>
 * Casos: ko, ja, en, sizes.
 * Stubs que LOGEAN GL_Init/GL_FontInit; el slice observable de
 * startGameInit corre en el port (locale/menu/play). Espejo
 * independiente: tests/gamemaininit_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boot.h"

void audio_play_bgm(Audio *a, int id) { (void)a; (void)id; }
void audio_play_sfx(Audio *a, int id) { (void)a; (void)id; }

static void hk_gl_init(void *ud, int w, int h, int lcd_w, int lcd_h)
{
    (void)ud;
    printf("GL_INIT %d %d %d %d\n", w, h, lcd_w, lcd_h);
}

static void hk_gl_font_init(void *ud)
{
    (void)ud;
    puts("GL_FONT_INIT");
}

static void run(const char *cs, const char *lang, int w, int h,
                int lw, int lh)
{
    GameMainInitState st;
    GameMainInitEnv env;

    memset(&st, 0, sizeof st);
    memset(&env, 0, sizeof env);
    st.scrwidth = w;
    st.scrheight = h;
    st.real_lcd_width = lw;
    st.real_lcd_height = lh;
    env.gl_init = hk_gl_init;
    env.gl_font_init = hk_gl_font_init;
    boot_game_main_init(&st, lang, &env);
    printf("STATE %s locale=%d menu=%d play=%d\n", cs, st.locale,
           st.game_menu_status, st.game_play_status);
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "ko";

    if (!strcmp(cs, "ko"))
        run(cs, "ko_KR", 480, 320, 480, 320);
    else if (!strcmp(cs, "ja"))
        run(cs, "ja_JP", 480, 320, 480, 320);
    else if (!strcmp(cs, "en"))
        run(cs, "en_US", 480, 320, 480, 320);
    else if (!strcmp(cs, "sizes"))
        run(cs, "ko", 800, 480, 854, 480);
    else {
        fprintf(stderr, "caso desconocido: %s\n", cs);
        return 2;
    }
    return 0;
}
