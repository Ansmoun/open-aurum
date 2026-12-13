/* u124_readdata_golden.c — conductor dorado de handleReadData
 * @ELF 0x21360..0x2251c + helpers 0x1d018 (parse_gift_list),
 * 0x1fb74 (package_popup), 0x6b24c (makeTempDataBuffer) (u124).
 * Compila junto a port/src/save.c (no toca tests/save_golden.c de
 * BRAVO). Comandos por stdin; traza determinista (los hooks u124
 * imprimen lineas "H ..." en orden de llamada); el espejo
 * independiente es tests/save_readdata_test.py (formula
 * recalculada en Python desde el asm, sin llamar al C; reutiliza
 * el modelo u123 de makeDataPacket ya verificado).
 *
 * Estado: netstruct de 0x12418 bytes + globals GOT (base r5 =
 * 0x79eb4 - offset, mapa verificado 2026-12-13) + structs de
 * hooks (ranking/gift/cash/pkglist/cd/play/inv/unit/msg).
 *
 * Comandos: init, neton, netoff, poke/ipoke, pkt, wdb, fsize,
 * fload, giftitem, g7927c, idx, cis, iit, sei, iufi, useit,
 * ckpkg, pkgidx, cotp, g79234, g79238, cnt, cdpoke, playpoke,
 * giftpoke, rankpoke, unitpoke, caspoke, pkgpoke, rd, state.
 */
#include <stdio.h>
#include <string.h>
#include <stdint.h>

#include "save.h"

static SaveCtx C;
static uint8_t net[0x12418];

/* globals GOT u123 */
static int g79230, g79234, g79308;
static int g79294, g79298, g7929c, g792a0;
static int g792ac, g792b0, g792b4, g792b8;
static uint8_t g7927c;
static const char *str228 = "ver 1.0.2";
static const char *str280 = "MODELX";
static int fsize[5];
static uint8_t fdata[5][0x80];
static int flen[5];

/* globals GOT u124 */
static int g79238;
static int cnt79274[4];
static int g79304;
static int8_t g792f8, g79310;
static uint8_t g7931c;
static int g79320;
static char msgbuf[0x100];
static char *msgp = msgbuf;
static int16_t cis_val = 0x1234;

/* structs de hooks */
static uint8_t inv_main[0x200], inv_2[0x200];
static void *inv_slot, *inv2_slot;
static uint8_t unit[0xa0];
static void *unit_slot;
static uint16_t u16_target;
static uint16_t *u16_slot;
static uint8_t ranking[0x180];
static uint8_t gift[0x100];
static uint8_t cash[0x400];
static int pkglist[0x80];
static uint8_t cdstruct[0x10];
static uint8_t play[0x20];
static uint8_t giftitem[0x40];
static int giftitem_on;

/* hooks scriptables */
static int v_iit, v_sei, v_iufi, v_useit, v_ckpkg, v_pkgidx, v_cotp;
static int v_sgi, v_pti;

/* contadores */
static int c_closes, c_nssd, c_up, c_down, c_sgr;
static int c_ccil, c_cpi, c_fcdi, c_cimc, c_fcds, c_ccds, c_hcdq;
static int lastsave;
static int trio;
static int select_idx, touch_flag, svc_type;

static const char *H_phone(void) { return "+34666111222"; }
static const char *H_model(void) { return "TestPhone"; }
static int H_service(void) { return svc_type; }
static int H_touch(void) { return touch_flag; }
static int H_select(void) { return select_idx; }
static void *H_net(void) { return net; }
static void *H_cashdungeon(void) { return cdstruct; }
static void *H_cashitem(void) { return cash; }
static void *H_giftlist(void) { return gift; }
static void *H_sendgift(void)
{
    return giftitem_on ? giftitem : (void *)0;
}
static void *H_rank(void) { return ranking; }
static int *H_pkglist(void) { return pkglist; }
static uint8_t *H_play(void) { return play; }
static void H_t1(void) { trio |= 1; }
static void H_t2(void) { trio |= 2; }
static void H_t4(void) { trio |= 4; }
static void H_close(int v) { (void)v; c_closes++; printf("H close\n"); }
static void H_nssd(int v) { c_nssd++; printf("H nssd %d\n", v); }
static void H_up(void) { c_up++; printf("H up\n"); }
static void H_down(void) { c_down++; printf("H down\n"); }
static void H_sgr(int v) { c_sgr++; printf("H sgr %d\n", v); }
static void H_ptype(int v) { printf("H ptype %d\n", v); }
static void H_pnext(int v) { printf("H pnext %d\n", v); }
static void H_sel(int v) { printf("H sel %d\n", v); }
static void H_menu(int a, int b) { printf("H menu %d %d\n", a, b); }
static void H_gsmenu(int v) { printf("H gsmenu %d\n", v); }
static void H_playst(int v) { printf("H playst %d\n", v); }
static void H_playing(int v) { printf("H playing %d\n", v); }
static void H_sdata(int v) { lastsave = v; printf("H sdata %d\n", v); }
static void H_slist(void) { printf("H slist\n"); }
static void H_ustat(void *u, int v) { (void)u; printf("H ustat %d\n", v); }
static void H_ccil(void) { c_ccil++; printf("H ccil\n"); }
static void H_cpi(void) { c_cpi++; printf("H cpi\n"); }
static void H_fcdi(void) { c_fcdi++; printf("H fcdi\n"); }
static void H_cimc(void) { c_cimc++; printf("H cimc\n"); }
static void H_fcds(void) { c_fcds++; printf("H fcds\n"); }
static void H_ccds(void) { c_ccds++; printf("H ccds\n"); }
static void H_hcdq(void) { c_hcdq++; printf("H hcdq\n"); }
static int H_get_sgi(void) { return v_sgi; }
static void H_set_sgi(int v) { v_sgi = v; printf("H sgi %d\n", v); }
static int H_cotp(int v) { printf("H cotp %d -> %d\n", v, v_cotp); return v_cotp; }
static int H_sei(void *inv, int id)
{
    (void)inv;
    printf("H sei %d -> %d\n", id, v_sei);
    return v_sei;
}
static int H_pti(int a, int b, int c)
{
    printf("H pti %d %d %d\n", a, b, c);
    return v_pti;
}
static int H_iit(int id) { printf("H iit %d -> %d\n", id, v_iit); return v_iit; }
static int H_rmi(int id, int n) { printf("H rmi %d %d\n", id, n); return 0; }
static int H_rmiu(int id, int n, int ix)
{
    printf("H rmiu %d %d %d\n", id, n, ix);
    return 0;
}
static int H_iufi(void *inv, int id, int idx)
{
    (void)inv;
    printf("H iufi %d %d -> %d\n", id, idx, v_iufi);
    return v_iufi;
}
static int H_useit(int id, void *u, int prev)
{
    (void)u;
    printf("H useit %d %d -> %d\n", id, prev, v_useit);
    return v_useit;
}
static int H_ckpkg(int id) { printf("H ckpkg %d -> %d\n", id, v_ckpkg); return v_ckpkg; }
static int H_pkgidx(int id) { printf("H pkgidx %d -> %d\n", id, v_pkgidx); return v_pkgidx; }
static void H_spi(void *item, int a, int b, int c)
{
    (void)item;
    printf("H spi %d %d %d\n", a, b, c);
}

static void print_hex_str(const char *s)
{
    size_t i;

    for (i = 0; s[i]; i++)
        printf(" %02x", (unsigned char)s[i]);
}
static void H_pinfo(int a, int b, const char *str, int c, int d, int e)
{
    printf("H pinfo %d %d", a, b);
    print_hex_str(str);
    printf(" %d %d %d\n", c, d, e);
}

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
static int H_ns_save(const char *name, const uint8_t *buf, int size)
{
    int i = name_idx(name);

    if (i < 0 || size < 0 || size > 0x80)
        return 0;
    memcpy(fdata[i], buf, (size_t)size);
    if (size > flen[i])
        flen[i] = size;
    return size;
}

/* stub de enlace (u123) */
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

static void hexdump(const char *tag, const uint8_t *p, int n)
{
    int i;

    printf("%s", tag);
    for (i = 0; i < n; i++)
        printf(" %02x", p[i]);
    printf("\n");
}

static void dump_state(void)
{
    printf("N0");
    hexdump("", net, 0x10);
    printf("T %d\n", trio);
    printf("S %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d"
           " %d %d %d\n",
           g79234, g79238, g79304, g7931c, g79320, v_sgi,
           c_closes, c_nssd, c_up, c_down, c_sgr,
           c_ccil, c_cpi, c_fcdi, c_cimc, c_fcds, c_ccds, c_hcdq,
           cnt79274[0], cnt79274[1], cnt79274[2]);
    hexdump("M", (const uint8_t *)msgbuf, 0x20);
    hexdump("IV", inv_main, 0x14);
    hexdump("I2", inv_2, 0x14);
    hexdump("U1", unit + 0x18, 0x14);
    hexdump("U2", unit + 0x90, 8);
    hexdump("GT", gift, 0x10);
    hexdump("CS", cash, 0x40);
    hexdump("CN", cash + 0x1e0, 0x40);
    hexdump("PK", (const uint8_t *)pkglist, 0x40);
    hexdump("RK", ranking, 0x30);
    hexdump("R2", ranking + 0xa0, 0x30);
    hexdump("CD", cdstruct, 0xc);
    hexdump("PL", play, 0x10);
    hexdump("W", net + 0xc14, 0x20);
    printf("C %d\n", (int)(int32_t)(net[0x12414] | (net[0x12415] << 8) |
           (net[0x12416] << 16) | ((int)net[0x12417] << 24)));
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
            g79238 = 0;
            memset(cnt79274, 0, sizeof cnt79274);
            g79304 = 0;
            g792f8 = 0; g79310 = 0;
            g7931c = 0; g79320 = 0;
            memset(msgbuf, 0, sizeof msgbuf);
            trio = 0;
            memset(fsize, 0, sizeof fsize);
            memset(fdata, 0, sizeof fdata);
            memset(flen, 0, sizeof flen);
            select_idx = 2;
            touch_flag = 1;
            svc_type = 3;
            memset(cdstruct, 0, sizeof cdstruct);
            cdstruct[4] = 0xab;
            memset(cash, 0, sizeof cash);
            cash[0] = 0x11; cash[1] = 0x22;
            cash[2] = 0x33; cash[3] = 0x44;
            memset(pkglist, 0, sizeof pkglist);
            memset(gift, 0, sizeof gift);
            gift[4] = 0x5e; gift[0x2c] = 0x77; gift[0x2d] = 0x66;
            memset(giftitem, 0, sizeof giftitem);
            giftitem_on = 0;
            memset(inv_main, 0, sizeof inv_main);
            memset(inv_2, 0, sizeof inv_2);
            memset(unit, 0, sizeof unit);
            memset(ranking, 0, sizeof ranking);
            memset(play, 0, sizeof play);
            u16_target = 0;
            v_iit = 0; v_sei = 0; v_iufi = 0; v_useit = 0;
            v_ckpkg = 0; v_pkgidx = 0; v_cotp = 0;
            v_sgi = 0; v_pti = 0;
            c_closes = c_nssd = c_up = c_down = c_sgr = 0;
            c_ccil = c_cpi = c_fcdi = c_cimc = 0;
            c_fcds = c_ccds = c_hcdq = 0;
            lastsave = 0;
            inv_slot = inv_main;
            inv2_slot = inv_2;
            unit_slot = unit;
            u16_slot = &u16_target;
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
            C.file_save_ns = H_ns_save;
            C.set_nothing_server_save_data = H_nssd;
            C.get_net_ranking_struct = H_rank;
            C.success_save_file_upload = H_up;
            C.success_save_file_download = H_down;
            C.get_send_gift_inven_index = H_get_sgi;
            C.set_send_gift_inven_index = H_set_sgi;
            C.create_cash_item_list_struct = H_ccil;
            C.create_package_item_struct = H_cpi;
            C.get_package_item_temp_struct = H_pkglist;
            C.net_close_socket1 = H_close;
            C.set_net_handle_result = H_sgr;
            C.free_cash_dungeon_info = H_fcdi;
            C.init_cash_dungeon_monster_count = H_cimc;
            C.free_cash_dungeon_struct = H_fcds;
            C.create_cash_dungeon_struct = H_ccds;
            C.handle_cash_dungeon_question = H_hcdq;
            C.get_cash_dungeon_play_struct = H_play;
            C.check_package_item = H_ckpkg;
            C.get_package_item_index = H_pkgidx;
            C.set_package_item_info = H_spi;
            C.item_use_first_idx = H_iufi;
            C.use_item = H_useit;
            C.set_popup_type = H_ptype;
            C.set_popup_next_step_type = H_pnext;
            C.set_popup_info = H_pinfo;
            C.set_select_index = H_sel;
            C.change_in_game_menu = H_menu;
            C.save_data_fn = H_sdata;
            C.save_list_fn = H_slist;
            C.set_unit_status = H_ustat;
            C.c_o_t_p = H_cotp;
            C.search_empty_idx = H_sei;
            C.put_item_to_inven = H_pti;
            C.get_item_inven_type = H_iit;
            C.remove_item_from_inven = H_rmi;
            C.remove_item_from_inven_use_idx = H_rmiu;
            C.set_game_status_game_playing = H_playing;
            C.set_game_play_status = H_playst;
            C.set_game_status_game_menu = H_gsmenu;
            C.msg_7922c = &msgp;
            C.n_79238 = &g79238;
            C.cnt_79274 = cnt79274;
            C.n_79304 = &g79304;
            C.s8_792f8 = &g792f8;
            C.s8_79310 = &g79310;
            C.p_792e8 = &inv_slot;
            C.p_79314 = &inv2_slot;
            C.p_79318 = &unit_slot;
            C.b_7931c = &g7931c;
            C.n_79320 = &g79320;
            C.p_79328 = &u16_slot;
            C.cis_one = &cis_val;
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
            hexdump("N", net, 0x90);
            printf("T %d\n", trio);
        } else if (!strcmp(cmd, "wdb")) {
            int off;
            uint8_t *p;

            scanf("%i", &off);
            p = save_make_write_data_buffer(&C, off);
            printf("P %d\n", p ? (int)(p - net) : -1);
            hexdump("W", net + 0x24, 0x20);
            printf("C %d\n", (int)(int32_t)(net[0x12414] |
                   (net[0x12415] << 8) | (net[0x12416] << 16) |
                   ((int)net[0x12417] << 24)));
        } else if (!strcmp(cmd, "poke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(net + off, &n);
        } else if (!strcmp(cmd, "ipoke")) {
            int off;
            int v;

            scanf("%i %i", &off, &v);
            *(int *)(void *)(net + off) = v;
        } else if (!strcmp(cmd, "cashpoke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(cash + off, &n);
        } else if (!strcmp(cmd, "pkgpoke")) {
            int i, v;

            scanf("%i %i", &i, &v);
            pkglist[i] = v;
        } else if (!strcmp(cmd, "giftpoke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(gift + off, &n);
        } else if (!strcmp(cmd, "rankpoke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(ranking + off, &n);
        } else if (!strcmp(cmd, "cdpoke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(cdstruct + off, &n);
        } else if (!strcmp(cmd, "playpoke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(play + off, &n);
        } else if (!strcmp(cmd, "unitpoke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(unit + off, &n);
        } else if (!strcmp(cmd, "caspoke")) {
            int off, n;

            scanf("%i", &off);
            parse_hex(net + off, &n);
        } else if (!strcmp(cmd, "pkgpoke")) {
            int i, v;

            scanf("%i %i", &i, &v);
            pkglist[i] = v;
        } else if (!strcmp(cmd, "cis")) {
            int v;

            scanf("%i", &v);
            *(uint16_t *)(void *)&cis_val = (uint16_t)v;
        } else if (!strcmp(cmd, "iit")) {
            scanf("%i", &v_iit);
        } else if (!strcmp(cmd, "sei")) {
            scanf("%i", &v_sei);
        } else if (!strcmp(cmd, "iufi")) {
            scanf("%i", &v_iufi);
        } else if (!strcmp(cmd, "useit")) {
            scanf("%i", &v_useit);
        } else if (!strcmp(cmd, "ckpkg")) {
            scanf("%i", &v_ckpkg);
        } else if (!strcmp(cmd, "pkgidx")) {
            scanf("%i", &v_pkgidx);
        } else if (!strcmp(cmd, "cotp")) {
            scanf("%i", &v_cotp);
        } else if (!strcmp(cmd, "pti")) {
            scanf("%i", &v_pti);
        } else if (!strcmp(cmd, "g79234")) {
            scanf("%i", &g79234);
        } else if (!strcmp(cmd, "g79238")) {
            scanf("%i", &g79238);
        } else if (!strcmp(cmd, "cnt")) {
            int i, v;

            scanf("%i %i", &i, &v);
            cnt79274[i] = v;
        } else if (!strcmp(cmd, "g792f8")) {
            int v;

            scanf("%i", &v);
            g792f8 = (int8_t)v;
        } else if (!strcmp(cmd, "idx")) {
            scanf("%i", &select_idx);
        } else if (!strcmp(cmd, "rd")) {
            save_handle_read_data(&C);
            dump_state();
        } else if (!strcmp(cmd, "state")) {
            dump_state();
        } else {
            /* comando desconocido: ignorar */
        }
    }
    return 0;
}
