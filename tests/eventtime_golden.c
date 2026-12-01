/* Golden de eventtime.c (startEventPlayTime @0x261a8, endEvenPlayTime
 * @0x261c8, updateEventPlayTime @0x2771c, getDrawEventTime @0x2778c,
 * getEventPlayTime @0x2779c, getEventTotalPlayTime @0x277ac y
 * getCurrentMilliseconds @0x6c050). Driver stdin-driven: el test python
 * compara contra un espejo del asm (capstone) con reloj falso.
 *
 * Comandos:
 *   fake <lo> <hi>        valor del reloj falso (u64 ms)
 *   s8 <hex> <v>          byte del struct 0x10e940
 *   s32 <hex> <v>         int del struct
 *   start <n>             startEventPlayTime(n)
 *   end                   endEvenPlayTime
 *   get | gettotal | getdraw   "GET ...", "GETTOTAL ...", "GETDRAW ..."
 *   upd <lo> <hi>         updateEventPlayTime(u64) -> "UPD lo hi"
 *   now                   "NOW <ms>" (getCurrentMilliseconds real)
 *   dump                  "ST ..." + "CB ..."
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "eventtime.h"

static unsigned char st[0x14];
static unsigned char cash_byte;
static unsigned short u16_target;
static int put_n;
static int put_p[4];
static int64_t fake_ms;

static int64_t hook_get_ms(void)
{
    return fake_ms;
}

static void hook_put_event(int p1, int p2, int p3, int p4)
{
    put_p[0] = p1;
    put_p[1] = p2;
    put_p[2] = p3;
    put_p[3] = p4;
    put_n++;
}

static unsigned char *hook_get_cash(void)
{
    return &cash_byte;
}

int main(void)
{
    char line[256];
    EventTimeEnv env;

    memset(st, 0, sizeof st);
    memset(&env, 0, sizeof env);
    env.st = st;
    env.get_ms = hook_get_ms;
    env.put_event = hook_put_event;
    env.get_cash = hook_get_cash;
    env.u16_target = &u16_target;

    while (fgets(line, sizeof line, stdin)) {
        char cmd[32], a1[32], a2[32], a3[32];
        int n = sscanf(line, "%31s %31s %31s %31s", cmd, a1, a2, a3);
        if (n < 1)
            continue;
        if (!strcmp(cmd, "fake")) {
            if (n > 2)
                fake_ms = (int64_t)((uint64_t)strtoul(a1, 0, 0)
                                    | ((uint64_t)strtoul(a2, 0, 0) << 32));
        } else if (!strcmp(cmd, "s8")) {
            int off = (int)strtol(a1, 0, 16);
            if (off >= 0 && off < (int)sizeof st)
                st[off] = (unsigned char)strtoul(a2, 0, 0);
        } else if (!strcmp(cmd, "s32")) {
            int off = (int)strtol(a1, 0, 16);
            if (off >= 0 && off + 3 < (int)sizeof st)
                *(int *)(st + off) = (int)strtol(a2, 0, 0);
        } else if (!strcmp(cmd, "start")) {
            eventtime_start(&env, n > 1 ? atoi(a1) : 0);
        } else if (!strcmp(cmd, "end")) {
            eventtime_end(&env);
        } else if (!strcmp(cmd, "get")) {
            printf("GET %d\n", eventtime_get(&env));
        } else if (!strcmp(cmd, "gettotal")) {
            printf("GETTOTAL %d\n", eventtime_get_total(&env));
        } else if (!strcmp(cmd, "getdraw")) {
            printf("GETDRAW %d\n", eventtime_get_draw_flag(&env));
        } else if (!strcmp(cmd, "upd")) {
            uint64_t ms = (uint64_t)strtoul(a1, 0, 0);
            if (n > 2)
                ms |= (uint64_t)strtoul(a2, 0, 0) << 32;
            ms = eventtime_update(ms, &env);
            printf("UPD %u %u\n", (unsigned)(ms & 0xffffffffu),
                   (unsigned)(ms >> 32));
        } else if (!strcmp(cmd, "now")) {
            printf("NOW %lld\n", (long long)eventtime_current_ms());
        } else if (!strcmp(cmd, "dump")) {
            uint32_t lo = *(uint32_t *)(st + 8);
            uint32_t hi = *(uint32_t *)(st + 0xc);
            printf("ST flag=%d t=%d lo=%u hi=%u total=%d\n", (int)st[0],
                   *(int *)(st + 4), lo, hi, *(int *)(st + 0x10));
            printf("CB put=%d p1=%d p2=%d p3=%d p4=%d cash=%d u16=%d\n",
                   put_n, put_p[0], put_p[1], put_p[2], put_p[3],
                   (int)cash_byte, (int)u16_target);
        }
    }
    return 0;
}
