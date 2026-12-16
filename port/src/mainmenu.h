/* mainmenu.h — menu principal 1:1 (rebanada R1 del ROADMAP, consume FALLOS #9).
 *
 * Fuente original (espacio Ghidra = ELF + 0x10000):
 *   estado 7 de gameMenuStatus (openPaint @0x50ccc jumptable ELF 0x40cfe):
 *     drawMainMenuBG @0x392b4 + drawMainMenu @0x39338
 *     + mainMenuTouch @0x3a3d0 + mainMenuKey @0x3a324 (si popupType==0).
 *   drawMainMenuBG: FillBox negro full + open_0 a SetScale(3)=1.3x centrado
 *     en (xc,yc) + open_1 a 1.3x en (xc+0x31, yc-2).
 *   drawMainMenu: 4 cajas drawGameUIWidthBox @0x71964 tipo 0xf (200 px,
 *     skin base_0.png franja y32: cap 27 + tile 7 + cap 27, alto 32) en
 *     (screenW-0xe2, yc-0x5b + i*0x32); texto KEY_STR_0..3 color 0xded7de
 *     via GL_DrawString @0x7c414 en (screenW-0x7e, y+0x10) align 4;
 *     GRP_DrawImage @0x7964a de open_6 (Facebook) en (0x28, screenH-0x28)
 *     align 4. GL_SetFontType(3) para el menu, (1) al salir: el original
 *     usa la fuente del SISTEMA via JNI (GL_CreateTextTexture); el port usa
 *     la fuente default de raylib (sustitucion documentada en ENV.md).
 *   mainMenuKey @0x3a324: cursor byte @0x10edf0; teclas -1/0x32 arriba,
 *     -2/0x38 abajo (wrap 0..3), -5/0x35 confirmar = play(0x1b) +
 *     setGameStatusGameMenu(tabla[cursor]), -0x10/0x30 -> estado 6 (titulo).
 *     Tabla de destinos @Ghidra 0x87788 (ELF 0x77788) = {8,9,10,11,12}.
 *   mainMenuTouch @0x3a3d0: tap en caja i = confirmar i (tabla); zona
 *     (screenW-0x24, 4, 31, 31) -> estado 6; zona (0, screenH-0x3c, 60, 60)
 *     (el open_6) -> gotoFaceBook().
 *
 * Adaptaciones documentadas:
 *   - teclas: Up/Down = -1/-2, Enter/Espacio = -5, Esc/Backspace = -0x10
 *     (el original admite ademas el keypad 2/8/5/0 de teclado fisico).
 *   - touch = click de raton (se procesa al SOLTAR, como readyTouchPress).
 *   - drawCancelButton @0x70bdc solo se dibuja con isThisTouchPhone()==1;
 *     el port (escritorio) no lo dibuja ni activa su zona.
 *   - gotoFaceBook(): el original abre la pagina de Facebook via JNI; en el
 *     port la zona no hace nada (documentado).
 *   - destinos: 6 -> boot_reenter_title (titulo re-anima, counter=0);
 *     8 (NEW GAME) -> puente a la seleccion de heroe provisional hasta
 *     portar drawNewGame @0x4af70 (R2); 9/10/11/12 sin port todavia
 *     (fallo #9/#11): el menu permanece.
 */
#ifndef MAINMENU_H
#define MAINMENU_H

#include "raster.h"
#include "uitext.h"

typedef struct Audio Audio;

struct MainMenu {
    unsigned char cursor;        /* 0x10edf0 (GOT 0x8925c) */
    int pending;                 /* setGameStatusGameMenu pendiente */

    uint8_t *base0;              /* base_imgs[0] @0x11c7b4: skin de las cajas */
    int base0_w, base0_h;
    int w, h;                    /* canvas real (UI dinamica; default 480x320) */
};

typedef struct MainMenu MainMenu;

MainMenu *mainmenu_init(const char *assets_root);
void mainmenu_free(MainMenu *m);

/* mainMenuKey @0x3a324 con un codigo de tecla del motor. */
void mainmenu_key(MainMenu *m, Audio *audio, int key);

/* mainMenuTouch @0x3a3d0 con el punto de contacto (release) en canvas. */
void mainmenu_touch(MainMenu *m, Audio *audio, int tx, int ty);

/* drawMainMenuBG @0x392b4 + drawMainMenu @0x39338 (1 frame). */
void mainmenu_paint(MainMenu *m, Canvas *vp, UiTextList *text);

/* setGameStatusGameMenu pendiente (0 = nada; 6/8/9/10/11/12). */
int mainmenu_pending(const MainMenu *m);
void mainmenu_clear_pending(MainMenu *m);

#endif
