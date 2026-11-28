/* main.c — demo del port: renderiza el paperdoll de un personaje a PPM (P6).
 *
 * Uso: paperdoll <assets_root> <idle|walk|attack|death> <out.ppm> [n_frames] [dir]
 *
 * Replica la composicion de tools/verify_paperdoll.py (celdas de 80 px en fila)
 * para que el golden test pueda comparar pixel a pixel.
 */
#include "paperdoll.h"
#include "tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* setPartyDefine[arquetipo] (u16 LE, 10 slots por entrada) via tables.h. */
static void parts_from_set_party(int arch, int out[NUM_SLOTS])
{
    const unsigned char *p = setPartyDefine_bytes + arch * 20;
    for (int s = 0; s < NUM_SLOTS; s++)
        out[s] = p[s * 2] | (p[s * 2 + 1] << 8);
}

static int state_of(const char *mode)
{
    if (!strcmp(mode, "idle"))   return STATE_IDLE;
    if (!strcmp(mode, "walk"))   return STATE_WALK;
    if (!strcmp(mode, "attack")) return STATE_ATTACK;
    if (!strcmp(mode, "death"))  return STATE_DEATH;
    return -1;
}

static int write_ppm(const char *path, const Canvas *c, int bg_r, int bg_g, int bg_b)
{
    FILE *f = fopen(path, "wb");
    if (!f) return -1;
    fprintf(f, "P6\n%d %d\n255\n", c->w, c->h);
    for (int y = 0; y < c->h; y++) {
        for (int x = 0; x < c->w; x++) {
            const uint8_t *px = c->px + ((size_t)y * c->w + x) * 4;
            double a = px[3] / 255.0;
            uint8_t rgb[3];
            for (int ch = 0; ch < 3; ch++) {
                double bg = (ch == 0) ? bg_r : (ch == 1) ? bg_g : bg_b;
                rgb[ch] = (uint8_t)(px[ch] * a + bg * (1.0 - a) + 0.5);
            }
            fwrite(rgb, 1, 3, f);
        }
    }
    fclose(f);
    return 0;
}

int main(int argc, char **argv)
{
    if (argc < 4) {
        fprintf(stderr, "uso: %s <assets_root> <idle|walk|attack|death> <out.ppm> [n_frames] [dir]\n", argv[0]);
        return 2;
    }
    const char *root = argv[1];
    int state = state_of(argv[2]);
    const char *out = argv[3];
    int dir = 0;
    int n_frames = (state == STATE_DEATH) ? 4 : 8;
    if (argc > 4) n_frames = atoi(argv[4]);
    if (argc > 5) dir = atoi(argv[5]);
    if (state < 0) { fprintf(stderr, "estado invalido: %s\n", argv[2]); return 2; }

    int parts[NUM_SLOTS];
    parts_from_set_party(0, parts);   /* charIdx 0 (Allen) -> arquetipo 0 */
    Paperdoll *pd = paperdoll_load(root, parts, 0);
    if (!pd) { fprintf(stderr, "carga del paperdoll falla\n"); return 1; }

    int block_frames = paperdoll_block_frames(pd, state, dir);
    if (block_frames <= 0) { fprintf(stderr, "bloque vacio\n"); return 1; }
    if (n_frames > block_frames) n_frames = block_frames;

    const int CELL = 80, OX = CELL / 2, OY = CELL - 28;
    Canvas *sheet = canvas_new(CELL * n_frames, CELL);
    for (int fi = 0; fi < n_frames; fi++) {
        /* cada frame en su propia celda (como la referencia: un sprite puede
         * sangrar a la celda vecina y se recorta igual que ella) */
        Canvas *cell = canvas_new(CELL, CELL);
        paperdoll_draw_frame(pd, state, dir, fi, cell, OX, OY);
        for (int y = 0; y < CELL; y++)
            memcpy(sheet->px + ((size_t)y * sheet->w + fi * CELL) * 4,
                   cell->px + (size_t)y * CELL * 4, (size_t)CELL * 4);
        canvas_free(cell);
    }

    if (write_ppm(out, sheet, 46, 46, 54) != 0) {
        fprintf(stderr, "no se pudo escribir %s\n", out);
        return 1;
    }
    printf("OK %d frames (%s dir %d) -> %s\n", n_frames, argv[2], dir, out);
    paperdoll_free(pd);
    canvas_free(sheet);
    return 0;
}
