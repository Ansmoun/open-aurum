/* touchevent.c — familia touch-event (ver touchevent.h para el asm). */
#include "touchevent.h"

#include <stdlib.h>

TouchEvent *touchevent_init(void)
{
    return (TouchEvent *)calloc(1, sizeof(TouchEvent));
}

void touchevent_free(TouchEvent *m)
{
    free(m);
}

static int te_scale(int v, int mul, int den)
{
    /* blx __divsi3 @0x6e9b8: division con truncamiento C */
    if (den == 0)
        return 0;
    return (v * mul) / den;
}

static void te_gpt(TouchEvent *m, int x, int y, int e)
{
    if (m->game_playing_press_touch)
        m->game_playing_press_touch(x, y, e);
    m->gpt_count++;
    m->last_gpt_x = x;
    m->last_gpt_y = y;
    m->last_gpt_e = e;
}

static void te_gpt4(TouchEvent *m, int x, int y, int e)
{
    if (m->game_playing_press_touch4ipad)
        m->game_playing_press_touch4ipad(x, y, e);
    m->gpt4_count++;
    m->last_gpt4_x = x;
    m->last_gpt4_y = y;
    m->last_gpt4_e = e;
}

static void te_grt(TouchEvent *m, int x, int y)
{
    if (m->game_playing_release_touch)
        m->game_playing_release_touch(x, y);
    m->grt_count++;
    m->last_grt_x = x;
    m->last_grt_y = y;
}

static void te_grt4(TouchEvent *m, int x, int y)
{
    if (m->game_playing_release_touch4ipad)
        m->game_playing_release_touch4ipad(x, y);
    m->grt4_count++;
    m->last_grt4_x = x;
    m->last_grt4_y = y;
}

static void te_utc(TouchEvent *m)
{
    if (m->update_touch_press_counter)
        m->update_touch_press_counter();
    m->utc_count++;
}

/* initTouchEvent @0x32e50 (Ghidra; ELF 0x22e50), unidad u67.
 * bl updateTouchPressCounter @0x22e52; t[0x10]: si 0 -> 1
 * (ldrb/cmp/bne/movs#1/strb @0x22e5c..0x22e64). */
void touchevent_init_touch(TouchEvent *m)
{
    if (!m->touch)
        return;
    te_utc(m);
    if (m->touch[0x10] == 0)
        m->touch[0x10] = 1;
}

/* pressGameTouchEvent @0x32d74 (Ghidra; ELF 0x22d74), unidad u68.
 * Orden ASM 0x22d7a..0x22dac: getViewType bl 0x691d8; t[0x10]=0 (strb
 * @0x22d88, ANTES del swap); axis = (view==2 ? x : y) (adds r1 @0x22d8e);
 * *t = axis (str @0x22d90); si view!=2 mirror = *0x1ec18c - x (ldr/ldr/
 * subs @0x22d96..0x22d9e; quirk: en vista 2 mirror queda = y, param_2 sin
 * tocar); t[0x11]=1 (strb @0x22da2); t[4]=mirror; t[8]=axis; t[0xc]=
 * mirror; t[0x14]=0 (str r2=0 @0x22dac). */
void touchevent_press_game(TouchEvent *m, int x, int y)
{
    int view, axis, mirror;

    if (!m->touch)
        return;
    view = m->get_view_type ? m->get_view_type() : 0;
    m->touch[0x10] = 0;
    if (view == 2) {
        axis = x;
        mirror = y;
    } else {
        axis = y;
        mirror = m->screen_w_mirror ? *m->screen_w_mirror - x : y;
    }
    m->touch[0] = (uint8_t)(axis & 0xff);
    m->touch[1] = (uint8_t)((axis >> 8) & 0xff);
    m->touch[2] = (uint8_t)((axis >> 16) & 0xff);
    m->touch[3] = (uint8_t)((axis >> 24) & 0xff);
    m->touch[0x11] = 1;
    m->touch[4] = (uint8_t)(mirror & 0xff);
    m->touch[5] = (uint8_t)((mirror >> 8) & 0xff);
    m->touch[6] = (uint8_t)((mirror >> 16) & 0xff);
    m->touch[7] = (uint8_t)((mirror >> 24) & 0xff);
    m->touch[8] = m->touch[0];
    m->touch[9] = m->touch[1];
    m->touch[10] = m->touch[2];
    m->touch[11] = m->touch[3];
    m->touch[12] = m->touch[4];
    m->touch[13] = m->touch[5];
    m->touch[14] = m->touch[6];
    m->touch[15] = m->touch[7];
    m->touch[0x14] = 0;
    m->touch[0x15] = 0;
    m->touch[0x16] = 0;
    m->touch[0x17] = 0;
}

/* releaseGameTouchEvent @0x32dec (Ghidra; ELF 0x22dec), unidad u69.
 * Orden ASM 0x22df6..0x22e18: axis = (view==2 ? x : y); *t = axis;
 * si view!=2 mirror = *0x1ec18c - x (quirk vista 2: mirror = y); t[4]=
 * mirror; t[0x11]=0 (strb @0x22e18). NO toca t[0x10] ni t[8..0x14]. */
void touchevent_release_game(TouchEvent *m, int x, int y)
{
    int view, axis, mirror;

    if (!m->touch)
        return;
    view = m->get_view_type ? m->get_view_type() : 0;
    if (view == 2) {
        axis = x;
        mirror = y;
    } else {
        axis = y;
        mirror = m->screen_w_mirror ? *m->screen_w_mirror - x : y;
    }
    m->touch[0] = (uint8_t)(axis & 0xff);
    m->touch[1] = (uint8_t)((axis >> 8) & 0xff);
    m->touch[2] = (uint8_t)((axis >> 16) & 0xff);
    m->touch[3] = (uint8_t)((axis >> 24) & 0xff);
    m->touch[4] = (uint8_t)(mirror & 0xff);
    m->touch[5] = (uint8_t)((mirror >> 8) & 0xff);
    m->touch[6] = (uint8_t)((mirror >> 16) & 0xff);
    m->touch[7] = (uint8_t)((mirror >> 24) & 0xff);
    m->touch[0x11] = 0;
}

/* dragGameTouchEvent @0x32db8 (Ghidra; ELF 0x22db8), unidad u70.
 * Gemelo de releaseGameTouchEvent sin tocar t[0x11] (ASM 0x22dc2..0x22de0:
 * solo *t y t[4]). */
void touchevent_drag_game(TouchEvent *m, int x, int y)
{
    int view, axis, mirror;

    if (!m->touch)
        return;
    view = m->get_view_type ? m->get_view_type() : 0;
    if (view == 2) {
        axis = x;
        mirror = y;
    } else {
        axis = y;
        mirror = m->screen_w_mirror ? *m->screen_w_mirror - x : y;
    }
    m->touch[0] = (uint8_t)(axis & 0xff);
    m->touch[1] = (uint8_t)((axis >> 8) & 0xff);
    m->touch[2] = (uint8_t)((axis >> 16) & 0xff);
    m->touch[3] = (uint8_t)((axis >> 24) & 0xff);
    m->touch[4] = (uint8_t)(mirror & 0xff);
    m->touch[5] = (uint8_t)((mirror >> 8) & 0xff);
    m->touch[6] = (uint8_t)((mirror >> 16) & 0xff);
    m->touch[7] = (uint8_t)((mirror >> 24) & 0xff);
}

/* pressTouchEvent @0x33104 (Ghidra; ELF 0x23104), unidad u71.
 * Orden ASM 0x2310e..0x23172: gate checkReturnKey()==0 (bl 0x60b88,
 * bne 0x23172); escala si *0x1ec180 != 0 (x = x * *0x1ec198 / *0x1ec1a0,
 * y = y * *0x1ec194 / *0x1ec19c, blx 0x6e9b8); gate readyTouchPress()!=0
 * (bl 0x22d60, beq 0x23172); pressGameTouchEvent bl 0x22d74; isPad
 * bl 0x6c090: !=0 -> gamePlayingPressTouch4iPad(x,y,0) bl 0x5092c
 * (movs r2,#0 @0x23166), si no gamePlayingPressTouch(x,y) bl 0x5053c. */
void touchevent_press(TouchEvent *m, int x, int y)
{
    if (m->check_return_key && m->check_return_key() != 0)
        return;
    if (m->scale_flag && *m->scale_flag != 0) {
        if (m->scale_x && m->scale_w)
            x = te_scale(x, *m->scale_x, *m->scale_w);
        if (m->scale_y && m->scale_h)
            y = te_scale(y, *m->scale_y, *m->scale_h);
    }
    if (m->ready_touch_press && m->ready_touch_press() == 0)
        return;
    touchevent_press_game(m, x, y);
    if (m->is_pad && m->is_pad() != 0)
        te_gpt4(m, x, y, 0);
    else
        te_gpt(m, x, y, 0);
}

/* releaseTouchEvent @0x3318c (Ghidra; ELF 0x2318c), unidad u72.
 * SIN gate checkReturnKey (unico de la familia). Orden ASM 0x2319a..0x231e6:
 * escala; releaseGameTouchEvent bl 0x22dec; isPad bl 0x6c090: !=0 ->
 * gamePlayingReleaseTouch4iPad(x,y) bl 0x50c84 (2 args), si no
 * gamePlayingReleaseTouch(x,y) bl 0x50854. */
void touchevent_release(TouchEvent *m, int x, int y)
{
    if (m->scale_flag && *m->scale_flag != 0) {
        if (m->scale_x && m->scale_w)
            x = te_scale(x, *m->scale_x, *m->scale_w);
        if (m->scale_y && m->scale_h)
            y = te_scale(y, *m->scale_y, *m->scale_h);
    }
    touchevent_release_game(m, x, y);
    if (m->is_pad && m->is_pad() != 0)
        te_grt4(m, x, y);
    else
        te_grt(m, x, y);
}

/* dragTouchEvent @0x33204 (Ghidra; ELF 0x23204), unidad u73.
 * Orden ASM 0x2320e..0x2326e: gate checkReturnKey()==0 (bl 0x60b88,
 * bne 0x2326e); escala; SIN readyTouchPress; dragGameTouchEvent bl
 * 0x22db8; isPad bl 0x6c090: !=0 -> gamePlayingPressTouch4iPad(x,y,1)
 * bl 0x5092c (movs r2,#1 @0x2325c), si no gamePlayingPressTouch(x,y,1)
 * bl 0x5053c (movs r2,#1 @0x23268). */
void touchevent_drag(TouchEvent *m, int x, int y)
{
    if (m->check_return_key && m->check_return_key() != 0)
        return;
    if (m->scale_flag && *m->scale_flag != 0) {
        if (m->scale_x && m->scale_w)
            x = te_scale(x, *m->scale_x, *m->scale_w);
        if (m->scale_y && m->scale_h)
            y = te_scale(y, *m->scale_y, *m->scale_h);
    }
    touchevent_drag_game(m, x, y);
    if (m->is_pad && m->is_pad() != 0)
        te_gpt4(m, x, y, 1);
    else
        te_gpt(m, x, y, 1);
}
