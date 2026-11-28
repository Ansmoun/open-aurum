/* hud.h — HUD del campo: drawHPMPGage @0x37de2 (Ghidra 0x47de2).
 *
 * gamePlayingImg es un array de 74 punteros (loadPlayingImgs @0x603d6 carga
 * res/img/playing/playing_%d.png por indice); drawHPMPGage usa el handle
 * gamePlayingImg + 0xfc = indice 0x3f = playing_63.png (datos en handle+8).
 * El fill son slices de 2x6 px desde el tile (0x15, 0xb) para HP (type 0) o
 * (0x15, 0x5) para MP (type 1); slice impar de 1px y cap final de 2px desde
 * (0x17, srcy). El marco lo pinta el caller (funcion corrompida en el pdc):
 * aqui queda como FillBorderBox vectorial, la misma tecnica del motor
 * (drawGage @0x39d64 usa GRP_FillBorderBox/GL_FillRect). */
#ifndef HUD_H
#define HUD_H

#include "raster.h"

/* Carga playing_63.png (la hoja del gauge). 0 si fallo. */
int hud_load(const char *res_root);
void hud_free(void);

/* Marco vectorial del gauge (sustituto del drawHPMPGage del caller;
 * ancho total = fill_max + 2). */
void hud_draw_gage_frame(Canvas *vp, int x, int y, int width, int type);

/* drawHPMPGage(x, y, value, max, type): pinta el fill exactamente como el
 * asm (segments 2px + impar 1px + cap 2px, alto 6). El caller original esta
 * corrompido: type 0/1 se cablea como HP/MP en el rayapp (los tiles
 * sugieren HP/EXP). */
void hud_draw_hpmp_gage(Canvas *vp, int x, int y, int value, int max, int type);

#endif
