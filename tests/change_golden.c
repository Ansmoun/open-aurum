/* change_golden.c — conductor dorado del clúster change<Slot>
 * @0x597c4..0x5991a (u562, paperdoll.c). Espejo independiente:
 * tests/change_test.py.
 *
 * Comandos (slots en orden: helmet head body sword shield armor
 * righthand lefthand boots etclayer setanim):
 *   a <slot> <id> <ntex>  crea rec en la caché (como freemy_golden)
 *   p <i> <typeId> <slot> <id>   pool[i]: byte0=typeId, slot id
 *   u <typeId> <slot> <id>       unidad bajo test: byte0, slot id
 *   c <slot> <newid>             llama paperdoll_change_<slot>(unit, newid)
 *
 * Tokens: DT <slot> <i> (textura), KF (knlFree), CF <slot> <id>
 * (checkAndFree del free), CC <slot> <id> (checkAndCreate del load),
 * S <b0> <b1> (bytes crudos del slot tras el change).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "paperdoll.h"

#define POOL_N 40
#define STRIDE 0x1e0
#define CACHE_N 0x60

static PaperdollFreeEnv FE;
static PaperdollLoadEnv LE;
static PaperdollFreeMyEnv FM;
static PaperdollChangeEnv CH;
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

static void hk_cc(int id)
{
    printf("CC %d %d\n", LE.last_slot, id);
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

static void call_change(int slot, int new_id)
{
    switch (slot) {
    case 0: paperdoll_change_helmet(unit, new_id, &CH); break;
    case 1: paperdoll_change_head(unit, new_id, &CH); break;
    case 2: paperdoll_change_body(unit, new_id, &CH); break;
    case 3: paperdoll_change_sword(unit, new_id, &CH); break;
    case 4: paperdoll_change_shield(unit, new_id, &CH); break;
    case 5: paperdoll_change_armor(unit, new_id, &CH); break;
    case 6: paperdoll_change_righthand(unit, new_id, &CH); break;
    case 7: paperdoll_change_lefthand(unit, new_id, &CH); break;
    case 8: paperdoll_change_boots(unit, new_id, &CH); break;
    case 9: paperdoll_change_etclayer(unit, new_id, &CH); break;
    case 10: paperdoll_change_setanim(unit, new_id, &CH); break;
    }
    if (FE.last_slot >= 0 && FE.last_id >= 0) {
        printf("CF %d %d\n", FE.last_slot, FE.last_id);
        FE.last_slot = -1;
        FE.last_id = -1;
    }
    printf("S %d %d\n", unit[OFFS[slot]], unit[OFFS[slot] + 1]);
}

int main(void)
{
    char line[256];
    char slot[32];
    int a, b, c;

    memset(&FE, 0, sizeof FE);
    memset(&LE, 0, sizeof LE);
    memset(&FM, 0, sizeof FM);
    memset(&CH, 0, sizeof CH);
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
    LE.check_create_helmet = hk_cc;
    LE.check_create_head = hk_cc;
    LE.check_create_body = hk_cc;
    LE.check_create_sword = hk_cc;
    LE.check_create_armor = hk_cc;
    LE.check_create_shield = hk_cc;
    LE.check_create_righthand = hk_cc;
    LE.check_create_lefthand = hk_cc;
    LE.check_create_boots = hk_cc;
    LE.check_create_etclayer = hk_cc;
    LE.check_create_setanim = hk_cc;
    LE.last_slot = -1;
    LE.last_id = -1;
    FM.pool = pool;
    FM.free_env = &FE;
    CH.free_my = FM;
    CH.load = &LE;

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
        } else if (sscanf(line, "c %31s %i", slot, &a) == 2) {
            int s = slot_index(slot);

            if (s < 0)
                printf("BAD\n");
            else
                call_change(s, a);
        }
    }
    return 0;
}
