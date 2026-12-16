/* Cola de sonido del ELF (u297) — capa logica 1:1, paralela al
 * front-end raylib de audio.c (que consume estas decisiones).
 *
 * Cuerpos 1:1 del ELF; el backend de sonido son las JNI nativas
 * (JNI_LoadBGMResource @ELF 0x1c399, JNI_ReleaseBGMResource @0x1c409,
 * JNI_StartBGMSound @0x1c471, JNI_IsPlayingBGMSound @0x1c4e1,
 * JNI_StopBGMSound @0x1c555, JNI_loadEffectSound @0x1c5bd,
 * JNI_PlayEffectSound @0x1c62d, JNI_StopAllEffectSound @0x1c69d) y
 * aqui van como hooks. Globals del motor inyectados: ver SoundQEnv.
 */
#ifndef SOUNDQ_H
#define SOUNDQ_H

typedef struct {
    unsigned char *flag_11c3e8;     /* gate de play2/runSound; 1 = peticion */
    unsigned char *vol_copy_11c3f8; /* runSound: se copia a vol_pending */
    unsigned char *vol_pending_11c3f9; /* 0xa = cola llena (0x58a20) */
    unsigned char *vol_flag_11c3fa; /* vol leido por runSound/play2 */
    int *last_req_11c3fc;           /* runSound: copia de req_id */
    int *req_id_11c400;             /* id pedido (-1 = vacio) */
    int *counter_11c41c;            /* play2: contador de frames */
    int *tail_gate_11c408;          /* play2 tail: 0 = no cortar BGM */
    int *bgm_id_1ea138;             /* BGM actual (0x6c114 set/0x6c168 get) */
    unsigned char *gate_10673e;     /* play2/0x58a20: 0 = consultar tipo */
    unsigned char *gate_10673d;     /* 0x58a20: 0 = consultar tipo */
    int *mode_106758;               /* play2: solo actua si == 2 */
    const signed char *snd_type_d8d37; /* tabla por id (s8) */
    unsigned char *state_110f01;    /* play2: 1 o 2 */
    unsigned char *byte_110952;     /* play2 rama state!=2: 0 = seguir */
    unsigned char *byte_110953;     /* play2 rama state!=2: 0 = seguir */
    int *idx_110870;                /* play2 rama state==2: indice tabla */
    const unsigned short *tbl_110954; /* play2 rama state==2: u16[idx] */
    const unsigned char *entries_be2d6; /* records de 0x24, s16 @+0x12 */
    const unsigned short *entry_ids_110efe; /* s16: id del record a usar */
    /* backend JNI (0x1c399..0x1c69d) */
    int (*bgm_is_playing)(int id);
    void (*bgm_release)(int r0);
    void (*bgm_load)(int id);
    void (*bgm_start)(int flag);
    void (*effect_play)(int id, int flag);
    void (*stop_all_effects)(void);
} SoundQEnv;

/* isValidChannel @0x6c0da: 1 si ch > 12 (canal de efecto), 0 si no. */
int soundq_is_valid_channel(int ch);

/* setBGM @0x6c114: *bgm_id = id (str @0x6c11a). */
void soundq_bgm_set(SoundQEnv *a, int id);

/* getBGM @0x6c168 (BGM_GetSoundNumber): devuelve *bgm_id. */
int soundq_bgm_get(const SoundQEnv *a);

/* play @0x58a94 (id, vol): id > 12 -> effect_play(id, vol >= 1);
 * id <= 12 -> si !bgm_is_playing(id): bgm_release(0) (r0 = retorno
 * anterior), bgm_set(id) + bgm_load(id) (0x6c134), bgm_start(vol >= 1). */
void soundq_play(SoundQEnv *a, int id, int vol);

/* requestSound @0x58a20 (id, flag):
 *   gate1: *gate_10673e == 0 && snd_type[id] == 1 -> no-op;
 *   gate2: *gate_10673d == 0 && snd_type[id] == 0 -> no-op;
 *   si *req_id < 0: *req_id = id y *vol_pending = flag (@0x58a5c);
 *   si no: si (s8)*vol_pending != 0xa -> *req_id = id (@0x58a6e);
 *   al final (si no hubo no-op): *vol_pending = 0xa (@0x58a70). */
void soundq_request(SoundQEnv *a, int id, int flag);

/* runSound @0x58ad0: si *flag_11c3e8 != 0 y *req_id >= 0:
 *   soundq_play(*req_id, (int)*vol_flag);
 *   *last_req = *req_id; *vol_pending = *vol_copy (@0x58b04..06);
 *   *counter = (*vol_flag != 0) ? -1 : 1 (@0x58b0a subs/sbcs/rsbs/orr);
 *   *req_id = -1; *flag_11c3e8 = 0. */
void soundq_run(SoundQEnv *a);

/* stopTick @0x58b48: stop_all_effects() + si *flag_11c3e8 != 0 -> 0. */
void soundq_stop_tick(SoundQEnv *a);

/* play2 @0x58b64 (tick por frame; el front-end ya lo replica inline en
 * main.c — este es el cuerpo ELF de referencia):
 *   si *gate_10673e == 0 -> return (@0x58b6e);
 *   si *counter > 0 y *vol_flag == 0: (*counter)++ (@0x58b7c..8a);
 *   si *counter <= 0x14 -> return (@0x58b8e);
 *   si *mode_106758 != 2 -> return (@0x58b98);
 *   st = *state_110f01; si (unsigned)(st - 1) > 1 -> return (@0x58ba4);
 *   st == 2 (@0x58ba8): v = tbl_110954[*idx_110870] (@0x58bb4 u16);
 *     si (unsigned)(v - 0x6a) <= 1 o v == 0x6e -> return (@0x58bbc..ca);
 *     si no -> scan (saltea los checks de 0x110952/3);
 *   st != 2 (@0x58bcc): si *byte_110952 != 0 o *byte_110953 != 0 ->
 *     return (@0x58bd2..de);
 *   scan @0x58be0: rec = entries_be2d6 + 0x24 * (s16)entry_ids_110efe[0]
 *     (ldrsh @0x58bec, muls 0x24 @0x58bee); si (s16)rec[+0x12] == -1 o
 *     *bgm_id >= 0 -> salta al TAIL (beq/bge 0x58c1c, no a la salida);
 *     si no: soundq_request((s16)rec[+0x12], 1) (@0x58c10) y
 *     *flag_11c3e8 = 1 (@0x58c1a);
 *   tail @0x58c1c: si *req_id == -1 -> return (@0x58c24); si
 *     *tail_gate == 0 -> return (@0x58c2e); soundq_stop_tick(a)
 *     (@0x58c30); *flag_11c3e8 = 1 (@0x58c3a). */
void soundq_play2(SoundQEnv *a);
#endif
