/* Golden de optionDataTouch @0x2d7e8 (u521). El test python compara
 * contra un espejo desde el asm del ELF original (contract_save §6,
 * re-verificado insn-a-insn con capstone en u521).
 *
 * Uso:
 *   opttouch_golden_bin <cx> <cy> <status> <scrwidth> <rtp> <pad>
 *                       <px> <py> <sel0> <ret1>..<ret5> <ret_pad>
 *                       <ret_corner>
 * ret1..ret5 = retornos inyectados de closePointToRect para las 5 filas,
 * ret_pad para el rect del pad, ret_corner para la esquina.
 * Imprime "log|sel" con log = tokens separados por "|":
 *   t getTouchEvent · p<n> readyTouchPress · c<px>,<py>,<x>,<y>,<w>,<h>:<ret>
 *   closePointToRect · k<id> pressTouchKeyEvent · m<a>,<b> changeInGameMenu
 *   · d<n> isPad
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "optiontouch.h"

static int32_t cx_v, cy_v, scrwidth_v;
static int8_t status_v;
static int g_rtp, g_pad, px_v, py_v;
static uint8_t sel;
static int rect_ret[7];
static int rect_i;
static char logbuf[512];

static void log_add(const char *s)
{
    strcat(logbuf, s);
}

static const OptionTouchPoint *hk_touch(void)
{
    static OptionTouchPoint p;

    p.x = px_v;
    p.y = py_v;
    log_add("|t");
    return &p;
}

static int hk_rtp(void)
{
    char t[32];

    snprintf(t, sizeof t, "|p%d", g_rtp);
    log_add(t);
    return g_rtp;
}

static int hk_cptr(int px, int py, int x, int y, int w, int h)
{
    char t[96];
    int ret = rect_ret[rect_i++];

    snprintf(t, sizeof t, "|c%d,%d,%d,%d,%d,%d:%d", px, py, x, y, w, h,
             ret);
    log_add(t);
    return ret;
}

static void hk_ptke(int id)
{
    char t[32];

    snprintf(t, sizeof t, "|k%d", id);
    log_add(t);
}

static void hk_cim(int a, int b)
{
    char t[48];

    snprintf(t, sizeof t, "|m%d,%d", a, b);
    log_add(t);
}

static int hk_is_pad(void)
{
    char t[32];

    snprintf(t, sizeof t, "|d%d", g_pad);
    log_add(t);
    return g_pad;
}

int main(int argc, char **argv)
{
    static int32_t cx_g, cy_g;
    static int8_t st_g;
    OptionTouchEnv env;
    int i;

    if (argc < 17) {
        fprintf(stderr, "uso: %s cx cy status scrwidth rtp pad px py "
                        "sel0 ret1..ret5 ret_pad ret_corner\n", argv[0]);
        return 1;
    }
    cx_v = atoi(argv[1]);
    cy_v = atoi(argv[2]);
    status_v = (int8_t)atoi(argv[3]);
    scrwidth_v = atoi(argv[4]);
    g_rtp = atoi(argv[5]);
    g_pad = atoi(argv[6]);
    px_v = atoi(argv[7]);
    py_v = atoi(argv[8]);
    sel = (uint8_t)atoi(argv[9]);
    for (i = 0; i < 7; i++) {
        rect_ret[i] = atoi(argv[10 + i]);
    }
    rect_i = 0;
    logbuf[0] = 0;

    env.get_touch_event = hk_touch;
    env.ready_touch_press = hk_rtp;
    env.close_point_to_rect = hk_cptr;
    env.press_touch_key_event = hk_ptke;
    env.change_in_game_menu = hk_cim;
    env.is_pad = hk_is_pad;
    env.cx_global = &cx_g;
    env.cy_global = &cy_g;
    env.ingame_status_ptr = &st_g;
    env.scrwidth = scrwidth_v;

    cx_g = cx_v;
    cy_g = cy_v;
    st_g = status_v;

    option_data_touch(&env, &sel);

    printf("%s|%d\n", logbuf[0] == '|' ? logbuf + 1 : logbuf, (int)sel);
    return 0;
}
