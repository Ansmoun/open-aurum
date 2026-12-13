#include "enemyai.h"
#include <stdio.h>
#include <stdlib.h>
#include "combat.h"
#include "move.h"

#include <stddef.h>

/* ---- lectura del record (convencion de combat.c) ---- */
static int rd_s16(const unsigned char *u, int off)
{
    return (int)*(const short *)(u + off);
}
static unsigned int rd_u16(const unsigned char *u, int off)
{
    return (unsigned int)*(const unsigned short *)(u + off);
}

/* dirvec @ELF 0x7d8c0 (8 dirs x (dx,dy) i8; 0=abajo, antihorario). */
static const signed char DIRVEC[8][2] = {
    { 0, 1}, {-1, 1}, {-1, 0}, {-1,-1}, { 0,-1}, { 1,-1}, { 1, 0}, { 1, 1}
};

/* getTargetDirection1 @0x70dd2. */
static int get_target_direction1(int dx, int dy)
{
    if (dx == 0) return (dy < 0) ? 4 : 0;
    if (dx < 0)  return (dy > 0) ? 1 : (dy == 0 ? 2 : 3);
    return (dy > 0) ? 7 : (dy == 0 ? 6 : 5);
}

static void set_unit_direction(unsigned char *u, int dir)
{
    u[0x97] = (unsigned char)dir;
}

/* decideRunByRandomRate @0x6bb80 (ELF): UNA sola llamada getRandom(10000); el
 * resto del rate logic decide con ese valor (asm @0x6bb86, bl 0x6baf4). */
static int decide_run(EnemyAIEnv *env, int rate)
{
    if (!env->rand_less)
        return 0;
    int v = env->rand_less(10000);
    if (rate <= 0)
        return 0;
    if (rate > 100)
        return 1;
    if (100 % rate == 0)
        return v % (100 / rate) == 0;
    return v % 100 < rate;
}

static void set_status(EnemyAIEnv *env, unsigned char *u, int st)
{
    if (env->set_status)
        env->set_status(u, st);
}

/* removeUnitPosition @0x33598: limpia el ocupante del tile si coincide. */
static void remove_unit_position(const UnitPoolEnv *pool, int tx, int ty,
                                 int idx)
{
    unsigned char *board = pool->field_map;
    if (tx < 0 || ty < 0 || tx >= (signed char)board[0x5155] ||
        ty >= (signed char)board[0x5156])
        return;
    unsigned char *cell = board + tx * 0x33 + ty + 0x4728 + 4;
    if (*cell == (unsigned char)idx)
        *cell = 0xff;
}

/* moveMapP @0x6a12c (param_2 dir sin uso en el original). */
static int move_map_p(const UnitPoolEnv *pool, unsigned char *u, int sx,
                      int sy, int force)
{
    int px = *(short *)(u + 0x92), py = *(short *)(u + 0x94);
    int otx = px / 0x12, oty = py / 0x12;
    remove_unit_position(pool, otx, oty, u[0]);
    *(short *)(u + 0x92) = (short)(px + sx);
    *(short *)(u + 0x94) = (short)(py + sy);
    int ntx = (int)*(short *)(u + 0x92) / 0x12;
    int nty = (int)*(short *)(u + 0x94) / 0x12;
    unitpool_set_unit_map_obj_position(pool, ntx, nty, u[0],
                                       (unsigned char)force);
    return (oty != nty || otx != ntx);
}

/* setNewTarget @0x6a870. */
static void set_new_target(unsigned char *u, int mode, int x, int y, int dir)
{
    if (mode == 1) {
        if (rd_s16(u, 0xa0) == 1 && rd_s16(u, 0xa2) == x)
            return;
        *(short *)(u + 0xa0) = 1;
        *(short *)(u + 0xa2) = (short)x;
    } else if (mode == 2) {
        if (rd_s16(u, 0xa0) == 2 && rd_s16(u, 0xa2) == x &&
            rd_s16(u, 0xa4) == y)
            return;
        *(short *)(u + 0xa0) = 2;
        *(short *)(u + 0xa2) = (short)x;
        *(short *)(u + 0xa4) = (short)y;
    } else if (mode == 0) {
        *(short *)(u + 0xa0) = 0;
        set_unit_direction(u, dir);
        *(short *)(u + 0xb4) = 0;
        return;
    } else {
        return;
    }
    *(short *)(u + 0xb4) = 0;
}

/* closeUnitBetweenP @0x57ae8: 1 si dist2 <= range2. */
static int close_unit_between_p(const unsigned char *a, const unsigned char *b,
                                unsigned int range2)
{
    int dx = (int)*(const short *)(a + 0x92) - (int)*(const short *)(b + 0x92);
    int dy = (int)*(const short *)(a + 0x94) - (int)*(const short *)(b + 0x94);
    return (unsigned int)(dx * dx + dy * dy) <= range2;
}

static int close_unit_between(const unsigned char *a, const unsigned char *b)
{
    int dx = (int)*(const short *)(a + 0x92) - (int)*(const short *)(b + 0x92);
    int dy = (int)*(const short *)(a + 0x94) - (int)*(const short *)(b + 0x94);
    return dx * dx + dy * dy;
}

/* Paso de la tabla dir escalado por u[0x83] (diagonal *7/10). */
static void step_of_dir(const unsigned char *u, int dir, int *sx, int *sy)
{
    int sp = (int)u[0x83];
    if (dir < 0 || dir > 7) {
        *sx = *sy = 0;
        return;
    }
    if (dir & 1) {
        *sx = sp * DIRVEC[dir][0] * 7 / 10;
        *sy = sp * DIRVEC[dir][1] * 7 / 10;
    } else {
        *sx = DIRVEC[dir][0] * sp;
        *sy = DIRVEC[dir][1] * sp;
    }
}

static int iabs(int v)
{
    return (v + (v >> 31)) ^ (v >> 31);
}

/* clamp del paso al delta restante (truco de signo del original). */
static void clamp_step(int *s, int delta)
{
    if (*s != 0 && iabs(delta) < iabs(*s))
        *s = delta;
}

static int probe(const UnitPoolEnv *pool, unsigned char *u, int px, int py)
{
    return unitpool_check_position_move_o(pool, px / 0x12, py / 0x12,
                                          u[0], 0);
}

/* getWallDirection @0x69a74: 1 = hay salida rotando +, -1 = rotando -,
 * empate 3 rondas -> decideRunByRandomRate(0x32). */
static int get_wall_direction(EnemyAIEnv *env, unsigned char *u)
{
    const UnitPoolEnv *pool = env->pool;
    int px = *(short *)(u + 0x92), py = *(short *)(u + 0x94);
    for (int k = 1; k < 4; k++) {
        int plus = (u[0x97] + k) & 7, minus = (u[0x97] - k) & 7;
        int sxp, syp, sxm, sym;
        step_of_dir(u, plus, &sxp, &syp);
        step_of_dir(u, minus, &sxm, &sym);
        int bvar = probe(pool, u, px + sxp, py + syp) &&
                   (probe(pool, u, px, py + syp) ||
                    probe(pool, u, px + sxp, py));
        int mopen = probe(pool, u, px + sxm, py + sym) &&
                    (probe(pool, u, px, py + sym) ||
                     probe(pool, u, px + sxm, py));
        if (!mopen) {
            if (bvar)
                return -1;
        } else {
            if (!bvar)
                return 1;
        }
    }
    return decide_run(env, 0x32) ? 1 : -1;
}

/* moveFieldUnitToTarget @0x6a2b4. */
static void move_field_unit_to_target(EnemyAIEnv *env, unsigned char *u,
                                      int chase)
{
    const UnitPoolEnv *pool = env->pool;
    int dx = 0, dy = 0;
    int mode = rd_s16(u, 0xa0);
    if (mode == 1) {
        const unsigned char *t = pool->units + (size_t)rd_s16(u, 0xa2) * 0x1e0;
        dx = (int)*(const short *)(t + 0x92) - (int)*(const short *)(u + 0x92);
        dy = (int)*(const short *)(t + 0x94) - (int)*(const short *)(u + 0x94);
    } else if (mode == 2) {
        dx = (int)rd_s16(u, 0xa2) - (int)*(const short *)(u + 0x92);
        dy = (int)rd_s16(u, 0xa4) - (int)*(const short *)(u + 0x94);
    } else if (mode == 0) {
        dx = DIRVEC[u[0x97]][0] * 0x12;
        dy = DIRVEC[u[0x97]][1] * 0x12;
    }
    int dir = get_target_direction1(dx, dy);
    if (dir == 8)
        return;

    int px = *(short *)(u + 0x92), py = *(short *)(u + 0x94);
    if (*(short *)(u + 0xb4) == 0) {
        int sx, sy;
        step_of_dir(u, dir, &sx, &sy);
        clamp_step(&sx, dx);
        clamp_step(&sy, dy);
        if (!probe(pool, u, px + sx, py + sy))
            goto wall;
        if (!probe(pool, u, px, py + sy)) {
            if (!probe(pool, u, px + sx, py))
                goto wall;
        }
        move_map_p(pool, u, sx, sy, 0);
        set_unit_direction(u, dir);
        *(short *)(u + 0xb4) = 0;
        *(short *)(u + 0xb5) = 0;
        return;
    }
    /* u[0xb4] != 0: slide contra pared */
    if (chase == 0) {
        *(short *)(u + 0xb4) = 0;
        return;
    }
    if (mode == 1) {
        const unsigned char *t = pool->units + (size_t)rd_s16(u, 0xa2) * 0x1e0;
        dx = (int)*(const short *)(t + 0x92) - (int)*(const short *)(u + 0x92);
        dy = (int)*(const short *)(t + 0x94) - (int)*(const short *)(u + 0x94);
        dir = get_target_direction1(dx, dy);
        int sx, sy;
        step_of_dir(u, dir, &sx, &sy);
        clamp_step(&sx, dx);
        clamp_step(&sy, dy);
        if (probe(pool, u, px + sx, py + sy) &&
            (probe(pool, u, px, py + sy) || probe(pool, u, px + sx, py))) {
            move_map_p(pool, u, sx, sy, 0);
            set_unit_direction(u, dir);
            *(short *)(u + 0xb4) = 0;
            *(short *)(u + 0xb5) = 0;
            return;
        }
    }
    /* LAB_0006a6c2: 8 intentos rotando en el sentido u[0xb6]. 1:1 del asm:
     * el indice del dirvec es la dir ROTADA u[0x97], pero el test diagonal
     * usa la paridad de la dir objetivo (local_20 & 1). */
    for (int tries = 8; tries != 0; tries--) {
        set_unit_direction(u, move_rotate_direction(u[0x97],
                                                    (signed char)u[0xb6]));
        int sx, sy;
        {
            int sp = (int)u[0x83];
            const signed char *v = DIRVEC[u[0x97]];
            if (dir & 1) {
                sx = sp * v[0] * 7 / 10;
                sy = sp * v[1] * 7 / 10;
            } else {
                sx = v[0] * sp;
                sy = v[1] * sp;
            }
        }
        if (sx != 0 && iabs(sx) < iabs(dx) && sy != 0 && iabs(sy) < iabs(dy)) {
            sx = dx;
            sy = dy;
        }
        if (probe(pool, u, px + sx, py + sy) &&
            (probe(pool, u, px, py + sy) || probe(pool, u, px + sx, py))) {
            move_map_p(pool, u, sx, sy, 0);
            if (u[0x97] != dir)
                return;
            *(short *)(u + 0xb4) = 0;
            *(short *)(u + 0xb5) = 0;
            return;
        }
        set_unit_direction(u, move_rotate_direction(u[0x97],
                                                    -(signed char)u[0xb6]));
    }
    return;

wall:
    /* LAB_0006a83c */
    if (chase == 0)
        return;
    set_unit_direction(u, dir);
    int wall = get_wall_direction(env, u);
    if (wall == 1) {
        set_unit_direction(u, move_rotate_direction(u[0x97], -1));
        u[0xb4] = 1;
        u[0xb5] = 0;
        u[0xb6] = 1;
        u[0xb7] = 0;
    } else {
        set_unit_direction(u, move_rotate_direction(u[0x97], 1));
        u[0xb4] = 1;
        u[0xb5] = 0;
        u[0xb6] = -1;
        u[0xb7] = -1;
    }
}

/* searchAndSetEnemyTarget @0x57b80. */
int enemyai_search_target(EnemyAIEnv *env, unsigned char *u, int mode,
                          unsigned int range2)
{
    const UnitPoolEnv *pool = env->pool;
    int count = 0;
    const unsigned int *list = NULL;
    if (rd_s16(u, 0xa6) == 0) {
        count = (int)(signed char)pool->unit_counts[1];
        list = (const unsigned int *)(pool->unit_index + 0xa0);
    } else if (rd_s16(u, 0xa6) == 1) {
        count = (int)(signed char)pool->unit_counts[0];
        list = (const unsigned int *)(pool->unit_index + 0);
    }
    int best_i = -1;
    unsigned int best = 0xf4240; /* DAT_00057ccc */
    if (mode == 1) {
        for (int i = 0; i < count; i++) {
            const unsigned char *t = pool->units + (size_t)list[i] * 0x1e0;
            if (t[0x96] == 4)
                continue;
            unsigned int d2 = (unsigned int)close_unit_between(u, t);
            if (d2 < best) {
                best = d2;
                best_i = i;
            }
        }
    } else if (mode == 2) {
        for (int i = 0; i < count; i++) {
            const unsigned char *t = pool->units + (size_t)list[i] * 0x1e0;
            if (t[0x96] == 4)
                continue;
            unsigned int lv = rd_u16(t, 0x90);
            if (lv < best) {
                best = lv;
                best_i = i;
            }
        }
    } else if (mode == 0) {
        if (count > 0 &&
            (pool->units + (size_t)list[0] * 0x1e0)[0x96] != 4)
            best_i = 0;
    }
    if (best > range2 || best_i < 0)
        return 0;
    if (getenv("RAYAPP_EAI_TRACE"))
        fprintf(stderr, "eai search: cnt=%d best_i=%d slot=%d px=(%d,%d) d2=%u\n",
                count, best_i, list[best_i],
                *(short *)(pool->units + (size_t)list[best_i] * 0x1e0 + 0x92),
                *(short *)(pool->units + (size_t)list[best_i] * 0x1e0 + 0x94),
                best);
    *(short *)(u + 0xa0) = 1;
    *(short *)(u + 0xa2) =
        (short)(pool->units + (size_t)list[best_i] * 0x1e0)[0];
    *(short *)(u + 0xb4) = 0;
    if (rd_s16(u, 0xa6) == 1)
        return unitpool_get_enemy_type(u) != 4;
    return 1;
}

/* setNewFreeMove @0x59370: paso aleatorio de 1 tile (pixelW/pixelH
 * shorts @+0x5158/0x515a del board). */
static int set_new_free_move(EnemyAIEnv *env, unsigned char *u)
{
    const unsigned char *board = env->pool->field_map;
    if (!env->rand_less)
        return 0;
    int dir = env->rand_less(4);
    int tx = (int)*(short *)(u + 0x92) + DIRVEC[dir][0] * 0x12;
    int ty = (int)*(short *)(u + 0x94) + DIRVEC[dir][1] * 0x12;
    if (ty < 0x12 || tx < 0x12)
        return 0;
    if (tx >= (int)*(const short *)(board + 0x5158) - 0x12)
        return 0;
    if (ty >= (int)*(const short *)(board + 0x515a) - 0x12)
        return 0;
    set_new_target(u, 2, tx, ty, -1);
    return 1;
}

/* resetCardEffect @0x576de. */
static void reset_card_effect(EnemyAIEnv *env, unsigned char *u)
{
    if (u[0xd4] == 0x22) {
        set_status(env, u, 0);
        u[0xc9] = 0;
    }
    u[0xd4] = 0xff;
    *(short *)(u + 0xd6) = -1;
    u[0xd5] = 0xff;
}

static int map_type_of(const EnemyAIEnv *env)
{
    if (!env->cur_map_id || !env->map_data)
        return 0;
    return (int)*(const short *)(env->map_data +
             (int)*(const short *)env->cur_map_id * 0x24);
}

/* updateEnemyUnitCommon @0x64260. */
void enemyai_update(EnemyAIEnv *env, unsigned char *u)
{
    const UnitPoolEnv *pool = env->pool;

    /* veneno: frame % 5 == 0 y (signed char)u[0x2e] > 0 (asm @0x5428c:
     * lsls/asrs r3 sobre u[0x2e] y ble; DMG value = (signed char)u[0x2e]). */
    if (u[0x96] != 4 && rd_s16(u, 0xac) % 5 == 0 &&
        (int)(signed char)u[0x2e] > 0) {
        *(int *)(u + 0x1c) -= (int)(signed char)u[0x2e];
        if (env->set_damage_print)
            env->set_damage_print(env, 0, *(short *)(u + 0x92),
                                  *(short *)(u + 0x94),
                                  (int)(signed char)u[0x2e]);
        if (*(int *)(u + 0x1c) < 1) {
            u[0x1c] = 0;
            u[0x1d] = 0;
            u[0x1e] = 0;
            u[0x1f] = 0;
            if (env->reward)
                env->reward(u);
            if (env->put_event)
                env->put_event(2, 0xb, 7, (int)*(short *)(u + 2));
            set_status(env, u, 4);
        }
    }

    if (u[0x96] != 4) {
        if (u[0xd5] < 0x80) {
            u[0xd5]--;
            if (u[0xd5] == 0xff)
                reset_card_effect(env, u);
        }
    }

    int st = u[0x96];
    if (st == 3) {
        int tidx = rd_s16(u, 0xa2);
        if (tidx == -1 ||
            (pool->units + (size_t)tidx * 0x1e0)[0x96] == 4) {
            set_status(env, u, 0);
            u[0xa0] = 0;
            u[0xa1] = 0;
            *(short *)(u + 0xa2) = -1;
            return;
        }
        unsigned char *t = pool->units + (size_t)tidx * 0x1e0;
        if (!close_unit_between_p(u, t, (unsigned int)*(int *)(u + 0x14))) {
            int gate = 0x3c;
            if (map_type_of(env) == 6)
                gate = 0xf0;
            if (rd_s16(u, 0xac) < gate) {
                move_field_unit_to_target(env, u, 1);
                return;
            }
            set_status(env, u, 0);
        } else {
            set_unit_direction(u, combat_get_target_direction_u(u, t));
            if (*(short *)(u + 0xae) > 0)
                return;
            set_status(env, u, 2);
        }
        return;
    }
    if (st < 4) {
        if (st == 1) {
            int tx = (int)*(short *)(u + 0x92) / 0x12;
            int ty = (int)*(short *)(u + 0x94) / 0x12;
            if (!unitpool_check_position_move_o(pool, tx, ty, u[0], 1)) {
                if (!decide_run(env, 0x32)) {
                    set_unit_direction(u, move_rotate_direction(u[0x97], 1));
                    u[0xb4] = 1;
                    u[0xb5] = 0;
                    u[0xb6] = -1;
                    u[0xb7] = -1;
                    return;
                }
                set_unit_direction(u, move_rotate_direction(u[0x97], -1));
                u[0xb4] = 1;
                u[0xb5] = 0;
                u[0xb6] = 1;
                u[0xb7] = 0;
                return;
            }
            move_field_unit_to_target(env, u, 0);
            if (rd_s16(u, 0xa0) == 2 &&
                (rd_s16(u, 0xa2) != *(short *)(u + 0x92) ||
                 rd_s16(u, 0xa4) != *(short *)(u + 0x94)) &&
                rd_s16(u, 0xac) < 0xf)
                return;
            set_status(env, u, 0);
            return;
        }
        if (st == 2) {
            int len = env->attack_anim_len ? env->attack_anim_len(u) : 0;
            if (len < 1)
                return;
            if (rd_s16(u, 0xac) % len == len - 1 && env->attack_act)
                env->attack_act(u);
            return;
        }
        if (st == 0) {
            if (map_type_of(env) != 6) {
                if (enemyai_search_target(env, u, 1, env->search_range)) {
                    set_status(env, u, 3);
                    return;
                }
            }
            /* rama cash-dungeon (matcheo de grupos/0x112) sin portar en
             * M2c: el mapa 1 es tipo campo. */
            if (!set_new_free_move(env, u))
                return;
            set_status(env, u, 1);
            return;
        }
        return;
    }
    if (st == 5) {
        if (rd_s16(u, 0xac) < 2)
            return;
        u[0xc9] = u[0xca];
        *(int *)(u + 0xcc) = *(int *)(u + 0xd0);
        if (rd_s16(u, 0xac) < 8)
            return;
        if (u[0xd4] == 0x22) {
            set_status(env, u, 0x2d);
            return;
        }
        set_status(env, u, 0);
        if (map_type_of(env) != 6)
            return;
        if (enemyai_search_target(env, u, 1, env->search_range))
            set_status(env, u, 3);
        return;
    }
    if (st == 4) {
        if (rd_s16(u, 0xa6) != 1)
            return;
        if (rd_s16(u, 0xac) < 6)
            return;
        if (unitpool_get_enemy_type(u) == 4 && env->boss_out)
            *env->boss_out = 0;
        if (env->set_damage_print)
            env->set_damage_print(env, 8, *(short *)(u + 0x92),
                                  *(short *)(u + 0x94), 8);
        if (env->particle)
            env->particle(*(short *)(u + 0x92),
                          *(short *)(u + 0x94) - 0x28, 1, 3, 0);
        if (env->delete_unit)
            env->delete_unit(1, u[0]);
        return;
    }
    if (st == 0xa) {
        if (rd_s16(u, 0xac) < 5)
            return;
        set_status(env, u, 0);
        return;
    }
    if (st == 0x2d) {
        if (u[0xd4] == 0x22)
            set_unit_direction(u, move_rotate_direction(u[0x97], 2));
        return;
    }
}

/* ---- wrappers para el golden (tests/enemyai_test.py, u64) ---- */

/* getTargetDirection1 @0x70dd2. */
int enemyai_get_target_direction1(int dx, int dy)
{
    return get_target_direction1(dx, dy);
}

/* setNewTarget @0x6a870. */
void enemyai_set_new_target(unsigned char *u, int mode, int x, int y,
                            int dir)
{
    set_new_target(u, mode, x, y, dir);
}

/* getWallDirection @0x69a74. */
int enemyai_get_wall_direction(EnemyAIEnv *env, unsigned char *u)
{
    return get_wall_direction(env, u);
}

/* setNewFreeMove @0x59370. */
int enemyai_set_new_free_move(EnemyAIEnv *env, unsigned char *u)
{
    return set_new_free_move(env, u);
}

/* moveFieldUnitToTarget @0x6a2b4. */
void enemyai_move_field_unit_to_target(EnemyAIEnv *env, unsigned char *u,
                                       int chase)
{
    move_field_unit_to_target(env, u, chase);
}

void enemyai_reset_card_effect(EnemyAIEnv *env, unsigned char *u)
{
    reset_card_effect(env, u);
}
