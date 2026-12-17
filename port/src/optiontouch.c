/* optiontouch.c — optionDataTouch @0x2d7e8..0x2d8a8 (212 B), 1:1 asm.
 *
 * Trazado: docs/contract_save.md §6 (u188). Estructura asm:
 *   prologo    0x2d7e8  getTouchEvent -> r4; CX = *(0x1ec188) (slot 0x79210);
 *                       CY = *(0x1ec184) (slot 0x79214); readyTouchPress
 *                       != 0 -> return @0x2d80c
 *   loop 1     0x2d80e  i = 0..4: closePointToRect(x, y, CX+0x28,
 *                       CY-0x48 + i*0x24, 0x46, 0x1e); hit -> *selIndex =
 *                       (u8)i @0x2d838 + pressTouchKeyEvent(−5) (r0=5,
 *                       rsbs @0x2d8a0); return
 *   pad        0x2d844  (s8)inGameStatus == 9 && isPad() != 0 ->
 *                       rect (CX-0xa, CY+0x6c, 0x78, 0x1e); hit ->
 *                       changeInGameMenu(0x25, [sp+0xc]) @0x2d87c (r1 =
 *                       resultado del ULTIMO rect del loop 1, siempre 0);
 *                       return sin sonido
 *   esquina    0x2d882  rect (SCRWIDTH-0x1f, 0, 0x1f, 0x1f); hit ->
 *                       pressTouchKeyEvent(−0x10); return
 */
#include "optiontouch.h"

void option_data_touch(const OptionTouchEnv *env, uint8_t *sel_index)
{
    const OptionTouchPoint *touch;
    int cx;
    int cy;
    int i;
    int last_rect = 0;
    int y;

    touch = env->get_touch_event();
    cx = *env->cx_global;
    cy = *env->cy_global;
    if (env->ready_touch_press() != 0) {
        return;
    }

    for (i = 0; i < 5; i++) {
        y = cy - 0x48 + i * 0x24;
        last_rect = env->close_point_to_rect(touch->x, touch->y,
                                             cx + 0x28, y, 0x46, 0x1e);
        if (last_rect != 0) {
            *sel_index = (uint8_t)i;
            env->press_touch_key_event(-5);
            return;
        }
    }

    if ((int8_t)*env->ingame_status_ptr == 9 && env->is_pad() != 0) {
        if (env->close_point_to_rect(touch->x, touch->y, cx - 0xa,
                                     cy + 0x6c, 0x78, 0x1e) != 0) {
            env->change_in_game_menu(0x25, last_rect);
            return;
        }
    }

    if (env->close_point_to_rect(touch->x, touch->y,
                                 env->scrwidth - 0x1f, 0, 0x1f, 0x1e) != 0) {
        env->press_touch_key_event(-0x10);
    }
}
