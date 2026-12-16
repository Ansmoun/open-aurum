/* Sistema de imágenes de efectos — B-M5.4, port 1:1 de 0x66b80-0x66ea8.
 * Trazado y desviaciones en effectimg.h y
 * docs/fase0_efectos_particulas.md §36.83. */
#include "effectimg.h"

#include <stdio.h>
#include <string.h>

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

#define EFFECTIMG_FMT "res/img/effect/effect_%d.png"

/* initEffectObject 0x67ad0 (port 1:1; hooks para S 0x79db0 y
 * initParticleEffectObject 0x67a5c). CORRECCION A-V15: en el loop
 * único 0x67b08-b14, `str r7,[r1,#8]` (r7 = -1 por rsbs @0x67afe)
 * deja rec[8] = -1 en los 32 (make SÍ encuentra slots tras el init
 * maestro) y `stm r2!,{r6}` con r6 = 0 constante deja list[i] = 0
 * (los offsets solo viven en la aritmética de direcciones r1 = r5+r3).
 * Ver effectimg.h. */
void effectimg_init_master(EffectImgPool *m)
{
    int i;

    memset(m->handles, 0, sizeof m->handles);       /* 0x67ad6-ae6 */
    memset(m->recs, 0, sizeof m->recs);             /* 0x67ae8-f6 */
    for (i = 0; i < EFFECTIMG_POOL_OBJS; i++) {     /* 0x67afa-b14 */
        st32(m->recs[i] + EFFECTIMG_REC_IDX, 0xffffffffu); /* 0x67afe-c */
        m->list[i] = 0;                             /* 0x67b0e */
    }
    m->count = 0;                                   /* 0x67b16-1c */
    m->flag_79d98 = 0;                              /* 0x67b1e-22 */
    if (m->screen_S != 0)
        memset(m->screen_S, 0, 0x18);               /* 0x67b24-b28 */
    if (m->init_particle != 0)
        m->init_particle();                         /* 0x67b2c */
}

/* updateAllEffectObject 0x67060 (port 1:1). Ver effectimg.h. */
void effectimg_tick_all(EffectImgPool *m)
{
    int i;

    for (i = 0; i < m->count; i++) {                /* 0x6709e-a6 */
        uint8_t *rec;
        int32_t frame, dur;

        if (m->list[i] == 0)
            return;                                 /* 0x6707a: beq epilogo */
        rec = (uint8_t *)m->list[i];
        frame = (int32_t)ld32(rec + EFFECTIMG_REC_FRAME) + 1; /* 0x6707c-82 */
        dur = (int32_t)ld32(rec + EFFECTIMG_REC_A6);/* 0x6707e */
        st32(rec + EFFECTIMG_REC_FRAME, (uint32_t)frame);
        if (frame < dur)
            continue;                               /* 0x67086 */
        effectimg_release_tipo(m, rec);             /* 0x6708a */
        st32(rec + EFFECTIMG_REC_IDX, 0xffffffffu); /* 0x67092-4 */
        m->flag_79d98 = 1;                          /* 0x67096-9a */
    }
    if (!m->flag_79d98)
        return;                                     /* 0x670ac-b0 */
    m->flag_79d98 = 0;                              /* 0x670b2-b4 */
    for (i = 0; i < m->count; i++) {                /* pasada 1: desc 0x670f0 */
        int j;

        for (j = i + 1; j < m->count; j++) {        /* 0x670ca-ea */
            int32_t a = (int32_t)ld32((uint8_t *)m->list[i]
                                      + EFFECTIMG_REC_IDX);
            int32_t b = (int32_t)ld32((uint8_t *)m->list[j]
                                      + EFFECTIMG_REC_IDX);

            if (a < b) {                            /* 0x670dc-e2 */
                uintptr_t t = m->list[i];

                m->list[i] = m->list[j];
                m->list[j] = t;
            }
        }
    }
    {                                               /* reconto 0x670f6-14 */
        int n = 0;

        while (n < m->count
               && (int32_t)ld32((uint8_t *)m->list[n]
                                + EFFECTIMG_REC_IDX) >= 0)
            n++;                                    /* 0x670fe-6 */
        m->count = n;                               /* 0x67114 */
    }
    for (i = 0; i < m->count; i++) {                /* pasada 2: asc 0x67140 */
        int j;

        for (j = i + 1; j < m->count; j++) {        /* 0x67126-3c */
            int32_t a = (int32_t)ld32((uint8_t *)m->list[i]
                                      + EFFECTIMG_REC_IDX);
            int32_t b = (int32_t)ld32((uint8_t *)m->list[j]
                                      + EFFECTIMG_REC_IDX);

            if (a > b) {                            /* 0x6712e-34 */
                uintptr_t t = m->list[i];

                m->list[i] = m->list[j];
                m->list[j] = t;
            }
        }
    }
}

/* initEffectSystem 0x66b80: pool[i][8] = -1 x32, list[i] = 0 x32,
 * count = 0 (0x66ba8-ae), flag byte 0x79d98 = 0 (0x66bb0-b6). */
void effectimg_init(EffectImgPool *m)
{
    int i;

    for (i = 0; i < EFFECTIMG_POOL_OBJS; i++) {
        st32(m->recs[i] + EFFECTIMG_REC_IDX, 0xffffffffu);  /* 0x66b9e */
        m->list[i] = 0;                                     /* 0x66ba0 */
    }
    m->count = 0;
    m->flag_79d98 = 0;
}

/* loader 0x66be0 (llamado por make con r0 = rec): para k = 0..7 toma
 * ids[tipo*8 + k]; id < 0 CORTA el bucle (0x66c16-8); si el handle del
 * id está libre crea la textura effect_%d.png (0x60280). */
static void effectimg_load_for_tipo(EffectImgPool *m, const uint8_t *rec)
{
    char buf[EFFECTIMG_REC_SIZE];
    int k;

    memset(buf, 0, sizeof buf);                     /* 0x66bf6-8 */
    if (m->ids_per_tipo == 0)
        return;
    for (k = 0; k < EFFECTIMG_IDS_PER_TIPO; k++) {  /* 0x66c04-40 */
        int32_t tipo = (int32_t)ld32(rec);
        int32_t id = m->ids_per_tipo[tipo * EFFECTIMG_IDS_PER_TIPO + k];
        uint32_t *slot;

        if (id < 0)
            break;                                  /* 0x66c16-8 */
        slot = &m->handles[id];                     /* 0x66c1a-22 */
        if (*slot != 0)
            continue;                               /* 0x66c24-6 */
        snprintf(buf, sizeof buf, EFFECTIMG_FMT, id); /* 0x66c2a-2c */
        m->create_image(slot, buf);                 /* 0x66c34 */
    }
}

/* makeEffect 0x66c64: busca slot libre (rec[8] < 0, 0x66c74-9e),
 * rec[8] = idx, count < 0 -> -1, list[count] = rec y count++ ANTES de
 * la cuota (cnt > 0x20 -> -1: cuota DESPUÉS del alta, 0x66cb4-6),
 * rellena el record y llama al loader. Devuelve idx o -1. */
int effectimg_make(EffectImgPool *m, int32_t x, int32_t y, uint8_t capa,
                   uint8_t dir, int32_t tipo, int32_t a6)
{
    int i;
    int32_t cnt;

    for (i = 0; i < EFFECTIMG_POOL_OBJS; i++) {
        if ((int32_t)ld32(m->recs[i] + EFFECTIMG_REC_IDX) < 0)
            break;                                  /* 0x66c76-8 */
    }
    if (i == EFFECTIMG_POOL_OBJS)
        return -1;                                  /* 0x66c9c-e */
    st32(m->recs[i] + EFFECTIMG_REC_IDX, (uint32_t)i);  /* 0x66c82 */
    cnt = m->count;                                 /* 0x66c8c */
    if (cnt < 0)
        return -1;                                  /* 0x66c8e-92 */
    if (cnt >= 0 && cnt < EFFECTIMG_LIST_SIZE)
        m->list[cnt] = (uintptr_t)m->recs[i];       /* 0x66cae */
    cnt++;
    m->count = cnt;                                 /* 0x66cac */
    if (cnt > EFFECTIMG_POOL_OBJS)
        return -1;                                  /* 0x66cb4-6 */
    st32(m->recs[i], (uint32_t)tipo);               /* 0x66cc6 */
    m->recs[i][4] = capa;                           /* 0x66cc0 */
    m->recs[i][5] = dir;                            /* 0x66cbc */
    st32(m->recs[i] + EFFECTIMG_REC_X, (uint32_t)x);    /* 0x66cc8 */
    st32(m->recs[i] + EFFECTIMG_REC_Y, (uint32_t)y);    /* 0x66ccc */
    st32(m->recs[i] + EFFECTIMG_REC_FRAME, 0xffffffffu); /* 0x66cce */
    st32(m->recs[i] + EFFECTIMG_REC_A6, (uint32_t)a6);   /* 0x66cd0 */
    effectimg_load_for_tipo(m, m->recs[i]);         /* 0x66cd2 */
    return (int32_t)ld32(m->recs[i] + EFFECTIMG_REC_IDX); /* 0x66cd6 */
}

/* precarga 0x66ce8: para id = 0..397 crea effect_%d.png si el handle
 * está libre (idempotente). */
void effectimg_preload_all(EffectImgPool *m)
{
    char buf[EFFECTIMG_REC_SIZE];
    int id;

    memset(buf, 0, sizeof buf);                     /* 0x66cee-d00 */
    for (id = 0; id < EFFECTIMG_HANDLES; id++) {    /* 0x66d08-32 */
        uint32_t *slot = &m->handles[id];

        if (*slot != 0)
            continue;                               /* 0x66d14-16 */
        snprintf(buf, sizeof buf, EFFECTIMG_FMT, id); /* 0x66d18-1e */
        m->create_image(slot, buf);                 /* 0x66d26 */
    }
}

/* set/get del contador current (0x66d50 / 0x66d60 sobre 0x79da0). */
void effectimg_set_current(EffectImgPool *m, int32_t v)
{
    m->current_count = v;
}

int32_t effectimg_get_current(EffectImgPool *m)
{
    return m->current_count;
}

/* release por tipo 0x66d70: si current >= 0, busca el tipo en la fila
 * current de la tabla del set actual (41 s16; tipo presente -> no
 * libera nada, 0x66d8e-98). Si no: copia los 8 ids del tipo (0x66db0-c8),
 * recorre la lista activa marcando -1 los slots del arg cuyo id coincide
 * con ALGÚN id no negativo de otro rec de distinto tipo (quirk del
 * original: la marca cae en la posición k del id del OTRO, no en la j
 * del match, 0x66e0c-16; id del arg < 0 corta el barrido j,
 * 0x66dfc), destruye los handles de los slots no marcados (0x66e34-5a)
 * y pone g_nFreeMemory = 0 (0x66e5c-62). El binario deref list[i] sin
 * guarda null: el port la añade. */
void effectimg_release_tipo(EffectImgPool *m, const uint8_t *rec)
{
    int32_t cur = m->current_count;
    int32_t tipo = (int32_t)ld32(rec);
    int32_t marks[EFFECTIMG_IDS_PER_TIPO];
    int32_t count, i, k, j;

    if (cur >= 0 && m->current_ids != 0) {          /* 0x66d7e-80 */
        const int16_t *row = m->current_ids
            + (size_t)cur * (EFFECTIMG_CUR_ROW);

        for (i = 0; i < EFFECTIMG_CUR_ROW; i++) {   /* 0x66d8e-9e */
            int32_t v = row[i];                     /* ldrsh 0x66d8e */

            if (v < 0)
                continue;
            if (v == tipo)
                return;                             /* 0x66d98 */
        }
    }
    if (m->ids_per_tipo == 0)
        return;
    for (k = 0; k < EFFECTIMG_IDS_PER_TIPO; k++)    /* 0x66db0-c8 */
        marks[k] = m->ids_per_tipo[tipo * EFFECTIMG_IDS_PER_TIPO + k];
    count = m->count;                               /* 0x66dd0-4 */
    for (i = 0; i < count; i++) {                   /* 0x66dde-32 */
        const uint8_t *r = (const uint8_t *)m->list[i];
        int32_t rtipo, ridx;

        if (r == 0)
            continue;      /* guarda del port: el binario no la tiene */
        rtipo = (int32_t)ld32(r);
        ridx = (int32_t)ld32(r + EFFECTIMG_REC_IDX);
        if (ridx == (int32_t)ld32(rec + EFFECTIMG_REC_IDX))
            continue;                               /* 0x66de4-e8 */
        if (rtipo == tipo)
            return;                                 /* 0x66dea-ee */
        for (k = 0; k < EFFECTIMG_IDS_PER_TIPO; k++) {
            int32_t oid = m->ids_per_tipo[rtipo * EFFECTIMG_IDS_PER_TIPO + k];

            for (j = 0; j < EFFECTIMG_IDS_PER_TIPO; j++) {
                if (marks[j] < 0)
                    break;                          /* 0x66dfc quirk */
                if (oid == marks[j])
                    marks[k] = -1;                  /* 0x66e0c-16 */
            }
        }
    }
    for (k = 0; k < EFFECTIMG_IDS_PER_TIPO; k++) {  /* 0x66e34-5a */
        int32_t id = marks[k];

        if (id >= 0 && m->handles[id] != 0) {
            m->destroy_texture(m->handles[id]);     /* 0x6cc84 */
            m->handles[id] = 0;
        }
    }
    if (m->free_memory != 0)
        *m->free_memory = 0;                        /* 0x66e5c-62 */
}

/* freeAllEffectImages 0x66e84: destruye los 398 handles activos y
 * pone g_nFreeMemory = 0. */
void effectimg_free_all(EffectImgPool *m)
{
    int i;

    for (i = 0; i < EFFECTIMG_HANDLES; i++) {       /* 0x66e90-a6 */
        if (m->handles[i] != 0) {
            m->destroy_texture(m->handles[i]);
            m->handles[i] = 0;
        }
    }
    if (m->free_memory != 0)
        *m->free_memory = 0;                        /* 0x66ea8-b0 */
}

/* =====================================================================
 * B-M5.13 — familia por-arma (lazy load/free del arma activa).
 * Trazado insn-a-insn tools/fase0_dis2.py 0x66ebc..0x67060 (dynsym:
 * loadAttackEffectImages 0x66ebd, freeEffectImagesByEffectType 0x66f61,
 * freeAttackEffectImages 0x67039, getWeaponEffectDataIndex 0x66d61);
 * doc: fase0_efectos_particulas.md §4 + §38.
 * ===================================================================== */

/* loadAttackEffectImages 0x66ebc (port 1:1; getWeaponEffectDataIndex
 * 0x66d60 va por hook). Ver effectimg.h. */
void effectimg_load_for_weapon(EffectImgPool *m)
{
    int32_t wi;
    int k;

    if (m->get_weapon_index == 0)
        return;        /* hook sin cablear: desviación documentada */
    wi = m->get_weapon_index();                     /* 0x66eca */
    if (wi < 0)
        return;                                     /* 0x66ed4 */
    for (k = 0; k < EFFECTIMG_CUR_ROW; k++) {       /* 0x66ef0-f38 */
        int32_t tipo;
        int j;

        if (m->current_ids == 0)
            return;
        tipo = (int16_t)m->current_ids[wi * EFFECTIMG_CUR_ROW + k];
        if (tipo < 0)
            return;                                 /* 0x66ef6: CORTA */
        for (j = 0; j < EFFECTIMG_IDS_PER_TIPO; j++) {  /* 0x66f06-f32 */
            int32_t v;

            if (m->ids_per_tipo == 0)
                return;
            v = m->ids_per_tipo[tipo * EFFECTIMG_IDS_PER_TIPO + j];
            if (v < 0)
                break;                              /* 0x66f0c: otro tipo */
            if (m->handles[v] == 0) {
                char buf[0x40];

                memset(buf, 0, sizeof buf);         /* 0x66edc */
                snprintf(buf, sizeof buf, EFFECTIMG_FMT, v);
                m->create_image(&m->handles[v], buf);   /* 0x60280 */
            }
        }
    }
}

/* freeEffectImagesByEffectType 0x66f60 (port 1:1). Ver effectimg.h. */
void effectimg_release_weapon_tipo(EffectImgPool *m, int32_t tipo)
{
    int32_t marks[EFFECTIMG_IDS_PER_TIPO];
    int32_t count, i, a, b;

    memset(marks, 0, sizeof marks);                 /* 0x66f66-f6e */
    if (m->ids_per_tipo == 0)
        return;
    for (i = 0; i < EFFECTIMG_IDS_PER_TIPO; i++)    /* 0x66f7e-f8e */
        marks[i] = m->ids_per_tipo[tipo * EFFECTIMG_IDS_PER_TIPO + i];
    count = m->count;                               /* 0x66f90-f9a */
    for (i = 0; i < count; i++) {                   /* 0x66fe8-fec */
        const uint8_t *rec = (const uint8_t *)m->list[i];
        int32_t rtipo;

        if (rec == 0)
            continue;   /* guarda del port: el binario no la tiene */
        rtipo = (int32_t)ld32(rec);
        if (rtipo == tipo)
            return;      /* 0x66fa8: activo del tipo; SIN destroy NI fm=0 */
        /* CORRECCION A-V18: PRODUCTO CRUZADO — doble bucle anidado
         * (a exterior @0x66fd8/fe0 re-inicia b @0x66fe0; b interior
         * @0x66fb2-fd6): marks[a] = -1 si ids_activo[a] ==
         * ids[tipo*8+b] para CUALQUIER b del prefijo no-negativo
         * (blt @0x66fb6 ABORTA el scan b -> siguiente a), no
         * mismo-indice. 64 cmp por record. */
        for (a = 0; a < EFFECTIMG_IDS_PER_TIPO; a++) {  /* 0x66fd8: r3=a*4 */
            for (b = 0; b < EFFECTIMG_IDS_PER_TIPO; b++) { /* 0x66fb2: r2=b*4 */
                int32_t vb = m->ids_per_tipo[tipo * EFFECTIMG_IDS_PER_TIPO + b];
                int32_t va = m->ids_per_tipo[rtipo * EFFECTIMG_IDS_PER_TIPO + a];

                if (vb < 0)
                    break;                          /* 0x66fb6 → 0x66fd8 */
                if (va == vb)
                    marks[a] = -1;                  /* 0x66fc6-d0 */
            }
        }
    }
    for (a = 0; a < EFFECTIMG_IDS_PER_TIPO; a++) {  /* 0x66ff4-12 */
        int32_t v = marks[a];

        if (v < 0)
            continue;
        if (m->handles[v] != 0) {
            m->destroy_texture(m->handles[v]);      /* 0x6cc84 */
            m->handles[v] = 0;
        }
    }
    if (m->free_memory != 0)
        *m->free_memory = 0;                        /* 0x67014-1a */
}

/* freeAttackEffectImages 0x67038 (port 1:1). Ver effectimg.h. */
void effectimg_free_for_weapon(EffectImgPool *m, int32_t wi)
{
    int k;

    if (m->current_ids == 0)
        return;
    for (k = 0; k < EFFECTIMG_CUR_ROW; k++) {
        int32_t tipo = (int16_t)m->current_ids[wi * EFFECTIMG_CUR_ROW + k];

        if (tipo < 0)
            return;                                 /* 0x6704c: CORTA */
        effectimg_release_weapon_tipo(m, tipo);     /* 0x67050 */
    }
}
