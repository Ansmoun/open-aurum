/* Golden de bladeSimpleInfoKey @0x32c9c / bladeSimpleInfoTouch @0x32d48
 * (u524). El test python compara contra un espejo desde el asm del ELF
 * original (contract_combate §2.3/§2.4, re-verificado insn-a-insn con
 * capstone en u524, con 2 correcciones al contrato anotadas in situ).
 *
 * Uso:
 *   blsimpleinfo_golden_bin key <bkey> <kc> <idx2> <idx> <lvl> <pts0>
 *       [<p0>..<p31> 32 bytes hex de bladePoints]
 *   blsimpleinfo_golden_bin touch <px> <py> <rtp> <scrh> <idx> <cret>
 *
 * key: bKey = **(0x1066f8), kc = **(0x1066f4), idx2/idx = 0x10ea3d/0x10ea3e,
 * lvl = bladeLevel[idx] inicial (resto de la tabla a 1), bladePoints =
 * 32 bytes hex (p0..p31; acceso [idx*3 + (s8)idx2]).
 * touch: t = {px,py}, readyTouchPress = rtp, SCRHEIGHT = scrh,
 * retorno inyectado de closePointToRect = cret.
 * Imprime: sel=<selectBlade> popup=<type> play=<id>,<flag>,<count>
 *          lvl=<hex de la tabla bladeLevel> pts=<hex de bladePoints>
 *          [cptr=<px>,<py>,<x>,<y>,<w>,<h>:<ret> solo en touch]
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ingamemenu.h"

#define NPTS 32

static unsigned char g_bkey;
static int g_kc;
static unsigned char g_lvl[6];
static unsigned char g_pts[NPTS];
static unsigned char g_tp[0x20];
static int g_rtp;
static int g_cret;
static char logbuf[128];

static void log_add(const char *s)
{
    strcat(logbuf, s);
}

static void hk_popup(int type)
{
    char t[32];

    snprintf(t, sizeof t, "|T%d", type);
    log_add(t);
}

static void hk_play(int id, int flag)
{
    char t[32];

    snprintf(t, sizeof t, "|Y%d,%d", id, flag);
    log_add(t);
}

static const void *hk_touch(void)
{
    log_add("|t");
    return g_tp;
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

    snprintf(t, sizeof t, "|c%d,%d,%d,%d,%d,%d:%d", px, py, x, y, w, h,
             g_cret);
    log_add(t);
    return g_cret;
}

static void hx(char *dst, const unsigned char *v, int n)
{
    int i;

    for (i = 0; i < n; i++)
        snprintf(dst + i * 2, 3, "%02x", v[i]);
}

static int run_key(int argc, char **argv)
{
    InGameMenu *m;
    int bkey, kc, idx2, idx, lvl, i;
    char hex[NPTS * 2 + 1];

    if (argc != 8) {
        fprintf(stderr, "uso: %s key bkey kc idx2 idx lvl pts8hex\n",
                argv[0]);
        return 2;
    }
    bkey = (int)strtol(argv[2], NULL, 0);
    kc = (int)strtol(argv[3], NULL, 0);
    idx2 = (int)strtol(argv[4], NULL, 0);
    idx = (int)strtol(argv[5], NULL, 0);
    lvl = (int)strtol(argv[6], NULL, 0);
    if (idx < 0 || idx > 5 || strlen(argv[7]) != NPTS * 2) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }
    for (i = 0; i < NPTS; i++) {
        int h = argv[7][i * 2], l = argv[7][i * 2 + 1];

        g_pts[i] = (unsigned char)((h <= '9' ? h - '0' : h - 'a' + 10) *
                                       16 +
                                   (l <= '9' ? l - '0' : l - 'a' + 10));
    }

    g_bkey = (unsigned char)bkey;
    g_kc = kc;
    for (i = 0; i < 6; i++)
        g_lvl[i] = 1;
    g_lvl[idx] = (unsigned char)lvl;
    logbuf[0] = 0;

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey;
    m->keycode_1066f4 = &g_kc;
    m->g_10ea3d = (uint8_t)idx2;
    m->g_10ea3e = (uint8_t)idx;
    m->g_11bc09 = g_lvl;
    m->blade_points = g_pts;
    m->set_popup_type = hk_popup;
    m->play = hk_play;

    ingamemenu_bladesimpleinfo_key(m);

    hx(hex, g_lvl, 6);
    printf("sel=%u popup=%d play=%d,%d,%d lvl=%s pts=", m->g_7d808,
           m->popup_type, m->play_count, m->last_play_id,
           m->last_play_flag, hex);
    hx(hex, g_pts, NPTS);
    printf("%s\n", hex);
    ingamemenu_free(m);
    return 0;
}

static int run_touch(int argc, char **argv)
{
    InGameMenu *m;
    int px, py, scrh, idx, i;
    char hex[13];

    if (argc != 8) {
        fprintf(stderr, "uso: %s touch px py rtp scrh idx cret\n", argv[0]);
        return 2;
    }
    px = atoi(argv[2]);
    py = atoi(argv[3]);
    g_rtp = atoi(argv[4]);
    scrh = atoi(argv[5]);
    idx = atoi(argv[6]);
    g_cret = atoi(argv[7]);
    if (idx < 0 || idx > 5) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_tp, 0, sizeof g_tp);
    *(int *)(g_tp + 0) = px;
    *(int *)(g_tp + 4) = py;
    for (i = 0; i < 6; i++)
        g_lvl[i] = 1;
    logbuf[0] = 0;

    m = ingamemenu_init();
    m->popup_type = -1;
    m->scrheight = scrh;
    m->g_10ea3e = (uint8_t)idx;
    m->g_11bc09 = g_lvl;
    m->get_touch_event = hk_touch;
    m->ready_touch_press = hk_rtp;
    m->close_point_to_rect = hk_cptr;
    m->set_popup_type = hk_popup;
    m->play = hk_play;

    ingamemenu_bladesimpleinfo_touch(m);

    hx(hex, g_lvl, 6);
    printf("sel=%u popup=%d play=%d,%d,%d lvl=%s\n", m->g_7d808,
           m->popup_type, m->play_count, m->last_play_id,
           m->last_play_flag, hex);
    printf("log=%s\n", logbuf[0] == '|' ? logbuf + 1 : logbuf);
    ingamemenu_free(m);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc >= 2 && strcmp(argv[1], "key") == 0)
        return run_key(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "touch") == 0)
        return run_touch(argc, argv);
    fprintf(stderr, "uso: %s key|touch ...\n", argv[0]);
    return 2;
}
