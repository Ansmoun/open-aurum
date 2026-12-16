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

/* ---- u309: settingDisplayTxt @0x48ff8 ---------------------------------- */

/* settingDisplayTxt(str, color) @0x48ff8..0x49078 (0x90 B, capstone):
 * productor de la cola de anuncios que war_update_draw rota (u269).
 * Pagina destino = primera con primer byte a 0 ([0], [0x32], [0x64],
 * cmp/beq 0x49014-2a); si las 3 ocupadas, shift: line0<-line1, line1<-
 * line2, line2<-str (strcpy 0x1ad28 @0x4904c/5c/6c) con shift[0]=shift[1],
 * shift[1]=shift[2], timer[0]=timer[1], timer[1]=timer[2]
 * (0x49050-6a) y timer[2]=0 (0x49074-6). Camino normal: strcpy en
 * msg + page*0x32 (muls 0x32 @0x49032-8), shift[page] = color
 * (lsls #2 @0x49040, str 0x49042), timer[page] = 0 (0x49046). */
void war_setting_display_txt(WarEnv *env, const char *str, int color)
{
    int page;

    if ((unsigned char)env->msg[0] == 0)
        page = 0;
    else if ((unsigned char)env->msg[WAR_MSG_LINE_LEN] == 0)
        page = 1;
    else if ((unsigned char)env->msg[2 * WAR_MSG_LINE_LEN] == 0)
        page = 2;
    else {
        strcpy(env->msg, env->msg + WAR_MSG_LINE_LEN);
        strcpy(env->msg + WAR_MSG_LINE_LEN,
               env->msg + 2 * WAR_MSG_LINE_LEN);
        env->shift[0] = env->shift[1];
        env->shift[1] = env->shift[2];
        env->line_timer[0] = env->line_timer[1];
        env->line_timer[1] = env->line_timer[2];
        page = 2;
    }
    strcpy(env->msg + page * WAR_MSG_LINE_LEN, str);
    env->shift[page] = color;
    env->line_timer[page] = 0;
}
