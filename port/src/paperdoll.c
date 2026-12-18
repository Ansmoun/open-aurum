#include "paperdoll.h"
#include "tables.h"
#include "gamedata.h"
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

/* Convencion de IMAGENES (umbral literal en cada checkAndCreate*):
 * shield   id<0x21 -> swordImage     (checkAndCreateShield   @0x53d94; shieldImage solo 33..46)
 * lefthand id<0x0e -> righthandImage (checkAndCreateLefthand @0x544b8)
 * etclayer id<0x0e -> bootsImage     (checkAndCreateEtclayer @0x54874) */
static const char *image_slot_name(int slot, int img_id)
{
    if (slot == SLOT_SHIELD && img_id < 33) return "sword";
    if (slot == SLOT_LEFTHAND && img_id < 14) return "righthand";
    if (slot == SLOT_ETCLAYER && img_id < 14) return "boots";
    return SLOT_NAMES[slot];
}

/* Tablas de pares (fileId, variante) extraidas del ELF (extract_tables.py).
 * u8 slots: stride 2; body: u16 stride 4. */
static const void *pairs_of(int slot, int *count, int *u16mode)
{
    switch (slot) {
    case SLOT_HELMET:    *count = 40;  *u16mode = 0; return helmet_pairs;
    case SLOT_HEAD:      *count = 55;  *u16mode = 0; return head_pairs;
    case SLOT_BODY:      *count = 172; *u16mode = 1; return body_pairs;
    case SLOT_SWORD:     *count = 61;  *u16mode = 0; return sword_pairs;
    case SLOT_SHIELD:    *count = 47;  *u16mode = 0; return shield_pairs;
    case SLOT_ARMOR:     *count = 83;  *u16mode = 0; return armor_pairs;
    case SLOT_RIGHTHAND: *count = 63;  *u16mode = 0; return righthand_pairs;
    case SLOT_LEFTHAND:  *count = 48;  *u16mode = 0; return lefthand_pairs;
    case SLOT_BOOTS:     *count = 46;  *u16mode = 0; return boots_pairs;
    case SLOT_ETCLAYER:  *count = 44;  *u16mode = 0; return etclayer_pairs;
    }
    *count = 0; *u16mode = 0;
    return NULL;
}

/* Traje -> (fileId, variante). Fuera de tabla: (traje, -1). */
static void pair_lookup(int slot, int costume, int *file_id, int *variant)
{
    int count, u16mode;
    const void *t = pairs_of(slot, &count, &u16mode);
    if (!t || costume < 0 || costume >= count) {
        *file_id = costume;
        *variant = -1;
        return;
    }
    if (u16mode) {
        const unsigned short (*p)[2] = t;
        *file_id = p[costume][0];
        *variant = (int16_t)p[costume][1];
    } else {
        const unsigned char (*p)[2] = t;
        *file_id = p[costume][0];
        *variant = (int8_t)p[costume][1];
    }
}

/* file id del atlas de la espada (swordImage_N / swordData_N, estela del
 * arma via loadMySword @0x69074 -> checkAndCreateSword @0x53b78). */
int paperdoll_sword_file_id(int sword_id)
{
    int fid, variant;
    pair_lookup(SLOT_SWORD, sword_id, &fid, &variant);
    return fid;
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
        if (id < 0) { p->file_id[s] = -1; p->variant[s] = -1; continue; }

        pair_lookup(s, id, &p->file_id[s], &p->variant[s]);
        int fid = p->file_id[s];

        snprintf(path, sizeof path, "%s/specialSave/%sDefineData.dat", assets_root, SLOT_NAMES[s]);
        p->defines[s] = define_load(path);
        if (!p->defines[s] || fid >= p->defines[s]->count) continue;

        const char *isn = image_slot_name(s, fid);
        char dat_path[512], png_path[512];
        snprintf(dat_path, sizeof dat_path, "%s/%sData/%sData_%d.dat", assets_root, isn, isn, fid);
        snprintf(png_path, sizeof png_path, "%s/%sImage/%sImage_%d.png", assets_root, isn, isn, fid);
        p->atlases[s] = atlas_load_variant(dat_path, png_path, p->variant[s]);   /* NULL = imagen no carga -> slot oculto */
        p->atlas_id[s] = fid;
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

/* getMiniDirectionOld @0x70d20: uVar2 = dir - 2 (u8); si < 5 toma la tabla
 * [1,2,2,2,3] @ELF 0x778f4 (pool 0x70d38 = 0x16bc2 + 0x70d32 = 0x878f4 Ghidra);
 * si no, 0. Resultado: dirs {0,1,7} -> 0, {2} -> 1, {3,4,5} -> 2, {6} -> 3.
 * La ruta de unidades jamas llama a GRP_SetFlipType: no hay espejado. */
static const unsigned char MINI_DIR_TABLE[5] = {1, 2, 2, 2, 3};

int paperdoll_mini_dir(int unit_dir)
{
    unsigned int d = (unsigned int)(unit_dir - 2) & 0xffu;
    return (d < 5) ? MINI_DIR_TABLE[d] : 0;
}

/* getSetNameDefineIdx @0x6c258: el bloque SIEMPRE se resuelve con la cadena
 * de fallbacks (paperdoll_state_block_full); los archetypes 6/12 (Simurg,
 * Enoshu) tienen bloques attack/death vacios y el binario los redirige.
 * Sin esta resolucion las unidades desaparecen en gameplay. */
int paperdoll_block_frames(const Paperdoll *p, int state, int dir)
{
    int block = paperdoll_state_block_full(p, state, dir, 1);
    if (block < 0 || block >= anim_nblocks(p->anim, p->entry)) return 0;
    return anim_block_len(p->anim, p->entry, block);
}

/* getArrayDataLength @0x55d30: bytes hasta el primer 0xff con tope cap;
 * devuelve cap si no hay terminador (y cap tal cual si cap <= 0, quirk
 * del while inicial del asm). Sin comprobacion de bordes: los callers
 * pasan tablas estaticas con len >= cap. */
int paperdoll_array_data_length(const unsigned char *buf, int cap)
{
    int i = 0;
    for (;;) {
        if (cap <= i)
            return cap;
        if (buf[i] == 0xff)
            break;
        i++;
    }
    return i;
}

/* calcScaledSize @0x4fa5c: floatsisf de ambos args, __mulsf3(scale, 0.1f),
 * __addsf3(+1.0f), __mulsf3(size, ...), __fixsfsi (asm ELF 0x4fa5c..0x4fa86;
 * el pdc sale garraleteado: DAT mal resuelta y sin el fixsfsi final). */
int paperdoll_calc_scaled_size(int size, int scale)
{
    float f = 1.0f + (float)scale * 0.1f;
    return (int)((float)size * f);
}

/* getSetNameDefineIdx @0x6c258, modo -1 (despachado por unit[0x96]): el
 * binario devuelve (s8)animDataDefine[set][0x388 + 0x42*block + frame]
 * (tail comun 0x5c5d8/0x5c5e0) con frame = (s16)unit[0xac] % len y
 * len = getArrayDataLength(0x45d30) de la fila del bloque (cap 0x42); el
 * port descompone en block (esta funcion) + frame en los callers. Cadena
 * de fallbacks EXACTA por estado (cada paso solo si el bloque esta vacio):
 * 0/0x2d (0x5c2e2): dir -> 0; 1/3 (0x5c35a): dir+4 -> 4 -> dir -> 0;
 * 2 (0x5c38e): dir+8 -> 8 -> dir+4 -> 4 -> dir -> 0; 4 (0x5c482): 12 -> 0;
 * 5 (0x5c568): hero (unit[0] == *(u8*)G_0x79314, 0x58d48) -> dir -> 0 con
 * frame = counter%len; no-hero -> 12+dir -> 12 -> dir -> 0 con frame
 * row[4] si counter<=1 y row[len-1] (lit 0x387 @0x5c694) si counter>1;
 * 0xb (0x5c31a/0x5c6ae): 16+dir, frame = getHeroSkillMotionAnimNumber
 * 0x58d68 (0x68d68) o 0x5c184 si el gate 0x58d48 da 0; 0xc (0x5c69c):
 * 16+dir, frame = 0x5c0bc; 0xe (0x5c4e4): 12+dir -> 0; default (0x5c6be):
 * bloque 0 FIJO sin cadena (u315: el port fundia este caso con 0/0x2d).
 * Modos arg2 0/1/2 del binario (0x5c6fe/0x5c7b2) sin portar (los callers
 * del port solo usan la semantica modo -1). Estados de skill (0xb/0xc)
 * usan los bloques 16-19. */
int paperdoll_state_block_full(const Paperdoll *p, int state, int dir, int is_hero)
{
    int nb = anim_nblocks(p->anim, p->entry);
#define BLOCK_LEN(bk) ((bk) < nb ? anim_block_len(p->anim, p->entry, (bk)) : 0)
    int b;
    switch (state) {
    case 1: case 3:
        b = dir + 4;
        if (BLOCK_LEN(b) == 0) b = 4;
        if (BLOCK_LEN(b) == 0) b = dir;
        if (BLOCK_LEN(b) == 0) b = 0;
        break;
    case 2:
        b = dir + 8;
        if (BLOCK_LEN(b) == 0) b = 8;
        if (BLOCK_LEN(b) == 0) b = dir + 4;
        if (BLOCK_LEN(b) == 0) b = 4;
        if (BLOCK_LEN(b) == 0) b = dir;
        if (BLOCK_LEN(b) == 0) b = 0;
        break;
    case 4:
        b = 12;
        if (BLOCK_LEN(b) == 0) b = 0;
        break;
    case 5:
        if (is_hero) {
            b = dir;
            if (BLOCK_LEN(b) == 0) b = 0;
        } else {
            b = dir + 12;
            if (BLOCK_LEN(b) == 0) b = 12;
            if (BLOCK_LEN(b) == 0) b = dir;
            if (BLOCK_LEN(b) == 0) b = 0;
        }
        break;
    case 0xb: case 0xc:
        b = dir + 16;
        break;
    case 0xe:
        b = dir + 12;
        if (BLOCK_LEN(b) == 0) b = 0;
        break;
    case 0: case 0x2d:
        /* casos propios del binario (0x5c2e2): bloque = dir con fallback 0. */
        b = dir;
        if (BLOCK_LEN(b) == 0) b = 0;
        break;
    default:
        /* default real del binario (0x5c6be): bloque 0 FIJO, sin cadena
         * (len = ADL(DEF[set]+0x388) y sin fallback; frame = counter%len). */
        b = 0;
        break;
    }
#undef BLOCK_LEN
    return b;
}

/* getHeroSkillMotionAnimNumber @0x68d68: unit[0x98] = skill (< 0x3f),
 * counter < 0x23 (35); frame = tabla[skill][counter]; -1 = motion terminado. */
int paperdoll_hero_skill_frame(int skill, int counter)
{
    if (skill < 0 || skill >= 0x3f || counter < 0 || counter >= 0x23) return -1;
    return hero_skill_motion[skill][counter];
}

/* Nucleo comun de drawNormalSizeUnit @0x54d50 (scaled=0) y
 * drawScalingUnit @0x554b8 (scaled=1). Con scaled, cada posicion pasa de
 * (base + off) a (base + off + (off*escala)/10): __divsi3 = division entera
 * C con trunc hacia 0. mode/escala solo se usan con scaled=1. */
static int draw_frame_core(const Paperdoll *p, int state, int dir, int frame,
                           Canvas *canvas, int ox, int oy,
                           int scaled, int mode, int scale,
                           const int *tint)
{
    int block = paperdoll_state_block_full(p, state, dir, 1);
    if (block < 0 || block >= anim_nblocks(p->anim, p->entry)) return -1;
    int blen = anim_block_len(p->anim, p->entry, block);
    if (blen <= 0) return -1;
    int rec_idx = anim_block(p->anim, p->entry, block)[frame % blen];
    if (rec_idx >= p->setname->n[p->entry]) return -1;
    const uint8_t *rec = p->setname->data[p->entry] + (size_t)rec_idx * 11;

    int zconfig = rec[10];
    int poses[NUM_SLOTS];
    for (int s = 0; s < NUM_SLOTS; s++) poses[SLOT_ORDER[s]] = rec[s];

    int bframe = poses[SLOT_BODY];
    int brc = body_realcount[p->file_id[SLOT_BODY]];
    if (bframe < 0 || bframe >= brc) return -1;
    const Define *bdef = p->defines[SLOT_BODY];
    if (!bdef || p->file_id[SLOT_BODY] >= bdef->count) return -1;
    const uint8_t *brec = bdef->data[p->file_id[SLOT_BODY]] + (size_t)bframe * bdef->mult;

    int drawn = 0;
    for (int stage = 0; stage < 4; stage++) {
        int group = s8(zorder_table[zconfig * 4 + stage]);
        if (group > 3) continue;
        for (int gi = 0; gi < ZGROUP_SLOTS[group]; gi++) {
            int slot = ZORDER_GROUPS[group][gi];
            int f = poses[slot];
            int img_id = p->file_id[slot];
            const unsigned char *rc = realcount_of(slot);
            if (img_id < 0 || img_id >= 256 || f < 0 || f >= rc[img_id]) {
#ifdef PPD_DEBUG
                fprintf(stderr, "slot=%s SKIP f=%d rc=%d\n", SLOT_NAMES[slot],
                        f, img_id >= 0 && img_id < 256 ? rc[img_id] : -1);
#endif
                continue;
            }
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
                const uint8_t *hrec = p->defines[SLOT_HEAD]->data[p->file_id[SLOT_HEAD]]
                                        + (size_t)hf * p->defines[SLOT_HEAD]->mult;
                x = s8(brec[2]) + s8(frec[0]) + s8(hrec[2]);
                y = s8(brec[3]) + s8(frec[1]) + s8(hrec[3]);
            } else {
                int ax = BODY_ANCHOR[slot][0], ay = BODY_ANCHOR[slot][1];
                x = s8(brec[ax]) + s8(frec[0]);
                y = s8(brec[ay]) + s8(frec[1]);
            }
            int px = ox + x, py = oy + y;
            if (scaled) {
                px = ox + x + x * scale / 10;
                py = oy + y + y * scale / 10;
            }
#ifdef PPD_DEBUG
            fprintf(stderr, "slot=%s sidx=%d pos=(%d,%d) size=(%d,%d)\n",
                    SLOT_NAMES[slot], sidx, px, py, sw, sh);
#endif
            if (scaled) {
                /* drawUnitImg @0x70730: modos 1/2 fuerzan SetScale(10); modo 9
                 * usa la escala del unit. GL_SetScale: f = 1 + S*0.1f
                 * (GRP_SetScale @0x79240); el quad es (w*f, h*f)
                 * (GL_DrawSubImageEX @0x7dd00, calcScaledSize @0x5fa5c). */
                int s = (mode == 9) ? scale : 10;
                float f = (float)s * 0.1f + 1.0f;
                int dw = (int)((float)sw * f), dh = (int)((float)sh * f);
                canvas_blit_scaled(canvas, spr, sw, sh, px, py, dw, dh);
            } else if (tint && (mode == 4 || mode == 5 || mode == 6)) {
                /* drawUnitImg modos 4/5/6 (u-BM5.48): GRP_SetColor(color) +
                 * draw EX con blend (GL_SRC_ALPHA, GL_ONE) = aditivo
                 * modulado; color = u[0xcc] (u-BM5.49, RGBA con alpha de
                 * GRP_SetAlpha vigente, por defecto 0xff). */
                canvas_blit_tinted(canvas, spr, sw, sh, px, py,
                                   tint[0], tint[1], tint[2], tint[3]);
            } else {
                canvas_blit(canvas, spr, sw, sh, px, py);
            }
            free(spr);
            drawn++;
        }
    }
    return drawn;
}

int paperdoll_draw_frame(const Paperdoll *p, int state, int dir, int frame,
                         Canvas *canvas, int ox, int oy)
{
    return draw_frame_core(p, state, dir, frame, canvas, ox, oy, 0, 0, 0, 0);
}

int paperdoll_draw_frame_tinted(const Paperdoll *p, int state, int dir, int frame,
                                Canvas *canvas, int ox, int oy,
                                int mode, const int tint[4])
{
    if (mode != 4 && mode != 5 && mode != 6) return -1;
    return draw_frame_core(p, state, dir, frame, canvas, ox, oy, 0, mode, 0, tint);
}

/* drawScalingUnit @0x554b8. drawUnit @0x6c83c solo la invoca con
 * unit[0xc9] en {1,2,9} (mascara 0x206 en DAT_0006ca48); en otro caso
 * devuelve -1. addNewUnit @0x56df8: enemigos tipo 1/4 nacen con modo 9 y
 * escala 5 (factor 1.5x); setUnitStatus @0x68df0: el flash al golpear pasa a
 * modo 2 con escala 10 (factor 2x). Las posiciones usan SIEMPRE la escala del
 * unit; el tamano del sprite usa 10 en modos 1/2 y la escala en modo 9. */
int paperdoll_draw_frame_scaling(const Paperdoll *p, int state, int dir, int frame,
                                 Canvas *canvas, int ox, int oy, int mode, int scale)
{
    if (mode != 1 && mode != 2 && mode != 9) return -1;
    return draw_frame_core(p, state, dir, frame, canvas, ox, oy, 1, mode, scale, 0);
}

/* setUnitImageNumber @0x69290 (heroes): arch = charImageDefine[charIdx].u16[0];
 * orig = setPartyDefine[arch].u16[slot]; variante = charImageDefine[charIdx].u16[1+slot]
 * (helmet..etc en orden de slot). Traje = indice en pairs[slot] con
 * (orig, variante); sin match -> orig (comportamiento del juego: el valor
 * original de setPartyDefine queda en unit+slot). */
/* setUnitImageNumber @0x69290: entry de setNameDefine/animDataDefine =
 * arquetipo de charImageDefine[charIdx].u16[0]. Los heros jugables son
 * charIdx seleccion*6 (selectHeroTouch @0x4a7b0): 0/6/12 -> heads distintos. */
int paperdoll_arch(int charIdx)
{
    const unsigned char *cid = charImageDefine_bytes + charIdx * 22;
    return cid[0] | (cid[1] << 8);
}

/* Un slot del loop de setUnitImageNumber @0x69290: orig =
 * setPartyDefine[arch].u16[slot], variante = charImageDefine[charIdx].u16[1+slot]
 * -> indice en pairs[slot]; sin match -> orig. */
static int resolve_slot_costume(int charIdx, int arch, int slot)
{
    const unsigned char *cid = charImageDefine_bytes + charIdx * 22;
    const unsigned char *sp = setPartyDefine_bytes + arch * 20;
    int orig = sp[slot * 2] | (sp[slot * 2 + 1] << 8);
    if (orig >= 0x8000) orig -= 0x10000;
    int variant = cid[2 + slot * 2] | (cid[3 + slot * 2] << 8);
    if (variant >= 0x8000) variant -= 0x10000;
    int count, u16mode;
    const void *t = pairs_of(slot, &count, &u16mode);
    for (int i = 0; t && i < count; i++) {
        int a, b;
        if (u16mode) {
            const unsigned short (*p)[2] = t;
            a = p[i][0]; b = (int16_t)p[i][1];
        } else {
            const unsigned char (*p)[2] = t;
            a = p[i][0]; b = (int8_t)p[i][1];
        }
        if (a == orig && b == variant) return i;
    }
    return orig;
}

/* checkMonsterCostumeStatus @0x68d1c (ELF 0x58d1c): kind = u16 en
 * CHAR_DATA[charIdx*0x1a]; 1 iff kind <= 10 y (1 << kind) & 0x7bf
 * (literal @ELF 0x58d44; el kind 2 esta exento, 0xffff -> 0). */
int paperdoll_monster_costume(int charIdx)
{
    const unsigned char *rec = CHAR_DATA + charIdx * 0x1a;
    unsigned kind = rec[0] | (rec[1] << 8);
    if (kind > 10) return 0;
    return ((1u << kind) & 0x7bf) != 0;
}

void paperdoll_resolve_parts(int charIdx, int out_part_id[NUM_SLOTS])
{
    int arch = paperdoll_arch(charIdx);
    for (int s = 0; s < NUM_SLOTS; s++)
        out_part_id[s] = resolve_slot_costume(charIdx, arch, s);
    /* Rama monstruo de setUnitImageNumber: head/sword/shield salen DIRECTOS
     * de CHAR_DATA (rec+0x14/0x16/0x18, byte bajo con signo, sin lookup de
     * pares); loadMy* los pasa igualmente como indice de traje (loadMyHead
     * @ELF 0x58fc8: sxtb u[7] -> checkAndCreateHead). */
    if (paperdoll_monster_costume(charIdx)) {
        const unsigned char *rec = CHAR_DATA + charIdx * 0x1a;
        out_part_id[SLOT_HEAD]   = (int8_t)rec[0x14];
        out_part_id[SLOT_SWORD]  = (int8_t)rec[0x16];
        out_part_id[SLOT_SHIELD] = (int8_t)rec[0x18];
    }
}

/* setUnitImageNumber @0x69290 (ELF 0x59290) completo sobre el unit struct:
 * u[4..5] = arch (charImageDefine[charIdx].u16[0]); u[6..0x10] = trajes
 * resueltos por slot (helmet u[6], head u[7], body u16 u[8..9], sword
 * u[0xa], shield u[0xb], armor u[0xc], righthand u[0xd], lefthand u[0xe],
 * boots u[0xf], etclayer u[0x10]); -1 = slot oculto. El tail loadMy* del
 * original lo cubre paperdoll_load (checkAndCreate* por fileId). */
void paperdoll_set_unit_image_number(unsigned char *u)
{
    int charIdx = *(short *)(u + 2);
    int arch = paperdoll_arch(charIdx);
    *(short *)(u + 4) = (short)arch;
    int parts[NUM_SLOTS];
    paperdoll_resolve_parts(charIdx, parts);
    u[6] = (unsigned char)parts[SLOT_HELMET];
    u[7] = (unsigned char)parts[SLOT_HEAD];
    *(short *)(u + 8) = (short)parts[SLOT_BODY];
    u[0xa] = (unsigned char)parts[SLOT_SWORD];
    u[0xb] = (unsigned char)parts[SLOT_SHIELD];
    u[0xc] = (unsigned char)parts[SLOT_ARMOR];
    u[0xd] = (unsigned char)parts[SLOT_RIGHTHAND];
    u[0xe] = (unsigned char)parts[SLOT_LEFTHAND];
    u[0xf] = (unsigned char)parts[SLOT_BOOTS];
    u[0x10] = (unsigned char)parts[SLOT_ETCLAYER];
}

const char *paperdoll_slot_name(int slot)
{
    return (slot >= 0 && slot < NUM_SLOTS) ? SLOT_NAMES[slot] : "?";
}

/* ---- u556: loadMy<Slot> @0x59120..0x592a2 (contract_paperdoll §3.1)
 * Verificado insn a insn con capstone. Plantilla comun:
 *   id = unit[off] con signo (u8: ldrb + lsls/asrs #0x18; s16: ldrsh);
 *   si (s8/s16)id >= 0 (bmi / blt) -> bl checkAndCreate<Slot>(id).
 * El r0 del bl es el ID del slot (contract §3.1 OJO verificado). Los
 * 11 bl verificados: helmet 0x4357c, head 0x43778, body 0x43978,
 * sword 0x43b78, shield 0x43d94, anim 0x44a9c, armor 0x43fdc,
 * righthand 0x441f4, lefthand 0x44410, boots 0x44658, etclayer
 * 0x44874. */
#define LOADMY_BODY(unit, env, off, hook, slot_id, s16k)                  \
    do {                                                                  \
        int id = (s16k) ? (short)((unit)[off] | ((unit)[(off) + 1] << 8)) \
                        : (signed char)(unit)[off];                       \
        if (id < 0)                                                       \
            return;                                                       \
        (env)->last_slot = (slot_id);                                     \
        (env)->last_id = id;                                              \
        (env)->cc_count++;                                                \
        (env)->hook(id);                                                  \
    } while (0)

void paperdoll_load_my_helmet(const unsigned char *unit,
                              PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 6, check_create_helmet, 0, 0); /* bl @0x58f7a */
}

void paperdoll_load_my_head(const unsigned char *unit,
                            PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 7, check_create_head, 1, 0);   /* bl @0x58fd2 */
}

void paperdoll_load_my_body(const unsigned char *unit,
                            PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 8, check_create_body, 2, 1);   /* bl @0x5902a */
}

void paperdoll_load_my_sword(const unsigned char *unit,
                             PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 0xa, check_create_sword, 3, 0); /* bl @0x5907e */
}

void paperdoll_load_my_shield(const unsigned char *unit,
                              PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 0xb, check_create_shield, 4, 0); /* @0x590d2 */
}

void paperdoll_load_my_anim(const unsigned char *unit,
                            PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 4, check_create_setanim, 10, 1); /* @0x5912a */
}

void paperdoll_load_my_armor(const unsigned char *unit,
                             PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 0xc, check_create_armor, 5, 0);  /* @0x5913a */
}

void paperdoll_load_my_righthand(const unsigned char *unit,
                                 PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 0xd, check_create_righthand, 6, 0); /* @0x5918e */
}

void paperdoll_load_my_lefthand(const unsigned char *unit,
                                PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 0xe, check_create_lefthand, 7, 0); /* @0x591e2 */
}

void paperdoll_load_my_boots(const unsigned char *unit,
                             PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 0xf, check_create_boots, 8, 0);  /* @0x59236 */
}

void paperdoll_load_my_etclayer(const unsigned char *unit,
                                PaperdollLoadEnv *env)
{
    LOADMY_BODY(unit, env, 0x10, check_create_etclayer, 9, 0); /* @0x5928a */
}

/* ---- u557: checkAndFree<Slot> (contract §6, plantilla verificada en
 * 0x43730..0x43772 helmet; idéntica en los 10 con texturas, cambiando
 * T (literal GOT) y N (cmp r5, #N del bucle). set/anim 0x44d30..0x44d48
 * sin bucle de texturas. */
#define CHECKANDFREE_BODY(id, env, cache, N, slot_id)                     \
    do {                                                                  \
        void **T = (env)->cache;                                          \
        unsigned char *rec;                                               \
        int i;                                                            \
        (env)->last_slot = (slot_id);                                     \
        (env)->last_id = (id);                                            \
        if (!T)                                                           \
            return (id);                                                  \
        rec = T[id];                                                      \
        if (!rec)                                                         \
            return (id);                                                  \
        for (i = 0; i < (N); i++) {                                       \
            void **tex = (void **)(rec + 4 + i * sizeof(void *));         \
            if (*tex) {                                                   \
                (env)->destroy_texture(*tex);                             \
                *tex = NULL;                                              \
                (env)->tex_destroyed++;                                   \
            }                                                             \
        }                                                                 \
        (env)->knl_free(rec);                                             \
        T[id] = NULL;                                                     \
        return (id);                                                      \
    } while (0)

int paperdoll_check_and_free_helmet(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, helmet_cache, 0xc, 0);   /* @0x43730, cmp 0x4375e */
}

int paperdoll_check_and_free_head(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, head_cache, 0x24, 1);    /* @0x43930, cmp 0x4395e */
}

int paperdoll_check_and_free_body(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, body_cache, 0x52, 2);    /* @0x43b30, cmp 0x43b5e */
}

int paperdoll_check_and_free_sword(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, sword_cache, 0x48, 3);   /* @0x43d4c, cmp 0x43d7a */
}

int paperdoll_check_and_free_shield(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, shield_cache, 0x30, 4);  /* @0x43f94, cmp 0x43fc2 */
}

int paperdoll_check_and_free_armor(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, armor_cache, 0x15, 5);   /* @0x441ac, cmp 0x441da */
}

int paperdoll_check_and_free_righthand(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, righthand_cache, 0x32, 6); /* @0x443c8, cmp 0x443f6 */
}

int paperdoll_check_and_free_lefthand(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, lefthand_cache, 0x32, 7);  /* @0x44610, cmp 0x4463e */
}

int paperdoll_check_and_free_boots(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, boots_cache, 0x46, 8);     /* @0x4482c, cmp 0x4485a */
}

int paperdoll_check_and_free_etclayer(int id, PaperdollFreeEnv *env)
{
    CHECKANDFREE_BODY(id, env, etclayer_cache, 0x46, 9);  /* @0x44a54, cmp 0x44a82 */
}

int paperdoll_check_and_free_setanim(int id, PaperdollFreeEnv *env)
{
    void **T = env->setanim_cache;
    void *rec;

    env->last_slot = 10;
    env->last_id = id;
    if (!T)
        return 0;
    rec = T[id];
    if (!rec)
        return 0;
    env->knl_free(rec);          /* bl 0x6bfc4 @0x44d40 */
    T[id] = NULL;
    return (int)(long)rec;       /* r0 = rec viejo (pop no toca r0) */
}

/* ---- u558: freeMy<Slot> (contract §3.2, plantilla verificada en
 * 0x58f28..0x58f6b helmet / 0x58fd8..0x5901b body; idéntica en las 11,
 * cambiando off, ancho del id y checkAndFree destino). */
#define FREEMY_BODY(unit, env, off, hook, s16k)                           \
    do {                                                                  \
        int id = (s16k) ? (short)((unit)[off] | ((unit)[(off) + 1] << 8)) \
                        : (signed char)(unit)[off];                       \
        if (id < 0)                                                       \
            return;                                                       \
        {                                                                 \
            const unsigned char *pool = (env)->pool;                      \
            signed char self = (signed char)(unit)[0];                    \
            int o;                                                        \
            int used = 0;                                                 \
            for (o = 0; o < 0x4b00; o += 0x1e0) {                         \
                const unsigned char *p = pool + o;                        \
                int pid;                                                  \
                if ((signed char)p[0] == self)                            \
                    continue;                                             \
                pid = (s16k) ? (short)(p[off] | (p[(off) + 1] << 8))      \
                             : (signed char)p[off];                       \
                if (pid == id) {                                          \
                    used = 1;                                             \
                    break;                                                \
                }                                                         \
            }                                                             \
            if (!used)                                                    \
                (hook)(id, (env)->free_env);                              \
        }                                                                 \
        (unit)[off] = 0xff;                                               \
        if (s16k)                                                         \
            (unit)[(off) + 1] = 0xff;                                     \
    } while (0)

void paperdoll_free_my_helmet(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 6, paperdoll_check_and_free_helmet, 0); /* 0x58f28 */
}

void paperdoll_free_my_head(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 7, paperdoll_check_and_free_head, 0);   /* 0x58f80 */
}

void paperdoll_free_my_body(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 8, paperdoll_check_and_free_body, 1);   /* 0x58fd8 */
}

void paperdoll_free_my_sword(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 0xa, paperdoll_check_and_free_sword, 0); /* 0x59030 */
}

void paperdoll_free_my_shield(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 0xb, paperdoll_check_and_free_shield, 0); /* 0x59084 */
}

void paperdoll_free_my_anim(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 4, paperdoll_check_and_free_setanim, 1); /* 0x590d8 */
}

void paperdoll_free_my_armor(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 0xc, paperdoll_check_and_free_armor, 0); /* 0x59140 */
}

void paperdoll_free_my_righthand(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 0xd, paperdoll_check_and_free_righthand, 0); /* 0x59194 */
}

void paperdoll_free_my_lefthand(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 0xe, paperdoll_check_and_free_lefthand, 0); /* 0x591e8 */
}

void paperdoll_free_my_boots(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 0xf, paperdoll_check_and_free_boots, 0); /* 0x5923c */
}

void paperdoll_free_my_etclayer(unsigned char *unit, PaperdollFreeMyEnv *env)
{
    FREEMY_BODY(unit, env, 0x10, paperdoll_check_and_free_etclayer, 0); /* 0x59780 */
}

/* ---- u559: returnUnitToPool 0x46d64..0x46db8 (contract_unidades; asm
 * verificado insn a insn: 11 bl freeMy en el orden del binario + bl
 * clearMyField 0x58cd8 + *g_nFreeMemory = 0 con literal @0x46dbc). */
void paperdoll_return_unit_to_pool(unsigned char *unit,
                                   PaperdollReturnPoolEnv *env)
{
    paperdoll_free_my_head(unit, &env->free_my);       /* bl 0x58f80 */
    paperdoll_free_my_body(unit, &env->free_my);       /* bl 0x58fd8 */
    paperdoll_free_my_helmet(unit, &env->free_my);     /* bl 0x58f28 */
    paperdoll_free_my_sword(unit, &env->free_my);      /* bl 0x59030 */
    paperdoll_free_my_shield(unit, &env->free_my);     /* bl 0x59084 */
    paperdoll_free_my_armor(unit, &env->free_my);      /* bl 0x59140 */
    paperdoll_free_my_righthand(unit, &env->free_my);  /* bl 0x59194 */
    paperdoll_free_my_lefthand(unit, &env->free_my);   /* bl 0x591e8 */
    paperdoll_free_my_boots(unit, &env->free_my);      /* bl 0x5923c */
    paperdoll_free_my_etclayer(unit, &env->free_my);   /* bl 0x59780 */
    paperdoll_free_my_anim(unit, &env->free_my);       /* bl 0x590d8 */
    env->clear_my_field(unit);                         /* bl 0x58cd8 */
    *env->n_free_memory = 0;                           /* @0x46db6 */
}

void paperdoll_clear_my_field(unsigned char *unit,
                              PaperdollClearFieldEnv *env)
{
    unit[0x96] = 4;                        /* @0x58cdc strb 4 @0x96 */
    unit[0x98] = 0xff;                     /* @0x58ce8 */
    unit[0xa0] = 0;                        /* @0x58cf0 strh 0 @0xa0 */
    unit[0xa1] = 0;
    unit[0xa2] = 0xff;                     /* @0x58cf2 strh -1 @0xa2 */
    unit[0xa3] = 0xff;
    unit[0xc0] = 0;                        /* @0x58cf6/cf8: 8 bytes a 0 */
    unit[0xc1] = 0;
    unit[0xc2] = 0;
    unit[0xc3] = 0;
    unit[0xc4] = 0;
    unit[0xc5] = 0;
    unit[0xc6] = 0;
    unit[0xc7] = 0;
    unit[0xc8] = 0xff;                     /* @0x58d02 */
    unit[2] = 0xff;                        /* @0x58d06 strh -1 @0x2 */
    unit[3] = 0xff;
    unit[0xd8] = 0;                        /* @0x58d08 */
    {
        int handle = (int)((unsigned)unit[0x1dc] | ((unsigned)unit[0x1dd] << 8) |
                           ((unsigned)unit[0x1de] << 16) | ((unsigned)unit[0x1df] << 24));
        if (handle >= 0)
            env->free_particle(handle);    /* bl 0x67c10 @0x58d12 */
        unit[0x1dc] = 0xff;                /* @0x58d16 handle = -1 */
        unit[0x1dd] = 0xff;
        unit[0x1de] = 0xff;
        unit[0x1df] = 0xff;
    }
}

/* ---- u561: getters de costume (contract_paperdoll §4; asm verificado
 * insn a insn con capstone 0x5991c..0x599ba). */
int paperdoll_get_costume_img_no(int id, const PaperdollCostumeEnv *env)
{
    if (id < 0)                          /* cmp r0,r2 / blt @0x59920 */
        return 0;
    return (signed char)env->costume_table[id * 0x1a + 4]; /* muls @0x59926, ldrb #4 @0x5992e */
}

int paperdoll_get_body_costume_img_idx(int a, int b,
                                       const PaperdollCostumeEnv *env)
{
    int i;

    for (i = 0; i < 0xac; i++) {         /* cota 0x2b0 bytes / 4 @0x59948..0x5996a */
        const unsigned char *e = env->body_pairs + i * 4;
        short e0 = (short)(e[0] | (e[1] << 8));   /* ldrsh @0x59952 */
        short e1 = (short)(e[2] | (e[3] << 8));   /* ldrsh @0x5995a */
        if (e0 == a && e1 == b)
            return i;                    /* r3 sxth @0x5996e */
    }
    return -1;                           /* literal @0x59978 = 0x0000ffff, sxth */
}

/* Plantilla común de los 4 folds (0x5997c righthand -0x14, 0x5998c
 * lefthand -0x23, 0x5999c boots -0x25, 0x599ac etclayer -0x27): gate
 * SIGNED ble @0x5997e, (s8)(u8)(id - K) en la resta. */
static int costume_fold(int id, int sub)
{
    if (id <= 0xe)
        return (signed char)id;
    return (signed char)(unsigned char)(id - sub);
}

int paperdoll_get_righthand_costume_img_no(int id)
{
    return costume_fold(id, 0x14);
}

int paperdoll_get_lefthand_costume_img_no(int id)
{
    return costume_fold(id, 0x23);
}

int paperdoll_get_boots_costume_img_no(int id)
{
    return costume_fold(id, 0x25);
}

int paperdoll_get_etclayer_costume_img_no(int id)
{
    return costume_fold(id, 0x27);
}

/* ---- u562: change<Slot> (contract §2; asm verificado insn a insn
 * con capstone 0x597c4..0x5991a). Macros: CHANGE_GATE_EQ menos1
 * (s8/s16, free y load con != -1 exacto) y CHANGE_GATE_U8 (free con
 * id <= 0x7f unsigned, load con newId >= 0 signed). */
#define CHANGE_GATE_EQ(unit, env, off, s16k, free_fn, load_fn)            \
    do {                                                                  \
        int id = (s16k) ? (short)((unit)[off] | ((unit)[(off) + 1] << 8)) \
                        : (signed char)(unit)[off];                       \
        if (id != -1)                              /* adds #1 / beq */    \
            (free_fn)((unit), &(env)->free_my);                           \
        (unit)[off] = (unsigned char)(new_id);                            \
        if (s16k)                                                         \
            (unit)[(off) + 1] = (unsigned char)(((unsigned)new_id) >> 8); \
        if (new_id != -1)                          /* adds #1 / beq */    \
            (load_fn)((unit), (env)->load);                               \
    } while (0)

#define CHANGE_GATE_U8(unit, env, off, free_fn, load_fn)                  \
    do {                                                                  \
        if ((unit)[off] <= 0x7f)                   /* cmp #0x7f / bhi */  \
            (free_fn)((unit), &(env)->free_my);                           \
        (unit)[off] = (unsigned char)(new_id);                            \
        if (new_id >= 0)                           /* cmp #0 / blt */     \
            (load_fn)((unit), (env)->load);                               \
    } while (0)

void paperdoll_change_shield(unsigned char *unit, int new_id,
                             PaperdollChangeEnv *env)
{
    CHANGE_GATE_EQ(unit, env, 0xb, 0, paperdoll_free_my_shield,
                   paperdoll_load_my_shield);            /* 0x597c4 */
}

void paperdoll_change_body(unsigned char *unit, int new_id,
                           PaperdollChangeEnv *env)
{
    CHANGE_GATE_EQ(unit, env, 8, 1, paperdoll_free_my_body,
                   paperdoll_load_my_body);              /* 0x597e4 */
}

void paperdoll_change_setanim(unsigned char *unit, int new_id,
                              PaperdollChangeEnv *env)
{
    CHANGE_GATE_EQ(unit, env, 4, 1, paperdoll_free_my_anim,
                   paperdoll_load_my_anim);              /* 0x59804 */
}

void paperdoll_change_sword(unsigned char *unit, int new_id,
                            PaperdollChangeEnv *env)
{
    CHANGE_GATE_EQ(unit, env, 0xa, 0, paperdoll_free_my_sword,
                   paperdoll_load_my_sword);             /* 0x59824 */
}

void paperdoll_change_helmet(unsigned char *unit, int new_id,
                             PaperdollChangeEnv *env)
{
    CHANGE_GATE_EQ(unit, env, 6, 0, paperdoll_free_my_helmet,
                   paperdoll_load_my_helmet);            /* 0x59844 */
}

void paperdoll_change_head(unsigned char *unit, int new_id,
                           PaperdollChangeEnv *env)
{
    CHANGE_GATE_EQ(unit, env, 7, 0, paperdoll_free_my_head,
                   paperdoll_load_my_head);              /* 0x59864 */
}

void paperdoll_change_armor(unsigned char *unit, int new_id,
                            PaperdollChangeEnv *env)
{
    CHANGE_GATE_U8(unit, env, 0xc, paperdoll_free_my_armor,
                   paperdoll_load_my_armor);             /* 0x59884 */
}

void paperdoll_change_righthand(unsigned char *unit, int new_id,
                                PaperdollChangeEnv *env)
{
    CHANGE_GATE_U8(unit, env, 0xd, paperdoll_free_my_righthand,
                   paperdoll_load_my_righthand);         /* 0x598a2 */
}

void paperdoll_change_lefthand(unsigned char *unit, int new_id,
                               PaperdollChangeEnv *env)
{
    CHANGE_GATE_U8(unit, env, 0xe, paperdoll_free_my_lefthand,
                   paperdoll_load_my_lefthand);          /* 0x598c0 */
}

void paperdoll_change_boots(unsigned char *unit, int new_id,
                            PaperdollChangeEnv *env)
{
    CHANGE_GATE_U8(unit, env, 0xf, paperdoll_free_my_boots,
                   paperdoll_load_my_boots);             /* 0x598de */
}

void paperdoll_change_etclayer(unsigned char *unit, int new_id,
                               PaperdollChangeEnv *env)
{
    CHANGE_GATE_U8(unit, env, 0x10, paperdoll_free_my_etclayer,
                   paperdoll_load_my_etclayer);          /* 0x598fc */
}

/* ---- u564: setHeroCharSetNumber 0x46cf4..0x46d51 (contract_paperdoll §7)
 * — 1:1 con el ASM; ver paperdoll.h para el trazado insn a insn y la
 * errata del 1er arg de getBodyCostumeImgIdx. */
void paperdoll_set_hero_char_set_number(const PaperdollCharSetEnv *env)
{
    unsigned char *out = env->out;
    int i;

    for (i = 0; i < 0xf; i++) {                    /* cmp #0xf / bne @0x46d4c */
        int cs = (signed char)env->heroes_tbl[i];  /* ldrsb @0x46d12 */
        const unsigned char *c = env->char_image_define + 0x16 * cs;
        int setname = (short)(c[0] | (c[1] << 8)); /* ldrh @0x46d1a + sxth @0x46d22 */
        int a, idx;
        const unsigned char *t;

        out[0] = (unsigned char)(setname & 0xff);  /* strh @0x46d20 */
        out[1] = (unsigned char)((setname >> 8) & 0xff);

        t = env->body_table + 0x14 * setname;
        a = (short)(t[4] | (t[5] << 8));           /* ldrsh [r3,#4] @0x46d2c */
        idx = paperdoll_get_body_costume_img_idx(
            a, (signed char)c[6], env->costume);   /* bl 0x5993c */

        out[4] = (unsigned char)(idx & 0xff);      /* strh @0x46d3a */
        out[5] = (unsigned char)((idx >> 8) & 0xff);

        t = env->body_table + 0x14 * idx;
        out[2] = (unsigned char)(t[2] | (t[3] << 8)); /* ldrh [r5,#2] + strb @0x46d42 */

        out += 8;                                  /* adds #8 @0x46d46 */
    }
}
