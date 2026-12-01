/* keyevt.c — keyPressed2 + keyReleased2 (ver keyevt.h para el asm). */
#include "keyevt.h"

void keyevt_pressed(const KeyEventEnv *env)
{
    if (*env->pressed_flag == 0)                 /* ldrb/sxt/beq @0x22b28 */
        return;
    if (*env->game_status != 2)                  /* cmp r3,#2 @0x22b38 */
        return;
    env->game_playing_key_pressed(*env->pressed_arg);
                                                 /* bl 0x4f75c @0x22b44 */
}

void keyevt_released(const KeyEventEnv *env)
{
    if (*env->release_flag == 0)                 /* ldrb/cmp/beq @0x22b60 */
        return;
    if (*env->game_status == 2)                  /* cmp r3,#2 @0x22b6e */
        env->game_playing_key_released(*env->released_arg);
                                                 /* bl 0x47274 @0x22b7a */
    *env->release_flag = 0;                      /* strb r3,[r4] @0x22b80 */
}
