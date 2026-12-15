/* Golden de inventory.c. Driver: el test python siembra estado y compara
 * contra un espejo independiente calculado desde el ELF.
 *
 * Uso:
 *   inv_golden type <id>
 *   inv_golden check <cat> <max> <cur> <nfilled> <countper> <id> <count>
 *   inv_golden search <cat> <max> <cur> <nfilled> <countper> <id>
 *   inv_golden totals <cat> <max> <cur> <nfilled> <countper> <id>
 *   inv_golden ssearch <id> <count> <rec id:cnt>...
 *   inv_golden sfull <id> <n> <count> <cur> <cap> <nfmain> <mainid>
 *   inv_golden srm <idx> <count> <rec id:cnt>...
 *   inv_golden mvs <idx> <id> <cnt> <p12> <scount> <scur> <smax> <nrec> <rec id:cnt>...
 *   inv_golden mst <idx> <nrec> <rec id:cnt>...   (u136)
 *   inv_golden gov <n> <rec id:cnt>...            (u137)
 *   inv_golden ufi <count> <id> <rec id:cnt>...   (u139)
 *   inv_golden sck <cbs|ces> <byte rec>...        (u140)
 *   inv_golden fgi <idx> <gLo> <gHi>              (u142)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"
#include "item.h"
#include "gamedata.h"   /* ITEM_DATA @0xeeaf0 (modo fgi, u142) */

static unsigned char *arr_of(int cat)
{
    if (cat == 0)
        return &inven_main[0][0];
    if (cat == 1)
        return &inven_stuff[0][0];
    return &inven_card[0][0];
}

static int slots_of(int cat)
{
    if (cat == 0)
        return INVEN_MAIN_SLOTS;
    if (cat == 1)
        return INVEN_STUFF_SLOTS;
    return INVEN_CARD_SLOTS;
}

static unsigned char *max_of(int cat)
{
    if (cat == 0)
        return &inven_main_max_size;
    if (cat == 1)
        return &inven_stuff_max_size;
    return &inven_card_max_size;
}

static unsigned char *cur_of(int cat)
{
    if (cat == 0)
        return &inven_main_cur_size;
    if (cat == 1)
        return &inven_stuff_cur_size;
    return &inven_card_cur_size;
}

static void seed(int cat, int max, int cur, int nfilled, int countper, int id)
{
    unsigned char *arr = arr_of(cat);
    memset(arr, 0, (size_t)slots_of(cat) * INVEN_RECORD_STRIDE);
    *max_of(cat) = (unsigned char)max;
    *cur_of(cat) = (unsigned char)cur;
    inven_hook_byte_1101e1 = 0;
    for (int i = 0; i < nfilled; i++) {
        unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        rec[0] = (unsigned char)(id & 0xFF);
        rec[1] = (unsigned char)((id >> 8) & 0xFF);
        rec[2] = (unsigned char)(countper & 0xFF);
        rec[3] = (unsigned char)((countper >> 8) & 0xFF);
    }
}

/* Siembra el stash 0x11ebc2/0x11ebc3/0x11ebc4 con records id:cnt. */
static int seed_stash(int count, int nspec, char **spec)
{
    unsigned char *arr = &inven_unk_11ebc4[0][0];
    int i;

    memset(arr, 0, (size_t)64 * INVEN_RECORD_STRIDE);
    inven_unk_11ebc2_count = (unsigned char)count;
    inven_unk_11ebc3_cur = (unsigned char)count;
    for (i = 0; i < nspec; i++) {
        int rid = 0, cnt = 0;

        if (sscanf(spec[i], "%d:%d", &rid, &cnt) != 2) {
            fprintf(stderr, "record invalido: %s\n", spec[i]);
            return -1;
        }
        arr[i * INVEN_RECORD_STRIDE + 0] = (unsigned char)(rid & 0xFF);
        arr[i * INVEN_RECORD_STRIDE + 1] =
            (unsigned char)((rid >> 8) & 0xFF);
        arr[i * INVEN_RECORD_STRIDE + 2] = (unsigned char)(cnt & 0xFF);
        arr[i * INVEN_RECORD_STRIDE + 3] =
            (unsigned char)((cnt >> 8) & 0xFF);
    }
    return nspec;
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "uso insuficiente\n");
        return 2;
    }
    if (!strcmp(argv[1], "ssearch")) {
        /* ssearch <id> <count> <rec id:cnt>... */
        int id = atoi(argv[2]);
        int count = atoi(argv[3]);
        const unsigned char *r;

        if (seed_stash(count, argc - 4, argv + 4) < 0)
            return 2;
        r = inven_search_item_from_stash(id);
        if (!r) {
            printf("-1\n");
        } else {
            printf("%d\n",
                   (int)(r - &inven_unk_11ebc4[0][0]) / INVEN_RECORD_STRIDE);
        }
        return 0;
    }
    if (!strcmp(argv[1], "sfull")) {
        /* sfull <id> <n> <count> <cur> <cap> <nfmain> <mainid> */
        if (argc < 9) {
            fprintf(stderr, "uso insuficiente\n");
            return 2;
        }
        inven_unk_11ebc2_count = (unsigned char)atoi(argv[4]);
        inven_unk_11ebc3_cur = (unsigned char)atoi(argv[5]);
        inven_stack_max_11c934 = (unsigned short)atoi(argv[6]);
        memset(&inven_unk_11ebc4[0][0], 0,
               (size_t)64 * INVEN_RECORD_STRIDE);
        seed(0, 64, atoi(argv[7]), atoi(argv[7]), 1, atoi(argv[8]));
        printf("%d\n", inven_check_full_stash(atoi(argv[2]), atoi(argv[3])));
        return 0;
    }
    if (!strcmp(argv[1], "srm")) {
        /* srm <idx> <count> <rec id:cnt>... */
        int idx = atoi(argv[2]);
        int count = atoi(argv[3]);
        int nspec = argc - 4;
        int i;

        if (seed_stash(count, nspec, argv + 4) < 0)
            return 2;
        inven_remove_stash_item(idx);
        printf("%d", inven_unk_11ebc3_cur);
        for (i = 0; i < nspec; i++) {
            const unsigned char *rec =
                &inven_unk_11ebc4[i][0];

            printf(" %d:%d",
                   (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8)),
                   (unsigned)rec[2] | ((unsigned)rec[3] << 8));
        }
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "mvs")) {
        /* mvs <idx> <id> <cnt> <p12> <scount> <scur> <smax> <nrec>
         *     <rec id:cnt>...  (u135: moveItemInvenToStash @0x65750) */
        int idx = atoi(argv[2]);
        int id = atoi(argv[3]);
        int cnt = atoi(argv[4]);
        int p12 = atoi(argv[5]);
        int scount = atoi(argv[6]);
        int scur = atoi(argv[7]);
        int smax = atoi(argv[8]);
        int nrec = atoi(argv[9]);
        int i;
        unsigned char *rec = &inven_main[idx][0];

        if (argc < 10 + nrec) {
            fprintf(stderr, "uso insuficiente\n");
            return 2;
        }
        memset(&inven_unk_11ebc4[0][0], 0,
               (size_t)64 * INVEN_RECORD_STRIDE);
        for (i = 0; i < 64; i++) {
            inven_unk_11ebc4[i][0] = 0xFF;      /* vacio = id 0xffff */
            inven_unk_11ebc4[i][1] = 0xFF;
        }
        inven_unk_11ebc2_count = (unsigned char)scount;
        inven_unk_11ebc3_cur = (unsigned char)scur;
        inven_stack_max_11c934 = (unsigned short)smax;
        for (i = 0; i < nrec; i++) {
            int rid = 0, rcnt = 0;

            if (sscanf(argv[10 + i], "%d:%d", &rid, &rcnt) != 2)
                return 2;
            inven_unk_11ebc4[i][0] = (unsigned char)(rid & 0xFF);
            inven_unk_11ebc4[i][1] = (unsigned char)((rid >> 8) & 0xFF);
            inven_unk_11ebc4[i][2] = (unsigned char)(rcnt & 0xFF);
            inven_unk_11ebc4[i][3] = (unsigned char)((rcnt >> 8) & 0xFF);
        }
        memset(&inven_main[0][0], 0,
               (size_t)INVEN_MAIN_SLOTS * INVEN_RECORD_STRIDE);
        inven_main_max_size = 64;
        inven_main_cur_size = (unsigned char)(idx + 1);
        rec[0] = (unsigned char)(id & 0xFF);
        rec[1] = (unsigned char)((id >> 8) & 0xFF);
        rec[2] = (unsigned char)(cnt & 0xFF);
        rec[3] = (unsigned char)((cnt >> 8) & 0xFF);
        rec[0x12] = (unsigned char)p12;
        i = inven_move_item_inven_to_stash(&inven_main[0][0], idx);
        printf("%d %d", i, inven_unk_11ebc3_cur);
        for (i = 0; i < 10; i++) {
            const unsigned char *r = &inven_unk_11ebc4[i][0];

            printf(" %d:%d",
                   (short)((unsigned)r[0] | ((unsigned)r[1] << 8)),
                   (unsigned)r[2] | ((unsigned)r[3] << 8));
        }
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "mst")) {
        /* mst <idx> <nrec> <rec id:cnt>...  (u136: moveItemStashToInven
         * @0x6537c). Siembra el stash (vacios id 0xffff + recs al frente)
         * y las tres categorias con estado fijo:
         *   main : max 10, cur 3, recs [(700:2), 0xffff, (713:1)]
         *   stuff: max 10, cur 3, recs [(713:2), (700:1), 0xffff]
         *   card : max 10, cur 3, recs [(644:1), 0xffff, (706:1)]
         * Imprime ret, c0cur c1cur c2cur, 4 recs de cada cat. */
        int idx = atoi(argv[2]);
        int nrec = atoi(argv[3]);
        int i;
        int ret;

        if (argc < 4 + nrec) {
            fprintf(stderr, "uso insuficiente\n");
            return 2;
        }
        memset(&inven_unk_11ebc4[0][0], 0,
               (size_t)64 * INVEN_RECORD_STRIDE);
        for (i = 0; i < 64; i++) {
            inven_unk_11ebc4[i][0] = 0xFF;
            inven_unk_11ebc4[i][1] = 0xFF;
        }
        inven_unk_11ebc2_count = (unsigned char)(nrec > 0 ? nrec : 1);
        inven_unk_11ebc3_cur = (unsigned char)(nrec > 0 ? nrec : 1);
        for (i = 0; i < nrec; i++) {
            int rid = 0, rcnt = 0;

            if (sscanf(argv[4 + i], "%d:%d", &rid, &rcnt) != 2)
                return 2;
            inven_unk_11ebc4[i][0] = (unsigned char)(rid & 0xFF);
            inven_unk_11ebc4[i][1] = (unsigned char)((rid >> 8) & 0xFF);
            inven_unk_11ebc4[i][2] = (unsigned char)(rcnt & 0xFF);
            inven_unk_11ebc4[i][3] = (unsigned char)((rcnt >> 8) & 0xFF);
        }
        seed(0, 10, 3, 0, 0, 0);
        inven_main[0][0] = 700 & 0xFF;  inven_main[0][1] = 700 >> 8;
        inven_main[0][2] = 2;           inven_main[0][3] = 0;
        inven_main[1][0] = 0xFF;        inven_main[1][1] = 0xFF;
        inven_main[2][0] = 713 & 0xFF;  inven_main[2][1] = 713 >> 8;
        inven_main[2][2] = 1;           inven_main[2][3] = 0;
        seed(1, 10, 3, 0, 0, 0);
        inven_stuff[0][0] = 713 & 0xFF; inven_stuff[0][1] = 713 >> 8;
        inven_stuff[0][2] = 2;          inven_stuff[0][3] = 0;
        inven_stuff[1][0] = 700 & 0xFF; inven_stuff[1][1] = 700 >> 8;
        inven_stuff[1][2] = 1;          inven_stuff[1][3] = 0;
        inven_stuff[2][0] = 0xFF;       inven_stuff[2][1] = 0xFF;
        seed(2, 10, 3, 0, 0, 0);
        inven_card[0][0] = 644 & 0xFF;  inven_card[0][1] = 644 >> 8;
        inven_card[0][2] = 1;           inven_card[0][3] = 0;
        inven_card[1][0] = 0xFF;        inven_card[1][1] = 0xFF;
        inven_card[2][0] = 706 & 0xFF;  inven_card[2][1] = 706 >> 8;
        inven_card[2][2] = 1;           inven_card[2][3] = 0;
        ret = inven_move_item_stash_to_inven(idx);
        printf("%d %d %d %d", ret, inven_main_cur_size,
               inven_stuff_cur_size, inven_card_cur_size);
        for (i = 0; i < 4; i++) {
            const unsigned char *r = &inven_main[i][0];

            printf(" %d:%d",
                   (short)((unsigned)r[0] | ((unsigned)r[1] << 8)),
                   (unsigned)r[2] | ((unsigned)r[3] << 8));
        }
        for (i = 0; i < 4; i++) {
            const unsigned char *r = &inven_stuff[i][0];

            printf(" %d:%d",
                   (short)((unsigned)r[0] | ((unsigned)r[1] << 8)),
                   (unsigned)r[2] | ((unsigned)r[3] << 8));
        }
        for (i = 0; i < 4; i++) {
            const unsigned char *r = &inven_card[i][0];

            printf(" %d:%d",
                   (short)((unsigned)r[0] | ((unsigned)r[1] << 8)),
                   (unsigned)r[2] | ((unsigned)r[3] << 8));
        }
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "gov")) {
        /* gov <n> <rec id:cnt>...  (u137: gatherOverlapItem @0x65964
         * sobre inven_main). stuff/card sembrados como en mst. Imprime
         * curs 3 + 6 recs main + 4 stuff + 4 card. */
        int n = atoi(argv[2]);
        int i;

        if (argc < 3 + n) {
            fprintf(stderr, "uso insuficiente\n");
            return 2;
        }
        seed(0, 10, n, 0, 0, 0);
        for (i = 0; i < n; i++) {
            int rid = 0, rcnt = 0;

            if (sscanf(argv[3 + i], "%d:%d", &rid, &rcnt) != 2)
                return 2;
            inven_main[i][0] = (unsigned char)(rid & 0xFF);
            inven_main[i][1] = (unsigned char)((rid >> 8) & 0xFF);
            inven_main[i][2] = (unsigned char)(rcnt & 0xFF);
            inven_main[i][3] = (unsigned char)((rcnt >> 8) & 0xFF);
        }
        seed(1, 10, 2, 0, 0, 0);
        inven_stuff[0][0] = 713 & 0xFF; inven_stuff[0][1] = 713 >> 8;
        inven_stuff[0][2] = 2;          inven_stuff[0][3] = 0;
        inven_stuff[1][0] = 700 & 0xFF; inven_stuff[1][1] = 700 >> 8;
        inven_stuff[1][2] = 1;          inven_stuff[1][3] = 0;
        seed(2, 10, 1, 0, 0, 0);
        inven_card[0][0] = 644 & 0xFF;  inven_card[0][1] = 644 >> 8;
        inven_card[0][2] = 1;           inven_card[0][3] = 0;
        inven_gather_overlap_item(&inven_main[0][0], n);
        printf("%d %d %d", inven_main_cur_size,
               inven_stuff_cur_size, inven_card_cur_size);
        for (i = 0; i < 6; i++) {
            const unsigned char *r = &inven_main[i][0];

            printf(" %d:%d",
                   (short)((unsigned)r[0] | ((unsigned)r[1] << 8)),
                   (unsigned)r[2] | ((unsigned)r[3] << 8));
        }
        for (i = 0; i < 4; i++) {
            const unsigned char *r = &inven_stuff[i][0];

            printf(" %d:%d",
                   (short)((unsigned)r[0] | ((unsigned)r[1] << 8)),
                   (unsigned)r[2] | ((unsigned)r[3] << 8));
        }
        for (i = 0; i < 4; i++) {
            const unsigned char *r = &inven_card[i][0];

            printf(" %d:%d",
                   (short)((unsigned)r[0] | ((unsigned)r[1] << 8)),
                   (unsigned)r[2] | ((unsigned)r[3] << 8));
        }
        printf("\n");
        return 0;
    }
    if (!strcmp(argv[1], "ufi")) {
        /* ufi <count> <id> <rec id:cnt>...  (u139: itemUseFirstIdx
         * @0x65344 sobre inven_main). Imprime el indice devuelto. */
        int n = atoi(argv[2]);
        int target = atoi(argv[3]);
        int i;

        if (argc < 4 + n) {
            fprintf(stderr, "uso insuficiente\n");
            return 2;
        }
        seed(0, 10, n, 0, 0, 0);
        for (i = 0; i < n; i++) {
            int rid = 0, rcnt = 0;

            if (sscanf(argv[4 + i], "%d:%d", &rid, &rcnt) != 2)
                return 2;
            inven_main[i][0] = (unsigned char)(rid & 0xFF);
            inven_main[i][1] = (unsigned char)((rid >> 8) & 0xFF);
            inven_main[i][2] = (unsigned char)(rcnt & 0xFF);
            inven_main[i][3] = (unsigned char)((rcnt >> 8) & 0xFF);
        }
        printf("%d\n",
               inven_item_use_first_idx(&inven_main[0][0], n, target));
        return 0;
    }
    if (!strcmp(argv[1], "sck")) {
        /* sck <cbs|ces> <byte rec>...  (u140: checkBlockSocketItem
         * @0x642d0 / checkEmptySocketItem @0x64320). Los bytes del
         * record van en orden (rec[0], rec[1], ...). Imprime el
         * retorno de la funcion elegida. */
        int nb = argc - 3;
        int i;
        unsigned char rec[0x80];

        if (argc < 3 || nb < 1 || nb > (int)sizeof rec) {
            fprintf(stderr, "uso: sck <cbs|ces> <byte>...\n");
            return 2;
        }
        for (i = 0; i < nb; i++)
            rec[i] = (unsigned char)atoi(argv[3 + i]);
        if (!strcmp(argv[2], "cbs"))
            printf("%d\n", item_check_block_socket(rec));
        else
            printf("%d\n", item_check_empty_socket(rec));
        return 0;
    }
    if (!strcmp(argv[1], "fgi")) {
        /* fgi <idx> <gLo> <gHi>  (u142: getFoodGroupItemId @0x63a44,
         * tabla real ITEM_DATA). Construye un mapData minimo de
         * 0x24*(idx+1) bytes con el group (u16) en entry+0xc del mapa
         * idx, cur = idx. Imprime el retorno (la eleccion aleatoria
         * cuando hay >1 candidato la cubre el espejo por enumeracion
         * de pick). */
        int idx, gi;
        short cur;
        unsigned char md[0x24 * 64];

        if (argc != 5) {
            fprintf(stderr, "uso: fgi <idx> <gLo> <gHi>\n");
            return 2;
        }
        idx = atoi(argv[2]);
        gi = (int)(short)(atoi(argv[3]) |
                          (atoi(argv[4]) << 8));
        if (idx < 0 || idx >= 64) {
            fprintf(stderr, "idx fuera de rango\n");
            return 2;
        }
        memset(md, 0, sizeof md);
        md[0x24 * idx + 0xc] = (unsigned char)(gi & 0xff);
        md[0x24 * idx + 0xd] = (unsigned char)((gi >> 8) & 0xff);
        cur = (short)idx;
        printf("%d\n",
               inven_get_food_group_item_id(md, &cur, ITEM_DATA));
        return 0;
    }
    if (!strcmp(argv[1], "fgix")) {
        /* fgix <idx> <gLo> <gHi> <t:idx:v>...  (u142 con db sintetica:
         * cada triple t:idx:v pone db[idx*9] = t y db[idx*9+2] = v;
         * resto 0). Cubre el barrido 2 (tipo 0x19), inalcanzable con
         * la tabla real (ningun item 0x19). */
        static unsigned char xdb[868 * 9];
        int idx, gi, i;
        short cur;
        unsigned char md[0x24 * 64];

        if (argc < 5) {
            fprintf(stderr, "uso: fgix <idx> <gLo> <gHi> "
                            "<t:idx:v>...\n");
            return 2;
        }
        memset(xdb, 0, sizeof xdb);
        for (i = 5; i < argc; i++) {
            int t = atoi(argv[i]);
            const char *p = strchr(argv[i], ':');
            int ei, v;

            if (!p)
                return 2;
            ei = atoi(p + 1);
            p = strchr(p + 1, ':');
            if (!p)
                return 2;
            v = atoi(p + 1);
            xdb[ei * 9] = (unsigned char)t;
            xdb[ei * 9 + 2] = (unsigned char)v;
        }
        idx = atoi(argv[2]);
        gi = (int)(short)(atoi(argv[3]) |
                          (atoi(argv[4]) << 8));
        if (idx < 0 || idx >= 64) {
            fprintf(stderr, "idx fuera de rango\n");
            return 2;
        }
        memset(md, 0, sizeof md);
        md[0x24 * idx + 0xc] = (unsigned char)(gi & 0xff);
        md[0x24 * idx + 0xd] = (unsigned char)((gi >> 8) & 0xff);
        cur = (short)idx;
        printf("%d\n",
               inven_get_food_group_item_id(md, &cur, xdb));
        return 0;
    }
    if (!strcmp(argv[1], "type")) {
        printf("%d\n", inven_get_item_inven_type(atoi(argv[2])));
        return 0;
    }
    if (argc < 8 || (!strcmp(argv[1], "check") && argc < 9)) {
        fprintf(stderr, "uso insuficiente\n");
        return 2;
    }
    int cat = atoi(argv[2]);
    int max = atoi(argv[3]);
    int cur = atoi(argv[4]);
    int nfilled = atoi(argv[5]);
    int countper = atoi(argv[6]);
    int id = atoi(argv[7]);
    seed(cat, max, cur, nfilled, countper, id);
    if (!strcmp(argv[1], "check")) {
        printf("%d\n", inven_check_full(id, atoi(argv[8])));
        return 0;
    }
    if (strcmp(argv[1], "search") && strcmp(argv[1], "totals") &&
        strcmp(argv[1], "put")) {
        fprintf(stderr, "modo desconocido: %s\n", argv[1]);
        return 2;
    }
    if (!strcmp(argv[1], "search")) {
        unsigned char *r = inven_search_item_from_inven(id);
        if (!r) {
            printf("-1\n");
        } else {
            printf("%d\n", (int)(r - arr_of(cat)) / INVEN_RECORD_STRIDE);
        }
        return 0;
    }
    if (!strcmp(argv[1], "totals")) {
        unsigned char *arr = arr_of(cat);
        printf("%d %d\n",
               inven_get_item_total_num(arr, max, id),
               inven_get_item_total_count(arr, max, id));
        return 0;
    }
    if (!strcmp(argv[1], "put")) {
        /* put <cat> <max> <cur> <nA> <countA> <nB> <countB> <nEmpty>
         *     <id> <count> <param2>
         * slots: nA x (id, countA), nB x (id+1, countB), nEmpty x (-1, 0),
         * resto 0 (fresh). Imprime: ret cur slots... hook */
        int nA = atoi(argv[5]);
        int countA = atoi(argv[6]);
        int nB = atoi(argv[7]);
        int countB = atoi(argv[8]);
        int nEmpty = atoi(argv[9]);
        int pid = atoi(argv[10]);
        int count = atoi(argv[11]);
        int param2 = atoi(argv[12]);
        unsigned char *arr = arr_of(cat);
        int i, ret;
        seed(cat, max, cur, 0, 0, 0);
        for (i = 0; i < nA; i++) {
            unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
            rec[0] = (unsigned char)(pid & 0xFF);
            rec[1] = (unsigned char)((pid >> 8) & 0xFF);
            rec[2] = (unsigned char)(countA & 0xFF);
            rec[3] = (unsigned char)((countA >> 8) & 0xFF);
        }
        for (i = 0; i < nB; i++) {
            unsigned char *rec = arr + (nA + i) * INVEN_RECORD_STRIDE;
            int id2 = pid + 1;
            rec[0] = (unsigned char)(id2 & 0xFF);
            rec[1] = (unsigned char)((id2 >> 8) & 0xFF);
            rec[2] = (unsigned char)(countB & 0xFF);
            rec[3] = (unsigned char)((countB >> 8) & 0xFF);
        }
        for (i = 0; i < nEmpty; i++) {
            unsigned char *rec = arr + (nA + nB + i) * INVEN_RECORD_STRIDE;
            rec[0] = rec[1] = 0xFF;
            rec[2] = rec[3] = 0;
        }
        ret = inven_put_item(pid, count, param2);
        printf("%d %d", ret, *cur_of(cat));
        for (i = 0; i < max; i++) {
            unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
            printf(" %d:%d", (short)((unsigned)rec[0] | ((unsigned)rec[1] << 8)),
                   (unsigned)rec[2] | ((unsigned)rec[3] << 8));
        }
        printf(" %d\n", inven_hook_byte_1101e1);
        return 0;
    }
    fprintf(stderr, "modo desconocido: %s\n", argv[1]);
    return 2;
}
