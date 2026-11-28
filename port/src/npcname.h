/* npcname.h — etiquetas de nombre de NPC: drawNPCName @0x57eb0
 * (Ghidra 0x67eb0).
 *
 * Condiciones exactas del asm:
 *   u[0xa6] == 2 (NPC) y CHAR_DATA[charIdx*0x1a + 0x12] == 1 (s16; solo
 *   53 charIdx: portales, cajas, NPCs con nombre; monstruos no).
 *   withinRange(u92,u94,lider92,lider94) < 0x1901 (dist^2 < 6401 = 80 px).
 * Focused: el lider pisa una de las 4 tiles laterales del NPC (probe =
 * DIRVEC[0,2,4,6], la tabla dirvec @ELF 0x7d8c0 que el asm recorre con
 * paso 4 sobre pares (dx,dy)) Y el tile frontal del lider (DIRVEC[u[0x97]])
 * ocupa al NPC. Ambas comprobaciones via ocupantes del board (+0x472c).
 * Caja: GRP_FillBox(cx, y, textW+10, 0x12, 4, 2) negra a alpha 0x99; borde
 * GRP_DrawBox(cx, y, textW+8, 0x10, 4, 2) color focused 0x63d2 : 0x5e5e5e;
 * texto centrado (align 4) en (cx, y-1), color 0xd1b0ff : 0xababab.
 * Nombre = getLocalizedString(CHAR_NAME[charIdx*0x39 + 8]) — clave
 * "KEY_STR_n" resuelta por strtable (GL_DrawString @0x7c414 la resuelve
 * dentro). El ancho de texto usa getImageStringLength del motor (fuente
 * bitmap ~6 px/char en font type 1; aproximacion documentada).
 */
#ifndef NPCNAME_H
#define NPCNAME_H

#include <stdint.h>

typedef struct {
    int show;          /* pasa las condiciones de drawNPCName */
    int focused;       /* lider adyacente + NPC en tile frontal */
    int cx, y;         /* centro-x y top-y de la placa (coords canvas) */
    int text_w;        /* ancho estimado del texto (px) */
    char name[64];     /* texto resuelto (UTF-8) */
} NpcNamePlate;

/* Decision pura de drawNPCName (testable sin assets):
 *   u, leader   = records de 0x1e0 del pool
 *   board       = struct de mapa del motor (ocupantes en +0x472c)
 *   board_stride= celdas por columna (0x33 en el motor)
 *   cam_x/cam_y = esquina del viewport en pixeles
 * Devuelve out->show = 1 si hay que pintar la placa. */
int npc_name_plate(const unsigned char *u, const unsigned char *leader,
                   const unsigned char *board, int board_stride,
                   int cam_x, int cam_y, NpcNamePlate *out);

#endif
