/* Golden de optionDataKey @0x2d660 via optionsmenu_key — pagina GAME
 * (u-D5; trazado §102 de docs/c05_fase2_retrazado.md).
 *
 * CLI: optionskey <caso>
 * Casos: plano_vib, plano_music, plano_fila4, ajuste_36_music_off,
 * ajuste_neg4_sfx, ajuste_35_fila4, back_neg10, back_0x30.
 * Stubs enlazados (audio/settings/strtable) que LOGEAN llamadas; espejo
 * independiente: tests/optionskey_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "optionsmenu.h"
#include "settings.h"

static Settings st;
static int page_port = OPT_PAGE_PORT;

const Settings *settings_get(void) { return &st; }
Settings *settings_mut(void) { return &st; }
void settings_save(void) { printf("SAVE\n"); }

const char *strtable_get(int i) { (void)i; return NULL; }
int strtable_get_lang(void) { return 0; }
void strtable_set_lang(int l) { (void)l; }
const char *sa_key_name(int k) { (void)k; return "KEY"; }

void audio_stop_bgm(Audio *a) { (void)a; printf("STOP_BGM\n"); }
int audio_get_last_bgm(Audio *a) { (void)a; return -1; }
void audio_play_bgm(Audio *a, int id) { (void)a; printf("PLAY_BGM %d\n", id); }
void audio_play_sfx(Audio *a, int id) { (void)a; printf("SFX %d\n", id); }

/* pintura/imagenes: optionsmenu_key no las usa, pero el .o las referencia. */
#include "uitext.h"
void grp_set_color(uint32_t c) { (void)c; }
void grp_fill_box(Canvas *v, int x, int y, int w, int h, int align,
                  int mode) { (void)v; (void)x; (void)y; (void)w; (void)h;
                              (void)align; (void)mode; }
void grp_ui_box(Canvas *v, const uint8_t *img, int iw, int ih, int x, int y,
                int w, int h, int case_idx, uint32_t fill, int alpha_fill) {
    (void)v; (void)img; (void)iw; (void)ih; (void)x; (void)y; (void)w;
    (void)h; (void)case_idx; (void)fill; (void)alpha_fill; }
void grp_ui_width_box_case(Canvas *v, const uint8_t *img, int iw, int ih,
                           int x, int y, int w, int wb_case) {
    (void)v; (void)img; (void)iw; (void)ih; (void)x; (void)y; (void)w;
    (void)wb_case; }
uint8_t *image_load_png(const char *path, int *w, int *h) {
    (void)path; (void)w; (void)h; return NULL; }
void uitext_push(UiTextList *l, const char *text, int x, int y, int align,
                 uint32_t color) { (void)l; (void)text; (void)x; (void)y;
                                   (void)align; (void)color; }

static OptionsMenu m;

static void dump(const char *tag)
{
    printf("STATE %s vib=%d minimap=%d music=%d sfx=%d page=%d pending=%d "
           "cursor=%d\n", tag, st.vibration, st.minimap, st.music, st.sfx,
           m.page, m.pending, m.cursor[m.page]);
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "plano_vib";
    memset(&m, 0, sizeof m);
    memset(&st, 0, sizeof st);
        m.page = OPT_PAGE_GAME;

    if (!strcmp(cs, "plano_vib")) {
        m.cursor[0] = 0;
        optionsmenu_key(&m, -3, NULL);
        dump("plano_vib");
    } else if (!strcmp(cs, "plano_music")) {
        m.cursor[0] = 2;
        st.music = 1;
        optionsmenu_key(&m, 0x34, NULL);
        dump("plano_music");
    } else if (!strcmp(cs, "plano_fila4")) {
        m.cursor[0] = 4;
        optionsmenu_key(&m, -3, NULL);
        dump("plano_fila4");
    } else if (!strcmp(cs, "ajuste_36_music_off")) {
        m.cursor[0] = 2;
        st.music = 1;
        optionsmenu_key(&m, 0x36, NULL);
        dump("ajuste_36_music_off");
    } else if (!strcmp(cs, "ajuste_neg4_sfx")) {
        m.cursor[0] = 3;
        optionsmenu_key(&m, -4, NULL);
        dump("ajuste_neg4_sfx");
    } else if (!strcmp(cs, "ajuste_35_fila4")) {
        m.cursor[0] = 4;
        optionsmenu_key(&m, 0x35, NULL);
        dump("ajuste_35_fila4");
    } else if (!strcmp(cs, "back_neg10")) {
        m.cursor[0] = 1;
        optionsmenu_key(&m, -0x10, NULL);
        dump("back_neg10");
    } else if (!strcmp(cs, "back_0x30")) {
        optionsmenu_key(&m, 0x30, NULL);
        dump("back_0x30");
    } else {
        return 2;
    }
    (void)page_port;
    return 0;
}
