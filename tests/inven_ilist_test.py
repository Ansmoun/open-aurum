#!/usr/bin/env python3
"""Golden de getItemListFromData @ELF 0x6392c..0x639a4 y
freeTmpItemInven @ELF 0x638dc..0x6391a (Ghidra 0x7392c / 0x738dc).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_get_item_list_from_data / shop_free_tmp_item_inven). Cada caso
corre el CLI `shop gild [id=N] [pNN=SZ] [ftiv=1]` y compara las 4
lineas de salida (freed= / s38 s3c s44 s48 / a4f cnt size / ids=).

Fuente: desensamblado capstone.
freeTmpItemInven @0x638dc: GOT base r4 = add r4,pc @0x638e0/0x638fe +
W 0x6391c/0x63924; slots @0x796e0 -> &0x11c948, @0x79608 -> &0x11c93c,
@0x79630 -> &0x11c944, @0x79634 -> &0x11c938. Bloque A @0x638e2-fa: si
*0x11c948 != 0 -> r0 = *0x11c93c (ldr @0x638f0); *0x11c948 = r0 (str
@0x638f2); MC_knlFree(r0) bl 0x6bfc4 @0x638f4; *0x11c948 = 0 @0x638fa.
OJO 1:1: libera *(0x11c93c) (NO *(0x11c948)) y 0x11c93c queda sin
poner a 0 (dangling). Bloque B @0x63902-18: si *0x11c944 != 0 ->
*0x11c944 = *0x11c938 (str @0x63910); free @0x63912; *0x11c944 = 0
@0x63918; 0x11c938 queda sin poner a 0.

getItemListFromData @0x6392c (r0 = id a [sp,#4] @0x63930): bl 0x638dc
@0x63932; *0x10ea4f = 0 (strb @0x63940, GOT 0x79638); *0x11c941 = 0
(strb @0x63948, GOT 0x796d8); *0x11c940 = 0x60 (strb @0x6394e, GOT
0x796dc); r0 = 0xc0 @0x6393e + blx 0x1acb0 @0x63950 (96 x s16);
*0x11c938 = arr (str @0x6395c) y *0x11c944 = arr (str @0x63962), el
MISMO puntero; fill @0x63964-78: for (i = 0; (s8)*0x11c940 > (s16)i;
i++) arr16[i] = -1 (movs r1,#1; rsbs r1,r1,#0 @0x63956-8; strh
@0x6396c); scan @0x6397a-a2 sobre *(GOT 0x79d78) = 0xcb7dc (17
records de 4 bytes: group s16, itemId u16), r3 = 0..0x44 paso 4 (cmp
#0x44 / bne @0x639a0-2 = 17 iteraciones exactas); r4 = (s16)rec[0]
(ldrsh @0x63984) vs r5 = id COMPLETO de 32 bits (ldr [sp,#4] @0x63986;
cmp @0x63988) -> quirk como u114: id 0x10001 NO matchea. Match
@0x6398c-9c: idx = (s8)*0x11c941 (ldrsb @0x6398e); val = (u16)rec[2]
(ldrh [r1,#2] @0x63990); arr16[idx] = val via *0x11c944 ACTUAL (ldr
r1,[r2] @0x63992; lsls r4,#1 @0x63994; strh @0x63996) sin check de
capacidad; *0x11c941 = (u8)(idx+1) (ldrb/adds/strb @0x63998-9c).
Retorno: pop restaura r0 = arg (basura; el resultado se lee por globals).

Tabla @0xcb7dc (.data del binario), volcada con PT_LOAD va 0x790c4
filesz 0x8d210. Caller: runResult @0x262ec bl 0x6392c @0x266cc (rama
C==2 tienda; via hook on_ui). freeTmpItemInven tambien la llaman
@0x2ad48/@0x2aea2 (u27), @0x41f0c (u24), etc.
"""
import subprocess
import sys
import os

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")

# Tabla getItemListFromData @0xcb7dc (.data): (group s16, itemId u16).
GILFD_TAB = [
    (0, 768), (0, 769), (0, 770), (0, 771), (0, 772), (0, 773), (0, 777),
    (1, 778), (1, 779), (1, 780), (1, 781),
    (2, 778), (2, 779), (2, 780), (2, 781), (2, 782), (2, 783),
]


class Model:
    """Estado 1:1 de las vars 0x11c938/0x11c93c/0x11c940/0x11c941/
    0x11c944/0x11c948/0x10ea4f con alloc/free trazados (ids de buffer
    secuenciales como gild_alloc_h del CLI)."""

    def __init__(self):
        self.next_id = 0
        self.buffers = {}          # bid -> "live" | "dead"
        self.freed = []            # bids liberados en orden
        self.s38 = None            # *0x11c938
        self.s3c = None            # *0x11c93c
        self.s44 = None            # *0x11c944
        self.s48 = None            # *0x11c948
        self.a4f = 0               # *0x10ea4f
        self.cnt = 0               # *0x11c941
        self.size = 0              # *0x11c940
        self.arr = None            # contenido s16 del buffer activo

    def alloc(self, nbytes):
        bid = self.next_id
        self.next_id += 1
        self.buffers[bid] = "live"
        return bid, nbytes

    def knl_free(self, p):
        if p is not None and p in self.buffers:
            self.buffers[p] = "dead"
            self.freed.append(p)

    def ftiv(self):
        if self.s48 is not None:
            v3c = self.s3c
            self.s48 = v3c
            self.knl_free(v3c)
            self.s48 = None
        if self.s44 is not None:
            v38 = self.s38
            self.s44 = v38
            self.knl_free(v38)
            self.s44 = None

    def build(self, gid):
        self.ftiv()
        self.a4f = 0
        self.cnt = 0
        self.size = 0x60
        bid, _ = self.alloc(0xc0)
        self.arr = [-1] * 96
        self.s38 = bid
        self.s44 = bid
        self.s48 = bid
        for (g, v) in GILFD_TAB:
            if g == gid:
                self.arr[self.cnt] = v
                self.cnt += 1

    def state(self, v):
        if v is None:
            return "null"
        st = self.buffers.get(v)
        if st == "dead":
            return "dead"
        if st == "live":
            return "live"
        return "raw"

    def lines(self):
        freed = ",".join(str(b) for b in self.freed) or "-"
        l2 = "s38=%s s3c=%s s44=%s s48=%s" % (
            self.state(self.s38), self.state(self.s3c),
            self.state(self.s44), self.state(self.s48))
        l3 = "a4f=%u cnt=%u size=%u" % (self.a4f, self.cnt, self.size)
        if self.arr is None or self.cnt == 0:
            ids = "-"
        else:
            ids = ",".join(str(x) for x in self.arr[:self.cnt])
        return ["freed=" + freed, l2, l3, "ids=" + ids]


def run_cli(args):
    out = subprocess.run([BIN, "x", "shop", "gild"] + args,
                         capture_output=True, text=True).stdout
    return [ln for ln in out.strip().split("\n") if ln]


def mirror_case(p38=0, p3c=0, p44=0, p48=0, ftiv=False, gid=0):
    m = Model()
    if p38 > 0:
        m.s38, _ = m.alloc(p38)
    if p3c > 0:
        m.s3c, _ = m.alloc(p3c)
    if p44 > 0:
        m.s44, _ = m.alloc(p44)
    if p48 > 0:
        m.s48, _ = m.alloc(p48)
    if ftiv:
        m.ftiv()
    else:
        m.build(gid)
    return m.lines()


CASES = [
    ("build_g0", dict(gid=0)),
    ("build_g1", dict(gid=1)),
    ("build_g2", dict(gid=2)),
    ("build_nomatch_3", dict(gid=3)),
    ("build_nomatch_neg", dict(gid=-1)),
    ("build_nomatch_zero", dict(gid=0 - 1 + 1)),
    ("build_quirk_0x10001", dict(gid=0x10001)),
    ("build_quirk_0x10300", dict(gid=0x10300)),
    ("build_quirk_0x1ffff", dict(gid=0x1FFFF)),
    ("build_quirk_65535", dict(gid=65535)),
    ("build_after_4bufs", dict(gid=2, p38=8, p3c=12, p44=16, p48=20)),
    ("build_after_p48_only", dict(gid=1, p48=0x70)),
    ("build_after_p44_only", dict(gid=0, p44=0x30)),
    ("ftiv_4bufs", dict(ftiv=True, p38=8, p3c=12, p44=16, p48=20)),
    ("ftiv_p48_only", dict(ftiv=True, p48=20)),
    ("ftiv_p38_p44", dict(ftiv=True, p38=8, p44=16)),
    ("ftiv_p3c_only", dict(ftiv=True, p3c=12)),
    ("ftiv_empty", dict(ftiv=True)),
    ("ftiv_after_sizes", dict(ftiv=True, p38=4, p3c=4, p44=4, p48=4)),
]


def main():
    if not os.path.exists(BIN):
        print("BIN no existe:", BIN)
        return 1
    fails = 0
    for name, kw in CASES:
        args = []
        if kw.get("ftiv"):
            args.append("ftiv=1")
        if "gid" in kw:
            args.append("id=%d" % kw["gid"])
        for k in ("p38", "p3c", "p44", "p48"):
            if kw.get(k):
                args.append("%s=%d" % (k, kw[k]))
        got = run_cli(args)
        want = mirror_case(**kw)
        if got != want:
            fails += 1
            print("FALLA %s args=%r" % (name, args))
            print("  esperado:", want)
            print("  obtenido:", got)
        else:
            print("ok %s" % name)
    total = len(CASES)
    print("%d/%d casos verdes" % (total - fails, total))
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
