/* sceneinput.c — input de cutscene y dialogo (ver sceneinput.h). */
#include "sceneinput.h"

#include <stdlib.h>

SceneInput *sceneinput_init(void)
{
    return (SceneInput *)calloc(1, sizeof(SceneInput));
}

void sceneinput_free(SceneInput *m)
{
    free(m);
}

/* cutSceneKey @0x57244 (Ghidra; ELF 0x47244), unidad u74. Leaf. Orden ASM
 * 0x47244..0x47266: ldrb *0x1066f8; beq fin; ldr *0x1066f4; cmp #0x23;
 * bne fin; strb 1 en *0x106988. */
void sceneinput_cutscene_key(SceneInput *m)
{
    if (!m->bkey_1066f8 || !m->keycode_1066f4 || !m->skip_106988)
        return;
    if (*m->bkey_1066f8 == 0)
        return;
    if (*m->keycode_1066f4 != 0x23)
        return;
    *m->skip_106988 = 1;
}

/* cutSceneTouch @0x5720c (Ghidra; ELF 0x4720c), unidad u75. Orden ASM
 * 0x4720e..0x4723e: getTouchEvent bl 0x22e24; readyTouchPress bl 0x22d60,
 * bne fin (procede con == 0); rect = (w - 0x4b, 0, 0x4b, 0x23) con
 * w = *0x1ec190 (ldr r2,[slot] / subs #0x4b @0x4722c) y touch x/y via
 * ldm r4!,{r0,r1} @0x4721e; si hit -> pressTouchKeyEvent(0x23) bl 0x22f88
 * (adds r0,r4 con r4 = 0x23 @0x47238). Quirk de retorno: ver cabecera. */
void sceneinput_cutscene_touch(SceneInput *m, int x, int y, int *rx,
                               int *ry)
{
    const uint8_t *t;
    int hit;

    /* push {r0,r1,...}: los params quedan como retorno por defecto */
    *rx = x;
    *ry = y;
    if (!m->get_touch_event || !m->ready_touch_press ||
        !m->close_point_to_rect || !m->screen_w_1ec190)
        return;
    t = m->get_touch_event();
    if (m->ready_touch_press() != 0)
        return;
    *rx = 0x4b;
    *ry = 0x23;
    hit = m->close_point_to_rect(t[0] | (t[1] << 8) | (t[2] << 16) |
                                 (t[3] << 24),
                                 t[4] | (t[5] << 8) | (t[6] << 16) |
                                 (t[7] << 24),
                                 *m->screen_w_1ec190 - 0x4b, 0, 0x4b,
                                 0x23);
    if (hit != 0 && m->press_touch_key_event) {
        m->press_touch_key_event(0x23);
        m->ptke_count++;
        m->last_ptke_key = 0x23;
    }
}

/* dialogTouch @0x5aae8 (Ghidra; ELF 0x4aae8), unidad u76. Orden ASM
 * 0x4aaea..0x4ab84: getTouchEvent; readyTouchPress (procede con == 0);
 * gate *0x110938 < 1 (cmp/bgt @0x4ab04); rect1 = (w - 0x4b, 0, 0x4b,
 * 0x23): hit -> clearAllDialogEmoticon bl 0x4a68c y salta al cierre;
 * miss -> rect2 = (0, 0, w, h) (str w @0x4ab2e, str h @0x4ab36): hit ->
 * gates *0x110953 != 0 y *0x110952 != 0 (return), nextDialogSetting bl
 * 0x4a6b8 (ret 0 -> return); cierre 0x4ab5e..0x4ab80: clearDialogBuffer
 * bl 0x4a71c; putEvent(0x116508, 2, 6, 9, *0x1109c0) bl 0x245dc;
 * setGameStatusGamePlaying((s8)*0x110f00) bl 0x4a8c4. Quirk de retorno:
 * ver cabecera. */
void sceneinput_dialog_touch(SceneInput *m, int x, int y, int *rx, int *ry)
{
    const uint8_t *t;
    int hit, w, h;

    /* push {r0,r1,...}: los params quedan como retorno por defecto */
    *rx = x;
    *ry = y;

    if (!m->get_touch_event || !m->ready_touch_press ||
        !m->close_point_to_rect || !m->counter_110938 ||
        !m->screen_w_1ec190 || !m->screen_h_1ec18c)
        return;
    t = m->get_touch_event();
    if (m->ready_touch_press() != 0)
        return;
    if (*m->counter_110938 > 0)
        return;
    w = *m->screen_w_1ec190;
    h = *m->screen_h_1ec18c;
    *rx = 0x4b;
    *ry = 0x23;
    hit = m->close_point_to_rect(t[0] | (t[1] << 8) | (t[2] << 16) |
                                 (t[3] << 24),
                                 t[4] | (t[5] << 8) | (t[6] << 16) |
                                 (t[7] << 24),
                                 w - 0x4b, 0, 0x4b, 0x23);
    if (hit == 0) {
        *rx = w;
        *ry = h;
        hit = m->close_point_to_rect(t[0] | (t[1] << 8) | (t[2] << 16) |
                                     (t[3] << 24),
                                     t[4] | (t[5] << 8) | (t[6] << 16) |
                                     (t[7] << 24),
                                     0, 0, w, h);
        if (hit == 0)
            return;
        if (m->flag1_110953 && *m->flag1_110953 != 0)
            return;
        if (m->flag2_110952 && *m->flag2_110952 != 0)
            return;
        m->nds_count++;
        if (m->next_dialog_setting) {
            int r = m->next_dialog_setting();

            m->last_nds_ret = r;
            if (r == 0)
                return;
        }
    } else if (m->clear_all_dialog_emoticon) {
        m->clear_all_dialog_emoticon();
        m->cae_count++;
    }
    if (m->clear_dialog_buffer) {
        m->clear_dialog_buffer();
        m->cdb_count++;
    }
    if (m->put_event) {
        m->put_event(m->ev_board_116508, 2, 6, 9,
                     m->dialog_store_1109c0 ? *m->dialog_store_1109c0 : 0);
        m->pe_count++;
        m->last_pe_a2 = 2;
        m->last_pe_a3 = 6;
        m->last_pe_a4 = 9;
        m->last_pe_a5 = m->dialog_store_1109c0 ? *m->dialog_store_1109c0
                                               : 0;
    }
    if (m->set_game_status_game_playing) {
        m->set_game_status_game_playing(m->saved_status_110f00
                                            ? (int)(signed char)*m->
                                              saved_status_110f00
                                            : 0);
        m->sgsp_count++;
        m->last_sgsp_status = m->saved_status_110f00
                                  ? (int)(signed char)*m->
                                    saved_status_110f00
                                  : 0;
    }
}
