/* blade.c — habilidades de blade (M2b unidad 4), port 1:1 del binario.
 * Convencion M2a/M2b: tabla NULL = no-op neutral; deudas documentadas en
 * docs/contract_combat.md §12. */
#include <stddef.h>

#include "blade.h"

static int rd_s16(const unsigned char *p, int off)
{
    return (int)(short)(unsigned short)(p[off] | (p[off + 1] << 8));
}

static int rd_u16(const unsigned char *p, int off)
{
    return (int)(unsigned short)(p[off] | (p[off + 1] << 8));
}

/* Suma u8 de bonus[idx*3+k] donde (s8)slot[idx*3+k] == slotval, k en
 * 0..2 (la mascara &= 0xff va tras cada suma: lsls/lsrs #0x18 en los
 * tres slots de cada caso, p.ej. @0x68186-88, @0x681fc-fe, @0x68234-36).
 * slot_tbl NULL = sin ranuras que casen (convencion neutral de blade.c). */
static int blade_slot_bonus_sum(const BladeEnv *env, int idx, int slotval)
{
    int k, acc = 0;
    for (k = 0; k < 3; k++) {
        if (env->slot_tbl &&
            (int)(signed char)env->slot_tbl[idx * 3 + k] == slotval)
            acc = (acc +
                   (env->bonus_tbl ? env->bonus_tbl[idx * 3 + k] : 0)) &
                  0xff;
    }
    return acc;
}

/* getBladeDataValue @0x6809c, dispatcher COMPLETO (casos 0-9).
 * Prologo: idx < 0 -> -1 (@0x680a4-08); nivel (s8)lvl_tbl[idx] <= 0 ->
 * -1 (@0x680aa-b8); type = u16 rec_tbl[(0x14*idx + lvl - 1)] @0xe
 * (@0x680bc-c8, stride 0x10); (u32)which > 9 -> 0 (@0x680d0-d4, r0 = 0
 * del prologo); dispatch por tabla de halfwords @0x680dc (thunk bl
 * 0x7e9a4, target = 0x680dc + 2*hw[case]): casos 0..9 = 0x680f0 /
 * 0x681b0 / 0x68158 / 0x68206 / 0x682ac / 0x6831e / 0x683a4 / 0x68420 /
 * 0x68498 / 0x684b0. Helper blx 0x7e9b8 = __aeabi_idiv (veneer ARM,
 * cmp r1,#0 + eor/rsbmi: division con signo truncando a cero).
 * Convencion NULL: rec_tbl NULL -> type 0; c4_tbl NULL -> id 0;
 * blade_tbl/c6_tbl NULL en casos 6/7 -> base 0 (neutral, igual que
 * el resto de tablas de blade.c). */
int blade_get_blade_data_value(const BladeEnv *env, int idx, int which)
{
    int lvl, type = 0;
    if (idx < 0)
        return -1;
    lvl = env->lvl_tbl ? (int)(signed char)env->lvl_tbl[idx] : 0;
    if (lvl <= 0)
        return -1;
    if (env->rec_tbl) {
        const unsigned char *rec =
            env->rec_tbl + ((0x14 * idx + lvl - 1) << 4);
        type = (int)(unsigned short)(rec[0xe] | (rec[0xf] << 8));
    }
    if ((unsigned)which > 9u)
        return 0;
    switch (which) {
    case 0: {
        int acc = blade_slot_bonus_sum(env, idx, 0);
        int r3 = (int)(short)type * 10 + 0x2fc;
        return r3 + (int)(signed char)(unsigned char)acc * 0x190;
    }
    case 1:
        return (int)(signed char)(unsigned char)blade_slot_bonus_sum(env, idx, 1);
    case 2:
        return (int)(signed char)(unsigned char)blade_slot_bonus_sum(env, idx, 2) + 1;
    case 3: {
        int acc = (int)(signed char)(unsigned char)blade_slot_bonus_sum(env, idx, 3);
        int x = (int)(short)(unsigned short)(acc + type);
        int r6 = (x * 27) / 10;
        int b = (int)(short)(x / 30);
        int c = (int)(short)(x / 5);
        int r4;
        r6 += b * c + x * 3;
        r4 = (r6 * 18 + 0x69 + 0xff) / 10;
        return r4 + (r4 * 30) / 100;
    }
    case 4: {
        int base_id = env->c4_tbl ? (int)(signed char)env->c4_tbl[0] : 0;
        int base = blade_get_blade_data_value(env, base_id, 3);
        base = ((base << 2) / 10) + 5;
        return base +
               (int)(signed char)(unsigned char)blade_slot_bonus_sum(env, idx, 4) * 5;
    }
    case 5: {
        int acc = (int)(signed char)(unsigned char)blade_slot_bonus_sum(env, idx, 5);
        int v = (int)(short)(unsigned short)(acc + type);
        return (18 * (v + 2) * (v + 2)) / 10 + 0x64;
    }
    case 6:
    case 7: {
        int base = 0, r;
        if (env->blade_tbl && env->c6_tbl) {
            const unsigned char *row = env->blade_tbl + idx * 10;
            int id = (int)(short)(unsigned short)(row[2] | (row[3] << 8));
            const unsigned char *sub = env->c6_tbl + id * 0x1a;
            base = (int)(short)(unsigned short)(sub[which == 6 ? 4 : 6] |
                                                sub[which == 6 ? 5 : 7] << 8);
        }
        r = base + (int)(signed char)(unsigned char)blade_slot_bonus_sum(env, idx, which) * 10;
        return r <= (which == 6 ? 0xc8 : 0xf) ? r : (which == 6 ? 0xc8 : 0xf);
    }
    case 8: {
        int r2 = lvl - 1;
        int v = 0;
        if (env->blade_tbl) {
            const unsigned char *row = env->blade_tbl + idx * 10;
            v = (int)(short)(unsigned short)(row[4] | (row[5] << 8));
        }
        return v + r2 * 0x10 - r2;
    }
    default:
        return (int)(short)type;
    }
}

/* Wrapper del caso 2: getBladeSkillValue @0x684d2 llama a
 * getBladeDataValue con r1 = 2. */
int blade_get_blade_data_value_lvl(const BladeEnv *env, int idx)
{
    return blade_get_blade_data_value(env, idx, 2);
}

/* getBladeSkillValue @0x684cc: v = getBladeDataValue(idx, 2)
 * (bl @0x684d2 -> 0x6809c con r1 = 2); tipo = s16 blade_tbl[idx*10+8]
 * @0x684e6; switch case_uqi @0x684ee (lr 0x684f2):
 *   0 -> v*2+5 @0x684f6, 1 -> (v+1)*5 @0x684fe->0x68508,
 *   2/5 -> v*5 @0x68508, 3/4 -> v*10 @0x68502, default -> 0
 * (cmp #5 bhi @0x684ea-ec). */
int blade_get_blade_skill_value(const BladeEnv *env, int idx)
{
    int v, type;
    if (!env->blade_tbl || idx < 0)
        return 0;
    v = blade_get_blade_data_value_lvl(env, idx);
    type = rd_s16(env->blade_tbl, idx * BLADE_TBL_STRIDE + 8);
    if ((unsigned short)type > 5)
        return 0;
    switch (type) {
    case 0:
        return v * 2 + 5;
    case 1:
        return (v + 1) * 5;
    case 2:
    case 5:
        return v * 5;
    default:
        return v * 10;
    }
}

/* Rama comun de tipos 2/5: leader->off += v con clamp a leader->cap
 * (@0x685a8-b4 y @0x685d2-de, cmp ble), y setDamagePrint(tipo, s16
 * leader+0x92, (s16)(u16 leader+0x94 - 0xf), v) @0x685f4 (bl 0x566c0).
 * La tabla del setDamagePrint es *(0x895bc) pasada por el truco
 * push {r0,r1,r2} + str r5,[sp,#4] @0x68528 (el callee solo usa 4 args,
 * ver setDamagePrint @0x566c0). */
static void blade_apply_gain(BladeEnv *env, int v, int off, int cap_off,
                             int dp_type)
{
    unsigned char *leader = env->leader;
    int cur, cap, px, py;
    if (!leader)
        return;
    cur = (int)(leader[off] | (leader[off + 1] << 8) |
                (leader[off + 2] << 16) | (leader[off + 3] << 24));
    cap = (int)(leader[cap_off] | (leader[cap_off + 1] << 8) |
                (leader[cap_off + 2] << 16) | (leader[cap_off + 3] << 24));
    cur = v + cur;
    leader[off] = (unsigned char)cur;
    leader[off + 1] = (unsigned char)(cur >> 8);
    leader[off + 2] = (unsigned char)(cur >> 16);
    leader[off + 3] = (unsigned char)(cur >> 24);
    if (cur > cap) {
        leader[off] = (unsigned char)cap;
        leader[off + 1] = (unsigned char)(cap >> 8);
        leader[off + 2] = (unsigned char)(cap >> 16);
        leader[off + 3] = (unsigned char)(cap >> 24);
    }
    px = rd_s16(leader, 0x92);
    py = (short)(rd_u16(leader, 0x94) - 0xf);
    if (env->set_damage_print)
        env->set_damage_print(env->ud, dp_type, px, py, v);
}

/* setBladeSkillEffect @0x68518. Busqueda de fila: s16(fila+2) ==
 * s16(rec+2) sobre 6 filas x 10 (0x6852e-46; sin match -> return
 * @0x6854c; el ultimo match gana, el loop no corta). tipo =
 * u16(fila+8) @0x68558; v = getBladeSkillValue(match) @0x6855a
 * (r0 = match).
 *   tipo 2 @0x685a2: blade_apply_gain(0x24/0x28) + print tipo 0xe.
 *   tipo 5 @0x685cc: blade_apply_gain(0x1c/0x20) + print tipo 0xf.
 *   tipo 1 @0x68570: si isBoss(target) (bl 0x57778) o getEnemyType
 *   (bl 0x6b44c) != 0 -> return; si decideRunByRandomRate(v) (bl
 *   0x7bb80) == 0 -> setUnitStatus(target, 5) (bl 0x68df0) @0x68598;
 *   si no setBaseWeaponEffect(target, 0x22) (bl 0x57712) @0x6858e.
 *   otros tipos -> return @0x6856e. */
void blade_set_blade_skill_effect(BladeEnv *env, const unsigned char *rec,
                                  unsigned char *target, int p3)
{
    int i, match = -1, type, v;
    (void)p3;
    if (!env->blade_tbl || !rec)
        return;
    for (i = 0; i < BLADE_TBL_ROWS; i++) {
        if (rd_s16(env->blade_tbl, i * BLADE_TBL_STRIDE + 2) ==
            rd_s16(rec, 2))
            match = i;
    }
    if (match < 0)
        return;
    type = rd_u16(env->blade_tbl, match * BLADE_TBL_STRIDE + 8);
    v = blade_get_blade_skill_value(env, match);
    if (type == 2) {
        blade_apply_gain(env, v, 0x24, 0x28, 0xe);
        return;
    }
    if (type == 5) {
        blade_apply_gain(env, v, 0x1c, 0x20, 0xf);
        return;
    }
    if (type != 1)
        return;
    if (env->is_boss && env->is_boss(env->ud, target))
        return;
    if (env->enemy_type && env->enemy_type(env->ud, target))
        return;
    if (!env->decide_run || env->decide_run(v) == 0) {
        if (env->set_unit_status)
            env->set_unit_status(target, 5);
    } else {
        if (env->set_base_weapon_effect)
            env->set_base_weapon_effect(env->ud, target, 0x22);
    }
}

/* getActiveSkillDetailDataIndex @0x669b8: tabla *(0x897f0), filas de
 * 0xe con id s16 @0; 63 comparaciones (r0 != 0x3f @0x669d0, indices
 * 0..62); -1 si no esta. */
int blade_get_active_skill_detail_index(const BladeEnv *env, int id)
{
    int i;
    if (!env->active_tbl)
        return -1;
    for (i = 0; i < BLADE_ACTIVE_ROWS; i++) {
        if (rd_s16(env->active_tbl, i * BLADE_ACTIVE_STRIDE) == id)
            return i;
    }
    return -1;
}

/* getPassiveSkillDetailDataIndex @0x669e0: tabla *(0x897fa), filas de
 * 5 con id s8 @0 (ldrsb @0x669ec); 35 comparaciones (r0 != 0x23); -1
 * si no esta. */
int blade_get_passive_skill_detail_index(const BladeEnv *env, int id)
{
    int i;
    if (!env->passive_tbl)
        return -1;
    for (i = 0; i < BLADE_PASSIVE_ROWS; i++) {
        if ((int)(signed char)env->passive_tbl[i * BLADE_PASSIVE_STRIDE] ==
            id)
            return i;
    }
    return -1;
}

/* getSkillDetailDataValue @0x6757c: tipo = s8 skill_type[idx*0x1a]
 * @0x67588-8e (tabla *(0x895cc)).
 *   tipo 0 @0x67598: i = getActiveSkillDetailDataIndex(idx) (r0 = idx,
 *   bl @0x67598); i < 0 -> 0; fila = active_tbl + i*0xe; v3 = s16 @6,
 *   v2 = s16 @8; retorno base*v3 + v2.
 *   tipo 1 @0x675b8: i = getPassiveSkillDetailDataIndex(idx); i < 0 ->
 *   0; fila = passive_tbl + i*5; v3 = s8 @1, v2 = s8 @2.
 *   otros -> 0 @0x675de. */
int blade_get_skill_detail_data_value(const BladeEnv *env, int idx,
                                      int base)
{
    int i, v3, v2, row;
    if (!env->skill_type_tbl || idx < 0)
        return 0;
    switch ((int)(signed char)env->skill_type_tbl[idx *
                                                  BLADE_SKILL_TYPE_STRIDE]) {
    case 0:
        i = blade_get_active_skill_detail_index(env, idx);
        if (i < 0 || !env->active_tbl)
            return 0;
        row = i * BLADE_ACTIVE_STRIDE;
        v3 = rd_s16(env->active_tbl, row + 6);
        v2 = rd_s16(env->active_tbl, row + 8);
        return base * v3 + v2;
    case 1:
        i = blade_get_passive_skill_detail_index(env, idx);
        if (i < 0 || !env->passive_tbl)
            return 0;
        row = i * BLADE_PASSIVE_STRIDE;
        v3 = (int)(signed char)env->passive_tbl[row + 1];
        v2 = (int)(signed char)env->passive_tbl[row + 2];
        return base * v3 + v2;
    default:
        return 0;
    }
}

/* Nivel efectivo de una skill (mySkillLevel[id] + addSkillLevel[id]):
 * ambas en .bss (98 B indexadas por skill id); tbl NULL = nivel 0
 * (estado inicial). */
static int blade_skill_level(const unsigned char *tbl, int id)
{
    return tbl ? (int)(signed char)tbl[id] : 0;
}

/* getActiveSkillRequireMp @0x675f0: MP que cuesta lanzar la skill id al
 * nivel lvl. SKILL_DATA tipo s8 @0 == 1 -> 0; i = active detail index,
 * i < 0 -> 0; mp = s16 active[i*0xe + 2] * lvl + s16 @4; si el nivel
 * efectivo (my+add) de la skill 0x4c es > 0, aplica el descuento
 * getSkillDetailDataValue(0x4c, my+add) como porcentaje:
 * mp += (mp * v) / -100 (idiv @0x67558 con r1 = -0x64, truncante). */
int blade_get_active_skill_require_mp(const BladeEnv *env, int id, int lvl)
{
    int tipo, i, row, mp, my;
    tipo = env->skill_type_tbl
               ? (int)(signed char)env->skill_type_tbl[id *
                                                       BLADE_SKILL_TYPE_STRIDE]
               : 0;
    if (tipo == 1)
        return 0;
    i = blade_get_active_skill_detail_index(env, id);
    if (i < 0 || !env->active_tbl)
        return 0;
    row = i * BLADE_ACTIVE_STRIDE;
    mp = rd_s16(env->active_tbl, row + 2) * lvl + rd_s16(env->active_tbl,
                                                         row + 4);
    my = blade_skill_level(env->my_skill_lvl_tbl, 0x4c);
    if (my > 0) {
        int add = blade_skill_level(env->add_skill_lvl_tbl, 0x4c);
        int v = blade_get_skill_detail_data_value(env, 0x4c, my + add);
        mp += mp * v / -100;
    }
    return mp;
}

/* getActiveSkillDetailDataTotalCounter @0x6772c: contador total del
 * detail activo de la skill id. flag = u8 SKILL_DATA[id*0x1a + 4]:
 * flag == 0 -> 0; tipo u16 @0 como s8 == 1 -> 0; i < 0 -> 0;
 * cnt = s16 active[i*0xe + 0xa] * lvl + s16 @0xc; flag != 1 -> cnt;
 * flag == 1: nivel efectivo de la skill 0x4e > 0 -> descuento
 * getSkillDetailDataValue(0x4e, my+add) igual que requireMp. */
int blade_get_active_skill_detail_data_total_counter(const BladeEnv *env,
                                                     int id, int lvl)
{
    int flag, tipo, i, row, cnt, my;
    if (!env->skill_type_tbl)
        return 0;
    flag = env->skill_type_tbl[id * BLADE_SKILL_TYPE_STRIDE + 4];
    if (flag == 0)
        return 0;
    tipo = (int)(signed char)rd_u16(env->skill_type_tbl,
                                    id * BLADE_SKILL_TYPE_STRIDE);
    if (tipo == 1)
        return 0;
    i = blade_get_active_skill_detail_index(env, id);
    if (i < 0 || !env->active_tbl)
        return 0;
    row = i * BLADE_ACTIVE_STRIDE;
    cnt = rd_s16(env->active_tbl, row + 0xa) * lvl +
          rd_s16(env->active_tbl, row + 0xc);
    if (flag != 1)
        return cnt;
    my = blade_skill_level(env->my_skill_lvl_tbl, 0x4e);
    if (my > 0) {
        int add = blade_skill_level(env->add_skill_lvl_tbl, 0x4e);
        int v = blade_get_skill_detail_data_value(env, 0x4e, my + add);
        cnt += cnt * v / -100;
    }
    return cnt;
}

/* getMovingSkillIndex @0x66a04: busca id (s8) en MOVING_SKILL_DATA
 * (26 filas x 5 B, id s8 @0; tabla *(GOT 0x79bcc)); devuelve el indice
 * o -1. Tabla NULL = no hay skills moviles (neutral). */
int blade_get_moving_skill_index(const BladeEnv *env, int id)
{
    int i;
    if (!env->moving_skill_tbl)
        return -1;
    for (i = 0; i < 0x1a; i++) {
        if ((int)(signed char)env->moving_skill_tbl[i * 5] == id)
            return i;
    }
    return -1;
}

/* getBladeSkill @0x68608: skill activa de la unidad slot 1 del
 * unitIndex. Prologo: (s8)*unitIndexCount <= 1 -> 0 (unitIndexCount
 * *(GOT 0x794c4) -> 0x111818, byte 0). id = s16 unitIndex[1][2]
 * (unitIndex *(GOT 0x79318) -> 0x11181c, array de punteros; charIdx
 * u16 @2 de la unidad). Busca en blade_tbl (BLADE_SUMMON_DATA) la
 * ULTIMA fila con id s16 @2 == id (6 filas, stride 0xa); sin match ->
 * 0; tipo u16 @8 de la fila != type -> 0; si no devuelve
 * (s16)getBladeSkillValue(fila) (bl @0x68662). */
int blade_get_blade_skill(const BladeEnv *env, int type)
{
    int i, idx = -1, val;
    if (env->unit_count <= 1)
        return 0;
    if (!env->blade_tbl || !env->unit1)
        return 0;
    for (i = 0; i < BLADE_TBL_ROWS; i++) {
        if (rd_s16(env->blade_tbl, i * BLADE_TBL_STRIDE + 2) ==
            rd_s16(env->unit1, 2))
            idx = i;
    }
    if (idx < 0)
        return 0;
    if (rd_s16(env->blade_tbl, idx * BLADE_TBL_STRIDE + 8) != type)
        return 0;
    val = blade_get_blade_skill_value(env, idx);
    return (int)(short)(unsigned short)(val & 0xffff);
}
