/* Port de GRP_Init @0x697b4 y callee (ver grpinit.h). Los 5 generadores de
 * tablas y el generador CRC son espejo insn a insn del ASM (u-BM5.73,
 * capstone); cada bucle cita su rango ELF. */
#include <string.h>

#include "grpinit.h"

static RayGrpInitState the_state;

RayGrpInitState *ray_grp_state(void)
{
    return &the_state;
}

/* @0x691a0: movs r0,#1; bx lr. */
int grp_is_touch_screen_support(void)
{
    return 1;
}

/* @0x691a4: strb r0,[r3] con r3 = *(GOT 0x79dd8) = 0x1d640c. */
void grp_set_touch_phone(int v)
{
    the_state.touch_phone = (uint8_t)v;
}

/* @0x691b2: ldrb r0,[r3] (cero-extendido). */
int grp_get_touch_phone(void)
{
    return the_state.touch_phone;
}

/* @0x691c8: str r0,[r3] con r3 = *(GOT 0x79ddc) = 0x1d6430. */
void grp_set_view_type(int v)
{
    the_state.view_type = v;
}

/* Generador @0x6be3c (0x30 bytes): r1 = indice 0..0xff, r2 = dato;
 * 8 pasadas de r7 = r2 & 1, r2 >>= 1, si r7 -> r2 ^= poly (word
 * @0x6be74 = 0xedb88320); store tabla[r1]. */
void grp_init_util_lib(void)
{
    uint32_t *t = the_state.crc_table;
    int r1;

    memset(t, 0, 0x400);
    for (r1 = 0; r1 < 0x100; r1++) {
        uint32_t r2 = (uint32_t)r1;
        int r0;

        for (r0 = 8; r0 != 0; r0--) {
            uint32_t r7 = r2 & 1u;

            r2 >>= 1;
            if (r7)
                r2 ^= 0xedb88320u;
        }
        t[r1] = r2;
    }
}

/* @0x69788 insn a insn: push {r4,r5,lr}; add r4,sp,#0xc -> a5;
 * +0x00 = (byte)a5, +0x04 = a6, +0x08 = a7, +0x0c = a8, +0x10 = a9,
 * +0x14 = r0, +0x18 = r1, +0x1c = r2, +0x20 = r3. */
void grp_set_buffer_effect(int r0, int r1, int r2, int r3,
                           int a5, int a6, int a7, int a8, int a9)
{
    RayGrpBufferEffect *b = &the_state.be;

    b->a5 = (uint8_t)a5;
    b->a6 = a6;
    b->a7 = a7;
    b->a8 = a8;
    b->a9 = a9;
    b->r0 = r0;
    b->r1 = r1;
    b->r2 = r2;
    b->r3 = r3;
}

/* Bucle t1 @0x69808..0x69852 (pasadas @0x69836..0x69846, filas
 * @0x69854..0x6982e, cuerpo @0x69812..0x69826): r5 = pasada*0x20
 * (hasta 0x400), r0 = -pasada (decrece 1 por pasada), acc r4 arranca
 * en r5 por fila y suma r0 por columna; v = fila + (acc >> 5) asrs,
 * clamp <= 0x1f; 32 filas x 32 words, cursor r6 += 0x1000 bytes. */
static void gen_t1(uint32_t *t)
{
    int32_t r5 = 0, r0 = 0;
    uint32_t *r6 = t;

    do {
        uint32_t *r1 = r6;
        int32_t r2 = 0;

        do {
            int32_t r4 = r5, r3 = 0;

            do {
                int32_t v = r2 + (r4 >> 5);

                if (v > 0x1f)
                    v = 0x1f;
                r1[r3 >> 2] = (uint32_t)v;
                r3 += 4;
                r4 += r0;
            } while (r3 != 0x80);
            r2++;
            r1 += 0x80 / 4;
        } while (r2 != 0x20);
        r6 += 0x1000 / 4;
        r5 += 0x20;
        r0--;
    } while (r5 != 0x400);
}

/* Bucle t2 @0x69848..0x6987c (pasadas @0x6987e..0x6988e, filas
 * @0x698a0..0x69876, cuerpo @0x6985a..0x6986e): r3 = pasada*0x20
 * (hasta 0x800), r5 = -pasada-1 (decrece 1 por pasada, arranca 0),
 * acc r4 arranca en r3 por fila y suma r5 por columna; v = fila +
 * (acc >> 5) asrs, clamp <= 0x3f; 64 filas x 32 words,
 * cursor r6 += 0x2000 bytes. */
static void gen_t2(uint32_t *t)
{
    int32_t r3 = 0, r5 = 0;
    uint32_t *r6 = t;

    do {
        uint32_t *r0 = r6;
        int32_t r1 = 0;

        do {
            int32_t r4 = r3, r2 = 0;

            do {
                int32_t v = r1 + (r4 >> 5);

                if (v > 0x3f)
                    v = 0x3f;
                r0[r2 >> 2] = (uint32_t)v;
                r2 += 4;
                r4 += r5;
            } while (r2 != 0x80);
            r1++;
            r0 += 0x80 / 4;
        } while (r1 != 0x40);
        r6 += 0x2000 / 4;
        r3 += 0x20;
        r5--;
    } while (r3 != 0x800);
}

/* Bucle t3 @0x69890..0x698c0 (setup por fila @0x698d2..0x698da, cuerpo
 * @0x698a6..0x698b4): fila r2 arranca 0 y resta 0x1f hasta -0x3e0
 * (32 filas); addend fijo 0x3c1 (word @0x6994c, ldr @0x698d2); acc
 * r5 arranca 0 y suma r1 por columna, con
 * r1 = -0x1f + numero_de_fila (adds r1,#1 @0x698bc); v = 0x1f -
 * ((r2 + 0x3c1 + r5) >> 5) asrs, SIN clamp; 32 words por fila. */
static void gen_t3(uint32_t *t)
{
    int32_t r1 = -0x1f, r2 = 0;
    const int32_t r6 = 0x1f;
    uint32_t *r0 = t;

    do {
        int32_t r7 = r2 + 0x3c1, r5 = 0, r3 = 0;

        do {
            int32_t v = r6 - ((r7 + r5) >> 5);

            r0[r3 >> 2] = (uint32_t)v;
            r3 += 4;
            r5 += r1;
        } while (r3 != 0x80);
        r2 -= 0x1f;
        r0 += 0x80 / 4;
        r1++;
    } while (r2 != -0x3e0);
}

/* Bucle t4 @0x698c2..0x698fa (setup por fila @0x698fc..0x69904, cuerpo
 * @0x698dc..0x698ee): fila r2 arranca 0 y resta 0x3f hasta -0xfc0
 * (64 filas); addend fijo 0xf81; acc r5 arranca 0 y suma r1 por
 * columna, con r1 = -0x3f + numero_de_fila (adds r1,#1 @0x698f6);
 * v = 0x3f - ((r2 + 0xf81 + r5) >> 6) asrs, SIN clamp; 64 words por
 * fila (cmp r3 vs 0x100 @0x698ec), cursor r0 += 0x100 bytes. */
static void gen_t4(uint32_t *t)
{
    int32_t r1 = -0x3f, r2 = 0;
    const int32_t r6 = 0x3f;
    uint32_t *r0 = t;

    do {
        int32_t r7 = r2 + 0xf81, r5 = 0, r3 = 0;

        do {
            int32_t v = r6 - ((r7 + r5) >> 6);

            r0[r3 >> 2] = (uint32_t)v;
            r3 += 4;
            r5 += r1;
        } while (r3 != 0x100);
        r2 -= 0x3f;
        r0 += 0x100 / 4;
        r1++;
    } while (r2 != -0xfc0);
}

/* Bucle t5 @0x69906..0x69920: r6 = 0..0x1fe0 paso 0x20 (256 pasadas);
 * store r0 = r6 / 0xff via blx __divsi3 0x6e9b8 (division con
 * signo truncada; ambos positivos aqui). */
static void gen_t5(uint32_t *t)
{
    int32_t r6 = 0;
    int i;

    for (i = 0; i < 256; i++) {
        t[i] = (uint32_t)(r6 / 0xff);
        r6 += 0x20;
    }
}

/* GRP_Init @0x697b4 insn a insn:
 *   0x697b8 bl isTouchScreenSupport (retorno ignorado por la ruta)
 *   0x697bc bl setTouchPhone con r0 = retorno anterior (= 1; NO hay
 *           movs entre ambas llamadas)
 *   0x697c2/0x697c4 setViewType(2)
 *   0x697d4 *(0x1d6424) = 0
 *   0x697da memset(0x1d6434, 0, 0x24) via blx 0x1ad10
 *   0x697de..0x697f4 GRP_SetBufferEffect(0,0,0,0, 0,0,-1,-1,-1)
 *   0x69800 memset(0x1d6458, 0, 0x44)
 *   0x69804 bl initUtil_LIB 0x6be78
 *   0x69808..0x69920 generacion t1,t2,t3,t4,t5
 * El .bss ya inicia a cero; el memset del bloque be es fiel al binario. */
void grp_init(void)
{
    RayGrpInitState *s = &the_state;
    int r0;

    r0 = grp_is_touch_screen_support();
    grp_set_touch_phone(r0);
    grp_set_view_type(2);
    s->zero_1d6424 = 0;
    memset(&s->be, 0, 0x24);
    grp_set_buffer_effect(0, 0, 0, 0, 0, 0, -1, -1, -1);
    memset(s->buf_1d6458, 0, 0x44);
    grp_init_util_lib();
    gen_t1(s->t1);
    gen_t2(s->t2);
    gen_t3(s->t3);
    gen_t4(s->t4);
    gen_t5(s->t5);
}
