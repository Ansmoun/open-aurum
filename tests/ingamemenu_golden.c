/* Golden de ingamemenu.c (changeInGameMenu @0x3cbb0 + helpers UI).
 * Driver: el test python le pasa (state, init, inyectables, S1 hex) y
 * compara el estado completo de la struct contra un espejo independiente
 * calculado desde el ELF original (jumptable + semantica por caso).
 *
 * Uso:
 *   ingm <state> <init> <d0> <d1> <d2> <d3> <d4> <d5> <d6> <d7> <d8>
 *        <d9> <s1hex|->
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

int main(int argc, char **argv)
{
    InGameMenu *m;
    int state, init, d[10], i;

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
