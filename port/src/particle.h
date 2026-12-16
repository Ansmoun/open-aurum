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

    /* hooks de imagen */
    int  (*create_image)(uint32_t *slot, const char *path); /* @0x60280 */
    void (*destroy_texture)(uint32_t tex);                  /* @0x6cc84 */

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

#endif
