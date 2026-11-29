/* combat.c — combate núcleo melee (M2a). Ver combat.h para el mapa de
 * globals/slots y docs/contract_combat.md para el contrato completo.
 * Todos los offsets de unidad están verificados contra pdc + asm (ELF =
 * Ghidra - 0x10000). El original accede al record como short* (param_1[n]
 * = byte 2n); aquí se usa el pool crudo de bytes con lecturas explícitas.
 */
#include "combat.h"

#include <stddef.h>

/* --- helpers de lectura del record (short* del original) --- */

static int rd_s16(const unsigned char *u, int byte_off)
{
    return (int)*(const short *)(u + byte_off);
}

static unsigned int rd_u16(const unsigned char *u, int byte_off)
{
    return (unsigned)*(const unsigned short *)(u + byte_off);
}

static int rd_s32(const unsigned char *u, int byte_off)
{
    return *(const int *)(u + byte_off);
}

/* x & ~(x>>31) del original: max(x, 0). */
static int clamp_nonneg(int x)
{
    return x & ~(x >> 31);
}

static void dmg_print(const CombatEnv *env, int type, int px, int py, int value)
{
    if (env->set_damage_print)
        env->set_damage_print(env->ud, type, px, py, value);
}

static void combat_set_status(const CombatEnv *env, unsigned char *u, int st)
{
    if (env->set_status)
        env->set_status(env->status_ud, u, st);
}

/* elementDamage @0x575e0. */
int combat_element_damage(int e1, int e2, int e3, int e4,
                          short r1, short r2, short r3, short r4)
{
    const int DIV = -300;   /* DAT_00057660 = 0xfffffed4 */
    int t;
    t = e1 + e1 * r1 / DIV;
    int s = clamp_nonneg(t);
    t = e2 + e2 * r2 / DIV;
    s += clamp_nonneg(t);
    t = e3 + e3 * r3 / DIV;
    s += clamp_nonneg(t);
    t = e4 + e4 * r4 / DIV;
    s += clamp_nonneg(t);
    return s;
}

/* withinRange @0x57ad8. */
int combat_within_range(int x1, int y1, int x2, int y2)
{
    return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2);
}

/* closeUnitBetweenPoint @0x57cfc (replica literal). */
unsigned combat_close_unit_between_point(int px, int py, int w, int h,
                                         int ux, int uy)
{
    if (px <= ux && ux <= px + w && py <= uy)
        return (unsigned)((((py + h) >> 31) - (uy >> 31)) +
                          (int)(uy <= (int)(unsigned)(py + h))) & 0xff;
    return 0;
}

/* closeUnitBetween @0x57b52. */
int combat_close_unit_between(const unsigned char *a, const unsigned char *b)
{
    int dx = rd_s16(a, 0x92) - rd_s16(b, 0x92);
    int dy = rd_s16(a, 0x94) - rd_s16(b, 0x94);
    return dx * dx + dy * dy;
}

/* setHitNewPos @0x673e8. */
void combat_set_hit_new_pos(int *x, int *y, int *w, int *h, int dir)
{
    if (dir == 2 || dir == 6) {
        int t = *w;
        *w = *h;
        *h = t;
    }
    *x = *x - (*w >> 1);
    *y = *y - (*h >> 1);
}

/* getTargetDirectionU @0x70d3c (asignaciones por coma, fiel al pdc). */
int combat_get_target_direction_u(const unsigned char *a, const unsigned char *b)
{
    int dx = rd_s16(b, 0x92) - rd_s16(a, 0x92);
    int dy = rd_s16(b, 0x94) - rd_s16(a, 0x94);
    unsigned int ax = (unsigned int)(dx + (dx >> 31)) ^ (unsigned int)(dx >> 31);
    unsigned int ay = (unsigned int)(dy + (dy >> 31)) ^ (unsigned int)(dy >> 31);
    int r = 4;
    int a_true = (ax < ay) || (r = 6, dx < 1 && (r = 2, -1 < dx));
    if (a_true) {
        int b_true = (ay < ax) || (r = 0, dy < 1);
        if (b_true)
            r = 4;
    }
    return r;
}

/* isBoss @0x57778. */
int combat_is_boss(const unsigned char *u)
{
    return u != NULL && u[0x12] == 6;
}

/* canBossDamage @0x57734. */
int combat_can_boss_damage(const CombatEnv *env, const unsigned char *u)
{
    if (u[0x12] != 6)
        return 1;
    const unsigned char *tbl = env->boss_damage_status;
    if (!tbl)
        return 1;
    unsigned char st = u[0x96];
    return tbl[0] != st && tbl[1] != st && tbl[2] != st && tbl[3] == st;
}

/* isHeroUnit @0x68d48. */
int combat_is_hero_unit(const CombatEnv *env, const unsigned char *u)
{
    return u[0] == env->leader_idx;
}

/* setUnitDirection @0x68de8. */
void combat_set_unit_direction(unsigned char *u, int dir)
{
    u[0x97] = (unsigned char)dir;
}

/* getUnitUseBuffIndex @0x66a54. */
int combat_get_unit_use_buff_index(const CombatEnv *env, int kind, int skill)
{
    if (!env->skill_use_tbl)
        return -1;
    int matches = 0;
    for (int i = 0; i < 0x62; i++) {
        if (rd_s16(env->skill_use_tbl, i * 0x1a + 4) == kind) {
            if (i == skill)
                return matches;
            matches++;
        }
    }
    return -1;
}

/* checkActivatedSkillBuff @0x677ec. */
int combat_check_activated_skill_buff(const CombatEnv *env,
                                      const unsigned char *u, int skill)
{
    if (!env->skill_use_tbl)
        return 0;
    int kind = (signed char)env->skill_use_tbl[skill * 0x1a + 4];
    if (kind == 0)
        return 0;
    int idx = combat_get_unit_use_buff_index(env, kind, skill);
    if (kind == 1)
        return u[idx * 0xc + 0x160];
    if (kind == 2)
        return u[idx * 0xc + 0xdc];
    return 0;
}

/* getUnitAffectedBuffIndex @0x66a84. */
int combat_get_unit_affected_buff_index(const CombatEnv *env, int skill)
{
    if (!env->buff_index_tbl)
        return -1;
    if ((unsigned)(skill - 0x37) < 7u)
        return env->buff_index_tbl[skill - 0x37];
    return -1;
}

/* decideRunByRandomRate @0x7bb80 (consume rand_less(10000) siempre). */
int combat_decide_run_by_random_rate(const CombatEnv *env, int n)
{
    int v = env->rand_less ? env->rand_less(10000) : 0;
    if (n <= 0)
        return 0;
    if (n >= 0x65)
        return 1;
    if (100 % n == 0)
        return (v % (100 / n)) == 0;
    return (v % 100) < n;
}

/* searchCloseTargetInsideRange @0x5bbe8. */
unsigned char *combat_search_close_target_inside_range(
    const CombatEnv *env, const unsigned char *attacker,
    int px, int py, int w, int h, int mode)
{
    unsigned char *units = env->pool->units;
    const unsigned char *counts = env->pool->unit_counts;
    /* type 1 -> lista de NUESTROS (base, counts[0]); resto -> enemigos
     * (+0xa0, counts[1]). Entradas de 4 B con el pool-idx (divergencia
     * host 64-bit, ver unitpool.c). */
    const unsigned char *list;
    int n;
    if (rd_s16(attacker, 0xa6) == 1) {
        list = env->pool->unit_index;
        n = counts[0];
    } else {
        list = env->pool->unit_index + 0xa0;
        n = counts[1];
    }

    int best = -1;
    int best_d = COMBAT_INIT_RANGE2;
    if (mode == 0) {
        for (int i = 0; i < n; i++) {
            unsigned int pidx = *(const unsigned int *)(list + (size_t)i * 4);
            const unsigned char *u = units + (size_t)pidx * 0x1e0;
            if (u[0] >= 0x80 || u[0x96] == 4)
                continue;
            if (!combat_close_unit_between_point(px, py, w, h,
                                                 rd_s16(u, 0x92), rd_s16(u, 0x94)))
                continue;
            int d = combat_within_range(px, py, rd_s16(u, 0x92), rd_s16(u, 0x94));
            if (d < best_d) {
                best = (int)u[0];
                best_d = d;
            }
        }
    } else if (mode == 1) {
        for (int i = 0; i < n; i++) {
            unsigned int pidx = *(const unsigned int *)(list + (size_t)i * 4);
            const unsigned char *u = units + (size_t)pidx * 0x1e0;
            if (u[0] >= 0x80 || u[0x96] == 4)
                continue;
            int d = combat_within_range(px, py, rd_s16(u, 0x92), rd_s16(u, 0x94));
            if (d <= w * w && d < best_d) {
                best = (int)u[0];
                best_d = d;
            }
        }
    } else {
        return NULL;
    }
    if (best < 0)
        return NULL;
    return units + (size_t)best * 0x1e0;
}

/* setUnitAttackDirection @0x5bd34. */
void combat_set_unit_attack_direction(CombatEnv *env, unsigned char *u)
{
    int range = 0;
    if (env->char_data)
        range = rd_s16(env->char_data, rd_s16(u, 2) * 0x1a + 4);
    if (!env->attack_dir_gate || !env->dir_tbl)
        return;
    int dir = u[0x97] * 2;
    int x = (signed char)env->dir_tbl[dir] * 0x24 + rd_s16(u, 0x92);
    int y = (signed char)env->dir_tbl[dir + 1] * 0x24 + rd_s16(u, 0x94);
    int w = 0x36, h = 0x48;
    combat_set_hit_new_pos(&x, &y, &w, &h, u[0x97]);
    unsigned char *found = combat_search_close_target_inside_range(
        env, u, x, y, w, h, 0);
    if (!found) {
        found = combat_search_close_target_inside_range(
            env, u, rd_s16(u, 0x92), rd_s16(u, 0x94), range, range, 1);
        if (found)
            combat_set_unit_direction(u,
                                      combat_get_target_direction_u(u, found));
    }
}

/* searchSwordUnitAttack @0x5bef0. */
void combat_search_sword_unit_attack(CombatEnv *env, unsigned char *u)
{
    combat_set_unit_attack_direction(env, u);
    combat_set_status(env, u, 2);
    if (env->set_combo)
        env->set_combo(env->ud);
    env->sword_queue_byte = 0;
    env->sword_active = 1;
}

/* hitSwordAttack @0x63f04. */
void combat_hit_sword_attack(CombatEnv *env, unsigned char *attacker)
{
    unsigned char *units = env->pool->units;
    const unsigned char *counts = env->pool->unit_counts;
    const unsigned char *list = env->pool->unit_index;

    if (rd_s16(attacker, 0xa6) == 0) {
        /* unidad nuestra -> ataca la lista de enemigos (+0xa0, counts[1]) */
        list += 0xa0;
        int n = counts[1];
        for (int i = 0; i < n; i++) {
            unsigned int pidx = *(const unsigned int *)(list + (size_t)i * 4);
            unsigned char *t = units + (size_t)pidx * 0x1e0;
            if (t[0x96] != 4 &&
                combat_close_unit_between(attacker, t) <= rd_s32(attacker, 0x14))
                combat_normal_hit_unit(env, attacker, t);
        }
        return;
    }

    /* enemigo atacando: el original comprueba el TIPO DE MAPA (no de arma):
     * *(short*)(*(0x89324)) * 0x24 + MAP_DATA (*(0x89508)), short@+0 == 6
     * -> la espada del mapa tipo 6 mata al objetivo marcado de un golpe. */
    if (env->cur_map_id_ptr && env->map_data_tbl) {
        int widx = rd_s16(env->cur_map_id_ptr, 0);
        if (rd_s16(env->map_data_tbl, widx * 0x24) == 6) {
            int tidx = rd_s16(attacker, 0xa2);
            if (tidx >= 0) {
                unsigned char *t = units + (size_t)tidx * 0x1e0;
                if (t[0x96] != 4) {
                    dmg_print(env, 1, rd_s16(t, 0x92), rd_s16(t, 0x94), 1);
                    int hp = rd_s32(t, 0x1c);
                    *(int *)(t + 0x1c) = hp - 1;
                    if (hp - 1 < 1) {
                        combat_set_status(env, t, 4);
                        if (env->delete_unit)
                            env->delete_unit(env->ud, 2, t[0]);
                        if (env->set_game_status)
                            env->set_game_status(env->ud, 0x11);
                        /* play(0xc, 0) @0x63f04: SFX de muerte por espada
                         * (setPopupInfo/checkDefenseMode: deuda presentacion) */
                        if (env->play_sound)
                            env->play_sound(env->ud, 0xc);
                        if (combat_decide_run_by_random_rate(env, 0x28) &&
                            env->particle)
                            env->particle(env->ud, rd_s16(t, 0x92),
                                          (short)(rd_u16(t, 0x94) - 0xf), 1, 7, 0);
                    }
                }
            }
        }
    }

    int n = counts[0];
    for (int i = 0; i < n; i++) {
        unsigned int pidx = *(const unsigned int *)(list + (size_t)i * 4);
        unsigned char *t = units + (size_t)pidx * 0x1e0;
        if (t[0x96] != 4 &&
            combat_close_unit_between(attacker, t) <= rd_s32(attacker, 0x14))
            combat_normal_hit_unit(env, attacker, t);
    }
}

/* normalHitUnit @0x61634. */
int combat_normal_hit_unit(CombatEnv *env, unsigned char *attacker,
                           unsigned char *target)
{
    /* gates: charIdx < 0 en ambos, objetivo NPC (tipo 2) o muerto */
    if (rd_s16(attacker, 2) < 0)
        return 0;
    if (rd_s16(target, 2) < 0)
        return 0;
    if (rd_s16(target, 0xa6) == 2)
        return 0;
    if (target[0x96] == 4)
        return 0;

    int att_is_hero = combat_is_hero_unit(env, attacker);
    int local_20;   /* atacante miembro de party (no líder, tipo 0) */
    int dodge;
    if (!att_is_hero) {
        local_20 = (rd_s16(attacker, 0xa6) == 0);
        /* asm 0x516d2: leader_count > 0 -> print 7 + RETURN (terminal;
         * el pdc de Ghidra perdió el retorno por el bloque compartido) */
        if (env->leader_count > 0) {
            dmg_print(env, 7, (short)(rd_u16(target, 0x92) - 0xf),
                      rd_s16(target, 0x94), -1);
            return 0;
        }
        /* esquiva derivada de buffs (unidad global 0x895c0 + tbl9);
         * con tablas NULL -> 0 */
        dodge = 0;
        if (env->combo_unit) {
            int kind = rd_s16(env->combo_unit, 0x1a8);
            if (kind >= 0 && env->tbl9 && env->tbl9[kind * 9] == 9)
                dodge = rd_s16(target, 0x80);
        }
    } else {
        local_20 = 0;
        dodge = rd_s16(target, 0x80);
    }

    if (combat_decide_run_by_random_rate(env, dodge)) {
        dmg_print(env, 7, (short)(rd_u16(target, 0x92) - 0xf),
                  rd_s16(target, 0x94), -1);
        return 0;
    }
    /* skill 0x33 (esquiva extra): getSkillDetailDataValue + efecto, con
     * checkActivatedSkillBuff == 0 -> saltado (deuda skills) */

    /* puntería */
    if (!att_is_hero) {
        if (!combat_decide_run_by_random_rate(env, rd_s16(attacker, 0x78))) {
            dmg_print(env, 4, (short)(rd_u16(target, 0x92) - 0xf),
                      rd_s16(target, 0x94), -1);
            return 0;
        }
        if (local_20 && !combat_can_boss_damage(env, target)) {
            dmg_print(env, 7, (short)(rd_u16(target, 0x92) - 0xf),
                      rd_s16(target, 0x94), -1);
            return 0;
        }
    } else if (unitpool_get_enemy_type(target) != 3) {
        int rate = rd_s16(attacker, 0x78);
        int diff = rd_s16(target, 0x90) - rd_s16(attacker, 0x90);
        if (diff >= 1)
            rate = (diff < 4) ? rate - 10
                 : (diff < 7) ? rate - 0x1e
                 : (diff < 0xb) ? rate - 0x32 : rate - 0x5a;
        if (rate < 0x60)
            rate = (rate < 10) ? 10 : rate;
        else
            rate = 0x5f;
        if (!combat_decide_run_by_random_rate(env, rate)) {
            dmg_print(env, 2, (short)(rd_u16(target, 0x92) - 0xf),
                      rd_s16(target, 0x94), -1);
            return 0;
        }
        if (!combat_can_boss_damage(env, target)) {
            dmg_print(env, 7, (short)(rd_u16(target, 0x92) - 0xf),
                      rd_s16(target, 0x94), -1);
            return 0;
        }
    }

    /* stats del atacante (par por mode-flag 0x89b48) y defensa del objetivo */
    int s_max0 = rd_s32(attacker, 0x40);
    int s_min0 = rd_s32(attacker, 0x34);
    int s_min1 = rd_s32(attacker, 0x3c);
    int s_max = rd_s32(attacker, 0x38);
    int defense = rd_s16(target, 0x70);

    /* skills 0x2f/0x31/0x35/0x37/0x51 (atacante), 0x30/0x32/0x38/0x3c
     * (objetivo) y 0x52: getSkillDetailDataValue con tablas NULL -> 0
     * (deuda skills). checkActivatedSkillBuff(param_1, 0x2d) == 0 -> roll
     * directo (sin re-roll). */

    if (env->stat_pair_mode != 0)
        s_max = s_max0;   /* *pcVar15 != 0 -> iVar5 = iStack_38 */

    int dmg;
    if (env->stat_pair_mode == 0)
        dmg = (env->rand_less ? env->rand_less(s_max - s_min0 + 1) : 0) + s_min0;
    else
        dmg = (env->rand_less ? env->rand_less(s_max - s_min1 + 1) : 0) + s_min1;

    /* defensa (flag especial @0x6c != 0 -> daño fijo 1) */
    if (target[0x6c] == 0) {
        dmg = dmg - defense;
        if (dmg < 1)
            dmg = 1;
    } else {
        dmg = 1;
    }

    /* crítico */
    int crit_chance = rd_s16(attacker, 0x7c) >> 2;
    if (crit_chance < 2)
        crit_chance = 2;
    int crit = combat_decide_run_by_random_rate(env, crit_chance);
    if (crit)
        dmg += dmg * rd_s16(attacker, 0x7e) / 100;

    /* elementos (par de tablas por mode-flag; pares e->resist cruzados) */
    int e1, e2, e3, e4;
    if (env->stat_pair_mode == 0) {
        e1 = rd_s32(attacker, 0x48);
        e2 = rd_s32(attacker, 0x44);
        e3 = rd_s32(attacker, 0x4c);
        e4 = rd_s32(attacker, 0x50);
    } else {
        e1 = rd_s32(attacker, 0x58);
        e2 = rd_s32(attacker, 0x54);
        e3 = rd_s32(attacker, 0x5c);
        e4 = rd_s32(attacker, 0x60);
    }
    dmg += combat_element_damage(e1, e2, e3, e4,
                                 (short)rd_s16(target, 0x66),
                                 (short)rd_s16(target, 0x64),
                                 (short)rd_s16(target, 0x68),
                                 (short)rd_s16(target, 0x6a));

    /* skill 0x34 (drenaje) con tabla NULL -> saltado; skill 0x36 (barrera)
     * igual -> hp -= dmg directo */
    *(int *)(target + 0x1c) = rd_s32(target, 0x1c) - dmg;

    /* prints (LAB_000622f4): crit y tipo deciden tipo/posición */
    int tpx = rd_s16(target, 0x92);
    int tpy = rd_s16(target, 0x94);
    int type;
    int px, py;
    if (!crit) {
        if (rd_s16(target, 0xa6) != 1) {
            type = 1; px = tpx; py = tpy;
        } else {
            if (env->set_blade_skill_effect)
                env->set_blade_skill_effect(env->ud, attacker, target, dmg);
            type = 0; px = tpx; py = (short)(rd_u16(target, 0x94) - 0xf);
        }
    } else if (local_20 == 0) {
        type = 1; px = tpx; py = tpy;
    } else {
        type = 0; px = tpx; py = (short)(rd_u16(target, 0x94) - 0xf);
    }
    dmg_print(env, type, px, py, dmg);

    /* protección kind-10: objetivo héroe no muere de un golpe kind 10 */
    if (attacker[0x12] == 0xa && combat_is_hero_unit(env, target) &&
        rd_s32(target, 0x1c) < 1) {
        *(unsigned short *)(target + 0x1c) = 1;
        *(unsigned short *)(target + 0x1e) = 0;
    }

    if (rd_s32(target, 0x1c) < 1) {
        /* el objetivo del atacante queda libre (u16@0xa0 = 0) */
        *(unsigned short *)(attacker + 0xa0) = 0;
        if (local_20) {
            if (target[0x96] == 4)
                return 1;
            if (!combat_is_boss(target)) {
                if (env->get_reward)
                    env->get_reward(env->ud, target);
                if (env->put_event)
                    env->put_event(env->ud, 2, 0xb, 7, rd_s16(target, 2));
            }
            combat_set_status(env, target, 4);
            return 1;
        }
        if (combat_is_hero_unit(env, target) &&
            (env->cur_map_id_ptr ? rd_s16(env->cur_map_id_ptr, 0) : 0) != 1) {
            if (env->set_game_status)
                env->set_game_status(env->ud, 5);
        }
        combat_set_status(env, target, 4);
        return 1;
    }

    /* sobrevive: flinch */
    *(unsigned short *)(target + 0xb8) = 6;
    *(unsigned short *)(target + 0xbe) =
        (unsigned short)(signed char)attacker[0x11];
    if (local_20 == 0) {
        if (target[0x96] != 0xb) {
            combat_set_status(env, target, 5);
            return 1;
        }
        return 1;
    }
    if (!combat_is_boss(target)) {
        if (unitpool_get_enemy_type(target) == 0) {
            if (!combat_decide_run_by_random_rate(env, 0)) {
                combat_set_status(env, target, 5);
            }
            /* else: setBaseWeaponEffect(target, 0x22) — deuda M2b */
        }
        /* arma tipo 6 -> searchAndSetEnemyTarget: deuda M2b (tablas NULL) */
    }
    return 1;
}

/* addHit @0x6afa4. */
void combat_add_hit(CombatEnv *env)
{
    unsigned short old = env->combo_counter;
    env->combo_counter = (unsigned short)(old + 1);
    env->combo_byte = 6;

    int kind = -1;
    if (env->combo_unit) {
        kind = rd_s16(env->combo_unit, 0x13e);
        if (kind >= 0 && env->tbl9) {
            unsigned char case9 = env->tbl9[kind * 9];
            if (case9 < 5) {
                /* jumptable @ELF 0x5afe0 = [3,5,3,5,5]: casos {0,2} -> 8,
                 * {1,3,4} -> 0xb */
                env->combo_byte = (case9 == 0 || case9 == 2) ? 8 : 0xb;
                return;
            }
        } else if (kind >= 0) {
            kind = -1;   /* sin tbl9 no hay switch (tablas neutras) */
        }
    }

    env->max_combo = (short)old;
    int v = (int)(short)(old + 1) - 1;
    int hidx = (int)env->combo_hero_idx;
    if (hidx >= 0 && hidx < 4) {   /* el original confía en el global; el port acota */
        if (env->combo_max_tbl[hidx] < v) {
            env->combo_max_tbl[hidx] = v;
            if (1 < v)
                env->combo_flag_f = 0xf;
        }
    }
    if (0 < old) {
        env->combo_flag_10 = 10;
        if (env->hit_last != env->hit_cur)
            env->hit_last = env->hit_cur;
    }
}

/* addKill @0x6af28 (updateCashDungeonMonsterTotalCount: deuda M2d). */
void combat_add_kill(CombatEnv *env)
{
    int hidx = (int)env->combo_hero_idx;
    if (hidx >= 0 && hidx < 4)
        env->kill_count_tbl[hidx] += 1;
    if (env->kill_prev == env->hit_cur) {
        unsigned short s = (unsigned short)(env->kill_streak + 1);
        env->kill_streak = s;
        if (1 < s) {
            env->kill_flag_f = (unsigned char)s;
            env->kill_flag_10 = 0xf;
        }
    } else {
        env->kill_prev = env->hit_cur;
        env->kill_streak = 1;
    }
}

/* ACTION_ATTACK_commonAct @0x64070. */
void combat_action_attack_common_act(CombatEnv *env, unsigned char *u)
{
    if (rd_s16(u, 0xa6) == 0 && u[0] == env->leader_idx) {
        /* rama líder: combo/espada en el suelo (M2b); sin arma
         * (weapon_combo_short < 0) el original no hace nada */
        return;
    }
    unsigned char *target = NULL;
    if (rd_u16(u, 0xa0) == 1) {
        target = env->pool->units + (size_t)rd_u16(u, 0xa2) * 0x1e0;
        if (target[0x96] == 4)
            target = NULL;
    }
    int attack_type = 0;
    int w10 = 0;
    if (env->char_data) {
        int rec = rd_s16(u, 2);
        attack_type = rd_s16(env->char_data, rec * 0x1a + 2);
        w10 = rd_u16(env->char_data, rec * 0x1a + 0x10);
    }
    if (attack_type == 1) {
        /* putMissile: deuda M2b (skills/proyectiles) */
    } else {
        combat_hit_sword_attack(env, u);
    }
    *(unsigned short *)(u + 0xae) = (unsigned short)w10;
    if (u[0x96] != 4)
        combat_set_status(env, u, 0);
}
