#ifndef EFFECTIMG_H
#define EFFECTIMG_H

/* Sistema de imágenes de EFECTOS (carril M5 "img/effects", B-M5.4).
 * Port 1:1 de la familia 0x66b80-0x66ea8 del ELF (makeEffect 0x66c64,
 * su loader 0x66be0, precarga 0x66ce8, set/get current 0x66d50/0x66d60,
 * release por tipo 0x66d70, freeAll 0x66e84, init 0x66b80). Trazado
 * insn-a-insn en docs/fase0_efectos_particulas.md §36.83 con dumps
 * /tmp/bf2/part_imgs2.asm, mkeff_init.asm y eff_init.asm.
 *
 * Globals del original (slots GOT, ancla ELF 0x79eb4 salvo 0x79448):
 *   pool   *(0x79d8c) -> .bss, 32 records de 0x2c B
 *   list   *(0x79d90) -> .bss, 32 punteros (el make con cuota llena
 *          desborda escribiendo list[32]: el port usa 33 entradas)
 *   count  *(0x79d94) -> &contador (el slot guarda un PUNTERO al
 *          contador; el port lo aplana a un campo)
 *   byte   *(0x79d98) -> flag byte a 0 en el init
 *   cur    *(0x79da0) -> contador "current" (set 0x66d50/get 0x66d60)
 *   ids    *(0x79d9c) -> tabla ids/tipo (8 s32 por tipo, stride 0x20)
 *   curids *(0x79448) -> tabla del set actual (41 s16 por fila, fila
 *          indexada por cur, stride 0x52)
 *   handles *(0x79a3c) -> 0x1303c4, 398 handles de textura
 *   free_mem *(0x79458) -> &g_nFreeMemory (release/freeAll la ponen a 0)
 * Formato de ruta (0x773ea): "res/img/effect/effect_%d.png"; alta via
 * createImage 0x60280, baja via destroy 0x6cc84 (hooks inyectables).
 *
 * Desviaciones documentadas: (1) stack canary de 0x66be0/0x66ce8
 * omitido (host); (2) sprintf sin acoto -> snprintf(0x40) con el
 * buffer memset-0x40 del binario (misma desviación ya documentada en
 * questbookui); (3) el binario deref list[i] sin guarda null y escribe
 * list[32] fuera de rango con la cuota llena — el port guarda null y
 * acota la escritura; (4) ids_per_tipo/current_ids NULL no ocurre en
 * el binario (slots .data), el port no las deref si son NULL. */

#include <stdint.h>

#define EFFECTIMG_POOL_OBJS   0x20   /* 32 records */
#define EFFECTIMG_REC_SIZE    0x2c
#define EFFECTIMG_LIST_SIZE   0x21   /* 32 + 1: el quirk de cuota escribe [32] */
#define EFFECTIMG_HANDLES     0x18e  /* 398 */
#define EFFECTIMG_IDS_PER_TIPO 8     /* stride 0x20 */
#define EFFECTIMG_CUR_ROW     41     /* 0x52 B de s16 por fila */

typedef struct EffectImgPool EffectImgPool;

struct EffectImgPool {
    uint8_t   recs[EFFECTIMG_POOL_OBJS][EFFECTIMG_REC_SIZE];
    uintptr_t list[EFFECTIMG_LIST_SIZE];
    int32_t   count;
    int32_t   current_count;                       /* 0x79da0 */
    uint8_t   flag_79d98;
    uint32_t  handles[EFFECTIMG_HANDLES];          /* 0x1303c4 */
    const int32_t *ids_per_tipo;                   /* *(0x79d9c) */
    const int16_t *current_ids;                    /* *(0x79448) */
    int32_t  *free_memory;                         /* *(0x79458) */
    int  (*create_image)(uint32_t *slot, const char *path); /* 0x60280 */
    void (*destroy_texture)(uint32_t tex);                  /* 0x6cc84 */
    int32_t (*get_weapon_index)(void);     /* 0x66d60 getWeaponEffectDataIndex */
    int32_t loadw_gwidx_ret;               /* retorno del hook en el golden */
    int32_t *screen_S;         /* *(0x79db0): memset 0x18 por initEffectObject
                                * 0x67ad0 (la misma S de screenfx, 6 ints) */
    void (*init_particle)(void); /* 0x67a5c initParticleEffectObject,
                                  * llamado al final de initEffectObject */

    /* registro para el golden */
    int create_count;
    int destroy_count;
    int last_create_id;
    uint32_t last_destroy_tex;
};

/* record del pool (layout del binario, cf. contract_combate §18.3):
 * +0 tipo (s32), +4 capa (u8), +5 mini-dirección (u8), +8 índice de
 * slot (-1 = libre), +0xc x, +0x10 y, +0x24 frame (-1 al crear),
 * +0x28 sexto argumento. */
#define EFFECTIMG_REC_TIPO   0x00
#define EFFECTIMG_REC_IDX    0x08
#define EFFECTIMG_REC_X      0x0c
#define EFFECTIMG_REC_Y      0x10
#define EFFECTIMG_REC_FRAME  0x24
#define EFFECTIMG_REC_A6     0x28

void effectimg_init(EffectImgPool *m);
int  effectimg_make(EffectImgPool *m, int32_t x, int32_t y, uint8_t capa,
                    uint8_t dir, int32_t tipo, int32_t a6);
void effectimg_preload_all(EffectImgPool *m);
void effectimg_set_current(EffectImgPool *m, int32_t v);
int32_t effectimg_get_current(EffectImgPool *m);
void effectimg_release_tipo(EffectImgPool *m, const uint8_t *rec);
void effectimg_free_all(EffectImgPool *m);

/* initEffectObject @0x67ad0 (0x80 B): init maestro de la escena de juego
 * (caller 1: 0x2273a). Zeroea handles[398], memset pool 32x0x2c a 0 y en
 * el MISMO loop rec[8] = -1 (str r7,[r1,#8] @0x67b0c con r7 = -1 por
 * rsbs @0x67afe) — igual que effectimg_init 0x66b80, make SI encuentra
 * slots tras el init maestro (A-V15). Lista de activos = 0 x32 (stm
 * r2!,{r6} @0x67b0e con r6 = 0 constante @0x67b04; los offsets solo
 * viven en la aritmetica de direcciones adds r1,r5,r3 @0x67b08), count
 * = 0, flag = 0, memset S 0x18 y bl initParticleEffectObject (hooks
 * screen_S / init_particle). */
void effectimg_init_master(EffectImgPool *m);

/* updateAllEffectObject @0x67060 (0xf8 B, caller 1: 0x55df0, epilogo de
 * updateGamePlaying): por activo i < count (count RELEIDO cada vuelta):
 * list[i] == 0 -> RETURN inmediato del bucle entero (quirk 0x6707a: NULL
 * aborta, no continua); frame = ++rec[0x24] (init -1: primer frame
 * cuenta 0); frame >= rec[0x28] -> freeEffectImage 0x66d70
 * (effectimg_release_tipo), rec[8] = -1, flag = 1. Despues, si flag:
 * flag = 0; seleccion DESCENDENTE por rec[8] sobre [0..count) (los
 * -1 inactivos se hunden); count = nº de lideres con rec[8] >= 0 (corte
 * en el primer negativo); seleccion ASCENDENTE por rec[8] sobre el
 * prefijo activo [0..count). Misma doble pasada que las particulas
 * (fase0_efectos_particulas.md §10.4). */
void effectimg_tick_all(EffectImgPool *m);

/* Familia por-arma (lazy load/free de las capas del arma activa):
 *
 * loadAttackEffectImages @0x66ebc (0xa4 B, caller 1: 0x5b41a): wi =
 * getWeaponEffectDataIndex 0x66d60; si wi < 0 return; para cada tipo
 * s16 de la fila wi de current_ids (stride 2, 41 entradas): tipo < 0
 * CORTA el barrido; para capa j = 0..7 del tipo: id < 0 pasa al
 * siguiente tipo; si handles[id] == 0 crea effect_%d.png (sprintf buf
 * memset 0x40 + createImage 0x60280). */
void effectimg_load_for_weapon(EffectImgPool *m);

/* freeEffectImagesByEffectType @0x66f60 (0xd8 B, caller 1:
 * freeAttackEffectImages 0x67050): copia las 8 capas del tipo a
 * marcas; si un rec ACTIVO tiene rec[0] == tipo -> RETURN SIN destruir
 * y SIN *0x79458 = 0 (0x6701c); si no: PRODUCTO CRUZADO (A-V18):
 * doble bucle anidado a (exterior, 0x66fd8/fe0) x b (interior,
 * 0x66fb2-fd6) — marcas[a] = -1 si ids[activo*8+a] == ids[tipo*8+b]
 * para cualquier b del prefijo no-negativo (blt 0x66fb6 aborta el
 * scan b); destruye las no marcadas (GL_DestroyTexture 0x6cc84) y
 * *0x79458 = 0. */
void effectimg_release_weapon_tipo(EffectImgPool *m, int32_t tipo);

/* freeAttackEffectImages @0x67038 (0x28 B, callers 2: 0x5b3ec/0x5b404):
 * para cada tipo s16 de la fila wi de current_ids: tipo < 0 -> return;
 * si no freeEffectImagesByEffectType(tipo). */
void effectimg_free_for_weapon(EffectImgPool *m, int32_t wi);

#endif
