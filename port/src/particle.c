/* particle.c — familia de vida de particulas (ver particle.h). */
#include "particle.h"

#include <string.h>
#include <stdio.h>

/* g_anParticleData @0x7eee0 (560 B, .data) — bytes reales del ELF.
 * CORRECCION A-V9: la rev. previa leia el FILE OFFSET 0x7eee0 (vaddr
 * 0x7fee0, todo 0); el valor del GOT 0x79dc8 es VADDR (delta LOAD
 * 0x1000 -> file offset 0x7dee0). Tabla real = filas de §17.3. */
const uint32_t particle_data_default[PARTICLE_DATA_WORDS] = {
    0x00000004u, 0x00000005u, 0x00000006u, 0x00000007u, 0x00000001u, 0x0000001eu, 0x00000000u,
    0x00000009u, 0x0000000au, 0x0000000bu, 0x0000000cu, 0x00000008u, 0x00000005u, 0x00000001u,
    0x00000015u, 0x00000016u, 0x00000017u, 0x00000018u, 0x00000008u, 0x00000005u, 0x00000001u,
    0x00000000u, 0x00000000u, 0x00000000u, 0x00000000u, 0x0000000eu, 0x0000000au, 0x00000000u,
    0x00000004u, 0x00000005u, 0x00000006u, 0x00000007u, 0x00000009u, 0x00000028u, 0x00000001u,
    0x0000000du, 0x0000000eu, 0x0000000fu, 0x00000010u, 0x00000007u, 0x00000014u, 0x00000001u,
    0x00000000u, 0x00000001u, 0x00000000u, 0x00000001u, 0x0000000au, 0x00000028u, 0x00000001u,
    0x00000006u, 0x00000007u, 0x0000000cu, 0x00000009u, 0x0000000fu, 0x0000000au, 0x00000000u,
    0x0000000au, 0x0000000cu, 0x00000012u, 0x00000007u, 0x00000010u, 0x0000000fu, 0x00000000u,
    0x0000001au, 0x0000001bu, 0x0000001cu, 0x00000000u, 0x00000011u, 0x0000000eu, 0x00000000u,
    0x00000004u, 0x00000005u, 0x00000006u, 0x00000007u, 0x00000007u, 0x00000028u, 0x00000000u,
    0x00000004u, 0x00000005u, 0x00000006u, 0x00000007u, 0x0000000fu, 0x00000028u, 0x00000000u,
    0x0000001du, 0x0000001eu, 0x00000013u, 0x00000014u, 0x00000007u, 0x0000000au, 0x00000000u,
    0x0000001fu, 0x00000020u, 0x0000001fu, 0x00000020u, 0x00000007u, 0x00000006u, 0x00000000u,
    0x00000021u, 0x00000022u, 0x00000021u, 0x00000022u, 0x0000000fu, 0x0000000au, 0x00000000u,
    0x00000023u, 0x00000024u, 0x00000023u, 0x00000024u, 0x0000000fu, 0x0000000au, 0x00000000u,
    0x00000021u, 0x00000022u, 0x00000021u, 0x00000022u, 0x00000010u, 0x0000000fu, 0x00000000u,
    0x00000023u, 0x00000024u, 0x00000023u, 0x00000024u, 0x00000010u, 0x0000000fu, 0x00000000u,
    0x00000021u, 0x00000022u, 0x00000021u, 0x00000022u, 0x00000011u, 0x0000000eu, 0x00000000u,
    0x00000023u, 0x00000024u, 0x00000023u, 0x00000024u, 0x00000011u, 0x0000000eu, 0x00000000u,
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

/* =====================================================================
 * B-M5.2 — updateAllParticleObject @0x67d14 (0x1060 B, dynsym 0x67d15).
 * Trazado insn a insn en esta unidad (dump /tmp/bf2/part_update.asm);
 * doc: fase0_efectos_particulas.md §10, §36.28-§36.44 + correcciones
 * B-M5.2 (targets jt de los casos 5/8, tablas de los spawns 1-4,
 * vel = getRandom(5)+5 en la cola 0x68928, randSigned(estado) en el
 * caso 7A, sin paso de persecucion inmediato en los casos 2/3).
 * ===================================================================== */

/* m_anDiagonalDirection @0x7eec0 y m_anFanShapeDirection @0x7eea8
 * (.data; GOT 0x79dcc/0x79dcc-0x18 — CORRECCION A-V7: la rev. previa
 * leia FILE OFFSET en vez de VADDR; valores reales que indexa el
 * codigo). */
const uint32_t particle_diagonal_direction_default[8] = {
    0x00000001u, 0x00000001u, 0x00000001u, 0xffffffffu,
    0xffffffffu, 0x00000001u, 0xffffffffu, 0xffffffffu,
};

const uint32_t particle_fan_shape_direction_default[6] = {
    0xffffffffu, 0xffffffffu, 0x00000000u,
    0xffffffffu, 0x00000001u, 0xffffffffu,
};

/* lista de activos: pst_list[24] contigua con pool (la .bss real es
 * 0x126a48 -> 0x126aa8); el quirk del create puede dejar entradas
 * i >= 24 como u32 crudos en pool[0..]. */
static uintptr_t lst_get(ParticlePool *m, int i)
{
    uint32_t v;

    if (i < PARTICLE_POOL_OBJS)
        return m->pst_list[i];
    memcpy(&v, m->pool + (size_t)(i - PARTICLE_POOL_OBJS) * 4, 4);
    return v;
}

static void lst_set(ParticlePool *m, int i, uintptr_t p)
{
    uint32_t v = (uint32_t)p;

    if (i < PARTICLE_POOL_OBJS) {
        m->pst_list[i] = p;
        return;
    }
    memcpy(m->pool + (size_t)(i - PARTICLE_POOL_OBJS) * 4, &v, 4);
}

static int rnd(ParticlePool *m, int n)          /* getRandom 0x6baf4 */
{
    if (n == 0)
        return 0;
    return m->get_random ? m->get_random(n) : 0;
}

/* randSigned 0x6bbd4 (30 B, sin dynsym): 0 si n==0; r = getRandom(n)+1;
 * decideRunByRandomRate(0x32) -> r = -r. */
static int rsign(ParticlePool *m, int n)
{
    int r;

    if (n == 0)
        return 0;                               /* 0x6bbd6-8 */
    r = rnd(m, n) + 1;                          /* 0x6bbda-e0 */
    if (m->decide_rate && m->decide_rate(0x32)) /* 0x6bbe2-e8 */
        r = -r;                                 /* 0x6bbec rsbs */
    return r;
}

/* mathSqrt 0x6bbf2 (50 B, dynsym): Newton en punto fijo sobre n<<14,
 * semilla 0x8000, convergencia r5 == r4 || r5 == r4-1, retorno >>7;
 * n <= 0 (tras <<14) -> -1. */
static int32_t math_sqrt(int32_t n)
{
    int32_t r6 = n << 14;                       /* lsls r6,r0,#0xe */
    int32_t r4, r5 = 0;

    if (r6 <= 0)                                /* 0x6bbf6-8 ble */
        return -1;
    r4 = 0x80 << 8;                             /* 0x6bbfa-fc = 0x8000 */
    for (;;) {
        int32_t q = r6 / r4;                    /* blx __divsi3 0x6bc08 */

        r4 = (r4 + q) >> 1;                     /* 0x6bc0c-e */
        if (r5 == r4 || r5 == r4 - 1)           /* 0x6bc10-18 */
            break;
        r5 = r4;                                /* 0x6bc02 */
    }
    return r4 >> 7;                             /* 0x6bc1a asrs #7 */
}

/* imagen del def: g_anParticleData[defrow*7 + getRandom(4)] (patron
 * comun de todos los spawns, p.ej. 0x67daa-b6). */
static uint32_t def_img(ParticlePool *m, uint8_t *rec)
{
    uint32_t row = ld32(rec + 4);
    const uint32_t *data = m->data ? m->data : particle_data_default;

    return data[row * 7 + (uint32_t)rnd(m, 4)];
}

/* sel = j & 3 con el idiom 0x80000003 (sign-fix muerto para j >= 0);
 * indexa m_anDiagonalDirection (4 entradas). */
static uint32_t sel_diag(ParticlePool *m, int j)
{
    uint32_t sel = (uint32_t)j & 3u;            /* ands 0x80000003 */

    if ((int32_t)sel < 0) {                     /* rama bpl (muerta) */
        sel = (((sel - 1) | 0xfffffffcu) + 1u) & 0xffffffffu;
    }
    (void)m;
    return sel;
}

static const uint32_t *diag_tbl(ParticlePool *m)
{
    return m->diagonal_direction ? m->diagonal_direction
                                 : particle_diagonal_direction_default;
}

static const uint32_t *fan_tbl(ParticlePool *m)
{
    return m->fan_shape_direction ? m->fan_shape_direction
                                  : particle_fan_shape_direction_default;
}

/* persecucion estandar (bloques 0x67e98/0x67fb6/0x681f8/0x68836/...):
 * x += (destx - x) / vel; y += (desty - y) / vel (__divsi3); los
 * llamadores aplican su decremento de vida y su gate de llegada. */
static void chase_step(uint8_t *sub)
{
    int32_t vel = (int32_t)ld32(sub + 0x14);
    int32_t x = (int32_t)ld32(sub + 4);
    int32_t y = (int32_t)ld32(sub + 8);

    x += ((int32_t)ld32(sub + 0xc) - x) / vel;
    y += ((int32_t)ld32(sub + 0x10) - y) / vel;
    st32(sub + 4, (uint32_t)x);
    st32(sub + 8, (uint32_t)y);
}

/* gate de llegada |new - dest| <= 9 (truco +9 / cmp 0x12 unsigned,
 * p.ej. 0x67eca-d4). dx = new - dest ya restado. */
static int arrived(int32_t delta)
{
    return (uint32_t)(delta + 9) <= 0x12u;
}

static void tick(uint8_t *sub)                  /* 0x68c8a: sub[0x20]++ */
{
    st32(sub + 0x20, ld32(sub + 0x20) + 1);
}

/* gate de deriva comun (p.ej. 0x68392-8): sub[0x18]==0 Y frame par de
 * g_nGameCounter -> sub[4] += sub[0xc]. */
static int drift_gate(ParticlePool *m, uint8_t *sub)
{
    if (sub[0x18] != 0)                         /* 0x68392-6 */
        return 0;
    if (m->game_counter & 1u)                   /* lsls r2,#0x1f; bmi */
        return 0;
    st32(sub + 4, ld32(sub + 4) + ld32(sub + 0xc));
    return 1;
}

/* cadena de oleada al llegar el ULTIMO sub (p.ej. 0x67eec-f1a):
 * arg6 == 0 -> kill-request (0x68c86); arg6 != 0 -> reset de TODOS los
 * subs a estado 2 escribiendo en obj - 8 + k*0x28 (mismo desfase -8
 * que el create: k=0 cae 8 bytes antes del container, en la cola del
 * objeto anterior del pool). */
static void wave_reset(ParticlePool *m, uint8_t *rec)
{
    uint32_t n = ld32(rec + 0x1c);
    size_t off = (size_t)(rec - m->pool);
    uint32_t k;

    for (k = 0; k < n; k++)
        *(m->pool + off + (size_t)k * 0x28 - 8) = 2;
}

/* cola de llegada 0x68b54 (gemela de 0x68594): arg6 != 0 -> estado 2
 * (respawn individual / ciclo 2-3); arg6 == 0 -> estado 0 (=arg6) y,
 * si este sub es el ULTIMO del container, kill-request. */
static void arrival_tail(uint8_t *rec, uint8_t *sub, int j, uint32_t nsubs)
{
    uint8_t arg6 = rec[0x19];

    if (arg6 != 0) {                            /* 0x68b5a-c */
        sub[0] = 2;
        tick(sub);
        return;
    }
    sub[0] = arg6;                              /* 0x68b60 strb r3 */
    if ((uint32_t)j == nsubs - 1)               /* 0x68b62-6e */
        rec[0x18] = 1;                          /* kill-request 0x68c86 */
    tick(sub);
}

/* cola de llegada de la lluvia 0x68594: arg6 == 0 -> 0x68b60 (estado 0
 * + kill-si-ultimo); arg6 != 0 -> timer=0, estado 1 (reinicia ciclo). */
static void rain_arrival_tail(uint8_t *rec, uint8_t *sub,
                              int j, uint32_t nsubs)
{
    if (rec[0x19] == 0) {
        arrival_tail(rec, sub, j, nsubs);    /* 0x68b60 con r3 = 0 */
        return;
    }
    st32(sub + 0x20, 0);                        /* 0x6859c-9e */
    sub[0] = 1;                                 /* 0x685a0-2 b 0x68b5c */
    tick(sub);                                  /* 0x68b5e b 0x68c8a */
}

/* cadena de oleada de los casos 2/3/13/14/17 (p.ej. 0x67ee8-f1a):
 * estado 0; si este sub NO es el ultimo -> fin (timer++ fuera); si lo
 * es: arg6 == 0 -> kill-request; arg6 != 0 -> reset de los demas. */
static void wave_chain(ParticlePool *m, uint8_t *rec, uint8_t *sub,
                       int j, uint32_t nsubs)
{
    sub[0] = 0;                                 /* 0x67ee8-eea */
    if ((uint32_t)j != nsubs - 1)
        return;
    if (rec[0x19] == 0) {                       /* 0x67efa-f00 */
        rec[0x18] = 1;                          /* 0x68c86 */
        return;
    }
    wave_reset(m, rec);                         /* 0x67f04-f1a */
}

void particle_update_all(ParticlePool *m)
{
    int i;

    /* bucle EXTERNO sobre la lista de activos (0x67d26-38, 0x68cc0-cc):
     * la lista NULL corta la funcion entera (return, no continue). */
    for (i = 0; i < m->count; i++) {
        uint8_t *rec = (uint8_t *)lst_get(m, i);
        int j;

        if (rec == 0)                           /* 0x67d34-8 bne/bl */
            return;
        /* bucle INTERNO sobre los subs (0x67d3c-4e; el contador se
         * relee cada vuelta, 0x68c96). */
        for (j = 0; j < (int32_t)ld32(rec + 0x1c); j++) {
            uint8_t *sub = rec + PARTICLE_SUBS_OFF
                           + (size_t)j * PARTICLE_SUB_SIZE;
            uint32_t tipo = ld32(rec);          /* 0x67d46: indice jt */
            int estado = (int8_t)sub[0];        /* ldrsb gate por caso */
            uint32_t nsubs = ld32(rec + 0x1c);
            int32_t ox = (int32_t)ld32(rec + 0x10);
            int32_t oy = (int32_t)ld32(rec + 0x14);

            if (tipo > 0x11)                    /* 0x67d50-4 */
                continue;
            switch (tipo) {

            case 0:                             /* 0x67d80 */
                if (estado == 2)                /* b 0x6802a (spawn caso 4) */
                    goto spawn_case4;
                /* bl 0x68a84: cae en el gate del caso 16 (cmp #3) */
                if (estado == 3)
                    goto chase_case16;
                continue;

            case 1:                             /* 0x67d90 */
                if (estado != 2) {
                    if (estado == 3)            /* bl 0x68a84 -> caso 16 */
                        goto chase_case16;
                    continue;
                }
                /* spawn propio 0x67d9e-804: origen, destino diag */
                st32(sub + 0x20, 0);
                st32(sub + 0x1c, def_img(m, rec));
                st32(sub + 0x24, 0xff);
                st32(sub + 4, ld32(rec + 0x10));
                st32(sub + 8, ld32(rec + 0x14));
                {
                    uint32_t sel = sel_diag(m, j);
                    int32_t r = rnd(m, 0x64);

                    st32(sub + 0xc, (uint32_t)(ox
                         + (int32_t)diag_tbl(m)[sel * 2] * (r + 0x1e)));
                    r = rnd(m, 0x64);           /* 0x67dfc-e0 */
                    /* bl 0x68810 -> cola 0x68928 */
                    st32(sub + 0x10, (uint32_t)(oy
                         + (int32_t)diag_tbl(m)[sel * 2 + 1] * rnd(m, 0x50)));
                    st32(sub + 0x14,
                         (uint32_t)(rnd(m, 5) + 5));  /* 0x68932-bec */
                }
                sub[0] = 3;                     /* 0x68bf4-6 */
                continue;

            case 2:                             /* 0x67e06 */
                if (estado == 2) {
                    /* spawn circular 0x67e1a-96: arco de radio 60 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    {
                        uint32_t sel = sel_diag(m, j);
                        int32_t r = rnd(m, 0x3c);
                        int32_t x = ox + (int32_t)diag_tbl(m)[sel * 2] * r;
                        int32_t dx = ox - x;
                        int32_t s;

                        if (dx < 0)             /* abs 0x67e6a-70 */
                            dx = -dx;
                        s = math_sqrt(0xe10 - dx * dx); /* 0x67e76-c */
                        st32(sub + 4, (uint32_t)x);
                        st32(sub + 8, (uint32_t)(oy
                             + (int32_t)diag_tbl(m)[sel * 2 + 1] * s));
                    }
                    st32(sub + 0xc, ld32(rec + 0x10));   /* 0x67e8e */
                    st32(sub + 0x10, ld32(rec + 0x14));  /* 0x67e92 */
                    st32(sub + 0x14, 5);                 /* 0x67fae */
                    sub[0] = 3;                          /* bl 0x68bf4 */
                    continue;                            /* 0x68bf8 */
                }
                if (estado != 3)
                    continue;
                chase_step(sub);                /* 0x67e98-c0 */
                st32(sub + 0x24, ld32(sub + 0x24) - 0xf); /* 0x67ec6-8 */
                if (!arrived((int32_t)ld32(sub + 4)
                             - (int32_t)ld32(sub + 0xc)))
                    { tick(sub); continue; }    /* 0x67ed6 */
                if (!arrived((int32_t)ld32(sub + 8)
                             - (int32_t)ld32(sub + 0x10)))
                    { tick(sub); continue; }    /* 0x67ee4 */
                wave_chain(m, rec, sub, j, nsubs);       /* 0x67ee8-f1a */
                tick(sub);
                continue;

            case 3:                             /* 0x67f1e */
                if (estado == 2) {
                    /* spawn 0x67f32-b2: x = origen, destino en el eje Y */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, ld32(rec + 0x10));     /* 0x67f54 */
                    st32(sub + 8, ld32(rec + 0x14));     /* 0x67f58 */
                    {
                        uint32_t sel = sel_diag(m, j);
                        int32_t r = rnd(m, 0x3c);
                        int32_t dx;
                        int32_t s;

                        st32(sub + 0xc, (uint32_t)(ox
                             + (int32_t)diag_tbl(m)[sel * 2] * r));
                        dx = ox - (int32_t)ld32(sub + 0xc); /* 0x67f88 */
                        if (dx < 0)
                            dx = -dx;
                        s = math_sqrt(0xe10 - dx * dx); /* 0x67f96-c */
                        st32(sub + 0x10, (uint32_t)(oy
                             + (int32_t)diag_tbl(m)[sel * 2 + 1] * s));
                    }
                    st32(sub + 0x14, 5);                /* 0x67fae */
                    sub[0] = 3;                         /* bl 0x68bf4 */
                    continue;
                }
                if (estado != 3)
                    continue;
                chase_step(sub);                /* 0x67fb6-d2 */
                st32(sub + 0x24, ld32(sub + 0x24) - 0xf); /* 0x67fdc-e */
                if ((int32_t)ld32(sub + 0x20) <= 0xa)
                    { tick(sub); continue; }    /* 0x67fe0-6 */
                sub[0] = 0;                     /* 0x67fea-ec */
                if ((uint32_t)j != nsubs - 1)
                    { tick(sub); continue; }    /* 0x67ff6-8 */
                if (rec[0x19] == 0) {
                    rec[0x18] = 1;              /* 0x68002 bl 0x68c86 */
                    tick(sub);
                    continue;
                }
                wave_reset(m, rec);             /* 0x68006-1c */
                tick(sub);
                continue;

            case 4:                             /* 0x68020 */
                if (estado != 2) {
                    if (estado == 3)            /* bne 0x680c0 (gate c5) */
                        goto orbit_body;
                    continue;
                }
spawn_case4:                                    /* 0x6802a (tambien caso 0) */
                st32(sub + 0x20, 0);
                st32(sub + 0x1c, def_img(m, rec));
                st32(sub + 0x24, 0xff);
                {
                    uint32_t sel = sel_diag(m, j);
                    int32_t r = rnd(m, 0x50);

                    st32(sub + 4, (uint32_t)(ox
                         + (int32_t)diag_tbl(m)[sel * 2] * r));
                    r = rnd(m, 0x50);           /* 0x6807a-e */
                    st32(sub + 8, (uint32_t)(oy
                         + (int32_t)diag_tbl(m)[sel * 2 + 1] * r));
                }
                st32(sub + 0xc, ld32(rec + 0x10));       /* 0x68090 */
                st32(sub + 0x10, ld32(rec + 0x14));      /* 0x68094 */
                st32(sub + 0x14, (uint32_t)(rnd(m, 5) + 5)); /* 0x68932 */
                sub[0] = 3;
                continue;

            case 5:                             /* 0x680b4 */
                if (estado == 2)                /* b 0x687b0 (spawn caso 13) */
                    goto spawn_case13;
                if (estado != 3)
                    continue;
orbit_body:                                     /* 0x680c8-82 */
                {
                    int32_t dx = (int32_t)ld32(sub + 4) - ox;
                    int32_t dy = (int32_t)ld32(sub + 8) - oy;

                    /* matriz [1008, -178; 178, 1008] >> 10 (~+10 deg) */
                    st32(sub + 4, (uint32_t)(ox
                         + ((1008 * dx - 178 * dy) >> 10)));   /* 0x680dc-f0 */
                    st32(sub + 8, (uint32_t)(oy
                         + ((178 * dx + 1008 * dy) >> 10)));   /* 0x680e6-100 */
                    dx = (int32_t)ld32(sub + 0xc) - ox;        /* 0x68102-8 */
                    dy = (int32_t)ld32(sub + 0x10) - oy;
                    st32(sub + 0xc, (uint32_t)(ox
                         + ((1008 * dx - 178 * dy) >> 10)));   /* 0x6810e-2e */
                    st32(sub + 0x10, (uint32_t)(oy
                         + ((178 * dx + 1008 * dy) >> 10)));   /* 0x68128-42 */
                }
                chase_step(sub);                /* 0x68144-5e */
                st32(sub + 0x24, ld32(sub + 0x24) - 0xa); /* 0x68162-8 */
                if (!arrived((int32_t)ld32(sub + 4)
                             - (int32_t)ld32(sub + 0xc)))
                    { tick(sub); continue; }    /* 0x68178 */
                if (!arrived((int32_t)ld32(sub + 8)
                             - (int32_t)ld32(sub + 0x10)))
                    { tick(sub); continue; }    /* 0x68180 -> 0x68b4c */
                arrival_tail(rec, sub, j, nsubs);      /* 0x68b54 */
                continue;

            case 6:                             /* 0x68184 */
                if (estado == 2) {
                    /* spawn centro-pantalla -> destino aleatorio */
                    ox = m->camera_x + m->disp_x;   /* 0x68198-a8 */
                    oy = m->camera_y + m->disp_y;   /* 0x681aa-b8 */
                    st32(rec + 0x10, (uint32_t)ox);
                    st32(rec + 0x14, (uint32_t)oy);
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)ox);    /* 0x681d8 */
                    st32(sub + 8, (uint32_t)oy);    /* 0x681dc */
                    st32(sub + 0xc, (uint32_t)rnd(m, m->screen_w)); /* 0x681e6 */
                    st32(sub + 0x10, (uint32_t)rnd(m, m->screen_h)); /* 0x68930 */
                    st32(sub + 0x14, (uint32_t)(rnd(m, 5) + 5)); /* 0x68bec */
                    sub[0] = 3;
                    continue;
                }
                if (estado != 3)
                    continue;
                chase_step(sub);                /* 0x681f8-1a */
                if (m->decide_rate && m->decide_rate(0x4b))  /* 0x6821c-28 */
                    st32(sub + 0x24, 0xff);     /* vida 255 */
                else
                    st32(sub + 0x24, 0x7d);     /* vida 125 */
                if (!arrived((int32_t)ld32(sub + 4)
                             - (int32_t)ld32(sub + 0xc)))
                    { tick(sub); continue; }    /* 0x68238 */
                if (!arrived((int32_t)ld32(sub + 8)
                             - (int32_t)ld32(sub + 0x10)))
                    { tick(sub); continue; }    /* 0x68248 */
                if (rec[0x19] == 0) {           /* 0x6824c bl 0x68b60 */
                    sub[0] = 0;
                    if ((uint32_t)j == nsubs - 1)
                        rec[0x18] = 1;
                    tick(sub);
                    continue;
                }
                /* nuevo destino aleatorio 0x68256-78 */
                st32(sub + 0xc, (uint32_t)rnd(m, m->screen_w));
                st32(sub + 0x10, (uint32_t)rnd(m, m->screen_h));
                st32(sub + 0x14, (uint32_t)(rnd(m, 5) + 5));
                tick(sub);
                continue;

            case 7:                             /* 0x6827c */
                if (estado == 2) {
                    /* variante B 0x682e6-90 (trazada en B-M5.2) */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)(ox + rsign(m, 0x14)));
                    st32(sub + 8, (uint32_t)(oy + rsign(m, 0xa)));
                    st32(sub + 0xc, (uint32_t)rsign(m, 1));
                    st32(sub + 0x10, (uint32_t)(oy - 0x32)); /* 0x68326-a */
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 1)); /* 0x68388 */
                    goto drift_init;            /* 0x6865a-704 */
                }
                if (estado == 3) {
                    drift_gate(m, sub);         /* 0x68392-a8 */
                    st32(sub + 8, ld32(sub + 8) - ld32(sub + 0x14));
                    st32(sub + 0x24, ld32(sub + 0x24) - 0xa); /* 0x683b0-6 */
                    if ((int32_t)ld32(sub + 8)
                        >= (int32_t)ld32(sub + 0x10))
                        { tick(sub); continue; }    /* 0x68686 */
                    arrival_tail(rec, sub, j, nsubs);    /* 0x68b54 */
                    continue;
                }
                if (estado != 1)
                    continue;
                /* variante A 0x68296-e4 */
                st32(sub + 0x20, 0);
                st32(sub + 0x1c, def_img(m, rec));
                st32(sub + 0x24, 0xff);
                st32(sub + 4, (uint32_t)(ox + rsign(m, 0x19)));  /* 0x682b8-c0 */
                st32(sub + 8, (uint32_t)(oy - rnd(m, 0x32)));    /* 0x682c2-cc */
                st32(sub + 0xc, (uint32_t)rsign(m, estado));     /* 0x682ce-d4 */
                st32(sub + 0x10, (uint32_t)(oy - 0x32));         /* 0x682d6-dc */
                st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 1));     /* 0x682de-e2 */
drift_init:                                     /* 0x6865a-704 */
                st32(sub + 0x18, (uint32_t)rnd(m, estado));      /* 0x6876c */
                sub[0] = 3;                     /* 0x68bf4 */
                continue;

            case 8:                             /* 0x6832c */
                if (estado == 2) {
                    /* spawn 0x68342-90 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)(ox + rsign(m, 9)));
                    st32(sub + 8, (uint32_t)(oy + rsign(m, 0xa)));
                    st32(sub + 0xc, (uint32_t)rsign(m, 1));
                    st32(sub + 0x10, (uint32_t)(oy - 0x12)); /* 0x68382-6 */
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 1)); /* 0x68388 */
                    goto drift_init;            /* 0x6865a */
                }
                if (estado != 3)
                    continue;
                drift_gate(m, sub);             /* cuerpo compartido 0x68392 */
                st32(sub + 8, ld32(sub + 8) - ld32(sub + 0x14));
                st32(sub + 0x24, ld32(sub + 0x24) - 0xa);
                if ((int32_t)ld32(sub + 8) >= (int32_t)ld32(sub + 0x10))
                    { tick(sub); continue; }
                arrival_tail(rec, sub, j, nsubs);
                continue;

            case 9:                             /* 0x683ba: switch por byte */
                if (estado < 0 || estado > 3)   /* cmp #3; bls 0x683be */
                    continue;
                switch (estado) {
                case 1:                         /* 0x683ce */
                    st32(rec + 0x10,
                         (uint32_t)(m->camera_x + m->disp_x));
                    st32(rec + 0x14,
                         (uint32_t)(m->camera_y + m->disp_y));
                    /* cola 0x684b0-c6 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x14, (uint32_t)(rnd(m, 0x32) + 1));
                    sub[0] = 0;
                    continue;
                case 2:                         /* 0x683ec */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)(ld32(rec + 0x10)
                         + rsign(m, m->disp_x)));        /* 0x6840c-1c */
                    st32(sub + 8, (uint32_t)(ld32(rec + 0x14)
                         + rsign(m, m->disp_y)));        /* 0x6841e-2a */
                    st32(sub + 0xc, (uint32_t)rsign(m, 1));      /* 0x6842c-32 */
                    st32(sub + 0x10, (uint32_t)
                         ((int32_t)ld32(sub + 8) - rnd(m, 0xa) - 0x28));
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 2)); /* 0x68442-8 */
                    st32(sub + 0x18, (uint32_t)rnd(m, 2));       /* 0x68702-6c */
                    sub[0] = 3;
                    continue;
                case 3:                         /* 0x6844c */
                    drift_gate(m, sub);         /* 0x6844c-62 */
                    st32(sub + 8, ld32(sub + 8) - ld32(sub + 0x14));
                    st32(sub + 0x24, ld32(sub + 0x24) - 0xa);
                    if ((int32_t)ld32(sub + 8)
                        < (int32_t)ld32(sub + 0x10)) {
                        rain_arrival_tail(rec, sub, j, nsubs); /* 0x68594 */
                        continue;
                    }
                    tick(sub);
                    continue;
                default:                        /* estado 0: 0x684ca */
                    tick(sub);                  /* timer++ 0x684ce-d0 */
                    if ((int32_t)ld32(sub + 0x20)
                        > (int32_t)ld32(sub + 0x14)) {
                        sub[0] = 2;             /* 0x684da b 0x68bf6 */
                        continue;               /* 0x68bf8 */
                    }
                    continue;
                }

            case 10:                            /* 0x6847e: switch por byte */
                if (estado < 0 || estado > 3)
                    continue;
                switch (estado) {
                case 1:                         /* 0x68492 (dead ldr sprintf) */
                    st32(rec + 0x10,
                         (uint32_t)(m->camera_x + m->disp_x));
                    st32(rec + 0x14,
                         (uint32_t)(m->camera_y + (m->disp_y >> 1)));
                    st32(sub + 0x20, 0);
                    st32(sub + 0x14, (uint32_t)(rnd(m, 0x32) + 1));
                    sub[0] = 0;
                    continue;
                case 2:                         /* 0x68500 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)(ld32(rec + 0x10)
                         + rsign(m, m->disp_x)));
                    st32(sub + 8, (uint32_t)(ld32(rec + 0x14)
                         + rsign(m, m->disp_y >> 1)));   /* asrs #1 0x6853a */
                    st32(sub + 0xc, (uint32_t)rsign(m, 1));
                    st32(sub + 0x10, (uint32_t)
                         ((int32_t)ld32(sub + 8) + m->disp_y
                          + rnd(m, m->disp_y)));         /* 0x68552-62 */
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 3)); /* 0x686fa */
                    st32(sub + 0x18, (uint32_t)rnd(m, 2));       /* 0x68702 */
                    sub[0] = 3;
                    continue;
                case 3:                         /* 0x68566 */
                    drift_gate(m, sub);
                    st32(sub + 8, ld32(sub + 8) + ld32(sub + 0x14)); /* ADDS */
                    st32(sub + 0x24, ld32(sub + 0x24) - 5);      /* 0x68588 */
                    if ((int32_t)ld32(sub + 8)
                        > (int32_t)ld32(sub + 0x10)) {
                        rain_arrival_tail(rec, sub, j, nsubs); /* 0x68594 */
                        continue;
                    }
                    tick(sub);
                    continue;
                default:                        /* compartido 0x684ca */
                    tick(sub);
                    if ((int32_t)ld32(sub + 0x20)
                        > (int32_t)ld32(sub + 0x14)) {
                        sub[0] = 2;
                        continue;
                    }
                    continue;
                }

            case 11:                            /* 0x685a4: if-chain */
                if (estado == 1) {              /* 0x685ba */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)(ld32(rec + 0x10)
                         + rsign(m, m->disp_x)));
                    st32(sub + 8, (uint32_t)(ld32(rec + 0x14)
                         + rnd(m, m->screen_h)));        /* SCRHEIGHT 0x685f2 */
                    st32(sub + 0xc, (uint32_t)rsign(m, estado));
                    st32(sub + 0x10, 0xfffffff6u);       /* -0xa (rsbs) */
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 3)); /* 0x686f8 */
                    st32(sub + 0x18, (uint32_t)rnd(m, 2));       /* 0x68702 */
                    sub[0] = 3;
                    continue;
                }
                if (estado == 2) {              /* 0x68608 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)(ld32(rec + 0x10)
                         + rsign(m, m->disp_x)));
                    st32(sub + 8, (uint32_t)(ld32(rec + 0x14)
                         + rnd(m, 0x32)));               /* 0x68638-42 */
                    st32(sub + 0xc, (uint32_t)rsign(m, 1));      /* 0x68644 */
                    st32(sub + 0x10, 0xfffffff6u);               /* -0xa */
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 3)); /* 0x68652 */
                    st32(sub + 0x18, (uint32_t)rnd(m, estado));  /* 0x6865c-6c */
                    sub[0] = 3;
                    continue;
                }
                if (estado != 3)
                    continue;
                drift_gate(m, sub);             /* 0x68660-76 */
                st32(sub + 8, ld32(sub + 8) - ld32(sub + 0x14)); /* SIN vida */
                if ((int32_t)ld32(sub + 8)
                    < (int32_t)ld32(sub + 0x10))
                    { arrival_tail(rec, sub, j, nsubs); continue; } /* 0x68b54 */
                tick(sub);
                continue;

            case 12:                            /* 0x6868a: if-chain */
                if (estado == 1) {              /* 0x6869e */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)(ld32(rec + 0x10)
                         + rsign(m, m->disp_x)));
                    st32(sub + 8, (uint32_t)(ld32(rec + 0x14)
                         + rsign(m, m->disp_y)));        /* dispersion COMPLETA */
                    st32(sub + 0xc, (uint32_t)rsign(m, estado)); /* 0x686e6-ec */
                    st32(sub + 0x10, (uint32_t)(m->screen_h + 0xa));
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 3)); /* 0x686f8 */
                    st32(sub + 0x18, (uint32_t)rnd(m, 2));       /* 0x68702 */
                    sub[0] = 3;
                    continue;
                }
                if (estado == 2) {              /* 0x68706 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, (uint32_t)(ld32(rec + 0x10)
                         + rsign(m, m->disp_x)));
                    st32(sub + 8, (uint32_t)(ld32(rec + 0x14)
                         + rsign(m, m->disp_y)));
                    st32(sub + 0xc, (uint32_t)rsign(m, 1));
                    st32(sub + 0x10, (uint32_t)(m->screen_h + 0xa));
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 3));
                    st32(sub + 0x18, (uint32_t)rnd(m, estado)); /* r4 = 2 */
                    sub[0] = 3;
                    continue;
                }
                if (estado != 3)
                    continue;
                drift_gate(m, sub);             /* 0x68774-8a */
                st32(sub + 8, ld32(sub + 8) + ld32(sub + 0x14)); /* ADDS */
                if ((int32_t)ld32(sub + 8)
                    > (int32_t)ld32(sub + 0x10))
                    { arrival_tail(rec, sub, j, nsubs); continue; } /* 0x6879c */
                tick(sub);
                continue;

            case 13:                            /* 0x6879e: if-chain */
                if (estado != 2 && estado != 3)
                    continue;
                if (estado == 2) {
spawn_case13:                                   /* 0x687b0 (compartido con c5==2) */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, ld32(rec + 0x10));     /* 0x687d2 */
                    st32(sub + 8, ld32(rec + 0x14));     /* 0x687d6 */
                    {
                        uint32_t sel = sel_diag(m, j);

                        st32(sub + 0xc, (uint32_t)(ox
                             + (int32_t)diag_tbl(m)[sel * 2] * rnd(m, 0x50)));
                        /* cola 0x68928: destino y con la 2a palabra */
                        st32(sub + 0x10, (uint32_t)(oy
                             + (int32_t)diag_tbl(m)[sel * 2 + 1]
                               * rnd(m, 0x50)));
                    }
                    st32(sub + 0x14, (uint32_t)(rnd(m, 5) + 5)); /* 0x68932 */
                    sub[0] = 3;
                    continue;
                }
                /* estado 3: 0x68834 persecucion + oleada */
                chase_step(sub);
                st32(sub + 0x24, ld32(sub + 0x24) - 0xf);
                if (!arrived((int32_t)ld32(sub + 4)
                             - (int32_t)ld32(sub + 0xc)))
                    { tick(sub); continue; }
                if (!arrived((int32_t)ld32(sub + 8)
                             - (int32_t)ld32(sub + 0x10)))
                    { tick(sub); continue; }
                if ((int32_t)ld32(sub + 0x20) <= 0x14)
                    { tick(sub); continue; }    /* 0x68880-6 */
                sub[0] = 0;                     /* 0x68888-8a */
                if ((uint32_t)j != nsubs - 1)
                    { tick(sub); continue; }
                if (rec[0x19] == 0) {
                    rec[0x18] = 1;
                    tick(sub);
                    continue;
                }
                wave_reset(m, rec);             /* 0x689a2-b8 */
                tick(sub);
                continue;

            case 14:                            /* 0x688b8: if-chain */
                if (estado != 2 && estado != 3)
                    continue;
                if (estado == 2) {              /* 0x688ca */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, ld32(rec + 0x10));
                    st32(sub + 8, ld32(rec + 0x14));
                    {
                        int32_t sel = j % 3;    /* idivmod 0x688da-e (k,3) */

                        st32(sub + 0xc, (uint32_t)(ox
                             + (int32_t)fan_tbl(m)[sel * 2] * rnd(m, 0x50)));
                        st32(sub + 0x10, (uint32_t)(oy
                             + (int32_t)fan_tbl(m)[sel * 2 + 1]
                               * rnd(m, 0x50)));         /* 0x68928-30 */
                    }
                    st32(sub + 0x14, (uint32_t)(rnd(m, 5) + 5)); /* 0x68932 */
                    sub[0] = 3;
                    continue;
                }
                chase_step(sub);                /* 0x68936-5c */
                st32(sub + 0x24, ld32(sub + 0x24) - 0xf);
                if (!arrived((int32_t)ld32(sub + 4)
                             - (int32_t)ld32(sub + 0xc)))
                    { tick(sub); continue; }
                if (!arrived((int32_t)ld32(sub + 8)
                             - (int32_t)ld32(sub + 0x10)))
                    { tick(sub); continue; }
                if ((int32_t)ld32(sub + 0x20) <= 0x14)
                    { tick(sub); continue; }
                sub[0] = 0;
                if ((uint32_t)j != nsubs - 1)
                    { tick(sub); continue; }
                if (rec[0x19] == 0) {
                    rec[0x18] = 1;
                    tick(sub);
                    continue;
                }
                wave_reset(m, rec);
                tick(sub);
                continue;

            case 15:                            /* 0x689ba: if-chain */
                if (estado != 2 && estado != 3)
                    continue;
                if (estado == 2) {              /* 0x689cc: banda fija 20..49 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, ld32(rec + 0x10));
                    st32(sub + 8, ld32(rec + 0x14));
                    {
                        uint32_t sel = sel_diag(m, j);

                        st32(sub + 0xc, (uint32_t)(ox
                             + (int32_t)diag_tbl(m)[sel * 2]
                               * (rnd(m, 0x1e) + 0x14)));     /* 0x68a10-22 */
                        st32(sub + 0x10, (uint32_t)(oy
                             + (int32_t)diag_tbl(m)[sel * 2 + 1]
                               * (rnd(m, 0x1e) + 0x14)));     /* 0x68a24-3c */
                    }
                    st32(sub + 0x14, (uint32_t)(rnd(m, 2) + 3)); /* 0x68a3e-46 */
                    sub[0] = 3;                 /* b 0x68bf2-b6 */
                    continue;
                }
                chase_step(sub);                /* 0x68a48-6c */
                st32(sub + 0x24, ld32(sub + 0x24) - 0x19);   /* 0x68a76 */
                if (!arrived((int32_t)ld32(sub + 4)
                             - (int32_t)ld32(sub + 0xc)))
                    { tick(sub); continue; }    /* 0x68b38-46 */
                if (!arrived((int32_t)ld32(sub + 8)
                             - (int32_t)ld32(sub + 0x10)))
                    { tick(sub); continue; }
                arrival_tail(rec, sub, j, nsubs);         /* 0x68b54 */
                continue;

            case 16:                            /* 0x68a7a: if-chain */
                if (estado != 2 && estado != 3)
                    continue;
                if (estado == 2) {              /* 0x68a8c: banda 20..79 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, ld32(rec + 0x10));
                    st32(sub + 8, ld32(rec + 0x14));
                    {
                        uint32_t sel = sel_diag(m, j);

                        st32(sub + 0xc, (uint32_t)(ox
                             + (int32_t)diag_tbl(m)[sel * 2]
                               * (rnd(m, 0x3c) + 0x14)));     /* 0x68ad0-e2 */
                        st32(sub + 0x10, (uint32_t)(oy
                             + (int32_t)diag_tbl(m)[sel * 2 + 1]
                               * (rnd(m, 0x3c) + 0x14)));     /* 0x68ae4-fc */
                    }
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 6)); /* 0x68afe-b06 */
                    sub[0] = 3;                 /* b 0x68bf2-b6 */
                    continue;
                }
chase_case16:                                   /* 0x68b08 (compartido c0/c1) */
                chase_step(sub);
                st32(sub + 0x24, ld32(sub + 0x24) - 0xf);    /* 0x68b30-6 */
                if (!arrived((int32_t)ld32(sub + 4)
                             - (int32_t)ld32(sub + 0xc)))
                    { tick(sub); continue; }    /* 0x68b38-46 */
                if (!arrived((int32_t)ld32(sub + 8)
                             - (int32_t)ld32(sub + 0x10)))
                    { tick(sub); continue; }
                arrival_tail(rec, sub, j, nsubs);         /* 0x68b54 */
                continue;

            default:                            /* caso 17: 0x68b70 */
                if (estado != 2 && estado != 3)
                    continue;
                if (estado == 2) {              /* 0x68b82 */
                    st32(sub + 0x20, 0);
                    st32(sub + 0x1c, def_img(m, rec));
                    st32(sub + 0x24, 0xff);
                    st32(sub + 4, ld32(rec + 0x10));
                    st32(sub + 8, ld32(rec + 0x14));
                    {
                        int32_t sel = j % 3;    /* idivmod 0x68bb0-bc (k,3) */

                        st32(sub + 0xc, (uint32_t)(ox
                             + (int32_t)fan_tbl(m)[sel * 2] * rnd(m, 0x32)));
                        st32(sub + 0x10, (uint32_t)(oy
                             + (int32_t)fan_tbl(m)[sel * 2 + 1]
                               * rnd(m, 0x32)));         /* 0x68bd4-e8 */
                    }
                    st32(sub + 0x14, (uint32_t)(rnd(m, 3) + 5)); /* 0x68bea-f0 */
                    sub[0] = 3;
                    continue;
                }
                chase_step(sub);                /* 0x68c0e-30 */
                st32(sub + 0x24, ld32(sub + 0x24) - 0xf);    /* 0x68c34-42 */
                if (!arrived((int32_t)ld32(sub + 4)
                             - (int32_t)ld32(sub + 0xc)))
                    { tick(sub); continue; }    /* bhi 0x68c48 */
                if (!arrived((int32_t)ld32(sub + 8)
                             - (int32_t)ld32(sub + 0x10)))
                    { tick(sub); continue; }
                if ((int32_t)ld32(sub + 0x20) <= 0x14)
                    { tick(sub); continue; }    /* ble 0x68c58 */
                sub[0] = 0;                     /* 0x68c5a-c */
                if ((uint32_t)j != nsubs - 1)
                    { tick(sub); continue; }    /* 0x68c66 */
                if (rec[0x19] == 0) {
                    rec[0x18] = 1;              /* beq 0x68c6c -> 0x68c86 */
                    tick(sub);
                    continue;
                }
                wave_reset(m, rec);             /* 0x68c6e-84 */
                tick(sub);
                continue;
            }
        }
        /* cola del registro (0x68ca2-b8): kill-request -> clave -1 */
        if (rec[0x18] != 0) {
            st32(rec + 0xc, 0xffffffffu);       /* rsbs 1 0x68ca8-ac */
            rec[0x18] = 0;                      /* 0x68cb0-2 */
            m->sort_flag = 1;                   /* 0x68cb4-8 */
        }
    }
    /* fase final: Z-orden por dirty flag (0x68cd0-d8) */
    if (m->sort_flag != 0) {
        int count = m->count;
        int a, b, n;

        m->sort_flag = 0;                       /* 0x68cda-cdc */
        /* pasada 1: DESCENDENTE por rec[0xc] (0x68cf0-d16): las claves
         * negativas (inactivos) se hunden al final. */
        for (a = 0; a < count; a++) {
            for (b = a + 1; b < count; b++) {
                uintptr_t pa = lst_get(m, a);
                uintptr_t pb = lst_get(m, b);
                int32_t va = (int32_t)ld32((uint8_t *)pa + 0xc);
                int32_t vb = (int32_t)ld32((uint8_t *)pb + 0xc);

                if (va < vb) {                  /* 0x68d04-0a */
                    lst_set(m, a, pb);
                    lst_set(m, b, pa);
                }
            }
        }
        /* reconto: # de entradas con clave >= 0 (0x68d24-38) */
        n = 0;
        for (a = 0; a < count; a++) {
            uintptr_t p = lst_get(m, a);

            if (p != 0 && (int32_t)ld32((uint8_t *)p + 0xc) >= 0)
                n++;
        }
        m->count = n;
        /* pasada 2: ASCENDENTE sobre el prefijo activo (0x68d42-66) */
        for (a = 0; a < n; a++) {
            for (b = a + 1; b < n; b++) {
                uintptr_t pa = lst_get(m, a);
                uintptr_t pb = lst_get(m, b);
                int32_t va = (int32_t)ld32((uint8_t *)pa + 0xc);
                int32_t vb = (int32_t)ld32((uint8_t *)pb + 0xc);

                if (va > vb) {                  /* 0x68d54-a */
                    lst_set(m, a, pb);
                    lst_set(m, b, pa);
                }
            }
        }
    }
}

/* ---- drawParticleObject 0x68d74 (B-M5.3, 214 B) ----
 * Gate 0x68d78-0x68d9e: tipo (rec[4]) 4 o 6 dibujan siempre; el resto
 * solo si (s8)bGraphicOption (GOT 0x79350) != 2. Bucle j sobre
 * rec[0x1c] subs (stride 0x28 desde rec+0x20): solo (s8)sub[0] == 3.
 * Por sub: img = sub[0x1c]; imgptr = m_cParticleEffectImage[img]
 * (GOT 0x79db4), skip si 0; entry = &m_anParticleImageData[img]
 * (GOT 0x79dd4, stride 0x10 = {w,h,mod,flag}); __aeabi_idivmod
 * (timer, mod) 0x68dda (usa solo el resto); off = w * resto
 * 0x68de2-6; p9 = flag ? 7 : 0 0x68dea-f0; x/y = sub[4]/sub[8] -
 * camara (GOT 0x79468/0x7946c) 0x68df2-0x68e0a; GRP_SetAlpha(vida)
 * 0x68e0c; GRP_DrawSubImageEX(x, y, w, h, imgptr, off, 0, 4, p9,
 * entry) 0x68e34 (r0-r3 + sp+0..0x14). Desviacion: mod == 0 no
 * divide (el binario dependeria del fault del CPU); sin callers con
 * mod = 0. */
void particle_draw_object(ParticlePool *m, uint8_t *rec)
{
    int j, n;
    int tipo = (int32_t)ld32(rec + 4);

    if (tipo != 4 && tipo != 6 && m->graphic_option == 2)
        return;
    n = (int32_t)ld32(rec + 0x1c);
    for (j = 0; j < n; j++) {
        const uint8_t *sub = rec + 0x20 + (size_t)j * 0x28;
        int img, timer, mod, rem, w, h, off, p9, x, y, vida;
        const void *imgptr;
        const uint32_t *entry;

        if ((int8_t)sub[0] != 3)            /* 0x68da0-ac */
            continue;
        img = (int32_t)ld32(sub + 0x1c);    /* 0x68dae */
        imgptr = m->image_table[img];       /* 0x68db2-0x68dc2 */
        if (!imgptr)
            continue;
        entry = m->image_data + (size_t)img * 4;
        w = (int32_t)entry[0];              /* 0x68dd6 */
        h = (int32_t)entry[1];              /* 0x68dd8 (r3) */
        mod = (int32_t)entry[2];            /* 0x68dd4 (divisor) */
        vida = (int32_t)ld32(sub + 0x24);
        timer = (int32_t)ld32(sub + 0x20);  /* 0x68dc8 */
        if (mod != 0)
            rem = timer % mod;              /* __aeabi_idivmod 0x68dda */
        else
            rem = 0;
        off = w * rem;                      /* 0x68de2-6 */
        p9 = (entry[3] & 0xffu) != 0 ? 7 : 0; /* 0x68dea-0x68df0 */
        x = (int32_t)ld32(sub + 4) - m->camera_x;  /* 0x68df2-0x68dfe */
        y = (int32_t)ld32(sub + 8) - m->camera_y;  /* 0x68e00-0x68e0a */
        if (m->alpha_hook)                  /* GRP_SetAlpha 0x68e0c */
            m->alpha_hook(m->draw_ud, vida);
        if (m->draw_hook)                   /* GRP_DrawSubImageEX 0x68e34 */
            m->draw_hook(m->draw_ud, x, y, w, h, imgptr, off, 0, 4,
                         p9, entry);
    }
}
