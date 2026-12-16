#!/usr/bin/env python3
"""Golden u302 - shopItemSet @ELF 0x65f80..0x665e0.

Reposicion de stock de la tienda: 8 bloques (armas A/B1/B2, armaduras
B3-B7) con cuerpo comun identico (hoisteado en shop_sis_block),
presupuestos getRandom(2) con tails decideRunByRandomRate(0x50) que
ponen nivel 2/1 y decrementan, bounds getfluctuantNumber(1)+4/+3, y
getItemIdInShop real. Espejo Python independiente del trazado ASM
(citas en port/src/shop.c u302 y shop.h).
"""
import os
import subprocess
import sys

ROOT = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..")
SRC = os.path.join(ROOT, "port", "src")
BIN = "/tmp/shop_sis_golden_bin"


def s8(v):
    v &= 0xff
    return v - 0x100 if v > 0x7f else v


def s16(v):
    v &= 0xffff
    return v - 0x10000 if v > 0x7fff else v


CATMAP = list(range(14))
IDXMAP = [10, 11, 12, 13, 15, 16, 17, 33, 34, 40, 41, 42, 43, 44]


class St:
    """Streams de los 3 hooks; agotado: gr/fl -> 0, dec -> 1."""

    def __init__(self, gr, fl, dec):
        self.gr = list(gr)
        self.fl = list(fl)
        self.dec = list(dec)
        self.ig = self.ifl = self.id = 0

    def g(self, _n):
        v = self.gr[self.ig] if self.ig < len(self.gr) else 0
        self.ig += 1
        return v

    def f(self, _n):
        v = self.fl[self.ifl] if self.ifl < len(self.fl) else 0
        self.ifl += 1
        return v

    def d(self, _rate):
        v = self.dec[self.id] if self.id < len(self.dec) else 1
        self.id += 1
        return v


def mk_db():
    db = bytearray(868 * 9)
    y = bytearray(868 * 0x1a)
    for c, idx in zip(CATMAP, IDXMAP):
        db[idx * 9] = c
        y[idx * 0x1a + 6] = 60
    db[14 * 9] = 0
    y[14 * 0x1a + 6] = 60
    return db, y


def m_giis(p0, st, ident, db, y):
    if p0 < 0:
        return -1
    ident = s16(ident)
    q = int(ident / 15)
    r7 = (q + 1) * 15 + st.g(7)
    r6b = st.g(2)
    if r7 > 0x63:
        r7 = 0x63
        r4 = 0x5a
    else:
        r4 = q * 15 - r6b - 2
        if r4 == -1:
            r4 = 0

    def match(i):
        v = s16(y[i * 0x1a + 6] | (y[i * 0x1a + 7] << 8))
        return db[i * 9] == p0 and db[i * 9 + 1] == 0 and r4 <= v <= r7

    count = 0
    for i in range(868):
        if match(i):
            count = (count + 1) & 0xffff
    if count == 0:
        return -1
    target = st.g(s16(count)) + 1
    seen = 0
    for i in range(868):
        if match(i):
            seen = (seen + 1) & 0xffff
            if s16(seen) == target:
                return s16(i)
    return -1


def sis_block(st, cat, budget, cnt, recs, widx, ident, db, y):
    rid = m_giis(cat, st, ident, db, y)
    if rid < 0:
        return
    n = s8(cnt[0])
    dup = 0
    j = 0
    while s8(j) < n:
        if s16(recs[j * 0x6a] | (recs[j * 0x6a + 1] << 8)) == rid:
            dup = 1
        j += 1
    if dup:
        return
    level = 0
    if budget[0] > 0 and st.d(0x50) == 0:
        level = 2 if st.d(0x50) == 0 else 1
        budget[0] -= 1
    base = widx[0] * 0x6a
    recs[base] = rid & 0xff
    recs[base + 1] = (rid >> 8) & 0xff
    recs[base + 0x12] = level & 0xff
    widx[0] = (widx[0] + 1) & 0xff
    cnt[0] = (cnt[0] + 1) & 0xff


def m_sis(gr, fl, dec, ident):
    st = St(gr, fl, dec)
    db, y = mk_db()
    n1 = (st.f(1) + 4) & 0xff
    n2 = (st.f(1) + 4) & 0xff
    n3 = (st.f(1) + 4) & 0xff
    n4 = (st.f(1) + 3) & 0xff
    n5 = (st.f(1) + 3) & 0xff
    n6 = (st.f(1) + 3) & 0xff
    n7 = (st.f(1) + 3) & 0xff
    wcnt = bytearray([0])
    acnt = bytearray([0])
    wrecs = bytearray(24 * 0x6a)
    arecs = bytearray(24 * 0x6a)
    budget_w = [st.g(2)]
    cat = 0
    widx = [0]

    def wloop(bound):
        i = 0
        while s8(i) < s8(bound):
            yield i
            i += 1

    for _ in wloop(n1):
        r = s8(st.g(4))
        if (r & 0xff) <= 3:
            cat = r
        sis_block(st, cat, budget_w, wcnt, wrecs, widx, ident, db, y)
    for _ in wloop(n2):
        r = s8(st.g(3))
        if r == 1:
            cat = 5
        elif r == 2:
            cat = 6
        elif r == 0:
            cat = 4
        sis_block(st, cat, budget_w, wcnt, wrecs, widx, ident, db, y)
    for _ in wloop(n3):
        r = s8(st.g(2))
        if r == 0:
            cat = 7
        elif r == 1:
            cat = 8
        sis_block(st, cat, budget_w, wcnt, wrecs, widx, ident, db, y)
    budget_a = [st.g(2)]
    widx[0] = 0
    for _ in wloop(n4):
        sis_block(st, 9, budget_a, acnt, arecs, widx, ident, db, y)
    for _ in wloop(n5):
        sis_block(st, 0xa, budget_a, acnt, arecs, widx, ident, db, y)
    for _ in wloop(n6):
        sis_block(st, 0xb, budget_a, acnt, arecs, widx, ident, db, y)
    for _ in wloop(n7):
        sis_block(st, 0xc, budget_a, acnt, arecs, widx, ident, db, y)
    for _ in wloop(n7):
        sis_block(st, 0xd, budget_a, acnt, arecs, widx, ident, db, y)

    def dump(cnt, recs):
        out = []
        for i in range(24):
            rid = s16(recs[i * 0x6a] | (recs[i * 0x6a + 1] << 8))
            if rid:
                out.append("%d:%d" % (rid, recs[i * 0x6a + 0x12]))
        return out

    return (int(wcnt[0]), int(acnt[0]), dump(wcnt, wrecs),
            dump(wcnt, arecs))


def parse_out(text):
    o = {}
    for tok in text.split():
        if "=" in tok:
            k, v = tok.split("=", 1)
            if k in ("w", "a"):
                o[k] = [x for x in v.split(",") if x] if v else []
            else:
                o[k] = int(v)
    return o


SCENS = [
    # (gr, fl, dec, ident, nota)
    ([1, 3, 0, 0, 0], [], [1], 60,
     "A identidad cat3->id13; B1/B2 default->cat4/cat7; dup en B1/B2; "
     "armaduras 9/a/b/c/d"),
    ([1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], [], [0, 0], 60,
     "tail decide 0,0 -> nivel 2, budget-- ; resto nivel 0"),
    ([1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], [], [0, 1], 60,
     "tail decide 0,1 -> nivel 1"),
    ([1, 3, 2, 1, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
     [], [1], 60,
     "mapeos B1 1->5/2->6/0->4 y B2 1->8/0->7"),
    ([1, 9, 7, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], [],
     [1], 60,
     "cat fuera de rango (9 en getRandom(4), 7 en getRandom(3)) -> "
     "sin cambio (persistencia r6=0)"),
    ([], [], [1], 200,
     "giis -1 en todo (ident 200 -> clamp r7=0x63, r4=0x5a, y=60 fuera)"),
    ([1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0],
     [2, 2, 2, -2, -2, -2, -2], [1], 60,
     "bounds fl+4=6 / fl-2+3=1 (armaduras 1 colocacion por bloque)"),
    ([1, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], [],
     [0, 0, 1], 60,
     "budget_a compartido B3-B7: tail en B3 (nivel 2) y budget agotado"),
    ([1, 9, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0], [],
     [1], 60,
     "B6/B7 reusan bound n7=4"),
]


def main():
    global checks
    cc = subprocess.run(["cc", "-O2", "-std=c99", "-Wall", "-Wextra",
                         "-I" + SRC,
                         os.path.join(ROOT, "tests", "shop_sis_golden.c"),
                         os.path.join(SRC, "shop.c"),
                         os.path.join(SRC, "item.c"),
                         os.path.join(SRC, "inventory.c"),
                         os.path.join(SRC, "question.c"),
                         os.path.join(SRC, "rng.c"), "-o", BIN],
                        capture_output=True, text=True)
    if cc.returncode != 0:
        print(cc.stderr)
        return 1

    checks = 0
    for i, (gr, fl, dec, ident, _nota) in enumerate(SCENS):
        r = subprocess.run([BIN, ",".join(map(str, gr)),
                            ",".join(map(str, fl)),
                            ",".join(map(str, dec)), str(ident)],
                           capture_output=True, text=True)
        assert r.returncode == 0, (i, r.stderr)
        got = parse_out(r.stdout.strip())
        wa, aa, wl, al = m_sis(gr, fl, dec, ident)
        want = {"wa": wa, "aa": aa, "w": wl, "a": al}
        for k in ("wa", "aa", "w", "a"):
            assert got[k] == want[k], (i, k, got[k], want[k])
            checks += 1
    print("OK %d checks" % checks)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
