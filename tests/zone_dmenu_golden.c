/* Golden de DUNGEONS ESPECIALES (u-BM5.78): drawPowerDungeonMenu
 * @0x403c4 + drawSetDungeonMenu @0x40254 + powerDungeonMenuTouch
 * @0x4000c + setDungeonMenuTouch @0x400e0 + saveUseFreePowerDungeon
 * @0x49fd8 + freePigDungeonInfo @0x261dc. Los hooks solo producen
 * efectos (retornos/estado); el log de tokens vive en el campo log de
 * la struct (rellenado por el port en orden de llamada) y el espejo
 * Python (zone_dmenu_test.py) replica el ASM insn a insn y compara.
 * Uso: zone_dmenu_golden <caso> [args]
 *   power | setd          -> draws (CX=500, CY=300)
 *   touch <rtp> <t0> <t4> <a3d> <a3c> <hit> -> touch común (power y
 *                           set, gemelas); hit=1 fuerza isTouchInBox
 *                           del rect OK, hit=2 rect cierre, hit=0
 *                           ninguno
 *   saveuse               -> copia 12B current_time -> free_ticket
 *   freepig               -> restaura mapId/pos/flags
 * Datos sinteticos: SCRWIDTH=480; loc: KEY_STR_60 -> "P%d",
 * KEY_STR_1540 -> "K1540"; current_time {111,222,333}.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

static ZoneDungeonMenu D;
static int T[2];
static int CT[3] = {111, 222, 333};
static int FT[4] = {-1, -1, -1, -1};
static unsigned short MAPDST = 0xbeef;
static unsigned short MAPSRC = 0x1234;
static unsigned char HERO[0x100];
static unsigned short POSX = 0x5a5a;
static unsigned short POSY = 0x6b6b;
static unsigned short PIG = 7;
static unsigned short QUEST[0x200];
static unsigned short LAST = 0x1111;
static int HIT_MODE;
static int RTP;

static void h_dark(ZoneDungeonMenu *d)
{
    (void)d;
}

static void h_uibox(ZoneDungeonMenu *d, int x, int y, int w, int h,
                    int a, int b)
{
    (void)d; (void)x; (void)y; (void)w; (void)h; (void)a; (void)b;
}

static void h_color(ZoneDungeonMenu *d, int c)
{
    (void)d; (void)c;
}

static void h_font(ZoneDungeonMenu *d, int v)
{
    (void)d; (void)v;
}

static void h_dstr(ZoneDungeonMenu *d, const char *s, int x, int y,
                   int f)
{
    (void)d; (void)s; (void)x; (void)y; (void)f;
}

static void h_dtext(ZoneDungeonMenu *d, const char *t, int x, int y,
                    int w, int m, int f, int color)
{
    (void)d; (void)t; (void)x; (void)y; (void)w; (void)m; (void)f;
    (void)color;
}

static void h_gdb(ZoneDungeonMenu *d, int x, int y, int w, int h,
                  int a, int b)
{
    (void)d; (void)x; (void)y; (void)w; (void)h; (void)a; (void)b;
}

static void h_wbox(ZoneDungeonMenu *d, int x, int y, int w, int a,
                   int b)
{
    (void)d; (void)x; (void)y; (void)w; (void)a; (void)b;
}

static void h_cancel(ZoneDungeonMenu *d)
{
    (void)d;
}

static void h_popup(ZoneDungeonMenu *d, int a, int b, const char *txt,
                    int color, int c, int e)
{
    (void)d; (void)a; (void)b; (void)txt; (void)color; (void)c;
    (void)e;
}

static void h_sps(ZoneDungeonMenu *d, int v)
{
    (void)d; (void)v;
}

static void h_sgs(ZoneDungeonMenu *d, int v)
{
    (void)d; (void)v;
}

static void h_play(ZoneDungeonMenu *d, int id, int flag)
{
    (void)d; (void)id; (void)flag;
}

static void h_eept(ZoneDungeonMenu *d)
{
    (void)d;
}

static void h_sgm(ZoneDungeonMenu *d, int v)
{
    (void)d; (void)v;
}

static const char *h_gls(ZoneDungeonMenu *d, const char *key)
{
    (void)d;
    if (strcmp(key, "KEY_STR_60") == 0)
        return "P%d";
    if (strcmp(key, "KEY_STR_1540") == 0)
        return "K1540";
    return "LOCFALLBACK";
}

static const int *h_touch(ZoneDungeonMenu *d)
{
    (void)d;
    return T;
}

static int h_rtp(ZoneDungeonMenu *d)
{
    (void)d;
    return RTP;
}

static int h_inbox(ZoneDungeonMenu *d, int tx, int ty, int x, int y,
                   int w, int h)
{
    (void)d;
    (void)tx;
    (void)ty;
    (void)x;
    (void)y;
    (void)h;
    if (HIT_MODE == 1 && w == 0xc8)
        return 1;
    if (HIT_MODE == 2 && w == 0x1f)
        return 1;
    return 0;
}

static void h_gettime(ZoneDungeonMenu *d)
{
    (void)d;
}

static void h_save(ZoneDungeonMenu *d)
{
    (void)d;
}

static void h_rqd(ZoneDungeonMenu *d, int arg)
{
    (void)d;
    (void)arg;
}

static void h_sus(ZoneDungeonMenu *d, void *hero, int flag)
{
    (void)d;
    (void)hero;
    (void)flag;
}

static ZoneDungeonMenu *setup(void)
{
    memset(&D, 0, sizeof D);
    D.screen_a = 500;
    D.screen_b = 300;
    D.scrwidth = 480;
    D.tmp_10675c = malloc(256);
    D.tmp_10675c[0] = 0;
    D.g_10ea3d = malloc(1);
    D.g_10ea3c = malloc(1);
    D.key_str_242 = "KEY_STR_242";
    D.key_str_58 = "KEY_STR_58";
    D.key_str_59 = "KEY_STR_59";
    D.key_str_2046 = "KEY_STR_2046";
    D.key_str_2047 = "KEY_STR_2047";
    D.key_str_2048 = "KEY_STR_2048";
    D.key_str_60 = "KEY_STR_60";
    D.key_str_1540 = "KEY_STR_1540";
    D.fmt_s_d = "%s: %d";
    D.key_str_61 = "KEY_STR_61";
    D.key_str_62 = "KEY_STR_62";
    D.key_str_63 = "KEY_STR_63";
    D.draw_dark_background = h_dark;
    D.draw_game_ui_box = h_uibox;
    D.grp_set_color = h_color;
    D.gl_set_font_type = h_font;
    D.gl_draw_string = h_dstr;
    D.draw_simple_text = h_dtext;
    D.grp_draw_box = h_gdb;
    D.draw_game_ui_width_box = h_wbox;
    D.get_localized_string = h_gls;
    D.draw_cancel_button = h_cancel;
    D.get_touch_event = h_touch;
    D.ready_touch_press = h_rtp;
    D.is_touch_in_box = h_inbox;
    D.set_popup_info = h_popup;
    D.set_game_play_status = h_sps;
    D.set_game_status_game_playing = h_sgs;
    D.play = h_play;
    D.current_time = CT;
    D.free_ticket = FT;
    D.get_current_time = h_gettime;
    D.save_joypad_2_file = h_save;
    D.map_id_dst = &MAPDST;
    D.map_id_src = &MAPSRC;
    D.hero = HERO;
    D.pos_x_src = &POSX;
    D.pos_y_src = &POSY;
    D.set_unit_status = h_sus;
    D.pig_map_status = &PIG;
    D.quest_data = QUEST;
    D.last_asked_quest = &LAST;
    D.remove_quest_receive_data = h_rqd;
    D.end_even_play_time = h_eept;
    D.set_game_status_game_menu = h_sgm;
    return &D;
}

int main(int argc, char **argv)
{
    ZoneDungeonMenu *d;

    if (argc < 2)
        return 2;
    d = setup();
    if (strcmp(argv[1], "power") == 0) {
        *((signed char *)(void *)d->g_10ea3d) = 3;
        *((signed char *)(void *)d->g_10ea3c) = -4;
        zone_dungeon_menu_draw_power(d);
    } else if (strcmp(argv[1], "setd") == 0) {
        *((signed char *)(void *)d->g_10ea3d) = 3;
        *((signed char *)(void *)d->g_10ea3c) = -4;
        zone_dungeon_menu_draw_set(d);
    } else if (strcmp(argv[1], "touch") == 0 && argc >= 8) {
        RTP = atoi(argv[2]);
        T[0] = atoi(argv[3]);
        T[1] = atoi(argv[4]);
        *((signed char *)(void *)d->g_10ea3d) = (signed char)strtol(argv[5], 0, 0);
        *((signed char *)(void *)d->g_10ea3c) = (signed char)strtol(argv[6], 0, 0);
        HIT_MODE = atoi(argv[7]);
        zone_dungeon_menu_touch_power(d);
        zone_dungeon_menu_touch_set(d);
    } else if (strcmp(argv[1], "saveuse") == 0) {
        zone_dungeon_menu_save_use_free(d);
        printf("ft=%d,%d,%d,%d\n", FT[0], FT[1], FT[2], FT[3]);
    } else if (strcmp(argv[1], "freepig") == 0) {
        QUEST[0xa5] = 0x7777;
        zone_dungeon_menu_free_pig(d);
        printf("st=%d,%d,%d,%d,%d,%d\n", MAPDST,
               (int)*(unsigned short *)(HERO + 0x92),
               (int)*(unsigned short *)(HERO + 0x94), PIG,
               QUEST[0xa5], LAST);
    } else {
        return 2;
    }
    printf("inv=%s\n", D.log);
    return 0;
}
