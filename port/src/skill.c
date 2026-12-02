/* skill.c — sistema de misiles (M2b unidad 3):
 *   searchMissileSlot @0x5b4d0, clearMissile @0x5b494,
 *   putMissile @0x5b4f8, getTargetDirection @0x70da2,
 *   updateMissile @0x63bb8.
 * Y el pool de objetos de skill (A3):
 *   initSkillObject @0x6b838, getSkillObject @0x6b88c,
 *   releaseAllSkillObjects @0x6b928, getCurrentSkillCount @0x6b974,
 *   getPstSkillObject @0x6b984, checkCanUseSkillMap @0x4f440.
 * Slots GOT (base 0x89eb4 salvo indicado): array de misiles 0x89a38,
 * pool de unidades 0x8935c, dir_tbl 0x89490, byte de pausa *(0x893a0),
 * map id 0x89324, map data 0x89508. Ghidra = ELF + 0x10000.
 */
#include <stddef.h>
#include <string.h>

#include "blade.h"
#include "combat.h"
#include "skill.h"

static short rd_s16(const unsigned char *p, int off)
{
    return (short)((unsigned short)p[off] | ((unsigned short)p[off + 1] << 8));
}

static unsigned short rd_u16(const unsigned char *p, int off)
{
    return (unsigned short)((unsigned short)p[off] |
                            ((unsigned short)p[off + 1] << 8));
}

static short abs_s(int v)
{
    return (short)((v < 0) ? -v : v);
}

static int rd_s32(const unsigned char *p, int off)
{
    return (int)((unsigned int)p[off] |
                 ((unsigned int)p[off + 1] << 8) |
                 ((unsigned int)p[off + 2] << 16) |
                 ((unsigned int)p[off + 3] << 24));
}

/* searchMissileSlot @0x5b4d0: primer slot con [0] == -100, 15 slots. */
int skill_search_missile_slot(const SkillEnv *env)
{
    int i;
    const short *m;

    if (!env->missiles)
        return -1;
    m = (const short *)env->missiles;
    for (i = 0; i < SKILL_MISSILE_SLOTS; i++) {
        if (m[i * SKILL_MISSILE_STRIDE] == -100)
            return i;
    }
    return -1;
}

/* clearMissile @0x5b494: libera los 15 slots (slot[0] = 0xff9c). */
void skill_clear_missile(const SkillEnv *env)
{
    int i;
    short *m;

    if (!env->missiles)
        return;
    m = (short *)env->missiles;
    for (i = 0; i < SKILL_MISSILE_SLOTS; i++)
        m[i * SKILL_MISSILE_STRIDE] = -100;
}

/* getTargetDirection @0x70da2 (4 args; el pdc de 6 era espurio). */
int skill_get_target_direction(int x1, int y1, int x2, int y2)
{
    int dy = y2 - y1;

    if (x2 == x1)
        return (dy >> 31) << 2;
    if (x2 - x1 < 1) {
        if (dy < 1)
            return 3 - (int)(dy == 0);
        return 1;
    }
    if (dy < 1)
        return 6 - (int)(dy != 0);
    return 7;
}

/* putMissile @0x5b4f8. Quirk del binario: el indice devuelto por
 * searchMissileSlot (@0x5b50c) se IGNORA y siempre se escribe el slot 0. */
void skill_put_missile(SkillEnv *env, int id, int p2,
                       const unsigned char *target,
                       const unsigned char *shooter, int p5)
{
    short *m;

    (void)skill_search_missile_slot(env);
    if (!env->missiles || !shooter)
        return;
    m = (short *)env->missiles;
    m[0] = (short)id;
    m[3] = (short)(p5 ? (int)((unsigned short)(p2 * 2)) :
                        (int)((unsigned short)p2));
    m[1] = (short)rd_u16(shooter, 0x92);
    m[2] = (short)rd_u16(shooter, 0x94);
    m[4] = target ? (short)(signed char)target[0] : -1;
    m[5] = (short)(signed char)shooter[0];
    if (id == -1)
        m[6] = p5 ? (short)0xb4 : rd_u16(shooter, 0x18);
    else
        m[6] = 1000;
    m[7] = 0xe;
    if (m[4] == -1) {
        m[8] = (short)(signed char)shooter[0x97];
    } else {
        m[8] = (short)skill_get_target_direction(
            rd_s16(shooter, 0x92), rd_s16(shooter, 0x94),
            rd_s16(target, 0x92), rd_s16(target, 0x94));
    }
    m[9] = 0;
}

/* Rama de impacto del misil con id == -1 (boss 0x112 en mapa tipo 6). */
static void missile_hit_boss(SkillEnv *env, unsigned char *shooter,
                             unsigned char *t)
{
    int hp;

    (void)shooter;
    if (t[0x96] != 4) {
        if (env->set_damage_print)
            env->set_damage_print(env->ud, 1, rd_s16(t, 0x92),
                                  rd_s16(t, 0x94), 1);
        hp = rd_s32(t, 0x1c);
        *(int *)(t + 0x1c) = hp - 1;
        if (hp - 1 < 1) {
            if (env->set_status)
                env->set_status(t, 4);
            if (env->delete_unit)
                env->delete_unit(2, (int)(signed char)t[0]);
            if (env->set_game_status_game_playing)
                env->set_game_status_game_playing(0x11);
            if (env->set_popup_info)
                env->set_popup_info(env->ud, 0, -1, 0x871c3, 0xfff9d7,
                                    -1, 1);
            if (env->play)
                env->play(env->ud, 0xc);
            if (env->check_defense_mode)
                env->check_defense_mode(env->ud);
        }
    }
    if (env->decide_run && env->decide_run(0x28) && env->create_particle)
        env->create_particle(rd_s16(t, 0x92), rd_s16(t, 0x94) - 0xf,
                             1, 7, 0);
}

static void missile_advance(SkillEnv *env, short *m, unsigned char *shooter,
                            unsigned char *t)
{
    int r;

    if (m[0] != -1) {
        if (env->normal_hit_unit)
            (void)env->normal_hit_unit(shooter, t);
        return;
    }
    if (env->map_data && env->cur_map_id &&
        rd_s16(env->map_data, (int)rd_s16(env->cur_map_id, 0) * 0x24) == 6 &&
        rd_s16(t, 2) == 0x112 && rd_s16(shooter, 0xa6) == 1) {
        missile_hit_boss(env, shooter, t);
        m[0] = -100;
        return;
    }
    if (!env->normal_hit_unit)
        return;
    r = env->normal_hit_unit(shooter, t);
    if (r == 0) {
        m[0] = -100;
        return;
    }
    if (rd_s16(shooter, 0xa6) == 0) {
        m[0] = -50;
        m[1] = rd_s16(t, 0x92);
        m[2] = rd_s16(t, 0x94);
        if (env->fly_to_the_moon)
            env->fly_to_the_moon(shooter, t, 0x12);
    } else {
        m[0] = -100;
    }
    m[9] = 0;
}

/* updateMissile @0x63bb8 (gate: **(0x893a0) == 0). */
void skill_update_missile(SkillEnv *env)
{
    short *ms;
    int i;

    if (!env->missiles || !env->units)
        return;
    if (env->pause_byte && *env->pause_byte)
        return;
    ms = (short *)env->missiles;
    for (i = 0; i < SKILL_MISSILE_SLOTS; i++) {
        short *m = ms + i * SKILL_MISSILE_STRIDE;

        if (m[0] == -50) {
            m[9] = (short)(m[9] + 1);
            if (m[9] > 2)
                m[0] = -100;
        } else if (m[0] != -100) {
            m[9] = (short)(m[9] + 1);
            if (m[4] == -1) {
                int speed = m[7];
                int ttl = m[6];
                int step = (speed <= ttl) ? speed : ttl - speed;
                int d;

                m[6] = (short)(ttl - speed);
                if ((short)(ttl - speed) < 1) {
                    m[0] = -100;
                    continue;
                }
                if (env->dir_tbl) {
                    d = m[8];
                    m[1] = (short)(m[1] +
                                   (int)(signed char)env->dir_tbl[d * 2] *
                                       step);
                    m[2] = (short)(m[2] +
                                   (int)(signed char)env->dir_tbl[d * 2 + 1] *
                                       step);
                }
            } else {
                unsigned char *t = env->units +
                    (size_t)(int)m[4] * 0x1e0;
                unsigned char *shooter = env->units +
                    (size_t)(int)m[5] * 0x1e0;
                int dx = (int)rd_s16(t, 0x92) - (int)m[1];
                int dy = (int)rd_s16(t, 0x94) - (int)m[2];
                int speed = m[7];
                int ady = abs_s(dy);

                if (speed < abs_s(dx)) {
                    m[1] = (short)(m[1] + ((dx < 1) ? -speed : speed));
                } else if (ady <= speed) {
                    missile_advance(env, m, shooter, t);
                    continue;
                }
                if (speed < ady)
                    m[2] = (short)(m[2] + ((dy < 1) ? -speed : speed));
                m[6] = (short)(m[6] - m[7]);
                if (m[6] < 1)
                    m[0] = -100;
            }
        }
    }
}

/* --- objetos de skill: pool de instancias en .bss (A3) ---
 * Globals (slots GOT -> .bss): pool *(0x89e38) -> 0x1e8b04
 * (50 records de 0x5c = 0x11f8 B; dword 0 del record = idx o -1),
 * counts *(0x89e3c) -> 0x1e8a3c (u32 por record, 200 B justo antes),
 * contador activo *(0x89e40) -> 0x1e8a38 (int), byte *(0x89e44) ->
 * 0x1e8a37. checkCanUseSkillMap lee *(0x89afc) -> 0x11018c (u8).
 */

/* initSkillObject @0x6b838: memset(pool, 0, 0x11f8); por record
 * dword0 = -1 y counts[i] = 0; active = 0; flag = 0. */
void skill_init_objects(const SkillObjEnv *env)
{
    if (!env->pool)
        return;
    memset(env->pool, 0, SKILL_OBJECT_POOL_BYTES);
    for (int i = 0; i < SKILL_OBJECT_SLOTS; i++) {
        *(int *)(env->pool + (size_t)i * SKILL_OBJECT_STRIDE) = -1;
        if (env->counts)
            env->counts[i] = 0;
    }
    if (env->active_count)
        *env->active_count = 0;
    if (env->flag_byte)
        *env->flag_byte = 0;
}

/* getSkillObject @0x6b88c: primer record con dword0 < 0; lo marca
 * con su indice y devuelve el record; NULL si los 50 estan ocupados. */
unsigned char *skill_get_object(const SkillObjEnv *env)
{
    if (!env->pool)
        return NULL;
    for (int i = 0; i < SKILL_OBJECT_SLOTS; i++) {
        unsigned char *rec =
            env->pool + (size_t)i * SKILL_OBJECT_STRIDE;
        if (*(int *)rec < 0) {
            *(int *)rec = i;
            return rec;
        }
    }
    return NULL;
}

/* releaseAllSkillObjects @0x6b928: como init pero SIN memset
 * (solo dword0 = -1, counts = 0, active = 0, flag = 0). */
void skill_release_all_objects(const SkillObjEnv *env)
{
    if (!env->pool)
        return;
    for (int i = 0; i < SKILL_OBJECT_SLOTS; i++) {
        *(int *)(env->pool + (size_t)i * SKILL_OBJECT_STRIDE) = -1;
        if (env->counts)
            env->counts[i] = 0;
    }
    if (env->active_count)
        *env->active_count = 0;
    if (env->flag_byte)
        *env->flag_byte = 0;
}

/* getCurrentSkillCount @0x6b974: devuelve el int activo. */
int skill_current_count(const SkillObjEnv *env)
{
    return env->active_count ? *env->active_count : 0;
}

/* getPstSkillObject @0x6b984: devuelve el puntero a counts. */
unsigned int *skill_pst_objects(const SkillObjEnv *env)
{
    return env->counts;
}

/* checkCanUseSkillMap @0x4f440: devuelve el byte *(0x11018c). */
int skill_check_can_use_map(const SkillObjEnv *env)
{
    return env->can_use_map_byte ? env->can_use_map_byte[0] : 0;
}

/* hitTargetByLauncher @0x62560 (ELF 0x52560): recorre la lista de
 * enemigos (unitIndex + 0xa0, count = (s8)unitIndexCount[1]) y a cada
 * vivo ((s8)u[0] != -1, u[0x96] != 4) con withinRange(px,py,u) <=
 * range2 le aplica normalHitUnit(lider, u) + flyMeToTheMoon(lider, u,
 * fly). El atacante es list[0] (ldr r6,[r4] @0x52576-7e, nuestro
 * lider). */
void skill_hit_target_by_launcher(const SkillEnv *env, int px, int py,
                                  int range2, int fly)
{
    if (!env->unit_counts || !env->unit_index || !env->units)
        return;
    int n = (signed char)env->unit_counts[1];
    unsigned char *att = env->units +
        (size_t)*(const unsigned int *)env->unit_index * 0x1e0;
    const unsigned int *elist =
        (const unsigned int *)(env->unit_index + 0xa0);
    for (int i = 0; i < n; i++) {
        unsigned char *u = env->units + (size_t)elist[i] * 0x1e0;
        if ((signed char)u[0] == -1 || u[0x96] == 4)
            continue;
        if (combat_within_range(px, py, rd_s16(u, 0x92),
                                rd_s16(u, 0x94)) > range2)
            continue;
        if (env->normal_hit_unit)
            env->normal_hit_unit(att, u);
        if (env->fly_to_the_moon)
            env->fly_to_the_moon(att, u, fly);
    }
}

/* initBuffStruct @0x7ba6c (ELF 0x6ba6c): record de buff 0xc:
 * [0] = activo, [4] = contador (i32), [8] = max (i32). */
void skill_init_buff(unsigned char *b)
{
    if (!b)
        return;
    b[0] = 0;
    *(int *)(b + 4) = -1;
    *(int *)(b + 8) = 0;
}

/* updateBuffStruct @0x7ba7a (ELF 0x6ba7a): si activo, cnt++; si cnt
 * >= max -> initBuffStruct. */
void skill_update_buff(unsigned char *b)
{
    if (!b || b[0] == 0)
        return;
    int cnt = *(int *)(b + 4) + 1;
    *(int *)(b + 4) = cnt;
    if (cnt >= *(int *)(b + 8))
        skill_init_buff(b);
}

/* updateSkillBuff @0x67dd8 (ELF 0x57dd8): barrido de buffs de la
 * unidad: 11 records @+0xdc, 6 @+0x160 (deletePet(i) si
 * [0x164+i] == [0x168+i] - 1, ANTES del update) y 4 @+0x1a8,
 * stride 0xc. delete_pet = hook deletePet @0x6bd10 (fuera del
 * modulo). */
void skill_update_buffs(unsigned char *u, void (*delete_pet)(int))
{
    if (!u)
        return;
    for (int i = 0; i < 11; i++)
        skill_update_buff(u + 0xdc + (size_t)i * 0xc);
    for (int i = 0; i < 6; i++) {
        unsigned char *b = u + 0x160 + (size_t)i * 0xc;
        if (b[0] != 0) {
            if (*(int *)(b + 4) == *(int *)(b + 8) - 1 && delete_pet)
                delete_pet(i);
            skill_update_buff(b);
        }
    }
    for (int i = 0; i < 4; i++)
        skill_update_buff(u + 0x1a8 + (size_t)i * 0xc);
}

/* useSkill @0x67674 (ELF 0x57674, u45): cast de skill activa.
 * Gates (0x57686..0x5769e): (s8)u[0x96] == 0xb (ya casteando) o
 * (s16)SKILL_DATA[skill*0x1a+4] == 1 (kind 1, via *(GOT 0x795cc))
 * -> return 0. El heroe (u[0] == leader, isHeroUnit @0x68d48) paga
 * MP: lvl = (s8)my[skill] + (s8)add[skill] (*(GOT 0x795ec/0x797ec) ->
 * 0x11c37f/0x11c31d); mp = getActiveSkillRequireMp(skill, lvl)
 * (bl 0x575f0); si *(int*)(u+0x24) < mp -> 0; resto = total - mp,
 * clamp a 0 (0x576bc..ca). Luego u[0x98] = (u8)skill (0x576cc-d0) y
 * byte 0x110a0c = u[0] (strb @0x576da via *(GOT 0x79a78)). Camino del
 * heroe (0x576dc..0x57708): si (s8)*0x110f05 != 8 -> *0x110f05 = 8 y
 * *0x110f04 = 8 (strb @0x576f2/0x576f8 via *(GOT 0x79368/0x7936c));
 * setUnitStatus(u, 0xb) (bl 0x58df0); makeSkillEffect(u) (bl
 * 0x56cd0); return 1. Return 0 en los demas caminos. */
int skill_use(const SkillUseEnv *env, const struct BladeEnv *benv,
              unsigned char *u, int skill)
{
    int hero, lvl, mp, rest;

    if ((signed char)u[0x96] == 0xb)
        return 0;
    if (env->skill_use_tbl &&
        rd_s16(env->skill_use_tbl, skill * 0x1a + 4) == 1)
        return 0;
    hero = (u[0] == env->leader_idx);
    if (hero) {
        lvl = (benv->my_skill_lvl_tbl
                   ? (int)(signed char)benv->my_skill_lvl_tbl[skill]
                   : 0) +
              (benv->add_skill_lvl_tbl
                   ? (int)(signed char)benv->add_skill_lvl_tbl[skill]
                   : 0);
        mp = blade_get_active_skill_require_mp(benv, skill, lvl);
        if (mp > *(int *)(u + 0x24))
            return 0;
        rest = *(int *)(u + 0x24) - mp;
        if (rest < 0)
            rest = 0;
        *(int *)(u + 0x24) = rest;
    }
    u[0x98] = (unsigned char)skill;
    if (env->pick_byte)
        *env->pick_byte = u[0];
    if (!hero)
        return 0;
    if (env->gate_byte_a && (signed char)*env->gate_byte_a != 8) {
        *env->gate_byte_a = 8;
        if (env->gate_byte_b)
            *env->gate_byte_b = 8;
    }
    if (env->set_status)
        env->set_status(env->ud, u, 0xb);
    if (env->make_skill_effect)
        env->make_skill_effect(env->ud, u);
    return 1;
}
