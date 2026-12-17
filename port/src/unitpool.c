#include <stddef.h>
#include "unitpool.h"
#include "gamedata.h"
#include "paperdoll.h"

/* cPtO @0x60d10: (short)(x / 0x12) via __divsi3. */
short unitpool_c_pto(int px)
{
    return (short)(px / 0x12);
}

/* cOtP @0x60d04: (short)(tile * 0x12 + 9). */
short unitpool_c_otp(int tile)
{
    return (short)(tile * 0x12 + 9);
}

/* getUnitFromPool @0x46dc0: busca 0x28 unidades por byte 0xd8 == 0. */
unsigned char *unitpool_get_unit_from_pool(const UnitPoolEnv *env)
{
    for (int i = 0; i < 0x28; i++) {
        unsigned char *u = env->units + i * 0x1e0;
        if (u[0xd8] == 0) {
            u[0xd8] = 1;
            return u;
        }
    }
    return 0;
}

/* setEnemyUnitType @0x596f4. kind = (char)*(u16*)&CHAR_DATA[id*0x1a]
 * (registro de monstruos stride 0x1a); el visual via
 * setUnitImageNumber @0x69290 (paperdoll.c). */
void unitpool_set_enemy_unit_type(const UnitPoolEnv *env, unsigned char *u,
                                  int monster_id)
{
    (void)env;
    u[0x96] = 0;
    u[0x97] = 0;
    *(short *)(u + 2) = (short)monster_id;
    u[0x12] = (unsigned char)(CHAR_DATA[monster_id * 0x1a] |
                              (CHAR_DATA[monster_id * 0x1a + 1] << 8));
    u[0xc9] = 0;
    u[0xd4] = 0xff;
    paperdoll_set_unit_image_number(u);
}

/* getEnemyType @0x5b44c: tabla de 11 bytes @0x778e7
 * {0,0,0,1,1,1,2,4,0,3,3}; kind > 0xa -> -1. */
int unitpool_get_enemy_type(unsigned char *u)
{
    static const signed char tab[11] = {0, 0, 0, 1, 1, 1, 2, 4, 0, 3, 3};
    if (u[0x12] > 0xa)
        return -1;
    return tab[u[0x12]];
}

/* setNpcUnitType @0x69724 (Ghidra 0x69724). kind = (char)*(u16*)
 * &CHAR_DATA[id*0x1a]; u[0xa6] = 2 (NPC). NO llama setMyStat: u[0x83]
 * queda a 0 -> NPCs estaticos, fiel al original. u[0x82] = 0 (vs
 * setEnemyUnitType, que pone u[0xd4] = 0xff). */
void unitpool_set_npc_unit_type(const UnitPoolEnv *env, unsigned char *u,
                                int type_id)
{
    (void)env;
    u[0x96] = 0;
    u[0x97] = 0;
    *(short *)(u + 2) = (short)type_id;
    u[0x12] = (unsigned char)(CHAR_DATA[type_id * 0x1a] |
                              (CHAR_DATA[type_id * 0x1a + 1] << 8));
    *(short *)(u + 0xa6) = 2;
    u[0xc9] = 0;
    u[0x82] = 0;
    paperdoll_set_unit_image_number(u);
}

/* setOurUnitType @0x6975c (Ghidra 0x6975c): como setNpcUnitType pero sin
 * u[0x12] y con u[0x90] = 1 (bandera "unidad nuestra"); u[0xa6] lo fija
 * addNewUnit. */
void unitpool_set_our_unit_type(const UnitPoolEnv *env, unsigned char *u,
                                int type_id)
{
    (void)env;
    u[0x96] = 0;
    u[0x97] = 0;
    *(short *)(u + 2) = (short)type_id;
    *(short *)(u + 0x90) = 1;
    u[0xc9] = 0;
    u[0x82] = 0;
    paperdoll_set_unit_image_number(u);
}

/* addNewUnit @0x46df8. */
unsigned char *unitpool_add_new_unit(const UnitPoolEnv *env, int monster_id,
                                     int type)
{
    unsigned char *u = unitpool_get_unit_from_pool(env);
    if (!u)
        return 0;
    u[0] = (unsigned char)((u - env->units) / 0x1e0);
    *(short *)(u + 0xa6) = (short)type;
    unsigned char *counts = env->unit_counts;
    unsigned char *list = env->unit_index;
    unsigned int n = counts[type];
    /* el original guarda el ptr de 32 bits de la unidad; en host de 64
     * bits el slot guarda el indice (u[0]) para respetar el stride de 4. */
    *(unsigned int *)((type * 0x28 + n) * 4 + list) =
        (unsigned)((u - env->units) / 0x1e0);
    counts[type] = (unsigned char)(n + 1);
    if (type == 1) {
        unitpool_set_enemy_unit_type(env, u, monster_id);
        env->set_my_stat(u, 1);
        int et = unitpool_get_enemy_type(u);
        if (et == 4 || et == 1) {
            u[0xc9] = 9;
            *(int *)(u + 0xcc) = 5;
            if (et == 4) {
                *env->spawn_unit_out = u;
                *env->spawn_monster_count_out = 0x1e;
            }
        }
        u[0xd9] = 0;
    } else if (type == 2) {
        unitpool_set_npc_unit_type(env, u, monster_id);
    } else if (type == 0) {
        unitpool_set_our_unit_type(env, u, monster_id);
        env->set_my_stat(u, 0);
    }
    return u;
}

/* checkPositionMoveO @0x23728. */
int unitpool_check_position_move_o(const UnitPoolEnv *env, int x, int y,
                                   int unit_idx, unsigned char strict)
{
    unsigned char *board = env->field_map;
    unsigned char *units = env->units;
    if (y < 0 || x < 0)
        return 0;
    int w = (signed char)board[0x5155];
    if (x >= w)
        return 0;
    int h = (signed char)board[0x5156];
    if (y >= h)
        return 0;
    int occ = (signed char)board[x * 0x33 + y + 0x4728 + 4];
    /* asm 0x23770: mvns/lsls/bpl -> entra si el bit7 del byte ocupante esta
     * LIMPIO (ocupante = unidad plana 0..0x7e). */
    if (occ != 0x7f && !(occ & 0x80)) {
        if ((short)*(short *)(units + unit_idx * 0x1e0 + 0xa6) == 1) {
            if (y < 1 || x < 1)
                return 0;
            if (x >= w - 1)
                return 0;
            if (y >= h - 1)
                return 0;
        }
    }
    int kind = (signed char)units[unit_idx * 0x1e0 + 0x12];
    if (kind != 6) {
        int flag = (signed char)board[x * 0x33 + y + 0xd];
        if (flag != 0)
            return 0;
    }
    if (occ == -1)
        return 1;
    if (occ == unit_idx)
        return 1;
    if (occ == 0x7f)
        return 0;
    /* occ en [-128,-2] (objeto solido idx|0x80): el original lee
     * units[negativo] fuera del pool (basura); en el port esa zona es
     * guardia a cero -> tipo 0 != 2 -> cae al resultado de strict.
     * Pendiente: localizar el writer de ocupantes con bit7. */
    if ((short)*(short *)(units + occ * 0x1e0 + 0xa6) == 2)
        return 0;
    return strict != 0;
}

/* setUnitObjPosition @0x58d94. */
void unitpool_set_unit_obj_position(unsigned char *unit, int x, int y)
{
    *(short *)(unit + 0x92) = unitpool_c_otp(x);
    *(short *)(unit + 0x94) = unitpool_c_otp(y);
}

/* setUnitMapObjPosition @0x235d0. */
int unitpool_set_unit_map_obj_position(const UnitPoolEnv *env, int x, int y,
                                       unsigned char idx, unsigned char force)
{
    unsigned char *board = env->field_map;
    if (x < (signed char)board[0x5155] && y < (signed char)board[0x5156] &&
        (force != 0 ||
         (signed char)board[x * 0x33 + y + 0x4728 + 4] == -1)) {
        board[x * 0x33 + y + 0x4728 + 4] = idx;
        return 1;
    }
    return 0;
}

/* dropUnit @0x238cc: coloca la unidad en (x,y) o en la primera celda libre
 * de la espiral (borde superior izq->der, borde izquierdo arr->abajo,
 * borde inferior izq->der, borde derecho arr->abajo), radios 1..4. */
int unitpool_drop_unit(const UnitPoolEnv *env, unsigned int x, unsigned int y,
                       int unit_idx, unsigned char set_status)
{
    unsigned char *unit = env->units + (unsigned)unit_idx * 0x1e0;
    if (set_status)
        unit_set_status((UnitStat *)unit, 0, env->status_hooks,
                        env->pause_byte);
    if (unitpool_check_position_move_o(env, (int)(x & 0xffff),
                                       (int)(y & 0xffff), unit_idx, 0)) {
        unitpool_set_unit_obj_position(unit, (int)(short)(x & 0xffff),
                                       (int)(short)(y & 0xffff));
        unitpool_set_unit_map_obj_position(env, (int)(short)(x & 0xffff),
                                           (int)(short)(y & 0xffff),
                                           (unsigned char)unit_idx, 0);
        return 1;
    }
    unsigned int x16 = x & 0xffff;
    unsigned int y16 = y & 0xffff;
    for (unsigned int r = 1; r != 5; r++) {
        unsigned int left = (x16 - r) & 0xffff;
        unsigned int top = (y16 - r) & 0xffff;
        int right = (int)(short)((r + x16) & 0xffff);
        int bottom = (int)(short)((r + y16) & 0xffff);
        int k;
        unsigned int cx, cy;
        for (k = 0, cx = left; (int)(short)cx <= right;
             k++, cx = (cx + 1) & 0xffff) {
            int cand_x = k + (int)(short)left;
            if (unitpool_check_position_move_o(env, cand_x, (int)(short)top,
                                               unit_idx, 0)) {
                unitpool_set_unit_obj_position(unit, (int)(short)cx,
                                               (int)(short)top);
                unitpool_set_unit_map_obj_position(env, (int)(short)cx,
                                                   (int)(short)top,
                                                   (unsigned char)unit_idx, 0);
                return 1;
            }
        }
        for (k = 0, cy = top; (int)(short)cy <= bottom;
             k++, cy = (cy + 1) & 0xffff) {
            int cand_y = k + (int)(short)top;
            if (unitpool_check_position_move_o(env, (int)(short)left, cand_y,
                                               unit_idx, 0)) {
                unitpool_set_unit_obj_position(unit, (int)(short)left,
                                               (int)(short)cy);
                unitpool_set_unit_map_obj_position(env, (int)(short)left,
                                                   (int)(short)cy,
                                                   (unsigned char)unit_idx, 0);
                return 1;
            }
        }
        for (k = 0, cx = left; (int)(short)cx <= right;
             k++, cx = (cx + 1) & 0xffff) {
            int cand_x = k + (int)(short)left;
            if (unitpool_check_position_move_o(env, cand_x, bottom, unit_idx,
                                               0)) {
                unitpool_set_unit_obj_position(unit, (int)(short)cx, bottom);
                unitpool_set_unit_map_obj_position(env, (int)(short)cx, bottom,
                                                   (unsigned char)unit_idx, 0);
                return 1;
            }
        }
        for (k = 0, cy = top; (int)(short)cy <= bottom;
             k++, cy = (cy + 1) & 0xffff) {
            int cand_y = k + (int)(short)top;
            if (unitpool_check_position_move_o(env, right, cand_y, unit_idx,
                                               0)) {
                unitpool_set_unit_obj_position(unit, right, (int)(short)cy);
                unitpool_set_unit_map_obj_position(env, right, (int)(short)cy,
                                                   (unsigned char)unit_idx, 0);
                return 1;
            }
        }
    }
    return 0;
}

/* spawnMonster @0x4926c. El cap se compara contra el conteo de monstruos
 * INICIAL (el original no lo re-cuenta tras cada spawn). */
void unitpool_spawn_monster(const UnitPoolEnv *env, unsigned char *event_unit,
                            int monster_id, int count)
{
    int monster_count = 0;
    int n = (signed char)env->unit_counts[1];
    const unsigned int *elist = (const unsigned int *)(env->unit_index + 0xa0);
    for (int i = 0; i < n; i++)
        if ((env->units + elist[i] * 0x1e0)[0xd9] != 0)
            monster_count++;
    for (int spawned = 0; spawned < count; spawned++) {
        if ((int)(signed char)(*env->max_enemy_spawn) <= monster_count)
            return;
        unsigned char *u = unitpool_add_new_unit(env, monster_id, 1);
        int tx = unitpool_c_pto((int)*(short *)(event_unit + 0x92));
        int ty = unitpool_c_pto((int)*(short *)(event_unit + 0x94));
        unitpool_drop_unit(env, (unsigned)tx, (unsigned)ty, (int)u[0], 1);
        unit_set_status((UnitStat *)u, 10, env->status_hooks,
                        env->pause_byte);
        u[0xd9] = 1;
    }
}

/* removeUnitPosition @0x33598 (compartido por deleteUnit/deleteGroupUnit
 * y por updateUnitMovingForward, skill.c). */
void unitpool_remove_unit_position(const UnitPoolEnv *env, int tx, int ty,
                                   int idx)
{
    unsigned char *board = env->field_map;
    if (tx < 0 || ty < 0 || tx >= (signed char)board[0x5155] ||
        ty >= (signed char)board[0x5156])
        return;
    unsigned char *cell = board + tx * 0x33 + ty + 0x4728 + 4;
    if (*cell == (unsigned char)idx)
        *cell = 0xff;
}

/* deleteUnit @0x5911c. */
void unitpool_delete_unit(const UnitPoolEnv *env, int type, int idx)
{
    if (type < 0 || type > 1)
        return;
    int count = (signed char)env->unit_counts[type];
    unsigned int *list = (unsigned int *)(env->unit_index + type * 0xa0);
    int found = -1;
    for (int i = 0; i < count; i++) {
        unsigned char *u = env->units + (size_t)list[i] * 0x1e0;
        if (u[0] == idx) {
            found = i;
            break;
        }
    }
    if (found < 0)
        return;
    unsigned char *u = env->units + (size_t)list[found] * 0x1e0;
    unitpool_remove_unit_position(env, (int)*(short *)(u + 0x92) / 0x12,
                                  (int)*(short *)(u + 0x94) / 0x12, u[0]);
    u[0xd8] = 0;
    for (int i = found; i < count - 1; i++)
        list[i] = list[i + 1];
    env->unit_counts[type] = (unsigned char)(count - 1);
}

/* deleteGroupUnit @0x59088. */
void unitpool_delete_group_unit(const UnitPoolEnv *env, int type,
                                int monster_id)
{
    if (type < 0 || type > 1)
        return;
    int count = (signed char)env->unit_counts[type];
    unsigned int *list = (unsigned int *)(env->unit_index + type * 0xa0);
    for (int i = 0; i < count; ) {
        unsigned char *u = env->units + (size_t)list[i] * 0x1e0;
        if (*(short *)(u + 2) != (short)monster_id) {
            i++;
            continue;
        }
        unitpool_remove_unit_position(env, (int)*(short *)(u + 0x92) / 0x12,
                                      (int)*(short *)(u + 0x94) / 0x12, u[0]);
        u[0xd8] = 0;
        for (int j = i; j < count - 1; j++)
            list[j] = list[j + 1];
        count--;
        env->unit_counts[type] = (unsigned char)count;
    }
}

/* resetOurUnitStat @0x5ad1a (dynsym 0x5ad1b, 402 B, fin 0x5aeac):
 * resets + formulas de stats del lider al respawnear (spawnMyUnit
 * 0x5b898, bl @0x5b992, arg1 = getBladeDataValue(id 9) @0x5b98a).
 * Determinista: las 6 blx 0x6e9b8 son __aeabi_idiv (division con
 * signo, truncado hacia cero) y el bl 0x6e990 @0x5ada6 es el
 * trampolin __gnu_thumb1_case_uqi (switch, tabla 0x5adaa bytes
 * 02 06 0d 13 -> casos 0..3 en 0x5adae/b6/c4/d0), no llamadas.
 * Trazado fino: [sp,#0xc] se reutiliza (b @0x5adfc, arg1+2
 * @0x5ae20) y el divisor del 2o cociente grande es h1+5 (r1 en
 * 0x5ae32), no 40. Los clamps 0x5ae94-0x5aea6 corren SIEMPRE
 * (tambien en el path de gate fallido, b @0x5ad2e). */
void unitpool_reset_our_unit_stat(unsigned char *u, int arg1)
{
    if ((short)*(unsigned short *)(u + 0xa6) == 0) {
        u[0xda] = 0;
        u[0xdb] = 0;
        *(int *)(u + 0x20) = 10;
        *(int *)(u + 0x28) = 10;
        for (int off = 0x34; off <= 0x40; off += 4)
            *(int *)(u + off) = 1;
        for (int off = 0x44; off <= 0x60; off += 4)
            *(int *)(u + off) = 0;
        *(short *)(u + 0x64) = 0;
        *(short *)(u + 0x66) = 0;
        *(short *)(u + 0x68) = 0;
        *(short *)(u + 0x6a) = 0;
        *(short *)(u + 0x70) = 1;
        *(short *)(u + 0x78) = 1;
        *(short *)(u + 0x7a) = 1;
        *(short *)(u + 0x7c) = 1;
        *(short *)(u + 0x7e) = 0;
        *(short *)(u + 0x80) = 0;
        *(short *)(u + 0x90) = (short)arg1;
        int r6 = 0, r7 = 0, sp4 = 0, sp8 = 0;
        int c = (signed char)u[0x82] - 1;
        if (c > 3) {
            r6 = 0;
            r7 = 0;
        } else {
            switch (c) {
            case 0:
                *(short *)(u + 0x68) = 0x12c;
                r7 = arg1;
                r6 = 0;
                break;
            case 1:
                *(short *)(u + 0x6a) = 0x12c;
                r7 = 0;
                r6 = arg1;
                break;
            case 2:
                *(short *)(u + 0x66) = 0x12c;
                r6 = 0;
                sp4 = arg1;
                r7 = 0;
                break;
            default:
                *(short *)(u + 0x64) = 0x12c;
                r6 = 0;
                sp8 = arg1;
                r7 = 0;
                break;
            }
        }
        int b = 3 * arg1 + 0x14 + 0x1b * arg1 / 10;
        int v1 = b - (short)(arg1 / 10) - 10;
        *(int *)(u + 0x20) = v1;
        *(int *)(u + 0x1c) = v1;
        int h1 = 3 * arg1 / 0x28;
        int t = (0x19 * arg1 + 0x32) * (arg1 + 2) / 10 + 0x64;
        int h2 = t / (h1 + 5);
        int v2 = ((0x12 * arg1 + 0x24) * (arg1 + 2) / 10 + 0x64) / 0x28;
        int s = h2 + v2 - arg1 - 3;
        *(int *)(u + 0x38) = h2 + v2;
        *(int *)(u + 0x40) = h2 + v2;
        *(int *)(u + 0x3c) = s;
        *(int *)(u + 0x34) = s;
        *(short *)(u + 0x70) = 0;
        *(short *)(u + 0x78) = 0x50;
        *(short *)(u + 0x7c) = 5;
        *(short *)(u + 0x7e) = 0x64;
        int k = s / 0x64;
        *(int *)(u + 0x44) = sp8 * k;
        *(int *)(u + 0x48) = sp4 * k;
        *(int *)(u + 0x4c) = r7 * k;
        *(int *)(u + 0x50) = r6 * k;
    }
    if (*(int *)(u + 0x1c) > *(int *)(u + 0x20))
        *(int *)(u + 0x1c) = *(int *)(u + 0x20);
    if (*(int *)(u + 0x24) > *(int *)(u + 0x28))
        *(int *)(u + 0x24) = *(int *)(u + 0x28);
}

/* spawnMyUnit @0x5b898 (508 B, fin 0x5ba72): ver contract_unidades §4 y
 * el detalle insn-a-insn en unitpool.h. Los ptr entries del pool guardan
 * INDICE de unidad (convencion host 64-bit, ver unitpool_add_new_unit).
 * Ojo 1:1: el barrido de la fase 1 usa el byte counts[0] leido UNA vez
 * (r4 @0x5b908) — no relee counts tras cada deleteUnit (los slots pueden
 * quedar stale en el asm y el port replica exactamente ese acceso). */
void unitpool_spawn_my_unit(const SpawnMyUnitEnv *env)
{
    const UnitPoolEnv *pool = env->pool;
    int sb = (signed char)*env->select_blade;               /* 0x5b8a8-b0 */
    if (sb < 0)                                             /* b 0x5ba70 */
        return;
    if ((short)*env->cool_time > 0)                         /* 0x5b8bc-c4 */
        return;
    const unsigned char *srow = env->summon_tbl + sb * 0xa; /* 0x5b8ca-d0 */
    int mid = (int)(unsigned short)(srow[2] | (srow[3] << 8));
    int cost = env->blade_data_value(env->blade, sb, 8); /* [sp,#0x14] */
    int count = (int)(unsigned char)
        env->blade_data_value(env->blade, sb, 1);      /* [sp,#0x10] u8 */
    int b9 = env->blade_data_value(env->blade, sb, 9); /* [sp,#0x20] */
    unsigned char *lider = pool->units +
        (size_t)*(unsigned int *)pool->unit_index * 0x1e0;  /* r5 @0x5b8aa */
    if ((int)*(int *)(lider + 0x24) < cost)                 /* 0x5b8f6-900 */
        return;
    int n0 = pool->unit_counts[0];                          /* r4 @0x5b908 */
    for (int k = n0 - 1; k >= 1; k--) {                     /* 0x5b916-0x5b95e */
        unsigned int idx =
            *(unsigned int *)(pool->unit_index + (size_t)k * 4);
        unsigned char *u = pool->units + (size_t)idx * 0x1e0;
        int px = (short)*(unsigned short *)(u + 0x92);      /* ldrsh 0x5b92c */
        int py = (short)(*(unsigned short *)(u + 0x94) + 0x28);
        env->set_damage_print(env->dp_ud, 8, px, py, 8);    /* bl 0x466c0 */
        unitpool_delete_unit(pool, 0, (signed char)u[0]);   /* bl 0x4911c */
    }
    *(int *)(lider + 0x24) -= cost;                         /* 0x5b960-6a */
    for (int i = 0; (signed char)i < (signed char)count; i++) {
        unsigned char *u = unitpool_add_new_unit(pool, (short)mid, 0);
        if (!u)                                             /* 0x5b986-8 */
            continue;
        unitpool_reset_our_unit_stat(u, (short)b9);         /* 0x5b992 */
        int tx = unitpool_c_pto((short)
            *(unsigned short *)(lider + 0x92));             /* 0x5b99e */
        int ty = unitpool_c_pto((short)
            *(unsigned short *)(lider + 0x94));             /* 0x5b9ac */
        unitpool_drop_unit(pool, (unsigned)tx, (unsigned)ty,
                           (signed char)u[0], 0);           /* 0x5b9c0 */
        env->set_unit_status(u, 0);                         /* 0x5b9c8 */
        env->particle_create((short)*(unsigned short *)(u + 0x92),
                             (short)*(unsigned short *)(u + 0x94),
                             1, 0, 0);                      /* 0x5b9de */
        int v = env->blade_data_value(env->blade, sb, 5); /* 0x5b9e8 */
        *(int *)(u + 0x20) = v;
        *(int *)(u + 0x1c) = v;
        v = env->blade_data_value(env->blade, sb, 3);  /* 0x5b9f6 */
        *(int *)(u + 0x40) = v;
        *(int *)(u + 0x38) = v;
        u[0x83] = (unsigned char)
            env->blade_data_value(env->blade, sb, 7);  /* 0x5ba04-0c */
        v = env->blade_data_value(env->blade, sb, 4);  /* 0x5ba14 */
        *(short *)(u + 0x70) = (short)v;                    /* 0x5ba1c */
        v = env->blade_data_value(env->blade, sb, 6);  /* 0x5ba24 */
        *(int *)(u + 0x18) = v;                             /* 0x5ba2a */
        *(int *)(u + 0x14) = v * v;                         /* 0x5ba2c-2e */
        v = env->blade_data_value(env->blade, sb, 0);  /* 0x5ba36 */
        *(short *)(u + 0x1d8) = (short)v;                   /* 0x5ba42 */
        *(short *)(u + 0x1da) = (short)v;                   /* 0x5ba48 */
    }
    *env->cool_time_total = 0x12c;                          /* 0x5ba6c */
    *env->cool_time = 0x12c;                                /* 0x5ba6e */
}

/* ---- cluster unidades en campo (contract_combate §12, u162;
 * u-BM5.85) ----
 * Anchors verificados con words crudos: 0x47092 + 0x32432 = 0x794c4
 * (unitIndexCount) y 0x4709e + 0x3227a = 0x79318 (unitIndex) en
 * checkAndRemoveWarUnitToTarget; 0x49344 + 0x2ffd4 = 0x79318 y
 * 0x49348 + 0x3017c = 0x794c4 en destroyMonster. clearUnitPosition
 * no usa GOT: offsets directos filas +0x5155, cols +0x5156, buffer
 * +0x472c (lit @0x23664), avance 0x33/fila. */

/* checkAndRemoveWarUnitToTarget @0x47088: devuelve al pool las
 * unidades de guerra de la lista tipo 1 (unitIndex + 0xa0) y pone el
 * contador a 0. En el host los slots guardan indices (u[0]). */
void unitpool_check_and_remove_war_unit_to_target(const UnitPoolEnv *env)
{
    const unsigned int *list = (const unsigned int *)
                               (env->unit_index + 0xa0);
    int i;
    int n = (int)(signed char)env->unit_counts[1];  /* ldrsb @0x470aa */

    for (i = 0; i < n; i++)
        env->return_unit_to_pool(env->units +
                                 (size_t)list[i] * 0x1e0);
                                                       /* bl 0x46d64 */
    env->unit_counts[1] = 0;                           /* strb @0x470b2 */
}

/* clearUnitPosition @0x23624: libera el tablero de ocupacion
 * (board[0x472c + 0x33*i + j] = 0xff). QUIRK confirmado con capstone:
 * el bucle exterior corre DOS veces (r2 = 2, segunda pasada identica
 * sobre el mismo buffer, el contrato dudo de r2dec); las filas se
 * leen UNA vez (ip @0x2362c) y las columnas por fila (@0x2364c). */
void unitpool_clear_unit_position(const UnitPoolEnv *env)
{
    unsigned char *board = env->field_map;
    int rows = (int)(signed char)board[0x5155];    /* ldrsb @0x2362a */
    int pass = 2;                                  /* movs r2,#2 */
    int i;

    for (;;) {
        for (i = 0; i < rows; i++) {
            unsigned char *row = board + 0x472c + i * 0x33;
            int cols = (int)(signed char)board[0x5156];
            int j;

            for (j = 0; j < cols; j++)
                row[j] = 0xff;                     /* strb @0x2363c */
        }
        if (--pass == 0)                           /* subs r2 @0x23652 */
            break;
    }
}

/* closeUnitBetweenO @0x47b22 y closeUnitBetweenUP @0x47cd0: cuerpos
 * identicos byte a byte (duplicado/alias historico); port como una
 * sola implementacion con dos simbolos. 1 si radio^2 >= distancia^2
 * (truco adcs: carry de cmp d1,d2 + bits de signo). */
static int unitpool_close_unit_between_impl(const unsigned char *unit,
                                            int x, int y, int radio)
{
    int dx = (int)*(const short *)(unit + 0x92) - x;
    int dy = (int)*(const short *)(unit + 0x94) - y;
    int d2 = dx * dx + dy * dy;                    /* muls @0x47b36/3c */
    int d1 = radio * radio;                        /* muls @0x47b42 */
    int r = (d2 >> 31) + (d1 >> 31);               /* lsrs/asrs #0x1f */

    if ((unsigned)d1 >= (unsigned)d2)              /* cmp+adcs @0x47b48 */
        r += 1;
    return (int)(unsigned char)r;                  /* lsls/lsrs #0x18 */
}

int unitpool_close_unit_between_o(const unsigned char *unit, int x,
                                  int y, int radio)
{
    return unitpool_close_unit_between_impl(unit, x, y, radio);
}

int unitpool_close_unit_between_up(const unsigned char *unit, int x,
                                   int y, int radio)
{
    return unitpool_close_unit_between_impl(unit, x, y, radio);
}

/* destroyMonster @0x49338: marca las unidades de la lista tipo 1
 * (entradas 1..count-1, lectura post-incremento desde unitIndex+0xa4)
 * con estado 4. arg1 sin uso en el binario (QUIRK confirmado: r0 no
 * se toca). */
void unitpool_destroy_monster(const UnitPoolEnv *env, int arg1)
{
    const unsigned int *list = (const unsigned int *)
                               (env->unit_index + 0xa4);
    int i;
    int n = (int)(signed char)env->unit_counts[1];  /* ldrsb @0x4935c */

    (void)arg1;
    for (i = 1; i < n; i++)
        unit_set_status((UnitStat *)(env->units +
                        (size_t)list[i - 1] * 0x1e0), 4,
                        env->status_hooks, env->pause_byte);
                                                       /* bl 0x58df0 */
}
