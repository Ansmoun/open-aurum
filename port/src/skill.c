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
#include "move.h"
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
        return (dy < 0) ? 4 : 0;    /* lsrs #31 + lsls #2 @0x60daa-c */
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

/* updateAllSkillObject @0x6b990: Slots GOT (base 0x79eb4): contador
 * *(0x79e40) -> 0x1e8a38 (SkillObjEnv.active_count), m_pstSkill
 * *(0x79e3c) -> 0x1e8a3c (counts, array de PUNTEROS a records),
 * flag *(0x79e44) -> 0x1e8a37 (flag_byte). En el host de 64 bits los
 * slots se acceden via SkillObjEnv.pst (vista puntero de m_pstSkill;
 * counts u32 mantiene el ABI de los drivers). Fases:
 * 1) tick: i con bound = contador VIVO re-leido en cada chequeo
 *    (@0x6b9d4-6 a [sp]); rec == NULL -> sale de la funcion entera;
 *    rec[0x28]++, updateSkill(rec) (bl 0x57bc4) y si rec[0x28] >=
 *    rec[0x2c] -> rec[0] = -1 (rsbs @0x6b9c8) y flag = 1.
 * 2) flag == 0 -> return; si no flag = 0 (strb @0x6b9e8).
 * 3) sort: burbujeo estable ascendente por rec[0] con bound = el
 *    ultimo contador vivo del bucle 1 ([sp], NO el snapshot): para
 *    cada i con rec_i[0] < 0, j de i+1 a bound-1 con swap si
 *    rec_i[0] < rec_j[0] (re-leyendo el slot i en cada paso,
 *    @0x6ba12-20).
 * 4) compact con bound = SNAPSHOT del contador al inicio ([sp+4],
 *    @0x6ba52): slot con rec[0] < 0 -> m_pstSkill[i] = i (el INDICE,
 *    errata del contrato que decia NULL) y contador-- (@0x6ba46-4c). */
void skill_update_all_objects(const SkillObjEnv *env,
                              const SkillFxEnv *fx)
{
    unsigned char **base;
    int snapshot, live, i;

    if (!env || !env->pst || !env->active_count)
        return;
    base = env->pst;
    snapshot = *env->active_count;
    for (i = 0;; i++) {
        unsigned char *rec;

        live = *env->active_count;
        if (i >= live)
            break;
        rec = base[i];
        if (!rec)
            return;
        (*(int *)(rec + 0x28))++;
        skill_update_skill(fx, rec);
        if (*(int *)(rec + 0x28) >= *(int *)(rec + 0x2c)) {
            *(int *)rec = -1;
            if (env->flag_byte)
                *env->flag_byte = 1;
        }
    }
    if (env->flag_byte) {
        if (!*env->flag_byte)
            return;
        *env->flag_byte = 0;
    } else {
        return;
    }
    for (i = 0; i < live; i++) {
        unsigned char *pi = base[i];
        int j;

        if (*(int *)pi >= 0)
            continue;
        for (j = i + 1; j < live; j++) {
            unsigned char *pj = base[j];

            if (*(int *)pi < *(int *)pj) {
                base[j] = pi;
                base[i] = pj;
                pi = pj;
            }
        }
    }
    for (i = 0; i < snapshot; i++) {
        unsigned char *pi = base[i];

        if (*(int *)pi < 0) {
            base[i] = (unsigned char *)(size_t)i;
            (*env->active_count)--;
        }
    }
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

/* ---- makeSkillEffect @0x66cd0 (u46) + helpers ---- */

/* getMultiObjectCount @0x66a28: tabla 4 x {s16 skill, s16 count}
 * (stride 8, *(GOT 0x79bd0) -> 0xd91a8); devuelve el count de la
 * primera fila cuyo skill (s16, ldrsh @0x56a38) coincide con el
 * parametro, o 1 si ninguna (movs r0,#1 @0x56a4a). */
int skill_multi_object_count(const SkillFxEnv *env, int skill)
{
    if (!env || !env->multiobj_tbl)
        return 1;
    for (int i = 0; i < 4; i++) {
        if (rd_s16(env->multiobj_tbl, i * 8) == skill)
            return rd_s16(env->multiobj_tbl, i * 8 + 2);
    }
    return 1;
}

/* getMovingSkillIndex @0x66a04: tabla 26 filas de 5 B (*(GOT
 * 0x79bcc) -> 0xdd00c); devuelve el indice de la fila cuyo byte 0
 * (ldrsb, s8 @0x56a10) coincide con el skill, o -1 (rsbs @0x56a1e).
 * Port unico: blade_get_moving_skill_index delega aqui. */
int skill_moving_index(const unsigned char *tbl, int skill)
{
    if (!tbl)
        return -1;
    for (int i = 0; i < 0x1a; i++) {
        if ((int)(signed char)tbl[i * 5] == skill)
            return i;
    }
    return -1;
}

/* getDivideDirection @0x70e16: si count == 3, dir = (dir+1)&0xff
 * (@0x60e20..24) y paso 3 (r0 = r1 @0x60e26); si no, paso =
 * 8/count (__divsi3(8, count) @0x60e4e, division trunc). Suma
 * (idx >= 0 ? idx : 0) * paso (mvns/asrs #31/ands @0x60e28..2e) y
 * envuelve a 0..7 con aritmetica de char (loop @0x60e32..48:
 * (s8)dir > 7 -> -8; (s8)dir < 0 -> +8, con &0xff en cada vuelta). */
int skill_divide_direction(int dir, int count, int idx)
{
    int step;

    if (count == 3) {
        dir = (dir + 1) & 0xff;
        step = 3;
    } else {
        step = 8 / count;
    }
    dir += (idx >= 0 ? idx : 0) * step;
    for (;;) {
        dir &= 0xff;
        if ((signed char)dir > 7) {
            dir -= 8;
            continue;
        }
        if ((signed char)dir >= 0)
            break;
        dir += 8;
    }
    return dir;
}

/* createSkillObject @0x7b8b8: toma record via getSkillObject (bl
 * 0x6b88c), lo anade al array de activos (*(GOT 0x79e3c) ->
 * 0x1e8a3c) con el contador (*(GOT 0x79e40) -> 0x1e8a38; gate < 0
 * @0x6b8d2 y nuevo valor > 0x32 @0x6b8e4 -> NULL) e inicializa:
 * +4 skill, +8 caster, +0xc dir, +0xd 0, +0x10/0x14 y +0x20/0x24
 * x/y, +0x28 -1, +0x2c p6, +0x30 0 (byte), +0x34..+0x58 -1 (10
 * words, loop @0x6b90e..16). */
unsigned char *skill_create_object(const SkillFxEnv *env, int x, int y,
                                   int dir, int skill, int caster,
                                   int p6)
{
    const SkillObjEnv *so;
    unsigned char *rec;
    int cnt;

    if (!env || !env->sobj)
        return NULL;
    so = env->sobj;
    rec = skill_get_object(so);
    if (!rec || !so->active_count || !so->counts)
        return NULL;
    cnt = *so->active_count;
    if (cnt < 0)
        return NULL;
    so->counts[cnt] = (unsigned int)(size_t)rec;
    if (so->pst)
        so->pst[cnt] = rec;
    cnt++;
    *so->active_count = cnt;
    if (cnt > 0x32)
        return NULL;
    *(int *)(rec + 0x8) = caster;
    rec[0x30] = 0;
    *(int *)(rec + 0x4) = skill;
    *(int *)(rec + 0x10) = x;
    *(int *)(rec + 0x14) = y;
    *(int *)(rec + 0x20) = x;
    *(int *)(rec + 0x24) = y;
    rec[0xc] = (unsigned char)dir;
    rec[0xd] = 0;
    *(int *)(rec + 0x28) = -1;
    *(int *)(rec + 0x2c) = p6;
    for (int j = 0; j != 0x28; j += 4)
        *(int *)(rec + 0x34 + j) = -1;
    return rec;
}

/* setBoomerangInitPos @0x66c94: dir+1 via getRotateDirection (bl
 * 0x60dfe con r1 = 1) y offsets de la tabla de pares s8 (*(GOT
 * 0x79490) -> 0x7d8c0): paso 0x96, o 0x69 si el dir rotado es
 * negativo (lsls r0,#31 / bpl @0x56ca2..a6); +0x18 = +0x10 +
 * paso*(s8)tbl[d*2], +0x1c = +0x14 + paso*(s8)tbl[d*2+1]
 * (@0x56cb2..c8). */
void skill_boomerang_init_pos(const SkillFxEnv *env, unsigned char *obj,
                              int dir)
{
    int d, step;

    if (!env || !env->boom_dir_tbl || !obj)
        return;
    d = move_rotate_direction(dir, 1);
    step = d < 0 ? 0x69 : 0x96;
    *(int *)(obj + 0x18) = *(int *)(obj + 0x10) +
        step * (int)(signed char)env->boom_dir_tbl[d * 2];
    *(int *)(obj + 0x1c) = *(int *)(obj + 0x14) +
        step * (int)(signed char)env->boom_dir_tbl[d * 2 + 1];
}

/* makeSkillEffect @0x66cd0: skill = (s8)u[0x98] (ldrsb @0x56cd4);
 * sfx = (s16)SKILL_DATA[skill*0x1a+8] (ldrsh @0x56cf8 via *(GOT
 * 0x795cc); NOTA +8, no +0xa como el sfx de skillHitUnit) >= 0 ->
 * play(sfx, 0) (bl 0x58a20); para i en 0..count-1 con count =
 * getMultiObjectCount(skill): dir = getDivideDirection((s8)u[0x97],
 * count, i) (bl 0x60e16) y objeto = createSkillObject(x, y, dir,
 * skill, caster, p6) con x/y = (s16)u[0x92]/u[0x94] (ldrsh
 * @0x56d24/8), caster = (s8)u[0] (ldrsb @0x56d2c) y p6 =
 * (s16)tbl0x12[skill*0x12] (ldrsh @0x56d38 via *(GOT 0x79bf8));
 * objeto NULL -> corte (beq 0x56d6e); obj[0xd] = (u8)i (strb
 * @0x56d48) y si midx >= 0 y moving_tbl[midx*5+3] == 2 (ldrb @0x56d5a)
 * -> setBoomerangInitPos(obj, dir) (bl 0x56c94). */
void skill_make_effect(const SkillFxEnv *env, unsigned char *u)
{
    int skill, count, midx, sfx;

    if (!env || !u)
        return;
    skill = (signed char)u[0x98];
    count = skill_multi_object_count(env, skill);
    midx = skill_moving_index(env->moving_tbl, skill);
    if (env->skill_data) {
        sfx = rd_s16(env->skill_data, skill * 0x1a + 8);
        if (sfx >= 0 && env->play)
            env->play(env->ud, sfx, 0);
    }
    for (int i = 0; i < count; i++) {
        int dir = skill_divide_direction((signed char)u[0x97], count, i);
        int p6 = env->tbl0x12 ? rd_s16(env->tbl0x12, skill * 0x12) : 0;
        unsigned char *obj = skill_create_object(env, rd_s16(u, 0x92),
                                                 rd_s16(u, 0x94), dir,
                                                 skill,
                                                 (signed char)u[0], p6);
        if (!obj)
            break;
        obj[0xd] = (unsigned char)i;
        if (midx >= 0 && env->moving_tbl &&
            env->moving_tbl[midx * 5 + 3] == 2)
            skill_boomerang_init_pos(env, obj, dir);
    }
}

/* ---- Movers de objetos de skill (u47) ---- */

/* mathCos @0x6bc40 / mathSin @0x6bc68: wrap de una vuelta (a < 0 ->
 * a += 359 @0x6bc44..6; si no, a > 359 -> a -= 360, subs #0x69 y
 * #0xff @0x6bc50..2) y return (s16)tbl[a] (ldrsh @0x6bc5c con offset
 * a*2; cos via *(GOT 0x79e48) -> 0xb7a8c, sin via *(GOT 0x79e4c) ->
 * 0xb77bc). Tabla NULL -> 0 (neutro). */
int skill_math_cos(const SkillFxEnv *env, int a)
{
    if (!env || !env->cos_tbl)
        return 0;
    if (a < 0)
        a += 359;
    else if (a > 359)
        a -= 360;
    return rd_s16(env->cos_tbl, a * 2);
}

int skill_math_sin(const SkillFxEnv *env, int a)
{
    if (!env || !env->sin_tbl)
        return 0;
    if (a < 0)
        a += 359;
    else if (a > 359)
        a -= 360;
    return rd_s16(env->sin_tbl, a * 2);
}

/* getEffectObjectUsingIndex @0x66bcc: devuelve base + idx*0x2c
 * (muls r0,#0x2c @0x66bce; base = *(GOT 0x79d8c) -> 0x130a84). */
const unsigned char *skill_get_effect_object(const SkillFxEnv *env,
                                             int idx)
{
    if (!env || !env->effect_objs)
        return NULL;
    return env->effect_objs + idx * 0x2c;
}

/* freeEffectObjectUsingIndex @0x66b68: en el record 0x2c escribe
 * [0x24] = [0x28] - 1 (@0x66b74..8). No toca el indice en ningun
 * record (leak 1:1, el caller decide). */
void skill_free_effect_object(const SkillFxEnv *env, int idx)
{
    unsigned char *eo;

    if (!env || !env->effect_objs)
        return;
    eo = (unsigned char *)env->effect_objs + idx * 0x2c;
    *(int *)(eo + 0x24) = *(int *)(eo + 0x28) - 1;
}

/* deleteMovingEffectObject @0x67074: gates (unsigned)(skill -
 * 0x15) > 0x14 (@0x5707c), d = (s8)del_delay_tbl[skill - 0x15]
 * (*(GOT 0x79xxx lit 0x570ac + 0x57086 + 0x1e) -> 0x778d2, 21 s8;
 * d == 0 out @0x57088), rec[0x28] != d out, rec[0x34] < 0 out,
 * effect object con dword 8 >= 0 -> freeEffectObject(rec[0x34])
 * (@0x57098..a4). */
void skill_delete_moving_effect_object(const SkillFxEnv *env,
                                       unsigned char *rec)
{
    int skill, d, idx;
    const unsigned char *eo;

    if (!env || !rec || !env->del_delay_tbl)
        return;
    skill = *(int *)(rec + 4);
    if ((unsigned int)(skill - 0x15) > 0x14)
        return;
    d = (signed char)env->del_delay_tbl[skill - 0x15];
    if (d == 0 || *(int *)(rec + 0x28) != d)
        return;
    idx = *(int *)(rec + 0x34);
    if (idx < 0)
        return;
    eo = skill_get_effect_object(env, idx);
    if (!eo)
        return;
    if (*(const int *)(eo + 8) >= 0)
        skill_free_effect_object(env, idx);
}

/* Escala de velocidad comun de los movers: bit 0 del dir (diagonal)
 * -> speed = speed*0x46/100 (lsls #0x1f/bpl + idiv @0x56da6..ac).
 * Desplazamiento: idx = (s8)dir*2 y rec[0x20] += speed*(s8)
 * tbl[idx], rec[0x24] += speed*(s8)tbl[idx+1] con la tabla de pares
 * *(GOT 0x79490) -> 0x7d8c0. */

/* updateBaseMovingPos @0x66d80: si skill (dword 4) == 0x1b y
 * rec[0x2c] - 4 <= rec[0x28] (bgt @0x56d94) y rec[0x34] >= 0 ->
 * freeEffectObject(rec[0x34]) y RETURN sin mover (@0x56d9c..a0,
 * b directo al pop). Si no, desplazamiento comun. */
void skill_update_base_moving_pos(const SkillFxEnv *env,
                                  unsigned char *rec, int speed)
{
    int dir, idx;

    if (!env || !rec)
        return;
    if (*(int *)(rec + 4) == 0x1b &&
        *(int *)(rec + 0x2c) - 4 <= *(int *)(rec + 0x28) &&
        *(int *)(rec + 0x34) >= 0) {
        skill_free_effect_object(env, *(int *)(rec + 0x34));
        return;
    }
    if (!env->boom_dir_tbl)
        return;
    dir = rec[0xc];
    if (dir & 1)
        speed = speed * 0x46 / 100;
    idx = (signed char)dir * 2;
    *(int *)(rec + 0x20) += speed * (int)(signed char)env->boom_dir_tbl[idx];
    *(int *)(rec + 0x24) +=
        speed * (int)(signed char)env->boom_dir_tbl[idx + 1];
}

/* updateStraightPauseMovingPos @0x66ddc: r = (rec[0x28] - delay) % 3
 * (idivmod @0x56dea) -> r > 0 out; rec[0x28] >= rec[0x2c] - 3 out
 * (@0x56df6); desplazamiento comun. */
void skill_update_straight_pause_moving_pos(const SkillFxEnv *env,
                                            unsigned char *rec, int delay,
                                            int speed)
{
    int r, dir, idx;

    if (!env || !rec)
        return;
    r = (*(int *)(rec + 0x28) - delay) % 3;
    if (r > 0)
        return;
    if (*(int *)(rec + 0x28) >= *(int *)(rec + 0x2c) - 3)
        return;
    if (!env->boom_dir_tbl)
        return;
    dir = rec[0xc];
    if (dir & 1)
        speed = speed * 0x46 / 100;
    idx = (signed char)dir * 2;
    *(int *)(rec + 0x20) += speed * (int)(signed char)env->boom_dir_tbl[idx];
    *(int *)(rec + 0x24) +=
        speed * (int)(signed char)env->boom_dir_tbl[idx + 1];
}

/* updateRighthandRotationMovingPos @0x66e34: d = 0; si (unsigned)
 * (skill - 0x14) <= 0x16 (@0x56e46) -> d = (s8)rh_delay_tbl[skill -
 * 0x14] (lit 0x56eb0 + 0x56e50 + 7 -> 0x778bb, 23 s8); r =
 * (rec[0x28] - delay) % d (idivmod con DIVISOR d @0x56e56, no % 3)
 * -> r > 0 out; rec[0x28] >= rec[0x2c] - d out; desplazamiento
 * ABSOLUTO (rec[0x20] = rec[0x10] + speed*dx, @0x56e90) y giro
 * rec[0xc] = getRotateDirection((s8)dir, 1) (bl 0x60dfe con r1 = 1
 * @0x56ea2, envuelve a 0..7). Tabla NULL -> sin tabla no hay
 * desplazamiento ni giro (neutro). d == 0 (skills fuera de la
 * tabla) no ocurre en el juego; el port evita la division. */
void skill_update_righthand_rotation_moving_pos(const SkillFxEnv *env,
                                                unsigned char *rec,
                                                int delay, int speed)
{
    int skill, d = 0, dir, idx;

    if (!env || !rec)
        return;
    skill = *(int *)(rec + 4);
    if ((unsigned int)(skill - 0x14) <= 0x16 && env->rh_delay_tbl)
        d = (signed char)env->rh_delay_tbl[skill - 0x14];
    if (d != 0 && (*(int *)(rec + 0x28) - delay) % d > 0)
        return;
    if (*(int *)(rec + 0x28) >= *(int *)(rec + 0x2c) - d)
        return;
    if (!env->boom_dir_tbl)
        return;
    dir = rec[0xc];
    if (dir & 1)
        speed = speed * 0x46 / 100;
    idx = (signed char)dir * 2;
    *(int *)(rec + 0x20) = *(int *)(rec + 0x10) +
        speed * (int)(signed char)env->boom_dir_tbl[idx];
    *(int *)(rec + 0x24) = *(int *)(rec + 0x14) +
        speed * (int)(signed char)env->boom_dir_tbl[idx + 1];
    rec[0xc] = (unsigned char)move_rotate_direction((signed char)dir, 1);
}

/* updateBoomerangPos @0x66eb4: dy = rec[0x1c] - rec[0x14] y dx =
 * rec[0x18] - rec[0x10]; c = mathCos(-10) y s = mathSin(-10)
 * (indices 349 de las tablas); rec[0x18] = rec[0x10] +
 * ((dx*c - dy*s) >> 10) (@0x56ee6..ec) y rec[0x1c] = rec[0x14] +
 * ((s*dx + c*dy) >> 10) (@0x56f04..c, reevaluando cos/sin como el
 * asm); luego rec[0x20] += (nuevo rec[0x18] - viejo rec[0x20]) / 10
 * y rec[0x24] += (nuevo rec[0x1c] - viejo rec[0x24]) / 10 (idiv
 * trunc @0x56f10/1e, leidos ANTES de cada store). */
void skill_update_boomerang_pos(const SkillFxEnv *env, unsigned char *rec)
{
    int dx, dy, c, s, nx, ny, p20, p24;

    if (!env || !rec || !env->cos_tbl || !env->sin_tbl)
        return;
    dy = *(int *)(rec + 0x1c) - *(int *)(rec + 0x14);
    dx = *(int *)(rec + 0x18) - *(int *)(rec + 0x10);
    c = skill_math_cos(env, -10);
    s = skill_math_sin(env, -10);
    nx = *(int *)(rec + 0x10) + ((dx * c - dy * s) >> 10);
    *(int *)(rec + 0x18) = nx;
    ny = *(int *)(rec + 0x14) + ((s * dx + c * dy) >> 10);
    *(int *)(rec + 0x1c) = ny;
    p20 = *(int *)(rec + 0x20);
    *(int *)(rec + 0x20) = p20 + (nx - p20) / 10;
    p24 = *(int *)(rec + 0x24);
    *(int *)(rec + 0x24) = p24 + (ny - p24) / 10;
}

/* updateMeteorPos @0x67170: d = rec[0x28] - delay; d > 4 out
 * (@0x5717a). d == 0: idx = (s8)rec[0xc]*2, rec[0x18] = rec[0x10] +
 * speed*tbl[idx], rec[0x20] = rec[0x18] + 0xaa, rec[0x1c] =
 * rec[0x14] + speed*tbl[idx+1], rec[0x24] = rec[0x1c] - 0x8c
 * (@0x5718c..aa). Resto (d != 0, incluido negativo): rec[0x20] +=
 * -(d*16) - d (= -17d, @0x571ae..b6), rec[0x24] += d*0xe y
 * deleteMovingEffectObject(rec) (@0x571c4). */
void skill_update_meteor_pos(const SkillFxEnv *env, unsigned char *rec,
                             int delay, int speed)
{
    int d, dir, idx;

    if (!env || !rec || !env->boom_dir_tbl)
        return;
    d = *(int *)(rec + 0x28) - delay;
    if (d > 4)
        return;
    if (d == 0) {
        dir = rec[0xc];
        idx = (signed char)dir * 2;
        *(int *)(rec + 0x18) = *(int *)(rec + 0x10) +
            speed * (int)(signed char)env->boom_dir_tbl[idx];
        *(int *)(rec + 0x20) = *(int *)(rec + 0x18) + 0xaa;
        *(int *)(rec + 0x1c) = *(int *)(rec + 0x14) +
            speed * (int)(signed char)env->boom_dir_tbl[idx + 1];
        *(int *)(rec + 0x24) = *(int *)(rec + 0x1c) - 0x8c;
    } else {
        *(int *)(rec + 0x20) += -(d * 16) - d;
        *(int *)(rec + 0x24) += d * 14;
        skill_delete_moving_effect_object(env, rec);
    }
}

/* ---- Movers con pool (u48) ---- */

/* searchCloseTargetInsideRange @0x5bbe8: el asm pasa (unidad, px, py,
 * r3 = R, [sp] = R, [sp+4] = 1) -> w = h = R, mode 1 (mas cercano con
 * d <= R*R). R = 100 si la unidad es heroe (isHeroUnit @0x68d48) o
 * *(GOT 0x791f8) si no (doble deref del slot). range_ptr NULL ->
 * sin busqueda (neutro). El env de combate se reduce al pool (la
 * funcion solo lee pool->units/unit_index/unit_counts). */
static unsigned char *skill_pool_search_target(const SkillFxEnv *env,
                                               const unsigned char *attacker,
                                               int px, int py, int range)
{
    CombatEnv ce;

    if (!env || !env->pool || !env->pool->units || !env->range_ptr)
        return NULL;
    memset(&ce, 0, sizeof ce);
    ce.pool = env->pool;
    return combat_search_close_target_inside_range(&ce, attacker, px, py,
                                                   range, range, 1);
}

/* shuffle @0x6bd4a: Fisher-Yates sobre dwords: i = n-1..0 con
 * j = getRandom(i) (@0x6baf4, urand + |%|) y swap tbl[i] <-> tbl[j];
 * la tabla de randrot son 8 dwords @0x7d114 con contenido inicial
 * {0..7} (volcado del binario). get_random NULL -> no-op (neutro). */
void skill_shuffle(unsigned int *tbl, int n, int (*get_random)(int))
{
    if (!tbl || !get_random)
        return;
    for (int i = n - 1; i >= 0; i--) {
        int j = get_random(i);
        unsigned int tmp = tbl[i];
        tbl[i] = tbl[j];
        tbl[j] = tmp;
    }
}

/* Unidad del pool para los movers: pool->units + (u32)rec[8]*0x1e0
 * (ldr [r0,#8] + idx*15*32 @0x56f30..3e). pool NULL -> NULL. */
static unsigned char *skill_pool_unit(const SkillFxEnv *env,
                                      const unsigned char *rec)
{
    if (!env || !env->pool || !env->pool->units)
        return NULL;
    return env->pool->units +
        (size_t)(unsigned int)*(const int *)(rec + 8) * 0x1e0;
}

/* updateMovingToEnemyPos @0x66f28: unidad del pool; R = 100 si heroe
 * o *(GOT 0x791f8) (movs r3,#0x64 + isHeroUnit @0x56f42..52); cnt =
 * rec[0x28] - delay, cnt > 0 out (@0x56f54); objetivo =
 * searchCloseTargetInsideRange(unidad, rec[0x20], rec[0x24], R, R, 1)
 * (bl 0x4bbe8 @0x56f64); si hay objetivo, rec[0x20] = (s16)t[0x92] y
 * rec[0x24] = (s16)t[0x94] (ldrsh @0x56f6c..7c). */
void skill_update_moving_to_enemy_pos(const SkillFxEnv *env,
                                      unsigned char *rec, int delay)
{
    unsigned char *unit, *t;
    int range = 100, cnt;

    unit = skill_pool_unit(env, rec);
    if (!unit)
        return;
    if (unit[0] != env->leader_idx && env->range_ptr)
        range = *env->range_ptr;
    cnt = *(int *)(rec + 0x28) - delay;
    if (cnt > 0)
        return;
    t = skill_pool_search_target(env, unit, *(int *)(rec + 0x20),
                                 *(int *)(rec + 0x24), range);
    if (t) {
        *(int *)(rec + 0x20) = rd_s16(t, 0x92);
        *(int *)(rec + 0x24) = rd_s16(t, 0x94);
    }
}

/* updateUnitMovingForward @0x66f88: unidad del pool; dir = (s8)rec[0xc]
 * (ldrsb @0x56f98); dx/dy = pares s8 de la tabla *(GOT 0x79490);
 * nx = (s16)unidad[0x92] + speed*dx y ny = (s16)unidad[0x94] +
 * speed*dy (@0x56fb8..d4); normaliza con cPtO @0x60d10 y consulta
 * checkPositionMoveO(board, cPtO(nx), (s8)unidad[0], cPtO(ny), 0)
 * (bl 0x23728 @0x56ff4, r0 == 0 out); luego removeUnitPosition del
 * tile viejo (bl 0x23598 @0x5701a), escribe (u16)nx en unidad[0x92] y
 * (u16)ny en unidad[0x94] (strh @0x5702c/30), setUnitMapObjPosition
 * (bl 0x235d0 @0x57050, force 0) y rec[0x20] = (s16)unidad[0x92],
 * rec[0x24] = (s16)unidad[0x94] (@0x57054..60). */
void skill_update_unit_moving_forward(const SkillFxEnv *env,
                                      unsigned char *rec, int speed)
{
    unsigned char *unit;
    int dir2, dx, dy, nx, ny, nnx, nny, px, py;

    unit = skill_pool_unit(env, rec);
    if (!unit || !env->pool->field_map || !env->boom_dir_tbl)
        return;
    dir2 = (signed char)rec[0xc] * 2;
    px = rd_s16(unit, 0x92);
    py = rd_s16(unit, 0x94);
    dx = (signed char)env->boom_dir_tbl[dir2];
    dy = (signed char)env->boom_dir_tbl[dir2 + 1];
    nx = px + speed * dx;
    ny = py + speed * dy;
    nnx = unitpool_c_pto(nx);
    nny = unitpool_c_pto(ny);
    if (!unitpool_check_position_move_o(env->pool, nnx, nny,
                                        (signed char)unit[0], 0))
        return;
    nnx = unitpool_c_pto(px);
    nny = unitpool_c_pto(py);
    unitpool_remove_unit_position(env->pool, nnx, nny,
                                  (signed char)unit[0]);
    *(unsigned short *)(unit + 0x92) = (unsigned short)nx;
    *(unsigned short *)(unit + 0x94) = (unsigned short)ny;
    nnx = unitpool_c_pto((int)(short)(unsigned short)nx);
    nny = unitpool_c_pto(rd_s16(unit, 0x94));
    unitpool_set_unit_map_obj_position(env->pool, nnx, nny,
                                       (unsigned char)unit[0], 0);
    *(int *)(rec + 0x20) = rd_s16(unit, 0x92);
    *(int *)(rec + 0x24) = rd_s16(unit, 0x94);
}

/* updateChaseEnemyPos @0x670b0: unidad del pool; R = 100 si heroe o
 * *(GOT 0x791f8) (@0x570ce..da); objetivo = searchCloseTargetInside
 * Range(unidad, rec[0x20], rec[0x24], R, R, 1) (@0x570e8); px/py =
 * rec[0x20]/[0x24] guardados antes (@0x5710e..16); si hay objetivo:
 * dir = getTargetDirection(px, py, (s16)t[0x92], (s16)t[0x94]) (bl
 * 0x60da2 @0x57104), escala bit 0 (idiv 0x46/100 @0x57136..3c) y
 * desplazamiento ABSOLUTO con la tabla de pares: rec[0x20] = px +
 * speed*tbl[dir*2], rec[0x24] = py + speed*tbl[dir*2+1]; SIEMPRE
 * deleteMovingEffectObject(rec) al final (@0x5715c), tambien sin
 * objetivo. */
void skill_update_chase_enemy_pos(const SkillFxEnv *env,
                                  unsigned char *rec, int speed)
{
    unsigned char *unit, *t;
    int range = 100, dir, idx, px, py;

    unit = skill_pool_unit(env, rec);
    if (!unit || !env->boom_dir_tbl)
        return;
    if (unit[0] != env->leader_idx && env->range_ptr)
        range = *env->range_ptr;
    t = skill_pool_search_target(env, unit, *(int *)(rec + 0x20),
                                 *(int *)(rec + 0x24), range);
    px = *(int *)(rec + 0x20);
    py = *(int *)(rec + 0x24);
    if (t) {
        dir = skill_get_target_direction(px, py, rd_s16(t, 0x92),
                                         rd_s16(t, 0x94));
        if (dir & 1)
            speed = speed * 0x46 / 100;
        idx = dir * 2;
        *(int *)(rec + 0x20) =
            px + speed * (int)(signed char)env->boom_dir_tbl[idx];
        *(int *)(rec + 0x24) =
            py + speed * (int)(signed char)env->boom_dir_tbl[idx + 1];
    }
    skill_delete_moving_effect_object(env, rec);
}

/* Tabla randrot @0x7d114 (8 dwords {0..7}, volcado del binario) y
 * contador @0x11bbe8, ambos static como en el binario. */
static unsigned int skill_randrot_tbl[8] = { 0, 1, 2, 3, 4, 5, 6, 7 };
static int skill_randrot_cnt;

/* updateRandomRotationMovingPos @0x671d0: si rec[0x28] == 0 (@0x571da)
 * -> contador = 0 (str @0x571e6) y shuffle(tabla, 8) (bl 0x6bd4a
 * @0x571ea); r7 = rec[0x28] - delay < 0 out (@0x571f0); x = rec[0x28]
 * & 0x80000001 (lit 0x57258): x >= 0 -> x != 0 out; x < 0 -> ((x-1) |
 * -2) + 1 != 0 out (@0x571f2..4); rec[0x28] > 0xf out (@0x57206);
 * dir = (u8)tabla[contador] (lsls #2 + ldrb @0x57214..16, byte bajo
 * del dword contador) y contador++ (@0x57218..1a); escala bit 0 y
 * desplazamiento ABSOLUTO con la tabla
 * de pares: rec[0x20] = rec[0x10] + speed*tbl[(s8)dir*2], rec[0x24] =
 * rec[0x14] + speed*tbl[(s8)dir*2+1] (@0x5722c..4c). */
void skill_update_random_rotation_moving_pos(const SkillFxEnv *env,
                                             unsigned char *rec, int delay,
                                             int speed)
{
    unsigned int x;
    int dir, idx;

    if (!env || !rec || !env->boom_dir_tbl)
        return;
    if (*(int *)(rec + 0x28) == 0) {
        skill_randrot_cnt = 0;
        skill_shuffle(skill_randrot_tbl, 8, env->get_random);
    }
    if (*(int *)(rec + 0x28) - delay < 0)
        return;
    x = *(unsigned int *)(rec + 0x28) & 0x80000001u;
    if ((int)x >= 0) {
        if (x != 0)
            return;
    } else {
        if ((int)(((x - 1) | 0xFFFFFFFEu) + 1) != 0)
            return;
    }
    if (*(int *)(rec + 0x28) > 0xf)
        return;
    dir = (int)((const unsigned char *)skill_randrot_tbl)
        [skill_randrot_cnt * 4];
    skill_randrot_cnt++;
    if (dir & 1)
        speed = speed * 0x46 / 100;
    idx = (signed char)dir * 2;
    *(int *)(rec + 0x20) = *(int *)(rec + 0x10) +
        speed * (int)(signed char)env->boom_dir_tbl[idx];
    *(int *)(rec + 0x24) = *(int *)(rec + 0x14) +
        speed * (int)(signed char)env->boom_dir_tbl[idx + 1];
}

/* updateGolemCanonPos @0x67268: unidad del pool; r7 = rec[0x28] -
 * delay; R = 100 si heroe o *(GOT 0x791f8) (@0x57288..92). r7 == 0:
 * rec[0x20] = (s16)unidad[0x92] + 0x5a*tbl[8] y rec[0x24] =
 * (s16)unidad[0x94] + (s8)tbl[9]*0x5a (ldrsb/ldrb [r2,#8/#9] sobre
 * *(GOT 0x79490) @0x572a0..c0). r7 == 6: busca objetivo con
 * searchCloseTargetInsideRange((s16)unidad[0x92], (s16)unidad[0x94],
 * R, R, 1) (@0x572de); sin objetivo: rec[0x18] = px unidad,
 * rec[0x1c] = py, rec[0x24] = py, rec[0x20] = px, rec[0x24] = py
 * (0x572e6..f4); con objetivo: rec[0x18] = (s16)t[0x92], rec[0x24] =
 * (s16)t[0x94], rec[0x20] = (s16)t[0x92], rec[0x24] = (s16)t[0x94]
 * (0x572f8..f4, rec[0x24] se escribe dos veces). r7 == 0xa:
 * rec[0x20] = rec[0x18], rec[0x24] = rec[0x1c] - *(GOT 0x79200) y
 * rec[0xc] = 0 (@0x5730a..22). 0xb <= r7 <= 0x10: rec[0x24] +=
 * *(GOT 0x79200) / 6 (idiv @0x5732a..3a). range2_ptr NULL -> esos
 * pasos son neutros. */
void skill_update_golem_canon_pos(const SkillFxEnv *env,
                                  unsigned char *rec, int delay)
{
    unsigned char *unit, *t;
    int range = 100, cnt, px, py;

    unit = skill_pool_unit(env, rec);
    if (!unit || !env->boom_dir_tbl)
        return;
    cnt = *(int *)(rec + 0x28) - delay;
    if (cnt == 0) {
        px = rd_s16(unit, 0x92);
        py = rd_s16(unit, 0x94);
        *(int *)(rec + 0x20) =
            px + 0x5a * (int)(signed char)env->boom_dir_tbl[8];
        *(int *)(rec + 0x24) =
            py + (int)(signed char)env->boom_dir_tbl[9] * 0x5a;
        return;
    }
    if (cnt == 6) {
        px = rd_s16(unit, 0x92);
        py = rd_s16(unit, 0x94);
        if (unit[0] != env->leader_idx && env->range_ptr)
            range = *env->range_ptr;
        t = skill_pool_search_target(env, unit, px, py, range);
        if (t) {
            px = rd_s16(t, 0x92);
            py = rd_s16(t, 0x94);
        }
        *(int *)(rec + 0x18) = px;
        if (!t)
            *(int *)(rec + 0x1c) = py;
        *(int *)(rec + 0x24) = py;
        *(int *)(rec + 0x20) = px;
        *(int *)(rec + 0x24) = py;
        return;
    }
    if (cnt == 0xa) {
        *(int *)(rec + 0x20) = *(int *)(rec + 0x18);
        if (env->range2_ptr)
            *(int *)(rec + 0x24) =
                *(int *)(rec + 0x1c) - *env->range2_ptr;
        rec[0xc] = 0;
        return;
    }
    cnt -= 0xb;
    if ((unsigned int)cnt <= 5 && env->range2_ptr)
        *(int *)(rec + 0x24) += *env->range2_ptr / 6;
}

/* updateShurikenAttakPos @0x67354: unidad del pool; r1 = rec[0x28] -
 * delay. r1 == 0 o 8: rec[0x20] = (s16)unidad[0x92] + 0x32 y
 * rec[0x24] = (s16)unidad[0x94] - 0x64 (@0x57376..a2). r1 == 3:
 * rec[0x20] = (s16)unidad[0x92] y rec[0x24] = (s16)unidad[0x94] +
 * 0x3c (@0x57390..a2). (unsigned)(r1 - 9) <= 8: escala bit 0 del dir
 * (rec[0xc]) y desplazamiento INCREMENTAL: rec[0x20] += speed*tbl
 * [(s8)dir*2], rec[0x24] += speed*tbl[(s8)dir*2+1] (@0x573ac..dc). */
void skill_update_shuriken_attak_pos(const SkillFxEnv *env,
                                     unsigned char *rec, int delay,
                                     int speed)
{
    unsigned char *unit;
    int cnt, dir, idx;

    unit = skill_pool_unit(env, rec);
    if (!unit || !env->boom_dir_tbl)
        return;
    cnt = *(int *)(rec + 0x28) - delay;
    if (cnt == 8 || cnt == 0) {
        *(int *)(rec + 0x20) = rd_s16(unit, 0x92) + 0x32;
        *(int *)(rec + 0x24) = rd_s16(unit, 0x94) - 0x64;
        return;
    }
    if (cnt == 3) {
        *(int *)(rec + 0x20) = rd_s16(unit, 0x92);
        *(int *)(rec + 0x24) = rd_s16(unit, 0x94) + 0x3c;
        return;
    }
    cnt -= 9;
    if ((unsigned int)cnt > 8)
        return;
    dir = rec[0xc];
    if (dir & 1)
        speed = speed * 0x46 / 100;
    idx = (signed char)dir * 2;
    *(int *)(rec + 0x20) +=
        speed * (int)(signed char)env->boom_dir_tbl[idx];
    *(int *)(rec + 0x24) +=
        speed * (int)(signed char)env->boom_dir_tbl[idx + 1];
}

/* updateSkill @0x67bc4 (u49): dispatcher del record de skill (0x5c).
 * cnt = rec[0x28] se captura UNA vez en la entrada (r6 @0x57bd6) y
 * todos los gates lo usan: las modificaciones de los movers no
 * afectan. delay = s16 tbl0x12[skill*0x12+2] y arg = u16 @+4 (GOT
 * 0x79bf8 -> 0xd9a66); mv = getMovingSkillIndex @0x56a04;
 * createSkillEffect(rec, cnt) @0x56b5c se llama SIEMPRE (hook). Con
 * mv < 0: rec[0x20]/[0x24] = (s16)unit[0x92]/[0x94]. Con mv >= 0:
 * fila de 5 B (skill, delay s8, speed s8, op s8, sound s8); si
 * cnt == delay de fila y (s8)row[4] >= 0 -> play(row[4], 0) @0x58a20;
 * op <= 0xa -> jump table __gnu_thumb1_case_uqi @0x6e990 (bytes
 * @0x57c70: 06 0b 10 14 19 1e 23 28 2d 32 37) -> base(r1=speed)/
 * sp(r1=mdelay,r2=speed)/boom/rh/met/mvenemy(r1=mdelay)/uforward(r1
 * ignorado)/chase(r2=speed)/randrot/golem(r1=mdelay)/shuriken.
 * Bucle de effect objects: i < (s8)rec[0x30] (re-leido); slot =
 * rec[0x34 + 4*i]; slot < 0 -> sale del bucle a los gates;
 * getEffectObjectUsingIndex @0x66bcc (base + idx*0x2c); eo[8] >= 0
 * -> sync eo[0xc]=rec[0x20], eo[0x10]=rec[0x24], eo[0x1c]=(s16)
 * unit[0x92], eo[0x20]=(s16)unit[0x94]; eo[8] < 0 -> shift-down de
 * rec+0x34 (slots[j] = slots[j+1], ultimo = -1) + rec[0x30]--; el
 * quirk del asm (r5++ y r7 += 4 igualmente) salta el elemento
 * desplazado a la posicion i sin procesarlo. Gates finales:
 * setSkillBuff @0x57b18 si cnt == rec[0x2c] y s16 skill_data
 * (GOT 0x795cc -> 0xe339e) @skill*0x1a+4 != 0; attackEnemyUsingSkill
 * @0x57418 si delay > 0, cnt >= delay y (a16 > 0 ? (cnt - delay) %
 * a16 == 0 : cnt == delay). unit = pool + (u32)rec[8]*0x1e0. */
void skill_update_skill(const SkillFxEnv *env, unsigned char *rec)
{
    int skill = *(int *)(rec + 4);
    int cnt = *(int *)(rec + 0x28);
    unsigned char *unit = skill_pool_unit(env, rec);
    const unsigned char *t12 = env ? env->tbl0x12 : NULL;
    int delay = t12 ? rd_s16(t12, skill * 0x12 + 2) : 0;
    int arg = t12 ? (int)*(const unsigned short *)(t12 + skill * 0x12 + 4)
                  : 0;
    int mv = skill_moving_index(env ? env->moving_tbl : NULL, skill);

    if (env && env->create_skill_effect)
        env->create_skill_effect(rec, cnt);
    if (mv < 0) {
        if (unit) {
            *(int *)(rec + 0x20) = rd_s16(unit, 0x92);
            *(int *)(rec + 0x24) = rd_s16(unit, 0x94);
        }
    } else {
        const unsigned char *row = env->moving_tbl + mv * 5;
        int mdelay = (signed char)row[1];
        int speed = (signed char)row[2];
        int op = (signed char)row[3];

        if (cnt >= mdelay) {
            if (cnt == mdelay && (signed char)row[4] >= 0 &&
                env->play)
                env->play(env->ud, (signed char)row[4], 0);
            if ((unsigned int)op <= 0xa) {
                switch (op) {
                case 0:
                    skill_update_base_moving_pos(env, rec, speed);
                    break;
                case 1:
                    skill_update_straight_pause_moving_pos(env, rec,
                                                           mdelay,
                                                           speed);
                    break;
                case 2:
                    skill_update_boomerang_pos(env, rec);
                    break;
                case 3:
                    skill_update_righthand_rotation_moving_pos(env, rec,
                                                               mdelay,
                                                               speed);
                    break;
                case 4:
                    skill_update_meteor_pos(env, rec, mdelay, speed);
                    break;
                case 5:
                    skill_update_moving_to_enemy_pos(env, rec, mdelay);
                    break;
                case 6:
                    skill_update_unit_moving_forward(env, rec, speed);
                    break;
                case 7:
                    skill_update_chase_enemy_pos(env, rec, speed);
                    break;
                case 8:
                    skill_update_random_rotation_moving_pos(env, rec,
                                                            mdelay,
                                                            speed);
                    break;
                case 9:
                    skill_update_golem_canon_pos(env, rec, mdelay);
                    break;
                case 10:
                    skill_update_shuriken_attak_pos(env, rec, mdelay,
                                                    speed);
                    break;
                }
            }
        }
    }
    for (int i = 0; i < (int)(signed char)rec[0x30]; i++) {
        int slot = *(int *)(rec + 0x34 + 4 * i);
        const unsigned char *eo;

        if (slot < 0)
            break;
        eo = skill_get_effect_object(env, slot);
        if (!eo)
            continue;
        if (*(const int *)(eo + 8) >= 0) {
            if (unit) {
                *(int *)((unsigned char *)eo + 0xc) =
                    *(int *)(rec + 0x20);
                *(int *)((unsigned char *)eo + 0x10) =
                    *(int *)(rec + 0x24);
                *(int *)((unsigned char *)eo + 0x1c) =
                    rd_s16(unit, 0x92);
                *(int *)((unsigned char *)eo + 0x20) =
                    rd_s16(unit, 0x94);
            }
        } else {
            int *slots = (int *)(rec + 0x34);
            int count = (int)(signed char)rec[0x30];

            for (int j = i; j < count - 1; j++)
                slots[j] = slots[j + 1];
            slots[count - 1] = -1;
            rec[0x30] = (unsigned char)(count - 1);
        }
    }
    if (cnt == *(int *)(rec + 0x2c) && unit && env &&
        env->skill_data &&
        rd_s16(env->skill_data, skill * 0x1a + 4) != 0) {
        if (env->set_skill_buff)
            env->set_skill_buff(env->ud, unit, skill);
    }
    if (delay > 0 && cnt >= delay) {
        int a16 = (short)arg;

        if (a16 > 0) {
            if ((cnt - delay) % a16 == 0 && env &&
                env->attack_enemy)
                env->attack_enemy(env->ud, rec);
        } else if (cnt == delay) {
            if (env && env->attack_enemy)
                env->attack_enemy(env->ud, rec);
        }
    }
}
