/* Golden de callBossReadyAttackEffect @0x5caa0 (u549). Driver
 * stdin-driven; espejo en tests/bossready_test.py.
 *
 * Comandos:
 *   boss <tipo> <fase> <x> <y> <dir>   record de boss: +2 s16 tipo,
 *                                      +0 s8 fase, +0x92 s16 x,
 *                                      +0x94 s16 y, +0x97 s8 dir
 *   arg2 <v>                           segundo argumento
 *   bsn <v>                            bossSkillNum (defecto 0)
 *   bdv <tipo> <fase> <idx> <v>        valor de getBossDataValue
 *   tft <idx> <v>                      total_frame_tab[idx] = v
 *   end                                procesa
 *
 * Salida: "FX px py flag dir type frames" por efecto + "END".
 */
#include <stdio.h>
#include <string.h>

#include "combat.h"
#include "effectstate.h"

static unsigned char boss_rec[0x1e0];
static int boss_skill_num;
static int g_arg2;
static unsigned total_frame_tab[128];
static int bdv_tab[6][64];

static void h_fx(int px, int py, int flag, int dir, int type, int frames)
{
    printf("FX %d %d %d %d %d %d\n", px, py, flag, dir, type, frames);
}

static int h_bdv(int boss_id, int fase, int idx)
{
    int t = boss_id - 0x6f;

    if (t < 0 || t > 5 || idx < 0)
        return -1;
    idx += fase * 19;
    if (idx >= 64)
        return -1;
    return bdv_tab[t][idx];
}

int main(void)
{
    static BossReadyEnv env;
    static EffectState est;
    char line[256];
    int v;

    memset(boss_rec, 0, sizeof boss_rec);
    memset(total_frame_tab, 0, sizeof total_frame_tab);
    memset(bdv_tab, 0, sizeof bdv_tab);
    env.boss_skill_num = &boss_skill_num;
    env.effects = &est;
    est.g_total_frame_tab = total_frame_tab;
    env.create_effect_object = h_fx;
    env.get_boss_data_value = h_bdv;

    while (fgets(line, sizeof line, stdin)) {
        int a, b, c, d, e;

        if (sscanf(line, "boss %d %d %d %d %d", &a, &b, &c, &d, &e) == 5) {
            *(short *)(boss_rec + 2) = (short)a;
            boss_rec[0] = (unsigned char)b;
            *(short *)(boss_rec + 0x92) = (short)c;
            *(short *)(boss_rec + 0x94) = (short)d;
            boss_rec[0x97] = (unsigned char)e;
        } else if (sscanf(line, "arg2 %d", &v) == 1) {
            g_arg2 = v;
        } else if (sscanf(line, "bsn %d", &v) == 1) {
            boss_skill_num = v;
        } else if (sscanf(line, "bdv %d %d %d %d", &a, &b, &c, &d) == 4) {
            bdv_tab[a - 0x6f][b * 19 + c] = d;
        } else if (sscanf(line, "tft %d %d", &a, &b) == 2) {
            total_frame_tab[a] = (unsigned)b;
        } else if (line[0] == 'e') {
            combat_call_boss_ready_attack_effect(boss_rec, g_arg2, &env);
            printf("END\n");
        }
    }
    return 0;
}
