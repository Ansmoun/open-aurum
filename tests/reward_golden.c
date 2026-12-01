/* Golden de reward.c (getRewardFromTarget @0x50d9c completo: primera
 * mitad + bloque boss + tail). Driver stdin-driven: el test python
 * siembra estado y compara contra un espejo independiente calculado
 * desde el ELF (QUEST_TABLE/DROP_TABLE/REWARD_B4 y GRP releidos del .so).
 *
 * Comandos:
 *   map <w> <h> | block <tx> <ty> | unblock <tx> <ty>
 *   curmap <n>            *(short*)0x110efe
 *   qtype <id> <v>        questTypeTable[0x110dae][id] = v
 *   qkill <idx> <v>       questKillTable[0x110c6e][idx] = v
 *   bonus <v>             *(short*)0x11c576
 *   acc <v>               *(int*)0x11bbf0
 *   inven <max> <cur> <n> <id> <count>   siembra el inventario principal
 *   dropreset | rngreset
 *   bseed <v> | b4state <v> | altflag <v> | ptime <v> | moneyv <v>
 *   party <n>             0x111819 (s8) + array 0x1118bc
 *   unit <a6> <d9> <group> <x92> <x94> <exp> <kind(u+0x12)> <x90(u+0x90)>
 *   reward                reward_get_from_target(unit, env)
 *   dump                  "RS ..." estado canonico
 *
 * Stubs del driver (ya testeados 1:1 en sus goldens propios):
 *   getExp -> suma en hero_exp (levelup_test); getEnemyType -> tabla
 *   @0x778e7 {0,0,0,1,1,1,2,4,0,3,3} (unitpool_test).
 *   time() interpola a 1000000 (TIME_CONST de rng_test.py): los
 *   escenarios del tail consumen RNG real (getRandom siembra
 *   srand48(time+estado) cuando n>0).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#include "reward.h"
#include "gamedata.h"
#include "drop.h"
#include "rng.h"
#include "inventory.h"
#include "kill.h"

time_t time(time_t *t)
{
    (void)t;
    return (time_t)1000000;
}

static unsigned char mapbuf[0x6000];
static unsigned char unit[0x100];
static short qtype[256];
static short qkill[64];
static int acc;
static short bonus;
static short cur_map;
static int hero_exp;
static int kills;
static unsigned char cash_byte;
static unsigned short toast_active, toast_quest, toast_count, toast_timer;
static unsigned char *hero_unit = unit;
static unsigned char boss_flag_a, boss_flag_d;
static unsigned short boss_bump, boss_b, boss_a, boss_seed;
static unsigned char b4_state, b2_alt_flag, last_type;
static int p_time = 0x101d0;
static short money_v;
static unsigned char party_units[8];
static void *party_arr[8];
static signed char party_count;

static void h_add_kill(void)
{
    kill_add();
    kills++;
    printf("KILL\n");
}

static void h_emoticon(unsigned char *f)
{
    (void)f;
    printf("EMO\n");
}

static void h_put_event(unsigned char *f, int a, int b, int c, int d)
{
    (void)f;
    printf("PEV %d %d %d %d\n", a, b, c, d);
}

static void h_end_even(void)
{
    printf("EPT\n");
}

static unsigned char *h_cash(void)
{
    return &cash_byte;
}

static void h_get_exp(unsigned char *u, int amount)
{
    (void)u;
    printf("EXP %d\n", amount);
    hero_exp += amount;
}

static void h_set_simple_info(const char *msg)
{
    printf("SI %s\n", msg);
}

static void h_set_unit_status(void *u, int st)
{
    printf("ST %d %d\n", ((unsigned char *)u)[0], st);
}

static int h_enemy_type(unsigned char *u)
{
    static const signed char tab[11] = {0, 0, 0, 1, 1, 1, 2, 4, 0, 3, 3};
    if (u[0x12] > 0xa)
        return -1;
    return tab[u[0x12]];
}

static int h_eq(void *map, int id, int a2, int a3, int a4, int a5, int a6,
                int a7)
{
    (void)map;
    printf("EQ %d %d %d %d %d %d %d\n", id, a2, a3, a4, a5, a6, a7);
    return 0;
}

static int h_pt(int px, int py, int a2, int a3, int a4)
{
    (void)a2;
    (void)a4;
    printf("PT %d %d %d\n", px, py, a3);
    return a3;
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
    RewardEnv env;
    char cmd[32];
    int k;
    memset(&env, 0, sizeof(env));
    env.map_data = MAP_DATA;
    env.field_map = mapbuf;
    env.toast_active = &toast_active;
    env.toast_quest = &toast_quest;
    env.toast_count = &toast_count;
    env.toast_timer = &toast_timer;
    env.cur_map_id = &cur_map;
    env.quest_type_table = qtype;
    env.quest_kill_table = qkill;
    env.exp_accumulator = &acc;
    env.bonus_v = &bonus;
    env.hero_slot = &hero_unit;
    env.add_kill = h_add_kill;
    env.quest_emoticon = h_emoticon;
    env.put_event = h_put_event;
    env.end_even_play_time = h_end_even;
    env.cash_play_struct = h_cash;
    env.get_exp = h_get_exp;
    env.decide_rate = rng_decide_rate;
    env.search_inven = inven_search_item_from_inven;
    env.set_drop_item = drop_set_item;
    env.enemy_type = h_enemy_type;
    env.boss_flag_a = &boss_flag_a;
    env.boss_flag_d = &boss_flag_d;
    env.boss_bump = &boss_bump;
    env.boss_b = &boss_b;
    env.boss_a = &boss_a;
    env.boss_seed = &boss_seed;
    env.b4_state = &b4_state;
    env.b2_alt_flag = &b2_alt_flag;
    env.last_type = &last_type;
    env.p_time = &p_time;
    env.money_v = &money_v;
    env.party = party_arr;
    env.party_count = &party_count;
    env.set_unit_status = h_set_unit_status;
    env.set_simple_info = h_set_simple_info;
    env.set_drop_item_for_equip = h_eq;
    for (k = 0; k < 8; k++) {
        party_units[k] = (unsigned char)k;
        party_arr[k] = &party_units[k];
    }
    drop_hook_set_for_equip = h_eq;
    drop_hook_create_particle = h_pt;
    while (scanf("%31s", cmd) == 1) {
        if (!strcmp(cmd, "map")) {
            int w, h;
            if (scanf("%d %d", &w, &h) != 2)
                return 1;
            memset(mapbuf, 0, sizeof(mapbuf));
            mapbuf[0x5155] = (unsigned char)w;
            mapbuf[0x5156] = (unsigned char)h;
        } else if (!strcmp(cmd, "block") || !strcmp(cmd, "unblock")) {
            int tx, ty;
            if (scanf("%d %d", &tx, &ty) != 2)
                return 1;
            mapbuf[tx * 0x33 + ty + 0xd] = cmd[0] == 'b' ? 1 : 0;
        } else if (!strcmp(cmd, "curmap")) {
            int t;
            if (scanf("%d", &t) != 1)
                return 1;
            cur_map = (short)t;
        } else if (!strcmp(cmd, "qtype")) {
            int id, v;
            if (scanf("%d %d", &id, &v) != 2)
                return 1;
            qtype[id] = (short)v;
        } else if (!strcmp(cmd, "qkill")) {
            int idx, v;
            if (scanf("%d %d", &idx, &v) != 2)
                return 1;
            qkill[idx] = (short)v;
        } else if (!strcmp(cmd, "bonus")) {
            int t;
            if (scanf("%d", &t) != 1)
                return 1;
            bonus = (short)t;
        } else if (!strcmp(cmd, "acc")) {
            if (scanf("%d", &acc) != 1)
                return 1;
        } else if (!strcmp(cmd, "inven")) {
            int max, cur, n, id, count, i;
            if (scanf("%d %d %d %d %d", &max, &cur, &n, &id, &count) != 5)
                return 1;
            memset(inven_main, 0, sizeof(inven_main));
            inven_main_max_size = (unsigned char)max;
            inven_main_cur_size = (unsigned char)cur;
            for (i = 0; i < n; i++) {
                inven_main[i][0] = (unsigned char)(id & 0xFF);
                inven_main[i][1] = (unsigned char)((id >> 8) & 0xFF);
                inven_main[i][2] = (unsigned char)(count & 0xFF);
                inven_main[i][3] = (unsigned char)((count >> 8) & 0xFF);
            }
        } else if (!strcmp(cmd, "dropreset")) {
            memset(drop_array, 0, sizeof(drop_array));
            drop_flag_any = 0;
        } else if (!strcmp(cmd, "rngreset")) {
            static const unsigned int seed0[16] = {
                0x20u, 0x10u, 0x1u, 0xc1u, 0x15du, 0xc8u, 0x324u, 0x929u,
                0xcafu, 0x11ecu, 0xd5cu, 0x16a9u, 0x926u, 0xb43u, 0xe00u,
                0x573u};
            memcpy(rng_state_tab, seed0, sizeof(seed0));
            rng_state_idx = 0;
        } else if (!strcmp(cmd, "bseed")) {
            int t;
            if (!read_num(&t))
                return 1;
            boss_seed = (unsigned short)t;
        } else if (!strcmp(cmd, "b4state")) {
            int t;
            if (!read_num(&t))
                return 1;
            b4_state = (unsigned char)t;
        } else if (!strcmp(cmd, "altflag")) {
            int t;
            if (!read_num(&t))
                return 1;
            b2_alt_flag = (unsigned char)t;
        } else if (!strcmp(cmd, "ptime")) {
            int t;
            if (!read_num(&t))
                return 1;
            p_time = t;
        } else if (!strcmp(cmd, "moneyv")) {
            int t;
            if (!read_num(&t))
                return 1;
            money_v = (short)t;
        } else if (!strcmp(cmd, "party")) {
            int t;
            if (!read_num(&t))
                return 1;
            party_count = (signed char)t;
        } else if (!strcmp(cmd, "unit")) {
            int a6, d9, grp, x92, x94, exp, kind, x90;
            if (scanf("%d %d %d %d %d %d %d %d", &a6, &d9, &grp, &x92,
                      &x94, &exp, &kind, &x90) != 8)
                return 1;
            memset(unit, 0, sizeof(unit));
            unit[0xa6] = (unsigned char)(a6 & 0xFF);
            unit[0xa7] = (unsigned char)((a6 >> 8) & 0xFF);
            unit[0xd9] = (unsigned char)d9;
            unit[2] = (unsigned char)(grp & 0xFF);
            unit[3] = (unsigned char)((grp >> 8) & 0xFF);
            unit[0x90] = (unsigned char)(x90 & 0xFF);
            unit[0x91] = (unsigned char)((x90 >> 8) & 0xFF);
            unit[0x92] = (unsigned char)(x92 & 0xFF);
            unit[0x93] = (unsigned char)((x92 >> 8) & 0xFF);
            unit[0x94] = (unsigned char)(x94 & 0xFF);
            unit[0x95] = (unsigned char)((x94 >> 8) & 0xFF);
            unit[0x88] = (unsigned char)(exp & 0xFF);
            unit[0x89] = (unsigned char)((exp >> 8) & 0xFF);
            unit[0x8a] = (unsigned char)((exp >> 16) & 0xFF);
            unit[0x8b] = (unsigned char)((exp >> 24) & 0xFF);
            unit[0x12] = (unsigned char)kind;
        } else if (!strcmp(cmd, "reward")) {
            reward_get_from_target(unit, &env);
        } else if (!strcmp(cmd, "kind")) {
            int t;
            if (!read_num(&t))
                return 1;
            kill_set_kind(t);
        } else if (!strcmp(cmd, "kframe")) {
            int t;
            if (!read_num(&t))
                return 1;
            kill_dbg_frame(t);
        } else if (!strcmp(cmd, "cashinit")) {
            kill_cash_init();
        } else if (!strcmp(cmd, "cashtotal")) {
            int t;
            if (!read_num(&t))
                return 1;
            printf("TOT %d\n", kill_cash_total(t));
        } else if (!strcmp(cmd, "kdump")) {
            unsigned char *st = kill_dbg_state();
            unsigned char *cash = kill_dbg_cash();
            printf("KS streak=%u sa=%u ff=%u cnt=%d cash=%u,%u,%u\n",
                   *(unsigned short *)(void *)(st + 0xa), st[2], st[0],
                   kill_get_counter(kill_get_kind()),
                   cash[0], cash[1], cash[2]);
        } else if (!strcmp(cmd, "dump")) {
            int i;
            printf("RS cur=%d act=%u q=%u cnt=%u tim=%u acc=%d v=%d "
                   "hexp=%d kills=%d cash=%u bA=%u bB=%u bump=%u fa=%u "
                   "fd=%u seed=%u b4=%u alt=%u lt=%u pt=%d mv=%d",
                   cur_map, toast_active, toast_quest, toast_count,
                   toast_timer, acc, bonus, hero_exp, kills,
                   (unsigned)cash_byte, boss_a, boss_b, boss_bump,
                   boss_flag_a, boss_flag_d, boss_seed, b4_state,
                   b2_alt_flag, last_type, p_time, money_v);
            for (i = 0; i < 150; i++)
                printf(" %d", qtype[i]);
            for (i = 0; i < 40; i++)
                printf(" %d", qkill[i]);
            for (i = 0; i < DROP_ARRAY_SLOTS; i++)
                printf(" %d,%u,%u,%u", drop_array[i].id, drop_array[i].px,
                       drop_array[i].py, drop_array[i].count);
            printf("\n");
        } else {
            return 2;
        }
    }
    return 0;
}
