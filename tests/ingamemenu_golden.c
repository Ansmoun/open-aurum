/* Golden de ingamemenu.c (changeInGameMenu @0x3cbb0 + helpers UI).
 * Driver: el test python le pasa (state, init, inyectables, S1 hex) y
 * compara el estado completo de la struct contra un espejo independiente
 * calculado desde el ELF original (jumptable + semantica por caso).
 *
 * Uso:
 *   ingm <state> <init> <d0> <d1> <d2> <d3> <d4> <d5> <d6> <d7> <d8>
 *        <d9> <s1hex|->
 *
 * Modo unidad 2 (inGameMenuCharInfoKey @0x40738):
 *   ingm key <bkey> <kc> <a3e> <e98b> <tab> <c59c> <c596> <c590> <c58a>
 *            <c586> <c584> <c582> <c580> <pts> <status>
 *
 *   bkey/kc: contenidos de **(0x1066f8) y **(0x1066f4).
 *   a3e/e98b/tab: globals 0x10ea3e / 0x10e98b / 0x10ea3f.
 *   c59c..c580: stats u16 0x11c59c/596/590/58a/586/584/582/580.
 *   pts: *(int*)(lider+0xc0); lider simulado en buffer propio.
 *   status: inGameStatus 0x10ea41 inicial (para el swap del change 0x1c).
 *
 * Modo unidad 3 (inGameMenuCharInfoTouch @0x40918):
 *   ingm touch <tx> <ty> <tstate> <scrwidth> <pts> <status>
 *
 *   tx/ty/tstate: struct touch *(0x1066d0) (x @+0, y @+4, byte @+0x10).
 *   scrwidth: *(0x1ec190) (default 480).
 *   pts: *(int*)(lider+0xc0); status: inGameStatus inicial.
 *
 *   d0: retval checkFreePowerDungeon @0x59fbc (hook; default 0)
 *   d1: searchItemFromInven @0x7295c: -1 = NULL; 0..0xffff = buffer con
 *       *(u16*)(ptr+2) = d1
 *   d2: i16 en heroe+0x13e (struct @0x11e872)
 *   d3: i16 en *(u16*)0x123b4a
 *   d4: contenido de la global @0x10fe24 (0x10fe1c + 8)
 *   d5: i16 de la global @0x11ebc4
 *   d6: (s8) de la global @0x11c918
 *   d7: (s8) de la global @0x11d9ef
 *   d8: (s8) de la global @0x11ccad
 *   d9: (s8) de la global @0x11c941
 *   s1hex: 0xb0 bytes hex de la struct plantilla @0xbaa1a ('-' = ceros)
 *
 * Salida: una linea con pares clave=valor (orden fijo) del estado final.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "ingamemenu.h"

static const uint8_t *g_item_ptr;
static uint8_t g_item_buf[16];
static int g_dungeon_ret;

static const uint8_t *stub_search_item(void)
{
    return g_item_ptr;
}

static int stub_dungeon(void)
{
    return g_dungeon_ret;
}

static int g_popup_seen = -1;

static void stub_popup(int type)
{
    g_popup_seen = type;
}

static unsigned char g_hero[0x140];
static unsigned char g_rec[16];
static unsigned char g_s1[INGAMEMENU_S1_LEN];

/* ---- modo unidad 2 (inGameMenuCharInfoKey @0x40738) ---- */
static unsigned char g_bkey_1066f8;
static int g_keycode_1066f4;
static unsigned char g_leader[0x100];
static const void *g_leader_slot;

/* ---- modo unidad 3 (inGameMenuCharInfoTouch @0x40918) ---- */
static unsigned char g_touch[0x20];
static unsigned char g_lm_table[0x100];

/* ---- modo unidad 4 (inGameMenuHelpKey @0x36194 / HelpTouch @0x36218) ---- */
static unsigned char g_mode_106978;

static int hexval(char c);

/* ---- modo unidad 5 (inGameMenuSelectKey @0x3b5c8 / SelectTouch @0x3b7dc) */
static int g_can_ret;
static unsigned char g_cash_buf[4];

static int stub_can_save(void)
{
    return g_can_ret;
}

static const uint8_t *stub_cash_struct(void)
{
    return g_cash_buf;
}

static void stub_craft(void)
{
}

static void stub_processing(int type)
{
    (void)type;
}

static int parse_s1hex(const char *hex)
{
    int i;

    if (strcmp(hex, "-") == 0)
        return 0;
    for (i = 0; i < INGAMEMENU_S1_LEN; i++) {
        int hi = hexval(hex[2 * i]);
        int lo = hexval(hex[2 * i + 1]);

        if (hi < 0 || lo < 0)
            return -1;
        g_s1[i] = (unsigned char)((hi << 4) | lo);
    }
    return 0;
}

/* Salida completa compartida por selkey/seltouch (mismo orden que el
 * modo main + globals y registros nuevos de la unidad 5). */
static void print_state_full(InGameMenu *m)
{
    printf("status=%d pre=%d popup=%d pp=%d pm=%d\n", m->in_game_status,
           m->in_game_pre_status, m->popup_type, m->pending_play_status,
           m->pending_game_menu_status);
    printf("a3a=%u a3b=%u a3c=%u a3d=%u a3e=%u\n", m->g_10ea3a,
           m->g_10ea3b, m->g_10ea3c, m->g_10ea3d, m->g_10ea3e);
    printf("e989=%u e98a=%u e98b=%u e999=%u\n", m->g_10e989, m->g_10e98a,
           m->g_10e98b, m->g_10e999);
    printf("e9a0=%u e9a1=%u e9a2=%u e9a3=%u\n", m->g_10e9a0, m->g_10e9a1,
           m->g_10e9a2, m->g_10e9a3);
    printf("e9d0=%u e9d1=%u e9d2=%u e9d3=%u\n", m->g_10e9d0, m->g_10e9d1,
           m->g_10e9d2, m->g_10e9d3);
    printf("ea4a=%u ea4b=%u ea4d=%u ea4e=%u ea4f=%u ea50=%u ea51=%u "
           "ea54=%u\n", m->g_10ea4a, m->g_10ea4b, m->g_10ea4d, m->g_10ea4e,
           m->g_10ea4f, m->g_10ea50, m->g_10ea51, m->g_10ea54);
    printf("c580=%u c582=%u c584=%u c586=%u c58a=%u c590=%u c596=%u "
           "c59c=%u\n", m->g_11c580, m->g_11c582, m->g_11c584, m->g_11c586,
           m->g_11c58a, m->g_11c590, m->g_11c596, m->g_11c59c);
    printf("ptr=%d eddc=%d\n", m->g_10ea58, m->g_10eddc);
    printf("box=%d,%d,%d,%d,%d,%d\n", m->box[0], m->box[1], m->box[2],
           m->box[3], m->box[4], m->box[5]);
    printf("btn=%d,%d,%d,%d,%d,%d,%d,%d,%d\n", m->btn[0], m->btn[1],
           m->btn[2], m->btn[3], m->btn[4], m->btn[5], m->btn[6], m->btn[7],
           m->btn[8]);
    printf("sel=%d binfo=%d scroll=%d\n", m->select_index,
           m->button_info_index, m->scroll_start_y2);
    printf("fdd9=%u c918=%u c941=%u c938=%d c944=%d ccad=%u ccae=%u "
           "d9ef=%u d9f0=%d ebc4=%d s2=%u\n", m->g_10fdd9, m->g_11c918,
           m->g_11c941, m->g_11c938, m->g_11c944, m->g_11ccad, m->g_11ccae,
           m->g_11d9ef, m->g_11d9f0, m->g_11ebc4, m->s2_10e988_0);
    printf("gift=%d pidx=%u phone=%u\n", m->send_gift_inven_index,
           m->send_gift_phone_idx, m->send_gift_phone);
    printf("ede0=%u edf1=%u cdb8=%u cdb9=%u a16=%d w6758=%u\n",
           m->g_10ede0, m->g_10edf1, m->g_7cdb8, m->g_7cdb9, m->g_110a16,
           (unsigned)m->g_106758);
    printf("ptype=%d crystal=%d\n", m->processing_type, m->crystal_count);
    printf("popupinfo=%d,%d,%d,%d,%d,%d,%lu\n", m->popup_info_count,
           m->popup_info_a, m->popup_info_b, m->popup_info_c,
           m->popup_info_d, m->popup_info_e,
           (unsigned long)m->popup_info_str);
}

/* ingm selkey <bkey> <kc> <a3e> <e98a> <e9d1> <ede0> <can> <cash>
 *           <status> <d0> <d1> <s1hex|-)
 *   can: retval del hook canISave @0x34614; cash: byte[0] de la struct
 *   de getCashDungeonPlayStruct @0x50d90; d0/d1: hooks de change para el
 *   caso 0x23; s1hex: struct plantilla para los casos 0x21/0x22. */
static int run_selkey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[11], i;

    if (argc != 14) {
        fprintf(stderr, "uso: %s selkey bkey kc a3e e98a e9d1 ede0 can "
                        "cash status d0 d1 s1hex\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 11; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0xff ||
        v[3] < 0 || v[3] > 0xff || v[4] < 0 || v[4] > 0xff ||
        v[5] < 0 || v[5] > 0xff || v[6] < 0 || v[6] > 0xffff ||
        v[7] < 0 || v[7] > 0xff || v[8] < 0 || v[8] > 0xff ||
        v[10] < -1 || v[10] > 0xffff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }
    if (parse_s1hex(argv[13]) != 0) {
        fprintf(stderr, "s1hex invalido\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];
    g_can_ret = v[6];
    g_cash_buf[0] = (unsigned char)v[7];
    g_item_ptr = NULL;
    if (v[10] >= 0) {
        g_item_buf[2] = (unsigned char)(v[10] & 0xff);
        g_item_buf[3] = (unsigned char)((v[10] >> 8) & 0xff);
        g_item_ptr = g_item_buf;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->can_i_save = stub_can_save;
    m->check_craft_crystal = stub_craft;
    m->get_cash_dungeon_play_struct = stub_cash_struct;
    m->set_processing_type = stub_processing;
    m->check_free_power_dungeon = stub_dungeon;
    m->search_item_from_inven = stub_search_item;
    m->s1 = g_s1;
    memset(g_hero, 0, sizeof g_hero);
    m->hero = g_hero;
    m->g_10ea3e = (uint8_t)v[2];
    m->g_10e98a = (uint8_t)v[3];
    m->g_10e9d1 = (uint8_t)v[4];
    m->g_10ede0 = (uint8_t)v[5];
    m->in_game_status = (uint8_t)v[8];
    g_dungeon_ret = v[9];

    ingamemenu_select_key(m);
    print_state_full(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm seltouch <tx> <ty> <tstate> <a3e> <e98a> <e9d1> <ede0> <edf1>
 *               <can> <cash> <a16> <s2> <w6758> <status> <d0> <d1>
 *               <s1hex|->
 *   a16: s16 @0x110a16 (rama 0x12); s2: byte[0] @0x10e988; w6758: word
 *   @0x106758 (se copia su byte bajo a 0x7cdb8 en la rama 0x21). */
static int run_seltouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[16], i;

    if (argc != 19) {
        fprintf(stderr, "uso: %s seltouch tx ty tstate a3e e98a e9d1 ede0 "
                        "edf1 can cash a16 s2 w6758 status d0 d1 s1hex\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 16; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff || v[7] < 0 || v[7] > 0xff ||
        v[8] < 0 || v[8] > 0xffff || v[9] < 0 || v[9] > 0xff ||
        v[10] < -0x8000 || v[10] > 0x7fff || v[11] < 0 || v[11] > 0xff ||
        v[12] < 0 || v[12] > 0xffff || v[13] < 0 || v[13] > 0xff ||
        v[15] < -1 || v[15] > 0xffff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }
    if (parse_s1hex(argv[18]) != 0) {
        fprintf(stderr, "s1hex invalido\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];
    g_can_ret = v[8];
    g_cash_buf[0] = (unsigned char)v[9];
    g_item_ptr = NULL;
    if (v[15] >= 0) {
        g_item_buf[2] = (unsigned char)(v[15] & 0xff);
        g_item_buf[3] = (unsigned char)((v[15] >> 8) & 0xff);
        g_item_ptr = g_item_buf;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->can_i_save = stub_can_save;
    m->check_craft_crystal = stub_craft;
    m->get_cash_dungeon_play_struct = stub_cash_struct;
    m->set_processing_type = stub_processing;
    m->check_free_power_dungeon = stub_dungeon;
    m->search_item_from_inven = stub_search_item;
    m->s1 = g_s1;
    memset(g_hero, 0, sizeof g_hero);
    m->hero = g_hero;
    m->g_10ea3e = (uint8_t)v[3];
    m->g_10e98a = (uint8_t)v[4];
    m->g_10e9d1 = (uint8_t)v[5];
    m->g_10ede0 = (uint8_t)v[6];
    m->g_10edf1 = (uint8_t)v[7];
    m->g_110a16 = (int16_t)v[10];
    m->s2_10e988_0 = (uint8_t)v[11];
    m->g_106758 = (uint32_t)v[12];
    m->in_game_status = (uint8_t)v[13];
    g_dungeon_ret = v[14];

    ingamemenu_select_touch(m);
    print_state_full(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm lmkey <bkey> <kc> <cur> <tbl>
 *   cur: cursor compartido 0x10ea3d (Help/LostMemory); tbl: valor de
 *   TODA la tabla .bss 0x110c50 (el original solo lee tabla[(s8)cur]). */
static int run_lmkey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[4], i;

    if (argc != 6) {
        fprintf(stderr, "uso: %s lmkey bkey kc cur tbl\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 4; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0x7f ||
        v[3] < 0 || v[3] > 0xff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];
    memset(g_lm_table, 0, sizeof g_lm_table);
    memset(g_lm_table, (unsigned char)v[3], sizeof g_lm_table);

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->g_10ea3d = (uint8_t)v[2];
    m->g_110c50 = g_lm_table;

    ingamemenu_lostmemory_key(m);
    print_state_full(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm lmtouch <tx> <ty> <tstate> <cur> <a3e> <edf1> <w6424>
 *   w6424: word .bss 0x1d6424 (x0 de la caja de cierre = w6424-0x28). */
static int run_lmtouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[7], i;

    if (argc != 9) {
        fprintf(stderr, "uso: %s lmtouch tx ty tstate cur a3e edf1 w6424\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 7; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xffff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->g_10ea3d = (uint8_t)v[3];
    m->g_10ea3e = (uint8_t)v[4];
    m->g_10edf1 = (uint8_t)v[5];
    m->g_1d6424 = v[6];

    ingamemenu_lostmemory_touch(m);
    print_state_full(m);
    ingamemenu_free(m);
    return 0;
}

static int run_touch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[6], i;

    if (argc != 8) {
        fprintf(stderr, "uso: %s touch tx ty tstate scrwidth pts status\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 6; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    memset(g_leader, 0, sizeof g_leader);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];
    g_leader_slot = g_leader;
    *(int *)(g_leader + 0xc0) = v[4];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->unit_index_11181c = &g_leader_slot;
    m->scrwidth = v[3];
    m->in_game_status = (uint8_t)v[5];

    ingamemenu_charinfo_touch(m);

    printf("play=%d,%d,%d\n", m->play_count, m->last_play_id,
           m->last_play_flag);
    printf("pre=%d status=%d popup_type=%d eddc=%d a3e=%u\n",
           m->in_game_pre_status, m->in_game_status, m->popup_type,
           m->g_10eddc, m->g_10ea3e);
    ingamemenu_free(m);
    return 0;
}

static int run_key_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[15], i;

    if (argc != 17) {
        fprintf(stderr, "uso: %s key bkey kc a3e e98b tab c59c c596 c590 "
                        "c58a c586 c584 c582 c580 pts status\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 15; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0xff ||
        v[3] < 0 || v[3] > 0xff || v[4] < 0 || v[4] > 0xff ||
        v[5] < 0 || v[5] > 0xffff || v[6] < 0 || v[6] > 0xffff ||
        v[7] < 0 || v[7] > 0xffff || v[8] < 0 || v[8] > 0xffff ||
        v[9] < 0 || v[9] > 0xffff || v[10] < 0 || v[10] > 0xffff ||
        v[11] < 0 || v[11] > 0xffff || v[12] < 0 || v[12] > 0xffff ||
        v[14] < 0 || v[14] > 0xffff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_leader, 0, sizeof g_leader);
    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];
    g_leader_slot = g_leader;
    *(int *)(g_leader + 0xc0) = v[13];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->unit_index_11181c = &g_leader_slot;
    m->g_10ea3e = (uint8_t)v[2];
    m->g_10e98b = (uint8_t)v[3];
    m->g_10ea3f = (uint8_t)v[4];
    m->g_11c59c = (uint16_t)v[5];
    m->g_11c596 = (uint16_t)v[6];
    m->g_11c590 = (uint16_t)v[7];
    m->g_11c58a = (uint16_t)v[8];
    m->g_11c586 = (uint16_t)v[9];
    m->g_11c584 = (uint16_t)v[10];
    m->g_11c582 = (uint16_t)v[11];
    m->g_11c580 = (uint16_t)v[12];
    m->in_game_status = (uint8_t)v[14];

    ingamemenu_charinfo_key(m);

    printf("a3e=%u e98b=%u tab=%u\n", m->g_10ea3e, m->g_10e98b,
           m->g_10ea3f);
    printf("c59c=%u c596=%u c590=%u c58a=%u c586=%u c584=%u c582=%u "
           "c580=%u\n", m->g_11c59c, m->g_11c596, m->g_11c590,
           m->g_11c58a, m->g_11c586, m->g_11c584, m->g_11c582,
           m->g_11c580);
    printf("pts=%d\n", *(int *)(g_leader + 0xc0));
    printf("play=%d,%d,%d reset=%d\n", m->play_count, m->last_play_id,
           m->last_play_flag, m->reset_stat_count);
    printf("popup=%d,%d,%d,%d,%d,%d,%lu\n", m->popup_info_count,
           m->popup_info_a, m->popup_info_b, m->popup_info_c,
           m->popup_info_d, m->popup_info_e,
           (unsigned long)m->popup_info_str);
    printf("pre=%d status=%d popup_type=%d eddc=%d\n", m->in_game_pre_status,
           m->in_game_status, m->popup_type, m->g_10eddc);
    ingamemenu_free(m);
    return 0;
}

/* ingm helpkey <bkey> <kc> <cur(10ea3d)> <status>
 *   inyectables de inGameMenuHelpKey @0x36194; el cursor es el byte
 *   0x10ea3d (GOT 0x796fc) y el cierre llama change(7,0)+play(0x1c,0). */
static int run_help_key_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[4], i;

    if (argc != 6) {
        fprintf(stderr, "uso: %s helpkey bkey kc cur status\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 4; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0xff ||
        v[3] < 0 || v[3] > 0xff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->g_10ea3d = (uint8_t)v[2];
    m->in_game_status = (uint8_t)v[3];

    ingamemenu_help_key(m);

    printf("a3d=%u\n", m->g_10ea3d);
    printf("play=%d,%d,%d\n", m->play_count, m->last_play_id,
           m->last_play_flag);
    printf("pre=%d status=%d popup_type=%d eddc=%d\n", m->in_game_pre_status,
           m->in_game_status, m->popup_type, m->g_10eddc);
    ingamemenu_free(m);
    return 0;
}

/* ingm helptouch <tx> <ty> <tstate> <cur> <mode(106978)> <scrw>
 *   inyectables de inGameMenuHelpTouch @0x36218; CX/CY fijos por el
 *   driver (480/320 como SCRWIDTH por defecto del binario); SCRWIDTH
 *   parametrizable para la caja 3. */
static int run_help_touch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[6], i;

    if (argc != 8) {
        fprintf(stderr, "uso: %s helptouch tx ty tstate cur mode scrw\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 6; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xffff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];
    g_mode_106978 = (unsigned char)v[4];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->mode_106978 = &g_mode_106978;
    m->g_10ea3d = (uint8_t)v[3];
    m->scrwidth = v[5];

    ingamemenu_help_touch(m);

    printf("a3d=%u\n", m->g_10ea3d);
    printf("play=%d,%d,%d\n", m->play_count, m->last_play_id,
           m->last_play_flag);
    printf("pre=%d status=%d popup_type=%d eddc=%d\n", m->in_game_pre_status,
           m->in_game_status, m->popup_type, m->g_10eddc);
    ingamemenu_free(m);
    return 0;
}

static int hexval(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

/* Salida de sskey/sstouch: print_state_full + registro de play (el key
 * llama a play 1-2 veces; el touch no) + globals nuevas de la unidad 7. */
static void print_state_ss(InGameMenu *m)
{
    print_state_full(m);
    printf("plays=%d,%d,%d\n", m->play_count, m->last_play_id,
           m->last_play_flag);
    printf("eb0c=%u tflag=%u tkey=%d\n", m->g_10eb0c, m->g_1066b4,
           m->touch_key_word);
}

/* Salida de lgkey/lgtouch: print_state_ss + globals nuevas de la unidad
 * 8 (slot 0x110a20 y tabla 0x110a22 con sus 3 primeros s16 visibles). */
static int16_t g_lg_slots[0x100];

static void print_state_lg(InGameMenu *m)
{
    print_state_ss(m);
    printf("a8=%u f0=%d f1=%d f2=%d lt=%d\n", m->g_110a20,
           g_lg_slots[0x80], g_lg_slots[0x81], g_lg_slots[0x82],
           m->load_type);
}

/* ingm sskey <bkey> <kc> <sel> <ede0> <can>
 *   sel: select index 0x10ea98 (getSelectIndex @0x28d80); can: retval
 *   del hook canISave @0x34614. */
static int run_sskey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[5], i;

    if (argc != 7) {
        fprintf(stderr, "uso: %s sskey bkey kc sel ede0 can\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 5; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < -0x8000 || v[2] > 0x7fff ||
        v[3] < 0 || v[3] > 0xff || v[4] < 0 || v[4] > 0xff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];
    g_can_ret = v[4];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->can_i_save = stub_can_save;
    m->select_index = v[2];
    m->g_10ede0 = (uint8_t)v[3];

    ingamemenu_setsystem_key(m);
    print_state_ss(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm sstouch <tx> <ty> <tstate> <sel> <ede0> <edf1> <tflag> <tkey>
 *              <b0> <b1> <b3> <b4> <b8>
 *   tflag/tkey: estado previo de pressTouchKeyEvent @0x22f88 (flag
 *   0x1066b4 / palabra 0x10edf1); b0/b1/b3/b4/b8: btn[] de
 *   getButtonUIInfo @0x28d64 (w, h, x, y, stride; el resto a 0). */
static int run_sstouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[13], i;

    if (argc != 15) {
        fprintf(stderr, "uso: %s sstouch tx ty tstate sel ede0 edf1 tflag "
                        "tkey b0 b1 b3 b4 b8\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 13; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < -0x8000 || v[3] > 0x7fff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff || v[7] < -0x8000 || v[7] > 0x7fff ||
        v[8] < -0x8000 || v[8] > 0x7fff || v[9] < -0x8000 ||
        v[9] > 0x7fff || v[10] < -0x8000 || v[10] > 0x7fff ||
        v[11] < -0x8000 || v[11] > 0x7fff || v[12] < -0x8000 ||
        v[12] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->select_index = v[3];
    m->g_10ede0 = (uint8_t)v[4];
    m->g_10edf1 = (uint8_t)v[5];
    m->g_1066b4 = (uint8_t)v[6];
    m->touch_key_word = v[7];
    m->btn[0] = v[8];
    m->btn[1] = v[9];
    m->btn[3] = v[10];
    m->btn[4] = v[11];
    m->btn[8] = v[12];

    ingamemenu_setsystem_touch(m);
    print_state_ss(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm lgkey <bkey> <kc> <cur> <ede0> <f0> <f1> <f2>
 *   cur: cursor 0x10edf1 inicial (0..255); f0/f1/f2: *(s16*)0x110a22 +
 *   i (flags por slot; el resto de la tabla a 0). */
static int run_lgkey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[7], i;

    if (argc != 9) {
        fprintf(stderr, "uso: %s lgkey bkey kc cur ede0 f0 f1 f2\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 7; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0xff ||
        v[3] < 0 || v[3] > 0xff || v[4] < -0x8000 || v[4] > 0x7fff ||
        v[5] < -0x8000 || v[5] > 0x7fff || v[6] < -0x8000 ||
        v[6] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];
    memset(g_lg_slots, 0, sizeof g_lg_slots);
    g_lg_slots[0x80] = (int16_t)v[4];
    g_lg_slots[0x81] = (int16_t)v[5];
    g_lg_slots[0x82] = (int16_t)v[6];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->g_10edf1 = (uint8_t)v[2];
    m->g_10ede0 = (uint8_t)v[3];
    m->g_110a20 = 0;
    m->g_110a22 = &g_lg_slots[0x80];

    ingamemenu_loadgame_key(m);
    print_state_lg(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm lgtouch <tx> <ty> <tstate> <cur> <ede0> <f0> <f1> <f2>
 *   pantalla fija del original: 0x1ec188 = 480, 0x1ec184 = 320,
 *   0x1ec190 = 480 (Cajas: x0 = 480-0xa0, filas y0 = 320-0x71 + 0x54*i,
 *   0x140 x 0x50; cierre 480-0x1f, [sp,0x10] = 0, 0x1f x 0x1f). */
static int run_lgtouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[8], i;

    if (argc != 10) {
        fprintf(stderr, "uso: %s lgtouch tx ty tstate cur ede0 f0 f1 f2\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 8; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < -0x8000 || v[5] > 0x7fff ||
        v[6] < -0x8000 || v[6] > 0x7fff || v[7] < -0x8000 ||
        v[7] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];
    memset(g_lg_slots, 0, sizeof g_lg_slots);
    g_lg_slots[0x80] = (int16_t)v[5];
    g_lg_slots[0x81] = (int16_t)v[6];
    g_lg_slots[0x82] = (int16_t)v[7];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->g_10edf1 = (uint8_t)v[3];
    m->g_10ede0 = (uint8_t)v[4];
    m->g_110a20 = 0;
    m->g_110a22 = &g_lg_slots[0x80];
    m->screen_a = 480;
    m->screen_b = 320;
    m->scrwidth = 480;

    ingamemenu_loadgame_touch(m);
    print_state_lg(m);
    ingamemenu_free(m);
    return 0;
}

/* ---- unidad 9 (inGameMenuSkillTreeKey @0x351fc / SkillTreeTouch
 * @0x35ab0): tabla de bytes 0x11bc09 modelada con g_st_tab[0x100] llena
 * del valor inyectado v (cualquier indice (s8) lee v), gate 0x10ea39 y
 * selectBlade 0x7d808; hooks buttonInfoWindowKey @0x350f4 y
 * buttonInfoWindowTouch2 @0x35924 registrados con contadores. */
static unsigned char g_st_tab[0x100];
static int g_biwk_count;
static int g_biwt2_count, g_biwt2_x, g_biwt2_y;

static void stub_biwindow_key(void)
{
    g_biwk_count++;
}

static void stub_biwindow_touch2(int x, int y)
{
    g_biwt2_count++;
    g_biwt2_x = x;
    g_biwt2_y = y;
}

static void print_state_st(InGameMenu *m)
{
    print_state_ss(m);
    printf("a39=%u b808=%u biwk=%d biwt2=%d,%d,%d\n", m->g_10ea39,
           m->g_7d808, g_biwk_count, g_biwt2_count, g_biwt2_x, g_biwt2_y);
}

/* ingm stkey <bkey> <kc> <tab> <cur> <eddc> <a39> <v>
 *   tab: 0x10e9d3; cur: 0x10ea3e; eddc: 0x10eddc; a39: gate 0x10ea39;
 *   v: valor inyectado en TODA la tabla 0x11bc09 (-0x80..0xff). */
static int run_stkey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[7], i;

    if (argc != 9) {
        fprintf(stderr, "uso: %s stkey bkey kc tab cur eddc a39 v\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 7; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0xff ||
        v[3] < 0 || v[3] > 0xff || v[4] < 0 || v[4] > 0xff ||
        v[5] < 0 || v[5] > 0xff || v[6] < -0x80 || v[6] > 0xff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];
    memset(g_st_tab, (unsigned char)v[6], sizeof g_st_tab);

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->g_10e9d3 = (uint8_t)v[2];
    m->g_10ea3e = (uint8_t)v[3];
    m->g_10eddc = v[4];
    m->g_10ea39 = (uint8_t)v[5];
    m->g_11bc09 = &g_st_tab[0x80];
    m->button_info_window_key = stub_biwindow_key;
    m->button_info_window_touch2 = stub_biwindow_touch2;

    ingamemenu_skilltree_key(m);
    print_state_st(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm sttouch <tx> <ty> <tstate> <tab> <cur> <eddc> <a39> <v>
 *   pantalla fija del original: 0x1ec188 = 480, 0x1ec184 = 320,
 *   0x1ec190 = 480 (cierre x0 = 480-0x24, y0 = 320 - 320/2 + 4;
 *   cierre 2 y0 = 320-0x41; tabs x0 = 0x18+0x46*i). */
static int run_sttouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[8], i;

    if (argc != 10) {
        fprintf(stderr, "uso: %s sttouch tx ty tstate tab cur eddc a39 v\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 8; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff || v[7] < -0x80 || v[7] > 0xff ||
        v[0] < -0x8000 || v[0] > 0x7fff || v[1] < -0x8000 ||
        v[1] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];
    memset(g_st_tab, (unsigned char)v[7], sizeof g_st_tab);

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->g_10e9d3 = (uint8_t)v[3];
    m->g_10ea3e = (uint8_t)v[4];
    m->g_10eddc = v[5];
    m->g_10ea39 = (uint8_t)v[6];
    m->g_11bc09 = &g_st_tab[0x80];
    m->screen_a = 480;
    m->screen_b = 320;
    m->scrwidth = 480;
    m->scrheight = 320;
    m->button_info_window_key = stub_biwindow_key;
    m->button_info_window_touch2 = stub_biwindow_touch2;

    ingamemenu_skilltree_touch(m);
    print_state_st(m);
    ingamemenu_free(m);
    return 0;
}

/* ---- unidad 10 (inGameMenuItemInvenKey @0x3543c /
 * inGameMenuItemInvenTouch @0x35d14): tabla s16 modelada con g_ii_tab
 * llena del byte inyectado v (cada s16 lee (v<<8)|v, negativo si v >=
 * 0x80), count unico g_ii_cnt apuntado por los tres max-size, gate
 * 0x10ea3b, cursor 0x10ea51; hooks isPad @0x6c090 y sortAllItemInven
 * @0x65b78 con contadores. */
static int16_t g_ii_tab[0x4600];
static unsigned char g_ii_cnt;
static int g_ii_sort_count, g_ii_sort_param;
static int g_ii_pad;

static void stub_ii_sort(int p)
{
    g_ii_sort_count++;
    g_ii_sort_param = p;
}

static int stub_ii_is_pad(void)
{
    return g_ii_pad;
}

static void print_state_ii(InGameMenu *m)
{
    print_state_st(m);
    printf("sy=%d sort=%d,%d pad=%d\n", m->scroll_start_y,
           g_ii_sort_count, g_ii_sort_param, g_ii_pad);
}

/* ingm ikey <d> <w> <bkey> <kc> <cur> <gate> <cnt> <v>
 *   d: 0x10ea3a; w: dispatcher 0x10eddc; cur: 0x10ea51; gate: 0x10ea3b;
 *   cnt: byte unico de los tres max-size; v: byte llenado de la tabla
 *   s16 (item id). */
static int run_ikey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[8], i;

    if (argc != 10) {
        fprintf(stderr, "uso: %s ikey d w bkey kc cur gate cnt v\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 8; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff || v[7] < 0 || v[7] > 0xff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[2];
    g_keycode_1066f4 = v[3];
    g_ii_cnt = (unsigned char)v[6];
    memset(g_ii_tab, 0, sizeof g_ii_tab);
    {
        unsigned b = (unsigned)v[7] & 0xff;
        int16_t s = (int16_t)((unsigned short)((b << 8) | b));
        int k;
        for (k = 0; k < 0x4600; k++)
            g_ii_tab[k] = s;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->g_10ea3a = (uint8_t)v[0];
    m->g_10eddc = v[1];
    m->g_10ea51 = (uint8_t)v[4];
    m->g_10ea3b = (uint8_t)v[5];
    m->g_123b48 = &g_ii_cnt;
    m->g_122e06 = &g_ii_cnt;
    m->g_120644 = &g_ii_cnt;
    m->g_123b4a = &g_ii_tab[0x1a80];
    m->g_122e08 = &g_ii_tab[0x1a80];
    m->g_120646 = &g_ii_tab[0x1a80];
    m->button_info_window_key = stub_biwindow_key;
    m->button_info_window_touch2 = stub_biwindow_touch2;
    m->sort_all_item_inven = stub_ii_sort;
    m->is_pad = stub_ii_is_pad;

    ingamemenu_iteminven_key(m);
    print_state_ii(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm itouch <tx> <ty> <tstate> <d> <w> <cur> <gate> <cnt> <v> <pad>
 *   pantalla fija del original: 0x1ec188 = 480, 0x1ec184 = 320,
 *   0x1ec190 = 480 (cierre x0 = 480-0x24, y0 = 320 - 320/2 + 4;
 *   paginas y0 = (pad ? 320+0x78 : 0x11a) - 0x14). */
static int run_itouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[10], i;

    if (argc != 12) {
        fprintf(stderr,
                "uso: %s itouch tx ty tstate d w cur gate cnt v pad\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 10; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[3] < 0 || v[3] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff || v[7] < 0 || v[7] > 0xff ||
        v[8] < 0 || v[8] > 0xff || v[9] < 0 || v[9] > 0xff ||
        v[0] < -0x8000 || v[0] > 0x7fff || v[1] < -0x8000 ||
        v[1] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];
    g_ii_cnt = (unsigned char)v[7];
    g_ii_pad = v[9];
    memset(g_ii_tab, 0, sizeof g_ii_tab);
    {
        unsigned b = (unsigned)v[8] & 0xff;
        int16_t s = (int16_t)((unsigned short)((b << 8) | b));
        int k;
        for (k = 0; k < 0x4600; k++)
            g_ii_tab[k] = s;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->g_10ea3a = (uint8_t)v[3];
    m->g_10eddc = v[4];
    m->g_10ea51 = (uint8_t)v[5];
    m->g_10ea3b = (uint8_t)v[6];
    m->g_123b48 = &g_ii_cnt;
    m->g_122e06 = &g_ii_cnt;
    m->g_120644 = &g_ii_cnt;
    m->g_123b4a = &g_ii_tab[0x1a80];
    m->g_122e08 = &g_ii_tab[0x1a80];
    m->g_120646 = &g_ii_tab[0x1a80];
    m->screen_a = 480;
    m->screen_b = 320;
    m->scrwidth = 480;
    m->scrheight = 320;
    m->button_info_window_key = stub_biwindow_key;
    m->button_info_window_touch2 = stub_biwindow_touch2;
    m->sort_all_item_inven = stub_ii_sort;
    m->is_pad = stub_ii_is_pad;

    ingamemenu_iteminven_touch(m);
    print_state_ii(m);
    ingamemenu_free(m);
    return 0;
}

/* ---- unidad 11 (inGameMenuEquipItemKey @0x3571c /
 * inGameMenuEquipItemTouch @0x36034): tabla s16 modelada con g_eq_tab
 * llena del byte inyectado v (cada ldrsh lee (v<<8)|v, negativo si v >=
 * 0x80); cursor 0x10ea3e, store 0x10ea58, dispatcher 0x10eddc, ciclo
 * 0x10e98b; SIN gate 0x10ea3b; hook getItemList @0x643b4 con contador. */
static int16_t g_eq_tab[0x4600];
static int g_eq_gil_count, g_eq_gil_arg;

static void stub_eq_get_item_list(int n)
{
    g_eq_gil_count++;
    g_eq_gil_arg = n;
}

static void print_state_eq(InGameMenu *m)
{
    print_state_ii(m);
    printf("gil=%d,%d\n", g_eq_gil_count, g_eq_gil_arg);
}

/* ingm eqkey <bkey> <kc> <cur> <eddc> <v> <e98b>
 *   cur: 0x10ea3e; eddc: 0x10eddc; e98b: ciclo 0x10e98b; v: byte
 *   llenado de la tabla s16 (item id). */
static int run_eqkey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[6], i;

    if (argc != 8) {
        fprintf(stderr, "uso: %s eqkey bkey kc cur eddc v e98b\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 6; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0xff ||
        v[3] < 0 || v[3] > 0xff || v[4] < 0 || v[4] > 0xff ||
        v[5] < 0 || v[5] > 0xff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];
    g_eq_gil_count = 0;
    g_eq_gil_arg = -1;
    memset(g_eq_tab, 0, sizeof g_eq_tab);
    {
        unsigned b = (unsigned)v[4] & 0xff;
        int16_t s = (int16_t)((unsigned short)((b << 8) | b));
        int k;
        for (k = 0; k < 0x4600; k++)
            g_eq_tab[k] = s;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->g_10ea3e = (uint8_t)v[2];
    m->g_10eddc = v[3];
    m->g_10e98b = (uint8_t)v[5];
    m->g_11e872 = &g_eq_tab[0x1a80];
    m->button_info_window_key = stub_biwindow_key;
    m->button_info_window_touch2 = stub_biwindow_touch2;
    m->set_popup_type = stub_popup;
    m->get_item_list = stub_eq_get_item_list;

    ingamemenu_equipitem_key(m);
    print_state_eq(m);
    ingamemenu_free(m);
    return 0;
}

/* ---- unidad 12 (inGameMenuStashKey @0x3c3a4 /
 * inGameMenuStashTouch @0x3c808): doble tabla s16 (g_sq_tab llena del
 * byte v); doble cursor 0x10ea51 (tab1 inventario) / 0x10ea4d (tab2
 * stash); count unico g_ii_cnt apuntado por los tres max-size y por
 * g_11ebc2; g_dd08e (modo stash @0xdd08e); hook
 * setGameStatusGamePlaying @0x4a8c4 con contador. */
static int16_t g_sq_tab[0x4600];
static int g_sgp_count;

static void stub_sgp(void)
{
    g_sgp_count++;
}

static void print_state_sq(InGameMenu *m)
{
    print_state_ii(m);
    printf("dd08e=%u sgp=%d\n", m->g_dd08e, g_sgp_count);
}

/* ingm sqkey <bkey> <kc> <d> <cur51> <cur4d> <gate> <eddc> <cnt> <v>
 *           <dd08e>
 *   d: 0x10ea3a; cur51: 0x10ea51; cur4d: 0x10ea4d; gate: 0x10ea3b;
 *   eddc: 0x10eddc; cnt: byte unico de los tres max-size y de
 *   0x11ebc2; v: byte llenado de la tabla s16; dd08e: modo stash. */
static int run_sqkey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[10], i;

    if (argc != 12) {
        fprintf(stderr,
                "uso: %s sqkey bkey kc d cur51 cur4d gate eddc cnt v dd08e\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 10; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < 0 || v[0] > 0xff || v[2] < 0 || v[2] > 0xff ||
        v[3] < 0 || v[3] > 0xff || v[4] < 0 || v[4] > 0xff ||
        v[5] < 0 || v[5] > 0xff || v[6] < 0 || v[6] > 0xff ||
        v[7] < 0 || v[7] > 0xff || v[8] < 0 || v[8] > 0xff ||
        v[9] < 0 || v[9] > 0xff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    g_bkey_1066f8 = (unsigned char)v[0];
    g_keycode_1066f4 = v[1];
    g_ii_cnt = (unsigned char)v[7];
    g_ii_sort_count = 0;
    g_ii_sort_param = 0;
    g_biwk_count = 0;
    g_biwt2_count = 0;
    g_biwt2_x = 0;
    g_biwt2_y = 0;
    g_sgp_count = 0;
    memset(g_sq_tab, 0, sizeof g_sq_tab);
    {
        unsigned b = (unsigned)v[8] & 0xff;
        int16_t s = (int16_t)((unsigned short)((b << 8) | b));
        int k;
        for (k = 0; k < 0x4600; k++)
            g_sq_tab[k] = s;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    m->g_10ea3a = (uint8_t)v[2];
    m->g_10ea51 = (uint8_t)v[3];
    m->g_10ea4d = (uint8_t)v[4];
    m->g_10ea3b = (uint8_t)v[5];
    m->g_10eddc = v[6];
    m->g_11ebc2 = &g_ii_cnt;
    m->g_123b48 = &g_ii_cnt;
    m->g_122e06 = &g_ii_cnt;
    m->g_120644 = &g_ii_cnt;
    m->g_123b4a = &g_sq_tab[0x1a80];
    m->g_122e08 = &g_sq_tab[0x1a80];
    m->g_120646 = &g_sq_tab[0x1a80];
    m->g_11ebc4_ptr = &g_sq_tab[0x1a80];
    m->g_11ebc4 = g_sq_tab[0x1a80];
    m->g_dd08e = (uint8_t)v[9];
    m->button_info_window_key = stub_biwindow_key;
    m->button_info_window_touch2 = stub_biwindow_touch2;
    m->sort_all_item_inven = stub_ii_sort;
    m->is_pad = stub_ii_is_pad;
    m->set_game_status_game_playing = stub_sgp;

    ingamemenu_stash_key(m);
    print_state_sq(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm sqtouch <tx> <ty> <tstate> <d> <cur51> <cur4d> <gate> <eddc>
 *              <cnt> <v> <pad> <dd08e> <tc>
 *   pantalla fija del original: 0x1ec188 = 480, 0x1ec184 = 320,
 *   0x1ec190 = 480; tc: byte 0x0c del touch struct (tab inicial del
 *   rect2). */
static int run_sqtouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[13], i;

    if (argc != 15) {
        fprintf(stderr,
                "uso: %s sqtouch tx ty tstate d cur51 cur4d gate eddc cnt "
                "v pad dd08e tc\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 13; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff || v[7] < 0 || v[7] > 0xff ||
        v[8] < 0 || v[8] > 0xff || v[9] < 0 || v[9] > 0xff ||
        v[10] < 0 || v[10] > 0xff || v[11] < 0 || v[11] > 0xff ||
        v[12] < 0 || v[12] > 0xff ||
        v[0] < -0x8000 || v[0] > 0x7fff || v[1] < -0x8000 ||
        v[1] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];
    g_touch[0xc] = (unsigned char)v[12];
    g_ii_cnt = (unsigned char)v[8];
    g_ii_pad = v[10];
    g_ii_sort_count = 0;
    g_ii_sort_param = 0;
    g_biwk_count = 0;
    g_biwt2_count = 0;
    g_biwt2_x = 0;
    g_biwt2_y = 0;
    g_sgp_count = 0;
    memset(g_sq_tab, 0, sizeof g_sq_tab);
    {
        unsigned b = (unsigned)v[9] & 0xff;
        int16_t s = (int16_t)((unsigned short)((b << 8) | b));
        int k;
        for (k = 0; k < 0x4600; k++)
            g_sq_tab[k] = s;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->g_10ea3a = (uint8_t)v[3];
    m->g_10ea51 = (uint8_t)v[4];
    m->g_10ea4d = (uint8_t)v[5];
    m->g_10ea3b = (uint8_t)v[6];
    m->g_10eddc = v[7];
    m->g_11ebc2 = &g_ii_cnt;
    m->g_123b48 = &g_ii_cnt;
    m->g_122e06 = &g_ii_cnt;
    m->g_120644 = &g_ii_cnt;
    m->g_123b4a = &g_sq_tab[0x1a80];
    m->g_122e08 = &g_sq_tab[0x1a80];
    m->g_120646 = &g_sq_tab[0x1a80];
    m->g_11ebc4_ptr = &g_sq_tab[0x1a80];
    m->g_11ebc4 = g_sq_tab[0x1a80];
    m->g_dd08e = (uint8_t)v[11];
    m->screen_a = 480;
    m->screen_b = 320;
    m->scrwidth = 480;
    m->scrheight = 320;
    m->button_info_window_key = stub_biwindow_key;
    m->button_info_window_touch2 = stub_biwindow_touch2;
    m->sort_all_item_inven = stub_ii_sort;
    m->is_pad = stub_ii_is_pad;
    m->set_game_status_game_playing = stub_sgp;

    ingamemenu_stash_touch(m);
    print_state_sq(m);
    ingamemenu_free(m);
    return 0;
}

/* ingm eqtouch <tx> <ty> <tstate> <cur> <eddc> <v>
 *   pantalla fija del original: 0x1ec188 = 480, 0x1ec190 = 480
 *   (cierre x0 = 480-0x28, y0 = 0). */
static int run_eqtouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[6], i;

    if (argc != 8) {
        fprintf(stderr, "uso: %s eqtouch tx ty tstate cur eddc v\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 6; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[0] < -0x8000 || v[0] > 0x7fff || v[1] < -0x8000 ||
        v[1] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];
    g_eq_gil_count = 0;
    g_eq_gil_arg = -1;
    memset(g_eq_tab, 0, sizeof g_eq_tab);
    {
        unsigned b = (unsigned)v[5] & 0xff;
        int16_t s = (int16_t)((unsigned short)((b << 8) | b));
        int k;
        for (k = 0; k < 0x4600; k++)
            g_eq_tab[k] = s;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->g_10ea3e = (uint8_t)v[3];
    m->g_10eddc = v[4];
    m->g_11e872 = &g_eq_tab[0x1a80];
    m->screen_a = 480;
    m->screen_b = 320;
    m->scrwidth = 480;
    m->scrheight = 320;
    m->button_info_window_key = stub_biwindow_key;
    m->button_info_window_touch2 = stub_biwindow_touch2;
    m->set_popup_type = stub_popup;
    m->get_item_list = stub_eq_get_item_list;

    ingamemenu_equipitem_touch(m);
    print_state_eq(m);
    ingamemenu_free(m);
    return 0;
}

/* modo sbt (u144): setSelectedButtonType/getSelectedButtonType sobre
 * 0x10eb00 (golden: global por puntero, patron u91). */
static int run_sbt_mode(int argc, char **argv)
{
    static int g_10eb00;

    (void)argc;
    g_10eb00 = 0;
    ingamemenu_set_selected_button_type(&g_10eb00,
                                        (int)strtol(argv[2], NULL, 0));
    printf("set=%d get=%d\n", g_10eb00,
           ingamemenu_get_selected_button_type(&g_10eb00));
    return 0;
}

int main(int argc, char **argv)
{
    InGameMenu *m;
    int state, init, d[10], i;

    if (argc >= 2 && strcmp(argv[1], "sbt") == 0)
        return run_sbt_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "key") == 0)
        return run_key_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "touch") == 0)
        return run_touch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "helpkey") == 0)
        return run_help_key_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "helptouch") == 0)
        return run_help_touch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "selkey") == 0)
        return run_selkey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "lmkey") == 0)
        return run_lmkey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "lmtouch") == 0)
        return run_lmtouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "seltouch") == 0)
        return run_seltouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "sskey") == 0)
        return run_sskey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "sstouch") == 0)
        return run_sstouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "lgkey") == 0)
        return run_lgkey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "lgtouch") == 0)
        return run_lgtouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "stkey") == 0)
        return run_stkey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "sttouch") == 0)
        return run_sttouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "ikey") == 0)
        return run_ikey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "itouch") == 0)
        return run_itouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "eqkey") == 0)
        return run_eqkey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "eqtouch") == 0)
        return run_eqtouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "sqkey") == 0)
        return run_sqkey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "sqtouch") == 0)
        return run_sqtouch_mode(argc, argv);

    if (argc != 14) {
        fprintf(stderr, "uso: %s state init d0..d9 s1hex\n", argv[0]);
        return 2;
    }
    state = (int)strtol(argv[1], NULL, 0);
    init = (int)strtol(argv[2], NULL, 0);
    for (i = 0; i < 10; i++)
        d[i] = (int)strtol(argv[3 + i], NULL, 0);

    memset(g_hero, 0, sizeof g_hero);
    memset(g_rec, 0, sizeof g_rec);
    memset(g_s1, 0, sizeof g_s1);
    memset(g_item_buf, 0, sizeof g_item_buf);
    g_item_ptr = NULL;
    g_popup_seen = -1;

    if (d[0] < 0 || d[0] > 0xff || d[1] < -1 || d[1] > 0xffff ||
        d[2] < -0x8000 || d[2] > 0x7fff || d[3] < -0x8000 ||
        d[3] > 0x7fff || d[4] < 0 || d[5] < -0x8000 || d[5] > 0x7fff ||
        d[6] < -128 || d[6] > 127 || d[7] < -128 || d[7] > 127 ||
        d[8] < -128 || d[8] > 127 || d[9] < -128 || d[9] > 127) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    if (strcmp(argv[13], "-") != 0) {
        for (i = 0; i < INGAMEMENU_S1_LEN; i++) {
            int hi = hexval(argv[13][2 * i]);
            int lo = hexval(argv[13][2 * i + 1]);
            if (hi < 0 || lo < 0) {
                fprintf(stderr, "s1hex invalido\n");
                return 2;
            }
            g_s1[i] = (unsigned char)((hi << 4) | lo);
        }
    }
    g_hero[0x13e] = (unsigned char)(d[2] & 0xff);
    g_hero[0x13f] = (unsigned char)((d[2] >> 8) & 0xff);
    g_rec[0] = (unsigned char)(d[3] & 0xff);
    g_rec[1] = (unsigned char)((d[3] >> 8) & 0xff);
    if (d[1] >= 0) {
        g_item_buf[2] = (unsigned char)(d[1] & 0xff);
        g_item_buf[3] = (unsigned char)((d[1] >> 8) & 0xff);
        g_item_ptr = g_item_buf;
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->hero = g_hero;
    m->rec_123b4a = g_rec;
    m->s1 = g_s1;
    m->g_10fe24 = d[4];
    m->g_11ebc4 = (int16_t)d[5];
    m->g_11c918 = (uint8_t)d[6];
    m->g_11d9ef = (uint8_t)d[7];
    m->g_11ccad = (uint8_t)d[8];
    m->g_11c941 = (uint8_t)d[9];
    g_dungeon_ret = d[0];
    m->check_free_power_dungeon = stub_dungeon;
    m->search_item_from_inven = stub_search_item;
    m->set_popup_type = stub_popup;

    /* d0 se aplica devolviendolo desde un hook real (variable estatica) */
    ingamemenu_change(m, state, init);

    printf("status=%d pre=%d popup=%d pp=%d pm=%d\n", m->in_game_status,
           m->in_game_pre_status, m->popup_type, m->pending_play_status,
           m->pending_game_menu_status);
    printf("a3a=%u a3b=%u a3c=%u a3d=%u a3e=%u\n", m->g_10ea3a,
           m->g_10ea3b, m->g_10ea3c, m->g_10ea3d, m->g_10ea3e);
    printf("e989=%u e98a=%u e98b=%u e999=%u\n", m->g_10e989, m->g_10e98a,
           m->g_10e98b, m->g_10e999);
    printf("e9a0=%u e9a1=%u e9a2=%u e9a3=%u\n", m->g_10e9a0, m->g_10e9a1,
           m->g_10e9a2, m->g_10e9a3);
    printf("e9d0=%u e9d1=%u e9d2=%u e9d3=%u\n", m->g_10e9d0, m->g_10e9d1,
           m->g_10e9d2, m->g_10e9d3);
    printf("ea4a=%u ea4b=%u ea4d=%u ea4e=%u ea4f=%u ea50=%u ea51=%u "
           "ea54=%u\n", m->g_10ea4a, m->g_10ea4b, m->g_10ea4d, m->g_10ea4e,
           m->g_10ea4f, m->g_10ea50, m->g_10ea51, m->g_10ea54);
    printf("c580=%u c582=%u c584=%u c586=%u c58a=%u c590=%u c596=%u "
           "c59c=%u\n", m->g_11c580, m->g_11c582, m->g_11c584, m->g_11c586,
           m->g_11c58a, m->g_11c590, m->g_11c596, m->g_11c59c);
    printf("ptr=%d eddc=%d\n", m->g_10ea58, m->g_10eddc);
    printf("box=%d,%d,%d,%d,%d,%d\n", m->box[0], m->box[1], m->box[2],
           m->box[3], m->box[4], m->box[5]);
    printf("btn=%d,%d,%d,%d,%d,%d,%d,%d,%d\n", m->btn[0], m->btn[1],
           m->btn[2], m->btn[3], m->btn[4], m->btn[5], m->btn[6], m->btn[7],
           m->btn[8]);
    printf("sel=%d binfo=%d scroll=%d\n", m->select_index,
           m->button_info_index, m->scroll_start_y2);
    printf("fdd9=%u c918=%u c941=%u c938=%d c944=%d ccad=%u ccae=%u "
           "d9ef=%u d9f0=%d ebc4=%d s2=%u\n", m->g_10fdd9, m->g_11c918,
           m->g_11c941, m->g_11c938, m->g_11c944, m->g_11ccad, m->g_11ccae,
           m->g_11d9ef, m->g_11d9f0, m->g_11ebc4, m->s2_10e988_0);
    printf("gift=%d pidx=%u phone=%u\n", m->send_gift_inven_index,
           m->send_gift_phone_idx, m->send_gift_phone);
    ingamemenu_free(m);
    return 0;
}
