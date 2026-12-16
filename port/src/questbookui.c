/* questbookui.c — libro de quests, UI (ver questbookui.h para el asm). */
#include "questbookui.h"

#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

QuestBookUI *questbookui_init(void)
{
    return (QuestBookUI *)calloc(1, sizeof(QuestBookUI));
}

void questbookui_free(QuestBookUI *m)
{
    free(m);
}

static void qbui_log(QuestBookUI *m, const char *fmt, ...)
{
    va_list ap;

    if (m->draw_log_count >= 48)
        return;
    va_start(ap, fmt);
    vsnprintf(m->draw_log[m->draw_log_count % 48], sizeof m->draw_log[0],
              fmt, ap);
    va_end(ap);
    m->draw_log_count++;
}

static int qbui_pages(int count)
{
    int q = count / 6;                 /* blx __divsi3 @0x33e70 */
    int r = count % 6;                 /* blx __aeabi_idivmod @0x33e7a */

    if (r > 0)                         /* ble 0x33e8e @0x33e86 */
        q++;
    return q;
}

static void qbui_play(QuestBookUI *m, int id)
{
    if (m->play)
        m->play(id, 0);
    m->play_count++;
    m->last_play_id = id;
    m->last_play_flag = 0;
}

/* inGameMenuQuestBookKey @0x43e5c (Ghidra; ELF 0x33e5c), unidad u64.
 * Despachador de keycodes por cadena if/else (SIN jumptable; orden de
 * comparaciones verificado contra ASM 0x33e9a..0x33eec).
 * HALLAZGO (binario manda): kc -3 = cursor-5 (ASM 0x33ec2 beq 0x33f28),
 * el pdc lo presenta como no-op. */
void questbookui_key(QuestBookUI *m)
{
    int count;
    int pages;
    int kc;

    if (!m->quest_total || !m->bkey_1066f8 || !m->keycode_1066f4 ||
        !m->sel_cursor || !m->list_src)
        return;

    count = (int16_t)*m->quest_total;          /* ldrsh r6 @0x33e6c */
    pages = qbui_pages(count);
    if (*m->bkey_1066f8 == 0)                  /* ldrb/cmp/bne @0x33e92 */
        return;
    kc = *m->keycode_1066f4;                   /* ldr r3,[r3] @0x33e9e */

    if (kc == -1 || kc == 0x32) {              /* beq 0x33eee @0x33ea2/eda */
        /* cursor-1 (0x33eee..fc): store solo si 0 < (s8)sel */
        unsigned char b = *m->sel_cursor;

        if ((int32_t)(b << 24) > 0)
            *m->sel_cursor = (uint8_t)(b - 1);
        return;
    }
    if (kc == -2 || kc == 0x38) {              /* 0x33eca/eec->0x33efe */
        /* cursor+1 (0x33efe..26): store SIEMPRE (sel+1), clamp a
         * pages*5-1 si (s8)(sel+1) >= pages*5 */
        int p5 = pages * 5;                    /* lsls#2+add @0x33f0e..14 */
        unsigned char b = (uint8_t)(*m->sel_cursor + 1);

        *m->sel_cursor = b;                    /* strb @0x33f0c */
        if ((int8_t)b >= p5)                   /* cmp/bge @0x33f18 */
            *m->sel_cursor = (uint8_t)(p5 - 1);
        return;
    }
    if (kc == -3 || kc == 0x34) {              /* beq 0x33f28 @0x33ec2/ece */
        /* cursor-5 (0x33f28..38): store solo si (s8)sel > 4 */
        unsigned char b = *m->sel_cursor;

        if ((int8_t)b > 4)
            *m->sel_cursor = (uint8_t)(b - 5);
        return;
    }
    if (kc == -4 || kc == 0x36) {              /* beq 0x33f3a @0x33eaa/ee2 */
        /* cursor+5 (0x33f3a..56): store solo si (s8)sel+5 < pages*5 */
        unsigned char b = *m->sel_cursor;

        if ((int8_t)b + 5 < pages * 5)
            *m->sel_cursor = (uint8_t)(b + 5);
        return;
    }
    if (kc == -0x10 || kc == 0x30) {           /* beq 0x340cc @0x33eb4/d6 */
        /* volver (0x340cc..e0): changeInGameMenu(0x1c,0) @bl 0x2cbb0 +
         * *(u8*)0x10ea3e = 5 (strb @0x340dc) + play(0x1c,0) @bl 0x58a20 */
        if (m->change_in_game_menu)
            m->change_in_game_menu(0x1c, 0);
        m->change_count++;
        m->last_change_state = 0x1c;
        m->last_change_init = 0;
        *m->row_state = 5;
        qbui_play(m, 0x1c);
        return;
    }
    if (kc == -5 || kc == 0x35) {              /* beq 0x33f5a @0x33eba/ee4 */
        /* seleccion (0x33f5a..ca): gate (s8)sel < count @0x33f66 */
        int sel = (int8_t)*m->sel_cursor;
        int id, flag;
        uint32_t color;
        const char *name;
        const char *text;
        uintptr_t popup_arg;

        if (sel >= count)
            return;
        id = m->list_src[sel];        /* ldrsh [r3*2,r6] @0x33f72 */

        if (m->check_show_quest)               /* bl 0x33db0 @0x33f74 */
            m->check_show_quest(id);
        m->check_show_count++;
        m->last_check_show_id = id;

        flag = *m->show_flag;                  /* ldrh r1,[r3] @0x33f7e */
        name = m->names_ff + id * 0xff;        /* sp[8]+id*0xff @0x340b2 */
        text = name;
        if (flag != 0) {
            int idx = (int16_t)*m->show_index; /* ldrsh [r3] @0x33f9c/fa */
            int required;
            int value;
            int id2 = m->list_src[sel]; /* re-leido @0x3400c/6c */
            const char *condp;

            if (flag == 1)                     /* cmp r1,#1 @0x33fa0 */
                required = (int16_t)*(const uint16_t *)(m->prog1 +
                                                        idx * 8 + 6);
            else
                required = (int16_t)*(const uint16_t *)(m->prog2 +
                                                        idx * 6 + 4);
            value = (int16_t)*m->show_value;   /* ldrsh [r6] @0x33fce */
            name = m->names_ff + id2 * 0xff;   /* @0x34012..1a */
            if (value < required) {            /* cmp r2,r0; blt @0x33fd8 */
                /* progreso (0x34002..62): sprintf fmt "%s|`1%s|( %d/%d )$" */
                if (flag == 1) {
                    int off = (int16_t)*(const uint16_t *)(m->prog1 +
                                                           idx * 8 + 2);

                    condp = m->cond1_39 + off * 0x39;
                } else {
                    int off = (int16_t)*(const uint16_t *)(m->prog2 +
                                                           idx * 6 + 2);

                    condp = m->cond2_2d + off * 0x2d;
                }
                if (m->text_buffer)
                    snprintf(m->text_buffer, 0xff,
                             "%s|`1%s|( %d/%d )$", name, condp, value,
                             required);
            } else {
                /* completado (0x33fdc..ff4): sprintf fmt "%s|`3-완료-$" */
                if (m->text_buffer)
                    snprintf(m->text_buffer, 0xff, "%s|`3-완료-$", name);
            }
            id = id2;
            text = m->text_buffer;
        }
        popup_arg = (uintptr_t)(m->popup_31 + id * 0x31); /* *0x31 @0x34070 */
        if (m->completed[id] == 0)
            color = 0xf5b802u;                 /* ldr 0x34134 @0x3407e/aa */
        else
            color = 0x68a5f1u;                 /* ldr 0x34138 @0x34082/ae */
        if (m->set_popup_info)                 /* bl 0x2b334 @0x340c4 */
            m->set_popup_info(popup_arg, color, text, 0xfff9d7u,
                              -1, 0x17);
        m->popup_info_count++;
        m->last_popup_a = popup_arg;
        m->last_popup_b = color;
        m->last_popup_str = text;
        m->last_popup_c = 0xfff9d7u;
        m->last_popup_d = -1;
        m->last_popup_e = 0x17;
        qbui_play(m, 0x1b);                    /* movs r0,#0x1b @0x340c8 */
        return;
    }
    return;                                    /* b 0x340e4 (default) */
}

/* inGameMenuQuestBookTouch @0x43c54 (Ghidra; ELF 0x33c54), unidad u65.
 * Orden de rects verificado contra ASM 0x33c76..0x33d8e. */
void questbookui_touch(QuestBookUI *m)
{
    int x, y;
    unsigned char sel_entry;

    if (!m->get_touch_event || !m->ready_touch_press ||
        !m->close_point_to_rect || !m->sel_cursor || !m->row_state ||
        !m->list_src || !m->quest_total)
        return;
    if (!m->get_touch_event())                 /* bl 0x22e24 @0x33c58 */
        return;
    x = m->touch[0] | (m->touch[1] << 8) | (m->touch[2] << 16) |
        (m->touch[3] << 24);                   /* ldr r0,[r4] @0x33c78 */
    y = m->touch[4] | (m->touch[5] << 8) | (m->touch[6] << 16) |
        (m->touch[7] << 24);                   /* ldr r1,[r4,#4] */
    sel_entry = *m->sel_cursor;                /* ldrb @0x33c66, sp[0x14] */
    if (m->ready_touch_press())                /* bl 0x22d60 @0x33c6a */
        return;

    if (m->close_point_to_rect(x, y, 10, 0x10a, 0x28, 0x28)) {
        /* flecha prev (0x33c76..9e): sel-6 solo si (s8)sel > 5 */
        if ((int8_t)*m->sel_cursor > 5)
            *m->sel_cursor = (uint8_t)(*m->sel_cursor - 6);
        return;
    }
    if (m->close_point_to_rect(x, y, 0xd7, 0x10a, 0x28, 0x28)) {
        /* flecha next (0x33ca0..fc): sel+6 si (s8)sel+6 < pages*6 */
        int count = (int16_t)*m->quest_total;  /* ldrsh @0x33cbe */
        int pages = qbui_pages(count);

        if ((int8_t)*m->sel_cursor + 6 < pages * 6)
            *m->sel_cursor = (uint8_t)(*m->sel_cursor + 6);
        return;
    }
    {
        /* filas (0x33cfe..4e): 6 rects (0x14, 0x36+i*0x25, 0xdc, 0x21) */
        int i, ry;

        for (i = 0, ry = 0x36; i < 6; i++, ry += 0x25) {
            int id;

            if (!m->close_point_to_rect(x, y, 0x14, ry, 0xdc, 0x21))
                continue;
            id = m->list_src[i];      /* ldrsh [r6*2,r3] @0x33d28 */
            if (id < 0)                        /* cmp/blt @0x33d2a */
                return;
            *m->row_state = (uint8_t)i;        /* strb r7 @0x33d34 */
            *m->sel_cursor = (uint8_t)(i + ((int8_t)sel_entry / 6) * 6);
                                               /* blx div + muls 6 @0x33d3c..4c */
            return;
        }
    }
    if (m->close_point_to_rect(x, y, m->scrwidth - 0x28, 0, 0x28, 0x28)) {
        /* cerrar (0x33d5c..8e): setGameStatusGameMenu(4) @bl 0x29eac +
         * changeInGameMenu(0x1c,0) @bl 0x2cbb0 (r1 = residuo 0) +
         * *(u8*)0x10ea3e = 6 + play(0x1c,0) */
        if (m->set_game_status_game_menu)
            m->set_game_status_game_menu(4);
        m->game_menu_status = 4;
        if (m->change_in_game_menu)
            m->change_in_game_menu(0x1c, 0);
        m->change_count++;
        m->last_change_state = 0x1c;
        m->last_change_init = 0;
        *m->row_state = 6;
        qbui_play(m, 0x1c);
    }
}

/* drawInGameMenuQuestBook @0x44144 (Ghidra; ELF 0x34144), unidad u66.
 * Secuencia de dibujo 1:1 con el pdc (0x44144..0x443b8) verificado contra
 * la matriz Fase 0 (ASM contrastado en docs/fase0_eventos_cutscene.md). */
void questbookui_draw(QuestBookUI *m)
{
    int count, pages, sel, page, page_rem, base, y, i;
    const int16_t *cursor;
    int id = -1;

    if (!m->quest_total || !m->sel_cursor || !m->list_src)
        return;
    count = (int16_t)*m->quest_total;          /* ldrsh [r5] @0x44158 */
    pages = count / 6;                         /* __divsi3 @0x4415e */
    sel = (int8_t)*m->sel_cursor;              /* ldrb @0x44168 */
    page = sel / 6;                            /* __divsi3 @0x44170 */
    page_rem = sel % 6;                        /* __aeabi_idivmod @0x44178 */
    if (count % 6 > 0)                         /* @0x4417e..84 */
        pages++;

    if (m->draw_game_ui_box)                   /* bl @0x4419a */
        m->draw_game_ui_box(0, 0, m->scrwidth, m->scrheight, 0, 2);
    qbui_log(m, "B 0 0 %d %d 0 2", m->scrwidth, m->scrheight);
    if (m->draw_game_ui_width_box)             /* bl @0x441ae */
        m->draw_game_ui_width_box(4, 4, 0x46, 0, 0x11);
    qbui_log(m, "W 4 4 70 0 17");
    if (m->grp_set_color)
        m->grp_set_color(0x94a6c4u);           /* 0x441b2 */
    if (m->gl_set_font_type)
        m->gl_set_font_type(2);                /* 0x441bc */
    if (m->draw_thick_string)
        m->draw_thick_string("KEY_STR_94", 0x27, 0xe, 4); /* @0x441c6 */
    qbui_log(m, "T KEY_STR_94 39 14 4");
    if (m->gl_set_font_type)
        m->gl_set_font_type(1);                /* 0x441d6 */
    if (m->grp_set_color)
        m->grp_set_color(0x313958u);           /* 0x441e6 */
    if (m->grp_fill_box) {                     /* bl @0x441fe */
        int a = m->screen_a;

        m->grp_fill_box(a + 10, 0x28, (m->scrwidth >> 1) - 0x14,
                        m->scrheight - 0x41, 0, 2);
    }
    qbui_log(m, "F %d 40 %d %d 0 2", m->screen_a + 10,
             (m->scrwidth >> 1) - 0x14, m->scrheight - 0x41);

    base = page * 6;                           /* cVar3*6 @0x44210 */
    cursor = m->list_src + (int16_t)base;      /* @0x44214..18 */
    for (i = 0, y = 0x37; i < 6; i++, y += 0x25, cursor++) {
        if (m->grp_set_color)
            m->grp_set_color(0x233145u);       /* 0x44220 */
        if (m->grp_fill_box)
            m->grp_fill_box(0x14, y, 0xdc, 0x15, 0, 2); /* @0x4422c */
        qbui_log(m, "F 20 %d 220 21 0 2", y);
        if ((int16_t)i == (int16_t)page_rem) { /* @0x44234 */
            if (m->grp_set_color)
                m->grp_set_color(0x4263a6u);   /* 0x4423c */
            if (m->grp_fill_box)
                m->grp_fill_box(0x14, y, 0xdc, 0x15, 0, 2);
            qbui_log(m, "F 20 %d 220 21 0 2", y);
        }
        if (i + base < count && *cursor >= 0) { /* @0x44246..4e */
            int rid = *cursor;
            uint32_t c = 0x68a5f1u;

            if (m->completed[rid] == 0)        /* ldrsb @0x4425e */
                c = 0xf5b802u;                 /* 0x44266 */
            if (m->grp_set_color)
                m->grp_set_color(c);
            if (m->gl_draw_string)             /* bl @0x44272 */
                m->gl_draw_string(m->popup_31 + rid * 0x31, 0x82, y + 3, 1);
            qbui_log(m, "S %s 130 %d 1", m->popup_31 + rid * 0x31, y + 3);
        }
    }
    if (sel < count) {                         /* cmp @0x44288 */
        int x2 = m->screen_a + (m->screen_a >> 1); /* @0x44290..94 */
        int w2 = (m->scrwidth >> 1) - 0x50;    /* @0x44298 */
        uint32_t c;
        char *buf = m->text_buffer;

        id = m->list_src[sel];        /* ldrsh @0x442a6 */
        if (m->check_show_quest)               /* bl 0x33db0 @0x442b2 */
            m->check_show_quest(id);
        m->check_show_count++;
        m->last_check_show_id = id;
        c = (m->completed[id] == 0) ? 0xf5b802u : 0x68a5f1u; /* @0x442bc..c8 */
        if (m->draw_simple_text)               /* bl @0x442d8 */
            m->draw_simple_text(m->popup_31 + id * 0x31, x2, 0x3c, w2, 5,
                                1, c);
        qbui_log(m, "D %s %d 60 %d 5 1 %x", m->popup_31 + id * 0x31, x2,
                 w2, c);
        {
            int flag = *m->show_flag;          /* ldrh @0x442f4 */

            if (flag == 0) {
                buf = (char *)(m->names_ff + id * 0xff); /* @0x442fc */
            } else {
                int idx = (int16_t)*m->show_index;   /* ldrsh @0x44302 */
                int required, value;
                const char *s1, *s2;

                if (flag == 1)                 /* cmp @0x44306 */
                    required = (int16_t)*(const uint16_t *)(m->prog1 +
                                                            idx * 8 + 6);
                else
                    required = (int16_t)*(const uint16_t *)(m->prog2 +
                                                            idx * 6 + 4);
                value = (int16_t)*m->show_value; /* ldrsh @0x44316 */
                s1 = m->get_localized_string
                         ? m->get_localized_string(m->names_ff +
                                                   id * 0xff)
                         : m->names_ff + id * 0xff;
                if (value < required) {        /* cmp @0x44328 */
                    char condp[64];
                    int off;

                    if (flag == 1) {
                        off = (int16_t)*(const uint16_t *)(m->prog1 +
                                                           idx * 8 + 2);
                        snprintf(condp, sizeof condp, "%s",
                                 m->cond1_39 + off * 0x39); /* @0x44338..48 */
                    } else {
                        off = (int16_t)*(const uint16_t *)(m->prog2 +
                                                           idx * 6 + 2);
                        snprintf(condp, sizeof condp, "%s",
                                 m->cond2_2d + off * 0x2d); /* @0x44350..60 */
                    }
                    s2 = m->get_localized_string
                             ? m->get_localized_string(condp) : condp;
                    snprintf(buf, 0xff, "%s\n%s\n ( %d/%d )", s1, s2,
                             value, required); /* fmt 0x860f1 @0x44398 */
                } else {
                    s2 = m->get_localized_string
                             ? m->get_localized_string("KEY_STR_2025")
                             : "KEY_STR_2025"; /* 0x860de @0x4437a */
                    snprintf(buf, 0xff, "%s\n%s", s1, s2); /* fmt 0x860eb */
                }
                buf = m->text_buffer;
            }
        }
        if (m->draw_simple_text)               /* bl @0x443ac */
            m->draw_simple_text(buf, x2, 100, w2, 5, 1, 0xfff9d7u);
        qbui_log(m, "D %s %d 100 %d 5 1 fff9d7", buf, x2, w2);
    }
    {
        /* puntos de paginacion (0x443bc..0x4446c) */
        int dx = pages * -4 + 0x82;            /* mla/muls @0x443bc..c4 */
        int npages = (pages == 0) ? 1 : pages; /* cmp/beq @0x443ca */
        int cur = sel / 6;                     /* __divsi3 @0x443d2 */
        uint32_t dots_tex = m->ui_imgs[0x10 / 4];   /* [r15,#0x10] @0x443d8 */
        int k, cx = dx;

        for (k = 0; k < npages; k++) {
            int active = (cur == k);
            int px = active ? dx + k * 10 : cx;
            int off = active ? 0 : 6;  /* activo off=0 @0x44526, inactivo 6
                                        * @0x4454c (Fase 2 B-F2.1) */

            if (m->grp_draw_sub_image)         /* bl @0x44450 */
                m->grp_draw_sub_image(px, 0x11b, 6, 6, dots_tex, off, 0,
                                      0, 1);
            qbui_log(m, "SI %d 283 6 6 %x %d 0 0 1", px, dots_tex, off);
            cx += 10;
        }
        if (m->grp_draw_image) {               /* bl @0x44456/0x44460 */
            m->grp_draw_image(m->ui_imgs[0x98 / 4], 0x1e, 0x11e, 4, 1);
            m->grp_draw_image(m->ui_imgs[0x9c / 4], 0xeb, 0x11e, 4, 1);
        }
        qbui_log(m, "I %x 30 286 4 1", m->ui_imgs[0x98 / 4]);
        qbui_log(m, "I %x 235 286 4 1", m->ui_imgs[0x9c / 4]);
    }
}
