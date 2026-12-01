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
 *   recdump <n>           "D <hex de rec[0..n-1]>"
 * Unidad 2:
 *   rbyte / rshort / rint / rbool   readData* -> "R <v>"
 *   rqs                   readDataQuickSlot sobre rec -> "P <pos>"
 *   rbuff <off>           readDataBuff sobre rec+off -> "P <pos>"
 *   ritem                 readDataItem sobre rec -> "P <pos>"
 *   runit                 readDataUnit sobre rec (hook load_my ->
 *                         "L <id>") -> "P <pos>"
 *   decap <size>          decapData sobre buf -> "R <v>" + "D <hex>"
 *   fexist <a> <b> <c>    flags de existencia de save0/save1/save2
 *   csf                   checkSaveFile -> "R <v>"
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
static int fexist_flags[3];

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

static int scripted_file_exist(const char *name)
{
    if (!strcmp(name, "save0"))
        return fexist_flags[0];
    if (!strcmp(name, "save1"))
        return fexist_flags[1];
    if (!strcmp(name, "save2"))
        return fexist_flags[2];
    return 0;
}

static void scripted_load_my(int id, uint8_t *u)
{
    (void)u;
    printf("L %d\n", id);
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
    C.file_exist = scripted_file_exist;
    C.load_my = scripted_load_my;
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
        } else if (!strcmp(cmd, "recdump")) {
            int n;
            if (scanf("%d", &n) != 1)
                return 1;
            put_hex(rec, n);
        } else if (!strcmp(cmd, "rbyte")) {
            printf("R %d\n", save_read_data_byte(&C));
        } else if (!strcmp(cmd, "rshort")) {
            printf("R %d\n", save_read_data_short(&C));
        } else if (!strcmp(cmd, "rint")) {
            printf("R %u\n", save_read_data_int(&C));
        } else if (!strcmp(cmd, "rbool")) {
            printf("R %d\n", save_read_data_boolean(&C));
        } else if (!strcmp(cmd, "rqs")) {
            save_read_data_quickslot(&C, rec);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "rbuff")) {
            int off;
            if (scanf("%d", &off) != 1)
                return 1;
            save_read_data_buff(&C, rec + off);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "ritem")) {
            save_read_data_item(&C, rec);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "runit")) {
            save_read_data_unit(&C, rec);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "decap")) {
            int sz;
            if (scanf("%d", &sz) != 1)
                return 1;
            printf("R %d\n", save_decap_data(buf, sz));
            put_hex(buf, sz);
        } else if (!strcmp(cmd, "fexist")) {
            if (scanf("%d %d %d", &fexist_flags[0], &fexist_flags[1],
                      &fexist_flags[2]) != 3)
                return 1;
        } else if (!strcmp(cmd, "csf")) {
            printf("R %d\n", save_check_save_file(&C));
        } else {
            return 1;
        }
    }
    return 0;
}
