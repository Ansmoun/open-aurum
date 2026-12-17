/* Golden u-BM5.89: updateAllSkillObject @0x6b990 (contract_combate
 * §8.1). Port 1:1 en skill.c (skill_update_all_objects). Driver
 * stdin:
 *   mk <i> <skill> <dur> | cnt <v> | flag <v> | slot <i> <v>
 *   rec <i> <off> <v> | upd | dump
 * mk resetea el record i (dword0 = i, +4 skill, +0x28 -1, +0x2c dur,
 * +0x30 0, +0x34..+0x58 -1); slot asigna el valor crudo del array
 * m_pstSkill (0 = NULL, "p<i>" = puntero al record i, entero = valor
 * crudo del compact). Hooks: CSE <cnt> (createSkillEffect @0x56b5c
 * via updateSkill @0x57bc4, con SkillFxEnv minimo: pool/moving_tbl/
 * tbl0x12/skill_data NULL -> solo el hook es observable).
 * Regla del driver: strtol(tok(), 0, 0) en locales con nombre.
 * dump: C <count> | F <flag> | S <i> <repr> (repr = indice del
 * record apuntado, o valor crudo) | R <j> <d0> <skill> <cnt> <dur>. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#include "skill.h"

#define N_REC 6
#define N_SLOT 8

static unsigned char recs[N_REC * 0x5c];
static unsigned char *slots[N_SLOT];
static unsigned int counts_u32[N_SLOT];
static int active;
static unsigned char flagb;

static unsigned char *rec_at(int i)
{
    return recs + (size_t)i * 0x5c;
}

static void h_cse(unsigned char *rec, int cnt)
{
    (void)rec;
    printf("CSE %d\n", cnt);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

const unsigned char *openimgs_get(int i, int *w, int *h)
{
    (void)i;
    *w = 0;
    *h = 0;
    return 0;
}

void openimgs_load(const char *assets_root)
{
    (void)assets_root;
}

void audio_play_bgm(void *a, int id)
{
    (void)a;
    (void)id;
}

void audio_play_sfx(void *a, int id)
{
    (void)a;
    (void)id;
}

static int num(void)
{
    return (int)strtol(tok(), 0, 0);
}

static int slot_repr(unsigned char *v)
{
    for (int j = 0; j < N_REC; j++) {
        if (v == rec_at(j))
            return j;
    }
    return (int)(size_t)v;
}

static void do_dump(void)
{
    printf("C %d\n", active);
    printf("F %d\n", (int)flagb);
    for (int i = 0; i < N_SLOT; i++)
        printf("S %d %d\n", i, slot_repr(slots[i]));
    for (int j = 0; j < N_REC; j++) {
        unsigned char *r = rec_at(j);

        printf("R %d %d %d %d %d\n", j, *(int *)(r + 0),
               *(int *)(r + 4), *(int *)(r + 0x28),
               *(int *)(r + 0x2c));
    }
}

int main(void)
{
    char line[512];
    SkillObjEnv so;
    SkillFxEnv fx;

    memset(recs, 0, sizeof(recs));
    memset(slots, 0, sizeof(slots));
    active = 0;
    flagb = 0;
    memset(&so, 0, sizeof(so));
    so.pool = recs;
    so.counts = counts_u32;
    so.pst = slots;
    so.active_count = &active;
    so.flag_byte = &flagb;
    memset(&fx, 0, sizeof(fx));
    fx.create_skill_effect = h_cse;
    while (fgets(line, sizeof(line), stdin)) {
        char *cmd = strtok(line, " \t\r\n");

        if (!cmd)
            continue;
        if (!strcmp(cmd, "mk")) {
            int i = num();
            int skill = num();
            int dur = num();
            unsigned char *r = rec_at(i);

            memset(r, 0, 0x5c);
            *(int *)(r + 0) = i;
            *(int *)(r + 4) = skill;
            *(int *)(r + 0x28) = -1;
            *(int *)(r + 0x2c) = dur;
            for (int j = 0; j != 0x28; j += 4)
                *(int *)(r + 0x34 + j) = -1;
        } else if (!strcmp(cmd, "cnt")) {
            active = num();
        } else if (!strcmp(cmd, "flag")) {
            flagb = (unsigned char)num();
        } else if (!strcmp(cmd, "slot")) {
            int i = num();
            char *v = tok();

            if (v[0] == 'p')
                slots[i] = rec_at((int)strtol(v + 1, 0, 0));
            else
                slots[i] = (unsigned char *)(size_t)strtol(v, 0, 0);
        } else if (!strcmp(cmd, "rec")) {
            int i = num();
            int off = num();
            int v = num();

            *(int *)(rec_at(i) + off) = v;
        } else if (!strcmp(cmd, "upd")) {
            skill_update_all_objects(&so, &fx);
        } else if (!strcmp(cmd, "dump")) {
            do_dump();
        }
    }
    return 0;
}
