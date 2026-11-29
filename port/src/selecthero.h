/* selecthero.h — estado 0x17 de gameMenuStatus: seleccion de personaje.
 *
 * Base 1:1 (jumptable de openPaint @0x50ccc: bloque ELF 0x40fd8):
 *   drawSelectHero @0x40adc + selectHeroTouch @0x3a7b0
 *   + selectWeaponKey @0x3a938 (handler de teclado del estado).
 * Entrada (setGameStatusGameMenu case 0x17 @0x29eac bloque 0x2a0b8):
 *   heroSel=0, dialogImgNumber=0, loadDialogHeadImg(), addNewUnit(0*6,0).
 * El flujo real del motor: NEW GAME (estado 7) -> estado 8 = seleccion de
 * slot de guardado (drawNewGame @0x4af70, sin port: fallo #10) -> slot
 * vacio -> estado 0x17. En el port NEW GAME entra aqui directamente
 * (puente documentado en rayapp.c).
 *
 * drawSelectHero (SCRWIDTH=0x1ec190, CY=0x1ec184, CX=0x1ec188):
 *   1. GRP_DrawImage(dialogHeadImg, 0, SCRHEIGHT, 6, 1)  retrato fondo-izq
 *   2. drawDarkBackground @0x501b4: base_49 (480x320 negro con vineta
 *      alpha 51..231) centrado en (CX,CY) align 4 (o fill negro alpha 0x7d
 *      en deviceType 2; el port usa la imagen real).
 *   3. drawGameUIWidthBox(0, 0x14, 0xd2, 0, 0x11) caja titulo (skin base_0
 *      caso 0x11 @ELF 0x619e6: edge 6, slice 0x14, tile 8, src (0x3c,0),
 *      alpha 0xb2).
 *   4. GRP_SetColor(0x94a6c4); GL_SetFontType(3); GL_DrawString("KEY_STR_5"
 *      @pool, 0x69, 0x1e, 4) = "CHARACTER"; GL_SetFontType(2).
 *   5. drawGameUIBox(SCRWIDTH-0xfa, CY-0x64, 0xdc, 200, 0, 0) panel derecho
 *      (skin base_1 caso 0, fill 0x040f1f alpha 0xcc).
 *   6. GL_SetFontType(2); GRP_SetColor(0xef7d6b); drawThickString @0x61e82
 *      (HERO_STR @0xb7e4c + sel*0x10 = "KEY_STR_261/262/263", SCRWIDTH-0x8c,
 *      CY-0x4b, 4) = nombre 2 veces (x+1 y x).
 *   7. if (tmpHeroUnit) drawUnit(tmpHeroUnit, SCRWIDTH-0x8c, CY-0x14, 0)
 *      preview paperdoll top-left.
 *   8. GL_SetFontType(1); drawSimpleText @0x622ac (HERO_FEATURE_STRING
 *      @0x100241 + sel*0x9d = "HERO_0/1/2", SCRWIDTH-0xe6, CY-0xa, 0xb4, 5,
 *      0, 0xceb67b): GL_DrawMultiString @0x7c4f4 hace wrap a 0xb4 px, max 5
 *      lineas (textura pre-renderizada por el sistema Android).
 *   9. GRP_DrawImage(base_38, SCRWIDTH-0xe1, CY+0x46, 4, 1) flecha izq;
 *      GRP_DrawImage(base_39, SCRWIDTH-0x37, CY+0x46, 4, 1) flecha der.
 *  10. dots i=0..2: GRP_DrawSubImage(x, CY+0x46, 6, 6, base_4,
 *      sx=(sel==i)?0:6, 0, 4, 1) con x = SCRWIDTH-0xa4+i*0xf.
 *  11. drawGameUIWidthBox(SCRWIDTH-0xf0, CY+0x6e, 200, 0, 0xf) boton Select.
 *  12. GRP_SetColor(0xded7de); GL_SetFontType(3); GL_DrawString("KEY_STR_6",
 *      SCRWIDTH-0x8c, CY+0x7e, 4) = "Select"; GL_SetFontType(2);
 *      drawCancelButton @0x60bdc (touch-only, omitido en PC).
 *
 * selectHeroTouch @0x3a7b0 (al SOLTAR, closePointToRect):
 *   der (SCRWIDTH-0x4b, CY+0x32, 0x28, 0x28): sel=(sel==2)?0:sel+1
 *   izq (SCRWIDTH-0xf5, CY+0x32, 0x28, 0x28): sel=(sel==0)?2:sel-1
 *   ambas -> dialogImgNumber=sel + loadDialogHeadImg + deleteUnit +
 *            addNewUnit(sel*6,0) [+0xc9]=0 [+0x82]=0. Sin SFX.
 *   confirm (SCRWIDTH-0xf0, CY+0x6e, 200, 0x20): dialogImgNumber=0,
 *      freeDialogHeadImg, deleteUnit, selectUnitId=sel, setLoadType(1).
 *      Sin SFX.
 *   cancel (SCRWIDTH-0x1f, 0, 0x1f, 0x1f): liberar retrato/unit,
 *      setGameStatusGameMenu(8) (seleccion de slot, fallo #10), play(0x1c).
 *
 * selectWeaponKey @0x3a938: -3/0x34 izq, -4/0x36 der (recarga, sin SFX),
 *   -5/0x35 confirm (setLoadType(1) + play(0x1b)),
 *   -0x10/0x30 cancel (estado 8 + play(0x1c)).
 *
 * Sustituciones documentadas:
 *   - GL_SetFontType 0..3 -> unica fuente del front-end (ver ENV.md).
 *   - drawUnit -> paperdoll_draw_frame con el contador de unidad real
 *     (u16@0xac, updateUnitActionCount @0x68ecc): frame = contador % bloque
 *     del estado -> idle animado en bucle, igual que drawUnit.
 *   - wrap del texto: el original lo hace el render de texto de Android
 *     (GL_CreateMultiTextTexture); el port parte por palabras a ~30
 *     caracteres (180 px / 6 px de avance de la fuente 5x7), max 5 lineas,
 *     interlineado 10 px.
 *   - cancel del touch vuelve al MENU PRINCIPAL en el port (el original
 *     vuelve a la seleccion de slot, estado 8, sin port: fallo #10).
 *   - drawCancelButton omitido (isThisTouchPhone()==0 en escritorio); en PC
 *     ESC/Backspace = cancel.
 */
#ifndef SELECTHERO_H
#define SELECTHERO_H

#include "raster.h"
#include "uitext.h"

typedef struct Audio Audio;

#include "paperdoll.h"

typedef struct SelectHero SelectHero;

/* resultado de selecthero_touch / selecthero_key */
enum {
    SELH_NONE = 0,   /* fuera de zona / tecla no manejada */
    SELH_CHANGED,    /* sel cambio: recargar paperdoll (addNewUnit(sel*6)) */
    SELH_CONFIRM,    /* selectUnitId=sel + setLoadType(1) */
    SELH_CANCEL      /* volver atras (estado 8 del motor) */
};

SelectHero *selecthero_init(const char *assets_root);
void selecthero_free(SelectHero *m);

/* Entrada al estado (setGameStatusGameMenu case 0x17 @0x2a0b8):
 * heroSel=sel, dialogImgNumber=sel, loadDialogHeadImg(). El paperdoll lo
 * recarga rayapp (addNewUnit). */
void selecthero_enter(SelectHero *m, int *sel);

/* selectWeaponKey @0x3a938 con un codigo de tecla del motor. */
int selecthero_key(SelectHero *m, Audio *audio, int key, int *sel);

/* selectHeroTouch @0x3a7b0 con el punto de contacto (release) en canvas. */
int selecthero_touch(SelectHero *m, Audio *audio, int tx, int ty,
                     int *sel);

/* drawSelectHero @0x40adc (1 frame). pd puede ser NULL (tmpHeroUnit==0). */
void selecthero_paint(SelectHero *m, Canvas *vp, UiTextList *text, int sel,
                      const Paperdoll *pd);

#endif
