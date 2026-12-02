#!/usr/bin/env python3
"""Golden u25 - utilidades A2 TIENDA/ALQUIMIA/CRAFT.

isRecipeAll @ELF 0x64fc0, initUsingCrystalSlotInfo @0x65004,
getCrystalSocketCount @0x6436c, shopItemReset @0x65f00,
getItemIdInShop @0x65dd0. Espejo Python independiente de los
observables; citas asm en port/src/shop.h (u25).
"""
import subprocess
import sys
import os

BIN = os.path.join(os.path.dirname(__file__), "..", "port", "build",
                   "paperdoll")


def s8(v):
    v &= 0xff
    return v - 0x100 if v > 0x7f else v


def s16(v):
    v &= 0xffff
    return v - 0x10000 if v > 0x7fff else v


def run_cli(args):
    r = subprocess.run([BIN, "x", "shop", "a2"] + args,
                       capture_output=True, text=True)
    if r.returncode != 0:
        raise AssertionError("CLI fallo: %s %s" % (r.returncode, r.stderr))
    o = {}
    for line in r.stdout.splitlines():
        for tok in line.split():
            if "=" in tok:
                k, v = tok.split("=", 1)
                if "," in v:
                    o[k] = tuple(int(x) for x in v.split(","))
                else:
                    o[k] = int(v)
    return o


def m_ira(tab):
    if tab is None:
        return 0
    for i in range(0x1e):
        if tab[i] == 0:
            return 0
    return 1


def m_gcsc(db, item):
    if item is None or db is None:
        return -1
    ident = s16(item[0])
    if db[ident * 9] > 0x10:
        return -1
    n = s8(item[4])
    cnt = 0
    for i in range(n):
        gem = s16(item[6 + 2 * i] | (item[7 + 2 * i] << 8))
        cnt += 1 if gem >= 0 else 0
    return cnt


def m_sir(na, nb, ra, rb):
    out_a = [s16(ra[i]) if i < len(ra) else 0 for i in range(8)]
    out_b = [s16(rb[i]) if i < len(rb) else 0 for i in range(8)]
    for i in range(na):
        out_a[i] = -1
    for i in range(nb):
        out_b[i] = -1
    return 0, 0, out_a, out_b


def m_giis(p0, p1, base, db, y, rnd):
    ri = [0]

    def rnd_h(_n):
        v = rnd[ri[0]] if ri[0] < len(rnd) else 0
        ri[0] += 1
        return v

    if p0 < 0:
        return -1
    ident = s16(base)
    q = int(ident / 15)
    r4 = (q + 1) * 15
    r7 = r4 + rnd_h(7)
    r6b = rnd_h(2)
    if r7 > 0x63:
        r7 = 0x63
        r4 = 0x5a
    else:
        r4 = int(ident / 15) * 15 - r6b - 2
        if r4 == -1:
            r4 = 0
    yfull = list(y) + [0] * (868 - len(y))

    def win(i):
        v = s16(yfull[i])
        return r4 <= v <= r7

    count = 0
    for i in range(868):
        if db[i * 9] == p0 and db[i * 9 + 1] == p1 and win(i):
            count += 1
    if count == 0:
        return -1
    target = rnd_h(s16(count)) + 1
    seen = 0
    for i in range(868):
        if db[i * 9] == p0 and db[i * 9 + 1] == p1 and win(i):
            seen += 1
            if s16(seen) == s16(target):
                return s16(i)
    return -1


def rec_bytes(spec):
    """rec=id,n,gem0,gem1,... -> bytes de un record 0x6a."""
    b = [0] * 0x6a
    ident, n = spec[0], spec[1]
    b[0] = ident & 0xff
    b[1] = (ident >> 8) & 0xff
    b[4] = n & 0xff
    for j, g in enumerate(spec[2:]):
        b[6 + 2 * j] = g & 0xff
        b[7 + 2 * j] = (g >> 8) & 0xff
    return b


def m_cext(spec, iptr):
    """crystalExtractSelect @0x2b754."""
    b = rec_bytes(spec)
    pit = []
    for i in range(s8(b[4])):
        gem = s16(b[6 + 2 * i] | (b[7 + 2 * i] << 8))
        if gem >= 0:
            pit.append(gem)
            b[6 + 2 * i] = 0xff
            b[7 + 2 * i] = 0xff
    ident = s16(iptr & 0xffff)
    return {"pit": (len(pit), pit[-1] if pit else 0),
            "rifn": (1, ident, 1),
            "rci": (0, 0),
            "rms": (0, 0),
            "spif": (1, 0, 0x75d0a, 0xfff9d7, 1),
            "play": 0x1b,
            "gem": tuple(s16(b[6 + 2 * j] | (b[7 + 2 * j] << 8))
                         for j in range(8))}


def m_ceps(spec, epsel, c, ctab):
    """crystalEquipPopupSelect @0x2b7d0."""
    b = rec_bytes(spec)
    equip = s8(epsel) == 1
    rci = (0, 0)
    spif = (0, 0, 0, 0, 0)
    for i in range(s8(b[4])):
        gem = s16(b[6 + 2 * i] | (b[7 + 2 * i] << 8))
        if gem < 0:
            if ctab is None:
                continue
            cid = s16(ctab[s8(c)] if 0 <= s8(c) < len(ctab) else 0)
            b[6 + 2 * i] = cid & 0xff
            b[7 + 2 * i] = (cid >> 8) & 0xff
            rci = (1, cid)
            spif = (1, 0, 0x75d17, 0xfff9d7, 1)
            break
    return {"pit": (0, 0),
            "rifn": (0, 0, 0),
            "rci": rci,
            "rms": (1, 1) if equip else (0, 0),
            "spif": spif,
            "play": 0x1b,
            "gem": tuple(s16(b[6 + 2 * j] | (b[7 + 2 * j] << 8))
                         for j in range(8))}


def uib(x, y, bx, by, bw, bh):
    """closePointToRect @0x22fac (espejo de shop_touch_in_box)."""
    if bx > x:
        return 0
    if x > bx + bw:
        return 0
    if by > y:
        return 0
    lo = ((y & 0xffffffff) >> 31) & 1
    t = 0xffffffff if (((by + bh) & 0xffffffff) >> 31) else 0
    cy = 1 if ((by + bh) & 0xffffffff) >= (y & 0xffffffff) else 0
    t = (t + lo + cy) & 0xffffffff
    return t & 0xff


def chk_equip(t):
    """checkEquipItem @0x63b3c: (u8)t <= 0x10 -> 1."""
    return 1 if (t & 0xff) <= 0x10 else 0


def rec_usable(db, rec):
    """helper @0x64320: id valido + tipo equipable + socket vacio."""
    if rec is None:
        return 0
    ident = s16(rec[0] | (rec[1] << 8))
    if ident < 0:
        return 0
    if db is None:
        return 0
    if chk_equip(db[ident * 9]) == 0:
        return 0
    n = s8(rec[4])
    for j in range(n):
        gem = s16(rec[6 + 2 * j] | (rec[7 + 2 * j] << 8))
        if gem < 0:
            return 1
    return 0


ZERO27 = {"spt": (0, 0), "state": 0, "cnt": 0, "size": 0,
          "bufa": 0, "bufb": 0, "list": (0,) * 8, "conf": 0,
          "fti": 0, "gil": (0, 0), "pt": 0, "rect": 0, "play": 0,
          "ea4f": 0}


def m_ceqt(tx, ty, press, area, recs, db, conf=0):
    """crystalEqupInvenQuestionPopupTouch @0x2ad0c."""
    out = dict(ZERO27)
    out["conf"] = conf
    if press:
        return out
    if area is None:
        return out
    (a2, a3, a4, a8, a9, aa, ab, ac, ad) = area
    out["rect"] = 0
    if uib(tx, ty, a8, a9, ac, ad):
        out["rect"] = 1
        # bloque REBUILD
        out["fti"] = 1
        out["ea4f"] = 0
        out["size"] = 0x70
        lst = [0xff] * 0x70
        cnt = 0
        for i in range(8):
            if rec_usable(db, recs[i]):
                lst[cnt] = i
                cnt = (cnt + 1) & 0xff
        out["cnt"] = cnt
        out["bufa"] = 1
        out["bufb"] = 1
        out["list"] = tuple(lst[:8])
        out["pt"] = 8
        out["spt"] = (1, 0x11)
        out["state"] = 1
        return out
    out["rect"] = 1
    if uib(tx, ty, aa, ab, ac, ad):
        out["rect"] = 2
        out["gil"] = (1, 0xb)
        out["spt"] = (1, 0x11)
        out["state"] = 2
        return out
    out["rect"] = 2
    if uib(tx, ty, a2 + a4 - 0x19, a3 + 8, 0x28, 0x28):
        out["spt"] = (1, 0)
        out["play"] = 0x1c
    out["rect"] = 3
    return out


def m_ceqk(bkey, key, recs, db, conf=0):
    """crystalEqupInvenQuestionPopupKey @0x2ae4c."""
    out = dict(ZERO27)
    out["conf"] = conf
    if bkey == 0:
        return out
    if key in (0x34, 0x36, -3, -4):
        out["conf"] = conf ^ 1
        return out
    if key in (0x35, -5):
        if conf != 0:
            if conf != 1:
                return out
            out["gil"] = (1, 0xb)
            out["spt"] = (1, 0x11)
            out["state"] = 2
            return out
        out["fti"] = 1
        out["ea4f"] = 0
        out["size"] = 0x70
        lst = [0xff] * 0x70
        cnt = 0
        for i in range(8):
            if rec_usable(db, recs[i]):
                lst[cnt] = i
                cnt = (cnt + 1) & 0xff
        out["cnt"] = cnt
        out["bufa"] = 1
        out["bufb"] = 1
        out["list"] = tuple(lst[:8])
        out["pt"] = 8
        out["spt"] = (1, 0x11)
        out["state"] = 1
        return out
    if key in (0x30, -0x10):
        out["spt"] = (1, 0)
    return out


def mk_db(matches):
    db = [0] * (868 * 9)
    for i, (p0, p1) in matches:
        db[i * 9] = p0
        db[i * 9 + 1] = p1
    return db


def flat(v):
    return ",".join(str(x) for x in v)


CASES = [
    ("ira_all", ["mode=ira", "tab=" + flat([1] * 30)], dict(
        mode="ira", tab=[1] * 30)),
    ("ira_zero0", ["mode=ira", "tab=0,1,2"], dict(
        mode="ira", tab=[0, 1, 2])),
    ("ira_zero_last", ["mode=ira", "tab=" + flat([2] * 29 + [0])], dict(
        mode="ira", tab=[2] * 29 + [0])),
    ("ira_notab", ["mode=ira"], dict(mode="ira", tab=None)),
    ("icsi", ["mode=icsi"], dict(mode="icsi")),
    ("gcsc_null", ["mode=gcsc"], dict(mode="gcsc", db=None, item=None)),
    ("gcsc_dbhi", ["mode=gcsc", "item=7,3,5,-1,-1",
                   "db=" + flat([0] * 63 + [17])], dict(
        mode="gcsc", db=[0] * 63 + [17],
        item=[7, 0, 0, 0, 3, 0, 5, 0, 0xff, 0xff, 0, 0])),
    ("gcsc_edge", ["mode=gcsc", "item=7,3,5,-1,0",
                   "db=" + flat([0] * 63 + [16])], dict(
        mode="gcsc", db=[0] * 63 + [16],
        item=[7, 0, 0, 0, 3, 0, 5, 0, 0xff, 0xff, 0, 0])),
    ("gcsc_full", ["mode=gcsc", "item=7,3,5,6,7",
                   "db=" + flat([0] * 63 + [16])], dict(
        mode="gcsc", db=[0] * 63 + [16],
        item=[7, 0, 0, 0, 3, 0, 5, 0, 6, 0, 7, 0])),
    ("gcsc_zero_gem", ["mode=gcsc", "item=7,3,0,-1,2",
                       "db=" + flat([0] * 63 + [1])], dict(
        mode="gcsc", db=[0] * 63 + [1],
        item=[7, 0, 0, 0, 3, 0, 0, 0, 0xff, 0xff, 2, 0])),
    ("gcsc_sockets0", ["mode=gcsc", "item=7,0",
                       "db=" + flat([0] * 63 + [1])], dict(
        mode="gcsc", db=[0] * 63 + [1], item=[7, 0, 0, 0, 0])),
    ("sir_basic", ["mode=sir", "na=3", "nb=2", "ra=1,2,3,4,5",
                   "rb=9,8,7"], dict(mode="sir", na=3, nb=2,
                                     ra=[1, 2, 3, 4, 5], rb=[9, 8, 7])),
    ("sir_zero", ["mode=sir", "ra=1,2", "rb=3"], dict(
        mode="sir", na=0, nb=0, ra=[1, 2], rb=[3])),
    # --- u26: popups crystal-equip ---
    ("cext_basic", ["mode=cext", "rec=5,3,11,-1,22,-1,33", "idx=1",
                    "iptr=5"], dict(mode="cext",
                                    spec=[5, 3, 11, -1, 22, -1, 33],
                                    iptr=5)),
    ("cext_none", ["mode=cext", "rec=5,2,-1,-1", "iptr=9"], dict(
        mode="cext", spec=[5, 2, -1, -1], iptr=9)),
    ("cext_zero_gem", ["mode=cext", "rec=5,2,0,-1", "iptr=1"], dict(
        mode="cext", spec=[5, 2, 0, -1], iptr=1)),
    ("cext_n0", ["mode=cext", "rec=5,0", "iptr=1"], dict(
        mode="cext", spec=[5, 0], iptr=1)),
    ("cext_negid", ["mode=cext", "rec=5,1,7", "iptr=-3"], dict(
        mode="cext", spec=[5, 1, 7], iptr=-3)),
    ("ceps_fill", ["mode=ceps", "rec=7,3,-1,-1,-1", "epsel=0", "c=2",
                   "ctab=101,102,103"], dict(mode="ceps",
                                             spec=[7, 3, -1, -1, -1],
                                             epsel=0, c=2,
                                             ctab=[101, 102, 103])),
    ("ceps_full", ["mode=ceps", "rec=7,2,5,6", "epsel=0", "c=0",
                   "ctab=50"], dict(mode="ceps", spec=[7, 2, 5, 6],
                                    epsel=0, c=0, ctab=[50])),
    ("ceps_second", ["mode=ceps", "rec=7,3,5,-1,-1", "epsel=0", "c=0",
                     "ctab=77"], dict(mode="ceps",
                                      spec=[7, 3, 5, -1, -1],
                                      epsel=0, c=0, ctab=[77])),
    ("ceps_equip", ["mode=ceps", "rec=7,3,-1,8,-1", "epsel=1", "c=1",
                    "ctab=201,202"], dict(mode="ceps",
                                          spec=[7, 3, -1, 8, -1],
                                          epsel=1, c=1,
                                          ctab=[201, 202])),
    ("ceps_equip_noctab", ["mode=ceps", "rec=7,2,-1,-1", "epsel=1"],
     dict(mode="ceps", spec=[7, 2, -1, -1], epsel=1, c=0, ctab=None)),
    # --- u27: crystalEqupInvenQuestionPopup touch/key ---
]

def split_recs(flat_bytes):
    return [flat_bytes[i * 0x6a:(i + 1) * 0x6a]
            for i in range(8)]


def mk_flat_recs(*specs):
    b = []
    for sp in specs:
        r = rec_bytes(sp) if sp else [0] * 0x6a
        b += r
    return b

U27_DB = [0] * 900
U27_DB[7 * 9] = 3          # tipo 3 (<= 0x10: equipable)
U27_DB[9 * 9] = 0x20       # tipo 0x20 (> 0x10: NO equipable)
U27_DB[11 * 9] = 1         # tipo 1 (equipable, sockets llenos)
U27_ARG = "db=" + flat(U27_DB)
R_OK = [7, 2, -1, -1]      # id 7, 2 sockets vacios -> usable
R_FULL = [9, 1, 5]         # tipo 0x20 -> falla check tipo
R_FULL_OK = [11, 1, 5]     # tipo OK pero sin socket vacio -> 0
R_NOID = [-1, 2, -1, -1]   # id -1 -> early return 0
RECS_OK = mk_flat_recs(R_OK, R_FULL, R_FULL_OK, R_NOID) + [0] * (4 * 0x6a)
RECS_ARG = "erecs=" + flat(RECS_OK)
AREA_ARG = "area=10,20,30,100,200,120,220,40,30"

CASES += [
    ("ceqt_press", ["mode=ceqt", "tx=50", "ty=60", "press=1",
                    AREA_ARG, RECS_ARG, U27_ARG], dict(
        mode="ceqt", tx=50, ty=60, press=1,
        area=[10, 20, 30, 100, 200, 120, 220, 40, 30],
        recs=RECS_OK, db=U27_DB)),
    ("ceqt_regionA", ["mode=ceqt", "tx=110", "ty=210", AREA_ARG,
                      RECS_ARG, U27_ARG], dict(
        mode="ceqt", tx=110, ty=210, press=0,
        area=[10, 20, 30, 100, 200, 120, 220, 40, 30],
        recs=RECS_OK, db=U27_DB)),
    ("ceqt_regionB", ["mode=ceqt", "tx=130", "ty=230", AREA_ARG,
                      RECS_ARG, U27_ARG], dict(
        mode="ceqt", tx=130, ty=230, press=0,
        area=[10, 20, 30, 100, 200, 120, 220, 40, 30],
        recs=RECS_OK, db=U27_DB)),
    ("ceqt_regionC", ["mode=ceqt", "tx=20", "ty=40", AREA_ARG,
                      RECS_ARG, U27_ARG], dict(
        mode="ceqt", tx=20, ty=40, press=0,
        area=[10, 20, 30, 100, 200, 120, 220, 40, 30],
        recs=RECS_OK, db=U27_DB)),
    ("ceqt_miss", ["mode=ceqt", "tx=500", "ty=500", AREA_ARG,
                   RECS_ARG, U27_ARG], dict(
        mode="ceqt", tx=500, ty=500, press=0,
        area=[10, 20, 30, 100, 200, 120, 220, 40, 30],
        recs=RECS_OK, db=U27_DB)),
    ("ceqt_nodb", ["mode=ceqt", "tx=110", "ty=210", AREA_ARG,
                   RECS_ARG], dict(
        mode="ceqt", tx=110, ty=210, press=0,
        area=[10, 20, 30, 100, 200, 120, 220, 40, 30],
        recs=RECS_OK, db=None)),
    ("ceqk_toggle", ["mode=ceqk", "bkey=1", "key=0x34"], dict(
        mode="ceqk", bkey=1, key=0x34, recs=RECS_OK, db=U27_DB)),
    ("ceqk_toggle36", ["mode=ceqk", "bkey=1", "key=0x36"], dict(
        mode="ceqk", bkey=1, key=0x36, recs=RECS_OK, db=U27_DB)),
    ("ceqk_rebuild", ["mode=ceqk", "bkey=1", "key=0x35", RECS_ARG,
                      U27_ARG], dict(
        mode="ceqk", bkey=1, key=0x35, recs=RECS_OK, db=U27_DB)),
    ("ceqk_rebuild_c1", ["mode=ceqk", "bkey=1", "key=0x35", "conf=1"],
     dict(mode="ceqk", bkey=1, key=0x35, recs=RECS_OK, db=U27_DB,
          conf=1)),
    ("ceqk_rebuild_c2", ["mode=ceqk", "bkey=1", "key=0x35", "conf=2"],
     dict(mode="ceqk", bkey=1, key=0x35, recs=RECS_OK, db=U27_DB,
          conf=2)),
    ("ceqk_accept", ["mode=ceqk", "bkey=1", "key=0x30"], dict(
        mode="ceqk", bkey=1, key=0x30, recs=RECS_OK, db=U27_DB)),
    ("ceqk_acceptneg", ["mode=ceqk", "bkey=1", "key=-16"], dict(
        mode="ceqk", bkey=1, key=-0x10, recs=RECS_OK, db=U27_DB)),
    ("ceqk_gate0", ["mode=ceqk", "bkey=0", "key=0x35", RECS_ARG,
                    U27_ARG], dict(
        mode="ceqk", bkey=0, key=0x35, recs=RECS_OK, db=U27_DB)),
    ("ceqk_other", ["mode=ceqk", "bkey=1", "key=7"], dict(
        mode="ceqk", bkey=1, key=7, recs=RECS_OK, db=U27_DB)),
]

DB2 = mk_db([(5, (3, 4)), (9, (3, 4))])
DB2_ARG = "db=" + flat(DB2)
DB1 = mk_db([(5, (3, 4))])
DB1_ARG = "db=" + flat(DB1)

CASES += [
    ("giis_neg", ["mode=giis", "p0=-1", "p1=0"], dict(
        mode="giis", p0=-1, p1=0, base=0, db=[], y=[], rnd=[])),
    ("giis_miss", ["mode=giis", "p0=9", "p1=9", "base=30", DB2_ARG,
                   "y=30,40"], dict(mode="giis", p0=9, p1=9, base=30,
                                    db=DB2, y=[30, 40], rnd=[])),
    ("giis_win_hi", ["mode=giis", "p0=3", "p1=4", "base=30", DB1_ARG,
                     "y=50"], dict(mode="giis", p0=3, p1=4, base=30,
                                   db=DB1, y=[50], rnd=[])),
    ("giis_win_lo", ["mode=giis", "p0=3", "p1=4", "base=30", DB1_ARG,
                     "y=27"], dict(mode="giis", p0=3, p1=4, base=30,
                                   db=DB1, y=[27], rnd=[])),
    ("giis_pick1", ["mode=giis", "p0=3", "p1=4", "base=30", DB2_ARG,
                    "y=30,40", "rnd=0,0,0"], dict(
        mode="giis", p0=3, p1=4, base=30, db=DB2, y=[30, 40],
        rnd=[0, 0, 0])),
    ("giis_pick2", ["mode=giis", "p0=3", "p1=4", "base=30", DB2_ARG,
                    "y=30,40", "rnd=0,0,1"], dict(
        mode="giis", p0=3, p1=4, base=30, db=DB2, y=[30, 40],
        rnd=[0, 0, 1])),
    ("giis_r6b", ["mode=giis", "p0=3", "p1=4", "base=0", DB1_ARG,
                  "y=5", "rnd=0,1,0"], dict(
        mode="giis", p0=3, p1=4, base=0, db=DB1, y=[5], rnd=[0, 1, 0])),
    ("giis_cap", ["mode=giis", "p0=3", "p1=4", "base=100", DB2_ARG,
                  "y=95,100,99", "rnd=0,0,0"], dict(
        mode="giis", p0=3, p1=4, base=100, db=DB2, y=[95, 100, 99],
        rnd=[0, 0, 0])),
    ("giis_idneg", ["mode=giis", "p0=3", "p1=4", "base=0xfff1", DB1_ARG,
                    "y=-10", "rnd=0,0,0"], dict(
        mode="giis", p0=3, p1=4, base=0xfff1, db=DB1, y=[-10],
        rnd=[0, 0, 0])),
]



ZERO28 = {"sel": 0, "rect": 0, "goa": (0, 0, 0), "gsus": (0, 0, 0),
          "sgps": (0, 0), "sps": (0, 0, 0), "cigm": (0, 0, 0),
          "spif": (0, 0), "ga": 0, "gb": 0}
U28_STRS = [0x7593a, 0x75958, 0x75976, 0x75994, 0x759b2, 0x759d1]
U28_BTN = [40, 40, 0, 100, 100, 0, 0, 80, 60]
U28_BTN_ARG = "btn=40,40,0,100,100,0,0,80,60"


def m_gemt(tx, ty, press, btn, box, money, prices, strs, a190,
           ga, gb, g10, sel0):
    """gemShopTouch @0x3fe44."""
    out = dict(ZERO28)
    out["ga"], out["gb"] = ga, gb
    if press:
        return out
    bw = btn[0] if btn else 0
    bh = btn[1] if btn else 0
    x0 = btn[3] if btn else 0
    y0 = btn[4] if btn else 0
    cw = btn[7] if btn else 0
    ch = btn[8] if btn else 0
    idx = 0
    while True:
        bx = x0 + (idx & 1) * (bw + (cw >> 1))
        by = y0 + (idx >> 1) * ch
        if uib(tx, ty, bx, by, bw, bh):
            out["sel"] = idx
            out["rect"] = idx + 1
            if money + prices[idx] > 0x3e8:
                out["spif"] = (1, 0x76692)
                return out
            out["goa"] = (1, strs[idx], idx)
            return out
        if idx == 5:
            break
        idx += 1
    out["rect"] = 6
    b0 = box[0] if box else 0
    b8 = box[2] if box else 0
    if uib(tx, ty, a190 - 0x1f, 0, 0x1f, 0x1f):
        out["rect"] = 7
        a = ga - 256 if ga > 127 else ga
        b = gb - 256 if gb > 127 else gb
        if a != -1 or b != -1:
            if gb == 2:
                out["sps"] = (1, 2, 0x19)
                out["sgps"] = (1, a)
                if a == 5:
                    out["gsus"] = (1, 119, 4)
            elif b == 4:
                out["sps"] = (1, 4, 0x19)
                out["cigm"] = (1, a, 1)
        else:
            out["sps"] = (1, 2, 0x19)
            out["sgps"] = (1, 1)
        out["ga"] = out["gb"] = 255
        return out
    out["rect"] = 8
    if uib(tx, ty, (b0 >> 1) + b8 - 0x14, 0, 0xc8, 0x28) and g10 == 0:
        out["cigm"] = (1, 0x21, 1)
    return out


CASES += [
    ("gemt_press", ["mode=gemt", "tx=190", "ty=110", "press=1",
                    U28_BTN_ARG], dict(
        mode="gemt", tx=190, ty=110, press=1, btn=U28_BTN, box=None,
        money=0, prices=[0] * 6, strs=U28_STRS, a190=480, ga=0, gb=0,
        g10=0, sel0=0)),
    ("gemt_hit1", ["mode=gemt", "tx=190", "ty=110", U28_BTN_ARG,
                   "money=100", "prices=0,50,0,0,0,0"], dict(
        mode="gemt", tx=190, ty=110, press=0, btn=U28_BTN, box=None,
        money=100, prices=[0, 50, 0, 0, 0, 0], strs=U28_STRS, a190=480,
        ga=0, gb=0, g10=0, sel0=0)),
    ("gemt_hit2", ["mode=gemt", "tx=110", "ty=170", U28_BTN_ARG,
                   "money=0", "prices=0,0,7,0,0,0"], dict(
        mode="gemt", tx=110, ty=170, press=0, btn=U28_BTN, box=None,
        money=0, prices=[0, 0, 7, 0, 0, 0], strs=U28_STRS, a190=480,
        ga=0, gb=0, g10=0, sel0=0)),
    ("gemt_err", ["mode=gemt", "tx=190", "ty=110", U28_BTN_ARG,
                  "money=990", "prices=0,50,0,0,0,0"], dict(
        mode="gemt", tx=190, ty=110, press=0, btn=U28_BTN, box=None,
        money=990, prices=[0, 50, 0, 0, 0, 0], strs=U28_STRS, a190=480,
        ga=0, gb=0, g10=0, sel0=0)),
    ("gemt_hit0_strs", ["mode=gemt", "tx=110", "ty=110", U28_BTN_ARG,
                        "strs=11,22,33,44,55,66"], dict(
        mode="gemt", tx=110, ty=110, press=0, btn=U28_BTN, box=None,
        money=0, prices=[0] * 6, strs=[11, 22, 33, 44, 55, 66],
        a190=480, ga=0, gb=0, g10=0, sel0=0)),
    ("gemt_hit5", ["mode=gemt", "tx=190", "ty=230", U28_BTN_ARG,
                   "money=5", "prices=0,0,0,0,0,9"], dict(
        mode="gemt", tx=190, ty=230, press=0, btn=U28_BTN, box=None,
        money=5, prices=[0, 0, 0, 0, 0, 9], strs=U28_STRS, a190=480,
        ga=0, gb=0, g10=0, sel0=0)),
    ("gemt_corner_reset", ["mode=gemt", "tx=470", "ty=10", "ga=255",
                           "gb=255", "a190=480"], dict(
        mode="gemt", tx=470, ty=10, press=0, btn=None, box=None,
        money=0, prices=[0] * 6, strs=U28_STRS, a190=480, ga=255,
        gb=255, g10=0, sel0=0)),
    ("gemt_corner_b2a5", ["mode=gemt", "tx=470", "ty=10", "ga=5",
                          "gb=2", "a190=480"], dict(
        mode="gemt", tx=470, ty=10, press=0, btn=None, box=None,
        money=0, prices=[0] * 6, strs=U28_STRS, a190=480, ga=5, gb=2,
        g10=0, sel0=0)),
    ("gemt_corner_b2a3", ["mode=gemt", "tx=470", "ty=10", "ga=3",
                          "gb=2", "a190=480"], dict(
        mode="gemt", tx=470, ty=10, press=0, btn=None, box=None,
        money=0, prices=[0] * 6, strs=U28_STRS, a190=480, ga=3, gb=2,
        g10=0, sel0=0)),
    ("gemt_corner_b4", ["mode=gemt", "tx=470", "ty=10", "ga=7", "gb=4",
                        "a190=480"], dict(
        mode="gemt", tx=470, ty=10, press=0, btn=None, box=None,
        money=0, prices=[0] * 6, strs=U28_STRS, a190=480, ga=7, gb=4,
        g10=0, sel0=0)),
    ("gemt_mid", ["mode=gemt", "tx=300", "ty=20", "box=480,0,0,0",
                  "g10=0"], dict(
        mode="gemt", tx=300, ty=20, press=0, btn=None,
        box=[480, 0, 0, 0], money=0, prices=[0] * 6, strs=U28_STRS,
        a190=480, ga=0, gb=0, g10=0, sel0=0)),
    ("gemt_mid_gate", ["mode=gemt", "tx=300", "ty=20",
                       "box=480,0,0,0", "g10=1"], dict(
        mode="gemt", tx=300, ty=20, press=0, btn=None,
        box=[480, 0, 0, 0], money=0, prices=[0] * 6, strs=U28_STRS,
        a190=480, ga=0, gb=0, g10=1, sel0=0)),
    ("gemt_miss", ["mode=gemt", "tx=800", "ty=800"], dict(
        mode="gemt", tx=800, ty=800, press=0, btn=None, box=None,
        money=0, prices=[0] * 6, strs=U28_STRS, a190=480, ga=0, gb=0,
        g10=0, sel0=0)),
]


def main():
    fails = 0
    for name, args, kw in CASES:
        out = run_cli(args)
        m = kw["mode"]
        if m == "ira":
            exp = {"r": m_ira(kw["tab"])}
        elif m == "icsi":
            exp = {"s0": -1, "s1": -1}
        elif m == "gcsc":
            exp = {"n": m_gcsc(kw["db"], kw["item"])}
        elif m == "sir":
            ca, cb, oa, ob = m_sir(kw["na"], kw["nb"], kw["ra"],
                                   kw["rb"])
            exp = {"ca": ca, "cb": cb, "ra": tuple(oa), "rb": tuple(ob)}
        elif m == "giis":
            exp = {"id": m_giis(kw["p0"], kw["p1"], kw["base"],
                                kw["db"], kw["y"], kw["rnd"])}
        elif m == "cext":
            exp = m_cext(kw["spec"], kw["iptr"])
        elif m == "ceps":
            exp = m_ceps(kw["spec"], kw["epsel"], kw["c"], kw["ctab"])
        elif m == "ceqt":
            exp = m_ceqt(kw["tx"], kw["ty"], kw["press"], kw["area"],
                         split_recs(kw["recs"]), kw["db"])
        elif m == "gemt":
            exp = m_gemt(kw["tx"], kw["ty"], kw["press"], kw["btn"],
                         kw["box"], kw["money"], kw["prices"],
                         kw["strs"], kw["a190"], kw["ga"], kw["gb"],
                         kw["g10"], kw["sel0"])
        else:
            exp = m_ceqk(kw["bkey"], kw["key"],
                         split_recs(kw["recs"]), kw["db"],
                         kw.get("conf", 0))
        if m in ("cext", "ceps") and exp["rms"][0]:
            assert out["rms"][1] > 0, "rms: puntero de unidad nulo"
            exp["rms"] = (1, out["rms"][1])
        if out != exp:
            fails += 1
            print("FALLA %s" % name)
            print("  args=%s" % " ".join(args))
            print("  exp=%s" % exp)
            print("  got=%s" % out)
    print("%d/%d OK" % (len(CASES) - fails, len(CASES)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
