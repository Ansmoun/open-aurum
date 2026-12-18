/* optionsmenu.h: estado 10 del motor (SETTINGS del menu principal).
 *
 * Base 1:1: drawMainMenuOption @0x3d8bc (caja titulo drawGameUIWidthBox
 * (0,0x14,0x96) + drawCancelButton touch-only + drawOptionData @0x3944c:
 * caja drawGameUIBox 0x118 x 0xc4 con 5 filas, labels GL_DrawString y
 * toggles drawGameUIWidthBox 0x46x0x14 con valores por drawImageAlphabet;
 * optionDataKey @0x3d660: cursor 0..3, back = saveOption + play(0x1c) +
 * setGameStatusGameMenu(7)).
 *
 * Sustituciones documentadas: drawImageAlphabet (bitmap font del motor) ->
 * UiTextList (fuente del front-end); drawCancelButton omitido (touch-only,
 * en PC back = ESC, igual que el menu principal).
 *
 * drawGameUIBox @0x71670 case 0 y drawGameUIWidthBox @0x71964 case 0x14
 * portados 1:1 en grp.c (skins reales: base_1.png 360x30 y base_0.png).
 *
 * Seccion PORT (autorizada por el usuario): fullscreen, vsync, resolucion,
 * filtro de texturas, volumenes, telemetria debug y mapeo de teclas. */
#ifndef OPTIONSMENU_H
#define OPTIONSMENU_H

#include "raster.h"
#include "uitext.h"

typedef struct Audio Audio;

/* codigos extra del port (el motor usa -1/-2/-5/-0x10/0x30/0x32/0x35/0x38). */
#define OPT_KEY_LEFT  -3
#define OPT_KEY_RIGHT -4

enum { OPT_PAGE_GAME = 0, OPT_PAGE_PORT = 1, OPT_PAGE_KEYS = 2 };

/* flags de aplicacion que consume rayapp (no tocar la ventana en headless). */
enum {
    OPT_APPLY_FILTER = 1,
    OPT_APPLY_WINDOW = 2,
    OPT_APPLY_FULLSCREEN = 4,
    OPT_APPLY_VSYNC = 8,
    OPT_APPLY_AUDIO = 16
};

typedef struct OptionsMenu {
    int page;
    int cursor[3];
    int capture;       /* -1: no; sino fila SA_* esperando tecla */
    int pending;       /* 0: nada; 1: volver al menu (status 7) */
    int apply;         /* bitmask OPT_APPLY_* pendiente de aplicar */
    unsigned char *base0;
    int base0_w, base0_h;
    unsigned char *base1;
    int base1_w, base1_h;
} OptionsMenu;

OptionsMenu *optionsmenu_init(const char *assets_root);
void optionsmenu_free(OptionsMenu *m);

void optionsmenu_paint(OptionsMenu *m, Canvas *vp, UiTextList *text,
                       Audio *audio);
void optionsmenu_key(OptionsMenu *m, int key, Audio *audio);
void optionsmenu_capture(OptionsMenu *m, int keycode, Audio *audio);
int optionsmenu_capture_active(const OptionsMenu *m);
int optionsmenu_pending(const OptionsMenu *m);
void optionsmenu_clear_pending(OptionsMenu *m);
int optionsmenu_take_apply(OptionsMenu *m);

#endif

/* ===== u-D8: drawMainMenuOption @0x2d8bc (ELF 0x2d8bc..0x2d92c) =====
 * Secuencia 1:1 (trazado en docs/c05_fase2_retrazado.md §106):
 *   drawGameUIWidthBox(0, 0x14, 0x96, 0, [sp]=0x11) @0x61964 (0x2d8ca);
 *   GRP_SetColor(0x94a6c4) @0x69228 (0x2d8d0, literal @0x2d930);
 *   GL_SetFontType(3) @0x6c278 (0x2d8d6);
 *   GL_DrawString("Y_STR_2" .rodata 0x75dd3, 0x4b, 0x1e, 4) @0x6c414
 *     (0x2d8e4, string via lit 0x2d934 + pc 0x2d8e8);
 *   GL_SetFontType(2) (0x2d8ea); drawCancelButton @0x60bdc (0x2d8ee);
 *   gate ldrb optionMenuDepth (GOT 0x796a8 -> 0x10ea5d) == 1 (0x2d8f8-fc):
 *     drawOptionData(CX-0x8c, CY-0x54, (s8)*(u8*)0x10edf1) @0x2944c
 *       (CX 0x1ec188 GOT 0x79210, CY 0x1ec184 GOT 0x79214, 0x10edf1
 *       GOT 0x7925c; ldrsb @0x2d910);
 *     optionDataTouch(&global 0x10edf1) @0x2d7e8 (0x2d922, pasa el
 *       PUNTERO, no el valor);
 *     optionDataKey(&global 0x10edf1) @0x2d660 (0x2d928).
 *   optionMenuDepth != 1 -> pop sin nada mas (0x2d8fc bne 0x2d92c).
 * El port de la pantalla (optionsmenu_paint) es adaptacion con layout
 * ajustado por el usuario; esta replica con hooks es el espejo 1:1 del
 * ELF para el golden.
 */
typedef struct OptMainMenu1State {
    unsigned char depth;      /* optionMenuDepth *(u8*)0x10ea5d */
    int cx;                   /* CX *(u32*)0x1ec188 */
    int cy;                   /* CY *(u32*)0x1ec184 */
    unsigned char loader_arg; /* *(u8*)0x10edf1 (ldrsb con signo) */
} OptMainMenu1State;

typedef struct OptMainMenu1Env {
    void (*draw_game_ui_width_box)(void *ud, int x, int y, int w, int a4,
                                   int stack);
    void (*grp_set_color)(void *ud, int color);
    void (*gl_set_font_type)(void *ud, int type);
    void (*gl_draw_string)(void *ud, const char *s, int x, int y, int a4);
    void (*draw_cancel_button)(void *ud);
    void (*draw_option_data)(void *ud, int x, int y, int sel);
    void (*option_data_touch)(void *ud, unsigned char *global_10edf1);
    void (*option_data_key)(void *ud, unsigned char *global_10edf1);
    void *ud;
} OptMainMenu1Env;

void opt_paint_main_menu_1to1(OptMainMenu1State *st,
                              const OptMainMenu1Env *env);
