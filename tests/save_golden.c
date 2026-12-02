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
 *   long <lo> <hi>        save_write_data_long(lo, hi) -> "P <pos>"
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
 * Unidad 3 (saveData):
 *   rpat <idx> <mult> <add> <len>   ref[idx][i] = (u8)(mult*i + add)
 *   sd <slot>             saveData(slot) -> "A/F/S/M/H/P" via hooks
 *   sdfile <path>         vuelca buf[0..pos) a un archivo -> "W <n>"
 *   metadump              5 lineas "E <hex>" con la metadata del slot
 *   share <v>             retorno scripteado de shareSaveData
 * Unidad 4 (loadData):
 *   ld <slot>             loadData(slot) -> "A/O/U/L/E/Q/M/F/J/H/S/T/V/P"
 *   ldfile <path>         carga el blob de archivo para FILE_LoadNSData
 *   fsize <n>             tamano que devuelve FILE_GetNSDataSize
 *   fset <off> <v>        parchea file_blob[off]
 *   uset <off> <v>        parchea el objeto unidad (unit_rec[off])
 *   share2 <v>            retorno scripteado de shareLoadData
 *   ldump                 11 lineas "D <hex>" con los slots exclusivos
 *                         de load (map2, flag, sums, contadores)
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
static int share_val = 1;

/* arena de saveData (malloc scripteado) */
static unsigned char arena[0x4e20];

/* arrays de SaveDataRefs (contenido de cada slot GOT) */
static unsigned char unit_rec[0x1d8];
static void *unit_slot;
static unsigned char a_b794a4[1], a_b79a8c[1];
static unsigned char a_obf[8][2];
static unsigned char a_s16[5][2];
static unsigned char a_i32[3][4];
static unsigned char a_b11[0x11], a_b2[2];
static unsigned char a_it70[0x70 * 0x6a], a_it20[0x20 * 0x6a];
static unsigned char a_it30[0x60 * 0x6a], a_it8[8 * 0x6a];
static unsigned char a_by62[0x62], a_by6[6], a_rec3[0x12], a_b7958c[1];
static unsigned char a_b22[0x22];
static unsigned char a_s16a7[0x14e], a_cnt[2], a_cntd[0x40];
static unsigned char a_qs8[0x50], a_s16a0[0x140], a_b1e[0x1e];
static unsigned char a_b79360[1], a_b9[9];
static unsigned char a_s3[3][2];
static unsigned char a_bl7957c[1], a_b796c4[1], a_b79a98[1], a_bl794bc[1];
static unsigned char a_map[2];
static int16_t meta_79870[4];
static int32_t meta_79264[4];
static uint32_t meta_79260[4];
static uint8_t meta_792a8[4];
static uint16_t meta_79278[4];
static void *gem_slot;
static unsigned char gem_dummy[4];

/* statics de loadData (misma memoria que los refs de save: roundtrip) */
static unsigned char file_blob[0x4e20];
static int file_size;
static char name_buf[16];
static char *name_ptr = name_buf;
static void *unit_ptr;
static unsigned char a_map2[2], a_flag794c4[1];
static unsigned char a_sum[4][2];
static unsigned char a_cnt70[1], a_cnt20[1], a_cnt30[1], a_cnt8[1];
static unsigned char a_cnt22[1];
static int share2_val = 1;

/* statics de saveList/loadList (unidad 6) */
static int8_t lst_idx;
static uint32_t lst_list[0xfa];
static uint32_t lst_time[5];
static uint16_t lst_s16a[3];
static uint8_t lst_bya[3];
static int16_t lst_s16b[3];
static uint32_t lst_pair1[3], lst_pair2[3];
static uint32_t lst_qa[3], lst_qb[3], lst_qc[3], lst_qd[3];
static int lst_exist;
static SaveListRefs LREF;

static uint8_t itbl_ut[34 * 8];
static uint8_t itbl_ux[34 * 8];
static uint8_t itbl_sd[17 * 4];
static uint8_t iv_sel, iv_cur, iv_max;
static uint32_t iv_dptr16, iv_idinven, iv_a, iv_b2;
static SaveItemDataRefs IREF;

static uint8_t xbuf[64];
static char keybuf[16];

static uint8_t mbase[64], mdst[64];
static int mpos;
static uint8_t uboot_unit[0x20];

static struct {
    unsigned char *p;
    int size;
} refs_tbl[] = {
    {unit_rec, 0x1d8}, {a_b794a4, 1}, {a_b79a8c, 1},
    {a_obf[0], 2}, {a_obf[1], 2}, {a_obf[2], 2}, {a_obf[3], 2},
    {a_obf[4], 2}, {a_obf[5], 2}, {a_obf[6], 2}, {a_obf[7], 2},
    {a_s16[0], 2}, {a_s16[1], 2}, {a_s16[2], 2}, {a_s16[3], 2},
    {a_s16[4], 2},
    {a_i32[0], 4}, {a_i32[1], 4}, {a_i32[2], 4},
    {a_b11, 0x11}, {a_b2, 2},
    {a_it70, 0x70 * 0x6a}, {a_it20, 0x20 * 0x6a},
    {a_it30, 0x60 * 0x6a}, {a_it8, 8 * 0x6a},
    {a_by62, 0x62}, {a_by6, 6}, {a_rec3, 0x12}, {a_b7958c, 1},
    {a_b22, 0x22}, {a_s16a7, 0x14e}, {a_cnt, 2}, {a_cntd, 0x40},
    {a_qs8, 0x50}, {a_s16a0, 0x140}, {a_b1e, 0x1e}, {a_b79360, 1},
    {a_b9, 9}, {a_s3[0], 2}, {a_s3[1], 2}, {a_s3[2], 2},
    {a_bl7957c, 1}, {a_b796c4, 1}, {a_b79a98, 1}, {a_bl794bc, 1},
    {a_map, 2},
};

static int last_alloc;

static void *scripted_alloc(int size)
{
    printf("A %d\n", size);
    last_alloc = size;
    return arena;
}

static void scripted_free(void *p)
{
    (void)p;
    printf("F\n");
}

static int scripted_file_save(const char *name, const unsigned char *b,
                              int size)
{
    (void)b;
    printf("S %s %d\n", name, size);
    return size;
}

static void scripted_gem(void *g)
{
    (void)g;
    printf("M\n");
}

static int scripted_share(void)
{
    printf("H %d\n", share_val);
    return share_val;
}

static int scripted_file_load(const char *name, unsigned char *b)
{
    int n = (int)sizeof file_blob;

    printf("O %s\n", name);
    if (last_alloc > 0 && n > last_alloc)
        n = last_alloc;
    memcpy(b, file_blob, n);
    return 1;
}

static int scripted_file_size(const char *name)
{
    (void)name;
    return file_size;
}

static void *scripted_unit_pool(void)
{
    printf("U\n");
    unit_ptr = unit_rec;
    return unit_rec;
}

static void scripted_wear(void *u, const void *it, int idx)
{
    (void)u;
    printf("E %d %d\n", idx, *(const short *)it);
}

static void scripted_reset_slot_sum(int idx)
{
    printf("Q %d\n", idx);
}

static void scripted_reset_my_stat(void *u)
{
    (void)u;
    printf("M\n");
}

static void scripted_load_gem(void)
{
    printf("J\n");
}

static int scripted_share_load(void)
{
    printf("H %d\n", share2_val);
    return share2_val;
}

static void scripted_play_status(int v)
{
    printf("S %d\n", v);
}

static void scripted_menu_status(int v)
{
    printf("T %d\n", v);
}

static void lrefs_fill(LoadDataRefs *r)
{
    unit_ptr = unit_rec;
    r->map_79328 = (int16_t *)(void *)a_map2;
    r->cur_map = (int16_t *)(void *)a_map;
    r->flag_794c4 = a_flag794c4;
    r->unit_slot = &unit_ptr;
    r->b_794a4 = (int8_t *)a_b794a4;
    r->b_79a8c = (int8_t *)a_b79a8c;
    r->obf_79708 = (uint16_t *)(void *)a_obf[0];
    r->obf_797a8 = (uint16_t *)(void *)a_obf[1];
    r->sum_795f4 = (int16_t *)(void *)a_sum[0];
    r->obf_79710 = (uint16_t *)(void *)a_obf[2];
    r->obf_797ac = (uint16_t *)(void *)a_obf[3];
    r->sum_795f8 = (int16_t *)(void *)a_sum[1];
    r->obf_79718 = (uint16_t *)(void *)a_obf[4];
    r->obf_797b0 = (uint16_t *)(void *)a_obf[5];
    r->sum_795fc = (int16_t *)(void *)a_sum[2];
    r->obf_79720 = (uint16_t *)(void *)a_obf[6];
    r->obf_797b4 = (uint16_t *)(void *)a_obf[7];
    r->sum_79600 = (int16_t *)(void *)a_sum[3];
    r->s16_797c0 = (int16_t *)(void *)a_s16[0];
    r->s16_797b8 = (int16_t *)(void *)a_s16[1];
    r->s16_797c4 = (int16_t *)(void *)a_s16[2];
    r->s16_797bc = (int16_t *)(void *)a_s16[3];
    r->s16_797c8 = (int16_t *)(void *)a_s16[4];
    r->i32_79a90 = (uint32_t *)(void *)a_i32[0];
    r->i32_79a94 = (uint32_t *)(void *)a_i32[1];
    r->i32_79380 = (uint32_t *)(void *)a_i32[2];
    r->b11_795a4 = a_b11;
    r->b2_795a8 = a_b2;
    r->cnt70_792e4 = a_cnt70;
    r->it70_792e8 = a_it70;
    r->cnt20_794ac = a_cnt20;
    r->it20_7961c = a_it20;
    r->cnt30_794b0 = a_cnt30;
    r->it30_79314 = a_it30;
    r->cnt8_79aac = a_cnt8;
    r->it8_795c0 = a_it8;
    r->by62_795ec = a_by62;
    r->by6_79550 = a_by6;
    r->rec3_79590 = a_rec3;
    r->b_7958c = (int8_t *)a_b7958c;
    r->b22_794c0 = a_b22;
    r->cnt22_79ab0 = a_cnt22;
    r->s16a7_7949c = (int16_t *)(void *)a_s16a7;
    r->cnt_79424 = (int16_t *)(void *)a_cnt;
    r->cntd_79670 = (int16_t *)(void *)a_cntd;
    r->qs8_795c4 = a_qs8;
    r->s16a0_79498 = (int16_t *)(void *)a_s16a0;
    r->b1e_794b8 = a_b1e;
    r->b_79360 = (int8_t *)a_b79360;
    r->b9_79864 = a_b9;
    r->s16_79580 = (int16_t *)(void *)a_s3[0];
    r->s16_79584 = (int16_t *)(void *)a_s3[1];
    r->s16_79588 = (int16_t *)(void *)a_s3[2];
    r->bl_7957c = a_bl7957c;
    r->b_796c4 = (int8_t *)a_b796c4;
    r->b_79a98 = (int8_t *)a_b79a98;
    r->bl_794bc = a_bl794bc;
    r->name_ref = &name_ptr;
}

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
    if (!strcmp(name, "list"))
        return lst_exist;
    return 0;
}

static void scripted_get_time(uint32_t *t5)
{
    int i;

    for (i = 0; i < 5; i++)
        t5[i] = lst_time[i];
}

static void scripted_boots(void)
{
    printf("B\n");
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

static void refs_fill(SaveDataRefs *r)
{
    unit_slot = unit_rec;
    gem_slot = gem_dummy;
    r->cur_map = (const int16_t *)(const void *)a_map;
    r->unit_ref = (void *const *)&unit_slot;
    r->b_794a4 = (const int8_t *)a_b794a4;
    r->b_79a8c = (const int8_t *)a_b79a8c;
    r->obf_79708 = (const uint16_t *)(const void *)a_obf[0];
    r->obf_797a8 = (const uint16_t *)(const void *)a_obf[1];
    r->obf_79710 = (const uint16_t *)(const void *)a_obf[2];
    r->obf_797ac = (const uint16_t *)(const void *)a_obf[3];
    r->obf_79718 = (const uint16_t *)(const void *)a_obf[4];
    r->obf_797b0 = (const uint16_t *)(const void *)a_obf[5];
    r->obf_79720 = (const uint16_t *)(const void *)a_obf[6];
    r->obf_797b4 = (const uint16_t *)(const void *)a_obf[7];
    r->s16_797c0 = (const int16_t *)(const void *)a_s16[0];
    r->s16_797b8 = (const int16_t *)(const void *)a_s16[1];
    r->s16_797c4 = (const int16_t *)(const void *)a_s16[2];
    r->s16_797bc = (const int16_t *)(const void *)a_s16[3];
    r->s16_797c8 = (const int16_t *)(const void *)a_s16[4];
    r->i32_79a90 = (const int32_t *)(const void *)a_i32[0];
    r->i32_79a94 = (const int32_t *)(const void *)a_i32[1];
    r->i32_79380 = (const int32_t *)(const void *)a_i32[2];
    r->b11_795a4 = a_b11;
    r->b2_795a8 = a_b2;
    r->it70_792e8 = a_it70;
    r->it20_7961c = a_it20;
    r->it30_79314 = a_it30;
    r->it8_795c0 = a_it8;
    r->by62_795ec = a_by62;
    r->by6_79550 = a_by6;
    r->rec3_79590 = a_rec3;
    r->b_7958c = (const int8_t *)a_b7958c;
    r->b22_794c0 = a_b22;
    r->s16a7_7949c = (const int16_t *)(const void *)a_s16a7;
    r->cnt_79424 = (const int16_t *)(const void *)a_cnt;
    r->cntd_79670 = (const int16_t *)(const void *)a_cntd;
    r->qs8_795c4 = a_qs8;
    r->s16a0_79498 = (const int16_t *)(const void *)a_s16a0;
    r->b1e_794b8 = a_b1e;
    r->b_79360 = (const int8_t *)a_b79360;
    r->b9_79864 = a_b9;
    r->s16_79580 = (const int16_t *)(const void *)a_s3[0];
    r->s16_79584 = (const int16_t *)(const void *)a_s3[1];
    r->s16_79588 = (const int16_t *)(const void *)a_s3[2];
    r->bl_7957c = a_bl7957c;
    r->b_796c4 = (const int8_t *)a_b796c4;
    r->b_79a98 = (const int8_t *)a_b79a98;
    r->bl_794bc = a_bl794bc;
    r->meta_79870 = meta_79870;
    r->meta_79264 = meta_79264;
    r->meta_79260 = meta_79260;
    r->meta_792a8 = meta_792a8;
    r->meta_79278 = meta_79278;
    r->gem_ref = (void *const *)&gem_slot;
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
    C.mem_alloc = scripted_alloc;
    C.mem_free = scripted_free;
    C.file_save_ns = scripted_file_save;
    C.save_gem_data = scripted_gem;
    C.share_save_data = scripted_share;
    C.file_load_ns = scripted_file_load;
    C.file_ns_size = scripted_file_size;
    C.get_unit_from_pool = scripted_unit_pool;
    C.wear_item_with_data = scripted_wear;
    C.reset_slot_sum = scripted_reset_slot_sum;
    C.reset_my_stat = scripted_reset_my_stat;
    C.load_gem_data_from_file = scripted_load_gem;
    C.share_load_data = scripted_share_load;
    C.set_game_play_status = scripted_play_status;
    C.set_game_status_game_menu = scripted_menu_status;
    C.get_time = scripted_get_time;
    C.check_and_create_boots = scripted_boots;
    IREF.use_type_tbl = itbl_ut;
    IREF.use_idx_tbl = itbl_ux;
    IREF.shop_data = itbl_sd;
    IREF.sel_tmp_idx = &iv_sel;
    IREF.cur_tmp_size = &iv_cur;
    IREF.tmp_max_size = &iv_max;
    IREF.tmp_idx_dptr16 = &iv_dptr16;
    IREF.tmp_id_inven = &iv_idinven;
    IREF.tmp_item_idx_inven = &iv_a;
    IREF.tmp_idx_dptr = &iv_b2;
    LREF.idx = &lst_idx;
    LREF.list = lst_list;
    LREF.time5 = lst_time;
    LREF.s16a = lst_s16a;
    LREF.bya = lst_bya;
    LREF.s16b = lst_s16b;
    LREF.pair1 = lst_pair1;
    LREF.pair2 = lst_pair2;
    LREF.q_a = lst_qa;
    LREF.q_b = lst_qb;
    LREF.q_c = lst_qc;
    LREF.q_d = lst_qd;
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
        } else if (!strcmp(cmd, "long")) {
            unsigned long long lo;
            long long hi;
            if (scanf("%llu %lld", &lo, &hi) != 2)
                return 1;
            save_write_data_long(&C, (uint32_t)lo, (int32_t)hi);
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
        } else if (!strcmp(cmd, "rpat")) {
            int idx, mult, add, len, i;
            if (scanf("%d %d %d %d", &idx, &mult, &add, &len) != 4)
                return 1;
            if (idx < 0 || (unsigned)idx >= sizeof refs_tbl / sizeof refs_tbl[0])
                return 1;
            if (len > refs_tbl[idx].size)
                len = refs_tbl[idx].size;
            for (i = 0; i < len; i++)
                refs_tbl[idx].p[i] =
                    (unsigned char)(mult * i + add);
        } else if (!strcmp(cmd, "share")) {
            if (scanf("%d", &share_val) != 1)
                return 1;
        } else if (!strcmp(cmd, "sd")) {
            int slot;
            SaveDataRefs r;
            if (scanf("%d", &slot) != 1)
                return 1;
            refs_fill(&r);
            save_save_data(&C, slot, &r);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "adump")) {
            put_hex(arena, C.pos);
        } else if (!strcmp(cmd, "sdfile")) {
            char path[256];
            FILE *f;
            if (scanf("%255s", path) != 1)
                return 1;
            f = fopen(path, "wb");
            if (!f)
                return 1;
            fwrite(C.buf, 1, (size_t)C.pos, f);
            fclose(f);
            printf("W %d\n", C.pos);
        } else if (!strcmp(cmd, "metadump")) {
            put_hex((const unsigned char *)meta_79870, 8);
            put_hex((const unsigned char *)meta_79264, 16);
            put_hex((const unsigned char *)meta_79260, 16);
            put_hex(meta_792a8, 4);
            put_hex((const unsigned char *)meta_79278, 8);
        } else if (!strcmp(cmd, "ld")) {
            int slot;
            LoadDataRefs r;
            if (scanf("%d", &slot) != 1)
                return 1;
            lrefs_fill(&r);
            printf("V %d\n", save_load_data(&C, slot, &r));
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "ldfile")) {
            char path[256];
            FILE *f;
            if (scanf("%255s", path) != 1)
                return 1;
            f = fopen(path, "rb");
            if (!f)
                return 1;
            file_size = (int)fread(file_blob, 1, sizeof file_blob, f);
            fclose(f);
        } else if (!strcmp(cmd, "fsize")) {
            if (scanf("%d", &file_size) != 1)
                return 1;
        } else if (!strcmp(cmd, "fset")) {
            int o, v;
            if (scanf("%d %d", &o, &v) != 2)
                return 1;
            file_blob[o] = (unsigned char)v;
        } else if (!strcmp(cmd, "uset")) {
            int o, v;
            if (scanf("%d %d", &o, &v) != 2)
                return 1;
            unit_rec[o] = (unsigned char)v;
        } else if (!strcmp(cmd, "share2")) {
            if (scanf("%d", &share2_val) != 1)
                return 1;
        } else if (!strcmp(cmd, "ldump")) {
            put_hex(a_map2, 2);
            put_hex(a_flag794c4, 1);
            put_hex(a_sum[0], 2);
            put_hex(a_sum[1], 2);
            put_hex(a_sum[2], 2);
            put_hex(a_sum[3], 2);
            put_hex(a_cnt70, 1);
            put_hex(a_cnt20, 1);
            put_hex(a_cnt30, 1);
            put_hex(a_cnt8, 1);
            put_hex(a_cnt22, 1);
        } else if (!strcmp(cmd, "lset")) {
            char fld[16];
            int i;
            long long v;
            if (scanf("%15s %d %lld", fld, &i, &v) != 3)
                return 1;
            if (!strcmp(fld, "idx"))
                lst_idx = (int8_t)v;
            else if (!strcmp(fld, "time"))
                lst_time[i] = (uint32_t)v;
            else if (!strcmp(fld, "s16a"))
                lst_s16a[i] = (uint16_t)v;
            else if (!strcmp(fld, "bya"))
                lst_bya[i] = (uint8_t)v;
            else if (!strcmp(fld, "s16b"))
                lst_s16b[i] = (int16_t)v;
            else if (!strcmp(fld, "p1"))
                lst_pair1[i] = (uint32_t)v;
            else if (!strcmp(fld, "p2"))
                lst_pair2[i] = (uint32_t)v;
            else if (!strcmp(fld, "qa"))
                lst_qa[i] = (uint32_t)v;
            else if (!strcmp(fld, "qb"))
                lst_qb[i] = (uint32_t)v;
            else if (!strcmp(fld, "qc"))
                lst_qc[i] = (uint32_t)v;
            else if (!strcmp(fld, "qd"))
                lst_qd[i] = (uint32_t)v;
            else if (!strcmp(fld, "list"))
                lst_list[i] = (uint32_t)v;
            else
                return 1;
        } else if (!strcmp(cmd, "lexist")) {
            if (scanf("%d", &lst_exist) != 1)
                return 1;
        } else if (!strcmp(cmd, "sl")) {
            save_save_list(&C, &LREF);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "ll")) {
            save_load_list(&C, &LREF, 0x1122334455667788LL);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "ldumps")) {
            printf("E %d %d %d %d %d %d %d %d %d %d\n", lst_idx,
                   lst_s16a[0], lst_s16a[1], lst_s16a[2],
                   lst_bya[0], lst_bya[1], lst_bya[2],
                   lst_s16b[0], lst_s16b[1], lst_s16b[2]);
        } else if (!strcmp(cmd, "ldumpp")) {
            printf("E %u %u %u %u %u %u\n", lst_pair1[0], lst_pair1[1],
                   lst_pair1[2], lst_pair2[0], lst_pair2[1],
                   lst_pair2[2]);
        } else if (!strcmp(cmd, "ldumpq")) {
            printf("E %d %d %d %d %d %d %d %d %d %d %d %d\n",
                   lst_qa[0], lst_qa[1], lst_qa[2],
                   lst_qb[0], lst_qb[1], lst_qb[2],
                   lst_qc[0], lst_qc[1], lst_qc[2],
                   lst_qd[0], lst_qd[1], lst_qd[2]);
        } else if (!strcmp(cmd, "ldumpl")) {
            int i;
            printf("E %u", (unsigned)lst_idx);
            for (i = 0; i < 30; i++)
                printf(" %u", lst_list[i]);
            printf("\n");
        } else if (!strcmp(cmd, "usetbl")) {
            char tbl[8];
            int i;
            long long v;
            if (scanf("%7s %d %lld", tbl, &i, &v) != 3)
                return 1;
            if (!strcmp(tbl, "ut")) {
                if (i < 0 || i >= (int)sizeof itbl_ut)
                    return 1;
                itbl_ut[i] = (uint8_t)v;
            } else if (!strcmp(tbl, "ux")) {
                if (i < 0 || i >= (int)sizeof itbl_ux)
                    return 1;
                itbl_ux[i] = (uint8_t)v;
            } else if (!strcmp(tbl, "sd")) {
                if (i < 0 || i >= (int)sizeof itbl_sd)
                    return 1;
                itbl_sd[i] = (uint8_t)v;
            } else {
                return 1;
            }
        } else if (!strcmp(cmd, "usetg")) {
            char fld[8];
            long long v;
            if (scanf("%7s %lld", fld, &v) != 2)
                return 1;
            if (!strcmp(fld, "sel"))
                iv_sel = (uint8_t)v;
            else if (!strcmp(fld, "cur"))
                iv_cur = (uint8_t)v;
            else if (!strcmp(fld, "max"))
                iv_max = (uint8_t)v;
            else if (!strcmp(fld, "dptr16"))
                iv_dptr16 = (uint32_t)v;
            else if (!strcmp(fld, "idinven"))
                iv_idinven = (uint32_t)v;
            else if (!strcmp(fld, "a"))
                iv_a = (uint32_t)v;
            else if (!strcmp(fld, "b2"))
                iv_b2 = (uint32_t)v;
            else
                return 1;
        } else if (!strcmp(cmd, "udt")) {
            int id;
            if (scanf("%d", &id) != 1)
                return 1;
            printf("R %d\n", save_get_item_use_data_type(&IREF, id));
        } else if (!strcmp(cmd, "udi")) {
            int id;
            if (scanf("%d", &id) != 1)
                return 1;
            printf("R %d\n", save_get_item_use_data_idx(&IREF, id));
        } else if (!strcmp(cmd, "gilf")) {
            int id;
            if (scanf("%d", &id) != 1)
                return 1;
            printf("R %d\n", save_get_item_list_from_data(&C, &IREF, id));
        } else if (!strcmp(cmd, "idump")) {
            put_hex(arena, 0xc0);
        } else if (!strcmp(cmd, "gdump")) {
            printf("G %d %d %d %d %d %d %d\n", iv_sel, iv_cur, iv_max,
                   iv_dptr16 != 0, iv_idinven != 0, iv_a != 0,
                   iv_b2 != 0);
        } else if (!strcmp(cmd, "xset")) {
            int i;
            long long v;
            if (scanf("%d %lld", &i, &v) != 2)
                return 1;
            if (i < 0 || i >= 64)
                return 1;
            xbuf[i] = (uint8_t)v;
        } else if (!strcmp(cmd, "kset")) {
            int i;
            long long v;
            if (scanf("%d %lld", &i, &v) != 2)
                return 1;
            if (i < 0 || i >= 16)
                return 1;
            keybuf[i] = (char)(uint8_t)v;
        } else if (!strcmp(cmd, "ek") || !strcmp(cmd, "dk")) {
            int start, len;
            if (scanf("%d %d", &start, &len) != 2)
                return 1;
            if (!strcmp(cmd, "ek"))
                save_encode_data_with_key(xbuf, start, len, keybuf);
            else
                save_decode_data_with_key(xbuf, start, len, keybuf);
        } else if (!strcmp(cmd, "xdump")) {
            int n;
            if (scanf("%d", &n) != 1)
                return 1;
            put_hex(xbuf, n);
        } else if (!strcmp(cmd, "mrdb")) {
            int i;
            long long v;
            if (scanf("%d %lld", &i, &v) != 2)
                return 1;
            if (i < 0 || i >= 64)
                return 1;
            mbase[i] = (uint8_t)v;
        } else if (!strcmp(cmd, "mrdp")) {
            if (scanf("%d", &mpos) != 1)
                return 1;
        } else if (!strcmp(cmd, "mrd")) {
            int len, ret;
            if (scanf("%d", &len) != 1)
                return 1;
            ret = save_my_read_file(mbase, &mpos, mdst, len);
            printf("R %d\n", ret);
            printf("P %d\n", mpos);
            put_hex(mdst, 16);
        } else if (!strcmp(cmd, "uboot")) {
            long long v;
            if (scanf("%lld", &v) != 1)
                return 1;
            uboot_unit[0xf] = (uint8_t)v;
        } else if (!strcmp(cmd, "lmboot")) {
            save_load_my_boots(&C, uboot_unit);
        } else {
            return 1;
        }
    }
    return 0;
}
