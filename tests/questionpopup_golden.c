/* Golden de questionpopup.c (drawLeftRightQuestionPopup @0x27f50 /
 * leftRightQuestionPopupTouch @0x2af78, ELF). Driver stdin-driven: el
 * test python compara el log de hooks y el registro contra un espejo
 * independiente (semantica del asm).
 *
 * Comandos:
 *   side <v>          flag de lado 0x10ede0 (0 = izq)
 *   item <v>          item id 0x11181c
 *   sort <v>          byte sort 0x10ea51
 *   area <i> <v>      area[i] (u32; 0xd palabras usadas)
 *   info <color> <str> record de popup: color @+0x84, texto @+0x88
 *   tx <x> <y> <r>    struct touch (x,y + byte 0x10)
 *   sidx <v>          retorno del hook getSortIndex
 *   draw              questionpopup_draw
 *   touch             questionpopup_touch
 *   dump              registro + log de dibujo
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "questionpopup.h"

static unsigned char side_v;
static int item_v;
static char sort_v;
static unsigned int area_tab[20];   /* doble uso: area del popup (0..13) y
                                     * tabla ui_imgs simulada ([6], [0x11]) */
static unsigned char infobuf[0x100];
static unsigned char tbuf[0x20];
static int sidx_v;

static QuestionPopup env;
static QuestionPopup *m = &env;

static int info_off;

static uintptr_t h_info(void)
{
    /* gate ASM @0x27f66: solo falla si (info + 0x88) == 0 */
    return info_off ? (uintptr_t)0 - 0x88 : (uintptr_t)infobuf;
}
static const uint32_t *h_area(void) { return area_tab; }
static void h_box(int x, int y, int w, int h, int a4, int a5)
{
    printf("B %d %d %d %d %d %d\n", x, y, w, h, a4, a5);
}
static void h_img(unsigned img, int x, int y, int a3, int a4)
{
    printf("I %x %d %d %d %d\n", img, x, y, a3, a4);
}
static int h_shh(const char *s, int w)
{
    (void)s;
    return w / 4;
}
static void h_text(const char *s, int x, int y, int w, int a4, int a5,
                   unsigned c)
{
    printf("D %s %d %d %d %d %d %x\n", s, x, y, w, a4, a5, c);
}
static void h_wbox(int x, int y, int w, int a4, int a5)
{
    printf("W %d %d %d %d %d\n", x, y, w, a4, a5);
}
static void h_color(unsigned c) { printf("C %x\n", c); }
static void h_str(const char *s, int x, int y, int a3)
{
    printf("S %s %d %d %d\n", s, x, y, a3);
}
static const uint8_t *h_tev(void) { return tbuf; }
static int h_rtp(void) { return tbuf[0x10] != 0; }
static int h_cptr(int px, int py, int x, int y, int w, int h)
{
    return px >= x && px < x + w && py >= y && py < y + h;
}
static int h_sidx(int cls)
{
    (void)cls;
    return sidx_v;
}
static void h_wear(int item, int sort, int hand)
{
    printf("WEAR %d %d %d\n", item, sort, hand);
}
static void h_spt(int t) { printf("SPT %d\n", t); }
static void h_play(int id, int f) { printf("PLAY %d %d\n", id, f); }

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static void dump(void)
{
    int i;

    printf("wear %d %d %d %d\n", m->wear_count, m->last_wear_item,
           m->last_wear_sort, m->last_wear_hand);
    printf("spt %d %d\n", m->spt_count, m->last_spt);
    printf("play %d %d %d\n", m->play_count, m->last_play_id,
           m->last_play_flag);
    printf("log %d", m->draw_log_count);
    for (i = 0; i < m->draw_log_count; i++)
        printf("|%s", m->draw_log[i]);
    printf("\n");
}

int main(void)
{
    char line[512];

    memset(m, 0, sizeof *m);
    memset(infobuf, 0, sizeof infobuf);
    m->ui_imgs = area_tab;
    m->side_flag = &side_v;
    m->item_id = &item_v;
    m->sort_byte = &sort_v;
    m->get_popup_info = h_info;
    m->get_popup_area = h_area;
    m->draw_game_ui_box = h_box;
    m->grp_draw_image = h_img;
    m->get_str_half_height = h_shh;
    m->draw_simple_text = h_text;
    m->draw_game_ui_width_box = h_wbox;
    m->grp_set_color = h_color;
    m->gl_draw_string = h_str;
    m->get_touch_event = h_tev;
    m->ready_touch_press = h_rtp;
    m->close_point_to_rect = h_cptr;
    m->get_sort_index = h_sidx;
    m->wear_item = h_wear;
    m->set_popup_type = h_spt;
    m->play = h_play;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "side")) {
            side_v = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "item")) {
            item_v = atoi(tok());
        } else if (!strcmp(t, "sort")) {
            sort_v = (char)atoi(tok());
        } else if (!strcmp(t, "area")) {
            char *is = tok();
            char *vs = tok();

            area_tab[(int)strtol(is, 0, 0)] = (unsigned int)strtoul(vs, 0, 0);
        } else if (!strcmp(t, "info")) {
            unsigned c = (unsigned)strtoul(tok(), 0, 0);
            char *s = tok();
            size_t n;

            infobuf[0x84] = (unsigned char)(c & 0xff);
            infobuf[0x85] = (unsigned char)((c >> 8) & 0xff);
            infobuf[0x86] = (unsigned char)((c >> 16) & 0xff);
            infobuf[0x87] = (unsigned char)((c >> 24) & 0xff);
            n = strlen(s);
            memcpy(infobuf + 0x88, s, n);
            infobuf[0x88 + n] = 0;
        } else if (!strcmp(t, "tx")) {
            int x = atoi(tok());
            int y = atoi(tok());

            memset(tbuf, 0, sizeof tbuf);
            tbuf[0] = (unsigned char)(x & 0xff);
            tbuf[1] = (unsigned char)((x >> 8) & 0xff);
            tbuf[4] = (unsigned char)(y & 0xff);
            tbuf[5] = (unsigned char)((y >> 8) & 0xff);
            tbuf[0x10] = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "infooff")) {
            info_off = atoi(tok());
        } else if (!strcmp(t, "sidx")) {
            sidx_v = atoi(tok());
        } else if (!strcmp(t, "draw")) {
            questionpopup_draw(m);
        } else if (!strcmp(t, "touch")) {
            questionpopup_touch(m);
        } else if (!strcmp(t, "dump")) {
            dump();
        }
    }
    return 0;
}
