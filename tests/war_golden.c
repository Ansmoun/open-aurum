/* Golden de updateDrawWar 0x4eec4 (u289). Compila tests/war_golden.c +
 * war.c (solo string.h). Uso: war_golden <seed> <frames>. Dump de estado
 * completo por linea: timers|shift|msg(3 lineas hex)|gate|cnt|evt|revive|
 * toast|shop|target|calls.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "war.h"

static unsigned short target;
static WarEnv env;

static void hk_drop(void) { }
static void hk_shake(void) { }
static void hk_put(void *ev, int p1, int p2, int p3, int p4)
{
    (void)ev; (void)p1; (void)p2; (void)p3; (void)p4;
}

static unsigned int rnd(unsigned int *s)
{
    *s = *s * 1103515245u + 12345u;
    return (*s >> 16) & 0x7fff;
}

static void dump(void)
{
    int i, j;

    for (i = 0; i < 3; i++)
        printf(i ? ",%d" : "%d", env.line_timer[i]);
    printf("|");
    for (i = 0; i < 3; i++)
        printf(i ? ",%d" : "%d", env.shift[i]);
    printf("|");
    for (i = 0; i < 3; i++) {
        for (j = 0; j < WAR_MSG_LINE_LEN; j++)
            printf("%02x", env.msg[i * WAR_MSG_LINE_LEN + j]);
        printf(i == 2 ? "|" : ":");
    }
    printf("%u|%u|%u|%u|%u|%u|%u|",
           env.announce_gate, env.announce_cnt, env.event_timer,
           env.revive_state, env.toast_timer, env.shop_timer, target);
    printf("%d,%d,%d,%d,%d,%d\n", env.remove_drop_calls,
           env.update_shake_calls, env.put_event_calls,
           env.last_put[0], env.last_put[1], env.last_put[2]);
}

int main(int argc, char **argv)
{
    unsigned int s;
    int frames, f;

    if (argc != 3)
        return 2;
    s = (unsigned int)strtol(argv[1], 0, 0);
    frames = (int)strtol(argv[2], 0, 0);
    if (frames < 1 || frames > 200)
        return 2;

    memset(&env, 0, sizeof env);
    env.shop_target = &target;
    env.remove_drop_item = hk_drop;
    env.update_shake = hk_shake;
    env.put_event = hk_put;
    for (f = 0; f < 3; f++) {
        env.line_timer[f] = (int)(rnd(&s) % 0x24);
        env.shift[f] = (int)(rnd(&s) % 1000) - 500;
    }
    for (f = 0; f < 3; f++) {
        unsigned int len = rnd(&s) % (WAR_MSG_LINE_LEN - 1);
        unsigned int k;

        for (k = 0; k < len; k++)
            env.msg[f * WAR_MSG_LINE_LEN + k] =
                (unsigned char)('A' + rnd(&s) % 26);
    }
    env.announce_gate = (unsigned char)(rnd(&s) % 0x100);
    env.announce_cnt = (unsigned char)(rnd(&s) % 0x100);
    env.event_timer = (unsigned short)(rnd(&s) % 0x40);
    env.revive_state = (unsigned char)(rnd(&s) % 0x100);
    env.toast_timer = (unsigned short)(rnd(&s) % 0x100);
    env.shop_timer = (unsigned char)(rnd(&s) % 0x100);
    target = (unsigned short)(rnd(&s) % 0x10000);
    if (rnd(&s) % 2)
        env.unit_base = NULL;
    else {
        static unsigned char unit[0x100];
        unsigned int off = 0x90;

        memset(unit, 0, sizeof unit);
        if (rnd(&s) % 2)
            unit[off] = 2;
        else
            unit[off] = (unsigned char)(rnd(&s) % 5);
        env.unit_base = unit;
    }

    for (f = 0; f < frames; f++)
        war_update_draw(&env);
    dump();
    return 0;
}
