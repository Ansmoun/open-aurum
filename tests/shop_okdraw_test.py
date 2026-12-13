#!/usr/bin/env python3
"""Golden de drawOkPopupBox @ELF 0x28580..0x285d2 (Ghidra 0x38580,
u102).

Espejo Python INDEPENDIENTE del port port/src/shop.c
(shop_draw_ok_popup_box). Cada caso compara la linea inv= (log de
hooks, tokens en orden de llamada: U=drawGameUIBox bl 0x61670,
W=drawGameUIWidthBox bl 0x61964, s=GRP_SetScale bl 0x69240,
A=drawImageAlphabet bl 0x60998 con el string "OK" @0x74d76) y los
contadores contra el binario (CLI 'shop okdraw').

Fuente: desensamblado capstone (port/src/shop.c u102). Secuencia
recta SIN ramas:
- r4 = W 0x50c7e @0x285d4 + pc 0x28592 = GOT 0x79210 (add r4,pc
  @0x2858e); ldr r4,[r4] @0x2859a = *(GOT 0x79210) = ptr 0x1ec188
  del split; ldr r0,[r4] @0x285a0 = split.
- drawGameUIBox(x, y, 0xf0, 0xb4, 0, 1) bl 0x61670 @0x28596 ([sp]=0
  @0x28592, [sp,4]=1 @0x28594).
- drawGameUIWidthBox(split - 0x28, y + 0x93, 0x50, 0, 0x10) bl
  0x61964 @0x285ac (subs r0,#0x28 @0x285aa; adds r1,#0x93 @0x285a2;
  movs r2,#0x50 @0x285a6; movs r3,#0 @0x285a8; [sp]=0x10 @0x285a4).
- GRP_SetScale(0) bl 0x69240 @0x285b2 (adds r0,r5(0) @0x285b0).
- drawImageAlphabet("OK" @0x74d76 (W 0x4c7b4 @0x285d8 + add r0,pc
  @0x285be, pc 0x285c2), split, y + 0x97, 1, 0, 1, 0, 0) bl 0x60998
  @0x285ca (adds r2,#0x97 @0x285c0; movs r3,#1 @0x285bc; [sp]=0
  [sp,4]=1 [sp,8]=0 [sp,0xc]=0 @0x285c2-c8).

Callers verificados (barrido BL de todo .text): 0x285fe,
drawBuyMultiItemPopup @0x2884c (bl @0x28886) y
drawDeleteMultiItemPopup @0x28ad8 (bl @0x28af8).
"""
import os
import subprocess
import sys

PORT = os.path.join(os.path.dirname(__file__), "..", "port")
BIN = os.path.join(PORT, "build", "paperdoll")


def mirror_okdraw(x, y, split):
    inv = [
        "U%d,%d,240,180,0,1" % (x, y),
        "W%d,%d,80,0,16" % (split - 0x28, y + 0x93),
        "s0",
        "A%d,%d" % (split, y + 0x97),
    ]
    return {
        "inv": ";".join(inv),
        "dgx": 1,
        "dgw": 1,
        "gss": 1,
        "gia": 1,
    }


def run_c(args):
    out = subprocess.run([BIN, "x", "shop", "okdraw"] + args,
                         capture_output=True, text=True).stdout
    got = {}
    for line in out.splitlines():
        if line.startswith("inv="):
            got["inv"] = line[4:]
        elif line.startswith("dgx="):
            for tok in line.split():
                k, _, v = tok.partition("=")
                got[k] = int(v)
    return got


CASES = []


def case(name, **kw):
    kw.setdefault("x", 50)
    kw.setdefault("y", 100)
    kw.setdefault("split", 200)
    CASES.append((name, kw))


def main():
    case("basic")
    case("origin", x=0, y=0, split=0)
    case("geo", x=0x30, y=0x40, split=0x140)
    case("split_zero", x=0x78, y=0x5A, split=0)
    case("big", x=300, y=220, split=480)
    case("small", x=1, y=1, split=1)
    case("y_edge", x=10, y=0x6D, split=100)
    case("deldraw_geom", x=80, y=210, split=200)

    fails = 0
    for name, kw in CASES:
        exp = mirror_okdraw(**kw)
        args = ["x=%d" % kw["x"], "y=%d" % kw["y"],
                "split=%d" % kw["split"]]
        got = run_c(args)

        bad = []
        if got.get("inv") != exp["inv"]:
            bad.append("inv")
        for k in ("dgx", "dgw", "gss", "gia"):
            if got.get(k) != exp[k]:
                bad.append(k)
        if bad:
            fails += 1
            print("FALLA %s: %s" % (name, ",".join(bad)))
            print("  exp inv: %r" % exp["inv"])
            print("  got inv: %r" % got.get("inv"))
            for k in bad:
                if k != "inv":
                    print("  exp %s=%r got %s=%r" % (k, exp[k], k,
                                                     got.get(k)))
        else:
            print("ok %s" % name)
    if fails:
        print("FALLAN %d/%d" % (fails, len(CASES)))
        return 1
    print("%d casos OK" % len(CASES))
    return 0


if __name__ == "__main__":
    sys.exit(main())
