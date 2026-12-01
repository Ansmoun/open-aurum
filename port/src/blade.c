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

/* getBladeDataValue @0x6809c: prologo (idx < 0 -> -1 @0x680a4-08;
 * nivel s8 *(0x89550)[idx] <= 0 -> -1 @0x680aa-b8) + caso 2 @0x68158
 * (el unico usado por getBladeSkillValue @0x684d2): acc u8 suma
 * bonus[idx*3+k] donde slot[idx*3+k] == 2 para k en 0..2, retorno
 * (s8)acc + 1 @0x681a8-ae. Casos 0-1/3-9 del dispatcher @0x680d8:
 * deuda (contract §12). */
int blade_get_blade_data_value_lvl(const BladeEnv *env, int idx)
{
    int k, acc = 0;
    if (idx < 0)
        return -1;
    if (env->lvl_tbl && (int)(signed char)env->lvl_tbl[idx] <= 0)
        return -1;
    for (k = 0; k < 3; k++) {
        if (env->slot_tbl && env->slot_tbl[idx * 3 + k] == 2)
            acc += env->bonus_tbl ? env->bonus_tbl[idx * 3 + k] : 0;
        acc &= 0xff;
    }
    return (int)(signed char)(unsigned char)acc + 1;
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
