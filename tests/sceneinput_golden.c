/* Golden de sceneinput.c (cutSceneKey @0x47244 / cutSceneTouch @0x4720c /
 * dialogTouch @0x4aae8, ELF). Driver stdin-driven: el test python compara
 * los out-params (quirk de retorno), el log de hooks y el registro contra
 * un espejo independiente (semantica del asm).
 *
 * Comandos:
 *   bk <v> / kc <v> / skip <v>   bKey 0x1066f8 / keyCode 0x1066f4 / skip
 *   w <v> / h <v>                0x1ec190 / 0x1ec18c
 *   ctr <v>                      contador 0x110938
 *   f1 <v> / f2 <v>              flags 0x110953 / 0x110952
 *   store <v> / st <v>           dialog_store 0x1109c0 / status 0x110f00
 *   tx <x> <y> <ready>           struct touch (x,y + byte 0x10)
 *   nds <v>                      retorno de nextDialogSetting (hook)
 *   ckey                         sceneinput_cutscene_key
 *   ctouch <x> <y>               sceneinput_cutscene_touch (dump imprime rx)
 *   dtouch <x> <y>               sceneinput_dialog_touch
 *   dump                         registros + rx/ry de la ultima llamada
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "sceneinput.h"

static unsigned char bk_v, skip_v;
static int kc_v;
static int w_v = 480, h_v = 320, ctr_v, f1_v, f2_v, store_v, st_v = 65;
static unsigned char tbuf[0x20];
static int nds_v;
static int rx_v, ry_v;

static SceneInput env;
static SceneInput *m = &env;

static const uint8_t *h_tev(void) { return tbuf; }
static int h_rtp(void) { return tbuf[0x10] != 0; }
static int h_cptr(int px, int py, int x, int y, int w, int h)
{
    return px >= x && px < x + w && py >= y && py < y + h;
}
static void h_ptke(int k)
{
    printf("PTKE %d\n", k);
}
static void h_cae(void) { printf("CAE\n"); }
static int h_nds(void) { return nds_v; }
static void h_cdb(void) { printf("CDB\n"); }
static void h_pe(void *b, int a2, int a3, int a4, int a5)
{
    (void)b;
    printf("PE %d %d %d %d\n", a2, a3, a4, a5);
}
static void h_sgsp(int s) { printf("SGSP %d\n", s); }

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static void dump(void)
{
    printf("skip %d\n", skip_v);
    printf("rx %d ry %d\n", rx_v, ry_v);
    printf("ptke %d %d\n", m->ptke_count, m->last_ptke_key);
    printf("cae %d\n", m->cae_count);
    printf("nds %d %d\n", m->nds_count, m->last_nds_ret);
    printf("cdb %d\n", m->cdb_count);
    printf("pe %d %d %d %d %d\n", m->pe_count, m->last_pe_a2,
           m->last_pe_a3, m->last_pe_a4, m->last_pe_a5);
    printf("sgsp %d %d\n", m->sgsp_count, m->last_sgsp_status);
}

int main(void)
{
    char line[256];

    memset(m, 0, sizeof *m);
    memset(tbuf, 0, sizeof tbuf);
    m->bkey_1066f8 = &bk_v;
    m->keycode_1066f4 = &kc_v;
    m->skip_106988 = &skip_v;
    m->screen_w_1ec190 = &w_v;
    m->screen_h_1ec18c = &h_v;
    m->counter_110938 = &ctr_v;
    m->flag1_110953 = (const uint8_t *)&f1_v;
    m->flag2_110952 = (const uint8_t *)&f2_v;
    m->dialog_store_1109c0 = &store_v;
    m->saved_status_110f00 = (const char *)&st_v;
    m->get_touch_event = h_tev;
    m->ready_touch_press = h_rtp;
    m->close_point_to_rect = h_cptr;
    m->press_touch_key_event = h_ptke;
    m->clear_all_dialog_emoticon = h_cae;
    m->next_dialog_setting = h_nds;
    m->clear_dialog_buffer = h_cdb;
    m->put_event = h_pe;
    m->set_game_status_game_playing = h_sgsp;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "bk")) {
            bk_v = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "kc")) {
            kc_v = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "skip")) {
            skip_v = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "w")) {
            w_v = atoi(tok());
        } else if (!strcmp(t, "h")) {
            h_v = atoi(tok());
        } else if (!strcmp(t, "ctr")) {
            ctr_v = atoi(tok());
        } else if (!strcmp(t, "f1")) {
            f1_v = atoi(tok());
        } else if (!strcmp(t, "f2")) {
            f2_v = atoi(tok());
        } else if (!strcmp(t, "store")) {
            store_v = atoi(tok());
        } else if (!strcmp(t, "st")) {
            st_v = atoi(tok());
        } else if (!strcmp(t, "nds")) {
            nds_v = atoi(tok());
        } else if (!strcmp(t, "tx")) {
            int x = atoi(tok());
            int y = atoi(tok());

            memset(tbuf, 0, sizeof tbuf);
            tbuf[0] = (unsigned char)(x & 0xff);
            tbuf[1] = (unsigned char)((x >> 8) & 0xff);
            tbuf[4] = (unsigned char)(y & 0xff);
            tbuf[5] = (unsigned char)((y >> 8) & 0xff);
            tbuf[0x10] = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "ckey")) {
            sceneinput_cutscene_key(m);
        } else if (!strcmp(t, "ctouch")) {
            int x = atoi(tok());
            int y = atoi(tok());

            sceneinput_cutscene_touch(m, x, y, &rx_v, &ry_v);
        } else if (!strcmp(t, "dtouch")) {
            int x = atoi(tok());
            int y = atoi(tok());

            sceneinput_dialog_touch(m, x, y, &rx_v, &ry_v);
        } else if (!strcmp(t, "dump")) {
            dump();
        }
    }
    return 0;
}
