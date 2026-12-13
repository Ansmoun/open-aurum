/* ingamemenu.c — unidad 1 del M3: changeInGameMenu @0x3cbb0 1:1, y unidad
 * 2: inGameMenuCharInfoKey @0x30738. Cada caso cita su target ELF de la
 * jumptable @0x2cbd0. "return" del original = epilogo @0x2d658 (pop).
 * Colas compartidas 0x2d554/0x2d556 inlined. Detalle completo en
 * ingamemenu.h y docs/contract_ingamemenu.md.
 *
 * Convencion de arrays: box[]/btn[] son ints y los indices [0..5]/[0..8]
 * corresponden a los offsets de byte 0x00..0x14/0x00..0x20 del original
 * (box[2] = box+0x08, btn[5] = btn+0x14, etc.).
 */
#include "ingamemenu.h"

#include <stdlib.h>


InGameMenu *ingamemenu_init(void)
{
    InGameMenu *m = calloc(1, sizeof *m);
    m->screen_a = 480;
    m->screen_b = 320;
    m->scrwidth = 480;
    m->scrheight = 320;
    return m;
}

void ingamemenu_free(InGameMenu *m)
{
    free(m);
}

/* setSelectIndex @0x38d70: *(int*)0x10ea98 = v. */
static void set_select_index(InGameMenu *m, int v)
{
    m->select_index = v;
}

/* setButtonInfoIndex @0x39b5c: *(int*)0x10eb04 = v. */
static void set_button_info_index(InGameMenu *m, int v)
{
    m->button_info_index = v;
}

/* setButtonInfoIndex @ELF 0x29b5c..0x29b64 (Ghidra 0x39b5c): ldr/add/
 * ldr (GOT 0x79684 -> 0x10eb04) + str r0,[r3] @0x29b62: store plano de
 * 32 bits (golden: global por puntero, patron u91). El getter par
 * @0x29b6c lee el mismo global con ldr plano. */
void ingamemenu_set_button_info_index(int *g, int v)
{
    *g = v;                                  /* str r0,[r3] @0x29b62 */
}

/* setDrawItemInfoStartY2 @0x3cba0: *(int*)0x10eaf0 = v. */
static void set_draw_item_info_start_y2(InGameMenu *m, int v)
{
    m->scroll_start_y2 = v;
}

/* setDrawItemInfoStartY2 @ELF 0x2cba0..0x2cba8 (Ghidra 0x3cba0):
 * ldr/add/ldr (GOT 0x796f4 -> 0x10eaf0) + str r0,[r3] @0x2cba6:
 * store plano de 32 bits (golden: global por puntero, patron u91). */
void ingamemenu_set_draw_item_info_start_y2(int *g, int v)
{
    *g = v;                                  /* str r0,[r3] @0x2cba6 */
}

/* setSendGiftInvenIndex @0x2efc4: *(int*)0x106404 = v. */
static void set_send_gift_inven_index(InGameMenu *m, int v)
{
    m->send_gift_inven_index = v;
}

/* initSendGiftPhoneNumber @0x2ef0c: 0x106474[0] = 0; 0x106473 = 0. */
static void init_send_gift_phone_number(InGameMenu *m)
{
    m->send_gift_phone = 0;
    m->send_gift_phone_idx = 0;
}

/* setBoxUIInfo @0x38cd0 (box = m_stUIBoxArea @0x10eac0):
 * box+0x00=w, +0x04=h, +0x08=x+w/2, +0x0c=y+h/2, +0x10=x, +0x14=y. */
void ingamemenu_set_box_ui_info(InGameMenu *m, int x, int y, int w, int h)
{
    m->box[0] = w;
    m->box[1] = h;
    m->box[2] = x + (w >> 1);
    m->box[3] = y + (h >> 1);
    m->box[4] = x;
    m->box[5] = y;
}

/* setButtonUIBaseInfo @0x38d00: btn+0x00=w, +0x04=h, +0x08=h/2,
 * +0x0c=x, +0x10=y, +0x14=x+w/2, +0x18=a5, +0x1c=a6, +0x20=h+a6. */
void ingamemenu_set_button_ui_base_info(InGameMenu *m, int x, int y, int w,
                                        int h, int a5, int a6)
{
    m->btn[0] = w;
    m->btn[1] = h;
    m->btn[2] = h >> 1;
    m->btn[3] = x;
    m->btn[4] = y;
    m->btn[5] = x + (w >> 1);
    m->btn[6] = a5;
    m->btn[7] = a6;
    m->btn[8] = h + a6;
}

/* setButtonUIInfoByBoxInfo @0x38d2c (r0=box, x=r1, w=r2, h=r3, a5=sp+0x10):
 * btn+0x00=x, +0x04=w, +0x08=w/2, +0x0c=box.y - ((h*(w+a5))-a5)/2,
 * +0x10=box.x - x/2, +0x14=box.x, +0x18=h, +0x1c=a5, +0x20=w+a5.
 * (muls r2,r3,r2 @0x28d3e = h*(w+a5); asrs aritmeticos.) */
void ingamemenu_set_button_ui_info_by_box_info(InGameMenu *m, int x, int w,
                                               int h, int a5)
{
    int t = w + a5;
    int prod = h * t;
    m->btn[0] = x;
    m->btn[1] = w;
    m->btn[2] = w >> 1;
    m->btn[3] = m->box[5] - ((prod - a5) >> 1);
    m->btn[4] = m->box[4] - (x >> 1);
    m->btn[5] = m->box[4];
    m->btn[6] = h;
    m->btn[7] = a5;
    m->btn[8] = t;
}

/* getBoxUIInfo @0x28cf4: devuelve el puntero del record (ldr r0,[pc,#4]
 * @0x28cf4 + add r0,pc @0x28cf6 + ldr r0,[r0] @0x28cf8; GOT 0x79648 ->
 * m_stUIBoxArea). */
int *ingamemenu_get_box_ui_info(InGameMenu *m)
{
    return m->box;
}

/* getButtonUIInfo @0x28d64: mismo patron, GOT 0x79660 ->
 * m_stUIButtonArea. */
int *ingamemenu_get_button_ui_info(InGameMenu *m)
{
    return m->btn;
}

/* setPopupType(0) @0x39e14 (caso 0x1c): hook + registro local. */
static void call_set_popup_type(InGameMenu *m, int type)
{
    m->popup_type = type;
    if (m->set_popup_type)
        m->set_popup_type(type);
}

/* Fallo de la cola de plantilla @0x2d3f2: setGamePlayStatus(1) (bl
 * 0x32850) + setGameStatusGameMenu(0x18) (bl 0x39eac) + return. */
static int template_fail(InGameMenu *m)
{
    m->pending_play_status = 1;
    m->pending_game_menu_status = 0x18;
    return 1;
}

/* Cola de plantilla ELF 0x2cf5a..0x2d3ee: 88 checks i16 sobre S1
 * @0xbaa1a (offsets pares 0x00..0xae, orden exacto del binario; el check
 * de 0x08 compara contra S1[0x00], cmp r1,r2 @0x2cf8e; el ultimo, 0xac
 * contra 0x32, usa bne @0x2d3ee). Devuelve 0 = todos pasan. */
static int template_check(InGameMenu *m)
{
    static const struct { int off, val; } tab[] = {
        {0x00, 0x310}, {0x02, 5}, {0x04, 9}, {0x06, 0}, {0x08, -1},
        {0x0a, 0x0a}, {0x0e, 1}, {0x0c, 0x0f}, {0x10, 0x312}, {0x12, 1},
        {0x14, 9}, {0x16, 1}, {0x18, 0x319}, {0x1a, 1}, {0x1c, 9},
        {0x1e, 1}, {0x20, 0x31a}, {0x22, 1}, {0x24, 9}, {0x26, 0},
        {0x28, 0x2ff}, {0x2a, 1}, {0x2c, 9}, {0x2e, 0}, {0x30, 0x31c},
        {0x32, 5}, {0x34, 0x19}, {0x36, 1}, {0x38, 0x313}, {0x3a, 1},
        {0x3c, 5}, {0x3e, 0}, {0x40, 0x313}, {0x42, 8}, {0x44, 0x26},
        {0x46, 1}, {0x48, 0x316}, {0x4a, 1}, {0x4c, 0x0f}, {0x4e, 0},
        {0x50, 0x317}, {0x52, 1}, {0x54, 0x0a}, {0x56, 0}, {0x58, 0x318},
        {0x5a, 1}, {0x5e, 0}, {0x5c, 8}, {0x60, 0x314}, {0x62, 7},
        {0x64, 0x19}, {0x66, 1}, {0x68, 0x315}, {0x6a, 0x14}, {0x6c, 0x23},
        {0x6e, 0}, {0x70, 0x31d}, {0x72, 1}, {0x74, 9}, {0x76, 0},
        {0x78, 0x31e}, {0x7a, 1}, {0x7c, 9}, {0x7e, 0}, {0x80, 0x31f},
        {0x82, 0x0a}, {0x84, 0x13}, {0x86, 0}, {0x88, 0x320}, {0x8a, 1},
        {0x8c, 0x28}, {0x8e, 1}, {0x90, 0x321}, {0x92, 1}, {0x94, 0x19},
        {0x96, 0}, {0x98, 0x322}, {0x9a, 1}, {0x9c, 0x19}, {0x9e, 0},
        {0xa0, 0x323}, {0xa2, 1}, {0xa4, 0x19}, {0xa6, 0}, {0xa8, 0x324},
        {0xaa, 1}, {0xae, 1}, {0xac, 0x32},
    };
    const uint8_t *s1 = m->s1;
    int i;

    if (!s1) {
        /* struct plantilla no disponible: el original la tiene siempre
         * mapeada; el port no puede verificar los checks. Fallo
         * conservador (mismo camino de fallo del asm). */
        return template_fail(m);
    }
    for (i = 0; i < (int)(sizeof tab / sizeof tab[0]); i++) {
        int off = tab[i].off;
        int16_t field = (int16_t)((uint16_t)s1[off] |
                                  ((uint16_t)s1[off + 1] << 8));
        if (tab[i].val == -1) {
            int16_t base = (int16_t)((uint16_t)s1[0] |
                                     ((uint16_t)s1[1] << 8));
            if (field != base)
                return template_fail(m);
        } else if (field != (int16_t)tab[i].val) {
            return template_fail(m);
        }
    }
    return 0;
}

void ingamemenu_change(InGameMenu *m, int state, int init)
{
    int prev = m->in_game_status;          /* prologo @0x2cbb0..c2 */
    m->in_game_status = (uint8_t)state;
    m->in_game_pre_status = (uint8_t)prev;
    if ((unsigned)state > 0x25)            /* cmp r0,#0x25; bhi @0x2cbc4 */
        return;

    switch (state) {
    case 0:                                 /* 0x2cc48 */
        /* 4 espejos u16 @0x2cc48..76; g_10ea3e=0; cola 0x2d554 con
         * r2=0x10e98b, r3=0 -> g_10e98b=0; cae en caso 1 (0x2cc86). */
        m->g_11c586 = m->g_11c59c;
        m->g_11c584 = m->g_11c596;
        m->g_11c582 = m->g_11c590;
        m->g_11c580 = m->g_11c58a;
        m->g_10ea3e = 0;
        m->g_10e98b = 0;
        /* fall through */
    case 1:                                 /* 0x2cc86 */
        m->g_10ea3e = 3;
        m->g_10eddc = 0;
        if (m->hero) {
            int w = (int16_t)((uint16_t)m->hero[0x13e] |
                              ((uint16_t)m->hero[0x13f] << 8));
            if (w < 0)
                return;
            m->g_10eddc = 1;
        }
        set_button_info_index(m, 0);        /* cola 0x2ccf8 */
        set_draw_item_info_start_y2(m, 0x3e);
        m->g_10ea58 = 0x11e872 + 0x6a * (int)(int8_t)m->g_10ea3e;
        return;

    case 2:                                 /* 0x2ccae */
        m->g_10ea3b = 1;
        m->g_10ea3a = 0;
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;
        m->g_10ea51 = 0;
        m->g_10ea50 = 0;
        m->g_10ea4e = 0;
        m->g_10ea54 = 0;
        m->g_10eddc = 1;
        if (m->rec_123b4a) {
            int v = (int16_t)((uint16_t)m->rec_123b4a[0] |
                              ((uint16_t)m->rec_123b4a[1] << 8));
            if (v < 0)
                return;
        }
        set_button_info_index(m, 0);
        set_draw_item_info_start_y2(m, 0x3e);
        m->g_10ea58 = 0x123b4a + 0x6a * (int)(int8_t)m->g_10ea51;
        return;

    case 4:                                 /* 0x2cd16 */
        m->g_10ea3e = 0;
        m->g_10e9d3 = 0;                    /* cola 0x2d554 (r3=0) */
        return;

    case 5:                                 /* 0x2d54a */
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;                    /* cola 0x2d554 (r3=0) */
        return;

    case 6:                                 /* 0x2cd24 */
        if (init != 0) {
            m->g_10ea3e = 0;
            m->g_10ea3d = 0;
            m->g_10ea3c = 0;                /* cola 0x2d556 (r3=0) */
            return;
        }
        m->g_10ea3d = (uint8_t)init;        /* strb r1 @0x2cd42 */
        m->g_10ea3c = (uint8_t)init;
        m->g_10ea3e = m->g_10e98a;          /* ldrb/strb @0x2cd46..48 */
        return;

    case 7:                                 /* 0x2cd4e */
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x8c, m->screen_b - 0x7c,
                        0x118, 0x10e);
        /* getBoxUIInfo @0x38cf4 + setButtonUIInfoByBoxInfo(box,0x7e,
         * 0x16,4,0x14) @0x2cd74..e6 (b 0x2cde6). */
        ingamemenu_set_button_ui_info_by_box_info(m, 0x7e, 0x16, 4, 0x14);
        return;

    case 9:                                 /* 0x2cd84; cae en 0x25 */
        if (init == 0)
            return;
        m->g_10ea3d = 0;
        m->g_10ea3c = 0;                    /* cola 0x2d554 (r3=0) */
        /* fall through */
    case 0x25:                              /* 0x2cd9a */
        m->g_10ea3d = 0;
        m->g_10ea3c = (uint8_t)(m->g_10fe24 + 2);
        m->g_10fdd9 = 0;                    /* cola 0x2d554 (r3=0) */
        /* fall through */
    case 0xb:                               /* 0x2cdb6 */
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        ingamemenu_set_button_ui_info_by_box_info(m, 0x7e, 0x16, 2, 0x11);
        return;

    case 0xc:                               /* 0x2cdee */
        if (init != 0) {
            set_send_gift_inven_index(m, -1);
            set_select_index(m, 0);
            init_send_gift_phone_number(m);
        }
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        ingamemenu_set_button_ui_info_by_box_info(m, 0xa7, 0x34, 2, 0x0a);
        return;

    case 0xd:                               /* 0x2ce2a */
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        ingamemenu_set_button_ui_info_by_box_info(m, 0xc3, 0x16, 2, 5);
        return;

    case 0xe:                               /* 0x2ce5a (tambien 0x10) */
    case 0x10:
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        ingamemenu_set_button_ui_base_info(m, m->screen_a - 0x72, m->screen_b - 0x3e,
                                0x70, 0x2b, 6, 8);
        return;

    case 0x15:                              /* 0x2d424 */
        if (init == 0)
            return;
        m->g_10e9d2 = 1;
        m->g_10ea3b = 2;
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;
        m->g_10ea51 = 0;
        m->g_10ea4b = 0;
        m->g_10ea4a = 0;
        m->g_10ea4f = 0;
        if ((int8_t)m->g_11c918 == 3) {     /* 0x2d46a..d492 */
            if ((int8_t)m->g_11d9ef <= 0)
                return;
            m->g_10eddc = 1;
            m->g_10ea58 = 0x11d9f0;         /* str r2,[r3] @0x2d5ac */
        } else if ((int8_t)m->g_11c918 == 4) {
            if ((int8_t)m->g_11ccad <= 0)
                return;
            m->g_10eddc = 1;
            m->g_10ea58 = 0x11ccae;
        } else {
            m->g_11c944 = m->g_11c938;      /* str r1,[r2] @0x2d4bc */
            if ((int8_t)m->g_11c941 <= 0)
                return;
            m->g_10eddc = 1;
        }
        set_button_info_index(m, 0);        /* 0x2d5ae */
        set_draw_item_info_start_y2(m, 0x3e);
        return;

    case 0x16:                              /* 0x2d4d6 */
        if (init == 0)
            return;
        if ((int8_t)m->g_10e9d1 == 2)
            m->g_10ea3a = (uint8_t)(int8_t)m->g_10e9d1; /* strb r3 @0x2d4ee */
        m->g_10e9d0 = 0xff;
        m->g_10ea51 = 0;
        m->g_10ea3b = 1;
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;
        m->g_10ea54 = 0;
        return;

    case 0x17:                              /* 0x2d51c */
        if (init == 0)
            return;
        m->g_10e9a3 = 0x14;
        m->g_10e9a1 = 0;
        m->g_10e9a2 = 0;
        m->g_10e9a0 = 0xff;
        m->g_10e999 = 0;                    /* cola 0x2d554 (r3=0) */
        return;

    case 0x18:                              /* 0x2d544; cae en caso 5 */
        if (init == 0)
            return;
        m->g_10ea3e = 0;                    /* 0x2d54a (cuerpo del 5) */
        m->g_10ea3d = 0;                    /* cola 0x2d554 (r3=0) */
        return;

    case 0x1b:                              /* 0x2d55a */
        if (init == 0)
            return;
        m->g_10ea3e = 0;
        m->g_10ea3d = 0;
        m->g_10ea3a = 0;
        m->g_10ea3b = 2;
        m->g_10ea51 = 0;
        m->g_10ea4d = 0;
        m->g_10e989 = 0;
        m->g_10ea54 = 0;
        if (m->g_11ebc4 < 0)
            return;
        m->g_10ea58 = 0x11ebc4;             /* str r3,[r2] @0x2d5a4 */
        m->g_10eddc = 1;
        set_button_info_index(m, 0);
        set_draw_item_info_start_y2(m, 0x3e);
        return;

    case 0x1c:                              /* 0x2cc1c */
        if (init != 0) {
            m->g_10ea3e = 0;                /* strb r2,[r3] @0x2cc26 */
            m->g_10ea3d = 0;                /* strb r2,[r3] @0x2cc34 */
        } else {
            m->g_10ea3e = m->g_10e98a;      /* r2=ldrb 0x10e98a @0x2cc32 */
        }
        call_set_popup_type(m, 0);          /* bl 0x39e14 @0x2cc38 */
        m->g_10eddc = 0;
        return;

    case 0x21:                              /* 0x2cf14 (tambien 0x22) */
    case 0x22:
        if (init != 0)
            set_select_index(m, 0);
        ingamemenu_set_box_ui_info(m, 0, 0, m->scrwidth, m->scrheight);
        ingamemenu_set_button_ui_base_info(m, 0x10, 0x3a,
                                (m->scrwidth >> 1) - 0x12, 0x3f, 6, 8);
        if ((int8_t)m->in_game_status == 0x21)  /* @0x2cf4c..50 */
            m->s2_10e988_0 = 0;
        template_check(m);                  /* fallo -> pendings + return */
        return;

    case 0x23:                              /* 0x2d400 (tambien 0x24) */
    case 0x24:
        m->g_10ea3d = (uint8_t)(m->check_free_power_dungeon
                                ? m->check_free_power_dungeon() : 0);
        m->g_10ea3c = 0;
        if (m->search_item_from_inven) {
            const uint8_t *it = m->search_item_from_inven();
            if (it)
                m->g_10ea3c = (uint8_t)((uint16_t)it[2] |
                                        ((uint16_t)it[3] << 8));
        }
        return;

    case 0xa:                               /* 0x2d650 (tambien 0x1d) */
    case 0x1d:
        m->g_10ea3d = 0;
        return;

    default:                                /* 0x2d658: solo el epilogo */
        return;
    }
}

/* ---- unidad 2: inGameMenuCharInfoKey @0x40738 (Ghidra; ELF 0x30738) ---- */

/* play @0x68a20 (Ghidra), bl @0x307e4 / @0x308c8: play(id, flag).
 * r1 = flag = 0 en ambas llamadas del original. */
static void do_play(InGameMenu *m, int id, int flag)
{
    m->play_count++;
    m->last_play_id = id;
    m->last_play_flag = flag;
    if (m->play)
        m->play(id, flag);
}

/* setPopupInfo @0x3b334 (Ghidra), bl @0x308b2: a=r0, b=r1, str=r2,
 * c=r3, d=sp[0], e=sp[4] (d = -1 via rsbs @0x308a6, e = 4 @0x308a2). */
static void do_set_popup_info(InGameMenu *m, int a, int b, const char *str,
                              int c, int d, int e)
{
    m->popup_info_count++;
    m->popup_info_a = a;
    m->popup_info_b = b;
    m->popup_info_str = (uintptr_t)str;
    m->popup_info_c = c;
    m->popup_info_d = d;
    m->popup_info_e = e;
    if (m->set_popup_info)
        m->set_popup_info(a, b, str, c, d, e);
}

/* inGameMenuCharInfoKey @0x30738 (ELF; push {r0,r1,r2,r4,r5,lr}).
 * Dispatch de keyCode (arbol de adds/beq @0x30750..0x30798):
 *   -1 / 0x32 -> a3e izq   @0x3079a      -3 / 0x34 -> e98b izq @0x307b6
 *   -2 / 0x38 -> a3e der   @0x307a6      -4 / 0x36 -> e98b der @0x307c8
 *   -5 / 0x35 -> gasto     @0x307e0      -0x10 / 0x30 -> case E @0x3083c
 *   resto     -> epilogo @0x308cc (pop), sin efecto.
 * Wraps de tabs con lsls/lsrs #0x18 (u8) @0x307d8..da. */
void ingamemenu_charinfo_key(InGameMenu *m)
{
    int kc;

    /* **(0x1066f8) bKey: ldrb+cmp @0x30742..46; 0 -> epilogo @0x30748. */
    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;
    /* **(0x1066f4) keyCode: ldr r3,[r3] @0x3074e. El original no puede
     * tener el slot a NULL; el port devuelve sin efecto (AVISO). */
    if (m->keycode_1066f4 == NULL)
        return;
    kc = *m->keycode_1066f4;

    if (kc == -1 || kc == 0x32) {           /* @0x3079a: a3e izq */
        /* r3 = 3 @0x307a2; beq (==0) conserva 3; si no, r2-1 @0x307c4. */
        m->g_10ea3e = (m->g_10ea3e == 0) ? 3 : (uint8_t)(m->g_10ea3e - 1);
        return;                             /* b 0x308cc @0x307de */
    }
    if (kc == -2 || kc == 0x38) {           /* @0x307a6: a3e der */
        /* r3 = 0 @0x307ae; bne (!=3) -> r2+1 @0x307d6; ==3 conserva 0. */
        m->g_10ea3e = (m->g_10ea3e == 3) ? 0 : (uint8_t)(m->g_10ea3e + 1);
        return;
    }
    if (kc == -3 || kc == 0x34) {           /* @0x307b6: e98b izq */
        /* r3 = 2 @0x307be; beq (==0) conserva 2; si no, r2-1 @0x307c4. */
        m->g_10e98b = (m->g_10e98b == 0) ? 2 : (uint8_t)(m->g_10e98b - 1);
        return;
    }
    if (kc == -4 || kc == 0x36) {           /* @0x307c8: e98b der */
        /* r3 = 0 @0x307d0; bne (!=2) -> r2+1 @0x307d6; ==2 conserva 0. */
        m->g_10e98b = (m->g_10e98b == 2) ? 0 : (uint8_t)(m->g_10e98b + 1);
        return;
    }
    if (kc == -5 || kc == 0x35) {           /* case D @0x307e0: gastar */
        const void *leader;
        uint16_t *stat;
        int pts;

        do_play(m, 0x1b, 0);                /* r0=0x1b r1=0 @0x307e0..e4 */
        if (m->unit_index_11181c == NULL)
            return;                         /* AVISO: slot siempre valido */
        leader = *(void *const *)m->unit_index_11181c;  /* ldr r2,[r3] @0x307ec */
        if (leader == NULL)
            return;                         /* AVISO: lider siempre valido */
        /* pts = *(int*)(lider + 0xc0) @0x307f0..f2; ble -> epilogo. */
        pts = *(const int *)((const uint8_t *)leader + 0xc0);
        if (pts <= 0)
            return;                         /* ble 0x308cc @0x307f6 */
        /* (s8)a3e con cmp r0,#3 bhi @0x307fe..02: solo 0..3 pasa. */
        if (m->g_10ea3e > 3)
            return;                         /* bhi 0x308cc @0x30802 */
        /* dispatch case_uqi @0x30806 (lr=0x3080a), tabla de bytes en
         * ELF 0x3080a..0d = 02 04 06 08 (los lsls/lsrs del desensamblado
         * son la tabla, no codigo); targets @0x3080e/12/16/1a. */
        stat = (m->g_10ea3e == 0) ? &m->g_11c59c
             : (m->g_10ea3e == 1) ? &m->g_11c596
             : (m->g_10ea3e == 2) ? &m->g_11c590 : &m->g_11c58a;
        /* cap 399 (0x18f, pool @0x308e8): ldrsh+sxt; cmp r0,r3 bgt. */
        if ((int16_t)*stat > 399)
            return;                         /* bgt 0x308cc @0x30826 */
        *stat = (uint16_t)(*stat + 1);      /* adds r5,#1; strh @0x3082a/30 */
        *(int *)((uint8_t *)leader + 0xc0) = pts - 1;   /* @0x3082e/34 */
        m->reset_stat_count++;              /* bl 0x5d174 @0x30836, r0=lider */
        m->last_reset_unit = leader;
        if (m->reset_my_stat)
            m->reset_my_stat(leader);
        return;                             /* b 0x308cc @0x3083a */
    }

    if (kc == -0x10 || kc == 0x30) {        /* case E @0x3083c: tab */
        uint8_t tab = m->g_10ea3f;          /* ldrb @0x30840 */

        if (tab == 0) {                     /* beq 0x30850 @0x30848 */
            /* 4 pares ldrsh+cmp @0x30850..9e; iguales -> change, si no
             * popup. r1 en el bl @0x308ba = (s8)tab fijado @0x30842..44
             * = 0 en esta rama. */
            if ((int16_t)m->g_11c586 == (int16_t)m->g_11c59c &&
                (int16_t)m->g_11c584 == (int16_t)m->g_11c596 &&
                (int16_t)m->g_11c582 == (int16_t)m->g_11c590 &&
                (int16_t)m->g_11c580 == (int16_t)m->g_11c58a)
                ingamemenu_change(m, 0x1c, 0);  /* movs r0,#0x1c @0x308b8 */
            else
                do_set_popup_info(m, 0, -1,     /* rsbs r1 @0x308a6 */
                                  (const char *)(uintptr_t)INGAMEMENU_STR_KEY_1955,
                                  (int)0xfff9d7, -1, 4);  /* r3 / sp[0] / sp[4] */
        } else if ((int8_t)tab == 2) {      /* cmp r1,#2 bne @0x3084a..4c */
            m->g_10ea3f = 0;                /* movs r2,#0; strb @0x308c0..c2 */
        }
        do_play(m, 0x1c, 0);                /* r0=0x1c r1=0 @0x308c4..c8 */
        return;
    }
    /* default: epilogo @0x308cc (pop), sin efecto. */
}

/* ---- unidad 3: inGameMenuCharInfoTouch @0x40918 (Ghidra; ELF 0x30918) -- */

/* isTouchInBox @0x22fac (Ghidra 0x32fac) 1:1, incluido el truco de signo
 * lsrs r0,r1,#0x1f / asrs r2,r3,#0x1f / adcs r0,r2 @0x22fc4..cc y el
 * enmascarado u8 @0x22fce..d0. Caja INCLUSIVA en los 4 bordes. */
static uint8_t touch_in_box(int x, int y, int bx, int by, int bw, int bh)
{
    uint32_t t;
    int lo, hi;

    if (bx > x)                             /* cmp r2,r4; bgt @0x22fb2 */
        return 0;
    hi = bx + bw;                           /* adds r2,r2,r5 @0x22fb8 */
    if (x > hi)                             /* cmp r4,r2; bgt @0x22fba */
        return 0;
    if (by > y)                             /* cmp r3,r1; bgt @0x22fbe */
        return 0;
    lo = (int)((uint32_t)y >> 31);          /* lsrs r0,r1,#0x1f @0x22fc4 */
    t = ((by + bh) < 0) ? 0xFFFFFFFFu : 0u; /* asrs r2,r3,#0x1f @0x22fc8 */
    t += (uint32_t)lo;                      /* adcs r0,r2 @0x22fcc (C = */
    t += ((uint32_t)(by + bh) >= (uint32_t)y) ? 1u : 0u;
    return (uint8_t)((t << 24) >> 24);      /* lsls/lsrs #0x18 @0x22fce..d0 */
}

/* inGameMenuCharInfoTouch @0x30918 (ELF; push {r0,r1,r4,r5,r6,lr}).
 * r4 = *(0x1066d0) via bl 0x22e24 @0x3091a (devuelve la struct touch);
 * estado = (touch[0x10] != 0) via bl 0x22d60 @0x30920 (ldrb @0x22d66,
 * subs/sbcs @0x22d68..6a); si != 0 -> epilogo @0x30986 (bne @0x30926).
 * Dos cajas con isTouchInBox @0x22fac:
 *   hit1 @0x30936: (x, y, 0, 0xb4, 0x8c, 0x8c) -> boton + stat.
 *   hit2 @0x3096e: (x, y, scrwidth-0x29, 0, 0x28, 0x28) -> cerrar
 *     (scrwidth = *(0x1ec190) via GOT 0x791f8, ldr r2,[r3] @0x30962,
 *     subs r2,#0x29 @0x3096a).
 * hit1: pts = *(int*)(lider+0xc0) via **0x79318 @0x30942..48; ble ->
 *   epilogo; si no setPopupType(0x1d) (bl 0x29e14 @0x30950) y
 *   play(0x1b, 0) (r1 = r6 = 0 @0x30956).
 * hit2: changeInGameMenu(0x1c, 0) (movs r0,#0x1c @0x30976, r1 = r5 = 0,
 *   bl 0x2cbb0 @0x3097a) y play(0x1b, 0) (r1 = r5 = 0 @0x30980). */
void ingamemenu_charinfo_touch(InGameMenu *m)
{
    const uint8_t *t;
    const void *leader;
    int x, y;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r4] @0x3092a */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r4,#4] @0x3092c */
    if (t[0x10] != 0)
        return;                             /* bne 0x30986 @0x30926 */

    if (touch_in_box(x, y, 0, 0xb4, 0x8c, 0x8c) != 0) {   /* @0x30936 */
        if (m->unit_index_11181c == NULL)
            return;                         /* AVISO: slot siempre valido */
        leader = *(void *const *)m->unit_index_11181c;    /* @0x30944 */
        if (leader == NULL)
            return;                         /* AVISO: lider siempre valido */
        if (*(const int *)((const uint8_t *)leader + 0xc0) <= 0)
            return;                         /* ble 0x30986 @0x3094c */
        call_set_popup_type(m, 0x1d);       /* movs r0,#0x1d @0x3094e */
        do_play(m, 0x1b, 0);                /* r1 = r6 = 0 @0x30956/82 */
        return;
    }
    if (touch_in_box(x, y, m->scrwidth - 0x29, 0, 0x28, 0x28) != 0) {
        ingamemenu_change(m, 0x1c, 0);      /* r1 = r5 = 0 @0x3097a */
        do_play(m, 0x1b, 0);                /* r1 = r5 = 0 @0x30980/82 */
    }
    /* default: epilogo @0x30986 (pop), sin efecto. */
}

/* ---- unidad 4: inGameMenuHelpKey @0x36194 + inGameMenuHelpTouch
 *      @0x36218 (ELF; Ghidra 0x46194/0x46218) -------------------------- */

/* inGameMenuHelpKey @0x36194 (ELF; push {r3, lr}).
 * Gate: **(0x1066f8) bKey ldrb+cmp @0x3619c..a2; 0 -> epilogo @0x36206.
 * kc = **(0x1066f4) int @0x361a6..a8. Arbol adds/beq/bgt @0x361aa..c8:
 *   kc == -3        -> pagina abajo @0x361cc
 *   kc == 0x34      -> pagina abajo @0x361cc (cmp #0x34 beq @0x361be..c0)
 *   kc == 0x36      -> pagina arriba @0x361de
 *   kc == -4        -> pagina arriba @0x361de (adds #4; bne @0x361b8..ba)
 *   kc == 0x30      -> cerrar ayuda @0x361f6
 *   kc == -0x10     -> cerrar ayuda @0x361f6 (adds #0x10 beq @0x361b4..b6)
 *   resto           -> epilogo @0x36206, sin efecto.
 * Pagina abajo @0x361cc..f2 (cursor = byte 0x10ea3d via GOT 0x796fc):
 *   cur == 0 -> 0x24; si no cur-1 (u8 @0x361ee..f0). El maximo 0x24 es
 *   FIJO en la via de tecla (sin mirar el byte 0x106978).
 * Pagina arriba @0x361de..f2: cur == 0x24 -> 0; si no cur+1 (u8).
 * Cerrar @0x361f6..02: changeInGameMenu(7, 0) bl 0x2cbb0 @0x361fa +
 *   play(0x1c, 0) bl 0x58a20 @0x36202. */
void ingamemenu_help_key(InGameMenu *m)
{
    int kc;

    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* beq 0x36206 @0x361a2 */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr @0x361a8 */

    if (kc == -3 || kc == 0x34) {           /* @0x361ac/0x361be..c0 */
        /* @0x361d6: beq (==0) -> 0x24; si no cur-1 @0x361da. */
        m->g_10ea3d = (m->g_10ea3d == 0) ? 0x24
                                         : (uint8_t)(m->g_10ea3d - 1);
        return;                             /* b 0x36206 @0x361f4 */
    }
    if (kc == 0x36 || kc == -4) {           /* @0x361c2/0x361b8..ba */
        /* @0x361e8: beq (==0x24) -> 0; si no cur+1 @0x361ec. */
        m->g_10ea3d = (m->g_10ea3d == 0x24) ? 0
                                            : (uint8_t)(m->g_10ea3d + 1);
        return;
    }
    if (kc == 0x30 || kc == -0x10) {        /* @0x361c6..ca/0x361b4..b6 */
        ingamemenu_change(m, 7, 0);         /* r1 = 0 @0x361f8..fa */
        do_play(m, 0x1c, 0);                /* r1 = 0 @0x36200..02 */
        return;
    }
    /* default: epilogo @0x36206 (pop), sin efecto. */
}

/* inGameMenuHelpTouch @0x36218 (ELF; push {r4,r5,r6,r7,lr}; sub sp,#0x14).
 * t = getTouchEvent bl 0x22e24 @0x3621c (struct touch *(0x1066d0));
 * readyTouchPress bl 0x22d60 @0x36234 -> (t[0x10] != 0); != 0 -> epilogo
 * @0x362e6 (bne @0x3623a). Layout: CX = *(int*)0x1ec188 (GOT 0x79210,
 * [sp+8] @0x3622c), CY = *(int*)0x1ec184 (GOT 0x79214, r4 @0x36232),
 * SCRWIDTH = *(int*)0x1ec190 (GOT 0x791f8 @0x362b8..be).
 * Tres cajas isTouchInBox @0x22fac (w/h por pila):
 *   caja 1 @0x36250: (CX-0x41, CY+0x56, 0x2d, 0x2d) -> pagina abajo:
 *     max = (byte 0x106978 ldrb @0x3625c == 1) ? 0x24 : 0x23 @0x36264..6c;
 *     cur != 0 -> cur-1 @0x36272..6, si no max (strb @0x36278).
 *   caja 2 @0x3628a: (CX+0x14, CY+0x56, 0x2d, 0x2d) -> pagina arriba:
 *     cur == (byte 0x106978 == 1 ? 0x24 : 0x23) @0x362a0..ac -> 0
 *     (r7 = 0 por el subs de la caja 1 @0x36254); si no cur+1 @0x362ae..2.
 *   caja 3 @0x362ca: (SCRWIDTH-0x1f, 0, 0x1f, 0x1f) -> cerrar:
 *     changeInGameMenu(7, 0) bl 0x2cbb0 @0x362d6 + play(0x1c, 0)
 *     bl 0x58a20 @0x362e2 (r1 = r4 = 0).
 * default: epilogo @0x362e6 (pop), sin efecto. */
void ingamemenu_help_touch(InGameMenu *m)
{
    const uint8_t *t;
    int x, y, cx, cy, cur, mode;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x36242/7e */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r5,#4] @0x36244/80 */
    if (t[0x10] != 0)
        return;                             /* bne 0x362e6 @0x3623a */
    if (m->mode_106978 == NULL)
        return;                             /* AVISO: slot siempre valido */
    cx = m->screen_a;                       /* [sp+8] @0x3622c */
    cy = m->screen_b;                       /* r4 @0x36232 */
    mode = *m->mode_106978;                 /* ldrb @0x3625c/0x3629a */

    cur = m->g_10ea3d;
    if (touch_in_box(x, y, cx - 0x41, cy + 0x56, 0x2d, 0x2d) != 0) {
        /* @0x36264..78: r2 = (mode==1) ? 0x24 : 0x23; cur != 0 -> cur-1. */
        int n = (mode == 1) ? 0x24 : 0x23;

        if (cur != 0)
            n = (int)(uint8_t)(cur - 1);    /* subs/lsls/lsrs @0x36272..6 */
        m->g_10ea3d = (uint8_t)n;           /* strb @0x36278 */
        return;                             /* b 0x362e6 @0x3627a */
    }
    if (touch_in_box(x, y, cx + 0x14, cy + 0x56, 0x2d, 0x2d) != 0) {
        /* @0x362a0..b4: cur == max -> 0 (r7=0); si no cur+1 (u8). */
        if (!((mode == 1) ? cur != 0x24 : cur != 0x23))
            m->g_10ea3d = 0;                /* strb r7 (=0) @0x362b4 */
        else
            m->g_10ea3d = (uint8_t)(cur + 1); /* adds @0x362ae..b2 */
        return;
    }
    if (touch_in_box(x, y, m->scrwidth - 0x1f, 0, 0x1f, 0x1f) != 0) {
        ingamemenu_change(m, 7, 0);         /* r1 = r4 = 0 @0x362d4..d6 */
        do_play(m, 0x1c, 0);                /* r1 = r4 = 0 @0x362e0..e2 */
    }
    /* default: epilogo @0x362e6 (pop), sin efecto. */
}
