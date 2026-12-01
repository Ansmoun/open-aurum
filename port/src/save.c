/* save.c — unidad 1 del sistema de guardado (M8, lane BRAVO).
 * Cada funcion cita su target ELF. Los offsets de campos de
 * writeDataUnit/writeDataItem salen del pseudocodigo de Ghidra
 * (extracted/pdc/writeDataUnit.c @0x6a8f6, writeDataItem.c @0x7370c)
 * y las semanticas de signo del asm (ldrsb/ldrsh/asrs). Ver
 * docs/contract_save.md.
 */
#include "save.h"
#include <stdio.h>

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
