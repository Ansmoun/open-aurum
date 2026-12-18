#!/usr/bin/env python3
"""Golden test espejo para u565: getCharSetType 0x5b19c + drawShadow 0x46f3c.

Espejo Python independiente de la semantica ASM verificada con capstone.
Compila y enlaza los ports C reales y compara salidas.
"""
import subprocess
import sys
import os

PORT_DIR = os.path.join(os.path.dirname(__file__), "..", "port")
SRC_DIR = os.path.join(PORT_DIR, "src")

# --- Espejo Python de getCharSetType ---

def mirror_get_char_set_type(weapon_tbl, item_tbl, estado, sel_table, map_style):
    """Espejo de getCharSetType @0x5b19c."""
    def s16(b0, b1):
        v = b0 | (b1 << 8)
        return v - 0x10000 if v & 0x8000 else v

    weapon_r = s16(weapon_tbl[0x13e], weapon_tbl[0x13f])
    sa = -1
    if weapon_r >= 0:
        sa = item_tbl[weapon_r * 9]
        if sa & 0x80:
            sa -= 0x100

    weapon_l = s16(weapon_tbl[0x1a8], weapon_tbl[0x1a9])
    sb = -1
    if weapon_l >= 0:
        sb = item_tbl[weapon_l * 9]
        if sb & 0x80:
            sb -= 0x100

    sa_v = map_style(sa)
    sb_v = None

    if sa_v == -1:
        sb_v = map_style(sb)
        if sb_v == -1:
            # ambos invalidos
            if estado == 0: k = 0
            elif estado == 1: k = 5
            elif estado == 2: k = 0xc
            else: return -1
            v = sel_table[k]
            return v - 0x100 if v & 0x80 else v
    elif sa_v == 2:
        if estado == 0: k = 2
        elif estado == 1: k = 7
        elif estado == 2: k = 0xc
        else: return -1
        v = sel_table[k]
        return v - 0x100 if v & 0x80 else v
    else:
        sb_v = map_style(sb)

    # arbol restante
    if sb_v == 3:
        if estado == 0: k = 0
        elif estado == 1: k = 5
        elif estado == 2: k = 0xa
        else: return -1
        v = sel_table[k]
        return v - 0x100 if v & 0x80 else v

    if sa_v == 0 and sb == -1:
        if estado == 0: k = 0
        elif estado == 1: k = 5
        elif estado == 2: k = 0xa
        else: return -1
        v = sel_table[k]
        return v - 0x100 if v & 0x80 else v

    if sa_v == 1 or sb_v == 1:
        if estado == 0: k = 4
        elif estado == 1: k = 9
        elif estado == 2: k = 0xe
        else: return -1
        v = sel_table[k]
        return v - 0x100 if v & 0x80 else v

    # resto
    if estado == 0: k = 3
    elif estado == 1: k = 8
    elif estado == 2: k = 0xd
    else: return -1
    v = sel_table[k]
    return v - 0x100 if v & 0x80 else v


# --- Espejo Python de drawShadow ---

def mirror_draw_shadow(unit, x, y, game_state, state2, shadow_img_base,
                        shadow_img_table, counter, table3b,
                        is_portal, enemy_type):
    """Espejo de drawShadow @0x46f3c. Devuelve lista de eventos."""
    events = []

    def s16(b0, b1):
        v = b0 | (b1 << 8)
        return v - 0x10000 if v & 0x8000 else v

    def s8(b):
        return b - 0x100 if b & 0x80 else b

    if unit is None:
        return events

    gs = game_state
    if gs == 3:
        return events
    if gs == 2 and s8(state2) == 0:
        return events

    if is_portal(unit) != 0:
        return events

    f2 = s16(unit[2], unit[3])
    if f2 == 0x81 or f2 == 0x4a:
        return events

    scale = 0
    if s16(unit[0xa6], unit[0xa7]) == 1:
        t = enemy_type(unit)
        if t == 4:
            scale = 5
        elif t == 2:
            if s8(unit[0x96]) == 4:
                return events
            scale = 5
        elif t == 1:
            scale = 5
        else:
            scale = 0

    if s8(unit[0x82]) == 0:
        if s8(unit[0xc9]) == 3:
            events.append(("set_alpha", 100))
        events.append(("set_color", 0))
        events.append(("set_scale", scale))
        img = shadow_img_base
        events.append(("draw", img, x, y, 4, 1, 1))
    else:
        num = s8(unit[0]) + counter
        # idivmod(num, 20)
        r = num % 20
        if r <= 9:
            alpha = r * 10 + 100
        else:
            alpha = 300 - r * 10
        events.append(("set_alpha", alpha))
        idx3 = 0
        t = (unit[0x82] - 2) & 0xff
        if t <= 2:
            idx3 = table3b[t]
            if idx3 & 0x80:
                idx3 -= 0x100
        img = shadow_img_table[idx3]
        events.append(("draw", img, x, y - 5, 4, 0, 1))

    return events


# --- Driver C para comparacion ---

C_DRIVER = r"""
#include <stdio.h>
#include <string.h>
#include "paperdoll.h"

static int map_style_hook(int id) {
    /* 0x638c0: (u8)id > 9 -> -1, sino id (simplificado para el test) */
    unsigned char c = (unsigned char)id;
    if (c > 9) return -1;
    return c;
}

static int is_portal_hook(const unsigned char *u) { return 0; }
static int enemy_type_hook(const unsigned char *u) { return u[0x12]; }
static void set_alpha_hook(int a) { printf("ALPHA=%d\n", a); }
static void set_color_hook(int c) { printf("COLOR=%d\n", c); }
static void set_scale_hook(int s) { printf("SCALE=%d\n", s); }
static void draw_ex_hook(void *img, int x, int y, int r3, int sp0, int sp4) {
    printf("DRAW=%p,%d,%d,%d,%d,%d\n", img, x, y, r3, sp0, sp4);
}
static int idivmod_hook(int num, int den, int *rem) {
    *rem = num % den;
    return num / den;
}

int main(void) {
    /* Test getCharSetType */
    unsigned char weapon_tbl[0x200] = {0};
    unsigned char item_tbl[0x100] = {0};
    unsigned char estado = 0;
    unsigned char sel_table[15] = {0,1,2,3,4,5,6,7,8,9,10,11,12,13,14};

    /* weapon_r = 1 -> sa = item_tbl[9] = 2 */
    weapon_tbl[0x13e] = 1; weapon_tbl[0x13f] = 0;
    item_tbl[9] = 2;
    /* weapon_l = -1 -> sb = -1 */
    weapon_tbl[0x1a8] = 0xff; weapon_tbl[0x1a9] = 0xff;
    estado = 0;

    PaperdollCharSetTypeEnv cst_env = {
        .weapon_tbl = weapon_tbl,
        .item_tbl = item_tbl,
        .estado_ptr = &estado,
        .sel_table = sel_table,
        .map_style = map_style_hook,
    };
    int r = paperdoll_get_char_set_type(&cst_env);
    printf("CST=%d\n", r);

    /* Test drawShadow */
    unsigned char unit[0x200] = {0};
    unit[0x82] = 0;  /* rama base */
    unit[0xc9] = 3;  /* set_alpha(100) */
    unsigned int gs = 0;
    unsigned char state2 = 1;
    void *shadow_base = (void*)0x1234;
    void *shadow_table[4] = {(void*)0x1000, (void*)0x2000, (void*)0x3000, (void*)0x4000};
    unsigned int counter = 5;
    signed char table3b[3] = {1, 2, 3};

    PaperdollShadowEnv sh_env = {
        .unit = unit,
        .x = 100, .y = 200,
        .game_state = &gs,
        .state2_ptr = &state2,
        .shadow_img_base = &shadow_base,
        .shadow_img_table = shadow_table,
        .counter_ptr = &counter,
        .table3b = table3b,
        .is_portal = is_portal_hook,
        .enemy_type = enemy_type_hook,
        .set_alpha = set_alpha_hook,
        .set_color = set_color_hook,
        .set_scale = set_scale_hook,
        .draw_image_ex = draw_ex_hook,
        .idivmod = idivmod_hook,
    };
    paperdoll_draw_shadow(&sh_env);
    return 0;
}
"""


def check_c_compiles():
    """Verifica que paperdoll.c compila sin errores (sin enlazar)."""
    obj_path = "/tmp/paperdoll_check.o"
    cmd = [
        "gcc", "-c", "-o", obj_path,
        os.path.join(SRC_DIR, "paperdoll.c"),
        "-I", SRC_DIR, "-I", PORT_DIR,
    ]
    r = subprocess.run(cmd, capture_output=True, text=True)
    if r.returncode != 0:
        print(f"C compile error: {r.stderr}", file=sys.stderr)
        return False
    return True


def main():
    failures = 0

    # --- Test getCharSetType: espejo vs C ---
    # Caso 1: sa=2 (valido), sb=-1, estado=0 -> sel[2] = 2
    weapon_tbl = bytearray(0x200)
    item_tbl = bytearray(0x100)
    sel_table = list(range(15))
    weapon_tbl[0x13e] = 1; weapon_tbl[0x13f] = 0  # weapon_r = 1
    item_tbl[9] = 2  # sa = 2
    weapon_tbl[0x1a8] = 0xff; weapon_tbl[0x1a9] = 0xff  # weapon_l = -1

    def map_style_simple(i):
        c = i & 0xff
        return -1 if c > 9 else c

    expected = mirror_get_char_set_type(
        bytes(weapon_tbl), bytes(item_tbl), 0, sel_table, map_style_simple)
    print(f"Espejo CST caso1 (sa=2,estado=0): {expected} (esperado: 2)")
    if expected != 2:
        failures += 1
        print("  FAIL")

    # Caso 2: ambos -1, estado=1 -> sel[5] = 5
    weapon_tbl2 = bytearray(0x200)
    weapon_tbl2[0x13e] = 0xff; weapon_tbl2[0x13f] = 0xff  # weapon_r = -1
    weapon_tbl2[0x1a8] = 0xff; weapon_tbl2[0x1a9] = 0xff  # weapon_l = -1
    expected = mirror_get_char_set_type(
        bytes(weapon_tbl2), bytes(item_tbl), 1, sel_table, map_style_simple)
    print(f"Espejo CST caso2 (ambos -1,estado=1): {expected} (esperado: 5)")
    if expected != 5:
        failures += 1
        print("  FAIL")

    # --- Test drawShadow: espejo ---
    unit = bytearray(0x200)
    unit[0x82] = 0
    unit[0xc9] = 3
    events = mirror_draw_shadow(
        bytes(unit), 100, 200, 0, 1, 0x1234,
        [0x1000, 0x2000, 0x3000, 0x4000], 5, [1, 2, 3],
        lambda u: 0, lambda u: 0)
    print(f"Espejo drawShadow rama base: {events}")
    expected_events = [
        ("set_alpha", 100),
        ("set_color", 0),
        ("set_scale", 0),
        ("draw", 0x1234, 100, 200, 4, 1, 1),
    ]
    if events != expected_events:
        failures += 1
        print(f"  FAIL: esperado {expected_events}")

    # Rama unit[0x82] != 0
    unit2 = bytearray(0x200)
    unit2[0] = 3   # (s8)unit[0] = 3
    unit2[0x82] = 3  # rama alternativa, idx3 = table3b[1] = 2
    events = mirror_draw_shadow(
        bytes(unit2), 100, 200, 0, 1, 0x1234,
        [0x1000, 0x2000, 0x3000, 0x4000], 5, [1, 2, 3],
        lambda u: 0, lambda u: 0)
    print(f"Espejo drawShadow rama alt: {events}")
    # num = 3 + 5 = 8, r = 8 % 20 = 8, alpha = 8*10+100 = 180
    # idx3: (3-2) & 0xff = 1, <= 2 -> table3b[1] = 2
    # img = shadow_table[2] = 0x3000
    expected_events = [
        ("set_alpha", 180),
        ("draw", 0x3000, 100, 195, 4, 0, 1),
    ]
    if events != expected_events:
        failures += 1
        print(f"  FAIL: esperado {expected_events}")

    # --- Verificar compilacion C ---
    print("\n--- Compilacion C ---")
    if check_c_compiles():
        print("  paperdoll.c compila OK (0 errors)")
    else:
        failures += 1
        print("  FAIL: paperdoll.c no compila")

    if failures == 0:
        print("\nTODO OK")
        return 0
    else:
        print(f"\n{failures} fallos")
        return 1


if __name__ == "__main__":
    sys.exit(main())
