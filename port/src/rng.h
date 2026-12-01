/* rng.c — getRandom @0x7baf4, urand @0x7bace, decideRunByRandomRate
 * @0x7bb80 y getfluctuantNumber @0x7bbd4 (Ghidra; ELF = -0x10000, Thumb,
 * verificados instruccion por instruccion con capstone).
 *
 * Estado del generador (xorshift de 16 palabras, compartido por TODO el
 * juego):
 *   tabla u32[16] @ELF 0xb777c (.data, valores de archivo:
 *   20 10 1 c1 15d c8 324 929 caf 11ec d5c 16a9 926 b43 e00 573);
 *   indice u32 @ELF 0x1e9cfc (.bss, inicia 0).
 * xref_data.py: solo getRandom referencia ambas direcciones.
 *
 * urand @0x6bace: 3 llamadas a lrand48 (PLT 0x1ad88; .rel.plt:
 * lrand48 0x79f10, time 0x79f14, srand48 0x79f18) cosidas a 31 bits:
 *   ((c & 0x7f) << 24) | ((b & 0xfff) << 12) | (a & 0xfff).
 *
 * getRandom: si n > 0 re-siembra srand48(time(NULL) + ultimo estado) y
 * retorna urand() % n (abs del resto de __aeabi_idivmod @0x6bb68..70);
 * si n <= 0 retorna 0. El xorshift AVANZA SIEMPRE (0x6bb04..0x6bb52), con
 * o sin consumo de lrand48. NOTA: el original corre con time_t/srand48 de
 * 32 bits (ARM32); en un build de 64 bits la siembra time+estado queda en
 * 64 bits (srand48(long)) — misma secuencia lrand48, semilla distinta en
 * el bit alto del tiempo; contrato de tests: time() determinista.
 *
 * decideRunByRandomRate @0x6bb80 (fiel al asm):
 *   rand10000 = getRandom(10000);   lit@0x6bbd0 = 0x2710
 *   rate <= 0          -> 0          (0x6bb8e..90)
 *   rate > 100         -> 1          (0x6bb94..96)
 *   100 % rate != 0    -> rand10000 % (100/rate) == 0   (0x6bb98..b8)
 *   100 % rate == 0    -> rand10000 % 100 < rate        (0x6bbba..c6)
 *
 * getfluctuantNumber @0x6bbd4: n==0 -> 0; si no 1 + getRandom(n), y
 * decideRunByRandomRate(0x32) lo vuelve negativo (0x6bbe0..ec).
 */
#ifndef RNG_H
#define RNG_H

extern unsigned int rng_state_tab[16];   /* 0xb777c */
extern unsigned int rng_state_idx;       /* 0x1e9cfc */

int rng_get(int n);               /* getRandom @0x7baf4: [0, n) o 0 */
int rng_decide_rate(int rate);    /* decideRunByRandomRate @0x7bb80 */
int rng_fluctuant(int n);         /* getfluctuantNumber @0x7bbd4 */

#endif
