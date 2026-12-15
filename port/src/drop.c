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
