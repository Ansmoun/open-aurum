/* Golden de writeDataBuff @0x577bc + readDataBuff @0x577d4 (u552).
 * Driver stdin-driven; espejo en tests/databuff_test.py.
 *
 * Comandos:
 *   rec <b0> <i4> <i8>       registro {u8, s32, s32}
 *   rb <n> <v...>            n valores para read_boolean
 *   ri <n> <v...>            n valores para read_int
 *   w / r                    ejecuta write o read + dump + "END"
 *
 * Salida: hooks ("WB v", "WI v" en write; lecturas consumen colas) +
 * "R <b0> <i4> <i8>" + "END". */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "combat.h"

static unsigned char rec[16];
static int rb_q[16], rb_n, ri_q[16], ri_n;

static void h_wb(int v)
{
    printf("WB %d\n", v);
}

static void h_wi(int v)
{
    printf("WI %d\n", v);
}

static int h_rb(void)
{
    int v = rb_n ? rb_q[0] : 0;

    if (rb_n) {
        for (int i = 0; i < rb_n - 1; i++)
            rb_q[i] = rb_q[i + 1];
        rb_n--;
    }
    return v;
}

static int h_ri(void)
{
    int v = ri_n ? ri_q[0] : 0;

    if (ri_n) {
        for (int i = 0; i < ri_n - 1; i++)
            ri_q[i] = ri_q[i + 1];
        ri_n--;
    }
    return v;
}

int main(void)
{
    static DataBuffWriteEnv wenv;
    static DataBuffReadEnv renv;
    char line[256];

    memset(rec, 0, sizeof rec);
    wenv.write_boolean = h_wb;
    wenv.write_int = h_wi;
    renv.read_boolean = h_rb;
    renv.read_int = h_ri;

    while (fgets(line, sizeof line, stdin)) {
        int a, b, c, v, off;
        char *q2;

        if (sscanf(line, "rec %d %d %d", &a, &b, &c) == 3) {
            rec[0] = (unsigned char)a;
            *(int *)(rec + 4) = b;
            *(int *)(rec + 8) = c;
        } else if (sscanf(line, "rb %d%n", &c, &off) == 1) {
            const char *p = line + off;

            rb_n = 0;
            for (v = 0; v < c; v++) {
                rb_q[v] = (int)strtol(p, &q2, 10);
                p = q2;
            }
            rb_n = c;
        } else if (sscanf(line, "ri %d%n", &c, &off) == 1) {
            const char *p = line + off;

            ri_n = 0;
            for (v = 0; v < c; v++) {
                ri_q[v] = (int)strtol(p, &q2, 10);
                p = q2;
            }
            ri_n = c;
        } else if (line[0] == 'w') {
            combat_write_data_buff(rec, &wenv);
            printf("R %d %d %d\n", rec[0], *(int *)(rec + 4),
                   *(int *)(rec + 8));
            printf("END\n");
            memset(rec, 0, sizeof rec);
        } else if (line[0] == 'r') {
            combat_read_data_buff(rec, &renv);
            printf("R %d %d %d\n", rec[0], *(int *)(rec + 4),
                   *(int *)(rec + 8));
            printf("END\n");
            memset(rec, 0, sizeof rec);
            rb_n = ri_n = 0;
        }
    }
    return 0;
}
