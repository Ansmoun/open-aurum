/* Golden de keyevt.c (keyPressed2 @0x22b20 / keyReleased2 @0x22b58).
 * Driver stdin-driven; el test python compara contra un espejo
 * independiente desde el asm (capstone).
 *
 * Comandos:
 *   pflag <v> / rflag <v>   pressed_flag (s8) / release_flag (u8)
 *   status <v>              game status (0x106758)
 *   parg <v> / rarg <v>     arg de pressed / released
 *   pressed / released      keyevt_pressed / keyevt_released
 *   dump                    P/R flags + status + log de hooks
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "keyevt.h"

static signed char pflag;
static unsigned char rflag;
static int status, parg, rarg;
static char logbuf[16][32];
static int nlog;

static void h_kp(int arg)
{
    snprintf(logbuf[nlog++ % 16], sizeof logbuf[0], "KP %d", arg);
}
static void h_kr(int arg)
{
    snprintf(logbuf[nlog++ % 16], sizeof logbuf[0], "KR %d", arg);
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

int main(void)
{
    char line[128];
    KeyEventEnv env;

    env.pressed_flag = &pflag;
    env.release_flag = &rflag;
    env.game_status = &status;
    env.pressed_arg = &parg;
    env.released_arg = &rarg;
    env.game_playing_key_pressed = h_kp;
    env.game_playing_key_released = h_kr;

    while (fgets(line, sizeof line, stdin)) {
        char *t = strtok(line, " \t\r\n");
        if (!t)
            continue;
        if (!strcmp(t, "pflag")) {
            pflag = (signed char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "rflag")) {
            rflag = (unsigned char)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "status")) {
            status = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "parg")) {
            parg = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "rarg")) {
            rarg = (int)strtol(tok(), 0, 0);
        } else if (!strcmp(t, "pressed")) {
            keyevt_pressed(&env);
        } else if (!strcmp(t, "released")) {
            keyevt_released(&env);
        } else if (!strcmp(t, "dump")) {
            int i;
            printf("F %d %d %d %d %d\n", pflag, rflag, status, parg, rarg);
            for (i = 0; i < nlog && i < 16; i++)
                printf("%s\n", logbuf[i]);
            nlog = 0;
        }
    }
    return 0;
}
