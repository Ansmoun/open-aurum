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
 * -> caja y = 160-0x54 = 0x4c. Tamanos ajustados por peticion del usuario
 * (el original 0x118x0xc4 se quedaba corto en PC y el titulo pegado a la
 * esquina). */
#define OPT_BOX_W 0x148
#define OPT_BOX_H 0xe0
#define OPT_BOX_X (OPT_XC - OPT_BOX_W / 2)
#define OPT_BOX_Y 0x4c
#define OPT_ROW0_DY 0x1e
#define OPT_ROW_STEP 0x26
#define OPT_TOGGLE_H 0x14

/* Geometria por pagina. drawOptionData @0x3944c (pagina GAME, 1:1): las
 * anclas de fila son CENTROS (align 4 de GRP_SetAlign @0x7ccaa centra X e
 * Y): label centrado en box_x+0x46, toggle 0x46x0x14 centrado en
 * box_x+0xd7, valor centrado en el mismo punto. Paginas PORT/KEYS
 * (adicion del port, la 5a fila original era touch-only): 2 columnas con
 * el MISMO ritmo de filas (step 0x24) y toggles 0x32 de ancho (autorizado
 * por el usuario: los 0x46 no dejaban sitio a 2 columnas en la caja de
 * 0x118); labels alineados a la izquierda, toggle centrado en +0x82/+0xf0,
 * todo dentro de la caja. */
#define OPT_TOGGLE_W_GAME 0x46
#define OPT_TOGGLE_W_PORT 0x32
#define OPT_LABEL_DX_GAME 0x46   /* centro del label (align 4) */
#define OPT_TOGGLE_CX_GAME 0xd7  /* centro del toggle */
#define OPT_LABEL_DX(col) ((col) ? 0x9a : 0x10)    /* izquierda (align 0) */
#define OPT_TOGGLE_CX(col) ((col) ? 0xf0 : 0x82)   /* centro del toggle */

/* colores del motor */
#define OPT_COL_LABEL 0xded7de   /* DAT de drawMainMenu (mainmenu.c) */
#define OPT_COL_DIM 0x8a8fb4     /* color version (drawGameTitle) */
#define OPT_COL_TITLE 0x94a6c4   /* literal @ELF 0x2d8ce de drawMainMenuOption */

static const char *SA_NAMES[SA_COUNT] = {
    "UP", "DOWN", "LEFT", "RIGHT", "CONFIRM", "CANCEL", "ATTACK", "MINIMAP",
    "DIALOG"
};

static int opt_n_rows(const OptionsMenu *m)
{
    if (m->page == OPT_PAGE_GAME)
        return 5;
    if (m->page == OPT_PAGE_PORT)
        return 9;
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
        return 5;   /* 9 filas = 5+4, mismo ritmo que la pagina de teclas */
    return 5;
}

static int opt_toggle_w(int page)
{
    return (page == OPT_PAGE_GAME) ? OPT_TOGGLE_W_GAME : OPT_TOGGLE_W_PORT;
}

/* centro Y de la fila (las anclas del original son centros). */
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
            /* sin el prefijo "2x ": no cabe en el toggle 0x32 de la pagina
             * PORT (la escala se ve en la propia ventana). */
            snprintf(buf, cap, "%dx%d", 480 * s->win_scale,
                     320 * s->win_scale);
            return OR_CYCLE;
        case 3:
            snprintf(buf, cap, s->filter ? "BILINEAR" : "POINT");
            return OR_CYCLE;
        case 4: {
            static const char *LANG_NAMES[4] = {
                "ENGLISH", "ESPANOL", "JAPANESE", "KOREAN"
            };
            int lg = s->lang;
            snprintf(buf, cap, "%s", LANG_NAMES[(lg < 0 || lg > 3) ? 0 : lg]);
            return OR_CYCLE;
        }
        case 5: snprintf(buf, cap, "%d/10", s->bgm_vol); return OR_ADJ;
        case 6: snprintf(buf, cap, "%d/10", s->sfx_vol); return OR_ADJ;
        case 7: snprintf(buf, cap, s->debug_overlay ? "ON" : "OFF"); return OR_TOGGLE;
        default: snprintf(buf, cap, "KEYS >"); return OR_ENTER;
        }
    }
    snprintf(buf, cap, "%s", sa_key_name(s->keys[row]));
    return OR_ENTER;   /* confirm = re-capturar */
}

static const char *opt_label(int page, int row)
{
    static const char *game_labels[5];
    if (page == OPT_PAGE_GAME) {
        game_labels[0] = strtable_get(20);   /* "Vibration" */
        game_labels[1] = strtable_get(21);   /* "Mini Map" */
        game_labels[2] = (strtable_get_lang() == 1) ? "Musica"
                            : "Music";   /* sin entrada en strtable */
        game_labels[3] = strtable_get(22);   /* "Sound Effects" */
        game_labels[4] = "PORT OPTIONS";
        return game_labels[row];
    }
    if (page == OPT_PAGE_PORT) {
        /* etiquetas del port (pantalla sin equivalente en el binario); ES
         * solo con lang 1, sin acentos (fuente sin glifos). */
        static const char *port_labels_en[9] = {
            "FULLSCREEN", "V-SYNC", "RESOLUTION", "FILTER", "LANGUAGE",
            "MUSIC VOL", "SFX VOL", "DEBUG", "KEYS >"
        };
        static const char *port_labels_es[9] = {
            "PANTALLA COMPLETA", "V-SYNC", "RESOLUCION", "FILTRO", "IDIOMA",
            "MUSICA VOL", "SFX VOL", "DEBUG", "TECLAS >"
        };
        const char **pl = (strtable_get_lang() == 1) ? port_labels_es
                                                     : port_labels_en;
        return pl[row];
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
        case 4: {
            s->lang = (s->lang >= 3) ? 0 : s->lang + 1;
            strtable_set_lang(s->lang);
            break;
        }
        case 5:
            if (s->bgm_vol < 10) s->bgm_vol++;
            opt_set_apply(m, OPT_APPLY_AUDIO);
            break;
        case 6:
            if (s->sfx_vol < 10) s->sfx_vol++;
            opt_set_apply(m, OPT_APPLY_AUDIO);
            break;
        case 7:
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
    case 4: {
        s->lang += dir;
        if (s->lang < 0) s->lang = 3;
        if (s->lang > 3) s->lang = 0;
        strtable_set_lang(s->lang);
        break;
    }
    case 5:
        s->bgm_vol += dir;
        if (s->bgm_vol < 0) s->bgm_vol = 0;
        if (s->bgm_vol > 10) s->bgm_vol = 10;
        opt_set_apply(m, OPT_APPLY_AUDIO);
        break;
    case 6:
        s->sfx_vol += dir;
        if (s->sfx_vol < 0) s->sfx_vol = 0;
        if (s->sfx_vol > 10) s->sfx_vol = 10;
        opt_set_apply(m, OPT_APPLY_AUDIO);
        break;
    default:
        break;
    }
}

/* confirmo PLANO (optionDataKey @0x2d660 teclas -3/0x34, §102 u-D5): los
 * mismos toggles de estado que opt_activate SIN llamadas de audio; fila 4
 * GAME: no-op en el asm (solo el ajuste togglea 0x106739). */
static void opt_activate_plain(OptionsMenu *m)
{
    Settings *s = settings_mut();
    if (m->page == OPT_PAGE_GAME) {
        switch (m->cursor[m->page]) {
        case 0:
            s->vibration ^= 1;
            break;
        case 1:
            s->minimap ^= 1;
            break;
        case 2:
            s->music ^= 1;
            break;
        case 3:
            s->sfx ^= 1;
            break;
        default:
            break;
        }
        return;
    }
    opt_activate(m, NULL);   /* paginas PORT/KEYS: extension del port */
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
    if (m->page == OPT_PAGE_GAME) {
        /* optionDataKey @0x2d660 (§102 u-D5): en la pagina GAME el asm no
         * tiene ajuste izq/der; -3/0x34 = confirmo PLANO sin audio y
         * -5/-4/0x35/0x36 = ajuste con efectos. */
        if (key == -3 || key == 0x34) {
            opt_activate_plain(m);
            return;
        }
        if (key == -5 || key == 0x35 || key == -4 || key == 0x36) {
            opt_activate(m, audio);
            return;
        }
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
            /* optionDataKey @0x2d660: saveOption + play(0x1c) +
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
    if (getenv("RAYAPP_WHITE_BG")) {
        grp_set_color(0xffffff);
        grp_fill_box(vp, 0, 0, OPT_SCREEN_W, OPT_SCREEN_H, 0, 0);
    } else {
        grp_fill_box(vp, 0, 0, OPT_SCREEN_W, OPT_SCREEN_H, 0, 0);
    }

    /* caja de titulo: drawGameUIWidthBox(0, 0x14, 0x96, 0, 0x11) @ELF
     * 0x2d8bc — MISMO caso 0x11 que la seleccion de heroe (edge 6, slice
     * 0x14, tile 8, src 0x3c, alpha 0xb2); el caso 0x10 era un error del
     * port (texto 0xded7de invisible sobre el skin claro). Ajuste del
     * usuario: mas pequeno (w 0x60) y despegado de la esquina ->
     * (0x1a, 0x16), texto centrado en el bloque. */
    grp_ui_width_box_case(vp, m->base0, m->base0_w, m->base0_h, 0x1a, 0x16,
                          0x60, 0x11);
    const char *title = (m->page == OPT_PAGE_GAME)
                            ? (strtable_get(2) ? strtable_get(2) : "SETTINGS")
                            : (m->page == OPT_PAGE_PORT ? "PORT OPTIONS"
                                                        : "KEY BINDINGS");
    uitext_push(text, title, 0x1a + 0x30, 0x16 + 0xb, 4, OPT_COL_TITLE);

    /* caja de datos: drawGameUIBox @0x71670 case 0 (skin 9-slice 30x30 de
     * base_1.png, fill 0x040f1f alpha 0xcc) -> grp_ui_box 1:1. */
    grp_ui_box(vp, m->base1, m->base1_w, m->base1_h, OPT_BOX_X, OPT_BOX_Y,
               OPT_BOX_W, OPT_BOX_H, 0, 0x040f1f, 0xcc);

    int n = opt_n_rows(m);
    int rpc = opt_rows_per_col(m->page);
    int game_page = (m->page == OPT_PAGE_GAME);
    for (int i = 0; i < n; i++) {
        int col = i / rpc;
        int ry = opt_row_y(m->page, i);
        int cx = OPT_BOX_X + (game_page ? OPT_TOGGLE_CX_GAME
                                        : OPT_TOGGLE_CX(col));
        int tw = opt_toggle_w(m->page);
        /* align 4 del original: el ancla es el centro; grp_ui_width_box_case
         * dibuja desde top-left -> convertir centro a esquina. */
        grp_ui_width_box_case(vp, m->base0, m->base0_w, m->base0_h,
                              cx - tw / 2, ry - OPT_TOGGLE_H / 2, tw, 0x14);
        char val[32];
        opt_value(m, i, val, sizeof val);
        uitext_push(text, val, cx, ry, 4, OPT_COL_LABEL);
        const char *label = opt_label(m->page, i);
        if (label) {
            int lx = OPT_BOX_X + (game_page ? OPT_LABEL_DX_GAME
                                            : OPT_LABEL_DX(col));
            uitext_push(text, label, lx, ry, game_page ? 4 : 0,
                        i == m->cursor[m->page] ? 0xffffff : OPT_COL_DIM);
        }
    }
    int es = (strtable_get_lang() == 1);
    if (m->page == OPT_PAGE_PORT)
        uitext_push(text, es ? "IZQ/DER AJUSTAR   ENTER ELEGIR"
                             : "LEFT/RIGHT ADJUST   ENTER SELECT",
                    OPT_XC, 0x110, 4, OPT_COL_DIM);
    else if (m->page == OPT_PAGE_KEYS)
        uitext_push(text, es ? "ENTER REASIGNAR   ESC VOLVER"
                             : "ENTER REBIND   ESC BACK",
                    OPT_XC, 0x110, 4, OPT_COL_DIM);
    if (m->capture >= 0)
        uitext_push(text, es ? "PULSA UNA TECLA (ESC CANCELA)"
                             : "PRESS A KEY (ESC CANCELS)",
                    OPT_XC, 0x114, 1, 0xe7ad60);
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
    /* Hook de verificacion (como RAYAPP_ASPECT): pagina inicial fija para
     * capturar una pagina sin depender del script de demo. */
    if (getenv("RAYAPP_OPT_PAGE"))
        m->page = atoi(getenv("RAYAPP_OPT_PAGE")) % 3;
    return m;
}

void optionsmenu_free(OptionsMenu *m)
{
    free(m->base0);
    free(m->base1);
    free(m);
}

/* ===== drawMainMenuOption @0x2d8bc (u-D8; trazado en optionsmenu.h y
 * §106) ===== */

void opt_paint_main_menu_1to1(OptMainMenu1State *st,
                              const OptMainMenu1Env *env)
{
    env->draw_game_ui_width_box(env->ud, 0, 0x14, 0x96, 0, 0x11);
    env->grp_set_color(env->ud, 0x94a6c4);          /* 0x2d8d0 */
    env->gl_set_font_type(env->ud, 3);              /* 0x2d8d6 */
    env->gl_draw_string(env->ud, "Y_STR_2", 0x4b, 0x1e, 4); /* 0x2d8e4 */
    env->gl_set_font_type(env->ud, 2);              /* 0x2d8ea */
    env->draw_cancel_button(env->ud);               /* 0x2d8ee */
    if (st->depth != 1)                             /* 0x2d8fa-fc */
        return;
    env->draw_option_data(env->ud, st->cx - 0x8c, st->cy - 0x54,
                          (signed char)st->loader_arg); /* 0x2d91c */
    env->option_data_touch(env->ud, &st->loader_arg);   /* 0x2d922 */
    env->option_data_key(env->ud, &st->loader_arg);     /* 0x2d928 */
}
