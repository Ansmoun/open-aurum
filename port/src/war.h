/* war.h — updateDrawWar @0x4eec4 (ELF; G = ELF + 0x10000; u269,
 * contract_combate §25; asm re-verificado insn a insn con capstone en
 * u289): tick por frame de la UI de guerra. Sin args. 428 B, 9 pasos:
 *
 *   1-2. Cola de anuncios de guerra (msgBase 0x110a3a; 3 lineas de
 *        0x32 bytes en 0x00/0x32/0x64; timers 0x110ad0 = {s32,+4,+8};
 *        struct de shift 0x110adc = {s32,+4,+8}): por cada timer i
 *        (sp0x10 avanza de 4 en 4 sobre el MISMO array r4):
 *        t <= 0x1d -> t++; t == 0x1e -> rotacion:
 *          i=0: line1 vacia -> line0 = 0, timer0 = 0x1f; si no:
 *            strcpy(line0, line1); shift[0] = shift[1];
 *            timer0 = timer1; line2 vacia -> line1 = 0, timer1++
 *            (sobre el valor ya copiado); si no: strcpy(line1, line2);
 *            shift[1] = shift[2]; timer1 = timer2; line2 = 0; timer2++.
 *          i=1: line2 vacia -> line1 = 0, timer1 = 0x1f; si no:
 *            strcpy(line1, line2); shift[1] = shift[2];
 *            timer1 = timer2; line2 = 0; timer2++.
 *          i=2: line2 = 0; timer2++.
 *        QUIRK: el slot recien vaciado SIEMPRE incrementa su timer
 *        (timer2++ tambien en la rama que lo acaba de copiar).
 *   3.   Anuncio parpadeante: si *(u8*)0x110a39 <= 0x7f:
 *        (*(u8*)0x110a38)-- (u8); si (s8)resultado <= 0 ->
 *        *(u8*)0x110a39 = 0xff.
 *   4.   bl 0x4ee18 (handleRemoveDropItem, tick de drops §16.3) +
 *        bl 0x48fa8 (updateShake §13.1).
 *   5.   Timer de evento (u16 0x10fee2, GOT 0x79a88): si (s16)v > 0 ->
 *        v = (u16)(v-1); si (s16)(*(base+0x90)) == 2 (base =
 *        *(u32*)0x11181c, ldrsh del COUNT de fabricación compartido)
 *        Y v == 5 -> putEvent(*(u32*)0x116508, 2, 0xd, 0, 0)
 *        (bl 0x245dc; r1 = 2 es el valor del record que pasó el cmp —
 *        contrato §25 lo omitía, corregido en u289).
 *   6.   (u8 0x10fee0): si (s8) > 0 -> -1 (u8).
 *   7.   (u16 0x110afe, toast de quest): si (s16) > 0 -> -1 (u16).
 *   8.   (u8 0x110af2): si (s8) > 0 -> -1 (u8); si llega a 0 ->
 *        *(u16*)(*(u32*)0x110af0) = 0xffff.
 *
 * Globals modelados como campos directos (divergencia documentada, tal
 * como el resto del port: el original guarda punteros en GOT). Hooks
 * inyectables para el golden; put_event usa la firma real de
 * event_put (event.h) con el board 0x116508 en event_env.
 */
#ifndef WAR_H
#define WAR_H

#define WAR_MSG_LINE_LEN 0x32

typedef struct WarEnv {
    unsigned char msg[3 * WAR_MSG_LINE_LEN]; /* 0x110a3a: line0 @0x00,
                                                line1 @0x32, line2 @0x64 */
    int line_timer[3];                       /* 0x110ad0 {+0,+4,+8} */
    int shift[3];                            /* 0x110adc {+0,+4,+8} */
    unsigned char announce_gate;             /* 0x110a39 (GOT 0x7938c) */
    unsigned char announce_cnt;              /* 0x110a38 (GOT 0x79390) */
    unsigned short event_timer;              /* 0x10fee2 (GOT 0x79a88) */
    unsigned char revive_state;              /* 0x10fee0 (GOT 0x7931c) */
    unsigned short toast_timer;              /* 0x110afe (GOT 0x79a34) */
    unsigned char shop_timer;                /* 0x110af2 (GOT 0x7954c) */
    unsigned short *shop_target;             /* *(0x110af0) (GOT 0x79548) */
    const unsigned char *unit_base;          /* *(0x11181c) (GOT 0x79318) */

    void (*remove_drop_item)(void);          /* 0x4ee18 */
    void (*update_shake)(void);              /* 0x48fa8 */
    void (*put_event)(void *ev, int p1, int p2, int p3, int p4); /* 0x245dc */
    void *event_env;                         /* *(u32*)0x116508 */

    int remove_drop_calls;
    int update_shake_calls;
    int put_event_calls;
    int last_put[4];
} WarEnv;

/* updateDrawWar @0x4eec4 */
void war_update_draw(WarEnv *env);

/* u309: settingDisplayTxt(str, color) @0x48ff8 — productor de la cola
 * msg/timer/shift (3 paginas de 0x32): escribe en la primera pagina con
 * primer byte a 0; si las 3 ocupadas, shift line0<-line1<-line2 y escribe
 * en la 2, con shift/timer desplazados y timer[2] = 0. */
void war_setting_display_txt(WarEnv *env, const char *str, int color);

#endif
