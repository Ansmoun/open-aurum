/* war.c — updateDrawWar @0x4eec4 (u289). Ver war.h para el mapa de
 * globals/slots y docs/contract_combate.md §25 para el contrato.
 * Traducción insn a insn del asm (capstone u289): loop de 3 timers
 * (t <= 0x1d -> t++; t == 0x1e -> rotación de la cola de anuncios con
 * shift de timers y QUIRK timer2++), anuncio parpadeante, hooks de
 * drops/shake, timer de evento con putEvent(2, 0xd, 0, 0) y 3 timers
 * de UI (u8/u16/u8) con el write 0xffff final.
 */
#include "war.h"

#include <string.h>

void war_update_draw(WarEnv *env)
{
    int i;

    for (i = 0; i < 3; i++) {
        int t = env->line_timer[i];
        unsigned char *p = env->msg;

        if (t <= 0x1d) {
            env->line_timer[i] = t + 1;
            continue;
        }
        if (t != 0x1e)
            continue;
        if (i == 0) {
            if (p[0x32] == 0) {
                p[0] = 0;
                env->line_timer[0] = t + 1;
            } else {
                strcpy((char *)p, (const char *)p + 0x32);
                env->shift[0] = env->shift[1];
                env->line_timer[0] = env->line_timer[1];
                if (p[0x64] == 0) {
                    p[0x32] = 0;
                    env->line_timer[1] = env->line_timer[1] + 1;
                } else {
                    strcpy((char *)p + 0x32, (const char *)p + 0x64);
                    env->shift[1] = env->shift[2];
                    env->line_timer[1] = env->line_timer[2];
                    p[0x64] = 0;
                    env->line_timer[2] = env->line_timer[2] + 1;
                }
            }
        } else if (i == 1) {
            if (p[0x64] == 0) {
                p[0x32] = 0;
                env->line_timer[1] = env->line_timer[1] + 1;
            } else {
                strcpy((char *)p + 0x32, (const char *)p + 0x64);
                env->shift[1] = env->shift[2];
                env->line_timer[1] = env->line_timer[2];
                p[0x64] = 0;
                env->line_timer[2] = env->line_timer[2] + 1;
            }
        } else {
            p[0x64] = 0;
            env->line_timer[2] = env->line_timer[2] + 1;
        }
    }

    if (env->announce_gate <= 0x7f) {
        unsigned char c = (unsigned char)(env->announce_cnt - 1);

        env->announce_cnt = c;
        if ((signed char)c <= 0)
            env->announce_gate = 0xff;
    }

    env->remove_drop_calls++;
    if (env->remove_drop_item)
        env->remove_drop_item();
    env->update_shake_calls++;
    if (env->update_shake)
        env->update_shake();

    if ((short)env->event_timer > 0) {
        unsigned short v = (unsigned short)(env->event_timer - 1);

        env->event_timer = v;
        if (env->unit_base &&
            (int)*(const short *)(env->unit_base + 0x90) == 2 && v == 5) {
            env->put_event_calls++;
            env->last_put[0] = 2;
            env->last_put[1] = 0xd;
            env->last_put[2] = 0;
            env->last_put[3] = 0;
            if (env->put_event)
                env->put_event(env->event_env, 2, 0xd, 0, 0);
        }
    }

    if ((signed char)env->revive_state > 0)
        env->revive_state = (unsigned char)(env->revive_state - 1);

    if ((short)env->toast_timer > 0)
        env->toast_timer = (unsigned short)(env->toast_timer - 1);

    if ((signed char)env->shop_timer > 0) {
        unsigned char b = (unsigned char)(env->shop_timer - 1);

        env->shop_timer = b;
        if (b == 0 && env->shop_target)
            *env->shop_target = 0xffff;
    }
}
