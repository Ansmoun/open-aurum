/* shop.c — unidad 1: shopKey @ELF 0x36f00..0x374bc (Ghidra 0x46f00).
 * Cada bloque cita su target ELF. "EXIT" = epilogo @0x374bc (pop).
 * Cola @0x3745c (`strb r3,[r2]`) y modular @0x371b6 inlined.
 * Estructura y sustituciones: shop.h + docs/contract_shop.md.
 */
#include "item.h"
#include "inventory.h"
#include "shop.h"

#include <stdarg.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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
         * movs r0,#1 @0x373c4. setGamePlayStatus recibe 2 CONSTANTE:
         * tab1 movs r0,#2 @0x373bc; tab2 adds r0,r6,#0 con r6=(s8)tab=2
         * @0x473e6 (CORRECCION corroboracion BRAVO #45). */
        set_game_status_game_playing(s, 1);     /* bl 0x4a8c4 @0x373b8/e2 */
        set_game_play_status(s, 2);             /* bl 0x32850 @0x373e8 */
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
                /* @0x3733e..42: ldr r1,[r4,r1] = valor del slot GOT
                 * 0x79754 = 0x11d9f0 (DIRECCION del array inline, no el
                 * contenido de la global; verificado a nivel instruccion
                 * al portar la unidad 2). */
                s->g_10ea58 = idx * 0x6a + 0x11d9f0;
            }
        } else if (sel == 4) {                  /* @0x3730a */
            idx = (int8_t)s->g_10ea4a;
            if (idx < (int8_t)s->g_11ccad) {
                s->g_10eddc = 1;
                set_button_info_index(s, 0);
                set_draw_item_info_start_y2(s, 0x3e);
                s->g_10ea58 = idx * 0x6a + 0x11ccae; /* slot 0x7975c
                                                        * @0x3733c..42 */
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

/* ---- unidad 2: shopTouch @ELF 0x37510..0x37b0a (Ghidra 0x47510) ---- */

/* closePointToRect @0x22fac 1:1 (misma caja inclusiva y truco de signo
 * que touch_in_box de ingamemenu.c; asm @0x22fb2..0x22fd0). Registra
 * (bx, by, bw, bh) de cada llamada para el golden. */
static uint8_t shop_touch_in_box(Shop *s, int x, int y, int bx, int by,
                                 int bw, int bh)
{
    uint32_t t;
    int lo, hi;

    if (s->rect_count < (int)(sizeof s->rects / sizeof s->rects[0])) {
        s->rects[s->rect_count][0] = bx;
        s->rects[s->rect_count][1] = by;
        s->rects[s->rect_count][2] = bw;
        s->rects[s->rect_count][3] = bh;
    }
    s->rect_count++;
    if (bx > x)                             /* cmp r2,r4; bgt @0x22fb2 */
        return 0;
    hi = bx + bw;                           /* adds r2,r2,r5 @0x22fb8 */
    if (x > hi)                             /* cmp r4,r2; bgt @0x22fba */
        return 0;
    if (by > y)                             /* cmp r3,r1; bgt @0x22fbe */
        return 0;
    lo = (int)((uint32_t)y >> 31);          /* lsrs r0,r1,#0x1f @0x22fc4 */
    t = ((by + bh) < 0) ? 0xFFFFFFFFu : 0u; /* asrs r2,r3,#0x1f @0x22fc8 */
    t += (uint32_t)lo;                      /* adcs r0,r2 @0x22fcc */
    t += ((uint32_t)(by + bh) >= (uint32_t)y) ? 1u : 0u;
    return (uint8_t)((t << 24) >> 24);      /* lsls/lsrs #0x18 @0x22fce..d0 */
}

/* ldrsh [base + (s8)idx*0x6a]: i16[0] del record (id del item). Con base
 * NULL el original leeria la direccion absoluta idx*0x6a; el port lee 0
 * (sustitucion documentada de la unidad 1). */
static int shop_item_at(const uint8_t *base, int idx)
{
    int off = (int8_t)(uint8_t)idx * 0x6a;

    if (!base)
        return 0;
    return (int16_t)(base[off] | (base[off + 1] << 8));
}

/* Cola comun de los scrolls tab1 @0x37a46: *0x10eddc = 1 (r2 = 1 que
 * llega de las ramas), setButtonInfoIndex(0) @0x37a4a,
 * setDrawItemInfoStartY2(0x3e) @0x37a50 y *(int*)0x10ea58 = base +
 * (s8)*0x10ea51*0x6a @0x37a54..62. */
static void shop_touch_scroll_tail(Shop *s, const uint8_t *base)
{
    s->g_10eddc = 1;                        /* str r2,[r3] @0x37a46 */
    set_button_info_index(s, 0);            /* bl 0x29b5c @0x37a4a */
    set_draw_item_info_start_y2(s, 0x3e);   /* bl 0x2cba0 @0x37a50 */
    s->g_10ea58 = (int)(size_t)base +
                  (int8_t)s->g_10ea51 * 0x6a;   /* @0x37a54..62 */
}

/* shopTouch @ELF 0x37510 (push {r4,r5,r6,r7,lr}; sub sp,#0x24). */
void shop_touch(Shop *s)
{
    const uint8_t *t;
    const uint8_t *base;
    int tx;
    int ty;
    int screen_a;
    uint8_t page;
    uint8_t modo;
    int tab;
    uint8_t sel;

    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    t = s->touch_1066d0;
    tx = (int)((const uint32_t *)t)[0];     /* ldr r0,[r5] @0x37556 etc. */
    ty = (int)((const uint32_t *)t)[1];     /* ldr r1,[r5,#4] @0x37564 */
    if (t[0x10] != 0)                       /* readyTouchPress bl 0x22d60
                                             * @0x3754a; bne -> 0x37b06 */
        return;

    page = s->g_10ea3a;                     /* ldrb @0x37522 */
    if (page == 1)                          /* cmp #1 beq @0x3752c */
        base = s->items_122e08;             /* slot 0x7961c @0x3753c */
    else if ((int8_t)page == 2)             /* cmp #2 beq @0x37530 */
        base = s->items_120646;             /* slot 0x79314 @0x37540 */
    else if ((int8_t)page == 0)             /* cmp #0 beq @0x37534 */
        base = s->items_123b4a;             /* slot 0x792e8 @0x37544 */
    else
        base = NULL;                        /* movs r0,#0 @0x37536 */
    screen_a = s->screen_a;                 /* *(int*)0x1ec188 @0x37558 */

    if (shop_touch_in_box(s, tx, ty, screen_a - 0x55, 0, 0x50,
                          0x1e) != 0) {     /* rect1 @0x37570: modo venta */
        s->g_10e9d2 = 1;                    /* strb r3,[modo] @0x37586 */
        s->g_10ea3b = 2;                    /* strb r1,[tab] @0x3758c */
        s->g_10ea3d = 0;                    /* strb r6 @0x37592 */
        s->g_10ea4f = 0;                    /* @0x37598 */
        s->g_10ea4b = 0;                    /* @0x3759e */
        s->g_10ea4a = 0;                    /* @0x375a4 */
        sel = s->g_11c918;                  /* ldrb @0x375aa */
        if ((int8_t)sel == 3) {             /* cmp #3 beq @0x375b2 */
            if ((int8_t)s->g_11d9ef <= 0)   /* ldrsb+cmp #0; ble->EXIT
                                             * @0x375c4..c8 (sin play) */
                return;
            s->g_10eddc = 1;                /* str r3,[eddc] @0x375ce */
            s->g_10ea58 = 0x11d9f0;         /* slot 0x79754 @0x375f4..f6 */
        } else if ((int8_t)sel == 4) {      /* cmp #4 beq @0x375b6 */
            if ((int8_t)s->g_11ccad <= 0)   /* @0x375e2..e6 */
                return;
            s->g_10eddc = 1;                /* @0x375ec */
            s->g_10ea58 = 0x11ccae;         /* slot 0x7975c @0x375f4..f6 */
        } else {                            /* @0x37606 */
            s->g_11c944 = s->g_11c938;      /* ldr/str @0x3760a..10 */
            if ((int8_t)s->g_11c941 <= 0)   /* @0x3761c..20 (sin play) */
                return;
            s->g_10eddc = 1;                /* @0x37626 */
        }
        set_button_info_index(s, 0);        /* b 0x375f8 -> 0x375fa */
        set_draw_item_info_start_y2(s, 0x3e);   /* @0x37600 */
        return;                             /* b 0x37b06 @0x37604 */
    }
    if (shop_touch_in_box(s, tx, ty, screen_a + 5, 0, 0x50,
                          0x1e) != 0) {     /* rect2 @0x3763c: compra */
        s->g_10e9d2 = 0;                    /* strb r7 @0x37648 */
        s->g_10ea3b = 1;                    /* strb r3 @0x3764e */
        s->g_10ea51 = 0;                    /* @0x37654 */
        s->g_10ea4d = 0;                    /* @0x3765a */
        s->g_10ea3e = 0;                    /* @0x37660 */
        s->g_10ea3d = 0;                    /* @0x37666 */
        if (shop_item_at(s->items_123b4a, 0) < 0)   /* ldrsh [items0]
                                                     * @0x3766e..72 */
            return;                         /* b 0x37b06 @0x37674 */
        s->g_10ea58 = (int)(size_t)s->items_123b4a; /* str r2,[a58]
                                                     * @0x3767c */
        s->g_10eddc = 1;                    /* str r3,[eddc] @0x37682 */
        set_button_info_index(s, 0);        /* b 0x375fa */
        set_draw_item_info_start_y2(s, 0x3e);   /* @0x37600 */
        return;                             /* @0x37684 */
    }

    modo = s->g_10e9d2;                     /* ldrb @0x37688 */
    if (modo == 0) {                        /* cmp #0 bne 0x37734 @0x3768c */
        int rx = 0x72;                      /* movs r7,#0x72 @0x3768e */
        int i;

        for (i = 0; i < 3; i++) {           /* r6 = 0..2 @0x3770a..14 */
            if (shop_touch_in_box(s, tx, ty, rx, 0x1b, 0x28,
                                  0x28) != 0) { /* @0x3769e */
                const uint8_t *nb;

                if (i == 1) {               /* cmp r6,#1 beq @0x376ae */
                    s->g_10ea3a = 1;        /* strb r3 @0x376c0 */
                    nb = s->items_122e08;   /* slot 0x7961c @0x376c2 */
                } else if ((int8_t)i == 2) {    /* cmp r3,#2 beq @0x376b2 */
                    s->g_10ea3a = 2;        /* @0x376c8 */
                    nb = s->items_120646;   /* slot 0x79314 @0x376ca */
                } else {
                    s->g_10ea3a = 0;        /* movs r3,#0 @0x376b6 */
                    nb = s->items_123b4a;   /* slot 0x792e8 @0x376ba */
                }
                s->g_10ea51 = 0;            /* strb r0 @0x376d6 */
                s->g_10ea3e = 0;            /* @0x376da */
                if (shop_item_at(nb, 0) < 0)    /* ldrsh @0x376de */
                    return;                 /* b 0x37b06 @0x376e4 */
                s->g_10eddc = 1;            /* movs r2,#1 @0x376e8 */
                set_button_info_index(s, 0);    /* bl 0x29b5c @0x376ee */
                set_draw_item_info_start_y2(s, 0x3e);   /* @0x376f4 */
                s->g_10ea58 = (int)(size_t)nb +
                              (int8_t)s->g_10ea51 * 0x6a;   /* @0x376fa..06 */
                return;                     /* b 0x37b06 @0x37708 */
            }
            rx += 0x2d;                     /* adds r7,#0x2d @0x37710 */
        }
        if (shop_touch_in_box(s, tx, ty, 0xa, 0x1b, 0x28,
                              0x28) != 0) { /* @0x37724 */
            /* r0 = resultado del rect anterior = 0 @0x3772c. */
            s->sort_all_item_inven_count++; /* bl 0x65b78 @0x3772e */
            s->sort_all_item_inven_param = 0;
            if (s->sort_all_item_inven)
                s->sort_all_item_inven(0);
            return;                         /* b 0x37b06 @0x37732 */
        }
    }

    tab = (int8_t)s->g_10ea3b;              /* ldrb+sxtb @0x37738..3c */
    if (tab == 1) {                         /* cmp #1 beq @0x37742 */
        int i;

        for (i = 0; i < 0x10; i++) {        /* r6 = 0..0xf @0x377ca..d2 */
            int rx = (i & 3) * 0x32 + 0x21;     /* ands/muls @0x3774a..52 */
            int ry = ((int)((uint32_t)i << 24) >> 26) * 0x28 + 0x65;
            int cur;
            int idx;

            if (shop_touch_in_box(s, tx, ty, rx, ry, 0x23,
                                  0x23) != 0) { /* @0x3776a */
                s->g_10ea3e = (uint8_t)i;   /* strb r6,[a3e] @0x3777a */
                cur = (int8_t)s->g_10ea51;  /* ldrsb @0x37782 */
                idx = (uint8_t)(i + ((cur + ((cur >> 31) >> 28)) >> 4 << 4));
                /* div16 a piso y *16 @0x37784..8e; u8 @0x37790..92 */
                s->g_10ea51 = idx;          /* strb @0x37794 */
                s->g_10ea4e = idx;          /* @0x3779c */
                s->g_10ea50 = idx;          /* @0x377a2 */
                if (shop_item_at(base, idx) < 0)    /* ldrsh @0x377b0 */
                    return;                 /* b 0x37b06 @0x377b6 */
                s->g_10eddc = 1;            /* movs r1,#1 @0x377c0 */
                s->g_10ea58 = (int)(size_t)base + idx * 0x6a;   /* @0x377c6 */
                set_button_info_index(s, 0);    /* b 0x375fa */
                set_draw_item_info_start_y2(s, 0x3e);   /* @0x37600 */
                return;                     /* @0x37604 */
            }
        }
    } else if (tab == 2) {                  /* cmp #2 bne @0x37846 */
        int i;

        for (i = 0; i < 0x10; i++) {
            int rx = (i & 3) * 0x32 + 0x21;
            int ry = ((int)((uint32_t)i << 24) >> 26) * 0x28 + 0x65;
            int ii = (int8_t)i;             /* asrs r7 @0x37856 */
            int sel2;

            if (shop_touch_in_box(s, tx, ty, rx, ry, 0x23,
                                  0x23) != 0) { /* @0x3786e */
                s->g_10ea3d = (uint8_t)i;   /* strb r6 @0x3787a */
                s->g_10ea4f = (uint8_t)i;   /* @0x37880 */
                s->g_10ea4b = (uint8_t)i;   /* @0x37886 */
                s->g_10ea4a = (uint8_t)i;   /* @0x3788c */
                sel2 = (int8_t)s->g_11c918; /* ldrb+sxtb @0x37892..96 */
                if (sel2 == 3) {            /* cmp #3 beq @0x3789a */
                    if ((int8_t)s->g_11d9ef <= ii)  /* ble 0x37948
                                                     * @0x378ae */
                        goto play_1b;
                    s->g_10eddc = 1;        /* @0x378b6 */
                    s->g_10ea58 = ii * 0x6a + 0x11d9f0; /* slot 0x79754
                                             * @0x378e4..e8 */
                } else if (sel2 == 4) {     /* cmp #4 bne @0x3789e */
                    if ((int8_t)s->g_11ccad <= ii)  /* @0x378d0 */
                        goto play_1b;
                    s->g_10eddc = 1;        /* @0x378d8 */
                    s->g_10ea58 = ii * 0x6a + 0x11ccae; /* slot 0x7975c */
                } else {                    /* @0x378ec */
                    s->g_11c944 = s->g_11c938;  /* @0x378f4 */
                    if ((int8_t)s->g_11c941 <= ii)  /* ble @0x37904 */
                        goto play_1b;
                    s->g_10eddc = 1;        /* @0x3790c */
                }
                set_button_info_index(s, 0);    /* bl 0x29b5c @0x37910 */
                set_draw_item_info_start_y2(s, 0x3e);   /* @0x37916 */
play_1b:                                    /* 0x37948 */
                do_play(s, 0x1b, 0);        /* bl 0x58a20 @0x3794c */
                return;                     /* b 0x37b06 @0x37950 */
            }
        }
    }

    if (shop_touch_in_box(s, tx, ty, s->screen_b - 0x28, 0, 0x28,
                          0x28) != 0) {     /* rect salir @0x3793a,
                                             * screen_b = *(int*)0x1ec184 */
        set_game_play_status(s, 2);         /* movs r0,#2 @0x37942;
                                             * bl 0x22850 @0x37944 */
        do_play(s, 0x1b, 0);                /* 0x37948 -> bl @0x3794c */
        return;                             /* @0x37950 */
    }

    tab = (int8_t)s->g_10ea3b;              /* ldrsb @0x37956 */
    if ((int8_t)tab == 1) {                 /* cmp #1 beq @0x3795a */
        int yv = s->is_pad ? s->screen_b + 0x78 : 0x11a;
        /* bl 0x6c090 @0x3795e; *(int*)0x1ec184+0x78 @0x37966..6c o
         * movs r3,#0x8d; lsls #1 @0x37970..72 */
        int cur;
        int cnt;
        int lim;

        if (shop_touch_in_box(s, tx, ty, 0xb, yv - 0x14, 0x28,
                              0x28) != 0) { /* scroll- @0x37982 */
            if ((int8_t)s->g_10ea3b != 1)   /* re-check @0x3798e..92 */
                return;                     /* b 0x37b06 @0x37994 */
            cur = s->g_10ea51;              /* ldrb @0x3799a */
            if ((int8_t)cur <= 0xf)         /* cmp #0xf; bgt @0x379a0 */
                return;                     /* @0x379a4 */
            cur = (uint8_t)(cur - 0x10);    /* subs #0x10 @0x379a6..ac */
            s->g_10ea51 = (uint8_t)cur;     /* strb @0x379ac */
            if (shop_item_at(base, cur) < 0)    /* ldrsh @0x379b8 */
                return;                     /* b 0x37b06 @0x379be */
            shop_touch_scroll_tail(s, base);    /* via 0x37a46 */
            return;                         /* b 0x37b06 @0x37a64 */
        }
        if (shop_touch_in_box(s, tx, ty, 0xd1, yv - 0x14, 0x28,
                              0x28) == 0)   /* scroll+ @0x379e8 */
            goto tail_not1;                 /* beq 0x37a66 @0x379ee */
        page = s->g_10ea3a;                 /* ldrb @0x379f2 */
        if (page == 1)                      /* cmp #1 beq @0x379fa */
            cnt = s->g_122e06;              /* pool 0x37b54 @0x37a0a */
        else if ((int8_t)page == 2)         /* cmp #2 beq @0x379fe */
            cnt = s->g_120644;              /* pool 0x37b58 @0x37a0e */
        else if (page == 0)                 /* cmp #0 bne @0x37a04 */
            cnt = s->g_123b48;              /* pool 0x37b50 @0x37a06 */
        else
            cnt = 0;                        /* movs r2,#0 @0x37a00 */
        lim = (int8_t)(uint8_t)cnt - 0x10;  /* sxtb @0x37a16..18;
                                             * subs #0x10 @0x37a1c */
        cur = s->g_10ea51;                  /* ldrb @0x37a1e */
        if ((int8_t)cur >= lim)             /* cmp r1,r2; bge @0x37a24 */
            return;                         /* b 0x37b06 @0x37a26 */
        cur = (uint8_t)(cur + 0x10);        /* adds #0x10 @0x37a28..2e */
        s->g_10ea51 = (uint8_t)cur;         /* strb @0x37a2e */
        if (shop_item_at(base, cur) < 0)    /* ldrsh @0x37a3a */
            return;                         /* blt @0x37a3e */
        shop_touch_scroll_tail(s, base);    /* r2 = 1 @0x37a42 */
        return;                             /* @0x37a64 */
    }
tail_not1:                                  /* 0x37a66 */
    if (s->g_10eddc != 1)                   /* ldr r3,[eddc]; cmp #1;
                                             * bne @0x37a6c..6e */
        return;
    if ((int8_t)s->g_10ea3b == 2) {         /* cmp #2 bne @0x37a78 */
        sel = s->g_11c918;                  /* ldrb @0x37a7e */
        if ((int8_t)sel == 3) {             /* cmp #3 beq @0x37a86 */
            if ((int8_t)s->g_11d9ef <= (int8_t)s->g_10ea4b)  /* @0x37aa2 */
                return;                     /* b 0x37b06 @0x37aa4 */
        } else if ((int8_t)sel == 4) {      /* cmp #4 bne @0x37a8a */
            if ((int8_t)s->g_11ccad <= (int8_t)s->g_10ea4a)  /* @0x37ac0 */
                return;
        } else {
            if ((int8_t)s->g_11c941 <= (int8_t)s->g_10ea4f)  /* @0x37ada */
                return;
        }
    } else {
        if (shop_item_at(base, s->g_10ea51) < 0)    /* ldrsh @0x37af4 */
            return;                         /* blt @0x37af8 */
    }
    s->biwt2_count++;                       /* bl 0x35924 @0x37b02:
                                             * r0 = *(int*)0x1ec188 + 0xa
                                             * @0x37aa8/0x37afa..fe,
                                             * r1 = 0x1e @0x37b00 */
    s->biwt2_last_a = screen_a + 0xa;
    s->biwt2_last_b = 0x1e;
    if (s->button_info_window_touch2)
        s->button_info_window_touch2(screen_a + 0xa, 0x1e);
    return;                                 /* 0x37b06: add sp,#0x24; pop */
}

/* ---- unidad 3: handleShopPopup @ELF 0x37b5c..0x37d1a (Ghidra 0x47b5c) ---- */

/* Tabla inline de multiplicadores @0x777f8 (pool 0x37d34 = 0x3fbe2,
 * add r2,pc @0x37bf6 -> base 0x777dc + 0x1c): t = rec[0x12] con
 * t <= 4; otro -> 0. Bytes: 1, 5, 0x0a, 1, 1. */
static const int8_t popup_mult_tab[5] = {1, 5, 0x0a, 1, 1};

/* Mensajes setPopupInfo (add r2,pc):
 * 0x75d91 "KEY_STR_1915" (venta ok, bl-rama @0x37cee),
 * 0x75daa "KEY_STR_1916" (compra ok, @0x37c9a),
 * 0x75db7 "KEY_STR_1917" (sin dinero, @0x37cb6),
 * 0x7632c coreano "inventario sin espacio!!" (@0x37cac).
 * 4to arg constante: 0x37d5c = 0x00f03300 (sin dinero / sin espacio),
 * 0x37d64 = 0x00fff9d7 (venta ok / compra ok); el .so esta ofuscado y
 * esas words no son direcciones reales: se portan 1:1 como constantes. */
#define MSG_VENDIDO     1915
#define MSG_COMPRADO    1916
#define MSG_SIN_DINERO  1917
#define MSG_SIN_ESPACIO 0
#define MSG_195         195
#define MSG_1911        1911
#define SPIF_C_NOMONEY  0x00f03300
#define SPIF_C_OK       0x00fff9d7

static const void *msg_vendido = (const void *)0x75d91;
static const void *msg_comprado = (const void *)0x75daa;
static const void *msg_sin_dinero = (const void *)0x75db7;
static const void *msg_sin_espacio = (const void *)0x7632c;
static const void *msg_195 = (const void *)0x75d9e;
                                            /* KEY_STR_195 @0x75d9e
                                             * (buyMultiItemPopupKey
                                             * @0x2c068 / Touch @0x2c2e8:
                                             * cap==0 @0x2c21a/0x2c4fa y
                                             * ret==3 @0x2c268/0x2c548,
                                             * u99) */

static const void *msg_1911 = (const void *)0x75dc4;
                                            /* KEY_STR_1911 @0x75dc4
                                             * (deleteMultiItemPopupKey
                                             * @0x2c5e0: 0x4969e + pc
                                             * 0x2c726 @0x2c722-4; Touch
                                             * @0x2c770: 0x494f6 + pc
                                             * 0x2c8ce @0x2c8ca-c, u100) */

static int msg_id_of(const void *msg)
{
    if (msg == msg_1911)
        return MSG_1911;
    if (msg == msg_vendido)
        return MSG_VENDIDO;
    if (msg == msg_comprado)
        return MSG_COMPRADO;
    if (msg == msg_sin_dinero)
        return MSG_SIN_DINERO;
    if (msg == msg_sin_espacio)
        return MSG_SIN_ESPACIO;
    if (msg == msg_195)
        return MSG_195;
    return -1;
}

static int popup_get_sell_price(Shop *s, const void *rec)
{
    s->gisp_count++;
    s->gisp_last_rec = (int)(size_t)rec;
    /* u107 PASO C: port real getItemSellPrice @0x63b4c (bl @0x37ccc/
     * @0x37d06/@0x2be08/@0x2bfd0/@0x287dc). El hook queda SOLO para los
     * ops CLI legacy sellmulti/smk (paso posterior); sin hook -> real.
     * Sustitucion documentada: rec NULL -> 0 (en el juego item_ptr[0]
     * siempre es un record valido; el caller del draw @0x287dc ya
     * filtra NULL). */
    if (s->get_item_sell_price)
        return s->get_item_sell_price(rec);
    return rec ? item_sell_price((const ItemRef *)rec) : 0;
}

static void popup_reset_my_money(Shop *s, int price, int flag)
{
    s->rmm_count++;
    s->rmm_last_price = price;
    s->rmm_last_flag = flag;
    /* u107: port real resetMyMoney @0x60e54 (bl @0x37c5a/@0x2c240/@0x37d0c);
     * en el juego el GOT 0x79380 SIEMPRE apunta al global del dinero y se
     * ESCRIBE (str @0x60e64 add / @0x60e6e sub). Sustitucion documentada:
     * money_ptr NULL -> no-op (en el juego no ocurre). */
    if (s->money_ptr)
        shop_reset_my_money(s->money_ptr, price, flag);
}

static void forge_set_popup_type(Shop *s, int t);
static void popup_spif(Shop *s, const void *msg, int c);
static uint8_t popup_check_full(Shop *s, int id, int n);
static void popup_put_item(Shop *s, int id, int n, int flag);
static int popup_move_item(Shop *s, int id);
static void popup_remove_shop_item(Shop *s, int id);
static int popup_remove_item(Shop *s, int id, int n, int sort);

/* handleShopPopup @0x37b5c (push {r4-r7,lr}; sub sp,#0x14). */
void shop_popup(Shop *s, int param)
{
    const void *rec;
    int price;
    int full;

    if (param == 4) {                       /* beq 0x37ba2 @0x37b64 */
        s->dqp_count++;                     /* bl 0x27ab0 @0x37ba2 */
        if (s->draw_question_popup)
            s->draw_question_popup();
        s->qpt_count++;                     /* bl 0x27b84 @0x37ba6 */
        if (s->question_popup_touch)
            s->question_popup_touch();
        s->qpk_count++;                     /* bl 0x2b1f8 @0x37baa */
        {
            int kr = s->question_popup_key ? s->question_popup_key() : 0;

            if (kr == 0)                    /* cmp r0,#0; bne @0x37bae */
                return;                     /* b 0x37d18 */
        }
        if (s->g_10ede0 != 0)               /* ldrsb @0x37bb8; bne salir */
            return;
        goto dispatcher_body;
    }
    if (param > 4) {                        /* bgt 0x37b70 @0x37b68 */
        if (param == 0xe) {                 /* cmp #0xe beq @0x37b70 */
            s->dbmp_count++;                /* bl 0x2884c @0x37b86 */
            shop_draw_buy_multi(s);         /* port real u104 (bl 0x2884c
                                             * @0x37b86; hook
                                             * draw_buy_multi_popup
                                             * eliminado, precedente
                                             * u101/u102/u103) */
            s->bmt_count++;                 /* bl 0x2c2e8 @0x37b8a */
            shop_buy_multi_touch(s);        /* port real u99 */
            s->bmk_count++;                 /* bl 0x2c068 @0x37b8e */
            shop_buy_multi_key(s);          /* port real u99 */
            return;
        }
        if (param == 0xf) {                 /* cmp #0xf beq @0x37b74 */
            s->dsmp_count++;                /* bl 0x285dc @0x37b94 */
            shop_draw_sell_multi(s);        /* port real u103 (bl 0x285dc
                                             * @0x37b94; hook
                                             * draw_sell_multi_popup
                                             * eliminado, precedente
                                             * u101/u102) */
            s->smt_count++;                 /* bl 0x2be84 @0x37b98 */
            shop_sell_multi_touch(s);       /* port real u98 */
            s->smk_count++;                 /* bl 0x2bd24 @0x37b9c */
            shop_sell_multi_key(s);         /* port real u98 */
            return;
        }
    } else if (param == 0) {                /* cmp #0 beq @0x37b6a */
        shop_touch(s);                      /* bl 0x37510 @0x37b7c */
        shop_key(s);                        /* bl 0x36f00 @0x37b80 */
        return;
    }
    s->dbp_count++;                         /* bl 0x2b2d8 @0x37d14 */
    if (s->draw_base_popup)
        s->draw_base_popup();
    return;

dispatcher_body:                            /* 0x37bb4 */
    if (s->popup_flag != 0) {               /* ldrb r6 @0x37bc6;
                                             * cmp #0; bne 0x37bd2 */
        const int32_t *ptbl;
        const uint8_t *kindp;
        int id;
        int mult;
        int money;

        rec = s->item_ptr ? s->item_ptr[0] : NULL;  /* ldr r3,[r4] */
        if (rec == NULL)                    /* cmp #0 bne @0x37bd6 */
            return;                         /* b 0x37d18 @0x37bd8 */
        kindp = s->kind_ptr;                /* slot 0x79554 @0x37bda */
        ptbl = s->price_table;              /* slot 0x79640 @0x37be6 */
        {
            unsigned k = kindp ? *kindp : 0;    /* ldrb @0x37bde */
            int issel = (k - 3 <= 1);           /* subs #3; cmp #1; bhi */

            if (issel) {                        /* 0x37bec: kind 3/4 */
                int t = rec ? ((const uint8_t *)rec)[0x12] : 0;
                                            /* ldrb [r3,#0x12] @0x37bec */
                mult = 0;                   /* adds r4,r2,#0 (r2=0) */
                if (t <= 4)                 /* cmp #4; bhi @0x37bf0 */
                    mult = popup_mult_tab[t];   /* ldrb [r2,#0x1c] */
                id = (int16_t)(((const uint8_t *)rec)[0] |
                               (((const uint8_t *)rec)[1] << 8));
                                            /* ldrsh [r3] @0x37bfe */
                price = ptbl ? ptbl[id] : 0;    /* ldr [r7,r3] @0x37c06 */
                price *= mult;                  /* muls r4,r3,r4 */
                full = popup_check_full(s, id, 1);  /* bl 0x65074 */
            } else {                        /* 0x37c14: kind otro */
                intptr_t src;
                int idx;

                src = s->src_ptr ? *s->src_ptr : 0;  /* ldr [r3] */
                if (s->dst_ptr)                 /* str r3,[r2] */
                    *s->dst_ptr = src;
                idx = (int8_t)s->g_10ea51;  /* slot 0x796cc ldrb+sxtb */
                id = 0;
                if (s->src_ptr && src) {
                    const uint16_t *arr = (const uint16_t *)src;

                    id = (int16_t)arr[idx]; /* ldrh [r2,r3] @0x37c2e */
                }
                full = popup_check_full(s, id, 1);  /* bl 0x65074 */
                price = ptbl ? ptbl[id] : 0;    /* ldr [r7,r4] @0x37c3c */
            }
        }
        money = s->money_ptr ? *s->money_ptr : 0;   /* **0x79380 */
        if (money < price) {                /* cmp r3,r4; blt @0x37c46 */
            popup_spif(s, msg_sin_dinero, SPIF_C_NOMONEY);
            return;                         /* 0x37cb6 -> 0x37cbe..d00 */
        }
        if (full == 2) {                    /* cmp #2 beq @0x37c4e */
            const int8_t *q;
            int id2;
            int r;

            popup_reset_my_money(s, price, 1);  /* bl 0x60e54 @0x37c5a */
            {
                int k = (int8_t)(kindp ? *kindp : 0);   /* ldrb @0x37c60 */

                if (k == 3) {               /* cmp #3 beq @0x37c68 */
                    q = s->shop3_ptr;       /* slot 0x79748 @0x37c70 */
                } else if (k == 4) {        /* cmp #4 bne @0x37c6c */
                    q = s->shop4_ptr;       /* slot 0x7974c @0x37c74 */
                } else {
                    q = NULL;
                    popup_put_item(s, id, 1, 0);    /* bl 0x65178 */
                    goto spif_comprado;     /* 0x37c8e..96 -> 0x37c9a */
                }
                id2 = q ? (int)q[0] : 0;    /* ldrsb [r4,r0] @0x37c7a */
                r = popup_move_item(s, id2);    /* bl 0x654dc @0x37c7c */
                if (r != 0)                 /* cmp #0; beq @0x37c82 */
                    popup_remove_shop_item(s, id2); /* bl 0x62840 */
            }
spif_comprado:
            popup_spif(s, msg_comprado, SPIF_C_OK);
            return;                         /* 0x37cfe..d04 */
        }
        if (full != 3)                      /* cmp #3 bne @0x37c52 */
            return;                         /* b 0x37d18 */
        popup_spif(s, msg_sin_espacio, SPIF_C_NOMONEY);
        return;                             /* 0x37cac -> 0x37cbe..d00 */
    }
    /* VENTA (flag == 0) @0x37cca */
    rec = s->item_ptr ? s->item_ptr[0] : NULL;  /* ldr r0,[r4] @0x37cca */
    price = popup_get_sell_price(s, rec);   /* bl 0x63b4c @0x37ccc */
    popup_reset_my_money(s, price, 0);      /* adds r1,r6 (r6=0); bl */
    {
        int id = 0;
        int ret;

        if (rec)
            id = (int16_t)(((const uint8_t *)rec)[0] |
                           (((const uint8_t *)rec)[1] << 8));
                                            /* ldrsh [r3] @0x37cdc */
        ret = popup_remove_item(s, id, 1, (int8_t)s->g_10ea51);
                                            /* bl 0x62f88 @0x37ce6 */
        if (ret == 0) {                     /* cmp #0; beq @0x37d06 */
            price = popup_get_sell_price(s, rec);   /* bl 0x63b4c */
            popup_reset_my_money(s, price, 1);  /* movs r1,#1; bl */
            return;
        }
    }
    popup_spif(s, msg_vendido, SPIF_C_OK);  /* 0x37cee -> 0x37cfa..d00 */
}

/* setPopupInfo bl 0x2b334 con (0, -1, msg, c, -1, 1): r1=-1 (rsbs),
 * sp[0]=-1, sp[1]=1 (0x37c9a..ca6 / 0x37cac..cc8 / 0x37cee..cfa). */
static void popup_spif(Shop *s, const void *msg, int c)
{
    s->spif_count++;
    s->spif_last_a = 0;
    s->spif_last_msg = msg_id_of(msg);
    s->spif_last_c = c;
    s->spif_last_d = -1;
    s->spif_last_e = 1;
    if (s->set_popup_info)
        s->set_popup_info(0, -1, msg, c, -1, 1);
}

static uint8_t popup_check_full(Shop *s, int id, int n)
{
    s->cfi_count++;
    s->cfi_last_id = id;
    s->cfi_last_n = n;
    /* u107 PASO B: port real checkFullInven @0x65074 (bl @0x37c26/
     * @0x37c38/@0x2c212/forge). El hook queda SOLO para los ops CLI
     * legacy bm/hf (se convierten en paso posterior); sin hook -> real. */
    if (s->check_full_inven)
        return s->check_full_inven(id, n);
    return (uint8_t)inven_check_full(id, n);
}

static void popup_put_item(Shop *s, int id, int n, int flag)
{
    s->pit_count++;
    s->pit_last_id = id;
    s->pit_last_n = n;
    s->pit_last_flag = flag;
    /* u107: port real putItemToInven @0x65178 (bl @0x37c8a/@0x2c24c/
     * @0x2b77a); el juego escribe SIEMPRE en los inventarios reales.
     * inven_put_item devuelve 1/3 sin colocar, no se propaga (caller void). */
    (void)inven_put_item(id, n, flag);
}

static int popup_move_item(Shop *s, int id)
{
    s->mist_count++;
    s->mist_last_id = id;
    return shop_move_item_shop_to_inven(s, id);
                                            /* port real u106 (bl 0x654dc;
                                             * hook move_item_shop_to_inven
                                             * eliminado, precedente
                                             * u101-u105) */
}

static void popup_remove_shop_item(Shop *s, int id)
{
    s->rsi_count++;
    s->rsi_last_id = id;
    shop_remove_shop_item(s, id);           /* port real u105 (bl 0x62840;
                                             * hook remove_shop_item
                                             * eliminado, precedente
                                             * u101-u104) */
}

static int popup_remove_item(Shop *s, int id, int n, int sort)
{
    s->rem_count++;
    s->rem_last_id = id;
    s->rem_last_sort = sort;
    /* u108: port real removeItemFromInvenUseIdx @0x62f88 (bl @0x37ce6/
     * @0x2be2e/@0x2bff6/@0x2c704/@0x2c8ba). El hook queda SOLO para los
     * ops CLI legacy sellmulti/delmulti; sin hook -> real. */
    if (s->remove_item_from_inven_use_idx)
        return s->remove_item_from_inven_use_idx(id, n, sort);
    return inven_remove_item_use_idx(id, n, sort);
}

/* ====== sellMultiItemPopupKey @ELF 0x2bd24..0x2be5e (u98) ==============
 * GOT base 0x79eb4: slots 0x79254 -> 0x1066f8 (bkey, igual que forja),
 * 0x79258 -> 0x1066f4 (keycode), 0x79624 -> 0x10ea58 (item: [0] = rec,
 * rec[2] u16 = max), 0x7962c -> 0x10ea52 (u16 qty), 0x796cc ->
 * 0x10ea51 (tipo tienda, s8). Cadena de venta: getItemSellPrice
 * @0x63b4c -> resetMyMoney @0x60e54 (r1=0) ->
 * removeItemFromInvenUseIdx @0x62f88 -> si ret!=0 setPopupInfo
 * @0x2b334 (0,-1,MSG 1915 @0x75d91,0xfff9d7,-1,1) -> play @0x58a20. */
void shop_sell_multi_key(Shop *s)
{
    const void *item;
    int item_max;
    int kc;
    int qty;

    if (*s->bkey_1066f8 == 0)               /* ldrb @0x2bd2e; beq EXIT
                                             * @0x2bd32-4 */
        return;                             /* b 0x2be5e */
    item = s->item_ptr ? s->item_ptr[0] : NULL;
                                            /* ldr [r5] @0x2bd3a
                                             * (r5 = *(0x79624)) */
    item_max = item ? (int)(((const uint8_t *)item)[2] |
                            (((const uint8_t *)item)[3] << 8)) : 0;
                                            /* ldrh [r0,#2] @0x2bd40
                                             * (r2 = 0 si rec NULL) */
    kc = *s->keycode_1066f4;                /* ldr [r3] @0x2bd46-8 */

    if (kc == 1 || kc == 0x32) {            /* adds r1,#1; beq @0x2bd48-a
                                             * (kc==1) y cmp #0x32; beq
                                             * @0x2bd7e-82 (kc==0x32) */
        qty = s->g_10ea52;                  /* ldrh [r1] @0x2bd96 */
        if ((int16_t)qty > 999) {           /* cmp r3,r0(0x3e7); bgt
                                             * @0x2bd9e-a0 -> 0x2bdb2 */
            s->g_10ea52 = (uint16_t)item_max;
            return;                         /* b 0x2be5e @0x2bdb4 */
        }
        if ((int16_t)qty + 9 >= (int16_t)item_max) {
                                            /* adds r3,#9 @0x2bda4;
                                             * (s16)r2 @0x2bda2-6; cmp;
                                             * bge @0x2bda8-aa */
            s->g_10ea52 = (uint16_t)item_max;
            return;                         /* b 0x2be5e @0x2bdb4 */
        }
        s->g_10ea52 = (uint16_t)(qty + 0xa);
                                            /* adds r4,#0xa; strh
                                             * @0x2bdac-b0 */
        return;                             /* b 0x2be5e @0x2bdb0 */
    }
    if (kc == -2 || kc == 0x38) {           /* adds r3,#2; beq @0x2bd6c-e
                                             * (kc==-2) y cmp #0x38; beq
                                             * @0x2bd8a-e (kc==0x38) */
        qty = s->g_10ea52;                  /* ldrh @0x2bdba */
        if ((int16_t)qty > 0xa) {           /* lsls/asrs; cmp #0xa; ble
                                             * @0x2bdc0-2 */
            s->g_10ea52 = (uint16_t)(qty - 0xa);
                                            /* subs r1,#0xa; strh
                                             * @0x2bdc4-6 */
            return;                         /* b 0x2be5e @0x2bdc8 */
        }
        s->g_10ea52 = 1;                    /* movs r2,#1; strh
                                             * @0x2bdca-ce */
        return;                             /* b 0x2be5e @0x2bdce */
    }
    if (kc == -3 || kc == 0x34) {           /* adds r1,#3; beq @0x2bd6a
                                             * (kc==-3) y cmp #0x34; beq
                                             * @0x2bd74-6 (kc==0x34) */
        qty = s->g_10ea52;                  /* ldrh @0x2bdd4 */
        if ((int16_t)qty > 1) {             /* lsls/asrs; cmp #1; bgt
                                             * @0x2bddc-de */
            s->g_10ea52 = (uint16_t)(qty - 1);
                                            /* subs r0,#1 @0x2bdda;
                                             * strh @0x2bdfa */
            return;                         /* b 0x2be5e @0x2bdfc */
        }
        if ((int16_t)qty != 1)              /* bne EXIT @0x2bde0 */
            return;                         /* b 0x2be5e */
        s->g_10ea52 = (uint16_t)item_max;   /* strh r2 @0x2bde2-4
                                             * (wrap al max) */
        return;                             /* b 0x2be5e @0x2bde4 */
    }
    if (kc == -4 || kc == 0x36) {           /* adds r1,#4; beq @0x2bd52
                                             * (kc==-4) y cmp #0x36; beq
                                             * @0x2bd84-6 (kc==0x36) */
        qty = s->g_10ea52;                  /* ldrh @0x2bdee */
        if ((int16_t)qty >= (int16_t)item_max) {
                                            /* cmp r3,r2; bge @0x2bdf4-6 */
            if ((int16_t)qty != (int16_t)item_max)
                return;                     /* bne EXIT @0x2bfe00 */
            s->g_10ea52 = 1;                /* movs r3,#1; strh
                                             * @0x2be02-4 (wrap a 1) */
            return;                         /* b 0x2be5e @0x2be06 */
        }
        s->g_10ea52 = (uint16_t)(qty + 1);  /* adds r0,#1; strh
                                             * @0x2bdf8-fa */
        return;                             /* b 0x2be5e @0x2bdfc */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r3,#5; beq @0x2bd60-4
                                             * (kc==-5) y blt 0x2be08
                                             * @0x2bd88 (kc==0x35) */
        {
            const void *rec = s->item_ptr ? s->item_ptr[0] : NULL;
                                            /* ldr [r5] @0x2be1c */
            int price = popup_get_sell_price(s, item);
                                            /* bl 0x63b4c @0x2be08
                                             * (r0 = item) */
            int n = (int16_t)s->g_10ea52;   /* ldrsh [r6] @0x2be14 */
            int id;
            int ret;

            popup_reset_my_money(s, price * n, 0);
                                            /* muls r0,r3,r0 @0x2be16;
                                             * movs r1,#0 @0x2be0e;
                                             * bl 0x60e54 @0x2be18 */
            id = rec ? (int16_t)(((const uint8_t *)rec)[0] |
                                 (((const uint8_t *)rec)[1] << 8)) : 0;
                                            /* ldrsh [r3] @0x2be20 */
            ret = popup_remove_item(s, id, n, (int8_t)s->g_10ea51);
                                            /* ldrsb [r3] @0x2be2c
                                             * (slot 0x796cc);
                                             * bl 0x62f88 @0x2be2e */
            if (ret != 0)                   /* cmp r0,#0; beq @0x2be32-4 */
                popup_spif(s, msg_vendido, SPIF_C_OK);
                                            /* 0x2be36-48: (0,-1,MSG
                                             * 1915 @0x75d91,0xfff9d7,
                                             * -1,1) bl 0x2b334
                                             * @0x2be48 */
        }
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x2be4c;
                                             * movs r1,#0 @0x2be58;
                                             * bl 0x58a20 @0x2be5a */
        return;                             /* b 0x2be5e @0x2be5c */
    }
    if (kc == 0x30 || kc == -0x10) {        /* cmp #0x30; beq @0x2bd7a-c
                                             * (kc==0x30) y adds r2,#0x10;
                                             * bne EXIT @0x2bd58-5c
                                             * (kc==-0x10) */
        forge_set_popup_type(s, 0);         /* movs r0,#0 @0x2be50;
                                             * bl 0x29e14 @0x2be52 */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c @0x2be56;
                                             * movs r1,#0 @0x2be58;
                                             * bl 0x58a20 @0x2be5a */
        return;                             /* b 0x2be5e @0x2be5c */
    }
    return;                                 /* b 0x2be5e @0x2bd64/70/7c/8c */
}

/* ====== sellMultiItemPopupTouch @ELF 0x2be84..0x2c042 (u98) ============
 * Mismos globals que la Key. 6 rects con closePointToRect @0x22fac
 * (w/h por stack): R1 (split-0x1e, ybase-0x32, 0x3c, 0x3c) qty+10;
 * R2 (split-0x1e, ybase+0xa, 0x3c, 0x28) qty-10; R3 (split-0x5a,
 * ybase-0x14, 0x3c, 0x3c) qty-1; R4 (split+0x1e, ybase-0x14, 0x3c,
 * 0x3c) qty+1; R5 (split-0x28, ybase+0x36, 0x50, 0x23) VENDER;
 * R6 (split+0x5f, ybase-0x5f, 0x28, 0x28) cerrar (setPopupType(0) +
 * play(0x1c)). El ret de R4 queda en [sp,#8] y se reusa como idx del
 * ldrsh [r4,r1] @0x2bfda y como a0 del setPopupInfo @0x2c00a (siempre
 * 0 en la practica: R4 y R5 son disjuntos). */
void shop_sell_multi_touch(Shop *s)
{
    const void *item;
    int item_max;
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* *(int*)*(0x79210)
                                             * @0x2be94-8 -> [sp,#0x10];
                                             * sustitucion NULL del port */
    int ybase = s->ccp_ybase ? *s->ccp_ybase : 0;
                                            /* *(int*)*(0x79214)
                                             * @0x2be9a-e -> [sp,#0x14] */
    int tx, ty;
    int res4;

    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre
                                             * valido */
    tx = (int)((const uint32_t *)s->touch_1066d0)[0];
                                            /* getTouchEvent bl 0x22e24
                                             * @0x2be88; ldr [r4]
                                             * @0x2bebe */
    ty = (int)((const uint32_t *)s->touch_1066d0)[1];
                                            /* ldr [r4,#4] @0x2bec0 */
    if (s->touch_1066d0[0x10] != 0)         /* readyTouchPress bl
                                             * 0x22d60 @0x2bea2; cmp;
                                             * bne @0x2bea6-aa */
        return;                             /* b 0x2c040 */
    item = s->item_ptr ? s->item_ptr[0] : NULL;
                                            /* ldr [r6] @0x2beb0-2
                                             * -> [sp,#0xc] */
    item_max = item ? (int)(((const uint8_t *)item)[2] |
                            (((const uint8_t *)item)[3] << 8)) : 0;
                                            /* ldrh [r1,#2] @0x2beb8-ba */

    if (shop_touch_in_box(s, tx, ty, split - 0x1e, ybase - 0x32,
                          0x3c, 0x3c) != 0) {
                                            /* Rect1 bl 0x22fac
                                             * @0x2bed2 */
        int qty = s->g_10ea52;              /* ldrh [r2] @0x2bee0 */

        if ((int16_t)qty > 999) {           /* cmp r3,r1(0x3e7); bgt
                                             * @0x2bee8-ea -> 0x2befe */
            s->g_10ea52 = (uint16_t)item_max;
                                                /* ldrh [sp,#0xc]
                                                 * @0x2bf00-4; strh */
            return;                         /* b 0x2c040 @0x2bf06 */
        }
        if ((int16_t)qty + 9 >= (int16_t)item_max) {
                                            /* adds r3,#9 @0x2beee;
                                             * (s16)r5 @0x2bef0-2; cmp;
                                             * bge @0x2bef4-6 */
            s->g_10ea52 = (uint16_t)item_max;
            return;                         /* b 0x2c040 @0x2bf06 */
        }
        s->g_10ea52 = (uint16_t)(qty + 0xa);
                                            /* adds r0,#0xa; strh
                                             * @0x2bef8-fa */
        return;                             /* b 0x2c040 @0x2befc */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x1e, ybase + 0xa,
                          0x3c, 0x28) != 0) {
                                            /* Rect2 bl 0x22fac
                                             * @0x2bf18: r3=[sp,#0x14]
                                             * +0xa @0x2bf10; [sp+4]=0x28
                                             * @0x2bf0c; [sp]=r7=0x3c
                                             * @0x2bf16 */
        int qty = s->g_10ea52;              /* ldrh @0x2bf24 */

        if ((int16_t)qty > 0xa) {           /* lsls/asrs; cmp #0xa; ble
                                             * @0x2bf2a-c */
            s->g_10ea52 = (uint16_t)(qty - 0xa);
                                            /* subs r1,#0xa; strh
                                             * @0x2bf2e-30 */
            return;                         /* b 0x2c040 @0x2bf32 */
        }
        s->g_10ea52 = 1;                    /* movs r2,#1; strh
                                             * @0x2bf34-6 */
        return;                             /* b 0x2c040 @0x2bf38 */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x5a, ybase - 0x14,
                          0x3c, 0x3c) != 0) {
                                            /* Rect3 bl 0x22fac
                                             * @0x2bf4c */
        int qty = s->g_10ea52;              /* ldrh @0x2bf58 */

        if ((int16_t)qty > 1) {             /* lsls/asrs; cmp #1; ble
                                             * @0x2bf5e-60 */
            s->g_10ea52 = (uint16_t)(qty - 1);
                                            /* subs r1,#1; strh
                                             * @0x2bf62-4 */
            return;                         /* b 0x2c040 @0x2bf66 */
        }
        if ((int16_t)qty != 1)              /* bne 0x2c040 @0x2bf6a */
            return;                         /* b 0x2c040 */
        s->g_10ea52 = (uint16_t)item_max;   /* ldrh [sp+0xc]; strh
                                             * @0x2bf6c-72 (wrap al max,
                                             * como R1) */
        return;                             /* b 0x2c040 @0x2bf74 */
    }
    res4 = shop_touch_in_box(s, tx, ty, split + 0x1e, ybase - 0x14,
                             0x3c, 0x3c);
                                            /* Rect4 bl 0x22fac
                                             * @0x2bf84; str r0,[sp,#8]
                                             * @0x2bf88 */
    if (res4 != 0) {                        /* cmp r0,#0; beq @0x2bf8a-c */
        int qty = s->g_10ea52;              /* ldrh @0x2bf94 */

        if ((int16_t)qty < (int16_t)item_max) {
                                            /* (s16)r5 vs (s16)r0;
                                             * cmp; bge @0x2bf9e-a0 */
            s->g_10ea52 = (uint16_t)(qty + 1);
                                            /* adds r0,#1; strh
                                             * @0x2bfa2-4 */
            return;                         /* b 0x2c040 @0x2bfa6 */
        }
        if ((int16_t)qty != (int16_t)item_max)
            return;                         /* bne 0x2c040 @0x2bfaa */
        s->g_10ea52 = 1;                    /* movs r3,#1; strh
                                             * @0x2bfac-ae (wrap a 1) */
        return;                             /* b 0x2c040 @0x2bfb0 */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x28, ybase + 0x36,
                          0x50, 0x23) != 0) {
                                            /* Rect5 bl 0x22fac
                                             * @0x2bfc6; r7 = ret-0
                                             * @0x2bfca */
        const void *rec = s->item_ptr ? s->item_ptr[0] : NULL;
                                            /* ldr [r6] @0x2bfcf */
        int price = popup_get_sell_price(s, rec);
                                            /* bl 0x63b4c @0x2bfd0 */
        int r4idx = res4;                   /* ldr r1,[sp,#8] @0x2bfdc
                                             * (idx del ldrsh, 0 en la
                                             * practica) */
        int n = (r4idx == 0) ? (int16_t)s->g_10ea52 : 0;
                                            /* ldrsh [r4,r1] @0x2bfda
                                             * (idx=1 leeria 0x10ea54;
                                             * inalcanzable: R4/R5
                                             * disjuntos) */
        int id;
        int ret;

        popup_reset_my_money(s, price * n, 0);
                                            /* muls r0,r3,r0 @0x2bfde;
                                             * movs r1,#0 @0x2bfd8;
                                             * bl 0x60e54 @0x2bfe0 */
        id = rec ? (int16_t)(((const uint8_t *)rec)[0] |
                             (((const uint8_t *)rec)[1] << 8)) : 0;
                                            /* ldrsh [r3] @0x2bfe8 */
        ret = popup_remove_item(s, id,
                                (int16_t)s->g_10ea52,
                                            /* ldrsh [r4,r3] con r3=0
                                             * @0x2bfec */
                                (int8_t)s->g_10ea51);
                                            /* ldrsb [r3] @0x2bff4
                                             * (slot 0x796cc);
                                             * bl 0x62f88 @0x2bff6 */
        if (ret != 0) {                     /* cmp r0,#0; beq @0x2bffa-c */
            s->spif_count++;                /* bl 0x2b334 @0x2c010 con
                                             * r0 = [sp,#8] = ret R4 */
            s->spif_last_a = res4;          /* ldr r0,[sp,#8] @0x2c00a
                                             * (0 en la practica) */
            s->spif_last_msg = MSG_VENDIDO; /* str 0x75d91 @0x2bffe-8 */
            s->spif_last_c = SPIF_C_OK;     /* movs r3,#1 @0x2c000;
                                             * rsbs r1,#0; [sp+4]=1 */
            s->spif_last_d = -1;
            s->spif_last_e = 1;
            if (s->set_popup_info)
                s->set_popup_info(res4, -1, msg_vendido, SPIF_C_OK,
                                  -1, 1);
        }
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x2c014;
                                             * movs r1,#0 @0x2c016;
                                             * bl 0x58a20 @0x2c018 */
        return;                             /* b 0x2c040 @0x2c03c */
    }
    if (shop_touch_in_box(s, tx, ty, split + 0x5f, ybase - 0x5f,
                          0x28, 0x28) != 0) {
                                            /* Rect6 bl 0x22fac
                                             * @0x2c02a (tx/ty via ldm
                                             * r4! @0x2c01e); r7 = 0
                                             * aqui (ret-0 de R5) */
        forge_set_popup_type(s, 0);         /* adds r0,r7 (0) @0x2c032;
                                             * bl 0x29e14 @0x2c034 */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c @0x2c038;
                                             * adds r1,r7 (0) @0x2c03a;
                                             * bl 0x58a20 @0x2c03c */
        return;                             /* b 0x2c040 @0x2c03e */
    }
    return;                                 /* b 0x2c040 @0x2bf12/42/6e/... */
}

/* ====== buyMultiItemPopupKey/Touch @ELF 0x2c068..0x2c2e8 / 0x2c2e8..
 * 0x2c5e1 (u99) =========================================================
 * GOT base 0x79eb4: slots 0x79254 -> 0x1066f8 (bkey, solo key),
 * 0x79258 -> 0x1066f4 (keycode, solo key), 0x79634 -> 0x11c938 (ids:
 * puntero a array s16 indexado por (s8)0x10ea4f), 0x79630 -> 0x11c944
 * (dst sync: *(int*)0x11c944 = *(int*)0x11c938 @0x2c086-8a/0x2c1ee-f2 /
 * 0x2c31a-c/0x2c4ca), 0x79638 -> 0x10ea4f (shop_id, s8), 0x79380 ->
 * 0x110aec (money), 0x79640 -> 0xed414 (price table), 0x792e8 ->
 * 0x123b4a (items, slots 0x6a), 0x792e4 -> 0x123b49 (cur size),
 * 0x792f8 -> 0x123b48 (max size), 0x7962c -> 0x10ea52 (qty), 0x79210 ->
 * 0x1ec188 (split) / 0x79214 -> 0x1ec184 (ybase, solo touch).
 * searchItemFromInven bl 0x6295c @0x2c094/0x2c32c: resultado
 * descartado. Cap = money/price (__divsi3 bl 0x6e9b8 @0x2c0ba/0x2c354)
 * con tope 1000 (movs r3,#0xfa; lsls #2 = 0x3e8 @0x2c0be-c4), luego
 * tope de espacio lim = n*50 - c + 50*((s8)max - (s8)cur)
 * (getItemTotalNum bl 0x65046 / getItemTotalCount bl 0x65018).
 * NOTA binario: el bloque qty+10 de la key entra con kc == -1 (adds
 * r3,#1; beq @0x2c12a-c), no con kc == 1.
 * Compra (kc -5/0x35 @0x2c1e8 / R5 @0x2c4b8): money < total ->
 * setPopupInfo(a,-1,MSG 1917 @0x75db7,0xf03300,-1,1) [literals
 * 0x49b3b/0x4985b + pc]; ret = checkFullInven @0x65074; cap==0 ->
 * qty=cap(0) + MSG 195 @0x75d9e [0x49b72/0x49892 + pc]; ret==2 ->
 * resetMyMoney(total,1) + putItemToInven(id,(s16)qty,flag) + MSG 1916
 * @0x75daa 0xfff9d7 [0x49b4c/0x4986c + pc]; ret==3 -> MSG 195
 * [0x49b2c/0x4984c + pc]; otro -> solo play. play(0x1b,.) @0x58a20 en
 * todos los caminos de compra. Cierre (0x30/-0x10 @0x2c28c / R6
 * @0x2c57e): setPopupType(0) + play(0x1c,0).
 * Sustituciones documentadas del port: ids NULL -> id 0 y cap 0;
 * price_table NULL o id < 0 -> price 0 (cap 0); items NULL -> n = c =
 * 0 (las funciones de inventory.c devuelven 0 con arr NULL); touch
 * NULL -> EXIT. */

/* helper de cap (key @0x2c07c..0x2c124 / touch @0x2c310..0x2c3bc). */
static int buy_multi_cap(Shop *s, int *id_out)
{
    const int16_t *ids = (const int16_t *)s->g_11c938;
    int id;
    int money;
    int price;
    int cap;
    int n;
    int c;
    int lim;

    s->g_11c944 = s->g_11c938;              /* ldr r3,[r6]; str r3,[r5]
                                             * @0x2c086-8a (key) /
                                             * @0x2c31a-c (touch) */
    if (ids == NULL) {                      /* sustitucion NULL del port */
        *id_out = 0;
        return 0;
    }
    id = ids[(int8_t)s->g_10ea4f];          /* ldrsb [r7] @0x2c08e;
                                             * ldrsh [r2,r3] @0x2c092
                                             * (key) / @0x2c326-2a
                                             * (touch) */
    *id_out = id;
    (void)inven_search_item_from_inven(id); /* bl 0x6295c @0x2c094 /
                                             * @0x2c32c: resultado
                                             * descartado */
    money = s->money_ptr ? *s->money_ptr : 0;
                                            /* ldr [r2] @0x2c0b4 (slot
                                             * 0x79380 -> 0x110aec) */
    price = (s->price_table != NULL && id >= 0)
                ? s->price_table[id] : 0;   /* ldr [r3,r2] @0x2c0b8
                                             * (slot 0x79640 -> 0xed414) */
    cap = (price != 0) ? money / price : 0; /* blx 0x6e9b8 @0x2c0ba
                                             * (__divsi3); sustitucion
                                             * div/0 del port */
    if (cap > 1000)                         /* movs r3,#0xfa; lsls #2;
                                             * cmp r0,r3; ble @0x2c0be-ce
                                             * (0x3e8 = 1000) */
        cap = 1000;                         /* str r3,[sp,#0x14]
                                             * @0x2c0ce */
    n = inven_get_item_total_num(s->items_123b4a,
                                 (int8_t)s->g_123b49, id);
                                            /* ldr [0x792e8] r0 =
                                             * 0x123b4a; ldrsb [0x792e4]
                                             * r1 = (s8)cur; bl 0x65046
                                             * @0x2c0e0 (key) */
    c = inven_get_item_total_count(s->items_123b4a,
                                   (int8_t)s->g_123b49, id);
                                            /* bl 0x65018 @0x2c0fe */
    lim = n * 50 - c
          + 50 * ((int8_t)s->g_123b48 - (int8_t)s->g_123b49);
                                            /* muls r3,r0,#0x32
                                             * @0x2c0e8; subs r0,r1,r0
                                             * @0x2c110; lsls/asrs r3
                                             * @0x2c112-4 (s8 max);
                                             * subs r3,r3,r2 (s8 cur);
                                             * muls r3,r2,#0x32
                                             * @0x2c11a; adds r0,r0,r3
                                             * @0x2c11c */
    if (cap > lim)                          /* cmp r5,r0; ble @0x2c11e-20 */
        cap = lim;                          /* adds r5,r0,#0 @0x2c122 */
    return cap;                             /* r5 = cap */
}

/* cadena de COMPRA (key @0x2c1e8..0x2c296 / touch @0x2c4c2..0x2c590).
 * a = r0 del setPopupInfo y flag del putItemToInven: 0 en la key
 * (movs r0/r2,#0) y ret de R4 en la touch (adds r0/r2,r7; siempre 0:
 * R4/R5 disjuntos). */
static void buy_multi_purchase(Shop *s, int cap, int a)
{
    const int16_t *ids = (const int16_t *)s->g_11c938;
    int id;
    int price;
    int n;
    int total;
    int money;
    int ret;

    s->g_11c944 = s->g_11c938;              /* ldr r3,[sp,#0x1c]; str
                                             * r3,[r6] @0x2c1ee-f2 (key) /
                                             * @0x2c4ca (touch) */
    id = (ids != NULL) ? ids[(int8_t)s->g_10ea4f] : 0;
                                            /* ldrsb @0x2c1f4; ldrsh
                                             * [r3,r2] @0x2c1fc (key) */
    price = (s->price_table != NULL && id >= 0)
                ? s->price_table[id] : 0;   /* ldr [r0,r3] @0x2c206 */
    n = (int16_t)s->g_10ea52;               /* ldrsh [r4] @0x2c200 */
    total = price * n;                      /* muls r7,r1,r7 @0x2c20a */
    money = s->money_ptr ? *s->money_ptr : 0;
                                            /* ldr [r2] @0x2c208 */
    if (money < total) {                    /* cmp r3,r7; blt @0x2c20e ->
                                             * 0x2c272 (key) / 0x2c552 */
        s->spif_count++;                    /* bl 0x2b334 @0x2c284 */
        s->spif_last_a = a;                 /* movs r0,#0 @0x2c282 (key) /
                                             * adds r0,r7 @0x2c562 */
        s->spif_last_msg = MSG_SIN_DINERO;  /* 0x49b3b+pc = 0x75db7
                                             * (1917) @0x2c272-8 (key) /
                                             * 0x4985b+pc @0x2c552-8 */
        s->spif_last_c = SPIF_C_NOMONEY;    /* 0xf03300 pool @0x2c2d4 */
        s->spif_last_d = -1;
        s->spif_last_e = 1;
        if (s->set_popup_info)
            s->set_popup_info(a, -1, msg_sin_dinero, SPIF_C_NOMONEY,
                              -1, 1);
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x2c288 */
        return;                             /* b 0x2c29a */
    }
    ret = popup_check_full(s, id, n);       /* bl 0x65074 @0x2c212 */
    if (cap == 0) {                         /* cmp r5,#0; bne @0x2c216-8
                                             * (key) / cmp r6 @0x2c4f6-8 */
        s->g_10ea52 = (uint16_t)cap;        /* strh r5,[r4] @0x2c220
                                             * (key) / strh r6 @0x2c500 */
        s->spif_count++;                    /* bl 0x2b334 @0x2c22e */
        s->spif_last_a = cap;               /* adds r0,r5 @0x2c226 (key) /
                                             * adds r0,r6 @0x2c506 */
        s->spif_last_msg = MSG_195;         /* 0x49b72+pc = 0x75d9e
                                             * @0x2c21a-8 (key) /
                                             * 0x49892+pc @0x2c4fa-8 */
        s->spif_last_c = SPIF_C_NOMONEY;
        s->spif_last_d = -1;
        s->spif_last_e = 1;
        if (s->set_popup_info)
            s->set_popup_info(cap, -1, msg_195, SPIF_C_NOMONEY,
                              -1, 1);
        do_play(s, 0x1b, cap);              /* movs r0,#0x1b @0x2c232;
                                             * adds r1,r5 @0x2c234 (cap
                                             * = 0 aqui) */
        return;                             /* b 0x2c296 @0x2c236 */
    }
    if (ret == 2) {                         /* cmp r0,#2; bne @0x2c23a */
        popup_reset_my_money(s, total, 1);  /* adds r0,r7 @0x2c23c;
                                             * movs r1,#1 @0x2c23e; bl
                                             * 0x60e54 @0x2c240 */
        popup_put_item(s, id, (int16_t)s->g_10ea52, a);
                                            /* ldrsh [r4] @0x2c246;
                                             * movs r2,#0 @0x2c248 (key) /
                                             * adds r2,r7 @0x2c52a; bl
                                             * 0x65178 @0x2c24c */
        s->spif_count++;                    /* bl 0x2b334 @0x2c284 */
        s->spif_last_a = a;                 /* movs r0,#0 @0x2c25e (key) /
                                             * adds r0,r7 @0x2c53e */
        s->spif_last_msg = MSG_COMPRADO;    /* 0x49b4c+pc = 0x75daa
                                             * @0x2c250-a (key) /
                                             * 0x4986c+pc @0x2c530-a */
        s->spif_last_c = SPIF_C_OK;         /* 0xfff9d7 pool @0x2c2dc */
        s->spif_last_d = -1;
        s->spif_last_e = 1;
        if (s->set_popup_info)
            s->set_popup_info(a, -1, msg_comprado, SPIF_C_OK,
                              -1, 1);
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x2c288;
                                             * movs r1,#0 @0x2c294 */
        return;                             /* b 0x2c29a @0x2c296 */
    }
    if (ret == 3) {                         /* cmp r0,#3; bne @0x2c266 */
        s->spif_count++;                    /* bl 0x2b334 @0x2c284 */
        s->spif_last_a = a;                 /* movs r0,#0 @0x2c282 (key) /
                                             * adds r0,r7 @0x2c562 */
        s->spif_last_msg = MSG_195;         /* 0x49b2c+pc = 0x75d9e
                                             * @0x2c268-e (key) /
                                             * 0x4984c+pc @0x2c548-e */
        s->spif_last_c = SPIF_C_NOMONEY;
        s->spif_last_d = -1;
        s->spif_last_e = 1;
        if (s->set_popup_info)
            s->set_popup_info(a, -1, msg_195, SPIF_C_NOMONEY,
                              -1, 1);
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x2c288 */
        return;                             /* b 0x2c29a @0x2c296 */
    }
    do_play(s, 0x1b, 0);                    /* movs r0,#0x1b @0x2c288;
                                             * movs r1,#0 @0x2c294 (ret
                                             * otro: solo play) */
}

void shop_buy_multi_key(Shop *s)
{
    int id;
    int cap;
    int kc;
    int qty;

    if (*s->bkey_1066f8 == 0)               /* ldrb r3,[r3] @0x2c074;
                                             * cmp #0; bne @0x2c076-8 */
        return;                             /* b 0x2c29a @0x2c07a */
    cap = buy_multi_cap(s, &id);            /* 0x2c07c..0x2c124 (r5 =
                                             * cap) */
    (void)id;
    kc = *s->keycode_1066f4;                /* ldr r3,[r3] @0x2c126-8
                                             * (slot 0x79258 -> 0x1066f4) */

    if (kc == -1 || kc == 0x32) {           /* adds r0,r3,#1; beq
                                             * @0x2c12a-c (kc==-1); cmp
                                             * #0x32; beq @0x2c162-8 */
        qty = (uint16_t)(s->g_10ea52 + 0xa);
                                            /* ldrh [r2] @0x2c17c; adds
                                             * r3,#0xa @0x2c17e; strh
                                             * @0x2c184 */
        s->g_10ea52 = qty;
        if ((int16_t)qty > cap)             /* (s16)r3 @0x2c186-8; cmp
                                             * r3,r5; bgt @0x2c18a-c */
            s->g_10ea52 = (uint16_t)cap;    /* b 0x2c1e4: strh r5 */
        return;                             /* b 0x2c29a @0x2c18e */
    }
    if (kc == -2 || kc == 0x38) {           /* adds r3,#2; beq @0x2c14e-50
                                             * (kc==-2); cmp #0x38; beq
                                             * @0x2c170-6 */
        qty = s->g_10ea52;                  /* ldrh [r3] @0x2c196 */
        if ((int16_t)qty > 0xa)             /* cmp #0xa; ble @0x2c19c-1e */
            s->g_10ea52 = (uint16_t)(qty - 0xa);
                                            /* subs r1,#0xa @0x2c1a0;
                                             * strh @0x2c1a2 */
        else
            s->g_10ea52 = 1;                /* movs r2,#1 @0x2c1a6;
                                             * strh @0x2c1a8 */
        return;                             /* b 0x2c29a @0x2c1a4/aa */
    }
    if (kc == -3 || kc == 0x34) {           /* adds r1,r3,#3; beq
                                             * @0x2c14a-c (kc==-3); cmp
                                             * #0x34; beq @0x2c156-8 */
        qty = s->g_10ea52;                  /* ldrh [r2] @0x2c1b0 */
        if ((int16_t)qty > 1)               /* cmp #1; ble @0x2c1b6-8 */
            s->g_10ea52 = (uint16_t)(qty - 1);
                                            /* subs r1,#1 @0x2c1ba;
                                             * strh @0x2c1bc */
        else if ((int16_t)qty == 1)         /* cmp #1; bne @0x2c1c0-2 */
            s->g_10ea52 = (uint16_t)cap;    /* b 0x2c1e4: strh r5 (wrap
                                             * al CAP, no al max) */
        return;                             /* b 0x2c29a @0x2c1be/c2 */
    }
    if (kc == -4 || kc == 0x36) {           /* adds r1,r3,#4; beq
                                             * @0x2c132-4 (kc==-4); cmp
                                             * #0x36; beq @0x2c16a-c */
        qty = (uint16_t)(s->g_10ea52 + 1);  /* ldrh [r2] @0x2c1ca; adds
                                             * r3,#1 @0x2c1cc; strh
                                             * @0x2c1d2 */
        s->g_10ea52 = qty;
        if ((int16_t)qty > cap)             /* cmp r3,r5; ble @0x2c1d8-da */
            s->g_10ea52 = 1;                /* movs r3,#1 @0x2c1dc;
                                             * strh @0x2c1de */
        if (cap == 0)                       /* cmp r5,#0; bne @0x2c1e0-2 */
            s->g_10ea52 = (uint16_t)cap;    /* strh r5 @0x2c1e4 */
        return;                             /* b 0x2c29a */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r3,#5; beq @0x2c142-4
                                             * (kc==-5); blt @0x2c16e
                                             * (kc==0x35 -> 0x2c1e8) */
        buy_multi_purchase(s, cap, 0);      /* 0x2c1e8..0x2c296 con a = 0 */
        return;                             /* b 0x2c29a @0x2c298 */
    }
    if (kc == 0x30 || kc == -0x10) {        /* cmp #0x30; beq @0x2c15c-e;
                                             * adds r0,#0x10; bne @0x2c13a-e
                                             * (kc==-0x10 -> 0x2c140) */
        forge_set_popup_type(s, 0);         /* movs r0,#0 @0x2c28c; bl
                                             * 0x29e14 @0x2c28e */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c @0x2c292;
                                             * movs r1,#0 @0x2c294; bl
                                             * 0x58a20 @0x2c296 */
        return;                             /* b 0x2c29a @0x2c298 */
    }
    return;                                 /* b 0x2c29a @0x2c146/52/5e/64
                                             * /66/74 */
}

/* buyMultiItemPopupTouch @ELF 0x2c2e8..0x2c5e1 (u99): SIN gate de bkey.
 * 6 rects con closePointToRect @0x22fac (w/h por stack) sobre split
 * ([sp,#0x14] @0x2c2fa) / ybase ([sp,#0x18] @0x2c302): R1 (split-0x1e,
 * ybase-0x32, 0x3c, 0x3c) qty+10 con tope cap; R2 (split-0x1e,
 * ybase+0xa, 0x3c, 0x28) qty-10/1 + si cap==0 qty=0 (@0x2c426-2c);
 * R3 (split-0x5a, ybase-0x14, 0x3c, 0x3c) qty-1 / wrap al cap; R4
 * (split+0x1e, ybase-0x14, 0x3c, 0x3c) qty+1 / wrap a 1 / si cap==0
 * qty=cap; R5 (split-0x28, ybase+0x36, 0x50, 0x23) COMPRA (ret en
 * [sp,#0xc] @0x2c4bc; a/flag = ret de R4 = 0); R6 (split+0x5f,
 * ybase-0x5f, 0x28, 0x28) setPopupType([sp,#0xc]) + play(0x1c,[sp,#0xc])
 * (0 en la practica: R5/R6 disjuntos). */
void shop_buy_multi_touch(Shop *s)
{
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* *(int*)*(0x79210)
                                             * @0x2c2f8-fa -> [sp,#0x14];
                                             * sustitucion NULL del port */
    int ybase = s->ccp_ybase ? *s->ccp_ybase : 0;
                                            /* *(int*)*(0x79214)
                                             * @0x2c300-2 -> [sp,#0x18] */
    int tx, ty;
    int cap;
    int id;
    int res4;
    int res5;

    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre
                                             * valido (getTouchEvent bl
                                             * 0x22e24 @0x2c2ec -> r4) */
    tx = (int)((const uint32_t *)s->touch_1066d0)[0];
                                            /* ldr [r4] @0x2c3c0 */
    ty = (int)((const uint32_t *)s->touch_1066d0)[1];
                                            /* ldr [r4,#4] @0x2c3c2 */
    if (s->touch_1066d0[0x10] != 0)         /* readyTouchPress bl
                                             * 0x22d60 @0x2c306; cmp;
                                             * bne @0x2c30a-c */
        return;                             /* b 0x2c594 @0x2c30e */
    cap = buy_multi_cap(s, &id);            /* 0x2c310..0x2c3bc (r6 =
                                             * cap) */
    (void)id;

    if (shop_touch_in_box(s, tx, ty, split - 0x1e, ybase - 0x32,
                          0x3c, 0x3c) != 0) {
                                            /* Rect1 bl 0x22fac
                                             * @0x2c3d4 (r3=[sp,#0x18]
                                             * -0x32 @0x2c3ce; r2=[sp,#0xc]
                                             * = [sp,#0x14]-0x1e
                                             * @0x2c3c4-c6; sp=sp+4=0x3c) */
        int qty = (uint16_t)(s->g_10ea52 + 0xa);
                                            /* ldrh [r2] @0x2c3e0; adds
                                             * r3,#0xa @0x2c3e2; strh
                                             * @0x2c3e8 */
        s->g_10ea52 = qty;
        if ((int16_t)qty > cap)             /* (s16)r3 @0x2c3ea-c; cmp
                                             * r3,r6; bgt @0x2c3ee-f0 */
            s->g_10ea52 = (uint16_t)cap;    /* b 0x2c49c: strh r6 */
        return;                             /* b 0x2c594 @0x2c3f2 */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x1e, ybase + 0xa,
                          0x3c, 0x28) != 0) {
                                            /* Rect2 bl 0x22fac
                                             * @0x2c406 (r3=[sp,#0x18]+0xa
                                             * @0x2c3fe; sp+4=0x28
                                             * @0x2c400) */
        int qty = s->g_10ea52;              /* ldrh [r3] @0x2c412 */

        if ((int16_t)qty > 0xa)             /* cmp #0xa; ble @0x2c418-1a */
            s->g_10ea52 = (uint16_t)(qty - 0xa);
                                            /* subs r1,#0xa @0x2c41c;
                                             * strh @0x2c41e */
        else
            s->g_10ea52 = 1;                /* movs r2,#1 @0x2c422;
                                             * strh @0x2c424 */
        if (cap == 0)                       /* cmp r6,#0; beq @0x2c426-8
                                             * (EXTRA vs key, ambos
                                             * caminos) */
            s->g_10ea52 = (uint16_t)cap;    /* strh r6,[r3] @0x2c42c */
        return;                             /* b 0x2c594 @0x2c42a/2e */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x5a, ybase - 0x14,
                          0x3c, 0x3c) != 0) {
                                            /* Rect3 bl 0x22fac
                                             * @0x2c442 (r3=[sp,#0x18]
                                             * -0x14 @0x2c438; r2=[sp,#0x14]
                                             * -0x5a @0x2c43a) */
        int qty = s->g_10ea52;              /* ldrh [r2] @0x2c44e */

        if ((int16_t)qty > 1)               /* cmp #1; ble @0x2c454-6 */
            s->g_10ea52 = (uint16_t)(qty - 1);
                                            /* subs r1,#1 @0x2c458;
                                             * strh @0x2c45a */
        else if ((int16_t)qty == 1)         /* cmp #1; beq @0x2c45e-60 */
            s->g_10ea52 = (uint16_t)cap;    /* b 0x2c49c: strh r6 */
        return;                             /* b 0x2c594 @0x2c45c/62 */
    }
    res4 = shop_touch_in_box(s, tx, ty, split + 0x1e, ybase - 0x14,
                             0x3c, 0x3c);
                                            /* Rect4 bl 0x22fac
                                             * @0x2c474 (r2=[sp,#0x14]+0x1e
                                             * @0x2c46c); subs r7,r0,#0
                                             * @0x2c478 */
    if (res4 != 0) {                        /* beq 0x2c4a0 @0x2c47a */
        int qty = (uint16_t)(s->g_10ea52 + 1);
                                            /* ldrh [r2] @0x2c480; adds
                                             * r3,#1 @0x2c482; strh
                                             * @0x2c488 */
        s->g_10ea52 = qty;
        if ((int16_t)qty > cap)             /* cmp r3,r6; ble @0x2c48e-90 */
            s->g_10ea52 = 1;                /* movs r3,#1 @0x2c492;
                                             * strh @0x2c494 */
        if (cap == 0)                       /* cmp r6,#0; beq @0x2c496-8 */
            s->g_10ea52 = (uint16_t)cap;    /* b 0x2c49c: strh r6 */
        return;                             /* b 0x2c594 @0x2c49a */
    }
    res5 = shop_touch_in_box(s, tx, ty, split - 0x28, ybase + 0x36,
                             0x50, 0x23);
                                            /* Rect5 bl 0x22fac
                                             * @0x2c4b8 (r3=[sp,#0x18]+0x36
                                             * @0x2c4a6-8 -> [sp,#0xc];
                                             * r2=[sp,#0x14]-0x28
                                             * @0x2c4b4; sp=0x50, sp+4=
                                             * 0x23); str r0,[sp,#0xc]
                                             * @0x2c4bc */
    if (res5 != 0) {                        /* cmp r0,#0; beq 0x2c56e
                                             * @0x2c4be-c0 */
        buy_multi_purchase(s, cap, res4);
                                            /* 0x2c4c2..0x2c590: a/flag =
                                             * r7 = ret R4 = 0 */
        return;                             /* b 0x2c594 @0x2c592 */
    }
    if (shop_touch_in_box(s, tx, ty, split + 0x5f, ybase - 0x5f,
                          0x28, 0x28) != 0) {
                                            /* Rect6 bl 0x22fac
                                             * @0x2c57e (r2=[sp,#0x14]+0x5f
                                             * @0x2c574; r3=[sp,#0x18]-0x5f
                                             * @0x2c578; sp=sp+4=0x28) */
        forge_set_popup_type(s, res5);      /* ldr r0,[sp,#0xc] @0x2c586
                                             * (0: R5/R6 disjuntos); bl
                                             * 0x29e14 @0x2c588 */
        do_play(s, 0x1c, res5);             /* ldr r1,[sp,#0xc] @0x2c58c;
                                             * movs r0,#0x1c @0x2c58e; bl
                                             * 0x58a20 @0x2c590 */
        return;                             /* b 0x2c594 @0x2c592 */
    }
    return;                                 /* b 0x2c594 @0x2c592 */
}

/* ====== deleteMultiItemPopupKey/Touch @ELF 0x2c5e0..0x2c770 / 0x2c770..
 * 0x2c906 (u100) =========================================================
 * Call-site real: handleItemInvenPopup @0x3e4ac (FALTANTE en
 * SUBSISTEMAS.md): caso con bl 0x28ad8 drawDeleteMultiItemPopup @0x3e510
 * + bl 0x2c770 touch @0x3e514 + bl 0x2c5e0 key @0x3e518, b 0x3e820; NO
 * el dispatcher de la tienda (handleShopPopup @0x37b5c solo llama
 * buy/sell). Sin dispatcher portado, los contadores dmk_count/dmt_count
 * se incrementan dentro de las propias funciones.
 * GOT base 0x79eb4 (key: ldr r4,[pc,#0x2d0] @0x2c5e6 = 0x4d8ca, add r4,pc
 * @0x2c5ea -> 0x79eb4; touch: 0x4d732 + pc 0x2c782). Slots: 0x79254 ->
 * 0x1066f8 (bkey, solo key), 0x79258 -> 0x1066f4 (keycode), 0x79624 ->
 * 0x10ea58 (item: [0] = rec, rec[2] u16 = max), 0x7962c -> 0x10ea52
 * (u16 qty), 0x796cc -> 0x10ea51 (tipo tienda, s8), 0x796ec -> 0x10ea50
 * (byte sort si cat != 0), 0x7934c -> 0x10673c (flag sortInventory),
 * 0x79210 -> 0x1ec188 (split) / 0x79214 -> 0x1ec184 (ybase, solo touch).
 * Literales: 999 (0x3e7) en 0x2c758/0x2c91c; msg = 0x4969e + pc 0x2c726
 * = 0x75dc4 = KEY_STR_1911 (touch: 0x494f6 + pc 0x2c8ce); color
 * 0xfff9d7 (OK) en 0x2c76c/0x2c928. SIN cap de dinero: el tope es
 * rec[2] (max del item), a diferencia de buy/sell.
 * DELETE (kc -5/0x35 @0x2c6ca / R5 @0x2c8a0): id = (s16)rec[0] (ldrsh
 * [r1,r2] @0x2c6ce; touch ldrsh [r3] @0x2c8a6); qty = (s16)*(u16*)qty
 * (ldrh r6 @0x2c6d4 + lsls/asrs r1 @0x2c6f6-fa; touch ldrsh [r3]
 * @0x2c8b0). Key: cat = getItemInvenType bl 0x62930 @0x2c6d6; cat == 0
 * -> sort = (s8)getSortIndex bl 0x630d4 @0x2c6e6 ((s8)0x10ea51 ldrsb
 * @0x2c6e4; ret (s8) via lsls/asrs @0x2c6ea-fc), cat != 0 -> sort =
 * (s8)*(u8*)0x10ea50 (ldrb @0x2c6f4 + lsls/asrs @0x2c6f8-fc); touch:
 * sort = (s8)0x10ea51 DIRECTO (ldrsb @0x2c8b6, sin cat). ret =
 * removeItemFromInvenUseIdx bl 0x62f88 @0x2c700 / @0x2c8b8; ret != 0 ->
 * setPopupInfo(res R4, -1, KEY_STR_1911, 0xfff9d7, -1, 1) bl 0x2b334
 * @0x2c72a / @0x2c8d2 (r0 = [sp,#8] = ret de R4 = 0 en la practica, R4
 * /R5 disjuntos); SOLO la key: *(u8*)0x10673c != 0 -> sortInventory(0)
 * bl 0x629d8 @0x2c714. play(0x1b,0) SIEMPRE @0x2c72e-3c / @0x2c8d6-fe.
 * Cierre (0x30/-0x10 @0x2c732 / R6 @0x2c8f4): setPopupType(0) bl
 * 0x29e14 @0x2c734 / @0x2c8f6 (r0 = r6 = res R5) + play(0x1c,0) @0x2c73c
 * / (0x1c, res) @0x2c8fa-fe.
 * Sustituciones documentadas del port: rec NULL -> max 0 e id 0 (el
 * binario haria ldrsh/ldrh sobre NULL en el DELETE); hooks NULL = solo
 * registro (getSortIndex/sortInventory); touch NULL -> EXIT. */
void shop_delete_multi_key(Shop *s)
{
    const void *item;
    int item_max;
    int kc;
    int id;
    int qty;
    int sort;
    int ret;

    s->dmk_count++;
    if (*s->bkey_1066f8 == 0)               /* ldrb @0x2c5ea; beq EXIT
                                             * @0x2c5ee-f0 */
        return;                             /* b 0x2c740 */
    item = s->item_ptr ? s->item_ptr[0] : NULL;
                                            /* ldr [r4,r3] @0x2c5f6-fa
                                             * (slot 0x2c74c -> 0x79624;
                                             * sustitucion NULL del port) */
    item_max = item ? (int)(((const uint8_t *)item)[2] |
                            (((const uint8_t *)item)[3] << 8)) : 0;
                                            /* cmp r1,#0; beq @0x2c5fc;
                                             * ldrh [r1,#2] @0x2c600
                                             * (r2 = 0 si rec NULL) */
    kc = *s->keycode_1066f4;                /* ldr @0x2c604-8 (slot
                                             * 0x2c750 -> 0x79258) */

    if (kc == -1 || kc == 0x32) {           /* adds r0,r3,#1; beq
                                             * @0x2c60a-c (kc==-1); cmp
                                             * #0x32; beq @0x2c63e-42 */
        qty = s->g_10ea52;                  /* ldr [0x2c754] r1; ldrh
                                             * r4,[r1] @0x2c65c-8; (s16)
                                             * lsls/asrs @0x2c660-4 */
        if ((int16_t)qty > 999 ||           /* cmp r3,r0 (0x3e7 pool
                                             * 0x2c758); bgt @0x2c666-8 */
            (int16_t)qty + 9 >= (int16_t)item_max) {
                                            /* adds r3,#9 @0x2c66a;
                                             * (s16)r2 @0x2c668-c; cmp;
                                             * bge @0x2c670-2 */
            s->g_10ea52 = (uint16_t)item_max;
                                            /* strh r2,[r5] @0x2c678
                                             * (wrap al max) */
            return;                         /* b 0x2c740 @0x2c67a */
        }
        s->g_10ea52 = (uint16_t)(qty + 0xa);
                                            /* adds r4,#0xa @0x2c672;
                                             * strh @0x2c674 */
        return;                             /* b 0x2c740 @0x2c676 */
    }
    if (kc == -2 || kc == 0x38) {           /* adds r3,#2; beq @0x2c62a-e
                                             * (kc==-2); cmp #0x38; beq
                                             * @0x2c64c-54 */
        qty = s->g_10ea52;                  /* ldrh r1,[r3] @0x2c684;
                                             * (s16) @0x2c686-8a */
        if ((int16_t)qty > 0xa) {           /* cmp #0xa; ble @0x2c68c-90 */
            s->g_10ea52 = (uint16_t)(qty - 0xa);
                                            /* subs r1,#0xa @0x2c692;
                                             * strh @0x2c694 */
            return;                         /* b 0x2c740 @0x2c696 */
        }
        s->g_10ea52 = 1;                    /* movs r2,#1 @0x2c698;
                                             * strh @0x2c69a */
        return;                             /* b 0x2c740 @0x2c69c */
    }
    if (kc == -3 || kc == 0x34) {           /* adds r0,r3,#3; beq
                                             * @0x2c62a-c (kc==-3); cmp
                                             * #0x34; beq @0x2c632-6 */
        qty = s->g_10ea52;                  /* ldrh r0,[r1] @0x2c69e;
                                             * (s16) @0x2c6a0-4 */
        if ((int16_t)qty > 1) {             /* subs r0,#1 @0x2c6a6; cmp
                                             * #1; bgt @0x2c6a8-aa */
            s->g_10ea52 = (uint16_t)(qty - 1);
                                            /* b 0x2c6bc: strh r0 */
            return;                         /* (cae al strh 0x2c6bc) */
        }
        if ((int16_t)qty != 1)              /* bne EXIT @0x2c6aa */
            return;                         /* b 0x2c740 @0x2c6ac */
        s->g_10ea52 = (uint16_t)item_max;   /* strh r2,[r1] @0x2c6ac
                                             * (wrap al max) */
        return;                             /* b 0x2c740 @0x2c6ae */
    }
    if (kc == -4 || kc == 0x36) {           /* adds r0,r3,#4; beq
                                             * @0x2c60e-10 (kc==-4); cmp
                                             * #0x36; beq @0x2c646-8 */
        qty = s->g_10ea52;                  /* ldrh r0,[r1] @0x2c6b8;
                                             * (s16) @0x2c6ba-e; (s16)max
                                             * @0x2c6aa-c */
        if ((int16_t)qty >= (int16_t)item_max) {
                                            /* cmp r3,r2; bge
                                             * @0x2c6bc-c0 */
            if ((int16_t)qty == (int16_t)item_max) {
                                            /* cmp r3,r2; bne
                                             * @0x2c6c2-c4 */
                s->g_10ea52 = 1;            /* movs r3,#1 @0x2c6c8;
                                             * strh @0x2c6ca */
            }
            return;                         /* b 0x2c740 @0x2c6c6/ce */
        }
        s->g_10ea52 = (uint16_t)(qty + 1);  /* adds r0,#1 @0x2c6c2;
                                             * strh @0x2c6c4 (cae de
                                             * 0x2c6c0) */
        return;                             /* b 0x2c740 @0x2c6c6 */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r3,#5; beq @0x2c61e-20
                                             * (kc==-5); cmp #0x36; blt
                                             * @0x2c64c-8 (kc==0x35) */
        id = item ? (int)(int16_t)(((const uint8_t *)item)[0] |
                                   (((const uint8_t *)item)[1] << 8)) : 0;
                                            /* movs r2,#0; ldrsh r5,[r1]
                                             * @0x2c6d0-4 (r1 = rec del
                                             * prologo; sustitucion NULL
                                             * del port -> id 0) */
        qty = (int16_t)(uint16_t)s->g_10ea52;
                                            /* ldr r3,[0x2c754]; ldrh
                                             * r6,[r3] @0x2c6d8-da;
                                             * lsls/asrs r1 @0x2c6fa-fe */
        if (inven_get_item_inven_type(id) == 0) {
                                            /* bl 0x62930 @0x2c6da; cmp
                                             * r0,#0; bne @0x2c6de-e0 */
            s->gsort_count++;
            s->gsort_last_a = (int8_t)s->g_10ea51;
                                            /* ldrsb r0,[0x10ea51]
                                             * @0x2c6e8 (slot 0x2c75c ->
                                             * 0x796cc) */
            s->gsort_ret = s->get_sort_index
                             ? s->get_sort_index(s->gsort_last_a) : 0;
                                            /* bl 0x630d4 @0x2c6ea;
                                             * (u8)ret lsls/lsrs
                                             * @0x2c6ee-f2 */
            sort = (int8_t)s->gsort_ret;    /* lsls/asrs r2 @0x2c6fa-fc */
        } else {
            sort = (int8_t)s->g_10ea50;     /* ldrb r2,[0x10ea50]
                                             * @0x2c6f6-8 (slot 0x2c760
                                             * -> 0x796ec); (s8) via
                                             * lsls/asrs @0x2c6fa-fc */
        }
        ret = popup_remove_item(s, id, qty, sort);
                                            /* bl 0x62f88 @0x2c704 */
        if (ret != 0) {                     /* cmp r0,#0; beq 0x2c732
                                             * @0x2c708-0a */
            if (s->g_10673c != 0) {         /* ldrb [0x10673c]
                                             * @0x2c70e-10 (slot 0x2c764
                                             * -> 0x7934c); beq @0x2c714 */
                s->sinv_count++;
                s->sinv_last_a = 0;         /* movs r0,#0 @0x2c716 */
                if (s->sort_inventory)      /* bl 0x629d8 @0x2c718:
                                             * hook SOLO para op legacy
                                             * deleteMulti (u100) */
                    s->sort_inventory(s->sinv_last_a);
                else
                    inven_sort_inventory(s->sinv_last_a);
                                            /* u111: real (sortInventory
                                             * @0x629d8, arg 0) */
            }
            popup_spif(s, msg_1911, SPIF_C_OK);
                                            /* bl 0x2b334 @0x2c72e
                                             * (r0=0, r1=-1 @0x2c720-2,
                                             * r2 = 0x75dc4 KEY_STR_1911
                                             * @0x2c71c-26, r3 = 0xfff9d7
                                             * pool 0x2c770 @0x2c72a, sp
                                             * -1 @0x2c72c, sp+4 1
                                             * @0x2c71e) */
        }
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x2c732;
                                             * movs r1,#0 @0x2c734; bl
                                             * 0x58a20 @0x2c740 (SIEMPRE,
                                             * tambien con ret == 0) */
        return;                             /* b 0x2c740 @0x2c736/3e */
    }
    if (kc == 0x30 || kc == -0x10) {        /* cmp #0x30; beq @0x2c63a-e;
                                             * adds r2,#0x10; bne
                                             * @0x2c618-1c (kc==-0x10 ->
                                             * 0x2c61e) */
        forge_set_popup_type(s, 0);         /* movs r0,#0 @0x2c736; bl
                                             * 0x29e14 @0x2c738 */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c @0x2c73a;
                                             * movs r1,#0 @0x2c73c; bl
                                             * 0x58a20 @0x2c740 */
        return;                             /* b 0x2c740 @0x2c73e */
    }
    return;                                 /* b 0x2c740 @0x2c60c/644 */
}

void shop_delete_multi_touch(Shop *s)
{
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* *(int*)*(0x79210) @0x2c784
                                             * -> [sp,#0xc]; sustitucion
                                             * NULL del port */
    int ybase = s->ccp_ybase ? *s->ccp_ybase : 0;
                                            /* *(int*)*(0x79214) @0x2c78a
                                             * -> [sp,#0x10] */
    int tx, ty;
    const void *item;
    int item_max;
    int id;
    int qty;
    int sort;
    int ret;
    int res4;
    int res5;

    s->dmt_count++;
    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre
                                             * valido (getTouchEvent bl
                                             * 0x22e24 @0x2c778 -> r4) */
    tx = (int)((const uint32_t *)s->touch_1066d0)[0];
                                            /* ldr [r4] @0x2c7ac */
    ty = (int)((const uint32_t *)s->touch_1066d0)[1];
                                            /* ldr [r4,#4] @0x2c7ae */
    if (s->touch_1066d0[0x10] != 0)         /* readyTouchPress bl
                                             * 0x22d60 @0x2c792; cmp;
                                             * bne @0x2c796-a */
        return;                             /* b 0x2c902 @0x2c79a */
    item = s->item_ptr ? s->item_ptr[0] : NULL;
                                            /* ldr r7,[r3] @0x2c79e-a2
                                             * (slot 0x2c914 -> 0x79624;
                                             * ptr guardado en
                                             * [sp,#0x14] @0x2c7a2 para
                                             * el R5) */
    item_max = item ? (int)(((const uint8_t *)item)[2] |
                            (((const uint8_t *)item)[3] << 8)) : 0;
                                            /* cmp r7,#0; beq @0x2c7a4-6;
                                             * ldrh r7,[r7,#2] @0x2c7a8
                                             * (r7 = 0 si rec NULL) */

    if (shop_touch_in_box(s, tx, ty, split - 0x1e, ybase - 0x32,
                          0x3c, 0x3c) != 0) {
                                            /* Rect1 bl 0x22fac
                                             * @0x2c7c2 (r2=[sp,#0xc]-0x1e
                                             * @0x2c7b4-b6; r3=[sp,#0x10]
                                             * -0x32 @0x2c7b6; sp=sp+4=0x3c
                                             * @0x2c7ba) */
        int q16 = (int16_t)(uint16_t)s->g_10ea52;
                                            /* ldrh r0,[r2] @0x2c7cc;
                                             * (s16) lsls/asrs
                                             * @0x2c7ce-d2 */
        if (q16 > 999 ||                    /* cmp r3,r1 (0x3e7 pool
                                             * 0x2c91c); bgt @0x2c7d4-6 */
            q16 + 9 >= (int16_t)item_max) {
                                            /* (s16)r7 @0x2c7d8-c; adds
                                             * r3,#9 @0x2c7da; cmp; bge
                                             * @0x2c7de-e0 */
            s->g_10ea52 = (uint16_t)item_max;
                                            /* strh r7,[r4] @0x2c7e8
                                             * (wrap al max) */
            return;                         /* b 0x2c902 @0x2c7ea */
        }
        s->g_10ea52 = (uint16_t)(s->g_10ea52 + 0xa);
                                            /* adds r0,#0xa @0x2c7e2;
                                             * strh @0x2c7e4 */
        return;                             /* b 0x2c902 @0x2c7e6 */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x1e, ybase + 0xa,
                          0x3c, 0x28) != 0) {
                                            /* Rect2 bl 0x22fac
                                             * @0x2c7fa (r3=[sp,#0x10]+0xa
                                             * @0x2c7f2; sp+4=0x28
                                             * @0x2c7f4) */
        int q16 = (int16_t)(uint16_t)s->g_10ea52;
                                            /* ldrh r1,[r3] @0x2c806;
                                             * (s16) @0x2c808-c */
        if (q16 > 0xa) {                    /* cmp #0xa; ble @0x2c80e-10 */
            s->g_10ea52 = (uint16_t)(s->g_10ea52 - 0xa);
                                            /* subs r1,#0xa @0x2c812;
                                             * strh @0x2c814 */
        } else {
            s->g_10ea52 = 1;                /* movs r2,#1 @0x2c816;
                                             * strh @0x2c818 */
        }
        return;                             /* b 0x2c902 @0x2c816/1a */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x5a, ybase - 0x14,
                          0x3c, 0x3c) != 0) {
                                            /* Rect3 bl 0x22fac
                                             * @0x2c82e (r2=[sp,#0xc]-0x5a
                                             * @0x2c826-8; r3=[sp,#0x10]
                                             * -0x14 @0x2c824) */
        int q16 = (int16_t)(uint16_t)s->g_10ea52;
                                            /* ldrh r1,[r2] @0x2c83a;
                                             * (s16) @0x2c83c-40 */
        if (q16 > 1) {                      /* subs r1,#1 @0x2c842; cmp
                                             * #1; bgt @0x2c844-6 ->
                                             * 0x2c878 */
            s->g_10ea52 = (uint16_t)(s->g_10ea52 - 1);
                                            /* strh r1,[r2] @0x2c878 */
        } else if (q16 == 1) {              /* bne EXIT @0x2c846 */
            s->g_10ea52 = (uint16_t)item_max;
                                            /* strh r7,[r2] @0x2c848
                                             * (wrap al max) */
        }
        return;                             /* b 0x2c902 @0x2c848/4a */
    }
    res4 = shop_touch_in_box(s, tx, ty, split + 0x1e, ybase - 0x14,
                             0x3c, 0x3c);
                                            /* Rect4 bl 0x22fac
                                             * @0x2c85a (r2=[sp,#0xc]+0x1e
                                             * @0x2c852-4); str r0,[sp,#8]
                                             * @0x2c85e */
    if (res4 != 0) {                        /* cmp r0,#0; beq 0x2c886
                                             * @0x2c860-2 */
        int q16 = (int16_t)(uint16_t)s->g_10ea52;
                                            /* ldrh r1,[r2] @0x2c86c;
                                             * (s16) @0x2c86e-72; (s16)r7
                                             * @0x2c864-8 */
        if (q16 >= (int16_t)item_max) {     /* cmp r3,r7; bge
                                             * @0x2c874-6 */
            if (q16 == (int16_t)item_max) { /* cmp r3,r7; bne
                                             * @0x2c87c-e */
                s->g_10ea52 = 1;            /* movs r3,#1 @0x2c880;
                                             * strh @0x2c882 */
            }
        } else {
            s->g_10ea52 = (uint16_t)(s->g_10ea52 + 1);
                                            /* adds r1,#1 @0x2c876;
                                             * strh @0x2c878 */
        }
        return;                             /* b 0x2c902 @0x2c87a/84 */
    }
    res5 = shop_touch_in_box(s, tx, ty, split - 0x28, ybase + 0x36,
                             0x50, 0x23);
                                            /* Rect5 bl 0x22fac
                                             * @0x2c89a (r2=[sp,#0xc]-0x28
                                             * @0x2c890-2; r3=[sp,#0x10]
                                             * +0x36 @0x2c894-6; sp=0x50,
                                             * sp+4=0x23); subs
                                             * r6,r0,#0 @0x2c89e */
    if (res5 != 0) {                        /* beq 0x2c8de @0x2c8a0 */
        const void *rec = s->item_ptr ? s->item_ptr[0] : NULL;
                                            /* ldr r4,[sp,#0x14]
                                             * @0x2c8a2; ldr r3,[r4]
                                             * @0x2c8a4 */
        id = rec ? (int)(int16_t)(((const uint8_t *)rec)[0] |
                                  (((const uint8_t *)rec)[1] << 8)) : 0;
                                            /* movs r2,#0; ldrsh r0,[r3]
                                             * @0x2c8a8 (sustitucion NULL
                                             * del port -> id 0) */
        qty = (int16_t)(uint16_t)s->g_10ea52;
                                            /* ldr r3,[0x2c918]; ldrsh
                                             * r1,[r3] @0x2c8ae-b2 ((s16)
                                             * directo) */
        sort = (int8_t)s->g_10ea51;         /* ldrsb r2,[0x10ea51]
                                             * @0x2c8b6-b8 (slot 0x2c920
                                             * -> 0x796cc; SIN
                                             * getItemInvenType /
                                             * getSortIndex) */
        ret = popup_remove_item(s, id, qty, sort);
                                            /* bl 0x62f88 @0x2c8ba */
        if (ret != 0) {                     /* cmp r0,#0; beq 0x2c8d8
                                             * @0x2c8be-c0 */
            s->spif_count++;                /* bl 0x2b334 @0x2c8d4 */
            s->spif_last_a = res4;          /* ldr r0,[sp,#8] @0x2c8ce
                                             * (ret R4 = 0: R4/R5
                                             * disjuntos) */
            s->spif_last_msg = MSG_1911;    /* r2 = 0x494f6 + pc 0x2c8ce
                                             * = 0x75dc4 @0x2c8c2-ca */
            s->spif_last_c = SPIF_C_OK;     /* 0xfff9d7 pool 0x2c928
                                             * @0x2c8d0 */
            s->spif_last_d = -1;            /* rsbs r1,r1 @0x2c8c8 */
            s->spif_last_e = 1;             /* sp+4 = 1 @0x2c8ca */
            if (s->set_popup_info)
                s->set_popup_info(res4, -1, msg_1911, SPIF_C_OK,
                                  -1, 1);   /* sp[0] = -1 @0x2c8d2;
                                             * SIN sortInventory aqui */
        }
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x2c8d8;
                                             * movs r1,#0 @0x2c8da; bl
                                             * 0x58a20 @0x2c900 (SIEMPRE,
                                             * tambien con ret == 0) */
        return;                             /* b 0x2c902 @0x2c8de */
    }
    if (shop_touch_in_box(s, tx, ty, split + 0x5f, ybase - 0x5f,
                          0x28, 0x28) != 0) {
                                            /* Rect6 bl 0x22fac
                                             * @0x2c8ee (r2=[sp,#0xc]+0x5f
                                             * @0x2c8e4-6; r3=[sp,#0x10]
                                             * -0x5f @0x2c8e8; sp=sp+4=0x28
                                             * @0x2c8ea) */
        forge_set_popup_type(s, res5);      /* adds r0,r6 (0) @0x2c8f6;
                                             * bl 0x29e14 @0x2c8f8 */
        do_play(s, 0x1c, res5);             /* movs r0,#0x1c @0x2c8fa;
                                             * adds r1,r6 @0x2c8fc; bl
                                             * 0x58a20 @0x2c900 */
        return;                             /* b 0x2c902 @0x2c8fe */
    }
    return;                                 /* b 0x2c902 @0x2c8fe */
}

/* ===================== drawShopInventory @0x46304 =====================
 * ELF 0x36304..0x368fa (Ghidra 0x46304). Grilla 4x4 de items de la
 * tienda, 3 variantes segun *(u8*)tab (slot 0x7972c):
 *   tab==3 -> loop A sobre records 0x6a (recs_a/cnt_a/cur_a=shop3);
 *   tab==4 -> loop B identico con recs_b/cnt_b/cur_b=shop4;
 *   otro   -> loop C sobre lista de ids (idlist_var doble puntero,
 *             cur_c=dst del popup, write-back del holder por celda).
 * SetScale de celda seleccionada: loops A/B pasan r0=i (bucle), loop C
 * pasa 3 (movs r0,#3 @0x46774). Cola comun: drawGold(0xf0,
 * *gold_y-0x19, *gold_val) @0x468e4..f4. */

#define INV_BG_COLOR 0x2e466c       /* GRP_SetColor(DAT_0004664c) @0x4630a */

static uint32_t inv_asset(const Shop *s, int off)
{
    return s->inv_assets ? *(const uint32_t *)((const char *)s->inv_assets
                                               + off) : 0;
}

static int inv_idlist_id(const Shop *s, int idx)
{
    const int16_t *arr;

    if (!s->inv_idlist_var)
        return 0;
    arr = (const int16_t *)(intptr_t)*s->inv_idlist_var;
    return arr ? arr[idx] : 0;
}

static int inv_item_color(const Shop *s, int id, int off)
{
    const uint8_t *ir = (const uint8_t *)s->inv_itemdb;

    if (!ir)
        return 0;
    return (int8_t)ir[id * 9 + off];
}

static void inv_set_color(Shop *s, int c)
{
    s->gsc_count++;
    s->gsc_last = c;
    if (s->grp_set_color)
        s->grp_set_color(c);
}

static void inv_set_alpha(Shop *s, int a)
{
    s->gsa_count++;
    s->gsa_last = a;
    if (s->grp_set_alpha)
        s->grp_set_alpha(a);
}

static void inv_set_scale(Shop *s, int v)
{
    s->gss_count++;
    s->gss_last = v;
    if (s->grp_set_scale)
        s->grp_set_scale(v);
}

static void inv_fill_box(Shop *s, int x, int y, int w, int h, int a, int b)
{
    s->gfb_count++;
    s->gfb_last[0] = x;
    s->gfb_last[1] = y;
    s->gfb_last[2] = w;
    s->gfb_last[3] = h;
    s->gfb_last[4] = a;
    s->gfb_last[5] = b;
    if (s->grp_fill_box)
        s->grp_fill_box(x, y, w, h, a, b);
}

static void inv_draw_image(Shop *s, int id, int x, int y)
{
    s->gdi_count++;
    s->gdi_last_id = id;
    s->gdi_last_x = x;
    s->gdi_last_y = y;
    if (s->grp_draw_image)
        s->grp_draw_image(id, x, y);
}

static void inv_active_box(Shop *s, int x, int y, int w, int h)
{
    s->gab_count++;
    s->gab_last[0] = x;
    s->gab_last[1] = y;
    s->gab_last[2] = w;
    s->gab_last[3] = h;
    if (s->draw_game_ui_active_box)
        s->draw_game_ui_active_box(x, y, w, h);
}

static int inv_str_len(Shop *s)
{
    int r;

    s->gisl_count++;
    r = s->get_image_string_length ? s->get_image_string_length("")
                                   : 0;
    s->gisl_last = r;
    return r;
}

static int inv_item_str_color(Shop *s, int c)
{
    int r = 0;

    s->gisc_count++;
    s->gisc_last = c;
    if (s->get_item_str_color)
        r = s->get_item_str_color(c);
    return r;
}

static void inv_draw_string(Shop *s, int x, int y, int f)
{
    s->gds_count++;
    s->gds_last_x = x;
    s->gds_last_y = y;
    if (s->gl_draw_string)
        s->gl_draw_string(s->inv_namebuf, x, y, f);
}

static int inv_check_wear(Shop *s, int idx, const void *recs)
{
    const char *p = (const char *)recs;
    int r;

    s->cwi_count++;
    r = s->check_wear_item_inven
        ? s->check_wear_item_inven(p ? p + idx * 0x6a : NULL, -1) : 1;
    s->cwi_last = r;
    return r;
}

static void inv_draw_sub(Shop *s, int x, int y, int spr, int row)
{
    s->gsi_count++;
    s->gsi_last_spr = spr;
    s->gsi_last_row = row;
    if (s->grp_draw_sub_image)
        s->grp_draw_sub_image(x, y, 0x12, 0x12, spr, row);
}

/* Bloque de nombre @0x463e8..0x46470 (A/B) y @0x467ca..0x46864 (C):
 * strcpy(namebuf, src) + len + caja + color + draw. */
static void inv_name_block(Shop *s, int off, int color, int x2, int y2)
{
    int len;
    int tx;
    int ty;

    s->inv_name_last = off;
    len = inv_str_len(s);
    inv_set_color(s, 0);                    /* adds r0,r5/#0, r5=0 */
    inv_set_alpha(s, 0x64);                 /* movs r0,#0x64 @0x4641c */
    tx = x2 + 0xc - (len >> 1);             /* @0x46424..2c */
    ty = y2 - 0x11;                         /* subs #0x11 @0x46434 */
    inv_fill_box(s, tx - 2, ty, len + 4, 0x10, 0, 1);
    inv_item_str_color(s, color);           /* bl 0x39b40 @0x4645c */
    inv_set_color(s, 0);                    /* @0x46460 */
    inv_draw_string(s, tx, ty, 0);          /* bl 0x7c414 @0x4646c */
}

static void inv_draw_sub_for(Shop *s, int id, int x14, int y14)
{
    const uint8_t *ir = (const uint8_t *)s->inv_itemdb;
    int type;
    int spr;
    int row;

    type = ir ? (int8_t)ir[id * 9 + 8] : 0;     /* ldrsb [r1,#8] */
    spr = s->inv_sprtab ? s->inv_sprtab[type] : 0;  /* ldr [r2,r3<<2] */
    row = ir ? (int8_t)ir[id * 9 + 3] * 0x12 : 0;   /* ldrsb #3, muls 0x12 */
    inv_draw_sub(s, x14, y14, spr, row);        /* bl 0x79668 @0x46510 */
}

/* Loops A/B (tab 3/4): records de 0x6a (id s16 @+0, color @+0x12,
 * nombre @+0x2a). SetScale(i) en celda seleccionada (@0x463ae con
 * r0 = contador del bucle). */
static void inv_draw_recs(Shop *s, int px, int py, const void *recs,
                          const uint8_t *cntp, const uint8_t *curp)
{
    const uint8_t *ps = (const uint8_t *)recs;
    int count = cntp ? (int8_t)*cntp : 0;   /* ldrsb @0x463e2 */
    int cursor = curp ? (int8_t)*curp : 0;  /* ldrsb @0x463a4 */
    int i;

    for (i = 0; i < 0x10; i++) {
        int x2 = px + (i & 3) * 0x32;       /* @0x4635c..72 */
        int y2 = py + ((int8_t)i >> 2) * 0x28;
        int x14 = x2 + 0x14;
        int y14 = y2 + 0x14;

        if (cursor == i) {                  /* cmp @0x463aa */
            inv_set_scale(s, i);            /* bl 0x79240, r0=i @0x463ae */
            inv_draw_image(s, (int)inv_asset(s, 0x90), x14, y14);
            inv_active_box(s, x14, y14, 0x24, 0x24);   /* bl 0x717a4 */
            if (i < count && (!s->inv_flag || *s->inv_flag != 1)) {
                int off = cursor * 0x6a + 0x2a; /* @0x463fe..406 */

                inv_name_block(s, off,
                               ps ? (int8_t)ps[cursor * 0x6a + 0x12] : 0,
                               x2, y2);
            }
        } else {
            inv_set_scale(s, 3);            /* movs r0,#3 @0x46472 */
            inv_draw_image(s, (int)inv_asset(s, 0x8c), x14, y14);
        }
        if (i < count) {                    /* cmp @0x46496 */
            int w = inv_check_wear(s, i, ps);   /* bl 0x381a0 @0x464a8 */

            if (w == 0) {                   /* subs r5; bne @0x464ac */
                inv_set_alpha(s, 0x50);     /* @0x464b0 */
                inv_set_color(s, 0xff0000); /* 0xff<<16 @0x464b6 */
                inv_fill_box(s, x14, y14, 0x19, 0x18, 4, 0);
            }
            inv_set_scale(s, 3);            /* movs r0,#3 @0x464d0 */
            {
                int id = 0;

                if (ps)
                    id = (int16_t)(ps[i * 0x6a] | (ps[i * 0x6a + 1] << 8));
                                            /* ldrsh [ps+i*0x6a] @0x464de */
                inv_draw_sub_for(s, id, x14, y14);
            }
        }
    }
}

/* Loop C (tab otro): lista de ids s16; write-back
 * *idlist_var = *idlist_init por celda con i<count (@0x4688c..98);
 * nombre por idlist[cur] (0x2d), subimagen por idlist[i]. */
static void inv_draw_list(Shop *s, int px, int py)
{
    int count = s->inv_cnt_c ? (int8_t)*s->inv_cnt_c : 0;
    int cursor = s->inv_cur_c ? (int8_t)*s->inv_cur_c : 0;
    int i;

    for (i = 0; i < 0x10; i++) {
        int x2 = px + (i & 3) * 0x32;       /* @0x4673e..52 */
        int y2 = py + ((int8_t)i >> 2) * 0x28;
        int x14 = x2 + 0x14;
        int y14 = y2 + 0x14;

        if (cursor == i) {                  /* cmp @0x4678c */
            inv_set_scale(s, 3);            /* movs r0,#3 @0x46774 */
            inv_draw_image(s, (int)inv_asset(s, 0x90), x14, y14);
            inv_active_box(s, x14, y14, 0x24, 0x24);
            if (i < count && (!s->inv_flag || *s->inv_flag != 1)) {
                int id = inv_idlist_id(s, cursor);  /* ldrsh @0x467ea */
                int off = id * 0x2d;        /* muls #0x2d @0x467ee */

                inv_name_block(s, off,
                               inv_item_color(s, id, 1), x2, y2);
            }
        } else {
            inv_set_scale(s, 3);
            inv_draw_image(s, (int)inv_asset(s, 0x8c), x14, y14);
        }
        if (i < count) {                    /* cmp @0x46888 */
            if (s->inv_idlist_var && s->inv_idlist_init)
                *s->inv_idlist_var = *s->inv_idlist_init;
                                            /* str r3,[r5] @0x46898 */
            inv_set_scale(s, 3);            /* movs r0,#3 @0x4688e */
            inv_draw_sub_for(s, inv_idlist_id(s, i), x14, y14);
        }
    }
}

void shop_inventory_draw(Shop *s, int px, int py)
{
    int tab;

    inv_set_color(s, INV_BG_COLOR);         /* bl 0x79228 @0x4630e */
    inv_fill_box(s, px - 0x19, py - 0xb, 0xeb, 0xb4, 0, 3);
                                            /* bl 0x79370 @0x46328 */
    tab = s->inv_tab ? (int8_t)*s->inv_tab : 0;     /* ldrsb @0x4633a */
    if (tab == 3)                           /* cmp r2,r6(3) @0x46344 */
        inv_draw_recs(s, px, py, s->inv_recs_a, s->inv_cnt_a,
                      s->inv_cur_a);
    else if (tab == 4)                      /* cmp r3,#4 @0x4634a */
        inv_draw_recs(s, px, py, s->inv_recs_b, s->inv_cnt_b,
                      s->inv_cur_b);
    else
        inv_draw_list(s, px, py);           /* b 0x4673e @0x4634e */
    /* drawGold @0x468e4..f4 (cola comun de las 3 ramas). */
    s->dg_count++;
    s->dg_last[0] = 0xf0;
    s->dg_last[1] = s->inv_gold_y ? *s->inv_gold_y - 0x19 : -0x19;
    s->dg_last[2] = s->inv_gold_val ? *s->inv_gold_val : 0;
    if (s->draw_gold)
        s->draw_gold(0xf0, s->dg_last[1], s->dg_last[2]);
}

/* ================= drawShop @ELF 0x36928..0x36e96 (unidad 5) ============ */

/* Colores del drawShop (pool 0x46c2c..0x46ed4). */
#define DS_TITLE_COLOR 0xded7de     /* @0x469a4 */
#define DS_BUY_COLOR   0x1d8ff      /* @0x46c3c */
#define DS_SELL_COLOR  0x99b2da     /* @0x46c44 */
#define DS_DIV_COLOR   0x313958     /* @0x46c54 @0x46aa2 */
#define DS_MARK_COLOR  0xf8d60b     /* @0x46ade (marca precio en venta) */
#define DS_BOX_COLOR   0x292c4a     /* @0x46c68 caja del precio */
#define DS_LBL_COLOR   0xa8bbf8     /* @0x46c6c etiqueta "Price" */
#define DS_PRICE_COLOR 0xe09e00     /* @0x46d1a precio comprado */

/* Tablas de multiplicador (s8) por tipo de item rec[0x12]:
 * tab2==3 @G0x877ee, tab2==4 @G0x877f3 (mismo contenido que la inline
 * 0x777f8 de la unidad 3); default 0 si t > 4 (@0x46b56/0x46bcc). */
static const int8_t ds_mult_tab[5] = {1, 5, 0xa, 1, 1};

/* Strings pc-rel (constantes del .so): titulo @G0x86318, etiquetas
 * "BUY"/"SELL" @G0x86323/0x86327, caja "Price" @G0x85c1f y formato
 * "%d" @G0x84e30 (comunes a las 4 ramas de precio). */
#define DS_TITLE_STR "KEY_STR_37"
#define DS_BUY_STR   "BUY"
#define DS_SELL_STR  "SELL"
#define DS_PRICE_STR "Price"
#define DS_FMT_STR   "%d"

/* Dispatch de pagina (@0x4692c..0x46976 y copia @0x469c2..0x46a00):
 * tab 1 -> cnt **(0x794ac), recs *(0x7961c); tab 2 -> **(0x794b0),
 * *(0x79314); tab 0 -> **(0x792e4), *(0x792e8); otro -> cnt 0,
 * recs NULL (@0x46970). */
static void ds_page_pick(const Shop *s, int tab, int *cnt,
                         const void **recs)
{
    if (tab == 1) {                         /* cmp #1 beq @0x4693e */
        *cnt = s->ds_cnt_p1 ? (int8_t)*s->ds_cnt_p1 : 0;
        *recs = s->items_122e08;            /* slot 0x7961c @0x4695c */
    } else if ((int8_t)(uint8_t)tab == 2) { /* (s8) cmp #2 @0x46940 */
        *cnt = s->ds_cnt_p2 ? (int8_t)*s->ds_cnt_p2 : 0;
        *recs = s->items_120646;            /* slot 0x79314 @0x46968 */
    } else if ((int8_t)(uint8_t)tab == 0) { /* (s8) cmp #0 @0x46944 */
        *cnt = s->ds_cnt_p0 ? (int8_t)*s->ds_cnt_p0 : 0;
        *recs = s->items_123b4a;            /* slot 0x792e8 @0x46950 */
    } else {
        *cnt = 0;                           /* movs r4,#0 @0x46970 */
        *recs = NULL;                       /* @0x46974 */
    }
}

static void ds_ui_box(Shop *s, int x, int y, int w, int h, int a, int b)
{
    s->dgx_count++;
    s->dgx_last[0] = x;
    s->dgx_last[1] = y;
    s->dgx_last[2] = w;
    s->dgx_last[3] = h;
    s->dgx_last[4] = a;
    s->dgx_last[5] = b;
    if (s->draw_game_ui_box)
        s->draw_game_ui_box(x, y, w, h, a, b);
}

static void ds_ui_width_box(Shop *s, int x, int y, int w, int a, int b)
{
    s->dgw_count++;
    s->dgw_last[0] = x;
    s->dgw_last[1] = y;
    s->dgw_last[2] = w;
    s->dgw_last[3] = a;
    s->dgw_last[4] = b;
    if (s->draw_game_ui_width_box)
        s->draw_game_ui_width_box(x, y, w, a, b);
}

static void ds_font(Shop *s, int v)
{
    s->gsft_count++;
    s->gsft_last = v;
    if (s->gl_set_font_type)
        s->gl_set_font_type(v);
}

static void ds_thick_string(Shop *s, const char *str, int x, int y, int f)
{
    s->dts_count++;
    s->dts_last_x = x;
    s->dts_last_y = y;
    s->dts_last_f = f;
    if (s->draw_thick_string)
        s->draw_thick_string(str, x, y, f);
}

/* Cola comun de precio (@0x46d14..0x46daa): sprintf(namebuf, "%d",
 * price); SetColor(0xe09e00); GL_DrawString(buf, x, y, 2). */
static void ds_price_tail(Shop *s, int price, int x, int y)
{
    if (s->inv_namebuf)
        sprintf(s->inv_namebuf, DS_FMT_STR, price);  /* blx @0x46d16 */
    inv_set_color(s, DS_PRICE_COLOR);                /* @0x46d1c */
    inv_draw_string(s, x, y, 2);                     /* b 0x46da8 */
}

/* Precio compra tab2==3/4 (@0x46af8/0x46b6e): caja + "Price" +
 * ptbl[(s16)recs[cur*0x6a]] * mult(recs[cur*0x6a+0x12]). */
static void ds_price_recs(Shop *s, int split, const void *recs,
                          const uint8_t *cntp, const uint8_t *curp)
{
    const uint8_t *ps = (const uint8_t *)recs;
    int cur = curp ? (int8_t)*curp : 0;     /* ldrsb @0x46b06/0x46b7c */
    int cnt = cntp ? (int8_t)*cntp : 0;     /* ldrb+sxtb @0x46b08 */
    int t;
    int mult;
    int id;
    int price;
    const int32_t *ptbl = s->price_table;   /* slot 0x79640 @0x46be2 */

    if (cur >= cnt)                         /* blt @0x46b10/0x46b86 */
        return;                             /* b 0x46dae @0x46b12 */
    inv_set_color(s, DS_BOX_COLOR);         /* @0x46b16/0x46b8a */
    inv_fill_box(s, split - 0x7d, 0x3a, 0x66, 0xe, 0, 2);
                                            /* [sp,0xc]=split-0x7d
                                             * @0x46adc, [sp]=r4=0,
                                             * [sp,4]=2 @0x46b20/0x46b96 */
    inv_set_color(s, DS_LBL_COLOR);         /* @0x46b2e/0x46ba4 */
    inv_draw_string(s, split - 0x79, 0x39, 0);  /* @0x46b3e/0x46bb4 */
    t = ps ? ps[cur * 0x6a + 0x12] : 0;     /* ldrb [recs+cur*0x6a+0x12]
                                             * @0x46b52/0x46bc8 */
    mult = (t >= 0 && t <= 4) ? ds_mult_tab[t] : 0;
                                            /* bhi @0x46b5a/0x46bd0 */
    id = ps ? (int16_t)(ps[cur * 0x6a] |
                        (ps[cur * 0x6a + 1] << 8)) : 0;
                                            /* ldrsh [recs+cur*0x6a]
                                             * @0x46bf8/0x46bfa */
    price = ptbl ? (int)ptbl[id] * (int8_t)mult : 0;
                                            /* ldr [r3<<2 + ptbl]
                                             * @0x46bfe; muls @0x46c00 */
    ds_price_tail(s, price, split - 0x1f, 0x39);
}

/* Precio compra tab2 "otro" (@0x46ca0..0x46d12): caja + "Price" +
 * write-back *idlist_var = *idlist_init (@0x46cfa) + ptbl[(s16)
 * idlist[(s8)*dst]] sin multiplicador. */
static void ds_price_otro(Shop *s, int split)
{
    int cur = s->inv_cur_c ? (int8_t)*s->inv_cur_c : 0;
                                            /* ldrsb [*(0x79638)]
                                             * @0x46cae */
    int cnt = s->inv_cnt_c ? (int8_t)*s->inv_cnt_c : 0;
                                            /* *(0x796d8) @0x46cb0 */
    int id;
    const int16_t *idl;
    int price;
    const int32_t *ptbl = s->price_table;

    if (cur >= cnt)                         /* blt @0x46cb8 */
        return;                             /* b 0x46dae @0x46cba */
    inv_set_color(s, DS_BOX_COLOR);         /* @0x46cbc */
    inv_fill_box(s, split - 0x7d, 0x3a, 0x66, 0xe, 0, 2);
    inv_set_color(s, DS_LBL_COLOR);         /* @0x46cd6 */
    inv_draw_string(s, split - 0x79, 0x39, 0);  /* @0x46ce6 */
    if (s->inv_idlist_var && s->inv_idlist_init)
        *s->inv_idlist_var = *s->inv_idlist_init;
                                            /* str r3,[r2] @0x46cfa */
    idl = s->inv_idlist_init ?
          (const int16_t *)(intptr_t)*s->inv_idlist_init : NULL;
                                            /* ldr r3,[r3] @0x46cf6 */
    id = idl ? idl[cur] : 0;                /* ldrsh [r3 + cur*2]
                                             * @0x46d0c */
    price = ptbl ? (int)ptbl[id] : 0;       /* ldr [r3<<2 + ptbl]
                                             * @0x46d12 */
    ds_price_tail(s, price, split - 0x1f, 0x39);
}

/* Precio venta (mode 0) @0x46d2a..0x46daa: caja + "Price" + write-back
 * **item_ptr = recs + (s8)*0x10ea51*0x6a (@0x46d86) + getItemSellPrice
 * (bl 0x73b4c @0x46d88) + sprintf + GL_DrawString(buf, 0x6b, h-0x1a, 2). */
static void ds_price_sell(Shop *s, const void *recs, int page_cnt,
                          int h)
{
    int cursor = (int8_t)s->g_10ea51;       /* ldrsb *(0x796cc)
                                             * @0x46d34 */
    const uint8_t *base = (const uint8_t *)recs;
    int price;

    if (page_cnt <= cursor)                 /* ble 0x46dae @0x46d3c */
        return;
    inv_set_color(s, DS_BOX_COLOR);         /* @0x46d40 */
    inv_fill_box(s, 0xa, h - 0x19, 0x66, 0xe, 0, 2);
                                            /* @0x46d58 ([sp]=mode=0) */
    inv_set_color(s, DS_LBL_COLOR);         /* @0x46d5e */
    inv_draw_string(s, 0xe, h - 0x1a, 0);   /* @0x46d70 */
    if (s->item_ptr) {
        const void *v = base + (size_t)cursor * 0x6a;

        *(const void **)(uintptr_t)s->item_ptr = v;
                                            /* str r0,[r3] @0x46d86 */
    }
    s->ds_ipw_last = cursor * 0x6a;         /* muls @0x46d7e */
    s->gsp_count++;
    price = s->get_sell_price ? s->get_sell_price() : 0;
                                            /* bl 0x73b4c @0x46d88 */
    s->gsp_last = price;
    if (s->inv_namebuf)
        sprintf(s->inv_namebuf, DS_FMT_STR, price);  /* blx @0x46d98 */
    inv_set_color(s, DS_MARK_COLOR);        /* @0x46d9c */
    inv_draw_string(s, 0x6b, h - 0x1a, 2);  /* @0x46daa */
}

/* Item info @0x46dae..0x46e82 (gate *(int*)0x79704 == 1). */
static void ds_item_info(Shop *s, int split, int mode, int page_cnt)
{
    const uint8_t *tabp = s->inv_tab;       /* *(GOT 0x7972c) */
    int x = split + 0xa;                    /* adds r1,#0xa @0x46dbe */

    if (!s->inv_flag || *s->inv_flag != 1)  /* cmp #1 bne @0x46db4 */
        return;                             /* b 0x46e84 @0x46db6 */
    if (mode == 0) {                        /* beq 0x46e54 @0x46dc2 */
        int cursor = (int8_t)s->g_10ea51;   /* ldrb @0x46e5a */

        if (page_cnt <= cursor)             /* ble @0x46e66 */
            return;                         /* @0x46e84 */
        if (!tabp || (int8_t)*tabp != 1)    /* cmp #1 bne @0x46e72 */
            return;
        s->dis2_count++;
        s->dis2_last[0] = cursor * 0x6a;    /* muls @0x46e78 */
        s->dis2_last[1] = x;
        s->dis2_last[2] = 0x1e;
        if (s->draw_item_simple_info2)      /* bl 0x3e9e8 @0x46e80 */
            s->draw_item_simple_info2(cursor * 0x6a, x, 0x1e);
        return;
    }
    switch (s->kind_ptr ? (int8_t)*s->kind_ptr : 0) {
                                            /* *(u8*)0x79554 @0x46dc8 */
    case 3:                                 /* beq 0x46dd8 @0x46dd0 */
        if ((int8_t)(s->inv_cnt_a ? *s->inv_cnt_a : 0) <=
            (int8_t)(s->inv_cur_a ? *s->inv_cur_a : 0))
            return;                         /* ble @0x46dec */
        s->dis2_count++;
        s->dis2_last[0] = (int8_t)(s->inv_cur_a ? *s->inv_cur_a : 0) *
                          0x6a;             /* muls @0x46df2 */
        s->dis2_last[1] = x;
        s->dis2_last[2] = 0x1e;
        if (s->draw_item_simple_info2)      /* b 0x46e7c @0x46df6 */
            s->draw_item_simple_info2(s->dis2_last[0], x, 0x1e);
        return;
    case 4:                                 /* bne 0x46e1a @0x46dd4 */
        if ((int8_t)(s->inv_cnt_b ? *s->inv_cnt_b : 0) <=
            (int8_t)(s->inv_cur_b ? *s->inv_cur_b : 0))
            return;                         /* ble @0x46e0c */
        s->dis2_count++;
        s->dis2_last[0] = (int8_t)(s->inv_cur_b ? *s->inv_cur_b : 0) *
                          0x6a;             /* muls @0x46e12 */
        s->dis2_last[1] = x;
        s->dis2_last[2] = 0x1e;
        if (s->draw_item_simple_info2)
            s->draw_item_simple_info2(s->dis2_last[0], x, 0x1e);
        return;
    default:                                /* 0x46e1a */
        if ((int8_t)(s->inv_cnt_c ? *s->inv_cnt_c : 0) <=
            (int8_t)(s->inv_cur_c ? *s->inv_cur_c : 0))
            return;                         /* ble @0x46e30 */
        if (!tabp || (int8_t)*tabp != 2)    /* cmp #2 bne @0x46e3e */
            return;
        {
            const int16_t *idl = s->inv_idlist_var ?
                (const int16_t *)(intptr_t)*s->inv_idlist_var : NULL;
                                            /* ldr r2,[r2] @0x46e46 */
            int id = idl ? idl[(int8_t)(s->inv_cur_c ?
                                        *s->inv_cur_c : 0)] : 0;
                                            /* ldrsh [r3 + cur*2]
                                             * @0x46e48 */

            s->disi_count++;
            s->disi_last[0] = id;
            s->disi_last[1] = x;
            s->disi_last[2] = 0x1e;
            s->disi_last[3] = 0;
            if (s->draw_item_simple_info_using_item_id)
                                            /* bl 0x3f318 @0x46e4e */
                s->draw_item_simple_info_using_item_id(id, x, 0x1e, 0);
        }
        return;
    }
}

void shop_draw(Shop *s)
{
    const uint8_t *tabp = s->ds_tab_ptr;    /* *(GOT 0x79730) @0x46932 */
    int tab = tabp ? *tabp : 0;             /* ldrb @0x46934 */
    int cnt;
    const void *recs;
    int w = s->ds_w ? *s->ds_w : 0;         /* *(int*)*(0x791f8) @0x46982 */
    int h = s->ds_h ? *s->ds_h : 0;         /* *(int*)*(0x79200) @0x46986 */
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* *(int*)*(0x79210) @0x46a0a */
    int mode = s->popup_flag;               /* *(u8*)*(0x7967c) @0x46a2c */

    ds_page_pick(s, tab, &cnt, &recs);      /* @0x4693c..0x46976 */
    ds_ui_box(s, 0, 0, w, h, 0, 2);         /* bl 0x71670 @0x4698e */
    ds_ui_width_box(s, 4, 4, 0x41, 0, 0x11);    /* bl 0x71964 @0x4699e */
    inv_set_color(s, DS_TITLE_COLOR);       /* @0x469a4 */
    ds_font(s, 2);                          /* bl 0x7c278 @0x469aa */
    ds_thick_string(s, DS_TITLE_STR, 0x24, 0xe, 4);
                                            /* bl 0x71e82 @0x469b8 */
    ds_font(s, 0);                          /* adds r0,r4,#0 (r4=0)
                                             * @0x469bc..0x469be */
    ds_page_pick(s, tab, &cnt, &recs);      /* re-dispatch @0x469c2..a00 */
    ds_ui_width_box(s, split - 0x55, 6, 0x50, 0, 0x10);
                                            /* @0x46a0e..0x46a14 */
    ds_ui_width_box(s, split + 5, 6, 0x50, 0, 0x10);
                                            /* @0x46a20..0x46a24 */
    if (mode != 0) {                        /* cmp #0 beq @0x46a30 */
        inv_set_color(s, DS_BUY_COLOR);     /* @0x46a36 */
        inv_draw_string(s, split - 0x2d, 10, 1);    /* "BUY" @0x46a46 */
        inv_set_color(s, DS_SELL_COLOR);    /* @0x46a4a */
        inv_draw_string(s, split + 0x2d, 10, 1);    /* "SELL" @0x46a5c */
        s->si_count++;
        s->si_last_x = 0x1e;
        s->si_last_y = 0x5f;
        if (s->grp_draw_shop_inventory)     /* bl 0x46304 @0x46a64 */
            s->grp_draw_shop_inventory(0x1e, 0x5f);
    } else {                                /* 0x46a6a */
        inv_set_color(s, DS_SELL_COLOR);    /* @0x46a6c */
        inv_draw_string(s, split - 0x2d, 10, 1);    /* "BUY" @0x46a7c */
        inv_set_color(s, DS_BUY_COLOR);     /* @0x46a82 */
        inv_draw_string(s, split + 0x2d, 10, 1);    /* "SELL" @0x46a92 */
        s->mi_count++;
        if (s->draw_my_inventory_on_menu)   /* bl 0x41ca4 @0x46a96 */
            s->draw_my_inventory_on_menu();
    }
    inv_set_color(s, DS_DIV_COLOR);         /* @0x46aa2 */
    inv_fill_box(s, split + 0xa, 0x28, (w >> 1) - 0x14, h - 0x41, 0, 2);
                                            /* @0x46abe */
    ds_font(s, 1);                          /* movs r0,#1 @0x46ac2 */
    if (mode == 0) {                        /* cmp r1,r4 beq @0x46ace */
        ds_price_sell(s, recs, cnt, h);     /* b 0x46d2a @0x46ad2 */
    } else {
        inv_set_color(s, DS_MARK_COLOR);    /* @0x46ade */
        switch (s->kind_ptr ? (int8_t)*s->kind_ptr : 0) {
                                            /* *(u8*)0x79554 @0x46ae6 */
        case 3:                             /* beq 0x46af8 @0x46aee */
            ds_price_recs(s, split, s->inv_recs_a, s->inv_cnt_a,
                          s->inv_cur_a);
            break;
        case 4:                             /* beq 0x46b6e @0x46af2 */
            ds_price_recs(s, split, s->inv_recs_b, s->inv_cnt_b,
                          s->inv_cur_b);
            break;
        default:                            /* b 0x46ca0 @0x46af4 */
            ds_price_otro(s, split);
            break;
        }
    }
    ds_item_info(s, split, mode, cnt);      /* 0x46dae */
    if (!s->ds_cancel_flag || *s->ds_cancel_flag == 0) {
                                            /* *(int*)*(0x795d4) @0x46e88 */
        s->cb_count++;
        if (s->draw_cancel_button)          /* bl 0x70bdc @0x46e8e */
            s->draw_cancel_button();
    }
}

/* ========= checkCraftAlchemy @ELF 0x283b0..0x2848e (unidad 6) ============ */

void shop_check_craft_alchemy(Shop *s)
{
    int i;                       /* [sp]: indice de receta 0..0x21 */
    int off = 0;                 /* r6: offset de receta, stride 0xe */

    if (!s->al_recipes || !s->al_check || !s->al_need_gold ||
        !s->money_ptr)
        return;
    for (i = 0; i != 0x22; i++, off += 0xe) {
                                            /* strb/ldrsb [sp] @0x2847c..80 */
        const uint8_t *rec = s->al_recipes + off;
                                            /* adds r3,r3,r6 @0x283c0 */
        int ok = 1;              /* movs r3,#1 @0x28486 (r3: ok acumulado,
                                  * un 0 corta el bucle interno) */
        int k;                   /* r7: slot de ingrediente */

        for (k = 0; ok != 0; k++) {
                                            /* cmp r3,#0 @0x28440 */
            int id, need, have = 0, t;

            if ((uint8_t)(((uint32_t)(int8_t)k >> 31) +
                          (2u >= (uint32_t)(int8_t)k)) == 0)
                break;           /* gate del slot u8 @0x28444..58 */
            if (k == 0) {        /* cmp r7,#0 @0x283c2 */
                id = (int16_t)(rec[2] | (rec[3] << 8));
                                            /* ldrh [r3,#2] sxth */
                need = (int16_t)(rec[4] | (rec[5] << 8));
                                            /* ldrh [r3,#4] */
            } else if (k == 1) { /* cmp r1,#1 @0x283cc */
                id = (int16_t)(rec[6] | (rec[7] << 8));
                                            /* ldrh [r3,#6] */
                need = (int16_t)(rec[8] | (rec[9] << 8));
                                            /* ldrh [r3,#8] */
            } else {             /* caida @0x283d6 */
                id = (int16_t)(rec[0xa] | (rec[0xb] << 8));
                                            /* ldrh [r3,#0xa] */
                need = (int16_t)(rec[0xc] | (rec[0xd] << 8));
                                            /* ldrh [r3,#0xc] */
            }
            ok = 1;              /* movs r3,#1 @0x283e0 */
            if (id >= 0) {       /* cmp r4,#0 blt @0x283e2..e4 */
                const uint8_t *cntp = 0;
                const void *inven = 0;

                s->giit_count++;
                t = s->get_item_inven_type ?
                    s->get_item_inven_type(id) : 0;
                                            /* bl 0x62930 @0x283e8 */
                s->giit_last_id = id;
                s->giit_last = t;
                if (t == 1) {    /* beq 0x28400 */
                    inven = s->items_122e08;
                    cntp = s->al_cnt_stuff;
                } else if (t == 2) {
                                            /* beq 0x28408 */
                    inven = s->items_120646;
                    cntp = s->al_cnt_card;
                } else if (t == 0) {
                                            /* bne/beq 0x283f8 */
                    inven = s->items_123b4a;
                    cntp = s->ds_cnt_p0;
                }
                                            /* otro: r4=0 @0x2841e */
                if (cntp && inven) {
                    s->gitc_count++;
                    s->gitc_last_cnt = (int8_t)*cntp;
                                            /* ldrsb r1,[r3,r1]
                                             * @0x28414 */
                    s->gitc_last_id = id;
                    have = s->get_item_total_count ?
                        s->get_item_total_count(inven,
                                                s->gitc_last_cnt,
                                                id) : 0;
                                            /* bl 0x65018 @0x28416 */
                    s->gitc_last = have;
                }
                inv_set_color(s, 0xff0000);
                                            /* bl 0x69228 @0x28424
                                             * (siempre con id>=0) */
                have = (int16_t)have;   /* sxth @0x2842a..2c */
                ok = (((uint32_t)need >> 31) +
                      ((uint32_t)have >= (uint32_t)need) +
                      (have >> 31)) != 0;
                                            /* lsrs/asrs/cmp/adcs
                                             * @0x28432..38, cmp r3,#0 */
            }
        }
        {
            int money = *s->money_ptr;   /* ldr r1,[r1] @0x28464 */
            int needg = (int8_t)s->al_need_gold[i];
                                            /* ldrsb r2,[r2,r4]
                                             * @0x28468 */
            int r4 = (money >> 31) +
                     ((uint32_t)needg >> 31) +
                     ((uint32_t)money >= (uint32_t)needg);
                                            /* asrs/lsrs/cmp/adcs
                                             * @0x2846a..70 */

            s->al_check[i] = (uint8_t)(ok & (-r4));
                                            /* rsbs/ands/strb
                                             * @0x28472..7c */
        }
    }
}

uint8_t shop_get_check_craft_alchemy(const Shop *s, int idx)
{
    return s->al_check ? s->al_check[idx] : 0;
                                            /* ldrb r0,[r3,r0]
                                             * @0x284c2, sin limites */
}

/* ========= checkCraftCrystal @ELF 0x2834c..0x2838e (unidad 7) ============ */

void shop_check_craft_crystal(Shop *s)
{
    int i;

    if (!s->cr_recipes || !s->cr_check || !s->cr_cnt)
        return;
    for (i = 0; i != 0x30; i++) {
                                            /* cmp r6,#0x30 @0x2838a */
        const uint8_t *rec = s->cr_recipes + (size_t)i * 0xe;
                                            /* muls r2,r6,#0xe
                                             * @0x28360 + adds @0x2836a */
        int id = (int16_t)(rec[2] | (rec[3] << 8));
                                            /* ldrsh [r3,#2]
                                             * @0x2836e */
        int have = 0;

        if (s->items_120646) {
            s->gitc_count++;
            s->gitc_last_cnt = (int8_t)*s->cr_cnt;
                                            /* ldrsb r1,[r5,r1]
                                             * @0x28368 */
            s->gitc_last_id = id;
            have = s->get_item_total_count ?
                s->get_item_total_count(s->items_120646,
                                        s->gitc_last_cnt, id) : 0;
                                            /* bl 0x65018 @0x28372 */
            s->gitc_last = have;
        }
        s->cr_check[i] = have > 2;  /* cmp r0,#2 bgt/strb
                                     * @0x28380..88 */
    }
}

uint8_t shop_get_check_craft_crystal(const Shop *s, int idx)
{
    return s->cr_check ? s->cr_check[idx] : 0;
                                            /* ldrb r0,[r3,r0]
                                             * @0x283a6, sin limites */
}

/* ====== drawCraftCrystalPopup @ELF 0x2f684..0x2f81e (unidad 8) ========= */

static void ds_image_alphabet(Shop *s, const char *str, int x, int y)
{
    (void)str;
    s->gia_count++;
    s->gia_last_x = x;
    s->gia_last_y = y;
    if (s->draw_image_alphabet)
        s->draw_image_alphabet(str, x, y, 1, 0, 1, 0, 0);
                                            /* bl 0x60998 */
}


static void ds_image_full(Shop *s, int id, int x, int y, int a, int b)
{
    s->gdi5_count++;
    s->gdi5_last[0] = id;
    s->gdi5_last[1] = x;
    s->gdi5_last[2] = y;
    s->gdi5_last[3] = a;
    s->gdi5_last[4] = b;
    if (s->grp_draw_image_full)
        s->grp_draw_image_full(id, x, y, a, b);
                                            /* bl 0x6964a */
}

static void ds_sub_image_full(Shop *s, int x, int y, int w, int h,
                              int spr, int row, int a, int b, int c)
{
    s->gsi9_count++;
    s->gsi9_last[0] = x;
    s->gsi9_last[1] = y;
    s->gsi9_last[2] = w;
    s->gsi9_last[3] = h;
    s->gsi9_last[4] = spr;
    s->gsi9_last[5] = row;
    s->gsi9_last[6] = a;
    s->gsi9_last[7] = b;
    s->gsi9_last[8] = c;
    if (s->grp_draw_sub_image_full)
        s->grp_draw_sub_image_full(x, y, w, h, spr, row, a, b, c);
                                            /* bl 0x69618 */
}

#define CCP_COLOR_OK 0xffffff       /* have > 2 @0x2f844 */
#define CCP_COLOR_BAD 0xf03300      /* have <= 2 @0x2f848 */
#define CCP_FMT_STR "%d/%d"         /* @ELF 0x75ea1 */
#define CCP_STR_YES "YES"           /* @ELF 0x7521d */
#define CCP_STR_NO "NO"             /* @ELF 0x75221 */

void shop_draw_craft_crystal_popup(Shop *s)
{
    const void *area = s->get_popup_area ?
        s->get_popup_area() : 0;    /* bl 0x277bc @0x2f688 */
    int bx = 0, by = 0;
    const uint16_t *recs = (const uint16_t *)s->cr_recipes;
    int idx, id_info, id_cnt, yb, split, have, i, x;

    if (area) {
        bx = ((const int32_t *)area)[2];    /* *(area+8) @0x2f694 */
        by = ((const int32_t *)area)[3];    /* *(area+0xc) @0x2f692 */
    }
    s->gpa_count++;
    ds_ui_box(s, bx, by, 0xf0, 0xb4, 0, 1);
                                            /* bl 0x61670 @0x2f6a0 */
    if (!s->cr_recipes || !s->ccp_idx_ptr || !s->ccp_ybase ||
        !s->ds_split)
        return;
    split = *s->ds_split;                   /* [r4] @0x2f6b0 */
    yb = *s->ccp_ybase;                     /* [r5] @0x2f72c */
    idx = (int8_t)*s->ccp_idx_ptr;          /* ldrsb @0x2f71a */
    id_info = (int16_t)recs[idx * 7];       /* ldrsh +0 @0x2f71e */
    id_cnt = (int16_t)recs[idx * 7 + 1];    /* ldrsh +2 @0x2f756 */
    ds_ui_width_box(s, split - 0x4b, by + 0x96, 0x3e, 0, 0x10);
                                            /* bl 0x61964 @0x2f6ba */
    ds_ui_width_box(s, split + 0xe, by + 0x96, 0x3e, 0, 0x10);
                                            /* bl 0x61964 @0x2f6ce */
    ds_image_alphabet(s, CCP_STR_YES, split - 0x2c, by + 0x9b);
                                            /* bl 0x60998 @0x2f6e8 */
    ds_image_alphabet(s, CCP_STR_NO, split + 0x2d, by + 0x9b);
                                            /* bl 0x60998 @0x2f702 */
    shop_draw_item_simple_info_using_item_id_for_craft(s, id_info,
                                                       yb - 0x3c);
                                            /* bl 0x2f5bc @0x2f728
                                             * (r1 = split-0x5a SIN uso) */
    have = 0;
    if (s->items_120646) {
        s->gitc_count++;
        s->gitc_last_cnt = s->cr_cnt ? (int8_t)*s->cr_cnt : 0;
                                            /* ldrsb @0x2f752 */
        s->gitc_last_id = id_cnt;
        have = s->get_item_total_count ?
            s->get_item_total_count(s->items_120646,
                                    s->gitc_last_cnt, id_cnt) : 0;
                                            /* bl 0x65018 @0x2f75c */
        s->gitc_last = have;
    }
    inv_set_color(s, have > 2 ? CCP_COLOR_OK : CCP_COLOR_BAD);
                                            /* cmp r0,#2 ble
                                             * @0x2f764..6e */
    if (s->inv_namebuf && s->inv_namebase)
        strcpy(s->inv_namebuf,
               (const char *)s->inv_namebase + (ptrdiff_t)id_cnt * 0x2d);
                                            /* blx strcpy @0x2f784 */
    inv_draw_string(s, split - 0x46, yb + 0x23, 0);
                                            /* bl 0x6c414 @0x2f794 */
    if (s->inv_namebuf)
        sprintf(s->inv_namebuf, CCP_FMT_STR, have, 3);
                                            /* blx sprintf @0x2f7a2 */
    inv_draw_string(s, split, yb + 0xa, 1); /* bl 0x6c414 @0x2f7b0 */
    x = split - 0x28;                       /* [sp,0x24]-0x28 @0x2f7bc */
    for (i = 0; i != 3; i++, x += 0x28) {
                                            /* cmp r4,#3 @0x2f818 */
        int img = s->inv_assets ?
            (int)*(const int32_t *)((const char *)s->inv_assets +
                                    0xc4) : 0;
                                            /* [r7,+0xc4] @0x2f7c2 */

        ds_image_full(s, img, x, yb - 0xf, 4, 0);
                                            /* bl 0x6964a @0x2f7cc */
        if ((int16_t)i < have) {            /* cmp r3,r0 bge
                                             * @0x2f7d6..d8 */
            const uint8_t *db = (const uint8_t *)s->inv_itemdb;
            int spr = 0, row = 0;

            if (db && s->inv_sprtab) {
                spr = s->inv_sprtab[(int8_t)db[id_cnt * 9 + 8]];
                                            /* ldrsb +8, lsls #2,
                                             * ldr @0x2f7ec..f2 */
                row = (int8_t)db[id_cnt * 9 + 3] * 0x12;
                                            /* ldrsb +3, muls 0x12
                                             * @0x2f7fa..800 */
            }
            ds_sub_image_full(s, x, yb - 0xf, 0x12, 0x12, spr, row,
                              0, 4, 0);     /* bl 0x69618 @0x2f810 */
        }
    }
}

/* ======= drawCraftItemPopup @ELF 0x2f864..0x2fa48 (unidad 9) ========== */

#define CIP_COLOR_OK 0xffffff       /* have >= need @0x2fa8c */
#define CIP_FMT_NEED "%s \xed\x95\x84\xec\x9a\x94!"
                                            /* @ELF 0x75ea7 */

void shop_draw_craft_item_popup(Shop *s)
{
    const void *area = s->get_popup_area ?
        s->get_popup_area() : 0;    /* bl 0x277bc @0x2f868 */
    int bx = 0, by = 0;
    const uint16_t *recs = (const uint16_t *)s->al_recipes;
    int split, yb, idx, id_info, k, y;

    if (area) {
        bx = ((const int32_t *)area)[2];    /* *(area+8) @0x2f874 */
        by = ((const int32_t *)area)[3];    /* *(area+0xc) @0x2f872 */
    }
    s->gpa_count++;
    ds_ui_box(s, bx, by, 0xf0, 0xb4, 0, 1);
                                            /* bl 0x61670 @0x2f880 */
    if (!s->al_recipes || !s->ccp_idx_ptr || !s->ccp_ybase ||
        !s->ds_split)
        return;
    split = *s->ds_split;                   /* [r4] @0x2f890 */
    yb = *s->ccp_ybase;                     /* [r5] @0x2f908 */
    idx = (int8_t)*s->ccp_idx_ptr;          /* ldrb+sxtb @0x2f8f6..fa */
    id_info = (int16_t)recs[idx * 7];       /* ldrsh +0 @0x2f8fe */
    ds_ui_width_box(s, split - 0x4b, by + 0x96, 0x3e, 0, 0x10);
                                            /* bl 0x61964 @0x2f89a */
    ds_ui_width_box(s, split + 0xe, by + 0x96, 0x3e, 0, 0x10);
                                            /* bl 0x61964 @0x2f8ae */
    ds_image_alphabet(s, CCP_STR_YES, split - 0x2c, by + 0x9b);
                                            /* bl 0x60998 @0x2f8c8 */
    ds_image_alphabet(s, CCP_STR_NO, split + 0x2d, by + 0x9b);
                                            /* bl 0x60998 @0x2f8e2 */
    shop_draw_item_simple_info_using_item_id_for_craft(s, id_info,
                                                       yb - 0x46);
                                            /* bl 0x2f5bc @0x2f90c
                                             * (r1 = split-0x5f SIN uso) */
    if (s->cip_check && s->cip_check[idx] == 0) {
                                            /* ldrb [check,idx]
                                             * @0x2f920, cmp r3,r7 */
        inv_set_color(s, 0xff0000);         /* bl 0x69228 @0x2fa1a */
        if (s->inv_namebuf && s->cip_msgtbl)
            sprintf(s->inv_namebuf, CIP_FMT_NEED,
                    (const char *)s->cip_msgtbl +
                    (ptrdiff_t)idx * 0x31); /* blx sprintf @0x2fa34 */
        inv_draw_string(s, split, yb + 0x1c, 4);
                                            /* bl 0x6c414 @0x2fa42 */
        return;                             /* b 0x2fa46 @0x2fa14 */
    }
    y = yb - 0x20;                          /* subs @0x2f92e */
    for (k = 0; k != 3; k++, y += 0x10) {
                                            /* cmp r7,#3 @0x2fa0e */
        int id = (int16_t)recs[idx * 7 + 1 + k * 2];
                                            /* ldrh +2/+6/+0xa */
        int need = recs[idx * 7 + 2 + k * 2];
                                            /* ldrh +4/+8/+0xc */
        int have = 0, t;

        if (s->inv_namebuf && s->inv_namebase)
            strcpy(s->inv_namebuf,
                   (const char *)s->inv_namebase +
                   (ptrdiff_t)id * 0x2d);   /* blx strcpy @0x2f978 */
        if (id >= 0) {                      /* cmp r4,#0 blt
                                             * @0x2f97c..7e */
            const uint8_t *cntp = 0;
            const void *inven = 0;

            s->giit_count++;
            t = s->get_item_inven_type ?
                s->get_item_inven_type(id) : 0;
                                            /* bl 0x62930 @0x2f982 */
            s->giit_last_id = id;
            s->giit_last = t;
            if (t == 1) {    /* beq 0x2f9a2: cnts de PAGINA u5 */
                inven = s->items_122e08;
                cntp = s->ds_cnt_p1;
            } else if (t == 2) {
                                            /* beq 0x2f99a */
                inven = s->items_120646;
                cntp = s->ds_cnt_p2;
            } else if (t == 0) {
                                            /* bne/beq 0x2f992 */
                inven = s->items_123b4a;
                cntp = s->ds_cnt_p0;
            }
                                            /* otro: r4=0 @0x2f9b8 */
            if (cntp && inven) {
                s->gitc_count++;
                s->gitc_last_cnt = (int8_t)*cntp;
                                            /* ldrsb @0x2f9ae */
                s->gitc_last_id = id;
                have = s->get_item_total_count ?
                    s->get_item_total_count(inven,
                                            s->gitc_last_cnt,
                                            id) : 0;
                                            /* bl 0x65018 @0x2f9b0 */
                s->gitc_last = have;
            }
            inv_set_color(s, 0xff0000);     /* bl 0x69228 @0x2f9be */
            have = (int16_t)have;           /* sxth @0x2f9c4..c6 */
            need = (int16_t)need;           /* sxth @0x2f9c8..ca */
            if (have >= need)               /* cmp/blt @0x2f9ce..d0 */
                inv_set_color(s, CIP_COLOR_OK);
                                            /* bl 0x69228 @0x2f9d4 */
            inv_draw_string(s, split - 0x4f, y, 0);
                                            /* bl 0x6c414 @0x2f9e2 */
            if (s->inv_namebuf)
                sprintf(s->inv_namebuf, CCP_FMT_STR, have, need);
                                            /* blx sprintf @0x2f9f0 */
            inv_draw_string(s, split + 0x51, y, 2);
                                            /* bl 0x6c414 @0x2f9fe */
        }
    }
}

/* ======= craftItemPopupKey @ELF 0x2b274..0x2b28c (unidad 10) ======== */

int shop_craft_item_popup_key(Shop *s)
{
    int kr = s->question_popup_key ?
        s->question_popup_key() : 0;    /* bl 0x2b1f8 @0x2b276 */

    if (kr == 0)
        return 0;                       /* beq 0x2b28c @0x2b27c */
    return (int8_t)s->g_10ede0 == 0;    /* ldrsb [r3,r0] @0x2b286 +
                                         * rsbs/adcs @0x2b288-8a */
}

/* ======= craftItemPopupTouch @ELF 0x28344..0x2834a (unidad 10) ===== */

void shop_craft_item_popup_touch(Shop *s)
{
    if (s->question_popup_touch)        /* bl 0x27b84 @0x28346 */
        s->question_popup_touch();
}

/* == drawItemSimpleInfoUsingItemIdForCraft @ELF 0x2f5bc..0x2f664 ======
 * (unidad 11) ======================================================== */

#define DIC_COLOR_DEF 0x84ff    /* literal @0x2f670 (db[9id+1] == 0) */

void shop_draw_item_simple_info_using_item_id_for_craft(Shop *s,
                                                        int id,
                                                        int y)
{
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
    const uint8_t *e;
    const char *src;
    int c, color, split, len, x, spr;

    if (!db || !s->inv_sprtab || !s->ds_split || !s->inv_namebase ||
        !s->inv_namebuf)
        return;
    e = db + id * 9;                    /* lsls #3 + adds @0x2f5ca-ce */
    c = (int8_t)e[1];                   /* ldrsb +1 @0x2f5d4 */
    color = inv_item_str_color(s, c);   /* bl 0x29b40 @0x2f5d6 */
    if (c == 0)                         /* cmp/bne @0x2f5e2-e4 */
        color = DIC_COLOR_DEF;          /* ldr literal @0x2f5e6-e8 */
    split = *s->ds_split;               /* *(GOT 0x79210) @0x2f5f0-f2 */
    src = (const char *)s->inv_namebase +
          (ptrdiff_t)id * 0x2d;         /* muls #0x2d @0x2f5ec-f8 */
    s->gisl_count++;
    len = s->get_image_string_length ?
        s->get_image_string_length(src) : 0;
                                            /* bl 0x61e64 @0x2f5fc */
    s->gisl_last = len;
    x = split - (len + 0x1e) / 2;       /* @0x2f600-8 */
    spr = s->inv_sprtab[(int8_t)e[8]];  /* ldrsb +8, lsls #2
                                         * @0x2f616-1e */
    ds_sub_image_full(s, x, y + 3, 0x12, 0x12, spr,
                      (int8_t)e[3] * 0x12, 0, 0, 0);
                                            /* bl 0x69618 @0x2f63c */
    inv_set_color(s, color);            /* bl 0x69228 @0x2f642 */
    strcpy(s->inv_namebuf, src);        /* blx 0x1ad28 @0x2f64e */
    inv_draw_string(s, x + 0x1e, y + 5, 0);
                                            /* bl 0x6c414 @0x2f65e */
}

/* =================== forja: crystal/equip craft (u13/u14) ================ */

/* setPopupType @ELF 0x29e14: registro + hook (r0 = 0x15 desde forja). */
static void forge_set_popup_type(Shop *s, int t)
{
    s->spt_count++;
    s->spt_last_t = t;
    if (s->set_popup_type)
        s->set_popup_type(t);
}

/* changeInGameMenu @ELF 0x2cbb0: registro + hook (siempre (0x1c, 0)). */
static void forge_change_in_game_menu(Shop *s, int state, int init)
{
    s->cigm_count++;
    s->cigm_last_state = state;
    s->cigm_last_init = init;
    if (s->change_in_game_menu)
        s->change_in_game_menu(state, init);
}

/* forgeCrystalCraftKey @ELF 0x38720 (push {r4, lr}). GOT base 0x79eb4:
 * slots 0x79254 -> 0x1066f8 (bkey), 0x79258 -> 0x1066f4 (keycode),
 * 0x79700 -> 0x10e98a, 0x79558 -> 0x10e9d1, 0x796fc -> 0x10ea3d,
 * 0x796f0 -> 0x10ea3e. */
void shop_forge_crystal_craft_key(Shop *s)
{
    int kc;

    if (*s->bkey_1066f8 == 0)               /* ldrb @0x3872a; beq EXIT */
        return;                             /* @0x38730 */
    kc = *s->keycode_1066f4;                /* ldr [r3] @0x38736 */

    if (kc == 0x30 || kc == -0x10) {        /* beq 0x387fe @0x3873a/0x3874a */
        set_game_play_status(s, 4);         /* movs r0,#4 @0x387fe;
                                             * bl 0x22850 @0x38800 */
        forge_change_in_game_menu(s, 0x1c, 0);
                                            /* movs r0,#0x1c; movs r1,#0
                                             * @0x38804-6; bl 0x2cbb0
                                             * @0x38808 */
        s->g_10ea3e = 4;                    /* movs r2,#4; strb @0x38816 */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c; movs r1,#0;
                                             * bl 0x58a20 @0x38818 */
        return;                             /* b 0x3881c */
    }
    if (kc == -4 || kc == 0x36) {           /* beq 0x387da @0x38740/0x38772 */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x387de */
        uint8_t nv = (uint8_t)(cur + 6);    /* adds r3,r1,#6 @0x387e0 */

        s->g_10ea3d = nv;                   /* strb @0x387e6 */
        if ((int8_t)nv <= 0x2f)             /* cmp r3,#0x2f; ble @0x387ee */
            return;                         /* b 0x3881c */
        s->g_10ea3d = (uint8_t)(cur - 0x2a);
                                            /* subs r1,#0x2a; strb
                                             * @0x387f0-f2 */
        return;                             /* b 0x3881c @0x387f4 */
    }
    if (kc == -3 || kc == 0x34) {           /* beq 0x387c4 @0x38758/0x38762 */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x387c8 */
        uint8_t nv = (uint8_t)(cur - 6);    /* subs r3,r1,#6 @0x387ca */

        s->g_10ea3d = nv;                   /* strb @0x387d0 */
        if ((int8_t)nv >= 0)                /* lsls #0x18; bpl @0x387d4-6 */
            return;                         /* b 0x3881c */
        s->g_10ea3d = (uint8_t)(cur + 0x2a);
                                            /* adds r1,#0x2a; strb
                                             * @0x387d2/f2 */
        return;                             /* b 0x3881c */
    }
    if (kc == -2 || kc == 0x38) {           /* beq 0x387ac @0x38754/0x3877a */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x387b0 */

        s->g_10ea3d = (cur == 0x2f) ? 0 : (uint8_t)(cur + 1);
                                            /* movs r3,#0; cmp r2,#0x2f;
                                             * beq 0x387c0; adds r3,r2,#1;
                                             * strb @0x387b4-c0 */
        return;                             /* b 0x3881c */
    }
    if (kc == -1 || kc == 0x32) {           /* beq 0x3879a @0x3875c/0x38768 */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x3879e */

        s->g_10ea3d = (cur == 0) ? 0x2f : (uint8_t)(cur - 1);
                                            /* movs r3,#0x2f; cmp r2,#0;
                                             * beq 0x387c0; subs r3,r2,#1;
                                             * strb @0x387a2-c0 */
        return;                             /* b 0x3881c */
    }
    if (kc == 0x33) {                       /* beq 0x3877c @0x3876c */
        s->g_10e98a = 0x16;                 /* movs r2,#0x16; strb
                                             * @0x3877e-82 */
        s->g_10e9d1 = 3;                    /* movs r2,#3; strb
                                             * @0x38786-8a */
        shop_check_craft_alchemy(s);        /* bl 0x283b0 @0x3878c */
        s->g_10ea3d = 0;                    /* movs r2,#0; strb
                                             * @0x38792-96 */
        return;                             /* b 0x3881c @0x38798 */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r3,#5; bne EXIT
                                             * @0x3874c-50 (kc == -5) y
                                             * blt 0x387f6 @0x38774
                                             * (kc > 0x34 && kc < 0x36) */
        forge_set_popup_type(s, 0x15);      /* movs r0,#0x15 @0x387f6;
                                             * bl 0x29e14 @0x387f8 */
        return;                             /* b 0x3881c @0x387fc */
    }
    return;                                 /* b 0x3881c @0x3874e/0x38778 */
}

/* forgeEquipCraftKey @ELF 0x38e5c (push {r4, lr}). Slots: 0x79254 ->
 * 0x1066f8, 0x79258 -> 0x1066f4, 0x79700 -> 0x10e98a, 0x79558 ->
 * 0x10e9d1, 0x796fc -> 0x10ea3d, 0x794c0 -> 0x10e9a5 (itemlist),
 * 0x796f0 -> 0x10ea3e. */
void shop_forge_equip_craft_key(Shop *s)
{
    int kc;

    if (*s->bkey_1066f8 == 0)               /* ldrb @0x38e66; beq EXIT */
        return;                             /* @0x38e6c */
    kc = *s->keycode_1066f4;                /* ldr [r3] @0x38e72 */

    if (kc == 0x30 || kc == -0x10) {        /* beq 0x38f56 @0x38e76/0x38e86 */
        forge_change_in_game_menu(s, 0x1c, 0);
                                            /* movs r0,#0x1c; movs r1,#0
                                             * @0x38f56-8; bl 0x2cbb0
                                             * @0x38f5a (SIN
                                             * setGamePlayStatus) */
        s->g_10ea3e = 4;                    /* movs r2,#4; strb @0x38f66 */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c; movs r1,#0;
                                             * bl 0x58a20 @0x38f68-f6a */
        return;                             /* b 0x38f6e */
    }
    if (kc == -4 || kc == 0x36) {           /* beq 0x38f18 @0x38e7c/0x38eae */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x38f1c */
        uint8_t nv = (uint8_t)(cur + 5);    /* adds r3,r1,#5 @0x38f1e */

        s->g_10ea3d = nv;                   /* strb @0x38f24 */
        if ((int8_t)nv <= 0x22)             /* cmp r3,#0x22; ble @0x38f2c */
            return;                         /* b 0x38f6e */
        s->g_10ea3d = (uint8_t)(cur - 0x1e);
                                            /* subs r1,#0x1e; strb
                                             * @0x38f2e-30 */
        return;                             /* b 0x38f6e @0x38f32 */
    }
    if (kc == -3 || kc == 0x34) {           /* beq 0x38f02 @0x38e94/0x38e9e */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x38f06 */
        uint8_t nv = (uint8_t)(cur - 5);    /* subs r3,r1,#5 @0x38f08 */

        s->g_10ea3d = nv;                   /* strb @0x38f0e */
        if ((int8_t)nv >= 0)                /* lsls #0x18; bpl @0x38f12-4 */
            return;                         /* b 0x38f6e */
        s->g_10ea3d = (uint8_t)(cur + 0x1e);
                                            /* adds r1,#0x1e; strb
                                             * @0x38f10/30 */
        return;                             /* b 0x38f6e @0x38f32 */
    }
    if (kc == -2 || kc == 0x38) {           /* beq 0x38ee6 @0x38e90/0x38eb6 */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x38eea */
        uint8_t nv = (uint8_t)(cur + 1);    /* adds r3,#1 @0x38eec */

        s->g_10ea3d = nv;                   /* strb @0x38ef2 */
        if ((int8_t)nv <= 0x22)             /* cmp r3,#0x22; ble @0x38efa */
            return;                         /* b 0x38f6e */
        s->g_10ea3d = 0x22;                 /* movs r3,#0x22; strb
                                             * @0x38efc-fe */
        return;                             /* b 0x38f6e */
    }
    if (kc == -1 || kc == 0x32) {           /* beq 0x38ed4 @0x38e98/0x38ea4 */
        int cur = s->g_10ea3d;              /* ldrb @0x38ed8 */

        if ((int8_t)cur <= 0)               /* lsls #0x18; cmp #0; ble
                                             * @0x38eda-e */
            return;                         /* b 0x38f6e */
        s->g_10ea3d = (uint8_t)(cur - 1);   /* subs r2,#1; strb
                                             * @0x38ee0-e2 */
        return;                             /* b 0x38f6e */
    }
    if (kc == 0x33) {                       /* beq 0x38eb8 @0x38ea8 */
        s->g_10e98a = 0x16;                 /* movs r2,#0x16; strb
                                             * @0x38eba-be */
        s->g_10e9d1 = 2;                    /* movs r2,#2; strb
                                             * @0x38ec2-6 */
        shop_check_craft_crystal(s);        /* bl 0x2834c @0x38ec8 */
        s->g_10ea3d = 0;                    /* movs r2,#0; strb
                                             * @0x38ed0-e2 */
        return;                             /* b 0x38f6e */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r3,#5; bne EXIT
                                             * @0x38e88-8c (kc == -5) y
                                             * blt 0x38f34 @0x38eb0
                                             * (kc > 0x34 && kc < 0x36) */
        int cur = (int8_t)s->g_10ea3d;      /* ldrb+lsls/asrs
                                             * @0x38f38-3e */

        if (cur > 0x21)                     /* cmp r3,#0x21; bgt @0x38f40 */
            return;                         /* b 0x38f6e */
        if (s->itemlist_10e9a5 &&
            s->itemlist_10e9a5[cur] == 0)   /* ldrb [r2, r3]; cmp #0;
                                             * beq @0x38f46-4a */
            return;                         /* b 0x38f6e */
        forge_set_popup_type(s, 0x15);      /* movs r0,#0x15 @0x38f4c;
                                             * bl 0x29e14 @0x38f4e */
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x38f52;
                                             * movs r1,#0 @0x38f68;
                                             * bl 0x58a20 @0x38f6a */
        return;                             /* b 0x38f6e */
    }
    return;                                 /* b 0x38f6e @0x38e8a/0x38eb4 */
}

/* forgeCrystalCraftTouch @ELF 0x3883c (push {r4-r7,lr}; sub sp,#0x1c).
 * Slots: 0x796fc -> 0x10ea3d (cursor), 0x79700 -> 0x10e98a, 0x79558 ->
 * 0x10e9d1, 0x796f0 -> 0x10ea3e, 0x79200 -> 0x1ec18c, 0x791f8 ->
 * 0x1ec190. */
void shop_forge_crystal_craft_touch(Shop *s)
{
    int tx, ty;
    uint8_t old_cur;
    int i, y;

    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    tx = (int)((const uint32_t *)s->touch_1066d0)[0];
                                            /* ldr r0,[r4] @0x38862 */
    ty = (int)((const uint32_t *)s->touch_1066d0)[1];
                                            /* ldr r1,[r4,#4] @0x38864 */
    old_cur = s->g_10ea3d;                  /* ldrb @0x3884e; str
                                             * [sp,#0x14] @0x38850 */
    if (s->touch_1066d0[0x10] != 0)         /* readyTouchPress bl 0x22d60
                                             * @0x38852; cmp; bne @0x3885a-e */
        return;                             /* b 0x389a8 */

    if (shop_touch_in_box(s, tx, ty, 0xb4, 0xf, 0x3c, 0x20) != 0) {
                                            /* rect tab @0x38870 */
        s->g_10e98a = 0x16;                 /* movs r2,#0x16; strb
                                             * @0x38894-8 */
        s->g_10e9d1 = 3;                    /* movs r2,#3; strb
                                             * @0x3889c-a0 */
        shop_check_craft_alchemy(s);        /* bl 0x283b0 @0x388a2 */
        s->g_10ea3d = 0;                    /* strb r7 (=0) @0x388a6 */
        return;                             /* b 0x389a8 @0x388a8 */
    }
    if (shop_touch_in_box(s, tx, ty, 10, 0x10a, 0x28, 0x28) != 0) {
                                            /* rect scroll- @0x38888 */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x388aa */
        uint8_t nv = (uint8_t)(cur - 6);    /* subs r3,r2,#6 @0x388ac */

        s->g_10ea3d = nv;                   /* strb @0x388b2 */
        if ((int8_t)nv >= 0)                /* lsls #0x18; bpl @0x388b6-8 */
            return;                         /* b 0x389a8 */
        s->g_10ea3d = (uint8_t)(cur + 0x2a);
                                            /* adds r2,#0x2a; strb
                                             * @0x388b4/e6 */
        return;                             /* b 0x389a8 @0x388e8 */
    }
    if (shop_touch_in_box(s, tx, ty, 0xd7, 0x10a, 0x28, 0x28) != 0) {
                                            /* rect scroll+ @0x388ca */
        uint8_t cur = s->g_10ea3d;          /* ldrb @0x388d2 */
        uint8_t nv = (uint8_t)(cur + 6);    /* adds r3,r2,#6 @0x388d4 */

        s->g_10ea3d = nv;                   /* strb @0x388da */
        if ((int8_t)nv <= 0x2f)             /* cmp r3,#0x2f; ble @0x388e2 */
            return;                         /* b 0x389a8 */
        s->g_10ea3d = (uint8_t)(cur - 0x2a);
                                            /* subs r2,#0x2a; strb
                                             * @0x388e4/e6 */
        return;                             /* b 0x389a8 @0x388e8 */
    }
    for (i = 0, y = 0x36; i != 6; i++, y += 0x25) {
                                            /* movs r7,#0x36 @0x388ea;
                                             * adds r6,#1 @0x3892e; adds
                                             * r7,#0x25 @0x38934; cmp #6
                                             * @0x38938 */
        if (shop_touch_in_box(s, tx, ty, 0x14, y, 0xdc, 0x21) != 0) {
                                            /* rect fila @0x388fe */
            s->g_10ea3e = (uint8_t)i;       /* strb r6 (i) @0x3890e */
            s->g_10ea3d = (uint8_t)(i + (int8_t)old_cur / 6 * 6);
                                            /* sxtb old; blx __divsi3
                                             * 0x6e9b8 @0x38916; muls #6
                                             * @0x38920; adds r6,r6,r3;
                                             * strb @0x38928 */
            do_play(s, 0x1b, 0);            /* movs r0,#0x1b @0x38926;
                                             * movs r1,#0 @0x3892a; bl
                                             * 0x58a20 via 0x389a4 */
            return;                         /* b 0x389a4 -> EXIT */
        }
    }
    if (shop_touch_in_box(s, tx, ty, 0x136, s->area_1ec18c - 0x41,
                          100, 0x23) != 0) {
                                            /* rect YES @0x38952;
                                             * *(int*)0x1ec18c - 0x41
                                             * @0x3894c-e */
        if ((int8_t)s->g_10ea3d > 0x2f)     /* ldrsb @0x3895e; cmp
                                             * r3,#0x2f; bgt @0x38960-2 */
            return;                         /* b 0x389a8 */
        forge_set_popup_type(s, 0x15);      /* movs r0,#0x15 @0x38964;
                                             * bl 0x29e14 @0x38966 */
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x3896a;
                                             * bl 0x58a20 via 0x389a4 */
        return;                             /* b 0x389a4 */
    }
    if (shop_touch_in_box(s, tx, ty, s->area_1ec190 - 0x28, 0, 0x28,
                          0x28) != 0) {     /* rect salir @0x38982;
                                             * *(int*)0x1ec190 - 0x28
                                             * @0x3897e */
        set_game_play_status(s, 4);         /* movs r0,#4 @0x3898a;
                                             * bl 0x22850 @0x3898c */
        forge_change_in_game_menu(s, 0x1c, 0);
                                            /* movs r0,#0x1c; movs r1,#0
                                             * @0x38990-2; bl 0x2cbb0
                                             * @0x38994 */
        s->g_10ea3e = 4;                    /* movs r2,#4; strb @0x389a2 */
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x3899c;
                                             * bl 0x58a20 @0x389a4 */
        return;                             /* add sp,#0x1c @0x389a8? no:
                                             * EXIT tras play */
    }
    return;                                 /* b 0x389a8 @0x38956-8 */
}

/* forgeEquipCraftTouch @ELF 0x38f90 (push {r4-r7,lr}; sub sp,#0x1c).
 * Slots: 0x796fc -> 0x10ea3d, 0x79700 -> 0x10e98a, 0x79558 -> 0x10e9d1,
 * 0x796f0 -> 0x10ea3e, 0x79200 -> 0x1ec18c, 0x794c0 -> 0x10e9a5
 * (itemlist), 0x791f8 -> 0x1ec190. */
void shop_forge_equip_craft_touch(Shop *s)
{
    int tx, ty;
    uint8_t old_cur;
    int i, y;

    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre valido */
    tx = (int)((const uint32_t *)s->touch_1066d0)[0];
                                            /* getTouchEvent bl 0x22e24
                                             * @0x38f94; ldr r0,[r4]
                                             * @0x38fb6 */
    ty = (int)((const uint32_t *)s->touch_1066d0)[1];
                                            /* ldr r1,[r4,#4] @0x38fb8 */
    old_cur = s->g_10ea3d;                  /* ldrb r2,[r6] @0x38fa2; str
                                             * [sp,#0x14] @0x38fa4 */
    if (s->touch_1066d0[0x10] != 0)         /* readyTouchPress bl 0x22d60
                                             * @0x38fa6; bne @0x38fb2 */
        return;                             /* b 0x3910a */

    if (shop_touch_in_box(s, tx, ty, 0x73, 0xf, 0x3c, 0x20) != 0) {
                                            /* rect tab @0x38fc4 (0x73,
                                             * 0xf, 0x3c, 0x20) */
        s->g_10e98a = 0x16;                 /* movs r2,#0x16; strb
                                             * @0x38fe8-ec */
        s->g_10e9d1 = 2;                    /* movs r2,#2; strb
                                             * @0x38ff0-f4 */
        shop_check_craft_crystal(s);        /* bl 0x2834c @0x38ff6 */
        s->g_10ea3d = 0;                    /* strb r7 (=0) @0x38ffa */
        return;                             /* b 0x3910a @0x38ffc */
    }
    if (shop_touch_in_box(s, tx, ty, 10, 0x10a, 0x28, 0x28) != 0) {
                                            /* rect scroll- */
        uint8_t cur = s->g_10ea3d;          /* ldrb */
        uint8_t nv = (uint8_t)(cur - 6);    /* subs r3,r2,#6 */

        s->g_10ea3d = nv;                   /* strb */
        if ((int8_t)nv >= 0)                /* lsls #0x18; bpl */
            return;
        s->g_10ea3d = (uint8_t)(cur + 0x1e);
                                            /* adds r2,#0x1e; strb */
        return;
    }
    if (shop_touch_in_box(s, tx, ty, 0xd7, 0x10a, 0x28, 0x28) != 0) {
                                            /* rect scroll+ */
        uint8_t cur = s->g_10ea3d;          /* ldrb */
        uint8_t nv = (uint8_t)(cur + 6);    /* adds r3,r2,#6 */

        s->g_10ea3d = nv;                   /* strb @0x39030 */
        if ((int8_t)nv <= 0x23)             /* cmp r3,#0x23; ble @0x39036-8
                                             * (pdc: (char)bVar6 < '$') */
            return;                         /* b 0x3910a */
        s->g_10ea3d = (uint8_t)(cur - 0x1e);
                                            /* subs r2,#0x1e @0x3903a; strb
                                             * @0x3903c */
        return;                             /* b 0x3910a @0x3903e */
    }
    for (i = 0, y = 0x36; i != 6; i++, y += 0x25) {
                                            /* movs r7,#0x36 @0x39040;
                                             * adds r6,#1 @0x39084; adds
                                             * r7,#0x25 @0x3908a */
        if (shop_touch_in_box(s, tx, ty, 0x14, y, 0xdc, 0x21) != 0) {
                                            /* rect fila @0x39054 */
            s->g_10ea3e = (uint8_t)i;       /* strb r6 (i) @0x39064 */
            s->g_10ea3d = (uint8_t)(i + (int8_t)old_cur / 6 * 6);
                                            /* sxtb; blx 0x6e9b8
                                             * @0x3906c; muls #6 @0x39076;
                                             * strb @0x3907e */
            do_play(s, 0x1b, 0);            /* movs r0,#0x1b @0x3907c;
                                             * bl 0x58a20 @0x39106 */
            return;
        }
    }
    if (shop_touch_in_box(s, tx, ty, 0x136, s->area_1ec18c - 0x41,
                          100, 0x23) != 0) {
                                            /* rect YES @0x390a8;
                                             * subs r3,#0x41 @0x390a4 */
        if ((int8_t)s->g_10ea3d > 0x21)     /* ldrb+sxtb @0x390b2-b8;
                                             * cmp #0x21; bgt @0x390ba */
            return;                         /* b 0x3910a */
        if (s->itemlist_10e9a5 &&
            s->itemlist_10e9a5[(int8_t)s->g_10ea3d] == 0)
                                            /* ldrb [r2, r3]; cmp #0;
                                             * beq @0x390c0-c4 */
            return;                         /* b 0x3910a */
        forge_set_popup_type(s, 0x15);      /* movs r0,#0x15 @0x390c6;
                                             * bl 0x29e14 @0x390c8 */
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x390cc;
                                             * bl 0x58a20 @0x39106 */
        return;                             /* b 0x39106 */
    }
    if (shop_touch_in_box(s, tx, ty, s->area_1ec190 - 0x28, 0, 0x28,
                          0x28) != 0) {     /* rect salir @0x390e4;
                                             * subs r2,#0x28 @0x390e0 */
        set_game_play_status(s, 4);         /* movs r0,#4 @0x390ec;
                                             * bl 0x22850 @0x390ee */
        forge_change_in_game_menu(s, 0x1c, 0);
                                            /* movs r0,#0x1c @0x390f2;
                                             * bl 0x2cbb0 @0x390f6 */
        s->g_10ea3e = 4;                    /* movs r2,#4; strb @0x39104 */
        do_play(s, 0x1b, 0);                /* movs r0,#0x1b @0x390fe;
                                             * bl 0x58a20 @0x39106 */
        return;                             /* add sp,#0x1c @0x3910a */
    }
    return;                                 /* b 0x3910a @0x390ae/0x390ea */
}

/* ====== drawForgeCrystalCraft @ELF 0x382ec..0x3871e (u15) ============== */

/* Log de ops del draw de forja (sustitucion documentada del log de
 * hooks de las unidades 8/9: mismo proposito, golden). Escribe en
 * forge_ops entradas "op:args;" sin pasarse de forge_ops_cap. */
static void fop(Shop *s, const char *fmt, ...)
{
    va_list ap;
    int n;

    if (!s->forge_ops || s->forge_ops_cap <= 0)
        return;
    if (s->forge_ops_n >= s->forge_ops_cap - 1)
        return;
    va_start(ap, fmt);
    n = vsnprintf(s->forge_ops + s->forge_ops_n,
                  (size_t)(s->forge_ops_cap - s->forge_ops_n), fmt, ap);
    va_end(ap);
    if (n > 0)
        s->forge_ops_n += n;
    if (s->forge_ops_n > s->forge_ops_cap - 1)
        s->forge_ops_n = s->forge_ops_cap - 1;
}

/* GL_DrawString bl 0x6c414 con string arbitrario (el wrapper
 * inv_draw_string u2 siempre manda inv_namebuf). */
static void ds_str(Shop *s, const char *str, int x, int y, int f)
{
    s->fds_count++;
    s->fds_last_x = x;
    s->fds_last_y = y;
    fop(s, "d:%s,%x,%x,%x;", str ? str : "", x, y, f);
    if (s->gl_draw_string)
        s->gl_draw_string(str, x, y, f);
}

/* drawSimpleText bl 0x622ac (7 args: txt, x, y, w, m, f, color). */
static void ds_simple_text(Shop *s, const char *txt, int x, int y,
                           int w, int m, int f, int color)
{
    s->dst_count++;
    s->dst_last[0] = x;
    s->dst_last[1] = y;
    s->dst_last[2] = w;
    s->dst_last[3] = m;
    s->dst_last[4] = f;
    s->dst_last[5] = color;
    fop(s, "D:%s,%x,%x,%x,%x,%x,%x;", txt ? txt : "", x, y, w, m, f,
        color);
    if (s->draw_simple_text)
        s->draw_simple_text(txt, x, y, w, m, f, color);
}

void shop_draw_forge_crystal_craft(Shop *s)
{
    char tabs[0x20];
    int w = s->area_1ec190;                 /* *(int*)0x1ec190 @0x3834a
                                             * (ldr [r7], GOT 0x791f8) */
    int h = s->area_1ec18c;                 /* *(int*)0x1ec18c @0x38350
                                             * (ldr [r5], GOT 0x79200) */
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* ldr [r3] @0x383d8 (GOT
                                             * 0x79210); sustitucion
                                             * NULL del port */
    const uint16_t *cr = (const uint16_t *)s->cr_recipes;
                                            /* ldr [r4,r1] @0x3840e
                                             * (GOT 0x79610) */
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* @0x38472 (GOT 0x792e0) */
    const int32_t *sprtab = s->inv_sprtab;  /* @0x3846a (GOT 0x792dc) */
    int cursor = (int8_t)s->g_10ea3d;       /* ldrb+lsls/asrs
                                             * @0x38316-1c */
    int base = (uint16_t)((int8_t)(cursor / 6) * 6);
                                            /* blx __divsi3 0x6e9b8
                                             * @0x38320; (s8) @0x38324-8;
                                             * muls #6; (u16)
                                             * @0x3832a-30 [sp,0x30/38] */
    int rem = (uint16_t)(int8_t)(cursor % 6);
                                            /* blx __aeabi_idivmod
                                             * 0x6ea94 @0x38336; (s8)
                                            * lsls/asrs @0x3833a-3e;
                                            * (u16) [sp,0x3c] */
    int img8c = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x8c) : 0;
                                            /* ldr [r3,+0x8c] @0x38526 */
    int imgc0 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0xc0) : 0;
                                            /* ldr [r3,+0xc0] @0x385e4 */
    int grp10 = s->forge_grp_792bc ?
        (int)s->forge_grp_792bc[4] : 0;     /* ldr [r5,+0x10] @0x38622 */
    int grp98 = s->forge_grp_792bc ?
        (int)s->forge_grp_792bc[0x26] : 0;  /* ldr [r3,+0x98] @0x386f8 */
    int grp9c = s->forge_grp_792bc ?
        (int)s->forge_grp_792bc[0x27] : 0;  /* ldr [r5,+0x9c] @0x3870a */
    int i, y, id, id2, page;

    memset(tabs, 0, 0x20);                  /* blx 0x1ad10 @0x382f6 */
    memcpy(tabs, "Crystal", 8);             /* W@0x38640/48 -> [sp,0x48/
                                             * 0x4c] @0x38300-8 */
    memcpy(tabs + 0x10, "Alchemy", 8);      /* W@0x3864c/50 -> [sp,0x58/
                                             * 0x5c] @0x3830c-10 */

    ds_ui_box(s, 0, 0, w, h, 0, 2);         /* bl 0x61670 @0x38358 */
    ds_ui_width_box(s, 4, 4, 0x5a, 0, 0x11);
                                            /* bl 0x61964 @0x38368 */
    inv_set_color(s, 0x94a6c4);             /* W@0x38660 @0x3836e */
    ds_font(s, 2);                          /* bl 0x6c278 @0x38374 */
    ds_thick_string(s, "KEY_STR_19", 0x31, 0xe, 4);
                                            /* 0x76394 via W@0x38664 +
                                             * add pc @0x38380; bl
                                             * 0x61e82 @0x38382 */
    ds_font(s, 1);                          /* bl 0x6c278 @0x38388 */
    ds_ui_width_box(s, 0x73, 0x14, 0x3c, 0, 0x10);
                                            /* bl 0x61964 @0x38398 */
    inv_set_color(s, 0x1d8ff);              /* W@0x38668 @0x3839e */
    ds_str(s, tabs, 0x91, 0x1f, 4);         /* bl 0x6c414 @0x383aa */
    ds_ui_width_box(s, 0xb4, 0x14, 0x3c, 0, 0x10);
                                            /* bl 0x61964 @0x383ba */
    inv_set_color(s, 0x99b2da);             /* W@0x3866c @0x383c0 */
    ds_str(s, tabs + 0x10, 0xd2, 0x1f, 4);  /* bl 0x6c414 @0x383cc */
    inv_set_color(s, 0x313958);             /* W@0x38674 @0x383de */
    inv_fill_box(s, split + 0xa, 0x28, (w >> 1) - 0x14, h - 0x41, 0, 2);
                                            /* bl 0x69370 @0x383f6
                                             * (asrs #1 - 0x14 @0x383e8-ee;
                                             * subs #0x41 @0x383f0) */

    for (i = 0, y = 0x37; i != 6; i++, y += 0x25) {
                                            /* movs r1,#0x37 @0x383fa;
                                             * adds #0x25 @0x384f2; cmp
                                             * #6 @0x384f6 */
        id = (base + i <= 0x2f && cr) ?
            (int16_t)cr[(base + i) * 7] : 0; /* ldrh [cr + base*0xe +
                                             * i*0xe] @0x38404-14: muls
                                             * 0xe (s16)base + muls 0xe
                                             * i -> elemento (base+i)*7
                                             * de u16 (stride 0xe) */
        fop(s, "r:%d;", id);
        inv_set_color(s, 0x233145);         /* W@0x3867c @0x3841a */
        inv_fill_box(s, 0x14, y, 0xdc, 0x15, 0, 2);
                                            /* bl 0x69370 @0x3842e */
        if ((int16_t)i == (int16_t)rem) {   /* lsls/asrs + cmp
                                             * @0x38432-442 */
            inv_set_color(s, 0x4263a6);     /* W@0x38680 @0x38448 */
            inv_fill_box(s, 0x14, y, 0xdc, 0x15, 0, 2);
                                            /* bl 0x69370 @0x3845c */
        }
        if (base + i > 0x2f)                /* adds r3,r6,r7; cmp
                                             * #0x2f; bgt @0x38460-4 */
            continue;                       /* b 0x384ee */
        {
            int spr = 0, row = 0;

            if (db && sprtab) {
                spr = sprtab[(int8_t)db[id * 9 + 8]];
                                            /* ldrsb +8; lsls #2; ldr
                                             * @0x3847c-82 */
                row = (int8_t)db[id * 9 + 3] * 0x12;
                                            /* ldrsb +3; muls 0x12
                                             * @0x3848a-90 */
            }
            ds_sub_image_full(s, 0x18, y + 2, 0x12, 0x12, spr, row,
                              0, 0, 0);     /* bl 0x69618 @0x3849e
                                             * (adds r1,#2 @0x38484) */
        }
        inv_set_color(s, ((int16_t)i == (int16_t)rem) ? 0xffc000 :
                      0x298ad9);            /* W@0x3868c / W@0x38690
                                             * @0x384aa-b0 */
        if (shop_get_check_craft_crystal(s, (int16_t)(base + i)) == 0)
                                            /* (s16)(base+i) via
                                             * lsls/asrs @0x384b6-ba;
                                             * bl 0x283a0 @0x384bc */
            inv_set_color(s, 0xaaaaaa);     /* W@0x38694 @0x384c6 */
        if (s->inv_namebuf && s->inv_namebase)
            strcpy(s->inv_namebuf,
                   (const char *)s->inv_namebase +
                   (ptrdiff_t)id * 0x2d);   /* muls 0x2d @0x384ce;
                                             * blx 0x1ad28 @0x384dc */
        ds_str(s, s->inv_namebuf, 0x8c, y + 3, 1);
                                            /* adds r2,#3 @0x384e6;
                                             * bl 0x6c414 @0x384ea */
    }

    if ((int16_t)(base + rem) > 0x2f)       /* adds r7,r7,r3 @0x384fe;
                                             * cmp #0x2f; ble @0x38500-2 */
        goto dots;                          /* b 0x3860a @0x38504 */
    id2 = cr ? (int16_t)cr[(base + rem) * 7] : 0;
                                            /* ldrsh [cr + (base+rem)*0xe]
                                             * @0x38506-0e (muls 0xe
                                             * @0x38506-8; idx = base+rem
                                             * = cursor) */
    ds_font(s, 1);                          /* bl 0x6c278 @0x38512 */
    ds_image_full(s, img8c, split + 0x16, 0x34, 0, 0);
                                            /* bl 0x6964a @0x3852e */
    {
        int spr = 0, row = 0;

        if (db && sprtab) {
            spr = sprtab[(int8_t)db[id2 * 9 + 8]];
                                            /* ldrsb +8 @0x3854e; lsls
                                             * #2; ldr @0x38552-4 */
            row = (int8_t)db[id2 * 9 + 3] * 0x12;
                                            /* ldrsb +3 @0x3855c; muls
                                             * @0x38562 */
        }
        ds_sub_image_full(s, split + 0x19, 0x36, 0x12, 0x12, spr, row,
                          0, 0, 0);         /* bl 0x69618 @0x3856c */
    }
    if (s->inv_namebase)
        ds_str(s, (const char *)s->inv_namebase +
               (ptrdiff_t)id2 * 0x2d, split + 0x37, 0x37, 0);
                                            /* muls 0x2d @0x38572-4;
                                             * bl 0x6c414 @0x38582 */
    inv_set_color(s, 0xbbf9ff);             /* W@0x386a4 @0x38588 */
    ds_font(s, 1);                          /* bl 0x6c278 @0x3858e */
    if (s->tstr_79784 && db)
        ds_str(s, s->tstr_79784 + (int8_t)db[id2 * 9] * 0x1d,
               split + 0xd2, 0x5a, 2);      /* ldrsb [db+id2*9]
                                             * @0x38598; muls 0x1d
                                             * @0x3859e; bl 0x6c414
                                             * @0x385aa */
    if (s->desc_79300) {
        int didx = (id2 > 0x283) ? id2 - 0x284 : 0;
                                            /* cmp r7,#0x283; ble
                                             * @0x385ae-b2; adds r5,r7,
                                             * -0x284 (W@0x386b0)
                                             * @0x385b4-6 */

        ds_simple_text(s, s->desc_79300 + didx * 0x99, split + 0x1e,
                       0x6e, 0xb4, 5, 0, 0xbdb6ce);
                                            /* muls 0x99 @0x385bc; bl
                                             * 0x622ac @0x385d6 (color
                                             * W@0x386b8) */
    }
    ds_image_full(s, imgc0, split + 0x78, h - 0x3c, 1, 0);
                                            /* subs #0x3c @0x385e6; bl
                                             * 0x6964a @0x385ee */
    inv_set_color(s, 0x443419);             /* W@0x386bc @0x385f4 */
    ds_str(s, "KEY_STR_2040", split + 0x78, h - 0x30, 4);
                                            /* 0x7639f via W@0x386c0 +
                                             * add pc @0x38600; subs
                                             * #0x30 @0x38604; bl
                                             * 0x6c414 @0x38606 */

dots:
    page = cursor / 6;                      /* ldrsb @0x38612; blx
                                             * 0x6e9b8 @0x38616 */
    for (i = 0; i != 8; i++) {              /* movs r6,#0 @0x3860c;
                                             * adds #1 @0x386e4; cmp #8
                                             * @0x386ec */
        ds_sub_image_full(s, 0x62 + i * 0xa, 0x11b, 6, 6, grp10,
                          (i == page) ? 0 : 6, 0, 0, 1);
                                            /* x = i*0xa+0x62 (muls #0xa
                                             * @0x38626; adds #0x62
                                             * @0x38634) o r7 acumulado
                                             * (mismo valor); y =
                                             * W@0x386c8 = 0x11b (rama
                                             * pagina actual) y
                                             * W@0x3871c = 0x11b (resto):
                                             * MISMO literal; bl
                                             * 0x69618 @0x386e6 */
    }
    ds_image_full(s, grp98, 0x1e, 0x11e, 4, 1);
                                            /* r2 = 0x8f<<1 = 0x11e
                                             * @0x386f6-fa; bl 0x6964a
                                             * @0x38704 */
    ds_image_full(s, grp9c, 0xeb, 0x11e, 4, 1);
                                            /* @0x38714 */
}

/* ====== drawForgeEquipCraft @ELF 0x389c8..0x38e46 (u16) ================= */

void shop_draw_forge_equip_craft(Shop *s)
{
    char tabs[0x20];
    int w = s->area_1ec190;                 /* *(0x1ec190) @0x38a26-8
                                             * (r7 = *(GOT 0x791f8)) */
    int h = s->area_1ec18c;                 /* *(0x1ec18c) @0x38a2c-30
                                             * (r5 = *(GOT 0x79200)) */
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* [sp,0x20] @0x38ab0-b2
                                             * (GOT 0x79210); sustitucion
                                             * NULL del port */
    const uint16_t *cr = (const uint16_t *)s->al_recipes;
                                            /* ldrh [cr + (s16)base*0xe +
                                             * i*0xe] @0x38adc-f0 (GOT
                                             * 0x79618, tabla ALCHEMY/EQUIP
                                             * 0x22 entradas, NO 0x79610) */
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* @0x38b64-6 (GOT 0x792e0) */
    const int32_t *sprtab = s->inv_sprtab;  /* @0x38b5c-62 (GOT 0x792dc) */
    const uint8_t *itemlist = s->itemlist_10e9a5;
                                            /* ldrb [il + base + i]
                                             * @0x38b4e-50 (GOT 0x794c0) */
    int cursor = (int8_t)s->g_10ea3d;       /* ldrb **(GOT 0x796fc)
                                             * @0x389f0-f8; el port lee el
                                             * byte 0x10ea3d directo (mismo
                                             * target del puntero, susti-
                                             * tucion documentada) */
    int base = (uint16_t)((int8_t)(cursor / 6) * 6);
                                            /* blx __divsi3 0x6e9b8
                                             * @0x389fc; (s8) @0x38a00-4;
                                             * muls #6 @0x38a06; (u16)
                                             * @0x38a08-c [sp,0x34/0x3c] */
    int rem = (uint16_t)(int8_t)(cursor % 6);
                                            /* blx __aeabi_idivmod 0x6ea94
                                             * @0x38a12; lsls/asrs/lsrs
                                             * @0x38a16-1c [sp,0x40] */
    int img8c = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x8c) : 0;
                                            /* ldr [r3,+0x8c] @0x38c32-4 */
    int imgc0 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0xc0) : 0;
                                            /* adds #0xc0 @0x38cfc; ldr
                                             * @0x38d02 */
    int imgcc = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0xcc) : 0;
                                            /* adds #0xcc @0x38bca-c; ldr
                                             * @0x38bce (fila bloqueada) */
    int yb = s->ccp_ybase ? *s->ccp_ybase : 0;
                                            /* **(GOT 0x79214) @0x38dba-be
                                             * (y del detalle locked) */
    int grp10 = s->forge_grp_792bc ?
        (int)s->forge_grp_792bc[4] : 0;     /* ldr [r5,+0x10] @0x38dde/f6 */
    int grp98 = s->forge_grp_792bc ?
        (int)s->forge_grp_792bc[0x26] : 0;  /* ldr [r3,+0x98] @0x38e20-4 */
    int grp9c = s->forge_grp_792bc ?
        (int)s->forge_grp_792bc[0x27] : 0;  /* adds #0x9c @0x38e2e; ldr
                                             * @0x38e36 */
    int i, y, id, id2, page;

    memset(tabs, 0, 0x20);                  /* blx 0x1ad10 @0x389d2 */
    memcpy(tabs, "Crystal", 8);             /* W@0x38d24/2c -> [sp,0x48/
                                             * 0x4c] @0x389d6-e4 */
    memcpy(tabs + 0x10, "Alchemy", 8);      /* W@0x38d30/34 -> [sp,0x58/
                                             * 0x5c] @0x389e6-ec */

    ds_ui_box(s, 0, 0, w, h, 0, 2);         /* bl 0x61670 @0x38a34 */
    ds_ui_width_box(s, 4, 4, 0x5a, 0, 0x11);
                                            /* bl 0x61964 @0x38a44 */
    inv_set_color(s, 0x94a6c4);             /* W@0x38d44 @0x38a48-4a */
    ds_font(s, 2);                          /* bl 0x6c278 @0x38a50 */
    ds_thick_string(s, "KEY_STR_19", 0x31, 0xe, 4);
                                            /* 0x76394 via W@0x38d48 +
                                             * add pc @0x38a5c; bl
                                             * 0x61e82 @0x38a5e */
    ds_font(s, 1);                          /* bl 0x6c278 @0x38a62 */
    ds_ui_width_box(s, 0x73, 0x14, 0x3c, 0, 0x10);
                                            /* bl 0x61964 @0x38a74 */
    inv_set_color(s, 0x99b2da);             /* W@0x38d4c @0x38a78-7a
                                             * (INTERCAMBIADO vs crystal:
                                             * aqui Crystal=0x99b2da) */
    ds_str(s, tabs, 0x91, 0x1f, 4);         /* bl 0x6c414 @0x38a86 */
    ds_ui_width_box(s, 0xb4, 0x14, 0x3c, 0, 0x10);
                                            /* bl 0x61964 @0x38a96 */
    inv_set_color(s, 0x1d8ff);              /* W@0x38d50 @0x38a9a-9c
                                             * (Alchemy=0x1d8ff) */
    ds_str(s, tabs + 0x10, 0xd2, 0x1f, 4);  /* bl 0x6c414 @0x38aa8 */
    inv_set_color(s, 0x313958);             /* W@0x38d58 @0x38aae-ba */
    inv_fill_box(s, split + 0xa, 0x28, (w >> 1) - 0x14, h - 0x41, 0, 2);
                                            /* bl 0x69370 @0x38ad4
                                             * (asrs #1 - 0x14 @0x38ac4-c8;
                                             * subs #0x41 @0x38aca) */

    for (i = 0, y = 0x3a; i != 6; i++, y += 0x25) {
                                            /* movs r7,#0x3a @0x38ad2;
                                             * adds #0x25 @0x38bf2; cmp #6
                                             * @0x38bf4 (rect y = r7-3) */
        id = (base + i <= 0x21 && cr) ?
            (int16_t)cr[(base + i) * 7] : 0; /* ldrh [cr + (s16)base*0xe +
                                             * i*0xe] @0x38adc-f0 (muls
                                             * 0xe x2, elemento (base+i)*7
                                             * de u16); gate base+i > 0x21
                                             * bgt @0x38b3e-42 (0x22
                                             * entradas) */
        fop(s, "r:%d;", id);
        inv_set_color(s, 0x233145);         /* W@0x38d5c @0x38ade-f6 */
        inv_fill_box(s, 0x14, y - 3, 0xdc, 0x15, 0, 2);
                                            /* subs r2,r7,#3 @0x38afa; bl
                                             * 0x69370 @0x38b0e */
        if ((int16_t)i == (int16_t)rem) {   /* [sp,0x40] vs i (lsls/asrs
                                             * ambos) @0x38b12-20 */
            inv_set_color(s, 0x4263a6);     /* W@0x38d64 @0x38b24-6 */
            inv_fill_box(s, 0x14, y - 3, 0xdc, 0x15, 0, 2);
                                            /* bl 0x69370 @0x38b3a */
        }
        if (base + i > 0x21)                /* adds r3,r6,r5; cmp #0x21;
                                             * bgt @0x38b3e-42 */
            continue;                       /* b 0x38bf0 */
        if (itemlist && itemlist[base + i] == 0) {
                                            /* ldrb [il+base+i]
                                             * @0x38b4e-50; cmp/beq
                                             * @0x38b58-5a (guard NULL =
                                             * sustitucion del port) */
            ds_image_full(s, imgcc, 0x18, y - 2, 0, 0);
                                            /* subs r2,r7,#2 @0x38bd0;
                                             * assets+0xcc @0x38bca-ce; bl
                                             * 0x6964a @0x38bd4 */
            inv_set_color(s, 0xaaaaaa);     /* W@0x38d80 @0x38bd8-da */
        } else {
            int spr = 0, row = 0;

            if (db && sprtab) {
                spr = sprtab[(int8_t)db[id * 9 + 8]];
                                            /* ldrsb +8 @0x38b70-2; lsls
                                             * #2; ldr @0x38b74-6 */
                row = (int8_t)db[id * 9 + 3] * 0x12;
                                            /* ldrsb +3 @0x38b7c; muls
                                             * 0x12 @0x38b80-2 */
            }
            ds_sub_image_full(s, 0x18, y - 1, 0x12, 0x12, spr, row,
                              0, 0, 0);     /* ip = r7-1 @0x38b5e-60; bl
                                             * 0x69618 @0x38b90 */
            inv_set_color(s, ((int16_t)i == (int16_t)rem) ? 0xffc000 :
                          0x298ad9);        /* W@0x38d78 / W@0x38d7c
                                             * @0x38b94-ba */
            if (shop_get_check_craft_alchemy(s,
                                             (int16_t)(base + i)) == 0)
                                            /* (s16)(base+i) via
                                             * lsls/asrs @0x38ba6-ac; bl
                                             * 0x284bc @0x38bae */
                inv_set_color(s, 0xaaaaaa); /* W@0x38d80 @0x38bb6-b8 */
        }
        if (s->inv_namebase)
            ds_str(s, (const char *)s->inv_namebase +
                   (ptrdiff_t)id * 0x2d, 0x8c, y, 1);
                                            /* muls 0x2d @0x38bbc-c0
                                             * (rama ok) / @0x38bde-e2
                                             * (rama locked); bl 0x6c414
                                             * @0x38bec: SIN strcpy ni
                                             * namebuf, draw directo de
                                             * namebase (a diferencia del
                                             * crystal u15) */
    }

    if ((int8_t)s->g_10ea3d > 0x21)         /* ldrb+lsls/asrs @0x38bfa-c0;
                                             * cmp #0x21; ble @0x38c02-4:
                                             * gate (s8)cursor, NO
                                             * (s16)(base+rem) */
        goto dots;                          /* b 0x38dc6 */
    if (itemlist && itemlist[cursor] == 0) {
                                            /* ldr r2 = *(GOT 0x794c0)
                                             * @0x38c08-a; ldrb [r2,cursor]
                                             * @0x38c0c; cmp/beq @0x38c0e-12
                                             * -> rama locked 0x38da8 */
        inv_set_color(s, 0xfff9d7);         /* W@0x38e48 @0x38da8-aa */
        ds_str(s, "KEY_STR_191", split + (split >> 1), yb, 4);
                                            /* 0x763b7 via W@0x38e4c +
                                             * add pc @0x38db0-b4; r1 =
                                             * split + (asrs #1) @0x38db6-b8;
                                             * r2 = **(GOT 0x79214)
                                             * @0x38dba-be; bl 0x6c414
                                             * @0x38dc2 (cola comun
                                             * 0x38dc0) */
        goto dots;                          /* la rama locked NO dibuja
                                             * assets+0xc0/KEY_STR_2040 */
    }
    id2 = cr ? (int16_t)cr[cursor * 7] : 0; /* muls 0xe @0x38c14-6; ldrsh
                                             * [cr, cursor*0xe] @0x38c1e
                                             * (elemento cursor*7) */
    ds_font(s, 1);                          /* bl 0x6c278 @0x38c1a-20 */
    ds_image_full(s, img8c, split + 0x16, 0x34, 0, 0);
                                            /* adds #0x16 @0x38c36; bl
                                             * 0x6964a @0x38c3c */
    {
        int spr = 0, row = 0;

        if (db && sprtab) {
            spr = sprtab[(int8_t)db[id2 * 9 + 8]];
                                            /* ldrsb +8 @0x38c5c; lsls #2;
                                             * ldr @0x38c60-2 */
            row = (int8_t)db[id2 * 9 + 3] * 0x12;
                                            /* ldrsb +3 @0x38c6a; muls
                                             * 0x12 @0x38c6e-70 */
        }
        ds_sub_image_full(s, split + 0x19, 0x36, 0x12, 0x12, spr, row,
                          0, 0, 0);         /* ip = split+0x19 @0x38c40-4;
                                             * bl 0x69618 @0x38c7a */
    }
    if (s->inv_namebase)
        ds_str(s, (const char *)s->inv_namebase +
               (ptrdiff_t)id2 * 0x2d, split + 0x37, 0x37, 0);
                                            /* muls 0x2d @0x38c80-2; bl
                                             * 0x6c414 @0x38c90 */
    inv_set_color(s, 0xbbf9ff);             /* W@0x38d88 @0x38c94-6 */
    ds_font(s, 1);                          /* bl 0x6c278 @0x38c9a-c */
    if (s->tstr_79784 && db)
        ds_str(s, s->tstr_79784 + (int8_t)db[id2 * 9] * 0x1d,
               split + 0xd2, 0x5a, 2);      /* ldrsb [db+id2*9] @0x38ca4-6;
                                             * muls 0x1d @0x38cac; bl
                                             * 0x6c414 @0x38cb8 */
    if (!db || item_check_equip((unsigned char)db[id2 * 9]) == 0) {
                                            /* ldrsb @0x38cc0; bl
                                             * checkEquipItem 0x63b3c
                                             * @0x38cc2; cmp/beq @0x38cc8-a
                                             * (solo con ret 0 hay texto);
                                             * guard db = sustitucion */
        int didx = (id2 > 0x283) ? id2 - 0x684 : 0;
                                            /* cmp r7,#0x283; ble
                                             * @0x38cce-d0 (r0 = 0 del ret);
                                             * adds r0,r7,W@0x38d94
                                             * (= -0x684) @0x38cd2-4: OJO,
                                             * -0x684, NO -0x284 como u15 */

        ds_simple_text(s, s->desc_79300 + didx * 0x99, split + 0x1e,
                       0x6e, 0xb4, 5, 0, 0xbdb6ce);
                                            /* muls 0x99 @0x38cd6-8; bl
                                             * 0x622ac @0x38cf4 (color
                                             * W@0x38d9c) */
    }
    ds_image_full(s, imgc0, split + 0x78, h - 0x3c, 1, 0);
                                            /* adds #0x78 @0x38cfa; subs
                                             * #0x3c @0x38d04; bl 0x6964a
                                             * @0x38d0c */
    inv_set_color(s, 0x443419);             /* W@0x38da0 @0x38d10-12 */
    ds_str(s, "KEY_STR_2040", split + 0x78, h - 0x30, 4);
                                            /* 0x7639f via W@0x38da4 +
                                             * add pc @0x38d18-1c; subs
                                             * #0x30 @0x38d20; b 0x38dc0 ->
                                             * bl 0x6c414 @0x38dc2 */

dots:
    page = cursor / 6;                      /* ldrsb @0x38dca-d0; blx
                                             * __divsi3 0x6e9b8 @0x38dd2
                                             * (dentro del loop, mismo
                                             * valor cada iteracion) */
    for (i = 0; i != 6; i++) {              /* movs r6,#0 @0x38dc8; adds
                                             * #1 @0x38e10; cmp #6 @0x38e18:
                                             * 6 puntos, NO 8 como u15 */
        ds_sub_image_full(s, 0x6a + i * 0xa, 0x11b, 6, 6, grp10,
                          (i == page) ? 0 : 6, 0, 0, 1);
                                            /* rama pagina actual: muls
                                             * 0xa @0x38de0-2 + adds 0x6a
                                             * @0x38df0; resto: r7 = 0x6a
                                             * acumulado @0x38dc6/e16 (mismo
                                             * valor); y = W@0x38e58 = 0x11b
                                             * (mismo literal que u15); bl
                                             * 0x69618 @0x38e12 */
    }
    ds_image_full(s, grp98, 0x1e, 0x11e, 4, 1);
                                            /* r2 = 0x8f<<1 = 0x11e
                                             * @0x38e22-6; bl 0x6964a
                                             * @0x38e30 */
    ds_image_full(s, grp9c, 0xeb, 0x11e, 4, 1);
                                            /* @0x38e36-40 */
}

/* =================== forja: melting (u17) ================= */

/* getMeltingResultRate @ELF 0x65bf8..0x65cd5 (Ghidra 0x75bf8).
 * Param (r0) = id del ingrediente; el 2o arg del caller (r1) NO se
 * usa en el asm. id2 = (s16)items_123b4a[(s8)*(u8*)0x10e9d0 * 0x6a]
 * (ldrb @0x65c08 + s8 + muls 0x6a @0x65c10 + ldrsh @0x65c12; items
 * via GOT 0x792e8, slot 0x10e9d0 via GOT 0x79760). u4 =
 * (u8)itemdb[id2*9] (ldrb @0x65c22; itemdb via GOT 0x792e0).
 * switch u32 de (param - 0x30a) (adds r0,r0,r4 con W@0x65ce0 = -778
 * @0x65c16; cmp #5 bhi default @0x65c24-6; tabla uqi inline
 * @0x65c2c via __gnu_thumb1_case_uqi bl 0x6e990 @0x65c28):
 * - case 0 @0x65c32: base = 3 @0x65c36; u4 > 0xd (cmp/bhi
 *   @0x65c38-a) -> default; base = (u16)(s8)tbl0[u4] (ldrsb
 *   @0x65ca4 + u16 @0x65ca6-8; tbl0 @0x77a2e, 14 bytes).
 * - case 1 @0x65c44: u4 > 0xd (cmp/bhi @0x65c44-6) -> base = 3
 *   @0x65c90; si no base = 0x19 @0x65c54, si (1<<u4) & 0x67c
 *   (tst W@0x65cec @0x65c56, bne default) se queda 0x19; base = 0xa
 *   @0x65c5a, si (1<<u4) & 0x3803 (tst W@0x65cf0 @0x65c8c) se queda
 *   0xa; si no base = 3 @0x65c90.
 * - case 2 @0x65cac: base = 0xf (movs r4,#0xf; cae al default).
 * - case 3 @0x65c60: base = 3 @0x65c64; u4 > 0x10 (cmp/bhi
 *   @0x65c66-8) -> default; base = (u16)(s8)tbl3[u4] (tbl3
 *   @0x77a3a, 17 bytes).
 * - case 4 @0x65c72: u4 < 0x11 (cmp/bhi @0x65c72-4 a 0x65c90): base
 *   = 0xf @0x65c82, si (1<<u4) & 0x1c180 (tst W@0x65cf8 @0x65c84)
 *   se queda 0xf; base = 5 @0x65c8a, si (1<<u4) & 0x3e7f (tst
 *   W@0x65cfc @0x65c8c) se queda 5; si no base = 3 @0x65c90.
 *   u4 >= 0x11 -> base = 3.
 * - case 5 @0x65c94: base = 3 @0x65c98; u4 > 0x10 (cmp/bhi
 *   @0x65c9c-e) -> default; base = (u16)(s8)tbl5[u4] (tbl5
 *   @0x77a4b, 17 bytes).
 * Cola comun @0x65cae: add = (s8)itemdb[id2*9+2]*2 +
 * (s8)itemdb[id2*9+1]*10 + base (ldrsb +1/+2 @0x65cb6/c, muls 0xa
 * @0x65cbe, lsls #1 @0x65cc0, adds @0x65cc2/c4); (s16) @0x65cc6-8 y
 * clamp > 100 -> 100 (cmp #0x64 ble @0x65cca-cce; movs r4,#0x64
 * @0x65cce).
 * Sustituciones documentadas: guards NULL de items_123b4a/
 * inv_itemdb (en el asm los slots GOT siempre son validos) y id2 < 0
 * (OOB de itemdb no determinista, igual que en el asm) -> return 0. */
int shop_get_melting_result_rate(const Shop *s, int id)
{
    static const signed char tbl0[14] = {0, 0, 20, 20, 20, 20, 30, 30,
                                         30, 3, 3, 30, 10, 10};
    static const signed char tbl3[17] = {10, 10, 10, 10, 5, 5, 5, 5, 5,
                                         5, 5, 25, 25, 5, 5, 5, 5};
    static const signed char tbl5[17] = {5, 15, 15, 15, 5, 5, 5, 5, 5,
                                         5, 5, 15, 15, 5, 5, 5, 5};
    const uint8_t *db;
    int id2, base, add;

    if (!s->items_123b4a || !s->inv_itemdb)
        return 0;                       /* sustitucion documentada */
    id2 = shop_item_at(s->items_123b4a, s->g_10e9d0);
                                            /* ldrsh @0x65c12 */
    if (id2 < 0)
        return 0;                       /* sustitucion documentada */
    db = (const uint8_t *)s->inv_itemdb + id2 * 9;
                                            /* lsls #3 + adds @0x65cae-b2 */
    switch ((unsigned)(id - 0x30a)) {       /* adds @0x65c16; cmp #5
                                             * bhi @0x65c24-6 */
    case 0:                                 /* @0x65c32 */
        base = 3;
        if ((unsigned)db[0] > 0xd)          /* cmp #0xd; bhi @0x65c38-a */
            break;
        base = (uint16_t)(int32_t)tbl0[db[0]];
                                            /* ldrsb @0x65ca4 + u16 */
        break;
    case 1:                                 /* @0x65c44 */
        if ((unsigned)db[0] > 0xd) {        /* cmp #0xd; bhi @0x65c44-6 */
            base = 3;                       /* @0x65c90 */
            break;
        }
        base = 0x19;                        /* movs @0x65c54 */
        if ((1u << db[0]) & 0x67c)          /* tst W@0x65cec @0x65c56 */
            break;                          /* bne default @0x65c58 */
        base = 0xa;                         /* movs @0x65c5a */
        if ((1u << db[0]) & 0x3803)         /* tst W@0x65cf0 @0x65c8c */
            break;                          /* bne default @0x65c8e */
        base = 3;                           /* @0x65c90 */
        break;
    case 2:                                 /* @0x65cac */
        base = 0xf;
        break;
    case 3:                                 /* @0x65c60 */
        base = 3;
        if ((unsigned)db[0] > 0x10)         /* cmp #0x10; bhi @0x65c66-8 */
            break;
        base = (uint16_t)(int32_t)tbl3[db[0]];
        break;
    case 4:                                 /* @0x65c72 */
        if ((unsigned)db[0] < 0x11) {       /* cmp #0x10; bhi @0x65c72-4 */
            base = 0xf;                     /* movs @0x65c82 */
            if ((1u << db[0]) & 0x1c180)    /* tst W@0x65cf8 @0x65c84 */
                break;                      /* bne default @0x65c86 */
            base = 5;                       /* movs @0x65c8a */
            if ((1u << db[0]) & 0x3e7f)     /* tst W@0x65cfc @0x65c8c */
                break;                      /* bne default @0x65c8e */
            base = 3;                       /* @0x65c90 */
            break;
        }
        base = 3;                           /* @0x65c90 */
        break;
    case 5:                                 /* @0x65c94 */
        base = 3;
        if ((unsigned)db[0] > 0x10)         /* cmp #0x10; bhi @0x65c9c-e */
            break;
        base = (uint16_t)(int32_t)tbl5[db[0]];
        break;
    default:                                /* @0x65cae (r4 heredado) */
        base = 3;
        break;
    }
    add = (int8_t)db[1] * 10 + (int8_t)db[2] * 2 + base;
                                            /* muls 0xa @0x65cbe; lsls #1
                                             * @0x65cc0; adds @0x65cc2/c4 */
    add = (int16_t)(add & 0xffff);          /* lsls/asrs #0x10
                                             * @0x65cc6-8 */
    if (add > 100)                          /* cmp #0x64; ble @0x65cca-ce */
        add = 100;                          /* movs r4,#0x64 @0x65cce */
    return add;
}

/* getMeltingResutItemId @ELF 0x65d04..0x65d23 (Ghidra 0x75d04;
 * "Resut" [sic] es el simbolo original). idx = (u16)(id - 0x30a)
 * (adds r0,r0,r3 con W@0x65d24 = -778 @0x65d06; u16 @0x65d08-a);
 * idx < 6 (cmp #5 bhi @0x65c0c-e) -> (s16)tbl[idx] (ldrh
 * @0x65d18; tbl @0x77a60 = 6 u16 via W@0x65d28 + add pc @0x65d14-6
 * + adds #0x78 @0x65d16); idx >= 6 -> -1 (W@0x65d2c = 0xffff,
 * (s16) @0x65d1e-20). */
int shop_get_melting_result_item_id(int id)
{
    static const int16_t tbl[6] = {0x2c2, 0x2c3, 0x2c4, 0x2c5, 0x2c6,
                                   0x2c7};
    unsigned idx = (unsigned)(id - 0x30a) & 0xffff;

    if (idx < 6)
        return tbl[idx];
    return -1;
}

/* =================== forja: enchant (u18) ==================== */

/* setPopupInfo bl 0x2b334 de la forja enchant: (0, -1, msg, 0xf03300,
 * -1, e). e = r4 = (s8)*(u8*)0x10ea3d en la Key, 1 en el Touch
 * ([sp]=-1, [sp,4]=e @0x37e04-6/0x37e2a-c y 0x37fde-e0/0x38006-8). */
static void forge_popup_info(Shop *s, const void *msg, int c, int e)
{
    s->spif_count++;
    s->spif_last_a = 0;
    s->spif_last_msg = (int)(size_t)msg;    /* addr del string 0x76355/
                                             * 0x7637a/0x76387/0x7616a/
                                             * 0x75d0a/0x75d17 */
    s->spif_last_c = c;
    s->spif_last_d = -1;
    s->spif_last_e = e;
    if (s->set_popup_info)
        s->set_popup_info(0, -1, msg, c, -1, e);
}

/* setItem @ELF 0x64230 (bl @0x37e74/0x37ecc/0x38068/0x380c0):
 * setItem(dest, (s16)item[0], (s8)item[0x12]). */
static void forge_set_item(Shop *s, void *dst, const uint8_t *item)
{
    int id = item ? (int16_t)(item[0] | (item[1] << 8)) : 0;
                                            /* ldrsh [r4,#0] */
    int color = item ? (int8_t)item[0x12] : 0;
                                            /* ldrsb [r4,#0x12] */

    s->sit_count++;
    s->sit_last_id = id;
    s->sit_last_color = color;
    if (s->set_item)
        s->set_item(dst, id, color);
}

/* searchEmptyIdx @ELF 0x627ae (bl @0x37eb2/0x380a6). */
static int forge_search_empty_idx(Shop *s, const uint8_t *base, int flag)
{
    s->sei_count++;
    s->sei_last_flag = flag;
    s->sei_last_ret = 0;
    if (s->search_empty_idx)
        s->sei_last_ret = s->search_empty_idx(base, flag);
    return s->sei_last_ret;
}

/* getItemList @ELF 0x643b4 (bl @0x37e38/0x37f86): r0 = 0xe. */
static void forge_get_item_list(Shop *s, int n)
{
    s->gil_count++;
    s->gil_last_n = n;
    if (s->get_item_list)
        s->get_item_list(n);
}

/* canISave @ELF 0x34614 (bl @0x37dda/0x37fb2). */
static int forge_can_i_save(Shop *s)
{
    s->cis_count++;
    s->cis_last_ret = 1;
    if (s->can_i_save)
        s->cis_last_ret = s->can_i_save();
    return s->cis_last_ret;
}

/* Cola comun de confirmacion @0x37e44..0x37ef2 (key) /
 * @0x38038..0x380e6 (touch): state = (s8)*(u8*)0x10ea40 (ldrb+sxtb
 * @0x37e48-4c). state==1 @0x37e52: devolver el item colocado a la
 * lista de equip 0x11e872 en el slot (s8)*0x10ea92 y salir al menu
 * con changeInGameMenu(state, state). state==2 @0x37ea4: moverlo a la
 * pagina 0 del inventario (0x123b4a, count 0x123b49) via
 * searchEmptyIdx y changeInGameMenu(2, 1). state otro: solo play. */
static void forge_enchant_confirm(Shop *s)
{
    int state = (int8_t)s->g_10ea40;        /* ldrb+sxtb @0x37e48-4c */
    const uint8_t *item = s->forge_item_11cc42;
                                            /* *(int*)0x11cc42 via slot
                                             * 0x79834 @0x37e6a/0x37ec2 */

    if (state == 1) {                       /* cmp r3,#1; bne @0x37e4e-50 */
        int slot = (int8_t)s->g_10ea92;     /* ldrsb @0x37e5c (slot
                                             * 0x796e4 -> 0x10ea92) */
        uint8_t *dest = s->equip_inv_11e872 + slot * 0x6a;
                                            /* muls #0x6a @0x37e60;
                                             * adds @0x37e66 (slot
                                             * 0x795c0 -> 0x11e872) */

        if (!s->equip_inv_11e872)
            return;                         /* AVISO: slot siempre
                                             * valido en asm */
        forge_set_item(s, dest, item);      /* bl 0x64230 @0x37e74 */
        if (item)
            memcpy(dest, item, 0x6a);       /* blx 0x1ad04 @0x37e88
                                             * (dest recomputado igual:
                                             * (s8)*0x10ea92 @0x37e7e) */
        forge_change_in_game_menu(s, state, state);
                                            /* adds r1,r6; adds r0,r6;
                                             * bl 0x2cbb0 @0x37e90 */
        s->g_10ea3e = s->g_10ea92;          /* ldrb/strb @0x37e9a-c
                                             * (slot 0x796f0) */
        return;                             /* b 0x37eec */
    }
    if (state == 2) {                       /* cmp r6,#2; bne @0x37ea0-2 */
        const uint8_t *base = s->items_123b4a;
                                            /* *(int*)0x123b4a via slot
                                             * 0x792e8 @0x37ea8 */
        int idx;

        if (!base)
            return;                         /* AVISO: slot siempre
                                             * valido en asm */
        idx = forge_search_empty_idx(s, base,
                                     (int8_t)s->g_123b48);
                                            /* ldrsb [r3,0] del slot
                                             * 0x792f8 -> 0x123b48;
                                             * bl 0x627ae @0x37eb2 */
        {
            uint8_t *dest = (uint8_t *)base + idx * 0x6a;
                                            /* muls #0x6a @0x37eba;
                                             * adds @0x37ebe */

            forge_set_item(s, dest, item);  /* bl 0x64230 @0x37ecc */
            if (item)
                memcpy(dest, item, 0x6a);   /* blx 0x1ad04 @0x37ed6 */
        }
        if (s->ds_cnt_p0)
            (*(uint8_t *)s->ds_cnt_p0)++;   /* ldrb/adds #1/strb
                                             * @0x37ee2-6 (slot 0x792e4
                                             * -> 0x123b49) */
        forge_change_in_game_menu(s, 2, 1); /* movs r1,#1;
                                             * bl 0x2cbb0 @0x37ee8 */
        return;                             /* b 0x37eec */
    }
    /* state otro: sin Item/memcpy, cae al play comun @0x37eec. */
}

/* forgeEnchantKey @ELF 0x37d68 (push {r4-r7,lr}; sub sp,#0x14). */
void shop_forge_enchant_key(Shop *s)
{
    int kc;

    if (*s->bkey_1066f8 == 0)               /* ldrb @0x37d74; beq EXIT */
        return;                             /* @0x37d7a */
    kc = *s->keycode_1066f4;                /* ldr [r3] @0x37d80 */

    if (kc == -1 || kc == 0x32) {           /* adds r1,#1; beq
                                             * @0x37d82-4 (kc == -1) y
                                             * cmp #0x32; beq
                                             * @0x37d9a-c (kc == 0x32) */
        s->g_10ea3d = 0;                    /* b 0x37e1c: movs r2,#0;
                                             * strb @0x37dca (slot
                                             * 0x796fc) */
        return;                             /* b 0x37ef4 */
    }
    if (kc == -2 || kc == 0x38) {           /* adds r1,#2; beq
                                             * @0x37d8e-90 (kc == -2) y
                                             * cmp #0x38; beq
                                             * @0x37dac-e (kc == 0x38) */
        if (s->g_10e9d0 > 0x7f)             /* ldrb @0x37dbc; cmp #0x7f;
                                             * bls @0x37dbe-c2 */
            return;                         /* b 0x37ef4 */
        s->g_10ea3d = 1;                    /* movs r2,#1; strb
                                             * @0x37dc6-ca (slot
                                             * 0x796fc) */
        return;                             /* b 0x37ef4 */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r2,#5; beq
                                             * @0x37d8a-c (kc == -5) y
                                             * cmp #0x35; beq
                                             * @0x37da8-aa (kc == 0x35) */
        int r4 = (int8_t)s->g_10ea3d;       /* ldrsb @0x37dd4 (slot
                                             * 0x796fc) */
        const uint8_t *item = s->forge_item_11cc42;
                                            /* ldr [r3] @0x37df0 (slot
                                             * 0x79834 -> 0x11cc42) */

        if (r4 != 1) {                      /* cmp r4,#1; bne
                                             * @0x37dd6-8 */
            forge_get_item_list(s, 0xe);    /* movs r0,#0xe @0x37e36;
                                             * bl 0x643b4 @0x37e38 */
            forge_set_popup_type(s, 0x13);  /* movs r0,#0x13 @0x37e3c;
                                             * bl 0x29e14 @0x37e3e */
            return;                         /* b 0x37ef4 */
        }
        if (forge_can_i_save(s) == 0) {     /* bl 0x34614 @0x37dda;
                                             * cmp r0,#0; beq
                                             * @0x37dde-e0 */
            forge_popup_info(s, (const void *)0x7637a, 0xf03300,
                             r4);
                                            /* KEY_STR_1991: r2 = 0x37e26
                                             * + W@0x37f28 = 0x7637a
                                             * @0x37e22-8; [sp]=-1,
                                             * [sp,4]=r4 @0x37e2a-c;
                                             * bl 0x2b334 @0x37e30 */
            return;                         /* b 0x37ef4 @0x37e34 */
        }
        if (s->g_10e9d0 > 0x7f)             /* ldrb @0x37de6; cmp #0x7f;
                                             * bls @0x37de8-ec */
            return;                         /* b 0x37ef4 */
        if (item && (int8_t)item[0xc] > 0xe) {
                                            /* ldrb [r3,#0xc] @0x37df2;
                                             * sxtb @0x37df4-6; cmp #0xe;
                                             * ble @0x37df8-fa */
            forge_popup_info(s, (const void *)0x76355, 0xf03300,
                             r4);
                                            /* texto coreano: r2 = 0x37e06
                                             * + W@0x37f10 (0x3e54f) =
                                             * 0x76355 @0x37dfc-e2 */
            return;                         /* b 0x37e2e -> 0x37e30 */
        }
        forge_set_popup_type(s, 0x14);      /* movs r0,#0x14 @0x37e0c;
                                             * bl 0x29e14 @0x37e0e */
        s->g_10ea54 = 0x84;                 /* movs r2,#0x84; strh
                                             * @0x37e14-18 (slot
                                             * 0x79734 -> 0x10ea54) */
        s->g_106754 = 0;                    /* via 0x37e1a: slot 0x79838
                                             * -> 0x106754; movs r2,#0;
                                             * strb @0x37dca */
        return;                             /* b 0x37ef4 */
    }
    if (kc == 0x30 || kc == -0x10) {        /* cmp #0x30; beq
                                             * @0x37da0-6 (kc == 0x30) y
                                             * adds r3,#0x10; beq
                                             * @0x37d92-8 (kc == -0x10) */
        forge_enchant_confirm(s);           /* @0x37e44..0x37eec */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c; movs r1,#0;
                                             * bl 0x58a20 @0x37ef0 */
        return;                             /* b 0x37ef4 */
    }
    return;                                 /* b 0x37ef4 @0x37d96/0x37db0 */
}

/* forgeEnchantTouch @ELF 0x37f40 (push {r4-r7,lr}; sub sp,#0x14). */
void shop_forge_enchant_touch(Shop *s)
{
    int tx, ty;
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* *(int*)*(0x79210) @0x37f5e
                                             * -62 (slot 0x79210 ->
                                             * 0x1ec188); sustitucion NULL
                                             * del port */
    int ybase = s->ccp_ybase ? *s->ccp_ybase : 0;
                                            /* *(int*)*(0x79214) @0x37f6a
                                             * -c (slot 0x79214 ->
                                             * 0x1ec184); DOBLE
                                             * indireccion */

    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre
                                             * valido */
    tx = (int)((const uint32_t *)s->touch_1066d0)[0];
                                            /* getTouchEvent bl 0x22e24
                                             * @0x37f44; ldr r0,[r4]
                                             * @0x37f5c */
    ty = (int)((const uint32_t *)s->touch_1066d0)[1];
                                            /* ldr r1,[r4,#4] @0x37f72 */
    if (s->touch_1066d0[0x10] != 0)         /* readyTouchPress bl
                                             * 0x22d60 @0x37f4e; cmp;
                                             * bne @0x37f52-6 */
        return;                             /* b 0x380e8 */

    if (shop_touch_in_box(s, tx, ty, split - 0x62, ybase - 0xe,
                          0xc4, 0x25) != 0) {
                                            /* Rect1 bl 0x22fac
                                             * @0x37f7c; subs r7,r0,#0 */
        forge_get_item_list(s, 0xe);        /* movs r0,#0xe @0x37f84;
                                             * bl 0x643b4 @0x37f86 */
        forge_set_popup_type(s, 0x13);      /* movs r0,#0x13 @0x37f8a;
                                             * bl 0x29e14 @0x37f8c */
        return;                             /* b 0x380e8 */
    }
    if (shop_touch_in_box(s, tx, ty, split + 0x51, ybase - 0x46,
                          0x8c, 0x1e) != 0) {
                                            /* Rect2 bl 0x22fac
                                             * @0x37faa */
        if (forge_can_i_save(s) == 0) {     /* bl 0x34614 @0x37fb2;
                                             * cmp r0,#0; beq
                                             * @0x37fb6-b8 */
            forge_popup_info(s, (const void *)0x7637a, 0xf03300,
                             1);
                                            /* KEY_STR_1991: r2 = 0x38006
                                             * + W@0x3810c = 0x7637a
                                             * @0x37ffc-6; [sp]=-1,
                                             * [sp,4]=1 (movs r3,#1)
                                             * @0x38002-8; r3 = W@0x38110
                                             * = 0xf03300 @0x3800a;
                                             * bl 0x2b334 @0x3800c */
            return;                         /* b 0x380e8 @0x38010 */
        }
        if (s->g_10e9d0 > 0x7f)             /* ldrb @0x37fbe; cmp #0x7f;
                                             * bls @0x37fc0-c4 */
            return;                         /* b 0x380e8 */
        {
            const uint8_t *item = s->forge_item_11cc42;
                                            /* ldr [r3] @0x37fc8 (slot
                                             * 0x79834) */

            if (item && (int8_t)item[0xc] > 0xe) {
                                            /* ldrb [r3,#0xc] @0x37fca;
                                             * sxtb @0x37fcc-e; cmp #0xe;
                                             * ble @0x37fd0-2 */
                forge_popup_info(s, (const void *)0x76387, 0xf03300,
                             1);
                                            /* KEY_STR_1990: r2 = 0x37fe0
                                             * + W@0x38100 = 0x76387
                                             * @0x37fd4-e0 */
                return;                     /* b 0x3800a -> 0x3800c */
            }
        }
        forge_set_popup_type(s, 0x14);      /* movs r0,#0x14 @0x37fe6;
                                             * bl 0x29e14 @0x37fe8 */
        s->g_10ea54 = 0x84;                 /* movs r2,#0x84; strh
                                             * @0x37fee-f2 (slot
                                             * 0x79734) */
        s->g_106754 = 0;                    /* strb r7 (r7 = ret-0 de
                                             * Rect1 = 0) @0x37ff8 (slot
                                             * 0x79838) */
        return;                             /* b 0x380e8 @0x37ffa */
    }
    if (shop_touch_in_box(s, tx, ty,
                          (s->ds_w ? *s->ds_w : 0) - 0x24,
                          ybase - ((s->ds_h ? *s->ds_h : 0) >> 1) + 4,
                          0x1f, 0x1f) == 0) {
                                            /* Rect3 bl 0x22fac
                                             * @0x38030: ldm r4!,{r0,r1}
                                             * lee tx/ty @0x38014;
                                             * bx = *(int*)*(0x791f8)
                                             * - 0x24 (slot 0x791f8 ->
                                             * 0x1ec190); by =
                                             * *(int*)*(0x79214) -
                                             * (*(int*)*(0x79200) >> 1)
                                             * + 4 (0x79200 -> 0x1ec18c;
                                             * asrs #1 @0x38024) */
        return;                             /* b 0x380e8 @0x38036 (sin
                                             * play) */
    }
    forge_enchant_confirm(s);               /* @0x38038..0x380e0 */
    do_play(s, 0x1c, 0);                    /* movs r0,#0x1c; movs r1,#0;
                                             * bl 0x58a20 @0x380e4 */
}

/* ==================== forja: melting (u19) ==================== */

/* forgeMeltingKey @ELF 0x39130 (Ghidra 0x49130; push {r4, lr}).
 * GOT base 0x79eb4: slots 0x79254 -> 0x1066f8 (bkey), 0x79258 ->
 * 0x1066f4 (keycode), 0x796fc -> 0x10ea3d, 0x79760 -> 0x10e9d0,
 * 0x79734 -> 0x10ea54, 0x79838 -> 0x106754. Sin confirm de estado
 * 0x10ea40 y sin canISave/setPopupInfo (a diferencia de enchant). */
void shop_forge_melting_key(Shop *s)
{
    int kc;

    if (*s->bkey_1066f8 == 0)               /* ldrb @0x3913a; beq EXIT
                                             * @0x3913e */
        return;                             /* b 0x391dc */
    kc = *s->keycode_1066f4;                /* ldr [r3] @0x39144 */

    if (kc == -1 || kc == 0x32) {           /* adds r2,#1; beq
                                             * @0x39146-8 (kc == -1) y
                                             * cmp #0x32; beq
                                             * @0x3915c-e (kc == 0x32) */
        s->g_10ea3d = 0;                    /* b 0x391b0: movs r2,#0;
                                             * strb @0x391b4 (slot
                                             * 0x796fc) */
        return;                             /* b 0x391dc @0x391b6 */
    }
    if (kc == -2 || kc == 0x38) {           /* adds r2,#2; beq
                                             * @0x39152-4 (kc == -2) y
                                             * cmp #0x38; beq
                                             * @0x3916c-e (kc == 0x38) */
        if (s->g_10e9d0 > 0x7f)             /* ldrb @0x3917a; cmp
                                             * #0x7f; bhi @0x3917e */
            return;                         /* b 0x391dc */
        s->g_10ea3d = 1;                    /* movs r2,#1 @0x39182;
                                             * strb via 0x391b4
                                             * @0x39184-6 (slot
                                             * 0x796fc) */
        return;                             /* b 0x391dc @0x391b6 */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r2,#5; beq
                                             * @0x3914e-50 (kc == -5) y
                                             * cmp #0x35; beq
                                             * @0x39168-a (kc == 0x35) */
        if ((int8_t)s->g_10ea3d == 1) {     /* ldrb @0x3918c + lsls
                                             * #0x18/asrs #0x18
                                             * @0x3918e-90; cmp #1; bne
                                             * @0x39194 */
            if (s->g_10e9d0 > 0x7f)         /* ldrb @0x3919a; cmp
                                             * #0x7f; bhi @0x3919e */
                return;                     /* b 0x391dc */
            forge_set_popup_type(s, 0x14);  /* movs r0,#0x14 @0x391a0;
                                             * bl 0x29e14 @0x391a2 */
            s->g_10ea54 = 0x8a;             /* movs r2,#0x8a @0x391a8;
                                             * strh @0x391aa-ac (slot
                                             * 0x79734) */
            s->g_106754 = 0;                /* via 0x391b0: slot
                                             * 0x79838; movs r2,#0;
                                             * strb @0x391b4 */
            return;                         /* b 0x391dc @0x391b6 */
        }
        forge_get_item_list(s, 0xd);        /* movs r0,#0xd @0x391b8;
                                             * bl 0x643b4 @0x391ba */
        forge_set_popup_type(s, 0x13);      /* movs r0,#0x13 @0x391be;
                                             * bl 0x29e14 @0x391c0 */
        return;                             /* b 0x391dc @0x391c4 */
    }
    if (kc == 0x30 || kc == -0x10) {        /* cmp #0x30; beq
                                             * @0x39162-6 (kc == 0x30) y
                                             * adds r3,#0x10; bne
                                             * @0x39156-8 (kc ==
                                             * -0x10) */
        set_game_play_status(s, 4);         /* movs r0,#4 @0x391c6;
                                             * bl 0x22850 @0x391c8 */
        forge_change_in_game_menu(s, 2, 1); /* movs r0,#2; movs r1,#1
                                             * @0x391cc-e; bl 0x2cbb0
                                             * @0x391d0 */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c; movs
                                             * r1,#0 @0x391d4-6; bl
                                             * 0x58a20 @0x391d8 */
        return;                             /* b 0x391dc @0x391da */
    }
    return;                                 /* b 0x391dc @0x39158/0x39164 */
}

/* forgeMeltingTouch @ELF 0x391fc (Ghidra 0x491fc; push {r4-r7, lr};
 * sub sp,#0x14). GOT base 0x79eb4: slots 0x79210 -> 0x1ec188
 * (ds_split), 0x79214 -> 0x1ec184 (ccp_ybase), 0x79760 -> 0x10e9d0,
 * 0x79734 -> 0x10ea54, 0x79838 -> 0x106754, 0x791f8 -> 0x1ec190
 * (ds_w), 0x79200 -> 0x1ec18c (ds_h). Sin canISave/setPopupInfo. */
void shop_forge_melting_touch(Shop *s)
{
    int tx, ty;
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* *(int*)*(0x79210)
                                             * @0x3921c-20; sustitucion
                                             * NULL del port */
    int ybase = s->ccp_ybase ? *s->ccp_ybase : 0;
                                            /* *(int*)*(0x79214)
                                             * @0x3921e-22; DOBLE
                                             * indireccion */
    int res1;

    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre
                                             * valido */
    tx = (int)((const uint32_t *)s->touch_1066d0)[0];
                                            /* getTouchEvent bl 0x22e24
                                             * @0x39200; ldr r0,[r4]
                                             * @0x39214 */
    ty = (int)((const uint32_t *)s->touch_1066d0)[1];
                                            /* ldr r1,[r4,#4]
                                             * @0x39216 */
    if (s->touch_1066d0[0x10] != 0)         /* readyTouchPress bl
                                             * 0x22d60 @0x3920a; cmp;
                                             * bne @0x3920e-10 */
        return;                             /* b 0x392c8 */

    res1 = shop_touch_in_box(s, tx, ty, split - 0x6e, ybase - 0xa,
                             0xdc, 0x25);
                                            /* Rect1 bl 0x22fac
                                             * @0x39232: subs r2,#0x6e
                                             * @0x39220; subs r3,#0xa
                                             * @0x39224 (str [sp,#0xc]
                                             * @0x39226); [sp]=0xdc
                                             * @0x39228-a; [sp,4]=0x25
                                             * @0x3922c-e; resultado str
                                             * [sp,#0xc] @0x39236 */
    if (res1 != 0) {                        /* cmp r0,#0; beq
                                             * @0x39238-3a */
        forge_get_item_list(s, 0xd);        /* movs r0,#0xd @0x3923c;
                                             * bl 0x643b4 @0x3923e */
        forge_set_popup_type(s, 0x13);      /* movs r0,#0x13 @0x39242;
                                             * bl 0x29e14 @0x39244 */
        return;                             /* b 0x392c8 @0x39248 */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x44, ybase + 0x46,
                          0x88, 0x15) != 0) {
                                            /* Rect2 bl 0x22fac
                                             * @0x3925e: subs r2,#0x44
                                             * @0x39254; adds r3,#0x46
                                             * @0x39258; [sp]=0x88
                                             * @0x39256; [sp,4]=0x15
                                             * @0x3925a-c */
        if (s->g_10e9d0 > 0x7f)             /* ldrb @0x3926a; cmp
                                             * #0x7f; bhi @0x3926e */
            return;                         /* b 0x392c8 */
        forge_set_popup_type(s, 0x14);      /* movs r0,#0x14 @0x39270;
                                             * bl 0x29e14 @0x39272 */
        s->g_10ea54 = 0x8a;                 /* movs r2,#0x8a @0x39278;
                                             * strh @0x3927a-e (slot
                                             * 0x79734) */
        s->g_106754 = (uint8_t)res1;        /* movs r2,#0xc; ldrb
                                             * r1,[r2,r1] con r1=sp ->
                                             * ldrb [sp,#0xc] = ret
                                             * Rect1 (=0 en este camino)
                                             * @0x39282-4; strb
                                             * @0x39288 (slot 0x79838) */
        return;                             /* b 0x392c8 @0x3928a */
    }
    if (shop_touch_in_box(s, tx, ty,
                          (s->ds_w ? *s->ds_w : 0) - 0x24,
                          ybase - ((s->ds_h ? *s->ds_h : 0) >> 1) + 4,
                          0x1f, 0x1f) == 0) {
                                            /* Rect3 bl 0x22fac
                                             * @0x392aa: ldm
                                             * r4!,{r0,r1} tx/ty
                                             * @0x3928e; bx =
                                             * *(int*)*(0x791f8) - 0x24
                                             * (ldr @0x39294; subs
                                             * @0x39298); by =
                                             * *(int*)*(0x79214) -
                                             * (*(int*)*(0x79200) >> 1)
                                             * + 4 (ldr r4,[r6]
                                             * @0x39290; asrs #1
                                             * @0x3929e; subs @0x392a0;
                                             * adds #4 @0x392a2);
                                             * [sp]=[sp,4]=0x1f
                                             * @0x392a4-a8 */
        return;                             /* beq 0x392c8 @0x392b0
                                             * (sin play) */
    }
    set_game_play_status(s, 4);             /* movs r0,#4 @0x392b2;
                                             * bl 0x22850 @0x392b4 */
    forge_change_in_game_menu(s, 2, 1);     /* movs r0,#2; movs r1,#1
                                             * @0x392b8-a; bl 0x2cbb0
                                             * @0x392bc */
    do_play(s, 0x1c, 0);                    /* movs r0,#0x1c @0x392c0;
                                             * adds r1,r7,#0 @0x392c2
                                             * (r7 = ret-0 de Rect2 = 0
                                             * en este camino); bl
                                             * 0x58a20 @0x392c4 */
}

/* ==================== forja: soketting (u20) ==================== */

/* forgeSokettingKey @ELF 0x38138 (Ghidra 0x48138; push {r4, lr}).
 * GOT base 0x79eb4: slots identicos a melting (0x79254 -> 0x1066f8
 * bkey, 0x79258 -> 0x1066f4 keycode, 0x796fc -> 0x10ea3d, 0x79760 ->
 * 0x10e9d0, 0x79734 -> 0x10ea54, 0x79838 -> 0x106754). Diferencias vs
 * melting: getItemList(0xa), strh 0x83, y kc 0x30/-0x10 SIN
 * setGamePlayStatus (directo changeInGameMenu(2,1) + play). */
void shop_forge_soketting_key(Shop *s)
{
    int kc;

    if (*s->bkey_1066f8 == 0)               /* ldrb @0x38142; beq EXIT
                                             * @0x38146 */
        return;                             /* b 0x381de */
    kc = *s->keycode_1066f4;                /* ldr [r3] @0x3814c */

    if (kc == -1 || kc == 0x32) {           /* adds r2,#1; beq
                                             * @0x3814e-50 (kc == -1) y
                                             * cmp #0x32; beq
                                             * @0x38164-6 (kc == 0x32) */
        s->g_10ea3d = 0;                    /* b 0x381b8: movs r2,#0;
                                             * strb @0x381bc (slot
                                             * 0x796fc) */
        return;                             /* b 0x381de @0x381be */
    }
    if (kc == -2 || kc == 0x38) {           /* adds r2,#2; beq
                                             * @0x3815a-c (kc == -2) y
                                             * cmp #0x38; beq
                                             * @0x38174-6 (kc == 0x38) */
        if (s->g_10e9d0 > 0x7f)             /* ldrb @0x38182; cmp
                                             * #0x7f; bhi @0x38186 */
            return;                         /* b 0x381de */
        s->g_10ea3d = 1;                    /* movs r2,#1 @0x3818a;
                                             * strb via 0x381bc
                                             * @0x3818c-e (slot
                                             * 0x796fc) */
        return;                             /* b 0x381de @0x381be */
    }
    if (kc == -5 || kc == 0x35) {           /* adds r2,#5; beq
                                             * @0x38156-8 (kc == -5) y
                                             * cmp #0x35; beq
                                             * @0x38170-2 (kc == 0x35) */
        if ((int8_t)s->g_10ea3d == 1) {     /* ldrb @0x38194 + lsls
                                             * #0x18/asrs #0x18
                                             * @0x38196-8; cmp #1; bne
                                             * @0x3819c */
            if (s->g_10e9d0 > 0x7f)         /* ldrb @0x381a2; cmp
                                             * #0x7f; bhi @0x381a6 */
                return;                     /* b 0x381de */
            forge_set_popup_type(s, 0x14);  /* movs r0,#0x14 @0x381a8;
                                             * bl 0x29e14 @0x381aa */
            s->g_10ea54 = 0x83;             /* movs r2,#0x83 @0x381b0;
                                             * strh @0x381b2-4 (slot
                                             * 0x79734) */
            s->g_106754 = 0;                /* via 0x381b8: slot
                                             * 0x79838; movs r2,#0;
                                             * strb @0x381bc */
            return;                         /* b 0x381de @0x381be */
        }
        forge_get_item_list(s, 0xa);        /* movs r0,#0xa @0x381c0;
                                             * bl 0x643b4 @0x381c2 */
        forge_set_popup_type(s, 0x13);      /* movs r0,#0x13 @0x381c6;
                                             * bl 0x29e14 @0x381c8 */
        return;                             /* b 0x381de @0x381cc */
    }
    if (kc == 0x30 || kc == -0x10) {        /* cmp #0x30; beq
                                             * @0x3816a-e (kc == 0x30) y
                                             * adds r3,#0x10; bne
                                             * @0x3815e-60 (kc ==
                                             * -0x10) */
        forge_change_in_game_menu(s, 2, 1); /* movs r0,#2; movs r1,#1
                                             * @0x381ce-d0; bl 0x2cbb0
                                             * @0x381d2; SIN
                                             * setGamePlayStatus */
        do_play(s, 0x1c, 0);                /* movs r0,#0x1c; movs
                                             * r1,#0 @0x381d6-8; bl
                                             * 0x58a20 @0x381da */
        return;                             /* b 0x381de @0x381dc */
    }
    return;                                 /* b 0x381de @0x38160/0x3816c */
}

/* forgeSokettingTouch @ELF 0x381fc (Ghidra 0x481fc; push {r4-r7, lr};
 * sub sp,#0x14). GOT base 0x79eb4: slots identicos a melting touch
 * (0x79210 -> 0x1ec188 ds_split, 0x79214 -> 0x1ec184 ccp_ybase,
 * 0x79760 -> 0x10e9d0, 0x79734 -> 0x10ea54, 0x79838 -> 0x106754,
 * 0x791f8 -> 0x1ec190 ds_w, 0x79200 -> 0x1ec18c ds_h). Diferencias vs
 * melting touch: Rect1 y = *ccp_ybase - 0xc, Rect2 x = *ds_split -
 * 0x48 w = 0x91, getItemList(0xa), strh 0x83. */
void shop_forge_soketting_touch(Shop *s)
{
    int tx, ty;
    int split = s->ds_split ? *s->ds_split : 0;
                                            /* *(int*)*(0x79210)
                                             * @0x3821c-20; sustitucion
                                             * NULL del port */
    int ybase = s->ccp_ybase ? *s->ccp_ybase : 0;
                                            /* *(int*)*(0x79214)
                                             * @0x3821e-22; DOBLE
                                             * indireccion */
    int res1;

    if (s->touch_1066d0 == NULL)
        return;                             /* AVISO: slot siempre
                                             * valido */
    tx = (int)((const uint32_t *)s->touch_1066d0)[0];
                                            /* getTouchEvent bl 0x22e24
                                             * @0x38200; ldr r0,[r4]
                                             * @0x38214 */
    ty = (int)((const uint32_t *)s->touch_1066d0)[1];
                                            /* ldr r1,[r4,#4]
                                             * @0x38216 */
    if (s->touch_1066d0[0x10] != 0)         /* readyTouchPress bl
                                             * 0x22d60 @0x3820a; cmp;
                                             * bne @0x3820e-10 */
        return;                             /* b 0x382c8 */

    res1 = shop_touch_in_box(s, tx, ty, split - 0x6e, ybase - 0xc,
                             0xdc, 0x25);
                                            /* Rect1 bl 0x22fac
                                             * @0x38232: subs r2,#0x6e
                                             * @0x38220; subs r3,#0xc
                                             * @0x38224 (str [sp,#0xc]
                                             * @0x38226); [sp]=0xdc
                                             * @0x38228-a; [sp,4]=0x25
                                             * @0x3822c-e; resultado str
                                             * [sp,#0xc] @0x38236 */
    if (res1 != 0) {                        /* cmp r0,#0; beq
                                             * @0x38238-3a */
        forge_get_item_list(s, 0xa);        /* movs r0,#0xa @0x3823c;
                                             * bl 0x643b4 @0x3823e */
        forge_set_popup_type(s, 0x13);      /* movs r0,#0x13 @0x38242;
                                             * bl 0x29e14 @0x38244 */
        return;                             /* b 0x382c8 @0x38248 */
    }
    if (shop_touch_in_box(s, tx, ty, split - 0x48, ybase + 0x46,
                          0x91, 0x15) != 0) {
                                            /* Rect2 bl 0x22fac
                                             * @0x3825e: subs r2,#0x48
                                             * @0x38254; adds r3,#0x46
                                             * @0x38258; [sp]=0x91
                                             * @0x3824e-0x38256; [sp,4]=
                                             * 0x15 @0x3825a-c */
        if (s->g_10e9d0 > 0x7f)             /* ldrb @0x3826a; cmp
                                             * #0x7f; bhi @0x3826e */
            return;                         /* b 0x382c8 */
        forge_set_popup_type(s, 0x14);      /* movs r0,#0x14 @0x38270;
                                             * bl 0x29e14 @0x38272 */
        s->g_10ea54 = 0x83;                 /* movs r2,#0x83 @0x38278;
                                             * strh @0x3827a-e (slot
                                             * 0x79734) */
        s->g_106754 = (uint8_t)res1;        /* movs r2,#0xc; ldrb
                                             * r1,[r2,r1] con r1=sp ->
                                             * ldrb [sp,#0xc] = ret
                                             * Rect1 (=0 en este camino)
                                             * @0x38282-4; strb
                                             * @0x38288 (slot 0x79838) */
        return;                             /* b 0x382c8 @0x3828a */
    }
    if (shop_touch_in_box(s, tx, ty,
                          (s->ds_w ? *s->ds_w : 0) - 0x24,
                          ybase - ((s->ds_h ? *s->ds_h : 0) >> 1) + 4,
                          0x1f, 0x1f) == 0) {
                                            /* Rect3 bl 0x22fac
                                             * @0x382aa: ldm
                                             * r4!,{r0,r1} tx/ty
                                             * @0x3828e; bx =
                                             * *(int*)*(0x791f8) - 0x24
                                             * (ldr @0x38294; subs
                                             * @0x38298); by =
                                             * *(int*)*(0x79214) -
                                             * (*(int*)*(0x79200) >> 1)
                                             * + 4 (ldr r4,[r6]
                                             * @0x38290; asrs #1
                                             * @0x3829e; subs @0x382a0;
                                             * adds #4 @0x382a2);
                                             * [sp]=[sp,4]=0x1f
                                             * @0x382a4-a8 */
        return;                             /* beq 0x382c8 @0x382b0
                                             * (sin play) */
    }
    set_game_play_status(s, 4);             /* movs r0,#4 @0x382b2;
                                             * bl 0x22850 @0x382b4 */
    forge_change_in_game_menu(s, 2, 1);     /* movs r0,#2; movs r1,#1
                                             * @0x382b8-a; bl 0x2cbb0
                                             * @0x382bc */
    do_play(s, 0x1c, 0);                    /* movs r0,#0x1c @0x382c0;
                                             * adds r1,r7,#0 @0x382c2
                                             * (r7 = ret-0 de Rect2 = 0
                                             * en este camino); bl
                                             * 0x58a20 @0x382c4 */
}


/* ====== drawDarkBackground @ELF 0x401b4..0x4023a (u21) =================
 * Ghidra 0x501b4. Helper compartido por drawForgeMelting/Soketting/
 * Inchant. Firma asm (id, x, y, ...): IGNORA sus args (push {r0,r1,r2}
 * solo padding). GOT base r4 = 0x79eb4 (ldr [pc,#0x80] @0x401ba; add
 * r4,pc @0x401be; W@0x4023c = 0x38cf0). Pool 0x4023c..0x40250:
 * 0x792bc (forge_grp), 0x79210 (ds_split), 0x79214 (ccp_ybase),
 * 0x791f8 (ds_w), 0x79200 (ds_h). */
void shop_forge_draw_dark_background(Shop *s)
{
    int img, x, y;

    if (s->is_pad) {                        /* bl 0x7c090 (isPad) @0x401b6;
                                             * subs r5,r0,#0 @0x401bc;
                                             * cmp/beq @0x401c0-2 */
        inv_set_scale(s, 3);                /* movs r0,#3 @0x401c4; bl
                                             * 0x79240 (GRP_SetScale)
                                             * @0x401c6 */
        img = s->forge_grp_792bc ?
            (int)s->forge_grp_792bc[0x31] : 0;
                                            /* ldr r3,[r4,+0x38cf8]
                                             * @0x401ca-cc; adds #0xc4
                                             * @0x401ce; ldr r0,[r3]
                                             * @0x401d0 */
        x = s->ds_split ? (int)*s->ds_split : 0;
                                            /* ldr r3,[r4,+0x38cfc]
                                             * @0x401d2-d4; ldr r1,[r3]
                                             * @0x401d6 */
        y = s->ccp_ybase ? (int)*s->ccp_ybase : 0;
                                            /* ldr r3,[r4,+0x38d00]
                                             * @0x401d8-da; ldr r2,[r3]
                                             * @0x401dc */
        s->gdx_count++;                     /* bl 0x79736 @0x401e8 */
        s->gdx_last[0] = img;
        s->gdx_last[1] = x;
        s->gdx_last[2] = y;
        s->gdx_last[3] = 4;                 /* movs r3,#4 @0x401e6 */
        s->gdx_last[4] = 0;                 /* movs r3,#0; str [sp]
                                             * @0x401de-e0 */
        s->gdx_last[5] = 1;                 /* movs r3,#1; str [sp,4]
                                             * @0x401e2-e4 */
        if (s->grp_draw_image_ex)
            s->grp_draw_image_ex(img, x, y, 4, 0, 1);
                                            /* bl 0x79736 @0x401e8 */
        return;                             /* b 0x4023a @0x401ec */
    }
    if (s->device_type == 2) {              /* bl 0x7c0b0
                                             * (getDeviceType, s8)
                                             * @0x401ee; cmp #2 @0x401f2;
                                             * bne @0x401f4 */
        inv_set_alpha(s, 0x7d);             /* movs r0,#0x7d @0x401f6; bl
                                             * 0x79230 (GRP_SetAlpha)
                                             * @0x401f8 */
        inv_set_color(s, 0);                /* adds r0,r5,#0 (r5 = 0 en
                                             * esta rama) @0x401fc; bl
                                             * 0x79228 @0x401fe */
        inv_fill_box(s, 0, 0,
                     s->ds_w ? (int)*s->ds_w : 0,
                     s->ds_h ? (int)*s->ds_h : 0, 0, 0);
                                            /* adds r0,r5 / adds r1,r5
                                             * @0x40204-6; ldr r2,[r3]
                                             * (ds_w) @0x40208-0a; ldr
                                             * r3,[r3] (ds_h)
                                             * @0x4020c-10; str r5,[sp]/
                                             * [sp,4] @0x40212-4; bl
                                             * 0x69370 @0x40216 */
        return;                             /* b 0x4023a @0x4021a */
    }
    img = s->forge_grp_792bc ?
        (int)s->forge_grp_792bc[0x31] : 0;  /* adds #0xc4 @0x40220; ldr
                                             * r0,[r3] @0x40222 */
    x = s->ds_split ? (int)*s->ds_split : 0;/* ldr r1,[r3] @0x40228 */
    y = s->ccp_ybase ? (int)*s->ccp_ybase : 0;
                                            /* ldr r2,[r3] @0x4022e */
    ds_image_full(s, img, x, y, 4, 1);      /* movs r3,#1; str [sp]
                                             * @0x40230-2; movs r3,#4
                                             * @0x40234; bl 0x6964a
                                             * @0x40236 */
}

/* =================== drawOkPopupBox @0x28580 ==========================
 * ELF 0x28580..0x285d2 (Ghidra 0x38580, u102). push {r4-r7, lr}; sub
 * sp,#0x14. Caja OK compartida, SIN ramas: la llaman 0x285fe,
 * drawBuyMultiItemPopup @0x2884c (bl 0x28580 @0x28886) y
 * drawDeleteMultiItemPopup @0x28ad8 (bl 0x28580 @0x28af8). r4 = W
 * 0x50c7e @0x285d4 + pc 0x28592 = GOT 0x79210 (add r4,pc @0x2858e);
 * ldr r4,[r4] @0x2859a = *(GOT 0x79210) = ptr 0x1ec188 del split;
 * ldr r0,[r4] @0x285a0 = split. */
void shop_draw_ok_popup_box(Shop *s, int x, int y)
{
    int split = s->ds_split ? (int)*s->ds_split : 0;
                                            /* ldr r4,[r4] @0x2859a;
                                             * ldr r0,[r4] @0x285a0 */

    ds_ui_box(s, x, y, 0xf0, 0xb4, 0, 1);   /* movs r2,#0xf0 @0x2858a;
                                             * movs r3,#0xb4 @0x2858c;
                                             * [sp]=0 @0x28592; [sp,4]=1
                                             * @0x28594; bl 0x61670
                                             * @0x28596 */
    ds_ui_width_box(s, split - 0x28, y + 0x93, 0x50, 0, 0x10);
                                            /* ldr r0,[r4] @0x285a0;
                                             * subs r0,#0x28 @0x285aa;
                                             * adds r1,#0x93 @0x285a2;
                                             * movs r2,#0x50 @0x285a6;
                                             * movs r3,#0 @0x285a8;
                                             * [sp]=0x10 @0x285a4; bl
                                             * 0x61964 @0x285ac */
    inv_set_scale(s, 0);                    /* adds r0,r5(0) @0x285b0;
                                             * bl 0x69240 @0x285b2 */
    ds_image_alphabet(s, "OK", split, y + 0x97);
                                            /* str "OK" @0x74d76 (W
                                             * 0x4c7b4 @0x285d8 + add
                                             * r0,pc @0x285be, pc
                                             * 0x285c2) @0x285b6-be;
                                             * adds r2,#0x97 @0x285c0;
                                             * movs r3,#1 @0x285bc; [sp]
                                             * =0 [sp,4]=1 [sp,8]=0
                                             * [sp,0xc]=0 @0x285c2-c8
                                             * (fijos en el helper);
                                             * bl 0x60998 @0x285ca */
}

/* =================== drawDeleteMultiItemPopup @0x28ad8 =================
 * ELF 0x28ad8..0x28c96 (Ghidra 0x38ad8, u101). push {r4-r7, lr}; sub
 * sp,#0x2c. GOT base r6 = 0x79eb4 (ldr [pc,#0x1bc] @0x28ada = W
 * 0x513d0 @0x28c98; add r6,pc @0x28ae0; pc 0x28ae4). Pool
 * 0x28c98..0x28cd0 (slots/colores/strings citados por linea).
 * Companero del deleteMultiItemPopupKey/Touch u100; call-site real
 * handleItemInvenPopup @0x3e4ac (bl 0x28ad8 @0x3e510).
 * Sustitucion documentada (UB evitado, mismo criterio que el norec de
 * u100): rec NULL -> id 0 (el original desreferenciaria rec[0] en
 * 0x28b28 sin comprobacion). */

/* GL_DrawSubImageEX bl 0x69668 (u101): img + 5 args de pila
 * ([sp]=img, [sp,4]=srcx, [sp,8]=srcy, [sp,0xc]=p8, [sp,0x10]=p9,
 * [sp,0x14]=p10). */
static void ds_sub_image_ex(Shop *s, int x, int y, int w, int h,
                            int img, int srcx, int srcy, int p8,
                            int p9, int p10)
{
    s->gsx_count++;
    s->gsx_last[0] = x;
    s->gsx_last[1] = y;
    s->gsx_last[2] = w;
    s->gsx_last[3] = h;
    s->gsx_last[4] = img;
    s->gsx_last[5] = srcx;
    s->gsx_last[6] = srcy;
    s->gsx_last[7] = p8;
    s->gsx_last[8] = p9;
    s->gsx_last[9] = p10;
    if (s->grp_draw_sub_image_ex)
        s->grp_draw_sub_image_ex(x, y, w, h, img, srcx, srcy, p8, p9,
                                 p10);
}

void shop_draw_delete_multi(Shop *s)
{
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* slot 0x792e0 @0x28b1c-4 */
    const int32_t *spt = s->inv_sprtab;     /* slot 0x792dc @0x28b78-80 */
    const char *nbase = (const char *)s->inv_namebase;
                                            /* slot 0x792fc @0x28b30-4 */
    const uint8_t *rec = s->item_ptr ?
        (const uint8_t *)s->item_ptr[0] : NULL;
                                            /* ldr r3,[r0] @0x28b28 */
    int id = rec ? (int16_t)(rec[0] | (rec[1] << 8)) : 0;
                                            /* ldrsh r3,[r3] @0x28b2c
                                             * (rec NULL -> 0, ver
                                             * cabecera) */
    int split = s->ds_split ? (int)*s->ds_split : 0;
                                            /* r7 @0x28ae8 */
    int ybase = s->ccp_ybase ? (int)*s->ccp_ybase : 0;
                                            /* r5 @0x28af0 */
    int img44 = s->forge_grp_792bc ?
        (int)*(const int32_t *)((const char *)s->forge_grp_792bc +
        0x44) : 0;                          /* *(GOT 0x792bc + 0x44)
                                             * @0x28b02-08 */
    int img8c = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x8c) :
        0;                                  /* *(GOT 0x792d4 + 0x8c)
                                             * @0x28b4e-56 */
    int c70 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x70) :
        0;                                  /* ldr r3,[r5,#0x70]
                                             * @0x28c02 */
    int c74 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x74) :
        0;                                  /* ldr r3,[r5,#0x74]
                                             * @0x28c28 */
    int c68 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x68) :
        0;                                  /* ldr r3,[r5,#0x68]
                                             * @0x28c4e */
    int c6c = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x6c) :
        0;                                  /* ldr r3,[r5,#0x6c]
                                             * @0x28c74 */
    int qty = (int16_t)s->g_10ea52;         /* ldrsh @0x28be4 (qty u16
                                             * 0x10ea52, GOT 0x7962c) */
    const char *src = nbase + (ptrdiff_t)id * 0x2d;
                                            /* muls r1,r3,#0x2d
                                             * @0x28b2e; adds r1,r1,r3
                                             * @0x28b34 */
    int spr = db && spt ? spt[(int8_t)db[id * 9 + 8]] : 0;
                                            /* ldrsb +8 @0x28b7e; lsls
                                             * #2 @0x28b82; ldr [r1,r2]
                                             * @0x28b84 */
    int row = db ? 0x12 * (int8_t)db[id * 9 + 3] : 0;
                                            /* ldrsb +3 @0x28b8c; muls
                                             * r2,r3,r2 (0x12) @0x28b92 */

    shop_draw_ok_popup_box(s, split - 0x78, ybase - 0x5a);
                                            /* subs r0,#0x78 @0x28aee;
                                             * subs r1,#0x5a @0x28af4;
                                             * bl 0x28580 @0x28af8
                                             * (u102: llamada 1:1 a la
                                             * funcion real portada) */
    ds_image_full(s, img44, split + 0x5f, ybase - 0x52, 0, 1);
                                            /* adds r1,#0x5f @0x28b04;
                                             * subs r2,#0x52 @0x28b06;
                                             * movs r3,#0 @0x28b0a; str
                                             * r7(1),[sp] @0x28b0c; bl
                                             * 0x6964a @0x28b0e */
    inv_set_color(s, 0xffffff);             /* pool 0x28caa = 0xffffff
                                             * @0x28b12-4 */
    s->inv_name_last = id * 0x2d;           /* offset del strcpy
                                             * (observable del golden,
                                             * mismo campo que u4) */
    if (s->inv_namebuf)
        strcpy(s->inv_namebuf, src);        /* dst = *(GOT 0x7922c);
                                             * blx 0x1ad28 @0x28b36 */
    inv_draw_string(s, split, ybase - 0x53, 1);
                                            /* subs r2,#0x53 @0x28b42;
                                             * bl 0x6c414 @0x28b44 */
    ds_image_full(s, img8c, split, ybase - 0x41, 0, 1);
                                            /* subs r2,#0x41 @0x28b50;
                                             * bl 0x6964a @0x28b5e */
    ds_sub_image_full(s, split, ybase - 0x3c, 0x12, 0x12, spr, row,
                      0, 1, 0);             /* subs r0,#0x3c @0x28b6e;
                                             * movs r2,#0x12 movs
                                             * r3,#0x12 @0x28b8e-9e; [sp]
                                             * =sprtab[...], [sp,4]=row,
                                             * [sp,8]=0, [sp,0xc]=1,
                                             * [sp,0x10]=0; bl 0x69618
                                             * @0x28ba0 */
    inv_set_color(s, 0xffffff);             /* pool 0x28ca8 = 0xffffff
                                             * @0x28ba4-6 */
    ds_str(s, "KEY_STR_1910", split, ybase - 0x19, 1);
                                            /* str @0xb8b5c (GOT
                                             * 0x79644) @0x28bb0-2; subs
                                             * r2,#0x19 @0x28bb0; bl
                                             * 0x6c414 @0x28bb6 */
    inv_set_color(s, 0);                    /* movs r0,#0 @0x28bba */
    inv_fill_box(s, split, ybase, 0x32, 0xe, 1, 2);
                                            /* movs r2,#0x32 @0x28bc8;
                                             * movs r3,#0xe @0x28bca;
                                             * [sp]=1 [sp,4]=2
                                             * @0x28bc0-6; bl 0x69370
                                             * @0x28bce */
    inv_set_color(s, 0xffffff);             /* pool 0x28ca8 @0x28bd2-4 */
    if (s->inv_namebuf)
        sprintf(s->inv_namebuf, "%d", qty);/* fmt "%d" @0x74e30
                                             * (W 0x4c24e @0x28cce + pc
                                             * 0x28be2); ldrsh qty
                                             * @0x28be4; blx 0x1ad34
                                             * @0x28be8 */
    inv_draw_string(s, split, ybase + 6, 4);
                                            /* adds r2,#6 @0x28bf2;
                                             * movs r3,#4 @0x28bf6; bl
                                             * 0x6c414 @0x28bf8 */
    inv_set_scale(s, -7);                   /* rsbs r6,r6 @0x28bee; bl
                                             * 0x69240 @0x28bfe */
    ds_sub_image_ex(s, split - 0x32, ybase, 0x23, 0x2e, c70, 0, 0, 1,
                    7, 1);                  /* subs r0,#0x32 @0x28c18;
                                             * movs r2,#0x23 @0x28c14;
                                             * movs r3,#0x2e @0x28c16;
                                             * bl 0x69668 @0x28c1e */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x28c24 */
    ds_sub_image_ex(s, split + 0x32, ybase, 0x23, 0x2e, c74, 0, 0, 1,
                    7, 1);                  /* adds r0,#0x32 @0x28c3e;
                                             * bl 0x69668 @0x28c44 */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x28c4a */
    ds_sub_image_ex(s, split, ybase - 0xc, 0x2e, 0x23, c68, 0, 0, 1,
                    7, 1);                  /* subs r1,#0xc @0x28c5a;
                                             * movs r2,#0x2e @0x28c62;
                                             * movs r3,#0x23 @0x28c64;
                                             * bl 0x69668 @0x28c6a */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x28c70 */
    ds_sub_image_ex(s, split, ybase + 0xe, 0x2e, 0x23, c6c, 0, 0, 1,
                    7, 1);                  /* adds r1,#0xe @0x28c86;
                                             * movs r2,#0x2e @0x28c88;
                                             * movs r3,#0x23 @0x28c8a;
                                             * bl 0x69668 @0x28c90 */
}

/* =================== drawSellMultiItemPopup @0x285dc ==================
 * ELF 0x285dc..0x28800 (Ghidra 0x385dc, u103). push {r4-r7, lr}; sub
 * sp,#0x34. GOT base r6 = 0x79eb4 (ldr [pc,#0x224] @0x285de = W
 * 0x518cc @0x28804; add r6,pc @0x285e4; pc 0x285e8). Pool
 * 0x28804..0x28848 (slots/colores/strings citados por linea).
 * Companero del sellMultiItemPopupKey/Touch u98; call-site real
 * handleShopPopup @0x37b5c (bl 0x285dc @0x37b94).
 * Diferencias vs drawDeleteMultiItemPopup (u101): DrawImage 0x8c en
 * ybase-0x3e (subs #0x3e @0x28656, args 0/1 @0x2865e-62); string
 * KEY_STR_199 @0xb83dc (GOT 0x79628, addend REL) @0x286b2-b8; y cola
 * de precio: SetColor 0x1a1c2f (literal @0x2883c) @0x287a0, FillBox
 * 0x8c en ybase+0x1a @0x287a6-b8, SetColor 0xa8bbf8 (literal
 * @0x28840) @0x287bc, GL_DrawString("%s: %d" @0x75b1f, split-0x3c,
 * ybase+0x1a, 0) @0x287c2-ce, SetColor 0xf8d60b (literal @0x28848)
 * @0x287d2, getItemSellPrice(rec) bl 0x63b4c @0x287dc, sprintf "%d"
 * con price*qty blx 0x1ad34 @0x287ec y GL_DrawString(namebuf,
 * split+0x3c, ybase+0x1a, 2) @0x287f0-fa.
 * Sustitucion documentada (mismo criterio norec de u100/u101): rec
 * NULL -> id 0 y precio 0 (el original desreferenciaria rec en
 * 0x2862e sin comprobacion). */
void shop_draw_sell_multi(Shop *s)
{
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* slot 0x792e0 @0x2867a-c */
    const int32_t *spt = s->inv_sprtab;     /* slot 0x792dc @0x28676-8 */
    const char *nbase = (const char *)s->inv_namebase;
                                            /* slot 0x792fc @0x28636-a */
    const uint8_t *rec = s->item_ptr ?
        (const uint8_t *)s->item_ptr[0] : NULL;
                                            /* ldr r3,[r3] @0x2862e */
    int id = rec ? (int16_t)(rec[0] | (rec[1] << 8)) : 0;
                                            /* ldrsh r3,[r3,r2] @0x28632
                                             * (rec NULL -> 0, ver
                                             * cabecera) */
    int split = s->ds_split ? (int)*s->ds_split : 0;
                                            /* **GOT 0x79210 @0x285e6-c */
    int ybase = s->ccp_ybase ? (int)*s->ccp_ybase : 0;
                                            /* **GOT 0x79214 @0x285f0-6 */
    int img44 = s->forge_grp_792bc ?
        (int)*(const int32_t *)((const char *)s->forge_grp_792bc +
        0x44) : 0;                          /* *(GOT 0x792bc + 0x44)
                                             * @0x28608-e */
    int img8c = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x8c) :
        0;                                  /* *(GOT 0x792d4 + 0x8c)
                                             * @0x2865a-c */
    int c70 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x70) :
        0;                                  /* ldr r3,[r5,#0x70]
                                             * @0x2870e */
    int c74 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x74) :
        0;                                  /* ldr r3,[r5,#0x74]
                                             * @0x28734 */
    int c68 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x68) :
        0;                                  /* ldr r3,[r5,#0x68]
                                             * @0x2875a */
    int c6c = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x6c) :
        0;                                  /* ldr r3,[r5,#0x6c]
                                             * @0x28780 */
    int qty = (int16_t)s->g_10ea52;         /* ldrsh @0x286f2 (qty u16
                                             * 0x10ea52, GOT 0x7962c) */
    const char *src = nbase + (ptrdiff_t)id * 0x2d;
                                            /* muls r1,r3,r1(0x2d)
                                             * @0x28634; adds r1,r1,r3
                                             * @0x2863a */
    int spr = db && spt ? spt[(int8_t)db[id * 9 + 8]] : 0;
                                            /* ldrsb +8 @0x28686; lsls
                                             * #2 @0x28688; ldr [r2,r1]
                                             * @0x2868a */
    int row = db ? 0x12 * (int8_t)db[id * 9 + 3] : 0;
                                            /* ldrsb +3 @0x28692; muls
                                             * r2,r3,r2 (0x12) @0x28698 */
    int price;

    shop_draw_ok_popup_box(s, split - 0x78, ybase - 0x5a);
                                            /* subs r0,#0x78 @0x285f4;
                                             * subs r1,#0x5a @0x285fa;
                                             * bl 0x28580 @0x285fe (u102:
                                             * llamada 1:1 a la funcion
                                             * real portada) */
    ds_image_full(s, img44, split + 0x5f, ybase - 0x52, 0, 1);
                                            /* adds r1,#0x5f @0x2860a;
                                             * subs r2,#0x52 @0x2860c;
                                             * movs r3,#0 @0x28610; str
                                             * r7(1),[sp] @0x28612; bl
                                             * 0x6964a @0x28614 */
    inv_set_color(s, 0xffffff);             /* literal @0x28814
                                             * @0x28618-a */
    s->inv_name_last = id * 0x2d;           /* offset del strcpy
                                             * (observable del golden,
                                             * mismo campo que u4/u101) */
    if (s->inv_namebuf)
        strcpy(s->inv_namebuf, src);        /* dst = *(GOT 0x7922c);
                                             * blx 0x1ad28 @0x2863c */
    inv_draw_string(s, split, ybase - 0x53, 1);
                                            /* subs r2,#0x53 @0x28648;
                                             * bl 0x6c414 @0x2864a */
    ds_image_full(s, img8c, split, ybase - 0x3e, 0, 1);
                                            /* subs r2,#0x3e @0x28656;
                                             * movs r3,#0 @0x2865e; str
                                             * r3,[sp] @0x28660; adds
                                             * r3,r7(1) @0x28662; bl
                                             * 0x6964a @0x28664 */
    ds_sub_image_full(s, split, ybase - 0x3c, 0x12, 0x12, spr, row,
                      0, 1, 0);             /* subs r2,#0x3c @0x28672;
                                             * movs r2,#0x12 movs
                                             * r3,#0x12 @0x28694-a4; [sp]
                                             * =sprtab[...], [sp,4]=row,
                                             * [sp,8]=0, [sp,0xc]=1,
                                             * [sp,0x10]=0; bl 0x69618
                                             * @0x286a6 */
    inv_set_color(s, 0xffffff);             /* literal @0x28814
                                             * @0x286aa-c */
    ds_str(s, "KEY_STR_199", split, ybase - 0x19, 1);
                                            /* str @0xb83dc (GOT
                                             * 0x79628) @0x286b2-b8; subs
                                             * r2,#0x19 @0x286b6; bl
                                             * 0x6c414 @0x286bc */
    inv_set_color(s, 0);                    /* movs r0,#0 @0x286c0 */
    inv_fill_box(s, split, ybase, 0x32, 0xe, 1, 2);
                                            /* movs r2,#0x32 @0x286ce;
                                             * movs r3,#0xe @0x286d0;
                                             * [sp]=1 [sp,4]=2
                                             * @0x286c6-d2; bl 0x69370
                                             * @0x286d4 */
    inv_set_color(s, 0xffffff);             /* literal @0x28814
                                             * @0x286d8-da */
    if (s->inv_namebuf)
        sprintf(s->inv_namebuf, "%d", qty);/* fmt "%d" @0x74e30 (W
                                             * 0x4c748 @0x28834 + pc
                                             * 0x286e8); ldrsh qty
                                             * @0x286f2; blx 0x1ad34
                                             * @0x286f4 */
    inv_draw_string(s, split, ybase + 6, 4);
                                            /* adds r2,#6 @0x286fe;
                                             * movs r3,#4 @0x28702; bl
                                             * 0x6c414 @0x28704 */
    inv_set_scale(s, -7);                   /* rsbs r6,r6 @0x286fa; bl
                                             * 0x69240 @0x2870a */
    ds_sub_image_ex(s, split - 0x32, ybase, 0x23, 0x2e, c70, 0, 0, 1,
                    7, 1);                  /* subs r0,#0x32 @0x28724;
                                             * movs r2,#0x23 @0x28720;
                                             * movs r3,#0x2e @0x28722;
                                             * bl 0x69668 @0x2872a */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x28730 */
    ds_sub_image_ex(s, split + 0x32, ybase, 0x23, 0x2e, c74, 0, 0, 1,
                    7, 1);                  /* adds r0,#0x32 @0x2874a;
                                             * bl 0x69668 @0x28750 */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x28756 */
    ds_sub_image_ex(s, split, ybase - 0xc, 0x2e, 0x23, c68, 0, 0, 1,
                    7, 1);                  /* subs r1,#0xc @0x28766;
                                             * movs r2,#0x2e @0x2876e;
                                             * movs r3,#0x23 @0x28770;
                                             * bl 0x69668 @0x28776 */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x2877c */
    ds_sub_image_ex(s, split, ybase + 0xe, 0x2e, 0x23, c6c, 0, 0, 1,
                    7, 1);                  /* adds r1,#0xe @0x2878c;
                                             * bl 0x69668 @0x2879c */
    inv_set_color(s, 0x1a1c2f);             /* literal @0x2883c
                                             * @0x287a0-a2 */
    inv_fill_box(s, split, ybase + 0x1a, 0x8c, 0xe, 1, 2);
                                            /* adds r5,#0x1a @0x287ac;
                                             * movs r2,#0x8c @0x287b4;
                                             * movs r3,#0xe @0x287b2;
                                             * bl 0x69370 @0x287b8 */
    inv_set_color(s, 0xa8bbf8);             /* literal @0x28840
                                             * @0x287bc-be */
    ds_str(s, "%s: %d", split - 0x3c, ybase + 0x1a, 0);
                                            /* str "%s: %d" @0x75b1f (W
                                             * 0x4d44f @0x28844 + add
                                             * r0,pc @0x287cc, pc
                                             * 0x287d0); subs r1,#0x3c
                                             * @0x287c8; movs r3,#0
                                             * @0x287ca; bl 0x6c414
                                             * @0x287ce */
    inv_set_color(s, 0xf8d60b);             /* literal @0x28848
                                             * @0x287d2-d4 */
    price = rec ? popup_get_sell_price(s, rec) : 0;
                                            /* ldr r0,[r3] @0x287da; bl
                                             * 0x63b4c @0x287dc (rec NULL
                                             * -> 0, ver cabecera) */
    if (s->inv_namebuf)
        sprintf(s->inv_namebuf, "%d", price * qty);
                                            /* muls r2,r0,r2 @0x287e8;
                                             * blx 0x1ad34 @0x287ec */
    inv_draw_string(s, split + 0x3c, ybase + 0x1a, 2);
                                            /* adds r1,#0x3c @0x287f6;
                                             * movs r3,#2 @0x287f8; bl
                                             * 0x6c414 @0x287fa */
}

/* ====== removeShopItem @ELF 0x62840..0x62917 (u105) ====================
 * Ghidra 0x72840. push {r0, r1, r2, r4-r7, lr} (r0/r1 = args salvados en
 * [sp]/[sp,#4]; el loop los reutiliza como contador i y offset base).
 * GOT base r4 = 0x79eb4 (W 0x17668 @0x62918 + add r4,pc @0x62848, pc
 * 0x6284c). Pool 0x62918..0x6292c. kind = (s8)*(u8*)*(GOT 0x79554) ->
 * 0x11c918 @0x6284a-c (mismo selector tab2 de shopKey/shopTouch);
 * ==3 -> records A = *(int*)*(GOT 0x79754) -> 0x11d9f0 (g_11d9f0, base
 * sel==3) y count = *(u8*)*(GOT 0x79750) -> 0x11d9ef (g_11d9ef, bound
 * sel==3) @0x62896-a8; ==4 -> A = *(int*)*(GOT 0x7975c) -> 0x11ccae
 * (g_11ccae) y count = *(u8*)*(GOT 0x79758) -> 0x11ccad (g_11ccad)
 * @0x628f2-0x62904; otro -> pop SIN tocar estado y r0 = idx (r1 = arg2
 * original, pop @0x62916).
 * Loop (identico en ambas ramas, solo cambian A/count): for (i = 0;
 * (s8)(u8)(idx + i) < (s8)count; i++, r6 += 0x6a) @0x628a4-b4 /
 * @0x62900-10:
 *   dst = A + idx*0x6a + i*0x6a (@0x62860-2: r2 = [sp](i) + r7(idx);
 *   r3 = A + [sp,#4](idx*0x6a); + r6).
 *   si (idx + i) < (s8)count - 1 (@0x62866-8 / @0x628c2-4, r0 =
 *   (s8)count - 1 @0x6285e): memcpy(dst, dst + 0x6a, 0x6a) blx
 *   0x1ad04 @0x62882 / @0x628de (desplaza el record siguiente).
 *   si no: *(u16*)dst = 0xffff (strh r2(=-1),[r3,r6] @0x62872 /
 *   @0x628ce: limpia el id del ultimo record).
 * Tail: count = (u8)(count - 1) (subs r1,#1; strb r1,[r2] @0x62912-4).
 * Retorno (pop {r0,...,pc}): r0 = i final (contador de iteraciones),
 * r1 = idx*0x6a; el caller handleShopPopup @0x37c7c (via bl 0x62840)
 * lo ignora. Sustitucion documentada: A == NULL (base 0) -> retorno
 * sin tocar records (el original desreferenciaria 0 en el primer
 * memcpy/strh). */
int shop_remove_shop_item(Shop *s, int idx)
{
    uint8_t *cnt;
    uint8_t *recs;
    int i;
    int iters;

    if ((int8_t)s->g_11c918 == 3) {         /* ldrb + (s8) + cmp #3
                                             * @0x6284c-54 */
        cnt = &s->g_11d9ef;                 /* *(GOT 0x79750) -> 0x11d9ef
                                             * @0x628a4-a6 */
        recs = (uint8_t *)s->g_11d9f0;      /* *(GOT 0x79754) -> 0x11d9f0
                                             * @0x62862-4 */
    } else if ((int8_t)s->g_11c918 == 4) {  /* cmp (s8)kind,#4
                                             * @0x62856-8 */
        cnt = &s->g_11ccad;                 /* *(GOT 0x79758) -> 0x11ccad
                                             * @0x62900-2 */
        recs = (uint8_t *)s->g_11ccae;      /* *(GOT 0x7975c) -> 0x11ccae
                                             * @0x628be-c0 */
    } else {
        return 0;                           /* b 0x62916 @0x62858: pop sin
                                             * tocar (r0 = idx original;
                                             * el port devuelve 0, el
                                             * caller ignora el retorno) */
    }
    if (recs == NULL)
        return 0;                           /* sustitucion NULL del port */
    iters = 0;
    for (i = 0; (int8_t)(uint8_t)(idx + i) < (int8_t)*cnt; i++) {
                                            /* lsls/asrs r5 (u8 wrap)
                                             * @0x628a8-aa; ldrb count
                                             * @0x628ac; (s8) ambos
                                             * @0x628ae-b2; blt
                                             * @0x628b4 */
        uint8_t *dst = recs + (intptr_t)idx * 0x6a + (intptr_t)i * 0x6a;
                                            /* r3 = A + idx*0x6a
                                             * @0x62862-6a; + r6 (i*0x6a)
                                             * @0x6287a */
        if (idx + i < (int8_t)*cnt - 1)     /* subs r0,#1 @0x6285e; cmp
                                             * r2,r0; blt @0x62866-8 */
            memcpy(dst, dst + 0x6a, 0x6a);  /* adds r1,#0x6a @0x6287e;
                                             * movs r2,#0x6a @0x62880; blx
                                             * 0x1ad04 @0x62882 */
        else
            *(uint16_t *)dst = 0xffff;      /* movs r2,#1; rsbs r2
                                             * @0x6286e-70; strh r2,[r3,r6]
                                             * @0x62872 */
        iters++;                            /* str [sp] (i) @0x62890 */
    }
    *cnt = (uint8_t)(*cnt - 1);             /* subs r1,#1; strb r1,[r2]
                                             * @0x62912-4 */
    return iters;                           /* r0 = [sp] final (pop
                                             * @0x62916); r1 = idx*0x6a */
}

/* ====== moveItemShopToInven @ELF 0x654dc..0x65608 (u106) =============
 * Ghidra 0x754dc. push {r4-r7, lr}; sub sp,#0x1c. GOT base r4 = 0x79eb4
 * (W 0xfffff5f8 @0x6560c + add r4,pc @0x654e4, pc 0x654e8). Pool
 * 0x6560c..0x65640. Ver shop.h para el mapa completo de slots. */
int shop_move_item_shop_to_inven(Shop *s, int idx)
{
    const uint8_t *tab = NULL;
    unsigned char *rec;
    unsigned char *base;
    const unsigned char *maxp;
    unsigned char *curp;
    int id, sub, t, e;

    if ((int8_t)s->g_11c918 == 3) {         /* ldrb *(u8*)0x11c918 + (s8)
                                             * + cmp #3 @0x654ea-f8 */
        tab = (const uint8_t *)s->g_11d9f0; /* *(GOT 0x79754) @0x654fe-500
                                             * (ldr [r4,r2] @0x6550e) */
    } else if ((int8_t)s->g_11c918 == 4) {  /* cmp (s8)kind,#4
                                             * @0x65502-4 */
        tab = (const uint8_t *)s->g_11ccae; /* *(GOT 0x7975c) @0x6550a-c */
    }
    if ((int8_t)s->g_11c918 == 3 ||
        (int8_t)s->g_11c918 == 4) {         /* str r3,[r5] @0x65512 solo en
                                             * las ramas 3/4 @0x654f8-504 */
        if (tab == NULL)
            return 0;                       /* sustitucion NULL del port */
        s->g_10ea58 = (intptr_t)idx * 0x6a +
                      (intptr_t)tab;        /* muls r3,r0,#0x6a + ldr [r4]
                                             * + adds @0x654fa-65510 */
    }
    rec = (unsigned char *)(intptr_t)s->g_10ea58;
                                            /* ldr r3,[r5] @0x65514
                                             * (0x10ea58 = &g_10ea58) */
    if (rec == NULL)
        return 0;                           /* sustitucion NULL del port */
    id = (int16_t)(rec[0] | (rec[1] << 8)); /* ldrsh r2,[r3,r1] r1=0
                                             * @0x65516-18 */
    sub = (uint16_t)(rec[2] | (rec[3] << 8));   /* ldrh r7,[r3,#2]
                                                 * @0x6551a */
    t = inven_get_item_inven_type(id);      /* bl 0x62930 @0x65520
                                             * (getItemInvenType) */
    if (t == 0) {                           /* cmp #1/2/0 @0x65526-30 */
        maxp = &inven_main_max_size;        /* **(GOT 0x792f8 -> 0x123b48)
                                             * @0x65532-38 */
        curp = &inven_main_cur_size;        /* **(GOT 0x792e4 -> 0x123b49)
                                             * @0x6553a-40 */
        base = (unsigned char *)inven_main; /* *(GOT 0x792e8 -> 0x123b4a)
                                             * @0x65542-44 */
    } else if (t == 1) {                    /* @0x65546-58 */
        maxp = &inven_stuff_max_size;       /* **(GOT 0x794a8 -> 0x122e06) */
        curp = &inven_stuff_cur_size;       /* **(GOT 0x794ac -> 0x122e07) */
        base = (unsigned char *)inven_stuff;    /* *(GOT 0x7961c ->
                                                 * 0x122e08) */
    } else if (t == 2) {                    /* @0x6555a-68 */
        maxp = &inven_card_max_size;        /* **(GOT 0x79310 -> 0x120644) */
        curp = &inven_card_cur_size;        /* **(GOT 0x794b0 -> 0x120645) */
        base = (unsigned char *)inven_card; /* *(GOT 0x79314 -> 0x120646) */
    } else {
        return 0;                           /* bne 0x655fe: movs r7,#0 */
    }
    if (inven_check_full(id, (int16_t)sub) != 2)
        return 0;                           /* bl 0x65074 @0x65576; cmp #2
                                             * bne 0x65604 con r7=0
                                             * @0x6557a-c */
    e = inven_find_empty(base, (int8_t)*maxp);
                                            /* bl 0x627ae @0x65588
                                             * (searchEmptyIdx; r1 = (s8)
                                             * start @0x65584-6) */
    if (e < 0)
        return 0;                           /* cmp r0,r7(0); blt 0x65604
                                             * @0x6558c-e */
    item_set(base + (intptr_t)e * 0x6a, id, /* muls r0,r7(0x6a) @0x65590-2;
                                             * adds r0,r3 @0x6559a */
             (int8_t)rec[0x12]);            /* ldrsb r2,[r3,#0x12]
                                             * @0x6559c-a0; bl 0x64230
                                             * @0x655a2 (setItem) */
    if ((int8_t)s->g_11c918 == 3)           /* relee kind @0x655a6-ae;
                                             * cmp #3 bne 0x655bc */
        memcpy(base + (intptr_t)e * 0x6a,
               (const uint8_t *)s->g_11d9f0 + (intptr_t)idx * 0x6a,
               0x6a);                       /* muls r1,idx*0x6a @0x655b8;
                                             * adds r1,r3 @0x655ce; movs
                                             * r2,#0x6a; blx 0x1ad04
                                             * @0x655d0 */
    else if ((int8_t)s->g_11c918 == 4)      /* cmp #4 bne 0x655d4
                                             * @0x655bc-be */
        memcpy(base + (intptr_t)e * 0x6a,
               (const uint8_t *)s->g_11ccae + (intptr_t)idx * 0x6a,
               0x6a);                       /* @0x655c0-c6 + blx 0x1ad04 */
    if (t == 0)                             /* switch (r6 = t)
                                             * @0x655dc-e6 */
        *curp = (uint8_t)(*curp + 1);       /* local_24+1 (adds/lsls/lsrs
                                             * #0x18 @0x655d4-da); strb
                                             * [r2] con **(GOT 0x792e4)
                                             * @0x655e8-f2 */
    else if (t == 1)                        /* ==2 beq 0x655f6 (r6=1 via
                                             * adds r7,r6 @0x655ee) */
        *curp = (uint8_t)(*curp + 1);       /* **(GOT 0x794ac -> 0x122e07)
                                             * @0x655ec-f2 */
    else if (t == 2)                        /* ==0 bne 0x65602 */
        *curp = (uint8_t)(*curp + 1);       /* **(GOT 0x794b0 -> 0x120645)
                                             * @0x655f6-fa */
    return 1;                               /* movs r7,#1 @0x65602 */
}

/* ====== drawBuyMultiItemPopup @ELF 0x2884c..0x28a82 (u104) =============
 * Ghidra 0x3884c. push {r4-r7, lr}; sub sp,#0x34; SIN ramas (secuencia
 * recta). GOT base r5 = 0x79eb4 (W 0x5165c @0x28a84 + add r5,pc
 * @0x28854, pc 0x28858). Pool 0x28a84..0x28ad4. Companion de
 * drawSellMultiItemPopup (u103) y drawDeleteMultiItemPopup (u101), con
 * 4 DIFERENCIAS:
 *  1) SYNC + fuente del id: *(int*)0x11c944 = *(int*)0x11c938
 *     @0x28874-76 (r2 = *(GOT 0x79630), r3 = *(GOT 0x79634); mismo sync
 *     del helper buy_multi_cap de u99); id = (s16)*(u16*)(ids +
 *     2*(s8)*(u8*)0x10ea4f) @0x2887a-aa (ldrh r6,[r2,r3] @0x28884;
 *     sign-extend lsls/asrs #0x10 @0x288a6-aa; GOT 0x79638 ->
 *     0x10ea4f), con ids = *(int*)0x11c938; en la venta el id salia de
 *     rec = *(0x10ea58) (ldrsh @0x28632).
 *  2) GRP_DrawImage(*(assets+0x8c), split, ybase-0x41, 0, 1) @0x288e6
 *     (subs #0x41 @0x288d8: como u101 delete, NO como la venta -0x3e
 *     @0x28656).
 *  3) Mensaje "KEY_STR_197" @0xb841c (GOT 0x7963c, addend REL;
 *     obj.STR_BUY_ITEM_HOW_MANY, docs/pseudocode_pdc.txt:45667) en vez
 *     de "KEY_STR_199" @0xb83dc.
 *  4) COLA DE PRECIO: etiqueta "Price" @0x75c1f (W 0x4d1cf @0x28acc +
 *     pc 0x28a50) via GL_DrawString @0x28a4e (en la venta "%s: %d"
 *     @0x75b1f); precio = price_table[id] (r2 = *(GOT 0x79640) ->
 *     0xed414 @0x28a5c; lsls r1 = id<<2 @0x28a60; ldr r2,[r1,r2]
 *     @0x28a62: MISMO patron que buy_multi_cap u99) en vez de
 *     getItemSellPrice(rec) bl 0x63b4c; total = price * (s16)qty (muls
 *     @0x28a6c, qty = ldrsh *(u16*)0x10ea52 @0x28a66).
 * Resto 1:1 con la venta (u103): drawOkPopupBox(split-0x78, ybase-0x5a)
 * bl 0x28580 @0x28886; DrawImage(grp+0x44, split+0x5f, ybase-0x52, 0,
 * 1) bl 0x6964a @0x2889c; SetColor(0xffffff) @0x288a2; strcpy(namebuf,
 * namebase + id*0x2d) blx 0x1ad28 @0x288be; DrawString(namebuf, split,
 * ybase-0x53, 1) bl 0x6c414 @0x288cc; DrawSubImage(split, ybase-0x3c,
 * 0x12, 0x12, sprtab[(s8)db[id*9+8]], 0x12*(s8)db[id*9+3], 0, 1, 0) bl
 * 0x69618 @0x28922; SetColor(0xffffff) @0x28928; DrawString(KEY_STR_197,
 * split, ybase-0x19, 1) @0x28938; SetColor(0) @0x2893e; FillBox(split,
 * ybase, 0x32, 0xe, 1, 2) bl 0x69370 @0x28950; SetColor(0xffffff)
 * @0x28956; sprintf(namebuf, "%d" @0x74e30 (W 0x4c4ce @0x28abc + pc
 * 0x28962), (s16)qty 0x10ea52 GOT 0x7962c) blx 0x1ad34 @0x2896e;
 * DrawString(namebuf, split, ybase+6, 4) @0x2897c; 4x SetScale(-7) +
 * DrawSubImageEX bl 0x69668 @0x289a4/cc/f4/0x28a1c (assets +0x70/+0x74/
 * +0x68/+0x6c, misma geometria que u101/u103); cola: SetColor(0x1a1c2f
 * literal @0x28ac4) @0x28a22, FillBox(split, ybase+0x1a, 0x8c, 0xe, 1,
 * 2) bl 0x69370 @0x28a38, SetColor(0xa8bbf8 literal @0x28ac8) @0x28a3e,
 * SetColor(0xf8d60b literal @0x28ad0) @0x28a54, sprintf(total) blx
 * 0x1ad34 @0x28a6e y DrawString(namebuf, split+0x3c, ybase+0x1a, 2)
 * @0x28a7c.
 * Sustituciones documentadas (mismo criterio u99/u100/u101/u103): ids
 * NULL -> id 0 (el original desreferenciaria 0x11c938 @0x28884);
 * price_table NULL o id < 0 -> precio 0 (como buy_multi_cap u99
 * @0x2c0b8). ids negativos indexarian namebase-0x2d (OOB del original):
 * el CLI solo ejercita id >= 0. */
void shop_draw_buy_multi(Shop *s)
{
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* slot 0x792e0 @0x288f2-4 */
    const int32_t *spt = s->inv_sprtab;     /* slot 0x792dc @0x288ec-f0 */
    const char *nbase = (const char *)s->inv_namebase;
                                            /* slot 0x792fc @0x288b6-ba */
    const int16_t *ids = (const int16_t *)s->g_11c938;
                                            /* ldr r3,[r3] @0x28874 */
    int id;
    int split = s->ds_split ? (int)*s->ds_split : 0;
                                            /* **GOT 0x79210 @0x28856-c */
    int ybase = s->ccp_ybase ? (int)*s->ccp_ybase : 0;
                                            /* **GOT 0x79214 @0x28862-6 */
    int img44 = s->forge_grp_792bc ?
        (int)*(const int32_t *)((const char *)s->forge_grp_792bc +
        0x44) : 0;                          /* *(GOT 0x792bc + 0x44)
                                             * @0x28890-6 */
    int img8c = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x8c) :
        0;                                  /* *(GOT 0x792d4 + 0x8c)
                                             * @0x288d6-de */
    int c70 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x70) :
        0;                                  /* ldr r3,[r6,#0x70]
                                             * @0x28988 */
    int c74 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x74) :
        0;                                  /* ldr r3,[r6,#0x74]
                                             * @0x289b0 */
    int c68 = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x68) :
        0;                                  /* ldr r3,[r6,#0x68]
                                             * @0x289d8 */
    int c6c = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x6c) :
        0;                                  /* ldr r3,[r6,#0x6c]
                                             * @0x28a00 */
    int qty = (int16_t)s->g_10ea52;         /* ldrsh @0x2896c (qty u16
                                             * 0x10ea52, GOT 0x7962c;
                                             * releido @0x28a66) */
    int price;

    s->g_11c944 = s->g_11c938;              /* str r3,[r2] @0x28876 (sync
                                             * de u99) */
    id = ids ? ids[(int8_t)s->g_10ea4f] : 0;
                                            /* ldrb @0x2887c + (s8)
                                             * @0x2887e-80; lsls #1
                                             * @0x28882; ldrh r6,[r2,r3]
                                             * @0x28884; (s16)
                                             * @0x288a6-aa; ids NULL -> 0
                                             * (ver cabecera) */
    shop_draw_ok_popup_box(s, split - 0x78, ybase - 0x5a);
                                            /* subs r0,#0x78 @0x28864;
                                             * subs r1,#0x5a @0x28870; bl
                                             * 0x28580 @0x28886 (u102) */
    ds_image_full(s, img44, split + 0x5f, ybase - 0x52, 0, 1);
                                            /* adds r1,#0x5f @0x28892;
                                             * subs r2,#0x52 @0x28894; bl
                                             * 0x6964a @0x2889c */
    inv_set_color(s, 0xffffff);             /* literal @0x28aa0
                                             * @0x288a0-2 */
    s->inv_name_last = id * 0x2d;           /* offset del strcpy
                                             * (observable del golden,
                                             * mismo campo que u4/u101/
                                             * u103) */
    if (s->inv_namebuf)
        strcpy(s->inv_namebuf, nbase + (ptrdiff_t)id * 0x2d);
                                            /* muls r1,r2,0x2d @0x288b2;
                                             * adds r1,r1,r3 @0x288bc; blx
                                             * 0x1ad28 @0x288be */
    inv_draw_string(s, split, ybase - 0x53, 1);
                                            /* subs r2,#0x53 @0x288ca; bl
                                             * 0x6c414 @0x288cc */
    ds_image_full(s, img8c, split, ybase - 0x41, 0, 1);
                                            /* subs r2,#0x41 @0x288d8
                                             * (dif. vs venta -0x3e); bl
                                             * 0x6964a @0x288e6 */
    ds_sub_image_full(s, split, ybase - 0x3c, 0x12, 0x12,
                      db && spt ? spt[(int8_t)db[id * 9 + 8]] : 0,
                                            /* ldrsb +8 @0x28902; lsls #2
                                             * @0x28904; ldr [r1,r2]
                                             * @0x28906 */
                      db ? 0x12 * (int8_t)db[id * 9 + 3] : 0,
                                            /* ldrsb +3 @0x2890e; muls
                                             * r2,r3,r2 (0x12) @0x28914 */
                      0, 1, 0);             /* subs r0,#0x3c @0x288ee;
                                             * movs r2/r3,#0x12
                                             * @0x28910-20; [sp]=sprtab,
                                             * [sp,4]=row, [sp,8]=0,
                                             * [sp,0xc]=1, [sp,0x10]=0; bl
                                             * 0x69618 @0x28922 */
    inv_set_color(s, 0xffffff);             /* literal @0x28aa0
                                             * @0x28926-8 */
    ds_str(s, "KEY_STR_197", split, ybase - 0x19, 1);
                                            /* str @0xb841c (GOT
                                             * 0x7963c) @0x2892e-4; subs
                                             * r2,#0x19 @0x28932; bl
                                             * 0x6c414 @0x28938 */
    inv_set_color(s, 0);                    /* movs r0,#0 @0x2893c */
    inv_fill_box(s, split, ybase, 0x32, 0xe, 1, 2);
                                            /* movs r2,#0x32 @0x2894a;
                                             * movs r3,#0xe @0x2894c; bl
                                             * 0x69370 @0x28950 */
    inv_set_color(s, 0xffffff);             /* literal @0x28aa0
                                             * @0x28954-6 */
    if (s->inv_namebuf)
        sprintf(s->inv_namebuf, "%d", qty);/* fmt "%d" @0x74e30 (W
                                             * 0x4c4ce @0x28abc + pc
                                             * 0x28962); ldrsh qty
                                             * @0x2896a-c; blx 0x1ad34
                                             * @0x2896e */
    inv_draw_string(s, split, ybase + 6, 4);
                                            /* adds r2,#6 @0x28978; movs
                                             * r3,#4 @0x2897a; bl 0x6c414
                                             * @0x2897c */
    inv_set_scale(s, -7);                   /* rsbs @0x28982; bl 0x69240
                                             * @0x28984 */
    ds_sub_image_ex(s, split - 0x32, ybase, 0x23, 0x2e, c70, 0, 0, 1,
                    7, 1);                  /* subs r0,#0x32 @0x2899e; bl
                                             * 0x69668 @0x289a4 */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x289ac */
    ds_sub_image_ex(s, split + 0x32, ybase, 0x23, 0x2e, c74, 0, 0, 1,
                    7, 1);                  /* adds r0,#0x32 @0x289c6; bl
                                             * 0x69668 @0x289cc */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x289d4 */
    ds_sub_image_ex(s, split, ybase - 0xc, 0x2e, 0x23, c68, 0, 0, 1,
                    7, 1);                  /* subs r1,#0xc @0x289e4; bl
                                             * 0x69668 @0x289f4 */
    inv_set_scale(s, -7);                   /* bl 0x69240 @0x289fc */
    ds_sub_image_ex(s, split, ybase + 0xe, 0x2e, 0x23, c6c, 0, 0, 1,
                    7, 1);                  /* adds r1,#0xe @0x28a0c; bl
                                             * 0x69668 @0x28a1c */
    inv_set_color(s, 0x1a1c2f);             /* literal @0x28ac4
                                             * @0x28a20-2 */
    inv_fill_box(s, split, ybase + 0x1a, 0x8c, 0xe, 1, 2);
                                            /* adds r6,#0x1a @0x28a2c; bl
                                             * 0x69370 @0x28a38 */
    inv_set_color(s, 0xa8bbf8);             /* literal @0x28ac8
                                             * @0x28a3c-e */
    ds_str(s, "Price", split - 0x3c, ybase + 0x1a, 0);
                                            /* "Price" @0x75c1f (W
                                             * 0x4d1cf @0x28acc + pc
                                             * 0x28a50); subs r1,#0x3c
                                             * @0x28a48; bl 0x6c414
                                             * @0x28a4e */
    inv_set_color(s, 0xf8d60b);             /* literal @0x28ad0
                                             * @0x28a52-4 */
    price = (s->price_table != NULL && id >= 0)
                ? s->price_table[id] : 0;   /* ldr r2,[r5,r3] @0x28a5c
                                             * (slot 0x79640 -> 0xed414);
                                             * lsls r1,r3,#2 @0x28a60; ldr
                                             * r2,[r1,r2] @0x28a62
                                             * (sustitucion u99) */
    if (s->inv_namebuf)
        sprintf(s->inv_namebuf, "%d", price * qty);
                                            /* muls r2,r3,r2 @0x28a6c; blx
                                             * 0x1ad34 @0x28a6e */
    inv_draw_string(s, split + 0x3c, ybase + 0x1a, 2);
                                            /* adds r1,#0x3c @0x28a78; movs
                                             * r3,#2 @0x28a7a; bl 0x6c414
                                             * @0x28a7c */
}

/* ====== drawForgeMelting @ELF 0x411b8..0x4149e (u21) ===================
 * Ghidra 0x511b8. push {r4-r7, lr}; sub sp,#0x34. GOT base r4 =
 * 0x79eb4 (ldr [pc,#0x2e4] @0x411ba; add r4,pc @0x411c0; W@0x414a0).
 * Pool 0x414a0..0x41500 (slots/colores/strings citados por linea).
 * r7 = *(int*)*(0x79210) = split @0x411c2-4; r5 = *(int*)*(0x79214) =
 * ybase @0x411d0-d2; [sp,0x20] = ptr ds_split @0x411c6. */
void shop_draw_forge_melting(Shop *s)
{
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* slot 0x792e0 @0x412a6 */
    const int32_t *spt = s->inv_sprtab;     /* slot 0x792dc @0x412b4 */
    const char *nbase = (const char *)s->inv_namebase;
                                            /* slot 0x792fc @0x412f0 */
    const uint8_t *items = s->items_123b4a; /* slot 0x792e8 @0x4135c */
    int split = s->ds_split ? (int)*s->ds_split : 0;
                                            /* r7 @0x411c4 */
    int ybase = s->ccp_ybase ? (int)*s->ccp_ybase : 0;
                                            /* r5 @0x411d2 */
    int imgdet = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x8c) : 0;
                                            /* *(ptr 0x792d4 + 0x8c)
                                             * @0x4127c-84 (y @0x4132e-8
                                             * via [sp,0x18]) */
    int sel = s->sel_crystal_7985c;         /* ldr r3,[slot 0x7985c]
                                             * @0x41290-6 */
    int e9d0 = (int8_t)s->g_10e9d0;         /* ldrb+lsls/asrs
                                             * @0x41348-4e */
    int id, spr, row, t1, total, itemid;
    const char *fmt, *nm;

    shop_forge_draw_dark_background(s);     /* bl 0x401b4 @0x411d4 */
    ds_ui_box(s, split - 0x8c, ybase - 0x7c, 0x8c << 1, 0x87 << 1, 0, 2);
                                            /* ldr r0,[sp,0x1c] (split-
                                             * 0x8c) @0x411e8; subs r1,#0x7c
                                             * @0x411e6; lsls r2,#1
                                             * @0x411ea; lsls r3,#1
                                             * @0x411ec; [sp]=0 [sp,4]=2
                                             * @0x411d8-de; bl 0x61670
                                             * @0x411ee */
    ds_ui_width_box(s, split - 0x88, ybase - 0x78, 0x5e, 0, 0x11);
                                            /* subs r0,#0x88 @0x411fc;
                                             * subs r1,#0x78 @0x411f8;
                                             * movs r2,#0x5e @0x411fa;
                                             * movs r3,#0 @0x41200; str
                                             * r3(0x11),[sp] @0x411fe; bl
                                             * 0x61964 @0x41202 */
    inv_set_color(s, 0xded7de);             /* ldr r0,[pc,#0x2a4]
                                             * (W@0x414ac) @0x41206; bl
                                             * 0x69228 @0x41208 */
    ds_thick_string(s, "KEY_STR_48", split - 0x5d, ybase - 0x6e, 4);
                                            /* str @0x76764 (W@0x414b0 +
                                             * add r0,pc @0x41212); subs
                                             * r1,#0x5d @0x41214; subs
                                             * r2,#0x6e @0x41216; movs
                                             * r3,#4 @0x41218; bl 0x61e82
                                             * @0x4121a */
    ds_ui_box(s, split - 0x73, ybase - 0x4f, 0xe6, 0x32, 0, 3);
                                            /* subs r3,#0x73 @0x41220;
                                             * str r3,[sp,0x24] @0x41222;
                                             * subs r1,#0x4f @0x4122a;
                                             * [sp]=0 [sp,4]=3
                                             * @0x41224-30; bl 0x61670
                                             * @0x41236 */
    inv_set_color(s, 0x314673);             /* W@0x414b4 @0x4123c-e */
    inv_fill_box(s, split - 0x71, ybase - 0x4d, 0x82, 0x10, 0, 1);
                                            /* subs r0,#0x71 @0x4124c;
                                             * subs r6,r5,#0x4d
                                             * @0x41242; [sp]=0 [sp,4]=1
                                             * @0x41244-50; bl 0x69370
                                             * @0x41256 */
    inv_set_color(s, 0x7698cf);             /* W@0x414b8 @0x4125a-c */
    ds_str(s, "KEY_STR_49", split - 0x32, ybase - 0x4d, 1);
                                            /* str @0x7676f (W@0x414bc +
                                             * add r0,pc @0x41266); subs
                                             * r1,#0x32 @0x41268; r2 =
                                             * r6 = ybase-0x4d @0x41264;
                                             * movs r3,#1 @0x4126a; bl
                                             * 0x6c414 @0x4126c */
    ds_image_full(s, imgdet, split - 0x5f, ybase - 0x3b, 1, 0);
                                            /* subs r3,#0x5f @0x41272;
                                             * str r3,[sp,0x28] @0x41274;
                                             * ldr r3,[r4,+0x38d58]
                                             * (0x792d4) @0x41276-8;
                                             * str r3,[sp,0x18] @0x41280;
                                             * adds #0x8c @0x41282; ldr
                                             * r0,[r3] @0x41284; [sp]=0
                                             * @0x41286; movs r3,#1
                                             * @0x41288; subs r2,#0x3b
                                             * @0x4127e; bl 0x6964a
                                             * @0x4128c */
    if (sel >= 0) {                         /* ldr r3,[r2] (sel)
                                             * @0x41296; cmp r3,#0
                                             * @0x4129a; blt 0x412fa
                                             * @0x4129c */
        spr = spt ? (int)spt[(int8_t)db[sel * 9 + 8]] : 0;
                                            /* ldr r0,[r4,+0x38d64]
                                             * (0x792e0) @0x412a6; lsls
                                             * r1,r3,#3 + adds r3,r1,r3
                                             * (sel*9) @0x412a8-ae;
                                             * ldrsb r1,[r3,#8]
                                             * @0x412b2; ldr r2,[r4,+0x38d68]
                                             * (0x792dc) @0x412ac-b4;
                                             * lsls r1,#2 @0x412b8; ldr
                                             * r2,[r1,r2] @0x412ba */
        row = 0x12 * (int)(int8_t)db[sel * 9 + 3];
                                            /* ldrsb r2,[r3,#3]
                                             * @0x412c2; movs r3,#0x12
                                             * @0x412c4; muls r2,r3,r2
                                             * @0x412c8 */
        ds_sub_image_full(s, split - 0x5f, ybase - 0x39, 0x12, 0x12,
                          spr, row, 0, 1, 0);
                                            /* r0=[sp,0x28] @0x412d4; r1=
                                             * [sp,0x2c] (r5-0x39
                                             * @0x412a0-2); r2=r3=0x12
                                             * @0x412d0; [sp]=spr
                                             * @0x412be; [sp,4]=row
                                             * @0x412cc; [sp,8]=0
                                             * @0x412c6; [sp,c]=1
                                             * @0x412ca; [sp,0x10]=0
                                             * @0x412d2; bl 0x69618
                                             * @0x412d6 */
        inv_set_color(s, 0xd7ecff);         /* W@0x414d0 @0x412da-dc */
        ds_str(s, nbase ? nbase + (ptrdiff_t)sel * 0x2d : "",
               split - 0x41, ybase - 0x39, 0);
                                            /* ldr r0,[r2] (sel)
                                             * @0x412e6; muls r0,#0x2d
                                             * @0x412ec; ldr r3,[r4,+0x38d70]
                                             * (0x792fc) @0x412ee-f0; adds
                                             * r0,r0,r3 @0x412f2; subs
                                             * r1,#0x41 @0x412e8; r2 =
                                             * [sp,0x2c] @0x412ea; movs
                                             * r3,#0 @0x412f4; bl 0x6c414
                                             * @0x412f6 */
    }
    inv_set_color(s, 0x363e63);             /* W@0x414d8 @0x412fa-fc */
    inv_fill_box(s, split - 0x73, ybase - 0x16, 0xe6, 0x87, 0, 1);
                                            /* movs r7,#0 @0x41304; subs
                                             * r1,#0x16 @0x41306; [sp,4]=1
                                             * @0x41308; r0=[sp,0x24]
                                             * @0x4130a; [sp]=r7=0
                                             * @0x41310; bl 0x69370
                                             * @0x41312 */
    ds_ui_box(s, split - 0x8c + 0x1e, ybase - 0xc, 0xdc, 0x25, 0, 5);
                                            /* adds r0,#0x1e @0x4131c;
                                             * subs r1,#0xc @0x4131e;
                                             * [sp,4]=5 @0x41320; [sp]=0
                                             * @0x41326; bl 0x61670
                                             * @0x41328 */
    ds_image_full(s, imgdet, split - 0x8c + 0x32, ybase - 6, 1, 0);
                                            /* ldr r3,[sp,0x18]
                                             * @0x4132e; adds r0,#0x32
                                             * @0x41332; str r0,[sp,0x24]
                                             * @0x41334; adds r3,#0x8c
                                             * @0x41336; ldr r0,[r3]
                                             * @0x41338; r1=[sp,0x24]
                                             * @0x4133a; subs r2,r5,#6
                                             * @0x41330; movs r3,#1
                                             * @0x4133c; [sp]=r7=0
                                             * @0x4133e; bl 0x6964a
                                             * @0x41340 */
    /* e9d0: ldr r3,[r4,+0x38d64] (0x79760 -> 0x10e9d0) @0x41344-6;
     * ldrb r2,[r3] @0x41348; str r3,[sp,0x1c] @0x4134a; lsls/asrs
     * @0x4134c-e; cmp r2,r7(0) @0x41350; bge 0x41356 @0x41352 (b
     * 0x4144e @0x41354). */
    if (e9d0 >= 0) {
        id = items ?
            (int)(int16_t)((uint16_t)items[e9d0 * 0x6a] |
                           ((uint16_t)items[e9d0 * 0x6a + 1] << 8)) : 0;
                                            /* movs r1,#0x6a @0x41358;
                                             * muls r2,r1,r2 @0x4135a;
                                             * ldr r3,[r4,+0x38d74]
                                             * (0x792e8) @0x41356-c; ldrsh
                                             * r0,[r3,r2] @0x4135e; str
                                             * r0,[sp,0x18] @0x41362 */
        if (id >= 0) {                      /* cmp r0,r7 @0x4136a; blt
                                             * 0x413d6 @0x4136c */
            int yb3 = ybase - 3;            /* subs r2,r5,#3 @0x4136e;
                                             * mov ip,r2 @0x41370 */
            spr = spt ? (int)spt[(int8_t)db[id * 9 + 8]] : 0;
                                            /* ldr r2,[r4,+0x38d64]
                                             * (0x792e0) @0x41372-8; lsls
                                             * r1,r0,#3 + adds r1,r1,r0
                                             * @0x41374-6; adds r1,r2,r1
                                             * @0x4137e; ldrsb r2,[r1,#8]
                                             * @0x41382; ldr r3,[r4,+0x38d68]
                                             * @0x4137a-84; lsls r2,#2
                                             * @0x41386; ldr r3,[r2,r3]
                                             * @0x41388 */
            row = 0x12 * (int)(int8_t)db[id * 9 + 3];
                                            /* ldrsb r2,[r1,#3]
                                             * @0x4138e; muls r2,r3,r2
                                             * @0x41394 */
            ds_sub_image_full(s, split - 0x8c + 0x32, yb3, 0x12, 0x12,
                              spr, row, 0, 1, 0);
                                            /* r0=[sp,0x24]
                                             * (split-0x5a) @0x4139a; r1=
                                             * ip @0x41392; [sp]=spr
                                             * @0x4138c; [sp,4]=row
                                             * @0x41398; [sp,8]=r7=0
                                             * @0x4139e; [sp,c]=1
                                             * @0x41396; [sp,0x10]=r7=0
                                             * @0x413a0; bl 0x69618
                                             * @0x413a2 */
            inv_set_color(s, inv_item_str_color(
                                 s, (int8_t)items[e9d0 * 0x6a + 0x12]));
                                            /* ldrsb r3,[r1,#0]
                                             * @0x413ac; muls r3,r2(0x6a)
                                             * @0x413b0; adds r3,r0,r3
                                             * @0x413b2; movs r0,#0x12;
                                             * ldrsb r0,[r3,r0] @0x413b4-6;
                                             * bl 0x39b40 @0x413b8; bl
                                             * 0x79228 @0x413bc */
            ds_str(s, nbase ? nbase + (ptrdiff_t)id * 0x2d : "",
                   split + 0xa, ybase - 1, 1);
                                            /* ldr r1,[sp,0x18] (id)
                                             * @0x413c0; muls r0(0x2d),r1
                                             * @0x413c6; ldr r1,[r6]
                                             * (split; r6 = ptr ds_split)
                                             * @0x413c8; adds r0,r2,r0
                                             * @0x413ca; adds r1,#0xa
                                             * @0x413ce; subs r2,r5,#1
                                             * @0x413d0; movs r3,#1
                                             * @0x413cc; bl 0x6c414
                                             * @0x413d2 */
        }
        inv_set_color(s, 0xeab369);         /* W@0x414e4 @0x413d6-d8 */
        t1 = (int16_t)(shop_get_melting_result_rate(s,
                                                     (int16_t)sel) / 20);
                                            /* ldr r3,[sp,0x20] @0x413dc;
                                             * ldrsh r0,[r3,#0] @0x413e2;
                                             * bl 0x65bf8 @0x413e4; movs
                                             * r1,#0x14 @0x413e8; blx
                                             * __divsi3 0x6e9b8 @0x413ea;
                                             * lsls r7,r0,#0x10
                                             * @0x413ee; asrs r7,#0x10
                                             * @0x413fa */
        {
            int cnt = (int16_t)((uint16_t)items[e9d0 * 0x6a + 0x10] |
                                ((uint16_t)items[e9d0 * 0x6a + 0x11]
                                 << 8));
                                            /* ldrsb r3,[r0,#0]
                                             * @0x413f6; muls r3,r2(0x6a)
                                             * @0x413fc; adds r3,r1,r3
                                             * @0x413fe; ldrsh r0,[r3,#0x10]
                                             * @0x41402 */
            total = t1 + 1 + (int16_t)(cnt / 30);
                                            /* asrs r7,#0x10 @0x413fa;
                                             * movs r1,#0x1e @0x41404; blx
                                             * __divsi3 @0x41406; lsls
                                             * r0,#0x10 @0x4140a; adds
                                             * r7,#1 @0x4140c; asrs
                                             * r0,#0x10 @0x4140e; adds
                                             * r0,r7,r0 @0x41410; str
                                             * r0,[sp,0x18] @0x41412 */
        }
        fmt = s->get_localized_string ?
            s->get_localized_string("KEY_STR_1946") : "KEY_STR_1946";
                                            /* ldr r0,[pc,#0xd0] (str
                                             * @0x7677a) @0x41414-16; bl
                                             * 0x1cc74 @0x41418; adds
                                             * r7,r0,#0 @0x4141e */
        itemid = shop_get_melting_result_item_id((int16_t)sel);
                                            /* ldrsh r0,[r3,#0]
                                             * @0x41422; bl 0x65d04
                                             * @0x41424 */
        nm = s->get_localized_string ?
            s->get_localized_string(nbase ?
                nbase + (ptrdiff_t)itemid * 0x2d : "") : nbase;
                                            /* muls r0,r3(0x2d) @0x41428;
                                             * ldr r1,[sp,0x28] @0x4142c;
                                             * adds r0,r1,r0 @0x4142e; bl
                                             * 0x1cc74 @0x41430 */
        sprintf(s->inv_namebuf, fmt, nm, total);
                                            /* ldr r3,[r4,+0x38dc8]
                                             * (0x7922c) @0x41434-a; adds
                                             * r2,r0,#0 (name) @0x41436;
                                             * adds r1,r7,#0 (fmt)
                                             * @0x41438; ldr r3,[sp,0x18]
                                             * (total) @0x4143c; adds
                                             * r0,r4,#0 @0x4143e; blx
                                             * 0x1ad34 @0x41440 */
        ds_str(s, s->inv_namebuf, split, ybase + 0x29, 1);
                                            /* adds r2,r5,#0 @0x41444;
                                             * ldr r1,[r6] @0x41446; adds
                                             * r2,#0x29 @0x41448; adds
                                             * r0,r4,#0 @0x4144a; b
                                             * 0x4145c @0x4144c; movs
                                             * r3,#1 @0x4145c; bl 0x6c414
                                             * @0x4145e */
    } else {
        inv_set_color(s, 0xa2f6ff);         /* W@0x414f0 @0x4144e-50 */
        ds_str(s, "KEY_STR_50", split, ybase - 1, 1);
                                            /* str @0x76787 (W@0x414f4 +
                                             * add r0,pc @0x4145a); ldr
                                             * r1,[r6] @0x41456; subs
                                             * r2,r5,#1 @0x41458; bl
                                             * 0x6c414 @0x4145e */
    }
    ds_ui_width_box(s, split, ybase + 0x47, 0x88, 1, 0x10);
                                            /* ldr r4,[r6] @0x41462; movs
                                             * r3,#0x10 @0x41464; str
                                             * r3,[sp] @0x41468; movs
                                             * r2,#0x88 @0x4146a; movs
                                             * r3,#1 @0x4146c; adds
                                             * r1,#0x47 @0x4146e; adds
                                             * r0,r4,#0 @0x41470; bl
                                             * 0x61964 @0x41472 */
    inv_set_color(s, (s->g_10e9d0 <= 0x7f) ? 0xd8ff : 0xaaaaaa);
                                            /* ldr r2,[sp,0x1c] @0x41476;
                                             * ldrb r3,[r2] @0x41478; cmp
                                             * r3,#0x7f @0x4147a; bhi
                                             * @0x4147c; ldr r0,W@0x414f8
                                             * (0xd8ff) @0x4147e; ldr
                                             * r0,W@0x414fc (0xaaaaaa)
                                             * @0x41482; bl 0x69228
                                             * @0x41484 */
    ds_str(s, "KEY_STR_51", split, ybase + 0x49, 1);
                                            /* str @0x76792 (W@0x41500 +
                                             * add r0,pc @0x4148e); adds
                                             * r2,r5,#0 @0x4148a; adds
                                             * r2,#0x49 @0x4148c; adds
                                             * r1,r4,#0 @0x41490; movs
                                             * r3,#1 @0x41492; bl 0x6c414
                                             * @0x41494 */
    /* drawCancelButton @0x60bdc (bl @0x41498): touch-only, omitido en
     * PC (precedent selecthero.c:277). */
}

/* ====== drawForgeSoketting @ELF 0x41a2c..0x41cc6 (u22) ==================
 * Ghidra 0x51a2c. push {r4-r7, lr}; sub sp,#0x3c. GOT base r5 =
 * 0x79eb4 (ldr [pc,#0x298] @0x41a2e; add r5,pc @0x41a34; W@0x41cc8).
 * Pool 0x41cc8..0x41d2c (slots/colores/strings citados por linea).
 * r6 = *(int*)*(0x79210) = split @0x41a36-3a; r4 = *(int*)*(0x79214) =
 * ybase @0x41a46-8; [sp,0x20] = ptr ds_split @0x41a3c. Reusa
 * drawDarkBackground @0x401b4 (u21). Diferencias vs melting (u21):
 * SIN gate sel >= 0 (el bloque crystal es incondicional, rec via
 * *(GOT 0x79624)), sin rate/total (sprintf "%s : %d" con byte
 * items[+4]), thick title CON GL_SetFontType(2)/(1) alrededor,
 * sub-image crystal y = ybase-0x38 (name ybase-0x39), width box
 * final w = 0x92 (no 0x88), colores propios. */
void shop_draw_forge_soketting(Shop *s)
{
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* slot 0x792e0 @0x41b22-6 */
    const int32_t *spt = s->inv_sprtab;     /* slot 0x792dc @0x41b0e-18 */
    const char *nbase = (const char *)s->inv_namebase;
                                            /* slot 0x792fc @0x41c2c-30 */
    const uint8_t *items = s->items_123b4a; /* slot 0x792e8 @0x41bc4-a */
    const char *rec = s->item_ptr ?
        (const char *)s->item_ptr[0] : 0;   /* P = [GOT 0x79624]
                                             * @0x41b0c-12; Q = *P
                                             * @0x41b1a (port: item_ptr
                                             * [0], misma indireccion) */
    int split = s->ds_split ? (int)*s->ds_split : 0;
                                            /* r6 @0x41a36-3a */
    int ybase = s->ccp_ybase ? (int)*s->ccp_ybase : 0;
                                            /* r4 @0x41a46-8 */
    int imgdet = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x8c) : 0;
                                            /* *(ptr 0x792d4 + 0x8c)
                                             * @0x41af6-fe ([sp,0x28]
                                             * guarda el ptr @0x41b00) */
    int e9d0 = (int8_t)s->g_10e9d0;         /* ldrb+lsls/asrs
                                             * @0x41bb8-be */
    int id, spr, row;
    const char *fmtstr;

    shop_forge_draw_dark_background(s);     /* bl 0x401b4 @0x41a4a */
    ds_ui_box(s, split - 0x8c, ybase - 0x7c, 0x8c << 1, 0x87 << 1, 0, 2);
                                            /* ldr r0,[sp,0x1c] (split-
                                             * 0x8c) @0x41a5a; subs
                                             * r1,#0x7c @0x41a58; lsls
                                             * r2,#1 @0x41a5c; lsls
                                             * r3,#1 @0x41a5e; [sp]=0
                                             * [sp,4]=2 @0x41a4e-50; bl
                                             * 0x61670 @0x41a62 */
    ds_ui_width_box(s, split - 0x88, ybase - 0x78, 0x5e, 0, 0x11);
                                            /* subs r0,#0x88 @0x41a70;
                                             * subs r1,#0x78 @0x41a6c;
                                             * movs r2,#0x5e @0x41a6e;
                                             * [sp]=0x11 @0x41a72; r3 =
                                             * r7 = 0 @0x41a74; bl
                                             * 0x61964 @0x41a76 */
    inv_set_color(s, 0x94a6c4);             /* W@0x41cd4 @0x41a7a-c */
    ds_font(s, 2);                          /* movs r0,#2 @0x41a80; bl
                                             * 0x6c278 (GL_SetFontType)
                                             * @0x41a82 */
    ds_thick_string(s, "KEY_STR_48", split - 0x5d, ybase - 0x6e, 4);
                                            /* str @0x76853 (W@0x41cd8 +
                                             * add r0,pc @0x41a92); subs
                                             * r1,#0x5d @0x41a8c; subs
                                             * r2,#0x6e @0x41a8e; movs
                                             * r3,#4 @0x41a90; bl
                                             * 0x61e82 @0x41a94 */
    ds_font(s, 1);                          /* movs r0,#1 @0x41a98; bl
                                             * 0x6c278 @0x41a9a */
    ds_ui_box(s, split - 0x73, ybase - 0x4f, 0xe6, 0x32, 0, 3);
                                            /* [sp,0x24] = split-0x73
                                             * @0x41a9e-a2; subs
                                             * r1,#0x4f @0x41aa8; [sp]=0
                                             * [sp,4]=3 @0x41aa4-ac; bl
                                             * 0x61670 @0x41ab4 */
    inv_set_color(s, 0x314673);             /* W@0x41cdc @0x41ab8-ba */
    inv_fill_box(s, split - 0x71, ybase - 0x4d, 0x82, 0x10, 0, 1);
                                            /* subs r0,#0x71 @0x41acc;
                                             * [sp,0x1c] = ybase-0x4d
                                             * @0x41ac0-2; [sp,4]=1
                                             * @0x41ace; [sp]=0 @0x41ad2;
                                             * bl 0x69370 @0x41ad4 */
    inv_set_color(s, 0x7698cf);             /* W@0x41ce0 @0x41ad8-da */
    ds_str(s, "KEY_STR_1552", split - 0x32, ybase - 0x4d, 1);
                                            /* str @0x7685e (W@0x41ce4 +
                                             * add r0,pc @0x41ae4); subs
                                             * r1,#0x32 @0x41ae2; r2 =
                                             * [sp,0x1c] @0x41ae6; movs
                                             * r3,#1 @0x41ae8; bl
                                             * 0x6c414 @0x41aea */
    ds_image_full(s, imgdet, split - 0x5a, ybase - 0x3b, 1, 0);
                                            /* [sp,0x1c] = split-0x5a
                                             * @0x41aee-f4; subs
                                             * r2,#0x3b @0x41afa; adds
                                             * r3,#0x8c @0x41afc; ldr
                                             * r0,[r3] @0x41afe; [sp]=0
                                             * @0x41b06; movs r3,#1
                                             * @0x41b04; bl 0x6964a
                                             * @0x41b08 */
    /* Bloque crystal INCONDICIONAL (sin gate sel >= 0, diferencia vs
     * melting @0x4129a): sel = (s16)*Q donde Q = *(GOT 0x79624->[0]). */
    spr = spt ? (int)spt[(int8_t)db[(int16_t)(rec ?
              (int16_t)((uint16_t)(unsigned char)rec[0] |
                        ((uint16_t)(unsigned char)rec[1] << 8)) :
              0) * 9 + 8]] : 0;
                                            /* ldrsh r3,[r3,#0]
                                             * @0x41b1e; lsls/adds (sel*9)
                                             * @0x41b2a-c; adds r3,r2,r3
                                             * @0x41b2e; ldrsb r2,[r3,#8]
                                             * @0x41b34; lsls #2 + ldr
                                             * [r2,r0] @0x41b36-8 */
    row = 0x12 * (int)(int8_t)db[(rec ?
          (int16_t)((uint16_t)(unsigned char)rec[0] |
                    ((uint16_t)(unsigned char)rec[1] << 8)) :
          0) * 9 + 3];
                                            /* ldrb r3,[r3,#3]
                                             * @0x41b3e; lsls/asrs
                                             * @0x41b44-6; muls r3,r2,r3
                                             * @0x41b48 */
    ds_sub_image_full(s, split - 0x5a, ybase - 0x38, 0x12, 0x12,
                      spr, row, 0, 1, 0);
                                            /* r0=[sp,0x1c] (split-0x5a)
                                             * @0x41b3a; r1 = r4-0x38
                                             * @0x41b10-14; [sp]=spr
                                             * @0x41b3c; [sp,4]=row
                                             * @0x41b4a; [sp,8]=0
                                             * @0x41b42; [sp,c]=1
                                             * @0x41b4c-4e; [sp,0x10]=0
                                             * @0x41b52; bl 0x69618
                                             * @0x41b54 */
    inv_set_color(s, 0xd7ecff);             /* W@0x41cf8 @0x41b58-5a */
    ds_str(s, rec ? rec + 0x2a : "", split, ybase - 0x39, 1);
                                            /* ldr r0,[r1] (Q) + adds
                                             * #0x2a @0x41b64-6c; r1 =
                                             * [r2] (split) @0x41b66; r2 =
                                             * r4-0x39 @0x41b68-6a; movs
                                             * r3,#1 @0x41b62; bl
                                             * 0x6c414 @0x41b6e */
    inv_set_color(s, 0x363e63);             /* W@0x41cfc @0x41b72-4 */
    inv_fill_box(s, split - 0x73, ybase - 0x16, 0xe6, 0x87, 0, 1);
                                            /* r0 = [sp,0x24] @0x41b80;
                                             * subs r1,#0x16 @0x41b7c;
                                             * [sp,4]=1 @0x41b7e; [sp]=0
                                             * @0x41b86; bl 0x69370
                                             * @0x41b88 */
    ds_ui_box(s, split - 0x6e, ybase - 0xc, 0xdc, 0x25, 0, 5);
                                            /* subs r0,#0x6e @0x41b92;
                                             * subs r1,#0xc @0x41b94;
                                             * [sp,4]=5 @0x41b96; [sp]=0
                                             * @0x41b9c; bl 0x61670
                                             * @0x41b9e */
    ds_image_full(s, imgdet, split - 0x5a, ybase - 6, 1, 0);
                                            /* r1 = [sp,0x1c] (split-
                                             * 0x5a) @0x41baa; subs
                                             * r2,r4,#6 @0x41ba4; ldr
                                             * r0,[r1] (assets+0x8c)
                                             * @0x41ba8; [sp]=0 @0x41bac;
                                             * movs r3,#1 @0x41ba6; bl
                                             * 0x6964a @0x41bae */
    /* e9d0: ldr r3,[r5,+slot] (0x79760) @0x41bb2-6; ldrb r2,[r3]
     * @0x41bb8; str r3,[sp,0x24] @0x41bba; lsls/asrs @0x41bbc-be; cmp
     * r2,r7(0) @0x41bc0; blt 0x41c76 @0x41bc2. */
    if (e9d0 >= 0) {
        id = items ?
            (int)(int16_t)((uint16_t)items[e9d0 * 0x6a] |
                           ((uint16_t)items[e9d0 * 0x6a + 1] << 8)) : 0;
                                            /* muls r2,r0(0x6a),r2
                                             * @0x41bc8; ldrsh r1,[r3,r2]
                                             * @0x41bcc; str r3 (items)
                                             * [sp,0x28] @0x41bce; str
                                             * r1 (id) [sp,0x20]
                                             * @0x41bd0 */
        if (id >= 0) {                      /* cmp r1,r7 @0x41bd2; blt
                                             * 0x41c3a @0x41bd4 */
            spr = spt ? (int)spt[(int8_t)db[id * 9 + 8]] : 0;
                                            /* ldr r0,[sp,0x34] (spt)
                                             * @0x41be6; lsls/adds (id*9)
                                             * @0x41bdc-e0; ldrsb
                                             * r2,[r3,#8] @0x41be4; lsls
                                             * #2 + ldr [r2,r0]
                                             * @0x41be8-ba */
            row = 0x12 * (int)(int8_t)db[id * 9 + 3];
                                            /* ldrb r3,[r3,#3]
                                             * @0x41bf0; lsls/asrs
                                             * @0x41bf6-8; muls @0x41bfa */
            ds_sub_image_full(s, split - 0x5a, ybase - 3, 0x12, 0x12,
                              spr, row, 0, 1, 0);
                                            /* r0=[sp,0x1c] @0x41bec;
                                             * r1 = r4-3 @0x41bda; [sp]=
                                             * spr @0x41bee; [sp,4]=row
                                             * @0x41bfc; [sp,8]=0
                                             * @0x41bf4; [sp,c]=1
                                             * @0x41bfe; [sp,0x10]=0
                                             * @0x41c04; bl 0x69618
                                             * @0x41c06 */
            inv_set_color(s, inv_item_str_color(
                                 s, (int8_t)items[e9d0 * 0x6a + 0x12]));
                                            /* ldrsb r3,[r0,#0]
                                             * @0x41c10; muls r3,r1(0x6a)
                                             * @0x41c16; adds r3,r2,r3
                                             * @0x41c18; movs r0,#0x12;
                                             * ldrsb r0,[r3,r0]
                                             * @0x41c14-1a; bl 0x29b40
                                             * (getItemStrColor) @0x41c1c;
                                             * bl 0x69228 @0x41c20 */
            ds_str(s, nbase ? nbase + (ptrdiff_t)id * 0x2d : "",
                   split, ybase - 1, 1);
                                            /* movs r0,#0x2d; muls
                                             * r0,r3,r0 @0x41c26-2a; ldr
                                             * r1,[r6] (split; r6 = ptr
                                             * ds_split recargado
                                             * @0x41bb4) @0x41c28; ldr
                                             * r3,[r5,+0x792fc] @0x41c2c;
                                             * adds r0,r0,r3 @0x41c32;
                                             * subs r2,r4,#1 @0x41c2e;
                                             * movs r3,#1 @0x41c34; bl
                                             * 0x6c414 @0x41c36 */
        }
        inv_set_color(s, 0xeab369);         /* W@0x41d0c @0x41c3a-c */
        fmtstr = s->get_localized_string ?
            s->get_localized_string("KEY_STR_56") : "KEY_STR_56";
                                            /* ldr r0,[pc,#0xcc] (str
                                             * @0x7686b) @0x41c40-2; bl
                                             * 0x1cc74 @0x41c44; adds
                                             * r2,r0,#0 @0x41c4a */
        /* namebuf = [GOT 0x7922c] (inv_namebuf) @0x41c48-4e. */
        sprintf(s->inv_namebuf, "%s : %d", fmtstr,
                items ? (int)(int8_t)items[e9d0 * 0x6a + 4] : 0);
                                            /* ldrsb r3,[r0,#0] (e9d0)
                                             * @0x41c50-2; muls r3,r0
                                             * (0x6a) @0x41c58; adds
                                             * r3,r0,r3 @0x41c5e; ldrb
                                             * r3,[r3,#4] @0x41c60; ldr
                                             * r1,[pc,#0xc0] (fmt
                                             * @0x75feb) @0x41c56; add
                                             * r1,pc @0x41c5c; lsls/asrs
                                             * (s8) @0x41c64-6; adds
                                             * r0,r5,#0 @0x41c62; blx
                                             * 0x1ad34 (sprintf) @0x41c68 */
        ds_str(s, s->inv_namebuf, split, ybase + 0x29, 1);
                                            /* adds r2,r4,#0 @0x41c6c;
                                             * ldr r1,[r6] @0x41c6e; adds
                                             * r2,#0x29 @0x41c70; adds
                                             * r0,r5,#0 @0x41c72; b
                                             * 0x41c84 @0x41c74; movs
                                             * r3,#1 @0x41c84; bl
                                             * 0x6c414 @0x41c86 */
    } else {
        inv_set_color(s, 0xa2f6ff);         /* W@0x41d1c @0x41c76-8 */
        ds_str(s, "KEY_STR_54", split, ybase - 1, 1);
                                            /* str @0x76876 (W@0x41d20 +
                                             * add r0,pc @0x41c82); ldr
                                             * r1,[r6] @0x41c7e; subs
                                             * r2,r4,#1 @0x41c80; bl
                                             * 0x6c414 @0x41c86 */
    }
    ds_ui_width_box(s, split, ybase + 0x47, 0x92, 1, 0x10);
                                            /* ldr r5,[r6] @0x41c8a;
                                             * movs r3,#0x10; str [sp]
                                             * @0x41c8c-92; movs
                                             * r2,#0x92 @0x41c98; movs
                                             * r3,#1 @0x41c96; adds
                                             * r1,#0x47 @0x41c90; adds
                                             * r0,r5,#0 @0x41c94; bl
                                             * 0x61964 @0x41c9a */
    inv_set_color(s, (s->g_10e9d0 <= 0x7f) ? 0xd8ff : 0xaaaaaa);
                                            /* ldr r1,[sp,0x24] @0x41c9e;
                                             * ldrb r3,[r1] @0x41ca0; cmp
                                             * r3,#0x7f @0x41ca2; bhi
                                             * @0x41ca4; ldr r0,W@0x41d24
                                             * (0xd8ff) @0x41ca6; ldr
                                             * r0,W@0x41d28 (0xaaaaaa)
                                             * @0x41caa; bl 0x69228
                                             * @0x41cac */
    ds_str(s, "KEY_STR_55", split, ybase + 0x49, 1);
                                            /* str @0x76881 (W@0x41d2c +
                                             * add r0,pc @0x41cb6); adds
                                             * r2,r4,#0 @0x41cb2; adds
                                             * r2,#0x49 @0x41cb8; adds
                                             * r1,r5,#0 @0x41cb4; movs
                                             * r3,#1 @0x41cba; bl
                                             * 0x6c414 @0x41cbc */
    /* drawCancelButton @0x60bdc (bl @0x41cc0): touch-only, omitido en
     * PC (precedent selecthero.c:277). */
}

/* ====== drawForgeInchant @ELF 0x41504..0x419d0 (u23) =====================
 * Ghidra 0x51504. push {r4-r7, lr}; sub sp,#0x4c. GOT base r7 = 0x79eb4
 * (ldr [pc,#0x244] @0x41506; add r7,pc @0x4150c; W@0x4174c = 0x389a4).
 * Pool 0x4174c..0x417a7 + tail 0x419d4..0x41a2b (slots/colores/strings
 * citados por linea). r4 = *(int*)*(GOT 0x79210) = split @0x41512
 * ([sp,0x44] guarda el ptr @0x41514); r5 = *(int*)*(GOT 0x79214) = ybase
 * @0x41520; r6 = 0 @0x41510. Reusa drawDarkBackground @0x401b4 (u21).
 * P (crystal colocado en la forja) = *(GOT 0x79834 -> 0x11cc42)
 * @0x415e6-ec ([sp,0x20]); spt = [GOT 0x792dc] ([sp,0x38] @0x415f6); db =
 * [GOT 0x792e0] ([sp,0x30] @0x415fe); namebuf = [GOT 0x7922c]
 * ([sp,0x1c] @0x4164e). */
void shop_draw_forge_inchant(Shop *s)
{
    const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* slot 0x792e0 @0x415f8-fe */
    const int32_t *spt = s->inv_sprtab;     /* slot 0x792dc @0x415e8-f6 */
    const char *nbase = (const char *)s->inv_namebase;
                                            /* slot 0x792fc @0x418c6-cc */
    const uint8_t *items = s->items_123b4a; /* slot 0x792e8 @0x41864-8 */
    const uint8_t *P = (const uint8_t *)s->forge_item_11cc42;
                                            /* P = [GOT 0x79834 -> 0x11cc42]
                                             * @0x415e6-ec */
    int split = s->ds_split ? (int)*s->ds_split : 0;
                                            /* r4 @0x41512 */
    int ybase = s->ccp_ybase ? (int)*s->ccp_ybase : 0;
                                            /* r5 @0x41520 */
    int imgdet = s->inv_assets ?
        (int)*(const int32_t *)((const char *)s->inv_assets + 0x8c) : 0;
                                            /* *(ptr 0x792d4 + 0x8c)
                                             * @0x415c6-d6 ([sp,0x28] guarda
                                             * el ptr @0x415d2) */
    int e9d0 = (int8_t)s->g_10e9d0;         /* ldrb+lsls/asrs @0x41858-5e */
    int sel, spr, row, c, v14, v16, bonus, id, rate;
    const char *fmtstr, *key;

    shop_forge_draw_dark_background(s);     /* bl 0x401b4 @0x41522 */
    ds_ui_box(s, split - 0x8c, ybase - 0x7c, 0x8c << 1, 0x87 << 1, 0, 2);
                                            /* r0 = [sp,0x2c] (split-0x8c,
                                             * guardado @0x4151c); subs
                                             * r1,#0x7c @0x41530; lsls
                                             * r2,#1 @0x41534; lsls
                                             * r3,#1 @0x41536; [sp]=0 (r6)
                                             * @0x41538; [sp,4]=2
                                             * @0x41528; bl 0x61670
                                             * @0x4153a */
    ds_ui_width_box(s, split - 0x88, ybase - 0x78, 0x6e, 0, 0x11);
                                            /* subs r0,#0x88 @0x41548;
                                             * subs r1,#0x78 @0x41544;
                                             * movs r2,#0x6e @0x41546;
                                             * [sp]=0x11 @0x4154a; r3 = r6
                                             * (0) @0x4154c; bl 0x61964
                                             * @0x4154e */
    inv_set_color(s, 0x94a6c4);             /* W@0x41758 @0x41552-4 */
    ds_font(s, 2);                          /* movs r0,#2 @0x41558; bl
                                             * 0x6c278 (GL_SetFontType)
                                             * @0x4155a */
    ds_thick_string(s, "KEY_STR_38", split - 0x55, ybase - 0x6e, 4);
                                            /* str @0x7679d (W@0x4175c +
                                             * add r0,pc @0x4156a); subs
                                             * r1,#0x55 @0x41564; subs
                                             * r2,#0x6e @0x41566; movs
                                             * r3,#4 @0x41568; bl
                                             * 0x61e82 @0x4156c */
    ds_font(s, 1);                          /* movs r0,#1 @0x41570; bl
                                             * 0x6c278 @0x41572 */
    ds_ui_box(s, split - 0x73, ybase - 0x5e, 0xe6, 0x3a, 0, 3);
                                            /* [sp,0x34] = split-0x73
                                             * @0x41576-7a; subs
                                             * r1,#0x5e @0x41580; movs
                                             * r2,#0xe6 @0x41582;
                                             * [sp,4]=3 @0x41584; [sp]=0
                                             * (r6) @0x4158a; movs
                                             * r3,#0x3a @0x41588; bl
                                             * 0x61670 @0x4158c */
    inv_set_color(s, 0x314673);             /* W@0x41760 @0x41590-2 */
    inv_fill_box(s, split - 0x71, ybase - 0x5c, 0x50, 0x10, 0, 1);
                                            /* [sp,0x3c] = split-0x71
                                             * @0x41596-a8; [sp,0x24] =
                                             * ybase-0x5c @0x4159c-a6;
                                             * movs r2,#0x50 @0x415a4;
                                             * movs r3,#0x10 @0x415a0;
                                             * [sp,4]=1 @0x415a2; [sp]=0
                                             * (r6) @0x415aa; bl 0x69370
                                             * @0x415ac */
    inv_set_color(s, 0x7698cf);             /* W@0x41764 @0x415b0-2 */
    ds_str(s, "KEY_STR_39", split - 0x4b, ybase - 0x5c, 1);
                                            /* str @0x767a8 (W@0x41768 +
                                             * add r0,pc @0x415bc); subs
                                             * r1,#0x4b @0x415ba; r2 =
                                             * [sp,0x24] @0x415be; movs
                                             * r3,#1 @0x415c0; bl
                                             * 0x6c414 @0x415c2 */
    ds_image_full(s, imgdet, split - 0x6b, ybase - 0x4a, 0, 0);
                                            /* r1 = r4-0x6b @0x415c8-ce;
                                             * r2 = r5-0x4a @0x415ca-d0;
                                             * adds r3,#0x8c @0x415d4;
                                             * ldr r0,[r3] @0x415d6;
                                             * r3 = r6 (0) @0x415d8;
                                             * [sp]=0 (r6) @0x415da; bl
                                             * 0x6964a @0x415dc */
    /* Bloque crystal INCONDICIONAL (sin gate, como soketting u22):
     * sel = (s16)*P. */
    sel = P ? (int16_t)((uint16_t)P[0] |
                        ((uint16_t)P[1] << 8)) : 0;
                                            /* ldrsh r3,[r3,r0] (r0=0)
                                             * @0x415f0-f2 */
    spr = spt ? (int)spt[(int8_t)db[sel * 9 + 8]] : 0;
                                            /* lsls/adds (sel*9)
                                             * @0x41602-6; adds r3,r1,r3
                                             * @0x41606; ldrsb r2,[r3,#8]
                                             * @0x4160a; lsls #2 + ldr
                                             * [r2,r1] @0x4160e-10 */
    row = 0x12 * (int)(int8_t)db[sel * 9 + 3];
                                            /* ldrsb r2,[r3,#3]
                                             * @0x41618; muls r2,r3(0x12)
                                             * @0x4161e */
    ds_sub_image_full(s, split - 0x5f, ybase - 0x46, 0x12, 0x12,
                      spr, row, 0, 1, 0);
                                            /* [sp,0x40] = ybase-0x46
                                             * @0x415e0-e4; subs
                                             * r0,#0x5f @0x415fa; r1 =
                                             * [sp,0x40] @0x41612; [sp]=
                                             * spr @0x41614; [sp,4]=row
                                             * @0x41620; [sp,8]=0 (r6)
                                             * @0x4161c; [sp,0xc]=1
                                             * @0x41624; [sp,0x10]=0 (r6)
                                             * @0x41628; movs r2,#0x12
                                             * @0x41626; bl 0x69618
                                             * @0x4162a */
    inv_set_color(s, inv_item_str_color(
                         s, P ? (int8_t)P[0x12] : 0));
                                            /* ldr r3,[sp,0x20] (P)
                                             * @0x4162e; movs r0,#0x12;
                                             * ldrsb r0,[r3,r0]
                                             * @0x41630-2; bl 0x29b40
                                             * (getItemStrColor) @0x41634;
                                             * bl 0x69228 @0x41638 */
    fmtstr = s->get_localized_string ?
        s->get_localized_string("KEY_STR_40") : "KEY_STR_40";
                                            /* str @0x767b3 (W@0x4177c +
                                             * add r0,pc @0x4163e); bl
                                             * 0x1cc74 @0x41640 */
    /* namebuf = [GOT 0x7922c] (inv_namebuf) @0x41644-4e. */
    sprintf(s->inv_namebuf, "%s(%d/%d)", fmtstr,
            P ? (int)(int8_t)P[0xc] : 0, 0xf);
                                            /* fmt @0x767be (W@0x41784 +
                                             * add r1,pc @0x41656); movs
                                             * r3,#0xc; ldrsb r3,[r0,r3]
                                             * @0x41650-2; movs r0,#0xf;
                                             * str r0,[sp] @0x41658; ldr
                                             * r0,[sp,0x1c] @0x4165a; blx
                                             * 0x1ad34 (sprintf)
                                             * @0x4165c */
    ds_str(s, s->inv_namebuf, split + 0x23, ybase - 0x5c, 1);
                                            /* adds r1,#0x23 @0x41666; r2
                                             * = [sp,0x24] (ybase-0x5c)
                                             * @0x41662; movs r3,#1
                                             * @0x41664; bl 0x6c414
                                             * @0x4166a */
    strcpy(s->inv_namebuf, P ? (const char *)P + 0x2a : "");
                                            /* strcpy(namebuf, P+0x2a):
                                             * ldr r1,[sp,0x20] + adds
                                             * r1,#0x2a @0x4166e-72; ldr
                                             * r0,[sp,0x1c] @0x41670; blx
                                             * 0x1ad28 (strcpy) @0x41674
                                             * (sustitucion documentada:
                                             * P NULL -> cadena vacia, el
                                             * original no tiene gate) */
    ds_str(s, s->inv_namebuf, split - 0x45, ybase - 0x46, 0);
                                            /* subs r1,#0x45 @0x4167c; r2
                                             * = [sp,0x40] @0x4167e; adds
                                             * r3,r6,#0 (0) @0x4167a; bl
                                             * 0x6c414 @0x41682 */
    inv_set_color(s, 0xffffff);             /* W@0x41788 @0x41686-8 */
    /* Ramas por db[sel*9] (tipo, ldrb [r2,r3] @0x4169c; cmp #8
     * @0x4169e; bhi 0x41722) y (s8)P[0xc] (cmp #0xf @0x416aa/be */
    c = P ? (int)(int8_t)P[0xc] : 0;
    if ((int)db[sel * 9] <= 8) {
        if (c == 0xf) {                     /* beq 0x41700 @0x416ac */
            key = s->get_localized_string ?
                s->get_localized_string("KEY_STR_163") : "KEY_STR_163";
                                            /* str @0x75dff (W@0x41798 +
                                             * add r0,pc @0x41702); bl
                                             * 0x1cc74 @0x41704 */
            v14 = P ? (int)(int16_t)((uint16_t)P[0x14] |
                        ((uint16_t)P[0x15] << 8)) : 0;
                                            /* ldrsh r3,[r2,#0x14]
                                             * @0x4170e-10 */
            v16 = P ? (int)(int16_t)((uint16_t)P[0x16] |
                        ((uint16_t)P[0x17] << 8)) : 0;
                                            /* ldrsh r0,[r0,#0x16]
                                             * @0x41714-6 */
            sprintf(s->inv_namebuf, "%s: %d-%d", key, v14, v16);
                                            /* fmt @0x767db (W@0x4179c +
                                             * add r1,pc @0x4171a); r2 =
                                             * key @0x41718; str
                                             * r0,[sp] (v16) @0x4171c;
                                             * blx 0x1ad34 @0x41746 (via
                                             * b 0x41720-6) */
        } else {
            bonus = 2;                      /* movs r0,#2; str
                                             * [sp,0x1c] @0x416ae-b2 */
            if ((unsigned int)(c - 1) <= 0xd) {
                                            /* subs r3,#1 @0x416b0; cmp
                                             * r3,#0xd; bhi 0x416c6
                                             * @0x416b4-6 */
                static const uint8_t bonus_tab[14] = {
                    0x03, 0x04, 0x05, 0x08, 0x0b, 0x11, 0x17,
                    0x1d, 0x23, 0x32, 0x37, 0x3c, 0x4b, 0x64
                };
                                            /* tabla @0x77830 (W@0x4178c
                                             * + add r2,pc @0x416ba;
                                             * adds r2,#0x54 @0x416bc);
                                             * ldrsb r3,[r2,r3]
                                             * @0x416be; lsls/lsrs #0x10
                                             * @0x416c0-2 */
                bonus = bonus_tab[c - 1];
            }
            key = s->get_localized_string ?
                s->get_localized_string("KEY_STR_163") : "KEY_STR_163";
                                            /* str @0x75dff (W@0x41790 +
                                             * add r0,pc @0x416c8); bl
                                             * 0x1cc74 @0x416ca */
            v14 = P ? (int)(int16_t)((uint16_t)P[0x14] |
                        ((uint16_t)P[0x15] << 8)) : 0;
                                            /* ldrsh r3,[r1,#0x14]
                                             * @0x416d4-6 */
            v16 = P ? (int)(int16_t)((uint16_t)P[0x16] |
                        ((uint16_t)P[0x17] << 8)) : 0;
                                            /* ldrsh r1,[r1,#0x16]
                                             * @0x416de-e0 */
            sprintf(s->inv_namebuf, "%s: %d-%d >> %d-%d", key,
                    v14, v16, v14 + bonus, v16 + bonus);
                                            /* fmt @0x767c8 (W@0x41794 +
                                             * add r1,pc @0x416f0); r2 =
                                             * (s16)bonus (lsls/asrs
                                             * #0x10) @0x416da-dc; [sp]=
                                             * v16 @0x416e8; adds
                                             * r0,r3,r2 (v14+bonus) ->
                                             * [sp,4] @0x416ea-ec; adds
                                             * r2,r0,r2 (v16+bonus) ->
                                             * [sp,8] @0x416f2-f4; blx
                                             * 0x1ad34 @0x416fa */
        }
    } else {
        if (c == 0xf) {                     /* beq 0x417a8 @0x4172a */
            key = s->get_localized_string ?
                s->get_localized_string("KEY_STR_133") : "KEY_STR_133";
                                            /* str @0x767e5 (W@0x419d4 +
                                             * add r0,pc @0x417aa); bl
                                             * 0x1cc74 @0x417ac */
            v14 = P ? (int)(int16_t)((uint16_t)P[0x14] |
                        ((uint16_t)P[0x15] << 8)) : 0;
                                            /* ldrsh r3,[r0,#0x14]
                                             * @0x417b8-ba */
            sprintf(s->inv_namebuf, "%s: %d", key, v14);
                                            /* fmt @0x75e46 (W@0x419d8 +
                                             * add r1,pc @0x417b6); blx
                                             * 0x1ad34 @0x417be */
        } else {
            key = s->get_localized_string ?
                s->get_localized_string("KEY_STR_133") : "KEY_STR_133";
                                            /* str @0x767e5 (W@0x417a0 +
                                             * add r0,pc @0x4172e); bl
                                             * 0x1cc74 @0x41730 */
            v14 = P ? (int)(int16_t)((uint16_t)P[0x14] |
                        ((uint16_t)P[0x15] << 8)) : 0;
                                            /* ldrsh r3,[r1,#0x14]
                                             * @0x41738-3a */
            sprintf(s->inv_namebuf, "%s: %d >> %d", key, v14,
                    v14 + 2);
                                            /* fmt @0x767f1 (W@0x417a4 +
                                             * add r1,pc @0x41742); adds
                                             * r0,r3,#2 -> [sp]
                                             * @0x4173e-40; blx 0x1ad34
                                             * @0x41746 */
        }
    }
    ds_str(s, s->inv_namebuf, split, ybase - 0x34, 1);
                                            /* LAB_0x417c2: r2 = r5-0x34
                                             * @0x417c6; r1 = [r4]
                                             * (split) @0x417c4; movs
                                             * r3,#1 @0x417c8; bl
                                             * 0x6c414 @0x417cc */
    inv_set_color(s, 0x363e63);             /* W@0x419dc @0x417d0-2 */
    inv_fill_box(s, split - 0x73, ybase - 0x20, 0xe6, 0x9c, 0, 1);
                                            /* r0 = [sp,0x34] @0x417e6;
                                             * subs r1,#0x20 @0x417dc;
                                             * movs r2,#0xe6 @0x417e2;
                                             * movs r3,#0x9c @0x417e4;
                                             * [sp]=0 @0x417d6; [sp,4]=1
                                             * @0x417e0; bl 0x69370
                                             * @0x417e8 */
    inv_set_color(s, 0x576c92);             /* W@0x419e0 @0x417ec-ee */
    inv_fill_box(s, split - 0x71, ybase - 0x1e, 0x78, 0x10, 0, 1);
                                            /* [sp,0x1c] = ybase-0x1e
                                             * @0x417f2-f6; r0 = [sp,0x3c]
                                             * (split-0x71) @0x41806; r1 =
                                             * [sp,0x1c] @0x41802; movs
                                             * r2,#0x78 @0x41804; movs
                                             * r3,#0x10 @0x417fc; [sp]=0
                                             * @0x417f8; [sp,4]=1
                                             * @0x41800; bl 0x69370
                                             * @0x41808 */
    inv_set_color(s, 0xd7ecff);             /* W@0x419e4 @0x4180c-0e */
    ds_str(s, "KEY_STR_41", split - 0x37, ybase - 0x1e, 1);
                                            /* str @0x767fe (W@0x419e8 +
                                             * add r0,pc @0x4181a); adds
                                             * r1,#0x55 @0x41818 (sobre
                                             * [sp,0x2c] = split-0x8c);
                                             * r2 = [sp,0x1c] @0x41816;
                                             * movs r3,#1 @0x4181c; bl
                                             * 0x6c414 @0x4181e */
    ds_ui_box(s, split - 0x62, ybase - 0xc, 0xc4, 0x25, 0, 5);
                                            /* adds r0,#0x2a @0x4182c
                                             * (sobre [sp,0x2c]); subs
                                             * r1,#0xc @0x4182e; movs
                                             * r2,#0xc4 @0x41832; movs
                                             * r3,#0x25 @0x41834; [sp]=0
                                             * @0x41826; [sp,4]=5
                                             * @0x41830; bl 0x61670
                                             * @0x41836 */
    ds_image_full(s, imgdet, split - 0x4d, ybase - 6, 1, 0);
                                            /* [sp,0x24] = split-0x4d
                                             * (adds r0,#0x3f) @0x41840-2;
                                             * r2 = r5-6 @0x41848; r1 =
                                             * [sp,0x24] @0x4184e; [sp]=0
                                             * (r3 inicial = 0 @0x4183e)
                                             * @0x4184a; movs r3,#1
                                             * @0x4184c; bl 0x6964a
                                             * @0x41850 */
    /* e9d0: ldr r3,[r7,+slot] (0x79760) @0x41854-6; ldrb r3,[r2]
     * @0x41858; lsls/asrs @0x4185c-5e; bpl 0x41864, else b 0x4197e
     * @0x41860-2. */
    if (e9d0 >= 0) {
        id = items ?
            (int)(int16_t)((uint16_t)items[e9d0 * 0x6a] |
                           ((uint16_t)items[e9d0 * 0x6a + 1] << 8)) : 0;
                                            /* muls r3,r2(0x6a)
                                             * @0x4186c; ldrsh r0,[r0,r3]
                                             * @0x41870; str r0,[sp,0x1c]
                                             * @0x41872 */
        if (id >= 0) {                      /* cmp r0,#0 @0x41874; blt
                                             * 0x418dc @0x41876 */
            spr = spt ? (int)spt[(int8_t)db[id * 9 + 8]] : 0;
                                            /* lsls/adds (id*9)
                                             * @0x41878-7e; ldrsb
                                             * r2,[r3,#8] @0x41882; lsls
                                             * #2 + ldr [r0,r2]
                                             * @0x41888-8a */
            row = 0x12 * (int)(int8_t)db[id * 9 + 3];
                                            /* ldrsb r2,[r3,#3]
                                             * @0x41892; muls @0x41898 */
            ds_sub_image_full(s, split - 0x4d, ybase - 3, 0x12, 0x12,
                              spr, row, 0, 1, 0);
                                            /* r0 = [sp,0x24]
                                             * (split-0x4d) @0x418a2; r1 =
                                             * r5-3 @0x41886; [sp]=spr
                                             * @0x4188e; [sp,4]=row
                                             * @0x4189a; [sp,8]=0
                                             * @0x4189c; [sp,0xc]=1
                                             * @0x41896; [sp,0x10]=0
                                             * @0x418a0; movs r2,#0x12
                                             * @0x418a4; bl 0x69618
                                             * @0x418a6 */
            inv_set_color(s, inv_item_str_color(
                                 s, (int8_t)items[e9d0 * 0x6a + 0x12]));
                                            /* ldrsb r3,[r1,#0] (e9d0)
                                             * @0x418b0; muls r3,r2(0x6a)
                                             * @0x418b4; adds r3,r0,r3
                                             * @0x418b6; movs r0,#0x12;
                                             * ldrsb r0,[r3,r0]
                                             * @0x418b8-be; bl 0x29b40
                                             * @0x418bc; bl 0x69228
                                             * @0x418c0 */
            ds_str(s, nbase ? nbase + (ptrdiff_t)id * 0x2d : "",
                   split + 0xc, ybase - 1, 1);
                                            /* movs r0,#0x2d; muls
                                             * r0,r1,r0 @0x418c8-ca; ldr
                                             * r3,[r7,+0x792fc] @0x418cc;
                                             * adds r0,r0,r3 @0x418d2;
                                             * adds r1,#0x98 @0x418d4
                                             * (sobre [sp,0x2c] =
                                             * split-0x8c); subs r2,r5,#1
                                             * @0x418d0; movs r3,#1
                                             * @0x418d6; bl 0x6c414
                                             * @0x418d8 */
        }
        inv_set_color(s, 0xeab369);         /* W@0x419f8 @0x418dc-de
                                             * (converge id >= 0 / < 0) */
        /* Prob de exito: r7 = 0x64 @0x418e4; c = (s8)P[0xc]
         * @0x418e6-ec; cmp #3 ble 0x4190c @0x418ee; cmp #0xb bgt
         * 0x41904 @0x418f2; 4..0xb: c*247+0x7f (lsls #5 / subs / lsls
         * #3 / subs / adds #0x7f / u8) @0x418f4-02; >0xb: 0xa, si
         * <=0xd 0x19 @0x41904-0a. */
        rate = 0x64;
        if (c > 3) {
            if (c > 0xb)
                rate = (c > 0xd) ? 0x0a : 0x19;
            else
                rate = (uint8_t)(c * 247 + 0x7f);
        }
        fmtstr = s->get_localized_string ?
            s->get_localized_string("KEY_STR_47") : "KEY_STR_47";
                                            /* str @0x76809 (W@0x419fc +
                                             * add r0,pc @0x4190e); bl
                                             * 0x1cc74 @0x41910 */
        sprintf(s->inv_namebuf, "%s %d%s", fmtstr, (int)(int8_t)rate,
                "%");
                                            /* fmt @0x76814 (W@0x41a04 +
                                             * add r1,pc @0x4191e); "%"@
                                             * 0x75ed0 (W@0x41a00 + add
                                             * r0,pc @0x4191c -> [sp]
                                             * @0x41922); lsls/asrs (s8)
                                             * r7 @0x4191a-20; blx
                                             * 0x1ad34 @0x41926 */
        ds_str(s, s->inv_namebuf, split, ybase + 0x1c, 1);
                                            /* adds r2,#0x1c @0x4192e;
                                             * r1 = [r4] @0x4192c; movs
                                             * r3,#1 @0x41932; bl
                                             * 0x6c414 @0x41934 */
        /* Linea de probabilidad: KEY_STR_44 si id == 0x31c (rsbs+adcs
         * @0x4193e-46) o (s8)P[0xc] en [0,5] o negativo (adcs
         * @0x4194a-56); si no KEY_STR_45 si (s8)P[0xc] <= 0xa
         * (cmp #0xa @0x41960-2), KEY_STR_46 resto. */
        if (id == 0x31c || c < 0 || c <= 5) {
            key = s->get_localized_string ?
                s->get_localized_string("KEY_STR_44") : "KEY_STR_44";
                                            /* str @0x7681c (W@0x41a0c +
                                             * add r1,pc @0x4195c) */
        } else if (c <= 0xa) {
            key = s->get_localized_string ?
                s->get_localized_string("KEY_STR_45") : "KEY_STR_45";
                                            /* str @0x76827 (W@0x41a10 +
                                             * add r1,pc @0x41966) */
        } else {
            key = s->get_localized_string ?
                s->get_localized_string("KEY_STR_46") : "KEY_STR_46";
                                            /* str @0x76832 (W@0x41a14 +
                                             * add r1,pc @0x4196c) */
        }
        strcpy(s->inv_namebuf, key);        /* strcpy(namebuf, key):
                                             * blx 0x1ad28 @0x41970 */
        ds_str(s, s->inv_namebuf, split, ybase + 0x30, 1);
                                            /* adds r2,#0x30 @0x41978; r1
                                             * = [r4] @0x41976; movs r3,#1
                                             * @0x4198e; bl 0x6c414
                                             * @0x41990 */
    } else {
        inv_set_color(s, 0xa2f6ff);         /* W@0x41a18 @0x4197e-80 */
        ds_str(s, "KEY_STR_42", split + 0xc, ybase - 1, 1);
                                            /* str @0x7683d (W@0x41a1c +
                                             * add r0,pc @0x4198a); adds
                                             * r1,#0x98 @0x4198c (sobre
                                             * [sp,0x2c]); subs r2,r5,#1
                                             * @0x41988; movs r3,#1
                                             * @0x4198e; bl 0x6c414
                                             * @0x41990 */
    }
    ds_ui_width_box(s, split, ybase + 0x56, 0x88, 1, 0x10);
                                            /* ldr r4,[r4] (split)
                                             * @0x41994; movs r3,#0x10;
                                             * str [sp] @0x41996-9c; adds
                                             * r1,#0x56 @0x4199a; movs
                                             * r2,#0x88 @0x419a2; movs
                                             * r3,#1 @0x419a0; bl
                                             * 0x61964 @0x419a4 */
    inv_set_color(s, (s->g_10e9d0 <= 0x7f) ? 0xd8ff : 0xaaaaaa);
                                            /* ldr r1,[sp,0x34] @0x419a8;
                                             * ldrb r3,[r1] @0x419aa; cmp
                                             * r3,#0x7f @0x419ac; bhi
                                             * @0x419ae; ldr r0,W@0x41a20
                                             * (0xd8ff) @0x419b0; ldr
                                             * r0,W@0x41a24 (0xaaaaaa)
                                             * @0x419b4; bl 0x69228
                                             * @0x419b6 */
    ds_str(s, "KEY_STR_43", split, ybase + 0x58, 1);
                                            /* str @0x76848 (W@0x41a28 +
                                             * add r0,pc @0x419c0); adds
                                             * r2,#0x58 @0x419be; r1 = r4
                                             * (split) @0x419c2; movs
                                             * r3,#1 @0x419c4; bl
                                             * 0x6c414 @0x419c6 */
    /* drawCancelButton @0x60bdc (bl @0x419ca): touch-only, omitido en
     * PC (precedent selecthero.c:277). EXIT @0x419ce-d0. */
}

/* =================== forja: dispatcher handleForge (u24) ================= */

/* getItemSelectIndex @ELF 0x28324..0x2832e (Ghidra 0x38324): ldr r3,
 * [pc,#8] @0x28324 (slot 0x28330, W = 0x12da; add r3,pc @0x28326 ->
 * base 0x2832a -> GOT 0x79604 -> 0x10eafe); ldr r3,[r3] @0x28328;
 * movs r2,#0 @0x2832a; ldrsh r0,[r3,r2] @0x2832c; bx lr @0x2832e. */
int shop_get_item_select_index(const Shop *s)
{
    return (int)(int16_t)s->g_10eafe;
}

/* setSelectIndex @ELF 0x28d70..0x28d78 (Ghidra 0x38d70): ldr/add/ldr
 * (GOT 0x79618) + str r0,[r3] @0x28d76: store plano de 32 bits en el
 * global 0x10ea98. getSelectIndex @0x28d80..0x28d88: ldr r0,[r3]
 * (lectura de 32 bits, misma GOT). El global lo comparten el menu
 * in-game (ingamemenu.c:31) y la shop (s->select_index_10ea98); el
 * golden recibe el global por puntero (patron boot pair de u88). */
void shop_set_select_index(int *g, int v)
{
    *g = v;
}
int shop_get_select_index(const int *g)
{
    return *g;
}

/* resetMyMoney @ELF 0x60e54..0x60e76 (Ghidra 0x70e54): delta del dinero
 * global (ldr r3,[pc,#0x20] @0x60e54 + add r3,pc @0x60e56 + ldr @0x60e58
 * = GOT 0x79380; ldr r2,[r3] @0x60e5a). flag == 0 (add): adds r0,r0,r2
 * @0x60e60; *money = r0 @0x60e64; si r0 > 0x77359400 (2000000000, W
 * @0x60e7c) -> *money = cap @0x60e74. flag != 0 (sub): subs r0,r2,r0
 * @0x60e6c; *money = r0; si negativo (bpl no tomado) -> 0. El port
 * recibe el puntero del global (equivalente a money_ptr) en vez del
 * GOT; adds/subs envuelven a 32 bits antes del clamp. */
void shop_reset_my_money(int32_t *money, int price, int flag)
{
    if (flag == 0) {
        int32_t v = (int32_t)((uint32_t)*money + (uint32_t)price);
        *money = v;
        if (v > 2000000000)
            *money = 2000000000;
    } else {
        int32_t v = (int32_t)((uint32_t)*money - (uint32_t)price);
        *money = v;
        if (v < 0)
            *money = 0;
    }
}

/* Bloque comun del evento 0x13 @0x41ece..0x41f18: popup de seleccion de
 * item sobre items_123b4a y re-colocacion del cursor de la forja. */
static void forge_item_select_popup(Shop *s)
{
    const uint8_t *tab;
    int idx, t;

    s->disp_count++;                        /* bl 0x3221c @0x41ed2 */
    if (s->draw_item_select_popup)
        s->draw_item_select_popup(s->items_123b4a);
                                            /* r0 = *(GOT 0x792e8 =
                                             * items_123b4a) @0x41ece-d0 */
    s->dispt_count++;                       /* bl 0x2dc50 @0x41ed6 */
    if (s->item_select_popup_touch)
        s->item_select_popup_touch();
    s->dispk_count++;                       /* bl 0x2db30 @0x41eda */
    if (s->item_select_popup_key)
        s->item_select_popup_key();
    idx = shop_get_item_select_index(s);    /* bl 0x28324 @0x41ede */
    if (idx < 0)                            /* cmp r0,#0; blt @0x41ee2-4 */
        return;                             /* b 0x41f40 */
    t = (int8_t)s->g_10ea4f;                /* ldrb @0x41ef0 + lsls/asrs
                                             * @0x41ef4-6 (slot 0x79638) */
    tab = s->tab_11c948;                    /* ldr r2,[r2] @0x41ef2 (slot
                                             * 0x796e0; doble indireccion) */
    s->g_10e9d0 = tab ? tab[t] : (uint8_t)0;
                                            /* ldrb r2,[r2,r3] @0x41ef8;
                                             * strb @0x41efe (slot 0x79760);
                                             * sustitucion NULL del port */
    s->g_10ea3d = 1;                        /* movs r2,#1 @0x41f02; strb
                                             * @0x41f06 (slot 0x796fc) */
    forge_set_popup_type(s, 0);             /* movs r0,#0 @0x41eea; bl
                                             * 0x29e14 @0x41f08 */
    s->fti_count++;                         /* bl 0x638dc @0x41f0c */
    if (s->free_tmp_item_inven)
        s->free_tmp_item_inven();
    else
        shop_free_tmp_item_inven(s);        /* u115: real @0x638dc */
    do_play(s, 0x1b, 0);                    /* movs r0,#0x1b; movs r1,#0;
                                             * bl 0x58a20 @0x41f10-14 */
}

/* Bloque comun del evento 0x14 confirmado @0x41f26..0x41f3a. */
static void forge_process_item(Shop *s)
{
    int x = s->screen_a - 0x5a;             /* ldr r0,[r3] @0x41f2a (slot
                                             * 0x79210) + subs #0x5a
                                             * @0x41f2e */
    int y = s->screen_b - 0x29;             /* ldr r1,[r3] @0x41f32 (slot
                                             * 0x79214) + subs #0x29
                                             * @0x41f34 */

    s->dpro_count++;                        /* bl 0x39e24 @0x41f36 */
    s->dpro_last_x = x;
    s->dpro_last_y = y;
    if (s->draw_process_item)
        s->draw_process_item(x, y);
}

/* drawBasePopup @ELF 0x2b2d8 (bl @0x41f3c, rama "otro" del dispatcher). */
static void forge_draw_base_popup(Shop *s)
{
    s->dbp_count++;
    if (s->draw_base_popup)
        s->draw_base_popup();
}

/* Cola de los eventos 0x15 de crystal/equip: setPopupType(0x14) + strh
 * en 0x10ea54 + strb 0 en 0x106754 (@0x41e8e..0x41ea4; el strh recibe
 * 0x8b desde la rama crystal via b 0x41dfe -> 0x41e9a y 0x8c desde la
 * rama equip @0x41e96). */
static void forge_craft_popup_confirm(Shop *s, int id)
{
    forge_set_popup_type(s, 0x14);          /* movs r0,#0x14 @0x41df2/
                                             * 0x41e8e; bl 0x29e14
                                             * @0x41df4/0x41e90 */
    s->g_10ea54 = (uint16_t)id;             /* movs r2,#0x8b/0x8c
                                             * @0x41dfa/0x41e96; strh
                                             * @0x41e9a (slot 0x79734) */
    s->g_106754 = 0;                        /* movs r2,#0 @0x41e9e; strb
                                             * @0x41ea2 (slot 0x79838) */
}

/* handleForge @ELF 0x41d30..0x41f40 (Ghidra 0x51d30): dispatcher de la
 * forja. push {r0,r1,r2,r4,r5,lr} @0x41d30 guarda param_1/param_2 y el
 * pop {r0,r1,r2,r4,r5,pc} @0x41f40 restaura param_1 en r0 (ret = type).
 * state = (s8)*(u8*)*(GOT 0x79558 -> 0x10e9d1) @0x41d34-3e; guard
 * unsigned cmp #5; bls @0x41d40-2. Switch __gnu_thumb1_case_uhi (bl
 * 0x6e9a4 @0x41d46) con tabla @0x41d4a = {6,0x1d,0x34,0x63,0xfb,0xb5}:
 * 0 soketting / 1 inchant / 2 crystal / 3 equip / 4 return / 5 melting. */
int shop_handle_forge(Shop *s, int type)
{
    unsigned state = (unsigned)(int)(int8_t)s->g_10e9d1;
                                            /* ldrsb r0,[r3,#0] @0x41d3e
                                             * (slot 0x79558) */

    if (state > 5)                          /* cmp r0,#5; bls @0x41d40-2 */
        return type;                        /* b 0x41f40 */
    switch (state) {                        /* tabla @0x41d4a */
    case 0:                                 /* 0x41d56 */
        shop_draw_forge_soketting(s);       /* bl 0x41a2c @0x41d56 */
        if (type == 0x13) {                 /* cmp r5,#0x13 @0x41d5a */
            forge_item_select_popup(s);     /* b 0x41ece */
            return type;                    /* b 0x41f40 */
        }
        if (type == 0x14) {                 /* cmp r5,#0x14 @0x41d60 */
            if ((int16_t)s->g_10ea54 == 0x83)
                                            /* ldrsh @0x41d7a (slot
                                             * 0x79734); cmp #0x83
                                             * @0x41d7c; beq 0x41d82 */
                forge_process_item(s);      /* b 0x41f26 */
            return type;                    /* b 0x41f40 */
        }
        if (type == 0) {                    /* cmp r5,#0 @0x41d64 */
            shop_forge_soketting_touch(s);  /* bl 0x381fc @0x41d6a */
            shop_forge_soketting_key(s);    /* bl 0x38138 @0x41d6e */
            return type;                    /* b 0x41f40 @0x41d72 */
        }
        forge_draw_base_popup(s);           /* b 0x41f3c: bl 0x2b2d8 */
        return type;
    case 1:                                 /* 0x41d84 */
        shop_draw_forge_inchant(s);         /* bl 0x41504 @0x41d84 */
        if (type == 0x13) {                 /* cmp r5,#0x13 @0x41d88 */
            forge_item_select_popup(s);     /* b 0x41ece */
            return type;
        }
        if (type == 0x14) {                 /* cmp r5,#0x14 @0x41d8e */
            if ((int16_t)s->g_10ea54 == 0x84)
                                            /* ldrsh @0x41da8; cmp #0x84
                                             * @0x41daa-c */
                forge_process_item(s);
            return type;
        }
        if (type == 0) {                    /* cmp r5,#0 @0x41d92 */
            shop_forge_enchant_touch(s);    /* bl 0x37f40 @0x41d98 */
            shop_forge_enchant_key(s);      /* bl 0x37d68 @0x41d9c */
            return type;                    /* b 0x41f40 @0x41da0 */
        }
        forge_draw_base_popup(s);
        return type;
    case 2:                                 /* 0x41db2 */
        shop_draw_forge_crystal_craft(s);   /* bl 0x382ec @0x41db2 */
        if (type == 0x14) {                 /* cmp r5,#0x14 @0x41db6 */
            if ((int16_t)s->g_10ea54 == 0x8b)
                                            /* ldrsh @0x41e06; cmp #0x8b
                                             * @0x41e08-c */
                forge_process_item(s);
            return type;
        }
        if (type == 0x15) {                 /* cmp r5,#0x15 @0x41dba */
            int idx;
                                            /* 0x41dce */
            shop_draw_craft_crystal_popup(s);
                                            /* bl 0x2f684 @0x41dce */
            shop_craft_item_popup_touch(s); /* bl 0x28344 @0x41dd2 */
            if (shop_craft_item_popup_key(s) == 0)
                                            /* bl 0x2b274 @0x41dd6; cmp
                                             * r0,#0; bne @0x41dda-c */
                return type;                /* b 0x41f40 @0x41dde */
            idx = (int8_t)s->g_10ea3d;      /* ldrsb @0x41de2-6 (slot
                                             * 0x796fc) */
            if (shop_get_check_craft_crystal(s, idx) != 0) {
                                            /* bl 0x283a0 @0x41de8; cmp
                                             * r0,#0; bne @0x41dec-ee */
                forge_craft_popup_confirm(s, 0x8b);
                                            /* setPopupType(0x14) +
                                             * strh 0x8b + strb 0 */
            }
            return type;                    /* b 0x41f40 @0x41df0 */
        }
        if (type == 0) {                    /* cmp r5,#0 @0x41dbe */
            shop_forge_crystal_craft_touch(s);
                                            /* bl 0x3883c @0x41dc4 */
            shop_forge_crystal_craft_key(s);
                                            /* bl 0x38720 @0x41dc8 */
            if (s->draw_cancel_button)      /* b 0x41e2a: bl 0x60bdc */
                s->draw_cancel_button();
            return type;                    /* b 0x41f40 @0x41e2e */
        }
        forge_draw_base_popup(s);
        return type;
    case 3:                                 /* 0x41e10 */
        shop_draw_forge_equip_craft(s);     /* bl 0x389c8 @0x41e10 */
        if (type == 0x14) {                 /* cmp r5,#0x14 @0x41e14 */
            if ((int16_t)s->g_10ea54 == 0x8c)
                                            /* ldrsh @0x41eac; cmp #0x8c
                                             * @0x41eae-b0 */
                forge_process_item(s);
            return type;
        }
        if (type == 0x15) {                 /* cmp r5,#0x15 @0x41e18 */
            int idx, id;
            const uint8_t *il;
                                            /* 0x41e30 */
            shop_draw_craft_item_popup(s);  /* bl 0x2f864 @0x41e30 */
            shop_craft_item_popup_touch(s); /* bl 0x28344 @0x41e34 */
            if (shop_craft_item_popup_key(s) == 0)
                                            /* bl 0x2b274 @0x41e38; cmp
                                             * r0,#0; bne @0x41e3c-e */
                return type;                /* b 0x41f40 @0x41e40 */
            idx = (int8_t)s->g_10ea3d;      /* ldrsb @0x41e48 (slot
                                             * 0x796fc via r5) */
            if (shop_get_check_craft_crystal(s, idx) != 0) {
                                            /* bl 0x283a0 @0x41e4a (quirk
                                             * del original, ver shop.h);
                                             * cmp r0,#0; bne @0x41e4e-50 */
                il = s->itemlist_10e9a5;    /* ldr r2 (slot 0x794c0)
                                             * @0x41e54-5a */
                if (il && il[idx] == 0)     /* ldrb r2,[r2,r3] @0x41e5c;
                                             * cmp #0; beq @0x41e5e-60;
                                             * sustitucion NULL del port */
                    return type;            /* b 0x41f40 @0x41e60 */
                id = s->al_recipes ?
                    (int)(int16_t)((const uint16_t *)
                                   (const void *)s->al_recipes)[idx] : 0;
                                            /* muls r3,r1,r3 (r1 = 0xe)
                                             * @0x41e64-6; ldrsh
                                             * r0,[r3,r2] @0x41e6a (slot
                                             * 0x79618); sustitucion NULL
                                             * del port */
                if (popup_check_full(s, id, 1) == 2) {
                                            /* movs r1,#1 @0x41e6c; bl
                                             * 0x65074 @0x41e6e; cmp
                                             * r0,#2; beq @0x41e72-4 */
                    forge_craft_popup_confirm(s, 0x8c);
                                            /* 0x41e8e..0x41ea4 */
                } else {
                    forge_popup_info(s, (const void *)0x7616a, 0xf03300,
                             1);
                                            /* KEY_STR_1989: r2 = 0x41e84
                                             * + W@0x41f5c (0x342e6)
                                             * @0x41e76-e2; [sp,4] = 1
                                             * @0x41e7e; [sp] = -1
                                             * @0x41e86; r3 = W@0x41f60
                                             * (0xf03300) @0x41e84; bl
                                             * 0x2b334 @0x41e88 */
                }
            }
            return type;                    /* b 0x41f40 @0x41e52 */
        }
        if (type == 0) {                    /* cmp r5,#0 @0x41e1c */
            shop_forge_equip_craft_touch(s);
                                            /* bl 0x38f90 @0x41e22 */
            shop_forge_equip_craft_key(s);  /* bl 0x38e5c @0x41e26 */
            if (s->draw_cancel_button)      /* 0x41e2a: bl 0x60bdc */
                s->draw_cancel_button();
            return type;                    /* b 0x41f40 @0x41e2e */
        }
        forge_draw_base_popup(s);
        return type;
    case 4:                                 /* 0x41f40: return directo */
        return type;
    default:                                /* case 5: 0x41eb4 */
        shop_draw_forge_melting(s);         /* bl 0x411b8 @0x41eb4 */
        if (type == 0x13) {                 /* cmp r5,#0x13; beq
                                             * 0x41ece @0x41eb8-ba */
            forge_item_select_popup(s);
            return type;
        }
        if (type == 0x14) {                 /* cmp r5,#0x14; beq
                                             * 0x41f1a @0x41ebc-e */
            if ((int16_t)s->g_10ea54 == 0x8a)
                                            /* ldrsh @0x41f20; cmp #0x8a
                                             * @0x41f22-4 */
                forge_process_item(s);
            return type;
        }
        if (type == 0) {                    /* cmp r5,#0; bne 0x41f3c
                                             * @0x41ec0-2 */
            shop_forge_melting_touch(s);    /* bl 0x391fc @0x41ec4 */
            shop_forge_melting_key(s);      /* bl 0x39130 @0x41ec8 */
            return type;                    /* b 0x41f40 @0x41ecc */
        }
        forge_draw_base_popup(s);
        return type;
    }
}

/* --- u25 utilidades A2 (TIENDA/ALQUIMIA/CRAFT) --- */

int shop_is_recipe_all(const Shop *s)
{
    const uint8_t *t;
    int i;

    t = s->recipe_all_110c50;
    if (!t)
        return 0;               /* sustitucion: NULL no dereferenceable */
    for (i = 0; i < 0x1e; i++) {
                                            /* movs r2,#0 @0x64fc2 */
        if (t[i] == 0)                      /* ldrb r0,[r3,r2] @0x64fc8 */
            return t[i];                    /* cmp #0; beq 0x64fd6
                                             * @0x64fca-c (bx lr con r0 =
                                             * el byte, siempre 0) */
    }
    return 1;                               /* movs r0,#1 @0x64fd4 (bucle
                                             * completo: cmp #0x1e; bne
                                             * @0x64fd0-2) */
}

void shop_init_using_crystal_slot_info(Shop *s)
{
    int16_t *p;

    p = s->crystal_slot_11c914;             /* ldr r3,[pc,#0xc] @0x65004 +
                                             * add r3,pc @0x650a + ldr
                                             * @0x650c (W@0x65014 = 0x14d76
                                             * -> GOT 0x79d84) */
    if (!p)
        return;                             /* sustitucion: NULL no
                                             * dereferenceable */
    p[0] = -1;                              /* movs r2,#1 + rsbs r2,r2,#0
                                             * @0x6506-8 -> -1; strh r2,
                                             * [r3] @0x650e */
    p[1] = -1;                              /* strh r2,[r3,#2] @0x6510 */
}

int shop_get_crystal_socket_count(const Shop *s, const void *item)
{
    const uint8_t *db;
    const uint8_t *p;
    int id, off, n, i, cnt, gem;

    p = (const uint8_t *)item;
    if (!p)
        return -1;                          /* subs r4,r0,#0; beq 0x643a8
                                             * @0x6436e-70 -> movs #1 +
                                             * rsbs @0x643a8-aa */
    db = (const uint8_t *)s->inv_itemdb;    /* ldr r3,[pc,#0x3c] @0x64372
                                             * + add r3,pc @0x64378 + ldr
                                             * @0x6437a (W@0x643b0 = 0x14f64
                                             * -> GOT 0x792e0) */
    if (!db)
        return -1;                          /* sustitucion: NULL no
                                             * dereferenceable */
    id = (int)(int16_t) * (const int16_t *)p;
                                            /* ldrsh r2,[r4,r1] @0x64376 */
    off = id * 9;                           /* lsls r1,r2,#3 + adds
                                             * r2,r1,r2 @0x6437c-80 */
    if ((uint8_t)db[off] > 0x10)
        return -1;                          /* ldrsb r0,[r2,r3] @0x64380 +
                                             * bl 0x63b3c @0x64382 ((u8)v
                                             * <= 0x10 -> 1: lsls #24/lsrs
                                             * #24 + cmp #0x10 + adcs
                                             * @0x63b3c-46); cmp #0; beq
                                             * 0x643a8 @0x64386-8 */
    n = (int)(int8_t)p[4];                  /* movs r2,#4 + ldrsb r2,
                                             * [r4,r2] @0x6438a-e */
    cnt = 0;                                /* movs r3,#0 @0x6438c */
    for (i = 0; i < n; i++) {               /* cmp r3,r2; blt 0x64394
                                             * @0x643a2-4 */
        gem = (int)(int16_t) * (const int16_t *)(p + 6 + 2 * i);
                                            /* movs r5,#6 + ldrsh r1,
                                             * [r4,r5] @0x64394-6 (r4 += 2
                                             * @0x6439a) */
        cnt += ((uint32_t) ~ (uint32_t)gem >> 31) & 1;
                                            /* mvns r1,r1 + lsrs r1,
                                             * r1,#0x1f @0x6439c-9e (1 sii
                                             * gem >= 0; -1 = vacio);
                                             * adds r0,r0,r1 @0x643a0 */
    }
    return cnt;                             /* pop @0x643ac */
}

void shop_item_reset(Shop *s)
{
    uint8_t *ca, *cb;
    const uint8_t *na, *nb;
    uint8_t *ra, *rb;
    int n, i;

    ca = s->reset_cnt_a;                    /* ldr r1,[pc,#0x60] @0x65f04 +
                                             * ldr r1,[r3,r2] @0x65f0a
                                             * (W@0x65f68 -> GOT 0x79750) */
    if (ca)
        *ca = 0;                            /* movs r2,#0 + strb r2,[r1]
                                             * @0x65f0c-10 */
    cb = s->reset_cnt_b;                    /* ldr r1,[pc,#0x58] @0x65f12
                                             * (W@0x65f6c -> GOT 0x79758) */
    if (cb)
        *cb = 0;                            /* strb r2,[r1] @0x65f16 */
    na = s->reset_n_a;                      /* ldr r1,[pc,#0x54] @0x65f18
                                             * (W@0x65f70 -> GOT 0x79b8c) */
    n = na ? (int)(int8_t)*na : 0;          /* ldrb r5,[r1] + lsls/asrs
                                             * @0x65f1c-24 */
    ra = (uint8_t *)s->reset_recs_a;        /* ldr r1,[pc,#0x54] @0x65f1e
                                             * (W@0x65f74 -> GOT 0x79754) */
    for (i = 0; i < n; i++) {               /* lsls/asrs r0 + cmp r0,r5;
                                             * blt @0x65f32-8 */
        if (ra)
            *(int16_t *)(ra + i * 0x6a) = -1;
                                            /* rsbs r4 -> -1 @0x65f0e +
                                             * strh r4,[r1] @0x65f2c
                                             * (adds r1,#0x6a @0x65f30) */
    }
    nb = s->reset_n_b;                      /* ldr r2,[pc,#0x3c] @0x65f3a
                                             * (W@0x65f78 -> GOT 0x79b90) */
    n = nb ? (int)(int8_t)*nb : 0;          /* ldrb r4 + lsls/asrs
                                             * @0x65f42-4a */
    rb = (uint8_t *)s->reset_recs_b;        /* ldr r2,[pc,#0x34] @0x65f44
                                             * (W@0x65f7c -> GOT 0x7975c) */
    for (i = 0; i < n; i++) {               /* cmp r1,r4; blt @0x65f5a-60 */
        if (rb)
            *(int16_t *)(rb + i * 0x6a) = -1;
                                            /* movs r0,#1 + rsbs @0x65f3c-e
                                             * + strh r0,[r2] @0x65f54
                                             * (adds r2,#0x6a @0x65f58) */
    }
}

int shop_get_item_id_in_shop(Shop *s, int p0, int p1)
{
    const uint8_t *stp, *db, *y;
    const uint8_t *base;
    int id, q, r4, r7, r6b, count, target, seen, i, v;

    if (p0 < 0)                             /* cmp r0,#0; bge 0x65de2
                                             * @0x65ddc-e0 */
        return -1;                          /* tail: ldr r3,[pc,#0x1c]
                                             * @0x65edc (literal 0x65efc =
                                             * 0xffff) + lsls/asrs
                                             * @0x65ede-e2 */
    stp = (const uint8_t *)s->gis_79318;    /* ldr r6,[r5,r3] @0x65de4
                                             * (W@0x65eec -> GOT 0x79318) */
    base = (stp && *(const void *const *)stp)
               ? (const uint8_t *)*(const void *const *)stp : 0;
                                            /* ldr r3,[r6] @0x65de6;
                                             * sustitucion: NULL ->
                                             * return -1 */
    if (!base)
        return -1;
    base += 0x90;                           /* adds r3,#0x90 @0x65de8 */
    id = (int)(int16_t) * (const int16_t *)base;
                                            /* ldrsh r0,[r3,r1] @0x65dec */
    q = id / 15;                            /* movs r1,#0xf + blx 0x6e9b8
                                             * @0x65dee-f0 (__aeabi_idiv,
                                             * veneer b 0x6f060) */
    r4 = (q + 1) * 15;                      /* adds r0,#1 @0x65df4 + lsls
                                             * r4,r0,#4 + subs r4,r4,r0
                                             * @0x65df6-8 */
    r7 = r4 + (s->get_random ? s->get_random(7) : 0);
                                            /* movs r0,#7 + bl 0x6baf4
                                             * @0x65dfa-fc; hook NULL ->
                                             * 0 (sustitucion) */
    r6b = s->get_random ? s->get_random(2) : 0;
                                            /* movs r0,#2 + bl 0x6baf4
                                             * @0x65e04-a */
    if (r7 > 0x63) {                        /* cmp r7,#0x63; bgt 0x65e2e
                                             * @0x65e10-12 */
        r7 = 0x63;                          /* movs r7,#0x63 @0x65e2e */
        r4 = 0x5a;                          /* movs r4,#0x5a @0x65e30 */
    } else {
        r4 = (id / 15) * 15;                /* ldrsh @0x65e14-6 + blx
                                             * idiv @0x65e1a + lsls #4 +
                                             * subs @0x65e1e-20 */
        r4 = r4 - r6b - 2;                  /* subs r4,r4,r6 @0x65e22 +
                                             * subs r4,#2 @0x65e24 */
        if (r4 == -1)                       /* mvns r3,r4 + asrs r3,#31 +
                                             * ands r4,r3 @0x65e26-2a */
            r4 = 0;
    }
    db = (const uint8_t *)s->inv_itemdb;    /* ldr r6,[r5,r3] @0x65e36
                                             * (W@0x65ef0 -> GOT 0x792e0) */
    y = (const uint8_t *)s->gis_y_795f0;    /* W@0x65ef8 = 0xfffff73c ->
                                             * GOT 0x795f0 */
    if (!db || !y)
        return -1;                          /* sustitucion: NULL no
                                             * dereferenceable */
    count = 0;                              /* adds r0,r3,#0 @0x65e3a */
    for (i = 0; i < 868; i++) {             /* ip = W@0x65ef4 = 0x5828;
                                             * cmp r3,ip; bne @0x65e74-6
                                             * (0x5828/0x1a = 868) */
        if ((int)(int8_t)db[i * 9] == p0 &&
            (int)(int8_t)db[i * 9 + 1] == p1) {
                                            /* ldrsb r6,[r2,r6] @0x65e44 +
                                             * cmp [sp,#8] @0x65e46-8 +
                                             * ldrsb [r2,#1] @0x65e4c + cmp
                                             * [sp,#0xc] @0x65e50-2 */
            v = (int)(int16_t) * (const int16_t *)(y + i * 0x1a + 6);
                                            /* ldr r1,[pc,#0xa0] @0x65e56
                                             * (r1 = *(r5+W) + r3) + movs
                                             * #6 + ldrsh @0x65e5c-e */
            if (r4 <= v && v <= r7)         /* cmp r4,r6; bgt + cmp
                                             * r7,r6; blt @0x65e62-8 */
                count = (uint16_t)(count + 1);
                                            /* adds r0,#1 + lsls/lsrs #16
                                             * @0x65e6a-e */
        }
    }
    if (count == 0)                         /* cmp r0,#0; beq 0x65edc
                                             * @0x65e7a-c */
        return -1;
    target = (s->get_random ? s->get_random((int)(int16_t)count) : 0) + 1;
                                            /* lsls/asrs r0 @0x65e7e-80 +
                                             * bl 0x6baf4 @0x65e82 + adds
                                             * #1 @0x65e88 */
    seen = 0;                               /* movs r2,#0 @0x65e8a */
    for (i = 0; i < 868; i++) {             /* lsls/asrs r5 + cmp r5,ip;
                                             * bne @0x65ed8-a */
        if ((int)(int8_t)db[i * 9] == p0 &&
            (int)(int8_t)db[i * 9 + 1] == p1) {
                                            /* ldrsb [r6] @0x65e9c + cmp
                                             * [sp,#8] + ldrsb [r6,#1]
                                             * @0x65ea4-6 + cmp [sp,#0xc] */
            v = (int)(int16_t) * (const int16_t *)(y + i * 0x1a + 6);
                                            /* ldrsh r5,[r1,r0] @0x65eb0 */
            if (r4 <= v && v <= r7) {       /* cmp r4,r5; bgt + cmp r7,
                                             * r5; blt @0x65eb2-8 */
                seen = (uint16_t)(seen + 1);
                                            /* adds r2,#1 + lsls/lsrs #16
                                             * @0x65eba-e */
                if ((int)(int16_t)seen == target)
                                            /* ldr r0,[sp,#4] + lsls/asrs
                                             * r5 + cmp @0x65ec0-8 */
                    return (int)(int16_t)i;
                                            /* 0x65ede: lsls/asrs r3
                                             * @0x65ede-e2 (r3 = i) */
            }
        }
    }
    return -1;                              /* tail 0x65edc */
}

/* =================== u302: shopItemSet @0x65f80 =================== */

/* Cuerpo comun de los 8 bloques inline del asm (A @0x66006, B1
 * @0x660cc, B2 @0x66190, B3 @0x66250, B4 @0x662ea, B5 @0x66398, B6
 * @0x66432, B7 @0x664c4): los 8 son IDENTICOS salvo la categoria y el
 * registro de presupuesto, hoisteado (sustitucion documentada; mismo
 * patron que el loop por caso de u141). Secuencia 1:1:
 *   id = getItemIdInShop(cat, 0) (bl 0x65dd0, p.ej. @0x66  2e); id < 0
 *   -> fuera (blt @0x66 36). Scan de duplicados: cnt = (s8)*cnt_ptr
 *   (ldrb + lsls/asrs @0x66 40-48), j = 0..cnt-1 (u8 con lsls/lsrs
 *   @0x66 60-6), (s16)rec[j][0] == id -> dup (ldrsh @0x66 56, movs
 *   r1,#1 @0x66 5e). dup -> fuera (bne @0x66 74). Presupuesto
 *   *budget > 0 (cmp/ble @0x66 76-8) Y decideRunByRandomRate(0x50)
 *   (bl 0x6bb80 @0x66 7c) == 0 -> TAIL @0x66552/62/72/82/92/a2/b2/c2:
 *   nivel = decide(0x50)==0 ? 2 : 1 (rsbs/adcs/adds @0x66558-c),
 *   presupuesto -= 1 (subs @0x6655e); si no nivel = 0 (movs r2,#0
 *   @0x66086). item_set(recs + (s8)idx*0x6a, id, nivel) (bl 0x64230
 *   @0x66098; muls #0x6a @0x6608e con (s8) del indice ANTES de
 *   incrementarlo: adds r4,#1 @0x66094 va despues del computo de r3);
 *   idx = (u8)(idx+1) (lsls/lsrs @0x6609e-a0); (*cnt_ptr)++ (ldrb/
 *   adds/strb @0x660a2-a6). cnt/recs NULL -> sin escritura
 *   (sustitucion documentada del grupo reset_*). */
static void shop_sis_block(Shop *s, uint8_t *cnt, uint8_t *recs,
                           int cat, int *budget, int *idx)
{
    int id, dup, level, n, j;

    if (!cnt || !recs)
        return;
    id = shop_get_item_id_in_shop(s, cat, 0);   /* bl 0x65dd0 */
    if (id < 0)
        return;
    n = (int)(int8_t)*cnt;                      /* ldrb + lsls/asrs */
    dup = 0;                                    /* movs r1,#0 */
    for (j = 0; (int)(int8_t)(uint8_t)j < n; j++) {
        if ((int)(int16_t) * (uint16_t *)(recs + j * 0x6a) == id)
            dup = 1;                            /* movs r1,#1 */
    }
    if (dup)
        return;                                 /* bne 0x660a8 */
    level = 0;                                  /* movs r2,#0 @0x66086 */
    if (*budget > 0 &&                          /* cmp #0; ble */
        (s->decide_rate ? s->decide_rate(0x50) : 0) == 0) {
                                                    /* bl 0x6bb80; bne 0x66086 */
        level = ((s->decide_rate ? s->decide_rate(0x50) : 0) == 0) ? 2 : 1;
                                                    /* tail 0x66552: rsbs/
                                                     * adcs/adds */
        *budget -= 1;                               /* subs r7/r6,#1 */
    }
    item_set(recs + (int)(int8_t)(uint8_t)*idx * 0x6a, id, level);
                                                    /* bl 0x64230 */
    *idx = (uint8_t)(*idx + 1);                     /* adds + lsls/lsrs */
    *cnt = (uint8_t)(*cnt + 1);                     /* ldrb/adds/strb */
}

/* shopItemSet @ELF 0x65f80..0x665e0 (u302). Repone el stock de la
 * tienda al agotarse (caller updateDrawWar/zone paso 7 @0x55854: bl
 * tras cmp r3,#0). GOT base r5 = W(0x66314) + pc 0x66000 = 0x79eb4
 * (misma zona u298/u301); slots via words relativos:
 *   0x66318 = 0xfffff89c -> GOT 0x79750 = reset_cnt_a (0x11d9ef)
 *   0x6631c = 0xfffff8a0 -> GOT 0x79754 = reset_recs_a (0x11d9f0)
 *   0x66320/0x665d8 = 0xfffff8a4 -> GOT 0x79758 = reset_cnt_b
 *     (0x11ccad)
 *   0x66324/0x665dc = 0xfffff8a8 -> GOT 0x7975c = reset_recs_b
 *     (0x11ccae)
 * (mismos slots que shopItemReset u25).
 * Prologo @0x65f80-0x66002: budget_w = getRandom(2) (bl 0x6baf4
 * @0x65f86 -> r7); 7 llamadas getfluctuantNumber(1) (bl 0x6bbd4):
 *   n1 = (u8)(fl+4) -> [sp+0x10] @0x65f98 (bound bloque A, (s8)
 *     re-cargado @0x65ff8-0x66002 -> [sp+0x34])
 *   n2 = (u8)(fl+4) -> [sp+0x14] @0x65fa6 (bound B1 @0x660be-8)
 *   n3 = (u8)(fl+4) -> [sp+0x18] @0x65fb4 (bound B2 @0x66182-8)
 *   n4..n7 = (u8)(fl+3) -> [sp+0x20/0x24/0x28/0x2c] @0x65fc2-fe
 *     (bounds B3/B4/B5/B6; B7 REUSA el bound de B6: [sp+0x14] no se
 *     re-carga entre 0x6642e y 0x66546)
 *   ( bound de A tambien se computa: (s8)n1 -> [sp+0x34] @0x66002 )
 * shopItemReset() (bl 0x65f00 @0x65fee). r6 = 0 @0x65ff6 (categoria
 * persistente entre bloques; default de los switch cuando el getRandom
 * cae fuera de los casos cubiertos).
 * Bloque A @0x66006-0x660bc (1 iteracion max: bound = (s8)getRandom(2)
 * <= 1): cat = (s8)getRandom(4); switch via jt de bytes EN 0x66018
 * (datos `08 02 04 06`, helper bl 0x6e990 @0x66014 con lr = 0x66018:
 * target = (lr&~1) + 2*tabla[cat] -> 0x66028/0x6601c/0x66020/0x66024
 * = movs r6,#0/1/2/3): MAPEO IDENTIDAD cat -> r6; (u8)cat > 3 ->
 * sin cambio (bhi 0x6602a). Luego cuerpo comun con budget_w (r7) y
 * recs_a (indice de colocacion r4, arranca 0 @0x65ffe y CONTINUA en
 * B1/B2). B1 @0x660cc: bound n2; cat = (s8)getRandom(3): 1 -> r6=5,
 * 2 -> r6=6, 0 -> r6=4 (beq-chain @0x660d6-e0). B2 @0x66190: bound
 * n3; cat = (s8)getRandom(2): 0 -> r6=7, 1 -> r6=8 (@0x6619a-a4).
 * @0x6623a-4c: budget_a = getRandom(2) (r6, SIN truncar (s8));
 * indice armaduras r4 = 0; bound B3 = (s8)n4 -> [sp+0x18].
 * B3 @0x66250: cat fijo 9; B4 @0x662ea: cat fijo 0xa, bound n5;
 * B5 @0x66398: cat fijo 0xb, bound n6 (pools 2a copia 0x665d8/dc);
 * B6 @0x66432: cat fijo 0xc, bound n7 -> [sp+0x14]; B7 @0x664c4:
 * cat fijo 0xd, bound = MISMO [sp+0x14] = (s8)n7. B3-B7: cuerpo
 * comun con budget_a (r6), recs_b (indice r4 armaduras, compartido
 * entre los 5 bloques). Contador de loop: armas [sp+0xc] u8,
 * armaduras r7 u8; comparacion (s8)contador < (s8)bound
 * (p.ej. @0x660b2-bc). Epilogo @0x665d2 (sin valor de retorno).
 * Hooks: fluctuant/decide_rate NULL -> 0 (determinista, patron
 * get_random). */
void shop_item_set(Shop *s)
{
    uint8_t *wcnt = s->reset_cnt_a;     /* 0x66318 -> GOT 0x79750 */
    uint8_t *acnt = s->reset_cnt_b;     /* 0x66320 -> GOT 0x79758 */
    uint8_t *wrecs = s->reset_recs_a;   /* 0x6631c -> GOT 0x79754 */
    uint8_t *arecs = s->reset_recs_b;   /* 0x66324 -> GOT 0x7975c */
    int n1, n2, n3, n4, n5, n6, n7;
    int budget_w, budget_a;
    int cat, widx, i;

    n1 = (uint8_t)((s->fluctuant ? s->fluctuant(1) : 0) + 4);
                                            /* bl 0x6bbd4 + adds #4 +
                                             * lsls/lsrs @0x65f8e-96 */
    n2 = (uint8_t)((s->fluctuant ? s->fluctuant(1) : 0) + 4);
                                            /* @0x65f9c-a4 */
    n3 = (uint8_t)((s->fluctuant ? s->fluctuant(1) : 0) + 4);
                                            /* @0x65faa-b2 */
    n4 = (uint8_t)((s->fluctuant ? s->fluctuant(1) : 0) + 3);
                                            /* @0x65fb8-c0 */
    n5 = (uint8_t)((s->fluctuant ? s->fluctuant(1) : 0) + 3);
                                            /* @0x65fc6-ce */
    n6 = (uint8_t)((s->fluctuant ? s->fluctuant(1) : 0) + 3);
                                            /* @0x65fd4-dc */
    n7 = (uint8_t)((s->fluctuant ? s->fluctuant(1) : 0) + 3);
                                            /* @0x65fe2-ea */
    shop_item_reset(s);                     /* bl 0x65f00 @0x65fee */
    budget_w = s->get_random ? s->get_random(2) : 0;
                                            /* bl 0x6baf4 @0x65f86 */
    cat = 0;                                /* movs r6,#0 @0x65ff6 */
    widx = 0;                               /* adds r4,r6,#0 @0x65ffe */
    for (i = 0; (int)(int8_t)(uint8_t)i < (int)(int8_t)n1; i++) {
                                            /* [sp+0x34] = (s8)n1
                                             * @0x66002; loop @0x660b2-bc */
        int r = (int)(int8_t)(s->get_random ? s->get_random(4) : 0);
                                            /* bl 0x6baf4 @0x66008 */
        if ((uint8_t)r <= 3u)               /* cmp #3; bhi @0x66010-12 */
            cat = r;                        /* jt identidad @0x66018 */
        shop_sis_block(s, wcnt, wrecs, cat, &budget_w, &widx);
    }
    for (i = 0; (int)(int8_t)(uint8_t)i < (int)(int8_t)n2; i++) {
                                            /* [sp+0x30] = (s8)n2
                                             * @0x660c8; loop @0x66176-80 */
        int r = (int)(int8_t)(s->get_random ? s->get_random(3) : 0);
                                            /* bl 0x6baf4 @0x660ce */
        if (r == 1)                         /* beq 0x660e4 */
            cat = 5;
        else if (r == 2)                    /* beq 0x660e8 */
            cat = 6;
        else if (r == 0)                    /* beq 0x660ec */
            cat = 4;
        shop_sis_block(s, wcnt, wrecs, cat, &budget_w, &widx);
    }
    for (i = 0; (int)(int8_t)(uint8_t)i < (int)(int8_t)n3; i++) {
                                            /* [sp+0x1c] = (s8)n3
                                             * @0x6618c; loop @0x6622e-8 */
        int r = (int)(int8_t)(s->get_random ? s->get_random(2) : 0);
                                            /* bl 0x6baf4 @0x66192 */
        if (r == 0)                         /* beq 0x661a4 */
            cat = 7;
        else if (r == 1)                    /* beq via 0x661a0 */
            cat = 8;
        shop_sis_block(s, wcnt, wrecs, cat, &budget_w, &widx);
    }
    budget_a = s->get_random ? s->get_random(2) : 0;
                                            /* bl 0x6baf4 @0x6623c ->
                                             * r6 @0x66244 */
    widx = 0;                               /* movs r4,#0 @0x66242 */
    for (i = 0; (int)(int8_t)(uint8_t)i < (int)(int8_t)n4; i++)
        shop_sis_block(s, acnt, arecs, 9, &budget_a, &widx);
                                            /* cat fijo 9 @0x66250 */
    for (i = 0; (int)(int8_t)(uint8_t)i < (int)(int8_t)n5; i++)
        shop_sis_block(s, acnt, arecs, 0xa, &budget_a, &widx);
                                            /* cat fijo 0xa @0x662ea */
    for (i = 0; (int)(int8_t)(uint8_t)i < (int)(int8_t)n6; i++)
        shop_sis_block(s, acnt, arecs, 0xb, &budget_a, &widx);
                                            /* cat fijo 0xb @0x66398 */
    for (i = 0; (int)(int8_t)(uint8_t)i < (int)(int8_t)n7; i++)
        shop_sis_block(s, acnt, arecs, 0xc, &budget_a, &widx);
                                            /* cat fijo 0xc @0x66432 */
    for (i = 0; (int)(int8_t)(uint8_t)i < (int)(int8_t)n7; i++)
        shop_sis_block(s, acnt, arecs, 0xd, &budget_a, &widx);
                                            /* cat fijo 0xd @0x664c4;
                                             * bound REUSA (s8)n7
                                             * ([sp+0x14] sin re-carga) */
}

/* =================== u26: popups crystal-equip =================== */

/* getMainInvenItemIndex @0x28334 (B2 de BRAVO: inven_get_main_item_index
 * en inventory.c, global 0x10eafc = inven_main_sel_ptr) y removeCopyItem
 * @0x62d60 / removeItemFromInven @0x6301c / resetMyStat @0x5d174 aun no
 * en el port. Definiciones WEAK en este TU para enlazar en solitario; al
 * fusionar la rama de BRAVO (o el port de las otras) ganan las strong. */
extern short *inven_main_sel_ptr;
extern int inven_get_main_item_index(void);
short *inven_main_sel_ptr __attribute__((weak));
__attribute__((weak)) int inven_get_main_item_index(void)
{
    if (!inven_main_sel_ptr)
        return 0;                       /* sustitucion: NULL -> idx 0 */
    return (int)*inven_main_sel_ptr;    /* ldrsh [r3,#0] @0x2833c */
}

/* removeItemFromInven @0x6301c (bl @0x2b794): u109 FUNCION REAL
 * inven_remove_item (inventory.c). El hook queda SOLO para el op CLI
 * legacy a2 (main.c); sin hook -> real. */
static void u26_remove_item_from_inven(Shop *s, int id, int n)
{
    s->rifn_count++;
    s->rifn_last_id = id;
    s->rifn_last_n = n;
    if (s->remove_item_from_inven)
        s->remove_item_from_inven(id, n);
    else
        (void)inven_remove_item(id, n);
}

/* removeCopyItem @0x62d60 (bl @0x2b826): u110 FUNCION REAL
 * inven_remove_copy_item (inventory.c). El hook queda SOLO para el op
 * CLI legacy a2 (main.c); sin hook -> real. Firma 1:1 (id, idx): en el
 * crystalEquipPopupSelect @0x2b826 el asm pasa r1 = (s8)*(u8*)0x10ea4e
 * (cursor aux del grid tab1, el mismo byte que selecciona la fuente
 * ctab @0x2b81c). */
static void u26_remove_copy_item(Shop *s, int id, int idx)
{
    s->rci_count++;
    s->rci_last_id = id;
    if (s->remove_copy_item)
        s->remove_copy_item(id, idx);
    else
        inven_remove_copy_item(id, idx);
}

/* resetMyStat @0x5d174 (bl @0x2b85a): hook con registro de la unidad. */
static void u26_reset_my_stat(Shop *s, const void *unit)
{
    s->rms_count++;
    s->rms_last_unit = unit;
    if (s->reset_my_stat)
        s->reset_my_stat(unit);
}

/* crystalExtractSelect @ELF 0x2b754..0x2b7be (Touch "extraer" del popup
 * crystal-equip). */
void shop_crystal_extract_select(Shop *s)
{
    int idx = inven_get_main_item_index();
                                            /* bl 0x28334 @0x2b758 */
    uint8_t *rec;
    int n, i;

    if (!s->items_123b4a)                   /* GOT 0x792e8 @0x2b75c-c4 */
        return;                             /* sustitucion: NULL -> no-op */
    rec = (uint8_t *)s->items_123b4a + (size_t)idx * 0x6a;
                                            /* ldrsh idx + lsls/movs
                                             * 0x6a/str... r3 += idx*0x6a
                                             * @0x2b768-70 */
    n = (int8_t)rec[4];                     /* ldrsb [r0,#4] @0x2b786-8a */
    for (i = 0; i < n; i++) {               /* cmp/ble @0x2b770-6 */
        int16_t gem = (int16_t)(rec[6 + 2 * i] |
                                (rec[7 + 2 * i] << 8));
                                            /* ldrsh [r3, r4] @0x2b776
                                             * (r4 = 2*i) */
        if (gem >= 0) {                     /* blt skip @0x2b77e */
            popup_put_item(s, gem, 1, 0);   /* r1 = 1, r2 = 0; bl 0x65178
                                             * @0x2b77a */
            rec[6 + 2 * i] = 0xff;          /* strh -1 @0x2b780 */
            rec[7 + 2 * i] = 0xff;
        }
    }
    {
        int id = 0;
        if (s->item_ptr)                    /* r3 = *(GOT 0x79624 =
                                            * 0x10ea58) @0x2b79a */
            id = (int16_t)*(const int16_t *)(const void *)s->item_ptr;
                                            /* ldrsh [r3,#0] @0x2b79a:
                                            * lee el (s16) BAJO de la
                                            * variable item_ptr[0] (1:1) */
        u26_remove_item_from_inven(s, id, 1);
                                            /* r1 = 1 (movs @0x2b790);
                                             * bl 0x6301c @0x2b794 */
    }
    forge_popup_info(s, (const void *)0x75d0a, 0xfff9d7, 1);
                                            /* r2 = 0x2b7ac + W@0x2b7c8
                                             * (0x3635e) = 0x75d0a;
                                             * W@0x2b7cc = 0xfff9d7;
                                             * [sp]=-1, [sp,4]=1;
                                             * bl 0x2b334 @0x2b7a8 */
    do_play(s, 0x1b, 0);                    /* movs r0,#0x1b; bl 0x58a20
                                             * @0x2b7b2 (r1 = 0) */
}

/* crystalEquipPopupSelect @ELF 0x2b7d0..0x2b862 (Touch "equipar gem" del
 * popup crystal-equip). */
void shop_crystal_equip_popup_select(Shop *s)
{
    int idx = inven_get_main_item_index();
                                            /* bl 0x28334 @0x2b7da */
    uint8_t *recs, *rec;
    int n, i, equip;

    equip = ((int8_t)s->g_10ea92 == 1);     /* ldrsb [r3] @0x2b7e4; cmp
                                             * #1 @0x2b7e8-e */
    if (equip)
        recs = s->equip_inv_11e872;         /* GOT 0x795c0 @0x2b7f0-6 */
    else
        recs = (uint8_t *)s->items_123b4a;  /* GOT 0x792e8 @0x2b7f8-fe */
    if (!recs)
        return;                             /* sustitucion: NULL -> no-op */
    rec = recs + (size_t)idx * 0x6a;        /* lsls/movs 0x6a @0x2b800-8 */
    n = (int8_t)rec[4];                     /* ldrsb @0x2b80a-e */
    for (i = 0; i < n; i++) {               /* cmp/ble @0x2b810 */
        int16_t gem = (int16_t)(rec[6 + 2 * i] |
                                (rec[7 + 2 * i] << 8));
                                            /* ldrsh [r3, r4] @0x2b812-8 */
        if (gem < 0) {                      /* bge siguiente @0x2b81a */
            int c = (int8_t)s->g_10ea4e;    /* ldrsb; *(GOT 0x796e8 ->
                                             * 0x10ea4e) @0x2b81c */
            uint8_t *ctab = (uint8_t *)s->items_120646 +
                            (size_t)c * 0x6a;
                                            /* r6 = c*0x6a; r0 = *(GOT
                                             * 0x79314 = 0x120646)
                                             * @0x2b81e (puede ser NULL,
                                             * se comprueba abajo) */
            int16_t cid;

            if (!s->items_120646)           /* sustitucion: NULL -> sin
                                             * escritura (el original
                                             * leeria basura) */
                continue;
            cid = (int16_t)(ctab[0] | (ctab[1] << 8));
                                            /* ldrh [r0, r6] @0x2b81e */
            rec[6 + 2 * i] = (uint8_t)(uint16_t)cid;
            rec[7 + 2 * i] = (uint8_t)((uint16_t)cid >> 8);
                                            /* strh cid @0x2b820 */
            u26_remove_copy_item(s, (int)cid, c);
                                            /* sxtb/sxth r0; r1 =
                                             * (s8)0x10ea4e (ldrb/lsls/
                                             * asrs @0x2b814-1a); bl
                                             * 0x62d60 @0x2b826 */
            forge_popup_info(s, (const void *)0x75d17, 0xfff9d7, 1);
                                            /* r2 = 0x2b82c + W@0x2b87c
                                             * (0x363eb) = 0x75d17;
                                             * W@0x2b880 = 0xfff9d7;
                                             * bl 0x2b334 @0x2b828 */
            break;                          /* b 0x2b848 @0x2b82e */
        }
    }
    if (equip && s->gis_79318) {            /* (s8)0x10ea92 == 1;
                                             * r3 = *(GOT 0x79318 ->
                                             * 0x11181c) @0x2b852 */
        u26_reset_my_stat(s, *(void *const *)s->gis_79318);
                                            /* ldr r0,[r3] @0x2b854;
                                             * bl 0x5d174 @0x2b85a */
    }
    do_play(s, 0x1b, 0);                    /* movs r0,#0x1b; bl 0x58a20
                                             * @0x2b85e (r1 = 0) */
}

/* ============ u27: crystalEqupInvenQuestionPopup touch/key ============ */

/* helper usable-record @ELF 0x64320..0x64364: 1 si el record de equip
 * tiene id valido, tipo equipable y algun socket vacio. */
static int u27_rec_usable(const Shop *s, const uint8_t *rec)
{
    int id, n, j;

    if (!rec)                               /* subs r0,#0 beq @0x64324-6 */
        return 0;
    id = (int16_t)(rec[0] | (rec[1] << 8)); /* ldrsh [r4,#0] @0x6432a */
    if (id < 0)                             /* cmp r2,r0 blt @0x6432e-30 */
        return 0;
    if (!s->inv_itemdb)                     /* sustitucion: itemdb NULL */
        return 0;
    {
        const uint8_t *db = (const uint8_t *)s->inv_itemdb;
                                            /* *(0x792e0) @0x6433a */
        if (item_check_equip(
                (unsigned char)db[id * 9]) == 0)
                                            /* ldrsb [r2,r3] @0x6433c;
                                             * bl 0x63b3c @0x6433e; beq */
            return 0;
    }
    n = (int8_t)rec[4];                     /* movs r2,#4; ldrsb @0x64346-8 */
    for (j = 0; j < n; j++) {               /* cmp r3,r2 blt @0x6435a-c */
        int gem = (int16_t)(rec[6 + 2 * j] |
                            (rec[7 + 2 * j] << 8));
                                            /* adds r4,#2; ldrsh [r4,#4]
                                             * @0x6434e-2 */
        if (gem < 0)                        /* cmp r1,#0 blt @0x64354-6 */
            return 1;                       /* movs r0,#1 @0x64362 */
    }
    return 0;                               /* movs r0,#0 @0x6435e */
}

/* bloque REBUILD comun (region A del touch @0x2ad48-c4 y camino c==0
 * de la key @0x2aea2-28): reconstruye la lista de records utiles. */
static void u27_rebuild(Shop *s)
{
    uint8_t *buf;
    int i;

    if (s->free_tmp_item_inven)
        s->free_tmp_item_inven();           /* bl 0x638dc @0x2ad48 */
    else
        shop_free_tmp_item_inven(s);        /* u115: real @0x638dc */
    s->g_10ea4f = 0;                        /* strb r7(0) @0x2ad52 */
    s->ceq_cnt_11c941 = 0;                  /* strb r6(0) @0x2ad5a */
    s->ceq_size_11c940 = 0x70;              /* strb r0(0x70) @0x2ad5e */
    buf = s->alloc_1acb0 ? s->alloc_1acb0(0x70) : NULL;
                                            /* r0 = 0x70; blx 0x1acb0
                                             * @0x2ad60 */
    s->ceq_buf_11c93c = buf;                /* str r0 @0x2ad6c */
    s->ceq_buf_11c948 = buf;                /* str r0 @0x2ad74 */
    if (!buf || !s->equip_inv_11e872)
        return;                             /* sustitucion: NULL -> sin
                                             * fill ni scan */
    for (i = 0; i < (int8_t)s->ceq_size_11c940; i++)
        buf[i] = 0xff;                      /* strb r2(0xff),[r3,r7]
                                             * @0x2ad7a-c */
    for (i = 0; i < 8; i++) {               /* cmp r6,#8 bne @0x2adbe-c0 */
        const uint8_t *rec = s->equip_inv_11e872 + (size_t)i * 0x6a;
                                            /* r0 = 0x6a*i + 0x11e872
                                             * @0x2ad94-a0 */
        s->ceq_pt_count++;                  /* bl 0x64320 @0x2ada2 */
        if (u27_rec_usable(s, rec) != 0) {  /* cmp r0,#0 beq @0x2ada6-8 */
            int cnt = (int8_t)s->ceq_cnt_11c941;
                                            /* ldrsb [r2,r3] @0x2adae */
            buf[cnt] = (uint8_t)i;          /* strb r7,[r2,r3] @0x2adb2 */
            s->ceq_cnt_11c941 = (uint8_t)(cnt + 1);
                                            /* ldrb/adds #1/strb
                                             * @0x2adb6-ba */
        }
    }
    forge_set_popup_type(s, 0x11);          /* movs r0,#0x11; bl 0x29e14
                                             * @0x2adc4 */
}

/* crystalEqupInvenQuestionPopupTouch @ELF 0x2ad0c..0x2ae2a. */
void shop_crystal_equip_inven_question_popup_touch(Shop *s)
{
    const uint8_t *t;
    const void *area;
    int tx, ty;

    if (!s->touch_1066d0)                   /* getTouchEvent bl 0x22e24
                                             * @0x2ad10 (AVISO: slot
                                             * siempre valido) */
        return;
    t = s->touch_1066d0;
    tx = (int)((const uint32_t *)t)[0];     /* ldr r0,[r6] @0x2ad2e */
    ty = (int)((const uint32_t *)t)[1];     /* ldr r1,[r6,#4] @0x2ad30 */
    area = s->get_popup_area ? s->get_popup_area() : 0;
                                            /* bl 0x277bc @0x2ad16 */
    if (t[0x10] != 0)                       /* readyTouchPress bl 0x22d60
                                             * @0x2ad1c; cmp r7,#0; beq
                                             * @0x2ad26-8 (procede con 0) */
        return;
    if (!area)
        return;                             /* sustitucion: area NULL ->
                                             * ninguna region */
    {
        const int32_t *a = (const int32_t *)area;
        int hit;

        hit = shop_touch_in_box(s, tx, ty, a[8], a[9], a[0xc], a[0xd]);
                                            /* region A: r2 = area[0x20],
                                             * r3 = area[0x24], sp =
                                             * area[0x30], sp,4 =
                                             * area[0x34] @0x2ad2c-40;
                                             * bl 0x22fac */
        if (hit != 0) {                     /* cmp r0,#0 beq @0x2ad44-6 */
            u27_rebuild(s);
            s->g_10ea92 = 1;                /* movs r2,#1; strb @0x2adc8-
                                             * fa (GOT 0x796e4) */
            return;
        }
        hit = shop_touch_in_box(s, tx, ty, a[0xa], a[0xb], a[0xc],
                                a[0xd]);
                                            /* region B: r2 = area[0x28],
                                             * r3 = area[0x2c] @0x2add0-e0 */
        if (hit != 0) {                     /* subs r7,r0,#0 beq
                                             * @0x2ade4-6 */
            forge_get_item_list(s, 0xb);    /* movs r0,#0xb; bl 0x643b4
                                             * @0x2ade8-ea */
            forge_set_popup_type(s, 0x11);  /* bl 0x29e14 @0x2adf0 */
            s->g_10ea92 = 2;                /* movs r2,#2 @0x2adf6-fa */
            return;
        }
        hit = shop_touch_in_box(s, tx, ty, a[2] + a[4] - 0x19,
                                a[3] + 8, 0x28, 0x28);
                                            /* region C: r2 = area[8] +
                                             * area[0x10] - 0x19, r3 =
                                             * area[0xc] + 8, sp = sp,4 =
                                             * 0x28 @0x2adfe-12 */
        if (hit != 0) {                     /* cmp r0,#0 beq @0x2ae16-8 */
            forge_set_popup_type(s, 0);     /* adds r0,r7,#0 (r7 = 0 del
                                             * gate); bl 0x29e14 @0x2ae1a-c */
            do_play(s, 0x1c, 0);            /* movs r0,#0x1c; bl 0x58a20
                                             * @0x2ae20-4 (r1 = r7 = 0) */
        }
    }
}

/* crystalEqupInvenQuestionPopupKey @ELF 0x2ae4c..0x2af48. */
void shop_crystal_equip_inven_question_popup_key(Shop *s)
{
    const unsigned char *draw_flag = s->bkey_1066f8;
                                            /* *(GOT 0x79254 = 0x1066f8)
                                             * @0x2ae54-6 */
    const int *key_global = s->keycode_1066f4;
                                            /* *(GOT 0x79258 = 0x1066f4)
                                             * @0x2ae54-62 */
    int key;

    if (!draw_flag || !key_global)
        return;                             /* sustitucion: NULL -> no-op */
    if (*draw_flag == 0)                    /* ldrb; cmp #0; beq
                                             * @0x2ae56-5c */
        return;
    key = *key_global;                      /* ldr r3,[r3] @0x2ae62 */
    if (key == 0x34 || key == 0x36
        || key == -3 || key == -4) {        /* adds r2,r3,#3 bgt /
                                             * adds #4 bge / cmp 0x34 /
                                             * cmp 0x30 / cmp 0x35 /
                                             * cmp 0x36 @0x2ae64-8c */
        s->g_10ede0 ^= 1;                   /* ldrb r2,[r3]; eors r2,r1;
                                             * strb @0x2ae8e-96 (GOT
                                             * 0x79238 = 0x10ede0) */
        return;
    }
    if (key == 0x35 || key == -5) {         /* beq 0x35 @0x2ae86; adds
                                             * r3,#5 bne @0x2ae72-6 */
        int c = s->g_10ede0;                /* ldrb r6,[r3] @0x2ae9c */
        if (c != 0) {                       /* cmp r6,#0 bne @0x2ae9e-a0 */
            if (c != 1)                     /* cmp r6,#1 bne @0x2af2a-2c */
                return;
            forge_get_item_list(s, 0xb);    /* movs r0,#0xb; bl 0x643b4
                                             * @0x2af2e-30 */
            forge_set_popup_type(s, 0x11);  /* bl 0x29e14 @0x2af36 */
            s->g_10ea92 = 2;                /* movs r2,#2 @0x2af3c-fa */
            return;
        }
        u27_rebuild(s);
        s->g_10ea92 = 1;                    /* movs r2,#1 @0x2af24-fa */
        return;
    }
    if (key == 0x30 || key == -0x10) {      /* beq 0x30 @0x2ae80; adds
                                             * r2,#0x10 beq @0x2ae6e-70 */
        forge_set_popup_type(s, 0);         /* movs r0,#0; bl 0x29e14
                                             * @0x2af44-6 */
    }
}

/* ---- unidad 28: gemShopTouch @ELF 0x3fe44..0x3ffde (Ghidra 0x4fe44).
 * drawGemShop @0x3fc30 es render-only (0x61670/0x6c278/0x61964/0x69240/
 * 0x69736/0x69228/0x61e82/0x3fb10): NO portado en sesion [G] (regla 4). */

static const int32_t u28_strs_default[6] = {
    0x7593a, 0x75958, 0x75976, 0x75994, 0x759b2, 0x759d1
};                                          /* tabla .rodata 0x7cda0
                                             * (class names Java), copiada
                                             * a stack @0x3fe66-70 */

void shop_gem_shop_touch(Shop *s)
{
    const uint8_t *t;
    const int32_t *box, *btn;
    int32_t strs[6];
    int tx, ty, idx, i;

    if (!s->touch_1066d0)                   /* getTouchEvent bl 0x22e24
                                             * @0x3fe48 (AVISO: slot
                                             * siempre valido) */
        return;
    t = s->touch_1066d0;
    box = s->get_box_ui_info ? s->get_box_ui_info() : 0;
                                            /* bl 0x28cf4 @0x3fe4e (r7) */
    btn = s->get_button_ui_info ? s->get_button_ui_info() : 0;
                                            /* bl 0x28d64 @0x3fe54
                                             * (sp+0x10) */
    for (i = 0; i < 6; i++) {               /* ldm/stm copia 0x7cda0 ->
                                             * sp+0x18 @0x3fe5c-70 */
        strs[i] = s->gem_strs_7cda0[i] ? s->gem_strs_7cda0[i]
                                       : u28_strs_default[i];
    }
    if ((uint8_t)t[0x10] != 0)              /* readyTouchPress bl 0x22d60
                                             * @0x3fe74 (1 <=> byte!=0);
                                             * cmp #0; beq @0x3fe78-7e */
        return;
    tx = (int)((const uint32_t *)t)[0];     /* ldr r0,[r5] @0x3feb0 */
    ty = (int)((const uint32_t *)t)[1];     /* ldr r1,[r5,#4] @0x3fe8e */
    for (idx = 0; ; idx++) {                /* head 0x3fe8a; incr @0x3fe84 */
        int bx, by, hit;
        int b0 = btn ? btn[0] : 0;          /* sustitucion: btn NULL ->
                                             * campos 0 (asm deref sin
                                             * check); indices int =
                                             * byte/4: [r4]=0, [r4,#4]=1,
                                             * [r4,#0xc]=3, [r4,#0x10]=4,
                                             * [r4,#0x1c]=7, [r4,#0x20]=8 */
        int b4 = btn ? btn[1] : 0;
        int bc = btn ? btn[3] : 0;
        int b10 = btn ? btn[4] : 0;
        int b1c = btn ? btn[7] : 0;
        int b20 = btn ? btn[8] : 0;

        bx = bc + (idx & 1) * (b0 + (b1c >> 1));
                                            /* asrs r2,#1 @0x3fe90; muls
                                             * @0x3fea4; add @0x3feb2 */
        by = b10 + (((int8_t)(uint8_t)idx) >> 1) * b20;
                                            /* (idx<<24)>>a25 @0x3fea6-aa;
                                             * muls @0x3feb8; add @0x3fec4 */
        hit = shop_touch_in_box(s, tx, ty, bx, by, b0, b4);
                                            /* bl 0x22fac @0x3feca (sp =
                                             * btn[0], sp,4 = btn[4]) */
        if (hit != 0) {                     /* adds r3,r0,#0; beq
                                             * @0x3fece-d2 */
            int sel, total;
            s->select_index_10ea98 = idx;   /* setSelectIndex bl 0x28d70
                                             * @0x3fed4 (r0 = idx) */
            total = s->gem_money_110ae8;    /* *(GOT 0x79400 -> 0x110ae8);
                                             * ldr r4,[r3] @0x3fedc */
            sel = s->select_index_10ea98;   /* getSelectIndex bl 0x28d80
                                             * @0x3fede */
            total += s->gem_prices_1066eb[sel];
                                            /* ldr r3,[pc] -> GOT 0x79414
                                             * -> 0x1066eb; ldr [r0,r3]
                                             * @0x3fee6-8 (r0 = sel*4);
                                             * sel 0..5 del bucle, el asm
                                             * no clampa */
            if (total > 0x3e8) {            /* 0xfa<<2 = 0x3e8; cmp; ble
                                             * @0x3fef0-2 */
                forge_popup_info(s, (const void *)0x76692, 0xf03300, 1);
                                            /* r0=0, r1=rsbs -1 @0x3fef8-fa,
                                             * msg 0x3ff02 (add r2,pc =
                                             * 0x76692 KEY_STR_2043), color
                                             * 0x3ff04, sp[0] = -1, sp[4] =
                                             * 1; bl 0x2b334 @0x3ff06 */
                return;                     /* b 0x3ffdc @0x3ff0a */
            }
            sel = s->select_index_10ea98;   /* getSelectIndex @0x3ff0c */
            if (s->gem_open_activity) {
                s->gem_open_activity(strs[sel], sel);
                                            /* r4 = [sp+0x18 + sel*4]
                                             * @0x3ff10-14; r1 = getSelect
                                             * @0x3ff16; bl 0x1c8c4
                                             * @0x3ff1e (helper JNI) */
            }
            return;                         /* b 0x3ffdc @0x3ff22 */
        }
        if (idx == 5)                       /* cmp #5; bne @0x3ff24-6 */
            break;
    }
    /* Sin hit en idx 0..5 (@0x3ff28): esquina sup-dcha. */
    {
        int b0 = box ? box[0] : 0;          /* ldr r2,[r7] @0x3ffae */
        int b8 = box ? box[2] : 0;          /* ldr r4,[r7,#8] @0x3ffb0
                                             * (byte 8 = int idx 2) */
        int bx = (b0 >> 1) + b8 - 0x14;     /* asrs #1 + add + subs #0x14
                                             * @0x3ffb4-bc */
        if (shop_touch_in_box(s, tx, ty, s->area_1ec190 - 0x1f, 0,
                              0x1f, 0x1f) != 0) {
                                            /* r2 = *(0x1ec190) via GOT
                                             * 0x791f8; subs #0x1f; sp =
                                             * sp,4 = 0x1f; by = r3 = 0;
                                             * bl 0x22fac @0x3ff3a */
            int a = (int8_t)s->gem_req_a_7cdb9;
                                            /* ldrsb [r4] @0x3ff4c (GOT
                                             * 0x79888 -> 0x7cdb9) */
            int b = (int8_t)s->gem_req_b_7cdb8;
                                            /* ldrsb [r5] @0x3ff54 (GOT
                                             * 0x79884 -> 0x7cdb8) */
            if (a != -1 || b != -1) {       /* adds #1; bne @0x3ff4e-50 /
                                             * @0x3ff56-8 */
                if ((uint8_t)s->gem_req_b_7cdb8 == 2) {
                                            /* ldrb [r5]; cmp #2; bne
                                             * @0x3ff68-70 */
                    set_game_play_status(s, 2);
                                            /* movs r0 pasa (s8)B[0] = 2;
                                             * bl 0x22850 @0x3ff72 */
                    set_game_status_game_playing(s, a);
                                            /* r0 = (s8)A[0] @0x3ff76-8; bl
                                             * 0x4a8c4 @0x3ff7a */
                    if (a == 5 && s->gis_79318) {
                                            /* ldrsb; cmp #5; bne
                                             * @0x3ff7e-84 */
                        if (s->gem_set_unit_status) {
                            s->gem_set_unit_status(
                                *(void *const *)s->gis_79318, 4);
                                            /* r3 literal -> GOT 0x79318;
                                             * ldr r0,[r3] @0x3ff8c; movs
                                             * r1,#4; bl 0x58df0 @0x3ff8e */
                        }
                    }
                } else if (b == 4) {        /* cmp r0,#4; bne @0x3ff94-6 */
                    set_game_play_status(s, 4);
                                            /* bl 0x22850 @0x3ff98 (p==4 ->
                                             * setUnitStatus interno del
                                             * helper 0x32850) */
                    if (s->change_in_game_menu)
                        s->change_in_game_menu(a, 1);
                                            /* r0 = (s8)A[0] @0x3ff9c-8;
                                             * movs r1,#1; bl 0x2cbb0
                                             * @0x3ffa2 */
                }
            } else {
                set_game_play_status(s, 2); /* movs r0,#2; bl 0x22850
                                             * @0x3ff5a-c */
                set_game_status_game_playing(s, 1);
                                            /* movs r0,#1; bl 0x4a8c4
                                             * @0x3ff60-2 */
            }
            s->gem_req_b_7cdb8 = 0xff;      /* movs r3,#0xff; strb [r5]
                                             * @0x3ffa6-a8 */
            s->gem_req_a_7cdb9 = 0xff;      /* strb [r4] @0x3ffaa */
            return;                         /* b 0x3ffdc @0x3ffac */
        }
        if (shop_touch_in_box(s, tx, ty, bx, 0, 0xc8, 0x28) != 0) {
                                            /* by = r3 = 0 (resto del probe
                                             * anterior); sp = 0xc8; sp,4 =
                                             * 0x28; bl 0x22fac @0x3ffc2 */
            if (s->s2_10e988_0 == 0) {      /* ldrb [r3] @0x3ffce (GOT
                                             * 0x79740 -> 0x10e988); cmp
                                             * #0; bne @0x3ffd0-2 */
                if (s->change_in_game_menu)
                    s->change_in_game_menu(0x21, 1);
                                            /* movs r0,#0x21; movs r1,#1;
                                             * bl 0x2cbb0 @0x3ffd4-8 */
            }
        }
    }
}

/* ====== freeTmpItemInven @ELF 0x638dc..0x6391a + getItemListFromData
 * @ELF 0x6392c..0x639a4 (u115) ==========================================
 *
 * freeTmpItemInven @0x638dc (GOT base r4 = add r4,pc @0x638e0/0x638fe
 * + W 0x6391c/0x63924; slots @0x796e0 -> 0x11c948, @0x79608 ->
 * 0x11c93c, @0x79630 -> 0x11c944, @0x79634 -> 0x11c938):
 *   bloque A @0x638e2-fa: r4 = *(0x796e0) = &var48; r3 = *r4;
 *   cmp 0 / beq @0x638e8 -> si var48 != 0: r3 = *(0x79608) = &var3c;
 *   r0 = *r3 (ldr @0x638f0); var48 = r0 (str [r4] @0x638f2);
 *   MC_knlFree(r0) bl 0x6bfc4 @0x638f4; var48 = 0 (str @0x638fa).
 *   OJO 1:1: libera *(0x11c93c), no *(0x11c948); 0x11c93c queda sin
 *   poner a 0 (dangling, igual que el binario).
 *   bloque B @0x63902-18: r4 = *(0x79630) = &var44; mismo patron:
 *   si var44 != 0: var44 = *(0x11c938) (str @0x63910); free @0x63912;
 *   var44 = 0 @0x63918. 0x11c938 queda sin poner a 0.
 *
 * getItemListFromData @0x6392c (r0 = id, guardado [sp,#4] @0x63930;
 * GOT base r4 = add r4,pc @0x63938 pc 0x6393c + W 0x16578 @0x639a8 =
 * 0x79eb4):
 *   @0x63932: bl 0x638dc (libera los 2 buffers previos).
 *   @0x6393a-40: *(u8*)*(GOT 0x79638 -> 0x10ea4f) = 0 (cursor otro).
 *   @0x63942-8: *(u8*)*(GOT 0x796d8 -> 0x11c941) = 0 (count).
 *   @0x6394a-e: *(u8*)*(GOT 0x796dc -> 0x11c940) = 0x60 (cap 96).
 *   @0x6393e/50: r0 = 0xc0; blx 0x1acb0 MC_knlMalloc (0xc0 = 96*s16).
 *   @0x63954-62: var38 (GOT 0x79634) = arr; var44 (GOT 0x79630) = arr
 *   (el MISMO puntero en las dos vars).
 *   @0x63964-78: fill: for (i = 0; (s8)*0x11c940 > (s16)i; i++)
 *   arr16[i] = -1 (movs r1,#1; rsbs r1,r1,#0 @0x63956-8; strh
 *   @0x6396c; ldrsb cap @0x63970; lsls/asrs #0x10 @0x63972-4; cmp/
 *   bgt @0x63976-8).
 *   @0x6397a-a2: scan de la tabla *(GOT 0x79d78) = 0xcb7dc (.data,
 *   17 records de 4 bytes: +0 group s16, +2 itemId u16; VOLCADA DEL
 *   BINARIO); r3 = 0..0x44 paso 4 (cmp #0x44 / bne @0x639a0-2 =
 *   exactamente 17 iteraciones); r4 = (s16)rec[0] (ldrsh [r1,r5],
 *   r5 = 0 @0x63984) vs r5 = [sp,#4] el id COMPLETO de 32 bits (ldr
 *   @0x63986; cmp @0x63988) -> mismo quirk que u114: id 0x10001 no
 *   matchea aunque (short)id caiga en rango. Match @0x6398c-9c:
 *   idx = (s8)*0x11c941 (ldrsb @0x6398e); val = (u16)rec[2] (ldrh
 *   [r1,#2] @0x63990); arr16[idx] = val (ldr r1,[r2] = var44 actual
 *   @0x63992; lsls r4,#1 @0x63994; strh @0x63996) SIN check de
 *   capacidad (17 records < 96, inalcanzable); count++ (ldrb/adds/
 *   strb @0x63998-9c).
 *   Retorno: pop {r0,r1,r2,...} restaura r0 = arg (retorno basura,
 *   el resultado se lee por las globals).
 *
 * Las vars son el MISMO BSS que las vistas de u24/u25/u27 (tab_11c948,
 * ceq_buf_11c93c/11c948, ceq_size_11c940, ceq_cnt_11c941/g_11c941,
 * g_11c938/g_11c944, g_10ea4f): cada escritura mantiene sincronizadas
 * todas las vistas del campo duplicado. Caller: runResult @0x262ec
 * bl 0x6392c @0x266cc (rama C==2 tienda, via hook on_ui); los bl
 * 0x638dc portados (@0x41f0c u24, @0x2ad48/@0x2aea2 u27, ...) caen a
 * la real si el hook legacy no esta puesto. */

static const int16_t SHOP_ITEM_LIST_FROM_DATA_TAB[17][2] = {
    {0, 768}, {0, 769}, {0, 770}, {0, 771}, {0, 772}, {0, 773}, {0, 777},
    {1, 778}, {1, 779}, {1, 780}, {1, 781},
    {2, 778}, {2, 779}, {2, 780}, {2, 781}, {2, 782}, {2, 783}
};

static void shop_knl_free(Shop *s, void *p)
{
    if (s->gil_free)
        s->gil_free(p);                     /* bl 0x6bfc4 @0x638f4/@0x63912 */
    else
        free(p);
}

void shop_free_tmp_item_inven(Shop *s)
{
    if (s->ceq_buf_11c948 != NULL) {        /* ldr r3,[r4]; cmp; beq
                                             * @0x638e4-8 (var48) */
        s->tab_11c948 = s->ceq_buf_11c93c;  /* str r0,[r4] @0x638f2 */
        s->ceq_buf_11c948 = s->ceq_buf_11c93c;
        shop_knl_free(s, s->ceq_buf_11c93c);
        s->tab_11c948 = NULL;               /* str r3(0),[r4] @0x638fa */
        s->ceq_buf_11c948 = NULL;
    }
    if (s->g_11c944 != 0) {                 /* ldr r3,[r4]; cmp; beq
                                             * @0x63902-6 (var44) */
        s->g_11c944 = s->g_11c938;          /* str r0,[r4] @0x63910 */
        shop_knl_free(s, (void *)s->g_11c938);
        s->g_11c944 = 0;                    /* str r3(0),[r4] @0x63918 */
    }
}

void shop_get_item_list_from_data(Shop *s, int id)
{
    int16_t *arr;
    int i, off;

    shop_free_tmp_item_inven(s);            /* bl 0x638dc @0x63932 */
    s->g_10ea4f = 0;                        /* strb r5(0) @0x63940 */
    s->g_11c941 = 0;                        /* strb r5(0) @0x63948 */
    s->ceq_cnt_11c941 = 0;
    s->ceq_size_11c940 = 0x60;              /* movs r3,#0x60; strb @0x6394e */
    arr = s->alloc_1acb0 ? s->alloc_1acb0(0xc0) : malloc(0xc0);
                                            /* movs r0,#0xc0 @0x6393e;
                                             * blx 0x1acb0 @0x63950 */
    s->g_11c938 = (intptr_t)arr;            /* str r0,[r3] @0x6395c */
    s->g_11c944 = (intptr_t)arr;            /* str r0,[r2] @0x63962 */
    s->tab_11c948 = (const uint8_t *)arr;
    s->ceq_buf_11c948 = (uint8_t *)arr;
    for (i = 0; (int8_t)s->ceq_size_11c940 > (int16_t)i; i++)
        arr[i] = -1;                        /* rsbs r1,#0; strh @0x6396c */
    for (off = 0; off != 0x44; off += 4) {  /* cmp #0x44; bne @0x639a0-2 */
        const int16_t *rec =
            SHOP_ITEM_LIST_FROM_DATA_TAB[off / 4];

        if ((int)rec[0] == id) {            /* ldrsh r4 + cmp r4,r5
                                             * @0x63984-8 (id completo) */
            int idx = (int8_t)s->g_11c941;  /* ldrsb [r6] @0x6398e */
            int val = rec[1] & 0xffff;      /* ldrh [r1,#2] @0x63990 */

            ((int16_t *)(intptr_t)s->g_11c944)[idx] = (int16_t)val;
                                            /* strh [r1,r4] @0x63996 */
            s->g_11c941 = (uint8_t)(idx + 1);
                                            /* ldrb/adds #1/strb @0x63998-9c */
            s->ceq_cnt_11c941 = s->g_11c941;
        }
    }
}

void shop_get_item_list(Shop *s, int n)
{
    const uint8_t *cntp, *recs, *db, *flagp, *skill, *cards;
    uint8_t *buf;
    int i, k, cnt, cardn, id, type, flag = 0, sl, add;

    shop_free_tmp_item_inven(s);            /* bl 0x638dc @0x643ba */
    s->g_10ea4f = 0;                        /* strb r5(0) @0x643c8 (GOT
                                             * 0x79638 -> 0x10ea4f) */
    s->g_11c941 = 0;                        /* strb r5(0) @0x643d0 (GOT
                                             * 0x796d8 -> 0x11c941) */
    s->ceq_cnt_11c941 = 0;
    s->ceq_size_11c940 = 0x70;              /* movs r0,#0x70 + strb
                                             * @0x643d4 (GOT 0x796dc) */
    buf = s->alloc_1acb0 ? s->alloc_1acb0(0x70) : malloc(0x70);
                                            /* movs r0,#0x70 @0x643d0 +
                                             * blx 0x1acb0 @0x643d6 */
    s->ceq_buf_11c93c = buf;                /* str r0,[r3] @0x643e0 (GOT
                                             * 0x79608 -> 0x11c93c) */
    s->ceq_buf_11c948 = buf;                /* str r0,[r2] @0x643ea (GOT
                                             * 0x796e0 -> 0x11c948) */
    s->tab_11c948 = buf;
    for (i = 0; (int8_t)s->ceq_size_11c940 > (int16_t)i; i++)
        buf[i] = 0xff;                      /* movs r1,#0xff + ldr r2,
                                             * [r4] + strb @0x643f2-6;
                                             * bound (s8)*0x11c940 leido
                                             * por iteracion @0x643fa */
    if ((unsigned)n > 0xe)                  /* ldr r7,[sp] + cmp #0xe +
                                             * bls 0x6440c / b 0x64a10
                                             * @0x64404-0a */
        return;
    cntp = s->ds_cnt_p0;                    /* GOT 0x792e4 -> 0x123b49 */
    recs = s->items_123b4a;                 /* GOT 0x792e8 -> 0x123b4a */
    db = (const uint8_t *)s->inv_itemdb;    /* GOT 0x792e0 -> 0xeeaf0 */
    flagp = s->gil_flag_11c5a1;             /* GOT 0x794a4 -> 0x11c5a1 */
    skill = s->gil_skill_11c37f;            /* GOT 0x795ec -> 0x11c37f */
    cards = s->ds_cnt_p2;                   /* GOT 0x794b0 -> 0x120645 */
    if (n == 9) {
        /* caso 9: sin main-inven, llena indices 0..cardn-1 @0x644f8-
         * 0x6450a; cardn = (s8)*(GOT 0x794b0 -> 0x120645) @0x64500. */
        cardn = cards ? (int)(int8_t)*cards : 0;
                                            /* sustitucion: NULL no
                                             * dereferenceable */
        for (k = 0; k < cardn; k++) {       /* cmp (s8)k, n @0x64502-8 */
            buf[(int8_t)s->g_11c941] = (uint8_t)k;
                                            /* ldrsb idx @0x644e4 + ldr
                                             * buf @0x644e6 + strb r3
                                             * @0x644e8 */
            s->g_11c941 = (uint8_t)(s->g_11c941 + 1);
                                            /* ldrb/adds #1/strb
                                             * @0x644ea-f2 */
            s->ceq_cnt_11c941 = s->g_11c941;
        }
        return;                             /* b 0x64a10 @0x6450a */
    }
    if (!cntp || !recs)
        return;                             /* sustitucion: NULL no
                                             * dereferenceable */
    cnt = (int)(int8_t)*cntp;               /* ldrsb r7,[r0] del check
                                             * @0x64a04-6 y similares */
    if ((n <= 8 || n == 13) && !db)
        return;                             /* sustitucion: los casos
                                             * 0..8 y 13 leen ITEM_DATA */
    if (n == 3 || n == 4) {
        if (!flagp)
            return;                         /* sustitucion */
        flag = (n == 3) ? (int)(int8_t)*flagp
                        : (int)*flagp;      /* ldrsb @0x645ce (caso 3) /
                                             * ldrb @0x646ac (caso 4) */
        if (n == 4 && flag != 0 && flag != 1 && flag != 2)
            return;                         /* cmp #1/bne 0x6479e +
                                             * cmp #2/beq @0x64726-a4 */
        if (n == 4 && !skill)
            return;                         /* sustitucion */
    }
    for (i = 0; i < cnt; i++) {             /* un loop por caso en el
                                             * asm; hoisteado aqui */
        const uint8_t *rec = recs + 0x6a * i;
                                            /* adds r2,#0x6a por iter */
        add = 0;
        id = (int)(int16_t)(rec[0] | (rec[1] << 8));
                                            /* ldrsh r1,[r2,#0] */
        type = db[id * 9];                  /* ldrsb/ldrb [r1+r7] con
                                             * r1 = id*9 (lsls #3 + adds
                                             * @0x64516-8); indexado con
                                             * el id tal cual, como en
                                             * item_check_block_socket
                                             * (id negativo cae antes de
                                             * la tabla, sin guard en el
                                             * asm) */
        switch (n) {
        case 0:                             /* loop @0x6450c-0x64546 */
            add = ((int8_t)type == 0xe);    /* ldrsb + cmp #0xe
                                             * @0x6451e-22 */
            break;
        case 1:                             /* loop @0x64548-0x64582 */
            add = ((int8_t)type == 0xb);    /* cmp #0xb @0x6455c */
            break;
        case 2:                             /* loop @0x64584-0x645c0 */
            add = ((unsigned)((type & 0xff) - 0xf) <= 1);
                                            /* ldrb + subs #0xf + cmp
                                             * #1 + bhi (unsigned)
                                             * @0x64596-9c */
            break;
        case 3:                             /* loops @0x645de-0x6461c
                                             * (flag==2) y @0x6462c-0x6466a */
            if (item_get_weapon_type(id) == 0) {
                                            /* bl 0x63894 @0x645e4/e32 +
                                             * cmp #0/bne @0x645e8-a */
                if (flag == 2)
                    add = ((unsigned)((type & 0xff) - 7) <= 1);
                                            /* ldrb + subs #7 + cmp #1
                                             * + bhi (unsigned)
                                             * @0x645fa-600 */
                else
                    add = ((unsigned)((type & 0xff) - 7) > 1);
                                            /* bls 0x6465e (unsigned)
                                             * @0x6464c-e */
            }
            break;
        case 4:                             /* loops @0x646be-0x64712
                                             * (flag==0), @0x64738-0x6478c
                                             * (flag==1), @0x647b0-0x647de
                                             * (flag==2) */
            if (flag == 0) {
                sl = (int)(int8_t)skill[0x42];
                                            /* movs r0,#0x42 + ldrsb
                                             * @0x646c0-c4 */
                if (sl > 0)                 /* cmp #0 + ble 0x646ec
                                             * @0x646ca-cc */
                    add = ((type & 0xff) <= 9 &&
                           (1u << (type & 0xff)) & 0x20f);
                                            /* ldrb + cmp #9/bhi
                                             * @0x646d8-dc + ldrsb +
                                             * movs r0,#1 + lsls + ldr
                                             * 0x20f (@0x64978) + tst
                                             * @0x646de-e8 */
                else
                    add = ((int8_t)type == 9);
                                            /* ldrsb + cmp #9/bne
                                             * @0x646f6-fa */
            } else if (flag == 1) {
                sl = (int)(int8_t)skill[0x44];
                                            /* movs r0,#0x44 + ldrsb
                                             * @0x6473a-e */
                if (sl > 0)
                    add = ((type & 0xff) <= 9 &&
                           (1u << (type & 0xff)) & (0x9c << 2));
                                            /* 0x270 @0x64752-62 */
                else
                    add = ((int8_t)type == 9);
                                            /* @0x64772-6 */
            } else {
                add = ((int8_t)type == 9);  /* @0x647c2-6 */
            }
            break;
        case 5:                             /* loop @0x64828-0x64862 */
            add = ((int8_t)type == 0xa);    /* cmp #0xa @0x6483c */
            break;
        case 6:                             /* loop @0x64864-0x6489e */
            add = ((int8_t)type == 0xc);    /* cmp #0xc @0x64878 */
            break;
        case 7:                             /* loop @0x647ec-0x64826 */
            add = ((int8_t)type == 0xd);    /* cmp #0xd @0x64800 */
            break;
        case 8:                             /* loop @0x644a0-0x644d2 */
            add = (item_check_equip(type) != 0);
                                            /* ldrsb + bl 0x63b3c
                                             * @0x644ae-b4 */
            break;
        case 10:                            /* loop @0x648a0-0x648d6 */
            add = (item_check_block_socket(rec) != 0);
                                            /* adds r0 = i*0x6a + bl
                                             * 0x642d0 @0x648a6-ae */
            break;
        case 11:                            /* loop @0x648ec-0x64922 */
            add = (item_check_empty_socket(
                       (unsigned char *)(uintptr_t)rec) != 0);
                                            /* bl 0x64320 @0x648fa */
            break;
        case 12:                            /* loop @0x64938-0x64986 */
            add = (shop_get_crystal_socket_count(s, rec) > 0);
                                            /* bl 0x6436c @0x64946 +
                                             * cmp #0/ble @0x6494a-c */
            break;
        case 13:                            /* loop @0x6499c-0x649de */
            add = ((int8_t)rec[0xc] <= 0xe &&
                   (type & 0xff) <= 0x10);
                                            /* movs r1,#0xc + ldrsb +
                                             * cmp #0xe/bgt @0x6499e-a2
                                             * + ldrb + cmp #0x10/bhi
                                             * @0x649b6-ba */
            break;
        case 14:                            /* loop @0x649e0-0x64a0e */
            add = (((unsigned)(rec[0] | (rec[1] << 8)) - 0x31b) &
                   0xffff) <= 1;
                                            /* ldrh [r2] + ldr r6
                                             * constante -0x31b @0x649e2
                                             * + adds + lsls/lsrs #16 +
                                             * cmp #1/bhi @0x649e6-ec */
            break;
        }
        if (add) {
            buf[(int8_t)s->g_11c941] = (uint8_t)i;
                                            /* ldrsb idx @0x644ba +
                                             * ldr buf @0x644bc + strb
                                             * @0x644be */
            s->g_11c941 = (uint8_t)(s->g_11c941 + 1);
                                            /* ldrb/adds #1/strb
                                             * @0x644c0-c4 */
            s->ceq_cnt_11c941 = s->g_11c941;
        }
    }
}

/* =====================================================================
 * u-BM5.76 — drawGemShop @0x3fc30 + drawGameUIGemItemBoxIphone @0x3fb10
 * + drawCrystalEqupInvenQuestionPopup @0x28078 (cierra los 2 ultimos
 * FALTANTES del censo; trazado fresco capstone, contratos §30/§31 con
 * 3 erratas corregidas — ver shop.h). RENDER-ONLY: solo dibujo y
 * lecturas de layout/globales; hooks NULL = solo registro.
 * ===================================================================== */

/* T_GEMS = *(GOT 0x79454) = .data 0xba994 (word a word @0xba994..a8). */
static const int32_t gemshop_t_gems[6] = {
    10, 22, 35, 62, 125, 260,
};

/* T_PRICES = *(GOT 0x798b4) = .data 0xba970 (bytes @0xba970..93,
 * stride 6). */
static const char gemshop_t_prices[6][6] = {
    "0.99", "1.99", "2.99", "4.99", "9.99", "19.99",
};

/* Lectura de campo del area/popup con hook NULL -> 0 (sustitucion
 * documentada en §29.2: el asm dereferencia sin check). */
static int gemshop_area(const void *a, int off)
{
    return a ? *(const int32_t *)((const char *)a + off) : 0;
}

/* drawGameUIGemItemBoxIphone @0x3fb10 (288 B, dynsym 0x3fb11):
 * (x=r0, y=r1, w=r2, h=r3, idx=[sp]) — el 6º arg no se lee. */
void shop_draw_gem_item_box_iphone(Shop *s, int x, int y, int w, int h,
                                   int idx)
{
    char *tmp = s->inv_namebuf;       /* r5 = *(GOT 0x7922c)
                                             * @0x3fb58-76 */
    int atlas = s->inv_assets ?
        *(const int32_t *)((const char *)s->inv_assets + 0x114) : 0;
                                            /* slot 0x792d4 (W 0x3977c +
                                             * pc 0x3fb58); r3 = *(G)+
                                             * 0xfc; img = [r3,#0x18]
                                             * @0x3fb4e-5c */

    if ((uint32_t)idx > 5)                  /* cmp #5; bhi @0x3fb1e-20 */
        return;
    if (s->draw_game_ui_box)                /* bl 0x61670 @0x3fb2e:
                                             * [sp]=0, [sp,4]=0xb */
        ds_ui_box(s, x, y, w, h, 0, 0xb);
    if (s->grp_set_color)                   /* ldr r0,W@0x3fc04 (=0xd3f39)
                                             * @0x3fb32-4 */
        inv_set_color(s, 0xd3f39);
    if (s->grp_fill_box)                    /* bl 0x69370 @0x3fb4a:
                                             * r0=x+3, r1=y+3, r2=r3=0x12,
                                             * [sp]=0, [sp,4]=2 */
        inv_fill_box(s, x + 3, y + 3, 0x12, 0x12, 0, 2);
    ds_image_full(s, atlas, x + 2, y + 2, 0, 0);
                                            /* bl 0x6964a @0x3fb62: r3=0,
                                             * [sp]=0 (idx NO selecciona
                                             * sprite, 4º arg = 0) */
    if (s->grp_set_color)                   /* W@0x3fc10 (=0xffbe31)
                                             * @0x3fb66-8 */
        inv_set_color(s, 0xffbe31);
    if (tmp)                                /* sprintf blx 0x1ad34
                                             * @0x3fb82: "%d Gems"
                                             * @0x76603 (W@0x3fc18 + pc
                                             * 0x3fb82), T_GEMS[idx] */
        sprintf(tmp, "%d Gems", gemshop_t_gems[idx]);
    if (s->gl_draw_string)                  /* bl 0x6c414 @0x3fb92:
                                             * r1=x+0x28, r2=y+0xc, r3=3 */
        ds_str(s, tmp, x + 0x28, y + 0xc, 3);
    if (s->grp_set_color)                   /* W@0x3fc1c (=0x27887c)
                                             * @0x3fb96-8 */
        inv_set_color(s, 0x27887c);
    if (s->grp_fill_box)                    /* bl 0x69370 @0x3fbb2:
                                             * r1=y+h-0x13 (adds r4,r4,r3
                                             * @0x3fba2 + subs #0x13
                                             * @0x3fba6), r2=w-6, r3=0x10,
                                             * [sp]=0, [sp,4]=2 */
        inv_fill_box(s, x + 3, y + h - 0x13, w - 6, 0x10, 0, 2);
    if (s->grp_set_color)                   /* W@0x3fc04 (0xd3f39 otra vez)
                                             * @0x3fbb6-8 */
        inv_set_color(s, 0xd3f39);
    if (s->gl_draw_string)                  /* bl 0x6c414 @0x3fbca:
                                             * "Price" @0x75c1f (W@0x3fbbc
                                             * + pc), r1=x+0xa, r2=y+h-0x1e
                                             * (subs #0xb @0x3fbbe
                                             * ENCadenado al -0x13;
                                             * ERRATA (a) de §30.2), r3=3 */
        ds_str(s, "Price", x + 0xa, y + h - 0x1e, 3);
    if (s->grp_set_color)                   /* W@0x3fc10 (0xffbe31)
                                             * @0x3fbce-d0 */
        inv_set_color(s, 0xffbe31);
    if (tmp)                                /* sprintf @0x3fbe8: "$ %s"
                                             * @0x7668d (W@0x3fc28 + pc
                                             * 0x3fbe2), T_PRICES+idx*6
                                             * (muls r2,r3,#6 @0x3fbda +
                                             * adds r2,r2,r3 @0x3fbe6;
                                             * T_PRICES = *(0x798b4)
                                             * @0x3fbdc-e4) */
        sprintf(tmp, "$ %s", gemshop_t_prices[idx]);
    if (s->gl_draw_string)                  /* bl 0x6c414 @0x3fbfa:
                                             * r1=x+w-0x12 (adds r6,r6,r0
                                             * @0x3fbf2 + subs #0x12),
                                             * r2=y+h-0x1e (r4), r3=5 */
        ds_str(s, tmp, x + w - 0x12, y + h - 0x1e, 5);
}

/* drawGemShop @0x3fc30 (532 B, dynsym 0x3fc31): (char* key). */
void shop_draw_gem_shop(Shop *s, const char *key)
{
    const void *b = s->get_box_ui_info ? s->get_box_ui_info() : 0;
                                            /* bl 0x28cf4 @0x3fc36 (r4) */
    const void *p = s->get_button_ui_info ? s->get_button_ui_info() : 0;
                                            /* bl 0x28d64 @0x3fc3c
                                             * ([sp,0x10]) */
    int sel = s->select_index_10ea98;       /* bl 0x28d80 @0x3fc42
                                             * ([sp,0x14]; reader de
                                             * 0x10ea98, §29.2) */
    int bx = gemshop_area(b, 8);            /* r0 = [r4,#8] @0x3fc52 */
    int by = gemshop_area(b, 0xc);          /* r1 = [r4,#0xc] @0x3fc48 */
    int bw = gemshop_area(b, 0);            /* r2 = [r4] @0x3fc4a */
    int bh = gemshop_area(b, 4);            /* r3 = [r4,#4] @0x3fc4c */
    int p0 = gemshop_area(p, 0);            /* P[0] = cell w */
    int p4 = gemshop_area(p, 4);            /* P[4] = cell h */
    int p10 = gemshop_area(p, 0x10);        /* P[0x10] = grid y0 */
    int p1c = gemshop_area(p, 0x1c);        /* P[0x1c] = col-gap base */
    int p20 = gemshop_area(p, 0x20);        /* P[0x20] = row pitch */
    int atlas = s->inv_assets ?
        *(const int32_t *)((const char *)s->inv_assets + 0x114) : 0;
                                            /* W@0x3fe14 (=0xfffff420 ->
                                             * slot 0x792d4) + pc 0x3fc9e;
                                             * r3 = *(G)+0xfc, img =
                                             * [r3,#0x18] @0x3fc9c-a6 */
    int count = s->gem_money_110ae8;        /* *(0x110ae8) via slot
                                             * 0x79400 (W 0xfffff54c)
                                             * @0x3fd3e + ldr [r4] @0x3fd7c */
    char *tmp = s->inv_namebuf;       /* r7 = *(GOT 0x7922c)
                                             * (W 0xfffff378) @0x3fd38 */
    int flag = s->s2_10e988_0;              /* (u8)*0x10e988 via slot
                                             * 0x79740 (W 0xfffff88c)
                                             * @0x3fd2a-34 */
    int cx = bx + (bw >> 1);                /* asrs r2,#1 + adds r3 @0x3fd46-8
                                             * (recalculado igual en la
                                             * rama flag!=0 @0x3fdb8-c) */
    int i;

    if (s->draw_game_ui_box)                /* bl 0x61670 @0x3fc58:
                                             * [sp]=0, [sp,4]=9 */
        ds_ui_box(s, bx, by, bw, bh, 0, 9);
    if (s->draw_game_ui_box)                /* @0x3fc72: r0=bx+5, r1=by+
                                             * 0x2d, r2=bw-0xa, r3=bh-0x49,
                                             * [sp]=0, [sp,4]=0xa */
        ds_ui_box(s, bx + 5, by + 0x2d, bw - 0xa, bh - 0x49,
                            0, 0xa);
    if (s->gl_set_font_type)                /* movs r0,#2; bl 0x6c278
                                             * @0x3fc76-8 */
        ds_font(s, 2);
    if (s->draw_game_ui_width_box)          /* bl 0x61964 @0x3fc8c:
                                             * r0=bx+4, r1=by+8, r2=0xb4,
                                             * r3=0, [sp]=0x11 */
        ds_ui_width_box(s, bx + 4, by + 8, 0xb4, 0, 0x11);
    if (s->grp_set_scale)                   /* movs r0,#3; bl 0x69240
                                             * @0x3fc92-4 */
        inv_set_scale(s, 3);
    s->gdx_count++;                         /* bl 0x69736 @0x3fcb0:
                                             * r1=bx+0x12, r2=by+0x11,
                                             * r3=4, [sp]=0, [sp,4]=0 */
    s->gdx_last[0] = atlas;
    s->gdx_last[1] = bx + 0x12;
    s->gdx_last[2] = by + 0x11;
    s->gdx_last[3] = 4;
    s->gdx_last[4] = 0;
    s->gdx_last[5] = 0;
    if (s->grp_draw_image_ex)
        s->grp_draw_image_ex(atlas, bx + 0x12, by + 0x11, 4, 0, 0);
    if (s->grp_set_color)                   /* W@0x3fe18 (=0xadc6bd)
                                             * @0x3fcb4-6 */
        inv_set_color(s, 0xadc6bd);
    if (s->draw_thick_string)               /* bl 0x61e82 @0x3fcc6:
                                             * r0=key ([sp,0xc]), r1=bx+
                                             * 0x69, r2=by+0x12, r3=4 */
        ds_thick_string(s, key, bx + 0x69, by + 0x12, 4);
    for (i = 0; i < 6; i++) {               /* r7=0..5 @0x3fcce-d2 */
        int cellx = gemshop_area(p, 0xc) +
                    (i & 1) * (p0 + (p1c >> 1));
                                            /* ands r3,r7 / asrs r1,#1 /
                                             * muls @0x3fcd0-dc */
        int celly = p10 + (i >> 1) * p20;   /* asrs r3,r7,#1 / muls
                                             * @0x3fce2-e8 */

        shop_draw_gem_item_box_iphone(s, cellx, celly, p0, p4, i);
                                            /* bl 0x3fb10 @0x3fcf8: r2=P[0]
                                             * (vivo desde 0x3fcd2), r3=P[4]
                                             * ([r5,#4] @0x3fcf4), [sp]=i */
        if (i == sel) {                     /* cmp r7,r1 @0x3fcfe */
            s->gabx_count++;                /* bl 0x617a4 @0x3fd1e: r0=
                                             * cellx-2, r1=celly-2, r2=
                                             * P[0]+4, r3=P[4]+4, [sp]=0,
                                             * [sp,4]=0xc */
            s->gabx_last[0] = cellx - 2;
            s->gabx_last[1] = celly - 2;
            s->gabx_last[2] = p0 + 4;
            s->gabx_last[3] = p4 + 4;
            s->gabx_last[4] = 0;
            s->gabx_last[5] = 0xc;
            if (s->draw_game_ui_active_box_ex)
                s->draw_game_ui_active_box_ex(cellx - 2, celly - 2,
                                              p0 + 4, p4 + 4, 0, 0xc);
        }
    }
    if (s->draw_cancel_button)              /* bl 0x60bdc @0x3fd26 */
        s->draw_cancel_button();
    if (s->grp_set_alpha)                   /* movs r0,#0x96; bl 0x69230
                                             * @0x3fd4e (flag==0) /
                                             * @0x3fdbe (!=0) */
        inv_set_alpha(s, 0x96);
    if (s->grp_set_color)                   /* W@0x3fe28 (=0x709f70)
                                             * @0x3fd52-4 / @0x3fdc2-4 */
        inv_set_color(s, 0x709f70);
    s->gdb_count++;                         /* bl 0x69468 @0x3fd6c:
                                             * r0=cx+0x50, r1=by+0xc
                                             * (r5 = [r4,#0xc] @0x3fd2e),
                                             * r2=0xc8, r3=0x1a, [sp]=1,
                                             * [sp,4]=2 (igual @0x3fddc) */
    s->gdb_last[0] = cx + 0x50;
    s->gdb_last[1] = by + 0xc;
    s->gdb_last[2] = 0xc8;
    s->gdb_last[3] = 0x1a;
    s->gdb_last[4] = 1;
    s->gdb_last[5] = 2;
    if (s->grp_draw_box)
        s->grp_draw_box(cx + 0x50, by + 0xc, 0xc8, 0x1a, 1, 2);
    if (tmp) {                              /* sprintf blx 0x1ad34
                                             * @0x3fd82 / @0x3fdf2:
                                             * getLocalizedString("Gem")
                                             * bl 0x1cc74 @0x3fd74 ("Gem"
                                             * @0x7660b, W@0x3fe2c + pc
                                             * 0x3fd76), fmt "%s: %d"
                                             * @0x75e46 (W@0x3fe30 + pc
                                             * 0x3fd82), count = [r4] */
        const char *gem = s->get_localized_string ?
            s->get_localized_string("Gem") : "Gem";
                                            /* NULL -> la clave como
                                             * texto (sustitucion §29.2) */
        sprintf(tmp, "%s: %d", gem, count);
    }
    if (s->grp_set_color)                   /* W@0x3fe34 (=0xffbe31)
                                             * @0x3fd86-8 / @0x3fdf6-8 */
        inv_set_color(s, 0xffbe31);
    if (flag == 0) {                        /* cmp r1,#0; bne @0x3fd42-4 */
        int icon = s->forge_grp_792bc ?
            *(const int32_t *)((const char *)s->forge_grp_792bc +
            0x80) : 0;                      /* slot 0x792bc (W 0xfffff408
                                             * @0x3fd9c); r3 = *(G2)+4,
                                             * img = [r3,#0x7c] @0x3fda2-aa
                                             * (G2+0x80) */
        if (s->gl_draw_string)              /* bl 0x6c414 @0x3fd98:
                                             * r1=cx-0xa, r2=by+0x11, r3=0 */
            ds_str(s, tmp, cx - 0xa, by + 0x11, 0);
        ds_image_full(s, icon, cx + 0xaa, by + 0xf, 2, 0);
                                            /* bl 0x6964a @0x3fdb2:
                                             * r1=cx+0xaa, r2=by+0xf,
                                             * r3=2, [sp]=0 (r5=[sp,0x10]
                                             * = flag = 0) */
    } else {
        if (s->gl_draw_string)              /* bl 0x6c414 @0x3fe06:
                                             * r1=cx (r6, SIN -0xa),
                                             * r2=by+0x11, r3=1 — sin
                                             * icono */
            ds_str(s, tmp, cx, by + 0x11, 1);
    }
}

/* drawCrystalEqupInvenQuestionPopup @0x28078 (296 B, dynsym 0x28079),
 * sin args. Caller: handleItemInvenPopup bl @0x3e51e. */
void shop_draw_crystal_equip_inven_question_popup(Shop *s)
{
    const void *q = s->get_popup_info ? s->get_popup_info() : 0;
                                            /* bl 0x2785c @0x2807c
                                             * ([sp,0x18]) */
    const void *a = s->get_popup_area ? s->get_popup_area() : 0;
                                            /* bl 0x277bc @0x28082 (r4) */
    const char *qtxt = q ? (const char *)q + 0x88 : 0;
                                            /* adds r3,#0x88 @0x2808a;
                                             * el puntero SE USA como
                                             * string (ERRATA (c)) */
    int color6;

    if (q == NULL || qtxt == NULL)          /* cmp r3,#0; beq @0x2808e-90
                                             * (sustitucion documentada:
                                             * hook NULL -> sin dibujo; el
                                             * asm con Q=0 crasheria en el
                                             * ldr [r0,#8] @0x28094) */
        return;
    color6 = *(const int32_t *)((const char *)q + 0x84);
                                            /* adds r0,#8 + ldr [r0,#0x7c]
                                             * @0x280e6-e8 (word@(Q+0x84),
                                             * 7º arg de drawSimpleText) */
    if (s->draw_game_ui_box)                /* bl 0x61670 @0x280a6:
                                             * r0=A[8], r1=A[0xc], r2=A[0x10],
                                             * r3=A[0x14], [sp]=0, [sp,4]=1 */
        ds_ui_box(s, gemshop_area(a, 8), gemshop_area(a, 0xc),
                            gemshop_area(a, 0x10), gemshop_area(a, 0x14),
                            0, 1);
    ds_image_full(s, s->forge_grp_792bc ?
                  *(const int32_t *)((const char *)s->forge_grp_792bc +
                  0x44) : 0,                /* ldr r5,[W 0x51214 + pc]
                                             * -> 0x792bc; img = [r5,#0x44]
                                             * @0x280ae-b4 */
                  gemshop_area(a, 8) + gemshop_area(a, 0x10) - 0x19,
                                            /* adds r1,r1,r3 + subs #0x19
                                             * @0x280b2-b8 */
                  gemshop_area(a, 0xc) + 8, /* adds r2,#8 @0x280b6 */
                  0, 1);                    /* r3=0 (r6), [sp]=1 (r7) */
    {
        int h;                              /* bl 0x62622 @0x280cc:
                                             * r1 = A[0x10]-0x14 */

        s->gshh_count++;
        s->gshh_last[0] = gemshop_area(a, 0x10) - 0x14;
        s->gshh_last[1] = h = s->get_str_half_height ?
                s->get_str_half_height(qtxt, gemshop_area(a, 0x10) -
                0x14) : 0;
        if (s->draw_simple_text)            /* bl 0x622ac @0x280f2:
                                             * r0=qtxt, r1=A[4]-(A[0x14]>>3)
                                             * -h (asrs #3 @0x280d6 + 2
                                             * subs), r2=A[0x10]-0x28
                                             * (ERRATA (b): el A[0xc]+8 de
                                             * §31 era el y del icono),
                                             * r3=A[0x10]-0x28 (4º arg w),
                                             * [sp]=3 (5º), [sp,4]=1 (6º),
                                             * [sp,8]=word@(Q+0x84) (7º) */
            ds_simple_text(s, qtxt,
                                gemshop_area(a, 4) -
                                (gemshop_area(a, 0x14) >> 3) - h,
                                gemshop_area(a, 0x10) - 0x28,
                                gemshop_area(a, 0x10) - 0x28, 3, 1,
                                color6);
    }
    if (s->draw_game_ui_width_box)          /* bl 0x61964 @0x28100:
                                             * r0=A[0x20], r1=A[0x24],
                                             * r2=A[0x30], r3=0, [sp]=0x10 */
        ds_ui_width_box(s, gemshop_area(a, 0x20),
                                  gemshop_area(a, 0x24),
                                  gemshop_area(a, 0x30), 0, 0x10);
    if (s->draw_game_ui_width_box)          /* @0x2810e: A[0x28], A[0x2c],
                                             * A[0x30], 0, 0x10 */
        ds_ui_width_box(s, gemshop_area(a, 0x28),
                                  gemshop_area(a, 0x2c),
                                  gemshop_area(a, 0x30), 0, 0x10);
    if (s->grp_set_color)                   /* W@0x28190 (=0xcccccc)
                                             * @0x28112-4 */
        inv_set_color(s, 0xcccccc);
    if (s->gl_draw_string)                  /* bl 0x6c414 @0x2812e:
                                             * "KEY_STR_8" @0x75c0b
                                             * (W@0x28194 + pc 0x2812c),
                                             * r1=A[0x20]+(A[0x30]>>1),
                                             * r2=A[0x24]+(A[0x34]>>1),
                                             * r3=4 */
        ds_str(s, "KEY_STR_8",
                          gemshop_area(a, 0x20) +
                          (gemshop_area(a, 0x30) >> 1),
                          gemshop_area(a, 0x24) +
                          (gemshop_area(a, 0x34) >> 1), 4);
    if (s->gl_draw_string)                  /* @0x28148: "KEY_STR_9"
                                             * @0x75c15 (W@0x28198 + pc
                                             * 0x28146), A[0x28]+(A[0x30]>>1),
                                             * A[0x2c]+(A[0x34]>>1), 4 */
        ds_str(s, "KEY_STR_9",
                          gemshop_area(a, 0x28) +
                          (gemshop_area(a, 0x30) >> 1),
                          gemshop_area(a, 0x2c) +
                          (gemshop_area(a, 0x34) >> 1), 4);
    {
        int flag = (int8_t)s->g_10ede0;     /* ldrb+sxtb @0x28158-c;
                                             * slot 0x79238 (W 0x510e2 +
                                             * pc 0x28156) -> 0x10ede0 */
        int img = s->forge_grp_792bc ?
                  *(const int32_t *)((const char *)s->forge_grp_792bc +
                  0x18) : 0;                /* ldr r0,[r5,#0x18]
                                             * @0x28156 (G2+0x18) */
        int x = flag == 0 ? gemshop_area(a, 0x20) +
                             gemshop_area(a, 0x30) - 0x14
                          : gemshop_area(a, 0x28) +
                            gemshop_area(a, 0x30) - 0x14;
                                            /* r1 = A20/A28 + A30 - 0x14
                                             * (A30 SIN >>1; subs #0x14
                                             * @0x2816c/0x28178) */
        int y = flag == 0 ? gemshop_area(a, 0x24) +
                            gemshop_area(a, 0x34) - 0xa
                          : gemshop_area(a, 0x2c) +
                            gemshop_area(a, 0x34) - 0xa;
                                            /* r2 = A24/A2c + A34 - 0xa
                                             * (subs #0xa @0x2816e/0x2817e) */

        ds_image_full(s, img, x, y, 0, 0);  /* bl 0x6964a @0x28182:
                                             * r3=0 y [sp]=0 en AMBOS
                                             * caminos (@0x28166/0x2817a) */
    }
}
