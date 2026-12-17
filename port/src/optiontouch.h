/* optiontouch.h — optionDataTouch @0x2d7e8 (212 B, .dynsym #1011).
 *
 * Base 1:1: contract_save.md §6 (u188, trazado capstone 0x2d7e8..0x2d8a8,
 * pool 0x2d8ac..0x2d8b8; símbolos readelf: closePointToRect 0x22fac,
 * pressTouchKeyEvent 0x22f88, changeInGameMenu 0x2cbb0, isPad 0x6c090,
 * bKey 0x1066f8, keyCode 0x1066f4, inGameMenuSelectIdx2 0x10ea3d,
 * inGameStatus 0x10ea41). Caller: dispatcher 0x326e4 pasa
 * inGameMenuSelectIdx2 como selIndex.
 *
 * Patrón env-inyección (InvenUseSlotEnv u520): todo el estado del motor
 * llega por struct; los draws solo tocan hooks. Los -x de las llamadas
 * reales (pressTouchKeyEvent(−5)/−0x10) se portean como 5/0x10 + el
 * llamado niega, igual que el asm (rsbs r0 @0x2d8a0).
 */
#ifndef OPTIONTOUCH_H
#define OPTIONTOUCH_H

#include <stdint.h>

#define OPT_TOUCH_SCRWIDTH 480 /* literal del asm @0x2d8b0; el golden lo fija */

typedef struct OptionTouchPoint {
    int32_t x;
    int32_t y;
} OptionTouchPoint;

typedef struct OptionTouchEnv {
    /* touch (getTouchEvent @0x22e24 -> punt. a {s32 x; s32 y;}) */
    const OptionTouchPoint *(*get_touch_event)(void);
    /* readyTouchPress @0x22d60: != 0 aborta (press ya en curso) */
    int (*ready_touch_press)(void);
    /* closePointToRect @0x22fac */
    int (*close_point_to_rect)(int px, int py, int x, int y, int w, int h);
    /* pressTouchKeyEvent @0x22f88: si *bKey == 0 -> *bKey = 1;
     * *keyCode = id (id negado en el caller: -5 / -0x10) */
    void (*press_touch_key_event)(int id);
    /* changeInGameMenu @0x2cbb0(a, b): r1 quirk = [sp+0xc] */
    void (*change_in_game_menu)(int a, int b);
    /* isPad @0x6c090 */
    int (*is_pad)(void);

    /* globales del motor (trazado: CX @0x1ec188 via slot 0x79210,
     * CY @0x1ec184 via slot 0x79214, SCRWIDTH literal 0x1e0 @0x2d8b0) */
    const int32_t *cx_global; /* *(0x1ec188) */
    const int32_t *cy_global; /* *(0x1ec184) */
    const int8_t *ingame_status_ptr; /* inGameStatus @0x10ea41 (s8) */
    int32_t scrwidth;                /* literal 480 en el binario */

    /* inGameMenuSelectIdx2 @0x10ea3d: NO se usa: selIndex llega por r0
     * desde el caller (mismo puntero, ver §6 caller 0x326e4) */
} OptionTouchEnv;

/* void optionDataTouch(u8 *selIndex) @0x2d7e8 — 1:1 asm */
void option_data_touch(const OptionTouchEnv *env, uint8_t *sel_index);

#endif
