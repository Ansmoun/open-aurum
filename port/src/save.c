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

/* saveOption @ELF 0x49914 (u298; orden y slots CORREGIDOS en u423
 * contra el asm: la secuencia real esta INTERCALADA bool/byte y el
 * bloque es de 18 bytes, no 17; ver save.h para el detalle slot a
 * slot). El port usa buf/pos de SaveCtx (el caller los fija como en
 * el binario: ver save_golden "optinit"). */
void save_save_option(SaveCtx *s)
{
    save_write_data_int(s, (uint32_t)*s->vol_11c408);   /* @0x49936 */
    save_write_data_boolean(s, *s->opt_11c418);   /* @0x49940 */
    save_write_data_byte(s, *s->opt_106749);      /* @0x4994c */
    save_write_data_byte(s, *s->opt_106746);      /* @0x49958 */
    save_write_data_byte(s, *s->opt_10e99a);      /* @0x49964 */
    save_write_data_boolean(s, *s->opt_10673e);   /* @0x4996e */
    save_write_data_boolean(s, *s->opt_10673d);   /* @0x49978 */
    save_write_data_boolean(s, *s->opt_10673c);   /* @0x49982 */
    save_write_data_byte(s, *s->opt_106730);      /* @0x4998e */
    save_write_data_boolean(s, *s->opt_10673b);   /* @0x49998 */
    save_write_data_boolean(s, *s->opt_10673a);   /* @0x499a2 */
    save_write_data_boolean(s, s->regist_experience_get
                                 ? s->regist_experience_get(s)
                                 : 0);            /* @0x499a6+aa */
    save_write_data_boolean(s, *s->opt_11bbac);   /* @0x499b4 */
    save_write_data_boolean(s, *s->opt_106739);   /* @0x499be */
    save_write_data_byte(s, *s->opt_106731);      /* @0x499ca */
    if (s->file_save_ns)
        s->file_save_ns("option", s->buf, s->pos); /* bl 0x6c214
                                            * @0x499d6: r2 = *r6 = 18
                                            * (el contador del binario,
                                            * igual a pos aqui) */
}

/* loadOption @ELF 0x4f0d4 (u423): espejo 1:1 de saveOption; ver
 * save.h para la secuencia completa con direcciones. */
void save_load_option(SaveCtx *s)
{
    int v;

    /* MC_fsIsExist(nombre,1) @0x4f0e2: retorna 0 <=> existe. El hook
     * del port devuelve NO cero si existe (convencion save.h). */
    if (!s->file_exist || !s->file_exist("option")) {
        save_save_option(s);            /* bl 0x49914 @0x4f1b6 */
        return;
    }
    s->pos = 0;                         /* *0x1109c8 = 0 @0x4f108 */
    if (s->file_load_ns)
        s->file_load_ns("option", s->buf); /* FILE_LoadNSData @0x4f10a */
    *s->vol_11c408 = (int32_t)save_read_data_int(s);       /* @0x4f10e */
    *s->opt_11c418 = (uint8_t)save_read_data_boolean(s);   /* @0x4f118 */
    if (s->sound_setting)
        s->sound_setting();             /* bl 0x58948 @0x4f122 */
    *s->opt_106749 = (uint8_t)save_read_data_byte(s);      /* @0x4f126 */
    v = save_read_data_byte(s);                            /* @0x4f130 */
    *s->opt_106746 = (uint8_t)v;
    if (v > 0 && s->set_game_speed)
        s->set_game_speed(v);           /* bl 0x4f0a0 @0x4f13e */
    *s->opt_10e99a = (uint8_t)save_read_data_byte(s);      /* @0x4f142 */
    *s->opt_10673e = (uint8_t)save_read_data_boolean(s);   /* @0x4f14c */
    *s->opt_10673d = (uint8_t)save_read_data_boolean(s);   /* @0x4f156 */
    *s->opt_10673c = (uint8_t)save_read_data_boolean(s);   /* @0x4f160 */
    *s->opt_106730 = (uint8_t)save_read_data_byte(s);      /* @0x4f16a */
    *s->opt_10673b = (uint8_t)save_read_data_boolean(s);   /* @0x4f174 */
    *s->opt_10673a = (uint8_t)save_read_data_boolean(s);   /* @0x4f17e */
    v = save_read_data_boolean(s);                         /* @0x4f188 */
    if (s->regist_experience_set)
        s->regist_experience_set(v);    /* bl 0x1d32c @0x4f18c */
    *s->opt_11bbac = (uint8_t)save_read_data_boolean(s);   /* @0x4f190 */
    *s->opt_106739 = (uint8_t)save_read_data_boolean(s);   /* @0x4f19a */
    *s->opt_106731 = (uint8_t)save_read_data_byte(s);      /* @0x4f1a4 */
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
/* =================================================================
 * u124: handleReadData @0x21360..0x2251c (handler de packets
 * recibidos del bloque de red OMITIDA) + helpers
 * 0x1d018/0x1fb74/0x6b24c/0x6bd9e. Fase 0 completa en
 * ia-read/FASE0-HANDLEREADDATA.md; los 4 PENDIENTES fueron
 * re-verificados contra el binario antes de portar (case 8/11
 * stride 0x21bb6-0x21bee; case 10/14 switches @0x21ed8/0x223a0;
 * case 7 halfwords @0x21940-6; case 12 bne @0x221fa).
 * ================================================================= */

/* UTIL_ByteToShort @0x6bd9e..0x6bda8: ((s8)p[off] << 8) | p[off+1]
 * (ldrsb @0x6bda0, lsls #8 @0x6bda4, orrs con p[off+1] @0x6bda2-6). */
static int save_util_byte_to_short(const uint8_t *p, int off)
{
    return ((int)(int8_t)p[off] << 8) | (int)p[off + 1];
}

/* Strings .rodata citadas por handleReadData (leidas del ELF; los
 * add rX, pc @0x2144a/0x2145a/0x214bc/0x215be/0x215fc/0x21668/
 * 0x2170c/0x21712/0x217ae/0x217b4/0x217d6/0x21822/0x21832/0x21888/
 * 0x218b4/0x21ae6/0x21d2a/0x21d3a/0x21d8a/0x21dd8/0x21dfa/0x21e00/
 * 0x21e06/0x21e0c/0x21ea2/0x21eb2/0x21f20/0x21f2a/0x21f34/0x21f3e/
 * 0x2228a/0x222a8/0x222f2/0x22302/0x223d4/0x22464/0x2246a/0x22470/
 * 0x22476/0x224ec y el pool los resuelven a estas direcciones). */
static const struct save_net_str {
    uint32_t addr;
    const char *s;
} save_net_strings[] = {
    { 0x7549c, "버전이 맞지않아 이 기능을 이용하실수 없습니다!\n새로운 버전으로 업데이트해주세요!" },
    { 0x75510, "고객님은 블랙리스트에 등록되어 이 기능을 이용하실수 없습니다!" },
    { 0x75569, "공지사항" },
    { 0x75576, "랭킹 정보 업데이트 실패!" },
    { 0x75599, "데이터 백업 성공!" },
    { 0x755b2, "데이터 복구 성공!" },
    { 0x755cb, "선물 보내기 성공!\n보내기 횟수는 선물함이 비워질때마다 다시 증가합니다." },
    { 0x75630, "선물 보내기 성공!\n앞으로 %d번의 선물을 더 보낼 수 있습니다!\n보내기 횟수는 선물함이 비워질때마다 다시 증가합니다." },
    { 0x756cf, "더 이상 선물을 보낼 수 없습니다!\n보내기 횟수는 선물함이 비워질때마다 다시 증가합니다." },
    { 0x75749, "받을 선물이 없습니다!" },
    { 0x75768, "선물받기 성공!" },
    { 0x7577d, "아이템 구매 성공!" },
    { 0x75796, "아이템 구매에 실패하였습니다.\n잠시후에 다시 시도해주세요!" },
    { 0x757e9, "정보료 상한알 또는 선불 잔액이 부족하여 구매하실 수 없습니다" },
    { 0x75840, "고객님은 월 구매한도로 인해 현재 사용이 불가하니, 다음달에 다시 이용하시기 바랍니다" },
    { 0x758b8, "LGT임직원은 사용이 불가함을 양해바랍니다.문의처 zou@gavaplus.co.kr" },
    { 0x7590f, "알 수 없는 문제 발생!!!" },
};

static const char *save_net_string(uint32_t addr)
{
    size_t i;

    for (i = 0; i < sizeof(save_net_strings) / sizeof(save_net_strings[0]);
         i++)
        if (save_net_strings[i].addr == addr)
            return save_net_strings[i].s;
    return "";
}

/* Wrapper 0x22290 @0x22290-6: fuerza r3 = 0xf03300 y llama a
 * setPopupInfo bl 0x2b334 con (r0, r1, r2) tal cual; cola 0x22482
 * @0x22482-6: identica (r3 = 0xf03300). Los callers pasan r0 = 0,
 * r1 = -1, r2 = str, sp[0] = -1, sp[4] = 1. */
static void save_net_popup_fail(SaveCtx *s, const char *str)
{
    if (s->set_popup_info)
        s->set_popup_info(0, -1, str, 0xf03300, -1, 1);
}

/* Par saveData((s8)*0x7927c[0]) bl 0x4cfb8 + saveList() bl 0x494b4
 * (patron repetido en case 5 @0x21768-6c, case 7 @0x21b0a-e,
 * case 9 @0x21dee-f2, case 12 @0x224fa-0x22506, case 14
 * @0x223fa-0x22400). */
static void save_net_save_both(SaveCtx *s)
{
    if (s->save_data_fn)
        s->save_data_fn(s->n_7927c ? (int)(int8_t)*s->n_7927c : 0);
    if (s->save_list_fn)
        s->save_list_fn();
}

/* makeTempDataBuffer @0x6b24c..0x6b28a: inverso de
 * makeWriteDataBuffer (u123). cur = *(int*)(net+0x12414) @0x6b25c;
 * dst = net + cur + 0xc14 + 4 @0x6b258-66 (0xc1<<4 = 0xc10, +4
 * @0x6b266); src = net + 0x424 @0x6b262-8 (literal @0x6b294); n =
 * off - cur @0x6b25e; si n <= 0x3eb @0x6b26a-e: memcpy(dst, src, n)
 * @0x6b270 y cursor = off @0x6b274; si no: memcpy(dst, src, 0x3ec)
 * @0x6b27c y cursor = cur + 0x3ec @0x6b280-8. Sin valor de retorno
 * (pop @0x6b28a). Caller: case 4 @0x2162c/0x2163e. Con net NULL ->
 * no-op (defensivo port-only). */
void save_make_temp_data_buffer(SaveCtx *s, int off)
{
    uint8_t *net = s->get_network_struct ? s->get_network_struct() : NULL;
    uint8_t *dst;
    int cur, n;

    if (net == NULL)
        return;
    cur = *(int *)(void *)(net + 0x12414);     /* ldr r0,[r4,r5] @0x6b25c */
    dst = net + cur + 0xc14 + 4;               /* @0x6b258-66 */
    n = off - cur;                             /* subs r2,r6,r0 @0x6b25e */
    if (n > 0x3eb) {                           /* cmp r2,0x3eb/bgt @0x6b26a-e */
        memcpy(dst, net + 0x424, 0x3ec);       /* movs r2,#0xfb lsls 2 */
        *(int *)(void *)(net + 0x12414) = cur + 0x3ec; /* @0x6b280-8 */
    } else {
        memcpy(dst, net + 0x424, (size_t)n);   /* @0x6b270 */
        *(int *)(void *)(net + 0x12414) = off; /* str r6 @0x6b274 */
    }
}

/* parse_gift_list @0x1d018..0x1d100 (helper sin nombre; bl 0x1d018
 * @0x21854 case 6 / @0x218fe case 7): p = net+0x410 @0x1d020-4;
 * off = *cursor @0x1d01c; dest[8] = ByteToInt(p,off) @0x1d02e-34;
 * dest[0xc] = ByteToInt(p,off+4) @0x1d038-40 (stores INT str
 * [r4,#8]/[r4,#0xc]); off += 8 @0x1d03c; por i (r7) 0..dest[0xc]-1
 * @0x1d0f0-f6 (r5 = dest + 4i @0x1d0f2):
 *   dest[0x28+4i] = ByteToInt(p,off) @0x1d04c-52
 *   len = ByteToInt(p,off+4) @0x1d058 (sp[4])
 *   memcpy(dest + 0x10 + 5i, net + 0x418 + off, len) @0x1d07e
 *     (r3 = i*5 @0x1d066-a; src = net + off + 0x418, 0x83<<3
 *      @0x1d06e-72 = p + off + 8)
 *   dest[0x10 + 5i + len] = 0 @0x1d08e
 *   off2 = off + 8 + len @0x1d092-8 (sp[0])
 *   dest[0x3c+4i] = ByteToInt(p,off2) @0x1d0a0
 *   dest[0x50+4i] = ByteToInt(p,off2+4) @0x1d0a6-ac
 *   len2 = ByteToInt(p,off2+8) @0x1d0b2 (sp[4])
 *   memcpy(dest + 0x68 + 32i, net + 0x41c + off2, len2) @0x1d0d6
 *     (r1 = off2 + 0x41c @0x1d0c6-cc con literal @0x1d104; src =
 *      p + off2 + 0xc @0x1d0bc-be: off' = off2 + 0xc)
 *   dest[0x68 + 32i + len2] = 0 @0x1d0e6
 *   off = off2 + 0xc + len2 @0x1d0e8-ee (sp[0x10] = off2+0xc
 *     @0x1d0bc; sp[0] = sp[0x10] + len2)
 * *cursor = off @0x1d0fe. */
static void save_parse_gift_list(uint8_t *net, uint8_t *dest, int *cursor)
{
    const uint8_t *p = net + 0x410;            /* @0x1d020-4 */
    int off = *cursor;                         /* ldr r5,[r2] @0x1d01c */
    int i, len, len2;

    *(int *)(void *)(dest + 8) = save_util_byte_to_int(p, off);   /* @0x1d02e-34 */
    *(int *)(void *)(dest + 0xc) = save_util_byte_to_int(p, off + 4); /* @0x1d038-40 */
    off += 8;                                  /* @0x1d03c */
    for (i = 0; i < *(int *)(void *)(dest + 0xc); i++) { /* @0x1d0f0-f6 */
        *(int *)(void *)(dest + 0x28 + 4 * i) =
            save_util_byte_to_int(p, off);     /* @0x1d04c-52 */
        len = save_util_byte_to_int(p, off + 4); /* @0x1d058 */
        memcpy(dest + 0x10 + 5 * i, p + off + 8, (size_t)len); /* @0x1d07e */
        dest[0x10 + 5 * i + len] = 0;          /* @0x1d08e */
        off = off + 8 + len;                   /* @0x1d092-8 */
        *(int *)(void *)(dest + 0x3c + 4 * i) =
            save_util_byte_to_int(p, off);     /* @0x1d0a0 */
        *(int *)(void *)(dest + 0x50 + 4 * i) =
            save_util_byte_to_int(p, off + 4); /* @0x1d0a6-ac */
        len2 = save_util_byte_to_int(p, off + 8); /* @0x1d0b2 */
        memcpy(dest + 0x68 + 32 * i, p + off + 0xc, (size_t)len2); /* @0x1d0d6 */
        dest[0x68 + 32 * i + len2] = 0;        /* @0x1d0e6 */
        off = off + 0xc + len2;                /* @0x1d0e8-ee */
    }
    *cursor = off;                             /* @0x1d0fe */
}

/* package_popup @0x1fb74..0x1fce6 (helper sin nombre; bl 0x1fb74
 * @0x21dce case 9 a==0 / @0x224e0 case 12 loop-exit): idx =
 * getSelectIndex bl 0x28d80 @0x1fb82; cash = getCashItemListTempStruct
 * bl 0x1fa18 @0x1fb88/0x1fb90/0x1fb6/0x1fbd6; pkg = cash[idx*4]
 * @0x1fb8e; item = cash[(idx+0x1e)*4] @0x1fb9a (sp[8]); memset
 * (sp+0x10, 0, 0x6a) @0x1fba4; rc = checkPackageItem(pkg) bl 0x666bc
 * @0x1fbaa. rc == 0 @0x1fbb2-4: putItemToInven((s16)pkg, (s16)cash
 * [(idx+0x1e)*4] ldrsh @0x1fbbe, rc) bl 0x65178 @0x1fbc4 y fin.
 * rc != 0 @0x1fbca-d4: sp[0x10] = (u16)pkg; sp[0x12] = (u16)sp[8];
 * strcpy(sp+0x3a, cash + (idx+0xf)*32) blx 0x1ad28 @0x1fbe2; n =
 * getPackageItemIndex(pkg) bl 0x666d0 @0x1fbe8; pkglist =
 * getPackageItemTempStruct bl 0x1fb64 @0x1fbee; 5 llamadas
 * setPackageItemInfo(sp+0x10, slot, pkglist[(n+A)*4+4],
 * pkglist[(n+B)*4]) bl 0x666ec @0x1fc0c/0x1fc30/0x1fc54/0x1fc78/
 * 0x1fc9a con (slot,A,B) = (0,4,0xa) (1,0xe,0x14) (2,0x18,0x1e)
 * (3,0x22,0x28) (4,0x2c,0x32); inv = *(GOT 0x792e8) @0x1fca8; slot =
 * searchEmptyIdx(inv, (s8)*(GOT 0x792f8)) bl 0x627ae @0x1fcb0;
 * putItemToInven((s16)sp[0x10], (s16)sp[0x12], 0) bl 0x65178
 * @0x1fcc4; memcpy(inv + slot*0x6a, sp+0x10, 0x6a) blx 0x1ad04
 * @0x1fcd2. */
static void save_package_popup(SaveCtx *s)
{
    uint8_t item[0x6a];
    int idx, pkg, itemv, rc, n, slot, i;
    int *cash;
    int *pkglist;
    uint8_t *inv;
    static const int pkg_a[5] = { 4, 0xe, 0x18, 0x22, 0x2c };
    static const int pkg_b[5] = { 0xa, 0x14, 0x1e, 0x28, 0x32 };

    idx = s->get_select_index ? s->get_select_index() : 0; /* bl 0x28d80 @0x1fb82 */
    cash = s->get_cash_item_list_temp_struct
               ? (int *)s->get_cash_item_list_temp_struct() : NULL;
    pkg = cash ? cash[idx * 4] : 0;            /* @0x1fb8e */
    itemv = cash ? cash[(idx + 0x1e) * 4] : 0; /* @0x1fb9a */
    memset(item, 0, 0x6a);                     /* blx 0x1ad10 @0x1fba4 */
    rc = s->check_package_item ? s->check_package_item(pkg) : 0; /* @0x1fbaa */
    if (rc == 0) {                             /* cmp/bne @0x1fbb2-4 */
        if (cash)
            itemv = *(int16_t *)(void *)(cash + (idx + 0x1e) * 4); /* ldrsh @0x1fbbe */
        if (s->put_item_to_inven)              /* bl 0x65178 @0x1fbc4 */
            s->put_item_to_inven((int16_t)pkg, itemv, rc);
        return;                                /* b 0x1fcd6 @0x1fbc8 */
    }
    *(uint16_t *)(void *)(item + 0) = (uint16_t)pkg;    /* strh @0x1fbd0 */
    *(uint16_t *)(void *)(item + 2) = (uint16_t)itemv;  /* @0x1fbce-d4 */
    if (cash)
        strcpy((char *)item + 0x2a,
               (const char *)cash + (idx + 0xf) * 32); /* blx 0x1ad28 @0x1fbe2 */
    n = s->get_package_item_index ? s->get_package_item_index(pkg) : 0; /* @0x1fbe8 */
    pkglist = s->get_package_item_temp_struct
                  ? s->get_package_item_temp_struct() : NULL; /* bl 0x1fb64 @0x1fbee */
    for (i = 0; i < 5; i++) {                  /* desenrollado @0x1fc0c-9a */
        int va = pkglist ? pkglist[(n + pkg_a[i]) * 4 + 4] : 0;
        int vb = pkglist ? pkglist[(n + pkg_b[i]) * 4] : 0;

        if (s->set_package_item_info)          /* bl 0x666ec */
            s->set_package_item_info(item, i, va, vb);
    }
    inv = s->p_792e8 ? *s->p_792e8 : NULL;     /* ldr r5,[r5] @0x1fca8 */
    slot = s->search_empty_idx
               ? s->search_empty_idx(inv,
                                     s->s8_792f8 ? (int)(int8_t)*s->s8_792f8 : 0)
               : 0;                            /* bl 0x627ae @0x1fcb0 */
    if (s->put_item_to_inven)                  /* bl 0x65178 @0x1fcc4 */
        s->put_item_to_inven((int16_t)*(uint16_t *)(void *)(item + 0),
                             (int16_t)*(int16_t *)(void *)(item + 2), 0);
    if (inv)
        memcpy(inv + slot * 0x6a, item, 0x6a); /* blx 0x1ad04 @0x1fcd2 */
}

/* Cuerpo comun de los cases 8/11 con off4==4 (@0x21b30..0x21d4e y su
 * copia literal @0x21f5e..0x2217a): createCashItemListStruct
 * bl 0x1f9fc @0x21b30/0x21f5e; n = ByteToInt(net+0x410,0x14)
 * @0x21b3c-4c -> *(GOT 0x79304); loop de items cash (r7) @0x21bee-f4
 * con base variable (r5 empieza 0x18 @0x21b4a):
 *   cash[i*4] = ByteToInt(p, base) @0x21b62
 *   cash[(i+0x1e)*4] = ByteToInt(p, base+4) @0x21b78
 *   cash[(i+0x3c)*4] = ByteToInt(p, base+8) @0x21b90
 *   cash[(i+0x5a)*4] = ByteToInt(p, base+0xc) @0x21ba8
 *   len = ByteToInt(p, base+0x10) @0x21bb0
 *   memcpy(cash + (i+0xf)*32, net + base + 0x424, len) @0x21bd2
 *     (r5 += 0x424 @0x21bca solo para calcular src = net+base+0x424)
 *   cash[(i+0xf)*32 + len] = 0 @0x21bda-e8 (plegado: i*32 + len +
 *     0x1e0, 0xe1+0xff @0x21be2-4)
 *   base = base + 0x14 + len @0x21bea (r5 = sp[0x14] + len)
 * loop de paquetes (r7 = 0..4, cmp #5 @0x21d0a) @0x21bfc-0x21d08:
 *   pkglist = getPackageItemTempStruct bl 0x1fb64 @0x21bfe y en cada
 *   lectura; 11 ints por j leidos de p+base+{0,4,8,0xc,0x10,0x14,
 *   0x18,0x1c,0x20,0x24,0x28} @0x21c0c-0x21d06 y escritos en
 *   pkglist[j*4 + 20k] (k = 0..10) = pkglist[j + 5k];
 *   base += 0x2c @0x21d08.
 * Al final: sp[0x10] = base de cash @0x21bf6; a = ByteToInt(p,
 * cash_end + 0xdc) @0x21d10-16; a == 0xd/0xe @0x21d1a-22 ->
 * NET_CloseSocket1(1) bl 0x6b2a0 @0x21d26/0x21d36 + popup
 * (0,-1,0x7549c/0x75510,0xf03300,-1,1) bl 0x2b334 @0x21d4c. El
 * caller hace makeDataPacket(tipo, 1) @0x21d50-2 (case 8) /
 * @0x2217e-80 (case 11). */
static void save_read_cash_packages(SaveCtx *s, uint8_t *net)
{
    const uint8_t *p = net + 0x410;
    int base, cash_end, i, j, len, a;
    uint8_t *cash;
    int *pkglist;

    if (s->create_cash_item_list_struct)       /* bl 0x1f9fc @0x21b30 */
        s->create_cash_item_list_struct();
    if (s->n_79304)                            /* str r0,[r3] @0x21b4c */
        *s->n_79304 = save_util_byte_to_int(p, 0x14);
    base = 0x18;                               /* movs r5,#0x18 @0x21b4a */
    for (i = 0; i < (s->n_79304 ? *s->n_79304 : 0); i++) { /* @0x21bee-f4 */
        cash = s->get_cash_item_list_temp_struct
                   ? s->get_cash_item_list_temp_struct() : NULL; /* @0x21b52 */
        if (cash == NULL)
            break;
        *(int *)(void *)(cash + i * 4) =
            save_util_byte_to_int(p, base);    /* @0x21b62 */
        *(int *)(void *)(cash + (i + 0x1e) * 4) =
            save_util_byte_to_int(p, base + 4);    /* @0x21b78 */
        *(int *)(void *)(cash + (i + 0x3c) * 4) =
            save_util_byte_to_int(p, base + 8);    /* @0x21b90 */
        *(int *)(void *)(cash + (i + 0x5a) * 4) =
            save_util_byte_to_int(p, base + 0xc);  /* @0x21ba8 */
        len = save_util_byte_to_int(p, base + 0x10); /* @0x21bb0 */
        memcpy(cash + (i + 0xf) * 32, net + base + 0x424,
               (size_t)len);                   /* @0x21bd2 (src plegado) */
        cash[(i + 0xf) * 32 + len] = 0;        /* @0x21bda-e8 */
        base = base + 0x14 + len;              /* r5 = sp[0x14]+len @0x21bea */
    }
    cash_end = base;                           /* str r5,[sp,#0x10] @0x21bf6 */
    if (s->create_package_item_struct)         /* bl 0x1fb48 @0x21bf8 */
        s->create_package_item_struct();
    for (j = 0; j < 5; j++) {                  /* r7 @0x21bfc-0x21d0a */
        static const int pk[11] = { 0, 4, 8, 0xc, 0x10, 0x14, 0x18,
                                    0x1c, 0x20, 0x24, 0x28 };
        int k;

        pkglist = s->get_package_item_temp_struct
                      ? s->get_package_item_temp_struct() : NULL; /* @0x21bfe */
        for (k = 0; k < 11; k++) {
            int e = j + 5 * k;

            if (pkglist)                       /* str r0,[r3,r4] @0x21c0e;
                                                * str r0,[r4,#4] @0x21c24 */
                pkglist[e] = save_util_byte_to_int(p, base + pk[k]);
        }
        base += 0x2c;                          /* @0x21d08 */
    }
    a = save_util_byte_to_int(p, cash_end + 0xdc); /* @0x21d10-16 */
    if (a == 0xd || a == 0xe) {                /* cmp/beq/bne @0x21d1a-22 */
        if (s->net_close_socket1)              /* movs r0,#1; bl 0x6b2a0 */
            s->net_close_socket1(1);           /* @0x21d26/0x21d36 */
        save_net_popup_fail(s, save_net_string(a == 0xd ? 0x7549c
                                                        : 0x75510));
    }
}

/* handleReadData @0x21360..0x2251c. Cabecera @0x21370-d4: net =
 * getNetStruct bl 0x6b070; si *(int*)(net+0x810) <= 0x3ff
 * @0x21378-84 -> epilogo directo (bl 0x2250c, SIN salida comun);
 * off0/off4/off8/offc = UTIL_ByteToInt(net+0x810, 0/4/8/0xc)
 * bl 0x6bd74 @0x21392-0x213b0; anti-duplicado @0x213b8-d4: si
 * net[4] >= 0 && net[4] == off0 && net[8] == off4 && net[0xc] ==
 * offc -> epilogo directo; switch 15 casos via
 * __gnu_thumb1_case_uhi bl 0x6e9a4 @0x213e4 con tabla @0x213e8
 * (targets 0x21406/0x214d8/0x215d4/0x21600/0x2168a/0x217e2/0x218d4/
 * 0x21b1a/0x21d98/0x21e24/0x21f4a/0x221d0/0x222bc/0x22368/0x22490 =
 * tipos 1..15); fuera de rango -> bl 0x224c4 @0x213e0 (salida
 * comun). SALIDA COMUN @0x224c4-dc: net[4] = off0, net[8] = off4,
 * net[0xc] = offc + trio setNetNoTouchTime bl 0x6b0e4 /
 * setNetEmptyPacketSendTime bl 0x6b128 / setDeadServerTime
 * bl 0x6b16c. EPILOGO @0x2250c-1c: canary + pop (el port no
 * necesita canary: ABI pura). Los segundos switches por byte de los
 * cases 9/10/14 son mecanismo GCC (__gnu_thumb1_case_uqi
 * @0x6e990 @0x21dc4/0x21ed8/0x223a0 con tablas @0x21dc8/0x21edc/
 * 0x223a4), NO funciones: se portan como switch(a). Guard net NULL
 * -> salida inmediata (defensivo port-only; el ASM @0x21370
 * derefearia). */
void save_handle_read_data(SaveCtx *s)
{
    uint8_t *net = s->get_network_struct ? s->get_network_struct() : NULL;
    const uint8_t *p;
    int off0, off4, off8, offc;
    int b, i;
    void *st;
    char *msg;

    if (net == NULL)                           /* defensivo port-only */
        return;
    if (*(int *)(void *)(net + 0x810) <= 0x3ff) /* cmp 0x3ff/bgt @0x21378-84 */
        return;                                /* bl 0x2250c @0x21384 */
    p = net + 0x810;                           /* @0x21388-8c */
    off0 = save_util_byte_to_int(p, 0);        /* @0x21392 */
    off4 = save_util_byte_to_int(p, 4);        /* @0x2139c */
    off8 = save_util_byte_to_int(p, 8);        /* @0x213a6 -> r6 */
    offc = save_util_byte_to_int(p, 0xc);      /* @0x213b0 */
    if (*(int *)(void *)(net + 4) >= 0 &&      /* ldr r3,[r2,#4] @0x213b8 */
        *(int *)(void *)(net + 4) == off0 &&
        *(int *)(void *)(net + 8) == off4 &&
        *(int *)(void *)(net + 0xc) == offc)
        return;                                /* bl 0x2250c @0x213d4 */
    if ((unsigned int)(off0 - 1) > 14u)        /* subs/cmp/bls @0x213d8-de */
        goto comun;                            /* bl 0x224c4 @0x213e0 */

    switch (off0) {
    case 1: {                                  /* @0x21406 */
        uint8_t *n1 = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x21406 */
        if (off4 == 4) {                       /* @0x2140e-10 */
            const uint8_t *q = n1 + 0x410;     /* @0x2141c-20 */
            int aa, bb;

            aa = save_util_byte_to_int(q, 0x14);   /* @0x21426 -> r6 */
            bb = save_util_byte_to_int(q, 0x18);   /* @0x21430 */
            if (aa == 0xd || aa == 0xe) {      /* @0x21434-3c */
                msg = s->msg_7922c ? *s->msg_7922c : NULL; /* @0x21448 */
                if (s->net_close_socket1)      /* movs r0,#1 @0x2143e/50 */
                    s->net_close_socket1(1);   /* bl 0x6b2a0 @0x21440/50 */
                if (msg) {
                    strcpy(msg, save_net_string(aa == 0xd ? 0x7549c
                                                          : 0x75510));
                }                              /* blx 0x1ad28 @0x2145e */
                if (s->set_popup_info)         /* bl 0x2b334 @0x21472 */
                    s->set_popup_info(0, -1, msg ? msg : "",
                                      0xf03300, -1, 1);
            }
            if (s->set_nothing_server_save_data)   /* bl 0x1d350 @0x2147e */
                s->set_nothing_server_save_data(bb <= 0 ? 1 : 0);
            save_make_data_packet(s, 1, 1);    /* via 0x224a0 @0x21482-6 */
            goto comun;                        /* b 0x224c4 @0x2148a... */
        }
        if (off4 != 6)                         /* @0x21412-14 */
            goto comun;                        /* bl 0x224c4 @0x21416 */
        /* off4 == 6: cola compartida con case 2 @0x2148a-d4. */
        {
            const uint8_t *q = n1 + 0x410;
            int aa = save_util_byte_to_int(q, 0x14); /* @0x21492 */

            msg = s->msg_7922c ? *s->msg_7922c : NULL;   /* @0x2149c */
            if (msg)
                memcpy(msg, n1 + 0x428, (size_t)aa);     /* @0x214a6 */
            if (msg)
                msg[aa] = 0;                   /* strb r6,[r5,r7] @0x214b2 */
            if (s->set_popup_info)             /* bl 0x2b334 @0x214c2 */
                s->set_popup_info(0x75569, 0xfff9d7, msg ? msg : "",
                                  0x1a, 0xffad33, -1);
            if (s->set_game_status_game_menu)  /* movs r0,#0x10 @0x214c6 */
                s->set_game_status_game_menu(0x10); /* bl 0x29eac @0x214c8 */
            if (s->set_select_index)           /* r0 = r6 = 0 @0x214cc */
                s->set_select_index(0);        /* bl 0x28d70 @0x214ce */
            n1[0] = 0;                         /* strb r6,[r4] @0x214d2 */
            goto comun;                        /* bl 0x224c4 @0x214d4 */
        }
    }
    case 2: {                                  /* @0x214d8 */
        uint8_t *n2 = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x214d8 */
        void *ranking = s->get_net_ranking_struct
                            ? s->get_net_ranking_struct() : NULL; /* @0x214de */
        if (off4 == 4) {                       /* @0x214e6-8 */
            save_make_data_packet(s, 2, 1);    /* via 0x2249e @0x214f4-6 */
            goto comun;
        }
        if (off4 != 6)                         /* @0x214ea-ec */
            goto comun;                        /* bl 0x224c4 @0x214ee */
        {
            const uint8_t *q = n2 + 0x410;
            int fila, col;
            int aa = save_util_byte_to_int(q, 0x14); /* @0x214fa-506 */

            if (s->set_net_handle_result)      /* bl 0x6b1b0 @0x2150c */
                s->set_net_handle_result(aa);
            if (aa != 5) {                     /* cmp #5/bne @0x21510-12 */
                save_net_popup_fail(s, save_net_string(0x75576)); /* @0x215b4-c6 */
                n2[0] = 0;                     /* strb r3,[r2] @0x215ce */
                goto comun;                    /* bl 0x224c4 @0x215d0 */
            }
            for (fila = 0; fila < 4; fila++) { /* r5, cmp #4 @0x2158a */
                for (col = 0; col < 8; col++) {    /* r6, cmp #8 @0x2157e */
                    int cell = fila * 0x80 + 0x18 + col * 0x10; /* @0x21598-9c */
                    int v = save_util_byte_to_int(q, cell); /* @0x21520 */
                    int v2 = save_util_byte_to_int(q, cell + 8); /* @0x21558 */
                    int v3 = save_util_byte_to_int(q, cell + 0xc); /* @0x2156a */

                    if (ranking) {
                        *(int *)(void *)((uint8_t *)ranking + 0xa0
                                         + fila * 0x20 + col * 4) = v; /* @0x2152e */
                        memcpy((uint8_t *)ranking + fila * 0x28 + col * 5,
                               q + cell + 4, 4);   /* @0x21546 */
                        ((uint8_t *)ranking)[fila * 0x28 + col * 5 + 4] = 0; /* @0x21550 */
                        *(int *)(void *)((uint8_t *)ranking + 0xa0
                                         + fila * 0x20 + col * 4 + 0x120) = v2; /* @0x21566 */
                        *(int *)(void *)((uint8_t *)ranking + 0xa0
                                         + fila * 0x20 + col * 4 + 0x140) = v3; /* @0x2157a */
                    }
                }
            }
            if (s->set_popup_type)             /* movs r0,#0 @0x215a6 */
                s->set_popup_type(0);          /* bl 0x29e14 @0x215a8 */
            if (s->set_game_status_game_menu)  /* movs r0,#0x14 @0x215ac */
                s->set_game_status_game_menu(0x14); /* bl 0x29eac @0x215ae */
            n2[0] = 0;                         /* @0x215ce */
            goto comun;                        /* @0x215d0 */
        }
    }
    case 3:                                    /* @0x215d4 */
        if (off4 == 5) {                       /* @0x215d6-8 */
            save_make_data_packet(s, 3, 2);    /* b 0x21772 @0x215ec-ee */
            goto comun;
        }
        if (off4 == 4) {                       /* @0x215de-e2 */
            save_make_data_packet(s, 3, 1);    /* via 0x2249e @0x215e8 */
            goto comun;
        }
        if (off4 != 6)                         /* @0x215da-dc */
            goto comun;                        /* bl 0x224c4 @0x215e4 */
        if (s->success_save_file_upload)       /* bl 0x1dc2c @0x215f2 */
            s->success_save_file_upload();
        if (s->set_popup_info)                 /* @0x215f6-fe -> 0x2166a-74 */
            s->set_popup_info(0, -1, save_net_string(0x75599),
                              0xfff9d7, -1, 1);
        if (s->set_popup_next_step_type)       /* movs r0,#0 @0x21678 */
            s->set_popup_next_step_type(0);    /* bl 0x277d8 @0x2167a */
        {                                      /* @0x2167e-84 */
            uint8_t *n3 = s->get_network_struct
                              ? s->get_network_struct() : NULL;
            if (n3)
                n3[0] = 0;                     /* strb r3,[r0] @0x21684 */
        }
        goto comun;                            /* bl 0x224c4 @0x21686 */
    case 4:                                    /* @0x21600 */
        /* NOTA wrapper-exit (verificado en binario): las etiquetas
         * internas 0x2249e y 0x224a0 hacen 'bl 0x20914; b 0x224c4'
         * — tras cualquier makeDataPacket via wrapper el control va
         * SIEMPRE a la salida comun, sin fall-through. */
        if (off4 == 1) {                       /* @0x2160a-c */
            if (s->n_79234)                    /* movs r4,#0; str @0x2161a */
                *s->n_79234 = 0;
            if (s->n_79238)                    /* str r1,[r3] @0x21620 */
                *s->n_79238 = offc;
            {
                uint8_t *n6 = s->get_network_struct
                                  ? s->get_network_struct() : NULL;
                if (n6)                        /* bl 0x6b070 @0x21622 */
                    *(int *)(void *)(n6 + 0x12414) = 0; /* @0x21628 */
            }
            save_make_temp_data_buffer(s, off8);   /* bl 0x6b24c @0x2162c */
            save_make_data_packet(s, 4, 5);    /* via 0x2249e @0x21648 */
            goto comun;                        /* b 0x224c4 @0x224a2 */
        }
        if (off4 == 2) {                       /* @0x21602-4 */
            if (s->n_79234)                    /* ldr/ldr/adds/str @0x21638-c */
                (*s->n_79234)++;
            save_make_temp_data_buffer(s, off8);   /* bl 0x6b24c @0x2163e */
            if (offc != 0) {                   /* cmp/beq @0x21644-6 */
                save_make_data_packet(s, 4, 5);    /* via 0x224a0 @0x2164c */
                goto comun;                    /* b 0x224c4 @0x224a2 */
            }
            save_make_recovery_save_data(s);   /* bl 0x1d42c @0x21650 */
            save_make_data_packet(s, 4, 6);    /* via 0x224a0 @0x21654-8 */
            goto comun;                        /* b 0x224c4 @0x224a2 */
        }
        if (off4 == 3) {                       /* @0x21606-8 */
            if (s->success_save_file_download) /* bl 0x1d4c8 @0x2165e */
                s->success_save_file_download();
            if (s->set_popup_info)             /* @0x21662-74 */
                s->set_popup_info(0, -1, save_net_string(0x755b2),
                                  0xfff9d7, -1, 1);
            if (s->set_popup_next_step_type)   /* @0x2167a */
                s->set_popup_next_step_type(0);
            {
                uint8_t *n5 = s->get_network_struct
                                  ? s->get_network_struct() : NULL;
                if (n5)
                    n5[0] = 0;                 /* @0x21684 */
            }
            goto comun;                        /* bl 0x224c4 @0x21686 */
        }
        goto comun;                            /* bl 0x224c4 @0x2160e */
    case 5: {                                  /* @0x2168a */
        void *item = s->get_send_gift_item
                         ? s->get_send_gift_item() : NULL; /* bl 0x1f010 @0x2168a */
        if (off4 == 4) {                       /* @0x2169a-c */
            uint8_t *n8 = s->get_network_struct
                              ? s->get_network_struct() : NULL; /* @0x216a2 */
            int aa = save_util_byte_to_int(n8 + 0x410, 0x14); /* @0x216ae */

            if (aa == 0xd || aa == 0xe) {      /* @0x216b2-ba */
                if (s->net_close_socket1)      /* @0x21700/0x21710 */
                    s->net_close_socket1(1);
                save_net_popup_fail(s, save_net_string(aa == 0xd
                                                           ? 0x7549c
                                                           : 0x75510));
            }
            save_make_data_packet(s, 5, 1);    /* @0x2172c-e SIEMPRE */
            goto comun;
        }
        if (off4 == 5) {                       /* @0x21692-4 */
            uint8_t *n9 = s->get_network_struct
                              ? s->get_network_struct() : NULL; /* @0x21732 */
            int aa = save_util_byte_to_int(n9 + 0x410, 0x14); /* @0x2173e */

            if (aa == 0xa) {                   /* cmp/bne @0x21742-4 */
                int id = item ? (int16_t)*(uint16_t *)(void *)item
                              : 0;             /* ldrh/sxth @0x21746-50 */
                int idx = s->get_send_gift_inven_index
                              ? s->get_send_gift_inven_index() : 0; /* @0x21748 */
                int rc = s->remove_item_from_inven_use_idx
                             ? s->remove_item_from_inven_use_idx(id, 1,
                                 (int8_t)idx) : 0; /* bl 0x62f88 @0x21758 */
                if (rc != 0)                   /* cmp/beq @0x2175c-e */
                    save_net_save_both(s);     /* @0x21768-6c */
            }
            save_make_data_packet(s, 5, 2);    /* @0x21770-4 SIEMPRE */
            goto comun;
        }
        if (off4 == 6) {                       /* @0x21696-8 */
            uint8_t *na = s->get_network_struct
                              ? s->get_network_struct() : NULL; /* @0x21778 */
            int aa = save_util_byte_to_int(na + 0x410, 0x14); /* @0x21784 */
            char buf[0x80];

            if (s->net_close_socket1)          /* movs r0,#1 @0x2178c */
                s->net_close_socket1(1);       /* bl 0x6b2a0 @0x2178e */
            if (aa >= 0) {                     /* cmp/blt @0x21794-6 */
                memset(buf, 0, 0x80);          /* blx 0x1ad10 @0x2179e */
                if (s->set_send_gift_inven_index)  /* rsbs r5 @0x217a2 */
                    s->set_send_gift_inven_index(-1); /* bl 0x1efc4 @0x217a4 */
                sprintf(buf, save_net_string(aa == 0 ? 0x755cb : 0x75630),
                        aa);                   /* blx 0x1ad34 @0x217ba */
                if (s->set_popup_info)         /* via 0x22292 @0x217cc */
                    s->set_popup_info(0, -1, buf, 0xfff9d7, -1, 1);
                goto comun;                    /* b 0x224c4 @0x22296 */
            }
            if (s->set_popup_info)             /* via 0x22290 @0x217de */
                s->set_popup_info(0, -1, save_net_string(0x756cf),
                                  0xf03300, -1, 1);
            goto comun;
        }
        goto comun;                            /* bl 0x224c4 @0x2169e */
    }
    case 6: {                                  /* @0x217e2 */
        uint8_t *nb = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x217e2 */
        void *gift = s->get_get_gift_list_struct
                         ? s->get_get_gift_list_struct() : NULL; /* @0x217e8 */
        int cursor = 0x14;                     /* movs r1,#0x14 @0x217f0 */
        if (off4 == 4) {                       /* @0x217f4-6 */
            int aa = save_util_byte_to_int(nb + 0x410, 0x14); /* @0x21808 */
            cursor += 4;                       /* @0x2180c-10 */

            if (aa == 0xd || aa == 0xe) {      /* @0x21812-1a */
                if (s->net_close_socket1)      /* @0x2181c/0x2182c */
                    s->net_close_socket1(1);
                save_net_popup_fail(s, save_net_string(aa == 0xd
                                                           ? 0x7549c
                                                           : 0x75510));
            }
            save_make_data_packet(s, 6, 1);    /* @0x21848-a SIEMPRE */
            goto comun;
        }
        if (off4 != 6)                         /* @0x217f8-fa */
            goto comun;                        /* bl 0x224c4 @0x217fc */
        save_parse_gift_list(nb, (uint8_t *)gift, &cursor); /* bl 0x1d018 @0x21854 */
        b = save_util_byte_to_int(nb + 0x410, cursor); /* @0x21858-60 */
        cursor += 4;                           /* @0x2186a-c */
        msg = s->msg_7922c ? *s->msg_7922c : NULL; /* @0x21874 */
        if (msg) {
            memcpy(msg, nb + 0x414 + (cursor - 4), (size_t)b); /* @0x2187a */
            msg[b] = 0;                        /* @0x21882 */
        }
        if (s->set_popup_info)                 /* bl 0x2b334 @0x21896 */
            s->set_popup_info(0x75569, 0xfff9d7, msg ? msg : "",
                              0x1a, 0xffad33, -1);
        {                                      /* @0x2189a-a2 */
            void *gift2 = s->get_get_gift_list_struct
                              ? s->get_get_gift_list_struct() : NULL;
            if (gift2 && *(uint8_t *)gift2 == 0) {   /* ldrb/cmp @0x2189e-a2 */
                if (s->set_popup_type)         /* bl 0x29e14 @0x218a4 */
                    s->set_popup_type(0);
            }
        }
        if (gift && *(int *)(void *)((uint8_t *)gift + 8) <= 0) { /* @0x218a8-ac */
            if (s->set_popup_info)             /* @0x218ae-be */
                s->set_popup_info(0, -1, save_net_string(0x75749),
                                  0xf03300, -1, 1);
            if (s->net_close_socket1)          /* via 0x2248a @0x218c2-4 */
                s->net_close_socket1(1);
        }
        if (s->change_in_game_menu)            /* movs r0,#0xd @0x218c8 */
            s->change_in_game_menu(0xd, 1);    /* bl 0x2cbb0 @0x218cc */
        nb[0] = 0;                             /* via 0x22362 @0x218d0-4 */
        goto comun;
    }
    case 7: {                                  /* @0x218d4 */
        uint8_t *nc = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x218d4 */
        void *gift = s->get_get_gift_list_struct
                         ? s->get_get_gift_list_struct() : NULL; /* @0x218da */
        uint8_t item[0x6a];
        int cursor = 0x14;                     /* movs r3,#0x14 @0x218e0 */
        int id, lvl, idx, len, slot, k;
        uint8_t *inv = NULL;
        int hud = 0;
        const uint8_t *q = nc + 0x410;

        if (off4 == 4) {                       /* @0x218e6-8 */
            save_make_data_packet(s, 7, 1);    /* via 0x2249e @0x218f4-6 */
            goto comun;
        }
        if (off4 != 6)                         /* @0x218ea-ec */
            goto comun;                        /* bl 0x224c4 @0x218ee */
        save_parse_gift_list(nc, (uint8_t *)gift, &cursor); /* bl 0x1d018 @0x218fe */
        memset(item, 0, 0x6a);                 /* blx 0x1ad10 @0x2190e */
        id = save_util_byte_to_short(q, cursor);   /* bl 0x6bd9e @0x2191e */
        *(uint16_t *)(void *)(item + 0) = (uint16_t)id; /* @0x21928-2a */
        if (id < 0)                            /* cmp/bge @0x2192c-e */
            goto case7_pop;                    /* b 0x21ade @0x21930 */
        lvl = save_util_byte_to_short(q, cursor + 2); /* @0x21936 */
        *(uint16_t *)(void *)(item + 2) = (uint16_t)lvl; /* @0x21940-6 */
        item[4] = nc[0x414 + cursor];          /* ldrb @0x2194c-56 */
        for (k = 0; k < 3; k++)                /* @0x2195e-72 */
            *(uint16_t *)(void *)(item + 6 + 2 * k) =
                (uint16_t)save_util_byte_to_short(q, cursor + 5 + 2 * k);
        item[0xc] = nc[0x41b + cursor];        /* @0x2197c-86 */
        *(uint16_t *)(void *)(item + 0xe) =
            (uint16_t)save_util_byte_to_short(q, cursor + 0xc); /* @0x2198c-96 */
        *(uint16_t *)(void *)(item + 0x10) =
            (uint16_t)save_util_byte_to_short(q, cursor + 0xe); /* @0x2199c-a2 */
        item[0x12] = nc[0x420 + cursor];       /* @0x219a4-b0 */
        *(uint16_t *)(void *)(item + 0x14) =
            (uint16_t)save_util_byte_to_short(q, cursor + 0x11); /* @0x219b2-c2 */
        *(uint16_t *)(void *)(item + 0x16) =
            (uint16_t)save_util_byte_to_short(q, cursor + 0x13); /* @0x219c6-d0 */
        for (k = 0; k < 6; k++)                /* @0x219d4-e6 */
            item[0x18 + k] = nc[0x425 + cursor + k];
        for (k = 0; k < 6; k++)                /* @0x219fa-0x21a10 */
            *(uint16_t *)(void *)(item + 0x1e + 2 * k) =
                (uint16_t)save_util_byte_to_short(q, cursor + 0x1b + 2 * k);
        len = save_util_byte_to_int(q, cursor + 0x27); /* @0x21a12-18 */
        memcpy(item + 0x2a, nc + 0x43b + cursor, (size_t)len); /* @0x21a2e */
        item[0x2a + len] = 0;                  /* @0x21a3e */
        cursor = cursor + 0x2b + len;          /* @0x21a3c */
        idx = s->get_item_inven_type
                  ? s->get_item_inven_type(id) : 0; /* bl 0x62930 @0x21a44 */
        if (idx == 0) {                        /* @0x21a4a-52 */
            inv = s->p_792e8 ? *s->p_792e8 : NULL;   /* @0x21aba */
            hud = s->s8_792f8 ? (int)(int8_t)*s->s8_792f8 : 0; /* @0x21a56-8 */
        } else if (idx == 2) {                 /* @0x21a4c-50 */
            inv = s->p_79314 ? *s->p_79314 : NULL;   /* @0x21aba */
            hud = s->s8_79310 ? (int)(int8_t)*s->s8_79310 : 0; /* @0x21ab6 */
        } else {
            goto case7_pop;                    /* bne 0x21ade @0x21a4e */
        }
        slot = s->search_empty_idx ? s->search_empty_idx(inv, hud) : 0; /* @0x21abe */
        if (s->put_item_to_inven)              /* bl 0x65178 @0x21ace */
            s->put_item_to_inven(id, lvl, (int8_t)item[0x12]);
        if (inv)
            memcpy(inv + slot * 0x6a, item, 0x6a); /* blx 0x1ad04 @0x21ada */
case7_pop:                                     /* @0x21ade */
        if (s->set_popup_info)                 /* @0x21ade-f0 */
            s->set_popup_info(0, -1, save_net_string(0x75768),
                              0xfff9d7, -1, 1);
        {                                      /* @0x21af4-fa */
            void *gift3 = s->get_get_gift_list_struct
                              ? s->get_get_gift_list_struct() : NULL;
            if (gift3)
                *(int *)(void *)((uint8_t *)gift3 + 4) = 0; /* str r4,[r0,#4] */
        }
        if (s->set_select_index)               /* movs r0,r4 = 0 @0x21afc */
            s->set_select_index(0);            /* bl 0x28d70 @0x21afe */
        save_net_save_both(s);                 /* @0x21b0a-e */
        nc[0] = 0;                             /* strb r4,[r0] @0x21b14 */
        goto comun;                            /* bl 0x224c4 @0x21b16 */
    }
    case 8:                                    /* @0x21b1a */
    case 11: {                                 /* @0x21f4a */
        uint8_t *nd = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x21b1a/0x21f4a */
        if (off4 == 4) {                       /* @0x21b22-4/0x21f52-4 */
            save_read_cash_packages(s, nd);
            save_make_data_packet(s, off0, 1); /* @0x21d50-2/0x2217e-80 */
            goto comun;
        }
        if (off4 != 6)                         /* @0x21b26-8/0x21f56-8 */
            goto comun;                        /* bl 0x224c4 @0x21b2a/0x21f5a */
        {
            const uint8_t *q = nd + 0x410;
            int aa = save_util_byte_to_int(q, 0x14); /* @0x21d5c-5e/0x2218c */

            msg = s->msg_7922c ? *s->msg_7922c : NULL; /* @0x21d68/0x22196 */
            if (msg)
                memcpy(msg, nd + 0x428, (size_t)aa); /* @0x21d74/0x221a2 */
            if (msg)
                msg[aa] = 0;                   /* @0x21d80/0x221ae */
            if (s->set_popup_info)             /* @0x21d90/0x221be */
                s->set_popup_info(0x75569, 0xfff9d7, msg ? msg : "",
                                  0x1a, 0xffad33, -1);
            if (s->change_in_game_menu)        /* r0 = 0xe/0x10 @0x21d94/0x221c2 */
                s->change_in_game_menu(off0 == 8 ? 0xe : 0x10, 1);
            nd[0] = 0;                         /* @0x221cc (case 11) */
            goto comun;                        /* @0x221ce */
        }
    }
    case 9: {                                  /* @0x21d98 */
        uint8_t *ne = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x21d98-0x21db4 */
        const uint8_t *q = ne + 0x410;
        int aa = save_util_byte_to_int(q, 0x14);   /* @0x21db8 */

        if ((unsigned int)aa > 4u) {           /* cmp #4/bhi @0x21dbc-be */
            ne[0] = 0;                         /* @0x21e1e-20 */
            goto comun;
        }
        switch (aa) {                          /* tabla @0x21dc8 via 0x6e990 */
        case 0:                                /* @0x21dce */
            save_package_popup(s);             /* bl 0x1fb74 @0x21dce */
            if (s->set_popup_info)             /* @0x21dd2-e2 */
                s->set_popup_info(0, -1, save_net_string(0x7577d),
                                  0xfff9d7, -1, 1);
            save_net_save_both(s);             /* @0x21dee-f2 */
            break;                             /* b 0x21e1e @0x21df6 */
        case 1:                                /* @0x21df8 */
            save_net_popup_fail(s, save_net_string(0x75796));
            break;
        case 2:                                /* @0x21dfe */
            save_net_popup_fail(s, save_net_string(0x757e9));
            break;
        case 3:                                /* @0x21e04 */
            save_net_popup_fail(s, save_net_string(0x75840));
            break;
        default:                               /* @0x21e0a (a == 4) */
            save_net_popup_fail(s, save_net_string(0x758b8));
            break;
        }
        ne[0] = 0;                             /* @0x21e1e-20 */
        goto comun;                            /* b 0x224c4 @0x21e22 */
    }
    case 10: {                                 /* @0x21e24 */
        uint8_t *nf = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x21e24 */
        const uint8_t *q = nf + 0x410;
        if (off4 == 4) {                       /* @0x21e2c-e */
            int aa = save_util_byte_to_int(q, 0x14); /* @0x21e88 */

            if (aa == 0xd || aa == 0xe) {      /* @0x21e8c-94 */
                if (s->net_close_socket1)      /* @0x21e96/0x21ea6 */
                    s->net_close_socket1(1);
                save_net_popup_fail(s, save_net_string(aa == 0xd
                                                           ? 0x7549c
                                                           : 0x75510));
            }
            save_make_data_packet(s, 0xa, 1);  /* @0x21ec2-4 SIEMPRE */
            goto comun;
        }
        if (off4 != 6)                         /* @0x21e2e-32 */
            goto comun;                        /* b 0x224c4 @0x21e32 */
        {
            int aa = save_util_byte_to_int(q, 0x14); /* @0x21ece */

            if ((unsigned int)aa > 4u)         /* cmp/bls @0x21ed2-4 */
                goto cierra;                   /* b 0x22488 @0x21ed6 */
            switch (aa) {                      /* tabla @0x21edc via 0x6e990 */
            case 0:                            /* @0x21ee2 */
                if (s->set_popup_type)         /* movs r0,#0 @0x21ee2 */
                    s->set_popup_type(0);      /* bl 0x29e14 @0x21ee4 */
                st = s->p_79318 ? *s->p_79318 : NULL;    /* @0x21eec */
                if (st) {
                    void *unit = *(void **)st; /* ldr r0,[r3] @0x21eee */
                    if (unit) {
                        *(int *)(void *)((uint8_t *)unit + 0x1c) =
                            *(int *)(void *)((uint8_t *)unit + 0x20); /* @0x21ef0-2 */
                        *(int *)(void *)((uint8_t *)unit + 0x24) =
                            *(int *)(void *)((uint8_t *)unit + 0x28); /* @0x21ef4-6 */
                        if (s->set_unit_status)    /* r1 = 0 @0x21eea */
                            s->set_unit_status(unit, 0); /* bl 0x58df0 @0x21ef8 */
                    }
                }
                if (s->b_7931c)                /* movs r2,#0x12 @0x21efe */
                    *s->b_7931c = 0x12;        /* strb @0x21f04 */
                if (s->n_79320)                /* movs r2,#0x1e @0x21f08 */
                    *s->n_79320 = 0x1e;        /* str @0x21f0c */
                if (s->set_game_play_status)   /* movs r0,#2 @0x21f00 */
                    s->set_game_play_status(2);    /* bl 0x22850 @0x21f0e */
                if (s->set_game_status_game_playing) /* movs r0,#1 @0x21f12 */
                    s->set_game_status_game_playing(1); /* bl 0x4a8c4 @0x21f14 */
                break;                         /* b 0x22488 @0x21f18 */
            case 1:                            /* @0x21f1a */
                save_net_popup_fail(s, save_net_string(0x75796));
                goto cierra;
            case 2:                            /* @0x21f24 */
                save_net_popup_fail(s, save_net_string(0x757e9));
                goto cierra;
            case 3:                            /* @0x21f2e */
                save_net_popup_fail(s, save_net_string(0x75840));
                goto cierra;
            default:                           /* @0x21f38 (a == 4) */
                save_net_popup_fail(s, save_net_string(0x758b8));
                goto cierra;
            }
            goto cierra;                       /* case 0 -> 0x22488 */
        }
    }
    case 12: {                                 /* @0x221d0 */
        uint8_t *ng = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x221d0 */
        const uint8_t *q = ng + 0x410;
        int aa = save_util_byte_to_int(q, 0x14);   /* @0x221e8-f0 */
        if (off4 == 4) {                       /* @0x221d8-ba */
            save_make_data_packet(s, 0xc, 1);  /* via 0x2249e @0x221e4-6 */
            goto comun;
        }
        if (off4 != 6)                         /* @0x221dc-e0 */
            goto comun;                        /* b 0x224c4 @0x221e0 */
        if (aa != 0 && aa != 1)                /* @0x221f6-fa */
            goto case12_cero;                  /* bne 0x222b6 @0x221fa */
        if (aa == 1) {                         /* @0x221f8-fc */
            if (s->set_popup_info)             /* @0x222a2-b2 */
                s->set_popup_info(0, -1, save_net_string(0x75796),
                                  0xf03300, -1, 1);
            goto case12_cero;                  /* cae @0x222b6 */
        }
        {                                      /* a == 0 @0x221fe */
            int idx = s->get_select_index ? s->get_select_index() : 0; /* @0x221fe */
            int *cash = s->get_cash_item_list_temp_struct
                            ? (int *)s->get_cash_item_list_temp_struct()
                            : NULL;            /* bl 0x1fa18 @0x22204 */
            int cnt = cash ? cash[(idx + 0x3c) * 4] : 0; /* @0x22208-e */

            for (i = 0; i < cnt; i++) {        /* @0x2229a-e */
                void *unit = NULL;
                int r;
                st = s->p_79318 ? *s->p_79318 : NULL; /* @0x22262-4 */
                if (st)
                    unit = *(void **)st;
                r = s->item_use_first_idx
                        ? s->item_use_first_idx(
                              s->p_792e8 ? *s->p_792e8 : NULL,
                              s->s8_792f8 ? (int)(int8_t)*s->s8_792f8 : 0,
                              0x311) : 0;     /* bl 0x65344 @0x22270 */
                r = s->use_item
                        ? s->use_item(0x311, unit, r) : 0; /* bl 0x63150 @0x2227a */
                if (r != 0)                    /* cmp/bne @0x2227e-80 */
                    continue;                  /* b 0x22298 @0x22280 */
                save_net_popup_fail(s, save_net_string(0x7590f)); /* @0x22282-92 via 0x22290 */
                goto case12_cero;              /* b 0x224c4 @0x22294 */
            }
            save_package_popup(s);             /* via 0x224e0: bl 0x1fb74 */
            if (s->set_popup_info)             /* @0x224e4-f6 */
                s->set_popup_info(0, -1, save_net_string(0x7577d),
                                  0xfff9d7, -1, 1);
            save_net_save_both(s);             /* @0x224fa-0x22506 */
        }
case12_cero:                                   /* @0x222b6 */
        ng[0] = 0;                             /* movs r3,#0; strb @0x222b8 */
        goto comun;                            /* b 0x224c4 @0x222ba */
    }
    case 13: {                                 /* @0x222bc */
        uint8_t *nh = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x222bc */
        const uint8_t *q = nh + 0x410;
        if (off4 == 4) {                       /* @0x222c4-6 */
            int aa = save_util_byte_to_int(q, 0x14); /* @0x222d8 */

            if (aa == 0xd || aa == 0xe) {      /* @0x222dc-e4 */
                if (s->net_close_socket1)      /* @0x222e6/0x222f6 */
                    s->net_close_socket1(1);
                save_net_popup_fail(s, save_net_string(aa == 0xd
                                                           ? 0x7549c
                                                           : 0x75510));
            }
            save_make_data_packet(s, 0xd, 1);  /* via 0x2249e @0x22312-4 */
            goto comun;
        }
        if (off4 != 6)                         /* @0x222c8-ca */
            goto comun;                        /* b 0x224c4 @0x222cc */
        if (s->create_cash_dungeon_struct)     /* bl 0x208e8 @0x22316 */
            s->create_cash_dungeon_struct();
        {                                      /* @0x2231a-40 (5 bl 0x20904) */
            uint8_t *cd;
            cd = s->get_cash_dungeon_temp_struct
                     ? s->get_cash_dungeon_temp_struct() : NULL;
            if (cd) cd[2] = nh[0x424];         /* @0x22320-2 */
            cd = s->get_cash_dungeon_temp_struct
                     ? s->get_cash_dungeon_temp_struct() : NULL;
            if (cd) cd[3] = nh[0x425];         /* @0x22328-2c */
            cd = s->get_cash_dungeon_temp_struct
                     ? s->get_cash_dungeon_temp_struct() : NULL;
            if (cd) cd[0] = nh[0x426];         /* @0x22332-6 */
            cd = s->get_cash_dungeon_temp_struct
                     ? s->get_cash_dungeon_temp_struct() : NULL;
            if (cd) cd[1] = nh[0x427];         /* @0x22338-40 */
            cd = s->get_cash_dungeon_temp_struct
                     ? s->get_cash_dungeon_temp_struct() : NULL;
            if (cd)                            /* @0x22342-56 */
                *(int *)(void *)(cd + 8) =
                    save_util_byte_to_int(q, 0x18); /* str r0,[r5,#8] @0x22356 */
        }
        if (s->change_in_game_menu)            /* movs r0,#0x12 @0x22358 */
            s->change_in_game_menu(0x12, 1);   /* bl 0x2cbb0 @0x2235a */
        if (s->handle_cash_dungeon_question)   /* bl 0x2118c @0x2235e */
            s->handle_cash_dungeon_question();
        nh[0] = 0;                             /* via 0x22362 @0x22364 */
        goto comun;                            /* b 0x224c4 @0x22366 */
    }
    case 14: {                                 /* @0x22368 */
        uint8_t *ni = s->get_network_struct
                          ? s->get_network_struct() : NULL; /* @0x22368 */
        uint8_t *play = s->get_cash_dungeon_play_struct
                            ? s->get_cash_dungeon_play_struct() : NULL; /* @0x2236e */
        const uint8_t *q = ni + 0x410;
        if (off4 == 4) {                       /* @0x2237e-80 */
            save_make_data_packet(s, 0xe, 1);  /* via 0x2249e @0x22382-4 */
            goto comun;
        }
        if (off4 != 6)                         /* @0x2237a-c */
            goto comun;                        /* b 0x224c4 @0x2237e */
        {
            int aa = save_util_byte_to_int(q, 0x14); /* @0x22392 */
            if ((unsigned int)aa > 4u)         /* cmp/bls @0x22396-8 */
                goto cierra;                   /* b 0x22488 @0x2239a */
            switch (aa) {                      /* tabla @0x223a4 via 0x6e990 */
            case 0: {                          /* @0x223aa */
                uint8_t *cd;
                void *st2;
                int bb = save_util_byte_to_int(q, 0x18); /* @0x223ac-e */

                msg = s->msg_7922c ? *s->msg_7922c : NULL; /* @0x223b8 */
                if (msg) {
                    memcpy(msg, ni + 0x42c, (size_t)bb); /* @0x223bc-c2 */
                    msg[bb] = 0;               /* @0x223cc */
                }
                if (s->set_popup_info)         /* @0x223ce-dc */
                    s->set_popup_info(0x75569, 0xfff9d7, msg ? msg : "",
                                      0x1a, 0xffad33, -1);
                cd = s->get_cash_dungeon_temp_struct
                         ? s->get_cash_dungeon_temp_struct() : NULL; /* @0x223e0 */
                if (cd && (int8_t)cd[4] == 2) {    /* ldrsb/cmp @0x223e4-ea */
                    if (s->remove_item_from_inven) /* movs r0,#0x313 @0x223ec */
                        s->remove_item_from_inven(0x313, 1); /* bl 0x6301c @0x223f0 */
                }
                save_net_save_both(s);         /* @0x223f4-0x22400 */
                if (play && s->cis_one) {      /* @0x22404-c */
                    *(uint16_t *)(void *)(play + 2) =
                        *(const uint16_t *)(const void *)s->cis_one; /* @0x2240a-c */
                }
                st2 = s->p_79318 ? *s->p_79318 : NULL; /* @0x2240e-12 */
                if (st2) {
                    void *unit = *(void **)st2;    /* ldr r3,[r6] @0x22412 */
                    if (unit) {
                        if (play) {
                            *(uint16_t *)(void *)(play + 4) =
                                *(uint16_t *)(void *)((uint8_t *)unit + 0x92); /* @0x22418-1c */
                            *(uint16_t *)(void *)(play + 6) =
                                *(uint16_t *)(void *)((uint8_t *)unit + 0x94); /* @0x2241e-22 */
                        }
                    }
                }
                if (play)
                    play[0] = 1;               /* movs r3,#1; strb @0x22424-6 */
                if (s->p_79328 && *s->p_79328) /* @0x22428-30 */
                    *(*s->p_79328) = 0xc7;     /* strh r2,[r3] @0x22430 */
                if (st2) {
                    void *unit2 = *(void **)st2;
                    if (unit2) {
                        if (s->c_o_t_p) {      /* movs r0,#0x1b @0x22406 */
                            *(uint16_t *)(void *)((uint8_t *)unit2 + 0x92) =
                                (uint16_t)s->c_o_t_p(0x1b); /* @0x22432-6 */
                            *(uint16_t *)(void *)((uint8_t *)unit2 + 0x94) =
                                (uint16_t)s->c_o_t_p(0x2e); /* @0x2243a-42 */
                        }
                        if (s->set_unit_status)    /* r1 = 0 @0x22444 */
                            s->set_unit_status(unit2, 0); /* bl 0x58df0 @0x22448 */
                    }
                }
                if (s->init_cash_dungeon_monster_count) /* bl 0x25afc @0x2244c */
                    s->init_cash_dungeon_monster_count();
                if (s->set_game_play_status)   /* movs r0,#2 @0x22450 */
                    s->set_game_play_status(2);    /* bl 0x22850 @0x22452 */
                if (s->set_game_status_game_playing) /* movs r0,#0 @0x22456 */
                    s->set_game_status_game_playing(0); /* bl 0x4a8c4 @0x22458 */
                if (s->free_cash_dungeon_struct)   /* bl 0x208cc @0x2245c */
                    s->free_cash_dungeon_struct();
                break;                         /* b 0x22488 @0x22460 */
            }
            case 1:                            /* @0x22462 */
                save_net_popup_fail(s, save_net_string(0x75796));
                goto cierra;
            case 2:                            /* @0x22468 */
                save_net_popup_fail(s, save_net_string(0x757e9));
                goto cierra;
            case 3:                            /* @0x2246e */
                save_net_popup_fail(s, save_net_string(0x75840));
                goto cierra;
            default:                           /* @0x22474 (a == 4) */
                save_net_popup_fail(s, save_net_string(0x758b8));
                goto cierra;
            }
            goto cierra;                       /* case 0 -> 0x22488 */
        }
    }
    case 15:                                   /* @0x22490 */
        if (off4 == 4) {                       /* @0x22492-4 */
            save_make_data_packet(s, 0xf, 1);  /* via 0x2249c-a0 @0x2249c-a0 */
            goto comun;                        /* b 0x224c4 @0x224a4 */
        }
        if (off4 != 6)                         /* @0x22496-8 */
            goto comun;                        /* bne 0x224c4 @0x22498 */
        if (s->net_close_socket1)              /* movs r0,#1 @0x224a6 */
            s->net_close_socket1(1);           /* bl 0x6b2a0 @0x224a8 */
        if (s->free_cash_dungeon_info)         /* bl 0x2626c @0x224ac */
            s->free_cash_dungeon_info();
        {                                      /* @0x224b0-c2 */
            int slot = s->n_7927c ? (int)(int8_t)*s->n_7927c : 0;
            if (s->cnt_79274)
                s->cnt_79274[slot] += 1;       /* ldr/adds/str @0x224be-c2 */
        }
        goto comun;                            /* b 0x224c4 @0x224c2 */
    default:
        break;                                 /* (no ocurre: cubierto arriba) */
    }
    goto comun;

cierra:                                        /* @0x22488-8e */
    if (s->net_close_socket1)                  /* movs r0,#1 @0x22488 */
        s->net_close_socket1(1);               /* bl 0x6b2a0 @0x2248a */
    goto comun;                                /* b 0x224c4 @0x2248e */

comun:                                         /* @0x224c4-dc */
    *(int *)(void *)(net + 4) = off0;          /* str r2,[r3,#4] @0x224cc */
    *(int *)(void *)(net + 8) = off4;          /* str r0,[r3,#8] @0x224ce */
    *(int *)(void *)(net + 0xc) = offc;        /* str r1,[r3,#0xc] @0x224d0 */
    if (s->set_net_no_touch_time)              /* bl 0x6b0e4 @0x224d2 */
        s->set_net_no_touch_time();
    if (s->set_net_empty_packet_send_time)     /* bl 0x6b128 @0x224d6 */
        s->set_net_empty_packet_send_time();
    if (s->set_dead_server_time)               /* bl 0x6b16c @0x224da */
        s->set_dead_server_time();
    return;                                    /* b 0x2250c @0x224de */
}

/* ===== u522: cluster gemas — escritura (contract_inventario §1.1-§1.5)
 * ===== Todas usan los globals compartidos buf/pos (slots GOT
 * 0x7945c/0x79460 = SaveCtx.buf/pos) y myGEM (slot 0x79400 -> 0x110ae8,
 * pasado como puntero). */

/* addGem @0x49cd0: *my_gem += n; si el resultado > 0x3e8 (0xfa<<2)
 * -> *my_gem = 0x3e8. QUIRK de retorno: r0 queda con la suma SIN cap
 * (el cap solo escribe memoria @0x49ce4); aqui se devuelve igual. */
int save_add_gem(int32_t *my_gem, int n)
{
    int v = *my_gem + n;                       /* adds r0,r0,r2 @0x49cd8 */

    *my_gem = v;                               /* str @0x49cdc */
    if (v > 0x3e8)                             /* cmp r0,0xfa<<2 @0x49ce0 */
        *my_gem = 0x3e8;                       /* str r2 @0x49ce4 */
    return v;
}

/* fakeSaveGemData @0x49cec: espejo CRUDO de myGEM en "shareGData":
 * buf = malloc(0x3e8); pos = 4; writeDataInt(myGEM); FILE_SaveNSData
 * ("shareGData", buf, 4); MC_knlFree. Sin valor de retorno observable
 * (r0 = retorno de MC_knlFree en el binario). */
void save_fake_save_gem_data(SaveCtx *s, int32_t *my_gem)
{
    uint8_t *buf = s->mem_alloc(0x3e8);        /* blx 0x1acb0 @0x49cf2 */

    s->buf = buf;                              /* str r0,[r4] @0x49d0a */
    s->pos = 4;                                /* str r3,[r5] @0x49d04 */
    save_write_data_int(s, (uint32_t)*my_gem); /* bl 0x49470 @0x49d12 */
    s->file_save_ns("shareGData", buf, 4);     /* bl 0x6c214 @0x49d1e */
    s->mem_free(buf);                          /* bl 0x6bfc4 @0x49d24 */
}

/* saveGemData2File @0x4cdd0: persistencia ofuscada de myGEM en
 * "bladex.png": buf = malloc(0x3e8); pos = 8; 3 pares (byte de ruido
 * (s8)getRandom(0x64), int ofuscado myGEM+0x2f4 / +0xed / -0xaa-0xff)
 * + byte de ruido final @0x4ce3c-46 (el contrato u171 dice "4 pares":
 * son 3 pares + 1 byte, pos final 24); encapData(buf, pos);
 * FILE_SaveNSData("bladex.png", buf, pos); MC_knlFree;
 * fakeSaveGemData (bl 0x49cec @0x4ce64); return 1. */
int save_save_gem_data_2_file(SaveCtx *s, int32_t *my_gem)
{
    uint8_t *buf = s->mem_alloc(0x3e8);        /* blx 0x1acb0 @0x4cdd6 */

    s->buf = buf;                              /* str r0,[r5] @0x4cdea */
    s->pos = 8;                                /* str r3,[r6] @0x4cdec */
    save_write_data_byte(s, (int8_t)s->get_random(0x64)); /* @0x4cdfc */
    save_write_data_int(s, (uint32_t)(*my_gem + 0x2f4));  /* @0x4ce0a */
    save_write_data_byte(s, (int8_t)s->get_random(0x64)); /* @0x4ce18 */
    save_write_data_int(s, (uint32_t)(*my_gem + 0xed));   /* @0x4ce20 */
    save_write_data_byte(s, (int8_t)s->get_random(0x64)); /* @0x4ce2e */
    save_write_data_int(s, (uint32_t)(*my_gem - 0xaa - 0xff));
                                                          /* @0x4ce38 */
    save_write_data_byte(s, (int8_t)s->get_random(0x64)); /* @0x4ce46 */
    save_encap_data(s, buf, (uint32_t)s->pos); /* bl 0x4cd5c @0x4ce4e */
    s->file_save_ns("bladex.png", buf, s->pos);/* bl 0x6c214 @0x4ce5a */
    s->mem_free(buf);                          /* bl 0x6bfc4 @0x4ce60 */
    save_fake_save_gem_data(s, my_gem);        /* bl 0x49cec @0x4ce64 */
    return 1;
}

/* saveTempGemFile @0x4ce7c: copia temporal de myGEM en "tempdata":
 * buf = malloc(0x400); memset(buf, 0, 0x400); pos = 8; bucle i=2..0x3f
 * (62 ints): i == 0x3c -> writeDataInt((myGEM + 0x603) << 1) (offset
 * real (0x3c-2)*4+8 = 0xf0); resto -> writeDataInt(getRandom(myGEM +
 * 0x5c7)); encapData(buf, pos); FILE_SaveNSData("tempdata", buf, pos);
 * MC_knlFree; return 1. */
int save_save_temp_gem_file(SaveCtx *s, int32_t *my_gem)
{
    uint8_t *buf = s->mem_alloc(0x400);        /* blx 0x1acb0 @0x4ce82 */
    int i;                                     /* r7 = 2 @0x4ceac */

    memset(buf, 0, 0x400);                     /* blx 0x1ad10 @0x4ce98 */
    s->buf = buf;                              /* str r3,[r5] @0x4cea6 */
    s->pos = 8;                                /* str r3,[r6] @0x4ceaa */
    for (i = 2; i < 0x40; i++) {
        if (i == 0x3c)                         /* cmp r7,#0x3c @0x4ceb0 */
            save_write_data_int(s,
                (uint32_t)((*my_gem + 0x603) << 1)); /* @0x4cebc */
        else
            save_write_data_int(s,
                (uint32_t)s->get_random(*my_gem + 0x5c7)); /* @0x4cecc */
    }
    save_encap_data(s, buf, (uint32_t)s->pos); /* bl 0x4cd5c @0x4ced8 */
    s->file_save_ns("tempdata", buf, s->pos);  /* bl 0x6c214 @0x4cee4 */
    s->mem_free(buf);                          /* bl 0x6bfc4 @0x4ceea */
    return 1;
}

/* saveGemData @0x4cf0c: wrapper — saveGemData2File + saveTempGemFile
 * en ese orden (push {r3,lr}; bl 0x4cdd0; bl 0x4ce7c; pop); retorna el
 * r0 del segundo (= 1). */
int save_save_gem_data(SaveCtx *s, int32_t *my_gem)
{
    save_save_gem_data_2_file(s, my_gem);      /* bl @0x4cf0e */
    return save_save_temp_gem_file(s, my_gem); /* bl @0x4cf12 */
}

/* ===== u523: cluster gemas — carga (contract_inventario §1.6-§1.7)
 * ===== Semantica cruda de MC_fsIsExist (0 <=> existe): el port usa el
 * hook file_exist (wrapper JNI, != 0 si existe) con las ramas
 * invertidas, igual que checkSaveFile/loadJoypadFromFile. */

/* loadGemDataFromFile @0x4d510: retorna 1 si cargo myGEM de
 * "bladex.png", 0 si no. Si el fichero EXISTE (raw == 0 @0x4d526)
 * re-graba el valor actual (saveGemData @0x4d52a) y return 0 (errata
 * del quirk en §1.6: se carga SOLO si existe, no al reves); si no
 * existe: malloc(0x3e8), pos=8, FILE_LoadNSData, FILE_GetNSDataSize,
 * decapData; decap 0 -> tail comun (myGEM=0, saveGemData, free,
 * warning, return 0). decap OK: (readDataByte [ruido] + readDataInt)x3
 * + byte de ruido final @0x4d58e (descartado): v1 = i1-0x2f4 (r6),
 * v2 = i2 (sp+4), v3 = i3+0xaa+0xff (r4); v1==v3 Y v2-0xed==v1 ->
 * myGEM = v1, free, return 1; si no -> myGEM=0, saveGemData, free,
 * warning, return 0. */
int save_load_gem_data_from_file(SaveCtx *s, int32_t *my_gem,
                                 void (*show_warning)(void))
{
    uint8_t *buf;
    int size;
    int v1, v2, v3;

    if (s->file_exist("bladex.png")) {         /* bl 0x6c00e @0x4d51c */
        save_save_gem_data(s, my_gem);         /* bl 0x4cf0c @0x4d52a */
        return 0;                              /* r4 = 0 @0x4d52e */
    }
    buf = s->mem_alloc(0x3e8);                 /* blx 0x1acb0 @0x4d536 */
    s->buf = buf;                              /* str r0,[r4] @0x4d54c */
    s->pos = 8;                                /* str r2,[r3] @0x4d54a */
    s->file_load_ns("bladex.png", buf);        /* bl 0x6c220 @0x4d552 */
    size = s->file_ns_size("bladex.png");      /* bl 0x6c240 @0x4d55a */
    if (save_decap_data(buf, size) == 0) {     /* bl 0x4d4a0 @0x4d562 */
        *my_gem = 0;                           /* str r4,[r5] @0x4d5ae */
        save_save_gem_data(s, my_gem);         /* bl 0x4cf0c @0x4d5b0 */
        s->mem_free(buf);                      /* bl 0x6bfc4 @0x4d5b6 */
        if (show_warning)                      /* bl 0x6c0c4 @0x4d5ba */
            show_warning();
        return 0;
    }
    save_read_data_byte(s);                    /* ruido @0x4d56a */
    v1 = (int)save_read_data_int(s) + (int)-0x2f4;   /* @0x4d56e-76 */
    save_read_data_byte(s);                    /* ruido @0x4d576 */
    v2 = (int)save_read_data_int(s);           /* sp+4 @0x4d57e */
    save_read_data_byte(s);                    /* ruido @0x4d580 */
    v3 = (int)save_read_data_int(s) + 0xaa + 0xff;   /* @0x4d584-8c */
    save_read_data_byte(s);                    /* ruido final @0x4d58e */
    if (v1 == v3 && v2 - 0xed == v1) {         /* @0x4d592-9c */
        *my_gem = v1;                          /* str r6,[r5] @0x4d59e */
        s->mem_free(buf);                      /* bl 0x6bfc4 @0x4d5a2 */
        return 1;
    }
    *my_gem = 0;                               /* str r4,[r5] @0x4d5ae */
    save_save_gem_data(s, my_gem);             /* bl 0x4cf0c @0x4d5b0 */
    s->mem_free(buf);                          /* bl 0x6bfc4 @0x4d5b6 */
    if (show_warning)                          /* bl 0x6c0c4 @0x4d5ba */
        show_warning();
    return 0;
}

/* loadTempGemFile @0x4d5d8: retorna myGEM del "tempdata" de sesion, 0
 * si el encap cayo (rama restore), o -1 si el fichero NO existe (raw
 * != 0 @0x4d5e8; errata en §1.7: decap != 0 es el OK -> candidato;
 * decap == 0 es el fallo -> restore + return 0, verificado contra el
 * bne @0x4d62a y el caller startGameInit 0x229b6-d0). */
int save_load_temp_gem_file(SaveCtx *s)
{
    uint8_t *buf;
    int size;
    int32_t cand;
    int32_t i;

    if (s->file_exist("tempdata"))             /* bl 0x6c00e @0x4d5e2 */
        return -1;                             /* rsbs r4 @0x4d652 */
    buf = s->mem_alloc(0x400);                 /* blx 0x1acb0 @0x4d5ee */
    memset(buf, 0, 0x400);                     /* blx 0x1ad10 @0x4d602 */
    s->buf = buf;                              /* str r7,[r4] @0x4d610 */
    s->pos = 8;                                /* str r3,[r5] @0x4d60e */
    s->file_load_ns("tempdata", buf);          /* bl 0x6c220 @0x4d614 */
    size = s->file_ns_size("tempdata");        /* bl 0x6c240 @0x4d61c */
    if (save_decap_data(buf, size) != 0) {     /* bne 0x4d63a @0x4d62a */
        s->pos = 0xf0;                         /* str r3,[r5] @0x4d63c */
        i = (int32_t)save_read_data_int(s);    /* bl 0x49a94 @0x4d63e */
        cand = (i >> 1) + (int32_t)-0x603;     /* asrs/adds @0x4d644-6 */
        s->mem_free(buf);                      /* bl 0x6bfc4 @0x4d64a */
        return cand;
    }
    if (s->set_game_play_status)               /* bl 0x22850 @0x4d62e */
        s->set_game_play_status(1);
    if (s->set_game_status_game_menu)          /* bl 0x29eac @0x4d634 */
        s->set_game_status_game_menu(0x18);
    s->mem_free(buf);                          /* bl 0x6bfc4 @0x4d64a */
    return 0;
}

unsigned char save_regist_experience;   /* 0x1066ae (m_bRegistExperience) */

/* setRegistExperience @0x1d32c (contract_unidades §1, u534): r0 ->
 * byte 0x1066ae (anchor verificado: lit 0x5bf0a @0x1d338, base 0x1d334
 * -> slot 0x7923e -> 0x1066ae). Callers: initFunction @0x22780,
 * loadOption @0x4f18c. */
void save_set_regist_experience(int v)
{
    save_regist_experience = (unsigned char)v;      /* strb @0x1d332 */
}

/* getRegistExperience @0x1d33c (contract_unidades §1, u534): return
 * del byte 0x1066ae (ldrb @0x1d342). Caller: saveOption @0x499a6. */
int save_get_regist_experience(void)
{
    return save_regist_experience;                  /* ldrb @0x1d342 */
}

/* checkExperienceNotRegist @0x1d34c (contract_unidades §1, u534):
 * SIEMPRE return 0 (stub movs r0,#0; bx lr @0x1d34c-e). Callers:
 * fcn.000267b4 +0x732, gameMenuPaint @0x4213a y @0x42302 — la rama
 * "experiencia no registrada" de UI esta desactivada. */
int save_check_experience_not_regist(void)
{
    return 0;                                       /* movs r0,#0 @0x1d34c */
}

/* ===== u554: showGemDataChangeWarning @0x6c0c4 (contract_inventario
 * §1.8) ===== */

/* showGemDataChangeWarning @ELF 0x6c0c4..0x6c0d2 (Thumb, verificado
 * con capstone insn a insn): push {r3,lr}; r0 = literal w(0x6c0d4) =
 * 0x0000b3f6 con add r0,pc @0x6c0c8 (pc = insn+4 = 0x6c0cc, regla
 * u551) -> 0x774c2 = "KEY_STR_2042\0" (bytes verificados contra el
 * ELF); bl 0x1cc74 (getLocalizedString) @0x6c0ca; bl 0x1cf8c
 * (callSystemPopup, puente JNI "callPopup", jboolean 0/1;
 * contract_events §18) @0x6c0ce; pop {r3,pc} — el r0 del popup cruza
 * sin tocar (retorno int del port). Callers: startGameInit @0x229cc y
 * loadGemDataFromFile @0x4d5ba (hook show_warning de u523). */
int save_show_gem_data_change_warning(SaveCtx *s)
{
    const char *msg;

    msg = s->get_localized_string(SAVE_GEMWARN_KEY); /* bl 0x1cc74 @0x6c0ca */
    return s->call_system_popup(msg);                /* bl 0x1cf8c @0x6c0ce */
}
