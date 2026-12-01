/* shop.c — unidad 1: shopKey @ELF 0x36f00..0x374bc (Ghidra 0x46f00).
 * Cada bloque cita su target ELF. "EXIT" = epilogo @0x374bc (pop).
 * Cola @0x3745c (`strb r3,[r2]`) y modular @0x371b6 inlined.
 * Estructura y sustituciones: shop.h + docs/contract_shop.md.
 */
#include "shop.h"

#include <stdlib.h>

/* Limite del tab1 cursor+/lateral+: (int)(cnt<<0x18) >> 0x16 (asrs
 * aritmetico @0x3708c..0x3708e / @0x37196..0x37198). */
static int shop_scaled_cnt(int cnt)
{
    return (int)((uint32_t)(uint8_t)cnt << 24) >> 22;
}

Shop *shop_init(void)
{
    Shop *s = calloc(1, sizeof *s);
    return s;
}

void shop_free(Shop *s)
{
    free(s);
}

/* play @0x68a20, cola unica @0x373f0: play(r0, r1=0). */
static void do_play(Shop *s, int id, int flag)
{
    s->play_count++;
    s->last_play_id = id;
    s->last_play_flag = flag;
}

/* setButtonInfoIndex @0x39b5c (bl @0x372a6/0x372f0/0x37326/0x37370):
 * *(int*)0x10eb04 = v (slot ELF 0x79684). */
static void set_button_info_index(Shop *s, int v)
{
    s->g_10eb04 = v;
}

/* setDrawItemInfoStartY @0x39e04 (bl @0x372ac, solo tab1):
 * *(int*)0x10eaf8 = v (slot ELF 0x79694). */
static void set_draw_item_info_start_y(Shop *s, int v)
{
    s->g_10eaf8 = v;
}

/* setDrawItemInfoStartY2 @0x3cba0 (bl @0x372f6/0x3732c/0x37376):
 * *(int*)0x10eaf0 = v. */
static void set_draw_item_info_start_y2(Shop *s, int v)
{
    s->g_10eaf0 = v;
}

/* setGameStatusGamePlaying @0x5a8c4 (bl @0x373b8 y @0x373e2): r0 = 1 en
 * ambas ramas del EXIT. Hook: el original escribe 4 globals del motor
 * de escena + GL_SetFontType (no porteados); se registra la llamada. */
static void set_game_status_game_playing(Shop *s, int v)
{
    s->ssgp_count++;
    s->ssgp_last_v = v;
    if (s->set_game_status_game_playing)
        s->set_game_status_game_playing(v);
}

/* setGamePlayStatus @0x32850 (bl @0x373e8): *(int*)0x106758 = p;
 * *(u8*)0x10ea41 = 0x19; p==4 -> setUnitStatus (inalcanzable desde
 * shopKey, p = tab ∈ {1,2}; hook documentado). */
static void set_game_play_status(Shop *s, int p)
{
    s->set_play_status_count++;
    s->set_play_status_106758 = p;
    s->status_10ea41 = 0x19;
    if (p == 4 && s->set_unit_status)
        s->set_unit_status(p, 0, 0x19, p, 0);
}

/* Escritura modular @0x371b6..0x371c8 + cola @0x3745c:
 * r3 = v & 0x8000000f; si < 0: r3 = ((r3-1) | 0xfffffff0) + 1;
 * *0x10ea3e = (u8)r3. v = (s8) del cursor leido. */
static void write_modular(Shop *s, int v)
{
    int r = v & (int)0x8000000f;

    if (r < 0)
        r = ((r - 1) | (int)0xfffffff0) + 1;
    s->g_10ea3e = (uint8_t)r;
}

/* shopKey @ELF 0x36f00 (push {r3,r4,r5,r6,lr}). */
void shop_key(Shop *s)
{
    int page = (int8_t)s->g_10ea3a;             /* ldrb+sxtb @0x36f0a..0e */
    int cnt;
    const uint8_t *base;
    int st;
    int kc;
    int tab;
    uint8_t sel;

    if (page == 1) {                            /* @0x36f36 */
        int v = (int8_t)s->g_122e06;            /* ldrb+sxtb @0x36f3a..3e */

        v = (v + (v >> 31 >> 30)) >> 2;         /* div4 aritmetica */
        cnt = (uint8_t)v;                       /* u8 mask @0x36f64..66 */
        base = s->items_122e08;                 /* @0x36f4c..0x36f68 */
    } else if (page == 2) {                     /* @0x36f50 */
        int v = (int8_t)s->g_120644;            /* @0x36f54..58 */

        v = (v + (v >> 31 >> 30)) >> 2;
        cnt = (uint8_t)v;
        base = s->items_120646;                 /* @0x36f62..68 */
    } else if (page == 0) {                     /* @0x36f1c */
        int v = (int8_t)s->g_123b48;            /* @0x36f20..24 */

        v = (v + (v >> 31 >> 30)) >> 2;
        cnt = (uint8_t)v;
        base = s->items_123b4a;                 /* @0x36f32..0x36f68 */
    } else {                                    /* @0x36f6c */
        cnt = 0;
        base = NULL;
    }

    /* Gates @0x36f70..0x36f9e. */
    st = s->g_10eddc;                           /* ldr r3,[r1] @0x36f74 */
    if (st == 1) {                              /* @0x36f76..78 */
        if (s->button_info_window_key)          /* bl 0x350f4 @0x36f84 */
            s->button_info_window_key();
        s->button_info_window_key_count++;
        return;                                 /* b 0x374bc @0x36f88 */
    }
    if (st != 2 && st != 0)                     /* @0x36f7a..0x36f82 */
        return;
    if (s->bkey_1066f8 == NULL || *s->bkey_1066f8 == 0)
        return;                                 /* @0x36f8e..0x36f94 */
    s->g_10eddc = 0;                            /* str r3,[r1] @0x36f98 */
    if (s->keycode_1066f4 == NULL)
        return;                                 /* AVISO: slot siempre valido */
    kc = *s->keycode_1066f4;                    /* ldr r3,[r3] @0x36f9e */

    /* Dispatcher @0x36fa0..0x37008. */
    if (kc == 0x30 || kc == -0x10 || kc == 0x10) {      /* -> @0x37380 */
        /* EXIT-salir. tab1 @0x37396 / tab2 @0x373c0. */
        tab = (int8_t)s->g_10ea3b;
        if (tab != 1 && tab != 2)
            return;                             /* b 0x374bc @0x37392 */
        s->g_10ea3e = 0;                        /* strb #0 @0x3739e/0x373c8 */
        s->g_10ea51 = 0;                        /* @0x373a4/0x373ce */
        s->g_10ea4f = 0;                        /* @0x373aa/0x373d4 */
        s->g_10ea4b = 0;                        /* @0x373b0/0x373da */
        s->g_10ea4a = 0;                        /* @0x373b6/0x373e0 */
        /* r0 = 1 en AMBAS ramas: tab1 pasa r6=tab=1 @0x3739a; tab2 hace
         * movs r0,#1 @0x373c4. */
        set_game_status_game_playing(s, 1);     /* bl 0x4a8c4 @0x373b8/e2 */
        set_game_play_status(s, tab);           /* bl 0x22850 @0x373e8,
                                                   r0 = tab (1 o 2) */
        do_play(s, 0x1c, 0);                    /* movs r0,#0x1c @0x373ec */
        return;                                 /* b 0x374bc @0x373f4 */
    }
    if (kc == -3 || kc == 0x34) {               /* -> @0x370fc */
        /* Cursor- (decremento con guard >0). */
        tab = (int8_t)s->g_10ea3b;              /* @0x37100..04 */
        if (tab == 1) {                         /* @0x37112 */
            if (s->g_10ea51 > 0)                /* lsls#0x18 + ble @0x37118..1c */
                s->g_10ea51--;                  /* subs+strb @0x3711e..20 */
            write_modular(s, (int8_t)s->g_10ea51); /* 0x37122 -> 0x371b6 */
            return;
        }
        if (tab != 2)                           /* b 0x374bc @0x3710e */
            return;
        /* tab2 @0x3712c: decrementa 0x10ea3d si (s8)>0 y el puntero
         * seleccionado -1 SIEMPRE (cola 0x3747a sin guard). */
        sel = s->g_11c918;
        if (sel == 3) {
            if ((int8_t)s->g_10ea3d > 0)        /* lsls#0x18 bgt @0x37140..44 */
                s->g_10ea3d--;                  /* @0x37148..4a */
            s->g_10ea4b = (uint8_t)(s->g_10ea4b - 1); /* @0x37176..7c */
        } else if (sel == 4) {
            if ((int8_t)s->g_10ea3d > 0)
                s->g_10ea3d--;
            s->g_10ea4a = (uint8_t)(s->g_10ea4a - 1);
        } else {
            if ((int8_t)s->g_10ea3d > 0)
                s->g_10ea3d--;
            s->g_10ea4f = (uint8_t)(s->g_10ea4f - 1);
        }
        return;                                 /* b 0x374bc @0x3747c */
    }
    if (kc == -5 || kc == 0x35 || kc == 0x37) { /* -> @0x37278 ACCION */
        int idx;
        int item;

        tab = (int8_t)s->g_10ea3b;              /* @0x3727c..80 */
        if (tab == 1) {                         /* @0x3728e */
            idx = (int8_t)s->g_10ea51;          /* ldrsb @0x37296 */
            /* ldrsh [idx*0x6a, r5] @0x3729a. Con base NULL (page
             * invalida, cnt=0) el original leeria la direccion absoluta
             * idx*0x6a; el port lee 0 (sustitucion documentada) y el
             * puntero escrito en 0x10ea58 es idx*0x6a. */
            item = base ? (int16_t)(base[idx * 0x6a] |
                                    (base[idx * 0x6a + 1] << 8)) : 0;
            if (item < 0)                       /* cmp r2,#0 bge @0x3729c */
                return;                         /* b 0x374bc @0x372a0 */
            s->g_10eddc = 1;                    /* str r3,[r1] @0x372a2 */
            set_button_info_index(s, 0);        /* bl 0x29b5c @0x372a6 */
            set_draw_item_info_start_y(s, 0x3e); /* bl 0x29e04 @0x372ac */
            s->g_10ea58 = (int)(size_t)base + idx * 0x6a; /* str r5,[r3]
                                                            * @0x372bc */
            return;                             /* b 0x374bc @0x372be */
        }
        if (tab != 2)                           /* b 0x374bc @0x3728a */
            return;
        /* tab2 @0x372c0. */
        sel = s->g_11c918;
        if (sel == 3) {                         /* @0x372d4 */
            idx = (int8_t)s->g_10ea4b;          /* ldrsb @0x372dc */
            if (idx < (int8_t)s->g_11d9ef) {    /* cmp+bge @0x372e6 */
                s->g_10eddc = 1;                /* @0x372ea..ec */
                set_button_info_index(s, 0);    /* @0x372f0 */
                set_draw_item_info_start_y2(s, 0x3e); /* bl 0x2cba0 @0x372f6 */
                s->g_10ea58 = idx * 0x6a + s->g_11d9f0; /* @0x3733e..42 */
            }
        } else if (sel == 4) {                  /* @0x3730a */
            idx = (int8_t)s->g_10ea4a;
            if (idx < (int8_t)s->g_11ccad) {
                s->g_10eddc = 1;
                set_button_info_index(s, 0);
                set_draw_item_info_start_y2(s, 0x3e);
                s->g_10ea58 = idx * 0x6a + s->g_11ccae;
            }
        } else {                                /* @0x37346 */
            s->g_11c944 = s->g_11c938;          /* ldr/str @0x3734e..50 */
            if ((int8_t)s->g_10ea4f < (int8_t)s->g_11c941) { /* @0x37366 */
                s->g_10eddc = 1;                /* @0x3736a..6e */
                set_button_info_index(s, 0);    /* @0x37370 */
                set_draw_item_info_start_y2(s, 0x3e); /* @0x37376 */
            }
        }
        do_play(s, 0x1b, 0);                    /* TODAS -> play @0x3737a */
        return;
    }
    if (kc == -4 || kc == 0x36) {               /* -> @0x3717e cursor+ */
        tab = (int8_t)s->g_10ea3b;              /* @0x37182..86 */
        if (tab == 1) {                         /* @0x37194 */
            /* guard: (s8)cursor < ((int)(cnt<<0x18)>>0x16) - 1. */
            if ((int8_t)s->g_10ea51 < shop_scaled_cnt(cnt) - 1)
                s->g_10ea51++;                  /* adds+strb @0x371a8..aa */
            write_modular(s, (int8_t)s->g_10ea51); /* 0x371ac -> 0x371b6 */
            return;
        }
        if (tab != 2)                           /* b 0x374bc @0x37190 */
            return;
        /* tab2 @0x37220: 0x10ea3d += 1 si (s8)<=14; seleccionado += 1
         * SIEMPRE (cola 0x3747a). */
        sel = s->g_11c918;
        if (sel == 3) {
            if ((int8_t)s->g_10ea3d <= 0x0e)    /* cmp #0xe ble @0x37238 */
                s->g_10ea3d++;                  /* @0x3723e..40 */
            s->g_10ea4b = (uint8_t)(s->g_10ea4b + 1); /* @0x37270..76 */
        } else if (sel == 4) {
            if ((int8_t)s->g_10ea3d <= 0x0e)
                s->g_10ea3d++;
            s->g_10ea4a = (uint8_t)(s->g_10ea4a + 1);
        } else {
            if ((int8_t)s->g_10ea3d <= 0x0e)
                s->g_10ea3d++;
            s->g_10ea4f = (uint8_t)(s->g_10ea4f + 1);
        }
        return;
    }
    if (kc == -1 || kc == 0x32) {               /* -> @0x3700a lateral- */
        tab = (int8_t)s->g_10ea3b;              /* @0x3700e..12 */
        if (tab == 1) {                         /* @0x37020 */
            if ((int8_t)s->g_10ea51 > 3)        /* cmp #3 ble @0x3702c */
                s->g_10ea51 = (uint8_t)(s->g_10ea51 - 4); /* @0x37120 */
            write_modular(s, (int8_t)s->g_10ea51); /* 0x37122 -> 0x371b6 */
            return;
        }
        if (tab != 2)                           /* b 0x374bc @0x3701c */
            return;
        /* tab2 @0x37034: 0x10ea3d -= 4 si (s8)>3; seleccionado -= 4
         * solo si (s8)>3 (ble 0x37072 -> pop SIN escribir). */
        sel = s->g_11c918;
        if (sel == 3) {
            if ((int8_t)s->g_10ea3d > 3)        /* @0x3703c..44 */
                s->g_10ea3d = (uint8_t)(s->g_10ea3d - 4);
            if ((int8_t)s->g_10ea4b > 3)        /* @0x37066..70 */
                s->g_10ea4b = (uint8_t)(s->g_10ea4b - 4); /* @0x3747a */
        } else if (sel == 4) {
            if ((int8_t)s->g_10ea3d > 3)
                s->g_10ea3d = (uint8_t)(s->g_10ea3d - 4);
            if ((int8_t)s->g_10ea4a > 3)
                s->g_10ea4a = (uint8_t)(s->g_10ea4a - 4);
        } else {
            if ((int8_t)s->g_10ea3d > 3)
                s->g_10ea3d = (uint8_t)(s->g_10ea3d - 4);
            if ((int8_t)s->g_10ea4f > 3)
                s->g_10ea4f = (uint8_t)(s->g_10ea4f - 4);
        }
        return;                                 /* b 0x374bc @0x37072 */
    }
    if (kc == -2 || kc == 0x38) {               /* -> @0x37074 lateral+ */
        tab = (int8_t)s->g_10ea3b;              /* @0x37078..7c */
        if (tab == 1) {                         /* @0x3708a */
            /* guard: (s8)cursor < ((int)(cnt<<0x18)>>0x16) - 4. */
            if ((int8_t)s->g_10ea51 < shop_scaled_cnt(cnt) - 4)
                s->g_10ea51 = (uint8_t)(s->g_10ea51 + 4); /* @0x371aa */
            write_modular(s, (int8_t)s->g_10ea51); /* 0x371ac */
            return;
        }
        if (tab != 2)                           /* b 0x374bc @0x37086 */
            return;
        /* tab2 @0x370a4: 0x10ea3d += 4 si (s8)<=11; seleccionado += 4
         * SIEMPRE (cola 0x3747a). */
        sel = s->g_11c918;
        if (sel == 3) {
            if ((int8_t)s->g_10ea3d <= 0x0b)    /* cmp #0xb ble @0x370bc */
                s->g_10ea3d = (uint8_t)(s->g_10ea3d + 4); /* @0x370c2..c4 */
            s->g_10ea4b = (uint8_t)(s->g_10ea4b + 4); /* @0x370e2..e6 */
        } else if (sel == 4) {
            if ((int8_t)s->g_10ea3d <= 0x0b)
                s->g_10ea3d = (uint8_t)(s->g_10ea3d + 4);
            s->g_10ea4a = (uint8_t)(s->g_10ea4a + 4);
        } else {
            if ((int8_t)s->g_10ea3d <= 0x0b)
                s->g_10ea3d = (uint8_t)(s->g_10ea3d + 4);
            s->g_10ea4f = (uint8_t)(s->g_10ea4f + 4);
        }
        return;                                 /* b 0x374bc @0x3747c */
    }
    if (kc == 0x23) {                           /* -> @0x3747e pagina+ */
        int count;

        if (s->g_10e9d2 != 0)                   /* ldrb+cmp @0x37482..86 */
            return;
        /* El count se lee RAW (s8), SIN dividir entre 4 @0x374a6..aa. */
        if (page == 1)                          /* @0x3748a..9e */
            count = (int8_t)s->g_122e06;
        else if (page == 2)
            count = (int8_t)s->g_120644;
        else if (page == 0)
            count = (int8_t)s->g_123b48;
        else
            count = 0;                          /* movs r3,#0 @0x37490 */
        /* guard: (s8)cursor < (s8)count - 0x10 @0x374b0..b6. */
        if ((int8_t)s->g_10ea51 < count - 0x10)
            s->g_10ea51 = (uint8_t)(s->g_10ea51 + 0x10); /* @0x374b8..ba */
        return;
    }
    if (kc == 0x2a) {                           /* -> @0x37460 pagina- */
        if (s->g_10e9d2 != 0)                   /* @0x37464..68 */
            return;
        if ((int8_t)s->g_10ea51 > 0x0f)         /* cmp #0xf ble @0x37474 */
            s->g_10ea51 = (uint8_t)(s->g_10ea51 - 0x10); /* @0x37478..7a */
        return;
    }
    if (kc == 0x33) {                           /* -> @0x373f6 modo */
        if (s->g_10e9d2 != 0)                   /* ldrb [r2]+cmp @0x373f6 */
            return;
        if (page == 1)                          /* @0x373fc..0x37412 */
            s->g_10ea3a = 2;
        else if (page == 2)
            s->g_10ea3a = 0;
        else if (page == 0)
            s->g_10ea3a = 1;
        /* page otra: sin cambio (b 0x37414 @0x3740a). */
        s->g_10ea51 = 0;                        /* strb #0 @0x37418..1a */
        s->g_10ea3e = 0;                        /* cola 0x3745c @0x3741e */
        return;
    }
    if (kc == 0x31) {                           /* -> @0x37420 sort */
        if (s->g_10e9d2 != 0)                   /* ldrb [r2]+cmp @0x37420 */
            return;
        /* bl 0x65b78 con r0 = *(u8*)0x10e9d2 = 0 (demostrado por el
         * guard previo). sortAllItemInven(0) salta el primer
         * sortItemInven (param_1 != 0) y llama a los otros tres. */
        s->sort_all_item_inven_count++;
        s->sort_all_item_inven_param = 0;
        if (s->sort_all_item_inven)
            s->sort_all_item_inven(0);
        return;
    }
    if (kc == 0x39) {                           /* -> @0x3742c toggle */
        s->g_10e9d2 = (s->g_10e9d2 == 0) ? 1 : 0; /* @0x37436..44 */
        s->g_10ea3b = (s->g_10e9d2 != 0) ? 2 : 1; /* @0x3743e..48 */
        s->g_10ea51 = 0;                        /* @0x3744e..50 */
        s->g_10ea3e = 0;                        /* @0x37454..56 */
        s->g_10ea3d = 0;                        /* cola 0x3745c @0x3745a */
        return;
    }
    return;                                     /* b 0x374bc @0x37006 etc. */
}
