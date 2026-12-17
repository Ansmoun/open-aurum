/* Golden de drawDialog @0x4ac54 (u-BM5.71). Espejo insn a insn del asm
 * (ver raydlg.h; coincide con c05_fase2_retrazado.md §41 u317 salvo las
 * 2 erratas corregidas). Todas las GRP/GL/texto van como dobles que
 * graban (op + args); la caja 0x618ac va REAL via
 * raydlg_draw_game_ui_dialogue_box con draw_inner doble (o NULL).
 *
 * argv: counter black spot idx head hero img hnum gray tw th dw CX CY
 *       W H sx sy nullhook innerhook
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "raydlg.h"

#define NHEAD 16

static int counter_v, idx_v, dw_v, cx_v, cy_v, w_v, h_v, sx_v, sy_v;
static int tw_v, th_v, bb_v;
static short heads[NHEAD];
static unsigned char black_v, spot_v, hero_v, hnum_v, gray_v;
static unsigned int img_v;
static unsigned char textbuf[64];
static const unsigned char *tline_store = textbuf + 63;
static unsigned char mono_v;
static unsigned char cname[16];
static unsigned int baseimg[32];
static int st_box[16];

static RayDlgDialogEnv env;
static char ops[256];
static int ops_n;
static long oargs[256][6];
static int inner_called;
static int inner_args[8];

static void rec(char op, long a0, long a1, long a2, long a3, long a4,
                long a5)
{
    ops[ops_n] = op;
    oargs[ops_n][0] = a0;
    oargs[ops_n][1] = a1;
    oargs[ops_n][2] = a2;
    oargs[ops_n][3] = a3;
    oargs[ops_n][4] = a4;
    oargs[ops_n][5] = a5;
    ops_n++;
}

static void h_set_color(unsigned int c) { rec('C', c, 0, 0, 0, 0, 0); }
static void h_fill_box(int x, int y, int w, int h, int al, int mo)
{ rec('F', x, y, w, h, al, mo); }
static unsigned char h_char_string(const unsigned char *s, int x, int y,
                                   int w, int f)
{
    rec('M', s - textbuf, x, y, w, f, 0);
    return (unsigned char)(0x30 + (s - textbuf));
}
static void h_font(int t) { rec('T', t, 0, 0, 0, 0, 0); }
static void h_text_image(const unsigned char *s, int x, int y, int w,
                         int f)
{ rec('X', s - textbuf, x, y, w, f, 0); }
static void h_bufop(int v) { rec('B', v, 0, 0, 0, 0, 0); }
static void h_buffer_effect(int id, int y, int w, int h, int a5, int b)
{ rec('E', id, y, w, h, a5, b); }
static void h_draw_image(unsigned int img, int x, int y, int a4, int a5)
{ rec('I', img, x, y, a4, a5, 0); }
static void h_draw_image_ex(unsigned int img, int x, int y, int a4,
                            int mo, int fl)
{ rec('D', img, x, y, a4, mo, fl); }
static int h_prop(unsigned int h, int p)
{
    rec('P', h, p, 0, 0, 0, 0);
    return p == 0 ? tw_v : th_v;
}
static void h_draw_string(const unsigned char *s, int x, int y, int f)
{ rec('S', s - cname, x, y, f, 0, 0); }

static void h_inner(int x, int y, int w, int h, int aux8, int *box,
                    int off, int mode)
{
    (void)box;
    inner_args[0] = x;
    inner_args[1] = y;
    inner_args[2] = w;
    inner_args[3] = h;
    inner_args[4] = aux8;
    inner_args[5] = off;
    inner_args[6] = mode;
    inner_called++;
}

int main(int argc, char **argv)
{
    int i, nullhook, innerhook;

    if (argc != 21)
        return 2;
    counter_v = (int)strtol(argv[1], 0, 0);
    black_v = (unsigned char)strtol(argv[2], 0, 0);
    spot_v = (unsigned char)strtol(argv[3], 0, 0);
    idx_v = (int)strtol(argv[4], 0, 0);
    for (i = 0; i < NHEAD; i++)
        heads[i] = (short)strtol(argv[5], 0, 0);
    hero_v = (unsigned char)strtol(argv[6], 0, 0);
    img_v = (unsigned int)strtol(argv[7], 0, 0);
    hnum_v = (unsigned char)strtol(argv[8], 0, 0);
    gray_v = (unsigned char)strtol(argv[9], 0, 0);
    tw_v = (int)strtol(argv[10], 0, 0);
    th_v = (int)strtol(argv[11], 0, 0);
    dw_v = (int)strtol(argv[12], 0, 0);
    cx_v = (int)strtol(argv[13], 0, 0);
    cy_v = (int)strtol(argv[14], 0, 0);
    w_v = (int)strtol(argv[15], 0, 0);
    h_v = (int)strtol(argv[16], 0, 0);
    sx_v = (int)strtol(argv[17], 0, 0);
    sy_v = (int)strtol(argv[18], 0, 0);
    nullhook = (int)strtol(argv[19], 0, 0);
    innerhook = (int)strtol(argv[20], 0, 0);

    memset(&env, 0, sizeof env);
    env.dialogue_counter = &counter_v;
    env.scrwidth = &w_v;
    env.dialog_black_flag = &black_v;
    env.current_dialog_num = &idx_v;
    env.dialog_head_number = heads;
    env.base_img = baseimg;
    env.dialog_spot_flag = &spot_v;
    env.dialog_block_dptr = (const unsigned char *const *)0;
    /* array de punteros a cadenas: textbuf + i*2 */
    {
        static const unsigned char *dptr[NHEAD];
        for (i = 0; i < NHEAD; i++)
            dptr[i] = textbuf + 2 * i;
        env.dialog_block_dptr = dptr;
    }
    env.temp_dialog_line = &tline_store;
    env.dialog_monologue_end = &mono_v;
    env.dialogue_black_counter = (const signed char *)&hnum_v;
    env.dialog_width = &dw_v;
    env.cx = &cx_v;
    env.cy = &cy_v;
    env.scrheight = &h_v;
    env.cback_buffer = &bb_v;
    env.hero_id = &hero_v;
    env.dialog_head_img = &img_v;
    env.dialog_img_number = &hnum_v;
    env.cut_scene_effect_gray = (const signed char *)&gray_v;
    env.dialog_start_x = &sx_v;
    env.dialog_start_y = &sy_v;
    env.char_name = cname;
    bb_v = 0x2EBB;
    baseimg[0x68 / 4] = 0x66u;
    baseimg[0x78 / 4] = 0x77u;
    for (i = 0; i < 16; i++)
        st_box[i] = 0xAA0 + i;
    env.box.st_box = st_box;
    env.box.st_aux = (const int *)baseimg;
    env.box.draw_inner = innerhook ? h_inner : 0;

    if (!nullhook) {
        env.set_color = h_set_color;
        env.fill_box = h_fill_box;
        env.draw_char_string = h_char_string;
        env.set_font_type = h_font;
        env.draw_text_image = h_text_image;
        env.set_bufop_level = h_bufop;
        env.buffer_effect = h_buffer_effect;
        env.draw_image = h_draw_image;
        env.draw_image_ex = h_draw_image_ex;
        env.get_image_prop = h_prop;
        env.draw_string = h_draw_string;
    }

    raydlg_draw_dialog(&env);

    printf("calls=%d", ops_n);
    for (i = 0; i < ops_n; i++)
        printf("|%c:%ld,%ld,%ld,%ld,%ld,%ld", ops[i], oargs[i][0],
               oargs[i][1], oargs[i][2], oargs[i][3], oargs[i][4],
               oargs[i][5]);
    printf("|head=%d|tline=%ld|mono=%d|inner=%d",
           heads[idx_v], (long)(tline_store - textbuf), (int)mono_v,
           inner_called);
    for (i = 0; i < 7; i++)
        printf("|i%d=%d", i, inner_args[i]);
    printf("|box=");
    for (i = 0; i < 16; i++)
        printf(i ? ",%x" : "%x", (unsigned)st_box[i]);
    printf("\n");
    return 0;
}
