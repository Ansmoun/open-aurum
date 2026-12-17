/* Golden u-BM5.83/u-BM5.84: cluster menú blade / skill-info
 * (contract_combate §2 y §3). Port 1:1 de bladeInfo* (blade.c,
 * blade_info_*). Driver stdin:
 *   si/si2 <v> | bkey <v> | kc <v> | lv <i> <v> | pt <i> <v>
 *   qs <row> <tipo> <id> | sum <row> <step> <skill> | sd <id>
 *   loc <v> | cx <v> | sh <v> | icon <id> <v> | gp <off> <v>
 *   bd <which> <v> | bs <v> | cpr <v> | rtp <v> | tev <x> <y>
 *   asl <i> <v> | msl <i> <v> | skr <row> <off> <v>
 *   ad <row> <off> <v> | pd <row> <off> <v> | ui <v> | lb <v>
 *   gad <v> | gpd <v>
 *   call r <skill_id> | call d | call k | call t
 *   call s <x> <y> <skill_idx> | dump
 * Hooks emiten FT/DI/SI/SC/TX/TH/LOC/BDV/BSV/PT/PLAY/RTP/CPR/BIW/GLS/
 * GAD/GPD; LOC devuelve la key tal cual; los textos de tabla son
 * BN<i>/CN<i>/SKN<i>/SKE<i>/KN<i>/FEX<i>. Regla del driver: strtol
 * (tok(), 0, 0) en locales con nombre (nunca tok() inline en
 * expresiones con mas de una lectura). */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "blade.h"

static uint8_t qs_buf[0x50];
static uint8_t lvl_buf[8];
static uint8_t pts_buf[32];
static uint8_t sb_buf, si2_buf, si_buf, bkey_buf, loc_buf;
static int kc_buf, cx_buf, sh_buf, sd_buf, bs_buf, cpr_buf, rtp_buf;
static int bd_buf[10];
static int tev_buf[2];
static uint8_t sum_buf[6 * 0xa];
static uint8_t sd_raw[0xa00];
static uint8_t asl_buf[0x80];
static uint8_t msl_buf[0x80];
static uint8_t ad_raw[0x10 * 0xe];
static uint8_t pd_raw[0x10 * 5];
static int gad_buf, gpd_buf, ui_buf;
static uint8_t lb_buf;
static const void *ui_cell;
static uint8_t ui_inner[0x100];
static char bn_buf[6][0x40];
static char cn_buf[6][0x39];
static char sk_buf[8][0x40];
static char se_buf[8][0x40];
static char kn_buf[0x70][0x27];
static char fe_buf[0x70][0x6b];
static const void *icon_arr[8];
static uint8_t gpi_buf[0x100];
static char tmp_buf[0x400];

static void emit_txt(const char *s)
{
    for (; *s; s++) {
        if (*s == '\n')
            fputs("\\n", stdout);
        else
            putchar(*s);
    }
}

static void h_ft(int v)
{
    printf("FT %d\n", v);
}

static void h_di(const void *img, int x, int y, int a, int b)
{
    printf("DI %d %d %d %d %d\n", (int)(intptr_t)img, x, y, a, b);
}

static void h_si(int x, int y, int w, int h, const void *img, int off,
                 int a, int b, int c)
{
    printf("SI %d %d %d %d %d %d %d %d %d\n", x, y, w, h,
           (int)(intptr_t)img, off, a, b, c);
}

static void h_sc(int c)
{
    printf("SC %d\n", c);
}

static void h_tx(const char *txt, int x, int y, int color, int al, int f,
                 int shadow)
{
    printf("TX %d %d %d %d %d %d|", x, y, color, al, f, shadow);
    emit_txt(txt);
    putchar('\n');
}

static void h_th(const char *s, int x, int y, int f)
{
    printf("TH %d %d %d %s\n", x, y, f, s);
}

static const char *h_loc(const char *key)
{
    printf("LOC %s\n", key);
    return key;
}

static int h_bdv(int idx, int which)
{
    printf("BDV %d %d\n", idx, which);
    return bd_buf[which];
}

static int h_bsv(int idx)
{
    printf("BSV %d\n", idx);
    return bs_buf;
}

static void h_pt(int t)
{
    printf("PT %d\n", t);
}

static void h_play(int id, int flag)
{
    printf("PLAY %d %d\n", id, flag);
}

static int h_rtp(void)
{
    printf("RTP\n");
    return rtp_buf;
}

static const int *h_tev(void)
{
    return tev_buf;
}

static void h_biw(int x, int y, int a)
{
    printf("BIW %d %d %d\n", x, y, a);
}

static void h_gls(const char *s, int x, int y, int al)
{
    printf("GLS %d %d %d %s\n", x, y, al, s);
}

static int h_gad(int id)
{
    printf("GAD %d\n", id);
    return gad_buf;
}

static int h_gpd(int id)
{
    printf("GPD %d\n", id);
    return gpd_buf;
}

static int h_cpr(int x, int y, int rx, int ry, int w, int h)
{
    printf("CPR %d %d %d %d %d %d\n", x, y, rx, ry, w, h);
    return cpr_buf;
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

const unsigned char *openimgs_get(int i, int *w, int *h)
{
    (void)i;
    *w = 0;
    *h = 0;
    return 0;
}

void openimgs_load(const char *assets_root)
{
    (void)assets_root;
}

void audio_play_bgm(void *a, int id)
{
    (void)a;
    (void)id;
}

void audio_play_sfx(void *a, int id)
{
    (void)a;
    (void)id;
}

static int num(void)
{
    return (int)strtol(tok(), 0, 0);
}

int main(void)
{
    BladeInfoEnv env;
    char line[512];
    int i;

    memset(qs_buf, 0, sizeof(qs_buf));
    memset(lvl_buf, 0, sizeof(lvl_buf));
    memset(pts_buf, 0, sizeof(pts_buf));
    memset(sum_buf, 0, sizeof(sum_buf));
    memset(sd_raw, 0, sizeof(sd_raw));
    memset(gpi_buf, 0, sizeof(gpi_buf));
    for (i = 0; i < 6; i++)
        sprintf(bn_buf[i], "BN%d", i);
    for (i = 0; i < 6; i++)
        sprintf(cn_buf[i], "CN%d", i);
    for (i = 0; i < 8; i++)
        sprintf(sk_buf[i], "SKN%d", i);
    for (i = 0; i < 8; i++)
        sprintf(se_buf[i], "SKE%d", i);
    for (i = 0; i < 0x70; i++)
        sprintf(kn_buf[i], "KN%d", i);
    for (i = 0; i < 0x70; i++)
        sprintf(fe_buf[i], "FEX%d", i);
    *(int16_t *)(sd_raw + 0x1a) = 0;
    ui_cell = ui_inner;
    memset(&env, 0, sizeof(env));
    env.select_idx = &si_buf;
    env.select_idx2 = &si2_buf;
    env.select_blade = &sb_buf;
    env.bkey = &bkey_buf;
    env.keycode = &kc_buf;
    env.quickslots = qs_buf;
    env.blade_level = lvl_buf;
    env.blade_points = pts_buf;
    env.summon_data = sum_buf;
    env.skill_data = sd_raw;
    env.add_skill_lvl = asl_buf;
    env.my_skill_lvl = msl_buf;
    env.active_detail = ad_raw;
    env.passive_detail = pd_raw;
    env.skill_korean_name = kn_buf[0];
    env.skill_front_exp = fe_buf[0];
    env.unit_index0 = (const void *const *)&ui_cell;
    env.locale2 = &lb_buf;
    env.blade_name = bn_buf[0];
    env.char_name = cn_buf[0];
    env.blade_skill_name = sk_buf[0];
    env.blade_skill_exp = se_buf[0];
    env.skill_icon_img = icon_arr;
    env.gp_792d4 = (const int32_t *)gpi_buf;
    env.locale = &loc_buf;
    env.cx = &cx_buf;
    env.scrheight = &sh_buf;
    env.tmp_buffer = tmp_buf;
    env.get_blade_data_value = h_bdv;
    env.get_blade_skill_value = h_bsv;
    env.gl_set_font_type = h_ft;
    env.grp_draw_image = h_di;
    env.grp_draw_sub_image = h_si;
    env.grp_set_color = h_sc;
    env.draw_simple_text = h_tx;
    env.draw_thick_string = h_th;
    env.get_localized_string = h_loc;
    env.set_popup_type = h_pt;
    env.play = h_play;
    env.ready_touch_press = h_rtp;
    env.get_touch_event = h_tev;
    env.close_point_to_rect = h_cpr;
    env.draw_button_info_window2 = h_biw;
    env.gl_draw_string = h_gls;
    env.get_active_skill_detail_index = h_gad;
    env.get_passive_skill_detail_index = h_gpd;

    while (fgets(line, sizeof(line), stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (strcmp(c, "si") == 0) {
            si_buf = (uint8_t)num();
        } else if (strcmp(c, "si2") == 0) {
            si2_buf = (uint8_t)num();
        } else if (strcmp(c, "bkey") == 0) {
            bkey_buf = (uint8_t)num();
        } else if (strcmp(c, "kc") == 0) {
            kc_buf = num();
        } else if (strcmp(c, "lv") == 0) {
            int i2 = num();
            int v = num();

            lvl_buf[i2] = (uint8_t)v;
        } else if (strcmp(c, "pt") == 0) {
            int i2 = num();
            int v = num();

            pts_buf[i2 * 4] = (uint8_t)v;
        } else if (strcmp(c, "qs") == 0) {
            int row = num();
            int tipo = num();
            int id = num();

            qs_buf[row * 0xa] = (uint8_t)tipo;
            *(int16_t *)(qs_buf + row * 0xa + 2) = (int16_t)id;
        } else if (strcmp(c, "sum") == 0) {
            int row = num();
            int step = num();
            int skill = num();

            *(int16_t *)(sum_buf + row * 0xa + 2) = (int16_t)step;
            *(int16_t *)(sum_buf + row * 0xa + 8) = (int16_t)skill;
        } else if (strcmp(c, "sd") == 0) {
            sd_buf = num();
            *(int16_t *)(sd_raw + 0x1a) = (int16_t)sd_buf;
        } else if (strcmp(c, "loc") == 0) {
            loc_buf = (uint8_t)num();
        } else if (strcmp(c, "cx") == 0) {
            cx_buf = num();
        } else if (strcmp(c, "sh") == 0) {
            sh_buf = num();
        } else if (strcmp(c, "icon") == 0) {
            int id = num();
            int v = num();

            icon_arr[id] = (const void *)(intptr_t)v;
        } else if (strcmp(c, "gp") == 0) {
            int off = num();
            int v = num();

            *(int32_t *)(gpi_buf + off) = (int32_t)v;
        } else if (strcmp(c, "bd") == 0) {
            int w = num();
            int v = num();

            bd_buf[w] = v;
        } else if (strcmp(c, "bs") == 0) {
            bs_buf = num();
        } else if (strcmp(c, "cpr") == 0) {
            cpr_buf = num();
        } else if (strcmp(c, "rtp") == 0) {
            rtp_buf = num();
        } else if (strcmp(c, "tev") == 0) {
            tev_buf[0] = num();
            tev_buf[1] = num();
        } else if (strcmp(c, "asl") == 0) {
            int i2 = num();

            asl_buf[i2] = (uint8_t)num();
        } else if (strcmp(c, "msl") == 0) {
            int i2 = num();

            msl_buf[i2] = (uint8_t)num();
        } else if (strcmp(c, "skr") == 0) {
            int row = num();
            int off = num();

            *(int16_t *)(sd_raw + row * 0x1a + off) = (int16_t)num();
        } else if (strcmp(c, "ad") == 0) {
            int row = num();
            int off = num();

            *(int16_t *)(ad_raw + row * 0xe + off) = (int16_t)num();
        } else if (strcmp(c, "pd") == 0) {
            int row = num();
            int off = num();

            pd_raw[row * 5 + off] = (uint8_t)num();
        } else if (strcmp(c, "ui") == 0) {
            ui_buf = num();
            *(int16_t *)(ui_inner + 0x90) = (int16_t)ui_buf;
        } else if (strcmp(c, "lb") == 0) {
            lb_buf = (uint8_t)num();
        } else if (strcmp(c, "gad") == 0) {
            gad_buf = num();
        } else if (strcmp(c, "gpd") == 0) {
            gpd_buf = num();
        } else if (strcmp(c, "call") == 0) {
            char w = tok()[0];

            if (w == 'r')
                printf("REG %d\n",
                       blade_info_check_regist_quickslot_skill(&env,
                                                               num()));
            else if (w == 'd')
                blade_info_draw_blade_simple_info(&env);
            else if (w == 'k')
                blade_info_blade_simple_info_key(&env);
            else if (w == 't')
                blade_info_blade_simple_info_touch(&env);
            else if (w == 's') {
                int sx = num();
                int sy = num();

                blade_info_draw_skill_simple_info(&env, sx, sy, num());
            }
        } else if (strcmp(c, "dump") == 0) {
            int j;

            printf("D SB %d SI %d SI2 %d\n", sb_buf, si_buf, si2_buf);
            printf("L");
            for (j = 0; j < 6; j++)
                printf(" %d", (int)(signed char)lvl_buf[j]);
            printf("\nP");
            for (j = 0; j < 6; j++)
                printf(" %d", pts_buf[j * 4]);
            printf("\n");
        }
    }
    return 0;
}
