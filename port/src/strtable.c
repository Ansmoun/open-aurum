#include "strtable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gamedata.h"
#include "strtable_data.h"

/* Busqueda binaria: STRTABLE se emite ordenado por num
 * (tools/extract_strings.py). */
const char *strtable_get(int num)
{
    int lo = 0, hi = STRTABLE_N - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (STRTABLE[mid].num == num)
            return STRTABLE[mid].text;
        if (STRTABLE[mid].num < num)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return NULL;
}

/* HERO_0 -> -1, HERO_1 -> -2, HERO_2 -> -3 (tools/extract_strings.py). */
const char *strtable_get_hero_feature(int sel)
{
    if (sel < 0 || sel > 2)
        return NULL;
    return strtable_get(-(sel + 1));
}

const char *strtable_get_key(const char *key)
{
    if (!key)
        return NULL;
    if (strncmp(key, "KEY_STR_", 8) == 0)
        key += 8;
    if (!*key)
        return NULL;
    return strtable_get(atoi(key));
}

const char *strtable_get_map_name(int map_id, char *buf, int cap)
{
    if (map_id < 0 || (size_t)map_id * 0x31 + 0x31 > sizeof MAP_NAME)
        return NULL;
    const char *rec = (const char *)(MAP_NAME + (size_t)map_id * 0x31);
    const char *resolved = strtable_get_key(rec);
    if (resolved) {
        snprintf(buf, cap, "%s", resolved);
        return buf;
    }
    /* texto crudo UTF-8 (records finales de la tabla). */
    const void *z = memchr(rec, 0, 0x31);
    size_t n = z ? (size_t)((const char *)z - rec) : 0x31;
    if (n >= (size_t)cap)
        n = (size_t)cap - 1;
    memcpy(buf, rec, n);
    buf[n] = 0;
    return buf;
}
