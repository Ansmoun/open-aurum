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
