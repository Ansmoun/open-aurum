#include "paperdoll.h"
#include "tables.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static int s8(int v) { return (int8_t)v; }

static const char *SLOT_NAMES[NUM_SLOTS] = {
    "helmet", "head", "body", "sword", "shield",
    "armor", "righthand", "lefthand", "boots", "etclayer"
};

/* Orden de slots en el record SetName de 11 B (drawUnit @0x6c83c). */
static const int SLOT_ORDER[NUM_SLOTS] = {
    SLOT_HELMET, SLOT_HEAD, SLOT_BODY, SLOT_SWORD, SLOT_SHIELD,
    SLOT_ARMOR, SLOT_RIGHTHAND, SLOT_LEFTHAND, SLOT_BOOTS, SLOT_ETCLAYER
};

/* Anclas (pares dx,dy) dentro del record de 19 B del body (drawNormalSizeUnit). */
static const int BODY_ANCHOR[NUM_SLOTS][2] = {
    [SLOT_HEAD]     = {2, 3},
    [SLOT_SWORD]    = {4, 5},
    [SLOT_SHIELD]   = {6, 7},
    [SLOT_ARMOR]    = {8, 9},
    [SLOT_RIGHTHAND]= {10, 11},
    [SLOT_LEFTHAND] = {12, 13},
    [SLOT_BOOTS]    = {14, 15},
    [SLOT_ETCLAYER] = {16, 17},
};

/* Grupos por stage del zorder (drawNormalSizeUnit @0x54d50). */
static const int ZORDER_GROUPS[4][4] = {
    {SLOT_HEAD, SLOT_HELMET, -1, -1},
    {SLOT_BODY, SLOT_BOOTS, SLOT_ETCLAYER, SLOT_ARMOR},
    {SLOT_RIGHTHAND, SLOT_SWORD, -1, -1},
    {SLOT_LEFTHAND, SLOT_SHIELD, -1, -1},
};
static const int ZGROUP_SLOTS[4] = {2, 4, 2, 2};

static const unsigned char *realcount_of(int slot)
{
    switch (slot) {
    case SLOT_HELMET:    return helmet_realcount;
    case SLOT_HEAD:      return head_realcount;
    case SLOT_BODY:      return body_realcount;
    case SLOT_SWORD:     return sword_realcount;
    case SLOT_SHIELD:    return shield_realcount;
    case SLOT_ARMOR:     return armor_realcount;
    case SLOT_RIGHTHAND: return righthand_realcount;
    case SLOT_LEFTHAND:  return lefthand_realcount;
    case SLOT_BOOTS:     return boots_realcount;
    case SLOT_ETCLAYER:  return etclayer_realcount;
    }
    return NULL;
}

static int slot_sprite_idx(int slot, const uint8_t *rec, int bpf)
{
    if (slot == SLOT_BODY) return bpf >= 19 ? rec[18] : 0;
    if (slot == SLOT_HEAD) return bpf >= 5 ? rec[4] : 0;
    return rec[2];
}

/* Convencion de IMAGENES: lefthand id<14 -> righthandImage;
 * etclayer id<14 -> bootsImage (checkAndCreateEtclayer @0x54874). */
static const char *image_slot_name(int slot, int img_id)
{
    if (slot == SLOT_LEFTHAND && img_id < 14) return "righthand";
    if (slot == SLOT_ETCLAYER && img_id < 14) return "boots";
    return SLOT_NAMES[slot];
}

Paperdoll *paperdoll_load(const char *assets_root, const int part_id[NUM_SLOTS], int entry)
{
    Paperdoll *p = calloc(1, sizeof(Paperdoll));
    p->entry = entry;
    char path[512];

    snprintf(path, sizeof path, "%s/specialSave/setNameDefine.dat", assets_root);
    p->setname = define_load(path);
    snprintf(path, sizeof path, "%s/specialSave/animDataDefine.dat", assets_root);
    p->anim = animdata_load(path);
    if (!p->setname || !p->anim) { paperdoll_free(p); return NULL; }

    for (int s = 0; s < NUM_SLOTS; s++) {
        p->part_id[s] = part_id[s];
        int id = part_id[s];
        if (id < 0) continue;

        snprintf(path, sizeof path, "%s/specialSave/%sDefineData.dat", assets_root, SLOT_NAMES[s]);
        p->defines[s] = define_load(path);
        if (!p->defines[s] || id >= p->defines[s]->count) continue;

        const char *isn = image_slot_name(s, id);
        char dat_path[512], png_path[512];
        snprintf(dat_path, sizeof dat_path, "%s/%sData/%sData_%d.dat", assets_root, isn, isn, id);
        snprintf(png_path, sizeof png_path, "%s/%sImage/%sImage_%d.png", assets_root, isn, isn, id);
        p->atlases[s] = atlas_load(dat_path, png_path);   /* NULL = imagen no carga -> slot oculto */
        p->atlas_id[s] = id;
    }
    return p;
}

void paperdoll_free(Paperdoll *p)
{
    if (!p) return;
    define_free(p->setname);
    animdata_free(p->anim);
    for (int s = 0; s < NUM_SLOTS; s++) {
        define_free(p->defines[s]);
        atlas_free(p->atlases[s]);
    }
    free(p);
}

/* getSetNameDefineIdx @0x6c258: estado -> bloque base (idle 0, walk 4,
 * attack 8, muerte 12; + dir). El estado 4 NO es 4*4=16. */
static int state_base_block(int state)
{
    switch (state) {
    case 0: return 0;
    case 1: return 4;
    case 2: return 8;
    case 4: return 12;
    }
    return -1;
}

int paperdoll_block_frames(const Paperdoll *p, int state, int dir)
{
    int base = state_base_block(state);
    if (base < 0) return 0;
    int block = base + dir;
    if (block >= anim_nblocks(p->anim, p->entry)) return 0;
    return anim_block_len(p->anim, p->entry, block);
}

int paperdoll_draw_frame(const Paperdoll *p, int state, int dir, int frame,
                         Canvas *canvas, int ox, int oy)
{
    int base = state_base_block(state);
    if (base < 0) return -1;
    int block = base + dir;
    if (block >= anim_nblocks(p->anim, p->entry)) return -1;
    int blen = anim_block_len(p->anim, p->entry, block);
    if (blen <= 0) return -1;
    int rec_idx = anim_block(p->anim, p->entry, block)[frame % blen];
    if (rec_idx >= p->setname->n[p->entry]) return -1;
    const uint8_t *rec = p->setname->data[p->entry] + (size_t)rec_idx * 11;

    int zconfig = rec[10];
    int poses[NUM_SLOTS];
    for (int s = 0; s < NUM_SLOTS; s++) poses[SLOT_ORDER[s]] = rec[s];

    int bframe = poses[SLOT_BODY];
    int brc = body_realcount[p->part_id[SLOT_BODY]];
    if (bframe < 0 || bframe >= brc) return -1;
    const Define *bdef = p->defines[SLOT_BODY];
    if (!bdef || p->part_id[SLOT_BODY] >= bdef->count) return -1;
    const uint8_t *brec = bdef->data[p->part_id[SLOT_BODY]] + (size_t)bframe * bdef->mult;

    int drawn = 0;
    for (int stage = 0; stage < 4; stage++) {
        int group = s8(zorder_table[zconfig * 4 + stage]);
        if (group > 3) continue;
        for (int gi = 0; gi < ZGROUP_SLOTS[group]; gi++) {
            int slot = ZORDER_GROUPS[group][gi];
            int f = poses[slot];
            int img_id = p->part_id[slot];
            const unsigned char *rc = realcount_of(slot);
            if (img_id < 0 || img_id >= 256 || f < 0 || f >= rc[img_id]) continue;
            const Define *def = p->defines[slot];
            if (!def || img_id >= def->count) continue;
            const Atlas *atl = p->atlases[slot];
            if (!atl) continue;
            const uint8_t *frec = def->data[img_id] + (size_t)f * def->mult;
            int sidx = slot_sprite_idx(slot, frec, def->mult);
            int sw, sh;
            uint8_t *spr = atlas_sprite(atl, sidx, &sw, &sh);
            if (!spr) continue;

            int x, y;
            if (slot == SLOT_BODY) {
                x = s8(brec[0]); y = s8(brec[1]);
            } else if (slot == SLOT_HEAD) {
                x = s8(brec[2]) + s8(frec[0]);
                y = s8(brec[3]) + s8(frec[1]);
            } else if (slot == SLOT_HELMET) {
                int hf = poses[SLOT_HEAD];
                const uint8_t *hrec = p->defines[SLOT_HEAD]->data[p->part_id[SLOT_HEAD]]
                                        + (size_t)hf * p->defines[SLOT_HEAD]->mult;
                x = s8(brec[2]) + s8(frec[0]) + s8(hrec[2]);
                y = s8(brec[3]) + s8(frec[1]) + s8(hrec[3]);
            } else {
                int ax = BODY_ANCHOR[slot][0], ay = BODY_ANCHOR[slot][1];
                x = s8(brec[ax]) + s8(frec[0]);
                y = s8(brec[ay]) + s8(frec[1]);
            }
#ifdef PPD_DEBUG
            fprintf(stderr, "slot=%s sidx=%d pos=(%d,%d) size=(%d,%d)\n",
                    SLOT_NAMES[slot], sidx, ox + x, oy + y, sw, sh);
#endif
            canvas_blit(canvas, spr, sw, sh, ox + x, oy + y);
            free(spr);
            drawn++;
        }
    }
    return drawn;
}
