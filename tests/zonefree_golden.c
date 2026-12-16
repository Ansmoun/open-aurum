/* Golden de checkNewFreePowerDungeon @0x49f5c (u-BM5.67). Espejo insn a
 * insn del asm (ver zone.h para la evidencia). Compila
 * tests/zonefree_golden.c + zone.c.
 *
 * argv: t0 t1 t2 ft0 ft1 ft2 ft3 mode nullhooks
 *   mode 0: loadJoypadFromFile no toca el ticket (fichero igual).
 *   mode 1: la carga trae otro ticket (0x11111/0x22222/0x33333/0).
 *   mode 2: la carga trae flag = 1 (ya usado).
 *   nullhooks 1: los 3 hooks van a NULL (get_current_time no rellena).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "zone.h"

static int cur[3];
static int tkt[4];
static int load_mode;
static ZoneFreeTicketEnv env;

static void h_time(ZoneFreeTicketEnv *e)
{
    (void)e;
}

static void h_load(ZoneFreeTicketEnv *e)
{
    if (load_mode == 1) {
        e->free_ticket[0] = 0x11111;
        e->free_ticket[1] = 0x22222;
        e->free_ticket[2] = 0x33333;
        e->free_ticket[3] = 0;
    } else if (load_mode == 2) {
        e->free_ticket[3] = 1;
    }
}

static void h_save(ZoneFreeTicketEnv *e)
{
    (void)e;
}

int main(int argc, char **argv)
{
    int ret, i;

    if (argc != 10)
        return 2;
    for (i = 0; i < 3; i++)
        cur[i] = (int)strtol(argv[1 + i], 0, 0);
    for (i = 0; i < 4; i++)
        tkt[i] = (int)strtol(argv[4 + i], 0, 0);
    load_mode = (int)strtol(argv[8], 0, 0);
    memset(&env, 0, sizeof env);
    env.current_time = cur;
    env.free_ticket = tkt;
    if (strtol(argv[9], 0, 0) == 0) {
        env.get_current_time = h_time;
        env.load_joypad_from_file = h_load;
        env.save_joypad_2_file = h_save;
    }
    ret = zone_check_new_free_power_dungeon(&env);
    printf("ret=%d|ft=%d,%d,%d,%d|log=", ret, tkt[0], tkt[1], tkt[2],
           tkt[3]);
    for (i = 0; i < env.log_n; i++)
        putchar(env.log[i]);
    printf("\n");
    return 0;
}
