/* camera.c — port de la camara del board.
 *
 * setCamera @0x33fe4, updateCamera @0x34098, setDrawLimit @0x33e78,
 * cOtP @0x70d04, initScreenSize @0x2b1f4 (pseudocodigo en extracted/pdc).
 * Semantica literal del binario: divisiones C (trunc), stores a int16.
 */
#include "camera.h"

int camera_ctop(int tile)
{
    return (tile * 0x12 + 9) * 0x10000 >> 0x10;
}

void screen_size_init(ScreenSize *s, int w, int h, int manual)
{
    s->device_w = w;                    /* ELF 0x1dc1a0 */
    s->render_w = w;                    /* ELF 0x1dc190 */
    s->device_h = h;                    /* ELF 0x1dc19c */
    s->render_h = h;                    /* ELF 0x1dc18c */
    if (manual == 0) {
        float ratio = (float)w / (float)h;
        if (!(ratio > 1.5f)) {          /* 0x3fc00000; __aeabi_fcmpgt == 0 */
            s->view_w = 0x1e0;          /* 480 */
            s->view_h = (h * 0x1e0) / w;
        } else {
            s->view_w = (w * 0x140) / h;
            s->view_h = 0x140;          /* 320 */
        }
        if (w != s->view_w || s->device_h != s->view_h) {
            s->letterbox = 1;           /* ELF 0x1dc180 */
            s->render_w = s->view_w;
            s->render_h = s->view_h;
        }
    } else {
        s->view_w = w;
        s->view_h = h;
        s->letterbox = 0;
    }
    s->off_x = s->render_w >> 1;        /* ELF 0x1dc188 */
    s->off_y = s->render_h >> 1;        /* ELF 0x1dc184 */
}

void camera_init(Camera *c, int map_w, int map_h, int map_w_tiles, int map_h_tiles)
{
    c->map_w = (uint16_t)map_w;
    c->map_h = (uint16_t)map_h;
    c->map_w_tiles = (int8_t)map_w_tiles;
    c->map_h_tiles = (int8_t)map_h_tiles;
    c->mode = 0;
    c->target_x = 0;
    c->target_y = 0;
    c->cur_x = 0;
    c->cur_y = 0;
    c->draw_x = 0;
    c->draw_y = 0;
    c->right = 0;
    c->bottom = 0;
    c->flag = 0;
    c->px_off_x = 0;
    c->tile_col0 = 0;
    c->tile_col1 = 0;
    c->px_off_y = 0;
    c->tile_row0 = 0;
    c->tile_row1 = 0;
    c->draw_col0 = 0;
    c->draw_col1 = 0;
    c->draw_row0 = 0;
    c->draw_row1 = 0;
    c->px_origin_x = 0;
    c->px_origin_y = 0;
}

void camera_set(Camera *c, int mode, int a, int b,
                const uint16_t *unit_px, const uint16_t *unit_py, int n_units)
{
    (void)n_units;
    if (mode == 1) {
        if (c->mode == 2) {
            int idx = c->target_y;
            c->cur_x = (int16_t)unit_px[idx];
            c->cur_y = (int16_t)unit_py[idx];
        }
        c->target_x = (int16_t)camera_ctop(a);
        c->target_y = (int16_t)camera_ctop(b);
    } else if (mode == 2) {
        c->target_x = (int16_t)a;
        c->target_y = (int16_t)b;
        c->cur_x = (int16_t)unit_px[b];
        c->cur_y = (int16_t)unit_py[b];
    } else if (mode == 0) {
        c->target_x = (int16_t)camera_ctop(a);
        c->target_y = (int16_t)camera_ctop(b);
        c->cur_x = c->target_x;
        c->cur_y = c->target_y;
    }
    c->mode = (uint8_t)mode;
}

int camera_update(Camera *c, const CameraEnv *env,
                  const uint16_t *unit_px, const uint16_t *unit_py, int n_units)
{
    c->flag = 0;                                    /* board+0x51a6 */
    int mode = c->mode;                             /* board+0x5190 */
    if (mode == 0) {
        c->cur_x = c->target_x;
        c->cur_y = c->target_y;
    } else if (mode == 1) {
        int tx = c->target_x;                       /* board+0x5192 */
        if (tx != -1) {
            int cx = c->cur_x;                      /* board+0x5196 */
            if (cx < tx) {
                int nv = cx + 0x12;
                c->cur_x = (int16_t)((tx - cx > 0x11) ? nv : tx);
            } else {
                c->cur_x = (int16_t)((cx - tx < 0x12) ? tx : cx - 0x12);
            }
            int ty = c->target_y;                   /* board+0x5194 */
            int cy = c->cur_y;                      /* board+0x5198 */
            if (cy < ty) {
                int nv = cy + 0x12;
                c->cur_y = (int16_t)((ty - cy > 0x11) ? nv : ty);
            } else {
                c->cur_y = (int16_t)((cy - ty < 0x12) ? ty : cy - 0x12);
            }
        } else {
            int idx = c->target_y;                  /* board+0x5194 = unit index */
            int ux = (idx < n_units) ? unit_px[idx] : 0;
            int uy = (idx < n_units) ? unit_py[idx] : 0;
            int cx = c->cur_x;
            if (cx < ux) {
                int nv = cx + 0x12;
                c->cur_x = (int16_t)((ux - cx > 0x11) ? nv : ux);
            } else {
                c->cur_x = (int16_t)((cx - ux < 0x12) ? ux : cx - 0x12);
            }
            int cy = c->cur_y;
            if (cy < uy) {
                int nv = cy + 0x12;
                c->cur_y = (int16_t)((uy - cy > 0x11) ? nv : uy);
            } else {
                c->cur_y = (int16_t)((cy - uy < 0x12) ? uy : cy - 0x12);
            }
            if (c->cur_x == ux && c->cur_y == uy)
                c->mode = 2;                        /* llegada: seguir cada frame */
        }
    } else if (mode == 2) {
        int idx = c->target_y;                      /* board+0x5194 = unit index */
        int ux = (idx < n_units) ? unit_px[idx] : 0;
        int uy = (idx < n_units) ? unit_py[idx] : 0;
        c->cur_x = (int16_t)ux;
        c->cur_y = (int16_t)uy;
    }

    int off_x = env->off_x;                         /* ELF 0x1dc188 */
    int off_y = env->off_y;                         /* ELF 0x1dc184 */
    int W = env->render_w;                          /* ELF 0x1dc190 */
    int H = env->render_h;                          /* ELF 0x1dc18c */
    int16_t camx = (int16_t)(c->cur_x - off_x);
    c->draw_x = camx;                               /* board+0x519e */
    int16_t camy = (int16_t)(c->cur_y - off_y);
    c->draw_y = camy;                               /* board+0x51a0 */
    int16_t right = (int16_t)(camx + W);
    c->right = right;                               /* board+0x51a2 */
    int16_t bottom = (int16_t)(camy + H);
    c->bottom = bottom;                             /* board+0x51a4 */
    if (camx < 0) c->draw_x = 0;
    if (camy < 0) c->draw_y = 0;
    if (c->map_w <= right) c->draw_x = (int16_t)(c->map_w - W);
    if (c->map_h <= bottom) c->draw_y = (int16_t)(c->map_h - H);
    if (c->map_w < W) c->draw_x = (int16_t)((c->map_w - W) >> 1);
    if (c->map_h < H) c->draw_y = (int16_t)((c->map_h - H) >> 1);

    if (env->shake_flag != 0) {                     /* ELF 0x100a0e */
        int16_t fx = c->draw_x;                     /* relectura post-clamp */
        int16_t fy = c->draw_y;
        uint8_t sb = *env->shake_byte;              /* ELF 0x100a0f */
        if (((fx < off_x || right - off_x < fx ||
              fy < off_y || bottom - off_y < fy) && sb > 2)) {
            *env->shake_byte = 2;
            sb = 2;
        }
        if (env->shake_dir < 0) {                   /* ELF 0x1da100 */
            c->draw_x = (int16_t)(fx - sb);
            c->draw_y = (int16_t)(fy - sb);
        } else {
            c->draw_x = (int16_t)(fx + sb);
            c->draw_y = (int16_t)(fy + sb);
        }
    }

    int16_t fx = c->draw_x;
    int16_t fy = c->draw_y;
    int16_t r2 = (int16_t)(W + fx);
    c->right = r2;
    int16_t b2 = (int16_t)(H + fy);
    c->bottom = b2;
    if (c->map_w <= r2 || c->map_h <= b2 || fx < 0 || fy < 0)
        c->flag = 1;

    camera_draw_limits(c);

    if (c->mode == 1) {
        if (c->target_x == -1) {
            int idx = c->target_y;
            int ux = (idx < n_units) ? unit_px[idx] : 0;
            int uy = (idx < n_units) ? unit_py[idx] : 0;
            if (c->cur_x == ux && c->cur_y == uy) return 1;
            return 0;
        }
        if (c->cur_x == c->target_x && c->cur_y == c->target_y) {
            c->mode = 0;
            return 1;
        }
        return 0;
    }
    return 1;
}

void camera_draw_limits(Camera *c)
{
    int camx = c->draw_x;                           /* board+0x519e */
    if (camx < 0) {
        c->px_off_x = -camx;                        /* board+0x5170 */
        c->tile_col0 = 0;                           /* board+0x5160 */
    } else {
        c->px_off_x = -(camx % 0x12);
        c->tile_col0 = camx / 0x12;
    }
    int col_r = ((int16_t)c->right) / 0x12;         /* board+0x51a2 / 18 */
    c->tile_col1 = col_r;                           /* board+0x5168 */
    if ((int)c->map_w_tiles <= col_r)
        c->tile_col1 = (int)c->map_w_tiles - 1;

    int camy = c->draw_y;                           /* board+0x51a0 */
    if (camy < 0) {
        c->px_off_y = -camy;                        /* board+0x5174 */
        c->tile_row0 = 0;                           /* board+0x5164 */
    } else {
        c->px_off_y = -(camy % 0x12);
        c->tile_row0 = camy / 0x12;
    }
    int row_b = ((int16_t)c->bottom) / 0x12;        /* board+0x51a4 / 18 */
    c->tile_row1 = row_b;                           /* board+0x516c */
    if ((int)c->map_h_tiles <= row_b)
        c->tile_row1 = (int)c->map_h_tiles - 1;

    int cs = c->tile_col0;
    if (cs < 5) {
        c->draw_col0 = 0;                           /* board+0x5178 */
        c->px_off_x += cs * -0x12;
    } else {
        c->draw_col0 = cs - 5;
        c->px_off_x -= 0x5a;
    }
    c->px_origin_x = c->px_off_x;                   /* board+0x5188 */

    int rs = c->tile_row0;
    if (rs < 1) {
        c->draw_row0 = 0;                           /* board+0x517c */
        c->px_off_y += rs * -0x12;
    } else {
        c->draw_row0 = rs - 1;
        c->px_off_y -= 0x12;
    }
    c->px_origin_y = c->px_off_y;                   /* board+0x518c */

    int ce = c->tile_col1 + 0x12;
    c->draw_col1 = ce;                              /* board+0x5180 */
    if ((int)c->map_w_tiles <= ce)
        c->draw_col1 = (int)c->map_w_tiles - 1;
    int re = c->tile_row1 + 0x12;
    c->draw_row1 = re;                              /* board+0x5184 */
    if ((int)c->map_h_tiles <= re)
        c->draw_row1 = (int)c->map_h_tiles - 1;
}

/* cPtO @0x70d10 */
int board_cpto(int px)
{
    return px / 0x12;
}

/* setUnitMapObjPosition @0x335d0 */
int board_set_unit_cell(uint8_t *grid, int map_w_tiles, int map_h_tiles,
                        int col, int row, int unit_id, int force)
{
    if (col >= map_w_tiles || row >= map_h_tiles)
        return 0;
    uint8_t *cell = grid + col * 0x33 + row;
    if (!force && *cell != 0xff)
        return 0;
    *cell = (uint8_t)unit_id;
    return 1;
}

/* removeUnitPosition @0x33598 */
void board_remove_unit_cell(uint8_t *grid, int map_w_tiles, int map_h_tiles,
                            int col, int row, int unit_id)
{
    if (col >= map_w_tiles || row >= map_h_tiles)
        return;
    uint8_t *cell = grid + col * 0x33 + row;
    if (*cell == (uint8_t)unit_id)
        *cell = 0xff;
}
