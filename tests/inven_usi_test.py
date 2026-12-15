#!/usr/bin/env python3
"""Golden de useItem @ELF 0x63150..0x635b2 (u143). Espejo Python
INDEPENDIENTE del port port/src/inventory.c (inven_use_item). Compila
tests/inventory_golden.c + port/src (inventory/item/question/rng) con el
modo usi.

Fuente: desensamblado capstone insn a insn (u143). Estructura:

@0x63150-0x6316e: id < 0 -> return 0 (cmp r0,r7; bge @0x6316a-e; ret r7=0
via 0x6357e). slot -> idx_use ([sp,0x14] @0x63174).

@0x63170-0x6319e: idx_use si slot < 0: getItemInvenType(id) (bl 0x62930
@0x63170) == 0 -> idx_use = (s8)question_get_sort_index((s8)*(0x10ea51))
(movs r0,#0 + ldrsb @0x63180-4, GOT 0x796cc -> 0x10ea51; bl 0x630d4
@0x63186 + lsls/asrs #0x18 @0x6318a-c); != 0 -> idx_use = *(u8)0x10ea50
(ldrb @0x6319a, GOT 0x796ec).

@0x631a0-0x631c6: idx = getItemUseDataIdx(id) (bl 0x63124 @0x631a0);
type = getItemUseDataType(id) (bl 0x630f8 @0x631a8); tab = *(GOT 0x79d70)
= 0xe7ab2 (records 8 B: id s16, type u8, min s16 @+4, max s16 @+6 —
misma tabla u114, INVEN_USE_ITEM_TAB[34][4]); rmin = (s16)[tab+idx*8+4]
(ldrsh @0x631b8), rmax = (s16)[+6] (ldrsh @0x631bc); rnd = rng_get(rmax -
rmin) (subs @0x631be + bl 0x6baf4 @0x631c0; rng_get: n <= 0 -> 0, n > 0
-> urand % n); ret = rmin + rnd (adds @0x631c6). Con los records reales
(min == max o min = -1 / max = 0) rnd es siempre 0 -> ret determinista.

@0x631c8-0x63204: bonus pasivo. base = (s8)my_skill[0x4d] (ldr r1 =
*(GOT 0x795ec) = 0x11c37f @0x631ca + adds #0x4d + ldrb + sign); base > 0
-> sum = add_skill[0x4d] + base (ldr r2 = *(GOT 0x797ec) = 0x11c31d
@0x631dc-e2 + adds @0x631e4); pi = getPassiveSkillDetailDataIndex(0x4d)
(bl 0x569e0 @0x631e6); row = *(GOT 0x797f8) = 0xdd0ee + pi*5 (lsls #2 +
adds @0x631ec-ee + adds @0x631f6; filas de 5 B: +1 mul u8, +2 add u8);
bonus = (u8)((u8)sum) (lsls/lsrs #0x18 @0x631f2-4, tras el bl) y bonus =
(u8)(row[1] * bonus + row[2]) (ldrb/muls @0x631f8-fa + ldrb/adds
@0x631fc-fe + lsls/lsrs @0x63200-2). base <= 0 -> bonus = 0.

@0x63206-0x63530: switch (type) via __gnu_thumb1_case_uhi (bl 0x6e9a4
@0x6320e; tabla u16 inline @0x63212, destino = 0x63212 + (s16)entry*2):
0 -> 0x6323c, 1 -> 0x6325e, 2 -> 0x63290, 3 -> 0x632aa, 4 -> 0x632c2,
5 -> 0x63324, 6 -> 0x6337e, 13 -> 0x633a6, 14 -> 0x63448, 15 -> 0x634f8,
18 -> 0x6350a, 20 -> 0x634fc; 7-12/16/17/19 y type > 0x14 (bhi @0x63206-a
-> 0x63530) caen al default con r6 = 0 (flag popup). Los tipos 1 y 3 no
tienen item real en la tabla (sin caso observable en juego).

Casos (unit = arg2, campos s32 +0x1c/+0x20 y +0x24/+0x28 cur/max, word
+0xc0 y acumulador s32 +0xc4):
- 0 @0x6323c: addv = ret * (s8)bonus / 100 (lsls/asrs + muls @0x6323c-40
  + idiv 0x6e9b8 @0x63242-4); ret += addv; ret += unit[0x1c]; unit[0x1c]
  = ret; si ret > unit[0x20] -> unit[0x1c] = unit[0x20].
- 1 @0x6325e (sin item real): ret = max1 * ret / 100; ret += (s8)bonus *
  ret / 100; ret += unit[0x1c]; store; cap a max1.
- 2 @0x63290: addv = ret * (s8)bonus / 100; ret += addv + unit[0x24];
  store; cap a unit[0x28].
- 3 @0x632aa (sin item real): ret = max2 * ret / 100; ret += (s8)bonus *
  ret / 100 + unit[0x24]; store; cap a max2.
- 4 @0x632c2: a = max1 * ret / 100; b = (s8)bonus * a / 100; unit[0x1c]
  += a + b (cap max1); c = max2 * ret / 100; ret = c + (s8)bonus * c /
  100 + unit[0x24]; store; cap max2.
- 5 @0x63324 (volver al pueblo): *(0x106986) = currentFieldMap (GOT
  0x79324 -> 0x110efe, ldrh/strh @0x63330-2); X = *(GOT 0x79318) =
  0x11181c (ldr [r4] @0x6333c); *(0x106984) = X[0x92] viejo (strh
  @0x63346); *(0x106982) = X[0x94] viejo (@0x6334e); *(0x106980) = 1
  (strb @0x63356); nextFieldMap (GOT 0x79328 -> 0x110efc) = 0 (strh
  @0x6335c); X[0x92] = cOtP(0x19) = 0x19*18+9 = 459 (bl 0x60d04 @0x6335e
  + strh @0x63362); X[0x94] = cOtP(0x1e) = 0x1e*18+9 = 549 (@0x63368-6e);
  setGamePlayStatus(2) (bl 0x22850 @0x63372) + setGameStatusGamePlaying()
  (bl 0x4a8c4 @0x63378); r6 = 0.
- 6 @0x6337e: *(0x10e9d1) = 5 (GOT 0x79558, strb @0x63386);
  setGamePlayStatus(4) (@0x63388); changeInGameMenu(0x16, 1) (bl 0x2cbb0
  @0x63390); *(0x10e9cc) = (s32)(s16)*(*(GOT 0x79624) = 0x10ea58) (ldr
  [r2] @0x6339c + ldrsh @0x633a0 + str @0x633a2); RETURN 1 sin remover
  el item ni popup (b 0x6352c).
- 13 @0x633a6 (pergamino de warp): lvl = (s8)*(GOT 0x794a4) = 0x11c5a1
  (ldrb @0x633b2); wr = *(GOT 0x79a9c) = 0x100460 + lvl*0xc (movs #0xc +
  muls @0x633aa-ba; records de 6 u16, usa +0..+6); w0..w3 = wr[0..3]
  (ldrh @0x633bc-0x633c8); pos = unit[0xc0] (ldr @0x633da) +
  Σ ((s16)m_i - (s16)w_i) con m_i = 0x11c59c/0x11c596/0x11c590/0x11c58a
  (GOT 0x79708/0x79710/0x79718/0x79720; ldrsh + subs/adds @0x633d2-0x63428);
  unit[0xc0] = pos (str @0x6342a); m_i = w_i (strh @0x63410/36/42/44);
  resetMyStat(unit) (bl 0x5d174 @0x6348e); r6 = 1.
- 14 @0x63448: sum = unit[0xc4] (ldr @0x6344c); loop k = 0..0x61 (cmp
  #0x62 @0x63460-2): old = (s8)my_skill[k] (ldrsb @0x63458);
  my_skill[k] = k (strb @0x6345c); sum += old (@0x6345e); unit[0xc4] =
  sum (str @0x63468); p = *(GOT 0x795c4) = 0x10ff9e (.bss), end = p +
  0x50 (adds @0x63476): por record de 0xa, si (s8)*p == 3 (ldrsb
  @0x6347a + cmp @0x6347c) -> *p = 0, p[2..3] = 0xffff (rsbs r1,#1
  @0x63472 + strh @0x63482), p[6..7] = 0 (@0x63484); resetMyStat; r6 = 1.
- 15 @0x634f8: *(GOT 0x792f8) = 0x123b48 += 0x10 (ldrb/adds/strb
  @0x63500-4); r6 = 1.
- 18 @0x6350a: *(0x10e9d1) = 0 (strb @0x63514); setGamePlayStatus(4)
  (@0x63516); changeInGameMenu(0x16, 1) (@0x6351e); *(0x10ea51) = (u8)
  idx_use (ldrb [r1,r7] @0x63526 + strb @0x6352a); RETURN 1 sin remover
  ni popup.
- 20 @0x634fc: *(GOT 0x79828) = 0x11ebc2 (stash) += 0x10 (cola
  compartida con 15 @0x634fe-0x63504); r6 = 1.

@0x6353c-0x635b2: inven_remove_item_use_idx(id, 1, (s8)idx_use) (bl
0x62f88 @0x6353c, port u108); ret = 1 (@0x63540); si r6 != 0 (13/14/15/
20): s1 = getLocalizedString(0xf69ad + id*0x2d) (muls @0x6354a + ldr
*(GOT 0x792fc) @0x6354e + adds @0x63550 + bl 0x1cc74 @0x63552; base de
nombres "KEY_STR_753"); s2 = getLocalizedString("KEY_STR_1962" @0x773d6,
ldr r0 = 0x13e78 + add r0,pc @0x63558-5a + bl @0x6355c); sprintf(buf,
"%s %s" @0x75d7e, s1, s2) (blx 0x1ad34 @0x6356a); setPopupInfo(0, -1
(rsbs r1,r7,#0 @0x6356e), buf, 0xfff9d7 (literal @0x635b0), -1 ([sp]
@0x63576), 1 ([sp,#4] @0x63578)) (bl 0x2b334 @0x6357a). Return ret
(adds r0,r7,#0 @0x6357e).

El espejo replica cada caso en Python (incluye la remocion
inven_remove_item_use_idx: categoria por INVEN_CAT_TAB sobre ITEM_DATA,
b5 = (s8)ITEM_DATA[id*9+5]; con los records sembrados stackables
(b5 = 0, cnt >= 2) solo decrementa el contador, y con inventario vacio
retorna antes de tocar nada). Los unicos valores aleatorios provienen de
overrides min<max del test; el espejo exige que el resultado este en el
conjunto posible [rmin, rmax-1] (rng_get(n) = urand % n), igual que u142.
"""
import os
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
TESTS = os.path.join(ROOT, "tests")
BIN = "/tmp/inven_usi_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
DB = elf.read(0xEEAF0, 868 * 9)

checks = 0
FAILS = []

cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                     "-I" + SRC,
                     os.path.join(TESTS, "inventory_golden.c"),
                     os.path.join(SRC, "inventory.c"),
                     os.path.join(SRC, "item.c"),
                     os.path.join(SRC, "question.c"),
                     os.path.join(SRC, "rng.c"), "-o", BIN],
                    capture_output=True, text=True)
if cc.returncode != 0:
    print(cc.stderr)
    sys.exit(1)
if cc.stderr.strip():
    print("WARNINGS:", cc.stderr)
    sys.exit(1)


def eq(name, e, a):
    global checks
    checks += 1
    if e != a:
        FAILS.append(f"{name}: esperado {e} obtenido {a}")


def s8(v):
    return v - 256 if v > 127 else v


def s16(v):
    return v - 0x10000 if v > 0x7FFF else v


def u16(v):
    return v & 0xFFFF


def idiv(a, b):
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


CAT_TAB = [2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]


def cat_of(i):
    d = (DB[i * 9] - 0x12) & 0xFF
    return CAT_TAB[d] if d <= 0xA else 0


def b5(i):
    return s8(DB[i * 9 + 5])


# ---------------- caso matematico espejo -------------------------------

CAT_TAB = [2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]

# Tabla use-item real @0xe7ab2 (misma que USI_REAL_TAB del golden).
USI_TAB = [
    (768, 0, 400, 400), (769, 0, 1000, 1000), (770, 0, 2000, 2000),
    (771, 2, 200, 200), (772, 2, 400, 400), (773, 2, 1000, 1000),
    (774, 4, 20, 20), (775, 4, 45, 45), (776, 4, 70, 70),
    (777, 5, -1, 0), (778, 6, -1, 0), (779, 6, -1, 0), (780, 6, -1, 0),
    (781, 6, -1, 0), (782, 6, -1, 0), (783, 6, -1, 0),
    (786, 12, -1, 0), (788, 11, -1, 0), (789, 10, -1, 0),
    (790, 7, -1, 0), (791, 8, -1, 0), (792, 9, -1, 0),
    (793, 15, -1, 0), (794, 20, -1, 0), (795, 16, -1, 0),
    (796, 17, -1, 0), (797, 13, -1, 0), (798, 14, -1, 0),
    (799, 18, -1, 0), (800, 19, -1, 0), (801, 19, -1, 0),
    (802, 19, -1, 0), (803, 19, -1, 0), (804, 19, -1, 0),
]


def cat_of(i):
    d = (DB[i * 9] - 0x12) & 0xFF
    return CAT_TAB[d] if d <= 0xA else 0


def b5(i):
    return s8(DB[i * 9 + 5])


def mirror_run(id, slot, keys):
    """Replica inven_use_item y devuelve el output esperado (dict)."""
    mys = [0] * 0x100
    ask = [0] * 0x100
    psd = [0] * 16
    warp = [0] * 24
    leader = [0] * 0x100
    t14 = [0] * 0x50
    inv = {0: [(0, 0)] * 6, 1: [(0, 0)] * 6, 2: [(0, 0)] * 6}
    cur = [0, 0, 0]
    st = {"t15v": 0, "t20v": 0, "pocket": 0, "sortidx": 0, "g80": 0,
          "g82": 0, "g84": 0, "g86": 0, "nxt": 0, "t6b": 0, "used": 0,
          "m1": 0, "m2": 0, "m3": 0, "m4": 0, "sf": 0, "stab": {},
          "lvl": 0, "rec0": 0, "hook": 0, "gps": 0, "last_gps": 0,
          "gsgp": 0, "cigm": 0, "cigm_s": 0, "cigm_i": 0, "rms": 0,
          "pop": 0, "popargs": None, "popstr": ""}
    pi = keys.get("pi", 0)

    def wr32(off, val):
        leader[off:off + 4] = list((val & 0xFFFFFFFF).to_bytes(4, "little"))

    def rd32(off):
        return int.from_bytes(leader[off:off + 4], "little", signed=True)

    for k, v in keys.items():
        if k == "sk4d":
            mys[0x4D] = v & 0xFF
        elif k == "mys":
            for n, b in enumerate(v):
                if n < 0x62:
                    mys[n] = b & 0xFF
        elif k == "ask4d":
            ask[0x4D] = v & 0xFF
        elif k == "pimul":
            psd[pi * 5 + 1] = v & 0xFF
        elif k == "piadd":
            psd[pi * 5 + 2] = v & 0xFF
        elif k == "pocket":
            st["pocket"] = v & 0xFF
        elif k == "sortidx":
            st["sortidx"] = v & 0xFF
        elif k == "sf":
            st["sf"] = v
        elif k == "stab":
            st["stab"] = dict(v)
        elif k == "u1c":
            wr32(0x1C, v)
        elif k == "u20":
            wr32(0x20, v)
        elif k == "u24":
            wr32(0x24, v)
        elif k == "u28":
            wr32(0x28, v)
        elif k == "uc0":
            wr32(0xC0, v)
        elif k == "uc4":
            wr32(0xC4, v)
        elif k == "lvl":
            st["lvl"] = v & 0xFF
        elif k == "w0":
            warp[st["lvl"] * 6 + 0] = v & 0xFFFF
        elif k == "w1":
            warp[st["lvl"] * 6 + 1] = v & 0xFFFF
        elif k == "w2":
            warp[st["lvl"] * 6 + 2] = v & 0xFFFF
        elif k == "w3":
            warp[st["lvl"] * 6 + 3] = v & 0xFFFF
        elif k == "m1":
            st["m1"] = v & 0xFFFF
        elif k == "m2":
            st["m2"] = v & 0xFFFF
        elif k == "m3":
            st["m3"] = v & 0xFFFF
        elif k == "m4":
            st["m4"] = v & 0xFFFF
        elif k == "t14":
            for n, b in enumerate(v):
                if n < 0x50:
                    t14[n] = b
        elif k == "t15v":
            st["t15v"] = v & 0xFF
        elif k == "t20v":
            st["t20v"] = v & 0xFF
        elif k == "curmap" or k == "g86":
            st["g86"] = v & 0xFFFF
        elif k == "g82":
            st["g82"] = v & 0xFFFF
        elif k == "g84":
            st["g84"] = v & 0xFFFF
        elif k == "g80":
            st["g80"] = v & 0xFF
        elif k == "nextmap":
            st["nxt"] = v & 0xFFFF
        elif k == "l92":
            leader[0x92:0x94] = list((v & 0xFFFF).to_bytes(2, "little"))
        elif k == "l94":
            leader[0x94:0x96] = list((v & 0xFFFF).to_bytes(2, "little"))
        elif k == "rec0":
            st["rec0"] = v & 0xFFFF
        elif k == "used":
            st["used"] = v & 0xFFFFFFFF
        elif k == "seed":
            c, mx, cu, nf, cp, sid = v
            inv[c] = [(sid, cp)] * nf + [(0, 0)] * (6 - nf)
            cur[c] = cu
        elif k == "patch":
            c, ix, sid, cnt = v
            row = list(inv[c])
            row[ix] = (sid, cnt)
            inv[c] = row

    if id < 0:
        st["R"] = 0
        return emit(mys, t14, leader, inv, cur, st)

    itype = cat_of(id)
    if slot < 0:
        if itype == 0:
            ix = st["sortidx"]
            if st["sf"] != 0:
                ix = st["stab"].get(ix, ix)
            idx_use = s8(ix & 0xFF)
        else:
            idx_use = st["pocket"]
    else:
        idx_use = slot

    ent = next(r for r in USI_TAB if r[0] == id)
    typ = ent[1]
    rmin = keys.get("min", ent[2])
    rmax = keys.get("max", ent[3])
    n = rmax - rmin
    ret = rmin  # rnd: 0 con los records reales; "RND" con override min<max
    rnd_rand = n > 0

    base = s8(mys[0x4D])
    bonus = 0
    if base > 0:
        suma = ask[0x4D] + base
        row = psd[pi * 5:pi * 5 + 5]
        bonus = (row[1] * (suma & 0xFF) + row[2]) & 0xFF
    sb = s8(bonus)

    r6 = 0
    if typ > 0x14:
        r6 = 0
    elif typ == 0:
        addv = idiv(ret * sb, 100)
        ret += addv + rd32(0x1C)
        wr32(0x1C, ret)
        if ret > rd32(0x20):
            wr32(0x1C, rd32(0x20))
    elif typ == 1:
        max1 = rd32(0x20)
        ret = idiv(max1 * ret, 100)
        ret += idiv(sb * ret, 100) + rd32(0x1C)
        wr32(0x1C, ret)
        if ret > max1:
            wr32(0x1C, max1)
    elif typ == 2:
        addv = idiv(ret * sb, 100)
        max2 = rd32(0x28)
        ret += addv + rd32(0x24)
        wr32(0x24, ret)
        if ret > max2:
            wr32(0x24, max2)
    elif typ == 3:
        max2 = rd32(0x28)
        ret = idiv(max2 * ret, 100)
        ret += idiv(sb * ret, 100) + rd32(0x24)
        wr32(0x24, ret)
        if ret > max2:
            wr32(0x24, max2)
    elif typ == 4:
        max1 = rd32(0x20)
        a = idiv(max1 * ret, 100)
        b = idiv(sb * a, 100)
        c1 = rd32(0x1C) + a + b
        wr32(0x1C, c1)
        if c1 > max1:
            wr32(0x1C, max1)
        max2 = rd32(0x28)
        c = idiv(max2 * ret, 100)
        ret = c + idiv(sb * c, 100) + rd32(0x24)
        wr32(0x24, ret)
        if ret > max2:
            wr32(0x24, max2)
    elif typ == 5:
        st["g84"] = int.from_bytes(leader[0x92:0x94], "little")
        st["g82"] = int.from_bytes(leader[0x94:0x96], "little")
        st["g80"] = 1
        st["nxt"] = 0
        leader[0x92:0x94] = (459).to_bytes(2, "little")
        leader[0x94:0x96] = (549).to_bytes(2, "little")
        st["gps"] += 1
        st["last_gps"] = 2
        st["gsgp"] += 1
    elif typ == 6:
        st["t6b"] = 5
        st["gps"] += 1
        st["last_gps"] = 4
        st["cigm"] += 1
        st["cigm_s"] = 0x16
        st["cigm_i"] = 1
        st["used"] = s16(st["rec0"]) & 0xFFFFFFFF
        st["R"] = 1
        return emit(mys, t14, leader, inv, cur, st)
    elif typ == 13:
        lvl2 = s8(st["lvl"])
        w = warp[lvl2 * 6:lvl2 * 6 + 4]
        pos = rd32(0xC0)
        for mi, wi in zip((st["m1"], st["m2"], st["m3"], st["m4"]), w):
            pos += s16(mi) - s16(wi)
        wr32(0xC0, pos)
        st["m1"], st["m2"], st["m3"], st["m4"] = w
        st["rms"] += 1
        r6 = 1
    elif typ == 14:
        suma = rd32(0xC4)
        for k2 in range(0x62):
            old = s8(mys[k2])
            mys[k2] = k2
            suma += old
        wr32(0xC4, suma)
        p = 0
        while p != 0x50:
            if s8(t14[p]) == 3:
                t14[p] = 0
                t14[p + 2] = 0xFF
                t14[p + 3] = 0xFF
                t14[p + 6] = 0
                t14[p + 7] = 0
            p += 0xA
        st["rms"] += 1
        r6 = 1
    elif typ == 15:
        st["t15v"] = (st["t15v"] + 0x10) & 0xFF
        r6 = 1
    elif typ == 18:
        st["t6b"] = 0
        st["gps"] += 1
        st["last_gps"] = 4
        st["cigm"] += 1
        st["cigm_s"] = 0x16
        st["cigm_i"] = 1
        st["sortidx"] = idx_use & 0xFF
        st["R"] = 1
        return emit(mys, t14, leader, inv, cur, st)
    elif typ == 20:
        st["t20v"] = (st["t20v"] + 0x10) & 0xFF
        r6 = 1

    # inven_remove_item_use_idx(id, 1, (s8)idx_use): con los records
    # sembrados por el test (stackables b5=0 con cnt>=2, o slot vacio)
    # solo hay decremento de contador o retorno temprano.
    if idx_use >= 0:
        c = cat_of(id)
        row = list(inv[c])
        rid, cnt = row[idx_use]
        if rid == id:
            if b5(id) == 0:
                rest = (cnt - 1) & 0xFFFF
                row[idx_use] = (rid, rest)
                if rest <= 0:
                    row[idx_use] = (0, 0)
                    cur[c] = max(0, cur[c] - 1)
            else:
                row[idx_use] = (0, 0)
                cur[c] = max(0, cur[c] - 1)
            inv[c] = row
    st["R"] = 1
    if r6 != 0:
        st["pop"] += 1
        st["popargs"] = (0, -1, 0xFFF9D7, -1, 1)
        st["popstr"] = "S1 S2"
    return emit(mys, t14, leader, inv, cur, st)


def emit(mys, t14, leader, inv, cur, st):
    o = {}
    o["R"] = str(st.get("R", 1))
    o["U1C"] = str(int.from_bytes(leader[0x1C:0x20], "little", signed=True))
    o["U24"] = str(int.from_bytes(leader[0x24:0x28], "little", signed=True))
    o["UC0"] = str(int.from_bytes(leader[0xC0:0xC4], "little", signed=True))
    o["UC4"] = str(int.from_bytes(leader[0xC4:0xC8], "little", signed=True))
    o["SK"] = " ".join(str(v) for v in mys[:0x62])
    o["T14"] = " ".join(str(v) for v in t14)
    o["T15"] = str(st["t15v"])
    o["T20"] = str(st["t20v"])
    o["SORT"] = str(st["sortidx"])
    o["T6B"] = str(st["t6b"])
    u = st["used"]
    o["USED"] = str(u - 0x100000000 if u >= 0x80000000 else u)
    o["G80"] = str(st["g80"])
    o["G82"] = str(st["g82"])
    o["G84"] = str(st["g84"])
    o["G86"] = str(st["g86"])
    o["NEXT"] = str(st["nxt"])
    o["L92"] = str(int.from_bytes(leader[0x92:0x94], "little"))
    o["L94"] = str(int.from_bytes(leader[0x94:0x96], "little"))
    o["M"] = f"{st['m1']} {st['m2']} {st['m3']} {st['m4']}"
    o["GPS"] = f"{st['gps']} {st['last_gps']}"
    o["GSGP"] = str(st["gsgp"])
    o["CIGM"] = f"{st['cigm']} {st['cigm_s']} {st['cigm_i']}"
    o["RMS"] = str(st["rms"])
    if st["popargs"]:
        pa = st["popargs"]
        o["POP"] = f"{st['pop']} {pa[0]} {pa[1]} {pa[2]} {pa[3]} {pa[4]}"
    else:
        o["POP"] = f"{st['pop']} 0 0 0 0 0"
    o["POPSTR"] = st["popstr"]
    for c in range(3):
        o[f"INV{c}"] = (f"{cur[c]} " +
                        " ".join(f"{a}:{b}" for (a, b) in inv[c]) +
                        f" {st['hook']}")
    return o


def run_c(id, slot, keys):
    args = [BIN, "usi", str(id), str(slot)]
    for k, v in keys.items():
        if k == "stab":
            args.append("stab=" + ",".join(f"{a}:{b}"
                                           for a, b in v.items()))
        elif k == "seed":
            args.append("seed=" + ":".join(str(x) for x in v))
        elif k == "patch":
            args.append("patch=" + ":".join(str(x) for x in v))
        elif k == "t14":
            args.append("t14=" + "".join(f"{b:02x}" for b in v))
        elif k == "mys":
            args.append("mys=" + ",".join(str(x) for x in v))
        else:
            args.append(f"{k}={v}")
    out = subprocess.run(args, capture_output=True, text=True)
    if out.returncode != 0:
        FAILS.append(f"run {id} rc={out.returncode}: {out.stderr[:200]}")
        return {}
    d = {}
    for ln in out.stdout.splitlines():
        p = ln.split(" ", 1)
        d[p[0]] = p[1] if len(p) > 1 else ""
    return d


def check(name, id, slot, keys, expect):
    got = run_c(id, slot, keys)
    exp = mirror_run(id, slot, keys)
    for k, ev in expect.items():
        if callable(ev):
            ev(got, k, name)
        else:
            eq(f"{name}.{k}", ev, got.get(k, "<no>"))
            eq(f"{name}.{k}.mirror", exp.get(k, "<no>"),
               got.get(k, "<no>"))


# --- casos -------------------------------------------------------------

# id < 0 -> 0 inmediato
check("id<0", -1, 0, {}, {"R": "0"})

# T0 (768): ret = 400, sin bonus, resta del slot sembrado
check("t0", 768, 0, {"u20": 1000, "seed": (0, 20, 1, 1, 2, 768)},
      {"R": "1", "U1C": "400", "INV0": "1 768:1 0:0 0:0 0:0 0:0 0:0 0",
       "POP": "0 0 0 0 0 0", "RMS": "0", "T6B": "0"})
# T0 sin inventario: la remocion no toca nada
check("t0-noseed", 769, 0, {"u20": 2000},
      {"R": "1", "U1C": "1000",
       "INV0": "0 0:0 0:0 0:0 0:0 0:0 0:0 0"})
# T0 cap superior
check("t0-cap", 770, 0, {"u1c": 900, "u20": 1000}, {"U1C": "1000"})
check("t0-cap2", 768, 0, {"u20": 300}, {"U1C": "300"})
# T0 bonus pasivo: sum=30 -> (u8)(2*30+5)=65 -> 400 + 400*65/100 = 660
check("t0-pas", 768, 0,
      {"sk4d": 10, "ask4d": 20, "pi": 0, "pimul": 2, "piadd": 5,
       "u20": 1000}, {"U1C": "660"})
check("t0-pas-cap", 768, 0,
      {"sk4d": 10, "ask4d": 20, "pi": 0, "pimul": 2, "piadd": 5,
       "u1c": 900, "u20": 1000}, {"U1C": "1000"})
# T0 bonus con wrap de sum: (u8)260 = 4 -> (u8)(2*4+5) = 13 -> 452
check("t0-pas-wrap", 768, 0,
      {"sk4d": 10, "ask4d": 250, "pi": 0, "pimul": 2, "piadd": 5,
       "u20": 1000}, {"U1C": "452"})
# T0 bonus con pi != 0 (fila pi*5): sum=10 -> (u8)(1*10+3)=13 -> 452
check("t0-pas-pi1", 768, 0,
      {"sk4d": 10, "ask4d": 0, "pi": 1, "pimul": 1, "piadd": 3,
       "u20": 1000}, {"U1C": "452"})
# T0 min/max override: ret en [rmin, rmax-1] (rng_get(n) = urand % n)
check("t0-enum", 768, 0, {"min": 3, "max": 9, "u20": 1000},
      {"U1C": lambda got, k, name: eq(
          f"{name}.U1C", True,
          got.get("U1C", "?").isdigit() and 3 <= int(got["U1C"]) <= 8)})
check("t0-det", 768, 0, {"min": 7, "max": 8, "u20": 1000}, {"U1C": "7"})
check("t0-det2", 768, 0, {"min": 7, "max": 8, "u1c": 900, "u20": 1000},
      {"U1C": "907"})

# T2 (771): ret=200 sobre unit[0x24], cap unit[0x28]
check("t2", 771, 0,
      {"u24": 100, "u28": 500, "seed": (0, 20, 1, 1, 5, 771)},
      {"U24": "300", "R": "1",
       "INV0": "1 771:4 0:0 0:0 0:0 0:0 0:0 0"})
check("t2-cap", 771, 0, {"u24": 100, "u28": 150}, {"U24": "150"})
# T4 (774): HP y MP a la vez
check("t4", 774, 0,
      {"u20": 1000, "u28": 1000, "seed": (0, 20, 1, 1, 3, 774)},
      {"U1C": "200", "U24": "200", "R": "1",
       "INV0": "1 774:2 0:0 0:0 0:0 0:0 0:0 0"})
check("t4-cap", 774, 0,
      {"u1c": 950, "u20": 1000, "u24": 950, "u28": 1000},
      {"U1C": "1000", "U24": "1000"})

# T5 (777): volver al pueblo
check("t5", 777, 0,
      {"curmap": 7, "l92": 11, "l94": 22, "seed": (0, 20, 1, 1, 2, 777)},
      {"R": "1", "G86": "7", "G84": "11", "G82": "22", "G80": "1",
       "NEXT": "0", "L92": "459", "L94": "549", "GPS": "1 2",
       "GSGP": "1", "CIGM": "0 0 0", "RMS": "0", "POP": "0 0 0 0 0 0",
       "INV0": "1 777:1 0:0 0:0 0:0 0:0 0:0 0"})

# T6 (778): menu de uso, NO remueve el item
check("t6", 778, 0,
      {"rec0": 1234, "used": 77, "seed": (0, 20, 1, 1, 3, 778)},
      {"R": "1", "T6B": "5", "USED": "1234", "GPS": "1 4", "GSGP": "0",
       "CIGM": "1 22 1", "RMS": "0", "POP": "0 0 0 0 0 0",
       "INV0": "1 778:3 0:0 0:0 0:0 0:0 0:0 0"})
check("t6-neg", 778, 0, {"rec0": 0xFFCE}, {"USED": "-50"})

# T13 (797): pergamino de warp
check("t13", 797, 0,
      {"uc0": 1000, "m1": 100, "m2": 200, "m3": 300, "m4": 400,
       "lvl": 1, "w0": 10, "w1": 20, "w2": 30, "w3": 40},
      {"R": "1", "UC0": "1900", "M": "10 20 30 40", "RMS": "1",
       "POP": "1 0 -1 16775639 -1 1", "POPSTR": "S1 S2", "GPS": "0 0",
       "CIGM": "0 0 0", "INV0": "0 0:0 0:0 0:0 0:0 0:0 0:0 0"})
check("t13-lvl2", 797, 0,
      {"uc0": 0, "m1": 5, "m2": 6, "m3": 7, "m4": 8,
       "lvl": 2, "w0": 15, "w1": 16, "w2": 17, "w3": 18},
      {"UC0": "-40", "M": "15 16 17 18", "RMS": "1"})
check("t13-neg", 797, 0,
      {"uc0": 1000, "m1": 0xFFCE, "lvl": 0, "w0": 100},
      {"UC0": "850", "M": "100 0 0 0"})

# T14 (798): reset de my_skill + records t14 con byte 3
T14_HEX = [3, 0, 5, 0, 0xAA, 0xBB, 9, 0, 0, 0,
           2, 0, 5, 0, 0, 0, 0, 0, 0, 0] + [0] * 0x30
check("t14", 798, 0,
      {"uc4": 5, "mys": [1, 2, 255], "t14": T14_HEX},
      {"R": "1",
       "UC4": "7",
       "SK": " ".join(str(k) for k in range(0x62)),
       "T14": " ".join(str(v) for v in (
           [0, 0, 255, 255, 0xAA, 0xBB, 0, 0, 0, 0] +
           [2, 0, 5, 0, 0, 0, 0, 0, 0, 0] + [0] * 0x3C)),
       "RMS": "1", "POP": "1 0 -1 16775639 -1 1", "POPSTR": "S1 S2"})

# T15 (793): contador 0x123b48 += 0x10
check("t15", 793, 0, {"t15v": 240},
      {"R": "1", "T15": "0", "POP": "1 0 -1 16775639 -1 1",
       "POPSTR": "S1 S2", "RMS": "0"})
# T20 (794): stash 0x11ebc2 += 0x10
check("t20", 794, 0, {"t20v": 8},
      {"R": "1", "T20": "24", "POP": "1 0 -1 16775639 -1 1",
       "POPSTR": "S1 S2"})

# T18 (799): cerrar menu, escribe SORT, NO remueve
check("t18", 799, 2, {"patch": (0, 2, 799, 3)},
      {"R": "1", "T6B": "0", "SORT": "2", "GPS": "1 4", "CIGM": "1 22 1",
       "RMS": "0", "POP": "0 0 0 0 0 0",
       "INV0": "0 0:0 0:0 799:3 0:0 0:0 0:0 0"})
# T18 con slot<0 (tipo 0 -> via sort index con flag 1)
check("t18-sort", 799, -1,
      {"sortidx": 1, "sf": 1, "stab": {1: 6}},
      {"R": "1", "SORT": "6"})

# default: tipos 7-12/16/17/19 y > 0x14
check("def-12", 786, 0, {},
      {"R": "1", "POP": "0 0 0 0 0 0", "RMS": "0", "T6B": "0",
       "GPS": "0 0", "CIGM": "0 0 0", "U1C": "0", "U24": "0",
       "UC0": "0", "UC4": "0", "T15": "0", "T20": "0",
       "INV0": "0 0:0 0:0 0:0 0:0 0:0 0:0 0"})
check("def-19", 800, 0, {}, {"R": "1", "POP": "0 0 0 0 0 0"})
check("def-19b", 804, 3, {}, {"R": "1", "POP": "0 0 0 0 0 0"})

# slot < 0, tipo 0: question_get_sort_index con flag 0
check("sort0", 768, -1, {"sortidx": 3, "seed": (0, 20, 4, 4, 2, 768)},
      {"R": "1", "INV0": "4 768:2 768:2 768:2 768:1 0:0 0:0 0"})
# slot < 0, tipo 0, flag 1: pasa por question_sort_tab
check("sort1", 768, -1,
      {"sortidx": 2, "sf": 1, "stab": {2: 4},
       "seed": (0, 20, 5, 5, 2, 768)},
      {"R": "1", "INV0": "5 768:2 768:2 768:2 768:2 768:1 0:0 0"})
# slot < 0 con use-item tipo 2 (771): getItemInvenType(771) = 0 (main,
# INVEN_CAT_TAB sobre ITEM_DATA type 0x1a) -> va por sort index, NO por
# pocket; la rama pocket (0x10ea50) no es alcanzable con los items de la
# tabla real (todos inven type 0) y queda cubierta por trazado.
check("sort-771", 771, -1, {"sortidx": 5, "patch": (0, 5, 771, 2)},
      {"R": "1", "INV0": "0 0:0 0:0 0:0 0:0 0:0 771:1 0"})

# --------------------------------------------------------------- resumen
print(f"checks: {checks}, fallos: {len(FAILS)}")
for f in FAILS:
    print("FAIL", f)
sys.exit(1 if FAILS else 0)
