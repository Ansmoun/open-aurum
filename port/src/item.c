#include "item.h"
#include "gamedata.h"
#include "rng.h"

#include <string.h>

/* checkEquipItem @0x63b3c:
 *   lsls r3,r0,#24; lsrs r3,r3,#24   ; r3 = (u8)type
 *   movs r2,#0x10; movs r0,#0
 *   cmp r2,r3; adcs r0,r0            ; r0 = carry = (0x10 >= type)
 * Equivalente: type < 0x11. */
int item_check_equip(unsigned char type)
{
    return type <= 0x10;
}

/* getItemSellPrice @0x63b4c:
 *   type = (u8)ITEM_DATA[id*9 + 0]        (slot GOT 0x792e0)
 *   if (checkEquipItem(type)) {
 *       plus = (u8)item[0x12]
 *       if (plus > 4) return 0
 *       mult = {10, 20, 50, 50, 50}[plus]  (jumptable case_uqi @0x6e990)
 *       return (int)(short)item[0x10] * mult
 *   }
 *   price = *(u32*)&ITEM_PRICE_DATA[id*4]  (slot GOT 0x79640)
 *   return (int)(price / 10u)              (__aeabi_uidiv @0x6e9b8) */
int item_sell_price(const ItemRef *it)
{
    int id = it->id;
    unsigned char type = (unsigned char)ITEM_DATA[id * 9];
    if (item_check_equip(type)) {
        unsigned char plus = (unsigned char)it->plus;
        if (plus > 4)
            return 0;
        int mult = (plus == 0) ? 10 : (plus == 1) ? 20 : 50;
        return (int)it->count * mult;
    }
    const unsigned char *p = &ITEM_PRICE_DATA[id * 4];
    unsigned int price = (unsigned)p[0] | ((unsigned)p[1] << 8) |
                         ((unsigned)p[2] << 16) | ((unsigned)p[3] << 24);
    return (int)(price / 10u);
}

/* getWeaponItemType @0x63894 (ELF, Thumb, verificado con capstone):
 *   r2 = 0xff
 *   if (id >= 0) {
 *       r1 = ITEM_DATA[id*9]            (pool 0x15a3c @0x6389a + PC 0x638a4
 *                                        -> GOT ELF 0x792e0 -> 0xeeaf0)
 *       if (r1 <= 0x10) {
 *           r3 = pool 0x14138 @0x638aa + PC 0x638b0 + 0xb = 0x779f3
 *           r2 = WEAPON_TYPE_TAB[r1]    (0x638b0: ldrb r2,[r3,r1])
 *       }
 *   }
 *   return (s8)r2                       (lsls/asrs 0x18)
 * Tabla @0x779f3 (17 B): {0,0,0,0,0,0,0,0,0,1,1,1,1,1,1,1,1}. */
static const signed char WEAPON_TYPE_TAB[17] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1,
};

int item_get_weapon_type(int id)
{
    signed char ret = -1;
    if (id >= 0) {
        unsigned char type = ITEM_DATA[id * 9];
        if (type <= 0x10)
            ret = WEAPON_TYPE_TAB[type];
    }
    return ret;
}

/* getItemWeaponStyle @0x638c0 (ELF, Thumb, verificado con capstone):
 *   r0 = (s8)id; r3 = -1
 *   if ((u8)r0 <= 9) r3 = WEAPON_STYLE_TAB[r0]
 *   return (s8)r3
 * Tabla @0x77a04 (10 B, verificada con elfread; pool 0x14118 @0x638ca
 * + PC 0x638d0 + 0x1c, junto a INVEN_CAT_TAB @0x779e8). */
static const unsigned char WEAPON_STYLE_TAB[10] = {
    0, 0, 0, 0, 1, 1, 1, 2, 2, 3,
};

int item_get_weapon_style(int id)
{
    unsigned char b = (unsigned char)(signed char)id;
    if (b > 9)
        return -1;
    return (signed char)WEAPON_STYLE_TAB[b];
}

/* setItemLevel @0x63bb0..0x64226 (ELF, Thumb, verificado con capstone,
 * insn-a-insn 0x63bb0..0x64226). dst = ItemRefFull (87 B). u279.
 *
 * CORRECCIONES al contrato §6 (binario manda, documentadas en
 * docs/c05_fase2_retrazado.md §6):
 *   1. El limite del rango de id es el literal 0x363 en pool @0x63ec0
 *      (ldr r2,[pc,#0x2d4] @0x63bea), NO *(u16*)0x7a217.
 *   2. El overwrite de dst[0x12] con (u8)ITEM_DATA[id*9+1] tambien cubre
 *      subtype > 2 SIN llamar checkEquipItem (bgt @0x63c86 -> 0x63c92);
 *      checkEquipItem solo participa cuando subtype <= 2 (@0x63c88-90).
 *   3. El bound del loop de opciones (§9) es el numero de dados del bono
 *      salvaje (r7: type1 -> getRandom(2)+1, type2 -> getRandom(3)+3,
 *      type3 -> 0, type4 -> getRandom(3)+1, sin bono -> 0 @0x63ea0), NO
 *      (s8)dst[+0x12]. Los rangos de id de opcion (8/14/18 arma @0x63fd4,
 *      7/14/18/18 armor @0x640e0) si dependen de dst[0x12]. */

static int item_get_legend_bonus(int base, int level, int stat_id)
{
    static const short inc[34] = {
        200, 300, 12, 15, 8, 30, 30, 30, 30, 5,
        5, 5, 5, 10, 8, 0, 5, 72, 8, 8,
        100, 40, 60, 98, 0, 98, 35, 35, 8, 0,
        11, 0, 0, 11,
    };

    if (level <= 99)                    /* cmp r0,#0x63; ble @0x62732 */
        return base;
    if ((unsigned)stat_id > 0x21u)      /* cmp r1,#0x21; bhi @0x62736 */
        return base;
    return base + inc[stat_id];
}

void item_set_level(unsigned char *dst, int id, int arg3, int level)
{
    const unsigned char *opt = ITEM_OPTION_DATA + (size_t)id * 0x1a;
    const unsigned char *tab;
    int r, tipo, wt, atk, lvl, dice, i, bound, assigned, k, opt_id;

    /* --- cabecera @0x63bb2..0x63c58 --- */
    dst[0x10] = (unsigned char)(level & 0xff);      /* strh @0x63bc0 */
    dst[0x11] = (unsigned char)((level >> 8) & 0xff);
    dst[0x00] = (unsigned char)(id & 0xff);         /* strh @0x63bc4 */
    dst[0x01] = (unsigned char)((id >> 8) & 0xff);
    dst[0x02] = 1; dst[0x03] = 0;                   /* strh @0x63bc6 */
    strcpy((char *)dst + 0x2a, ITEM_NAME[id]);      /* blx 0x1ad28 */

    /* --- rango dst[0x04] @0x63bdc..0x63c5a --- */
    r = 0;
    if (id <= 0x363 &&                              /* literal 0x363 @0x63ec0 */
        (short)(opt[0x18] | (opt[0x19] << 8)) > 0) { /* ldrsh @0x63bf2-c */
        tipo = ITEM_DATA[id * 9 + 1];
        if (tipo == 3 || tipo == 4) {               /* cmp 3/beq, cmp 4/beq */
            r = rng_get(3);
        } else {
            r = rng_get(100);                       /* bl getRandom @0x63c22 */
            if (level <= 29) {                      /* cmp r5,#0x1d; bgt @0x63c2c */
                if (r <= 0x32) r = 0;
                else if (r - 0x33 <= 0x1d) r = 1;
                else if (r - 0x51 <= 0x11) r = 2;
                else r = 3;
            } else {
                if (r <= 0x28) r = 0;
                else if (r - 0x29 <= 0x22) r = 1;
                else if (r - 0x4c <= 0x13) r = 2;
                else r = 3;
            }
        }
    }
    dst[0x04] = (unsigned char)r;

    /* --- campos base @0x63c5c..0x63c9e --- */
    dst[0x06] = 0xff; dst[0x07] = 0xff;             /* strh -1 x3 @0x63c5e-66 */
    dst[0x08] = 0xff; dst[0x09] = 0xff;
    dst[0x0a] = 0xff; dst[0x0b] = 0xff;
    dst[0x0c] = 0; dst[0x0d] = 0;                   /* strh 0 @0x63c68 */
    dst[0x0e] = 0; dst[0x0f] = 0;
    dst[0x12] = (unsigned char)arg3;                /* ldr [sp,#8] @0x63c6c */
    tipo = (signed char)ITEM_DATA[id * 9 + 1];      /* ldrb [r2,#1] @0x63c7e */
    if (tipo > 2) {                                 /* bgt @0x63c86 -> 0x63c92 */
        dst[0x12] = (unsigned char)ITEM_DATA[id * 9 + 1];
    } else if (item_check_equip((unsigned char)ITEM_DATA[id * 9]) == 0) {
        dst[0x12] = (unsigned char)ITEM_DATA[id * 9 + 1];
    }

    /* --- opciones base de ITEM_OPTION_DATA @0x63ca0..0x63cd8 --- */
    dst[0x14] = opt[0x0a]; dst[0x15] = opt[0x0b];   /* ldrh/strh @0x63ca0-6 */
    dst[0x16] = opt[0x0e]; dst[0x17] = opt[0x0f];   /* ldrh/strh @0x63ca8-e */
    dst[0x18] = (unsigned char)(opt[0x10] | (opt[0x11] << 8));
                                                    /* ldrh/strb @0x63cb0-4 */
    dst[0x19] = (unsigned char)(opt[0x14] | (opt[0x15] << 8));
                                                    /* ldrh/strb @0x63cb6-8 */
    dst[0x1a] = 0xff; dst[0x1b] = 0xff;             /* strh 0xffff @0x63cba */
    dst[0x1c] = 0xff; dst[0x1d] = 0xff;
    dst[0x1e] = opt[0x12]; dst[0x1f] = opt[0x13];   /* ldrh/strh @0x63cbe-4 */
    dst[0x20] = opt[0x16]; dst[0x21] = opt[0x17];   /* ldrh/strh @0x63cc6-c */
    dst[0x22] = 0; dst[0x23] = 0;                   /* strh 0 x4 @0x63cce-d8 */
    dst[0x24] = 0; dst[0x25] = 0;
    dst[0x26] = 0; dst[0x27] = 0;
    dst[0x28] = 0; dst[0x29] = 0;

    /* --- Legend dst[0x12] in {3,4} @0x63cda..0x63d04 --- */
    if (dst[0x12] == 3 || dst[0x12] == 4) {         /* subs 3/cmp 1/bhi */
        short v;
        v = (short)(opt[0x12] | (opt[0x13] << 8));
        v = (short)item_get_legend_bonus(v, level, (signed char)dst[0x12]);
        dst[0x1e] = (unsigned char)v; dst[0x1f] = (unsigned char)(v >> 8);
        v = (short)(dst[0x20] | (dst[0x21] << 8));
        v = (short)item_get_legend_bonus(v, level, (signed char)dst[0x19]);
        dst[0x20] = (unsigned char)v; dst[0x21] = (unsigned char)(v >> 8);
    }

    /* --- escalado por clase @0x63d06..0x63e94 --- */
    lvl = level & 0xffff;                           /* ldrh [r4,#0x10] @0x63d0a */
    wt = item_get_weapon_type(id);                  /* bl 0x63894 @0x63d10 */
    if (wt == 0) {
        /* arma: tier +1/+2/+3 (tabla @0x63d26 = 02 06 04 06) */
        switch (dst[0x12]) {                        /* subs 1/lsr 30/case_uqi */
        case 1: lvl += 1; break;                    /* adds r5,#1 @0x63d2a */
        case 3: lvl += 2; break;                    /* adds r5,#2 @0x63d2e */
        case 2:
        case 4: lvl += 3; break;                    /* adds r5,#3 @0x63d32 */
        }
        lvl &= 0xffff;
        atk = 4 * lvl / 3 + 0x21;                   /* idiv + add @0x63d3e-4c */
        {
            unsigned int lvl2 = (unsigned int)lvl * (unsigned int)lvl;
            int num = (int)(0x23u * lvl2);          /* muls wrap 32-bit @0x63d52 */
            atk += num / 625;                       /* idiv @0x63d58 */
        }
        atk &= 0xffff;
        dst[0x16] = (unsigned char)atk;             /* strh [r4,#0x16] @0x63d62 */
        dst[0x17] = (unsigned char)(atk >> 8);
        tipo = (signed char)ITEM_DATA[id * 9];      /* ldrsb @0x63d68 */
        if (tipo >= 0 && tipo <= 8) {               /* bhi @0x63d6c -> 0x63e8e */
            int a = (short)atk;                     /* lsls/asrs @0x63d6e */
            int a2;
            switch (tipo) {                         /* case_uqi @0x63d74
                                                     * (08 05 0a 0d 10 12 1f 2c 3b) */
            case 0:                                 /* 0x63d84: 90% */
                a = a - a / 10;
                break;
            case 1:                                 /* 0x63d7e: +3%, 85% */
                a2 = a + 3 * a / 100;
                dst[0x16] = (unsigned char)a2; dst[0x17] = (unsigned char)(a2 >> 8);
                a = a2 - 15 * a2 / 100;
                break;
            case 2:                                 /* 0x63d88: +2%, 95% */
                a2 = a + a / 50;
                dst[0x16] = (unsigned char)a2; dst[0x17] = (unsigned char)(a2 >> 8);
                a = a2 - a2 / 20;
                break;
            case 3:                                 /* 0x63d8e: +5%, 85% */
                a2 = a + a / 20;
                dst[0x16] = (unsigned char)a2; dst[0x17] = (unsigned char)(a2 >> 8);
                a = a2 - 15 * a2 / 100;
                break;
            case 4:                                 /* 0x63d94: 46%, 85% */
                a2 = a + 46 * a / 100;
                dst[0x16] = (unsigned char)a2; dst[0x17] = (unsigned char)(a2 >> 8);
                a = a2 - 15 * a2 / 100;
                break;
            case 5:                                 /* 0x63d98: 48%, 95% */
                a2 = a + 48 * a / 100;
                dst[0x16] = (unsigned char)a2; dst[0x17] = (unsigned char)(a2 >> 8);
                a = a2 - a2 / 20;
                break;
            case 6:                                 /* 0x63db2: 49%, 80% */
                a2 = a + 49 * a / 100;
                dst[0x16] = (unsigned char)a2; dst[0x17] = (unsigned char)(a2 >> 8);
                a = a2 - a2 / 5;
                break;
            case 7:                                 /* 0x63dcc: 27%, 85% */
                a2 = a + 27 * a / 100;
                dst[0x16] = (unsigned char)a2; dst[0x17] = (unsigned char)(a2 >> 8);
                a = a2 - 15 * a2 / 100;
                break;
            case 8:                                 /* 0x63dea: +4%, 90% */
                a2 = a + a / 25;
                dst[0x16] = (unsigned char)a2; dst[0x17] = (unsigned char)(a2 >> 8);
                a = a2 - a2 / 10;
                break;
            }
            dst[0x14] = (unsigned char)a;           /* strh [r4,#0x14] @0x63e08 */
            dst[0x15] = (unsigned char)(a >> 8);
        }
    } else if (wt == 1) {
        /* armor (tabla @0x63e2a = 0d 04 27 27 27 21 1e 17) */
        tipo = (signed char)ITEM_DATA[id * 9];
        if ((unsigned)(tipo - 9) <= 7u) {           /* subs 9/cmp 7/bhi */
            switch (tipo) {
            case 9:                                 /* 0x63e44 */
                dst[0x14] = (unsigned char)(lvl + 6);
                dst[0x15] = (unsigned char)((lvl + 6) >> 8);
                r = lvl / 10 + 5;
                dst[0x16] = (unsigned char)r; dst[0x17] = (unsigned char)(r >> 8);
                break;
            case 10:                                /* 0x63e32 */
                r = 9 * lvl / 10 + 4;
                dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
                dst[0x16] = 0; dst[0x17] = 0;
                break;
            case 11:
            case 12:
            case 13:                                /* 0x63e78 */
                r = 6 * lvl / 10 + 3;
                dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
                dst[0x16] = 0; dst[0x17] = 0;
                break;
            case 14:                                /* 0x63e6c */
                r = ((short)lvl + 10) * 2;
                dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
                dst[0x16] = 0; dst[0x17] = 0;
                break;
            case 15:                                /* 0x63e66 */
                r = lvl * 10;
                dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
                dst[0x16] = 0; dst[0x17] = 0;
                break;
            case 16:                                /* 0x63e58 */
                r = lvl / 5 + 1;
                dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
                dst[0x16] = 0; dst[0x17] = 0;
                break;
            }
        }
    }
    if (wt == -1)                                   /* 0x63e8e-9a */
        return;

    /* --- bono salvaje @0x63e9c..0x63f7c (dice = nº de opciones a asignar) */
    dice = 0;                                       /* movs r7,#0 @0x63ea0 */
    tipo = (signed char)dst[0x12];                  /* ldrsb @0x63e9e */
    switch (tipo) {                                 /* subs 1/lsr 30/case_uqi
                                                     * @0x63eac (0e 1f 29 45) */
    case 1: {                                       /* 0x63ec8 */
        int q;
        dice = rng_get(2) + 1;
        q = (short)(dst[0x16] | (dst[0x17] << 8)) / 100;
        r = (short)(dst[0x14] | (dst[0x15] << 8));
        r = (short)r / 100;
        r = (short)rng_get(r);
        r += (unsigned short)(dst[0x14] | (dst[0x15] << 8));
        dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
        r = (unsigned short)q;
        r = rng_get(r);
        r += (unsigned short)(dst[0x16] | (dst[0x17] << 8));
        dst[0x16] = (unsigned char)r; dst[0x17] = (unsigned char)(r >> 8);
        break;
    }
    case 2:                                         /* 0x63eea */
    case 4: {                                       /* 0x63f36 (via 0x63f48) */
        int d14, d16, q;
        dice = rng_get((tipo == 2) ? 3 : 3) + ((tipo == 2) ? 3 : 1);
        d16 = (short)(dst[0x16] | (dst[0x17] << 8));
        q = d16 * 3 / 100;
        d14 = (unsigned short)(dst[0x14] | (dst[0x15] << 8));
        r = (short)d14 * 3 / 100;
        r = (short)rng_get(r);
        r += (unsigned short)(dst[0x14] | (dst[0x15] << 8));
        dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
        r = (unsigned short)q;
        r = rng_get(r);
        r += (unsigned short)(dst[0x16] | (dst[0x17] << 8));
        dst[0x16] = (unsigned char)r; dst[0x17] = (unsigned char)(r >> 8);
        break;
    }
    case 3: {                                       /* 0x63efe */
        int q;
        q = (short)(dst[0x16] | (dst[0x17] << 8)) / 50;
        r = (short)(dst[0x14] | (dst[0x15] << 8)) / 50;
        r = (short)rng_get(r);
        r += (unsigned short)(dst[0x14] | (dst[0x15] << 8));
        dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
        r = (unsigned short)q;
        r = rng_get(r);
        r += (unsigned short)(dst[0x16] | (dst[0x17] << 8));
        dst[0x16] = (unsigned char)r; dst[0x17] = (unsigned char)(r >> 8);
        dice = 0;                                   /* movs r7,#0 @0x63f32 */
        break;
    }
    }

    /* --- cap arma @0x63f80..0x63f9a --- */
    if (item_get_weapon_type(id) == 0) {            /* bl 0x63894 @0x63f84 */
        short d14 = (short)(dst[0x14] | (dst[0x15] << 8));
        short d16 = (short)(dst[0x16] | (dst[0x17] << 8));
        if (d14 >= d16) {                           /* blt skip @0x63f92 */
            r = (dst[0x16] | (dst[0x17] << 8)) - 1; /* subs r2,#1 @0x63f96 */
            dst[0x14] = (unsigned char)r; dst[0x15] = (unsigned char)(r >> 8);
        }
    }

    /* --- slots ocupados @0x63f9c..0x63fb6 (5 bytes, +0x1d excluido) --- */
    assigned = 0;
    for (k = 0; k < 5; k++) {
        if ((signed char)dst[0x18 + k] != -1)
            assigned++;
    }

    /* --- loop de opciones @0x63fc6..0x64226 --- */
    wt = item_get_weapon_type(id);                  /* bl 0x63894 @0x63fbc */
    if (wt == 0) {
        tab = WEAPON_TYPE_OPTION_DATA;              /* pool @0x63fd0 */
        i = 0;
        opt_id = 0;                                 /* movs r5,#0 @0x640ac */
        bound = (signed char)dice;
        while ((signed char)i < bound) {            /* bge 0x640c4 @0x640b2 */
            int n, roll, j, hit;
            switch (dst[0x12]) {                    /* case_uqi @0x63fd4 */
            case 1: opt_id = rng_get(8); break;     /* movs r0,#8 @0x63fd8 */
            case 2: opt_id = rng_get(14); break;    /* movs r0,#0xe @0x63fdc */
            case 3:
            case 4: opt_id = rng_get(18); break;    /* movs r0,#0x12 @0x63fe0 */
            default: break;                         /* bhi: r5 sin cambiar */
            }
            n = (short)(dst[0x10] | (dst[0x11] << 8)) / 10 + 1;
            roll = (unsigned char)rng_get(n);       /* (u8) @0x64010-12 */
            n = (short)(dst[0x10] | (dst[0x11] << 8)) / 10 + 1;
            {                                       /* max(roll, n/2) @0x64016-28 */
                int half = n / 2;
                if ((signed char)roll < half)
                    roll = (unsigned char)half;
            }
            hit = 0;
            for (j = 0; (signed char)j < (signed char)assigned; j++) {
                if ((signed char)dst[0x18 + j] ==
                    (signed char)tab[2 * opt_id]) { /* ldrsb cmp @0x64054-64 */
                    int val = (short)(dst[0x1e + 2 * j] | (dst[0x1f + 2 * j] << 8)) +
                              (signed char)tab[2 * opt_id + 1] * (signed char)roll;
                    dst[0x1e + 2 * j] = (unsigned char)val;
                    dst[0x1f + 2 * j] = (unsigned char)(val >> 8);
                    hit = 1;
                    break;
                }
            }
            if (!hit) {
                int val = (signed char)tab[2 * opt_id + 1] * (signed char)roll;
                dst[0x18 + i] = tab[2 * opt_id];    /* strb @0x641e0 */
                val &= 0xffff;
                dst[0x1e + 2 * i] = (unsigned char)val;
                dst[0x1f + 2 * i] = (unsigned char)(val >> 8);
                if (val == 0)                       /* lsls Z @0x641ec */
                    val = 1;                        /* movs r3,#1 @0x64092 */
                dst[0x1e + 2 * i] = (unsigned char)val;
                dst[0x1f + 2 * i] = (unsigned char)(val >> 8);
                assigned++;                         /* adds r6,#1 @0x64096 */
            }
            i++;                                    /* adds r3,#1 @0x6409c */
        }
    } else if (wt == 1) {
        tab = ARMOR_TYPE_OPTION_DATA;               /* pool @0x640fe */
        i = 0;
        opt_id = 0;
        bound = (signed char)dice;
        while ((signed char)i < bound) {            /* bge 0x64224 @0x641ba */
            int n, roll, j, hit;
            switch (dst[0x12]) {                    /* case_uqi @0x640e0 */
            case 1: opt_id = rng_get(7); break;     /* movs r0,#7 @0x640e4 */
            case 2: opt_id = rng_get(14); break;    /* movs r0,#0xe @0x640e8 */
            case 3:
            case 4: opt_id = rng_get(18); break;    /* movs r0,#0x12 @0x640ec */
            default: break;
            }
            n = (short)(dst[0x10] | (dst[0x11] << 8)) / 10 + 1;
            roll = (unsigned char)rng_get(n);
            n = (short)(dst[0x10] | (dst[0x11] << 8)) / 10 + 1;
            {
                int half = n / 2;
                if ((signed char)roll < half)
                    roll = (unsigned char)half;
            }
            hit = 0;
            for (j = 0; (signed char)j < (signed char)assigned; j++) {
                if ((signed char)dst[0x18 + j] ==
                    (signed char)tab[2 * opt_id]) { /* @0x64100-10 */
                    int val = (short)(dst[0x1e + 2 * j] | (dst[0x1f + 2 * j] << 8)) +
                              (signed char)tab[2 * opt_id + 1] * (signed char)roll;
                    dst[0x1e + 2 * j] = (unsigned char)val;
                    dst[0x1f + 2 * j] = (unsigned char)(val >> 8);
                    hit = 1;
                    break;
                }
            }
            if (!hit) {
                int val = (signed char)tab[2 * opt_id + 1] * (signed char)roll;
                dst[0x18 + i] = tab[2 * opt_id];    /* @0x641de */
                val &= 0xffff;
                dst[0x1e + 2 * i] = (unsigned char)val;
                dst[0x1f + 2 * i] = (unsigned char)(val >> 8);
                if (val == 0)
                    val = 1;                        /* @0x64092 */
                dst[0x1e + 2 * i] = (unsigned char)val;
                dst[0x1f + 2 * i] = (unsigned char)(val >> 8);
                assigned++;
            }
            i++;
        }
    }
}

/* setItem @0x64230 (ELF, Thumb, verificado con capstone):
 *   push {r0,r1,r2,r4-r7,lr}; r4 = out; r7 = id; [sp,#4] = param_3
 *   r6 = getWeaponItemType(id)                            (bl 0x63894)
 *   if (r6 != -1)                                         (0x64240/42)
 *       setItemLevel(out, id, param_3,
 *                    (s16)ITEM_OPTION_DATA[id*0x1a + 6])  (0x64244..5a;
 *                    GOT ELF 0x795f0 -> 0xe7bc2, stride 0x1a = 868*0x1a)
 *       return                                            (0x6425e)
 *   rama no-weapon, en el orden exacto del asm:
 *     0x64262 *(short*)(out+0x02) = 1
 *     0x64268 *(short*)(out+0x00) = (short)id
 *     0x6427a strcpy(out+0x2a, ITEM_NAME + id*0x2d)  (blx 0x1ad28)
 *     0x64276 *(short*)(out+0x10) = 0
 *     0x64288 *(out+0x12) = (u8)param_3   (ldr r0,[sp,#4])
 *     0x64284 *(out+0x04) = 0
 *     0x64296/98/9a *(short*)(out+0x06/08/0a) = r6 = -1
 *     0x6429c *(out+0x0c) = 0
 *     0x6429e *(short*)(out+0x0e) = 0
 *     0x642a2 r2 = ITEM_DATA[id*9 + 1]   (pool 0x1504e @0x64286 + PC 0x64292
 *                                         -> GOT ELF 0x792e0 -> 0xeeaf0)
 *     0x642a4/6 *(short*)(out+0x14/0x16) = -1
 *     0x642a8 *(out+0x12) = r2           (sobrescribe el param_3)
 *     0x642aa..b4 *(out+0x18..0x1d) = r6 = 0xff
 *     0x642b6..c0 *(short*)(out+0x1e..0x28) = 0
 *   Bytes 0x05, 0x0d y 0x13 quedan sin tocar. */
void item_set(unsigned char *out, int id, int param_3)
{
    int wt = item_get_weapon_type(id);
    if (wt != -1) {
        /* rama weapon: setItemLevel(out, id, param_3,
         *   (s16)ITEM_OPTION_DATA[id*0x1a + 6]) @0x64244..5a (ldrsh) */
        item_set_level(out, id, param_3,
                       (short)(ITEM_OPTION_DATA[id * 0x1a + 6] |
                               (ITEM_OPTION_DATA[id * 0x1a + 7] << 8)));
        return;
    }
    ItemRefFull *it = (ItemRefFull *)out;
    it->f_02 = 1;
    it->id = (short)id;
    strcpy(it->name, ITEM_NAME[id]);
    it->f_10 = 0;
    it->f_12 = (unsigned char)param_3;
    it->f_04 = 0;
    it->f_06 = -1;
    it->f_08 = -1;
    it->f_0a = -1;
    it->f_0c = 0;
    it->f_0e = 0;
    {
        unsigned char b1 = ITEM_DATA[id * 9 + 1];
        it->f_14 = -1;
        it->f_16 = -1;
        it->f_12 = b1;
    }
    {
        int i;
        for (i = 0; i < 6; i++)
            it->f_18[i] = 0xff;
        for (i = 0; i < 6; i++)
            it->f_1e[i] = 0;
    }
}

/* checkBlockSocketItem @0x642d0 (ELF, Thumb, verificado con capstone):
 *   r4 = rec
 *   subs r0,#0; beq 0x64314            -> rec == NULL: return r0 = 0
 *   id = (s16)rec[0]                   (ldrsh [r4] @0x642dc)
 *   type = (s8)ITEM_DATA[id*9]         (ldrsb [r2,r3] @0x642e6; GOT 0x792e0)
 *   if (checkEquipItem(type) == 0)     (bl 0x63b3c @0x642e8; beq 0x64314)
 *       return r0 = 0
 *   sockets = (s8)rec[4]               (ldrsb [r4,#4] @0x64304)
 *   lim = (s16)ITEM_OPTION_DATA[id*0x1a + 0x18]   (r2 = id*0x1a muls
 *       @0x642f8; GOT 0x795f0 -> 0xe7bc2; ldrsh [r3,0x18] @0x64308)
 *   r0 = 1 @0x642fe; cmp r2,r3 @0x6430a; blt 0x64310 -> 1; si no r0 = 0
 *   return (u8)r0                      (lsls/lsrs 0x18 @0x64310-2) */
int item_check_block_socket(const unsigned char *rec)
{
    int id, sockets, lim;

    if (rec == 0)
        return 0;
    id = (short)(rec[0] | (rec[1] << 8));
    if (item_check_equip((unsigned char)ITEM_DATA[id * 9]) == 0)
        return 0;
    sockets = (signed char)rec[4];
    lim = (short)(ITEM_OPTION_DATA[id * 0x1a + 0x18] |
                  (ITEM_OPTION_DATA[id * 0x1a + 0x19] << 8));
    if (sockets < lim)
        return 1;
    return 0;
}

/* checkEmptySocketItem @0x64320 (ELF, Thumb, verificado con capstone):
 *   r4 = rec
 *   subs r0,#0; beq 0x64364            -> rec == NULL: return r0 = 0
 *   id = (s16)rec[0]                   (ldrsh [r4] @0x6432a)
 *   cmp r2, r0 (0); blt 0x64364        -> id < 0: return r0 = 0
 *   type = (s8)ITEM_DATA[id*9]         (ldrsb [r2,r3] @0x6433c)
 *   if (checkEquipItem(type) == 0)     (bl 0x63b3c @0x6433e; beq 0x64364)
 *       return r0 = 0
 *   n = (s8)rec[4]                     (ldrsb [r4,#4] @0x64348)
 *   loop k = 0..n-1 (b cond 0x6435a primero; adds r4,#2 @0x6434e +
 *   ldrsh r1,[r4,#4] @0x64352 -> slot = (s16)rec[6 + 2k]):
 *       slot < 0 -> return 1           (blt 0x64362 @0x64356)
 *   agotado -> return 0                (movs r0,#0 @0x6435e) */
int item_check_empty_socket(unsigned char *rec)
{
    int id, n, k;
    unsigned char *p;

    if (rec == 0)
        return 0;
    id = (short)(rec[0] | (rec[1] << 8));
    if (id < 0)
        return 0;
    if (item_check_equip((unsigned char)ITEM_DATA[id * 9]) == 0)
        return 0;
    n = (signed char)rec[4];
    p = rec;
    for (k = 0; k < n; k++) {
        short slot;

        p += 2;
        slot = (short)(p[4] | (p[5] << 8));
        if (slot < 0)
            return 1;
    }
    return 0;
}

/* getWeaponStylePointIdx @ELF 0x5b84c..0x5b872 (Thumb, verificado con
 * capstone en u283; contract_inventario §13.3). El binario ignora r0:
 * lee w = (u8)*(*(0x7a9a4)) (puntero runtime, init -1 en .data); (s8)w
 * < 0 -> -1 @0x5b86e; base = *(0x79c6c) = 0x11c5a2; return
 * (s8)(u8)(base[(s8)w] + 5*w) (ldrb [base, w] + adds 5*v @0x5b864-6a).
 * Globals inyectados: weapon_ptr = valor del puntero runtime,
 * style_table = 0x11c5a2. */
int item_weapon_style_point_idx(const unsigned char *weapon_ptr,
                                const unsigned char *style_table)
{
    int w = weapon_ptr[0];              /* (u8)*r3 @0x5b85c */

    if ((signed char)w < 0)             /* cmp @0x5b860-4 */
        return -1;
    return (signed char)(unsigned char)
        (style_table[(signed char)w] + 5 * w);
}
