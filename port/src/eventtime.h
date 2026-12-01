/* eventtime.h — cluster de play-time de eventos:
 *   startEventPlayTime   @ELF 0x261a8 (Ghidra 0x361a8)
 *   endEvenPlayTime      @ELF 0x261c8 (Ghidra 0x361c8; ya portado en
 *                        unitstatus.c como info_end_even_play_time)
 *   updateEventPlayTime  @ELF 0x2771c (Ghidra 0x3771c)
 *   getDrawEventTime     @ELF 0x2778c (Ghidra 0x3778c)
 *   getEventPlayTime     @ELF 0x2779c (Ghidra 0x3779c)
 *   getEventTotalPlayTime @ELF 0x277ac (Ghidra 0x377ac)
 *   getCurrentMilliseconds @ELF 0x6c050 (Ghidra 0x7c050)
 *
 * Struct de estado (verificada con capstone; GOT 0x7952c -> 0x10e940):
 *   +0x00  u8   flag "evento con timer activo" (getDrawEventTime la lee)
 *   +0x04  int  ticks restantes (getEventPlayTime; endEvenPlayTime la
 *               borra)
 *   +0x08  u64  timestamp del ultimo tick en ms (getCurrentMilliseconds)
 *   +0x10  int  total inicial (getEventTotalPlayTime)
 *
 * Semantica de updateEventPlayTime @0x2771c (capstone):
 *   st = *(int*)GOT[0x7952c]; si st[0] == 0 -> devuelve ms tal cual.
 *   now = getCurrentMilliseconds() (bl 0x6c050 @0x2772a); elapsed =
 *   now - *(u64*)(st+8) (subs/sbcs @0x27732..34). Tick si elapsed > 999:
 *   asm "cmp r1,#0; bgt tick; bne skip; r3 = 0x3e7; cmp r0, r3; bls skip"
 *   (lit@0x27780 = 0x3e7 = 999) — elapsed_hi > 0, o hi == 0 y lo > 999.
 *   Tick: now2 = getCurrentMilliseconds() OTRA VEZ (bl 0x6c050 @0x27742);
 *   count = *(int*)(st+4); *(u64*)(st+8) = now2; *(int*)(st+4) = count-1
 *   (0x27746..4e). Si count-1 <= 0 (cmp #0/bgt @0x27750; -1 tambien
 *   termina): local_10 = 0 y
 *     putEvent(*(int*)GOT[0x79420] (= 0x116508, EventEnv), 2, 0x10, 0x12, 0)
 *     (bl 0x245dc @0x27764; 5 args, el 5º en [sp] = 0 @0x27762)
 *     endEvenPlayTime() (bl 0x261c8 @0x27768)
 *     *(u8*)getCashDungeonPlayStruct() = 0 (bl 0x50d90 @0x2776c + strb
 *     @0x27772)
 *     *(u16*)*(int*)GOT[0x7953c] = 0 (GOT 0x7953c -> 0x110a16; strh r4
 *     @0x27778 con r4 = 0).
 *   Retorno CONCAT44(param_2, local_10): lo = 0 si termino, si no el ms
 *   de entrada; hi = param_2 (el asm recibe ms como u64 en r0/r1 y lo
 *   devuelve salvo fin de cuenta).
 *
 * getCurrentMilliseconds @0x6c050: gettimeofday(&tv, 0) (blx 0x1adac,
 * PLT) -> (s64)tv.tv_sec * 1000 (__muldi3 con 0x3e8 @0x6c062) +
 * tv.tv_usec / 1000 (__divsi3 CON signo @0x6c070, lit 0xfa<<2 = 0x3e8);
 * suma 64-bit con adcs @0x6c07a.
 *
 * En el motor start/update llaman a getCurrentMilliseconds directamente;
 * el port lo toma de env->get_ms (si es NULL usa eventtime_current_ms,
 * el port 1:1 de la funcion real).
 */
#ifndef EVENTTIME_H
#define EVENTTIME_H

#include <stdint.h>

typedef struct {
    unsigned char *st;        /* struct @0x10e940 (GOT 0x7952c) */
    int64_t (*get_ms)(void);  /* getCurrentMilliseconds @0x7c050 */
    void (*put_event)(int p1, int p2, int p3, int p4); /* putEvent, ev fijo */
    unsigned char *(*get_cash)(void); /* getCashDungeonPlayStruct @0x50d90 */
    unsigned short *u16_target; /* *(GOT 0x7953c) = 0x110a16 */
} EventTimeEnv;

/* startEventPlayTime @0x261a8: st[0]=1; st[4]=param; st[0x10]=param;
 * (u64)(st+8) = get_ms() (bl 0x6c050 @0x261b8). */
void eventtime_start(const EventTimeEnv *env, int param);

/* endEvenPlayTime @0x261c8: st[0]=0; *(int*)(st+4)=0 (0x261d0..d2). */
void eventtime_end(const EventTimeEnv *env);

/* getEventPlayTime @0x2779c: *(int*)(st+4) (GOT 0x7952c). */
int eventtime_get(const EventTimeEnv *env);

/* getEventTotalPlayTime @0x277ac: *(int*)(st+0x10) (GOT 0x7952c). */
int eventtime_get_total(const EventTimeEnv *env);

/* getDrawEventTime @0x2778c: (u8)st[0] (GOT 0x7952c; pdc **(...) es la
 * doble carga del GOT: ldr r3,[r3] luego ldrb [r3]). */
int eventtime_get_draw_flag(const EventTimeEnv *env);

/* updateEventPlayTime @0x2771c. */
uint64_t eventtime_update(uint64_t ms, const EventTimeEnv *env);

/* getCurrentMilliseconds @0x6c050 (port real, gettimeofday). */
int64_t eventtime_current_ms(void);

#endif
