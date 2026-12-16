/* Golden de runEventOneLine @0x375b8 (248 B, 0x275b8..0x276b0): matcheo del
 * slot del ring contra trig[0..5] de cada record + checkEvent(...,1) +
 * acumulacion en matches (+0x5378, u16) + runResult por match. Driver
 * stdin-driven; el test python compara contra un espejo del asm.
 *
 * Registros usados: trig s16 @record+256*i+{0,2,4,6,8,10}; ring 40 slots de
 * 6 shorts @ev+0x5476 (stride 0xC); match_count @+0x5374 (u32, reset al
 * entrar); matches u16 @+0x5378. checkEvent con ncond==0 devuelve 1
 * (todas las condiciones pasan). Records con instrucciones id 1 (flag,
 * on_flag hook) para observar el ORDEN de runResult.
 *
 * Deltas documentados port vs asm: (1) el port devuelve match_count y el
 * asm devuelve 0/1 (el unico caller, runEvent @0x376e0, solo compara != 0);
 * (2) el port acota matches a 256 (defensivo; el asm no acota).
 *
 * Comandos:
 *   nrec <n>                  reserva n records a cero (count = n)
 *   rec <i> s0..s(n-1)        shorts crudos del record i (trig, ncond,
 *                             condiciones e instrucciones de 10 shorts)
 *   ring <slot> v0..v5        escribe los 6 shorts del slot del ring
 *   run <slot>                "RUN ret count matches flagcalls globals"
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "event.h"

#define MAXG 64
#define MAXCALLS 512

/* Doble de prueba: unitpool_c_pto (unitpool.c) solo la usa
 * event_check_npc_box (fuera del alcance de este golden). */
short unitpool_c_pto(int px)
{
    (void)px;
    return 0;
}

static int16_t globals[MAXG];
static int call_n;
static int call_log[MAXCALLS][3];

static void h_on_flag(struct EventEnv *ev, int idx, int op, int val)
{
    (void)ev;
    if (idx >= 0 && idx < MAXG) {
        if (op == 0)
            globals[idx] = (int16_t)val;
        else if (op == 1)
            globals[idx] = (int16_t)(globals[idx] + (int16_t)val);
        else if (op == 2)
            globals[idx] = (int16_t)(globals[idx] - (int16_t)val);
    }
    if (call_n < MAXCALLS) {
        call_log[call_n][0] = idx;
        call_log[call_n][1] = op;
        call_log[call_n][2] = val;
        call_n++;
    }
}

static void fill_record(EventRecord *rec, int n, const int *s)
{
    int j, base;

    memset(rec, 0, sizeof *rec);
    for (j = 0; j < 6; j++)
        rec->trig[j] = (int16_t)s[j];
    rec->ncond = (int16_t)s[6];
    for (j = 0; j < rec->ncond && j < EVENT_MAX_COND; j++) {
        base = 8 + j * 10;
        rec->cond[j].type = (int16_t)s[base];
        rec->cond[j].b = (int16_t)s[base + 1];
        rec->cond[j].c = (unsigned short)s[base + 2] |
                         ((unsigned short)s[base + 3] << 16);
        rec->cond[j].op = (int16_t)s[base + 4];
        rec->cond[j].d = (int16_t)s[base + 5];
        rec->cond[j].e = (int16_t)s[base + 6];
        rec->cond[j].a = (int16_t)s[base + 7];
        rec->cond[j].f = (int16_t)s[base + 8];
        rec->cond[j].g = (int16_t)s[base + 9];
    }
    base = 7 + rec->ncond * 10;
    rec->limit = (base < n) ? (int16_t)s[base] : 0;
    for (j = 0; j < rec->limit && j < EVENT_MAX_INSTR; j++) {
        base = 8 + rec->ncond * 10 + j * 10;
        rec->instr[j].type = (int16_t)s[base];
        rec->instr[j].b = (int16_t)s[base + 1];
        rec->instr[j].c = (unsigned short)s[base + 2] |
                          ((unsigned short)s[base + 3] << 16);
        rec->instr[j].op = (int16_t)s[base + 4];
        rec->instr[j].d = (int16_t)s[base + 5];
        rec->instr[j].e = (int16_t)s[base + 6];
        rec->instr[j].a = (int16_t)s[base + 7];
        rec->instr[j].f = (int16_t)s[base + 8];
        rec->instr[j].g = (int16_t)s[base + 9];
    }
}

int main(void)
{
    static EventEnv ev;
    static EventRecord recs[64];
    static int vals[128];
    char line[4096];

    memset(&ev, 0, sizeof ev);
    memset(recs, 0, sizeof recs);
    event_env_init(&ev);
    ev.set.rec = recs;
    ev.hooks.on_flag = h_on_flag;

    while (fgets(line, sizeof line, stdin)) {
        char cmd[32];
        int n = 0, i, slot, ret;

        if (sscanf(line, "%31s %d %n", cmd, &i, &n) < 2)
            continue;
        if (strcmp(cmd, "nrec") == 0) {
            memset(recs, 0, sizeof recs);
            ev.set.count = i;
            printf("NREC %d\n", ev.set.count);
        } else if (strcmp(cmd, "rec") == 0) {
            int m = 0, j = 0;
            char *p = line;
            while (*p && j < 2) {
                while (*p == ' ' || *p == '\t') p++;
                while (*p && *p != ' ' && *p != '\t' && *p != '\n') p++;
                if (*p) j++;
            }
            while (m < 128 && sscanf(p, "%d%n", &vals[m], &n) == 1) {
                p += n;
                m++;
            }
            if (i >= 0 && i < 64)
                fill_record(&recs[i], m, vals);
            printf("REC %d ncond=%d limit=%d\n", i, recs[i].ncond,
                   recs[i].limit);
        } else if (strcmp(cmd, "ring") == 0) {
            int v[6], j = 0, m = 0;
            char *p = line;
            while (*p && j < 2) {
                while (*p == ' ' || *p == '\t') p++;
                while (*p && *p != ' ' && *p != '\t' && *p != '\n') p++;
                if (*p) j++;
            }
            while (m < 6 && sscanf(p, "%d%n", &v[m], &n) == 1) {
                p += n;
                m++;
            }
            slot = i;
            for (j = 0; j < 6; j++)
                ev.ring[slot][j] = (unsigned short)v[j];
            printf("RING %d\n", slot);
        } else if (strcmp(cmd, "run") == 0) {
            slot = i;
            ret = event_run_one_line(&ev, slot);
            printf("RUN ret=%d count=%d matches=", ret, ev.match_count);
            for (i = 0; i < ev.match_count; i++)
                printf("%s%d", i ? "," : "", ev.matches[i]);
            printf(" calls=%d", call_n);
            for (i = 0; i < call_n; i++)
                printf(" %d:%d:%d", call_log[i][0], call_log[i][1],
                       call_log[i][2]);
            printf(" g=");
            for (i = 0; i < 8; i++)
                printf("%d,", globals[i]);
            printf("\n");
        }
        fflush(stdout);
    }
    return 0;
}
