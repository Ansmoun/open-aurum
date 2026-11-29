#include "strtable.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "gamedata.h"
#include "strtable_es_data.h"

/* Idioma activo (settings.lang): 0=EN, 1=ES, 2=JP, 3=KO — MISMO codigo que
 * loadDialogBuffer @0x5a77c (dialog_scene_path: 0 EDIADATA, 1 SDIADATA,
 * 2 JDIADATA, resto diaData KO). Default EN (arsc default); rayapp lo fija
 * desde los settings persistidos al arrancar. */
static int g_lang;

void strtable_set_lang(int lang) { g_lang = lang; }
int strtable_get_lang(void) { return g_lang; }

/* Busqueda binaria en una tabla ordenada por num. */
static const char *table_get(const StrEntry *tab, int n, int num)
{
    int lo = 0, hi = n - 1;
    while (lo <= hi) {
        int mid = (lo + hi) / 2;
        if (tab[mid].num == num)
            return tab[mid].text;
        if (tab[mid].num < num)
            lo = mid + 1;
        else
            hi = mid - 1;
    }
    return NULL;
}

const char *strtable_get(int num)
{
    const char *s = NULL;
    if (g_lang == 1)
        s = table_get(STRTABLE_ES, STRTABLE_ES_N, num);   /* port (ver .h) */
    else if (g_lang == 2)
        s = table_get(STRTABLE_JA, STRTABLE_JA_N, num);   /* arsc 'ja' */
    else if (g_lang >= 3)
        s = table_get(STRTABLE_KO, STRTABLE_KO_N, num);   /* arsc 'ko' */
    /* fallback: EN (pool default del arsc); ES/JA/KO traen 2062 entradas
     * cada uno pero la tabla ES del port es solo la UI que usa el port. */
    if (!s)
        s = table_get(STRTABLE, STRTABLE_N, num);
    return s;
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
