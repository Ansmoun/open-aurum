/* resetMyStat @ELF 0x5d174 (pdc 0x6d174), fase A. Ver resetstat.h para
 * direcciones, slots y semantica. Orden de escritura y valores fieles al
 * asm 0x5d174-0x5d91c (jumptable uhi de clases @0x5d424, cases:
 * 0/8/9 -> 0x5d46c, 1 -> 0x5d4e0, 2 -> 0x5d54e, 3 -> 0x5d5ac,
 * 4/7 -> 0x5d66a, 5 -> 0x5d734, 6 -> 0x5d7c8, 10 -> 0x5d8b0;
 * merges 0x5d6e6/0x5d7a0/0x5d7bc/0x5d8e6/0x5d916).
 */
#include "resetstat.h"

#include <string.h>

typedef unsigned char u8;
typedef unsigned short u16;
typedef short s16;
typedef signed char s8;

static int mul32(int a, int b) {
    return (int)((unsigned)a * (unsigned)b);
}

/* __divsi3 @0x6e9b8: division con signo truncando hacia cero (= C). */
static int divsi(int a, int b) {
    return a / b;
}

static void w32(unsigned char *u, int off, int v) {
    memcpy(u + off, &v, 4);
}

static int r32(const unsigned char *u, int off) {
    int v;
    memcpy(&v, u + off, 4);
    return v;
}

static void w16(unsigned char *u, int off, unsigned short v) {
    memcpy(u + off, &v, 2);
}

void resetstat_reset_my_stat(unsigned char *u, const ResetstatEnv *env) {
    short a6 = (short)*(u16 *)(u + 0xa6);
    int r2;

    if (a6 == 1) {
        r2 = 1;
    } else {
        r2 = env->fun_5d95e ? env->fun_5d95e(u) : 0;
    }

    u[0xda] = 0;
    u[0xdb] = 0;
    w32(u, 0x20, 10);
    w32(u, 0x28, 10);
    w32(u, 0x34, r2);
    w32(u, 0x38, r2);
    w32(u, 0x3c, r2);
    w32(u, 0x40, r2);
    for (int off = 0x44; off <= 0x60; off += 4) w32(u, off, 0);
    w16(u, 0x70, (u16)r2);
    w16(u, 0x78, (u16)r2);
    w16(u, 0x7a, (u16)r2);
    w16(u, 0x7c, (u16)r2);
    w16(u, 0x64, 0);
    w16(u, 0x66, 0);
    w16(u, 0x68, 0);
    w16(u, 0x6a, 0);
    w16(u, 0x7e, 0);
    w16(u, 0x80, 0);

    /* nivel base del mapa actual (0x5d1d8-0x5d208) */
    const unsigned char *cur = env->map_data + env->current_field_map * 0x24;
    const unsigned char *nxt = env->map_data + env->next_field_map * 0x24;
    int level_reg;

    w16(u, 0x90, (u16)(s16)(s8)cur[8]);
    level_reg = (u16)cur[8];
    if (env->hardcore_mode != 0) {
        level_reg = (u16)(level_reg + 0x46);
        w16(u, 0x90, (u16)level_reg);
    }

    /* switch por maptype del mapa SIGUIENTE (0x5d216-0x5d2ce) */
    short next_type = (s16)*(u16 *)nxt;

    if (next_type == 1) {
        int g = (s8)env->g_11bbf6;
        int cls = (s8)env->g_11bc09[g];
        int t = (s16)*(u16 *)(env->blade_dungeon + (g * 0x14 + cls) * 0x10 + 4);

        if (cls > 0x13)
            t = (s16)*(u16 *)(env->blade_dungeon +
                              ((g + 1) * 0x14 - 1) * 0x10 + 4);
        level_reg = (u16)cur[8] - 1 + t;
        goto common;
    } else if (next_type == 2) {
        level_reg = (int)*(u16 *)(env->party_struct + 0x90) + (u16)nxt[8];
        goto common;
    } else if (next_type == 4) {
        if ((s8)u[0x12] != 0xa) {
            level_reg = (u16)(*(u16 *)(env->party_struct + 0x90) + (u16)nxt[8]);
            w16(u, 0x90, (u16)level_reg);
            if ((s16)level_reg > 199) w16(u, 0x90, 199);
            u[0x12] = 4;
        }
    } else if (next_type == 5) {
        level_reg = *(u16 *)(env->party_struct + 0x90) + (u16)nxt[8] +
                    env->wave_level_5;
        goto common;
    }
    goto after_common;
common:
    level_reg = (u16)level_reg;
    w16(u, 0x90, (u16)level_reg);
    if ((s16)level_reg > 199) w16(u, 0x90, 199);
after_common:

    /* maptype 6 del mapa ACTUAL (0x5d2e6-0x5d300) */
    if ((s16)*(u16 *)cur == 6) {
        level_reg = env->wave_level_6;
        w16(u, 0x90, (u16)level_reg);
        u[0x83] = 2;
    }

    /* exp por kind (0x5d302-0x5d354): usa el nivel leido de [0x90] */
    int lvl_mem = (s16)*(u16 *)(u + 0x90);
    int exp;

    if (lvl_mem == 1) {
        exp = ((u8)u[0x12] - 9u <= 1u) ? 0 : 2;
    } else {
        int kind = (s8)u[0x12];

        if ((unsigned)kind > 10)
            exp = 5 * (lvl_mem - 1);
        else
            switch (kind) {
            case 3: case 4: case 5: case 7:
                exp = 20 * (lvl_mem - 1);
                break;
            case 6:
                exp = 50 * (lvl_mem - 1);
                break;
            case 8:
                exp = 4 * (lvl_mem - 1);
                break;
            case 9: case 10:
                exp = 0;
                break;
            default:
                exp = 5 * (lvl_mem - 1);
                break;
            }
    }
    w32(u, 0x88, exp);

    /* bloque de elemento u[0x82] (0x5d356-0x5d3fc): usa (s16)level_reg */
    int sVar5 = 0, sVar25 = 0, sVar37 = 0, sVar6 = 0;
    int lvl16 = (s16)level_reg;
    int e = (s8)u[0x82];

    if ((unsigned)(e - 1) <= 3) {
        int b = divsi(lvl16, 10) * 5 + 50;

        switch (e) {
        case 1: w16(u, 0x68, 300); sVar5 = b; break;
        case 2: w16(u, 0x6a, 300); sVar25 = b; break;
        case 3: w16(u, 0x66, 300); sVar37 = b; break;
        default: w16(u, 0x64, 300); sVar6 = b; break;
        }
    }

    /* switch de clase (0x5d3fe-0x5d91c) */
    if ((u8)u[0x12] > 10) {
        if (env->tail_hook) env->tail_hook(u);
        return;
    }

    int lvl = (s16)level_reg;
    int d27 = divsi(mul32(lvl, 0x1b), 10);
    int d30 = divsi(lvl, 0x1e);
    int d5 = divsi(lvl, 5);
    int def;
    int sq = mul32(lvl + 2, lvl + 2);

    switch ((u8)u[0x12]) {
    default: /* kinds 0, 8->? no: 0/8/9 -> 0x5d46c */
    case 0: case 8: case 9: {
        int a = divsi(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10);
        int v40 = d27 + mul32(d5, d30) + mul32(lvl, 3) + 0x14;

        w32(u, 0x20, a + 100);
        w32(u, 0x1c, a + 100);
        w32(u, 0x28, lvl);
        w32(u, 0x24, lvl);
        def = v40 - lvl - 3;
        w32(u, 0x40, v40);
        w32(u, 0x38, v40);
        w32(u, 0x3c, def);
        w32(u, 0x34, def);
        w16(u, 0x70, (u16)divsi(sq + 0x32, 0xf));
        w16(u, 0x78, 0x50);
        w16(u, 0x7c, 0);
        w16(u, 0x7e, 100);
        break;
    }
    case 1: {
        int a = divsi(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10);
        int b = divsi(mul32(a, 0xf) + 0x5dc, 10);
        int v38 = d27 + mul32(d5, d30) + mul32(lvl, 3) + 0x14;

        w32(u, 0x20, b);
        w32(u, 0x1c, b);
        w32(u, 0x28, lvl);
        w32(u, 0x24, lvl);
        def = v38 - lvl - 3;
        w32(u, 0x40, v38);
        w32(u, 0x38, v38);
        w32(u, 0x3c, def);
        w32(u, 0x34, def);
        w16(u, 0x70, (u16)divsi(sq + 0x32, 0xf));
        w16(u, 0x78, 0x3c);
        w16(u, 0x7c, 0);
        w16(u, 0x7e, 200);
        break;
    }
    case 2: {
        int a = divsi(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10);
        int b = (a + 100) / 2;
        int v36 = d27 + mul32(d5, d30) + mul32(lvl, 3) + 0x14;

        w32(u, 0x20, b);
        w32(u, 0x1c, b);
        w32(u, 0x28, lvl);
        w32(u, 0x24, lvl);
        w32(u, 0x40, v36);
        w32(u, 0x38, v36);
        def = v36 - lvl - 3;
        w16(u, 0x70, (u16)divsi(sq + 0x32, 0xf));
        w16(u, 0x78, 0x3c);
        w16(u, 0x7c, 0);
        w16(u, 0x7e, 100);
        w32(u, 0x3c, def);
        w32(u, 0x34, def);
        break;
    }
    case 3: {
        int a = divsi(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10);
        int b = mul32(a + 100, 5);
        int hp = divsi(mul32(d27 + mul32(d5, d30) + mul32(lvl, 3), 0x12) + 0x168, 10);

        w32(u, 0x20, b);
        w32(u, 0x1c, b);
        w32(u, 0x28, lvl);
        w32(u, 0x24, lvl);
        w32(u, 0x40, hp);
        w32(u, 0x38, hp);
        def = hp - lvl - 3;
        w32(u, 0x3c, def);
        w32(u, 0x34, def);
        w16(u, 0x70, (u16)divsi(sq + 0x32, 0xf));
        w16(u, 0x78, 0x50);
        w16(u, 0x7c, 0);
        w16(u, 0x7e, 100);
        break;
    }
    case 4: case 7: {
        int a = divsi(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10);
        int m = divsi(mul32(a, 0xf) + 0x5dc, 10);
        int b = mul32(m, 5);
        int hp = divsi(mul32(d27 + mul32(d5, d30) + mul32(lvl, 3), 0x12) + 0x168, 10);

        w32(u, 0x20, b);
        w32(u, 0x1c, b);
        w32(u, 0x28, lvl);
        w32(u, 0x24, lvl);
        w32(u, 0x40, hp);
        w32(u, 0x38, hp);
        def = hp - lvl - 3;
        w32(u, 0x3c, def);
        w32(u, 0x34, def);
        w16(u, 0x70, (u16)divsi(sq + 0x32, 0xf));
        w16(u, 0x78, 0x3c);
        w16(u, 0x7c, 0);
        w16(u, 0x7e, 200);
        break;
    }
    case 5: {
        int a = divsi(mul32(lvl + 2, mul32(lvl, 0x19) + 0x32), 10);
        int b = mul32((a + 100) / 2, 5);
        int hp = divsi(mul32(d27 + mul32(d5, d30) + mul32(lvl, 3), 0x12) + 0x168, 10);

        w32(u, 0x20, b);
        w32(u, 0x1c, b);
        w32(u, 0x28, lvl);
        w32(u, 0x24, lvl);
        w32(u, 0x40, hp);
        w32(u, 0x38, hp);
        def = hp - lvl - 3;
        w16(u, 0x70, (u16)divsi(sq + 0x32, 0xf));
        w16(u, 0x78, 0x3c);
        w16(u, 0x7c, 0);
        w16(u, 0x7e, 100);
        w32(u, 0x3c, def);
        w32(u, 0x34, def);
        break;
    }
    case 6: {
        int X = mul32(divsi(mul32(mul32(lvl, lvl), 0x69) + 0x1d4c, 10), 10);

        w32(u, 0x20, X);
        w32(u, 0x1c, X);
        if (lvl < 0x14) w32(u, 0x20, divsi(X, 3));
        X = divsi(mul32(r32(u, 0x20), 7), 10);
        w32(u, 0x20, X);
        w32(u, 0x1c, X);
        {
            int hp = divsi(mul32(d27 + mul32(d5, d30) + mul32(lvl, 3), 0x12) + 0x168, 10);

            def = hp - lvl - 3;
            w32(u, 0x40, hp);
            w32(u, 0x38, hp);
            w32(u, 0x3c, def);
            w32(u, 0x34, def);
        }
        w16(u, 0x70, (u16)divsi(divsi(mul32(mul32(lvl, 0x12) + 0x24, lvl + 2), 10) + 100, 0x28));
        w16(u, 0x78, 0x50);
        w16(u, 0x7c, 0);
        w16(u, 0x7e, 200);
        break;
    }
    case 10: {
        w32(u, 0x20, 1);
        w32(u, 0x1c, 1);
        w32(u, 0x28, 1);
        w32(u, 0x24, 1);
        def = divsi((int)(s16)*(u16 *)(env->party_struct + 0x20), 5);
        w32(u, 0x34, def);
        w32(u, 0x38, def);
        w16(u, 0x70, 0);
        w16(u, 0x7c, 0);
        w16(u, 0x78, 100);
        w16(u, 0x7e, 200);
        break;
    }
    }

    /* cuarteto de elementos (0x5d8e6-0x5d91c, divisor 100) */
    w32(u, 0x48, divsi(mul32(def, sVar37), 100));
    w32(u, 0x44, divsi(mul32(def, sVar6), 100));
    w32(u, 0x4c, divsi(mul32(def, sVar5), 100));
    w32(u, 0x50, divsi(mul32(def, sVar25), 100));

    if (env->tail_hook) env->tail_hook(u);
}
