#include "mystat.h"
#include "gamedata.h"

#include <string.h>

/* initBuffStruct @0x6ba6c: struct de buff de 0xc bytes. */
static void init_buff_struct(unsigned char *b)
{
    b[0] = 0;
    *(int *)(b + 4) = -1;
    *(int *)(b + 8) = 0;
}

/* initUnitAllBuffInfo @0x569a0: 11 buffs usados (+0xdc), 6 summon (+0x160),
 * 4 afectados (+0x1a8); stride 0xc. */
void mystat_init_unit_all_buff_info(unsigned char *u)
{
    for (int i = 0; i < 11; i++)
        init_buff_struct(u + i * 0xc + 0xdc);
    for (int i = 0; i < 6; i++)
        init_buff_struct(u + i * 0xc + 0x160);
    for (int i = 0; i < 4; i++)
        init_buff_struct(u + i * 0xc + 0x1a8);
}

/* Experiencia por nivel del mapa (unit+0x88). Switch por kind
 * ((s8)u[0x12]) con jumptable uqi @0x6e990; division con signo
 * (__divsi3 @0x5e9b8). Nivel 1 -> 2 (o 0 para kind 9/10); nivel 2..29
 * formulas lineales; nivel 0 o >= 30 -> nivel^2*(nivel+1)/3 (+4000) sobre
 * (nivel*5-0x3a). kind 9/10 siempre quedan en 0. */
static void set_exp_by_level(unsigned char *u, short level, signed char kind)
{
    if (level == 1) {
        if ((unsigned char)(u[0x12] - 9) > 1)
            *(int *)(u + 0x88) = 2;
        return;
    }
    if ((unsigned short)(level - 2) < 0x1c) {
        int lvl = level;
        switch (kind) {
        case 3:
        case 4:
        case 5:
        case 7:
            *(int *)(u + 0x88) = 0x14 * (lvl - 1);
            break;
        case 6:
            *(int *)(u + 0x88) = 0x32 * lvl;
            break;
        case 8:
            *(int *)(u + 0x88) = 4 * (lvl - 1);
            break;
        case 9:
        case 10:
            break;
        default:
            *(int *)(u + 0x88) = 5 * (lvl - 1);
            break;
        }
        return;
    }
    int lvl = level;
    int t = lvl * lvl * (lvl + 1) / 3;
    int den = lvl * 5 - 0x3a;
    switch (kind) {
    case 3:
    case 4:
    case 5:
    case 7:
        *(int *)(u + 0x88) = (t + 4000) / den * 4;
        break;
    case 6:
        *(int *)(u + 0x88) = (t + 4000) / den * 10;
        break;
    case 9:
    case 10:
        break;
    default:
        *(int *)(u + 0x88) = (t + 4000) / den;
        break;
    }
}

/* setMyStat @0x5fda8. */
void mystat_set_my_stat(unsigned char *u, int is_hero_new_game,
                        const MystatEnv *env)
{
    short char_idx = *(short *)(u + 2);
    const unsigned char *rec = CHAR_DATA + char_idx * 0x1a;
    unsigned int v16 = (unsigned int)rec[2] | ((unsigned int)rec[3] << 8);
    u[0x11] = (unsigned char)v16;
    int v4 = (int)*(short *)(rec + 4);
    *(int *)(u + 0x18) = v4;
    *(int *)(u + 0x14) = v4 * v4;
    u[0x96] = 0;
    u[0x97] = 0;
    u[0x98] = 0xff;
    *(unsigned short *)(u + 0x92) = 0;
    *(unsigned short *)(u + 0x94) = 0;
    *(unsigned short *)(u + 0xa0) = 0;
    *(unsigned short *)(u + 0xa2) = 0xffff;
    *(unsigned short *)(u + 0xa4) = 0xffff;
    *(unsigned short *)(u + 0xac) = 0;
    *(unsigned short *)(u + 0xae) = 0;
    *(unsigned short *)(u + 0xb4) = 0;
    *(int *)(u + 0xc0) = 0;
    *(int *)(u + 0xc4) = 0;
    u[0xc8] = 0xff;
    mystat_init_unit_all_buff_info(u);

    if (is_hero_new_game == 0) {
        *(int *)(u + 0xc0) = 0;
        *(int *)(u + 0xc4) = 0;
        *(int *)(u + 0x1c) = 0x95;
        *(int *)(u + 0x20) = 0x95;
        *env->party_globals[0] = 0;
        *(int *)(u + 0x24) = 0x4f;
        *(int *)(u + 0x28) = 0x4f;
        *env->party_globals[1] = 0;
        u[0x2c] = 1;
        u[0x2d] = 1;
        u[0x2e] = 0;
        for (int i = 2; i < MYSTAT_N_PARTY_GLOBALS; i++)
            *env->party_globals[i] = 0;
        *(int *)(u + 0x34) = 1;
        *(int *)(u + 0x38) = 1;
        *(int *)(u + 0x3c) = 1;
        *(int *)(u + 0x40) = 1;
        *(int *)(u + 0x44) = 0;
        *(int *)(u + 0x48) = 0;
        *(int *)(u + 0x4c) = 0;
        *(int *)(u + 0x50) = 0;
        *(int *)(u + 0x54) = 0;
        *(int *)(u + 0x58) = 0;
        *(int *)(u + 0x5c) = 0;
        *(int *)(u + 0x60) = 0;
        u[0x82] = 0;
        *(unsigned short *)(u + 0x64) = 0;
        *(unsigned short *)(u + 0x66) = 0;
        *(unsigned short *)(u + 0x68) = 0;
        *(unsigned short *)(u + 0x6a) = 0;
        u[0x83] = 8;
        *(unsigned short *)(u + 0x70) = 1;
        *(unsigned short *)(u + 0x78) = 1;
        *(unsigned short *)(u + 0x7a) = 1;
        *(unsigned short *)(u + 0x7c) = 0;
        *(unsigned short *)(u + 0x7e) = 0;
        *(unsigned short *)(u + 0x80) = 0;
        *(int *)(u + 0x88) = 0;
        *(int *)(u + 0x8c) = 0x1e;
        *(unsigned short *)(u + 0x90) = 1;
        env->reset_my_stat(u);
        *(int *)(u + 0x1c) = *(int *)(u + 0x20);
        *(int *)(u + 0x24) = *(int *)(u + 0x28);
        return;
    }

    *(int *)(u + 0x1c) = 10;
    *(int *)(u + 0x20) = 10;
    *(int *)(u + 0x24) = 10;
    *(int *)(u + 0x28) = 10;
    u[0x2c] = 0;
    u[0x2d] = 0;
    u[0x2e] = 0;
    *(int *)(u + 0x34) = 1;
    *(int *)(u + 0x38) = 1;
    *(int *)(u + 0x3c) = 1;
    *(int *)(u + 0x40) = 1;
    *(int *)(u + 0x44) = 1;
    *(int *)(u + 0x48) = 1;
    *(int *)(u + 0x4c) = 1;
    *(int *)(u + 0x50) = 1;
    *(int *)(u + 0x54) = 1;
    *(int *)(u + 0x58) = 1;
    *(int *)(u + 0x5c) = 1;
    *(int *)(u + 0x60) = 1;
    *(unsigned short *)(u + 0x70) = 1;
    *(unsigned short *)(u + 0x78) = 1;
    *(unsigned short *)(u + 0x7a) = 1;
    *(unsigned short *)(u + 0x7c) = 1;
    *(unsigned short *)(u + 0x7e) = 1;
    *(unsigned short *)(u + 0x64) = 0;
    *(unsigned short *)(u + 0x66) = 0;
    *(unsigned short *)(u + 0x68) = 0;
    *(unsigned short *)(u + 0x6a) = 0;
    *(unsigned short *)(u + 0x80) = 0;

    int hardcore = *env->hardcore_mode;
    int map_idx = (*env->dungeon_play != 0) ? (int)*env->next_field_map
                                            : (int)*env->current_field_map;
    const unsigned char *map = MAP_DATA + map_idx * 0x24;
    unsigned int elem = (unsigned int)map[0x16]
                        | ((unsigned int)map[0x17] << 8);
    if (hardcore != 0)
        elem = (unsigned int)map[0x18] | ((unsigned int)map[0x19] << 8);
    u[0x82] = (unsigned char)elem;
    if ((signed char)u[0x82] == 5)
        u[0x82] = *env->tmp_element;
    if ((unsigned char)(u[0x12] - 9) <= 1)
        u[0x82] = 0;

    unsigned int mv = (unsigned int)rec[6] | ((unsigned int)rec[7] << 8);
    u[0x83] = (unsigned char)mv;
    u[0x84] = 1;
    *(int *)(u + 0x88) = 0;
    *(int *)(u + 0x8c) = 10;
    short level;
    if (hardcore == 0) {
        signed char b = (signed char)map[8];
        level = (short)b;
    } else {
        int m = (int)*(short *)(map + 0xa);
        level = (short)(m + 0x46);
    }
    *(unsigned short *)(u + 0x90) = (unsigned short)level;

    if (*(short *)(u + 0xa6) != 1)
        u[0x82] = 0;

    set_exp_by_level(u, (short)(*(unsigned short *)(u + 0x90)),
                     (signed char)u[0x12]);

    env->reset_my_stat(u);
    *(int *)(u + 0x1c) = *(int *)(u + 0x20);
    *(int *)(u + 0x24) = *(int *)(u + 0x28);
}
