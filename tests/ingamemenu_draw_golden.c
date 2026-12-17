/* Golden de los draws del MENU IN-GAME (u-BM5.77): drawInGameMenuHelp
 * @0x3eb28 + drawGameInfo @0x3ea84 + drawInGameMenuLostMemory @0x3cd6c +
 * drawInGameMenuSelect @0x40534 + drawInGameMenuSetSystem @0x41f80.
 * Hooks que graban tokens en orden de llamada; el espejo Python
 * (ingamemenu_draw_test.py) replica el ASM insn a insn y compara.
 * Uso: ingamemenu_draw_golden <caso> [args]
 *   help <idx2> <flag>  -> Help con g_10ea3d=idx2 y flag paginas=flag
 *                           (idx2=0x24 activa la pagina drawGameInfo)
 *   lm <idx2> <f0>..<f5> <fsel> -> LostMemory; f0..f5 = flags de la
 *                           pagina (row0+i), fsel = flags[idx2] (se
 *                           escribe al final, como el juego real)
 *   sel <flag> <cansave> <cash> <a16> <c1> <c2> <gv> -> Select; flag =
 *                           byte 0 del struct coins (0/1/2), cash = -1
 *                           (hook NULL) o byte del struct, a16 =
 *                           g_110a16, c1/c2 = counts +0xc0/+0xc4,
 *                           gv = *(0x10ead8) (rem gv%6 decide pips)
 *   ss                  -> SetSystem (4 rows de 32B "KEY_STR_187/2/3/188")
 * Datos sinteticos: screen_a=500 screen_b=300 scrwidth=480
 * scrheight=320; box {300,200,100,50}; btn[0]=0x60 btn[2]=10 btn[3]=110
 * btn[4]=90 btn[5]=20 btn[8]=40; tablas con stride real (0x27/385/32/
 * 0x29/433/0x10) rellenas con "K%03d"/"E%03d"/"L%02d"/"R%02d"/"N%03d"/
 * "D%03d"/"C%02d"; gp (+0xb0=0x111 +0xb4=0x222 +0xb8=0x333 +0xcc=0x444
 * +0xfc=0x555 +0x114=0x666); F (*(0x79ebc)) [+0x10=0x5a5 +0x20=0x515
 * +0x24=0x525 +0x98=0x598 +0x9c=0x59c]; oro=777; getLocalizedString ->
 * "GEMA".
 */
#include <stdarg.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ingamemenu.h"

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

#define SA 500
#define SB 300
#define SW 480
#define SH 320

static char KB[2048];          /* KEY_STR_211, stride 0x27 */
static char HB[16000];         /* HELP_EXP_0, stride 385 */
static char GIL[256];          /* drawGameInfo izq, stride 32 */
static char GIR[256];          /* drawGameInfo der, stride 32 */
static char NM[4096];          /* LM nombres, stride 0x29 */
static char DS[16000];         /* LM descr, stride 433 */
static char CN[256];           /* CHAR_NAME, stride 0x10 */
static char TMP[256];
static uint8_t FLAGS[64];
static int32_t GP[0x120 / 4];
static int32_t COINS[0xc8 / 4];
static int32_t FARR[0x28];
static int g_g10ead8;
static int g_gold = 777;
static uint8_t g_hflag;
static int g_cansave;
static uint8_t g_cash;
static const uint8_t *g_cash_ptr;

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

static void h_fill(int x, int y, int w, int h, int a, int b)
{
    emit("f%d,%d,%d,%d,%d,%d;", x, y, w, h, a, b);
}

static void h_gdb(int x, int y, int w, int h, int a, int b)
{
    emit("B%d,%d,%d,%d,%d,%d;", x, y, w, h, a, b);
}

static void h_img(int id, int x, int y, int a, int b)
{
    emit("I%d,%d,%d,%d,%d;", id, x, y, a, b);
}

static void h_sub(int x, int y, int w, int h, int spr, int row,
                  int a, int b, int c)
{
    emit("S%d,%d,%d,%d,%d,%d,%d,%d,%d;", x, y, w, h, spr, row, a, b, c);
}

static void h_font(int v)
{
    emit("F%d;", v);
}

static void h_dstr(const char *s, int x, int y, int f)
{
    emit("d[%s]%d,%d,%d;", s ? s : "", x, y, f);
}

static void h_dtext(const char *t, int x, int y, int w, int m, int f,
                    int color)
{
    emit("T[%s]%d,%d,%d,%d,%d,%d;", t ? t : "", x, y, w, m, f, color);
}

static void h_thick(const char *s, int x, int y, int f)
{
    emit("t[%s]%d,%d,%d;", s ? s : "", x, y, f);
}

static void h_cancel(void)
{
    emit("C;");
}

static void h_dark(const void *arg)
{
    (void)arg;
    emit("D;");
}

static const char *h_gls(const char *key)
{
    (void)key;
    return "GEMA";
}

static int h_cansave(void)
{
    return g_cansave;
}

static const uint8_t *h_cash(void)
{
    return g_cash_ptr;
}

static void fill_data(void)
{
    int i;

    for (i = 0; i <= 0x24; i++)
        sprintf(KB + i * 0x27, "K%03d", i);
    for (i = 0; i <= 0x24; i++)
        sprintf(HB + i * 385, "E%03d", i);
    for (i = 0; i < 6; i++) {
        sprintf(GIL + i * 32, "L%02d", i);
        sprintf(GIR + i * 32, "R%02d", i);
    }
    for (i = 0; i < 36; i++)
        sprintf(NM + i * 0x29, "N%03d", i);
    for (i = 0; i <= 0x1d; i++)
        sprintf(DS + i * 433, "D%03d", i);
    for (i = 0; i < 9; i++)
        sprintf(CN + i * 0x10, "C%02d", i);
    GP[0xb0 / 4] = 0x111;
    GP[0xb4 / 4] = 0x222;
    GP[0xb8 / 4] = 0x333;
    GP[0xcc / 4] = 0x444;
    GP[0xfc / 4] = 0x555;
    GP[0x114 / 4] = 0x666;
    FARR[4] = 0x5a5;
    FARR[8] = 0x515;
    FARR[9] = 0x525;
    FARR[0x26] = 0x598;
    FARR[0x27] = 0x59c;
}

static InGameMenu *setup(void)
{
    InGameMenu *m = ingamemenu_init();

    fill_data();
    m->screen_a = SA;
    m->screen_b = SB;
    m->scrwidth = SW;
    m->scrheight = SH;
    m->box[0] = 300;
    m->box[1] = 200;
    m->box[2] = 100;
    m->box[3] = 50;
    m->btn[0] = 0x60;
    m->btn[2] = 10;
    m->btn[3] = 110;
    m->btn[4] = 90;
    m->btn[5] = 20;
    m->btn[8] = 40;
    m->key_str_211 = KB;
    m->help_exp_0 = HB;
    m->game_info_left = GIL;
    m->game_info_right = GIR;
    m->help_flag_106978 = &g_hflag;
    m->tmp_10675c = TMP;
    m->lm_names = NM;
    m->lm_descs = DS;
    m->gp_792d4 = GP;
    m->char_name_798b8 = CN;
    m->coins_10efe8 = COINS;
    m->g_10ead8 = &g_g10ead8;
    m->gold_79400 = &g_gold;
    m->ui_79ebc = FARR;
    m->g_110c50 = FLAGS;
    m->draw_game_ui_box = h_uibox;
    m->draw_game_ui_width_box = h_wbox;
    m->grp_set_color = h_color;
    m->grp_set_alpha = h_alpha;
    m->grp_fill_box = h_fill;
    m->grp_draw_box = h_gdb;
    m->grp_draw_image = h_img;
    m->grp_draw_sub_image = h_sub;
    m->gl_set_font_type = h_font;
    m->gl_draw_string = h_dstr;
    m->draw_simple_text = h_dtext;
    m->draw_thick_string = h_thick;
    m->draw_cancel_button = h_cancel;
    m->draw_dark_background = h_dark;
    m->get_localized_string = h_gls;
    m->can_i_save = h_cansave;
    m->get_cash_dungeon_play_struct = h_cash;
    return m;
}

int main(int argc, char **argv)
{
    InGameMenu *m;
    int idx2, i;

    if (argc < 2)
        return 2;
    m = setup();
    if (strcmp(argv[1], "help") == 0 && argc >= 4) {
        idx2 = atoi(argv[2]);
        g_hflag = (uint8_t)atoi(argv[3]);
        m->g_10ea3d = (uint8_t)idx2;
        ingamemenu_draw_help(m);
    } else if (strcmp(argv[1], "lm") == 0 && argc >= 9) {
        idx2 = atoi(argv[2]);
        m->g_10ea3d = (uint8_t)idx2;
        memset(FLAGS, 0, sizeof FLAGS);
        for (i = 0; i < 6; i++)
            FLAGS[6 * (idx2 / 6) + i] = (uint8_t)atoi(argv[3 + i]);
        FLAGS[idx2] = (uint8_t)atoi(argv[9]);
        ingamemenu_draw_lostmemory(m);
    } else if (strcmp(argv[1], "sel") == 0 && argc >= 9) {
        int cash = atoi(argv[4]);

        COINS[0] = atoi(argv[2]);
        g_cansave = atoi(argv[3]);
        if (cash < 0) {
            g_cash_ptr = NULL;
        } else {
            g_cash = (uint8_t)cash;
            g_cash_ptr = &g_cash;
        }
        m->g_110a16 = (int16_t)atoi(argv[5]);
        COINS[0xc0 / 4] = atoi(argv[6]);
        COINS[0xc4 / 4] = atoi(argv[7]);
        g_g10ead8 = atoi(argv[8]);
        ingamemenu_draw_select(m);
    } else if (strcmp(argv[1], "ss") == 0) {
        ingamemenu_draw_setsystem(m);
    } else {
        return 2;
    }
    printf("inv=%s\n", LOG);
    return 0;
}
