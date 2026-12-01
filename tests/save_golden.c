/* save_golden.c — conductor dorado de la unidad 1 de save.c (M8, BRAVO):
 * primitivas writeData* (0x49404/0x49428/0x49470/0x498ec/0x49458/
 * 0x677bc/0x6a8f6/0x7370c), canISave @0x34614 y encapData @0x4cd5c.
 * Lee comandos por stdin e imprime traza determinista; el espejo
 * independiente es tests/save_test.py (formulas recalculadas en Python
 * desde el asm, sin llamar al C).
 *
 * Comandos:
 *   init                  resetea buffer (0x1000 a cero), pos=0
 *   pos <v>               fija el cursor
 *   setb <off> <v>        buf[off] = v (u8 crudo)
 *   byte <v>              save_write_data_byte -> "P <pos>"
 *   short <v>             save_write_data_short -> "P <pos>"
 *   int <v>               save_write_data_int -> "P <pos>"
 *   bool <v>              save_write_data_boolean -> "P <pos>"
 *   qs <b> <s>            quickslot {s8 b; s16 s;} -> "P <pos>"
 *   buff <b0> <i4> <i8>   writeDataBuff -> "P <pos>"
 *   recitem <off> <hh..>  escribe hex bytes en el record item (0x6a)
 *   item                  save_write_data_item(rec) -> "P <pos>"
 *   recunit <off> <hh..>  escribe hex bytes en el record unit (0x1d8)
 *   unit                  save_write_data_unit(rec) -> "P <pos>"
 *   cisset <i> <v>        tabla canISave[i] = v
 *   cisone <v>            valor actual *(s16*)
 *   cis                   save_can_i_save -> "R <ret>"
 *   rand <a> <b>          inyecta los 2 retornos de getRandom
 *   encap <size>          encapData sobre buf[0..size-1] -> "D <hex>"
 *   dump <n>              "D <hex de buf[0..n-1]>"
 */
#include <stdio.h>
#include <string.h>

#include "save.h"

static SaveCtx C;
static unsigned char buf[0x1000];
static unsigned char rec[0x1d8];
static int16_t cis_arr[SAVE_CIS_ENTRIES];
static int16_t cis_one_val;
static int rand_a = 1, rand_b = 2;

static int scripted_rand(int n)
{
    int v;
    (void)n;
    v = rand_a;
    rand_a = rand_b;
    rand_b = 0;
    printf("G %d\n", v);
    return v;
}

static void put_hex(const unsigned char *p, int n)
{
    int i;
    printf("D");
    for (i = 0; i < n; i++)
        printf(" %02x", p[i]);
    printf("\n");
}

static int hexval(char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return 0;
}

static void rec_write(int off, const char *tok)
{
    while (tok[0] && tok[1]) {
        rec[off++] = (unsigned char)((hexval(tok[0]) << 4) | hexval(tok[1]));
        tok += 2;
    }
}

int main(void)
{
    char cmd[32];
    C.buf = buf;
    C.get_random = scripted_rand;
    C.cis_arr = cis_arr;
    C.cis_one = &cis_one_val;
    memset(buf, 0, sizeof buf);
    memset(rec, 0, sizeof rec);
    C.pos = 0;
    while (scanf("%31s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(buf, 0, sizeof buf);
            C.pos = 0;
        } else if (!strcmp(cmd, "pos")) {
            if (scanf("%d", &C.pos) != 1)
                return 1;
        } else if (!strcmp(cmd, "setb")) {
            int o, v;
            if (scanf("%d %d", &o, &v) != 2)
                return 1;
            buf[o] = (unsigned char)v;
        } else if (!strcmp(cmd, "byte")) {
            int v;
            if (scanf("%d", &v) != 1)
                return 1;
            save_write_data_byte(&C, v);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "short")) {
            int v;
            if (scanf("%d", &v) != 1)
                return 1;
            save_write_data_short(&C, v);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "int")) {
            unsigned v;
            if (scanf("%u", &v) != 1)
                return 1;
            save_write_data_int(&C, v);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "bool")) {
            int v;
            if (scanf("%d", &v) != 1)
                return 1;
            save_write_data_boolean(&C, v);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "qs")) {
            int b, s;
            int8_t q[4];
            if (scanf("%d %d", &b, &s) != 2)
                return 1;
            q[0] = (int8_t)b;
            ((int16_t *)(void *)q)[1] = (int16_t)s;
            save_write_data_quickslot(&C, q);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "buff")) {
            int b0, i4, i8;
            unsigned char r[12];
            if (scanf("%d %d %d", &b0, &i4, &i8) != 3)
                return 1;
            memset(r, 0, sizeof r);
            r[0] = (unsigned char)b0;
            *(unsigned int *)(void *)(r + 4) = (unsigned)i4;
            *(unsigned int *)(void *)(r + 8) = (unsigned)i8;
            save_write_data_buff(&C, r);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "recitem") || !strcmp(cmd, "recunit")) {
            int off;
            char tok[2048];
            if (scanf("%d %2047s", &off, tok) != 2)
                return 1;
            rec_write(off, tok);
        } else if (!strcmp(cmd, "item")) {
            save_write_data_item(&C, rec);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "unit")) {
            save_write_data_unit(&C, rec);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "cisset")) {
            int i, v;
            if (scanf("%d %d", &i, &v) != 2)
                return 1;
            cis_arr[i] = (int16_t)v;
        } else if (!strcmp(cmd, "cisone")) {
            int v;
            if (scanf("%d", &v) != 1)
                return 1;
            cis_one_val = (int16_t)v;
        } else if (!strcmp(cmd, "cis")) {
            printf("R %d\n", save_can_i_save(&C));
        } else if (!strcmp(cmd, "rand")) {
            if (scanf("%d %d", &rand_a, &rand_b) != 2)
                return 1;
        } else if (!strcmp(cmd, "encap")) {
            unsigned sz;
            if (scanf("%u", &sz) != 1)
                return 1;
            save_encap_data(&C, buf, sz);
            put_hex(buf, (int)sz);
        } else if (!strcmp(cmd, "dump")) {
            int n;
            if (scanf("%d", &n) != 1)
                return 1;
            put_hex(buf, n);
        } else {
            return 1;
        }
    }
    return 0;
}
