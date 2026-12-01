/* questmenu.h — unidad 3 M3 BRAVO: scroller del libro de quests.
 *
 * Funciones (ELF = Ghidra - 0x10000):
 *   questmenu_scroll_update @ELF 0x34098 (Ghidra 0x44098)
 *   questmenu_delta_calc    @ELF 0x33e78 (Ghidra 0x43e78)
 *   questmenu_set_page      @ELF 0x33fe4 (Ghidra 0x43fe4; gemelo de
 *                           camera_set @0x2b1f4 con globals propias)
 *
 * Campos del struct (offsets de byte del original, base r4):
 *   0x5155 s8  lim_px        0x5156 s8  lim_py
 *   0x5158 s16 lim_x         0x515a s16 lim_y
 *   0x5160 i32 x_pages       0x5164 i32 y_pages
 *   0x5168 i32 tx_pages      0x516c i32 ty_pages
 *   0x5170 i32 dx_abs        0x5174 i32 dy_abs
 *   0x5178 i32 page_x        0x517c i32 page_y
 *   0x5180 i32 bound_x       0x5184 i32 bound_y
 *   0x5188 i32 scroll_x      0x518c i32 scroll_y
 *   0x5190 s8  mode          0x5192 s16 px_target   0x5194 s16 page
 *   0x5196 s16 px            0x5198 s16 py
 *   0x519e s16 dx            0x51a0 s16 dy
 *   0x51a2 s16 tx            0x51a4 s16 ty
 *   0x51a6 s8  active (flag a 0 al entrar; 1 si la pagina se sale del visor)
 *
 * Tabla de paginas: entry = tbl + page*0x1e0 + 0x90; x = s16 @+2, y = s16 @+4.
 * Globals externas (todas const int* salvo gate/ui_flag):
 *   target1/target2: posicion de scroll de otro UI; add1/add2: offset de
 *   camara; gate: u8 que habilita el ajuste por ui_flag; ui_flag: s8 que se
 *   clampea a 2; sign: int cuyo bit0 decide suma/resta del flag.
 */
#ifndef QUESTMENU_H
#define QUESTMENU_H

#include <stdint.h>

typedef struct QuestMenu {
    int8_t mode;
    short px_target;
    short page;
    short px;
    short py;
    short dx;
    short dy;
    short tx;
    short ty;
    short lim_x;
    short lim_y;
    int8_t lim_px;
    int8_t lim_py;
    int8_t active;
    int32_t x_pages;
    int32_t y_pages;
    int32_t tx_pages;
    int32_t ty_pages;
    int32_t dx_abs;
    int32_t dy_abs;
    int32_t page_x;
    int32_t page_y;
    int32_t bound_x;
    int32_t bound_y;
    int32_t scroll_x;
    int32_t scroll_y;

    const unsigned char *page_tbl;
    const unsigned char *page_tbl_mode1;
    const unsigned char *page_tbl_mode2;
    const int *target1;
    const int *target2;
    const int *add1;
    const int *add2;
    const unsigned char *gate;
    signed char *ui_flag;
    const int *sign;
} QuestMenu;

void questmenu_set_page(QuestMenu *m, int mode, int a, int b);
void questmenu_delta_calc(QuestMenu *m);
int questmenu_scroll_update(QuestMenu *m);
int questmenu_tile_check(const unsigned char *arena,
                         const unsigned char *unit, int idx,
                         const unsigned char *pair_tbl,
                         const unsigned char *state_tbl);
void questmenu_log_push(unsigned char *arena, int a, int b, int c, int d);
int questmenu_log_pending(const unsigned char *arena);

#endif
