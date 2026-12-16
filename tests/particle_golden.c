/* Golden de particle.c (initParticleEffectObject @0x67a5c,
 * createParticleObject @0x67b50, freeParticleObjectUsingIndex @0x67c10,
 * releaseAllParticleObjects @0x67c28, loadAllParticleImages @0x67c7c,
 * freeAllParticleImages @0x67ce0 — ELF). Driver stdin-driven: el test
 * python compara contra un espejo independiente (semantica del asm).
 *
 * Comandos:
 *   init              initParticleEffectObject
 *   dinit             data = copia escribible de particle_data_default
 *   pdw <i> <v>       data_buf[i] = v (poke de g_anParticleData)
 *   create <a> <b> <c> <tipo> <flag>  createParticleObject -> "CR <r>"
 *   ss <i> <v>        obj[i][0xc] = v (poke de slot)
 *   ct <v>            count = v (poke)
 *   sf <v>            sort_flag = v (poke)
 *   slot <i>          -> "SL <v>"   (u32 obj[0xc])
 *   killb <i>         -> "KB <v>"   (u8 obj[0x18])
 *   head <i>          -> "HD <v0> <v4> <v8> <v10> <v14> <v19> <v1c>"
 *   cls <i> <k>       -> "CB <v>"   (byte obj-8+k*0x28, quirk desfase)
 *   freep <i>         freeParticleObjectUsingIndex -> "FP"
 *   release           releaseAllParticleObjects -> "RL"
 *   count             -> "CT <v>"
 *   list <i>          -> "LI <idx|-1>"  (m_pstParticle[i])
 *   loadimg           loadAllParticleImages -> "LD"
 *   freeimg           freeAllParticleImages -> "FD"
 *   img <i>           -> "IM <v>"   (m_cParticleEffectImage[i])
 *   ci <i> <v>        images[i] = v (poke)
 *   dc                -> "DC <n>"   (destroy_count)
 *   fm                -> "FM <v>"   (*free_memory)
 *   dump              -> "count <v>" / "sort <v>" / "imgs <n>"
 * B-M5.2 (updateAllParticleObject 0x67d14):
 *   env <cx> <cy> <dx> <dy> <sw> <sh> <gc>  globals de entorno
 *   diagw <w0..w7> / fanw <w0..w5>    tablas de oleada
 *   rngq <v...> / rateq <v...>        colas de azar (getRandom/decide)
 *   sp <i> <j> <off> <v> / spb ...    poke u32/byte en sub
 *   op <i> <off> <v> / opb <i> <off> <v>  poke en container
 *   upd                               particle_update_all -> "UP"
 *   subd <i> <j>   -> "SD est x y dx dy vel gate img timer vida"
 *   objd <i>       -> "OD tipo defrow key ox oy kill arg6 nsubs"
 *   order          -> "OR idx..." (orden de la lista de activos)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "particle.h"

static ParticlePool env;
static ParticlePool *m = &env;

static uint32_t data_buf[PARTICLE_DATA_WORDS];
static uint32_t fake_free_mem = 0x1234abcd;
static uint32_t diag_buf[8], fan_buf[6];
static int rng_q[512], rng_n, rng_i;
static int rate_q[512], rate_n, rate_i;

/* tablas de dibujo (B-M5.3) + registro de llamadas GRP */
static void *imgtab[37];
static uint32_t imgdata[37 * 4];
static char dlog[256][128];
static int dlog_n;

static void rec_alpha(void *ud, int a)
{
    (void)ud;
    snprintf(dlog[dlog_n], sizeof dlog[0], "AL %d", a);
    dlog_n = (dlog_n + 1) % 256;
}

static void rec_draw(void *ud, int x, int y, int w, int h,
                     const void *img, int srcx, int srcy, int p8,
                     int p9, const void *entry)
{
    int imgidx = (int)((uintptr_t)img - 0x1000);
    int eidx = (int)(((const uint32_t *)entry - imgdata) / 4);

    (void)ud;
    snprintf(dlog[dlog_n], sizeof dlog[0],
             "DL %d %d %d %d %d %d %d %d %d %d", x, y, w, h, imgidx,
             srcx, srcy, p8, p9, eidx);
    dlog_n = (dlog_n + 1) % 256;
}

static int hook_rng(int n)
{
    if (rng_i >= rng_n)
        return 0;
    return rng_q[rng_i++] % (n > 0 ? n : 1);
}

static int hook_rate(int n)
{
    (void)n;
    if (rate_i >= rate_n)
        return 0;
    return rate_q[rate_i++];
}

static char *tok(void)
{
    return strtok(0, " \t\r\n");
}

static long num(void)
{
    char *t = tok();

    return t ? strtol(t, 0, 0) : 0;
}

static int mk_image(uint32_t *slot, const char *path)
{
    int n = 0;

    sscanf(path, "res/img/particle/particle_%d.png", &n);
    *slot = 0x5a0000u + (uint32_t)n;
    m->create_image_count++;
    m->last_create_index = n;
    snprintf(m->last_path, sizeof m->last_path, "%s", path);
    return 0;
}

static void rm_texture(uint32_t tex)
{
    m->destroy_count++;
    m->last_destroy_tex = tex;
}

static uint8_t *obj_at(int idx)
{
    return m->pool + (size_t)idx * PARTICLE_OBJ_SIZE;
}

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

int main(void)
{
    char line[256];

    memset(m, 0, sizeof *m);
    m->create_image = mk_image;
    m->destroy_texture = rm_texture;
    m->free_memory = &fake_free_mem;
    m->get_random = hook_rng;
    m->decide_rate = hook_rate;
    while (fgets(line, sizeof line, stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c)
            continue;
        if (!strcmp(c, "init")) {
            particle_init(m);
        } else if (!strcmp(c, "dinit")) {
            memcpy(data_buf, particle_data_default,
                   sizeof data_buf);
            m->data = data_buf;
            memset(imgtab, 0, sizeof imgtab);
            memset(imgdata, 0, sizeof imgdata);
            m->image_table = imgtab;
            m->image_data = imgdata;
            m->draw_hook = rec_draw;
            m->alpha_hook = rec_alpha;
            dlog_n = 0;
        } else if (!strcmp(c, "gent")) {
            long i = num();

            imgdata[i * 4] = (uint32_t)num();
            imgdata[i * 4 + 1] = (uint32_t)num();
            imgdata[i * 4 + 2] = (uint32_t)num();
            imgdata[i * 4 + 3] = (uint32_t)num();
        } else if (!strcmp(c, "gimg")) {
            long i = num(), p = num();

            imgtab[i] = p ? (void *)(uintptr_t)(0x1000 + i) : 0;
        } else if (!strcmp(c, "gopt")) {
            m->graphic_option = (int)num();
        } else if (!strcmp(c, "drw")) {
            particle_draw_object(m, obj_at((int)num()));
            printf("DW\n");
        } else if (!strcmp(c, "dlogclr")) {
            dlog_n = 0;
        } else if (!strcmp(c, "dlog")) {
            int k;

            for (k = 0; k < dlog_n; k++)
                printf("%s\n", dlog[k]);
        } else if (!strcmp(c, "pdw")) {
            long i = num();

            data_buf[i] = (uint32_t)num();
        } else if (!strcmp(c, "create")) {
            long a = num(), b = num(), cc = num(), t = num(), f = num();

            printf("CR %d\n", particle_create(m, (uint32_t)a,
                                              (uint32_t)b, (uint8_t)cc,
                                              (uint32_t)t, (uint8_t)f));
        } else if (!strcmp(c, "ss")) {
            long i = num();
            uint32_t v = (uint32_t)num();

            st32(obj_at(i) + 0xc, v);
        } else if (!strcmp(c, "ct")) {
            m->count = (int32_t)num();
        } else if (!strcmp(c, "sf")) {
            m->sort_flag = (uint8_t)num();
        } else if (!strcmp(c, "slot")) {
            printf("SL %u\n", ld32(obj_at(num()) + 0xc));
        } else if (!strcmp(c, "killb")) {
            printf("KB %u\n", obj_at(num())[0x18]);
        } else if (!strcmp(c, "head")) {
            const uint8_t *o = obj_at(num());

            printf("HD %u %u %u %u %u %u %u\n", ld32(o), ld32(o + 4),
                   o[8], ld32(o + 0x10), ld32(o + 0x14), o[0x19],
                   ld32(o + 0x1c));
        } else if (!strcmp(c, "cls")) {
            long i = num(), k = num();
            /* direccion identica a class_at del .c: pool +
             * idx*0x660 + k*0x28 - 8 (frontera pst_list/pool). */
            const uint8_t *p = m->pool + (size_t)i * PARTICLE_OBJ_SIZE
                               + (size_t)k * 0x28 - 8;

            printf("CB %u\n", *p);
        } else if (!strcmp(c, "freep")) {
            particle_free_using_index(m, (int)num());
            printf("FP\n");
        } else if (!strcmp(c, "release")) {
            particle_release_all(m);
            printf("RL\n");
        } else if (!strcmp(c, "count")) {
            printf("CT %d\n", m->count);
        } else if (!strcmp(c, "list")) {
            uintptr_t p = m->pst_list[num()];

            if (p == 0)
                printf("LI -1\n");
            else
                printf("LI %d\n", (int)((p - (uintptr_t)m->pool)
                                        / PARTICLE_OBJ_SIZE));
        } else if (!strcmp(c, "loadimg")) {
            particle_load_images(m);
            printf("LD\n");
        } else if (!strcmp(c, "freeimg")) {
            particle_free_images(m);
            printf("FD\n");
        } else if (!strcmp(c, "img")) {
            printf("IM %u\n", m->images[num()]);
        } else if (!strcmp(c, "ci")) {
            long i = num();

            m->images[i] = (uint32_t)num();
        } else if (!strcmp(c, "dc")) {
            printf("DC %d\n", m->destroy_count);
        } else if (!strcmp(c, "fm")) {
            printf("FM %u\n", *m->free_memory);
        } else if (!strcmp(c, "env")) {
            m->camera_x = (int32_t)num();
            m->camera_y = (int32_t)num();
            m->disp_x = (int32_t)num();
            m->disp_y = (int32_t)num();
            m->screen_w = (int32_t)num();
            m->screen_h = (int32_t)num();
            m->game_counter = (uint32_t)num();
        } else if (!strcmp(c, "diagw")) {
            int k;

            for (k = 0; k < 8; k++)
                diag_buf[k] = (uint32_t)num();
            m->diagonal_direction = diag_buf;
        } else if (!strcmp(c, "fanw")) {
            int k;

            for (k = 0; k < 6; k++)
                fan_buf[k] = (uint32_t)num();
            m->fan_shape_direction = fan_buf;
        } else if (!strcmp(c, "rngq")) {
            rng_n = rng_i = 0;
            while ((c = tok()))
                rng_q[rng_n++] = (int)strtol(c, 0, 0);
        } else if (!strcmp(c, "rateq")) {
            rate_n = rate_i = 0;
            while ((c = tok()))
                rate_q[rate_n++] = (int)strtol(c, 0, 0);
        } else if (!strcmp(c, "sp")) {
            long i = num(), j = num(), off = num();
            uint32_t v = (uint32_t)num();

            st32(obj_at((int)i) + 0x20 + (size_t)j * 0x28 + (size_t)off, v);
        } else if (!strcmp(c, "spb")) {
            long i = num(), j = num(), off = num();
            uint32_t v = (uint32_t)num();

            obj_at((int)i)[0x20 + (size_t)j * 0x28 + (size_t)off] = (uint8_t)v;
        } else if (!strcmp(c, "op")) {
            long i = num(), off = num();
            uint32_t v = (uint32_t)num();

            st32(obj_at((int)i) + (size_t)off, v);
        } else if (!strcmp(c, "opb")) {
            long i = num(), off = num();
            uint32_t v = (uint32_t)num();

            obj_at((int)i)[off] = (uint8_t)v;
        } else if (!strcmp(c, "upd")) {
            particle_update_all(m);
            printf("UP\n");
        } else if (!strcmp(c, "subd")) {
            long i = num(), j = num();
            const uint8_t *sb = obj_at((int)i) + 0x20 + (size_t)j * 0x28;

            printf("SD %d %d %d %d %d %d %u %u %u %d\n",
                   (int)(int8_t)sb[0], (int32_t)ld32(sb + 4),
                   (int32_t)ld32(sb + 8), (int32_t)ld32(sb + 0xc),
                   (int32_t)ld32(sb + 0x10), (int32_t)ld32(sb + 0x14),
                   sb[0x18], ld32(sb + 0x1c), ld32(sb + 0x20),
                   (int32_t)ld32(sb + 0x24));
        } else if (!strcmp(c, "objd")) {
            const uint8_t *o = obj_at(num());

            printf("OD %u %u %d %d %d %u %u %u\n", ld32(o), ld32(o + 4),
                   (int32_t)ld32(o + 0xc), (int32_t)ld32(o + 0x10),
                   (int32_t)ld32(o + 0x14), o[0x18], o[0x19],
                   ld32(o + 0x1c));
        } else if (!strcmp(c, "order")) {
            int k;

            printf("OR");
            for (k = 0; k < m->count; k++) {
                uintptr_t p = m->pst_list[k];

                if (p == 0)
                    printf(" -1");
                else
                    printf(" %d", (int)((p - (uintptr_t)m->pool)
                                        / PARTICLE_OBJ_SIZE));
            }
            printf("\n");
        } else if (!strcmp(c, "dump")) {
            int i, nz = 0;

            for (i = 0; i < PARTICLE_IMG_COUNT; i++)
                if (m->images[i])
                    nz++;
            printf("count %d\n", m->count);
            printf("sort %u\n", m->sort_flag);
            printf("imgs %d\n", nz);
        }
    }
    return 0;
}
