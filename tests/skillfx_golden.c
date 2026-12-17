/* Golden u-BM5.87: skill effects (contract_combate §7.1/§7.2).
 * Port 1:1 de createSkillScreenEffect @0x56ad8 y createSkillEffect
 * @0x56b5c (combat.c, combat_create_skill_screen_effect /
 * combat_create_skill_effect). Driver stdin:
 *   fxb <skill> <i> <v> | tyb <skill> <i> <v> | mvb <skill> <i> <v>
 *   vwb <skill> <i> <v> | hit <skill> <v>
 *   srow <fila> <skill> | sst <fila> <f> <v> | cidx <idx> <v>
 *   cset <i> <v> | alpha <idx> <v> | ftot <idx> <v>
 *   skip <j> <id> <frame> | hnd <v> | etf <v>
 *   ub <idx> <off> <v> | uw <idx> <off> <v>
 *   call se <idx> <frame> | call ce <idx> <frame> | dump
 * Hooks: SE <tipo> <modo> <color> <nivel> <dur> (setScreenEffect
 * 0x67904), CEO <a1> <a2> <view> <a4> <tipo> <dur> (createEffectObject
 * 0x66c64, retorno = hnd), ETF <tipo> (getEffectTotalFrame 0x66b58,
 * retorno = etf). skipMakeEffect es el port real (effectstate).
 * Regla del driver: strtol(tok(), 0, 0) en locales con nombre. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "combat.h"
#include "effectstate.h"

#define N_SKILL 8

static unsigned char fdata[N_SKILL * 0x28];
static short tdata[N_SKILL * 0x28];
static unsigned char mdata[N_SKILL * 0x28];
static unsigned char vdata[N_SKILL * 0x28];
static short hdata[N_SKILL * 9];
static unsigned char stbl[3];
static unsigned char startbl[15];
static unsigned int cset[8];
static signed char cidx[15];
static short atbl[15];
static signed char ttbl[15];
static short skip_tab[4 * 4];
static uint8_t units_buf[2 * 0x1e0];
static int hnd_val = -1;
static int etf_val = 0x66;

static unsigned char *unit_at(int idx)
{
    return units_buf + (size_t)idx * 0x1e0;
}

static void h_se(void *ud, int tipo, int modo, int color, int nivel,
                 int dur)
{
    (void)ud;
    printf("SE %d %d %d %d %d\n", tipo, modo, color, nivel, dur);
}

static int h_ceo(void *ud, int a1, int a2, int view, int a4, int type,
                 int dur)
{
    (void)ud;
    printf("CEO %d %d %d %d %d %d\n", a1, a2, view, a4, type, dur);
    return hnd_val;
}

static int h_etf(void *ud, int type)
{
    (void)ud;
    printf("ETF %d\n", type);
    return etf_val;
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
    CombatSkillFxEnv env;
    EffectState estate;
    char line[512];

    memset(units_buf, 0, sizeof(units_buf));
    memset(&estate, 0, sizeof(estate));
    memset(&env, 0, sizeof(env));
    estate.g_skip_tab = skip_tab;
    env.fx_skill_tbl = stbl;
    env.fx_start_tbl = startbl;
    env.fx_color_set = cset;
    env.fx_color_tbl = cidx;
    env.fx_alpha_tbl = atbl;
    env.fx_total_tbl = ttbl;
    env.frame_data = fdata;
    env.frame_type_data = tdata;
    env.moving_data = mdata;
    env.hit_data = hdata;
    env.view_data = vdata;
    env.estate = &estate;
    env.set_screen_effect = h_se;
    env.create_effect_object = h_ceo;
    env.effect_total_frame = h_etf;
    while (fgets(line, sizeof(line), stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (strcmp(c, "fxb") == 0) {
            int s = num();
            int i = num();

            fdata[s * 0x28 + i] = (uint8_t)num();
        } else if (strcmp(c, "tyb") == 0) {
            int s = num();
            int i = num();

            tdata[s * 0x28 + i] = (short)num();
        } else if (strcmp(c, "mvb") == 0) {
            int s = num();
            int i = num();

            mdata[s * 0x28 + i] = (uint8_t)num();
        } else if (strcmp(c, "vwb") == 0) {
            int s = num();
            int i = num();

            vdata[s * 0x28 + i] = (uint8_t)num();
        } else if (strcmp(c, "hit") == 0) {
            int s = num();

            hdata[s * 9] = (short)num();
        } else if (strcmp(c, "srow") == 0) {
            int r = num();

            stbl[r] = (uint8_t)num();
        } else if (strcmp(c, "sst") == 0) {
            int r = num();
            int f = num();

            startbl[r * 5 + f] = (uint8_t)num();
        } else if (strcmp(c, "cidx") == 0) {
            int i = num();

            cidx[i] = (signed char)num();
        } else if (strcmp(c, "cset") == 0) {
            int i = num();

            cset[i] = (unsigned int)num();
        } else if (strcmp(c, "alpha") == 0) {
            int i = num();

            atbl[i] = (short)num();
        } else if (strcmp(c, "ftot") == 0) {
            int i = num();

            ttbl[i] = (signed char)num();
        } else if (strcmp(c, "skip") == 0) {
            int j = num();
            int id = num();

            skip_tab[j * 4] = (short)id;
            skip_tab[j * 4 + 3] = (short)num();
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
            char *w = tok();

            if (strcmp(w, "se") == 0) {
                int idx = num();
                int fr = num();

                combat_create_skill_screen_effect(&env,
                                                  unit_at(idx), fr);
            } else if (strcmp(w, "ce") == 0) {
                int idx = num();
                int fr = num();

                combat_create_skill_effect_env(&env, unit_at(idx), fr);
            }
        } else if (strcmp(c, "dump") == 0) {
            int i;

            printf("C %d", unit_at(0)[0x30]);
            for (i = 0; i < 4; i++)
                printf(" %d", *(int *)(unit_at(0) + 0x34 + i * 4));
            printf("\n");
        }
    }
    return 0;
}
