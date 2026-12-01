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
    uint8_t *buf;  /* GOT 0x7945c: base del buffer de serializacion
                    * (writeData* Y readData* comparten buf/pos: pools
                    * 0x49a4c/0x49a78/0x49ac4/0x49c5c -> 0x7945c) */
    int pos;       /* GOT 0x79460: cursor de lectura/escritura */

    const int16_t *cis_one; /* GOT 0x79324: *(s16*) actual */
    const int16_t *cis_arr; /* GOT 0x79824: tabla de 0x81 s16 */

    /* getRandom @0x6baf4 (encapData la llama 2 veces con 0x7f). */
    int (*get_random)(int n);

    /* FILE_FileExist (wrapper JNI del original): != 0 si existe.
     * MC_fsIsExist(name,1) @0x6c00e devuelve 0 iff existe. */
    int (*file_exist)(const char *name);

    /* loadMy* de readDataUnit @0x5aace: id 0..10 en el orden del asm
     * (0x59120 anim, 0x59020 body, 0x58fc8 head, 0x58f70 helmet,
     * 0x59074 sword, 0x590c8 shield, 0x59130 armor, 0x59184 righthand,
     * 0x591d8 lefthand, 0x5922c boots, 0x59280 etclayer). */
    void (*load_my)(int id, uint8_t *u);
} SaveCtx;

/* ids de hook load_my (orden de llamada del asm @0x5ab1e..0x5abb0) */
#define SAVE_LMY_ANIM 0      /* +4  (s16, bl 0x59120) */
#define SAVE_LMY_BODY 1      /* +8  (s16, bl 0x59020) */
#define SAVE_LMY_HEAD 2      /* +7  (s8,  bl 0x58fc8) */
#define SAVE_LMY_HELMET 3    /* +6  (s8,  bl 0x58f70) */
#define SAVE_LMY_SWORD 4     /* +0xa (s8, bl 0x59074) */
#define SAVE_LMY_SHIELD 5    /* +0xb (s8, bl 0x590c8) */
#define SAVE_LMY_ARMOR 6     /* +0xc (s8, bl 0x59130) */
#define SAVE_LMY_RHAND 7     /* +0xd (s8, bl 0x59184) */
#define SAVE_LMY_LHAND 8     /* +0xe (s8, bl 0x591d8) */
#define SAVE_LMY_BOOTS 9     /* +0xf (s8, bl 0x5922c) */
#define SAVE_LMY_ETC 10      /* +0x10 (s8, bl 0x59280) */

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

/* ===== unidad 2 (ELF real = Ghidra -0x10000) =====
 * save_read_data_*      @0x49a2c/0x49a50/0x49a94/0x49c38/0x49a7c/
 *                       0x677d4/0x6aace/0x737e4
 * save_decap_data       @0x4d4a0 (byteToInt @0x6be10 inlined)
 * save_check_save_file  @0x606d4 (fmt "save%d" @0x77150,
 *                       MC_fsIsExist @0x6c00e) */

/* readDataByte @0x49a2c: (s8)buf[pos]; pos++ (lsls/asrs #0x18
 * @0x49a42-44) */
int save_read_data_byte(SaveCtx *s);

/* readDataShort @0x49a50: s16 LE ((s8)high << 8) | low @0x49a62-6e;
 * pos += 2 */
int save_read_data_short(SaveCtx *s);

/* readDataInt @0x49a94: u32 LE (ldrsb del byte 3 << 24 @0x49aaa-b2);
 * pos += 4 */
uint32_t save_read_data_int(SaveCtx *s);

/* readDataBoolean @0x49c38: (buf[pos] == 1) via subs/rsbs/adcs
 * @0x49c4e-52; pos++ */
int save_read_data_boolean(SaveCtx *s);

/* readDataQuickSlot @0x49a7c: byte->[0], short->[2], *(u16*)(qs+6)=0 */
void save_read_data_quickslot(SaveCtx *s, uint8_t *qs);

/* readDataBuff @0x677d4: bool->[0], int->[4], int->[8] */
void save_read_data_buff(SaveCtx *s, uint8_t *r);

/* readDataUnit @0x6aace: espejo de writeDataUnit; tras leer +0xa..
 * +0x10 llama load_my(id, u) por cada campo != -1 (+4 s16 anim,
 * +8 s16 body, +7 s8 head, +6 s8 helmet, +0xa sword, +0xb shield,
 * +0xc armor, +0xd righthand, +0xe lefthand, +0xf boots, +0x10
 * etclayer; orden asm @0x5ab1e-0x5abb0), ANTES de leer +0x11. */
void save_read_data_unit(SaveCtx *s, uint8_t *u);

/* readDataItem @0x737e4: espejo de writeDataItem; al final
 * p[0x49] = 0 @0x738xx (pdc, cola) */
void save_read_data_item(SaveCtx *s, uint8_t *it);

/* decapData @0x4d4a0: inverso de encapData; 1 si el checksum
 * p[3] cuadra tras descifrar (y size == p[0] + BE(p[4..7])*0x100;
 * size <= 7 -> 0). byteToInt @0x6be10 inlined (BE @p[4..7], quirk
 * del char con signo en el byte 3 = mismo valor u32). */
int save_decap_data(uint8_t *p, int size);

/* checkSaveFile @0x606d4: sprintf("save%d", slot) (fmt @0x77150,
 * pool 0x6072c+0x606f6) para slot 0..2; si file_exist(name) ->
 * retorna 1 (MC_fsIsExist @0x6c00e == 0); si ninguno existe -> 0.
 * memset de 10 bytes @0x606e0-ec; blx sprintf 0x1ad34 @0x606fa. */
int save_check_save_file(SaveCtx *s);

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
