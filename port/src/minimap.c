#include "minimap.h"

#include <stdlib.h>
#include <string.h>

#include "boot.h"
#include "gamedata.h"
#include "grp.h"

#define BOARD_STRIDE 0x33
#define BOARD_OCC 0x472c
#define BOARD_FLAGS 0xd
#define BOARD_CAPA3 0x32da
#define MM_TILE 2          /* createDetailMiniMap(0): 9*0x12/-10 + 0x12 */
#define MM_HUD_MAX 0x2d    /* clamp del HUD (45 px) */

/* isThisPortalUnit @0x5b804 (Ghidra 0x6b804): ramas exactas del asm. Entrada
 * = (short)u[2] (ldrsh [r0,#2]); literal @0x5b848 = 0x10f (271). Los rangos
 * con resta usan bhi/ble sin signo en el asm: cast (unsigned) obligatorio
 * (0x57 y 0x110..0x112 caen fuera con aritmetica sin signo). */
int minimap_is_portal_unit(int char_idx)
{
    if (char_idx < 0x10d) {
        if (char_idx < 0x104)
            return char_idx >= 0x53 &&
                   (char_idx <= 0x56 ||
                    (unsigned)(char_idx - 0x58) <= 0x10);
        return 1;                       /* 0x104..0x10c */
    }
    if (char_idx < 0x10e)
        return 0;                       /* 0x10d */
    return !(char_idx > 271 && (unsigned)(char_idx - 0x113) > 6);
}

static void put4(uint8_t *tex, int tw, int th, int x, int y, uint32_t c)
{
    for (int j = 0; j < 4; j++)
        for (int i = 0; i < 4; i++) {
            int xx = x + i, yy = y + j;
            if (xx < 0 || yy < 0 || xx >= tw || yy >= th)
                continue;
            uint8_t *p = tex + ((size_t)yy * tw + xx) * 4;
            p[0] = (uint8_t)(c >> 16);
            p[1] = (uint8_t)(c >> 8);
            p[2] = (uint8_t)c;
            p[3] = 0xff;
        }
}

int minimap_build(MiniMapTex *mm, const unsigned char *board, int stride,
                  int w, int h, const unsigned char *units, int max_units)
{
    (void)stride;
    memset(mm, 0, sizeof *mm);
    mm->w = w;
    mm->h = h;
    mm->tex_w = w * MM_TILE;
    mm->tex_h = h * MM_TILE;
    mm->px = calloc((size_t)mm->tex_w * mm->tex_h * 4, 1);
    if (!mm->px)
        return 0;

    /* GRP_FillBox(0,0,w,h) negro (calloc) + loop de tiles del board
     * column-major: fila = y, col = x. */
    for (int x = 0; x < w; x++) {
        for (int y = 0; y < h; y++) {
            int bx = x * BOARD_STRIDE + y;
            if (board[bx + BOARD_FLAGS] == 0) {
                for (int j = 0; j < MM_TILE; j++)
                    for (int i = 0; i < MM_TILE; i++) {
                        uint8_t *p = mm->px +
                            ((size_t)(y * MM_TILE + j) * mm->tex_w +
                             (x * MM_TILE + i)) * 4;
                        p[0] = p[1] = p[2] = 0xff;
                        p[3] = 0xff;
                    }
            }
            /* ocupante NPC (occ != 0x7f && >= 0, u+0xa6 == 2): cuadrado 4x4
             * en (x*2 - 1, y*2 - 1) centrado en el tile (local_54/4c arrancan
             * en -2 y el fill de tile suma +2). */
            int occ = (signed char)board[bx + BOARD_OCC];
            if (occ != 0x7f && occ >= 0 && occ < max_units) {
                const unsigned char *u = units + (size_t)occ * 0x1e0;
                if (*(const short *)(u + 0xa6) == 2) {
                    int portal = minimap_is_portal_unit(*(const short *)(u + 2));
                    put4(mm->px, mm->tex_w, mm->tex_h, x * MM_TILE - 1,
                         y * MM_TILE - 1, portal ? 0xffb400u : 0x0ec77fu);
                }
            }
            /* capa3 == 200 (warp del eventGateCheck) -> rojo. En el struct
             * del motor: u16 @+0x32da + x*0x66 + y*2 (contract_map 3). */
            unsigned short c3 = *(const unsigned short *)
                (board + BOARD_CAPA3 + (size_t)x * 0x66 + (size_t)y * 2);
            if (c3 == 200)
                put4(mm->px, mm->tex_w, mm->tex_h, x * MM_TILE - 1,
                     y * MM_TILE - 1, 0xff0000u);
        }
    }
    return 1;
}

void minimap_free(MiniMapTex *mm)
{
    free(mm->px);
    mm->px = NULL;
}

static void fill_box_alpha(Canvas *vp, int x, int y, int w, int h,
                           uint32_t c, int alpha)
{
    if (w <= 0 || h <= 0)
        return;
    for (int j = 0; j < h; j++)
        for (int i = 0; i < w; i++) {
            int xx = x + i, yy = y + j;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            int ea = alpha;
            p[0] = (uint8_t)((p[0] * (255 - ea) + ((c >> 16) & 0xff) * ea) / 255);
            p[1] = (uint8_t)((p[1] * (255 - ea) + ((c >> 8) & 0xff) * ea) / 255);
            p[2] = (uint8_t)((p[2] * (255 - ea) + (c & 0xff) * ea) / 255);
            p[3] = 0xff;
        }
}

void minimap_ui_box(Canvas *vp, int x, int y, int w, int h,
                    uint32_t border, uint32_t fill, int alpha_fill)
{
    if (w <= 0 || h <= 0)
        return;
    fill_box_alpha(vp, x, y, w, h, fill, alpha_fill);
    for (int i = 0; i < w; i++)
        for (int k = 0; k < 2; k++) {
            int xx = x + i, yy = k ? y + h - 1 : y;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = (uint8_t)(border >> 16);
            p[1] = (uint8_t)(border >> 8);
            p[2] = (uint8_t)border;
            p[3] = 0xff;
        }
    for (int j = 0; j < h; j++)
        for (int k = 0; k < 2; k++) {
            int xx = k ? x + w - 1 : x, yy = y + j;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = (uint8_t)(border >> 16);
            p[1] = (uint8_t)(border >> 8);
            p[2] = (uint8_t)border;
            p[3] = 0xff;
        }
}

void minimap_draw_hud(Canvas *vp, const MiniMapTex *mm, int x, int y,
                      int leader_px, int leader_py, int map_pixel_w,
                      int map_pixel_h)
{
    int full_w = mm->tex_w;
    int full_h = mm->tex_h;
    int show_w = full_w < MM_HUD_MAX ? full_w : MM_HUD_MAX;
    int show_h = full_h < MM_HUD_MAX ? full_h : MM_HUD_MAX;

    /* marco drawGameUIBox(x-3, y-3, show+6, show+6, 0, 8) a alpha 0xcc. */
    minimap_ui_box(vp, x - 3, y - 3, show_w + 6, show_h + 6, 0x8e7652,
                   0x25252f, 0xcc);

    /* scroll clampeado (pdc: si progress < full - show, progress gana). */
    int scroll_x = 0, scroll_y = 0;
    if (full_w > show_w) {
        int progress = full_w * leader_px / map_pixel_w;
        scroll_x = full_w - show_w;
        if (progress < scroll_x)
            scroll_x = progress;
    }
    if (full_h > show_h) {
        int progress = full_h * leader_py / map_pixel_h;
        scroll_y = full_h - show_h;
        if (progress < scroll_y)
            scroll_y = progress;
    }

    /* GRP_DrawSubImageEX(x, y, show_w, show_h, tex, scrollX, scrollY). */
    for (int j = 0; j < show_h; j++)
        for (int i = 0; i < show_w; i++) {
            int sx = scroll_x + i, sy = scroll_y + j;
            if (sx >= mm->tex_w || sy >= mm->tex_h)
                continue;
            const uint8_t *s = mm->px + ((size_t)sy * mm->tex_w + sx) * 4;
            if (s[3] == 0)
                continue;
            int xx = x + i, yy = y + j;
            if (xx < 0 || yy < 0 || xx >= vp->w || yy >= vp->h)
                continue;
            uint8_t *p = vp->px + ((size_t)yy * vp->w + xx) * 4;
            p[0] = s[0];
            p[1] = s[1];
            p[2] = s[2];
            p[3] = 0xff;
        }

    /* marcador rojo 4x4 a alpha 0x7d. */
    int mx = x + full_w * leader_px / map_pixel_w - scroll_x;
    int my = y + full_h * leader_py / map_pixel_h - scroll_y;
    fill_box_alpha(vp, mx, my, 4, 4, 0xff0000, 0x7d);
}

/* cajas del grupo (drawDetailMiniMap2): colores del literal pool del asm. */
#define MM_LINE_COL   0x8c744f
#define MM_CUR_FILL   0xcaa27c
#define MM_CUR_INNER  0xffe3a1
#define MM_CUR_BORDER 0x8e7652
#define MM_BOX_FILL   0x8a6e3c
#define MM_BOX_INNER  0xa38755
#define MM_BOX_BORDER 0x715c3c

static int map_group(int map_id)
{
    if (map_id < 0 || map_id >= (int)(sizeof MAP_DATA) / 0x24)
        return -1;
    return (int)*(const short *)(MAP_DATA + (size_t)map_id * 0x24 + 0x14);
}

static int map_pos(int map_id)
{
    return (int)*(const short *)(MAP_DATA + (size_t)map_id * 0x24 + 0x16);
}

static int map_conn(int map_id)
{
    return (int)*(const short *)(MAP_DATA + (size_t)map_id * 0x24 + 0x18);
}

static int map_flag(int map_id)
{
    return (int)*(const short *)(MAP_DATA + (size_t)map_id * 0x24 + 0x1a);
}

static void draw_line(Canvas *vp, int x0, int y0, int x1, int y1)
{
    /* todas las conexiones del switch son axis-aligned. */
    if (y0 == y1) {
        int step = (x1 >= x0) ? 1 : -1;
        for (int x = x0; x != x1 + step; x += step)
            fill_box_alpha(vp, x, y0, 1, 1, MM_LINE_COL, 255);
    } else {
        int step = (y1 >= y0) ? 1 : -1;
        for (int y = y0; y != y1 + step; y += step)
            fill_box_alpha(vp, x0, y, 1, 1, MM_LINE_COL, 255);
    }
}

int minimap_draw_overlay(Canvas *vp, const MiniMapTex *mm, int cx, int cy,
                         int cur_map, int leader_px, int leader_py,
                         int facing, int tick, int map_pixel_w,
                         int map_pixel_h, const char *map_name,
                         UiTextList *text)
{
    (void)leader_px;
    (void)leader_py;
    (void)facing;
    (void)map_pixel_w;
    (void)map_pixel_h;
    int group = map_group(cur_map);
    if (group < 1)
        return 0;

    /* drawMiniMap: fondo oscuro + caja 200x200 centrada. */
    fill_box_alpha(vp, 0, 0, vp->w, vp->h, 0x000000, 0x7d);
    minimap_ui_box(vp, cx - 100, cy - 100, 200, 200, MM_BOX_BORDER,
                   0x25252f, 0xcc);

    int x0 = cx - (mm->tex_w >> 1);
    int y0 = cy - (mm->tex_h >> 1);

    int n_maps = (int)(sizeof MAP_DATA) / 0x24;
    for (int i = 0; i < n_maps; i++) {
        if (map_group(i) != group)
            continue;
        int pos = map_pos(i);
        int bx = x0 + (pos & 3) * 0x23 - 0x43;
        int by = y0 + (pos >> 2) * 0x23 - 0x3c;

        /* conexiones (switch dir 1..10 del pdc, geometria literal). */
        int conn = map_conn(i);
        int mid_x = bx + 0xd, mid_y = by + 0xd;
        switch (conn) {
        case 1: draw_line(vp, mid_x, by, mid_x, by - 10); break;
        case 2: draw_line(vp, mid_x, by + 0x1a, mid_x, by + 0x24); break;
        case 3: draw_line(vp, bx, mid_y, bx - 10, mid_y); break;
        case 4: draw_line(vp, bx + 0x1a, mid_y, bx + 0x24, mid_y); break;
        case 5:
            draw_line(vp, mid_x, by, mid_x, by - 10);
            draw_line(vp, mid_x, by + 0x1a, mid_x, by + 0x24);
            break;
        case 6:
            draw_line(vp, bx - 10, mid_y, bx, mid_y);
            draw_line(vp, bx + 0x1a, mid_y, bx + 0x24, mid_y);
            break;
        case 7: draw_line(vp, bx - 0xc, by + 2, bx + 2, by - 0xc); break;
        case 8: draw_line(vp, bx - 0xc, by + 0x18, bx - 2, by + 0x26); break;
        case 9: draw_line(vp, bx + 0x18, by - 0xc, bx + 0x26, by - 2); break;
        case 10: draw_line(vp, bx + 0x18, by + 0x26, bx + 0x26, by + 0x18); break;
        default: break;
        }

        if (i == cur_map) {
            minimap_ui_box(vp, bx + 1, by + 1, 0x18, 0x18, 0, MM_CUR_FILL, 255);
            minimap_ui_box(vp, bx + 5, by + 5, 0x10, 0x10, 0, MM_CUR_INNER, 255);
            minimap_ui_box(vp, bx, by, 0x1a, 0x1a, 0, MM_CUR_BORDER, 255);
            /* borde pulsante (tick%12: alpha 10..f0..fa, literal del asm). */
            int ph = tick % 12;
            int alpha = (ph < 6) ? ph * 0x14 + 10 : ph * -0x14 + 0xfa;
            minimap_ui_box(vp, bx - 1, by - 1, 0x1c, 0x1c, 0xffffff, 0, alpha);
            /* marcador del lider: playing_25 (0xd x 0xe, slice srcy=0
             * provisional — la tabla de 8 frames no cabe en 16x20 px). */
            fill_box_alpha(vp, bx + 0xd - 2, by + 0xd - 2, 5, 5, 0xff3600, 255);
        } else {
            minimap_ui_box(vp, bx + 1, by + 1, 0x18, 0x18, 0, MM_BOX_FILL, 255);
            minimap_ui_box(vp, bx + 5, by + 5, 0x10, 0x10, 0, MM_BOX_INNER, 255);
            minimap_ui_box(vp, bx, by, 0x1a, 0x1a, 0, MM_BOX_BORDER, 255);
        }
        /* flag == 0 -> icono extra (GRP_DrawImage 0x10c) — deuda: textura
         * UI del icono sin portar. */
        (void)map_flag(i);
    }

    /* titulo: drawGameUIWidthBox(cx, cy-0x82, 0xdc) + nombre centrado. */
    minimap_ui_box(vp, cx - 0xdc / 2, cy - 0x82, 0xdc, 0x13 + 6, 0x715c3c,
                   0x25252f, 0x99);
    if (text && map_name)
        uitext_push(text, map_name, cx, cy - 0x78, 4, 0xefddb1);

    /* prompt inferior si el grupo del mapa > 0 (KEY_STR_192). */
    fill_box_alpha(vp, cx - 0x1e, cy + 0x73, 0x96, 0x14, 0x000000, 0x7d);
    if (text)
        uitext_push(text, "Switch to Detail Map", cx + 0x2d, cy + 0x75, 4,
                    0xfeeec2);
    return 1;
}

/* ---- u307: drawKeyInfo @0x3d2bc ---------------------------------------- */

/* Tabla de sub-iconos @.rodata 0x77819 (23 bytes, leida del binario):
 * indice = idx-0x23 para idx 0x23..0x39; valor 0..6 = columna del icono
 * en la tira del atlas (cada celda 11 px). */
static const int8_t KEY_INFO_TABLE[23] = {
    6, 0, 0, 0, 0, 0, 0, 5, 0, 0, 0, 0, 0, 0, 1, 0, 2, 0, 0, 0, 3, 0, 4
};

/* drawKeyInfo @0x3d2bc..0x3d30c (0x50 B, capstone insn a insn):
 * push/sub sp; r4=idx r5=x r6=y; bl 0x691b4 isThisTouchPhone + cmp/bne
 * 0x3d2fe (salida si != 0); subs r4,#0x23; cmp r4,#0x16; bhi 0x3d2dc
 * (salta el ldrsb con r0 = retorno del gate = 0); si no, ldrsb r0 =
 * tabla 0x77819[r4]. Cola @0x3d2dc: r3 = W(0x3d308)=0x3bfd6 + pc 0x3d2e6
 * -> GOT 0x792bc (R_ARM_RELATIVE addend 0x11c7b4 — struct .bss baseImg
 * de la forja, globals.md L323 / contract_hud §19.1); r3 =
 * [r3+0x50] (atlas, runtime); sp[0]=atlas, sp[4]=r0*11 (muls r3=0xb), sp[8..0x10]=0;
 * r2=r3=0xb; r0=x r1=y; bl 0x69618 GRP_DrawSubImage. En el port iw/ih son
 * explicitos (el binario los lee de la cabecera de imagen en GL_DrawSubImage). */
void minimap_draw_key_info(Canvas *vp, int idx, int x, int y,
                           const unsigned char *key_atlas,
                           int atlas_w, int atlas_h)
{
    int off = 0;

    if (boot_is_this_touch_phone() != 0)
        return;
    idx -= 0x23;
    if ((unsigned)idx <= 0x16)
        off = KEY_INFO_TABLE[idx];
    grp_draw_subimage(vp, key_atlas, atlas_w, atlas_h, x, y, 0xb, 0xb,
                      off * 0xb, 0, 0);
}
