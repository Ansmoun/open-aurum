/* minimap.h — sistema de minimapa del juego.
 *
 * createDetailMiniMap(0) @0x494e0 (Ghidra 0x594e0): textura CPU del mapa
 * con tile = 9*0x12/-10 + 0x12 = 2 px (param 0 = version HUD):
 *   - celda transitable (board[x*0x33+y+0xd] == 0) -> fill 0xffffff 2x2;
 *   - ocupante NPC (u+0xa6 == 2) -> cuadrado 4x4 naranja 0x0ec77f
 *     (0xffb400 si isThisPortalUnit @0x6b804: charIdx 0x53..0x56, 0x58..0x68,
 *     0x104..0x10c, 0x10e..0x10f (literal 271 @0x6b848) y 0x113..0x119
 *     con resta sin signo);
 *   - capa3 == 200 (warp/eventGateCheck) -> cuadrado 4x4 rojo 0xff0000.
 * drawDetailMiniMap(x, y, 0) @0x4d30c: marco drawGameUIBox a alpha 0xcc con
 * tamano clamp 0x2d (45 px), textura recortada con scroll clampeado hacia el
 * lider (progress = full*pos/mapPixel) y marcador rojo 4x4 del lider a
 * alpha 0x7d. drawKeyInfo(0x33,...) @0x3d2bc: portado (u307,
 * minimap_draw_key_info — gate touch + tabla 0x77819 + atlas 11x11).
 * drawMiniMap @0x51098 (overlay con tecla M): fondo oscuro alpha 0x7d, caja
 * UI 200x200 centrada, cajas de zona del grupo de MAP_DATA (drawDetailMiniMap2
 * @0x3d4f8, re-trazado u315: grupo = (s16)rec+0x1c; rejilla X = CX - 0x43 +
 * 0x23*(pos%4), Y = CY - 0x3c + 0x23*(pos/4) con pos = (s16)rec+0x1e;
 * cajas FillBox mode 1 x2 + DrawBox mode 2; conector = (s16)rec+0x20 con
 * switch uqi de 10 casos; seleccionado: borde pulsante g_nGameCounter%12
 * + cara de heroe 13x14 de *(baseImg+0x64) con sx = heroID*13, align 4;
 * fallback count<=0: drawDetailMiniMap(CX-w/2, CY-h/2, 1) textura completa
 * + marcador; flag (s16)rec+0x22 == 0 -> icono gamePlayingImg+0x10c),
 * titulo con el nombre del mapa (MAP_NAME @0xbad9f, stride 0x31, clave
 * getLocalizedString) y prompt inferior (KEY_STR_192) si el grupo > 0.
 * NOTA MAP_DATA (u315): el GOT 0x79508 apunta a la base ELF 0xbe2d6 EXACTA
 * (R_ARM_RELATIVE verificado); los campos que lee drawDetailMiniMap2 son
 * s16 +0x1c (grupo), +0x1e (pos), +0x20 (dir), +0x22 (flag). La nota
 * anterior de "puntero desplazado +8" con campos +0x14..+0x1a era ERRONEA
 * (+0x14 es constante 1000 en los datos reales).
 */
#ifndef MINIMAP_H
#define MINIMAP_H

#include <stdint.h>

#include "raster.h"
#include "uitext.h"

typedef struct {
    int w, h;          /* tiles del mapa */
    int tex_w, tex_h;  /* textura: w*2 x h*2 (createDetailMiniMap(0)) */
    uint8_t *px;       /* RGBA, malloc */
} MiniMapTex;

/* isThisPortalUnit @0x5b804 (Ghidra 0x6b804): 1 si charIdx es unidad de
 * portal (rangos 0x53..0x56, 0x58..0x68, 0x104..0x10c, 0x10e..0x10f,
 * 0x113..0x119); las restas usan comparacion sin signo como el asm. */
int minimap_is_portal_unit(int char_idx);

/* createDetailMiniMap(0): necesita board (flags +0xd, ocupantes +0x472c,
 * capa3 en +0x32da), stride 0x33, y el pool para clasificar NPCs/portales. */
int minimap_build(MiniMapTex *mm, const unsigned char *board, int stride,
                  int w, int h, const unsigned char *units, int max_units);
void minimap_free(MiniMapTex *mm);

/* drawDetailMiniMap(x, y, 0): clip HUD 45x45 + marcador rojo del lider. */
void minimap_draw_hud(Canvas *vp, const MiniMapTex *mm, int x, int y,
                      int leader_px, int leader_py, int map_pixel_w,
                      int map_pixel_h);

/* drawMiniMap completo (overlay): cajas del grupo MAP_DATA del mapa actual,
 * conexiones, resaltado con pulso, nombre del mapa y prompt. map_name es la
 * clave ya resuelta (strtable); el texto va por UiTextList para raylib.
 * Devuelve 0 si el grupo del mapa es < 1 (el asm no pinta cajas). */
int minimap_draw_overlay(Canvas *vp, const MiniMapTex *mm, int cx, int cy,
                         int cur_map, int leader_px, int leader_py,
                         int facing, int tick, int map_pixel_w,
                         int map_pixel_h, const char *map_name,
                         UiTextList *text);

/* u307: drawKeyInfo(idx, x, y) @0x3d2bc..0x3d30c (0x50 B, Thumb,
 * capstone insn a insn): gate isThisTouchPhone @0x691b4 (salida si != 0,
 * bne 0x3d2fe); idx -= 0x23 y (unsigned)idx > 0x16 (bhi 0x3d2dc) deja el
 * offset en 0; si no, offset = tabla s8 de 23 bytes @.rodata 0x77819
 * (ldrsb 0x3d2da). Luego GRP_DrawSubImage @0x69618 con destino 11x11 en
 * (x,y) y sub-rect (off*11, 0). key_atlas es el campo +0x50 del struct
 * .bss 0x11c7b4 (GOT 0x792bc, R_ARM_RELATIVE addend 0x11c7b4 — baseImg
 * de la forja, cf. globals.md y contract_hud §19.1) — estado runtime que
 * el llamador suministra; atlas_w/h son las dimensiones que el binario
 * lee de la cabecera de imagen dentro de GL_DrawSubImage. */
void minimap_draw_key_info(Canvas *vp, int idx, int x, int y,
                           const unsigned char *key_atlas,
                           int atlas_w, int atlas_h);

/* Marco vectorial (sustituto de drawGameUIBox/drawGameUIWidthBox: borde 1px
 * + fill a alpha dado; el original usa 9-slice de texturas UI — deuda M3). */
void minimap_ui_box(Canvas *vp, int x, int y, int w, int h,
                    uint32_t border, uint32_t fill, int alpha_fill);

#endif
