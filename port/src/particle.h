/* particle.h — familia de vida de particulas, unidad B-M5.1 (carril M5
 * BRAVO; docs/fase0_efectos_particulas.md §17-§18, U-F0.15/U-F0.16).
 *
 * Port 1:1 de 6 funciones FALTANTE (ASM Thumb re-verificado insn a insn
 * con tools/fase0_dis.py en esta unidad; Ghidra = ELF + 0x10000):
 *
 *   initParticleEffectObject     @0x67a5c (0x74 B, dynsym 0x67a5d)
 *   createParticleObject         @0x67b50 (0xc0 B, dynsym 0x67b51)
 *   freeParticleObjectUsingIndex @0x67c10 (0x18 B, dynsym 0x67c11)
 *   releaseAllParticleObjects    @0x67c28 (0x54 B, dynsym 0x67c29)
 *   loadAllParticleImages        @0x67c7c (0x64 B, dynsym 0x67c7d)
 *   freeAllParticleImages        @0x67ce0 (0x34 B, dynsym 0x67ce1)
 *
 * updateAllParticleObject (dispatcher 18 casos, jt 0x67d5c) y el draw
 * (§15.3) quedan para B-M5.2; esta unidad es el pool + alta/baja/reset
 * + imagenes.
 *
 * B-M5.2 añade updateAllParticleObject @0x67d14 (0x1060 B, dynsym
 * 0x67d15) — dispatcher de 18 casos por container[0x00] (jt cruda
 * 0x67d5c verificada byte a byte), gate por caso sobre (s8)sub[0x00]
 * (estado escrito por create: 1 o 2 segun (1<<def[4])&0x1e80), fase
 * final de Z-orden por dirty flag (m_bCallSortParticleEffect).
 *
 * Globals del original (dynsym de datos, .bss contigua en este orden):
 *   0x1269ac  m_cParticleEffectImage[37] (148 B) imagenes
 *   0x126a40  m_bCallSortParticleEffect (u8)
 *   0x126a44  m_nCurrentParticleObjectCount (s32)
 *   0x126a48  m_pstParticle[24] (96 B) lista de activos (punteros)
 *   0x126aa8  m_stParticleObject (39168 B = 24 x 0x660) pool
 *   0x7eee0   g_anParticleData (560 B = 20 x 7 u32, .data) defs por tipo
 *   GOT 0x79458  g_nFreeMemory (u32; freeAllParticleImages la pone a 0)
 *
 * Quirks 1:1 del binario (todos verificados en el ASM de esta unidad):
 *   1. createParticleObject: la cuota de 24 se comprueba DESPUES del
 *      alta (@0x67ba4-6 bgt tras el str en la lista y el count++): si
 *      old+1 > 0x18 la funcion devuelve -1 pero la particula queda
 *      dada de alta. Igual que createEffectObject.
 *   2. createParticleObject: los n=fila[5] bytes de clase se escriben
 *      en obj - 8 + k*0x28 (@0x67be6-bea) — desfasados un sub: el byte
 *      k aterriza en sub[k-1][0] del draw (subs = obj+0x20+j*0x28) y el
 *      k=0 del objeto 0 cae en la .bss ANTERIOR al pool, que es
 *      m_pstParticle: 0x126aa8-8 = 0x126aa0 = m_pstParticle[22] (byte
 *      bajo). El port lo reproduce escribiendo a traves de la frontera
 *      pst_list/pool (contiguas, como en .bss).
 *   3. freeParticleObjectUsingIndex SIN guardas: obj = pool +
 *      idx*0x660; byte [obj+0x18] = 1. El port acota la escritura al
 *      pool (desviacion documentada: el OOB del original con idx
 *      salvaje es UB en C; el golden no ejercita idx fuera de rango).
 *   4. loadAllParticleImages usa sprintf SIN limite a un buffer de
 *      0x40 con canary de stack (@0x67cc4); el port usa snprintf a
 *      0x40 y omite el canary (desviacion de seguridad documentada).
 *   5. Clase de sub: clase = (fila[4] <= 0xc && ((1 << fila[4]) &
 *      0x1e80)) ? 1 : 2 (@0x67bca-dc; 0x1e80 = bits 7..12, compare
 *      unsigned bhi).
 *
 * Hooks: si create_image/destroy_texture son NULL la carga/liberacion
 * de esa imagen se salta (las funciones de imagen no existen en el
 * port de consola). g_nFreeMemory es inyectable (free_memory).
 */
#ifndef PARTICLE_H
#define PARTICLE_H

#include <stdint.h>

#define PARTICLE_POOL_OBJS   24
#define PARTICLE_OBJ_SIZE    0x660u
#define PARTICLE_IMG_COUNT   37
#define PARTICLE_DATA_ROWS   20
#define PARTICLE_DATA_WORDS  (PARTICLE_DATA_ROWS * 7)

/* layout del sub-registro (stride 0x28 desde container+0x20), verificado
 * insn a insn en B-M5.2 contra 0x67d14..0x68d74: */
#define PARTICLE_SUB_SIZE    0x28u
#define PARTICLE_SUBS_OFF    0x20u
/*   sub+0x00 (s8) estado (gate de cada caso; el draw solo pinta ==3)
 *   sub+0x04 / +0x08   x / y
 *   sub+0x0c / +0x10   destino x / y
 *   sub+0x14           velocidad (persecucion) o desvio (drift)
 *   sub+0x18 (u8)      gate de deriva (0 = deriva en frames pares)
 *   sub+0x1c           indice de imagen (m_cParticleEffectImage[i])
 *   sub+0x20           timer
 *   sub+0x24           vida
 * container: [0x00] tipo (indice de la jt), [0x04] fila de
 * g_anParticleData, [0x0c] clave de orden (Z), [0x10]/[0x14] origen
 * (x/y), [0x18] kill-request, [0x19] arg6 (ciclo), [0x1c] n. de subs. */

/* tablas de direcciones de oleada (dynsym de datos, .data):
 *   m_anDiagonalDirection 0x7EEC0 (4 x 8 B) — casos 1-4 y 13/15/16
 *   m_anFanShapeDirection 0x7EEA8 (3 x 8 B) — casos 14/17
 * Valores estaticos del ELF; inyectables para el golden. */
extern const uint32_t particle_diagonal_direction_default[8];
extern const uint32_t particle_fan_shape_direction_default[6];

typedef struct ParticlePool ParticlePool;

struct ParticlePool {
    /* pst_list y pool SON contiguos (como la .bss real 0x126a48 ->
     * 0x126aa8): el quirk 2 del create escribe 8 bytes antes del pool
     * y el port lo reproduce a traves de esa frontera. pst_list es
     * uintptr_t (punteros del host); el original es u32 x24 (96 B). */
    uintptr_t pst_list[PARTICLE_POOL_OBJS];  /* 0x126a48 m_pstParticle */
    uint8_t   pool[PARTICLE_POOL_OBJS * PARTICLE_OBJ_SIZE]; /* 0x126aa8 */
    uint8_t   sort_flag;                     /* 0x126a40 */
    int32_t   count;                         /* 0x126a44 */
    uint32_t  images[PARTICLE_IMG_COUNT];    /* 0x1269ac */

    /* .data / GOT inyectables */
    const uint32_t *data;     /* g_anParticleData 0x7eee0; NULL = default */
    uint32_t *free_memory;    /* g_nFreeMemory GOT 0x79458 */

    /* entorno leido por updateAllParticleObject (globals .bss del
     * original; el host las actualiza cada frame):
     *   camera_x/y   GOT 0x79468/0x7946c -> 0x131008/0x131004
     *   disp_x/disp_y bss 0x1EC188/0x1EC184 (SIN dynsym; radios de
     *                dispersion relativos a camara, escritos por
     *                GL_SetCurrentBuffer segun U-F0.87)
     *   screen_w/h   SCRWIDTH 0x1EC190 / SCRHEIGHT 0x1EC18C
     *   game_counter g_nGameCounter 0x1ea100 (drift: frames pares) */
    int32_t camera_x, camera_y;
    int32_t disp_x, disp_y;
    int32_t screen_w, screen_h;
    uint32_t game_counter;

    /* tablas de oleada (NULL = default del ELF) */
    const uint32_t *diagonal_direction;  /* m_anDiagonalDirection */
    const uint32_t *fan_shape_direction; /* m_anFanShapeDirection */

    /* azar inyectable:
     *   get_random(n)  = getRandom @0x6baf4, retorna [0, n)
     *   decide_rate(n) = decideRunByRandomRate @0x6bb80
     * NULL = 0 (determinista). El original es aleatorio. */
    int (*get_random)(int n);
    int (*decide_rate)(int n);

    /* hooks de imagen */
    int  (*create_image)(uint32_t *slot, const char *path); /* @0x60280 */
    void (*destroy_texture)(uint32_t tex);                  /* @0x6cc84 */

    /* entorno de dibujo (drawParticleObject 0x68d74, B-M5.3):
     *   graphic_option (s8)*(GOT 0x79350) bGraphicOption: con tipo
     *     distinto de 4/6, valor 2 suprime el dibujo (0x68d90-0x68d9e)
     *   image_table m_cParticleEffectImage[37] via GOT 0x79db4 (ptrs)
     *   image_data  m_anParticleImageData 0x7f110, entrada 0x10 B =
     *     {w, h, mod, flag_alpha} (mod = frames de anim; flag != 0
     *     pasa 7 como p9, si no 0 @0x68dea-0x68df0)
     *   draw_hook/alpha_hook sustituyen a GRP_DrawSubImageEX @0x69668
     *     (firma (x,y,w,h,img,srcx,srcy,p8,p9,p10), ya verificada
     *     1:1+golden; el port la registra) y GRP_SetAlpha @0x69230
     *     (con la vida del sub, 0x68e0c). */
    int graphic_option;
    void *const *image_table;
    const uint32_t *image_data;
    void (*draw_hook)(void *ud, int x, int y, int w, int h,
                      const void *img, int srcx, int srcy, int p8,
                      int p9, const void *entry);
    void (*alpha_hook)(void *ud, int a);
    void *draw_ud;

    /* registro para el golden (efecto real si el hook esta instalado) */
    int create_image_count;
    int last_create_index;
    char last_path[64];
    int destroy_count;
    uint32_t last_destroy_tex;
};

/* tabla .data real leida del ELF (0x7eee0, 140 u32); particle_create la
 * usa cuando data == NULL — misma fuente que el binario. */
extern const uint32_t particle_data_default[PARTICLE_DATA_WORDS];

void particle_init(ParticlePool *m);
int  particle_create(ParticlePool *m, uint32_t a, uint32_t b, uint8_t c,
                     uint32_t tipo, uint8_t flag);
void particle_free_using_index(ParticlePool *m, int idx);
void particle_release_all(ParticlePool *m);
void particle_load_images(ParticlePool *m);
void particle_free_images(ParticlePool *m);

/* updateAllParticleObject @0x67d14 (B-M5.2): dispatcher 18 casos +
 * expiracion (clave -1 + dirty flag) + Z-sort de dos pasadas con
 * reconto. mathSqrt @0x6bbf2 (Newton punto fijo n<<14, semilla 0x8000)
 * y randSigned @0x6bbd4 (getRandom(n)+1 con signo por
 * decideRunByRandomRate(50)) van inline 1:1. */
void particle_update_all(ParticlePool *m);

/* drawParticleObject @0x68d74 (B-M5.3, 214 B): por cada sub con estado
 * 3 dibuja via GRP_DrawSubImageEX(x-cam, y-cam, w, h, img, w*(timer%mod),
 * 0, 4, flag?7:0, entry) previo GRP_SetAlpha(vida); gate: tipo 4/6
 * dibujan siempre, el resto solo si bGraphicOption != 2. */
void particle_draw_object(ParticlePool *m, uint8_t *rec);

#endif
