/* keyevt.h — keyPressed2 + keyReleased2 (puente NDK -> juego):
 *
 * keyPressed2 @ELF 0x22b20 (Ghidra 0x32b20, INDEX 00032b20 10):
 *   gate: (s8)*(GOT 0x7940c) (= 0x106700) != 0 (ldrb/lsls/asrs/beq
 *   @0x22b28..2e);
 *   **(GOT 0x793d0) (= 0x106758) == 2 (ldr r3,[r3]/ldr r3,[r3]/
 *   cmp @0x22b34..3a);
 *   gamePlayingKeyPressed(*(int*)*(GOT 0x79410) (= 0x1066fc))
 *   (ldr r0,[r3] @0x22b42; bl 0x4f75c @0x22b44; INDEX 0005f75c).
 *
 * keyReleased2 @ELF 0x22b58 (Ghidra 0x32b58, INDEX 00032b58 16):
 *   gate: *(u8*)*(GOT 0x79414) (= 0x1066eb) != 0 (ldrb/cmp/beq
 *   @0x22b60..64);
 *   **(GOT 0x793d0) (= 0x106758) == 2 (cmp @0x22b6e);
 *   gamePlayingKeyReleased(*(int*)*(GOT 0x79418) (= 0x10674c))
 *   (ldr r0,[r3] @0x22b78; bl 0x47274 @0x22b7a);
 *   SIEMPRE que el gate pase: *(u8*)0x1066eb = 0 (movs r3,#0;
 *   strb r3,[r4] @0x22b7e..80, fuera del if de status).
 */
#ifndef KEYEVT_H
#define KEYEVT_H

typedef struct KeyEventEnv {
    const signed char *pressed_flag;  /* *(GOT 0x7940c) = 0x106700 */
    unsigned char *release_flag;      /* *(GOT 0x79414) = 0x1066eb */
    const int *game_status;           /* **(GOT 0x793d0) = 0x106758 */
    const int *pressed_arg;           /* *(GOT 0x79410) = 0x1066fc */
    const int *released_arg;          /* *(GOT 0x79418) = 0x10674c */
    void (*game_playing_key_pressed)(int arg);   /* bl 0x4f75c */
    void (*game_playing_key_released)(int arg);  /* bl 0x47274 */
} KeyEventEnv;

/* keyPressed2 @0x22b20. */
void keyevt_pressed(const KeyEventEnv *env);

/* keyReleased2 @0x22b58. */
void keyevt_released(const KeyEventEnv *env);

#endif
