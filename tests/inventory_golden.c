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
#include <stddef.h>

#include "inventory.h"
#include "item.h"
#include "question.h"
#include "gamedata.h"   /* ITEM_DATA @0xeeaf0 (modo fgi, u142) */

static int usi_mode(int argc, char **argv);
static int cui_mode(int argc, char **argv);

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
    if (argc >= 2 && !strcmp(argv[1], "usi"))
        return usi_mode(argc, argv);
    if (argc >= 2 && !strcmp(argv[1], "cui"))
        return cui_mode(argc, argv);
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

/* ---- modo usi (u143): useItem @ELF 0x63150..0x635b2 ------------------ */

/* Tabla use-item real @0xe7ab2 (u114; el env->use_tab apunta aqui y se
 * parchea con min=/max= para casos de esquina). */
static const short USI_REAL_TAB[34][4] = {
    {768, 0, 400, 400}, {769, 0, 1000, 1000}, {770, 0, 2000, 2000},
    {771, 2, 200, 200}, {772, 2, 400, 400}, {773, 2, 1000, 1000},
    {774, 4, 20, 20}, {775, 4, 45, 45}, {776, 4, 70, 70},
    {777, 5, -1, 0}, {778, 6, -1, 0}, {779, 6, -1, 0}, {780, 6, -1, 0},
    {781, 6, -1, 0}, {782, 6, -1, 0}, {783, 6, -1, 0},
    {786, 12, -1, 0}, {788, 11, -1, 0}, {789, 10, -1, 0},
    {790, 7, -1, 0}, {791, 8, -1, 0}, {792, 9, -1, 0},
    {793, 15, -1, 0}, {794, 20, -1, 0}, {795, 16, -1, 0},
    {796, 17, -1, 0}, {797, 13, -1, 0}, {798, 14, -1, 0},
    {799, 18, -1, 0}, {800, 19, -1, 0}, {801, 19, -1, 0},
    {802, 19, -1, 0}, {803, 19, -1, 0}, {804, 19, -1, 0},
};

static int usi_id;                      /* id en curso (hook de strings) */
static char usi_popbuf[192];
static int usi_pi_ret;                  /* retorno hook passive index */
static uint8_t usi_psd_row_w[16];       /* PASSIVE_SKILL_DETAIL_DATA fila:
                                         * [pi*5+1] mul, [pi*5+2] add */
static uint8_t usi_ask[0x100];          /* add_skill 0x11c31d */
static uint8_t usi_mys[0x100];          /* my_skill 0x11c37f */
static uint16_t usi_warp_tab[6 * 4];    /* tabla warp 0x100460: 4 records
                                         * de 6 u16, usa +0..+6 */
static uint16_t usi_t5_106986, usi_t5_106984, usi_t5_106982, usi_t5_next;
static uint8_t usi_t5_106980;
static const void *usi_leader_slot;
static uint8_t usi_leader[0x100];       /* unit lider (X de T5) */
static uint8_t usi_t6_state;
static const uint16_t *usi_t6_rec_slot;
static uint32_t usi_t6_used;
static uint16_t usi_t6_rec0;
static uint16_t usi_m1, usi_m2, usi_m3, usi_m4;
static uint8_t usi_lvl;
static uint8_t usi_t14[0x50];
static uint8_t usi_t15v, usi_t20v;
static uint8_t usi_pocket, usi_sortidx;

static int usi_passive_idx(int id)
{
    (void)id;
    return usi_pi_ret;
}

static const char *usi_localized(const char *key)
{
    if (key == (const char *)(uintptr_t)(INVEN_USE_STR_BASE +
                                         (ptrdiff_t)usi_id * 0x2d))
        return "S1";
    if (key == (const char *)(uintptr_t)INVEN_USE_STR_1962)
        return "S2";
    return "S?";
}

static void usi_popup(int a, int b, const char *str, int c, int d, int e)
{
    (void)a; (void)b; (void)c; (void)d; (void)e;
    snprintf(usi_popbuf, sizeof usi_popbuf, "%s", str);
}

static unsigned usi_h(const unsigned char *p)
{
    return (unsigned)p[0] | ((unsigned)p[1] << 8);
}

static int usi_mode(int argc, char **argv)
{
    static short tab[34][4];
    InvenUseItemEnv env;
    int id = atoi(argv[2]);
    int slot = atoi(argv[3]);
    int i, ret;
    int sk4d = 0, ask4d = 0, pimul = 0, piadd = 0;
    int ovmin = -0x8000, ovmax = -0x8000;
    int u1c = 0, u20 = 0, u24 = 0, u28 = 0, uc0 = 0, uc4 = 0;
    int w0 = 0, w1 = 0, w2 = 0, w3 = 0;

    memset(tab, 0, sizeof tab);
    memcpy(tab, USI_REAL_TAB, sizeof tab);
    memset(usi_ask, 0, sizeof usi_ask);
    memset(usi_mys, 0, sizeof usi_mys);
    memset(usi_warp_tab, 0, sizeof usi_warp_tab);
    memset(usi_leader, 0, sizeof usi_leader);
    memset(usi_t14, 0, sizeof usi_t14);
    usi_id = id;
    usi_pi_ret = 0;
    usi_popbuf[0] = 0;
    usi_t5_106986 = usi_t5_106984 = usi_t5_106982 = usi_t5_next = 0;
    usi_t5_106980 = 0;
    usi_t6_state = 0;
    usi_t6_used = 0;
    usi_t6_rec0 = 0;
    usi_m1 = usi_m2 = usi_m3 = usi_m4 = 0;
    usi_lvl = 0;
    usi_t15v = usi_t20v = 0;
    usi_pocket = 0;
    usi_sortidx = 0;
    question_sort_flag = 0;
    for (i = 4; i < argc; i++) {
        char *k = argv[i];
        char *eq = strchr(k, '=');
        char *tok;
        int v;

        if (!eq)
            continue;
        *eq = 0;
        tok = eq + 1;
        v = (int)strtol(tok, NULL, 0);
        if (!strcmp(k, "sk4d")) sk4d = v;
        else if (!strcmp(k, "ask4d")) ask4d = v;
        else if (!strcmp(k, "pi")) usi_pi_ret = v;
        else if (!strcmp(k, "pimul")) pimul = v;
        else if (!strcmp(k, "piadd")) piadd = v;
        else if (!strcmp(k, "pocket")) usi_pocket = (uint8_t)v;
        else if (!strcmp(k, "sortidx")) usi_sortidx = (uint8_t)v;
        else if (!strcmp(k, "sf")) question_sort_flag = (unsigned char)v;
        else if (!strcmp(k, "stab")) {
            char *p = tok;
            while (*p) {
                int ix = (int)strtol(p, &p, 0);
                int vv;
                if (*p != ':')
                    break;
                p++;
                vv = (int)strtol(p, &p, 0);
                if (ix >= 0 && ix < 0x100)
                    question_sort_tab[ix] = (unsigned short)vv;
                if (*p == ',')
                    p++;
            }
        } else if (!strcmp(k, "u1c")) u1c = v;
        else if (!strcmp(k, "u20")) u20 = v;
        else if (!strcmp(k, "u24")) u24 = v;
        else if (!strcmp(k, "u28")) u28 = v;
        else if (!strcmp(k, "uc0")) uc0 = v;
        else if (!strcmp(k, "uc4")) uc4 = v;
        else if (!strcmp(k, "min")) ovmin = v;
        else if (!strcmp(k, "max")) ovmax = v;
        else if (!strcmp(k, "lvl")) usi_lvl = (uint8_t)v;
        else if (!strcmp(k, "w0")) w0 = v;
        else if (!strcmp(k, "w1")) w1 = v;
        else if (!strcmp(k, "w2")) w2 = v;
        else if (!strcmp(k, "w3")) w3 = v;
        else if (!strcmp(k, "m1")) usi_m1 = (uint16_t)v;
        else if (!strcmp(k, "m2")) usi_m2 = (uint16_t)v;
        else if (!strcmp(k, "m3")) usi_m3 = (uint16_t)v;
        else if (!strcmp(k, "m4")) usi_m4 = (uint16_t)v;
        else if (!strcmp(k, "t14")) {
            const char *hex = tok;
            int n = 0;
            while (hex[0] && hex[1] && n < (int)sizeof usi_t14) {
                unsigned b;
                if (sscanf(hex, "%2x", &b) != 1)
                    break;
                usi_t14[n++] = (uint8_t)b;
                hex += 2;
            }
        } else if (!strcmp(k, "t15v")) usi_t15v = (uint8_t)v;
        else if (!strcmp(k, "t20v")) usi_t20v = (uint8_t)v;
        else if (!strcmp(k, "curmap"))
            usi_t5_106986 = (uint16_t)v;    /* valor viejo del global */
        else if (!strcmp(k, "g86")) usi_t5_106986 = (uint16_t)v;
        else if (!strcmp(k, "g82")) usi_t5_106982 = (uint16_t)v;
        else if (!strcmp(k, "g84")) usi_t5_106984 = (uint16_t)v;
        else if (!strcmp(k, "g80")) usi_t5_106980 = (uint8_t)v;
        else if (!strcmp(k, "nextmap")) usi_t5_next = (uint16_t)v;
        else if (!strcmp(k, "l92"))
            *(uint16_t *)(usi_leader + 0x92) = (uint16_t)v;
        else if (!strcmp(k, "l94"))
            *(uint16_t *)(usi_leader + 0x94) = (uint16_t)v;
        else if (!strcmp(k, "rec0")) usi_t6_rec0 = (uint16_t)v;
        else if (!strcmp(k, "used")) usi_t6_used = (uint32_t)v;
        else if (!strcmp(k, "seed")) {
            /* seed=cat:max:cur:nfilled:countper:id */
            int c = (int)strtol(tok, &tok, 0);
            int mx, cu, nf, cp, sid;
            if (*tok == ':') tok++;
            mx = (int)strtol(tok, &tok, 0);
            if (*tok == ':') tok++;
            cu = (int)strtol(tok, &tok, 0);
            if (*tok == ':') tok++;
            nf = (int)strtol(tok, &tok, 0);
            if (*tok == ':') tok++;
            cp = (int)strtol(tok, &tok, 0);
            if (*tok == ':') tok++;
            sid = (int)strtol(tok, &tok, 0);
            seed(c, mx, cu, nf, cp, sid);
        } else if (!strcmp(k, "patch")) {
            /* patch=cat:idx:id:cnt */
            int c = (int)strtol(tok, &tok, 0);
            int ix, sid, cnt;
            unsigned char *rec;
            if (*tok == ':') tok++;
            ix = (int)strtol(tok, &tok, 0);
            if (*tok == ':') tok++;
            sid = (int)strtol(tok, &tok, 0);
            if (*tok == ':') tok++;
            cnt = (int)strtol(tok, &tok, 0);
            rec = arr_of(c) + (unsigned)ix * INVEN_RECORD_STRIDE;
            rec[0] = (unsigned char)(sid & 0xFF);
            rec[1] = (unsigned char)((sid >> 8) & 0xFF);
            rec[2] = (unsigned char)(cnt & 0xFF);
            rec[3] = (unsigned char)((cnt >> 8) & 0xFF);
        } else if (!strcmp(k, "mys")) {
            /* mys=k0,k1,... bytes iniciales de my_skill */
            char *p = tok;
            int n = 0;
            while (*p && n < 0x62) {
                usi_mys[n++] = (uint8_t)strtol(p, &p, 0);
                if (*p == ',')
                    p++;
            }
        }
        *eq = '=';
    }
    usi_mys[0x4d] = (uint8_t)sk4d;
    usi_ask[0x4d] = (uint8_t)ask4d;
    usi_psd_row_w[usi_pi_ret * 5 + 1] = (uint8_t)pimul;
    usi_psd_row_w[usi_pi_ret * 5 + 2] = (uint8_t)piadd;
    usi_warp_tab[(size_t)usi_lvl * 6 + 0] = (uint16_t)w0;
    usi_warp_tab[(size_t)usi_lvl * 6 + 1] = (uint16_t)w1;
    usi_warp_tab[(size_t)usi_lvl * 6 + 2] = (uint16_t)w2;
    usi_warp_tab[(size_t)usi_lvl * 6 + 3] = (uint16_t)w3;
    *(int32_t *)(usi_leader + 0x1c) = (int32_t)u1c;
    *(int32_t *)(usi_leader + 0x20) = (int32_t)u20;
    *(int32_t *)(usi_leader + 0x24) = (int32_t)u24;
    *(int32_t *)(usi_leader + 0x28) = (int32_t)u28;
    *(int32_t *)(usi_leader + 0xc0) = (int32_t)uc0;
    *(int32_t *)(usi_leader + 0xc4) = (int32_t)uc4;
    usi_leader_slot = usi_leader;
    usi_t6_rec_slot = &usi_t6_rec0;
    if (ovmin != -0x8000 || ovmax != -0x8000) {
        int ix = inven_get_item_use_data_idx(id);
        if (ix >= 0 && ix < 34) {
            if (ovmin != -0x8000)
                tab[ix][2] = (short)ovmin;
            if (ovmax != -0x8000)
                tab[ix][3] = (short)ovmax;
        }
    }

    memset(&env, 0, sizeof env);
    env.sort_idx_10ea51 = &usi_sortidx;
    env.select_pocket = &usi_pocket;
    env.use_tab = &tab[0][0];
    env.my_skill = usi_mys;
    env.add_skill = usi_ask;
    env.passive_detail = usi_psd_row_w;
    env.get_passive_skill_detail_index = usi_passive_idx;
    env.t5_106986 = &usi_t5_106986;
    env.t5_106984 = &usi_t5_106984;
    env.t5_106982 = &usi_t5_106982;
    env.t5_106980 = &usi_t5_106980;
    env.t5_leader_ptr = &usi_leader_slot;
    env.t5_next_map = &usi_t5_next;
    env.t5_cur_map = &usi_t5_106986;    /* currentFieldMap: valor g86 */
    env.t6_10e9d1 = &usi_t6_state;
    env.t6_rec_ptr = &usi_t6_rec_slot;
    env.t6_used_id = &usi_t6_used;
    env.t13_lvl = &usi_lvl;
    env.t13_tab = usi_warp_tab;
    env.t13_m1 = &usi_m1;
    env.t13_m2 = &usi_m2;
    env.t13_m3 = &usi_m3;
    env.t13_m4 = &usi_m4;
    env.t14_tab = usi_t14;
    env.t15_ctr = &usi_t15v;
    env.t20_ctr = &usi_t20v;
    env.get_localized_string = usi_localized;
    env.set_popup_info = usi_popup;

    ret = inven_use_item(id, usi_leader, slot, &env);

    printf("R %d\n", ret);
    printf("U1C %d\n", *(int32_t *)(usi_leader + 0x1c));
    printf("U24 %d\n", *(int32_t *)(usi_leader + 0x24));
    printf("UC0 %d\n", *(int32_t *)(usi_leader + 0xc0));
    printf("UC4 %d\n", *(int32_t *)(usi_leader + 0xc4));
    printf("SK");
    for (i = 0; i < 0x62; i++)
        printf(" %d", usi_mys[i]);
    printf("\n");
    printf("T14");
    for (i = 0; i < (int)sizeof usi_t14; i++)
        printf(" %d", usi_t14[i]);
    printf("\n");
    printf("T15 %d\n", usi_t15v);
    printf("T20 %d\n", usi_t20v);
    printf("SORT %d\n", usi_sortidx);
    printf("T6B %d\n", usi_t6_state);
    printf("USED %d\n", (int32_t)usi_t6_used);
    printf("G80 %d\n", usi_t5_106980);
    printf("G82 %d\n", usi_t5_106982);
    printf("G84 %d\n", usi_t5_106984);
    printf("G86 %d\n", usi_t5_106986);
    printf("NEXT %d\n", usi_t5_next);
    printf("L92 %d\n", usi_h(usi_leader + 0x92));
    printf("L94 %d\n", usi_h(usi_leader + 0x94));
    printf("M %d %d %d %d\n", usi_m1, usi_m2, usi_m3, usi_m4);
    printf("GPS %d %d\n", env.gps_count, env.last_gps);
    printf("GSGP %d\n", env.gsgp_count);
    printf("CIGM %d %d %d\n", env.cigm_count, env.last_cigm_state,
           env.last_cigm_init);
    printf("RMS %d\n", env.rms_count);
    printf("POP %d %d %d %d %d %d\n", env.popup_count, env.popup_a,
           env.popup_b, env.popup_c, env.popup_d, env.popup_e);
    printf("POPSTR %s\n", usi_popbuf);
    for (i = 0; i < 3; i++) {
        int j;
        unsigned char *arr = arr_of(i);
        printf("INV%d %d", i, *cur_of(i));
        for (j = 0; j < 6; j++) {
            unsigned char *rec = arr + (unsigned)j * INVEN_RECORD_STRIDE;
            printf(" %d:%d", usi_h(rec), usi_h(rec + 2));
        }
        printf(" %d\n", inven_hook_byte_1101e1);
    }
    return 0;
}

/* Modo cui (u145): checkUseStatInit. Args: lvl=<byte 0x10ea51>,
 * m1..m4=<u16 espejos> y w0..w3=<record warp del lvl>. Solo imprime el
 * retorno (la funcion no toca estado). */
static int cui_mode(int argc, char **argv)
{
    int w0 = 0, w1 = 0, w2 = 0, w3 = 0;
    int i, ret;

    memset(usi_warp_tab, 0, sizeof usi_warp_tab);
    usi_lvl = 0;
    usi_m1 = usi_m2 = usi_m3 = usi_m4 = 0;
    for (i = 2; i < argc; i++) {
        char *k = argv[i];
        char *eq = strchr(k, '=');
        char *tok;
        int v;

        if (!eq)
            continue;
        *eq = 0;
        tok = eq + 1;
        v = (int)strtol(tok, NULL, 0);
        if (!strcmp(k, "lvl")) usi_lvl = (uint8_t)v;
        else if (!strcmp(k, "w0")) w0 = v;
        else if (!strcmp(k, "w1")) w1 = v;
        else if (!strcmp(k, "w2")) w2 = v;
        else if (!strcmp(k, "w3")) w3 = v;
        else if (!strcmp(k, "m1")) usi_m1 = (uint16_t)v;
        else if (!strcmp(k, "m2")) usi_m2 = (uint16_t)v;
        else if (!strcmp(k, "m3")) usi_m3 = (uint16_t)v;
        else if (!strcmp(k, "m4")) usi_m4 = (uint16_t)v;
        *eq = '=';
    }
    usi_warp_tab[(size_t)usi_lvl * 6 + 0] = (uint16_t)w0;
    usi_warp_tab[(size_t)usi_lvl * 6 + 1] = (uint16_t)w1;
    usi_warp_tab[(size_t)usi_lvl * 6 + 2] = (uint16_t)w2;
    usi_warp_tab[(size_t)usi_lvl * 6 + 3] = (uint16_t)w3;
    ret = inven_check_use_stat_init(&usi_lvl, &usi_m1, &usi_m2, &usi_m3,
                                    &usi_m4, usi_warp_tab);
    printf("R %d\n", ret);
    printf("M %d %d %d %d\n", usi_m1, usi_m2, usi_m3, usi_m4);
    return 0;
}
