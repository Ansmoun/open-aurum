/* save.c — unidad 1 del sistema de guardado (M8, lane BRAVO).
 * Cada funcion cita su target ELF. Los offsets de campos de
 * writeDataUnit/writeDataItem salen del pseudocodigo de Ghidra
 * (extracted/pdc/writeDataUnit.c @0x6a8f6, writeDataItem.c @0x7370c)
 * y las semanticas de signo del asm (ldrsb/ldrsh/asrs). Ver
 * docs/contract_save.md.
 */
#include "save.h"
#include "inventory.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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

/* writeDataLong @ELF 0x496b8..0x498de: 8 bytes LE con division con
 * signo TRUNCADA por byte: byte_i = (u8)(v / 2^(8i)), i = 0..7, con v
 * = (s64) de los args r0:r1 ([sp]/[sp,#4] @0x496c4-6). Cada bloque
 * re-deriva sext64(v) desde los args (adds/adcs @0x4971c-1e,
 * 0x49838-a, 0x498ce-d0, ...) y aplica la correccion del idioma de
 * division (v + 2^(8i)-1 para v<0, S = v_hi >>s 31 @0x49712/0x4975a/
 * 0x497a2/0x497e8/0x49828/0x49874/0x498c0): +0xff @0x496e8-fa,
 * +0xffff @0x4975c-66, +0xffffff @0x497a4-e, +0xffffffff @0x497ea-f0,
 * +0xffffffffff @0x4982e-3a, +0xffffffffffff @0x49876-86,
 * +0xffffffffffffff @0x498c2-d0; el ORR K=0xffffff00 (literal
 * @0x498e8, leido @0x496ec) + 1 posterior (@0x496f4-700 y repetido en
 * cada bloque) es no-op sobre el byte almacenado (verificado contra
 * la formula en 5019 valores, incluidos 0, -1, INT64_MIN y aleatorios
 * con semilla 7). byte0 = v & 0xff (lsls/lsrs #0x18 @0x496d2-d8, sin
 * dependencia del signo de v_hi). Stores directos [base+pos+offset]
 * @0x49708/0x4974e/0x49796/0x497da/0x4981e/0x4986a/0x498b6/0x498d4
 * (base = *(GOT 0x7945c) @0x496c2, pos = *(GOT 0x79460) @0x496ce);
 * pos += 8 UNA vez @0x498da-c0. NOTA 1:1: la division truncada hace
 * que para -2^32 < v < 0 los bytes 4..7 salgan 0 (writeDataLong(-1)
 * escribe ff 00 00 00 00 00 00 00, NO el LE de sext64). Sin callers
 * bl/b.w en .text 0x1ad00..0x6f000 (funcion aislada en el binario;
 * portada por la metodologia Fase 0). */
void save_write_data_long(SaveCtx *s, int64_t v)
{
    int i;

    for (i = 0; i < 8; i++)
        s->buf[s->pos + i] = (uint8_t)(v / ((int64_t)1 << (8 * i)));
    s->pos = s->pos + 8;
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
        /* bl 0x284cc @0x5ded4 - u113 REAL inven_reset_copy_sum
         * (hook SOLO op legacy save_golden). */
        if (s->reset_slot_sum)
            s->reset_slot_sum((int)(int8_t)i);
        else
            inven_reset_copy_sum((int)(int8_t)i);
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

/* ===== u117: saveJoypad2File @0x49d3c + loadJoypadFromFile @0x49e30 ===== */

/* saveJoypad2File @ELF 0x49d3c..0x49e28: serializa el config de joypad
 * a "joypadData". r0 = MC_knlMalloc(0xfa<<2 = 0x3e8 = 1000)
 * (movs/lsls @0x49d3e-40, blx 0x1acb0 @0x49d42); r4 = *(GOT 0x796d4)
 * = 0x10fe1c (array de 28 s32 del config), r5 = *(GOT 0x79460) = pos,
 * r6 = *(GOT 0x7945c) = buf (@0x49d46-56). *pos = 4 (movs/str
 * @0x49d58-5a) y *buf = malloc (@0x49d5e) - QUIRK 1:1: los bytes
 * buf[0..3] NO se escriben (la cabecera 4 solo avanza el cursor).
 * 28 writeDataInt (bl 0x49470 @0x49d62-0x49d98, fuentes ldr [r4,0..0x5c]
 * paso 4). memcpy(buf + *pos, *(GOT 0x799e4) = 0x11bbb0, 0x10)
 * (ldr r1/r3/r0 @0x49df0-f4, add r1,pc @0x49df6, adds @0x49dfa, movs
 * r2,#0x10 @0x49dfc, blx 0x1ad04 memcpy @0x49dfe): copia el struct de
 * fecha {anio, mes, dia, flag} de 16 bytes que llena
 * loadJoypadFromFile. *pos += 0x10 (@0x49e02-0a). FILE_SaveNSData
 * ("joypadData" @0x76eb3, buf, pos) bl 0x6c214 @0x49e0e - retorno
 * DESCARTADO (sigue directo al free). MC_knlFree(malloc) bl 0x6bfc4
 * @0x49e14 (el global buf queda dangling, sin str 0 - como el
 * binario). return 1 @0x49e18. */
int save_save_joypad_2_file(SaveCtx *s)
{
    uint8_t *b;
    int i;

    b = (uint8_t *)s->mem_alloc(0x3e8);        /* 0xfa<<2 @0x49d3e-42 */
    s->buf = b;                                /* str r0,[r6] @0x49d5e */
    s->pos = 4;                                /* movs r3,#4 / str @0x49d58-5a */
    for (i = 0; i < 28; i++)                   /* bl 0x49470 x28 */
        save_write_data_int(s, (uint32_t)s->jp_10fe1c[i]);
    memcpy(s->buf + s->pos, s->dt_11bbb0, 0x10); /* @0x49df0-fe */
    s->pos = s->pos + 0x10;                    /* @0x49e02-0a */
    if (s->file_save_ns)
        s->file_save_ns("joypadData", s->buf, s->pos); /* bl 0x6c214 @0x49e0e */
    s->mem_free(b);                            /* bl 0x6bfc4 @0x49e14 */
    return 1;                                  /* movs r0,#1 @0x49e18 */
}

/* loadJoypadFromFile @ELF 0x49e30..0x49f3c. MC_fsIsExist
 * ("joypadData", 1) bl 0x6c00e @0x49e3c (0x6c00e = push/r4=r1/bl
 * 0x6c234 (wrapper 0x1c304 con mvns/lsrs #0x1f: 1 si el JNI devolvio
 * 0)/compuerta: devuelve 0 IFF existe; el caller compara r0 == 0 ->
 * rama de lectura, r0 != 0 -> rama de re-grabado; el hook file_exist
 * del port devuelve != 0 si existe, convencion ya fijada por
 * checkSaveFile @0x606d4).
 *
 * Rama existe (@0x49e4a): bl 0x47d28 getCurrentTime (no aplica:
 * hook get_current_time, NULL -> no-op; el original llena
 * *(GOT 0x794a0) = 0x10fff0 con {tm_year+1900 (+lit 0x76c @0x47d4c),
 * tm_mon+1, tm_mday, tm_hour, tm_min} via localtime PLT 0x1ad64
 * @0x47d3e); luego dt_11bbb0[0..2] = cur_10fff0[0..2]
 * (ldr/str @0x49e50-5c), dt_11bbb0[3] = 1 (movs/str @0x49e5e-60),
 * bl saveJoypad2File @0x49e62, return 0 @0x49e66.
 *
 * Rama no existe (@0x49e6a): malloc(0x3e8) blx 0x1acb0 @0x49e6e;
 * *buf = malloc (str @0x49e7a); *pos = 4 (movs r3,#4 / str r3,[r7]
 * @0x49e84-6); FILE_LoadNSData("joypadData", buf) bl 0x6c220
 * @0x49e88 (wrapper de 0x1c190, retorno ignorado); 28 readDataInt
 * (bl 0x49a94 @0x49e8c-0x49f1e) -> *(GOT 0x796d4) = 0x10fe1c
 * (ldr r4,[r4,0xfffff820] @0x49e90-2; str [r4,0..0x5c] paso 4);
 * memcpy(*(GOT 0x799e4) = 0x11bbb0, buf + *pos, 0x10) (r2 = [sp,#4]
 * = *(GOT 0x7945c), r4 = *pos @0x49f22, ldr r1,[r2] @0x49f24,
 * adds r1,r1,r4 @0x49f2a, blx 0x1ad04 @0x49f2e); *pos += 0x10
 * (adds r4,#0x10 @0x49f2c, str r4,[r7] @0x49f34); free bl 0x6bfc4
 * @0x49f36; return 1 @0x49f3a. */
int save_load_joypad_from_file(SaveCtx *s)
{
    uint8_t *b;
    int i;

    if (s->file_exist && s->file_exist("joypadData")) {
        if (s->get_current_time)               /* bl 0x47d28 @0x49e4a */
            s->get_current_time();
        s->dt_11bbb0[0] = s->cur_10fff0[0];    /* @0x49e52-4 */
        s->dt_11bbb0[1] = s->cur_10fff0[1];    /* @0x49e56-5a */
        s->dt_11bbb0[2] = s->cur_10fff0[2];    /* @0x49e58-5c */
        s->dt_11bbb0[3] = 1;                   /* @0x49e5e-60 */
        save_save_joypad_2_file(s);            /* bl 0x49d3c @0x49e62 */
        return 0;                              /* movs r0,#0 @0x49e66 */
    }

    b = (uint8_t *)s->mem_alloc(0x3e8);        /* 0xfa<<2 @0x49e6a-6e */
    s->buf = b;                                /* str r0,[r3] @0x49e7a */
    s->pos = 4;                                /* movs r3,#4 / str @0x49e84-6 */
    if (s->file_load_ns)
        s->file_load_ns("joypadData", b);      /* bl 0x6c220 @0x49e88 */
    for (i = 0; i < 28; i++)                   /* bl 0x49a94 x28 */
        s->jp_10fe1c[i] = (int32_t)save_read_data_int(s);
    memcpy(s->dt_11bbb0, s->buf + s->pos, 0x10); /* @0x49f22-2e */
    s->pos = s->pos + 0x10;                    /* @0x49f2c-34 */
    s->mem_free(b);                            /* bl 0x6bfc4 @0x49f36 */
    return 1;                                  /* movs r0,#1 @0x49f3a */
}

/* ===== u118: loadList @0x49acc ===== */

/* loadList @ELF 0x49acc..0x49f0 (literal @0x49bf4, hasta 0x49bf2):
 * gestiona el fichero "list" (string @0x7cd70, *(GOT 0x799cc)).
 * MC_fsIsExist("list", 1) bl 0x6c00e @0x49ada (0 iff existe);
 * subs r5,r0,#0 @0x49ade: si NO existe (r0 != 0) -> b 0x49bec
 * bl 0x494b4 saveList y pop (el port la tiene zone.h como hook
 * fn_494b4 -> hook NUEVO save_list_fn, NULL -> no-op); si existe
 * (r0 == 0, r5 = 0):
 *   malloc(0x3e8) blx 0x1acb0 @0x49ae8; *buf = malloc (str @0x49af4);
 *   *pos = 0 (str r5,[r3] @0x49afc); FILE_LoadNSData("list", buf)
 *   bl 0x6c220 @0x49afe (retorno ignorado).
 *   Bucle 1 (r5 = 0,2,4 @0x49b06-36):
 *     *(s16*)(*(GOT 0x79870) = 0x110a2c + r5) =
 *       (u16)(readDataShort @0x49a50 - 0xd) @0x49b0c-16;
 *     QUIRK: si ese u16 > 0xc8 -> se guarda 1 (cmp/bls @0x49b18-1e);
 *     *(u8*)(*(GOT 0x792a8) = 0x110a28)++ = readDataByte @0x49a2c
 *       (@0x49b20-4, r6 incrementa 1 por iteracion @0x49b2c);
 *     *(s16*)(*(GOT 0x79278) = 0x110a22 + r5) = readDataShort
 *       @0x49b26-30.
 *   Bucle 2 (@0x49b38-56): 3 x 5 readDataInt (bl 0x49a94) ->
 *     *(GOT 0x79868) = 0x1109d0[0..14] (r5 avanza 0x14 hasta
 *     r5+0x3c).
 *   Bucle 3 (r5 = 0,4,8 @0x49b5c-76):
 *     *(GOT 0x79264) = 0x10ee74[i] = readDataInt;
 *     *(GOT 0x79260) = 0x10ee64[i] = readDataInt.
 *   Bucle 4 (r5 = 0,4,8 @0x49b7a-c4):
 *     v = readDataInt + (s32)0xfffff367 (lit @0x49c1c = -3237)
 *       @0x49b7a-80; *(GOT 0x79268) = 0x10ee48[i] = v; v < 0 -> fallo
 *       (cmp/blt @0x49b88-a);
 *     v = readDataInt - 0xb1 - 0xff (subs #0xb1/#0xff @0x49b92-4);
 *       *(GOT 0x7926c) = 0x10ee34[i] = v;
 *     lee el valor ACTUAL de *(GOT 0x79270)+i (0x10ee20, ldr [r6]
 *       @0x49ba0) y si < 0 -> fallo @0x49ba2-4;
 *     v = readDataInt - 0x45 - 0xff @0x49ba6-e; *0x10ee20[i] = v;
 *       v < 0 -> fallo (cmp/blt @0x49bb0-2);
 *     v = readDataInt + (s32)0xfffffad4 (lit @0x49c30 = -0x52c)
 *       @0x49bb4-be; *(GOT 0x79274) = 0x10ee0c[i] = v; v < 0 -> fallo
 *       (cmp/bge @0x49bc2-4).
 *   Fallo @0x49bc6-ce: setGamePlayStatus(1) bl 0x22850;
 *   setGameStatusGameMenu(0x18) bl 0x29eac; salta el byte final.
 *   Exito @0x49bda-e2: *(u8*)(*(GOT 0x7927c) = 0x110a20) =
 *   readDataByte @0x49a2c.
 *   Comun @0x49be4-ea: MC_knlFree(malloc) bl 0x6bfc4; pop {r0,...} ->
 *   RETORNA EL ARGUMENTO ORIGINAL (el push {r0,r1,r2} inicial solo
 *   reserva pila y el pop restaura r0; el cuerpo nunca lo lee).
 * Callers bl: 0x1d4cc (makeRecoverySaveData @0x1d42c, FALTANTE) y
 * 0x22c2a (updateLoad @0x22b90, PORTADA en boot.c - wiring pendiente
 * hasta confirmar el hook de boot). */
int save_load_list(SaveCtx *s, int arg)
{
    uint8_t *b;
    int i;
    int v;

    if (s->file_exist && s->file_exist("list")) {
        b = (uint8_t *)s->mem_alloc(0x3e8);    /* @0x49ae8 */
        s->buf = b;                            /* str @0x49af4 */
        s->pos = 0;                            /* str r5,[r3] @0x49afc */
        if (s->file_load_ns)
            s->file_load_ns("list", b);        /* bl 0x6c220 @0x49afe */
        for (i = 0; i < 3; i++) {              /* r5 = 0,2,4 @0x49b06-36 */
            v = (int16_t)save_read_data_short(s);   /* bl 0x49a50 */
            v = (uint16_t)(v - 0xd);           /* subs/lsls/lsrs @0x49b0c-12 */
            s->ls_cnt_110a2c[i] = (int16_t)v;  /* strh @0x49b16 */
            if (v > 0xc8)                      /* cmp/bls @0x49b18-1a */
                s->ls_cnt_110a2c[i] = 1;       /* movs r2,#1 / strh @0x49b1c-1e */
            s->ls_bytes_110a28[i] =
                (uint8_t)save_read_data_byte(s);    /* bl 0x49a2c / strb */
            s->ls_x_110a22[i] =
                (int16_t)save_read_data_short(s);   /* bl 0x49a50 / strh */
        }
        for (i = 0; i < 15; i++)               /* 3 x 5 @0x49b44-56 */
            s->ls_ints_1109d0[i] = (int32_t)save_read_data_int(s);
        for (i = 0; i < 3; i++) {              /* @0x49b5e-76 */
            s->ls_a_10ee74[i] = (int32_t)save_read_data_int(s);
            s->ls_b_10ee64[i] = (int32_t)save_read_data_int(s);
        }
        for (i = 0; i < 3; i++) {              /* @0x49b7a-c4 */
            v = (int32_t)save_read_data_int(s) - 3237;  /* +lit @0x49b80 */
            s->ls_c_10ee48[i] = v;             /* str @0x49b86 */
            if (v < 0)
                goto fail;                     /* blt @0x49b8a */
            v = (int32_t)save_read_data_int(s) - 0xb1 - 0xff;
            s->ls_d_10ee34[i] = v;             /* str @0x49b98 */
            if (s->ls_e_10ee20[i] < 0)
                goto fail;                     /* ldr [r6]/cmp/blt @0x49ba0-4 */
            v = (int32_t)save_read_data_int(s) - 0x45 - 0xff;
            s->ls_e_10ee20[i] = v;             /* str @0x49bae */
            if (v < 0)
                goto fail;                     /* cmp/blt @0x49bb0-2 */
            v = (int32_t)save_read_data_int(s) - 1324;  /* +lit @0x49bbe */
            s->ls_f_10ee0c[i] = v;             /* str @0x49bc0 */
            if (v < 0)
                goto fail;                     /* cmp/bge @0x49bc2-4 */
        }
        s->ls_flag_110a20[0] =
            (uint8_t)save_read_data_byte(s);   /* bl 0x49a2c @0x49bda */
        s->mem_free(b);                        /* bl 0x6bfc4 @0x49be6 */
        return arg;                            /* pop {r0,...} @0x49bf0 */
    fail:
        s->set_game_play_status(1);            /* bl 0x22850 @0x49bc8 */
        s->set_game_status_game_menu(0x18);    /* bl 0x29eac @0x49bce */
        s->mem_free(b);                        /* bl 0x6bfc4 @0x49be6 */
        return arg;
    }

    if (s->save_list_fn)                       /* bl 0x494b4 @0x49bec */
        s->save_list_fn();
    return arg;
}

/* ===== u119: setSendSaveData @0x1d37c..0x1d412 /
 * makeRecoverySaveData @0x1d42c..0x1d4ae =====
 *
 * Par de recovery del bloque de red: setSendSaveData serializa los 5
 * ficheros de save del dispositivo ("save0","save1","save2",
 * "shareData","list" — el asm los construye en pila desde los
 * literales 0x65766173 @0x1d414, 0x72616873 @0x1d418, 0x74614465
 * @0x1d41c, 0x7473696c @0x1d424 y los bytes 0x30/0x31/0x32/0x61
 * @0x1d396-0x1d3bc) en el buffer base+0xc14 del struct de red
 * (getNetworkStruct @0x6b070, catalogado OMITIDA (red) -> hook);
 * makeRecoverySaveData los re-graba desde ese mismo buffer (ruta de
 * descarga del cloud save). Formato por entrada en base+0xc14:
 *   [off..off+3] = tamano BIG-endian s32 (UTIL_IntToByte @0x6bd8c /
 *   UTIL_ByteToInt @0x6bd74, catalogados no aplica — helpers
 *   estaticos save_util_*); [off+4] = indice del nombre (solo escritura,
 *   strb r6 @0x1d3e6 / lectura ldrsb @0x1d486-8); [off+5..] = datos del
 *   fichero. Tamano <= 0 -> entrada de 4 bytes (BE32 tal cual, sin
 *   byte de indice ni datos). Callers bl en .text 0x1ad00..0x6f000:
 *   NINGUNO (escaneo de encodings BL: funciones de Fase 0; el bloque
 *   0x1d0xx-0x1d7xx es red OMITIDA y sus callers lo son tambien).
 * successSaveFileDownload @0x1d4c8 (loadList @0x1d4cc + flag GOT
 * 0x79240) esta OMITIDA (red): no se porta. */

static const char *const save_recovery_names[5] = {
    "save0", "save1", "save2", "shareData", "list"
};

/* UTIL_IntToByte @0x6bd8c..0x6bd9c: 4 bytes BIG-endian en p+off
 * (strb v>>24 @0x6bd8c-90, v>>16 @0x6bd92-4, v>>8 @0x6bd96-8, v
 * @0x6bd9a). */
static void save_util_int_to_byte(int v, uint8_t *p, int off)
{
    p[off] = (uint8_t)((uint32_t)v >> 24);
    p[off + 1] = (uint8_t)((uint32_t)v >> 16);
    p[off + 2] = (uint8_t)((uint32_t)v >> 8);
    p[off + 3] = (uint8_t)(uint32_t)v;
}

/* UTIL_ByteToInt @0x6bd74..0x6bd8a: BE32 s32 en p+off (ldrsb del byte
 * alto + lsls #0x18 @0x6bd74-7c; orrs con [off+1]<<16 @0x6bd7e-84,
 * [off+2]<<8 @0x6bd80-6, [off+3] @0x6bd78-c8). */
static int save_util_byte_to_int(const uint8_t *p, int off)
{
    return (int)(((int32_t)(int8_t)p[off] << 24) |
                 ((uint32_t)p[off + 1] << 16) |
                 ((uint32_t)p[off + 2] << 8) |
                 (uint32_t)p[off + 3]);
}

/* setSendSaveData @0x1d37c: base = bl 0x6b070 @0x1d380; buf = base+
 * 0xc14 ([sp,#8] @0x1d3b8-be); memset del struct de nombres 0x50 via
 * PLT @0x1ad10 @0x1d38e (los nombres se rellenan con los literales
 * citados arriba @0x1d392-0x1d3bc); bucle r6 = 0..4 @0x1d3c0-0x1d40a:
 *   len = getFileSize(nombre) bl 0x6be34 @0x1d3ca (wrapper de
 *   FILE_GetNSDataSize @0x6c240 -> JNI_GetDataSize @0x1c304, hook
 *   file_ns_size ya existente); si len > 0 @0x1d3d0:
 *     UTIL_IntToByte(len, buf, off) bl 0x6bd8c @0x1d3d8;
 *     buf[off+4] = i strb r6 @0x1d3e6;
 *     FILE_LoadNSData(nombre, buf+off+5, len) bl 0x6c220 @0x1d3f0
 *     (r1 = base+off+0xc19 @0x1d3ea-f0; retorno DESCARTADO);
 *     off += 5 + len @0x1d3f4-f6;
 *   si no @0x1d3fa: UTIL_IntToByte(0, buf, off) bl 0x6bd8c @0x1d400;
 *     off += 4 @0x1d404.
 * Retorna off final (adds r0, r5, #0 @0x1d40e). Con hook
 * get_network_struct NULL -> 0 (no-op, convencion del port). */
int save_send_save_data(SaveCtx *s)
{
    uint8_t *base;
    uint8_t *buf;
    int off;
    int i;
    int len;

    if (!s->get_network_struct)
        return 0;
    base = (uint8_t *)s->get_network_struct();  /* bl 0x6b070 @0x1d380 */
    if (!base)
        return 0;
    buf = base + 0xc14;                         /* @0x1d3b8-be */
    off = 0;                                    /* movs r5, #0 @0x1d3ba */
    for (i = 0; i < 5; i++) {                   /* r6 @0x1d3c0-0x1d40a */
        len = 0;
        if (s->file_ns_size)                    /* bl 0x6be34 @0x1d3ca */
            len = s->file_ns_size(save_recovery_names[i]);
        if (len > 0) {                          /* subs/ble @0x1d3ce-d0 */
            save_util_int_to_byte(len, buf, off);      /* @0x1d3d8 */
            buf[off + 4] = (uint8_t)i;                 /* @0x1d3e6 */
            if (s->file_load_ns)                       /* @0x1d3f0 */
                s->file_load_ns(save_recovery_names[i],
                                buf + off + 5);
            off += 5 + len;                            /* @0x1d3f4-f6 */
        } else {
            save_util_int_to_byte(0, buf, off);        /* @0x1d3fc-400 */
            off += 4;                                  /* @0x1d404 */
        }
    }
    return off;                                 /* @0x1d40e */
}

/* makeRecoverySaveData @0x1d42c: base = bl 0x6b070 @0x1d430; buf =
 * base+0xc14 ([sp,#4] @0x1d45c-6e); mismo struct de nombres en pila
 * (memset @0x1ad10 @0x1d43e, literales @0x1d442-0x1d46c); bucle
 * r6 = 5..1 (subs/cmp/bne @0x1d4a4-a8), off = r5 @0x1d46a:
 *   len = UTIL_ByteToInt(buf, off) bl 0x6bd74 @0x1d474;
 *   si len > 0 @0x1d478-7a:
 *     idx = (s8)buf[off+4] ldrsb [r3,#4] @0x1d486-8, lsls #4
 *     @0x1d490 (desplazamiento dentro del struct de nombres 0x10);
 *     FILE_SaveNSData(nombre[idx], buf+off+5, len) bl 0x6c214
 *     @0x1d498 (r1 = base+off+0xc19 @0x1d48e-92; retorno DESCARTADO);
 *     off += 5 + len @0x1d49c-9e;
 *   si no @0x1d4a2: off += 4.
 * NOTA 1:1: el indice de escritura sale del PROPIO buffer (byte
 * puesto por setSendSaveData), no de un contador. El original indexa
 * el struct de nombres sin comprobacion (UB con idx fuera de 0..4);
 * el port anade una guarda defensiva que omite la escritura en ese
 * caso (inaccesible con la pareja de funciones tal como las usa el
 * binario). Sin valor de retorno observable (r0 queda con basura del
 * ultimo bloque: lsls/bl @0x1d490-98). */
void save_make_recovery_save_data(SaveCtx *s)
{
    uint8_t *base;
    uint8_t *buf;
    int off;
    int len;
    int i;

    if (!s->get_network_struct)
        return;
    base = (uint8_t *)s->get_network_struct();  /* bl 0x6b070 @0x1d430 */
    if (!base)
        return;
    buf = base + 0xc14;                         /* @0x1d45c-6e */
    off = 0;                                    /* movs r5, #0 @0x1d46a */
    for (i = 5; i != 0; i--) {                  /* r6 @0x1d45e, 0x1d4a4-a8 */
        len = save_util_byte_to_int(buf, off);  /* bl 0x6bd74 @0x1d474 */
        if (len > 0) {                          /* subs/ble @0x1d478-7a */
            int idx = (int8_t)buf[off + 4];     /* @0x1d486-8 */
            if (s->file_save_ns && idx >= 0 && idx < 5)
                s->file_save_ns(save_recovery_names[idx],
                                buf + off + 5, len);   /* @0x1d498 */
            off += 5 + len;                     /* @0x1d49c-9e */
        } else {
            off += 4;                           /* @0x1d4a2 */
        }
    }
}

/* ===== u120: getLoadType @0x22840..0x2284a =====
 * (checkSaveFile @0x606d4 ya estaba portada: save_check_save_file
 * arriba.) */

/* getLoadType @0x22840: ldr r3, [pc, #8] @0x22840 (literal @0x2284c
 * -> GOT 0x793cc), ldr r3, [r3] @0x22844, ldr r0, [r3] @0x22846;
 * retorna *(int32_t*)*(GOT 0x793cc). Getter trivial del tipo de
 * carga (el play status va en GOT 0x793d0 via setGamePlayStatus
 * @0x22850, ya modelado como hook). Sin callers bl directos en
 * .text 0x1ad00..0x6f000 (escaneo de encodings BL). */
int save_get_load_type(SaveCtx *s)
{
    return *s->load_type_793cc;                /* @0x22844-6 */
}

/* ===== u121: encodeDataWithKey @0x6e7bc..0x6e7ec /
 * decodeDataWithKey @0x6e878..0x6e8a8 / getStartDataP @0x6b3a0 /
 * MyReadFile @0x6b030..0x6b04e ===== */

/* Cuerpo comun del par XOR (idéntico byte a byte en ambas:
 * 0x6e7d2-0x6e7ea y 0x6e88e-0x6e8a6): blx 0x1acf8 @0x6e7ca/0x6e886
 * = PLT strlen (idx 8) sobre la clave; bucle r7 = start..start+len-1:
 * buf[r7] ^= key[k] (ldrb/eors/strb @0x6e7d2-da); k++ @0x6e7d6 y
 * reinicio k = 0 cuando k == keylen (idioma subs r2, r3, r0 /
 * subs r1, r2, #1 / sbcs / rsbs / ands @0x6e7dc-e4: r3 se anula solo
 * cuando alcanza strlen(key)). XOR es involutivo: encode y decode
 * comparten cuerpo. Sin callers bl directos en .text (los dos
 * bl 0x6e812/0x6e92c salen de rutinas de red OMITIDA @0x6e7f0/
 * @0x6e8ac); portado por la metodologia Fase 0. */
static void save_data_with_key(uint8_t *buf, int start, int len,
                               const uint8_t *key)
{
    int klen = (int)strlen((const char *)key); /* PLT 0x1acf8 */
    int end = start + len;                     /* adds r4, r7, r4 */
    int k = 0;                                 /* movs r3, #0 */
    int i;

    for (i = start; i < end; i++) {            /* cmp r7, r4 / blt */
        buf[i] = (uint8_t)(buf[i] ^ key[k]);   /* eors/strb */
        k++;                                   /* adds r3, #1 */
        if (k == klen)                         /* idioma @0x6e7dc-e4 */
            k = 0;
    }
}

/* encodeDataWithKey @0x6e7bc: args r0 = buf, r1 = start, r2 = len,
 * r3 = key. */
void save_encode_data_with_key(uint8_t *buf, int start, int len,
                               const uint8_t *key)
{
    save_data_with_key(buf, start, len, key);
}

/* decodeDataWithKey @0x6e878: mismo cuerpo (XOR involutivo). */
void save_decode_data_with_key(uint8_t *buf, int start, int len,
                               const uint8_t *key)
{
    save_data_with_key(buf, start, len, key);
}

/* getStartDataP @0x6b3a0: ldr r0, [pc, #4] @0x6b3a0 (literal @0x6b3a8
 * -> 0x79e2c), ldr r0, [r0] @0x6b3a4; retorna el puntero almacenado
 * en 0x79e2c (el struct de start data). Getter trivial. Callers bl:
 * 0x29f9e, 0x29faa. */
void *save_get_start_data_p(SaveCtx *s)
{
    return *s->start_data_79e2c;               /* @0x6b3a4 */
}

/* MyReadFile @0x6b030: r0 = offset, r1 = cursor (puntero a un s32
 * que contiene la base del stream), r2 = dst, r3 = len. Si len != 0
 * @0x6b034-6: bucle r4 = 0..len-1 @0x6b03a-44: dst[r4] =
 * (u8)(base + offset)[r4] (adds r6, r5, r0 @0x6b03a, ldrb/strb
 * @0x6b03c-e); base (el cursor) += len @0x6b046-4a. Retorna len
 * @0x6b04c. NOTA de port: el binario guarda la base del stream en un
 * s32 (ARM32); aqui intptr_t para no truncar en hosts de 64 bits —
 * aritmetica identica. Sin callers bl directos en .text (escaneo de
 * encodings BL). */
int save_my_read_file(int offset, intptr_t *cursor, uint8_t *dst,
                      int len)
{
    const uint8_t *src;
    int i;

    if (len == 0)                              /* cmp r3, #0 @0x6b034 */
        return 0;                              /* @0x6b04c */
    src = (const uint8_t *)(*cursor) + offset; /* adds r6, r5, r0 */
    for (i = 0; i < len; i++)                  /* @0x6b03a-44 */
        dst[i] = src[i];
    *cursor += len;                            /* @0x6b046-4a */
    return len;                                /* @0x6b04c */
}

/* decodeLZMAImage @0x6b050: EN el binario es un stub vacio de 2
 * bytes (bx lr @0x6b050) y SIN callers bl en .text 0x1ad00..0x6f000
 * (escaneo de encodings BL Thumb-2): doble evidencia de no-op. El
 * vecino 0x6b054 (NET_InitNetwork1, memset del netstruct) si tiene
 * caller @0x22752 y queda OMITIDA (red). Port 1:1: no hace nada. */
void save_decode_lzma_image(void)
{
}

/* =====================================================================
 * u123 - makeDataPacket @0x20914..0x20f62 + helpers
 * UTIL_ShortToByte @0x6bdaa, append de telefono @0x1d108 y
 * append de gift item @0x1f01c, makeWriteDataBuffer @0x6b200.
 * Desensamblado completo por casos con la tabla del switch
 * (__gnu_thumb1_case_uhi @0x6e9a4, tabla @0x20928): targets
 * 0x20946/0x20980/0x20a60/0x20b22/0x20b7c/0x20bcc/0x20c1a/
 * 0x20c6e/0x20c7c/0x20cc0/0x20d38/0x20d7e/0x20e12/0x20e62/
 * 0x20eec (tipos 1..15). Buf = net + 0x10 (r4/r5 tras
 * getNetworkStruct @0x6b070). QUIRK: push/pop {r0,...} ->
 * makeDataPacket retorna el ARGUMENTO type original @0x20f62.
 * ===================================================================== */

/* UTIL_ShortToByte @0x6bdaa: 2 bytes BIG-endian (asrs r3,r0,#8 ->
 * strb @0x6bdac; strb r0 @0x6bdb0). Sin retorno observable. */
static void save_util_short_to_byte(int v, uint8_t *p, int off)
{
    p[off] = (uint8_t)(v >> 8);                /* @0x6bdac */
    p[off + 1] = (uint8_t)v;                   /* @0x6bdb0 */
}

/* helper @0x1d108 (bloque de red): anade telefono + modelo +
 * cadena de version + flags al packet. Derivado 1:1:
 *   buf[0x14..0x17] = strlen(phone)          @0x1d11e (r2 = 0x14)
 *   memcpy(net+0x28, phone, plen)            @0x1d130 (net+0x28)
 *   buf[plen+0x18..] = strlen(model)         @0x1d144 (r2 = plen+0x18)
 *   memcpy(net+plen+0x2c, model, mlen)       @0x1d15e
 *   buf[X..X+3] = strlen(ver)                @0x1d172 (X = plen+0x1c+mlen)
 *   memcpy(net+X+0x14, ver, vlen)            @0x1d184 (r4 += 0x14)
 *   buf[X+4+vlen..] = (isThisTouchPhone != 0) @0x1d198 (subs/sbcs)
 *   buf[X+8+vlen..] = getGameServiceType()   @0x1d1a4
 *   buf[X+0xc+vlen..] = 0                    @0x1d1b0
 *   buf[8..0xb] = X + vlen - 4               @0x1d1bc (r4 - 8)
 * retorna X + vlen - 4 (r0 intacto tras el ultimo IntToByte). */
static int save_append_phone_data(SaveCtx *s, uint8_t *net)
{
    uint8_t *buf = net + 0x10;
    const char *phone = s->get_phone_number ? s->get_phone_number() : "";
    const char *model = s->get_phone_model ? s->get_phone_model() : "";
    const char *ver = (s->str_79228 && *s->str_79228) ? *s->str_79228 : "";
    int plen = (int)strlen(phone);             /* blx 0x1acf8 @0x1d110 */
    int mlen = (int)strlen(model);             /* blx 0x1acf8 @0x1d138 */
    int vlen = (int)strlen(ver);               /* blx 0x1acf8 @0x1d168 */
    int touch = s->is_this_touch_phone ? (s->is_this_touch_phone() != 0) : 0;
    int svc = s->get_game_service_type ? s->get_game_service_type() : 0;
    int x = plen + 0x1c + mlen;                /* r4 = r7 + r5 @0x1d15a */

    save_util_int_to_byte(plen, buf, 0x14);    /* @0x1d11e */
    memcpy(net + 0x28, phone, (size_t)plen);   /* @0x1d130 */
    save_util_int_to_byte(mlen, buf, plen + 0x18); /* @0x1d144 */
    memcpy(net + plen + 0x2c, model, (size_t)mlen); /* @0x1d15e */
    save_util_int_to_byte(vlen, buf, x);       /* @0x1d172 */
    memcpy(net + x + 0x14, ver, (size_t)vlen); /* @0x1d184 */
    save_util_int_to_byte(touch, buf, x + 4 + vlen); /* @0x1d198 */
    save_util_int_to_byte(svc, buf, x + 8 + vlen);   /* @0x1d1a4 */
    save_util_int_to_byte(0, buf, x + 0xc + vlen);   /* @0x1d1b0 */
    save_util_int_to_byte(x + vlen - 4, buf, 8);     /* @0x1d1bc */
    return x + vlen - 4;
}

/* helper @0x1f01c (bloque de red): anade telefono + cadena GOT
 * 0x79280 + el send gift item (getSendGiftItem @0x1f010, OMITIDA
 * red). Derivado 1:1:
 *   buf[0x14..] = plen; net+0x28 = phone     @0x1f03a/0x1f04e
 *   buf[plen+0x18..] = vlen80; net+plen+0x2c = str80 @0x1f062/0x1f076
 *   base = plen + 0x1c + vlen80              @0x1f090
 *   sin item o item[0] (s16) < 0 -> return 0 @0x1f07a/0x1f088
 *   buf[base..+1] = (s16)g[0]  (ShortToByte) @0x1f096
 *   si g[1] == 0 -> g[1] = 1 (strh @0x1f0a6); buf[base+2..] = g[1]
 *   net[base+0x14] = (u8)g[4]                @0x1f0ba
 *   3 shorts g[6]/g[8]/g[10] -> buf[base+5..base+0xa]  @0x1f0c4-da
 *   net[base+0x1b] = (u8)g[0xc]              @0x1f0e2
 *   buf[base+0xc..] = (s16)g[0xe]            @0x1f0ee
 *   buf[base+0xe..] = (s16)g[0x10]           @0x1f0fc
 *   net[base+0x20] = (u8)g[0x12]             @0x1f106
 *   buf[base+0x11..] = (s16)g[0x14]          @0x1f112
 *   buf[base+0x13..] = (s16)g[0x16]          @0x1f120
 *   6 bytes g[0x18..0x1d] -> net[base+0x25..0x2a]      @0x1f126-34
 *   6 shorts desde g+0x1e -> buf[base+0x1b..base+0x26] @0x1f140-58
 *   buf[base+0x27..] = strlen(g+0x2a)        @0x1f16c
 *   memcpy(net+base+0x3b, g+0x2a, namelen)   @0x1f180
 *   buf[8..0xb] = base + 0x2b + namelen - 0x14        @0x1f190
 * retorna 1 (exito) o 0. */
static int save_append_send_gift(SaveCtx *s, uint8_t *net)
{
    uint8_t *buf = net + 0x10;
    const uint8_t *g;
    const char *phone = s->get_phone_number ? s->get_phone_number() : "";
    const char *str80 = (s->str_79280 && *s->str_79280) ? *s->str_79280 : "";
    int plen = (int)strlen(phone);             /* blx 0x1acf8 @0x1f02c */
    int v80 = (int)strlen(str80);              /* blx 0x1acf8 @0x1f056 */
    int base = plen + 0x1c + v80;              /* r5 @0x1f090 */
    int namelen, total, i;

    save_util_int_to_byte(plen, buf, 0x14);    /* @0x1f03a */
    memcpy(net + 0x28, phone, (size_t)plen);   /* @0x1f04e */
    save_util_int_to_byte(v80, buf, plen + 0x18);   /* @0x1f062 */
    memcpy(net + plen + 0x2c, str80, (size_t)v80);  /* @0x1f076 */

    g = (const uint8_t *)(s->get_send_gift_item ? s->get_send_gift_item()
                                                : (void *)0);
    if (g == NULL)                             /* subs r3,r4,#0 @0x1f07a */
        return 0;                              /* b 0x1f196 (r3 = 0) */
    if ((int16_t)((g[0] << 8) | g[1]) < 0)     /* ldrsh @0x1f082, cmp @0x1f086 */
        return 0;                              /* b 0x1f196 (r3 = 0) */

    save_util_short_to_byte((int16_t)((g[0] << 8) | g[1]), buf, base);
    if (((g[2] << 8) | g[3]) == 0) {           /* ldrsh [r4,#2] @0x1f09c */
        ((uint8_t *)(uintptr_t)g)[2] = 0;      /* strh r3 = 1 @0x1f0a4-6 */
        ((uint8_t *)(uintptr_t)g)[3] = 1;
    }
    save_util_short_to_byte((int16_t)((g[2] << 8) | g[3]), buf, base + 2);
    buf[base + 4] = g[4];                      /* ldrb [r4,#4] @0x1f0b4 */
    net[base + 0x14] = g[4];                   /* strb [r3,#0x14] @0x1f0ba */
    for (i = 0; i < 3; i++)                    /* bucle @0x1f0c4-da */
        save_util_short_to_byte((int16_t)((g[6 + i * 2] << 8) |
                                          g[7 + i * 2]),
                                buf, base + 5 + i * 2);
    net[base + 0x1b] = g[0xc];                 /* ldrb [r4,#0xc] @0x1f0de */
    save_util_short_to_byte((int16_t)((g[0xe] << 8) | g[0xf]), buf,
                            base + 0xc);       /* @0x1f0ee */
    save_util_short_to_byte((int16_t)((g[0x10] << 8) | g[0x11]), buf,
                            base + 0xe);       /* @0x1f0fc */
    net[base + 0x20] = g[0x12];                /* ldrb [r4,#0x12] @0x1f100 */
    save_util_short_to_byte((int16_t)((g[0x14] << 8) | g[0x15]), buf,
                            base + 0x11);      /* @0x1f112 */
    save_util_short_to_byte((int16_t)((g[0x16] << 8) | g[0x17]), buf,
                            base + 0x13);      /* @0x1f120 */
    for (i = 0; i < 6; i++)                    /* bucle @0x1f126-34 */
        net[base + 0x25 + i] = g[0x18 + i];
    for (i = 0; i < 6; i++)                    /* bucle @0x1f140-58 */
        save_util_short_to_byte((int16_t)((g[0x1e + i * 2] << 8) |
                                          g[0x1f + i * 2]),
                                buf, base + 0x1b + i * 2);
    namelen = (int)strlen((const char *)g + 0x2a); /* blx 0x1acf8 @0x1f160 */
    save_util_int_to_byte(namelen, buf, base + 0x27); /* @0x1f16c */
    memcpy(net + base + 0x3b, g + 0x2a, (size_t)namelen); /* @0x1f180 */
    total = base + 0x2b + namelen - 0x14;      /* r4 @0x1f18a */
    save_util_int_to_byte(total, buf, 8);      /* @0x1f190 */
    return 1;                                  /* movs r3,#1 @0x1f194 */
}

/* makeWriteDataBuffer @0x6b200: r4 = *(GOT 0x79e14) = netstruct;
 * cursor = *(int*)(net + 0x12414) @0x6b210; dst = net + cursor +
 * 0xc14 @0x6b212-1e; n = off - cursor @0x6b216; si n > 0x3eb
 * @0x6b220-2: memcpy(net+0x24, dst, 0x3ec), cursor += 0x3ec
 * @0x6b22c-3a; si no: memcpy(net+0x24, dst, n), cursor = off
 * @0x6b224-8. Retorna dst (retorno de memcpy). Con net NULL ->
 * NULL (defensivo port-only). */
uint8_t *save_make_write_data_buffer(SaveCtx *s, int off)
{
    uint8_t *net = s->get_network_struct ? s->get_network_struct() : NULL;
    uint8_t *dst;
    int cur, n;

    if (net == NULL)
        return NULL;
    cur = *(int *)(void *)(net + 0x12414);     /* ldr r5,[r4,r6] @0x6b210 */
    dst = net + cur + 0xc14;                   /* @0x6b212-1e */
    n = off - cur;                             /* subs r2,r0,r5 @0x6b216 */
    if (n > 0x3eb) {                           /* cmp/bgt @0x6b220-2 */
        memcpy(net + 0x24, dst, 0x3ec);        /* movs r2,#0xfb lsls 2 */
        *(int *)(void *)(net + 0x12414) = cur + 0x3ec; /* @0x6b234-a */
    } else {
        memcpy(net + 0x24, dst, (size_t)n);    /* @0x6b224 */
        *(int *)(void *)(net + 0x12414) = off; /* str r7 @0x6b228 */
    }
    return dst;
}

/* makeDataPacket @0x20914: switch por tipo (tabla @0x20928 via
 * __gnu_thumb1_case_uhi @0x6e9a4). Cabecera comun por caso:
 * buf[0..3] = type, buf[4..7] = arg, buf[8..0xf] = 0 (los casos
 * reescriben buf[8..0xb] con la longitud al final). Epilogo
 * @0x20f4e-60: *(u8*)net = 2; setNetNoTouchTime 0x6b0e4;
 * setNetEmptyPacketSendTime 0x6b128; setDeadServerTime 0x6b16c;
 * pop {r0,...} -> retorna el type ORIGINAL. */
int save_make_data_packet(SaveCtx *s, int type, int arg)
{
    uint8_t *net = s->get_network_struct ? s->get_network_struct() : NULL;
    uint8_t *buf;
    const char *phone;
    int plen;
    int touch;

    if (net == NULL)                           /* defensivo port-only */
        return type;
    buf = net + 0x10;
    if ((unsigned int)(type - 1) > 14u)        /* subs/cmp/bls @0x20918-20 */
        goto epilogo;                          /* b 0x20f4e @0x20922 */

    switch (type) {
    case 1:                                    /* @0x20946 */
        save_util_int_to_byte(1, buf, 0);      /* movs r0,#1 @0x20954 */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20960 */
        save_util_int_to_byte(0, buf, 8);      /* @0x2096a */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20974 */
        if (arg != 0)                          /* cmp r6,#0 @0x20978 */
            goto epilogo;                      /* b 0x20f4e @0x2097c */
        save_append_phone_data(s, net);        /* b 0x20d76 -> 0x1d108 */
        goto epilogo;                          /* b 0x20f4e @0x20bc2 */
    case 2:                                    /* @0x20980 */
        save_util_int_to_byte(2, buf, 0);      /* movs r0,#2 @0x2098e */
        save_util_int_to_byte(arg, buf, 4);    /* @0x2099a */
        save_util_int_to_byte(0, buf, 8);      /* @0x209a4 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x209ae */
        if (arg != 1)                          /* cmp r6,#1 @0x209b2 */
            goto epilogo;                      /* b 0x20f4e @0x209b6 */
        phone = s->get_phone_number ? s->get_phone_number() : "";
        plen = (int)strlen(phone);             /* blx 0x1acf8 @0x209bc */
        save_util_int_to_byte(plen, buf, 0x14);     /* @0x209c6 */
        memcpy(net + 0x28, phone, (size_t)plen);    /* @0x209d6 */
        save_util_int_to_byte(s->n_79294 ? *s->n_79294 : 0, buf,
                              plen + 0x18);    /* @0x209e8 */
        save_util_int_to_byte(s->n_792ac ? *s->n_792ac : 0, buf,
                              plen + 0x1c);    /* @0x209fa */
        save_util_int_to_byte(s->n_79298 ? *s->n_79298 : 0, buf,
                              plen + 0x20);    /* @0x20a0a */
        save_util_int_to_byte(s->n_792b0 ? *s->n_792b0 : 0, buf,
                              plen + 0x24);    /* @0x20a18 */
        save_util_int_to_byte(s->n_7929c ? *s->n_7929c : 0, buf,
                              plen + 0x28);    /* @0x20a28 */
        save_util_int_to_byte(s->n_792b4 ? *s->n_792b4 : 0, buf,
                              plen + 0x2c);    /* @0x20a38 */
        save_util_int_to_byte(s->n_792a0 ? *s->n_792a0 : 0, buf,
                              plen + 0x30);    /* @0x20a48 */
        save_util_int_to_byte(s->n_792b8 ? *s->n_792b8 : 0, buf,
                              plen + 0x34);    /* @0x20a58 */
        save_util_int_to_byte(plen + 0x24, buf, 8); /* r7 @0x20a5c-8 */
        goto epilogo;
    case 3:                                    /* @0x20a60 */
        save_util_int_to_byte(3, buf, 0);      /* movs r0,#3 @0x20a6c */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20a7a */
        save_util_int_to_byte(0, buf, 8);      /* @0x20a84 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20a8e */
        if (arg == 1) {                        /* @0x20a92-4 */
            int off = save_send_save_data(s);  /* bl 0x1d37c @0x20aa8 */
            int scaled;

            if (s->n_79308)
                *s->n_79308 = off;             /* str r0,[r7] @0x20ab6 */
            save_util_int_to_byte(off, buf, 8);     /* @0x20ab8 */
            scaled = off + 20 * (off / 1024);  /* @0x20abc-ca */
            if (s->n_79230)
                *s->n_79230 = scaled / 1024;   /* @0x20ad6 */
            save_util_int_to_byte(scaled / 1024, buf, 0xc); /* @0x20adc */
            if (s->n_79234)
                *s->n_79234 = 0;               /* str r3 = 0 @0x20aea */
            *(int32_t *)(void *)(net + 0x12414) = 0; /* @0x20aee */
            save_make_write_data_buffer(s, off);    /* bl 0x6b200 */
        } else if (arg == 2) {                 /* cmp r6,#2 @0x20a96 */
            int off = s->n_79308 ? *s->n_79308 : 0; /* ldr r0,[r6] */

            save_util_int_to_byte(off, buf, 8);     /* @0x20afc */
            if (s->n_79234)
                *s->n_79234 += 1;              /* @0x20b06-a */
            save_util_int_to_byte(
                (s->n_79230 ? *s->n_79230 : 0) -
                    (s->n_79234 ? *s->n_79234 : 0),
                buf, 0xc);                     /* @0x20b16 */
            save_make_write_data_buffer(s, off);    /* bl 0x6b200 */
        }
        goto epilogo;                          /* b 0x20f4e @0x20b20 */
    case 4:                                    /* @0x20b22 */
        save_util_int_to_byte(4, buf, 0);      /* movs r0,#4 @0x20b2a */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20b3a */
        save_util_int_to_byte(0, buf, 8);      /* @0x20b44 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20b4e */
        if (arg == 4) {                        /* cmp r6,#4 @0x20b52 */
            if (s->n_79230)
                *s->n_79230 = 0;               /* str r2 = 0 @0x20b64 */
        } else if (arg == 5) {                 /* cmp r6,#5 @0x20b56 */
            save_util_int_to_byte(
                (s->n_79230 ? *s->n_79230 : 0) -
                    (s->n_79234 ? *s->n_79234 : 0),
                buf, 0xc);                     /* b 0x20f4a @0x20b7a */
        }
        goto epilogo;                          /* b 0x20f4e @0x20b5a */
    case 5:                                    /* @0x20b7c */
        save_util_int_to_byte(5, buf, 0);      /* movs r0,#5 @0x20b8a */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20b96 */
        save_util_int_to_byte(0, buf, 8);      /* @0x20ba0 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20baa */
        if (arg == 0)                          /* cmp r6,#0 @0x20bb6 */
            save_append_phone_data(s, net);    /* bl 0x1d108 @0x20bbe */
        else if (arg == 1 || arg == 2)         /* @0x20bae-b4 */
            save_append_send_gift(s, net);     /* bl 0x1f01c @0x20bc6 */
        goto epilogo;                          /* b 0x20f4e @0x20bca */
    case 6:                                    /* @0x20bcc */
        save_util_int_to_byte(6, buf, 0);      /* movs r0,#6 @0x20bda */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20be6 */
        save_util_int_to_byte(0, buf, 8);      /* @0x20bf0 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20bfa */
        if (arg == 0) {                        /* cmp r6,#0 @0x20bfe */
            save_append_phone_data(s, net);    /* beq 0x20bbc */
        } else if (arg == 1) {                 /* cmp r6,#1 @0x20c02 */
            void *gl = s->get_get_gift_list_struct
                           ? s->get_get_gift_list_struct()
                           : (void *)0;        /* bl 0x1f614 @0x20c08 */
            int v = gl ? *(int *)((uint8_t *)gl + 4) : 0;

            save_util_int_to_byte(v, buf, 0x14);   /* @0x20c12 */
            save_util_int_to_byte(4, buf, 8);      /* movs r0,#4 */
        }
        goto epilogo;                          /* b 0x20f4e @0x20c06 */
    case 7:                                    /* @0x20c1a */
        save_util_int_to_byte(7, buf, 0);      /* movs r0,#7 @0x20c22 */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20c32 */
        save_util_int_to_byte(0, buf, 8);      /* @0x20c3c */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20c46 */
        if (arg == 1) {                        /* cmp r6,#1 @0x20c4a */
            void *gl = s->get_get_gift_list_struct
                           ? s->get_get_gift_list_struct()
                           : (void *)0;        /* bl 0x1f614 @0x20c50 */
            int idx = s->get_select_index ? s->get_select_index() : 0;
            int v = 0;

            if (gl)
                v = *(int *)((uint8_t *)gl +
                             ((idx + 0xa) << 2));   /* @0x20c5a-60 */
            save_util_int_to_byte(v, buf, 0x14);       /* @0x20c66 */
            save_util_int_to_byte(4, buf, 8);          /* movs r0,#4 */
        }
        goto epilogo;                          /* b 0x20f4e @0x20c4e */
    case 8:                                    /* @0x20c6e */
        save_util_int_to_byte(8, buf, 0);      /* movs r0,#8 @0x20c78 */
        save_util_int_to_byte(arg, buf, 4);    /* cae en 0x20d4c */
        save_util_int_to_byte(0, buf, 8);      /* @0x20d5c */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20d66 */
        if (arg == 0)                          /* cmp r6,#0 @0x20d6a */
            save_append_phone_data(s, net);    /* b 0x20d76 -> 0x1d108 */
        else if (arg == 1)                     /* cmp r6,#1 @0x20d6e */
            save_util_int_to_byte(0, buf, 8);  /* movs r0,#0 @0x20d7a */
        goto epilogo;                          /* b 0x20f4e @0x20d72 */
    case 9:                                    /* @0x20c7c */
    case 12:                                   /* @0x20d7e */
        save_util_int_to_byte(type, buf, 0);   /* 9 @0x20c86 / 0xc */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20d96 */
        save_util_int_to_byte(0, buf, 8);      /* @0x20da2 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20dac */
        if (arg == 1) {                        /* cmp r6,#1 @0x20db0 */
            int idx = s->get_select_index ? s->get_select_index() : 0;
            void *cl = s->get_cash_item_list_temp_struct
                           ? s->get_cash_item_list_temp_struct()
                           : (void *)0;        /* bl 0x1fa18 @0x20dc2 */
            int idx2 = s->get_select_index ? s->get_select_index() : 0;
            int v = cl ? *(int *)((uint8_t *)cl + (idx2 << 2)) : 0;

            save_util_int_to_byte(idx, buf, 0x14);     /* @0x20dbe */
            save_util_int_to_byte(v, buf, 0x18);       /* @0x20dd4 */
            phone = s->get_phone_number ? s->get_phone_number() : "";
            plen = (int)strlen(phone);                 /* @0x20ddc */
            save_util_int_to_byte(plen, buf, 0x1c);    /* @0x20de6 */
            memcpy(net + 0x30, phone, (size_t)plen);   /* @0x20df6 */
            touch = s->is_this_touch_phone
                        ? (s->is_this_touch_phone() != 0) : 0;
            save_util_int_to_byte(touch, buf, plen + 0x20); /* @0x20e08 */
            save_util_int_to_byte(plen + 0x10, buf, 8);     /* @0x20e0c */
        }
        goto epilogo;                          /* b 0x20f4e @0x20db4 */
    case 10:                                   /* @0x20cc0 */
        save_util_int_to_byte(0xa, buf, 0);    /* movs r0,#0xa @0x20cce */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20cda */
        save_util_int_to_byte(0, buf, 8);      /* @0x20ce4 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20cee */
        if (arg == 0) {                        /* cmp r6,#0 @0x20cf2 */
            save_append_phone_data(s, net);    /* b 0x20e50 -> 0x1d108 */
        } else if (arg == 1) {                 /* cmp r6,#1 @0x20cf8 */
            phone = s->get_phone_number ? s->get_phone_number() : "";
            plen = (int)strlen(phone);         /* blx 0x1acf8 @0x20d02 */
            save_util_int_to_byte(plen, buf, 0x14);    /* @0x20d0c */
            memcpy(net + 0x28, phone, (size_t)plen);   /* @0x20d1c */
            touch = s->is_this_touch_phone
                        ? (s->is_this_touch_phone() != 0) : 0;
            save_util_int_to_byte(touch, buf, plen + 0x18); /* @0x20d2e */
            save_util_int_to_byte(plen + 8, buf, 8);   /* @0x20d36 */
        }
        goto epilogo;                          /* b 0x20f4e @0x20cfc */
    case 11:                                   /* @0x20d38 */
        save_util_int_to_byte(0xb, buf, 0);    /* movs r0,#0xb @0x20d42 */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20d52 */
        save_util_int_to_byte(0, buf, 8);      /* @0x20d5c */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20d66 */
        if (arg == 0)                          /* cmp r6,#0 @0x20d6a */
            save_append_phone_data(s, net);    /* b 0x20d76 -> 0x1d108 */
        else if (arg == 1)                     /* cmp r6,#1 @0x20d6e */
            save_util_int_to_byte(0, buf, 8);  /* movs r0,#0 @0x20d7a */
        goto epilogo;                          /* b 0x20f4e @0x20d72 */
    case 13:                                   /* @0x20e12 */
        save_util_int_to_byte(0xd, buf, 0);    /* movs r0,#0xd @0x20e20 */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20e2c */
        save_util_int_to_byte(0, buf, 8);      /* @0x20e36 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20e40 */
        if (arg == 0) {                        /* cmp r6,#0 @0x20e44 */
            save_append_phone_data(s, net);    /* b 0x20e50 -> 0x1d108 */
        } else if (arg == 1) {                 /* cmp r6,#1 @0x20e48 */
            net[5 + 0x1f] = s->n_7927c ? *s->n_7927c : 0; /* @0x20e5e */
            save_util_int_to_byte(arg, buf, 8);/* r0 = r6 @0x20ee8 */
        }
        goto epilogo;                          /* b 0x20f4e @0x20e4c */
    case 14:                                   /* @0x20e62 */
        save_util_int_to_byte(0xe, buf, 0);    /* movs r0,#0xe @0x20e70 */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20e7c */
        save_util_int_to_byte(0, buf, 8);      /* @0x20e86 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20e90 */
        if (arg == 1) {                        /* cmp r6,#1 @0x20e94 */
            void *cd = s->get_cash_dungeon_temp_struct
                           ? s->get_cash_dungeon_temp_struct()
                           : (void *)0;        /* bl 0x20904 @0x20ecc */

            phone = s->get_phone_number ? s->get_phone_number() : "";
            plen = (int)strlen(phone);         /* blx 0x1acf8 @0x20e9c */
            save_util_int_to_byte(plen, buf, 0x14);    /* @0x20ea6 */
            memcpy(net + 0x28, phone, (size_t)plen);   /* @0x20eb6 */
            touch = s->is_this_touch_phone
                        ? (s->is_this_touch_phone() != 0) : 0;
            save_util_int_to_byte(touch, buf, plen + 0x18); /* @0x20ec8 */
            net[plen + 0x2c] = cd ? *((uint8_t *)cd + 4) : 0;
                                                       /* @0x20ed8 */
            net[plen + 0x2d] = s->n_7927c ? *s->n_7927c : 0;
                                                       /* @0x20ee6 */
            save_util_int_to_byte(plen + 0xa, buf, 8); /* @0x20ee2-8 */
        }
        goto epilogo;                          /* b 0x20f4e @0x20e96 */
    case 15:                                   /* @0x20eec */
        save_util_int_to_byte(0xf, buf, 0);    /* movs r0,#0xf @0x20efa */
        save_util_int_to_byte(arg, buf, 4);    /* @0x20f06 */
        save_util_int_to_byte(0, buf, 8);      /* @0x20f10 */
        save_util_int_to_byte(0, buf, 0xc);    /* @0x20f1a */
        if (arg == 1) {                        /* cmp r6,#1 @0x20f1e */
            phone = s->get_phone_number ? s->get_phone_number() : "";
            plen = (int)strlen(phone);         /* blx 0x1acf8 @0x20f26 */
            save_util_int_to_byte(plen, buf, 0x14);    /* @0x20f30 */
            memcpy(net + 0x28, phone, (size_t)plen);   /* @0x20f40 */
            save_util_int_to_byte(plen + 4, buf, 8);   /* @0x20f44-8 */
        }
        goto epilogo;                          /* b 0x20f4e @0x20f20 */
    default:
        break;
    }
epilogo:
    *(uint8_t *)net = 2;                       /* strb r3 = 2 @0x20f54 */
    if (s->set_net_no_touch_time)
        s->set_net_no_touch_time();            /* bl 0x6b0e4 @0x20f56 */
    if (s->set_net_empty_packet_send_time)
        s->set_net_empty_packet_send_time();   /* bl 0x6b128 @0x20f5a */
    if (s->set_dead_server_time)
        s->set_dead_server_time();             /* bl 0x6b16c @0x20f5e */
    return type;                               /* pop {r0,..} @0x20f62 */
}
