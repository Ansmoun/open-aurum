#!/usr/bin/env python3
"""Golden del HUD: drawHPMPGage @0x37de2 (Ghidra 0x47de2).

El asm pinta el fill del gauge con slices de GRP_DrawSubImage desde
gamePlayingImg[0xfc] (playing_63.png):
  - width = 0x43 (HP, type 0) / 0x4a (MP, type 1)
  - fill = value * width / max (__aeabi_idiv)
  - srcy = 0xb (HP) / 5 (MP)
  - fill > 2: fill -= 2; segs = fill >> 1; odd = fill & 1
      segs slices de 2px en x + i*2, slice impar de 1px, cap final de 2px
      desde (0x17, srcy) -> total = fill px
  - fill in 1..2: segs = odd = 0, solo el cap en x+2 (literal del asm)
  - fill <= 0: nada
El test recomputa la geometria en Python independiente y la compara con el
run del binario (modo CLI 'gage', que imprime los tramos ROW y0 x0 x1).
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")
ROOT = os.path.join(os.path.dirname(__file__), "..", "extracted", "assets", "res")

X0 = 4  # x del gauge en el modo CLI


def expected_fill(value, maxv, type_):
    width = 0x4A if type_ else 0x43
    if maxv == 0:
        return set()
    fill = value * width // maxv
    if fill <= 0:
        return set()
    painted = set()
    if fill > 2:
        fill -= 2
        odd = fill & 1
        segs = fill >> 1
        for i in range(segs):
            painted.update(range(X0 + i * 2, X0 + i * 2 + 2))
        cx = X0 + (segs - 1) * 2 + 2 if segs > 0 else X0 + 2
        if odd:
            painted.add(cx)
            cx += 1
        painted.update(range(cx, cx + 2))
    else:
        painted.update(range(X0 + 2, X0 + 4))
    return painted


def run_c(value, maxv, type_):
    out = subprocess.run(
        [BIN, ROOT, "gage", str(value), str(maxv), str(type_)],
        capture_output=True, text=True).stdout
    got = set()
    for line in out.splitlines():
        if line.startswith("ROW "):
            _, y, a, b = line.split()
            if y == "3":  # fila central del fill (srcy 0/6 tiles se cortan)
                pass
            got.update(range(int(a), int(b) + 1))
    return got


CASES = [
    (149, 149, 0),   # HP lleno (setMyStat heroe: 0x95)
    (149, 298, 0),   # mitad exacta, fill impar (33)
    (74, 149, 0),    # ~medio
    (1, 149, 0),     # fill 0 -> nada
    (2, 149, 0),     # fill 2 -> quirk: solo cap en x+2
    (3, 149, 0),     # fill 3 -> segs 0 + odd
    (79, 79, 1),     # MP lleno (0x4f)
    (40, 79, 1),     # MP ~mitad
    (0, 149, 0),     # vacio
    (149, 0, 0),     # max 0: idiv colgaria; el port no pinta
]


def main():
    fails = 0
    for value, maxv, type_ in CASES:
        want = expected_fill(value, maxv, type_)
        got = run_c(value, maxv, type_)
        tag = "HP" if type_ == 0 else "MP"
        if want != got:
            fails += 1
            print(f"FAIL {tag} {value}/{maxv}: want {sorted(want)} got {sorted(got)}")
        else:
            n = len(got)
            print(f"OK   {tag} {value}/{maxv}: fill {n}px "
                  f"{min(got)}..{max(got)}" if got else f"OK   {tag} {value}/{maxv}: vacio")
    if fails:
        print(f"\n{fails} fallos")
        return 1
    print("\ntodos los casos coinciden con el asm")
    return 0




# ---------------------------------------------------------------- dprint
# Prints de dano/critico (A3, u37): pools .bss 0x11009c (20x0xc) y
# 0x110024 (10x0xc). Record: [0]=tipo (0xff libre), [2]=x, [4]=y,
# [6]=ttl, [8]=valor. Espejo independiente de setDamagePrint @0x566c0,
# updateDamagePrint @0x56734 (mascara 0x301: tipos 0/8/9 no suben),
# initDamagePrint @0x56b80, initCriticalPrint @0x56b68,
# setCriticalPrint @0x56ba0 y updateCriticalPrint @0x56bd4.

DMG_SLOTS, CRIT_SLOTS, PSTRIDE = 20, 10, 0xC
YMASK = 0x301


def s16(v):
    v &= 0xFFFF
    return v - 0x10000 if v >= 0x8000 else v


class PrintPool:
    def __init__(self, n):
        self.n = n
        self.recs = [[0, 0, 0, 0, 0] for _ in range(n)]

    def init(self):
        for r in self.recs:
            r[0] = 0xFF

    def set(self, t, x, y, v):
        for r in self.recs:
            if r[0] > 0x7F:
                r[0] = t & 0xFF
                r[1] = s16(x)
                r[2] = s16(y - (0x14 if t in (2, 4, 7, 9) else 0x28))
                r[3] = 5 if t == 9 else 8
                r[4] = v & 0xFFFFFFFF
                return

    def set_crit(self, t, x, y, v):
        for r in self.recs:
            if r[0] > 0x7F:
                r[0] = t & 0xFF
                r[1] = s16(x)
                r[2] = s16(y)
                r[3] = 10
                r[4] = v & 0xFFFFFFFF
                return

    def update(self):
        for i, r in enumerate(self.recs):
            if r[0] >= 0x80:
                return
            t = r[0]
            if t > 9 or not ((1 << t) & YMASK):
                r[2] = s16(r[2] - 6)
            tt = (r[3] - 1) & 0xFF
            r[3] = tt
            if tt & 0x80:
                r[0] = 0xFF
                if i == self.n - 1:
                    return
                for j in range(i, self.n - 1):
                    self.recs[j] = list(self.recs[j + 1])
                self.recs[self.n - 1][0] = 0xFF


def run_dprint(fn, args):
    p = subprocess.run([BIN, ROOT, "dprint", fn] + args,
                       capture_output=True, text=True)
    if p.returncode != 0:
        raise RuntimeError("dprint %s rc=%d: %s" % (fn, p.returncode,
                                                    p.stderr.strip()))
    return p.stdout.splitlines()


DP_FAILS = []


def seed_args(prefix, recs):
    return ["%s=%d:%d:%d:%d:%d:%d" % (prefix, i, r[0], r[1], r[2], r[3],
                                      r[4])
            for i, r in enumerate(recs)]


def dp_check(name, fn, dmg, crit, t=0, x=0, y=0, v=0, n=1):
    args = []
    if fn in ("dset", "cset"):
        args += ["t=%d" % t, "x=%d" % x, "y=%d" % y, "v=%d" % v]
    if fn in ("dupd", "cupd"):
        args.append("n=%d" % n)
    args += seed_args("d", dmg.recs)
    args += seed_args("c", crit.recs)
    if fn == "init":
        dmg.init()
        crit.init()
    elif fn == "dset":
        dmg.set(t, x, y, v)
    elif fn == "dupd":
        for _ in range(n):
            dmg.update()
    elif fn == "cset":
        crit.set_crit(t, x, y, v)
    elif fn == "cupd":
        for _ in range(n):
            crit.update()
    want = []
    for i, r in enumerate(dmg.recs):
        want.append("D %d %d %d %d %d %d" % (i, r[0], r[1], r[2], r[3],
                                             r[4]))
    for i, r in enumerate(crit.recs):
        want.append("C %d %d %d %d %d %d" % (i, r[0], r[1], r[2], r[3],
                                             r[4]))
    got = run_dprint(fn, args)
    if got != want:
        DP_FAILS.append(name)
        print("FALLA %s" % name)
        for i in range(max(len(got), len(want))):
            g = got[i] if i < len(got) else "<falta>"
            w = want[i] if i < len(want) else "<sobra>"
            if g != w:
                print("  linea %d: esperado '%s' obtenido '%s'" % (i, w, g))
    else:
        print("OK %s" % name)


def dprint_cases():
    def pools():
        return PrintPool(DMG_SLOTS), PrintPool(CRIT_SLOTS)

    d, c = pools()
    d.recs[0] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_dset_tipo1", "dset", d, c, t=1, x=100, y=200, v=77)

    d, c = pools()
    dp_check("dp_dset_tipo2", "dset", d, c, t=2, x=100, y=200, v=77) \
        if False else None
    d, c = pools()
    d.recs[0] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_dset_tipo2", "dset", d, c, t=2, x=100, y=200, v=77)

    d, c = pools()
    d.recs[0] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_dset_tipo9", "dset", d, c, t=9, x=100, y=200, v=77)

    d, c = pools()
    for i in range(DMG_SLOTS):
        d.recs[i] = [1, 10, 20, 8, i]
    dp_check("dp_dset_lleno", "dset", d, c, t=1, x=9, y=9, v=9)

    d, c = pools()
    d.recs[0] = [1, 100, 100, 8, 5]
    for i in range(1, DMG_SLOTS):
        d.recs[i] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_dupd_mascara", "dupd", d, c, n=1)

    d, c = pools()
    d.recs[0] = [8, 100, 100, 8, 5]
    for i in range(1, DMG_SLOTS):
        d.recs[i] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_dupd_fijo", "dupd", d, c, n=1)

    d, c = pools()
    d.recs[0] = [1, 100, 100, 0, 5]
    for i in range(1, DMG_SLOTS):
        d.recs[i] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_dupd_shift", "dupd", d, c, n=1)

    d, c = pools()
    d.recs[0] = [1, 100, 100, 0, 5]
    d.recs[1] = [1, 110, 110, 8, 6]
    for i in range(2, DMG_SLOTS):
        d.recs[i] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_dupd_cascada", "dupd", d, c, n=1)

    d, c = pools()
    dp_check("dp_init", "init", d, c)

    d, c = pools()
    c.recs[0] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_cset", "cset", d, c, t=3, x=50, y=60, v=9)

    d, c = pools()
    c.recs[0] = [3, 50, 60, 0, 9]
    for i in range(1, CRIT_SLOTS):
        c.recs[i] = [0xFF, 0, 0, 0, 0]
    dp_check("dp_cupd_shift", "cupd", d, c, n=1)


_orig_main = main


def main():  # noqa: F811
    rc = _orig_main()
    print("--- dprint")
    dprint_cases()
    if DP_FAILS:
        print("FALLAS dprint: %s" % ", ".join(DP_FAILS))
        return 1
    print("dprint: todo verde")
    return rc


if __name__ == "__main__":
    sys.exit(main())
