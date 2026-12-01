/* alert.h \u2014 anillo de alertas de eventos (cola de popups):
 *   isAlert     @ELF 0x4b30c (Ghidra 0x5b30c)
 *   putNewAlert @ELF 0x4b350 (Ghidra 0x5b350)
 *   nextAlert   @ELF 0x4b3f0 (Ghidra 0x5b3f0)
 *
 * Estado (verificado con capstone + words del ELF):
 *   0x1107fc  u32 params[17]  (GOT 0x79a30 -> 0x1107fc; 0x1107fc+0x44 = 0x110840)
 *   0x110840  u8  types[17]   (GOT 0x79a2c -> 0x110840)
 *   0x110854  int writeIdx    (GOT 0x793c4 -> 0x110854; avanza putNewAlert)
 *   0x110858  int readIdx     (GOT 0x793c0 -> 0x110858; avanza nextAlert)
 *
 * putNewAlert @0x4b350: idx = *writeIdx; params[idx] = p1 (str @0x4b362);
 * types[idx] = (u8)p2 (strb @0x4b36a); *writeIdx = idx+1 (str @0x4b36e);
 * si idx+1 > 0x10 (cmp #0x10/ble @0x4b370) -> *writeIdx = 0. O sea 17
 * entradas (0..0x10) y wrap al llegar a 0x11.
 *
 * isAlert @0x4b30c: r = *readIdx (doble carga GOT: ldr r3,[r3]/ldr @0x4b314..16);
 * w = *writeIdx (0x4b31c..1e); si r == w devuelve 0 (movs r0,#0 @0x4b310,
 * pop @0x4b33c). Si r != w NO avanza readIdx: llama
 * setEventPopup((s8)types[r], params[r], r*4, params_base)
 * (ldrsb @0x4b32a, lsls #2 @0x4b32e, ldr [r2,r3] @0x4b334, bl 0x4af8c
 * @0x4b336) y devuelve 1.
 *
 * nextAlert @0x4b3f0: p = *(int*)0x110858; *p += 1; si > 0x10 -> 0
 * (0x4b3fa..04); n = *p (0x4b406); si n == *writeIdx (cmp @0x4b412,
 * cola vacia) devuelve 1 SIN popup (movs r0,#1 @0x4b40a). Si no, llama
 * setEventPopup((s8)types[n], params[n], n*4, params_base)
 * (0x4b41c..28) y devuelve 0 (movs r0,#0 @0x4b42c). Ojo: nextAlert
 * avanza el indice aunque la cola este vacia.
 *
 * setEventPopup @0x4af8c (dispatcher grande con getLocalizedString) es
 * hook del env; se portara como unidad aparte.
 */
#ifndef ALERT_H
#define ALERT_H

#include <stdint.h>

typedef struct AlertEnv {
    unsigned int *params;   /* 0x1107fc (GOT 0x79a30), u32[17] */
    unsigned char *types;   /* 0x110840 (GOT 0x79a2c), u8[17] */
    int *read_idx;          /* 0x110858 (GOT 0x793c0) */
    int *write_idx;         /* 0x110854 (GOT 0x793c4) */
    void (*set_event_popup)(int type, int param, int p3, int p4);
} AlertEnv;

/* isAlert @0x4b30c: 1 si readIdx != writeIdx (sin avanzar readIdx). */
int alert_is(const AlertEnv *env);

/* putNewAlert @0x4b350. */
void alert_put(const AlertEnv *env, int param, unsigned char type);

/* nextAlert @0x4b3f0: 1 si la cola quedo vacia tras avanzar. */
int alert_next(const AlertEnv *env);

#endif
