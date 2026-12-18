/* Golden de paintGame2 @0x22ec4 + paintGame @0x230e4 (u-D6; trazado en
 * boot.h y docs/c05_fase2_retrazado.md §104).
 *
 * CLI: paintgame <caso>
 * Casos: ps1, ps2, ps3, ps4_menu, ps4_playing, ps_default, ps4_menu15,
 *        fade1, fade3, spawn_on, spawn_off.
 * Stubs que LOGEAN los 9 painters; espejo independiente:
 * tests/paintgame_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "boot.h"

static BootPaintState st;
static BootPaintEnv env;

#define HK(name, tag) static void name(void *ud) { (void)ud; puts(tag); }

HK(hk_open, "OPEN_PAINT")
HK(hk_playing, "GAME_PLAYING_PAINT")
HK(hk_load, "DRAW_LOAD_STATUS")
HK(hk_menu, "GAME_MENU_PAINT")
HK(hk_front, "DRAW_FRONT_SCREEN_EFFECT")
HK(hk_touch, "DRAW_TOUCH_EFFECT")
HK(hk_initevt, "INIT_TOUCH_EVENT")
HK(hk_play2, "PLAY2")
HK(hk_spawn, "SPAWN_MY_UNIT")

static void dump(const char *tag)
{
    printf("STATE %s ps=%d fade=%d b6700=%d b110004=%d popup=%d flag=%d\n",
           tag, st.play_status, st.fade, st.byte_106700, st.byte_110004,
           st.popup_1066f8, st.spawn_flag);
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "ps1";
    memset(&st, 0, sizeof st);
    memset(&env, 0, sizeof env);
    env.open_paint = hk_open;
    env.game_playing_paint = hk_playing;
    env.draw_load_status = hk_load;
    env.game_menu_paint = hk_menu;
    env.draw_front_screen_effect = hk_front;
    env.draw_touch_effect = hk_touch;
    env.init_touch_event = hk_initevt;
    env.play2 = hk_play2;
    env.spawn_my_unit = hk_spawn;

    if (!strcmp(cs, "ps1")) {
        st.play_status = 1;
        boot_paint_game(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "ps2")) {
        st.play_status = 2;
        boot_paint_game2(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "ps3")) {
        st.play_status = 3;
        boot_paint_game2(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "ps4_menu")) {
        st.play_status = 4;
        st.mode_10ea41 = 7;
        boot_paint_game2(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "ps4_playing")) {
        st.play_status = 4;
        st.mode_10ea41 = 3;
        boot_paint_game2(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "ps4_menu15")) {
        st.play_status = 4;
        st.mode_10ea41 = 0x15;
        boot_paint_game(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "ps_default")) {
        st.play_status = 0;
        boot_paint_game2(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "fade1")) {
        st.play_status = 3;
        st.fade = 1;
        st.byte_106700 = 9;
        boot_paint_game2(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "fade3")) {
        st.play_status = 3;
        st.fade = 3;
        st.byte_106700 = 9;
        boot_paint_game2(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "spawn_on")) {
        st.play_status = 1;
        st.spawn_flag = 1;
        boot_paint_game(&st, &env);
        dump(cs);
    } else if (!strcmp(cs, "spawn_off")) {
        st.play_status = 1;
        boot_paint_game(&st, &env);
        dump(cs);
    } else {
        return 2;
    }
    return 0;
}
