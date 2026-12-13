/* Golden de popup.c (cluster de popups). Driver stdin-driven: el test
 * python compara contra un espejo independiente desde el asm (capstone
 * 0x277bc..0x2785c, 0x29e14..0x29e96, 0x2b334..0x2b394, 0x4b440..0x4b482).
 *
 * Comandos:
 *   screen <a> <b>     screen_a / screen_b (H / V, doubles indirecciones)
 *   ht <i> <v>         height_table[i] = v (4 bytes, tipos 0x17..0x1a)
 *   pos <n>            popup_set_pos(n)
 *   type <n>           popup_set_type(n)
 *   info <p2> <p4> <p5> <type> <t1|--> <t2|-->   popup_set_info
 *   next <v>           popup_set_next_step_type(v) @0x277d8
 *   proc <v>           popup_set_processing_type(v) @0x27c10
 *   flag <v>           draw_flag byte (0x1066f8)
 *   keyv <v>           key global int (0x1066f4)
 *   toast <v>          toast timer s16 (0x110afe)
 *   nalert <v>         valor de retorno scriptado de nextAlert()
 *   key                popup_event_key()
 *   dump               T / N / A (14 ints de AREA) / I / C (log de hooks)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "popup.h"

/* Buffer combinado: info = base+0x40 para que el next-step byte
 * (env->info[-0x40] = 0x10eb0c = 0x10eb4c-0x40) quede en base[0]. */
static unsigned char base[0x40 + 0x300];
static unsigned char area[0x40];
static unsigned char clr1[0x18];
static unsigned char clr2[0x24];
static unsigned char procbyte;
static int type_g;
static unsigned char byte_11c3fa;
static int scr_a, scr_b;
static unsigned char ht[4];
static unsigned char drawflag;
static int keyg;
static unsigned short toast;

static int cb_btn_v, cb_btn_n, cb_draw_v, cb_draw_n, cb_dead_n;
static int cb_strln_len, cb_strln_w, cb_strln_n;
static int cb_ncnt_n, cb_nidx_v, cb_nidx_n;
static int cb_gp_v, cb_gp_n;
static int na_ret, na_n;

static void h_btn(int v) { cb_btn_v = v; cb_btn_n++; }
static void h_draw(int v) { cb_draw_v = v; cb_draw_n++; }
static void h_dead(void) { cb_dead_n++; }
static void h_strln(const char *t, int w)
{
    cb_strln_len = (int)strlen(t);
    cb_strln_w = w;
    cb_strln_n++;
}
static void h_ncnt(void) { cb_ncnt_n++; }
static void h_nidx(int v) { cb_nidx_v = v; cb_nidx_n++; }
static int h_na(void) { na_n++; return na_ret; }
static void h_gp(int v) { cb_gp_v = v; cb_gp_n++; }

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

int main(void)
{
    char line[2048];
    PopupEnv env;

    memset(base, 0, sizeof base);
    memset(area, 0, sizeof area);
    env.area = area;
    env.info = base + 0x40;
    env.type_global = &type_g;
    env.byte_11c3fa = &byte_11c3fa;
    env.screen_a = &scr_a;
    env.screen_b = &scr_b;
    env.height_table = ht;
    env.draw_flag = &drawflag;
    env.key_global = &keyg;
    env.toast_timer = &toast;
    env.set_button_info_index = h_btn;
    env.set_draw_item_info_start_y = h_draw;
    env.set_dead_server_time = h_dead;
    env.check_string_line_num = h_strln;
    env.set_notice_total_line_count = h_ncnt;
    env.set_notice_index = h_nidx;
    env.next_alert = h_na;
    env.set_game_status_game_playing = h_gp;
    env.clr_10eac0 = clr1;
    env.clr_10ea9c = clr2;
    env.proc_type = &procbyte;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");
        if (!t)
            continue;
        if (!strcmp(t, "screen")) {
            scr_a = (int)strtol(tok(), 0, 0);
            scr_b = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "ht")) {
            int i = atoi(tok());
            int v = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 4)
                ht[i] = (unsigned char)v;
        } else if (!strcmp(t, "pos")) {
            popup_set_pos(&env, (int)strtol(tok(), 0, 0));
        } else if (!strcmp(t, "type")) {
            popup_set_type(&env, (int)strtol(tok(), 0, 0));
        } else if (!strcmp(t, "info")) {
            int p2 = (int)strtol(tok(), 0, 0);
            int p4 = (int)strtol(tok(), 0, 0);
            int p5 = (int)strtol(tok(), 0, 0);
            int ty = (int)strtol(tok(), 0, 0);
            char *s1 = tok();
            char *s2 = tok();
            popup_set_info(&env,
                           s1 && !strcmp(s1, "--") ? 0 : s1, p2,
                           s2 && !strcmp(s2, "--") ? 0 : s2, p4,
                           (short)p5, ty);
        } else if (!strcmp(t, "next")) {
            popup_set_next_step_type(&env, (int)strtol(tok(), 0, 0));
        } else if (!strcmp(t, "gettype")) {
            printf("GPT %d\n", popup_get_type(&env));
        } else if (!strcmp(t, "getnext")) {
            printf("GPN %d\n", popup_get_next_step_type(&env));
        } else if (!strcmp(t, "flag")) {
            drawflag = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "keyv")) {
            keyg = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "toast")) {
            toast = (unsigned short)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "nalert")) {
            na_ret = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "key")) {
            popup_event_key(&env);
        } else if (!strcmp(t, "clr")) {
            int w = atoi(tok());
            int i = atoi(tok());
            int v = (int)strtol(tok(), 0, 0);
            if (w == 1 && i >= 0 && i < 0x18)
                clr1[i] = (unsigned char)v;
            if (w == 2 && i >= 0 && i < 0x24)
                clr2[i] = (unsigned char)v;
        } else if (!strcmp(t, "proc")) {
            popup_set_processing_type(&env, (int)strtol(tok(), 0, 0));
        } else if (!strcmp(t, "procv")) {
            procbyte = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "init")) {
            popup_init_info(&env);
        } else if (!strcmp(t, "dump")) {
            int i;
            printf("T %d\n", type_g);
            printf("N %d\n", (int)(signed char)base[0]);
            printf("A");
            for (i = 0; i < 14; i++) {
                int v;
                memcpy(&v, area + i * 4, 4);
                printf(" %d", v);
            }
            printf("\n");
            printf("I p2=%d t1=%s p4=%d t2=%s p5=%d\n",
                   *(int *)(base + 0x40), (char *)base + 0x44,
                   *(int *)(base + 0x40 + 0x84), (char *)base + 0x40 + 0x88,
                   (short)(base[0x40 + 0x288] | (base[0x40 + 0x289] << 8)));
            printf("C btn=%d,%d draw=%d,%d dead=%d strln=%d,%d,%d"
                   " ncnt=%d nidx=%d,%d gp=%d,%d na=%d,%d b=%d\n",
                   cb_btn_v, cb_btn_n, cb_draw_v, cb_draw_n, cb_dead_n,
                   cb_strln_len, cb_strln_w, cb_strln_n,
                   cb_ncnt_n, cb_nidx_v, cb_nidx_n,
                   cb_gp_v, cb_gp_n, na_ret, na_n, byte_11c3fa);
            {
                int z1 = 0, z2 = 0;
                for (i = 0; i < 0x18; i++)
                    z1 += (clr1[i] != 0);
                for (i = 0; i < 0x24; i++)
                    z2 += (clr2[i] != 0);
                printf("Z %d %d\n", z1, z2);
            }
            printf("P %d\n", procbyte);
        }
    }
    return 0;
}
