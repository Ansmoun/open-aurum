/* Golden del clúster imágenes de combate + getElementDamageType
 * (contract_combate §6.1-6.4, u541).
 *
 * CLI: combatimgs <caso>  Casos: elem, freece, freeskill, loadskill.
 * Hooks que logean DST <handle> / CRT <idx> <path>; elem imprime los 5
 * vectores del switch + default. Espejo independiente:
 * tests/combatimgs_test.py.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "combat.h"

static void *ce_tbl[17];
static void *si_tbl[3];
static unsigned int c_free_mem;
static char c_tmp[0x80];
static CombatImgEnv c_env;

static void hk_dst(void *tex)
{
    printf("DST %lu\n", (unsigned long)tex);
}

static void hk_crt(void **out, const char *path)
{
    int idx = (out >= si_tbl && out < si_tbl + 3)
                  ? (int)(out - si_tbl)
                  : (int)(out - ce_tbl);

    *out = (void *)0x7000;
    printf("CRT %d %s\n", idx, path);
}

int main(int argc, char **argv)
{
    const char *cs = argc > 1 ? argv[1] : "elem";
    int i;

    memset(&c_env, 0, sizeof c_env);
    c_env.combat_effect_img = ce_tbl;
    c_env.skill_icon_img = si_tbl;
    c_env.free_memory = &c_free_mem;
    c_env.tmp_buffer = c_tmp;
    c_env.skillicon_fmt = "res/img/skillicon/skillicon_%d.png";
    c_env.gl_destroy_texture = hk_dst;
    c_env.create_image = hk_crt;

    if (!strcmp(cs, "elem")) {
        static const int v[5][4] = {
            {-5, 7, -3, 9}, {5, -7, 3, -9}, {0, 0, 0, 0}, {1, 2, 3, 4},
            {-1, -2, -3, -4}
        };
        for (i = 0; i < 5; i++)
            printf("E %u %u %u %u %u\n",
                   combat_get_element_damage_type(v[i][0], v[i][1], v[i][2],
                                                  v[i][3], 1),
                   combat_get_element_damage_type(v[i][0], v[i][1], v[i][2],
                                                  v[i][3], 2),
                   combat_get_element_damage_type(v[i][0], v[i][1], v[i][2],
                                                  v[i][3], 3),
                   combat_get_element_damage_type(v[i][0], v[i][1], v[i][2],
                                                  v[i][3], 4),
                   combat_get_element_damage_type(v[i][0], v[i][1], v[i][2],
                                                  v[i][3], 9));
    } else if (!strcmp(cs, "freece")) {
        for (i = 0; i < 17; i++)
            ce_tbl[i] = (i % 3 == 0) ? (void *)0x1000 : 0;
        combat_free_effect_imgs(&c_env);
        printf("FM %u\n", c_free_mem);
    } else if (!strcmp(cs, "freeskill")) {
        si_tbl[0] = 0;
        si_tbl[1] = (void *)0x1001;
        si_tbl[2] = (void *)0x1002;
        combat_free_skill_icon_imgs(&c_env);
        printf("FM %u\n", c_free_mem);
    } else if (!strcmp(cs, "loadskill")) {
        si_tbl[0] = (void *)0x1001;
        combat_load_skill_icon_imgs(&c_env);
    } else {
        return 2;
    }
    return 0;
}
