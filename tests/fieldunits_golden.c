/* Golden u-BM5.85: cluster unidades en campo (contract_combate §12).
 * Port 1:1 de checkAndRemoveWarUnitToTarget @0x47088,
 * clearUnitPosition @0x23624, closeUnitBetweenO @0x47b22,
 * closeUnitBetweenUP @0x47cd0 y destroyMonster @0x49338 (unitpool.c,
 * unitpool_*). Driver stdin:
 *   cnt <type> <v> | ent <type> <i> <idx> | uw <idx> <off> <v>
 *   ub <idx> <off> <v> | rows <v> | cols <v> | cell <i> <j> <v>
 *   call c | call p | call o <idx> <x> <y> <radio>
 *   call up <idx> <x> <y> <radio> | call m <arg> | dump
 * returnUnitToPool emite RET (hook, fn real sin port); setUnitStatus
 * es la port real (unit_set_status): el estado queda en el dump
 * (+0x96 status, +0xac frame). Los slots de unit_index guardan
 * INDICES (u[0]). Regla del driver: strtol(tok(), 0, 0) en locales
 * con nombre. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "unitpool.h"
#include "unitstat.h"

static uint8_t counts_buf[4];
static uint8_t list_buf[0x140];
static uint8_t units_buf[0x28 * 0x1e0];
static uint8_t board_buf[0x5200];
static uint8_t pause_buf;

static unsigned char *unit_at(int idx)
{
    return units_buf + (size_t)idx * 0x1e0;
}

static void h_ret(unsigned char *u)
{
    printf("RET %d\n", u[0]);
    u[0xd8] = 0;
}

static int h_rng(int n)
{
    (void)n;
    return 0;
}

static int h_is_hero(UnitStat *u)
{
    (void)u;
    return 0;
}

static void h_spawn(void *unit, int event, int count)
{
    (void)unit;
    (void)event;
    (void)count;
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static int num(void)
{
    return (int)strtol(tok(), 0, 0);
}

const unsigned char *openimgs_get(int i, int *w, int *h)
{
    (void)i;
    *w = 0;
    *h = 0;
    return 0;
}

void openimgs_load(const char *assets_root)
{
    (void)assets_root;
}

void audio_play_bgm(void *a, int id)
{
    (void)a;
    (void)id;
}

void audio_play_sfx(void *a, int id)
{
    (void)a;
    (void)id;
}

int main(void)
{
    UnitStatHooks stat_hooks;
    UnitPoolEnv env;
    char line[512];

    memset(counts_buf, 0, sizeof(counts_buf));
    memset(list_buf, 0, sizeof(list_buf));
    memset(units_buf, 0, sizeof(units_buf));
    memset(board_buf, 0, sizeof(board_buf));
    memset(&stat_hooks, 0, sizeof(stat_hooks));
    memset(&env, 0, sizeof(env));
    stat_hooks.rng = h_rng;
    stat_hooks.is_hero_unit = h_is_hero;
    stat_hooks.spawn_monster = h_spawn;
    env.unit_counts = counts_buf;
    env.unit_index = list_buf;
    env.units = units_buf;
    env.field_map = board_buf;
    env.pause_byte = &pause_buf;
    env.status_hooks = &stat_hooks;
    env.return_unit_to_pool = h_ret;
    while (fgets(line, sizeof(line), stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (strcmp(c, "cnt") == 0) {
            int t = num();

            counts_buf[t] = (uint8_t)num();
        } else if (strcmp(c, "ent") == 0) {
            int t = num();
            int i = num();

            *(uint32_t *)(list_buf + t * 0xa0 + i * 4) =
                (uint32_t)num();
        } else if (strcmp(c, "uw") == 0) {
            int idx = num();
            int off = num();

            *(uint16_t *)(unit_at(idx) + off) = (uint16_t)num();
        } else if (strcmp(c, "ub") == 0) {
            int idx = num();
            int off = num();

            unit_at(idx)[off] = (uint8_t)num();
        } else if (strcmp(c, "rows") == 0) {
            board_buf[0x5155] = (uint8_t)num();
        } else if (strcmp(c, "cols") == 0) {
            board_buf[0x5156] = (uint8_t)num();
        } else if (strcmp(c, "cell") == 0) {
            int i = num();
            int j = num();

            board_buf[0x472c + 0x33 * i + j] = (uint8_t)num();
        } else if (strcmp(c, "call") == 0) {
            char w = tok()[0];

            if (w == 'c')
                unitpool_check_and_remove_war_unit_to_target_env(&env);
            else if (w == 'p')
                unitpool_clear_unit_position(&env);
            else if (w == 'o') {
                int idx = num();
                int x = num();
                int y = num();

                printf("O %d\n",
                       unitpool_close_unit_between_o(unit_at(idx),
                                                     x, y, num()));
            } else if (w == 'u') {
                int idx = num();
                int x = num();
                int y = num();

                printf("UP %d\n",
                       unitpool_close_unit_between_up(unit_at(idx),
                                                      x, y, num()));
            } else if (w == 'm') {
                int arg = num();

                unitpool_destroy_monster_env(&env, arg);
            }
        } else if (strcmp(c, "dump") == 0) {
            int i;

            printf("C %d %d %d %d\n", counts_buf[0], counts_buf[1],
                   counts_buf[2], counts_buf[3]);
            printf("L");
            for (i = 0; i < 4; i++)
                printf(" %d",
                       (int)*(uint32_t *)(list_buf + 0xa0 + i * 4));
            printf("\nU");
            for (i = 0; i < 4; i++)
                printf(" %d/%d", unit_at(i)[0x96], unit_at(i)[0xd8]);
            printf("\nB");
            for (i = 0; i < 4; i++)
                printf(" %d", board_buf[0x472c + i]);
            printf("\n");
        }
    }
    return 0;
}
