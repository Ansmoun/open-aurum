/* Golden de shopItemSet @0x65f80 (u302).
 * Compila con shop.c + item.c + rng.c; getItemIdInShop 0x65dd0 REAL
 * (via env gis_79318/inv_itemdb/gis_y_795f0), item_set 0x64230 REAL,
 * shopItemReset 0x65f00 REAL. RNG via hooks con scripts por CLI
 * (determinista). Uso: shop_sis_golden <gr_csv> <fl_csv> <dec_csv>
 * <ident>.
 *   gr: secuencia del hook get_random (budgets, cats, giis 7/2/count)
 *   fl: secuencia del hook fluctuant (7 llamadas del prologo)
 *   dec: secuencia del hook decide_rate (tails 0x66552..0x665c2)
 *   ident: (s16) en base+0x90 de la tabla del shop (ventana giis)
 * Agotada una secuencia: gr/fl -> 0, dec -> 1 (sin tail).
 * DB sintetico (868 records, p1=0): cat0 -> idx 10 y 14, cat1 -> 11,
 * cat2 -> 12, cat3 -> 13, cat4 -> 15, cat5 -> 16, cat6 -> 17, cat7 ->
 * 33, cat8 -> 34, cat9 -> 40, catA -> 41, catB -> 42, catC -> 43,
 * catD -> 44; y = 60 (s16 en +6 de stride 0x1a) para los matcheados,
 * 0 el resto. ids elegidos con ITEM_DATA[id*9+1] <= 2 y
 * item_check_equip != 0: item_set cae en item_set_level y el NIVEL
 * del tail queda en rec[0x12] (ids 22..31 tienen b1=4 -> tapado; el
 * rango dst[0x04] usa rng_get real y NO se compara).
 * Dump: wa= aa= w= a= (cnt y recs de armas/armaduras).
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "shop.h"
#include "item.h"

#define NREC 868

static unsigned char db[NREC * 9];
static unsigned char ytab[NREC * 0x1a];
static unsigned char stpbuf[0x100];
static unsigned char wrec[24][0x6a];
static unsigned char arec[24][0x6a];
static unsigned char wcnt_b, acnt_b;

static int gr_seq[512], gr_n, gr_i;
static int fl_seq[64], fl_n, fl_i;
static int dec_seq[256], dec_n, dec_i;

static int h_gr(int n)
{
    (void)n;
    return gr_i < gr_n ? gr_seq[gr_i++] : 0;
}

static int h_fl(int n)
{
    (void)n;
    return fl_i < fl_n ? fl_seq[fl_i++] : 0;
}

static int h_dec(int rate)
{
    (void)rate;
    return dec_i < dec_n ? dec_seq[dec_i++] : 1;
}

static int parse_csv(const char *s, int *out, int max)
{
    int n = 0;
    const char *p = s;

    while (*p && n < max) {
        out[n++] = (int)strtol(p, (char **)&p, 10);
        if (*p == ',')
            p++;
    }
    return n;
}

int main(int argc, char **argv)
{
    static const int catmap[14] = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9,
                                    0xa, 0xb, 0xc, 0xd };
    static const int idxmap[14] = { 10, 11, 12, 13, 15, 16, 17, 33,
                                    34, 40, 41, 42, 43, 44 };
    Shop *s;
    void *stp = stpbuf;
    int ident, i;

    if (argc < 5) {
        fprintf(stderr, "uso: sis_golden <gr> <fl> <dec> <ident>\n");
        return 2;
    }
    gr_n = parse_csv(argv[1], gr_seq, 512);
    fl_n = parse_csv(argv[2], fl_seq, 64);
    dec_n = parse_csv(argv[3], dec_seq, 256);
    ident = (int)strtol(argv[4], 0, 10);

    memset(db, 0, sizeof db);
    memset(ytab, 0, sizeof ytab);
    memset(stpbuf, 0, sizeof stpbuf);
    memset(wrec, 0, sizeof wrec);
    memset(arec, 0, sizeof arec);
    for (i = 0; i < 14; i++) {
        db[idxmap[i] * 9] = (unsigned char)catmap[i];
        ytab[idxmap[i] * 0x1a + 6] = 60;
    }
    db[14 * 9] = 0;                     /* cat0 extra -> count 2 */
    ytab[14 * 0x1a + 6] = 60;
    *(int16_t *)(stpbuf + 0x90) = (int16_t)ident;

    s = shop_init();
    s->get_random = h_gr;
    s->fluctuant = h_fl;
    s->decide_rate = h_dec;
    s->reset_cnt_a = &wcnt_b;
    s->reset_cnt_b = &acnt_b;
    s->reset_recs_a = wrec;
    s->reset_recs_b = arec;
    s->gis_79318 = &stp;
    s->inv_itemdb = db;
    s->gis_y_795f0 = ytab;

    shop_item_set(s);

    printf("wa=%d aa=%d", wcnt_b, acnt_b);
    printf(" w=");
    for (i = 0; i < 24; i++) {
        if (wrec[i][0] || wrec[i][1])
            printf("%d:%d,", (short)(wrec[i][0] | (wrec[i][1] << 8)),
                   wrec[i][0x12]);
    }
    printf(" a=");
    for (i = 0; i < 24; i++) {
        if (arec[i][0] || arec[i][1])
            printf("%d:%d,", (short)(arec[i][0] | (arec[i][1] << 8)),
                   arec[i][0x12]);
    }
    printf("\n");
    shop_free(s);
    return 0;
}
