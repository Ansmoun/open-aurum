/* save.h — port 1:1 del sistema de guardado (M8, lane BRAVO).
 *
 * Unidad 1: primitivas de serializacion + canISave + encapData.
 * Todas las direcciones son ELF real (Ghidra = ELF + 0x10000) y fueron
 * verificadas instruccion a instruccion con capstone sobre el ELF crudo
 * (prologos y accesos a memoria); ver docs/contract_save.md.
 *
 * Globals del original (via GOT, modeladas en el struct SaveCtx):
 *   GOT 0x8945c (Ghidra 0x8945c... ELF pool: ldr [pc] @0x49420 ->
 *   slot 0x7945c): int* base del buffer de serializacion (saveData
 *   lo fija con malloc @0x5cfd8; la documentacion de globals.md
 *   §0x8945c lo llama "buffer del lector").
 *   GOT 0x79460: int* cursor de escritura (writeData* hacen pos++).
 *   GOT 0x79324: int* con un s16 (mapa actual leido por canISave
 *   como *(short*)(*0x79324) — ver globals.md 0x89324).
 *   GOT 0x79824: int* a tabla de 0x81 s16 (ids donde NO se puede
 *   guardar; canISave recorre 0x102 bytes = 0x81 entradas @0x3462c).
 *
 * Funciones porteadas (addr ELF):
 *   save_write_data_byte      @0x49404 (Ghidra 0x59404)
 *   save_write_data_short     @0x49428
 *   save_write_data_int       @0x49470
 *   save_write_data_boolean   @0x498ec
 *   save_write_data_quickslot @0x49458
 *   save_write_data_buff      @0x677bc
 *   save_write_data_unit      @0x6a8f6
 *   save_write_data_item      @0x7370c
 *   save_can_i_save           @0x34614
 *   save_encap_data           @0x4cd5c (intToByte @0x6bdf6 inlined;
 *                             getRandom @0x6baf4 via hook rng_get)
 */
#ifndef SAVE_H
#define SAVE_H

#include <stdint.h>

#define SAVE_CIS_ENTRIES 0x81 /* canISave: 0x102/2 iteraciones @0x3462c */

typedef struct {
    uint8_t *buf;  /* GOT 0x7945c: base del buffer de serializacion */
    int pos;       /* GOT 0x79460: cursor de escritura */

    const int16_t *cis_one; /* GOT 0x79324: *(s16*) actual */
    const int16_t *cis_arr; /* GOT 0x79824: tabla de 0x81 s16 */

    /* getRandom @0x6baf4 (encapData la llama 2 veces con 0x7f). */
    int (*get_random)(int n);
} SaveCtx;

/* writeDataByte @0x49404: *(char*)(buf + pos) = (char)v; pos++ */
void save_write_data_byte(SaveCtx *s, int v);

/* writeDataShort @0x49428: 2 bytes LE (asrs #8 @0x49440), pos += 2 */
void save_write_data_short(SaveCtx *s, int v);

/* writeDataInt @0x49470: 4 bytes LE (asrs #8/#0x10, lsrs #0x18),
 * pos += 4 */
void save_write_data_int(SaveCtx *s, uint32_t v);

/* writeDataBoolean @0x498ec: byte = (v == 1); pos++.
 * QUIRK: solo el valor 1 escribe 1 (cmp #1 @0x498fc); 2+ escribe 0. */
void save_write_data_boolean(SaveCtx *s, int v);

/* writeDataQuickSlot @0x49458: ldrsb [r0] -> byte; ldrsh [r0,#2] ->
 * short (9->3 bytes totales). */
void save_write_data_quickslot(SaveCtx *s, const int8_t *qs);

/* writeDataBuff @0x677bc: boolean(r[0]); int(r+4); int(r+8) = 9 bytes */
void save_write_data_buff(SaveCtx *s, const uint8_t *r);

/* writeDataUnit @0x6a8f6: serializa la unidad (46 campos planos +
 * 11/6/4 writeDataBuff con stride 0xc desde +0xdc/+0x160/+0x1a8). */
void save_write_data_unit(SaveCtx *s, const uint8_t *u);

/* writeDataItem @0x7370c: serializa un item (stride 0x6a) */
void save_write_data_item(SaveCtx *s, const uint8_t *it);

/* canISave @0x34614: 0 si *(s16*)one esta en arr[0..0x80]; 1 si no.
 * (Retorna 0 => el mapa actual NO permite guardar.) */
int save_can_i_save(const SaveCtx *s);

/* encapData @0x4cd5c: encapsula/obfusca el buffer in place.
 *   p[0] = (u8)(size & 0x800000ff, con fixup de signo @0x4cd6c-74)
 *   p[1] = (u8)(getRandom(0x7f) + 1) @0x4cd7a-80
 *   p[2] = (u8)(getRandom(0x7f) + 1) @0x4cd84-8a
 *   intToByte(size >> 8, p, &pos4): 4 bytes BIG-endian @p[4..7]
 *   loop i=4..size-1 @0x4cda0-c0:
 *     acc ^= (int8_t)p[i]  (eors r7, r2 @0x4cdac)
 *     p[i] = (u8)(p[i % 3] ^ p[i] ^ i)   (eors r3,r5 = b^i;
 *             idivmod(i,3) @0x4cdb0; eor + strb @0x4cdb6-ba)
 *   p[3] = (u8)acc @0x4cdc4 */
void save_encap_data(SaveCtx *s, uint8_t *p, uint32_t size);

#endif
