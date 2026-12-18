#!/usr/bin/env python3
"""Test del combo de arma del lider (unidad 1 M2b) via el modo CLI `combo`:

    paperdoll <assets_root> combo <fn> [k=v ...]

Referencia independiente en Python: reimplementa cPtO @0x70d10,
getNextComboType @0x5b6f0, setCombo @0x5b76c, resetCombo @0x5b980,
checkSpecialComboKey @0x5b87c (jumptable @0x5b8a8 = [0x17,0x17,0x03,0x17,
0x17]; tabla de casos @0x8786c = 1,3,5,7), updateCombo @0x5be14,
checkPositionMoveO @0x33728, moveMapP @0x6a12c (removeUnitPosition
@0x33598 inline + setUnitMapObjPosition @0x235d0), moveMapSword @0x6a1c0,
getRotateDirection @0x60dfe y la rama lider de ACTION_ATTACK_commonAct
@0x64090..0x64194, y compara linea a linea con la salida del binario.

Tablas del combo: punteros runtime escritos por el init del party (slots
GOT base 0x89eb4 / 0x89eb8); aqui se inyectan por hex (tblA/tblB/tblC/
tblD/herotbl/acttbl/dirtbl). setUnitAttackDirection es no-op sin el gate
(attack_dir_gate = 0) y hitWeaponAttack @0x6340c es unidad 2 (hook NULL).

Escenarios: cadena activa de getNext (cursor/limite), sumas column-major
de setCombo (sum_b1 exclusivo / sum_b2 inclusivo, bit7 salta), resetCombo,
maquina de frames de updateCombo (bit mask 0x1b, (mask<<29) para hero
2/3/4, gate 0x89a6c), key especial (caso idx!=2 con sword_queue y keygate,
caso idx==2 con tabla de casos y flag60), checkPositionMoveO (bordes,
wall, ocupante self/otro/0x7f/bit7, flag5), moveMapSword (pre-chequeo del
medio paso, paso final, step en pixels) y commonAct (accion 0 resetea
traza, bit7 rota dir 4, traza, EVENT 2 0 cPtO(px) cPtO(py)).
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
ASSETS = os.path.join(ROOT, "extracted", "assets", "res")
BIN = os.path.join(ROOT, "port", "build", "paperdoll")

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

CHARD_ELF = 0x10049C     # CHAR_DATA, records de 0x1a
CHAR_DATA = Elf().read(CHARD_ELF, 7540)

# createAttackEffect @0x32fec: tablas rodata reales (slots
# *(int*)0x89444/0x89448/0x8944c -> 0xc2cf4/0xc2826/0xc25be Ghidra),
# 25 filas (row = cidx*5+hero <= 24).
CAE_ROWS = 0x19
CAE_A = Elf().read(0xb2cf4 - 0x10000, CAE_ROWS * 0x29)
CAE_B = Elf().read(0xb2826 - 0x10000, CAE_ROWS * 0x52)
CAE_C = Elf().read(0xb25be - 0x10000, CAE_ROWS * 0x29)

# attackEnemyUsingSkill @0x67418: tabla runtime 0x89bf8 (R_ARM_RELATIVE
# sin addend en fichero; skill.c la mapea a SKILL_DESC_TABLE 0xd9a66,
# 121 filas de 0x12). Con la real, u16@+0xe nunca es 0/1 (0xffff x112,
# 0x0101 x9, 0xff01 x4, 0x0100 x3): el golden ejercita las ramas con
# filas sinteticas y un caso negativo con la fila real 1.
SKILL_DESC = Elf().read(0xd9a66, 0x40 * 0x12)

TBL_A_N, TBL_B_N, TBL_C_N, TBL_D_N = 0x40, 0x200, 0x20, 0x200
HERO_N, ACT_N, DIR_N = 8, 0x400, 0x20
HIT_N, AREA_N = 0x400, 0x200
DIRT = "0000010000ff0000"    # dir 1 = (1,0), dir 2 = (0,-1)
SFX = (0xd, 0xe, 0xf, 0xd, 0xe)   # jumptable @0x6364e: por hero


def s8(v):
    return v - 256 if v >= 128 else v


def s32(v):
    v &= 0xffffffff
    return v - 0x100000000 if v >= 0x80000000 else v


def s16(v):
    return v - 0x10000 if v >= 0x8000 else v


def c_pto(px):
    return int(px / 18)          # cPtO @0x70d10: division con truncado a 0


def rotate_direction(d, s):
    d += s
    while d > 7:
        d -= 8
    while d < 0:
        d += 8
    return d


# DIRVEC de enemyai.c (dirvec @ELF 0x7d8c0; 0=abajo, antihorario).
EAI_DIRVEC = [(0, 1), (-1, 1), (-1, 0), (-1, -1),
              (0, -1), (1, -1), (1, 0), (1, 1)]


def c_div(a, b):
    # division con trunc hacia 0 (semantica C de /).
    q = abs(a) // abs(b)
    return q if (a >= 0) == (b >= 0) else -q


def eai_tdir1(dx, dy):
    # getTargetDirection1 @0x70dd2 (enemyai.c).
    if dx == 0:
        return 4 if dy < 0 else 0
    if dx < 0:
        return 1 if dy > 0 else (2 if dy == 0 else 3)
    return 7 if dy > 0 else (6 if dy == 0 else 5)


def eai_tdir_u(a, b):
    # getTargetDirectionU @0x70d3c (combat.c:263).
    dx = (s16(struct.unpack_from("<H", b, 0x92)[0]) -
          s16(struct.unpack_from("<H", a, 0x92)[0]))
    dy = (s16(struct.unpack_from("<H", b, 0x94)[0]) -
          s16(struct.unpack_from("<H", a, 0x94)[0]))
    ax, ay = abs(dx), abs(dy)
    r = 4
    if ax < ay:
        a_true = True
    else:
        r = 6
        if dx < 1:
            r = 2
            a_true = True
        else:
            a_true = False
    if a_true:
        if ay < ax:
            b_true = True
        else:
            r = 0
            b_true = dy < 1
        if b_true:
            r = 4
    return r


MINI_DIR_TABLE = [1, 2, 2, 2, 3]  # @ELF 0x778f4


def mini_dir_old(unit_dir):
    # getMiniDirectionOld @0x70d20 (paperdoll_mini_dir, paperdoll.c).
    d = (unit_dir - 2) & 0xff
    return MINI_DIR_TABLE[d] if d < 5 else 0


def aeu_row(mult, shape, w, h, mode, fly):
    r = bytearray(b"\xff" * 0x12)
    struct.pack_into("<h", r, 6, mult)
    r[8] = shape & 0xff
    struct.pack_into("<h", r, 0xa, w)
    struct.pack_into("<h", r, 0xc, h)
    struct.pack_into("<H", r, 0xe, mode & 0xffff)
    struct.pack_into("<h", r, 0x10, fly)
    return r


def hexbuf(spec, size):
    b = bytearray(size)
    raw = bytes.fromhex(spec)
    b[:len(raw)] = raw
    return b


def f32(x):
    return struct.unpack("<f", struct.pack("<f", x))[0]


def calc_scaled_size(size, scale):
    # calcScaledSize @0x4fa5c (paperdoll.c): float32 paso a paso
    # (soft-float __mulsf3/__addsf3): (int)(size * (1.0f + scale*0.1f)).
    f = f32(f32(f32(scale) * f32(0.1)) + 1.0)
    return int(f32(f32(size) * f))


def inven_find_empty(buf, max_i):
    # fn_627ae (inventory.c): primer record con id (s16) < 0 en [0, max);
    # -1 si no hay.
    i = 0
    while s8(i) < max_i:
        if s16(struct.unpack_from("<H", buf, i * 0x6a)[0]) < 0:
            return i
        i = (i + 1) & 0xff
    return -1


WEAPON_STYLE_TAB = [0, 0, 0, 0, 1, 1, 1, 2, 2, 3]


def get_weapon_style(idx):
    # getItemWeaponStyle @0x638c0 (item.c): (s8)id; si (u8)(s8)id > 9
    # -> -1; si no WEAPON_STYLE_TAB @0x77a04[id].
    b = s8(idx & 0xff)
    if (b & 0xff) > 9:
        return -1
    return s8(WEAPON_STYLE_TAB[b])


def get_sort_index(idx, flag, tab):
    # getSortIndex @0x630d4 (question.c): si flag @0x10673c != 0,
    # idx = tabla u16 @0x11cb62[idx]; return (s16)idx.
    if flag != 0:
        idx = tab[idx]
    return s16(idx & 0xffff)


def reset_my_money(money, amount, flag):
    # resetMyMoney @0x60e54 (shop.c): add (flag == 0) con techo 2000000000
    # (literal @0x60e7c) y sub (flag != 0) con suelo 0; adds/subs envuelven
    # a 32 bits antes del clamp.
    if flag == 0:
        v = s32((money + amount) & 0xffffffff)
        if v > 2000000000:
            v = 2000000000
        return v
    v = s32((money - amount) & 0xffffffff)
    if v < 0:
        v = 0
    return v


def set_box_ui_info(box, x, y, w, h):
    # setBoxUIInfo @0x28cd0 (ingamemenu.c): box[0]=w, [1]=h, [2]=x+w/2,
    # [3]=y+h/2 (asrs aritmeticos), [4]=x, [5]=y; adds envuelven a 32 bits.
    box[0] = s32(w & 0xffffffff)
    box[1] = s32(h & 0xffffffff)
    box[2] = s32((x + (w >> 1)) & 0xffffffff)
    box[3] = s32((y + (h >> 1)) & 0xffffffff)
    box[4] = s32(x & 0xffffffff)
    box[5] = s32(y & 0xffffffff)


def set_button_ui_base_info(btn, x, y, w, h, a5, a6):
    # setButtonUIBaseInfo @0x28d00 (ingamemenu.c): btn[0]=w, [1]=h,
    # [2]=h/2, [3]=x, [4]=y, [5]=x+w/2, [6]=a5, [7]=a6, [8]=h+a6.
    btn[0] = s32(w & 0xffffffff)
    btn[1] = s32(h & 0xffffffff)
    btn[2] = s32((h >> 1) & 0xffffffff)
    btn[3] = s32(x & 0xffffffff)
    btn[4] = s32(y & 0xffffffff)
    btn[5] = s32((x + (w >> 1)) & 0xffffffff)
    btn[6] = s32(a5 & 0xffffffff)
    btn[7] = s32(a6 & 0xffffffff)
    btn[8] = s32((h + a6) & 0xffffffff)


def set_button_ui_info_by_box_info(box, btn, x, w, h, a5):
    # setButtonUIInfoByBoxInfo @0x28d2c (ingamemenu.c): muls r2,r3,r2
    # @0x28d3e (h*(w+a5), wrap 32 bits); asrs aritmeticos.
    t = s32((w + a5) & 0xffffffff)
    prod = s32((h * t) & 0xffffffff)
    btn[0] = s32(x & 0xffffffff)
    btn[1] = s32(w & 0xffffffff)
    btn[2] = s32((w >> 1) & 0xffffffff)
    btn[3] = s32((box[5] - ((prod - a5) >> 1)) & 0xffffffff)
    btn[4] = s32((box[4] - (x >> 1)) & 0xffffffff)
    btn[5] = s32(box[4] & 0xffffffff)
    btn[6] = s32(h & 0xffffffff)
    btn[7] = s32(a5 & 0xffffffff)
    btn[8] = s32(t & 0xffffffff)


def process_time_pair(now_lo, now_hi, t0_lo, t0_hi):
    # setProcessTime @0x61d9c (boot.c): rec[0] = t0 lo, rec[1] = t0 hi.
    # getProcessTime @0x61db4: resta 64-bit now - rec (subs + sbcs) y
    # devuelve el ELAPSED, no un booleano: r0:r1 = lo:hi del elapsed;
    # si la resta es negativa, (0,0) (asrs/mvns/ands @0x61dc8-0x61dd0,
    # verificado por bytes en u-D1). PPT imprime r = lo.
    rec0 = s32(t0_lo & 0xffffffff)
    rec1 = s32(t0_hi & 0xffffffff)
    a = ((now_hi & 0xffffffff) << 32) | (now_lo & 0xffffffff)
    b = ((t0_hi & 0xffffffff) << 32) | (t0_lo & 0xffffffff)
    d = (a - b) & 0xffffffffffffffff
    r = 0 if d > 0x7fffffffffffffff else (d & 0xffffffff)
    return s32(r), rec0, rec1


def grp_set_alpha(a):
    # GL_SetAlpha @0x6cda0 (grp.c): a > 0xff -> 0x3f800000 (movs #0xfe +
    # lsls #22, bits de 1.0f); a < 0 -> 0 (mvns/asrs/ands); si no, a.
    if a > 0xff:
        return 0x3f800000
    if a < 0:
        return 0
    return a


def grp_scale_type(t):
    # GRP_SetScaleType @0x6927c + getScaleType @0x6928c (grp.c): strb
    # (u8)t; lectura (s8).
    b = t & 0xff
    return b - 0x100 if b >= 0x80 else b


def set_notice_index(g, idx):
    # setNoticeIndex @0x1d4dc (popup.c): *(int*)GOT = idx (store plano).
    return s32(idx & 0xffffffff)


def set_notice_total_line_count(g, n):
    # setNoticeTotalLineCount @0x1d4fc (popup.c): subs #5 + suelo 0
    # (bge @0x1d506): guarda max(n - 5, 0), wrap 32 bits antes del suelo.
    v = s32((n - 5) & 0xffffffff)
    return v if v >= 0 else 0


def set_locale_type(locale):
    # setLocaleType @0x1cdb8 (boot.c): cadena de strcmp (blx 0x1ad1c) contra
    # "ko_KR" @0x74beb, "ko" @0x74bf1, "ja_JP" @0x74bf4 y "ja" @0x74bfa;
    # guarda el byte (strb @0x1ce06) en el global @0x202628 (GOT 0x7921c)
    # y devuelve 1 (ko), 2 (ja) o 0 (resto). Comparacion EXACTA, no substr:
    # "kok" -> 0.
    if locale == "ko_KR" or locale == "ko":
        return 1
    if locale == "ja_JP" or locale == "ja":
        return 2
    return 0


def set_touch_phone(v):
    # setTouchPhone @0x691a4: strb r0 -> m_bTouchPhone @0x1d640c (cast u8
    # @0x691aa, via GOT 0x79dd8); isThisTouchPhone @0x691b4 lo lee con ldrb
    # plano (sin sign-extension @0x691ba): 0x1ff -> 0xff, -1 -> 0xff.
    return v & 0xff


def get_platform_version():
    # getPlatformVersion @0x1ce4c: getPlatformInstance(5) via JNI
    # (movs r0,#5 + bl 0x1b07c); en el port es el versionName del APK
    # (adaptacion documentada).
    return "1.0.2"


def set_logo_status(v):
    # setLogoStatus @0x28d90: strb r0 -> global (cast u8 @0x28d96, via
    # GOT 0x79324); getLogoStatus @0x28da0 lo lee con ldrb +
    # sign-extension (lsls/asrs #0x18 @0x28da8-c): 0x80 -> -128.
    return s8(v & 0xff)


def set_select_index(v):
    # setSelectIndex @0x28d70: str r0 -> global 0x10ea98 (GOT 0x79618);
    # getSelectIndex @0x28d80: ldr r0,[r3] (lectura plana de 32 bits).
    return s32(v & 0xffffffff)


def set_draw_item_info_start_y(v):
    # setDrawItemInfoStartY @0x29e04: str r0 -> global 0x10eaf8 (GOT
    # 0x79694), store plano de 32 bits.
    return s32(v & 0xffffffff)


def set_draw_item_info_start_y2(v):
    # setDrawItemInfoStartY2 @0x2cba0: str r0 -> global 0x10eaf0 (GOT
    # 0x796f4), store plano de 32 bits.
    return s32(v & 0xffffffff)


def item_select_index(v):
    # getItemSelectIndex @0x28324 (shop.c): ldrsh r0,[r3] @0x2832c
    # (s16, sin offset) del global 0x10eafe (GOT 0x79604).
    return s16(v & 0xffff)


def set_button_info_index(v):
    # setButtonInfoIndex @0x29b5c: str r0 -> global 0x10eb04 (GOT
    # 0x79684), store plano de 32 bits.
    return s32(v & 0xffffffff)


def is_portal_unit(idx):
    # isThisPortalUnit @0x5b804 (minimap.c): entrada (short)u[2] via ldrsh;
    # literal @0x5b848 = 0x10f (271). Las restas se comparan sin signo
    # (bhi): 0x57 y 0x110..0x112 quedan FUERA (0..6 solo con unsigned).
    idx = s16(idx & 0xffff)
    if idx < 0x10d:
        if idx < 0x104:
            if idx < 0x53:
                return 0
            if idx <= 0x56:
                return 1
            return 1 if ((idx - 0x58) & 0xffffffff) <= 0x10 else 0
        return 1
    if idx < 0x10e:
        return 0
    if idx > 271:
        return 1 if ((idx - 0x113) & 0xffffffff) <= 6 else 0
    return 1


def item_count_plus_idx(buf, max_i, item_id):
    # itemCountPlusIdx @0x65144 (inventory.c): primer record con id ==
    # itemId y count (s16) <= 0x31; si agota, fallback fn_627ae con
    # r0 = array base intacto (asm @0x6516c: r0 no se toca en el bucle).
    i = 0
    while s8(i) < max_i:
        rid = s16(struct.unpack_from("<H", buf, i * 0x6a)[0])
        if rid == s16(item_id & 0xffff):
            cnt = s16(struct.unpack_from("<H", buf, i * 0x6a + 2)[0])
            if cnt <= 0x31:
                return i
        i = (i + 1) & 0xff
    return inven_find_empty(buf, max_i)


class ComboEnv:
    """Estado minimo del harness: board 32x32 libre, lider en (10,10)."""

    def __init__(self):
        self.board = bytearray(0x5200)
        self.board[0x5155] = 32
        self.board[0x5156] = 32
        for x in range(32):
            for y in range(32):
                self.board[x * 0x33 + y + 0x472c] = 0xff
        self.units = [bytearray(0x1e0) for _ in range(0x28)]
        self.u = self.units[0]           # lider, pool idx 0
        self.u[0] = 0
        # init del pool real: addNewUnit(type 0) -> setMyStat (u64).
        struct.pack_into("<H", self.u, 0xa0, 0)
        struct.pack_into("<H", self.u, 0xa2, 0xffff)
        struct.pack_into("<H", self.u, 0xa4, 0xffff)
        struct.pack_into("<H", self.u, 0xb4, 0)
        # mystat_set_my_stat(u, 0) del init real: hp 0x95 y velocidad 8.
        struct.pack_into("<i", self.u, 0x1c, 0x95)
        self.u[0x83] = 8
        self.px = 10 * 18 + 9            # c_otp(10) = 189
        self.py = 10 * 18 + 9
        self.dir = 0
        self.hero_idx = 0
        self.combo_idx = 0
        self.wcs = -1
        self.state = 0
        self.state2 = 0
        self.gate6c = 0
        self.delay = 0
        self.next = 0
        self.flag64 = 0
        self.flag60 = 0
        self.special = 0
        self.keygate = 0
        self.want = 0
        self.hero2 = 0
        self.cursor = 0
        self.qbyte = 0
        self.trace_flag = 0
        self.trace_dir = 0
        self.trace_cnt = 0
        self.trace_x = [0] * 10
        self.trace_y = [0] * 10
        self.action_byte = 0
        self.statmode = 0
        self.a8978 = 0
        self.sword_active = 0
        self.attack_dir_gate = 0
        self.counts = [1, 0]         # add_new_unit(type 0) del lider
        self.unit_index = [0] * 0x50
        self.unit_index[0] = 0       # lider en pool idx 0
        self.hit_tbl = bytearray(HIT_N)
        self.area_tbl = [bytearray(AREA_N) for _ in range(5)]
        self.tbl_a = bytearray(TBL_A_N)
        self.tbl_b = bytearray(TBL_B_N)
        self.tbl_c = bytearray(TBL_C_N)
        self.tbl_d = bytearray(TBL_D_N)
        self.hero_tbl = bytearray(HERO_N)
        self.act_tbl = bytearray(ACT_N)
        self.dir_tbl = bytearray(DIR_N)
        self.t12 = bytearray(SKILL_DESC)
        self.lcg = 0x1234              # skm48_get_random (driver)
        self.us_lcg = 1                # unitstat_hooks.rng (driver, seed 1)
        self.emapid = 0                # cur_map_id del EnemyAIEnv
        self.emap = bytearray(0x30)    # map_data (records 0x24, tipo en +0)
        self.eai_boss = -1             # boss_out del EnemyAIEnv
        self.sutbl = None              # skill_use_tbl (kinds; NULL = sin suk=)
        self.icpi_inv = bytearray(0x6a * 8)   # buffer inventario (op icpi)
        self.gsi_tab = [0] * 0x100            # tabla sort u16 (op gsi)
        self.lines = []

    # --- record 0x1e0 del lider ---
    def rds16(self, off):
        return s16(struct.unpack_from("<H", self.u, off)[0])

    def wr16(self, off, v):
        struct.pack_into("<H", self.u, off, v & 0xFFFF)

    def occ(self, tx, ty):
        return self.board[tx * 0x33 + ty + 0x472c]

    def sync(self):
        struct.pack_into("<H", self.u, 0x92, self.px & 0xffff)
        struct.pack_into("<H", self.u, 0x94, self.py & 0xffff)

    # --- checkPositionMoveO @0x33728 ---
    def check_position_move_o(self, tx, ty, idx, flag5):
        board = self.board
        w = s8(board[0x5155])
        h = s8(board[0x5156])
        if ty < 0 or tx < 0 or tx >= w or ty >= h:
            return 0
        occ = board[tx * 0x33 + ty + 0x472c]
        o = s8(occ)
        if o != 0x7F and not (occ & 0x80) and \
                struct.unpack_from("<H", self.units[idx], 0xa6)[0] == 1:
            if ty < 1 or tx < 1 or tx >= w - 1 or ty >= h - 1:
                return 0
        result = 0
        if self.units[idx][0x12] == 6 or board[tx * 0x33 + ty + 0xd] == 0:
            if o == -1 or o == idx:
                result = 1
            elif o == 0x7F:
                result = 0
            elif struct.unpack_from("<H", self.units[o], 0xa6)[0] == 2:
                result = 0
            else:
                result = 1 if flag5 else 0
        return result

    # --- setUnitMapObjPosition @0x235d0 ---
    def set_unit_map_obj_position(self, tx, ty, idx, force):
        board = self.board
        if tx < s8(board[0x5155]) and ty < s8(board[0x5156]) and \
                (force != 0 or s8(board[tx * 0x33 + ty + 0x472c]) == -1):
            board[tx * 0x33 + ty + 0x472c] = idx
            return 1
        return 0

    # --- moveMapP @0x6a12c ---
    def move_map_p(self, dx, dy, flag5):
        tx = c_pto(self.px)
        ty = c_pto(self.py)
        if tx < s8(self.board[0x5155]) and ty < s8(self.board[0x5156]) and \
                self.occ(tx, ty) == self.u[0]:
            self.board[tx * 0x33 + ty + 0x472c] = 0xff
        self.px = s16(self.px + dx)
        self.py = s16(self.py + dy)
        self.sync()
        ntx = c_pto(self.px)
        nty = c_pto(self.py)
        self.set_unit_map_obj_position(ntx, nty, self.u[0], flag5)
        return 1 if (tx != ntx or ty != nty) else 0

    # --- moveMapSword @0x6a1c0 ---
    def move_map_sword(self, d, step):
        dt = self.dir_tbl
        x1 = self.px + s8(dt[d * 2]) * 0x12
        y1 = self.py + s8(dt[d * 2 + 1]) * 0x12
        tx1 = c_pto(x1)
        ty1 = c_pto(y1)
        w = s8(self.board[0x5155])
        h = s8(self.board[0x5156])
        if 0 <= tx1 < w and 0 <= ty1 < h:
            solid = self.occ(tx1, ty1)
            if solid > 0x7F and \
                    not self.check_position_move_o(tx1, ty1, self.u[0], 0):
                return
        dx = step * s8(dt[d * 2])
        dy = step * s8(dt[d * 2 + 1])
        if self.check_position_move_o(c_pto(self.px + dx),
                                      c_pto(self.py + dy), self.u[0], 0):
            self.move_map_p(dx, dy, 0)

    # --- getNextComboType @0x5b6f0 ---
    def get_next_combo_type(self):
        wcs = s16(self.wcs)
        b = self.tbl_c[wcs]
        if b & 0x80:
            row = s8(self.hero2) * 5 + wcs
            cur = s8(self.cursor)
            b = self.tbl_d[row * 0x14 + cur]
            limit = s8(self.tbl_a[row])
            if cur != limit - 1:
                self.cursor = (cur + 1) & 0xFF
            else:
                self.cursor = 0
            return s8(b)
        self.tbl_c[wcs] = 0xff
        self.cursor = 0
        return s8(b)

    # --- setCombo @0x5b76c ---
    def set_combo(self):
        hero = s8(self.hero_idx)
        if hero < 0:
            return
        self.wr16(0xac, 0)
        count = s8(self.combo_idx)
        sum_a = 0
        for k in range(count):
            sum_a = (sum_a + self.tbl_a[hero + k * 5]) & 0xFF
        nxt = self.get_next_combo_type()
        self.next = nxt & 0xFF
        row = s8(self.combo_idx) * 5 + hero
        base = row * 10
        sum_b1 = 0
        for i in range(nxt - sum_a):
            b = self.tbl_b[base + i]
            if not b & 0x80:
                sum_b1 = (sum_b1 + b) & 0xFF
        sum_b2 = 0
        for i in range(nxt - sum_a + 1):
            b = self.tbl_b[base + i]
            if not b & 0x80:
                sum_b2 = (sum_b2 + b) & 0xFF
        self.delay = sum_b2
        self.wr16(0xac, s8(sum_b1))
        self.wcs = s8(sum_b1)

    # --- resetCombo @0x5b980 ---
    def reset_combo(self):
        hero = s8(self.hero_idx)
        if hero < 0:
            return
        self.tbl_c[0] = 0
        self.next = 0xff
        self.wcs = -1
        self.hero_tbl[hero] = 0xff
        self.flag60 = 0

    # --- checkSpecialComboKey @0x5b87c ---
    def check_special_combo_key(self):
        case_tbl = (1, 3, 5, 7)          # @0x8786c
        idx = s8(self.hero_idx)
        if idx < 0 or idx > 4:
            return
        if self.hero_tbl[idx] <= 0x7F:
            return
        cidx = self.combo_idx
        if idx == 2:
            if self.special == 0:
                return
            if self.flag60 != 0:
                return
            self.hero_tbl[idx] = case_tbl[cidx] if cidx <= 2 else self.flag60
            return
        if self.flag64 != 0:
            return
        if self.qbyte == 0:
            if s8(self.keygate) > 0:
                self.flag64 = 1
            return
        self.qbyte = self.flag64
        self.state2 = 8
        if self.next <= 0x7F:
            return
        if s8(self.dir) == s8(self.want):
            self.hero_tbl[idx] = self.flag64
            self.flag64 = 1
            return
        self.wr16(0xac, s8(self.delay))

    # --- updateCombo @0x5be14 ---
    def status(self, st):
        self.lines.append("STATUS %d %d" % (self.u[0], st))

    def update_combo(self):
        if self.state == 8 or self.gate6c == 0:
            self.gate6c = 0
            self.wcs = s16(self.wcs + 1)
            self.check_special_combo_key()
            if self.rds16(0xac) < s8(self.delay):
                return
            # setUnitAttackDirection: no-op sin attack_dir_gate
            if s8(self.hero_idx) > 4:
                return
            mask = 1 << (self.hero_idx & 0xFF)
            if mask & 0x1B:
                if self.flag64 == 0:
                    self.status(0)
                    return
                self.flag64 = 0
            else:
                if ((mask << 29) & 0xFFFFFFFF) < 0x80000000:
                    return
                if self.special != 0:
                    if self.hero_tbl[2] > 0x7F:
                        self.status(0)
                        return
                    self.flag60 = 1
            self.set_combo()
        else:
            self.status(0)

    # --- setHitNewPos @0x673e8 ---
    def set_hit_new_pos(self, x, y, w, h, d):
        if d == 2 or d == 6:
            w, h = h, w
        return x - (w >> 1), y - (h >> 1), w, h

    # --- hitWeaponAttack @0x6340c ---
    def hit_weapon_attack(self):
        if self.wcs < 0:
            return
        hero = s8(self.hero_idx)
        cidx = s8(self.combo_idx)
        entry = (cidx * 5 + hero) * 0x58 + s16(self.wcs)
        if entry < 0:
            return
        self.create_attack_effect(self.u, cidx * 5 + hero, s16(self.wcs))
        self.statmode = 0
        action = s8(self.hit_tbl[entry])
        if action < 0:
            return
        if action > 1:
            if action != 2:
                return
            if hero < 0 or hero > 4:
                return
            if hero == 2:
                return
            v = 2 if hero == 0 else 4
            self.lines.append("SHAKE %d %d" % (v, v))
            return
        self.statmode = action
        if hero < 0 or hero > 4:
            shape = mode2 = mult = bw = bh = fly = 0
        else:
            nxt = s8(self.next)
            rec = 0 if nxt < 0 else nxt
            t = self.area_tbl[hero]
            if hero == 2:
                self.a8978 = 0x1081
                shape = s16(struct.unpack_from("<H", t, rec * 0xe)[0])
                mode2 = s16(struct.unpack_from("<H", t, rec * 0xe + 2)[0])
                mult = s16(struct.unpack_from("<H", t, rec * 0xe + 4)[0])
                bw = s16(struct.unpack_from("<H", t, rec * 0xe + 6)[0])
                bh = s16(struct.unpack_from("<H", t, rec * 0xe + 8)[0])
                fly = s16(struct.unpack_from("<H", t, rec * 0xe + 0xc)[0])
            else:
                shape = s8(t[rec * 7])
                mode2 = s8(t[rec * 7 + 1])
                mult = s8(t[rec * 7 + 2])
                bw = s8(t[rec * 7 + 3])
                bh = s8(t[rec * 7 + 4])
                fly = s8(t[rec * 7 + 6])
        d = s8(self.dir)
        x, y = self.px, self.py
        if mult != 0:
            dt = self.dir_tbl
            x += mult * s8(dt[d * 2])
            y += mult * s8(dt[d * 2 + 1])
        if shape == 0:
            x, y, bw, bh = self.set_hit_new_pos(x, y, bw, bh, d)
        if mode2 == 0:
            found = None          # board sin enemigos en rango
            if cidx == 2:
                self.lines.append("GRENADE %d %d" %
                                  (-1 if found is None else found[0],
                                   self.sword_active))
                self.lines.append("SHAKE 4 4")   # grenada devuelve 1
            elif found is not None:
                raise AssertionError("golden sin enemigos en board")
        elif mode2 == 1:
            if shape == 0:
                self.attack_enemy_area(self.u, 0, x, y, bw, bh, fly, -1)
            elif shape == 1:
                self.attack_enemy_area(self.u, 1, x, y, bw, 0, fly, -1)
        if hero < 0 or hero > 4:
            return
        self.lines.append("SOUND %d" % SFX[hero])

    # --- rama lider de ACTION_ATTACK_commonAct @0x64090 ---
    def common_act(self):
        if self.rds16(0xa6) == 0 and self.u[0] == 0:
            if self.wcs < 0:
                return
            entry = (self.combo_idx * 5 + s8(self.hero_idx)) * 0x58 + \
                s16(self.wcs)
            action = self.act_tbl[entry]
            self.action_byte = action
            if action == 0:
                self.trace_cnt = 0
            else:
                d = rotate_direction(self.dir, 4) if action & 0x80 \
                    else self.dir
                if self.trace_flag == 0:
                    self.trace_dir = s8(d)
                    self.trace_flag = 1
                    cnt = self.trace_cnt
                    self.trace_x[cnt] = struct.unpack_from(
                        "<H", self.u, 0x92)[0]
                    self.trace_y[cnt] = struct.unpack_from(
                        "<H", self.u, 0x94)[0]
                    if cnt < 9:
                        self.trace_cnt = cnt + 1
                self.move_map_sword(d, s8(action))
            self.hit_weapon_attack()   # hitWeaponAttack @0x6340c
            self.update_combo()
            self.lines.append("EVENT 2 0 %d %d" % (c_pto(self.px),
                                                   c_pto(self.py)))
            return
        raise AssertionError("commonAct: solo rama lider en el golden")

    # --- busqueda de objetivo (searchSwordUnitAttack @0x5bef0, Fase 0) ---
    def within_range(self, x1, y1, x2, y2):
        return (x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2)

    def close_unit_between_point(self, px, py, w, h, ux, uy):
        if px <= ux and ux <= px + w and py <= uy:
            return (((py + h) >> 31) - (uy >> 31) +
                    (1 if uy <= py + h else 0)) & 0xff
        return 0

    def search_close_target(self, attacker, px, py, w, h, mode):
        if s16(struct.unpack_from("<H", attacker, 0xa6)[0]) == 1:
            entries = self.unit_index[:0x28]
            n = self.counts[0]
        else:
            entries = self.unit_index[0x28:]
            n = self.counts[1]
        best = -1
        best_d = 0xf4240                 # COMBAT_INIT_RANGE2 (DAT_0005bd30)
        for i in range(n):
            pidx = entries[i]
            u = self.units[pidx]
            if u[0] >= 0x80 or u[0x96] == 4:
                continue
            ux = s16(struct.unpack_from("<H", u, 0x92)[0])
            uy = s16(struct.unpack_from("<H", u, 0x94)[0])
            if mode == 0:
                if not self.close_unit_between_point(px, py, w, h, ux, uy):
                    continue
                d = self.within_range(px, py, ux, uy)
                if d < best_d:
                    best = u[0]
                    best_d = d
            else:
                d = self.within_range(px, py, ux, uy)
                if d <= w * w and d < best_d:
                    best = u[0]
                    best_d = d
        return self.units[best] if best >= 0 else None

    def get_target_direction_u(self, a, b):
        dx = (s16(struct.unpack_from("<H", b, 0x92)[0]) -
              s16(struct.unpack_from("<H", a, 0x92)[0]))
        dy = (s16(struct.unpack_from("<H", b, 0x94)[0]) -
              s16(struct.unpack_from("<H", a, 0x94)[0]))
        ax, ay = abs(dx), abs(dy)
        r = 4
        if ax < ay:
            a_true = True
        else:
            r = 6
            if dx < 1:
                r = 2
                a_true = (-1 < dx)
            else:
                a_true = False
        if a_true:
            if ay < ax:
                b_true = True
            else:
                r = 0
                b_true = (dy < 1)
            if b_true:
                r = 4
        return r

    def set_unit_attack_direction(self):
        # range de CHAR_DATA[cls*0x1a+4] (rd_s16 @0x5bd52); no-op sin gate.
        cls = s16(struct.unpack_from("<H", self.u, 2)[0])
        rng = s16(struct.unpack_from("<H", CHAR_DATA, cls * 0x1a + 4)[0])
        if not self.attack_dir_gate:
            return
        d = self.dir               # el CLI escribe dir= en leader[0x97]
        x = s8(self.dir_tbl[d * 2]) * 0x24 + self.px
        y = s8(self.dir_tbl[d * 2 + 1]) * 0x24 + self.py
        w, h = 0x36, 0x48
        if d == 2 or d == 6:
            w, h = h, w
        x -= w >> 1
        y -= h >> 1
        found = self.search_close_target(self.u, x, y, w, h, 0)
        if not found:
            found = self.search_close_target(self.u, self.px, self.py,
                                             rng, rng, 1)
            if found:
                self.u[0x97] = self.get_target_direction_u(self.u, found) & 0xff
                self.dir = self.u[0x97]

    def search_sword_unit_attack(self):
        self.set_unit_attack_direction()
        # setUnitStatus(u, 2) via hook: unit_set_status + linea STATUS.
        if self.u[0x96] != 2:
            self.wr16(0xac, 0)
        self.u[0x96] = 2
        self.lines.append("STATUS %d %d" % (self.u[0], 2))
        self.set_combo()
        self.qbyte = 0
        self.sword_active = 1

    # --- createAttackEffect @0x32fec ---
    def create_attack_effect(self, u, row, match):
        d = s8(self.dir)          # el CLI escribe dir= en leader[0x97]
        for i in range(0x29):
            v = s8(CAE_A[row * 0x29 + i])
            if v < 0:
                return
            if v != match:
                continue
            eid = s16(struct.unpack_from("<H", CAE_B,
                                         row * 0x52 + i * 2)[0])
            kind = s8(CAE_C[row * 0x29 + i])
            k2 = 1 if kind == 2 else (0 if d == 4 else kind)
            self.lines.append("CEO %d %d %d %d %d %d" %
                              (s16(struct.unpack_from("<H", u, 0x92)[0]),
                               s16(struct.unpack_from("<H", u, 0x94)[0]),
                               k2, d, eid, 0))

    # --- attackEnemyInCircle @0x631bc / attackEnemyInRect @0x632e0 ---
    def attack_enemy_area(self, attacker, shape, x, y, a, b, fly, skill):
        if s16(struct.unpack_from("<H", attacker, 0xa6)[0]) == 1:
            entries = self.unit_index[:0x28]
            n = self.counts[0]
            detail = 1
        else:
            entries = self.unit_index[0x28:]
            n = self.counts[1]
            detail = 0
        for i in range(n):
            u = self.units[entries[i]]
            if u[0] >= 0x80 or u[0x96] == 4:
                continue
            ux = s16(struct.unpack_from("<H", u, 0x92)[0])
            uy = s16(struct.unpack_from("<H", u, 0x94)[0])
            if shape == 0:
                if not self.close_unit_between_point(x, y, a, b, ux, uy):
                    continue
            else:
                if self.within_range(x, y, ux, uy) > a * a:
                    continue
            if s16(struct.unpack_from("<H", u, 2)[0]) >= 0 or \
                    s16(struct.unpack_from("<H", u, 0xa6)[0]) == 2:
                raise AssertionError("golden: hit de area no replicable "
                                     "(gates de skillHitUnit/normalHitUnit "
                                     "con dano)")
            # skillHitUnit/normalHitUnit silenciosos (gates); detail
            # enemigo = 0 (tablas 0x11c31d/0x11c37f neutras a 0 en el
            # driver) y detail nuestro = 1.
            self.lines.append("FLY %d %d" % (u[0], fly))

    # --- attackEnemyUsingSkill @0x67418 (Fase 0, golden u60) ---
    def attack_enemy_using_skill(self, skill, uidx, dirb, px, py):
        base = skill * 0x12
        mult = s16(struct.unpack_from("<H", self.t12, base + 6)[0])
        shape = self.t12[base + 8]
        w = s16(struct.unpack_from("<H", self.t12, base + 0xa)[0])
        h = s16(struct.unpack_from("<H", self.t12, base + 0xc)[0])
        mode = s16(struct.unpack_from("<H", self.t12, base + 0xe)[0])
        fly = s16(struct.unpack_from("<H", self.t12, base + 0x10)[0])
        attacker = self.units[uidx]
        if mult != 0:  # mult * (s8)dir_tbl[dir*2 / +1] (0x67490..c2)
            px += mult * s8(self.dir_tbl[s8(dirb * 2)])
            py += mult * s8(self.dir_tbl[s8(dirb * 2) + 1])
        if shape == 0:  # setHitNewPos @0x673e8 (w/h por dir + centrado)
            if dirb == 2 or dirb == 6:
                w, h = h, w
            px -= w >> 1
            py -= h >> 1
        if mode == 0:
            found = self.search_close_target(attacker, px, py, w, h,
                                             s8(shape))
            if found:
                if (s16(struct.unpack_from("<H", found, 2)[0]) >= 0 or
                        s16(struct.unpack_from("<H", found, 0xa6)[0]) == 2):
                    raise AssertionError("golden: hit de skill no "
                                         "replicable (gates de "
                                         "skillHitUnit con dano)")
                self.lines.append("FLY %d %d" % (found[0], fly))
        elif mode == 1:
            if shape == 0:
                self.attack_enemy_area(attacker, 0, px, py, w, h, fly,
                                       skill)
            elif shape == 1:
                self.attack_enemy_area(attacker, 1, px, py, w, 0, fly,
                                       skill)

    # --- enemyai: helpers IA (golden u64, driver ops etd/esnt/ewall/efm) ---
    def eai_rand_less(self, n):
        # getRandom @0x6baf4 como skm48_get_random del driver (LCG).
        self.lcg = (self.lcg * 1103515245 + 12345) & 0xFFFFFFFF
        v = self.lcg >> 16
        return 0 if n <= 0 else v % n

    def eai_check_pos(self, x, y, unit_idx, strict=0):
        # unitpool_check_position_move_o (unitpool.c:133).
        board = self.board
        if y < 0 or x < 0:
            return 0
        w = s8(board[0x5155])
        if x >= w:
            return 0
        h = s8(board[0x5156])
        if y >= h:
            return 0
        occ = s8(board[x * 0x33 + y + 0x4728 + 4])
        u = self.units[unit_idx]
        if occ != 0x7f and not (occ & 0x80):
            if s16(struct.unpack_from("<H", u, 0xa6)[0]) == 1:
                if y < 1 or x < 1:
                    return 0
                if x >= w - 1:
                    return 0
                if y >= h - 1:
                    return 0
        kind = s8(u[0x12])
        if kind != 6:
            if s8(board[x * 0x33 + y + 0xd]) != 0:
                return 0
        if occ == -1:
            return 1
        if occ == unit_idx:
            return 1
        if occ == 0x7f:
            return 0
        return strict

    def eai_step_of_dir(self, u, dirb):
        sp = u[0x83]
        if dirb < 0 or dirb > 7:
            return 0, 0
        dx, dy = EAI_DIRVEC[dirb]
        if dirb & 1:
            return c_div(sp * dx * 7, 10), c_div(sp * dy * 7, 10)
        return dx * sp, dy * sp

    def eai_set_new_target(self, u, mode, x, y, dirb):
        # setNewTarget @0x6a870 (enemyai.c).
        a0 = s16(struct.unpack_from("<H", u, 0xa0)[0])
        if mode == 1:
            if a0 == 1 and s16(struct.unpack_from("<H", u, 0xa2)[0]) == x:
                return
            struct.pack_into("<H", u, 0xa0, 1)
            struct.pack_into("<H", u, 0xa2, x & 0xffff)
        elif mode == 2:
            if (a0 == 2 and
                    s16(struct.unpack_from("<H", u, 0xa2)[0]) == x and
                    s16(struct.unpack_from("<H", u, 0xa4)[0]) == y):
                return
            struct.pack_into("<H", u, 0xa0, 2)
            struct.pack_into("<H", u, 0xa2, x & 0xffff)
            struct.pack_into("<H", u, 0xa4, y & 0xffff)
        elif mode == 0:
            struct.pack_into("<H", u, 0xa0, 0)
            u[0x97] = dirb & 0xff
            struct.pack_into("<H", u, 0xb4, 0)
            return
        else:
            return
        struct.pack_into("<H", u, 0xb4, 0)

    def eai_get_wall_direction(self, u):
        # getWallDirection @0x69a74 (enemyai.c).
        px = s16(struct.unpack_from("<H", u, 0x92)[0])
        py = s16(struct.unpack_from("<H", u, 0x94)[0])
        for k in range(1, 4):
            plus = (u[0x97] + k) & 7
            minus = (u[0x97] - k) & 7
            sxp, syp = self.eai_step_of_dir(u, plus)
            sxm, sym = self.eai_step_of_dir(u, minus)
            bvar = self.eai_check_pos(c_div(px + sxp, 18),
                                      c_div(py + syp, 18), u[0]) and \
                (self.eai_check_pos(c_div(px, 18), c_div(py + syp, 18),
                                    u[0]) or
                 self.eai_check_pos(c_div(px + sxp, 18), c_div(py, 18),
                                    u[0]))
            mopen = self.eai_check_pos(c_div(px + sxm, 18),
                                       c_div(py + sym, 18), u[0]) and \
                (self.eai_check_pos(c_div(px, 18), c_div(py + sym, 18),
                                    u[0]) or
                 self.eai_check_pos(c_div(px + sxm, 18), c_div(py, 18),
                                    u[0]))
            if not mopen:
                if bvar:
                    return -1
            else:
                if not bvar:
                    return 1
        # decideRunByRandomRate(0x32): UNA llamada RNG (asm @0x6bb86).
        return 1 if self.eai_decide_run(0x32) else -1

    def eai_set_new_free_move(self, u):
        # setNewFreeMove @0x59370 (enemyai.c).
        dirb = self.eai_rand_less(4)
        px = s16(struct.unpack_from("<H", u, 0x92)[0])
        py = s16(struct.unpack_from("<H", u, 0x94)[0])
        tx = px + EAI_DIRVEC[dirb][0] * 0x12
        ty = py + EAI_DIRVEC[dirb][1] * 0x12
        if ty < 0x12 or tx < 0x12:
            return 0
        if tx >= s16(struct.unpack_from("<H", self.board, 0x5158)[0]) - 0x12:
            return 0
        if ty >= s16(struct.unpack_from("<H", self.board, 0x515a)[0]) - 0x12:
            return 0
        self.eai_set_new_target(u, 2, tx, ty, -1)
        return 1

    # --- enemyai: moveFieldUnitToTarget @0x6a2b4 (golden u70) ---
    def eai_probe(self, u, px, py):
        # probe: checkPositionMoveO(px/0x12, py/0x12, u[0], 0), div trunc C.
        return self.eai_check_pos(c_div(px, 18), c_div(py, 18), u[0], 0)

    def eai_remove_unit_position(self, tx, ty, idx):
        # removeUnitPosition @0x33598 (enemyai.c).
        board = self.board
        if tx < 0 or ty < 0 or tx >= s8(board[0x5155]) or \
                ty >= s8(board[0x5156]):
            return
        cell = tx * 0x33 + ty + 0x4728 + 4
        if board[cell] == (idx & 0xff):
            board[cell] = 0xff

    def eai_set_unit_map_obj_position(self, x, y, idx, force):
        # unitpool_set_unit_map_obj_position (unitpool.c:188): SOLO cota
        # superior (1:1 del C; sin borde inferior).
        board = self.board
        if x < s8(board[0x5155]) and y < s8(board[0x5156]) and \
                (force != 0 or s8(board[x * 0x33 + y + 0x4728 + 4]) == -1):
            board[x * 0x33 + y + 0x4728 + 4] = idx & 0xff
            return 1
        return 0

    def eai_move_map_p(self, u, sx, sy, force):
        # moveMapP @0x6a12c (enemyai.c).
        px = s16(struct.unpack_from("<H", u, 0x92)[0])
        py = s16(struct.unpack_from("<H", u, 0x94)[0])
        otx, oty = c_div(px, 18), c_div(py, 18)
        self.eai_remove_unit_position(otx, oty, u[0])
        npx = (px + sx) & 0xffff
        npy = (py + sy) & 0xffff
        struct.pack_into("<H", u, 0x92, npx)
        struct.pack_into("<H", u, 0x94, npy)
        ntx = c_div(s16(npx), 18)
        nty = c_div(s16(npy), 18)
        self.eai_set_unit_map_obj_position(ntx, nty, u[0], force)
        return 1 if (oty != nty or otx != ntx) else 0

    def eai_clamp_step(self, s, delta):
        if s != 0 and abs(delta) < abs(s):
            return delta
        return s

    def eai_rotate(self, d, step):
        return (d + step) % 8

    def eai_wall_branch(self, u, dirb, chase):
        # LAB_0006a83c.
        if chase == 0:
            return
        u[0x97] = dirb & 0xff
        wall = self.eai_get_wall_direction(u)
        if wall == 1:
            u[0x97] = self.eai_rotate(u[0x97], -1)
            u[0xb4] = 1
            u[0xb5] = 0
            u[0xb6] = 1
            u[0xb7] = 0
        else:
            u[0x97] = self.eai_rotate(u[0x97], 1)
            u[0xb4] = 1
            u[0xb5] = 0
            u[0xb6] = 0xff
            u[0xb7] = 0xff

    def eai_mft(self, u, chase):
        # moveFieldUnitToTarget @0x6a2b4 (enemyai.c).
        dx = dy = 0
        mode = s16(struct.unpack_from("<H", u, 0xa0)[0])
        if mode == 1:
            t = self.units[s16(struct.unpack_from("<H", u, 0xa2)[0])]
            dx = (s16(struct.unpack_from("<H", t, 0x92)[0]) -
                  s16(struct.unpack_from("<H", u, 0x92)[0]))
            dy = (s16(struct.unpack_from("<H", t, 0x94)[0]) -
                  s16(struct.unpack_from("<H", u, 0x94)[0]))
        elif mode == 2:
            dx = (s16(struct.unpack_from("<H", u, 0xa2)[0]) -
                  s16(struct.unpack_from("<H", u, 0x92)[0]))
            dy = (s16(struct.unpack_from("<H", u, 0xa4)[0]) -
                  s16(struct.unpack_from("<H", u, 0x94)[0]))
        elif mode == 0:
            dx = EAI_DIRVEC[u[0x97]][0] * 0x12
            dy = EAI_DIRVEC[u[0x97]][1] * 0x12
        dirb = eai_tdir1(dx, dy)
        if dirb == 8:
            return
        px = s16(struct.unpack_from("<H", u, 0x92)[0])
        py = s16(struct.unpack_from("<H", u, 0x94)[0])
        if s16(struct.unpack_from("<H", u, 0xb4)[0]) == 0:
            sx, sy = self.eai_step_of_dir(u, dirb)
            sx = self.eai_clamp_step(sx, dx)
            sy = self.eai_clamp_step(sy, dy)
            if not self.eai_probe(u, px + sx, py + sy):
                self.eai_wall_branch(u, dirb, chase)
                return
            if not self.eai_probe(u, px, py + sy):
                if not self.eai_probe(u, px + sx, py):
                    self.eai_wall_branch(u, dirb, chase)
                    return
            self.eai_move_map_p(u, sx, sy, 0)
            u[0x97] = dirb & 0xff
            struct.pack_into("<H", u, 0xb4, 0)
            struct.pack_into("<H", u, 0xb5, 0)
            return
        if chase == 0:
            struct.pack_into("<H", u, 0xb4, 0)
            return
        if mode == 1:
            t = self.units[s16(struct.unpack_from("<H", u, 0xa2)[0])]
            dx = (s16(struct.unpack_from("<H", t, 0x92)[0]) -
                  s16(struct.unpack_from("<H", u, 0x92)[0]))
            dy = (s16(struct.unpack_from("<H", t, 0x94)[0]) -
                  s16(struct.unpack_from("<H", u, 0x94)[0]))
            dirb = eai_tdir1(dx, dy)
            sx, sy = self.eai_step_of_dir(u, dirb)
            sx = self.eai_clamp_step(sx, dx)
            sy = self.eai_clamp_step(sy, dy)
            if self.eai_probe(u, px + sx, py + sy) and \
                (self.eai_probe(u, px, py + sy) or
                 self.eai_probe(u, px + sx, py)):
                self.eai_move_map_p(u, sx, sy, 0)
                u[0x97] = dirb & 0xff
                struct.pack_into("<H", u, 0xb4, 0)
                struct.pack_into("<H", u, 0xb5, 0)
                return
        # LAB_0006a6c2: 8 intentos; indice dirvec = dir rotada u[0x97],
        # test diagonal = paridad de la dir objetivo (1:1 del asm).
        for _ in range(8):
            u[0x97] = self.eai_rotate(u[0x97], s8(u[0xb6]))
            sp = u[0x83]
            dvx, dvy = EAI_DIRVEC[u[0x97]]
            if dirb & 1:
                sx = c_div(sp * dvx * 7, 10)
                sy = c_div(sp * dvy * 7, 10)
            else:
                sx = dvx * sp
                sy = dvy * sp
            if sx != 0 and abs(sx) < abs(dx) and sy != 0 and abs(sy) < abs(dy):
                sx = dx
                sy = dy
            if self.eai_probe(u, px + sx, py + sy) and \
                (self.eai_probe(u, px, py + sy) or
                 self.eai_probe(u, px + sx, py)):
                self.eai_move_map_p(u, sx, sy, 0)
                if u[0x97] != dirb:
                    return
                struct.pack_into("<H", u, 0xb4, 0)
                struct.pack_into("<H", u, 0xb5, 0)
                return
            u[0x97] = self.eai_rotate(u[0x97], -s8(u[0xb6]))

    def eai_rce(self, u):
        # resetCardEffect @0x576de (enemyai.c). set_status = setUnitStatus
        # @0x68df0 con st=0: si status_96 != 0 limpia frame 0xac y pone
        # status_96 = 0; st=0 retorna sin mas.
        if u[0xd4] == 0x22:
            if u[0x96] != 0:
                struct.pack_into("<H", u, 0xac, 0)
            u[0x96] = 0
            u[0xc9] = 0
        u[0xd4] = 0xff
        struct.pack_into("<H", u, 0xd6, 0xffff)
        u[0xd5] = 0xff

    def eai_decide_run(self, rate):
        # decideRunByRandomRate @0x6bb80 (ELF): UNA llamada getRandom(10000);
        # el resto del rate logic decide con ese valor (asm @0x6bb86).
        v = self.eai_rand_less(10000)
        if rate <= 0:
            return 0
        if rate > 100:
            return 1
        if 100 % rate == 0:
            return 1 if v % (100 // rate) == 0 else 0
        return 1 if v % 100 < rate else 0

    def us_rng(self, rate):
        # unitstat_rng del driver: LCG seed 1 + rate logic de
        # decideRunByRandomRate (una llamada, v = (lcg>>16) % 10000).
        self.us_lcg = (self.us_lcg * 1103515245 + 12345) & 0xFFFFFFFF
        v = (self.us_lcg >> 16) % 10000
        if rate <= 0:
            return 0
        if rate > 100:
            return 1
        if 100 % rate == 0:
            return 1 if v % (100 // rate) == 0 else 0
        return 1 if v % 100 < rate else 0

    def eai_set_unit_status(self, u, st):
        # setUnitStatus @0x68df0 (unitstat.c) con hooks del driver
        # (is_hero -> 1, rng = decideRunByRandomRate; sin linea STATUS:
        # cli_eai_set_status es silencioso).
        if u[0x96] != (st & 0xff):
            struct.pack_into("<H", u, 0xac, 0)
        u[0x96] = st & 0xff
        if st == 5:
            if s16(struct.unpack_from("<H", u, 0xac)[0]) == 0:
                b = u[0xc9]
                if b != 2 and b != 4:
                    u[0xca] = b
                    struct.pack_into("<i", u, 0xd0,
                                     struct.unpack_from("<i", u, 0xcc)[0])
                    if b < 8:
                        mask = 1 << b
                        if mask & 0xb9:
                            u[0xc9] = 4
                            struct.pack_into("<i", u, 0xcc, 0xFFFFFF)
                        elif mask & 6:
                            u[0xc9] = 2
                            struct.pack_into("<i", u, 0xcc, 10)
            return
        if st < 6:
            if st != 4:
                return
        elif st != 0xb:
            if st != 0x2d:
                return
            if struct.unpack_from("<i", u, 0xcc)[0] == 0xFFFFFF:
                u[0xc9] = 0
            return
        if u[0x96] == 4 and u[0x12] == 10 and self.us_rng(0x5a):
            u[0x14] = 0

    def eai_get_enemy_type(self, u):
        # getEnemyType @0x5b44c (unitpool.c): tabla @0x778e7.
        tab = [0, 0, 0, 1, 1, 1, 2, 4, 0, 3, 3]
        return -1 if u[0x12] > 0xa else tab[u[0x12]]

    def eai_close_p(self, a, b, range2):
        # closeUnitBetweenP @0x57ae8 (enemyai.c).
        dx = (s16(struct.unpack_from("<H", a, 0x92)[0]) -
              s16(struct.unpack_from("<H", b, 0x92)[0]))
        dy = (s16(struct.unpack_from("<H", a, 0x94)[0]) -
              s16(struct.unpack_from("<H", b, 0x94)[0]))
        return ((dx * dx + dy * dy) & 0xFFFFFFFF) <= (range2 & 0xFFFFFFFF)

    def eai_search_target(self, u, range2):
        # searchAndSetEnemyTarget @0x57b80 (enemyai.c), mode 1.
        a6 = s16(struct.unpack_from("<H", u, 0xa6)[0])
        if a6 == 0:
            count = s8(self.counts[1])
            lst = self.unit_index[0x28:]
        elif a6 == 1:
            count = s8(self.counts[0])
            lst = self.unit_index[:0x28]
        else:
            count = 0
            lst = []
        best = 0xf4240
        best_i = -1
        for i in range(count):
            t = self.units[lst[i]]
            if t[0x96] == 4:
                continue
            d2 = ((s16(struct.unpack_from("<H", u, 0x92)[0]) -
                   s16(struct.unpack_from("<H", t, 0x92)[0])) ** 2 +
                  (s16(struct.unpack_from("<H", u, 0x94)[0]) -
                   s16(struct.unpack_from("<H", t, 0x94)[0])) ** 2) & 0xFFFFFFFF
            if d2 < best:
                best = d2
                best_i = i
        if best > (range2 & 0xFFFFFFFF) or best_i < 0:
            return 0
        struct.pack_into("<H", u, 0xa0, 1)
        struct.pack_into("<H", u, 0xa2,
                         self.units[lst[best_i]][0] & 0xffff)
        struct.pack_into("<H", u, 0xb4, 0)
        if a6 == 1:
            return 0 if self.eai_get_enemy_type(u) == 4 else 1
        return 1

    def eai_eupd(self, u, e_range, eualen):
        # updateEnemyUnitCommon @0x64260 (ELF 0x54260; sin gate 0xd8: el
        # caller original updateEnemyParty tampoco lo comprueba).
        units = self.units
        mtype = s16(struct.unpack_from("<H", self.emap,
                                       self.emapid * 0x24)[0])

        def s16r(rec, off):
            return s16(struct.unpack_from("<H", rec, off)[0])

        if u[0x96] != 4 and s16r(u, 0xac) % 5 == 0 and s8(u[0x2e]) > 0:
            poi = s8(u[0x2e])
            hp = struct.unpack_from("<i", u, 0x1c)[0] - poi
            struct.pack_into("<i", u, 0x1c, hp)
            self.lines.append("DMG 0 %d %d %d" %
                              (s16r(u, 0x92), s16r(u, 0x94), poi))
            if hp < 1:
                struct.pack_into("<i", u, 0x1c, 0)
                self.lines.append("REWARD %d" % u[0])
                self.lines.append("EVENT 2 11 7 %d" % s16r(u, 2))
                self.eai_set_unit_status(u, 4)

        if u[0x96] != 4:
            if u[0xd5] < 0x80:
                u[0xd5] = (u[0xd5] - 1) & 0xff
                if u[0xd5] == 0xff:
                    self.eai_rce(u)

        st = u[0x96]
        if st == 3:
            tidx = s16r(u, 0xa2)
            if tidx == -1 or units[tidx][0x96] == 4:
                self.eai_set_unit_status(u, 0)
                u[0xa0] = 0
                u[0xa1] = 0
                struct.pack_into("<H", u, 0xa2, 0xffff)
                return
            t = units[tidx]
            range2 = struct.unpack_from("<i", u, 0x14)[0] & 0xFFFFFFFF
            if not self.eai_close_p(u, t, range2):
                gate = 0xf0 if mtype == 6 else 0x3c
                if s16r(u, 0xac) < gate:
                    self.eai_mft(u, 1)
                    return
                self.eai_set_unit_status(u, 0)
            else:
                u[0x97] = eai_tdir_u(u, t) & 0xff
                if s16r(u, 0xae) > 0:
                    return
                self.eai_set_unit_status(u, 2)
            return
        if st < 4:
            if st == 1:
                px = s16r(u, 0x92)
                py = s16r(u, 0x94)
                if not self.eai_check_pos(c_div(px, 0x12),
                                          c_div(py, 0x12), u[0], 1):
                    if not self.eai_decide_run(0x32):
                        u[0x97] = (u[0x97] + 1) % 8
                        struct.pack_into("<H", u, 0xb4, 1)
                        u[0xb5] = 0
                        u[0xb6] = 0xff
                        u[0xb7] = 0xff
                        return
                    u[0x97] = (u[0x97] - 1) % 8
                    struct.pack_into("<H", u, 0xb4, 1)
                    u[0xb5] = 0
                    u[0xb6] = 1
                    u[0xb7] = 0
                    return
                self.eai_mft(u, 0)
                if (s16r(u, 0xa0) == 2 and
                        (s16r(u, 0xa2) != s16r(u, 0x92) or
                         s16r(u, 0xa4) != s16r(u, 0x94)) and
                        s16r(u, 0xac) < 0xf):
                    return
                self.eai_set_unit_status(u, 0)
                return
            if st == 2:
                if eualen < 1:
                    return
                if s16r(u, 0xac) % eualen == eualen - 1:
                    self.lines.append("AACT %d" % u[0])
                return
            if st == 0:
                if mtype != 6:
                    if self.eai_search_target(u, e_range):
                        self.eai_set_unit_status(u, 3)
                        return
                if not self.eai_set_new_free_move(u):
                    return
                self.eai_set_unit_status(u, 1)
                return
            return
        if st == 5:
            if s16r(u, 0xac) < 2:
                return
            u[0xc9] = u[0xca]
            struct.pack_into("<i", u, 0xcc,
                             struct.unpack_from("<i", u, 0xd0)[0])
            if s16r(u, 0xac) < 8:
                return
            if u[0xd4] == 0x22:
                self.eai_set_unit_status(u, 0x2d)
                return
            self.eai_set_unit_status(u, 0)
            if mtype != 6:
                return
            if self.eai_search_target(u, e_range):
                self.eai_set_unit_status(u, 3)
            return
        if st == 4:
            if s16r(u, 0xa6) != 1:
                return
            if s16r(u, 0xac) < 6:
                return
            if self.eai_get_enemy_type(u) == 4:
                self.eai_boss = 0
            self.lines.append("DMG 8 %d %d 8" %
                              (s16r(u, 0x92), s16r(u, 0x94)))
            self.lines.append("PART %d %d 1 3 0" %
                              (s16r(u, 0x92), s16r(u, 0x94) - 0x28))
            self.lines.append("DEL 1 %d" % u[0])
            return
        if st == 0xa:
            if s16r(u, 0xac) < 5:
                return
            self.eai_set_unit_status(u, 0)
            return
        if st == 0x2d:
            if u[0xd4] == 0x22:
                u[0x97] = (u[0x97] + 2) % 8
            return

    def eai_ubidx(self, kind, skill):
        # getUnitUseBuffIndex @0x66a54 (combat.c): primera coincidencia
        # de kind en skill_use_tbl (short @i*0x1a+4, 0x62 filas); cuenta
        # matches previos si i == skill; -1 si la fila nunca coincide.
        if self.sutbl is None:
            return -1
        matches = 0
        for i in range(0x62):
            if self.sutbl[i] == kind:
                if i == skill:
                    return matches
                matches += 1
        return -1

    # --- dump identico al CLI ---
    def dump(self):
        self.lines.append("WCS %d" % self.wcs)
        self.lines.append("AC %d" % self.rds16(0xac))
        self.lines.append("DELAY %d" % self.delay)
        self.lines.append("NEXT %d" % self.next)
        self.lines.append("CURSOR %d" % self.cursor)
        self.lines.append("STATE2 %d" % self.state2)
        self.lines.append("FLAG64 %d" % self.flag64)
        self.lines.append("FLAG60 %d" % self.flag60)
        self.lines.append("QBYTE %d" % self.qbyte)
        self.lines.append("SACT %d" % self.sword_active)
        self.lines.append("STATMODE %d" % self.statmode)
        if 0 <= s8(self.hero_idx) < HERO_N:
            ht = self.hero_tbl[s8(self.hero_idx)]
        else:
            ht = -1
        self.lines.append("HEROTBL %d" % ht)
        self.lines.append("ACTION %d" % self.action_byte)
        self.lines.append("TRACE %d %d %d" % (self.trace_flag,
                                              s8(self.trace_dir),
                                              self.trace_cnt))
        for t in range(min(self.trace_cnt, 10)):
            self.lines.append("PT %d %d %d" % (t, self.trace_x[t],
                                               self.trace_y[t]))
        self.lines.append("PX %d PY %d" % (self.px, self.py))
        self.lines.append("DIR %d" % self.dir)

    def hexify(self):
        a = ["hero=%d" % s8(self.hero_idx), "cidx=%d" % self.combo_idx,
             "wcs=%d" % self.wcs, "state=%d" % self.state,
             "state2=%d" % self.state2, "gate6c=%d" % self.gate6c,
             "delay=%d" % self.delay, "next=%d" % self.next,
             "flag64=%d" % self.flag64, "flag60=%d" % self.flag60,
             "special=%d" % self.special, "keygate=%d" % self.keygate,
             "want=%d" % self.want, "hero2=%d" % self.hero2,
             "cursor=%d" % self.cursor, "qbyte=%d" % self.qbyte,
             "ac=%d" % self.rds16(0xac), "dir=%d" % self.dir,
             "px=%d" % self.px, "py=%d" % self.py,
             "traceflag=%d" % self.trace_flag,
             "tracecnt=%d" % self.trace_cnt,
             "tracedir=%d" % s8(self.trace_dir),
             "tblA=" + self.tbl_a.hex(),
             "tblB=" + self.tbl_b.hex(),
             "tblC=" + self.tbl_c.hex(),
             "tblD=" + self.tbl_d.hex(),
             "herotbl=" + self.hero_tbl.hex(),
             "acttbl=" + self.act_tbl.hex(),
             "dirtbl=" + self.dir_tbl.hex(),
             "hit=" + self.hit_tbl.hex(),
             "area0=" + self.area_tbl[0].hex(),
             "area1=" + self.area_tbl[1].hex(),
             "area2=" + self.area_tbl[2].hex(),
             "area3=" + self.area_tbl[3].hex(),
             "area4=" + self.area_tbl[4].hex(),
             "caeA=" + CAE_A.hex(),
             "caeB=" + CAE_B.hex(),
             "caeC=" + CAE_C.hex(),
             "t12=" + self.t12.hex()]
        return a


def run_cli(fn, args):
    p = subprocess.run([BIN, ASSETS, "combo", fn] + args,
                       capture_output=True, text=True)
    if p.returncode != 0:
        raise RuntimeError("combo %s rc=%d: %s" % (fn, p.returncode,
                                                   p.stderr.strip()))
    return p.stdout.splitlines()


FAILS = []


def check(name, fn, env, extra=None):
    """Aplica extras al espejo, captura el estado INICIAL como args del
    CLI, corre el espejo y compara su salida linea a linea con el
    binario."""
    extra = dict(extra or {})
    if fn == "mft":
        env.u[0x97] = env.dir & 0xff   # el CLI escribe dir= en leader[0x97]
    cli_args = env.hexify()
    for k, v in extra.items():
        if k in ("wall", "occ"):
            items = v if (k == "occ" and isinstance(v, list)) else [v]
            for item in items:
                parts = item.split(":")
                x, y = int(parts[0], 0), int(parts[1], 0)
                if k == "wall":
                    env.board[x * 0x33 + y + 0xd] = 1
                else:
                    env.board[x * 0x33 + y + 0x472c] = \
                        int(parts[2], 0) & 0xff
                cli_args.append("%s=%s" % (k, item))
        elif k in ("step", "dx", "dy", "tx", "ty", "flag5"):
            cli_args.append("%s=%d" % (k, v))
        elif k == "oa6":
            oa6 = int(v, 0) if isinstance(v, str) else int(v)
            occ_i = int(extra["occ"].split(":")[2], 0)
            struct.pack_into("<H", env.units[occ_i], 0xa6, oa6)
            cli_args.append("oa6=%d" % oa6)
        elif k == "idx":
            cli_args.append("idx=%d" % v)
        elif k == "gate":
            env.attack_dir_gate = v
            cli_args.append("gate=%d" % v)
        elif k == "a6":
            struct.pack_into("<H", env.u, 0xa6, v & 0xffff)
            cli_args.append("a6=%d" % v)
        elif k == "ui":
            for ue, up in v:
                env.unit_index[ue] = up
                cli_args.append("ui=%d:%d" % (ue, up))
        elif k == "uc":
            env.counts = list(v)
            cli_args.append("uc=%d:%d" % tuple(v))
        elif k == "uw":
            for uu, uo, uval, uw2 in v:
                if uw2 == 2:
                    struct.pack_into("<H", env.units[uu], uo, uval & 0xffff)
                else:
                    env.units[uu][uo] = uval & 0xff
                if uu == 0 and uo == 0x92:
                    env.px = uval & 0xffff
                if uu == 0 and uo == 0x94:
                    env.py = uval & 0xffff
                cli_args.append("u=%d:%d:%d:%d" % (uu, uo, uval, uw2))
        elif k in ("ax", "ay", "aw", "ah", "afly", "askill",
                   "auidx", "adir"):
            cli_args.append("%s=%d" % (k, v))
        elif k == "elcg":
            env.lcg = v
            cli_args.append("elcg=%d" % v)
        elif k in ("edx", "edy", "emode", "ex", "ey", "edir",
                   "epw", "eph", "echase", "eurange", "eualen",
                   "eumapid", "csize", "cscale", "sdir",
                   "imax", "iid", "iwsid", "gidx", "gflag", "ipuidx",
                   "rmmmon", "rmmamt", "rmmflg", "uix", "uiy", "uiw",
                   "uih", "ubx", "ubw", "ubh", "uba5", "uba6",
                   "ptlo", "pthi", "pt0lo", "pt0hi", "gsaval", "gsctv",
                   "nival", "nlcv", "stpv", "slgv", "sselv",
                   "sdiyv", "sdiy2v", "gisiv", "sbidxv"):
            if k == "eumapid":
                env.emapid = v
            cli_args.append("%s=%d" % (k, v))
        elif k == "emaptype":
            struct.pack_into("<H", env.emap, 0, v & 0xffff)
            cli_args.append("eumap=" +
                            struct.pack("<H", v & 0xffff).hex())
        elif k == "dir":
            env.dir = v
            cli_args.append("dir=%d" % v)
        elif k in ("ukind", "usk"):
            cli_args.append("%s=%d" % (k, v))
        elif k == "suk":
            env.sutbl = list(v) + [0] * (0x62 - len(v))
            cli_args.append("suk=" + ",".join(str(x) for x in v))
        elif k == "iinv":
            env.icpi_inv = bytearray(0x6a * 8)
            raw = bytes.fromhex(v)
            env.icpi_inv[:len(raw)] = raw
            cli_args.append("iinv=" + v)
        elif k == "gtab":
            env.gsi_tab = [0] * 0x100
            raw = bytes.fromhex(v)
            for j in range(len(raw) // 2):
                env.gsi_tab[j] = struct.unpack_from("<H", raw, j * 2)[0]
            cli_args.append("gtab=" + v)
        elif k == "irec":
            items = v if isinstance(v, list) else [v]
            for item in items:
                ri, rhx = item.split(":", 1)
                ri = int(ri, 0)
                raw = bytes.fromhex(rhx)
                off = ri * 0x6a
                env.icpi_inv[off:off + len(raw)] = raw
                cli_args.append("irec=%d:%s" % (ri, rhx))
        elif k in ("crow", "cmatch"):
            cli_args.append("%s=%d" % (k, v))
        elif k == "sltv":
            cli_args.append("sltv=" + v)
    if fn == "eupd":
        env.u[0x97] = env.dir & 0xff   # el CLI escribe dir= en leader[0x97]
    env.sync()
    expected = []
    if fn == "setcombo":
        env.set_combo()
    elif fn == "reset":
        env.reset_combo()
    elif fn == "special":
        env.check_special_combo_key()
    elif fn == "update":
        env.update_combo()
    elif fn == "commonact":
        env.common_act()
    elif fn == "hitweapon":
        env.hit_weapon_attack()
    elif fn == "swa":
        env.search_sword_unit_attack()
    elif fn == "cae":
        env.create_attack_effect(env.u, extra["crow"],
                                 extra.get("cmatch", 0))
    elif fn == "aer":
        env.attack_enemy_area(env.u, 0, extra["ax"], extra["ay"],
                              extra["aw"], extra["ah"],
                              extra.get("afly", 0),
                              extra.get("askill", -1))
    elif fn == "aec":
        env.attack_enemy_area(env.u, 1, extra["ax"], extra["ay"],
                              extra["aw"], 0,
                              extra.get("afly", 0),
                              extra.get("askill", -1))
    elif fn == "aeu":
        env.attack_enemy_using_skill(extra["askill"],
                                     extra.get("auidx", 0),
                                     extra.get("adir", 0),
                                     extra["ax"], extra["ay"])
    elif fn == "etd":
        env.lines.append("ETD %d" % eai_tdir1(extra["edx"],
                                              extra["edy"]))
    elif fn == "esnt":
        u = env.u
        env.eai_set_new_target(u, extra["emode"], extra["ex"],
                               extra["ey"], extra.get("edir", 0))
        env.dir = u[0x97]
        env.lines.append("SNT %d %d %d %d %d" %
                         (s16(struct.unpack_from("<H", u, 0xa0)[0]),
                          s16(struct.unpack_from("<H", u, 0xa2)[0]),
                          s16(struct.unpack_from("<H", u, 0xa4)[0]),
                          u[0x97],
                          s16(struct.unpack_from("<H", u, 0xb4)[0])))
    elif fn == "ewall":
        env.lines.append("EW %d" % env.eai_get_wall_direction(env.u))
    elif fn == "efm":
        struct.pack_into("<H", env.board, 0x5158,
                         extra.get("epw", 0) & 0xffff)
        struct.pack_into("<H", env.board, 0x515a,
                         extra.get("eph", 0) & 0xffff)
        r = env.eai_set_new_free_move(env.u)
        u = env.u
        env.lines.append("EFM %d %d %d" %
                         (r, s16(struct.unpack_from("<H", u, 0xa2)[0]),
                          s16(struct.unpack_from("<H", u, 0xa4)[0])))
    elif fn == "rce":
        u = env.u
        env.eai_rce(u)
        env.lines.append("RCE %d %d %d %d %d %d" %
                         (u[0x96],
                          s16(struct.unpack_from("<H", u, 0xac)[0]),
                          u[0xc9], u[0xd4], u[0xd5],
                          s16(struct.unpack_from("<H", u, 0xd6)[0])))
    elif fn == "eupd":
        u = env.u
        struct.pack_into("<H", env.board, 0x5158,
                         extra.get("epw", 0) & 0xffff)
        struct.pack_into("<H", env.board, 0x515a,
                         extra.get("eph", 0) & 0xffff)
        env.eai_eupd(u, extra.get("eurange", 0), extra.get("eualen", 0))
        env.px = s16(struct.unpack_from("<H", u, 0x92)[0])
        env.py = s16(struct.unpack_from("<H", u, 0x94)[0])
        env.dir = u[0x97]
        env.lines.append(
            "EUPD %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d %d" %
            (u[0x96],
             s16(struct.unpack_from("<H", u, 0xac)[0]),
             struct.unpack_from("<i", u, 0x1c)[0],
             u[0x2e],
             s16(struct.unpack_from("<H", u, 0xa0)[0]),
             s16(struct.unpack_from("<H", u, 0xa2)[0]),
             u[0x97],
             s16(struct.unpack_from("<H", u, 0x92)[0]),
             s16(struct.unpack_from("<H", u, 0x94)[0]),
             s16(struct.unpack_from("<H", u, 0xb4)[0]),
             u[0xb6],
             u[0xc9], u[0xca],
             struct.unpack_from("<i", u, 0xcc)[0],
             struct.unpack_from("<i", u, 0xd0)[0],
             u[0xd4], u[0xd5],
             s16(struct.unpack_from("<H", u, 0xae)[0])))
        env.lines.append("BOSSOUT %d" % env.eai_boss)
    elif fn == "ubidx":
        env.lines.append("UBIDX %d" % env.eai_ubidx(extra["ukind"],
                                                    extra["usk"]))
    elif fn == "css":
        env.lines.append("CSS %d" % calc_scaled_size(extra["csize"],
                                                     extra["cscale"]))
    elif fn == "sud":
        # setUnitDirection @0x58de8 (combat.c): u[0x97] = dir (strb).
        env.u[0x97] = extra["sdir"] & 0xff
        env.dir = env.u[0x97]
        env.lines.append("SUD %d" % env.u[0x97])
    elif fn == "icpi":
        env.lines.append("ICPI %d" % item_count_plus_idx(
            env.icpi_inv, extra["imax"], extra["iid"]))
    elif fn == "iws":
        env.lines.append("IWS %d" % get_weapon_style(extra["iwsid"]))
    elif fn == "gsi":
        env.lines.append("GSI %d" % get_sort_index(
            extra["gidx"], extra.get("gflag", 0), env.gsi_tab))
    elif fn == "ipu":
        env.lines.append("IPU %d" % is_portal_unit(extra["ipuidx"]))
    elif fn == "rmm":
        env.lines.append("RMM %d" % reset_my_money(
            extra["rmmmon"], extra["rmmamt"],
            extra.get("rmmflg", 0)))
    elif fn == "sbui":
        box = [0] * 6
        btn = [0] * 9
        set_box_ui_info(box, extra["uix"], extra["uiy"],
                        extra["uiw"], extra["uih"])
        # BOX se imprime via getBoxUIInfo @0x28cf4 (devuelve el puntero
        # del record; ingamemenu_get_box_ui_info en el port).
        env.lines.append("BOX " + " ".join(str(v) for v in box))
        set_button_ui_info_by_box_info(box, btn, extra["ubx"],
                                       extra["ubw"], extra["ubh"],
                                       extra.get("uba5", 0))
        # BTN se imprime via getButtonUIInfo @0x28d64 (puntero del
        # record; ingamemenu_get_button_ui_info en el port).
        env.lines.append("BTN " + " ".join(str(v) for v in btn))
    elif fn == "sbbb":
        btn = [0] * 9
        set_button_ui_base_info(btn, extra["uix"], extra["uiy"],
                                extra["uiw"], extra["uih"],
                                extra.get("uba5", 0),
                                extra.get("uba6", 0))
        env.lines.append("BTN " + " ".join(str(v) for v in btn))
    elif fn == "ppt":
        r, rec0, rec1 = process_time_pair(
            extra["ptlo"], extra["pthi"],
            extra["pt0lo"], extra["pt0hi"])
        env.lines.append("PPT %d %d %d" % (r, rec0, rec1))
    elif fn == "gsa":
        env.lines.append("GSA %d" % grp_set_alpha(extra["gsaval"]))
    elif fn == "gsct":
        env.lines.append("GSCT %d" % grp_scale_type(extra["gsctv"]))
    elif fn == "sni":
        env.lines.append("SNI %d" % set_notice_index(0, extra["nival"]))
    elif fn == "snlc":
        env.lines.append("SNLC %d" % set_notice_total_line_count(
            0, extra["nlcv"]))
    elif fn == "slt":
        env.lines.append("SLT %d" % set_locale_type(extra["sltv"]))
    elif fn == "stp":
        env.lines.append("STP %d" % set_touch_phone(extra["stpv"]))
    elif fn == "ittp":
        env.lines.append("ITTP %d" % set_touch_phone(0))
    elif fn == "itss":
        env.lines.append("ITSS 1")
    elif fn == "gpv":
        env.lines.append("GPV %s" % get_platform_version())
    elif fn == "slg":
        env.lines.append("SLG %d" % set_logo_status(extra["slgv"]))
    elif fn == "ssel":
        env.lines.append("SSEL %d" % set_select_index(extra["sselv"]))
    elif fn == "sdiy":
        env.lines.append("SDIY %d" %
                         set_draw_item_info_start_y(extra["sdiyv"]))
    elif fn == "sdiy2":
        env.lines.append("SDIY2 %d" %
                         set_draw_item_info_start_y2(extra["sdiy2v"]))
    elif fn == "gisi":
        env.lines.append("GISI %d" % item_select_index(extra["gisiv"]))
    elif fn == "sbidx":
        env.lines.append("SBIDX %d" %
                         set_button_info_index(extra["sbidxv"]))
    elif fn == "mdir":
        env.lines.append("MDIR %d" % mini_dir_old(extra["adir"]))
    elif fn == "mft":
        u = env.u
        env.eai_mft(u, extra.get("echase", 0))
        env.px = s16(struct.unpack_from("<H", u, 0x92)[0])
        env.py = s16(struct.unpack_from("<H", u, 0x94)[0])
        env.dir = u[0x97]
        env.lines.append("MFT %d %d %d %d %d %d %d" %
                         (env.px, env.py, u[0x97],
                          s16(struct.unpack_from("<H", u, 0xb4)[0]),
                          u[0xb5], u[0xb6], u[0xb7]))
    elif fn == "movemap":
        env.move_map_sword(extra.get("dir", env.dir), extra["step"])
    elif fn == "movep":
        expected.append("MOVED %d" % env.move_map_p(extra["dx"],
                                                    extra["dy"],
                                                    extra.get("flag5", 0)))
    elif fn == "checkpos":
        expected.append("CHECKPOS %d" % env.check_position_move_o(
            extra["tx"], extra["ty"], extra["idx"],
            extra.get("flag5", 0)))
    else:
        raise AssertionError(fn)
    env.dump()
    expected += env.lines
    got = run_cli(fn, cli_args)
    if got != expected:
        FAILS.append(name)
        print("FALLA %s" % name)
        print("  cmd: %s combo %s %s" % (BIN, fn,
                                         " ".join(cli_args[:6])) + " ...")
        for i in range(max(len(got), len(expected))):
            g = got[i] if i < len(got) else "<falta>"
            e = expected[i] if i < len(expected) else "<sobra>"
            if g != e:
                print("  linea %d: esperado '%s' obtenido '%s'" % (i, e, g))
    else:
        print("OK %s" % name)


def main():
    # 1. setCombo cadena activa: next=8 de tblD[0x14+0] (row=hero2*5+wcs),
    #    cursor 0->1 (limite tblA[1]=9), sum_a = tblA[0] (cidx=1),
    #    sum_b1 excluyendo bit7 (18), sum_b2 inclusivo (25).
    e = ComboEnv()
    e.tbl_a = hexbuf("0209000000", TBL_A_N)
    e.tbl_c = hexbuf("00ff", TBL_C_N)
    e.tbl_d = hexbuf("00" * 20 + "08", TBL_D_N)
    e.tbl_b = hexbuf("00" * 50 + "01028004050607", TBL_B_N)
    e.combo_idx = 1
    e.wcs = 1
    check("setcombo_cadena", "setcombo", e)

    # 2. setCombo con tblC[wcs] inactivo: escribe 0xff, cursor 0, next 0.
    e = ComboEnv()
    e.tbl_a = hexbuf("01", TBL_A_N)
    e.combo_idx = 1
    e.wcs = 0
    check("setcombo_inactivo", "setcombo", e)

    # 3. setCombo neutro con hero < 0 (wcs intacto).
    e = ComboEnv()
    e.hero_idx = -1
    e.wcs = 7
    check("setcombo_hero_neg", "setcombo", e)

    # 4. resetCombo: tblC[0]=0, next=0xff, wcs=-1, herotbl[0]=0xff,
    #    flag60=0.
    e = ComboEnv()
    e.wcs = 3
    e.flag60 = 1
    check("reset", "reset", e)

    # 5. updateCombo: tick con flag64 -> setCombo (wcs 5->6->0 con tablas
    #    a 0 y ac<delay corta); el STATUS sale al final del dump de lines.
    e = ComboEnv()
    e.state = 8
    e.wr16(0xac, 200)
    e.delay = 10
    e.flag64 = 1
    e.gate6c = 1
    e.wcs = 5
    check("update_flag64", "update", e)

    # 6. updateCombo con flag64 ya 0: STATUS y return sin setCombo
    #    (wcs 5->6 queda).
    e = ComboEnv()
    e.state = 8
    e.wr16(0xac, 200)
    e.delay = 10
    e.wcs = 5
    check("update_status", "update", e)

    # 7. updateCombo hero 2 con special y herotbl[2] libre: flag60=1 y
    #    setCombo ((mask<<29) negativo para idx 2).
    e = ComboEnv()
    e.hero_idx = 2
    e.state = 8
    e.wr16(0xac, 200)
    e.delay = 10
    e.special = 1
    e.hero_tbl[2] = 0
    e.wcs = 5
    check("update_hero2", "update", e)

    # 8. updateCombo hero 4: (mask<<29) >= 0 -> return sin setCombo
    #    (wcs 5->6, delay/flag64 intactos, sin STATUS).
    e = ComboEnv()
    e.hero_idx = 4
    e.state = 8
    e.wr16(0xac, 200)
    e.delay = 10
    e.flag64 = 1
    e.wcs = 5
    check("update_hero4_corto", "update", e)

    # 9. key especial idx!=2 con sword_queue: qbyte=flag64, state2=8,
    #    dir==want -> herotbl[idx]=flag64; delay no tocado.
    e = ComboEnv()
    e.qbyte = 1
    e.next = 0xff
    e.keygate = 1
    e.hero_tbl[0] = 0x80
    e.want = 2
    e.dir = 2
    e.delay = 7
    check("special_queue", "special", e)

    # 10. key especial con qbyte 0 y keygate>0 -> flag64=1.
    e = ComboEnv()
    e.keygate = 1
    e.hero_tbl[0] = 0x80
    check("special_keygate", "special", e)

    # 11. key especial idx==2: tabla de casos (cidx 1 -> 3).
    e = ComboEnv()
    e.hero_idx = 2
    e.special = 1
    e.combo_idx = 1
    e.hero_tbl[2] = 0x80
    check("special_idx2", "special", e)

    # 12. key especial idx==2 con cidx>2: herotbl = flag60 (0).
    e = ComboEnv()
    e.hero_idx = 2
    e.special = 1
    e.combo_idx = 3
    e.hero_tbl[2] = 0x80
    check("special_idx2_c3", "special", e)

    # 13. key especial idx==2 con flag60: return sin tocar.
    e = ComboEnv()
    e.hero_idx = 2
    e.special = 1
    e.flag60 = 1
    e.combo_idx = 1
    e.hero_tbl[2] = 0x80
    check("special_idx2_flag60", "special", e)

    # 14. moveMapSword libre: step 2 px en dir 1 (189 -> 191).
    e = ComboEnv()
    e.dir_tbl = hexbuf(DIR, TBL_N) if False else hexbuf(DIRT, DIR_N)
    e.dir = 1
    check("movemap_libre", "movemap", e, {"dir": 1, "step": 2})

    # 15. moveMapSword con wall en el medio paso (tile 11,10): no se mueve.
    e = ComboEnv()
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.dir = 1
    check("movemap_wall_medio", "movemap", e,
          {"dir": 1, "step": 18, "wall": "11:10"})

    # 16. moveMapSword con ocupante no-NPC en destino: bloqueado.
    e = ComboEnv()
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.dir = 1
    check("movemap_occ", "movemap", e,
          {"dir": 1, "step": 18, "occ": "11:10:1"})

    # 17. moveMapSword dir 2 (0,-1) step 9: py 189 -> 180.
    e = ComboEnv()
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.dir = 2
    check("movemap_dir2", "movemap", e, {"dir": 2, "step": 9})

    # 18. moveMapP cambio de tile: dx=18 -> tile 11 (MOVED 1).
    e = ComboEnv()
    check("movep_tile", "movep", e, {"dx": 18, "dy": 0})

    # 19. checkPositionMoveO variantes.
    cases = [("checkpos_libre", {}),
             ("checkpos_wall", {"wall": "5:5"}),
             ("checkpos_occ", {"occ": "5:5:1"}),
             ("checkpos_occ_flag5", {"occ": "5:5:1", "flag5": 1}),
             ("checkpos_self", {"occ": "5:5:0"}),
             ("checkpos_7f", {"occ": "5:5:127"}),
             ("checkpos_7f_flag5", {"occ": "5:5:127", "flag5": 1}),
             ("checkpos_a6_2", {"occ": "5:5:1", "oa6": 2}),
             ("checkpos_a6_2_flag5", {"occ": "5:5:1", "oa6": 2,
                                      "flag5": 1}),
             ("checkpos_a6_1_flag5", {"occ": "5:5:1", "oa6": 1,
                                      "flag5": 1}),
             ("checkpos_a6_3", {"occ": "5:5:1", "oa6": 3}),
             ("checkpos_borde", {"tx": 31, "ty": 31}),
             ("checkpos_fuera", {"tx": 32, "ty": 5}),
             ("checkpos_neg", {"tx": -1, "ty": 5})]
    for name, extra in cases:
        e = ComboEnv()
        kw = {"tx": 5, "ty": 5, "idx": 0}
        kw.update({k: v for k, v in extra.items()
                   if k not in ("wall", "occ")})
        check(name, "checkpos", e, dict(extra, **kw))

    # 20. commonAct accion 1: traza dir 1 con punto (189,189), paso 1 px,
    #     EVENT cPtO.
    e = ComboEnv()
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.act_tbl = hexbuf("0001", ACT_N)
    e.wcs = 1
    e.dir = 1
    check("commonact_accion1", "commonact", e)

    # 21. commonAct accion 0: resetea la traza (cnt 0).
    e = ComboEnv()
    e.act_tbl = hexbuf("00", ACT_N)
    e.wcs = 0
    e.trace_flag = 1
    e.trace_dir = 2
    e.trace_cnt = 3
    check("commonact_accion0", "commonact", e)

    # 22. commonAct accion 0x81: bit7 -> dir rotada 4 (1 -> 5).
    e = ComboEnv()
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.act_tbl = hexbuf("0081", ACT_N)
    e.wcs = 1
    e.dir = 1
    check("commonact_bit7", "commonact", e)

    # 23. commonAct sin arma (wcs < 0): no-op total (sin EVENT).
    e = ComboEnv()
    e.wcs = -1
    check("commonact_sin_arma", "commonact", e)

    # 24. hitWeaponAttack @0x6340c: accion 2 hero 0 -> setShake(2,2)
    #     (jt2 @0x6366e caso 3).
    e = ComboEnv()
    e.hit_tbl = hexbuf("02", HIT_N)
    e.wcs = 0
    check("hitweapon_shake_h0", "hitweapon", e)

    # 25. accion 2 hero 1 -> setShake(4,4); entry = 5*0x58 = 0x1b8.
    e = ComboEnv()
    e.hit_tbl = hexbuf("00" * 0x1b8 + "02", HIT_N)
    e.wcs = 0
    e.hero_idx = 1
    check("hitweapon_shake_h1", "hitweapon", e)

    # 26. accion 2 hero 2 -> jt2 caso 9: return SIN shake.
    e = ComboEnv()
    e.hit_tbl = hexbuf("00" * 0x370 + "02", HIT_N)
    e.wcs = 0
    e.hero_idx = 2
    check("hitweapon_shake_h2", "hitweapon", e)

    # 27. accion 0, board sin enemigos: solo EFFECT + SOUND 13 (sfx[0]).
    e = ComboEnv()
    e.hit_tbl = hexbuf("01", HIT_N)
    e.wcs = 0
    check("hitweapon_accion0_h0", "hitweapon", e)

    # 28. accion 1 hero 1 area rect: mult=2 dir 1 -> x=191;
    #     setHitNewPos w=4 h=6 -> 189/186; fly=3.
    e = ComboEnv()
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.hit_tbl = hexbuf("00" * 0x1b8 + "01", HIT_N)
    e.area_tbl[1] = hexbuf("00010204060003", AREA_N)
    e.wcs = 0
    e.dir = 1
    e.hero_idx = 1
    check("hitweapon_rect_h1", "hitweapon", e)

    # 29. accion 1 hero 2 area s16 (stride 0xe, 0x89b78=0x1081): circulo
    #     shape=1 mult=1 w=50 fly=2 -> AREACIRCLE 190 189 50 2 -1.
    e = ComboEnv()
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.hit_tbl = hexbuf("00" * 0x370 + "01", HIT_N)
    e.area_tbl[2] = hexbuf("0100010001003200000000000200", AREA_N)
    e.wcs = 0
    e.dir = 1
    e.hero_idx = 2
    check("hitweapon_circle_h2", "hitweapon", e)

    # 30. hero 3: sfx[3]=0xd; area s8[3] a 0 (mode2=0, sin salida extra).
    e = ComboEnv()
    e.hit_tbl = hexbuf("00" * 0x108 + "01", HIT_N)
    e.wcs = 0
    e.hero_idx = 3
    check("hitweapon_h3_sfx13", "hitweapon", e)

    # 31. wcs < 0: no-op total (ni EFFECT).
    e = ComboEnv()
    e.wcs = -1
    check("hitweapon_sin_arma", "hitweapon", e)

    # 32. hero 4 mult=0: sin offset de dir_tbl; setHitNewPos w=9 h=9 ->
    #     185/185; sfx[4]=0xe.
    e = ComboEnv()
    e.hit_tbl = hexbuf("00" * 0x160 + "01", HIT_N)
    e.area_tbl[4] = hexbuf("00010009090005", AREA_N)
    e.wcs = 0
    e.dir = 1
    e.hero_idx = 4
    check("hitweapon_mult0_h4", "hitweapon", e)

    # 33. cidx=2 rama grenada: shootGrenade(NULL,0,0) devuleve 1 ->
    #     setShake(4,4) del asm.
    e = ComboEnv()
    e.hit_tbl = hexbuf("00" * 0x370 + "01", HIT_N)
    e.wcs = 0
    e.combo_idx = 2
    check("hitweapon_grenada", "hitweapon", e)

    # 34. accion 3 (>2, !=2): return tras EFFECT, sin shake ni sound.
    e = ComboEnv()
    e.hit_tbl = hexbuf("03", HIT_N)
    e.wcs = 0
    check("hitweapon_accion3", "hitweapon", e)

    # 35. traza (espejo puro): con el flag activo solo se registra UN
    #     punto por activacion (12 commonAct -> cnt 1, PT 0 = 189).
    m = ComboEnv()
    m.dir_tbl = hexbuf(DIRT, DIR_N)
    m.act_tbl = hexbuf("0001", ACT_N)
    m.wcs = 1
    m.dir = 1
    m.sync()
    for _ in range(12):
        m.common_act()
        m.wcs = 1
        m.state = 8
        m.wr16(0xac, 0)
        m.delay = 0
    if m.trace_cnt != 1 or m.trace_x[0] != 189:
        FAILS.append("traza_un_punto")
        print("FALLA traza_un_punto: cnt=%d x[0]=%d" % (m.trace_cnt,
                                                        m.trace_x[0]))
    else:
        print("OK traza_un_punto (espejo: flag bloquea 2do punto)")

    # 36. traza cap (espejo puro): re-activacion por tick (flag a 0 antes
    #     de cada golpe) llena los 10 slots y satura cnt en 9
    #     (guard cnt<9 del asm).
    m = ComboEnv()
    m.dir_tbl = hexbuf(DIRT, DIR_N)
    m.act_tbl = hexbuf("0001", ACT_N)
    m.wcs = 1
    m.dir = 1
    m.sync()
    for _ in range(12):
        m.trace_flag = 0
        m.common_act()
        m.wcs = 1
        m.state = 8
        m.wr16(0xac, 0)
        m.delay = 0
    if m.trace_cnt != 9 or m.trace_x[9] != 200:
        FAILS.append("traza_cap")
        print("FALLA traza_cap: cnt=%d x[9]=%d" % (m.trace_cnt,
                                                   m.trace_x[9]))
    else:
        print("OK traza_cap (espejo: cnt satura en 9, slot 9 se "
              "sobrescribe)")

    # 37. checkSpecialComboKey con hero_idx != cidx (revision BRAVO #16):
    #     rama por defecto (hero 1), dir==want -> hero_tbl[hero] = flag64
    #     (write [r1,r2] @0x5b91c, r2 = **(0x899a4)) y flag64 = 1
    #     (b @0x5b91e -> @0x5b93e movs r3,#1; strb r3,[r0]).
    e = ComboEnv()
    e.hero_idx = 1
    e.combo_idx = 3
    e.qbyte = 1
    e.flag64 = 1
    e.next = 0xff
    e.hero_tbl[1] = 0x80
    e.want = 3
    e.dir = 3
    check("special_hero1_cidx3_dirigual", "special", e)

    # 38-43. searchSwordUnitAttack @0x5bef0 (Fase 0, golden u56): espejo
    #     de setUnitAttackDirection @0x5bd34 (range CHAR_DATA[cls*0x1a+4],
    #     caja dir 0x36/0x48 con setHitNewPos @0x673e8, fallback rango
    #     cuadrado con d <= range^2) + setUnitStatus(u,2) + setCombo +
    #     sword_queue_byte=0 / sword_active=1 (0x89370/0x89a70).
    rng0 = s16(struct.unpack_from("<H", CHAR_DATA, 4)[0])

    # 38. gate 0 (fichero): setUnitAttackDirection no-op; dir sin cambio.
    e = ComboEnv()
    e.qbyte = 1
    check("swa_gate0", "swa", e)

    # 39. gate 1, enemigo DENTRO de la caja de dir 2 (0,-1): found por caja
    #     -> dir sin cambio (el cambio de dir solo en el fallback).
    e = ComboEnv()
    e.dir = 2
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.counts = [1, 1]
    check("swa_caja", "swa", e, {
        "gate": 1,
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 0x92, 200, 2), (1, 0x94, 150, 2)],
    })

    # 40. gate 1, caja vacia y enemigo solo en el fallback de rango
    #     (rng clase 0 = 50): (189,200) queda fuera de la caja (y>180) y
    #     dentro del cuadrado [164,214]^2; dir resultante 0 (dx=0, dy>0).
    assert 180 < 189 + rng0 // 3 <= 189 + rng0 // 2 + 1
    e = ComboEnv()
    e.dir = 2
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.counts = [1, 1]
    ey = 189 + rng0 // 3
    check("swa_fallback", "swa", e, {
        "gate": 1,
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 0x92, 189, 2), (1, 0x94, ey, 2)],
    })

    # 41. fallback con cambio de dir: (200,200) fuera de la caja, en rango;
    #     getTargetDirectionU (dx=11, dy=11) -> 6.
    e = ComboEnv()
    e.dir = 2
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.counts = [1, 1]
    check("swa_fallback_dir6", "swa", e, {
        "gate": 1,
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 0x92, 200, 2), (1, 0x94, 200, 2)],
    })

    # 42. gate 1 sin enemigos: ni caja ni fallback encuentran; dir 2.
    e = ComboEnv()
    e.dir = 2
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    check("swa_sin_objetivo", "swa", e, {"gate": 1})

    # 43. enemigo en caja pero status 4: se salta en ambas fases.
    e = ComboEnv()
    e.dir = 2
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.counts = [1, 1]
    check("swa_muerto", "swa", e, {
        "gate": 1,
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 0x92, 200, 2), (1, 0x94, 150, 2),
               (1, 0x96, 4, 1)],
    })

    # 44. lider con a6=1: la busqueda va sobre la lista NUESTRA
    #     (unit_index base, counts[0]); unidad nuestra en caja.
    e = ComboEnv()
    e.dir = 2
    e.dir_tbl = hexbuf(DIRT, DIR_N)
    e.counts = [2, 0]
    check("swa_a6_1", "swa", e, {
        "a6": 1,
        "gate": 1,
        "uc": (2, 0),
        "ui": [(1, 1)],
        "uw": [(1, 0, 1, 1), (1, 0x92, 200, 2), (1, 0x94, 150, 2)],
    })

    # 45-51. attackEnemyInRect @0x632e0 / attackEnemyInCircle @0x631bc
    #     (Fase 0, golden u57): walk de la lista segun a6 (1 -> nuestra
    #     base/counts[0], detail 1; resto -> enemigos +0xa0/counts[1],
    #     detail = (s8)base[skill] + (s8)add[skill]), filtro u[0]<0x80 y
    #     status != 4, rect = closeUnitBetweenPoint != 0, circulo =
    #     withinRange <= r^2; skill < 0 -> normalHitUnit, skill >= 0 ->
    #     skillHitUnit; siempre FLY (flyMeToTheMoon). Los hits son
    #     silenciosos con charIdx 0xffff (gates de dano).

    # 45. rect sin enemigos (counts enemigos 0): sin salida.
    e = ComboEnv()
    check("aer_sin_objetivo", "aer", e, {
        "uc": (1, 0), "ax": 200, "ay": 150, "aw": 20, "ah": 20,
        "afly": 3,
    })

    # 46. rect con enemigo dentro (200,150 en [190,220]x[140,170]):
    #     normalHitUnit silencioso (charIdx 0xffff) + FLY 1 3.
    e = ComboEnv()
    check("aer_hit", "aer", e, {
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 200, 2),
               (1, 0x94, 150, 2)],
        "ax": 190, "ay": 140, "aw": 30, "ah": 30, "afly": 3,
    })

    # 47. rect con enemigo fuera (x=200 < ax=210): sin salida.
    e = ComboEnv()
    check("aer_fuera", "aer", e, {
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 200, 2),
               (1, 0x94, 150, 2)],
        "ax": 210, "ay": 140, "aw": 30, "ah": 30, "afly": 3,
    })

    # 48. circulo r=45: dist^2 (189,189)->(200,150) = 1642 <= 2025:
    #     FLY 1 2.
    e = ComboEnv()
    check("aec_hit", "aec", e, {
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 200, 2),
               (1, 0x94, 150, 2)],
        "ax": 189, "ay": 189, "aw": 45, "afly": 2,
    })

    # 49. circulo con enemigo status 4: filtro del walk, sin salida.
    e = ComboEnv()
    check("aec_muerto", "aec", e, {
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 200, 2),
               (1, 0x94, 150, 2), (1, 0x96, 4, 1)],
        "ax": 189, "ay": 189, "aw": 45, "afly": 2,
    })

    # 50. a6=1 (lista NUESTRA): walk sobre base/counts[0] -> lider
    #     (entry 0, d=0) y unidad nuestra (entry 1): FLY 0 2 + FLY 1 2.
    e = ComboEnv()
    check("aec_nuestra", "aec", e, {
        "a6": 1,
        "uc": (2, 0),
        "ui": [(1, 1)],
        "uw": [(0, 2, 0xffff, 2), (1, 0, 1, 1), (1, 2, 0xffff, 2),
               (1, 0x92, 200, 2), (1, 0x94, 150, 2)],
        "ax": 189, "ay": 189, "aw": 45, "afly": 2,
    })

    # 51. rect con skill >= 0 (ruta skillHitUnit, detail enemigo 0 por
    #     tablas neutras): silencioso por gates + FLY 1 3.
    e = ComboEnv()
    check("aer_skill", "aer", e, {
        "uc": (1, 1),
        "ui": [(0x28, 1)],
        "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 200, 2),
               (1, 0x94, 150, 2)],
        "ax": 190, "ay": 140, "aw": 30, "ah": 30, "afly": 3,
        "askill": 2,
    })

    # 52-54. createAttackEffect @0x32fec (Fase 0, golden u58) via op cae
    #     con las tablas rodata reales (0xc2cf4/0xc2826/0xc25be): byte
    #     < 0 = terminador, byte == match (wcs) -> CEO px py kind2 dir
    #     eid frames (kind 2 -> 1; dir 4 -> 0; resto kind; frames 0 por
    #     hook getEffectTotalFrame NULL).

    # 52. fila 0 (todo zeros) con match 0: efecto en las 0x29 entradas.
    e = ComboEnv()
    check("cae_fila0", "cae", e, {"crow": 0, "cmatch": 0})

    # 53. fila 10 (cidx 2, hero 0) con match 13: un solo match (byte
    #     13 en el offset 10 de la fila).
    e = ComboEnv()
    check("cae_fila10_match13", "cae", e, {"crow": 10, "cmatch": 13})

    # 54. dir 4: kind != 2 -> kind2 = 0 (bit del asm 0x33056).
    e = ComboEnv()
    e.dir = 4
    check("cae_dir4", "cae", e, {"crow": 8, "cmatch": 0})

    # 55-60. attackEnemyUsingSkill @0x67418 (Fase 0, golden u60) via op
    # aeu: req (skill, uidx, dir, px, py) + fila t12; objetivo con
    # charIdx < 0 (skillHitUnit silencioso) y FLY observable.
    def aeu_base(skill, row):
        e = ComboEnv()
        e.t12[skill * 0x12:(skill + 1) * 0x12] = row
        return e

    # 55. modo 0 + shape 0 (busqueda en caja con setHitNewPos): hit.
    e = aeu_base(0, aeu_row(0, 0, 0x36, 0x48, 0, 7))
    check("aeu_single", "aeu", e,
          {"uc": (0, 1), "ui": [(0x28, 1)],
           "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 90, 2),
                  (1, 0x94, 80, 2)],
           "ax": 100, "ay": 100, "askill": 0})

    # 56. modo 0 + shape 0 sin objetivo dentro de la caja.
    e = aeu_base(0, aeu_row(0, 0, 0x36, 0x48, 0, 7))
    check("aeu_single_vacio", "aeu", e,
          {"uc": (0, 1), "ui": [(0x28, 1)],
           "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 90, 2),
                  (1, 0x94, 20, 2)],
           "ax": 100, "ay": 100, "askill": 0})

    # 57. modo 1 + shape 0 (attackEnemyInRect) con 2 objetivos.
    e = aeu_base(1, aeu_row(0, 0, 0x28, 0x28, 1, 3))
    check("aeu_rect", "aeu", e,
          {"uc": (0, 2), "ui": [(0x28, 1), (0x29, 2)],
           "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 90, 2),
                  (1, 0x94, 80, 2),
                  (2, 0, 2, 1), (2, 2, 0xffff, 2), (2, 0x92, 100, 2),
                  (2, 0x94, 90, 2)],
           "ax": 100, "ay": 100, "askill": 1})

    # 58. modo 1 + shape 1 (attackEnemyInCircle): radio 5, uno dentro
    #     (d2=8) y otro fuera (d2=100).
    e = aeu_base(2, aeu_row(0, 1, 5, 0, 1, 1))
    check("aeu_circle", "aeu", e,
          {"uc": (0, 2), "ui": [(0x28, 1), (0x29, 2)],
           "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 102, 2),
                  (1, 0x94, 102, 2),
                  (2, 0, 2, 1), (2, 2, 0xffff, 2), (2, 0x92, 110, 2),
                  (2, 0x94, 100, 2)],
           "ax": 100, "ay": 100, "askill": 2})

    # 59. modo 0 + shape 1 (busqueda por radio, searchCloseTargetInside-
    #     Range modo 1 con r = w).
    e = aeu_base(3, aeu_row(0, 1, 4, 0, 0, 9))
    check("aeu_circle_search", "aeu", e,
          {"uc": (0, 1), "ui": [(0x28, 1)],
           "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 102, 2),
                  (1, 0x94, 102, 2)],
           "ax": 100, "ay": 100, "askill": 3})

    # 60. modo 2 (cae sin rama) con la fila REAL 1 de SKILL_DESC_TABLE
    #     (todo 0xff: mult -1, shape 0xff, mode 0xffff) y ruta de mult
    #     con dir_tbl: dir 2 = (0,-1), mult -2 -> py += 2.
    e = ComboEnv()
    check("aeu_real_fila1", "aeu", e,
          {"uc": (0, 1), "ui": [(0x28, 1)],
           "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 90, 2),
                  (1, 0x94, 68, 2)],
           "ax": 100, "ay": 100, "askill": 1})
    e = aeu_base(0, aeu_row(0, 0, 0x36, 0x48, 0, 4))
    check("aeu_mult0", "aeu", e,
          {"uc": (0, 1), "ui": [(0x28, 1)],
           "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 90, 2),
                  (1, 0x94, 68, 2)],
           "ax": 100, "ay": 100, "askill": 0})
    e = aeu_base(0, aeu_row(-2, 0, 0x36, 0x48, 0, 4))
    e.dir_tbl[5] = 0xff  # dir 2 = (0,-1) (DIRT del binario)
    check("aeu_mult_dir2", "aeu", e,
          {"uc": (0, 1), "ui": [(0x28, 1)],
           "uw": [(1, 0, 1, 1), (1, 2, 0xffff, 2), (1, 0x92, 90, 2),
                  (1, 0x94, 68, 2)],
           "ax": 100, "ay": 100, "askill": 0, "adir": 2})

    # ---- u64: helpers IA enemyai (golden ops etd/esnt/ewall/efm) ----

    # 61. getTargetDirection1 @0x70dd2: los 8 octantes con dy simetrico.
    for dx, dy in ((0, 5), (0, -5), (-3, 2), (-3, 0), (-3, -2),
                   (3, 2), (3, 0), (3, -2)):
        check("etd_%d_%d" % (dx, dy), "etd", ComboEnv(),
              {"edx": dx, "edy": dy})

    # 62. setNewTarget @0x6a870: modos 0/1/2, idempotencia y no-op.
    check("esnt_mode0", "esnt", ComboEnv(),
          {"emode": 0, "ex": 7, "ey": 9, "edir": 3})
    check("esnt_m1_nuevo", "esnt", ComboEnv(),
          {"uw": [(0, 0xb4, 7, 2)], "emode": 1, "ex": 5, "ey": 9})
    check("esnt_m1_idem", "esnt", ComboEnv(),
          {"uw": [(0, 0xa0, 1, 2), (0, 0xa2, 5, 2), (0, 0xb4, 7, 2)],
           "emode": 1, "ex": 5, "ey": 9})
    check("esnt_m2_nuevo", "esnt", ComboEnv(),
          {"uw": [(0, 0xb4, 7, 2)], "emode": 2, "ex": 6, "ey": 8})
    check("esnt_m2_idem", "esnt", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 6, 2), (0, 0xa4, 8, 2),
                  (0, 0xb4, 9, 2)],
           "emode": 2, "ex": 6, "ey": 8})
    check("esnt_m2_otrox", "esnt", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 6, 2), (0, 0xa4, 8, 2),
                  (0, 0xb4, 9, 2)],
           "emode": 2, "ex": 7, "ey": 8})
    check("esnt_m3_noop", "esnt", ComboEnv(),
          {"uw": [(0, 0xa0, 1, 2), (0, 0xa2, 5, 2), (0, 0xb4, 7, 2)],
           "emode": 3, "ex": 9, "ey": 9})

    # 63. getWallDirection @0x69a74: unidad en tile (5,5), dir 0,
    #     speed 8 (diagonal *7/10 = 5). Empate 3 rondas -> decideRun
    #     (0x32) con 2 llamadas rand(10000): seed 1 -> (6838, 8526)
    #     -> +1; seed 2 -> (3676, 2817) -> -1.
    ew_uw = [(0, 0x92, 90, 2), (0, 0x94, 90, 2), (0, 0x97, 0, 1),
             (0, 0x83, 8, 1)]
    check("ewall_empate_p", "ewall", ComboEnv(),
          {"uw": ew_uw, "elcg": 1})
    check("ewall_empate_m", "ewall", ComboEnv(),
          {"uw": ew_uw, "elcg": 2})
    # plus (dir 1) bloqueado en tile (4,5), minus abierto -> +1.
    check("ewall_plus_blk", "ewall", ComboEnv(),
          {"uw": ew_uw, "wall": "4:5", "elcg": 1})
    # wall en tile (5,5): corta probe(px,py+sy) del minus (dir 7 ->
    # tiles (5,5)) => mopen=0, bvar sigue 1 -> -1.
    check("ewall_minus_blk", "ewall", ComboEnv(),
          {"uw": ew_uw, "wall": "5:5", "elcg": 1})

    # 64. setNewFreeMove @0x59370: dir = rand(4) (seed 2 -> 3676%4=0;
    #     seed 1 -> 6838%4=2), paso 0x12 sobre pixelW/pixelH (576) con
    #     margen 0x12; rand(4) solo da dirs 0..3 (dx<=0).
    check("efm_dir0", "efm", ComboEnv(),
          {"uw": [(0, 0x92, 90, 2), (0, 0x94, 90, 2)],
           "epw": 576, "eph": 576, "elcg": 2})
    check("efm_dir2", "efm", ComboEnv(),
          {"uw": [(0, 0x92, 90, 2), (0, 0x94, 90, 2)],
           "epw": 576, "eph": 576, "elcg": 1})
    check("efm_borde_izq", "efm", ComboEnv(),
          {"uw": [(0, 0x92, 18, 2), (0, 0x94, 18, 2)],
           "epw": 576, "eph": 576, "elcg": 1})
    # borde inferior con dir 0: ty = 540+18 = 558 >= 576-0x12.
    check("efm_borde_inf", "efm", ComboEnv(),
          {"uw": [(0, 0x92, 90, 2), (0, 0x94, 540, 2)],
           "epw": 576, "eph": 576, "elcg": 2})

    # 65. getMiniDirectionOld @0x70d20 (paperdoll_mini_dir): toda la
    #     tabla + wrap del u8 (dirs 254-258) y negativos.
    for d in (-2, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
              254, 255, 256, 257, 258):
        check("mdir_%d" % d, "mdir", ComboEnv(), {"adir": d})

    # 66. moveFieldUnitToTarget @0x6a2b4 (golden u70): modos 0/1/2,
    #     clamp de paso, rama wall (LAB_0006a83c), slide LAB_0006a6c2
    #     (indice dirvec = dir rotada, paridad diagonal = dir objetivo)
    #     y salida por rotate tras 8 intentos.
    # mode 2 directo: dx=dy=11, paso 12 clamped a 11; mueve y alinea.
    check("mft_m2_directo", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1)], "echase": 1})
    # echase por defecto (0): misma ruta b4==0.
    check("mft_m2_echase_def", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1)]})
    # mode 2 con delta mayor que el paso: clampa solo dy (12<61 sx, no sy).
    check("mft_m2_clamp", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 250, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1)], "echase": 1})
    # delta menor que el paso (dx=6 < sx=18): llega exacto.
    check("mft_m2_corto", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 195, 2), (0, 0xa4, 189, 2),
                  (0, 0x83, 18, 1)], "echase": 1})
    # deltas negativos: dirb=1, paso diagonal -12/12 clamped a -11/11.
    check("mft_m2_neg", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 178, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1)], "echase": 1})
    # mode 1: target unidad 1 cerca (mismo resultado que m2 directo).
    check("mft_m1_cerca", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 1, 2), (0, 0xa2, 1, 2), (0, 0x83, 18, 1),
                  (1, 0x92, 200, 2), (1, 0x94, 200, 2)], "echase": 1})
    # mode 1 lejos: paso completo sin clamp.
    check("mft_m1_lejos", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 1, 2), (0, 0xa2, 1, 2), (0, 0x83, 18, 1),
                  (1, 0x92, 300, 2), (1, 0x94, 300, 2)], "echase": 1})
    # mode 0 con dir 0 del record: paso (0,18).
    check("mft_m0", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 0, 2), (0, 0x83, 18, 1)], "echase": 1})
    # mode 0 con dir 4 (uw pisa dir=): paso (0,-18).
    check("mft_m0_dir4", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 0, 2), (0, 0x83, 18, 1), (0, 0x97, 4, 1)],
           "echase": 1})
    # mode 3 (dx=dy=0, dirb=0): avanza con el paso de la dir actual.
    check("mft_m3", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 3, 2), (0, 0x83, 18, 1)], "echase": 1})
    # b4=1 con echase=0: solo cero b4/b5 (escritura short).
    check("mft_b4_echase0", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1), (0, 0xb4, 1, 2), (0, 0xb5, 7, 1)],
           "echase": 0})
    # b4=1 con echase=1 y mode 2: entra al slide (dir 0 rotada, dirb=7
    # impar -> sy=12 con dirvec[0]); sale por rotate (dir != dirb), b4
    # intacto y b5 preservado.
    check("mft_slide_dirrot", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1), (0, 0xb4, 1, 2), (0, 0xb5, 7, 1)],
           "echase": 1})
    # caso de la paridad corregida: dirb=6 PAR con dir rotada 7 IMPAR
    # (b6=-1) -> paso completo 18 (no 7/10). Con la paridad erronea
    # quedaria en 12.
    check("mft_slide_paridad", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 189, 2),
                  (0, 0x83, 18, 1), (0, 0xb4, 1, 2), (0, 0xb6, 255, 1)],
           "echase": 1})
    # slide que alinea (dir rotada == dirb): limpia b4/b5.
    check("mft_slide_alinea", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1), (0, 0xb4, 1, 2), (0, 0x97, 6, 1),
                  (0, 0xb6, 1, 1)], "echase": 1})
    # bloqueo total (las 8 casillas vecinas ocupadas): 8 intentos que
    # rotan y desrotan; dir final intacta, b4/b6 preservados.
    check("mft_slide_bloqueo", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1), (0, 0xb4, 1, 2), (0, 0xb6, 1, 1)],
           "occ": ["9:9:1", "9:10:1", "9:11:1", "10:9:1",
                   "10:11:1", "11:9:1", "11:10:1", "11:11:1"],
           "echase": 1})
    # wall branch con echase=1: probe falla -> getWallDirection (vecindario
    # abierto salvo 3 casillas) -> decideRun elcg=1.
    check("mft_wall_p", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1)],
           "occ": ["11:11:1", "10:11:1", "11:10:1"],
           "elcg": 1, "echase": 1})
    # idem con elcg=2 (otra rama de decideRun).
    check("mft_wall_m", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1)],
           "occ": ["11:11:1", "10:11:1", "11:10:1"],
           "elcg": 2, "echase": 1})
    # wall branch con echase=0: return inmediato sin tocar nada.
    check("mft_wall_echase0", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 2, 2), (0, 0xa2, 200, 2), (0, 0xa4, 200, 2),
                  (0, 0x83, 18, 1)],
           "occ": ["11:11:1", "10:11:1", "11:10:1"],
           "echase": 0})
    # mode 1 con recompute fallido (3 casillas ocupadas) y b4=1:
    # cae al slide (b6=0 -> dir fija 0, dirvec[0]=(0,1), dirb=7 impar
    # -> sy=12) bloqueado en (10,11): 8 intentos sin exito.
    check("mft_b4_m1_falla", "mft", ComboEnv(),
          {"uw": [(0, 0xa0, 1, 2), (0, 0xa2, 1, 2), (0, 0x83, 18, 1),
                  (0, 0xb4, 1, 2), (1, 0x92, 200, 2), (1, 0x94, 200, 2)],
           "occ": ["11:11:1", "10:11:1", "11:10:1"],
           "echase": 1})

    # 67. resetCardEffect @0x576de (golden u72): trigger u[0xd4] == 0x22
    #     -> setUnitStatus(u,0) (limpia 0xac si 0x96 != 0, 0x96 = 0) y
    #     0xc9 = 0; siempre 0xd4/0xd5 = 0xff y 0xd6 = 0xffff.
    check("rce_trigger", "rce", ComboEnv(),
          {"uw": [(0, 0xd4, 0x22, 1), (0, 0x96, 3, 1),
                  (0, 0xac, 77, 2), (0, 0xc9, 5, 1)]})
    # trigger con status ya 0: 0xac se preserva.
    check("rce_trigger_st0", "rce", ComboEnv(),
          {"uw": [(0, 0xd4, 0x22, 1), (0, 0x96, 0, 1),
                  (0, 0xac, 0x1234, 2), (0, 0xc9, 7, 1)]})
    # trigger con status_96 = 0xff (-1): != 0 -> limpia 0xac.
    check("rce_trigger_stff", "rce", ComboEnv(),
          {"uw": [(0, 0xd4, 0x22, 1), (0, 0x96, 255, 1),
                  (0, 0xac, 99, 2)]})
    # sin trigger (0xd4 != 0x22): 0x96/0xac/0xc9 intactos.
    check("rce_notrigger", "rce", ComboEnv(),
          {"uw": [(0, 0xd4, 0x21, 1), (0, 0x96, 2, 1),
                  (0, 0xac, 99, 2), (0, 0xc9, 3, 1)]})
    # sin trigger y con 0xd5/0xd6 pre-cargados: se sobreescriben.
    check("rce_notrigger_pre", "rce", ComboEnv(),
          {"uw": [(0, 0xd4, 0, 1), (0, 0xd5, 1, 1),
                  (0, 0xd6, 1, 2), (0, 0x96, 1, 1)]})

    # 68. updateEnemyUnitCommon @0x64260 (golden u74): maquina de estados
    #     completa via op eupd. El asm (ELF 0x54260) no tiene gate 0xd8 y
    #     decideRunByRandomRate @0x6bb80 hace UNA llamada getRandom.
    # gate 0xd8 inexistente: st=0xa ac=5 se procesa igual con d8=0.
    check("eupd_gate_d8", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 0xa, 1), (0, 0xac, 5, 2), (0, 0xd8, 0, 1)]})
    # veneno: tick con (signed char)0x2e > 0, DMG value = 0x2e con signo.
    check("eupd_ven_tick", "eupd", ComboEnv(),
          {"uw": [(0, 0xac, 5, 2), (0, 0x1c, 100, 2), (0, 0x2e, 3, 1)]})
    # veneno muerte: hp < 1 -> hp=0, REWARD, EVENT 2 11 7 id, status 4.
    check("eupd_ven_death", "eupd", ComboEnv(),
          {"uw": [(0, 0xac, 5, 2), (0, 0x1c, 2, 2), (0, 0x2e, 5, 1)]})
    # veneno con 0x2e = 0x80 (-128): (signed char) < 0 -> sin tick.
    check("eupd_ven_neg", "eupd", ComboEnv(),
          {"uw": [(0, 0xac, 5, 2), (0, 0x1c, 100, 2), (0, 0x2e, 0x80, 1)]})
    # card: 0xd5=0 -> 0xff -> resetCardEffect con trigger 0x22.
    check("eupd_card_trigger", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 1, 1), (0, 0xac, 7, 2), (0, 0xd5, 0, 1),
                  (0, 0xd4, 0x22, 1), (0, 0xc9, 9, 1)]})
    # card sin trigger (0xd4 != 0x22): solo 0xd4/0xd5/0xd6.
    check("eupd_card_no", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 1, 1), (0, 0xac, 7, 2), (0, 0xd5, 0, 1),
                  (0, 0xd4, 0x21, 1)]})
    # st3 con target -1: setUnitStatus 0, 0xa0/0xa1 = 0, 0xa2 = -1.
    check("eupd_st3_notgt", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 3, 1), (0, 0xac, 4, 2), (0, 0xa2, 0xffff, 2)]})
    # st3 con target muerto (0x96 == 4): mismo camino.
    check("eupd_st3_tgt4", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 3, 1), (0, 0xac, 4, 2), (0, 0xa2, 1, 2),
                  (1, 0, 1, 1), (1, 0x96, 4, 1)]})
    # st3 lejos (dist 324 > range 100) con ac < 0x3c: moveFieldUnitToTarget.
    check("eupd_st3_far_mft", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 3, 1), (0, 0xac, 10, 2), (0, 0xa2, 1, 2),
                  (0, 0x14, 100, 2), (0, 0x16, 0, 2), (0, 0x83, 8, 1),
                  (1, 0, 1, 1), (1, 0x92, 207, 2), (1, 0x94, 189, 2)]})
    # st3 cerca (dist 324 <= range 400): tdir 6, 0xae > 0 -> return.
    check("eupd_st3_close_ae", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 3, 1), (0, 0xac, 10, 2), (0, 0xa2, 1, 2),
                  (0, 0x14, 400, 2), (0, 0x16, 0, 2), (0, 0xae, 5, 2),
                  (1, 0, 1, 1), (1, 0x92, 207, 2), (1, 0x94, 189, 2)]})
    # st3 cerca con 0xae = 0: setUnitStatus 2.
    check("eupd_st3_close_set2", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 3, 1), (0, 0xac, 10, 2), (0, 0xa2, 1, 2),
                  (0, 0x14, 400, 2), (0, 0x16, 0, 2), (0, 0xae, 0, 2),
                  (1, 0, 1, 1), (1, 0x92, 207, 2), (1, 0x94, 189, 2)]})
    # st3 lejos con ac >= 0x3c (mapa tipo 0): setUnitStatus 0.
    check("eupd_st3_ac80_set0", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 3, 1), (0, 0xac, 0x80, 2), (0, 0xa2, 1, 2),
                  (0, 0x14, 100, 2), (0, 0x16, 0, 2),
                  (1, 0, 1, 1), (1, 0x92, 207, 2), (1, 0x94, 189, 2)]})
    # st3 lejos con mapa tipo 6: gate 0xf0, ac 0x80 < 0xf0 -> mft.
    check("eupd_st3_map6_mft", "eupd", ComboEnv(),
          {"emaptype": 6,
           "uw": [(0, 0x96, 3, 1), (0, 0xac, 0x80, 2), (0, 0xa2, 1, 2),
                  (0, 0x14, 100, 2), (0, 0x16, 0, 2), (0, 0x83, 8, 1),
                  (1, 0, 1, 1), (1, 0x92, 207, 2), (1, 0x94, 189, 2)]})
    # st1 bloqueado por muro en el tile propio, decide true (elcg=1):
    # rotate -1, 0xb6 = 1, 0xb7 = 0.
    check("eupd_st1_block_p", "eupd", ComboEnv(),
          {"wall": "10:10", "elcg": 1,
           "uw": [(0, 0x96, 1, 1), (0, 0x83, 8, 1)]})
    # st1 bloqueado, decide false (elcg=4): rotate +1, 0xb6/0xb7 = -1.
    check("eupd_st1_block_m", "eupd", ComboEnv(),
          {"wall": "10:10", "elcg": 4,
           "uw": [(0, 0x96, 1, 1), (0, 0x83, 8, 1)]})
    # st1 libre: mft y setUnitStatus 0.
    check("eupd_st1_mft_set0", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 1, 1), (0, 0x83, 8, 1)]})
    # st2: ac % len == len-1 -> attackAct.
    check("eupd_st2_aact", "eupd", ComboEnv(),
          {"eualen": 4,
           "uw": [(0, 0x96, 2, 1), (0, 0xac, 3, 2)]})
    # st2: ac % len != len-1 -> nada.
    check("eupd_st2_no", "eupd", ComboEnv(),
          {"eualen": 4,
           "uw": [(0, 0x96, 2, 1), (0, 0xac, 2, 2)]})
    # st2 con len 0: return inmediato.
    check("eupd_st2_len0", "eupd", ComboEnv(),
          {"eualen": 0,
           "uw": [(0, 0x96, 2, 1), (0, 0xac, 3, 2)]})
    # st0 con enemigo en rango (dist 324 <= 1000): search hit -> status 3.
    check("eupd_st0_search", "eupd", ComboEnv(),
          {"eurange": 1000, "uc": (0, 1), "ui": [(0x28, 1)],
           "uw": [(0, 0x96, 0, 1), (1, 0, 1, 1), (1, 0x92, 207, 2),
                  (1, 0x94, 189, 2)]})
    # st0 sin objetivo (range 0): free move (elcg=1 -> dir 2) -> status 1.
    check("eupd_st0_free", "eupd", ComboEnv(),
          {"eurange": 0, "epw": 576, "eph": 576, "elcg": 1,
           "uw": [(0, 0x96, 0, 1)]})
    # st0 con mapa tipo 6: salta search y va directo a free move.
    check("eupd_st0_map6_free", "eupd", ComboEnv(),
          {"emaptype": 6, "epw": 576, "eph": 576, "elcg": 1,
           "uw": [(0, 0x96, 0, 1)]})
    # st5: ac >= 8, 0xd4 != 0x22 (ya reseteado por card con 0xd5=0):
    # copia 0xc9/0xcc y setUnitStatus 0.
    check("eupd_st5_set0", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 5, 1), (0, 0xac, 10, 2), (0, 0xc9, 9, 1),
                  (0, 0xca, 3, 1), (0, 0xcc, 1, 2), (0, 0xce, 0, 2),
                  (0, 0xd0, 77, 2), (0, 0xd2, 0, 2)]})
    # st5 con 0xd5 = 0xff (card se salta) y 0xd4 = 0x22: setUnitStatus 0x2d.
    check("eupd_st5_set2d", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 5, 1), (0, 0xac, 10, 2), (0, 0xc9, 9, 1),
                  (0, 0xca, 3, 1), (0, 0xcc, 1, 2), (0, 0xce, 0, 2),
                  (0, 0xd0, 77, 2), (0, 0xd2, 0, 2), (0, 0xd4, 0x22, 1),
                  (0, 0xd5, 0xff, 1)]})
    # st5 con ac < 8: solo copia 0xc9/0xcc.
    check("eupd_st5_copy", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 5, 1), (0, 0xac, 6, 2), (0, 0xc9, 9, 1),
                  (0, 0xca, 3, 1), (0, 0xcc, 1, 2), (0, 0xce, 0, 2),
                  (0, 0xd0, 77, 2), (0, 0xd2, 0, 2), (0, 0xd5, 0xff, 1)]})
    # st4 (a6=1, ac>=6) con tipo 4 (0x12=7): BOSSOUT 0, DMG 8 px py 8,
    # PART py-0x28, DEL 1.
    check("eupd_st4_boss", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 4, 1), (0, 0xac, 6, 2), (0, 0xa6, 1, 2),
                  (0, 0x12, 7, 1)]})
    # st4 con tipo 0 (0x12=1): BOSSOUT queda -1.
    check("eupd_st4_noboss", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 4, 1), (0, 0xac, 6, 2), (0, 0xa6, 1, 2),
                  (0, 0x12, 1, 1)]})
    # st4 con a6 != 1: nada (sin DMG/PART/DEL).
    check("eupd_st4_a6_0", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 4, 1), (0, 0xac, 6, 2), (0, 0x12, 7, 1)]})
    # st4 con ac < 6: nada.
    check("eupd_st4_ac5", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 4, 1), (0, 0xac, 5, 2), (0, 0xa6, 1, 2),
                  (0, 0x12, 7, 1)]})
    # st 0xa con ac >= 5: setUnitStatus 0.
    check("eupd_sta_set0", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 0xa, 1), (0, 0xac, 5, 2)]})
    # st 0xa con ac < 5: nada.
    check("eupd_sta_no", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 0xa, 1), (0, 0xac, 4, 2)]})
    # st 0x2d con 0xd4 = 0x22 (0xd5 = 0xff para no resetear): rotate +2.
    check("eupd_st2d_rot", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 0x2d, 1), (0, 0xd4, 0x22, 1),
                  (0, 0xd5, 0xff, 1)], "dir": 1})
    # st 0x2d con 0xd4 != 0x22: dir intacta.
    check("eupd_st2d_no", "eupd", ComboEnv(),
          {"uw": [(0, 0x96, 0x2d, 1), (0, 0xd4, 0x21, 1),
                  (0, 0xd5, 0xff, 1)], "dir": 1})

    # 69. getUnitUseBuffIndex @0x66a54 (golden u75): op ubidx con tabla
    #     skill_use_tbl via suk= (kinds en short @i*0x1a+4).
    # sin tabla (skill_use_tbl NULL): -1 sin mirar kind/skill.
    check("ubidx_null", "ubidx", ComboEnv(), {"ukind": 7, "usk": 3})
    # coincidencia unica en la fila 4: matches previos = 0.
    check("ubidx_hit", "ubidx", ComboEnv(),
          {"suk": [0, 0, 0, 0, 7], "ukind": 7, "usk": 4})
    # skill 0 con kind en la fila 0: 0.
    check("ubidx_skill0", "ubidx", ComboEnv(),
          {"suk": [7, 0, 0], "ukind": 7, "usk": 0})
    # kind repetido (filas 0/2/4), skill 2: cuenta solo matches previos (1).
    check("ubidx_multi_early", "ubidx", ComboEnv(),
          {"suk": [7, 0, 7, 0, 7], "ukind": 7, "usk": 2})
    # kind repetido pero skill 8 fuera de coincidencias: tras el loop -1
    # (los matches acumulados se descartan).
    check("ubidx_multi_miss", "ubidx", ComboEnv(),
          {"suk": [7, 0, 7, 0, 7], "ukind": 7, "usk": 8})
    # kind ausente de la tabla: -1.
    check("ubidx_nomatch", "ubidx", ComboEnv(),
          {"suk": [7, 0, 7], "ukind": 9, "usk": 0})
    # tabla completa (98 filas) con kind en todas: skill 0x61 -> 0x61
    # matches previos.
    check("ubidx_full", "ubidx", ComboEnv(),
          {"suk": [3] * 0x62, "ukind": 3, "usk": 0x61})

    # 70. calcScaledSize @0x4fa5c (golden u76): op css, soft-float float32
    #     (0.1f literal @0x4fa88); trunc hacia 0 en __fixsfsi.
    check("css_cero", "css", ComboEnv(), {"csize": 0, "cscale": 3})
    check("css_scale0", "css", ComboEnv(), {"csize": 123, "cscale": 0})
    check("css_scale5", "css", ComboEnv(), {"csize": 20, "cscale": 5})
    check("css_scale10", "css", ComboEnv(), {"csize": 50, "cscale": 10})
    check("css_neg10", "css", ComboEnv(), {"csize": 50, "cscale": -10})
    check("css_neg", "css", ComboEnv(), {"csize": -5, "cscale": 5})
    check("css_trunc", "css", ComboEnv(), {"csize": 3, "cscale": 5})
    # 3*0.1f + 1.0f: empate exacto en f32 que rompe a par (1.30000007f):
    # 10 * 1.30000007f = 13.0000007 -> 13 (el double tambien da 13).
    check("css_dec3", "css", ComboEnv(), {"csize": 10, "cscale": 3})
    check("css_dec3b", "css", ComboEnv(), {"csize": 20, "cscale": 3})
    # quirk float32 real: 4*0.1f + 1.0f = 1.39999997f; 45 * 1.39999997f =
    # 62.9999989 -> 63 (el double da 62: 45*1.4000000000000001 cae en
    # 62.99999999999999).
    check("css_f32_quirk", "css", ComboEnv(), {"csize": 45, "cscale": 4})
    # otro quirk: -7*0.1f + 1.0f = 0.30000001f; 10 * 0.30000001f =
    # 3.0000001 -> 3 (el double da 2: 10*0.29999999999999993).
    check("css_f32_quirk2", "css", ComboEnv(), {"csize": 10, "cscale": -7})
    check("css_scale100", "css", ComboEnv(), {"csize": 7, "cscale": 100})
    check("css_scale1", "css", ComboEnv(), {"csize": 100, "cscale": 1})
    check("css_big", "css", ComboEnv(), {"csize": 10000, "cscale": 100})

    # 71. setUnitDirection @0x58de8 (golden u77): op sud, u[0x97] = dir
    #     (strb, trunc a byte).
    check("sud_0", "sud", ComboEnv(), {"dir": 3, "sdir": 0})
    check("sud_5", "sud", ComboEnv(), {"dir": 3, "sdir": 5})
    check("sud_255", "sud", ComboEnv(), {"sdir": 255})
    check("sud_256", "sud", ComboEnv(), {"sdir": 256})
    check("sud_neg1", "sud", ComboEnv(), {"sdir": -1})
    check("sud_0xb", "sud", ComboEnv(), {"dir": 7, "sdir": 0xb})

    # 72. itemCountPlusIdx @0x65144 (golden u78): op icpi. Records de
    #     0x6a: id (s16) @0, count (s16) @2; stack si count <= 0x31;
    #     fallback fn_627ae (primer id (s16) < 0, mismo array).
    # buffer a 0: rid 0 == iid 0, cnt 0 <= 0x31 -> slot 0.
    check("icpi_zero_iid0", "icpi", ComboEnv(),
          {"imax": 8, "iid": 0})
    # buffer a 0 con iid 5: sin match y sin id < 0 -> -1.
    check("icpi_zero_iid5", "icpi", ComboEnv(),
          {"imax": 8, "iid": 5})
    # stack hit directo: rec0 id 7 cnt 0x10 -> 0.
    check("icpi_stack_hit", "icpi", ComboEnv(),
          {"irec": "0:07001000000000000000000000000000",
           "imax": 8, "iid": 7})
    # stack lleno (cnt 0x32) y rec1 vacio (id 0xffff) -> fallback -> 1.
    check("icpi_full_fallback", "icpi", ComboEnv(),
          {"irec": ["0:07003200", "1:ffff"],
           "imax": 8, "iid": 7})
    # todo lleno sin vacios -> -1.
    check("icpi_all_full", "icpi", ComboEnv(),
          {"irec": ["0:07003200", "1:07003200", "2:07003200"],
           "imax": 4, "iid": 7})
    # segundo match con stack libre: rec0 lleno, rec1 cnt 5 -> 1.
    check("icpi_second", "icpi", ComboEnv(),
          {"irec": ["0:07003200", "1:07000500"],
           "imax": 8, "iid": 7})
    # quirk: id negativo matchea iid -1 (cmp con signo); cnt 0 -> slot 0.
    check("icpi_negid", "icpi", ComboEnv(),
          {"irec": "0:ffff", "imax": 4, "iid": -1})
    # imax 0: ni el bucle ni el fallback ven slots -> -1.
    check("icpi_max0", "icpi", ComboEnv(),
          {"irec": "0:ffff", "imax": 0, "iid": 7})
    # fallback al tercer slot: rec0/rec1 llenos, rec2 vacio -> 2.
    check("icpi_fallback_mid", "icpi", ComboEnv(),
          {"irec": ["0:07003200", "1:07003200", "2:ffff"],
           "imax": 8, "iid": 7})
    # quirk count negativo (s16 0xffff = -1 <= 0x31) -> match en slot 0.
    check("icpi_cnt_neg", "icpi", ComboEnv(),
          {"irec": "0:0900ffff", "imax": 4, "iid": 9})

    # 73. getItemWeaponStyle @0x638c0 (golden u79): op iws, tabla de 10
    #     bytes @0x77a04; (u8)(s8)id > 9 -> -1.
    check("iws_0", "iws", ComboEnv(), {"iwsid": 0})
    check("iws_3", "iws", ComboEnv(), {"iwsid": 3})
    check("iws_4", "iws", ComboEnv(), {"iwsid": 4})
    check("iws_7", "iws", ComboEnv(), {"iwsid": 7})
    check("iws_9", "iws", ComboEnv(), {"iwsid": 9})
    check("iws_10", "iws", ComboEnv(), {"iwsid": 10})
    check("iws_neg1", "iws", ComboEnv(), {"iwsid": -1})
    check("iws_neg56", "iws", ComboEnv(), {"iwsid": -56})
    check("iws_5", "iws", ComboEnv(), {"iwsid": 5})

    # 74. getSortIndex @0x630d4 (golden u80): op gsi. flag @0x10673c
    #     != 0 -> idx = tabla u16 @0x11cb62[idx]; return (s16)idx.
    check("gsi_flag0", "gsi", ComboEnv(), {"gidx": 5, "gflag": 0})
    check("gsi_flag0_neg", "gsi", ComboEnv(), {"gidx": -3, "gflag": 0})
    check("gsi_tab_hit", "gsi", ComboEnv(),
          {"gidx": 1, "gflag": 1, "gtab": "0a0014001e00"})
    check("gsi_idx0", "gsi", ComboEnv(),
          {"gidx": 0, "gflag": 1, "gtab": "2cee"})
    check("gsi_tab_corta", "gsi", ComboEnv(),
          {"gidx": 2, "gflag": 1, "gtab": "0a001400"})
    check("gsi_flag_ff", "gsi", ComboEnv(),
          {"gidx": 3, "gflag": 0xff, "gtab": "0100020003000400"})
    check("gsi_s16max", "gsi", ComboEnv(), {"gidx": 32767, "gflag": 0})
    check("gsi_sin_tab", "gsi", ComboEnv(), {"gidx": 7, "gflag": 1})

    # 75. isThisPortalUnit @0x5b804 (golden u82): op ipu. Rangos 0x53..0x56,
    #     0x58..0x68, 0x104..0x10c, 0x10e..0x10f (literal 271 @0x5b848),
    #     0x113..0x119; restas con bhi sin signo (0x57 y 0x110..0x112 -> 0).
    check("ipu_52", "ipu", ComboEnv(), {"ipuidx": 0x52})
    check("ipu_53", "ipu", ComboEnv(), {"ipuidx": 0x53})
    check("ipu_56", "ipu", ComboEnv(), {"ipuidx": 0x56})
    check("ipu_57_unsigned", "ipu", ComboEnv(), {"ipuidx": 0x57})
    check("ipu_58", "ipu", ComboEnv(), {"ipuidx": 0x58})
    check("ipu_68", "ipu", ComboEnv(), {"ipuidx": 0x68})
    check("ipu_69", "ipu", ComboEnv(), {"ipuidx": 0x69})
    check("ipu_103", "ipu", ComboEnv(), {"ipuidx": 0x103})
    check("ipu_104", "ipu", ComboEnv(), {"ipuidx": 0x104})
    check("ipu_10c", "ipu", ComboEnv(), {"ipuidx": 0x10c})
    check("ipu_10d", "ipu", ComboEnv(), {"ipuidx": 0x10d})
    check("ipu_10e", "ipu", ComboEnv(), {"ipuidx": 0x10e})
    check("ipu_271_lit", "ipu", ComboEnv(), {"ipuidx": 271})
    check("ipu_272_unsigned", "ipu", ComboEnv(), {"ipuidx": 272})
    check("ipu_112", "ipu", ComboEnv(), {"ipuidx": 0x112})
    check("ipu_113", "ipu", ComboEnv(), {"ipuidx": 0x113})
    check("ipu_119", "ipu", ComboEnv(), {"ipuidx": 0x119})
    check("ipu_11a", "ipu", ComboEnv(), {"ipuidx": 0x11a})
    check("ipu_neg", "ipu", ComboEnv(), {"ipuidx": -1})
    check("ipu_s16min", "ipu", ComboEnv(), {"ipuidx": -32768})

    # 76. resetMyMoney @0x60e54 (golden u83): op rmm. add (flag == 0) con
    #     techo 2000000000 (@0x60e7c), sub (flag != 0) con suelo 0; wrap
    #     int32 (adds/subs) antes del clamp.
    check("rmm_add", "rmm", ComboEnv(), {"rmmmon": 100, "rmmamt": 50})
    check("rmm_add_cero", "rmm", ComboEnv(), {"rmmmon": 0, "rmmamt": 0})
    check("rmm_add_amt_neg", "rmm", ComboEnv(),
          {"rmmmon": 100, "rmmamt": -50})
    check("rmm_add_cap", "rmm", ComboEnv(),
          {"rmmmon": 1999999990, "rmmamt": 100})
    check("rmm_add_cap_exacto", "rmm", ComboEnv(),
          {"rmmmon": 1999999999, "rmmamt": 1})
    check("rmm_add_wrap", "rmm", ComboEnv(),
          {"rmmmon": 2000000000, "rmmamt": 2000000000})
    check("rmm_add_wrap_neg", "rmm", ComboEnv(),
          {"rmmmon": -1, "rmmamt": -2000000000})
    check("rmm_sub", "rmm", ComboEnv(),
          {"rmmmon": 100, "rmmamt": 30, "rmmflg": 1})
    check("rmm_sub_suelo", "rmm", ComboEnv(),
          {"rmmmon": 5, "rmmamt": 10, "rmmflg": 1})
    check("rmm_sub_exacto0", "rmm", ComboEnv(),
          {"rmmmon": 5, "rmmamt": 5, "rmmflg": 1})
    check("rmm_sub_amt_neg", "rmm", ComboEnv(),
          {"rmmmon": 100, "rmmamt": -50, "rmmflg": 1})
    check("rmm_sub_wrap", "rmm", ComboEnv(),
          {"rmmmon": -1, "rmmamt": 2000000000, "rmmflg": 1})
    check("rmm_sub_flag2", "rmm", ComboEnv(),
          {"rmmmon": 100, "rmmamt": 30, "rmmflg": 2})

    # 77. setBoxUIInfo/setButtonUIInfoByBoxInfo @0x28cd0/0x28d2c (golden
    #     u84): op sbui. setButtonUIBaseInfo @0x28d00: op sbbb. asrs
    #     aritmeticos y muls con wrap 32 bits.
    check("sbui_basico", "sbui", ComboEnv(),
          {"uix": 40, "uiy": 30, "uiw": 200, "uih": 100,
           "ubx": 126, "ubw": 22, "ubh": 4, "uba5": 20})
    check("sbui_x0", "sbui", ComboEnv(),
          {"uix": 0, "uiy": 0, "uiw": 480, "uih": 320,
           "ubx": 167, "ubw": 52, "ubh": 2, "uba5": 10})
    check("sbui_w_impar", "sbui", ComboEnv(),
          {"uix": 7, "uiy": 9, "uiw": 21, "uih": 15,
           "ubx": 3, "ubw": 9, "ubh": 5, "uba5": 1})
    check("sbui_neg_x", "sbui", ComboEnv(),
          {"uix": -20, "uiy": -14, "uiw": 60, "uih": 40,
           "ubx": -5, "ubw": 16, "ubh": 6, "uba5": 2})
    check("sbui_neg_w", "sbui", ComboEnv(),
          {"uix": 10, "uiy": 10, "uiw": -8, "uih": -4,
           "ubx": 4, "ubw": -6, "ubh": 3, "uba5": 0})
    check("sbui_sin_uba5", "sbui", ComboEnv(),
          {"uix": 100, "uiy": 80, "uiw": 120, "uih": 90,
           "ubx": 50, "ubw": 30, "ubh": 8})
    check("sbbb_basico", "sbbb", ComboEnv(),
          {"uix": 16, "uiy": 58, "uiw": 100, "uih": 40,
           "uba5": 7, "uba6": 3})
    check("sbbb_sin_a5a6", "sbbb", ComboEnv(),
          {"uix": 0, "uiy": 0, "uiw": 64, "uih": 32})
    check("sbbb_neg", "sbbb", ComboEnv(),
          {"uix": -30, "uiy": -50, "uiw": -70, "uih": -90,
           "uba5": -2, "uba6": -4})

    # 78. setProcessTime/getProcessTime @0x61d9c/0x61db4 (golden u85):
    #     op ppt. Resta 64-bit (subs + sbcs); devuelve el ELAPSED lo
    #     (0 si negativa), no un booleano (corregido en u-D1).
    check("ppt_iguales", "ppt", ComboEnv(),
          {"ptlo": 1000, "pthi": 0, "pt0lo": 1000, "pt0hi": 0})
    check("ppt_despues", "ppt", ComboEnv(),
          {"ptlo": 1500, "pthi": 0, "pt0lo": 1000, "pt0hi": 0})
    check("ppt_antes", "ppt", ComboEnv(),
          {"ptlo": 900, "pthi": 0, "pt0lo": 1000, "pt0hi": 0})
    check("ppt_cruce_hi", "ppt", ComboEnv(),
          {"ptlo": 100, "pthi": 1, "pt0lo": 0xffffffff, "pt0hi": 0})
    check("ppt_hi_igual", "ppt", ComboEnv(),
          {"ptlo": 5, "pthi": 2, "pt0lo": 5, "pt0hi": 2})
    check("ppt_hi_menor", "ppt", ComboEnv(),
          {"ptlo": 0, "pthi": 1, "pt0lo": 0, "pt0hi": 2})
    check("ppt_neg_now", "ppt", ComboEnv(),
          {"ptlo": -1, "pthi": -1, "pt0lo": -1, "pt0hi": -1})
    check("ppt_neg_a_pos", "ppt", ComboEnv(),
          {"ptlo": 0, "pthi": 0, "pt0lo": -1, "pt0hi": -1})
    check("ppt_wrap64", "ppt", ComboEnv(),
          {"ptlo": 0, "pthi": -0x80000000, "pt0lo": 1, "pt0hi": 0x7fffffff})

    # 79. GL_SetAlpha @0x6cda0 (golden u87): op gsa. a > 0xff ->
    #     0x3f800000 (bits de 1.0f; el port anterior hacia 255 - desvio
    #     corregido); a < 0 -> 0; si no, a.
    check("gsa_neg", "gsa", ComboEnv(), {"gsaval": -5})
    check("gsa_cero", "gsa", ComboEnv(), {"gsaval": 0})
    check("gsa_100", "gsa", ComboEnv(), {"gsaval": 100})
    check("gsa_255", "gsa", ComboEnv(), {"gsaval": 255})
    check("gsa_256", "gsa", ComboEnv(), {"gsaval": 256})
    check("gsa_0x10000", "gsa", ComboEnv(), {"gsaval": 0x10000})

    # 80. GRP_Set/getScaleType @0x6927c/0x6928c (golden u87): op gsct.
    #     strb (u8) + lectura (s8): 255 -> -1, 128 -> -128.
    check("gsct_0", "gsct", ComboEnv(), {"gsctv": 0})
    check("gsct_3", "gsct", ComboEnv(), {"gsctv": 3})
    check("gsct_255", "gsct", ComboEnv(), {"gsctv": 255})
    check("gsct_128", "gsct", ComboEnv(), {"gsctv": 128})
    check("gsct_0x1ff", "gsct", ComboEnv(), {"gsctv": 0x1ff})

    # 81. setNoticeIndex @0x1d4dc (golden u88): op sni. Store plano.
    check("sni_0", "sni", ComboEnv(), {"nival": 0})
    check("sni_5", "sni", ComboEnv(), {"nival": 5})
    check("sni_neg", "sni", ComboEnv(), {"nival": -3})
    check("sni_wrap", "sni", ComboEnv(), {"nival": 0x1ff})

    # 82. setNoticeTotalLineCount @0x1d4fc (golden u88): op snlc.
    #     guarda max(n - 5, 0).
    check("snlc_5", "snlc", ComboEnv(), {"nlcv": 5})
    check("snlc_6", "snlc", ComboEnv(), {"nlcv": 6})
    check("snlc_10", "snlc", ComboEnv(), {"nlcv": 10})
    check("snlc_4", "snlc", ComboEnv(), {"nlcv": 4})
    check("snlc_cero", "snlc", ComboEnv(), {"nlcv": 0})
    check("snlc_neg", "snlc", ComboEnv(), {"nlcv": -3})

    # 83. setLocaleType @0x1cdb8 (golden u89): op slt. strcmp EXACTO
    #     (no substr como el strstr viejo del port: "kok" -> 0).
    check("slt_ko_kr", "slt", ComboEnv(), {"sltv": "ko_KR"})
    check("slt_ko", "slt", ComboEnv(), {"sltv": "ko"})
    check("slt_ja_jp", "slt", ComboEnv(), {"sltv": "ja_JP"})
    check("slt_ja", "slt", ComboEnv(), {"sltv": "ja"})
    check("slt_es", "slt", ComboEnv(), {"sltv": "es_ES"})
    check("slt_vacio", "slt", ComboEnv(), {"sltv": ""})
    check("slt_kok", "slt", ComboEnv(), {"sltv": "kok"})
    check("slt_mayus", "slt", ComboEnv(), {"sltv": "KO"})
    check("slt_ko_ext", "slt", ComboEnv(), {"sltv": "ko_KR.UTF-8"})

    # 84. setTouchPhone @0x691a4 + isThisTouchPhone @0x691b4 (golden u89):
    #     op stp (strb cast u8 + ldrb plano).
    check("stp_0", "stp", ComboEnv(), {"stpv": 0})
    check("stp_1", "stp", ComboEnv(), {"stpv": 1})
    check("stp_255", "stp", ComboEnv(), {"stpv": 255})
    check("stp_1ff", "stp", ComboEnv(), {"stpv": 0x1ff})
    check("stp_neg", "stp", ComboEnv(), {"stpv": -1})

    # 85. isThisTouchPhone @0x691b4 con el global a 0 (op ittp) e
    #     isTouchScreenSupport @0x691a0 constante 1 (op itss).
    check("ittp_cero", "ittp", ComboEnv(), {})
    check("itss_uno", "itss", ComboEnv(), {})

    # 86. getPlatformVersion @0x1ce4c (golden u90): op gpv.
    check("gpv_uno", "gpv", ComboEnv(), {})

    # 87. setLogoStatus @0x28d90 + getLogoStatus @0x28da0 (golden u91):
    #     op slg (strb cast u8 + ldrb con sign-extension s8).
    check("slg_0", "slg", ComboEnv(), {"slgv": 0})
    check("slg_1", "slg", ComboEnv(), {"slgv": 1})
    check("slg_2", "slg", ComboEnv(), {"slgv": 2})
    check("slg_7f", "slg", ComboEnv(), {"slgv": 0x7f})
    check("slg_80", "slg", ComboEnv(), {"slgv": 0x80})
    check("slg_ff", "slg", ComboEnv(), {"slgv": 255})
    check("slg_neg", "slg", ComboEnv(), {"slgv": -1})
    check("slg_1ff", "slg", ComboEnv(), {"slgv": 0x1ff})

    # 88. setSelectIndex @0x28d70 + getSelectIndex @0x28d80 (golden u91):
    #     op ssel (str/ldr plano 32 bits sobre 0x10ea98).
    check("ssel_0", "ssel", ComboEnv(), {"sselv": 0})
    check("ssel_5", "ssel", ComboEnv(), {"sselv": 5})
    check("ssel_neg", "ssel", ComboEnv(), {"sselv": -3})
    check("ssel_grande", "ssel", ComboEnv(), {"sselv": 0x12345678})

    # 89. setDrawItemInfoStartY @0x29e04 (golden u92): op sdiy (str
    #     plano sobre 0x10eaf8).
    check("sdiy_3e", "sdiy", ComboEnv(), {"sdiyv": 0x3e})
    check("sdiy_0", "sdiy", ComboEnv(), {"sdiyv": 0})
    check("sdiy_neg", "sdiy", ComboEnv(), {"sdiyv": -7})

    # 90. setDrawItemInfoStartY2 @0x2cba0 (golden u92): op sdiy2 (str
    #     plano sobre 0x10eaf0).
    check("sdiy2_3e", "sdiy2", ComboEnv(), {"sdiy2v": 0x3e})
    check("sdiy2_0", "sdiy2", ComboEnv(), {"sdiy2v": 0})
    check("sdiy2_neg", "sdiy2", ComboEnv(), {"sdiy2v": -7})

    # 91. getItemSelectIndex @0x28324 (golden u93): op gisi (ldrsh s16
    #     del global 0x10eafe; el Shop hace de global).
    check("gisi_5", "gisi", ComboEnv(), {"gisiv": 5})
    check("gisi_neg", "gisi", ComboEnv(), {"gisiv": -1})
    check("gisi_7fff", "gisi", ComboEnv(), {"gisiv": 32767})
    check("gisi_8000", "gisi", ComboEnv(), {"gisiv": 0x8000})
    check("gisi_ffff", "gisi", ComboEnv(), {"gisiv": 0xffff})

    # 92. setButtonInfoIndex @0x29b5c (golden u93): op sbidx (str plano
    #     sobre 0x10eb04).
    check("sbidx_0", "sbidx", ComboEnv(), {"sbidxv": 0})
    check("sbidx_7", "sbidx", ComboEnv(), {"sbidxv": 7})
    check("sbidx_neg", "sbidx", ComboEnv(), {"sbidxv": -2})

    print("---")
    if FAILS:
        print("FALLAS: %d -> %s" % (len(FAILS), ", ".join(FAILS)))
        return 1
    print("TODO OK")
    return 0


if __name__ == "__main__":
    sys.exit(main())
