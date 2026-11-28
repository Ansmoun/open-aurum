/* camera.h — subsistema de camara/viewport del board.
 *
 * Fuentes (direcciones Ghidra = ELF + 0x10000):
 *   initScreenSize @0x2b1f4  (JNI nativeStart: initScreenSize(w, h, 0))
 *   cOtP           @0x70d04  tile -> pixel
 *   setCamera      @0x33fe4  (runCutScene caso 1: modos 1 y 2; createEventBoss: modo 2)
 *   updateCamera   @0x34098
 *   setDrawLimit   @0x33e78
 *   drawMap        @0x33b3c  (consumidor: posicion en pantalla de unidades)
 *
 * Campos = offsets literales del struct board (unit board / game struct).
 */
#ifndef CAMERA_H
#define CAMERA_H

#include <stdint.h>

typedef struct {
    int device_w;      /* ELF 0x1dc1a0: W fisico (param_1 de initScreenSize) */
    int device_h;      /* ELF 0x1dc19c: H fisico (param_2) */
    int render_w;      /* ELF 0x1dc190: W de render (updateCamera la usa como viewport) */
    int render_h;      /* ELF 0x1dc18c: H de render */
    int view_w;        /* ELF 0x1dc198: viewport ideal 3:2 (480 x h*480/w o w*320/h x 320) */
    int view_h;        /* ELF 0x1dc194 */
    int letterbox;     /* ELF 0x1dc180: 1 si el render se corrigio a aspect 3:2 */
    int off_x;         /* ELF 0x1dc188: render_w >> 1 (screen_offX) */
    int off_y;         /* ELF 0x1dc184: render_h >> 1 (screen_offY) */
} ScreenSize;

/* Globals de shake (updateCamera @0x34098; pool 0x34338-0x34478). */
typedef struct {
    int off_x;             /* ELF 0x1dc188 */
    int off_y;             /* ELF 0x1dc184 */
    int render_w;          /* ELF 0x1dc190 */
    int render_h;          /* ELF 0x1dc18c */
    int shake_flag;        /* ELF 0x100a0e (byte) */
    int shake_dir;         /* ELF 0x1da100 (int, signo = direccion) */
    uint8_t *shake_byte;   /* ELF 0x100a0f (byte, amplitud; el binario la capa a 2) */
} CameraEnv;

typedef struct {
    /* dimensiones del mapa */
    uint16_t map_w;        /* board+0x5158 px */
    uint16_t map_h;        /* board+0x515a px */
    int8_t   map_w_tiles;  /* board+0x5155 (ancho en tiles, byte con signo) */
    int8_t   map_h_tiles;  /* board+0x5156 */

    /* estado de camara */
    uint8_t  mode;         /* board+0x5190: 0=fijo, 1=transito(18 px/frame), 2=seguir unidad */
    int16_t  target_x;     /* board+0x5192: objetivo px; -1 => target_y es indice de unidad */
    int16_t  target_y;     /* board+0x5194: objetivo px / indice de unidad */
    int16_t  cur_x;        /* board+0x5196 */
    int16_t  cur_y;        /* board+0x5198 */
    int16_t  draw_x;       /* board+0x519e: cur_x - screen_offX (con clamps y shake) */
    int16_t  draw_y;       /* board+0x51a0 */
    int16_t  right;        /* board+0x51a2: draw_x + render_w */
    int16_t  bottom;       /* board+0x51a4: draw_y + render_h */
    uint8_t  flag;         /* board+0x51a6: 1 = borde de mapa/unidad fuera de vista */

    /* ventanas de dibujo (setDrawLimit @0x33e78), en tiles y offsets en px */
    int32_t  px_off_x;     /* board+0x5170 */
    int32_t  tile_col0;    /* board+0x5160 */
    int32_t  tile_col1;    /* board+0x5168 */
    int32_t  px_off_y;     /* board+0x5174 */
    int32_t  tile_row0;    /* board+0x5164 */
    int32_t  tile_row1;    /* board+0x516c */
    int32_t  draw_col0;    /* board+0x5178 (col0 - 5 tiles de margen) */
    int32_t  draw_col1;    /* board+0x5180 (col1 + 18 tiles, clampeado) */
    int32_t  draw_row0;    /* board+0x517c (row0 - 1 tile de margen) */
    int32_t  draw_row1;    /* board+0x5184 (row1 + 18 tiles, clampeado) */
    int32_t  px_origin_x;  /* board+0x5188 (para drawMapObject) */
    int32_t  px_origin_y;  /* board+0x518c */
} Camera;

/* cOtP @0x70d04: (t*0x12 + 9) * 0x10000 >> 0x10 == t*18 + 9 (centro del tile). */
int camera_ctop(int tile);

/* initScreenSize @0x2b1f4. manual=0: ajusta el render al aspect 3:2
 * (w/h <= 1.5f -> 480 x h*480/w; si no, w*320/h x 320) y marca letterbox
 * si difiere del tamaño fisico. manual!=0: usa (w,h) tal cual. */
void screen_size_init(ScreenSize *s, int w, int h, int manual);

void camera_init(Camera *c, int map_w, int map_h, int map_w_tiles, int map_h_tiles);

/* setCamera @0x33fe4.
 *   mode 0: target = ctop(a), ctop(b); cur = target (instantaneo).
 *   mode 1: si mode actual era 2, cur = unidad[target_y]; target = ctop(a), ctop(b).
 *   mode 2: target = (a, b) crudos; cur = unidad[b] (b es indice de unidad).
 * unit_px/unit_py: arrays de posiciones unit[0x92]/[0x94]; n_units su tamaño. */
void camera_set(Camera *c, int mode, int a, int b,
                const uint16_t *unit_px, const uint16_t *unit_py, int n_units);

/* updateCamera @0x34098. Devuelve 1 si la camara termino (o no estaba en
 * transito), 0 si sigue en movimiento; deja flag (board+0x51a6) y deja
 * mode=0 (llego a target) o mode=2 (llego a la unidad: sigue cada frame). */
int camera_update(Camera *c, const CameraEnv *env,
                  const uint16_t *unit_px, const uint16_t *unit_py, int n_units);

/* setDrawLimit @0x33e78: ventanas de tiles + offsets en px para el bucle
 * de celdas de drawMap @0x33b3c (celdas de unidades: board+0x472c, stride
 * 0x33 por columna, 1 byte por fila; objetos: board+0x32da, stride 0x66). */
void camera_draw_limits(Camera *c);

/* Posicion en pantalla de una unidad (drawMap @0x33b3c:
 * drawUnit(u, unit[0x92] - board[0x519e], unit[0x94] - board[0x51a0], ...)). */
static inline void paperdoll_screen_pos(const Camera *c, int ux, int uy, int *sx, int *sy)
{
    *sx = ux - c->draw_x;
    *sy = uy - c->draw_y;
}

/* cPtO @0x70d10: pixel -> tile (p / 0x12, division C trunc). */
int board_cpto(int px);

/* Grid de celdas de unidades del board (board+0x472c): columna stride 0x33
 * (51 filas por columna), 1 byte por fila; 0x7f y 0xff = celda vacia.
 * setUnitMapObjPosition @0x335d0: escribe unit_id en la celda (col,row);
 * con force=0 solo si la celda esta vacia (0xff). Devuelve 1 si escribe.
 * removeUnitPosition @0x33598: pone 0xff solo si la celda contiene unit_id. */
int board_set_unit_cell(uint8_t *grid, int map_w_tiles, int map_h_tiles,
                        int col, int row, int unit_id, int force);
void board_remove_unit_cell(uint8_t *grid, int map_w_tiles, int map_h_tiles,
                            int col, int row, int unit_id);

#endif
