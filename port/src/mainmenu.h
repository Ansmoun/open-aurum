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

/* ===== u-D9: drawNewGame @0x3af70 (ELF 0x3af70..0x3b050) =====
 * Secuencia 1:1 (trazado en docs/c05_fase2_retrazado.md §107):
 *   drawGameUIWidthBox(0, 0x14, 0x96, 0, [sp]=0x11) @0x61964 (0x3af80);
 *   GRP_SetColor(0x94a6c4) @0x69228 (0x3af86, literal @0x3b054);
 *   GL_SetFontType(3) @0x6c278 (0x3af8c);
 *   GL_DrawString("KEY_STR_0" .rodata via lit 0x3b058 + pc 0x3af9a,
 *     0x4b, 0x1e, 4) @0x6c414 (0x3af9a);
 *   GL_SetFontType(2) (0x3afa2). Ancla r4 = *(0x3b05c) + 0x3afac =
 *     0x79eb4 (la MISMA de paintGame2 §104; offsets NEGATIVOS con signo
 *     desde el ancla).
 *   Bucle 3 slots (i = 0..2, y = CY - 0x71 + i*0x54):
 *     drawGameUIBox(CX - 0xa0, y, 0x140, 0x50, 0, 0) @0x61670 (0x3afd2)
 *       (CX 0x1ec188 GOT 0x79210, CY 0x1ec184 GOT 0x79214);
 *     GRP_SetColor(0xffffff) @0x69228 (0x3afd8, literal @0x3b068);
 *     s16 = *(s16*)(savePos 0x110a22 + i*2) (GOT 0x79278, ldrsh
 *       @0x3afe6): != -1 -> drawSaveSlot(CX, y + 0xc, i) @0x3ad84
 *       (0x3aff6); == -1 -> GL_DrawString("Empty" .rodata via lit
 *       0x3b070 + pc 0x3b006, CX, y + 0x28, 4) (0x3b008).
 *   Bucle de resaltado (i = 0..2, y = CY - 0x2b + i*0x54): si
 *     i == *(u8*)0x10edf1 (GOT 0x7925c; ldrb @0x3b026 RELEIDO cada
 *     iteracion) -> GRP_DrawImage(*(u32*)(baseImg 0x11c7b4 + 0x18)
 *     (GOT 0x792bc; r0 [r3,#0x18] @0x3b034), CX - 0x74, y, 0) @0x6964a
 *     (0x3b03a; 4º argumento en pila = 0).
 *   drawCancelButton @0x60bdc (0x3b04a); pop.
 */
typedef struct MainMenuNewGameState {
    int cx;                  /* CX *(u32*)0x1ec188 */
    int cy;                  /* CY *(u32*)0x1ec184 */
    short save_pos[3];       /* *(s16*)(0x110a22 + i*2); -1 = Empty */
    unsigned char *p_10edf1; /* *(u8*)0x10edf1, releido cada iteracion */
    void *base_img;          /* baseImg *(u32*)0x11c7b4 (img = [ptr+0x18]) */
} MainMenuNewGameState;

typedef struct MainMenuNewGameEnv {
    void (*draw_game_ui_width_box)(void *ud, int x, int y, int w, int a4,
                                   int stack);
    void (*grp_set_color)(void *ud, int color);
    void (*gl_set_font_type)(void *ud, int type);
    void (*gl_draw_string)(void *ud, const char *s, int x, int y, int a4);
    void (*draw_game_ui_box)(void *ud, int x, int y, int w, int h, int s1,
                             int s2);
    void (*draw_save_slot)(void *ud, int x, int y, int slot);
    void (*grp_draw_image)(void *ud, void *img, int x, int y, int align);
    void (*draw_cancel_button)(void *ud);
    void *ud;
} MainMenuNewGameEnv;

void mainmenu_paint_new_game_1to1(MainMenuNewGameState *st,
                                  const MainMenuNewGameEnv *env);

#endif
