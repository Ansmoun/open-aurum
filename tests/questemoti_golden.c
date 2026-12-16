/* Golden de questemoti.c (questEmoticonCheck @0x24e74). Driver stdin-driven:
 * el test python compara contra un espejo independiente desde el asm
 * (capstone 0x24e74..0x25054).
 *
 * Comandos:
 *   units <n>             limpia el pool y fija cuantas unidades dumpear
 *   ub <u> <hex> <v>      units[u][off] = v (byte)
 *   ub16 <u> <hex> <v>    units[u][off] = v (u16 LE)
 *   pmcount <n>           (s8)poolmgr[2] = n (count del reset 0x24eaa)
 *   uptr <i> <u>          unit_ptrs[i] = &units[u] (array 0x11195c)
 *   bd <hex> <v>          board[off] = v (grids 0x472b/0x472c)
 *   qt <qid> <v>          questTypeTable[qid] = v (s16 @0x110dae)
 *   glob <idx> <v>        globals s16 del hook get_global de checkEvent
 *   rec <n> s0..s(n-1)    record con n shorts (s16 con signo, decimal)
 *   run                   event_set_parse + event_quest_emoticon
 *   dump                  "E n=<count>" + "U <i> c8= a6=" por unidad
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "questemoti.h"
#include "event.h"
#include "unitpool.h"

/* Enlace: unitpool.c completo arrastra raster/atlas/paperdoll; estas dos
 * helpers son ((s16)(x/18u)) / ((s16)(x*18+9)), ya golden-testeadas en
 * drop_test/unitpool_test. Solo event_check_npc_box las usa y este driver
 * no la llama. */
short unitpool_c_pto(int px)
{
    return (short)(px / 0x12);
}
short unitpool_c_otp(int tile)
{
    return (short)(tile * 0x12 + 9);
}

#define NUNITS 8
#define NRECS 16

static unsigned char units[NUNITS][0x1e0];
static unsigned char *uptrs[NUNITS];
static unsigned char poolmgr[8];
static unsigned char board[0x5400];
static unsigned char qt[256];
static short globals[64];

static short recs[NRECS][EVENT_MAX_RECORD_SHORTS];
static int recn[NRECS];
static int nrec;
static int nunits_dump = NUNITS;

static int get_global(struct EventEnv *ev, int idx)
{
    (void)ev;
    return idx >= 0 && idx < 64 ? globals[idx] : 0;
}

int main(void)
{
    char line[1024];
    struct EventEnv ev;
    QuestEmoticonEnv qe;

    event_env_init(&ev);
    memset(poolmgr, 0, sizeof poolmgr);
    memset(board, 0, sizeof board);
    memset(qt, 0, sizeof qt);
    memset(units, 0, sizeof units);

    while (fgets(line, sizeof line, stdin)) {
        char *tok = strtok(line, " \t\r\n");
        if (!tok)
            continue;
        if (!strcmp(tok, "units")) {
            int n = atoi(strtok(0, " \t\r\n"));
            memset(units, 0, sizeof units);
            nunits_dump = n >= 0 && n <= NUNITS ? n : NUNITS;
        } else if (!strcmp(tok, "ub")) {
            int u = atoi(strtok(0, " \t\r\n"));
            int off = (int)strtol(strtok(0, " \t\r\n"), 0, 16);
            int v = (int)strtol(strtok(0, " \t\r\n"), 0, 0);
            if (u >= 0 && u < NUNITS && off >= 0 && off < 0x1e0)
                units[u][off] = (unsigned char)v;
        } else if (!strcmp(tok, "ub16")) {
            int u = atoi(strtok(0, " \t\r\n"));
            int off = (int)strtol(strtok(0, " \t\r\n"), 0, 16);
            int v = (int)strtol(strtok(0, " \t\r\n"), 0, 0);
            if (u >= 0 && u < NUNITS && off >= 0 && off + 1 < 0x1e0) {
                units[u][off] = (unsigned char)(v & 0xff);
                units[u][off + 1] = (unsigned char)((v >> 8) & 0xff);
            }
        } else if (!strcmp(tok, "pmcount")) {
            int n = atoi(strtok(0, " \t\r\n"));
            poolmgr[2] = (unsigned char)(signed char)n;
        } else if (!strcmp(tok, "uptr")) {
            int i = atoi(strtok(0, " \t\r\n"));
            int u = atoi(strtok(0, " \t\r\n"));
            if (i >= 0 && i < NUNITS && u >= 0 && u < NUNITS)
                uptrs[i] = units[u];
        } else if (!strcmp(tok, "bd")) {
            int off = (int)strtol(strtok(0, " \t\r\n"), 0, 16);
            int v = (int)strtol(strtok(0, " \t\r\n"), 0, 0);
            if (off >= 0 && off < (int)sizeof board)
                board[off] = (unsigned char)v;
        } else if (!strcmp(tok, "qt")) {
            int qid = atoi(strtok(0, " \t\r\n"));
            int v = atoi(strtok(0, " \t\r\n"));
            if (qid >= 0 && qid < 128) {
                qt[qid * 2] = (unsigned char)(v & 0xff);
                qt[qid * 2 + 1] = (unsigned char)((v >> 8) & 0xff);
            }
        } else if (!strcmp(tok, "glob")) {
            int idx = atoi(strtok(0, " \t\r\n"));
            int v = atoi(strtok(0, " \t\r\n"));
            if (idx >= 0 && idx < 64)
                globals[idx] = (short)v;
        } else if (!strcmp(tok, "rec")) {
            int n = atoi(strtok(0, " \t\r\n"));
            int k;
            if (nrec >= NRECS || n < 0 || n > EVENT_MAX_RECORD_SHORTS)
                continue;
            for (k = 0; k < n; k++) {
                char *s = strtok(0, " \t\r\n");
                recs[nrec][k] = s ? (short)strtol(s, 0, 0) : 0;
            }
            recn[nrec] = n;
            nrec++;
        } else if (!strcmp(tok, "run")) {
            unsigned char blk[0x8000];
            int len = 0, r, k;
            blk[len++] = (unsigned char)nrec;
            for (r = 0; r < nrec; r++) {
                blk[len++] = (unsigned char)recn[r];
                for (k = 0; k < recn[r]; k++) {
                    blk[len++] = (unsigned char)(recs[r][k] & 0xff);
                    blk[len++] = (unsigned char)((recs[r][k] >> 8) & 0xff);
                }
            }
            event_set_free(&ev.set);
            event_set_parse(&ev.set, blk, len);
            memset(&qe, 0, sizeof qe);
            qe.poolmgr = poolmgr;
            qe.unit_ptrs = uptrs;
            qe.board = board;
            qe.units = &units[0][0];
            qe.quest_type = qt;
            ev.hooks.get_global = get_global;
            event_quest_emoticon(&ev, &qe);
        } else if (!strcmp(tok, "dump")) {
            int i;
            printf("E n=%d\n", ev.set.count);
            for (i = 0; i < nunits_dump; i++) {
                int c8 = (int)(signed char)units[i][0xc8];
                int a6 = (int)(short)(units[i][0xa6]
                                      | (units[i][0xa7] << 8));
                printf("U %d c8=%d a6=%d\n", i, c8, a6);
            }
        }
    }
    event_set_free(&ev.set);
    return 0;
}
