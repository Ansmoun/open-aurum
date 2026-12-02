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
 * Modo unidad 4 (inGameMenuEquipItemKey @0x4571c):
 *   ingm eqkey <status> <bkey> <kc> <a3e> <e98b> <id>
 *
 * Modo unidad 5 (inGameMenuItemInvenKey @0x4543c):
 *   ingm iikey <status> <bkey> <kc> <tab> <a3b> <a51>
 *              <c0> <c1> <c2> <id0> <id1> <id2>
 *
 * Modo unidad 6 (inGameMenuItemInvenTouch @0x45d14):
 *   ingm iitouch <tx> <ty> <tstate> <pad> <tab> <a3b> <a51> <eddc>
 *              <sA> <sB> <sW> <sH> <c0> <c1> <c2> <id0> <id1> <id2>
 *
 * Modo unidad 7 (inGameMenuStashKey @0x4c3a4):
 *   ingm stashkey <status> <bkey> <kc> <tab> <a3b> <a51> <a4d> <e989>
 *              <c0> <c1> <c2> <smax> <id0> <id1> <id2> <sid>
 *
 * Modo unidad 8 (inGameMenuStashTouch @0x4c808):
 *   ingm stashtouch <tx> <ty> <tstate> <pad> <tab> <a3b> <a51> <a4d>
 *              <e3e> <e3d> <e989> <eddc> <sA> <sB> <sW>
 *              <c0> <c1> <c2> <smax> <id0> <id1> <id2> <sid>
 *
 *   tx/ty/tstate: struct touch *(0x1066d0). pad: isPad() @0x7c090.
 *   tab: 0x10ea3a (u8, s8). a3b: 0x10ea3b (sub-lista: 1 = cursor A,
 *   2 = cursor B). a51/a4d: cursores A/B. e3e/e3d: celdas 0x10ea3e/
 *   0x10ea3d. e989: 0x10e989. eddc: 0x10eddc inicial. sA/sB/sW:
 *   *(0x1ec188)/(*(0x1ec184))/(*(0x1ec190)) (screen_a/screen_b/
 *   scrwidth). c0/c1/c2: counts (s8) de las 3 paginas. smax:
 *   stashInvenMaxSize 0x11ebc2 (u8, s8). id0/id1/id2: i16 en base_p +
 *   k*0x6a para TODO k = -128..127. sid: i16 en stashItemInven 0x11ebc4
 *   en TODOS los offsets k*0x6a (k = -128..127).
 *
 * Modo unidad 9 (inGameMenuEquipItemTouch @0x46034):
 *   ingm equiptouch <tx> <ty> <tstate> <a3e> <eddc> <id> <scrA> <scrW>
 *
 *   tx/ty/tstate: struct touch *(0x1066d0). a3e: 0x10ea3e (u8, s8).
 *   eddc: 0x10eddc inicial. id: i16 en la base equip 0x11e872
 *   (g_ebase+0x4000) en TODOS los offsets k*0x6a (k = -128..127).
 *   scrA/scrW: *(0x1ec188)/(*(0x1ec190)).
 *
 *   tx/ty/tstate: struct touch *(0x1066d0) (readyTouchPress @0x32d60
 *   = (tstate != 0)). pad: isPad() @0x7c090 (0 = no pad).
 *   tab: 0x10ea3a (lista activa: 0=records, 1=stuff, 2=card). a3b:
 *   0x10ea3b (gate u8 de la rejilla). a51: 0x10ea51 (cursor u8, s8).
 *   eddc: 0x10eddc inicial. sA/sB/sW/sH: *(0x1ec188)/(*(0x1ec184))/
 *   (*(0x1ec190))/(*(0x1ec18c)) (screen_a/screen_b/scrwidth/scrheight).
 *   c0/c1/c2: counts (s8) de las 3 paginas. id0/id1/id2: i16 inyectado
 *   en base_p + k*0x6a para TODO k = -128..127 (cualquier ldrsh
 *   [base + (s8)cur*0x6a] del original devuelve el mismo id).
 *
 *   (unidad 7) status: 0x10eddc inicial (gate 1 -> buttonInfoWindowKey).
 *   bkey/kc: **(0x1066f8) y **(0x1066f4). tab: 0x10ea3a (u8, leido como
 *   s8; tab de ENTRADA para 0x33 y 0x23). a3b: 0x10ea3b (sub-lista: 1 =
 *   cursor A 0x10ea51, 2 = cursor B 0x10ea4d, otro = return). a51/a4d:
 *   cursores A/B. e989: 0x10e989 (toggle del kc 0x39, gate del 0x33).
 *   c0/c1/c2: counts (s8) de las 3 paginas. smax: stashInvenMaxSize
 *   0x11ebc2 (u8, leido como s8). id0/id1/id2: i16 por pagina en base +
 *   (s8)a51*0x6a. sid: i16 en stashItemInven 0x11ebc4 en TODOS los
 *   offsets k*0x6a (k = -128..127) para el select B.
 *
 *   tab: 0x10ea3a (lista activa: 0=records, 1=stuff, 2=card).
 *   a3b: 0x10ea3b (gate u8 de cursores/select/change).
 *   a51: 0x10ea51 (cursor u8, leido como s8).
 *   c0/c1/c2: counts (s8) de las 3 paginas (bytes @0x123b48/0x122e06/
 *   0x120644, leidos en el pre-bloque y en el kc 0x23).
 *   id0/id1/id2: i16 en base_p + (s8)a51*0x6a de cada pagina.
 *
 *   status: 0x10eddc inicial (0/2 procesan tecla; 1 -> buttonInfoWindow).
 *   bkey/kc: contenidos de **(0x1066f8) y **(0x1066f4).
 *   a3e: 0x10ea3e inicial (u8, sin limitar: el select usa (s8)a3e).
 *   e98b: 0x10e98b inicial (toggle del key 0x23).
 *   id: i16 inyectado en base + (s8)a3e*0x6a (base = struct @0x11e872).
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

/* ---- modo unidad 4 (inGameMenuEquipItemKey @0x4571c) ---- */
static unsigned char g_ebase[0x8000];   /* margen 0x4000: (s8)a3e*0x6a +/- */

/* ---- modo unidad 5 (inGameMenuItemInvenKey @0x4543c) ----
 * 3 paginas (records 0x123b4a / stuff 0x122e08 / card 0x120646); en el
 * original el count (s8) vive en base-2 (0x123b48/0x122e06/0x120644).
 * Margen 0x4000 para offsets (s8)a51*0x6a negativos. */
static unsigned char g_iipage[3][0x8000];

/* ---- modo unidad 7 (inGameMenuStashKey @0x4c3a4) ----
 * stashItemInven 0x11ebc4 (64 records de 0x6a) + stashInvenMaxSize
 * 0x11ebc2; margen 0x4000 para offsets (s8)a4d*0x6a negativos. */
static unsigned char g_stash[0x8000];
static unsigned char g_smax;

/* ingm stashkey <status> <bkey> <kc> <tab> <a3b> <a51> <a4d> <e989>
 *              <c0> <c1> <c2> <smax> <id0> <id1> <id2> <sid> */
static int run_stashkey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[16], i, p, k;

    if (argc != 18) {
        fprintf(stderr, "uso: %s stashkey status bkey kc tab a3b a51 a4d "
                "e989 c0 c1 c2 smax id0 id1 id2 sid\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 16; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[0] < -0x8000 || v[0] > 0x7fff ||
        v[1] < 0 || v[1] > 0xff ||
        v[2] < -0x8000 || v[2] > 0x7fff ||
        v[3] < 0 || v[3] > 0xff || v[4] < 0 || v[4] > 0xff ||
        v[5] < 0 || v[5] > 0xff || v[6] < 0 || v[6] > 0xff ||
        v[7] < 0 || v[7] > 0xff ||
        v[8] < 0 || v[8] > 0xff || v[9] < 0 || v[9] > 0xff ||
        v[10] < 0 || v[10] > 0xff || v[11] < 0 || v[11] > 0xff ||
        v[12] < -0x8000 || v[12] > 0x7fff ||
        v[13] < -0x8000 || v[13] > 0x7fff ||
        v[14] < -0x8000 || v[14] > 0x7fff ||
        v[15] < -0x8000 || v[15] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    for (p = 0; p < 3; p++) {
        unsigned char *base = g_iipage[p] + 0x4000;
        int off = (int)(int8_t)(unsigned char)v[5] * 0x6a;

        memset(g_iipage[p], 0, sizeof g_iipage[p]);
        base[-2] = (unsigned char)v[8 + p];
        *(int16_t *)(base + off) = (int16_t)v[12 + p];
    }
    memset(g_stash, 0, sizeof g_stash);
    for (k = -128; k < 128; k++)
        *(int16_t *)(g_stash + 0x4000 + k * 0x6a) = (int16_t)v[15];
    g_smax = (unsigned char)v[11];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->g_10eddc = v[0];
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    g_bkey_1066f8 = (unsigned char)v[1];
    g_keycode_1066f4 = v[2];
    m->g_10ea3a = (uint8_t)v[3];
    m->g_10ea3b = (uint8_t)v[4];
    m->g_10ea51 = (uint8_t)v[5];
    m->g_10ea4d = (uint8_t)v[6];
    m->g_10e989 = (uint8_t)v[7];
    m->cnt_123b48 = g_iipage[0] + 0x3ffe;
    m->rec_123b4a = g_iipage[0] + 0x4000;
    m->cnt_122e06 = g_iipage[1] + 0x3ffe;
    m->base_122e08 = g_iipage[1] + 0x4000;
    m->cnt_120644 = g_iipage[2] + 0x3ffe;
    m->base_120646 = g_iipage[2] + 0x4000;
    m->cnt_11ebc2 = &g_smax;
    m->base_11ebc4 = g_stash + 0x4000;

    ingamemenu_stash_key(m);

    printf("eddc=%d a3a=%u a3b=%u a3d=%u a3e=%u a51=%u a4d=%u e989=%u "
           "ptr=%d diy=%d binfo=%d\n",
           m->g_10eddc, m->g_10ea3a, m->g_10ea3b, m->g_10ea3d, m->g_10ea3e,
           m->g_10ea51, m->g_10ea4d, m->g_10e989, m->g_10ea58,
           m->draw_item_info_start_y, m->button_info_index);
    printf("sortn=%d sortp=%d biw=%d pstat=%d gpstat=%d play=%d,%d,%d\n",
           m->sort_all_item_inven_count, m->sort_all_item_inven_param,
           m->biw_key_count, m->pending_play_status,
           m->pending_game_playing_status, m->play_count,
           m->last_play_id, m->last_play_flag);
    ingamemenu_free(m);
    return 0;
}

/* ---- modo unidad 8 (inGameMenuStashTouch @0x4c808) ----
 * ingm stashtouch <tx> <ty> <tstate> <pad> <tab> <a3b> <a51> <a4d>
 *            <e3e> <e3d> <e989> <eddc> <sA> <sB> <sW>
 *            <c0> <c1> <c2> <smax> <id0> <id1> <id2> <sid> */
static int run_stashtouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[23], i, p, k;

    if (argc != 25) {
        fprintf(stderr, "uso: %s stashtouch tx ty tstate pad tab a3b a51 "
                "a4d e3e e3d e989 eddc sA sB sW c0 c1 c2 smax id0 id1 id2 sid\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 23; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff || v[7] < 0 || v[7] > 0xff ||
        v[8] < 0 || v[8] > 0xff || v[9] < 0 || v[9] > 0xff ||
        v[10] < 0 || v[10] > 0xff || v[11] < 0 || v[11] > 0xff ||
        v[15] < 0 || v[15] > 0xff || v[16] < 0 || v[16] > 0xff ||
        v[17] < 0 || v[17] > 0xff || v[18] < 0 || v[18] > 0xff ||
        v[19] < -0x8000 || v[19] > 0x7fff ||
        v[20] < -0x8000 || v[20] > 0x7fff ||
        v[21] < -0x8000 || v[21] > 0x7fff ||
        v[22] < -0x8000 || v[22] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    for (p = 0; p < 3; p++) {
        unsigned char *base = g_iipage[p] + 0x4000;

        memset(g_iipage[p], 0, sizeof g_iipage[p]);
        base[-2] = (unsigned char)v[15 + p];
        for (k = -128; k < 128; k++)
            *(int16_t *)(base + k * 0x6a) = (int16_t)v[19 + p];
    }
    memset(g_stash, 0, sizeof g_stash);
    for (k = -128; k < 128; k++)
        *(int16_t *)(g_stash + 0x4000 + k * 0x6a) = (int16_t)v[22];
    g_smax = (unsigned char)v[18];

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->is_pad = v[3];
    m->g_10ea3a = (uint8_t)v[4];
    m->g_10ea3b = (uint8_t)v[5];
    m->g_10ea51 = (uint8_t)v[6];
    m->g_10ea4d = (uint8_t)v[7];
    m->g_10ea3e = (uint8_t)v[8];
    m->g_10ea3d = (uint8_t)v[9];
    m->g_10e989 = (uint8_t)v[10];
    m->g_10eddc = v[11];
    m->screen_a = v[12];
    m->screen_b = v[13];
    m->scrwidth = v[14];
    m->cnt_123b48 = g_iipage[0] + 0x3ffe;
    m->rec_123b4a = g_iipage[0] + 0x4000;
    m->cnt_122e06 = g_iipage[1] + 0x3ffe;
    m->base_122e08 = g_iipage[1] + 0x4000;
    m->cnt_120644 = g_iipage[2] + 0x3ffe;
    m->base_120646 = g_iipage[2] + 0x4000;
    m->cnt_11ebc2 = &g_smax;
    m->base_11ebc4 = g_stash + 0x4000;

    ingamemenu_stash_touch(m);

    printf("eddc=%d a3a=%u a3b=%u a3d=%u a3e=%u a51=%u a4d=%u e989=%u "
           "ptr=%d diy2=%d binfo=%d pstat=%d edf1=%u\n",
           m->g_10eddc, m->g_10ea3a, m->g_10ea3b, m->g_10ea3d, m->g_10ea3e,
           m->g_10ea51, m->g_10ea4d, m->g_10e989, m->g_10ea58,
           m->scroll_start_y2, m->button_info_index,
           m->pending_play_status, m->g_10edf1);
    printf("sortn=%d sortp=%d biwt=%d biwta=%d biwtb=%d play=%d,%d,%d\n",
           m->sort_all_item_inven_count, m->sort_all_item_inven_param,
           m->biw_touch2_count, m->biw_touch2_a, m->biw_touch2_b,
           m->play_count, m->last_play_id, m->last_play_flag);
    ingamemenu_free(m);
    return 0;
}

/* ---- modo unidad 9 (inGameMenuEquipItemTouch @0x46034) ----
 * ingm equiptouch <tx> <ty> <tstate> <a3e> <eddc> <id> <scrA> <scrW>
 *
 * a3e: global 0x10ea3e (u8, slot equip seleccionado; leido como s8).
 * eddc: estado 0x10eddc. id: i16 inyectado en base + k*0x6a (k =
 * -128..127) de la base equip 0x11e872 (g_ebase+0x4000, misma del
 * modo eqkey). scrA/scrW: 0x1ec188/0x1ec190. */
static int run_equiptouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[8], i, k;
    unsigned char *base = g_ebase + 0x4000;

    if (argc != 10) {
        fprintf(stderr, "uso: %s equiptouch tx ty tstate a3e eddc id "
                "scrA scrW\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 8; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < -0x8000 || v[5] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_ebase, 0, sizeof g_ebase);
    for (k = -128; k < 128; k++)
        *(int16_t *)(base + k * 0x6a) = (int16_t)v[5];

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->touch_1066d0 = g_touch;
    m->g_10ea3e = (uint8_t)v[3];
    m->g_10eddc = v[4];
    m->hero = base;
    m->screen_a = v[6];
    m->scrwidth = v[7];

    ingamemenu_equip_item_touch(m);

    printf("eddc=%d a3e=%u ptr=%d diy2=%d binfo=%d gil=%d popup=%d "
           "pstat=%d\n",
           m->g_10eddc, m->g_10ea3e, m->g_10ea58,
           m->scroll_start_y2, m->button_info_index,
           m->get_item_list_count, m->popup_type,
           m->pending_play_status);
    printf("biwt=%d biwta=%d biwtb=%d play=%d,%d,%d\n",
           m->biw_touch2_count, m->biw_touch2_a, m->biw_touch2_b,
           m->play_count, m->last_play_id, m->last_play_flag);
    ingamemenu_free(m);
    return 0;
}

/* ---- modo unidad 10 (getEquipPosX/getEquipPosY @0x40e90/0x40eb4) ----
 * ingm eqpos <px> <py> <d> <sel>
 *
 * px/py: params 1 (r0) de X/Y. d: param 2 (r1, comun; asrs #1 con
 * signo). sel: param 3 (r2, comparado unsigned vs 3). */
static int run_eqpos_mode(int argc, char **argv)
{
    int v[4], i;

    if (argc != 6) {
        fprintf(stderr, "uso: %s eqpos px py d sel\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 4; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    printf("x=%d y=%d\n",
           ingamemenu_get_equip_pos_x(v[0], v[2], v[3]),
           ingamemenu_get_equip_pos_y(v[1], v[2], v[3]));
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

/* ---- modo unidad 4 (inGameMenuEquipItemKey @0x4571c) ---- */
static int run_eqkey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[6], i;
    unsigned char *base = g_ebase + 0x4000;
    int off;

    if (argc != 8) {
        fprintf(stderr, "uso: %s eqkey status bkey kc a3e e98b id\n",
                argv[0]);
        return 2;
    }
    for (i = 0; i < 6; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[1] < 0 || v[1] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < -0x8000 || v[5] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    memset(g_ebase, 0, sizeof g_ebase);
    off = (int)(int8_t)(unsigned char)v[3] * 0x6a;
    *(int16_t *)(base + off) = (int16_t)v[5];

    m = ingamemenu_init();
    m->popup_type = -1;
    m->g_10eddc = v[0];
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    g_bkey_1066f8 = (unsigned char)v[1];
    g_keycode_1066f4 = v[2];
    m->g_10ea3e = (uint8_t)v[3];
    m->g_10e98b = (uint8_t)v[4];
    m->hero = base;

    ingamemenu_equip_item_key(m);

    printf("eddc=%d a3e=%u e98b=%u ptr=%d diysy=%d binfo=%d\n",
           m->g_10eddc, m->g_10ea3e, m->g_10e98b, m->g_10ea58,
           m->draw_item_info_start_y, m->button_info_index);
    printf("biw=%d gil=%d popup=%d play=%d,%d,%d\n", m->biw_key_count,
           m->get_item_list_count, m->popup_type, m->play_count,
           m->last_play_id, m->last_play_flag);
    ingamemenu_free(m);
    return 0;
}

/* ---- modo unidad 5 (inGameMenuItemInvenKey @0x4543c) ----
 * ingm iikey <status> <bkey> <kc> <tab> <a3b> <a51> <c0> <c1> <c2>
 *          <id0> <id1> <id2>
 *
 * tab/a3b/a51: globals 0x10ea3a (u8, leido como s8), 0x10ea3b (u8 gate)
 * y 0x10ea51 (u8 cursor). c0/c1/c2: counts (s8) de records/stuff/card.
 * id0/id1/id2: i16 inyectado en base_p + (s8)a51*0x6a de cada pagina. */
static int run_iikey_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[12], i, p;

    if (argc != 14) {
        fprintf(stderr, "uso: %s iikey status bkey kc tab a3b a51 "
                "c0 c1 c2 id0 id1 id2\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 12; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[1] < 0 || v[1] > 0xff || v[3] < 0 || v[3] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff || v[7] < 0 || v[7] > 0xff ||
        v[8] < 0 || v[8] > 0xff ||
        v[9] < -0x8000 || v[9] > 0x7fff ||
        v[10] < -0x8000 || v[10] > 0x7fff ||
        v[11] < -0x8000 || v[11] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    for (p = 0; p < 3; p++) {
        unsigned char *base = g_iipage[p] + 0x4000;
        int off = (int)(int8_t)(unsigned char)v[5] * 0x6a;

        memset(g_iipage[p], 0, sizeof g_iipage[p]);
        base[-2] = (unsigned char)v[6 + p];
        *(int16_t *)(base + off) = (int16_t)v[9 + p];
    }

    m = ingamemenu_init();
    m->popup_type = -1;
    m->g_10eddc = v[0];
    m->bkey_1066f8 = &g_bkey_1066f8;
    m->keycode_1066f4 = &g_keycode_1066f4;
    g_bkey_1066f8 = (unsigned char)v[1];
    g_keycode_1066f4 = v[2];
    m->g_10ea3a = (uint8_t)v[3];
    m->g_10ea3b = (uint8_t)v[4];
    m->g_10ea51 = (uint8_t)v[5];
    m->cnt_123b48 = g_iipage[0] + 0x3ffe;
    m->rec_123b4a = g_iipage[0] + 0x4000;
    m->cnt_122e06 = g_iipage[1] + 0x3ffe;
    m->base_122e08 = g_iipage[1] + 0x4000;
    m->cnt_120644 = g_iipage[2] + 0x3ffe;
    m->base_120646 = g_iipage[2] + 0x4000;

    ingamemenu_item_inven_key(m);

    printf("eddc=%d a3a=%u a3b=%u a51=%u a3e=%u a4e=%u a50=%u ptr=%d "
           "diysy=%d binfo=%d\n",
           m->g_10eddc, m->g_10ea3a, m->g_10ea3b, m->g_10ea51,
           m->g_10ea3e, m->g_10ea4e, m->g_10ea50, m->g_10ea58,
           m->draw_item_info_start_y, m->button_info_index);
    printf("sortn=%d sortp=%d biw=%d popup=%d play=%d,%d,%d\n",
           m->sort_all_item_inven_count, m->sort_all_item_inven_param,
           m->biw_key_count, m->popup_type, m->play_count,
           m->last_play_id, m->last_play_flag);
    ingamemenu_free(m);
    return 0;
}

/* ---- modo unidad 6 (inGameMenuItemInvenTouch @0x45d14) ----
 * ingm iitouch <tx> <ty> <tstate> <pad> <tab> <a3b> <a51> <eddc>
 *            <sA> <sB> <sW> <sH> <c0> <c1> <c2> <id0> <id1> <id2> */
static int run_iitouch_mode(int argc, char **argv)
{
    InGameMenu *m;
    int v[18], i, p;

    if (argc != 20) {
        fprintf(stderr, "uso: %s iitouch tx ty tstate pad tab a3b a51 "
                "eddc sA sB sW sH c0 c1 c2 id0 id1 id2\n", argv[0]);
        return 2;
    }
    for (i = 0; i < 18; i++)
        v[i] = (int)strtol(argv[2 + i], NULL, 0);
    if (v[2] < 0 || v[2] > 0xff ||
        v[4] < 0 || v[4] > 0xff || v[5] < 0 || v[5] > 0xff ||
        v[6] < 0 || v[6] > 0xff ||
        v[12] < 0 || v[12] > 0xff || v[13] < 0 || v[13] > 0xff ||
        v[14] < 0 || v[14] > 0xff ||
        v[15] < -0x8000 || v[15] > 0x7fff ||
        v[16] < -0x8000 || v[16] > 0x7fff ||
        v[17] < -0x8000 || v[17] > 0x7fff) {
        fprintf(stderr, "dominio de inyectables\n");
        return 2;
    }

    for (p = 0; p < 3; p++) {
        unsigned char *base = g_iipage[p] + 0x4000;
        int k;

        memset(g_iipage[p], 0, sizeof g_iipage[p]);
        base[-2] = (unsigned char)v[12 + p];
        for (k = -128; k < 128; k++)
            *(int16_t *)(base + k * 0x6a) = (int16_t)v[15 + p];
    }

    memset(g_touch, 0, sizeof g_touch);
    *(int *)(g_touch + 0) = v[0];
    *(int *)(g_touch + 4) = v[1];
    g_touch[0x10] = (unsigned char)v[2];

    m = ingamemenu_init();
    m->touch_1066d0 = g_touch;
    m->is_pad = v[3];
    m->g_10ea3a = (uint8_t)v[4];
    m->g_10ea3b = (uint8_t)v[5];
    m->g_10ea51 = (uint8_t)v[6];
    m->g_10eddc = v[7];
    m->screen_a = v[8];
    m->screen_b = v[9];
    m->scrwidth = v[10];
    m->scrheight = v[11];
    m->cnt_123b48 = g_iipage[0] + 0x3ffe;
    m->rec_123b4a = g_iipage[0] + 0x4000;
    m->cnt_122e06 = g_iipage[1] + 0x3ffe;
    m->base_122e08 = g_iipage[1] + 0x4000;
    m->cnt_120644 = g_iipage[2] + 0x3ffe;
    m->base_120646 = g_iipage[2] + 0x4000;

    ingamemenu_item_inven_touch(m);

    printf("eddc=%d a3a=%u a3b=%u a3e=%u a51=%u a4e=%u a50=%u ptr=%d "
           "diy2=%d binfo=%d pstat=%d igs=%u\n",
           m->g_10eddc, m->g_10ea3a, m->g_10ea3b, m->g_10ea3e,
           m->g_10ea51, m->g_10ea4e, m->g_10ea50, m->g_10ea58,
           m->scroll_start_y2, m->button_info_index,
           m->pending_play_status, m->in_game_status);
    printf("sortn=%d sortp=%d biwt=%d biwta=%d biwtb=%d play=%d,%d,%d\n",
           m->sort_all_item_inven_count, m->sort_all_item_inven_param,
           m->biw_touch2_count, m->biw_touch2_a, m->biw_touch2_b,
           m->play_count, m->last_play_id, m->last_play_flag);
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

int main(int argc, char **argv)
{
    InGameMenu *m;
    int state, init, d[10], i;

    if (argc >= 2 && strcmp(argv[1], "key") == 0)
        return run_key_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "touch") == 0)
        return run_touch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "eqkey") == 0)
        return run_eqkey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "iikey") == 0)
        return run_iikey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "iitouch") == 0)
        return run_iitouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "stashkey") == 0)
        return run_stashkey_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "stashtouch") == 0)
        return run_stashtouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "equiptouch") == 0)
        return run_equiptouch_mode(argc, argv);
    if (argc >= 2 && strcmp(argv[1], "eqpos") == 0)
        return run_eqpos_mode(argc, argv);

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
