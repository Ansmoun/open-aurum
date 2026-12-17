/* Golden de statUpgradeTouch @0x30cb0 (u525). El test python compara
 * contra un espejo desde el asm del ELF original (contract_ingamemenu
 * §10, re-verificado insn-a-insn con capstone + pools en u525).
 *
 * Uso:
 *   statupgradetouch_golden_bin <px> <py> <rtp> <cx> <cy>
 *       <pendStr> <pendDex> <pendInt> <pendVit>
 *       <tmpStr> <tmpDex> <tmpInt> <tmpVit>
 *       <pts> <ret1> <ret2> <ret3> <ret4> <retA> <retB>
 *
 * ret1..ret4 = retornos de closePointToRect de las 4 celdas,
 * retA/retB = botones A/B. Imprime:
 *   pend=<s,d,i,v> temp=<s,d,i,v> pts=<n> reset=<n> play=<n>,<id>,<flag>
 *   popup=<type>
 *   log=<tokens>  (t touch · p<n> readyTouchPress · c<px,py,x,y,w,h>:<ret>
 *                  · R resetMyStat)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ingamemenu.h"

static unsigned char g_tp[0x20];
static int g_rtp;
static int g_ret[6];
static unsigned char g_leader[0x100];
static void *g_leader_slot;
static int g_resets;
static char logbuf[512];

static void log_add(const char *s)
{
    strcat(logbuf, s);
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
    static int i;
    char t[96];
    int ret = g_ret[i++];

    snprintf(t, sizeof t, "|c%d,%d,%d,%d,%d,%d:%d", px, py, x, y, w, h,
             ret);
    log_add(t);
    return ret;
}

static void hk_reset(const void *unit)
{
    (void)unit;
    g_resets++;
    log_add("|R");
}

int main(int argc, char **argv)
{
    InGameMenu *m;
    int v[20];
    int i;

    if (argc != 21) {
        fprintf(stderr, "uso: %s px py rtp cx cy pend4 temp4 pts "
                        "ret1..ret4 retA retB\n", argv[0]);
        return 1;
    }
    for (i = 0; i < 20; i++)
        v[i] = (int)strtol(argv[1 + i], NULL, 0);
    if (v[0] < -0x8000 || v[0] > 0x7fff || v[1] < -0x8000 ||
        v[1] > 0x7fff || v[2] < 0 || v[2] > 0xff || v[10] < -0x8000 ||
        v[10] > 0xffff || v[11] < -0x8000 || v[11] > 0xffff ||
        v[12] < -0x8000 || v[12] > 0xffff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_tp, 0, sizeof g_tp);
    *(int *)(g_tp + 0) = v[0];
    *(int *)(g_tp + 4) = v[1];
    g_rtp = v[2];
    for (i = 0; i < 6; i++)
        g_ret[i] = v[14 + i];
    memset(g_leader, 0, sizeof g_leader);
    *(int *)(g_leader + 0xc0) = v[13];
    g_resets = 0;
    logbuf[0] = 0;

    m = ingamemenu_init();
    m->popup_type = -1;
    m->screen_a = v[3];
    m->screen_b = v[4];
    m->g_11c59c = (uint16_t)v[5];
    m->g_11c596 = (uint16_t)v[6];
    m->g_11c590 = (uint16_t)v[7];
    m->g_11c58a = (uint16_t)v[8];
    m->g_11c586 = (uint16_t)v[9];
    m->g_11c584 = (uint16_t)v[10];
    m->g_11c582 = (uint16_t)v[11];
    m->g_11c580 = (uint16_t)v[12];
    g_leader_slot = g_leader;
    m->unit_index_11181c = &g_leader_slot;
    m->get_touch_event = hk_touch;
    m->ready_touch_press = hk_rtp;
    m->close_point_to_rect = hk_cptr;
    m->reset_my_stat = hk_reset;

    ingamemenu_stat_upgrade_touch(m);

    printf("pend=%u,%u,%u,%u temp=%u,%u,%u,%u pts=%d reset=%d "
           "play=%d,%d,%d popup=%d\n", m->g_11c59c, m->g_11c596,
           m->g_11c590, m->g_11c58a, m->g_11c586, m->g_11c584,
           m->g_11c582, m->g_11c580, *(int *)(g_leader + 0xc0), g_resets,
           m->play_count, m->last_play_id, m->last_play_flag,
           m->popup_type);
    printf("log=%s\n", logbuf[0] == '|' ? logbuf + 1 : logbuf);
    ingamemenu_free(m);
    return 0;
}
