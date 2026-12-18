/* paperdoll.h — render offline del paperdoll, replicando la cadena del motor:
 *
 *   drawUnit @0x6c83c
 *     -> getSetNameDefineIdx @0x6c258 : block = animDataDefine[entry][STATE*4+dir]
 *                                       record = block[counter % len(block)]
 *     -> record SetName de 11 B: [helmet, head, body, sword, shield, armor,
 *        righthand, lefthand, boots, etclayer, zorder_config]
 *     -> drawNormalSizeUnit @0x54d50:
 *          body no visible -> unidad entera sin dibujar
 *          slot con frame >= realCount[slot][imgID] -> no se dibuja
 *          pos = ancla del body en el record + offset propio del record de la parte
 *
 * Convenciones de assets (strings @0x868e3..0x86cd6, loadMy* @0x69xxx):
 *   lefthand id<14 -> righthandImage; etclayer id<14 -> bootsImage (capa trasera).
 *   El DefineData es SIEMPRE el propio del slot.
 */
#ifndef PAPERDOLL_H
#define PAPERDOLL_H

#include "datfile.h"
#include "atlas.h"
#include "raster.h"

#define SLOT_HELMET    0
#define SLOT_HEAD      1
#define SLOT_BODY      2
#define SLOT_SWORD     3
#define SLOT_SHIELD    4
#define SLOT_ARMOR     5
#define SLOT_RIGHTHAND 6
#define SLOT_LEFTHAND  7
#define SLOT_BOOTS     8
#define SLOT_ETCLAYER  9
#define NUM_SLOTS      10

enum { STATE_IDLE = 0, STATE_WALK = 1, STATE_ATTACK = 2, STATE_DEATH = 4 };

typedef struct {
    Define *setname;          /* setNameDefine.dat */
    AnimData *anim;           /* animDataDefine.dat */
    int entry;                /* entrada de setname/anim (charIdx/hero) */
    int part_id[NUM_SLOTS];   /* id de traje resuelto (setUnitImageNumber) */
    int file_id[NUM_SLOTS];   /* fileId real = pairs[traje].fileId */
    int variant[NUM_SLOTS];   /* variante de paleta; 255/0xffff -> -1 (plana) */
    Define *defines[NUM_SLOTS];
    Atlas *atlases[NUM_SLOTS];/* puede ser NULL si la imagen no carga */
    int atlas_id[NUM_SLOTS];  /* id de imagen usado (para nombres de fichero) */
} Paperdoll;

/* Rutas: <assets>/specialSave/<slot>DefineData.dat y
 * <assets>/<imgslot>Image/<imgslot>Image_<id>.png + <imgslot>Data/<imgslot>Data_<id>.dat */
Paperdoll *paperdoll_load(const char *assets_root, const int part_id[NUM_SLOTS], int entry);

/* setUnitImageNumber @0x69290: charIdx -> setname -> setPartyDefine[arch] ->
 * busqueda (orig, variante) en la tabla de pares del slot -> id de traje.
 * Devuelve 0 si ok. variant_sel[10] = charImageDefine[charIdx].u16[1..10]. */
int paperdoll_arch(int charIdx);
void paperdoll_resolve_parts(int charIdx, int out_part_id[NUM_SLOTS]);

/* checkMonsterCostumeStatus @0x68d1c: kind = u16 @CHAR_DATA[charIdx*0x1a];
 * 1 iff kind <= 10 y (1 << kind) & 0x7bf (kind 2 exento). */
int paperdoll_monster_costume(int charIdx);

/* setUnitImageNumber @0x69290 completo sobre el unit struct: escribe
 * u[4..5] = arch y u[6..0x10] = trajes resueltos por slot (-1 oculto). */
void paperdoll_set_unit_image_number(unsigned char *u);

const char *paperdoll_slot_name(int slot);
void paperdoll_free(Paperdoll *p);

/* Renderiza un frame (indice dentro del bloque del estado) en canvas con origen (ox,oy).
 * Devuelve el numero de sprites dibujados. -1 si la unidad entera no se dibuja. */
int paperdoll_draw_frame(const Paperdoll *p, int state, int dir, int frame,
                         Canvas *canvas, int ox, int oy);

/* drawNormalSizeUnit @0x44d50 con mode = (s8)u[0xc9] y color = u[0xcc]
 * (u-BM5.49: los 14 call sites de drawUnitImg @0x60730 pasan esos campos).
 * modos 4/5/6 -> canvas_blit_tinted (u-BM5.48: GRP_SetColor + draw EX,
 * MODULATE + GL_SRC_ALPHA/GL_ONE). Resto de modos sin tinte: blit normal
 * (mismo camino que paperdoll_draw_frame). */
int paperdoll_draw_frame_tinted(const Paperdoll *p, int state, int dir, int frame,
                                Canvas *canvas, int ox, int oy,
                                int mode, const int tint[4]);

/* Variante escalada (drawScalingUnit @0x554b8, usada por drawUnit solo con
 * modo 1/2/9): posiciones y sprites con factor 1 + escala/10, ancla top-left.
 * El tamano del sprite usa escala 10 en modos 1/2 y la escala dada en modo 9
 * (drawUnitImg @0x70730). -1 si el modo no es 1/2/9. */
int paperdoll_draw_frame_scaling(const Paperdoll *p, int state, int dir, int frame,
                                 Canvas *canvas, int ox, int oy, int mode, int scale);

/* Numero de frames del bloque (state, dir). */
int paperdoll_block_frames(const Paperdoll *p, int state, int dir);

/* getMiniDirectionOld @0x70d20: direccion del unit (0-7) -> mini-direccion
 * (0-3, indice del bloque de anim). Tabla en ELF 0x778f4 = [1,2,2,2,3].
 * NO hay flip: las diagonales reusan los bloques frontal/trasero. */
int paperdoll_mini_dir(int unit_dir);

/* getArrayDataLength @0x55d30: bytes hasta el primer 0xff con tope cap
 * (cap si no hay terminador; cap si cap <= 0). */
int paperdoll_array_data_length(const unsigned char *buf, int cap);

/* calcScaledSize @0x4fa5c: (int)(size * (1.0f + scale * 0.1f)), con
 * aritmetica float32 paso a paso (soft-float del binario). */
int paperdoll_calc_scaled_size(int size, int scale);

/* getSetNameDefineIdx @0x6c258 (case -1 por unit[0x96]): bloque 0-19 con la
 * cadena de fallbacks exacta del binario. Para skills (0xb/0xc) devuelve el
 * bloque 16+dir; el frame sale de paperdoll_hero_skill_frame. */
int paperdoll_state_block_full(const Paperdoll *p, int state, int dir, int is_hero);

/* getHeroSkillMotionAnimNumber @0x68d68: frame dentro del bloque 16+dir para
 * (skill < 0x3f, counter < 0x23); -1 = motion terminado (record 0). */
int paperdoll_hero_skill_frame(int skill, int counter);

/* file id del atlas de la espada (swordImage_N) para el id de item u[0xa]
 * (pairs del ELF; -1 fuera de tabla). */
int paperdoll_sword_file_id(int sword_id);

/* ---- u556: loadMy<Slot> @ELF 0x59120..0x592a2 (contract_paperdoll
 * §3.1) — carga de los 11 slots del heroe. Plantilla idéntica en las
 * 11 (verificada insn a insn con capstone): id = unit[off] con signo
 * (ldrb+sx / ldrsh) y si id >= 0 bl checkAndCreate<Slot>(id) — el r0
 * del bl es el ID, no el puntero de unidad (OJO de §3.1 verificado
 * @0x58f70..0x58f7b). Los checkAndCreate* (§5, u148) son hooks. */
typedef struct PaperdollLoadEnv {
    void (*check_create_helmet)(int id);     /* 0x4357c */
    void (*check_create_head)(int id);       /* 0x43778 */
    void (*check_create_body)(int id);       /* 0x43978 */
    void (*check_create_sword)(int id);      /* 0x43b78 */
    void (*check_create_shield)(int id);     /* 0x43d94 */
    void (*check_create_armor)(int id);      /* 0x43fdc */
    void (*check_create_righthand)(int id);  /* 0x441f4 */
    void (*check_create_lefthand)(int id);   /* 0x44410 */
    void (*check_create_boots)(int id);      /* 0x44658 */
    void (*check_create_etclayer)(int id);   /* 0x44874 */
    void (*check_create_setanim)(int id);    /* 0x44a9c (set/anim) */

    /* registro para golden (en orden de llamada) */
    int cc_count;                            /* hooks invocados */
    int last_slot;                           /* 0..10 (orden de arriba) */
    int last_id;
} PaperdollLoadEnv;

void paperdoll_load_my_helmet(const unsigned char *unit,
                              PaperdollLoadEnv *env);   /* 0x58f70 */
void paperdoll_load_my_head(const unsigned char *unit,
                            PaperdollLoadEnv *env);     /* 0x58fc8 */
void paperdoll_load_my_body(const unsigned char *unit,
                            PaperdollLoadEnv *env);     /* 0x59020 */
void paperdoll_load_my_sword(const unsigned char *unit,
                             PaperdollLoadEnv *env);    /* 0x59074 */
void paperdoll_load_my_shield(const unsigned char *unit,
                              PaperdollLoadEnv *env);   /* 0x590c8 */
void paperdoll_load_my_anim(const unsigned char *unit,
                            PaperdollLoadEnv *env);     /* 0x59120 */
void paperdoll_load_my_armor(const unsigned char *unit,
                             PaperdollLoadEnv *env);    /* 0x59130 */
void paperdoll_load_my_righthand(const unsigned char *unit,
                                 PaperdollLoadEnv *env);/* 0x59184 */
void paperdoll_load_my_lefthand(const unsigned char *unit,
                                PaperdollLoadEnv *env); /* 0x591d8 */
void paperdoll_load_my_boots(const unsigned char *unit,
                             PaperdollLoadEnv *env);    /* 0x5922c */
void paperdoll_load_my_etclayer(const unsigned char *unit,
                                PaperdollLoadEnv *env); /* 0x59280 */

/* ---- u557: checkAndFree<Slot> @ELF 0x43730..0x44d58 (contract_paperdoll
 * §6) — liberación de la caché de imágenes por slot. Plantilla común
 * verificada insn a insn con capstone en las 11: rec = T[id]; if (!rec)
 * return; por i<N: si tex[i] (rec+4+i*4) != 0 -> GL_DestroyTexture
 * (0x6cc84) y tex[i]=0; MC_knlFree (0x6bfc4) y T[id]=0. Los 10 slots con
 * texturas devuelven el id (push/pop {r0,r1,r2} restaura r0); set/anim
 * (0x44d30, sin texturas) devuelve el rec viejo en r0 (pop {r3,r4,r5,pc}
 * no toca r0); los callers lo ignoran mayormente. Tablas de caché §1.2:
 * helmet 0x10f82c, head 0x10f750, body 0x10f4a0, sword 0x10f3ac, shield
 * 0x10f2f0, armor 0x10f1a4, righthand 0x10f0a8, lefthand 0x10efe8, boots
 * 0x10ef30, etclayer 0x10ee80, set/anim 0x10f8cc. N verificados: helmet
 * 0xc, head 0x24, body 0x52, sword 0x48, shield 0x30, armor 0x15,
 * righthand 0x32, lefthand 0x32, boots 0x46, etclayer 0x46. */
typedef struct PaperdollFreeEnv {
    void **helmet_cache;     /* T = *(GOT) array de punteros, idx = id */
    void **head_cache;
    void **body_cache;
    void **sword_cache;
    void **shield_cache;
    void **armor_cache;
    void **righthand_cache;
    void **lefthand_cache;
    void **boots_cache;
    void **etclayer_cache;
    void **setanim_cache;

    void (*destroy_texture)(void *tex);   /* GL_DestroyTexture 0x6cc84 */
    void (*knl_free)(void *p);            /* MC_knlFree 0x6bfc4 */

    /* registro para golden (en orden de llamada) */
    int tex_destroyed;                       /* texturas destruidas */
    int last_slot;                           /* 0..10 (orden de arriba) */
    int last_id;
} PaperdollFreeEnv;

int paperdoll_check_and_free_helmet(int id, PaperdollFreeEnv *env);  /* 0x43730 */
int paperdoll_check_and_free_head(int id, PaperdollFreeEnv *env);    /* 0x43930 */
int paperdoll_check_and_free_body(int id, PaperdollFreeEnv *env);    /* 0x43b30 */
int paperdoll_check_and_free_sword(int id, PaperdollFreeEnv *env);   /* 0x43d4c */
int paperdoll_check_and_free_shield(int id, PaperdollFreeEnv *env);  /* 0x43f94 */
int paperdoll_check_and_free_armor(int id, PaperdollFreeEnv *env);   /* 0x441ac */
int paperdoll_check_and_free_righthand(int id, PaperdollFreeEnv *env); /* 0x443c8 */
int paperdoll_check_and_free_lefthand(int id, PaperdollFreeEnv *env);  /* 0x44610 */
int paperdoll_check_and_free_boots(int id, PaperdollFreeEnv *env);     /* 0x4482c */
int paperdoll_check_and_free_etclayer(int id, PaperdollFreeEnv *env);  /* 0x44a54 */
int paperdoll_check_and_free_setanim(int id, PaperdollFreeEnv *env);   /* 0x44d30 */

/* ---- u558: freeMy<Slot> @ELF 0x58f28..0x59804 (contract_paperdoll
 * §3.2) — libera el asset del slot si ninguna otra unidad del pool usa
 * el mismo id. Plantilla común verificada insn a insn (freeMyHelmet
 * 0x58f28..0x58f6b, freeMyBody 0x58fd8..0x5901b): id = unit[off] con
 * signo (s8 bmi / s16 ldrsh+blt); si id < 0 return; bucle sobre el pool
 * (base *(GOT 0x8935c), stride 0xe1+0xff = 0x1e0, cota 0x96<<7 = 0x4b00):
 * skip si (s8)pool[0] == (s8)unit[0]; si otra unidad (byte 0 distinto)
 * tiene el mismo id (s8/s16 en off) -> salta el free (goto 1:1);
 * si nadie más lo usa -> checkAndFree<Slot>(id); siempre unit[off] = -1
 * (strb 0xff en u8; strh 0xffff en s16). QUIRK 1:1 (contract §3.2): el
 * refcount sólo cuenta unidades con byte +0x00 DISTINTO. */
typedef struct PaperdollFreeMyEnv {
    const unsigned char *pool;   /* base del pool de unidades (GOT 0x8935c) */
    PaperdollFreeEnv *free_env;  /* para checkAndFree<Slot> */
} PaperdollFreeMyEnv;

void paperdoll_free_my_helmet(unsigned char *unit,
                              PaperdollFreeMyEnv *env);   /* 0x58f28 */
void paperdoll_free_my_head(unsigned char *unit,
                            PaperdollFreeMyEnv *env);     /* 0x58f80 */
void paperdoll_free_my_body(unsigned char *unit,
                            PaperdollFreeMyEnv *env);     /* 0x58fd8 */
void paperdoll_free_my_sword(unsigned char *unit,
                             PaperdollFreeMyEnv *env);    /* 0x59030 */
void paperdoll_free_my_shield(unsigned char *unit,
                              PaperdollFreeMyEnv *env);   /* 0x59084 */
void paperdoll_free_my_anim(unsigned char *unit,
                            PaperdollFreeMyEnv *env);     /* 0x590d8 */
void paperdoll_free_my_armor(unsigned char *unit,
                             PaperdollFreeMyEnv *env);    /* 0x59140 */
void paperdoll_free_my_righthand(unsigned char *unit,
                                 PaperdollFreeMyEnv *env);/* 0x59194 */
void paperdoll_free_my_lefthand(unsigned char *unit,
                                PaperdollFreeMyEnv *env); /* 0x591e8 */
void paperdoll_free_my_boots(unsigned char *unit,
                             PaperdollFreeMyEnv *env);    /* 0x5923c */
void paperdoll_free_my_etclayer(unsigned char *unit,
                                PaperdollFreeMyEnv *env); /* 0x59780 */

/* ---- u559: returnUnitToPool @ELF 0x46d64..0x46db8 (contract_unidades,
 * fila 0x46d64 de SUBSISTEMAS) — devuelve la unidad al pool: cadena de
 * 11 freeMy<Slot> (orden verificado insn a insn: head 0x58f80, body
 * 0x58fd8, helmet 0x58f28, sword 0x59030, shield 0x59084, armor 0x59140,
 * righthand 0x59194, lefthand 0x591e8, boots 0x5923c, etclayer 0x59780,
 * anim 0x590d8) + clearMyField 0x58cd8 (hook, ENTENDIDO contract_map
 * §7.14 u209, sin port propio) + *g_nFreeMemory (0x10670c via GOT) = 0. */
typedef struct PaperdollReturnPoolEnv {
    PaperdollFreeMyEnv free_my;   /* pool + free_env de los freeMy */
    void (*clear_my_field)(unsigned char *unit);   /* 0x58cd8 */
    int *n_free_memory;           /* g_nFreeMemory 0x10670c */
} PaperdollReturnPoolEnv;

void paperdoll_return_unit_to_pool(unsigned char *unit,
                                   PaperdollReturnPoolEnv *env); /* 0x46d64 */

/* ---- u560: clearMyField @ELF 0x58cd8..0x58d1a (contract_map §7.14
 * u209) — reset de los campos "my field" del unit, verificado insn a
 * insn: unit[0x96]=4 (estado); unit[0x98]=0xff; strh 0 @0xa0; strh -1
 * @0xa2; 8 bytes a 0 @0xc0..0xc7; unit[0xc8]=0xff; strh -1 @0x2;
 * unit[0xd8]=0; handle s32 @0x1dc (word 0xee<<1): si >= 0 ->
 * freeParticleObjectUsingIndex 0x67c10 (hook) y handle = -1. */
typedef struct PaperdollClearFieldEnv {
    void (*free_particle)(int handle);   /* freeParticleObjectUsingIndex 0x67c10 */
} PaperdollClearFieldEnv;

void paperdoll_clear_my_field(unsigned char *unit,
                              PaperdollClearFieldEnv *env); /* 0x58cd8 */

/* ---- u561: getters de costume @ELF 0x5991c..0x599ba (contract_paperdoll
 * §4) — 6 funciones verificadas insn a insn con capstone. getCostumeImgNo
 * 0x5991c: id < 0 -> 0 (cmp/blt @0x59920); si no (s8)tabla[id*0x1a + 4]
 * (muls 0x1a @0x59926, ldrb #4 @0x5992e, tabla = *(GOT 0x795f0) = 0xe7bc2,
 * literal crudo @0x59938 = 0x1fcc4 + 0x5992c). getBodyCostumeImgIdx
 * 0x5993c: 172 pares (s16,s16) stride 4 en *(GOT 0x798f4) = 0x7c912
 * (literal @0x59974 = 0x1ffac + 0x59948), cota 0xac iteraciones
 * (0x2b0/4, lsls #2 @0x59948); (entry0==a && entry1==b) -> idx, si no
 * -1 (literal crudo @0x59978 = 0x0000ffff, sxth @0x59970). Los 4 folds
 * 0x5997c/0x5998c/0x5999c/0x599ac: id <= 0xe -> (s8)id; si no
 * (s8)(u8)(id - K) con K = 0x14/0x23/0x25/0x27 (subs + (u8)
 * lsls24/lsrs24 + (s8) lsls24/asrs24). OJO errata de §4: el gate del
 * fold es SIGNED (ble @0x5997e), no "(unsigned) id > 0xe". */
typedef struct PaperdollCostumeEnv {
    const unsigned char *costume_table;  /* *(GOT 0x795f0) = 0xe7bc2, stride 0x1a */
    const unsigned char *body_pairs;     /* *(GOT 0x798f4) = 0x7c912, 172 pares s16 */
} PaperdollCostumeEnv;

int paperdoll_get_costume_img_no(int id, const PaperdollCostumeEnv *env); /* 0x5991c */
int paperdoll_get_body_costume_img_idx(int a, int b,
                                       const PaperdollCostumeEnv *env);   /* 0x5993c */
int paperdoll_get_righthand_costume_img_no(int id);                       /* 0x5997c */
int paperdoll_get_lefthand_costume_img_no(int id);                        /* 0x5998c */
int paperdoll_get_boots_costume_img_no(int id);                           /* 0x5999c */
int paperdoll_get_etclayer_costume_img_no(int id);                        /* 0x599ac */

/* ---- u564: setHeroCharSetNumber @ELF 0x46cf4..0x46d51 (contract_paperdoll
 * §7) — construye 15 records de 8 B en el buffer global 0x11c4f2 (GOT
 * 0x79974), verificado insn a insn con capstone. GOTs: out 0x79974 ->
 * 0x11c4f2; heroes_tbl 0x79978 -> 0x7d101 (15 x s8, ldrsb); cidef
 * 0x7997c -> 0x7a00c (stride 0x16); tabla body 0x79980 -> 0x7b8f8
 * (stride 0x14). Por heroe i en [0,15) (cmp #0xf / bne @0x46d4c):
 * cs = (s8)heroes_tbl[i] (ldrsb @0x46d12); c = cidef + 0x16*cs (muls
 * @0x46d18); out[i].s16[+0] = (s16)u16 en cidef+0x16*cs+0 (ldrh @0x46d1a,
 * strh @0x46d20); setname = (s16)ese u16 (lsls/asrs 0x10 @0x46d22);
 * arg0 = (s16)*(u16*)(0x7b8f8 + 0x14*setname + 4) (ldrsh @0x46d2c) —
 * ERRATA de §7: el 1er arg de getBodyCostumeImgIdx sale de la tabla
 * 0x14 indexada por cidef[cs].u16[+0], NO de cidef[cs].s16[+4];
 * arg1 = (s8)cidef[cs].u8[+6] (ldrb + lsls24/asrs24 @0x46d2e);
 * out[i].s16[+4] = idx = getBodyCostumeImgIdx(arg0, arg1) (bl 0x5993c,
 * strh @0x46d3a); out[i].u8[+2] = byte bajo de *(u16*)(0x7b8f8 +
 * 0x14*idx + 2) (ldrh @0x46d40, strb @0x46d42); out += 8 @0x46d46. */
typedef struct PaperdollCharSetEnv {
    unsigned char *out;                   /* buffer 15 x 8 B, 0x11c4f2 (GOT 0x79974) */
    const unsigned char *heroes_tbl;      /* 15 x s8, 0x7d101 (GOT 0x79978) */
    const unsigned char *char_image_define; /* stride 0x16, 0x7a00c (GOT 0x7997c) */
    const unsigned char *body_table;      /* stride 0x14, 0x7b8f8 (GOT 0x79980) */
    const PaperdollCostumeEnv *costume;   /* para getBodyCostumeImgIdx 0x5993c */
} PaperdollCharSetEnv;

void paperdoll_set_hero_char_set_number(const PaperdollCharSetEnv *env); /* 0x46cf4 */

/* ---- u562: change<Slot> @ELF 0x597c4..0x5991a (contract_paperdoll §2)
 * — 11 funciones verificadas insn a insn con capstone, plantilla común
 * change<Slot>(unit, newId): (1) si el id actual del slot != -1 ->
 * freeMy<Slot>(unit); (2) unit[off] = newId (strb u8 / strh s16, byte
 * bajo del argumento); (3) gate del load:
 *   - s8 (shield/sword/helmet/head) y s16 (body/setanim): newId != -1
 *     exacto (adds #1 / beq);
 *   - u8 (armor/righthand/lefthand/boots/etclayer): free con gate
 *     UNSIGNED id <= 0x7f (cmp #0x7f / bhi) y load con gate SIGNED
 *     newId >= 0 (cmp #0 / blt) — un newId -2 NO carga en estos slots
 *     (a diferencia de los s8/s16, que cargarían).
 * freeMy (u558) y loadMy (u556) ya porteados: change* los encadena. */
typedef struct PaperdollChangeEnv {
    PaperdollFreeMyEnv free_my;   /* para freeMy<Slot> */
    PaperdollLoadEnv *load;       /* para loadMy<Slot> */
} PaperdollChangeEnv;

void paperdoll_change_shield(unsigned char *unit, int new_id,
                             PaperdollChangeEnv *env);    /* 0x597c4 */
void paperdoll_change_body(unsigned char *unit, int new_id,
                           PaperdollChangeEnv *env);      /* 0x597e4 */
void paperdoll_change_setanim(unsigned char *unit, int new_id,
                              PaperdollChangeEnv *env);   /* 0x59804 */
void paperdoll_change_sword(unsigned char *unit, int new_id,
                            PaperdollChangeEnv *env);     /* 0x59824 */
void paperdoll_change_helmet(unsigned char *unit, int new_id,
                             PaperdollChangeEnv *env);    /* 0x59844 */
void paperdoll_change_head(unsigned char *unit, int new_id,
                           PaperdollChangeEnv *env);      /* 0x59864 */
void paperdoll_change_armor(unsigned char *unit, int new_id,
                            PaperdollChangeEnv *env);     /* 0x59884 */
void paperdoll_change_righthand(unsigned char *unit, int new_id,
                                PaperdollChangeEnv *env); /* 0x598a2 */
void paperdoll_change_lefthand(unsigned char *unit, int new_id,
                               PaperdollChangeEnv *env);  /* 0x598c0 */
void paperdoll_change_boots(unsigned char *unit, int new_id,
                            PaperdollChangeEnv *env);     /* 0x598de */
void paperdoll_change_etclayer(unsigned char *unit, int new_id,
                               PaperdollChangeEnv *env);  /* 0x598fc */

/* ---- u565: getCharSetType @ELF 0x5b19c (contract_paperdoll §7; el
 * contrato dice 0x4b19c — errata, el ELF real es 0x5b19c = G 0x6b19c) —
 * selector de tipo de conjunto de personaje según armas y estado.
 * Verificado insn a insn con capstone: GOT base 0x79eb4 (literal 0x1ed0c
 * @0x5b324 + PC 0x5b1a8). Lecturas: weapon_r = (s16)*(weapon_tbl+0x13e)
 * (literal -0x8f4 @0x5b328 -> GOT 0x795c0), weapon_l = (s16)*(weapon_tbl+
 * 0x1a8) (literal -0xbd4 @0x5b32c -> GOT 0x792e0 es tbl9 en realidad;
 * ver trazado), sa/sb = (s8)tbl9[weapon_id*9] si id >= 0 sino -1, estado =
 * *(u8*)*(GOT 0x794a4), sel = *(GOT 0x79978) = 0x7d101 (15 bytes).
 * Las llamadas a 0x638c0 validan/mapean el estilo (u8 > 9 -> -1, sino
 * tabla de mapeo). El árbol de decisión selecciona sel[k] según (sa, sb,
 * estado) y devuelve (s8)sel[k]; default -1. */
typedef struct PaperdollCharSetTypeEnv {
    const unsigned char *weapon_tbl;  /* *(GOT 0x795c0) -> weapon data */
    const unsigned char *item_tbl;    /* tbl9 *(GOT 0x792e0), stride 9 */
    const unsigned char *estado_ptr;  /* *(GOT 0x794a4) -> byte estado */
    const unsigned char *sel_table;   /* *(GOT 0x79978) = 0x7d101, 15 B */
    int (*map_style)(int id);         /* 0x638c0: valida/mapea estilo */
} PaperdollCharSetTypeEnv;

int paperdoll_get_char_set_type(PaperdollCharSetTypeEnv *env); /* 0x5b19c */

/* ---- u565: drawShadow @ELF 0x46f3c..0x4706b (contract_paperdoll §7) —
 * dibuja la sombra de una unidad. Verificado insn a insn con capstone:
 * GOT base 0x79eb4 (literal 0x32f68 @0x4706c + PC 0x46f4c). Gates: unit
 * != 0; *(*(GOT 0x793d0)) != 3; no (== 2 y (s8)*(*(GOT 0x79374)) == 0);
 * isThisPortalUnit(unit) == 0 (hook 0x5b804); (s16)unit[+2] != 0x81 y
 * != 0x4a. Escala: si (s16)unit[+0xa6] == 1 -> t = getEnemyType(unit)
 * (hook 0x5b44c): t==4 -> 5; t==2 -> si (s8)unit[+0x96] == 4 RETURN sino
 * 5; t==1 -> 5; resto -> 0. Rama unit[+0x82] == 0: si (s8)unit[+0xc9] == 3
 * GRP_SetAlpha(100) (hook 0x69230); GRP_SetColor(0) (hook 0x69228);
 * GRP_SetScale(scale) (hook 0x69240); img = **(GOT 0x7998c); GRP_DrawImageEX
 * (img, x, y, 4, 1, 1, 1) (hook 0x69736). Rama unit[+0x82] != 0:
 * r = ((s8)unit[0] + *(*(GOT 0x79250))) % 20 (idivmod hook 0x6ea94);
 * alpha = r <= 9 ? r*10+100 : 300-r*10; GRP_SetAlpha(alpha); idx3 =
 * (u8)(unit[+0x82]-2) <= 2 ? tabla3b[idx] (0x77856 = {1,2,3}) : 0;
 * img = *(*(GOT 0x79990) + idx3*4); GRP_DrawImageEX(img, x, y-5, 4, 0, 1, 1).
 * Caller: drawUnit. */
typedef struct PaperdollShadowEnv {
    const unsigned char *unit;          /* unit record */
    int x, y;                           /* posición */
    unsigned int *game_state;           /* *(GOT 0x793d0) -> u32 estado */
    unsigned char *state2_ptr;          /* *(GOT 0x79374) -> byte */
    void **shadow_img_base;             /* *(GOT 0x7998c) -> void** img */
    void **shadow_img_table;            /* *(GOT 0x79990) -> void*[] */
    unsigned int *counter_ptr;          /* *(GOT 0x79250) -> u32 counter */
    const signed char *table3b;         /* 0x77856 = {1,2,3} */
    int (*is_portal)(const unsigned char *u);   /* isThisPortalUnit 0x5b804 */
    int (*enemy_type)(const unsigned char *u);  /* getEnemyType 0x5b44c */
    void (*set_alpha)(int a);           /* GRP_SetAlpha 0x69230 */
    void (*set_color)(int c);           /* GRP_SetColor 0x69228 */
    void (*set_scale)(int s);           /* GRP_SetScale 0x69240 */
    void (*draw_image_ex)(void *img, int x, int y, int r3, int sp0, int sp4);
                                        /* GRP_DrawImageEX 0x69736 (6 args) */
    int (*idivmod)(int num, int den, int *rem); /* __aeabi_idivmod 0x6ea94 */
} PaperdollShadowEnv;

void paperdoll_draw_shadow(PaperdollShadowEnv *env); /* 0x46f3c */

#endif
