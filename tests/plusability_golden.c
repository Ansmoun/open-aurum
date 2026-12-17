/* Golden de getPlusAbilityByBuf @0x58018 (u553). Driver stdin-driven;
 * espejo en tests/plusability_test.py.
 *
 * Comandos:
 *   unit <hp> <hpmax>        unit[+0x1c] u32, +0x20 u32
 *   hero <0|1>               retorno de isHeroUnit (defecto 0)
 *   my <i> <v> / add <i> <v> tablas s8
 *   chk <v>                  retorno de checkActivatedSkillBuff (0)
 *   val <v>                  retorno de getSkillDetailDataValue (9)
 *   buf <v>                  buf a consultar (defecto 0x2c)
 *   end                      procesa: "P <ret>" + "END"
 */
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "combat.h"

static unsigned char unit[0x40];
static signed char my_lvl[0x40], add_lvl[0x40];
static int hero_ret, chk_ret, val_ret = 9, buf = 0x2c;

static int h_hero(const unsigned char *u)
{
    (void)u;
    return hero_ret;
}

static int h_chk(const unsigned char *u, int sk)
{
    (void)u;
    (void)sk;
    return chk_ret;
}

static int h_val(int sk, int lvl)
{
    printf("VAL %d %d\n", sk, lvl);
    (void)sk;
    (void)lvl;
    return val_ret;
}

int main(void)
{
    static PlusAbilityEnv env;
    char line[256];

    memset(unit, 0, sizeof unit);
    memset(my_lvl, 0, sizeof my_lvl);
    memset(add_lvl, 0, sizeof add_lvl);
    env.my_skill_level = my_lvl;
    env.add_skill_level = add_lvl;
    env.is_hero_unit = h_hero;
    env.check_activated_skill_buff = h_chk;
    env.get_skill_detail_data_value = h_val;

    while (fgets(line, sizeof line, stdin)) {
        int a, b, v;

        if (sscanf(line, "unit %d %d", &a, &b) == 2) {
            *(unsigned *)(unit + 0x1c) = (unsigned)a;
            *(unsigned *)(unit + 0x20) = (unsigned)b;
        } else if (sscanf(line, "hero %d", &v) == 1) {
            hero_ret = v;
        } else if (sscanf(line, "my %d %d", &a, &b) == 2) {
            my_lvl[a] = (signed char)b;
        } else if (sscanf(line, "add %d %d", &a, &b) == 2) {
            add_lvl[a] = (signed char)b;
        } else if (sscanf(line, "chk %d", &v) == 1) {
            chk_ret = v;
        } else if (sscanf(line, "val %d", &v) == 1) {
            val_ret = v;
        } else if (sscanf(line, "buf %d", &v) == 1) {
            buf = v;
        } else if (line[0] == 'e') {
            printf("P %d\n", combat_get_plus_ability_by_buf(unit, buf,
                                                            &env));
            printf("END\n");
            memset(unit, 0, sizeof unit);
            memset(my_lvl, 0, sizeof my_lvl);
            memset(add_lvl, 0, sizeof add_lvl);
            hero_ret = 0;
            chk_ret = 0;
            val_ret = 9;
            buf = 0x2c;
        }
    }
    return 0;
}
