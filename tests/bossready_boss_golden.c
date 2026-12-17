/* Golden u-BM5.88: efecto de preparación de ataque del boss
 * (contract_combate §10.1). Port 1:1 de callBossReadyAttackEffect
 * @0x5caa0 (boss.c, boss_call_ready_attack_effect). Driver stdin:
 *   skn <v> | ph <v> | ub <idx> <off> <v> | uw <idx> <off> <v>
 *   call b <idx> <arg2> | hnd <v> | etf <v> | dump
 * Hooks: ETF <tipo> (getEffectTotalFrame 0x66b58, retorno = etf),
 * CEO <x> <y> <flag> <dir> <tipo> <total> (createEffectObject 0x66c64).
 * getBossDataValue es el port real (boss_data_value, bossanim.c).
 * Regla del driver: strtol(tok(), 0, 0) en locales con nombre. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "boss.h"
#include "audio.h"

static int boss_skill_num_buf;
static signed char phase_buf;
static uint8_t units_buf[2 * 0x1e0];
static int hnd_val = 0x77;
static int etf_val = 0x30;

static unsigned char *unit_at(int idx)
{
    return units_buf + (size_t)idx * 0x1e0;
}

static int h_etf(void *ud, int type)
{
    (void)ud;
    printf("ETF %d\n", type);
    return etf_val;
}

static int h_ceo(void *ud, int x, int y, int flag, int dir, int type,
                 int total)
{
    (void)ud;
    printf("CEO %d %d %d %d %d %d\n", x, y, flag, dir, type, total);
    return hnd_val;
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

void audio_play_bgm(Audio *a, int id)
{
    (void)a;
    (void)id;
}

void audio_play_sfx(Audio *a, int id)
{
    (void)a;
    (void)id;
}

int main(void)
{
    BossReadyFxEnv env;
    char line[512];

    memset(units_buf, 0, sizeof(units_buf));
    memset(&env, 0, sizeof(env));
    env.boss_skill_num = &boss_skill_num_buf;
    env.phase = &phase_buf;
    env.effect_total_frame = h_etf;
    env.create_effect_object = h_ceo;
    while (fgets(line, sizeof(line), stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (strcmp(c, "skn") == 0) {
            boss_skill_num_buf = num();
        } else if (strcmp(c, "ph") == 0) {
            phase_buf = (signed char)num();
        } else if (strcmp(c, "hnd") == 0) {
            hnd_val = num();
        } else if (strcmp(c, "etf") == 0) {
            etf_val = num();
        } else if (strcmp(c, "ub") == 0) {
            int idx = num();
            int off = num();

            unit_at(idx)[off] = (uint8_t)num();
        } else if (strcmp(c, "uw") == 0) {
            int idx = num();
            int off = num();

            *(uint16_t *)(unit_at(idx) + off) = (uint16_t)num();
        } else if (strcmp(c, "call") == 0) {
            int idx = num();
            int arg = num();

            boss_call_ready_attack_effect(&env, unit_at(idx), arg);
        } else if (strcmp(c, "dump") == 0) {
            printf("D %d %d %d %d\n", boss_skill_num_buf, phase_buf,
                   *(int *)(unit_at(0) + 0x20),
                   *(int *)(unit_at(0) + 0x24));
        }
    }
    return 0;
}
