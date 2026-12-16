/* Golden de effectimg.c (sistema de imágenes de efectos, B-M5.4:
 * init 0x66b80, makeEffect 0x66c64 + loader 0x66be0, precarga 0x66ce8,
 * set/get current 0x66d50/0x66d60, release por tipo 0x66d70, freeAll
 * 0x66e84 — ELF). Driver stdin-driven: el test python compara contra
 * un espejo independiente (semántica del asm).
 *
 * Comandos:
 *   init                effectimg_init (0x66b80)
 *   ids <tipo> <id0>..  inyecta los 8 ids del tipo (tabla 0x79d9c)
 *   currow <v0>..<v40>  inyecta la fila 0 de la tabla current (0x79448)
 *   setcur <v>          *(0x79da0) = v
 *   getcur              imprime "GC <v>"
 *   fm <v>              g_nFreeMemory = v
 *   make <x> <y> <capa> <dir> <tipo> <a6>  -> "MK <ret>"
 *   preload             -> "PL"
 *   rel <idx>           release por tipo con rec del pool -> "RL"
 *   freeall             -> "FA"
 *   gwidx <v>           getWeaponEffectDataIndex hook -> v
 *   loadw               loadAttackEffectImages 0x66ebc -> "LW"
 *   relwt <tipo>        freeEffectImagesByEffectType 0x66f60 -> "RW"
 *   freew <wi>          freeAttackEffectImages 0x67038 -> "FW"
 *   initm               initEffectObject 0x67ad0 -> "IM <pcalls> <S0> <S5>"
 *   tick                updateAllEffectObject 0x67060 -> "TK"
 *   lsthack <i> <v>     list[i] = v ? &recs[v] : 0 (pokes de quirk NULL)
 *   lstd                "LS <i> <val>" x32 (valores crudos de la lista)
 *   flag                "FG <flag>"
 *   cnt                 "CN <count>"
 *   recd <i>            "RD <tipo> <capa> <dir> <idx> <x> <y> <frame> <a6>"
 *   hdz                 handles no nulos: "HZ <id> <handle>" por cada uno
 *   dlog                vuelca el registro de llamadas GRP (CI/DT)
 *   dlogclr             limpia el registro
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "effectimg.h"

static EffectImgPool env;
static EffectImgPool *m = &env;
static int32_t fm_val = 0x1234abcd;
static int32_t ids_buf[64 * 8];
static int16_t cur_buf[41];
static int32_t s_buf[6];
static int pcalls;
static char dlog[1024][64];
static int dlog_n;

static int mk_image(uint32_t *slot, const char *path)
{
    int id = -1;

    sscanf(path, "res/img/effect/effect_%d.png", &id);
    *slot = 0x5b0000u + (uint32_t)id;
    m->create_count++;
    m->last_create_id = id;
    if (dlog_n < 1024)
        snprintf(dlog[dlog_n++], sizeof dlog[0], "CI %d", id);
    return 0;
}

static void rm_texture(uint32_t tex)
{
    m->destroy_count++;
    m->last_destroy_tex = tex;
    if (dlog_n < 1024)
        snprintf(dlog[dlog_n++], sizeof dlog[0], "DT %u", tex);
}

static void init_particle_hook(void)
{
    pcalls++;
}

static int32_t gwidx_ret;

static int32_t gwidx_hook(void)
{
    return gwidx_ret;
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

static uint32_t ld32(const uint8_t *p)
{
    uint32_t v;

    memcpy(&v, p, 4);
    return v;
}

int main(void)
{
    char line[512];

    while (fgets(line, sizeof line, stdin)) {
        char *c = strtok(line, " \t\r\n");

        if (!c || c[0] == '#')
            continue;
        if (!strcmp(c, "init")) {
            memset(m, 0, sizeof *m);
            m->create_image = mk_image;
            m->destroy_texture = rm_texture;
            m->ids_per_tipo = ids_buf;
            m->current_ids = cur_buf;
            m->free_memory = &fm_val;
            memset(ids_buf, 0xff, sizeof ids_buf);
            memset(cur_buf, 0xff, sizeof cur_buf);
            pcalls = 0;
            effectimg_init(m);
        } else if (!strcmp(c, "initm")) {
            int k;

            for (k = 0; k < 6; k++)
                s_buf[k] = 0x2a2a2a2a;
            m->create_image = mk_image;
            m->destroy_texture = rm_texture;
            m->screen_S = s_buf;
            m->init_particle = init_particle_hook;
            m->free_memory = &fm_val;
            effectimg_init_master(m);
            printf("IM %d %u %u\n", pcalls, (uint32_t)s_buf[0],
                   (uint32_t)s_buf[5]);
        } else if (!strcmp(c, "tick")) {
            effectimg_tick_all(m);
            printf("TK\n");
        } else if (!strcmp(c, "lsthack")) {
            long i = num(), v = num();

            m->list[i] = v ? (uintptr_t)m->recs[v] : 0;
        } else if (!strcmp(c, "lstd")) {
            int i;

            for (i = 0; i < EFFECTIMG_POOL_OBJS; i++)
                printf("LS %d %lu\n", i, (unsigned long)m->list[i]);
        } else if (!strcmp(c, "flag")) {
            printf("FG %d\n", m->flag_79d98);
        } else if (!strcmp(c, "gwidx")) {
            gwidx_ret = (int32_t)num();
            m->get_weapon_index = gwidx_hook;
        } else if (!strcmp(c, "loadw")) {
            effectimg_load_for_weapon(m);
            printf("LW\n");
        } else if (!strcmp(c, "relwt")) {
            effectimg_release_weapon_tipo(m, (int32_t)num());
            printf("RW\n");
        } else if (!strcmp(c, "freew")) {
            effectimg_free_for_weapon(m, (int32_t)num());
            printf("FW\n");
        } else if (!strcmp(c, "ids")) {
            long tipo = num();
            int k;

            for (k = 0; k < 8; k++)
                ids_buf[tipo * 8 + k] = (int32_t)num();
        } else if (!strcmp(c, "currow")) {
            int k;

            for (k = 0; k < 41; k++)
                cur_buf[k] = (int16_t)num();
        } else if (!strcmp(c, "setcur")) {
            effectimg_set_current(m, (int32_t)num());
        } else if (!strcmp(c, "getcur")) {
            printf("GC %d\n", effectimg_get_current(m));
        } else if (!strcmp(c, "fm")) {
            fm_val = (int32_t)num();
        } else if (!strcmp(c, "make")) {
            long x = num(), y = num(), capa = num(), dir = num();
            long tipo = num(), a6 = num();

            printf("MK %d\n", effectimg_make(m, (int32_t)x, (int32_t)y,
                                             (uint8_t)capa, (uint8_t)dir,
                                             (int32_t)tipo, (int32_t)a6));
        } else if (!strcmp(c, "preload")) {
            effectimg_preload_all(m);
            printf("PL\n");
        } else if (!strcmp(c, "rel")) {
            long idx = num();

            effectimg_release_tipo(m, m->recs[idx]);
            printf("RL\n");
        } else if (!strcmp(c, "freeall")) {
            effectimg_free_all(m);
            printf("FA\n");
        } else if (!strcmp(c, "cnt")) {
            printf("CN %d\n", m->count);
        } else if (!strcmp(c, "fmv")) {
            printf("FM %d\n", fm_val);
        } else if (!strcmp(c, "recd")) {
            const uint8_t *r = m->recs[num()];
            int32_t capa = r[4], dir = r[5];

            printf("RD %d %d %d %d %d %d %u %u\n",
                   (int32_t)ld32(r), capa, dir,
                   (int32_t)ld32(r + 8), (int32_t)ld32(r + 0xc),
                   (int32_t)ld32(r + 0x10), ld32(r + 0x24),
                   ld32(r + 0x28));
        } else if (!strcmp(c, "hdz")) {
            int i;

            for (i = 0; i < EFFECTIMG_HANDLES; i++)
                if (m->handles[i])
                    printf("HZ %d %u\n", i, m->handles[i]);
        } else if (!strcmp(c, "dlogclr")) {
            dlog_n = 0;
        } else if (!strcmp(c, "dlog")) {
            int k;

            for (k = 0; k < dlog_n; k++)
                printf("%s\n", dlog[k]);
        }
    }
    return 0;
}
