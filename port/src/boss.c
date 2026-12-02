/* Subsistema BOSS — ver boss.h y docs/contract_boss.md. */
#include "boss.h"
#include "bossanim.h"

#define BOSS_TINT_COLOR 0x87d2ee /* DAT_0006d078 (updateBossUnit caso 0xd) */

void boss_set_status(BossUnit *b, int st)
{
    if (b->ai_state != st)
        b->frame = 0; /* setUnitStatus @0x68df0: reset de unit[0xac] */
    b->ai_state = st;
}

/* setBossDifficultiy @ELF 0x5c078: recalcula la fase por HP y pone el
 * timer en 5 (escritura incondicional en el binario: str r2,#5 @0x5c0b0). */
void boss_refresh_phase(BossUnit *b)
{
    b->phase = boss_phase_of(b->hp, b->hp_max);
    b->timer = 5;
}

/* useBossSkill @ELF 0x5cd00 (invocado al pasar de READY a SKILL). */
void boss_use_skill(BossUnit *b, const BossHooks *h)
{    int skill = boss_data_value(b->id, b->phase, b->atk_pat * 3 + 7);
    b->anim_set = skill;
    if (skill == 0x78) {
        h->spawn_minions(b);
        b->timer = 10;
    } else {
        h->set_direction(b, 0);
        h->skill_effect(b, skill);
        b->timer = skill_desc_duration(skill);
    }
    b->flag83 = boss_data_value(b->id, b->phase, 1);
}

/* updateBossUnit @ELF 0x5cd68. */
void boss_update(BossUnit *b, const BossHooks *h)
{
    if (b->guard_off) {
        b->guard_off = 0;
        boss_set_status(b, 0xd);
    }

    switch (b->ai_state) {
    case 0:
        /* setBossNextPattern @0x5cb88: setBossDifficultiy + avance de los
         * dos patrones + flag83/target + repeats=data[idx2]. */
        boss_refresh_phase(b);
        boss_next_pattern_and_skill(b->id, b->phase, h->rng,
                                    &b->move_pat, &b->atk_pat);
        b->flag83 = boss_data_value(b->id, b->phase, 0);
        if (b->flag83 > 0)
            h->set_target_area(b);
        b->repeats = boss_data_value(b->id, b->phase, 2);
        boss_set_status(b, 3);
        return;
    case 1:
        if (h->move_to_target(b))
            h->set_target_area(b);
        if (b->frame < b->timer)
            return;
        boss_set_status(b, 0);
        return;
    case 3:
        if (!h->move_to_target(b))
            return;
        b->timer = boss_data_value(b->id, b->phase, 3);
        boss_set_status(b, 0xc);
        return;
    case 0xc:
        if (b->frame < b->timer)
            return;
        boss_set_status(b, 0xb);
        boss_use_skill(b, h);
        return;
    case 0xb:
        if (b->frame < b->timer) {
            /* skill 0x23 (teleport) @0x5ce4a: solo actua en frames pares
             * (frame&1), el movimiento real vive en el motor
             * (checkPositionMoveO @0x23728); en frames impares cae a la
             * persecucion como cualquier otro skill. */
            if (b->anim_set == 0x23 && (b->frame & 1) == 0)
                return;
            if (b->flag83 < 1)
                return;
            if (!h->move_to_target(b))
                return;
            h->set_target_area(b);
            return;
        }
        if (b->anim_set != 0x78 && b->repeats > 0) {
            b->repeats--;
            b->timer = 0;
            boss_set_status(b, 0xc);
            return;
        }
        boss_set_status(b, 0xd);
        if (b->id == 0x6f)
            boss_set_status(b, 0);
        return;
    case 0xd:
        boss_set_status(b, 0xe);
        b->timer = boss_data_value(b->id, b->phase, 4);
        b->mode_c9 = 5;
        b->tint_cc = BOSS_TINT_COLOR;
        return;
    case 0xe:
        if (b->frame < b->timer)
            return;
        b->flag83 = boss_data_value(b->id, b->phase, 0);
        /* decideRunByRandomRate @0x6bb80 con rate 0x32 (100%50==0 ->
         * getRandom(0x2710)%2==0); el rng inyectado modela el booleano. */
        if (b->flag83 <= 0 || h->rng(0x32) == 0) {
            boss_set_status(b, 0);
        } else {
            h->set_target_area(b);
            boss_set_status(b, 1);
            b->timer = h->rng(10) + 0x1e - b->phase * 5;
        }
        b->mode_c9 = 0;
        if (b->id == 0x6f && h->on_event)
            h->on_event(b, 0x11);
        return;
    case 4:
        if (b->frame < 0x1e)
            return;
        b->hp = 0; /* deleteUnit(1, id): fuera del alcance de este modulo */
        if (h->on_event)
            h->on_event(b, 0xf);
        return;
    default:
        return;
    }
}

/* getBossStatusGuardOff @0x6c068 (ELF 0x5c068): ldrb del byte de guardia
 * rota (global 0x11c43f, via *(GOT 0x89c9c)). */
int boss_get_status_guard_off(const unsigned char *flag)
{
    return flag ? flag[0] : 0;
}

/* setBossGuardOff @0x6bf3c (ELF 0x5bf3c): strb del byte de guardia rota
 * (misma global 0x11c43f que lee getBossStatusGuardOff). */
void boss_set_guard_off(unsigned char *flag, int v)
{
    if (flag)
        flag[0] = (unsigned char)v;
}
