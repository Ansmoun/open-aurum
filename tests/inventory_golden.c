/* Golden de inventory.c. Driver: el test python siembra estado y compara
 * contra un espejo independiente calculado desde el ELF.
 *
 * Uso:
 *   inv_golden type <id>
 *   inv_golden check <cat> <max> <cur> <nfilled> <countper> <id> <count>
 *   inv_golden search <cat> <max> <cur> <nfilled> <countper> <id>
 *   inv_golden totals <cat> <max> <cur> <nfilled> <countper> <id>
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "inventory.h"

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
    for (int i = 0; i < nfilled; i++) {
        unsigned char *rec = arr + i * INVEN_RECORD_STRIDE;
        rec[0] = (unsigned char)(id & 0xFF);
        rec[1] = (unsigned char)((id >> 8) & 0xFF);
        rec[2] = (unsigned char)(countper & 0xFF);
        rec[3] = (unsigned char)((countper >> 8) & 0xFF);
    }
}

int main(int argc, char **argv)
{
    if (argc < 3) {
        fprintf(stderr, "uso insuficiente\n");
        return 2;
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
    if (strcmp(argv[1], "search") && strcmp(argv[1], "totals")) {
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
    fprintf(stderr, "modo desconocido: %s\n", argv[1]);
    return 2;
}
