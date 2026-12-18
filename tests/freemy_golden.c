/* freemy_golden.c — conductor dorado del clúster freeMy<Slot>
 * @0x58f28..0x59804 (u558, paperdoll.c). Espejo independiente:
 * tests/freemy_test.py.
 *
 * Comandos (slots en orden FreeEnv: helmet head body sword shield armor
 * righthand lefthand boots etclayer setanim):
 *   a <slot> <id> <ntex>  crea rec en la caché (como checkfree_golden)
 *   p <i> <typeId> <slot> <id>   pool[i]: byte0=typeId, slot id
 *   u <typeId> <slot> <id>       unidad bajo test: byte0, slot id
 *   f <slot>                     llama paperdoll_free_my_<slot>(unit, env)
 *
 * Tokens: DT <slot> <i> (textura), KF (knlFree), CF <slot> <id>
 * (checkAndFree invocado), S <val> (slot de la unidad tras el f).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "paperdoll.h"

static int g_nfree = 7;

static void hk_fp(int handle);

static void hk_cmf(unsigned char *u)
{
    PaperdollClearFieldEnv C;
    memset(&C, 0, sizeof C);
    C.free_particle = hk_fp;
    paperdoll_clear_my_field(u, &C);
}

static void hk_fp(int handle)
{
    printf("FP %d\n", handle);
}
#define POOL_N 40
#define STRIDE 0x1e0
#define CACHE_N 0x60

static PaperdollFreeEnv FE;
static PaperdollFreeMyEnv E;
static void *caches[11][CACHE_N];
static unsigned char pool[POOL_N * STRIDE];
static unsigned char unit[0x1e0];
static const int OFFS[11] = {6, 7, 8, 0xa, 0xb, 0xc, 0xd, 0xe, 0xf, 0x10, 4};

static int slot_index(const char *s)
{
    static const char *names[11] = {
        "helmet", "head", "body", "sword", "shield", "armor",
        "righthand", "lefthand", "boots", "etclayer", "setanim" };
    int i;

    for (i = 0; i < 11; i++)
        if (strcmp(s, names[i]) == 0)
            return i;
    return -1;
}

static void hk_destroy(void *tex)
{
    int i;

    for (i = 0; i < 11; i++) {
        int j;
        for (j = 0; j < CACHE_N; j++) {
            if (caches[i][j]) {
                int k;
                for (k = 0; k < 0x60; k++) {
                    void *t = *(void **)((unsigned char *)caches[i][j] + 4 +
                                         k * sizeof(void *));
                    if (t == tex) {
                        printf("DT %d %d\n", i, k);
                        return;
                    }
                }
            }
        }
    }
}

static void hk_free(void *p)
{
    (void)p;
    printf("KF\n");
}

static void alloc(int slot, int id, int ntex)
{
    unsigned char *rec = calloc(1, 0x400);
    int i;

    for (i = 0; i < ntex; i++) {
        void *t = (void *)(long)(0x1000 + i);
        memcpy(rec + 4 + i * sizeof(void *), &t, sizeof t);
    }
    caches[slot][id] = rec;
}

static void call(int slot)
{
    switch (slot) {
    case 0: paperdoll_free_my_helmet(unit, &E); break;
    case 1: paperdoll_free_my_head(unit, &E); break;
    case 2: paperdoll_free_my_body(unit, &E); break;
    case 3: paperdoll_free_my_sword(unit, &E); break;
    case 4: paperdoll_free_my_shield(unit, &E); break;
    case 5: paperdoll_free_my_armor(unit, &E); break;
    case 6: paperdoll_free_my_righthand(unit, &E); break;
    case 7: paperdoll_free_my_lefthand(unit, &E); break;
    case 8: paperdoll_free_my_boots(unit, &E); break;
    case 9: paperdoll_free_my_etclayer(unit, &E); break;
    case 10: paperdoll_free_my_anim(unit, &E); break;
    }
    if (FE.last_slot >= 0 && FE.last_id >= 0) {
        printf("CF %d %d\n", FE.last_slot, FE.last_id);
        FE.last_slot = -1;
        FE.last_id = -1;
    }
}

int main(void)
{
    char line[256];
    char slot[32];
    int a, b, c;

    memset(&FE, 0, sizeof FE);
    memset(&E, 0, sizeof E);
    FE.helmet_cache = caches[0];
    FE.head_cache = caches[1];
    FE.body_cache = caches[2];
    FE.sword_cache = caches[3];
    FE.shield_cache = caches[4];
    FE.armor_cache = caches[5];
    FE.righthand_cache = caches[6];
    FE.lefthand_cache = caches[7];
    FE.boots_cache = caches[8];
    FE.etclayer_cache = caches[9];
    FE.setanim_cache = caches[10];
    FE.destroy_texture = hk_destroy;
    FE.knl_free = hk_free;
    FE.last_slot = -1;
    FE.last_id = -1;
    E.pool = pool;
    E.free_env = &FE;

    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n')
            continue;
        if (sscanf(line, "a %31s %i %i", slot, &a, &b) == 3) {
            int s = slot_index(slot);
            if (s < 0)
                printf("BAD\n");
            else
                alloc(s, a, b);
        } else if (sscanf(line, "p %i %i %31s %i", &a, &b, slot, &c) == 4) {
            int s = slot_index(slot);
            unsigned char *p;

            if (s < 0 || a < 0 || a >= POOL_N) {
                printf("BAD\n");
                continue;
            }
            p = pool + a * STRIDE;
            p[0] = (unsigned char)b;
            p[OFFS[s]] = (unsigned char)c;
            p[OFFS[s] + 1] = (unsigned char)(c >> 8);
        } else if (sscanf(line, "u %i %31s %i", &a, slot, &b) == 3) {
            int s = slot_index(slot);

            if (s < 0) {
                printf("BAD\n");
                continue;
            }
            memset(unit, 0, sizeof unit);
            unit[0] = (unsigned char)a;
            unit[OFFS[s]] = (unsigned char)b;
            unit[OFFS[s] + 1] = (unsigned char)(b >> 8);
        } else if (sscanf(line, "h %i", &a) == 1) {
            unit[0x1dc] = (unsigned char)a;
            unit[0x1dd] = (unsigned char)(a >> 8);
            unit[0x1de] = (unsigned char)(a >> 16);
            unit[0x1df] = (unsigned char)(a >> 24);
        } else if (line[0] == 'c') {
            int k;
            hk_cmf(unit);
            printf("Q");
            for (k = 0; k < 0x1e0; k++)
                printf(" %d", unit[k]);
            printf("\n");
        } else if (line[0] == 'r') {
            PaperdollReturnPoolEnv R;
            memset(&R, 0, sizeof R);
            R.free_my = E;
            R.clear_my_field = hk_cmf;
            R.n_free_memory = &g_nfree;
            paperdoll_return_unit_to_pool(unit, &R);
            printf("Z %d\n", g_nfree);
        } else if (sscanf(line, "f %31s", slot) == 1) {
            int s = slot_index(slot);

            if (s < 0) {
                printf("BAD\n");
                continue;
            }
            call(s);
            if (s == 2 || s == 10)
                printf("S %d\n", unit[OFFS[s]] | (unit[OFFS[s] + 1] << 8));
            else
                printf("S %d\n", unit[OFFS[s]]);
        }
    }
    return 0;
}
