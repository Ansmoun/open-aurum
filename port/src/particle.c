/* particle.c — familia de vida de particulas (ver particle.h). */
#include "particle.h"

#include <string.h>
#include <stdio.h>

/* g_anParticleData @0x7eee0 (560 B, .data) — bytes reales del ELF. */
const uint32_t particle_data_default[PARTICLE_DATA_WORDS] = {
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000009u, 0x0000000au, 0x0000000bu, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000001u, 0x00000002u, 0x00000003u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000004u, 0x00000005u, 0x00000006u, 0x00000007u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000008u,
    0x00000009u, 0x0000000au, 0x0000000bu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x0000000cu, 0x0000000du,
    0x0000000eu, 0x0000000fu, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u,
};

static uint32_t ld32(const uint8_t *p)
{
    uint32_t v;

    memcpy(&v, p, 4);
    return v;
}

static void st32(uint8_t *p, uint32_t v)
{
    memcpy(p, &v, 4);
}

static uint8_t *obj_at(ParticlePool *m, int idx)
{
    return m->pool + (size_t)idx * PARTICLE_OBJ_SIZE;
}

/* 0x67be6-bea: byte de clase k del create del objeto idx se escribe en
 * obj - 8 + k*0x28. La .bss real es contigua (m_pstParticle 0x126a48
 * acaba en 0x126aa8 = inicio de m_stParticleObject), asi que para
 * idx=0,k=0 el byte cae 8 bytes ANTES del pool (en el original,
 * 0x126aa0 = cola de m_pstParticle; aqui, la cola del ultimo elemento
 * de pst_list) y para el resto en la cola del objeto anterior
 * (sub[k-1][0] del draw). */
static uint8_t *class_at(ParticlePool *m, int idx, uint32_t k)
{
    return m->pool + (size_t)idx * PARTICLE_OBJ_SIZE
           + (size_t)k * 0x28 - 8;
}

void particle_init(ParticlePool *m)
{
    int i;

    memset(m->images, 0, 0x94);              /* stm 0x67a6c-70 */
    memset(m->pool, 0, sizeof m->pool);      /* blx memset @0x67a80 */
    for (i = 0; i < PARTICLE_POOL_OBJS; i++) { /* 0x67a94-a4 */
        uint8_t *obj = obj_at(m, i);

        st32(obj + 0xc, 0xffffffffu);        /* rsbs 1 @0x67a90 + str */
        obj[0x18] = 0;                       /* strb r1,[r3,#0xc] */
        m->pst_list[i] = 0;                  /* stm r0!,{r1} */
    }
    m->count = 0;                            /* 0x67aaa */
    m->sort_flag = 0;                        /* 0x67ab0 */
}

int particle_create(ParticlePool *m, uint32_t a, uint32_t b, uint8_t c,
                    uint32_t tipo, uint8_t flag)
{
    const uint32_t *fila;
    uint8_t *obj;
    uint32_t def10, nsubs, clase, k;
    int idx;
    int32_t old;

    if (!m->data || tipo >= PARTICLE_DATA_ROWS)
        return -1;  /* puerta del port: sin tabla o tipo >= 20 el asm
                     * leyeria .data fuera de la tabla (UB en C); el
                     * juego llama con tipos 0..19 (la tabla es 20x7). */
    for (idx = 0; idx < PARTICLE_POOL_OBJS; idx++) { /* 0x67b64-8e */
        if ((int32_t)ld32(obj_at(m, idx) + 0xc) < 0)
            break;
    }
    if (idx == PARTICLE_POOL_OBJS)
        return -1;                           /* 0x67b90 -> 0x67bf8 */
    obj = obj_at(m, idx);
    st32(obj + 0xc, (uint32_t)idx);          /* 0x67b72 */
    old = m->count;                          /* 0x67b7a-c */
    if (old < 0)
        return -1;                           /* 0x67b80-2 (slot ya tomado) */
    if (old < PARTICLE_POOL_OBJS) {          /* 0x67b9c */
        m->pst_list[old] = (uintptr_t)obj;
    } else {
        /* m_pstParticle[old] con old >= 24 sigue la .bss con stride 4:
         * cae en pool[(old-24)*4] (no observable por el golden). */
        uint32_t v = (uint32_t)(uintptr_t)obj;

        memcpy(m->pool + (size_t)(old - PARTICLE_POOL_OBJS) * 4, &v, 4);
    }
    m->count = old + 1;                      /* 0x67ba0-2 */
    if (old + 1 > 0x18)                      /* 0x67ba4-6: quirk cuota */
        return -1;                           /* (alta ya hecha) */
    fila = m->data + (size_t)tipo * 7;       /* 0x67bb0-b8, stride 0x1c */
    def10 = fila[4];
    nsubs = fila[5];
    st32(obj + 0x00, def10);                 /* 0x67bba-c2 */
    st32(obj + 0x04, tipo);                  /* 0x67bac */
    obj[0x08] = c;                           /* 0x67bb4 */
    st32(obj + 0x10, a);                     /* 0x67bbc */
    st32(obj + 0x14, b);                     /* 0x67bc4 */
    st32(obj + 0x1c, nsubs);                 /* 0x67bc6 */
    obj[0x19] = flag;                        /* 0x67bc8 */
    if (def10 <= 0xc && ((1u << def10) & 0x1e80u)) /* 0x67bca-dc */
        clase = 1;
    else
        clase = 2;
    for (k = 0; k < nsubs; k++)              /* 0x67be0-f2 */
        *class_at(m, idx, k) = (uint8_t)clase; /* quirk desfase */
    return idx;                              /* 0x67bf4 */
}

void particle_free_using_index(ParticlePool *m, int idx)
{
    size_t off = (size_t)(uint32_t)idx * PARTICLE_OBJ_SIZE;

    /* 0x67c10-22: SIN guardas en el asm; el port acota al pool (quirk 3
     * del header: el OOB con idx salvaje es UB en C). */
    if (off + 0x18 < sizeof m->pool)
        obj_at(m, idx)[0x18] = 1;
}

void particle_release_all(ParticlePool *m)
{
    int i;

    for (i = 0; i < PARTICLE_POOL_OBJS; i++) { /* 0x67c44-54 */
        uint8_t *obj = obj_at(m, i);

        obj[0x18] = 0;                       /* strb r4,[r1,#0xc] */
        st32(obj + 0xc, 0xffffffffu);        /* str r5 (rsbs 1) */
        m->pst_list[i] = 0;                  /* stm r2!,{r4} */
    }
    m->count = 0;                            /* 0x67c5c */
    m->sort_flag = 0;                        /* 0x67c64 */
}

void particle_load_images(ParticlePool *m)
{
    int i;

    for (i = 0; i < PARTICLE_IMG_COUNT; i++) { /* 0x67c9c-c2 */
        if (m->images[i] != 0)               /* 0x67ca6-aa */
            continue;
        if (m->create_image) {               /* bl createImage @0x67cba */
            char buf[0x40];

            snprintf(buf, sizeof buf, "res/img/particle/particle_%d.png",
                     i);                     /* sprintf @0x67cb2, fmt 0x77407 */
            m->create_image(&m->images[i], buf);
        }
    }
    /* canary de stack @0x67cc4 omitido (quirk 4 del header). */
}

void particle_free_images(ParticlePool *m)
{
    int i;

    for (i = 0; i < PARTICLE_IMG_COUNT; i++) { /* 0x67cec-fe */
        if (m->images[i] == 0)               /* 0x67cf0-2 */
            continue;
        if (m->destroy_texture)              /* bl 0x6cc84 @0x67cf4 */
            m->destroy_texture(m->images[i]);
        m->images[i] = 0;                    /* 0x67cf8 */
    }
    if (m->free_memory)                      /* GOT 0x79458 */
        *m->free_memory = 0;                 /* 0x67d08 */
}
