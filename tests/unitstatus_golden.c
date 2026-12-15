/* Golden de unitstatus.c: setUnitStatus @0x58df0, setSimpleInfo @0x4bf24,
 * endEvenPlayTime @0x261c8 y getCashDungeonPlayStruct @0x50d90. El test
 * python (unitstatus_test.py) compara contra un espejo independiente
 * escrito desde el asm (capstone 0x58df0..0x58ec0, 0x4bf24..0x4bf38,
 * 0x261c8..0x261d4, 0x50d90..0x50d96).
 *
 * Comandos:
 *   uinit                  unit a 0
 *   ub <off> <v>           byte del unit
 *   uh <off> <v>           short del unit
 *   uw <off> <v>           word del unit
 *   hero <v>               resultado del hook isHeroUnit
 *   heroflag <v>           byte global 0x110a0d
 *   rngreset               siembra el xorshift (getRandom/decide reales)
 *   setst <status>         unitstatus_set(unit, status, env)
 *   bwe <effect>           unitstatus_set_base_weapon_effect(unit, effect, env)
 *   si <texto>             info_set_simple_info(buf, texto)
 *   eeptset <f> <t>        siembra la struct 0x10e940 {u8; int}
 *   eept                   info_end_even_play_time
 *   cashset <v>            *(int*)0x11018e = v
 *   cashget                info_get_cash_play_struct
 *   dump                   "US ..." estado canonico
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "unitstatus.h"
#include "rng.h"

static unsigned char unit[0x100];
static unsigned char sibuf[0x80];
static unsigned char efbuf[8];
static int cash_global;
static int hero_result;
static unsigned char hero_flag;
static char cashbuf[32];

static int h_is_hero(unsigned char *u)
{
    (void)u;
    return hero_result;
}

static int read_num(int *out)
{
    char tok[32];
    if (scanf("%31s", tok) != 1)
        return 0;
    *out = (int)strtol(tok, 0, 0);
    return 1;
}

int main(void)
{
    UnitStatusEnv env;
    char cmd[32];
    strcpy(cashbuf, "0");
    memset(&env, 0, sizeof(env));
    env.is_hero = h_is_hero;
    env.hero_flag = &hero_flag;
    while (scanf("%31s", cmd) == 1) {
        if (!strcmp(cmd, "uinit")) {
            memset(unit, 0, sizeof(unit));
        } else if (!strcmp(cmd, "ub")) {
            int off, v;
            if (!read_num(&off) || !read_num(&v))
                return 1;
            unit[off] = (unsigned char)v;
        } else if (!strcmp(cmd, "uh")) {
            int off, v;
            if (!read_num(&off) || !read_num(&v))
                return 1;
            *(unsigned short *)(unit + off) = (unsigned short)v;
        } else if (!strcmp(cmd, "uw")) {
            int off, v;
            if (!read_num(&off) || !read_num(&v))
                return 1;
            *(int *)(unit + off) = v;
        } else if (!strcmp(cmd, "hero")) {
            if (!read_num(&hero_result))
                return 1;
        } else if (!strcmp(cmd, "heroflag")) {
            int t;
            if (!read_num(&t))
                return 1;
            hero_flag = (unsigned char)t;
        } else if (!strcmp(cmd, "rngreset")) {
            static const unsigned int seed0[16] = {
                0x20u, 0x10u, 0x1u, 0xc1u, 0x15du, 0xc8u, 0x324u, 0x929u,
                0xcafu, 0x11ecu, 0xd5cu, 0x16a9u, 0x926u, 0xb43u, 0xe00u,
                0x573u};
            memcpy(rng_state_tab, seed0, sizeof(seed0));
            rng_state_idx = 0;
        } else if (!strcmp(cmd, "setst")) {
            int st;
            if (!read_num(&st))
                return 1;
            unitstatus_set(unit, st, &env);
        } else if (!strcmp(cmd, "bwe")) {
            int eff;
            if (!read_num(&eff))
                return 1;
            unitstatus_set_base_weapon_effect(unit, eff, &env);
        } else if (!strcmp(cmd, "si")) {
            char tok[64];
            if (scanf("%63s", tok) != 1)
                return 1;
            memset(sibuf, 0, sizeof(sibuf));
            info_set_simple_info(sibuf, tok);
        } else if (!strcmp(cmd, "eeptset")) {
            int f, t;
            if (scanf("%d %d", &f, &t) != 2)
                return 1;
            memset(efbuf, 0, sizeof(efbuf));
            efbuf[0] = (unsigned char)f;
            *(int *)(efbuf + 4) = t;
        } else if (!strcmp(cmd, "eept")) {
            info_end_even_play_time(efbuf);
        } else if (!strcmp(cmd, "cashset")) {
            if (!read_num(&cash_global))
                return 1;
        } else if (!strcmp(cmd, "cashget")) {
            void *p = info_get_cash_play_struct(&cash_global);
            sprintf(cashbuf, "%lu", (unsigned long)p);
            printf("CASH %lu\n", (unsigned long)p);
        } else if (!strcmp(cmd, "dump")) {
            int i;
            printf("US ac=%u c9=%u ca=%u cc=%d d0=%d d4=%u d5=%u x14=%d "
                   "st=%d hf=%u ef=%u,%d cash=%s buf=",
                   *(unsigned short *)(unit + 0xac), unit[0xc9], unit[0xca],
                   *(int *)(unit + 0xcc), *(int *)(unit + 0xd0),
                   unit[0xd4], unit[0xd5],
                   *(int *)(unit + 0x14), (signed char)unit[0x96],
                   hero_flag, efbuf[0], *(int *)(efbuf + 4), cashbuf);
            for (i = 0; i < 0x44; i++)
                printf("%02x", sibuf[i]);
            printf("\n");
        } else {
            return 2;
        }
    }
    return 0;
}
