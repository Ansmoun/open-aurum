/* save.c — unidad 1 del sistema de guardado (M8, lane BRAVO).
 * Cada funcion cita su target ELF. Los offsets de campos de
 * writeDataUnit/writeDataItem salen del pseudocodigo de Ghidra
 * (extracted/pdc/writeDataUnit.c @0x6a8f6, writeDataItem.c @0x7370c)
 * y las semanticas de signo del asm (ldrsb/ldrsh/asrs). Ver
 * docs/contract_save.md.
 */
#include "save.h"
#include <stdio.h>
#include <string.h>

/* writeDataByte @ELF 0x49404: strb r0,[r1,r2]; pos++ @0x49416-1a. */
void save_write_data_byte(SaveCtx *s, int v)
{
    s->buf[s->pos] = (uint8_t)v;
    s->pos = s->pos + 1;
}

/* writeDataShort @ELF 0x49428: strb r0 + asrs #8 @0x49440-44; pos += 2
 * @0x49446-4a. */
void save_write_data_short(SaveCtx *s, int v)
{
    s->buf[s->pos] = (uint8_t)v;
    s->buf[s->pos + 1] = (uint8_t)(v >> 8); /* asrs aritmetico */
    s->pos = s->pos + 2;
}

/* writeDataInt @ELF 0x49470: bytes 0-3 con asrs #8/#0x10 y lsrs #0x18
 * @0x4948a-a0; pos += 4 @0x494a2-a6. */
void save_write_data_int(SaveCtx *s, uint32_t v)
{
    s->buf[s->pos] = (uint8_t)v;
    s->buf[s->pos + 1] = (uint8_t)((int32_t)v >> 8);
    s->buf[s->pos + 2] = (uint8_t)((int32_t)v >> 16);
    s->buf[s->pos + 3] = (uint8_t)(v >> 24);
    s->pos = s->pos + 4;
}

/* writeDataBoolean @ELF 0x498ec: cmp #1 @0x498fc; movs #0 si no;
 * strb @0x49902; pos++ @0x49904-08. */
void save_write_data_boolean(SaveCtx *s, int v)
{
    s->buf[s->pos] = (uint8_t)(v == 1);
    s->pos = s->pos + 1;
}

/* writeDataQuickSlot @ELF 0x49458: ldrsb [r4] -> byte @0x4945e;
 * ldrsh [r4,#2] -> short @0x49466. */
void save_write_data_quickslot(SaveCtx *s, const int8_t *qs)
{
    save_write_data_byte(s, qs[0]);
    save_write_data_short(s, (int16_t)((const int16_t *)(const void *)qs)[1]);
}

/* writeDataBuff @ELF 0x677bc: boolean(*p); int(p+4); int(p+8). */
void save_write_data_buff(SaveCtx *s, const uint8_t *r)
{
    save_write_data_boolean(s, r[0]);
    save_write_data_int(s, *(const uint32_t *)(const void *)(r + 4));
    save_write_data_int(s, *(const uint32_t *)(const void *)(r + 8));
}

/* writeDataUnit @ELF 0x6a8f6. Orden y offsets del pdc; los shorts via
 * ldrsh y los bytes via ldrsb (el almacenamiento trunca, misma
 * secuencia de bytes). Bloques writeDataBuff: 11 @+0xdc, 6 @+0x160,
 * 4 @+0x1a8, stride 0xc. */
void save_write_data_unit(SaveCtx *s, const uint8_t *u)
{
    int i;
    const int16_t *h = (const int16_t *)(const void *)u;

    save_write_data_short(s, h[1]);  /* +2  */
    save_write_data_short(s, h[2]);  /* +4  */
    save_write_data_byte(s, u[6]);
    save_write_data_byte(s, u[7]);
    save_write_data_short(s, h[4]);  /* +8  */
    save_write_data_byte(s, u[0xa]);
    save_write_data_byte(s, u[0xb]);
    save_write_data_byte(s, u[0xc]);
    save_write_data_byte(s, u[0xd]);
    save_write_data_byte(s, u[0xe]);
    save_write_data_byte(s, u[0xf]);
    save_write_data_byte(s, u[0x10]);
    save_write_data_byte(s, u[0x11]);
    save_write_data_int(s, *(const uint32_t *)(const void *)(u + 0x1c));
    save_write_data_int(s, *(const uint32_t *)(const void *)(u + 0x20));
    save_write_data_int(s, *(const uint32_t *)(const void *)(u + 0x24));
    save_write_data_int(s, *(const uint32_t *)(const void *)(u + 0x28));
    save_write_data_byte(s, u[0x2c]);
    save_write_data_byte(s, u[0x2d]);
    save_write_data_byte(s, u[0x2e]);
    save_write_data_short(s, h[0x18]); /* +0x30 */
    save_write_data_short(s, h[0x37]); /* +0x6e */
    save_write_data_short(s, h[0x38]); /* +0x70 */
    save_write_data_short(s, h[0x39]); /* +0x72 */
    save_write_data_short(s, h[0x3a]); /* +0x74 */
    save_write_data_short(s, h[0x3b]); /* +0x76 */
    save_write_data_short(s, h[0x3c]); /* +0x78 */
    save_write_data_short(s, h[0x3d]); /* +0x7a */
    save_write_data_short(s, h[0x3e]); /* +0x7c */
    save_write_data_short(s, h[0x3f]); /* +0x7e */
    save_write_data_short(s, h[0x40]); /* +0x80 */
    save_write_data_byte(s, u[0x82]);
    save_write_data_byte(s, u[0x83]);
    save_write_data_byte(s, u[0x84]);
    save_write_data_int(s, *(const uint32_t *)(const void *)(u + 0x88));
    save_write_data_int(s, *(const uint32_t *)(const void *)(u + 0x8c));
    save_write_data_short(s, h[0x48]); /* +0x90 */
    save_write_data_short(s, h[0x49]); /* +0x92 */
    save_write_data_short(s, h[0x4a]); /* +0x94 */
    save_write_data_byte(s, u[0x96]);
    save_write_data_byte(s, u[0x97]);
    save_write_data_int(s, *(const uint32_t *)(const void *)(u + 0xc0));
    save_write_data_int(s, *(const uint32_t *)(const void *)(u + 0xc4));

    for (i = 0; i < 0xb; i++) /* @0x6a99a-b0 */
        save_write_data_buff(s, u + i * 0xc + 0xdc);
    for (i = 0; i < 6; i++)   /* @0x6a9c2-d8 */
        save_write_data_buff(s, u + i * 0xc + 0x160);
    for (i = 0; i < 4; i++)   /* @0x6a9ea-ff */
        save_write_data_buff(s, u + i * 0xc + 0x1a8);
}

/* writeDataItem @ELF 0x7370c (stride 0x6a): 15 shorts, 9 bytes
 * (incluye +0x19/+0x1b/+0x1d entre los shorts) y 0x20 bytes desde
 * +0x2a. */
void save_write_data_item(SaveCtx *s, const uint8_t *it)
{
    int i;
    const int16_t *h = (const int16_t *)(const void *)it;

    save_write_data_short(s, h[0]);              /* +0     */
    save_write_data_short(s, h[1]);              /* +2     */
    save_write_data_byte(s, (int8_t)h[2]);       /* +4 (u16 low
                                                  * truncado a byte,
                                                  * como el (char) del
                                                  * pdc) */
    save_write_data_short(s, h[3]);              /* +6     */
    save_write_data_short(s, h[4]);              /* +8     */
    save_write_data_short(s, h[5]);              /* +0xa   */
    save_write_data_byte(s, (int8_t)h[6]);       /* +0xc   */
    save_write_data_short(s, h[7]);              /* +0xe   */
    save_write_data_short(s, h[8]);              /* +0x10  */
    save_write_data_byte(s, (int8_t)h[9]);       /* +0x12  */
    save_write_data_short(s, h[0xa]);            /* +0x14  */
    save_write_data_short(s, h[0xb]);            /* +0x16  */
    save_write_data_byte(s, (int8_t)h[0xc]);     /* +0x18  */
    save_write_data_byte(s, it[0x19]);
    save_write_data_byte(s, (int8_t)h[0xd]);     /* +0x1a  */
    save_write_data_byte(s, it[0x1b]);
    save_write_data_byte(s, (int8_t)h[0xe]);     /* +0x1c  */
    save_write_data_byte(s, it[0x1d]);
    save_write_data_short(s, h[0xf]);            /* +0x1e  */
    save_write_data_short(s, h[0x10]);           /* +0x20  */
    save_write_data_short(s, h[0x11]);           /* +0x22  */
    save_write_data_short(s, h[0x12]);           /* +0x24  */
    save_write_data_short(s, h[0x13]);           /* +0x26  */
    save_write_data_short(s, h[0x14]);           /* +0x28  */
    for (i = 0; i < 0x20; i++)                   /* +0x2a..0x49 */
        save_write_data_byte(s, it[0x2a + i]);
}

/* writeDataLong @ELF 0x496b8: 8 bytes del par (lo=r0, hi=r1), base
 * buf = *(GOT 0x79454) y pos = *(GOT 0x79468) (literales 0x2fd90/0x2fd98
 * via pc @0x496ba-ce); pos += 8 @0x498da-dc.
 *
 * Bytes 1:1 del asm:
 *   b0  @0x496d2-708  lo & 0xff (la rama negativa
 *                     ((0xffffff00|(b-1))+1) deja el byte igual).
 *   b1  @0x4970a-4e   ((m + lo) >> 8) & 0xff, m = (hi>>31)&0xff,
 *                     con carry en hi y correccion -1 si hi+C < 0.
 *   b2  @0x49750-96   igual con >> 0x10.
 *   b3  @0x49798-da   m = (hi>>31 logico)>>8 = 0x00ffffff si hi<0,
 *                     con >> 0x18.
 *   b4  @0x497dc-81e  (hi + C) & 0xff, C del (m + lo) con
 *                     m = (hi>>31 aritmetico); correccion -1 si < 0.
 *   b5  @0x49820-6a   m = (hi>>31)>>24 | (hi>>31)<<8 (0xffffffff si
 *                     hi<0); ((int)hi+C) >> 8 aritmetico.
 *   b6  @0x4986c-b6   igual con >> 0x10 / << 0x10.
 *   b7  @0x498b8-d4   m = (hi>>31)<<24 | (hi>>31)>>8; sin correccion
 *                     final (strb directo del asrs #0x18).
 *
 * QUIRK (documentado en docs/FALLOS.md): con hi < 0 el original NO
 * escribe el LE64 del par; el port reproduce la corrupcion exacta
 * (verificado: para hi >= 0 equivale a LE64, 0/100000 vectores difieren). */
void save_write_data_long(SaveCtx *s, uint32_t lo, int32_t hi)
{
    uint32_t hu = (uint32_t)hi;
    uint32_t m, sum, t, c, b;

    b = lo & 0xff;
    s->buf[s->pos] = (uint8_t)b;

    m = ((uint32_t)((int32_t)hu >> 31)) >> 24;
    sum = m + lo;
    c = (sum < m) ? 1u : 0u;
    t = hu + c;
    b = (sum >> 8) & 0xff;
    if ((int32_t)t < 0)
        b = (b - 1) & 0xff;
    s->buf[s->pos + 1] = (uint8_t)b;

    m = ((uint32_t)((int32_t)hu >> 31)) >> 16;
    sum = m + lo;
    c = (sum < m) ? 1u : 0u;
    t = hu + c;
    b = (sum >> 16) & 0xff;
    if ((int32_t)t < 0)
        b = (b - 1) & 0xff;
    s->buf[s->pos + 2] = (uint8_t)b;

    m = ((uint32_t)((int32_t)hu >> 31)) >> 8;
    sum = m + lo;
    c = (sum < m) ? 1u : 0u;
    t = hu + c;
    b = (sum >> 24) & 0xff;
    if ((int32_t)t < 0)
        b = (b - 1) & 0xff;
    s->buf[s->pos + 3] = (uint8_t)b;

    m = (uint32_t)((int32_t)hu >> 31);
    sum = m + lo;
    c = (sum < m) ? 1u : 0u;
    t = hu + c;
    b = t & 0xff;
    if ((int32_t)t < 0)
        b = (b - 1) & 0xff;
    s->buf[s->pos + 4] = (uint8_t)b;

    m = (((uint32_t)((int32_t)hu >> 31)) >> 24) |
        (((uint32_t)((int32_t)hu >> 31)) << 8);
    sum = m + lo;
    c = (sum < m) ? 1u : 0u;
    t = hu + c;
    b = ((uint32_t)((int32_t)t >> 8)) & 0xff;
    if ((int32_t)t < 0)
        b = (b - 1) & 0xff;
    s->buf[s->pos + 5] = (uint8_t)b;

    m = (((uint32_t)((int32_t)hu >> 31)) >> 16) |
        (((uint32_t)((int32_t)hu >> 31)) << 16);
    sum = m + lo;
    c = (sum < m) ? 1u : 0u;
    t = hu + c;
    b = ((uint32_t)((int32_t)t >> 16)) & 0xff;
    if ((int32_t)t < 0)
        b = (b - 1) & 0xff;
    s->buf[s->pos + 6] = (uint8_t)b;

    m = (((uint32_t)((int32_t)hu >> 31)) << 24) |
        (((uint32_t)((int32_t)hu >> 31)) >> 8);
    sum = m + lo;
    c = (sum < m) ? 1u : 0u;
    t = hu + c;
    b = ((uint32_t)((int32_t)t >> 24)) & 0xff;
    s->buf[s->pos + 7] = (uint8_t)b;

    s->pos = s->pos + 8;
}

/* canISave @ELF 0x34614: ldrsh r4,[r2,r1] vs ldrsh r0,[r3] (solo el
 * primer elemento de one); loop 0x102 bytes con adds #2 @0x34632-36;
 * movs #1 si no hay match @0x34638. */
int save_can_i_save(const SaveCtx *s)
{
    int i;

    for (i = 0; i < SAVE_CIS_ENTRIES; i++) {
        if (s->cis_arr[i] == s->cis_one[0])
            return 0;
    }
    return 1;
}

/* ===== unidad 2 ===== */

/* readDataByte @ELF 0x49a2c: ldrb [buf,pos] + lsls/asrs #0x18
 * @0x49a42-44; pos++ @0x49a3e-40. */
int save_read_data_byte(SaveCtx *s)
{
    int v = (int8_t)s->buf[s->pos];

    s->pos = s->pos + 1;
    return v;
}

/* readDataShort @ELF 0x49a50: ldrb [..,+1] asrs/lsls #0x18/#8 + orr
 * @0x49a62-6e; pos += 2 @0x49a66-70. */
int save_read_data_short(SaveCtx *s)
{
    int v = (int)(int8_t)s->buf[s->pos + 1] * 0x100 |
            (int)s->buf[s->pos];

    s->pos = s->pos + 2;
    return v;
}

/* readDataInt @ELF 0x49a94: ldrsb [..,+3] lsls #0x18 | b0 | b1<<8 |
 * b2<<0x10 @0x49aaa-c2; pos += 4 @0x49aae/0x49ab8. */
uint32_t save_read_data_int(SaveCtx *s)
{
    const uint8_t *p = s->buf + s->pos;
    uint32_t v = (uint32_t)(int32_t)(int8_t)p[3] << 24 |
                 (uint32_t)p[0] | (uint32_t)p[1] << 8 |
                 (uint32_t)p[2] << 16;

    s->pos = s->pos + 4;
    return v;
}

/* readDataBoolean @ELF 0x49c38: ldrsb + subs #1 + rsbs/adcs
 * @0x49c4c-52 = (v == 1); pos++ @0x49c40-42. */
int save_read_data_boolean(SaveCtx *s)
{
    int v = s->buf[s->pos] == 1;

    s->pos = s->pos + 1;
    return v;
}

/* readDataQuickSlot @ELF 0x49a7c: byte->[0], short->[2],
 * *(u16*)(qs+6) = 0 (pdc: *(undefined2 *)(param_1 + 6) = 0). */
void save_read_data_quickslot(SaveCtx *s, uint8_t *qs)
{
    int b = save_read_data_byte(s);
    int h = save_read_data_short(s);

    qs[0] = (uint8_t)b;
    *(uint16_t *)(void *)(qs + 2) = (uint16_t)h;
    *(uint16_t *)(void *)(qs + 6) = 0;
}

/* readDataBuff @ELF 0x677d4: boolean->[0], int->[4], int->[8]. */
void save_read_data_buff(SaveCtx *s, uint8_t *r)
{
    int b = save_read_data_boolean(s);
    uint32_t i4 = save_read_data_int(s);
    uint32_t i8 = save_read_data_int(s);

    r[0] = (uint8_t)b;
    *(uint32_t *)(void *)(r + 4) = i4;
    *(uint32_t *)(void *)(r + 8) = i8;
}

/* readDataUnit @ELF 0x6aace. Hooks loadMy* @0x5ab1e-0x5abb0 (condicion
 * adds #1 + beq = campo != -1; s16 con ldrsh en +4/+8, s8 con ldrsb en
 * el resto), ANTES de leer +0x11 @0x5abb4. */
void save_read_data_unit(SaveCtx *s, uint8_t *u)
{
    int16_t *h = (int16_t *)(void *)u;
    int i;

    h[1] = (int16_t)save_read_data_short(s);   /* +2  */
    h[2] = (int16_t)save_read_data_short(s);   /* +4  */
    u[6] = (uint8_t)save_read_data_byte(s);
    u[7] = (uint8_t)save_read_data_byte(s);
    h[4] = (int16_t)save_read_data_short(s);   /* +8  */
    u[0xa] = (uint8_t)save_read_data_byte(s);
    u[0xb] = (uint8_t)save_read_data_byte(s);
    u[0xc] = (uint8_t)save_read_data_byte(s);
    u[0xd] = (uint8_t)save_read_data_byte(s);
    u[0xe] = (uint8_t)save_read_data_byte(s);
    u[0xf] = (uint8_t)save_read_data_byte(s);
    u[0x10] = (uint8_t)save_read_data_byte(s);

    if (h[2] != -1)                            /* ldrsh +4 @0x5ab18-20 */
        s->load_my(SAVE_LMY_ANIM, u);          /* bl 0x59120 @0x5ab24 */
    if (h[4] != -1)                            /* ldrsh +8 @0x5ab28-2e */
        s->load_my(SAVE_LMY_BODY, u);          /* bl 0x59020 @0x5ab32 */
    if ((int8_t)u[7] != -1)                    /* ldrsb +7 @0x5ab36-3c */
        s->load_my(SAVE_LMY_HEAD, u);          /* bl 0x58fc8 @0x5ab40 */
    if ((int8_t)u[6] != -1)                    /* @0x5ab44-4e */
        s->load_my(SAVE_LMY_HELMET, u);
    if ((int8_t)u[0xa] != -1)                  /* @0x5ab52-5c */
        s->load_my(SAVE_LMY_SWORD, u);
    if ((int8_t)u[0xb] != -1)                  /* @0x5ab60-6a */
        s->load_my(SAVE_LMY_SHIELD, u);
    if ((int8_t)u[0xc] != -1)                  /* @0x5ab6e-78 */
        s->load_my(SAVE_LMY_ARMOR, u);
    if ((int8_t)u[0xd] != -1)                  /* @0x5ab7c-86 */
        s->load_my(SAVE_LMY_RHAND, u);
    if ((int8_t)u[0xe] != -1)                  /* @0x5ab8a-94 */
        s->load_my(SAVE_LMY_LHAND, u);
    if ((int8_t)u[0xf] != -1)                  /* @0x5ab98-a2 */
        s->load_my(SAVE_LMY_BOOTS, u);
    if ((int8_t)u[0x10] != -1)                 /* @0x5aba6-b0 */
        s->load_my(SAVE_LMY_ETC, u);

    u[0x11] = (uint8_t)save_read_data_byte(s);
    *(uint32_t *)(void *)(u + 0x1c) = save_read_data_int(s);
    *(uint32_t *)(void *)(u + 0x20) = save_read_data_int(s);
    *(uint32_t *)(void *)(u + 0x24) = save_read_data_int(s);
    *(uint32_t *)(void *)(u + 0x28) = save_read_data_int(s);
    u[0x2c] = (uint8_t)save_read_data_byte(s);
    u[0x2d] = (uint8_t)save_read_data_byte(s);
    u[0x2e] = (uint8_t)save_read_data_byte(s);
    h[0x18] = (int16_t)save_read_data_short(s); /* +0x30 */
    h[0x37] = (int16_t)save_read_data_short(s); /* +0x6e */
    h[0x38] = (int16_t)save_read_data_short(s); /* +0x70 */
    h[0x39] = (int16_t)save_read_data_short(s); /* +0x72 */
    h[0x3a] = (int16_t)save_read_data_short(s); /* +0x74 */
    h[0x3b] = (int16_t)save_read_data_short(s); /* +0x76 */
    h[0x3c] = (int16_t)save_read_data_short(s); /* +0x78 */
    h[0x3d] = (int16_t)save_read_data_short(s); /* +0x7a */
    h[0x3e] = (int16_t)save_read_data_short(s); /* +0x7c */
    h[0x3f] = (int16_t)save_read_data_short(s); /* +0x7e */
    h[0x40] = (int16_t)save_read_data_short(s); /* +0x80 */
    u[0x82] = (uint8_t)save_read_data_byte(s);
    u[0x83] = (uint8_t)save_read_data_byte(s);
    u[0x84] = (uint8_t)save_read_data_byte(s);
    *(uint32_t *)(void *)(u + 0x88) = save_read_data_int(s);
    *(uint32_t *)(void *)(u + 0x8c) = save_read_data_int(s);
    h[0x48] = (int16_t)save_read_data_short(s); /* +0x90 */
    h[0x49] = (int16_t)save_read_data_short(s); /* +0x92 */
    h[0x4a] = (int16_t)save_read_data_short(s); /* +0x94 */
    u[0x96] = (uint8_t)save_read_data_byte(s);
    u[0x97] = (uint8_t)save_read_data_byte(s);
    *(uint32_t *)(void *)(u + 0xc0) = save_read_data_int(s);
    *(uint32_t *)(void *)(u + 0xc4) = save_read_data_int(s);

    for (i = 0; i < 0xb; i++)
        save_read_data_buff(s, u + i * 0xc + 0xdc);
    for (i = 0; i < 6; i++)
        save_read_data_buff(s, u + i * 0xc + 0x160);
    for (i = 0; i < 4; i++)
        save_read_data_buff(s, u + i * 0xc + 0x1a8);
}

/* readDataItem @ELF 0x737e4; cola p[0x49] = 0 (pdc). */
void save_read_data_item(SaveCtx *s, uint8_t *it)
{
    uint16_t *h = (uint16_t *)(void *)it;
    int i;

    h[0] = (uint16_t)save_read_data_short(s);
    h[1] = (uint16_t)save_read_data_short(s);
    it[4] = (uint8_t)save_read_data_byte(s);   /* strb @+4 */
    h[3] = (uint16_t)save_read_data_short(s);
    h[4] = (uint16_t)save_read_data_short(s);
    h[5] = (uint16_t)save_read_data_short(s);
    it[0xc] = (uint8_t)save_read_data_byte(s); /* strb @+0xc */
    h[7] = (uint16_t)save_read_data_short(s);
    h[8] = (uint16_t)save_read_data_short(s);
    it[0x12] = (uint8_t)save_read_data_byte(s);
    h[0xa] = (uint16_t)save_read_data_short(s);
    h[0xb] = (uint16_t)save_read_data_short(s);
    it[0x18] = (uint8_t)save_read_data_byte(s);
    it[0x19] = (uint8_t)save_read_data_byte(s);
    it[0x1a] = (uint8_t)save_read_data_byte(s);
    it[0x1b] = (uint8_t)save_read_data_byte(s);
    it[0x1c] = (uint8_t)save_read_data_byte(s);
    it[0x1d] = (uint8_t)save_read_data_byte(s);
    h[0xf] = (uint16_t)save_read_data_short(s);
    h[0x10] = (uint16_t)save_read_data_short(s);
    h[0x11] = (uint16_t)save_read_data_short(s);
    h[0x12] = (uint16_t)save_read_data_short(s);
    h[0x13] = (uint16_t)save_read_data_short(s);
    h[0x14] = (uint16_t)save_read_data_short(s);
    for (i = 0; i < 0x20; i++)
        it[0x2a + i] = (uint8_t)save_read_data_byte(s);
    it[0x49] = 0;
}

/* decapData @ELF 0x4d4a0: guard 7 < size @0x4d4xx; p[0] con fixup de
 * signo (+0x100); byteToInt BE @p[4..7] (pos local 4); size = p[0] +
 * v*0x100; loop i=4..size-1: p[i] = p[i] ^ i ^ p[i%3] (idivmod(i,3)
 * blx 0x6ea94); checksum p[3] vs XOR acumulado. */
int save_decap_data(uint8_t *p, int size)
{
    int b0;
    int hi;
    int total;
    int i;
    uint8_t acc = 0;

    if (size <= 7)
        return 0;
    b0 = p[0];                                 /* if <0 +0x100 */
    hi = (int)(int8_t)p[7] << 24 |             /* byteToInt @0x6be10 */
         (int)p[4] | (int)p[5] << 8 | (int)p[6] << 16;
    total = b0 + hi * 0x100;
    if (total != size)
        return 0;
    for (i = 4; i < total; i++) {
        uint8_t b = (uint8_t)(p[i] ^ (uint8_t)i ^ p[i % 3]);

        p[i] = b;
        acc ^= b;
    }
    return p[3] == acc;
}

/* checkSaveFile @ELF 0x606d4: sprintf("save%d") @0x606fa (fmt @0x77150
 * via pool 0x6072c+0x606f6); MC_fsIsExist(name,1) bl 0x6c00e
 * @0x60702; == 0 (existe) -> movs #1 @0x60714; 3 existentes -> movs
 * #0 @0x60710. */
int save_check_save_file(SaveCtx *s)
{
    char name[16];
    int slot;

    for (slot = 0; slot < 3; slot++) {
        snprintf(name, sizeof name, "save%d", slot);
        if (s->file_exist(name))
            return 1;
    }
    return 0;
}

/* encapData @ELF 0x4cd5c. intToByte @0x6bdf6 inlined (pos local en
 * sp+0xc = 4 @0x4cd8c-94; escribe BIG-endian @0x6bdf6-704). El bucle
 * usa idivmod(i,3) blx 0x6ea94 @0x4cdb0 y el XOR acumulado en r7 con
 * el byte SIGNO-EXTENDIDO (lsls/asrs #0x18 @0x4cda6-a8). */
void save_encap_data(SaveCtx *s, uint8_t *p, uint32_t size)
{
    uint32_t b0 = size & 0x800000ffu;
    int32_t acc = 0;
    int pos = 4;
    uint32_t i;

    if ((int32_t)b0 < 0)                        /* bpl @0x4cd6c */
        b0 = (uint32_t)(((int32_t)b0 - 1) | (int32_t)0xffffff00) + 1u;
    p[0] = (uint8_t)b0;                         /* strb @0x4cd76 */
    p[1] = (uint8_t)(s->get_random(0x7f) + 1);  /* @0x4cd7a-80 */
    p[2] = (uint8_t)(s->get_random(0x7f) + 1);  /* @0x4cd84-8a */
    p[pos + 3] = (uint8_t)(((int32_t)size >> 8) >> 24);
    p[pos + 2] = (uint8_t)(((int32_t)size >> 8) >> 16);
    p[pos + 1] = (uint8_t)(((int32_t)size >> 8) >> 8);
    p[pos] = (uint8_t)((int32_t)size >> 8);
    pos = pos + 4;                              /* intToByte @0x6bdf6 */

    for (i = 4; i < size; i++) {                /* blt @0x4cdc0 */
        uint8_t b = p[i];
        int32_t sext = (int8_t)b;               /* lsls/asrs #0x18 */
        int j = (int)(i % 3u);                  /* idivmod r1 = i%3 */

        acc ^= sext;                            /* eors r7, r2 */
        p[i] = (uint8_t)(p[j] ^ b ^ (uint8_t)i);
                                                /* eors r3,r5; strb */
    }
    p[3] = (uint8_t)acc;                        /* strb r7 @0x4cdc4 */
}

/* ===== unidad 3: saveData @0x5cfb8 (Ghidra 0x5cfb8) ===== */

/* Obfuscated shorts: ldrh (u16) + adds K + lsls/asrs #0x10 =
 * (int16_t)(uint16_t)(v + K) @0x5d014-18 y similares. */
static int sd_obf_short(const uint16_t *p, int k)
{
    return (int16_t)(uint16_t)(*p + (uint16_t)k);
}

void save_save_data(SaveCtx *s, int slot, const SaveDataRefs *r)
{
    uint8_t *buf;
    const uint8_t *u;
    int16_t sv;
    int i;

    buf = (uint8_t *)s->mem_alloc(0x4e20);     /* malloc @0x5cfcc */
    s->buf = buf;                              /* *(0x7945c) @0x5cfd8 */
    s->pos = 8;                                /* *(0x79460) @0x5cfde */

    save_write_data_short(s, *(const int16_t *)(const void *)r->cur_map);
    u = (const uint8_t *)*r->unit_ref;
    save_write_data_unit(s, u);                /* @0x5cfec */
    save_write_data_byte(s, *r->b_794a4);      /* @0x5cff6 */
    save_write_data_byte(s, *r->b_79a8c);      /* @0x5d002 */

    save_write_data_short(s, sd_obf_short(r->obf_79708, 0x7b));
    save_write_data_short(s, sd_obf_short(r->obf_797a8, 0x141));
    save_write_data_short(s, sd_obf_short(r->obf_79710, 0xde));
    save_write_data_short(s, sd_obf_short(r->obf_797ac, 0x6f));
    save_write_data_short(s, sd_obf_short(r->obf_79718, 0x14d));
    save_write_data_short(s, sd_obf_short(r->obf_797b0, 0xd3));
    save_write_data_short(s, sd_obf_short(r->obf_79720, 0x138));
    save_write_data_short(s, sd_obf_short(r->obf_797b4, 0x70));

    save_write_data_short(s, *r->s16_797c0);   /* @0x5d096 */
    save_write_data_short(s, *r->s16_797b8);   /* @0x5d0a0 */
    save_write_data_short(s, *r->s16_797c4);   /* @0x5d0ac */
    save_write_data_short(s, *r->s16_797bc);   /* @0x5d0ba */
    save_write_data_short(s, *r->s16_797c8);   /* @0x5d0c8 */

    save_write_data_int(s, (uint32_t)(*r->i32_79a90 + 0xc34));
    save_write_data_int(s, (uint32_t)(*r->i32_79a94 + 0x10e5));
    save_write_data_int(s, (uint32_t)(*r->i32_79380 + 0x4da));

    for (i = 0; i < 0x11; i++)                 /* @0x5d0fc */
        save_write_data_boolean(s, r->b11_795a4[i]);
    save_write_data_boolean(s, r->b2_795a8[0]);  /* @0x5d112 */
    save_write_data_boolean(s, r->b2_795a8[1]);  /* @0x5d118 */

    for (i = 0; i < 0x70; i++)                 /* @0x5d11e */
        save_write_data_item(s, r->it70_792e8 + i * 0x6a);
    for (i = 0; i < 0x20; i++)                 /* @0x5d12e */
        save_write_data_item(s, r->it20_7961c + i * 0x6a);
    for (i = 0; i < 0x30; i++)                 /* @0x5d146 */
        save_write_data_item(s, r->it30_79314 + i * 0x6a);
    for (i = 0; i < 8; i++)                    /* @0x5d160 */
        save_write_data_item(s, r->it8_795c0 + i * 0x6a);

    for (i = 0; i < 0x62; i++)                 /* @0x5d17e */
        save_write_data_byte(s, r->by62_795ec[i]);
    for (i = 0; i < 6; i++)                    /* @0x5d190 */
        save_write_data_byte(s, r->by6_79550[i]);
    for (i = 0; i < 6; i++) {                  /* 6 registros de 3 @0x5d1a2 */
        save_write_data_byte(s, r->rec3_79590[i * 3]);
        save_write_data_byte(s, r->rec3_79590[i * 3 + 1]);
        save_write_data_byte(s, r->rec3_79590[i * 3 + 2]);
    }
    save_write_data_byte(s, *r->b_7958c);      /* @0x5d1cc */

    for (i = 0; i < 0x22; i++)                 /* @0x5d1da */
        save_write_data_boolean(s, r->b22_794c0[i]);
    for (i = 0; i < 0xa7; i++)                 /* @0x5d1ea */
        save_write_data_short(s, r->s16a7_7949c[i]);

    save_write_data_short(s, *r->cnt_79424);   /* count @0x5d204 */
    for (i = 0; i < *r->cnt_79424; i++)        /* @0x5d2b8-ca */
        save_write_data_short(s, r->cntd_79670[i]);

    for (i = 0; i < 8; i++)                    /* @0x5d2ce */
        save_write_data_quickslot(s, (const int8_t *)(const void *)(r->qs8_795c4 + i * 0xa));
    for (i = 0; i < 0xa0; i++)                 /* @0x5d2ea */
        save_write_data_short(s, r->s16a0_79498[i]);
    for (i = 0; i < 0x1e; i++)                 /* @0x5d304 */
        save_write_data_boolean(s, r->b1e_794b8[i]);
    save_write_data_byte(s, *r->b_79360);      /* @0x5d316 */
    for (i = 0; i < 9; i++)                    /* @0x5d324 */
        save_write_data_boolean(s, r->b9_79864[i]);
    save_write_data_short(s, *r->s16_79580);   /* @0x5d334 */
    save_write_data_short(s, *r->s16_79584);   /* @0x5d340 */
    save_write_data_short(s, *r->s16_79588);   /* @0x5d34c */
    save_write_data_boolean(s, *r->bl_7957c);  /* @0x5d35a */
    save_write_data_byte(s, *r->b_796c4);      /* @0x5d364 */
    save_write_data_byte(s, *r->b_79a98);      /* @0x5d370 */
    save_write_data_boolean(s, *r->bl_794bc);  /* @0x5d37c */
    save_write_data_byte(s, 1);                /* const @0x5d386 */

    for (i = 0x30; i < 0x60; i++)              /* cola @0x5d38c */
        save_write_data_item(s, r->it30_79314 + i * 0x6a);

    /* metadata del slot @0x5d39e-3e4 */
    sv = *(const int16_t *)(const void *)(u + 0x90);
    r->meta_79870[slot] = sv;                  /* strh [r2, r1] @0x5d3b6 */
    r->meta_79264[slot] = (int32_t)sv;         /* asrs #0x10 @0x5d3ba */
    r->meta_79260[slot] = *(const uint32_t *)(const void *)(u + 0x88);
    r->meta_792a8[slot] = (uint8_t)*r->b_794a4; /* strb [r3, r6] @0x5d3d8 */
    r->meta_79278[slot] =
        *(const uint16_t *)(const void *)r->cur_map; /* strh @0x5d3e4 */

    {
        char name[16];
        snprintf(name, sizeof name, "save%d", slot); /* fmt @0x77150 */
        save_encap_data(s, buf, (uint32_t)s->pos);   /* @0x5d3fc */
        s->file_save_ns(name, buf, s->pos);          /* @0x5d406 */
    }
    s->mem_free(buf);                          /* MC_knlFree @0x5d40c */
    s->save_gem_data(*r->gem_ref);             /* @0x5d410 */
    s->share_save_data();                      /* ret descartado @0x5d41e */
}

/* busqueda del primer item con id -1 (ldrsh + adds #1 @0x5dc1e-22):
 * si encuentra, *cnt = indice; si no, *cnt conserva la capacidad. */
static void ld_first_free(const uint8_t *arr, int cap, uint8_t *cnt)
{
    int i;

    for (i = 0; i < cap; i++) {
        if (*(const int16_t *)(const void *)(arr + i * 0x6a) == -1) {
            *cnt = (uint8_t)i;
            return;
        }
    }
}

/* loadData @ELF 0x4d9b0. Base GOT r5 = lit@0x4dcb4 (0x2c4e6) +
 * pc 0x4d9ce = 0x79eb4. */
int save_load_data(SaveCtx *s, int slot, const LoadDataRefs *r)
{
    uint8_t *buf;
    char *name;
    void *unit;
    int f1c, f20, f24, f28;
    uint16_t a, b;
    uint32_t u;
    int v, i, ok;

    buf = (uint8_t *)s->mem_alloc(0x4e20);     /* malloc @0x5d9b6 */
    memset(buf, 0, 0x4e20);                    /* bl 0x2ad10 @0x5d9c4 */
    s->buf = buf;                              /* *(0x7945c) @0x5d9d4 */
    s->pos = 8;                                /* *(0x79460) @0x5d9da */
    name = *r->name_ref;                       /* *(0x7922c) @0x5d9e0 */
    sprintf(name, "save%d", slot);             /* fmt @0x77150 @0x5d9dc */
    s->file_load_ns(name, buf);                /* bl 0x6c220 @0x5d9ec */
    v = s->file_ns_size(name);                 /* bl 0x6c240 @0x5d9f4 */
    ok = save_decap_data(buf, v);              /* bl 0x4d4a0 @0x5d9fc */
    if (ok == 0)
        goto fail;

    v = save_read_data_short(s);               /* @0x5da06 */
    *r->map_79328 = (int16_t)v;                /* strh @0x5da10 */
    *r->cur_map = (int16_t)v;                  /* strh @0x5da16 */
    *r->flag_794c4 = 1;                        /* strb @0x5da1c */
    unit = s->get_unit_from_pool();            /* bl 0x46dc0 @0x5da1e */
    *r->unit_slot = unit;                      /* str @0x5da26 */
    save_read_data_unit(s, (uint8_t *)unit);   /* bl 0x5aace @0x5da28 */
    *r->b_794a4 = (int8_t)save_read_data_byte(s);  /* @0x5da34 */
    *r->b_79a8c = (int8_t)save_read_data_byte(s);  /* @0x5d03e */

    a = (uint16_t)(save_read_data_short(s) - 0x7b); /* @0x5da40-52 */
    *r->obf_79708 = a;
    if (a > 0x190)                             /* cmp #0xc8*2 @0x5da56 */
        goto fail;
    b = (uint16_t)(save_read_data_short(s) - 0x141); /* subs #0x42,#0xff */
    *r->obf_797a8 = b;
    if (b > 0x3e7)                             /* lit 0x3e7 @0x5da6c */
        goto fail;
    *r->sum_795f4 = (int16_t)(uint16_t)(a + b); /* @0x5da72-7c */

    a = (uint16_t)(save_read_data_short(s) - 0xde); /* @0x5da7e-8e */
    *r->obf_79710 = a;
    if (a > 0x190)                             /* @0x5da90-96 */
        goto fail;
    b = (uint16_t)(save_read_data_short(s) - 0x6f); /* @0x5da98-aa */
    *r->obf_797ac = b;
    if (b > 0x3e7)                             /* @0x5daaa-ac */
        goto fail;
    *r->sum_795f8 = (int16_t)(uint16_t)(a + b); /* @0x5daae-b8 */

    a = (uint16_t)(save_read_data_short(s) - 0x14d); /* @0x5daba-cc */
    *r->obf_79718 = a;
    if (a > 0x190)                             /* @0x5dace-d4 */
        goto fail;
    b = (uint16_t)(save_read_data_short(s) - 0xd3); /* @0x5dad6-e6 */
    *r->obf_797b0 = b;
    if (b > 0x3e7)                             /* @0x5dae8-ea */
        goto fail;
    *r->sum_795fc = (int16_t)(uint16_t)(a + b); /* @0x5daec-f6 */

    a = (uint16_t)(save_read_data_short(s) - 0x138); /* @0x5daf8-0a */
    *r->obf_79720 = a;
    if (a > 0x190)                             /* @0x5db0c-12 */
        goto fail;
    b = (uint16_t)(save_read_data_short(s) - 0x70); /* @0x5db14-24 */
    *r->obf_797b4 = b;
    if (b > 0x3e7)                             /* @0x5db26-8 */
        goto fail;
    *r->sum_79600 = (int16_t)(uint16_t)(a + b); /* @0x5db2e-3a */

    *r->s16_797c0 = (int16_t)save_read_data_short(s); /* @0x5db3c */
    *r->s16_797b8 = (int16_t)save_read_data_short(s); /* @0x5db46 */
    *r->s16_797c4 = (int16_t)save_read_data_short(s); /* @0x5db50 */
    *r->s16_797bc = (int16_t)save_read_data_short(s); /* @0x5db5a */
    *r->s16_797c8 = (int16_t)save_read_data_short(s); /* @0x5db64 */

    u = save_read_data_int(s) + 0xfffff3ccu;   /* adds @0x5db78 */
    *r->i32_79a90 = u;
    if (u > 0x1869f)                           /* lit @0x4dd14 @0x5db7c */
        goto fail;
    u = save_read_data_int(s) + 0xffffef1bu;   /* @0x5db80-86 */
    *r->i32_79a94 = u;
    if (u > 0x1869f)                           /* @0x5db8e-90 */
        goto fail;
    u = save_read_data_int(s) + 0xfffffb26u;   /* @0x5dba8-b6 */
    *r->i32_79380 = u;
    if (u > 0x77359400u)                       /* lit @0x4dd44 @0x5dbba */
        goto fail;

    for (i = 0; i < 0x11; i++)                 /* @0x5dbd2-e0 */
        r->b11_795a4[i] = (uint8_t)save_read_data_boolean(s);
    r->b2_795a8[0] = (uint8_t)save_read_data_boolean(s); /* @0x5dbe2 */
    r->b2_795a8[1] = (uint8_t)save_read_data_boolean(s); /* @0x5dbec */

    *r->cnt70_792e4 = 0x70;                    /* @0x5dbf4-fa */
    for (i = 0; i < 0x70; i++)                 /* @0x5dc04-16 */
        save_read_data_item(s, r->it70_792e8 + i * 0x6a);
    ld_first_free(r->it70_792e8, 0x70, r->cnt70_792e4); /* @0x5dc18-30 */

    *r->cnt20_794ac = 0x20;                    /* @0x5dc34-3a */
    for (i = 0; i < 0x20; i++)                 /* @0x5dc44-56 */
        save_read_data_item(s, r->it20_7961c + i * 0x6a);
    ld_first_free(r->it20_7961c, 0x20, r->cnt20_794ac); /* @0x5dc58-70 */

    *r->cnt30_794b0 = 0x30;                    /* @0x5dc72-78 */
    for (i = 0; i < 0x30; i++)                 /* @0x5dc84-9a */
        save_read_data_item(s, r->it30_79314 + i * 0x6a);
    ld_first_free(r->it30_79314, 0x30, r->cnt30_794b0); /* @0x5dc9c-ae */

    unit = *r->unit_slot;                      /* @0x5dd70 */
    f1c = *(int *)(const void *)((const uint8_t *)unit + 0x1c);
    f20 = *(int *)(const void *)((const uint8_t *)unit + 0x20);
    f24 = *(int *)(const void *)((const uint8_t *)unit + 0x24);
    f28 = *(int *)(const void *)((const uint8_t *)unit + 0x28);

    *r->cnt8_79aac = 8;                        /* @0x5dd86-8a */
    for (i = 0; i < 8; i++) {                  /* @0x5dd94-c4 */
        save_read_data_item(s, r->it8_795c0 + i * 0x6a);
        if (*(const int16_t *)(const void *)(r->it8_795c0 + i * 0x6a) >= 0)
            s->wear_item_with_data(unit, r->it8_795c0 + i * 0x6a,
                                   (int)(int8_t)i); /* bl 0x665e0 */
    }
    ld_first_free(r->it8_795c0, 8, r->cnt8_79aac); /* @0x5ddc6-e2 */

    for (i = 0; i < 0x62; i++)                 /* @0x5dde4-f2 */
        r->by62_795ec[i] = (uint8_t)save_read_data_byte(s);
    for (i = 0; i < 6; i++)                    /* @0x5ddf4-0x5de04 */
        r->by6_79550[i] = (uint8_t)save_read_data_byte(s);
    for (i = 0; i < 6; i++) {                  /* 6 registros de 3 */
        r->rec3_79590[i * 3] = (uint8_t)save_read_data_byte(s);
        r->rec3_79590[i * 3 + 1] = (uint8_t)save_read_data_byte(s);
        r->rec3_79590[i * 3 + 2] = (uint8_t)save_read_data_byte(s);
    }
    *r->b_7958c = (int8_t)save_read_data_byte(s); /* @0x5de26-2e */

    if (*(int *)(const void *)((const uint8_t *)unit + 0x1c) < f1c &&
        f20 == *(int *)(const void *)((const uint8_t *)unit + 0x20))
        *(int *)(void *)((uint8_t *)unit + 0x1c) = f1c; /* @0x5de30-48 */
    if (*(int *)(const void *)((const uint8_t *)unit + 0x24) < f24 &&
        f28 == *(int *)(const void *)((const uint8_t *)unit + 0x28))
        *(int *)(void *)((uint8_t *)unit + 0x24) = f24; /* @0x5de4a-5a */

    *r->cnt22_79ab0 = 0;                       /* @0x5de5e-62 */
    for (i = 0; i < 0x22; i++) {               /* @0x5de64-7c */
        v = save_read_data_boolean(s);
        r->b22_794c0[i] = (uint8_t)v;
        if (v != 0)
            (*r->cnt22_79ab0)++;               /* @0x5de72-76 */
    }
    for (i = 0; i < 0xa7; i++)                 /* @0x5de7e-92 */
        r->s16a7_7949c[i] = (int16_t)save_read_data_short(s);

    v = save_read_data_short(s);               /* count @0x5de94 */
    *r->cnt_79424 = (int16_t)v;
    for (i = 0; i < v; i++)                    /* @0x5dea2-b6 */
        r->cntd_79670[i] = (int16_t)save_read_data_short(s);

    for (i = 0; i < 8; i++) {                  /* @0x5deb8-da */
        save_read_data_quickslot(s, r->qs8_795c4 + i * 0xa);
        s->reset_slot_sum((int)(int8_t)i);     /* bl 0x284cc @0x5ded4 */
    }
    for (i = 0; i < 0xa0; i++)                 /* @0x5dedc-f0 */
        r->s16a0_79498[i] = (int16_t)save_read_data_short(s);
    for (i = 0; i < 0x1e; i++)                 /* @0x5def2-0x5df02 */
        r->b1e_794b8[i] = (uint8_t)save_read_data_boolean(s);
    *r->b_79360 = (int8_t)save_read_data_byte(s); /* @0x5df04 */
    for (i = 0; i < 9; i++)                    /* @0x5df10-1e */
        r->b9_79864[i] = (uint8_t)save_read_data_boolean(s);
    *r->s16_79580 = (int16_t)save_read_data_short(s); /* @0x5df20 */
    *r->s16_79584 = (int16_t)save_read_data_short(s); /* @0x5df2a */
    *r->s16_79588 = (int16_t)save_read_data_short(s); /* @0x5df34 */
    *r->bl_7957c = (uint8_t)save_read_data_boolean(s); /* @0x5df3e */
    *r->b_796c4 = (int8_t)save_read_data_byte(s); /* @0x5df48 */
    *r->b_79a98 = (int8_t)save_read_data_byte(s); /* @0x5df52 */
    *r->bl_794bc = (uint8_t)save_read_data_boolean(s); /* @0x5df5c */

    v = save_read_data_byte(s);                /* @0x5df66 */
    if (v == 1) {                              /* cmp #1 @0x5df6a */
        *r->cnt30_794b0 = 0x60;                /* @0x5df6e-76 */
        for (i = 0x30; i < 0x60; i++)          /* @0x5df7e-8e */
            save_read_data_item(s, r->it30_79314 + i * 0x6a);
        ld_first_free(r->it30_79314, 0x60, r->cnt30_794b0);
    }

    s->reset_my_stat(unit);                    /* bl 0x5d174 @0x5dfae */
    s->mem_free(buf);                          /* bl 0x6bfc4 @0x5dfb6 */
    s->load_gem_data_from_file();              /* bl 0x4d510 @0x5dfbc */
    return (s->share_load_data() != 0);        /* subs/sbcs @0x5dfc4-c8 */

fail:
    s->set_game_play_status(1);                /* bl 0x22850 @0x5dbc0 */
    s->set_game_status_game_menu(0x18);        /* bl 0x29eac @0x5dbc4 */
    s->mem_free(buf);                          /* bl 0x6bfc4 @0x5dbca */
    return 0;
}

/* ===== unidad 6: saveList @ELF 0x494b4 / loadList @ELF 0x49acc =====
 * Lista de procesos de items ("list" @0x7cd70 via GOT 0x799cc). Mismo
 * stream que saveData (buf = *(GOT 0x7945c), pos = *(GOT 0x79460));
 * malloc(1000) local (0xfa<<2 @0x494ce-d4 / @0x49ae4-a8). */

#define SAVE_LIST_NAME "list"

/* saveList @0x494b4. Orden 1:1 del asm:
 *   getCurrentTime @0x47d28 (bl @0x494ba) llena time5 (0x10fff0);
 *   list[idx*5 + j] = time5[j] @0x494cc-ee (idx = (s8)*idx ldrsb);
 *   pos = 0 @0x49504 (tras el malloc, que fija buf @0x494fc);
 *   3x short((u16)(s16a[i] + 0xd)) @0x4950e-18, byte(bya[i])
 *   @0x4951c-22, short(s16b[i]) @0x49526-2e;
 *   list[0x3c..0x78] -> 15 writeDataInt @0x49536-52;
 *   3x (pair1[i], pair2[i]) @0x49554-6e;
 *   3x (q_a+0xc99 @0x49576-7c, q_b+0x1b0 @0x49584-8a (0xb1+0xff),
 *       q_c+0x144 @0x49592-98 (0x45+0xff), q_d+0x52c @0x495a0-a8);
 *   byte(idx) @0x495b0-b6;
 *   FILE_SaveNSData("list", buf, pos) @0x495c6 (bl 0x6c214); free
 *   @0x495ca (bl 0x6bfc4). */
void save_save_list(SaveCtx *s, const SaveListRefs *r)
{
    int i;
    int idx;

    s->get_time(r->time5);
    idx = *r->idx;
    for (i = 0; i < 5; i++)
        r->list[(uint32_t)idx * 5 + (uint32_t)i] = r->time5[i];

    s->buf = (uint8_t *)s->mem_alloc(1000);
    s->pos = 0;

    for (i = 0; i < 3; i++) {
        save_write_data_short(s,
            (int16_t)(uint16_t)((uint32_t)r->s16a[i] + 0xd));
        save_write_data_byte(s, r->bya[i]);
        save_write_data_short(s, r->s16b[i]);
    }
    for (i = 0; i < 15; i++)
        save_write_data_int(s, r->list[0xf + (uint32_t)i]);
    for (i = 0; i < 3; i++) {
        save_write_data_int(s, r->pair1[i]);
        save_write_data_int(s, r->pair2[i]);
    }
    for (i = 0; i < 3; i++) {
        save_write_data_int(s, r->q_a[i] + 0xc99);
        save_write_data_int(s, r->q_b[i] + 0x1b0);
        save_write_data_int(s, r->q_c[i] + 0x144);
        save_write_data_int(s, r->q_d[i] + 0x52c);
    }
    save_write_data_byte(s, *r->idx);
    s->file_save_ns(SAVE_LIST_NAME, s->buf, s->pos);
    s->mem_free(s->buf);
}

/* loadList @0x49acc. Si el fichero NO existe (MC_fsIsExist != 0,
 * bl @0x49ada) llama a saveList @0x49bec y retorna el parametro (el
 * asm devuelve r0/r1 residuales; successSaveFileDownload descarta el
 * retorno). Si existe: stream = malloc(1000) @0x49ae8-b4, pos = 0
 * @0x49afc, FILE_LoadNSData @0x49afe; y en el ORDEN del asm:
 *   3x u16(v - 0xd) con cap (u16(v-0xd) > 200 -> 1) @0x49b06-1e,
 *      byte @0x49b20-4, s16 crudo @0x49b26-30 (r5 += 2 hasta 6);
 *   list[0x3c..0x78] <- 15 readDataInt @0x49b38-56;
 *   3x (pair1, pair2) @0x49b5c-76;
 *   3x @0x49b78-d8: q_a = v - 0xc99 (lit 0xfffff367) con guarda <0;
 *      q_b = v - 0x1b0 SIN guarda; chequeo de q_c[i] VIEJO <0
 *      @0x49ba0-4 (antes de sobreescribir); q_c = v - 0x144 con
 *      guarda; q_d = v - 0x52c (lit 0xfffffad4) con guarda. En guarda
 *      fallida: setGamePlayStatus(1) @0x22850 + setGameStatusGameMenu
 *      (0x18) @0x29eac y NO lee mas;
 *   byte(idx) @0x49bda-e2 (solo si no hubo error);
 *   free @0x49be4 (bl 0x6bfc4) en TODOS los caminos de carga. */
long long save_load_list(SaveCtx *s, const SaveListRefs *r, long long pass)
{
    uint8_t *buf;
    int i;
    int32_t v;

    if (s->file_exist(SAVE_LIST_NAME) == 0) {
        save_save_list(s, r);
        return pass;
    }
    buf = (uint8_t *)s->mem_alloc(1000);
    s->buf = buf;
    s->pos = 0;
    s->file_load_ns(SAVE_LIST_NAME, buf);
    for (i = 0; i < 3; i++) {
        uint32_t u;

        u = ((uint32_t)(int32_t)save_read_data_short(s) - 0xd) & 0xffff;
        r->s16a[i] = (uint16_t)u;
        if (u > 200)
            r->s16a[i] = 1;
        r->bya[i] = (uint8_t)save_read_data_byte(s);
        r->s16b[i] = (int16_t)save_read_data_short(s);
    }
    for (i = 0; i < 15; i++)
        r->list[0xf + (uint32_t)i] = save_read_data_int(s);
    for (i = 0; i < 3; i++) {
        r->pair1[i] = save_read_data_int(s);
        r->pair2[i] = save_read_data_int(s);
    }
    for (i = 0; i < 3; i++) {
        v = (int32_t)save_read_data_int(s) + (-0xc99);
        r->q_a[i] = (uint32_t)v;
        if (v < 0)
            goto fail;
        v = (int32_t)save_read_data_int(s) + (-0x1b0);
        r->q_b[i] = (uint32_t)v;
        if ((int32_t)r->q_c[i] < 0)
            goto fail;
        v = (int32_t)save_read_data_int(s) + (-0x144);
        r->q_c[i] = (uint32_t)v;
        if (v < 0)
            goto fail;
        v = (int32_t)save_read_data_int(s) + (-0x52c);
        r->q_d[i] = (uint32_t)v;
        if (v < 0)
            goto fail;
    }
    *r->idx = (int8_t)save_read_data_byte(s);
    s->mem_free(buf);
    return pass;

fail:
    s->set_game_play_status(1);
    s->set_game_status_game_menu(0x18);
    s->mem_free(buf);
    return pass;
}

/* getItemUseDataType @ELF 0x630f8. GOT: slot 0x79d70 (pc 0x63102 +
 * literal 0x16c6e @0x63120) -> tabla 0xe7ab2. Loop 34 entradas, salto
 * 8 @0x63102-0x63116; id s16 @+0 (ldrsh @0x63108); match -> byte @+2
 * (ldrb @0x6310e); no match -> 0xff @0x63118; extension de signo
 * lsls/asrs #0x18 @0x6311a-c. */
int save_get_item_use_data_type(const SaveItemDataRefs *r, int id)
{
    int i;

    for (i = 0; i < 0x22; i++) {
        const uint8_t *e = r->use_type_tbl + (uint32_t)i * 8;
        int16_t eid = (int16_t)(e[0] | (e[1] << 8));

        if (eid == id)
            return (int)(int8_t)e[2];
    }
    return -1;
}

/* getItemUseDataIdx @ELF 0x63124. GOT: slot 0x79d74 (pc 0x63130 +
 * literal 0x16c42 @0x6314c) -> tabla 0x110af6. Loop 34 entradas (r3
 * truncado a byte @0x63138-3a, salto 8 @0x6313c); id s16 @+0 (ldrsh
 * @0x63130); match -> indice con extension de signo @0x63144-6; no
 * match -> 0xff @0x63142. */
int save_get_item_use_data_idx(const SaveItemDataRefs *r, int id)
{
    int i;

    for (i = 0; i < 0x22; i++) {
        const uint8_t *e = r->use_idx_tbl + (uint32_t)i * 8;
        int16_t eid = (int16_t)(e[0] | (e[1] << 8));

        if (eid == id)
            return (int)(int8_t)(uint8_t)i;
    }
    return -1;
}

/* freeTmpItemInven @ELF 0x638dc. GOT: slots 0x796e0 (pc 0x638e4 + lit
 * 0x15dfc @0x6391c) -> 0x11c948, 0x79608 (pc 0x638f0 + lit 0x15d18
 * @0x63920) -> 0x11c93c, 0x79630 (pc 0x63902 + lit 0x15d2e @0x63924)
 * -> 0x11c944, 0x79634 (pc 0x6390e + lit 0x15d26 @0x63928) ->
 * 0x11c938. Dos bloques iguales @0x638e4-fa y @0x638fc-18: si el
 * primer puntero del par != 0, copia el del segundo (str @0x638f2 /
 * @0x63910), free (bl 0x6bfc4) y pone a 0 solo el primero. */
void save_free_tmp_item_inven(SaveCtx *s, const SaveItemDataRefs *r)
{
    if (*r->tmp_item_idx_inven != 0) {
        uint32_t p = *r->tmp_idx_dptr;

        *r->tmp_item_idx_inven = p;
        s->mem_free((void *)(uintptr_t)p);
        *r->tmp_item_idx_inven = 0;
    }
    if (*r->tmp_id_inven != 0) {
        uint32_t p = *r->tmp_idx_dptr16;

        *r->tmp_id_inven = p;
        s->mem_free((void *)(uintptr_t)p);
        *r->tmp_id_inven = 0;
    }
}

/* getItemListFromData @ELF 0x6392c. GOT base r4 = pc 0x6393c + lit
 * 0x16578 @0x639a8 = 0x79eb4. Secuencia @0x63932-0x639a2:
 * freeTmpItemInven (bl 0x638dc); *0x10ea4f = 0 (slot 0x79638);
 * *0x11c941 = 0 (slot 0x796d8); *0x11c940 = 0x60 (slot 0x796dc);
 * malloc(0xc0) (blx 0x1acb0) guardado en 0x11c938 (slot 0x79634) y
 * 0x11c944 (slot 0x79630); init loop @0x63966-78 con limite leido por
 * iteracion como byte con signo de 0x11c940 y words = 0xffff; scan
 * loop @0x6397a-a2 sobre tabla *(slot 0x79d78) = 0xcb7dc, paso 4
 * hasta 0x44: match s16 @+0 == id -> write s16 @+2 en
 * arr[(int8)*0x11c941] e incremento de byte del contador. Retorno:
 * pop {r0,r1,r2,...} restaura r0 = param_1 @0x639a4. */
int save_get_item_list_from_data(SaveCtx *s, const SaveItemDataRefs *r,
                                 int id)
{
    uint8_t *arr;
    int i;

    save_free_tmp_item_inven(s, r);
    *r->sel_tmp_idx = 0;
    *r->cur_tmp_size = 0;
    *r->tmp_max_size = 0x60;
    arr = (uint8_t *)s->mem_alloc(0xc0);
    *r->tmp_idx_dptr16 = (uint32_t)(uintptr_t)arr;
    *r->tmp_id_inven = (uint32_t)(uintptr_t)arr;
    for (i = 0; (int8_t)*r->tmp_max_size > (int16_t)i; i++)
        ((uint16_t *)(void *)arr)[i] = 0xffff;
    for (i = 0; i < 0x44; i += 4) {
        const uint8_t *e = r->shop_data + i;
        int16_t eid = (int16_t)(e[0] | (e[1] << 8));

        if (eid == id) {
            int idx = (int8_t)*r->cur_tmp_size;
            uint16_t val = (uint16_t)(e[2] | (e[3] << 8));

            ((uint16_t *)(void *)arr)[idx] = val;
            *r->cur_tmp_size = (uint8_t)(*r->cur_tmp_size + 1);
        }
    }
    return id;
}

/* encodeDataWithKey @ELF 0x6e7bc. r0 = buf, r1 = start (r7), r2 = len,
 * r3 = key (r6); end = start + len @0x6e7c8; klen = strlen(key) (blx
 * 0x1acf8 @0x6e7ca). Loop @0x6e7d2-6e7ea: buf[i] ^= key[ki]; ki++;
 * wrap a 0 exactamente cuando ki == klen (subs/sbcs/rsbs/ands
 * @0x6e7dc-e4; con klen == 0 ki crece sin tope y lee key[ki] tras el
 * NUL). */
void save_encode_data_with_key(uint8_t *buf, int start, int len,
                               const char *key)
{
    int end = start + len;
    size_t klen = strlen(key);
    unsigned int ki = 0;
    int i;

    for (i = start; i < end; i++) {
        buf[i] = (uint8_t)(buf[i] ^ (uint8_t)key[ki]);
        ki = ki + 1;
        if (ki == klen)
            ki = 0;
    }
}

/* decodeDataWithKey @ELF 0x6e878. Codigo identico al de
 * encodeDataWithKey (r5/r6/r7/r4, blx strlen 0x1acf8 @0x6e886, loop
 * @0x6e88e-6ea6); XOR es involutivo, se duplica 1:1. */
void save_decode_data_with_key(uint8_t *buf, int start, int len,
                               const char *key)
{
    int end = start + len;
    size_t klen = strlen(key);
    unsigned int ki = 0;
    int i;

    for (i = start; i < end; i++) {
        buf[i] = (uint8_t)(buf[i] ^ (uint8_t)key[ki]);
        ki = ki + 1;
        if (ki == klen)
            ki = 0;
    }
}

/* MyReadFile @ELF 0x6b030. r0 = base, r1 = &pos (r5 = *pos), r2 = dst,
 * r3 = len. Si len == 0 salta sin avanzar pos (@0x6b036); loop de
 * copia byte a byte @0x6b03a-44 (dst[i] = base[pos+i]); pos += len
 * @0x6b046-4a; retorno len @0x6b04c. */
int save_my_read_file(const uint8_t *base, int *pos, uint8_t *dst,
                      int len)
{
    int p = *pos;
    int i;

    if (len != 0) {
        for (i = 0; i != len; i++)
            dst[i] = base[p + i];
        *pos = p + len;
    }
    return len;
}

/* loadMyBoots @ELF 0x5922c. ldrb + lsls/asrs #0x18 = byte con signo de
 * unit[0xf]; bmi @0x59234 salta si negativo; bl 0x44658
 * (checkAndCreateBoots). */
void save_load_my_boots(SaveCtx *s, const uint8_t *unit)
{
    if ((int8_t)unit[0xf] >= 0)
        s->check_and_create_boots();
}
