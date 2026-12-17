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

/* setNewUnitAndItem @0x4d76c (contract_unidades §8, u527): traza completa
 * en unitpool.h. Los hooks reproducen las llamadas del ASM en el mismo
 * orden y con los mismos argumentos; los retornos ignorados en el
 * original (putItemToInven, wearItem, freeMyShield, shareLoadData) se
 * ignoran aqui tambien. */
static void snuai_wear_rec(const SetNewUnitAndItemEnv *env,
                           unsigned char *hero, int cls, int off, int slot)
{
    const unsigned char *rec =
        env->class_base_item + cls * 0xe + off;      /* muls/lsls @0x4d824 */
    int id = (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8));
    int idx;

    env->put_item_to_inven(id, 1, 0);                /* bl 0x65178 */
    idx = env->search_item_idx(env->main_item_inven,
                               (signed char)env->main_inven_max_size[0],
                               id);                  /* bl 0x62784 */
    env->wear_item(hero, idx, slot);                 /* bl 0x5fa70 */
}

void unitpool_set_new_unit_and_item(const SetNewUnitAndItemEnv *env)
{
    unsigned char *hero = unitpool_add_new_unit(env->pool, 0, 0);
                                                    /* bl 0x46df8 @0x4d772 */
    int cls;
    const unsigned char *rec;
    int off;

    *env->hero_id = *env->select_unit_id;           /* strb @0x4d78a */
    cls = (signed char)*env->hero_id;               /* lsls/asrs @0x4d78e-92 */
    rec = env->class_base_stat + cls * 0xc;         /* muls r2,r7,r2 */
    *env->hero_str1 = (unsigned short)(rec[0] | (rec[1] << 8));
                                                    /* strh @0x4d7a0 */
    *env->hero_vit1 = (unsigned short)(rec[6] | (rec[7] << 8));
                                                    /* strh @0x4d7a8 */
    *env->hero_int1 = (unsigned short)(rec[4] | (rec[5] << 8));
                                                    /* strh @0x4d7b0 */
    *env->hero_dex1 = (unsigned short)(rec[2] | (rec[3] << 8));
                                                    /* strh @0x4d7ba */
    for (off = 0; off != 0x33; off += 3) {          /* 0x4d7c6-0x4d7e4 */
        unsigned char v = env->equip_available[cls + off];
        unsigned char *dst = env->hero_equip_available + off / 3;

        if (v == 0)
            *dst = 1;                               /* @0x4d7d0-d2 */
        else if (v == 1)
            *dst = 0;                               /* @0x4d7da-dc */
    }
    {
        unsigned char v = env->equip_detail[cls];   /* ldrb @0x4d7ea */

        if (v == 0)
            env->hero_equip_detail[0] = 1;          /* @0x4d7fc-802 */
        else if (v == 1)
            env->hero_equip_detail[0] = 0;          /* @0x4d7f4-fa */
        v = env->equip_detail[cls + 3];             /* ldrb [r1,#3] */
        if (v == 0)
            env->hero_equip_detail[1] = 1;          /* @0x4d818-1e */
        else if (v == 1)
            env->hero_equip_detail[1] = 0;          /* @0x4d810-16 */
    }
    snuai_wear_rec(env, hero, cls, 0, 3);           /* sin gate @0x4d82e */
    if ((short)((unsigned)env->class_base_item[cls * 0xe + 4] |
                ((unsigned)env->class_base_item[cls * 0xe + 5] << 8)) >= 0)
        snuai_wear_rec(env, hero, cls, 4, 6);       /* armor @0x4d868-96 */
    env->free_my_shield(hero);                      /* bl 0x59084 @0x4d89c */
    if ((short)((unsigned)env->class_base_item[cls * 0xe + 2] |
                ((unsigned)env->class_base_item[cls * 0xe + 3] << 8)) >= 0)
        snuai_wear_rec(env, hero, cls, 2, 4);       /* shield @0x4d8ac-da */
    if ((short)((unsigned)env->class_base_item[cls * 0xe + 6] |
                ((unsigned)env->class_base_item[cls * 0xe + 7] << 8)) >= 0)
        snuai_wear_rec(env, hero, cls, 6, 1);       /* helmet @0x4d8ea-18 */
    env->reset_my_stat(hero);                       /* bl 0x5d174 @0x4d91e */
    *(int *)(hero + 0x1c) = *(int *)(hero + 0x20);  /* 0x4d922-24 */
    *(int *)(hero + 0x24) = *(int *)(hero + 0x28);  /* 0x4d926-28 */
    env->set_hero_start_pos(env->pool, env->next_field_map);
                                                    /* bl 0x58db4 @0x4d92a (u530) */
    env->init_ranking_score(
        (signed char)env->current_save_pos[0]);     /* bl 0x1dce8 @0x4d936 */
    env->load_gem_data_from_file();                 /* bl 0x4d510 @0x4d93a */
    (void)env->share_load_data();                   /* bl 0x4d668 @0x4d93e */
    env->init_unit_all_buff_info(hero);             /* bl 0x569a0 @0x4d944 */
    *env->cut_scene_alpha = 1;                      /* strb @0x4d94e */
    *env->cut_scene_color = 0;                      /* str @0x4d956 */
    *env->cut_scene_alpha_value = 0xff;             /* strh @0x4d95e */
}

/* newGameUnit @0x58c80 (contract_unidades §3, u529): traza completa en
 * unitpool.h. El store de 0xa en +0x8c es WORD en el asm (str), no
 * byte. */
void unitpool_new_game_unit(unsigned char *u, int type,
                            unsigned char *combo_count)
{
    *(int *)(u + 0x14) = 1;                         /* 0x58c8a */
    *(int *)(u + 0x18) = 1;                         /* 0x58c8c */
    *(int *)(u + 0x1c) = 1;                         /* 0x58c8e */
    *(int *)(u + 0x20) = 1;                         /* 0x58c90 */
    *(int *)(u + 0x24) = 1;                         /* 0x58c92 */
    *(int *)(u + 0x28) = 1;                         /* 0x58c94 */
    u[0x11] = 0;                                    /* strb @0x58c96 */
    u[0x2c] = 1;                                    /* 0x58c9a */
    u[0x2d] = 1;                                    /* 0x58c9c */
    u[0x2e] = 0;                                    /* 0x58c9e */
    u[0x83] = 9;                                    /* 0x58ca2 */
    *(int *)(u + 0x88) = 0;                         /* str @0x58ca8 */
    *(int *)(u + 0x8c) = 0xa;                       /* str WORD @0x58caa */
    u[0x96] = 0;                                    /* 0x58cac */
    u[0x97] = 0;                                    /* 0x58cae */
    u[0xc8] = 0xff;                                 /* 0x58cb4 */
    *combo_count = 0;                               /* strb @0x58cbc */
    u[0] = (unsigned char)type;                     /* strb @0x58cbe */
    *(short *)(u + 0x90) = 1;                       /* strh @0x58cc4 */
    *(int *)(u + 0xc0) = 0;                         /* 0x58ccc */
    *(int *)(u + 0xc4) = 0;                         /* 0x58cce */
}

/* setHeroStartPos @0x58db4 (contract_unidades §3, u530): verificado
 * insn a insn contra tools/fase0_dis.py 0x58db4 0x58de8. */
void unitpool_set_hero_start_pos(const UnitPoolEnv *pool,
                                 short *next_field_map)
{
    unsigned char *hero = pool->units +
        (size_t)*(unsigned int *)pool->unit_index * 0x1e0;
                                                    /* ldr [GOT 0x79318] @0x58dbc-be */
    *(short *)(hero + 0x92) = 0x120;                /* strh @0x58dc4 */
    *(short *)(hero + 0x94) = 0x1c2;                /* strh @0x58dca */
    hero[0x97] = 4;                                 /* strb @0x58dd0 */
    *next_field_map = 1;                            /* strh @0x58dda */
}

/* loadFieldEnemy @0x47ab8 (contract_unidades §3, u531): verificado
 * insn a insn contra tools/fase0_dis.py 0x47ab8 0x47b00. */
void unitpool_load_field_enemy(unsigned char *board)
{
    int i;

    for (i = 0; i != 0x12c; i += 0xa)               /* 0x47abc-ce */
        *(short *)(board + 0x523e + i) = 0;         /* strh @0x47aca */
}

/* setAllUnitPosition @0x474a0 (contract_unidades §3, u531): verificado
 * insn a insn contra tools/fase0_dis.py 0x474a0 0x475d4. En el port,
 * cada entrada de unit_index es el indice del record x0x1e0 sobre
 * units (patron de delete_group_unit). */
void unitpool_set_all_unit_position(const SetAllUnitPositionEnv *env)
{
    const UnitPoolEnv *pool = env->pool;
    unsigned char *board = env->board;
    unsigned int *list = (unsigned int *)pool->unit_index;
    unsigned char *hero = pool->units + (size_t)list[0] * 0x1e0;
    int i;
    int x;
    int y;

    for (i = 0; i < (signed char)pool->unit_counts[2]; i++) {
                                                    /* ldrsb @0x474fa */
        unsigned char *rec = pool->units +
            (size_t)list[0x50 + i] * 0x1e0;         /* r5 = r4+0x140 @0x474b6 */

        unitpool_set_unit_map_obj_position(pool,
            unitpool_c_pto((int)*(short *)(rec + 0x92)),
            unitpool_c_pto((int)*(short *)(rec + 0x94)),
            (unsigned char)(signed char)rec[0], 1); /* bl 0x235d0 @0x474ee */
    }
    for (i = 0; i < (signed char)pool->unit_counts[1]; i++) {
                                                    /* ldrsb @0x47546 */
        unsigned char *rec = pool->units +
            (size_t)list[0x28 + i] * 0x1e0;         /* r5 = r4+0xa0 @0x47506 */

        unitpool_set_unit_map_obj_position(pool,
            unitpool_c_pto((int)*(short *)(rec + 0x92)),
            unitpool_c_pto((int)*(short *)(rec + 0x94)),
            (unsigned char)(signed char)rec[0], 1); /* bl 0x235d0 @0x4753e */
    }
    env->check_gate_pos(hero);                      /* bl 0x47364 @0x4754e */
    if (*(short *)(hero + 0x92) >= 0) {             /* ldrsh/cmp @0x4755a-c */
        x = unitpool_c_pto((int)*(short *)(hero + 0x92));
        y = unitpool_c_pto((int)*(short *)(hero + 0x94));
    } else {
        x = (signed char)board[0x5155] >> 1;        /* ldrsb/asrs @0x4758c-92 */
        y = (signed char)board[0x5156] >> 1;        /* ldrsb/asrs @0x4758e-9a */
    }
    unitpool_drop_unit(pool, (unsigned)x, (unsigned)y,
                       (int)(signed char)hero[0], 1);
                                                    /* bl 0x238cc @0x4759e */
    env->put_event(board, 2, 0,
                   unitpool_c_pto((int)*(short *)(hero + 0x92)),
                   unitpool_c_pto((int)*(short *)(hero + 0x94)));
                                                    /* bl 0x245dc @0x475c6 */
}

/* clearFieldAllUnit @0x47a54 (contract_unidades §3, u532): verificado
 * insn a insn contra tools/fase0_dis.py 0x47a54 0x47ab8. La semantica
 * del contrato estaba invertida (ver unitpool.h). */
void unitpool_clear_field_all_unit(int mode, const UnitPoolEnv *pool,
                                   void (*return_unit_to_pool)(
                                       unsigned char *rec))
{
    unsigned int *list = (unsigned int *)pool->unit_index;
    int flag = mode >= 1;                           /* subs/sbcs @0x47a58-5a */
    int g;

    for (g = 0; g != 3; g++) {
        int j;
        int count;

        if (g == 0 && flag == 0)                    /* 0x47a66-74 */
            continue;
        count = (signed char)pool->unit_counts[g];  /* ldrsb @0x47a8e */
        for (j = 0; j < count; j++) {
            unsigned char *rec = pool->units +
                (size_t)list[g * 0x28 + j] * 0x1e0; /* ldr [r4,r3] @0x47a76-8 */

            return_unit_to_pool(rec);               /* bl 0x46d64 @0x47a7a */
        }
        pool->unit_counts[g] = 0;                   /* strb @0x47a96 */
    }
    *(unsigned int *)pool->spawn_unit_out = 0;      /* str @0x47aa8 */
}

/* removeUnitFromGroup @0x47d78 (contract_unidades §2, u533): verificado
 * insn a insn contra tools/fase0_dis.py 0x47d78 0x47dd4. */
void unitpool_remove_unit_from_group(const UnitPoolEnv *pool, int group,
                                     int slot, int do_return_unit,
                                     void (*return_unit_to_pool)(
                                         unsigned char *rec))
{
    unsigned int *list = (unsigned int *)pool->unit_index;
    unsigned int count;
    int j;

    if (do_return_unit != 0) {                      /* cmp/beq @0x47d82-4 */
        unsigned char *rec = pool->units +
            (size_t)list[group * 0x28 + slot] * 0x1e0;

        return_unit_to_pool(rec);                   /* bl 0x46d64 @0x47d94 */
    }
    count = pool->unit_counts[group];               /* ldrb @0x47da4 */
    for (j = slot + 1; j < (signed char)count; j++) {
                                                    /* 0x47dc0-c8 */
        list[group * 0x28 + j - 1] = list[group * 0x28 + j];
                                                    /* str @0x47dbe */
    }
    pool->unit_counts[group] = (unsigned char)(count - 1);
                                                    /* strb ip-1 @0x47dce */
}

/* searchUnit @0x491e4 (contract_unidades §2, u536): verificado insn a
 * insn contra tools/fase0_dis.py 0x491e4 0x4921c. */
unsigned char *unitpool_search_unit(const UnitPoolEnv *env, int type)
{
    unsigned char *base = env->units;               /* directPoint 0x7935c */
    int i;

    for (i = 0; i != 0x28; i++) {                   /* 0x491f0-0x49216 */
        unsigned char *rec = base + i * 0x1e0;
        short t = *(short *)(rec + 2);              /* ldrh @0x491f0 */

        if ((int)t <= 0xe)                          /* cmp/bgt @0x491f6-fa */
            t = 0;
        if ((int)t == type)                         /* cmp r4,r0 @0x49200 */
            return rec;                             /* base + i*0x1e0 */
    }
    return 0;                                       /* movs r0,#0 @0x49218 */
}

/* searchUnitByPos @0x49220 (contract_unidades §2, u536): verificado
 * insn a insn contra tools/fase0_dis.py 0x49220 0x49266. */
unsigned char *unitpool_search_unit_by_pos(const UnitPoolEnv *env,
                                           int x, int y)
{
    unsigned char *base = env->units;
    int i;

    for (i = 0; i != 0x28; i++) {                   /* 0x49234-52 */
        unsigned char *rec = base + i * 0x1e0;

        if (unitpool_c_pto((int)*(short *)(rec + 0x92)) == x &&
            unitpool_c_pto((int)*(short *)(rec + 0x94)) == y)
            return rec;                             /* 0x4925a-62 */
    }
    return 0;                                       /* 0x49256 */
}

/* setGameReadyStatus @0x479e0 (contract_unidades §2, u536): verificado
 * insn a insn contra tools/fase0_dis.py 0x479e0 0x479f2. */
void unitpool_set_game_ready_status(const UnitPoolEnv *env, int v)
{
    *env->gplay_ready_status = (unsigned char)v;    /* strb @0x479e6 */
}

/* checkAndRemoveWarUnitToTarget @0x47088 (u540; contract_combate §12.1,
 * verificado insn a insn contra tools/fase0_dis.py 0x47088 0x470b8). */
void unitpool_check_and_remove_war_unit_to_target(
    const UnitPoolEnv *pool,
    void (*return_unit_to_pool)(unsigned char *rec))
{
    unsigned int *list = (unsigned int *)pool->unit_index;
    int count = (signed char)pool->unit_counts[1];  /* ldrsb [r4,#1] @0x470aa */
    int i;

    for (i = 0; i < count; i++) {
        unsigned char *rec = pool->units +
            (size_t)list[0x28 + i] * 0x1e0;         /* +0xa0, ldr @0x470a2 */

        return_unit_to_pool(rec);                   /* bl 0x46d64 @0x470a4 */
    }
    pool->unit_counts[1] = 0;                       /* strb @0x470b2 */
}

/* destroyMonster @0x49338 (u540; contract_combate §12.5, verificado insn
 * a insn contra tools/fase0_dis.py 0x49338 0x49368). */
void unitpool_destroy_monster(const UnitPoolEnv *pool,
                              void (*set_unit_status)(unsigned char *u,
                                                      int st))
{
    unsigned int *list = (unsigned int *)pool->unit_index;
    int count = (signed char)pool->unit_counts[1];  /* ldrsb [r4,#1] @0x4935c */
    int i;

    for (i = 1; (signed char)(i & 0xff) < count; i = (i + 1) & 0xff) {
                                                    /* r5 u8 wrap @0x49356-8 */
        unsigned char *rec = pool->units +
            (size_t)list[0x28 + i] * 0x1e0;         /* ldm r6! @0x4934c */

        set_unit_status(rec, 4);                    /* bl 0x58df0 @0x49350 */
    }
}

/* checkAndRemoveWarUnitToTarget @0x47088: devuelve al pool las
 * unidades de guerra de la lista tipo 1 (unitIndex + 0xa0) y pone el
 * contador a 0. En el host los slots guardan indices (u[0]). */
void unitpool_check_and_remove_war_unit_to_target_env(const UnitPoolEnv *env)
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
void unitpool_destroy_monster_env(const UnitPoolEnv *env, int arg1)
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
