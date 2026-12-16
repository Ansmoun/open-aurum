#!/usr/bin/env python3
"""Golden de moveItemShopToInven @ELF 0x654dc..0x65608 (Ghidra 0x754dc,
u106).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_move_item_shop_to_inven). Cada caso compara ret= (r0), rec0= (id
de *0x10ea58 final), cnt0=/cnt1=/cnt2= (cur de main/stuff/card),
inv0=/inv1=/inv2= (ids de los max slots de cada inventario) y q0=/q1=/
q2= (byte +0x12 de los slots 0 y 1) contra el binario (CLI 'shop
mvitem').

Fuente: desensamblado capstone (port/src/shop.c u106).
- GOT base r4 = 0x79eb4 (W 0xfffff5f8 @0x6560c + pc 0x654e8); pool
  0x6560c..0x65640.
- kind = *(u8*)0x11c918 (GOT 0x79554) @0x654ea: ==3 -> *0x10ea58 =
  idx*0x6a + 0x11d9f0 (GOT 0x79754); ==4 -> + 0x11ccae (GOT 0x7975c);
  otro -> 0x10ea58 sin tocar @0x65502-14.
- rec = *0x10ea58 @0x65514; id = (s16)rec[0] (ldrsh @0x65518); sub =
  (u16)rec[2] (ldrh @0x6551a).
- t = getItemInvenType(id) bl 0x62930 @0x65520 (ITEM_DATA @0xeeaf0,
  INVEN_CAT_TAB @0x779e8 {2,0,...,0,0,1}).
- Por t (slots GOT 0x792f8/0x792e4/0x792e8, 0x794a8/0x794ac/0x7961c,
  0x79310/0x794b0/0x79314): start = *(u8*)0x123b48/0x122e06/0x120644,
  cur = 0x123b49/0x122e07/0x120645, base = 0x123b4a/0x122e08/0x120646;
  t otro -> return 0 @0x655fe.
- checkFullInven(id, (s16)sub) bl 0x65074 @0x65576: b5 = (s8)ITEM_DATA
  [id*9+5]; b5==0: used != cap -> 2; si no libre = 0x32*num - cnt
  (suma u16 de los counts de los slots con id), libre < count -> 3.
  b5!=0: used + count > cap -> 3. != 2 -> return 0 @0x6557c.
- e = searchEmptyIdx(base, (s8)start) bl 0x627ae @0x65588: primer slot
  con id (s16) < 0 en [0, max); < 0 -> return 0 @0x6558e.
- setItem(base + e*0x6a, id, (s8)rec[0x12]) bl 0x64230 @0x655a2: rama
  weapon (getWeaponItemType @0x63894 != -1, WEAPON_TYPE_TAB @0x779f3)
  llama setItemLevel @0x63bb0 (bl @0x6425a; verificado con capstone,
  u279): escribe id en +0 y +0x12 = param_3 salvo overwrite (subtipo > 2
  o checkEquipItem == 0 -> ITEM_DATA[id*9+1]); rama no-weapon escribe
  id en +0 y +0x12 = ITEM_DATA[id*9+1] @0x64288-a8.
- Relee kind: ==3 -> memcpy(dst, 0x11d9f0 + idx*0x6a, 0x6a) blx 0x1ad04
  @0x655d0; ==4 -> 0x11ccae + idx*0x6a @0x655c6-d0; otro -> sin memcpy
  @0x655d4.
- cur del tipo = (u8)(cur+1) @0x655f2/fa (switch t @0x655dc-e6).
- return 1 (r7 @0x65602); fallos -> 0.

Estado del CLI 'shop mvitem': tab3/tab4 = 0x100 records stride 0x6a
memset 0 (record implicito = id 0, sub 0, v12 0); ids3=/ids4= ponen id
en +0, subv= en +2 y v12= en +0x12 de cada record provisto; scratch
(recid=/recsub=/recv12=) modela el estado previo de 0x10ea58 para kind
otro. Inventarios reales memset 0xff (slot vacio = id 0xffff, +0x12 =
0xff); iidsN= pone ids (con count +2 = 0) desde el slot 0.
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

INVEN_CAT_TAB = [2, 0, 0, 0, 0, 0, 0, 0, 0, 0, 1]
WEAPON_TYPE_TAB = [0, 0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1]

# ITEM_DATA @0xeeaf0 (extraido del binario, DELTA 0x1000):
# id -> (type = ITEM_DATA[id*9], b5 = ITEM_DATA[id*9+5],
#        b1 = ITEM_DATA[id*9+1])
ITEM = {
    0: (0x00, 0x01, 0x00),
    700: (0x16, 0x01, 0x00),
    706: (0x14, 0x00, 0x00),
    713: (0x1C, 0x00, 0x00),
    644: (0x12, 0x01, 0x00),
}

SLOTS = [112, 32, 104]


def s8(v):
    return v - 256 if v > 127 else v


def u8(v):
    return v & 0xFF


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v > 0x7FFF else v


def u16(v):
    return v & 0xFFFF


def weapon_type(id_):
    if id_ < 0:
        return -1
    t = ITEM[id_][0]
    return WEAPON_TYPE_TAB[t] if t <= 0x10 else -1


def cat_of(id_):
    d = u8(ITEM[id_][0] - 0x12)
    return s8(INVEN_CAT_TAB[d]) if d <= 0xA else 0


def mirror_mvitem(kind, idx, ids3, ids4, subv, v12, recid, recsub,
                  recv12, imax, icur, iids):
    tab3 = [(i, u16(subv), u8(v12)) for i in ids3] + \
           [(0, 0, 0)] * (0x100 - len(ids3))
    tab4 = [(i, u16(subv), u8(v12)) for i in ids4] + \
           [(0, 0, 0)] * (0x100 - len(ids4))
    scratch = (u16(recid), u16(recsub), u8(recv12))
    inv = [[0xFFFF] * n for n in SLOTS]
    qb = [[0xFF] * n for n in SLOTS]        # byte +0x12 de cada slot
    for t in range(3):
        for j, iid in enumerate(iids[t]):
            inv[t][j] = u16(iid)            # count +2 = 0 (CLI)
    cur = [u8(c) for c in icur]
    maxs = [u8(m) for m in imax]
    a58 = ("s", scratch)

    k = s8(u8(kind))
    tab = tab3 if k == 3 else tab4 if k == 4 else None
    if k in (3, 4):
        a58 = ("t", idx)
        rec = tab[idx] if 0 <= idx < 0x100 else None
    else:
        rec = scratch
    ret = 0
    if rec is not None:
        id_ = s16(rec[0])
        sub = u16(rec[1])
        t = cat_of(id_)
        if t in (0, 1, 2) and \
                _check_full(id_, sub, inv[t], cur[t], maxs[t]) == 2:
            e = -1
            for i in range(s8(maxs[t])):
                if s16(inv[t][i]) < 0:
                    e = i
                    break
            if e >= 0:
                if weapon_type(id_) == -1:
                    inv[t][e] = u16(id_)    # setItem: id en +0
                    qb[t][e] = ITEM[id_][2]     # f_12 = ITEM_DATA b1
                else:
                    # rama weapon: setItemLevel @0x63bb0 escribe id en +0 y
                    # +0x12 = param_3 (rec[2]); overwrite solo si subtipo > 2
                    # o checkEquipItem == 0. Unico weapon del test: id 0
                    # (subtipo 0, checkEquipItem != 0) -> queda param_3.
                    inv[t][e] = u16(id_)
                    qb[t][e] = u8(rec[2])
                if k == 3:
                    inv[t][e] = u16(tab3[idx][0])
                    qb[t][e] = tab3[idx][2]     # memcpy: +0x12 = v12
                elif k == 4:
                    inv[t][e] = u16(tab4[idx][0])
                    qb[t][e] = tab4[idx][2]
                cur[t] = u8(cur[t] + 1)
                ret = 1

    out = {"ret": ret,
           "rec0": tab3[idx][0] if a58[0] == "t" and k == 3 else
                   tab4[idx][0] if a58[0] == "t" else a58[1][0],
           "cnt0": cur[0], "cnt1": cur[1], "cnt2": cur[2],
           "inv0": inv[0][:maxs[0]], "inv1": inv[1][:maxs[1]],
           "inv2": inv[2][:maxs[2]]}
    for t in range(3):
        out["q%d" % t] = [qb[t][s] for s in (0, 1)]
    return out


def _check_full(id_, count, arr, cur, maxv):
    b5 = s8(ITEM[id_][1])
    cap = s8(maxv)
    used = s8(cur)
    if b5 == 0:
        if used != cap:
            return 2
        num = sum(1 for i in range(cap) if s16(arr[i]) == s16(id_))
        cnt = 0                             # counts del CLI: provistos 0
        libre = 0x32 * num - cnt
        return 3 if libre < count else 2
    return 3 if used + count > cap else 2


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "mvitem"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        for tok in line.split():
            k, _, v = tok.partition("=")
            if k in ("ret", "rec0", "cnt0", "cnt1", "cnt2"):
                got[k] = int(v)
            elif k in ("inv0", "inv1", "inv2"):
                got[k] = [int(x) for x in v.split(",")] if v else []
            elif k in ("q0", "q1", "q2"):
                got[k] = [int(x) for x in v.split(",")]
    return got


CASES = []


def case(name, **kw):
    kw.setdefault("kind", 3)
    kw.setdefault("idx", 0)
    kw.setdefault("ids3", [])
    kw.setdefault("ids4", [])
    kw.setdefault("subv", 0)
    kw.setdefault("v12", 0)
    kw.setdefault("recid", 0)
    kw.setdefault("recsub", 0)
    kw.setdefault("recv12", 0)
    kw.setdefault("imax", [0, 0, 0])
    kw.setdefault("icur", [0, 0, 0])
    kw.setdefault("iids", [[], [], []])
    CASES.append((name, kw))


def main():
    case("k3_main_ok", ids3=[706], v12=3, imax=[10, 0, 0])
    case("k3_idx2", idx=2, ids3=[700, 706, 706], imax=[5, 0, 0])
    case("k3_stuff", ids3=[713], imax=[0, 5, 0], icur=[0, 2, 0],
         iids=[[], [700, 700], []])
    case("k3_card", ids3=[644], subv=1, imax=[0, 0, 4], icur=[0, 0, 3])
    case("k3_full_card", ids3=[644], subv=1, imax=[0, 0, 4],
         icur=[0, 0, 4])
    case("k3_full_stack", ids3=[706], imax=[3, 0, 0], icur=[3, 0, 0])
    case("k3_full_stack_c1", ids3=[706], subv=1, imax=[3, 0, 0],
         icur=[3, 0, 0])
    case("k4_idx1", kind=4, idx=1, ids4=[700, 706], imax=[10, 0, 0])
    case("k_other_scratch", kind=9, recid=713, recv12=2,
         imax=[0, 5, 0])
    case("k_zero_kind", kind=0, recid=700, imax=[10, 0, 0])
    case("k_nofind", ids3=[700], imax=[4, 0, 0], icur=[3, 0, 0],
         iids=[[700, 700, 700, 700], [], []])
    case("k_weapon", kind=9, recid=0, recv12=5, imax=[2, 0, 0])
    case("k3_implicit_rec", idx=3, ids3=[700], imax=[10, 0, 0])
    case("k3_idx_wrap", idx=0x80, imax=[10, 0, 0])
                                            # rec implicito (0,0,0);
                                            # tab de 0x100 records
    case("k3_zeromax", ids3=[700], imax=[0, 0, 0], icur=[0, 0, 0])
                                            # find_empty con cap 0 -> -1

    fails = 0
    for name, kw in CASES:
        exp = mirror_mvitem(**kw)
        args = ["kind=%d" % kw["kind"], "idx=%d" % kw["idx"],
                "subv=%d" % kw["subv"], "v12=%d" % kw["v12"],
                "recid=%d" % kw["recid"], "recsub=%d" % kw["recsub"],
                "recv12=%d" % kw["recv12"]]
        if kw["ids3"]:
            args.append("ids3=" + ",".join(str(v)
                                           for v in kw["ids3"]))
        if kw["ids4"]:
            args.append("ids4=" + ",".join(str(v)
                                           for v in kw["ids4"]))
        for t in range(3):
            args.append("imax%d=%d" % (t, kw["imax"][t]))
            args.append("icur%d=%d" % (t, kw["icur"][t]))
            if kw["iids"][t]:
                args.append("iids%d=%s" % (
                    t, ",".join(str(v) for v in kw["iids"][t])))
        got = run_c(args)
        bad = [k for k in ("ret", "rec0", "cnt0", "cnt1", "cnt2",
                           "inv0", "inv1", "inv2", "q0", "q1", "q2")
               if got.get(k) != exp[k]]
        if bad:
            fails += 1
            print("FALLA %s: %s" % (name, ",".join(bad)))
            for k in bad:
                print("  exp %s=%r got %s=%r" % (k, exp[k], k,
                                                 got.get(k)))
        else:
            print("ok %s" % name)
    if fails:
        print("FALLAN %d/%d" % (fails, len(CASES)))
        return 1
    print("MVITEM: %d/%d casos verdes" % (len(CASES) - fails,
                                          len(CASES)))
    return 0


if __name__ == "__main__":
    sys.exit(main())
