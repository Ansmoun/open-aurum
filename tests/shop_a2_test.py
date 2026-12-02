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
        else:
            exp = m_ceps(kw["spec"], kw["epsel"], kw["c"], kw["ctab"])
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
