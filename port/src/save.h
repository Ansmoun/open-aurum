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

    /* ===== hooks de saveData @0x5cfb8 (Ghidra 0x5cfb8) =====
     * malloc @0x1acb0 (0x4e20 = 20000 bytes) / MC_knlFree @0x6bfc4 /
     * FILE_SaveNSData @0x6c214 / saveGemData @0x4cf0c /
     * shareSaveData @0x4cf18 (retorno descartado @0x5d41e-20). */
    void *(*mem_alloc)(int size);
    void (*mem_free)(void *p);
    int (*file_save_ns)(const char *name, const uint8_t *buf, int size);
    void (*save_gem_data)(void *g);
    int (*share_save_data)(void);

    /* ===== hooks de loadData @0x5d9b0 (Ghidra 0x5d9b0) =====
     * FILE_LoadNSData @0x6c220 / FILE_GetNSDataSize @0x6c240 /
     * getUnitFromPool @0x46dc0 / wearItemWithData @0x665e0 /
     * resetSlotSum @0x284cc / resetMyStat @0x5d174 /
     * loadGemDataFromFile @0x4d510 / shareLoadData @0x4d668 /
     * setGamePlayStatus @0x22850 / setGameStatusGameMenu @0x29eac. */
    int (*file_load_ns)(const char *name, uint8_t *buf);
    int (*file_ns_size)(const char *name);
    void *(*get_unit_from_pool)(void);
    void (*wear_item_with_data)(void *unit, const void *item, int idx);
    void (*reset_slot_sum)(int idx);
    void (*reset_my_stat)(void *unit);
    void (*load_gem_data_from_file)(void);
    int (*share_load_data)(void);
    void (*set_game_play_status)(int v);
    void (*set_game_status_game_menu)(int v);

    /* ===== hook de saveList @0x494b4 =====
     * getCurrentTime @0x47d28: llena 5 u32 en *(GOT 0x794a0) ->
     * 0x10fff0. */
    void (*get_time)(uint32_t *t5);
    void (*check_and_create_boots)(void);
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

/* writeDataLong @0x496b8 (Ghidra 0x596b8): 8 bytes del par (lo=r0,
 * hi=r1) con las cadenas adc del asm. Para hi >= 0 el resultado es el
 * LE64 plano; con hi < 0 el asm original corrompe los bytes 1-7
 * (mascaras de signo 0xff/0x00ffffff/0xffffffff sumadas a lo mas
 * correcciones de acarreo): el port REPRODUCE el quirk 1:1 (espejo
 * exacto en tests/save_test.py). */
void save_write_data_long(SaveCtx *s, uint32_t lo, int32_t hi);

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

/* ===== unidad 3: saveData @0x5cfb8 (Ghidra 0x5cfb8) =====
 *
 * Cada campo de SaveDataRefs es el CONTENIDO del slot GOT que el asm
 * carga con `ldr rX, [r5, off]` (r5 = base GOT 0x79eb4, ELF; offsets
 * resueltos del pool 0x4d214-0x4d2b4 + 0x4d2b8-0x4d49c). Los slots que
 * el asm desreferencia dos veces (unit, gem) se modelan como
 * `T *const *`.
 *
 * Orden 1:1 del asm (addr ELF): *(0x7945c) = malloc(0x4e20) @0x5cfcc-d8;
 * *(0x79460) = 8 @0x5cfd4-de; writeDataShort(*(s16*)(*0x79324))
 * @0x5cfe2-e8; writeDataUnit(**(0x79318)) @0x5cfec-f2; writeDataByte
 * (*(s8*)(*0x794a4)) @0x5cff6-ffe; writeDataByte(*(s8*)(*0x79a8c))
 * @0x5d002-0a; 8 writeDataShort ofuscados (u16 + K truncado a s16 via
 * lsls/asrs #0x10): 0x79708+0x7b @0x5d00e-1a, 0x797a8+0x141
 * @0x5d01e-2c (adds #0x42 + adds #0xff), 0x79710+0xde @0x5d030-3c,
 * 0x797ac+0x6f @0x5d040-4c, 0x79718+0x14d @0x5d052-5e, 0x797b0+0xd3
 * @0x5d064-6e, 0x79720+0x138 @0x5d074-80, 0x797b4+0x70 @0x5d086-90;
 * 5 writeDataShort: 0x797c0 @0x5d096-9c, 0x797b8 @0x5d0a0-a8, 0x797c4
 * @0x5d0ac-b6, 0x797bc @0x5d0ba-c4, 0x797c8 @0x5d0c8-d0; 3 writeDataInt
 * con constante: *(0x79a90)+0xc34 @0x5d0d4-de, *(0x79a94)+0x10e5
 * @0x5d0e2-ea, *(0x79380)+0x4da @0x5d0ee-f8; 0x11 writeDataBoolean
 * desde *(0x795a4) @0x5d0fc-10a; 2 writeDataBoolean desde *(0x795a8)
 * @0x5d10c-1a; writeDataItem x0x70 desde *(0x792e8) @0x5d11e-2c, x0x20
 * desde *(0x7961c) @0x5d12e-44, x0x30 desde *(0x79314) @0x5d146-5c,
 * x8 desde *(0x795c0) @0x5d160-7a; writeDataByte x0x62 desde
 * *(0x795ec) @0x5d17e-8c; x6 desde *(0x79550) @0x5d190-9e; 6 registros
 * de 3 bytes desde *(0x79590) @0x5d1a2-c6; writeDataByte(*(s8*)
 * (*0x7958c)) @0x5d1cc-d6; 0x22 writeDataBoolean desde *(0x794c0)
 * @0x5d1da-e8; 0xa7 writeDataShort desde *(0x7949c) @0x5d1ea-202;
 * count-prefijada: writeDataShort(*(s16*)(*0x79424)) @0x5d204-0e y
 * count writeDataShort desde *(0x79670) @0x5d2b8-ca; writeDataQuickSlot
 * x8 desde *(0x795c4) @0x5d2ce-e8; 0xa0 writeDataShort desde
 * *(0x79498) @0x5d2ea-302; 0x1e writeDataBoolean desde *(0x794b8)
 * @0x5d304-14; writeDataByte(*(s8*)(*0x79360)) @0x5d316-20; 9
 * writeDataBoolean desde *(0x79864) @0x5d324-32; 3 writeDataShort:
 * *(0x79580) @0x5d334-3c, *(0x79584) @0x5d340-8, *(0x79588)
 * @0x5d34c-56; writeDataBoolean(*(0x7957c)) @0x5d35a-60;
 * writeDataByte(*(s8*)(*0x796c4)) @0x5d364-6c; writeDataByte(*(s8*)
 * (*0x79a98)) @0x5d370-8; writeDataBoolean(*(0x794bc)) @0x5d37c-82;
 * writeDataByte(1) @0x5d386-8; cola de items 0x30..0x5f desde
 * *(0x79314) @0x5d38c-9c; metadata del slot @0x5d39e-3e4; sprintf
 * (fmt "save%d" @0x77150, lit 0x4d48c + pc 0x5d3ee) @0x5d3e6-ec;
 * encapData(*0x7945c, *0x79460) @0x5d3f0-fc; FILE_SaveNSData @0x5d406;
 * MC_knlFree @0x5d40c; saveGemData(**(0x79400)) @0x5d410-16;
 * shareSaveData @0x5d41a. */
typedef struct {
    const int16_t *cur_map;    /* 0x79324: s16 del mapa actual */
    void *const *unit_ref;     /* 0x79318: ** -> record de la unidad */
    const int8_t *b_794a4;     /* 0x794a4: byte (tambien va a metadata) */
    const int8_t *b_79a8c;     /* 0x79a8c: byte */
    const uint16_t *obf_79708; /* +0x7b  */
    const uint16_t *obf_797a8; /* +0x141 */
    const uint16_t *obf_79710; /* +0xde  */
    const uint16_t *obf_797ac; /* +0x6f  */
    const uint16_t *obf_79718; /* +0x14d */
    const uint16_t *obf_797b0; /* +0xd3  */
    const uint16_t *obf_79720; /* +0x138 */
    const uint16_t *obf_797b4; /* +0x70  */
    const int16_t *s16_797c0;
    const int16_t *s16_797b8;
    const int16_t *s16_797c4;
    const int16_t *s16_797bc;
    const int16_t *s16_797c8;
    const int32_t *i32_79a90;  /* + 0xc34 */
    const int32_t *i32_79a94;  /* + 0x10e5 */
    const int32_t *i32_79380;  /* + 0x4da */
    const uint8_t *b11_795a4;  /* 0x11 booleans */
    const uint8_t *b2_795a8;   /* 2 booleans */
    const uint8_t *it70_792e8; /* items x0x70, stride 0x6a */
    const uint8_t *it20_7961c; /* items x0x20 */
    const uint8_t *it30_79314; /* items x0x30 (+ cola 0x30..0x5f) */
    const uint8_t *it8_795c0;  /* items x8 */
    const uint8_t *by62_795ec; /* 0x62 bytes */
    const uint8_t *by6_79550;  /* 6 bytes */
    const uint8_t *rec3_79590; /* 6 registros de 3 bytes (0x12) */
    const int8_t *b_7958c;     /* byte */
    const uint8_t *b22_794c0;  /* 0x22 booleans */
    const int16_t *s16a7_7949c;/* 0xa7 shorts (0x14e bytes) */
    const int16_t *cnt_79424;  /* count-prefijada: [0] = count */
    const int16_t *cntd_79670; /* datos de la count-prefijada */
    const uint8_t *qs8_795c4;  /* 8 quickslots, stride 0xa */
    const int16_t *s16a0_79498;/* 0xa0 shorts (0x140 bytes) */
    const uint8_t *b1e_794b8;  /* 0x1e booleans */
    const int8_t *b_79360;     /* byte */
    const uint8_t *b9_79864;   /* 9 booleans */
    const int16_t *s16_79580;
    const int16_t *s16_79584;
    const int16_t *s16_79588;
    const uint8_t *bl_7957c;   /* boolean */
    const int8_t *b_796c4;     /* byte */
    const int8_t *b_79a98;     /* byte */
    const uint8_t *bl_794bc;   /* boolean */
    int16_t *meta_79870;       /* [slot] = (s16)(unidad+0x90) */
    int32_t *meta_79264;       /* [slot] = (int)(s16)(unidad+0x90) */
    uint32_t *meta_79260;      /* [slot] = *(u32*)(unidad+0x88) */
    uint8_t *meta_792a8;       /* [slot] = *(u8*)(*0x794a4) */
    uint16_t *meta_79278;      /* [slot] = *(u16*)(*0x79324) */
    void *const *gem_ref;      /* 0x79400: ** -> saveGemData */
} SaveDataRefs;

/* saveData @0x5cfb8: serializa TODO el estado en un buffer nuevo
 * (malloc 0x4e20), pos inicial 8, y al final encapData(buf, pos) +
 * FILE_SaveNSData("save%d", buf, pos) (fmt @0x77150) + MC_knlFree +
 * saveGemData + shareSaveData (retorno descartado @0x5d41e-20).
 * Escribe la metadata del slot en los 5 arrays de refs ANTES del
 * sprintf @0x5d39e-3e4. */
void save_save_data(SaveCtx *s, int slot, const SaveDataRefs *r);

/* ===== unidad 4: loadData @0x5d9b0 (Ghidra 0x5d9b0) =====
 *
 * Misma base GOT que saveData (r5 = lit@0x4dcb4 0x2c4e6 + pc 0x4d9ce
 * = 0x79eb4 ELF). Cada campo de LoadDataRefs es el CONTENIDO del slot
 * destino. Ademas de los slots de saveData, loadData escribe:
 *   0x79328 (copia del mapa), 0x794c4 (flag = 1), las sumas de los
 *   4 pares de ofuscados (0x795f4/0x795f8/0x795fc/0x79600), los
 *   contadores de primer slot libre (0x792e4/0x794ac/0x794b0/0x79aac
 *   y el contador de true 0x79ab0) y el buffer del nombre (*0x7922c).
 *
 * Orden 1:1 del asm (addr ELF): malloc(0x4e20)+memset @0x5d9b6-c4;
 * *(0x7945c) = buf @0x5d9d4; *(0x79460) = 8 @0x5d9da; sprintf
 * ("save%d", slot) @0x5d9dc-e4 (fmt @0x77150); FILE_LoadNSData
 * @0x5d9ec (bl 0x6c220); FILE_GetNSDataSize @0x5d9f4 (bl 0x6c240);
 * decapData @0x5d9fc (bl 0x4d4a0); si 0 -> fallo. Lectura:
 * readDataShort -> *(0x79328) y *(0x79324) @0x5da06-16; *(0x794c4) = 1
 * @0x5da1c; getUnitFromPool @0x5da1e (bl 0x46dc0) -> *(0x79418);
 * readDataUnit(unidad) @0x5da28 (bl 0x5aace); readDataByte ->
 * *(0x794a4) @0x5da34 y *(0x79a8c) @0x5d03e; 4 pares de shorts
 * des-ofuscados con guardas (falla -> tail): (s-0x7b -> 0x79708, si
 * u16 <= 0x190 @0x5da56-8: s-0x141 -> 0x797a8, si u16 <= 0x3e7
 * @0x5da6c-70: (u16)(a+b) -> 0x795f4 @0x5da72-7c); (s-0xde ->
 * 0x79710, s-0x6f -> 0x797ac, suma -> 0x795f8 @0x5da7e-b8);
 * (s-0x14d -> 0x79718, s-0xd3 -> 0x797b0, suma -> 0x795fc
 * @0x5daba-f6); (s-0x138 -> 0x79720, s-0x70 -> 0x797b4, suma ->
 * 0x79600 @0x5daf8-3a); 5 shorts -> 0x797c0/0x797b8/0x797c4/
 * 0x797bc/0x797c8 @0x5db3c-6c; 3 ints: (u32)s-0xc34 -> 0x79a90, si
 * <= 0x1869f @0x5db7c-7e; (u32)s-0x10e5 -> 0x79a94, si <= 0x1869f;
 * (u32)s-0x4da -> 0x79380, si <= 0x77359400 (lit@0x4dd44)
 * @0x5dba8-bc; 0x11 booleans -> 0x795a4 @0x5dbd2-e0; 2 -> 0x795a8
 * @0x5dbe2-f2; *(0x792e4) = 0x70 @0x5dbf4-fa; readDataItem x0x70 en
 * 0x792e8 @0x5dc04-16 y busqueda del primer item con id -1 ->
 * *(0x792e4) @0x5dc18-30; *(0x794ac) = 0x20, items x0x20 en 0x7961c
 * + busqueda @0x5dc32-70; *(0x794b0) = 0x30, items x0x30 en 0x79314
 * + busqueda @0x5dc72-ae; salva unidad+0x1c/0x20/0x24/0x28
 * @0x5dd70-84; *(0x79aac) = 8, items x8 en 0x795c0 con
 * wearItemWithData(unidad, item, (s8)i) si id >= 0 @0x5dd86-bc
 * (bl 0x665e0 @0x5ddbc) + busqueda @0x5ddc6-e2; 0x62 bytes ->
 * 0x795ec @0x5dde4-f2; 6 -> 0x79550 @0x5ddf4-0x5de04; 0x12 registros
 * de 3 -> 0x79590 @0x5de06-24; byte -> 0x7958c @0x5de26-2e; restore
 * condicional: si unidad+0x1c < salvado y salvado+0x20 == actual+0x20
 * -> unidad+0x1c = salvado @0x5de30-48; idem +0x24/+0x28 @0x5de4a-5a;
 * *(0x79ab0) = 0; 0x22 booleans -> 0x794c0 con contador de true en
 * 0x79ab0 @0x5de5c-7c; 0xa7 shorts -> 0x7949c @0x5de7e-92;
 * count-prefijada: readDataShort -> 0x79424 y count shorts -> 0x79670
 * @0x5de94-b6; readDataQuickSlot x8 en 0x795c4 (stride 0xa) con
 * resetSlotSum((s8)i) @0x5deb8-da (bl 0x284cc @0x5ded4); 0xa0 shorts
 * -> 0x79498 @0x5dedc-f0; 0x1e booleans -> 0x794b8 @0x5def2-0x5df02;
 * byte -> 0x79360 @0x5df04-0e; 9 booleans -> 0x79864 @0x5df10-1e;
 * 3 shorts -> 0x79580/0x79584/0x79588 @0x5df20-3c; boolean ->
 * 0x7957c @0x5df3e-46; byte -> 0x796c4 @0x5df48-50; byte -> 0x79a98
 * @0x5df52-5a; boolean -> 0x794bc @0x5df5c-64; readDataByte y si == 1
 * @0x5df66-6c: *(0x794b0) = 0x60, readDataItem x0x30 (0x30..0x5f) en
 * 0x79314 @0x5df6e-8e y busqueda sobre 0x60 desde la base
 * @0x5df90-ac; resetMyStat(unidad) @0x5dfae-b2 (bl 0x5d174);
 * MC_knlFree @0x5dfb6-b8 (bl 0x6bfc4); loadGemDataFromFile @0x5dfbc
 * (bl 0x4d510); shareLoadData @0x5dfc0 (bl 0x4d668); retorno
 * (share != 0) via subs/sbcs @0x5dfc4-c8. Tail de fallo (decap 0 o
 * cualquier guarda): setGamePlayStatus(1) (bl 0x22850) +
 * setGameStatusGameMenu(0x18) (bl 0x29eac) + MC_knlFree + return 0
 * (@0x5db92-a6 / 0x5dbbe-d0). */
typedef struct {
    int16_t *map_79328;   /* 0x79328: copia del mapa actual */
    int16_t *cur_map;     /* 0x79324 */
    uint8_t *flag_794c4;  /* 0x794c4: se fija a 1 @0x5da1c */
    void **unit_slot;     /* 0x79418: getUnitFromPool -> objeto unidad */
    int8_t *b_794a4;      /* 0x794a4 */
    int8_t *b_79a8c;      /* 0x79a8c */
    uint16_t *obf_79708;  /* par 1 (con 0x797a8), guarda u16 <= 0x190 */
    uint16_t *obf_797a8;  /* guarda u16 <= 0x3e7 */
    int16_t *sum_795f4;   /* (u16)(a + b) @0x5da72 */
    uint16_t *obf_79710;  /* par 2 (con 0x797ac) */
    uint16_t *obf_797ac;
    int16_t *sum_795f8;
    uint16_t *obf_79718;  /* par 3 (con 0x797b0) */
    uint16_t *obf_797b0;
    int16_t *sum_795fc;
    uint16_t *obf_79720;  /* par 4 (con 0x797b4) */
    uint16_t *obf_797b4;
    int16_t *sum_79600;
    int16_t *s16_797c0;
    int16_t *s16_797b8;
    int16_t *s16_797c4;
    int16_t *s16_797bc;
    int16_t *s16_797c8;
    uint32_t *i32_79a90;  /* (u32)s - 0xc34, guarda <= 0x1869f */
    uint32_t *i32_79a94;  /* (u32)s - 0x10e5, guarda <= 0x1869f */
    uint32_t *i32_79380;  /* (u32)s - 0x4da, guarda <= 0x77359400 */
    uint8_t *b11_795a4;   /* 0x11 booleans */
    uint8_t *b2_795a8;    /* 2 booleans */
    uint8_t *cnt70_792e4; /* capacidad 0x70 -> primer id -1 */
    uint8_t *it70_792e8;
    uint8_t *cnt20_794ac; /* capacidad 0x20 */
    uint8_t *it20_7961c;
    uint8_t *cnt30_794b0; /* capacidad 0x30 (0x60 si byte == 1) */
    uint8_t *it30_79314;
    uint8_t *cnt8_79aac;  /* capacidad 8 */
    uint8_t *it8_795c0;
    uint8_t *by62_795ec;
    uint8_t *by6_79550;
    uint8_t *rec3_79590;
    int8_t *b_7958c;
    uint8_t *b22_794c0;   /* 0x22 booleans */
    uint8_t *cnt22_79ab0; /* contador de true @0x5de5c */
    int16_t *s16a7_7949c; /* 0xa7 shorts */
    int16_t *cnt_79424;   /* count-prefijada */
    int16_t *cntd_79670;
    uint8_t *qs8_795c4;   /* 8 quickslots, stride 0xa */
    int16_t *s16a0_79498; /* 0xa0 shorts */
    uint8_t *b1e_794b8;   /* 0x1e booleans */
    int8_t *b_79360;
    uint8_t *b9_79864;    /* 9 booleans */
    int16_t *s16_79580;
    int16_t *s16_79584;
    int16_t *s16_79588;
    uint8_t *bl_7957c;
    int8_t *b_796c4;
    int8_t *b_79a98;
    uint8_t *bl_794bc;
    char **name_ref;      /* 0x7922c: buffer del nombre (sprintf) */
} LoadDataRefs;

/* loadData @0x5d9b0: lee "save<slot>" (FILE_LoadNSData @0x6c220),
 * decapData @0x4d4a0 y vuelca TODO el estado a los slots de
 * LoadDataRefs; en cualquier guarda fallida (o decap 0) hace
 * setGamePlayStatus(1) + setGameStatusGameMenu(0x18) + MC_knlFree y
 * retorna 0; al final resetMyStat + MC_knlFree + loadGemDataFromFile
 * + shareLoadData (retorna share != 0). */
int save_load_data(SaveCtx *s, int slot, const LoadDataRefs *r);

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

/* ===== unidad 6: saveList @0x494b4 / loadList @0x49acc (Ghidra
 * 0x594b4/0x59acc): lista de procesos de items en el fichero "list"
 * (@0x7cd70 via GOT 0x799cc, 1000 bytes; stream = los mismos globals
 * buf/pos de saveData, malloc(1000) local). Llamadores: saveList <-
 * drawProcessItem/drawMakingItemPopup/cashItemPayquestionPopup;
 * loadList <- successSaveFileDownload (descarta el retorno). =====
 *
 * Cada campo de SaveListRefs es el CONTENIDO del slot GOT que el asm
 * resuelve (ldr rX, [r4, lit]; r4 = GOT base 0x79eb4 en ambas):
 *   idx    *(0x7927c) -> 0x110a20 (s8; ldrsb en save, strb en load)
 *   list   *(0x79868) -> 0x1109d0: timestamps en [idx*0x14] y tabla
 *          5x3 u32 en +0x3c
 *   time5  *(0x794a0) -> 0x10fff0: 5 u32 de getCurrentTime @0x47d28
 *   s16a   *(0x79870) -> 0x110a2c: 3 u16 (+0xd al guardar; -0xd con
 *          cap >200 -> 1 al cargar)
 *   bya    *(0x792a8) -> 0x110a28: 3 bytes crudos
 *   s16b   *(0x79278) -> 0x110a22: 3 s16 crudos
 *   pair1  *(0x79264) -> 0x10ee74 / pair2 *(0x79260) -> 0x10ee64
 *   q_a    *(0x79268) -> 0x10ee48 (+/-0xc99)
 *   q_b    *(0x7926c) -> 0x10ee34 (+/-0x1b0)
 *   q_c    *(0x79270) -> 0x10ee20 (+/-0x144)
 *   q_d    *(0x79274) -> 0x10ee0c (+/-0x52c)
 */
typedef struct {
    int8_t *idx;
    uint32_t *list;
    uint32_t *time5;
    uint16_t *s16a;
    uint8_t *bya;
    int16_t *s16b;
    uint32_t *pair1;
    uint32_t *pair2;
    uint32_t *q_a;
    uint32_t *q_b;
    uint32_t *q_c;
    uint32_t *q_d;
} SaveListRefs;

/* saveList @0x494b4: getCurrentTime; copia time5 a list[idx*5..+5];
 * stream = malloc(1000) con pos 0; 3x (short(s16a+0xd), byte(bya),
 * short(s16b)); list[0x3c..0x78] (15 ints); 3x (pair1, pair2); 3x
 * (q_a+0xc99, q_b+0x1b0, q_c+0x144, q_d+0x52c); byte(idx);
 * FILE_SaveNSData("list", buf, pos); free. */
void save_save_list(SaveCtx *s, const SaveListRefs *r);

/* loadList @0x49acc: si MC_fsIsExist("list",1) != 0 (no existe) llama
 * saveList y retorna el parametro intacto (el asm devuelve r0/r1
 * residuales; successSaveFileDownload descarta el retorno). Si existe:
 * malloc(1000) + pos 0 + FILE_LoadNSData; 3x (s16a = u16(v-0xd) con
 * cap >200 -> 1, bya, s16b); list[0x3c..0x78]; pair1/pair2; y 3x
 * (q_a = v-0xc99 con guarda <0, q_b = v-0x1b0 SIN guarda, chequeo de
 * q_c[i] VIEJO <0 antes de escribir, q_c = v-0x144 con guarda, q_d =
 * v-0x52c con guarda): en guarda fallida setGamePlayStatus(1) +
 * setGameStatusGameMenu(0x18), deja el estado parcial y no lee mas.
 * Cierra con byte(idx) y free. */
long long save_load_list(SaveCtx *s, const SaveListRefs *r, long long pass);

/* Refs de las funciones de datos de uso de items (unidad B1 u7).
 * Todos los campos van nombrados por su GOT/ELF de origen:
 *   - use_type_tbl: *(GOT 0x79d70) -> 0xe7ab2 (ITEM_USE_EFFECT_DATA),
 *     34 entradas x 8B: s16 id @+0, u8 type @+2.
 *   - use_idx_tbl: *(GOT 0x79d74) -> 0x110af6, 34 entradas x 8B:
 *     s16 id @+0 (bss, rellena en runtime).
 *   - shop_data: *(GOT 0x79d78) -> 0xcb7dc (SHOP_DATA), 17 entradas x
 *     4B: s16 grupo @+0, s16 id item @+2.
 *   - sel_tmp_idx: *(GOT 0x79638) -> 0x10ea4f (selectTmpInvenItemIdx).
 *   - cur_tmp_size: *(GOT 0x796d8) -> 0x11c941 (currentTmpInvenSize).
 *   - tmp_max_size: *(GOT 0x796dc) -> 0x11c940 (tmpInvenMaxSize).
 *   - tmp_idx_dptr16: *(GOT 0x79634) -> 0x11c938
 *     (tmpItemInvenIdxDptr16, var que guarda el puntero malloc).
 *   - tmp_id_inven: *(GOT 0x79630) -> 0x11c944 (tmpItemIdInven, idem).
 *   - tmp_item_idx_inven: *(GOT 0x796e0) -> 0x11c948 (tmpItemIdxInven).
 *   - tmp_idx_dptr: *(GOT 0x79608) -> 0x11c93c (tmpItemInvenIdxDptr). */
typedef struct {
    const uint8_t *use_type_tbl;
    const uint8_t *use_idx_tbl;
    const uint8_t *shop_data;
    uint8_t *sel_tmp_idx;
    uint8_t *cur_tmp_size;
    uint8_t *tmp_max_size;
    uint32_t *tmp_idx_dptr16;
    uint32_t *tmp_id_inven;
    uint32_t *tmp_item_idx_inven;
    uint32_t *tmp_idx_dptr;
} SaveItemDataRefs;

/* getItemUseDataType @0x630f8: busca id (s16 @+0) en las 34 entradas de
 * use_type_tbl y devuelve el byte @+2 con extension de signo; -1 si no
 * esta. */
int save_get_item_use_data_type(const SaveItemDataRefs *r, int id);

/* getItemUseDataIdx @0x63124: busca id (s16 @+0, salto 8) en las 34
 * entradas de use_idx_tbl y devuelve el indice (contador de byte con
 * extension de signo); -1 si no esta. */
int save_get_item_use_data_idx(const SaveItemDataRefs *r, int id);

/* freeTmpItemInven @0x638dc: por cada par de vars de punteros
 * (tmp_item_idx_inven/tmp_idx_dptr y tmp_id_inven/tmp_idx_dptr16), si
 * la primera es != 0 copia el puntero de la segunda, lo libera y pone
 * a 0 SOLO la primera (la segunda queda colgando: quirk del original). */
void save_free_tmp_item_inven(SaveCtx *s, const SaveItemDataRefs *r);

/* getItemListFromData @0x6392c: freeTmpItemInven; *sel_tmp_idx = 0;
 * *cur_tmp_size = 0; *tmp_max_size = 0x60; arr = malloc(0xc0) guardado
 * en tmp_idx_dptr16 y tmp_id_inven; las 96 words de arr = 0xffff con el
 * limite leido por iteracion como byte con signo de tmp_max_size;
 * recorre las 17 entradas de shop_data (paso 4) y por cada grupo == id
 * escribe arr[(int8)*cur_tmp_size] = item id (s16 @+2) e incrementa el
 * contador de byte. Devuelve id (r0 restaurado por el pop). */
int save_get_item_list_from_data(SaveCtx *s, const SaveItemDataRefs *r,
                                 int id);

/* encodeDataWithKey @0x6e7bc: XOR de buf[start..start+len) con la clave
 * (char* C, strlen para el largo); el indice de clave avanza por byte y
 * vuelve a 0 exactamente cuando alcanza klen; con klen == 0 el indice
 * crece sin tope y lee key[ki] mas alla del NUL (quirk del original,
 * replicado 1:1). */
void save_encode_data_with_key(uint8_t *buf, int start, int len,
                               const char *key);

/* decodeDataWithKey @0x6e878: codigo identico a encodeDataWithKey (XOR
 * es involutivo); se mantiene duplicado 1:1 con el binario. */
void save_decode_data_with_key(uint8_t *buf, int start, int len,
                               const char *key);

/* MyReadFile @0x6b030: copia dst[i] = base[pos + i] para i en
 * [0, len), avanza *pos en len y devuelve len; con len == 0 NO toca
 * pos (bmi @0x6b036). Exportada del binario sin callers internos
 * (helper de lectura de stream de memoria). */
int save_my_read_file(const uint8_t *base, int *pos, uint8_t *dst,
                      int len);

/* loadMyBoots @0x5922c: si el byte con signo unit[0xf] >= 0 (bmi
 * @0x59234) llama checkAndCreateBoots (bl 0x44658, aqui por hook). */
void save_load_my_boots(SaveCtx *s, const uint8_t *unit);

#endif
