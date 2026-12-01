/* Golden de alert.c (isAlert @0x4b30c / putNewAlert @0x4b350 /
 * nextAlert @0x4b3f0). Driver stdin-driven: el test python compara
 * contra un espejo independiente desde el asm (capstone).
 *
 * Comandos:
 *   put <param> <type>   putNewAlert
 *   is                   isAlert
 *   next                 nextAlert
 *   setw <v> / setr <v>  writeIdx / readIdx crudos
 *   pt <i> <param>       params[i] crudo (u32)
 *   ty <i> <v>           types[i] crudo (u8)
 *   dump                 R/W/P/T + log de llamadas a setEventPopup
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "alert.h"

static unsigned int params[17];
static unsigned char types[17];
static int read_idx, write_idx;
static char logbuf[64][80];
static int nlog;

static void h_set_event_popup(int type, int param, int p3, int p4)
{
    snprintf(logbuf[nlog % 64], sizeof logbuf[0],
             "P ty=%d p=%d p3=%d p4=%d",
             type, param, p3,
             p4 == (int)(uintptr_t)params ? 1 : 0);
    nlog++;
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

int main(void)
{
    char line[512];
    AlertEnv env;

    memset(params, 0, sizeof params);
    memset(types, 0, sizeof types);
    env.params = params;
    env.types = types;
    env.read_idx = &read_idx;
    env.write_idx = &write_idx;
    env.set_event_popup = h_set_event_popup;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");
        if (!t)
            continue;
        if (!strcmp(t, "put")) {
            int p = (int)strtol(tok(), 0, 0);
            int ty = (int)strtol(tok(), 0, 0);
            alert_put(&env, p, (unsigned char)ty);
        } else if (!strcmp(t, "is")) {
            printf("is=%d\n", alert_is(&env));
        } else if (!strcmp(t, "next")) {
            printf("next=%d\n", alert_next(&env));
        } else if (!strcmp(t, "setw")) {
            write_idx = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "setr")) {
            read_idx = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "pt")) {
            int i = atoi(tok());
            int v = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 17)
                params[i] = (unsigned int)v;
        } else if (!strcmp(t, "ty")) {
            int i = atoi(tok());
            int v = (int)strtol(tok(), 0, 0);
            if (i >= 0 && i < 17)
                types[i] = (unsigned char)v;
        } else if (!strcmp(t, "dump")) {
            int i;
            printf("R %d W %d\n", read_idx, write_idx);
            printf("P");
            for (i = 0; i < 17; i++)
                printf(" %d", (int)params[i]);
            printf("\n");
            printf("T");
            for (i = 0; i < 17; i++)
                printf(" %d", types[i]);
            printf("\n");
            for (i = 0; i < nlog && i < 64; i++)
                printf("%s\n", logbuf[i]);
        }
    }
    return 0;
}
