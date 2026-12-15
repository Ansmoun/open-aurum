/* Golden de questbookui.c (inGameMenuQuestBookKey @0x33e5c /
 * inGameMenuQuestBookTouch @0x33c54 / drawInGameMenuQuestBook @0x34144,
 * ELF). Driver stdin-driven: el test python compara el estado global y el
 * log de hooks contra un espejo independiente (semantica del asm).
 *
 * Comandos:
 *   total <v>            *(s16*)quest_total (0x110b00)
 *   lsrc <i> <v>         list_src[i] (s16, 0x110b02)
 *   sel <v>              *(u8*)sel_cursor (0x10ea3d)
 *   row <v>              *(u8*)row_state (0x10ea3e)
 *   flag <v>             *(s16*)show_flag (0x110af8)
 *   sidx <v>             *(s16*)show_index (0x110afc)
 *   sval <v>             *(s16*)show_value (0x110afa)
 *   comp <i> <v>         completed[i] (u8, 0xd8c90)
 *   prog1 <i> <off> <req>  prog1[i] (+2 off s16, +6 req s16; 0xcb904)
 *   prog2 <i> <off> <req>  prog2[i] (+2 off s16, +4 req s16; 0xcb820)
 *   name <i> <str>       names_ff[i] (clave, stride 0xff; 0xcbbce)
 *   pop <i> <str>        popup_31[i] (clave, stride 0x31; 0xd6227)
 *   c1 <i> <str>         cond1_39[i] (clave, stride 0x39; 0x102210)
 *   c2 <i> <str>         cond2_2d[i] (clave, stride 0x2d; 0xf69ad)
 *   scr <w> <h> <a>      scrwidth/scrheight/screen_a
 *   tx <x> <y> <ready>   touch x/y/estado
 *   kc <v>               keyCode inyectada (0x1066f4), bKey = 1
 *   bk <v>               bKey inyectada (0x1066f8)
 *   loc <key> <str>      script de getLocalizedString
 *   key                  questbookui_key
 *   touch                questbookui_touch
 *   draw                 questbookui_draw
 *   dump                 sel/row/popup/play/change + log de dibujo
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "questbookui.h"

#define NQ 64

static unsigned short total_s;
static short src_tab[NQ];
static unsigned char sel_b, row_b;
static unsigned short flag_s, sidx_s, sval_s;
static unsigned char comp_tab[NQ];
static unsigned char prog1_tab[NQ * 8];
static unsigned char prog2_tab[NQ * 6];
static char names_tab[NQ][0xff];
static char pop_tab[NQ][0x31];
static char c1_tab[NQ][0x39];
static char c2_tab[NQ][0x2d];
static char text_buf[0x100];
static char touch_buf[0x20];
static int kc_v, bk_v = 1;
static int scrw = 480, scrh = 320, screa = 320;
static unsigned int imgs[0x100 / 4];

static struct { char key[64]; char val[128]; } locs[16];
static int nlocs;

static QuestBookUI env;
static QuestBookUI *m = &env;

static const char *fake_loc(const char *key)
{
    int i;

    for (i = 0; i < nlocs; i++)
        if (!strcmp(locs[i].key, key))
            return locs[i].val;
    return key;
}

static void h_play(int id, int flag)
{
    (void)flag;
    printf("PLAY %d %d\n", id, flag);
}
static void h_change(int state, int init)
{
    printf("CHANGE %d %d\n", state, init);
}
static void h_sgm(int v)
{
    printf("SGM %d\n", v);
}
static void h_check(int id)
{
    printf("CHECK %d\n", id);
}
static void h_popup(uintptr_t a, unsigned b, const char *str, unsigned c,
                    int d, int e)
{
    /* el puntero se imprime como offset respecto a popup_31 (determinista
     * para el espejo; equivale a id*0x31) */
    printf("POPUP %lx %x %s %x %d %d\n",
           (unsigned long)(a - (uintptr_t)m->popup_31), b, str, c, d, e);
}
static void h_box(int x, int y, int w, int h, int a4, int a5)
{
    printf("B %d %d %d %d %d %d\n", x, y, w, h, a4, a5);
}
static void h_wbox(int x, int y, int w, int a4, int a5)
{
    printf("W %d %d %d %d %d\n", x, y, w, a4, a5);
}
static void h_color(unsigned c)
{
    printf("C %x\n", c);
}
static void h_font(int t)
{
    printf("FT %d\n", t);
}
static void h_thick(const char *s, int x, int y, int a3)
{
    printf("T %s %d %d %d\n", s, x, y, a3);
}
static void h_fill(int x, int y, int w, int h, unsigned c, int a5)
{
    printf("F %d %d %d %d %x %d\n", x, y, w, h, c, a5);
}
static void h_str(const char *s, int x, int y, int a3)
{
    printf("S %s %d %d %d\n", s, x, y, a3);
}
static void h_text(const char *s, int x, int y, int w, int a4, int a5,
                   unsigned c)
{
    /* los \n del formato se escapan para mantener 1 linea por llamada */
    char esc[256];
    size_t i, j;

    for (i = 0, j = 0; s[i] != 0 && j + 2 < sizeof esc; i++) {
        if (s[i] == '\n')
            esc[j++] = '~';
        else
            esc[j++] = s[i];
    }
    esc[j] = 0;
    printf("D %s %d %d %d %d %d %x\n", esc, x, y, w, a4, a5, c);
}
static void h_img(unsigned img, int x, int y, int a3, int a4)
{
    printf("I %x %d %d %d %d\n", img, x, y, a3, a4);
}
static void h_sub(int x, int y, int w, int h, unsigned img, int off, int a6,
                  int a7, int a8)
{
    printf("SI %d %d %d %d %x %d %d %d %d\n", x, y, w, h, img, off, a6, a7,
           a8);
}
static const unsigned char *h_tev(void)
{
    return (const unsigned char *)touch_buf;
}
static int h_ready(void)
{
    return touch_buf[0x10] != 0;
}
static int h_cptr(int px, int py, int x, int y, int w, int h)
{
    return px >= x && px < x + w && py >= y && py < y + h;
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static void put16(unsigned char *p, int v)
{
    p[0] = (unsigned char)(v & 0xff);
    p[1] = (unsigned char)((v >> 8) & 0xff);
}

static void dump(void)
{
    char esc[0x100];
    size_t i, j;

    for (i = 0, j = 0; text_buf[i] != 0 && j + 2 < sizeof esc; i++) {
        if (text_buf[i] == '\n')
            esc[j++] = '~';
        else
            esc[j++] = text_buf[i];
    }
    esc[j] = 0;
    printf("sel %d\n", sel_b);
    printf("row %d\n", row_b);
    printf("buf %s\n", esc);
    printf("pc %d %d %d\n", m->play_count, m->last_play_id,
           m->last_play_flag);
    printf("cc %d %d %d\n", m->change_count, m->last_change_state,
           m->last_change_init);
    printf("gm %d\n", m->game_menu_status);
    printf("ck %d %d\n", m->check_show_count, m->last_check_show_id);
    printf("pi %d %lx %x %s %x %d %d\n", m->popup_info_count,
           m->last_popup_a
               ? (unsigned long)((uintptr_t)m->last_popup_a -
                                 (uintptr_t)m->popup_31)
               : 0UL, m->last_popup_b,
           m->last_popup_str ? m->last_popup_str : "-", m->last_popup_c,
           m->last_popup_d, m->last_popup_e);
}

int main(void)
{
    char line[512];
    int i;

    memset(m, 0, sizeof *m);
    m->quest_total = &total_s;
    m->list_src = src_tab;
    m->bkey_1066f8 = (const unsigned char *)&bk_v;
    m->keycode_1066f4 = &kc_v;
    m->sel_cursor = &sel_b;
    m->row_state = &row_b;
    m->names_ff = names_tab[0];
    m->popup_31 = pop_tab[0];
    m->completed = comp_tab;
    m->show_flag = &flag_s;
    m->show_index = &sidx_s;
    m->show_value = &sval_s;
    m->prog1 = prog1_tab;
    m->prog2 = prog2_tab;
    m->cond1_39 = c1_tab[0];
    m->cond2_2d = c2_tab[0];
    m->text_buffer = text_buf;
    m->scrwidth = scrw;
    m->scrheight = scrh;
    m->screen_a = screa;
    m->ui_imgs = imgs;
    m->touch = (const unsigned char *)touch_buf;
    m->play = h_play;
    m->change_in_game_menu = h_change;
    m->set_game_status_game_menu = h_sgm;
    m->check_show_quest = h_check;
    m->set_popup_info = h_popup;
    m->get_localized_string = fake_loc;
    m->draw_game_ui_box = h_box;
    m->draw_game_ui_width_box = h_wbox;
    m->grp_set_color = h_color;
    m->gl_set_font_type = h_font;
    m->draw_thick_string = h_thick;
    m->grp_fill_box = h_fill;
    m->gl_draw_string = h_str;
    m->draw_simple_text = h_text;
    m->grp_draw_image = h_img;
    m->grp_draw_sub_image = h_sub;
    m->get_touch_event = h_tev;
    m->ready_touch_press = h_ready;
    m->close_point_to_rect = h_cptr;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");

        if (!t)
            continue;
        if (!strcmp(t, "total")) {
            total_s = (unsigned short)atoi(tok());
        } else if (!strcmp(t, "lsrc")) {
            int ix = atoi(tok());
            int v = atoi(tok());

            src_tab[ix] = (short)v;
        } else if (!strcmp(t, "sel")) {
            sel_b = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "row")) {
            row_b = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "flag")) {
            flag_s = (unsigned short)atoi(tok());
        } else if (!strcmp(t, "sidx")) {
            sidx_s = (unsigned short)atoi(tok());
        } else if (!strcmp(t, "sval")) {
            sval_s = (unsigned short)atoi(tok());
        } else if (!strcmp(t, "comp")) {
            int ix = atoi(tok());
            int v = atoi(tok());

            comp_tab[ix] = (unsigned char)v;
        } else if (!strcmp(t, "prog1")) {
            i = atoi(tok());
            put16(prog1_tab + i * 8 + 2, atoi(tok()));
            put16(prog1_tab + i * 8 + 6, atoi(tok()));
        } else if (!strcmp(t, "prog2")) {
            i = atoi(tok());
            put16(prog2_tab + i * 6 + 2, atoi(tok()));
            put16(prog2_tab + i * 6 + 4, atoi(tok()));
        } else if (!strcmp(t, "name")) {
            i = atoi(tok());
            snprintf(names_tab[i], sizeof names_tab[0], "%s", tok());
        } else if (!strcmp(t, "pop")) {
            i = atoi(tok());
            snprintf(pop_tab[i], sizeof pop_tab[0], "%s", tok());
        } else if (!strcmp(t, "c1")) {
            i = atoi(tok());
            snprintf(c1_tab[i], sizeof c1_tab[0], "%s", tok());
        } else if (!strcmp(t, "c2")) {
            i = atoi(tok());
            snprintf(c2_tab[i], sizeof c2_tab[0], "%s", tok());
        } else if (!strcmp(t, "scr")) {
            scrw = atoi(tok());
            scrh = atoi(tok());
            screa = atoi(tok());
            m->scrwidth = scrw;
            m->scrheight = scrh;
            m->screen_a = screa;
        } else if (!strcmp(t, "tx")) {
            int x = atoi(tok());
            int y = atoi(tok());

            memset(touch_buf, 0, sizeof touch_buf);
            touch_buf[0] = (unsigned char)(x & 0xff);
            touch_buf[1] = (unsigned char)((x >> 8) & 0xff);
            touch_buf[4] = (unsigned char)(y & 0xff);
            touch_buf[5] = (unsigned char)((y >> 8) & 0xff);
            touch_buf[0x10] = (unsigned char)atoi(tok());
        } else if (!strcmp(t, "kc")) {
            kc_v = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "bk")) {
            bk_v = atoi(tok());
        } else if (!strcmp(t, "loc")) {
            snprintf(locs[nlocs].key, sizeof locs[0].key, "%s", tok());
            snprintf(locs[nlocs].val, sizeof locs[0].val, "%s", tok());
            nlocs++;
        } else if (!strcmp(t, "img")) {
            int ix = (int)strtol(tok(), 0, 0);

            imgs[ix] = (unsigned int)strtoul(tok(), 0, 16);
        } else if (!strcmp(t, "key")) {
            questbookui_key(m);
        } else if (!strcmp(t, "touch")) {
            questbookui_touch(m);
        } else if (!strcmp(t, "draw")) {
            questbookui_draw(m);
        } else if (!strcmp(t, "dump")) {
            dump();
        }
    }
    return 0;
}
