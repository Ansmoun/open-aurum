/* Port de GRP_Init @0x697b4 (dynsym 0x697b5, ELF 0x697b4..0x6995c) y sus
 * callee, con el bloque de estado .bss que genera. Verificacion 1:1 contra
 * ASM con capstone (u-BM5.73, trazado fresco; coincide con
 * docs/c05_fase2_retrazado.md §63 u340 de ALFA, con 1 precision: el arg de
 * setTouchPhone es el RETORNO de isTouchScreenSupport, r0=1, porque no hay
 * movs intermedio entre 0x697b8 y 0x697bc).
 *
 * Layout .bss real del binario (contiguo, validado por los propios sizes
 * de los bucles):
 *   0x13100c  t5    256 words (rampa i*0x20/0xff)         1 KB
 *   0x13140c  t4    64 filas x 64 words (shift 6, 0xf81) 16 KB
 *   0x13540c  t3    32 filas x 32 words (shift 5, 0x3c1)  4 KB
 *   0x13640c  t2    64x64x32 words (clamp 0x3f)         512 KB
 *   0x1b640c  t1    32x32x32 words (clamp 0x1f)         128 KB
 *   0x1d640c  touchPhone (byte, setTouchPhone 0x691a4)
 *   0x1d6424  word a cero (str @0x697d4)
 *   0x1d6430  viewType (word, setViewType 0x691c8)
 *   0x1d6434  bloque GRP_SetBufferEffect 0x69788 (0x24 bytes)
 *   0x1d6458  buffer a cero (0x44 bytes)
 *   0x1e9d00  tabla CRC-32 (256 words, poly 0xedb88320, initUtil_LIB
 *             0x6be78 -> generador 0x6be3c)
 *
 * Las tablas t1..t4 son rampas geometricas de tintado de pantalla que
 * consumen los efectos por-BufOP (modos 4/5/6); su semantica de color no
 * se deduce del init: aqui se reproducen los bucles insn a insn.
 *
 * Los shifts aritmeticos (asrs) del ASM se escriben como shifts con signo
 * en C (int32_t), igual que en el resto del port.
 */
#ifndef GRPINIT_H
#define GRPINIT_H

#include <stdint.h>

/* Tablas generadas por GRP_Init (words). */
#define GRPINIT_T1_WORDS 32768   /* 32 pasadas x 32 filas x 32 */
#define GRPINIT_T2_WORDS 131072  /* 64 pasadas x 64 filas x 32 */
#define GRPINIT_T3_WORDS 1024    /* 32 filas x 32 */
#define GRPINIT_T4_WORDS 4096    /* 64 filas x 64 */
#define GRPINIT_T5_WORDS 256

/* Bloque @0x1d6434 que escribe GRP_SetBufferEffect @0x69788 (0x24 bytes):
 * 9 args -> (+0x00 byte a5, +0x04 a6, +0x08 a7, +0x0c a8, +0x10 a9,
 * +0x14 r0, +0x18 r1, +0x1c r2, +0x20 r3). GRP_BufferEffect @0x69968
 * toca +0x04/+0x08 (SetScale/SetAlpha) y +0x00. */
typedef struct {
    uint8_t  a5;
    uint8_t  pad01[3];
    int32_t  a6;    /* +0x04 */
    int32_t  a7;    /* +0x08 */
    int32_t  a8;    /* +0x0c */
    int32_t  a9;    /* +0x10 */
    int32_t  r0;    /* +0x14 */
    int32_t  r1;    /* +0x18 */
    int32_t  r2;    /* +0x1c */
    int32_t  r3;    /* +0x20 */
} RayGrpBufferEffect;

/* Estado .bss del bloque GRP_Init. Inicia a cero como el .bss real; los
 * huecos no escritos por ninguna ruta porteada (0x1d640d..0x1d6423,
 * 0x1d6428..0x1d642f) no se modelan. */
typedef struct {
    int32_t  view_type;                        /* 0x1d6430 */
    RayGrpBufferEffect be;                     /* 0x1d6434 (0x24) */
    uint8_t  buf_1d6458[0x44];                 /* 0x1d6458 */
    uint8_t  touch_phone;                      /* 0x1d640c */
    int32_t  zero_1d6424;                      /* 0x1d6424 */
    uint32_t t5[GRPINIT_T5_WORDS];             /* 0x13100c */
    uint32_t t4[GRPINIT_T4_WORDS];             /* 0x13140c */
    uint32_t t3[GRPINIT_T3_WORDS];             /* 0x13540c */
    uint32_t t2[GRPINIT_T2_WORDS];             /* 0x13640c */
    uint32_t t1[GRPINIT_T1_WORDS];             /* 0x1b640c */
    uint32_t crc_table[256];                   /* 0x1e9d00 */
} RayGrpInitState;

/* Singleton equivalente al .bss (inicia a cero). */
RayGrpInitState *ray_grp_state(void);

/* isTouchScreenSupport @0x691a0: movs r0,#1; bx lr (siempre 1). */
int grp_is_touch_screen_support(void);
/* setTouchPhone @0x691a4 / getTouchPhone @0x691b2: strb/ldrb sobre
 * *(GOT 0x79dd8) = 0x1d640c (ldrb: lectura cero-extendida). */
void grp_set_touch_phone(int v);
int grp_get_touch_phone(void);
/* setViewType @0x691c8: str word sobre *(GOT 0x79ddc) = 0x1d6430. */
void grp_set_view_type(int v);
/* initUtil_LIB @0x6be78: memset(tabla,0,0x400) + generador @0x6be3c
 * (CRC-32 reflejado, poly word @0x6be74 = 0xedb88320, 256 words). */
void grp_init_util_lib(void);
/* GRP_SetBufferEffect @0x69788: escribe el bloque 0x24 de arriba. */
void grp_set_buffer_effect(int r0, int r1, int r2, int r3,
                           int a5, int a6, int a7, int a8, int a9);
/* GRP_Init @0x697b4 insn a insn (ver grpinit.c para el orden exacto). */
void grp_init(void);

#endif
