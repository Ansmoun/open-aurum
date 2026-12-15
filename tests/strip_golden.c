/* Golden de stripItemInven @0x5f874 y stripItem @0x5f9b8 (u284). El
 * test python compara contra un espejo desde el asm (contract_inventario
 * §4.2, contract_items §6.1).
 *
 * Uso:
 *   strip_golden_bin sin <slot> <id> <cur> <max> <cs> <cwt> <occ>
 *   strip_golden_bin sit <slot> <id> <cs> <cwt>
 * occ = nº de slots ocupados de main inven (ids 5..). Salida:
 * "ret|log|cur|eqid|wtype|dst0..11hex" (sit: dst=-).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"

#define NSLOT 8

static unsigned char equip[NSLOT * 0x6a];
static unsigned char main_inv[NSLOT * 0x6a];
static unsigned char cur_size, max_size, wtype;
static InvenStripEnv env;
static int env_cs, env_cwt;

static int h_cst(const void *u)
{
    (void)u;
    return env_cs;
}

static int h_cwt(const void *u)
{
    (void)u;
    return env_cwt;
}

static void noop1(const void *u) { (void)u; }
static void noop2(const void *u, int v) { (void)u; (void)v; }

/* tabla sintética 4 records de 8 (0x110024 es .bss, runtime) */
static unsigned char hc_tab[4 * 8];

static void setup(int cs, int cwt)
{
    memset(&env, 0, sizeof env);
    env.equip_inven = equip;
    env.main_item_inven = main_inv;
    env.main_cur_size = &cur_size;
    env.main_max_size = &max_size;
    env.hero_charset = hc_tab;
    env.current_weapon_type = &wtype;
    env.get_char_set_type = h_cst;
    env.get_current_weapon_type = h_cwt;
    env.free_my_helmet = noop1;
    env.free_my_sword = noop1;
    env.free_my_shield = noop1;
    env.change_armor = noop2;
    env.change_righthand = noop2;
    env.change_lefthand = noop2;
    env.change_boots = noop2;
    env.change_etclayer = noop2;
    env.change_head = noop2;
    env.change_body = noop2;
    env.change_set_anim = noop2;
    env.reset_my_stat = noop1;
    env_cs = cs;
    env_cwt = cwt;
}

static void fill_hc(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        hc_tab[i * 8 + 0] = (unsigned char)(i * 3);
        hc_tab[i * 8 + 1] = 0;
        hc_tab[i * 8 + 2] = (unsigned char)(i + 7);
        hc_tab[i * 8 + 3] = 0;
        hc_tab[i * 8 + 4] = (unsigned char)(i + 50);
        hc_tab[i * 8 + 5] = 0;
        hc_tab[i * 8 + 6] = (unsigned char)(i + 1);
        hc_tab[i * 8 + 7] = 0;
    }
}

static void dump_dst(int slot)
{
    int i;

    for (i = 0; i < 0x12; i++)
        printf("%02x", main_inv[0x6a * slot + i]);
}

int main(int argc, char **argv)
{
    int slot, id, cur, max, cs, cwt, occ, r, i;

    fill_hc();
    if (argc < 2)
        return 2;
    if (!strcmp(argv[1], "sin")) {
        if (argc != 9)
            return 2;
        slot = (int)strtol(argv[2], 0, 0);
        id = (int)strtol(argv[3], 0, 0);
        cur = (int)strtol(argv[4], 0, 0);
        max = (int)strtol(argv[5], 0, 0);
        cs = (int)strtol(argv[6], 0, 0);
        cwt = (int)strtol(argv[7], 0, 0);
        occ = (int)strtol(argv[8], 0, 0);
        memset(equip, 0, sizeof equip);
        memset(main_inv, 0, sizeof main_inv);
        for (i = 0; i < NSLOT; i++) {
            short eid = i < occ ? (short)(5 + i) : -1;

            equip[i * 0x6a] = (unsigned char)(eid & 0xff);
            equip[i * 0x6a + 1] = (unsigned char)((eid >> 8) & 0xff);
            main_inv[i * 0x6a] = (unsigned char)(eid & 0xff);
            main_inv[i * 0x6a + 1] = (unsigned char)((eid >> 8) & 0xff);
        }
        if (slot >= 0 && slot < NSLOT) {
            equip[slot * 0x6a] = (unsigned char)(id & 0xff);
            equip[slot * 0x6a + 1] = (unsigned char)((id >> 8) & 0xff);
            equip[slot * 0x6a + 0x12] = (unsigned char)(id & 0x7f);
        }
        cur_size = (unsigned char)cur;
        max_size = (unsigned char)max;
        wtype = 0xee;
        setup(cs, cwt);
        r = inven_strip_item_inven((void *)0x1000, slot, &env);
        printf("%d|", r);
        for (i = 0; i < env.log_n; i++)
            printf(i ? ",%d" : "%d", env.log[i]);
        printf("|%d|%d|%d|", cur_size, wtype,
               (short)(equip[0x6a * ((slot >= 0 && slot < NSLOT) ? slot
                                 : 0)] |
                       (equip[0x6a * ((slot >= 0 && slot < NSLOT) ? slot
                                      : 0) + 1] << 8)));
        dump_dst(occ < NSLOT ? occ : 0);
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "sit")) {
        if (argc != 6)
            return 2;
        slot = (int)strtol(argv[2], 0, 0);
        id = (int)strtol(argv[3], 0, 0);
        cs = (int)strtol(argv[4], 0, 0);
        cwt = (int)strtol(argv[5], 0, 0);
        (void)cur; (void)max; (void)occ;
        memset(equip, 0, sizeof equip);
        for (i = 0; i < NSLOT; i++) {
            equip[i * 0x6a] = 0xff;
            equip[i * 0x6a + 1] = 0xff;
        }
        if (slot >= 0 && slot < NSLOT) {
            equip[slot * 0x6a] = (unsigned char)(id & 0xff);
            equip[slot * 0x6a + 1] = (unsigned char)((id >> 8) & 0xff);
        }
        wtype = 0xee;
        setup(cs, cwt);
        inven_strip_item((void *)0x1000, slot, &env);
        printf("v|");
        for (i = 0; i < env.log_n; i++)
            printf(i ? ",%d" : "%d", env.log[i]);
        printf("|%d|\n", wtype);
        return 0;
    }
    return 2;
}
