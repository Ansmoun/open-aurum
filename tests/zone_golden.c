/* Golden de zone.c (setGameStatusGamePlaying @0x4a8c4 + updateGamePlaying
 * modo 0 @0x55718 + teleport @0x2639a + warp-gate @0x26adc).
 * Driver stdin-driven; el test python compara contra un espejo
 * independiente desde el asm (capstone). Los hooks se loguean como letras.
 *
 * Comandos:
 *   cur/next/paso/mode/tick/tmpel <v>     estado de la maquina
 *   aux/b74b/b74a/b11f05/b10fb20/b10fddc/b10fee0/b106731/b106738/b10fdcc <v>
 *   p110a12/p106739/budgetalt <v>
 *   w11c3fc/w11c41c/p106734/p110a34/pcaseb/p110f03/p10fdc8 <v>
 *   s10698c/p106744/p110a1c/p110a1a/p110a18 <v>
 *   p875c <v>  budget <v>  gate/wmap/wpx/wpy <v>  uid/upx/upy <v>  intro <v>
 *   gr0/gr24/gflag/cus/ust/uac <v>        estado de granadas/can-use-skill/lider
 *   rready/rrand/rhave/r49/r46/r34 <v>    retornos scripted de hooks
 *   status <p>            zone_set_game_status(p)
 *   tele <map> <x> <y>    zone_teleport
 *   warp                  zone_warp_gate
 *   step [n]              zone_step xN (1 por defecto)
 *   rg                    zone_reset_grenade @0x4b9d8
 *   scus <id>             zone_set_can_use_skill_map @0x4f3e0
 *   cotp/cpto <v>         imprime "O <resultado>"
 *   dump                  estado canonico + log de hooks (resetea el log)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

static short v_cur, v_next;
static unsigned char v_paso, v_mode, v_tmpel;
static int v_tick;
static unsigned char v_aux, v_b74b, v_b74a, v_b11f05, v_b10fb20, v_b10fddc;
static unsigned char v_b10fee0, v_b106731, v_b106738, v_b10fdcc;
static unsigned char v_p110a12, v_p106739, v_budgetalt;
static int v_w11c3fc, v_w11c41c, v_p106734, v_p110a34, v_pcaseb;
static int v_p110f03, v_p10fdc8;
static short v_s10698c, v_p106744, v_p110a1c, v_p110a1a, v_p110a18;
static signed char v_p875c;
static unsigned int v_budget;
static unsigned char v_gate;
static short v_wmap, v_wpx, v_wpy;
static unsigned char v_intro;
static int r_ready, r_rand, r_have, r_49, r_46, r_34;
static unsigned char unit[0x100];
static void *leader_ptr;
static short md[0x100 * 0x24 / 2];
static unsigned char v_gren[0x40], v_gflag, v_cus;
static ZoneEnv env;

static char logbuf[64][64];
static int nlog;

static void lg(const char *fmt, int a, int b, int c, int d)
{
    snprintf(logbuf[nlog++ % 64], sizeof logbuf[0], fmt, a, b, c, d);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static int argi(void)
{
    char *t = tok();
    return t ? (int)strtol(t, 0, 0) : 0;
}

static void h_no(struct ZoneEnv *z) { (void)z; lg("c", 0, 0, 0, 0); }
static int h_ready(struct ZoneEnv *z) { (void)z; lg("g", 0, 0, 0, 0); return r_ready; }
static void h_new(struct ZoneEnv *z) { (void)z; lg("n", 0, 0, 0, 0); }
static void h_ld(struct ZoneEnv *z, int a) { (void)z; lg("d %d", a, 0, 0, 0); }
static void h_free(struct ZoneEnv *z) { (void)z; lg("f", 0, 0, 0, 0); }
static void h_cdi(struct ZoneEnv *z) { (void)z; lg("i", 0, 0, 0, 0); }
static void h_cfau(struct ZoneEnv *z, int f) { (void)z; lg("u %d", f, 0, 0, 0); }
static void h_cmt(struct ZoneEnv *z, void *b) { (void)z; lg("t %d", b != 0, 0, 0, 0); }
static void h_lm(struct ZoneEnv *z, void *b, int m, int f)
{
    (void)z; (void)b; lg("L %d %d", m, f, 0, 0);
}
static void h_lt(struct ZoneEnv *z, void *b) { (void)z; lg("T %d", b != 0, 0, 0, 0); }
static void h_lgp(struct ZoneEnv *z) { (void)z; lg("P", 0, 0, 0, 0); }
static void h_lo(struct ZoneEnv *z, void *b) { (void)z; lg("O %d", b != 0, 0, 0, 0); }
static void h_egc(struct ZoneEnv *z, void *b) { (void)z; lg("E %d", b != 0, 0, 0, 0); }
static void h_lfe(struct ZoneEnv *z, void *b) { (void)z; lg("F %d", b != 0, 0, 0, 0); }
static void h_saup(struct ZoneEnv *z, void *b) { (void)z; lg("A %d", b != 0, 0, 0, 0); }
static void h_cam(struct ZoneEnv *z, void *b, int a, int bb, int c, int s)
{
    (void)z; (void)b; lg("C %d %d %d %d", a, bb, c, s);
}
static void h_ucam(struct ZoneEnv *z, void *b) { (void)z; lg("U %d", b != 0, 0, 0, 0); }
static void h_cz(struct ZoneEnv *z) { (void)z; lg("Z", 0, 0, 0, 0); }
static int h_rand(struct ZoneEnv *z, int n) { (void)z; lg("r %d", n, 0, 0, 0); return r_rand; }
static void h_put(struct ZoneEnv *z, int a, int b, int c, int d)
{
    (void)z; lg("p %d %d %d %d", a, b, c, d);
}
static int h_have(struct ZoneEnv *z) { (void)z; lg("h", 0, 0, 0, 0); return r_have; }
static void h_run(struct ZoneEnv *z) { (void)z; lg("R", 0, 0, 0, 0); }
static void h_qec(struct ZoneEnv *z, void *c) { (void)z; lg("q %d", c != 0, 0, 0, 0); }
static void h_mm(struct ZoneEnv *z, int f) { (void)z; lg("m %d", f, 0, 0, 0); }
static void h_dlg(struct ZoneEnv *z, int o) { (void)z; lg("D %d", o, 0, 0, 0); }
static void h_6(struct ZoneEnv *z) { (void)z; lg("6", 0, 0, 0, 0); }
static void h_cmfs(struct ZoneEnv *z) { (void)z; lg("S", 0, 0, 0, 0); }
static void h_party(struct ZoneEnv *z) { (void)z; lg("W", 0, 0, 0, 0); }
static void h_al(struct ZoneEnv *z) { (void)z; lg("x", 0, 0, 0, 0); }
static int h_49(struct ZoneEnv *z) { (void)z; lg("9", 0, 0, 0, 0); return r_49; }
static void h_alert(struct ZoneEnv *z, int a, int b) { (void)z; lg("a %d %d", a, b, 0, 0); }
static unsigned char *h_50(struct ZoneEnv *z) { (void)z; lg("b", 0, 0, 0, 0); return &v_intro; }
static void h_sps(struct ZoneEnv *z, int v) { (void)z; lg("y %d", v, 0, 0, 0); }
static void h_sept(struct ZoneEnv *z, int t) { (void)z; lg("e %d", t, 0, 0, 0); }
static int h_46(struct ZoneEnv *z, int u, int f)
{
    (void)z; lg("4 %d %d", u, f, 0, 0);
    return r_46;
}
static void h_1ad(struct ZoneEnv *z, int a, int b, int c)
{
    (void)z; lg("X %d %d %d", a, b, c, 0);
}
static void h_drop(struct ZoneEnv *z, void *b, int tx, int ty, int u, int f)
{
    (void)z; (void)b; lg("o %d %d %d %d", tx, ty, u, f);
}
static void h_58(struct ZoneEnv *z, int a, int b) { (void)z; lg("5 %d %d", a, b, 0, 0); }
static int h_34(struct ZoneEnv *z) { (void)z; lg("3", 0, 0, 0, 0); return r_34; }
static void h_4c(struct ZoneEnv *z, int a) { (void)z; lg("7 %d", a, 0, 0, 0); }
static void h_494(struct ZoneEnv *z) { (void)z; lg("8", 0, 0, 0, 0); }
static void h_58a(struct ZoneEnv *z, int a, int b) { (void)z; lg("v %d %d", a, b, 0, 0); }
static void h_48(struct ZoneEnv *z, int a, int b) { (void)z; lg("w %d %d", a, b, 0, 0); }
static void h_bgm(struct ZoneEnv *z) { (void)z; lg("B", 0, 0, 0, 0); }
static void h_stop(struct ZoneEnv *z) { (void)z; lg("s", 0, 0, 0, 0); }
static void h_font(struct ZoneEnv *z) { (void)z; lg("j", 0, 0, 0, 0); }
static void h_4a(struct ZoneEnv *z) { (void)z; lg("K", 0, 0, 0, 0); }
static void h_grs(struct ZoneEnv *z, int v) { (void)z; lg("Y %d", v, 0, 0, 0); }
static void h_70(struct ZoneEnv *z, int w, int s) { (void)z; lg("J %d %d", w, s, 0, 0); }
static void h_def(struct ZoneEnv *z, int p) { (void)z; lg("M %d", p, 0, 0, 0); }
static void h_mode(struct ZoneEnv *z, int m) { (void)z; lg("N %d", m, 0, 0, 0); }
static int h_uid(void *u) { return *(unsigned char *)u; }
static void h_gpos(void *u, int *px, int *py)
{
    *px = *(const short *)((const unsigned char *)u + 0x92);
    *py = *(const short *)((const unsigned char *)u + 0x94);
}
static void h_spos(void *u, int px, int py)
{
    *(short *)((unsigned char *)u + 0x92) = (short)px;
    *(short *)((unsigned char *)u + 0x94) = (short)py;
}
static void h_rup(struct ZoneEnv *z, void *b, int tx, int ty, int u)
{
    (void)z; (void)b; lg("V %d %d %d", tx, ty, u, 0);
}

static void env_init(void)
{
    memset(&env, 0, sizeof env);
    env.cur = &v_cur;
    env.next = &v_next;
    env.paso = &v_paso;
    env.mode = &v_mode;
    env.tick = &v_tick;
    env.tmp_element = &v_tmpel;
    env.map_data = md;
    env.board = (void *)0x1;
    env.leader_ref = &leader_ptr;
    env.load_data_arg = (const signed char *)&v_intro;
    env.cam_side = (const signed char *)&unit[0];
    env.status_aux = &v_aux;
    env.b_74b = &v_b74b;
    env.b_74a = &v_b74a;
    env.b_11f05 = &v_b11f05;
    env.w_11c3fc = &v_w11c3fc;
    env.b_10fb20 = &v_b10fb20;
    env.w_11c41c = &v_w11c41c;
    env.b_10fddc = &v_b10fddc;
    env.p_10fdc8 = &v_p10fdc8;
    env.p_110a34 = &v_p110a34;
    env.p_case_b = &v_pcaseb;
    env.p_case_c = &v_b10fdcc;
    env.b_10fdcc = &v_b10fdcc;
    env.s_10698c = &v_s10698c;
    env.b_10fee0 = &v_b10fee0;
    env.b_106731 = &v_b106731;
    env.frame_budget = &v_budget;
    env.budget_alt = &v_budgetalt;
    env.p_110a16 = &v_p106744;   /* REWIRE u264: storage comun con rayapp (0x110a16) */
    env.p_110a1c = &v_p110a1c;
    env.p_110a12 = &v_p110a12;
    env.p_110a1a = &v_p110a1a;
    env.p_110a18 = &v_p110a18;
    env.p_106739 = &v_p106739;
    env.p_106738 = &v_b106738;
    env.p_110f03 = &v_p110f03;
    env.p_106734 = &v_p106734;
    env.p_b875c = &v_p875c;
    env.warp_gate = &v_gate;
    env.warp_map = &v_wmap;
    env.warp_px = &v_wpx;
    env.warp_py = &v_wpy;
    env.grenade_arr = v_gren;
    env.grenade_flag = &v_gflag;
    env.can_use_skill = &v_cus;

    env.hooks.clear_all_ui_effects = h_no;
    env.hooks.get_game_ready_status = h_ready;
    env.hooks.set_new_unit_and_item = h_new;
    env.hooks.load_data = h_ld;
    env.hooks.free_object = h_free;
    env.hooks.clear_drop_item = h_cdi;
    env.hooks.clear_field_all_unit = h_cfau;
    env.hooks.clear_map_tile = h_cmt;
    env.hooks.load_map = h_lm;
    env.hooks.load_tile = h_lt;
    env.hooks.load_game_playing_imgs = h_lgp;
    env.hooks.load_object = h_lo;
    env.hooks.event_gate_check = h_egc;
    env.hooks.load_field_enemy = h_lfe;
    env.hooks.set_all_unit_position = h_saup;
    env.hooks.set_camera = h_cam;
    env.hooks.update_camera = h_ucam;
    env.hooks.on_cur_zero = h_cz;
    env.hooks.get_random = h_rand;
    env.hooks.put_event = h_put;
    env.hooks.check_have_event = h_have;
    env.hooks.run_event = h_run;
    env.hooks.quest_emoticon_check = h_qec;
    env.hooks.create_detail_mini_map = h_mm;
    env.hooks.dialog_table_init = h_dlg;
    env.hooks.fn_6aeb4 = h_6;
    env.hooks.check_more_field_spawn = h_cmfs;
    env.hooks.case7_party = h_party;
    env.hooks.check_auto_loot_item = h_al;
    env.hooks.fn_49f5c = h_49;
    env.hooks.put_new_alert = h_alert;
    env.hooks.fn_50d90 = h_50;
    env.hooks.set_game_play_status = h_sps;
    env.hooks.start_event_play_time = h_sept;
    env.hooks.fn_46df8 = h_46;
    env.hooks.fn_1ad7c = h_1ad;
    env.hooks.drop_unit = h_drop;
    env.hooks.fn_58df0 = h_58;
    env.hooks.fn_34614 = h_34;
    env.hooks.fn_4cfb8 = h_4c;
    env.hooks.fn_494b4 = h_494;
    env.hooks.fn_58a20 = h_58a;
    env.hooks.fn_48ff8 = h_48;
    env.hooks.bgm_stop_music = h_bgm;
    env.hooks.stop = h_stop;
    env.hooks.gl_set_font_type = h_font;
    env.hooks.fn_4a77c = h_4a;
    env.hooks.set_game_ready_status = h_grs;
    env.hooks.fn_70280 = h_70;
    env.hooks.on_status_default = h_def;
    env.hooks.on_mode = h_mode;
    env.hooks.unit_id = h_uid;
    env.hooks.unit_get_pos = h_gpos;
    env.hooks.unit_set_pos = h_spos;
    env.hooks.remove_unit_position = h_rup;
}

static void set_var(const char *name, int v)
{
    if (!strcmp(name, "cur")) v_cur = (short)v;
    else if (!strcmp(name, "next")) v_next = (short)v;
    else if (!strcmp(name, "paso")) v_paso = (unsigned char)v;
    else if (!strcmp(name, "mode")) v_mode = (unsigned char)v;
    else if (!strcmp(name, "tick")) v_tick = v;
    else if (!strcmp(name, "tmpel")) v_tmpel = (unsigned char)v;
    else if (!strcmp(name, "aux")) v_aux = (unsigned char)v;
    else if (!strcmp(name, "b74b")) v_b74b = (unsigned char)v;
    else if (!strcmp(name, "b74a")) v_b74a = (unsigned char)v;
    else if (!strcmp(name, "b11f05")) v_b11f05 = (unsigned char)v;
    else if (!strcmp(name, "b10fb20")) v_b10fb20 = (unsigned char)v;
    else if (!strcmp(name, "b10fddc")) v_b10fddc = (unsigned char)v;
    else if (!strcmp(name, "b10fee0")) v_b10fee0 = (unsigned char)v;
    else if (!strcmp(name, "b106731")) v_b106731 = (unsigned char)v;
    else if (!strcmp(name, "b106738")) v_b106738 = (unsigned char)v;
    else if (!strcmp(name, "b10fdcc")) v_b10fdcc = (unsigned char)v;
    else if (!strcmp(name, "p110a12")) v_p110a12 = (unsigned char)v;
    else if (!strcmp(name, "p106739")) v_p106739 = (unsigned char)v;
    else if (!strcmp(name, "budgetalt")) v_budgetalt = (unsigned char)v;
    else if (!strcmp(name, "w11c3fc")) v_w11c3fc = v;
    else if (!strcmp(name, "w11c41c")) v_w11c41c = v;
    else if (!strcmp(name, "p106734")) v_p106734 = v;
    else if (!strcmp(name, "p110a34")) v_p110a34 = v;
    else if (!strcmp(name, "pcaseb")) v_pcaseb = v;
    else if (!strcmp(name, "p110f03")) v_p110f03 = v;
    else if (!strcmp(name, "p10fdc8")) v_p10fdc8 = v;
    else if (!strcmp(name, "s10698c")) v_s10698c = (short)v;
    else if (!strcmp(name, "p106744")) v_p106744 = (short)v;
    else if (!strcmp(name, "p110a1c")) v_p110a1c = (short)v;
    else if (!strcmp(name, "p110a1a")) v_p110a1a = (short)v;
    else if (!strcmp(name, "p110a18")) v_p110a18 = (short)v;
    else if (!strcmp(name, "p875c")) v_p875c = (signed char)v;
    else if (!strcmp(name, "budget")) v_budget = (unsigned int)v;
    else if (!strcmp(name, "gate")) v_gate = (unsigned char)v;
    else if (!strcmp(name, "wmap")) v_wmap = (short)v;
    else if (!strcmp(name, "wpx")) v_wpx = (short)v;
    else if (!strcmp(name, "wpy")) v_wpy = (short)v;
    else if (!strcmp(name, "uid")) unit[0] = (unsigned char)v;
    else if (!strcmp(name, "upx")) *(short *)(unit + 0x92) = (short)v;
    else if (!strcmp(name, "upy")) *(short *)(unit + 0x94) = (short)v;
    else if (!strcmp(name, "intro")) v_intro = (unsigned char)v;
    else if (!strcmp(name, "gr0")) v_gren[0] = (unsigned char)v;
    else if (!strcmp(name, "gr24")) v_gren[0x24] = (unsigned char)v;
    else if (!strcmp(name, "gflag")) v_gflag = (unsigned char)v;
    else if (!strcmp(name, "cus")) v_cus = (unsigned char)v;
    else if (!strcmp(name, "ust")) unit[0x96] = (unsigned char)v;
    else if (!strcmp(name, "uac")) *(unsigned short *)(unit + 0xac) = (unsigned short)v;
    else if (!strcmp(name, "rready")) r_ready = v;
    else if (!strcmp(name, "rrand")) r_rand = v;
    else if (!strcmp(name, "rhave")) r_have = v;
    else if (!strcmp(name, "r49")) r_49 = v;
    else if (!strcmp(name, "r46")) r_46 = v;
    else if (!strcmp(name, "r34")) r_34 = v;
}

static void dump(void)
{
    int i;
    printf("S %d %d %d %d %d %d\n", v_cur, v_next, v_paso, v_mode, v_tick,
           v_tmpel);
    printf("X %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d "
           "%d %d %d %d %d %d %u %d %d %d %d %d %d %d %d %d\n",
           v_aux, v_b74b, v_b74a, v_b11f05, v_b10fb20, v_b10fddc, v_b10fee0,
           v_b106731, v_b106738, v_b10fdcc, v_p110a12, v_p106739, v_budgetalt,
           v_w11c3fc, v_w11c41c, v_p106734, v_p110a34, v_pcaseb, v_p110f03,
           v_p10fdc8, v_s10698c, v_p106744, v_p110a1c, v_p110a1a, v_p110a18,
           v_p875c, v_budget, (int)v_budgetalt, v_gate, v_wmap, v_wpx, v_wpy,
           unit[0], *(short *)(unit + 0x92), *(short *)(unit + 0x94), v_intro);
    printf("R %d %d %d %d %d %d\n", v_gren[0], v_gren[0x24], v_gflag, v_cus,
           unit[0x96], *(unsigned short *)(unit + 0xac));
    for (i = 0; i < nlog && i < 64; i++)
        printf("%s\n", logbuf[i]);
    nlog = 0;
}

int main(void)
{
    char line[256];

    memset(unit, 0, sizeof unit);
    leader_ptr = unit;
    env_init();

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");
        if (!t)
            continue;
        if (!strcmp(t, "md")) {
            int idx = argi(), off = argi();
            md[idx * 0x24 / 2 + off / 2] = (short)argi();
        } else if (!strcmp(t, "status")) {
            zone_set_game_status(&env, argi());
        } else if (!strcmp(t, "tele")) {
            int m = argi(), x = argi(), y = argi();
            zone_teleport(&env, m, x, y);
        } else if (!strcmp(t, "warp")) {
            zone_warp_gate(&env);
        } else if (!strcmp(t, "step")) {
            char *n = tok();
            int cnt = n ? atoi(n) : 1;
            for (int i = 0; i < cnt; i++)
                zone_step(&env);
        } else if (!strcmp(t, "cotp")) {
            printf("O %d\n", zone_cotp(argi()));
        } else if (!strcmp(t, "cpto")) {
            printf("O %d\n", zone_cpto(argi()));
        } else if (!strcmp(t, "rg")) {
            zone_reset_grenade(&env);
        } else if (!strcmp(t, "scus")) {
            zone_set_can_use_skill_map(&env, argi());
        } else if (!strcmp(t, "dump")) {
            dump();
        } else {
            int v = argi();
            set_var(t, v);
        }
    }
    return 0;
}
