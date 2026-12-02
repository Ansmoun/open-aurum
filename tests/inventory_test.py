#!/usr/bin/env python3
"""Golden de inventory.c (getItemInvenType/searchItemFromInven/
getItemTotalCount/getItemTotalNum/checkFullInven). El espejo python se
calcula desde el ELF (ITEM_DATA @0xeeaf0, INVEN_CAT_TAB @0x779e8).
Compila tests/inventory_golden.c + port/src/inventory.c + port/src/item.c.
"""
import os
import struct
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "port", "src")
SO = os.path.join(ROOT, "extracted", "lib", "armeabi", "libGameNDKLIB.so")
BIN = "/tmp/inventory_golden_bin"

sys.path.insert(0, os.path.join(ROOT, "tools"))
from elfread import Elf

elf = Elf()
ITEM_DATA = elf.read(0xEEAF0, 868 * 9)
ITEM_OPTION_DATA = elf.read(0xE7BC2, 22568)
SET_ITEM_DATA = elf.read(0xE7A3E, 116)
INVEN_CAT_TAB = list(elf.read(0x779E8, 11))
WEAPON_TYPE_TAB = list(struct.unpack("17b", elf.read(0x779F3, 17)))

checks = 0


def mirror_type(item_id):
    t = ITEM_DATA[item_id * 9]
    d = (t - 0x12) & 0xFF
    return INVEN_CAT_TAB[d] if d <= 0x0A else 0


def mirror_totals(slots, size, item_id):
    num = 0
    total = 0
    for i in range(size):
        rid = struct.unpack_from("<h", slots, i * 0x6A)[0]
        if rid == struct.unpack("<h", struct.pack("<H", item_id & 0xFFFF))[0]:
            num = (num + 1) & 0xFFFF
            cnt = struct.unpack_from("<H", slots, i * 0x6A + 2)[0]
            total = (total + cnt) & 0xFFFF
    return num, total


def mirror_check_full(item_id, count, maxv, curv, slots):
    b5 = struct.unpack_from("<b", ITEM_DATA, item_id * 9 + 5)[0]
    if b5 == 0:
        if curv != maxv:
            return 2
        num, total = mirror_totals(slots, maxv, item_id)
        libre = 0x32 * num - total
        return 3 if libre < count else 2
    return 3 if curv + count > maxv else 2


def mirror_search(item_id, maxv, slots):
    for i in range(maxv):
        rid = struct.unpack_from("<h", slots, i * 0x6A)[0]
        if rid == struct.unpack("<h", struct.pack("<H", item_id & 0xFFFF))[0]:
            return i
    return -1


def mirror_put(item_id, count, param2, maxv, curv, slots):
    """Espejo de putItemToInven @0x65178 con los desvios documentados
    (fallback fuera de [0,max) -> -1; idx<0 corta el bucle; hooks no-op).
    slots = bytearray mutuable (se actualiza); devuelve (ret, cur_impreso,
    hook): el asm solo escribe *curp en el bloque comun (strb @0x652ee),
    nunca en los retornos parciales 0x65290..a6."""
    if item_id < 0:
        return 1, curv, 0
    cat = mirror_type(item_id)
    cap = maxv
    used = curv
    if mirror_check_full(item_id, count, maxv, curv, slots) != 2:
        return 3, curv, 0
    hook = 1 if item_id == 0x312 else 0
    b5 = struct.unpack_from("<b", ITEM_DATA, item_id * 9 + 5)[0]
    recs = [list(slots[i * 0x6A:(i + 1) * 0x6A]) for i in range(112)]

    def rec_id(k):
        return struct.unpack("<h", bytes(recs[k][0:2]))[0]

    def set_count(k, v):
        recs[k][2] = v & 0xFF
        recs[k][3] = (v >> 8) & 0xFF

    total = count
    if b5 != 0:
        idx = -1
        for k in range(cap):
            if rec_id(k) < 0:
                idx = k
                break
        if idx < 0:
            return 1, curv, hook
        used += 1
        for off, val in item_set_bytes(item_id, param2):
            recs[idx][off] = val
        set_count(idx, count & 0xFFFF)
    else:
        restante = count & 0xFFFF
        while True:
            idx = -1
            for k in range(cap):
                if rec_id(k) == struct.unpack("<h", struct.pack("<H", item_id))[0] \
                        and struct.unpack("<h", bytes(recs[k][2:4]))[0] <= 0x31:
                    idx = k
                    break
            if idx < 0:
                for k in range(cap):
                    if rec_id(k) < 0:
                        idx = k
                        break
            if idx < 0:
                break
            if rec_id(idx) >= 0:
                old = struct.unpack("<H", bytes(recs[idx][2:4]))[0]
                s = (restante + old) & 0xFFFF
                set_count(idx, s)
                if struct.unpack("<h", struct.pack("<H", s))[0] <= 0x31:
                    restante = 0
                    break
                restante = (s - 0x32) & 0xFFFF
                set_count(idx, 0x32)
            else:
                for off, val in item_set_bytes(item_id, param2):
                    recs[idx][off] = val
                if restante > 0x31:
                    restante = (restante - 0x32) & 0xFFFF
                    set_count(idx, 0x32)
                else:
                    set_count(idx, restante)
                    restante = 0
                used += 1
            if struct.unpack("<h", struct.pack("<H", restante))[0] <= 0:
                break
        if struct.unpack("<h", struct.pack("<H", restante))[0] > 0:
            return 1, curv, hook
        total = 0
        for k in range(used):
            if rec_id(k) == struct.unpack("<h", struct.pack("<H", item_id))[0]:
                total = (total + struct.unpack("<H", bytes(recs[k][2:4]))[0]) & 0xFFFF
    for k in range(112):
        slots[k * 0x6A:(k + 1) * 0x6A] = bytes(recs[k])
    return 0, used, hook


def item_set_bytes(item_id, param2):
    """Espejo de item_set sobre un record 0x6a (solo los campos que el
    golden imprime: id y count). Rama weapon (getWeaponItemType != -1):
    el asm retorna sin tocar el record, aqui no escribe nada."""
    if item_id >= 0:
        t = ITEM_DATA[item_id * 9]
        if t <= 0x10 and WEAPON_TYPE_TAB[t] != -1:
            return []
    return [(0, item_id & 0xFF), (1, (item_id >> 8) & 0xFF),
            (2, 1 & 0xFF), (3, 0)]


def s8(v):
    return struct.unpack("<b", struct.pack("B", v & 0xFF))[0]


def s16(v):
    return struct.unpack("<h", struct.pack("<H", v & 0xFFFF))[0]


def mirror_equip_type(item_id):
    return s8(struct.unpack_from("<B", ITEM_DATA, item_id * 9)[0])


def mirror_equip_group(rh_id, lh_id, group):
    """Espejo de checkEquipGroupTypeItem @0x5d0c0: rh ([3].id) primero
    (match -> 1), luego lh ([4].id, leido u16 y recasteados a s16).
    Igualdad final = secuencia subs/rsbs/adcs del asm."""
    if rh_id >= 0 and mirror_equip_type(rh_id) == group:
        return 1
    lh = s16(lh_id)
    if lh < 0:
        return 0
    return 1 if mirror_equip_type(lh) == group else 0


def mirror_equip_single(item_id, group):
    if item_id < 0:
        return 0
    return 1 if mirror_equip_type(item_id) == group else 0


def mirror_block_socket(item_id, plus):
    """Espejo de checkBlockSocketItem @0x642d0."""
    if item_id == "null":
        return 0
    t = ITEM_DATA[item_id * 9]
    if not t <= 0x10:
        return 0
    limit = struct.unpack_from("<h", ITEM_OPTION_DATA, item_id * 0x1A + 0x18)[0]
    return 1 if s8(plus) < limit else 0


def mirror_empty_socket(item_id, plus, sockets):
    """Espejo de checkEmptySocketItem @0x64320."""
    if item_id == "null":
        return 0
    if item_id < 0:
        return 0
    t = ITEM_DATA[item_id * 9]
    if not t <= 0x10:
        return 0
    count = s8(plus)
    for i in range(count):
        if s16(sockets[i]) < 0:
            return 1
    return 0


def mirror_full_stash(item_id, count, maxv, curv, per):
    """Espejo de checkFullStashInven @0x65644. El total de stash que el
    asm calcula (getItemTotalCount @0x65690) se descarta en 0x6569c;
    per = itemMaxNum en ambos caminos del search."""
    b5 = struct.unpack_from("<b", ITEM_DATA, item_id * 9 + 5)[0]
    a = s8(curv)
    b = s8(maxv)
    if b5 == 0:
        q = int(count / per)
        rem = count - q * per
        nq = q & 0xFF
        if rem & 0xFF != 0:
            nq = (nq + 1) & 0xFF
        total = a + s8(nq)
        return 3 if total > b else 2
    c = 1 if (a & 0xFFFFFFFF) >= (b & 0xFFFFFFFF) else 0
    return (a >> 31) + ((b & 0xFFFFFFFF) >> 31) + c + 2


def mirror_find_empty_arr(arr, maxv):
    for i in range(maxv):
        if struct.unpack_from("<h", arr, i * 0x6A)[0] < 0:
            return i
    return -1


def mirror_find_stack_or_empty_arr(arr, maxv, item_id):
    target = struct.unpack("<h", struct.pack("<H", item_id & 0xFFFF))[0]
    for i in range(maxv):
        rid = struct.unpack_from("<h", arr, i * 0x6A)[0]
        if rid == target:
            cnt = struct.unpack_from("<H", arr, i * 0x6A + 2)[0]
            if struct.unpack("<h", struct.pack("<H", cnt))[0] <= 0x31:
                return i
    return mirror_find_empty_arr(arr, maxv)


def mirror_tostash(src, idx, stash, smax, scur, per):
    """Espejo de moveItemInvenToStash @0x65750. src = bytearray del array
    de categoria (no se modifica), stash = bytearray 64*0x6A (mutado).
    Devuelve (ret, scur). Desvios: escrituras OOB del asm (fn_65144 -1,
    fn_627ae -1 con escritura, idx+k >= 64) se omiten aqui igual que en
    el port; cur++ se mantiene en el caso idx+k >= 64."""
    rec = src[idx * 0x6A:(idx + 1) * 0x6A]
    item_id = struct.unpack_from("<h", rec, 0)[0]
    count = struct.unpack_from("<h", rec, 2)[0]
    if item_id < 0:
        return 1, scur
    if mirror_full_stash(item_id, count, smax, scur, per) != 2:
        return 0, scur
    b5 = struct.unpack_from("<b", ITEM_DATA, item_id * 9 + 5)[0]

    def sid(k):
        return struct.unpack_from("<h", stash, k * 0x6A)[0]

    def set_rec(k, plus):
        for off, val in item_set_bytes(item_id, plus):
            stash[k * 0x6A + off] = val & 0xFF

    def set_cnt(k, v):
        struct.pack_into("<H", stash, k * 0x6A + 2, v & 0xFFFF)

    if b5 == 0:
        found = next((k for k in range(smax) if sid(k) == item_id), None)
        if found is None:
            per_s = s16(per)
            q = s8(int(count / per_s))
            if q > 0:
                idx_e = mirror_find_empty_arr(stash, smax)
                if idx_e < 0:
                    return 0, scur
                for k in range(q):
                    pos = idx_e + k
                    if pos < 64:
                        set_rec(pos, s8(rec[0x12]))
                        set_cnt(pos, per & 0xFFFF)
                    scur = (scur + 1) & 0xFF
            rem = (count % per_s) & 0xFFFF
            if s16(rem) > 0:
                idx_e = mirror_find_empty_arr(stash, smax)
                if idx_e < 0:
                    return 0, scur
                set_rec(idx_e, s8(rec[0x12]))
                set_cnt(idx_e, rem)
                scur = (scur + 1) & 0xFF
            return 1, scur
        done = 0
        while s16(done) < count:
            slot = mirror_find_stack_or_empty_arr(stash, smax, item_id)
            if slot >= 0:
                if sid(slot) >= 0:
                    cnt = (struct.unpack_from("<H", stash,
                                              slot * 0x6A + 2)[0] + 1) & 0xFFFF
                    set_cnt(slot, cnt)
                else:
                    idx_e = mirror_find_empty_arr(stash, smax)
                    if idx_e >= 0:
                        set_rec(idx_e, s8(rec[0x12]))
                        scur = (scur + 1) & 0xFF
            done += 1
        return 1, scur
    idx_e = mirror_find_empty_arr(stash, smax)
    if idx_e < 0:
        return 0, scur
    set_rec(idx_e, s8(rec[0x12]))
    stash[idx_e * 0x6A:(idx_e + 1) * 0x6A] = rec
    return 1, (scur + 1) & 0xFF


def mirror_fromstash(idx, stash, cat_arr, cat_max, cat_cur):
    """Espejo de moveItemStashToInven @0x6537c. cat_arr = bytearray del
    array de su categoria (mutado); devuelve (ret, cat_cur)."""
    if idx < 0:
        return 0, cat_cur
    rec = stash[idx * 0x6A:(idx + 1) * 0x6A]
    item_id = struct.unpack_from("<h", rec, 0)[0]
    count = struct.unpack_from("<h", rec, 2)[0]
    if item_id < 0:
        return 0, cat_cur
    cat = mirror_type(item_id)
    if cat not in (0, 1, 2):
        return 0, cat_cur
    if mirror_check_full(item_id, count, cat_max, cat_cur, cat_arr) != 2:
        return 0, cat_cur
    b5 = struct.unpack_from("<b", ITEM_DATA, item_id * 9 + 5)[0]
    if b5 == 0:
        ret, cur_final, hook = mirror_put(item_id, count, 0,
                                          cat_max, cat_cur, cat_arr)
        return (1 if ret == 0 else 0), cur_final
    idx_e = mirror_find_empty_arr(cat_arr, cat_max)
    if idx_e < 0:
        return 0, cat_cur
    for off, val in item_set_bytes(item_id, s8(rec[0x12])):
        cat_arr[idx_e * 0x6A + off] = val & 0xFF
    cat_arr[idx_e * 0x6A:(idx_e + 1) * 0x6A] = rec
    return 1, (cat_cur + 1) & 0xFF


def mirror_set_item_type_id(item_id):
    """Espejo de getSetItemTypeId @0x639f0. id < 0: el asm lee bytes
    previos a ITEM_DATA (todos != 3 en el ELF) -> -1, igual que el port
    (DESVIO documentado en inventory.h; solo id=-364/-452 leerian 3)."""
    if item_id < 0:
        return -1
    if s8(ITEM_DATA[item_id * 9 + 1]) != 3:
        return -1
    cnt = 0
    for i in range(29):
        base, ln = struct.unpack_from("<2h", SET_ITEM_DATA, i * 4)
        if base <= item_id < base + ln:
            return s8(cnt)
        cnt = (cnt + 1) & 0xFF
    return 0


def mirror_equip_set_count(set_type, slots):
    """Espejo de equipSetItemTypeCount @0x65d30. slots = 8 pares
    (id, f12)."""
    cnt = 0
    for rid, f12 in slots:
        if s8(f12) == 3 and \
                mirror_set_item_type_id(s16(rid)) == set_type:
            cnt = (cnt + 1) & 0xFF
    lh = s16(slots[4][0])
    rh = s16(slots[3][0])
    if lh == rh and \
            mirror_set_item_type_id(lh) == set_type and \
            mirror_set_item_type_id(lh) == set_type and \
            s8(slots[3][1]) == 3:
        cnt = (cnt - 1) & 0xFF
    return s8(cnt)


def mirror_equip_limit_value(item_id, lvl):
    """Espejo de equiplimitvalue @0x66afc."""
    if lvl < 0:
        return 0
    if lvl <= 0x63:
        return s16(struct.unpack_from("<H", ITEM_OPTION_DATA,
                                      item_id * 0x1A + 2)[0])
    typ = s8(ITEM_DATA[item_id * 9])
    q = ((lvl - 1) << 2) // 3
    if typ != 9:
        return s16(q + 0xA)
    return s16((q + 0xA) // 3 + 1)


def make_rng(seed):
    """Stub determinista de getRandom (mismo que tests/inventory_golden.c);
    el estado encadena entre llamadas como el stub C."""
    st = [seed]

    def rng(n):
        st[0] = (st[0] * 2654435761 + 12345) & 0xFFFFFFFF
        v = st[0] & 0x7FFFFFFF
        return v % n if n > 0 else 0

    return rng


def mirror_test_rng(seed, n):
    """1 llamada del stub determinista."""
    return make_rng(seed)(n)


def mirror_check_equip(t):
    """checkEquipItem @0x63b3c: (u8)t <= 0x10 (lsls/lsrs #0x18)."""
    return (t & 0xFF) <= 0x10


def mirror_equip_group_item_id(group, param2, seed):
    """Espejo de getEquipGroupItemId @0x64cec."""
    count = 0
    for idx in range(868):
        rec = ITEM_DATA[idx * 9:(idx + 1) * 9]
        if not mirror_check_equip(rec[0]):
            continue
        if s8(rec[1]) == group and s8(rec[2]) == param2:
            count = (count + 1) & 0xFFFF
    if count == 0:
        return -1
    target = mirror_test_rng(seed, s16(count)) + 1
    count2 = 0
    for idx in range(868):
        rec = ITEM_DATA[idx * 9:(idx + 1) * 9]
        p = mirror_check_equip(rec[0])
        if p and group >= 0:
            p = s8(rec[1]) == group
        if p:
            if s8(rec[2]) == param2:
                count2 = (count2 + 1) & 0xFFFF
            if s16(count2) == target:
                return s16(idx)
    return -1


ITEM_DATA_PRE = elf.read(0xEEAD0, 32)
EQUIP_POS_TAB = list(struct.unpack("17b", elf.read(0x77A0E, 17)))


def mirror_equip_item_pos(item_id):
    """Espejo de getEquipItemPosFromInvenItem @0x639c4."""
    if item_id < 0:
        if item_id < -3:
            return -1
        typ = ITEM_DATA_PRE[32 + item_id * 9]
    else:
        typ = ITEM_DATA[item_id * 9]
    if typ <= 0x10:
        return s8(EQUIP_POS_TAB[typ])
    return -1


def _tdiv(a, b):
    """Division con trunc toward zero (idivmod ARM / C)."""
    q = abs(a) // abs(b)
    return q if (a < 0) == (b < 0) else -q


def mirror_equip_item_with_enemy_level(level, param, seed):
    """Espejo de getEquipItemWithEnemyLevel @0x64a34."""
    rng = make_rng(seed)
    q = _tdiv(level, 10)
    r4 = level & 0xFFFF
    if q == 0:
        lo = (r4 - 2) & 0xFFFF
        r4 = r4 + 3
    elif q == 1:
        lo = (r4 - 2) & 0xFFFF
        r4 = r4 + 4
    else:
        q2 = _tdiv(level, -40)
        lo = (((r4 - 1) & 0xFFFF) + (q2 & 0xFFFFFFFF)) & 0xFFFF
        r4 = r4 + 1 + (level >> 3)
    hi = r4 & 0xFFFF
    if ((level & 0xFFFF) - 100) & 0xFFFF <= 9:
        hi = ((level & 0xFFFF) + 1 + (level >> 3)) & 0xFFFF
        lo = level & 0xFFFFFFFF
    else:
        if s16(lo & 0xFFFF) > 99:
            lo = (lo - 100) & 0xFFFF
        if s16(hi) > 99:
            hi = (hi - 100) & 0xFFFF
    lo = (lo & 0xFFFF) if s16(lo & 0xFFFF) >= 0 else 0
    if s16(lo) > s16(hi):
        r7, upper = 1, 100
    else:
        r7, upper = lo, hi
    if param == 3:
        lv = level & 0xFFFF
        lo = (lv - 0x16) & 0xFFFF
        upper = (lv + 0xD) & 0xFFFF
        if s16(lo) <= 0:
            r6, r7, lo = upper, 1, 1
        elif s16(upper) <= 100:
            r7 = (lv - 0x7A) & 0xFFFF
            r6 = (lv - 0x57) & 0xFFFF
        else:
            t = s16(lo)
            tu = t & 0xFFFFFFFF
            bits = (tu >> 31) + (1 if 100 >= tu else 0)
            if bits & 0xFF == 0:
                r7 = (lv - 0x7A) & 0xFFFF
                r6 = (lv - 0x57) & 0xFFFF
            else:
                r6 = (lv - 0x57) & 0xFFFF
                r7, upper = 1, 100
    else:
        r6 = level & 0xFFFF
    group = 0 if ((param - 1) & 0xFF) <= 1 else param
    rnd = rng(100)
    flag = (((rnd & 0xFFFFFFFF) >> 31) + (1 if 39 >= (rnd & 0xFFFFFFFF) else 0)) & 0xFF

    def weapon_type(i):
        if i < 0:
            return -1
        t = ITEM_DATA[i * 9]
        return WEAPON_TYPE_TAB[t] if t <= 0x10 else -1

    matches = 0
    for idx in range(868):
        rec = ITEM_DATA[idx * 9:(idx + 1) * 9]
        if not mirror_check_equip(rec[0]):
            continue
        if s8(rec[1]) != s8(group & 0xFF):
            continue
        if s8(rec[2]) == -1:
            continue
        if weapon_type(s16(idx)) != s8(flag):
            continue
        opt0 = s16(struct.unpack_from("<H", ITEM_OPTION_DATA, idx * 0x1A)[0])
        if s16(lo) <= opt0 <= s16(upper):
            matches = (matches + 1) & 0xFFFF
        elif s16(r7) <= opt0 <= s16(r6):
            matches = (matches + 1) & 0xFFFF
    if matches == 0:
        return -1
    target = rng(s16(matches)) + 1
    count2 = 0
    for idx in range(868):
        rec = ITEM_DATA[idx * 9:(idx + 1) * 9]
        if not mirror_check_equip(rec[0]):
            continue
        if s8(rec[1]) != group:
            continue
        if s8(rec[2]) == -1:
            continue
        if weapon_type(s16(idx)) != s8(flag):
            continue
        opt0 = s16(struct.unpack_from("<H", ITEM_OPTION_DATA, idx * 0x1A)[0])
        ok = s16(lo) <= opt0 <= s16(upper) or s16(r7) <= opt0 <= s16(r6)
        if ok:
            count2 = (count2 + 1) & 0xFFFF
        if s16(count2) == target:
            return s16(idx)
    return -1


def mirror_ct(modo, item_id, counter, recs):
    """Espejo de checkInvenItemUse @0x4f224 /
    setInvenSameGroupTypeCooltime @0x4f294. recs = lista de
    (cat, itemid, c6, c8). Devuelve (ret, counter, arr) con arr = 10
    records de 10 bytes."""
    arr = [[0] * 10 for _ in range(10)]
    for i, (cat, rid, c6, c8) in enumerate(recs):
        arr[i] = [cat & 0xFF, 0, rid & 0xFF, (rid >> 8) & 0xFF, 0, 0,
                  c6 & 0xFF, (c6 >> 8) & 0xFF, c8 & 0xFF, (c8 >> 8) & 0xFF]

    def tbyte(x):
        if x >= 0:
            return ITEM_DATA[x * 9]
        if x < -3:
            return 0xFF
        return ITEM_DATA_PRE[32 + x * 9]

    def rid_of(k):
        return s16(arr[k][2] | (arr[k][3] << 8))

    def c6_of(k):
        return s16(arr[k][6] | (arr[k][7] << 8))

    if modo == "use":
        for k in range(10):
            if s8(arr[k][0]) == 3:
                continue
            if s8(tbyte(item_id)) != s8(tbyte(rid_of(k))):
                continue
            if c6_of(k) > 0:
                return 0, counter, arr
        if s8(tbyte(item_id)) != 0x1A:
            return 1, counter, arr
        return (1 if (counter | (counter - 1)) < 0 else 0), counter, arr
    found = False
    for k in range(10):
        if s8(arr[k][0]) == 3:
            continue
        if s8(tbyte(item_id)) != s8(tbyte(rid_of(k))):
            continue
        if c6_of(k) > 0:
            continue
        arr[k][6] = 0x3C
        arr[k][7] = 0
        arr[k][8] = 0x3C
        arr[k][9] = 0
        found = True
    if found:
        return 0, counter, arr
    if s8(tbyte(item_id)) != 0x1A:
        return 0, counter, arr
    if counter != 0:
        return 0, counter, arr
    return 0, 0x3C, arr


def run(*args):
    r = subprocess.run([BIN] + [str(a) for a in args],
                       capture_output=True, text=True)
    assert r.returncode == 0, (args, r.stderr)
    return r.stdout.strip()


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "inventory_golden.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "rng.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    tipos = {}
    for i in range(868):
        tipos.setdefault(ITEM_DATA[i * 9], i)

    for i in range(868):
        got = int(run("type", i))
        want = mirror_type(i)
        assert got == want, ("type", i, got, want)
        checks += 1

    b5 = lambda i: struct.unpack_from("<b", ITEM_DATA, i * 9 + 5)[0]
    stackable = next(i for i in range(868) if b5(i) == 0 and mirror_type(i) == 0)
    nostack = next(i for i in range(868) if b5(i) != 0 and mirror_type(i) == 0)
    card_id = next(i for i in range(868) if mirror_type(i) == 2)
    stuff_id = next(i for i in range(868) if mirror_type(i) == 1)

    for cat, sid in ((0, stackable), (1, stuff_id), (2, card_id)):
        for scenario in (
            (5, 5, 5, 10, sid, 150),
            (5, 5, 5, 10, sid, 151),
            (5, 5, 0, 0, sid, 1),
            (10, 3, 0, 0, sid, 1),
        ):
            maxv, curv, nfilled, countper, item_id, count = scenario
            slots = bytearray(112 * 0x6A)
            for k in range(nfilled):
                struct.pack_into("<hh", slots, k * 0x6A, item_id, countper)
            want = mirror_check_full(item_id, count, maxv, curv, slots)
            got = int(run("check", cat, maxv, curv, nfilled, countper, item_id, count))
            assert got == want, ("check", scenario, got, want)
            checks += 1

    slots = bytearray(112 * 0x6A)
    want = mirror_check_full(stackable, 1, 112, 5, slots)
    got = int(run("check", 0, 112, 5, 0, 0, stackable, 1))
    assert got == want == 2, ("check 112", got, want)
    checks += 1

    for cat, item_id in ((0, stackable), (0, nostack), (1, stuff_id), (2, card_id)):
        want = mirror_search(item_id, 5, bytes(bytearray(112 * 0x6A)))
        got = int(run("search", cat, 5, 5, 0, 0, item_id))
        assert got == want, ("search vacio", cat, item_id, got, want)
        checks += 1

        slots = bytearray(112 * 0x6A)
        for k in range(3):
            struct.pack_into("<hh", slots, k * 0x6A, item_id, 10)
        want = mirror_search(item_id, 5, slots)
        got = int(run("search", cat, 5, 5, 3, 10, item_id))
        assert got == want, ("search lleno", cat, item_id, got, want)
        checks += 1

        num, total = mirror_totals(slots, 5, item_id)
        got_num, got_cnt = map(int, run("totals", cat, 5, 5, 3, 10, item_id).split())
        assert (got_num, got_cnt) == (num, total), ("totals", cat, item_id)
        checks += 2

    # putItemToInven: escenarios con caminos definidos (sin depender de la
    # region OOB del fallback del asm)
    put_cases = [
        # (max, cur, nA, countA, nB, countB, nEmpty, id, count, param2)
        (5, 5, 3, 40, 2, 10, 0, stackable, 60, 7),      # parcial, sin vacios
        (5, 5, 5, 10, 0, 0, 0, stackable, 100, 7),      # merge exacto
        (5, 5, 5, 10, 0, 0, 0, stackable, 250, 7),      # merge + falta
        (10, 7, 5, 10, 0, 0, 5, stackable, 45, 7),      # merge + vacio
        (10, 7, 5, 10, 0, 0, 5, stackable, 400, 7),     # multi-vacio, parcial
        (10, 3, 3, 1, 0, 0, 7, nostack, 5, 9),          # no apilable a vacio
        (10, 3, 3, 1, 0, 0, 7, nostack, 0, 9),          # count 0
        (3, 3, 3, 1, 0, 0, 0, nostack, 5, 9),           # sin vacio -> 1
        (5, 5, 3, 40, 2, 10, 0, nostack, 60, 9),        # checkFull 3 -> 3
        (10, 3, 3, 1, 0, 0, 7, 786, 2, 9),              # item 0x312: hook byte
        (5, 5, 0, 0, 0, 0, 0, -1, 1, 0),                # id<0 -> 1
    ]
    for case in put_cases:
        maxv, curv, nA, cA, nB, cB, nE, item_id, count, param2 = case
        slots = bytearray(112 * 0x6A)
        for k in range(nA):
            struct.pack_into("<hh", slots, k * 0x6A, item_id, cA)
        for k in range(nB):
            struct.pack_into("<hh", slots, (nA + k) * 0x6A, item_id + 1, cB)
        for k in range(nE):
            struct.pack_into("<hh", slots, (nA + nB + k) * 0x6A, -1, 0)
        cat = mirror_type(item_id) if item_id >= 0 else 0
        ret, cur_final, hook = mirror_put(item_id, count, param2,
                                          maxv, curv, slots)
        want = [str(ret), str(cur_final)]
        for k in range(maxv):
            rid = struct.unpack_from("<h", slots, k * 0x6A)[0]
            c = struct.unpack_from("<H", slots, k * 0x6A + 2)[0]
            want.append("%d:%d" % (rid, c))
        want.append(str(hook))
        got = run("put", cat, maxv, curv, nA, cA, nB, cB, nE, item_id,
                  count, param2).split()
        assert got == want, ("put", case, got, want)
        checks += 1

    # checkEquipGroupTypeItem / Righthand / Lefthand (@0x5d0c0/@0x5d114/
    # @0x5d144): slots [3] (mano derecha, +0x13e) y [4] (izquierda, +0x1a8)
    # de equipItemInven @0x11e872.
    eq_by_type = {}
    for i in range(868):
        t = ITEM_DATA[i * 9]
        if t <= 0x10:
            eq_by_type.setdefault(t, i)
    grp_a = next(t for t in sorted(eq_by_type) if t >= 1)
    grp_b = next(t for t in sorted(eq_by_type) if t > grp_a)
    id_a = eq_by_type[grp_a]
    id_b = eq_by_type[grp_b]
    for rh_id, lh_id, group in (
        (id_a, -1, grp_a),
        (-1, id_a, grp_a),
        (-1, -1, grp_a),
        (id_b, id_b, grp_a),
        (id_b, id_a, grp_a),
        (id_a, id_b, grp_a),
        (id_a, id_a, grp_b),
        (-1, -2, grp_a),
    ):
        want = mirror_equip_group(rh_id, lh_id, group)
        got = int(run("eqgroup", rh_id, lh_id, group))
        assert got == want, ("eqgroup", rh_id, lh_id, group, got, want)
        checks += 1
    for item_id, group in ((id_a, grp_a), (id_b, grp_a), (-1, grp_a)):
        want = mirror_equip_single(item_id, group)
        got = int(run("eqrh", item_id, group))
        assert got == want, ("eqrh", item_id, group, got, want)
        checks += 1
        got = int(run("eqlh", item_id, group))
        assert got == want, ("eqlh", item_id, group, got, want)
        checks += 1

    # checkBlockSocketItem @0x642d0: plus (s8 @+4) vs limite s16 de
    # ITEM_OPTION_DATA[id*0x1a + 0x18]; no equipable -> 0; NULL -> 0.
    eq_blk = next(i for i in range(868) if ITEM_DATA[i * 9] <= 0x10 and
                  struct.unpack_from("<h", ITEM_OPTION_DATA,
                                     i * 0x1A + 0x18)[0] >= 3)
    blk_limit = struct.unpack_from("<h", ITEM_OPTION_DATA,
                                   eq_blk * 0x1A + 0x18)[0]
    non_eq = next(i for i in range(868) if ITEM_DATA[i * 9] > 0x10)
    for item_id, plus in ((eq_blk, blk_limit - 1), (eq_blk, blk_limit),
                          (eq_blk, blk_limit + 5), (eq_blk, 0),
                          (non_eq, 3), ("null", 0)):
        want = mirror_block_socket(item_id, plus)
        got = int(run("blksock", item_id, plus))
        assert got == want, ("blksock", item_id, plus, got, want)
        checks += 1

    # checkEmptySocketItem @0x64320: sockets s16 en +6/+8/+0xa; alguno
    # negativo -> 1; id<0, no equipable, count 0 o NULL -> 0.
    esock_cases = [
        (eq_blk, 1, [-1, 0, 0], 1),
        (eq_blk, 3, [1, 2, 3], 0),
        (eq_blk, 3, [1, -1, 5], 1),
        (eq_blk, 0, [-1, -1, -1], 0),
        (eq_blk, 3, [-1, -1, -1], 1),
        (-5, 1, [-1, 0, 0], 0),
        (non_eq, 1, [-1, 0, 0], 0),
        ("null", 0, [0, 0, 0], 0),
    ]
    for item_id, plus, sockets, want in esock_cases:
        got = int(run("emptysock", item_id, plus, *sockets))
        assert got == want, ("emptysock", item_id, plus, sockets, got, want)
        checks += 1

    # checkFullStashInven @0x65644: apilable (b5==0) con/sin el id en el
    # inventario principal (el total de stash se descarta; per = 50);
    # no apilable (b5!=0): cur>=max -> 3.
    stash_cases = [
        (16, 0, 50, 1, 0, stackable, 100, 2),
        (16, 0, 50, 1, 0, stackable, 101, 2),
        (16, 0, 50, 1, 0, stackable, 50, 2),
        (16, 15, 50, 1, 0, stackable, 100, 3),
        (16, 14, 50, 1, 0, stackable, 101, 3),
        (16, 14, 50, 1, 0, stackable, 100, 2),
        (16, 0, 50, 0, 0, stackable, 100, 2),
        (16, 15, 50, 0, 0, stackable, 101, 3),
        (16, 16, 50, 0, 0, nostack, 1, 3),
        (16, 15, 50, 0, 0, nostack, 1, 2),
        (16, 15, 50, 1, 0, nostack, 1, 2),
    ]
    for case in stash_cases:
        maxv, curv, per, nmain, nstash, item_id, count, want = case
        got = int(run("stash", maxv, curv, per, nmain, nstash, item_id, count))
        assert got == want, ("stash", case, got, want)
        checks += 1

    # searchItemFromStash @0x65708 / removeStashItem @0x627d8 /
    # moveItemInvenToStash @0x65750 / moveItemStashToInven @0x6537c.
    # ids de prueba sin rama weapon (setItem no tocaria el record).
    def is_weapon(i):
        t = ITEM_DATA[i * 9]
        return t <= 0x10 and WEAPON_TYPE_TAB[t] != -1

    sid = next(i for i in range(868) if b5(i) == 0 and
               mirror_type(i) == 0 and not is_weapon(i))
    nid = next(i for i in range(868) if b5(i) != 0 and
               mirror_type(i) == 0 and not is_weapon(i))
    sid2 = next(i for i in range(868) if b5(i) == 0 and
                mirror_type(i) == 0 and not is_weapon(i) and i != sid)

    for nfilled, idfilled, want in ((2, sid, 0), (0, sid, -1),
                                    (16, sid, 0), (2, sid2, -1)):
        got = int(run("sstash", nfilled, idfilled, sid))
        assert got == want, ("sstash", nfilled, idfilled, got, want)
        checks += 1

    # removeStashItem: desplaza y deja el ultimo con id -1; cur-- solo
    # si cur > 0.
    for cur, nid2, idx in ((3, 1, 0), (3, 1, 2), (0, 0, 0), (16, 8, 7)):
        got = run("rstash", cur, nid2, sid, idx).split()
        stash = bytearray(b"\xff" * (64 * 0x6A))
        for k in range(cur):
            struct.pack_into("<hh", stash, k * 0x6A, sid, 1)
        for k in range(nid2, cur):
            struct.pack_into("<hh", stash, k * 0x6A, sid + 1, 1)
        scur = cur
        if idx + 0 < scur - 1:
            moved = bytes(stash[(idx + 1) * 0x6A:cur * 0x6A])
            stash[idx * 0x6A:idx * 0x6A + len(moved)] = moved
        newcur = scur - 1 if scur > 0 else scur
        if scur > 0:
            struct.pack_into("<h", stash, (scur - 1) * 0x6A, -1)
        want = [str(newcur)]
        for k in range(cur):
            rid = struct.unpack_from("<h", stash, k * 0x6A)[0]
            c = struct.unpack_from("<H", stash, k * 0x6A + 2)[0]
            want.append("%d:%d" % (rid, c))
        want.extend(["|", str(newcur)])
        assert got == want, ("rstash", cur, nid2, idx, got, want)
        checks += 1

    # tostash: array fuente con nA slots (id, countA), mover idx.
    # (item, nA, countA, idx, nstash, seed_id, scount0, modo)
    tostash_cases = [
        (sid, 1, 100, 0, 0, 0, 0, "tostash"),    # sin pila: 2 slots de 50
        (sid, 1, 101, 0, 0, 0, 0, "tostash"),    # 2 de 50 + parcial 1
        (sid, 1, 30, 0, 0, 0, 0, "tostash"),     # q=0: solo parcial 30
        (sid, 1, 0, 0, 0, 0, 0, "tostash"),      # count 0: no-op ret 1
        (sid, 1, 100, 2, 0, 0, 0, "tostash"),    # idx vacio (id -1): ret 1
        (sid, 1, 120, 0, 1, sid, 10, "tostash2"),   # merge 1 a 1
        (sid, 1, 75, 0, 1, sid, 45, "tostash2"),    # llena y abre segunda
        (sid, 1, 50, 0, 16, sid + 1, 1, "tostash"), # llena sin pila: 0
        (sid, 1, 0, 0, 16, sid + 1, 1, "tostash"),  # llena, count 0: 1
        (nid, 1, 3, 0, 0, 0, 0, "tostash"),      # no apilable: copia
        (nid, 1, 3, 0, 16, sid + 1, 1, "tostash"),  # llena: checkFull 3
    ]
    for item_id, nA, countA, idx, nstash, seed_id, scount0, modo in \
            tostash_cases:
        if nstash:
            seed_id = item_id + 1 if modo == "tostash" else item_id
        cat = mirror_type(item_id)
        src = bytearray(b"\xff" * (112 * 0x6A))
        for k in range(nA):
            struct.pack_into("<hh", src, k * 0x6A, item_id, countA)
        stash = bytearray(b"\xff" * (64 * 0x6A))
        for k in range(nstash):
            struct.pack_into("<hh", stash, k * 0x6A, seed_id,
                             scount0 if scount0 else 1)
        ret, scur = mirror_tostash(src, idx, stash, 16, nstash, 50)
        want = [str(ret), "|"]
        for k in range(16):
            rid = struct.unpack_from("<h", stash, k * 0x6A)[0]
            c = struct.unpack_from("<H", stash, k * 0x6A + 2)[0]
            want.append("%d:%d" % (rid, c))
        want.append("|")
        want.append(str(scur))
        if modo == "tostash2":
            got = run(modo, cat, nA, countA, idx, item_id, nstash,
                      scount0).split()
        else:
            got = run(modo, cat, nA, countA, idx, item_id, nstash).split()
        assert got == want, ("tostash", item_id, nA, countA, idx, nstash,
                             seed_id, scount0, got, want)
        checks += 1

    # fromstash: stash[idx] = (id, scount) hacia el array de su categoria.
    fromstash_cases = [
        # (id, scount, idx, nmain, mcount, mmax)
        (sid, 120, 0, 0, 0, 10),    # apilable a main vacia: 3 slots
        (sid, 120, 0, 1, 10, 10),   # apilable con merge previo
        (nid, 3, 0, 0, 0, 10),      # no apilable: copia completa
        (nid, 3, 0, 10, 1, 10),     # no apilable, sin hueco: 0
        (sid, 10, 0, 10, 50, 10),   # apilable, libre 0: checkFull 3
        (sid, 10, -1, 0, 0, 10),    # idx negativo: 0
    ]
    for item_id, scount, idx, nmain, mcount, mmax in fromstash_cases:
        cat = mirror_type(item_id)
        if cat != 0:
            continue
        stash = bytearray(b"\xff" * (64 * 0x6A))
        if idx >= 0:
            struct.pack_into("<hh", stash, idx * 0x6A, item_id, scount)
        dst = bytearray(b"\xff" * (112 * 0x6A))
        for k in range(nmain):
            struct.pack_into("<hh", dst, k * 0x6A, item_id, mcount)
        ret, cur_final = mirror_fromstash(idx, stash, dst, mmax, nmain)
        want = [str(ret), "|"]
        for k in range(mmax):
            rid = struct.unpack_from("<h", dst, k * 0x6A)[0]
            c = struct.unpack_from("<H", dst, k * 0x6A + 2)[0]
            want.append("%d:%d" % (rid, c))
        want.append("|")
        want.append(str(cur_final))
        got = run("fromstash", cat, item_id, scount, idx, nmain, mcount,
                  mmax).split()
        assert got == want, ("fromstash", item_id, scount, idx, nmain,
                             mcount, mmax, got, want)
        checks += 1

    # settype: getSetItemTypeId @0x639f0 para todos los ids + negativos.
    for item_id in list(range(868)) + [-1, -2, -100]:
        got = int(run("settype", item_id))
        want = mirror_set_item_type_id(item_id)
        assert got == want, ("settype", item_id, got, want)
        checks += 1

    # setcount: equipSetItemTypeCount @0x65d30 (8 pares id/f12).
    set_a = next(i for i in range(868) if mirror_set_item_type_id(i) == 0)
    set_b = next(i for i in range(868)
                 if mirror_set_item_type_id(i) > 0
                 and mirror_set_item_type_id(i)
                 != mirror_set_item_type_id(set_a))
    cat3_nonset = next(i for i in range(868)
                       if s8(ITEM_DATA[i * 9 + 1]) == 3
                       and mirror_set_item_type_id(i) == 0)
    empty = (0, 0)
    setcount_cases = [
        # (slots, set_type): slots = 8 pares (id, f12)
        ([empty] * 8, 0),
        ([(set_a, 3)] + [empty] * 7, mirror_set_item_type_id(set_a)),
        ([(set_a, 3)] + [empty] * 7, 99),
        ([(set_a, 1)] + [empty] * 7, mirror_set_item_type_id(set_a)),
        ([(set_a, 3), (set_b, 3)] + [empty] * 6,
         mirror_set_item_type_id(set_a)),
        ([(set_a, 3), (set_a, 3), (set_a, 3), (set_a, 3)] + [empty] * 4,
         mirror_set_item_type_id(set_a)),
        # manos duplicadas: [3] y [4] con el mismo set -> cuenta - 1
        ([empty, empty, empty, (set_a, 3), (set_a, 3)] + [empty] * 3,
         mirror_set_item_type_id(set_a)),
        ([empty, empty, empty, (set_a, 3), (set_a, 1)] + [empty] * 3,
         mirror_set_item_type_id(set_a)),
        ([empty, empty, empty, (set_a, 3), (cat3_nonset, 3)] + [empty] * 3,
         mirror_set_item_type_id(set_a)),
        # manos duplicadas sin f12==3 en [3]: no decrementa
        ([empty, empty, empty, (set_a, 1), (set_a, 3)] + [empty] * 3,
         mirror_set_item_type_id(set_a)),
        # wrap u8: ids -1 (settypeid DESVIO -> -1) con set_type -1
        ([empty, empty, empty, (-1, 3), (-1, 3)] + [empty] * 3, -1),
        ([empty, empty, empty, (-1, 3), (set_a, 3)] + [empty] * 3, -1),
        ([(cat3_nonset, 3)] * 8, 0),
    ]
    for slots, set_type in setcount_cases:
        args = ["setcount", set_type]
        for rid, f12 in slots:
            args += [rid, f12]
        got = int(run(*args))
        want = mirror_equip_set_count(set_type, slots)
        assert got == want, ("setcount", slots, set_type, got, want)
        checks += 1

    # limitval: equiplimitvalue @0x66afc.
    type9 = next(i for i in range(868) if s8(ITEM_DATA[i * 9]) == 9)
    type_non9 = next(i for i in range(868) if s8(ITEM_DATA[i * 9]) != 9)
    for item_id in (0, set_a, type9, type_non9, 867):
        for lvl in (-1, 0, 1, 5, 99, 100):
            got = int(run("limitval", item_id, lvl))
            want = mirror_equip_limit_value(item_id, lvl)
            assert got == want, ("limitval", item_id, lvl, got, want)
            checks += 1
        for lvl in (101, 150, 200, 255, 300, 50000):
            got = int(run("limitval", item_id, lvl))
            want = mirror_equip_limit_value(item_id, lvl)
            assert got == want, ("limitval", item_id, lvl, got, want)
            checks += 1

    # grpid: getEquipGroupItemId @0x64cec con RNG inyectado.
    grpid_pairs = [
        (s8(ITEM_DATA[set_a * 9 + 1]), s8(ITEM_DATA[set_a * 9 + 2])),
        (s8(ITEM_DATA[type_non9 * 9 + 1]),
         s8(ITEM_DATA[type_non9 * 9 + 2])),
        (-1, s8(ITEM_DATA[set_a * 9 + 2])),
        (0, 0),
        (99, 99),
        (s8(ITEM_DATA[set_b * 9 + 1]), s8(ITEM_DATA[set_b * 9 + 2])),
        (0x7f, 0x7f),
    ]
    for group, param2 in grpid_pairs:
        for seed in range(6):
            got = int(run("grpid", group, param2, seed))
            want = mirror_equip_group_item_id(group, param2, seed)
            assert got == want, ("grpid", group, param2, seed, got, want)
            checks += 1

    # eqpos: getEquipItemPosFromInvenItem @0x639c4.
    for item_id in list(range(868)) + [-1, -2, -3, -4, -5]:
        got = int(run("eqpos", item_id))
        want = mirror_equip_item_pos(item_id)
        assert got == want, ("eqpos", item_id, got, want)
        checks += 1

    # eqlev: getEquipItemWithEnemyLevel @0x64a34 (RNG inyectado x2).
    eqlev_levels = [0, 1, 5, 9, 10, 11, 15, 19, 20, 21, 25, 30, 50, 95,
                    99, 100, 101, 104, 105, 110, 150, 200, 255, 300]
    eqlev_params = [1, 2, 3, 4, 5, 0]
    for level in eqlev_levels:
        for param in eqlev_params:
            for seed in (0, 1, 7):
                got = int(run("eqlev", level, param, seed))
                want = mirror_equip_item_with_enemy_level(level, param,
                                                          seed)
                assert got == want, ("eqlev", level, param, seed,
                                     got, want)
                checks += 1

    # ct: cooltime (checkInvenItemUse @0x4f224 /
    # setInvenSameGroupTypeCooltime @0x4f294).
    t0_id = next(i for i in range(868) if ITEM_DATA[i * 9] == 0)
    t7_id = next(i for i in range(868) if ITEM_DATA[i * 9] == 7)
    t26_id = next(i for i in range(868) if ITEM_DATA[i * 9] == 0x1A)
    t7b_id = next(i for i in range(867, -1, -1)
                  if ITEM_DATA[i * 9] == 7 and i != t7_id)
    ct_cases = [
        # (modo, id, counter, recs)
        ("use", t0_id, 0, []),
        ("use", t0_id, 5, []),
        ("use", t7_id, 0, [(0, t7_id, 5, 60)]),
        ("use", t7_id, 0, [(0, t7_id, 0, 60)]),
        ("use", t7_id, 0, [(3, t7_id, 5, 60)]),
        ("use", t7_id, 0, [(0, t7b_id, 5, 60)]),
        ("use", t7_id, 0, [(0, -1, 5, 60)]),
        ("use", t26_id, 0, []),
        ("use", t26_id, 5, []),
        ("use", t26_id, -3, []),
        ("use", -1, 0, [(0, -1, 5, 60)]),
        ("use", -1, 0, []),
        ("same", t7_id, 0, [(0, t7_id, 0, 0), (0, t7b_id, 0, 0)]),
        ("same", t7_id, 0, [(0, t7_id, 5, 60), (0, t7_id, 0, 0)]),
        ("same", t7_id, 0, [(3, t7_id, 0, 0), (0, t7_id, 0, 0)]),
        ("same", t7_id, 7, [(0, t7b_id, 0, 0)]),
        ("same", t0_id, 0, []),
        ("same", t26_id, 0, []),
        ("same", t26_id, 5, []),
        ("same", -1, 0, []),
        ("same", t7_id, 0, [(0, -1, 0, 0)]),
    ]
    for modo, item_id, counter, recs in ct_cases:
        args = ["ct", modo, item_id, counter, len(recs)]
        for cat, rid, c6, c8 in recs:
            args += [cat, rid, c6, c8]
        got = run(*args).split()
        ret, ctr, arr = mirror_ct(modo, item_id, counter, recs)
        want = [str(ret), str(ctr)]
        for k in range(10):
            want.append("%d:%d:%d:%d" % (s8(arr[k][0]),
                                         s16(arr[k][2] | (arr[k][3] << 8)),
                                         s16(arr[k][6] | (arr[k][7] << 8)),
                                         s16(arr[k][8] | (arr[k][9] << 8))))
        assert got == want, ("ct", modo, item_id, counter, recs,
                             got, want)
        checks += 1

    # stripItemInven @0x5f874: espejo con la misma siembra del harness.
    def mirror_strip(idx, max_, cur, cs, item_id, p12, nocc):
        main = bytearray(b"\xff" * (112 * 0x6A))
        equip = bytearray(b"\xff" * (8 * 0x6A))
        tab = bytearray(0x100)
        for i in range(nocc):
            struct.pack_into("<H", main, i * 0x6A, 100)
        src = bytearray((i * 7 + 3) & 0xFF for i in range(0x6A))
        struct.pack_into("<H", src, 0, item_id & 0xFFFF)
        src[0x12] = p12 & 0xFF
        if 0 <= idx < 8:
            equip[idx * 0x6A:(idx + 1) * 0x6A] = src
        if cs >= 0:
            struct.pack_into("<H", tab, cs * 8, cs * 3 + 0x10)
            tab[cs * 8 + 2] = (cs * 5 + 0x20) & 0xFF
            struct.pack_into("<H", tab, cs * 8 + 4, cs * 7 + 0x30)
        dst = -1
        for i in range(max_):
            if s16(struct.unpack_from("<H", main, i * 0x6A)[0]) < 0:
                dst = i
                break
        ret = 1
        log = ""
        curv = cur & 0xFF
        if idx >= 0:
            sid = s16(struct.unpack_from("<H", equip, idx * 0x6A)[0])
            if sid >= 0 and s8(cur) < s8(max_):
                ret = 0
                if dst >= 0:
                    main[dst * 0x6A:(dst + 1) * 0x6A] = src
                curv = (cur + 1) & 0xFF
                if idx == 1:
                    log += "h00"
                elif idx == 3:
                    log += "s00"
                elif idx == 4:
                    log += "d00"
                elif idx == 6:
                    log += "a00r00l00b00e00"
                struct.pack_into("<H", equip, idx * 0x6A, 0xFFFF)
                if cs >= 0:
                    log += "H%02XB%02XA%02XR00" % (
                        tab[cs * 8 + 2],
                        s16(struct.unpack_from("<H", tab, cs * 8 + 4)[0]) & 0xFF,
                        s16(struct.unpack_from("<H", tab, cs * 8)[0]) & 0xFF)
                    ret = 1
        rec = main[cur * 0x6A:(cur + 1) * 0x6A] if cur < 112 else b"?"
        if 0 <= idx < 8:
            eqid = s16(struct.unpack_from("<H", equip, idx * 0x6A)[0])
        else:
            eqid = None
        wval = 0x57 if ret == 1 and log else 0
        return ret, curv, log, rec, eqid, wval

    strip_cases = []
    for idx in range(1, 7):
        for cs in (0, -1):
            strip_cases.append((idx, 8, 3, cs, 224, 9, 3))
    strip_cases += [
        (0, 8, 3, 0, 224, 9, 3),
        (7, 8, 3, 0, 224, 9, 3),
        (-1, 8, 3, 0, 224, 9, 3),
        (1, 8, 3, 2, -1, 9, 3),
        (1, 4, 4, 0, 224, 9, 3),
        (1, 4, 3, 0, 224, 9, 4),
        (6, 8, 0, 3, 768, 1, 0),
        (4, 8, 2, 1, 770, 200, 2),
    ]
    for case in strip_cases:
        idx, max_, cur, cs, item_id, p12, nocc = case
        got = run("strip", idx, max_, cur, cs, item_id, p12, nocc)
        ret, curv, log, rec, eqid, wval = mirror_strip(
            idx, max_, cur, cs, item_id, p12, nocc)
        want = "%d %d %s " % (ret, curv, log) + rec.hex()
        want += " %s" % (eqid if eqid is not None else "NA")
        want += " %d" % wval
        assert got == want, ("strip", case, got, want)
        checks += 1

    # getMainInvenItemIndex @0x28334 + addGem @0x49cd0
    for v in (-1, 0, 3, 7, 100, -32768, 32767):
        got = int(run("miidx", v))
        want = v
        assert got == want, ("miidx", v, got, want)
        checks += 1
    gem_cases = [
        (0, 5), (999, 5), (1000, 0), (995, 10), (1001, 0),
        (-5, -10), (1000, -1500), (500, -600), (0, -1), (600, 401),
    ]
    for cur, v in gem_cases:
        got = int(run("addgem", cur, v))
        want = cur + v
        if want > 1000:
            want = 1000
        assert got == want, ("addgem", cur, v, got, want)
        checks += 1

    # checkWearItem @0x2b888. wearchk <id> <p2> <class> <f42> <f44>
    #   <rhid> <herolvl> <req> <min19> <min1a> <min1b> <min1c> <jalow>
    def mirror_wearchk(item_id, p2, cls, f42, f44, rhid, herolvl, req,
                       minlv, jalow):
        rec = bytearray(0x6A)
        struct.pack_into("<h", rec, 0, item_id)
        struct.pack_into("<h", rec, 0x10, req)
        ja = [1] * 0x20
        msg = []
        if item_id < 0:
            return 0, msg
        t = ITEM_DATA[item_id * 9]
        wt = -1
        if t <= 0x10:
            wt = WEAPON_TYPE_TAB[t]
        ja[s8(t)] = jalow

        def popup(m):
            msg.append(m)

        lvl_arg = p2 if wt != 0 else cls
        if wt == 0:
            if cls == 2:
                if ((t - 7) & 0xFF) > 1:
                    popup(1)
                    return 0, msg
            else:
                if ((t - 7) & 0xFF) <= 1:
                    popup(1)
                    return 0, msg
                if p2 != 4:
                    pass
                elif cls == 0:
                    if (s8(f42) if f42 < 128 else f42 - 256) > 0 and \
                       rhid >= 0 and ((t - 4) & 0xFF) <= 2:
                        popup(1)
                        return 0, msg
                elif cls == 1:
                    if (s8(f44) if f44 < 128 else f44 - 256) > 0 and \
                       rhid >= 0 and t <= 3:
                        popup(1)
                        return 0, msg
        if s16(req) > 0 and s16(herolvl) < s16(req):
            popup(2)
            return 0, msg
        if ja[s8(t)] == 0:
            return 1, msg
        group = s16(struct.unpack_from("<H", ITEM_OPTION_DATA,
                                       item_id * 0x1A)[0])
        min_lvl = 0
        if 0 <= group - 0x19 <= 3:
            min_lvl = minlv[group - 0x19]
        limit = mirror_equip_limit_value(item_id, lvl_arg)
        if s16(min_lvl) >= limit:
            return 1, msg
        if group == -1:
            return 1, msg
        if 0 <= group - 0x19 <= 3:
            popup(3 + group - 0x19)
            return 0, msg
        return 0, msg

    wearchk_cases = [
        # (id, p2, cls, f42, f44, rhid, herolvl, req, minlv, jalow)
    ]

    def first_id_with(pred):
        for i in range(868):
            if pred(i):
                return i
        return None

    def grp(i):
        return s16(struct.unpack_from("<H", ITEM_OPTION_DATA, i * 0x1A)[0])

    id_m1 = first_id_with(lambda i: grp(i) == -1)
    id_g = [first_id_with(lambda i: grp(i) == 0x19 + k) for k in range(4)]
    # NOTA: en el ELF real solo existen grupos -1 y 0x19..0x1c; el camino
    # "default" del 2o switch (grupo fuera de rango) es inalcanzable con
    # datos reales y no tiene caso golden.
    id_t = {t: first_id_with(lambda i, t=t: ITEM_DATA[i * 9] == t)
            for t in (0, 4, 5, 6, 7, 8, 9, 10)}
    Z = [0, 0, 0, 0]
    wearchk_cases = [
        (-1, 4, 0, 0, 0, -1, 10, 0, Z, 1),
        (id_t[0], 4, 0, 0, 0, -1, 10, 0, Z, 1),
        (id_t[0], 4, 0, 1, 0, 5, 10, 0, Z, 1),
        (id_t[0], 4, 0, 1, 0, -1, 10, 0, Z, 1),
        (id_t[0], 2, 0, 1, 0, 5, 10, 0, Z, 1),
        (id_t[0], 4, 1, 0, 1, 5, 10, 0, Z, 1),
        (id_t[0], 4, 1, 0, 1, -1, 10, 0, Z, 1),
        (id_t[0], 4, 2, 0, 0, 5, 10, 0, Z, 1),
        (id_t[0], 4, 0, 0, 0, -1, 5, 10, Z, 1),
        (id_t[0], 4, 0, 0, 0, -1, 10, 10, Z, 1),
        (id_t[0], 4, 0, 0, 0, -1, 10, 0, Z, 0),
        (id_t[4], 4, 0, 0, 0, -1, 10, 0, Z, 1),
        (id_t[7], 4, 0, 0, 0, -1, 10, 0, Z, 1),
        (id_t[7], 4, 2, 0, 0, -1, 10, 0, Z, 1),
        (id_t[8], 4, 0, 0, 0, -1, 10, 0, Z, 1),
        (id_t[8], 4, 2, 0, 0, -1, 10, 0, Z, 1),
        (id_t[9], 4, 0, 0, 0, -1, 10, 0, Z, 1),
        (id_t[10], 4, 0, 0, 0, -1, 10, 0, Z, 1),
        (id_m1, 4, 0, 0, 0, -1, 10, 0, [5, 0, 0, 0], 1),
        (id_m1, 4, 0, 0, 0, -1, 10, 0, Z, 1),
        (id_g[0], 4, 0, 0, 0, -1, 10, 0, [0, 0, 0, 0], 1),
        (id_g[1], 4, 1, 0, 0, -1, 10, 0, [0, 4, 0, 0], 1),
        (id_g[2], 4, 2, 0, 0, -1, 10, 0, [0, 0, 0, 0], 1),
        (id_g[3], 4, 0, 0, 0, -1, 10, 0, [0, 0, 9, 0], 1),
        (id_g[3], 4, 0, 0, 0, -1, 10, 0, Z, 1),
    ]
    for case in wearchk_cases:
        got = run("wearchk", *(list(case[:8]) + case[8] + [case[9]]))
        ret, msg = mirror_wearchk(*case)
        want = " ".join(str(x) for x in [ret] + msg)
        assert got == want, ("wearchk", case, got, want)
        checks += 1

    # sortInventory @0x629d8. sort <mode> <id_0> ... <id_n-1>
    # (los ids se escriben en el campo 0 (s16) de cada record y cur = n;
    # la salida es el arr de indices tras ordenar).
    def mirror_sort(mode, vals):
        cfg = {0: (1, 0), 1: (2, 1), 2: (2, 1), 3: (2, 1), 5: (2, 1)}
        if mode not in cfg:
            return None
        start, bound = cfg[mode]
        count = len(vals)
        arr = list(range(count))
        outer = (count - 1) & 0xFFFF
        while True:
            so = outer - 0x10000 if outer >= 0x8000 else outer
            if not (so > bound):
                break
            i = start
            while True:
                si = i - 0x10000 if i >= 0x8000 else i
                if si == so:
                    break
                a = arr[i]
                b = arr[i + 1]
                ka = vals[a]
                kb = vals[b]
                if ka > kb:
                    arr[i] = b
                    arr[i + 1] = a
                i += 1
            outer = (outer - 1) & 0xFFFF
        return arr

    sort_cases = [
        (0, [50, 30, 40, 10]),
        (0, [9, 8, 7, 6, 5, 4, 3, 2, 1, 0]),
        (0, [5, -5, 12, 12, 0, -5, 7, 99, 3, -1, 40]),
        (0, [5]),
        (0, [5, 3]),
        (0, []),
        (1, [50, 30, 40, 10, 20]),
        (1, [1, 2, 3]),
        (1, [7, 7, 7, 7, 1, 1, 9]),
        (1, [-100, 200, -100, 0, 55, 55, -1]),
        (1, [4, 4]),
        (1, [9]),
        (1, []),
        (2, [80, 60, 70, 10, 30, 30, -20]),
        (2, [1, 2, 3, 4]),
        (2, [0, 0, 0, 1]),
        (2, [5, 4]),
        (2, []),
        (3, [33, -33, 44, -44, 0, 11]),
        (3, [2, 1, 1, 2]),
        (3, [6, 6]),
        (3, []),
        (5, [30, 10, 20]),
        (5, [1, 1, 1]),
        (5, [-1, -2, -3]),
        (5, [7, 7]),
        (5, []),
        (4, [9, 1, 5]),
        (6, [3, 2, 1]),
        (-1, [8, 8, 1]),
    ]
    for mode, vals in sort_cases:
        got = run("sort", mode, *vals)
        arr = mirror_sort(mode, vals)
        if arr is None:
            want = "-" + "".join(" %d" % v for v in vals)
        else:
            want = "%d" % mode + "".join(" %d" % v for v in arr)
        assert got == want, ("sort", mode, vals, got, want)
        checks += 1

    # gatherOverlapItem @0x65964 + sortItemInven @0x65a40 +
    # sortAllItemInven @0x65b78. Recs = pares (id, count) en offset 0/2.
    def stack5(x):
        if x >= 0:
            return s8(ITEM_DATA[x * 9 + 5])
        if x < -4:
            return -1
        return s8(ITEM_DATA_PRE[32 + x * 9 + 5])

    def mirror_gather(pairs, count):
        log = []
        recs = []
        for k in range(max(count, len(pairs))):
            recs.append(list(pairs[k]) if k < len(pairs) else [0, 0])
        if count <= 0:
            return log, recs[:max(count, 0)]
        ents = []
        for i in range(count):
            if stack5(recs[i][0]) == 0:
                ents.append([i, recs[i][0], recs[i][1]])
        for e in reversed(ents):
            log.append("R%d,%d,%d;" % (e[1], e[2], s8(e[0] & 0xFF)))
        for e in ents:
            log.append("P%d,%d,0;" % (e[1], e[2]))
        return log, recs[:count]

    def hexrecs(pairs, n):
        return "".join(
            "%02X%02X%02X%02X" % (p[0] & 0xFF, (p[0] >> 8) & 0xFF,
                                 p[1] & 0xFF, (p[1] >> 8) & 0xFF) +
            "00" * (0x6A - 4) for p in pairs[:n])

    gather_cases = [
        (5, [(30, 5), (12, 1), (30, 3), (7, 2), (99, 1)]),
        (3, [(5, 2), (5, 2), (5, 2)]),
        (4, [(-1, 0), (12, 1), (-1, 0), (12, 2)]),
        (4, [(300, 1), (301, 1), (300, 2), (302, 1)]),
        (2, [(50, 9), (60, 9)]),
        (1, [(7, 1)]),
        (0, []),
        (3, []),
        (2, [(-1, 0), (-2, 0)]),
    ]
    for count, pairs in gather_cases:
        got = run("gather", count, *[v for p in pairs for v in p])
        log, recs = mirror_gather(pairs, count)
        want = ("".join(log) + " " + hexrecs(recs, count)).strip()
        assert got == want, ("gather", count, pairs, got, want)
        checks += 1

    def mirror_sitem(kind, pairs):
        cfg = {0: 0, 1: 1, 2: 2, 3: 3}
        log, recs = [], list(pairs)
        if kind != 3:
            log, recs = mirror_gather(pairs, len(pairs))
        count = len(pairs) if kind in cfg else 0
        idx = list(range(count))
        for i in range(count):
            s4 = i + 1
            for j in range(s4, count):
                if recs[i][0] > recs[j][0]:
                    recs[i], recs[j] = recs[j], recs[i]
                    t = idx[j]
                    idx[j] = idx[i]
                    idx[i] = t
        return log, recs

    sitem_cases = [
        (0, [(30, 5), (12, 1), (30, 3), (7, 2)]),
        (1, [(9, 1), (3, 2), (9, 1), (1, 1), (5, 3)]),
        (2, [(80, 1), (60, 2), (80, 1), (10, 4)]),
        (3, [(44, 2), (11, 1), (33, 3), (22, 4), (11, 1)]),
        (7, [(5, 1), (4, 2), (6, 3)]),
        (0, [(5, 1)]),
        (1, []),
        (3, []),
        (2, [(-1, 0), (7, 1), (-1, 0)]),
    ]
    for kind, pairs in sitem_cases:
        got = run("sitem", kind, 128, *[v for p in pairs for v in p])
        log, recs = mirror_sitem(kind, pairs)
        want = ("".join(log) + " " + hexrecs(recs, len(pairs))).strip()
        assert got == want, ("sitem", kind, pairs, got, want)
        checks += 1

    def mirror_sall(flag, ns):
        st = [1]

        def rng(n):
            st[0] = (st[0] * 2654435761 + 12345) & 0xFFFFFFFF
            v = st[0] & 0x7FFFFFFF
            return v % n if n > 0 else 0

        allrecs = []
        curs = []
        for k in range(4):
            pairs = [(rng(868), rng(10) + 1) for _ in range(ns[k])]
            allrecs.append(pairs)
            curs.append(ns[k])
        log = []
        order = ([3] if flag != 0 else []) + [0, 1, 2]
        for k in order:
            cnt = curs[k]
            if k != 3:
                l2, allrecs[k] = mirror_gather(allrecs[k], cnt)
                log.extend(l2)
            recs = allrecs[k][:cnt]
            idx = list(range(cnt))
            for i in range(cnt):
                s4 = i + 1
                for j in range(s4, cnt):
                    if recs[i][0] > recs[j][0]:
                        recs[i], recs[j] = recs[j], recs[i]
                        t = idx[j]
                        idx[j] = idx[i]
                        idx[i] = t
            allrecs[k] = recs + allrecs[k][cnt:]
        return log, allrecs

    sall_cases = [
        (0, 6, 4, 5, 3),
        (1, 5, 3, 4, 4),
        (1, 0, 0, 0, 0),
        (0, 2, 1, 0, 2),
    ]
    for flag, nmain, nstuff, ncard, nstash in sall_cases:
        ns = [nmain, nstuff, ncard, nstash]
        got = run("sall", flag, nmain, nstuff, ncard, nstash)
        log, allrecs = mirror_sall(flag, ns)
        want = "".join(log)
        for k in range(4):
            want += " |" + hexrecs(allrecs[k], ns[k])
        assert got == want.strip(), ("sall", flag, ns, got, want)
        checks += 1

    # removeItemFromInvenUseIdx @0x62f88 + removeCopyItem @0x62d60 +
    # resetSlotSumItemId @0x28548 + resetSlotSum @0x284cc +
    # setAutoLootState @0x4edcc (espejo desde el ELF: ITEM_DATA off 5
    # para stackable, INVEN_CAT_TAB para el tipo, tabla cooltime 8x0xa
    # con campo +4 = suma).
    RSLOTS = [112, 32, 104]

    def mk_ct(ctrecs):
        ct = []
        for k in range(8):
            if k < len(ctrecs):
                r = ctrecs[k]
                ct.append({"cat": r[0], "id": r[1], "sum": r[2],
                           "cool": r[3], "mx": r[4]})
            else:
                ct.append({"cat": 0, "id": 0, "sum": 0, "cool": 0, "mx": 0})
        return ct

    def ct_hex(ct):
        out = ""
        for r in ct:
            out += "%02X00" % (r["cat"] & 0xFF)
            for f in ("id", "sum", "cool", "mx"):
                out += "%02X%02X" % (r[f] & 0xFF, (r[f] >> 8) & 0xFF)
        return out

    def mirror_rm(cat, rid, n, idx, asf, pairs, ctrecs):
        invs = []
        for c in range(3):
            ps = pairs if c == cat else []
            recs = [[p[0], p[1]] for p in ps] + [[0, 0]] * (RSLOTS[c] - len(ps))
            invs.append({"recs": recs, "cur": len(ps)})
        ct = mk_ct(ctrecs)
        autoloot = [7]
        did_sort = [False]

        def ctid(r):
            return s16(r["id"] & 0xFFFF)

        def total_count(c, iid):
            inv = invs[c]
            cnt = s8(inv["cur"] & 0xFF)
            total = 0
            i = 0
            while s8(i & 0xFF) < cnt:
                if inv["recs"][i][0] == iid:
                    total = (total + (inv["recs"][i][1] & 0xFFFF)) & 0xFFFF
                i += 1
            return s16(total)

        def reset_slot_sum(slot):
            r = ct[slot]
            c = s8(r["cat"] & 0xFF)
            iid = ctid(r)
            if c == 3 or iid < 0:
                r["sum"] = 0
                return
            c2 = mirror_type(iid)
            if c2 not in (0, 1, 2):
                return
            r["sum"] = total_count(c2, iid) & 0xFFFF

        def reset_slot_sum_item_id(pid):
            for s in range(8):
                if s8(ct[s]["cat"] & 0xFF) != 3 and ctid(ct[s]) == pid:
                    reset_slot_sum(s)
                    return

        def remove_copy(pid, pidx):
            c = mirror_type(pid)
            if c not in (0, 1, 2):
                return
            inv = invs[c]
            count = s8(inv["cur"] & 0xFF)
            if pid == 0x312:
                autoloot[0] = 0
            for r in ct:
                if s8(r["cat"] & 0xFF) == c and 0 <= ctid(r) and ctid(r) == pidx:
                    r["id"] = -1
            for j in range(pidx + 1, count):
                for r in ct:
                    if s8(r["cat"] & 0xFF) == c and 0 <= ctid(r) and ctid(r) == j:
                        r["id"] = (j - 1) & 0xFFFF
                inv["recs"][j - 1] = list(inv["recs"][j])
            if count > 0:
                inv["recs"][count - 1][0] = -1
            inv["cur"] = (count - 1) & 0xFF
            if c == 0 and asf != 0:
                did_sort[0] = True

        ret = 0
        if idx >= 0 and rid >= 0:
            c = mirror_type(rid)
            if c in (0, 1, 2):
                inv = invs[c]
                id_at = s16(inv["recs"][idx][0] & 0xFFFF)
                if id_at == rid:
                    if stack5(rid) == 0:
                        cc = (inv["recs"][idx][1] - n) & 0xFFFF
                        inv["recs"][idx][1] = cc
                        if s16(cc) > 0:
                            reset_slot_sum_item_id(id_at)
                            ret = 1
                        else:
                            inv["recs"][idx][1] = 0
                            remove_copy(rid, idx)
                            reset_slot_sum_item_id(id_at)
                            ret = 1
                    else:
                        remove_copy(rid, idx)
                        reset_slot_sum_item_id(id_at)
                        ret = 1
        want = "R%d A%d S" % (ret, autoloot[0])
        if did_sort[0] and cat == 0:
            cnt0 = s8(invs[0]["cur"] & 0xFF)
            ids = [s16(invs[0]["recs"][k][0] & 0xFFFF) for k in range(cnt0)]
            for v in mirror_sort(0, ids):
                want += " %d" % v
        want += " C" + ct_hex(ct)
        want += " I" + hexrecs(invs[cat]["recs"], s8(invs[cat]["cur"] & 0xFF) & 0xFF)
        return want

    id_t0 = tipos[0]
    id_t1 = tipos[1]
    id_t2 = tipos[2]
    id_nstack = next(i for i in range(868) if stack5(i) != 0)
    rmi_cases = [
        (0, 30, 2, 1, 0, [(30, 5), (30, 7), (12, 1)],
         [(0, 1, 9, 5, 9)]),
        (0, 30, 99, 0, 0, [(30, 5), (12, 1)],
         [(0, 0, 3, 7, 9), (0, 1, 1, 2, 2)]),
        (1, id_t1, 1, 0, 0, [(id_t1, 4), (12, 1)],
         [(1, 0, 2, 3, 3), (0, 5, 8, 1, 1)]),
        (2, id_t2, 3, 1, 0, [(id_t2, 6), (id_t2, 2), (7, 1)],
         [(2, 1, 5, 4, 4), (2, 2, 0, 9, 9)]),
        (0, 786, 1, 0, 0, [(786, 3), (786, 2)], []),
        (0, id_t0, 5, 0, 1, [(id_t0, 5), (id_t0, 3), (12, 2)],
         [(0, 2, 1, 1, 1)]),
        (0, 30, 1, 5, 0, [(30, 5), (12, 1)], []),
        (0, -1, 1, 0, 0, [(30, 5)], []),
        (0, 30, 1, -2, 0, [(30, 5)], []),
        (1, id_t0, 1, 0, 0, [(id_t0, 5), (12, 2)], []),
        (0, id_nstack, 1, 0, 0, [(id_nstack, 1), (30, 4)],
         [(0, 0, 2, 6, 6)]),
        (0, 30, 5, 0, 0, [(30, 5)], [(3, 0, 7, 7, 7)]),
    ]
    for case in rmi_cases:
        cat, rid, n, idx, asf, pairs, ctrecs = case
        args = ["rmi", cat, rid, n, idx, asf, len(pairs)]
        for p in pairs:
            args += [p[0], p[1]]
        args += [len(ctrecs)]
        for r in ctrecs:
            args += list(r)
        got = run(*args)
        want = mirror_rm(cat, rid, n, idx, asf, pairs, ctrecs)
        assert got == want, ("rmi", case, got, want)
        checks += 1

    def mirror_rss(by_id, arg0, ns, ctrecs):
        st = [1]

        def rng(n2):
            st[0] = (st[0] * 2654435761 + 12345) & 0xFFFFFFFF
            v = st[0] & 0x7FFFFFFF
            return v % n2 if n2 > 0 else 0

        invs = []
        for k in range(3):
            pairs = [(rng(868), rng(10) + 1) for _ in range(ns[k])]
            recs = [[p[0], p[1]] for p in pairs] + [[0, 0]] * (RSLOTS[k] - len(pairs))
            invs.append({"recs": recs, "cur": ns[k]})
        ct = mk_ct(ctrecs)

        def ctid(r):
            return s16(r["id"] & 0xFFFF)

        def total_count(c, iid):
            inv = invs[c]
            cnt = s8(inv["cur"] & 0xFF)
            total = 0
            i = 0
            while s8(i & 0xFF) < cnt:
                if inv["recs"][i][0] == iid:
                    total = (total + (inv["recs"][i][1] & 0xFFFF)) & 0xFFFF
                i += 1
            return s16(total)

        def reset_slot_sum(slot):
            r = ct[slot]
            c = s8(r["cat"] & 0xFF)
            iid = ctid(r)
            if c == 3 or iid < 0:
                r["sum"] = 0
                return
            c2 = mirror_type(iid)
            if c2 not in (0, 1, 2):
                return
            r["sum"] = total_count(c2, iid) & 0xFFFF

        if by_id:
            for s in range(8):
                if s8(ct[s]["cat"] & 0xFF) != 3 and ctid(ct[s]) == arg0:
                    reset_slot_sum(s)
                    break
        else:
            reset_slot_sum(arg0)
        return "C" + ct_hex(ct)

    rss_cases = [
        (0, 4, 3, 2, [(0, 12, 9, 5, 5)]),
        (1, 3, 2, 4, [(1, 7, 1, 2, 2), (0, 9, 5, 8, 8)]),
        (2, 2, 2, 2, [(2, 55, 3, 1, 1)]),
        (3, 3, 3, 3, [(0, 10, 4, 4, 4)]),
        (0, 2, 1, 1, [(0, -3, 9, 9, 9)]),
        (5, 4, 4, 4, []),
    ]
    for slot, nmain, nstuff, ncard, ctrecs in rss_cases:
        got = run("rss", slot, nmain, nstuff, ncard, len(ctrecs),
                  *[v for r in ctrecs for v in r])
        want = mirror_rss(False, slot, [nmain, nstuff, ncard], ctrecs)
        assert got == want, ("rss", slot, ctrecs, got, want)
        checks += 1

    rssi_cases = [
        (12, 4, 3, 2, [(0, 12, 9, 5, 5), (1, 12, 3, 3, 3)]),
        (7, 3, 2, 4, [(1, 7, 1, 2, 2)]),
        (55, 2, 2, 2, [(2, 55, 3, 1, 1), (0, 55, 0, 0, 0)]),
        (99, 3, 3, 3, [(3, 99, 5, 5, 5)]),
        (10, 2, 1, 1, []),
    ]
    for rid, nmain, nstuff, ncard, ctrecs in rssi_cases:
        got = run("rssi", rid, nmain, nstuff, ncard, len(ctrecs),
                  *[v for r in ctrecs for v in r])
        want = mirror_rss(True, rid, [nmain, nstuff, ncard], ctrecs)
        assert got == want, ("rssi", rid, ctrecs, got, want)
        checks += 1

    for v in (0, 1, 255, 300, 44):
        got = int(run("aloot", v))
        assert got == (v & 0xFF), ("aloot", v, got)
        checks += 1

    # searchItemIdx @0x62784 + removeItemFromInven @0x6301c +
    # getSortIndex @0x630d4.
    def mirror_sidx(count, pairs, rid):
        recs = [[p[0], p[1]] for p in pairs] + [[0, 0]] * (128 - len(pairs))
        i = 0
        while s8(i & 0xFF) < count:
            if s16(recs[i][0] & 0xFFFF) == rid:
                return s8(i & 0xFF)
            i += 1
        return -1

    sidx_cases = [
        (3, [(30, 5), (12, 1), (30, 3)], 30),
        (3, [(30, 5), (12, 1), (30, 3)], 12),
        (3, [(30, 5), (12, 1), (30, 3)], 77),
        (3, [(30, 5), (12, 1), (30, 3)], 0),
        (0, [(30, 5)], 30),
        (-1, [(30, 5)], 30),
        (5, [(7, 1), (8, 1), (9, 1), (10, 1), (11, 1)], 11),
    ]
    for count, pairs, rid in sidx_cases:
        got = int(run("sidx", count, len(pairs),
                      *[v for p in pairs for v in p], rid))
        want = mirror_sidx(count, pairs, rid)
        assert got == want, ("sidx", count, pairs, rid, got, want)
        checks += 1

    def mirror_rm2(cat, rid, n, asf, maxv, curv, pairs, ctrecs):
        invs = []
        for c in range(3):
            ps = pairs if c == cat else []
            recs = [[p[0], p[1]] for p in ps] + [[0, 0]] * (RSLOTS[c] - len(ps))
            invs.append({"recs": recs, "cur": curv if c == cat else 0,
                         "max": maxv if c == cat else 0})
        ct = mk_ct(ctrecs)
        autoloot = [7]
        did_sort = [False]

        def ctid(r):
            return s16(r["id"] & 0xFFFF)

        def remove_copy(pid, pidx):
            c = mirror_type(pid)
            if c not in (0, 1, 2):
                return
            inv = invs[c]
            count = s8(inv["cur"] & 0xFF)
            if pid == 0x312:
                autoloot[0] = 0
            for r in ct:
                if s8(r["cat"] & 0xFF) == c and 0 <= ctid(r) and ctid(r) == pidx:
                    r["id"] = -1
            for j in range(pidx + 1, count):
                for r in ct:
                    if s8(r["cat"] & 0xFF) == c and 0 <= ctid(r) and ctid(r) == j:
                        r["id"] = (j - 1) & 0xFFFF
                inv["recs"][j - 1] = list(inv["recs"][j])
            if count > 0:
                inv["recs"][count - 1][0] = -1
            inv["cur"] = (count - 1) & 0xFF
            if c == 0 and asf != 0:
                did_sort[0] = True

        ret = 0
        if rid >= 0:
            c = mirror_type(rid)
            if c in (0, 1, 2):
                inv = invs[c]
                count = s8(inv["max"] & 0xFF)
                idx = -1
                i = 0
                while s8(i & 0xFF) < count:
                    if s16(inv["recs"][i][0] & 0xFFFF) == rid:
                        idx = s8(i & 0xFF)
                        break
                    i += 1
                if idx >= 0:
                    if stack5(rid) == 0:
                        cc = (inv["recs"][idx][1] - n) & 0xFFFF
                        inv["recs"][idx][1] = cc
                        if s16(cc) > 0:
                            ret = 1
                        else:
                            inv["recs"][idx][1] = 0
                            remove_copy(rid, idx)
                            ret = 1
                    else:
                        remove_copy(rid, idx)
                        ret = 1
        want = "R%d A%d S" % (ret, autoloot[0])
        if did_sort[0] and cat == 0:
            cnt0 = s8(invs[0]["cur"] & 0xFF)
            ids = [s16(invs[0]["recs"][k][0] & 0xFFFF) for k in range(cnt0)]
            for v in mirror_sort(0, ids):
                want += " %d" % v
        want += " C" + ct_hex(ct)
        want += " I" + hexrecs(invs[cat]["recs"], s8(invs[cat]["cur"] & 0xFF) & 0xFF)
        return want

    rmi2_cases = [
        (0, 30, 2, 0, 112, 3, [(30, 5), (12, 1), (30, 3)], []),
        (0, 30, 99, 0, 112, 2, [(30, 5), (12, 1)], [(0, 0, 3, 7, 9)]),
        (1, id_t1, 1, 0, 32, 2, [(id_t1, 4), (12, 1)], []),
        (0, 77, 1, 0, 112, 1, [(30, 5)], []),
        (0, 30, 1, 0, 3, 1, [(30, 5), (0, 0), (30, 2)], []),
        (0, -1, 1, 0, 112, 1, [(30, 5)], []),
        (0, id_t0, 5, 1, 112, 3, [(id_t0, 5), (id_t0, 3), (12, 2)], []),
        (2, id_t2, 2, 0, 104, 2, [(id_t2, 6), (7, 1)], [(2, 0, 4, 4, 4)]),
    ]
    for case in rmi2_cases:
        cat, rid, n, asf, maxv, curv, pairs, ctrecs = case
        args = ["rmi2", cat, rid, n, asf, maxv, curv, len(pairs)]
        for p in pairs:
            args += [p[0], p[1]]
        args += [len(ctrecs)]
        for r in ctrecs:
            args += list(r)
        got = run(*args)
        want = mirror_rm2(cat, rid, n, asf, maxv, curv, pairs, ctrecs)
        assert got == want, ("rmi2", case, got, want)
        checks += 1

    def mirror_gsi(gate, vals, idxs):
        arr = list(vals) + [0] * (112 - len(vals))
        out = []
        for ix in idxs:
            if gate != 0:
                out.append(s16(arr[ix & 0xFFFFFFFF] & 0xFFFF))
            else:
                out.append(s16(ix & 0xFFFF))
        return out

    gsi_cases = [
        (0, [5, 3, 1, 4], [0, 2, 4, 65541, -3]),
        (1, [7, 0, 3, 9], [0, 1, 2, 3, 6, 50]),
        (1, [10, -2, 300], [0, 1, 2]),
        (0, [], [5]),
    ]
    for gate, vals, idxs in gsi_cases:
        got = run("gsi", gate, len(vals), *vals, len(idxs), *idxs)
        want = "".join(" %d" % v for v in mirror_gsi(gate, vals, idxs))
        assert got == want.strip(), ("gsi", gate, vals, idxs, got, want)
        checks += 1

    # checkUseStatInit @0x635b4: 1 si algun req > cur[sel*6..+3].
    def mirror_usinit(sel, ents, reqs):
        cur = ents[(sel & 0xFF) % len(ents)] if (sel & 0xFF) < 0x80 else ents[0]
        s = s8(sel & 0xFF)
        base = s * 6
        flat = [v for e in ents for v in e] + [0] * 128
        for k in range(4):
            if reqs[k] > s16(flat[base + k] & 0xFFFF):
                return 1
        return 0

    usinit_cases = [
        (0, [(10, 20, 30, 40)], (5, 15, 25, 35)),
        (0, [(10, 20, 30, 40)], (15, 15, 25, 35)),
        (1, [(10, 20, 30, 40), (50, 60, 70, 80)], (55, 15, 25, 35)),
        (1, [(10, 20, 30, 40), (50, 60, 70, 80)], (5, 65, 25, 35)),
        (1, [(10, 20, 30, 40), (50, 60, 70, 80)], (5, 15, 75, 35)),
        (1, [(10, 20, 30, 40), (50, 60, 70, 80)], (5, 15, 25, 85)),
        (1, [(10, 20, 30, 40), (50, 60, 70, 80)], (5, 15, 25, 35)),
        (2, [(1, 2, 3, 4), (5, 6, 7, 8), (9, 10, 11, 12)], (9, 10, 11, 12)),
        (2, [(1, 2, 3, 4), (5, 6, 7, 8), (9, 10, 11, 12)], (10, 10, 11, 12)),
        (0, [(-5, -6, -7, -8)], (-4, -6, -7, -8)),
        (0, [(-5, -6, -7, -8)], (-6, -6, -7, -8)),
    ]
    for sel, ents, reqs in usinit_cases:
        args = ["usinit", sel, len(ents)]
        for e in ents:
            args += list(e)
        args += list(reqs)
        got = int(run(*args))
        want = mirror_usinit(sel, ents, reqs)
        assert got == want, ("usinit", sel, ents, reqs, got, want)
        checks += 1

    # getFoodGroupItemId @0x63a44 (RNG inyectado). El foodId se lee del
    # MAP_DATA real del ELF (entrada sel*0x24 + 0xc): las 278 entradas
    # valen 0xFFFF (fid = -1 < 0) y no hay items tipo 0x19 en ITEM_DATA,
    # asi que con datos del juego la funcion devuelve siempre -1 por el
    # early-return fid<0 del bucle 1; el espejo implementa la logica
    # completa y los casos cubren todos los caminos alcanzables.
    MAP_DATA_FOOD = elf.read(0xBE2D6, 278 * 0x24)

    def mirror_food(sel, seed):
        food_id = MAP_DATA_FOOD[sel * 0x24 + 0xC] | \
            (MAP_DATA_FOOD[sel * 0x24 + 0xD] << 8)
        fid = s16(food_id)
        odd = food_id & 1
        count = 0
        for idx in range(868):
            rec = ITEM_DATA[idx * 9:(idx + 1) * 9]
            if s8(rec[0]) != 0x12:
                continue
            if 1 <= fid <= 15:
                want_v = fid if odd == 1 else fid - 1
                if s8(rec[2]) != want_v:
                    continue
            else:
                if fid < 0:
                    return -1
                if s8(rec[2]) == -1:
                    continue
            count = (count + 1) & 0xFFFF
        if count == 0:
            return -1
        target = mirror_test_rng(seed, s16(count)) + 1
        ordinal = 0
        for idx in range(868):
            rec = ITEM_DATA[idx * 9:(idx + 1) * 9]
            if s8(rec[0]) != 0x19:
                continue
            if 1 <= fid <= 15:
                want_v = fid if odd == 1 else fid - 1
                if s8(rec[2]) == want_v:
                    ordinal = (ordinal + 1) & 0xFFFF
            elif s8(rec[2]) != -1:
                ordinal = (ordinal + 1) & 0xFFFF
            if target == s16(ordinal):
                return s16(idx)
        return -1

    for sel in (0, 1, 2, 3, 5, 8, 13, 21, 42, 100, 150, 200, 276, 277):
        for seed in range(3):
            got = int(run("food", sel, seed))
            want = mirror_food(sel, seed)
            assert got == want, ("food", sel, seed, got, want)
            checks += 1

    # getCrystalSocketCount @0x6436c: cuenta sockets (s16) >= 0 del
    # record (rec[0] = id equipable, (s8)rec[2] = n, sockets rec[3..]).
    def mirror_csk(vals):
        if not vals:
            return -1
        item_id = s16(vals[0] & 0xFFFF)
        if not mirror_check_equip(ITEM_DATA[item_id * 9]):
            return -1
        n = s8(vals[2] & 0xFF)
        c = 0
        for i in range(n):
            if s16(vals[3 + i] & 0xFFFF) >= 0:
                c += 1
        return c

    eq_id = next(i for i in range(868)
                 if mirror_check_equip(ITEM_DATA[i * 9]))
    neq_id = tipos[0x12]
    csk_cases = [
        [],
        [eq_id, 0, 0],
        [eq_id, 0, 3, 0xFFFF, 0, 5],
        [eq_id, 0, 2, 0x8000, 1],
        [eq_id, 0, 1, 7],
        [eq_id, 0, 128, 1, 2],
        [eq_id, 0, 0xFF],
        [eq_id, 0, 4, 0xFFFF, 0xFFFF, 0xFFFF, 0xFFFF],
        [eq_id, 0, 4, 1, 2, 3, 4],
        [eq_id, 0, 4, 0xFFFF, 2, 0x8000, 4],
        [neq_id, 0, 2, 1, 2],
        [eq_id, -5, 2, 3, 0xFFFF],
    ]
    for vals in csk_cases:
        got = int(run("csk", len(vals), *vals))
        want = mirror_csk(vals)
        assert got == want, ("csk", vals, got, want)
        checks += 1

    # isRecipeAll @0x64fc0 + isCardAll @0x64fdc.
    def mirror_rcpall(bs):
        for v in bs:
            if (v & 0xFF) == 0:
                return 0
        return 1

    def mirror_cardall(ids):
        for i in range(96):
            v = ids[i] if i < len(ids) else 0
            if s16(v & 0xFFFF) < 0:
                return 0
        return 1

    rcp_cases = [
        [1] * 30,
        [255] * 30,
        [1] * 15 + [0] + [1] * 14,
        [0] + [1] * 29,
        [1] * 29 + [0],
        [7] * 30,
    ]
    for bs in rcp_cases:
        got = int(run("rcpall", *bs))
        want = mirror_rcpall(bs)
        assert got == want, ("rcpall", bs, got, want)
        checks += 1

    card_cases = [
        [],
        [-1] + [5] * 95,
        [5] * 95 + [-1],
        [5] * 96,
        [5] * 96 + [-1],
        [5] * 103 + [-1],
        [-32768] + [1] * 95,
        [5] * 50 + [-2] + [5] * 45,
    ]
    for ids in card_cases:
        got = int(run("cardall", len(ids), *ids))
        want = mirror_cardall(ids)
        assert got == want, ("cardall", ids, got, want)
        checks += 1

    # initUsingCrystalSlotInfo @0x65004: -1 en ambos shorts de 0x11c914.
    for a, b in ((0, 0), (123, -45), (-1, -1), (32767, -32768)):
        got = run("icsi", a, b)
        want = "-1 -1"
        assert got == want, ("icsi", a, b, got, want)
        checks += 1

    # checkCardItem @0x64a20: carry de cmp 1,(u8)(id-0x11).
    def mirror_cardit(item_id):
        return 1 if ((item_id - 0x11) & 0xFF) <= 1 else 0

    for item_id in (0x10, 0x11, 0x12, 0x13, 0, 1, 0x111, 0x110, -1,
                    -2, 0x100, 0x101, 0xFF, 0x11 + 0x200, -0x11):
        got = int(run("cardit", item_id))
        want = mirror_cardit(item_id)
        assert got == want, ("cardit", item_id, got, want)
        checks += 1

    # getMeltingResutItemId @0x65d04: tabla 0x77a60 con indice (u16)(id-778).
    MELT_TAB = struct.unpack("<6H", elf.read(0x77A60, 12))

    def mirror_melt(item_id):
        d = (item_id - 778) & 0xFFFF
        if d > 5:
            return -1
        return s16(MELT_TAB[d])

    for item_id in (809, 778, 779, 780, 781, 782, 783, 784, 788, -1,
                    778 + 0x10000, 783 + 0x10000, 778 - 0x10000,
                    0, 100000):
        got = int(run("melt", item_id))
        want = mirror_melt(item_id)
        assert got == want, ("melt", item_id, got, want)
        checks += 1

    # getItemInfoTotalLine @0x2d968: getter puro de 0x10eaf4.
    for v in (0, 1, 42, -7, 0x7FFFFFFF):
        got = int(run("itline", v))
        want = v
        assert got == want, ("itline", v, got, want)
        checks += 1

    # getDrawItemInfoStartY @0x2cb90 + setItemInfoTotalLine @0x2d958.
    for v in (0, 1, 62, -3, 0x7FFFFFFF):
        got = int(run("diy", v))
        want = v
        assert got == want, ("diy", v, got, want)
        checks += 1
        got = int(run("sitl", v))
        want = v
        assert got == want, ("sitl", v, got, want)
        checks += 1

    print("inventory golden: %d checks OK" % checks)
    return 0


if __name__ == "__main__":
    sys.exit(main())
