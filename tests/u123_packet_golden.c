/* u123_packet_golden.c — conductor dorado de makeDataPacket
 * @ELF 0x20914..0x20f62 + makeWriteDataBuffer @0x6b200 +
 * helpers 0x1d108/0x1f01c (u123). Compila junto a port/src/save.c
 * (no toca tests/save_golden.c de BRAVO). Comandos por stdin;
 * traza determinista; el espejo independiente es
 * tests/save_packet_test.py (formula recalculada en Python desde
 * el asm, sin llamar al C).
 *
 * Estado: netstruct de 0x12418 bytes (memset de NET_InitNetwork1
 * @0x6b054) + globals n_792xx + structs de hooks.
 *
 * Comandos:
 *   init                resetea net/globals/contadores de hooks
 *   pkt <type> <arg>    save_make_data_packet -> "R <ret>"
 *                       + "N <hh..>" bytes 0x00..0x3f del net
 *                       + "T <v>" trio de tiempos (contador)
 *   wdb <off>           makeWriteDataBuffer -> "W <hh..>" de
 *                       net[0x24..0x23+0x20] + "C <cursor>"
 *   poke <off> <hh..> end   escribe bytes en el net (para el
 *                       packet en net+0xc14 del WDB)
 *   fsize <i> <n>       tamanio scriptado del fichero i (0..4)
 *   fload <i> <hh..> end    contenido scriptado del fichero i
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "save.h"

static SaveCtx C;
static uint8_t net[0x12418];
static int g79230, g79234, g79308;
static int g79294, g79298, g7929c, g792a0;
static int g792ac, g792b0, g792b4, g792b8;
static uint8_t g7927c;
static const char *str228 = "ver 1.0.2";
static const char *str280 = "MODELX";
static int trio_calls;
static int fsize[5];
static uint8_t fdata[5][0x80];
static int flen[5];
static int select_idx;
static int touch_flag;
static int svc_type;
static uint8_t cdstruct[8];
static uint8_t cashlist[0x20];
static uint8_t giftlist[0x40];
static uint8_t giftitem[0x40];
static int giftitem_on;

static const char *H_phone(void) { return "+34666111222"; }
static const char *H_model(void) { return "TestPhone"; }
static int H_service(void) { return svc_type; }
static int H_touch(void) { return touch_flag; }
static int H_select(void) { return select_idx; }
static void *H_net(void) { return net; }
static void *H_cashdungeon(void) { return cdstruct; }
static void *H_cashitem(void) { return cashlist; }
static void *H_giftlist(void) { return giftlist; }
static void *H_sendgift(void)
{
    return giftitem_on ? giftitem : (void *)0;
}
static void H_t1(void) { trio_calls |= 1; }
static void H_t2(void) { trio_calls |= 2; }
static void H_t4(void) { trio_calls |= 4; }
static int name_idx(const char *name)
{
    if (!strcmp(name, "save0"))
        return 0;
    if (!strcmp(name, "save1"))
        return 1;
    if (!strcmp(name, "save2"))
        return 2;
    if (!strcmp(name, "shareData"))
        return 3;
    if (!strcmp(name, "list"))
        return 4;
    return -1;
}
static int H_ns_size(const char *name)
{
    int i = name_idx(name);

    if (i < 0)
        return 0;
    return fsize[i];
}
static int H_ns_load(const char *name, uint8_t *buf)
{
    int i = name_idx(name);

    if (i < 0)
        return 0;
    memcpy(buf, fdata[i], (size_t)flen[i]);
    return flen[i];
}

/* stub de enlace: este driver no ejercita loadData (el fallback real
 * de save.c, u113 bl 0x284cc @0x5ded4, tiraria de inventory.c). */
void inven_reset_copy_sum(int idx)
{
    (void)idx;
}

static void parse_hex(uint8_t *dst, int *n)
{
    char tok[8192];

    *n = 0;
    while (scanf("%8191s", tok) == 1 && strcmp(tok, "end") != 0) {
        int k;

        for (k = 0; tok[k] && tok[k + 1]; k += 2) {
            unsigned v;

            sscanf(tok + k, "%2x", &v);
            dst[(*n)++] = (uint8_t)v;
        }
    }
}

static void hexdump_n(const char *tag, const uint8_t *p, int n)
{
    int i;

    printf("%s", tag);
    for (i = 0; i < n; i++)
        printf(" %02x", p[i]);
    printf("\n");
}

int main(void)
{
    char cmd[64];

    memset(&C, 0, sizeof C);

    while (scanf("%63s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(net, 0, sizeof net);
            g79230 = g79234 = g79308 = 0;
            g79294 = 0x11; g79298 = 0x22; g7929c = 0x33;
            g792a0 = 0x44; g792ac = 0x55; g792b0 = 0x66;
            g792b4 = 0x77; g792b8 = 0x88;
            g7927c = 0x9a;
            trio_calls = 0;
            memset(fsize, 0, sizeof fsize);
            memset(fdata, 0, sizeof fdata);
            memset(flen, 0, sizeof flen);
            select_idx = 2;
            touch_flag = 1;
            svc_type = 3;
            memset(cdstruct, 0, sizeof cdstruct);
            cdstruct[4] = 0xab;
            memset(cashlist, 0, sizeof cashlist);
            cashlist[0] = 0x11; cashlist[1] = 0x22;
            cashlist[2] = 0x33; cashlist[3] = 0x44;
            memset(giftlist, 0, sizeof giftlist);
            giftlist[4] = 0x5e; giftlist[0x2c] = 0x77;
            giftlist[0x2d] = 0x66;
            memset(giftitem, 0, sizeof giftitem);
            giftitem_on = 0;
            C.get_phone_number = H_phone;
            C.get_phone_model = H_model;
            C.get_game_service_type = H_service;
            C.get_send_gift_item = H_sendgift;
            C.get_cash_dungeon_temp_struct = H_cashdungeon;
            C.get_cash_item_list_temp_struct = H_cashitem;
            C.get_get_gift_list_struct = H_giftlist;
            C.set_net_no_touch_time = H_t1;
            C.set_net_empty_packet_send_time = H_t2;
            C.set_dead_server_time = H_t4;
            C.is_this_touch_phone = H_touch;
            C.get_select_index = H_select;
            C.n_79230 = &g79230; C.n_79234 = &g79234;
            C.n_79308 = &g79308;
            C.n_79294 = &g79294; C.n_79298 = &g79298;
            C.n_7929c = &g7929c; C.n_792a0 = &g792a0;
            C.n_792ac = &g792ac; C.n_792b0 = &g792b0;
            C.n_792b4 = &g792b4; C.n_792b8 = &g792b8;
            C.n_7927c = &g7927c;
            C.str_79228 = &str228;
            C.str_79280 = &str280;
            C.file_ns_size = H_ns_size;
            C.file_load_ns = H_ns_load;
        } else if (!strcmp(cmd, "neton")) {
            C.get_network_struct = H_net;
        } else if (!strcmp(cmd, "netoff")) {
            C.get_network_struct = (void *(*)(void))0;
        } else if (!strcmp(cmd, "giftitem")) {
            int n;

            giftitem_on = 1;
            parse_hex(giftitem, &n);
        } else if (!strcmp(cmd, "fsize")) {
            int idx, v;

            scanf("%i %i", &idx, &v);
            fsize[idx] = v;
        } else if (!strcmp(cmd, "fload")) {
            int idx, n;

            scanf("%i", &idx);
            parse_hex(fdata[idx], &n);
            flen[idx] = n;
        } else if (!strcmp(cmd, "pkt")) {
            int t, a, r;

            scanf("%i %i", &t, &a);
            r = save_make_data_packet(&C, t, a);
            printf("R %d\n", r);
            hexdump_n("N", net, 0x90);
            printf("T %d\n", trio_calls);
        } else if (!strcmp(cmd, "wdb")) {
            int off;
            uint8_t *p;

            scanf("%i", &off);
            p = save_make_write_data_buffer(&C, off);
            printf("P %d\n", p ? (int)(p - net) : -1);
            hexdump_n("W", net + 0x24, 0x20);
            printf("C %d\n", (int)(int32_t)(net[0x12414] |
                    (net[0x12415] << 8) | (net[0x12416] << 16) |
                    (net[0x12417] << 24)));
        } else if (!strcmp(cmd, "poke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(net + off, &n);
        } else if (!strcmp(cmd, "idx")) {
            scanf("%i %i %i", &select_idx, &touch_flag, &svc_type);
        } else if (!strcmp(cmd, "g7927c")) {
            int v;

            scanf("%i", &v);
            g7927c = (uint8_t)v;
        } else if (!strcmp(cmd, "state")) {
            printf("S %d %d %d %d\n", g79230, g79234, g79308,
                   *(int32_t *)(void *)(net + 0x12414));
        }
    }
    return 0;
}
