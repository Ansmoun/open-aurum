#include "optionsmenu.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "atlas.h"
#include "audio.h"
#include "grp.h"
#include "settings.h"
#include "strtable.h"

/* raylib KEY_ESCAPE (numero estable del enum; evita depender de raylib.h). */
#define OPT_KEY_ESC 256

/* UI dinamica (mejora autorizada): la geometria se deriva del canvas real
 * (vp->w/vp->h) en vez de hardcodear 480x320; a 480 se conserva el layout
 * 1:1 exacto de drawOptionData @0x3944c. */
#define OPT_SCREEN_W (vp->w)
#define OPT_SCREEN_H (vp->h)
#define OPT_XC (vp->w / 2)
#define OPT_YC (vp->h / 2)

/* drawMainMenuOption @0x3d8bc la llama con (screenW/2 - 0x8c, screenH/2 - 0x54)
 * -> caja y = 160-0x54 = 0x4c. */
#define OPT_BOX_W 0x118
#define OPT_BOX_H 0xc4           /* no-pad (isPad()==0 en PC) */
#define OPT_BOX_X (OPT_XC - OPT_BOX_W / 2)   /* 480/2 - 0x8c = 100 */
#define OPT_BOX_Y 0x4c
#define OPT_ROW0_DY 0x1b
#define OPT_ROW_STEP 0x24
#define OPT_TOGGLE_W 0x46
#define OPT_TOGGLE_H 0x14

/* colores del motor */
#define OPT_COL_LABEL 0xded7de   /* DAT de drawMainMenu (mainmenu.c) */
#define OPT_COL_DIM 0x8a8fb4     /* color version (drawGameTitle) */
#define OPT_COL_TITLE 0xded7de

static const char *SA_NAMES[SA_COUNT] = {
    "UP", "DOWN", "LEFT", "RIGHT", "CONFIRM", "CANCEL", "ATTACK", "MINIMAP",
    "DIALOG"
};

static int opt_n_rows(const OptionsMenu *m)
{
    if (m->page == OPT_PAGE_GAME)
        return 5;
    if (m->page == OPT_PAGE_PORT)
        return 8;
    return SA_COUNT;
}

/* Paginas PORT/KEYS (adicion del port, la 5a fila original era touch-only):
 * 2 columnas con el MISMO ritmo de filas que la pagina de juego (step 0x24,
 * toggles 0x46x0x14) para que nada quede apretado y que la ultima fila
 * quepa dentro de la caja. El toggle de la col 1 desborda 6px el borde derecho de
 * la caja, igual que el original (0xd7+0x46 > 0x118). */
static int opt_rows_per_col(int page)
{
    if (page == OPT_PAGE_GAME)
        return 5;
    if (page == OPT_PAGE_PORT)
        return 4;
    return 5;
}

static int opt_col_label_dx(int col) { return col ? 0x9e : 0x10; }
static int opt_col_toggle_dx(int col) { return col ? 0xd8 : 0x50; }

static int opt_row_y(int page, int i)
{
    return OPT_BOX_Y + OPT_ROW0_DY + (i % opt_rows_per_col(page)) * OPT_ROW_STEP;
}

/* valores de cada fila: escribe buf y devuelve tipo. */
enum { OR_TOGGLE = 0, OR_ENTER, OR_CYCLE, OR_ADJ };
static int opt_value(const OptionsMenu *m, int row, char *buf, int cap)
{
    const Settings *s = settings_get();
    if (m->page == OPT_PAGE_GAME) {
        switch (row) {
        case 0: snprintf(buf, cap, s->vibration ? "ON" : "OFF"); return OR_TOGGLE;
        case 1: snprintf(buf, cap, s->minimap ? "ON" : "OFF"); return OR_TOGGLE;
        case 2: snprintf(buf, cap, s->music ? "ON" : "OFF"); return OR_TOGGLE;
        case 3: snprintf(buf, cap, s->sfx ? "ON" : "OFF"); return OR_TOGGLE;
        default: snprintf(buf, cap, "PORT >"); return OR_ENTER;
        }
    }
    if (m->page == OPT_PAGE_PORT) {
        switch (row) {
        case 0: snprintf(buf, cap, s->fullscreen ? "ON" : "OFF"); return OR_TOGGLE;
        case 1: snprintf(buf, cap, s->vsync ? "ON" : "OFF"); return OR_TOGGLE;
        case 2:
            snprintf(buf, cap, "%dx %dx%d", s->win_scale,
                     480 * s->win_scale, 320 * s->win_scale);
            return OR_CYCLE;
        case 3:
            snprintf(buf, cap, s->filter ? "BILINEAR" : "POINT");
            return OR_CYCLE;
        case 4: snprintf(buf, cap, "%d/10", s->bgm_vol); return OR_ADJ;
        case 5: snprintf(buf, cap, "%d/10", s->sfx_vol); return OR_ADJ;
        case 6: snprintf(buf, cap, s->debug_overlay ? "ON" : "OFF"); return OR_TOGGLE;
        default: snprintf(buf, cap, "KEYS >"); return OR_ENTER;
        }
    }
    snprintf(buf, cap, "%s", sa_key_name(s->keys[row]));
    return OR_ENTER;   /* confirm = re-capturar */
}

static const char *opt_label(int page, int row)
{
    static const char *game_labels[5];
    static const char *port_labels[8];
    if (page == OPT_PAGE_GAME) {
        game_labels[0] = strtable_get(20);   /* "Vibration" */
        game_labels[1] = strtable_get(21);   /* "Mini Map" */
        game_labels[2] = "Music";            /* sin entrada en strtable */
        game_labels[3] = strtable_get(22);   /* "Sound Effects" */
        game_labels[4] = "PORT OPTIONS";
        return game_labels[row];
    }
    if (page == OPT_PAGE_PORT) {
        port_labels[0] = "FULLSCREEN";
        port_labels[1] = "V-SYNC";
        port_labels[2] = "RESOLUTION";
        port_labels[3] = "FILTER";
        port_labels[4] = "MUSIC VOL";
        port_labels[5] = "SFX VOL";
        port_labels[6] = "DEBUG";
        port_labels[7] = "KEYS >";
        return port_labels[row];
    }
    return SA_NAMES[row];
}

static void opt_set_apply(OptionsMenu *m, int flag) { m->apply |= flag; }

static void opt_toggle_music(OptionsMenu *m, Audio *audio)
{
    Settings *s = settings_mut();
    s->music ^= 1;
    if (!s->music) {
        audio_stop_bgm(audio);          /* BGM_StopMusic */
    } else {
        int last = audio_get_last_bgm(audio);
        audio_play_bgm(audio, last >= 0 ? last : 0);   /* play(track,1) */
    }
    (void)m;
}

/* confirm sobre la fila actual (optionDataKey @0x3d660 caso 0x34/0x37). */
static void opt_activate(OptionsMenu *m, Audio *audio)
{
    Settings *s = settings_mut();
    if (m->page == OPT_PAGE_GAME) {
        switch (m->cursor[m->page]) {
        case 0:
            s->vibration ^= 1;
            /* vib(500): JNI Android; no-op en PC (documentado). */
            break;
        case 1:
            s->minimap ^= 1;
            break;
        case 2:
            opt_toggle_music(m, audio);
            break;
        case 3:
            s->sfx ^= 1;
            if (s->sfx)
                audio_play_sfx(audio, 0x1b);   /* case 3: play(0x1b) */
            break;
        default:
            m->page = OPT_PAGE_PORT;
            break;
        }
        return;
    }
    if (m->page == OPT_PAGE_PORT) {
        switch (m->cursor[m->page]) {
        case 0:
            s->fullscreen ^= 1;
            opt_set_apply(m, OPT_APPLY_FULLSCREEN | OPT_APPLY_WINDOW);
            break;
        case 1:
            s->vsync ^= 1;
            opt_set_apply(m, OPT_APPLY_VSYNC);
            break;
        case 2:
            s->win_scale = (s->win_scale >= 4) ? 1 : s->win_scale + 1;
            opt_set_apply(m, OPT_APPLY_WINDOW);
            break;
        case 3:
            s->filter ^= 1;
            opt_set_apply(m, OPT_APPLY_FILTER);
            break;
        case 4:
            if (s->bgm_vol < 10) s->bgm_vol++;
            opt_set_apply(m, OPT_APPLY_AUDIO);
            break;
        case 5:
            if (s->sfx_vol < 10) s->sfx_vol++;
            opt_set_apply(m, OPT_APPLY_AUDIO);
            break;
        case 6:
            s->debug_overlay ^= 1;
            break;
        default:
            m->page = OPT_PAGE_KEYS;
            break;
        }
        return;
    }
    /* pagina teclas: entrar en modo captura */
    m->capture = m->cursor[OPT_PAGE_KEYS];
}

static void opt_adjust(OptionsMenu *m, int dir, Audio *audio)
{
    Settings *s = settings_mut();
    int row = m->cursor[m->page];
    if (m->page != OPT_PAGE_PORT)
        return;
    (void)audio;
    switch (row) {
    case 2:
        s->win_scale += dir;
        if (s->win_scale < 1) s->win_scale = 4;
        if (s->win_scale > 4) s->win_scale = 1;
        opt_set_apply(m, OPT_APPLY_WINDOW);
        break;
    case 3:
        s->filter = (s->filter + 1) & 1;
        opt_set_apply(m, OPT_APPLY_FILTER);
        break;
    case 4:
        s->bgm_vol += dir;
        if (s->bgm_vol < 0) s->bgm_vol = 0;
        if (s->bgm_vol > 10) s->bgm_vol = 10;
        opt_set_apply(m, OPT_APPLY_AUDIO);
        break;
    case 5:
        s->sfx_vol += dir;
        if (s->sfx_vol < 0) s->sfx_vol = 0;
        if (s->sfx_vol > 10) s->sfx_vol = 10;
        opt_set_apply(m, OPT_APPLY_AUDIO);
        break;
    default:
        break;
    }
}

void optionsmenu_key(OptionsMenu *m, int key, Audio *audio)
{
    if (key == 0)
        return;
    int n = opt_n_rows(m);
    if (key == -1 || key == 0x32) {          /* arriba */
        int c = m->cursor[m->page];
        m->cursor[m->page] = (c == 0) ? n - 1 : c - 1;
        return;
    }
    if (key == -2 || key == 0x38) {          /* abajo */
        int c = m->cursor[m->page];
        m->cursor[m->page] = (c == n - 1) ? 0 : c + 1;
        return;
    }
    if (key == OPT_KEY_LEFT) {
        opt_adjust(m, -1, audio);
        return;
    }
    if (key == OPT_KEY_RIGHT) {
        opt_adjust(m, 1, audio);
        return;
    }
    if (key == -0x10 || key == 0x30) {       /* back */
        if (m->page == OPT_PAGE_GAME) {
            /* optionDataKey @0x3d778: saveOption + play(0x1c) +
             * setGameStatusGameMenu(7). */
            settings_save();
            audio_play_sfx(audio, 0x1c);
            m->pending = 1;
        } else {
            m->page = m->page == OPT_PAGE_KEYS ? OPT_PAGE_PORT : OPT_PAGE_GAME;
        }
        return;
    }
    if (key == -5 || key == 0x35)            /* confirmar */
        opt_activate(m, audio);
}

void optionsmenu_capture(OptionsMenu *m, int keycode, Audio *audio)
{
    if (m->capture < 0 || keycode <= 0)
        return;
    if (keycode != OPT_KEY_ESC)               /* ESC cancela la captura */
        settings_mut()->keys[m->capture] = keycode;
    m->capture = -1;
    (void)audio;
}

int optionsmenu_capture_active(const OptionsMenu *m) { return m->capture >= 0; }

/* drawMainMenuOption @0x3d8bc + drawOptionData @0x3944c. */
void optionsmenu_paint(OptionsMenu *m, Canvas *vp, UiTextList *text,
                       Audio *audio)
{
    grp_set_color(0);
    grp_fill_box(vp, 0, 0, OPT_SCREEN_W, OPT_SCREEN_H, 0, 0);

    /* caja de titulo: drawGameUIWidthBox(0, 0x14, 0x96, 0) + string
     * (0x4b, 0x1e, align 4). 'SETTINGS' (str 14) como la pantalla propia. */
    grp_ui_width_box(vp, m->base0, m->base0_w, m->base0_h, 0, 0x14, 0x96);
    const char *title = (m->page == OPT_PAGE_GAME)
                            ? (strtable_get(14) ? strtable_get(14) : "SETTINGS")
                            : (m->page == OPT_PAGE_PORT ? "PORT OPTIONS"
                                                        : "KEY BINDINGS");
    uitext_push(text, title, 0x4b, 0x1e, 4, OPT_COL_TITLE);

    /* caja de datos: drawGameUIBox @0x71670 case 0 (skin 9-slice 30x30 de
     * base_1.png, fill 0x040f1f alpha 0xcc) -> grp_ui_box 1:1. */
    grp_ui_box(vp, m->base1, m->base1_w, m->base1_h, OPT_BOX_X, OPT_BOX_Y,
               OPT_BOX_W, OPT_BOX_H, 0, 0x040f1f, 0xcc);

    int n = opt_n_rows(m);
    int rpc = opt_rows_per_col(m->page);
    for (int i = 0; i < n; i++) {
        int col = i / rpc;
        int ry = opt_row_y(m->page, i);
        int tx = OPT_BOX_X + opt_col_toggle_dx(col);
        grp_ui_width_box_case(vp, m->base0, m->base0_w, m->base0_h, tx, ry,
                              OPT_TOGGLE_W, 0x14);
        char val[32];
        opt_value(m, i, val, sizeof val);
        uitext_push(text, val, tx + OPT_TOGGLE_W / 2, ry + 6, 1, OPT_COL_LABEL);
        const char *label = opt_label(m->page, i);
        if (label)
            uitext_push(text, label, OPT_BOX_X + opt_col_label_dx(col), ry,
                        4, i == m->cursor[m->page] ? 0xffffff : OPT_COL_DIM);
    }
    if (m->page == OPT_PAGE_PORT)
        uitext_push(text, "LEFT/RIGHT ADJUST   ENTER SELECT", OPT_XC, 0x104,
                    4, OPT_COL_DIM);
    else if (m->page == OPT_PAGE_KEYS)
        uitext_push(text, "ENTER REBIND   ESC BACK", OPT_XC, 0x104, 4,
                    OPT_COL_DIM);
    if (m->capture >= 0)
        uitext_push(text, "PRESS A KEY (ESC CANCELS)", OPT_XC, 0x108, 1,
                    0xe7ad60);
    (void)audio;
}

int optionsmenu_pending(const OptionsMenu *m) { return m->pending; }
void optionsmenu_clear_pending(OptionsMenu *m) { m->pending = 0; }
int optionsmenu_take_apply(OptionsMenu *m)
{
    int a = m->apply;
    m->apply = 0;
    return a;
}

OptionsMenu *optionsmenu_init(const char *assets_root)
{
    OptionsMenu *m = calloc(1, sizeof *m);
    char p[512];
    snprintf(p, sizeof p, "%s/img/base/base_0.png", assets_root);
    m->base0 = image_load_png(p, &m->base0_w, &m->base0_h);
    snprintf(p, sizeof p, "%s/img/base/base_1.png", assets_root);
    m->base1 = image_load_png(p, &m->base1_w, &m->base1_h);
    m->capture = -1;
    return m;
}

void optionsmenu_free(OptionsMenu *m)
{
    free(m->base0);
    free(m->base1);
    free(m);
}
