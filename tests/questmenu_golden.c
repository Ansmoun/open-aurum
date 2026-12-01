/* questmenu_golden.c — conductor dorado del scroller del libro de quests
 * (unidad 3 BRAVO). Lee comandos por stdin y imprime traza determinista;
 * el espejo independiente es tests/questmenu_test.py. Compila con
 * port/src/questmenu.c + camera.c. */
#include <stdio.h>
#include <string.h>

#include "questmenu.h"

static QuestMenu M;
static unsigned char tbl[3][8 * 0x1e0 + 0x90 + 8];
static int g_target1;
static int g_target2;
static int g_add1;
static int g_add2;
static int g_sign;
static unsigned char g_gate;
static signed char g_uif;

static void dump_fields(const char *tag)
{
    printf("%s mode=%d pxt=%d page=%d px=%d py=%d dx=%d dy=%d tx=%d ty=%d"
           " act=%d\n", tag, M.mode, M.px_target, M.page, M.px, M.py,
           M.dx, M.dy, M.tx, M.ty, M.active);
}

static void dump_words(void)
{
    printf("delta xp=%d yp=%d txp=%d typ=%d dxa=%d dya=%d pgx=%d pgy=%d"
           " bx=%d by=%d sx=%d sy=%d\n", M.x_pages, M.y_pages, M.tx_pages,
           M.ty_pages, M.dx_abs, M.dy_abs, M.page_x, M.page_y, M.bound_x,
           M.bound_y, M.scroll_x, M.scroll_y);
}

static void env_init(void)
{
    memset(&M, 0, sizeof M);
    M.page_tbl = tbl[0];
    M.page_tbl_mode1 = tbl[1];
    M.page_tbl_mode2 = tbl[2];
    M.target1 = &g_target1;
    M.target2 = &g_target2;
    M.add1 = &g_add1;
    M.add2 = &g_add2;
    M.gate = &g_gate;
    M.ui_flag = &g_uif;
    M.sign = &g_sign;
}

static void set_field(const char *name, int v)
{
    if (!strcmp(name, "mode"))
        M.mode = (signed char)v;
    else if (!strcmp(name, "pxt"))
        M.px_target = (short)v;
    else if (!strcmp(name, "page"))
        M.page = (short)v;
    else if (!strcmp(name, "px"))
        M.px = (short)v;
    else if (!strcmp(name, "py"))
        M.py = (short)v;
    else if (!strcmp(name, "dx"))
        M.dx = (short)v;
    else if (!strcmp(name, "dy"))
        M.dy = (short)v;
    else if (!strcmp(name, "tx"))
        M.tx = (short)v;
    else if (!strcmp(name, "ty"))
        M.ty = (short)v;
    else if (!strcmp(name, "limx"))
        M.lim_x = (short)v;
    else if (!strcmp(name, "limy"))
        M.lim_y = (short)v;
    else if (!strcmp(name, "limpx"))
        M.lim_px = (signed char)v;
    else if (!strcmp(name, "limpy"))
        M.lim_py = (signed char)v;
}

int main(void)
{
    char cmd[32];
    int a, b, c;

    env_init();
    while (scanf("%31s", cmd) == 1) {
        if (!strcmp(cmd, "set")) {
            if (scanf("%d %d %d", &a, &b, &c) != 3)
                break;
            questmenu_set_page(&M, a, b, c);
            dump_fields("set");
        } else if (!strcmp(cmd, "tbl")) {
            unsigned char *t;
            int x, y;

            if (scanf("%d %d %d %d", &a, &b, &x, &y) != 4)
                break;
            t = tbl[a] + b * 0x1e0 + 0x90;
            t[2] = (unsigned char)(x & 0xff);
            t[3] = (unsigned char)((x >> 8) & 0xff);
            t[4] = (unsigned char)(y & 0xff);
            t[5] = (unsigned char)((y >> 8) & 0xff);
            printf("tbl %d %d %d %d\n", a, b, x, y);
        } else if (!strcmp(cmd, "g")) {
            if (scanf("%31s %d", cmd, &a) != 2)
                break;
            if (!strcmp(cmd, "t1"))
                g_target1 = a;
            else if (!strcmp(cmd, "t2"))
                g_target2 = a;
            else if (!strcmp(cmd, "a1"))
                g_add1 = a;
            else if (!strcmp(cmd, "a2"))
                g_add2 = a;
            else if (!strcmp(cmd, "gate"))
                g_gate = (unsigned char)a;
            else if (!strcmp(cmd, "uif"))
                g_uif = (signed char)a;
            else if (!strcmp(cmd, "sign"))
                g_sign = a;
            printf("g %s=%d\n", cmd, a);
        } else if (!strcmp(cmd, "f")) {
            if (scanf("%31s %d", cmd, &a) != 2)
                break;
            set_field(cmd, a);
            printf("f %s=%d\n", cmd, a);
        } else if (!strcmp(cmd, "upd")) {
            int r = questmenu_scroll_update(&M);

            printf("upd ret=%d\n", r);
            dump_fields("state");
            dump_words();
        } else if (!strcmp(cmd, "delta")) {
            questmenu_delta_calc(&M);
            dump_words();
        } else if (!strcmp(cmd, "d")) {
            dump_fields("f");
        }
    }
    return 0;
}
