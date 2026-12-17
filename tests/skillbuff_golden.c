/* Golden de setSkillAffectedBuff @0x57838 (u551). Driver stdin-driven;
 * espejo en tests/skillbuff_test.py.
 *
 * Comandos:
 *   tgt <x> <y> <dir>        target[+0x92] s16, +0x94 s16, +0x97 u8
 *   skill <v>                skillIdx (defecto 0x39)
 *   idx <v>                  retorno de getUnitAffectedBuffIndex (-1)
 *   hero <0|1>               retorno de isHeroUnit (defecto 0)
 *   my <i> <v>               mySkillLevel[i] = v (s8)
 *   add <i> <v>              addSkillLevel[i] = v (s8)
 *   tot <v>                  retorno de getTotalCounter (defecto 5)
 *   tft <i> <v>              total_frame_tab[i] = v
 *   lvl <v>                  retorno de getTotalCounter programado
 *   end                      procesa y vuelca
 *
 * Salida: hooks ("TTC skill lvl" del contador, "FX px py flag dir type
 * frames") + "B <idx> <act> <timer> <total>" + "END". Defaults .bss:
 * tablas a 0, target a 0.
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "combat.h"
#include "effectstate.h"

static unsigned char target[0x200];
static signed char my_lvl[0x40], add_lvl[0x40];
static unsigned total_frame_tab[256];
static int skill = 0x39, idx_ret = -1, hero_ret, tot_ret = 5;

static int h_idx(const unsigned char *u, int sk)
{
    (void)u;
    (void)sk;
    return idx_ret;
}

static int h_hero(const unsigned char *u)
{
    (void)u;
    return hero_ret;
}

static int h_tot(int sk, int lvl)
{
    printf("TTC %d %d\n", sk, lvl);
    (void)sk;
    return tot_ret;
}

static int h_fx(int px, int py, int flag, int dir, int type, int frames)
{
    printf("FX %d %d %d %d %d %d\n", px, py, flag, dir, type, frames);
    return 0;
}

static void reset_all(void)
{
    memset(target, 0, sizeof target);
    memset(my_lvl, 0, sizeof my_lvl);
    memset(add_lvl, 0, sizeof add_lvl);
    memset(total_frame_tab, 0, sizeof total_frame_tab);
    skill = 0x39;
    idx_ret = -1;
    hero_ret = 0;
    tot_ret = 5;
}

int main(void)
{
    static SkillAffectedBuffEnv env;
    static EffectState est;
    unsigned char arg0[0x40];
    char line[256];

    reset_all();
    memset(arg0, 0, sizeof arg0);
    env.my_skill_level = my_lvl;
    env.add_skill_level = add_lvl;
    env.effects = &est;
    env.get_unit_affected_buff_index = h_idx;
    env.is_hero_unit = h_hero;
    env.get_total_counter = h_tot;
    env.create_effect_object = h_fx;
    est.g_total_frame_tab = total_frame_tab;

    while (fgets(line, sizeof line, stdin)) {
        int a, b, v;

        if (sscanf(line, "tgt %d %d %d", &a, &b, &v) == 3) {
            *(short *)(target + 0x92) = (short)a;
            *(short *)(target + 0x94) = (short)b;
            target[0x97] = (unsigned char)v;
        } else if (sscanf(line, "skill %d", &v) == 1) {
            skill = v;
        } else if (sscanf(line, "idx %d", &v) == 1) {
            idx_ret = v;
        } else if (sscanf(line, "hero %d", &v) == 1) {
            hero_ret = v;
        } else if (sscanf(line, "my %d %d", &a, &b) == 2) {
            my_lvl[a] = (signed char)b;
        } else if (sscanf(line, "add %d %d", &a, &b) == 2) {
            add_lvl[a] = (signed char)b;
        } else if (sscanf(line, "tot %d", &v) == 1) {
            tot_ret = v;
        } else if (sscanf(line, "tft %d %d", &a, &b) == 2) {
            total_frame_tab[a] = (unsigned)b;
        } else if (line[0] == 'e') {
            combat_set_skill_affected_buff(arg0, target, skill, &env);
            if (idx_ret >= 0) {
                int off = idx_ret * 0xc;

                printf("B %d %d %d %d\n", idx_ret, target[off + 0x1a8],
                       *(int *)(target + off + 0x1ac),
                       *(int *)(target + off + 0x1b0));
            }
            printf("END\n");
            reset_all();
        }
    }
    return 0;
}
