#!/usr/bin/env python3
"""Golden de handleForge @ELF 0x41d30..0x41f40 (Ghidra 0x51d30; u24).

Espejo Python INDEPENDIENTE del port port/src/shop.c (shop_handle_forge +
shop_get_item_select_index). Cada caso compara los observables del
dispatcher contra el run del binario (modo CLI 'shop hforge').

Fuente: desensamblado capstone (docs/contract_shop.md SS25 +
port/src/shop.h). Convenciones clave:
  - state = (s8)*(u8*)0x10e9d1; guard UNSIGNED cmp #5; bls (negativo ->
    EXIT). Switch __gnu_thumb1_case_uhi, tabla @0x41d4a: 0 soketting,
    1 inchant, 2 crystalCraft, 3 equipCraft, 4 return, 5 melting.
  - type 0x13 -> bloque comun @0x41ece: disp/dispt/dispk + getItemSel-
    ectIndex (=(s16)0x10eafe); idx < 0 -> EXIT; si no: 0x10e9d0 =
    tab[(s8)0x10ea4f] (tab = *(int*)0x11c948; NULL -> 0, sustitucion),
    0x10ea3d = 1, setPopupType(0), fti, play(0x1b,0).
  - type 0x14 -> (s16)0x10ea54 vs 0x83/0x84/0x8b/0x8c/0x8a segun estado;
    coincide -> drawProcessItem(screen_a-0x5a, screen_b-0x29).
  - type 0 -> touch+key del estado (inertes en el CLI); crystal/equip
    anaden drawCancelButton (dcb). Otro type -> drawBasePopup (dbp).
  - type 0x15 (solo 2/3): craftItemPopupKey = qkey != 0 && (s8)ede0==0;
    getCheckCraftCrystal((s8)0x10ea3d) (el original usa el check de
    crystal en AMBAS ramas: quirk); crystal: chk != 0 -> setPopupType
    (0x14) + 0x10ea54 = 0x8b + 0x106754 = 0. equip: itemlist[idx] == 0
    -> EXIT (NULL -> continua, sustitucion); id = (s16)recs[idx] (NULL
    -> 0); checkFullInven == 2 -> confirm con 0x8c; otro -> spif(0,-1,
    "KEY_STR_1989" @0x7616a, 0xf03300, -1, 1).
  - El espejo NO replica los draws ni los touch/key de cada estado (el
    CLI los deja inertes con hooks sin cablear); compara solo los
    observables del dispatcher (contadores + mutaciones de estado).
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

SPIF_MSG = 0x7616A          # "KEY_STR_1989" @0x7616a
SPIF_C = 0xF03300


def s8(v):
    v &= 0xff
    return v - 256 if v > 127 else v


def s16(v):
    v &= 0xffff
    return v - 0x10000 if v >= 0x8000 else v


def parse_list(s):
    return [int(x, 0) & 0xff for x in s.split(",")] if s else None


def parse_recs(s):
    return [int(x, 0) & 0xffff for x in s.split(",")] if s else None


def mirror(state, type_, pid, cur, a4f, e9d0, ispi, ede0, sa, sb,
           tab, chk, ilist, recs, qkey, full):
    o = {"ret": type_, "state": state & 0xff, "pid": pid & 0xffff,
         "cur": cur & 0xff, "e9d0": e9d0 & 0xff, "c754": 0,
         "spt": (0, 0), "spif": (0, 0, 0, 0, 0, 0), "play": (0, 0, 0),
         "dbp": 0, "disp": 0, "dispt": 0, "dispk": 0, "fti": 0,
         "dpro": (0, 0, 0), "dcb": 0}
    st = s8(state)
    if st < 0 or st > 5:
        return o

    def item_select():
        o["disp"] = o["dispt"] = o["dispk"] = 1
        idx = s16(ispi)
        if idx < 0:
            return
        o["e9d0"] = (tab[s8(a4f)] if tab else 0) & 0xff
        o["cur"] = 1
        o["spt"] = (1, 0)
        o["fti"] = 1
        o["play"] = (1, 0x1B, 0)

    def process_item():
        o["dpro"] = (1, sa - 0x5A, sb - 0x29)

    def craft_key():
        return qkey != 0 and s8(ede0) == 0

    if st in (0, 1, 5):
        btn = (0x83, 0x84, None, None, None, 0x8A)[st]
        if type_ == 0x13:
            item_select()
        elif type_ == 0x14:
            if s16(pid) == btn:
                process_item()
        elif type_ != 0:
            o["dbp"] = 1
    elif st == 2:
        if type_ == 0x13:
            item_select()
        elif type_ == 0x14:
            if s16(pid) == 0x8B:
                process_item()
        elif type_ == 0x15:
            if craft_key():
                idx = s8(cur)
                if (chk[idx] if chk else 0) != 0:
                    o["spt"] = (1, 0x14)
                    o["pid"] = 0x8B
                    o["c754"] = 0
        elif type_ == 0:
            o["dcb"] = 1
        else:
            o["dbp"] = 1
    elif st == 3:
        if type_ == 0x13:
            item_select()
        elif type_ == 0x14:
            if s16(pid) == 0x8C:
                process_item()
        elif type_ == 0x15:
            if craft_key():
                idx = s8(cur)
                if (chk[idx] if chk else 0) != 0:
                    if ilist is not None and ilist[idx] == 0:
                        pass
                    else:
                        rid = s16(recs[idx]) if recs else 0
                        if full == 2:
                            o["spt"] = (1, 0x14)
                            o["pid"] = 0x8C
                            o["c754"] = 0
                        else:
                            o["spif"] = (1, 0, SPIF_MSG, SPIF_C, -1, 1)
                        _ = rid
        elif type_ == 0:
            o["dcb"] = 1
        else:
            o["dbp"] = 1
    return o


def run_cli(args):
    r = subprocess.run([BIN, "x", "shop", "hforge"] + args,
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


CASES = [
    # (nombre, args CLI, dict de params del espejo)
    ("guard_hi", "state=6 type=0", dict(state=6, type_=0)),
    ("guard_neg", "state=255 type=19", dict(state=255, type_=0x13)),
    ("st4_return", "state=4 type=19", dict(state=4, type_=0x13)),
    ("st4_tick", "state=4 type=0", dict(state=4, type_=0)),
    ("sel_neg", "state=0 type=19 ispi=-1", dict(state=0, type_=0x13,
                                                ispi=-1)),
    ("sel_ok", "state=0 type=19 ispi=3 a4f=2 tab=9,8,7,6,5",
     dict(state=0, type_=0x13, ispi=3, a4f=2, tab=[9, 8, 7, 6, 5])),
    ("sel_st1", "state=1 type=19 ispi=0 a4f=0 tab=5",
     dict(state=1, type_=0x13, ispi=0, a4f=0, tab=[5])),
    ("sel_st5", "state=5 type=19 ispi=2 a4f=1 tab=0,11",
     dict(state=5, type_=0x13, ispi=2, a4f=1, tab=[0, 11])),
    ("sel_notab", "state=0 type=19 ispi=1 a4f=0",
     dict(state=0, type_=0x13, ispi=1, a4f=0)),
    ("sel_a4f_hi", "state=0 type=19 ispi=1 a4f=127 tab=" +
     ",".join(str(i % 7) for i in range(128)),
     dict(state=0, type_=0x13, ispi=1, a4f=127,
          tab=[i % 7 for i in range(128)])),
    ("proc_sok", "state=0 type=20 pid=0x83 sa=480 sb=320",
     dict(state=0, type_=0x14, pid=0x83, sa=480, sb=320)),
    ("proc_sok_miss", "state=0 type=20 pid=0x84",
     dict(state=0, type_=0x14, pid=0x84)),
    ("proc_sok_sign", "state=0 type=20 pid=0xFF83",
     dict(state=0, type_=0x14, pid=0xFF83)),
    ("proc_inc", "state=1 type=20 pid=0x84 sa=100 sb=50",
     dict(state=1, type_=0x14, pid=0x84, sa=100, sb=50)),
    ("proc_cry", "state=2 type=20 pid=0x8B",
     dict(state=2, type_=0x14, pid=0x8B)),
    ("proc_cry_miss", "state=2 type=20 pid=0x83",
     dict(state=2, type_=0x14, pid=0x83)),
    ("proc_eq", "state=3 type=20 pid=0x8C",
     dict(state=3, type_=0x14, pid=0x8C)),
    ("proc_mel", "state=5 type=20 pid=0x8A",
     dict(state=5, type_=0x14, pid=0x8A)),
    ("tick_sok", "state=0 type=0", dict(state=0, type_=0)),
    ("tick_inc", "state=1 type=0", dict(state=1, type_=0)),
    ("tick_mel", "state=5 type=0", dict(state=5, type_=0)),
    ("tick_cry", "state=2 type=0", dict(state=2, type_=0)),
    ("tick_eq", "state=3 type=0", dict(state=3, type_=0)),
    ("other_sok", "state=0 type=7", dict(state=0, type_=7)),
    ("other_mel_15", "state=5 type=21", dict(state=5, type_=0x15)),
    ("cry_ok", "state=2 type=21 qkey=1 cur=4 chk=0,0,0,0,1",
     dict(state=2, type_=0x15, qkey=1, cur=4,
          chk=[0, 0, 0, 0, 1])),
    ("cry_chk0", "state=2 type=21 qkey=1 cur=4 chk=0,0,0,0,0",
     dict(state=2, type_=0x15, qkey=1, cur=4,
          chk=[0, 0, 0, 0, 0])),
    ("cry_nokey", "state=2 type=21 qkey=0 cur=4 chk=1",
     dict(state=2, type_=0x15, qkey=0, cur=4, chk=[1])),
    ("cry_ede0", "state=2 type=21 qkey=1 ede0=1 cur=4 chk=1",
     dict(state=2, type_=0x15, qkey=1, ede0=1, cur=4, chk=[1])),
    ("cry_qkey_neg", "state=2 type=21 qkey=-1 cur=0 chk=1",
     dict(state=2, type_=0x15, qkey=-1, cur=0, chk=[1])),
    ("eq_ok", "state=3 type=21 qkey=1 cur=2 chk=0,0,1 ilist=0,0,7"
              " recs=0,0,700 full=2",
     dict(state=3, type_=0x15, qkey=1, cur=2, chk=[0, 0, 1],
          ilist=[0, 0, 7], recs=[0, 0, 700], full=2)),
    ("eq_spif", "state=3 type=21 qkey=1 cur=2 chk=0,0,1 ilist=0,0,7"
                " recs=0,0,700 full=1",
     dict(state=3, type_=0x15, qkey=1, cur=2, chk=[0, 0, 1],
          ilist=[0, 0, 7], recs=[0, 0, 700], full=1)),
    ("eq_full3", "state=3 type=21 qkey=1 cur=2 chk=0,0,1 ilist=0,0,7"
                 " recs=0,0,700 full=3",
     dict(state=3, type_=0x15, qkey=1, cur=2, chk=[0, 0, 1],
          ilist=[0, 0, 7], recs=[0, 0, 700], full=3)),
    ("eq_il0", "state=3 type=21 qkey=1 cur=2 chk=0,0,1 ilist=0,0,0"
               " recs=0,0,700 full=2",
     dict(state=3, type_=0x15, qkey=1, cur=2, chk=[0, 0, 1],
          ilist=[0, 0, 0], recs=[0, 0, 700], full=2)),
    ("eq_subst", "state=3 type=21 qkey=1 cur=0 chk=1 full=1",
     dict(state=3, type_=0x15, qkey=1, cur=0, chk=[1], full=1)),
    ("eq_nokey", "state=3 type=21 qkey=0 cur=2 chk=1 full=2",
     dict(state=3, type_=0x15, qkey=0, cur=2, chk=[1], full=2)),
]


def main():
    fails = 0
    for name, args, p in CASES:
        kw = dict(pid=0, cur=0, a4f=0, e9d0=0, ispi=0, ede0=0, sa=0, sb=0,
                  tab=None, chk=None, ilist=None, recs=None, qkey=0,
                  full=0)
        kw.update(p)
        exp = mirror(**kw)
        got = run_cli(args.split())
        if got != exp:
            fails += 1
            print("FALLA %s\n  args=%s\n  exp=%r\n  got=%r"
                  % (name, args, exp, got))
    print("%d/%d OK" % (len(CASES) - fails, len(CASES)))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
