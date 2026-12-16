/* Subsistema BOSS — ver boss.h y docs/contract_boss.md. */
#include <stddef.h>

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

/* ---- Cuerpos reales u295a (portadas falsas flaggeadas por [C05]) ---- */

/* checkPositionMoveBoss @ELF 0x23810 (verificacion capstone insn a insn;
 * corrige el QUIRK del pdc en docs/contract_combate.md §15.2: occ==0x7f
 * devuelve 0, y la margen interior lee el tipo de unit_idx @0x23864 y el
 * ocupante final lee el tipo de occ @0x238a6, no "y*480").
 *   bounds @0x2381a..0x23832 (w/h bytes con signo en +0x5155/+0x5156);
 *   occ = (s8)board[x*0x33 + y + 0x4728 + 4] @0x23834..0x23844;
 *   bloque de margen solo si occ en [0,0x7e] (@0x23848 beq 0x7f,
 *   @0x2384a mvns + @0x2384e bpl = occ s8 < 0 cae al bloque final) y
 *   tipo de unit_idx == 1 (@0x23864): exige y>0, x>0, x<w-1, y<h-1
 *   (@0x2386a..0x23880; cualquier fallo devuelve 0);
 *   occ == -1 -> 1 (@0x23884 adds r2,occ,#1 + beq); occ == unit_idx ->
 *   1 (@0x2388c); occ == 0x7f -> 0 (@0x23892); tipo de occ == 2 -> 0
 *   (@0x238aa); resto: sbcs @0x238b0 = carry de cmp tipo,#2, es decir
 *   (u32)tipo > 2 (el 5o arg entra en flag y se cancela en la resta). */
int boss_check_position_move_boss(const unsigned char *units,
                                  unsigned char *board, int x, int y,
                                  int unit_idx, unsigned char strict)
{
    (void)strict;
    if (y < 0 || x < 0)
        return 0;
    int w = (signed char)board[0x5155];
    if (x >= w)
        return 0;
    int h = (signed char)board[0x5156];
    if (y >= h)
        return 0;
    int occ = (signed char)board[x * 0x33 + y + 0x4728 + 4];
    if (occ != 0x7f && occ >= 0 &&
        (short)*(const short *)(units + (size_t)unit_idx * 0x1e0 + 0xa6) == 1) {
        if (y <= 0 || x <= 0 || x >= w - 1 || y >= h - 1)
            return 0;
    }
    if (occ == -1)
        return 1;
    if (occ == unit_idx)
        return 1;
    if (occ == 0x7f)
        return 0;
    int type = (short)*(const short *)(units + (size_t)occ * 0x1e0 + 0xa6);
    if (type == 2)
        return 0;
    return (unsigned int)type > 2;
}

/* setBossTargetArea @ELF 0x5cb34: idx = bossAreaIndex (global 0x11c44c
 * via GOT 0x79c78, i32); entrada = bossArea (global 0x11c450 via GOT
 * 0x79c74, 16 s16 {x0,y0,rx,ry} x4, init por initEventBoss @0x5bd5c) +
 * idx*8 (@0x5cb42 lsls r2,#3 con el byte bajo del idx, ldrsh [r2,r3]).
 *   x = e[0]; getRandom(e[2]) @0x5cb58 (getRandom @0x6baf4: 1 arg, r1=6
 *   del binario es dead); y = e[1]; getRandom(e[3]) @0x5cb60;
 *   setNewTarget(u, 2, (s16)x, (s16)y, -1) @0x5cb78 (r1=1->rsbs=-1). */
void boss_set_target_area(unsigned char *u, const short *boss_area,
                          int area_index, int (*rng)(int))
{
    const short *e = boss_area + area_index * 4;
    int x = e[0] + rng(e[2]);
    int y = e[1] + rng(e[3]);
    enemyai_set_new_target(u, 2, (short)x, (short)y, -1);
}

/* moveBoss2Target @ELF 0x5cc30: r5=1 por defecto (@0x5cc42).
 *   moveFieldUnitToTarget(u, 1) @0x5cc36 (bl 0x5a2b4);
 *   modo target u[0xa0]==2 (@0x5cc44 bne = ret 1) y llegada
 *   u[0x92]==u[0xa2] && u[0x94]==u[0xa4] (@0x5cc48..0x5cc6c) -> ret 1;
 *   si no: frame f = (s16)u[0xac] @0x5cc74; f > 0x45 -> ret 1
 *   (@0x5cc7a), f <= 0x1d -> ret 0 (@0x5cc80);
 *   probe final del target: checkPositionMoveBoss(fieldMap, cPtO(u[0xa2]),
 *   cPtO(u[0xa4]), (s8)u[0], 0) @0x5cc82..0x5cca4 (cPtO @0x60d10 = /18
 *   como enemyai.c probe; [sp]=0 = el r5=0 de la rama 0x1d<f<=0x45);
 *   rsbs/adcs @0x5cca8: 1 si el check devuelve <= 0. */
int boss_move_2_target(unsigned char *u, EnemyAIEnv *env,
                       int (*rng)(int))
{
    (void)rng;
    enemyai_move_field_unit_to_target(env, u, 1);
    if ((short)*(short *)(u + 0xa0) == 2) {
        if ((short)*(short *)(u + 0x92) == (short)*(short *)(u + 0xa2) &&
            (short)*(short *)(u + 0xa4) == (short)*(short *)(u + 0x94))
            return 1;
        int f = (short)*(short *)(u + 0xac);
        if (f > 0x45)
            return 1;
        if (f <= 0x1d)
            return 0;
        unsigned char *board = env->pool->field_map;
        int tx = (short)*(short *)(u + 0xa2) / 0x12;
        int ty = (short)*(short *)(u + 0xa4) / 0x12;
        int ok = boss_check_position_move_boss(env->pool->units, board, tx,
                                               ty, (signed char)u[0], 0);
        return ok <= 0;
    }
    return 1;
}
