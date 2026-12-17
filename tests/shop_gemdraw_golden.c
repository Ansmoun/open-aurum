/* Golden de drawGemShop @ELF 0x3fc30 (u-BM5.76) + helper
 * drawGameUIGemItemBoxIphone @0x3fb10 + drawCrystalEqupInvenQuestionPopup
 * @0x28078. Hooks que graban tokens en orden de llamada; el espejo
 * Python (shop_gemdraw_test.py) replica el ASM insn a insn y compara.
 * Uso: shop_gemdraw_golden <caso> [args]
 *   box           -> 8 llamadas del helper: idx 0..5 + (-1) + 6 (2
 *                    fuera de rango -> sin tokens)
 *   shop <flag> <sel> -> drawGemShop con bOnlyGemShop=flag y
 *                    select_index_10ea98=sel
 *   pop <cursor> <qnull> -> popup con g_10ede0=cursor; qnull=1 ->
 *                    get_popup_info devuelve NULL -> sin tokens
 * Datos sinteticos: B (box info) {w=400,h=300,x=100,y=50}; P (button
 * info) cell 90x70, colx0=110, gridy0=90, p1c=20, p20=80; A (area del
 * popup) 14 words; Q (popup info) color 0x5a5a5a + texto en Q+0x88;
 * atlas = word@(*inv_assets+0x114) = 0x777; forja: +0x80=0x555,
 * +0x18=0x444, +0x44=0x333; gemas=1234; getLocalizedString("Gem") ->
 * "GEMA"; getStrHalfHeight -> 7.
 */
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shop.h"

static char LOG[16384];
static size_t LOGN;

static void emit(const char *fmt, ...)
{
    va_list ap;
    int n;

    va_start(ap, fmt);
    n = vsnprintf(LOG + LOGN, sizeof LOG - LOGN, fmt, ap);
    va_end(ap);
    if (n > 0)
        LOGN += (size_t)n;
}

static int32_t BIN[4] = {400, 300, 100, 50};   /* [0]=w [1]=h [2]=x
                                                * [3]=y (offsets 0,4,8,c) */
static int32_t PIN[9] = {90, 70, 0, 110, 90, 0, 0, 20, 80};
static int32_t AIN[14] = {0, 10, 20, 30, 40, 200, 0, 0,
                          60, 70, 80, 90, 100, 110};
static int32_t ASB[0x120 / 4];                 /* +0x114 -> atlas */
static int32_t FG[64];                         /* +0x80, +0x44, +0x18 */
static char NB[256];

struct qinfo
{
    unsigned char pad[0x84];
    int color;
    char text[32];
};
static struct qinfo QIN;

static void h_uibox(int x, int y, int w, int h, int a, int b)
{
    emit("U%d,%d,%d,%d,%d,%d;", x, y, w, h, a, b);
}

static void h_wbox(int x, int y, int w, int a, int b)
{
    emit("W%d,%d,%d,%d,%d;", x, y, w, a, b);
}

static void h_color(int c)
{
    emit("c%d;", c);
}

static void h_alpha(int a)
{
    emit("a%d;", a);
}

static void h_scale(int v)
{
    emit("s%d;", v);
}

static void h_fill(int x, int y, int w, int h, int a, int b)
{
    emit("f%d,%d,%d,%d,%d,%d;", x, y, w, h, a, b);
}

static void h_dstr(const char *s, int x, int y, int f)
{
    emit("d[%s]%d,%d,%d;", s ? s : "", x, y, f);
}

static void h_font(int v)
{
    emit("F%d;", v);
}

static void h_thick(const char *s, int x, int y, int f)
{
    emit("t[%s]%d,%d,%d;", s ? s : "", x, y, f);
}

static void h_imgex(int id, int x, int y, int p3, int a, int b)
{
    emit("X%d,%d,%d,%d,%d,%d;", id, x, y, p3, a, b);
}

static void h_abx(int x, int y, int w, int h, int a, int b)
{
    emit("A%d,%d,%d,%d,%d,%d;", x, y, w, h, a, b);
}

static void h_imgfull(int id, int x, int y, int a, int b)
{
    emit("I%d,%d,%d,%d,%d;", id, x, y, a, b);
}

static void h_gdb(int x, int y, int w, int h, int a, int b)
{
    emit("B%d,%d,%d,%d,%d,%d;", x, y, w, h, a, b);
}

static void h_cancel(void)
{
    emit("C;");
}

static int h_gshh(const char *s, int w)
{
    (void)s;
    (void)w;
    emit("H7;");
    return 7;
}

static void h_dtext(const char *t, int x, int y, int w, int m, int f,
                    int color)
{
    emit("T[%s]%d,%d,%d,%d,%d,%d;", t ? t : "", x, y, w, m, f, color);
}

static const char *h_gls(const char *key)
{
    (void)key;
    return "GEMA";
}

static const int32_t *h_boxui(void)
{
    return BIN;
}

static const int32_t *h_btnui(void)
{
    return PIN;
}

static const void *h_poparea(void)
{
    return AIN;
}

static const void *h_popinfo(void)
{
    return &QIN;
}

static Shop *setup(void)
{
    Shop *s = shop_init();

    ASB[0x114 / 4] = 0x777;
    FG[0x80 / 4] = 0x555;
    FG[0x44 / 4] = 0x333;
    FG[0x18 / 4] = 0x444;
    QIN.color = 0x5a5a5a;
    strcpy(QIN.text, "Crystal Equip?");
    s->inv_assets = (const uint32_t *)ASB;
    s->forge_grp_792bc = FG;
    s->inv_namebuf = NB;
    s->gem_money_110ae8 = 1234;
    s->draw_game_ui_box = h_uibox;
    s->draw_game_ui_width_box = h_wbox;
    s->grp_set_color = h_color;
    s->grp_set_alpha = h_alpha;
    s->grp_set_scale = h_scale;
    s->grp_fill_box = h_fill;
    s->gl_draw_string = h_dstr;
    s->gl_set_font_type = h_font;
    s->draw_thick_string = h_thick;
    s->grp_draw_image_ex = h_imgex;
    s->draw_game_ui_active_box_ex = h_abx;
    s->grp_draw_image_full = h_imgfull;
    s->grp_draw_box = h_gdb;
    s->draw_cancel_button = h_cancel;
    s->get_str_half_height = h_gshh;
    s->draw_simple_text = h_dtext;
    s->get_localized_string = h_gls;
    s->get_box_ui_info = h_boxui;
    s->get_button_ui_info = h_btnui;
    s->get_popup_area = h_poparea;
    s->get_popup_info = h_popinfo;
    return s;
}

int main(int argc, char **argv)
{
    Shop *s;

    if (argc < 2)
        return 2;
    s = setup();
    if (strcmp(argv[1], "box") == 0) {
        int idx;

        for (idx = 0; idx <= 5; idx++)
            shop_draw_gem_item_box_iphone(s, 10, 20, 100, 60, idx);
        shop_draw_gem_item_box_iphone(s, 10, 20, 100, 60, -1);
        shop_draw_gem_item_box_iphone(s, 10, 20, 100, 60, 6);
    } else if (strcmp(argv[1], "shop") == 0 && argc >= 4) {
        s->s2_10e988_0 = (uint8_t)atoi(argv[2]);
        s->select_index_10ea98 = atoi(argv[3]);
        shop_draw_gem_shop(s, "Gem Shop");
    } else if (strcmp(argv[1], "pop") == 0 && argc >= 4) {
        s->g_10ede0 = (uint8_t)atoi(argv[2]);
        if (atoi(argv[3]))
            s->get_popup_info = NULL;
        shop_draw_crystal_equip_inven_question_popup(s);
    } else {
        return 2;
    }
    printf("inv=%s\n", LOG);
    return 0;
}
