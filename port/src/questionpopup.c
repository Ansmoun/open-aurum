/* questionpopup.c — popup de pregunta izq/der (ver questionpopup.h). */
#include "questionpopup.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>

QuestionPopup *questionpopup_init(void)
{
    return (QuestionPopup *)calloc(1, sizeof(QuestionPopup));
}

void questionpopup_free(QuestionPopup *m)
{
    free(m);
}

static void qp_log(QuestionPopup *m, const char *fmt, ...)
{
    va_list ap;

    if (m->draw_log_count >= 32)
        return;
    va_start(ap, fmt);
    vsnprintf(m->draw_log[m->draw_log_count % 32],
              sizeof m->draw_log[0], fmt, ap);
    va_end(ap);
    m->draw_log_count++;
}

/* drawLeftRightQuestionPopup @0x37f50 (Ghidra; ELF 0x27f50), unidad u77.
 * Orden ASM 0x27f54..0x2805e: getPopupInfo bl 0x2785c (sp[0x18]); area bl
 * 0x277bc (r4); gate info+0x88 != 0 (cmp/beq @0x27f66); drawGameUIBox
 * bl 0x61670 (area[2..5], 0, 1); GRP_DrawImage bl 0x6964a (imgs+0x44,
 * area[2]+area[4]-0x19, area[3]+8, 0, 1); getStrHalfHeight bl 0x62622
 * (info+0x88, area[4]-0x14); drawSimpleText bl 0x622ac (info+0x88,
 * area[0], area[1]-(area[5]>>3)-h, area[4]-0x28, 3, 1, *(info+0x84));
 * drawGameUIWidthBox bl 0x61964 x2 (izq y der, 0, 0x10); GRP_SetColor
 * bl 0x69228 (0xcccccc); GL_DrawString bl 0x6c414 x2 (KEY_STR_1977/
 * 1978, (area[0xc]>>1)+caja_x, (area[0xd]>>1)+caja_y, 4); cursor final:
 * si (s8)*0x10ede0 == 0 -> caja izq, si no caja der; GRP_DrawImage
 * (imgs+0x18, caja_x + area[0xc] - 0x14, caja_y + area[0xd] - 10, 0, 0). */
void questionpopup_draw(QuestionPopup *m)
{
    uintptr_t info;
    const uint32_t *a;
    const char *str;
    int h;
    uint32_t title_img, cursor_img;
    int bx, by;

    if (!m->get_popup_info || !m->get_popup_area)
        return;
    info = m->get_popup_info();
    a = m->get_popup_area();
    str = (const char *)(info + 0x88);
    if (str == 0)
        return;
    title_img = m->ui_imgs[0x44 / 4];
    cursor_img = m->ui_imgs[0x18 / 4];
    if (m->draw_game_ui_box)
        m->draw_game_ui_box((int)a[2], (int)a[3], (int)a[4], (int)a[5], 0,
                            1);
    qp_log(m, "B %d %d %d %d 0 1", a[2], a[3], a[4], a[5]);
    if (m->grp_draw_image)
        m->grp_draw_image(title_img, (int)(a[2] + a[4]) - 0x19,
                          (int)a[3] + 8, 0, 1);
    qp_log(m, "I %x %d %d 0 1", title_img, (int)(a[2] + a[4]) - 0x19,
           (int)a[3] + 8);
    h = m->get_str_half_height ? m->get_str_half_height(str,
                                             (int)a[4] - 0x14) : 0;
    if (m->draw_simple_text)
        m->draw_simple_text(str, (int)a[0],
                            (int)a[1] - ((int)a[5] >> 3) - h,
                            (int)a[4] - 0x28, 3, 1,
                            *(const uint32_t *)(info + 0x84));
    qp_log(m, "D %s %d %d %d 3 1", str, a[0],
           (int)a[1] - ((int)a[5] >> 3) - h, (int)a[4] - 0x28);
    if (m->draw_game_ui_width_box) {
        m->draw_game_ui_width_box((int)a[8], (int)a[9], (int)a[0xc], 0,
                                  0x10);
        qp_log(m, "W %d %d %d 0 16", a[8], a[9], a[0xc]);
        m->draw_game_ui_width_box((int)a[0xa], (int)a[0xb], (int)a[0xc], 0,
                                  0x10);
        qp_log(m, "W %d %d %d 0 16", a[0xa], a[0xb], a[0xc]);
    }
    if (m->grp_set_color)
        m->grp_set_color(0xccccccu);
    qp_log(m, "C cccccc");
    if (m->gl_draw_string) {
        m->gl_draw_string("KEY_STR_1977",
                          ((int)a[0xc] >> 1) + (int)a[8],
                          ((int)a[0xd] >> 1) + (int)a[9], 4);
        qp_log(m, "S KEY_STR_1977 %d %d 4", (int)(a[0xc] >> 1) + (int)a[8],
               (int)(a[0xd] >> 1) + (int)a[9]);
        m->gl_draw_string("KEY_STR_1978",
                          ((int)a[0xc] >> 1) + (int)a[0xa],
                          ((int)a[0xd] >> 1) + (int)a[0xb], 4);
        qp_log(m, "S KEY_STR_1978 %d %d 4", (int)(a[0xc] >> 1) + (int)a[0xa],
               (int)(a[0xd] >> 1) + (int)a[0xb]);
    }
    if ((int8_t)(m->side_flag ? *m->side_flag : 0) == 0) {
        bx = (int)a[8];
        by = (int)a[9];
    } else {
        bx = (int)a[0xa];
        by = (int)a[0xb];
    }
    if (m->grp_draw_image)
        m->grp_draw_image(cursor_img, bx + (int)a[0xc] - 0x14,
                          by + (int)a[0xd] - 10, 0, 0);
    qp_log(m, "I %x %d %d 0 0", cursor_img, bx + (int)a[0xc] - 0x14,
           by + (int)a[0xd] - 10);
}

/* leftRightQuestionPopupTouch @0x3af78 (Ghidra; ELF 0x2af78), unidad u78.
 * Orden ASM 0x2af7c..0x2b03e: getTouchEvent bl 0x22e24; getPopupArea bl
 * 0x277bc; readyTouchPress bl 0x22d60, bne fin (procede con == 0);
 * rect IZQ = (area[8], area[9], area[0xc], area[0xd]): hit -> wearItem
 * (*(int*)0x11181c, (s8)getSortIndex((s8)*0x10ea51), 3) bl 0x5fa70 +
 * setPopupType(0) bl 0x29e14; rect DER = (area[0xa], area[0xb], ...):
 * hit -> wearItem(..., 4) + setPopupType(0); rect cerrar = (area[2]+
 * area[4]-0x19, area[3]+8, 0x28, 0x28): hit -> setPopupType(0) +
 * play(0x1c, 0) bl 0x58a20; miss -> return. */
void questionpopup_touch(QuestionPopup *m)
{
    const uint8_t *t;
    const uint32_t *a;
    int hit;
    int item, sort;

    if (!m->get_touch_event || !m->get_popup_area ||
        !m->ready_touch_press || !m->close_point_to_rect)
        return;
    t = m->get_touch_event();
    a = m->get_popup_area();
    if (m->ready_touch_press() != 0)
        return;
    {
        int px = t[0] | (t[1] << 8) | (t[2] << 16) | (t[3] << 24);
        int py = t[4] | (t[5] << 8) | (t[6] << 16) | (t[7] << 24);

        hit = m->close_point_to_rect(px, py, (int)a[8], (int)a[9],
                                     (int)a[0xc], (int)a[0xd]);
        if (hit == 0) {
            hit = m->close_point_to_rect(px, py, (int)a[0xa], (int)a[0xb],
                                         (int)a[0xc], (int)a[0xd]);
            if (hit == 0) {
                hit = m->close_point_to_rect(px, py,
                                             (int)(a[2] + a[4]) - 0x19,
                                             (int)a[3] + 8, 0x28, 0x28);
                if (hit == 0)
                    return;
                if (m->set_popup_type) {
                    m->set_popup_type(0);
                    m->spt_count++;
                    m->last_spt = 0;
                }
                if (m->play) {
                    m->play(0x1c, 0);
                    m->play_count++;
                    m->last_play_id = 0x1c;
                    m->last_play_flag = 0;
                }
                return;
            }
            hit = 4;
        } else {
            hit = 3;
        }
        item = m->item_id ? *m->item_id : 0;
        sort = (int8_t)(m->get_sort_index
                            ? m->get_sort_index((int)(signed char)(m->
                                              sort_byte ? *m->sort_byte
                                                        : 0))
                            : 0);
        if (m->wear_item) {
            m->wear_item(item, sort, hit);
            m->wear_count++;
            m->last_wear_item = item;
            m->last_wear_sort = sort;
            m->last_wear_hand = hit;
        }
        if (m->set_popup_type) {
            m->set_popup_type(0);
            m->spt_count++;
            m->last_spt = 0;
        }
    }
}
