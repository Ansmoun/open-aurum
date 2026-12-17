/* combat.c — combate núcleo melee (M2a). Ver combat.h para el mapa de
 * globals/slots y docs/contract_combat.md para el contrato completo.
 * Todos los offsets de unidad están verificados contra pdc + asm (ELF =
 * Ghidra - 0x10000). El original accede al record como short* (param_1[n]
 * = byte 2n); aquí se usa el pool crudo de bytes con lecturas explícitas.
 */
#include "combat.h"
#include "skill.h"
#include "move.h"
#include "blade.h"
#include "effectstate.h"

#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* --- helpers de lectura del record (short* del original) --- */





































/* --- M2b: combo de arma del líder --- */

















/* --- skillHitUnit @0x62818 (ELF 0x52818) --- */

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

/* setBaseWeaponEffect @0x57712 (ELF 0x47712; port fuerte en
 * unitstatus.c): u[0xd4] = effect; si effect == 0x22: u[0xc9] = 0,
 * setUnitStatus(u, 0x2d) (bl 0x68df0, via el hook set_status como el
 * resto de combat.c) y u[0xd5] = 0x1e. */
static void combat_set_base_weapon_effect(const CombatEnv *env,
                                          unsigned char *u, int effect)
{
    if (!u)
        return;
    u[0xd4] = (unsigned char)effect;
    if (effect != 0x22)
        return;
    u[0xc9] = 0;
    combat_set_status(env, u, 0x2d);
    u[0xd5] = 0x1e;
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

/* closeUnitBetweenO @0x57b22 y closeUnitBetweenUP @0x57cd0 (u540; cuerpos
 * identicos byte a byte, contract_combate §12.3/§12.4). Truco adcs fiel:
 * carry de cmp rad2,d2 (unsigned) + signo de d2 (lsrs #31) + signo de
 * rad2 (asrs #31), truncado a u8. */
static unsigned close_unit_between_impl(const unsigned char *u, int x,
                                        int y, int radius)
{
    int dx = (int)*(const short *)(u + 0x92) - x;
    int dy = (int)*(const short *)(u + 0x94) - y;
    int d2 = dx * dx + dy * dy;
    int rad2 = radius * radius;
    unsigned carry = (unsigned)rad2 >= (unsigned)d2 ? 1u : 0u;

    return (unsigned char)(((unsigned)d2 >> 31) + (rad2 >> 31) + carry);
}

unsigned combat_close_unit_between_o(const unsigned char *u, int x, int y,
                                     int radius)
{
    return close_unit_between_impl(u, x, y, radius);
}

unsigned combat_close_unit_between_up(const unsigned char *u, int x, int y,
                                      int radius)
{
    return close_unit_between_impl(u, x, y, radius);
}

/* hitElementDamage @0x57664 (ELF 0x47664): dano elemental x3 segun el
 * elemento ((s8) 5o arg; jump table via __gnu_thumb1_case_uqi):
 * 1 -> a*3, 2 -> c*3, 3 -> b*3, 4 -> d*3, resto 0. */
int combat_hit_element_damage(int a, int b, int c, int d, int elem)
{
    switch ((signed char)elem) {
    case 1:
        return a * 3;
    case 2:
        return c * 3;
    case 3:
        return b * 3;
    case 4:
        return d * 3;
    default:
        return 0;
    }
}

/* setWeaponEffectDataIndex @0x76d50 (ELF 0x66d50) /
 * getWeaponEffectDataIndex @0x76d60 (ELF 0x66d60): par str/ldr del
 * int de indice de efecto de arma (global 0x7f694 via *(GOT 0x79da4)). */
void combat_set_weapon_effect_data_index(unsigned int *slot, int v)
{
    if (slot)
        *slot = (unsigned int)v;
}

int combat_get_weapon_effect_data_index(const unsigned int *slot)
{
    return slot ? (int)*slot : 0;
}

/* setWeaponDamageEffect @0x58d38 (ELF 0x48d38): elige el efecto de
 * particula del golpe de arma. param_3 (kind) = 0 usa los stats i32 del
 * record hero (0x58/0x54/0x5c/0x60), resto los de 0x48/0x44/0x4c/0x50;
 * param_4 (elem) = 0 auto-detecta el stat dominante (a<1 -> 0, luego
 * mayor de b/c/d escalados -> 3/4/1/2). Cada stat se escala con su
 * resistencia s16 del record fx (0x66/0x64/0x68/0x6a, divisor -300 =
 * DAT_00058fa0). El id de efecto sale de wtype_tbl (u16; idx 0x9f si
 * kind != 0, 0xd4 si kind == 0; *(GOT 0x795c0) -> 0x11e872, .bss
 * runtime) y el bit de grupo de effbit_tbl[eff*9] (ldrb u8; *(GOT
 * 0x792e0) -> 0xeeaf0, datos ELF): bit 7/8 = grupo y exacto (tipos 9,
 * 0xd/0x13/0xc/0x12), bits 4-6 = setShake(4,4) + y-0xf (8,
 * 0xd/0x11/0xc/0x10), bits 0-3 = y-0xf (7, 0xd/0xf/0xc/0xe), sin bit =
 * return. createParticleObject(x, y, 1, type, 0). */
void combat_set_weapon_damage_effect(const CombatEnv *env,
                                     const unsigned char *stats,
                                     const unsigned char *fx,
                                     const unsigned short *wtype_tbl,
                                     const unsigned char *effbit_tbl,
                                     int kind, int elem)
{
    const int DIV = -300;   /* DAT_00058fa0 = 0xfffffed4 */
    int eff, a, b, c, d, x, y, type;
    unsigned int bit, mask;

    if (!stats || !fx || !wtype_tbl || !effbit_tbl)
        return;
    eff = (int)(short)wtype_tbl[(kind == 0) ? 0xd4 : 0x9f];
    if (eff < 0)
        return;
    if (elem == 0) {
        int b0 = (kind == 0) ? 0x58 : 0x48;
        int b1 = (kind == 0) ? 0x54 : 0x44;
        int b2 = (kind == 0) ? 0x5c : 0x4c;
        int b3 = (kind == 0) ? 0x60 : 0x50;

        a = rd_s32(stats, b0);
        a += a * rd_s16(fx, 0x66) / DIV;
        b = rd_s32(stats, b1);
        b += b * rd_s16(fx, 0x64) / DIV;
        c = rd_s32(stats, b2);
        c += c * rd_s16(fx, 0x68) / DIV;
        d = rd_s32(stats, b3);
        d += d * rd_s16(fx, 0x6a) / DIV;
        if (a < 1) {
            a = 0;
            elem = 0;
        } else {
            elem = 3;
        }
        if (a < b) {
            elem = 4;
            a = b;
        }
        if (a < c) {
            elem = 1;
            a = c;
        }
        if (a < d)
            elem = 2;
    }
    bit = effbit_tbl[eff * 9];
    if (bit > 8)
        return;
    mask = 1u << (int)(signed char)bit;
    x = rd_s16(fx, 0x92);
    y = rd_s16(fx, 0x94);
    if (mask & 0x180) {
        if ((unsigned)(elem - 1) > 3)
            type = 9;
        else if (elem == 1)
            type = 0xd;
        else if (elem == 2)
            type = 0x13;
        else if (elem == 3)
            type = 0xc;
        else
            type = 0x12;
    } else if (mask & 0x70) {
        if (env->set_shake)
            env->set_shake(env->ud, 4, 4);
        y -= 0xf;
        if ((unsigned)(elem - 1) > 3)
            type = 8;
        else if (elem == 1)
            type = 0xd;
        else if (elem == 2)
            type = 0x11;
        else if (elem == 3)
            type = 0xc;
        else
            type = 0x10;
    } else if (mask & 0xf) {
        y -= 0xf;
        if ((unsigned)(elem - 1) > 3)
            type = 7;
        else if (elem == 1)
            type = 0xd;
        else if (elem == 2)
            type = 0xf;
        else if (elem == 3)
            type = 0xc;
        else
            type = 0xe;
    } else {
        return;
    }
    if (env->particle)
        env->particle(env->ud, x, y, 1, type, 0);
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

/* decideRunByRandomRate @0x6bb80 (ELF): UNA llamada getRandom(10000) y el
 * rate logic decide con ese valor (asm @0x6bb86). */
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

/* searchCloseTarget @0x5bb3c: devuelve la unidad del pool con menor
 * closeUnitDistance al origen; NULL si no hay candidata (init 0xf4240). */
unsigned char *combat_search_close_target(const CombatEnv *env,
                                          const unsigned char *origin)
{
    unsigned char *units = env->pool->units;
    const unsigned char *counts = env->pool->unit_counts;
    /* type 1 -> lista de NUESTROS (base, counts[0]); resto -> enemigos
     * (+0xa0, counts[1]). Entradas de 4 B con el pool-idx (divergencia
     * host 64-bit, ver unitpool.c). */
    const unsigned char *list;
    int n;
    if (rd_s16(origin, 0xa6) == 1) {
        list = env->pool->unit_index;
        n = (signed char)counts[0];
    } else {
        list = env->pool->unit_index + 0xa0;
        n = (signed char)counts[1];
    }

    int best = -1;
    int best_d = COMBAT_INIT_RANGE2;
    for (int i = 0; i < n; i++) {
        unsigned int pidx = *(const unsigned int *)(list + (size_t)i * 4);
        const unsigned char *u = units + (size_t)pidx * 0x1e0;
        if ((signed char)u[0] == -1 || u[0x96] == 4)
            continue;
        int d = combat_close_unit_between(origin, u);
        if (d < best_d) {
            best = (signed char)u[0];
            best_d = d;
        }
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
    combat_set_combo(env);          /* setCombo @0x5b76c (M2b) */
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
            } else {
                combat_set_base_weapon_effect(env, target, 0x22);
            }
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

/* cPtO @0x70d10: pixel -> tile (división C con truncado hacia 0). */
static int c_pto(int px)
{
    return px / 0x12;
}

/* getNextComboType @0x5b6f0 (base GOT 0x89eb8): tipo de combo siguiente
 * según combo_tbl_c[wcs] (bit 7 = cadena activa) y la fila (hero*5+wcs) de
 * combo_tbl_d (stride 0x14) con cursor; límite = (s8)combo_tbl_a[fila].
 * Tabla NULL -> 0 (neutro). */
static int combat_get_next_combo_type(CombatEnv *env)
{
    int wcs = (int)(signed char)env->weapon_combo_short;
    if (!env->combo_tbl_c)
        return 0;
    unsigned char b = env->combo_tbl_c[wcs];
    if ((int)(b << 24) < 0) {
        int row = (int)env->combo_hero2 * 5 + wcs;
        int cur = (int)(signed char)env->combo_cursor;
        b = env->combo_tbl_d ? env->combo_tbl_d[row * 0x14 + cur] : 0;
        int limit = env->combo_tbl_a
                        ? (int)(signed char)env->combo_tbl_a[row]
                        : 0;
        if (cur != limit - 1)
            env->combo_cursor = (unsigned char)(cur + 1);
        else
            env->combo_cursor = 0;
        return (int)(signed char)b;
    }
    env->combo_tbl_c[wcs] = 0xff;
    env->combo_cursor = 0;
    return (int)(signed char)b;
}

/* setCombo @0x5b76c (asm 0x5b76c..0x5b856). */
void combat_set_combo(CombatEnv *env)
{
    int hero = (int)env->combo_hero_idx;
    if (hero < 0 || !env->leader_unit || !env->combo_tbl_a ||
        !env->combo_tbl_b)
        return;
    unsigned char *leader = env->leader_unit;
    *(short *)(leader + 0xac) = 0;
    int count = (int)(signed char)env->combo_idx;
    unsigned int sum_a = 0;
    for (int k = 0; k < count; k++)
        sum_a = (sum_a + env->combo_tbl_a[hero + k * 5]) & 0xff;
    int next = combat_get_next_combo_type(env);
    env->combo_next_type_byte = (unsigned char)next;
    int row = (int)(signed char)env->combo_idx * 5 + hero;
    unsigned int base = (unsigned int)(row * 10);
    unsigned int sum_b1 = 0;
    for (int i = 0; i < next - (int)sum_a; i++) {
        unsigned char b = env->combo_tbl_b[base + i];
        if (!(b & 0x80))
            sum_b1 = (sum_b1 + b) & 0xff;
    }
    unsigned int sum_b2 = 0;
    for (int i = 0; i <= next - (int)sum_a; i++) {
        unsigned char b = env->combo_tbl_b[base + i];
        if (!(b & 0x80))
            sum_b2 = (sum_b2 + b) & 0xff;
    }
    env->combo_delay_byte = (unsigned char)sum_b2;
    *(short *)(leader + 0xac) = (short)(int)(signed char)sum_b1;
    env->weapon_combo_short = (short)(int)(signed char)sum_b1;
}

/* resetCombo @0x5b980. */
void combat_reset_combo(CombatEnv *env)
{
    int hero = (int)env->combo_hero_idx;
    if (hero < 0)
        return;
    if (env->combo_tbl_c)
        env->combo_tbl_c[0] = 0;
    env->combo_next_type_byte = 0xff;
    env->weapon_combo_short = -1;
    if (env->combo_hero_tbl)
        env->combo_hero_tbl[hero] = 0xff;
    env->combo_flag_89a60 = 0;
}

/* checkPositionMoveO @0x33728 (board de env->pool).
 * Epilogo @0x337d0-0x337f8: o==-1 y o==unit_idx -> 1; occ==0x7f -> 0;
 * ldrsh units+occ*0x1e0+0xa6 == 2 -> 0; si no -> flag5!=0. */
int combat_check_position_move_o(const CombatEnv *env, int tx, int ty,
                                 int unit_idx, unsigned char flag5)
{
    const unsigned char *board = env->pool->field_map;
    const unsigned char *units = env->pool->units;
    int w = (signed char)board[0x5155];
    int h = (signed char)board[0x5156];
    if (ty < 0 || tx < 0)
        return 0;
    if (tx >= w || ty >= h)
        return 0;
    unsigned char occ = board[tx * 0x33 + ty + 0x4728 + 4];
    int o = (signed char)occ;
    if (o != 0x7f && !(occ & 0x80) &&
        *(const short *)(units + (size_t)unit_idx * 0x1e0 + 0xa6) == 1) {
        if (ty < 1 || tx < 1)
            return 0;
        if (tx >= w - 1 || ty >= h - 1)
            return 0;
    }
    int result = 0;
    if ((units[unit_idx * 0x1e0 + 0x12] == 6) ||
        board[tx * 0x33 + ty + 0xd] == 0) {
        if (o == -1 || o == unit_idx) {
            result = 1;
        } else if (o == 0x7f) {
            result = 0;
        } else if (*(const short *)(units + (size_t)o * 0x1e0 + 0xa6) == 2) {
            result = 0;
        } else {
            result = (flag5 != 0);
        }
    }
    return result;
}

/* moveMapP @0x6a12c (removeUnitPosition @0x33598 inline). */
int combat_move_map_p(CombatEnv *env, unsigned char *u, int dx, int dy,
                      unsigned char flag5)
{
    unsigned char *board = env->pool->field_map;
    int tx = c_pto(rd_s16(u, 0x92));
    int ty = c_pto(rd_s16(u, 0x94));
    if (tx < (signed char)board[0x5155] && ty < (signed char)board[0x5156] &&
        board[tx * 0x33 + ty + 0x472c] == (unsigned char)(signed char)u[0])
        board[tx * 0x33 + ty + 0x472c] = 0xff;
    *(short *)(u + 0x92) = (short)(rd_s16(u, 0x92) + dx);
    *(short *)(u + 0x94) = (short)(rd_s16(u, 0x94) + dy);
    int ntx = c_pto(rd_s16(u, 0x92));
    int nty = c_pto(rd_s16(u, 0x94));
    unitpool_set_unit_map_obj_position(env->pool, ntx, nty, u[0], flag5);
    return tx != ntx || ty != nty;
}

/* moveMapSword @0x6a1c0 (asm 0x6a1c0..0x6a2a2; dir_tbl = *(int*)0x89490,
 * board = *(int*)0x89420 + x*0x33 + y + 0x472c, cPtO @0x70d10,
 * checkPositionMoveO @0x33728, moveMapP @0x6a12c). */
void combat_move_map_sword(CombatEnv *env, unsigned char *u, int dir,
                           int step)
{
    if (!env->dir_tbl || !env->pool || !env->pool->field_map)
        return;
    const signed char *dt = (const signed char *)env->dir_tbl;
    int x1 = rd_s16(u, 0x92) + dt[dir * 2] * 0x12;
    int y1 = rd_s16(u, 0x94) + dt[dir * 2 + 1] * 0x12;
    const unsigned char *board = env->pool->field_map;
    int tx1 = c_pto(x1), ty1 = c_pto(y1);
    int w = (signed char)board[0x5155], h = (signed char)board[0x5156];
    if (tx1 >= 0 && ty1 >= 0 && tx1 < w && ty1 < h) {
        unsigned char solid = board[tx1 * 0x33 + ty1 + 0x472c];
        if (solid > 0x7f &&
            !combat_check_position_move_o(env, tx1, ty1,
                                          (signed char)u[0], 0))
            return;
    }
    int dx = step * dt[dir * 2];
    int dy = step * dt[dir * 2 + 1];
    if (combat_check_position_move_o(env, c_pto(rd_s16(u, 0x92) + dx),
                                     c_pto(rd_s16(u, 0x94) + dy),
                                     (signed char)u[0], 0))
        combat_move_map_p(env, u, dx, dy, 0);
}

/* checkSpecialComboKey @0x5b87c (jumptable @0x5b8a8 = 0x17,0x17,0x03,
 * 0x17,0x17 -> casos {0,1,3,4} @0x5b8d6, caso 2 @0x5b8ae; tabla de casos
 * @0x8786c = 1,3,5,7). Indices: r4 <- **(0x894a4) = combo_idx (solo
 * case_tbl @0x5b8d0), r2 <- **(0x899a4) = combo_hero_idx (checks,
 * dispatch y escrituras hero_tbl [r1,r2]). Rama dir-igual @0x5b91c
 * escribe hero_tbl[hero] = flag_89a64 y cae en @0x5b93e: flag_89a64 = 1. */
void combat_check_special_combo_key(CombatEnv *env)
{
    static const unsigned char case_tbl[4] = {1, 3, 5, 7}; /* @0x8786c */
    int idx = (int)env->combo_hero_idx;
    if (idx < 0 || idx > 4)
        return;
    if (!env->combo_hero_tbl)
        return;
    if (env->combo_hero_tbl[idx] <= 0x7f)
        return;
    unsigned char cidx = env->combo_idx;
    if (idx == 2) {
        if (env->combo_special_gate == 0)
            return;
        if (env->combo_flag_89a60 != 0)
            return;
        env->combo_hero_tbl[idx] =
            (cidx <= 2) ? case_tbl[cidx] : env->combo_flag_89a60;
        return;
    }
    if (env->combo_flag_89a64 != 0)
        return;
    if (env->sword_queue_byte == 0) {
        if ((int)(signed char)env->combo_key_gate > 0)
            env->combo_flag_89a64 = 1;
        return;
    }
    env->sword_queue_byte = env->combo_flag_89a64;
    env->combo_state2_byte = 8;
    if (env->combo_next_type_byte <= 0x7f)
        return;
    unsigned char *leader = env->leader_unit;
    if (!leader)
        return;
    if ((int)(signed char)leader[0x97] == (int)env->combo_want_dir) {
        env->combo_hero_tbl[idx] = env->combo_flag_89a64;
        env->combo_flag_89a64 = 1;
        return;
    }
    *(short *)(leader + 0xac) =
        (short)(int)(signed char)env->combo_delay_byte;
}

/* updateCombo @0x5be14 (asm 0x5be14..0x5bec2). */
void combat_update_combo(CombatEnv *env)
{
    unsigned char *leader = env->leader_unit;
    if (!leader)
        return;
    if (env->combo_state_byte == 8 || env->combo_gate_89a6c == 0) {
        env->combo_gate_89a6c = 0;
        env->weapon_combo_short = (short)(env->weapon_combo_short + 1);
        combat_check_special_combo_key(env);
        if ((int)*(short *)(leader + 0xac) <
            (int)(signed char)env->combo_delay_byte)
            return;
        combat_set_unit_attack_direction(env, leader);
        if ((int)env->combo_hero_idx > 4)
            return;
        unsigned int mask = 1u << (unsigned)env->combo_hero_idx;
        if (mask & 0x1b) {
            if (env->combo_flag_89a64 == 0) {
                combat_set_status(env, leader, 0);
                return;
            }
            env->combo_flag_89a64 = 0;
        } else {
            if ((int)(mask << 29) >= 0)
                return;
            if (env->combo_special_gate != 0) {
                if (env->combo_hero_tbl && env->combo_hero_tbl[2] > 0x7f) {
                    combat_set_status(env, leader, 0);
                    return;
                }
                env->combo_flag_89a60 = 1;
            }
        }
        combat_set_combo(env);
    } else {
        combat_set_status(env, leader, 0);
    }
}

/* attackEnemyInCircle @0x631bc / attackEnemyInRect @0x632e0 (port comun).
 * Lista contraria segun a6 (1 -> base/counts[0], detail 1; resto ->
 * +0xa0/counts[1], detail = (s8)base[skill] + (s8)add[skill] con
 * skill >= 0, neutro a 0 con tablas NULL). Filtro de walk: u[0] < 0x80
 * y status != 4. shape 0 = rect (closeUnitBetweenPoint != 0), shape 1 =
 * circulo (withinRange <= radio^2). skill < 0 -> normalHitUnit;
 * skill >= 0 -> skillHitUnit; siempre flyMeToTheMoon(att, tgt, fly). */
static void combat_attack_enemy_area(CombatEnv *env,
                                     const struct BladeEnv *benv,
                                     unsigned char *attacker, int x, int y,
                                     int a, int b, int fly, int skill,
                                     int shape)
{
    unsigned char *units = env->pool->units;
    const unsigned char *counts = env->pool->unit_counts;
    const unsigned char *list;
    int n, detail;

    if (rd_s16(attacker, 0xa6) == 1) {
        list = env->pool->unit_index;
        n = (signed char)counts[0];
        detail = 1;
    } else {
        list = env->pool->unit_index + 0xa0;
        n = (signed char)counts[1];
        detail = 0;
        if (skill >= 0)
            detail = (env->enemy_skill_detail_base
                          ? (int)env->enemy_skill_detail_base[skill]
                          : 0) +
                     (env->enemy_skill_detail_add
                          ? (int)env->enemy_skill_detail_add[skill]
                          : 0);
    }
    for (int i = 0; i < n; i++) {
        unsigned int pidx = *(const unsigned int *)(list + (size_t)i * 4);
        unsigned char *t = units + (size_t)pidx * 0x1e0;
        if (t[0] >= 0x80 || t[0x96] == 4)
            continue;
        if (shape ? (combat_within_range(x, y, rd_s16(t, 0x92),
                                         rd_s16(t, 0x94)) > a * a)
                  : !combat_close_unit_between_point(x, y, a, b,
                                                     rd_s16(t, 0x92),
                                                     rd_s16(t, 0x94)))
            continue;
        if (skill >= 0)
            combat_skill_hit_unit(env, benv, attacker, skill, detail, t);
        else
            combat_normal_hit_unit(env, attacker, t);
        if (env->fly_to_the_moon)
            env->fly_to_the_moon(env->ud, attacker, t, fly);
    }
}

/* createAttackEffect @0x32fec. */
void combat_create_attack_effect(CombatEnv *env, unsigned char *u,
                                 int row, int match)
{
    int dir = (int)(signed char)u[0x97];

    for (int i = 0; i < 0x29; i++) {
        int v = env->attack_effect_tbl
                    ? (int)(signed char)env->attack_effect_tbl[(size_t)row *
                                                               0x29 + i]
                    : 0;
        if (v < 0)
            return;
        if (v != match)
            continue;
        int eid = env->attack_effect_id_tbl
                      ? (int)(signed short)*(const unsigned short *)(
                            env->attack_effect_id_tbl + (size_t)row * 0x52 +
                            i * 2)
                      : 0;
        int kind = env->attack_effect_kind_tbl
                       ? (int)(signed char)env->attack_effect_kind_tbl[
                             (size_t)row * 0x29 + i]
                       : 0;
        int k2 = (kind == 2) ? 1 : ((dir == 4) ? 0 : kind);
        int frames = env->effect_total_frame
                         ? env->effect_total_frame(env->ud, eid)
                         : 0;
        if (env->create_effect_object)
            env->create_effect_object(env->ud, (int)rd_s16(u, 0x92),
                                      (int)rd_s16(u, 0x94), k2, dir, eid,
                                      frames);
    }
}

/* attackEnemyInRect @0x632e0. */
void combat_attack_enemy_in_rect(CombatEnv *env, const struct BladeEnv *benv,
                                 unsigned char *attacker, int x, int y,
                                 int w, int h, int fly, int skill)
{
    combat_attack_enemy_area(env, benv, attacker, x, y, w, h, fly, skill, 0);
}

/* attackEnemyInCircle @0x631bc. */
void combat_attack_enemy_in_circle(CombatEnv *env, const struct BladeEnv *benv,
                                   unsigned char *attacker, int x, int y,
                                   int radius, int fly, int skill)
{
    combat_attack_enemy_area(env, benv, attacker, x, y, radius, 0, fly,
                             skill, 1);
}

/* attackEnemyUsingSkill @0x67418 (asm 0x67418..0x67562). */
void combat_attack_enemy_using_skill(CombatEnv *env,
                                     const struct BladeEnv *benv,
                                     const unsigned char *req)
{
    int skill = *(const int *)(req + 4);            /* ldr r6,[r0,#4] @0x6741e */
    unsigned char *units = env->pool->units;        /* *(0x8935c) @0x6742c */
    unsigned char dir = req[0xc];                   /* ldrb @0x6742a */
    unsigned char *attacker = units +               /* idx*0x1e0 @0x67420..36 */
                             (size_t)*(const int *)(req + 8) * 0x1e0;
    const unsigned char *rec = env->skill_tbl0x12 + /* *(0x89bf8)+s*0x12 @0x67438..3e */
                               (env->skill_tbl0x12 ? (size_t)skill * 0x12 : 0);
    int mult = env->skill_tbl0x12 ? rd_s16(rec, 6) : 0;   /* ldrsh +6 @0x67442 */
    int shape = env->skill_tbl0x12 ? (int)rec[8] : 0;     /* ldrb +8 @0x67446 */
    int w = env->skill_tbl0x12 ? rd_s16(rec, 0xa) : 0;    /* ldrsh +0xa @0x6744c */
    int h = env->skill_tbl0x12 ? rd_s16(rec, 0xc) : 0;    /* ldrsh +0xc @0x67452 */
    int mode = env->skill_tbl0x12 ? rd_s16(rec, 0xe) : 0; /* ldrh +0xe @0x67456 */
    int fly = env->skill_tbl0x12 ? rd_s16(rec, 0x10) : 0; /* ldrsh +0x10 @0x6745c */
    int detail = 1;                                 /* movs r1,#1 @0x6746c */
    int x = *(const int *)(req + 0x20);             /* ldr r3,[r4,#0x20] @0x6748a */
    int y = *(const int *)(req + 0x24);             /* ldr r3,[r4,#0x24] @0x674a6 */

    if (combat_is_hero_unit(env, attacker)) {       /* bl 0x58d48 @0x67468 */
        detail = (unsigned char)(                   /* lsls 24/lsrs 24 @0x67480..84 */
            (env->enemy_skill_detail_base
                 ? (unsigned char)env->enemy_skill_detail_base[skill]
                 : 0) +
            (env->enemy_skill_detail_add
                 ? (unsigned char)env->enemy_skill_detail_add[skill]
                 : 0));
    }
    if (mult != 0 && env->dir_tbl) {                /* cmp r2,#0 @0x6748c/0x674a8 */
        const signed char *dt = (const signed char *)env->dir_tbl;
        x += mult * (int)dt[(int)(signed char)(dir * 2)];       /* @0x67496..9a */
        y += mult * (int)dt[(int)(signed char)(dir * 2) + 1];   /* ldrb+1 @0x674b8 */
    }
    if (shape == 0)                                 /* cmp r2,#0 @0x674c8 */
        combat_set_hit_new_pos(&x, &y, &w, &h,      /* bl 0x573e8 @0x674dc */
                               (int)(signed char)dir);
    if (mode == 0) {                                /* lsls 16/asrs 16 @0x674e2 */
        unsigned char *found = combat_search_close_target_inside_range(
            env, attacker, x, y, w, h, (int)(signed char)shape); /* bl 0x4bbe8 @0x67502 */
        if (found) {                                /* subs r4,r0,#0 @0x67506 */
            combat_skill_hit_unit(env, benv, attacker, skill, /* bl 0x52818 @0x67516 */
                                  (int)(signed char)detail, found);
            if (env->fly_to_the_moon)               /* bl 0x4778c @0x67520 */
                env->fly_to_the_moon(env->ud, attacker, found, fly);
        }
    } else if (mode == 1) {                         /* cmp r3,#1 @0x674e8 */
        if (shape == 0)                             /* bl 0x532e0 @0x67548 */
            combat_attack_enemy_in_rect(env, benv, attacker, x, y, w, h,
                                        fly, skill);
        else if (shape == 1)                        /* bl 0x531bc @0x6755c */
            combat_attack_enemy_in_circle(env, benv, attacker, x, y, w,
                                          fly, skill);
    }
}

/* hitWeaponAttack @0x6340c (asm 0x6340c..0x63682). Jumptables:
 * @0x634c0 (accion 2, index (u8)hero = [2,4,ret,4,4] -> setShake(2,2)
 * hero 0 / (4,4) hero 1/3/4 / return hero 2), @0x6364e (SFX index hero =
 * [0xd,0xe,0xf,0xd,0xe] -> play @0x68a20) y @0x6366e (igual al SFX).
 * Tabla de accion *(int*)0x89b70; tablas de area por hero *(int*)
 * 0x89b4c/0x89b50/0x89b74/0x89b54/0x89b58 (0x89b74 con records s16
 * stride 0xe y escribe 0x1081 en *(int*)0x89b78); mode-byte 0x89b48 =
 * (action == 1); dir_tbl = *(int*)0x89490. */
void combat_hit_weapon_attack(CombatEnv *env)
{
    unsigned char *leader = env->leader_unit;
    if (!leader)
        return;
    if (env->weapon_combo_short < 0)
        return;
    if (!env->combo_hit_tbl)
        return;
    int hero = (int)(signed char)env->combo_hero_idx;
    int cidx = (int)(signed char)env->combo_idx;
    int entry = (cidx * 5 + hero) * 0x58 + env->weapon_combo_short;
    if (entry < 0)
        return;
    combat_create_attack_effect(env, leader, cidx * 5 + hero,
                                env->weapon_combo_short);
    env->stat_pair_mode = 0;
    int action = (int)(signed char)env->combo_hit_tbl[entry];
    if (action < 0)
        return;
    if (action > 1) {
        if (action != 2)
            return;
        if (hero < 0 || hero > 4)
            return;
        if (hero == 2)
            return;
        int v = (hero == 0) ? 2 : 4;
        if (env->set_shake)
            env->set_shake(env->ud, v, v);
        return;
    }
    env->stat_pair_mode = (unsigned char)action;
    int shape, mode2, mult, bw, bh, fly;
    if (hero < 0 || hero > 4) {
        shape = 0;
        mode2 = 0;
        mult = 0;
        bw = 0;
        bh = 0;
        fly = 0;
    } else {
        int nxt = (int)(signed char)env->combo_next_type_byte;
        int rec = (nxt < 0) ? 0 : nxt; /* next con bit7 = OOB en el
                                        * original; el port usa el
                                        * record 0 */
        const unsigned char *t = env->combo_area_tbl[hero];
        if (!t)
            return;
        if (hero == 2) {
            env->combo_89b78 = 0x1081u;
            shape = rd_s16(t, rec * 0xe);
            mode2 = rd_s16(t, rec * 0xe + 2);
            mult = rd_s16(t, rec * 0xe + 4);
            bw = rd_s16(t, rec * 0xe + 6);
            bh = rd_s16(t, rec * 0xe + 8);
            fly = rd_s16(t, rec * 0xe + 0xc);
        } else {
            shape = (int)(signed char)t[rec * 7];
            mode2 = (int)(signed char)t[rec * 7 + 1];
            mult = (int)(signed char)t[rec * 7 + 2];
            bw = (int)(signed char)t[rec * 7 + 3];
            bh = (int)(signed char)t[rec * 7 + 4];
            fly = (int)(signed char)t[rec * 7 + 6];
        }
    }
    int dir = (int)(signed char)leader[0x97];
    int x = rd_s16(leader, 0x92);
    int y = rd_s16(leader, 0x94);
    if (mult != 0 && env->dir_tbl) {
        const signed char *dt = (const signed char *)env->dir_tbl;
        x += mult * (int)dt[dir * 2];
        y += mult * (int)dt[dir * 2 + 1];
    }
    if (shape == 0)
        combat_set_hit_new_pos(&x, &y, &bw, &bh, dir);
    if (mode2 == 0) {
        unsigned char *found = combat_search_close_target_inside_range(
            env, leader, x, y, bw, bh, (unsigned char)shape);
        if (cidx == 2) {
            int g = 0;
            if (env->shoot_grenade)
                g = env->shoot_grenade(env->ud, found,
                                       (int)env->sword_active);
            if (g != 0 && env->set_shake)
                env->set_shake(env->ud, 4, 4);
        } else if (found) {
            combat_normal_hit_unit(env, leader, found);
            if (env->fly_to_the_moon)
                env->fly_to_the_moon(env->ud, leader, found, fly);
        }
    } else if (mode2 == 1) {
        if (shape == 0)
            combat_attack_enemy_in_rect(env, NULL, leader, x, y, bw, bh,
                                        fly, -1);
        else if (shape == 1)
            combat_attack_enemy_in_circle(env, NULL, leader, x, y, bw,
                                          fly, -1);
    }
    if (hero < 0 || hero > 4)
        return;
    static const int sfx[5] = {0xd, 0xe, 0xf, 0xd, 0xe};
    if (env->play_sound)
        env->play_sound(env->ud, sfx[hero]);
}

/* ACTION_ATTACK_commonAct @0x64070. */
void combat_action_attack_common_act(CombatEnv *env, unsigned char *u)
{
    if (rd_s16(u, 0xa6) == 0 && u[0] == env->leader_idx) {
        /* rama líder @0x6409e..0x64194 (M2b): sin arma (weapon_combo_short
         * < 0) o sin tabla de acciones el original no hace nada */
        if (env->weapon_combo_short < 0 || !env->combo_action_tbl)
            return;
        int entry = ((int)env->combo_idx * 5 + (int)env->combo_hero_idx) *
                        0x58 +
                    env->weapon_combo_short;
        unsigned char action = env->combo_action_tbl[entry];
        env->combo_action_byte = action;
        if (action == 0) {
            env->sword_trace_cnt = 0;
        } else {
            int dir = (action & 0x80) ? move_rotate_direction(u[0x97], 4)
                                      : u[0x97];
            if (env->sword_trace_flag == 0) {
                env->sword_trace_dir = (signed char)dir;
                env->sword_trace_flag = 1;
                int cnt = env->sword_trace_cnt;
                env->sword_trace_x[cnt] = rd_u16(u, 0x92);
                env->sword_trace_y[cnt] = rd_u16(u, 0x94);
                if (cnt < 9)
                    env->sword_trace_cnt = (unsigned char)(cnt + 1);
            }
            combat_move_map_sword(env, u, dir, (signed char)action);
        }
        combat_hit_weapon_attack(env);     /* hitWeaponAttack @0x6340c */
        combat_update_combo(env);
        if (env->put_event)
            env->put_event(env->ud, 2, 0, c_pto(rd_s16(u, 0x92)),
                           c_pto(rd_s16(u, 0x94)));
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
        /* @0x641e2: putMissile(-1, attack_type, target|NULL, u, 0);
         * target NULL si u[0xa0] != 1 o el record esta muerto (0x96==4). */
        if (env->skill)
            skill_put_missile(env->skill, -1, attack_type, target, u, 0);
    } else {
        combat_hit_sword_attack(env, u);
    }
    *(unsigned short *)(u + 0xae) = (unsigned short)w10;
    if (u[0x96] != 4)
        combat_set_status(env, u, 0);
}

/* Nivel de buff: 1 por defecto; con flag de heroe (o bloque 0x52 sobre
 * objetivo heroe) = (s8)my[kind] + (s8)add[kind] (ldrsb @0x529e6 / ldrb +
 * sxtb @0x529ee; GOT 0x795ec -> 0x11c37f y 0x797ec -> 0x11c31d). Tablas
 * NULL = estado .bss a 0 (nivel 0). */
static int skill_buff_lvl(const BladeEnv *benv, int kind, int use_lvl)
{
    if (!use_lvl)
        return 1;
    if (!benv->my_skill_lvl_tbl || !benv->add_skill_lvl_tbl)
        return 0;
    return (int)(signed char)benv->my_skill_lvl_tbl[kind] +
           (int)(signed char)benv->add_skill_lvl_tbl[kind];
}

/* getfluctuantNumber @0x6bbd4 con el RNG del env: n == 0 -> 0 sin
 * consumir; si no 1 + rand_less(n), negado si decide(0x32). */
static int skill_fluctuant(const CombatEnv *env, int n)
{
    int r;
    if (n == 0)
        return 0;
    r = (env->rand_less ? env->rand_less(n) : 0) + 1;
    if (combat_decide_run_by_random_rate(env, 0x32) != 0)
        r = -r;
    return r;
}

/* getEffectTotalFrame @0x76b58 + createEffectObject @0x76c64 (A5, deuda):
 * orden del asm (frame primero); NULL = frames 0 / no-op. */
static void skill_effect(const CombatEnv *env, int px, int py, int a,
                         int dir, int type)
{
    int frames = env->effect_total_frame
                     ? env->effect_total_frame(env->ud, type) : 0;
    if (env->create_effect_object)
        env->create_effect_object(env->ud, px, py, a, dir, type, frames);
}

/* skillHitUnit @0x62818 (ELF 0x52818..0x531a0): dano de skill activa.
 * skill = id de skill (SFX en skill_use_tbl[skill*0x1a+0xa] y detalle
 * getSkillDetailDataValue(skill, detail_base)); benv aporta los detalles
 * (0x2f..0x53), my/add lvl y getBladeSkill(4). */
void combat_skill_hit_unit(CombatEnv *env, const struct BladeEnv *benv,
                           unsigned char *attacker, int skill,
                           int detail_base, unsigned char *target)
{
    int hero, nonhero, local_28, local_2c, rate, acc, diff;
    int local_40, local_38, iVar13, local_3c, sp10, dmg, lvl, v;
    int print_type;

    /* gates: charIdx < 0 en ambos, objetivo NPC (tipo 2) o muerto
     * (0x52830..0x52866) */
    if (rd_s16(attacker, 2) < 0)
        return;
    if (rd_s16(target, 2) < 0)
        return;
    if (rd_s16(target, 0xa6) == 2)
        return;
    if ((signed char)target[0x96] == 4)
        return;

    hero = combat_is_hero_unit(env, attacker);
    nonhero = !hero;

    if (nonhero) {
        local_28 = (rd_s16(attacker, 0xa6) == 0);
        /* gate global *(int*)0x11bba8 > 0 = fallo fijo (0x52892..9a) */
        if (env->skill_miss_gate > 0) {
            dmg_print(env, 7, (short)(rd_u16(target, 0x92) - 0xf),
                      rd_s16(target, 0x94), -1);
            return;
        }
        /* esquiva: eff = (s16)combo_unit[0x1a8] (mismo slot que u43);
         * tbl9[eff*9] == 9 -> rate = (s16)u2[0x80] / 2 (trunc, asm
         * 0x528c2..c8); si no 0 */
        rate = 0;
        if (env->combo_unit) {
            int eff = rd_s16(env->combo_unit, 0x1a8);
            if (eff >= 0 && env->tbl9 && env->tbl9[eff * 9] == 9)
                rate = rd_s16(target, 0x80) / 2;
        }
    } else {
        local_28 = 0;
        rate = 0;
    }
    /* decideRun(rate) consume RNG SIEMPRE (hero: rate 0) */
    if (combat_decide_run_by_random_rate(env, rate)) {
        dmg_print(env, 7, (short)(rd_u16(target, 0x92) - 0xf),
                  rd_s16(target, 0x94), -1);
        return;
    }

    local_2c = (local_28 | (hero & 0xff)) & 0xff;

    /* punteria (solo attacker de party y objetivo et != 3; asm 0x528f8) */
    if (local_2c != 0 && unitpool_get_enemy_type(target) != 3) {
        diff = rd_s16(target, 0x90) - rd_s16(attacker, 0x90);
        acc = rd_s16(attacker, 0x78);
        if (diff >= 1)
            acc = (diff < 4) ? acc - 10
                : (diff < 7) ? acc - 0x1e
                : (diff < 0xb) ? acc - 0x32 : acc - 0x5a;
        if (acc > 0x5f)
            acc = 0x5f;
        else if (acc < 5)
            acc = 5;
        if (combat_decide_run_by_random_rate(env, acc)) {
            if (!combat_can_boss_damage(env, target)) {
                dmg_print(env, 7, (short)(rd_u16(target, 0x92) - 0xf),
                          rd_s16(target, 0x94), -1);
                return;
            }
        } else {
            dmg_print(env, 2, (short)(rd_u16(target, 0x92) - 0xf),
                      rd_s16(target, 0x94), -1);
            return;
        }
    }

    /* stats base + bloques de buff (asm 0x529bc..0x52ce0) */
    local_40 = rd_s32(attacker, 0x34);
    local_38 = rd_s16(target, 0x70);
    iVar13 = rd_s32(attacker, 0x38);

    /* 0x2f/0x31/0x35 (nivel heroe): escalan ataque (u1[0x38]) y
     * local_40 (u1[0x34]) con divisor 100 */
    {
        static const int atk_kinds[3] = {0x2f, 0x31, 0x35};
        for (int i = 0; i < 3; i++) {
            if (!combat_check_activated_skill_buff(env, attacker,
                                                   atk_kinds[i]))
                continue;
            lvl = skill_buff_lvl(benv, atk_kinds[i], hero);
            v = blade_get_skill_detail_data_value(benv, atk_kinds[i], lvl);
            iVar13 += iVar13 * v / 100;
            local_40 += local_40 * v / 100;
        }
    }
    /* 0x37 (byte u1[idx*0xc+0x1a8], nivel NO-heroe, divisor -100) */
    {
        int idx = combat_get_unit_affected_buff_index(env, 0x37);
        if (attacker[idx * 0xc + 0x1a8] != 0) {
            lvl = skill_buff_lvl(benv, 0x37, nonhero);
            v = blade_get_skill_detail_data_value(benv, 0x37, lvl);
            iVar13 += iVar13 * v / -100;
            local_40 += local_40 * v / -100;
        }
    }
    /* 0x51 (heroe, nivel > 0 y hp < max*40/100): +100 sobre ambos */
    if (hero) {
        lvl = skill_buff_lvl(benv, 0x51, 1);
        if (lvl > 0 && rd_s32(attacker, 0x1c) <
                           rd_s32(attacker, 0x20) * 40 / 100) {
            v = blade_get_skill_detail_data_value(benv, 0x51, lvl);
            iVar13 += iVar13 * v / 100;
            local_40 += local_40 * v / 100;
        }
    }
    /* 0x30/0x32 (checkActivatedSkillBuff u2, nivel NO-heroe): solo
     * local_38, divisor 100 */
    {
        static const int def_kinds[2] = {0x30, 0x32};
        for (int i = 0; i < 2; i++) {
            if (!combat_check_activated_skill_buff(env, target,
                                                   def_kinds[i]))
                continue;
            lvl = skill_buff_lvl(benv, def_kinds[i], nonhero);
            v = blade_get_skill_detail_data_value(benv, def_kinds[i], lvl);
            local_38 += local_38 * v / 100;
        }
    }
    /* 0x38 (byte u2, nivel heroe, divisor -100): solo local_38 */
    {
        int idx = combat_get_unit_affected_buff_index(env, 0x38);
        if (target[idx * 0xc + 0x1a8] != 0) {
            lvl = skill_buff_lvl(benv, 0x38, hero);
            v = blade_get_skill_detail_data_value(benv, 0x38, lvl);
            local_38 += local_38 * v / -100;
        }
    }
    /* 0x3c (byte u2 y getBladeSkill(4) > 0, divisor -100) */
    {
        int idx = combat_get_unit_affected_buff_index(env, 0x3c);
        if (target[idx * 0xc + 0x1a8] != 0) {
            int bs = blade_get_blade_skill_value(benv, 4);
            if (bs > 0)
                local_38 += local_38 * bs / -100;
        }
    }
    /* 0x52 (attacker NO-heroe; nivel 1 o my+add si u2 es heroe con
     * nivel > 0; hp u2 <= max*40/100): local_38, divisor 100 */
    if (nonhero) {
        lvl = 1;
        if (combat_is_hero_unit(env, target)) {
            lvl = skill_buff_lvl(benv, 0x52, 1);
            if (lvl <= 0)
                goto buff_2d;
        }
        if (rd_s32(target, 0x1c) <= rd_s32(target, 0x20) * 40 / 100) {
            v = blade_get_skill_detail_data_value(benv, 0x52, lvl);
            local_38 += local_38 * v / 100;
        }
    }

buff_2d:
    /* 0x2d (nivel heroe): decideRun(v) -> ataque puro; si no media
     * floor((iVar13 + local_40) / 2) (asrs 0x52d2c) */
    if (combat_check_activated_skill_buff(env, attacker, 0x2d)) {
        lvl = skill_buff_lvl(benv, 0x2d, hero);
        v = blade_get_skill_detail_data_value(benv, 0x2d, lvl);
        if (combat_decide_run_by_random_rate(env, v) != 0)
            local_3c = iVar13;
        else
            local_3c = (iVar13 + local_40) >> 1;
    } else {
        local_3c = (iVar13 + local_40) >> 1;
    }

    /* detalle de la skill invocada (0x52d30..3e) */
    v = blade_get_skill_detail_data_value(benv, skill, detail_base);
    local_40 = local_3c * v / 100;

    /* 0x53 (heroe): base = (s16)skill_party_stat (0x11c57e); mismo gate
     * hp < max*40/100; luego local_40 += local_40 * r4 / 500 (asm
     * 0x53186: 0xfa << 1) */
    if (hero) {
        int r4 = env->skill_party_stat;
        lvl = skill_buff_lvl(benv, 0x53, 1);
        if (lvl > 0 && rd_s32(attacker, 0x1c) <
                           rd_s32(attacker, 0x20) * 40 / 100) {
            v = blade_get_skill_detail_data_value(benv, 0x53, lvl);
            r4 += r4 * v / 100;
        }
        local_40 += local_40 * r4 / 500;
    }

    /* fluctuacion (getfluctuantNumber(local_40 / 20), asm 0x52d96..9e) y
     * base: u2[0x6c] != 0 = invulnerable (dano 1) */
    dmg = 1;
    if (target[0x6c] == 0) {
        dmg = local_40 + skill_fluctuant(env, local_40 / 20) - local_38;
        if (dmg <= 0)
            dmg = 1;
    }

    /* elementos: stat_pair_mode (0x11c574, el mismo byte que u43/M2b)
     * elige el par de stats i32 del atacante; resistencias s16 del
     * objetivo 0x66/0x64/0x68/0x6a (asm 0x52dbc..0x52e34) */
    {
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
        sp10 = dmg + combat_element_damage(
                          e1, e2, e3, e4, rd_s16(target, 0x66),
                          rd_s16(target, 0x64), rd_s16(target, 0x68),
                          rd_s16(target, 0x6a));
    }

    /* 0x34 ABSORBE (nivel no-heroe): el atacante roba sp10 hp; print
     * type hero?1:0; muerte del atacante con map-id != 1 en heroe
     * (asm 0x52e36..0x52f16) */
    if (combat_check_activated_skill_buff(env, target, 0x34)) {
        lvl = skill_buff_lvl(benv, 0x34, nonhero);
        v = blade_get_skill_detail_data_value(benv, 0x34, lvl);
        if (combat_decide_run_by_random_rate(env, v) != 0) {
            *(int *)(attacker + 0x1c) -= sp10;
            dmg_print(env, hero ? 1 : 0, rd_s16(attacker, 0x92),
                      rd_s16(attacker, 0x94), sp10);
            if (*(int *)(attacker + 0x1c) <= 0 &&
                (signed char)attacker[0x96] != 4) {
                if (hero) {
                    if (env->cur_map_id_ptr &&
                        rd_s16(env->cur_map_id_ptr, 0) != 1)
                        if (env->set_game_status)
                            env->set_game_status(env->ud, 5);
                } else if (!combat_is_boss(attacker)) {
                    if (env->get_reward)
                        env->get_reward(env->ud, attacker);
                    if (env->put_event)
                        env->put_event(env->ud, 2, 0xb, 7,
                                       rd_s16(attacker, 2));
                }
                combat_set_status(env, attacker, 4);
            }
            skill_effect(env, rd_s16(target, 0x92), rd_s16(target, 0x94),
                         1, (signed char)target[0x97], 0xb0);
            return;
        }
    }

    /* 0x36 BARRERA (nivel no-heroe, gate u2[0x24] i32 > 0): absorbe en
     * el contenedor 0x24; el print muestra sp10 completo aunque la
     * barrera la absorba (asm 0x52f18..0x52f9c) */
    {
        int barrier = 0;
        if (combat_check_activated_skill_buff(env, target, 0x36) &&
            rd_s32(target, 0x24) > 0) {
            lvl = skill_buff_lvl(benv, 0x36, nonhero);
            v = blade_get_skill_detail_data_value(benv, 0x36, lvl);
            barrier = combat_decide_run_by_random_rate(env, v);
            if (barrier) {
                if (rd_s32(target, 0x24) > sp10)
                    *(int *)(target + 0x24) -= sp10;
                else {
                    *(unsigned int *)(target + 0x24) = 0;
                    barrier = 0;
                }
                skill_effect(env, rd_s16(target, 0x92),
                             rd_s16(target, 0x94), 1,
                             (signed char)target[0x97], 0xb2);
            }
        }
        if (!barrier) {
            *(int *)(target + 0x1c) -= sp10;
            if (hero) {
                /* max dano por kind: index = (s8)*0x110a20 * 4 sobre
                 * *(int*)0x10ee20 (asm 0x52fac..c2) */
                if (env->dmg_kind_byte && env->max_dmg_tbl) {
                    int k = (int)(signed char)*env->dmg_kind_byte;
                    if (env->max_dmg_tbl[k * 4] < sp10)
                        env->max_dmg_tbl[k * 4] = sp10;
                }
                print_type = 0;
            } else {
                print_type = local_28 ? 0 : 1;
            }
        } else {
            print_type = hero ? 0 : (local_28 ? 0 : 1);
        }
    }
    dmg_print(env, print_type, rd_s16(target, 0x92), rd_s16(target, 0x94),
              sp10);

    if (*(int *)(target + 0x1c) <= 0) {
        /* muerte: limpia target idx del atacante (u16 u1[0xa0] = 0) */
        *(unsigned short *)(attacker + 0xa0) = 0;
        if (local_2c == 0) {
            /* atacante enemigo: mata al heroe objetivo (map id != 1) */
            if (combat_is_hero_unit(env, target) && env->cur_map_id_ptr &&
                rd_s16(env->cur_map_id_ptr, 0) != 1)
                if (env->set_game_status)
                    env->set_game_status(env->ud, 5);
            combat_set_status(env, target, 4);
            return;
        }
        if ((signed char)target[0x96] != 4) {
            if (!combat_is_boss(target)) {
                if (env->get_reward)
                    env->get_reward(env->ud, target);
                if (env->put_event)
                    env->put_event(env->ud, 2, 0xb, 7, rd_s16(target, 2));
            }
            combat_set_status(env, target, 4);
        }
    } else {
        /* sobrevive: flinch 6 en u16@0xb8 + dir del golpe (s8)u1[0x11]
         * en s16@0xbe (strh asm 0x53096/0x5309e) */
        *(unsigned short *)(target + 0xb8) = 6;
        *(short *)(target + 0xbe) = (short)(signed char)attacker[0x11];
        if (local_2c == 0) {
            if ((signed char)target[0x96] == 0xb)
                return;
            combat_set_status(env, target, 5);
            return;
        }
        if (!combat_is_boss(target)) {
            if (unitpool_get_enemy_type(target) == 0)
                combat_set_status(env, target, 5);
            /* mapa tipo 6 (espada) y enemigo et 4: reasigna objetivo
             * (asm 0x530c0..0x530f6) */
            if (env->cur_map_id_ptr && env->map_data_tbl &&
                rd_s16(env->map_data_tbl,
                       rd_s16(env->cur_map_id_ptr, 0) * 0x24) == 6 &&
                unitpool_get_enemy_type(target) == 4 &&
                env->search_enemy_target &&
                env->search_enemy_target(env->ud, target, 1,
                                         env->enemy_target_range2) != 0)
                combat_set_status(env, target, 3);
        }
        /* SFX de la skill: s16 skill_use_tbl[skill*0x1a+0xa] >= 0
         * (asm 0x530fa..0x53114); solo en la rama de party */
        if (env->skill_use_tbl) {
            int sfx = rd_s16(env->skill_use_tbl, skill * 0x1a + 0xa);
            if (sfx >= 0 && env->play_sound)
                env->play_sound(env->ud, sfx);
        }
    }

    if (!hero)
        return;
    /* tail del heroe (asm 0x5312e..0x53184): pick byte 0x110a39 = u[0]
     * del objetivo salvo que el pick actual este muerto (status 4) o su
     * unidad de roster no heroe; pick < 0x80 pone 0x14 en 0x110a38 */
    {
        unsigned char *pb = env->skill_pick_byte;
        if (!pb)
            return;
        if ((signed char)*pb < 0) {
            if ((signed char)target[0x96] == 4)
                goto tail_end;
        } else if (env->roster_units) {
            const unsigned char *ru = env->roster_units +
                (size_t)(int)(signed char)*pb * 0x1e0;
            if ((signed char)ru[0x96] != 4 &&
                unitpool_get_enemy_type((unsigned char *)ru) == 1)
                goto tail_end;
        }
        *pb = target[0];
tail_end:
        if (env->skill_gate_byte && *pb < 0x80)
            *env->skill_gate_byte = 0x14;
    }
}
/* getElementDamageType @0x47698 (u-BM5.81): 1:1 con el trazado
 * capstone fresco (ver combat.h; errata §6.4 del contrato: el asm
 * prueba dX > 0 estricto, no < 0). */
int combat_get_element_damage_type(int d1, int d2, int d3, int d4,
                                   int elem)
{
    elem = (signed char)elem;
    if ((unsigned)(elem - 1) > 3)
        return 0;                        /* bhi 0x476da @0x476aa */
    switch (elem - 1) {                  /* uqi 0x6e990, tabla @0x476b0 */
    case 0:
        return (d1 > 0) ? 3 : 0;         /* asrs/ands @0x476b4-bc */
    case 1:
        return (d3 > 0) ? 1 : 0;         /* lsrs @0x476c0-c4 */
    case 2:
        return (d2 > 0) ? 4 : 0;         /* lsrs/lsls @0x476c8-ce */
    default:
        return (d4 > 0) ? 2 : 0;         /* lsrs/lsls @0x476d2-d8 */
    }
}

/* freeCombatEffectImgs @0x604d0 (u541; contract_combate §6.1, verificado
 * insn a insn contra tools/fase0_dis.py 0x604d0 0x60502). */
void combat_free_effect_imgs(const CombatImgEnv *env)
{
    int i;

    for (i = 0; i != 17; i++) {                 /* off 0..0x44 step 4 */
        void **slot = env->combat_effect_img + i;

        if (*slot) {
            env->gl_destroy_texture(*slot);     /* bl 0x6cc84 @0x604e4 */
            *slot = 0;                          /* str r7(0) @0x604e8 */
        }
    }
    *env->free_memory = 0;                      /* str @0x604f8 */
}

/* freeSkillIconImgs @0x60638 (u541; contract_combate §6.2, verificado
 * insn a insn contra tools/fase0_dis.py 0x60638 0x60662). */
void combat_free_skill_icon_imgs(const CombatImgEnv *env)
{
    int i;

    for (i = 0; i != 3; i++) {                  /* off 0..0xc step 4 */
        void **slot = env->skill_icon_img + i;

        if (*slot) {
            env->gl_destroy_texture(*slot);     /* bl 0x6cc84 @0x6064c */
            *slot = 0;                          /* str r7(0) @0x60650 */
        }
    }
    *env->free_memory = 0;                      /* str @0x60660 */
}

/* loadSkillIconImgs @0x605f4 (u541; contract_combate §6.3, verificado
 * insn a insn contra tools/fase0_dis.py 0x605f4 0x6062a). */
void combat_load_skill_icon_imgs(const CombatImgEnv *env)
{
    int i;

    for (i = 0; i != 3; i++) {                  /* cmp #3 @0x60626 */
        void **slot = env->skill_icon_img + i;  /* lsls #2 @0x605fe */

        if (!*slot) {
            sprintf(env->tmp_buffer, env->skillicon_fmt, i);
                                                    /* blx sprintf @0x60618 */
            env->create_image(slot, env->tmp_buffer);
                                                    /* bl 0x60280 @0x60620 */
        }
    }
}

/* drawCriticalPrint @0x48c50 (Thumb 0x48c50..0x48d20, verificado
 * insn-a-insn con capstone en u544; contract_combate §5.2 con 4
 * CORRECCIONES anotadas abajo). Bucle de 10 records de 0xc sobre
 * criticalPrint (*(GOT 0x79970) = 0x110024; el anchor del contrato
 * "0x79eb4" era generico: el literal 0x30d16 @0x48d24 con add r4,pc
 * @0x48c56 da base 0x48c5a -> slot 0x79970), fin rec == base + 0x78.
 * Camara: ldrh u16 de fieldMap (+0x519e x / +0x51a0 y, GOT 0x79420).
 *   1. CORRECCION (1): solo tipo == 0 dibuja — bmi @0x48c66 salta
 *      tipo < 0 y el `cmp r5,#0; bne` @0x48c7e-80 salta TODO tipo != 0
 *      (el contrato decia ">= 0 dibuja").
 *   2. subtipo (s8)rec[6] == 9 -> setShake(7,5) (bl 0x48124) +
 *      createParticleObject((s16)rec[2], (s16)rec[4], 1, 0, 0)
 *      (bl 0x67b50; r3/sp0 = tipo = 0).
 *   3. scale = 0xa - subtipo; GRP_SetScale(scale) (0x69240); si
 *      scale > 6 -> GRP_SetAlpha(0x96) (0x69230).
 *   4. CORRECCION (2): el -0x2d es sobre Y, no sobre X — x' =
 *      (s16)((u16)rec[2] - camx) @0x48cc0-c2; y' = (s16)((u16)rec[4] -
 *      camy) - 0x2d @0x48cc4-cc (str [sp,#0x14] sobrescribe el y crudo).
 *   5. CORRECCION (3): el icono es combatEffectImg[0] (ldr r0,[r3]
 *      @0x48cdc SIN offset de registro); el QUIRK "indice scale*2" del
 *      contrato es la cuenta r2 = (scale - scale*4) << 1 = -6*scale,
 *      que es el OFFSET Y del icono: GRP_DrawImageEX(icon, x', y' -
 *      6*scale, 4, 0, 0) (bl 0x69736 @0x48cec).
 *   6. GRP_SetScale(5); si scale > 6 -> GRP_SetAlpha(0x96).
 *   7. CORRECCION (4): drawImageNumber @0x6084c con r3 = 4 (el
 *      contrato decia "r3=3 var_8h"): (valor u32 rec[8], x', y', 4,
 *      sp0 = 0, sp4 = 0, sp8 = 3, spc = 0) — el 3 va en sp+8
 *      (@0x48d06 str r3,[sp,#8] con r3 = 3).
 */
void combat_draw_critical_print(const CombatPrintEnv *env)
{
    const unsigned char *rec = env->critical_print;
    const unsigned char *end = rec + 0x78;
    int cam_x = *(const unsigned short *)(env->field_map + 0x519e);
    int cam_y = *(const unsigned short *)(env->field_map + 0x51a0);

    for (; rec != end; rec += 0xc) {         /* @0x48d16..0x48d1c */
        int tipo = (signed char)rec[0];      /* @0x48c60-64 */

        if (tipo < 0 || tipo != 0)           /* bmi @0x48c66 + bne @0x48c80 */
            continue;
        int x16 = (short)(rec[2] | (rec[3] << 8));
        int y16 = (short)(rec[4] | (rec[5] << 8));
        int sub = (signed char)rec[6];       /* ldrsb @0x48c84 */

        if (sub == 9) {                      /* @0x48c86-88 */
            env->set_shake(7, 5);            /* movs r0,#7 / r1,#5 */
            env->create_particle(x16, y16, 1, tipo, tipo);
        }                                    /* ldrsh r0/r1 @0x48c94-98 */
        int scale = 0xa - sub;               /* @0x48ca8-aa */
        env->grp_set_scale(scale);
        if (scale > 6)                       /* ble @0x48cb4 */
            env->grp_set_alpha(0x96);
        int x = (short)(((unsigned short)rec[2] |
                         ((unsigned short)rec[3] << 8)) - cam_x);
        int y = (short)(((unsigned short)rec[4] |
                         ((unsigned short)rec[5] << 8)) - cam_y) - 0x2d;
        env->grp_draw_image_ex(env->combat_effect_img[0], x,
                               y - 6 * scale, 4, 0, 0);
        env->grp_set_scale(5);               /* movs r0,#5 @0x48cf0 */
        if (scale > 6)                       /* ble @0x48cf8 */
            env->grp_set_alpha(0x96);
        env->draw_image_number(*(const unsigned int *)(rec + 8), x, y,
                               4, 0, 0, 3, 0);
    }
}

/* drawDamagePrint @0x467c8 (Thumb 0x467c8..0x46b60, verificado
 * insn-a-insn con capstone en u545; contract_combate §5.1). Bucle de 20
 * records de 0xc sobre damagePrint (*(0x79eb4 + 0x78) = 0x11009c; lit
 * 0x336e0 @0x46a68 + 0xfffffab8 @0x46a6c verificados), fin base + 0xf0.
 * Camara: u16 de fieldMap (slot 0x79eb4 - 0xa94 = 0x79420) +0x519e/
 * +0x51a0, resta truncada a u16 y sxth en cada uso. Switch tipo 0..0xf
 * (jumptable uhi @0x46812 verificada word a word; tipo < 0 o > 0xf ->
 * siguiente record; NO hay skip de tipo != 0 como en criticalPrint).
 * Draw comun (casos 1,5,6,10,11,12,13): drawImageNumber(valor, x, y, 4,
 * sp0=4, sp4=0, sp8=3, spc=0) tras el SetColor del caso.
 * CORRECCIONES a §5.1 (u545):
 *   (a) tipos 12/13 NO llevan bloque extra: son SetColor(0xe8bb00 /
 *       0x12c709) + draw comun (0x468e6-ec; el contrato los mandaba al
 *       bloque 0x468bc). El bloque extra (0x468bc..0x468e4) es
 *       exclusivo de los casos 14 y 15.
 *   (b) bloque extra: GRP_DrawSubImageEX(x - 0x1e, y, 0xb, 0xb,
 *       gamePlayingImg[0], 0x8b, 0, 3, 4, 0) — r3 = 0xb (h), no 0x8b;
 *       el img es gamePlayingImg[0] (ldr r3,[r3] @0x468ca) y la firma
 *       real es (x, y, w, h, img, srcx, srcy, p8, p9, p10).
 *   (c) caso 0: la tabla 0x69240 es GRP_SetScale (no "alpha"):
 *       {8->5, 7->0xf, 6->0xa, 5->8, 4->5, resto->0}; con sub <= 2 el
 *       strh rec[4] -= 6 MUTA el record persistente (0x11009c) pero el
 *       draw usa el y ya cargado (r5 @0x467f4): efecto diferido al
 *       proximo frame, replicado con la misma escritura; SetAlpha(
 *       0x28*(sub+1)) para sub <= 2 y SetAlpha(0xc8) para sub 3..4;
 *       draw con sp0 = 0 (no el 4 del comun: el b 0x46956 salta el
 *       str r3,[sp] @0x46850).
 *   (d) caso 8: GRP_DrawImageEX(img, x, y, 4, 7, 1) — r3 = 4 y el 7 va
 *       en sp0 (el contrato decia "r3=7/sp: 4,1"). idx = {7:1, 6:2,
 *       5:3, 4:4, resto:5} sobre combatEffectImg; SetAlpha(0x32*sub)
 *       con sub <= 3 (muls signed: sub < 0 da alpha negativa) y
 *       SetAlpha(0xc8) en los demas (0x46a3e, alcanzado por 4/5/6/7 y
 *       sub > 3).
 *   (e) caso 9: la cruz usa SIEMPRE y +-ox (d1: (x-ox, y-ox); el
 *       contrato decia (x-ox, y)) y las 4 ramas traen srcy propio
 *       (0, 0xc, 0x18, 0x25) con tamanos (0xc,0xc)x2, (0xd,0xc),
 *       (0xa,0xc) y spc=4; img = combatEffectImg[0xe].
 *   (f) casos 2/4: GRP_DrawSubImage(x, y, 0x2f, 0x15,
 *       gamePlayingImg[4], sp4 = 0x2f en el caso 2 y 0 en el 4) —
 *       el contrato no distinguia el sp4.
 */
void combat_draw_damage_print(DamagePrintEnv *env)
{
    unsigned char *rec = env->damage_print;
    unsigned char *end = rec + 0xf0;
    int camx = *(const unsigned short *)(env->field_map + 0x519e);
    int camy = *(const unsigned short *)(env->field_map + 0x51a0);

    for (; rec != end; rec += 0xc) {         /* @0x46b42..0x46b4c */
        int tipo = (signed char)rec[0];      /* @0x467e0-4 */

        if (tipo < 0 || (unsigned int)tipo > 0xf)
            continue;                        /* bpl/b @0x467e6-8, bls */
        int x = (short)(((rec[2] | (rec[3] << 8)) - camx) & 0xffff);
        int y = (short)(((rec[4] | (rec[5] << 8)) - camy) & 0xffff);
        int sub_u = rec[6];
        int sub = (signed char)sub_u;
        unsigned int val = *(const unsigned int *)(rec + 8);
        void *const *gpi = env->game_playing_img;
        void *const *cei = env->combat_effect_img;

        switch (tipo) {                      /* jt uhi @0x46812 */
        case 0: {                            /* 0x468ee */
            int sc = 5;
            if (sub_u != 8) {
                if (sub == 7)
                    sc = 0xf;
                else if (sub == 6)
                    sc = 0xa;
                else if (sub == 5)
                    sc = 8;
                else if (sub == 4)
                    sc = 5;
                else
                    sc = 0;
            }
            env->grp_set_scale(sc);          /* bl 0x69240 @0x46914 */
            if (sub <= 2) {                  /* cmp #2 / bgt @0x4691e-20 */
                unsigned yv = (unsigned)(rec[4] | (rec[5] << 8));
                yv = (yv - 6) & 0xffff;      /* strh @0x46928 */
                rec[4] = (unsigned char)yv;
                rec[5] = (unsigned char)(yv >> 8);
                env->grp_set_alpha(0x28 * (sub + 1));
            } else if (sub <= 4) {           /* cmp #4 / bgt @0x46934-6 */
                env->grp_set_alpha(0xc8);
            }
            env->draw_image_number(val, x, y, 4, 0, 0, 3, 0);
            break;                           /* b 0x46956 -> bl 0x46858 */
        }
        case 1:                              /* 0x46832 */
            env->grp_set_color(0xff0000);
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 2: {                            /* 0x46958 */
            if (sub <= 2)
                env->grp_set_alpha(0x32 * sub + 0x37);
            env->grp_draw_subimage(x, y, 0x2f, 0x15, gpi[4], 0x2f, 0,
                                   0, 0);
            break;
        }
        case 4: {                            /* 0x46994 */
            if (sub <= 2)
                env->grp_set_alpha(0x32 * sub + 0x37);
            env->grp_draw_subimage(x, y, 0x2f, 0x15, gpi[4], 0, 0, 0, 0);
            break;
        }
        case 5:                              /* 0x46838 */
            env->grp_set_color(0xff00);
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 6:                              /* 0x4685e */
            env->grp_set_color(0xff);
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 7: {                            /* 0x469d2 */
            if (sub <= 2)
                env->grp_set_alpha(0x32 * sub + 0x37);
            env->grp_draw_image(gpi[5], x, y, 0, 0);
            break;
        }
        case 8: {                            /* 0x46a08 */
            int idx = 5;
            if (sub_u == 7)
                idx = 1;
            else if (sub == 6)
                idx = 2;
            else if (sub == 5)
                idx = 3;
            else if (sub == 4)
                idx = 4;
            if (sub > 3)
                env->grp_set_alpha(0xc8);    /* 0x46a3e (4/5/6/7 y >3) */
            else
                env->grp_set_alpha(0x32 * sub);
            env->grp_draw_image_ex(cei[idx], x, y, 4, 7, 1);
            break;
        }
        case 9: {                            /* 0x46a94 */
            if (sub <= 4 && (sub_u & 1))
                break;                       /* lsls #0x1f / bmi @0x46a9e */
            int ox = (0xa - sub) * 2;        /* @0x46aa2-6 */
            void *img = cei[0xe];            /* [r5,#0x38] @0x46acc */
            env->grp_draw_subimage(x - ox, y - ox, 0xc, 0xc, img, 0,
                                   0, 4, 0);
            env->grp_draw_subimage(x - ox, y + ox, 0xc, 0xc, img, 0xc,
                                   0, 4, 0);
            env->grp_draw_subimage(x + ox, y - ox, 0xd, 0xc, img, 0x18,
                                   0, 4, 0);
            env->grp_draw_subimage(x + ox, y + ox, 0xa, 0xc, img, 0x25,
                                   0, 4, 0);
            break;
        }
        case 10:                             /* 0x46862 */
            env->grp_set_color(0x499aff);
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 11:                             /* 0x46866 */
            env->grp_set_color(0xf03845);
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 12:                             /* 0x468e6 */
            env->grp_set_color(0xe8bb00);
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 13:                             /* 0x468ea */
            env->grp_set_color(0x12c709);
            env->draw_image_number(val, x, y, 4, 4, 0, 3, 0);
            break;
        case 14:                             /* 0x4686a */
            env->grp_set_color(0x499aff);
            env->draw_image_number(val, x - 0xf, y, 3, 4, 0, 3, 0);
            env->grp_draw_sub_image_ex(x - 0x1e, y, 0xb, 0xb, gpi[0],
                                       0x8b, 0, 3, 4, 0);
            break;
        case 15:                             /* 0x46894 */
            env->grp_set_color(0xf03845);
            env->draw_image_number(val, x - 0xf, y, 3, 4, 0, 3, 0);
            env->grp_draw_sub_image_ex(x - 0x1e, y, 0xb, 0xb, gpi[0],
                                       0x8b, 0, 3, 4, 0);
            break;
        default:
            break;                           /* tipo 3: skip @0x46b42 */
        }
    }
}

/* drawGrenade @0x4b5a8 (Thumb 0x4b5a8..0x4b606, verificado insn-a-insn
 * con capstone en u546; contract_combate §5.3). 2 records de 0x24 en
 * grenadeSlot (*(GOT 0x799ac) = 0x10feec; lit 0x2e3fa @0x4b608, add
 * @0x4b5ae base 0x4b5b2). Por record: rec[0] != 0 (u8) y
 * (s8)rec[1] > 2 (ldrsb + ble @0x4b5be-c0). frame = (int)*g_nGameCounter
 * (*(GOT 0x79250) = 0x1ea100; lit 0x2dc84 @0x4b60c) % 3 via
 * __aeabi_idivmod 0x6ea94 (SIGNED: resto con signo del dividendo); img
 * = m_cEffectImage (*(GOT 0x79a3c; lit 0x2e46c @0x4b610))[frame + 0x37].
 * Coords: x = (s16)rec[+6] - (s16)fieldMap[0x519e], y = (s16)rec[+8] -
 * (s16)fieldMap[0x51a0] (ldrsh AMBOS lados, SIN truncado posterior —
 * a diferencia de los prints §5.1/5.2 que usan ldrh u16). GRP_DrawImage
 * 0x6964a(img, x, y, 4, sp0 = 1). Contrato §5.3 sin erratas de fondo;
 * solo precisar el slot grenadeSlot = 0x799ac (la tabla §5.0 dice
 * 0x79eac, errata; zone.h ya lo tenia bien). */
void combat_draw_grenade(const GrenadeDrawEnv *env)
{
    for (int off = 0; off != 0x48; off += 0x24) {   /* @0x4b600-4 */
        const unsigned char *rec = env->grenade_slot + off;

        if (rec[0] == 0)                 /* @0x4b5b6-8 */
            continue;
        if ((signed char)rec[1] <= 2)    /* @0x4b5be-c0 */
            continue;
        int rem = (int)*env->game_counter % 3;   /* idivmod @0x4b5d2 */
        void *img = env->effect_image[rem + 0x37];
        int x = (short)*(const short *)(rec + 6) -
                (short)*(const short *)(env->field_map + 0x519e);
        int y = (short)*(const short *)(rec + 8) -
                (short)*(const short *)(env->field_map + 0x51a0);
        env->grp_draw_image(img, x, y, 4, 1);    /* bl 0x6964a @0x4b5fc */
    }
}

void combat_draw_missile(const MissileDrawEnv *env)
{
    env->grp_set_color(0xff0000);                /* bl 0x69228 @0x4b62c */
    for (unsigned int off = 0; off != 0x12c; off += 0x14) {
        const unsigned char *rec = env->missile_data + off;

        if ((short)*(const short *)rec + 0x64 == 0)   /* @0x4b63e-40 */
            continue;
        int t = (short)*(const short *)(rec + 0xa);
        const unsigned char *celda = env->direct_point +
                                     ((t << 4) - t) * 0x20 +
                                     0xa4;       /* @0x4b64c-56 */
        int r6 = (short)*(const short *)(celda + 2);  /* @0x4b65a */
        int cam_x = (short)*(const short *)(env->field_map + 0x519e);
        int cam_y = (short)*(const short *)(env->field_map + 0x51a0);
        void *img = env->game_playing_img[0xe8 / 4];  /* *(gpi+0xe8) */
        int x = (short)*(const short *)(rec + 2) - cam_x;
        int y = (short)*(const short *)(rec + 4) - cam_y - 0x12;
                                                             /* @0x4b690/b2 */
        if (r6 == 0)                              /* @0x4b668 */
            env->grp_draw_subimage(x, y, 0x10, 0x10, img, 0x10, 0, 1, 1);
                                                                     /* 0x4b66c-98 */
        else
            env->grp_draw_subimage(x, y, 0x10, 0x10, img, 0, 0, 1, 1);
                                                                     /* 0x4b69a-c2 */
    }
}

void combat_update_grenade(const GrenadeUpdateEnv *env)
{
    for (int off = 0; off != 0x48; off += 0x24) {   /* @0x527de-ec */
        unsigned char *rec = env->grenade_slot + off;
        unsigned char *sub = rec + 8;

        if (rec[0] == 0)                 /* @0x52604-0a */
            continue;
        *(unsigned short *)(rec + 0x12) = *(unsigned short *)(sub + 6);
        *(unsigned short *)(rec + 0x14) = *(unsigned short *)(rec + 0x10);
        *(unsigned short *)(sub + 6) = *(unsigned short *)(rec + 6);
        *(unsigned short *)(rec + 0x10) = *(unsigned short *)(sub + 0);
                                                             /* @0x52610-22 */
        int hit = 0;
        int n = (signed char)env->unit_counts[1];
        const uintptr_t *list = (const uintptr_t *)(env->unit_index + 0xa0);
        for (int i = 0; i < n; i++) {        /* @0x52632-90 */
            const unsigned char *u = (const unsigned char *)list[i];
            int d;

            if ((signed char)u[0x96] == 4)
                continue;
            d = combat_within_range(
                (short)*(const short *)(rec + 6),
                (short)*(const short *)(sub + 0),
                (short)*(const short *)(u + 0x92),
                (short)*(const short *)(u + 0x94) - 0x14);
            /* adcs @0x5266c-6e: hit si d < 0 o (u32)0x270 >= (u32)d */
            if ((int)((unsigned)d >> 31) +
                ((unsigned)0x270 >= (unsigned)d)) {
                hit = 1;
                break;
            }
        }
        if (!hit) {                          /* @0x52692-f8 */
            unsigned char *tgt = *(unsigned char **)(rec + 0x1c);

            if (tgt) {
                if ((signed char)tgt[0x96] == 4)
                    *(unsigned char **)(rec + 0x1c) = (unsigned char *)0;
                else if (combat_within_range(
                             (short)*(const short *)(rec + 6),
                             (short)*(const short *)(sub + 0),
                             (short)*(const short *)(tgt + 0x92),
                             (short)*(const short *)(tgt + 0x94) - 0x14)
                         <= 0x270)           /* ble @0x526d4 */
                    hit = 1;
            } else if (combat_close_unit_between_point(
                           (short)*(const short *)(rec + 6),
                           (short)*(const short *)(sub + 0),
                           0x26, 0x26,
                           (short)*(const short *)(sub + 2),
                           (short)*(const short *)(sub + 4)) != 0) {
                hit = 1;                     /* @0x526f4-8 */
            }
        }
        unsigned int timer = (unsigned int)(unsigned char)(rec[1] + 1);
        rec[1] = (unsigned char)timer;       /* @0x526fa-702 */
        if ((int)(signed char)timer > 0x1e || hit) {   /* @0x52708-e */
            int x = (short)*(const short *)(rec + 6);
            int y = (short)*(const short *)(sub + 0);
            int total;

            env->set_shake(2, 4);            /* bl 0x48124 @0x52714 */
            *env->tmp_grenade_x = x;         /* @0x52728 */
            *env->tmp_grenade_y = y;         /* @0x52730 */
            total = (int)effectstate_total_frame(env->effects, 0x18);
                                                             /* bl 0x66b58 */
            env->create_effect_object(x, y, 1, 0, 0x18, total);
                                                             /* bl 0x66c64 */
            env->hit_target_by_launcher(x, y, 0x1081,
                (int)*(unsigned int *)(rec + 0x18));
                                                             /* bl 0x52560 */
            rec[0] = 0;                      /* @0x5275e */
            *env->launcher_bullet_count = 1; /* @0x52764 */
        } else {                             /* avanza @0x52768-de */
            int dir = (signed char)rec[3];
            int velx = (signed char)rec[4];
            int vely = (signed char)rec[5];
            unsigned int nx = (unsigned int)*(unsigned short *)(rec + 6) +
                (unsigned int)(velx *
                    (signed char)env->dir_result[dir * 2]);
            unsigned int ny = (unsigned int)*(unsigned short *)(sub + 0) +
                (unsigned int)(vely *
                    (signed char)env->dir_result[dir * 2 + 1]);
            unsigned int pasos;
            unsigned char *tgt;
            int x2, y2, nd;

            *(unsigned short *)(rec + 6) = (unsigned short)nx;
            *(unsigned short *)(sub + 0) = (unsigned short)ny;
                                                             /* @0x5277e-94 */
            pasos = (unsigned int)(unsigned char)(rec[2] - 1);
            rec[2] = (unsigned char)pasos;   /* @0x52796-9e */
            if ((signed char)pasos < 0) {    /* bpl @0x527a2 */
                tgt = *(unsigned char **)(rec + 0x1c);
                if (tgt) {
                    x2 = (short)*(const short *)(tgt + 0x92);
                    y2 = (short)*(const short *)(tgt + 0x94);
                } else {
                    x2 = (short)*(const short *)(sub + 2);
                    y2 = (short)*(const short *)(sub + 4);
                }
                nd = skill_get_target_direction(
                    (short)*(const short *)(rec + 6) + 0xf,
                    (short)*(const short *)(sub + 0) + 0xf, x2, y2);
                                                             /* bl 0x60da2 */
                rec[3] = (unsigned char)nd;  /* @0x527d2 */
                rec[2] = (unsigned char)(env->get_random(2) + 1);
                                                             /* @0x527d4-dc */
            }
        }
    }
}

void combat_call_boss_ready_attack_effect(const unsigned char *boss,
                                          int arg2,
                                          const BossReadyEnv *env)
{
    int type16 = (short)*(const short *)(boss + 2);
    int v0 = env->get_boss_data_value(type16, (signed char)boss[0],
                                      *env->boss_skill_num * 3 + 7);
                                                             /* bl 0x5becc */
    int x, y, dir, total;

    if (type16 != 0x72)                  /* @0x5cabc-be */
        return;
    if (v0 == 0x23 && arg2 == 1) {       /* @0x5cac0-cc */
        x = (short)*(const short *)(boss + 0x92);
        y = (short)*(const short *)(boss + 0x94) + 0x3c;
        dir = (signed char)boss[0x97];
        total = (int)effectstate_total_frame(env->effects, 0x14);
                                                             /* bl 0x66b58 */
        env->create_effect_object(x, y, 0, dir, 0x14, total);
                                                             /* bl 0x66c64 */
    } else if (v0 == 0x24 && (arg2 == 5 || arg2 == 2)) {
                                                             /* @0x5caf8-fe */
        x = (short)*(const short *)(boss + 0x92) - 0x3c;
        y = (short)*(const short *)(boss + 0x94) - 0x73;
        dir = (signed char)boss[0x97];
        total = (int)effectstate_total_frame(env->effects, 0x5b);
                                                             /* bl 0x66b58 */
        env->create_effect_object(x, y, 1, dir, 0x5b, total);
                                                             /* bl 0x66c64 */
    }
}

void combat_create_skill_screen_effect_hooks(const unsigned char *unit, int frame,
                                       const SkillScreenEffectEnv *env)
{
    int skill = *(const int *)(unit + 4);                /* ldr @0x56ae8 */
    int fila, col, idx, color_idx, color, alpha, total;

    for (fila = 0; fila < 3; fila++) {                   /* @0x56af4 */
        if ((int)env->skill_data[fila] == skill)
            break;                                       /* @0x56b02 */
    }
    if (fila == 3)                                       /* @0x56b06 */
        return;
    for (col = 0; col < 5; col++) {                      /* @0x56b14 */
        int b = (signed char)env->start_frame[fila * 5 + col];
                                                             /* ldrsb */
        if (b < 0)                                           /* bmi 0x56b28 */
            return;
        if (b == frame)                                      /* @0x56b2c */
            break;
    }
    if (col == 5)                                        /* @0x56b34 */
        return;
    idx = fila * 5 + col;                                /* @0x56b36 */
    color_idx = (signed char)env->color_grid[idx];       /* ldrsb 0x56b3c */
    color = env->colorset[color_idx];                    /* ldr <<2 */
    alpha = (short)env->alpha_data[idx];                 /* ldrsh 0x56b4e */
    total = (signed char)env->total_data[idx];           /* ldrsb 0x56b52 */
    env->set_screen_effect(0, 0, color, alpha, total);   /* bl 0x67904 */
}

void combat_create_skill_effect(unsigned char *unit, int frame,
                                const SkillEffectEnv *env)
{
    int r7 = (unsigned char)unit[0x30];                  /* ldrb 0x56b60 */
    int skill, i;

    env->create_skill_screen_effect(unit, frame);        /* bl 0x56b78 */
    skill = *(const int *)(unit + 4);                    /* ldr 0x56b84 */
    if (skill == 3 || skill == 0x14)                     /* @0x56b88 */
        r7 = 0;
    for (i = 0; i < 0x28; i++) {                         /* @0x56ba2 */
        int f = (signed char)env->frame_data[skill * 0x28 + i];
                                                             /* ldrsb 0x56bb4 */
        int type, total, view, handle;

        if (f < 0)                                       /* bmi 0x56c76 */
            return;
        if (f != frame)                                  /* @0x56bc2 */
            continue;
        type = (short)env->type_data[skill * 0x28 + i];  /* ldrsh 0x56bb6 */
        if ((signed char)unit[0xd] > 0 &&                /* ldrsb 0x56bbc */
            effectstate_skip_make_effect(env->effects, skill, type) != 0)
                                                             /* bl 0x56a9c */
            continue;
        if (type == 0x7b &&                              /* @0x56c6e */
            ((unsigned char)unit[0xc] & 1) != 0)         /* ldrb sp0x14 */
            continue;
        if (type == 0x7c &&                              /* @0x56bde */
            ((unsigned char)unit[0xc] & 1) == 0)
            continue;
        total = (signed char)env->moving_data[skill * 0x28 + i];
                                                             /* ldrsb 0x56bb8 */
        if (total <= 1)                                  /* @0x56bfe */
            total = (short)env->hit_data[skill * 0x12] - f;
                                                             /* ldrsh 0x56c04 */
        else
            total = (int)effectstate_total_frame(env->effects, type);
                                                             /* bl 0x66b58 */
        view = (unsigned char)env->view_data[skill * 0x28 + i];
                                                             /* ldrb 0x56c22 */
        handle = env->create_effect_object(
            *(const int *)(unit + 0x20), *(const int *)(unit + 0x24),
            view, (signed char)unit[0xc], type, total);  /* bl 0x66c64 */
        if (handle < 0)                                  /* blt 0x56c38 */
            return;
        if ((env->moving_data[skill * 0x28 + i] & 1) == 0) {
                                                             /* ands 0x56c40 */
            int off = ((signed char)r7 + 0xc) * 4;
                                                             /* lsls 0x56c48 */
            *(int *)(unit + off + 4) = handle;           /* str 0x56c4e */
        } else {
            continue;                                    /* bne 0x56c66 */
        }
        if ((signed char)r7 == 9)                        /* cmp 0x56c52 */
            r7 = 0;                                      /* adds 0x56c5e */
        else
            r7 = (unsigned char)(r7 + 1);                /* 0x56c56 */
        unit[0x30] = (unsigned char)r7;                  /* strb 0x56c60 */
    }
}

void combat_set_skill_affected_buff(const unsigned char *arg0,
                                    unsigned char *target, int skill,
                                    const SkillAffectedBuffEnv *env)
{
    int idx = env->get_unit_affected_buff_index(arg0, skill);
                                                             /* bl 0x56a84 */
    int lvl, total, x, y, dir;

    if (idx < 0)                                         /* bge 0x5784a */
        return;
    lvl = 1;                                             /* movs r1,#1 */
    if (env->is_hero_unit(arg0) != 0) {                  /* bl 0x58d48 */
        lvl = (int)env->my_skill_level[skill] +
              (int)env->add_skill_level[skill];          /* ldrsb+adds */
    }
    total = env->get_total_counter(skill, lvl);          /* bl 0x5772c */
    idx *= 0xc;                                          /* muls 0x57874 */
    target[idx + 0x1a8] = 1;                             /* strb 0x57884 */
    *(int *)(target + idx + 0x1ac) = -1;                 /* str 0x5788e */
    *(int *)(target + idx + 0x1b0) = total;              /* str 0x57890 */
    if (skill != 0x37 && skill != 0x38)                  /* 0x57892-98 */
        return;
    x = (short)*(const short *)(target + 0x92);
    y = (short)*(const short *)(target + 0x94);
    dir = (signed char)target[0x97];
    env->create_effect_object(x, y, 1, dir, 0xb4,
                              (int)effectstate_total_frame(env->effects,
                                                           0xb4));
                                                             /* 0x578ba-ce */
    env->create_effect_object(x, y, 1, dir, skill == 0x37 ? 0xb5 : 0xb6,
                              (int)effectstate_total_frame(env->effects,
                                                           skill == 0x37 ?
                                                           0xb5 : 0xb6));
                                                             /* 0x5793e-48 */
}

void combat_write_data_buff(const unsigned char *rec,
                            const DataBuffWriteEnv *env)
{
    env->write_boolean((int)rec[0]);                     /* bl 0x498ec */
    env->write_int(*(const int *)(rec + 4));             /* bl 0x49470 */
    env->write_int(*(const int *)(rec + 8));             /* bl 0x49470 */
}

void combat_read_data_buff(unsigned char *rec,
                           const DataBuffReadEnv *env)
{
    rec[0] = (unsigned char)env->read_boolean();         /* bl 0x49c38 */
    *(int *)(rec + 4) = env->read_int();                 /* bl 0x49a94 */
    *(int *)(rec + 8) = env->read_int();                 /* bl 0x49a94 */
}

int combat_get_plus_ability_by_buf(const unsigned char *unit, int buf,
                                   const PlusAbilityEnv *env)
{
    int lvl = 1;                                         /* movs r6,#1 */
    int kind;
    unsigned thr;

    if (env->is_hero_unit(unit) != 0) {                  /* bl 0x58d48 */
        lvl = (int)env->my_skill_level[buf] +
              (int)env->add_skill_level[buf];            /* ldrsb 0x58030 */
        if (lvl <= 0)                                    /* ble 0x5803e */
            return 0;
    }
    if (buf == 0x35 || buf == 0x2c ||                    /* 0x58040-54 */
        (unsigned)(buf - 0x2f) <= 3)
        kind = 0;
    else if ((unsigned)(buf - 0x51) <= 2)                /* 0x58056-5e */
        kind = 1;
    else
        return 0;                                        /* movs 0x5808e */
    if (kind == 0) {                                     /* 0x58060 */
        if (env->check_activated_skill_buff(unit, buf) == 0)
                                                             /* bl 0x577ec */
            return 0;
        return env->get_skill_detail_data_value(buf, lvl);
                                                             /* bl 0x5757c */
    }
    thr = *(const unsigned *)(unit + 0x20) * 0x28 / 0x64u;
                                                             /* blx 0x6e9b8 */
    if (*(const unsigned *)(unit + 0x1c) > thr)          /* bgt 0x58082 */
        return 0;
    return env->get_skill_detail_data_value(buf, lvl);   /* bl 0x5757c */
}

/* initBuffStruct @0x6ba6c (PORTADA en mystat.c): struct de 0xc. */
static void buffs_init_struct(unsigned char *b)
{
    b[0] = 0;
    *(int *)(b + 4) = -1;
    *(int *)(b + 8) = 0;
}

void combat_init_unit_use_buff(unsigned char *u)
{
    int i;

    for (i = 0; i < 11; i++)
        buffs_init_struct(u + i * 0xc + 0xdc);
}

void combat_init_unit_use_summon(unsigned char *u)
{
    int i;

    for (i = 0; i < 6; i++)
        buffs_init_struct(u + i * 0xc + 0x160);
}

void combat_init_unit_affected_buff(unsigned char *u)
{
    int i;

    for (i = 0; i < 4; i++)
        buffs_init_struct(u + i * 0xc + 0x1a8);
}

/* nivel de skill del caster: ldrsb sobre *(0x895ec) = mySkillLevel
 * (campo enemy_skill_detail_add) y *(0x897ec) = addSkillLevel
 * (enemy_skill_detail_base); el original no revisa NULL. */
static int buffs_skill_lvl(const CombatEnv *env, int skill)
{
    int my = env->enemy_skill_detail_add
                 ? env->enemy_skill_detail_add[skill] : 0;
    int add = env->enemy_skill_detail_base
                  ? env->enemy_skill_detail_base[skill] : 0;

    return my + add;
}

static int buffs_total_counter(const struct BladeEnv *benv, int skill,
                               int lvl)
{
    return benv ? blade_get_active_skill_detail_data_total_counter(
                      benv, skill, lvl) : 0;
}

static int buffs_img_handle(const CombatEnv *env)
{
    return env->skill_icon_img
               ? (int)*(const unsigned int *)(const void *)
                     ((const unsigned char *)env->skill_icon_img + 8)
               : 0;
}

void combat_set_skill_affected_buff_env(CombatEnv *env,
                                    const struct BladeEnv *benv,
                                    const unsigned char *caster,
                                    unsigned char *target, int skill)
{
    int idx = combat_get_unit_affected_buff_index(env, skill);
    unsigned char *base;
    int lvl = 1;
    int total;

    if (idx < 0)
        return;
    if (combat_is_hero_unit(env, caster))
        lvl = buffs_skill_lvl(env, skill);
    total = buffs_total_counter(benv, skill, lvl);
    base = target + 0xc * idx;
    base[0x1a8] = 1;                     /* strb @0x57884 */
    *(int *)(base + 0x1ac) = -1;         /* rsbs @0x5788a */
    *(int *)(base + 0x1b0) = total;      /* str @0x57890 */
    if (skill == 0x37 || skill == 0x38) {         /* QUIRK @0x57892 */
        int px = rd_s16(target, 0x92);
        int py = rd_s16(target, 0x94);
        int dir = (int)(signed char)target[0x97];

        if (env->create_effect_object) {
            env->create_effect_object(env->ud, px, py, 1, dir, 0xb4,
                                      env->effect_total_frame
                                          ? env->effect_total_frame(env->ud,
                                                                    0xb4)
                                          : 0);              /* @0x578ce */
            env->create_effect_object(env->ud, px, py, 1, dir,
                                      (skill == 0x37) ? 0xb5 : 0xb6,
                                      env->effect_total_frame
                                          ? env->effect_total_frame(env->ud,
                                              (skill == 0x37) ? 0xb5 : 0xb6)
                                          : 0);              /* @0x57948 */
        }
    }
}

void combat_set_skill_all_affected_buff(CombatEnv *env,
                                        const struct BladeEnv *benv,
                                        const unsigned char *unit, int skill)
{
    const unsigned char *rec;
    const unsigned char *list;
    int mult, modo, w, h, tipo, dir, x, y, n, i;

    if (!env->skill_tbl0x12)
        return;
    rec = env->skill_tbl0x12 + (size_t)skill * 0x12;
    mult = rd_s16(rec, 6);               /* ldrsh @0x5797c */
    modo = (int)rec[8];                  /* ldrb @0x5797e */
    w = rd_s16(rec, 0xa);                /* ldrsh @0x57978 */
    h = rd_s16(rec, 0xc);                /* ldrsh @0x57984 */
    tipo = (int)(short)rd_u16(rec, 0xe); /* ldrh @0x57988 */
    dir = (int)unit[0x97];               /* ldrb @0x5795e */
    x = rd_s16(unit, 0x92);
    if (mult != 0 && env->dir_tbl)       /* @0x5799a-b2 */
        x += mult * (int)(signed char)env->dir_tbl[dir * 2];
    y = rd_s16(unit, 0x94);
    if (mult != 0 && env->dir_tbl)       /* @0x579c2-de */
        y += mult * (int)(signed char)env->dir_tbl[dir * 2 + 1];
    if (modo == 0)                       /* @0x579e0-f4 */
        combat_set_hit_new_pos(&x, &y, &w, &h, (int)(signed char)dir);
    if (tipo == 0) {                     /* @0x579fa */
        unsigned char *tgt = combat_search_close_target_inside_range(
            env, unit, x, y, w, h, (int)(signed char)modo);

        if (tgt)
            combat_set_skill_affected_buff_env(env, benv, unit, tgt, skill);
    } else if (tipo == 1) {              /* @0x57a02 */
        if (rd_s16(unit, 0xa6) == 1) {   /* @0x57a30-46 */
            list = env->pool->unit_index;
            n = (int)(signed char)env->pool->unit_counts[0];
        } else {
            list = env->pool->unit_index + 0xa0;
            n = (int)(signed char)env->pool->unit_counts[1];
        }
        if (modo != 0 && modo != 1)      /* @0x57a56-5e: sin loop */
            return;
        for (i = 0; i < n; i++) {
            unsigned char *u = env->pool->units +
                (size_t)*(const unsigned int *)(const void *)
                    (list + (size_t)i * 4) * 0x1e0;

            if (u[0] > 0x7f || (int)(signed char)u[0x96] == 4)
                continue;                /* @0x57a6a-7a */
            if (modo == 0) {
                if (combat_close_unit_between_point(
                        x, y, w, h, rd_s16(u, 0x92), rd_s16(u, 0x94)))
                    combat_set_skill_affected_buff_env(env, benv, unit, u,
                                                   skill);
            } else if (combat_within_range(x, y, rd_s16(u, 0x92),
                                           rd_s16(u, 0x94)) <= w * w) {
                combat_set_skill_affected_buff_env(env, benv, unit, u, skill);
            }
        }
    }
}

void combat_set_skill_buff(CombatEnv *env, const struct BladeEnv *benv,
                           unsigned char *unit, int skill)
{
    const unsigned char *rec;
    int gate, type, slot, lvl = 1, total;

    if (!env->skill_use_tbl)
        return;
    rec = env->skill_use_tbl + (size_t)skill * 0x1a;
    gate = (int)rec[0];                          /* ldrb @0x57b28 */
    type = (int)(signed char)rec[4];             /* ldrb+asrs @0x57b2e */
    slot = combat_get_unit_use_buff_index(env, type, skill);
    if (gate == 1)                               /* ERRATA §7.5: beq exit */
        return;
    if (type == 0)                               /* @0x57b42-4 */
        return;
    if (combat_is_hero_unit(env, unit))
        lvl = buffs_skill_lvl(env, skill);
    total = buffs_total_counter(benv, skill, lvl);
    if (type == 3) {                             /* @0x57bae */
        combat_set_skill_all_affected_buff(env, benv, unit, skill);
    } else if (type == 1) {                      /* @0x57b94: region +0x160 */
        unsigned char *base = unit + 0xc * slot;

        base[0x160] = (unsigned char)type;       /* strb r3(=1) @0x57ba0 */
        *(int *)(base + 0x164) = -1;             /* @0x57ba8 */
        *(int *)(base + 0x168) = total;          /* @0x57baa */
    } else if (type == 2) {                      /* @0x57b7c: region +0xdc */
        unsigned char *base = unit + 0xc * slot;

        base[0xdc] = 1;                          /* @0x57b88 */
        *(int *)(base + 0xe0) = -1;              /* @0x57b8c-8e */
        *(int *)(base + 0xe4) = total;           /* @0x57b90 */
    }
}

int combat_get_plus_ability_by_buf_env(CombatEnv *env, const struct BladeEnv *benv,
                                   const unsigned char *unit, int buf)
{
    int lvl = 1;

    if (combat_is_hero_unit(env, unit)) {
        lvl = buffs_skill_lvl(env, buf);
        if (lvl <= 0)                            /* @0x5803c-3e */
            return 0;
    }
    if (buf == 0x35 || buf == 0x2c ||
        (unsigned)(buf - 0x2f) <= 3u) {          /* @0x58040-54 */
        if (!combat_check_activated_skill_buff(env, unit, buf))
            return 0;                            /* @0x5806a */
    } else if ((unsigned)(buf - 0x51) <= 2u) {   /* @0x58056-5c */
        if (*(const int *)(const void *)(unit + 0x1c) >
            0x28 * *(const int *)(const void *)(unit + 0x20) / 0x64)
            return 0;                            /* @0x5807e-82 */
    } else {
        return 0;                                /* @0x5808e */
    }
    return benv ? blade_get_skill_detail_data_value(benv, buf, lvl)
                : 0;                             /* bl 0x5757c @0x58088 */
}

void combat_draw_hero_buff_icon(CombatEnv *env, const unsigned char *unit,
                                int arg2)
{
    const unsigned int *pos = env->skill_icon_pos_tbl;
    int img = buffs_img_handle(env);
    int i, drawn = 0;

    (void)arg2;                          /* r1 sin uso en el asm */
    if (!pos || !env->skill_use_tbl)
        return;
    for (i = 0; i < 22; i++) {           /* r6: 0..0x18c step 0x12 */
        int skill = (int)pos[i];         /* ldm r7! @0x57e68 */
        int type = (int)(signed char)
            env->skill_use_tbl[skill * 0x1a + 4];
        int draw = 0;

        if (type == 3) {                 /* @0x57e94 */
            int idx = combat_get_unit_affected_buff_index(env, skill);

            draw = unit[0x1a8 + 0xc * idx] != 0;
        } else if (type > 0 && type <= 2) {          /* @0x57e88 */
            draw = combat_check_activated_skill_buff(env, unit, skill) != 0;
        } else if (buffs_skill_lvl(env, skill) > 0 &&/* @0x57eac-c8 */
                   *(const int *)(const void *)(unit + 0x1c) <=
                   0x28 * *(const int *)(const void *)(unit + 0x20) / 0x64) {
            draw = 1;
        }
        if (draw && env->grp_draw_sub_image)
            env->grp_draw_sub_image(env->ud, 2, 0x41 + 0x14 * drawn,
                                    0x12, 0x12, (const void *)(size_t)img,
                                    0, 0, 0);
        if (draw)
            drawn++;                     /* @0x57ef4-8 */
    }
}

void combat_draw_monster_buff_icon(CombatEnv *env, const unsigned char *unit)
{
    const unsigned int *pos = env->skill_icon_pos_tbl;
    unsigned int buf[22];                /* sp+0x28, 0x58 B */
    int img = buffs_img_handle(env);
    int x0, y0, n = 0, i;

    if (!pos || !env->skill_use_tbl)
        return;
    x0 = rd_s16(unit, 0x92) - env->field_scroll_x;   /* @0x57f2c-3e */
    y0 = rd_s16(unit, 0x94) - env->field_scroll_y;   /* @0x57f46-58 */
    for (i = 0; i < 22; i++) {           /* r7: 0..0x15 */
        int skill = (int)pos[i];         /* ldm r4! @0x57f66 */
        int type = (int)(signed char)
            env->skill_use_tbl[skill * 0x1a + 4];
        int keep = 0;

        if (type == 3) {                 /* @0x57f90 */
            int idx = combat_get_unit_affected_buff_index(env, skill);

            keep = unit[0x1a8 + 0xc * idx] != 0;
        } else if (type > 0 && type <= 2) {          /* @0x57f84 */
            keep = combat_check_activated_skill_buff(env, unit, skill) != 0;
        }
        if (keep)
            buf[n++] = (unsigned int)i;  /* guarda el INDICE r7 @0x57fa8 */
    }
    x0 = x0 + 1 - 9 * n;                 /* @0x57fb6-c2 */
    y0 = y0 - 0x3c;                      /* @0x57fc6 */
    for (i = 0; i < n; i++) {
        if (env->grp_draw_sub_image)
            env->grp_draw_sub_image(env->ud, x0 + 0x14 * i, y0, 0x12, 0x12,
                                    (const void *)(size_t)img,
                                    0x12 * (int)buf[i], 0, 0);
    }
}

void combat_set_summon_affected_buff(CombatEnv *env,
                                     const struct BladeEnv *benv,
                                     unsigned char *target, int total)
{
    int idx = combat_get_unit_affected_buff_index(env, 0x3c);
    unsigned char *base;

    if (idx < 0)
        return;                          /* @0x58688-8a */
    if (benv)
        blade_get_blade_skill(benv, 4);  /* @0x5868e: resultado sin uso */
    base = target + 0xc * idx;
    base[0x1a8] = 1;                     /* strb @0x586a0 */
    *(int *)(base + 0x1ac) = -1;         /* @0x586ac */
    *(int *)(base + 0x1b0) = total;      /* @0x586b2 */
}

void combat_set_summon_buff(CombatEnv *env, const struct BladeEnv *benv,
                            int total)
{
    const unsigned char *rec;
    const unsigned char *list;
    unsigned char *hero;
    int dir, alcance, modo, w, h, tipo, x, y, skill, n, i;

    if (!benv || !env->skill_tbl0x12 || !env->pool->unit_index)
        return;
    hero = env->pool->units +                        /* *unitIndex @0x586c6 */
           (size_t)*(const unsigned int *)(const void *)
               env->pool->unit_index * 0x1e0;
    dir = (int)hero[0x97];                           /* ldrb @0x586d0 */
    rec = env->skill_tbl0x12 + 0x3f6;                /* skill fija 85 */
    alcance = (int)rd_u16(rec, 0);                   /* ldrh @0x586d6 */
    modo = (int)rd_u16(rec, 2);                      /* ldrh @0x586de (u8) */
    w = rd_s16(rec, 4);                              /* ldrsh @0x586e4 */
    h = rd_s16(rec, 6);                              /* ldrsh @0x586ec */
    tipo = (int)rd_u16(rec, 8);                      /* ldrh @0x586f2 */
    skill = blade_get_blade_skill(benv, 4);          /* bl 0x58608 @0x586fc */
    if (skill <= 0)
        return;                                      /* @0x58702-06 */
    x = rd_s16(hero, 0x92);
    if (alcance != 0 && env->dir_tbl)                /* @0x58716-26 */
        x += alcance * (int)(signed char)env->dir_tbl[dir * 2];
    y = rd_s16(hero, 0x94);
    if (env->dir_tbl)                                /* @0x5873a-4e */
        y += alcance * (int)(signed char)env->dir_tbl[dir * 2 + 1];
    if ((unsigned char)modo == 0)                    /* @0x58754-68 */
        combat_set_hit_new_pos(&x, &y, &w, &h, (int)(signed char)dir);
    if (tipo == 0) {                                 /* @0x5876c-72 */
        unsigned char *tgt = combat_search_close_target_inside_range(
            env, hero, x, y, w, h, (int)(signed char)modo);

        if (tgt)
            combat_set_summon_affected_buff(env, benv, tgt, total);
    } else if (tipo == 1) {                          /* @0x58774-8 */
        if (rd_s16(hero, 0xa6) == 1) {               /* @0x587a4-b4 */
            list = env->pool->unit_index;
            n = (int)(signed char)env->pool->unit_counts[0];
        } else {
            list = env->pool->unit_index + 0xa0;
            n = (int)(signed char)env->pool->unit_counts[1];
        }
        if (modo != 0 && modo != 1)                  /* @0x587be-ca */
            return;
        for (i = 0; i < n; i++) {
            unsigned char *u = env->pool->units +
                (size_t)*(const unsigned int *)(const void *)
                    (list + (size_t)i * 4) * 0x1e0;

            if (u[0] > 0x7f || (int)(signed char)u[0x96] == 4)
                continue;                            /* @0x587d4-e6 */
            if (modo == 0) {
                if (combat_close_unit_between_point(
                        x, y, w, h, rd_s16(u, 0x92), rd_s16(u, 0x94)))
                    combat_set_summon_affected_buff(env, benv, u, total);
            } else if (combat_within_range(x, y, rd_s16(u, 0x92),
                                           rd_s16(u, 0x94)) <= w * w) {
                combat_set_summon_affected_buff(env, benv, u, total);
            }
        }
    }
}

static const unsigned char *gren_unit(const CombatGrenadeEnv *env,
                                      unsigned int slot)
{
    return (slot && env->units) ? env->units[slot - 1] : 0;
}

/* updateGrenade @0x525ec: tick de las granadas en vuelo. Ver
 * combat.h para el detalle insn a insn y las erratas del contrato. */
void combat_update_grenade_env(const CombatGrenadeEnv *env)
{
    int off;

    if (!env->grenades)
        return;
    for (off = 0; off != 0x48; off += 0x24) {
        unsigned char *rec = env->grenades + off;       /* r4/r7 */
        int hit;
        int i;
        int n;
        const unsigned char *const *table2;
        const unsigned char *target;
        int x;
        int y;
        int dir;

        if (rec[0] == 0)
            continue;                  /* b 0x527de @0x5260a */
        *(unsigned short *)(rec + 0x12) =
            *(const unsigned short *)(rec + 0xe);       /* @0x52610-14 */
        *(unsigned short *)(rec + 0x14) =
            *(const unsigned short *)(rec + 0x10);      /* @0x52616-1a */
        *(unsigned short *)(rec + 0xe) =
            *(const unsigned short *)(rec + 6);         /* @0x5261c-1e */
        *(unsigned short *)(rec + 0x10) =
            *(const unsigned short *)(rec + 8);         /* @0x52620-2 */
        x = rd_s16(rec, 6);
        y = rd_s16(rec, 8);

        /* Detección de impacto: tabla 2 de unidades (unitIndex+0xa0,
         * count[1] entradas), sale al primer hit. */
        hit = 0;
        table2 = (const unsigned char *const *)env->unit_table2;
        n = env->unit_count ? (signed char)env->unit_count[1] : 0;
        for (i = 0; i < n && !hit; i++) {               /* @0x5267a */
            const unsigned char *u;
            int d;

            u = table2[i];                              /* ldm r6! @0x52634 */
            if (!u)
                break;
            if ((signed char)u[0x96] == 4)
                continue;                               /* beq 0x52670 */
            d = combat_within_range(x, y, rd_s16(u, 0x92),
                                    rd_s16(u, 0x94) - 0x14);
            if (d <= 0x270)                             /* adcs @0x52666-e */
                hit = 1;
        }

        /* Objetivo fijo (+0x1c) o barrido de caja si no hay. */
        target = gren_unit(env,
                           *(const unsigned int *)(rec + 0x1c));
                                                        /* @0x52696 */
        if (!hit) {
            if (target) {
                if ((signed char)target[0x96] == 4) {
                    *(unsigned int *)(rec + 0x1c) = 0;  /* @0x526aa */
                } else if (combat_within_range(
                               x, y,
                               rd_s16(target, 0x92),
                               rd_s16(target, 0x94) - 0x14) <= 0x270) {
                    hit = 1;                            /* ble 0x526f8 */
                }
            } else if (combat_close_unit_between_point(
                           x, y, 0x26, 0x26,
                           rd_s16(rec, 0xa), rd_s16(rec, 0xc)) != 0) {
                hit = 1;                                /* @0x526f4-f8 */
            }
        }

        rec[1] = (unsigned char)(rec[1] + 1);           /* @0x526fa-702 */
        if ((signed char)rec[1] > 0x1e || hit) {        /* bgt/beq */
            int total;
            int ex = rd_s16(rec, 6);
            int ey = rd_s16(rec, 8);

            if (env->set_shake)
                env->set_shake(env->ud, 2, 4);          /* bl 0x48124 */
            if (env->tmp_x)
                *env->tmp_x = (short)ex;                /* @0x52728 */
            if (env->tmp_y)
                *env->tmp_y = (short)ey;                /* @0x52730 */
            total = env->effect_total_frame
                        ? env->effect_total_frame(env->ud, 0x18)
                        : 0;                            /* bl 0x66b58 */
            if (env->create_effect_object)
                env->create_effect_object(env->ud, ex, ey, 1, 0,
                                          0x18, total); /* bl 0x66c64 */
            if (env->hit_target_by_launcher)
                env->hit_target_by_launcher(env->ud, ex, ey, 0x1081,
                        (void *)gren_unit(env,
                                  *(const unsigned int *)(rec + 0x18)));
                                            /* bl 0x52560 @0x52754 */
            rec[0] = 0;                                 /* @0x5275c */
            if (env->launcher_bullet_count)
                *env->launcher_bullet_count = 1;        /* @0x52764 */
            continue;                                   /* b 0x527de */
        }

        /* Avance: velocidad * directionResult[dir*2 / dir*2+1]. */
        dir = (signed char)rec[3];
        *(unsigned short *)(rec + 6) = (unsigned short)(
            rd_u16(rec, 6) +
            (signed char)rec[4] * (int)env->directions[dir * 2]);
        *(unsigned short *)(rec + 8) = (unsigned short)(
            rd_u16(rec, 8) +
            (signed char)rec[5] * (int)env->directions[dir * 2 + 1]);
        rec[2] = (unsigned char)(rec[2] - 1);           /* @0x52796-9e */
        if ((signed char)rec[2] >= 0)
            continue;                                   /* bpl 0x527de */

        target = gren_unit(env,
                           *(const unsigned int *)(rec + 0x1c));
                                                        /* @0x527a8 */
        if (target) {
            dir = skill_get_target_direction(
                x + 0xf, y + 0xf,
                rd_s16(target, 0x92), rd_s16(target, 0x94));
        } else {
            dir = skill_get_target_direction(
                x + 0xf, y + 0xf,
                rd_s16(rec, 0xa), rd_s16(rec, 0xc));    /* fallback */
        }
        rec[3] = (unsigned char)dir;                    /* @0x527d2 */
        rec[2] = (unsigned char)(env->rand
                                     ? env->rand(2) + 1
                                     : 1);              /* bl 0x6baf4 */
    }
}

/* getCurrentWeaponType @0x5b338: estilo de ataque combinado de las dos
 * armas equipadas. Ver combat.h para la combinación exacta y las
 * erratas del contrato. */
int combat_get_current_weapon_type(const CombatWTypeEnv *env)
{
    int a1;
    int a2;
    int s1;
    int r4;

    if (!env->weapon_style || !env->equip || !env->item_data)
        return -1;     /* hooks sin cablear: desviación documentada */
    {
        int t1 = rd_s16(env->equip, 0x13e);

        a1 = (t1 >= 0) ? env->item_data[t1 * 9] : 0xff; /* @0x5b344-56 */
    }
    {
        int t2 = rd_s16(env->equip, 0x1a8);

        a2 = (t2 >= 0) ? env->item_data[t2 * 9] : 0xff; /* @0x5b358-6c */
    }
    s1 = env->weapon_style((signed char)a1);            /* bl 0x638c0 */
    if (s1 == -1) {                                     /* beq 0x5b3d0 */
        r4 = 0xff;
    } else {
        s1 = env->weapon_style((signed char)a1);        /* @0x5b384 */
        if (s1 == 2) {
            r4 = 2;                                     /* @0x5b38c */
        } else if (env->weapon_style((signed char)a2) == 3) {
            r4 = 0;                                     /* @0x5b398-424 */
        } else {
            s1 = env->weapon_style((signed char)a1);    /* @0x5b39e */
            if (s1 == 0 || s1 == 1) {
                r4 = s1;                                /* @0x5b3b0 */
                if (a2 != 0xff) {                       /* adds r7,#1 */
                    if (s1 == 1) {
                        r4 = 4;                         /* @0x5b3be-cc */
                    } else {
                        r4 = (env->weapon_style((signed char)a2)
                              == 1) ? 4 : 3;            /* @0x5b3c0-ca */
                    }
                }
            } else {
                r4 = 0xff;                              /* b 0x5b3d0 */
            }
        }
    }
    {
        int old = env->current ? (signed char)*env->current : -1;

        if ((signed char)r4 == old)
            return r4;                                  /* beq 0x5b436 */
        if (r4 == 0xff) {                               /* 0x5b3d0 */
            if (old >= 0 && env->free_attack)
                env->free_attack(env->ud,
                                 (signed char)env->hero_id[0] * 5 + old);
            return r4;                                  /* b 0x5b41e */
        }
        if (old >= 0 && env->free_attack)
            env->free_attack(env->ud,
                             (signed char)env->hero_id[0] * 5 + old);
        if (env->set_weapon_index)
            env->set_weapon_index(env->ud,
                                  (signed char)env->hero_id[0] * 5 + r4);
        if (env->load_attack)
            env->load_attack(env->ud);                  /* bl 0x66ebc */
    }
    return r4;
}

static const unsigned char UNIT_HALO_TABLE[0x16] = {
    0x00, 0x04, 0x02, 0x03, 0xff, 0x02, 0x00, 0x02, 0x00, 0x02,
    0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02, 0x00, 0x02,
    0x04, 0x00
};

void combat_draw_unit_halo(const CombatUnitDrawEnv *env,
                           const unsigned char *unit, int x, int y)
{
    unsigned int idx;
    int htype;
    int t;
    int alpha;

    if (!unit || !env->game_counter || !env->combat_imgs)
        return;                     /* neutro: slots sin cablear */
    idx = (rd_u16(unit, 2) - 0x53u) & 0xffffu;          /* @0x46ec2-ca */
    if (idx > 0x15)
        return;                                             /* bhi 0x46f2c */
    htype = (signed char)UNIT_HALO_TABLE[idx];              /* ldrsb @0x46ed2 */
    if (htype == -1)
        return;                                     /* adds #1; beq 0x46ed6 */
    t = ((int)(signed char)unit[0] + *env->game_counter) % 0x14;
                                                        /* blx 0x6ea94 */
    if (t <= 9)                                         /* bgt 0x46f02 */
        alpha = 0xa * t + 0x64;                         /* @0x46efa-fe */
    else
        alpha = 0x12c - 0xa * t;                        /* rsbs/muls @0x46f02 */
    if (env->set_alpha)
        env->set_alpha(env->ud, alpha);                 /* bl 0x69230 */
    if (env->draw_image_ex)
        env->draw_image_ex(env->ud, env->combat_imgs[htype + 6],
                           x, y, 4, 7, 1);              /* bl 0x69736 */
}

void combat_draw_alpha_unit(const CombatUnitDrawEnv *env, unsigned char *unit)
{
    int x;
    int y;

    if (!unit)
        return;
    unit[0xc9] = 3;                                     /* strb @0x5ca5c */
    *(int *)(unit + 0xcc) = 0x64;                       /* str @0x5ca64 */
    x = rd_s16(unit, 0x92) - (env->scroll_x ? *env->scroll_x : 0);
                                                        /* subs @0x5ca78 */
    y = rd_s16(unit, 0x94) - (env->scroll_y ? *env->scroll_y : 0);
                                                        /* subs @0x5ca84 */
    if (env->draw_unit)
        env->draw_unit(env->ud, unit, x, y, -1);        /* bl 0x5c83c */
    unit[0xc9] = 0;                                     /* strb @0x5ca90 */
}

void combat_create_skill_screen_effect(const CombatSkillFxEnv *env,
                                       const unsigned char *unit, int frame)
{
    int skill;
    int row;

    if (!env->fx_skill_tbl || !env->fx_start_tbl || !env->fx_color_set ||
        !env->fx_color_tbl || !env->fx_alpha_tbl || !env->fx_total_tbl)
        return;                     /* neutro: slots sin cablear */
    skill = rd_s32(unit, 4);                            /* ldr @0x56ae4 */
    for (row = 0; row < 3; row++) {
        int f;

        if ((int)(signed char)env->fx_skill_tbl[row] != skill)
            continue;                                   /* bne 0x56b34 */
        for (f = 0; f < 5; f++) {
            int sf = (int)(signed char)env->fx_start_tbl[row * 5 + f];
            int idx;
            int color;

            if (sf < 0)
                return;                                 /* bmi 0x56b3c */
            if (sf != frame)
                continue;                               /* @0x56afa */
            idx = row * 5 + f;                          /* @0x56b0e-12 */
            color = env->fx_color_set[(int)(signed char)
                                      env->fx_color_tbl[idx]];
                                            /* ldrsb @0x56b14 + ldr @0x56b18 */
            if (env->set_screen_effect)
                env->set_screen_effect(env->ud, 0, 0, color,
                                       env->fx_alpha_tbl[idx],
                                       (int)(signed char)
                                       env->fx_total_tbl[idx]);
                                            /* bl 0x67904 @0x56b2e */
            return;
        }
    }
}

void combat_create_skill_effect_env(const CombatSkillFxEnv *env,
                                unsigned char *unit, int frame)
{
    int skill;
    unsigned char cnt;
    const unsigned char *frow;
    int i;

    if (!env->frame_data || !env->frame_type_data || !env->moving_data ||
        !env->hit_data || !env->view_data)
        return;                     /* neutro: slots sin cablear */
    skill = rd_s32(unit, 4);                            /* ldr @0x56b64 */
    cnt = unit[0x30];                                   /* ldrb @0x56b76 */
    combat_create_skill_screen_effect(env, unit, frame); /* bl 0x56ad8 */
    if (skill == 3 || skill == 0x14)                    /* @0x56b80-88 */
        cnt = 0;
    frow = env->frame_data + skill * 0x28;              /* @0x56b90-9c */
    for (i = 0; i < 0x28; i++) {
        int f = (int)(signed char)frow[i];
        int type;
        int dur;
        int handle;

        if (f < 0)
            return;                                     /* bmi 0x56c76 -> return */
        if (f != frame)
            continue;                                   /* bne 0x56c66 */
        type = env->frame_type_data[skill * 0x28 + i];  /* ldrsh @0x56bbc */
        if ((int)(signed char)unit[0xd] > 0 &&          /* ldrsb @0x56bc0 */
            (!env->estate ||
             effectstate_skip_make_effect(env->estate, skill,
                                          type) != 0))
            continue;                                   /* bl 0x56a9c */
        if (type == 0x7b && (unit[0xc] & 1))            /* @0x56bd6-da */
            continue;
        if (type == 0x7c && !(unit[0xc] & 1))           /* @0x56bde-e8 */
            continue;
        if ((int)(signed char)env->moving_data[skill * 0x28 + i] <= 1) {
                                                        /* ldrsb @0x56bf4 */
            dur = env->hit_data[skill * 9] - f;         /* ldrsh @0x56c04 */
        } else {
            dur = env->effect_total_frame
                  ? env->effect_total_frame(env->ud, type)
                  : 0;                                  /* bl 0x66b58 */
        }
        handle = env->create_effect_object
            ? env->create_effect_object(env->ud,
                                        rd_s32(unit, 0x20),
                                        rd_s32(unit, 0x24),
                                        env->view_data[skill * 0x28 + i],
                                        (int)(signed char)unit[0xc],
                                        type, dur)
            : -1;                                       /* bl 0x66c64 */
        if (handle < 0)
            return;                                     /* blt 0x56c76 -> return */
        if (env->moving_data[skill * 0x28 + i] & 1)     /* @0x56c3a-42 */
            continue;
        *(int *)(unit + ((int)(signed char)cnt + 0xc) * 4 + 4) = handle;
                                                        /* @0x56c4a-50 */
        cnt = (cnt == 9) ? 0 : (unsigned char)(cnt + 1); /* @0x56c52-5c */
        unit[0x30] = cnt;                               /* strb @0x56c64 */
    }
}

