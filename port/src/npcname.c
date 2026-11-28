#include "npcname.h"

#include <stdio.h>
#include <string.h>

#include "gamedata.h"
#include "strtable.h"

/* dirvec @ELF 0x7d8c0 (Ghidra 0x8d8c0): 8 dirs x (dx,dy) s8, 0=abajo
 * antihorario. drawNPCName recorre los probes con paso 4 bytes: dirs
 * 0,2,4,6 = las 4 tiles laterales del NPC; el frente del lider usa el
 * par de su direccion u[0x97] (offset dir*2). */
static const signed char DIRVEC[8][2] = {
    { 0, 1}, {-1, 1}, {-1, 0}, {-1,-1}, { 0,-1}, { 1,-1}, { 1, 0}, { 1, 1}
};

#define NPCNAME_RANGE2 0x1901   /* dist^2 < 6401 (~80 px), literal del asm */
#define NPCNAME_TILE 18         /* cPtO: 18 px por tile */

static int cpto(int px) { return px / NPCNAME_TILE; }

static int board_occ(const unsigned char *board, int stride, int tx, int ty)
{
    return (signed char)board[tx * stride + ty + 0x472c];
}

static int char_name_flag(int char_idx)
{
    if (char_idx < 0)
        return 0;
    return (signed short)*(const unsigned short *)
        (CHAR_DATA + (size_t)char_idx * 0x1a + 0x12) == 1;
}

int npc_name_plate(const unsigned char *u, const unsigned char *leader,
                   const unsigned char *board, int board_stride,
                   int cam_x, int cam_y, NpcNamePlate *out)
{
    memset(out, 0, sizeof *out);

    /* rama de entrada: solo NPC (u+0xa6 == 2) con flag de nombre CHAR_DATA. */
    if (*(const short *)(u + 0xa6) != 2)
        return 0;
    int char_idx = *(const short *)(u + 2);
    if (!char_name_flag(char_idx))
        return 0;

    /* withinRange(dist^2 al lider) < 0x1901. */
    int dx = (int)*(const short *)(u + 0x92) - (int)*(const short *)(leader + 0x92);
    int dy = (int)*(const short *)(u + 0x94) - (int)*(const short *)(leader + 0x94);
    if (dx * dx + dy * dy >= NPCNAME_RANGE2)
        return 0;

    /* Nombre: clave en CHAR_NAME[charIdx*0x39 + 8] ("261" / "KEY_STR_192"). */
    char key[64];
    snprintf(key, sizeof key, "%s", (const char *)(CHAR_NAME + (size_t)char_idx * 0x39 + 8));
    const char *name = strtable_get_key(key);
    if (!name)
        name = key;
    snprintf(out->name, sizeof out->name, "%s", name);
    out->text_w = (int)strlen(name) * 6;   /* getImageStringLength aprox. */

    /* focused: alguna tile lateral del NPC ocupa al LIDER y la frontal del
     * lider ocupa al NPC. */
    int ntx = cpto(*(const short *)(u + 0x92));
    int nty = cpto(*(const short *)(u + 0x94));
    int ltx = cpto(*(const short *)(leader + 0x92));
    int lty = cpto(*(const short *)(leader + 0x94));
    int leader_idx = leader[0];
    int npc_idx = u[0];

    int adjacent = 0;
    for (int k = 0; k < 4; k++) {
        int px = ntx + DIRVEC[k * 2][0];
        int py = nty + DIRVEC[k * 2][1];
        if (px < 0 || py < 0)
            continue;
        if (board_occ(board, board_stride, px, py) == leader_idx) {
            adjacent = 1;
            break;
        }
    }
    int facing = leader[0x97];
    if (facing < 0 || facing > 7)
        facing = 0;
    int ftx = ltx + DIRVEC[facing][0];
    int fty = lty + DIRVEC[facing][1];
    int facing_npc = 0;
    if (ftx >= 0 && fty >= 0)
        facing_npc = (board_occ(board, board_stride, ftx, fty) == npc_idx);
    out->focused = adjacent && facing_npc;

    /* Placa: centro-x = px - cam_x, top = py - cam_y (texto a y-1). */
    out->cx = *(const short *)(u + 0x92) - cam_x;
    out->y = *(const short *)(u + 0x94) - cam_y;
    out->show = 1;
    return 1;
}
