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
 * Unidad 3 (saveData):
 *   rpat <idx> <mult> <add> <len>   ref[idx][i] = (u8)(mult*i + add)
 *   sd <slot>             saveData(slot) -> "A/F/S/M/H/P" via hooks
 *   sdfile <path>         vuelca buf[0..pos) a un archivo -> "W <n>"
 *   metadump              5 lineas "E <hex>" con la metadata del slot
 *   share <v>             retorno scripteado de shareSaveData
 *   optexist <0|1>        flag de MC_fsIsExist("option") para optload
 *   optload               loadOption @0x4f0d4 -> "N/G/R/P" via hooks
 *   optfile               copia buf -> file_blob (FILE_SaveNSData
 *                         ficticio) para el siguiente optload
 *   optget <cell>         valor actual de la celda -> "V <v>"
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

/* statics u298 (saveOption @0x49914): celdas de opciones y volumen */
static unsigned char a_opt418[1], a_opt73e[1], a_opt73d[1], a_opt73c[1];
static unsigned char a_opt730[1], a_opt73b[1], a_opt73a[1], a_optbbac[1];
static unsigned char a_opt739[1];
static unsigned char a_opt749[1], a_opt746[1], a_opte99a[1], a_opt731[1];
static unsigned char a_optget[1];
static const unsigned char *regist_ptr;
static int regist_getter(const SaveCtx *s)
{
    (void)s;
    return (int)*regist_ptr;
}
static void hook_sound_setting(void)
{
    printf("N sound\n");
}
static void hook_set_game_speed(int v)
{
    printf("G %d\n", v);
}
static void hook_regist_set(int v)
{
    a_optget[0] = (unsigned char)v;
    printf("R %d\n", v);
}
static int32_t vol_11c408;
static int opt_initialized;
static int opt_exist;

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

static void *scripted_alloc(int size)
{
    printf("A %d\n", size);
    (void)size;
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
    printf("O %s\n", name);
    memcpy(b, file_blob, file_size);   /* FILE_LoadNSData carga el
                                        * tamano del fichero, no el
                                        * buffer entero */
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

/* Stub de enlace: C.reset_slot_sum esta SIEMPRE puesto (linea de
 * scripted_reset_slot_sum abajo), asi que la rama real de save.c
 * (u113, bl 0x284cc @0x5ded4) nunca se ejecuta en este harness y el
 * stub solo existe para que el link de save_golden.c + save.c cierre
 * sin arrastrar inventory.c entero. */
void inven_reset_copy_sum(int idx)
{
    (void)idx;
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
    if (!strcmp(name, "option"))
        return opt_exist;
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
    C.opt_11c418 = a_opt418;
    C.opt_106749 = (int8_t *)a_opt749;
    C.opt_106746 = (int8_t *)a_opt746;
    C.opt_10e99a = (int8_t *)a_opte99a;
    C.opt_10673e = a_opt73e;
    C.opt_10673d = a_opt73d;
    C.opt_10673c = a_opt73c;
    C.opt_106730 = (int8_t *)a_opt730;
    C.opt_10673b = a_opt73b;
    C.opt_10673a = a_opt73a;
    C.opt_11bbac = a_optbbac;
    C.opt_106739 = a_opt739;
    C.opt_106731 = (int8_t *)a_opt731;
    regist_ptr = a_optget;
    C.regist_experience_get = regist_getter;
    C.sound_setting = hook_sound_setting;
    C.set_game_speed = hook_set_game_speed;
    C.regist_experience_set = hook_regist_set;
    C.vol_11c408 = &vol_11c408;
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
    memset(buf, 0, sizeof buf);
    memset(rec, 0, sizeof rec);
    C.pos = 0;
    memset(a_optget, 0, sizeof a_optget);
    vol_11c408 = 0;
    while (scanf("%31s", cmd) == 1) {
        if (!strcmp(cmd, "init")) {
            memset(buf, 0, sizeof buf);
            C.pos = 0;
        } else if (!strcmp(cmd, "optinit")) {
            memset(a_opt418, 0, sizeof a_opt418);
            memset(a_opt749, 0, sizeof a_opt749);
            memset(a_opt746, 0, sizeof a_opt746);
            memset(a_opte99a, 0, sizeof a_opte99a);
            memset(a_opt73e, 0, sizeof a_opt73e);
            memset(a_opt73d, 0, sizeof a_opt73d);
            memset(a_opt73c, 0, sizeof a_opt73c);
            memset(a_opt730, 0, sizeof a_opt730);
            memset(a_opt73b, 0, sizeof a_opt73b);
            memset(a_opt73a, 0, sizeof a_opt73a);
            memset(a_optbbac, 0, sizeof a_optbbac);
            memset(a_opt739, 0, sizeof a_opt739);
            memset(a_opt731, 0, sizeof a_opt731);
            memset(a_optget, 0, sizeof a_optget);
            vol_11c408 = 0;
            opt_initialized = 1;
        } else if (!strcmp(cmd, "optexist")) {
            if (scanf("%d", &opt_exist) != 1)
                return 1;
        } else if (!strcmp(cmd, "optset")) {
            /* celdas en ORDEN DE FICHERO: 0=vol(0x11c408, int),
             * 1=0x11c418, 2=0x106749, 3=0x106746, 4=0x10e99a,
             * 5=0x10673e, 6=0x10673d, 7=0x10673c, 8=0x106730,
             * 9=0x10673b, 10=0x10673a, 11=regist(0x1066ae),
             * 12=0x11bbac, 13=0x106739, 14=0x106731. */
            int cell, v;
            if (scanf("%d %d", &cell, &v) != 2)
                return 1;
            switch (cell) {
            case 0: vol_11c408 = (int32_t)v; break;
            case 1: a_opt418[0] = (unsigned char)v; break;
            case 2: a_opt749[0] = (unsigned char)v; break;
            case 3: a_opt746[0] = (unsigned char)v; break;
            case 4: a_opte99a[0] = (unsigned char)v; break;
            case 5: a_opt73e[0] = (unsigned char)v; break;
            case 6: a_opt73d[0] = (unsigned char)v; break;
            case 7: a_opt73c[0] = (unsigned char)v; break;
            case 8: a_opt730[0] = (unsigned char)v; break;
            case 9: a_opt73b[0] = (unsigned char)v; break;
            case 10: a_opt73a[0] = (unsigned char)v; break;
            case 11: a_optget[0] = (unsigned char)v; break;
            case 12: a_optbbac[0] = (unsigned char)v; break;
            case 13: a_opt739[0] = (unsigned char)v; break;
            case 14: a_opt731[0] = (unsigned char)v; break;
            default: return 1;
            }
        } else if (!strcmp(cmd, "opt")) {
            if (!opt_initialized)
                return 1;
            save_save_option(&C);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "optload")) {
            if (!opt_initialized)
                return 1;
            save_load_option(&C);
            printf("P %d\n", C.pos);
        } else if (!strcmp(cmd, "optfile")) {
            /* copia buf -> file_blob (FILE_SaveNSData ficticio) para
             * que el siguiente optload lea lo guardado. */
            memcpy(file_blob, buf, sizeof buf);
            file_size = C.pos;
        } else if (!strcmp(cmd, "optget")) {
            int cell;
            if (scanf("%d", &cell) != 1)
                return 1;
            switch (cell) {
            case 0: printf("V %d\n", (int)vol_11c408); break;
            case 1: printf("V %d\n", a_opt418[0]); break;
            case 2: printf("V %d\n", a_opt749[0]); break;
            case 3: printf("V %d\n", a_opt746[0]); break;
            case 4: printf("V %d\n", a_opte99a[0]); break;
            case 5: printf("V %d\n", a_opt73e[0]); break;
            case 6: printf("V %d\n", a_opt73d[0]); break;
            case 7: printf("V %d\n", a_opt73c[0]); break;
            case 8: printf("V %d\n", a_opt730[0]); break;
            case 9: printf("V %d\n", a_opt73b[0]); break;
            case 10: printf("V %d\n", a_opt73a[0]); break;
            case 11: printf("V %d\n", a_optget[0]); break;
            case 12: printf("V %d\n", a_optbbac[0]); break;
            case 13: printf("V %d\n", a_opt739[0]); break;
            case 14: printf("V %d\n", a_opt731[0]); break;
            default: return 1;
            }
        } else if (!strcmp(cmd, "optdump")) {
            int i, n;
            if (scanf("%d", &n) != 1)
                return 1;
            printf("D ");
            for (i = 0; i < n; i++)
                printf("%02x", buf[i]);
            printf("\n");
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
        } else {
            return 1;
        }
    }
    return 0;
}
