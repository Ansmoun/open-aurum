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

/* setDrawItemInfoStartY2 @0x3cba0: *(int*)0x10eaf0 = v. */
static void set_draw_item_info_start_y2(InGameMenu *m, int v)
{
    m->scroll_start_y2 = v;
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
static void set_box_ui_info(InGameMenu *m, int x, int y, int w, int h)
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
static void set_button_ui_base_info(InGameMenu *m, int x, int y, int w,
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
static void set_button_ui_info_by_box_info(InGameMenu *m, int x, int w,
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
        set_box_ui_info(m, m->screen_a - 0x8c, m->screen_b - 0x7c,
                        0x118, 0x10e);
        /* getBoxUIInfo @0x38cf4 + setButtonUIInfoByBoxInfo(box,0x7e,
         * 0x16,4,0x14) @0x2cd74..e6 (b 0x2cde6). */
        set_button_ui_info_by_box_info(m, 0x7e, 0x16, 4, 0x14);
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
        set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        set_button_ui_info_by_box_info(m, 0x7e, 0x16, 2, 0x11);
        return;

    case 0xc:                               /* 0x2cdee */
        if (init != 0) {
            set_send_gift_inven_index(m, -1);
            set_select_index(m, 0);
            init_send_gift_phone_number(m);
        }
        set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        set_button_ui_info_by_box_info(m, 0xa7, 0x34, 2, 0x0a);
        return;

    case 0xd:                               /* 0x2ce2a */
        if (init != 0)
            set_select_index(m, 0);
        set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        set_button_ui_info_by_box_info(m, 0xc3, 0x16, 2, 5);
        return;

    case 0xe:                               /* 0x2ce5a (tambien 0x10) */
    case 0x10:
        if (init != 0)
            set_select_index(m, 0);
        set_box_ui_info(m, m->screen_a - 0x78, m->screen_b - 0x78,
                        0xf0, 0xf0);
        set_button_ui_base_info(m, m->screen_a - 0x72, m->screen_b - 0x3e,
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
        set_box_ui_info(m, 0, 0, m->scrwidth, m->scrheight);
        set_button_ui_base_info(m, 0x10, 0x3a,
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

/* ---- unidad 4: inGameMenuEquipItemKey @0x4571c (Ghidra; ELF 0x3571c) --- */

/* buttonInfoWindowKey @0x450f4 (Ghidra), bl @0x45736 (sin args). */
static void do_biw_key(InGameMenu *m)
{
    m->biw_key_count++;
    if (m->button_info_window_key)
        m->button_info_window_key();
}

/* getItemList @0x743b4 (Ghidra), bl @0x458b0 (sin args; AUN NO PORTEADO). */
static void do_get_item_list(InGameMenu *m)
{
    m->get_item_list_count++;
    if (m->get_item_list)
        m->get_item_list();
}

/* setDrawItemInfoStartY @0x39e04 (Ghidra; ELF 0x29e04), bl @0x458c8:
 * *(int*)0x10eaf8 = r0 (pool @0x29e10 = 0x4f88a + 0x29e0a = GOT 0x79694;
 * ldr r3,[r3]; str r0,[r3] @0x29e08..0a). Espejo local + hook. */
static void do_set_draw_item_info_start_y(InGameMenu *m, int y)
{
    m->draw_item_info_start_y = y;
    if (m->set_draw_item_info_start_y)
        m->set_draw_item_info_start_y(y);
}

/* cursor arriba (LAB_000457fe, kc -3/0x34): mascaras 0xE0/0x18/0x07
 * @0x45810..4c. Quirk sbcs @0x45832..3a: la rama 0x18 produce el swap
 * 3<->4 en AMBOS sentidos (verificado a nivel carry con capstone). */
static void equip_cursor_up(InGameMenu *m)
{
    uint8_t sel = m->g_10ea3e;              /* ldrb @0x45802 */

    if (sel > 7)                            /* cmp #7 bhi @0x45806..0a */
        return;
    if ((1u << sel) & 0xE0u) {              /* tst 0xE0 @0x45814..18 */
        /* movs r2,#7; cmp r1,#5 beq @0x45840..44; si no r2 = sel-1. */
        m->g_10ea3e = (sel == 5) ? 7 : (uint8_t)(sel - 1);
    } else if ((1u << sel) & 0x18u) {       /* tst 0x18 @0x4581a..1e */
        m->g_10ea3e = (sel == 3) ? 4 : 3;   /* sbcs @0x45832..3a */
    } else {                                /* bits 0..2 @0x45820..30 */
        /* movs r2,#2; cmp r3,#0 beq; si no r2 = sel-1 (u8). */
        m->g_10ea3e = (sel == 0) ? 2 : (uint8_t)(sel - 1);
    }
}

/* cursor abajo (LAB_00045850, kc -4/0x36): mismas mascaras @0x4585c..92.
 * Quirk sbcs @0x4587a..80: la rama 0x18 tambien produce el swap 3<->4. */
static void equip_cursor_down(InGameMenu *m)
{
    uint8_t sel = m->g_10ea3e;              /* ldrb @0x45854 */

    if (sel > 7)                            /* cmp #7 bhi @0x45858..5a */
        return;
    if ((1u << sel) & 0xE0u) {              /* tst 0xE0 @0x45864..68 */
        /* movs r3,#5; cmp r1,#7 beq @0x45886..8a; si no r3 = sel+1. */
        m->g_10ea3e = (sel == 7) ? 5 : (uint8_t)(sel + 1);
    } else if ((1u << sel) & 0x18u) {       /* ands 0x18 @0x4586a..6e */
        m->g_10ea3e = (sel == 3) ? 4 : 3;   /* sbcs @0x4587a..80 */
    } else {                                /* bits 0..2 @0x45870..78 */
        /* cmp r1,#2 bne; beq -> strb r3 (= bit & 0x18 = 0) @0x45874..92. */
        m->g_10ea3e = (sel == 2) ? 0 : (uint8_t)(sel + 1);
    }
}

/* inGameMenuEquipItemKey @0x3571c (ELF; push {r3,r4,r5,r6,r7,lr}).
 * Ancla GOT: r4 = word(ELF 0x35904) + 0x35726 = 0x79eb4; slots:
 *   0xfffff850 -> 0x79704 -> 0x10eddc (int, status del menu)
 *   0xfffff3a0 -> 0x79254 -> 0x1066f8 (u8, bKey)
 *   0xfffff3a4 -> 0x79258 -> 0x1066f4 (int, keyCode)
 *   0xfffff83c -> 0x796f0 -> 0x10ea3e (u8, slot equip seleccionado)
 *   0xfffff70c -> 0x795c0 -> 0x11e872 (struct heroe/base inventario)
 *   0xfffff770 -> 0x79624 -> 0x10ea58 (int, ptr trabajo = base+sel*0x6a)
 *   0xfffff874 -> 0x79728 -> 0x10e98b (u8, popup toggle)
 * Dispatch (arbol adds/beq/blt @0x3575a..0x357a4):
 *   -1/0x32 -> jt1 @0x357a6     -2/0x38  -> jt2 @0x357d2
 *   -3/0x34 -> cursor up @0x357fe    -4/0x36 -> cursor down @0x35850
 *   -5/0x35 -> select @0x35896       -0x10/0x30 -> change(0x1c) @0x358de
 *   0x23    -> toggle 0x10e98b @0x358f0
 *   resto   -> epilogo @0x35902 (pop), sin efecto.
 * Jumptables case_uqi (bl 0x7e990, lr = tabla; targets = lr + e*2):
 *   jt1 @ELF 0x357ba: bytes 04 04 04 06 08 08 0a 06 ->
 *     sel 0,1,2 -> 0x357c2 (adds r2,#5); sel 3,7 -> 0x357c6 (subs r2,#3);
 *     sel 4,5 -> 0x357ca (subs r2,#2); sel 6 -> 0x357ce (movs r2,#1).
 *   jt2 @ELF 0x357e6: bytes 06 0a 08 08 06 04 04 04 ->
 *     sel 0,4 -> 0x357f2 (adds r2,#3); sel 1 -> 0x357fa (movs r2,#6);
 *     sel 2,3 -> 0x357f6 (adds r2,#2); sel 5,6,7 -> 0x357ee (subs r2,#5).
 *   Escritura comun (u8) @0x35900: strb r2,[r3] (0x10ea3e). */
void ingamemenu_equip_item_key(InGameMenu *m)
{
    int status;
    int kc;

    status = m->g_10eddc;                   /* ldr r3,[r2] @0x45726 */
    if (status == 1) {                      /* beq 0x45736 */
        do_biw_key(m);                      /* bl 0x450f4 @0x45736 */
        return;                             /* b 0x45902 */
    }
    if (status != 2 && status != 0)         /* cmp #2/#0 @0x4572c..32 */
        return;                             /* b 0x45902 @0x45734 */
    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* ldrb+cmp @0x45740..46 */
    m->g_10eddc = 0;                        /* str r1(0),[r2] @0x4574c */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr r3,[r3] @0x45750 */

    if (kc == 0x23) {                       /* beq 0x45756 -> 0x458f0 */
        if (m->g_10e98b == 2)               /* cmp #2 @0x458f6 */
            m->g_10e98b = 0;                /* strb r1(0) @0x458fa */
        else
            m->g_10e98b = (uint8_t)(m->g_10e98b + 1); /* adds @0x458fe */
        return;                             /* b 0x45902 @0x458fc */
    }
    if (kc == -4 || kc == 0x36) {           /* adds r0,r3,#4 beq / cmp 0x36 */
        equip_cursor_down(m);               /* LAB_00045850 */
        return;
    }
    if (kc == -3 || kc == 0x34) {           /* adds r2,r3,#2 blt / cmp 0x34 */
        equip_cursor_up(m);                 /* LAB_000457fe */
        return;
    }
    if (kc == -2 || kc == 0x38) {           /* adds r1,r3,#2 beq / cmp 0x38 */
        uint8_t sel = m->g_10ea3e;          /* ldrb @0x457d6 */

        if (sel > 7)                        /* cmp #7 bls @0x457dc..e0 */
            return;
        /* jt2 @ELF 0x357e6 (bytes 06 0a 08 08 06 04 04 04). */
        if (sel == 1)
            m->g_10ea3e = 6;                /* movs r2,#6 @0x457fa */
        else if (sel == 0 || sel == 4)
            m->g_10ea3e = (uint8_t)(sel + 3); /* adds r2,#3 @0x457f2 */
        else if (sel <= 3)
            m->g_10ea3e = (uint8_t)(sel + 2); /* adds r2,#2 @0x457f6 */
        else
            m->g_10ea3e = (uint8_t)(sel - 5); /* subs r2,#5 @0x457ee */
        return;                             /* strb @0x45900 */
    }
    if (kc == -1 || kc == 0x32) {           /* adds r3,#1 beq / cmp 0x32 */
        uint8_t sel = m->g_10ea3e;          /* ldrb @0x457aa */

        if (sel > 7)                        /* cmp #7 bls @0x457b0..b2 */
            return;
        /* jt1 @ELF 0x357ba (bytes 04 04 04 06 08 08 0a 06). */
        if (sel <= 2)
            m->g_10ea3e = (uint8_t)(sel + 5); /* adds r2,#5 @0x457c2 */
        else if (sel == 3 || sel == 7)
            m->g_10ea3e = (uint8_t)(sel - 3); /* subs r2,#3 @0x457c6 */
        else if (sel <= 5)
            m->g_10ea3e = (uint8_t)(sel - 2); /* subs r2,#2 @0x457ca */
        else
            m->g_10ea3e = 1;                /* movs r2,#1 @0x457ce */
        return;                             /* strb @0x45900 */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r3,#5 beq / cmp 0x35 */
        uint8_t sel = m->g_10ea3e;          /* ldrb @0x4589e */
        const uint8_t *base;
        int off;
        int id;

        if (m->hero == NULL)
            return;                         /* AVISO: base siempre valida */
        base = m->hero;                     /* 0x11e872 via GOT 0x795c0 */
        off = (int)(int8_t)sel * 0x6a;      /* muls r3,r0,#0x6a @0x458a6..a8 */
        id = (int16_t)((uint16_t)base[off] |   /* ldrsh [r3,r7] @0x458aa */
                       ((uint16_t)base[off + 1] << 8));
        if (id < 0) {                       /* cmp #0 bge @0x458ac..ae */
            do_get_item_list(m);            /* bl 0x743b4 @0x458b0 */
            call_set_popup_type(m, 0xb);    /* movs r0,#0xb @0x458b4 */
        } else {
            m->g_10eddc = 1;                /* movs r3,#1; str @0x458bc..be */
            m->button_info_index = 0;       /* movs r0,#0; bl 0x29b5c */
            do_set_draw_item_info_start_y(m, 0x3e); /* r0=0x3e; bl 0x29e04 */
            /* ptr = base + (s8)sel*0x6a @0x458ce..d8 (addr simbolica). */
            m->g_10ea58 = 0x11e872 + 0x6a * (int)(int8_t)sel;
        }
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b @0x458da */
        return;
    }
    if (kc == -0x10 || kc == 0x30) {        /* adds r0,r3,#0x10 / cmp 0x30 */
        ingamemenu_change(m, 0x1c, 0);      /* movs r0,#0x1c @0x458de..e2 */
        do_play(m, 0x1c, 0);                /* movs r0,#0x1c @0x458e6 */
        return;
    }
    /* default: epilogo @0x45902 (pop), sin efecto. */
}

/* ---- unidad 5: inGameMenuItemInvenKey @0x4543c (Ghidra; ELF 0x3543c) --- */

/* sortAllItemInven @0x75b78 (Ghidra; ELF 0x65b78), bl @0x45684 con r0 = 0
 * (movs r0,#0 @0x454d6 del gate inicial; el camino kc 0x31 no toca r0).
 * Portado en inventory.c (SS10); aqui via hook + registro. */
static void do_sort_all_item_inven(InGameMenu *m, int with_stash)
{
    m->sort_all_item_inven_count++;
    m->sort_all_item_inven_param = with_stash;
    if (m->sort_all_item_inven)
        m->sort_all_item_inven(with_stash);
}

/* Pre-bloque @0x45446..aa: lista activa segun (s8)0x10ea3a.
 *   tab 0: cnt = **(0xfffff444 -> GOT 0x792f8 -> 0x123b48); base = 0x123b4a
 *   tab 1: cnt = **(0xfffff5f4 -> GOT 0x794a8 -> 0x122e06); base = 0x122e08
 *   tab 2: cnt = **(0xfffff45c -> GOT 0x79310 -> 0x120644); base = 0x120646
 *   otro : r5 = 0, uvar5 = 0 (movs @0x454a8..aa).
 * Devuelve la direccion simbolica de la base (0 si tab invalido) y deja
 * *base_ptr apuntando a los records (pagina cero si tab invalido: el
 * ldrsh del original leeria [0 + cur*0x6a]; AVISO en el contract). */
static int iteminven_active_base(const InGameMenu *m, int tab,
                                 const uint8_t **cnt,
                                 const uint8_t **base_ptr)
{
    switch (tab) {
    case 0:
        *cnt = m->cnt_123b48;
        *base_ptr = m->rec_123b4a;
        return 0x123b4a;
    case 1:
        *cnt = m->cnt_122e06;
        *base_ptr = m->base_122e08;
        return 0x122e08;
    case 2:
        *cnt = m->cnt_120644;
        *base_ptr = m->base_120646;
        return 0x120646;
    default:
        *cnt = NULL;
        *base_ptr = NULL;
        return 0;
    }
}

/* Epilogo comun de los cursores @0x455e2..f2 + strb @0x45680:
 * r1 = (s8)0x10ea51 tras el movimiento; r3 = r1 & 0x8000000f;
 * si r3 >= 0 (bpl @0x455e6): 0x10ea3e = r3 (low byte = r1 & 0xf);
 * si no: r3 = (r3 - 1 | -0x10) + 1 @0x455e8..f0 (idem C: r1 % 16
 * con trunc hacia 0 para negativos). */
static void iteminven_cursor_epilogue(InGameMenu *m)
{
    int r1 = (int)(int8_t)m->g_10ea51;
    int r3 = r1 & 0x8000000f;               /* ands @0x455e4 */

    if (r3 >= 0) {                          /* bpl @0x455e6 */
        m->g_10ea3e = (uint8_t)r3;          /* strb @0x45680 */
    } else {
        r3 = ((r3 - 1) | -0x10) + 1;        /* @0x455e8..f0 */
        m->g_10ea3e = (uint8_t)r3;
    }
}

/* cursor -4 (LAB_0004553c, kc -1/0x32): gate 0x10ea3b==1 (s8, ldrb+sxtb
 * @0x4553e..44); si (s8)cur > 3 -> cur -= 4 (subs/strb @0x45556,a4). */
static void iteminven_cursor_up4(InGameMenu *m)
{
    uint8_t cur;

    if ((int)(int8_t)m->g_10ea3b != 1)
        return;                             /* b 0x456d2 @0x4554a */
    cur = m->g_10ea51;                      /* ldrb @0x45550 */
    if ((int)(int8_t)cur > 3)               /* cmp r1,#3 bgt @0x45558..5c */
        m->g_10ea51 = (uint8_t)(cur - 4);   /* subs/strb @0x45556,a4 */
    iteminven_cursor_epilogue(m);           /* 0x455a6 -> 0x455e2 */
}

/* cursor +4 (LAB_0004555e, kc -2/0x38): gate ==1; si (s8)cur < limit4
 * -> cur += 4; limit4 = ((s8)uvar5 >> 2) - 4 (lsls24/asrs26/subs#4
 * @0x45570..76). Escritura via 0x455d6, epilogo via 0x455d8. */
static void iteminven_cursor_down4(InGameMenu *m, int uvar5)
{
    uint8_t cur;
    int limit;

    if ((int)(int8_t)m->g_10ea3b != 1)      /* @0x4555e..6c */
        return;
    limit = ((int)(int8_t)(uint8_t)uvar5 >> 2) - 4;
    cur = m->g_10ea51;                      /* ldrb @0x45578 */
    if ((int)(int8_t)cur < limit)           /* cmp/blt @0x45580..82 */
        m->g_10ea51 = (uint8_t)(cur + 4);   /* adds/strb @0x4557e,d6 */
    iteminven_cursor_epilogue(m);           /* 0x455d8 -> 0x455e2 */
}

/* cursor -1 (LAB_00045586, kc -3/0x34): gate ==1; si (s8)cur > 0
 * -> cur -= 1 (lsls24+cmp#0 ble @0x4559c..a0, subs/strb @0x455a2,a4). */
static void iteminven_cursor_up1(InGameMenu *m)
{
    uint8_t cur;

    if ((int)(int8_t)m->g_10ea3b != 1)      /* @0x45586..94 */
        return;
    cur = m->g_10ea51;                      /* ldrb @0x4559a */
    if ((int)(int8_t)cur > 0)               /* lsls/cmp/ble @0x4559c..a0 */
        m->g_10ea51 = (uint8_t)(cur - 1);   /* subs/strb @0x455a2,a4 */
    iteminven_cursor_epilogue(m);           /* 0x455a6 -> 0x455e2 */
}

/* cursor +1 (LAB_000455b0, kc -4/0x36): gate ==1; si (s8)cur < limit1
 * -> cur += 1; limit1 = ((s8)uvar5 >> 2) - 1 (lsls24/asrs26/subs#1
 * @0x455c2..c8). Escritura via 0x455d6, epilogo via 0x455d8. */
static void iteminven_cursor_down1(InGameMenu *m, int uvar5)
{
    uint8_t cur;
    int limit;

    if ((int)(int8_t)m->g_10ea3b != 1)      /* @0x455b0..be */
        return;
    limit = ((int)(int8_t)(uint8_t)uvar5 >> 2) - 1;
    cur = m->g_10ea51;                      /* ldrb @0x455ca */
    if ((int)(int8_t)cur < limit)           /* cmp/bge @0x455d0..d2 */
        m->g_10ea51 = (uint8_t)(cur + 1);   /* adds/strb @0x455d4,d6 */
    iteminven_cursor_epilogue(m);           /* 0x455d8 -> 0x455e2 */
}

/* select (LAB_000455f4, kc -5/0x35): gate (s8)0x10ea3b==1 (ldrsb
 * @0x455fa); cur = (u8)0x10ea51; escribe cur en 0x10ea4e (strb @0x4560c)
 * y 0x10ea50 (strb @0x45612); id = ldrsh [base + (s8)cur*0x6a]
 * (muls r7 @0x45618, ldrsh @0x4561a): id < 0 -> return SIN play;
 * id >= 0 -> eddc=1 (str r2(1) @0x45622), setButtonInfoIndex(0)
 * (bl 0x39b5c @0x45626), setDrawItemInfoStartY(0x3e) (bl 0x39e04
 * @0x4562c), *(int*)0x10ea58 = base + 0x6a*(s8)cur (adds/str
 * @0x4563a..3c). A diferencia de la unidad 4, SIN play() en ningun
 * camino y SIN getItemList en id<0. */
static void iteminven_select(InGameMenu *m, const uint8_t *base, int sym)
{
    int cur, off, id;

    if ((int)(int8_t)m->g_10ea3b != 1)      /* ldrsb+cmp @0x455fa..fe */
        return;
    if (base == NULL)
        return;                             /* AVISO: tab invalido */
    cur = m->g_10ea51;                      /* ldrb @0x4560a */
    m->g_10ea4e = (uint8_t)cur;             /* strb @0x4560c */
    m->g_10ea50 = (uint8_t)cur;             /* strb @0x45612 */
    off = (int)(int8_t)(uint8_t)cur * 0x6a; /* sxtb+muls @0x45614..18 */
    id = (int16_t)((uint16_t)base[off] |    /* ldrsh [r3,r5] @0x4561a */
                   ((uint16_t)base[off + 1] << 8));
    if (id < 0)                             /* cmp/bge @0x4561c..1e */
        return;                             /* b 0x456d2 */
    m->g_10eddc = 1;                        /* mov r3,ip; str r2(1) @0x45620..22 */
    m->button_info_index = 0;               /* movs r0,#0; bl 0x39b5c @0x45624..26 */
    do_set_draw_item_info_start_y(m, 0x3e); /* movs r0,#0x3e; bl 0x39e04 @0x4562a..2c */
    m->g_10ea58 = sym + 0x6a * (int)(int8_t)(uint8_t)m->g_10ea51;
}                                           /* ldrsb/muls/adds/str @0x45630..3c */

/* change de pantalla (LAB_00045640, kc -0x10/0x30): gate 0x10ea3b==1
 * (ldrb+cmp u8 @0x45640..48, sin sxtb); changeInGameMenu(0x1c,0)
 * (bl 0x3cbb0 @0x4564e) + play(0x1c,0) (bl 0x68a20 @0x45656). */
static void iteminven_change(InGameMenu *m)
{
    if (m->g_10ea3b != 1)                   /* ldrb+cmp/bne @0x45640..48 */
        return;
    ingamemenu_change(m, 0x1c, 0);          /* movs r0,#0x1c; r1=0 @0x4564a..4e */
    do_play(m, 0x1c, 0);                    /* movs r0,#0x1c; r1=0 @0x45652..56 */
}

/* pagina +0x10 (kc 0x23, @0x4569e..d0): count segun (s8)0x10ea3a ACTUAL
 * (slots 0xfffff5f4/0xfffff45c/0xfffff444 @0x456ac..b8; tab invalido ->
 * r3 = 0 @0x456a6); si (s8)cur < (s8)count - 0x10 -> cur += 0x10
 * (subs/ldr/cmp/bge @0x456c2..cc, adds/strb @0x456ce..d0). */
static void iteminven_page_down(InGameMenu *m)
{
    int tab = (int)(int8_t)m->g_10ea3a;     /* r1 = cVar1 del pre-bloque */
    const uint8_t *cnt = NULL;
    int count, cur;

    if (tab == 1)                           /* beq 0x456b0 @0x4569e..a0 */
        cnt = m->cnt_122e06;
    else if (tab == 2)                      /* beq 0x456b4 @0x456a2..a4 */
        cnt = m->cnt_120644;
    else if (tab == 0)                      /* movs r3,#0; cmp/bne @0x456a6..aa */
        cnt = m->cnt_123b48;                /* ldr 0xfffff444 @0x456ac */
    /* tab invalido: r3 = 0 (movs @0x456a6) -> count = 0 */
    count = (cnt != NULL) ? (int)(int8_t)*cnt : 0;
    cur = (int)(int8_t)m->g_10ea51;         /* ldrb+sxtb @0x456c4..c8 */
    if (cur >= count - 0x10)                /* subs/cmp/bge @0x456c2..cc */
        return;                             /* b 0x456d2 */
    m->g_10ea51 = (uint8_t)(cur + 0x10);    /* adds/strb @0x456ce..d0 */
}

void ingamemenu_item_inven_key(InGameMenu *m)
{
    const uint8_t *cnt;
    const uint8_t *base;
    int sym, uvar5, status, kc;

    /* pre-bloque @0x45446..aa (lista activa al ENTRAR; kc 0x33 cambia el
     * tab DESPUES y no recomputa). */
    sym = iteminven_active_base(m, (int)(int8_t)m->g_10ea3a, &cnt, &base);
    if (base != NULL)                       /* r5 = base o 0 @0x454a4..aa */
        uvar5 = (int)((int)(int8_t)*cnt) / 4 & 0xff; /* div trunc + u8 @0x4545c..6c */
    else
        uvar5 = 0;

    status = m->g_10eddc;                   /* ldr r3,[r0] @0x454b0 */
    if (status == 1) {                      /* beq 0x454c2 */
        do_biw_key(m);                      /* bl 0x450f4 @0x454c2 */
        return;                             /* b 0x456d2 */
    }
    if (status != 2 && status != 0)         /* cmp #2/#0 @0x454b8..c0 */
        return;                             /* b 0x456d2 */
    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* ldrb+cmp @0x454cc..d2 */
    m->g_10eddc = 0;                        /* movs r0,#0; str @0x454d6..d8 */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr r3,[r3] @0x454dc..de */

    if (kc == 0x2a) {                       /* cmp/beq @0x454e0..e4 -> 0x4568a */
        int cur = (int)(int8_t)m->g_10ea51; /* ldrb+sxtb @0x4568e..92 */

        if (cur > 0xf)                      /* cmp #0xf ble @0x45694..96 */
            m->g_10ea51 = (uint8_t)(cur - 0x10); /* subs/strb @0x45698..9a */
        return;                             /* b 0x456d2 @0x4569c */
    }
    if (kc == 0x33) {                       /* beq 0x45516 -> 0x4565c */
        if ((int)(int8_t)m->g_10ea3a == 1)  /* cmp r1,#1 @0x4565c (r1 = tab
                                             * de ENTRADA, sxtb @0x45448..4a) */
            m->g_10ea3a = 2;                /* movs r3,#2 @0x4566c */
        else if ((int)(int8_t)m->g_10ea3a == 2)
            m->g_10ea3a = 0;                /* strb r0(0) @0x45672 */
        else if ((int)(int8_t)m->g_10ea3a == 0)
            m->g_10ea3a = 1;                /* movs r3,#1 @0x45664..6e */
        /* otro tab: SIN escritura a 0x10ea3a (b 0x45674 con r3=1) */
        m->g_10ea51 = 0;                    /* movs r3,#0; strb @0x45678..7a */
        m->g_10ea3e = 0;                    /* strb r3,[0x10ea3e] @0x45680 */
        return;                             /* b 0x456d2 @0x45682 */
    }
    if (kc == 0x31) {                       /* cmp/beq @0x4551a..1e */
        do_sort_all_item_inven(m, 0);       /* bl 0x75b78 @0x45684 (r0 = 0) */
        return;                             /* b 0x456d2 @0x45688 */
    }
    if (kc == 0x23) {                       /* cmp/beq @0x4550a..10 */
        iteminven_page_down(m);
        return;
    }
    if (kc == -5 || kc == 0x35) {           /* adds r1,r3,#5 beq / cmp beq */
        iteminven_select(m, base, sym);     /* LAB_000455f4 */
        return;
    }
    if (kc == -3 || kc == 0x34) {           /* adds r0,r3,#3 beq / cmp beq */
        iteminven_cursor_up1(m);            /* LAB_00045586 */
        return;
    }
    if (kc == -4 || kc == 0x36) {           /* adds r0,r3,#5 bgt / cmp beq */
        iteminven_cursor_down1(m, uvar5);   /* LAB_000455b0 */
        return;
    }
    if (kc == -2 || kc == 0x38) {           /* adds r0,r3,#1 blt / cmp beq */
        iteminven_cursor_down4(m, uvar5);   /* LAB_0004555e */
        return;
    }
    if (kc == -1 || kc == 0x32) {           /* adds r0,r3,#1 beq / bgt 0x4553c */
        iteminven_cursor_up4(m);            /* LAB_0004553c */
        return;
    }
    if (kc == -0x10 || kc == 0x30) {        /* adds r3,#0x10 beq / cmp beq */
        iteminven_change(m);                /* LAB_00045640 */
        return;
    }
    /* default: epilogo @0x456d2 (pop), sin efecto. */
}

/* ---- unidad 6: inGameMenuItemInvenTouch @0x45d14 (Ghidra; ELF 0x35d14) -- */

/* buttonInfoWindowTouch2 @0x45924 (Ghidra; ELF 0x35924), bl @0x45fde con
 * r0 = *(int*)0x1ec188 + 0xa (ldr/adds @0x45fda..dc) y r1 = 0x1e (movs
 * @0x45fd6). Ya portado como hook en shop.c (bl 0x35924 de ShopEnv). */
static void do_biw_touch2(InGameMenu *m, int a, int b)
{
    m->biw_touch2_count++;
    m->biw_touch2_a = a;
    m->biw_touch2_b = b;
    if (m->button_info_window_touch2)
        m->button_info_window_touch2(a, b);
}

/* id (i16) en base + off: ldrsh [r3, r7] del original. */
static int iitouch_id_at(const uint8_t *base, int off)
{
    return (int16_t)((uint16_t)base[off] | ((uint16_t)base[off + 1] << 8));
}

/* Cola comun @0x45ed8..f8 (llegan grid/page-up/page-down con id >= 0):
 * *(int*)0x10eddc = 1 (str r2 @0x45ede), setButtonInfoIndex(0) (bl 0x39b5c
 * @0x45ee2), setDrawItemInfoStartY2(0x3e) (bl 0x3cba0 @0x45ee8) y
 * *(int*)0x10ea58 = r7 + 0x6a*(s8)*0x10ea51 (ldrsb/muls/adds/str
 * @0x45eec..f8; cur re-leido DESPUES del update de 0x10ea51). */
static void iitouch_common_tail(InGameMenu *m, int sym)
{
    m->g_10eddc = 1;                        /* str r2(1) @0x45ede */
    m->button_info_index = 0;               /* movs r0,#0; bl 0x39b5c @0x45ee0..e2 */
    set_draw_item_info_start_y2(m, 0x3e);   /* movs r0,#0x3e; bl 0x3cba0 @0x45ee6..e8 */
    m->g_10ea58 = sym + 0x6a * (int)(int8_t)m->g_10ea51;
}                                           /* ldrsb/muls/adds/str @0x45eec..f8 */

/* inGameMenuItemInvenTouch @0x45d14 (ELF 0x35d14). r5 = getTouchEvent()
 * @0x32e24 (bl 0x45d18: devuelve el ptr de la struct touch; x @+0,
 * y @+4; verificado: ldr r0,[pool]->GOT; ldr r0,[r0]; bx lr).
 * Pre-bloque @0x45d1e..4a: tab = (s8)*0x10ea3a (ptr salvado en sp[0x10]);
 * r7 = records activos: tab 1 -> slot 0xfffff768 (0x122e08), tab 2 ->
 * 0xfffff460 (0x120646), tab 0 -> 0xfffff434 (0x123b4a), otro -> r7 = 0
 * (movs @0x45d36). readyTouchPress @0x32d60 (bl 0x45d4a): devuelve
 * (touch[0x10] != 0) via subs/sbcs @0x22d68..6a; != 0 -> return.
 * Todos los rects via closePointToRect @0x32fac (= isTouchInBox
 * @0x22fac, INDEX 00032fac; w/h por pila). Detalle completo en
 * docs/contract_ingamemenu.md SS11. */
void ingamemenu_item_inven_touch(InGameMenu *m)
{
    const uint8_t *t, *base, *cnt;
    int x, y, ry, i, cur, id, sym, off, count, tab;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x45d5c */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r5,#4] @0x45d5e */

    /* pre-bloque @0x45d1e..4a (r7 = base; NO se recomputa despues). */
    sym = iteminven_active_base(m, (int)(int8_t)m->g_10ea3a, &cnt, &base);

    if (t[0x10] != 0)
        return;                             /* bl 0x32d60; bne 0x45fe2 @0x45d4e..52 */

    /* loop 1: 3 tabs @0x45d54..dd8 (r6 = 0..2, bx = 0x72 + r6*0x2d;
     * retval de cada closePointToRect salvado en sp[0x14] @0x45d6c). */
    for (i = 0; i < 3; i++) {
        if (touch_in_box(x, y, 0x72 + i * 0x2d, 0x1b, 0x28, 0x28) != 0) {
            m->g_10ea3a = (uint8_t)i;       /* strb @0x45d7e (0), 0x45d88 (1), 0x45d8e (2) */
            sym = iteminven_active_base(m, i, &cnt, &base);
            m->g_10ea51 = 0;                /* strb r0(0) @0x45d9c */
            m->g_10ea3e = 0;                /* strb r0(0) @0x45da0 */
            if (base == NULL)
                return;                     /* AVISO: tab i no puede ser invalido */
            id = iitouch_id_at(base, 0);    /* ldrsh [r5] @0x45da4 */
            if (id < 0)                     /* cmp/blt @0x45da6..aa */
                return;                     /* b 0x45fe2 SIN play */
            m->g_10eddc = 1;                /* str r2(1) @0x45db2 */
            m->button_info_index = 0;       /* movs r0,#0; bl 0x39b5c @0x45db4 */
            set_draw_item_info_start_y2(m, 0x3e); /* movs/bl 0x3cba0 @0x45db8..ba */
            m->g_10ea58 = sym + 0x6a * (int)(int8_t)m->g_10ea51;
            return;                         /* ldrsb/muls/adds/str @0x45dbe..cc */
        }
    }

    /* boton ordenar @0x45ddc..fa: r0 = sp[0x14] = retval 0 del ULTIMO
     * closePointToRect del loop 1 (llegar aqui implica 3 llamadas sin
     * hit; AVISO en el contract: r0 heredado de pila, no movs). */
    if (touch_in_box(x, y, 0xa, 0x1b, 0x28, 0x28) != 0) {
        do_sort_all_item_inven(m, 0);       /* ldr r0,[sp,#0x14]; bl 0x75b78 @0x45df4..f6 */
        return;                             /* b 0x45fe2 @0x45dfa */
    }

    /* rejilla 4x4 @0x45dfe..e82 (r6 = 0..0xf; el retval del sort-button
     * check (0) inicia el contador @0x45dfc). */
    for (i = 0; i < 0x10; i++) {
        if (touch_in_box(x, y, (i & 3) * 0x32 + 0x21,
                         (i >> 2) * 0x28 + 0x65, 0x23, 0x23) != 0) {
            m->g_10ea3e = (uint8_t)i;       /* strb @0x45e30 */
            cur = (int)(int8_t)m->g_10ea51; /* ldrsb @0x45e38 */
            /* division por 16 trunc hacia 0 @0x45e3a..40 (asrs/lsrs/adds/
             * asrs) y lsls #4 @0x45e42; C: page = cur/16 (trunc). */
            cur = (uint8_t)((uint8_t)i + (cur / 16) * 16); /* adds @0x45e44 */
            m->g_10ea51 = (uint8_t)cur;     /* strb @0x45e4c */
            m->g_10ea4e = (uint8_t)cur;     /* strb @0x45e50 */
            m->g_10ea50 = (uint8_t)cur;     /* strb @0x45e56 */
            if (m->g_10ea3b != 1)           /* ldrb+cmp #1 @0x45e5c..64 */
                return;                     /* b 0x45fe2 @0x45e66 */
            if (base == NULL)
                return;                     /* AVISO: tab invalido -> r7 = 0 */
            off = (int)(int8_t)(uint8_t)cur * 0x6a; /* sxtb/muls @0x45e68..6e */
            id = iitouch_id_at(base, off);  /* ldrsh [r3,r7] @0x45e70 */
            if (id < 0)                     /* cmp/blt @0x45e72..76 */
                return;                     /* b 0x45fe2 */
            iitouch_common_tail(m, sym);    /* @0x45e78 -> 0x45ede */
            return;                         /* b 0x45fe2 @0x45efa */
        }
    }

    /* pagina -0x10 @0x45e84..fa: ry = isPad() ? *(int*)0x1ec184 + 0x78 :
     * 0x11a (bl 0x7c090 @0x45e84; movs r3,#0x8d; lsls #1 @0x45e96..98);
     * rect (0xb, ry-0x14, 0x28, 0x28) (subs #0x14 @0x45ea0). */
    ry = (m->is_pad != 0) ? m->screen_b + 0x78 : 0x11a;
    if (touch_in_box(x, y, 0xb, ry - 0x14, 0x28, 0x28) != 0) {
        cur = (int)(int8_t)m->g_10ea51;     /* ldrb+sxtb @0x45eb4..b8 */
        if (cur <= 0xf)                     /* cmp #0xf; bgt @0x45eba..be */
            return;                         /* b 0x45fe2 @0x45ebe */
        cur = (uint8_t)(cur - 0x10);        /* subs/strb @0x45ec0..c6 */
        m->g_10ea51 = (uint8_t)cur;
        if (base == NULL)
            return;                         /* AVISO: tab invalido -> r7 = 0 */
        off = (int)(int8_t)(uint8_t)cur * 0x6a; /* sxtb/muls @0x45ec8..cc */
        id = iitouch_id_at(base, off);      /* ldrsh [r3,r7] @0x45ed0 */
        if (id >= 0)                        /* cmp/bge @0x45ed2..d4 */
            iitouch_common_tail(m, sym);    /* @0x45ed8 -> 0x45ede */
        return;
    }

    /* pagina +0x10 @0x45efc..f72: mismo ry; rect (0xd1, ry-0x14, 0x28,
     * 0x28). Sin hit -> boton salir (subs r6,r0,#0; beq 0x45f74
     * @0x45f24..26; r6 = 0 en todo el camino de salida). */
    ry = (m->is_pad != 0) ? m->screen_b + 0x78 : 0x11a;
    if (touch_in_box(x, y, 0xd1, ry - 0x14, 0x28, 0x28) != 0) {
        /* count segun tab (sp[0x10] = ptr 0x10ea3a; slots 0xfffff5f4/
         * 0xfffff45c/0xfffff444 @0x45f2c..4a; tab invalido -> r2 = 0
         * via movs @0x45f38). */
        tab = (int)(int8_t)m->g_10ea3a;
        if (tab == 1)                       /* cmp r2,#1 beq @0x45f30..32 */
            cnt = m->cnt_122e06;
        else if (tab == 2)                  /* cmp r3,#2 beq @0x45f34..36 */
            cnt = m->cnt_120644;
        else if (tab == 0)                  /* cmp r3,#0 bne @0x45f3a..3c */
            cnt = m->cnt_123b48;
        else
            cnt = NULL;
        count = (cnt != NULL) ? (int)(int8_t)*cnt : 0;
        cur = (int)(int8_t)m->g_10ea51;     /* ldrb+sxtb @0x45f56..5a */
        if (cur >= count - 0x10)            /* subs/cmp/bge @0x45f54..5e */
            return;                         /* b 0x45fe2 @0x45f5e */
        cur = (uint8_t)(cur + 0x10);        /* adds/strb @0x45f60..66 */
        m->g_10ea51 = (uint8_t)cur;
        if (base == NULL)
            return;                         /* AVISO: tab invalido -> r7 = 0 */
        off = (int)(int8_t)(uint8_t)cur * 0x6a; /* sxtb/muls @0x45f68..6c */
        id = iitouch_id_at(base, off);      /* ldrsh [r3,r7] @0x45f70 */
        if (id >= 0)                        /* b 0x45ed2; cmp/bge */
            iitouch_common_tail(m, sym);    /* @0x45ed8 -> 0x45ede */
        return;
    }

    /* boton salir @0x45f74..b4: rect (scrwidth-0x24, screen_b -
     * (scrheight>>1)+4, 0x1f, 0x1f) (slots 0xfffff344/0xfffff360/
     * 0xfffff34c -> 0x1ec190/0x1ec184/0x1ec18c @0x45f74..92; w/h = 0x1f
     * en pila @0x45f90..94). */
    if (touch_in_box(x, y, m->scrwidth - 0x24,
                     m->screen_b - (m->scrheight >> 1) + 4,
                     0x1f, 0x1f) != 0) {
        m->pending_play_status = 4;         /* movs r0,#4; bl 0x32850 @0x45f9e..a0 */
        ingamemenu_change(m, 0x1c, 0);      /* r1 = r6 = 0 @0x45fa4..a8 */
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b @0x45fac..b0 */
        return;                             /* b 0x45fe2 @0x45fb4 */
    }

    /* cola sin hit @0x45fb6..e0: gate *(int*)0x10eddc == 1 (ldr/cmp/bne
     * @0x45fbc..e); id = ldrsh [r7 + 0x6a*(s8)*0x10ea51] @0x45fc8..d0;
     * id < 0 -> return; si no buttonInfoWindowTouch2 @bl 0x45fde con
     * r0 = *(int*)0x1ec188 + 0xa (screen_a) y r1 = 0x1e. */
    if (m->g_10eddc != 1)
        return;
    if (base == NULL)
        return;                             /* AVISO: tab invalido -> r7 = 0 */
    cur = (int)(int8_t)m->g_10ea51;         /* ldrb+sxtb @0x45fc6..ca */
    off = cur * 0x6a;                       /* muls @0x45fcc */
    id = iitouch_id_at(base, off);          /* ldrsh [r3,r7] @0x45fce */
    if (id < 0)                             /* cmp/blt @0x45fd0..2 */
        return;
    do_biw_touch2(m, m->screen_a + 0xa, 0x1e); /* @0x45fd4..e0 */
}

/* ---- unidad 7: inGameMenuStashKey @0x4c3a4 (Ghidra; ELF 0x2c3a4) ---- */

/* setGameStatusGamePlaying @0x5a8c4 (Ghidra; ELF 0x4a8c4), bl @0x4c6d2
 * con r0 = 1 (movs @0x4c6c0) en el camino de salida 0x30/-0x10.
 * Portado en zone.c (zone_set_game_status); aqui via hook + registro. */
static void do_set_game_status_game_playing(InGameMenu *m, int v)
{
    m->pending_game_playing_status = v;
    if (m->set_game_status_game_playing)
        m->set_game_status_game_playing(v);
}

/* Epilogo comun de los cursores @0x4c566..7e (A) y @0x4c5e2..fe (B):
 * r1 = (s8)cur (recargado DESPUES del store condicional); r3 = r1 &
 * 0x8000000f (ands @0x4c56c/0x4c5ee); si r3 >= 0 (bpl @0x4c572/0x4c5f0):
 * dest = r3 (low byte = r1 & 0xf); si no: r3 = ((r3 - 1) | -0x10) + 1
 * (subs/rsbs/orrs/adds @0x4c574..7c/0x4c5f2..fa; idem C: (s8)cur % 16
 * con trunc hacia 0 para negativos). dest A = 0x10ea3e, dest B = 0x10ea3d. */
static uint8_t stash_cursor_row(uint8_t cur)
{
    int r3 = (int)(int8_t)cur & 0x8000000f; /* ands @0x4c56c/0x4c5ee */

    if (r3 < 0)                             /* bpl @0x4c572/0x4c5f0 */
        r3 = ((r3 - 1) | -0x10) + 1;        /* @0x4c574..7c/0x4c5f2..fa */
    return (uint8_t)r3;
}

/* cursor -1 (LAB_0004c52a, kc -3/0x34): gate 0x10ea3b (u8, ldrb @0x4c52e;
 * 1 -> A, 2 -> B, otro -> return b 0x4c7de @0x4c53c). A: si (s8)0x10ea51
 * > 0 -> cur -= 1 (lsls24+cmp#0 ble @0x4c546..4a, subs/strb @0x4c54c..4e);
 * epilogo sobre 0x10ea3e (dest via slot 0xfffff83c @0x4c550). B: idem
 * con 0x10ea4d (curptr via slot 0xfffff8c4 @0x4c554) y 0x10ea3d
 * (dest via slot 0xfffff848 @0x4c564). */
static void stash_cursor_up1(InGameMenu *m)
{
    uint8_t cur;

    if (m->g_10ea3b == 1) {                 /* ldrb+cmp/beq @0x4c52e..36 */
        cur = m->g_10ea51;                  /* ldrb @0x4c544 */
        if ((int)(int8_t)cur > 0)           /* lsls24/asrs24/cmp/ble @0x4c546..4a */
            m->g_10ea51 = (uint8_t)(cur - 1); /* subs/strb @0x4c54c..4e */
        m->g_10ea3e = stash_cursor_row(m->g_10ea51); /* 0x4c550..7e */
    } else if (m->g_10ea3b == 2) {          /* cmp/beq @0x4c538..3e */
        cur = m->g_10ea4d;                  /* ldrb @0x4c558 */
        if ((int)(int8_t)cur > 0)           /* lsls/cmp/ble @0x4c55a..5e */
            m->g_10ea4d = (uint8_t)(cur - 1); /* subs/strb @0x4c560..62 */
        m->g_10ea3d = stash_cursor_row(m->g_10ea4d); /* 0x4c564..7e */
    }
}

/* cursor -4 (LAB_0004c4a4, kc -1/0x32): gate 0x10ea3b (1 -> A, 2 -> B);
 * si (s8)cur > 3 -> cur -= 4 (subs r1,#4 + cmp r0,#3 bgt @0x4c4c0..c8 /
 * @0x4c4d2..da; SIN store en la rama ble @0x4c4ca/0x4c4dc); epilogo
 * 0x10ea3e (A) / 0x10ea3d (B) sobre el cur vigente. */
static void stash_cursor_up4(InGameMenu *m)
{
    uint8_t cur;

    if (m->g_10ea3b == 1) {                 /* @0x4c4a8..b0 */
        cur = m->g_10ea51;                  /* ldrb @0x4c4be */
        if ((int)(int8_t)cur > 3)           /* cmp r0,#3 bgt @0x4c4c6..8 */
            m->g_10ea51 = (uint8_t)(cur - 4); /* subs/strb @0x4c4c4..4e */
        m->g_10ea3e = stash_cursor_row(m->g_10ea51); /* 0x4c550..7e */
    } else if (m->g_10ea3b == 2) {          /* @0x4c4b2..b8 */
        cur = m->g_10ea4d;                  /* ldrb @0x4c4d0 */
        if ((int)(int8_t)cur > 3)           /* cmp/bgt @0x4c4d6..da */
            m->g_10ea4d = (uint8_t)(cur - 4); /* subs/strb @0x4c4d6..62 */
        m->g_10ea3d = stash_cursor_row(m->g_10ea4d); /* 0x4c564..7e */
    }
}

/* cursor +1 (LAB_0004c582, kc -4/0x36): gate 0x10ea3b (1 -> A, 2 -> B).
 * A: limite = (s8)uvar2 * 4 - 1 (lsls24/asrs22 = *4 @0x4c59a..9c, subs#1
 * @0x4c5a0; uvar2 = pre-bloque; NOTA: <<2, distinto del >>2 de la unidad
 * 5); si (s8)cur < limite -> cur += 1 (cmp/bge @0x4c5a8..aa, adds/strb
 * @0x4c5ac..ae); epilogo 0x10ea3e @0x4c5b0..b8. B: count = (s8)*0x11ebc2
 * (stashInvenMaxSize, ldrb @0x4c5c2 + sxtb @0x4c5c6..8); limite =
 * (count/4 trunc)*4 - 1 (asrs/lsrs/adds/asrs + lsls#2 + subs#1
 * @0x4c5ca..d6); si (s8)cur < limite -> cur += 1 (@0x4c5da..e0);
 * epilogo 0x10ea3d @0x4c5e2..ea. */
static void stash_cursor_down1(InGameMenu *m, int uvar2)
{
    uint8_t cur;
    int limit;

    if (m->g_10ea3b == 1) {                 /* @0x4c586..8e */
        limit = (int)(int8_t)(uint8_t)uvar2 * 4 - 1; /* @0x4c59a..a0 */
        cur = m->g_10ea51;                  /* ldrb @0x4c5a2 */
        if ((int)(int8_t)cur < limit)       /* cmp r2,r1 bge @0x4c5a8..aa */
            m->g_10ea51 = (uint8_t)(cur + 1); /* adds/strb @0x4c5ac..ae */
        m->g_10ea3e = stash_cursor_row(m->g_10ea51); /* 0x4c5b0..b8/5ec..fc */
    } else if (m->g_10ea3b == 2) {          /* @0x4c58e..96 */
        if (m->cnt_11ebc2 == NULL)
            return;                         /* AVISO: slot siempre valido */
        limit = ((int)(int8_t)*m->cnt_11ebc2 / 4) * 4 - 1; /* @0x4c5ca..d6 */
        cur = m->g_10ea4d;                  /* ldrb @0x4c5c4 */
        if ((int)(int8_t)cur < limit)       /* cmp/bge @0x4c5da..dc */
            m->g_10ea4d = (uint8_t)(cur + 1); /* adds/strb @0x4c5de..e0 */
        m->g_10ea3d = stash_cursor_row(m->g_10ea4d); /* 0x4c5e2..fe */
    }
}

/* cursor +4 (LAB_0004c4de, kc -2/0x38): gate 0x10ea3b (1 -> A, 2 -> B).
 * A: limite = (s8)uvar2 * 4 - 4 (lsls24/asrs22 @0x4c4f6..f8, subs#4
 * @0x4c4fc); si (s8)cur < limite -> cur += 4 (adds r4,#4 ANTES del cmp
 * @0x4c504, cmp/blt @0x4c506..08, strb @0x4c5ae); epilogo 0x10ea3e.
 * B: count = (s8)*0x11ebc2 (ldrb @0x4c514 + sxtb @0x4c518..1a); limite
 * = count - 4 (subs#4 @0x4c51e, SIN division); si (s8)cur < limite ->
 * cur += 4 (@0x4c522..26, strb @0x4c5e0); epilogo 0x10ea3d. */
static void stash_cursor_down4(InGameMenu *m, int uvar2)
{
    uint8_t cur;
    int limit;

    if (m->g_10ea3b == 1) {                 /* @0x4c4e2..ea */
        limit = (int)(int8_t)(uint8_t)uvar2 * 4 - 4; /* @0x4c4f6..fc */
        cur = m->g_10ea51;                  /* ldrb @0x4c4fe */
        if ((int)(int8_t)cur < limit)       /* cmp r2,r1 blt @0x4c506..08 */
            m->g_10ea51 = (uint8_t)(cur + 4); /* adds/strb @0x4c504..ae */
        m->g_10ea3e = stash_cursor_row(m->g_10ea51); /* 0x4c5b0..b8/5ec..fc */
    } else if (m->g_10ea3b == 2) {          /* @0x4c4ec..f2 */
        if (m->cnt_11ebc2 == NULL)
            return;                         /* AVISO: slot siempre valido */
        limit = (int)(int8_t)*m->cnt_11ebc2 - 4; /* subs#4 @0x4c51e */
        cur = m->g_10ea4d;                  /* ldrb @0x4c516 */
        if ((int)(int8_t)cur < limit)       /* cmp r2,r4 blt @0x4c524..26 */
            m->g_10ea4d = (uint8_t)(cur + 4); /* adds/strb @0x4c522..e0 */
        m->g_10ea3d = stash_cursor_row(m->g_10ea4d); /* 0x4c5e2..fe */
    }
}

/* select (LAB_0004c600, kc -5/0x35): gate 0x10ea3b (1 -> A, 2 -> B).
 * A: off = (s8)0x10ea51 * 0x6a (ldrb+sxtb+muls @0x4c61c..22); id =
 * ldrsh [r5 + off] con r5 = base del tab (pre-bloque); id < 0 -> return
 * SIN play (@0x4c62a..2e); si no: *0x10eddc = 1 (str r2 con r2 = (s8)sel
 * = 1 @0x4c634) y *(int*)0x10ea58 = base + off (adds/str @0x4c624..36).
 * B: off = (s8)0x10ea4d * 0x6a (ldrsb+muls @0x4c642..46); id = ldrsh
 * [off + **(0x7977c)] con **(0x7977c) = 0x11ebc4 (stashItemInven);
 * id < 0 -> return (@0x4c64c..50); si no: *(int*)0x10ea58 = 0x11ebc4 +
 * off (adds/str @0x4c654..58) y *0x10eddc = 1 (movs r3,#1 @0x4c65a..5c).
 * Comun @0x4c65e..66: setButtonInfoIndex(0) (bl 0x39b5c) +
 * setDrawItemInfoStartY(0x3e) (bl 0x39e04; 0x10eaf8, NO 0x3cba0). */
static void stash_select(InGameMenu *m, const uint8_t *base, int sym)
{
    int off, id;

    if (m->g_10ea3b == 1) {                 /* ldrb+sxtb @0x4c604..0a */
        if (base == NULL)
            return;                         /* AVISO: tab invalido -> r5 = 0 */
        off = (int)(int8_t)m->g_10ea51 * 0x6a; /* @0x4c61c..22 */
        id = (int16_t)((uint16_t)base[off] | /* ldrsh [r5,r0] @0x4c628 */
                       ((uint16_t)base[off + 1] << 8));
        if (id < 0)                     /* cmp r1,#0 bge @0x4c62a..2e */
            return;                     /* b 0x4c7de */
        m->g_10eddc = 1;                /* str r2,(s8)sel=1 @0x4c634 */
        m->g_10ea58 = sym + 0x6a * (int)(int8_t)m->g_10ea51; /* @0x4c624..36 */
    } else if (m->g_10ea3b == 2) {          /* @0x4c60e..14 */
        if (m->base_11ebc4 == NULL)
            return;                         /* AVISO: slot siempre valido */
        off = (int)(int8_t)m->g_10ea4d * 0x6a; /* ldrsb+muls @0x4c642..46 */
        id = (int16_t)((uint16_t)m->base_11ebc4[off] | /* ldrsh [r1,r2] @0x4c64a */
                       ((uint16_t)m->base_11ebc4[off + 1] << 8));
        if (id < 0)                     /* cmp/bge @0x4c64c..50 */
            return;                     /* b 0x4c7de */
        m->g_10ea58 = 0x11ebc4 + 0x6a * (int)(int8_t)m->g_10ea4d; /* @0x4c654..58 */
        m->g_10eddc = 1;                /* movs r3,#1; str @0x4c65a..5c */
    } else {
        return;                         /* b 0x4c7de @0x4c612 */
    }
    m->button_info_index = 0;               /* movs r0,#0; bl 0x39b5c @0x4c65e..60 */
    do_set_draw_item_info_start_y(m, 0x3e); /* movs r0,#0x3e; bl 0x39e04 @0x4c664..66 */
}

/* salida (LAB_0004c6bc, kc 0x30/-0x10): 0x10ea3e = 0 (strb r4 @0x4c6c4,
 * r4 = 0 @0x4c6be), 0x10ea51 = 0 (strb @0x4c6ca), 0x10ea4d = 0 (strb
 * @0x4c6d0); setGameStatusGamePlaying(1) (movs r0,#1 @0x4c6c0; bl 0x5a8c4
 * @0x4c6d2); setGamePlayStatus(2) (movs r0,#2; bl 0x32850 @0x4c6d6..d8);
 * play(0x1c, 0) (movs r0,#0x1c; adds r1,r4,#0; bl 0x68a20 @0x4c6dc..e0). */
static void stash_exit(InGameMenu *m)
{
    m->g_10ea3e = 0;                        /* movs r4,#0; strb @0x4c6be..c4 */
    m->g_10ea51 = 0;                        /* strb @0x4c6ca */
    m->g_10ea4d = 0;                        /* strb @0x4c6d0 */
    do_set_game_status_game_playing(m, 1);  /* movs r0,#1; bl 0x5a8c4 @0x4c6c0..d2 */
    m->pending_play_status = 2;             /* movs r0,#2; bl 0x32850 @0x4c6d6..d8 */
    do_play(m, 0x1c, 0);                    /* movs r0,#0x1c; r1=0 @0x4c6dc..e0 */
}

/* ciclo de tab (kc 0x33, @0x4c6e6): gate *(u8*)0x10e989 == 0 -> return
 * (ldrb/cmp/bne @0x4c6ea..f0, slot 0xfffff7cc). r0 = (s8)tab de ENTRADA
 * (sxtb @0x4c3b0..b2, preservado por el dispatch): 1 -> 0x10ea3a = 2
 * (movs r2,#2 @0x4c702), 2 -> 0 (movs @0x4c706), 0 -> 1 (movs @0x4c6fa);
 * otro tab: SIN escritura a 0x10ea3a (b 0x4c70a con r2 = 1). Cola comun
 * con la salida parcial: 0x10ea3e = 0 (strb @0x4c70e..10) y 0x10ea51 = 0
 * (strb r2 @0x4c778 via b 0x4c716..78; NO toca 0x10ea4d ni 0x10ea3d). */
static void stash_tab_cycle(InGameMenu *m, int tab)
{
    if (m->g_10e989 == 0)               /* ldrb+cmp/bne @0x4c6ea..f0 */
        return;                         /* b 0x4c7de */
    if (tab == 1)                       /* cmp r0,#1 beq @0x4c6f2..f4 */
        m->g_10ea3a = 2;                /* movs r2,#2; strb @0x4c702..08 */
    else if (tab == 2)                  /* cmp r0,#2 beq @0x4c6f6..f8 */
        m->g_10ea3a = 0;                /* movs r2,#0 @0x4c706..08 */
    else if (tab == 0)                  /* cmp r0,#0 beq @0x4c6fc..fe */
        m->g_10ea3a = 1;                /* movs r2,#1 @0x4c6fa */
    m->g_10ea3e = 0;                    /* movs r2,#0; strb @0x4c70e..10 */
    m->g_10ea51 = 0;                    /* strb r2,[r3] @0x4c778 */
}

/* toggle de sub-lista (kc 0x39, @0x4c720): t = *(u8*)0x10e989 (ldrb
 * @0x4c724); nuevo = (t == 0) ? 1 : 0 (rsbs/adcs @0x4c726..28); store
 * nuevo (strb @0x4c72a); 0x10ea3b = ((nuevo == 0) ? 1 : 0) + 1 =
 * (nuevo == 0) ? 2 : 1 (rsbs/adcs/adds#1/strb @0x4c72c..36 via slot
 * 0xfffff878 -> 0x10ea3b); 0x10ea51 = 0 (strb r4 @0x4c73c), 0x10ea4d = 0
 * (strb @0x4c742), 0x10ea3e = 0 (strb @0x4c748), 0x10ea3d = 0 (strb
 * @0x4c74e via slot 0xfffff848). */
static void stash_toggle(InGameMenu *m)
{
    int t = m->g_10e989;                    /* ldrb @0x4c724 */
    int nt = (t == 0) ? 1 : 0;              /* rsbs/adcs @0x4c726..28 */

    m->g_10e989 = (uint8_t)nt;              /* strb @0x4c72a */
    m->g_10ea3b = (uint8_t)(((nt == 0) ? 1 : 0) + 1); /* @0x4c72c..36 */
    m->g_10ea51 = 0;                        /* strb r4 @0x4c73c */
    m->g_10ea4d = 0;                        /* strb @0x4c742 */
    m->g_10ea3e = 0;                        /* strb @0x4c748 */
    m->g_10ea3d = 0;                        /* strb @0x4c74e */
}

/* pagina -0x10 (kc 0x2a, @0x4c752): sub-selector *(u8*)0x10ea3b (ldrb
 * @0x4c756, sxtb @0x4c758..5a): 1 -> curptr = 0x10ea51 (slot 0xfffff818
 * @0x4c760), 2 -> 0x10ea4d (slot 0xfffff8c4 @0x4c768), otro -> return
 * (bne 0x4c7de @0x4c766). cur = *curptr (ldrb @0x4c76c); si (s8)cur <=
 * 0xf -> return (lsls/asrs/cmp/ble @0x4c76e..74); si no cur = (u8)(cur
 * - 0x10) (subs/strb @0x4c776..78). SIN epilogo (b 0x4c7de @0x4c77a). */
static void stash_page_up(InGameMenu *m)
{
    uint8_t *curp;

    if (m->g_10ea3b == 1)               /* cmp r1,#1 bne @0x4c75c..5e */
        curp = &m->g_10ea51;            /* ldr 0xfffff818 @0x4c760 */
    else if (m->g_10ea3b == 2)          /* cmp r2,#2 bne @0x4c764..66 */
        curp = &m->g_10ea4d;            /* ldr 0xfffff8c4 @0x4c768 */
    else
        return;                         /* b 0x4c7de */
    if ((int)(int8_t)*curp <= 0xf)      /* ldrb/lsls/asrs/cmp/ble @0x4c76c..74 */
        return;                         /* b 0x4c7de */
    *curp = (uint8_t)(*curp - 0x10);    /* subs/strb @0x4c776..78 */
}

/* pagina +0x10 (kc 0x23, @0x4c77c): sub-selector *(u8*)0x10ea3b (ldrb
 * @0x4c780): 1 -> count por tab de ENTRADA (r0 = cVar1: 0x34 ->
 * 0x122e06 @0x4c79c, 0x36 -> 0x120644 @0x4c7a0, 0 -> 0x123b48 @0x4c798,
 * invalido -> r2 = 0 @0x4c792 sin deref) y curptr = 0x10ea51 (slot
 * 0xfffff818 @0x4c7a6); 2 -> count = *(u8*)0x11ebc2 (ldrb @0x4c7ca) y
 * curptr = 0x10ea4d (slot 0xfffff8c4 @0x4c7c0); otro -> return. Gate:
 * si (s8)cur >= (s8)count - 0x10 -> return (subs/cmp/bge @0x4c7ae..b8 /
 * @0x4c7d2..d8); si no cur = (u8)(cur + 0x10) (adds/strb @0x4c7da..dc).
 * SIN epilogo (0x4c7de = pop). */
static void stash_page_down(InGameMenu *m, int tab)
{
    const uint8_t *cnt = NULL;
    int count, cur;

    if (m->g_10ea3b == 1) {             /* cmp r1,#1 bne @0x4c786..88 */
        if (tab == 1)                   /* cmp r0,#1 beq @0x4c78a..8c */
            cnt = m->cnt_122e06;        /* ldr 0xfffff5f4 @0x4c79c */
        else if (tab == 2)              /* cmp r0,#2 beq @0x4c78e..90 */
            cnt = m->cnt_120644;        /* ldr 0xfffff45c @0x4c7a0 */
        else if (tab == 0)              /* movs r2,#0; cmp/bne @0x4c792..96 */
            cnt = m->cnt_123b48;        /* ldr 0xfffff444 @0x4c798 */
        count = (cnt != NULL) ? (int)(int8_t)*cnt : 0; /* ldrb+sxtb @0x4c7a4..aa */
        cur = m->g_10ea51;              /* ldrb @0x4c7b0 */
        if ((int)(int8_t)cur >= count - 0x10) /* subs/cmp/bge @0x4c7ae..b8 */
            return;                     /* b 0x4c7de */
        m->g_10ea51 = (uint8_t)(cur + 0x10); /* adds/strb @0x4c7da..dc */
        return;                         /* b 0x4c7da..de */
    }
    if (m->g_10ea3b != 2)               /* cmp r2,#2 bne @0x4c7bc..be */
        return;                         /* b 0x4c7de */
    if (m->cnt_11ebc2 == NULL)
        return;                         /* AVISO: slot siempre valido */
    count = (int)(int8_t)*m->cnt_11ebc2; /* ldrb/lsls/asrs @0x4c7ca..d0 */
    cur = m->g_10ea4d;                  /* ldrb @0x4c7c8 */
    if ((int)(int8_t)cur >= count - 0x10) /* subs/cmp/bge @0x4c7d2..d8 */
        return;                         /* b 0x4c7de */
    m->g_10ea4d = (uint8_t)(cur + 0x10); /* adds/strb @0x4c7da..dc */
}

void ingamemenu_stash_key(InGameMenu *m)
{
    const uint8_t *cnt;
    const uint8_t *base;
    int sym, uvar2, status, kc, tab;

    /* pre-bloque @0x4c3a6..12: r3 = ancla GOT 0x89eb4 (word(ELF 0x3c66c)
     * + 0x4c3ae); tab = (s8)*0x10ea3a (ldrb+sxtb @0x4c3ae..b2); lista
     * activa como la unidad 5 y uvar2 = (u8)((s8)*count / 4) (division C
     * truncada @0x4c3c4..d4 + mascara u8; tab invalido -> r5 = 0,
     * uvar2 = 0 @0x4c410..12). */
    tab = (int)(int8_t)m->g_10ea3a;
    sym = iteminven_active_base(m, tab, &cnt, &base);
    if (base != NULL)                       /* ldr r5,[r3,r2] @0x4c40c..12 */
        uvar2 = (uint8_t)((int)(int8_t)*cnt / 4);
    else
        uvar2 = 0;

    status = m->g_10eddc;                   /* ldr r2,[r7] @0x4c418..1a */
    if (status == 1) {                      /* beq 0x4c428 */
        do_biw_key(m);                      /* bl 0x450f4 @0x4c428 */
        return;                             /* b 0x4c7de */
    }
    if (status != 2 && status != 0)         /* cmp #2/#0 @0x4c41e..26 */
        return;                             /* b 0x4c7de */
    if (m->bkey_1066f8 == NULL || *m->bkey_1066f8 == 0)
        return;                             /* ldrb+cmp @0x4c432..38 */
    m->g_10eddc = 0;                        /* movs r4,#0; str @0x4c43c..3e */
    if (m->keycode_1066f4 == NULL)
        return;                             /* AVISO: slot siempre valido */
    kc = *m->keycode_1066f4;                /* ldr r2,[r2] @0x4c440..42 */

    if (kc == 0x30 || kc == -0x10) {        /* cmp beq @0x4c444..48 / adds #0x10 beq @0x4c460..66 */
        stash_exit(m);                      /* LAB_0004c6bc */
        return;                             /* b 0x4c7de @0x4c6e4 */
    }
    if (kc == -3 || kc == 0x34) {           /* adds r4,r2,#3 beq @0x4c44c / cmp beq @0x4c47e..80 */
        stash_cursor_up1(m);                /* LAB_0004c52a */
        return;
    }
    if (kc == -5 || kc == 0x35) {           /* adds r0,r2,#5 beq @0x4c454 / b @0x4c496 */
        stash_select(m, base, sym);         /* LAB_0004c600 */
        return;
    }
    if (kc == -4 || kc == 0x36) {           /* adds r4,r2,#5 bgt @0x4c45a..5e / cmp beq @0x4c48e..92 */
        stash_cursor_down1(m, uvar2);       /* LAB_0004c582 */
        return;
    }
    if (kc == -2 || kc == 0x38) {           /* adds r4,#1 blt @0x4c46c..6e / cmp beq @0x4c498..9a */
        stash_cursor_down4(m, uvar2);       /* LAB_0004c4de */
        return;
    }
    if (kc == -1 || kc == 0x32) {           /* adds r4,#1 beq @0x4c468..6a / cmp beq @0x4c484..86 */
        stash_cursor_up4(m);                /* LAB_0004c4a4 */
        return;
    }
    if (kc == 0x23) {                       /* cmp/beq @0x4c470..74 */
        stash_page_down(m, tab);            /* LAB_0004c77c */
        return;
    }
    if (kc == 0x2a) {                       /* cmp/beq @0x4c476..7c */
        stash_page_up(m);                   /* LAB_0004c752 */
        return;
    }
    if (kc == 0x31) {                       /* ble 0x4c48c @0x4c488 */
        do_sort_all_item_inven(m, 1);       /* movs r0,#1; bl 0x75b78 @0x4c718..1a */
        return;                             /* b 0x4c7de @0x4c71e */
    }
    if (kc == 0x33) {                       /* b 0x4c6e6 @0x4c48a */
        stash_tab_cycle(m, tab);            /* LAB_0004c6e6 */
        return;
    }
    if (kc == 0x39) {                       /* cmp/beq @0x4c49c..a2 */
        stash_toggle(m);                    /* LAB_0004c720 */
        return;
    }
    /* default: epilogo @0x4c7de (pop), sin efecto. */
}

/* ---- unidad 8: inGameMenuStashTouch @0x4c808 (Ghidra; ELF 0x3c808) --- */

/* Cola comun de los caminos con id >= 0 (llegan boton stash/lista, tabs,
 * rejillas y paginas): setButtonInfoIndex(0) (bl 0x39b5c @0x4ca68 o
 * equivalentes) y setDrawItemInfoStartY2(0x3e) (bl 0x3cba0 @0x4ca6e o
 * equivalentes; 0x10eaf0). El eddc = 1 y el ptr se escriben en cada
 * camino con el orden exacto del asm. */
static void stashtouch_biw_diy2(InGameMenu *m)
{
    m->button_info_index = 0;               /* movs r0,#0; bl 0x39b5c */
    set_draw_item_info_start_y2(m, 0x3e);   /* movs r0,#0x3e; bl 0x3cba0 */
}

/* inGameMenuStashTouch @0x4c808 (ELF 0x3c808). r5 = getTouchEvent()
 * @0x32e24 (bl 0x4c80c); r4 = ancla GOT 0x89eb4 (word(ELF 0x3cb10) +
 * 0x4c81a). Pre-bloque @0x4c818..3e: tab = (s8)*0x10ea3a (ptr salvado en
 * sp[0x14]); lista activa como la unidad 5 (slots 0xfffff768/0xfffff460/
 * 0xfffff434 -> 0x122e08/0x120646/0x123b4a; otro -> r6 = 0 @0x4c82a).
 * readyTouchPress @0x32d60 (bl 0x4c83e): != 0 -> return (b 0x4cd36
 * @0x4c846). Detalle completo en docs/contract_ingamemenu.md SS13. */
void ingamemenu_stash_touch(InGameMenu *m)
{
    const uint8_t *t, *base, *cnt;
    int x, y, ry, i, cur, id, sym, off, count, tab;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r5] @0x4c858 */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r5,#4] @0x4c85a */

    /* pre-bloque @0x4c818..3e (r6 = base; NO se recomputa fuera del
     * loop de tabs). */
    tab = (int)(int8_t)m->g_10ea3a;
    sym = iteminven_active_base(m, tab, &cnt, &base);

    if (t[0x10] != 0)
        return;                             /* bl 0x32d60; bne 0x4cd36 @0x4c842..46 */

    /* boton stash @0x4c856..b6: rect (*(int*)0x1ec188 - 0x55, 0, 0x50,
     * 0x1e) (slot 0xfffff35c -> 0x1ec188 = screen_a @0x4c848..4c). */
    if (touch_in_box(x, y, m->screen_a - 0x55, 0, 0x50, 0x1e) != 0) {
        m->g_10e989 = 0;                    /* strb r7(0) @0x4c87a */
        m->g_10ea3b = 2;                    /* movs r3,#2; strb @0x4c87c..7e */
        m->g_10ea51 = 0;                    /* strb @0x4c884 */
        m->g_10ea4d = 0;                    /* strb @0x4c88a */
        m->g_10ea3e = 0;                    /* strb @0x4c890 */
        m->g_10ea3d = 0;                    /* strb @0x4c896 */
        if (m->base_11ebc4 == NULL)
            return;                         /* AVISO: slot siempre valido */
        id = iitouch_id_at(m->base_11ebc4, 0); /* ldrsh [r3,#0] @0x4c89e */
        if (id < 0)                         /* cmp/blt @0x4c8a0..a4 */
            return;                         /* b 0x4cd36 */
        m->g_10ea58 = 0x11ebc4;             /* str r3 @0x4c8ac (simbolico) */
        m->g_10eddc = 1;                    /* movs r2,#1; str @0x4c8b0..b4 */
        stashtouch_biw_diy2(m);             /* via 0x4ca68..6e */
        return;                             /* b 0x4cd36 @0x4c8b6 */
    }

    /* boton lista A @0x4c8b8..94a: rect (*(int*)0x1ec188 + 5, 0, 0x50,
     * 0x1e) (adds r2,#5 @0x4c8c6). Zeros con r1 = retval 0 del rect
     * anterior (ldrb sp[0xc] @0x4c8e4). */
    if (touch_in_box(x, y, m->screen_a + 5, 0, 0x50, 0x1e) != 0) {
        m->g_10ea3b = 1;                    /* strb r3(1) @0x4c8dc */
        m->g_10e989 = 1;                    /* strb r3(1) @0x4c8de */
        m->g_10ea51 = 0;                    /* strb r1(0) @0x4c8ea */
        m->g_10ea4d = 0;                    /* strb @0x4c8ee */
        m->g_10ea3e = 0;                    /* strb @0x4c8f4 */
        m->g_10ea3d = 0;                    /* strb @0x4c8fa */
        if (base == NULL)
            return;                         /* AVISO: tab invalido -> r6 = 0 */
        id = iitouch_id_at(base, 0);        /* ldrsh [r6,#0] @0x4c920 */
        if (id < 0)                         /* cmp/bge @0x4c922..26 */
            return;                         /* b 0x4cd36 */
        m->g_10eddc = 1;                    /* movs r2,#1; str @0x4c92e..30 */
        stashtouch_biw_diy2(m);             /* bl 0x39b5c/0x3cba0 @0x4c932..38 */
        m->g_10ea58 = sym + 0x6a * (int)(int8_t)m->g_10ea51; /* @0x4c93c..4c */
        return;                             /* b 0x4cd36 via 0x4cbbc..be */
    }

    /* loop 1: 3 tabs @0x4c94c..9e2, gateado por (s8)0x10ea3b == 1
     * (ldrsb/cmp/bne @0x4c950..54); x = 0x72 + i*0x2d (sp[0xc]). */
    if ((int)(int8_t)m->g_10ea3b == 1) {
        for (i = 0; i < 3; i++) {
            if (touch_in_box(x, y, 0x72 + i * 0x2d, 0x1b, 0x28, 0x28) != 0) {
                m->g_10ea3a = (uint8_t)i;   /* strb @0x4c982/0x4c98c/0x4c994 */
                sym = iteminven_active_base(m, i, &cnt, &base); /* @0x4c984..96 */
                m->g_10ea51 = 0;            /* strb r0(0) @0x4c99e */
                m->g_10ea3e = 0;            /* strb r0(0) @0x4c9a4 */
                if (base == NULL)
                    return;                 /* AVISO: tab i no puede ser invalido */
                id = iitouch_id_at(base, 0); /* ldrsh [r5,#0] @0x4c9a8 */
                if (id < 0)                 /* cmp/bge @0x4c9aa..ae */
                    return;                 /* b 0x4cd36 SIN play */
                m->g_10eddc = 1;            /* movs r2,#1; str @0x4c9b2..b6 */
                stashtouch_biw_diy2(m);     /* bl 0x39b5c/0x3cba0 @0x4c9b8..be */
                m->g_10ea58 = sym + 0x6a * (int)(int8_t)m->g_10ea51; /* @0x4c9c2..d0 */
                return;                     /* b 0x4cd36 @0x4c9d2 */
            }
        }
    }

    /* rejilla 4x4 @0x4c9e4..ade: variante A (gate 1, @0x4c9e4..a7e) o
     * B (gate 2, @0x4ca80..ade); 16 celdas ((i&3)*0x32+0x21,
     * (i>>2)*0x28+0x65, 0x23, 0x23). */
    if ((int)(int8_t)m->g_10ea3b == 1) {
        for (i = 0; i < 0x10; i++) {
            if (touch_in_box(x, y, (i & 3) * 0x32 + 0x21,
                             (i >> 2) * 0x28 + 0x65, 0x23, 0x23) != 0) {
                m->g_10ea3e = (uint8_t)i;   /* strb @0x4ca28 (slot 0xfffff83c) */
                cur = (int)(int8_t)m->g_10ea51; /* ldrsb @0x4ca30 */
                /* division por 16 trunc hacia 0 @0x4ca32..3a + lsls #4
                 * @0x4ca3c; C: page = cur/16 (trunc). */
                cur = (uint8_t)((uint8_t)i + (cur / 16) * 16); /* adds @0x4ca3e..42 */
                m->g_10ea51 = (uint8_t)cur; /* strb @0x4ca42 */
                if (base == NULL)
                    return;                 /* AVISO: tab invalido -> r6 = 0 */
                off = (int)(int8_t)(uint8_t)cur * 0x6a; /* sxtb/muls @0x4ca44..4a */
                id = iitouch_id_at(base, off); /* ldrsh [r6,r1] @0x4ca50 */
                if (id < 0)                 /* cmp/blt @0x4ca52..56 */
                    return;                 /* b 0x4cd36 */
                m->g_10ea58 = sym + 0x6a * (int)(int8_t)m->g_10ea51; /* @0x4ca58..5c */
                m->g_10eddc = 1;            /* movs r2,#1; str @0x4ca5e..66 */
                stashtouch_biw_diy2(m);     /* bl 0x39b5c/0x3cba0 @0x4ca68..6e */
                return;                     /* b 0x4cd36 @0x4ca72 */
            }
        }
    } else if ((int)(int8_t)m->g_10ea3b == 2) {  /* cmp r3,#2 @0x4ca80..82 */
        for (i = 0; i < 0x10; i++) {
            if (touch_in_box(x, y, (i & 3) * 0x32 + 0x21,
                             (i >> 2) * 0x28 + 0x65, 0x23, 0x23) != 0) {
                m->g_10ea3d = (uint8_t)i;   /* strb @0x4cab8 (slot 0xfffff848) */
                cur = (int)(int8_t)m->g_10ea4d; /* ldrsb @0x4cac0 */
                cur = (uint8_t)((uint8_t)i + (cur / 16) * 16); /* @0x4cac2..d2 + 0x4cbd8..dc */
                m->g_10ea4d = (uint8_t)cur; /* strb @0x4cbdc */
                if (m->base_11ebc4 == NULL)
                    return;                 /* AVISO: slot siempre valido */
                off = (int)(int8_t)(uint8_t)cur * 0x6a; /* via 0x4cc9a..a2 */
                id = iitouch_id_at(m->base_11ebc4, off); /* ldrsh [r3,r2] @0x4cca6 */
                if (id < 0)                 /* cmp/blt @0x4cca8..aa */
                    return;                 /* b 0x4cd36 */
                m->g_10ea58 = 0x11ebc4 + 0x6a * (int)(int8_t)m->g_10ea4d; /* @0x4ccae..b2 */
                m->g_10eddc = 1;            /* via 0x4ca5e..66 */
                stashtouch_biw_diy2(m);     /* @0x4ca68..6e */
                return;                     /* b 0x4cd36 @0x4ca72 */
            }
        }
    }

    /* boton ordenar @0x4cade..fa: rect (0xa, 0x1b, 0x28, 0x28);
     * sortAllItemInven(1) con r0 = movs inmediato @0x4caf4 (a dif. de la
     * unidad 6, cuyo r0 era un residuo de pila). */
    if (touch_in_box(x, y, 0xa, 0x1b, 0x28, 0x28) != 0) {
        do_sort_all_item_inven(m, 1);       /* movs r0,#1; bl 0x75b78 @0x4caf4..f6 */
        return;                             /* b 0x4cd36 @0x4cafa */
    }

    /* pagina -0x10 @0x4cafc..4cbe: ry = isPad() ? *(int*)0x1ec184 + 0x78
     * : 0x11a (bl 0x7c090 @0x4cafc; movs r3,#0x8d; lsls #1 @0x4cb50..52);
     * rect (0xb, ry-0x14, 0x28, 0x28) (subs #0x14 @0x4cb5a). */
    ry = (m->is_pad != 0) ? m->screen_b + 0x78 : 0x11a;
    if (touch_in_box(x, y, 0xb, ry - 0x14, 0x28, 0x28) != 0) {
        if ((int)(int8_t)m->g_10ea3b == 1) { /* ldrb+sxtb/cmp/beq @0x4cb6c..74 */
            cur = (int)(int8_t)m->g_10ea51;  /* ldrb+sxtb @0x4cb7a..7e */
            if (cur <= 0xf)                  /* cmp #0xf; bgt/ble @0x4cb80..84 */
                return;                      /* b 0x4cd36 */
            cur = (uint8_t)(cur - 0x10);     /* subs/strb @0x4cb86..8c */
            m->g_10ea51 = (uint8_t)cur;
            if (base == NULL)
                return;                      /* AVISO: tab invalido -> r6 = 0 */
            off = (int)(int8_t)(uint8_t)cur * 0x6a; /* sxtb/muls @0x4cb8e..94 */
            id = iitouch_id_at(base, off);   /* ldrsh [r2,r6] @0x4cb96 */
            if (id < 0)                      /* cmp/blt @0x4cb98..9c */
                return;                      /* b 0x4cd36 */
            m->g_10eddc = 1;                 /* str r3(1) @0x4cba2 */
            stashtouch_biw_diy2(m);          /* bl 0x39b5c/0x3cba0 @0x4cba4..ac */
            m->g_10ea58 = sym + 0x6a * (int)(int8_t)m->g_10ea51; /* @0x4cbb0..bc */
            return;                          /* b 0x4cd36 @0x4cbbe */
        }
        if ((int)(int8_t)m->g_10ea3b != 2)   /* cmp #2; bne @0x4cbc0..c4 */
            return;                          /* b 0x4cd36 */
        cur = (int)(int8_t)m->g_10ea4d;      /* ldrb+sxtb @0x4cbca..ce */
        if (cur <= 0xf)                      /* cmp #0xf; bgt/ble @0x4cbd0..d4 */
            return;                          /* b 0x4cd36 */
        cur = (uint8_t)(cur - 0x10);         /* subs/strb @0x4cbd6..dc */
        m->g_10ea4d = (uint8_t)cur;
        if (m->base_11ebc4 == NULL)
            return;                          /* AVISO: slot siempre valido */
        off = (int)(int8_t)(uint8_t)cur * 0x6a; /* via 0x4cc9a..a2 */
        id = iitouch_id_at(m->base_11ebc4, off); /* ldrsh [r3,r2] @0x4cca6 */
        if (id < 0)                          /* cmp/blt @0x4cca8..aa */
            return;                          /* b 0x4cd36 */
        m->g_10ea58 = 0x11ebc4 + 0x6a * (int)(int8_t)m->g_10ea4d; /* @0x4ccae..b2 */
        m->g_10eddc = 1;                     /* via 0x4ca5e..66 */
        stashtouch_biw_diy2(m);              /* @0x4ca68..6e */
        return;                              /* b 0x4cd36 @0x4ca72 */
    }

    /* pagina +0x10 @0x4cbe0..cc74: mismo ry; rect (0xd1, ry-0x14, 0x28,
     * 0x28). Sin hit -> boton salir (str retval en sp[0xc] @0x4cc08). */
    ry = (m->is_pad != 0) ? m->screen_b + 0x78 : 0x11a;
    if (touch_in_box(x, y, 0xd1, ry - 0x14, 0x28, 0x28) != 0) {
        if ((int)(int8_t)m->g_10ea3b == 1) { /* cmp r2,#1/bne @0x4cc16..18 */
            /* count segun tab de ENTRADA (sp[0x14] = ptr 0x10ea3a; slots
             * 0xfffff5f4/0xfffff45c/0xfffff444 @0x4cc1a..3c; tab invalido
             * -> r2 = 0 via movs @0x4cc2a, sin deref). */
            tab = (int)(int8_t)m->g_10ea3a;
            if (tab == 1)                    /* cmp/beq @0x4cc22..24 */
                cnt = m->cnt_122e06;
            else if (tab == 2)               /* cmp/beq @0x4cc26..28 */
                cnt = m->cnt_120644;
            else if (tab == 0)               /* movs r2,#0; cmp/bne @0x4cc2a..2e */
                cnt = m->cnt_123b48;
            else
                cnt = NULL;
            count = (cnt != NULL) ? (int)(int8_t)*cnt : 0; /* ldrb+sxtb @0x4cc40..44 */
            cur = (int)(int8_t)m->g_10ea51;  /* ldrb+sxtb @0x4cc48..4c */
            if (cur >= count - 0x10)         /* subs/cmp/bge @0x4cc46..52 */
                return;                      /* b 0x4cd36 */
            cur = (uint8_t)(cur + 0x10);     /* adds/strb @0x4cc54..5a */
            m->g_10ea51 = (uint8_t)cur;
            if (base == NULL)
                return;                      /* AVISO: tab invalido -> r6 = 0 */
            off = (int)(int8_t)(uint8_t)cur * 0x6a; /* sxtb/muls @0x4cc5c..62 */
            id = iitouch_id_at(base, off);   /* ldrsh [r3,r6] @0x4cc64 */
            if (id < 0)                      /* cmp/blt @0x4cc66..68 */
                return;                      /* b 0x4cd36 */
            m->g_10eddc = 1;                 /* movs r2,#1; str @0x4cc6a..70 */
            stashtouch_biw_diy2(m);          /* via b 0x4cba4 @0x4cc72 */
            m->g_10ea58 = sym + 0x6a * (int)(int8_t)m->g_10ea51; /* @0x4cbb0..bc */
            return;                          /* b 0x4cd36 @0x4cbbe */
        }
        if ((int)(int8_t)m->g_10ea3b != 2)   /* cmp #2; bne @0x4cc74..76 */
            return;                          /* b 0x4cd36 */
        if (m->cnt_11ebc2 == NULL)
            return;                          /* AVISO: slot siempre valido */
        count = (int)(int8_t)*m->cnt_11ebc2; /* ldrb+sxtb @0x4cc80..86 */
        cur = (int)(int8_t)m->g_10ea4d;      /* ldrb+sxtb @0x4cc82..8c */
        if (cur >= count - 0x10)             /* subs/cmp/bge @0x4cc8a..90 */
            return;                          /* b 0x4cd36 */
        cur = (uint8_t)(cur + 0x10);         /* adds/strb @0x4cc92..98 */
        m->g_10ea4d = (uint8_t)cur;
        if (m->base_11ebc4 == NULL)
            return;                          /* AVISO: slot siempre valido */
        off = (int)(int8_t)(uint8_t)cur * 0x6a; /* via 0x4cc9a..a2 */
        id = iitouch_id_at(m->base_11ebc4, off); /* ldrsh [r3,r2] @0x4cca6 */
        if (id < 0)                          /* cmp/blt @0x4cca8..aa */
            return;                          /* b 0x4cd36 */
        m->g_10ea58 = 0x11ebc4 + 0x6a * (int)(int8_t)m->g_10ea4d; /* @0x4ccae..b2 */
        m->g_10eddc = 1;                     /* via 0x4ca5e..66 */
        stashtouch_biw_diy2(m);              /* @0x4ca68..6e */
        return;                              /* b 0x4cd36 @0x4ca72 */
    }

    /* boton salir @0x4ccb6..ce4: rect (*(int*)0x1ec190 - 0x28, 0, 0x28,
     * 0x28) (slot 0xfffff344 -> 0x1ec190 = scrwidth; ldm r5!,{r0,r1}
     * @0x4ccb8 relee touch x/y; w/h = 0x28 en pila @0x4ccc0..c4). */
    if (touch_in_box(x, y, m->scrwidth - 0x28, 0, 0x28, 0x28) != 0) {
        m->pending_play_status = 2;          /* movs r0,#2; bl 0x32850 @0x4ccce..d0 */
        do_play(m, 0x1b, 0);                 /* movs r0,#0x1b; r1 = retval 0; bl 0x68a20 @0x4ccd4..d8 */
        m->g_10edf1 = 2;                     /* movs r2,#2; strb @0x4ccdc..e2 */
        return;                              /* b 0x4cd36 @0x4cce4 */
    }

    /* cola sin hit @0x4cce6..d34: gate *(int*)0x10eddc == 1 (ldr/cmp/bne
     * @0x4cce6..ee); id = ldrsh [0x11ebc4 + 0x6a*(s8)*0x10ea4d] si
     * (s8)0x10ea3b == 2 (cmp #2/bne @0x4ccf6..fa), si no ldrsh
     * [r6 + 0x6a*(s8)*0x10ea51] @0x4cd18..24 (r6 = base del tab de
     * ENTRADA); id < 0 -> return; si no buttonInfoWindowTouch2 @bl
     * 0x45924 con r0 = *(int*)0x1ec188 + 0xa (adds @0x4cd2e) y r1 =
     * 0x1e. */
    if (m->g_10eddc != 1)
        return;                              /* b 0x4cd36 @0x4ccee */
    if ((int)(int8_t)m->g_10ea3b == 2) {
        if (m->base_11ebc4 == NULL)
            return;                          /* AVISO: slot siempre valido */
        off = (int)(int8_t)m->g_10ea4d * 0x6a; /* ldrb+sxtb/muls @0x4cd04..0a */
        id = iitouch_id_at(m->base_11ebc4, off); /* ldrsh [r3,r2] @0x4cd0c */
        if (id < 0)                          /* cmp/blt @0x4cd0e..10 */
            return;                          /* b 0x4cd36 */
    } else {
        if (base == NULL)
            return;                          /* AVISO: tab invalido -> r6 = 0 */
        off = (int)(int8_t)m->g_10ea51 * 0x6a; /* ldrb+sxtb/muls @0x4cd1c..22 */
        id = iitouch_id_at(base, off);       /* ldrsh [r3,r6] @0x4cd24 */
        if (id < 0)                          /* cmp/blt @0x4cd26..28 */
            return;                          /* b 0x4cd36 */
    }
    do_biw_touch2(m, m->screen_a + 0xa, 0x1e); /* @0x4cd2a..32 */
}

/* ---- unidad 9: inGameMenuEquipItemTouch @0x46034 (Ghidra; ELF 0x36034) - */

/* inGameMenuEquipItemTouch @0x46034 (ELF 0x36034). r6 = getTouchEvent()
 * @0x32e24 (bl 0x46038); r4 = ancla GOT 0x89eb4 (word(ELF 0x36174) +
 * 0x46044 = 0x00043e70 + 0x46044). readyTouchPress @0x32d60 (bl
 * 0x46042): != 0 -> return (b 0x46170 @0x4604a). Rejilla 3x3 de la
 * pantalla equip-item: i = 0..8, i == 4 SKIPPED (cmp/beq @0x46052..54,
 * centro sin rect). x = (i%3)*0x29 + xoff + 0x3e con xoff = 0 para
 * i<3, (s8)rodata[0x877dc+i+0xc] para i=3..5 (bytes ELF 0x777eb/ec/ed
 * = -32/0/+32; r7 = word(ELF 0x36178) + 0x46054 = 0x00041788 +
 * 0x46054 = 0x877dc; adds r5,r7; ldrb [r3,#0xc] @0x46060..62), y =
 * (i/3)*0x2c + 0x3c, w = 0x22, h = 0x28 (closePointToRect @0x32fac bl
 * 0x460aa). Slot selecionado = i (i<=4) o i-1 (i>4) @0x4608a..92.
 * Detalle completo en docs/contract_ingamemenu.md SS14. */
void ingamemenu_equip_item_touch(InGameMenu *m)
{
    static const int8_t row_xoff[3] = { -32, 0, 32 }; /* ELF 0x777eb..ed */
    const uint8_t *t, *base;
    int x, y, i, idx, off, id;

    if (m->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = m->touch_1066d0;
    x = (int)((const uint32_t *)t)[0];      /* ldr r0,[r6] @0x4609c */
    y = (int)((const uint32_t *)t)[1];      /* ldr r1,[r6,#4] @0x4609e */
    if (t[0x10] != 0)                       /* readyTouchPress @0x46042..4a */
        return;

    for (i = 0; i < 9; i++) {               /* loop @0x46052..4610c */
        int xoff = 0, rx, ry;

        if (i == 4)                         /* cmp #4; beq 0x46108 */
            continue;
        if ((unsigned)(i - 3) <= 2)         /* subs/cmp #2/bhi @0x46058..5e */
            xoff = row_xoff[i - 3];         /* ldrb+sxtb @0x46060..68 */
        rx = (i % 3) * 0x29 + 0x43 + xoff;  /* idivmod/muls/adds @0x4606e..7c */
        ry = (i / 3) * 0x2c;                /* div/muls @0x46082..88 */
        if (touch_in_box(x, y, rx - 5, ry + 0x3c, 0x22, 0x28) == 0)
            continue;                       /* bl 0x32fac; beq 0x46108 */
        idx = (i > 4) ? i - 1 : i;          /* str/str i-1 @0x4608a..92 */
        if (m->hero == NULL)
            return;                         /* AVISO: base siempre valida */
        base = m->hero;                     /* *(GOT 0x795c0) = 0x11e872 */
        m->g_10ea3e = (uint8_t)idx;         /* strb @0x460c0 (u8) */
        off = (int)(int8_t)(uint8_t)idx * 0x6a; /* lsls/asrs/muls @0x460c2..ca */
        m->g_10ea58 = 0x11e872 + off;       /* adds/str @0x460ce..d2 */
        id = iitouch_id_at(base, off);      /* ldrsh [r3,r6] @0x460d4 */
        if (id < 0) {                       /* cmp/bge @0x460d6..d8 */
            do_get_item_list(m);            /* bl 0x743b4 @0x460da */
            call_set_popup_type(m, 0xb);    /* movs r0,#0xb; bl 0x39e14 */
        } else {
            m->g_10eddc = 1;                /* movs r2,#1; str @0x460e8..ee */
            m->button_info_index = 0;       /* movs r0,#0; bl 0x39b5c @0x460f0 */
            set_draw_item_info_start_y2(m, 0x3e); /* movs r0,#0x3e; bl 0x3cba0 */
            m->g_10ea58 = 0x11e872 +        /* ldrsb/muls/adds/str @0x460fa..6104 */
                          0x6a * (int)(int8_t)m->g_10ea3e;
        }
        do_play(m, 0x1b, 0);                /* b 0x46136: movs/bl 0x68a20 */
        return;                             /* b 0x46170 @0x4613e */
    }

    /* boton salir @0x4610e..32: rect (*(int*)0x1ec190 - 0x28, 0, 0x28,
     * 0x28) (slot 0xfffff344 -> 0x1ec190; ldm r6!,{r0,r1} @0x46110 relee
     * touch x/y; w/h = 0x28 en pila @0x46116..1a). Hit ->
     * setGamePlayStatus(4) @0x32850 + changeInGameMenu(0x1c,0) @0x3cbb0
     * + play(0x1b,0) @0x46136. */
    if (touch_in_box(x, y, m->scrwidth - 0x28, 0, 0x28, 0x28) != 0) {
        m->pending_play_status = 4;         /* movs r0,#4; bl 0x32850 @0x46128..2a */
        ingamemenu_change(m, 0x1c, 0);      /* movs r0,#0x1c; bl 0x3cbb0 @0x4612e..32 */
        do_play(m, 0x1b, 0);                /* movs r0,#0x1b; bl 0x68a20 @0x46136..3a */
        return;                             /* b 0x46170 @0x4613e */
    }

    /* cola sin hit @0x46140..6c: gate *(int*)0x10eddc == 1 (ldr/cmp/bne
     * @0x46144..48); id = ldrsh [*(GOT 0x795c0) + 0x6a*(s8)(u8)
     * *0x10ea3e] (ldrb/lsls/asrs/muls/ldrsh @0x46154..5c); id<0 ->
     * return; si no buttonInfoWindowTouch2 @bl 0x45924 con r0 =
     * *(int*)0x1ec188 + 0xa (adds @0x4616a) y r1 = 0x1e. */
    if (m->g_10eddc != 1)
        return;                             /* b 0x46170 @0x46148 */
    if (m->hero == NULL)
        return;                             /* AVISO: slot siempre valido */
    off = (int)(int8_t)m->g_10ea3e * 0x6a;  /* ldrb+sxtb/muls @0x46154..5a */
    id = iitouch_id_at(m->hero, off);       /* ldrsh [r2,r3] @0x4615c */
    if (id < 0)
        return;                             /* blt 0x46170 @0x4615e..60 */
    do_biw_touch2(m, m->screen_a + 0xa, 0x1e); /* @0x46162..6c */
}

/* ---- unidad 10: getEquipPosX/getEquipPosY @0x40e90/0x40eb4 (Ghidra) ---- */

/* getEquipPosX @0x40e90 (ELF 0x30e90..0x30eb2), push {lr}; case_uqi bl
 * 0x7e990 @0x40e9c con lr = 0x40ea0, tabla @0x30ea0 = 02 02 05 07 ->
 * sel 0,1 -> 0x40ea4, sel 2 -> 0x40eaa, sel 3 -> 0x40eae;
 * `cmp r2,#3; bhi` @0x40e96..98 -> return 0. */
int ingamemenu_get_equip_pos_x(int px, int d, int sel)
{
    if ((unsigned)sel > 3)                  /* cmp #3; bhi 0x40eb2 */
        return 0;                           /* movs r0,#0 @0x40e94 */
    switch (sel) {                          /* case_uqi @0x30ea0 */
    case 0:
    case 1:
        return px + (d >> 1);               /* asrs r1,#1; adds @0x40ea4..a6 */
    case 2:
        return px - 7;                      /* subs r0,r3,#7 @0x40eaa */
    default:
        return px + d + 7;                  /* adds r3,r1; adds #7 @0x40eae..b0 */
    }
}

/* getEquipPosY @0x40eb4 (ELF 0x30eb4..0x30ed6), push {lr}; case_uqi bl
 * 0x7e990 @0x40ec0 con lr = 0x40ec4, tabla @0x30ec4 = 02 04 07 07 ->
 * sel 0 -> 0x40ec8, sel 1 -> 0x40ecc, sel 2,3 -> 0x40ed2;
 * `cmp r2,#3; bhi` @0x40eba..bc -> return 0. */
int ingamemenu_get_equip_pos_y(int py, int d, int sel)
{
    if ((unsigned)sel > 3)                  /* cmp #3; bhi 0x40ed6 */
        return 0;                           /* movs r0,#0 @0x40eb8 */
    switch (sel) {                          /* case_uqi @0x30ec4 */
    case 0:
        return py - 7;                      /* subs r0,r3,#7 @0x40ec8 */
    case 1:
        return py + d + 7;                  /* adds r3,r1; adds #7 @0x40ecc..ce */
    default:
        return py + (d >> 1);               /* asrs r1,#1; adds @0x40ed2..d4 */
    }
}

/* ---- unidad 11: handleItemInvenPopup @0x4e4ac (Ghidra; ELF 0x3e4ac) --- */

/* Wrapper de hooks externos con registro para el golden. Los hooks NULL
 * devuelven 0 / no hacen nada (el cableado real es del COORDINADOR). */

static void hp_draw_question_popup(InGameMenu *m)
{
    m->hp_dqp_count++;                          /* bl 0x37ab0 @0x4e66e/5e6 */
    if (m->hp_draw_question_popup)
        m->hp_draw_question_popup();
}

static void hp_draw_base_popup(InGameMenu *m)
{
    m->hp_dbp_count++;                          /* bl 0x3b2d8 @0x4e81c */
    if (m->hp_draw_base_popup)
        m->hp_draw_base_popup();
}

static void hp_question_popup_touch(InGameMenu *m)
{
    m->hp_qpt_count++;                          /* bl 0x37b84 @0x4e672/5ea */
    if (m->hp_question_popup_touch)
        m->hp_question_popup_touch();
}

static int hp_question_popup_key(InGameMenu *m)
{
    m->hp_qpk_count++;                          /* bl 0x3b1f8 @0x4e676/5ee */
    if (m->hp_question_popup_key)
        return m->hp_question_popup_key();
    return 0;                                   /* AVISO: hook NULL */
}

static int hp_get_selected_button_type(InGameMenu *m)
{
    m->hp_sbt_count++;                          /* bl 0x39b8c @0x4e68e */
    if (m->hp_get_selected_button_type)
        return m->hp_get_selected_button_type();
    return 0;
}

static int hp_get_popup_next_step_type(InGameMenu *m)
{
    m->hp_gns_count++;                          /* bl 0x377e8 @0x4e6f2 */
    if (m->hp_get_popup_next_step_type)
        return m->hp_get_popup_next_step_type();
    return 0;
}

static void hp_set_processing_type(InGameMenu *m, int t)
{
    m->hp_pty_count++;                          /* bl 0x37c10 @0x4e71c */
    m->hp_pty_arg = t;
    if (m->hp_set_processing_type)
        m->hp_set_processing_type(t);
}

static void hp_set_processing_counter(InGameMenu *m, int c)
{
    m->hp_pcf_count++;                          /* bl 0x37c00 @0x4e722 */
    m->hp_pcf_arg = c;
    if (m->hp_set_processing_counter)
        m->hp_set_processing_counter(c);
}

static int hp_get_item_inven_type(InGameMenu *m, int id)
{
    m->hp_git_count++;                          /* bl 0x72930 @0x4e6ae */
    if (m->hp_get_item_inven_type)
        return m->hp_get_item_inven_type(id);
    return 0;
}

static int hp_get_sort_index(InGameMenu *m, int idx)
{
    m->hp_gsi_count++;                          /* bl 0x730d4 @0x4e6be */
    if (m->hp_get_sort_index)
        return m->hp_get_sort_index(idx);
    return 0;
}

static int hp_remove_item(InGameMenu *m, int id, int cnt, int sort)
{
    m->hp_riu_count++;                          /* bl 0x72f88 @0x4e6d6 */
    m->hp_riu_id = id;
    m->hp_riu_cnt = cnt;
    m->hp_riu_sort = sort;
    if (m->hp_remove_item_from_inven_use_idx)
        m->hp_riu_ret = m->hp_remove_item_from_inven_use_idx(id, cnt, sort);
    else
        m->hp_riu_ret = 0;
    return m->hp_riu_ret;
}

static int hp_use_item(InGameMenu *m, int id, uintptr_t unit, int a3)
{
    m->hp_use_count++;                          /* bl 0x73150 @0x4e766 */
    m->hp_use_id = id;
    m->hp_use_unit = (int)(uint32_t)unit;
    m->hp_use_a3 = a3;
    if (m->hp_use_item)
        m->hp_use_ret = m->hp_use_item(id, unit, a3);
    else
        m->hp_use_ret = 0;
    return m->hp_use_ret;
}

static void hp_put_package_item_to_inven(InGameMenu *m, int a1)
{
    m->hp_ppi_count++;                          /* bl 0x769dc @0x4e746 */
    m->hp_ppi_arg = a1;
    if (m->hp_put_package_item_to_inven)
        m->hp_put_package_item_to_inven(a1);
}

static void hp_draw_making_item_popup(InGameMenu *m)
{
    m->hp_dmi_count++;                          /* bl 0x3ba70 @0x4e5d2 */
    if (m->hp_draw_making_item_popup)
        m->hp_draw_making_item_popup();
}

static void hp_draw_left_right_question_popup(InGameMenu *m)
{
    m->hp_dlr_count++;                          /* bl 0x37f50 @0x4e5d8 */
    if (m->hp_draw_left_right_question_popup)
        m->hp_draw_left_right_question_popup();
}

static void hp_left_right_question_popup_touch(InGameMenu *m)
{
    m->hp_lrt_count++;                          /* bl 0x3af78 @0x4e5dc */
    if (m->hp_left_right_question_popup_touch)
        m->hp_left_right_question_popup_touch();
}

static void hp_left_right_question_popup_key(InGameMenu *m)
{
    m->hp_lrk_count++;                          /* bl 0x3b050 @0x4e5e0 */
    if (m->hp_left_right_question_popup_key)
        m->hp_left_right_question_popup_key();
}

static void hp_draw_delete_multi_item_popup(InGameMenu *m)
{
    m->hp_ddm_count++;                          /* bl 0x38ad8 @0x4e510 */
    if (m->hp_draw_delete_multi_item_popup)
        m->hp_draw_delete_multi_item_popup();
}

static void hp_delete_multi_item_popup_touch(InGameMenu *m)
{
    m->hp_dmt_count++;                          /* bl 0x3c770 @0x4e514 */
    if (m->hp_delete_multi_item_popup_touch)
        m->hp_delete_multi_item_popup_touch();
}

static void hp_delete_multi_item_popup_key(InGameMenu *m)
{
    m->hp_dmk_count++;                          /* bl 0x3c5e0 @0x4e518 */
    if (m->hp_delete_multi_item_popup_key)
        m->hp_delete_multi_item_popup_key();
}

static void hp_draw_quick_slot_popup(InGameMenu *m)
{
    m->hp_dqs_count++;                          /* bl 0x4e324 @0x4e502 */
    if (m->hp_draw_quick_slot_popup)
        m->hp_draw_quick_slot_popup();
}

static void hp_quick_slot_popup_touch(InGameMenu *m)
{
    m->hp_qst_count++;                          /* bl 0x3aa58 @0x4e506 */
    if (m->hp_quick_slot_popup_touch)
        m->hp_quick_slot_popup_touch();
}

static void hp_quick_slot_popup_key(InGameMenu *m)
{
    m->hp_qsk_count++;                          /* bl 0x3a874 @0x4e50a */
    if (m->hp_quick_slot_popup_key)
        m->hp_quick_slot_popup_key();
}

static void hp_draw_crystal_equp_inven_question_popup(InGameMenu *m)
{
    m->hp_dce_count++;                          /* bl 0x38078 @0x4e51e */
    if (m->hp_draw_crystal_equp_inven_question_popup)
        m->hp_draw_crystal_equp_inven_question_popup();
}

static void hp_crystal_equp_inven_question_popup_touch(InGameMenu *m)
{
    m->hp_cet_count++;                          /* bl 0x3ad0c @0x4e522 */
    if (m->hp_crystal_equp_inven_question_popup_touch)
        m->hp_crystal_equp_inven_question_popup_touch();
}

static void hp_crystal_equp_inven_question_popup_key(InGameMenu *m)
{
    m->hp_cek_count++;                          /* bl 0x3ae4c @0x4e526 */
    if (m->hp_crystal_equp_inven_question_popup_key)
        m->hp_crystal_equp_inven_question_popup_key();
}

static void hp_crystal_equip_popup_select(InGameMenu *m)
{
    m->hp_cps_count++;                          /* bl 0x3b7d0 @0x4e80a */
    if (m->hp_crystal_equip_popup_select)
        m->hp_crystal_equip_popup_select();
}

static void hp_crystal_extract_select(InGameMenu *m)
{
    m->hp_cxs_count++;                          /* bl 0x3b754 @0x4e816 */
    if (m->hp_crystal_extract_select)
        m->hp_crystal_extract_select();
}

static void hp_draw_item_select_popup(InGameMenu *m, int base)
{
    m->hp_dis_count++;                          /* bl 0x4221c @0x4e546 */
    m->hp_dis_arg = base;
    if (m->hp_draw_item_select_popup)
        m->hp_draw_item_select_popup(base);
}

static void hp_draw_cancel_button(InGameMenu *m)
{
    m->hp_dcb_count++;                          /* bl 0x70bdc @0x4e54a */
    if (m->hp_draw_cancel_button)
        m->hp_draw_cancel_button();
}

static void hp_item_select_popup_touch(InGameMenu *m)
{
    m->hp_ist_count++;                          /* bl 0x3dc50 @0x4e54e */
    if (m->hp_item_select_popup_touch)
        m->hp_item_select_popup_touch();
}

static void hp_item_select_popup_key(InGameMenu *m)
{
    m->hp_isk_count++;                          /* bl 0x3db30 @0x4e552 */
    if (m->hp_item_select_popup_key)
        m->hp_item_select_popup_key();
}

static int hp_get_item_select_index(InGameMenu *m)
{
    m->hp_gis_count++;                          /* bl 0x38324 @0x4e566 */
    if (m->hp_get_item_select_index)
        return m->hp_get_item_select_index();
    return 0;
}

static void hp_free_tmp_item_inven(InGameMenu *m)
{
    m->hp_fti_count++;                          /* bl 0x738dc @0x4e572 */
    if (m->hp_free_tmp_item_inven)
        m->hp_free_tmp_item_inven();
}

static int hp_get_main_inven_item_index(InGameMenu *m)
{
    m->hp_gmi_count++;                          /* bl 0x38334 @0x4e582 */
    if (m->hp_get_main_inven_item_index)
        return m->hp_get_main_inven_item_index();
    return 0;
}

static int hp_get_crystal_socket_count(InGameMenu *m, uintptr_t rec)
{
    m->hp_gcs_count++;                          /* bl 0x7436c @0x4e590 */
    if (m->hp_get_crystal_socket_count)
        return m->hp_get_crystal_socket_count(rec);
    return 0;
}

static int hp_check_full_inven(InGameMenu *m, int a1, int cnt)
{
    m->hp_cfi_count++;                          /* bl 0x75074 @0x4e59c */
    if (m->hp_check_full_inven)
        return m->hp_check_full_inven(a1, cnt);
    return 0;
}

static void hp_share_save_data(InGameMenu *m)
{
    m->hp_ssd_count++;                          /* bl 0x5cf18 @0x4e61e */
    if (m->hp_share_save_data)
        m->hp_share_save_data();
}

static void hp_save_gem_data(InGameMenu *m, int gems)
{
    m->hp_sgd_count++;                          /* bl 0x5cf0c @0x4e624 */
    m->hp_sgd_arg = gems;
    if (m->hp_save_gem_data)
        m->hp_save_gem_data(gems);
}

/* word (i16 id en la mitad baja) apuntada por *(int*)0x10ea58. En el asm
 * es ldr [r3] directo tras el ldr del slot; el port la toma del inyectable
 * work_mem (mismo record; NULL -> 0 con AVISO, el slot es siempre valido
 * en el original). */
static int hp_work_word(const InGameMenu *m)
{
    if (m->work_mem == NULL)
        return 0;                               /* AVISO: slot siempre valido */
    return (int)((uint32_t)m->work_mem[0] | ((uint32_t)m->work_mem[1] << 8) |
                 ((uint32_t)m->work_mem[2] << 16) |
                 ((uint32_t)m->work_mem[3] << 24));
}

/* handleItemInvenPopup @0x4e4ac (ELF 0x3e4ac). Dispatch de popups del
 * menu in-game por type (param_1); r4 = ancla GOT 0x89eb4 (word(ELF
 * 0x3e780) + 0x4e4b6 @0x4e4ae..b4). param_1/param_2 se apilan en el push
 * @0x4e4ac ([sp] = local_20 = r0, [sp,#4] = local_1c = r1) y algunos
 * caminos los reescriben antes del pop (epilogo @0x4e820).
 *
 * Jumptable case_uhi @0x7e9a4: bl @0x4e4ba, lr = 0x4e4be, 29 entradas
 * u16 @ELF 0x3e4be; target = 0x4e4bf + e*2:
 *   0 -> 0x4e4f8 (itemInven touch+key)   4 -> 0x4e66e (question popup)
 *   5 -> 0x4e5d2 (making item)           0xa -> 0x4e5d8 (leftRight)
 *   0xc -> 0x4e510 (deleteMulti)         0xd -> 0x4e502 (quickSlot)
 *   0x10 -> 0x4e51e (crystalEqupInven)   0x11/0x12 -> 0x4e52c (itemSelect)
 *   0x1b/0x1c -> 0x4e5e6 (question + gems)
 *   resto -> 0x4e81c (drawBasePopup); type > 0x1c tambien (cmp/bhi
 *   @0x4e4b4..b8).
 * Retorno CONCAT44(local_1c, local_20): r1:r0. */
uint64_t ingamemenu_handle_item_inven_popup(InGameMenu *m, int type,
                                            int param2)
{
    int local_20 = type;                    /* push {r0,...} @0x4e4ac */
    int local_1c = param2;                  /* push {...,r1,...} @0x4e4ac */
    int r0, w;

    if ((unsigned)type > 0x1c) {            /* cmp r0,#0x1c; bhi @0x4e4b4 */
        hp_draw_base_popup(m);              /* bl 0x3b2d8 @0x4e81c */
        goto fin;
    }

    switch (type) {
    case 0:                                 /* -> 0x4e4f8 */
        m->hp_iit_count++;                  /* bl 0x45d14 @0x4e4f8 */
        ingamemenu_item_inven_touch(m);
        m->hp_iik_count++;                  /* bl 0x4543c @0x4e4fc */
        ingamemenu_item_inven_key(m);
        break;                              /* b 0x4e820 @0x4e500 */

    case 4:                                 /* -> 0x4e66e */
        hp_draw_question_popup(m);          /* bl 0x37ab0 @0x4e66e */
        hp_question_popup_touch(m);         /* bl 0x37b84 @0x4e672 */
        r0 = hp_question_popup_key(m);      /* bl 0x3b1f8 @0x4e676 */
        if (r0 == 0)                        /* cmp/bne @0x4e67a */
            break;                          /* b 0x4e820 */
        if ((int8_t)m->g_10ede0 != 0)       /* ldrb+lsls/asrs @0x4e680..8a */
            break;                          /* b 0x4e820 */
        r0 = hp_get_selected_button_type(m); /* bl 0x39b8c @0x4e68e */
        if (r0 == 3) {                      /* cmp #3 beq @0x4e692..6f2 */
            int step;
            step = hp_get_popup_next_step_type(m); /* bl 0x377e8 @0x4e6f2 */
            if ((unsigned)step > 8)         /* cmp #8; bhi @0x4e6f6..fa */
                break;                      /* b 0x4e820 */
            switch (step) {                 /* case_uqi tabla @ELF 0x3e700;
                                             * target = 0x4e700 + e*2 */
            case 0:                         /* e=0x26 -> 0x4e74c */
                w = hp_work_word(m);        /* ldr [r3] @0x4e750 */
                if (w == 0)                 /* cmp/beq @0x4e752..4 */
                    break;
                {                           /* ldrsh @0x4e756..58 */
                    int id = (int16_t)(uint16_t)w;
                    uintptr_t unit = 0;
                    if (m->unit_index_11181c != NULL)   /* ldr 0x89318 */
                        unit = (uintptr_t)*(void *const *)
                               m->unit_index_11181c; /* ldr r1,[r3] @0x4e762 */
                    r0 = hp_use_item(m, id, unit, -1); /* bl 0x73150;
                                                        * r2 = -1 rsbs
                                                        * @0x4e75e..64 */
                }
                if (r0 != 0)                /* cmp/bne @0x4e76a */
                    break;                  /* b 0x4e820 */
                local_20 = -1;              /* str r4(-1),[sp] @0x4e772 */
                local_1c = 1;               /* str r3(1),[sp,#4] @0x4e772 */
                do_set_popup_info(m, 0, -1, /* pool 0x3e7dc+pc @0x4e76e..74 */
                                  (const char *)(uintptr_t)
                                  INGAMEMENU_STR_KEY_1994,
                                  (int)0xf03300, /* pool 0x3e7e0 @0x4e77a */
                                  -1, 1);
                break;
            case 4:                         /* e=0x05 -> 0x4e70a */
                call_set_popup_type(m, 5);  /* movs r0,#5; bl 0x39e14 */
                hp_set_processing_type(m, 1);   /* movs r0,#1 @0x4e710 */
                hp_set_processing_counter(m, 0); /* movs r0,#0 @0x4e720 */
                break;                      /* b 0x4e820 @0x4e726 */
            case 5:                         /* e=0x0a -> 0x4e714 */
                call_set_popup_type(m, 5);  /* @0x4e714..16 */
                hp_set_processing_type(m, 2);   /* movs r0,#2 @0x4e718 */
                hp_set_processing_counter(m, 0);
                break;
            case 6:                         /* e=0x14 -> 0x4e728 */
                call_set_popup_type(m, 5);  /* @0x4e728..2a */
                hp_set_processing_type(m, 3);   /* movs r0,#3 @0x4e72e */
                hp_set_processing_counter(m, 0);
                break;
            case 7:                         /* e=0x19 -> 0x4e732 */
                call_set_popup_type(m, 5);  /* @0x4e732..34 */
                hp_set_processing_type(m, 4);   /* movs r0,#4 @0x4e738 */
                hp_set_processing_counter(m, 0);
                break;
            case 8:                         /* e=0x1e -> 0x4e73c */
                w = hp_work_word(m);        /* ldr [r3] @0x4e740 */
                if (w == 0)                 /* cmp/beq @0x4e742..4 */
                    break;
                hp_put_package_item_to_inven(m, w); /* bl 0x769dc */
                break;                      /* b 0x4e820 @0x4e74a */
            default:                        /* 1..3 -> 0x4e821 = epilogo
                                             * (e=0x90; el original salta al
                                             * final sin efecto) */
                break;
            }
            break;                          /* switchD @0x4e6fc */
        }
        if (r0 == 0x11) {                   /* cmp/bne @0x4e696..7e4 */
            int id, tb;
            w = hp_work_word(m);            /* ldr [r3] @0x4e7e8 */
            if (w == 0)                     /* cmp/beq @0x4e7ea..c */
                break;
            id = (int16_t)(uint16_t)w;      /* ldrsh @0x4e7f0..2 */
            if (m->item_data_eeaf0 == NULL)
                tb = 0;                     /* AVISO: slot siempre valido */
            else
                tb = m->item_data_eeaf0[id * 9]; /* lsls#3/adds/ldrb
                                                  * @0x4e7f4..fa */
            if ((int8_t)tb == 0x12) {       /* lsls/asrs/cmp @0x4e7fc..802 */
                hp_crystal_equip_popup_select(m); /* bl 0x3b7d0 @0x4e80a */
            } else if ((int8_t)tb == 0x1e && id == 0x315) { /* cmp 0x1e/
                             * bne 0x4e806 + pool 0x3e82c = 0x315 cmp
                             * @0x4e804..812 */
                hp_crystal_extract_select(m);     /* bl 0x3b754 @0x4e816 */
            }
            break;                          /* b 0x4e820 @0x4e80e/1a */
        }
        if (r0 != 1)                        /* cmp #1 bne @0x4e69c..a0 */
            break;                          /* b 0x4e820 */
        {                                   /* camino case 1 @0x4e6a2 */
            int id, sort;
            w = hp_work_word(m);            /* ldr [r3] @0x4e6a6 */
            id = (int16_t)(uint16_t)w;      /* ldrsh @0x4e6aa */
            r0 = hp_get_item_inven_type(m, id); /* bl 0x72930 @0x4e6ae */
            if (r0 == 0) {                  /* cmp/bne @0x4e6b2 */
                r0 = hp_get_sort_index(m, (int8_t)m->g_10ea51);
                                            /* ldrsb @0x4e6b6..be; bl 0x730d4 */
                sort = (int8_t)(uint8_t)r0; /* lsls/lsrs/asrs 0x18
                                             * @0x4e6c2..d0 */
            } else {
                sort = (int8_t)m->g_10ea50; /* ldrb @0x4e6c8..cc */
            }
            r0 = hp_remove_item(m, id, 1, sort); /* bl 0x72f88 @0x4e6d6;
                                                  * r1 = 1 movs @0x4e6d4 */
            if (r0 == 0)                    /* cmp/bne @0x4e6da */
                break;                      /* b 0x4e820 */
            local_20 = -1;                  /* str r1(-1),[sp] @0x4e6ea */
            local_1c = 1;                   /* str r3(1),[sp,#4] @0x4e6ec */
            do_set_popup_info(m, 0, -1,     /* pool 0x3e7d4+pc @0x4e6e0..e6 */
                              (const char *)(uintptr_t)
                              INGAMEMENU_STR_KEY_1911,
                              (int)0xfff9d7, /* pool 0x3e79c @0x4e638 */
                              -1, 1);
        }
        break;

    case 5:                                 /* -> 0x4e5d2 */
        hp_draw_making_item_popup(m);       /* bl 0x3ba70 */
        break;                              /* b 0x4e820 @0x4e5d6 */

    case 0xa:                               /* -> 0x4e5d8 */
        hp_draw_left_right_question_popup(m);   /* bl 0x37f50 */
        hp_left_right_question_popup_touch(m);  /* bl 0x3af78 */
        hp_left_right_question_popup_key(m);    /* bl 0x3b050 */
        break;                              /* b 0x4e820 @0x4e5e4 */

    case 0xc:                               /* -> 0x4e510 */
        hp_draw_delete_multi_item_popup(m); /* bl 0x38ad8 */
        hp_delete_multi_item_popup_touch(m);    /* bl 0x3c770 */
        hp_delete_multi_item_popup_key(m);  /* bl 0x3c5e0 */
        break;                              /* b 0x4e820 @0x4e51c */

    case 0xd:                               /* -> 0x4e502 */
        hp_draw_quick_slot_popup(m);        /* bl 0x4e324 */
        hp_quick_slot_popup_touch(m);       /* bl 0x3aa58 */
        hp_quick_slot_popup_key(m);         /* bl 0x3a874 */
        break;                              /* b 0x4e820 @0x4e50e */

    case 0x10:                              /* -> 0x4e51e */
        hp_draw_crystal_equp_inven_question_popup(m); /* bl 0x38078 */
        hp_crystal_equp_inven_question_popup_touch(m); /* bl 0x3ad0c */
        hp_crystal_equp_inven_question_popup_key(m);   /* bl 0x3ae4c */
        break;                              /* b 0x4e820 @0x4e52a */

    case 0x11:                              /* -> 0x4e52c */
    case 0x12:
        {                                   /* @0x4e52c..e5c0 */
            int base, spc4, color;
            const char *str;
            if (type == 0x11 &&             /* cmp r6,#0x11 @0x4e52c */
                (int8_t)m->g_10ea92 == 1) { /* ldrb+sext cmp #1 @0x4e530..3c */
                base = 0x11e872;            /* ldr pool 0x3e788 @0x4e53e
                                             * (slot 0x795c0) */
            } else {
                base = 0x123b4a;            /* ldr pool 0x3e78c @0x4e542
                                             * (slot 0x792e8) */
            }
            hp_draw_item_select_popup(m, base); /* ldr [r4,r3]; bl 0x4221c
                                                 * @0x4e544..6 */
            hp_draw_cancel_button(m);       /* bl 0x70bdc @0x4e54a */
            hp_item_select_popup_touch(m);  /* bl 0x3dc50 @0x4e54e */
            hp_item_select_popup_key(m);    /* bl 0x3db30 @0x4e552 */
            if ((int8_t)m->g_11c941 <= 0)   /* ldrb+sext cmp/bgt @0x4e556..64 */
                break;                      /* b 0x4e820 @0x4e564 */
            r0 = hp_get_item_select_index(m);   /* bl 0x38324 @0x4e566 */
            if (r0 < 0)                     /* cmp/bge @0x4e56a..e */
                break;
            hp_free_tmp_item_inven(m);      /* bl 0x738dc @0x4e572 */
            if (type == 0x11) {             /* cmp/bne @0x4e578..82 */
                str = (const char *)(uintptr_t)INGAMEMENU_STR_KEY_1905;
                spc4 = 4;                   /* 0x4e5a8: movs r3,#4 */
                color = (int)0xfff9d7;      /* pool 0x3e79c @0x4e5ae */
            } else {                        /* @0x4e582..5c2 */
                int rec, cnt;
                r0 = hp_get_main_inven_item_index(m); /* bl 0x38334 */
                rec = r0 * 0x6a + 0x123b4a; /* muls/adds @0x4e586..8e */
                r0 = hp_get_crystal_socket_count(m, (uintptr_t)rec);
                                            /* bl 0x7436c @0x4e590 */
                cnt = (int16_t)(uint16_t)r0;    /* lsls/asrs 0x10 @0x4e594..8 */
                r0 = hp_check_full_inven(m, 0xa1 << 2, cnt);
                                            /* movs 0xa1; lsls #2 = 0x284;
                                             * bl 0x75074 @0x4e596..9c */
                if (r0 != 2) {              /* cmp/bne @0x4e5a0..c2 */
                    str = (const char *)(uintptr_t)INGAMEMENU_STR_KEY_2003;
                    spc4 = 1;               /* movs r3,#1 @0x4e5c4 */
                    color = (int)0xf03300;  /* pool 0x3e7e0 @0x4e77a */
                } else {
                    str = (const char *)(uintptr_t)INGAMEMENU_STR_KEY_1907;
                    spc4 = 4;               /* 0x4e5a4..aa */
                    color = (int)0xfff9d7;  /* pool 0x3e79c @0x4e5ae */
                }
            }
            local_20 = -1;                  /* str r5(-1),[sp] @0x4e5b2/c6 */
            local_1c = spc4;                /* str r3,[sp,#4] @0x4e5aa/ca */
            do_set_popup_info(m, 0, -1, str, color, -1, spc4);
                                            /* bl 0x3b334 @0x4e5b4/63a */
            m->g_10ede0 = 0;                /* movs r2,#0; strb @0x4e5b8..be */
        }
        break;                              /* b 0x4e820 @0x4e5c0 */

    case 0x1b:                              /* -> 0x4e5e6 */
    case 0x1c:
        hp_draw_question_popup(m);          /* bl 0x37ab0 @0x4e5e6 */
        hp_question_popup_touch(m);         /* bl 0x37b84 @0x4e5ea */
        r0 = hp_question_popup_key(m);      /* bl 0x3b1f8 @0x4e5ee */
        if (r0 == 0)                        /* cmp/bne @0x4e5f2 */
            break;                          /* b 0x4e820 */
        if ((int8_t)m->g_10ede0 != 0)       /* ldrsb @0x4e5f8..602 */
            break;
        if (type == 0x1b) {                 /* cmp r6,#0x1b @0x4e606..8 */
            m->g_110ae8 += -9;              /* ldr/subs/str @0x4e60a..12 */
            m->g_123b48 = (uint8_t)(m->g_123b48 + 0x10);
                                            /* ldrb/adds/strb @0x4e614..1c */
            hp_share_save_data(m);          /* bl 0x5cf18 @0x4e61e */
            hp_save_gem_data(m, m->g_110ae8); /* ldr r0,[r5]; bl 0x5cf0c
                                               * @0x4e622..4 */
            local_20 = -1;                  /* str r1(-1),[sp] @0x4e632 */
            local_1c = 1;                   /* str r3(1),[sp,#4] @0x4e634 */
            do_set_popup_info(m, 0, -1,     /* pool 0x3e7b0+pc @0x4e628..30 */
                              (const char *)(uintptr_t)
                              INGAMEMENU_STR_KEY_2019,
                              (int)0xfff9d7, /* pool 0x3e79c @0x4e638 */
                              -1, 1);
        } else {                            /* 0x1c @0x4e640..66c */
            m->g_7cdb8 = (uint8_t)m->g_106758;
                                            /* ldr/ldr/strb @0x4e640..4c */
            m->g_7cdb9 = m->in_game_status; /* ldrb/strb @0x4e64e..58 */
            m->pending_play_status = 4;     /* movs r0,#4; bl 0x32850
                                             * @0x4e64a..5a */
            ingamemenu_change(m, 0x22, 1);  /* movs 0x22/1; bl 0x3cbb0
                                             * @0x4e65e..66 */
            m->s2_10e988_0 = 1;             /* ldr 0x89740; movs r2,#1;
                                             * strb @0x4e666..5be */
        }
        break;
    }

fin:
    m->hp_ret_lo = local_20;                /* pop r0 @0x4e820 */
    m->hp_ret_hi = local_1c;                /* pop r1 @0x4e820 */
    return ((uint64_t)(uint32_t)local_1c << 32) | (uint32_t)local_20;
}
