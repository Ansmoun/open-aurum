#include "drop.h"
#include "item.h"
#include "gamedata.h"

#include <string.h>

DropRecord drop_array[DROP_ARRAY_SLOTS];   /* 0x1101e4 (.bss) */
unsigned char drop_flag_any;               /* 0x10fedf (.bss) */

int (*drop_hook_set_for_equip)(void *map, int id, int a2, int a3,
                               int a4, int a5, int a6, int a7);
int (*drop_hook_create_particle)(int px, int py, int a2, int a3, int a4);

static unsigned int load16(const unsigned char *p)
{
    return (unsigned)p[0] | ((unsigned)p[1] << 8);
}

static unsigned int load32(const unsigned char *p)
{
    return (unsigned)p[0] | ((unsigned)p[1] << 8) |
           ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
}

static void store32(unsigned char *p, unsigned int v)
{
    p[0] = (unsigned char)v;
    p[1] = (unsigned char)(v >> 8);
    p[2] = (unsigned char)(v >> 16);
    p[3] = (unsigned char)(v >> 24);
}

/* Lecturas con offset negativo: id = -2 en el camino del drop array hace
 * que el asm lea bytes reales del ELF en ITEM_DATA[-17] @0xeeadf y
 * ITEM_OPTION_DATA[-0x2e] @0xe7b94 (0x4e77c..84 y 0x4e78a..94). Los
 * ITEM_*_PRE de gamedata.h replican esos 32 bytes previos. */
static unsigned char item_data_at(int off)
{
    if (off >= 0)
        return ITEM_DATA[off];
    if (off < -32)
        off = -32;
    return ITEM_DATA_PRE[32 + off];
}

static unsigned short item_option_at(int off)
{
    const unsigned char *p;
    if (off >= 0)
        return (unsigned short)load16(&ITEM_OPTION_DATA[off]);
    if (off < -48)
        off = -48;
    p = &ITEM_OPTION_DATA_PRE[48 + off];
    return (unsigned short)load16(p);
}

/* cOtP @0x60d04: muls r0,#0x12; adds r0,#9; lsls/asrs #0x10 */
int drop_c_otp(int v)
{
    return (int)(short)(v * 18 + 9);
}

/* cPtO @0x60d10: movs r1,#0x12; blx __aeabi_uidiv (SIN signo);
 * lsls/asrs #0x10 */
int drop_c_pto(unsigned int v)
{
    unsigned int q = v / 18u;
    return (int)(short)q;
}

/* checkDropObjOk @0x4e078 (Thumb, capstone 0x4e078..0x4e0e4) */
int drop_check_obj_ok(const unsigned char *map, int self_idx, int tx, int ty)
{
    int w, h, i;

    if (ty < 0)
        return 0;
    if (tx < 0)
        return 0;
    w = (signed char)map[0x5155];
    if (tx >= w)
        return 0;
    h = (signed char)map[0x5156];
    if (ty >= h)
        return 0;
    if ((signed char)map[tx * 0x33 + ty + 0xd] != 0)
        return 0;
    for (i = 0; i < DROP_ARRAY_SLOTS; i++) {
        const unsigned char *rec = (const unsigned char *)&drop_array[i];
        short id = (short)load16(rec);
        if (id == -1)
            continue;
        if (i == self_idx)
            continue;
        if (drop_c_pto(load32(rec + 4)) == tx &&
            drop_c_pto(load32(rec + 8)) == ty)
            return 0;
    }
    return 1;
}

/* dropValidCheck @0x4e0f4 (Thumb, capstone 0x4e0f4..0x4e27c) */
int drop_valid_check(void *owner, int slot)
{
    unsigned char *rec = (unsigned char *)&drop_array[slot];
    int tx = drop_c_pto(load32(rec + 4));
    int ty = drop_c_pto(load32(rec + 8));
    short id = (short)load16(rec);
    int r, x, y;

    if (!drop_check_obj_ok(owner, slot, tx, ty)) {
        int found = 0;
        for (r = 1; r <= 4 && !found; r++) {
            int xl = tx - r, xr = tx + r, yl = ty - r, yr = ty + r;
            for (x = xl; x <= xr; x++) {
                if (drop_check_obj_ok(owner, slot, x, yl)) {
                    store32(rec + 4, (unsigned)drop_c_otp(x));
                    store32(rec + 8, (unsigned)drop_c_otp(yl));
                    found = 1;
                    break;
                }
            }
            if (found)
                break;
            for (y = yl; y <= yr; y++) {
                if (drop_check_obj_ok(owner, slot, xl, y)) {
                    store32(rec + 4, (unsigned)drop_c_otp(xl));
                    store32(rec + 8, (unsigned)drop_c_otp(y));
                    found = 1;
                    break;
                }
            }
            if (found)
                break;
            for (x = xl; x <= xr; x++) {
                if (drop_check_obj_ok(owner, slot, x, yr)) {
                    store32(rec + 4, (unsigned)drop_c_otp(x));
                    store32(rec + 8, (unsigned)drop_c_otp(yr));
                    found = 1;
                    break;
                }
            }
            if (found)
                break;
            for (y = yl; y <= yr; y++) {
                if (drop_check_obj_ok(owner, slot, xr, y)) {
                    store32(rec + 4, (unsigned)drop_c_otp(xr));
                    store32(rec + 8, (unsigned)drop_c_otp(y));
                    found = 1;
                    break;
                }
            }
        }
        if (!found)
            return 0;
    }
    if (id < 0)
        return 1;
    if (!item_check_equip((unsigned char)ITEM_DATA[id * 9]))
        return 1;
    {
        int sub = ITEM_DATA[id * 9 + 1];
        int kind;
        if (sub == 3)
            kind = 2;
        else if (sub == 4)
            kind = 1;
        else
            return 1;
        if (drop_hook_create_particle)
            drop_array[slot].particle =
                (short)drop_hook_create_particle(
                    (int)load32(rec + 4), (int)load32(rec + 8) - 0x12,
                    1, kind, 1);
    }
    return 1;
}

/* clearDropItem @0x4e038 (Thumb, capstone 0x4e038..0x4e068;
 * contract_combate §16.4): 15 records de drop_array (stride 0x54,
 * cota 0x4ec): id = -1 (strh @0x4e04a, ANTES del test); si +0x1c >= 0
 * (@0x4e04c) -> freeParticleObjectUsingIndex @0x67c10 + +0x1c = -1
 * (@0x4e054); dropItemCheckFlag (0x10fedf) = 0 (@0x4e066). El port no
 * tiene subsistema de particulas (drop_hook_create_particle es el unico
 * productor de +0x1c y nadie lo libera): el free es no-op, el -1 si. */
void drop_clear_all(void)
{
    int i;

    for (i = 0; i < DROP_ARRAY_SLOTS; i++) {
        int particle = drop_array[i].particle;
        drop_array[i].id = -1;
        if (particle >= 0)
            drop_array[i].particle = -1;
    }
    drop_flag_any = 0;
}

/* setDropItem @0x4e6ec (Thumb, capstone 0x4e6ec..0x4e7d8) */
void drop_set_item(void *owner, int id, int px, int py, int count)
{
    int i;

    if (id == -1)
        return;
    if (id >= 0 && item_check_equip((unsigned char)ITEM_DATA[id * 9])) {
        if (drop_hook_set_for_equip)
            drop_hook_set_for_equip(owner, id, -1, -1, -1, px, py, 1);
        return;
    }
    for (i = 0; i < DROP_ARRAY_SLOTS; i++) {
        DropRecord *rec = &drop_array[i];
        if (rec->id != -1)
            continue;
        rec->id = (short)id;
        rec->px = (unsigned int)drop_c_otp(drop_c_pto((unsigned int)px));
        rec->py = (unsigned int)drop_c_otp(drop_c_pto((unsigned int)py));
        rec->f18 = 0xf0u;
        rec->f14 = 0x19u;
        rec->count = (unsigned int)(short)count;
        rec->f10 = item_data_at(id * 9 + 1);
        rec->f20 = item_option_at(id * 0x1a + 6);
        if (id != -2)
            memcpy(rec->name, ITEM_NAME[id], strlen(ITEM_NAME[id]) + 1);
        drop_valid_check(owner, i);
        drop_flag_any = 1;
        return;
    }
}

/* --- getAutoLootState 0x4ee08 + handleRemoveDropItem 0x4ee18 (u290) ---
 * Verificado insn a insn con capstone (u290); contrato §16.2/§16.3 con
 * correcciones de u290: el modulo es (timer TRAS decremento) % 0x14 y
 * en el tick de pickup (mod == 0) el chequeo timer < 0 se salta (ambas
 * ramas van al siguiente record), el retorno de createParticleObject
 * se ignora y el hook de getDropItem se invoca como getDropItem(rec, 1)
 * (r2 = 1 sobrante del cmp; r3 basura del idivmod, getDropItem solo
 * lee record y arg2 segun §16.1).
 */

unsigned char drop_auto_loot;              /* 0x1101e1 (.bss, GOT 0x79af4) */

int (*drop_hook_get_item)(DropRecord *rec, int a2);        /* 0x4e7f8 */
void (*drop_hook_free_particle)(int idx);                  /* 0x67c10 */

/* getAutoLootState @0x4ee08: (u8)m_bAutoLoot 0x1101e1. */
int drop_get_auto_loot(void)
{
    return drop_auto_loot;
}

/* handleRemoveDropItem @0x4ee18: tick de los drops en el suelo.
 * getAutoLootState se lee PRIMERO (0x4ee1c), antes del gate del flag
 * (0x4ee2c). dropItemCheckFlag (drop_flag_any 0x10fedf) = 0, luego = 1
 * por cada record con id != -1 (0x4ee4e). Timer +0x18-- (0x4ee52..54).
 * autoLoot && (timer tras decremento) % 0x14 == 0 (0x4ee5a..66 via
 * __aeabi_idivmod 0x6ea94): getDropItem(rec, 1) (0x4e7f8) y si ret != 0
 * createParticleObject(px, py - 0x12, 1, 1, 0) (0x67b50, retorno
 * ignorado) — en ese tick NO se ejecuta el chequeo timer < 0 (ambas
 * ramas saltan al siguiente record @0x4eea6). Si no: timer < 0 →
 * id = -1 (strh @0x4ee98) y si +0x1c >= 0 → freeParticleObjectUsingIndex
 * (0x67c10) y +0x1c = -1 (0x4eea0..a4). */
void drop_handle_remove(void)
{
    int auto_loot = drop_get_auto_loot();
    int i;

    if (drop_flag_any == 0)
        return;
    drop_flag_any = 0;
    for (i = 0; i < DROP_ARRAY_SLOTS; i++) {
        DropRecord *rec = &drop_array[i];
        int timer;

        if (rec->id == -1)
            continue;
        drop_flag_any = 1;
        timer = (int)rec->f18 - 1;
        rec->f18 = (unsigned int)timer;
        if (auto_loot != 0 && timer % 0x14 == 0) {
            int ret = 0;

            if (drop_hook_get_item)
                ret = drop_hook_get_item(rec, 1);
            if (ret != 0 && drop_hook_create_particle)
                drop_hook_create_particle((int)rec->px,
                                          (int)rec->py - 0x12, 1, 1, 0);
            continue;
        }
        if (timer < 0) {
            rec->id = -1;
            if (rec->particle >= 0) {
                if (drop_hook_free_particle)
                    drop_hook_free_particle(rec->particle);
                rec->particle = -1;
            }
        }
    }
}

/* --- getDropItem 0x4e7f8 (u291) --- */

#include "inventory.h"

#include <stdio.h>

/* getDropItem @0x4e7f8: recoge un drop del suelo. Insns verificadas
 * u290/u291. dinero (id -2): cant = (s16)rec[+0xc]; maptype =
 * (s16)MAP_DATA[mapId*0x24] (0x4e82a..34); == 1 -> bladeMoney += cant
 * (0x4e83e..44); si no -> myMoney += cant (0x4e84c..50) + aviso:
 * getLocalizedString(*(0x79594) = 0xb879c) (bl 0x1cc74 @0x4e856),
 * sprintf(name_buf 0x7922c, fmt rodata 0x75b44, cant, str) (blx
 * 0x1ad34 @0x4e868) y settingDisplayTxt(name_buf, 0xb3b3c4) (bl
 * 0x48ff8 @0x4e870). GEM (id 0x311): si myGEM > 0x3e7 salta al tail
 * SIN dar gema (CORRECCION u291; 0x4e880); si no: setSimpleInfo
 * (KEY_STR_2044 0x7716f, bl 0x4bf24 @0x4e886), myGEM++ (0x4e88a..8e),
 * saveGemData (bl 0x4cf0c @0x4e890). Item: ret =
 * putItemToInven(id, 1, (s8)rec[+0x10]) (bl 0x65178 @0x4e89c;
 * CORRECCION u291: primer arg = id); ret 3/4 (0x4e8a0..a6): si arg2
 * != 0 y rec[+0x18] % 0xdc != 0 -> return 0 sin aviso (0x4e8ae..b8 /
 * 0x4e8c2..cc); si no -> settingDisplayTxt(0xb877c / 0xb875c,
 * 0xff0000) (0x4e8d0..d6) y return 0. Otro ret: color =
 * getItemStrColor((s8)rec[+0x10]) (bl 0x29b40 @0x4e8e0), 0xbdb6ce ->
 * 0xb3b3c4 (0x4e8e8..ec); settingDisplayTxt(rec+0x22, color)
 * (0x4e8f6); getWeaponItemType(id) (bl 0x63894 @0x4e8fe): == -1 ->
 * tail sin copia (0x4e902..04); si no: dst = *(0x792e8) +
 * 0x6a*((s8)**(0x792e4) - 1) (0x4e906..26), setItemLevel(dst, id,
 * (s8)rec[+0x10], (s16)rec[+0x20]) (bl 0x63bb0 @0x4e92e),
 * strncpy(dst+0x2a, rec+0x22, 0x32) (blx 0x1acbc @0x4e946),
 * *(dst+0x5b) = 0 (0x4e94a..4e). Tail (0x4e950): rec[0] = -1 (strh
 * @0x4e956); si rec[+0x1c] >= 0 -> freeParticleObjectUsingIndex (bl
 * 0x67c10 @0x4e95e) y rec[+0x1c] = -1 (0x4e962); return 1. */
int drop_get_item(DropRecord *rec, int arg2, DropGetEnv *env)
{
    int id;
    int picked = 0;

    if (!rec || !env)
        return 0;
    id = (int)rec->id;
    if (id == -1)
        return 0;
    if (id == -2) {
        int cant = (int)(short)rec->count;
        int maptype = 0;

        if (env->cur_map_id && env->map_data)
            maptype = (int)*(const short *)(env->map_data +
                                            (int)*env->cur_map_id * 0x24);
        if (maptype == 1) {
            env->blade_money += cant;
        } else {
            const char *ls = env->loc_str ?
                env->loc_str(env->key_str_1958) : "";

            env->my_money += cant;
            if (env->name_buf && env->money_fmt)
                sprintf(env->name_buf, env->money_fmt(), cant, ls);
            if (env->display_txt)
                env->display_txt(env->name_buf, 0xb3b3c4);
        }
        picked = 1;
    } else if (id == 0x311) {
        if (env->my_gem <= 0x3e7) {
            if (env->set_simple_info)
                env->set_simple_info(env->key_str_2044);
            env->my_gem += 1;
            if (env->save_gem_data)
                env->save_gem_data();
        }
        picked = 1;
    } else {
        int sub = (int)(signed char)rec->f10;
        int ret = inven_put_item(id, 1, sub);

        if (ret == 3 || ret == 4) {
            if (arg2 != 0 && (int)rec->f18 % 0xdc != 0)
                return 0;
            if (env->display_txt)
                env->display_txt(ret == 3 ? env->sysmsg_full :
                                 env->sysmsg_error, 0xff0000);
            return 0;
        } else {
            int color = env->get_item_str_color ?
                env->get_item_str_color(sub) : 0;

            if (color == 0xbdb6ce)
                color = 0xb3b3c4;
            if (env->display_txt)
                env->display_txt((const char *)rec->name, color);
            if (item_get_weapon_type(id) != -1 &&
                env->inven_cnt_p0 && env->inven_page0) {
                int cnt = (int)(signed char)*env->inven_cnt_p0;
                unsigned char *dst = env->inven_page0 +
                    (cnt - 1) * INVEN_RECORD_STRIDE;

                if (env->set_item_level)
                    env->set_item_level(dst, id, sub, (int)rec->f20);
                strncpy((char *)dst + 0x2a, (const char *)rec->name,
                        0x32);
                *(dst + 0x5b) = 0;
            }
            picked = 1;
        }
    }
    rec->id = -1;
    if (rec->particle >= 0) {
        if (env->free_particle)
            env->free_particle(rec->particle);
        rec->particle = -1;
    }
    return picked;
}

/* setAutoLootState @0x4edcc (contract_unidades §1, u534): verificado
 * insn a insn contra tools/fase0_dis.py 0x4edcc 0x4edd6. */
void drop_set_auto_loot_state(int v)
{
    drop_auto_loot = (unsigned char)v;              /* strb @0x4edd2 */
}

/* initDropItem @0x4eddc (contract_unidades §1, u534): verificado insn
 * a insn contra tools/fase0_dis.py 0x4eddc 0x4ee00. */
void drop_init_drop_item(void)
{
    int i;

    for (i = 0; i < 0x4ec; i += 0x54) {             /* 0x4edec-f6 */
        unsigned char *rec = (unsigned char *)drop_array + i;

        *(short *)rec = -1;                         /* strh @0x4edf0 */
        *(int *)(rec + 0x1c) = -1;                  /* str @0x4edf2 */
    }
    drop_set_auto_loot_state(0);                    /* bl 0x4edcc @0x4edfa */
}

/* drawDropItem @0x4eb48 (u538; contract_unidades §7 con correcciones
 * anotadas in situ — ver cabecera en drop.h). */
void drop_draw_item(unsigned char *hero, const DropDrawEnv *env)
{
    DropRecord *rec = drop_array;
    unsigned int off;
    int i;

    for (i = 0, off = 0; off < 0x4ec; i++, off += 0x54, rec++) {
        short id = (short)rec->id;
        int sx, sy, len;

        if (id == -1)
            continue;
        if ((int)rec->f18 <= 0x13 && !(*env->game_counter & 1u))
            continue;
        sx = (int)rec->px - (int)*(const short *)(env->field_map + 0x519e);
        sy = (int)rec->py - (int)*(const short *)(env->field_map + 0x51a0);
        if (id == -2) {
            sprintf(env->tmp_buffer, env->gold_fmt, rec->count,
                    env->loc_str(env->key_str_190));
            len = env->get_image_string_length(env->tmp_buffer);
            env->grp_draw_image(env->item_shadow, sx, sy - 2, 4, 0);
            env->grp_draw_subimage(sx - 8, sy - 0xf, 0x10, 0xf,
                                   env->game_playing_img[0xe4 / 4], 0,
                                   0, 0, 0);
            if (env->within_range(
                    (int)*(const short *)(hero + 0x92),
                    (int)*(const short *)(hero + 0x94),
                    (int)rec->px, (int)rec->py) <= 0x384) {
                env->grp_set_color(0);
                env->grp_set_alpha(0x64);
                env->grp_fill_box(sx + ((int)id - (len >> 1)), sy,
                                  len + 4, 0x10, 0, 0);
                env->grp_set_color(0xf7f1ed);
                env->gl_draw_string(env->tmp_buffer, sx, sy + 2, 1);
            }
        } else {
            len = env->get_image_string_length(rec->name);
            env->grp_draw_image(env->item_shadow, sx, sy - 2, 4, 0);
            if (id == 0x311) {
                env->grp_draw_image(env->game_playing_img[0x114 / 4],
                                    sx, sy, 4, 0);
            } else {
                void *icon = env->item_icon_img[
                    (signed char)env->item_data[(int)id * 9 + 8]];
                int sub_y =
                    (signed char)env->item_data[(int)id * 9 + 3] * 0x12;
                env->grp_draw_subimage(sx - 9, sy - 0x12, 0x12, 0x12,
                                       icon, sub_y, 0, 0, 0);
            }
            if (env->within_range(
                    (int)*(const short *)(hero + 0x92),
                    (int)*(const short *)(hero + 0x94),
                    (int)rec->px, (int)rec->py) <= 0x384) {
                env->grp_set_color(0);
                env->grp_set_alpha(0x64);
                env->grp_fill_box(sx - (len >> 1) - 2, sy, len + 4,
                                  0x10, 0, 0);
                env->grp_set_color(
                    env->get_item_str_color((signed char)rec->f10));
                env->gl_draw_string(rec->name, sx, sy + 2, 1);
            }
        }
        {
            int t = (int)rec->f14;
            int t2 = t - 1;
            rec->f14 = (unsigned int)t2;
            if (t2 < 0) {
                rec->f14 = 0x19;
            } else if (t2 <= 2) {
                env->grp_draw_image(env->game_playing_img[0xa - t],
                                    sx, sy, 4, 1);
            }
        }
    }
}

/* --- handleLootDropItem @0x4e9b0 (u555; contract_combate §17.1) ---
 * Verificado insn a insn con capstone (0x4e9b0..0x4ea0a, pool
 * 0x4ea0c..0x4ea17): push {r0,r1,r2,r4-r7,lr} (x=[sp], y=[sp,#4]);
 * r4 = *(GOT 0x79ab4) = stDropItem 0x1101e4 (lit 0x2b0f8 @0x4ea0c);
 * loop r5 = 0x54*i hasta 0x4ec (lit crudo @0x4ea14): r2 = [rec,#4]
 * (px), r3 = [rec,#8] (py), bl withinRange 0x47ad8 @0x4e9cc con
 * (r0,r1) = (x, y) del caller; 0xe1<<2 = 0x384 @0x4e9d0-2; dentro ->
 * r0 = i*0x54 + base, r1 = 0, bl getDropItem 0x4e7f8 @0x4e9e0; ret
 * != 0 -> r7 = 1 y (u8)*(GOT 0x79a54 -> 0x7d02a) currentComboType >
 * 0x7f (cmp bls @0x4e9f2-f4) -> play(0x1e, 0) bl 0x58a20 @0x4e9fa.
 * Retorna r7. ERRATA del contrato §17: el slot de currentComboType es
 * 0x79a54 (word = 0x7d02a), no 0x79a56. */
int drop_loot_at(int x, int y, DropLootEnv *env)
{
    int i, found = 0;

    for (i = 0; i < DROP_ARRAY_SLOTS; i++) {        /* 0x4e9c2-0x4ea06 */
        DropRecord *rec = &drop_array[i];
        int d, ret;

        d = env->within_range(x, y, (int)rec->px, (int)rec->py);
        env->last_wr_x1 = x;                        /* registro golden */
        env->last_wr_y1 = y;
        env->last_wr_x2 = (int)rec->px;
        env->last_wr_y2 = (int)rec->py;
        env->last_wr_r = d;
        env->wr_count++;
        if (d > 0x384)                              /* cmp/bgt @0x4e9d4-6 */
            continue;
        ret = env->get_item(rec, 0, env->get_env);  /* bl 0x4e7f8 @0x4e9e0 */
        env->last_gi_idx = i;
        env->last_gi_ret = ret;
        env->gi_count++;
        if (ret == 0)                               /* cmp/beq @0x4e9e4-6 */
            continue;
        found = 1;                                  /* movs r7,#1 @0x4e9ea */
        if (*env->combo_type > 0x7f) {              /* ldrb/cmp/bls */
            env->play(0x1e, 0);                     /* bl 0x58a20 @0x4e9fa */
            env->last_play_id = 0x1e;
            env->last_play_flag = 0;
            env->play_count++;
        }
    }
    return found;                                   /* adds r0,r7,#0 */
}
