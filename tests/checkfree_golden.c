/* checkfree_golden.c — conductor dorado del clúster checkAndFree<Slot>
 * @0x43730..0x44d58 (u557, paperdoll.c). Espejo independiente:
 * tests/checkfree_test.py.
 *
 * Comandos:
 *   a <slot> <id> <ntex>  crea rec en la caché del slot con ntex
 *                         texturas no nulas (0x1000+i) en rec+4+i*4
 *   f <slot> <id>         llama paperdoll_check_and_free_<slot>(id, env)
 *
 * Tokens de traza (en orden):
 *   D <slot> <i>    textura destruida (hook destroy_texture)
 *   F <slot>        knl_free del record
 *   R <ret>         retorno de la función
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "paperdoll.h"

#define CACHE_N 0x60

static PaperdollFreeEnv E;
static void *caches[11][CACHE_N];
static void *frees[64];
static int nfrees;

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
                        printf("D %d %d\n", i, k);
                        return;
                    }
                }
            }
        }
    }
}

static void hk_free(void *p)
{
    frees[nfrees++] = p;
    printf("F %d\n", E.last_slot);
}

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

static int call(int slot, int id)
{
    int ret;

    switch (slot) {
    case 0: ret = paperdoll_check_and_free_helmet(id, &E); break;
    case 1: ret = paperdoll_check_and_free_head(id, &E); break;
    case 2: ret = paperdoll_check_and_free_body(id, &E); break;
    case 3: ret = paperdoll_check_and_free_sword(id, &E); break;
    case 4: ret = paperdoll_check_and_free_shield(id, &E); break;
    case 5: ret = paperdoll_check_and_free_armor(id, &E); break;
    case 6: ret = paperdoll_check_and_free_righthand(id, &E); break;
    case 7: ret = paperdoll_check_and_free_lefthand(id, &E); break;
    case 8: ret = paperdoll_check_and_free_boots(id, &E); break;
    case 9: ret = paperdoll_check_and_free_etclayer(id, &E); break;
    case 10: ret = paperdoll_check_and_free_setanim(id, &E); break;
    default: return 0;
    }
    if (slot == 10 && ret != 0)
        printf("R REC\n");  /* ret = puntero del rec liberado */
    else
        printf("R %d\n", ret);
    return 1;
}

int main(void)
{
    char line[256];
    char slot[32];
    int id, ntex;

    memset(&E, 0, sizeof E);
    E.helmet_cache = caches[0];
    E.head_cache = caches[1];
    E.body_cache = caches[2];
    E.sword_cache = caches[3];
    E.shield_cache = caches[4];
    E.armor_cache = caches[5];
    E.righthand_cache = caches[6];
    E.lefthand_cache = caches[7];
    E.boots_cache = caches[8];
    E.etclayer_cache = caches[9];
    E.setanim_cache = caches[10];
    E.destroy_texture = hk_destroy;
    E.knl_free = hk_free;

    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n')
            continue;
        if (sscanf(line, "a %31s %i %i", slot, &id, &ntex) == 3) {
            int s = slot_index(slot);
            if (s < 0 || id < 0 || id >= CACHE_N)
                printf("BAD\n");
            else
                alloc(s, id, ntex);
        } else if (sscanf(line, "f %31s %i", slot, &id) == 2) {
            int s = slot_index(slot);
            if (s < 0 || id < 0 || id >= CACHE_N)
                printf("BAD\n");
            else if (!call(s, id))
                printf("BAD\n");
        }
    }
    return 0;
}
