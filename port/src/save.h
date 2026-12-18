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

typedef struct SaveCtx_ {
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

    /* ===== globals u117 (saveJoypad2File @0x49d3c /
     * loadJoypadFromFile @0x49e30) =====
     * GOT 0x796d4: array de 28 s32 del config de joypad (0x10fe1c).
     * GOT 0x799e4: struct de 16 bytes {anio, mes, dia, flag}
     * (0x11bbb0): saveJoypad2File lo copia al final del buffer
     * (memcpy 0x10 @0x49dfe), loadJoypadFromFile lo rellena desde el
     * fichero (@0x49f2e) o desde la fecha actual (rama existe). */
    int32_t *jp_10fe1c;   /* GOT 0x796d4 */
    int32_t *dt_11bbb0;   /* GOT 0x799e4 */
    int32_t *cur_10fff0;  /* GOT 0x794a0: {anio, mes, dia, hora, min}
                           * que llena getCurrentTime @0x47d28 */

    /* ===== refs u298 (saveOption @0x49914); slots RE-VERIFICADOS en
     * u423 resolviendo cada R_ARM_RELATIVE del .so (la u298 los tenia
     * desplazados desde 0x106746 y omitia 0x10673a; CORRECCION
     * documentada en contract_save.md) =====
     * buf/pos de writeData* y readData* son los compartidos (GOT
     * 0x7945c/0x79460, campos buf/pos de arriba). Orden real del
     * bloque: 18 bytes = int + 9 bool + regist + 5 byte, INTERCALADOS
     * (no agrupados): int 0x11c408 (slot 0x799d0), bool 0x11c418
     * (0x799d4), byte 0x106749 (0x79330), byte 0x106746 (0x79338),
     * byte 0x10e99a (0x79340), bool 0x10673e (0x79344), bool 0x10673d
     * (0x79348), bool 0x10673c (0x7934c), byte 0x106730 (0x79350),
     * bool 0x10673b (0x799d8), bool 0x10673a (0x79354), regist
     * (getter 0x1d33c / setter 0x1d32c sobre *(slot 0x7923c ->
     * global 0x1066ae)), bool
     * 0x11bbac (0x793c8), bool 0x106739 (0x79358), byte 0x106731
     * (0x799dc). */
    uint8_t *opt_11c418;      /* GOT 0x799d4 */
    int8_t *opt_106749; /* GOT 0x79330 */
    int8_t *opt_106746; /* GOT 0x79338 */
    int8_t *opt_10e99a; /* GOT 0x79340 */
    uint8_t *opt_10673e;/* GOT 0x79344 */
    uint8_t *opt_10673d;/* GOT 0x79348 */
    uint8_t *opt_10673c;/* GOT 0x7934c */
    int8_t *opt_106730; /* GOT 0x79350: BYTE (ldrsb @0x4998c) */
    uint8_t *opt_10673b;/* GOT 0x799d8 */
    uint8_t *opt_10673a;/* GOT 0x79354 (anadido u423) */
    uint8_t *opt_11bbac;/* GOT 0x793c8 */
    uint8_t *opt_106739;/* GOT 0x79358 */
    int8_t *opt_106731; /* GOT 0x799dc */
    int (*regist_experience_get)(const struct SaveCtx_ *s); /* getter
                               * getRegistExperience @0x1d33c (bl
                               * @0x499a6): ldrb de *(slot
                               * 0x7923c -> global 0x1066ae) */
    int *vol_11c408;          /* GOT 0x799d0: volumen bruto actual
                               * (docs/contract_audio.md) */

    /* ===== hooks u423 (loadOption @0x4f0d4, espejo de saveOption) ==
     * sound_setting = soundSetting @0x58948 (bl @0x4f122, SIEMPRE tras
     * el bool 0x11c418); set_game_speed = setGameSpeed @0x4f0a0 (bl
     * @0x4f13e, SOLO si el byte 0x106746 leido es > 0; mapea 1..5 ->
     * {70,55,40,25,10} via case_uqi (tabla @0x4f0b2) y los escribe
     * como s16 en *(slot 0x7933c -> global 0x106744); NULL -> no-op
     * (en el port el audio propio se re-aplica aparte). */
    void (*sound_setting)(void);
    void (*set_game_speed)(int v);
    void (*regist_experience_set)(int v); /* setRegistExperience
                          * @0x1d32c (bl @0x4f18c con el bool leido) */

    /* getCurrentTime @0x47d28 (catalogado no aplica): hook, NULL ->
     * no-op. El original llena cur_10fff0 via localtime (PLT 0x1ad64
     * @0x47d3e) con tm_year+1900 (+lit 0x76c @0x47d4c), tm_mon+1,
     * tm_mday, tm_hour, tm_min. */
    void (*get_current_time)(void);

    /* ===== globals u118 (loadList @0x49acc) ===== */
    int16_t *ls_cnt_110a2c;   /* GOT 0x79870: 3 s16, guardan
                               * (u16)(readShort-13); si > 0xc8 -> 1 */
    uint8_t *ls_bytes_110a28; /* GOT 0x792a8: 3 u8 (readDataByte) */
    int16_t *ls_x_110a22;     /* GOT 0x79278: 3 s16 (readDataShort) */
    int32_t *ls_ints_1109d0;  /* GOT 0x79868: 15 s32 (3 x 5 ints) */
    int32_t *ls_a_10ee74;     /* GOT 0x79264: 3 s32 */
    int32_t *ls_b_10ee64;     /* GOT 0x79260: 3 s32 */
    int32_t *ls_c_10ee48;     /* GOT 0x79268: 3 s32 = int-3237; <0 fallo */
    int32_t *ls_d_10ee34;     /* GOT 0x7926c: 3 s32 = int-0x1b0 */
    int32_t *ls_e_10ee20;     /* GOT 0x79270: 3 s32; se lee el valor
                               * ACTUAL y si <0 fallo; luego = int-0x144 */
    int32_t *ls_f_10ee0c;     /* GOT 0x79274: 3 s32 = int-0x52c; <0 fallo */
    uint8_t *ls_flag_110a20;  /* GOT 0x7927c: 1 u8 final (readDataByte) */

    /* saveList @0x494b4 (rama "no existe" de loadList, bl @0x49bec):
     * en el port vive en zone.h como hook fn_494b4 (ZoneEnv); aqui
     * hook sin args, NULL -> no-op. */
    void (*save_list_fn)(void);

    /* ===== hook u119 (setSendSaveData @0x1d37c /
     * makeRecoverySaveData @0x1d42c) =====
     * getNetworkStruct @0x6b070 (catalogado OMITIDA (red)): retorna la
     * base del struct de red; el buffer de recovery cloud-save vive en
     * base + 0xc14. NULL -> no-op (retorna 0 / sin accion). */
    void *(*get_network_struct)(void);

    /* ===== refs u120 (checkSaveFile @0x606d4 /
     * getLoadType @0x22840) =====
     * GOT 0x793cc: *(int32_t*) con el tipo de carga actual (el play
     * status va aparte en GOT 0x793d0 via setGamePlayStatus
     * @0x22850, ya modelado como hook). */
    int32_t *load_type_793cc;

    /* ===== refs u121 (getStartDataP @0x6b3a0) =====
     * 0x79e2c: slot con el puntero al struct de start data. */
    void **start_data_79e2c;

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

    /* ===== hooks u123 (makeDataPacket @0x20914 + helpers
     * 0x1d108/0x1f01c/0x6b200, bloque de red) =====
     * OMITIDAS (red): getPhoneNumber @0x601a8, getPhoneModel
     * @0x6019c, getGameServiceType @0x601c4, getSendGiftItem
     * @0x1f010, getCashDungeonTempStruct @0x20904,
     * getCashItemListTempStruct @0x1fa18, getGetGiftListStruct
     * @0x1f614, setNetNoTouchTime @0x6b0e4,
     * setNetEmptyPacketSendTime @0x6b128, setDeadServerTime
     * @0x6b16c. PORTADAS en otros carriles (cablear via hook):
     * isThisTouchPhone @0x691b4 (boot.c), getSelectIndex @0x28d80
     * (shop.c). */
    const char *(*get_phone_number)(void);
    const char *(*get_phone_model)(void);
    int (*get_game_service_type)(void);
    void *(*get_send_gift_item)(void);
    void *(*get_cash_dungeon_temp_struct)(void);
    void *(*get_cash_item_list_temp_struct)(void);
    void *(*get_get_gift_list_struct)(void);
    void (*set_net_no_touch_time)(void);
    void (*set_net_empty_packet_send_time)(void);
    void (*set_dead_server_time)(void);
    int (*is_this_touch_phone)(void);
    int (*get_select_index)(void);

    /* ===== refs u123 (tabla GOT r4 = 0x79eb4 - offset) =====
     * cada entrada del binario guarda un PUNTERO al global. */
    int *n_79230;
    int *n_79234;
    int *n_79308;
    int *n_79294;
    int *n_79298;
    int *n_7929c;
    int *n_792a0;
    int *n_792ac;
    int *n_792b0;
    int *n_792b4;
    int *n_792b8;
    uint8_t *n_7927c;
    const char *const *str_79228;
    const char *const *str_79280;

    /* ===== hooks u124 (handleReadData @0x21360 + helpers 0x1d018
     * parse_gift_list, 0x1fb74 package_popup, 0x6b24c
     * makeTempDataBuffer; bloque de red/popup/dungeon) =====
     * OMITIDAS (red/JNI): setNothingServerSaveData @0x1d350
     * (strb r0,[r3] @0x1d356: firma void(int)),
     * getNetRankingStruct @0x1d370, successSaveFileUpload
     * getSendGiftInvenIndex @0x1efd4, setSendGiftInvenIndex
     * @0x1efc4, createCashItemListStruct @0x1f9fc,
     * createPackageItemStruct @0x1fb48,
     * getPackageItemTempStruct @0x1fb64, NET_CloseSocket1
     * @0x6b2a0, setNetHandleResult @0x6b1b0,
     * freeCashDungeonInfo @0x2626c,
     * initCashDungeonMonsterCount @0x25afc,
     * freeCashDungeonStruct @0x208cc, createCashDungeonStruct
     * @0x208e8, handleCashDungeonQuestion @0x2118c,
     * getCashDungeonPlayStruct @0x50d90.
     * PORTADAS en otros carriles (cablear via hook):
     * checkPackageItem @0x666bc, getPackageItemIndex @0x666d0,
     * setPackageItemInfo @0x666ec (shop.c), itemUseFirstIdx
     * @0x65344, useItem @0x63150, searchEmptyIdx @0x627ae,
     * putItemToInven @0x65178, getItemInvenType @0x62930,
     * removeItemFromInven @0x6301c,
     * removeItemFromInvenUseIdx @0x62f88 (inventory.c u108),
     * setPopupType @0x29e14, setPopupNextStepType @0x277d8,
     * setPopupInfo @0x2b334, setSelectIndex @0x28d70 (shop.c),
     * changeInGameMenu @0x2cbb0, saveData @0x4cfb8,
     * setUnitStatus @0x58df0, cOtP @0x60d04,
     * setGameStatusGamePlaying @0x4a8c4 (game.c). */
    void (*set_nothing_server_save_data)(int v);
    void *(*get_net_ranking_struct)(void);
    void (*success_save_file_upload)(void);
    void (*success_save_file_download)(void);
    int (*get_send_gift_inven_index)(void);
    void (*set_send_gift_inven_index)(int v);
    void (*create_cash_item_list_struct)(void);
    void (*create_package_item_struct)(void);
    int *(*get_package_item_temp_struct)(void);
    void (*net_close_socket1)(int v);
    void (*set_net_handle_result)(int v);
    void (*free_cash_dungeon_info)(void);
    void (*init_cash_dungeon_monster_count)(void);
    void (*free_cash_dungeon_struct)(void);
    void (*create_cash_dungeon_struct)(void);
    void (*handle_cash_dungeon_question)(void);
    uint8_t *(*get_cash_dungeon_play_struct)(void);
    int (*check_package_item)(int id);
    int (*get_package_item_index)(int id);
    void (*set_package_item_info)(void *item, int a, int b, int c);
    int (*item_use_first_idx)(void *inven, int id, int idx);
    int (*use_item)(int id, void *unit, int prev);
    void (*set_popup_type)(int v);
    void (*set_popup_next_step_type)(int v);
    void (*set_popup_info)(int a, int b, const char *str, int c,
                           int d, int e);
    void (*set_select_index)(int v);
    void (*change_in_game_menu)(int a, int b);
    void (*save_data_fn)(int idx);
    void (*set_unit_status)(void *unit, int v);
    int (*c_o_t_p)(int v);
    int (*search_empty_idx)(void *inven, int id);
    int (*put_item_to_inven)(int a, int b, int c);
    int (*get_item_inven_type)(int id);
    int (*remove_item_from_inven)(int id, int n);
    int (*remove_item_from_inven_use_idx)(int id, int n, int idx);
    void (*set_game_status_game_playing)(int v);

    /* ===== refs u124 (tabla GOT r5 = 0x79eb4 - offset, verificada
     * contra el binario 2026-12-13) ===== */
    char **msg_7922c;     /* 0x7922c = LoadDataRefs.name_ref */
    int *n_79238;         /* 0x79238 */
    int *cnt_79274;       /* 0x79274 */
    int *n_79304;         /* 0x79304: contador cash */
    int8_t *s8_792f8;     /* 0x792f8 */
    int8_t *s8_79310;     /* 0x79310 */
    void **p_792e8;       /* 0x792e8: inven_main */
    void **p_79314;       /* 0x79314: array caso 2 */
    void **p_79318;       /* 0x79318: pool de unidades */
    uint8_t *b_7931c;     /* 0x7931c */
    int *n_79320;         /* 0x79320 */
    uint16_t **p_79328;   /* 0x79328 */

    /* ===== hooks u554 (showGemDataChangeWarning @0x6c0c4) =====
     * getLocalizedString @0x1cc74 (dynsym, PLT) y callSystemPopup
     * @0x1cf8c (puente JNI estatico "callPopup", jboolean 0/1;
     * contract_events §18). */ 
    const char *(*get_localized_string)(const char *key);
    int (*call_system_popup)(const char *msg);
} SaveCtx;
typedef struct SaveCtx_ SaveCtx_;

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

/* writeDataLong @0x496b8 (u116): 8 bytes con division con signo
 * truncada byte_i = (u8)(v / 2^(8i)), pos += 8 una vez (0x498da);
 * para -2^32 < v < 0 los bytes 4..7 salen 0 (quirk 1:1 del asm). */
void save_write_data_long(SaveCtx *s, int64_t v);

/* saveJoypad2File @0x49d3c (u117): 28 writeDataInt desde jp_10fe1c
 * + memcpy 0x10 de dt_11bbb0; cabecera: *pos = 4 SIN escribir
 * buf[0..3] (quirk 1:1); FILE_SaveNSData("joypadData") con retorno
 * descartado; free; return 1. */
int save_save_joypad_2_file(SaveCtx *s);

/* loadJoypadFromFile @0x49e30 (u117): si file_exist("joypadData")
 * -> get_current_time + dt_11bbb0 = {cur_10fff0[0..2], 1} +
 * re-grabar + return 0; si no -> malloc 0x3e8, *pos = 4,
 * FILE_LoadNSData, 28 readDataInt -> jp_10fe1c, memcpy 0x10 hacia
 * dt_11bbb0, *pos += 0x10, free, return 1. */
int save_load_joypad_from_file(SaveCtx *s);

/* loadList @0x49acc (u118): si file_exist("list") -> malloc 0x3e8,
 * *pos = 0, FILE_LoadNSData y carga (bucle 1: 3 x [s16 (u16)(v-13)
 * con clamp >0xc8 -> 1, u8, s16]; bucle 2: 15 s32; bucle 3: 2 x 3
 * s32; bucle 4: 3 grupos con offsets -3237/-0x1b0/-0x144/-0x52c y
 * fallos <0 -> setGamePlayStatus(1) + setGameStatusGameMenu(0x18);
 * byte final a ls_flag_110a20); si no existe -> hook save_list_fn
 * (saveList @0x494b4). RETORNA EL ARGUMENTO (pop {r0,...}). */
int save_load_list(SaveCtx *s, int arg);

/* writeDataBoolean @0x498ec: byte = (v == 1); pos++.
 * QUIRK: solo el valor 1 escribe 1 (cmp #1 @0x498fc); 2+ escribe 0. */
void save_write_data_boolean(SaveCtx *s, int v);

/* saveOption @0x49914 (u298; orden CORREGIDO en u423 contra el asm):
 * buffer = malloc(100) blx 0x1acb0 @0x49916-8, *buf_1109c4 = buffer
 * @0x49928, *cnt_1109c8 = 0 @0x4992e (buf/cnt = los compartidos GOT
 * 0x7945c/0x79460). Secuencia REAL intercalada (cada bl con su slot
 * verificado contra las R_ARM_RELATIVE):
 *   wrInt(*vol_11c408) @0x49936 (slot 0x799d0);
 *   wrBool(*0x11c418) @0x49940 (0x799d4);
 *   wrByte(*0x106749) @0x4994c (0x79330, ldrsb);
 *   wrByte(*0x106746) @0x49958 (0x79338, ldrsb);
 *   wrByte(*0x10e99a) @0x49964 (0x79340, ldrsb);
 *   wrBool(*0x10673e) @0x4996e (0x79344); wrBool(*0x10673d) @0x49978
 *   (0x79348); wrBool(*0x10673c) @0x49982 (0x7934c);
 *   wrByte(*0x106730) @0x4998e (0x79350, ldrsb);
 *   wrBool(*0x10673b) @0x49998 (0x799d8); wrBool(*0x10673a) @0x499a2
 *   (0x79354);
 *   getRegistExperience @0x1d33c @0x499a6 + wrBool(ret) @0x499aa
 *   (getter: ldrb de *(slot 0x7923e); el wrBool aplica el quirk ==1);
 *   wrBool(*0x11bbac) @0x499b4 (0x793c8); wrBool(*0x106739) @0x499be
 *   (0x79358); wrByte(*0x106731) @0x499ca (0x799dc, ldrsb).
 * Total 4+9+1+5 = 18 bytes (pos = 18; la u298 escribia 17 con orden
 * agrupado y sin 0x10673a). FILE_SaveNSData @0x499d6: r0 = *(slot
 * 0x799e0) = 0x7cd69 ("option\0" en rodata), r1 = *buf_1109c4, r2 =
 * *cnt_1109c8 = 18 (retorno DESCARTADO @0x499da); free @0x499dc. */
void save_save_option(SaveCtx *s);

/* loadOption @0x4f0d4 (u423): espejo 1:1 de saveOption.
 *   MC_fsIsExist(*(slot 0x793e0 -> global 0x10674a, nombre "option"),1)
 *   @0x4f0e2: 0 <=> existe.
 * - NO existe (fsIsExist != 0) -> bl saveOption @0x4f1b6: se persisten
 *   los defaults ya instalados en los globals (DEFAULTS).
 * - existe: malloc(100)+memset @0x4f0ea-f6, *0x1109c4 = buf @0x4f102,
 *   *0x1109c8 = 0 @0x4f108, FILE_LoadNSData @0x4f10a y lectura en el
 *   MISMO orden que saveOption escribe: rdInt @0x4f10e -> 0x11c408
 *   (0x799d0); rdBool @0x4f118 -> 0x11c418 (0x799d4); soundSetting
 *   @0x58948 @0x4f122 (SIEMPRE); rdByte @0x4f126 -> 0x106749 (0x79330);
 *   rdByte @0x4f130 -> 0x106746 (0x79338) y SI > 0 bl setGameSpeed
 *   @0x4f0a0 @0x4f13e (switch uqi tabla @0x4f0b2: v-1 en 0..4 ->
 *   strh {70,55,40,25,10}[v-1] sobre *(slot 0x79254)); rdByte
 *   @0x4f142 -> 0x10e99a (0x79340); rdBool @0x4f14c -> 0x10673e
 *   (0x79344); @0x4f156 -> 0x10673d (0x79348); @0x4f160 -> 0x10673c
 *   (0x7934c); rdByte @0x4f16a -> 0x106730 (0x79350); rdBool @0x4f174
 *   -> 0x10673b (0x799d8); rdBool @0x4f17e -> 0x10673a (0x79354);
 *   rdBool DESCARTADO @0x4f188 + setRegistExperience @0x1d32c @0x4f18c
 *   (strb del bool leido sobre *(slot 0x7923e)); rdBool @0x4f190 ->
 *   0x11bbac (0x793c8); rdBool @0x4f19a -> 0x106739 (0x79358); rdByte
 *   @0x4f1a4 -> 0x106731 (0x799dc); MC_knlFree @0x4f1b0.
 * Adaptacion del port: el buffer lo aporta el caller (s->buf; el
 * binario hace malloc 100 y FILE_LoadNSData lo llena; aqui file_load_ns
 * hace de FILE_LoadNSData). Hooks NULL -> se omite la llamada. */
void save_load_option(SaveCtx *s);

/* Registro de experiencia (contract_unidades §1, u534):
 *   - save_regist_experience = byte m_bRegistExperience @0x1066ae
 *     (slot GOT 0x7923e).
 *   - setRegistExperience @0x1d32c: strb r0 -> 0x1066ae. Callers:
 *     initFunction @0x22780, loadOption @0x4f18c.
 *   - getRegistExperience @0x1d33c: ldrb 0x1066ae. Caller: saveOption
 *     @0x499a6.
 *   - checkExperienceNotRegist @0x1d34c: SIEMPRE return 0 (stub
 *     movs r0,#0; bx lr) — rama "experiencia no registrada" de UI
 *     desactivada; callers fcn.000267b4 +0x732, gameMenuPaint
 *     @0x4213a/@0x42302. */
extern unsigned char save_regist_experience;   /* 0x1066ae */
void save_set_regist_experience(int v);        /* 0x1d32c */
int save_get_regist_experience(void);          /* 0x1d33c */
int save_check_experience_not_regist(void);    /* 0x1d34c */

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

/* setSendSaveData @0x1d37c (u119): serializa los 5 ficheros de save
 * ("save0","save1","save2","shareData","list") en base+0xc14 del
 * struct de red (getNetworkStruct @0x6b070, hook). Por entrada:
 * tamano BIG-endian s32 (UTIL_IntToByte @0x6bd8c) + byte de indice
 * @+4 + datos del fichero (FILE_LoadNSData @0x6c220 con file_ns_size
 * @0x6be34/0x6c240 para el tameno); tamano <= 0 -> solo BE32 0 y
 * off += 4. Retorna off final. Con get_network_struct NULL -> 0. */
int save_send_save_data(SaveCtx *s);

/* makeRecoverySaveData @0x1d42c (u119): ruta de descarga — re-graba
 * los ficheros desde base+0xc14 con FILE_SaveNSData @0x6c214 usando
 * el nombre idx = (s8)buf[off+4] (byte escrito por setSendSaveData)
 * y el tamano BIG-endian leido (UTIL_ByteToInt @0x6bd74); tamano <= 0
 * -> off += 4. Sin valor de retorno observable (r0 basura en el
 * binario). 5 iteraciones fijas (r6 = 5..1). */
void save_make_recovery_save_data(SaveCtx *s);

/* getLoadType @0x22840 (u120): getter trivial, retorna
 * *(int32_t*)*(GOT 0x793cc) (tipo de carga actual). */
int save_get_load_type(SaveCtx *s);

/* encodeDataWithKey @0x6e7bc (u121): XOR ciclico de buf[start..
 * start+len) con key[k], k reiniciado al llegar a strlen(key)
 * (PLT strlen 0x1acf8 @0x6e7ca). Sin SaveCtx (solo args). */
void save_encode_data_with_key(uint8_t *buf, int start, int len,
                               const uint8_t *key);

/* decodeDataWithKey @0x6e878 (u121): mismo cuerpo que encode
 * (XOR involutivo); 0x6e88e-a6 idéntico a 0x6e7d2-ea. */
void save_decode_data_with_key(uint8_t *buf, int start, int len,
                               const uint8_t *key);

/* getStartDataP @0x6b3a0 (u121): getter trivial, retorna el puntero
 * almacenado en el slot 0x79e2c (struct de start data). Callers bl:
 * 0x29f9e, 0x29faa. */
void *save_get_start_data_p(SaveCtx *s);

/* MyReadFile @0x6b030 (u121): copia len bytes del stream
 * (*cursor + offset) a dst y avanza el cursor len bytes; retorna
 * len (0 si len == 0). El binario guarda la base del stream en un
 * s32 (ARM32); aqui intptr_t para hosts de 64 bits. */
int save_my_read_file(int offset, intptr_t *cursor, uint8_t *dst,
                      int len);

/* decodeLZMAImage @0x6b050 (u122): stub vacio en el binario
 * (bx lr @0x6b050, sin callers bl) -> no-op 1:1. */
void save_decode_lzma_image(void);

/* makeWriteDataBuffer @0x6b200 (u123): copia al buffer de escritura
 * net+0x24 los bytes del packet en net+cursor+0xc14; el avance es
 * min(off - cursor, 0x3ec) con cursor en *(int*)(net+0x12414).
 * Retorna el puntero destino (retorno de memcpy). NULL -> NULL. */
uint8_t *save_make_write_data_buffer(SaveCtx *s, int off);

/* makeDataPacket @0x20914 (u123): construye el packet de red tipo
 * 1..15 en net+0x10 (cabecera type/arg/0/0 + payload por caso);
 * epilogo @0x20f4e: *(u8*)net = 2 + trio de tiempos de red.
 * QUIRK de retorno: push/pop de r0 -> retorna el ARGUMENTO type
 * original (como loadList u118). Con net NULL -> solo retorna type
 * (defensivo port-only; el original derefearia). */
int save_make_data_packet(SaveCtx *s, int type, int arg);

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

/* makeTempDataBuffer @0x6b24c (u124): inverso de makeWriteDataBuffer
 * (u123); copia desde net+0x424 a net+cursor+0xc14+4 con corte
 * 0x3ec, cursor en *(int*)(net+0x12414). Sin valor de retorno. */
void save_make_temp_data_buffer(SaveCtx *s, int off);

/* handleReadData @0x21360 (u124): procesa el packet entrante en
 * net+0x810 (switch de 15 casos, tabla @0x213e8 via
 * __gnu_thumb1_case_uhi @0x6e9a4); salida comun @0x224c4 reescribe
 * net[4/8/0xc] y llama al trio de tiempos; epilogo @0x2250c.
 * Guard net NULL -> no-op (defensivo port-only). */
void save_handle_read_data(SaveCtx *s);

/* ===== u522: cluster gemas — escritura (contract_inventario §1.1-§1.5,
 * trazado u171 re-verificado insn a insn 2026-12-17) =====
 * myGEM llega como puntero (slot GOT 0x79400 -> 0x110ae8 en el
 * binario); buf/pos son los compartidos (slots 0x7945c/0x79460 =
 * SaveCtx.buf/pos). */

/* addGem @0x49cd0: *my_gem += n; si el resultado > 0x3e8 (0xfa<<2)
 * -> *my_gem = 0x3e8 (cap). QUIRK: retorna la suma SIN cap (r0 no se
 * toca en el store del cap @0x49ce4). */
int save_add_gem(int32_t *my_gem, int n);

/* fakeSaveGemData @0x49cec: espejo CRUDO de myGEM en "shareGData":
 * buf = malloc(0x3e8), pos = 4, writeDataInt(myGEM) (sin ruido ni
 * ofuscacion), FILE_SaveNSData("shareGData", buf, 4), MC_knlFree.
 * Sin retorno observable. */
void save_fake_save_gem_data(SaveCtx *s, int32_t *my_gem);

/* saveGemData2File @0x4cdd0: persistencia ofuscada en "bladex.png":
 * buf = malloc(0x3e8), pos = 8, 3 pares (byte (s8)getRandom(0x64) +
 * int: myGEM+0x2f4, myGEM+0xed, myGEM-0xaa-0xff) + byte de ruido final
 * (pos = 24; el contrato u171 decia "4 pares": son 3 pares + 1 byte),
 * encapData(buf, pos), FILE_SaveNSData("bladex.png", buf, pos),
 * MC_knlFree, fakeSaveGemData; return 1. */
int save_save_gem_data_2_file(SaveCtx *s, int32_t *my_gem);

/* saveTempGemFile @0x4ce7c: copia temporal en "tempdata": buf =
 * malloc(0x400), memset(buf, 0, 0x400), pos = 8, bucle i = 2..0x3f:
 * i == 0x3c -> writeDataInt((myGEM + 0x603) << 1) (queda en el offset
 * 0xf0 del payload), resto -> writeDataInt(getRandom(myGEM + 0x5c7));
 * encapData(buf, pos), FILE_SaveNSData("tempdata", buf, pos),
 * MC_knlFree; return 1. */
int save_save_temp_gem_file(SaveCtx *s, int32_t *my_gem);

/* saveGemData @0x4cf0c: saveGemData2File + saveTempGemFile en ese
 * orden; retorna el r0 del segundo (1). Callers bl verificados u171:
 * 0x229c8/0x229d6, 0x232e0, 0x3e624, 0x4d416, 0x4d52a, 0x4d5b0,
 * 0x4e890, 0x5623c, 0x564e6. */
int save_save_gem_data(SaveCtx *s, int32_t *my_gem);

/* loadGemDataFromFile @0x4d510 (u523): 1 si cargo myGEM de
 * "bladex.png", 0 si no. Fichero EXISTE (raw MC_fsIsExist == 0;
 * aqui file_exist != 0) -> re-graba saveGemData y return 0 (errata
 * del quirk en contract_inventario §1.6). No existe -> malloc(0x3e8),
 * pos=8, FILE_LoadNSData + size + decapData; decap 0 o consistentia
 * rota (v1 = i1-0x2f4, v2 = i2, v3 = i3+0xaa+0xff; v1==v3 y
 * v2-0xed==v1) -> myGEM=0 + saveGemData + free + warning + return 0;
 * consistente -> myGEM=v1 + free + return 1. 4 readDataByte de ruido
 * descartados. show_warning = showGemDataChangeWarning @0x6c0c4
 * (NULL -> no-op). */
int save_load_gem_data_from_file(SaveCtx *s, int32_t *my_gem,
                                 void (*show_warning)(void));

/* loadTempGemFile @0x4d5d8 (u523): myGEM del "tempdata" de sesion.
 * No existe (raw != 0) -> return -1. Existe -> malloc(0x400)+memset,
 * pos=8, FILE_LoadNSData + size + decapData; decap != 0 (OK; errata
 * en §1.7, que tenia las ramas invertidas) -> pos=0xf0,
 * candidato = (readDataInt >> 1) - 0x603, free, return candidato;
 * decap 0 (fallo) -> setGamePlayStatus(1) + setGameStatusGameMenu
 * (0x18) + free + return 0. Caller startGameInit 0x229b6-d0: si el
 * retorno != myGEM -> myGEM = 0 + saveGemData + warning. */
int save_load_temp_gem_file(SaveCtx *s);

/* String rodata del aviso de gemas: "KEY_STR_2042\0" @ELF 0x774c2
 * (literal w(0x6c0d4) = 0x0000b3f6 + add r0,pc @0x6c0c8, pc = insn+4
 * = 0x6c0cc -> 0x774c2, verificado byte a byte contra el ELF; errata
 * en contract_events §18, que citaba 0x7ccc2). */
#define SAVE_GEMWARN_KEY "KEY_STR_2042"

/* showGemDataChangeWarning @ELF 0x6c0c4..0x6c0d2 (u554, Thumb,
 * verificado con capstone; contract_inventario §1.8): unica via del
 * aviso anti-tamper de gemas (callers startGameInit @0x229cc y
 * loadGemDataFromFile @0x4d5ba, bl @0x6c0ce). Llama
 * callSystemPopup(getLocalizedString("KEY_STR_2042")) y retorna el
 * jboolean del popup (r0 cruza el pop @0x6c0d2 sin tocar). */
int save_show_gem_data_change_warning(SaveCtx *s);

#endif
