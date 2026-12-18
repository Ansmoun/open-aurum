/* loadmy_golden.c — conductor dorado del clúster loadMy<Slot>
 * @0x59120..0x592a2 (u556, paperdoll.c). Lee comandos por stdin e
 * imprime traza determinista; el espejo independiente es
 * tests/loadmy_test.py.
 *
 * Comandos:
 *   b <off> <val>            unit[off] = val (byte crudo, 0x12 bytes)
 *   w <off> <val>            halfword en off = val
 *   <slot> <off>             llama paperdoll_load_my_<slot>(unit+off)
 *                            slot: helmet head body sword shield anim
 *                            armor righthand lefthand boots etclayer
 *
 * Tokens de traza (en orden de llamada):
 *   CC <slot> <id>       hook checkAndCreate (slot 0..10)
 *   E <cc> <slot> <id>   estado del env tras cada llamada
 */
#include <stdio.h>
#include <string.h>

#include "paperdoll.h"

static PaperdollLoadEnv E;
static unsigned char unit[0x12];

static void hk_cc(int id)
{
    printf("CC %d %d\n", E.last_slot, id);
}

static void reset(void)
{
    memset(unit, 0, sizeof unit);
    memset(&E, 0, sizeof E);
    E.check_create_helmet = hk_cc;
    E.check_create_head = hk_cc;
    E.check_create_body = hk_cc;
    E.check_create_sword = hk_cc;
    E.check_create_shield = hk_cc;
    E.check_create_armor = hk_cc;
    E.check_create_righthand = hk_cc;
    E.check_create_lefthand = hk_cc;
    E.check_create_boots = hk_cc;
    E.check_create_etclayer = hk_cc;
    E.check_create_setanim = hk_cc;
}

static int call_slot(const char *s, int off)
{
    const unsigned char *u = unit;

    (void)off;

    if (strcmp(s, "helmet") == 0)
        paperdoll_load_my_helmet(u, &E);
    else if (strcmp(s, "head") == 0)
        paperdoll_load_my_head(u, &E);
    else if (strcmp(s, "body") == 0)
        paperdoll_load_my_body(u, &E);
    else if (strcmp(s, "sword") == 0)
        paperdoll_load_my_sword(u, &E);
    else if (strcmp(s, "shield") == 0)
        paperdoll_load_my_shield(u, &E);
    else if (strcmp(s, "anim") == 0)
        paperdoll_load_my_anim(u, &E);
    else if (strcmp(s, "armor") == 0)
        paperdoll_load_my_armor(u, &E);
    else if (strcmp(s, "righthand") == 0)
        paperdoll_load_my_righthand(u, &E);
    else if (strcmp(s, "lefthand") == 0)
        paperdoll_load_my_lefthand(u, &E);
    else if (strcmp(s, "boots") == 0)
        paperdoll_load_my_boots(u, &E);
    else if (strcmp(s, "etclayer") == 0)
        paperdoll_load_my_etclayer(u, &E);
    else
        return 0;
    printf("E %d %d %d\n", E.cc_count, E.last_slot, E.last_id);
    return 1;
}

int main(void)
{
    char line[256];
    char slot[32];
    int off, v;

    reset();
    while (fgets(line, sizeof line, stdin)) {
        if (line[0] == '\n')
            continue;
        if (sscanf(line, "b %i %i", &off, &v) == 2 && off >= 0 &&
            off < 0x12) {
            unit[off] = (unsigned char)v;
        } else if (sscanf(line, "w %i %i", &off, &v) == 2 && off >= 0 &&
                   off + 1 < 0x12) {
            unit[off] = (unsigned char)v;
            unit[off + 1] = (unsigned char)(v >> 8);
        } else if (sscanf(line, "%31s %i", slot, &off) == 2) {
            if (!call_slot(slot, off))
                printf("BAD\n");
        }
    }
    return 0;
}
