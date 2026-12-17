/* Golden de itemSelectPopupKey @0x2db30 / itemSelectPopupTouch
 * @0x2dc50 (u526). El test python compara contra un espejo desde el
 * asm del ELF original (contract_items §2/§3, re-verificado
 * insn-a-insn con capstone + pools en u526).
 *
 * Uso:
 *   itemselectpopup_golden_bin key <bkey> <kc> <L> <sy> <cnt> <sel>
 *   itemselectpopup_golden_bin touch <px> <py> <st14> <rtp> <sa> <sb>
 *       <scrw> <L> <sy> <cnt> <sel> <r1>..<r6> <g0>..<g4>
 * r1..r6 = retornos de fila1/fila2/cerrar/confirmar/pag-5/pag+5,
 * g0..g4 = celdas del grid (12 en total).
 * Imprime:
 *   sel=<n> sy=<n> memo=<n> idx=<n> nidx=<n> btn=<n> popup=<n>
 *   free=<n> play=<n>,<id>,<flag>
 *   log=<tokens>  (t touch · m memo · p<n> readyTouchPress ·
 *                  c<px,py,x,y,w,h>:<ret> · I<v> setItemSelectIndex ·
 *                  F freeTmpItemInven)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ingamemenu.h"

static unsigned char g_tp[0x20];
static int g_rtp;
static int g_ret[12];
static int g_ri;
static int g_idx;
static int g_nidx;
static int g_free;
static char logbuf[1024];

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
    char t[96];
    int ret = g_ret[g_ri++];

    snprintf(t, sizeof t, "|c%d,%d,%d,%d,%d,%d:%d", px, py, x, y, w, h,
             ret);
    log_add(t);
    return ret;
}

static void hk_set_idx(int v)
{
    char t[32];

    g_idx = v;
    g_nidx++;
    snprintf(t, sizeof t, "|I%d", v);
    log_add(t);
}

static void hk_free(void)
{
    g_free++;
    log_add("|F");
}

static void setup(InGameMenu *m, const int *v)
{
    memset(g_tp, 0, sizeof g_tp);
    *(int *)(g_tp + 0) = v[0];
    *(int *)(g_tp + 4) = v[1];
    *(int *)(g_tp + 0x14) = v[2];
    g_rtp = v[3];
    g_ri = 0;
    g_idx = 0;
    g_nidx = 0;
    g_free = 0;
    logbuf[0] = 0;

    m->popup_type = -1;
    m->screen_a = v[4];
    m->screen_b = v[5];
    m->scrwidth = v[6];
    m->item_info_total_line = v[7];
    m->scroll_start_y = v[8];
    m->g_11c941 = (uint8_t)v[9];
    m->g_10ea4f = (uint8_t)v[10];
    m->get_touch_event = hk_touch;
    m->ready_touch_press = hk_rtp;
    m->close_point_to_rect = hk_cptr;
    m->set_item_select_index = hk_set_idx;
    m->free_tmp_item_inven = hk_free;
}

static void report(InGameMenu *m)
{
    printf("sel=%u sy=%d memo=%d idx=%d nidx=%d btn=%d popup=%d "
           "free=%d play=%d,%d,%d\n", m->g_10ea4f, m->scroll_start_y,
           m->item_info_scroll_memo, g_idx, g_nidx,
           m->selected_button_type, m->popup_type, g_free,
           m->play_count, m->last_play_id, m->last_play_flag);
    printf("log=%s\n", logbuf[0] == '|' ? logbuf + 1 : logbuf);
}

static int run_key(int argc, char **argv)
{
    InGameMenu *m;
    int v[6];
    int i;
    int base[11] = {0, 0, 0, 0, 480, 320, 480, 0, 0, 0, 0};
    unsigned char bkey;
    int kc;

    if (argc != 8) {
        fprintf(stderr, "uso: %s key bkey kc L sy cnt sel\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 6; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    bkey = (unsigned char)v[0];
    kc = v[1];
    base[7] = v[2];
    base[8] = v[3];
    base[9] = v[4];
    base[10] = v[5];
    m = ingamemenu_init();
    setup(m, base);
    m->bkey_1066f8 = &bkey;
    m->keycode_1066f4 = &kc;
    ingamemenu_item_select_popup_key(m);
    report(m);
    ingamemenu_free(m);
    return 0;
}

static int run_touch(int argc, char **argv)
{
    InGameMenu *m;
    int v[23];
    int i;

    if (argc != 25) {
        fprintf(stderr, "uso: %s touch px py st14 rtp sa sb scrw L sy "
                        "cnt sel r1..r6 g0..g4\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 23; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    m = ingamemenu_init();
    setup(m, v);
    for (i = 0; i < 12; i++)
        g_ret[i] = v[11 + i];
    ingamemenu_item_select_popup_touch(m);
    report(m);
    ingamemenu_free(m);
    return 0;
}

/* Modo touch2 (u528): mismos argumentos que touch; llama
 * ingamemenu_item_select_popup_touch2 y anade memo2 a la salida. */
static int run_touch2(int argc, char **argv)
{
    InGameMenu *m;
    int v[23];
    int i;

    if (argc != 25) {
        fprintf(stderr, "uso: %s touch2 px py st14 rtp sa sb scrw L sy "
                        "cnt sel r1..r6 g0..g4\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 23; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    m = ingamemenu_init();
    setup(m, v);
    for (i = 0; i < 12; i++)
        g_ret[i] = v[11 + i];
    ingamemenu_item_select_popup_touch2(m);
    printf("sel=%u sy=%d memo=%d memo2=%d idx=%d nidx=%d btn=%d "
           "popup=%d free=%d play=%d,%d,%d\n", m->g_10ea4f,
           m->scroll_start_y, m->item_info_scroll_memo,
           m->item_info_scroll_memo2, g_idx, g_nidx,
           m->selected_button_type, m->popup_type, g_free,
           m->play_count, m->last_play_id, m->last_play_flag);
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
    if (argc >= 2 && strcmp(argv[1], "touch2") == 0)
        return run_touch2(argc, argv);
    fprintf(stderr, "uso: %s key|touch|touch2 ...\n", argv[0]);
    return 2;
}
