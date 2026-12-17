/* blade.c — habilidades de blade (M2b unidad 4), port 1:1 del binario.
 * Convencion M2a/M2b: tabla NULL = no-op neutral; deudas documentadas en
 * docs/contract_combat.md §12. */
#include <stddef.h>
#include <stdio.h>

#include "blade.h"
#include "skill.h"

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
 * o -1. Tabla NULL = no hay skills moviles (neutral). Port unico en
 * skill.c (skill_moving_index). */
int blade_get_moving_skill_index(const BladeEnv *env, int id)
{
    return skill_moving_index(env->moving_skill_tbl, id);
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

/* ---- cluster menú blade / skill-info (u153, u-BM5.83) ----
 * Trazado capstone fresco insn a insn (fase0_dis) de las 4 funciones;
 * GOT base 0x79eb4 verificada con literales crudos (pool del draw en
 * 0x32b84: r6 = 0x47698 + 0x3281c = 0x79eb4; pools de key/touch en
 * 0x32d28 y 0x32d98). Los fmt de rodata (0x75d7e..0x7600b) verificados
 * byte a byte contra el ELF. */

int blade_info_check_regist_quickslot_skill(const BladeInfoEnv *env,
                                            int skill_id)
{
    int off;

    if (!env->quickslots)
        return 0;
    for (off = 0; off < BLADE_INFO_QUICKSLOT_ROWS *
                   BLADE_INFO_QUICKSLOT_STRIDE;
         off += BLADE_INFO_QUICKSLOT_STRIDE) {
        if ((int)(signed char)env->quickslots[off] == 3 &&
            rd_s16(env->quickslots, off + 2) == skill_id)
            return 1;                               /* 0x2999a */
    }
    return 0;                                       /* 0x29996 */
}

void blade_info_draw_blade_simple_info(BladeInfoEnv *env)
{
    int idx;
    int cx;
    const unsigned char *sum;
    int step;
    int id;
    int locale;
    const char *name;

    if (!env->select_idx || !env->cx || !env->summon_data)
        return;
    idx = (int)(signed char)*env->select_idx;       /* sxtb @0x32826 */
    cx = *env->cx;                                  /* ldr [r3] @0x32828 */
    env->gl_set_font_type(1);                       /* bl 0x6c278 */
    sum = env->summon_data + idx * 0xa;             /* 0x32840-46 */
    step = rd_u16(sum, 2);                          /* ldrh [sum+2] */
    env->grp_draw_image(
        env->gp_792d4 ?
        (const void *)(intptr_t)*(const int32_t *)((const char *)
        env->gp_792d4 + 0x8c) : 0,
        cx + 0xc, 0x30, 0, 0);                      /* bl 0x6964a */
    id = env->skill_data ?
         rd_s16(env->skill_data, 0x1a) : 0;         /* QUIRK: id fija */
    env->grp_draw_sub_image(
        cx + 0xf, 0x33, 0x12, 0x12,
        env->skill_icon_img ? env->skill_icon_img[id] : 0,
        BLADE_INFO_ICON_SRCOFF_BASE + idx *
        BLADE_INFO_ICON_SRCOFF_STRIDE, 0, 0, 0);    /* bl 0x69618 */
    locale = env->locale ? *env->locale : 0;        /* ldrb @0x328a0 */
    name = env->get_localized_string(               /* bl 0x1cc74 */
        env->blade_name + idx * BLADE_INFO_NAME_STRIDE);
    if (locale == 2)                                /* cmp @0x328b2 */
        sprintf(env->tmp_buffer, "%s\n(STEP %d)", name,
                (int)(signed char)env->blade_level[idx]);
    else
        sprintf(env->tmp_buffer, "%s (STEP %d)", name,
                (int)(signed char)env->blade_level[idx]);
    env->draw_simple_text(env->tmp_buffer, cx + 0xf, 0x36, 0xb4, 3, 0,
                          0xffffff);                /* bl 0x622ac */
    if (locale == 2) {                              /* 0x32908 */
        const char *cn = env->get_localized_string( /* bl @0x32912 */
            env->char_name + step * BLADE_INFO_CHAR_NAME_STRIDE);
        int v9 = env->get_blade_data_value(idx, 9); /* bl @0x3291c */

        sprintf(env->tmp_buffer, "%s LV %d", cn, v9);
    } else {
        const char *k171 = env->get_localized_string( /* @0x32934 */
            "KEY_STR_171");
        const char *cn = env->get_localized_string( /* @0x32944 */
            env->char_name + step * BLADE_INFO_CHAR_NAME_STRIDE);
        int v9 = env->get_blade_data_value(idx, 9); /* @0x3294c */

        sprintf(env->tmp_buffer, "%s [%s] LV %d", k171, cn, v9);
    }
    env->draw_simple_text(env->tmp_buffer, cx + 0xf, 0x5e, 0xf0, 3, 0,
                          0x12c709);                /* [sp+8] @0x32bd0 */
    {
        int v3 = env->get_blade_data_value(idx, 3); /* @0x3297e */
        int v4 = env->get_blade_data_value(idx, 4); /* @0x32988 */
        int v5 = env->get_blade_data_value(idx, 5); /* @0x32992 */

        sprintf(env->tmp_buffer, "ATK:%d DEF:%d HP:%d", v3, v4, v5);
    }
    env->draw_simple_text(env->tmp_buffer, cx + 0xf, 0x72, 0xf0, 3, 0,
                          0xffffff);
    {
        const char *k161 = env->get_localized_string( /* @0x329c2 */
            "KEY_STR_161");
        int v1 = env->get_blade_data_value(idx, 1); /* RAW @0x329d0 */
        const char *k160 = env->get_localized_string( /* @0x329d6 */
            "KEY_STR_160");
        int v0 = env->get_blade_data_value(idx, 0) / 0xa; /* idiv @0x329f0 */

        /* ERRATA contrato §2.2 paso 8: solo v0 (KEY_160) se divide por
         * 0xa (una unica blx __aeabi_idiv); v1 (KEY_161) va RAW. */
        sprintf(env->tmp_buffer, "%s [%d] %s [%d sec]", k161, v1, k160,
                v0);
    }
    env->draw_simple_text(env->tmp_buffer, cx + 0xf, 0x86, 0xf0, 3, 0,
                          0xffffff);
    {
        int skill_id2 = rd_s16(sum, 8);             /* ldrsh [sum+8] */
        int flags;

        if (locale == 2) {                          /* 0x32a28 */
            env->draw_simple_text(
                env->blade_skill_name +
                skill_id2 * BLADE_INFO_NAME_STRIDE,
                cx + 0xf, 0x9a, 0xf0, 3, 0, 0xfee86d);
        } else {
            const char *k162 = env->get_localized_string( /* @0x32a4c */
                "KEY_STR_162");
            const char *sn = env->get_localized_string( /* @0x32a64 */
                env->blade_skill_name +
                skill_id2 * BLADE_INFO_NAME_STRIDE);

            sprintf(env->tmp_buffer, "%s [%s]", k162, sn);
            env->draw_simple_text(env->tmp_buffer, cx + 0xf, 0x9a, 0xf0,
                                  3, 0, 0xfee86d);
        }
        if ((unsigned int)skill_id2 <= 5) {         /* bhi @0x32a9a */
            const char *en;
            int sv;

            flags = 1 << skill_id2;                 /* lsls @0x32aa2 */
            en = env->get_localized_string(         /* bl 0x1cc74 */
                env->blade_skill_exp +
                skill_id2 * BLADE_INFO_NAME_STRIDE);
            sv = env->get_blade_skill_value(idx);   /* bl 0x584cc */
            if (flags & 0x24)
                sprintf(env->tmp_buffer, "%s [%d]", en, sv);
            else if (flags & 0x1b)
                sprintf(env->tmp_buffer, "%s [%d%s]", en, sv, "%");
        }
        /* bhi (skillId2 > 5): el tmp NO se limpia — drawSimpleText con
         * el contenido previo (ERRATA del contrato: no es fila vacia). */
        env->draw_simple_text(env->tmp_buffer, cx + 0xf, 0xae, 0xdc,
                              3, 0, 0xfee86d);
    }
    {
        const char *k167 = env->get_localized_string( /* @0x32b18 */
            "KEY_STR_167");
        int v8 = env->get_blade_data_value(idx, 8); /* @0x32b22 */

        sprintf(env->tmp_buffer, "%s : %d", k167, v8);
    }
    env->draw_simple_text(env->tmp_buffer, cx + 0xe1, 0xc2, 0xf0, 3, 2,
                          0x4348b);                 /* QUIRK: [sp+4]=2 */
    {
        int lvl = (int)(signed char)env->blade_level[idx];
        const char *bname = env->get_localized_string( /* @0x32b5c */
            env->blade_name + idx * BLADE_INFO_NAME_STRIDE);

        if (lvl <= 0x13) {                          /* bgt @0x32b5a */
            const char *k169 = env->get_localized_string( /* @0x32b66 */
                "KEY_STR_169");

            sprintf(env->tmp_buffer, "%s %s", bname, k169);
            env->draw_simple_text(env->tmp_buffer, cx + 0xf, 0xd6, 0xdc,
                                  3, 0, 0xfee86d);
        } else {
            const char *k170 = env->get_localized_string( /* @0x32c22 */
                "KEY_STR_170");

            sprintf(env->tmp_buffer, "%s %s", bname, k170);
            env->draw_simple_text(env->tmp_buffer, cx + 0xf, 0xd6, 0xdc,
                                  3, 0, 0x878181);
        }
    }
    env->grp_draw_image(
        env->gp_792d4 ?
        (const void *)(intptr_t)*(const int32_t *)((const char *)
        env->gp_792d4 + 0xc0) : 0,
        cx + 0x78,
        (env->scrheight ? *env->scrheight : 0) - 0x3c, 1, 0);
    env->grp_set_color(0x443419);                   /* bl 0x69228 */
    env->draw_thick_string("KEY_STR_259", cx + 0x78,
                           (env->scrheight ? *env->scrheight : 0) - 0x30,
                           4);                      /* bl 0x61e82 */
}

void blade_info_blade_simple_info_key(BladeInfoEnv *env)
{
    int kc;

    if (!env->bkey || !*env->bkey)                  /* ldrb @0x32ca6 */
        return;
    if (!env->keycode)
        return;
    kc = *env->keycode;                             /* ldr @0x32cb0 */
    if (kc != -5) {                                 /* beq @0x32cb4 */
        if (kc + 5 > 0) {                           /* bgt @0x32cb8 */
            if (kc == 0x30)                         /* beq @0x32cc2 */
                goto close_popup;
            if (kc != 0x35)                         /* bne @0x32cc6 */
                return;
        } else {
            if (kc != -0x10)                        /* bne @0x32cbc */
                return;
            goto close_popup;
        }
    }
    {
        int idx2 = *env->select_idx2;               /* ldrb @0x32ccc */
        int idx = (int)(signed char)*env->select_idx;

        if (idx2 == 3) {                            /* bne @0x32cd8 */
            *env->select_blade = (uint8_t)idx;      /* strb @0x32ce2 */
            env->set_popup_type(0);                 /* bl 0x29e14 */
        } else {                                    /* 0x32cea: subir nivel */
            int lvl = (int)(signed char)env->blade_level[idx];

            if (lvl > 1) {                          /* ble @0x32cfc */
                int p;

                env->blade_level[idx] = (uint8_t)(lvl - 1);
                p = env->blade_points[(int)(signed char)idx * 4];
                env->blade_points[(int)(signed char)idx * 4] =
                    (uint8_t)(p + 1);               /* strb @0x32d10 */
            }
        }
        env->play(0x1b, 0);                         /* bl 0x58a20 */
        return;
    }
close_popup:
    env->set_popup_type(0);                         /* bl 0x29e14 */
    env->play(0x1c, 0);                             /* movs r0,#0x1c */
}

void blade_info_blade_simple_info_touch(BladeInfoEnv *env)
{
    const int *t;
    int press;
    int y;

    t = env->get_touch_event();                     /* bl 0x22e24 */
    press = env->ready_touch_press();               /* bl 0x22d60 */
    if (press != 0)                                 /* bne @0x32d56 */
        return;
    y = (env->scrheight ? *env->scrheight : 0) - 0x41;
    if (!env->close_point_to_rect(t[0], t[1], 0x136, y, 0x64, 0x23))
        return;                                     /* beq @0x32d76 */
    *env->select_blade = *env->select_idx;          /* strb @0x32d88 */
    env->set_popup_type(0);                         /* bl 0x29e14 */
    env->play(0x1b, press);                         /* r1 = r5 (press) */
}

/* ---- drawSkillSimpleInfo @0x32da4 (contract_combate §3, u154;
 * u-BM5.84) ----
 * Tooltip de skill del arbol (caller drawInGameMenuSkillTree @0x33c2a
 * con args 0xa, 0x1e, skillIdx). Trazado capstone fresco insn a insn
 * (0x32da4..0x333f8); GOT base 0x79eb4; pool final 0x333c0..0x333f7.
 * Erratas del contrato §3 verificadas en el trazado:
 *  - paso 6: el titulo usa el nivel CRUDO (ldrsb mySkillLevel), no
 *    lvlEff; lvlEff se computa en 0x32eb4, DESPUES del titulo, y su
 *    primer uso es la fila MP.
 *  - paso 6: drawSimpleText del titulo recibe [sp+8] = 0xffffff (lit
 *    @0x330a0), no 0.
 *  - paso 7: la fila de nivel tambien usa el nivel CRUDO (s8), no
 *    lvlEff.
 *  - pasos 9 y 12: el selector de formula ACTIVA de AMBAS explicaciones
 *    es (s16)rec[+4] (SKILL_DATA, ldrsh @0x32fca y @0x332da), no
 *    det[+4] de ACTIVE_SKILL_DETAIL_DATA.
 *  - pasos 7 y 12: los checks de locale leen el byte bajo de
 *    *(0x79de8) (var @0x1d6414; ldr @0x32ed4/@0x33228), no game_locale
 *    0x793e8.
 *  - paso 12: lvl+1 se trunca a u8 (0x3321c) y a s8 (0x3327e) antes de
 *    usarse; el titulo del siguiente nivel usa lvl+1 crudo.
 *  - pasos 9 y 12: sprintf de la explicacion recibe DOS args en las
 *    ramas activa sel!=0 (r2 = idiv, r3 = lvl*det[6]+det[8]) y pasiva
 *    en rango 0x58..0x60 (r2 = lvl*b[1]+b[2], r3 = lvl*b[3]+b[4]);
 *    una sola en las otras (r3 es sobrante).
 *  - paso 4 (icono): QUIRK confirmado, la id es (s16)rec[0] (campo
 *    tipo); para activas tipo==0 -> icono 0. */

static void blade_info_skill_exp_args(const BladeInfoEnv *env,
                                      int skill_idx, int detail_idx,
                                      int tipo, int lvl,
                                      const char **exp_out, int *a1,
                                      int *a2)
{
    const unsigned char *rec = env->skill_data +
                               skill_idx * BLADE_INFO_SKILL_REC_STRIDE;
    const char *exp = env->get_localized_string(       /* bl 0x1cc74 */
        env->skill_front_exp +
        skill_idx * BLADE_INFO_SKILL_EXP_STRIDE);

    *exp_out = exp;
    if (tipo == 0) {                                   /* 0x32fbc */
        int sel = rd_s16(rec, 4);                      /* ldrsh @0x32fca */
        const unsigned char *det = env->active_detail +
                                   detail_idx *
                                   BLADE_INFO_ACTIVE_DETAIL_STRIDE;

        if (sel == 0) {                                /* bne @0x32fd0 */
            *a1 = lvl * rd_s16(det, 6) + rd_s16(det, 8);
            *a2 = rd_s16(det, 8);                      /* r3 sobrante */
            return;
        }
        *a1 = (lvl * rd_s16(det, 0xa) + rd_s16(det, 0xc)) / 0x12;
        *a2 = lvl * rd_s16(det, 6) + rd_s16(det, 8);
        return;
    }
    {
        const unsigned char *b = env->passive_detail +
                                 detail_idx *
                                 BLADE_INFO_PASSIVE_DETAIL_STRIDE;

        if ((unsigned int)(skill_idx - 0x58) <= 8) {   /* bhi @0x33050 */
            *a1 = lvl * (int)(signed char)b[1] +
                  (int)(signed char)b[2];
            *a2 = lvl * (int)(signed char)b[3] +
                  (int)(signed char)b[4];              /* ldrb sxtb */
            return;
        }
        *a1 = lvl * (int)(signed char)b[1] +
              (int)(signed char)b[2];
        *a2 = (int)(signed char)b[2];                  /* r3 sobrante */
    }
}

void blade_info_draw_skill_simple_info(BladeInfoEnv *env, int x, int y,
                                       int skill_idx)
{
    const unsigned char *rec;
    int tipo;
    int detail_idx;
    int lvl;
    int add;
    int lvl_eff;
    int locale2;
    const char *name;
    const char *exp;
    int a1;
    int a2;

    if (!env->skill_data || !env->tmp_buffer ||
        !env->my_skill_lvl || !env->add_skill_lvl ||
        !env->active_detail || !env->passive_detail ||
        !env->skill_korean_name || !env->skill_front_exp)
        return;
    rec = env->skill_data + skill_idx * BLADE_INFO_SKILL_REC_STRIDE;
    tipo = rd_s16(rec, 0);                             /* ldrsh @0x32dba */
    detail_idx = tipo == 0 ?                           /* bne @0x32dc0 */
                 env->get_active_skill_detail_index(skill_idx)
               : env->get_passive_skill_detail_index(skill_idx);
    env->draw_button_info_window2(x, y, 1);            /* bl 0x29cf0 */
    env->grp_draw_image(
        env->gp_792d4 ?
        (const void *)(intptr_t)*(const int32_t *)((const char *)
        env->gp_792d4 + 0x8c) : 0,
        x + 5, y + 0x10, 0, 0);                        /* bl 0x6964a */
    {
        int id = rd_s16(rec, 0);                       /* QUIRK: rec[0] */

        env->grp_draw_sub_image(
            x + 8, y + 0x13, 0x12, 0x12,
            env->skill_icon_img ? env->skill_icon_img[id] : 0,
            rd_s16(rec, 2) * 0x12, 0, 0, 0);           /* bl 0x69618 */
    }
    env->grp_set_color(0xffffff);                      /* bl 0x69228 */
    lvl = (int)(signed char)env->my_skill_lvl[skill_idx];
    add = (int)(signed char)env->add_skill_lvl[skill_idx];
    name = env->get_localized_string(                  /* bl 0x1cc74 */
        env->skill_korean_name +
        skill_idx * BLADE_INFO_SKILL_NAME_STRIDE);
    if (add > 0)                                       /* ble @0x32e58 */
        sprintf(env->tmp_buffer, "%s (%d/%d) + %d", name, lvl,
                rd_s16(rec, 0x10), add);               /* lvl CRUDO */
    else
        sprintf(env->tmp_buffer, "%s (%d/%d)", name, lvl,
                rd_s16(rec, 0x10));
    env->draw_simple_text(env->tmp_buffer, x + 0x24, y + 0x16, 0xb9,
                          5, 0, 0xffffff);             /* [sp+8] 0xffffff */
    {
        int raw = (int)env->my_skill_lvl[skill_idx];   /* ldrb @0x32eb6 */

        lvl_eff = raw != 0 ? raw : 1;                  /* 0x32eba */
        lvl_eff = (int)(signed char)(lvl_eff & 0xff);  /* sxtb @0x32f66 */
    }
    locale2 = env->locale2 ? *env->locale2 : 0;        /* ldrb @0x32ed8 */
    env->grp_set_color(0x12c709);                      /* bl 0x69228 */
    if (add > 0) {                                     /* ble @0x32ed2 */
        if (locale2 == 2)                              /* bne @0x32edc */
            sprintf(env->tmp_buffer, "Lv%d + %d", lvl, add);
        else {
            const char *n2 = env->get_localized_string( /* @0x32ef0 */
                env->skill_korean_name +
                skill_idx * BLADE_INFO_SKILL_NAME_STRIDE);

            sprintf(env->tmp_buffer, "%s Lv%d + %d", n2, lvl, add);
        }
    } else if (lvl != 0) {                             /* beq @0x32f0e */
        if (locale2 == 2)                              /* bne @0x32f1a */
            sprintf(env->tmp_buffer, "Lv%d", lvl);
        else {
            const char *n2 = env->get_localized_string( /* @0x32f36 */
                env->skill_korean_name +
                skill_idx * BLADE_INFO_SKILL_NAME_STRIDE);

            sprintf(env->tmp_buffer, "%s Lv%d", n2, lvl);
        }
    }
    if (add > 0 || lvl != 0)
        env->gl_draw_string(env->tmp_buffer, x + 6, y + 0x41, 0);
                                                       /* bl 0x6c414 */
    if (tipo == 0) {                                   /* bne @0x32f6a */
        const unsigned char *det = env->active_detail +
                                   detail_idx *
                                   BLADE_INFO_ACTIVE_DETAIL_STRIDE;
        int mp = lvl_eff * rd_s16(det, 2) + rd_s16(det, 4);

        env->grp_set_color(0xffff);                    /* bl 0x69228 */
        sprintf(env->tmp_buffer, "MP %d", mp);
        env->gl_draw_string(env->tmp_buffer, x + 0xc9, y + 0x41, 2);
    }
    env->grp_set_color(0xffffff);                      /* bl 0x69228 */
    blade_info_skill_exp_args(env, skill_idx, detail_idx, tipo, lvl_eff,
                              &exp, &a1, &a2);
    sprintf(env->tmp_buffer, exp, a1, a2);             /* blx 0x1ad34 */
    env->draw_simple_text(env->tmp_buffer, x + 6, y + 0x55, 0xd7, 5, 0,
                          0xffffff);                   /* bl 0x622ac */
    if (lvl == 0) {                                    /* bne @0x33134 */
        int req = rd_s16(rec, 0x12);                   /* ldrsh @0x33142 */
        int hero = 0;

        if (env->unit_index0) {
            const void *lead = *(const void *const *)env->unit_index0;

            if (lead)
                hero = (int)*(const int16_t *)((const char *)lead +
                                               0x90);
        }
        if (req > hero)                                /* ble @0x3314e */
            env->grp_set_color(0xff0000);              /* @0x33152 */
        else
            env->grp_set_color(0xffffff);              /* lit @0x333c0 */
        {
            const char *k109 = env->get_localized_string( /* @0x33162 */
                "KEY_STR_109");

            sprintf(env->tmp_buffer, "%s: %d", k109, req);
        }
        env->gl_draw_string(env->tmp_buffer, x + 0x5d, y + 0xaa, 1);
    }
    {
        int req_skill = rd_s16(rec, 0x14);             /* ldrsh @0x3319a */
        int req_lvl = rd_s16(rec, 0x16);               /* ldrsh @0x331a8 */

        if (req_skill >= 0 &&                          /* blt @0x3319e */
            (int)(signed char)env->my_skill_lvl[req_skill] < req_lvl) {
            const char *rn;
            const char *k110;

            env->grp_set_color(0xff0000);              /* @0x331b2 */
            rn = env->get_localized_string(            /* bl 0x1cc74 */
                env->skill_korean_name +
                req_skill * BLADE_INFO_SKILL_NAME_STRIDE);
            k110 = env->get_localized_string(          /* @0x331d6 */
                "KEY_STR_110");
            sprintf(env->tmp_buffer, "%s (LV %d) %s", rn, req_lvl,
                    k110);
            env->gl_draw_string(env->tmp_buffer, x + 0x5d, y + 0xbe,
                                1);
        }
    }
    if (lvl > 0 && lvl < rd_s16(rec, 0x10)) {          /* bgt/blt */
        int lvl_next = (int)(signed char)(uint8_t)(lvl + 1);
                                                       /* 0x3321c/0x3327e */

        env->grp_set_color(0x12c709);                  /* @0x33224 */
        if (locale2 == 2)                              /* bne @0x33230 */
            sprintf(env->tmp_buffer, "Lv%d", lvl + 1); /* lvl+1 crudo */
        else {
            const char *n3 = env->get_localized_string( /* @0x3324c */
                env->skill_korean_name +
                skill_idx * BLADE_INFO_SKILL_NAME_STRIDE);

            sprintf(env->tmp_buffer, "%s Lv%d", n3, lvl + 1);
        }
        env->gl_draw_string(env->tmp_buffer, x + 6, y + 0x8c, 0);
        if (tipo == 0) {                               /* bne @0x33284 */
            const unsigned char *det = env->active_detail +
                                       detail_idx *
                                       BLADE_INFO_ACTIVE_DETAIL_STRIDE;
            int mp = lvl_next * rd_s16(det, 2) + rd_s16(det, 4);

            env->grp_set_color(0xffff);                /* @0x3328a */
            sprintf(env->tmp_buffer, "MP %d", mp);
            env->gl_draw_string(env->tmp_buffer, x + 0xc9, y + 0x8c,
                                2);
        }
        env->grp_set_color(0xffffff);                  /* @0x332c0 */
        blade_info_skill_exp_args(env, skill_idx, detail_idx, tipo,
                                  lvl_next, &exp, &a1, &a2);
        sprintf(env->tmp_buffer, exp, a1, a2);         /* blx 0x1ad34 */
        env->draw_simple_text(env->tmp_buffer, x + 6, y + 0xa0, 0xd7,
                              5, 0, 0xffffff);         /* bl 0x622ac */
    }
}
