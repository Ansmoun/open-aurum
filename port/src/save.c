/* save.c — unidad 1 del sistema de guardado (M8, lane BRAVO).
 * Cada funcion cita su target ELF. Los offsets de campos de
 * writeDataUnit/writeDataItem salen del pseudocodigo de Ghidra
 * (extracted/pdc/writeDataUnit.c @0x6a8f6, writeDataItem.c @0x7370c)
 * y las semanticas de signo del asm (ldrsb/ldrsh/asrs). Ver
 * docs/contract_save.md.
 */
#include "save.h"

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
