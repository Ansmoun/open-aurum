/* Golden de touchevent.c (familia touch-event: initTouchEvent @0x22e50 /
 * pressGameTouchEvent @0x22d74 / releaseGameTouchEvent @0x22dec /
 * dragGameTouchEvent @0x22db8 / pressTouchEvent @0x23104 /
 * releaseTouchEvent @0x2318c / dragTouchEvent @0x23204, ELF). Driver
 * stdin-driven: el test python compara el estado de la struct touch, el
 * log de hooks y el registro contra un espejo independiente (semantica
 * del asm).
 *
 * Comandos:
 *   vt <v>        getViewType (hook; 2 = vista iPad)
 *   crk <v>       checkReturnKey (hook)
 *   rtp <v>       readyTouchPress (hook)
 *   pad <v>       isPad (hook)
 *   sf <v>        flag de escala (0x1ec180, char)
 *   sx <v> / sw <v> / sy <v> / sh <v>   scaleX/scaleW/scaleY/scaleH
 *   smw <v>       ancho para el espejo (0x1ec18c)
 *   init          touchevent_init_touch
 *   pg <x> <y>    touchevent_press_game
 *   rg <x> <y>    touchevent_release_game
 *   dg <x> <y>    touchevent_drag_game
 *   press <x> <y> touchevent_press
 *   release <x> <y> touchevent_release
 *   drag <x> <y>  touchevent_drag
 *   dump          t[0..0x17] + registro de hooks
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "touchevent.h"

static unsigned char tbuf[0x20];
static int vt_v, crk_v, rtp_v, pad_v;
static int sf_v, sx_v = 1, sw_v = 1, sy_v = 1, sh_v = 1, smw_v = 480;

static TouchEvent env;
static TouchEvent *m = &env;

static int h_vt(void) { return vt_v; }
static void h_utc(void) { printf("UTC\n"); }
static int h_crk(void) { return crk_v; }
static int h_rtp(void) { return rtp_v; }
static int h_pad(void) { return pad_v; }
static void h_gpt(int x, int y, int e)
{
    printf("GPT %d %d %d\n", x, y, e);
}
static void h_gpt4(int x, int y, int e)
{
    printf("GPT4 %d %d %d\n", x, y, e);
}
static void h_grt(int x, int y)
{
    printf("GRT %d %d\n", x, y);
}
static void h_grt4(int x, int y)
{
    printf("GRT4 %d %d\n", x, y);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static int num(void)
{
    return (int)strtol(tok(), 0, 0);
}

static void dump(void)
{
    int i;

    printf("t");
    for (i = 0; i < 0x18; i++)
        printf(" %d", tbuf[i]);
    printf("\n");
    printf("utc %d\n", m->utc_count);
    printf("gpt %d %d %d %d\n", m->gpt_count, m->last_gpt_x,
           m->last_gpt_y, m->last_gpt_e);
    printf("gpt4 %d %d %d %d\n", m->gpt4_count, m->last_gpt4_x,
           m->last_gpt4_y, m->last_gpt4_e);
    printf("grt %d %d %d\n", m->grt_count, m->last_grt_x, m->last_grt_y);
    printf("grt4 %d %d %d\n", m->grt4_count, m->last_grt4_x,
           m->last_grt4_y);
}

int main(void)
{
    char line[256];

    memset(m, 0, sizeof *m);
    memset(tbuf, 0, sizeof tbuf);
    m->touch = tbuf;
    m->screen_w_mirror = &smw_v;
    m->scale_flag = (const char *)&sf_v;
    m->scale_x = &sx_v;
    m->scale_w = &sw_v;
    m->scale_y = &sy_v;
    m->scale_h = &sh_v;
    m->get_view_type = h_vt;
    m->update_touch_press_counter = h_utc;
    m->check_return_key = h_crk;
    m->ready_touch_press = h_rtp;
    m->is_pad = h_pad;
    m->game_playing_press_touch = h_gpt;
    m->game_playing_press_touch4ipad = h_gpt4;
    m->game_playing_release_touch = h_grt;
    m->game_playing_release_touch4ipad = h_grt4;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "vt")) {
            vt_v = num();
        } else if (!strcmp(t, "crk")) {
            crk_v = num();
        } else if (!strcmp(t, "rtp")) {
            rtp_v = num();
        } else if (!strcmp(t, "pad")) {
            pad_v = num();
        } else if (!strcmp(t, "sf")) {
            sf_v = num();
        } else if (!strcmp(t, "sx")) {
            sx_v = num();
        } else if (!strcmp(t, "sw")) {
            sw_v = num();
        } else if (!strcmp(t, "sy")) {
            sy_v = num();
        } else if (!strcmp(t, "sh")) {
            sh_v = num();
        } else if (!strcmp(t, "smw")) {
            smw_v = num();
        } else if (!strcmp(t, "init")) {
            touchevent_init_touch(m);
        } else if (!strcmp(t, "pg")) {
            int x = num();
            int y = num();

            touchevent_press_game(m, x, y);
        } else if (!strcmp(t, "rg")) {
            int x = num();
            int y = num();

            touchevent_release_game(m, x, y);
        } else if (!strcmp(t, "dg")) {
            int x = num();
            int y = num();

            touchevent_drag_game(m, x, y);
        } else if (!strcmp(t, "press")) {
            int x = num();
            int y = num();

            touchevent_press(m, x, y);
        } else if (!strcmp(t, "release")) {
            int x = num();
            int y = num();

            touchevent_release(m, x, y);
        } else if (!strcmp(t, "drag")) {
            int x = num();
            int y = num();

            touchevent_drag(m, x, y);
        } else if (!strcmp(t, "dump")) {
            dump();
        }
    }
    return 0;
}
