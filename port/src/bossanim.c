/* Subsistema BOSS/SKILL — ver bossanim.h para los origenes. */
#include "bossanim.h"
#include "bossanim_tables.h"

int boss_phase_of(int hp, int hp_max)
{
    if (hp_max <= 0)
        return 0;
    if (hp <= hp_max * 3 / 10)
        return 2;
    if (hp <= hp_max * 7 / 10)
        return 1;
    return 0;
}

int boss_data_value(int boss_id, int phase, int idx)
{
    if (idx < 0)
        return -1;
    if (boss_id < BOSS_ID_BASE || boss_id > BOSS_ID_BASE + 5)
        return -1;
    if (phase < 0 || phase > 2)
        phase = 0;
    return boss_data[boss_id - BOSS_ID_BASE][phase * BOSS_PHASE_ROW + idx];
}

int hero_skill_motion_anim_number(int unit98, int skill_idx)
{
    if (unit98 >= 0x3f || skill_idx >= 0x23)
        return -1;
    if (unit98 < 0 || skill_idx < 0)
        return -1;
    return hero_skill_anim[unit98][skill_idx];
}

static int anim_lookup(const boss_anim_tab_t *tab, int boss_id, int phase,
                       int anim_set_row, int frame)
{
    if (boss_id < BOSS_ID_BASE || boss_id > BOSS_ID_BASE + 5)
        return -1;
    if (phase < 0 || phase > 2)
        phase = 0;
    if (frame < 0 || anim_set_row < 0 || anim_set_row >= BOSS_CNT_N)
        return -1;
    const boss_anim_tab_t *t = &tab[boss_id - BOSS_ID_BASE];
    int cnt = t->cnt[anim_set_row];
    if (cnt <= 0)
        return -1;
    int q = frame / cnt, r = frame % cnt;
    int stride = t->stride;
    if (stride == 0)
        stride = 4 * q; /* boss 0x71: animT[4*patron + r] */
    if (stride * q + r >= BOSS_ANIM_N)
        return -1;
    int anim = t->anim[stride * q + r];
    return anim < 0 ? -1 : anim;
}

/* row = boss_data[boss][fase*19 + atk_pattern*3 + 9] (motion-set id 0..2);
 * frame = unit[0xac] (contador de frames del skill). */
int boss_skill_motion_anim_number(int boss_id, int phase, int atk_pattern,
                                  int frame)
{
    int row = boss_data_value(boss_id, phase, atk_pattern * 3 + 9);
    return anim_lookup(&boss_motion_tab[0], boss_id, phase, row, frame);
}

int boss_skill_ready_motion_anim_number(int boss_id, int phase, int atk_pattern,
                                        int frame)
{
    int row = boss_data_value(boss_id, phase, atk_pattern * 3 + 8);
    return anim_lookup(&boss_ready_tab[0], boss_id, phase, row, frame);
}

int skill_desc_duration(int skill_set)
{
    if (skill_set < 0 || skill_set >= 0x78)
        return skill_set == 0x78 ? 10 : -1;
    return skill_desc[skill_set].dur;
}

/* setBossNextPattern @ELF 0x5cb88 (port; los contadores viven en el motor
 * en los globals 0x11c44c/0x11c444; aqui van en el state del llamador).
 * Avanza el patron de movimiento (flag idx5) y luego, en bucle, el de
 * ataque (flag idx6) hasta que skill = data[patron_atq*3+7] >= 0.
 * Devuelve el skill-set id (o -1 si ningun patron tiene skill). */
static int adv_pattern(int cur, int random_flag, int (*rng)(int n))
{
    if (random_flag == 1)
        return rng(4);
    return (cur == 3) ? 0 : cur + 1;
}

int boss_next_pattern_and_skill(int boss_id, int phase, int (*rng)(int n),
                                int *move_pat_out, int *atk_pat_inout)
{
    *move_pat_out = adv_pattern(*move_pat_out,
                                boss_data_value(boss_id, phase, 5), rng);
    int skill = -1;
    for (int guard = 0; guard < 64 && skill < 0; guard++) {
        *atk_pat_inout = adv_pattern(*atk_pat_inout,
                                     boss_data_value(boss_id, phase, 6), rng);
        skill = boss_data_value(boss_id, phase, *atk_pat_inout * 3 + 7);
    }
    return skill;
}
